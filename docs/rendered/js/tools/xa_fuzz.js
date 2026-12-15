// [Alien pure view (js) | 162 fns, 0 structs | 46 effectful]
// effects: sys-exec=13, spawn=1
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
function al_vec_get_or(v, i, d) { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_list_head_or(xs, d) { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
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

/** List of string tokens (argument vectors, generator pools, variable names, lines). */
/** @typedef {readonly string[]} XafzStrList */

/** In-scope generated variable binding paired with its fix61-safety flag. */
/** @typedef {[string, boolean]} XafzVarEntry */

/** Lexical environment of generated integer variables. */
/** @typedef {readonly XafzVarEntry[]} XafzVarList */

/** Map from string case ID to formatted JIT output string. */
/** @typedef {ReadonlyMap<string, string>} XafzStrMap */

/** Heterogeneous runtime configuration map for fuzz flags and helper binary paths. */
/** @typedef {ReadonlyMap<string, unknown>} XafzCfg */

/** Sampled JIT-batch case pairing case index with Alien source text. */
/** @typedef {[bigint, string]} XafzEvalCase */

/** List of sampled JIT-batch cases to cross-check against alien-eval. */
/** @typedef {readonly XafzEvalCase[]} XafzEvalCaseList */

/** Success/failure status paired with a string payload (path or diagnostic message). */
/** @typedef {[boolean, string]} XafzOkStr */

/** Success/failure status paired with an optional payload or diagnostic value. */
/** @typedef {[boolean, unknown]} XafzOkAny */

/** List of actor pool job descriptors. */
/** @typedef {readonly (readonly unknown[])[]} XafzJobList */

/** Curated self-test case descriptor #(mode name src). */
/** @typedef {[bigint, string, string]} XafzCuratedCase */

/** List of curated self-test case descriptors. */
/** @typedef {readonly XafzCuratedCase[]} XafzCuratedList */

/** Active-worker job metadata #(idx case-id). */
/** @typedef {[bigint, string]} XafzJobMetaT */

/** Settled worker result #(idx case-id err-or-nil tier2-cnt jit-eval-cnt lean-out). */
/** @typedef {[bigint, string, (string | null), bigint, bigint, string]} XafzWorkerRes */

/** Stored pool result #(case-id err-or-nil tier2-cnt jit-eval-cnt lean-out). */
/** @typedef {[string, (string | null), bigint, bigint, string]} XafzPoolRes */

/** List of worker actor process IDs in the bounded parallel pool. */
/** @typedef {readonly Pid[]} XafzPidList */

/** Map from worker actor PID to active job metadata. */
/** @typedef {ReadonlyMap<Pid, XafzJobMetaT>} XafzActiveMap */

/** Map from deterministic job index to settled worker result tuple. */
/** @typedef {ReadonlyMap<bigint, XafzPoolRes>} XafzPoolResMap */

/** Pure predicate over an ASCII byte code for string scanning helpers. */
/** @typedef {((a0: bigint) => boolean)} XafzBytePred */

/**
 * Thread the (seed vid) pair SV through one `xaf-gen-int-expr` call per name in NAMES (each at DEPTH over
 * VARS with FIX), binding every generated subexpression in order, then bind OUT to the final pair for BODY.
 */
// macro
function xafzMGenChain(sv, depth, vars, fix, names, out, ...body) {
  if ((names === null)) {
    return [sym("let"), [[head(out), head(sv)], [head(tail(out)), head(tail(sv))]], ...body];
  } else {
    return [sym("bind"), [sym("s#"), sym("v#"), head(names)], [sym("xaf-gen-int-expr"), head(sv), depth, vars, head(tail(sv)), fix], [sym("xafz-m-gen-chain"), [sym("s#"), sym("v#")], depth, vars, fix, tail(names), out, ...body]];
  }
}

/** Check whether a byte code is ASCII whitespace (space, tab, LF, CR). */
/** @param {bigint} cc @returns {boolean} */
function xafIsWs(cc) {
  return (
    al_bool((cc === 32n)) ||
    (al_bool((cc === 9n)) || (al_bool((cc === 10n)) || al_bool((cc === 13n))))
  );
}

/** Check whether a byte code is an ASCII newline byte (LF or CR). */
/** @param {bigint} cc @returns {boolean} */
function xafIsNl(cc) {
  return (al_bool((cc === 10n)) || al_bool((cc === 13n)));
}

/** Advance from idx up to n while ASCII bytes satisfy the given effect-polymorphic byte predicate. */
/** @param {string} s @param {bigint} idx @param {bigint} n @param {((a0: bigint) => boolean)} pred @caps !e @returns {bigint} */
function xafScanLeftWhile(s, idx, n, pred) {
  if ((idx >= n)) {
    return n;
  } else if (al_truthy(pred(al_at(s, idx)))) {
    return xafScanLeftWhile(s, al_wrap((idx + 1n)), n, pred);
  } else {
    return idx;
  }
}

/** Retreat from end down to lo while preceding ASCII bytes satisfy the given effect-polymorphic byte predicate. */
/** @param {string} s @param {bigint} end @param {bigint} lo @param {((a0: bigint) => boolean)} pred @caps !e @returns {bigint} */
function xafScanRightWhile(s, end, lo, pred) {
  if ((end <= lo)) {
    return lo;
  } else if (al_truthy(pred(al_at(s, al_wrap((end - 1n)))))) {
    return xafScanRightWhile(s, al_wrap((end - 1n)), lo, pred);
  } else {
    return end;
  }
}

/** Advance past leading ASCII whitespace to find the first non-blank index. */
/** @param {string} s @param {bigint} idx @param {bigint} n @returns {bigint} */
function xafTrimLeft(s, idx, n) {
  return xafScanLeftWhile(s, idx, n, xafIsWs);
}

/** Retreat past trailing ASCII whitespace to find the trimmed exclusive end index. */
/** @param {string} s @param {bigint} end @param {bigint} lo @returns {bigint} */
function xafTrimRight(s, end, lo) {
  return xafScanRightWhile(s, end, lo, xafIsWs);
}

/** Strip leading and trailing ASCII whitespace from captured tool output. */
/** @param {string} s @returns {string} */
function xafTrim(s) {
  const n = al_len(s);
  const lo = xafTrimLeft(s, 0n, n);
  const hi = xafTrimRight(s, n, lo);
  if ((lo >= hi)) {
    return "";
  } else {
    return al_sub(s, lo, hi);
  }
}

/** Test whether a substring appears anywhere in a string (used for output/axiom checks). */
/** @param {string} hay @param {string} needle @returns {boolean} */
function xafContains(hay, needle) {
  return al_bool((stringFind(hay, needle, 0n) >= 0n));
}

/** Truncate diagnostic output to a bounded prefix for compact failure reports. */
/** @param {string} s @param {bigint} maxn @returns {string} */
function xafTrunc(s, maxn) {
  if ((al_len(s) <= maxn)) {
    return s;
  } else {
    return al_sub(s, 0n, maxn);
  }
}

/** Join a directory and relative filename with a single slash separator. */
/** @param {string} dir @param {string} name @returns {string} */
function xafPathJoin(dir, name) {
  const n = al_len(dir);
  if ((n === 0n)) {
    return name;
  } else if ((al_at(dir, al_wrap((n - 1n))) === 47n)) {
    return (dir + name);
  } else {
    return (dir + "/" + name);
  }
}

/** Check that a path is a regular file (S_IFREG) with at least one execute mode bit set, failing closed on stat errors. */
/** @param {string} path @caps (!fs-ro !try) @returns {boolean} */
function xafExecutableP(path) {
  const sr = xaTry(
    (() => {
      return sysStat(path);
    })
  );
  const st = ((vecp(sr) && al_eq(al_at(sr, 0n), sym("ok"))) ? al_at(sr, 1n) : null);
  return (
    al_bool((!(st === null))) &&
    (al_bool(((nth(2n, st) & 61440n) === 32768n)) && al_bool((!((nth(2n, st) & 73n) === 0n))))
  );
}

/** Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp. */
/** @param {unknown} t0 @caps !io @returns {unknown} */
function xafMsSince(t0) {
  const dt = (sysTimeNs() - t0);
  if ((dt < 0n)) {
    return 0n;
  } else {
    return al_div(dt, 1000000n);
  }
}

/** Tail-recursively parse unsigned base-10 ASCII digits in 61-bit fixnum range, returning nil on non-digits or overflow. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {(bigint | null)} */
function xafParseUintLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      const d = al_wrap((c - 48n));
      if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
        return null;
      } else {
        return xafParseUintLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
      }
    } else {
      return null;
    }
  }
}

/** Parse a non-empty unsigned 61-bit decimal integer string for CLI flags and batch counts. */
/** @param {string} s @returns {(bigint | null)} */
function xafParseUint(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    return xafParseUintLoop(s, 0n, n, 0n);
  }
}

/** Return the element at a zero-based index in a list, or default if out of range. */
/** @template A @param {readonly A[]} xs @param {bigint} idx @param {A} default_ @returns {A} */
function xafNthListOr(xs, idx, default_) {
  if ((idx <= 0n)) {
    return al_list_head_or(xs, default_);
  } else if ((xs === null)) {
    return default_;
  } else {
    return xafNthListOr(tail(xs), al_wrap((idx - 1n)), default_);
  }
}

/** Return the element at a zero-based index in a list, or nil if out of range. */
/** @template A @param {readonly A[]} xs @param {bigint} idx @returns {(A | null)} */
function xafNthList(xs, idx) {
  if ((xs === null)) {
    return null;
  } else if ((idx <= 0n)) {
    return head(xs);
  } else {
    return xafNthList(tail(xs), al_wrap((idx - 1n)));
  }
}

/** Tail-recursive accumulator helper counting elements in a list. */
/** @template A @param {readonly A[]} xs @param {bigint} acc @returns {bigint} */
function xafListLenLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xafListLenLoop(tail(xs), al_wrap((acc + 1n)));
  }
}

/** Compute the length of a list without deep call-stack growth. */
/** @template A @param {readonly A[]} xs @returns {bigint} */
function xafListLen(xs) {
  return xafListLenLoop(xs, 0n);
}

/** Deduplicate shadowed variables and retain only fix61-safe bindings for Lean-compatible generation. */
/** @param {XafzVarList} vars @param {XafzStrList} seen @param {XafzVarList} acc @returns {XafzVarList} */
function xafFilterFixVars(vars, seen, acc) {
  if ((vars === null)) {
    return reverse(acc);
  } else {
    const ent = head(vars);
    const nm = head(ent);
    if (al_truthy(member(nm, seen))) {
      return xafFilterFixVars(tail(vars), seen, acc);
    } else {
      return xafFilterFixVars(tail(vars), cons(nm, seen), (al_truthy(tail(ent)) ? cons(ent, acc) : acc));
    }
  }
}

/** Step the deterministic 32-bit Xorshift PRNG (seeding 0 to a nonzero default) and return state + 31-bit value. */
/** @param {bigint} seed @returns {[bigint, bigint]} */
function xafRngNext(seed) {
  const s0 = (seed & 4294967295n);
  const s1 = ((s0 === 0n) ? 2463534242n : s0);
  const x1 = ((s1 ^ al_wrap((s1 << 13n))) & 4294967295n);
  const x2 = (x1 ^ (x1 >> 17n));
  const x3 = ((x2 ^ al_wrap((x2 << 5n))) & 4294967295n);
  return [x3, (x3 & 2147483647n)];
}

/** Sample a uniform integer in [0, n) from the pure Xorshift32 PRNG stream. */
/** @param {bigint} seed @param {bigint} n @returns {[bigint, bigint]} */
function xafRngRange(seed, n) {
  const [s2, r] = xafRngNext(seed);
  return [s2, ((n <= 0n) ? 0n : al_mod(r, n))];
}

/** Select a random element from a list using the pure PRNG stream, returning default if empty. */
/** @template A @param {bigint} seed @param {readonly A[]} xs @param {A} default_ @returns {[bigint, A]} */
function xafRngPickOr(seed, xs, default_) {
  const n = xafListLen(xs);
  const [s2, idx] = xafRngRange(seed, n);
  return [s2, xafNthListOr(xs, idx, default_)];
}

/** Select a random element from a list using the pure PRNG stream. */
/** @template A @param {bigint} seed @param {readonly A[]} xs @returns {[bigint, (A | null)]} */
function xafRngPick(seed, xs) {
  const n = xafListLen(xs);
  const [s2, idx] = xafRngRange(seed, n);
  return [s2, xafNthList(xs, idx)];
}

/** Pool of integer literals emphasizing zero, small values, and signed 61-bit fixnum extremes. */
/** @returns {XafzStrList} */
function xafIntBoundaryPool() {
  return ["0", "1", "-1", "2", "-3", "7", "42", "1000", "1152921504606846975", "-1152921504606846976"];
}

/** Pool of small integer constants used for ADT leaves, struct fields, and stress parameters. */
/** @returns {XafzStrList} */
function xafSmallIntPool() {
  return ["0", "1", "-1", "2", "3", "5", "7", "11", "42", "100"];
}

/** Map an index to a generic arbitrary-precision integer comparison operator. */
/** @param {bigint} idx @returns {string} */
function xafIntCmpOp(idx) {
  return xafNthListOr(["<", "<=", ">", ">=", "="], idx, "<");
}

/** Map an index to a fixnum-specialized comparison operator. */
/** @param {bigint} idx @returns {string} */
function xafFxCmpOp(idx) {
  return xafNthListOr(["fx<", "fx<=", "fx>", "fx>=", "fx="], idx, "fx<");
}

/** Map an index to a generic arbitrary-precision integer binary arithmetic operator. */
/** @param {bigint} idx @returns {string} */
function xafIntBinOp(idx) {
  return xafNthListOr(["+", "-", "*"], idx, "+");
}

/** Map an index to a fixnum-specialized binary arithmetic operator. */
/** @param {bigint} idx @returns {string} */
function xafFxBinOp(idx) {
  return xafNthListOr(["fx+", "fx-", "fx*"], idx, "fx+");
}

/** Map an index to a fixnum-specialized bitwise operator. */
/** @param {bigint} idx @returns {string} */
function xafFxBitOp(idx) {
  return xafNthListOr(["fxand", "fxor", "fxxor"], idx, "fxand");
}

/** Pool of valid shift counts within [0, 63] for fixnum left/right shift testing. */
/** @returns {XafzStrList} */
function xafShiftAmtPool() {
  return ["0", "1", "2", "3", "5", "7", "13", "31", "59"];
}

/** Generate an integer expression leaf, picking an in-scope variable 50% of the time or a boundary constant. */
/** @param {bigint} seed @param {XafzVarList} vars @param {boolean} fixOnly @returns {[bigint, string]} */
function xafGenIntLeaf(seed, vars, fixOnly) {
  const pool = (al_truthy(fixOnly) ? xafFilterFixVars(vars, null, null) : vars);
  const [s2, k] = xafRngRange(seed, 4n);
  if (((!(pool === null)) && (k < 2n))) {
    const [s3, ent] = xafRngPick(s2, pool);
    return [s3, ((!(ent === null)) ? head(ent) : "0")];
  } else {
    return xafRngPickOr(s2, xafIntBoundaryPool(), "0");
  }
}

/**
 * Emit a binary `(op e1 e2)` node whose two operands are generated in order at depth-1, threading the PRNG
 * seed and fresh-variable counter exactly like a hand-written pair of `xaf-gen-int-expr` binds.
 */
// local
/** @param {bigint} seed @param {bigint} depth @param {XafzVarList} vars @param {bigint} vid @param {boolean} fix @param {string} op @returns {[bigint, bigint, string]} */
function xafMGenBinNode(seed, depth, vars, vid, fix, op) {
  const [s1, v1, e1] = xafGenIntExpr(seed, al_wrap((depth - 1n)), vars, vid, fix);
  const [s2, v2, e2] = xafGenIntExpr(s1, al_wrap((depth - 1n)), vars, v1, fix);
  return [s2, v2, ("(" + op + " " + e1 + " " + e2 + ")")];
}

/**
 * Note: xa_lean.aln xal-fix61-expr-p accepts constants, fix-marked vars,
 * fx* binary/unary ops, and (if ...) of fix61 exprs (never let/let* /cond/case inside fx args).
 * Recursively synthesize a random integer/fixnum S-expression with arithmetic, div/mod, bitwise, shifts, unary -, cond, case, let, and shadowing let*.
 */
/** @param {bigint} seed @param {bigint} depth @param {XafzVarList} vars @param {bigint} vid @param {boolean} fixOnly @returns {[bigint, bigint, string]} */
function xafGenIntExpr(seed, depth, vars, vid, fixOnly) {
  if ((depth <= 0n)) {
    const [s2, leaf] = xafGenIntLeaf(seed, vars, fixOnly);
    return [s2, vid, leaf];
  } else {
    const [s2, mode] = xafRngRange(seed, (al_truthy(fixOnly) ? 9n : 13n));
    if ((mode === 0n)) {
      const [s3, leaf] = xafGenIntLeaf(s2, vars, fixOnly);
      return [s3, vid, leaf];
    } else if (((mode === 1n) || (mode === 2n))) {
      const [s3, opIdx] = xafRngRange(s2, 3n);
      return xafMGenBinNode(s3, depth, vars, vid, fixOnly, (al_truthy(fixOnly) ? xafFxBinOp(opIdx) : xafIntBinOp(opIdx)));
    } else if ((mode === 3n)) {
      const [s3, opIdx] = xafRngRange(s2, 5n);
      const cop = (al_truthy(fixOnly) ? xafFxCmpOp(opIdx) : xafIntCmpOp(opIdx));
      return xafzMGenChain(s3(vid), al_wrap((depth - 1n)), vars, fixOnly, c1(c2, t1, t2), s7(v5), [s7, v5, ("(if (" + cop + " " + c1 + " " + c2 + ") " + t1 + " " + t2 + ")")]);
    } else if ((mode === 4n)) {
      const [s3, opIdx] = xafRngRange(s2, 3n);
      return xafMGenBinNode(s3, depth, vars, vid, true, xafFxBinOp(opIdx));
    } else if ((mode === 5n)) {
      const [s3, opIdx] = xafRngRange(s2, 3n);
      return xafMGenBinNode(s3, depth, vars, vid, true, xafFxBitOp(opIdx));
    } else if ((mode === 6n)) {
      const [s3, shDir] = xafRngRange(s2, 2n);
      const [s4, dynR] = xafRngRange(s3, 2n);
      const op = ((shDir === 0n) ? "fxshl" : "fxshr");
      const [s5, v2, e1] = xafGenIntExpr(s4, al_wrap((depth - 1n)), vars, vid, true);
      if ((dynR === 0n)) {
        const [s6, amt] = xafRngPickOr(s5, xafShiftAmtPool(), "0");
        return [s6, v2, ("(" + op + " " + e1 + " " + amt + ")")];
      } else {
        const [s6, leaf] = xafGenIntLeaf(s5, vars, true);
        return [s6, v2, ("(" + op + " " + e1 + " (fxand " + leaf + " 63))")];
      }
    } else if ((mode === 7n)) {
      const [s3, dmR] = xafRngRange(s2, 2n);
      const op = ((dmR === 0n) ? "fx/" : "fxmod");
      const [s4, v2, e1] = xafGenIntExpr(s3, al_wrap((depth - 1n)), vars, vid, true);
      const [s5, dleaf] = xafGenIntLeaf(s4, vars, true);
      return [s5, v2, ("(" + op + " " + e1 + " (if (fx= " + dleaf + " 0) 1 " + dleaf + "))")];
    } else if ((mode === 8n)) {
      const op = (al_truthy(fixOnly) ? "fx-" : "-");
      const [s3, v2, e1] = xafGenIntExpr(s2, al_wrap((depth - 1n)), vars, vid, fixOnly);
      return [s3, v2, ("(" + op + " " + e1 + ")")];
    } else if ((mode === 9n)) {
      const dn = ("v" + al_str(vid));
      const vid1 = al_wrap((vid + 1n));
      const [s3, dmR] = xafRngRange(s2, 2n);
      const op = ((dmR === 0n) ? "/" : "mod");
      const [s4, v2, e1] = xafGenIntExpr(s3, al_wrap((depth - 1n)), vars, vid1, null);
      const [s5, v3, d1] = xafGenIntExpr(s4, al_wrap((depth - 1n)), vars, v2, null);
      return [s5, v3, ("(let ((" + dn + " " + d1 + ")) (if (= " + dn + " 0) " + e1 + " (" + op + " " + e1 + " " + dn + ")))")];
    } else if ((mode === 10n)) {
      const cd = ((depth > 1n) ? al_wrap((depth - 2n)) : 0n);
      const [s3, op1] = xafRngRange(s2, 5n);
      const [s4, op2] = xafRngRange(s3, 5n);
      return xafzMGenChain(s4(vid), cd, vars, null, c1(c2, t1, c3, c4, t2, t3), s11(v8), [s11, v8, ("(cond ((" + xafIntCmpOp(op1) + " " + c1 + " " + c2 + ") " + t1 + ") " + "((" + xafIntCmpOp(op2) + " " + c3 + " " + c4 + ") " + t2 + ") " + "(t " + t3 + "))")]);
    } else if ((mode === 11n)) {
      const cd = ((depth > 1n) ? al_wrap((depth - 2n)) : 0n);
      const [s3, v2, sc] = xafGenIntExpr(s2, cd, vars, vid, true);
      return xafzMGenChain(s3(v2), cd, vars, null, b0(b1, b2, b3), s7(v6), [s7, v6, ("(case (fxand " + sc + " 3) (0 " + b0 + ") (1 " + b1 + ") (2 " + b2 + ") (else " + b3 + "))")]);
    } else {
      const [s3, kind] = xafRngRange(s2, 2n);
      if ((kind === 0n)) {
        const n1 = ("v" + al_str(vid));
        const n2 = ("v" + al_str(al_wrap((vid + 1n))));
        const vid2 = al_wrap((vid + 2n));
        const [s4, f1r] = xafRngRange(s3, 2n);
        const [s5, f2r] = xafRngRange(s4, 2n);
        const f1 = al_bool((f1r === 0n));
        const f2 = al_bool((f2r === 0n));
        const [s6, v3, e1] = xafGenIntExpr(s5, al_wrap((depth - 1n)), vars, vid2, f1);
        const [s7, v4, e2] = xafGenIntExpr(s6, al_wrap((depth - 1n)), vars, v3, f2);
        const vars2 = cons(cons(n1, f1), cons(cons(n2, f2), vars));
        const [s8, v5, bd] = xafGenIntExpr(s7, al_wrap((depth - 1n)), vars2, v4, null);
        return [s8, v5, ("(let ((" + n1 + " " + e1 + ") (" + n2 + " " + e2 + ")) " + bd + ")")];
      } else {
        const n1 = ("v" + al_str(vid));
        const vid1 = al_wrap((vid + 1n));
        const [s4, shR] = xafRngRange(s3, 3n);
        const [s5, f1r] = xafRngRange(s4, 2n);
        const [s6, f2r] = xafRngRange(s5, 2n);
        const f1 = al_bool((f1r === 0n));
        const f2 = al_bool((f2r === 0n));
        const shad = (al_bool((shR === 0n)) && al_bool((!(vars === null))));
        const n2 = (al_truthy(shad) ? head(head(vars)) : ("v" + al_str(vid1)));
        const vid2 = (al_truthy(shad) ? vid1 : al_wrap((vid1 + 1n)));
        const [s7, v3, e1] = xafGenIntExpr(s6, al_wrap((depth - 1n)), vars, vid2, f1);
        const vars1 = cons(cons(n1, f1), vars);
        const [s8, v4, e2] = xafGenIntExpr(s7, al_wrap((depth - 1n)), vars1, v3, f2);
        const vars2 = cons(cons(n2, f2), vars1);
        const [s9, v5, bd] = xafGenIntExpr(s8, al_wrap((depth - 1n)), vars2, v4, null);
        return [s9, v5, ("(let* ((" + n1 + " " + e1 + ") (" + n2 + " " + e2 + ")) " + bd + ")")];
      }
    }
  }
}

