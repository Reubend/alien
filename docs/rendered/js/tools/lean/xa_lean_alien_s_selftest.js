// [Alien pure view (js) | 22 fns, 0 structs | 5 effectful]
// effects: sys-exec=6
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Helper that parses `src` via canonical try-parse-lisp and runs Typed Alien-S analysis + emission. */
/** @param {string} src @param {ReadonlyMap<string, unknown>} cfg @returns {XalRespair} */
function xalAsTranslateStr(src, cfg) {
  const pr = tryParseLisp(src);
  if ((!(al_eq(al_at(pr, 0n), sym("ok"))))) {
    return cons(null, ("parse error: " + al_str(al_at(pr, 1n))));
  } else {
    return xalLetOk((amod(xalAsAnalyzeModule(al_at(pr, 1n), cfg)))(), cons(true, xalAsEmitModule(amod, cfg)));
  }
}

/** Helper that verifies every `(src cfg expected-substr)` case in a negative list fails closed. */
// local
/** @param {readonly (readonly unknown[])[]} cases @param {bigint} idx @returns {XalRespair} */
function xalAsCheckNegCases(cases, idx) {
  if ((cases === null)) {
    return cons(true, idx);
  } else {
    const c = head(cases);
    const src = nth(0n, c);
    const cfg = nth(1n, c);
    const want = nth(2n, c);
    const r = xalAsTranslateStr(src, cfg);
    if (al_truthy(head(r))) {
      return cons(null, ("case " + al_str(idx) + " unexpectedly succeeded: " + src));
    } else if (((al_len(want) > 0n) && (!(al_truthy(xalStrContainsP(tail(r), want)))))) {
      return cons(null, ("case " + al_str(idx) + " wrong error '" + tail(r) + "' (expected '" + want + "')"));
    } else {
      return xalAsCheckNegCases(tail(cases), al_wrap((idx + 1n)));
    }
  }
}

/** Builds negative validation cases part 1: syntax, ABI, DAG, aliasing, ISR, name collisions, keywords, L4 dead-leaf. */
// local
/** @returns {readonly (readonly unknown[])[]} */
function xalAsNegMatrixA() {
  const d = new Map();
  const st = mapPut(new Map(), "standalone-leaves", true);
  const rk = mapPut(new Map(), "roots", ["keep"]);
  return [
    ["(def rt_bad ((x i64)) -> i64 (return x))", d, "reserved leaf name"],
    ["(def main () -> i64 (return 0))", d, "reserved leaf name"],
    ["(def xa_bad () -> i64 (return 0))", d, "reserved leaf name"],
    [
      "(def foo-bar () -> i64 (return 1)) (def foo_bar () -> i64 (return 2))",
      d,
      "emitted Lean definition collision"
    ],
    ["(def end () -> i64 (return 0))", d, "Lean keyword"],
    ["(def none () -> i64 (return 0))", d, "Lean keyword"],
    ["(def match () -> i64 (return 0))", d, "Lean keyword"],
    ["(def oracle () -> i64 (return 0))", d, "AlienSModel prelude symbol"],
    ["(def io () -> i64 (return 0))", d, "AlienSModel prelude symbol"],
    ["(def fuel () -> i64 (return 0))", d, "collides with"],
    [
      "(def too_many ((a i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64)) -> i64 (return a))",
      d,
      "6 flattened ABI"
    ],
    [
      "(def too_many_sl ((a (slice u8)) (b (slice u8)) (c (slice u8)) (d i64)) -> i64 (return d))",
      d,
      "6 flattened ABI"
    ],
    [
      "(struct-layout S (a u8)) (def f () -> i64 (return (sizeof S)))",
      st,
      "not allowed in --standalone-leaves"
    ],
    [
      "(def a () -> i64 (return 1)) (def b () -> i64 (return (call-leaf a)))",
      st,
      "not allowed in --standalone-leaves"
    ],
    ["(def a () -> i64 (return (call-leaf a)))", d, "recursive call-leaf cycle"],
    [
      "(def a () -> i64 (return (call-leaf b))) (def b () -> i64 (return (call-leaf a)))",
      d,
      "recursive call-leaf cycle"
    ],
    [
      "(def cal ((a (slice u8 mut)) (b (slice u8 mut))) -> i64 (put! a 0 1) (put! b 0 2) (return 0)) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
      d,
      "same slice twice"
    ],
    [
      "(def cal ((a (slice u8 mut)) (b (slice u8))) -> i64 (put! a 0 1) (return (at b 0))) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
      d,
      "same slice twice"
    ],
    [
      "(def cal ((a (slice u8 mut))) -> i64 (put! a 0 1) (return 0)) (def top ((s (slice u8))) -> i64 (return (call-leaf cal s)))",
      d,
      "(slice u8 mut)"
    ],
    ["(def f ((x i64)) -> i64 (attrs isr) (return (popcnt x)))", d, "popcnt is not ISR-safe"],
    [
      "(def norm () -> i64 (return 1)) (def irq () -> i64 (attrs isr) (return (call-leaf norm)))",
      d,
      "ISR leaf cannot call non-ISR"
    ],
    ["(def fall ((x i64)) -> i64 (if (= x 0) (return 1)))", d, "missing return"],
    ["(def wfall ((x i64)) -> i64 (while (< x 10) (return 1)))", d, "missing return"],
    [
      "(def keep () -> i64 (return 1)) (def dead_bad ((x i64)) -> i64 (if (= x 0) (return 1)))",
      rk,
      "missing return"
    ],
    ["(def f () -> i64 (break) (return 0))", d, "break outside while"],
    ["(def f ((s (slice u8))) -> i64 (return (at-unchecked s 0)))", d, "at-unchecked fails closed"],
    ["(def f ((s (slice u8))) -> i64 (put! s 0 1) (return 0))", d, "(slice u8 mut)"],
    ["(def f ((x i64)) -> i64 (let ((a i64 1) (a i64 2)) (return a)))", d, "duplicate let binding"],
    ["(def f ((x i64)) -> i64 (let ((a i64 1) . 2) (return a)))", d, "unsupported statement let"],
    ["(def f ((x i64)) -> i64 (let* ((a i64 1) . 2) (return a)))", d, "unsupported statement let*"],
    ["(def f ((x i64)) -> i64 (let 123 (return x)))", d, "unsupported statement let"],
    ["(def f ((x i64)) -> i64 (return 1.5))", d, "f64"]
  ];
}

