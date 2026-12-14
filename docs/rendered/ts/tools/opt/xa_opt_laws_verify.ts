// [Alien pure view (ts) | 190 fns, 0 structs | 2 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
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

/** Recursively compile each argument pattern of an operator application pattern. */
export function xaoCompilePatArgs(args: unknown, vars: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    return xaoCompilePatArgs(tail(args), vars, cons(xaoCompilePat(head(args), vars), acc));
  }
}

/** Compile an S-expression rewrite pattern into tagged pvar, plit, and papp nodes. */
export function xaoCompilePat(sexp: unknown, vars: unknown): unknown {
  if ((symbolp(sexp) && al_truthy(member(sexp, vars)))) {
    return cons(sym("pvar"), sexp);
  } else if ((!pairp(sexp))) {
    return cons(sym("plit"), sexp);
  } else if ((symbolp(head(sexp)) && al_eq(head(sexp), sym("quote")))) {
    return cons(sym("plit"), sexp);
  } else if ((symbolp(head(sexp)) && al_truthy(xaoProperListP(sexp)))) {
    return [sym("papp"), head(sexp), xaoCompilePatArgs(tail(sexp), vars, null)];
  } else {
    return cons(sym("plit"), sexp);
  }
}

/** Collect pattern variables in left-to-right pre-order to detect reordering, duplication, or drops. */
export function xaoPatVarSeqLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else {
    const p = head(stk);
    const rem = tail(stk);
    const tag = head(p);
    if (al_eq(tag, sym("pvar"))) {
      return xaoPatVarSeqLoop(rem, cons(tail(p), acc));
    } else if (al_eq(tag, sym("papp"))) {
      return xaoPatVarSeqLoop(xaoAppendFast(nth(2n, p), rem), acc);
    } else {
      return xaoPatVarSeqLoop(rem, acc);
    }
  }
}

/** Return the ordered sequence of pattern variable occurrences in a compiled pattern. */
export function xaoPatVarSeq(pat: unknown): unknown {
  return xaoPatVarSeqLoop([pat], null);
}

/** Count total nodes in a compiled pattern using an explicit stack. */
export function xaoPatSizeLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (al_eq(head(p), sym("papp"))) {
      return xaoPatSizeLoop(xaoAppendFast(nth(2n, p), rem), al_wrap((acc + 1n)));
    } else {
      return xaoPatSizeLoop(rem, al_wrap((acc + 1n)));
    }
  }
}

/** Return the AST node size of a compiled pattern for tiered rewrite scheduling. */
export function xaoPatSize(pat: unknown): unknown {
  return xaoPatSizeLoop([pat], 0n);
}

/** Deduplicate a list of symbols while preserving first-occurrence order. */
export function xaoUniqSymsLoop(xs: XaoSymList, acc: XaoSymList): XaoSymList {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaoUniqSymsLoop(tail(xs), xaoAddUniqSym(head(xs), acc));
  }
}

/** Check that every required element appears in a list of available elements. */
export function xaoAllInListP<A>(need: readonly A[], have: readonly A[]): boolean {
  if ((need === null)) {
    return true;
  } else if (al_truthy(member(head(need), have))) {
    return xaoAllInListP(tail(need), have);
  } else {
    return null;
  }
}

/** Construct a compiled 11-slot rewrite law vector with explicit purity and type/totality guards. */
export function xaoMakeLawEx(name: string, isBidi: boolean, vars: XaoSymList, lhsSexp: unknown, rhsSexp: unknown, fpure: XaoSymList, bpure: XaoSymList, fwdReqs: XaoReqList, bwdReqs: XaoReqList): readonly unknown[] {
  const plhs = xaoCompilePat(lhsSexp, vars);
  const prhs = xaoCompilePat(rhsSexp, vars);
  const lseq = xaoPatVarSeq(plhs);
  const rseq = xaoPatVarSeq(prhs);
  const luniq = xaoUniqSymsLoop(lseq, null);
  const runiq = xaoUniqSymsLoop(rseq, null);
  const allv = xaoUniqSymsLoop(xaoAppendFast(luniq, runiq), null);
  const lsz = xaoPatSize(plhs);
  const rsz = xaoPatSize(prhs);
  return [name, isBidi, allv, plhs, prhs, fpure, bpure, lsz, rsz, fwdReqs, bwdReqs];
}

/** Build (var . total) guard requirements for every variable in `vars`. */
export function xaoTotalReqsForVars(vars: XaoSymList, acc: XaoReqList): XaoReqList {
  if ((vars === null)) {
    return reverse(acc);
  } else {
    return xaoTotalReqsForVars(tail(vars), cons(cons(head(vars), sym("total")), acc));
  }
}

/** Construct a custom rewrite law vector, requiring purity and totality for any variable reordered, dropped, or duplicated. */
export function xaoMakeLaw(name: string, isBidi: boolean, vars: XaoSymList, lhsSexp: unknown, rhsSexp: unknown): readonly unknown[] {
  const plhs = xaoCompilePat(lhsSexp, vars);
  const prhs = xaoCompilePat(rhsSexp, vars);
  const lseq = xaoPatVarSeq(plhs);
  const rseq = xaoPatVarSeq(prhs);
  const luniq = xaoUniqSymsLoop(lseq, null);
  const runiq = xaoUniqSymsLoop(rseq, null);
  const allv = xaoUniqSymsLoop(xaoAppendFast(luniq, runiq), null);
  const sameSeq = al_equal(lseq, rseq);
  const fpure = (al_truthy(sameSeq) ? null : allv);
  const bpure = (al_truthy(sameSeq) ? null : allv);
  const treqs = (al_truthy(sameSeq) ? null : xaoTotalReqsForVars(allv, null));
  const lsz = xaoPatSize(plhs);
  const rsz = xaoPatSize(prhs);
  return [name, isBidi, allv, plhs, prhs, fpure, bpure, lsz, rsz, treqs, treqs];
}

/** Return the symbol name of a compiled rewrite law. */
export function xaoLawName(law: readonly unknown[]): string {
  return al_at(law, 0n);
}

/** Return true if a compiled rewrite law is bidirectional. */
export function xaoLawBidi(law: readonly unknown[]): boolean {
  return al_at(law, 1n);
}

/** Return the deduplicated pattern variable list of a compiled law. */
export function xaoLawVars(law: readonly unknown[]): XaoSymList {
  return al_at(law, 2n);
}

/** Return the compiled LHS pattern of a rewrite law. */
export function xaoLawLhs(law: readonly unknown[]): unknown {
  return al_at(law, 3n);
}

/** Return the compiled RHS pattern of a rewrite law. */
export function xaoLawRhs(law: readonly unknown[]): unknown {
  return al_at(law, 4n);
}

/** Return the list of pattern variables that must be pure for forward (LHS->RHS) application. */
export function xaoLawFwdPure(law: readonly unknown[]): XaoSymList {
  return al_at(law, 5n);
}

/** Return the list of pattern variables that must be pure for backward (RHS->LHS) application. */
export function xaoLawBwdPure(law: readonly unknown[]): XaoSymList {
  return al_at(law, 6n);
}

/** Return the compiled LHS pattern node size. */
export function xaoLawLhsSz(law: readonly unknown[]): bigint {
  return al_at(law, 7n);
}

/** Return the compiled RHS pattern node size. */
export function xaoLawRhsSz(law: readonly unknown[]): bigint {
  return al_at(law, 8n);
}

/** Return type/totality guard requirements for forward (LHS->RHS) law application. */
export function xaoLawFwdReqs(law: readonly unknown[]): XaoReqList {
  if ((al_len(law) >= 11n)) {
    return al_at(law, 9n);
  } else {
    return null;
  }
}

/** Return type/totality guard requirements for backward (RHS->LHS) law application. */
export function xaoLawBwdReqs(law: readonly unknown[]): XaoReqList {
  return al_vec_get_or(law, 10n, null);
}

/** Reject unsafe rewrite directions with bare-variable LHS or unbound RHS variables. */
export function xaoDirSafeP(pat: unknown, repl: unknown): boolean {
  if (al_eq(head(pat), sym("pvar"))) {
    return null;
  } else {
    const lv = xaoPatVarSeq(pat);
    const rv = xaoPatVarSeq(repl);
    return xaoAllInListP(rv, lv);
  }
}

/** Insert compiled laws into a linear HAMT map keyed by law name. */
export function xaoBuildLawMapLoop(laws: readonly (readonly unknown[])[], m: XaoUniqLawMap): XaoUniqLawMap {
  if ((laws === null)) {
    return m;
  } else {
    const law = head(laws);
    return xaoBuildLawMapLoop(tail(laws), mapPut(m, xaoLawName(law), law));
  }
}

/** Build a name-indexed lookup map of compiled rewrite laws for the proof verifier and cert emitter. */
export function xaoBuildLawMap(laws: readonly (readonly unknown[])[]): XaoLawMap {
  return xaoBuildLawMapLoop(laws, new Map());
}

/** Parse and structurally validate one custom (law ...) or (bidi-law ...) S-expression. */
export function xaoParseLawForm(form: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaoListLenEq(form, 5n))))) {
    return cons(null, ("invalid law form (expected 5 elements): " + formatSexp(form)));
  } else {
    const hd = nth(0n, form);
    const name = nth(1n, form);
    const vars = nth(2n, form);
    const lhs = nth(3n, form);
    const rhs = nth(4n, form);
    if ((!(al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law"))))) {
      return cons(null, ("expected law or bidi-law, got: " + formatSexp(hd)));
    } else if ((!symbolp(name))) {
      return cons(null, ("law name must be symbol: " + formatSexp(name)));
    } else if ((!(al_truthy(xaoProperListP(vars)) && al_truthy(xaoAllSymbolsP(vars))))) {
      return cons(null, ("law vars must be symbol list: " + formatSexp(vars)));
    } else {
      const isBidi = al_eq(hd, sym("bidi-law"));
      const law = xaoMakeLaw(name, isBidi, vars, lhs, rhs);
      if ((!(al_truthy(xaoDirSafeP(xaoLawLhs(law), xaoLawRhs(law)))))) {
        return cons(null, ("unsafe law LHS->RHS (bare var or unbound RHS var): " + al_str(name)));
      } else if ((al_truthy(isBidi) && (!(al_truthy(xaoDirSafeP(xaoLawRhs(law), xaoLawLhs(law))))))) {
        return cons(null, ("unsafe bidi-law RHS->LHS: " + al_str(name)));
      } else {
        return cons(true, law);
      }
    }
  }
}

/**
 * Randomised differential sanity check for USER-SUPPLIED laws.  Both sides are evaluated
 * with the runtime's integer semantics: + - * are unbounded integers, fx+ fx- fx* wrap to the signed 61-bit
 * fixnum range exactly like the native fx ops, fxand/fxor/fxxor act on 61-bit values.  Variables are sampled
 * from 0, +-1, small values, powers of two up to 2^62 (and +-1 around them), values around the fixnum limits and
 * pseudo-random 61-bit integers.  A law whose sides are evaluable and ever differ is rejected.  Laws using any
 * operator or literal we cannot evaluate here are not checked (trusted; a per-law note is printed on stderr).
 * This is a sanity filter, NOT a proof.
 * Compute 2^k as an exact integer for 61-bit fixnum wraparound and differential law sampling.
 */
export function xaoLsPow2(k: unknown): unknown {
  if ((k <= 0n)) {
    return 1n;
  } else if ((k < 60n)) {
    return al_wrap((1n << (k & 63n)));
  } else if ((k === 60n)) {
    return 1152921504606846976n;
  } else if ((k === 61n)) {
    return 2305843009213693952n;
  } else if ((k === 62n)) {
    return 4611686018427387904n;
  } else {
    return (2n * xaoLsPow2(al_wrap((k - 1n))));
  }
}

/** Wrap an unbounded integer into Alien's signed 61-bit fixnum range for differential law testing. */
export function xaoLsFixWrap(v: unknown): unknown {
  return (al_mod((v + 1152921504606846976n), 2305843009213693952n) - 1152921504606846976n);
}

/** Return true if an operator is a 61-bit wrapping/bitwise fixnum op handled by the law sanity checker. */
export function xaoLsFixOpP(op: unknown): unknown {
  return (
    al_eq(op, sym("fx+")) ||
    (
      al_eq(op, sym("fx-")) ||
      (
        al_eq(op, sym("fx*")) ||
        (al_eq(op, sym("fxand")) || (al_eq(op, sym("fxor")) || al_eq(op, sym("fxxor"))))
      )
    )
  );
}

/** Evaluate all argument patterns under a sampled integer environment, short-circuiting if unevaluable. */
export function xaoLsEvalArgs(args: unknown, env: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const r = xaoLsEval(head(args), env);
    if ((r === null)) {
      return null;
    } else {
      return xaoLsEvalArgs(tail(args), env, cons(tail(r), acc));
    }
  }
}

/** Fold variadic unbounded +, -, or * across evaluated integer arguments in the law sanity checker. */
export function xaoLsFold(op: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (al_eq(op, sym("+"))) {
    return xaoLsFold(op, tail(xs), (acc + head(xs)));
  } else if (al_eq(op, sym("-"))) {
    return xaoLsFold(op, tail(xs), (acc - head(xs)));
  } else if (al_eq(op, sym("*"))) {
    return xaoLsFold(op, tail(xs), (acc * head(xs)));
  } else {
    return acc;
  }
}