/** Synthesize a full typed integer/fixnum fuzz program (f-rec + f-help + fuzz-main) compatible with Lean 4 and AIR-eval oracles. */
/** @param {bigint} seed @returns {[bigint, string]} */
function xafGenIntProg(seed) {
  const hvars = [cons("a", true), cons("b", true)];
  const [s1, rk] = xafRngPickOr(seed, ["1", "2", "3", "5", "7"], "1");
  const [s2, rnRaw] = xafRngRange(s1, 8n);
  const [s3, rinitRaw] = xafRngRange(s2, 11n);
  const [s4, v1, hbody] = xafGenIntExpr(s3, 2n, hvars, 0n, null);
  const [s5, v2, arg1] = xafGenIntExpr(s4, 2n, null, v1, true);
  const [s6, v3, arg2] = xafGenIntExpr(s5, 2n, null, v2, true);
  const [s7, v4, mbody] = xafGenIntExpr(s6, 3n, null, v3, null);
  const rn = al_wrap((rnRaw + 1n));
  const src = stringJoin(
    [
      "(def f-rec ((n i64) (acc i64)) -> i64",
      ("  (if (fx<= n 0) acc (f-rec (fx- n 1) (fx+ acc (fx* n " + rk + ")))))"),
      ("(def f-help ((a i64) (b i64)) " + hbody + ")"),
      ("(def fuzz-main () (+ (f-help " + arg1 + " " + arg2 + ") (+ (f-rec " + al_str(rn) + " " + al_str(rinitRaw) + ") " + mbody + ")))")
    ],
    "\n"
  );
  return [s7, src];
}

/** Recursively synthesize a random FTree ADT literal up to the requested nesting depth. */
/** @param {bigint} seed @param {bigint} depth @returns {[bigint, string]} */
function xafGenFtree(seed, depth) {
  if ((depth <= 0n)) {
    const [s2, kind] = xafRngRange(seed, 3n);
    if ((kind === 0n)) {
      return [s2, "(FZero)"];
    } else {
      const [s3, c] = xafRngPickOr(s2, xafSmallIntPool(), "0");
      return [s3, ("(FLeaf " + c + ")")];
    }
  } else {
    const [s2, kind] = xafRngRange(seed, 4n);
    if ((kind === 0n)) {
      return [s2, "(FZero)"];
    } else if ((kind === 1n)) {
      const [s3, c] = xafRngPickOr(s2, xafSmallIntPool(), "0");
      return [s3, ("(FLeaf " + c + ")")];
    } else {
      const [s3, l] = xafGenFtree(s2, al_wrap((depth - 1n)));
      const [s4, r] = xafGenFtree(s3, al_wrap((depth - 1n)));
      return [s4, ("(FNode " + l + " " + r + ")")];
    }
  }
}

/** Synthesize an ADT/struct/nested-match fuzz program exercising FTree constructors, FPair updates, and wildcards. */
/** @param {bigint} seed @returns {[bigint, string]} */
function xafGenAdtProg(seed) {
  const [s2, w1] = xafRngPickOr(seed, xafSmallIntPool(), "0");
  const [s3, w2] = xafRngPickOr(s2, xafSmallIntPool(), "0");
  const [s4, w3] = xafRngPickOr(s3, xafSmallIntPool(), "0");
  const [s5, w4] = xafRngPickOr(s4, xafSmallIntPool(), "0");
  const [s6, t1] = xafGenFtree(s5, 3n);
  const [s7, t2] = xafGenFtree(s6, 2n);
  const [s8, wildKind] = xafRngRange(s7, 2n);
  const [s9, useUpdate] = xafRngRange(s8, 2n);
  const wildTok = ((wildKind === 0n) ? "_" : "t");
  const pExpr = (
    (useUpdate === 0n)
      ? ("(make-fpair " + w1 + " " + w2 + ")")
      : ("(fpair-with-a (make-fpair " + w1 + " " + w2 + ") " + w3 + ")")
  );
  const src = stringJoin(
    [
      "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
      "(struct FPair (a i64) (b i64))",
      "(def eval-ft ((tr FTree)) -> i64",
      "  (match tr",
      ("    ((FZero) " + w1 + ")"),
      "    ((FLeaf v) v)",
      ("    ((FNode (FLeaf x) (FLeaf y)) (+ " + w2 + " (+ x y)))"),
      ("    ((FNode (FLeaf x) _) (+ " + w3 + " x))"),
      "    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
      "(def mix-fp ((p FPair) (k i64)) -> i64",
      "  (+ (fpair-a p) (+ (fpair-b p) k)))",
      "(def nested-chk ((tr FTree)) -> i64",
      "  (match tr",
      ("    ((FNode (FNode (FLeaf a) _) _) (+ a " + w4 + "))"),
      "    ((FNode _ (FLeaf b)) b)",
      "    ((FLeaf v) v)",
      ("    (" + wildTok + " " + w1 + ")))"),
      "(def fuzz-main () -> i64",
      ("  (let* ((tr1 " + t1 + ")"),
      ("         (tr2 " + t2 + ")"),
      ("         (fp " + pExpr + "))"),
      "    (+ (eval-ft tr1) (+ (nested-chk tr2) (mix-fp fp (eval-ft tr2))))))"
    ],
    "\n"
  );
  return [s9, src];
}

/**
 * Synthesize a -O2 stress program covering lexical shadowing, closure capture, FBIP vector loops, aliasing, real XMM/GPR LICM hoisting, and LICM hygiene bailout.
 * Avoids reserved __xa_licm_0 naming when generating programs destined for the JIT batch harness.
 */
/** @param {bigint} seed @param {boolean} forJit @returns {[bigint, string]} */
function xafGenO2StressProgEx(seed, forJit) {
  const [s2, nRaw] = xafRngRange(seed, 20n);
  const [s3, itRaw] = xafRngRange(s2, 35n);
  const [s4, k1] = xafRngPickOr(s3, xafSmallIntPool(), "0");
  const [s5, k2] = xafRngPickOr(s4, xafSmallIntPool(), "0");
  const [s6, k3] = xafRngPickOr(s5, xafSmallIntPool(), "0");
  const [s7, licmN] = xafRngRange(s6, 15n);
  const vlen = al_wrap((8n + nRaw));
  const iters = al_wrap((12n + itRaw));
  const ln = al_wrap((3n + licmN));
  const guardVar = (al_truthy(forJit) ? "licm-tmp" : "__xa_licm_0");
  const src = stringJoin(
    [
      "(def- o2-let-shad ((x i64) (y i64) (z i64) g)",
      "  (let ((a (cons x y)) (fx+ g))",
      "    (fx+ (fx+ x y) (fx+ (car a) z))))",
      "(def- o2-let-clo ((x i64) (k i64))",
      "  (let* ((a (cons x k))",
      "         (f (let ((c (car a))) (lambda (u) (+ u c))))",
      "         (k (fx+ k 7)))",
      "    (list (funcall f k) (cdr a))))",
      "(def- o2-iv-loop ((i i64) (n i64) (v i64-vec) (m i64)) -> i64-vec",
      "  (if (fx>= i n) v",
      "    (o2-iv-loop (fx+ i 1) n (i64-vec-set v (fxmod i m) (fx+ i 1)) m)))",
      "(def- o2-fv-loop ((i i64) (n i64) (v f64-vec) (m i64)) -> f64-vec",
      "  (if (fx>= i n) v",
      "    (o2-fv-loop (fx+ i 1) n (f64-vec-set v (fxmod i m) (f64 (fx+ i 2))) m)))",
      "(def- o2-vv-loop ((i i64) (n i64) (v vec) (m i64)) -> vec",
      "  (if (fx>= i n) v",
      "    (o2-vv-loop (fx+ i 1) n (vec-set v (fxmod i m) (fx+ i 3)) m)))",
      "(def- o2-mk-f64-list ((n i64) (acc list)) -> list",
      "  (if (fx<= n 0) acc (o2-mk-f64-list (fx- n 1) (cons (f64 1) acc))))",
      "(def- o2-vec-sum ((v vec) (i i64) (n i64) (acc i64)) -> i64",
      "  (if (fx>= i n) acc (o2-vec-sum v (fx+ i 1) n (fx+ acc (vec-ref v i)))))",
      "(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
      "  (if (fx<= n 0) (f64->int a)",
      "    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
      "(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
      "  (if (fx>= i n) acc",
      "    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
      "(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
      "  (if (fx<= n 0) (f64->int a)",
      ("    (let ((" + guardVar + " (f64+ a (f64 1))))"),
      ("      (o2-licm-guard (f64+ (f64- (f64+ " + guardVar + " " + guardVar + ") a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))"),
      "(def fuzz-main ()",
      ("  (let* ((sh (o2-let-shad " + k1 + " " + k2 + " " + k3 + " (lambda (u v) (+ u (* v 2)))))"),
      ("         (cl (o2-let-clo " + k1 + " " + k2 + "))"),
      ("         (iv0 (i64-vec-make " + al_str(vlen) + " 5))"),
      ("         (iv1 (o2-iv-loop 0 " + al_str(iters) + " iv0 " + al_str(vlen) + "))"),
      ("         (fv0 (f64-vec-from-list (o2-mk-f64-list " + al_str(vlen) + " nil)))"),
      ("         (fv1 (o2-fv-loop 0 " + al_str(iters) + " fv0 " + al_str(vlen) + "))"),
      "         (vv0 (vec 0 0 0 0 0 0 0 0))",
      ("         (vv1 (o2-vv-loop 0 " + al_str(iters) + " vv0 8))"),
      "         (al0 (i64-vec-make 4 7))",
      "         (al1 (o2-iv-loop 0 4 al0 4))",
      ("         (lh (o2-licm-hoist (f64 0) (f64 " + k1 + ") (f64 " + k2 + ") " + al_str(ln) + "))"),
      ("         (lg (o2-licm-gpr 0 " + al_str(ln) + " " + k3 + " iv1 0))"),
      ("         (lgr (o2-licm-guard (f64 0) (f64 " + k1 + ") (f64 " + k2 + ") " + al_str(ln) + ")))"),
      "    (list sh cl (i64-vec-sum iv1) (f64->int (f64-vec-sum fv1))",
      "          (o2-vec-sum vv1 0 8 0) (i64-vec-ref al0 0) (i64-vec-ref al1 0) lh lg lgr)))"
    ],
    "\n"
  );
  return [s7, src];
}

/** Synthesize the default AOT -O2 stress program (including __xa_licm_0 collision testing). */
/** @param {bigint} seed @returns {[bigint, string]} */
function xafGenO2StressProg(seed) {
  return xafGenO2StressProgEx(seed, null);
}

/** Pool of out-of-bounds and fixnum-extreme indices for adversarial bounds-check fuzzing. */
/** @returns {XafzStrList} */
function xafAdvOobPool() {
  return ["1000", "-1000", "99", "-99", "1152921504606846975", "-1152921504606846976"];
}

/** Pool of ill-typed runtime values used to provoke dynamic type-tag errors under xa-try. */
/** @returns {XafzStrList} */
function xafAdvBadPool() {
  return ["0", "nil", "t", "(vec 1 2)", "'(1 2)", "(f64 1)"];
}

/** Synthesize one adversarial xa-try check probing OOB indexing or wrong-type string/vector operations. */
/** @param {bigint} seed @param {bigint} idx @returns {[bigint, string]} */
function xafAdvPickOne(seed, idx) {
  const [s2, oob] = xafRngPickOr(seed, xafAdvOobPool(), "1000");
  const [s3, bad] = xafRngPickOr(s2, xafAdvBadPool(), "0");
  const [s4, kind] = xafRngRange(s3, 14n);
  const expr = (() => {
    switch (kind) {
      case 0n:
      {
        return ("(adv-err-p (xa-try (lambda () (string-ref \"a\" " + oob + "))))");
      }
      case 1n:
      {
        return ("(adv-err-p (xa-try (lambda () (char-code-at \"abc\" " + oob + "))))");
      }
      case 2n:
      {
        return ("(adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) " + oob + "))))");
      }
      case 3n:
      {
        return ("(adv-err-p (xa-try (lambda () (i64-vec-ref (i64-vec-make 2 7) " + oob + "))))");
      }
      case 4n:
      {
        return ("(adv-err-p (xa-try (lambda () (f64-vec-ref (f64-vec-from-list (list (f64 1) (f64 1))) " + oob + "))))");
      }
      case 5n:
      {
        return ("(stringp (substring \"abc\" " + oob + " 2))");
      }
      case 6n:
      {
        return ("(adv-err-p (xa-try (lambda () (string-ref (adv-dyn " + bad + ") 0))))");
      }
      case 7n:
      {
        return ("(adv-err-p (xa-try (lambda () (substring (adv-dyn " + bad + ") 0 1))))");
      }
      case 8n:
      {
        return ("(adv-err-p (xa-try (lambda () (string-length (adv-dyn " + bad + ")))))");
      }
      case 9n:
      {
        return ("(adv-err-p (xa-try (lambda () (char-code (adv-dyn " + bad + ")))))");
      }
      case 10n:
      {
        return ("(adv-err-p (xa-try (lambda () (string-downcase (adv-dyn " + bad + ")))))");
      }
      case 11n:
      {
        return ("(adv-err-p (xa-try (lambda () (string-append (adv-dyn " + bad + ") \"x\"))))");
      }
      case 12n:
      {
        return ("(adv-err-p (xa-try (lambda () (string-eq-at (adv-dyn " + bad + ") 0 \"a\"))))");
      }
      default:
      {
        return ("(adv-err-p (xa-try (lambda () (string-find (adv-dyn " + bad + ") \"a\" 0))))");
      }
    }
  })();
  return [s4, expr];
}

/** Generate a list of k adversarial safety check expressions for a single fuzz program. */
/** @param {bigint} seed @param {bigint} k @param {XafzStrList} acc @returns {[bigint, XafzStrList]} */
function xafAdvGenList(seed, k, acc) {
  if ((k <= 0n)) {
    return [seed, reverse(acc)];
  } else {
    const [s2, e] = xafAdvPickOne(seed, k);
    return xafAdvGenList(s2, al_wrap((k - 1n)), cons(e, acc));
  }
}

/** Synthesize a !try adversarial safety program pairing mandatory core probes with randomized OOB/type checks. */
/** @param {bigint} seed @returns {[bigint, string]} */
function xafGenAdvProg(seed) {
  const [s2, checks] = xafAdvGenList(seed, 7n, null);
  const allChks = cons(
    "(adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))",
    cons(
      "(adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))",
      cons(
        "(adv-err-p (xa-try (lambda () (symbol-to-string (adv-dyn 0)))))",
        cons("(adv-err-p (xa-try (lambda () (string-to-number (adv-dyn 0)))))", checks)
      )
    )
  );
  const src = stringJoin(
    [
      "(def adv-dyn (x) x)",
      "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
      "(def fuzz-main () !try",
      ("  (list " + stringJoin(allChks, " ") + "))")
    ],
    "\n"
  );
  return [s2, src];
}

/** Pool of large f64 factors whose product overflows fixnum into BigInt during f64->int conversion. */
/** @returns {XafzStrList} */
function xafBigF64MulPool() {
  return ["1500000000", "2000000000", "2500000000", "3000000000", "4000000000", "-2000000000", "-3000000000"];
}

/** Pool of small prime multipliers for closure and multi-value stress expressions. */
/** @returns {XafzStrList} */
function xafSmallCoefPool() {
  return ["2", "3", "5", "7", "11"];
}

/** First disjoint pool of string keys for HAMT map put/get/del stress. */
/** @returns {XafzStrList} */
function xafStrKeyPoolA() {
  return ["\"ka\"", "\"alpha\"", "\"k0\"", "\"red\""];
}

/** Second disjoint pool of string keys for HAMT map put/get/del stress. */
/** @returns {XafzStrList} */
function xafStrKeyPoolB() {
  return ["\"kb\"", "\"beta\"", "\"k1\"", "\"blue\""];
}

/** Third disjoint pool of string keys for HAMT map put/get/del stress. */
/** @returns {XafzStrList} */
function xafStrKeyPoolC() {
  return ["\"kc\"", "\"gamma\"", "\"k2\"", "\"green\""];
}

/** First disjoint pool of integer keys for HAMT map put/get/del stress. */
/** @returns {XafzStrList} */
function xafIntKeyPoolA() {
  return ["-7", "-3", "101", "505"];
}

/** Second disjoint pool of integer keys for HAMT map put/get/del stress. */
/** @returns {XafzStrList} */
function xafIntKeyPoolB() {
  return ["77", "202", "999", "-42"];
}

/** Synthesize a comprehensive stress program targeting builtin shadowing, closures, multi-values, HAMT maps, f64->int BigInt, and GC64K TCO. */
/** @param {bigint} seed @returns {[bigint, string]} */
function xafGenJitStressProg(seed) {
  const [s1, k1] = xafRngPickOr(seed, xafSmallIntPool(), "0");
  const [s2, k2] = xafRngPickOr(s1, xafSmallIntPool(), "0");
  const [s3, k3] = xafRngPickOr(s2, xafSmallIntPool(), "0");
  const [s4, c1] = xafRngPickOr(s3, xafSmallCoefPool(), "2");
  const [s5, c2] = xafRngPickOr(s4, xafSmallCoefPool(), "2");
  const [s6, c3] = xafRngPickOr(s5, xafSmallCoefPool(), "2");
  const [s7, sk1] = xafRngPickOr(s6, xafStrKeyPoolA(), "\"ka\"");
  const [s8, sk2] = xafRngPickOr(s7, xafStrKeyPoolB(), "\"kb\"");
  const [s9, sk3] = xafRngPickOr(s8, xafStrKeyPoolC(), "\"kc\"");
  const [s10, ik1] = xafRngPickOr(s9, xafIntKeyPoolA(), "-7");
  const [s11, ik2] = xafRngPickOr(s10, xafIntKeyPoolB(), "77");
  const [s12, bigMul] = xafRngPickOr(s11, xafBigF64MulPool(), "1500000000");
  const [s13, mvRaw] = xafRngRange(s12, 12n);
  const [s14, itRaw] = xafRngRange(s13, 141n);
  const [s15, topShKind] = xafRngRange(s14, 2n);
  const [s16, biShKind] = xafRngRange(s15, 2n);
  const mvN = al_wrap((4n + mvRaw));
  const tcoIters = al_wrap((120n + itRaw));
  const topShDef = (
    (topShKind === 0n)
      ? "(def i64-vec-len (x) (cat \"sh:\" (str x)))"
      : "(def i64-vec-len (x) (list \"sh\" x (+ x 1)))"
  );
  const biClo = (
    (biShKind === 0n)
      ? ("(lambda (v) (cat \"v:\" (str (+ (* v " + c1 + ") " + c2 + "))))")
      : ("(lambda (v) (+ (* v " + c1 + ") " + c2 + "))")
  );
  const src = stringJoin(
    [
      topShDef,
      ("(def error (x) (if (numberp x) (+ x " + k1 + ") 0))"),
      "(def- f-id (v) v)",
      "(def f-typed-id ((n int)) -> int n)",
      "(def f-shad-bi (vec-len x) (vec-len x))",
      "(def f-shad-fx (fx+ x y) (fx+ x y))",
      "(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
      "(def- f-mv2 ((a i64) (b i64))",
      "  (values (+ a b) (- a b)))",
      "(def- f-mv3 ((n i64) (s i64) (p i64))",
      "  (if (fx<= n 0)",
      "    (values s p (+ s p))",
      ("    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n " + c2 + ")))))"),
      "(def- f-mk-clo ((base i64) (mult i64))",
      "  (let ((tag (cons base mult)))",
      "    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
      "(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
      "  (if (fx>= i n)",
      "    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
      "    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
      "           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
      "           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
      "      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
      "(def fuzz-main ()",
      ("  (bind (mv-a mv-b) (f-mv2 " + k1 + " " + k2 + ")"),
      ("    (bind (mv-s mv-p mv-t) (f-mv3 " + al_str(mvN) + " mv-a mv-b)"),
      ("      (let* ((sh-top (f-id (i64-vec-len " + k2 + ")))"),
      ("             (sh-err (if nil \"dead\" (error " + k3 + ")))"),
      ("             (sh-bi (f-shad-bi " + biClo + " " + k1 + "))"),
      ("             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v " + c3 + "))) " + k2 + " " + k3 + "))"),
      ("             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id " + k2 + ")))"),
      ("             (clo (f-mk-clo " + k1 + " " + c2 + "))"),
      ("             (fc1 (funcall clo " + k2 + " " + k3 + "))"),
      ("             (fc2 (apply clo (list " + k3 + " " + k1 + ")))"),
      ("             (m0 (map " + sk1 + " " + k1 + " " + ik1 + " " + k2 + "))"),
      ("             (m1 (put (put m0 " + sk2 + " " + k3 + ") " + ik2 + " (+ " + k1 + " " + k2 + ")))"),
      ("             (m2 (del m1 " + sk1 + "))"),
      ("             (m3 (put (del m2 " + ik1 + ") " + sk3 + " (+ " + k2 + " " + k3 + ")))"),
      ("             (m-res (list (get m0 " + sk1 + ") (has m2 " + sk1 + ") (has m1 " + sk1 + ")"),
      ("                          (get m3 " + sk2 + ") (get m3 " + sk3 + ") (has m3 " + ik1 + ")"),
      ("                          (get m3 " + ik2 + ") (len m3)))"),
      ("             (fi-sm (f64->int (f64+ (f64 " + k1 + ") (f64* (f64 " + k2 + ") (f64 " + c3 + ")))))"),
      ("             (ii-sm (int (f64- (f64 " + k3 + ") (f64 " + k1 + "))))"),
      ("             (fb-big (f64* (f64 1000000000) (f64 " + bigMul + ")))"),
      "             (bi1 (f64->int fb-big))",
      "             (bi2 (int fb-big))",
      ("             (bi-res (list bi1 (+ bi1 " + k1 + ") bi2 (- bi2 " + k2 + ") (+ bi1 bi2)))"),
      ("             (tco-res (f-gc-tco 0 " + al_str(tcoIters) + " nil (vec 0 0 0 0) (map) 0)))"),
      "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
      "              (list mv-a mv-b mv-s mv-p mv-t)",
      "              (list fc1 fc2) m-res",
      "              (list fi-sm ii-sm) bi-res tco-res)))))"
    ],
    "\n"
  );
  return [s16, src];
}