/** Builds negative validation cases part 2: mixed RAM+MMIO slices (direct & transitive, incl. at-unchecked) and ISA/sysreg gating. */
// local
/** @returns {readonly (readonly unknown[])[]} */
function xalAsNegMatrixB() {
  const d = new Map();
  const u = mapPut(new Map(), "model-unchecked", true);
  const a64 = mapPut(new Map(), "isa-oracle", "aarch64");
  const x64 = mapPut(new Map(), "isa-oracle", "x86-64");
  const ram = mapPut(new Map(), "mmio-model", "ram");
  return [
    [
      "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
      d,
      "both RAM and MMIO"
    ],
    [
      "(def f ((s (slice u8))) -> i64 (return (+ (at-unchecked s 0) (mmio-load-u32 s 0))))",
      u,
      "both RAM and MMIO"
    ],
    [
      "(def r ((s (slice u8))) -> i64 (return (at s 0))) (def m ((s (slice u8))) -> i64 (return (mmio-load-u32 s 0))) (def both ((s (slice u8))) -> i64 (return (+ (call-leaf r s) (call-leaf m s))))",
      d,
      "both RAM and MMIO"
    ],
    [
      "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
      ram,
      "both RAM and MMIO"
    ],
    ["(def f () -> i64 (return (x64-rdtsc)))", d, "requires --isa-oracle"],
    ["(def f () -> i64 (return (a64-mrs MPIDR_EL1)))", d, "requires --isa-oracle"],
    ["(def f () -> i64 (return (x64-rdtsc)))", a64, "does not match --isa-oracle"],
    ["(def f () -> i64 (a64-isb) (return 0))", x64, "does not match --isa-oracle"],
    ["(def f () -> i64 (x64-hlt) (return 0))", x64, "excluded in v1"],
    ["(def f () -> i64 (a64-wfi) (return 0))", a64, "excluded in v1"],
    ["(def f ((a i64)) -> i64 (a64-dc-ivac a) (return 0))", a64, "excluded in v1"],
    [
      "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-hvc0 0 0 0 0) (return r0)))",
      a64,
      "excluded in v1"
    ],
    [
      "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-smc0 0 0 0 0) (return r0)))",
      a64,
      "excluded in v1"
    ],
    ["(def f () -> i64 (return (a64-mrs UNKNOWN_REG)))", a64, "disallowed or unknown"],
    ["(def f () -> i64 (return (a64-mrs ICC_EOIR1_EL1)))", a64, "cannot read write-only"],
    ["(def f () -> i64 (a64-msr! MPIDR_EL1 0) (return 0))", a64, "cannot write read-only"]
  ];
}

/** Builds a depth-`n` quoted-def append chain `(def d0 () (append (d1))) ...` to test strict depth < 16. */
// local
/** @param {bigint} i @param {bigint} n @param {readonly string[]} acc @returns {string} */
function xalAsMkDepthChain(i, n, acc) {
  if ((i === n)) {
    return bytesConcat(reverse(cons(("(def d" + al_str(n) + " () '((def ok () -> i64 (return 0))))"), acc)));
  } else {
    return xalAsMkDepthChain(al_wrap((i + 1n)), n, cons(("(def d" + al_str(i) + " () (append (d" + al_str(al_wrap((i + 1n))) + "))) "), acc));
  }
}

/** Builds a 13-level doubling diamond `(append (b_{i+1}) (b_{i+1}))` yielding 8192 forms (> 4096 cap) to test blowup protection. */
// local
/** @param {bigint} i @param {bigint} n @param {readonly string[]} acc @returns {string} */
function xalAsMkDiamond(i, n, acc) {
  if ((i === n)) {
    return bytesConcat(reverse(cons(("(def b" + al_str(n) + " () '((def ok () -> i64 (return 0))))"), acc)));
  } else {
    const nx = al_str(al_wrap((i + 1n)));
    return xalAsMkDiamond(al_wrap((i + 1n)), n, cons(("(def b" + al_str(i) + " () (append (b" + nx + ") (b" + nx + "))) "), acc));
  }
}

