// [Alien pure view (ts) | 53 fns, 0 structs | 48 effectful]
// effects: sys-exec=24
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Extract every `;` comment outside literals, skipping whole whitespace and atom runs. */
// local
function xafCollectCmtsLoop(s: string, i: bigint, n: bigint, acc: XafStrlist): XafStrlist {
  const p = bytesSkipWs(s, i);
  if ((p >= n)) {
    return reverse(acc);
  } else {
    const c = al_at(s, p);
    if ((c === 59n)) {
      const nl = bytesFindByte(s, p, 10n);
      const end = ((nl < 0n) ? n : nl);
      const txt = xafTrimRight(al_sub(s, p, end));
      const nxt = ((nl < 0n) ? n : al_wrap((nl + 1n)));
      return xafCollectCmtsLoop(s, nxt, n, cons(txt, acc));
    } else if (((c === 34n) || (c === 124n))) {
      const [ok, end, ls] = xafSkipLitLoop(s, al_wrap((p + 1n)), n, c, 0n);
      if (al_truthy(ok)) {
        return xafCollectCmtsLoop(s, end, n, acc);
      } else {
        return reverse(acc);
      }
    } else if (al_truthy(xafSpliceAtP(s, p, n))) {
      return xafCollectCmtsLoop(s, al_wrap((p + 2n)), n, acc);
    } else {
      const end = bytesScanAtom(s, p);
      return xafCollectCmtsLoop(s, ((p === end) ? al_wrap((p + 1n)) : end), n, acc);
    }
  }
}

/** Verify that formatting neither dropped, altered, nor reordered any shebang line or comment. */
export function xafCheckCommentsPreserved(before: string, after: string): boolean {
  return (
    al_equal(before, after)
      ? true
      : (() => {
        const sbB = xafShebangEnd(before);
        const sbA = xafShebangEnd(after);
        return (
          al_equal(al_sub(before, 0n, sbB), al_sub(after, 0n, sbA)) &&
          al_equal(xafCollectCmtsLoop(before, sbB, al_len(before), null), xafCollectCmtsLoop(after, sbA, al_len(after), null))
        );
      })()
  );
}

/** Self-test assertion checking exact formatted output, lossless comment preservation, and idempotency. */
/** @caps !io */
export function xafStCase(name: string, src: string, expected: string, flags: readonly unknown[]): boolean {
  const [ok, chg, out] = xafFormatSource(src, flags);
  if ((ok === null)) {
    print(("[FAIL] " + name + ": parse error: " + chg));
    return null;
  } else if ((!(al_equal(out, expected)))) {
    print(("[FAIL] " + name + "\n  expected:\n" + expected + "\n  got:\n" + out));
    return null;
  } else if ((!(al_truthy(xafCheckCommentsPreserved(src, out))))) {
    print(("[FAIL] " + name + ": comment mismatch"));
    return null;
  } else if ((!(al_eq(al_bool((!al_truthy(chg))), al_equal(src, out))))) {
    print(("[FAIL] " + name + ": change flag disagrees with the output bytes"));
    return null;
  } else {
    const [ok2, chg2, out2] = xafFormatSource(out, flags);
    if (((ok2 === null) || al_truthy(chg2) || (!(al_equal(out2, out))))) {
      print(("[FAIL] " + name + ": not idempotent\n" + out2));
      return null;
    } else {
      print(("  [PASS] " + name));
      return true;
    }
  }
}

/** Self-test assertion verifying parse success, comment preservation, and idempotency without pinning exact layout. */
/** @caps !io */
export function xafStCmtOk(name: string, src: string, flags: readonly unknown[]): boolean {
  const [ok, chg, out] = xafFormatSource(src, flags);
  if ((ok === null)) {
    print(("[FAIL] " + name + ": parse error: " + chg));
    return null;
  } else if ((!(al_truthy(xafCheckCommentsPreserved(src, out))))) {
    print(("[FAIL] " + name + ": comment mismatch\n  got:\n" + out));
    return null;
  } else {
    const [ok2, chg2, out2] = xafFormatSource(out, flags);
    if (((ok2 === null) || al_truthy(chg2) || (!(al_equal(out2, out))))) {
      print(("[FAIL] " + name + ": not idempotent\n  out1:\n" + out + "\n  out2:\n" + out2));
      return null;
    } else {
      print(("  [PASS] " + name));
      return true;
    }
  }
}

/** Self-test assertion verifying that malformed source is cleanly rejected by the parser. */
/** @caps !io */
export function xafStParseErr(name: string, src: string, flags: readonly unknown[]): boolean {
  const [ok, chg, out] = xafFormatSource(src, flags);
  if ((ok === null)) {
    print(("  [PASS] " + name));
    return true;
  } else {
    print(("[FAIL] " + name + ": expected parse error, got ok"));
    return null;
  }
}

/** Self-test suite covering Tier 1 (`when`/`unless`/`when-let`/`if-let`) and Tier 2 template macro folding. */
/** @caps (!io !fs !exec) */
export function xafRunFoldSelfTests(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  return xafAllPass(
    xafStCase("fold-t1-when-single", "(import macros)\n(def f (x)\n  (if (> x 0)\n    (print x)\n    nil))\n", "(import macros)\n(def f (x)\n  (when (> x 0) (print x)))\n", allFold),
    xafStCase("fold-t1-when-progn", "(import macros)\n(def f (x)\n  (if (> x 0)\n    (progn\n      (a x)\n      (b x))\n    nil))\n", "(import macros)\n(def f (x)\n  (when (> x 0)\n    (a x)\n    (b x)))\n", allFold),
    xafStCase("fold-t1-unless-single", "(import macros)\n(def f (x)\n  (if (= x 0)\n    nil\n    (print x)))\n", "(import macros)\n(def f (x)\n  (unless (= x 0) (print x)))\n", allFold),
    xafStCase("fold-t1-unless-progn", "(import macros)\n(def f (x)\n  (if (= x 0)\n    nil\n    (progn\n      (a x)\n      (b x))))\n", "(import macros)\n(def f (x)\n  (unless (= x 0)\n    (a x)\n    (b x)))\n", allFold),
    xafStCase("fold-t1-when-let-single", "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (+ v 1)\n      nil)))\n", "(import macros)\n(def f (m k)\n  (when-let (v (get m k)) (+ v 1)))\n", allFold),
    xafStCase("fold-t1-when-let-progn", "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (progn\n        (print v)\n        (+ v 1))\n      nil)))\n", "(import macros)\n(def f (m k)\n  (when-let (v (get m k))\n    (print v)\n    (+ v 1)))\n", allFold),
    xafStCase("fold-t1-if-let", "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (+ v 1)\n      0)))\n", "(import macros)\n(def f (m k)\n  (if-let (v (get m k))\n    (+ v 1)\n    0))\n", allFold),
    xafStCase("fold-t1-qualified-alias", "(import macros :as m)\n(def f (a b tbl k)\n  (list\n    (if a (g1) nil)\n    (if b nil (g2))\n    (let ((v (get tbl k)))\n      (if v (+ v 1) nil))\n    (let ((w (get tbl k)))\n      (if w (+ w 2) 0))))\n", "(import macros :as m)\n(def f (a b tbl k)\n  (list (m/when a (g1))\n    (m/unless b (g2))\n    (m/when-let (v (get tbl k)) (+ v 1))\n    (m/if-let (w (get tbl k))\n      (+ w 2)\n      0)))\n", allFold),
    xafStCase("fold-t1-only-filter", "(import macros :only (when))\n(def f (a b m k)\n  (list\n    (if a 1 nil)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n", "(import macros :only (when))\n(def f (a b m k)\n  (list (when a 1)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n", allFold),
    xafStUnchanged(
      "fold-t1-default-flag-off",
      "(import macros)\n(def f (a m k)\n  (list\n    (if a 1 nil)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n",
      all
    ),
    xafStUnchanged(
      "fold-t1-no-import-macros",
      "(def f (a b m k)\n  (list\n    (if a 1 nil)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) nil))\n    (let ((w (get m k)))\n      (if w (+ w 1) 0))))\n",
      allFold
    ),
    xafStUnchanged(
      "fold-t1-if-let-free-in-else-blocked",
      "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) (list v))))\n",
      allFold
    ),
    xafStCase("fold-t1-shadowed-blocked", "(import macros)\n(def unless (a b) b)\n(def f1 (when x)\n  (if x 1 nil))\n(def f2 (if x)\n  (if x 1 nil))\n(def f3 (let m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) 0)))\n(def f4 (progn x)\n  (if x (progn 1 2) nil))\n(def f5 (x a)\n  (match x\n    ((Mk when) (if a 1 nil))))\n(def f6 (x)\n  (if x nil 42))\n", "(import macros)\n(def unless (a b) b)\n(def f1 (when x)\n  (if x 1 nil))\n(def f2 (if x)\n  (if x 1 nil))\n(def f3 (let m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) 0)))\n(def f4 (progn x)\n  (when x (progn 1 2)))\n(def f5 (x a)\n  (match x\n    ((Mk when) (if a 1 nil))))\n(def f6 (x)\n  (if x nil 42))\n", allFold),
    xafStUnchanged(
      "fold-t1-skip-quote-contract-defmacro-vec",
      "(import macros)\n(defmacro my-m (c)\n  `(if ,c 1 nil))\n(def f ((x int)) -> int\n  (requires (if (> x 0) t nil))\n  (ensures (if (> result 0) t nil))\n  (list '(if x 1 nil) #((if x 1 nil))))\n",
      allFold
    ),
    xafStUnchanged(
      "fold-t1-comment-in-discarded-wrapper",
      "(import macros)\n(def f (c m k)\n  (list\n    (if c\n      (a)\n      ;; keep-else-cmt\n      nil)\n    (if c (a) nil ; keep-eol\n      )\n    (let ((v (get m k))) ; keep-bnds-eol\n      (if v (+ v 1) 0))))\n",
      allFold
    ),
    xafStCase("fold-t1-nested-compose-idempotent", "(import macros)\n(def f (a b)\n  (let ((v (if a 1 nil)))\n    (if v\n      (progn\n        (if b nil 2)\n        (let ((x 1))\n          (let ((y 2))\n            (+ v x y))))\n      nil)))\n", "(import macros)\n(def f (a b)\n  (when-let (v (when a 1))\n    (unless b 2)\n    (let* ((x 1)\n           (y 2))\n      (+ v x y))))\n", allFold),
    xafStCase("fold-t2-1arg-and-2arg", "(defmacro inc1 (x)\n  `(+ ,x 1))\n(defmacro add-mul (a b)\n  `(+ (* ,a 2) ,b))\n(def f (n y)\n  (list (+ n 1) (+ (* n 2) (+ y 1))))\n", "(defmacro inc1 (x)\n  `(+ ,x 1))\n(defmacro add-mul (a b)\n  `(+ (* ,a 2) ,b))\n(def f (n y)\n  (list (inc1 n) (add-mul n (inc1 y))))\n", allFold),
    xafStCase("fold-t2-repeated-param-pure-vs-impure", "(defmacro sq (x)\n  `(* ,x ,x))\n(def f (a)\n  (list (* (+ a 1) (+ a 1)) (* (next-id) (next-id))))\n", "(defmacro sq (x)\n  `(* ,x ,x))\n(def f (a)\n  (list (sq (+ a 1)) (* (next-id) (next-id))))\n", allFold),
    xafStCase("fold-t2-keeps-typed-binder-arguments", "(defmacro bind-some (v init) `(let ((,v ,init)) (+ (* 100 2) 500)))\n(def demo (n) (let (((x i64) n)) (+ (* 100 2) 500)))\n", "(defmacro bind-some (v init) `(let ((,v ,init)) (+ (* 100 2) 500)))\n(def demo (n)\n  (bind-some (x i64) n))\n", allFold),
    xafStUnchanged(
      "fold-t2-keeps-special-form-head-under-shadowing",
      "(defmacro guarded-lambda (value) `(lambda (fn#) (list (fn# t 120 232) (+ ,value 99) 130)))\n(def demo (n)\n  (lambda (if) (list (if t 120 232) (+ n 99) 130)))\n",
      allFold
    ),
    xafStCase("fold-t2-auto-gensym", "(defmacro dbl-let (x)\n  `(let ((tmp# ,x))\n     (+ tmp# tmp#)))\n(def f (y)\n  (let ((v (compute y)))\n    (+ v v)))\n", "(defmacro dbl-let (x)\n  `(let ((tmp# ,x))\n     (+ tmp# tmp#)))\n(def f (y)\n  (dbl-let (compute y)))\n", allFold),
    xafStCase("fold-t2-auto-gensym-capture-blocked", "(defmacro let-plus (x body)\n  `(let ((tmp# ,x))\n     (+ tmp# ,body)))\n(def f (y)\n  (list\n    (let ((v 10))\n      (+ v (+ v 1)))\n    (let ((v 10))\n      (+ v (+ y 1)))))\n", "(defmacro let-plus (x body)\n  `(let ((tmp# ,x))\n     (+ tmp# ,body)))\n(def f (y)\n  (list\n    (let ((v 10))\n      (+ v (+ v 1)))\n    (let-plus 10 (+ y 1))))\n", allFold),
    xafStUnchanged(
      "fold-t2-shadowed-macro-and-head-blocked",
      "(defmacro inc1 (x)\n  `(+ ,x 1))\n(def f (inc1 n)\n  (+ n 1))\n(def g (+ n)\n  (+ n 1))\n",
      allFold
    ),
    xafStCmtOk("fold-t2-wrapper-comment-preserved", "(defmacro inc1 (x)\n  `(+ ,x 1))\n(def f (a b)\n  (list\n    (+ a ; keep-wrapper-cmt\n       1)\n    (+ (* a ; inside-arg\n          b)\n       1)))\n", allFold),
    xafStUnchanged(
      "fold-t1-fail-closed-except-and-local-macros",
      "(import macros :except (when))\n(def f (x)\n  (if x 1 nil))\n",
      allFold
    ),
    xafStCase("fold-t1-module-scoping", "(import macros)\n(module m1\n  (def f (x)\n    (if x 1 nil)))\n(module m2\n  (import macros :as mm)\n  (def g (x)\n    (if x 1 nil)))\n(def top (x)\n  (if x 1 nil))\n", "(import macros)\n(module m1\n  (def f (x)\n    (if x 1 nil)))\n(module m2\n  (import macros :as mm)\n  (def g (x)\n    (mm/when x 1)))\n(def top (x)\n  (when x 1))\n", allFold),
    xafStUnchanged(
      "fold-t1-invalid-binders-blocked",
      "(import macros)\n(def f (m k)\n  (list\n    (let (((v int) (get m k)))\n      (if v (+ v 1) 0))\n    (let ((__xa_v (get m k)))\n      (if __xa_v (+ __xa_v 1) 0))))\n",
      allFold
    ),
    xafStCase("fold-t2-gs-bijection-and-literal-collision", "(defmacro pair-add (x y)\n  `(let ((a# ,x) (b# ,y))\n     (+ a# b#)))\n(defmacro add-y (x)\n  `(let ((tmp# ,x))\n     (+ tmp# y)))\n(def f (y)\n  (list\n    (let ((u 1) (v 2))\n      (+ u v))\n    (let ((y 10))\n      (+ y y))\n    (let ((v 10))\n      (+ v y))))\n", "(defmacro pair-add (x y)\n  `(let ((a# ,x) (b# ,y))\n     (+ a# b#)))\n(defmacro add-y (x)\n  `(let ((tmp# ,x))\n     (+ tmp# y)))\n(def f (y)\n  (list (pair-add 1 2)\n    (let ((y 10))\n      (+ y y))\n    (add-y 10)))\n", allFold),
    xafStUnchanged(
      "fold-t2-invalid-templates-and-cmt-reorder-blocked",
      "(defmacro bad-rest (x &rest ys) `(+ ,x 1))\n(defmacro bad-spl (xs) `(list ,@xs))\n(defmacro bad-unused (x y) `(+ ,x 1))\n(defmacro bad-gs (x) `(+ free# ,x))\n(defmacro dup (x) `(+ ,x 1))\n(defmacro dup (x) `(+ ,x 2))\n(defmacro rev-sub (a b) `(- ,b ,a))\n(def f (x y)\n  (list (+ x 1) (+ x 2)\n    (- (+ x ; c1\n          1)\n       (+ y ; c2\n          2))))\n",
      allFold
    )
  );
}

/** Count non-overlapping occurrences of a substring to verify folded macro call counts in tests. */
export function xafStCountSubstr(hay: unknown, needle: unknown, pos: unknown, acc: unknown): unknown {
  const hit = stringFind(hay, needle, pos);
  if ((hit < 0n)) {
    return acc;
  } else {
    return xafStCountSubstr(hay, needle, al_wrap((hit + al_len(needle))), al_wrap((acc + 1n)));
  }
}

/** Self-test helper verifying macro discovery, expected match/arity stats, round-trip folding, and idempotency. */
/** @caps !io */
export function xafStDiscRoundtrip(name: unknown, src: unknown, dcfg: unknown, expMatches: unknown, expArity: unknown, reqSubstr: unknown): unknown {
  const [ok, out, top] = xafDiscoverSources([cons("test.aln", src)], dcfg);
  if ((ok === null)) {
    print(("[FAIL] " + name + ": discover error: " + out));
    return null;
  } else if ((top === null)) {
    print(("[FAIL] " + name + ": no candidates discovered\n" + out));
    return null;
  } else {
    const c0 = head(top);
    const gain = al_at(c0, 0n);
    const matches = al_at(c0, 1n);
    const arity = al_at(c0, 2n);
    const pfx = al_at(dcfg, 1n);
    const mcall = ("(" + pfx + "1 ");
    const combined = (out + "\n\n" + src);
    const allFold = (
      al_truthy(al_at(dcfg, 4n))
        ? [null, null, null, null, true, true]
        : [true, true, true, true, true, null]
    );
    if ((!(matches === expMatches))) {
      print(("[FAIL] " + name + ": expected matches=" + al_str(expMatches) + " got " + al_str(matches) + "\n" + out));
      return null;
    } else if ((!(arity === expArity))) {
      print(("[FAIL] " + name + ": expected arity=" + al_str(expArity) + " got " + al_str(arity) + "\n" + out));
      return null;
    } else if ((gain <= 0n)) {
      print(("[FAIL] " + name + ": expected gain>0 got " + al_str(gain)));
      return null;
    } else if (((al_len(reqSubstr) > 0n) && (stringFind(out, reqSubstr, 0n) < 0n))) {
      print(("[FAIL] " + name + ": missing '" + reqSubstr + "' in:\n" + out));
      return null;
    } else {
      const [fok, fchg, fout] = xafFormatSource(combined, allFold);
      if (((fok === null) || (fchg === null))) {
        print(("[FAIL] " + name + ": fold-macros failed or made no change\n" + out));
        return null;
      } else if ((!(xafStCountSubstr(fout, mcall, 0n, 0n) === expMatches))) {
        print(("[FAIL] " + name + ": expected " + al_str(expMatches) + " folded calls, got:\n" + fout));
        return null;
      } else if ((!(al_truthy(xafCheckCommentsPreserved(combined, fout))))) {
        print(("[FAIL] " + name + ": comment drift during fold"));
        return null;
      } else {
        const [fok2, fchg2, fout2] = xafFormatSource(fout, allFold);
        if (((fok2 === null) || (!(al_equal(fout2, fout))))) {
          print(("[FAIL] " + name + ": fold not idempotent"));
          return null;
        } else {
          print(("  [PASS] " + name));
          return true;
        }
      }
    }
  }
}