/** Synthesize a randomized Wave-2 fuzz program covering module/import, generic data/struct, !unique, contracts, match :when/or, defmacro, packed vectors, f64 NaN/Inf, catch-return, and !actors. */
/** @param {bigint} seed @returns {[bigint, string]} */
function xafGenWave2Prog(seed) {
  const [s1, k1Raw] = xafRngRange(seed, 25n);
  const [s2, k2Raw] = xafRngRange(s1, 20n);
  const [s3, bvRaw] = xafRngRange(s2, 30n);
  const [s4, thRaw] = xafRngRange(s3, 20n);
  const [s5, bkind] = xafRngRange(s4, 3n);
  const [s6, cr1Raw] = xafRngRange(s5, 12n);
  const [s7, cr2Raw] = xafRngRange(s6, 12n);
  const [s8, actRaw] = xafRngRange(s7, 50n);
  const [s9, u8Raw] = xafRngRange(s8, 100n);
  const [s10, i32Raw] = xafRngRange(s9, 25n);
  const [s11, f32Raw] = xafRngRange(s10, 5n);
  const k1 = al_wrap((k1Raw + 1n));
  const k2 = al_wrap((k2Raw + 1n));
  const bv = al_wrap((bvRaw + 1n));
  const th = al_wrap((thRaw + 1n));
  const boxExpr = (() => {
    switch (bkind) {
      case 0n:
      {
        return "(WEmpty)";
      }
      case 1n:
      {
        return ("(WFull " + al_str(bv) + ")");
      }
      default:
      {
        return ("(WAlt " + al_str(bv) + ")");
      }
    }
  })();
  const actV = al_wrap((actRaw + 1n));
  const i32V = al_wrap((i32Raw - 10n));
  const f32V = al_wrap((f32Raw + 1n));
  const src = stringJoin(
    [
      "(module w2m",
      "  (export add-k mk-pair)",
      "  (def add-k ((x i64) (k i64)) -> i64",
      "    (requires (>= k 0))",
      "    (ensures (>= result x))",
      "    (+ x k))",
      "  (def mk-pair ((v i64)) -> (list i64)",
      "    (list v (+ v 1))))",
      "(import w2m :as wm)",
      "(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
      "(struct (WPair a b) (fst a) (snd b))",
      "(defmacro w2-twice (x)",
      "  `(let ((g# ,x)) (+ g# g#)))",
      "(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
      "  (if (fx>= i n) v",
      "    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
      "      (w2-uniq-sum v2 (fx+ i 1) n))))",
      "(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
      "  (vec-set v 0 (+ (vec-ref v 0) d)))",
      "(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
      "  (match b",
      "    ((WEmpty) -1)",
      "    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
      "    ((or (WFull x) (WAlt x)) x)))",
      "(def w2-catch ((n i64)) -> i64",
      "  (catch-return",
      "    (if (> n 5) (return-val (* n 3)) nil)",
      "    (+ n 1)))",
      "(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
      "  (send parent (+ x 100)))",
      "(def fuzz-main () !actors",
      ("  (let* ((m1 (wm/add-k " + al_str(k1) + " " + al_str(k2) + "))"),
      ("         (m2 (car (wm/mk-pair " + al_str(k1) + ")))"),
      ("         (p (make-wpair " + al_str(k1) + " " + al_str(k2) + "))"),
      ("         (mg1 (w2-match-guard " + boxExpr + " " + al_str(th) + "))"),
      ("         (mg2 (w2-match-guard (WAlt " + al_str(al_wrap((th + 5n))) + ") " + al_str(th) + "))"),
      ("         (mc (w2-twice " + al_str(k2) + "))"),
      "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
      "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
      ("         ((pv0 (!vec i64)) (vec " + al_str(k1) + " " + al_str(k2) + "))"),
      ("         ((pv1 (!vec i64)) (w2-uniq-bump pv0 " + al_str(k2) + "))"),
      ("         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 " + al_str(f32V) + ")))"),
      ("         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 " + al_str(i32V) + "))"),
      ("         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 " + al_str(u8Raw) + "))"),
      "         (inf (f64/ (f64 1) (f64 0)))",
      "         (ninf (f64/ (f64 -1) (f64 0)))",
      "         (nan (f64/ (f64 0) (f64 0)))",
      "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
      "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
      ("         (cr (list (w2-catch " + al_str(cr1Raw) + ") (w2-catch " + al_str(cr2Raw) + ")))"),
      ("         (w (spawn w2-act-worker (list (self) " + al_str(actV) + ")))"),
      "         (ar (recv)))",
      "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mc",
      "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
      "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
    ],
    "\n"
  );
  return [s11, src];
}

/** Return curated regression cases 0-3 covering fixnum/BigInt boundaries, ADTs/structs, -O2 stress, and safety traps. */
// local
/** @returns {XafzCuratedList} */
function xafCuratedCasesCore() {
  return [
    [
      0n,
      "curated-int-boundary",
      stringJoin(
        [
          "(def f-help ((a i64) (b i64)) -> i64",
          "  (if (fx< a b) (fx+ a 1) (fx- b 1)))",
          "(def fuzz-main ()",
          "  (let* ((x 1152921504606846975)",
          "         (y (- 0 1152921504606846976))",
          "         (z (fx+ x 1)))",
          "    (+ (+ x y) (+ z (f-help x 0)))))"
        ],
        "\n"
      )
    ],
    [
      1n,
      "curated-adt-struct",
      stringJoin(
        [
          "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
          "(struct FPair (a i64) (b i64))",
          "(def eval-ft ((tr FTree)) -> i64",
          "  (match tr",
          "    ((FZero) 0)",
          "    ((FLeaf v) v)",
          "    ((FNode (FLeaf x) (FLeaf y)) (+ x y))",
          "    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
          "(def fuzz-main () -> i64",
          "  (let ((p (fpair-with-a (make-fpair 10 20) 30))",
          "        (tr (FNode (FLeaf 7) (FNode (FLeaf 8) (FZero)))))",
          "    (match tr",
          "      ((FNode (FLeaf a) (FNode (FLeaf b) _)) (+ (+ a b) (+ (fpair-a p) (fpair-b p))))",
          "      (t (eval-ft tr)))))"
        ],
        "\n"
      )
    ],
    [
      2n,
      "curated-o2-stress",
      stringJoin(
        [
          "(def- o2-shad ((x i64) (y i64) (z i64) g)",
          "  (let ((a (cons x y)) (fx+ g))",
          "    (fx+ (fx+ x y) (fx+ (car a) z))))",
          "(def- o2-iv ((i i64) (n i64) (v i64-vec)) -> i64-vec",
          "  (if (fx>= i n) v (o2-iv (fx+ i 1) n (i64-vec-set v i (fx* i 2)))))",
          "(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
          "  (if (fx<= n 0) (f64->int a)",
          "    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
          "(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
          "  (if (fx>= i n) acc",
          "    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
          "(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
          "  (if (fx<= n 0) (f64->int a)",
          "    (let ((__xa_licm_0 (f64+ a (f64 1))))",
          "      (o2-licm-guard (f64+ (f64- (f64+ __xa_licm_0 __xa_licm_0) a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))",
          "(def fuzz-main ()",
          "  (let ((v (o2-iv 0 10 (i64-vec-make 10 0))))",
          "    (list (o2-shad 3 4 5 (lambda (u v) (+ u (* v 2)))) (i64-vec-sum v)",
          "          (o2-licm-hoist (f64 0) (f64 3) (f64 5) 4)",
          "          (o2-licm-gpr 0 6 3 v 0)",
          "          (o2-licm-guard (f64 0) (f64 3) (f64 5) 4))))"
        ],
        "\n"
      )
    ],
    [
      3n,
      "curated-adv-safety",
      stringJoin(
        [
          "(def adv-dyn (x) x)",
          "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
          "(def fuzz-main () !try",
          "  (list",
          "    (adv-err-p (xa-try (lambda () (string-ref \"a\" 1000))))",
          "    (adv-err-p (xa-try (lambda () (string-ref \"a\" -1000))))",
          "    (adv-err-p (xa-try (lambda () (string-ref (adv-dyn 0) 0))))",
          "    (adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))",
          "    (adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))",
          "    (adv-err-p (xa-try (lambda () (substring (adv-dyn 0) 0 1))))",
          "    (adv-err-p (xa-try (lambda () (char-code-at \"abc\" 99))))",
          "    (adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) 9))))))"
        ],
        "\n"
      )
    ]
  ];
}

/** Return curated regression case 4 covering closures, builtin shadowing, HAMT maps, multi-value returns, and GC64K TCO. */
// local
/** @returns {XafzCuratedList} */
function xafCuratedCasesJit() {
  return [
    [
      4n,
      "curated-jit-shadow-hamt-mv",
      stringJoin(
        [
          "(def i64-vec-len (x) (cat \"sh:\" (str x)))",
          "(def error (x) (if (numberp x) (+ x 11) 0))",
          "(def- f-id (v) v)",
          "(def f-typed-id ((n int)) -> int n)",
          "(def f-shad-bi (vec-len x) (vec-len x))",
          "(def f-shad-fx (fx+ x y) (fx+ x y))",
          "(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
          "(def- f-mv2 ((a i64) (b i64)) (values (+ a b) (- a b)))",
          "(def- f-mv3 ((n i64) (s i64) (p i64))",
          "  (if (fx<= n 0) (values s p (+ s p))",
          "    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n 3)))))",
          "(def- f-mk-clo ((base i64) (mult i64))",
          "  (let ((tag (cons base mult)))",
          "    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
          "(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
          "  (if (fx>= i n)",
          "    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
          "    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
          "           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
          "           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
          "      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
          "(def fuzz-main ()",
          "  (bind (mv-a mv-b) (f-mv2 17 5)",
          "    (bind (mv-s mv-p mv-t) (f-mv3 10 mv-a mv-b)",
          "      (let* ((sh-top (f-id (i64-vec-len 42)))",
          "             (sh-err (if nil \"dead\" (error 9)))",
          "             (sh-bi (f-shad-bi (lambda (v) (cat \"v:\" (str (+ v 5)))) 7))",
          "             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v 3))) 4 6))",
          "             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id 7)))",
          "             (clo (f-mk-clo 10 3))",
          "             (fc1 (funcall clo 4 5))",
          "             (fc2 (apply clo (list 6 7)))",
          "             (m0 (map \"alpha\" 10 -7 20))",
          "             (m1 (put (put m0 \"beta\" 30) 202 40))",
          "             (m2 (del m1 \"alpha\"))",
          "             (m3 (put (del m2 -7) \"gamma\" 50))",
          "             (m-res (list (get m0 \"alpha\") (has m2 \"alpha\") (has m1 \"alpha\")",
          "                          (get m3 \"beta\") (get m3 \"gamma\") (has m3 -7)",
          "                          (get m3 202) (len m3)))",
          "             (fi-sm (f64->int (f64+ (f64 7) (f64* (f64 11) (f64 3)))))",
          "             (ii-sm (int (f64- (f64 42) (f64 17))))",
          "             (fb-big (f64* (f64 1000000000) (f64 2000000000)))",
          "             (bi1 (f64->int fb-big))",
          "             (bi2 (int fb-big))",
          "             (bi-res (list bi1 (+ bi1 1) bi2 (+ bi2 2) (+ bi1 bi2)))",
          "             (tco-res (f-gc-tco 0 180 nil (vec 0 0 0 0) (map) 0)))",
          "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
          "              (list mv-a mv-b mv-s mv-p mv-t)",
          "              (list fc1 fc2) m-res",
          "              (list fi-sm ii-sm) bi-res tco-res)))))"
        ],
        "\n"
      )
    ]
  ];
}

/** Return curated regression case 5 covering Wave-2 modules, generics, !unique, contracts, macros, packed vecs, and actors. */
// local
/** @returns {XafzCuratedList} */
function xafCuratedCasesWave2() {
  return [
    [
      5n,
      "curated-wave2",
      stringJoin(
        [
          "(module w2m",
          "  (export add-k mk-pair)",
          "  (def add-k ((x i64) (k i64)) -> i64",
          "    (requires (>= k 0))",
          "    (ensures (>= result x))",
          "    (+ x k))",
          "  (def mk-pair ((v i64)) -> (list i64)",
          "    (list v (+ v 1))))",
          "(import w2m :as wm)",
          "(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
          "(struct (WPair a b) (fst a) (snd b))",
          "(defmacro w2-twice (x)",
          "  `(let ((g# ,x)) (+ g# g#)))",
          "(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
          "  (if (fx>= i n) v",
          "    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
          "      (w2-uniq-sum v2 (fx+ i 1) n))))",
          "(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
          "  (vec-set v 0 (+ (vec-ref v 0) d)))",
          "(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
          "  (match b",
          "    ((WEmpty) -1)",
          "    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
          "    ((or (WFull x) (WAlt x)) x)))",
          "(def w2-catch ((n i64)) -> i64",
          "  (catch-return",
          "    (if (> n 5) (return-val (* n 3)) nil)",
          "    (+ n 1)))",
          "(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
          "  (send parent (+ x 100)))",
          "(def fuzz-main () !actors",
          "  (let* ((m1 (wm/add-k 10 5))",
          "         (m2 (car (wm/mk-pair 7)))",
          "         (p (make-wpair 3 4))",
          "         (mg1 (w2-match-guard (WFull 20) 10))",
          "         (mg2 (w2-match-guard (WAlt 5) 10))",
          "         (mg3 (w2-match-guard (WEmpty) 10))",
          "         (mc (w2-twice 6))",
          "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
          "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
          "         ((pv0 (!vec i64)) (vec 10 20))",
          "         ((pv1 (!vec i64)) (w2-uniq-bump pv0 5))",
          "         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 2)))",
          "         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 5))",
          "         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 25))",
          "         (inf (f64/ (f64 1) (f64 0)))",
          "         (ninf (f64/ (f64 -1) (f64 0)))",
          "         (nan (f64/ (f64 0) (f64 0)))",
          "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
          "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
          "         (cr (list (w2-catch 10) (w2-catch 3)))",
          "         (w (spawn w2-act-worker (list (self) 23)))",
          "         (ar (recv)))",
          "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mg3 mc",
          "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
          "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
        ],
        "\n"
      )
    ]
  ];
}

/** Return the 6 deterministic curated regression programs run under --self-test across all generator families. */
/** @returns {XafzCuratedList} */
function xafCuratedCases() {
  return append(xafCuratedCasesCore(), append(xafCuratedCasesJit(), xafCuratedCasesWave2()));
}

/** Locate an executable Lean 4 binary from an explicit path (failing closed without fallback) or owner-verified host installs/PATH. */
/** @param {(string | null)} explicit @caps (!fs-ro !exec !try) @returns {(string | null)} */
function xafResolveLean(explicit) {
  if ((!(explicit === null))) {
    if (al_truthy(xafExecutableP(explicit))) {
      return explicit;
    } else {
      return null;
    }
  } else {
    const shCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
    const ex = sysExec(["/bin/sh", "-c", shCmd], "");
    const found = ((nth(0n, ex) === 0n) ? xafTrim(nth(1n, ex)) : "");
    if (((al_len(found) > 0n) && al_truthy(xafExecutableP(found)))) {
      return found;
    } else if (al_truthy(xafExecutableP("/usr/local/bin/lean"))) {
      return "/usr/local/bin/lean";
    } else if (al_truthy(xafExecutableP("/usr/bin/lean"))) {
      return "/usr/bin/lean";
    } else {
      return null;
    }
  }
}

/** Execute a subprocess under a bounded wall timeout and classify exit codes into ok output, timeout, failure, or signal crash. */
/** @param {XafzStrList} argv @param {string} label @caps !exec @returns {[boolean, string]} */
function xafRunCmd(argv, label) {
  const res = sysExec(cons("timeout", cons("-k", cons("5", cons("120", argv)))), "");
  const rc = nth(0n, res);
  const out = nth(1n, res);
  const err = nth(2n, res);
  if ((rc === 124n)) {
    return [null, (label + " TIMEOUT (120s) out=" + xafTrunc(out, 160n) + " err=" + xafTrunc(err, 160n))];
  } else if (((rc < 0n) || (rc >= 128n))) {
    return [null, (label + " SIGNAL CRASH rc=" + al_str(rc) + " out=" + xafTrunc(out, 160n) + " err=" + xafTrunc(err, 160n))];
  } else if ((!(rc === 0n))) {
    return [null, (label + " failed rc=" + al_str(rc) + " out=" + xafTrunc(out, 160n) + " err=" + xafTrunc(err, 160n))];
  } else {
    return [true, out];
  }
}

/** Parenthesize negative integer literals so they parse unambiguously in Lean 4 theorem statements. */
/** @param {string} s @returns {string} */
function xafFormatLeanInt(s) {
  if (((al_len(s) > 0n) && (al_at(s, 0n) === 45n))) {
    return ("(" + s + ")");
  } else {
    return s;
  }
}

/** Scan to the next LF byte without calling a predicate for each byte; preserve the end-of-input sentinel. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xafFindNl(s, i, n) {
  const hit = bytesFindByte(s, i, 10n);
  if (((hit < 0n) || (hit >= n))) {
    return n;
  } else {
    return hit;
  }
}

/** Whitelist standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound) for oracle proofs. */
/** @param {string} ax @returns {boolean} */
function xafAllowedAxiomP(ax) {
  return (al_equal(ax, "propext") || (al_equal(ax, "Classical.choice") || al_equal(ax, "Quot.sound")));
}

/** Validate every comma-separated axiom name reported by Lean's #print axioms against the whitelist. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {XafzOkAny} */
function xafCheckAxiomsCsv(s, i, n) {
  if ((i > n)) {
    return cons(true, null);
  } else {
    const comma = stringFind(s, ",", i);
    const end = ((comma < 0n) ? n : comma);
    const item = xafTrim(al_sub(s, i, end));
    const nxt = ((comma < 0n) ? al_wrap((n + 1n)) : al_wrap((comma + 1n)));
    if ((al_len(item) === 0n)) {
      return xafCheckAxiomsCsv(s, nxt, n);
    } else if (al_truthy(xafAllowedAxiomP(item))) {
      return xafCheckAxiomsCsv(s, nxt, n);
    } else {
      return cons(null, item);
    }
  }
}

/** Scan Lean 4 output line by line to reject warnings/forbidden axioms and require an oracle_match axiom report. */
/** @param {string} text @param {bigint} i @param {bigint} n @param {boolean} foundOk @returns {XafzOkAny} */
function xafVerifyOracleAxiomsLoop(text, i, n, foundOk) {
  if ((i >= n)) {
    if (al_truthy(foundOk)) {
      return cons(true, null);
    } else {
      return cons(null, "missing #print axioms oracle_match report");
    }
  } else {
    const nl = xafFindNl(text, i, n);
    const line = al_sub(text, i, nl);
    const nxt = ((nl < n) ? al_wrap((nl + 1n)) : n);
    const low = stringDowncase(line);
    if (al_truthy(xafContains(low, "warning:"))) {
      return cons(null, ("lean emitted warning: " + xafTrunc(line, 160n)));
    } else {
      const noaxP = xafContains(line, "'oracle_match' does not depend on any axioms");
      const depPos = stringFind(line, "' depends on axioms: [", 0n);
      if (al_truthy(noaxP)) {
        return xafVerifyOracleAxiomsLoop(text, nxt, n, true);
      } else if ((depPos >= 0n)) {
        const lb = al_wrap((depPos + 22n));
        const rb = stringFind(line, "]", lb);
        if ((rb < 0n)) {
          return cons(null, ("malformed axiom line: " + xafTrunc(line, 160n)));
        } else {
          const chk = xafCheckAxiomsCsv(al_sub(line, lb, rb), 0n, al_wrap((rb - lb)));
          if ((head(chk) === null)) {
            return cons(null, ("forbidden axiom in Lean oracle: " + tail(chk)));
          } else {
            return xafVerifyOracleAxiomsLoop(text, nxt, n, (al_truthy(foundOk) ? foundOk : xafContains(line, "'oracle_match' depends on axioms:")));
          }
        }
      } else {
        return xafVerifyOracleAxiomsLoop(text, nxt, n, foundOk);
      }
    }
  }
}

/** Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match. */
// local
/** @param {string} buf @param {bigint} pos @param {bigint} n @param {string} name @param {bigint} nlen @returns {(string | null)} */
function xafProcEnvFind(buf, pos, n, name, nlen) {
  if ((pos >= n)) {
    return null;
  } else {
    const nul = bytesFindByte(buf, pos, 0n);
    const end = ((nul < 0n) ? n : nul);
    const elen = al_wrap((end - pos));
    if (((elen > nlen) &&
      (al_at(buf, al_wrap((pos + nlen))) === 61n) &&
      al_truthy(stringEqAt(buf, pos, name)))) {
      return al_sub(buf, al_wrap((pos + al_wrap((nlen + 1n)))), end);
    } else {
      return xafProcEnvFind(buf, al_wrap((end + 1n)), n, name, nlen);
    }
  }
}

/** Read /proc/self/environ without forking, returning (cons t buf) on success or (cons nil "") when procfs is unavailable. */
// local
/** @caps (!fs-ro !try) @returns {XafzOkStr} */
function xafProcEnvRead() {
  const r = xaTry(
    (() => {
      return readFile("/proc/self/environ");
    })
  );
  if ((vecp(r) && al_eq(al_at(r, 0n), sym("ok")))) {
    return cons(true, al_at(r, 1n));
  } else {
    return cons(null, "");
  }
}

/** Look up an environment variable directly from /proc/self/environ without forking, returning nil if absent or procfs unreadable. */
// local
/** @param {string} name @caps (!fs-ro !try) @returns {(string | null)} */
function xafGetenv(name) {
  const pr = xafProcEnvRead();
  if (al_truthy(head(pr))) {
    const buf = tail(pr);
    return xafProcEnvFind(buf, 0n, al_len(buf), name, al_len(name));
  } else {
    return null;
  }
}

/** Return true iff td is safe as a single colon-delimited LEAN_PATH directory entry (no ':', NUL, LF, CR). */
// local
/** @param {string} td @returns {boolean} */
function xafLeanPathDirSafeP(td) {
  return (
    al_bool((al_len(td) > 0n)) &&
    (
      al_bool((bytesFindByte(td, 0n, 58n) < 0n)) &&
      (
        al_bool((bytesFindByte(td, 0n, 0n) < 0n)) &&
        (al_bool((bytesFindByte(td, 0n, 10n) < 0n)) && al_bool((bytesFindByte(td, 0n, 13n) < 0n)))
      )
    )
  );
}

/** Construct LEAN_PATH=<td_dir>[:<existing>] env entry for importing the fresh per-run FuzzPrelude.olean. */
// local
/** @param {string} td @caps (!fs-ro !try) @returns {string} */
function xafLeanPathEnv(td) {
  const old = xafGetenv("LEAN_PATH");
  if (((!(old === null)) && (al_len(old) > 0n))) {
    return ("LEAN_PATH=" + td + ":" + old);
  } else {
    return ("LEAN_PATH=" + td);
  }
}

/**
 * Extract the exact live alien-lean FuzzCheck prelude into td/FuzzPrelude.lean and return its exact prefix string, or nil.
 * Disables prelude caching cleanly when td contains ':' (unsafe for LEAN_PATH), procfs is unavailable, or extraction produces no file.
 */