/** Tests closed syntactic `--quoted-def` shapes: quote, append, standalone-leaves, cycles, depth >= 16, >4096 diamond blowup. */
// local
/** @returns {XalRespair} */
function xalAsStQuotedDefs() {
  const goodSrc = "(def a () '((def fa () -> i64 (return 1)))) (def b () '((def fb () -> i64 (return 2)))) (def ab () (append (a) (b)))";
  const ext1 = xalAsExtractQuotedDefs(al_at(tryParseLisp(goodSrc), 1n), ["ab"], null);
  const stSrc = "(def rt1 () (xa-air-rt-s-expand '(def rt_ok () -> i64 (return 7))))";
  const pr2 = tryParseLisp(stSrc);
  const extStBad = xalAsExtractQuotedDefs(al_at(pr2, 1n), ["rt1"], null);
  const extStOk = xalAsExtractQuotedDefs(al_at(pr2, 1n), ["rt1"], true);
  const cycSrc = "(def c1 () (append (c2))) (def c2 () (append (c1)))";
  const extCyc = xalAsExtractQuotedDefs(al_at(tryParseLisp(cycSrc), 1n), ["c1"], null);
  const dynSrc = "(def d1 () (list 1 2))";
  const extDyn = xalAsExtractQuotedDefs(al_at(tryParseLisp(dynSrc), 1n), ["d1"], null);
  const dupSrc = "(def x () '()) (def x () '())";
  const extDup = xalAsExtractQuotedDefs(al_at(tryParseLisp(dupSrc), 1n), ["x"], null);
  const argSrc = "(def g (x) '())";
  const extArg = xalAsExtractQuotedDefs(al_at(tryParseLisp(argSrc), 1n), ["g"], null);
  const extD16 = xalAsExtractQuotedDefs(al_at(tryParseLisp(xalAsMkDepthChain(0n, 16n, null)), 1n), ["d0"], null);
  const extDia = xalAsExtractQuotedDefs(al_at(tryParseLisp(xalAsMkDiamond(0n, 13n, null)), 1n), ["b0"], null);
  if (((head(ext1) === null) || (!(xalProperListLen(tail(ext1)) === 2n)))) {
    return cons(null, "quoted-def append extraction failed");
  } else if (al_truthy(head(extStBad))) {
    return cons(null, "xa-air-rt-s-expand should fail without --standalone-leaves");
  } else if (((head(extStOk) === null) || (!(xalProperListLen(tail(extStOk)) === 1n)))) {
    return cons(null, "xa-air-rt-s-expand should succeed with --standalone-leaves");
  } else if ((al_truthy(head(extCyc)) || (!(al_truthy(xalStrContainsP(tail(extCyc), "cycle")))))) {
    return cons(null, "quoted-def cycle was not rejected");
  } else if (al_truthy(head(extDyn))) {
    return cons(null, "dynamic quoted-def body was not rejected");
  } else if (al_truthy(head(extDup))) {
    return cons(null, "duplicate quoted-def name was not rejected");
  } else if (al_truthy(head(extArg))) {
    return cons(null, "non-zero-arity quoted-def was not rejected");
  } else if ((al_truthy(head(extD16)) || (!(al_truthy(xalStrContainsP(tail(extD16), "depth")))))) {
    return cons(null, "quoted-def depth 16 was not rejected");
  } else if ((al_truthy(head(extDia)) || (!(al_truthy(xalStrContainsP(tail(extDia), "4096")))))) {
    return cons(null, "quoted-def >4096 diamond blowup was not rejected");
  } else {
    return cons(true, "9 quoted-def checks ok (incl. depth=16 & 4096 diamond cap)");
  }
}

/** Trims leading and trailing ASCII spaces/CR/tabs from a string slice. */
// local
/** @param {string} s @returns {string} */
function xalAsTrimSpaces(s) {
  const n = al_len(s);
  const lo = xalAsSkipWsL(s, 0n, n);
  const hi = xalAsSkipWsR(s, lo, n);
  return al_sub(s, lo, hi);
}

/** Finds the first non-whitespace index in `s` starting at `i`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xalAsSkipWsL(s, i, n) {
  if (((i >= n) || (!((al_at(s, i) === 32n) || (al_at(s, i) === 9n) || (al_at(s, i) === 13n))))) {
    return i;
  } else {
    return xalAsSkipWsL(s, al_wrap((i + 1n)), n);
  }
}

/** Finds one past the last non-whitespace index in `s[lo..hi)`. */
// local
/** @param {string} s @param {bigint} lo @param {bigint} hi @returns {bigint} */
function xalAsSkipWsR(s, lo, hi) {
  if (((hi <= lo) ||
    (!((al_at(s, al_wrap((hi - 1n))) === 32n) ||
      (al_at(s, al_wrap((hi - 1n))) === 9n) ||
      (al_at(s, al_wrap((hi - 1n))) === 13n))))) {
    return hi;
  } else {
    return xalAsSkipWsR(s, lo, al_wrap((hi - 1n)));
  }
}

/** Checks that every comma-separated axiom token inside `[...]` is strictly in `{propext, Classical.choice, Quot.sound}`. */
// local
/** @param {readonly string[]} toks @returns {boolean} */
function xalAsCheckAxList(toks) {
  if ((toks === null)) {
    return true;
  } else {
    const ax = xalAsTrimSpaces(head(toks));
    if ((al_equal(ax, "propext") || al_equal(ax, "Classical.choice") || al_equal(ax, "Quot.sound"))) {
      return xalAsCheckAxList(tail(toks));
    } else {
      return null;
    }
  }
}

/** Splits string `s` at byte `sep` into a list of substrings. */
// local
/** @param {string} s @param {bigint} sep @param {bigint} i @param {bigint} start @param {readonly string[]} acc @returns {readonly string[]} */
function xalAsSplitByte(s, sep, i, start, acc) {
  if ((i >= al_len(s))) {
    return reverse(cons(al_sub(s, start, al_len(s)), acc));
  } else if ((al_at(s, i) === sep)) {
    return xalAsSplitByte(s, sep, al_wrap((i + 1n)), al_wrap((i + 1n)), cons(al_sub(s, start, i), acc));
  } else {
    return xalAsSplitByte(s, sep, al_wrap((i + 1n)), start, acc);
  }
}