/** Self-test suite covering LGG discovery, purity-safe collapsing, scoped holes, tie-breaking, and guards. */
/** @caps (!io !fs !exec) */
export function xafRunDiscoverSelfTests(): unknown {
  const dcfg1 = [true, "auto-mac-", 10n, 1n, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  const higher = [true, "auto-mac-", 1n, 1n, true];
  return xafAllPass(
    xafStDiscRoundtrip("discover-pure-pattern-and-fold", "(def f (a b c d)\n  ;; keep-fn-cmt\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))))\n", dcfg1, 4n, 1n, "(defmacro auto-mac-1 (p0)"),
    xafStDiscRoundtrip("discover-auto-gensym-let-and-fold", "(def g (x y z w)\n  ;; keep-let-cmt\n  (list\n    (let ((a (f1 x))) (if (null a) 0 (+ a 1)))\n    (let ((b (f2 y))) (if (null b) 0 (+ b 1)))\n    (let ((c (f3 z))) (if (null c) 0 (+ c 1)))\n    (let ((d (f4 w))) (if (null d) 0 (+ d 1)))))\n", dcfg1, 4n, 1n, "v0#"),
    xafStDiscRoundtrip("discover-impure-no-merge", "(def h (x y z w)\n  (list\n    (if (eq (tick1 x) 0) (+ (tick1 x) 1) -1)\n    (if (eq (tick2 y) 0) (+ (tick2 y) 1) -1)\n    (if (eq (tick3 z) 0) (+ (tick3 z) 1) -1)\n    (if (eq (tick4 w) 0) (+ (tick4 w) 1) -1)))\n", dcfg1, 4n, 2n, "(defmacro auto-mac-1 (p0 p1)"),
    xafStDiscRoundtrip("discover-pure-repeated-param-merge", "(def p (x y z w)\n  (list\n    (if (eq (+ x 1) 0) (* (+ x 1) 2) -1)\n    (if (eq (- y 2) 0) (* (- y 2) 2) -1)\n    (if (eq (* z 3) 0) (* (* z 3) 2) -1)\n    (if (eq (fx+ w 4) 0) (* (fx+ w 4) 2) -1)))\n", dcfg1, 4n, 1n, "(defmacro auto-mac-1 (p0)"),
    xafStDiscRoundtrip("discover-scoped-let-hole", "(def demo ()\n  (list\n    (let ((a (list 1 2 3)))\n      (if (and (pairp a) (pairp (cdr a)))\n        (list 'ok (car a) (len a) (+ (len a) 1))\n        (list 'empty nil 0 0)))\n    (let ((b (list 4 5 6)))\n      (if (and (pairp b) (pairp (cdr b)))\n        (list 'ok (car b) (len b) (len (reverse b)))\n        (list 'empty nil 0 0)))\n    (let ((c (list 7 8 9)))\n      (if (and (pairp c) (pairp (cdr c)))\n        (list 'ok (car c) (len c) (* (len c) 2))\n        (list 'empty nil 0 0)))\n    (let ((d (list 10 11 12)))\n      (if (and (pairp d) (pairp (cdr d)))\n        (list 'ok (car d) (len d) (car (reverse d)))\n        (list 'empty nil 0 0)))))\n", higher, 4n, 5n, "(let ((,b0"),
    xafStDiscRoundtrip("discover-scoped-lambda-hole", "(def f ()\n  (list\n    (lambda (a) (if (and (pairp a) (pairp (cdr a))) (list 'ok (car a) (len a) (+ (len a) 1)) (list 'empty nil 0 0)))\n    (lambda (b) (if (and (pairp b) (pairp (cdr b))) (list 'ok (car b) (len b) (len (reverse b))) (list 'empty nil 0 0)))\n    (lambda (c) (if (and (pairp c) (pairp (cdr c))) (list 'ok (car c) (len c) (* (len c) 2)) (list 'empty nil 0 0)))\n    (lambda (d) (if (and (pairp d) (pairp (cdr d))) (list 'ok (car d) (len d) (car (reverse d))) (list 'empty nil 0 0)))))\n", higher, 4n, 2n, "(lambda (,b0)"),
    xafStDiscRoundtrip("discover-refine-outlier-bucket", "(def demo (x y z w)\n  (list\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr x))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr y))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr z))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (mod w 8) 10) 20) 30) 41)))\n", higher, 3n, 1n, "(mod (* (+ (fx+ (fx* (len (reverse (cdr ,p0)))"),
    xafStDiscRoundtrip("discover-fold-before-formatting", "(def demo (a b c d)\n  (list (if (pairp a) (if (pairp (cdr a)) (+ (len a) 1) 0) 0)\n        (if (pairp b) (if (pairp (cdr b)) (+ (len b) 1) 0) 0)\n        (if (pairp c) (if (pairp (cdr c)) (+ (len c) 1) 0) 0)\n        (if (pairp d) (if (pairp (cdr d)) (+ (len d) 1) 0) 0)))\n", higher, 4n, 1n, "(if (pairp ,p0)"),
    xafStDiscRoundtrip("discover-fold-excludes-shadowing", "(defvar z 2)\n(def demo (a b c d)\n  (list (if (pairp a) (+ (len a) z) (car (cons z a)))\n        (if (pairp b) (+ (len b) z) (car (cons z b)))\n        (if (pairp c) (+ (len c) z) (car (cons z c)))\n        (let ((z 9))\n          (if (pairp d) (+ (len d) z) (car (cons z d))))))\n", higher, 3n, 1n, "(+ (len ,p0) z)"),
    (() => {
      const src = "(import external)\n(def demo (a b c d)\n  (list (if (pairp a) (+ (len a) 2) (car (cons 3 a)))\n        (if (pairp b) (+ (len b) 2) (car (cons 3 b)))\n        (if (pairp c) (+ (len c) 2) (car (cons 3 c)))\n        (if (pairp d) (+ (len d) 2) (car (cons 3 d)))))\n";
      const macro = "(defmacro auto-mac-1 (p0) `(if (pairp ,p0) (+ (len ,p0) 2) (car (cons 3 ,p0))))\n";
      const [ok, out, top] = xafDiscoverSources([cons("test.aln", src)], higher);
      if ((al_truthy(ok) && (top === null))) {
        return xafStUnchanged(
          "discover-blocks-opaque-import-collision",
          (macro + src),
          [null, null, null, null, true, true]
        );
      } else {
        print(("[FAIL] discover-blocks-opaque-import-collision:\n" + out));
        return null;
      }
    })(),
    (() => {
      const srcSkip = "(defmacro m (x) `(if (null ,x) 0 ,x))\n(def f ((a int) (b int)) -> int\n  (requires (if (null a) 0 a))\n  (ensures (if (null b) 0 b))\n  (list\n    '(if (null a) 0 a)\n    #((if (null a) 0 a) (if (null b) 0 b))\n    (if (null a) 0 a)\n    (if (null b) 0 b)\n    (if (null a) ; wrapper-cmt-1\n      0 a)\n    (if (null b) ; wrapper-cmt-2\n      0 b)))\n";
      const [ok, out, top] = xafDiscoverSources([cons("skip.aln", srcSkip)], dcfgLow);
      if ((al_truthy(ok) && (top === null))) {
        print("  [PASS] discover-skip-nonexpr-and-wrapper-cmt");
        return true;
      } else {
        print(("[FAIL] discover-skip-nonexpr-and-wrapper-cmt: expected 0 cands\n" + out));
        return null;
      }
    })(),
    (() => {
      const s1 = "(def f1 (a b)\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (+ (* a 2) 3)\n    (+ (* b 2) 3)))\n";
      const s2 = "(def f2 (c d)\n  (list\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))\n    (+ (* c 2) 3)\n    (+ (* d 2) 3)))\n";
      const pairs = [cons("a.aln", s1), cons("b.aln", s2)];
      const dcfgC = [true, "my-mac-", 1n, 1n, null];
      const [ok1, out1, top1] = xafDiscoverSources(pairs, dcfgC);
      const [ok2, out2, top2] = xafDiscoverSources(pairs, dcfgC);
      if ((al_truthy(ok1) &&
        al_truthy(ok2) &&
        al_equal(out1, out2) &&
        (xafListLen(top1) === 1n) &&
        (stringFind(out1, "(defmacro my-mac-1 ", 0n) >= 0n) &&
        (stringFind(out1, "files=2", 0n) >= 0n))) {
        print("  [PASS] discover-deterministic-multifile-prefix-max");
        return true;
      } else {
        print(("[FAIL] discover-deterministic-multifile-prefix-max:\n" + out1));
        return null;
      }
    })(),
    (() => {
      const srcTie = "(def t1 (a b c d)\n  (list\n    (zb (+ a 1) 2) (zb (+ b 1) 2) (zb (+ c 1) 2) (zb (+ d 1) 2)\n    (za (+ a 1) 2) (za (+ b 1) 2) (za (+ c 1) 2) (za (+ d 1) 2)))\n";
      const [ok, out, top] = xafDiscoverSources([cons("tie.aln", srcTie)], dcfgLow);
      if ((al_truthy(ok) &&
        (xafListLen(top) === 2n) &&
        al_equal(al_at(head(top), 4n), "(za (+ ,p0 1) 2)") &&
        al_equal(al_at(head(tail(top)), 4n), "(zb (+ ,p0 1) 2)"))) {
        print("  [PASS] discover-tiebreak-lexicographic");
        return true;
      } else {
        print(("[FAIL] discover-tiebreak-lexicographic:\n" + out));
        return null;
      }
    })()
  );
}

/** Regression suite locking in adversarial-audit fixes for module scoping, capture, gensym bijection, and `->>` safety. */
/** @caps (!io !fs !exec) */
export function xafRunAuditRegressionTests(): unknown {
  const allFold = [true, true, true, true, true, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  return xafAllPass(
    xafStUnchanged(
      "audit-c1-mod-local-t2-blocked",
      "(def helper (x) (+ x 1000))\n(module m (export run)\n  (def helper (x) (+ x 1))\n  (defmacro inc-h (x) `(helper (+ ,x 2)))\n  (def run () (helper (+ 5 2))))\n",
      allFold
    ),
    xafStUnchanged(
      "audit-c1-imported-and-aliased-t2-blocked",
      "(module foo (export bar) (def bar (x) (+ x 10)))\n(import foo)\n(import foo :as f)\n(defmacro m1 (x) `(bar (+ ,x 1)))\n(defmacro m2 (x) `(f/bar (+ ,x 1)))\n(def main () (list (bar (+ 5 1)) (f/bar (+ 5 1))))\n",
      allFold
    ),
    xafStCase("audit-c2-binder-shadows-import-blocked", "(import macros)\n(module foo (export bar) (def bar () 999))\n(import foo)\n(defmacro bind-bar (x b) `(let ((bar ,x)) ,b))\n(def main ()\n  (list\n    (let ((when 7)) (if when (+ when 1) nil))\n    (let ((bar 7)) (if bar (+ bar 1) nil))\n    (let ((bar 5)) (+ bar 1))))\n", "(import macros)\n(module foo (export bar) (def bar () 999))\n(import foo)\n(defmacro bind-bar (x b) `(let ((bar ,x)) ,b))\n(def main ()\n  (list (let ((when 7)) (if when (+ when 1) nil))\n    (let ((bar 7))\n      (when bar (+ bar 1)))\n    (let ((bar 5)) (+ bar 1))))\n", allFold),
    (() => {
      const sT2 = "(defmacro m (x) `(list ,x :k#))\n(def main () (list 1 :k#))\n";
      const sD = "(def f (a b c d)\n  (list\n    (list (+ a 2) ':tag# 0)\n    (list (+ b 2) ':tag# 0)\n    (list (+ c 2) ':tag# 0)\n    (list (+ d 2) ':tag# 0)))\n";
      const ok1 = xafStUnchanged("audit-c3-t2-trailing-hash-blocked", sT2, allFold);
      const [dok, dout, dtop] = xafDiscoverSources([cons("c3.aln", sD)], dcfgLow);
      if ((al_truthy(ok1) && al_truthy(dok) && (stringFind(dout, ":tag#", 0n) < 0n))) {
        print("  [PASS] audit-c3-discover-trailing-hash-blocked");
        return true;
      } else {
        print(("[FAIL] audit-c3-discover-trailing-hash-blocked:\n" + dout));
        return null;
      }
    })(),
    xafStCase("audit-h4-import-source-order", "(def f (x) (if x 1 nil))\n(import macros :only (when))\n(def g (x)\n  (list (if x 1 nil) (if x nil 42)))\n(import macros :as m)\n(def h (x)\n  (if x nil 42))\n", "(def f (x) (if x 1 nil))\n(import macros :only (when))\n(def g (x)\n  (list (when x 1) (if x nil 42)))\n(import macros :as m)\n(def h (x)\n  (m/unless x 42))\n", allFold),
    (() => {
      const sT2 = "(defmacro m (x) `(lambda (+) (list ,x ,x 0 0)))\n(def f (a) (lambda (+) (list (+ a) (+ a) 0 0)))\n";
      const sD = "(def f (a b c d)\n  (list\n    (lambda (+) (list (+ a) (+ a) 0 0))\n    (lambda (+) (list (+ b) (+ b) 0 0))\n    (lambda (+) (list (+ c) (+ c) 0 0))\n    (lambda (+) (list (+ d) (+ d) 0 0))))\n";
      const ok1 = xafStUnchanged("audit-h5-t2-nested-shadowed-purity", sT2, allFold);
      const [dok, dout, dtop] = xafDiscoverSources([cons("h5.aln", sD)], dcfgLow);
      if ((al_truthy(ok1) && al_truthy(dok) && (stringFind(dout, "(list ,p0 ,p0 0 0)", 0n) < 0n))) {
        print("  [PASS] audit-h5-discover-nested-shadowed-purity");
        return true;
      } else {
        print(("[FAIL] audit-h5-discover-nested-shadowed-purity:\n" + dout));
        return null;
      }
    })(),
    (() => {
      const sCol = "(def auto-mac-1 (x) (+ x 99))\n(def f (a b c d)\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))))\n";
      const [dok, dout, dtop] = xafDiscoverSources([cons("h6.aln", sCol)], [true, "auto-mac-", 10n, 1n, null]);
      if ((al_truthy(dok) &&
        (stringFind(dout, "(defmacro auto-mac-2 (p0)", 0n) >= 0n) &&
        (stringFind(dout, "(defmacro auto-mac-1 ", 0n) < 0n))) {
        print("  [PASS] audit-h6-discover-collision-free-name");
        return true;
      } else {
        print(("[FAIL] audit-h6-discover-collision-free-name:\n" + dout));
        return null;
      }
    })(),
    xafStUnchanged(
      "audit-m7-parallel-dup-binder-blocked",
      "(defmacro m (x y) `(let ((a# ,x) (u ,y)) a#))\n(def f () (let ((u 10) (u 20)) u))\n",
      allFold
    ),
    (() => {
      const [okb, vb] = xafDiscParseNonnegInt("999999999999999999999999999");
      if ((okb === null)) {
        print("  [PASS] audit-m8-bigint-cli-rejected");
        return true;
      } else {
        print("[FAIL] audit-m8-bigint-cli-rejected");
        return null;
      }
    })(),
    (() => {
      const sSt = "(import macros)\n(struct when x y)\n(def f (v) (if v 1 nil))\n";
      const sAn = "(def f (r0)\n  (list\n    (if (and (not (null r0)) (eq (car r0) 'a)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'b)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'c)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'd)) (cdr r0) nil)))\n";
      const ok1 = xafStUnchanged("audit-m9-untyped-struct-shadows-when", sSt, allFold);
      const [dok, dout, dtop] = xafDiscoverSources([cons("an.aln", sAn)], dcfgLow);
      if ((al_truthy(ok1) && al_truthy(dok) && (dtop === null))) {
        print("  [PASS] audit-non-anaphoric-r0-filtered");
        return true;
      } else {
        print(("[FAIL] audit-non-anaphoric-r0-filtered:\n" + dout));
        return null;
      }
    })(),
    xafStUnchanged(
      "audit-r2-h1-anaphoric-mac-t1-blocked",
      "(import macros)\n(defmacro getv () `v)\n(def k2 (v c)\n  (let ((v (car c)))\n    (if v (+ v 1) (getv))))\n",
      allFold
    ),
    xafStUnchanged(
      "audit-r2-h1-anaphoric-mac-t2-blocked",
      "(defmacro getv () `v)\n(defmacro or2 (e d) `(let ((r# ,e)) (if r# r# ,d)))\n(def k3 (v c)\n  (let ((v (car c)))\n    (if v v (list (getv) 0))))\n",
      allFold
    ),
    xafStUnchanged(
      "audit-r2-h2-thread-step-not-folded",
      "(defmacro inc1 (a) `(+ ,a 1))\n(def f () (->> 10 (+ 5 1)))\n",
      allFold
    ),
    (() => {
      const sJ = "(defmacro inc1 (a) `(+ ,a 1))\n(def f (x)\n  (let* ((a (g x))\n         (a (+ a 1)))\n    (h a)))\n";
      const [ok1, c1, o1] = xafFormatSource(sJ, allFold);
      const [ok2, c2, o2] = xafFormatSource(o1, allFold);
      if ((al_truthy(ok1) &&
        al_truthy(ok2) &&
        (c2 === null) &&
        ((stringFind(o1, "->>", 0n) < 0n) || (stringFind(o1, "(inc1", 0n) < 0n)))) {
        print("  [PASS] audit-r2-h2-thread-then-fold-idempotent");
        return true;
      } else {
        print(("[FAIL] audit-r2-h2-thread-then-fold-idempotent:\n" + o1 + "\n---\n" + o2));
        return null;
      }
    })(),
    xafStUnchanged(
      "audit-r2-m3-internal-sym-arg-blocked",
      "(defmacro pair1 (a) `(cons ,a 1))\n(def f () (cons '__xa_mod_top 1))\n",
      allFold
    ),
    xafStUnchanged(
      "audit-r3-h4-template-user-mac-blocked",
      "(defmacro getv () `v)\n(defmacro or3 (e)\n  `(let ((r# ,e))\n     (if r# r# (list (getv) 0))))\n(def k2 (v c)\n  (let ((v (car c)))\n    (if v v (list (getv) 0))))\n",
      allFold
    ),
    xafStUnchanged(
      "audit-r3-m5-shadowed-thread-step-not-folded",
      "(defmacro inc1 (a) `(+ ,a 1))\n(def f (->> x) (->> x (+ 5 1)))\n",
      allFold
    ),
    xafStUnchanged(
      "audit-r3-l6-internal-sym-template-blocked",
      "(defmacro pair1 (a) `(cons ,a '__xa_mod_top))\n(def f () (cons 1 '__xa_mod_top))\n",
      allFold
    ),
    (() => {
      const sUp = "(def f1 (a) (+ (+ a 10) (+ __XA_FOO 20)))\n(def f2 (b) (+ (+ b 10) (+ __XA_BAR 20)))\n(def f3 (c) (+ (+ c 10) (+ __XA_BAZ 20)))\n(def f4 (d) (+ (+ d 10) (+ __XA_QUX 20)))\n";
      const sBar = "(def f1 (a) (+ (+ a 10) (+ |\\_\\_xa_foo| 20)))\n(def f2 (b) (+ (+ b 10) (+ |\\_\\_xa_bar| 20)))\n(def f3 (c) (+ (+ c 10) (+ |\\_\\_xa_baz| 20)))\n(def f4 (d) (+ (+ d 10) (+ |\\_\\_xa_qux| 20)))\n";
      const [ok1, _o1, t1] = xafDiscoverSources([cons("up.aln", sUp)], dcfgLow);
      const [ok2, _o2, t2] = xafDiscoverSources([cons("bar.aln", sBar)], dcfgLow);
      if ((al_truthy(ok1) && al_truthy(ok2) && (t1 === null) && (t2 === null))) {
        print("  [PASS] audit-r4-h1-upper-bar-internal-sym-discover-blocked");
        return true;
      } else {
        print("[FAIL] audit-r4-h1-upper-bar-internal-sym-discover-blocked");
        return null;
      }
    })(),
    (() => {
      const allDef = [true, true, true, true, null, null];
      return xafAllPass(
        xafStUnchanged(
          "audit-r4-4-cond-bar-t-let-blocked",
          "(def f (a b)\n  (let ((|t| nil))\n    (if a 1 (if b 2 3))))\n",
          allDef
        ),
        xafStUnchanged(
          "audit-r4-4-cond-bar-T-param-blocked",
          "(def f (|T| a b)\n  (if a 1 (if b 2 3)))\n",
          allDef
        ),
        xafStUnchanged(
          "audit-r4-4-cond-bar-t-test-blocked",
          "(def f (a b)\n  (if |t| 1 (if b 2 3)))\n",
          allDef
        ),
        xafStUnchanged(
          "audit-r4-4-fold-iflet-bar-t-blocked",
          "(import macros)\n(def f (x)\n  (let ((|t| x))\n    (if |t| (+ |t| 1) 99)))\n",
          allFold
        ),
        xafStUnchanged(
          "audit-r4-4-fold-iflet-bar-nil-empty-blocked",
          "(import macros)\n(def f (x)\n  (list\n    (let ((|nil| x)) (if |nil| (+ |nil| 1) 99))\n    (let ((|| x)) (if || (+ || 1) 99))))\n",
          allFold
        ),
        xafStCase("audit-rev-h4-bar-pipe-bijective-let", "(def f (x)\n  (let ((|\\|12| x) (|12| 99))\n    (let ((z (+ |\\|12| |12|)))\n      z)))\n", "(def f (x)\n  (let* ((|\\|12| x)\n         (|12| 99)\n         (z (+ |\\|12| |12|)))\n    z))\n", allDef),
        xafStCase("audit-rev-h4-fold-bar-pipe-nil-valid-binder", "(import macros)\n(def f (x)\n  (let ((|\\|nil| x))\n    (if |\\|nil| (+ |\\|nil| 1) 99)))\n", "(import macros)\n(def f (x)\n  (if-let (|\\|nil| x)\n    (+ |\\|nil| 1)\n    99))\n", allFold),
        xafStUnchanged(
          "audit-sol-4-par-let-inner-macro-not-letstar",
          "(defmacro get-x () `x)\n(def main ()\n  (let ((x 10))\n    (let ((x 20) (y (get-x)))\n      (list x y))))\n",
          allDef
        ),
        xafStUnchanged(
          "audit-sol-4-par-let-outer-macro-not-letstar",
          "(defmacro get-x () `x)\n(def main (x)\n  (let ((x 20) (y (get-x)))\n    (let ((z 30))\n      (list x y z))))\n",
          allDef
        )
      );
    })()
  );
}

/** Regression: the in-place writer must refuse hard-linked and read-only files and leave them untouched. */
/** @caps (!io !fs !exec) */
export function xafStAtomicGuards(): unknown {
  const d0 = sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_st.XXXXXX\") && printf %s \"$d\""
    ],
    ""
  );
  const d = nth(1n, d0);
  const setup = sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; cd \"$1\" && printf old > plain && printf old > hl && ln hl hl2 && printf old > ro && chmod 444 ro",
      "_",
      d
    ],
    ""
  );
  const rPlain = sysExec(["/bin/sh", "-c", xafAtomicScript(), "_", (d + "/plain")], "new");
  const rHl = sysExec(["/bin/sh", "-c", xafAtomicScript(), "_", (d + "/hl")], "new");
  const rRo = sysExec(["/bin/sh", "-c", xafAtomicScript(), "_", (d + "/ro")], "new");
  const chk = sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; cd \"$1\" && [ \"$(cat plain)\" = new ] && [ \"$(cat hl)\" = old ] && [ \"$(cat hl2)\" = old ] && [ \"$(cat ro)\" = old ]",
      "_",
      d
    ],
    ""
  );
  const _rm = sysExec(
    ["/bin/sh", "-c", "PATH=/usr/bin:/bin; chmod -R -- u+w \"$1\"; rm -rf -- \"$1\"", "_", d],
    ""
  );
  const ok = (
    al_bool((nth(0n, setup) === 0n)) &&
    (
      al_bool((nth(0n, rPlain) === 0n)) &&
      (
        al_bool((nth(0n, rHl) === 1n)) &&
        (al_bool((nth(0n, rRo) === 1n)) && al_bool((nth(0n, chk) === 0n)))
      )
    )
  );
  if (al_truthy(ok)) {
    print("  [PASS] in-place writer refuses hard-linked and read-only files");
    return true;
  } else {
    print("[FAIL] in-place writer guards (hard link / read-only)");
    return null;
  }
}