// local
/** @param {string} leanTool @param {string} td @caps (!fs !exec !try) @returns {(string | null)} */
function xafPrepareLeanPrelude(leanTool, td) {
  if (((!al_truthy(xafLeanPathDirSafeP(td))) || (!al_truthy(head(xafProcEnvRead()))))) {
    return null;
  } else {
    const probeAln = xafPathJoin(td, "_prelude_probe.aln");
    const probeLean = xafPathJoin(td, "_prelude_probe.lean");
    const preLean = xafPathJoin(td, "FuzzPrelude.lean");
    const w1 = xaTry(
      (() => {
        return writeFile(probeAln, "(def fuzz-main () 0)\n");
      })
    );
    if ((!(vecp(w1) && al_eq(al_at(w1, 0n), sym("ok"))))) {
      return null;
    } else {
      const [okEx, _msgEx] = xafRunCmd([leanTool, "--file", probeAln, "--module", "FuzzCheck", "--out", probeLean], "lean prelude probe");
      if ((okEx === null)) {
        return null;
      } else {
        const st = sysStat(probeLean);
        if (((st === null) || al_truthy(nth(3n, st)) || (nth(0n, st) <= 0n))) {
          return null;
        } else {
          const rr = xaTry(
            (() => {
              return readFile(probeLean);
            })
          );
          if ((!(vecp(rr) && al_eq(al_at(rr, 0n), sym("ok"))))) {
            return null;
          } else {
            const psrc = al_at(rr, 1n);
            const pos = stringFind(psrc, "\ndef fuzz_main : AVal :=", 0n);
            if ((pos <= 0n)) {
              return null;
            } else {
              const prefix = al_sub(psrc, 0n, al_wrap((pos + 1n)));
              if (al_truthy(xafContains(prefix, "sorry"))) {
                return null;
              } else {
                const w2 = xaTry(
                  (() => {
                    return writeFile(preLean, (prefix + "\nend FuzzCheck\n"));
                  })
                );
                if ((vecp(w2) && al_eq(al_at(w2, 0n), sym("ok")))) {
                  return prefix;
                } else {
                  return null;
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Compile td/FuzzPrelude.lean fresh via live Lean 4 into td/FuzzPrelude.olean, requiring rc=0, zero warnings, and non-empty output. */
// local
/** @param {string} leanBin @param {string} td @caps (!fs-ro !exec) @returns {boolean} */
function xafCompileLeanPrelude(leanBin, td) {
  const preLean = xafPathJoin(td, "FuzzPrelude.lean");
  const olean = xafPathJoin(td, "FuzzPrelude.olean");
  const res = sysExec([leanBin, "-R", td, "-j", "4", "-o", olean, preLean], "");
  const rc = nth(0n, res);
  const out = xafTrim(nth(1n, res));
  const err = xafTrim(nth(2n, res));
  if (((rc === 0n) && (al_len(out) === 0n) && (al_len(err) === 0n))) {
    const st = sysStat(olean);
    return (
      al_bool((!(st === null))) &&
      (al_bool((!(al_truthy(nth(3n, st))))) && al_bool((nth(0n, st) > 0n)))
    );
  } else {
    return null;
  }
}

/** Extract one fuzz case to Lean 4 via alien-lean into td/<case-id>.lean, verifying a non-empty file was written. */
// local
/** @param {string} leanTool @param {string} td @param {string} caseId @param {string} lp @caps (!fs !exec !try) @returns {(string | null)} */
function xafLeanExtractCase(leanTool, td, caseId, lp) {
  if ((!al_truthy(xafExecutableP(leanTool)))) {
    return (caseId + " Lean oracle requested but alien-lean unavailable");
  } else {
    const leanFile = xafPathJoin(td, (caseId + ".lean"));
    const [okEx, msgEx] = xafRunCmd([leanTool, "--file", lp, "--module", "FuzzCheck", "--out", leanFile], (caseId + " alien-lean"));
    if ((okEx === null)) {
      return msgEx;
    } else {
      const st = sysStat(leanFile);
      if (((!(st === null)) && (!(al_truthy(nth(3n, st)))) && (nth(0n, st) > 0n))) {
        return null;
      } else {
        return (caseId + " alien-lean produced no output file: " + leanFile);
      }
    }
  }
}

/**
 * Build the oracle_match suffix appended after an extracted `end FuzzCheck`. Extracted model-dependent ops take an
 * arbitrary AValModel, so the interpretation is always declared; non-recursive helpers are unfolded by `simp` before
 * falling back to fully-unfolding `rfl` (avoiding exponential call-by-name `whnf` on nested `let __xg1` guards).
 */
// local
/** @param {string} lsrc @param {string} nativeOut @returns {string} */
function xafLeanOracleThm(lsrc, nativeOut) {
  const lint = xafFormatLeanInt(nativeOut);
  const hasTyped = xafContains(lsrc, "def fuzz_main_typed");
  const hasFuel = xafContains(lsrc, "def fuzz_main (fuel : Nat)");
  const hasCase = xafContains(lsrc, "aCaseHit");
  const hasFhelp = xafContains(lsrc, "def f_help");
  const hasNested = xafContains(lsrc, "def nested_chk");
  const hasMixfp = xafContains(lsrc, "def mix_fp");
  const caseLem = (
    al_truthy(hasCase)
      ? ("-- A NaN or data-tag/int comparison against the key depends on the interpretation.\n" + "private theorem aCaseHit_int (sc : FuzzCheck.AVal) (y : Int) :\n" + "    FuzzCheck.aCaseHit sc [FuzzCheck.AVal.int y] =\n" + "      (if FuzzCheck.aHasNaN sc || FuzzCheck.aHasDataTagIntCmp sc (FuzzCheck.AVal.int y) then\n" + "         FuzzCheck.aUnmodelled \"case-opaque\" (FuzzCheck.AVal.pair sc (FuzzCheck.AVal.int y))\n" + "       else FuzzCheck.aBool (FuzzCheck.aValEq sc (FuzzCheck.AVal.int y))) := by\n" + "  simp [FuzzCheck.aCaseHit, FuzzCheck.aBool]\n")
      : ""
  );
  const simpArgs = ("FuzzCheck.fuzz_main" + (al_truthy(hasFhelp) ? ", FuzzCheck.f_help" : "") + (al_truthy(hasNested) ? ", FuzzCheck.nested_chk" : "") + (al_truthy(hasMixfp) ? ", FuzzCheck.mix_fp" : "") + (al_truthy(hasCase) ? ", aCaseHit_int" : ""));
  const unfoldDec = "(apply of_decide_eq_true; with_unfolding_all rfl)";
  const tactic = ("by\n  first\n  | decide\n  | decide +kernel\n" + "  | (simp [" + simpArgs + "]; first | rfl | decide | " + unfoldDec + ")\n" + "  | (simp only [" + simpArgs + "]; first | decide | " + unfoldDec + ")\n" + "  | " + unfoldDec);
  const lhs = (al_truthy(hasTyped) ? "FuzzCheck.fuzz_main_typed" : (al_truthy(hasFuel) ? "FuzzCheck.fuzz_main 100" : "FuzzCheck.fuzz_main"));
  const rhs = (al_truthy(hasTyped) ? lint : (".int " + lint));
  return ("\n-- Extracted model-dependent ops take the interpretation; the oracle must hold for every one.\n" + "set_option linter.unusedSectionVars false\n" + "variable [FuzzCheck.AValModel]\n" + caseLem + "\n-- Differential fuzz oracle\n" + "set_option maxHeartbeats 1000000 in\n" + "set_option linter.unusedSimpArgs false in\n" + "theorem oracle_match : " + lhs + " = " + rhs + " := " + tactic + "\n" + "#print axioms oracle_match\n");
}

/**
 * Header reopening FuzzCheck over the imported FuzzPrelude.olean. Section variables do not cross module boundaries,
 * so the extracted definitions re-declare the interpretation that the prelude's model-dependent ops require.
 */
// local
/** @returns {string} */
function xafLeanFastHeader() {
  return ("import FuzzPrelude\nnamespace FuzzCheck\nset_option linter.unusedVariables false\n" + "set_option linter.unusedSectionVars false\nvariable [AValModel]\n");
}

/** True when both markers occur in `s` and `a` comes first (ordering checks on generated Lean text). */
// local
/** @param {string} s @param {string} a @param {string} b @returns {boolean} */
function xafBeforeP(s, a, b) {
  const i = stringFind(s, a, 0n);
  const j = stringFind(s, b, 0n);
  return (al_bool((i >= 0n)) && al_bool((j > i)));
}

/**
 * Pin the oracle template: every extraction shape (no `case`, `case` + helper + fuel, ADT helpers, typed) declares the
 * model before any statement that needs it, unfolds non-recursive helpers via `simp` before bare full-unfolding `rfl`
 * (excluding fuel-recursive helpers), and the fast path re-declares the model.
 */
// local
/** @returns {boolean} */
function xafLeanOracleTemplateSelfTest() {
  const var_ = "\nvariable [FuzzCheck.AValModel]\n";
  const unfoldDec = "(apply of_decide_eq_true; with_unfolding_all rfl)";
  const bareUnfold = ("\n  | " + unfoldDec + "\n");
  const plain = xafLeanOracleThm("def fuzz_main : AVal :=\n  (aVecRef (AVal.vec [AVal.int 1]) (AVal.int 0))\nend FuzzCheck\n", "1");
  const cased = xafLeanOracleThm(("def f_rec (fuel : Nat) (n : AVal) : AVal := n\n" + "def f_help (a : AVal) : AVal := a\n" + "def fuzz_main (fuel : Nat) : AVal :=\n" + "  (if aTruth (aCaseHit (AVal.int 1) [(AVal.int 1)]) then (AVal.int 2) else (AVal.int 3))\n"), "-5");
  const adt = xafLeanOracleThm(("def eval_ft (fuel : Nat) (tr : AVal) : AVal := tr\n" + "def mix_fp (p : AVal) (k : AVal) : AVal := k\n" + "def nested_chk (tr : AVal) : AVal := tr\n" + "def fuzz_main : AVal := (nested_chk (mix_fp (AVal.int 1) (AVal.int 2)))\n"), "189");
  const typed = xafLeanOracleThm("def fuzz_main_typed : Int := 3\n", "-3");
  const fast = xafLeanFastHeader();
  return (
    al_truthy(xafBeforeP(plain, var_, "theorem oracle_match : FuzzCheck.fuzz_main = .int 1 := "))
      ? (
        al_truthy(xafContains(plain, unfoldDec))
          ? (
            al_truthy(xafBeforeP(plain, "  | (simp [FuzzCheck.fuzz_main]; first | rfl | decide | ", bareUnfold))
              ? (
                al_truthy(xafContains(plain, "simp only [FuzzCheck.fuzz_main]; "))
                  ? (
                    (!(al_truthy(xafContains(plain, "aCaseHit_int"))))
                      ? (
                        (!(al_truthy(xafContains(plain, "of_decide_eq_true; rfl"))))
                          ? (
                            al_truthy(xafBeforeP(cased, var_, "private theorem aCaseHit_int"))
                              ? (
                                al_truthy(xafBeforeP(cased, "private theorem aCaseHit_int", "theorem oracle_match : FuzzCheck.fuzz_main 100 = .int (-5) := "))
                                  ? (
                                    al_truthy(xafBeforeP(cased, "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; first | rfl | decide | ", bareUnfold))
                                      ? (
                                        al_truthy(xafContains(cased, "simp only [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; "))
                                          ? (
                                            (!(al_truthy(xafContains(cased, "f_rec"))))
                                              ? (
                                                (!(al_truthy(xafContains(cased, "of_decide_eq_true; rfl"))))
                                                  ? (
                                                    al_truthy(xafBeforeP(adt, var_, "theorem oracle_match : FuzzCheck.fuzz_main = .int 189 := "))
                                                      ? (
                                                        al_truthy(xafBeforeP(adt, "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; first | rfl | decide | ", bareUnfold))
                                                          ? (
                                                            al_truthy(xafContains(adt, "simp only [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; "))
                                                              ? (
                                                                (!(al_truthy(xafContains(adt, "eval_ft"))))
                                                                  ? (
                                                                    al_truthy(xafBeforeP(typed, var_, "theorem oracle_match : FuzzCheck.fuzz_main_typed = (-3) := "))
                                                                      ? (
                                                                        al_truthy(xafBeforeP(fast, "\nnamespace FuzzCheck\n", "\nvariable [AValModel]\n"))
                                                                          ? xafBeforeP(fast, "import FuzzPrelude\n", "\nnamespace FuzzCheck\n")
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

/** Append oracle_match proof to extracted td/<case-id>.lean and kernel-check via live Lean 4 (importing fresh td/FuzzPrelude.olean when available). */
// local
/** @param {string} leanBin @param {string} td @param {string} caseId @param {string} nativeOut @param {(string | null)} preludePrefix @param {boolean} preludeOk @param {string} leanPathEnv @caps (!fs !exec !try) @returns {(string | null)} */
function xafLeanCheckExtracted(leanBin, td, caseId, nativeOut, preludePrefix, preludeOk, leanPathEnv) {
  const leanFile = xafPathJoin(td, (caseId + ".lean"));
  const rr = xaTry(
    (() => {
      return readFile(leanFile);
    })
  );
  if ((!(vecp(rr) && al_eq(al_at(rr, 0n), sym("ok"))))) {
    return (caseId + " failed to read extracted Lean file: " + leanFile);
  } else {
    const lsrc = al_at(rr, 1n);
    const thm = xafLeanOracleThm(lsrc, nativeOut);
    if ((al_truthy(xafContains(lsrc, "sorry")) || al_truthy(xafContains(thm, "sorry")))) {
      return (caseId + " generated Lean file contains sorry");
    } else {
      const useFast = (
        al_truthy(preludeOk)
          ? (
            (!(preludePrefix === null))
              ? (al_truthy(xafLeanPathDirSafeP(td)) ? stringEqAt(lsrc, 0n, preludePrefix) : null)
              : null
          )
          : null
      );
      const res = (
        al_truthy(useFast)
          ? (() => {
            const fastFile = xafPathJoin(td, (caseId + "_fast.lean"));
            const rest = al_sub(lsrc, al_len(preludePrefix), al_len(lsrc));
            const fastSrc = (xafLeanFastHeader() + rest + thm);
            writeFile(fastFile, fastSrc);
            return sysExec(["/usr/bin/env", leanPathEnv, leanBin, "-j", "2", fastFile], "");
          })()
          : (() => {
            writeFile(leanFile, (lsrc + thm));
            return sysExec([leanBin, leanFile], "");
          })()
      );
      const rc = nth(0n, res);
      const out = nth(1n, res);
      const err = nth(2n, res);
      const fullOut = (out + "\n" + err);
      const btSorry = ("uses " + bytesByte(96n) + "sorry" + bytesByte(96n));
      if (((rc < 0n) || (rc >= 128n))) {
        return (caseId + " lean SIGNAL CRASH rc=" + al_str(rc));
      } else if ((!(rc === 0n))) {
        return (caseId + " lean oracle mismatch rc=" + al_str(rc) + " expected=" + nativeOut + " err=" + xafTrunc(err, 240n) + " out=" + xafTrunc(out, 240n));
      } else if ((al_truthy(xafContains(fullOut, "sorryAx")) ||
        al_truthy(xafContains(fullOut, "uses 'sorry'")) ||
        al_truthy(xafContains(fullOut, btSorry)))) {
        return (caseId + " lean oracle used sorryAx/sorry");
      } else {
        const axChk = xafVerifyOracleAxiomsLoop(fullOut, 0n, al_len(fullOut), null);
        if ((head(axChk) === null)) {
          return (caseId + " lean oracle axiom/warning check failed: " + tail(axChk));
        } else {
          return null;
        }
      }
    }
  }
}

/** Extract a fuzz case to Lean 4 via alien-lean, append an oracle_match proof, and kernel-check it with zero sorry/warnings. */
/** @param {XafzCfg} cfg @param {string} td @param {string} caseId @param {string} lp @param {string} nativeOut @caps (!fs !exec !try) @returns {(string | null)} */
function xafVerifyLeanOracle(cfg, td, caseId, lp, nativeOut) {
  const leanTool = (cfg.get("lean") ?? null);
  const leanBin = (cfg.get("lean-bin") ?? null);
  if (((leanBin === null) || (!al_truthy(xafExecutableP(leanTool))))) {
    return (caseId + " Lean oracle requested but lean tool/binary unavailable");
  } else {
    const eEx = xafLeanExtractCase(leanTool, td, caseId, lp);
    if ((!(eEx === null))) {
      return eEx;
    } else {
      return xafLeanCheckExtracted(leanBin, td, caseId, nativeOut, al_map_get_or(cfg, "prelude-prefix", null), al_map_get_or(cfg, "prelude-ok", null), al_map_get_or(cfg, "lean-path-env", ""));
    }
  }
}

/** Scan a numeric field in a live IR verification summary without copying a substring. */
// local
/** @param {string} out @param {bigint} pos @param {bigint} end @returns {bigint} */
function xafIrSummaryDigits(out, pos, end) {
  if ((pos < end)) {
    const c = al_at(out, pos);
    if (((c >= 48n) && (c <= 57n))) {
      return xafIrSummaryDigits(out, al_wrap((pos + 1n)), end);
    } else {
      return pos;
    }
  } else {
    return pos;
  }
}

/** Require one structured PASS line, not a mention inside other output or a mixed PASS/FAIL log. */
// local
/** @param {string} out @param {bigint} pos @param {bigint} n @param {boolean} seen @returns {boolean} */
function xafIrPassSummaryP(out, pos, n, seen) {
  if ((pos >= n)) {
    return seen;
  } else {
    const end = xafFindNl(out, pos, n);
    if (al_truthy(stringEqAt(out, pos, "IR-VERIFY FAIL"))) {
      return null;
    } else if (al_truthy(stringEqAt(out, pos, "IR-VERIFY PASS ("))) {
      const start = al_wrap((pos + 16n));
      const after = xafIrSummaryDigits(out, start, end);
      return (
        (!al_truthy(seen))
          ? (
            (after > start)
              ? (
                (al_wrap((after + 6n)) < end)
                  ? (
                    al_truthy(stringEqAt(out, after, " ms): "))
                      ? xafIrPassSummaryP(out, al_wrap((end + 1n)), n, true)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    } else {
      return xafIrPassSummaryP(out, al_wrap((end + 1n)), n, seen);
    }
  }
}

/** Return true when alien-ir-verify output contains a skipped-subcheck marker (e.g. elf_vs_gas=SKIPPED or [SKIP]). */
// local
/** @param {string} out @param {string} err @returns {boolean} */
function xafIrOutputHasSkipP(out, err) {
  return al_or(
    xafContains(out, "SKIPPED"),
    () => al_or(xafContains(out, "[SKIP]"), () => xafContains(err, "[SKIP]"))
  );
}

/** Check statement boundaries, duplicate summaries, malformed durations, and skip detection in the IR result parser. */
// local
/** @returns {boolean} */
function xafIrSummarySelfTest() {
  const pass = "IR-VERIFY PASS (10 ms): verified";
  const passSkip = "IR-VERIFY PASS (10 ms): sizes=10 elf_vs_gas=SKIPPED(as not found)";
  const mixed = (pass + "\nIR-VERIFY FAIL (12 ms): failed\n");
  const duplicate = (pass + "\n" + pass + "\n");
  const mention = ("warning: expected " + pass);
  const malformed = "IR-VERIFY PASS ( ms): verified";
  return (
    al_truthy(xafIrPassSummaryP(pass, 0n, al_len(pass), null))
      ? (
        (!(al_truthy(xafIrPassSummaryP(mixed, 0n, al_len(mixed), null))))
          ? (
            (!(al_truthy(xafIrPassSummaryP(duplicate, 0n, al_len(duplicate), null))))
              ? (
                (!(al_truthy(xafIrPassSummaryP(mention, 0n, al_len(mention), null))))
                  ? (
                    (!(al_truthy(xafIrPassSummaryP(malformed, 0n, al_len(malformed), null))))
                      ? (
                        (!(al_truthy(xafIrOutputHasSkipP(pass, ""))))
                          ? (
                            al_truthy(xafIrOutputHasSkipP(passSkip, ""))
                              ? (
                                al_truthy(xafIrOutputHasSkipP("[SKIP] encoder: as not found\n", ""))
                                  ? (
                                    al_equal(xafParseUint("1152921504606846975"), 1152921504606846975n)
                                      ? (
                                        (xafParseUint("1152921504606846976") === null)
                                          ? (
                                            (xafParseUint("9999999999999999999999999999") === null)
                                              ? (() => {
                                                const [bok, _bm, _bt, _berr] = xafParseBatchOutLoop("BATCH_OK 9999999999999999999999999999 0\n", 0n, 40n, 1n, 0n, new Map(), null, 0n);
                                                return al_bool((bok === null));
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
}

/** Run the live alien-ir-verify CFG verifier under a timeout, requiring an IR-VERIFY PASS marker and returning (values err ir-skip-count). */
// local
/** @param {XafzCfg} cfg @param {string} caseId @param {string} lp @caps !exec @returns {[(string | null), bigint]} */
function xafVerifyIrCaseEx(cfg, caseId, lp) {
  if ((!(al_truthy((cfg.get("ir-verify") ?? null))))) {
    return [null, 0n];
  } else {
    const irVer = (cfg.get("ir-verifier") ?? null);
    const comp = (cfg.get("compiler") ?? null);
    const res = sysExec(["timeout", "-k", "5", "120", irVer, "--compiler", comp, "--file", lp], "");
    const rc = nth(0n, res);
    const out = nth(1n, res);
    const err = nth(2n, res);
    if ((rc === 124n)) {
      return [(caseId + " alien-ir-verify TIMEOUT (120s) out=" + xafTrunc(out, 320n) + " err=" + xafTrunc(err, 320n)), 0n];
    } else if (((rc < 0n) || (rc >= 128n))) {
      return [(caseId + " alien-ir-verify SIGNAL CRASH rc=" + al_str(rc) + " out=" + xafTrunc(out, 320n) + " err=" + xafTrunc(err, 320n)), 0n];
    } else if ((!(rc === 0n))) {
      return [(caseId + " alien-ir-verify FAILED rc=" + al_str(rc) + " out=" + xafTrunc(out, 320n) + " err=" + xafTrunc(err, 320n)), 0n];
    } else if ((!(al_truthy(xafIrPassSummaryP(out, 0n, al_len(out), null))))) {
      return [(caseId + " alien-ir-verify missing or invalid IR-VERIFY PASS summary" + " out=" + xafTrunc(out, 320n) + " err=" + xafTrunc(err, 320n)), 0n];
    } else {
      return [null, (al_truthy(xafIrOutputHasSkipP(out, err)) ? 1n : 0n)];
    }
  }
}

/** Emit AIR-H via the compiler and cross-check fuzz-main execution under alien-air-eval --check-facts. */
/** @param {XafzCfg} cfg @param {string} td @param {string} caseId @param {string} lp @param {string} expected @caps (!fs !exec !try) @returns {(string | null)} */
function xafVerifyAirEvalCase(cfg, td, caseId, lp, expected) {
  const comp = (cfg.get("compiler") ?? null);
  const airBin = (cfg.get("air-eval") ?? null);
  const airLp = xafPathJoin(td, (caseId + ".air"));
  if ((!al_truthy(xafExecutableP(airBin)))) {
    return (caseId + " alien-air-eval binary not executable: " + airBin);
  } else {
    const [okEm, outEm] = xafRunCmd([comp, "--call", "xa-emit-air-text", "--aln-file-arg", lp, "--args", "(\"all\" nil nil)", "--raw"], (caseId + " emit-air"));
    if ((okEm === null)) {
      return outEm;
    } else {
      writeFile(airLp, outEm);
      const [okEv, outEv] = xafRunCmd([airBin, "--check-facts", "--file", airLp, "--call", "fuzz-main"], (caseId + " alien-air-eval"));
      if ((okEv === null)) {
        return outEv;
      } else if (al_equal(xafTrim(outEv), expected)) {
        return null;
      } else {
        return (caseId + " air-eval mismatch: O1=" + expected + " AIR=" + xafTrim(outEv));
      }
    }
  }
}

/** Tail-recursively build a list of k copies of "t" for exact adversarial expected-output construction. */
/** @param {bigint} k @param {XafzStrList} acc @returns {XafzStrList} */
function xafMakeTTokens(k, acc) {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xafMakeTTokens(al_wrap((k - 1n)), cons("t", acc));
  }
}

/** Construct the exact expected formatted output string "(t t ... t)" for n adversarial checks. */
/** @param {bigint} n @returns {string} */
function xafMakeTListStr(n) {
  return ("(" + stringJoin(xafMakeTTokens(n, null), " ") + ")");
}

/** Return the last element of a non-empty list tail-recursively. */
/** @param {readonly unknown[]} xs @returns {unknown} */
function xafLastElem(xs) {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xafLastElem(tail(xs));
  }
}

/** Locate the top-level (def fuzz-main ...) form inside parsed Alien source forms. */
/** @param {readonly unknown[]} forms @returns {unknown} */
function xafFindFuzzMain(forms) {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_eq(head(head(forms)), sym("def")) &&
    pairp(tail(head(forms))) &&
    al_eq(head(tail(head(forms))), sym("fuzz-main")))) {
    return head(forms);
  } else {
    return xafFindFuzzMain(tail(forms));
  }
}

/** Parse an adversarial case source to derive its exact expected "(t ... t)" output matching the fuzz-main check count. */
/** @param {string} src @returns {XafzOkStr} */
function xafAdvExpectedOutput(src) {
  const forms = parseLisp(src);
  const fdef = xafFindFuzzMain(forms);
  if (((fdef === null) || (!pairp(tail(fdef))))) {
    return cons(null, "adv case missing (def fuzz-main ...)");
  } else {
    const body = xafLastElem(fdef);
    if ((pairp(body) && al_eq(head(body), sym("list")))) {
      const n = xafListLen(tail(body));
      if ((n > 0n)) {
        return cons(true, xafMakeTListStr(n));
      } else {
        return cons(null, "adv case fuzz-main check list is empty");
      }
    } else {
      return cons(null, "adv case fuzz-main body is not a (list ...) of checks");
    }
  }
}

/**
 * Compile a case at -O1 (C-O1) and -O2 (C-O2), then run -O1, -O2 and -O2 under GC64K, returning
 * (values err-or-nil o1-out o2-out gc64k-out) with trimmed outputs; the first failing step's diagnostic wins.
 */
// local
/** @param {XafzCfg} cfg @param {string} td @param {string} caseId @param {string} lp @param {string} cO1 @param {string} cO2 @caps !exec @returns {[(string | null), string, string, string]} */
function xafMBuildRun3(cfg, td, caseId, lp, cO1, cO2) {
  const comp = (cfg.get("compiler") ?? null);
  const bp1 = xafPathJoin(td, (caseId + "_o1"));
  const bp2 = xafPathJoin(td, (caseId + "_o2"));
  const [okC1, mC1] = xafRunCmd([comp, "--call", cO1, "--aln-file-arg", lp, "--out-elf", bp1], (caseId + " compile -O1"));
  if ((okC1 === null)) {
    return [mC1, "", "", ""];
  } else {
    const [okC2, mC2] = xafRunCmd([comp, "--call", cO2, "--aln-file-arg", lp, "--out-elf", bp2], (caseId + " compile -O2"));
    if ((okC2 === null)) {
      return [mC2, "", "", ""];
    } else {
      const [ok1, out1] = xafRunCmd([bp1, "--call", "fuzz-main"], (caseId + " run -O1"));
      if ((ok1 === null)) {
        return [out1, "", "", ""];
      } else {
        const [ok2, out2] = xafRunCmd([bp2, "--call", "fuzz-main"], (caseId + " run -O2"));
        if ((ok2 === null)) {
          return [out2, "", "", ""];
        } else {
          const [okg, outg] = xafRunCmd([bp2, "--gc-size", "65536", "--call", "fuzz-main"], (caseId + " run GC64K"));
          if ((okg === null)) {
            return [outg, "", "", ""];
          } else {
            return [null, xafTrim(out1), xafTrim(out2), xafTrim(outg)];
          }
        }
      }
    }
  }
}

/**
 * Cross-check a case against WANT through alien-opt + -O2 (C-O2) and then alien-eval, returning nil or the
 * first diagnostic; OPT-PFX and EVAL-PFX label a mismatch (e.g. " OPT-O2 mismatch: O1=").
 */
// local
/** @param {XafzCfg} cfg @param {string} td @param {string} caseId @param {string} lp @param {string} cO2 @param {string} want @param {string} optPfx @param {string} evalPfx @caps (!fs-ro !exec !try) @returns {(string | null)} */
function xafMOptEvalCheck(cfg, td, caseId, lp, cO2, want, optPfx, evalPfx) {
  const comp = (cfg.get("compiler") ?? null);
  const evalBin = (cfg.get("eval") ?? null);
  const optBin = (cfg.get("opt") ?? null);
  const lpOpt = xafPathJoin(td, (caseId + "_opt.aln"));
  const bpOpt = xafPathJoin(td, (caseId + "_opt_o2"));
  const eOpt = (
    (!al_truthy(xafExecutableP(optBin)))
      ? (caseId + " alien-opt binary not executable: " + optBin)
      : (() => {
        const [oko, mo] = xafRunCmd([optBin, "--file", lp, "--out", lpOpt], (caseId + " alien-opt"));
        if ((oko === null)) {
          return mo;
        } else {
          const [okco, mco] = xafRunCmd([comp, "--call", cO2, "--aln-file-arg", lpOpt, "--out-elf", bpOpt], (caseId + " compile opt-O2"));
          if ((okco === null)) {
            return mco;
          } else {
            const [okro, outo] = xafRunCmd([bpOpt, "--call", "fuzz-main"], (caseId + " run opt-O2"));
            if ((okro === null)) {
              return outo;
            } else if (al_equal(xafTrim(outo), want)) {
              return null;
            } else {
              return (caseId + optPfx + want + " OPT=" + xafTrim(outo));
            }
          }
        }
      })()
  );
  if ((!(eOpt === null))) {
    return eOpt;
  } else if ((!al_truthy(xafExecutableP(evalBin)))) {
    return (caseId + " alien-eval binary not executable: " + evalBin);
  } else {
    const [okev, outev] = xafRunCmd([evalBin, "--eval-file", lp, "--call", "fuzz-main"], (caseId + " alien-eval"));
    if ((okev === null)) {
      return outev;
    } else if (al_equal(xafTrim(outev), want)) {
      return null;
    } else {
      return (caseId + evalPfx + want + " EVAL=" + xafTrim(outev));
    }
  }
}

/** Compile and execute an adversarial !try case across -O1, -O2, GC64K, alien-opt + -O2, alien-eval, and IR verify, returning (values err ir-skips). */
// local
/** @param {XafzCfg} cfg @param {string} td @param {string} caseId @param {string} lp @param {string} src @caps (!fs !exec !try) @returns {[(string | null), bigint]} */
function xafVerifyAdvCaseEx(cfg, td, caseId, lp, src) {
  const expRes = xafAdvExpectedOutput(src);
  if ((head(expRes) === null)) {
    return [(caseId + " " + tail(expRes)), 0n];
  } else {
    const exp = tail(expRes);
    const cO2 = "xa-compile-air-m4b-elf-o2";
    const [err, s1, s2, sg] = xafMBuildRun3(cfg, td, caseId, lp, "xa-compile-air-m4b-elf-packed", cO2);
    if ((!(err === null))) {
      return [err, 0n];
    } else if ((!(al_equal(s1, exp)))) {
      return [(caseId + " adv -O1 oracle mismatch: expected=" + exp + " got=" + s1), 0n];
    } else if ((!(al_equal(s2, exp)))) {
      return [(caseId + " adv -O2 oracle mismatch: expected=" + exp + " got=" + s2), 0n];
    } else if ((!(al_equal(sg, exp)))) {
      return [(caseId + " adv GC64K oracle mismatch: expected=" + exp + " got=" + sg), 0n];
    } else {
      const eOe = xafMOptEvalCheck(cfg, td, caseId, lp, cO2, exp, " adv OPT-O2 mismatch: expected=", " adv eval mismatch: expected=");
      if ((!(eOe === null))) {
        return [eOe, 0n];
      } else {
        return xafVerifyIrCaseEx(cfg, caseId, lp);
      }
    }
  }
}

/**
 * Run the full differential pipeline on a pure case, returning (values err-or-nil deferred-lean-out ir-skips).
 * When defer-lean is set in cfg, runs alien-lean extraction now and returns s1 so live Lean 4 runs in Wave 2 against FuzzPrelude.olean.
 */
// local
/** @param {XafzCfg} cfg @param {string} td @param {string} caseId @param {bigint} mode @param {string} lp @caps (!fs !exec !try) @returns {[(string | null), string, bigint]} */
function xafVerifyPureCaseEx(cfg, td, caseId, mode, lp) {
  const cO1 = ((mode === 5n) ? "xa-compile-air-m4b-elf-contracts" : "xa-compile-air-m4b-elf-packed");
  const cO2 = ((mode === 5n) ? "xa-compile-air-m4b-elf-contracts-o2" : "xa-compile-air-m4b-elf-o2");
  const [err, s1, s2, sg] = xafMBuildRun3(cfg, td, caseId, lp, cO1, cO2);
  if ((!(err === null))) {
    return [err, "", 0n];
  } else if ((!(al_equal(s1, s2)))) {
    return [(caseId + " -O1 vs -O2 mismatch: O1=" + s1 + " O2=" + s2), "", 0n];
  } else if ((!(al_equal(s1, sg)))) {
    return [(caseId + " -O2 vs GC64K mismatch: O2=" + s2 + " GC=" + sg), "", 0n];
  } else {
    const eOe = xafMOptEvalCheck(cfg, td, caseId, lp, cO2, s1, " OPT-O2 mismatch: O1=", " eval mismatch: O1=");
    if ((!(eOe === null))) {
      return [eOe, "", 0n];
    } else {
      const eAir = (((mode === 0n) || (mode === 1n)) ? xafVerifyAirEvalCase(cfg, td, caseId, lp, s1) : null);
      if ((!(eAir === null))) {
        return [eAir, "", 0n];
      } else {
        const [eIr, irSk] = xafVerifyIrCaseEx(cfg, caseId, lp);
        if ((!(eIr === null))) {
          return [eIr, "", irSk];
        } else if ((al_truthy((cfg.get("lean-oracle") ?? null)) && ((mode === 0n) || (mode === 1n)))) {
          if (al_truthy(al_map_get_or(cfg, "defer-lean", null))) {
            const eEx = xafLeanExtractCase((cfg.get("lean") ?? null), td, caseId, lp);
            if ((!(eEx === null))) {
              return [eEx, "", irSk];
            } else {
              return [null, s1, irSk];
            }
          } else {
            return [xafVerifyLeanOracle(cfg, td, caseId, lp, s1), "", irSk];
          }
        } else {
          return [null, "", irSk];
        }
      }
    }
  }
}

/** Run the full differential pipeline on a pure case: -O1, -O2, GC64K, alien-opt + -O2, alien-eval, AIR-eval (modes 0/1), IR verify, and Lean 4 oracle. */
/** @param {XafzCfg} cfg @param {string} td @param {string} caseId @param {bigint} mode @param {string} lp @caps (!fs !exec !try) @returns {(string | null)} */
function xafVerifyPureCase(cfg, td, caseId, mode, lp) {
  const [err, _lo, _sk] = xafVerifyPureCaseEx(cfg, td, caseId, mode, lp);
  return err;
}

/** Materialize a fuzz case source file and dispatch to adversarial or pure verification, returning (values err-or-nil deferred-lean-out ir-skips). */
// local
/** @param {XafzCfg} cfg @param {string} td @param {string} caseId @param {bigint} mode @param {string} src @caps (!fs !exec !try) @returns {[(string | null), string, bigint]} */
function xafRunCaseEx(cfg, td, caseId, mode, src) {
  const lp = xafPathJoin(td, (caseId + ".aln"));
  writeFile(lp, src);
  if ((mode === 3n)) {
    const [err, irSk] = xafVerifyAdvCaseEx(cfg, td, caseId, lp, src);
    return [err, "", irSk];
  } else {
    return xafVerifyPureCaseEx(cfg, td, caseId, mode, lp);
  }
}

/**
 * Advance the (lean ir air) oracle tallies for one case: AIR-eval (and Lean when wanted) cover only the
 * integer/ADT generator modes 0 and 1, IR verification covers every case when enabled.
 */
// local
/** @param {bigint} mode @param {bigint} leanCnt @param {bigint} irCnt @param {bigint} airCnt @returns {[bigint, bigint, bigint]} */
function xafMBumpCounts(wantLean, wantIr, mode, leanCnt, irCnt, airCnt) {
  const heavy = (al_bool((mode === 0n)) || al_bool((mode === 1n)));
  return [((al_truthy(wantLean) && al_truthy(heavy)) ? al_wrap((leanCnt + 1n)) : leanCnt), (al_truthy(wantIr) ? al_wrap((irCnt + 1n)) : irCnt), (al_truthy(heavy) ? al_wrap((airCnt + 1n)) : airCnt)];
}

/** Sequentially execute curated --self-test cases, stopping on the first mismatch while tallying Lean, IR, AIR-eval, and IR-skip counts. */
/** @param {XafzCfg} cfg @param {string} td @param {XafzCuratedList} cases @param {bigint} leanCnt @param {bigint} irCnt @param {bigint} airCnt @param {bigint} irSkCnt @caps (!fs !exec !try) @returns {[(string | null), bigint, bigint, bigint, bigint]} */
function xafRunCuratedLoop(cfg, td, cases, leanCnt, irCnt, airCnt, irSkCnt) {
  if ((cases === null)) {
    return [null, leanCnt, irCnt, airCnt, irSkCnt];
  } else {
    const c = head(cases);
    const mode = al_at(c, 0n);
    const cname = al_at(c, 1n);
    const src = al_at(c, 2n);
    const [err, _lo, irSk] = xafRunCaseEx(cfg, td, cname, mode, src);
    if ((!(err === null))) {
      return [err, leanCnt, irCnt, airCnt, al_wrap((irSkCnt + irSk))];
    } else {
      const [nlean, nir, nair] = xafMBumpCounts(al_map_get_or(cfg, "lean-oracle", null), al_map_get_or(cfg, "ir-verify", null), mode, leanCnt, irCnt, airCnt);
      return xafRunCuratedLoop(cfg, td, tail(cases), nlean, nir, nair, al_wrap((irSkCnt + irSk)));
    }
  }
}

/** Dispatch a PRNG seed and generator mode (0..5 default, 6 opt-in t18a) to the corresponding fuzz program synthesizer. */
/** @param {bigint} seed @param {bigint} mode @returns {[bigint, string]} */
function xafGenByMode(seed, mode) {
  switch (mode) {
    case 0n:
    {
      return xafGenIntProg(seed);
    }
    case 1n:
    {
      return xafGenAdtProg(seed);
    }
    case 2n:
    {
      return xafGenO2StressProg(seed);
    }
    case 3n:
    {
      return xafGenAdvProg(seed);
    }
    case 4n:
    {
      return xafGenJitStressProg(seed);
    }
    case 6n:
    {
      return xafGenT18aProg(seed);
    }
    default:
    {
      return xafGenWave2Prog(seed);
    }
  }
}

/** Sequentially synthesize and differentially verify random fuzz cases cycling across all 6 generator modes. */
/** @param {XafzCfg} cfg @param {string} td @param {bigint} i @param {bigint} total @param {bigint} seed @param {bigint} leanCnt @param {bigint} irCnt @param {bigint} airCnt @param {bigint} irSkCnt @caps (!fs !exec !try) @returns {[(string | null), bigint, bigint, bigint, bigint, bigint]} */
function xafRunFuzzLoop(cfg, td, i, total, seed, leanCnt, irCnt, airCnt, irSkCnt) {
  if ((i >= total)) {
    return [null, leanCnt, irCnt, airCnt, seed, irSkCnt];
  } else {
    const mode = al_mod(i, 6n);
    const cid = ("fuzz_" + al_str(i));
    const [s2, src] = xafGenByMode(seed, mode);
    const [err, _lo, irSk] = xafRunCaseEx(cfg, td, cid, mode, src);
    if ((!(err === null))) {
      return [err, leanCnt, irCnt, airCnt, s2, al_wrap((irSkCnt + irSk))];
    } else {
      const [nlean, nir, nair] = xafMBumpCounts(al_map_get_or(cfg, "lean-oracle", null), al_map_get_or(cfg, "ir-verify", null), mode, leanCnt, irCnt, airCnt);
      return xafRunFuzzLoop(cfg, td, al_wrap((i + 1n)), total, s2, nlean, nir, nair, al_wrap((irSkCnt + irSk)));
    }
  }
}

/** Deterministic sampling predicate selecting 25% of JIT-batch cases evenly across all 4 generator modes for Tier-2 seccomp-bpf. */
/** @param {bigint} idx @returns {boolean} */
function xafJitT2SampleP(idx) {
  return al_bool((al_mod(idx, 4n) === al_mod((idx >> 2n), 4n)));
}

/** Dispatch a JIT-batch generator mode (0,1,2,4) to a pure synthesizer safe for in-process JIT sandboxing. */
/** @param {bigint} seed @param {bigint} mode @returns {[bigint, string]} */
function xafGenJitBatchByMode(seed, mode) {
  switch (mode) {
    case 0n:
    {
      return xafGenIntProg(seed);
    }
    case 1n:
    {
      return xafGenAdtProg(seed);
    }
    case 2n:
    {
      return xafGenO2StressProgEx(seed, true);
    }
    default:
    {
      return xafGenJitStressProg(seed);
    }
  }
}

/** Synthesize all JIT-batch cases into one S-expression table while retaining every case for batched alien-eval and sampled cases for GC64K Tier-2 seccomp-bpf. */
/** @param {bigint} i @param {bigint} n @param {bigint} seed @param {XafzStrList} accLines @param {XafzEvalCaseList} evalCases @param {XafzEvalCaseList} t2Cases @returns {[bigint, string, XafzEvalCaseList, XafzEvalCaseList]} */
function xafGenJitBatchLoop(i, n, seed, accLines, evalCases, t2Cases) {
  if ((i >= n)) {
    return [seed, stringJoin(reverse(accLines), "\n"), reverse(evalCases), reverse(t2Cases)];
  } else {
    const mode = xafNthListOr([0n, 1n, 2n, 4n], al_mod(i, 4n), 0n);
    const [s2, src] = xafGenJitBatchByMode(seed, mode);
    const datum = ("(" + al_str(i) + " " + formatSexp(src) + " (" + src + "))");
    const ent = cons(i, src);
    const nevs = cons(ent, evalCases);
    const nt2s = (al_truthy(xafJitT2SampleP(i)) ? cons(ent, t2Cases) : t2Cases);
    return xafGenJitBatchLoop(al_wrap((i + 1n)), n, s2, cons(datum, accLines), nevs, nt2s);
  }
}

/** Return the Alien driver source executed inside --jit-aln for Tier-1 + Tier-2 normal runs and GC64K Tier-1 runs. */
/** @returns {string} */
function xafJitBatchDriverSrc() {
  return stringJoin(
    [
      "(def xaf-jb-ok-p (r)",
      "  (and (vecp r) (and (fx>= (len r) 2) (eq (at r 0) 'ok))))",
      "(def xaf-jb-loop (cases idx total t2-cnt run-t2) (!io !jit)",
      "  (if (null cases)",
      "    (progn",
      "      (print (cat \"BATCH_OK \" (str total) \" \" (str t2-cnt)))",
      "      0)",
      "    (let* ((ent (car cases))",
      "           (cid (nth 0 ent))",
      "           (src-str (nth 1 ent))",
      "           (forms (nth 2 ent))",
      "           (r1 (xa-jit-sandbox forms \"fuzz-main\" nil \"none\" 16777216 500000)))",
      "      (if (not (xaf-jb-ok-p r1))",
      "        (progn",
      "          (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 JIT failed: \" (format-sexp r1)))",
      "          1)",
      "        (let ((s1 (format-sexp (at r1 1)))",
      "              (do-t2 (and run-t2 (fx= (fxmod cid 4) (fxmod (fxshr cid 2) 4)))))",
      "          (if (not do-t2)",
      "            (progn",
      "              (print (cat \"CASE \" (str cid) \" \" s1))",
      "              (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) t2-cnt run-t2))",
      "            (let ((r2 (xa-jit-sandbox-isolated src-str \"fuzz-main\" nil \"none\" 16777216 500000 5000)))",
      "              (if (not (xaf-jb-ok-p r2))",
      "                (progn",
      "                  (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier2 seccomp JIT failed: \" (format-sexp r2)))",
      "                  1)",
      "                (let ((s2 (format-sexp (at r2 1))))",
      "                  (if (not (equal s1 s2))",
      "                    (progn",
      "                      (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 vs Tier2 seccomp mismatch: T1=\" s1 \" T2=\" s2))",
      "                      1)",
      "                    (progn",
      "                      (print (cat \"CASE \" (str cid) \" \" s1))",
      "                      (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) (fx+ t2-cnt 1) run-t2))))))))))))",
      "(def xaf-jit-batch-run (cases) (!io !jit)",
      "  (xaf-jb-loop cases 0 0 0 t))",
      "(def xaf-jit-batch-run-t1 (cases) (!io !jit)",
      "  (xaf-jb-loop cases 0 0 0 nil))"
    ],
    "\n"
  );
}

/** Parse CASE, BATCH_OK, and BATCH_ERR lines from the JIT batch driver and verify exact case and Tier-2 counts. */
/** @param {string} text @param {bigint} i @param {bigint} n @param {bigint} expN @param {bigint} expT2 @param {XafzStrMap} resMap @param {boolean} okP @param {bigint} t2Cnt @returns {[boolean, XafzStrMap, bigint, (string | null)]} */
function xafParseBatchOutLoop(text, i, n, expN, expT2, resMap, okP, t2Cnt) {
  if ((i >= n)) {
    if ((al_truthy(okP) && (al_len(resMap) === expN))) {
      return [true, resMap, t2Cnt, null];
    } else {
      return [null, resMap, t2Cnt, ("jit-batch incomplete output: parsed=" + al_str(al_len(resMap)) + " expected=" + al_str(expN))];
    }
  } else {
    const nl = xafFindNl(text, i, n);
    const line = xafTrim(al_sub(text, i, nl));
    const ln = al_len(line);
    const nxt = ((nl < n) ? al_wrap((nl + 1n)) : n);
    if (((ln >= 10n) && al_equal(al_sub(line, 0n, 10n), "BATCH_ERR "))) {
      return [null, resMap, t2Cnt, al_sub(line, 10n, ln)];
    } else if (((ln >= 5n) && al_equal(al_sub(line, 0n, 5n), "CASE "))) {
      const sp = stringFind(line, " ", 5n);
      if ((sp <= 5n)) {
        return [null, resMap, t2Cnt, ("malformed CASE line: " + xafTrunc(line, 160n))];
      } else {
        const cidS = al_sub(line, 5n, sp);
        const valS = xafTrim(al_sub(line, al_wrap((sp + 1n)), ln));
        return xafParseBatchOutLoop(text, nxt, n, expN, expT2, mapPut(resMap, cidS, valS), okP, t2Cnt);
      }
    } else if (((ln >= 9n) && al_equal(al_sub(line, 0n, 9n), "BATCH_OK "))) {
      const sp = stringFind(line, " ", 9n);
      if ((sp <= 9n)) {
        return [null, resMap, t2Cnt, ("malformed BATCH_OK line: " + xafTrunc(line, 160n))];
      } else {
        const cntN = xafParseUint(al_sub(line, 9n, sp));
        const t2N = xafParseUint(xafTrim(al_sub(line, al_wrap((sp + 1n)), ln)));
        if (((cntN === null) || (t2N === null) || (!((cntN === expN) && (t2N === expT2))))) {
          return [null, resMap, t2Cnt, ("unexpected BATCH_OK counts: " + xafTrunc(line, 160n))];
        } else {
          return xafParseBatchOutLoop(text, nxt, n, expN, expT2, resMap, true, t2N);
        }
      }
    } else {
      return xafParseBatchOutLoop(text, nxt, n, expN, expT2, resMap, okP, t2Cnt);
    }
  }
}

/** Compare two JIT result maps for every case index 0..n-1, returning nil on exact parity or the first mismatch diagnostic. */
/** @param {XafzStrMap} m1 @param {XafzStrMap} m2 @param {bigint} i @param {bigint} n @param {string} label @returns {(string | null)} */
function xafDiffResMaps(m1, m2, i, n, label) {
  if ((i >= n)) {
    return null;
  } else {
    const k = al_str(i);
    const v1 = al_map_get_or(m1, k, "");
    const v2 = al_map_get_or(m2, k, "");
    if ((!m1.has(k))) {
      return ("jit_batch_" + k + " missing from Run 1 map");
    } else if ((!m2.has(k))) {
      return ("jit_batch_" + k + " missing from " + label + " map");
    } else if ((!(al_equal(v1, v2)))) {
      return ("jit_batch_" + k + " Run 1 vs " + label + " mismatch: NORM=" + v1 + " " + label + "=" + v2);
    } else {
      return xafDiffResMaps(m1, m2, al_wrap((i + 1n)), n, label);
    }
  }
}

/** Emit bytes 0..I of N in little-endian order, consing from the most significant byte down. */
// local
/** @param {bigint} n @param {bigint} i @param {XafzStrList} acc @returns {string} */
function xafMWireLe(n, i, acc) {
  if ((i < 0n)) {
    return bytesConcat(acc);
  } else {
    return xafMWireLe(n, al_wrap((i - 1n)), cons(bytesByte(((n >> (al_wrap((i * 8n)) & 63n)) & 255n)), acc));
  }
}

/** Encode a 32-bit unsigned little-endian integer into 4 wire bytes for --sandbox-worker IPC. */
/** @param {bigint} n @returns {string} */
function xafWireU32(n) {
  return xafMWireLe(n, 3n, null);
}

/** Encode a signed 64-bit little-endian fixnum value into 8 wire bytes for --sandbox-worker IPC. */
/** @param {bigint} n @returns {string} */
function xafWireI64(n) {
  return xafMWireLe(n, 7n, null);
}

/** Encode a string in rt_msg_encode wire format (tag 3 + u32 length + raw bytes). */
/** @param {string} s @returns {string} */
function xafWireStr(s) {
  return bytesConcat([bytesByte(3n), xafWireU32(al_len(s)), s]);
}

/** Encode a fixnum in rt_msg_encode wire format (tag 1 + i64 LE). */
/** @param {bigint} n @returns {string} */
function xafWireFix(n) {
  return bytesConcat([bytesByte(1n), xafWireI64(n)]);
}

/** Decode a 32-bit unsigned little-endian integer from raw wire bytes at off. */
/** @param {string} s @param {bigint} off @returns {bigint} */
function xafWireDecU32(s, off) {
  return (al_at(s, off) | (al_wrap((al_at(s, al_wrap((off + 1n))) << 8n)) | (al_wrap((al_at(s, al_wrap((off + 2n))) << 16n)) | al_wrap((al_at(s, al_wrap((off + 3n))) << 24n)))));
}

/** Build a length-prefixed --sandbox-worker request frame running (format-sexp (fuzz-main)) under seccomp-bpf. */
/** @param {string} src @returns {string} */
function xafWireSbwReq(src) {
  const src2 = (src + "\n(def __xaf-t2-str () (format-sexp (fuzz-main)))");
  const payload = bytesConcat(
    [
      bytesByte(6n),
      xafWireU32(5n),
      xafWireStr(src2),
      xafWireStr("__xaf-t2-str"),
      bytesByte(0n),
      xafWireFix(16777216n),
      xafWireFix(500000n)
    ]
  );
  return bytesConcat([xafWireU32(al_len(payload)), payload]);
}

/** Strictly decode a length-prefixed --sandbox-worker #(sym str) reply frame into (t . (sym-str . val-str)) or (nil . err). */
/** @param {string} raw @returns {XafzOkAny} */
function xafWireDecSbwReply(raw) {
  const rlen = al_len(raw);
  if ((rlen < 15n)) {
    return cons(null, ("truncated sandbox-worker reply bytes=" + al_str(rlen)));
  } else {
    const plen = xafWireDecU32(raw, 0n);
    if ((!(rlen === al_wrap((4n + plen))))) {
      return cons(
        null,
        ("sandbox-worker reply length mismatch header=" + al_str(plen) + " actual=" + al_str(al_wrap((rlen - 4n))))
      );
    } else if ((!(al_at(raw, 4n) === 6n))) {
      return cons(null, ("sandbox-worker reply expected vec tag 6, got " + al_str(al_at(raw, 4n))));
    } else if ((!(xafWireDecU32(raw, 5n) === 2n))) {
      return cons(null, ("sandbox-worker reply expected vec len 2, got " + al_str(xafWireDecU32(raw, 5n))));
    } else if ((!(al_at(raw, 9n) === 4n))) {
      return cons(null, ("sandbox-worker reply expected sym tag 4, got " + al_str(al_at(raw, 9n))));
    } else {
      const s0len = xafWireDecU32(raw, 10n);
      const p1 = al_wrap((14n + s0len));
      if (((s0len < 0n) || (al_wrap((p1 + 5n)) > rlen))) {
        return cons(null, "sandbox-worker reply symbol length out of bounds");
      } else {
        const symS = al_sub(raw, 14n, p1);
        if ((!(al_at(raw, p1) === 3n))) {
          return cons(null, ("sandbox-worker reply expected str tag 3, got " + al_str(al_at(raw, p1))));
        } else {
          const s1len = xafWireDecU32(raw, al_wrap((p1 + 1n)));
          const p2 = al_wrap((p1 + 5n));
          if (((s1len < 0n) || (!(al_wrap((p2 + s1len)) === rlen)))) {
            return cons(null, "sandbox-worker reply string length mismatch");
          } else {
            return cons(true, cons(symS, al_sub(raw, p2, rlen)));
          }
        }
      }
    }
  }
}

/** Run every sampled Tier-2 case directly under comp --sandbox-worker --gc-size 65536 and assert exact parity with Run 1. */
/** @param {string} comp @param {XafzEvalCaseList} t2Cases @param {XafzStrMap} resMap @param {bigint} checked @caps !exec @returns {[(string | null), bigint]} */
function xafVerifyJitT2Gc64kLoop(comp, t2Cases, resMap, checked) {
  if ((t2Cases === null)) {
    return [null, checked];
  } else {
    const ent = head(t2Cases);
    const cidS = al_str(head(ent));
    const src = tail(ent);
    const frame = xafWireSbwReq(src);
    const res = sysExec([comp, "--sandbox-worker", "--gc-size", "65536"], frame);
    const rc = nth(0n, res);
    const out = nth(1n, res);
    const err = nth(2n, res);
    if (((rc < 0n) || (rc >= 128n))) {
      return [("jit_batch_" + cidS + " Tier2 GC64K seccomp SIGNAL CRASH rc=" + al_str(rc) + " err=" + xafTrunc(err, 160n)), checked];
    } else if ((!(rc === 0n))) {
      return [("jit_batch_" + cidS + " Tier2 GC64K seccomp failed rc=" + al_str(rc) + " err=" + xafTrunc(err, 160n)), checked];
    } else {
      const dec = xafWireDecSbwReply(out);
      if ((head(dec) === null)) {
        return [("jit_batch_" + cidS + " Tier2 GC64K seccomp bad reply: " + tail(dec)), checked];
      } else {
        const symS = head(tail(dec));
        const valS = tail(tail(dec));
        const exp = al_map_get_or(resMap, cidS, "");
        if (al_equal(symS, "err")) {
          return [("jit_batch_" + cidS + " Tier2 GC64K seccomp error: " + valS), checked];
        } else if ((!(al_equal(symS, "ok")))) {
          return [("jit_batch_" + cidS + " Tier2 GC64K seccomp unexpected tag: " + symS), checked];
        } else if ((!(al_equal(valS, exp)))) {
          return [("jit_batch_" + cidS + " Tier1 vs Tier2 GC64K seccomp mismatch: T1=" + exp + " T2_GC64K=" + valS), checked];
        } else {
          return xafVerifyJitT2Gc64kLoop(comp, tail(t2Cases), resMap, al_wrap((checked + 1n)));
        }
      }
    }
  }
}

/** Split up to k elements off the front of a JIT-batch case list for chunked alien-eval verification. */
/** @param {XafzEvalCaseList} xs @param {bigint} k @param {XafzEvalCaseList} acc @returns {[XafzEvalCaseList, XafzEvalCaseList]} */
function xafTakeChunk(xs, k, acc) {
  if (((xs === null) || (k <= 0n))) {
    return [reverse(acc), xs];
  } else {
    return xafTakeChunk(tail(xs), al_wrap((k - 1n)), cons(head(xs), acc));
  }
}

/** Build one module-isolated Alien source file evaluating a chunk of JIT-batch cases inside alien-eval without name/builtin collisions. */
/** @param {XafzEvalCaseList} chunk @param {XafzStrList} modLines @param {XafzStrList} callLines @param {bigint} cnt @returns {string} */
function xafBuildEvalChunkSrc(chunk, modLines, callLines, cnt) {
  if ((chunk === null)) {
    return stringJoin(
      [
        stringJoin(reverse(modLines), "\n"),
        "(def xaf-ev-batch-run () !io",
        "  (progn",
        stringJoin(reverse(callLines), "\n"),
        ("    (print \"EVAL_OK " + al_str(cnt) + "\")"),
        "    0))"
      ],
      "\n"
    );
  } else {
    const ent = head(chunk);
    const cidS = al_str(head(ent));
    const src = tail(ent);
    const mname = ("c" + cidS);
    const mdef = ("(module " + mname + " (export fuzz-main)\n" + src + "\n)\n(import " + mname + " :as " + mname + ")");
    const cline = ("    (print (cat \"CASE " + cidS + " \" (format-sexp (" + mname + "/fuzz-main))))");
    return xafBuildEvalChunkSrc(tail(chunk), cons(mdef, modLines), cons(cline, callLines), al_wrap((cnt + 1n)));
  }
}

/** Parse batched alien-eval CASE/EVAL_OK lines, asserting every case in the chunk is unique across chunks and matches JIT Tier-1 exactly. */
/** @param {string} text @param {bigint} i @param {bigint} n @param {bigint} expN @param {XafzStrMap} resMap @param {XafzStrMap} seen @param {bigint} gotN @param {boolean} okP @returns {[(string | null), XafzStrMap]} */
function xafParseEvalChunkOut(text, i, n, expN, resMap, seen, gotN, okP) {
  if ((i >= n)) {
    if ((al_truthy(okP) && (gotN === expN))) {
      return [null, seen];
    } else {
      return [("jit-batch alien-eval incomplete output: parsed=" + al_str(gotN) + " expected=" + al_str(expN)), seen];
    }
  } else {
    const nl = xafFindNl(text, i, n);
    const line = xafTrim(al_sub(text, i, nl));
    const ln = al_len(line);
    const nxt = ((nl < n) ? al_wrap((nl + 1n)) : n);
    if (((ln >= 5n) && al_equal(al_sub(line, 0n, 5n), "CASE "))) {
      const sp = stringFind(line, " ", 5n);
      if ((sp <= 5n)) {
        return [("jit-batch alien-eval malformed CASE line: " + xafTrunc(line, 160n)), seen];
      } else {
        const cidS = al_sub(line, 5n, sp);
        const evS = xafTrim(al_sub(line, al_wrap((sp + 1n)), ln));
        if ((!resMap.has(cidS))) {
          return [("jit_batch_" + cidS + " missing JIT result for eval cross-check"), seen];
        } else if (seen.has(cidS)) {
          return [("jit_batch_" + cidS + " duplicate eval output"), seen];
        } else if ((!(al_equal(evS, al_map_get_or(resMap, cidS, ""))))) {
          return [("jit_batch_" + cidS + " JIT vs alien-eval mismatch: JIT=" + al_map_get_or(resMap, cidS, "") + " EVAL=" + evS), seen];
        } else {
          return xafParseEvalChunkOut(text, nxt, n, expN, resMap, mapPut(seen, cidS, "1"), al_wrap((gotN + 1n)), okP);
        }
      }
    } else if (((ln >= 8n) && al_equal(al_sub(line, 0n, 8n), "EVAL_OK "))) {
      const cntN = xafParseUint(xafTrim(al_sub(line, 8n, ln)));
      if (((cntN === null) || (!(cntN === expN)))) {
        return [("jit-batch alien-eval unexpected EVAL_OK count: " + xafTrunc(line, 160n)), seen];
      } else {
        return xafParseEvalChunkOut(text, nxt, n, expN, resMap, seen, gotN, true);
      }
    } else {
      return xafParseEvalChunkOut(text, nxt, n, expN, resMap, seen, gotN, okP);
    }
  }
}

/** Cross-check 100% of JIT-batch cases against standalone alien-eval in module-isolated chunks of 50 with a custom file prefix. */
// local
/** @param {string} evalBin @param {string} td @param {string} pfx @param {XafzEvalCaseList} evalCases @param {XafzStrMap} resMap @param {XafzStrMap} seen @param {bigint} chunkIdx @param {bigint} checked @caps (!fs !exec) @returns {[(string | null), bigint]} */
function xafVerifyJitEvalBatchedPfx(evalBin, td, pfx, evalCases, resMap, seen, chunkIdx, checked) {
  if ((evalCases === null)) {
    return [null, checked];
  } else {
    const [chunk, rem] = xafTakeChunk(evalCases, 50n, null);
    const cn = xafListLen(chunk);
    const lp = xafPathJoin(td, (pfx + al_str(chunkIdx) + ".aln"));
    const csrc = xafBuildEvalChunkSrc(chunk, null, null, 0n);
    writeFile(lp, csrc);
    const [okev, outev] = xafRunCmd([evalBin, "--eval-file", lp, "--call", "xaf-ev-batch-run"], ("jit-batch alien-eval chunk " + al_str(chunkIdx)));
    if ((okev === null)) {
      return [outev, checked];
    } else {
      const [perr, seen2] = xafParseEvalChunkOut(outev, 0n, al_len(outev), cn, resMap, seen, 0n, null);
      if ((!(perr === null))) {
        return [perr, checked];
      } else {
        return xafVerifyJitEvalBatchedPfx(evalBin, td, pfx, rem, resMap, seen2, al_wrap((chunkIdx + 1n)), al_wrap((checked + cn)));
      }
    }
  }
}

/** Execute one sharded slice [start-i .. end-i) of the JIT batch across Tier-1/Tier-2, GC64K Tier-1, GC64K Tier-2 seccomp-bpf, and alien-eval. */
// local
/** @param {XafzCfg} cfg @param {string} td @param {string} drvLp @param {bigint} shardId @param {bigint} startI @param {bigint} endI @param {string} dataSrc @param {XafzEvalCaseList} evalCases @param {XafzEvalCaseList} t2Cases @caps (!fs !exec) @returns {[(string | null), bigint, bigint]} */
function xafRunJitShard(cfg, td, drvLp, shardId, startI, endI, dataSrc, evalCases, t2Cases) {
  const comp = (cfg.get("compiler") ?? null);
  const evalBin = (cfg.get("eval") ?? null);
  const shardN = al_wrap((endI - startI));
  const expT2 = xafListLen(t2Cases);
  const dataLp = xafPathJoin(td, ("jit_batch_s" + al_str(shardId) + ".aln"));
  writeFile(dataLp, dataSrc);
  const [ok1, out1] = xafRunCmd([comp, "--jit-aln", drvLp, "--call", "xaf-jit-batch-run", "--aln-file-arg", dataLp], "jit-batch Run 1 (Tier1 + Tier2 seccomp)");
  if ((ok1 === null)) {
    return [out1, 0n, 0n];
  } else {
    const [pok1, resMap, t2Cnt, perr1] = xafParseBatchOutLoop(out1, 0n, al_len(out1), shardN, expT2, new Map(), null, 0n);
    if ((pok1 === null)) {
      return [("jit-batch Run 1 failed: " + (al_truthy(perr1) ? perr1 : "unknown")), 0n, 0n];
    } else {
      const [ok2, out2] = xafRunCmd([
  comp,
  "--gc-size",
  "65536",
  "--jit-aln",
  drvLp,
  "--call",
  "xaf-jit-batch-run-t1",
  "--aln-file-arg",
  dataLp
], "jit-batch Run 2 (GC64K Tier1)");
      if ((ok2 === null)) {
        return [out2, 0n, 0n];
      } else {
        const [pok2, resMap2, _t22, perr2] = xafParseBatchOutLoop(out2, 0n, al_len(out2), shardN, 0n, new Map(), null, 0n);
        if ((pok2 === null)) {
          return [("jit-batch Run 2 failed: " + (al_truthy(perr2) ? perr2 : "unknown")), 0n, 0n];
        } else {
          const derr = xafDiffResMaps(resMap, resMap2, startI, endI, "GC64K_T1");
          if ((!(derr === null))) {
            return [derr, 0n, 0n];
          } else {
            const [et2, t2GcCnt] = xafVerifyJitT2Gc64kLoop(comp, t2Cases, resMap, 0n);
            if ((!(et2 === null))) {
              return [et2, 0n, 0n];
            } else if ((!(t2GcCnt === t2Cnt))) {
              return [("jit-batch Tier2 GC64K count mismatch: expected=" + al_str(t2Cnt) + " got=" + al_str(t2GcCnt)), 0n, 0n];
            } else {
              const [eev, jeCnt] = xafVerifyJitEvalBatchedPfx(evalBin, td, ("jit_ev_s" + al_str(shardId) + "_chunk_"), evalCases, resMap, new Map(), 0n, 0n);
              if ((!(eev === null))) {
                return [eev, 0n, 0n];
              } else {
                return [null, t2Cnt, jeCnt];
              }
            }
          }
        }
      }
    }
  }
}

/** Execute the fast JIT batch harness across normal Tier-1/Tier-2, GC64K Tier-1, real GC64K Tier-2 seccomp-bpf, and 100% batched alien-eval oracle. */
/** @param {XafzCfg} cfg @param {string} td @param {bigint} jitN @param {bigint} seed @caps (!fs !exec) @returns {[(string | null), bigint, bigint]} */
function xafRunJitBatch(cfg, td, jitN, seed) {
  if ((jitN <= 0n)) {
    return [null, 0n, 0n];
  } else {
    const drvLp = xafPathJoin(td, "jit_batch_drv.aln");
    const [_s2, dataSrc, evalCases, t2Cases] = xafGenJitBatchLoop(0n, jitN, (seed ^ 1659781337n), null, null, null);
    writeFile(drvLp, xafJitBatchDriverSrc());
    return xafRunJitShard(cfg, td, drvLp, 0n, 0n, jitN, dataSrc, evalCases, t2Cases);
  }
}

/** Return the smaller of two fixnum integers. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xafMin2(a, b) {
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/** Pack the read-only worker tool paths, flags, and prelude/driver settings into a map for actor pool workers. */
/** @param {string} comp @param {string} optBin @param {string} evalBin @param {string} airEvalBin @param {string} irVer @param {boolean} irVerify @param {string} leanTool @param {unknown} leanBin @param {boolean} leanOracle @param {boolean} deferLean @param {unknown} preludePrefix @param {boolean} preludeOk @param {string} leanPathEnv @param {string} jitDrv @returns {XafzCfg} */
function xafWorkerCfg(comp, optBin, evalBin, airEvalBin, irVer, irVerify, leanTool, leanBin, leanOracle, deferLean, preludePrefix, preludeOk, leanPathEnv, jitDrv) {
  const m = new Map();
  const m_2 = mapPut(m, "compiler", comp);
  const m_3 = mapPut(m_2, "opt", optBin);
  const m_4 = mapPut(m_3, "eval", evalBin);
  const m_5 = mapPut(m_4, "air-eval", airEvalBin);
  const m_6 = mapPut(m_5, "ir-verifier", irVer);
  const m_7 = mapPut(m_6, "ir-verify", irVerify);
  const m_8 = mapPut(m_7, "lean", leanTool);
  const m_9 = mapPut(m_8, "lean-bin", leanBin);
  const m_10 = mapPut(m_9, "lean-oracle", leanOracle);
  const m_11 = mapPut(m_10, "defer-lean", deferLean);
  const m_12 = mapPut(m_11, "prelude-prefix", preludePrefix);
  const m_13 = mapPut(m_12, "prelude-ok", preludeOk);
  const m_14 = mapPut(m_13, "lean-path-env", leanPathEnv);
  const m_15 = mapPut(m_14, "jit-drv", jitDrv);
  return m_15;
}

/** Execute one queued pool job (case, JIT shard, Lean prelude compile, or deferred Lean oracle check) inside a worker actor. */
/** @param {XafzCfg} cfg @param {string} td @param {readonly unknown[]} job @caps (!fs !exec !try) @returns {XafzWorkerRes} */
function xafExecPoolJob(cfg, td, job) {
  const kind = nth(0n, job);
  const idx = nth(1n, job);
  if (al_eq(kind, sym("case"))) {
    const cid = nth(2n, job);
    const mode = nth(3n, job);
    const src = nth(4n, job);
    const [err, leanOut, irSk] = xafRunCaseEx(cfg, td, cid, mode, src);
    return [idx, cid, err, irSk, 0n, leanOut];
  } else if (al_eq(kind, sym("jit-shard"))) {
    const sid = nth(2n, job);
    const sStart = nth(3n, job);
    const sEnd = nth(4n, job);
    const dsrc = nth(5n, job);
    const evs = nth(6n, job);
    const t2s = nth(7n, job);
    const [err, t2N, jeN] = xafRunJitShard(cfg, td, (cfg.get("jit-drv") ?? null), sid, sStart, sEnd, dsrc, evs, t2s);
    return [idx, ("jit-shard-" + al_str(sid)), err, t2N, jeN, ""];
  } else if (al_eq(kind, sym("lean-prelude"))) {
    const ok = xafCompileLeanPrelude((cfg.get("lean-bin") ?? null), td);
    return [idx, "lean-prelude", (al_truthy(ok) ? null : "prelude-fallback"), 0n, 0n, ""];
  } else if (al_eq(kind, sym("lean-check"))) {
    const cid = nth(2n, job);
    const nativeOut = nth(3n, job);
    const err = xafLeanCheckExtracted((cfg.get("lean-bin") ?? null), td, cid, nativeOut, al_map_get_or(cfg, "prelude-prefix", null), al_map_get_or(cfg, "prelude-ok", null), al_map_get_or(cfg, "lean-path-env", ""));
    return [idx, cid, err, 0n, 0n, ""];
  } else {
    const jitN = nth(2n, job);
    const seedAfter = nth(3n, job);
    const [err, t2N, jeN] = xafRunJitBatch(cfg, td, jitN, seedAfter);
    return [idx, "jit-batch", err, t2N, jeN, ""];
  }
}

/** Extract the job index and human-readable case id for active-worker tracking and crash attribution. */
/** @param {readonly unknown[]} job @returns {XafzJobMetaT} */
function xafJobMeta(job) {
  const kind = nth(0n, job);
  const idx = nth(1n, job);
  if ((al_eq(kind, sym("case")) || al_eq(kind, sym("lean-check")))) {
    return [idx, nth(2n, job)];
  } else if (al_eq(kind, sym("lean-prelude"))) {
    return [idx, "lean-prelude"];
  } else if (al_eq(kind, sym("jit-shard"))) {
    return [idx, ("jit-shard-" + al_str(nth(2n, job)))];
  } else {
    return [idx, "jit-batch"];
  }
}

/** Receive fuzz jobs from the coordinator, run each under xa-try, and send tagged results back until nil shutdown. */
/** @param {Pid} parent @param {XafzCfg} cfg @param {string} td @caps (!actors !fs !exec !try) @returns {unknown} */
function xafPoolWorkerLoop(parent, cfg, td) {
  const cont = (() => {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg === null)) {
      return null;
    }
    const job = __xar_msg;
    const tr = xaTry(
      (() => {
        return xafExecPoolJob(cfg, td, job);
      })
    );
    const res = (
      (vecp(tr) && al_eq(al_vec_get_or(tr, 0n, null), sym("ok")))
        ? al_vec_get_or(tr, 1n, null)
        : (() => {
          const meta = xafJobMeta(job);
          const idx = al_at(meta, 0n);
          const cid = al_at(meta, 1n);
          return [idx, cid, ("fuzz worker exception: " + al_str(al_vec_get_or(tr, 1n, null))), 0n, 0n, ""];
        })()
    );
    send(parent, cons(self(), res));
    return true;
  })();
  if (al_truthy(cont)) {
    return xafPoolWorkerLoop(parent, cfg, td);
  } else {
    return null;
  }
}

/** Actor entrypoint that reconstructs worker config from spawn arguments and enters the job loop. */
/** @param {Pid} parent @param {string} td @param {string} comp @param {string} optBin @param {string} evalBin @param {string} airEvalBin @param {string} irVer @param {boolean} irVerify @param {string} leanTool @param {unknown} leanBin @param {boolean} leanOracle @param {boolean} deferLean @param {unknown} preludePrefix @param {boolean} preludeOk @param {string} leanPathEnv @param {string} jitDrv @caps (!actors !fs !exec !try) @returns {unknown} */
function xafPoolWorker(parent, td, comp, optBin, evalBin, airEvalBin, irVer, irVerify, leanTool, leanBin, leanOracle, deferLean, preludePrefix, preludeOk, leanPathEnv, jitDrv) {
  const cfg = xafWorkerCfg(comp, optBin, evalBin, airEvalBin, irVer, irVerify, leanTool, leanBin, leanOracle, deferLean, preludePrefix, preludeOk, leanPathEnv, jitDrv);
  return xafPoolWorkerLoop(parent, cfg, td);
}

/** Spawn and monitor n worker actors for bounded parallel fuzz execution. */
/** @param {Pid} parent @param {bigint} n @param {string} td @param {XafzCfg} cfg @param {XafzPidList} acc @caps (!actors !fs !exec !try) @returns {XafzPidList} */
function xafSpawnPoolWorkers(parent, n, td, cfg, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    const pid = spawn(
      xafPoolWorker,
      [
        parent,
        td,
        (cfg.get("compiler") ?? null),
        (cfg.get("opt") ?? null),
        (cfg.get("eval") ?? null),
        (cfg.get("air-eval") ?? null),
        (cfg.get("ir-verifier") ?? null),
        (cfg.get("ir-verify") ?? null),
        (cfg.get("lean") ?? null),
        (cfg.get("lean-bin") ?? null),
        (cfg.get("lean-oracle") ?? null),
        al_map_get_or(cfg, "defer-lean", null),
        al_map_get_or(cfg, "prelude-prefix", null),
        al_map_get_or(cfg, "prelude-ok", null),
        al_map_get_or(cfg, "lean-path-env", ""),
        al_map_get_or(cfg, "jit-drv", "")
      ]
    );
    monitor(pid);
    return xafSpawnPoolWorkers(parent, al_wrap((n - 1n)), td, cfg, cons(pid, acc));
  }
}

/** Build a PID-to-bool membership map tracking monitored pool workers for clean DOWN draining between waves. */
// local
/** @param {XafzPidList} pids @param {ReadonlyMap<Pid, boolean>} acc @returns {ReadonlyMap<Pid, boolean>} */
function xafInitLivePids(pids, acc) {
  if ((pids === null)) {
    return acc;
  } else {
    return xafInitLivePids(tail(pids), mapPut(acc, head(pids), true));
  }
}

/** Drain remaining worker monitor DOWN notices so none leak across Wave 1 and Wave 2. */
// local
/** @param {ReadonlyMap<Pid, boolean>} live @caps !actors @returns {unknown} */
function xafDrainWorkerDowns(live) {
  if ((al_len(live) <= 0n)) {
    return null;
  } else {
    const wpid = (() => {
      const __xar_msg = recv(); // recv-match
      if ((isPair(__xar_msg) && (head(__xar_msg) === sym("down")) && (isPair(tail(__xar_msg)) && true && (isPair(tail(tail(__xar_msg))) && true && (tail(tail(tail(__xar_msg))) === null))))) {
        const p = head(tail(__xar_msg));
        if (live.has(p)) {
          return p;
        }
      }
      return null;
    })();
    return xafDrainWorkerDowns(mapDel(live, wpid));
  }
}

/** Prime each spawned worker actor with its first queued job (or nil if fewer jobs than workers). */
/** @param {XafzPidList} pids @param {XafzJobList} jobs @param {bigint} pending @param {XafzActiveMap} active @caps !actors @returns {[XafzJobList, bigint, XafzActiveMap]} */
function xafDispatchInit(pids, jobs, pending, active) {
  if ((pids === null)) {
    return [jobs, pending, active];
  } else if ((jobs === null)) {
    send(head(pids), null);
    return xafDispatchInit(tail(pids), null, pending, active);
  } else {
    const wpid = head(pids);
    const job = head(jobs);
    send(wpid, job);
    return xafDispatchInit(tail(pids), tail(jobs), al_wrap((pending + 1n)), mapPut(active, wpid, xafJobMeta(job)));
  }
}

/** Mark all remaining undispatched jobs as failed when no live workers remain after worker crashes. */
/** @param {XafzJobList} remJobs @param {unknown} reason @param {XafzPoolResMap} resMap @returns {XafzPoolResMap} */
function xafFailQueued(remJobs, reason, resMap) {
  if ((remJobs === null)) {
    return resMap;
  } else {
    const meta = xafJobMeta(head(remJobs));
    const idx = al_at(meta, 0n);
    const cid = al_at(meta, 1n);
    const msg = ("fuzz worker crashed on " + cid + ": " + al_str(reason));
    return xafFailQueued(tail(remJobs), reason, mapPut(resMap, idx, [cid, msg, 0n, 0n, ""]));
  }
}

/** Coordinate worker completions, monitor 'down crash notices, and feed queued jobs until all results settle. */
/** @param {XafzJobList} remJobs @param {bigint} pending @param {XafzPoolResMap} resMap @param {XafzActiveMap} active @param {ReadonlyMap<Pid, boolean>} live @caps !actors @returns {[XafzPoolResMap, ReadonlyMap<Pid, boolean>]} */
function xafPoolLoop(remJobs, pending, resMap, active, live) {
  if ((pending <= 0n)) {
    return [resMap, live];
  } else {
    const wrap = recv();
    if ((pairp(wrap) && al_eq(head(wrap), sym("down")))) {
      const wpid = nth(1n, wrap);
      const reason = nth(2n, wrap);
      const live1 = (live.has(wpid) ? mapDel(live, wpid) : live);
      if ((!active.has(wpid))) {
        return xafPoolLoop(remJobs, pending, resMap, active, live1);
      } else {
        const meta = (active.get(wpid) ?? null);
        const idx = al_at(meta, 0n);
        const cid = al_at(meta, 1n);
        const msg = ("fuzz worker crashed on " + cid + ": " + al_str(reason));
        const nactive = mapDel(active, wpid);
        const nrm = mapPut(resMap, idx, [cid, msg, 0n, 0n, ""]);
        const npend = al_wrap((pending - 1n));
        if (((npend <= 0n) && pairp(remJobs))) {
          return [xafFailQueued(remJobs, reason, nrm), live1];
        } else {
          return xafPoolLoop(remJobs, npend, nrm, nactive, live1);
        }
      }
    } else {
      const wpid = head(wrap);
      const res = tail(wrap);
      const idx = al_at(res, 0n);
      const nactive = (active.has(wpid) ? mapDel(active, wpid) : active);
      const nrm = mapPut(resMap, idx, [al_at(res, 1n), al_at(res, 2n), al_at(res, 3n), al_at(res, 4n), al_at(res, 5n)]);
      if ((remJobs === null)) {
        send(wpid, null);
        return xafPoolLoop(null, al_wrap((pending - 1n)), nrm, nactive, live);
      } else {
        const njob = head(remJobs);
        send(wpid, njob);
        return xafPoolLoop(tail(remJobs), pending, nrm, mapPut(nactive, wpid, xafJobMeta(njob)), live);
      }
    }
  }
}

/** Run one wave of pool jobs across up to max-workers actors and drain worker DOWN notices before returning results. */
// local
/** @param {XafzCfg} cfg @param {string} td @param {XafzJobList} jobsList @param {bigint} maxWorkers @caps (!actors !fs !exec !try) @returns {XafzPoolResMap} */
function xafRunPoolWave(cfg, td, jobsList, maxWorkers) {
  const tot = xafListLen(jobsList);
  if ((tot <= 0n)) {
    return new Map();
  } else {
    const nw = xafMin2(maxWorkers, tot);
    const pids = xafSpawnPoolWorkers(self(), nw, td, cfg, null);
    const live0 = xafInitLivePids(pids, new Map());
    const [rem, pend, active] = xafDispatchInit(pids, jobsList, 0n, new Map());
    const [resMap, liveRem] = xafPoolLoop(rem, pend, new Map(), active, live0);
    xafDrainWorkerDowns(liveRem);
    return resMap;
  }
}

/** Wrap curated --self-test cases into indexed actor pool jobs and pre-count expected Lean, IR, and AIR-eval checks. */
/** @param {XafzCuratedList} cases @param {bigint} idx @param {boolean} wantLean @param {boolean} wantIr @param {bigint} leanCnt @param {bigint} irCnt @param {bigint} airCnt @param {XafzJobList} acc @returns {[XafzJobList, bigint, bigint, bigint, bigint]} */
function xafBuildCuratedJobs(cases, idx, wantLean, wantIr, leanCnt, irCnt, airCnt, acc) {
  if ((cases === null)) {
    return [reverse(acc), idx, leanCnt, irCnt, airCnt];
  } else {
    const c = head(cases);
    const mode = al_at(c, 0n);
    const cname = al_at(c, 1n);
    const src = al_at(c, 2n);
    const job = [sym("case"), idx, cname, mode, src];
    const [nlean, nir, nair] = xafMBumpCounts(wantLean, wantIr, mode, leanCnt, irCnt, airCnt);
    return xafBuildCuratedJobs(tail(cases), al_wrap((idx + 1n)), wantLean, wantIr, nlean, nir, nair, cons(job, acc));
  }
}

/** Pre-generate deterministic random fuzz programs (6 modes) into indexed actor pool jobs so parallelism preserves seed order. */
/** @param {bigint} i @param {bigint} total @param {bigint} idx @param {bigint} seed @param {boolean} wantLean @param {boolean} wantIr @param {bigint} leanCnt @param {bigint} irCnt @param {bigint} airCnt @param {XafzJobList} acc @returns {[XafzJobList, bigint, bigint, bigint, bigint, bigint]} */
function xafBuildFuzzJobs(i, total, idx, seed, wantLean, wantIr, leanCnt, irCnt, airCnt, acc) {
  if ((i >= total)) {
    return [reverse(acc), idx, seed, leanCnt, irCnt, airCnt];
  } else {
    const mode = al_mod(i, 6n);
    const cid = ("fuzz_" + al_str(i));
    const [s2, src] = xafGenByMode(seed, mode);
    const [nlean, nir, nair] = xafMBumpCounts(wantLean, wantIr, mode, leanCnt, irCnt, airCnt);
    return xafBuildFuzzJobs(al_wrap((i + 1n)), total, al_wrap((idx + 1n)), s2, wantLean, wantIr, nlean, nir, nair, cons([sym("case"), idx, cid, mode, src], acc));
  }
}

/** Partition jit-n deterministic JIT-batch cases into balanced shard jobs while preserving global case IDs and PRNG sequence. */
// local
/** @param {bigint} i @param {bigint} jitN @param {bigint} shardSz @param {bigint} shardId @param {bigint} jobIdx @param {bigint} seed @param {XafzJobList} acc @returns {[XafzJobList, bigint]} */
function xafBuildJitShardJobs(i, jitN, shardSz, shardId, jobIdx, seed, acc) {
  if ((i >= jitN)) {
    return [reverse(acc), jobIdx];
  } else {
    const endI = xafMin2(al_wrap((i + shardSz)), jitN);
    const [s2, dataSrc, evalCases, t2Cases] = xafGenJitBatchLoop(i, endI, seed, null, null, null);
    const job = [sym("jit-shard"), jobIdx, shardId, i, endI, dataSrc, evalCases, t2Cases];
    return xafBuildJitShardJobs(endI, jitN, shardSz, al_wrap((shardId + 1n)), al_wrap((jobIdx + 1n)), s2, cons(job, acc));
  }
}

/** Scan settled pool results in deterministic index order [i .. total-1] and return the first missing or failing case error. */
/** @param {XafzPoolResMap} resMap @param {bigint} i @param {bigint} total @returns {(string | null)} */
function xafCheckPoolCases(resMap, i, total) {
  if ((i >= total)) {
    return null;
  } else if ((!resMap.has(i))) {
    return ("missing pool result for case idx=" + al_str(i));
  } else {
    const ent = (resMap.get(i) ?? null);
    const err = al_at(ent, 1n);
    if ((!(err === null))) {
      return err;
    } else {
      return xafCheckPoolCases(resMap, al_wrap((i + 1n)), total);
    }
  }
}

/** Verify all JIT-shard results [i .. end-idx-1] in deterministic order and sum Tier-2 and eval counts. */
// local
/** @param {XafzPoolResMap} resMap @param {bigint} i @param {bigint} endIdx @param {bigint} t2Acc @param {bigint} jeAcc @returns {[(string | null), bigint, bigint]} */
function xafCheckJitShards(resMap, i, endIdx, t2Acc, jeAcc) {
  if ((i >= endIdx)) {
    return [null, t2Acc, jeAcc];
  } else if ((!resMap.has(i))) {
    return [("missing pool result for jit-shard idx=" + al_str(i)), 0n, 0n];
  } else {
    const ent = (resMap.get(i) ?? null);
    const err = al_at(ent, 1n);
    if ((!(err === null))) {
      return [err, 0n, 0n];
    } else {
      return xafCheckJitShards(resMap, al_wrap((i + 1n)), endIdx, al_wrap((t2Acc + al_at(ent, 2n))), al_wrap((jeAcc + al_at(ent, 3n))));
    }
  }
}

/** Collect deferred Lean oracle check jobs from Wave 1 results in deterministic case index order [i .. idx2-1]. */
// local
/** @param {XafzPoolResMap} resMap @param {bigint} i @param {bigint} idx2 @param {bigint} lidx @param {XafzJobList} acc @returns {[XafzJobList, bigint]} */
function xafCollectDeferredLeanJobs(resMap, i, idx2, lidx, acc) {
  if ((i >= idx2)) {
    return [reverse(acc), lidx];
  } else {
    const ent = (resMap.get(i) ?? null);
    const cid = al_at(ent, 0n);
    const lout = al_at(ent, 4n);
    if ((al_len(lout) > 0n)) {
      return xafCollectDeferredLeanJobs(resMap, al_wrap((i + 1n)), idx2, al_wrap((lidx + 1n)), cons([sym("lean-check"), lidx, cid, lout], acc));
    } else {
      return xafCollectDeferredLeanJobs(resMap, al_wrap((i + 1n)), idx2, lidx, acc);
    }
  }
}

/** Sum IR-verifier skip counts recorded in slot 2 across settled pool case results [i .. total-1]. */
// local
/** @param {XafzPoolResMap} resMap @param {bigint} i @param {bigint} total @param {bigint} acc @returns {bigint} */
function xafSumPoolIrSkips(resMap, i, total, acc) {
  if ((i >= total)) {
    return acc;
  } else {
    const sk = (resMap.has(i) ? al_at((resMap.get(i) ?? null), 2n) : 0n);
    return xafSumPoolIrSkips(resMap, al_wrap((i + 1n)), total, al_wrap((acc + sk)));
  }
}

/** Run curated, random, and JIT-batch fuzz suites sequentially (--jobs 1), sharing a fresh per-run FuzzPrelude.olean when >= 2 Lean cases run. */
/** @param {XafzCfg} cfg @param {string} td @param {boolean} selfTest @param {bigint} count @param {bigint} jitN @caps (!fs !exec !try) @returns {[(string | null), bigint, bigint, bigint, bigint, bigint, bigint]} */
function xafRunSerial(cfg, td, selfTest, count, jitN) {
  const wantLean = al_map_get_or(cfg, "lean-oracle", null);
  const estLean = (
    al_truthy(wantLean)
      ? al_wrap(((al_truthy(selfTest) ? 2n : 0n) + al_wrap((al_div(count, 3n) + ((al_mod(count, 6n) > 0n) ? 1n : 0n)))))
      : 0n
  );
  const cfgUse = (
    (al_truthy(wantLean) && (estLean >= 2n))
      ? (() => {
        const ppfx = xafPrepareLeanPrelude((cfg.get("lean") ?? null), td);
        if ((ppfx === null)) {
          return cfg;
        } else {
          const pok = xafCompileLeanPrelude((cfg.get("lean-bin") ?? null), td);
          return mapPut(mapPut(mapPut(cfg, "prelude-prefix", ppfx), "prelude-ok", pok), "lean-path-env", xafLeanPathEnv(td));
        }
      })()
      : cfg
  );
  const [eCur, leanC0, irC0, airC0, irSk0] = (
  al_truthy(selfTest)
    ? xafRunCuratedLoop(cfgUse, td, xafCuratedCases(), 0n, 0n, 0n, 0n)
    : [null, 0n, 0n, 0n, 0n]
);
  if ((!(eCur === null))) {
    return [eCur, leanC0, irC0, airC0, 0n, 0n, irSk0];
  } else {
    const [eRnd, leanC1, irC1, airC1, seedAfter, irSk1] = xafRunFuzzLoop(cfgUse, td, 0n, count, al_map_get_or(cfgUse, "seed", 1337n), leanC0, irC0, airC0, irSk0);
    if ((!(eRnd === null))) {
      return [eRnd, leanC1, irC1, airC1, 0n, 0n, irSk1];
    } else {
      const [eJb, t2N, jeN] = xafRunJitBatch(cfgUse, td, jitN, seedAfter);
      if ((!(eJb === null))) {
        return [eJb, leanC1, irC1, airC1, 0n, 0n, irSk1];
      } else {
        return [null, leanC1, irC1, airC1, t2N, jeN, irSk1];
      }
    }
  }
}

/**
 * Dispatch cases that also run AIR evaluation (and possibly Lean) ahead of cheaper cases.
 * Case indices stay in seed order for result accounting; each group keeps its original order.
 */
// local
/** @param {XafzJobList} jobs @param {XafzJobList} heavy @param {XafzJobList} light @returns {XafzJobList} */
function xafPrioritizeCases(jobs, heavy, light) {
  if ((jobs === null)) {
    return append(reverse(heavy), reverse(light));
  } else {
    const job = head(jobs);
    const mode = nth(3n, job);
    if (((mode === 0n) || (mode === 1n))) {
      return xafPrioritizeCases(tail(jobs), cons(job, heavy), light);
    } else {
      return xafPrioritizeCases(tail(jobs), heavy, cons(job, light));
    }
  }
}

/** Return the smallest index in [i .. total-1] with a missing result or non-nil error, or total if all succeeded. */
// local
/** @param {XafzPoolResMap} resMap @param {bigint} i @param {bigint} total @returns {bigint} */
function xafFirstPoolErrIdx(resMap, i, total) {
  if ((i >= total)) {
    return total;
  } else if ((!resMap.has(i))) {
    return i;
  } else if ((!(al_at((resMap.get(i) ?? null), 1n) === null))) {
    return i;
  } else {
    return xafFirstPoolErrIdx(resMap, al_wrap((i + 1n)), total);
  }
}

/**
 * Run curated, random, and sharded JIT-batch fuzz suites across a bounded !actors pool with overlapped fresh FuzzPrelude.olean compilation.
 * Preserves exact deterministic first-failure ordering: deferred Lean checks for cases < err-idx run BEFORE reporting err-idx or JIT-batch errors.
 */
/** @param {XafzCfg} cfg @param {string} td @param {boolean} selfTest @param {bigint} count @param {bigint} jitN @param {bigint} jobs @caps (!actors !fs !exec !try) @returns {[(string | null), bigint, bigint, bigint, bigint, bigint, bigint]} */
function xafRunParallel(cfg, td, selfTest, count, jitN, jobs) {
  const wantLean = al_map_get_or(cfg, "lean-oracle", null);
  const wantIr = al_map_get_or(cfg, "ir-verify", null);
  const seed0 = al_map_get_or(cfg, "seed", 1337n);
  const [curJobs, idx1, leanC0, irC0, airC0] = (
  al_truthy(selfTest)
    ? xafBuildCuratedJobs(xafCuratedCases(), 0n, wantLean, wantIr, 0n, 0n, 0n, null)
    : [null, 0n, 0n, 0n, 0n]
);
  const [rndJobs, idx2, seedAfter, leanC1, irC1, airC1] = xafBuildFuzzJobs(0n, count, idx1, seed0, wantLean, wantIr, leanC0, irC0, airC0, null);
  const drvLp = ((jitN > 0n) ? xafPathJoin(td, "jit_batch_drv.aln") : "");
  const _wdrv = ((jitN > 0n) ? writeFile(drvLp, xafJitBatchDriverSrc()) : null);
  const rawSsz = ((jitN > 0n) ? al_div(al_wrap((jitN + al_wrap((jobs - 1n)))), jobs) : 0n);
  const shardSz = ((rawSsz < 2n) ? 2n : rawSsz);
  const [jitJobs, idx3] = (
  (jitN > 0n)
    ? xafBuildJitShardJobs(0n, jitN, shardSz, 0n, idx2, (seedAfter ^ 1659781337n), null)
    : [null, idx2]
);
  const preludePrefix = (
    (al_truthy(wantLean) && (leanC1 >= 2n))
      ? xafPrepareLeanPrelude((cfg.get("lean") ?? null), td)
      : null
  );
  const useDefer = al_bool((!(preludePrefix === null)));
  const caseJobs = xafPrioritizeCases(append(curJobs, rndJobs), null, null);
  const workJobs = append(jitJobs, caseJobs);
  const allJobs = (al_truthy(useDefer) ? cons([sym("lean-prelude"), idx3], workJobs) : workJobs);
  const cfgW1 = mapPut(mapPut(cfg, "defer-lean", useDefer), "jit-drv", drvLp);
  if ((allJobs === null)) {
    return [null, leanC1, irC1, airC1, 0n, 0n, 0n];
  } else {
    const resMap = xafRunPoolWave(cfgW1, td, allJobs, jobs);
    const errIdx = xafFirstPoolErrIdx(resMap, 0n, idx2);
    const irSk = xafSumPoolIrSkips(resMap, 0n, idx2, 0n);
    const leanErr = (
      (!al_truthy(useDefer))
        ? null
        : (() => {
          const [leanJobs, ln] = xafCollectDeferredLeanJobs(resMap, 0n, errIdx, 0n, null);
          if (((errIdx === idx2) && (!(ln === leanC1)))) {
            return ("deferred Lean oracle count mismatch: expected=" + al_str(leanC1) + " got=" + al_str(ln));
          } else if ((ln <= 0n)) {
            return null;
          } else {
            const preludeOk = (al_bool(resMap.has(idx3)) && al_bool((al_at((resMap.get(idx3) ?? null), 1n) === null)));
            const cfgW2 = mapPut(mapPut(mapPut(cfg, "prelude-prefix", preludePrefix), "prelude-ok", preludeOk), "lean-path-env", xafLeanPathEnv(td));
            const lmap = xafRunPoolWave(cfgW2, td, leanJobs, jobs);
            return xafCheckPoolCases(lmap, 0n, ln);
          }
        })()
    );
    if ((!(leanErr === null))) {
      return [leanErr, leanC1, irC1, airC1, 0n, 0n, irSk];
    } else if ((errIdx < idx2)) {
      return [xafCheckPoolCases(resMap, errIdx, idx2), leanC1, irC1, airC1, 0n, 0n, irSk];
    } else {
      const [jitErr, t2N, jeN] = xafCheckJitShards(resMap, idx2, idx3, 0n, 0n);
      if ((!(jitErr === null))) {
        return [jitErr, leanC1, irC1, airC1, 0n, 0n, irSk];
      } else if (((jitN > 0n) && (!(jeN === jitN)))) {
        return [("jit-batch eval count mismatch: expected=" + al_str(jitN) + " got=" + al_str(jeN)), leanC1, irC1, airC1, 0n, 0n, irSk];
      } else {
        return [null, leanC1, irC1, airC1, t2N, jeN, irSk];
      }
    }
  }
}

/** Print CLI usage, flags, and default sibling-binary paths for alien-fuzz. */
/** @caps !io @returns {bigint} */
function xafPrintHelp() {
  print("Alien Pure Differential Fuzzer + IR Verifier + AIR-Eval + Batch JIT + Lean 4 Oracle");
  print("");
  print("Usage: alien-fuzz [options]");
  print("  --seed <N>            PRNG seed (default: 1337)");
  print("  --family <name>       Opt-in generator family (t18a or t21c; t18a supports --parse-only)");
  print("  --count <K>           Full ELF/opt/eval/AIR/IR fuzz count (default: 15 self-test, 25 default)");
  print("  --jit-batch <N>       Fast batch JIT/GC64K/seccomp count (default: 40 self-test, 60 default; 0 disables)");
  print("  --jobs <N>            Parallel worker actors 1..16 (default: 6)");
  print("  --compiler <path>     Compiler binary (default: next to this executable: alien-compiler)");
  print("  --eval <path>         Evaluator binary (default: next to this executable: alien-eval)");
  print("  --air-eval <path>     AIR evaluator binary (default: next to this executable: alien-air-eval)");
  print("  --opt <path>          Optimizer binary (default: next to this executable: alien-opt)");
  print("  --ir-verifier <path>  Live IR CFG verifier binary (default: next to this executable: alien-ir-verify)");
  print("  --ir-verify           Require live IR CFG verification on every full fuzz case");
  print("  --no-ir-verify        Disable live IR CFG verification");
  print("  --lean <path>         Lean extractor binary (default: next to this executable: alien-lean)");
  print("  --lean-bin <path>     Lean 4 binary (fails closed if non-executable; auto-detects when omitted)");
  print("  --lean-oracle         Require Lean 4 differential oracle (fails closed if lean/alien-lean unavailable)");
  print("  --keep-workspace      Preserve temporary workspace directory on failure (also ALIEN_FUZZ_KEEP_WORK=1)");
  print("  --self-test           Run deterministic curated + random + batch JIT fuzz suite");
  print("  --help, -h            Show this help message");
  return 0n;
}

/**
 * Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
 * resolved), never CWD-relative: running a tool inside an untrusted checkout must not
 * execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
 * Scan backward to find the last '/' separator in an absolute executable path.
 */
/** @param {string} s @param {bigint} i @returns {bigint} */
function xafLastSlash(s, i) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 47n)) {
    return i;
  } else {
    return xafLastSlash(s, al_wrap((i - 1n)));
  }
}

/** Resolve the directory containing the running alien-fuzz binary via /proc/self/exe without forking (falling back to readlink). */
/** @caps (!fs-ro !exec) @returns {(string | null)} */
function xafSelfDir() {
  const direct = sysReadlink("/proc/self/exe");
  if (((!(direct === null)) && (al_len(direct) > 1n) && (al_at(direct, 0n) === 47n))) {
    const i = xafLastSlash(direct, al_wrap((al_len(direct) - 1n)));
    if ((i > 0n)) {
      return al_sub(direct, 0n, i);
    } else {
      return "/";
    }
  } else {
    const ex = sysExec(["/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"], "");
    const raw = nth(1n, ex);
    const n0 = al_len(raw);
    const out = (
      ((n0 > 0n) && (al_at(raw, al_wrap((n0 - 1n))) === 10n))
        ? al_sub(raw, 0n, al_wrap((n0 - 1n)))
        : raw
    );
    const n = al_len(out);
    if (((nth(0n, ex) === 0n) && (n > 1n) && (al_at(out, 0n) === 47n))) {
      const i = xafLastSlash(out, al_wrap((n - 1n)));
      if ((i > 0n)) {
        return al_sub(out, 0n, i);
      } else {
        return "/";
      }
    } else {
      return null;
    }
  }
}

/** Construct a sibling binary path under the resolved executable directory. */
/** @param {(string | null)} dir @param {string} name @returns {string} */
function xafDefaultPath(dir, name) {
  if ((dir === null)) {
    return "";
  } else if (al_equal(dir, "/")) {
    return ("/" + name);
  } else {
    return (dir + "/" + name);
  }
}

/** Populate an unset tool-path config key with its default sibling executable path. */
/** @param {XafzCfg} cfg @param {string} key @param {string} name @param {(string | null)} dir @returns {XafzCfg} */
function xafFillDefault(cfg, key, name, dir) {
  if ((al_map_get_or(cfg, key, null) === null)) {
    return mapPut(cfg, key, xafDefaultPath(dir, name));
  } else {
    return cfg;
  }
}

/** Resolve sibling default paths for compiler, eval, air-eval, opt, ir-verifier, and lean helper binaries. */
/** @param {XafzCfg} cfg @caps (!fs-ro !exec) @returns {XafzCfg} */
function xafFillDefaults(cfg) {
  const dir = xafSelfDir();
  const c1 = xafFillDefault(cfg, "compiler", "alien-compiler", dir);
  const c2 = xafFillDefault(c1, "eval", "alien-eval", dir);
  const c3 = xafFillDefault(c2, "air-eval", "alien-air-eval", dir);
  const c4 = xafFillDefault(c3, "opt", "alien-opt", dir);
  const c5 = xafFillDefault(c4, "ir-verifier", "alien-ir-verify", dir);
  return xafFillDefault(c5, "lean", "alien-lean", dir);
}

/** Build the initial configuration map with default seed, concurrency, and unset tool overrides. */
/** @returns {XafzCfg} */
function xafDefaultCfg() {
  const m = new Map();
  const m_2 = mapPut(m, "seed", 1337n);
  const m_3 = mapPut(m_2, "count", null);
  const m_4 = mapPut(m_3, "jit-batch", null);
  const m_5 = mapPut(m_4, "jobs", 6n);
  const m_6 = mapPut(m_5, "compiler", null);
  const m_7 = mapPut(m_6, "eval", null);
  const m_8 = mapPut(m_7, "air-eval", null);
  const m_9 = mapPut(m_8, "opt", null);
  const m_10 = mapPut(m_9, "ir-verifier", null);
  const m_11 = mapPut(m_10, "ir-verify-mode", sym("auto"));
  const m_12 = mapPut(m_11, "ir-verify", null);
  const m_13 = mapPut(m_12, "lean", null);
  const m_14 = mapPut(m_13, "lean-bin", null);
  const m_15 = mapPut(m_14, "lean-oracle", null);
  const m_16 = mapPut(m_15, "keep-workspace", null);
  const m_17 = mapPut(m_16, "self-test", null);
  const m_18 = mapPut(m_17, "help", null);
  return m_18;
}

/**
 * Map a numeric flag to its (max-value . error-prefix) validation spec, or nil for any other argument;
 * --jobs alone also rejects 0.
 */
// local
/** @param {string} a @returns {unknown} */
function xafMUintFlagSpec(a) {
  if (al_equal(a, "--seed")) {
    return cons(4294967295n, "invalid integer for --seed (expected 0..4294967295): ");
  } else if (al_equal(a, "--count")) {
    return cons(1000000n, "invalid integer for --count (expected 0..1000000): ");
  } else if (al_equal(a, "--jit-batch")) {
    return cons(1000000n, "invalid integer for --jit-batch (expected 0..1000000): ");
  } else if (al_equal(a, "--jobs")) {
    return cons(16n, "invalid value for --jobs (expected 1..16): ");
  } else {
    return null;
  }
}

/** True for the flags that take one tool-path value stored under the flag name without its `--`. */
// local
/** @param {string} a @returns {boolean} */
function xafMPathFlagP(a) {
  return al_bool((!(member(a, ["--compiler", "--eval", "--air-eval", "--opt", "--ir-verifier", "--lean", "--lean-bin"]) === null)));
}

/** Consume the value of a validated numeric flag described by SPEC and continue parsing. */
// local
/** @param {string} a @param {XafzStrList} rem @param {XafzCfg} cfg @param {unknown} spec @returns {XafzOkAny} */
function xafMTakeUint(a, rem, cfg, spec) {
  if ((rem === null)) {
    return cons(null, ("missing value for " + a));
  } else {
    const v = xafParseUint(head(rem));
    if (((v === null) || (al_equal(a, "--jobs") && (v < 1n)) || (v > head(spec)))) {
      return cons(null, (tail(spec) + head(rem)));
    } else {
      return xafParseArgsLoop(tail(rem), mapPut(cfg, al_sub(a, 2n, al_len(a)), v));
    }
  }
}

/** Parse and validate alien-fuzz CLI flags into the configuration map. */
/** @param {XafzStrList} args @param {XafzCfg} cfg @returns {XafzOkAny} */
function xafParseArgsLoop(args, cfg) {
  if ((args === null)) {
    return cons(true, cfg);
  } else {
    const a = head(args);
    const rem = tail(args);
    const uspec = xafMUintFlagSpec(a);
    if ((al_equal(a, "--help") || al_equal(a, "-h"))) {
      return xafParseArgsLoop(rem, mapPut(cfg, "help", true));
    } else if ((!(uspec === null))) {
      return xafMTakeUint(a, rem, cfg, uspec);
    } else if (al_truthy(xafMPathFlagP(a))) {
      if ((rem === null)) {
        return cons(null, ("missing value for " + a));
      } else {
        return xafParseArgsLoop(tail(rem), mapPut(cfg, al_sub(a, 2n, al_len(a)), head(rem)));
      }
    } else if (al_equal(a, "--ir-verify")) {
      return xafParseArgsLoop(rem, mapPut(cfg, "ir-verify-mode", sym("on")));
    } else if (al_equal(a, "--no-ir-verify")) {
      return xafParseArgsLoop(rem, mapPut(cfg, "ir-verify-mode", sym("off")));
    } else if (al_equal(a, "--lean-oracle")) {
      return xafParseArgsLoop(rem, mapPut(cfg, "lean-oracle", true));
    } else if (al_equal(a, "--keep-workspace")) {
      return xafParseArgsLoop(rem, mapPut(cfg, "keep-workspace", true));
    } else if (al_equal(a, "--self-test")) {
      return xafParseArgsLoop(rem, mapPut(cfg, "self-test", true));
    } else {
      return cons(null, ("unknown argument: " + a));
    }
  }
}

/** Strip trailing LF/CR bytes up to end using the shared right-scan helper. */
/** @param {string} s @param {bigint} end @returns {string} */
function xafRstripNlLoop(s, end) {
  const hi = xafScanRightWhile(s, end, 0n, xafIsNl);
  if ((hi <= 0n)) {
    return "";
  } else {
    return al_sub(s, 0n, hi);
  }
}

/** Strip trailing newline bytes from a string. */
/** @param {string} s @returns {string} */
function xafRstripNl(s) {
  return xafRstripNlLoop(s, al_len(s));
}

/**
 * Create a private mode-0700 temporary workspace directory for per-run fuzz artifacts.
 * Uses a single mktemp exec when /proc/self/environ is readable, falling back to /bin/sh to honor $TMPDIR without procfs.
 */
/** @caps (!fs-ro !exec !try) @returns {XafzOkStr} */
function xafMktempDir() {
  const pr = xafProcEnvRead();
  if ((!al_truthy(head(pr)))) {
    const ex = sysExec(
      [
        "/bin/sh",
        "-c",
        "PATH=/usr/bin:/bin; umask 077; base=\"${TMPDIR:-/tmp}\"; case \"$base\" in /*) ;; *) base=/tmp ;; esac; d=$(mktemp -d -- \"$base/xa_fuzz.XXXXXXXX\") && chmod 00700 -- \"$d\" && printf '%s' \"$d\""
      ],
      ""
    );
    const rc = nth(0n, ex);
    const td = xafRstripNl(nth(1n, ex));
    if (((rc === 0n) && (al_len(td) > 0n) && (al_at(td, 0n) === 47n))) {
      return cons(true, td);
    } else {
      return cons(null, "failed to create private temporary directory");
    }
  } else {
    const buf = tail(pr);
    const envTd = xafProcEnvFind(buf, 0n, al_len(buf), "TMPDIR", 6n);
    const base = (((!(envTd === null)) && (al_len(envTd) > 0n) && (al_at(envTd, 0n) === 47n)) ? envTd : "/tmp");
    const template = xafPathJoin(base, "xa_fuzz.XXXXXXXX");
    const ex = sysExec(["mktemp", "-d", "--", template], "");
    const rc = nth(0n, ex);
    const td = xafRstripNl(nth(1n, ex));
    if (((rc === 0n) && (al_len(td) > 0n) && (al_at(td, 0n) === 47n))) {
      const st = sysLstat(td);
      if (((!(st === null)) && ((nth(2n, st) & 4095n) === 448n))) {
        return cons(true, td);
      } else {
        const ch = sysExec(["chmod", "00700", "--", td], "");
        if ((nth(0n, ch) === 0n)) {
          return cons(true, td);
        } else {
          sysExec(["/bin/rm", "-rf", "--", td], "");
          return cons(null, "failed to create private temporary directory");
        }
      }
    } else {
      return cons(null, "failed to create private temporary directory");
    }
  }
}

/** Remove the temporary fuzz workspace unless keep-work is set on failure, then print the final pass/fail banner. */
// local
/** @param {(string | null)} td @param {unknown} t0 @param {unknown} okP @param {string} msg @param {boolean} keepWork @caps (!io !exec) @returns {bigint} */
function xafCleanupAndExitOpt(td, t0, okP, msg, keepWork) {
  const ms = xafMsSince(t0);
  const preserve = ((!al_truthy(okP)) ? keepWork : null);
  if (((!al_truthy(preserve)) && (!(td === null)) && (al_len(td) > 0n) && (al_at(td, 0n) === 47n))) {
    sysExec(["/bin/rm", "-rf", "--", td], "");
  }
  if (al_truthy(okP)) {
    if (stringp(okP)) {
      print(("FUZZ PASSED WITH SKIPPED CHECKS (" + okP + ") (" + al_str(ms) + " ms): " + msg));
    } else {
      print(("FUZZ PASS (" + al_str(ms) + " ms): " + msg));
    }
    return 0n;
  } else {
    print(("FUZZ FAIL (" + al_str(ms) + " ms): " + msg));
    if ((al_truthy(preserve) && (!(td === null)) && (al_len(td) > 0n))) {
      print(("  reproducer workspace preserved at: " + td));
    }
    return 1n;
  }
}

/** Default workspace cleanup/exit honoring ALIEN_FUZZ_KEEP_WORK=1 on failure (zero leak by default). */
/** @param {(string | null)} td @param {unknown} t0 @param {unknown} okP @param {string} msg @caps (!io !fs-ro !exec !try) @returns {bigint} */
function xafCleanupAndExit(td, t0, okP, msg) {
  return xafCleanupAndExitOpt(td, t0, okP, msg, al_equal(xafGetenv("ALIEN_FUZZ_KEEP_WORK"), "1"));
}

/** Finalize a completed fuzz run: fail closed when explicit --lean-oracle executed 0 checks, surface IR skips, and print summary. */
// local
/** @param {string} td @param {unknown} t0 @param {XafzCfg} cfg @param {boolean} selfTest @param {bigint} count @param {bigint} jitN @param {boolean} expLeanOracle @param {boolean} leanSkip @param {string} leanSkipWhy @param {boolean} irSkip @param {unknown} skipBanner @param {boolean} keepWork @param {readonly unknown[]} rv @caps (!io !exec) @returns {bigint} */
function xafFinishRun(td, t0, cfg, selfTest, count, jitN, expLeanOracle, leanSkip, leanSkipWhy, irSkip, skipBanner, keepWork, rv) {
  const runErr = al_at(rv, 0n);
  const leanC1 = al_at(rv, 1n);
  const irC1 = al_at(rv, 2n);
  const airC1 = al_at(rv, 3n);
  const t2N = al_at(rv, 4n);
  const jeN = al_at(rv, 5n);
  const irSk = al_at(rv, 6n);
  const seedS = al_str((cfg.get("seed") ?? null));
  if ((!(runErr === null))) {
    return xafCleanupAndExitOpt(td, t0, null, (runErr + " (seed=" + seedS + ")"), keepWork);
  } else if ((al_truthy(expLeanOracle) && (leanC1 <= 0n))) {
    return xafCleanupAndExitOpt(td, t0, null, ("[FAIL] --lean-oracle requested but 0 Lean oracle comparisons executed (seed=" + seedS + " count=" + al_str(count) + ")"), keepWork);
  } else {
    const curN = (al_truthy(selfTest) ? xafListLen(xafCuratedCases()) : 0n);
    const tot = al_wrap((al_wrap((curN + count)) + jitN));
    const irSkNote = ("alien-ir-verify skipped " + al_str(irSk) + " sub-check(s)");
    const banner = ((irSk > 0n) ? (stringp(skipBanner) ? (skipBanner + "; " + irSkNote) : irSkNote) : skipBanner);
    return xafCleanupAndExitOpt(td, t0, banner, ("cases=" + al_str(tot) + " curated=" + al_str(curN) + " random=" + al_str(count) + " seed=" + seedS + " lean_oracles=" + al_str(leanC1) + (al_truthy(leanSkip) ? ("(SKIPPED: " + leanSkipWhy + ")") : "") + " air_eval=" + al_str(airC1) + " ir_verified=" + al_str(irC1) + (al_truthy(irSkip) ? "(SKIPPED: alien-ir-verify not found)" : "") + " ir_skips=" + al_str(irSk) + " jit_batch=" + al_str(jitN) + " tier2_seccomp=" + al_str(t2N) + " jit_eval=" + al_str(jeN) + " mismatches=0 crashes=0"), keepWork);
  }
}

/** Standalone alien-fuzz entrypoint: parse flags, preflight tools (failing closed on explicit --lean-bin/--lean/--lean-oracle), run serial/parallel suites, and report results. */
/** @caps (!io !fs !exec !actors !try) @returns {bigint} */
function xaCliMain() {
  const t0 = sysTimeNs();
  const argv = tail(sysArgv());
  if (al_truthy(xafT18CliInterceptP(argv))) {
    return xafT18CliMain(argv, t0);
  } else {
    const pres = xafParseArgsLoop(argv, xafDefaultCfg());
    if ((head(pres) === null)) {
      print(("alien-fuzz: error: " + tail(pres)));
      return 2n;
    } else {
      const rawCfg = tail(pres);
      const expLeanTool = (rawCfg.get("lean") ?? null);
      const expIrVer = (rawCfg.get("ir-verifier") ?? null);
      const cfg0 = xafFillDefaults(rawCfg);
      if (al_truthy((cfg0.get("help") ?? null))) {
        return xafPrintHelp();
      } else {
        const selfTest = (cfg0.get("self-test") ?? null);
        const rawCnt = (cfg0.get("count") ?? null);
        const count = ((rawCnt === null) ? (al_truthy(selfTest) ? 15n : 25n) : rawCnt);
        const rawJb = (cfg0.get("jit-batch") ?? null);
        const jitN = ((rawJb === null) ? (al_truthy(selfTest) ? 40n : 60n) : rawJb);
        const expLeanBin = (cfg0.get("lean-bin") ?? null);
        const expLeanOracle = (cfg0.get("lean-oracle") ?? null);
        const leanTool = (cfg0.get("lean") ?? null);
        const leanToolOk = xafExecutableP(leanTool);
        const expLeanBinBad = (al_bool((!(expLeanBin === null))) && al_bool((!al_truthy(xafExecutableP(expLeanBin)))));
        const expLeanToolBad = (al_bool((!(expLeanTool === null))) && al_bool((!al_truthy(xafExecutableP(expLeanTool)))));
        const expIrVerBad = (al_bool((!(expIrVer === null))) && al_bool((!al_truthy(xafExecutableP(expIrVer)))));
        const leanBin = (
          (al_truthy(expLeanBinBad) ||
            ((!al_truthy(selfTest)) && (!al_truthy(expLeanOracle)) && (expLeanBin === null)))
            ? null
            : xafResolveLean(expLeanBin)
        );
        const irVer = (cfg0.get("ir-verifier") ?? null);
        const irMode0 = (cfg0.get("ir-verify-mode") ?? null);
        const irMode = ((al_truthy(selfTest) && al_eq(irMode0, sym("auto"))) ? sym("on") : irMode0);
        const irAvail = xafExecutableP(irVer);
        const wantIr = (al_eq(irMode, sym("on")) ? true : (al_eq(irMode, sym("off")) ? null : irAvail));
        const comp = (cfg0.get("compiler") ?? null);
        const optBin = (cfg0.get("opt") ?? null);
        const evalBin = (cfg0.get("eval") ?? null);
        const airEvalBin = (cfg0.get("air-eval") ?? null);
        const jobs = (cfg0.get("jobs") ?? null);
        if (al_truthy(expLeanBinBad)) {
          print(("alien-fuzz: --lean-bin not executable: " + expLeanBin));
          return 1n;
        } else if (al_truthy(expLeanToolBad)) {
          print(("alien-fuzz: --lean not executable: " + expLeanTool));
          return 1n;
        } else if (al_truthy(expIrVerBad)) {
          print(("alien-fuzz: --ir-verifier not executable: " + expIrVer));
          return 1n;
        } else if ((al_truthy(expLeanOracle) && (leanBin === null))) {
          print("alien-fuzz: --lean-oracle requested but lean binary not found");
          return 1n;
        } else if ((al_truthy(expLeanOracle) && (!al_truthy(leanToolOk)))) {
          print(("alien-fuzz: --lean-oracle requested but alien-lean not executable: " + leanTool));
          return 1n;
        } else if ((!al_truthy(xafExecutableP(comp)))) {
          print(("alien-fuzz: compiler not executable: " + comp));
          return 1n;
        } else if ((!al_truthy(xafExecutableP(optBin)))) {
          print(("alien-fuzz: optimizer not executable: " + optBin));
          return 1n;
        } else if ((!al_truthy(xafExecutableP(evalBin)))) {
          print(("alien-fuzz: evaluator not executable: " + evalBin));
          return 1n;
        } else if ((!al_truthy(xafExecutableP(airEvalBin)))) {
          print(("alien-fuzz: AIR evaluator not executable: " + airEvalBin));
          return 1n;
        } else if ((al_eq(irMode, sym("on")) && (!al_truthy(irAvail)))) {
          print(("alien-fuzz: --ir-verify enabled but verifier not executable: " + irVer));
          return 1n;
        } else if ((al_truthy(selfTest) && (!al_truthy(xafIrSummarySelfTest())))) {
          print("alien-fuzz: IR summary parser self-test failed");
          return 1n;
        } else if ((al_truthy(selfTest) && (!al_truthy(xafLeanOracleTemplateSelfTest())))) {
          print("alien-fuzz: Lean oracle template self-test failed");
          return 1n;
        } else {
          const leanSkip = (
            al_truthy(selfTest)
              ? (
                al_bool((!al_truthy(expLeanOracle))) &&
                (al_bool((leanBin === null)) || al_bool((!al_truthy(leanToolOk))))
              )
              : null
          );
          const leanSkipWhy = ((leanBin === null) ? "lean not found" : "alien-lean not found");
          const irSkip = (al_eq(irMode, sym("auto")) && al_bool((!al_truthy(irAvail))));
          const _lsk = (al_truthy(leanSkip) ? print(("[SKIP] Lean 4 differential oracle: " + leanSkipWhy)) : null);
          const _isk = (al_truthy(irSkip) ? print("[SKIP] Live IR CFG verifier: alien-ir-verify not found") : null);
          const skipBanner = ((al_truthy(leanSkip) && al_truthy(irSkip)) ? (leanSkipWhy + "; alien-ir-verify not found") : (al_truthy(leanSkip) ? (leanSkipWhy + "; Lean oracle NOT verified") : (al_truthy(irSkip) ? "alien-ir-verify not found; IR verification NOT run" : true)));
          const wantLean = (
            (!(leanBin === null))
              ? (al_truthy(leanToolOk) ? (al_truthy(expLeanOracle) ? expLeanOracle : selfTest) : null)
              : null
          );
          const cfg1 = mapPut(cfg0, "lean-bin", leanBin);
          const cfg2 = mapPut(cfg1, "lean-oracle", wantLean);
          const cfg = mapPut(cfg2, "ir-verify", wantIr);
          const keepWork = (
            al_bool((!((cfg0.get("keep-workspace") ?? null) === null))) ||
            al_equal(xafGetenv("ALIEN_FUZZ_KEEP_WORK"), "1")
          );
          const tdRes = xafMktempDir();
          if ((head(tdRes) === null)) {
            print(("alien-fuzz: " + tail(tdRes)));
            return 1n;
          } else {
            const td = tail(tdRes);
            const tr = xaTry(
              (() => {
                const [runErr, leanC1, irC1, airC1, t2N, jeN, irSk] = (
                (jobs <= 1n)
                  ? xafRunSerial(cfg, td, selfTest, count, jitN)
                  : xafRunParallel(cfg, td, selfTest, count, jitN, jobs)
              );
                return [runErr, leanC1, irC1, airC1, t2N, jeN, irSk];
              })
            );
            if ((!(vecp(tr) && al_eq(al_at(tr, 0n), sym("ok"))))) {
              return xafCleanupAndExitOpt(td, t0, null, ("fuzz runtime error: " + al_str(al_vec_get_or(tr, 1n, null)) + " (seed=" + al_str((cfg.get("seed") ?? null)) + ")"), keepWork);
            } else {
              return xafFinishRun(td, t0, cfg, selfTest, count, jitN, expLeanOracle, leanSkip, leanSkipWhy, irSkip, skipBanner, keepWork, al_at(tr, 1n));
            }
          }
        }
      }
    }
  }
}