/** Apply exact integer or 61-bit wrapping fixnum semantics during differential custom-law testing. */
export function xaoLsApply(op: unknown, vs: unknown): unknown {
  if ((vs === null)) {
    return null;
  } else if (((al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*"))) && (tail(vs) === null))) {
    if (al_eq(op, sym("-"))) {
      return cons(true, (0n - head(vs)));
    } else {
      return cons(true, head(vs));
    }
  } else if ((al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*")))) {
    return cons(true, xaoLsFold(op, tail(vs), head(vs)));
  } else if (al_truthy(xaoLsFixOpP(op))) {
    if ((pairp(tail(vs)) && (tail(tail(vs)) === null))) {
      const a = xaoLsFixWrap(head(vs));
      const b = xaoLsFixWrap(head(tail(vs)));
      return cons(
        true,
        (al_eq(op, sym("fx+")) ? xaoLsFixWrap((a + b)) : (al_eq(op, sym("fx-")) ? xaoLsFixWrap((a - b)) : (al_eq(op, sym("fx*")) ? xaoLsFixWrap((a * b)) : (al_eq(op, sym("fxand")) ? (a & b) : (al_eq(op, sym("fxor")) ? (a | b) : (a ^ b))))))
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** pat: compiled pattern; returns (cons t int) or nil when not evaluable */
export function xaoLsEval(pat: unknown, env: unknown): unknown {
  const tag = head(pat);
  if (al_eq(tag, sym("pvar"))) {
    const v = (env.get(tail(pat)) ?? null);
    if ((v === null)) {
      return null;
    } else {
      return cons(true, head(v));
    }
  } else if (al_eq(tag, sym("plit"))) {
    if (al_truthy(xaoIntLitP(tail(pat)))) {
      return cons(true, tail(pat));
    } else {
      return null;
    }
  } else if (al_eq(tag, sym("papp"))) {
    const vs = xaoLsEvalArgs(nth(2n, pat), env, null);
    if (((vs === null) && (!(nth(2n, pat) === null)))) {
      return null;
    } else {
      return xaoLsApply(nth(1n, pat), vs);
    }
  } else {
    return null;
  }
}

/** first thing in pat the evaluator cannot handle (operator name / literal text), or nil */
export function xaoLsUnsupportedArgs(args: unknown): unknown {
  if ((args === null)) {
    return null;
  } else {
    const r = xaoLsUnsupported(head(args));
    if (al_truthy(r)) {
      return r;
    } else {
      return xaoLsUnsupportedArgs(tail(args));
    }
  }
}

/** Return the first operator or non-integer literal in a pattern that the differential law checker cannot evaluate. */
export function xaoLsUnsupported(pat: unknown): unknown {
  const tag = head(pat);
  if (al_eq(tag, sym("pvar"))) {
    return null;
  } else if (al_eq(tag, sym("plit"))) {
    if (al_truthy(xaoIntLitP(tail(pat)))) {
      return null;
    } else {
      return formatSexp(tail(pat));
    }
  } else if (al_eq(tag, sym("papp"))) {
    const op = nth(1n, pat);
    if ((al_eq(op, sym("+")) ||
      al_eq(op, sym("-")) ||
      al_eq(op, sym("*")) ||
      al_truthy(xaoLsFixOpP(op)))) {
      return xaoLsUnsupportedArgs(nth(2n, pat));
    } else {
      return al_str(op);
    }
  } else {
    return "?";
  }
}

/** value pool for sampling: index -> integer */
export function xaoLsSpecial(k: unknown): unknown {
  const m = al_mod(k, 12n);
  if ((m === 0n)) {
    return 0n;
  } else if ((m === 1n)) {
    return 1n;
  } else if ((m === 2n)) {
    return -1n;
  } else if ((m === 3n)) {
    return 1152921504606846975n;
  } else if ((m === 4n)) {
    return -1152921504606846976n;
  } else if ((m === 5n)) {
    return 1152921504606846974n;
  } else if ((m === 6n)) {
    return -1152921504606846975n;
  } else if ((m === 7n)) {
    return 2305843009213693952n;
  } else if ((m === 8n)) {
    return 4611686018427387904n;
  } else if ((m === 9n)) {
    return 2n;
  } else if ((m === 10n)) {
    return -2n;
  } else {
    return 1073741824n;
  }
}

/** Sample a single integer test value spanning small ints, fixnum boundaries, powers of two, and random 61-bit values. */
export function xaoLsSample(s2: unknown, s3: unknown): unknown {
  const kind = al_mod(al_div(s2, 16n), 5n);
  const sel = al_mod(al_div(s2, 4096n), 4096n);
  if ((kind === 0n)) {
    return (al_mod(sel, 41n) - 20n);
  } else if ((kind === 1n)) {
    return xaoLsSpecial(sel);
  } else if ((kind === 2n)) {
    const p = xaoLsPow2(al_mod(sel, 63n));
    const d = (al_mod(al_div(sel, 64n), 3n) - 1n);
    const v = (p + d);
    if ((al_mod(al_div(sel, 256n), 2n) === 0n)) {
      return v;
    } else {
      return (0n - v);
    }
  } else if ((kind === 3n)) {
    return xaoLsFixWrap(((s3 * 1073741824n) + s2));
  } else {
    return (al_mod(sel, 9n) - 4n);
  }
}

/** Generate a deterministic pseudo-random integer assignment for all pattern variables of a custom law. */
export function xaoLsAssign(vars: unknown, seed: unknown, env: unknown): unknown {
  if ((vars === null)) {
    return env;
  } else {
    const s2 = al_mod(((seed * 1103515245n) + 12345n), 2147483648n);
    const s3 = al_mod(((s2 * 1103515245n) + 12345n), 2147483648n);
    const v = xaoLsSample(s2, s3);
    return xaoLsAssign(tail(vars), s3, mapPut(env, head(vars), [v]));
  }
}

/** Run one differential trial comparing LHS and RHS values of a custom law (1=eq, -1=differ, 0=unevaluable). */
export function xaoLsTrial(law: unknown, i: unknown): unknown {
  const env = xaoLsAssign(xaoLawVars(law), (977n + (i * 7919n)), new Map());
  const l = xaoLsEval(xaoLawLhs(law), env);
  const r = xaoLsEval(xaoLawRhs(law), env);
  if (((l === null) || (r === null))) {
    return 0n;
  } else if ((tail(l) === tail(r))) {
    return 1n;
  } else {
    return -1n;
  }
}

/** returns nil when ok / not checkable, else an error string */
export function xaoLawSanityLoop(law: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const r = xaoLsTrial(law, i);
    if ((r === -1n)) {
      return ("custom law " + al_str(xaoLawName(law)) + " rejected: its two sides differ on an integer assignment (randomised differential check)");
    } else if ((r === 0n)) {
      return null;
    } else {
      return xaoLawSanityLoop(law, al_wrap((i + 1n)), n);
    }
  }
}

/** Run 512 randomized differential integer trials to reject blatantly unsound custom rewrite laws. */
export function xaoLawSanity(law: unknown): unknown {
  return xaoLawSanityLoop(law, 0n, 512n);
}

/** stderr note for a law the check cannot evaluate (it stays trusted) */
/** @caps (!io !fs) */
export function xaoLawUncheckedNote(law: unknown): unknown {
  const u = (() => {
    const a = xaoLsUnsupported(xaoLawLhs(law));
    if (al_truthy(a)) {
      return a;
    } else {
      return xaoLsUnsupported(xaoLawRhs(law));
    }
  })();
  if ((u === null)) {
    return null;
  } else {
    return xaoWriteStderr(("custom law " + al_str(xaoLawName(law)) + ": not checked (uses unsupported operator " + u + "); trusted\n"));
  }
}

/**
 * Parse custom law forms, rejecting built-in name collisions, reserved space-led names (the Wave-T15 literal-get
 * sentinel) and laws failing the differential sanity check.
 */
export function xaoParseLawFormsLoop(forms: readonly unknown[], bmap: XaoSymSet, acc: readonly (readonly unknown[])[]): [boolean, unknown] {
  if ((forms === null)) {
    return cons(true, reverse(acc));
  } else {
    return xaoLetOk(
      law(xaoParseLawForm(head(forms)))(),
      (() => {
        const lname = xaoLawName(law);
        if ((al_eq(lname, sym("const-fold")) ||
          bmap.has(lname) ||
          al_truthy(xaoT15SpaceNameP(al_str(lname))))) {
          return cons(null, ("custom law name collides with built-in law: " + al_str(lname)));
        } else {
          const bad = xaoLawSanity(law);
          if ((bad === null)) {
            return xaoParseLawFormsLoop(tail(forms), bmap, cons(law, acc));
          } else {
            return cons(null, bad);
          }
        }
      })()
    );
  }
}

/** Parse and sanity-check a list of custom law forms against the built-in law name table, rejecting improper/dotted lists. */
export function xaoParseLawForms(forms: readonly unknown[]): [boolean, unknown] {
  const bad = xaoImproperCode(forms);
  if ((!(bad === null))) {
    return cons(null, ("invalid law form (improper/dotted list not allowed): " + formatSexp(bad)));
  } else {
    return xaoParseLawFormsLoop(forms, xaoBuiltinLawNamesMap(), null);
  }
}

/** Read, parse, and sanity-check a custom --laws file. */
/** @caps (!fs-ro !try) */
export function xaoLoadLawsFile(path: string): [boolean, unknown] {
  if ((!al_truthy(xaoModFileP(path)))) {
    return cons(null, ("laws file not found: " + path));
  } else {
    const rd = xaTry(
      (() => {
        return readFile(path);
      })
    );
    if ((!(al_eq(al_at(rd, 0n), sym("ok"))))) {
      return cons(null, ("cannot read file: " + path));
    } else {
      const pres = xaoParseLisp(al_at(rd, 1n));
      if ((head(pres) === null)) {
        return cons(null, ("failed to parse laws file " + path + ": " + tail(pres)));
      } else {
        return xaoParseLawForms(tail(pres));
      }
    }
  }
}

/** Emit the name-only view from the same declarations without expanding the law forms. */
// macro
export function xaoLawSuiteNames(...laws: readonly unknown[]): unknown {
  if ((laws === null)) {
    return null;
  } else {
    return [sym("cons"), [sym("quote"), head(tail(head(laws)))], [sym("xao-law-suite-names"), ...tail(laws)]];
  }
}

/** Preserve the original law construction while deriving the name list from the same declarations. */
// macro
export function xaoBuiltinLawSuite(bindings: unknown, ...laws: readonly unknown[]): unknown {
  return [sym("progn"), [sym("def"), sym("xao-builtin-law-names"), null, [sym("xao-law-suite-names"), ...laws]], [sym("def"), sym("xao-builtin-laws"), null, [sym("let"), bindings, [sym("list"), ...laws]]]];
}

xaoBuiltinLawSuite((rxFix([cons(sym("x"), sym("fix"))]))(
  rxTint([cons(sym("x"), sym("total-int"))]),
  rxTfix([cons(sym("x"), sym("total-fix"))]),
  rxyFixInt([cons(sym("x"), sym("fix")), cons(sym("y"), sym("total-int"))]),
  rxyTint([cons(sym("x"), sym("total-int")), cons(sym("y"), sym("total-int"))]),
  rxyFix([cons(sym("x"), sym("fix")), cons(sym("y"), sym("total-fix"))]),
  rxyTfix([cons(sym("x"), sym("total-fix")), cons(sym("y"), sym("total-fix"))]),
  rxyzTint(
    [
      cons(sym("x"), sym("total-int")),
      cons(sym("y"), sym("total-int")),
      cons(sym("z"), sym("total-int"))
    ]
  ),
  rxyzTfix(
    [
      cons(sym("x"), sym("total-fix")),
      cons(sym("y"), sym("total-fix")),
      cons(sym("z"), sym("total-fix"))
    ]
  ),
  rcTotal([cons(sym("c"), sym("total"))]),
  rxsTotal([cons(sym("xs"), sym("total"))]),
  rabTotal([cons(sym("a"), sym("total")), cons(sym("b"), sym("total"))])
), xaoDefLaw(addZeroR, null, x(), (x + 0n), x, null, null, rxFix), xaoDefLaw(addZeroL, null, x(), (0n + x), x, null, null, rxFix), xaoDefLaw(subZeroR, null, x(), (x - 0n), x, null, null, rxFix), xaoDefLaw(subSelf, null, x(), (x - x), 0n, x(), null, rxTint), xaoDefLaw(mulOneR, null, x(), (x * 1n), x, null, null, rxFix), xaoDefLaw(mulOneL, null, x(), (1n * x), x, null, null, rxFix), xaoDefLaw(mulZeroR, null, x(), (x * 0n), 0n, x(), null, rxTint), xaoDefLaw(mulZeroL, null, x(), (0n * x), 0n, x(), null, rxTint), xaoDefLaw(addSubCancel, null, x(y), ((x - y) + y), x, y(), null, rxyFixInt), xaoDefLaw(subAddCancel, null, x(y), ((x + y) - y), x, y(), null, rxyFixInt), xaoDefLaw(fxaddZeroR, null, x(), al_wrap((x + 0n)), x, null, null, rxFix), xaoDefLaw(fxaddZeroL, null, x(), al_wrap((0n + x)), x, null, null, rxFix), xaoDefLaw(fxsubZeroR, null, x(), al_wrap((x - 0n)), x, null, null, rxFix), xaoDefLaw(fxsubSelf, null, x(), al_wrap((x - x)), 0n, x(), null, rxTfix), xaoDefLaw(fxaddSubCancel, null, x(y), al_wrap((al_wrap((x - y)) + y)), x, y(), null, rxyFix), xaoDefLaw(fxsubAddCancel, null, x(y), al_wrap((al_wrap((x + y)) - y)), x, y(), null, rxyFix), xaoDefLaw(fxmulOneR, null, x(), al_wrap((x * 1n)), x, null, null, rxFix), xaoDefLaw(fxmulOneL, null, x(), al_wrap((1n * x)), x, null, null, rxFix), xaoDefLaw(fxmulZeroR, null, x(), al_wrap((x * 0n)), 0n, x(), null, rxTfix), xaoDefLaw(fxmulZeroL, null, x(), al_wrap((0n * x)), 0n, x(), null, rxTfix), xaoDefLaw(fxmul2R, null, x(), al_wrap((x * 2n)), al_wrap((x << 1n))), xaoDefLaw(fxmul4R, null, x(), al_wrap((x * 4n)), al_wrap((x << 2n))), xaoDefLaw(fxmul8R, null, x(), al_wrap((x * 8n)), al_wrap((x << 3n))), xaoDefLaw(fxmul2L, null, x(), al_wrap((2n * x)), al_wrap((x << 1n))), xaoDefLaw(fxmul4L, null, x(), al_wrap((4n * x)), al_wrap((x << 2n))), xaoDefLaw(fxmul8L, null, x(), al_wrap((8n * x)), al_wrap((x << 3n))), xaoDefLaw(fxandZeroR, null, x(), (x & 0n), 0n, x(), null, rxTfix), xaoDefLaw(fxandZeroL, null, x(), (0n & x), 0n, x(), null, rxTfix), xaoDefLaw(fxorZeroR, null, x(), (x | 0n), x, null, null, rxFix), xaoDefLaw(fxorZeroL, null, x(), (0n | x), x, null, null, rxFix), xaoDefLaw(fxxorZeroR, null, x(), (x ^ 0n), x, null, null, rxFix), xaoDefLaw(fxxorZeroL, null, x(), (0n ^ x), x, null, null, rxFix), xaoDefLaw(fxxorSelf, null, x(), (x ^ x), 0n, x(), null, rxTfix), xaoDefLaw(fxshlZero, null, x(), al_wrap((x << 0n)), x, null, null, rxFix), xaoDefLaw(fxshrZero, null, x(), (x >> 0n), x, null, null, rxFix), xaoDefLaw(addComm, true, x(y), (x + y), (y + x), x(y), x(y), rxyTint, rxyTint), xaoDefLaw(
  addAssoc,
  true,
  x(y, z),
  ((x + y) + z),
  (x + (y + z)),
  x(y, z),
  x(y, z),
  rxyzTint,
  rxyzTint
), xaoDefLaw(mulComm, true, x(y), (x * y), (y * x), x(y), x(y), rxyTint, rxyTint), xaoDefLaw(
  mulDistrib,
  true,
  x(y, z),
  (x * (y + z)),
  ((x * y) + (x * z)),
  x(y, z),
  x(y, z),
  rxyzTint,
  rxyzTint
), xaoDefLaw(fxaddComm, true, x(y), al_wrap((x + y)), al_wrap((y + x)), x(y), x(y), rxyTfix, rxyTfix), xaoDefLaw(
  fxaddAssoc,
  true,
  x(y, z),
  al_wrap((al_wrap((x + y)) + z)),
  al_wrap((x + al_wrap((y + z)))),
  x(y, z),
  x(y, z),
  rxyzTfix,
  rxyzTfix
), xaoDefLaw(fxmulComm, true, x(y), al_wrap((x * y)), al_wrap((y * x)), x(y), x(y), rxyTfix, rxyTfix), xaoDefLaw(
  fxmulDistrib,
  true,
  x(y, z),
  al_wrap((x * al_wrap((y + z)))),
  al_wrap((al_wrap((x * y)) + al_wrap((x * z)))),
  x(y, z),
  x(y, z),
  rxyzTfix,
  rxyzTfix
), xaoDefLaw(ifTrue, null, a(b), (true ? a : b), a), xaoDefLaw(ifFalse, null, a(b), (al_truthy(null) ? a : b), b), xaoDefLaw(ifSame, null, c(a), (al_truthy(c) ? a : a), a, c(a), null, rcTotal), xaoDefLaw(andTrue, null, x(), (true ? x : null), x), xaoDefLaw(andFalse, null, x(), (al_truthy(null) ? x : null), null), xaoDefLaw(orFalse, null, x(), (al_truthy(null) ? null : x), x), xaoDefLaw(orTrue, null, x(), (true ? true : x), true), xaoDefLaw(appendNilL, null, xs(), append(null, xs), xs, null, null, rxsTotal), xaoDefLaw(carCons, null, a(b), head(cons(a, b)), a, b(), null, rabTotal), xaoDefLaw(cdrCons, null, a(b), tail(cons(a, b)), b, a(), null, rabTotal));

/**
 * Return true if an operator supports constant folding in the e-graph and proof verifier: fixnum ops only, since the
 * compiler types generic + - * results as `any` and a folded i64 literal could expose a static type error.
 */
export function xaoConstFoldOpP(op: unknown): unknown {
  switch (op) {
    case sym("fx+"):
    {
      return true;
    }
    case sym("fx-"):
    {
      return true;
    }
    case sym("fx*"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Folding to a boxed literal can change identity through constant pooling. */
export function xaoFoldFixnumResult(r: unknown): unknown {
  if (al_truthy(xaoFixnumFits(r))) {
    return cons(true, r);
  } else {
    return cons(null, null);
  }
}

/**
 * Evaluate a binary fixnum-op constant fold when both operands are integers and the result fits in a tagged fixnum
 * (generic + - * never fold: see xao-const-fold-op-p).
 */
export function xaoEvalConstFold(op: unknown, a: unknown, b: unknown): unknown {
  if ((!(al_truthy(xaoIntLitP(a)) && al_truthy(xaoIntLitP(b))))) {
    return cons(null, null);
  } else {
    switch (op) {
      case sym("fx+"):
      {
        return xaoFoldFxBin(Plus, a, b);
      }
      case sym("fx-"):
      {
        return xaoFoldFxBin(_, a, b);
      }
      case sym("fx*"):
      {
        return xaoFoldFxBin(Star, a, b);
      }
      default:
      {
        return cons(null, null);
      }
    }
  }
}

/**
 * Generic + - * fold for the root exception and proof emission only (the compiler types generic arithmetic as `any`,
 * so a folded fixnum literal is safe only where the declared return type is i64).
 */
export function xaoEvalGenericFold(op: unknown, a: unknown, b: unknown): unknown {
  if ((!(al_truthy(xaoIntLitP(a)) && al_truthy(xaoIntLitP(b))))) {
    return cons(null, null);
  } else {
    switch (op) {
      case sym("+"):
      {
        return xaoFoldFixnumResult((a + b));
      }
      case sym("-"):
      {
        return xaoFoldFixnumResult((a - b));
      }
      case sym("*"):
      {
        return xaoFoldFixnumResult((a * b));
      }
      default:
      {
        return cons(null, null);
      }
    }
  }
}

/** Match a list of compiled patterns pointwise against a list of S-expression arguments. */
export function xaoMatchSexpList(pats: unknown, exprs: unknown, env: unknown): unknown {
  if (((pats === null) && (exprs === null))) {
    return cons(true, env);
  } else if (((pats === null) || (exprs === null))) {
    return null;
  } else {
    const r1 = xaoMatchSexp(head(pats), head(exprs), env);
    if ((r1 === null)) {
      return null;
    } else {
      return xaoMatchSexpList(tail(pats), tail(exprs), tail(r1));
    }
  }
}

/** Match a compiled law pattern against a concrete S-expression for zero-trust proof step verification. */
export function xaoMatchSexp(pat: unknown, expr: unknown, env: unknown): unknown {
  const tag = head(pat);
  if (al_eq(tag, sym("pvar"))) {
    const v = tail(pat);
    if (env.has(v)) {
      if (al_equal((env.get(v) ?? null), expr)) {
        return cons(true, env);
      } else {
        return null;
      }
    } else {
      return cons(true, mapPut(env, v, expr));
    }
  } else if (al_eq(tag, sym("plit"))) {
    if (al_equal(tail(pat), expr)) {
      return cons(true, env);
    } else {
      return null;
    }
  } else if (al_eq(tag, sym("papp"))) {
    if ((pairp(expr) &&
      symbolp(head(expr)) &&
      al_eq(head(expr), nth(1n, pat)) &&
      al_truthy(xaoProperListP(tail(expr))))) {
      return xaoMatchSexpList(nth(2n, pat), tail(expr), env);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Instantiate a list of compiled argument patterns under a matched substitution environment. */
export function xaoSubstSexpList(pats: unknown, env: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return cons(true, reverse(acc));
  } else {
    return xaoLetOk((v(xaoSubstSexp(head(pats), env)))(), xaoSubstSexpList(tail(pats), env, cons(v, acc)));
  }
}

/** Instantiate a compiled RHS pattern under a matched substitution environment to check a proof step. */
export function xaoSubstSexp(pat: unknown, env: unknown): unknown {
  const tag = head(pat);
  if (al_eq(tag, sym("pvar"))) {
    const v = tail(pat);
    if (env.has(v)) {
      return cons(true, (env.get(v) ?? null));
    } else {
      return cons(null, null);
    }
  } else if (al_eq(tag, sym("plit"))) {
    return cons(true, tail(pat));
  } else if (al_eq(tag, sym("papp"))) {
    return xaoLetOk((args(xaoSubstSexpList(nth(2n, pat), env, null)))(), cons(true, cons(nth(1n, pat), args)));
  } else {
    return cons(null, null);
  }
}

/** Return true if an expression is an exact integer literal (excluding f64 floats). */
export function xaoIntLitP(expr: unknown): unknown {
  return (numberp(expr) && al_bool((!f64p(expr))));
}

/** Return true if a variable is statically known to hold a 61-bit fixnum. */
export function xaoVarIsFixP(s: string, intVars: XaoSymAnyMap): boolean {
  const k = al_map_get_or(intVars, s, null);
  return (al_eq(k, sym("fix")) || al_eq(k, true));
}

/** Return true if a variable is statically known to hold an exact integer (fixnum, BigInt, or a declared `int`). */
export function xaoVarIsIntP(s: string, intVars: XaoSymAnyMap): boolean {
  const k = al_map_get_or(intVars, s, null);
  return (
    al_eq(k, sym("int")) ||
    (al_eq(k, sym("fix")) || (al_eq(k, sym("exact-int")) || al_eq(k, true)))
  );
}

/**
 * Return true if a symbol carries a fail-closed `int`/`num` fact: a binder of declared static type `int` or `num`,
 * or the name of a callee or field accessor whose declared result type is one of them. An exact integer carries no
 * fix61 range and a `num` may be a float, so no fixnum-only rewrite may observe either.
 */
export function xaoVarIsNonfixTypedP(s: string, intVars: XaoSymAnyMap): boolean {
  const k = al_map_get_or(intVars, s, null);
  return (
    al_eq(k, sym("exact-int")) ||
    (al_eq(k, sym("num")) || (al_eq(k, sym("ret-exact-int")) || al_eq(k, sym("ret-num"))))
  );
}

/**
 * Return true if a symbol carries a `num` fact, as a binder of declared type `num` or as the name of a callee or
 * field accessor whose declared result type is `num`.
 */
export function xaoVarIsNumTypedP(s: string, intVars: XaoSymAnyMap): boolean {
  const k = al_map_get_or(intVars, s, null);
  return (al_eq(k, sym("num")) || al_eq(k, sym("ret-num")));
}

/** Return true if a variable is statically known to hold a proper list. */
export function xaoVarIsListP(s: string, intVars: XaoSymAnyMap): boolean {
  return xaoIvkListP(al_map_get_or(intVars, s, null));
}

/** Return the final element of a non-empty proper list. */
export function xaoLastElem<A>(xs: readonly A[]): A {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaoLastElem(tail(xs));
  }
}

/** Return true if an operator is one of the 61-bit fixnum arithmetic or bitwise ops. */
export function xaoFixOpP(op: unknown): unknown {
  switch (op) {
    case sym("fx+"):
    {
      return true;
    }
    case sym("fx-"):
    {
      return true;
    }
    case sym("fx*"):
    {
      return true;
    }
    case sym("fxand"):
    {
      return true;
    }
    case sym("fxor"):
    {
      return true;
    }
    case sym("fxxor"):
    {
      return true;
    }
    case sym("fxshl"):
    {
      return true;
    }
    case sym("fxshr"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Return true if a unary operator always returns an integer when it does not trap. */
export function xaoIntRet1OpP(op: unknown): unknown {
  switch (op) {
    case sym("len"):
    {
      return true;
    }
    case sym("length"):
    {
      return true;
    }
    case sym("string-length"):
    {
      return true;
    }
    case sym("vec-len"):
    {
      return true;
    }
    case sym("map-len"):
    {
      return true;
    }
    case sym("char-code"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Verify that every argument expression produces an exact integer result. */
export function xaoIntExprListP(args: unknown, shadow: unknown, intVars: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xaoIntResultP(head(args), shadow, intVars))) {
    return xaoIntExprListP(tail(args), shadow, intVars);
  } else {
    return null;
  }
}

/** Conservatively prove that an expression evaluates to an exact integer whenever it does not trap. */
export function xaoIntResultP(expr: unknown, shadow: unknown, intVars: unknown): unknown {
  if (al_truthy(xaoIntLitP(expr))) {
    return true;
  } else if (symbolp(expr)) {
    return xaoVarIsIntP(expr, intVars);
  } else if ((pairp(expr) && symbolp(head(expr)) && al_truthy(xaoProperListP(expr)))) {
    const op = head(expr);
    const alen = xaoProperListLen(tail(expr));
    if (shadow.has(op)) {
      return null;
    } else if (al_truthy(xaoFixOpP(op))) {
      return (al_bool((alen === 2n)) || (al_eq(op, sym("fx-")) && al_bool((alen === 1n))));
    } else if (al_truthy(xaoIntRet1OpP(op))) {
      return al_bool((alen === 1n));
    } else if ((al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*")))) {
      return (
        ((alen === 2n) || (al_eq(op, sym("-")) && (alen === 1n)))
          ? xaoIntExprListP(tail(expr), shadow, intVars)
          : null
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Conservatively prove that an expression evaluates to a 61-bit fixnum (safe for eq identity preservation). */
export function xaoFixResultP(expr: unknown, shadow: unknown, intVars: unknown): unknown {
  if (al_truthy(xaoIntLitP(expr))) {
    return xaoFixnumFits(expr);
  } else if (symbolp(expr)) {
    return xaoVarIsFixP(expr, intVars);
  } else if ((pairp(expr) && symbolp(head(expr)) && al_truthy(xaoProperListP(expr)))) {
    const op = head(expr);
    const alen = xaoProperListLen(tail(expr));
    return (
      (!shadow.has(op))
        ? (
          al_truthy(xaoFixOpP(op))
            ? (al_bool((alen === 2n)) || (al_eq(op, sym("fx-")) && al_bool((alen === 1n))))
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Verify that every expression in a list is both total (trap-free) and produces a 61-bit fixnum. */
export function xaoTotalFixListP(args: unknown, shadow: unknown, intVars: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xaoTotalFixP(head(args), shadow, intVars))) {
    return xaoTotalFixListP(tail(args), shadow, intVars);
  } else {
    return null;
  }
}

/** Prove that an expression evaluates without trapping to a 61-bit fixnum. */
export function xaoTotalFixP(expr: unknown, shadow: unknown, intVars: unknown): unknown {
  if (al_truthy(xaoIntLitP(expr))) {
    return xaoFixnumFits(expr);
  } else if (symbolp(expr)) {
    return xaoVarIsFixP(expr, intVars);
  } else if ((pairp(expr) && symbolp(head(expr)) && al_truthy(xaoProperListP(expr)))) {
    const op = head(expr);
    const args = tail(expr);
    if ((shadow.has(op) || (!al_truthy(xaoFixOpP(op))))) {
      return null;
    } else {
      const alen = xaoProperListLen(args);
      return (
        ((alen === 2n) || (al_eq(op, sym("fx-")) && (alen === 1n)))
          ? xaoTotalFixListP(args, shadow, intVars)
          : null
      );
    }
  } else {
    return null;
  }
}

/** Verify that every expression in a list is both total (trap-free) and produces an exact integer. */
export function xaoTotalIntListP(args: unknown, shadow: unknown, intVars: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xaoTotalIntP(head(args), shadow, intVars))) {
    return xaoTotalIntListP(tail(args), shadow, intVars);
  } else {
    return null;
  }
}

/** Prove that an expression evaluates without trapping to an exact integer. */
export function xaoTotalIntP(expr: unknown, shadow: unknown, intVars: unknown): unknown {
  if (al_truthy(xaoIntLitP(expr))) {
    return true;
  } else if (symbolp(expr)) {
    return xaoVarIsIntP(expr, intVars);
  } else if ((pairp(expr) && symbolp(head(expr)) && al_truthy(xaoProperListP(expr)))) {
    const op = head(expr);
    const args = tail(expr);
    if (shadow.has(op)) {
      return null;
    } else if ((al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*")))) {
      const alen = xaoProperListLen(args);
      return (
        ((alen === 2n) || (al_eq(op, sym("-")) && (alen === 1n)))
          ? xaoTotalIntListP(args, shadow, intVars)
          : null
      );
    } else if (al_truthy(xaoFixOpP(op))) {
      const alen = xaoProperListLen(args);
      return (
        ((alen === 2n) || (al_eq(op, sym("fx-")) && (alen === 1n)))
          ? xaoTotalFixListP(args, shadow, intVars)
          : null
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Conservatively prove that an expression produces a proper list whenever it does not trap. */
export function xaoListResultP(expr: unknown, shadow: unknown, intVars: unknown): unknown {
  if ((expr === null)) {
    return al_bool((!shadow.has(sym("__xa_nil_sym"))));
  } else if (symbolp(expr)) {
    return xaoVarIsListP(expr, intVars);
  } else if ((pairp(expr) && symbolp(head(expr)) && al_truthy(xaoProperListP(expr)))) {
    const op = head(expr);
    if (al_eq(op, sym("quote"))) {
      return (al_truthy(xaoListLenEq(expr, 2n)) ? xaoProperListP(head(tail(expr))) : null);
    } else if (shadow.has(op)) {
      return null;
    } else if (al_eq(op, sym("list"))) {
      return true;
    } else if (al_eq(op, sym("reverse"))) {
      return xaoListLenEq(tail(expr), 1n);
    } else if (al_eq(op, sym("cons"))) {
      return (
        al_truthy(xaoListLenEq(tail(expr), 2n))
          ? xaoListResultP(nth(2n, expr), shadow, intVars)
          : null
      );
    } else if (al_eq(op, sym("append"))) {
      const args = tail(expr);
      if ((args === null)) {
        return true;
      } else {
        return xaoListResultP(xaoLastElem(args), shadow, intVars);
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Return true if a unary type/boolean predicate never traps on any Alien value. */
export function xaoTotalPred1OpP(op: unknown): unknown {
  switch (op) {
    case sym("not"):
    {
      return true;
    }
    case sym("null"):
    {
      return true;
    }
    case sym("pairp"):
    {
      return true;
    }
    case sym("numberp"):
    {
      return true;
    }
    case sym("stringp"):
    {
      return true;
    }
    case sym("symbolp"):
    {
      return true;
    }
    case sym("vecp"):
    {
      return true;
    }
    case sym("mapp"):
    {
      return true;
    }
    case sym("pidp"):
    {
      return true;
    }
    case sym("f64p"):
    {
      return true;
    }
    case sym("f32-vecp"):
    {
      return true;
    }
    case sym("f64-vecp"):
    {
      return true;
    }
    case sym("i32-vecp"):
    {
      return true;
    }
    case sym("u8-vecp"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Return true if an operator is a binary exact-integer comparison (<, >, <=, >=, =). */
export function xaoTotalCmpIntOpP(op: unknown): unknown {
  switch (op) {
    case sym("<"):
    {
      return true;
    }
    case sym(">"):
    {
      return true;
    }
    case sym("<="):
    {
      return true;
    }
    case sym(">="):
    {
      return true;
    }
    case sym("="):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Return true if an operator is a binary fixnum comparison (fx<, fx>, fx<=, fx>=, fx=). */
export function xaoTotalCmpFixOpP(op: unknown): unknown {
  switch (op) {
    case sym("fx<"):
    {
      return true;
    }
    case sym("fx>"):
    {
      return true;
    }
    case sym("fx<="):
    {
      return true;
    }
    case sym("fx>="):
    {
      return true;
    }
    case sym("fx="):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Verify that every expression in a list is guaranteed not to trap under type/effect context `tctx`. */
export function xaoTotalExprListCtxP(args: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy(xaoTotalExprCtxP(head(args), shadow, intVars, tctx))) {
    return xaoTotalExprListCtxP(tail(args), shadow, intVars, tctx);
  } else {
    return null;
  }
}

/** Conservatively prove that an expression terminates without trapping and references only in-scope variables under `tctx`. */
export function xaoTotalExprCtxP(expr: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  if ((!pairp(expr))) {
    if ((symbolp(expr) && (!(al_eq(expr, true))) && (!(expr === null)))) {
      const ivk = al_map_get_or(intVars, expr, null);
      return (
        al_eq(al_map_get_or(shadow, expr, null), true) ||
        (al_bool((!(ivk === null))) && al_bool((!al_truthy(xaoIvkNonIntP(ivk)))))
      );
    } else {
      return true;
    }
  } else if ((!(symbolp(head(expr)) && al_truthy(xaoProperListP(expr))))) {
    return null;
  } else {
    const op = head(expr);
    const args = tail(expr);
    if (al_eq(op, sym("quote"))) {
      return xaoListLenEq(args, 1n);
    } else if (al_eq(op, sym("if"))) {
      const alen = xaoProperListLen(args);
      return (((alen === 2n) || (alen === 3n)) ? xaoTotalExprListCtxP(args, shadow, intVars, tctx) : null);
    } else if ((al_eq(op, sym("and")) || al_eq(op, sym("or")) || al_eq(op, sym("progn")))) {
      return xaoTotalExprListCtxP(args, shadow, intVars, tctx);
    } else if (shadow.has(op)) {
      return null;
    } else {
      const alen = xaoProperListLen(args);
      if (al_truthy(xaoTotalPred1OpP(op))) {
        return ((alen === 1n) ? xaoTotalExprListCtxP(args, shadow, intVars, tctx) : null);
      } else if ((al_eq(op, sym("eq")) || al_eq(op, sym("cons")) || al_eq(op, sym("append")))) {
        return ((alen === 2n) ? xaoTotalExprListCtxP(args, shadow, intVars, tctx) : null);
      } else if (al_eq(op, sym("reverse"))) {
        return ((alen === 1n) ? xaoTotalExprListCtxP(args, shadow, intVars, tctx) : null);
      } else if ((al_eq(op, sym("list")) || al_eq(op, sym("vec")))) {
        return xaoTotalExprListCtxP(args, shadow, intVars, tctx);
      } else if ((al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*")))) {
        return (
          ((alen === 2n) || (al_eq(op, sym("-")) && (alen === 1n)))
            ? xaoTotalIntListP(args, shadow, intVars)
            : null
        );
      } else if (al_truthy(xaoTotalCmpIntOpP(op))) {
        return ((alen === 2n) ? xaoTotalIntListP(args, shadow, intVars) : null);
      } else if (al_truthy(xaoFixOpP(op))) {
        return (
          ((alen === 2n) || (al_eq(op, sym("fx-")) && (alen === 1n)))
            ? xaoTotalFixListP(args, shadow, intVars)
            : null
        );
      } else if (al_truthy(xaoTotalCmpFixOpP(op))) {
        return ((alen === 2n) ? xaoTotalFixListP(args, shadow, intVars) : null);
      } else {
        return null;
      }
    }
  }
}

/** Conservatively prove that an expression terminates without trapping and references only in-scope variables (default empty type context). */
export function xaoTotalExprP(expr: unknown, shadow: unknown, intVars: unknown): unknown {
  return xaoTotalExprCtxP(expr, shadow, intVars, null);
}

/** Dispatch a law's type/totality guard kind under type/effect context `tctx`. */
export function xaoExprSatisfiesReqCtxP(e: unknown, kind: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  if (al_eq(kind, sym("int"))) {
    return xaoIntResultP(e, shadow, intVars);
  } else if (al_eq(kind, sym("fix"))) {
    return xaoFixResultP(e, shadow, intVars);
  } else if (al_eq(kind, sym("total-int"))) {
    return xaoTotalIntP(e, shadow, intVars);
  } else if (al_eq(kind, sym("total-fix"))) {
    return xaoTotalFixP(e, shadow, intVars);
  } else if (al_eq(kind, sym("list"))) {
    return xaoListResultP(e, shadow, intVars);
  } else if (al_eq(kind, sym("total"))) {
    return xaoTotalExprCtxP(e, shadow, intVars, tctx);
  } else {
    return null;
  }
}

/** Dispatch a law's type/totality guard kind (int, fix, total-int, total-fix, list, total) on an expression. */
export function xaoExprSatisfiesReqP(e: unknown, kind: unknown, shadow: unknown, intVars: unknown): unknown {
  return xaoExprSatisfiesReqCtxP(e, kind, shadow, intVars, null);
}

/** Return true if any pattern in a list references a lexically shadowed operator or literal symbol. */
export function xaoPatUsesShadowListP(pats: unknown, shadow: unknown): unknown {
  if ((pats === null)) {
    return null;
  } else if (al_truthy(xaoPatUsesShadowP(head(pats), shadow))) {
    return true;
  } else {
    return xaoPatUsesShadowListP(tail(pats), shadow);
  }
}

/** Check whether a compiled law pattern mentions any shadowed operator, t, or nil binding. */
export function xaoPatUsesShadowP(pat: unknown, shadow: unknown): unknown {
  if (((shadow === null) || (al_len(shadow) === 0n))) {
    return null;
  } else {
    const tag = head(pat);
    if (al_eq(tag, sym("papp"))) {
      return (shadow.has(nth(1n, pat)) ? true : xaoPatUsesShadowListP(nth(2n, pat), shadow));
    } else if (al_eq(tag, sym("plit"))) {
      const v = tail(pat);
      if ((v === null)) {
        return al_bool(shadow.has(sym("__xa_nil_sym")));
      } else if (symbolp(v)) {
        return al_bool(shadow.has(v));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Verify that every matched variable requiring purity bound a pure expression under type/effect context `tctx`. */
export function xaoCheckEnvPureCtx(pvars: unknown, env: unknown, impureFns: unknown, shadow: unknown, tctx: unknown): unknown {
  if ((pvars === null)) {
    return true;
  } else {
    const v = head(pvars);
    if ((!env.has(v))) {
      return null;
    } else if (al_truthy(xaoPureExprShCtxP((env.get(v) ?? null), shadow, impureFns, tctx))) {
      return xaoCheckEnvPureCtx(tail(pvars), env, impureFns, shadow, tctx);
    } else {
      return null;
    }
  }
}

/** Verify that every matched variable requiring purity bound a pure expression. */
export function xaoCheckEnvPure(pvars: unknown, env: unknown, impureFns: unknown, shadow: unknown): unknown {
  return xaoCheckEnvPureCtx(pvars, env, impureFns, shadow, null);
}

/** Verify that every matched variable satisfies its law's type and totality guard requirements under `tctx`. */
export function xaoCheckEnvReqsCtx(reqs: unknown, env: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  if ((reqs === null)) {
    return true;
  } else {
    const rq = head(reqs);
    const v = head(rq);
    const kind = tail(rq);
    if ((!env.has(v))) {
      return null;
    } else if (al_truthy(xaoExprSatisfiesReqCtxP((env.get(v) ?? null), kind, shadow, intVars, tctx))) {
      return xaoCheckEnvReqsCtx(tail(reqs), env, shadow, intVars, tctx);
    } else {
      return null;
    }
  }
}

/** Verify that every matched variable satisfies its law's type and totality guard requirements. */
export function xaoCheckEnvReqs(reqs: unknown, env: unknown, shadow: unknown, intVars: unknown): unknown {
  return xaoCheckEnvReqsCtx(reqs, env, shadow, intVars, null);
}

/**
 * Built-in laws whose result is statically narrower than the redex: the compiler types and/or forms, car/cdr of a
 * cons, (append nil x) and generic + - * results as `any`, while the result is a typed variable or literal, so the
 * rewrite could expose a static type error in typed or dead code.
 */
export function xaoTypeNarrowingLawP(rname: unknown): boolean {
  return (
    al_eq(rname, sym("and-true")) ||
    (
      al_eq(rname, sym("and-false")) ||
      (
        al_eq(rname, sym("or-false")) ||
        (
          al_eq(rname, sym("or-true")) ||
          (
            al_eq(rname, sym("append-nil-l")) ||
            (
              al_eq(rname, sym("car-cons")) ||
              (
                al_eq(rname, sym("cdr-cons")) ||
                (
                  al_eq(rname, sym("add-zero-r")) ||
                  (
                    al_eq(rname, sym("add-zero-l")) ||
                    (
                      al_eq(rname, sym("sub-zero-r")) ||
                      (
                        al_eq(rname, sym("sub-self")) ||
                        (
                          al_eq(rname, sym("mul-one-r")) ||
                          (
                            al_eq(rname, sym("mul-one-l")) ||
                            (
                              al_eq(rname, sym("mul-zero-r")) ||
                              (
                                al_eq(rname, sym("mul-zero-l")) ||
                                (al_eq(rname, sym("add-sub-cancel")) || al_eq(rname, sym("sub-add-cancel")))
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

/**
 * Static class the compiler certainly gives an if branch: fixnum literals, fixnum-kind variables (i64/int/fixnum
 * parameters, fixnum lets) and fixnum/length ops are i64, other literals have their own class; nil means unknown.
 */
export function xaoBranchClass(e: unknown, shadow: unknown, intVars: XaoSymAnyMap): unknown {
  if (al_truthy(xaoIntLitP(e))) {
    if (al_truthy(xaoFixnumFits(e))) {
      return sym("i64");
    } else {
      return sym("bigint");
    }
  } else if (symbolp(e)) {
    if (al_eq(al_map_get_or(intVars, e, null), sym("fix"))) {
      return sym("i64");
    } else {
      return null;
    }
  } else if (numberp(e)) {
    return sym("f64");
  } else if (stringp(e)) {
    return sym("str");
  } else if (al_truthy(xaoFlFormP(e))) {
    return sym("f64");
  } else if ((!(pairp(e) && symbolp(head(e)) && al_truthy(xaoProperListP(e))))) {
    return null;
  } else if (al_eq(head(e), sym("quote"))) {
    if ((al_truthy(xaoListLenEq(e, 2n)) && symbolp(head(tail(e))) && (!(head(tail(e)) === null)))) {
      return sym("sym");
    } else {
      return null;
    }
  } else if (shadow.has(head(e))) {
    return null;
  } else if (al_truthy(xaoFixOpP(head(e)))) {
    if ((al_truthy(xaoListLenEq(e, 3n)) ||
      (al_eq(head(e), sym("fx-")) && al_truthy(xaoListLenEq(e, 2n))))) {
      return sym("i64");
    } else {
      return null;
    }
  } else if (al_truthy(xaoIntRet1OpP(head(e)))) {
    if (al_truthy(xaoListLenEq(e, 2n))) {
      return sym("i64");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * An if-true/if-false rewrite keeps the static type only when both branches are equal or share a certain class
 * (the compiler types (if t a b) as the join of both branches, `any` when they differ).
 */
export function xaoIfBranchesSameClassP(a: unknown, b: unknown, shadow: unknown, intVars: XaoSymAnyMap): boolean {
  return (
    al_equal(a, b)
      ? true
      : (() => {
        const ca = xaoBranchClass(a, shadow, intVars);
        return (al_bool((!(ca === null))) && al_eq(ca, xaoBranchClass(b, shadow, intVars)));
      })()
  );
}

/**
 * Literal, quoted symbol or fixnum variable: statically valid and bound, so dropping it never hides an unbound name
 * or a bad call that made the original fail to compile.
 */
export function xaoTrivialTermP(e: unknown, shadow: unknown, intVars: XaoSymAnyMap): boolean {
  return (
    (!(xaoBranchClass(e, shadow, intVars) === null))
      ? ((!pairp(e)) ? true : al_or(xaoFlFormP(e), () => al_eq(head(e), sym("quote"))))
      : null
  );
}

/**
 * if-true/if-false: the kept and dropped branches must share a certain class (the compiler joins them) and the dropped
 * branch must be trivial, or both branches equal.
 */
export function xaoIfDropOkP(kept: unknown, dropped: unknown, shadow: unknown, intVars: XaoSymAnyMap): boolean {
  return (
    al_equal(kept, dropped)
      ? true
      : (
        al_truthy(xaoTrivialTermP(dropped, shadow, intVars))
          ? xaoIfBranchesSameClassP(kept, dropped, shadow, intVars)
          : null
      )
  );
}

/**
 * Root exception: at the root of a def body declaring a plain return type of class k, a narrowing rewrite whose result
 * certainly has class k passes the return check, and callers only see the declaration; car/cdr-cons drop trivially.
 */
export function xaoRootNarrowOkP(rname: unknown, env: unknown, res: unknown, shadow: unknown, intVars: XaoSymAnyMap, k: unknown): boolean {
  return (
    (!(k === null))
      ? (
        al_eq(xaoBranchClass(res, shadow, intVars), k)
          ? (al_eq(rname, sym("car-cons")) ? (env.has(sym("b")) ? xaoTrivialTermP((env.get(sym("b")) ?? null), shadow, intVars) : null) : (al_eq(rname, sym("cdr-cons")) ? (env.has(sym("a")) ? xaoTrivialTermP((env.get(sym("a")) ?? null), shadow, intVars) : null) : true))
          : null
      )
      : null
  );
}

/** Return true if a built-in rewrite law is an i64/integer-specific algebraic rule. */
export function xaoI64LawP(rname: unknown): boolean {
  return (
    al_eq(rname, sym("fxmul-2-r")) ||
    (
      al_eq(rname, sym("fxmul-4-r")) ||
      (
        al_eq(rname, sym("fxmul-8-r")) ||
        (
          al_eq(rname, sym("fxmul-2-l")) ||
          (
            al_eq(rname, sym("fxmul-4-l")) ||
            (
              al_eq(rname, sym("fxmul-8-l")) ||
              (
                al_eq(rname, sym("fxadd-zero-r")) ||
                (
                  al_eq(rname, sym("fxadd-zero-l")) ||
                  (
                    al_eq(rname, sym("fxsub-zero-r")) ||
                    (
                      al_eq(rname, sym("fxsub-self")) ||
                      (
                        al_eq(rname, sym("fxadd-sub-cancel")) ||
                        (
                          al_eq(rname, sym("fxsub-add-cancel")) ||
                          (
                            al_eq(rname, sym("fxmul-one-r")) ||
                            (
                              al_eq(rname, sym("fxmul-one-l")) ||
                              (
                                al_eq(rname, sym("fxmul-zero-r")) ||
                                (
                                  al_eq(rname, sym("fxmul-zero-l")) ||
                                  (
                                    al_eq(rname, sym("fxand-zero-r")) ||
                                    (
                                      al_eq(rname, sym("fxand-zero-l")) ||
                                      (
                                        al_eq(rname, sym("fxor-zero-r")) ||
                                        (
                                          al_eq(rname, sym("fxor-zero-l")) ||
                                          (
                                            al_eq(rname, sym("fxxor-zero-r")) ||
                                            (
                                              al_eq(rname, sym("fxxor-zero-l")) ||
                                              (
                                                al_eq(rname, sym("fxxor-self")) ||
                                                (
                                                  al_eq(rname, sym("fxshl-zero")) ||
                                                  (
                                                    al_eq(rname, sym("fxshr-zero")) ||
                                                    (
                                                      al_eq(rname, sym("fxadd-comm")) ||
                                                      (
                                                        al_eq(rname, sym("fxadd-assoc")) ||
                                                        (
                                                          al_eq(rname, sym("fxmul-comm")) ||
                                                          (
                                                            al_eq(rname, sym("fxmul-distrib")) ||
                                                            (
                                                              al_eq(rname, sym("add-zero-r")) ||
                                                              (
                                                                al_eq(rname, sym("add-zero-l")) ||
                                                                (
                                                                  al_eq(rname, sym("sub-zero-r")) ||
                                                                  (
                                                                    al_eq(rname, sym("sub-self")) ||
                                                                    (
                                                                      al_eq(rname, sym("mul-one-r")) ||
                                                                      (
                                                                        al_eq(rname, sym("mul-one-l")) ||
                                                                        (
                                                                          al_eq(rname, sym("mul-zero-r")) ||
                                                                          (
                                                                            al_eq(rname, sym("mul-zero-l")) ||
                                                                            (
                                                                              al_eq(rname, sym("add-sub-cancel")) ||
                                                                              (
                                                                                al_eq(rname, sym("sub-add-cancel")) ||
                                                                                (
                                                                                  al_eq(rname, sym("add-comm")) ||
                                                                                  (
                                                                                    al_eq(rname, sym("add-assoc")) ||
                                                                                    (al_eq(rname, sym("mul-comm")) || al_eq(rname, sym("mul-distrib")))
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

/**
 * Built-in laws that stay sound on a value whose declared static type is exact `int`: the exact ring rewrites over
 * Z and the structural, type-agnostic ones. Every other rewrite, the fixnum-only `fx` family and all custom laws
 * included, fails closed on an `int` or `num` operand instead of assuming 61-bit wrap-or-trap semantics.
 */
export function xaoExactIntSafeLawP(rname: unknown): boolean {
  return (
    al_eq(rname, sym("add-comm")) ||
    (
      al_eq(rname, sym("add-assoc")) ||
      (
        al_eq(rname, sym("mul-comm")) ||
        (
          al_eq(rname, sym("mul-distrib")) ||
          (
            al_eq(rname, sym("add-zero-r")) ||
            (
              al_eq(rname, sym("add-zero-l")) ||
              (
                al_eq(rname, sym("sub-zero-r")) ||
                (
                  al_eq(rname, sym("sub-self")) ||
                  (
                    al_eq(rname, sym("mul-one-r")) ||
                    (
                      al_eq(rname, sym("mul-one-l")) ||
                      (
                        al_eq(rname, sym("mul-zero-r")) ||
                        (
                          al_eq(rname, sym("mul-zero-l")) ||
                          (
                            al_eq(rname, sym("add-sub-cancel")) ||
                            (
                              al_eq(rname, sym("sub-add-cancel")) ||
                              (
                                al_eq(rname, sym("if-true")) ||
                                (
                                  al_eq(rname, sym("if-false")) ||
                                  (
                                    al_eq(rname, sym("if-same")) ||
                                    (
                                      al_eq(rname, sym("and-true")) ||
                                      (
                                        al_eq(rname, sym("and-false")) ||
                                        (
                                          al_eq(rname, sym("or-false")) ||
                                          (
                                            al_eq(rname, sym("or-true")) ||
                                            (
                                              al_eq(rname, sym("append-nil-l")) ||
                                              (al_eq(rname, sym("car-cons")) || al_eq(rname, sym("cdr-cons")))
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

/** Unwrap nested `#(ty-in inner-ty inner-al)` scope wrappers so a substituted type argument resolves in its defining alias map. */
// local
function xaoUnwrapTyEnv(ty: unknown, al: unknown): unknown {
  if ((vecp(ty) && (al_len(ty) === 3n) && al_eq(al_at(ty, 0n), sym("ty-in")))) {
    return xaoUnwrapTyEnv(al_at(ty, 1n), al_at(ty, 2n));
  } else {
    return [ty, al];
  }
}

/**
 * Bind every type parameter of a generic ADT/struct declaration to an opaque `#(ty-unknown)` sentinel so
 * declaration type parameters shadow same-named aliases and never trust unchecked generic type arguments.
 */
// local
function xaoBindTyUnknown(tparams: unknown, acc: unknown): unknown {
  if ((tparams === null)) {
    return acc;
  } else {
    return xaoBindTyUnknown(tail(tparams), mapPut(acc, head(tparams), [sym("ty-unknown")]));
  }
}

/** Bind generic type parameter names to `(vec 'ty-in arg-ty arg-al)` entries for positional instantiation. */
// local
function xaoBindTySubst(tparams: unknown, args: unknown, argAl: unknown, acc: unknown): unknown {
  if (((tparams === null) || (args === null))) {
    return acc;
  } else {
    return xaoBindTySubst(tail(tparams), tail(args), argAl, mapPut(acc, head(tparams), [sym("ty-in"), head(args), argAl]));
  }
}

/** Map `xao-subst-ty-vars` over a list of type argument expressions. */
// local
function xaoSubstTyList(xs: unknown, subst: unknown, depth: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaoSubstTyList(tail(xs), subst, depth, cons(xaoSubstTyVars(head(xs), subst, depth), acc));
  }
}

/** Substitute generic type parameters in a field or alias body type expression, preserving each argument's defining alias scope. */
// local
function xaoSubstTyVars(ty: unknown, subst: unknown, depth: bigint): unknown {
  if (((subst === null) || (depth >= 24n))) {
    return ty;
  } else if ((vecp(ty) &&
    (al_len(ty) >= 1n) &&
    (al_eq(al_at(ty, 0n), sym("ty-in")) || al_eq(al_at(ty, 0n), sym("ty-unknown"))))) {
    return ty;
  } else {
    const base = xaoDeclTypeBase(ty, 0n);
    if (al_truthy(xaoNonNilSymP(base))) {
      const s = stringDowncase(al_str(base));
      if (subst.has(s)) {
        return (subst.get(s) ?? null);
      } else {
        return base;
      }
    } else if ((pairp(base) && al_truthy(xaoProperListP(base)))) {
      if (al_eq(head(base), sym("quote"))) {
        return base;
      } else {
        return cons(head(base), xaoSubstTyList(tail(base), subst, al_wrap((depth + 1n)), null));
      }
    } else {
      return base;
    }
  }
}

/**
 * Resolve a type expression through `#(ty-in ...)` wrappers, Wave-T12 refinements, and `(type ...)` aliases (plain and generic)
 * until reaching a non-alias head, returning `(values resolved-ty resolved-al)` or `(values nil al)` on cycle/overflow.
 */
// local
function xaoResolveTypeHead(ty: unknown, al: unknown, visiting: unknown, depth: bigint): unknown {
  const [ty1, al1] = xaoUnwrapTyEnv(ty, al);
  const base = xaoDeclTypeBase(ty1, 0n);
  if ((depth >= 24n)) {
    return [null, al1];
  } else if (al_truthy(xaoNonNilSymP(base))) {
    const s = stringDowncase(al_str(base));
    if (((!(al1 === null)) && (!visiting.has(s)) && al1.has(s))) {
      const entry = (al1.get(s) ?? null);
      if ((vecp(entry) && al_eq(al_at(entry, 0n), sym("alias")) && (al_at(entry, 1n) === null))) {
        const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : al1);
        return xaoResolveTypeHead(al_at(entry, 2n), eal, mapPut(visiting, s, true), al_wrap((depth + 1n)));
      } else {
        return [base, al1];
      }
    } else {
      return [base, al1];
    }
  } else if ((pairp(base) && al_truthy(xaoProperListP(base)) && al_truthy(xaoNonNilSymP(head(base))))) {
    const hs = stringDowncase(al_str(head(base)));
    const args = tail(base);
    if (((!(al1 === null)) && (!visiting.has(hs)) && al1.has(hs))) {
      const entry = (al1.get(hs) ?? null);
      if ((vecp(entry) &&
        al_eq(al_at(entry, 0n), sym("alias")) &&
        (!(al_at(entry, 1n) === null)) &&
        (xaoProperListLen(args) === xaoProperListLen(al_at(entry, 1n))))) {
        const subst = xaoBindTySubst(al_at(entry, 1n), args, al1, new Map());
        const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : al1);
        const inst = xaoSubstTyVars(al_at(entry, 2n), subst, 0n);
        return xaoResolveTypeHead(inst, eal, mapPut(visiting, hs, true), al_wrap((depth + 1n)));
      } else {
        return [base, al1];
      }
    } else {
      return [base, al1];
    }
  } else {
    return [base, al1];
  }
}

/** Return true if `ty` resolves through refinements and `(type ...)` aliases to the fixnum type `i64`/`fixnum`. */
// local
function xaoTypeIsI64P(ty: unknown, al: unknown): boolean {
  const [rty, _ral] = xaoResolveTypeHead(ty, al, new Map(), 0n);
  return xaoI64TypeP(rty);
}

/**
 * True when 1..6 field types all resolve to `i64`: the compiler stores such a monomorphic struct's fields as raw 64-bit
 * integers, so a field read may exceed the fix61 range and must be treated as an exact `int`.
 */
export function xaoRawI64FtysP(ftys: readonly unknown[], al: unknown): boolean {
  const n = xaoProperListLen(ftys);
  return ((n >= 1n) ? ((n <= 6n) ? xaoAllI64TysP(ftys, al) : null) : null);
}

/** True when every type in the list resolves to `i64`. */
// local
function xaoAllI64TysP(ftys: readonly unknown[], al: unknown): boolean {
  if ((ftys === null)) {
    return true;
  } else if (al_truthy(xaoTypeIsI64P(head(ftys), al))) {
    return xaoAllI64TysP(tail(ftys), al);
  } else {
    return null;
  }
}

/** One `int` type per field, the binder typing of a raw all-`i64` struct. */
// local
function xaoIntFtys(ftys: readonly unknown[], acc: unknown): readonly unknown[] {
  if ((ftys === null)) {
    return acc;
  } else {
    return xaoIntFtys(tail(ftys), cons(sym("int"), acc));
  }
}

/** Recognize built-in non-exact-int, non-num primitive and container type names that cannot hold a BigInt directly. */
// local
function xaoKnownNonNumPrimP(s: string): boolean {
  return (
    al_equal(s, "str")
      ? true
      : (
        al_equal(s, "string")
          ? true
          : (
            al_equal(s, "bool")
              ? true
              : (
                al_equal(s, "boolean")
                  ? true
                  : (
                    al_equal(s, "sym")
                      ? true
                      : (
                        al_equal(s, "symbol")
                          ? true
                          : (
                            al_equal(s, "f64")
                              ? true
                              : (
                                al_equal(s, "float")
                                  ? true
                                  : (
                                    al_equal(s, "pid")
                                      ? true
                                      : (
                                        al_equal(s, "slice")
                                          ? true
                                          : (
                                            al_equal(s, "nil")
                                              ? true
                                              : (
                                                al_equal(s, "fn")
                                                  ? true
                                                  : (
                                                    al_equal(s, "function")
                                                      ? true
                                                      : (
                                                        al_equal(s, "vec")
                                                          ? true
                                                          : (
                                                            al_equal(s, "!vec")
                                                              ? true
                                                              : (
                                                                al_equal(s, "list")
                                                                  ? true
                                                                  : (
                                                                    al_equal(s, "pvec")
                                                                      ? true
                                                                      : (
                                                                        al_equal(s, "map")
                                                                          ? true
                                                                          : (
                                                                            al_equal(s, "!map")
                                                                              ? true
                                                                              : (
                                                                                al_equal(s, "pair")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(s, "tuple")
                                                                                      ? true
                                                                                      : (al_equal(s, "future") ? true : al_or(xaoTypedVecCtorP(s), () => xaoUniqTypedVecCtorP(s)))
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

/** Scan members of an `(or ...)` union type for `int`/`num`/unknown taint, returning `'num`, `'exact-int`, or nil. */
// local
function xaoUnionTaintLoop(ms: unknown, al: unknown, visiting: unknown, depth: bigint, hasExact: boolean, hasOther: boolean): unknown {
  if ((ms === null)) {
    if ((!al_truthy(hasExact))) {
      return null;
    } else if (al_truthy(hasOther)) {
      return sym("num");
    } else {
      return sym("exact-int");
    }
  } else {
    const m = head(ms);
    const tk = xaoTypeTaintKind(m, al, visiting, depth);
    if (al_eq(tk, sym("num"))) {
      return sym("num");
    } else if (al_eq(tk, sym("exact-int"))) {
      return xaoUnionTaintLoop(tail(ms), al, visiting, depth, true, hasOther);
    } else {
      return xaoUnionTaintLoop(tail(ms), al, visiting, depth, hasExact, (al_truthy(hasOther) ? hasOther : al_bool((!(al_truthy(xaoTypeIsI64P(m, al)))))));
    }
  }
}

/**
 * Classify a type expression for fail-closed match-binder taint: `'exact-int` for `int`/`integer`, `'num` for `num`/`number`,
 * `any`, uninstantiated type params, or unknown/cyclic types, and nil only for proven fixnum or non-numeric types.
 */
// local
function xaoTypeTaintKind(ty: unknown, al: unknown, visiting: unknown, depth: bigint): unknown {
  const [ty1, al1] = xaoUnwrapTyEnv(ty, al);
  const base = xaoDeclTypeBase(ty1, 0n);
  if ((base === null)) {
    return null;
  } else if ((depth >= 24n)) {
    return sym("num");
  } else if (al_truthy(xaoNonNilSymP(base))) {
    const s = stringDowncase(al_str(base));
    if (al_truthy(xaoExactIntTypeP(base))) {
      return sym("exact-int");
    } else if (al_truthy(xaoNumTypeP(base))) {
      return sym("num");
    } else if (al_truthy(xaoI64TypeP(base))) {
      return null;
    } else if ((al_equal(s, "any") || al_equal(s, "val"))) {
      return sym("num");
    } else if (al_truthy(xaoKnownNonNumPrimP(s))) {
      return null;
    } else if (((!(al1 === null)) && al1.has(s))) {
      if (visiting.has(s)) {
        return sym("num");
      } else {
        const entry = (al1.get(s) ?? null);
        if ((vecp(entry) && al_eq(al_at(entry, 0n), sym("alias")) && (al_at(entry, 1n) === null))) {
          const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : al1);
          return xaoTypeTaintKind(al_at(entry, 2n), eal, mapPut(visiting, s, true), al_wrap((depth + 1n)));
        } else if ((vecp(entry) && al_eq(al_at(entry, 0n), sym("nominal")))) {
          return null;
        } else {
          return sym("num");
        }
      }
    } else {
      return sym("num");
    }
  } else if ((pairp(base) && al_truthy(xaoProperListP(base)) && al_truthy(xaoNonNilSymP(head(base))))) {
    const hs = stringDowncase(al_str(head(base)));
    const args = tail(base);
    if (al_equal(hs, "quote")) {
      return null;
    } else if (al_equal(hs, "?")) {
      if ((al_truthy(xaoListLenEq(args, 1n)) &&
        (xaoTypeTaintKind(head(args), al1, visiting, al_wrap((depth + 1n))) === null))) {
        return null;
      } else {
        return sym("num");
      }
    } else if (al_equal(hs, "or")) {
      if ((args === null)) {
        return sym("num");
      } else {
        return xaoUnionTaintLoop(args, al1, visiting, al_wrap((depth + 1n)), null, null);
      }
    } else if (al_truthy(xaoKnownNonNumPrimP(hs))) {
      return null;
    } else if (((!(al1 === null)) && al1.has(hs))) {
      if (visiting.has(hs)) {
        return sym("num");
      } else {
        const entry = (al1.get(hs) ?? null);
        if ((vecp(entry) &&
          al_eq(al_at(entry, 0n), sym("alias")) &&
          (!(al_at(entry, 1n) === null)) &&
          (xaoProperListLen(args) === xaoProperListLen(al_at(entry, 1n))))) {
          const subst = xaoBindTySubst(al_at(entry, 1n), args, al1, new Map());
          const eal = (((al_len(entry) > 3n) && (!(al_at(entry, 3n) === null))) ? al_at(entry, 3n) : al1);
          const inst = xaoSubstTyVars(al_at(entry, 2n), subst, 0n);
          return xaoTypeTaintKind(inst, eal, mapPut(visiting, hs, true), al_wrap((depth + 1n)));
        } else if ((vecp(entry) && al_eq(al_at(entry, 0n), sym("nominal")))) {
          return null;
        } else {
          return sym("num");
        }
      }
    } else {
      return sym("num");
    }
  } else {
    return sym("num");
  }
}

/** Infer the declared static type and its alias scope for a match scrutinee expression when known, else `(values nil aliases)`. */
// local
function xaoExprStaticType(e: unknown, shadow: unknown, iv: XaoSymAnyMap, aliases: unknown): unknown {
  if (al_truthy(xaoIntLitP(e))) {
    return [(al_truthy(xaoFixnumFits(e)) ? sym("i64") : sym("int")), aliases];
  } else if (symbolp(e)) {
    const k = al_map_get_or(iv, e, null);
    if ((al_eq(k, sym("fix")) || al_eq(k, true))) {
      return [sym("i64"), aliases];
    } else if (al_eq(k, sym("exact-int"))) {
      return [sym("int"), aliases];
    } else if (al_eq(k, sym("num"))) {
      return [sym("num"), aliases];
    } else {
      const te = xaoIvkTypeEnv(k);
      if ((!(te === null))) {
        return [head(te), tail(te)];
      } else {
        return [null, aliases];
      }
    }
  } else if ((al_truthy(xaoFixResultP(e, shadow, iv)) && (!(al_truthy(xaoExprHasNonfixTypedP(e, iv)))))) {
    return [sym("i64"), aliases];
  } else {
    return [null, aliases];
  }
}

/**
 * Join two match-binder type-env entries for the same variable (across `or`-pattern alternatives or repeated binders),
 * always preferring the stricter fail-closed taint.
 */
// local
function xaoPatJoinIvEntry(old: unknown, new_: unknown): unknown {
  if ((old === null)) {
    return new_;
  } else if ((al_eq(old, sym("num")) || al_eq(new_, sym("num")))) {
    return sym("num");
  } else if ((al_eq(old, sym("exact-int")) || al_eq(new_, sym("exact-int")))) {
    if (((al_eq(old, sym("exact-int")) && (al_eq(new_, sym("exact-int")) || al_eq(new_, sym("clear")))) ||
      (al_eq(new_, sym("exact-int")) && (al_eq(old, sym("exact-int")) || al_eq(old, sym("clear")))))) {
      return sym("exact-int");
    } else {
      return sym("num");
    }
  } else if (al_equal(old, new_)) {
    return old;
  } else {
    return sym("non-int");
  }
}

/** Record a joined type-env entry for a pattern variable symbol in `acc`. */
// local
function xaoPatAccPut(acc: unknown, v: string, ent: unknown): unknown {
  return mapPut(acc, v, xaoPatJoinIvEntry(al_map_get_or(acc, v, null), ent));
}

/** Fail-closed helper marking every variable bound inside `pat` as `'num`. */
// local
function xaoPatTaintVarsLoop(vs: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    const v = head(vs);
    return xaoPatTaintVarsLoop(tail(vs), (symbolp(v) ? xaoPatAccPut(acc, v, sym("num")) : acc));
  }
}

/** Mark every variable occurring in a subpattern as `'num` when constructor or arity resolution fails. */
// local
function xaoPatTaintAllVars(pat: unknown, acc: unknown): unknown {
  return xaoPatTaintVarsLoop(xaoCollectMatchSubpatVars(pat, null), acc);
}

/** Mark every variable occurring in a list of subpatterns as `'num`. */
// local
function xaoPatTaintAllList(pats: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    return xaoPatTaintAllList(tail(pats), xaoPatTaintAllVars(head(pats), acc));
  }
}

/** Compute the type-env entry for a bare pattern variable `v` given its expected type, top-level flag, and scrutinee kind. */
// local
function xaoPatVarEntry(expTy: unknown, expAl: unknown, isTop: boolean, scrutK: unknown): unknown {
  if (al_truthy(isTop)) {
    if ((al_eq(scrutK, sym("num")) || al_eq(scrutK, sym("exact-int")))) {
      if ((expTy === null)) {
        return scrutK;
      } else {
        const tk = xaoTypeTaintKind(expTy, expAl, new Map(), 0n);
        if (al_eq(tk, sym("num"))) {
          return sym("num");
        } else {
          return scrutK;
        }
      }
    } else if ((!(expTy === null))) {
      const tk = xaoTypeTaintKind(expTy, expAl, new Map(), 0n);
      if ((!(tk === null))) {
        return tk;
      } else if (al_truthy(xaoTypeIsI64P(expTy, expAl))) {
        if ((scrutK === null)) {
          return sym("clear");
        } else {
          return sym("non-int");
        }
      } else {
        return xaoMkNonIntIv(expTy, expAl);
      }
    } else {
      if ((scrutK === null)) {
        return sym("clear");
      } else {
        return scrutK;
      }
    }
  } else if ((expTy === null)) {
    return sym("num");
  } else {
    const tk = xaoTypeTaintKind(expTy, expAl, new Map(), 0n);
    if ((!(tk === null))) {
      return tk;
    } else if (al_truthy(xaoTypeIsI64P(expTy, expAl))) {
      return sym("non-int");
    } else {
      return xaoMkNonIntIv(expTy, expAl);
    }
  }
}

/** Walk every alternative of an `or`-pattern under the same expected type and join variable entries across branches. */
// local
function xaoPatWalkOr(alts: unknown, expTy: unknown, expAl: unknown, isTop: boolean, scrutK: unknown, ctors: unknown, aliases: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    return xaoPatWalkOr(tail(alts), expTy, expAl, isTop, scrutK, ctors, aliases, xaoPatWalk(head(alts), expTy, expAl, isTop, scrutK, ctors, aliases, acc));
  }
}

/** Walk a list of subpatterns that all share one expected element type (for `list` and homogeneous `vec` patterns). */
// local
function xaoPatWalkHomog(pats: unknown, elemTy: unknown, elemAl: unknown, ctors: unknown, aliases: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    return xaoPatWalkHomog(tail(pats), elemTy, elemAl, ctors, aliases, xaoPatWalk(head(pats), elemTy, elemAl, null, null, ctors, aliases, acc));
  }
}

/** Walk positional subpatterns against parallel field/tuple type expressions under `subst` and `field-al`. */
// local
function xaoPatWalkFields(pats: unknown, ftys: unknown, subst: unknown, fieldAl: unknown, ctors: unknown, aliases: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    const fty = ((subst === null) ? head(ftys) : xaoSubstTyVars(head(ftys), subst, 0n));
    return xaoPatWalkFields(tail(pats), tail(ftys), subst, fieldAl, ctors, aliases, xaoPatWalk(head(pats), fty, fieldAl, null, null, ctors, aliases, acc));
  }
}

/**
 * Walk a struct or ADT variant constructor pattern `(Ctor p1 ... pn)`: only concrete field types checked by the
 * constructor at runtime can be fixnum-safe; declaration type parameters shadow aliases and map to `#(ty-unknown)`,
 * and a raw all-`i64` struct binds every field as an exact `int` (its 64-bit slots exceed fix61).
 */
// local
function xaoPatWalkCtor(hn: string, args: unknown, ctors: unknown, aliases: unknown, acc: unknown): unknown {
  const ci = ((ctors === null) ? null : al_map_get_or(ctors, hn, null));
  if (((ci === null) ||
    al_eq(ci, sym("ambiguous")) ||
    (!vecp(ci)) ||
    (!(xaoProperListLen(args) === xaoProperListLen(al_at(ci, 2n)))))) {
    return xaoPatTaintAllList(args, acc);
  } else {
    const tparams = al_at(ci, 1n);
    const defAl = al_at(ci, 3n);
    const ftys0 = al_at(ci, 2n);
    const ftys = (
      (al_eq(al_at(ci, 4n), true) && (tparams === null) && al_truthy(xaoRawI64FtysP(ftys0, defAl)))
        ? xaoIntFtys(ftys0, null)
        : ftys0
    );
    const subst = ((tparams === null) ? null : xaoBindTyUnknown(tparams, new Map()));
    return xaoPatWalkFields(args, ftys, subst, defAl, ctors, aliases, acc);
  }
}

/**
 * Walk a `match` or `recv-match` pattern propagating runtime-checked field types top-down and collecting per-binder entries.
 * List/pair/vec elements are not range-checked at runtime, so `cons`/`list`/`vec` subpatterns walk with unknown element type.
 */
// local
function xaoPatWalk(pat: unknown, expTy: unknown, expAl: unknown, isTop: boolean, scrutK: unknown, ctors: unknown, aliases: unknown, acc: unknown): unknown {
  if (((pat === null) ||
    al_eq(pat, true) ||
    numberp(pat) ||
    stringp(pat) ||
    al_truthy(xaoFlFormP(pat)))) {
    return acc;
  } else if (symbolp(pat)) {
    const low = stringDowncase(al_str(pat));
    if ((al_equal(low, "_") || (al_truthy(isTop) && al_equal(low, "else")))) {
      return acc;
    } else if (((!(ctors === null)) &&
      ctors.has(low) &&
      al_truthy((() => {
        const ci = (ctors.get(low) ?? null);
        return (vecp(ci) && (al_bool((al_at(ci, 4n) === null)) && al_bool((al_at(ci, 2n) === null))));
      })()))) {
      return acc;
    } else {
      return xaoPatAccPut(acc, pat, xaoPatVarEntry(expTy, expAl, isTop, scrutK));
    }
  } else if ((!(pairp(pat) && al_truthy(xaoProperListP(pat)) && symbolp(head(pat))))) {
    return xaoPatTaintAllVars(pat, acc);
  } else {
    const hn = stringDowncase(al_str(head(pat)));
    const args = tail(pat);
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return acc;
    } else if (al_equal(hn, ":")) {
      return xaoT18PatWalkTy(args, ctors, aliases, acc);
    } else if (al_equal(hn, "record")) {
      return xaoT18PatWalkRec(args, ctors, aliases, acc);
    } else if (al_equal(hn, "or")) {
      return xaoPatWalkOr(args, expTy, expAl, isTop, scrutK, ctors, aliases, acc);
    } else if (al_equal(hn, "cons")) {
      if ((!(al_truthy(xaoListLenEq(args, 2n))))) {
        return xaoPatTaintAllList(args, acc);
      } else {
        return xaoPatWalkHomog(args, null, null, ctors, aliases, acc);
      }
    } else if ((al_equal(hn, "list") || al_equal(hn, "vec"))) {
      return xaoPatWalkHomog(args, null, null, ctors, aliases, acc);
    } else {
      return xaoPatWalkCtor(hn, args, ctors, aliases, acc);
    }
  }
}

/** Apply per-variable match-binder entries from `acc` onto `iv` (`'clear` drops any outer fact). */
// local
function xaoApplyPatEntries(ks: readonly unknown[], acc: unknown, iv: XaoSymAnyMap): XaoSymAnyMap {
  if ((ks === null)) {
    return iv;
  } else {
    const v = head(ks);
    const ent = (acc.get(v) ?? null);
    return xaoApplyPatEntries(tail(ks), acc, (al_eq(ent, sym("clear")) ? mapDel(iv, v) : mapPut(iv, v, ent)));
  }
}

/** Update `iv` for one `match` or `recv-match` clause pattern using declared ADT/struct field types and fail-closed taint. */
export function xaoMatchClauseIv(pat: unknown, scrut: unknown, scrutK: unknown, shadow: unknown, iv: XaoSymAnyMap, tctx: unknown): XaoSymAnyMap {
  const aliases = xaoTctxCallerAliases(tctx);
  const ctors = xaoTctxCtors(tctx);
  const [scrutTy, scrutAl] = ((scrut === null) ? [null, aliases] : xaoExprStaticType(scrut, shadow, iv, aliases));
  const acc = xaoPatWalk(pat, scrutTy, scrutAl, true, scrutK, ctors, aliases, new Map());
  return xaoApplyPatEntries(mapKeys(acc), acc, iv);
}

/** Push a list of expressions paired with a shared type environment `iv` onto the context-aware taint worklist. */
// local
function xaoTaintPushList(xs: unknown, iv: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaoTaintPushList(tail(xs), iv, cons(cons(head(xs), iv), stk));
  }
}

/** Push vector elements paired with `iv` onto the context-aware taint worklist. */
// local
function xaoTaintPushVec(v: unknown, idx: bigint, iv: unknown, stk: unknown): unknown {
  if ((idx < 0n)) {
    return stk;
  } else {
    return xaoTaintPushVec(v, al_wrap((idx - 1n)), iv, cons(cons(al_at(v, idx), iv), stk));
  }
}

/** Push `let`/`par-let` binding RHSes paired with outer `iv` onto the context-aware taint worklist. */
// local
function xaoTaintPushBindRhses(bnds: unknown, iv: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return stk;
  } else {
    const b = head(bnds);
    return xaoTaintPushBindRhses(tail(bnds), iv, ((pairp(b) && pairp(tail(b))) ? cons(cons(head(tail(b)), iv), stk) : stk));
  }
}

/** Push `match` or `recv-match` clause guards and bodies with each clause's pattern-bound `civ` onto the taint worklist. */
// local
function xaoTaintPushMatchClauses(clauses: unknown, scrut: unknown, scrutK: unknown, recv: boolean, shadow: unknown, iv0: unknown, tctx: unknown, stk: unknown): unknown {
  if ((clauses === null)) {
    return stk;
  } else {
    const cl = head(clauses);
    if ((!(pairp(cl) && al_truthy(xaoProperListP(cl)) && pairp(tail(cl))))) {
      return xaoTaintPushMatchClauses(tail(clauses), scrut, scrutK, recv, shadow, iv0, tctx, cons(cons(cl, iv0), stk));
    } else if ((al_truthy(recv) &&
      pairp(head(cl)) &&
      symbolp(head(head(cl))) &&
      al_equal(stringDowncase(al_str(head(head(cl)))), ":after"))) {
      const a0 = head(cl);
      const s1 = xaoTaintPushList(tail(cl), iv0, stk);
      const s2 = (pairp(tail(a0)) ? cons(cons(head(tail(a0)), iv0), s1) : s1);
      return xaoTaintPushMatchClauses(tail(clauses), scrut, scrutK, recv, shadow, iv0, tctx, s2);
    } else {
      const [pat, hasG, guard, body, _wkw] = xaoSplitMatchClause(cl);
      const civ = xaoMatchClauseIv(pat, scrut, scrutK, shadow, iv0, tctx);
      const civ1 = (al_truthy(hasG) ? xaoIntvarsDelMutSyms(xaoCollectSetqVars(guard, null), civ) : civ);
      const s0 = xaoT18TaintPushPatDflts(pat, iv0, stk);
      const s1 = xaoTaintPushList(body, civ1, s0);
      const s2 = (al_truthy(hasG) ? cons(cons(guard, civ), s1) : s1);
      return xaoTaintPushMatchClauses(tail(clauses), scrut, scrutK, recv, shadow, iv0, tctx, s2);
    }
  }
}

/** Step `let*` bindings sequentially for the context-aware taint scan, pushing each RHS under its prefix `iv` and body under the final `iv`. */
// local
function xaoTaintPushLetstar(bnds: unknown, body: unknown, sh: unknown, iv: unknown, muts: unknown, tctx: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return xaoTaintPushList(body, iv, stk);
  } else {
    const b = head(bnds);
    const vs = xaoBindVarSym(b);
    const sh1 = ((vs === null) ? sh : mapPut(sh, vs, true));
    const s1 = ((pairp(b) && pairp(tail(b))) ? cons(cons(head(tail(b)), iv), stk) : stk);
    const iv0 = (
      (pairp(b) && pairp(tail(b)))
        ? xaoIntvarsDelMutSyms(xaoCollectSetqVars(head(tail(b)), null), iv)
        : iv
    );
    const iv1 = xaoIntvarsDelMutSyms(muts, xaoBindUpdateIntvarsCtx(b, sh, iv0, tctx));
    return xaoTaintPushLetstar(tail(bnds), body, sh1, iv1, muts, tctx, s1);
  }
}

/**
 * Context- and scope-aware scan for any `int` or `num` value inside an expression, tracking match pattern binders and
 * inner `let`/`let*` rebindings so `(fx* (match b ((Wrap v) v)) 8)` fails closed while shadowed fixnum lets stay untainted.
 */
// local
function xaoExprHasKindCtxLoop(stk: readonly unknown[], shadow: unknown, tctx: unknown, numOnly: boolean): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const e = head(it);
    const iv = tail(it);
    const rem = tail(stk);
    if ((pairp(e) && al_truthy(xaoProperListP(e)) && symbolp(head(e)))) {
      const hd = head(e);
      if ((al_eq(hd, sym("match")) &&
        (xaoProperListLen(e) >= 2n) &&
        al_truthy(xaoValidMatchClausesP(tail(tail(e)))))) {
        const scrut = head(tail(e));
        const scrutK = xaoScrutineePvarKindCtx(scrut, xaoExprMayBeNonIntCtxP(scrut, shadow, iv, tctx), shadow, iv, tctx);
        const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(scrut, null), iv);
        const s1 = xaoTaintPushMatchClauses(tail(tail(e)), scrut, scrutK, null, shadow, iv0, tctx, rem);
        return xaoExprHasKindCtxLoop(cons(cons(scrut, iv), s1), shadow, tctx, numOnly);
      } else if ((al_eq(hd, sym("recv-match")) && (xaoProperListLen(e) >= 1n))) {
        return xaoExprHasKindCtxLoop(xaoTaintPushMatchClauses(tail(e), null, sym("num"), true, shadow, iv, tctx, rem), shadow, tctx, numOnly);
      } else if ((al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some")))) {
        return xaoExprHasKindCtxLoop(xaoT18TaintPushSome(e, shadow, iv, tctx, rem), shadow, tctx, numOnly);
      } else if ((al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match")))) {
        return xaoExprHasKindCtxLoop(xaoT18TaintPushIfmatch(e, shadow, iv, tctx, rem), shadow, tctx, numOnly);
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) &&
        (xaoProperListLen(e) >= 3n) &&
        al_truthy(xaoProperListP(head(tail(e)))) &&
        al_truthy(xaoValidLetBindsWithP(head(tail(e)), null, tctx)))) {
        const bnds = head(tail(e));
        const body = tail(tail(e));
        const muts = xaoCollectSetqVarsList(body, xaoBindsRhsSetqSyms(bnds, null));
        const iv0 = xaoIntvarsDelMutSyms(muts, iv);
        const [_bsh, biv0] = xaoLetUpdateEnvsCtx(bnds, shadow, iv0, shadow, iv0, tctx);
        const biv = xaoIntvarsDelMutSyms(muts, biv0);
        const s1 = xaoTaintPushList(body, biv, rem);
        const s2 = xaoTaintPushBindRhses(bnds, iv0, s1);
        return xaoExprHasKindCtxLoop(s2, shadow, tctx, numOnly);
      } else if ((al_eq(hd, sym("let*")) &&
        (xaoProperListLen(e) >= 3n) &&
        al_truthy(xaoProperListP(head(tail(e)))) &&
        al_truthy(xaoValidLetBindsWithP(head(tail(e)), null, tctx)))) {
        const bnds = head(tail(e));
        const body = tail(tail(e));
        const muts = xaoCollectSetqVarsList(body, xaoBindsRhsSetqSyms(bnds, null));
        const iv0 = xaoIntvarsDelMutSyms(muts, iv);
        return xaoExprHasKindCtxLoop(xaoTaintPushLetstar(bnds, body, shadow, iv0, muts, tctx, rem), shadow, tctx, numOnly);
      } else {
        return xaoExprHasKindCtxLoop(cons(cons(head(e), iv), cons(cons(tail(e), iv), rem)), shadow, tctx, numOnly);
      }
    } else if (pairp(e)) {
      return xaoExprHasKindCtxLoop(cons(cons(head(e), iv), cons(cons(tail(e), iv), rem)), shadow, tctx, numOnly);
    } else if (vecp(e)) {
      return xaoExprHasKindCtxLoop(xaoTaintPushVec(e, al_wrap((al_len(e) - 1n)), iv, rem), shadow, tctx, numOnly);
    } else if ((symbolp(e) &&
      (!(e === null)) &&
      al_truthy((al_truthy(numOnly) ? xaoVarIsNumTypedP(e, iv) : xaoVarIsNonfixTypedP(e, iv))))) {
      return true;
    } else {
      return xaoExprHasKindCtxLoop(rem, shadow, tctx, numOnly);
    }
  }
}

/** Return true if an expression mentions any `int`/`num` value (including through nested match binders) under `shadow` and `tctx`. */
export function xaoExprHasNonfixTypedCtxP(e: unknown, shadow: unknown, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  return xaoExprHasKindCtxLoop([cons(e, intVars)], shadow, tctx, null);
}

/** Return true if an expression mentions any `num` value (including through nested match binders) under `shadow` and `tctx`. */
export function xaoExprHasNumTypedCtxP(e: unknown, shadow: unknown, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  return xaoExprHasKindCtxLoop([cons(e, intVars)], shadow, tctx, true);
}

/** Return true if an expression mentions any value of declared static type `int`/`integer` or `num`/`number`. */
export function xaoExprHasNonfixTypedP(e: unknown, intVars: XaoSymAnyMap): boolean {
  return xaoExprHasNonfixTypedCtxP(e, new Map(), intVars, null);
}

/** Return true if an expression mentions any value of declared static type `num`/`number`. */
export function xaoExprHasNumTypedP(e: unknown, intVars: XaoSymAnyMap): boolean {
  return xaoExprHasNumTypedCtxP(e, new Map(), intVars, null);
}

/** Context-aware taint kind an expression forces on a binder capturing its value, including nested match expressions. */
export function xaoExprTaintKindCtx(e: unknown, shadow: unknown, intVars: XaoSymAnyMap, tctx: unknown): unknown {
  if ((!(al_truthy(xaoExprHasNonfixTypedCtxP(e, shadow, intVars, tctx))))) {
    return null;
  } else if (((!(al_truthy(xaoExprHasNumTypedCtxP(e, shadow, intVars, tctx)))) &&
    al_truthy(xaoIntResultP(e, shadow, intVars)))) {
    return sym("exact-int");
  } else {
    return sym("num");
  }
}

/**
 * Strictest fail-closed kind an expression forces on a binder that captures its value, so the `int`/`num` facts
 * of the operands survive every binding form instead of decaying into a plain integer or non-int fact: nil when no
 * `int` or `num` value is involved, `'exact-int` when no `num` value is involved and the expression provably
 * produces an exact integer, and `'num` otherwise.
 */
export function xaoExprTaintKind(e: unknown, shadow: unknown, intVars: XaoSymAnyMap): unknown {
  return xaoExprTaintKindCtx(e, shadow, intVars, null);
}

/** Context-aware scrutinee kind forcing `int`/`num` taint (including from nested match expressions) before `'non-int`. */
export function xaoScrutineePvarKindCtx(e: unknown, mayBeNonInt: boolean, shadow: unknown, intVars: XaoSymAnyMap, tctx: unknown): unknown {
  const tk = xaoExprTaintKindCtx(e, shadow, intVars, tctx);
  if ((!(tk === null))) {
    return tk;
  } else if (al_truthy(mayBeNonInt)) {
    return sym("non-int");
  } else {
    return null;
  }
}

/**
 * Kind a scrutinee forces on every variable its match patterns bind: its `int`/`num` taint first (the strictest
 * fact), then `'non-int` when the scrutinee may be a non-integer, else no fact at all.
 */
export function xaoScrutineePvarKind(e: unknown, mayBeNonInt: boolean, shadow: unknown, intVars: XaoSymAnyMap): unknown {
  return xaoScrutineePvarKindCtx(e, mayBeNonInt, shadow, intVars, null);
}

/** Record one type-environment kind for a list of binder symbols. */
export function xaoIntvarsPutSyms(syms: readonly unknown[], k: unknown, iv: XaoSymAnyMap): XaoSymAnyMap {
  if ((syms === null)) {
    return iv;
  } else {
    const s = head(syms);
    if (symbolp(s)) {
      return xaoIntvarsPutSyms(tail(syms), k, mapPut(iv, s, k));
    } else {
      return xaoIntvarsPutSyms(tail(syms), k, iv);
    }
  }
}

/**
 * Bind match pattern variables with the kind their scrutinee forces: no fact, `'non-int`, or the scrutinee's
 * fail-closed `int`/`num` taint, which a pattern variable must inherit so a fixnum rewrite cannot observe it.
 */
export function xaoIntvarsBindPatVars(pvars: readonly unknown[], k: unknown, iv: XaoSymAnyMap): XaoSymAnyMap {
  if ((k === null)) {
    return xaoIntvarsDelSyms(pvars, iv);
  } else if (al_eq(k, sym("non-int"))) {
    return xaoIntvarsMarkNonIntSyms(pvars, iv);
  } else {
    return xaoIntvarsPutSyms(pvars, k, iv);
  }
}

/** Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value under `shadow` and `tctx`. */
export function xaoEnvHasNonfixTypedCtxP(ks: unknown, env: unknown, shadow: unknown, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaoExprHasNonfixTypedCtxP((env.get(head(ks)) ?? null), shadow, intVars, tctx))) {
    return true;
  } else {
    return xaoEnvHasNonfixTypedCtxP(tail(ks), env, shadow, intVars, tctx);
  }
}

/** Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value. */
export function xaoEnvHasNonfixTypedP(ks: unknown, env: unknown, intVars: XaoSymAnyMap): boolean {
  return xaoEnvHasNonfixTypedCtxP(ks, env, new Map(), intVars, null);
}

/** Context-aware T11 guard blocking non-exact-int-safe laws when any matched operand mentions an `int` or `num` value. */
export function xaoLawExactIntBlockedCtxP(rname: unknown, ks: unknown, env: unknown, shadow: unknown, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  return (
    (!al_truthy(xaoExactIntSafeLawP(rname)))
      ? xaoEnvHasNonfixTypedCtxP(ks, env, shadow, intVars, tctx)
      : null
  );
}

/**
 * Fail-closed T11 guard: a rewrite that is not certified sound over exact integers may not fire when any matched
 * operand mentions an `int` or `num` value, since neither carries the fix61 range those rewrites reason with.
 */
export function xaoLawExactIntBlockedP(rname: unknown, ks: unknown, env: unknown, intVars: XaoSymAnyMap): boolean {
  return xaoLawExactIntBlockedCtxP(rname, ks, env, new Map(), intVars, null);
}

/** Push a list of expressions paired with a shared `(sh, iv)` environment onto the non-int analysis worklist. */
export function xaoPushNiExprs(xs: unknown, sh: unknown, iv: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaoPushNiExprs(tail(xs), sh, iv, cons([head(xs), sh, iv], stk));
  }
}

/** Push result-position cond clause tails onto the non-int worklist and report whether a catch-all clause was seen. */
export function xaoPushNiCond(clauses: unknown, sh: unknown, iv: unknown, stk: unknown, hasCa: unknown): unknown {
  if ((clauses === null)) {
    return cons(hasCa, stk);
  } else {
    const cl = head(clauses);
    if ((!(pairp(cl) && al_truthy(xaoProperListP(cl))))) {
      return cons(null, null);
    } else {
      const tst = head(cl);
      const ca = (
        al_truthy(hasCa)
          ? hasCa
          : (symbolp(tst) ? ((!sh.has(tst)) ? xaoCondMarkerP(tst) : null) : null)
      );
      return xaoPushNiCond(tail(clauses), sh, iv, cons([xaoLastElem(cl), sh, iv], stk), ca);
    }
  }
}

/** Push result-position case clause tails onto the non-int worklist and report whether an else/t catch-all clause was seen. */
export function xaoPushNiCase(clauses: unknown, sh: unknown, iv: unknown, stk: unknown, hasCa: unknown): unknown {
  if ((clauses === null)) {
    return cons(hasCa, stk);
  } else {
    const cl = head(clauses);
    if ((!(pairp(cl) && al_truthy(xaoProperListP(cl)) && pairp(tail(cl))))) {
      return cons(null, null);
    } else {
      const ca = (al_truthy(hasCa) ? hasCa : (al_eq(head(cl), sym("else")) || al_eq(head(cl), true)));
      return xaoPushNiCase(tail(clauses), sh, iv, cons([xaoLastElem(tail(cl)), sh, iv], stk), ca);
    }
  }
}

/** Push result-position match clause tails onto the non-int worklist, binding pattern vars with field-aware taint and types. */
export function xaoPushNiMatch(clauses: unknown, scrut: unknown, sh: unknown, iv: unknown, scrutK: unknown, tctx: unknown, stk: unknown): unknown {
  if ((clauses === null)) {
    return cons(true, stk);
  } else {
    const cl = head(clauses);
    if ((!(pairp(cl) && al_truthy(xaoProperListP(cl)) && pairp(tail(cl))))) {
      return cons(null, null);
    } else {
      const [pat, _hg, _g, body, _wkw] = xaoSplitMatchClause(cl);
      if ((body === null)) {
        return cons(null, null);
      } else {
        const pvars = xaoCollectMatchPatVars(pat, null);
        const csh = xaoShadowAddSyms(pvars, sh);
        const civ = xaoMatchClauseIv(pat, scrut, scrutK, sh, iv, tctx);
        return xaoPushNiMatch(tail(clauses), scrut, sh, iv, scrutK, tctx, cons([xaoLastElem(body), csh, civ], stk));
      }
    }
  }
}

/**
 * Propagate positional `'non-int` facts from `(values e1 ...)` into `bind`/`mv-let` binders, with declared `int`
 * and `num` binders taking their fail-closed kind and untyped binders inheriting their value's `int`/`num` taint.
 */
export function xaoBindMvValuesLoop(vars: unknown, vals: unknown, shadow: unknown, evalIv: unknown, targetIv: unknown, tctx: unknown): unknown {
  if ((vars === null)) {
    return targetIv;
  } else {
    const v = head(vars);
    const ps = xaoParamSym(v);
    const pt = xaoParamType(v);
    const al = xaoTctxCallerAliases(tctx);
    const dk = xaoDeclaredTypeKindAl(pt, al);
    const hasVal = pairp(vals);
    const tk = (al_truthy(hasVal) ? xaoExprTaintKindCtx(head(vals), shadow, evalIv, tctx) : null);
    const nvals = (al_truthy(hasVal) ? tail(vals) : null);
    if ((ps === null)) {
      return xaoBindMvValuesLoop(tail(vars), nvals, shadow, evalIv, targetIv, tctx);
    } else {
      const iv1 = ((!(dk === null)) ? mapPut(targetIv, ps, dk) : ((!(tk === null)) ? mapPut(targetIv, ps, tk) : (al_truthy(xaoNonIntTypeP(pt)) ? mapPut(targetIv, ps, xaoMkNonIntIv(pt, al)) : ((!al_truthy(hasVal)) ? mapPut(targetIv, ps, sym("non-int")) : ((symbolp(head(vals)) && al_truthy(xaoIvkNonIntP(al_map_get_or(evalIv, head(vals), null)))) ? mapPut(targetIv, ps, (evalIv.get(head(vals)) ?? null)) : (al_truthy(xaoExprMayBeNonIntCtxP(head(vals), shadow, evalIv, tctx)) ? mapPut(targetIv, ps, sym("non-int")) : mapDel(targetIv, ps)))))));
      return xaoBindMvValuesLoop(tail(vars), nvals, shadow, evalIv, iv1, tctx);
    }
  }
}

/**
 * Propagate non-int status and the `int`/`num` taint of a single-expression `bind`/`mv-let` RHS into its binders,
 * with declared `int` and `num` binders keeping their own fail-closed kind.
 */
export function xaoBindMvSingleLoop(vars: unknown, rhsNi: boolean, rhsTk: unknown, targetIv: unknown, aliases: unknown): unknown {
  if ((vars === null)) {
    return targetIv;
  } else {
    const v = head(vars);
    const ps = xaoParamSym(v);
    const pt = xaoParamType(v);
    const dk = xaoDeclaredTypeKindAl(pt, aliases);
    if ((ps === null)) {
      return xaoBindMvSingleLoop(tail(vars), rhsNi, rhsTk, targetIv, aliases);
    } else {
      const iv1 = ((!(dk === null)) ? mapPut(targetIv, ps, dk) : ((!(rhsTk === null)) ? mapPut(targetIv, ps, rhsTk) : (al_truthy(xaoNonIntTypeP(pt)) ? mapPut(targetIv, ps, xaoMkNonIntIv(pt, aliases)) : (al_truthy(rhsNi) ? mapPut(targetIv, ps, sym("non-int")) : mapDel(targetIv, ps)))));
      return xaoBindMvSingleLoop(tail(vars), rhsNi, rhsTk, iv1, aliases);
    }
  }
}

/** Update `target-iv` for `bind`/`mv-let` binders, propagating union/pid/non-int status precisely from `(values ...)` or single-expr RHS. */
export function xaoBindUpdateMvIntvars(vars: unknown, rhs: unknown, shadow: unknown, evalIv: unknown, targetIv: unknown, tctx: unknown): unknown {
  if ((pairp(rhs) &&
    al_truthy(xaoProperListP(rhs)) &&
    al_eq(head(rhs), sym("values")) &&
    (!shadow.has(sym("values"))))) {
    return xaoBindMvValuesLoop(vars, tail(rhs), shadow, evalIv, targetIv, tctx);
  } else {
    return xaoBindMvSingleLoop(vars, xaoExprMayBeNonIntCtxP(rhs, shadow, evalIv, tctx), xaoExprTaintKindCtx(rhs, shadow, evalIv, tctx), targetIv, xaoTctxCallerAliases(tctx));
  }
}

/** Conservative tail-recursive worklist checking whether an expression may evaluate to a non-integer value under type/effect context `tctx`. */
export function xaoExprMayBeNonIntLoopCtx(stk: unknown, tctx: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const item = head(stk);
    const e = al_at(item, 0n);
    const sh = al_at(item, 1n);
    const iv = al_at(item, 2n);
    const rem = tail(stk);
    if (al_truthy(xaoIntLitP(e))) {
      return xaoExprMayBeNonIntLoopCtx(rem, tctx);
    } else if (((e === null) || al_eq(e, true) || stringp(e) || f64p(e) || al_truthy(xaoFlFormP(e)))) {
      return true;
    } else if (symbolp(e)) {
      const k = al_map_get_or(iv, e, null);
      if ((al_truthy(xaoIvkNonIntP(k)) || al_truthy(xaoIvkListP(k)) || al_eq(k, sym("num")))) {
        return true;
      } else {
        return xaoExprMayBeNonIntLoopCtx(rem, tctx);
      }
    } else if ((!(pairp(e) && al_truthy(xaoProperListP(e)) && symbolp(head(e))))) {
      return true;
    } else {
      const hd = head(e);
      const args = tail(e);
      if (al_truthy(xaoIntResultP(e, sh, iv))) {
        return xaoExprMayBeNonIntLoopCtx(rem, tctx);
      } else if (sh.has(hd)) {
        return true;
      } else if (al_eq(hd, sym("if"))) {
        if (al_truthy(xaoListLenEq(args, 3n))) {
          return xaoExprMayBeNonIntLoopCtx(cons([head(tail(args)), sh, iv], cons([nth(2n, args), sh, iv], rem)), tctx);
        } else {
          return true;
        }
      } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena")) || al_eq(hd, sym("catch-return")))) {
        if (pairp(args)) {
          return xaoExprMayBeNonIntLoopCtx(cons([xaoLastElem(args), sh, iv], rem), tctx);
        } else {
          return true;
        }
      } else if (al_eq(hd, sym("or"))) {
        if (pairp(args)) {
          return xaoExprMayBeNonIntLoopCtx(xaoPushNiExprs(args, sh, iv, rem), tctx);
        } else {
          return true;
        }
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) &&
        (xaoProperListLen(e) >= 3n) &&
        al_truthy(xaoProperListP(head(tail(e)))) &&
        al_truthy(xaoValidLetBindsWithP(head(tail(e)), null, tctx)))) {
        const bnds = head(tail(e));
        const body = tail(tail(e));
        const muts = xaoCollectSetqVarsList(body, xaoBindsRhsSetqSyms(bnds, null));
        const iv0 = xaoIntvarsDelMutSyms(muts, iv);
        const [bsh, biv0] = xaoLetUpdateEnvsCtx(bnds, sh, iv0, sh, iv0, tctx);
        const biv = xaoIntvarsDelMutSyms(muts, biv0);
        return xaoExprMayBeNonIntLoopCtx(cons([xaoLastElem(body), bsh, biv], rem), tctx);
      } else if ((al_eq(hd, sym("let*")) &&
        (xaoProperListLen(e) >= 3n) &&
        al_truthy(xaoProperListP(head(tail(e)))) &&
        al_truthy(xaoValidLetBindsWithP(head(tail(e)), null, tctx)))) {
        const bnds = head(tail(e));
        const body = tail(tail(e));
        const muts = xaoCollectSetqVarsList(body, xaoBindsRhsSetqSyms(bnds, null));
        const iv0 = xaoIntvarsDelMutSyms(muts, iv);
        const [bsh, biv] = xaoLetstarFinalEnvsCtx(bnds, sh, iv0, muts, tctx);
        return xaoExprMayBeNonIntLoopCtx(cons([xaoLastElem(body), bsh, biv], rem), tctx);
      } else if (((al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) &&
        (xaoProperListLen(e) >= 4n) &&
        al_truthy(xaoProperListP(head(tail(e)))) &&
        al_truthy(xaoValidTypedBindersWithP(head(tail(e)), tctx)))) {
        const vars = head(tail(e));
        const rhs = nth(2n, e);
        const body = tail(tail(tail(e)));
        const bsh = xaoShadowAddParams(vars, sh);
        const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(rhs, null), iv);
        const biv = xaoBindUpdateMvIntvars(vars, rhs, sh, iv, iv0, tctx);
        return xaoExprMayBeNonIntLoopCtx(cons([xaoLastElem(body), bsh, biv], rem), tctx);
      } else if (al_eq(hd, sym("cond"))) {
        const r = xaoPushNiCond(args, sh, iv, rem, null);
        if (al_truthy(head(r))) {
          return xaoExprMayBeNonIntLoopCtx(tail(r), tctx);
        } else {
          return true;
        }
      } else if ((al_eq(hd, sym("case")) && pairp(args))) {
        const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(head(args), null), iv);
        const r = xaoPushNiCase(tail(args), sh, iv0, rem, null);
        if (al_truthy(head(r))) {
          return xaoExprMayBeNonIntLoopCtx(tail(r), tctx);
        } else {
          return true;
        }
      } else if ((al_eq(hd, sym("match")) && pairp(args) && pairp(tail(args)))) {
        const scrut = head(args);
        const scrutK = xaoScrutineePvarKindCtx(scrut, xaoExprMayBeNonIntCtxP(scrut, sh, iv, tctx), sh, iv, tctx);
        const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(scrut, null), iv);
        const r = xaoPushNiMatch(tail(args), scrut, sh, iv0, scrutK, tctx, rem);
        if (al_truthy(head(r))) {
          return xaoExprMayBeNonIntLoopCtx(tail(r), tctx);
        } else {
          return true;
        }
      } else if ((al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some")))) {
        const r = xaoT18NiPushSome(e, sh, iv, tctx, rem);
        if (al_truthy(head(r))) {
          return xaoExprMayBeNonIntLoopCtx(tail(r), tctx);
        } else {
          return true;
        }
      } else if ((al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match")))) {
        const r = xaoT18NiPushIfmatch(e, sh, iv, tctx, rem);
        if (al_truthy(head(r))) {
          return xaoExprMayBeNonIntLoopCtx(tail(r), tctx);
        } else {
          return true;
        }
      } else {
        return true;
      }
    }
  }
}

/** Return true if an expression may evaluate to a non-i64 value under type/effect context `tctx`. */
export function xaoExprMayBeNonIntCtxP(e: unknown, shadow: unknown, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  return xaoExprMayBeNonIntLoopCtx([[e, shadow, intVars]], tctx);
}

/** Return true if an expression may evaluate to a non-i64 value (default empty type context). */
export function xaoExprMayBeNonIntP(e: unknown, shadow: unknown, intVars: XaoSymAnyMap): boolean {
  return xaoExprMayBeNonIntLoopCtx([[e, shadow, intVars]], null);
}

/** Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`. */
export function xaoEnvHasNonIntCtxP(ks: unknown, env: unknown, shadow: unknown, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaoExprMayBeNonIntCtxP((env.get(head(ks)) ?? null), shadow, intVars, tctx))) {
    return true;
  } else {
    return xaoEnvHasNonIntCtxP(tail(ks), env, shadow, intVars, tctx);
  }
}

/** Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow` and `int-vars`. */
export function xaoEnvHasNonIntP(ks: unknown, env: unknown, shadow: unknown, intVars: XaoSymAnyMap): boolean {
  return xaoEnvHasNonIntCtxP(ks, env, shadow, intVars, null);
}

/**
 * Static-type guard for one law instance under type/effect context `tctx`. The T11 exact-int gate runs first: an
 * `int` or `num` operand carries no fix61 range, so every rewrite outside the exact-integer-safe set fails closed.
 */
export function xaoLawTypeOkKCtxP(rname: unknown, env: unknown, res: unknown, shadow: unknown, intVars: XaoSymAnyMap, k: unknown, tctx: unknown): boolean {
  if (al_truthy(xaoLawExactIntBlockedCtxP(rname, mapKeys(env), env, shadow, intVars, tctx))) {
    return null;
  } else if ((al_truthy(xaoI64LawP(rname)) &&
    al_truthy(xaoEnvHasNonIntCtxP(mapKeys(env), env, shadow, intVars, tctx)))) {
    return null;
  } else if (al_eq(k, sym("untyped"))) {
    return true;
  } else if (al_truthy(xaoTypeNarrowingLawP(rname))) {
    return xaoRootNarrowOkP(rname, env, res, shadow, intVars, k);
  } else if (al_eq(rname, sym("if-true"))) {
    return (
      env.has(sym("a"))
        ? (
          env.has(sym("b"))
            ? xaoIfDropOkP((env.get(sym("a")) ?? null), (env.get(sym("b")) ?? null), shadow, intVars)
            : null
        )
        : null
    );
  } else if (al_eq(rname, sym("if-false"))) {
    return (
      env.has(sym("a"))
        ? (
          env.has(sym("b"))
            ? xaoIfDropOkP((env.get(sym("b")) ?? null), (env.get(sym("a")) ?? null), shadow, intVars)
            : null
        )
        : null
    );
  } else {
    return true;
  }
}

/** Static-type guard for one law instance (default empty type context). */
export function xaoLawTypeOkKP(rname: unknown, env: unknown, res: unknown, shadow: unknown, intVars: XaoSymAnyMap, k: unknown): boolean {
  return xaoLawTypeOkKCtxP(rname, env, res, shadow, intVars, k, null);
}

/** Independently verify a single root-level rewrite step (const-fold or forward/backward law) with full guards. */
export function xaoVerifyRootStep(subFrom: unknown, subTo: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown): unknown {
  return xaoVerifyRootStepKCtx(subFrom, subTo, ruleName, dir, lawMap, impureFns, shadow, intVars, null, null);
}

/** Root step verifier under type mode `k` and effect/alias context `tctx`. */
export function xaoVerifyRootStepKCtx(subFrom: unknown, subTo: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, k: unknown, tctx: unknown): unknown {
  if (al_eq(ruleName, sym("const-fold"))) {
    if ((al_eq(dir, sym("fwd")) &&
      pairp(subFrom) &&
      al_truthy(xaoListLenEq(subFrom, 3n)) &&
      symbolp(head(subFrom)) &&
      (!shadow.has(head(subFrom))))) {
      const ev0 = xaoEvalConstFold(nth(0n, subFrom), nth(1n, subFrom), nth(2n, subFrom));
      const ev = (
        (al_truthy(head(ev0)) || (!(al_eq(k, sym("i64")) || al_eq(k, sym("untyped")))))
          ? ev0
          : xaoEvalGenericFold(nth(0n, subFrom), nth(1n, subFrom), nth(2n, subFrom))
      );
      return (al_truthy(head(ev)) ? (numberp(subTo) && al_equal(tail(ev), subTo)) : null);
    } else {
      return null;
    }
  } else if ((!lawMap.has(ruleName))) {
    return null;
  } else {
    const law = (lawMap.get(ruleName) ?? null);
    if ((al_truthy(xaoPatUsesShadowP(xaoLawLhs(law), shadow)) ||
      al_truthy(xaoPatUsesShadowP(xaoLawRhs(law), shadow)))) {
      return null;
    } else if (al_eq(dir, sym("fwd"))) {
      const m = xaoMatchSexp(xaoLawLhs(law), subFrom, new Map());
      if ((m === null)) {
        return null;
      } else {
        const env = tail(m);
        if ((!(al_truthy(xaoCheckEnvPureCtx(xaoLawFwdPure(law), env, impureFns, shadow, tctx)) &&
          al_truthy(xaoCheckEnvReqsCtx(xaoLawFwdReqs(law), env, shadow, intVars, tctx)) &&
          al_truthy(xaoLawTypeOkKCtxP(ruleName, env, subTo, shadow, intVars, k, tctx))))) {
          return null;
        } else {
          const inst = xaoSubstSexp(xaoLawRhs(law), env);
          return (al_truthy(head(inst)) ? al_equal(tail(inst), subTo) : null);
        }
      }
    } else if ((al_eq(dir, sym("bwd")) && al_truthy(xaoLawBidi(law)))) {
      const m = xaoMatchSexp(xaoLawRhs(law), subFrom, new Map());
      if ((m === null)) {
        return null;
      } else {
        const env = tail(m);
        if ((!(al_truthy(xaoCheckEnvPureCtx(xaoLawBwdPure(law), env, impureFns, shadow, tctx)) &&
          al_truthy(xaoCheckEnvReqsCtx(xaoLawBwdReqs(law), env, shadow, intVars, tctx)) &&
          al_truthy(xaoLawTypeOkKCtxP(ruleName, env, subTo, shadow, intVars, k, tctx))))) {
          return null;
        } else {
          const inst = xaoSubstSexp(xaoLawLhs(law), env);
          return (al_truthy(head(inst)) ? al_equal(tail(inst), subTo) : null);
        }
      }
    } else {
      return null;
    }
  }
}

/** Root step verifier under type mode k (see xao-law-type-ok-k-p) without extra effect/alias context. */
export function xaoVerifyRootStepK(subFrom: unknown, subTo: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, k: unknown): unknown {
  return xaoVerifyRootStepKCtx(subFrom, subTo, ruleName, dir, lawMap, impureFns, shadow, intVars, k, null);
}

/**
 * Find exact single differing pair in two equal-length lists; returns (nil) if 0 or >1 diffs,
 * or (cons t (cons a b)) if exactly 1 diff.
 */
export function xaoFindSingleDiffLoop(xs: unknown, ys: unknown, found: unknown): unknown {
  if (((xs === null) && (ys === null))) {
    if ((found === null)) {
      return null;
    } else {
      return cons(true, found);
    }
  } else if (((!pairp(xs)) || (!pairp(ys)))) {
    return null;
  } else if (al_equal(head(xs), head(ys))) {
    return xaoFindSingleDiffLoop(tail(xs), tail(ys), found);
  } else if ((!(found === null))) {
    return null;
  } else {
    return xaoFindSingleDiffLoop(tail(xs), tail(ys), cons(head(xs), head(ys)));
  }
}

/** Find the unique differing binding RHS between two structurally identical let binding lists. */
export function xaoFindSingleBindDiff(b1: unknown, b2: unknown, found: unknown): unknown {
  if (((b1 === null) && (b2 === null))) {
    if ((found === null)) {
      return null;
    } else {
      return cons(true, found);
    }
  } else if (((!pairp(b1)) || (!pairp(b2)))) {
    return null;
  } else {
    const p1 = head(b1);
    const p2 = head(b2);
    if ((!(pairp(p1) &&
      pairp(p2) &&
      al_truthy(xaoListLenEq(p1, 2n)) &&
      al_truthy(xaoListLenEq(p2, 2n)) &&
      al_equal(head(p1), head(p2))))) {
      return null;
    } else if (al_equal(head(tail(p1)), head(tail(p2)))) {
      return xaoFindSingleBindDiff(tail(b1), tail(b2), found);
    } else if ((!(found === null))) {
      return null;
    } else {
      return xaoFindSingleBindDiff(tail(b1), tail(b2), cons(head(tail(p1)), head(tail(p2))));
    }
  }
}

/**
 * Infer fix/int/list/non-int type knowledge for a binding under `tctx`, respecting declared non-int annotations and RHS non-int propagation.
 * A declared `int` or `num` binder keeps its fail-closed kind, and an untyped binder inherits the `int`/`num` taint
 * of its RHS, so neither can be refined into a fixnum fact by the shape of the right-hand side.
 */
export function xaoBindUpdateIntvarsIntoCtx(b: unknown, shadow: unknown, evalIv: unknown, targetIv: unknown, tctx: unknown): unknown {
  const vs = xaoBindVarSym(b);
  if ((vs === null)) {
    return targetIv;
  } else {
    const hasRhs = (pairp(b) ? xaoListLenEq(b, 2n) : null);
    const bt = xaoBindVarType(b);
    const al = xaoTctxCallerAliases(tctx);
    const dk = xaoDeclaredTypeKindAl(bt, al);
    const tk = (al_truthy(hasRhs) ? xaoExprTaintKindCtx(head(tail(b)), shadow, evalIv, tctx) : null);
    if ((!(dk === null))) {
      return mapPut(targetIv, vs, dk);
    } else if (al_truthy(xaoNonIntTypeP(bt))) {
      if ((al_truthy(hasRhs) &&
        al_truthy(xaoListTypeP(bt)) &&
        al_truthy(xaoListResultP(head(tail(b)), shadow, evalIv)))) {
        return mapPut(targetIv, vs, xaoMkListIv(bt, al));
      } else {
        return mapPut(targetIv, vs, xaoMkNonIntIv(bt, al));
      }
    } else if ((!(tk === null))) {
      return mapPut(targetIv, vs, tk);
    } else if ((al_truthy(hasRhs) && al_truthy(xaoFixResultP(head(tail(b)), shadow, evalIv)))) {
      return mapPut(targetIv, vs, sym("fix"));
    } else if ((al_truthy(hasRhs) && al_truthy(xaoIntResultP(head(tail(b)), shadow, evalIv)))) {
      return mapPut(targetIv, vs, sym("int"));
    } else if ((al_truthy(hasRhs) && al_truthy(xaoListResultP(head(tail(b)), shadow, evalIv)))) {
      if ((symbolp(head(tail(b))) && al_truthy(xaoIvkListP(al_map_get_or(evalIv, head(tail(b)), null))))) {
        return mapPut(targetIv, vs, (evalIv.get(head(tail(b))) ?? null));
      } else {
        return mapPut(targetIv, vs, sym("list"));
      }
    } else if ((al_truthy(hasRhs) &&
      symbolp(head(tail(b))) &&
      al_truthy(xaoIvkNonIntP(al_map_get_or(evalIv, head(tail(b)), null))))) {
      return mapPut(targetIv, vs, (evalIv.get(head(tail(b))) ?? null));
    } else if ((al_truthy(hasRhs) && al_truthy(xaoExprMayBeNonIntCtxP(head(tail(b)), shadow, evalIv, tctx)))) {
      return mapPut(targetIv, vs, sym("non-int"));
    } else {
      return mapDel(targetIv, vs);
    }
  }
}

/** Infer fix/int/list/non-int type knowledge for a binding without extra effect/alias context. */
export function xaoBindUpdateIntvarsInto(b: unknown, shadow: unknown, evalIv: unknown, targetIv: unknown): unknown {
  return xaoBindUpdateIntvarsIntoCtx(b, shadow, evalIv, targetIv, null);
}

/** Update an integer/list type environment in place from one let* binding under `tctx`. */
export function xaoBindUpdateIntvarsCtx(b: unknown, shadow: unknown, iv: unknown, tctx: unknown): unknown {
  return xaoBindUpdateIntvarsIntoCtx(b, shadow, iv, iv, tctx);
}

/** Update an integer/list type environment in place from one let* binding. */
export function xaoBindUpdateIntvars(b: unknown, shadow: unknown, iv: unknown): unknown {
  return xaoBindUpdateIntvarsIntoCtx(b, shadow, iv, iv, null);
}

/** Extend shadow and type environments for a parallel let/par-let body under `tctx`. */
export function xaoLetUpdateEnvsCtx(binds: unknown, shadow: unknown, iv: unknown, bsh: unknown, biv: unknown, tctx: unknown): unknown {
  if ((binds === null)) {
    return [bsh, biv];
  } else {
    const b = head(binds);
    const vs = xaoBindVarSym(b);
    if ((vs === null)) {
      return xaoLetUpdateEnvsCtx(tail(binds), shadow, iv, bsh, biv, tctx);
    } else {
      return xaoLetUpdateEnvsCtx(tail(binds), shadow, iv, mapPut(bsh, vs, true), xaoBindUpdateIntvarsIntoCtx(b, shadow, iv, biv, tctx), tctx);
    }
  }
}

/** Extend shadow and type environments for a parallel let/par-let body using the outer evaluation scope. */
export function xaoLetUpdateEnvs(binds: unknown, shadow: unknown, iv: unknown, bsh: unknown, biv: unknown): unknown {
  return xaoLetUpdateEnvsCtx(binds, shadow, iv, bsh, biv, null);
}

/** Advance shadow and type environments through sequential let* bindings up to a target binding. */
export function xaoLetstarStepEnvs(binds: unknown, targetB: unknown, shadow: unknown, iv: unknown): unknown {
  if ((binds === null)) {
    return [shadow, iv];
  } else {
    const b = head(binds);
    const vs = xaoBindVarSym(b);
    if (al_equal(b, targetB)) {
      return [shadow, iv];
    } else {
      const sh1 = ((vs === null) ? shadow : mapPut(shadow, vs, true));
      const iv1 = xaoBindUpdateIntvars(b, shadow, iv);
      return xaoLetstarStepEnvs(tail(binds), targetB, sh1, iv1);
    }
  }
}

/** Find the single differing expression in two lists while invalidating type facts for preceding setq mutations. */
export function xaoFindSingleDiffPrefix(xs: unknown, ys: unknown, iv: unknown, found: unknown): unknown {
  if (((xs === null) && (ys === null))) {
    if ((found === null)) {
      return null;
    } else {
      return cons(true, found);
    }
  } else if (((!pairp(xs)) || (!pairp(ys)))) {
    return null;
  } else if (al_equal(head(xs), head(ys))) {
    const iv1 = ((found === null) ? xaoIntvarsDelMutSyms(xaoCollectSetqVars(head(xs), null), iv) : iv);
    return xaoFindSingleDiffPrefix(tail(xs), tail(ys), iv1, found);
  } else if ((!(found === null))) {
    return null;
  } else {
    return xaoFindSingleDiffPrefix(tail(xs), tail(ys), iv, [head(xs), head(ys), iv]);
  }
}

/** Find the single differing binding RHS while invalidating type facts for earlier binding setqs. */
export function xaoFindSingleBindDiffIv(b1: unknown, b2: unknown, iv: unknown, found: unknown): unknown {
  if (((b1 === null) && (b2 === null))) {
    if ((found === null)) {
      return null;
    } else {
      return cons(true, found);
    }
  } else if (((!pairp(b1)) || (!pairp(b2)))) {
    return null;
  } else {
    const p1 = head(b1);
    const p2 = head(b2);
    if ((!(pairp(p1) &&
      pairp(p2) &&
      al_truthy(xaoListLenEq(p1, 2n)) &&
      al_truthy(xaoListLenEq(p2, 2n)) &&
      al_equal(head(p1), head(p2))))) {
      return null;
    } else if (al_equal(head(tail(p1)), head(tail(p2)))) {
      const iv1 = ((found === null) ? xaoIntvarsDelMutSyms(xaoCollectSetqVars(head(tail(p1)), null), iv) : iv);
      return xaoFindSingleBindDiffIv(tail(b1), tail(b2), iv1, found);
    } else if ((!(found === null))) {
      return null;
    } else {
      return xaoFindSingleBindDiffIv(tail(b1), tail(b2), iv, [head(tail(p1)), head(tail(p2)), iv]);
    }
  }
}

/** Find the single differing let* binding RHS while tracking sequential shadowing, setq invalidation, and `tctx`. */
export function xaoFindLetstarBindDiffCtx(b1: unknown, b2: unknown, shadow: unknown, iv: unknown, muts: unknown, found: unknown, tctx: unknown): unknown {
  if (((b1 === null) && (b2 === null))) {
    if ((found === null)) {
      return null;
    } else {
      return cons(true, found);
    }
  } else if (((!pairp(b1)) || (!pairp(b2)))) {
    return null;
  } else {
    const p1 = head(b1);
    const p2 = head(b2);
    if ((!(pairp(p1) &&
      pairp(p2) &&
      al_truthy(xaoListLenEq(p1, 2n)) &&
      al_truthy(xaoListLenEq(p2, 2n)) &&
      al_equal(head(p1), head(p2))))) {
      return null;
    } else if (al_equal(head(tail(p1)), head(tail(p2)))) {
      const vs = xaoBindVarSym(p1);
      const sh1 = ((vs === null) ? shadow : mapPut(shadow, vs, true));
      const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(head(tail(p1)), null), iv);
      const iv1 = xaoIntvarsDelMutSyms(muts, xaoBindUpdateIntvarsCtx(p1, shadow, iv0, tctx));
      return xaoFindLetstarBindDiffCtx(tail(b1), tail(b2), sh1, iv1, muts, found, tctx);
    } else if ((!(found === null))) {
      return null;
    } else {
      const rec = [head(tail(p1)), head(tail(p2)), shadow, iv];
      return xaoFindLetstarBindDiffCtx(tail(b1), tail(b2), shadow, iv, muts, rec, tctx);
    }
  }
}

/** Find the single differing let* binding RHS without extra effect/alias context. */
export function xaoFindLetstarBindDiff(b1: unknown, b2: unknown, shadow: unknown, iv: unknown, muts: unknown, found: unknown): unknown {
  return xaoFindLetstarBindDiffCtx(b1, b2, shadow, iv, muts, found, null);
}

/** Compute the shadow and type environments active in a let* body after all sequential bindings under `tctx`. */
export function xaoLetstarFinalEnvsCtx(binds: unknown, shadow: unknown, iv: unknown, muts: unknown, tctx: unknown): unknown {
  if ((binds === null)) {
    return [shadow, iv];
  } else {
    const b = head(binds);
    const vs = xaoBindVarSym(b);
    const sh1 = ((vs === null) ? shadow : mapPut(shadow, vs, true));
    const iv0 = (
      (pairp(b) && pairp(tail(b)))
        ? xaoIntvarsDelMutSyms(xaoCollectSetqVars(head(tail(b)), null), iv)
        : iv
    );
    const iv1 = xaoIntvarsDelMutSyms(muts, xaoBindUpdateIntvarsCtx(b, shadow, iv0, tctx));
    return xaoLetstarFinalEnvsCtx(tail(binds), sh1, iv1, muts, tctx);
  }
}

/** Compute the shadow and type environments active in a let* body after all sequential bindings. */
export function xaoLetstarFinalEnvs(binds: unknown, shadow: unknown, iv: unknown, muts: unknown): unknown {
  return xaoLetstarFinalEnvsCtx(binds, shadow, iv, muts, null);
}

/** Collect all variables mutated by setq inside the RHS expressions of a binding list. */
export function xaoBindsRhsSetqSyms(binds: unknown, acc: unknown): unknown {
  if ((binds === null)) {
    return acc;
  } else {
    const b = head(binds);
    if ((pairp(b) && pairp(tail(b)))) {
      return xaoBindsRhsSetqSyms(tail(binds), xaoCollectSetqVars(head(tail(b)), acc));
    } else {
      return xaoBindsRhsSetqSyms(tail(binds), acc);
    }
  }
}

/**
 * Congruence step under let/par-let: either the bindings are unchanged and one body form differs (verified
 * under the parallel-binding envs) or the body is unchanged and exactly one binding RHS differs.
 */
export function xaoVstepLet(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  const b1 = head(tail(from));
  const b2 = head(tail(to_2));
  const body1 = tail(tail(from));
  const body2 = tail(tail(to_2));
  if (al_equal(b1, b2)) {
    if ((!(al_truthy(xaoProperListP(b1)) && al_truthy(xaoValidLetBindsWithP(b1, null, tctx))))) {
      return null;
    } else {
      const muts = xaoCollectSetqVarsList(body1, xaoBindsRhsSetqSyms(b1, null));
      const iv0 = xaoIntvarsDelMutSyms(muts, intVars);
      const [bsh, biv0] = xaoLetUpdateEnvsCtx(b1, shadow, iv0, shadow, iv0, tctx);
      const biv = xaoIntvarsDelMutSyms(muts, biv0);
      const d = xaoFindSingleDiffPrefix(body1, body2, biv, null);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, bsh, al_at(rec, 2n), tctx);
          })()
          : null
      );
    }
  } else if (al_equal(body1, body2)) {
    if ((!(al_truthy(xaoProperListP(b1)) && al_truthy(xaoValidLetBindsWithP(b1, null, tctx))))) {
      return null;
    } else {
      const muts = xaoCollectSetqVarsList(body1, xaoBindsRhsSetqSyms(b1, null));
      const iv0 = xaoIntvarsDelMutSyms(muts, intVars);
      const d = xaoFindSingleBindDiffIv(b1, b2, iv0, null);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, shadow, al_at(rec, 2n), tctx);
          })()
          : null
      );
    }
  } else {
    return null;
  }
}

/**
 * Congruence step under let*: one body form differs under the final sequential envs, or exactly one
 * binding RHS differs under the envs of the bindings before it.
 */
export function xaoVstepLetstar(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  const b1 = head(tail(from));
  const b2 = head(tail(to_2));
  const body1 = tail(tail(from));
  const body2 = tail(tail(to_2));
  if (al_equal(b1, b2)) {
    if ((!(al_truthy(xaoProperListP(b1)) && al_truthy(xaoValidLetBindsWithP(b1, null, tctx))))) {
      return null;
    } else {
      const muts = xaoCollectSetqVarsList(body1, xaoBindsRhsSetqSyms(b1, null));
      const iv0 = xaoIntvarsDelMutSyms(muts, intVars);
      const [bsh, biv] = xaoLetstarFinalEnvsCtx(b1, shadow, iv0, muts, tctx);
      const d = xaoFindSingleDiffPrefix(body1, body2, biv, null);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, bsh, al_at(rec, 2n), tctx);
          })()
          : null
      );
    }
  } else if (al_equal(body1, body2)) {
    if ((!(al_truthy(xaoProperListP(b1)) && al_truthy(xaoValidLetBindsWithP(b1, null, tctx))))) {
      return null;
    } else {
      const muts = xaoCollectSetqVarsList(body1, xaoBindsRhsSetqSyms(b1, null));
      const iv0 = xaoIntvarsDelMutSyms(muts, intVars);
      const d = xaoFindLetstarBindDiffCtx(b1, b2, shadow, iv0, muts, null, tctx);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, al_at(rec, 2n), al_at(rec, 3n), tctx);
          })()
          : null
      );
    }
  } else {
    return null;
  }
}

/**
 * Congruence step under lambda: params and return prefix must match, and one body form differs under the
 * param-shadowed envs.
 */
export function xaoVstepLambda(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  if ((!((xaoProperListLen(from) >= 3n) && al_truthy(xaoListLenEq(from, xaoProperListLen(to_2)))))) {
    return null;
  } else {
    const [ok1, ps1, rpre1, body1] = xaoSplitLambdaPartsWith(from, tctx);
    const [ok2, ps2, rpre2, body2] = xaoSplitLambdaPartsWith(to_2, tctx);
    if ((!(al_truthy(ok1) && al_truthy(ok2) && al_equal(ps1, ps2) && al_equal(rpre1, rpre2)))) {
      return null;
    } else {
      const psh = xaoShadowAddParams(ps1, shadow);
      const muts = xaoCollectSetqVarsList(body1, null);
      const piv = xaoIntvarsDelMutSyms(muts, xaoIntvarsUpdateBinderParamsAl(ps1, intVars, xaoTctxCallerAliases(tctx)));
      const d = xaoFindSingleDiffPrefix(body1, body2, piv, null);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, psh, al_at(rec, 2n), tctx);
          })()
          : null
      );
    }
  }
}

/**
 * Congruence step under mv-let/bind: identical valid binders, then either the RHS differs or one body form
 * differs under the binder-shadowed envs.
 */
export function xaoVstepMvBind(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  if ((!((xaoProperListLen(from) >= 4n) &&
    al_truthy(xaoListLenEq(from, xaoProperListLen(to_2))) &&
    al_equal(head(tail(from)), head(tail(to_2))) &&
    al_truthy(xaoProperListP(head(tail(from)))) &&
    al_truthy(xaoValidTypedBindersWithP(head(tail(from)), tctx))))) {
    return null;
  } else {
    const rhs1 = nth(2n, from);
    const rhs2 = nth(2n, to_2);
    const body1 = tail(tail(tail(from)));
    const body2 = tail(tail(tail(to_2)));
    if (al_equal(body1, body2)) {
      return xaoVerifyOneStepCtxEff(rhs1, rhs2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if (al_equal(rhs1, rhs2)) {
      const bsh = xaoShadowAddParams(head(tail(from)), shadow);
      const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(rhs1, null), intVars);
      const biv = xaoBindUpdateMvIntvars(head(tail(from)), rhs1, shadow, intVars, iv0, tctx);
      const d = xaoFindSingleDiffPrefix(body1, body2, biv, null);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, bsh, al_at(rec, 2n), tctx);
          })()
          : null
      );
    } else {
      return null;
    }
  }
}

/**
 * Congruence step under case: either the scrutinee differs, or one clause with the same keys differs in
 * exactly one body form.
 */
export function xaoVstepCase(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  const s1 = head(tail(from));
  const s2 = head(tail(to_2));
  const cs1 = tail(tail(from));
  const cs2 = tail(tail(to_2));
  if (al_equal(cs1, cs2)) {
    return xaoVerifyOneStepCtxEff(s1, s2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
  } else if (al_equal(s1, s2)) {
    const d = xaoFindSingleDiffLoop(cs1, cs2, null);
    if ((d === null)) {
      return null;
    } else {
      const c1 = head(tail(d));
      const c2 = tail(tail(d));
      if ((!(pairp(c1) &&
        pairp(c2) &&
        al_truthy(xaoProperListP(c1)) &&
        al_truthy(xaoProperListP(c2)) &&
        pairp(tail(c1)) &&
        pairp(tail(c2)) &&
        al_equal(head(c1), head(c2))))) {
        return null;
      } else {
        const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVars(s1, null), intVars);
        const db = xaoFindSingleDiffPrefix(tail(c1), tail(c2), iv0, null);
        return (
          (!(db === null))
            ? (() => {
              const rec = tail(db);
              return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, shadow, al_at(rec, 2n), tctx);
            })()
            : null
        );
      }
    }
  } else {
    return null;
  }
}

/**
 * Congruence step under match/recv-match: the scrutinee differs, an :after clause differs in its timeout or
 * body, or one same-pattern clause body differs under its pattern-bound envs (a :when guard never changes).
 */
export function xaoVstepMatch(hd: unknown, from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  const isM = al_eq(hd, sym("match"));
  const s1 = (al_truthy(isM) ? head(tail(from)) : null);
  const s2 = (al_truthy(isM) ? head(tail(to_2)) : null);
  const cs1 = (al_truthy(isM) ? tail(tail(from)) : tail(from));
  const cs2 = (al_truthy(isM) ? tail(tail(to_2)) : tail(to_2));
  if ((al_truthy(isM) && al_equal(cs1, cs2))) {
    return xaoVerifyOneStepCtxEff(s1, s2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
  } else if (((!al_truthy(isM)) || al_equal(s1, s2))) {
    const d = xaoFindSingleDiffLoop(cs1, cs2, null);
    if ((d === null)) {
      return null;
    } else {
      const c1 = head(tail(d));
      const c2 = tail(tail(d));
      if ((!(pairp(c1) &&
        pairp(c2) &&
        al_truthy(xaoProperListP(c1)) &&
        al_truthy(xaoProperListP(c2)) &&
        pairp(tail(c1)) &&
        pairp(tail(c2))))) {
        return null;
      } else if (((!al_truthy(isM)) &&
        pairp(head(c1)) &&
        pairp(head(c2)) &&
        symbolp(head(head(c1))) &&
        al_equal(stringDowncase(al_str(head(head(c1)))), ":after") &&
        al_equal(head(head(c1)), head(head(c2))))) {
        const a1 = head(c1);
        const a2 = head(c2);
        if ((al_equal(tail(c1), tail(c2)) &&
          pairp(tail(a1)) &&
          pairp(tail(a2)) &&
          al_equal(tail(tail(a1)), tail(tail(a2))))) {
          return xaoVerifyOneStepCtxEff(head(tail(a1)), head(tail(a2)), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
        } else if (al_equal(a1, a2)) {
          const iv0 = xaoIntvarsDelMutSyms(xaoCollectSetqVarsList(tail(a1), null), intVars);
          const db = xaoFindSingleDiffPrefix(tail(c1), tail(c2), iv0, null);
          return (
            (!(db === null))
              ? (() => {
                const rec = tail(db);
                return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, shadow, al_at(rec, 2n), tctx);
              })()
              : null
          );
        } else {
          return null;
        }
      } else if ((!(al_equal(head(c1), head(c2))))) {
        return (
          al_equal(tail(c1), tail(c2))
            ? (() => {
              const iv0 = (al_truthy(isM) ? xaoIntvarsDelMutSyms(xaoCollectSetqVars(s1, null), intVars) : intVars);
              return xaoT18VstepPat(head(c1), head(c2), ruleName, dir, lawMap, impureFns, shadow, iv0, tctx);
            })()
            : null
        );
      } else {
        const pvars = xaoCollectMatchPatVars(head(c1), null);
        const csh = xaoShadowAddSyms(pvars, shadow);
        const scrutNi = ((!al_truthy(isM)) ? true : xaoExprMayBeNonIntCtxP(s1, shadow, intVars, tctx));
        const iv0 = (al_truthy(isM) ? xaoIntvarsDelMutSyms(xaoCollectSetqVars(s1, null), intVars) : intVars);
        const scrutK = (al_truthy(isM) ? xaoScrutineePvarKindCtx(s1, scrutNi, shadow, intVars, tctx) : sym("num"));
        const civ = xaoMatchClauseIv(head(c1), (al_truthy(isM) ? s1 : null), scrutK, shadow, iv0, tctx);
        const db = xaoFindSingleDiffPrefix(tail(c1), tail(c2), civ, null);
        return (
          (!(db === null))
            ? (
              (!(pairp(al_at(tail(db), 0n)) &&
                symbolp(head(al_at(tail(db), 0n))) &&
                al_equal(stringDowncase(al_str(head(al_at(tail(db), 0n)))), ":when")))
                ? (() => {
                  const rec = tail(db);
                  return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, csh, al_at(rec, 2n), tctx);
                })()
                : null
            )
            : null
        );
      }
    }
  } else {
    return null;
  }
}

/**
 * Congruence step under cond: exactly one same-length clause differs in one position, never in an else/t
 * test.
 */
export function xaoVstepCond(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  const d = xaoFindSingleDiffPrefix(tail(from), tail(to_2), intVars, null);
  if ((d === null)) {
    return null;
  } else {
    const drec = tail(d);
    const c1 = al_at(drec, 0n);
    const c2 = al_at(drec, 1n);
    const iv0 = al_at(drec, 2n);
    if ((!(pairp(c1) &&
      pairp(c2) &&
      al_truthy(xaoProperListP(c1)) &&
      al_truthy(xaoProperListP(c2)) &&
      al_truthy(xaoListLenEq(c1, xaoProperListLen(c2)))))) {
      return null;
    } else {
      const dc = xaoFindSingleDiffPrefix(c1, c2, iv0, null);
      if ((dc === null)) {
        return null;
      } else {
        const crec = tail(dc);
        if ((al_equal(al_at(crec, 0n), head(c1)) && (al_eq(head(c1), sym("else")) || al_eq(head(c1), true)))) {
          return null;
        } else {
          return xaoVerifyOneStepCtxEff(al_at(crec, 0n), al_at(crec, 1n), ruleName, dir, lawMap, impureFns, shadow, al_at(crec, 2n), tctx);
        }
      }
    }
  }
}

/** Zero-trust congruence step verifier locating the single rewritten subterm across scoping, control forms, and effect/alias context `tctx`. */
export function xaoVerifyOneStepCtxEff(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, tctx: unknown): unknown {
  if (al_equal(from, to_2)) {
    return null;
  } else if (al_truthy(xaoVerifyRootStepKCtx(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, null, tctx))) {
    return true;
  } else if ((!(pairp(from) &&
    pairp(to_2) &&
    al_truthy(xaoProperListP(from)) &&
    al_truthy(xaoProperListP(to_2)) &&
    symbolp(head(from)) &&
    al_eq(head(from), head(to_2))))) {
    return null;
  } else {
    const hd = head(from);
    if (al_eq(hd, sym("quote"))) {
      return null;
    } else if (al_eq(hd, sym("defvar"))) {
      return null;
    } else if (al_eq(hd, sym("->>"))) {
      return null;
    } else if ((al_eq(hd, sym("future")) &&
      al_truthy(xaoListLenEq(from, 2n)) &&
      al_truthy(xaoListLenEq(to_2, 2n)))) {
      return xaoVerifyOneStepCtxEff(head(tail(from)), head(tail(to_2)), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) &&
      (xaoProperListLen(from) >= 3n) &&
      al_truthy(xaoListLenEq(from, xaoProperListLen(to_2))))) {
      return xaoVstepLet(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if ((al_eq(hd, sym("let*")) &&
      (xaoProperListLen(from) >= 3n) &&
      al_truthy(xaoListLenEq(from, xaoProperListLen(to_2))))) {
      return xaoVstepLetstar(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if (al_eq(hd, sym("lambda"))) {
      return xaoVstepLambda(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind")))) {
      return xaoVstepMvBind(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if ((al_eq(hd, sym("case")) &&
      (xaoProperListLen(from) >= 2n) &&
      al_truthy(xaoListLenEq(from, xaoProperListLen(to_2))))) {
      return xaoVstepCase(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if (((al_eq(hd, sym("match")) || al_eq(hd, sym("recv-match"))) &&
      (xaoProperListLen(from) >= (al_eq(hd, sym("match")) ? 2n : 1n)) &&
      al_truthy(xaoListLenEq(from, xaoProperListLen(to_2))))) {
      return xaoVstepMatch(hd, from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if ((al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some")))) {
      return xaoT18VstepSome(hd, from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if ((al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match")))) {
      return xaoT18VstepIfmatch(hd, from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if ((al_eq(hd, sym("cond")) && al_truthy(xaoListLenEq(from, xaoProperListLen(to_2))))) {
      return xaoVstepCond(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else if (al_eq(hd, sym("while"))) {
      const ivW = xaoIntvarsDelMutSyms(xaoCollectSetqVarsList(tail(from), null), intVars);
      const d = xaoFindSingleDiffLoop(tail(from), tail(to_2), null);
      return (
        (!(d === null))
          ? xaoVerifyOneStepCtxEff(head(tail(d)), tail(tail(d)), ruleName, dir, lawMap, impureFns, shadow, ivW, tctx)
          : null
      );
    } else if ((al_eq(hd, sym("setq")) &&
      al_truthy(xaoListLenEq(from, 3n)) &&
      al_truthy(xaoListLenEq(to_2, 3n)) &&
      al_equal(head(tail(from)), head(tail(to_2))))) {
      return xaoVerifyOneStepCtxEff(nth(2n, from), nth(2n, to_2), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx);
    } else {
      const d = xaoFindSingleDiffPrefix(tail(from), tail(to_2), intVars, null);
      return (
        (!(d === null))
          ? (() => {
            const rec = tail(d);
            return xaoVerifyOneStepCtxEff(al_at(rec, 0n), al_at(rec, 1n), ruleName, dir, lawMap, impureFns, shadow, al_at(rec, 2n), tctx);
          })()
          : null
      );
    }
  }
}

/** Zero-trust congruence step verifier without extra effect/alias context. */
export function xaoVerifyOneStepCtx(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown): unknown {
  return xaoVerifyOneStepCtxEff(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, null);
}

/** Verify a single equational rewrite step under empty lexical shadow and type environments. */
export function xaoVerifyOneStep(from: unknown, to_2: unknown, ruleName: unknown, dir: unknown, lawMap: unknown, impureFns: unknown): unknown {
  return xaoVerifyOneStepCtxEff(from, to_2, ruleName, dir, lawMap, impureFns, new Map(), new Map(), null);
}

/** Replay and verify a sequential chain of proof steps from source expression to target expression. */
export function xaoVerifyChainLoop(cur: unknown, target: unknown, steps: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown): unknown {
  return xaoVerifyChainLoopKCtx(cur, target, steps, lawMap, impureFns, shadow, intVars, null, null);
}

/** Chain verifier for a def body root of declared class `k` under effect/alias context `tctx`. */
export function xaoVerifyChainLoopKCtx(cur: unknown, target: unknown, steps: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, k: unknown, tctx: unknown): unknown {
  if ((steps === null)) {
    return al_equal(cur, target);
  } else {
    const st = head(steps);
    const sfrom = nth(0n, st);
    const sto = nth(1n, st);
    const srule = nth(2n, st);
    const sdir = nth(3n, st);
    if ((!(al_equal(cur, sfrom)))) {
      return null;
    } else if ((!(al_truthy(xaoVerifyOneStepCtxEff(sfrom, sto, srule, sdir, lawMap, impureFns, shadow, intVars, tctx)) ||
      ((!(k === null)) &&
        al_truthy(xaoVerifyRootStepKCtx(sfrom, sto, srule, sdir, lawMap, impureFns, shadow, intVars, k, tctx)))))) {
      return null;
    } else {
      return xaoVerifyChainLoopKCtx(sto, target, tail(steps), lawMap, impureFns, shadow, intVars, k, tctx);
    }
  }
}

/** Chain verifier for a def body root of declared class k without extra effect/alias context. */
export function xaoVerifyChainLoopK(cur: unknown, target: unknown, steps: unknown, lawMap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, k: unknown): unknown {
  return xaoVerifyChainLoopKCtx(cur, target, steps, lawMap, impureFns, shadow, intVars, k, null);
}

/** Independently verify an entire e-graph proof certificate under a lexical shadow and type context. */
export function xaoVerifyRewriteCtx(origExpr: unknown, optExpr: unknown, proofSteps: unknown, laws: unknown, impureFns: unknown, shadow: unknown, intVars: unknown): unknown {
  if ((proofSteps === null)) {
    return al_equal(origExpr, optExpr);
  } else {
    const lawMap = xaoBuildLawMap(laws);
    return xaoVerifyChainLoop(origExpr, optExpr, proofSteps, lawMap, impureFns, shadow, intVars);
  }
}

/** Independently verify an equational proof certificate with an interprocedural impure-function map. */
export function xaoVerifyRewriteWith(origExpr: unknown, optExpr: unknown, proofSteps: unknown, laws: unknown, impureFns: unknown): unknown {
  return xaoVerifyRewriteCtx(origExpr, optExpr, proofSteps, laws, impureFns, new Map(), new Map());
}

/** Independently verify an equational proof certificate under default empty environments. */
export function xaoVerifyRewrite(origExpr: unknown, optExpr: unknown, proofSteps: unknown, laws: unknown): unknown {
  return xaoVerifyRewriteCtx(origExpr, optExpr, proofSteps, laws, null, new Map(), new Map());
}

/**
 * Independently re-check a literal-get rewrite of one expression (`o` rewritten to `n`) by a parallel walk: equal
 * subtrees pass, a node the law fires on must map to the rewrite of its selected value, opaque forms must be
 * untouched, and every other node must keep its head and arity with each subform re-checked under the binders it
 * sees. Any mismatch rejects the whole rewrite of the def.
 */
export function xaoLitgetVerify(o: unknown, n: unknown, shadow: unknown, intVars: unknown, impureFns: unknown): boolean {
  if (al_equal(o, n)) {
    return true;
  } else if ((!(pairp(o) && al_truthy(xaoProperListP(o))))) {
    return null;
  } else if (al_truthy(xaoT15LgOpaqueHeadP(head(o)))) {
    return null;
  } else {
    const v = (symbolp(head(o)) ? xaoT15LitgetStep(o, shadow, intVars, impureFns) : sym("none"));
    if ((!(al_eq(v, sym("none"))))) {
      return xaoLitgetVerify(v, n, shadow, intVars, impureFns);
    } else {
      return (
        pairp(n)
          ? (
            al_truthy(xaoProperListP(n))
              ? (
                al_equal(head(o), head(n))
                  ? (
                    (xaoProperListLen(o) === xaoProperListLen(n))
                      ? xaoLitgetVerifyList(tail(o), tail(n), xaoT15FormShadow(o, shadow), xaoT15FormIv(o, intVars), impureFns)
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
}

/** Pairwise xao-litget-verify over two equal-length lists of forms. */
export function xaoLitgetVerifyList(os: unknown, ns: unknown, shadow: unknown, intVars: unknown, impureFns: unknown): boolean {
  if (((os === null) && (ns === null))) {
    return true;
  } else if ((!(pairp(os) && pairp(ns)))) {
    return null;
  } else if (al_truthy(xaoLitgetVerify(head(os), head(ns), shadow, intVars, impureFns))) {
    return xaoLitgetVerifyList(tail(os), tail(ns), shadow, intVars, impureFns);
  } else {
    return null;
  }
}