/** Regression (Sol #1 + Rev-H1): CLI stdout preserves EOF-only `#!` (exact bytes 23 21) on pipe, file, compound redirect, unlinked fd (0 files created), and socketpair, and separates multi-file stdout. */
/** @caps (!io !fs !exec !try) */
export function xafStShebangEofStdout(): unknown {
  const d0 = sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_sb.XXXXXX\") && printf %s \"$d\""
    ],
    ""
  );
  const d = nth(1n, d0);
  const selfR = xaTry(
    (() => {
      return sysReadlink("/proc/self/exe");
    })
  );
  const selfExe = (
    (al_eq(al_at(selfR, 0n), sym("ok")) &&
      stringp(al_at(selfR, 1n)) &&
      (al_len(al_at(selfR, 1n)) > 0n))
      ? al_at(selfR, 1n)
      : head(sysArgv())
  );
  const fSb = (d + "/shebang.aln");
  const fOk = (d + "/ok.aln");
  const fOut = (d + "/out.bin");
  const fCmp = (d + "/cmp.bin");
  const uDir = (d + "/u");
  const _w1 = writeFile(fSb, "#!");
  const _w2 = writeFile(fOk, "(def f () 1)\n");
  const _mu = sysMkdir(uDir);
  const rPipe = sysExec([selfExe, fSb], "");
  const rFile = sysExec(["/bin/sh", "-c", "\"$1\" \"$2\" > \"$3\"", "_", selfExe, fSb, fOut], "");
  const fileBytes = ((nth(0n, rFile) === 0n) ? readFile(fOut) : "");
  const rCmp = sysExec(
    ["/bin/sh", "-c", "(\"$1\" \"$2\"; printf 'AFTER\\n') > \"$3\"", "_", selfExe, fSb, fCmp],
    ""
  );
  const cmpBytes = ((nth(0n, rCmp) === 0n) ? readFile(fCmp) : "");
  const rUnlk = sysExec(
    [
      "/bin/sh",
      "-c",
      "exec 3<>\"$3/t\"; rm -f -- \"$3/t\"; \"$1\" \"$2\" >&3 || exit 1; cat /proc/self/fd/3; exec 3>&-",
      "_",
      selfExe,
      fSb,
      uDir
    ],
    ""
  );
  const uEntries = sysReaddir(uDir);
  const rSock = sysExec(
    [
      "/bin/sh",
      "-c",
      "if command -v python3 >/dev/null 2>&1; then python3 -c 'import socket,subprocess,sys; a,b=socket.socketpair(); subprocess.run([sys.argv[1],sys.argv[2]],stdout=b,check=True); b.close(); data=a.recv(64); a.close(); sys.exit(0 if data==b\"#!\" else 1)' \"$1\" \"$2\"; else exit 0; fi",
      "_",
      selfExe,
      fSb
    ],
    ""
  );
  const rMulti = sysExec([selfExe, fSb, fOk], "");
  const _rm = sysExec(["/bin/sh", "-c", "PATH=/usr/bin:/bin; rm -rf -- \"$1\"", "_", d], "");
  const ok = (
    al_bool((nth(0n, d0) === 0n)) &&
    (
      al_bool((nth(0n, rPipe) === 0n)) &&
      (
        al_equal(nth(1n, rPipe), "#!") &&
        (
          al_bool((nth(0n, rFile) === 0n)) &&
          (
            al_equal(fileBytes, "#!") &&
            (
              al_bool((nth(0n, rCmp) === 0n)) &&
              (
                al_equal(cmpBytes, "#!AFTER\n") &&
                (
                  al_bool((nth(0n, rUnlk) === 0n)) &&
                  (
                    al_equal(nth(1n, rUnlk), "#!") &&
                    (
                      al_bool((uEntries === null)) &&
                      (
                        al_bool((nth(0n, rSock) === 0n)) &&
                        (al_bool((nth(0n, rMulti) === 0n)) && al_equal(nth(1n, rMulti), "#!\n(def f () 1)\n"))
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
  if (al_truthy(ok)) {
    print("  [PASS] cli-stdout-preserves-eof-only-shebang");
    return true;
  } else {
    print(("[FAIL] cli-stdout-preserves-eof-only-shebang (pipe=" + formatSexp(nth(1n, rPipe)) + " file=" + formatSexp(fileBytes) + " cmp=" + formatSexp(cmpBytes) + " unlk=" + formatSexp(nth(1n, rUnlk)) + " u-ent=" + formatSexp(uEntries) + " sock-rc=" + al_str(nth(0n, rSock)) + " multi=" + formatSexp(nth(1n, rMulti)) + ")"));
    return null;
  }
}

/** Self-test suite verifying Wave 2 Haskell-style typing parity: type aliases, explicit fn type params, and checked `(fn ...)` types. */
/** @caps (!io !fs !exec) */
export function xafRunWave2TypingSelfTests(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  return xafAllPass(
    xafStUnchanged(
      "wave2-type-aliases-top-level",
      ";; Map variable names to integers.\n(type Env (map str i64))\n\n;; Parameterized table alias.\n(type (Table v) (map str v))\n",
      all
    ),
    xafStUnchanged(
      "wave2-type-aliases-skip-fold",
      "(defmacro mk-map (k v) `(map ,k ,v))\n(type Env (map str i64))\n(type (Table v) (map str v))\n(type Pred (fn (i64 str) bool))\n",
      allFold
    ),
    (() => {
      const sDisc = "(type T1 (map str (list i64)))\n(type T2 (map str (list i64)))\n(type T3 (map str (list i64)))\n(type T4 (map str (list i64)))\n";
      const [ok, out, top] = xafDiscoverSources([cons("w2.aln", sDisc)], dcfgLow);
      if ((al_truthy(ok) && (top === null))) {
        print("  [PASS] wave2-type-aliases-skip-discover");
        return true;
      } else {
        print(("[FAIL] wave2-type-aliases-skip-discover:\n" + out));
        return null;
      }
    })(),
    xafStUnchanged(
      "wave2-def-tparams-swap-unchanged",
      ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n",
      all
    ),
    xafStCase("wave2-def-tparams-swap-letstar", ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a)\n  (let ((x (car p)))\n    (let ((y (cdr p)))\n      (cons y x))))\n", ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a)\n  (let* ((x (car p))\n         (y (cdr p)))\n    (cons y x)))\n", all),
    xafStUnchanged("wave2-def-local-tparams-id-unchanged", "(def- (id a) ((x a)) -> a x)\n", all),
    xafStCase("wave2-def-local-tparams-thread", "(def- (pipe-id a) ((x a)) -> a\n  (let* ((y (f1 x))\n         (z (f2 y)))\n    (f3 z)))\n", "(def- (pipe-id a) ((x a)) -> a\n  (->> x\n    f1\n    f2\n    f3))\n", all),
    xafStCase("wave2-defun-and-defun-local-tparams", "(defun (const-fn a b) ((x a) (y b)) -> a\n  (let ((r x))\n    (let ((out r))\n      out)))\n\n(defun-local (apply-fn a b) ((f (fn (a) b)) (x a)) -> b !io\n  (if (null x)\n    (funcall f x)\n    (if (pairp x)\n      (funcall f x)\n      (funcall f x))))\n", "(defun (const-fn a b) ((x a) (y b)) -> a\n  (let* ((r x)\n         (out r))\n    out))\n\n(defun-local (apply-fn a b) ((f (fn (a) b)) (x a)) -> b !io\n  (cond\n    ((null x) (funcall f x))\n    ((pairp x) (funcall f x))\n    (t (funcall f x))))\n", all),
    xafStCase("wave2-checked-fn-types-all-positions", "(type Thunk (fn () i64))\n(type Pred (fn (i64 str) bool))\n(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n\n(def run-thunk ((f (fn () i64))) -> i64\n  (let ((v (funcall f)))\n    (let ((w (+ v 1)))\n      w)))\n\n(def (make-mapper a b) ()\n  -> (fn ((list a)\n          (fn (a) b))\n       (list b))\n  (lambda ((xs (list a)) (f (fn (a) b)))\n    (let (((p (fn (i64 str) bool)) (lambda ((n i64) (s str)) (> n 0))))\n      (let ((ys (map-impl xs f)))\n        ys))))\n", "(type Thunk (fn () i64))\n(type Pred (fn (i64 str) bool))\n(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n\n(def run-thunk ((f (fn () i64))) -> i64\n  (let* ((v (funcall f))\n         (w (+ v 1)))\n    w))\n\n(def (make-mapper a b) ()\n  -> (fn ((list a)\n          (fn (a) b))\n       (list b))\n  (lambda ((xs (list a)) (f (fn (a) b)))\n    (let* (((p (fn (i64 str) bool)) (lambda ((n i64) (s str)) (> n 0)))\n           (ys (map-impl xs f)))\n      ys)))\n", all),
    xafStCase("wave2-module-types-and-generic-defs", "(module w2\n  (export Env Table swap)\n\n  ;; Environment alias.\n  (type Env (map str i64))\n\n  ;; Table alias.\n  (type (Table v) (map str v))\n\n  ;; Swap pair.\n  (def (swap a b) ((p (pair a b))) -> (pair b a)\n    (let ((x (car p)))\n      (let ((y (cdr p)))\n        (cons y x))))\n\n  ;; Internal thunk helper.\n  (defun-local (call0 a) ((f (fn () i64)) (x a)) -> i64\n    (funcall f)))\n", "(module w2\n  (export Env Table swap)\n\n  ;; Environment alias.\n  (type Env (map str i64))\n\n  ;; Table alias.\n  (type (Table v) (map str v))\n\n  ;; Swap pair.\n  (def (swap a b) ((p (pair a b))) -> (pair b a)\n    (let* ((x (car p))\n           (y (cdr p)))\n      (cons y x)))\n\n  ;; Internal thunk helper.\n  (defun-local (call0 a) ((f (fn () i64)) (x a)) -> i64\n    (funcall f)))\n", all),
    xafStUnchanged(
      "wave2-generic-def-shadows-tier1-macro",
      "(import macros)\n(def (when a) ((x a)) -> a x)\n(def f (c)\n  (if c 1 nil))\n",
      allFold
    ),
    xafStCase("wave2-generic-def-registers-local-def", "(import extmod)\n(def (step a) ((x a)) -> a x)\n(def f (acc)\n  (let* ((b (step acc))\n         (c (step b)))\n    (step c)))\n", "(import extmod)\n(def (step a) ((x a)) -> a x)\n(def f (acc)\n  (->> acc\n    step\n    step\n    step))\n", all),
    xafStUnchanged(
      "wave2-ext-import-type-blocks-letstar",
      "(import ext)\n(def f (a)\n  (let ((x 1) (y (type a)))\n    (let ((z 3))\n      (list x y z))))\n",
      all
    ),
    xafStUnchanged(
      "wave2-ext-import-type-blocks-if-let",
      "(import macros)\n(import ext)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) (type))))\n",
      allFold
    ),
    xafStCase("wave2-expr-type-call-formatted-and-folded", "(type Env (map str i64))\n(def type (x) (+ x 1))\n(defmacro inc-type (x) `(type (+ ,x 1)))\n(def f (x)\n  (list\n    (type (let ((a x)) (let ((b (+ a 1))) b)))\n    (type (+ x 1))))\n", "(type Env (map str i64))\n(def type (x) (+ x 1))\n(defmacro inc-type (x) `(type (+ ,x 1)))\n(def f (x)\n  (list\n    (type\n      (let* ((a x)\n             (b (+ a 1)))\n        b))\n    (inc-type x)))\n", allFold),
    xafStDiscRoundtrip("wave2-expr-type-call-discovered", "(def type (x) (+ x 1))\n(def f (a b c d)\n  (list\n    (type (+ a 1))\n    (type (+ b 1))\n    (type (+ c 1))\n    (type (+ d 1))))\n", [true, "auto-mac-", 1n, 15n, null], 4n, 1n, "(defmacro auto-mac-1 (p0)"),
    xafStCase("wave2-multiline-generic-hdr-and-params", "(def (swap a\n           b) ((p (pair a b))\n               (q (pair b a))) -> (pair b a)\n  (let ((x (car p)))\n    (let ((y (cdr p)))\n      (cons y x))))\n\n(module m\n  (def (swap2 a\n              b)\n    ((p (pair a b))\n     (q (pair b a))) -> (pair b a)\n    (let ((x (car p)))\n      (let ((y (cdr p)))\n        (cons y x)))))\n", "(def (swap a\n           b)\n  ((p (pair a b))\n   (q (pair b a))) -> (pair b a)\n  (let* ((x (car p))\n         (y (cdr p)))\n    (cons y x)))\n\n(module m\n  (def (swap2 a\n              b)\n    ((p (pair a b))\n     (q (pair b a))) -> (pair b a)\n    (let* ((x (car p))\n           (y (cdr p)))\n      (cons y x))))\n", all)
  );
}

/** Self-test suite covering N-08 (->> init peeling borrow/uniqueness order and type alias resolution) and N-09 (bar-quoted symbol vs literal distinction). */
/** @caps (!io !fs !exec) */
export function xafRunN08N09SelfTests(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  return xafAllPass(
    xafStCase("n08-no-peel-alias-borrow-order", "(type U (!vec i64))\n(def step1 ((n i64) (v U)) -> U (vec-set v 0 n))\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def good-before-fmt ((v U)) -> (vec i64)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n", "(type U (!vec i64))\n(def step1 ((n i64) (v U)) -> U (vec-set v 0 n))\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def good-before-fmt ((v U)) -> (vec i64)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n", all),
    xafStCase("n08-no-peel-untyped-mid-mentions-sym", "(def f (v)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n", "(def f (v)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n", all),
    xafStCase("n08-no-peel-imported-alias-borrow-and-consume", "(import ext_types)\n(def step1 ((n i64) (v U)) -> U v)\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def- consume ((v U)) -> U v)\n(def f1 ((v U)) -> (vec i64)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n(def- f2 ((v U)) -> (vec i64)\n  (let* ((a (consume v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n", "(import ext_types)\n(def step1 ((n i64) (v U)) -> U v)\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def- consume ((v U)) -> U v)\n(def f1 ((v U)) -> (vec i64)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n(def- f2 ((v U)) -> (vec i64)\n  (->> (consume v)\n    (step2 10)\n    (step3 20)))\n", all),
    xafStCase("n08-no-peel-transitive-and-param-uniq-aliases", "(type A (!vec i64))\n(type B A)\n(type (U a) (!vec a))\n(def- consume1 ((v B)) -> B v)\n(def- consume2 ((v (U i64))) -> (U i64) v)\n(def- use-b ((v B))\n  (let* ((a (consume1 v))\n         (b (g a)))\n    (h b)))\n(def- use-u ((v (U i64)))\n  (let* ((a (consume2 v))\n         (b (g a)))\n    (h b)))\n(def- use-let ()\n  (let* (((w B) (vec 1 2 3))\n         (a (consume1 w))\n         (b (g a)))\n    (h b)))\n", "(type A (!vec i64))\n(type B A)\n(type (U a) (!vec a))\n(def- consume1 ((v B)) -> B v)\n(def- consume2 ((v (U i64))) -> (U i64) v)\n(def- use-b ((v B))\n  (->> (consume1 v)\n    g\n    h))\n(def- use-u ((v (U i64)))\n  (->> (consume2 v)\n    g\n    h))\n(def- use-let ()\n  (let (((w B) (vec 1 2 3)))\n    (->> (consume1 w)\n      g\n      h)))\n", all),
    xafStCase("n08-no-peel-module-scoped-uniq-aliases", "(module m\n  (export U)\n  (type Priv (!vec i64))\n  (type U Priv)\n  (def- consume ((v U)) -> U v)\n  (def- f1 ((v U))\n    (let* ((a (consume v))\n           (b (g a)))\n      (h b)))\n  (def- f2 ((p Priv))\n    (let* ((a (consume p))\n           (b (g a)))\n      (h b))))\n(import m :as mm)\n(def- consume-top ((v mm/U)) -> mm/U v)\n(def- f3 ((v mm/U))\n  (let* ((a (consume-top v))\n         (b (g a)))\n    (h b)))\n", "(module m\n  (export U)\n  (type Priv (!vec i64))\n  (type U Priv)\n  (def- consume ((v U)) -> U v)\n  (def- f1 ((v U))\n    (->> (consume v)\n      g\n      h))\n  (def- f2 ((p Priv))\n    (->> (consume p)\n      g\n      h)))\n(import m :as mm)\n(def- consume-top ((v mm/U)) -> mm/U v)\n(def- f3 ((v mm/U))\n  (->> (consume-top v)\n    g\n    h))\n", all),
    xafStCase("n08-cyclic-alias-safe-and-tparam-shadows-alias", "(type CycA CycB)\n(type CycB CycA)\n(type a (!vec i64))\n(def f-cyc ((x CycA))\n  (let* ((p (g1 x))\n         (q (g2 p)))\n    (g3 q)))\n(def (f-gen a) ((x a)) -> a\n  (let* ((p (g1 x))\n         (q (g2 p)))\n    (g3 q)))\n", "(type CycA CycB)\n(type CycB CycA)\n(type a (!vec i64))\n(def f-cyc ((x CycA))\n  (->> x\n    g1\n    g2\n    g3))\n(def (f-gen a) ((x a)) -> a\n  (->> x\n    g1\n    g2\n    g3))\n", all),
    xafStUnchanged(
      "n09-no-fold-bar-quoted-str-sym-vs-str",
      "(def f ((c1 bool) (c2 bool))\n  (let ((|\"foo\"| 999))\n    (if c1\n      (if c2\n        42\n        |\"foo\"|)\n      \"foo\")))\n",
      all
    ),
    xafStUnchanged(
      "n09-no-fold-bar-num-sym-vs-num",
      "(def f ((c1 bool) (c2 bool))\n  (let ((|123| 999))\n    (if c1\n      (if c2\n        42\n        |123|)\n      123)))\n",
      all
    ),
    xafStUnchanged(
      "n09-no-fold-quoted-bar-str-and-bar-nil",
      "(def f (c1 c2)\n  (list\n    (if c1 (if c2 42 '|\"foo\"|) '\"foo\")\n    (if c1 (if c2 42 '|123|) '123)\n    (if c1 (if c2 42 |nil|) nil)))\n",
      all
    ),
    xafStUnchanged(
      "n09-no-fold-t2-macro-bar-str-vs-str",
      "(defmacro dup (x) `(list ,x ,x))\n(def f ()\n  (let ((|\"foo\"| 999))\n    (list \"foo\" |\"foo\"|)))\n",
      allFold
    ),
    xafStCase("n09-fold-same-str-and-same-bar-sym-literals", "(def f (c1 c2)\n  (list\n    (if c1\n      (if c2\n        42\n        \"foo\")\n      \"foo\")\n    (if c1\n      (if c2\n        42\n        '|x|)\n      'x)\n    (if c1\n      (if c2\n        42\n        |t|)\n      t)))\n", "(def f (c1 c2)\n  (list\n    (if (and c1 c2)\n      42\n      \"foo\")\n    (if (and c1 c2)\n      42\n      'x)\n    (if (and c1 c2)\n      42\n      t)))\n", all),
    (
      al_truthy(xafStUnchanged(
        "n09-nonliteral-bar-x-if-unchanged",
        "(def f (c1 c2 x)\n  (if c1\n    (if c2\n      42\n      |x|)\n    x))\n",
        all
      ))
        ? (() => {
          const [ok, its, _tr] = xafParseCst("\"foo\" |\"foo\"| |\"FOO\"| 123 |123| nil |nil| x |x|");
          const a0 = xafItemNode(nth(0n, its));
          const a1 = xafItemNode(nth(1n, its));
          const a2 = xafItemNode(nth(2n, its));
          const a3 = xafItemNode(nth(3n, its));
          const a4 = xafItemNode(nth(4n, its));
          const a5 = xafItemNode(nth(5n, its));
          const a6 = xafItemNode(nth(6n, its));
          const a7 = xafItemNode(nth(7n, its));
          const a8 = xafItemNode(nth(8n, its));
          const chk = (
            al_truthy(ok)
              ? (
                (!(al_truthy(xafNodeStructEq(a0, a1))))
                  ? (
                    al_truthy(xafNodeStructEq(a1, a2))
                      ? (
                        (!(al_truthy(xafNodeStructEq(a3, a4))))
                          ? ((!(al_truthy(xafNodeStructEq(a5, a6)))) ? xafNodeStructEq(a7, a8) : null)
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          );
          print(((al_truthy(chk) ? "  [PASS] " : "[FAIL] ") + "n09-struct-eq-atom-kinds"));
          return chk;
        })()
        : null
    )
  );
}

/**
 * Self-test suite covering Wave-T7 typing & effect enhancements: typed `lambda` with `-> RetType`,
 * typed `bind`/`mv-let`, effect-polymorphic `(def (f a !e) ... !e)`, `(? T)`, `(tuple ...)`, `(future T)`,
 * `(values ...)`, and 3-arg `(fn ... eff)` across flattening, folding, and macro discovery.
 */
/** @caps (!io !fs !exec) */
export function xafRunWaveT7SelfTests(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  return xafAllPass(
    xafStUnchanged(
      "t7-typed-lambda-unchanged",
      "(def make-fn () -> (fn (i64 any) (? i64))\n  (lambda ((x i64) y) -> (? i64)\n    (if (null y) nil (+ x y))))\n",
      all
    ),
    xafStCase("t7-typed-lambda-letstar-and-header", "(def mk ()\n  (lambda ((x i64) y) -> (tuple i64 str)\n    (let ((a (+ x 1)))\n      (let ((b (* a 2)))\n        #(b \"ok\")))))\n", "(def mk ()\n  (lambda ((x i64) y) -> (tuple i64 str)\n    (let* ((a (+ x 1))\n           (b (* a 2)))\n      #(b \"ok\"))))\n", all),
    xafStCase("t7-typed-lambda-shadowing-safe", "(def f (a b)\n  (list\n    (lambda ((t i64) (x str)) -> i64\n      (if a 1 (if b 2 t)))\n    (lambda ((x t)) -> i64\n      (if a 1 (if b 2 3)))))\n", "(def f (a b)\n  (list\n    (lambda ((t i64) (x str)) -> i64\n      (if a 1 (if b 2 t)))\n    (lambda ((x t)) -> i64\n      (cond\n        (a 1)\n        (b 2)\n        (t 3)))))\n", all),
    xafStCase("t7-typed-bind-and-mvlet-flatten", "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"hi\")\n    (mv-let ((c (? i64)) d) (values a (len b))\n      (let ((x (+ c 1)))\n        (let ((y (+ x d)))\n          y)))))\n", "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"hi\")\n    (mv-let ((c (? i64)) d) (values a (len b))\n      (let* ((x (+ c 1))\n             (y (+ x d)))\n        y))))\n", all),
    xafStCase("t7-typed-bind-shadowing-safe", "(def f (a b)\n  (list\n    (bind ((t i64) (x str)) (values 1 \"a\")\n      (if a 1 (if b 2 t)))\n    (bind ((x t) (y i64)) (values 1 2)\n      (if a 1 (if b 2 3)))))\n", "(def f (a b)\n  (list\n    (bind ((t i64) (x str)) (values 1 \"a\")\n      (if a 1 (if b 2 t)))\n    (bind ((x t) (y i64)) (values 1 2)\n      (cond\n        (a 1)\n        (b 2)\n        (t 3)))))\n", all),
    xafStCase("t7-effect-poly-def-and-3arg-fn", "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n  (let ((x o))\n    (let ((y x))\n      (match y\n        (None None)\n        ((Some v) (Some (funcall f v)))))))\n\n(def (with-io a !e) ((f (fn (a) a (!io !e))) (g (fn () i64 ())) (x a)) -> a (!io !e)\n  (funcall f x))\n", "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n  (let* ((x o)\n         (y x))\n    (match y\n      (None None)\n      ((Some v) (Some (funcall f v))))))\n\n(def (with-io a !e) ((f (fn (a) a (!io !e))) (g (fn () i64 ())) (x a)) -> a (!io !e)\n  (funcall f x))\n", all),
    xafStUnchanged(
      "t7-new-types-no-false-fold",
      "(defmacro mk-tup (a b) `(tuple ,a ,b))\n(type MaybeInt (? i64))\n(type Triple (tuple i64 str bool))\n(type IntFut (future i64))\n(type AnyFut future)\n(type Cb (fn (i64) str !io))\n(type PureCb (fn () i64 ()))\n(type Ret (values i64 str))\n(def f ((x (? i64))) -> (tuple i64 str)\n  (funcall (lambda ((a (? i64))) -> (tuple i64 str) #(1 \"ok\")) x))\n",
      allFold
    ),
    (() => {
      const sDisc = ("(def f ()\n" + "  (list\n" + "    (lambda ((a i64)) -> (tuple i64 str) #(a \"a\"))\n" + "    (lambda ((b str)) -> (tuple i64 str) #(1 b))\n" + "    (lambda ((c i64) (d str)) -> (tuple i64 str) #(c d))\n" + "    (lambda () -> (tuple i64 str) #(0 \"\"))))\n");
      const [ok, out, top] = xafDiscoverSources([cons("t7.aln", sDisc)], dcfgLow);
      if ((al_truthy(ok) && (top === null))) {
        print("  [PASS] t7-typed-lambda-skip-discover");
        return true;
      } else {
        print(("[FAIL] t7-typed-lambda-skip-discover:\n" + out));
        return null;
      }
    })(),
    xafStCase("t7-ext-import-new-types-thread", "(import ext)\n(def step1 ((x (? i64))) -> (? i64) x)\n(def step2 ((x (? i64))) -> (? i64) x)\n(def step3 ((x (? i64))) -> (? i64) x)\n(def f ((x (? i64)) (y (tuple i64 str)) (z (future i64))) -> (? i64)\n  (let* ((a (step1 x))\n         (b (step2 a)))\n    (step3 b)))\n", "(import ext)\n(def step1 ((x (? i64))) -> (? i64) x)\n(def step2 ((x (? i64))) -> (? i64) x)\n(def step3 ((x (? i64))) -> (? i64) x)\n(def f ((x (? i64)) (y (tuple i64 str)) (z (future i64))) -> (? i64)\n  (->> x\n    step1\n    step2\n    step3))\n", all),
    xafStCase("t7-typed-lambda-and-bind-thread", "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"ok\")\n    (funcall\n      (lambda ((x i64) y) -> i64\n        (let* ((p (g1 x))\n               (q (g2 p)))\n          (g3 q)))\n      a\n      b)))\n", "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"ok\")\n    (funcall\n      (lambda ((x i64) y) -> i64\n        (->> x\n          g1\n          g2\n          g3))\n      a\n      b)))\n", all),
    xafStUnchanged(
      "t7-t2-reject-unquote-in-lambda-ret-type",
      "(defmacro m-splice (k) `(lambda (x) -> (tuple ,@k) (+ x ,k)))\n(def f () (lambda (x) -> (tuple ,@k) (+ x 10)))\n",
      allFold
    ),
    xafStUnchanged(
      "w8-fmt1-lambda-ret-mod-local-struct-no-fold",
      "(module m\n  (export run)\n  (struct Box (v str))\n  (defmacro mk (a b)\n    `(lambda (x#) -> Box (if (> x# 0) ,a ,b)))\n  (def (run Box) ((p Box) (q Box)) -> Box\n    (funcall (lambda (x) -> Box (if (> x 0) p q)) 1)))\n",
      allFold
    ),
    xafStUnchanged(
      "w8-fmt1-lambda-ret-compound-mod-local-no-fold",
      "(module m\n  (export run)\n  (struct Box (v str))\n  (defmacro mk (a b)\n    `(lambda (x#) -> (? (list Box)) (if (> x# 0) ,a ,b)))\n  (def (run Box) ((p (? (list Box))) (q (? (list Box)))) -> (? (list Box))\n    (funcall (lambda (x) -> (? (list Box)) (if (> x 0) p q)) 1)))\n",
      allFold
    ),
    xafStUnchanged(
      "w8-fmt2-type-alias-mod-local-no-fold",
      "(module m\n  (export run)\n  (type MyTy str)\n  (defmacro mk (b)\n    `(lambda ((x MyTy)) (if (null x) ,b x)))\n  (def (run MyTy) ((p MyTy) (q MyTy)) -> MyTy\n    (funcall (lambda ((x MyTy)) (if (null x) q x)) p)))\n",
      allFold
    ),
    xafStUnchanged(
      "w8-fmt2-generic-type-alias-mod-local-no-fold",
      "(module m\n  (export run)\n  (type (MyBox a) (list a))\n  (defmacro mk (b)\n    `(lambda ((x (MyBox i64))) (if (null x) ,b x)))\n  (def (run MyBox) ((p (MyBox i64)) (q (MyBox i64))) -> (MyBox i64)\n    (funcall (lambda ((x (MyBox i64))) (if (null x) q x)) p)))\n",
      allFold
    ),
    xafStUnchanged(
      "ffi-extern-c-export-c-cap-preserve",
      "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n(def my-norm ((x f64) (y f64)) -> f64 !ffi\n  (c-hypot x y))\n(def pure-add ((a i64) (b i64)) -> i64\n  (+ a b))\n(export-c \"exact_add\" pure-add ((a i64) (b i64)) -> i64)\n",
      allFold
    ),
    xafStUnchanged(
      "ffi-v2-c-fn-ffi-callback-preserve",
      "(extern-c c-apply \"c_apply\" ((f (c-fn ((a i64) (b i64)) -> i64)) (x i64)) -> i64)\n(def add2 ((a i64) (b i64)) -> i64\n  (+ a b))\n(def run ((x i64)) -> i64 !ffi\n  (let* ((cb (ffi-callback add2 ((a i64) (b i64)) -> i64))\n         (r (c-apply cb x)))\n    (c-apply (ffi-callback add2 ((a i64) (b i64)) -> i64) r)))\n",
      allFold
    )
  );
}

/** Pad a fixture by joining identical lines without hand-unrolling the concatenation. */
// local
function xafStRepeat(n: bigint, line: string, acc: XafStrlist): string {
  if ((n <= 0n)) {
    return bytesConcat(acc);
  } else {
    return xafStRepeat(al_wrap((n - 1n)), line, cons(line, acc));
  }
}

/** Keep byte-exact fixture prefixes shared without using the formatter to build expected output. */
// local
/** @caps !io */
function xafStCaseWithPrefix(name: string, prefix: string, src: string, expected: string, flags: readonly unknown[]): boolean {
  return xafStCase(name, (prefix + src), (prefix + expected), flags);
}

/** Both discovery modes must leave repeated type syntax out of their candidate sets. */
// local
/** @caps !io */
function xafStNoTypeCandidates(name: string, path: string, src: string, low: readonly unknown[], ho: readonly unknown[]): boolean {
  const inputs = [cons(path, src)];
  const [ok1, out1, top1] = xafDiscoverSources(inputs, low);
  const [ok2, out2, top2] = xafDiscoverSources(inputs, ho);
  if ((al_truthy(ok1) && (top1 === null) && al_truthy(ok2) && (top2 === null))) {
    print(("  [PASS] " + name));
    return true;
  } else {
    print(("[FAIL] " + name + ":\n" + out1 + "\n" + out2));
    return null;
  }
}

/**
 * Render a controlled three-step pipeline fixture independent of the formatter under test.
 * Rows are (header input first-binding second-binding keep-first); `keep-first` is true for unpeeled inputs.
 */
// macro
export function xafStThreadTyping(name: unknown, flags: unknown, prelude: unknown, ...defs: readonly unknown[]): unknown {
  const steps = "(def step1 (x) x)\n(def step2 (x) x)\n(def step3 (x) x)\n";
  const build = ((self, rows, src, expected) => {
    if ((rows === null)) {
      return [src, expected];
    } else {
      const row = head(rows);
      const header = head(row);
      const input = head(tail(row));
      const binders = tail(tail(row));
      const b1 = head(binders);
      const b2 = head(tail(binders));
      const keepFirst = head(tail(tail(binders)));
      const before = (header + "\n  (let* ((" + b1 + " (step1 " + input + ")) (" + b2 + " (step2 " + b1 + "))) (step3 " + b2 + ")))\n");
      const after = (header + "\n  (->> " + (al_truthy(keepFirst) ? ("(step1 " + input + ")") : (input + "\n    step1")) + "\n    step2\n    step3))\n");
      return self(self, tail(rows), (src + before), (expected + after));
    }
  });
  const parts = build(build, defs, "", "");
  return [sym("xaf-st-case-with-prefix"), name, [sym("cat"), prelude, steps], head(parts), head(tail(parts)), flags];
}

/**
 * Wave-T9A part 1: unions, typed pids and typed `&rest` stay idempotent, value `or` still flattens,
 * and repeated type syntax is never folded into a user or discovered macro.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT9aFormatFold(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const foldDisc = [null, null, null, null, true, true];
  return xafAllPass(
    xafStCmtOk("t9a-idempotent-unions-pids-rest", (";; Leading doc for union type\n" + "(type IntOrStr (or i64 str))\n" + "(type NestedUnion (or i64 ; int arm\n" + "                      (or str bool) ; nested arm\n" + "                      (pid (or i64 str))))\n" + "(type ComplexU (list (map str (? (fn ((pid (or i64 str))) (or bool str))))))\n" + "(def tell ((p (pid i64)) (n i64)) -> bool !actors\n" + "  (pidp p))\n" + "(def sum-all\n" + "  ((a i64) ; first param\n" + "   ;; rest marker\n" + "   &rest ; eol on rest\n" + "   (xs (list (or i64 (or str bool))))) ; eol on rest param\n" + "  ;; lead before arrow\n" + "  -> (or i64\n" + "         (or str (pid (or i64 bool))))\n" + "  (let ((x a))\n" + "    (let ((y (len xs)))\n" + "      (or x (or y 0)))))\n" + "(def- priv-rest ((x (or i64 str)) &rest (xs (list (pid (or i64 str))))) -> (pid (or i64 str))\n" + "  (car xs))\n" + "(defun old-rest ((a i64) &rest (xs (list i64))) -> i64\n" + "  (let ((s a)) (let ((n (len xs))) (+ s n))))\n" + "(defun-local old-local ((p (pid (or i64 str))) &rest (rs (list (or i64 str)))) -> (or i64 str)\n" + "  (funcall (lambda ((k (or i64 (or str bool))) &rest (ys (list i64))) -> (or i64 str)\n" + "             (or k (or (car ys) 0)))\n" + "    (car rs)))\n" + "(defmacro with-rest (a &rest body)\n" + "  `(let ((x# ,a)) ,@body))\n"), all),
    xafStCase("t9a-or-type-preserved-vs-value-flattened", ("(type NestedU (or i64 (or str bool)))\n" + "(struct Box (v (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n" + "(data Msg (Ping (v (or i64 (or str bool)))))\n" + "(def f ((x (or i64 (or str bool))) &rest (xs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n" + "  (let (((y (or i64 (or str bool))) (or x (or 1 2))))\n" + "    (par-let (((z (or i64 (or str bool))) (or y (or 3 4))))\n" + "      (bind ((w (or i64 (or str bool))) (p (pid (or i64 (or str bool))))) (values z (self))\n" + "        (funcall\n" + "          (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n" + "            (or k (or w (car rs))))\n" + "          w)))))\n"), ("(type NestedU (or i64 (or str bool)))\n" + "(struct Box (v (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n" + "(data Msg (Ping (v (or i64 (or str bool)))))\n" + "(def f ((x (or i64 (or str bool))) &rest (xs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n" + "  (let (((y (or i64 (or str bool))) (or x 1 2)))\n" + "    (par-let (((z (or i64 (or str bool))) (or y 3 4)))\n" + "      (bind ((w (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n" + "        (values z (self))\n" + "        (funcall\n" + "          (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n" + "            (or k w (car rs)))\n" + "          w)))))\n"), all),
    xafStCaseWithPrefix("t9a-no-false-fold-macros", ("(defmacro wrap-or (x) `(or ,x str bool))\n" + "(defmacro wrap-pid (m) `(pid (or ,m str)))\n" + "(defmacro wrap-list (ty) `(list (or ,ty str)))\n" + "(type U1 (or i64 str bool))\n" + "(type P1 (pid (or i64 str)))\n" + "(type L1 (list (or i64 str)))\n" + "(def f ((x (or i64 str bool)) (p (pid (or i64 str))) &rest (xs (list (or i64 str)))) -> (or i64 str bool)\n" + "  (let (((y (or i64 str bool)) x))\n" + "    (bind ((z (or i64 str bool)) (q (pid (or i64 str)))) (values y p)\n" + "      (funcall\n" + "        (lambda ((k (or i64 str bool)) &rest (rs (list (or i64 str)))) -> (pid (or i64 str))\n"), "          (or k str bool))\n        z))))\n", "          (wrap-or k))\n        z))))\n", allFold),
    xafStUnchanged(
      "t9a-no-false-fold-discovered",
      ("(defmacro wrap-or (x) `(or ,x (or str bool)))\n" + "(defmacro wrap-pid (m) `(pid (or ,m str)))\n" + "(defmacro wrap-list (ty) `(list (or ,ty str)))\n" + "(type U1 (or i64 (or str bool)))\n" + "(type P1 (pid (or i64 str)))\n" + "(def f ((x (or i64 (or str bool))) (p (pid (or i64 str))) &rest (xs (list (or i64 str)))) -> (or i64 (or str bool))\n" + "  (let (((y (or i64 (or str bool))) x))\n" + "    (bind ((z (or i64 (or str bool))) (q (pid (or i64 str)))) (values y p)\n" + "      (funcall\n" + "        (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 str)))) -> (pid (or i64 str))\n" + "          q)\n" + "        z))))\n"),
      foldDisc
    )
  );
}

/**
 * Wave-T9A part 2: discovery skips type syntax, Tier-2 rejects unquoted or module-local types and bad
 * `&rest` positions, valid static types still fold, and typed params never thread unsafely.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT9aDiscoverT2(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  const dcfgHo = [true, "auto-mac-", 1n, 15n, true];
  return xafAllPass(
    (() => {
      const sDisc = ("(type U1 (or i64 (or str (pid (or bool i64)))))\n" + "(type U2 (or i64 (or str (pid (or bool i64)))))\n" + "(type U3 (or i64 (or str (pid (or bool i64)))))\n" + "(type U4 (or i64 (or str (pid (or bool i64)))))\n" + "(def f1 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n" + "(def f2 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n" + "(def f3 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n" + "(def f4 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n" + "(def g (p)\n" + "  (list\n" + "    (lambda ((a (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) a)\n" + "    (lambda ((b (or i64 (or str (pid bool)))) &rest (ys (list (or i64 str)))) -> (or i64 (pid str)) b)\n" + "    (lambda ((c (or i64 (or str (pid bool)))) &rest (zs (list (or i64 str)))) -> (or i64 (pid str)) c)\n" + "    (lambda ((d (or i64 (or str (pid bool)))) &rest (ws (list (or i64 str)))) -> (or i64 (pid str)) d)\n" + "    (let (((a (or i64 (or str (pid bool)))) 1)) a)\n" + "    (let (((b (or i64 (or str (pid bool)))) 2)) b)\n" + "    (let (((c (or i64 (or str (pid bool)))) 3)) c)\n" + "    (let (((d (or i64 (or str (pid bool)))) 4)) d)\n" + "    (par-let (((x (or i64 str)) 1) ((y (pid i64)) 2)) (+ x 10))\n" + "    (par-let (((x (or i64 bool)) 1) ((y (pid i64)) 2)) (+ x 10))\n" + "    (par-let (((x (or i64 f64)) 1) ((y (pid i64)) 2)) (+ x 10))\n" + "    (par-let (((x (or i64 sym)) 1) ((y (pid i64)) 2)) (+ x 10))\n" + "    (bind ((a (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 1 p) a)\n" + "    (bind ((b (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 2 p) b)\n" + "    (bind ((c (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 3 p) c)\n" + "    (bind ((d (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 4 p) d)))\n");
      return xafStNoTypeCandidates("t9a-no-false-discover-macros-and-ho", "t9a.aln", sDisc, dcfgLow, dcfgHo);
    })(),
    xafStUnchanged(
      "t9a-t2-reject-unquoted-and-modlocal-types",
      ("(module m\n" + "  (export run)\n" + "  (type MyTy str)\n" + "  (defmacro m-unq-param (ty v) `(lambda ((x (or i64 ,ty))) (+ (+ x 1) (+ ,v 2))))\n" + "  (defmacro m-unq-let (ty v) `(let (((x (or i64 ,ty)) ,v)) (+ (+ x 1) 2)))\n" + "  (defmacro m-unq-rest (ty v) `(lambda ((a i64) &rest (xs (list ,ty))) (+ (+ a (len xs)) (+ ,v 2))))\n" + "  (defmacro m-unq-ret-or (ty v) `(lambda (x) -> (or i64 ,ty) (+ (+ x 1) (+ ,v 2))))\n" + "  (defmacro m-unq-ret-pid (ty v) `(lambda (x) -> (pid ,ty) (+ (+ x 1) (+ ,v 2))))\n" + "  (defmacro m-mod-or (v) `(lambda ((x (or MyTy i64))) (+ (+ x 1) (+ ,v 2))))\n" + "  (defmacro m-mod-pid (v) `(lambda ((p (pid MyTy))) (+ (+ (pidp p) 1) (+ ,v 2))))\n" + "  (defmacro m-mod-rest (v) `(lambda ((a i64) &rest (xs (list MyTy))) (+ (+ a (len xs)) (+ ,v 2))))\n" + "  (def (run MyTy) ((p MyTy)) -> i64\n" + "    (list\n" + "      (lambda ((x (or i64 MyTy))) (+ (+ x 1) (+ 9 2)))\n" + "      (let (((x (or i64 MyTy)) 10)) (+ (+ x 1) 2))\n" + "      (lambda ((a i64) &rest (xs (list MyTy))) (+ (+ a (len xs)) (+ 9 2)))\n" + "      (lambda (x) -> (or i64 MyTy) (+ (+ x 1) (+ 9 2)))\n" + "      (lambda (x) -> (pid MyTy) (+ (+ x 1) (+ 9 2)))\n" + "      (lambda ((x (or MyTy i64))) (+ (+ x 1) (+ 9 2)))\n" + "      (lambda ((p (pid MyTy))) (+ (+ (pidp p) 1) (+ 9 2))))))\n"),
      allFold
    ),
    xafStUnchanged(
      "t9a-t2-reject-invalid-rest-positions",
      ("(defmacro m-bind-rest (v) `(bind ((a i64) &rest (xs (list i64))) (values 1 2) (+ (+ a (len xs)) (+ ,v 2))))\n" + "(defmacro m-bad-rest-pos (v) `(lambda (&rest (xs (list i64)) (a i64)) (+ (+ a (len xs)) (+ ,v 2))))\n" + "(defmacro m-dangling-rest (v) `(lambda ((a i64) &rest) (+ (+ a 1) (+ ,v 2))))\n" + "(defmacro m-unq-match-rest (r v) `(lambda ((a i64) ,r) (+ (+ a 1) (+ ,v 2))))\n" + "(def f ()\n" + "  (list\n" + "    (bind ((a i64) &rest (xs (list i64))) (values 1 2) (+ (+ a (len xs)) (+ 9 2)))\n" + "    (lambda (&rest (xs (list i64)) (a i64)) (+ (+ a (len xs)) (+ 9 2)))\n" + "    (lambda ((a i64) &rest) (+ (+ a 1) (+ 9 2)))\n" + "    (lambda ((a i64) &rest) (+ (+ a 1) (+ 8 2)))))\n"),
      allFold
    ),
    xafStCase("t9a-t2-allow-valid-static-union-pid-rest", ("(defmacro mk-or (v) `(lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ ,v 2))))\n" + "(defmacro mk-pid (v) `(lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p ,v)))\n" + "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n" + "(def f (or pid q)\n" + "  (list\n" + "    (lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ 9 2)))\n" + "    (lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p q))\n" + "    (lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ 9 2)))))\n"), ("(defmacro mk-or (v) `(lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ ,v 2))))\n" + "(defmacro mk-pid (v) `(lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p ,v)))\n" + "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n" + "(def f (or pid q)\n" + "  (list (mk-or 9) (mk-pid q) (mk-rest 9)))\n"), allFold),
    xafStThreadTyping("t9a-ext-import-union-pid-rest-thread", all, "(import ext)\n(type (OrStr a) (or a str))\n", ("(def f-or ((x (or i64 str))) -> (or i64 str)")("x", "a", "b", null), ("(def f-or-ext ((x (or ExtU str))) -> (or ExtU str)")("x", "a", "b", true), ("(def f-or-alias-ext ((x (OrStr ExtU))) -> (OrStr ExtU)")("x", "a", "b", true), ("(def f-or-uniq ((x (or (!vec i64) str))) -> (or (!vec i64) str)")("x", "a", "b", true), ("(def f-pid ((p (pid i64))) -> (pid i64)")("p", "a", "b", null), ("(def f-rest ((a i64) &rest (xs (list i64))) -> (list i64)")("xs", "p", "q", null)),
    xafStUnchanged(
      "t9a-typed-rest-shadowing-safe",
      ("(def f-t ((a i64) &rest (t (list i64))) -> i64\n" + "  (if (= a 1) 10 (if (= a 2) 20 (len t))))\n" + "(def f-or ((a i64) &rest (or (list i64))) -> i64\n" + "  (or a (or 1 2)))\n" + "(def f-lam (a b)\n" + "  (lambda ((x i64) &rest (t (list i64))) -> i64\n" + "    (if a 1 (if b 2 (len t)))))\n"),
      all
    )
  );
}

/**
 * Self-test suite covering Wave-T9A typing features: closed unions `(or ...)`, typed actors `(pid M)`,
 * and typed `&rest` parameters across idempotent formatting, folding, discovery, and Tier-2 safety.
 */
/** @caps (!io !fs !exec) */
export function xafRunWaveT9aSelfTests(): unknown {
  return xafAllPass(xafStT9aFormatFold(), xafStT9aDiscoverT2());
}

/**
 * Wave-T9B part 1: effect-parameterized headers and sized vectors stay idempotent, value forms
 * still flatten, and sized vector types are never folded into user or discovered macros.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT9bFormatFold(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const foldDisc = [null, null, null, null, true, true];
  return xafAllPass(
    xafStCmtOk("t9b-idempotent-effect-params-sized-vecs", (";; Effect-parameterized router and its length-indexed buffers.\n" + "(struct (Router !e) (id i64)) ; eol on struct\n" + "(struct (Route v w !e) ; eol on generic header\n" + "  (k v)\n" + "  (val w))\n" + "(data (Res a !e) (Ok (v a)) (Err (m str)))\n" + "(type (RouteOf a !e) (Route a i64 !e))\n" + "(type RouterIo (Router !io))\n" + "(type Cells (f64-vec 4)) ; four doubles\n" + ";; grid of pairs\n" + "(type Grid (vec (vec i64 2) 3))\n" + "(type Mask (u8-vec 8))\n" + "(type Counts (i64-vec 5))\n" + "(type Mixf (f32-vec 6))\n" + "(type Idx (i32-vec 7))\n" + "(struct Board\n" + "  ;; lead on field\n" + "  (cells (f64-vec 4))\n" + "  (tags (vec str 3))) ; eol on last field\n" + "(def t9b-sum\n" + "  ((b Board) ; the board\n" + "   (r (Router !io))\n" + "   &rest ; eol on rest\n" + "   (cs (list (f64-vec 4)))) ; eol on rest param\n" + "  ;; lead before arrow\n" + "  -> (vec str 3)\n" + "  (let (((xs (vec str 3)) (Board-tags b)))\n" + "    xs))\n" + "(defmacro with-cells (b &rest body)\n" + "  `(let (((cs (f64-vec 4)) (Board-cells ,b))) ,@body))\n"), all),
    xafStCase("t9b-sized-vec-types-preserved-vs-values-flattened", ("(struct (Router !e) (id i64))\n" + "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n" + "(def f ((b Board) (r (Router !io)) (g (vec (vec i64 2) 3))) -> i64\n" + "  (let (((cs (f64-vec 4)) (Board-cells b)))\n" + "    (let (((n (i64-vec 5)) (make-counts cs)))\n" + "      (or (len n) (or (len g) 0)))))\n"), ("(struct (Router !e) (id i64))\n" + "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n" + "(def f ((b Board) (r (Router !io)) (g (vec (vec i64 2) 3))) -> i64\n" + "  (let* (((cs (f64-vec 4)) (Board-cells b))\n" + "         ((n (i64-vec 5)) (make-counts cs)))\n" + "    (or (len n) (len g) 0)))\n"), all),
    xafStCase("t9b-no-false-fold-macros", ("(defmacro wrap-cells (x) `(vec ,x 3))\n" + "(defmacro mk-sized (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n" + "(type Cells (f64-vec 4))\n" + "(type Tags (vec str 3))\n" + "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n" + "  (let (((a (f64-vec 4)) cs))\n" + "    (bind ((b (f64-vec 4)) (q (vec str 3))) (values a ts)\n" + "      (funcall\n" + "        (lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ 9 2)))\n" + "        b))))\n"), ("(defmacro wrap-cells (x) `(vec ,x 3))\n" + "(defmacro mk-sized (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n" + "(type Cells (f64-vec 4))\n" + "(type Tags (vec str 3))\n" + "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n" + "  (let (((a (f64-vec 4)) cs))\n" + "    (bind ((b (f64-vec 4)) (q (vec str 3))) (values a ts)\n" + "      (funcall (mk-sized 9) b))))\n"), allFold),
    xafStUnchanged(
      "t9b-no-false-fold-discovered",
      ("(defmacro wrap-cells (x) `(vec ,x 3))\n" + "(defmacro wrap-f64 (n) `(f64-vec ,n))\n" + "(defmacro wrap-eff (e) `(Router ,e))\n" + "(struct (Router !e) (id i64))\n" + "(type Cells (f64-vec 4))\n" + "(type Tags (vec str 3))\n" + "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n" + "  (let (((a (f64-vec 4)) cs))\n" + "    (+ (len a) (len ts))))\n"),
      foldDisc
    )
  );
}

/**
 * Wave-T9B part 2: discovery skips sized and effect types, Tier-2 folds valid static forms but rejects
 * unquoted lengths and module-local types, and effect-variable params never count as unique.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT9bDiscoverT2(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  const dcfgHo = [true, "auto-mac-", 1n, 15n, true];
  return xafAllPass(
    (() => {
      const sDisc = ("(struct (Router !e) (id i64))\n" + "(type (RouteOf a !e) (Route a i64 !e))\n" + "(type U1 (vec (f64-vec 4) 3))\n" + "(type U2 (vec (f64-vec 4) 3))\n" + "(type U3 (vec (f64-vec 4) 3))\n" + "(type U4 (vec (f64-vec 4) 3))\n" + "(def f1 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n" + "(def f2 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n" + "(def f3 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n" + "(def f4 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n" + "(def g (p)\n" + "  (list\n" + "    (lambda ((a (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at a 0))\n" + "    (lambda ((b (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at b 0))\n" + "    (lambda ((c (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at c 0))\n" + "    (lambda ((d (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at d 0))))\n");
      return xafStNoTypeCandidates("t9b-no-false-discover-macros-and-ho", "t9b.aln", sDisc, dcfgLow, dcfgHo);
    })(),
    xafStCaseWithPrefix("t9b-t2-allow-valid-static-sized-vec-effect-arg", ("(struct (Router !e) (id i64))\n" + "(struct Board (cells (f64-vec 4)))\n" + "(defmacro mk-cells (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n" + "(defmacro mk-tags (v) `(lambda ((ts (vec str 3))) -> (vec str 3) (if (len ts) ts ,v)))\n" + "(defmacro mk-grid (v) `(lambda ((g (vec (vec i64 2) 3))) -> i64 (+ (len g) (+ ,v 2))))\n" + "(defmacro mk-let (v) `(let (((cs (f64-vec 4)) (Board-cells ,v))) (len cs)))\n" + "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list (u8-vec 8)))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n" + "(defmacro mk-eff (v) `(lambda ((r (Router !io))) -> (Router !io) (if ,v r r)))\n" + "(defmacro mk-evar (v) `(lambda ((r (Router !e))) -> i64 (+ (Router-id r) (+ ,v 2))))\n" + "(def f (b q)\n"), ("  (list\n" + "    (lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ 9 2)))\n" + "    (lambda ((ts (vec str 3))) -> (vec str 3) (if (len ts) ts q))\n" + "    (lambda ((g (vec (vec i64 2) 3))) -> i64 (+ (len g) (+ 9 2)))\n" + "    (let (((cs (f64-vec 4)) (Board-cells b))) (len cs))\n" + "    (lambda ((a i64) &rest (xs (list (u8-vec 8)))) -> i64 (+ (+ a (len xs)) (+ 9 2)))\n" + "    (lambda ((r (Router !io))) -> (Router !io) (if q r r))\n" + "    (lambda ((r (Router !e))) -> i64 (+ (Router-id r) (+ 9 2)))))\n"), ("  (list (mk-cells 9)\n" + "    (mk-tags q)\n" + "    (mk-grid 9)\n" + "    (mk-let b)\n" + "    (mk-rest 9)\n" + "    (mk-eff q)\n" + "    (mk-evar 9)))\n"), allFold),
    xafStUnchanged(
      "t9b-t2-reject-unquoted-length-and-modlocal",
      ("(module m\n" + "  (export run)\n" + "  (type MyTy str)\n" + "  (defmacro m-unq-len (n v) `(lambda ((xs (vec i64 ,n))) (+ (+ (len xs) 1) (+ ,v 2))))\n" + "  (defmacro m-unq-elem (ty v) `(lambda ((xs (vec ,ty 3))) (+ (+ (len xs) 1) (+ ,v 2))))\n" + "  (defmacro m-mod-vec (v) `(lambda ((xs (vec MyTy 3))) (+ (+ (len xs) 1) (+ ,v 2))))\n" + "  (defmacro m-mod-cells (v) `(let (((cs (f64-vec 4)) (make-cells MyTy))) (+ (len cs) (+ ,v 2))))\n" + "  (def (run MyTy) ((p MyTy)) -> i64\n" + "    (list\n" + "      (lambda ((xs (vec i64 3))) (+ (+ (len xs) 1) (+ 9 2)))\n" + "      (lambda ((xs (vec MyTy 3))) (+ (+ (len xs) 1) (+ 9 2)))\n" + "      (let (((cs (f64-vec 4)) (make-cells MyTy))) (+ (len cs) (+ 9 2))))))\n"),
      allFold
    ),
    xafStThreadTyping("t9b-effect-var-arg-not-unique-thread", all, ("(struct (Router !e) (id i64))\n" + "(type (RouteOf a !e) (Route a i64 !e))\n" + "(struct (Route v w !e) (k v) (val w))\n"), ("(def f-cells ((c (f64-vec 4))) -> (f64-vec 4)")("c", "a", "b", null), ("(def f-grid ((g (vec (vec i64 2) 3))) -> (vec (vec i64 2) 3)")("g", "a", "b", null), ("(def f-router ((r (Router !io))) -> (Router !io)")("r", "a", "b", null), ("(def f-alias ((r (RouteOf str !io))) -> (RouteOf str !io)")("r", "a", "b", null), ("(def f-uniq ((v (!vec i64))) -> (!vec i64)")("v", "a", "b", true))
  );
}

/**
 * Self-test suite covering Wave-T9B typing features: effect-parameterized `struct`/`data`/`type`
 * headers and their `!io` applications, plus length-indexed vectors `(vec T N)` and
 * `(f64-vec N)`..`(u8-vec N)`, across idempotent formatting, folding, discovery, and Tier-2 safety.
 */
/** @caps (!io !fs !exec) */
export function xafRunWaveT9bSelfTests(): unknown {
  return xafAllPass(xafStT9bFormatFold(), xafStT9bDiscoverT2());
}

/**
 * Wave-T9C part 1: canonical trait/impl and constrained headers stay byte-exact, rebuilt members
 * lay out one per line, long headers stay on the head line, and formatting twice equals once.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT9cLayout(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const sCanon = (";; Total ordering over one type.\n" + "(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (eqv ((x a) (y a)) -> bool))\n" + "\n" + ";; Machine integers order by value.\n" + "(impl (Ord i64)\n" + "  (def cmp ((x i64) (y i64)) -> i64\n" + "    (cond\n" + "      ((fx< x y) -1)\n" + "      ((fx> x y) 1)\n" + "      (t 0)))\n" + "  (def- eqv ((x i64) (y i64)) -> bool (fx= x y)))\n" + "\n" + ";; Pick the larger of two ordered values, tagging the comparison.\n" + "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n" + "  (if (fx> (cmp x y) 0) x y))\n" + "\n" + ";; Equality over one constrained type variable.\n" + "(def (same (a Eq)) ((x a) (y a)) -> bool\n" + "  (eqv x y))\n");
  const sMessyImpl = ("(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (eqv ((x a) (y a)) -> bool))\n" + "\n" + "(impl (Ord i64)\n" + "       (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 (if (fx> x y) 1 0)))\n" + "    (def eqv ((x i64) (y i64)) -> bool (fx= x y)))\n");
  const sMessyImplOut = ("(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (eqv ((x a) (y a)) -> bool))\n" + "\n" + "(impl (Ord i64)\n" + "  (def cmp ((x i64) (y i64)) -> i64\n" + "    (cond\n" + "      ((fx< x y) -1)\n" + "      ((fx> x y) 1)\n" + "      (t 0)))\n" + "  (def eqv ((x i64) (y i64)) -> bool (fx= x y)))\n");
  return xafAllPass(
    xafStUnchanged("t9c-trait-impl-constrained-headers-stable", sCanon, all),
    xafStUnchanged("t9c-trait-impl-constrained-headers-stable-fold", sCanon, allFold),
    xafStCase("t9c-impl-members-reindent-one-per-line", sMessyImpl, sMessyImplOut, all),
    xafStCase("t9c-trait-member-never-collapsed-inline", "(trait (Sh a) (def shw ((x a)) -> str (let ((p (pre x))) (let ((q (post p))) (str q)))))\n", ("(trait (Sh a)\n" + "  (def shw ((x a)) -> str\n" + "    (->> x\n" + "      pre\n" + "      post\n" + "      str)))\n"), all),
    xafStCase("t9c-long-trait-impl-header-stays-on-head-line", ("(impl (Ordering (map str (vec (pair i64 i64) 32)) (list str) i64 bool f64)\n" + "       (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 (if (fx> x y) 1 0))))\n" + "(trait (Ordering (vvvvvvvvvvvvvvvvvvvvvvvvvvvv a) (wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww b) c)\n" + "    (def cmp ((x a) (y b)) -> i64 (let ((p (pre x))) (let ((q (post p))) (fin q)))))\n"), ("(impl (Ordering (map str (vec (pair i64 i64) 32)) (list str) i64 bool f64)\n" + "  (def cmp ((x i64) (y i64)) -> i64\n" + "    (cond\n" + "      ((fx< x y) -1)\n" + "      ((fx> x y) 1)\n" + "      (t 0))))\n" + "(trait (Ordering (vvvvvvvvvvvvvvvvvvvvvvvvvvvv a) (wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww b) c)\n" + "  (def cmp ((x a) (y b)) -> i64\n" + "    (->> x\n" + "      pre\n" + "      post\n" + "      fin)))\n"), all),
    xafStCase("t9c-constrained-header-kept-on-def-line", ("(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n" + "  (let ((c (cmp x y)))\n" + "    (let ((d (sign c)))\n" + "      (if (fx> d 0) x y))))\n" + "(def (same (a Eq)) ((x a) (y a)) -> bool\n" + "  (let ((u (norm x)))\n" + "    (let ((v (norm y)))\n" + "      (eqv u v))))\n"), ("(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n" + "  (let* ((c (cmp x y))\n" + "         (d (sign c)))\n" + "    (if (fx> d 0) x y)))\n" + "(def (same (a Eq)) ((x a) (y a)) -> bool\n" + "  (let* ((u (norm x))\n" + "         (v (norm y)))\n" + "    (eqv u v)))\n"), all),
    (() => {
      const [okf1, chgf1, outf1] = xafFormatSource(sMessyImpl, all);
      const [okf2, chgf2, outf2] = xafFormatSource(outf1, all);
      const [okf3, chgf3, outf3] = xafFormatSource(outf2, all);
      if ((al_truthy(okf1) &&
        al_truthy(okf2) &&
        al_truthy(okf3) &&
        (!(al_equal(outf1, sMessyImpl))) &&
        al_equal(outf2, outf1) &&
        al_equal(outf3, outf1))) {
        print("  [PASS] t9c-format-twice-equals-once");
        return true;
      } else {
        print(("[FAIL] t9c-format-twice-equals-once:\n" + outf1 + "\n--\n" + outf2));
        return null;
      }
    })()
  );
}

/**
 * Wave-T9C part 2: trait/impl syntax is never folded or discovered as a macro call site, while impl
 * member bodies still fold and constrained type params never count as unique.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT9cFoldDiscover(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const foldDisc = [null, null, null, null, true, true];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  const dcfgHo = [true, "auto-mac-", 1n, 15n, true];
  const sTraitImplMacros = ("(defmacro cmp-sig (r)\n" + "  `(cmp ((x a) (y a)) -> ,r))\n" + "(defmacro ord-of (k)\n" + "  `(Ord (map ,k i64)))\n" + "(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (eqv ((x a) (y a)) -> bool))\n" + "(impl (Ord (map str i64))\n" + "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n" + "(def mirror (f)\n" + "  (list (f (cmp ((x a) (y a)) -> i64)) (f (Ord (map str i64)))))\n");
  const sTraitImplMacrosOut = ("(defmacro cmp-sig (r)\n" + "  `(cmp ((x a) (y a)) -> ,r))\n" + "(defmacro ord-of (k)\n" + "  `(Ord (map ,k i64)))\n" + "(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (eqv ((x a) (y a)) -> bool))\n" + "(impl (Ord (map str i64))\n" + "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n" + "(def mirror (f)\n" + "  (list (f (cmp-sig i64)) (f (ord-of str))))\n");
  const sDiscTrait = ("(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (eqv ((x a) (y a)) -> bool))\n" + "(trait (Eq a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (eqv ((x a) (y a)) -> bool))\n" + "(impl (Ord i64)\n" + "  (def c1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n" + "  (def c2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n");
  const sDiscDef = ("(def c1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n" + "(def c2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n");
  return xafAllPass(
    xafStCase("t9c-no-false-fold-macros-trait-impl", sTraitImplMacros, sTraitImplMacrosOut, allFold),
    xafStCase("t9c-no-false-fold-discovered-trait-impl", sTraitImplMacros, sTraitImplMacrosOut, foldDisc),
    xafStUnchanged(
      "t9c-no-fold-whole-trait-impl-form",
      ("(defmacro mk-impl (b)\n" + "  `(impl (Ord i64)\n" + "     (def cmp ((x i64) (y i64)) -> i64 ,b)))\n" + "(defmacro mk-trait (nm)\n" + "  `(trait (,nm a)\n" + "     (cmp ((x a) (y a)) -> i64)\n" + "     (eqv ((x a) (y a)) -> bool)))\n" + "(impl (Ord i64)\n" + "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n" + "(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (eqv ((x a) (y a)) -> bool))\n"),
      allFold
    ),
    xafStCase("t9c-tier2-still-folds-impl-member-body", ("(defmacro inc1 (x)\n" + "  `(+ (* ,x 2) 1))\n" + "(def top-use ((n i64)) -> i64\n" + "  (+ (* n 2) 1))\n" + "(impl (Ord i64)\n" + "  (def cmp ((x i64) (y i64)) -> i64\n" + "    (+ (* x 2) 1)))\n"), ("(defmacro inc1 (x)\n" + "  `(+ (* ,x 2) 1))\n" + "(def top-use ((n i64)) -> i64\n" + "  (inc1 n))\n" + "(impl (Ord i64)\n" + "  (def cmp ((x i64) (y i64)) -> i64\n" + "    (inc1 x)))\n"), allFold),
    (() => {
      const [okd1, outd1, topd1] = xafDiscoverSources([cons("t9c-trait.aln", sDiscTrait)], dcfgLow);
      const [okd2, outd2, topd2] = xafDiscoverSources([cons("t9c-trait.aln", sDiscTrait)], dcfgHo);
      const [okd3, outd3, topd3] = xafDiscoverSources([cons("t9c-def.aln", sDiscDef)], dcfgLow);
      if ((al_truthy(okd1) &&
        (topd1 === null) &&
        al_truthy(okd2) &&
        (topd2 === null) &&
        al_truthy(okd3) &&
        (xafListLen(topd3) === 1n))) {
        print("  [PASS] t9c-no-false-discover-macros-and-ho");
        return true;
      } else {
        print(("[FAIL] t9c-no-false-discover-macros-and-ho:\n" + outd1 + "\n" + outd2 + "\n" + outd3));
        return null;
      }
    })(),
    xafStThreadTyping("t9c-constrained-tparam-is-not-unique", all, "(import other/mod)\n", ("(def (f-plain a) ((c a)) -> a")("c", "p", "q", null), ("(def (f-constrained (a Ord Eq) !e) ((c a)) -> a !e")("c", "p", "q", null))
  );
}

/**
 * Wave-T9C part 3: trait and impl methods shadow same-named Tier-1 and Tier-2 macros, while
 * lexically bound `trait`/`impl` names are still formatted as ordinary calls.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT9cShadowing(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  return xafAllPass(
    xafStCase("t9c-no-fold-t1-shadowed-by-trait-method", ("(import macros)\n" + "(trait (Guard a) (when ((x a)) -> a))\n" + "(impl (Guard i64) (def when ((x i64)) -> i64 x))\n" + "(def (use-it (a Guard)) ((x a)) -> a\n" + "  (if (fx> 1 0) (when x) nil))\n" + "(def (other (a Guard)) ((x a)) -> a\n" + "  (let ((v (lookup x)))\n" + "    (if v (+ v 1) 0)))\n"), ("(import macros)\n" + "(trait (Guard a) (when ((x a)) -> a))\n" + "(impl (Guard i64) (def when ((x i64)) -> i64 x))\n" + "(def (use-it (a Guard)) ((x a)) -> a\n" + "  (if (fx> 1 0) (when x) nil))\n" + "(def (other (a Guard)) ((x a)) -> a\n" + "  (if-let (v (lookup x))\n" + "    (+ v 1)\n" + "    0))\n"), allFold),
    xafStCase("t9c-fold-t1-when-no-trait-shadow", ("(import macros)\n" + "(trait (Guard a) (grd ((x a)) -> a))\n" + "(impl (Guard i64) (def grd ((x i64)) -> i64 x))\n" + "(def (use-it (a Guard)) ((x a)) -> a\n" + "  (if (fx> 1 0) (grd x) nil))\n"), ("(import macros)\n" + "(trait (Guard a) (grd ((x a)) -> a))\n" + "(impl (Guard i64) (def grd ((x i64)) -> i64 x))\n" + "(def (use-it (a Guard)) ((x a)) -> a\n" + "  (when (fx> 1 0) (grd x)))\n"), allFold),
    xafStCaseWithPrefix("t9c-no-fold-t2-macro-shadowed-by-impl-method", ("(defmacro cmp (x y)\n" + "  `(+ (* ,x 2) ,y))\n" + "(defmacro inc1 (x)\n" + "  `(+ (* ,x 3) 1))\n" + "(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64))\n" + "(impl (Ord i64)\n" + "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n" + "(def (use-it (a Ord)) ((x i64) (y i64)) -> i64\n"), "  (list (+ (* x 2) y) (+ (* y 3) 1)))\n", "  (list (+ (* x 2) y) (inc1 y)))\n", allFold),
    xafStUnchanged(
      "t9c-no-fold-t2-shadowed-by-module-trait-method",
      ("(defmacro cmp (x y)\n" + "  `(+ (* ,x 2) ,y))\n" + "(module m\n" + "  (trait (Ord a)\n" + "    (cmp ((x a) (y a)) -> i64))\n" + "  (def use-m ((x i64) (y i64)) -> i64\n" + "    (+ (* x 2) y)))\n" + "(def use-top ((x i64) (y i64)) -> i64\n" + "  (+ (* x 2) y))\n"),
      allFold
    ),
    xafStCase("t9c-lexically-bound-trait-impl-names-still-formatted", ("(def uses-trait-var () -> i64\n" + "  (let ((trait (lambda (x y) (fx+ x y)))\n" + "        (impl (lambda (x y) (fx* x y))))\n" + "    (let ((a (trait 1 (if (fx> 2 1) 3 (if (fx> 1 0) 4 5)))))\n" + "      (impl a 2))))\n"), ("(def uses-trait-var () -> i64\n" + "  (let* ((trait (lambda (x y) (fx+ x y)))\n" + "         (impl (lambda (x y) (fx* x y)))\n" + "         (a\n" + "           (trait 1\n" + "             (cond\n" + "               ((fx> 2 1) 3)\n" + "               ((fx> 1 0) 4)\n" + "               (t 5)))))\n" + "    (impl a 2)))\n"), all)
  );
}

/**
 * Wave-T9C part 4: every impl member spelling and effect-variable member formats, plus W10 regressions
 * for nil params, synthetic dotted nodes, and stream-mode prescan parity.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT9cMembersW10(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  return xafAllPass(
    xafStCase("t9c-impl-member-spellings-and-rest-params", ("(impl (Ex i64)\n" + "  (def m1 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n" + "  (def- m2 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n" + "  (defun m3 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n" + "  (defun-local m4 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n" + "  (def m5 args (let ((p (f1 args))) (let ((q (f2 p))) (f3 q)))))\n"), ("(impl (Ex i64)\n" + "  (def m1 ((x i64)) -> i64\n" + "    (->> x\n" + "      f1\n" + "      f2\n" + "      f3))\n" + "  (def- m2 ((x i64)) -> i64\n" + "    (->> x\n" + "      f1\n" + "      f2\n" + "      f3))\n" + "  (defun m3 ((x i64)) -> i64\n" + "    (->> x\n" + "      f1\n" + "      f2\n" + "      f3))\n" + "  (defun-local m4 ((x i64)) -> i64\n" + "    (->> x\n" + "      f1\n" + "      f2\n" + "      f3))\n" + "  (def m5 args\n" + "    (->> args\n" + "      f1\n" + "      f2\n" + "      f3)))\n"), all),
    xafStCase("t9c-impl-member-effect-var-not-unique", ("(def step1 (x) x)\n" + "(def step2 (x) x)\n" + "(def step3 (x) x)\n" + "(impl (Ord i64)\n" + "  (def (cmp !e) ((r (Box !e))) -> (Box !e) !e\n" + "    (let* ((p (step1 r)) (q (step2 p))) (step3 q))))\n"), ("(def step1 (x) x)\n" + "(def step2 (x) x)\n" + "(def step3 (x) x)\n" + "(impl (Ord i64)\n" + "  (def (cmp !e) ((r (Box !e))) -> (Box !e) !e\n" + "    (->> r\n" + "      step1\n" + "      step2\n" + "      step3)))\n"), all),
    xafStUnchanged(
      "w10-def-nil-params-preserves-return-type-and-contracts",
      ("(defmacro my-vec (a) `(or ,a (vec ,a 4)))\n" + "(def f nil -> (or i64 (vec i64 4))\n" + "  (ensures (if (> result 0) t (if (= result 0) t nil)))\n" + "  (vec 1 2 3 4))\n" + "(def g () -> (fn () (or i64 (vec i64 4)))\n" + "  (lambda nil -> (or i64 (vec i64 4))\n" + "    (vec 1 2 3 4)))\n"),
      allFold
    ),
    xafStCaseWithPrefix("w10-def-nil-params-still-formats-body", "(def f nil -> (or i64 (or str bool))\n  (requires (and (> 1 0) (and (> 2 0) t)))\n", "  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n", "  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all),
    (() => {
      const [_ok, items, _tr] = xafParseCst("(a b . c)");
      const dotNd = xafDiscStripSpans(xafItemNode(head(items)));
      const emitted = xafEmitNode("", dotNd, 0n);
      const ok = al_equal(emitted, "(a b . c)");
      if (al_truthy(ok)) {
        print("  [PASS] w10-emit-synthetic-dot-node");
        return true;
      } else {
        print(("[FAIL] w10-emit-synthetic-dot-node: got=" + emitted));
        return null;
      }
    })(),
    xafStThreadTyping("w10-stream-prescan-def-evar-parity", all, xafStRepeat(60n, ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", null), ("(def (run-e !e) ((r (fn () i64 !e))) -> i64 !e")("r", "p", "q", null))
  );
}

/**
 * Wave T9C self-tests: `trait`/`impl` declarations and constrained generic headers stay byte-exact,
 * lay out one member per line when rebuilt, and are never folded or discovered as macro call sites.
 */
/** @caps (!io !fs !exec) */
export function xafRunWaveT9cSelfTests(): unknown {
  return xafAllPass(xafStT9cLayout(), xafStT9cFoldDiscover(), xafStT9cShadowing(), xafStT9cMembersW10());
}

/**
 * Wave T11 self-tests: `int`/`num` types, `:super` supertraits, default `def` trait methods,
 * and parameterized `impl` headers stay clean, idempotent, and free of false folding or discovery.
 */
/** @caps (!io !fs !exec) */
export function xafRunWaveT11SelfTests(): unknown {
  return xafAllPass(
    xafStT11Types(),
    xafStT11Supertraits(),
    xafStT11ParamImpls(),
    xafStT11Headers(),
    xafStT11Idempotence(),
    xafStT11ImplMembers()
  );
}

/**
 * Wave T11 part 1: `int` and `num` in every type position stay byte-identical, call positions still format
 * and thread, and neither macro folding nor type discovery fires on repeated type syntax.
 */
/** @caps (!io !fs !exec) */
export function xafStT11Types(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  const dcfgHo = [true, "auto-mac-", 1n, 15n, true];
  const sIntNumTypes = ("(type BigInt int)\n" + "(type Qty num)\n" + "(type OptInt (? int))\n" + "(type IntOrStr (or int str))\n" + "(type NumFn (fn (int) num))\n" + "(type IntNumTup (tuple int num))\n" + "(type IntNumVals (values int num))\n" + "(type Containers (pair (list int) (pair (vec num) (pair (map str int) (pvec int)))))\n" + "(struct Ledger (id int) (bal num) (tags (map str int)))\n" + "(struct Counter (val num))\n" + "(data Measure\n" + "  (Exact (n int))\n" + "  (Approx (v num))\n" + "  (Batch (xs (vec num)) (ys (pvec int))))\n" + "(def f1 ((a int) (b num) (c (? int)) (d (or int str))) -> (values int num)\n" + "  (let* (((x int) a)\n" + "         ((y num) b))\n" + "    (values x y)))\n" + "(def- f2 ((xs (list int)) (vs (vec num)) (m (map str int)) (p (pvec int)) (g (fn (int) num))) -> (tuple int num)\n" + "  (bind ((k int) (v num)) (f1 (car xs) (at vs 0) nil (car xs))\n" + "    (mv-let ((u int) (w num)) (values k (funcall g k))\n" + "      (list u w (len m) (len p)))))\n" + "(defun f3 ((x int) &rest (rs (list int))) -> (or int str)\n" + "  (let (((n int) (len rs)))\n" + "    (+ x n)))\n" + "(defun-local f4 ((f (fn (int) num))) -> (fn (int) num)\n" + "  (lambda ((z int)) -> num\n" + "    (funcall f z)))\n" + "(def f5 () -> (fn () int)\n" + "  (lambda nil -> int 0))\n");
  return xafAllPass(
    xafStUnchanged("t11-int-num-all-type-positions-unchanged", sIntNumTypes, all),
    xafStCase("t11-int-call-position-still-formatted-and-threaded", ("(import other/mod)\n" + "(def to-int-chain ((x num)) -> int\n" + "  (let ((a (str x)))\n" + "    (let ((b (int a)))\n" + "      (str b))))\n" + "(def parse-pair ((s str) (n int)) -> (values int num)\n" + "  (let (((v int) (int s)))\n" + "    (let (((w num) (+ v n)))\n" + "      (values v w))))\n"), ("(import other/mod)\n" + "(def to-int-chain ((x num)) -> int\n" + "  (->> x\n" + "    str\n" + "    int\n" + "    str))\n" + "(def parse-pair ((s str) (n int)) -> (values int num)\n" + "  (let* (((v int) (int s))\n" + "         ((w num) (+ v n)))\n" + "    (values v w)))\n"), all),
    xafStCaseWithPrefix("t11-int-num-no-false-fold-macros", ("(defmacro wrap-list (x) `(list (list ,x)))\n" + "(defmacro wrap-vec (x) `(vec (vec ,x)))\n" + "(defmacro wrap-or (x) `(or ,x str bool))\n" + "(defmacro to-int-inc (x) `(+ (int ,x) 1))\n" + "(type IntList (list (list int)))\n" + "(type NumVec (vec (vec num)))\n" + "(type IntOrStr (or int str bool))\n" + "(struct Box (xs (list (list int))) (vs (vec (vec num))) (u (or int str bool)))\n" + "(data Val (IV (n int)) (NV (v num)) (LV (xs (list (list int)))))\n" + "(def f ((a (list (list int))) (b (vec (vec num))) (c (or int str bool)) &rest (rs (list (list int)))) -> (fn (int) num)\n" + "  (let (((y (or int str bool)) c))\n" + "    (bind ((p (list (list int))) (q (vec (vec num)))) (values a b)\n" + "      (lambda ((z int)) -> num\n"), "        (list (+ (int z) 1) (or y str bool))))))\n", "        (list (to-int-inc z) (wrap-or y))))))\n", allFold),
    (() => {
      const sDisc = ("(type T1 (list int))\n" + "(type T2 (list int))\n" + "(type T3 (vec num))\n" + "(type T4 (vec num))\n" + "(type T5 (or int str))\n" + "(type T6 (or int str))\n" + "(type T7 (fn (int) num))\n" + "(type T8 (fn (int) num))\n" + "(def f1 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 1 2))\n" + "(def f2 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 3 4))\n" + "(def f3 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 5 6))\n" + "(def f4 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 7 8))\n" + "(def g ()\n" + "  (list\n" + "    (lambda nil -> (list int) nil)\n" + "    (lambda nil -> (list int) nil)\n" + "    (lambda nil -> (vec num) (vec))\n" + "    (lambda nil -> (vec num) (vec))))\n");
      return xafStNoTypeCandidates("t11-int-num-no-false-discover-macros-and-ho", "t11-types.aln", sDisc, dcfgLow, dcfgHo);
    })()
  );
}

/**
 * Wave T11 part 2: single and multiple `:super` supertrait headers stay unchanged, default trait-method
 * bodies still flatten, header comments survive, and a default method never shadows a macro of the same name.
 */
/** @caps (!io !fs !exec) */
export function xafStT11Supertraits(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const sSuperCanon = ("(trait (Ord a) :super (Eq a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def lt ((x a) (y a)) -> bool\n" + "    (fx< (cmp x y) 0)))\n" + "\n" + "(trait (PrettyOrd a) :super ((Eq a) (Show a))\n" + "  (pord ((x a) (y a)) -> i64)\n" + "  (def show-cmp ((x a) (y a)) -> str\n" + "    (str (pord x y))))\n");
  return xafAllPass(
    xafStUnchanged("t11-supertrait-single-and-multi-unchanged", sSuperCanon, all),
    xafStCase("t11-supertrait-default-method-flattened-bodyless-kept", ("(trait (Ord a) :super (Eq a)\n" + "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n" + "  (def lt ((x a) (y a)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r)))\n" + "  (def sign ((x a) (y a)) -> i64 (if (fx< (cmp x y) 0) -1 (if (fx> (cmp x y) 0) 1 0))))\n" + "(trait (RichOrd a) :super ((Eq a) (Show a))\n" + "  (rcmp ((x a) (y a)) -> i64)\n" + "  (def pipe ((x a)) -> str (let ((p (f1 x))) (let ((q (f2 p))) (f3 q)))))\n"), ("(trait (Ord a) :super (Eq a)\n" + "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n" + "  (def lt ((x a) (y a)) -> bool\n" + "    (let* ((c (cmp x y))\n" + "           (r (fx< c 0)))\n" + "      r))\n" + "  (def sign ((x a) (y a)) -> i64\n" + "    (cond\n" + "      ((fx< (cmp x y) 0) -1)\n" + "      ((fx> (cmp x y) 0) 1)\n" + "      (t 0))))\n" + "(trait (RichOrd a) :super ((Eq a) (Show a))\n" + "  (rcmp ((x a) (y a)) -> i64)\n" + "  (def pipe ((x a)) -> str\n" + "    (->> x\n" + "      f1\n" + "      f2\n" + "      f3)))\n"), all),
    xafStCase("t11-supertrait-header-comments-preserved", ("(trait (Ord a) :super (Eq a) ; extends Eq\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def lt ((x a) (y a)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r))))\n" + "(trait (ShowOrd a)\n" + "  ;; requires both Eq and Show\n" + "  :super ((Eq a) (Show a))\n" + "  (def tag ((x a)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q)))))\n"), ("(trait (Ord a) :super (Eq a) ; extends Eq\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def lt ((x a) (y a)) -> bool\n" + "    (let* ((c (cmp x y))\n" + "           (r (fx< c 0)))\n" + "      r)))\n" + "(trait (ShowOrd a)\n" + "  ;; requires both Eq and Show\n" + "  :super ((Eq a) (Show a))\n" + "  (def tag ((x a)) -> i64\n" + "    (->> x\n" + "      f1\n" + "      f2\n" + "      f3)))\n"), all),
    xafStCase("t11-default-trait-method-shadows-t1-and-t2-not-super", ("(import macros)\n" + "(defmacro lt (a b) `(< (* ,a 2) ,b))\n" + "(defmacro clone (x) `(+ (* ,x 3) 1))\n" + "(trait (Guard a) :super (Clone a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def when ((x a)) -> a x)\n" + "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n" + "(def use-sites ((x i64) (y i64)) -> (list any)\n" + "  (list\n" + "    (if (fx> x 0) (when x) nil)\n" + "    (let ((v (lookup x)))\n" + "      (if v (+ v 1) 0))\n" + "    (< (* x 2) y)\n" + "    (+ (* x 3) 1)))\n"), ("(import macros)\n" + "(defmacro lt (a b) `(< (* ,a 2) ,b))\n" + "(defmacro clone (x) `(+ (* ,x 3) 1))\n" + "(trait (Guard a) :super (Clone a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def when ((x a)) -> a x)\n" + "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n" + "(def use-sites ((x i64) (y i64)) -> (list any)\n" + "  (list (if (fx> x 0) (when x) nil)\n" + "    (if-let (v (lookup x))\n" + "      (+ v 1)\n" + "      0)\n" + "    (< (* x 2) y)\n" + "    (clone x)))\n"), allFold)
  );
}

/**
 * Wave T11 part 3: parameterized `impl` headers stay unchanged while their member bodies transform, an empty
 * parameterized impl is kept, and no trait or impl name is mistaken for a macro or a type parameter.
 */
/** @caps (!io !fs !exec) */
export function xafStT11ParamImpls(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  return xafAllPass(
    xafStCase("t11-param-impl-headers-unchanged-bodies-transformed", ("(struct (Box a) (val a))\n" + "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (if (null xs) -1 (if (null ys) 1 0))))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 (let ((u (f1 p1))) (let ((v (f2 u))) (f3 v)))))\n" + "(impl ((a Ord)) (Ord (Box a))\n" + "  (def cmp ((x (Box a)) (y (Box a))) -> i64 (let ((vx (Box-val x))) (let ((vy (Box-val y))) (cmp vx vy)))))\n" + "(impl (a) (Show (Tree a))\n" + "  (def show ((t (Tree a))) -> str (let ((s (to-str t))) (let ((r (wrap s))) r))))\n"), ("(struct (Box a) (val a))\n" + "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n" + "    (cond\n" + "      ((null xs) -1)\n" + "      ((null ys) 1)\n" + "      (t 0))))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n" + "    (->> p1\n" + "      f1\n" + "      f2\n" + "      f3)))\n" + "(impl ((a Ord)) (Ord (Box a))\n" + "  (def cmp ((x (Box a)) (y (Box a))) -> i64\n" + "    (let* ((vx (Box-val x))\n" + "           (vy (Box-val y)))\n" + "      (cmp vx vy))))\n" + "(impl (a) (Show (Tree a))\n" + "  (def show ((t (Tree a))) -> str\n" + "    (let* ((s (to-str t))\n" + "           (r (wrap s)))\n" + "      r)))\n"), all),
    xafStCase("t11-param-impl-empty-and-no-false-trait-shadow", ("(struct Counter (val num))\n" + "(defmacro ord (x) `(+ (* ,x 2) 1))\n" + "(defmacro cmp (x y) `(- (* ,x 3) ,y))\n" + "(defmacro Counter-num (x) `(+ ,x 99))\n" + "(impl ((a Ord)) (Ord (list a)))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n" + "(def f ((x i64) (y i64)) -> (list i64)\n" + "  (list (+ (* x 2) 1) (- (* x 3) y) (+ x 99)))\n"), ("(struct Counter (val num))\n" + "(defmacro ord (x) `(+ (* ,x 2) 1))\n" + "(defmacro cmp (x y) `(- (* ,x 3) ,y))\n" + "(defmacro Counter-num (x) `(+ ,x 99))\n" + "(impl ((a Ord)) (Ord (list a)))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n" + "(def f ((x i64) (y i64)) -> (list i64)\n" + "  (list (ord x) (- (* x 3) y) (Counter-num x)))\n"), allFold),
    xafStCase("t11-tparam-in-trait-default-and-param-impl-not-unique", ("(import other/mod)\n" + "(def step1 (x) x)\n" + "(def step2 (x) x)\n" + "(def step3 (x) x)\n" + "(trait (Ord a) :super (Eq a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def norm ((x a)) -> a\n" + "    (let* ((p (step1 x)) (q (step2 p))) (step3 q))))\n" + "(impl ((a Ord)) (Ord (Box a))\n" + "  (def cmp ((x a) (y a)) -> i64\n" + "    (let* ((p (step1 x)) (q (step2 p))) (step3 q))))\n"), ("(import other/mod)\n" + "(def step1 (x) x)\n" + "(def step2 (x) x)\n" + "(def step3 (x) x)\n" + "(trait (Ord a) :super (Eq a)\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def norm ((x a)) -> a\n" + "    (->> x\n" + "      step1\n" + "      step2\n" + "      step3)))\n" + "(impl ((a Ord)) (Ord (Box a))\n" + "  (def cmp ((x a) (y a)) -> i64\n" + "    (->> x\n" + "      step1\n" + "      step2\n" + "      step3)))\n"), all)
  );
}

/**
 * Wave T11 part 4: macro folding inside trait and parameterized impl headers folds only real call sites, and
 * neither discovery mode proposes a candidate from a repeated supertrait header or default-method body.
 */
/** @caps (!io !fs !exec) */
export function xafStT11Headers(): unknown {
  const allFold = [true, true, true, true, true, null];
  const foldDisc = [null, null, null, null, true, true];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  const dcfgHo = [true, "auto-mac-", 1n, 15n, true];
  return xafAllPass(
    (() => {
      const sHdrFold = ("(defmacro super-eq (a) `(Eq (list ,a)))\n" + "(defmacro ord-list (a) `(Ord (list ,a)))\n" + "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n" + "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" + "(trait (Ord a) :super (Eq (list a))\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def bump ((x i64)) -> i64 (+ (* x 2) 1)))\n" + "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n" + "  (rcmp ((x a) (y a)) -> i64))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (+ (* (len xs) 2) 1)))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n" + "(def mirror (f)\n" + "  (list (f (Eq (list a))) (f (Ord (list a))) (f (Ord (pair a b)))))\n");
      const sHdrFoldOut = ("(defmacro super-eq (a) `(Eq (list ,a)))\n" + "(defmacro ord-list (a) `(Ord (list ,a)))\n" + "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n" + "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" + "(trait (Ord a) :super (Eq (list a))\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def bump ((x i64)) -> i64\n" + "    (inc1 x)))\n" + "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n" + "  (rcmp ((x a) (y a)) -> i64))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n" + "    (inc1 (len xs))))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n" + "(def mirror (f)\n" + "  (list (f (super-eq a)) (f (ord-list a)) (f (ord-pair a b))))\n");
      const sHdrDiscOut = ("(defmacro super-eq (a) `(Eq (list ,a)))\n" + "(defmacro ord-list (a) `(Ord (list ,a)))\n" + "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n" + "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" + "(trait (Ord a) :super (Eq (list a))\n" + "  (cmp ((x a) (y a)) -> i64)\n" + "  (def bump ((x i64)) -> i64 (+ (* x 2) 1)))\n" + "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n" + "  (rcmp ((x a) (y a)) -> i64))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (+ (* (len xs) 2) 1)))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n" + "(def mirror (f)\n" + "  (list (f (super-eq a)) (f (ord-list a)) (f (ord-pair a b))))\n");
      const [ok1, _c1, out1] = xafFormatSource(sHdrFold, allFold);
      const [ok2, _c2, out2] = xafFormatSource(sHdrFold, foldDisc);
      if ((al_truthy(ok1) && al_equal(out1, sHdrFoldOut) && al_truthy(ok2) && al_equal(out2, sHdrDiscOut))) {
        print("  [PASS] t11-no-false-fold-macros-and-discovered-new-headers");
        return true;
      } else {
        print(("[FAIL] t11-no-false-fold-macros-and-discovered-new-headers:\n" + out1 + "\n--\n" + out2));
        return null;
      }
    })(),
    (() => {
      const sDiscHdrs = ("(trait (Ord1 a) :super (Eq a)\n" + "  (c1 ((x a) (y a)) -> i64)\n" + "  (def d1 ((x a) (y a)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n" + "(trait (Ord2 a) :super ((Eq a) (Show a))\n" + "  (c2 ((x a) (y a)) -> i64)\n" + "  (def d2 ((x a) (y a)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def m1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def m2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n");
      return xafStNoTypeCandidates("t11-no-false-discover-new-headers-and-defaults", "t11-hdrs.aln", sDiscHdrs, dcfgLow, dcfgHo);
    })()
  );
}

/**
 * Wave T11 part 5: formatting every construct of the wave twice equals formatting it once, with and without
 * folding, and stream mode over a padded source agrees byte for byte with the whole-file run.
 */
/** @caps (!io !fs !exec) */
export function xafStT11Idempotence(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const sIdempAll = ("(type Qty num)\n" + "(type IntPair (tuple int num))\n" + "(struct (Box a) (val a) (cnt int) (wt num))\n" + "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n" + "(trait (Ord a) :super (Eq a)\n" + "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n" + "  (def lt ((x a) (y a)) -> bool\n" + "    (let ((c (cmp x y)))\n" + "      (let ((r (fx< c 0)))\n" + "        r))))\n" + "(trait (RichOrd a) :super ((Eq a) (Show a))\n" + "  (rcmp ((x a) (y a)) -> int)\n" + "  (def rtag ((x a) (y a)) -> int\n" + "    (if (fx< (rcmp x y) 0) -1 (if (fx> (rcmp x y) 0) 1 0))))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n" + "    (let ((n (len xs)))\n" + "      (let ((m (len ys)))\n" + "        (fx- n m)))))\n" + "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n" + "    (let ((a1 (step1 p1)))\n" + "      (let ((a2 (step2 a1)))\n" + "        (step3 a2)))))\n" + "(impl ((a Ord)) (Ord (Box a))\n" + "  (def cmp ((x (Box a)) (y (Box a))) -> i64\n" + "    (let ((vx (Box-val x)))\n" + "      (let ((vy (Box-val y)))\n" + "        (cmp vx vy)))))\n" + "(def parse-num ((s str) (k num)) -> int\n" + "  (let ((n (int s)))\n" + "    (let ((m (+ n k)))\n" + "      (int m))))\n");
  return xafAllPass(
    (() => {
      const [ok1, _c1, out1] = xafFormatSource(sIdempAll, all);
      const [ok2, chg2, out2] = xafFormatSource(out1, all);
      const [ok3, chg3, out3] = xafFormatSource(out2, all);
      const [okf1, _cf1, outf1] = xafFormatSource(sIdempAll, allFold);
      const [okf2, chgf2, outf2] = xafFormatSource(outf1, allFold);
      if ((al_truthy(ok1) &&
        al_truthy(ok2) &&
        al_truthy(ok3) &&
        al_truthy(okf1) &&
        al_truthy(okf2) &&
        (!(al_equal(out1, sIdempAll))) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1) &&
        (!al_truthy(chg3)) &&
        al_equal(out3, out1) &&
        (!al_truthy(chgf2)) &&
        al_equal(outf2, outf1))) {
        print("  [PASS] t11-idempotent-twice-equals-once-all-constructs");
        return true;
      } else {
        print(("[FAIL] t11-idempotent-twice-equals-once-all-constructs:\n" + out1 + "\n--\n" + out2));
        return null;
      }
    })(),
    (() => {
      const pad = xafStRepeat(60n, ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", null);
      const bigSrc = (pad + sIdempAll);
      const [ok1, chg1, out1] = xafFormatSource(bigSrc, all);
      const [ok2, chg2, out2] = xafFormatSource(out1, all);
      const [okSm, _cs, outSm] = xafFormatSource(sIdempAll, all);
      if ((al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_truthy(okSm) &&
        al_equal(out1, (pad + outSm)) &&
        al_equal(out2, out1))) {
        print("  [PASS] t11-stream-mode-parity-all-constructs");
        return true;
      } else {
        print(("[FAIL] t11-stream-mode-parity-all-constructs:\n" + out1));
        return null;
      }
    })()
  );
}

/**
 * Wave T11 part 6: a macro call or a non-`def` form as an impl's first member stays a member rather than
 * becoming a header item, and every parameterized impl cons shape is classified the same way on a reformat.
 */
/** @caps (!io !fs !exec) */
export function xafStT11ImplMembers(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    (() => {
      const sIn = ("(defmacro gen-cmp (x) `(def cmp ((a i64) (b i64)) -> i64 ,x))\n" + "(impl (Ord i64)\n" + "  (gen-cmp (let ((u (f1 1))) (let ((v (f2 u))) (f3 v))))\n" + "  (def lt ((x i64) (y i64)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r))))\n");
      const sOut = ("(defmacro gen-cmp (x) `(def cmp ((a i64) (b i64)) -> i64 ,x))\n" + "(impl (Ord i64)\n" + "  (gen-cmp (let ((u (f1 1))) (let ((v (f2 u))) (f3 v))))\n" + "  (def lt ((x i64) (y i64)) -> bool\n" + "    (let* ((c (cmp x y))\n" + "           (r (fx< c 0)))\n" + "      r)))\n");
      const [ok1, chg1, out1] = xafFormatSource(sIn, all);
      const [ok2, chg2, out2] = xafFormatSource(out1, all);
      if ((al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_equal(out1, sOut) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1))) {
        print("  [PASS] t11-concrete-impl-macro-first-member-stays-member");
        return true;
      } else {
        print(("[FAIL] t11-concrete-impl-macro-first-member-stays-member:\n" + out1));
        return null;
      }
    })(),
    (() => {
      const sIn = ("(impl (Ord Pt)\n" + "  (with-defaults (cmp eqv))\n" + "  (def lt ((x Pt) (y Pt)) -> bool (if (fx< (cmp x y) 0) t (if (fx> (cmp x y) 0) nil nil))))\n" + "(impl (Ord (Box i64))\n" + "  (note-impl \"box\")\n" + "  (def cmp ((x (Box i64)) (y (Box i64))) -> i64 (let ((a (Box-val x))) (let ((b (Box-val y))) (fx- a b)))))\n");
      const sOut = ("(impl (Ord Pt)\n" + "  (with-defaults (cmp eqv))\n" + "  (def lt ((x Pt) (y Pt)) -> bool\n" + "    (cond\n" + "      ((fx< (cmp x y) 0) t)\n" + "      ((fx> (cmp x y) 0) nil)\n" + "      (t nil))))\n" + "(impl (Ord (Box i64))\n" + "  (note-impl \"box\")\n" + "  (def cmp ((x (Box i64)) (y (Box i64))) -> i64\n" + "    (let* ((a (Box-val x))\n" + "           (b (Box-val y)))\n" + "      (fx- a b))))\n");
      const [ok1, chg1, out1] = xafFormatSource(sIn, all);
      const [ok2, chg2, out2] = xafFormatSource(out1, all);
      if ((al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_equal(out1, sOut) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1))) {
        print("  [PASS] t11-concrete-impl-nondef-first-member-stays-member");
        return true;
      } else {
        print(("[FAIL] t11-concrete-impl-nondef-first-member-stays-member:\n" + out1));
        return null;
      }
    })(),
    (() => {
      const sIn = ("(defmacro gen-eq (x) `(def eqv ((a (list t)) (b (list t))) -> bool ,x))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (gen-eq t)\n" + "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (let ((n (len xs))) (let ((m (len ys))) (fx- n m)))))\n" + "(impl ((a m/Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 (let ((u (f1 p1))) (let ((v (f2 u))) (f3 v)))))\n" + "(impl ((a)) (Show (Box a))\n" + "  (def show ((x (Box a))) -> str (let ((s (to-str x))) (let ((r (wrap s))) r))))\n" + "(impl (a) (Show (Tree a))\n" + "  (def show ((t (Tree a))) -> str (let ((s (to-str t))) (let ((r (wrap s))) r))))\n");
      const sOut = ("(defmacro gen-eq (x) `(def eqv ((a (list t)) (b (list t))) -> bool ,x))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (gen-eq t)\n" + "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n" + "    (let* ((n (len xs))\n" + "           (m (len ys)))\n" + "      (fx- n m))))\n" + "(impl ((a m/Ord) (b Ord)) (Ord (pair a b))\n" + "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n" + "    (->> p1\n" + "      f1\n" + "      f2\n" + "      f3)))\n" + "(impl ((a)) (Show (Box a))\n" + "  (def show ((x (Box a))) -> str\n" + "    (let* ((s (to-str x))\n" + "           (r (wrap s)))\n" + "      r)))\n" + "(impl (a) (Show (Tree a))\n" + "  (def show ((t (Tree a))) -> str\n" + "    (let* ((s (to-str t))\n" + "           (r (wrap s)))\n" + "      r)))\n");
      const [ok1, chg1, out1] = xafFormatSource(sIn, all);
      const [ok2, chg2, out2] = xafFormatSource(out1, all);
      if ((al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_equal(out1, sOut) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1))) {
        print("  [PASS] t11-param-impl-cons-shape-classified-and-idempotent");
        return true;
      } else {
        print(("[FAIL] t11-param-impl-cons-shape-classified-and-idempotent:\n" + out1));
        return null;
      }
    })()
  );
}

/**
 * Core self-test part 1: let/thread/cond/and rewrites, shadowing and quote guards, and comment
 * preservation across every rewritten form.
 */
// local
/** @caps (!io !fs !exec) */
function xafStCoreRewrites(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStCase("nested-let-to-letstar", "(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n", "(def f (x)\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (+ a b)))\n", all),
    xafStCase("buf-chain-to-thread", "(def emit (acc)\n  (let ((buf (xa-op1 \"label\" \"L1\" acc)))\n    (let ((buf (xa-op2 \"and-ri\" 1 31 buf)))\n      (xa-rt-epi-onto buf))))\n", "(def emit (acc)\n  (->> acc\n    (xa-op1 \"label\" \"L1\")\n    (xa-op2 \"and-ri\" 1 31)\n    xa-rt-epi-onto))\n", all),
    xafStCase("linear-renamed-chain-to-thread", "(def emit2 (mod)\n  (let ((m1 (xa-cmod-emit (list 1 11 0) mod)))\n    (let ((m2 (xa-cmod-emit (list 2 10 4 0) m1)))\n      (xa-cmod-emit (list 3 4 0 2) m2))))\n", "(def emit2 (mod)\n  (->> mod\n    (xa-cmod-emit (list 1 11 0))\n    (xa-cmod-emit (list 2 10 4 0))\n    (xa-cmod-emit (list 3 4 0 2))))\n", all),
    xafStCase("preserve-comments-in-thread", "(def emitc (acc)\n  ;; start\n  (let ((buf (xa-op1 \"label\" \"L1\" acc)))\n    ;; middle\n    (let ((buf (xa-op2 \"and-ri\" 1 31 buf)))\n      ;; end\n      (xa-op1 \"jmp\" \"done\" buf))))\n", "(def emitc (acc)\n  ;; start\n  (->> acc\n    (xa-op1 \"label\" \"L1\")\n    ;; middle\n    (xa-op2 \"and-ri\" 1 31)\n    ;; end\n    (xa-op1 \"jmp\" \"done\")))\n", all),
    xafStCase("elseif-to-cond", "(def g (x)\n  (if (= x 1)\n    10\n    (if (= x 2)\n      20\n      30)))\n", "(def g (x)\n  (cond\n    ((= x 1) 10)\n    ((= x 2) 20)\n    (t 30)))\n", all),
    xafStCase("then-guard-to-and", "(def h (a b)\n  (if a\n    (if b\n      42\n      nil)\n    nil))\n", "(def h (a b)\n  (if (and a b)\n    42\n    nil))\n", all),
    xafStUnchanged(
      "no-corrupt-par-let-shadow",
      "(def s (a)\n  (let ((a 1) (b a))\n    (let ((c (+ a b)))\n      c)))\n",
      all
    ),
    xafStUnchanged(
      "no-cond-when-t-shadowed",
      "(def st (t x)\n  (if (= x 1)\n    10\n    (if (= x 2)\n      20\n      t)))\n",
      all
    ),
    xafStCase("no-thread-when-double-use", "(def dbl (acc)\n  (let ((b (f acc)))\n    (let ((b (g b b)))\n      (h b))))\n", "(def dbl (acc)\n  (let* ((b (f acc))\n         (b (g b b)))\n    (h b)))\n", all),
    xafStUnchanged(
      "skip-quoted-code",
      "(def q ()\n  '(let ((a 1)) (let ((b 2)) (if a (if b 1 2) 3))))\n",
      all
    ),
    xafStCase("no-peel-impure-init-order", "(def ord (a)\n  (let ((b (f (err1 a) (err2 a))))\n    (let ((b (g b)))\n      (h b))))\n", "(def ord (a)\n  (->> (f (err1 a) (err2 a))\n    g\n    h))\n", all),
    xafStCase("nested-call-unwrap-in-thread", "(def nest (acc)\n  (let ((buf (xa-rt-data-q \"a\" 0 acc)))\n    (let ((buf (xa-rt-data-q \"c\" 0 (xa-rt-data-q \"b\" 0 buf))))\n      (xa-rt-data-q \"d\" 0 buf))))\n", "(def nest (acc)\n  (->> acc\n    (xa-rt-data-q \"a\" 0)\n    (xa-rt-data-q \"b\" 0)\n    (xa-rt-data-q \"c\" 0)\n    (xa-rt-data-q \"d\" 0)))\n", all),
    xafStCase("flatten-nested-and-or", "(def ao (a b c d)\n  (and a (and b (or c (or d nil)))))\n", "(def ao (a b c d)\n  (and a b (or c d nil)))\n", all),
    xafStUnchanged("no-splice-empty-and", "(def ea (a)\n  (and a (and)))\n", all),
    xafStUnchanged("quote-delim-after-atom", "(def q2 (a)\n  (list a'(if c1 (if c2 1 2) 3)))\n", all),
    xafStCmtOk("head-item-comment-preserved", "(def ; head-cmt\n  f (x)\n  (let ((a x))\n    (let ((b a))\n      b)))\n", all),
    xafStCmtOk("elseif-els-eol-and-trail-order", "(def f (x)\n  (if (= x 1)\n    10 ; thn1\n    (if (= x 2)\n      20\n      30 ; inner-els\n      ; inner-trail\n      ) ; els-eol\n    ; outer-trail\n    ))\n", all),
    xafStCmtOk("let-bnds-eol-and-trail-order", "(def f (x)\n  (let ((a x)) ; outer-bnds-eol\n    (let ((b a)) ; inner-bnds-eol\n      (+ a b)\n      ; inner-trail\n      )\n    ; outer-trail\n    ))\n", all),
    xafStCmtOk("thread-bnds-eol-and-trail-preserved", "(def f (acc)\n  (let ((buf (g1 acc))) ; b1-eol\n    (let ((buf (g2 buf))) ; b2-eol\n      (g3 buf)\n      ; t-inner\n      )\n    ; t-outer\n    ))\n", all),
    xafStCmtOk("if-and-andor-comments-preserved", "(def f (a b c)\n  (list\n    (if a ; tst1-eol\n      (if b ; tst2-eol\n        42\n        nil)\n      nil)\n    (and a (and ; spliced-hd\n      b c ; inner-trail\n      ) ; outer-trail\n      )))\n", all),
    xafAllPass(
      xafStCmtOk("nested-quote-comment", "(def nq ()\n  ' ; q1\n  'a)\n", all),
      xafStParseErr("reject-dotted-vec", "(def dv () #(1 . 2))\n", all)
    ),
    xafStCmtOk("cond-test-leading-comment", "(def f (x)\n  (if\n    ;; tst-lead\n    (= x 1)\n    10\n    (if (= x 2) 20 30)))\n", all),
    xafStUnchanged(
      "skip-const-vec-literal",
      "(def main ()\n  #((let ((a 1)) (let ((b 2)) (+ a b))) (if a 1 (if b 2 3))))\n",
      all
    )
  );
}

/**
 * Core self-test part 2: contracts, unique-ownership peeling, binder and macro shadowing, and
 * bar-quoted symbols that must survive rewriting verbatim.
 */
// local
/** @caps (!io !fs !exec) */
function xafStCoreScoping(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStCase("preserve-contracts-no-cond", "(def f ((x int)) -> int\n  (ensures (if (> x 0) (> result 0) (if (< x 0) (< result 0) (= result 0))))\n  (let ((a x))\n    (let ((b a))\n      b)))\n", "(def f ((x int)) -> int\n  (ensures (if (> x 0) (> result 0) (if (< x 0) (< result 0) (= result 0))))\n  (let* ((a x)\n         (b a))\n    b))\n", all),
    xafStCase("no-peel-unique-producer", "(def- consume ((v !vec)) -> !vec v)\n(def main ()\n  (let* ((a (consume (vec 1 2 3)))\n         (b (g a)))\n    (h b)))\n", "(def- consume ((v !vec)) -> !vec v)\n(def main ()\n  (->> (consume (vec 1 2 3))\n    g\n    h))\n", all),
    xafStCase("no-peel-unique-param", "(def- consume ((v !vec)) -> !vec v)\n(def use-v ((v !vec))\n  (let* ((a (consume v))\n         (b (g a)))\n    (h b)))\n", "(def- consume ((v !vec)) -> !vec v)\n(def use-v ((v !vec))\n  (->> (consume v)\n    g\n    h))\n", all),
    xafStCase("no-thread-when-shadowed", "(def f ((->> i64) (x i64)) -> i64\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (- b 3))))\n(def g (x)\n  (let* ((->> 1)\n         (a (g1 x))\n         (b (g2 a)))\n    (g3 b)))\n", "(def f ((->> i64) (x i64)) -> i64\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (- b 3)))\n(def g (x)\n  (let* ((->> 1)\n         (a (g1 x))\n         (b (g2 a)))\n    (g3 b)))\n", all),
    xafStUnchanged(
      "no-letstar-when-shadowed",
      "(def f (let* x)\n  (let ((a x))\n    (let ((b a))\n      (+ a b))))\n",
      all
    ),
    xafStUnchanged(
      "no-cond-and-thread-in-match-shadow",
      "(def g (x a b y)\n  (list\n    (match x\n      ((Mk cond) (if a 1 (if b 2 3))))\n    (match x\n      ((Mk and) (if a (if b 1 nil) nil)))\n    (match x\n      ((Mk ->>) (let* ((p (g1 y)) (q (g2 p))) (g3 q))))))\n",
      all
    ),
    xafStCase("preserve-quasiquote-unquote-splice", "(def qq (x xs)\n  (let ((a x))\n    (let ((b `(1 ,a ,@xs)))\n      b)))\n", "(def qq (x xs)\n  (let* ((a x)\n         (b `(1 ,a ,@xs)))\n    b))\n", all),
    xafStUnchanged(
      "preserve-defmacro-and-calls",
      "(defmacro my-let-ok (bnds &rest body)\n  `(let ((r# ,(car bnds))) (if r# (progn ,@body) nil)))\n(def f (x)\n  (my-let-ok (x) (let ((a 1)) (let ((b 2)) (+ a b)))))\n",
      all
    ),
    xafStUnchanged(
      "no-thread-user-macro-call",
      "(defmacro mstep (x) `(+ ,x 1))\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (mstep b)))\n    (g2 b)))\n",
      all
    ),
    xafStUnchanged(
      "no-thread-mod-qualified-and-aliased-macro",
      "(module mm (export mstep) (defmacro mstep (x) `(+ ,x 1)))\n(import mm :as a)\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (mm/mstep b)))\n    (g2 b)))\n(def g (acc)\n  (let* ((b (g1 acc))\n         (b (a/mstep b)))\n    (g2 b)))\n",
      all
    ),
    xafStUnchanged(
      "no-thread-external-import-call",
      "(import extmod)\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (extmod/mstep b)))\n    (g2 b)))\n",
      all
    ),
    xafStCase("mod-private-macro-does-not-leak", "(module mm (defmacro step (x) `(+ ,x 1)))\n(def step (x) (+ x 1))\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (step b)))\n    (g2 b)))\n", "(module mm (defmacro step (x) `(+ ,x 1)))\n(def step (x) (+ x 1))\n(def f (acc)\n  (->> acc\n    g1\n    step\n    g2))\n", all),
    xafStCase("bar-symbols-with-delimiters-kept-verbatim", "(def f (x)\n  (let ((a |x ; y|))\n    (let ((b (g |)| |\"| a)))\n      (+ a b))))\n", "(def f (x)\n  (let* ((a |x ; y|)\n         (b (g |)| |\"| a)))\n    (+ a b)))\n", all),
    xafStCase("bar-symbol-mentions-its-plain-name", "(def f (x)\n  (let* ((a (f1 x))\n         (b (g1 |a| a)))\n    (h b)))\n", "(def f (x)\n  (let* ((a (f1 x))\n         (b (g1 |a| a)))\n    (h b)))\n", all),
    xafStCase("multiline-bar-symbol-never-reindented", "(def f (x)\n  (let ((a |p;\n  q|))\n    (let ((b a))\n      (+ a b))))\n", "(def f (x)\n  (let* ((a |p;\n  q|)\n         (b a))\n    (+ a b)))\n", all),
    (
      al_truthy(xafStCmtOk("comment-after-bar-with-quote", "(def f (x)\n  (list |a\"b| x)) ; real\n", all))
        ? (
          al_truthy((() => {
            const s = " \t\r\npre|mid ; first  \r\n|escaped\\|;inside| ; second\n\"escaped\\\";inside\nnext\" ; third\n";
            const ok = al_equal(xafCollectCmtsLoop(s, 0n, al_len(s), null), ["; first", "; second", "; third"]);
            if (al_truthy(ok)) {
              return true;
            } else {
              print("[FAIL] comment scanner token boundaries");
              return null;
            }
          })())
            ? (
              al_truthy(xafStParseErr("reject-unterminated-bar", "(def f () |abc)\n", all))
                ? xafStParseErr("reject-dotted-vec-after-bar", "(def f () #(|a| . 2))\n", all)
                : null
            )
            : null
        )
        : null
    )
  );
}

/**
 * Core self-test part 3: dotted-pair and number/bar-symbol reader parity, quasiquote capture guards,
 * stdlib helper exports, and shebang preservation.
 */
// local
/** @caps (!io !fs !exec) */
function xafStCoreReader(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    (
      al_truthy(xafStCase("dot-is-ordinary-unless-penultimate-in-list", "(def f () (list '(. a) '(a . b c) #(. 1) '(a . b) '|.| '.))\n", "(def f () (list '(. a) '(a . b c) #(. 1) '(a . b) '|.| '.))\n", all))
        ? xafStCmtOk("comment-between-dot-and-tail", "(def f () '(a . ; c\n b))\n", all)
        : null
    ),
    (() => {
      const ok = (
        al_truthy(xafAtomIsNumP("1.5"))
          ? (
            al_truthy(xafAtomIsNumP("+1.5"))
              ? (
                al_truthy(xafAtomIsNumP("-0.0"))
                  ? (
                    al_truthy(xafAtomIsNumP("1e5"))
                      ? (
                        al_truthy(xafAtomIsNumP("2E-3"))
                          ? (
                            al_truthy(xafAtomIsNumP("-5"))
                              ? (
                                al_truthy(xafAtomIsNumP("5"))
                                  ? (
                                    al_bool((!al_truthy(xafAtomIsNumP("+5")))) &&
                                    (
                                      al_bool((!al_truthy(xafAtomIsNumP("1.")))) &&
                                      (
                                        al_bool((!al_truthy(xafAtomIsNumP(".5")))) &&
                                        (
                                          al_bool((!al_truthy(xafAtomIsNumP("1abc")))) &&
                                          (
                                            al_bool((!al_truthy(xafAtomIsNumP("-")))) &&
                                            (
                                              al_bool((!al_truthy(xafAtomIsNumP("1e")))) &&
                                              (
                                                al_bool((!al_truthy(xafAtomIsNumP("1.2.3")))) &&
                                                (al_bool((!al_truthy(xafAtomIsNumP("0x1f")))) && al_bool((!al_truthy(xafAtomIsNumP("1e+")))))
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
      print(((al_truthy(ok) ? "  [PASS] " : "[FAIL] ") + "number-grammar-matches-reader"));
      return ok;
    })(),
    (() => {
      const ok = (
        al_equal(xafBarLow("|X|"), "x") &&
        (
          al_equal(xafBarLow("|nil|"), "|nil") &&
          (
            al_equal(xafBarLow("|T|"), "t") &&
            (
              al_equal(xafBarLow("|12|"), "|12") &&
              (
                al_equal(xafBarLow("||"), "|") &&
                (
                  al_equal(xafBarLow("|.|"), "|.") &&
                  (
                    al_equal(xafBarLow("|\\|12|"), "||12") &&
                    (
                      al_equal(xafBarLow("|\\|nil|"), "||nil") &&
                      (
                        al_equal(xafBarLow("|\\|.|"), "||.") &&
                        (
                          al_equal(xafBarLow("|\\||"), "||") &&
                          (
                            al_equal(xafBarLow("|\"foo\"|"), "|\"foo\"") &&
                            (
                              al_equal(xafBarLow("|\\|\"foo\"|"), "||\"foo\"") &&
                              (
                                al_equal(xafBarLow("|\"|"), "|\"") &&
                                (al_equal(xafBarLow("|a\\|b|"), "a|b") && al_equal(xafBarLow("|a\\nb|"), "a\nb"))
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
      print(((al_truthy(ok) ? "  [PASS] " : "[FAIL] ") + "bar-symbol-keys"));
      return ok;
    })(),
    xafStCase("no-thread-kw-macro-and-compiler-macros", "(def f (ctx x)\n  (let* ((mx (g1 x))\n         (nctx (xa-fnctx-upd ctx :slot 1 :maxslot mx)))\n    (cons 0 nctx)))\n(def g (obj x)\n  (let* ((v (h1 x))\n         (o2 (ext-upd obj :field v)))\n    (h2 o2)))\n", "(def f (ctx x)\n  (let* ((mx (g1 x))\n         (nctx (xa-fnctx-upd ctx :slot 1 :maxslot mx)))\n    (cons 0 nctx)))\n(def g (obj x)\n  (let* ((v (h1 x))\n         (o2 (ext-upd obj :field v)))\n    (h2 o2)))\n", all),
    (
      al_truthy(xafStCase("no-capture-quasiquote-quote-unquote-let", "(def f (a)\n  (let ((a 1) (b `',a))\n    (let ((c (+ a b)))\n      c)))\n", "(def f (a)\n  (let ((a 1) (b `',a))\n    (let ((c (+ a b)))\n      c)))\n", all))
        ? (
          al_truthy(xafStCase("no-capture-nested-quasiquote-quote-unquote", "(def f (a)\n  (let ((a 1) (b ``',,a))\n    (let ((c (+ a b)))\n      c)))\n", "(def f (a)\n  (let ((a 1) (b ``',,a))\n    (let ((c (+ a b)))\n      c)))\n", all))
            ? xafStCase("no-capture-explicit-quasiquote-quote-unquote", "(def f (a)\n  (let ((a 1) (b (quasiquote (quote (unquote a)))))\n    (let ((c (+ a b)))\n      c)))\n", "(def f (a)\n  (let ((a 1) (b (quasiquote (quote (unquote a)))))\n    (let ((c (+ a b)))\n      c)))\n", all)
            : null
        )
        : null
    ),
    (
      al_truthy(xafStCase("no-thread-quasiquote-quote-unquote", "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 `',a b)))\n", "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 `',a b)))\n", all))
        ? xafStCase("no-thread-nested-quasiquote-quote-unquote", "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 ``',,a b)))\n", "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 ``',,a b)))\n", all)
        : null
    ),
    xafStCase("param-uniq-containers-no-thread", "(def f ((v (!vec i64)) (m (!map str i64)) (p (pvec i64))) -> (!vec i64)\n  (let* (((u (!vec i64)) (vec-set v 0 (map-get-or m \"a\" 0)))\n         (x (pvec-get-or p 0 (vec-get-or u 0 (list-head-or nil 1)))))\n    (vec-set u 0 x)))\n", "(def f ((v (!vec i64)) (m (!map str i64)) (p (pvec i64))) -> (!vec i64)\n  (let* (((u (!vec i64)) (vec-set v 0 (map-get-or m \"a\" 0)))\n         (x (pvec-get-or p 0 (vec-get-or u 0 (list-head-or nil 1)))))\n    (vec-set u 0 x)))\n", all),
    xafStCase("stdlib-helpers-and-macros-exports", "(import macros)\n(def f (s m)\n  (let-result ((forms (parse-lisp-result s)))\n    (let-some ((v (map-get-opt m \"k\")))\n      (cons v forms))))\n", "(import macros)\n(def f (s m)\n  (let-result ((forms (parse-lisp-result s)))\n    (let-some ((v (map-get-opt m \"k\")))\n      (cons v forms))))\n", all),
    (
      al_truthy(xafStCase("preserve-shebang-line-on-rewrite", "#!/usr/bin/env alien-run\n;; doc\n(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n", "#!/usr/bin/env alien-run\n;; doc\n(def f (x)\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (+ a b)))\n", all))
        ? (
          al_truthy(xafStCase("preserve-shebang-blank-and-weird-chars", "#!/usr/bin/env -S alien-run ; \"quote |bar\n\n; real comment\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n", "#!/usr/bin/env -S alien-run ; \"quote |bar\n\n; real comment\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all))
            ? (
              al_truthy(xafStCase("preserve-shebang-only-no-newline", "#!/usr/bin/env alien-run", "#!/usr/bin/env alien-run", all))
                ? (
                  al_truthy(xafStCase("no-promote-leading-space-hashbang-atom", " #!/bin/sh\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n", "|#!/bin/sh|\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all))
                    ? (
                      al_truthy(xafStCase("no-promote-leading-nl-hashbang-atom-with-bar-bs", "\n#!a|b\\c ; note\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n", "|#!a\\|b\\\\c| ; note\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all))
                        ? xafStParseErr("reject-shebang-after-space-with-unclosed", " #!/bin/sh (\n(def f () 1)\n", all)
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
  );
}

/**
 * Wave-T12 part 1: singleton symbol literal types keep `'ok` shorthand across all type positions,
 * wrap long `(or ...)` unions past 88 columns, and preserve inline and trailing comments.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT12Singletons(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStCase("t12-singleton-all-type-positions", ("(type OkTag 'ok)\n" + "(type Method (or 'get 'post 'put 'delete))\n" + "(type Mixed (or 'ok str))\n" + "(type Nested (tuple (? 'ok) (list 'ok) (vec 'ok) (pvec 'ok) (map 'ok (future 'ok))))\n" + "(type FnTy (fn ((or 'get 'post)) (values 'ok (or 'err str))))\n" + "(struct Req (method (or 'get 'post 'put 'delete)) (status 'ok))\n" + "(data Resp (Done (tag 'ok)) (Verb (m (or 'get 'post 'put 'delete))))\n" + "(def handle ((m (or 'get 'post 'put 'delete)) (t0 'ok)) -> (or 'ok str)\n" + "  (let (((k 'ok) t0))\n" + "    (let ((code (case m\n" + "                  ((get) 200)\n" + "                  ((post put) 201)\n" + "                  ((delete) 204))))\n" + "      (bind ((r 'ok) (v (or 'ok str))) (values k (if (> code 0) 'ok \"bad\"))\n" + "        (funcall (lambda ((x (or 'get 'post 'put 'delete))) -> 'ok r) m)))))\n" + "(def- priv-ok ((x 'ok)) -> 'ok x)\n" + "(defun old-ok ((x (or 'ok 'err))) -> (or 'ok 'err) x)\n" + "(defun-local loc-ok ((x 'ok)) -> 'ok x)\n"), ("(type OkTag 'ok)\n" + "(type Method (or 'get 'post 'put 'delete))\n" + "(type Mixed (or 'ok str))\n" + "(type Nested (tuple (? 'ok) (list 'ok) (vec 'ok) (pvec 'ok) (map 'ok (future 'ok))))\n" + "(type FnTy (fn ((or 'get 'post)) (values 'ok (or 'err str))))\n" + "(struct Req (method (or 'get 'post 'put 'delete)) (status 'ok))\n" + "(data Resp (Done (tag 'ok)) (Verb (m (or 'get 'post 'put 'delete))))\n" + "(def handle ((m (or 'get 'post 'put 'delete)) (t0 'ok)) -> (or 'ok str)\n" + "  (let* (((k 'ok) t0)\n" + "         (code (case m\n" + "                 ((get) 200)\n" + "                 ((post put) 201)\n" + "                 ((delete) 204))))\n" + "    (bind ((r 'ok) (v (or 'ok str))) (values k (if (> code 0) 'ok \"bad\"))\n" + "      (funcall (lambda ((x (or 'get 'post 'put 'delete))) -> 'ok r) m))))\n" + "(def- priv-ok ((x 'ok)) -> 'ok x)\n" + "(defun old-ok ((x (or 'ok 'err))) -> (or 'ok 'err) x)\n" + "(defun-local loc-ok ((x 'ok)) -> 'ok x)\n"), all),
    xafStCase("t12-singleton-long-union-wraps", ("(type ShortMethod (or 'get 'post 'put 'delete))\n" + "(type LongMethod (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol))\n" + "(def long-ret ((x i64)) -> (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol)\n" + "  'get)\n" + "(struct LongReq (method (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol)))\n"), ("(type ShortMethod (or 'get 'post 'put 'delete))\n" + "(type LongMethod\n" + "  (or 'get\n" + "    'post\n" + "    'put\n" + "    'delete\n" + "    'patch\n" + "    'head\n" + "    'options\n" + "    'connect\n" + "    'trace\n" + "    'purge\n" + "    'lock\n" + "    'unlock\n" + "    'mkcol))\n" + "(def long-ret ((x i64))\n" + "  -> (or 'get\n" + "       'post\n" + "       'put\n" + "       'delete\n" + "       'patch\n" + "       'head\n" + "       'options\n" + "       'connect\n" + "       'trace\n" + "       'purge\n" + "       'lock\n" + "       'unlock\n" + "       'mkcol)\n" + "  'get)\n" + "(struct LongReq\n" + "  (method\n" + "    (or 'get\n" + "      'post\n" + "      'put\n" + "      'delete\n" + "      'patch\n" + "      'head\n" + "      'options\n" + "      'connect\n" + "      'trace\n" + "      'purge\n" + "      'lock\n" + "      'unlock\n" + "      'mkcol)))\n"), all),
    xafStCmtOk("t12-singleton-comments-preserved", (";; HTTP verbs\n" + "(type Verbs ; closed singleton union\n" + "  (or 'get ; read\n" + "    'post ; write\n" + "    'put 'delete)) ; eol\n" + "(def ping ((m (or 'get 'post))) ; method param\n" + "  -> 'ok ; fixed reply\n" + "  (let ((x m))\n" + "    (let ((y x))\n" + "      'ok)))\n"), all)
  );
}

/**
 * Wave-T12 part 2: polymorphic length-indexed vectors format like literal-length vectors and
 * ordinary generics, preserve uniqueness threading rules, and keep comments intact.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT12PolyVecs(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStCase("t12-poly-vec-dot-and-families", ("(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n" + "  (let ((s 0.0))\n" + "    (let ((n (len a)))\n" + "      (+ s n))))\n" + "(def (sum-i64 N) ((xs (i64-vec N))) -> i64\n" + "  (let ((n (len xs)))\n" + "    (let ((k (+ n 1)))\n" + "      k)))\n" + "(def (copy-vec a N) ((xs (vec a N)) (ys (u8-vec N)) (zs (f32-vec N)) (ws (i32-vec N))) -> (vec a N)\n" + "  xs)\n" + "(def (upd-uniq N) ((v (!f64-vec N)) (u (!vec i64 N))) -> (!f64-vec N)\n" + "  v)\n"), ("(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n" + "  (let* ((s 0.0)\n" + "         (n (len a)))\n" + "    (+ s n)))\n" + "(def (sum-i64 N) ((xs (i64-vec N))) -> i64\n" + "  (let* ((n (len xs))\n" + "         (k (+ n 1)))\n" + "    k))\n" + "(def (copy-vec a N) ((xs (vec a N)) (ys (u8-vec N)) (zs (f32-vec N)) (ws (i32-vec N))) -> (vec a N)\n" + "  xs)\n" + "(def (upd-uniq N) ((v (!f64-vec N)) (u (!vec i64 N))) -> (!f64-vec N)\n" + "  v)\n"), all),
    xafStThreadTyping("t12-poly-vec-uniq-threading-safety", all, "(import ext)\n", ("(def (f-f64 N) ((v (f64-vec N))) -> (f64-vec N)")("v", "a", "b", null), ("(def (f-gen a N) ((v (vec a N))) -> (vec a N)")("v", "a", "b", null), ("(def (f-uniq-f64 N) ((v (!f64-vec N))) -> (!f64-vec N)")("v", "a", "b", true), ("(def (f-uniq-vec a N) ((v (!vec a N))) -> (!vec a N)")("v", "a", "b", true)),
    xafStCmtOk("t12-poly-vec-comments-preserved", (";; Dot product over length-N vectors\n" + "(def (dot N) ; length parameter\n" + "  ((a (f64-vec N)) ; lhs\n" + "   (b (f64-vec N))) ; rhs\n" + "  ;; result\n" + "  -> f64\n" + "  (let ((s 0.0)) ; acc\n" + "    (let ((n (len a))) ; length\n" + "      (+ s n))))\n"), all)
  );
}

/**
 * Wave-T12 part 3: refinement aliases, struct/ADT field invariants, predicate expression formatting,
 * disambiguation against parameterized types, uniqueness safety, and comment preservation.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT12Refinements(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStUnchanged(
      "t12-refinement-aliases-and-fields-inline",
      ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(type PrivPort (Port p (<= p 1023)))\n" + "(type Even (i64 n (>= n 0) (= (mod n 2) 0)))\n" + "(struct Endpoint (host NonEmptyStr) (port Port))\n" + "(struct Interval (lo i64) (hi (i64 h (>= h 0))))\n" + "(data Range (Closed (lo i64) (hi (i64 h (>= h 0)))))\n" + "(def clamp ((x (i64 n (>= n 0)))) -> (i64 r (>= r 0))\n" + "  x)\n"),
      all
    ),
    xafStCase("t12-refinement-predicate-expr-formatting", ("(type Port (i64 p (and (>= p 1) (and (<= p 65535) (not (= p 0))))))\n" + "(type PortLet (i64 p (let ((lo 1)) (let ((hi 65535)) (and (>= p lo) (<= p hi))))))\n" + "(type LongRef (i64 code (and (>= code 100) (<= code 599)) (not (= code 418)) (not (= code 451))))\n" + "(struct Interval (lo i64) (hi (i64 h (if (>= h 0) (if (<= h 100) t nil) nil))))\n" + "(data Range (Closed (lo i64) (hi (i64 h (and (>= h 0) (and (<= h 100) (not (= h 50))))))))\n" + "(def f ((p (i64 x (and (>= x 1) (and (<= x 100) t))))) -> (i64 r (let ((z 0)) (let ((ok (>= r z))) ok)))\n" + "  p)\n"), ("(type Port (i64 p (and (>= p 1) (<= p 65535) (not (= p 0)))))\n" + "(type PortLet\n" + "  (i64 p\n" + "    (let* ((lo 1)\n" + "           (hi 65535))\n" + "      (and (>= p lo) (<= p hi)))))\n" + "(type LongRef\n" + "  (i64 code\n" + "    (and (>= code 100) (<= code 599))\n" + "    (not (= code 418))\n" + "    (not (= code 451))))\n" + "(struct Interval\n" + "  (lo i64)\n" + "  (hi\n" + "    (i64 h\n" + "      (if (and (>= h 0) (<= h 100))\n" + "        t\n" + "        nil))))\n" + "(data Range\n" + "  (Closed (lo i64) (hi (i64 h (and (>= h 0) (<= h 100) (not (= h 50)))))))\n" + "(def f ((p (i64 x (and (>= x 1) (<= x 100) t))))\n" + "  -> (i64 r\n" + "       (let* ((z 0)\n" + "              (ok (>= r z)))\n" + "         ok))\n" + "  p)\n"), all),
    xafStThreadTyping("t12-refinement-disambig-and-uniq-safety", all, ("(import ext)\n" + "(struct (MyPair a b) (fst a) (snd b))\n" + "(type Port (i64 p (!= p 0)))\n" + "(type U (!vec i64))\n" + "(type NonEmptyU (U v (> (len v) 0)))\n"), ("(def f-port ((p Port)) -> Port")("p", "a", "b", null), ("(def f-inline ((p (i64 x (!= x 0)))) -> i64")("p", "a", "b", null), ("(def f-pair ((p (MyPair i64 (list str)))) -> i64")("p", "a", "b", null), ("(def f-uniq-ref ((v NonEmptyU)) -> NonEmptyU")("v", "a", "b", true)),
    xafStUnchanged(
      "t12-refinement-binder-shadows-specials",
      ("(type KeepAnd (i64 and (and (>= and 0) (and (<= and 10) t))))\n" + "(type KeepT (i64 t (if (>= t 0) t (if (= t -1) t nil))))\n"),
      all
    ),
    xafStCmtOk("t12-refinement-comments-preserved", ("(type PortCmt\n" + "  (i64 p ; port num\n" + "    ;; bounds check\n" + "    (and (>= p 1) ; lower\n" + "      (and (<= p 65535) ; upper\n" + "        (not (= p 0))))))\n" + "(struct IntervalCmt\n" + "  (lo i64) ; min\n" + "  (hi (i64 h ; max\n" + "        (let ((z 0)) (let ((ok (>= h z))) ok)))))\n" + "(data RangeCmt\n" + "  (Closed (lo i64) ; start\n" + "    (hi (i64 h (>= h 0))))) ; end\n"), all)
  );
}

/**
 * Wave-T12 part 4: Tier-2 folding accepts static singleton/poly-vec/refinement annotations,
 * discovery emits zero false candidates from Wave-T12 types, and stream mode matches full mode.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT12FoldDiscoverStream(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  const dcfgHo = [true, "auto-mac-", 1n, 15n, true];
  const sCombined = ("(type Method (or 'get 'post 'put 'delete))\n" + "(type LongMethod (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol))\n" + "(type Port (i64 p (and (>= p 1) (and (<= p 65535) (not (= p 0))))))\n" + "(type PrivPort (Port p (<= p 1023)))\n" + "(type Even (i64 n (>= n 0) (= (mod n 2) 0)))\n" + "(struct Endpoint (host NonEmptyStr) (port Port))\n" + "(struct Interval (lo i64) (hi (i64 h (>= h 0))))\n" + "(data Range (Closed (lo i64) (hi (i64 h (>= h 0)))))\n" + "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n" + "  (let ((s 0.0)) (let ((n (len a))) (+ s n))))\n" + "(def route ((m Method) (p Port)) -> (or 'ok 'err)\n" + "  (case m ((get) 'ok) ((post put) 'ok) ((delete) 'err)))\n");
  return xafAllPass(
    xafStCase("t12-t2-fold-static-types", ("(defmacro mk-ok (v) `(lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok ,v)))\n" + "(defmacro mk-ref (v) `(lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ ,v 2))))\n" + "(def f (q)\n" + "  (list\n" + "    (lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok q))\n" + "    (lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ 9 2)))))\n"), ("(defmacro mk-ok (v) `(lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok ,v)))\n" + "(defmacro mk-ref (v) `(lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ ,v 2))))\n" + "(def f (q)\n" + "  (list (mk-ok q) (mk-ref 9)))\n"), allFold),
    (() => {
      const sDisc = ("(type M1 (or 'get 'post 'put 'delete))\n" + "(type M2 (or 'get 'post 'put 'delete))\n" + "(type M3 (or 'get 'post 'put 'delete))\n" + "(type P1 (i64 p (and (>= p 1) (<= p 65535))))\n" + "(type P2 (i64 p (and (>= p 1) (<= p 65535))))\n" + "(type P3 (i64 p (and (>= p 1) (<= p 65535))))\n" + "(def (f1 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n" + "(def (f2 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n" + "(def (f3 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n");
      return xafStNoTypeCandidates("t12-no-false-discover-macros-and-ho", "t12.aln", sDisc, dcfgLow, dcfgHo);
    })(),
    (() => {
      const pad = xafStRepeat(60n, ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", null);
      const bigSrc = (pad + sCombined);
      const [ok1, chg1, out1] = xafFormatSource(bigSrc, all);
      const [ok2, chg2, out2] = xafFormatSource(out1, all);
      const [okSm, _cs, outSm] = xafFormatSource(sCombined, all);
      if ((al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_truthy(okSm) &&
        al_equal(out1, (pad + outSm)) &&
        al_equal(out2, out1))) {
        print("  [PASS] t12-stream-mode-parity-and-idempotence");
        return true;
      } else {
        print(("[FAIL] t12-stream-mode-parity-and-idempotence:\n" + out1));
        return null;
      }
    })()
  );
}

/**
 * Wave-T12 part 5: regression coverage for shift-across-88 idempotence (`let` -> `let*`),
 * unknown parameterized type non-misclassification, and keeping the 88-col union budget out of expressions.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT12ReviewRegress(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStCmtOk("t12-letstar-shift-across-88-idempotent", ("(def h3 ((q i64)) -> i64\n" + "  (let (((v3 (f64 pxxxxxxxxx (let ((z0 6)) (!= pxxxxxxxxx 28135)) (>= pxxxxxxxxx 21986))) q))\n" + "    (let ((w 1))\n" + "      1)))\n" + "(def h4 ((m (or 'get 'post))) -> i64\n" + "  (let (((u (or 'aaaaaaaaaaaaaaaaaa 'bbbbbbbbbbbbbbbbbb 'cccccccccccccccccc 'ddddddddddd)) m))\n" + "    (let ((w 1))\n" + "      1)))\n"), all),
    xafStUnchanged(
      "t12-unknown-param-type-not-refinement",
      ("(struct (MyPair a b) (fst a) (snd b))\n" + "(def retp ((qqqqqqqqqqqqqqqqqqqqqqqqq i64)) -> (MyPair someverylongtypename (list anotherlongtypename))\n" + "  1)\n" + "(def retp2 ((qqqqqqqqqqqqqqqqqqqqqqqqq i64)) -> (Unknown someverylongtypename (list anotherlongtypename))\n" + "  1)\n"),
      all
    ),
    xafStCase("t12-expr-or-keeps-80-col-budget", ("(def f ((x i64)) -> i64\n" + "  (if (or 'qaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa (or 'r 's))\n" + "    1\n" + "    2))\n"), ("(def f ((x i64)) -> i64\n" + "  (if (or\n" + "        'qaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n" + "        'r\n" + "        's)\n" + "    1\n" + "    2))\n"), all)
  );
}

/**
 * Self-test suite covering Wave-T12 surface syntax: singleton symbol types, polymorphic
 * length-indexed vectors, and refinement type aliases and field invariants.
 */
/** @caps (!io !fs !exec) */
export function xafRunWaveT12SelfTests(): unknown {
  return xafAllPass(
    xafStT12Singletons(),
    xafStT12PolyVecs(),
    xafStT12Refinements(),
    xafStT12FoldDiscoverStream(),
    xafStT12ReviewRegress()
  );
}

/** Regression: on a mis-indented file `--check` exits 1, `-i` writes exactly the stdout output, and `--check` then passes. */
// local
/** @caps (!io !fs !exec) */
function xafStIndentCli(): unknown {
  const d0 = sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_in.XXXXXX\") && printf %s \"$d\""
    ],
    ""
  );
  const d = nth(1n, d0);
  const self = sysReadlink("/proc/self/exe");
  const f = (d + "/mis.aln");
  const _w = writeFile(f, "(module m\n(def g ()\n        1))\n");
  const rCheck = sysExec([self, "--check", f], "");
  const rOut = sysExec([self, f], "");
  const rFix = sysExec([self, "-i", f], "");
  const fixed = readFile(f);
  const rAgain = sysExec([self, "--check", f], "");
  const _rm = sysExec(["/bin/sh", "-c", "PATH=/usr/bin:/bin; rm -rf -- \"$1\"", "_", d], "");
  const ok = (
    al_bool((nth(0n, d0) === 0n)) &&
    (
      al_bool((nth(0n, rCheck) === 1n)) &&
      (
        al_bool((stringFind(nth(1n, rCheck), "[DIFF]", 0n) >= 0n)) &&
        (
          al_bool((nth(0n, rOut) === 0n)) &&
          (
            al_equal(nth(1n, rOut), "(module m\n  (def g ()\n    1))\n") &&
            (
              al_bool((nth(0n, rFix) === 0n)) &&
              (al_equal(fixed, nth(1n, rOut)) && al_bool((nth(0n, rAgain) === 0n)))
            )
          )
        )
      )
    )
  );
  print(((al_truthy(ok) ? "  [PASS] " : "[FAIL] ") + "indent-cli-check-exit-1-and-in-place-matches-stdout"));
  return ok;
}

/**
 * Regression (`--check` passed mis-indented files): every mode canonicalizes structural indentation, moving top-level
 * forms, module bodies and definition bodies to the emitter's columns while header continuations, deeper layout and
 * the bytes of multi-line literals stay as written, in small files and in large streamed ones.
 */
// local
/** @caps (!io !fs !exec) */
function xafStIndentCanon(): unknown {
  const all = [true, true, true, true, null, null];
  const big = xafStRepeat(300n, "(def pad (x)\n  (list x x))\n", null);
  return xafAllPass(
    xafStCase("indent-def-body-over-indented", "(def f ()\n        1)\n", "(def f ()\n  1)\n", all),
    xafStCase("indent-module-items-and-docblock-at-column-0", "(module m\n;; Doc.\n(def- g ((x i64)) -> bool\n  (fx> x 0)))\n", "(module m\n  ;; Doc.\n  (def- g ((x i64)) -> bool\n    (fx> x 0)))\n", all),
    xafStCase("indent-module-def-body-over-indented", "(module m\n  (def- k ((s str)) -> bool\n            (and (p s) (q s))))\n", "(module m\n  (def- k ((s str)) -> bool\n    (and (p s) (q s))))\n", all),
    xafStCase("indent-top-level-form-and-comment", "  ;; Note.\n  (def f () 1)\n\n   (def g ()\n     2)\n", ";; Note.\n(def f () 1)\n\n(def g ()\n  2)\n", all),
    xafStCase("indent-shifted-module-carries-its-definitions", "  (module m\n    (def f ()\n      1))\n", "(module m\n  (def f ()\n    1))\n", all),
    xafStCase("indent-shift-keeps-inner-layout-and-literal-bytes", "(def f ()\n      (list \"a\n  b\"\n            2))\n", "(def f ()\n  (list \"a\n  b\"\n        2))\n", all),
    xafStCase("indent-def-comments-and-defmacro-body", "(defmacro m (x)\n      x)\n(def f ()\n      ;; Lead.\n  1\n    ;; Trail.\n  )\n", "(defmacro m (x)\n  x)\n(def f ()\n  ;; Lead.\n  1\n  ;; Trail.\n  )\n", all),
    xafStUnchanged(
      "indent-header-continuations-and-deeper-layout-kept",
      "(def f ((a i64)\n       (b i64))\n    -> i64 !io\n  (if (fx> a b)\n        a\n     b))\n",
      all
    ),
    xafStCase("indent-then-flatten", "(def f ()\n      (let ((a 1))\n        (let ((b 2))\n          (+ a b))))\n", "(def f ()\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all),
    xafStCaseWithPrefix("indent-streamed-large-file", big, "(def h ()\n   (list 1 2))\n", "(def h ()\n  (list 1 2))\n", all),
    xafStIndentCli()
  );
}

/**
 * Regression (review of the Section 5c pass): `,@` is one reader token, so a following bar opens a |symbol| literal. The
 * raw scanners read `@|` as a plain atom, so re-indenting rewrote multi-line literal bytes after `,@|...|` (also when a
 * flatten moved such a span), and a `;` inside `,@|a;b|` read as a comment (paren breaks, false comment drift).
 */
// local
/** @caps (!io !fs !exec) */
function xafStSpliceLiterals(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStCase("splice-bar-literal-reindent-keeps-literal-bytes", "(def f ()\n      `(list ,@|foo\n    bar|))\n", "(def f ()\n  `(list ,@|foo\n    bar|))\n", all),
    xafStCase("splice-bar-quote-does-not-desync-later-string", "(def f ()\n      `(list ,@|a \"|)\n      \"real\n    string\")\n", "(def f ()\n  `(list ,@|a \"|)\n  \"real\n    string\")\n", all),
    xafStCase("splice-bar-semicolon-is-not-a-comment-cond", "(def f (x) (if x `(,@|a;b|) (if (not x) 1 2)))\n", "(def f (x)\n  (cond\n    (x `(,@|a;b|))\n    ((not x) 1)\n    (t 2)))\n", all),
    xafStCase("splice-bar-semicolon-is-not-a-comment-letstar", "(def f () (let ((x `(list ,@|a;b|))) (let ((y 1)) x)))\n", "(def f ()\n  (let* ((x `(list ,@|a;b|))\n         (y 1))\n    x))\n", all),
    xafStCase("splice-bar-literal-survives-flatten-move", "(def f ()\n  (let ((a 1))\n    (let ((b `(,@|x\n  y|)))\n      (list a b))))\n", "(def f ()\n  (let* ((a 1)\n         (b `(,@|x\n  y|)))\n    (list a b)))\n", all),
    (() => {
      const ok = (
        al_equal(xafScanMode(",@|foo", 0n, 6n, null, null), 124n)
          ? (
            (xafScanMode("a,@|f|", 0n, 6n, null, null) === null)
              ? (
                (xafScanMode(", @|foo", 0n, 7n, null, null) === null)
                  ? (
                    (xafScanMode("a@|foo", 0n, 6n, null, null) === null)
                      ? (
                        (xafLineHasCmtLoop("`(,@|a;b|)", 0n, 10n, null, null) === null)
                          ? (
                            al_truthy(xafLineHasCmtLoop("`(,@a ;b", 0n, 8n, null, null))
                              ? al_equal(xafCollectCmtsLoop("`(,@|a;b|) ; real", 0n, 17n, null), ["; real"])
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
      print(((al_truthy(ok) ? "  [PASS] " : "[FAIL] ") + "splice-token-raw-scanners-match-reader"));
      return ok;
    })(),
    (() => {
      const ok = (
        al_truthy(xafIndSameFormsP("(a\n      b)", "(a\n  b)"))
          ? (
            al_bool((!(al_truthy(xafIndSameFormsP("(f |a\n  b|)", "(f |a\nb|)"))))) &&
            al_bool((!(al_truthy(xafIndSameFormsP("(f \"a\n  b\")", "(f \"a\nb\")")))))
          )
          : null
      );
      print(((al_truthy(ok) ? "  [PASS] " : "[FAIL] ") + "indent-normalize-one-reader-backstop"));
      return ok;
    })()
  );
}

/**
 * Regression: directory/missing/FIFO/ELOOP/EACCES file reads fail cleanly without hanging or throwing a backtrace,
 * and reindenting a continuation line with 120000 leading spaces stays O(1) stack.
 */
// local
/** @caps (!io !fs !exec !try) */
function xafStIoErrors(): unknown {
  const [okDir, msgDir] = xafReadSourceSafe("/tmp");
  const [okMiss, msgMiss] = xafReadSourceSafe("/tmp/xaf_nonexistent_r440_probe.aln");
  const tdEx = sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; umask 077; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_io_st.XXXXXX\") && printf %s \"$d\""
    ],
    ""
  );
  const td = ((nth(0n, tdEx) === 0n) ? nth(1n, tdEx) : "");
  const fifoP = (td + "/p.fifo");
  const loopA = (td + "/loop_a");
  const loopB = (td + "/loop_b");
  const nrP = (td + "/no_read.aln");
  const _s1 = (
    (al_len(td) > 0n)
      ? sysExec(
        [
          "/bin/sh",
          "-c",
          "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\" && printf '(def f () 1)\\n' > \"$4\" && chmod 000 \"$4\"",
          "_",
          fifoP,
          loopA,
          loopB,
          nrP
        ],
        ""
      )
      : [1n, "", ""]
  );
  const ioHardOk = (
    (al_len(td) === 0n)
      ? null
      : (() => {
        const [okFifo, msgFifo] = xafReadSourceSafe(fifoP);
        const [okLoop, msgLoop] = xafReadSourceSafe(loopA);
        const [okNr, _msgNr] = xafReadSourceSafe(nrP);
        return (
          al_bool((okFifo === null)) &&
          (
            al_bool((stringFind(msgFifo, "not a regular file", 0n) >= 0n)) &&
            (
              al_bool((okLoop === null)) &&
              (al_bool((stringFind(msgLoop, "cannot stat", 0n) >= 0n)) && al_bool((okNr === null)))
            )
          )
        );
      })()
  );
  const _cl = (
    (al_len(td) > 0n)
      ? sysExec(["/bin/sh", "-c", "chmod 644 \"$1\" 2>/dev/null; rm -rf -- \"$2\"", "_", nrP, td], "")
      : null
  );
  const sp120k = xafStRepeat(12000n, "          ", null);
  const srcSp = ("(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a\n" + sp120k + "b))))\n");
  const srcCrlf = "(def f (a b)\r\n(if a\r\n1\r\n(if b\r\n(list\r\n\r\n1 2)\r\n3)))\r\n";
  const [okF, _chg, fmtSp] = xafFormatSource(srcSp, [true, true, true, true, null, null]);
  const [okCr, _ccr, fmtCr] = xafFormatSource(srcCrlf, [true, true, true, true, null, null]);
  const ok = (
    (okDir === null)
      ? (
        (stringFind(msgDir, "directory", 0n) >= 0n)
          ? (
            (okMiss === null)
              ? (
                (stringFind(msgMiss, "not found", 0n) >= 0n)
                  ? (
                    al_truthy(ioHardOk)
                      ? (
                        al_truthy(okF)
                          ? (
                            (stringFind(fmtSp, "(let* ((a 1)", 0n) >= 0n)
                              ? (
                                al_truthy(okCr)
                                  ? (
                                    al_bool((stringFind(fmtCr, "(list\r\n\r\n", 0n) >= 0n)) &&
                                    al_bool((stringFind(fmtCr, " \r\n", 0n) < 0n))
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
  print(((al_truthy(ok) ? "  [PASS] " : "[FAIL] ") + "io-errors-clean-no-backtrace"));
  return ok;
}

/** Regression: `->>` threading never drops bindings that user macros could capture, and `let`->`let*` never shadows LHS refinement binders. */
// local
/** @caps (!io !fs !exec) */
function xafStMacroThreadAndRefinement(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStUnchanged(
      "thread-mac-mid-no-drop",
      "(defmacro use-c () 'c)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a))\n         (c (+ 2 b)))\n    (+ (use-c) c)))\n",
      all
    ),
    xafStUnchanged(
      "thread-mac-steps-post-no-drop",
      "(defmacro use-a () 'a)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a))\n         (c (+ 2 b)))\n    (+ (use-a) c)))\n",
      all
    ),
    xafStUnchanged(
      "thread-mac-existing-thread-no-drop",
      "(defmacro use-b () 'b)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a)))\n    (->> b\n      (+ (use-b)))))\n",
      all
    ),
    xafStCase("thread-mac-unwrap-inner-no-drop", "(defmacro use-a () 'a)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 (+ (use-a) a)))\n         (c (+ 2 b)))\n    (+ 3 c)))\n", "(defmacro use-a () 'a)\n(def f () -> i64\n  (let ((a 10))\n    (->> (+ 1 (+ (use-a) a))\n      (+ 2)\n      (+ 3))))\n", all),
    xafStUnchanged(
      "par-let-lhs-refinement-shadow-no-letstar",
      "(def f () -> i64\n  (let ((x 1))\n    (let ((x 100)\n          ((a (i64 p (= p x))) 1))\n      (+ a x))))\n",
      all
    ),
    xafStCase("par-let-lhs-refinement-unshadowed-flattens", "(def f () -> i64\n  (let ((x 1))\n    (let ((y 2)\n          ((a (i64 p (= p x))) 1))\n      (+ a x y))))\n", "(def f () -> i64\n  (let* ((x 1)\n         (y 2)\n         ((a (i64 p (= p x))) 1))\n    (+ a x y)))\n", all)
  );
}

/** Verify `xaf-format-source` succeeds, rewrites when `want-chg`, contains `needle`, and is fixed-point idempotent. */
// local
function xafStCheckIdem(src: string, flags: readonly unknown[], wantChg: boolean, needle: string): boolean {
  const [ok1, chg1, out1] = xafFormatSource(src, flags);
  if (((ok1 === null) ||
    (!(al_eq(al_bool((!(chg1 === null))), wantChg))) ||
    ((al_len(needle) > 0n) && (stringFind(out1, needle, 0n) < 0n)))) {
    return null;
  } else {
    const [ok2, chg2, out2] = xafFormatSource(out1, flags);
    return (al_bool((!(ok2 === null))) && (al_bool((chg2 === null)) && al_equal(out2, out1)));
  }
}

/** Regression: bounded single-line emit prevents O(3^d)/O(2^d) hangs, O(N) let flattening, and O(1)-stack deep-nesting guard. */
// local
/** @caps (!io) */
function xafStHostileNestingAndLinearEmit(): unknown {
  const all = [true, true, true, true, null, null];
  const fold = [true, true, true, true, true, null];
  const inner = "(let ((a 1)) (let ((b 2)) (+ a b)))";
  const sCall = ("(def f () " + xafStRepeat(40n, "(id ", null) + inner + xafStRepeat(40n, ")", null) + ")\n");
  const sCond = ("(def f (x) " + xafStRepeat(30n, "(cond (x ", null) + inner + xafStRepeat(30n, ") (t 0))", null) + ")\n");
  const sThr = ("(def f () " + xafStRepeat(30n, "(->> ", null) + inner + xafStRepeat(30n, " g)", null) + ")\n");
  const sMv = ("(def f () " + xafStRepeat(30n, "(bind (v) ", null) + inner + xafStRepeat(30n, " v)", null) + ")\n");
  const sWh = ("(def f () " + xafStRepeat(30n, "(when ", null) + inner + xafStRepeat(30n, " 1 2)", null) + ")\n");
  const sIfc = ("(def f () " + xafStRepeat(30n, "(if\n ; c\n ", null) + inner + xafStRepeat(30n, " 1 2)", null) + ")\n");
  const sIm = ("(def f (x) " + xafStRepeat(30n, "(if-match (Some v) ", null) + inner + xafStRepeat(30n, " v 0)", null) + ")\n");
  const sProg = ("(if x 1 (if y 2 " + xafStRepeat(1000n, "(progn\n", null) + inner + xafStRepeat(1002n, ")", null) + "\n");
  const sHd = (xafStRepeat(1000n, "(", null) + inner + xafStRepeat(1000n, ")", null) + "\n");
  const okLin = (
    al_truthy(xafStCheckIdem(sCall, all, true, "(let*"))
      ? (
        al_truthy(xafStCheckIdem(sCond, all, true, "(let*"))
          ? (
            al_truthy(xafStCheckIdem(sThr, all, true, "(let*"))
              ? (
                al_truthy(xafStCheckIdem(sMv, all, true, "(let*"))
                  ? (
                    al_truthy(xafStCheckIdem(sWh, all, true, "(let*"))
                      ? (
                        al_truthy(xafStCheckIdem(sIfc, all, true, "(let*"))
                          ? (
                            al_truthy(xafStCheckIdem(sIm, all, true, "(let*"))
                              ? (
                                al_truthy(xafStCheckIdem(sProg, all, true, "(let*"))
                                  ? xafStCheckIdem(sHd, all, true, "(let*")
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
  const sLet = ("(def f () " + xafStRepeat(1500n, "(let ((a 1)) ", null) + "a" + xafStRepeat(1500n, ")", null) + ")\n");
  const okLet = xafStCheckIdem(sLet, all, true, "(let* ((a 1)");
  const sDcall = ("(def f () " + xafStRepeat(45000n, "(id ", null) + "1" + xafStRepeat(45000n, ")", null) + ")\n");
  const sDif = ("(def f (x) " + xafStRepeat(45000n, "(if x 1 ", null) + "0" + xafStRepeat(45000n, ")", null) + ")\n");
  const sDmod = (xafStRepeat(45000n, "(module m ", null) + "(def f () 1)" + xafStRepeat(45000n, ")", null) + "\n");
  const okDeep = (
    al_truthy(xafStCheckIdem(sDcall, all, null, ""))
      ? (
        al_truthy(xafStCheckIdem(sDcall, fold, null, ""))
          ? (al_truthy(xafStCheckIdem(sDif, all, null, "")) ? xafStCheckIdem(sDmod, fold, null, "") : null)
          : null
      )
      : null
  );
  const sEscStr = ("(def f () \"" + xafStRepeat(60000n, "\\n", null) + "\")\n");
  const sEscBar = ("(def f () |" + xafStRepeat(60000n, "\\n", null) + "|)\n");
  const okEsc = (
    al_truthy(xafStCheckIdem(sEscStr, all, null, ""))
      ? xafStCheckIdem(sEscBar, all, null, "")
      : null
  );
  print(((al_truthy(okLin) ? "  [PASS] " : "  [FAIL] ") + "emit-linear-no-exponential-blowup"));
  print(((al_truthy(okLet) ? "  [PASS] " : "  [FAIL] ") + "flatten-let-linear-1500-deep"));
  print(((al_truthy(okDeep) ? "  [PASS] " : "  [FAIL] ") + "deep-nesting-45k-no-stack-overflow"));
  print(((al_truthy(okEsc) ? "  [PASS] " : "  [FAIL] ") + "escape-heavy-literals-linear-60k"));
  return (al_truthy(okLin) ? (al_truthy(okLet) ? (al_truthy(okDeep) ? okEsc : null) : null) : null);
}

/** Master `--self-test` suite exercising flattening, comment preservation, reader parity, atomic writes, folding, and discovery. */
/** @caps (!io !fs !exec !try) */
export function xafRunSelfTest(): unknown {
  const ok = xafAllPass(
    xafStCoreRewrites(),
    xafStCoreScoping(),
    xafStCoreReader(),
    xafStIndentCanon(),
    xafStSpliceLiterals(),
    xafStIoErrors(),
    xafStMacroThreadAndRefinement(),
    xafStHostileNestingAndLinearEmit(),
    xafStAtomicGuards(),
    xafStShebangEofStdout(),
    xafStCliDiscoveryModes(),
    xafRunFoldSelfTests(),
    xafRunDiscoverSelfTests(),
    xafRunAuditRegressionTests(),
    xafRunWave2TypingSelfTests(),
    xafRunN08N09SelfTests(),
    xafRunWaveT7SelfTests(),
    xafRunWaveT9aSelfTests(),
    xafRunWaveT9bSelfTests(),
    xafRunWaveT9cSelfTests(),
    xafRunWaveT11SelfTests(),
    xafRunWaveT12SelfTests(),
    xafRunWaveT15SelfTests(),
    xafRunWaveT18SelfTests(),
    xafRunWaveT18bSelfTests(),
    xafRunWaveT21SelfTests(),
    xafRunWaveT21aSelfTests()
  );
  if (al_truthy(ok)) {
    print("[PASS] alien-fmt self-test: 312/312 cases passed");
    return 0n;
  } else {
    print("[FAIL] alien-fmt self-test failed");
    throw new Error("alien-fmt self-test failed");
  }
}