/** Audits every non-empty `#print axioms` output line, rejecting any unexpected axiom or non-axiom output. */
// local
/** @param {readonly string[]} lines @param {bigint} cnt @returns {bigint} */
function xalAsAuditAxLines(lines, cnt) {
  if ((lines === null)) {
    return cnt;
  } else {
    const ln = xalAsTrimSpaces(head(lines));
    if ((al_len(ln) === 0n)) {
      return xalAsAuditAxLines(tail(lines), cnt);
    } else if (al_truthy(xalStrContainsP(ln, " does not depend on any axioms"))) {
      return xalAsAuditAxLines(tail(lines), al_wrap((cnt + 1n)));
    } else if (al_truthy(xalStrContainsP(ln, " depends on axioms: ["))) {
      const lb = bytesFindByte(ln, 0n, 91n);
      const rb = bytesFindByte(ln, 0n, 93n);
      if (((lb < 0n) || (rb <= lb) || (!(al_wrap((rb + 1n)) === al_len(ln))))) {
        return -1n;
      } else {
        const inner = al_sub(ln, al_wrap((lb + 1n)), rb);
        const toks = xalAsSplitByte(inner, 44n, 0n, 0n, null);
        if (al_truthy(xalAsCheckAxList(toks))) {
          return xalAsAuditAxLines(tail(lines), al_wrap((cnt + 1n)));
        } else {
          return -1n;
        }
      }
    } else {
      return -1n;
    }
  }
}

/** Strictly verifies Lean `#print axioms` output: empty stderr, >= `min-reports` reports, only standard Lean 4 axioms. */
/** @param {string} out @param {string} err @param {bigint} minReports @returns {boolean} */
function xalAsAxiomsStrictP(out, err, minReports) {
  if (((al_len(err) > 0n) || al_truthy(xalStrContainsP(out, "sorry")))) {
    return null;
  } else {
    const cnt = xalAsAuditAxLines(xalAsSplitByte(out, 10n, 0n, 0n, null), 0n);
    return al_bool((cnt >= minReports));
  }
}

/** Tests fence-only signatures across trace/ram/ram+isa, region-neutral `len`, `--roots`, L7 module names, and strict axiom audit. */
// local
/** @returns {XalRespair} */
function xalAsStModesAndNeutral() {
  const fsrc = "(def fence_only () -> i64 (fence-seq) (return 0))";
  const rTr = xalAsTranslateStr(fsrc, mapPut(new Map(), "mmio-model", "trace"));
  const rRm = xalAsTranslateStr(fsrc, mapPut(new Map(), "mmio-model", "ram"));
  const rRi = xalAsTranslateStr(fsrc, mapPut(mapPut(new Map(), "mmio-model", "ram"), "isa-oracle", "aarch64"));
  const nsrc = ("(def slen ((s (slice u8))) -> i64 (return (len s)))\n" + "(def both_ok ((r (slice u8)) (m (slice u8))) -> i64\n" + "  (let* ((a i64 (+ (call-leaf slen r) (at r 0)))\n" + "         (b i64 (+ (call-leaf slen m) (mmio-load-u32 m 0))))\n" + "    (return (+ a b))))");
  const rNeu = xalAsTranslateStr(nsrc, mapPut(new Map(), "mmio-model", "trace"));
  const usrc = "(def u ((s (slice u8))) -> i64 (return (at-unchecked s 0)))";
  const rU = xalAsTranslateStr(usrc, mapPut(new Map(), "model-unchecked", true));
  const rsrc = ("(struct-layout Used (x u64)) (struct-layout Unused (y u64))\n" + "(def dead () -> i64 (return (sizeof Unused)))\n" + "(def keep () -> i64 (return (sizeof Used)))");
  const rSh = xalAsTranslateStr(rsrc, mapPut(new Map(), "roots", ["keep"]));
  const modOk = (
    al_truthy(xalAsValidLeanModP("Foo.Bar"))
      ? (
        (!al_truthy(xalAsValidLeanModP("Foo.end")))
          ? (
            al_truthy(xalAsValidLeanSegP("AlienSModel"))
              ? (
                al_bool((!al_truthy(xalAsValidLeanSegP("Foo.Bar")))) &&
                al_bool((!al_truthy(xalAsValidLeanSegP("end"))))
              )
              : null
          )
          : null
      )
      : null
  );
  const axOk = (
    al_truthy(xalAsAxiomsStrictP("'t1' depends on axioms: [propext, Quot.sound]\n't2' does not depend on any axioms\n", "", 2n))
      ? (
        al_bool((!(al_truthy(xalAsAxiomsStrictP("'t1' depends on axioms: [propext, Lean.ofReduceBool]\n", "", 1n))))) &&
        al_bool((!(al_truthy(xalAsAxiomsStrictP("'t1' depends on axioms: [myCustomAx]\n", "", 1n)))))
      )
      : null
  );
  if (((head(rTr) === null) ||
    (!(al_truthy(xalStrContainsP(al_at(tail(rTr), 0n), "def fence_only {σ : Type}")))))) {
    return cons(null, "fence_only trace mode should thread IoEnv");
  } else if (((head(rRm) === null) ||
    al_truthy(xalStrContainsP(al_at(tail(rRm), 0n), "def fence_only {σ : Type}")) ||
    (!(al_truthy(xalStrContainsP(al_at(tail(rRm), 0n), "def fence_only : SRes Word (Unit)")))))) {
    return cons(null, "fence_only ram mode should be pure Unit without IoEnv");
  } else if (((head(rRi) === null) ||
    (!(al_truthy(xalStrContainsP(al_at(tail(rRi), 0n), "def fence_only {σ : Type}")))))) {
    return cons(null, "fence_only ram+isa mode should thread IoEnv");
  } else if ((head(rNeu) === null)) {
    return cons(null, ("region-neutral len helper failed: " + tail(rNeu)));
  } else if (((head(rU) === null) ||
    (!(al_truthy(xalStrContainsP(al_at(tail(rU), 0n), "PROVENANCE: --model-unchecked-as-checked")))))) {
    return cons(null, "at-unchecked provenance comment missing");
  } else if (((head(rSh) === null) ||
    al_truthy(xalStrContainsP(al_at(tail(rSh), 0n), "def dead")) ||
    al_truthy(xalStrContainsP(al_at(tail(rSh), 0n), "unused_sizeof")) ||
    (!(al_truthy(xalStrContainsP(al_at(tail(rSh), 0n), "used_sizeof")))))) {
    return cons(null, "--roots dependency shaking failed");
  } else if ((!al_truthy(modOk))) {
    return cons(null, "L7 Lean module/prelude-module keyword or dotted validation failed");
  } else if ((!al_truthy(axOk))) {
    return cons(null, "strict #print axioms allowlist parser failed");
  } else {
    return cons(true, "fence trace/ram/ram+isa, neutral len, provenance, --roots, L7 mod, strict axioms ok");
  }
}

/** Alien-S source program covering structs, mut->ro, callee-trap wb, CAS spinlock, short-circuit, MMIO+ISA, and variable-capture immunity. */
// local
/** @returns {string} */
function xalAsLiveKernelSrc() {
  return ("(struct-layout MyRec (a u8) (b u16) (c u32) (d u64))\n" + "(struct-layout :packed MyPRec (a u8) (b u16))\n" + "(def slen ((s (slice u8))) -> i64 (return (len s)))\n" + "(def bump ((s (slice u8 mut))) -> i64 (put! s 0 (+ (at s 0) 1)) (return (at s 0)))\n" + "(def read0 ((s (slice u8))) -> i64 (return (at s 0)))\n" + "(def mut_to_ro ((w (slice u8 mut))) -> i64\n" + "  (let ((v1 i64 (call-leaf bump w)))\n" + "    (return (+ v1 (call-leaf read0 w)))))\n" + "(def trap_after_write ((a (slice u8 mut))) -> i64\n" + "  (put! a 0 99)\n" + "  (return (at a 999)))\n" + "(def caller_trap_wb ((a (slice u8 mut)) (b (slice u8 mut))) -> i64\n" + "  (put! b 0 77)\n" + "  (return (call-leaf trap_after_write a)))\n" + "(def spin_lock ((lock (slice u8 mut))) -> i64 (attrs isr)\n" + "  (let ((spins i64 0))\n" + "    (while (!= (atomic-cas-u64! lock 0 0 1) 0)\n" + "      (set! spins (+ spins 1)))\n" + "    (return (+ spins (popcnt-swar 255)))))\n" + "(def sc_and ((a (slice u8 mut))) -> i64\n" + "  (if (and (= (atomic-xadd-u64! a 0 5) 999) (= (atomic-xadd-u64! a 0 100) 0))\n" + "    (return 1)\n" + "    (return 0)))\n" + "(def shadow_let ((x i64)) -> i64\n" + "  (let ((x i64 10) (y i64 x))\n" + "    (let ((x i64 20))\n" + "      (set! x 30))\n" + "    (return (+ x y))))\n" + "(def cap_x1 ((x i64) (x_1 i64)) -> i64\n" + "  (let ((y i64 x_1))\n" + "    (set! x (+ x 1))\n" + "    (return (+ x_1 y))))\n" + "(def cap_dash ((a-b i64) (a_b i64)) -> i64\n" + "  (return (+ (* a-b 10) a_b)))\n" + "(def cap_resv ((oracle i64) (p_oracle i64) (_x i64) (p_x i64) (none i64) (some i64)) -> i64\n" + "  (return (+ (+ (+ oracle p_oracle) (+ _x p_x)) (+ none some))))\n" + "(def cap_bitvec ((|BitVec| i64) (|Nat| i64) (io i64) (fuel i64)) -> i64\n" + "  (while (> fuel 0)\n" + "    (set! fuel (- fuel 1))\n" + "    (set! io (+ io 1)))\n" + "  (return (+ (+ |BitVec| |Nat|) io)))\n" + "(def le_struct ((buf (slice u8 mut))) -> i64\n" + "  (field-put! MyRec b buf 0 513)\n" + "  (return (+ (field-get MyRec b buf 0) (+ (sizeof MyRec) (sizeof MyPRec)))))\n" + "(def mixed_mmio_isa ((regs (slice u8 mut)) (ram (slice u8))) -> i64\n" + "  (let* ((n1 i64 (call-leaf slen regs))\n" + "         (n2 i64 (call-leaf slen ram))\n" + "         (m0 i64 (mmio-load-u32 regs 0))\n" + "         (sr i64 (a64-mrs mpidr_el1)))\n" + "    (a64-isb)\n" + "    (mmio-put-u32! regs 4 (bit-or m0 (bit-and sr 255)))\n" + "    (return (+ n1 n2))))\n");
}

/** Lean 4 kernel theorems verifying operational semantics and variable-capture immunity of the extracted suite. */
// local
/** @returns {string} */
function xalAsLiveKernelChecks() {
  return ("\nopen AlienSModel\n" + "private def mkSlice (b l : Word) (f : Nat → UInt8) : Slice := { base := b, len := l, data := f }\n" + "private def zSlice (b l : Word) : Slice := mkSlice b l (fun _ => 0)\n" + "theorem st_mut_to_ro :\n" + "    (match AlienSSelfTest.mut_to_ro (mkSlice 0#64 4#64 (fun i => if i == 0 then 10 else 0)) with\n" + "    | SRes.ok v s' => v == 22#64 && s'.data 0 == 11\n" + "    | _ => false) = true := rfl\n" + "theorem st_callee_trap_wb :\n" + "    (match AlienSSelfTest.caller_trap_wb (zSlice 0#64 4#64) (zSlice 64#64 4#64) with\n" + "    | SRes.trap (a', b') => a'.data 0 == 99 && b'.data 0 == 77\n" + "    | _ => false) = true := rfl\n" + "theorem st_spin_lock_cas :\n" + "    (match AlienSSelfTest.spin_lock_loop_0 2 0#64 (zSlice 0#64 8#64) with\n" + "    | SRes.ok (Flow.next sp) s' => sp == 0#64 && s'.data 0 == 1\n" + "    | _ => false) = true := rfl\n" + "theorem st_align_trap_1_7 :\n" + "    (match Slice.atomicLoadAcq (zSlice 1#64 16#64) 7#64 with\n" + "    | none => true\n" + "    | some _ => false) = true := rfl\n" + "theorem st_sc_and_lhs_mut :\n" + "    (match AlienSSelfTest.sc_and (zSlice 0#64 8#64) with\n" + "    | SRes.ok v s' => v == 0#64 && s'.data 0 == 5\n" + "    | _ => false) = true := rfl\n" + "theorem st_shadow_let :\n" + "    (match AlienSSelfTest.shadow_let 7#64 with\n" + "    | SRes.ok v () => v == 17#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_cap_x1 :\n" + "    (match AlienSSelfTest.cap_x1 5#64 7#64 with\n" + "    | SRes.ok v () => v == 14#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_cap_dash :\n" + "    (match AlienSSelfTest.cap_dash 3#64 4#64 with\n" + "    | SRes.ok v () => v == 34#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_cap_resv :\n" + "    (match AlienSSelfTest.cap_resv 1#64 2#64 3#64 4#64 5#64 6#64 with\n" + "    | SRes.ok v () => v == 21#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_cap_bitvec :\n" + "    (match AlienSSelfTest.cap_bitvec_loop_0 10 3#64 5#64 with\n" + "    | SRes.ok (Flow.next (f', io')) () => f' == 0#64 && io' == 8#64\n" + "    | _ => false) = true := rfl\n" + "theorem st_le_struct :\n" + "    (match AlienSSelfTest.le_struct (zSlice 0#64 32#64) with\n" + "    | SRes.ok v s' => v == 532#64 && s'.data 2 == 1 && s'.data 3 == 2\n" + "    | _ => false) = true := rfl\n" + "private def testOracle : Unit → IoOp → IoReply × Unit\n" + "  | (), .mmioLoad _ _ _ => (.word 0x100#64, ())\n" + "  | (), .a64Mrs _ => (.word 0x42#64, ())\n" + "  | (), _ => (.unit, ())\n" + "theorem st_mixed_mmio_isa_order :\n" + "    (match AlienSSelfTest.mixed_mmio_isa (zSlice 0x1000#64 16#64) (zSlice 0x2000#64 8#64) testOracle ⟨(), []⟩ with\n" + "    | SRes.ok v io' =>\n" + "      v == 24#64 &&\n" + "      io'.events == [\n" + "        IoEvent.mmioLoad 0x1000#64 4 0#64 0x100#64,\n" + "        IoEvent.a64Mrs \"MPIDR_EL1\" 0x42#64,\n" + "        IoEvent.a64Isb,\n" + "        IoEvent.mmioStore 0x1000#64 4 4#64 0x142#64\n" + "      ]\n" + "    | _ => false) = true := rfl\n" + "#print axioms AlienSModel.sPopcntSwar_eq_sPopcnt\n" + "#print axioms st_mut_to_ro\n" + "#print axioms st_callee_trap_wb\n" + "#print axioms st_spin_lock_cas\n" + "#print axioms st_sc_and_lhs_mut\n" + "#print axioms st_cap_x1\n" + "#print axioms st_cap_dash\n" + "#print axioms st_cap_resv\n" + "#print axioms st_cap_bitvec\n" + "#print axioms st_mixed_mmio_isa_order\n");
}

/** Runs Lean 4 with `-DwarningAsError=true` in private `tmp-dir` with isolated `LEAN_PATH`. */
/** @param {string} leanBin @param {string} tmpDir @param {string} path @param {boolean} useLp @param {(string | null)} outOlean @caps !exec @returns {readonly unknown[]} */
function xalAsRunLeanStrict(leanBin, tmpDir, path, useLp, outOlean) {
  const args = [leanBin, "-DwarningAsError=true", ("--root=" + tmpDir)];
  const cmd = append(args, ((outOlean === null) ? [path] : ["-o", outOlean, path]));
  const lp = (al_truthy(useLp) ? tmpDir : "");
  return sysExec(
    append(
      [
        "/bin/sh",
        "-c",
        "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
        "_",
        lp
      ],
      cmd
    ),
    ""
  );
}

/** Runs the live `alien-lean` binary via `/bin/sh` so relative or PATH-resolved `argv[0]` executes cleanly without stderr leakage. */
// local
/** @param {readonly string[]} args @caps (!io !exec) @returns {readonly unknown[]} */
function xalAsExecSelf(args) {
  return sysExec(append(["/bin/sh", "-c", "exec -- \"$@\"", "_", head(sysArgv())], args), "");
}

/** Exercises the REAL CLI `--check` path (exact match exits 0, 1-byte tamper exits 1) and L7 CLI flag checks via subprocess. */
// local
/** @param {string} asDir @param {string} src @caps (!io !fs !exec !try) @returns {boolean} */
function xalAsStCliCheck(asDir, src) {
  const srcPath = (asDir + "/cli_check.aln");
  const outPath = (asDir + "/cli_check.lean");
  const _ws = writeFile(srcPath, src);
  const base = [
    "--alien-s",
    "--file",
    srcPath,
    "--out",
    outPath,
    "--module",
    "AlienSSelfTest",
    "--import-prelude",
    "--mmio-model",
    "trace",
    "--isa-oracle",
    "aarch64"
  ];
  const exGen = xalAsExecSelf(base);
  const genOk = ((nth(0n, exGen) === 0n) ? xalRegularFileP(outPath) : null);
  const exOk = (al_truthy(genOk) ? xalAsExecSelf(append(base, ["--check"])) : [1n, "", "gen failed"]);
  const _wt = (al_truthy(genOk) ? writeFile(outPath, (readFile(outPath) + " ")) : null);
  const exBad = (al_truthy(genOk) ? xalAsExecSelf(append(base, ["--check"])) : [0n, "", ""]);
  const exM = xalAsExecSelf(["--alien-s", "--file", srcPath, "--module", "Foo.end"]);
  const exP = xalAsExecSelf(["--alien-s", "--file", srcPath, "--import-prelude", "--prelude-module", "Foo.Bar"]);
  const pureP = (asDir + "/pure_mod.aln");
  const _wp = writeFile(pureP, "(def f ((x i64)) -> i64 (+ x 1))\n");
  const exPm = xalAsExecSelf(["--file", pureP, "--module", "Bad\naxiom evil : False"]);
  const badletP = (asDir + "/bad_let.aln");
  const _wb = writeFile(badletP, "(def f () (let (x) x))\n");
  const exBl = xalAsExecSelf(["--file", badletP]);
  const blOk = (
    al_bool((!(nth(0n, exBl) === 0n))) &&
    al_bool((!(al_truthy(xalStrContainsP(nth(2n, exBl), "Backtrace")))))
  );
  const symTgt = (asDir + "/sym_tgt.txt");
  const symOut = (asDir + "/sym.out");
  const _wtgt = writeFile(symTgt, "KEEP");
  const _wln = sysExec(["/bin/ln", "-s", symTgt, symOut], "");
  const exSym = xalAsExecSelf(["--file", pureP, "--out", symOut]);
  const symOk = (al_bool((!(nth(0n, exSym) === 0n))) && al_equal(readFile(symTgt), "KEEP"));
  const exAli = xalAsExecSelf(["--file", pureP, "--out", pureP]);
  const aliOk = ((!(nth(0n, exAli) === 0n)) ? xalStrContainsP(readFile(pureP), "(def f") : null);
  const colDir = (asDir + "/c:dir");
  const colSrc = (colDir + "/col_src.aln");
  const _mkc = sysMkdir(colDir);
  const _wc = writeFile(colSrc, src);
  const exCali = xalAsExecSelf(["--alien-s", "--source", (colSrc + ":add_one"), "--out", colSrc]);
  const caliOk = (al_bool((!(nth(0n, exCali) === 0n))) && al_equal(readFile(colSrc), src));
  const exCplain = xalAsExecSelf([
    "--alien-s",
    "--source",
    colSrc,
    "--module",
    "AlienSSelfTest",
    "--import-prelude",
    "--mmio-model",
    "trace",
    "--isa-oracle",
    "aarch64"
  ]);
  const cplainOk = al_bool((nth(0n, exCplain) === 0n));
  const nrPath = (colDir + "/no_read.aln");
  const _wnr = writeFile(nrPath, src);
  const _ch0 = sysExec(["/bin/chmod", "000", nrPath], "");
  const exNr = xalAsExecSelf(["--alien-s", "--file", nrPath]);
  const _ch6 = sysExec(["/bin/chmod", "644", nrPath], "");
  const nrOk = (
    al_bool((!(nth(0n, exNr) === 0n))) &&
    al_bool((!(al_truthy(xalStrContainsP(nth(2n, exNr), "Backtrace")))))
  );
  const exJb = xalAsExecSelf(["--jobs", "999999999999999999999999999999"]);
  const jbOk = al_bool((nth(0n, exJb) === 2n));
  const exDir = xalAsExecSelf(["--file", pureP, "--out", asDir]);
  const dirOk = (
    al_bool((!(nth(0n, exDir) === 0n))) &&
    al_bool((!(al_truthy(xalStrContainsP(nth(2n, exDir), "Backtrace")))))
  );
  const exDd = xalAsExecSelf(["--file", pureP, "--", "--bogus"]);
  const ddOk = al_bool((!(nth(0n, exDd) === 0n)));
  const fifoP = (asDir + "/in.fifo");
  const loopA = (asDir + "/eloop_a");
  const loopB = (asDir + "/eloop_b");
  const _mkfe = sysExec(
    [
      "/bin/sh",
      "-c",
      "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\"",
      "_",
      fifoP,
      loopA,
      loopB
    ],
    ""
  );
  const exFifo = xalAsExecSelf(["--file", fifoP]);
  const exLoop = xalAsExecSelf(["--file", loopA]);
  const feOk = (
    al_bool((!(nth(0n, exFifo) === 0n))) &&
    (
      al_bool((!(al_truthy(xalStrContainsP(nth(2n, exFifo), "Backtrace"))))) &&
      (
        al_bool((!(nth(0n, exLoop) === 0n))) &&
        (
          al_bool((!(al_truthy(xalStrContainsP(nth(2n, exLoop), "Backtrace"))))) &&
          (
            al_bool((!al_truthy(xalRegularFileP(fifoP)))) &&
            (
              al_bool((!al_truthy(xalRegularFileP(loopA)))) &&
              (al_bool((!al_truthy(xalExecutableP(fifoP)))) && al_bool((!al_truthy(xalExecutableP(loopA)))))
            )
          )
        )
      )
    )
  );
  const ok = (
    al_truthy(genOk)
      ? (
        (nth(0n, exOk) === 0n)
          ? (
            (!(nth(0n, exBad) === 0n))
              ? (
                (!(nth(0n, exM) === 0n))
                  ? (
                    (!(nth(0n, exP) === 0n))
                      ? (
                        (!(nth(0n, exPm) === 0n))
                          ? (
                            al_truthy(blOk)
                              ? (
                                al_truthy(symOk)
                                  ? (
                                    al_truthy(aliOk)
                                      ? (
                                        al_truthy(caliOk)
                                          ? (
                                            al_truthy(cplainOk)
                                              ? (
                                                al_truthy(nrOk)
                                                  ? (al_truthy(jbOk) ? (al_truthy(dirOk) ? (al_truthy(ddOk) ? feOk : null) : null) : null)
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
  return xalStReport(
    "alien-s-cli-check-and-flags",
    ok,
    (
      al_truthy(ok)
        ? "real CLI --check match=0, 1-byte tamper!=0, bad --module/--prelude-module rejected"
        : ("gen=" + al_str(nth(0n, exGen)) + " ok=" + al_str(nth(0n, exOk)) + " bad=" + al_str(nth(0n, exBad)) + " mod=" + al_str(nth(0n, exM)) + " pre=" + al_str(nth(0n, exP)) + " err=" + nth(2n, exGen))
    )
  );
}

/** Runs real `--import-prelude --verify-lean` CLI path + live Lean 4.36.0 kernel verification with strict axiom audit. */
// local
/** @param {(string | null)} leanBin @param {string} tmpDir @caps (!io !fs !exec !try) @returns {[boolean, bigint]} */
function xalAsStLiveLean(leanBin, tmpDir) {
  const asDir = (tmpDir + "/alien_s_st");
  const _mk = sysMkdir(asDir);
  const src = xalAsLiveKernelSrc();
  const dk = xalAsStCliCheck(asDir, src);
  const cfg = mapPut(mapPut(mapPut(mapPut(new Map(), "module", "AlienSSelfTest"), "import-prelude", true), "mmio-model", "trace"), "isa-oracle", "aarch64");
  const tr = xalAsTranslateStr(src, cfg);
  if ((head(tr) === null)) {
    return cons((al_truthy(dk) ? xalStReport("alien-s-live-lean4", null, tail(tr)) : null), 0n);
  } else if ((leanBin === null)) {
    return cons((al_truthy(dk) ? xalStSkip("alien-s-live-lean4") : null), 1n);
  } else {
    const emitted = al_at(tail(tr), 0n);
    const vopts = mapPut(new Map(), "lean", leanBin);
    const vcli = xalAsVerifyLean(vopts, "AlienSSelfTest", emitted, true, "AlienSModel");
    const preLean = (asDir + "/AlienSModel.lean");
    const preOlean = (asDir + "/AlienSModel.olean");
    const _wp = writeFile(preLean, xalAsEmitPreludeStandalone("AlienSModel"));
    const exPre = xalAsRunLeanStrict(leanBin, asDir, preLean, null, preOlean);
    const testLean = (asDir + "/AlienSSelfTest.lean");
    const fullSrc = (emitted + xalAsLiveKernelChecks());
    const _wt = writeFile(testLean, fullSrc);
    const exT = ((nth(0n, exPre) === 0n) ? xalAsRunLeanStrict(leanBin, asDir, testLean, true, null) : exPre);
    const rc = nth(0n, exT);
    const out = nth(1n, exT);
    const err = nth(2n, exT);
    const axOk = xalAsAxiomsStrictP(out, err, 10n);
    const ok = (al_truthy(head(vcli)) ? ((nth(0n, exPre) === 0n) ? ((rc === 0n) ? axOk : null) : null) : null);
    return cons(
      (
        al_truthy(dk)
          ? xalStReport(
            "alien-s-live-lean4",
            ok,
            (
              al_truthy(ok)
                ? ("exit=0 warnings=0 axioms=strict(10) verify-lean=ok import-prelude=AlienSModel lines=" + al_str(al_at(al_at(tail(tr), 1n), 4n)))
                : ("vcli=" + (al_truthy(head(vcli)) ? "ok" : tail(vcli)) + " rc=" + al_str(rc) + " ax=" + (al_truthy(axOk) ? "ok" : "bad") + " out=" + out + " err=" + err)
            )
          )
          : null
      ),
      0n
    );
  }
}

/** Runs all Typed Alien-S extractor self-tests (negative validation, quoted-def, modes, real CLI --check, live Lean 4). */
/** @param {(string | null)} leanBin @param {string} tmpDir @caps (!io !fs !exec !try) @returns {[boolean, bigint]} */
function xalStRunAlienS(leanBin, tmpDir) {
  const na = xalAsCheckNegCases(xalAsNegMatrixA(), 0n);
  const nb = xalAsCheckNegCases(xalAsNegMatrixB(), 0n);
  const kNeg = xalStReport(
    "alien-s-negative-validation",
    (al_truthy(head(na)) ? head(nb) : null),
    ((al_truthy(head(na)) && al_truthy(head(nb))) ? ("rejected=" + al_str(al_wrap((tail(na) + tail(nb)))) + " (syntax/ABI/DAG/alias/ISR/collisions/keywords/L4-dead-leaf/RAM+MMIO/ISA/sysreg)") : ((head(na) === null) ? tail(na) : tail(nb)))
  );
  const qd = xalAsStQuotedDefs();
  const kQd = xalStReport("alien-s-quoted-defs", head(qd), tail(qd));
  const md = xalAsStModesAndNeutral();
  const kMd = xalStReport("alien-s-modes-and-neutral", head(md), tail(md));
  const lv = xalAsStLiveLean(leanBin, tmpDir);
  return cons(
    (al_truthy(kNeg) ? (al_truthy(kQd) ? (al_truthy(kMd) ? head(lv) : null) : null) : null),
    tail(lv)
  );
}

