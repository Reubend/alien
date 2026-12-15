// [Alien pure view (ts) | 41 fns, 0 structs | 13 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Round-6 soundness & regression suite: intra-clause `(or ...)` V-05 bypass rejection, exact impure op names
 * (`Node` ADT variant), n-ary subtraction, `(pair A B)` cons, bidirectional `if` ADT inference, empty `case` keys,
 * `cond`/`case` list fallthrough, and multi-field nested `(or ...)` ADT exhaustiveness.
 */
/** @caps (!io !try) */
export function xanStR6SoundnessAndRegressions(): unknown {
  const okSrc = ("(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n" + "(def tree-leaf-p ((t0 (Tree i64))) -> i64 (ensures (or (= result 0) (= result 1))) (match t0 ((Leaf _) 1) ((Node _ _) 0)))\n" + "(type IntOp (fn (i64) i64))\n" + "(type BinOp (fn (i64 i64) i64))\n" + "(def keep-pair-fn ((f IntOp) (g BinOp)) -> (pair IntOp BinOp) (cons f g))\n" + "(def cond-list ((x i64)) -> (list i64) (ensures (>= (len result) 0)) (cond ((> x 0) (list x))))\n" + "(def case-list ((x i64)) -> (list i64) (ensures (>= (len result) 0)) (case x (1 (list x)) (() (list 9))))\n" + "(data (OptR6 a) (NoneR6) (SomeR6 (v a)))\n" + "(def phantom-let ((x i64)) -> (OptR6 i64) (let ((o (if (> x 0) (NoneR6) (SomeR6 x)))) o))\n" + "(data ColR6 (RedR6) (GreenR6) (BlueR6))\n" + "(data WrapR6 (WrR6 (c ColR6) (n i64)))\n" + "(def wrap-score ((w WrapR6)) -> i64 (ensures (and (>= result 0) (<= result 2)))\n" + "  (match w ((WrR6 (or RedR6 GreenR6) n) :when (> n 0) 2) ((WrR6 (or RedR6 GreenR6) _) 1) ((WrR6 BlueR6 _) 0)))\n" + "(def sub3 ((a i64) (b i64) (c i64)) -> i64\n" + "  (requires (and (>= a 0) (<= a 100) (>= b 0) (<= b 100) (>= c 0) (<= c 100)))\n" + "  (ensures (= result (- (- a b) c))) (- a b c))\n");
  const okR = xanVerifySource(okSrc);
  const badSrcs = [
    "(data ColE (RedE) (BlueE)) (data (QuadE a) (MkQE (c a) (d ColE) (u i64) (v i64))) (def evil ((q (QuadE ColE))) -> i64 (ensures (= result 1)) (match q ((MkQE c _ _ _) (match (MkQE c (RedE) 1 0) ((or (MkQE RedE RedE x _) (MkQE BlueE RedE x _) (MkQE _ _ _ x)) x)))))",
    "(data ColE (RedE) (BlueE)) (data (TrioE a) (MkTE (c a) (u i64) (v i64))) (def evil2 ((tr (TrioE ColE))) -> i64 (ensures (= result 1)) (match tr ((MkTE c _ _) (match (MkTE c 1 0) ((or (MkTE RedE x _) (MkTE BlueE x _) (MkTE _ _ x)) x)))))",
    "(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil3 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((or (MkBE RedE) (MkBE BlueE) _) 1)))",
    "(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil4 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((MkBE (or RedE BlueE _)) 1)))",
    "(data ColR6 (RedR6) (GreenR6) (BlueR6)) (data WrapR6 (WrR6 (c ColR6) (n i64))) (def bad-wrap ((w WrapR6)) -> i64 (match w ((WrR6 (or RedR6 GreenR6) _) 1)))"
  ];
  const badR = xanStAllRejected(badSrcs, 0n);
  const ok = (al_truthy(head(okR)) ? head(badR) : null);
  return xanStReport(
    "r6-soundness-and-regressions",
    ok,
    (al_truthy(ok) ? (() => {
      const v = tail(okR);
      return ("defuns=" + al_str(al_at(v, 0n)) + " specs=" + al_str(al_at(v, 1n)) + " " + xanStRejCount(badR, badSrcs));
    })() : ((head(okR) === null) ? ("positive suite failed: " + al_str(tail(okR))) : tail(badR)))
  );
}

/** Verify typed let/let* /par-let bindings (plain, !unique, with-arena, aliased, and module-qualified) and reject invalid let types. */
/** @caps (!io !try) */
export function xanStTypedLets(): unknown {
  const okSrc = ("(type Pos i64)\n" + "(def (typed-id a) ((x a)) -> a (let (((y a) x)) y))\n" + "(def typed-let-any () -> i64 (let (((unused any) (typed-id 1))) 0))\n" + "(module tm\n" + "  (export wrap-id Box)\n" + "  (struct Box (v i64))\n" + "  (def wrap-id ((n i64 (>= n 0))) -> (i64 (>= result 0))\n" + "    (let (((a i64) n)) a)))\n" + "(module tm2\n" + "  (import tm)\n" + "  (export gid gid-imp)\n" + "  (struct a (x i64))\n" + "  (def (gid a) ((v a)) -> a\n" + "    (let (((y a) v)) y))\n" + "  (def (gid-imp Box) ((v Box)) -> Box\n" + "    (if t (let* (((y Box) v)) y) v)))\n" + "(import tm)\n" + "(import tm2)\n" + "(def typed-let-mod-gen ((n i64)) -> (i64 (= result n))\n" + "  (gid-imp (gid n)))\n" + "(def typed-let-i64 ((n i64 (and (>= n 0) (<= n 1000)))) -> (i64 (>= result 1))\n" + "  (let (((a Pos) (+ n 1)))\n" + "    (let* (((b i64) (+ a 1)))\n" + "      (par-let (((c i64) a) ((d i64) b))\n" + "        (+ (wrap-id c) (- d b))))))\n" + "(def arena-typed-let ((n i64 (and (>= n 1) (<= n 1024)))) -> (i64 (= result n))\n" + "  (with-arena\n" + "    (let* (((v0 !i64-vec) (i64-vec-make n 0))\n" + "           ((v1 !i64-vec) (i64-vec-set v0 0 42)))\n" + "      (i64-vec-len v1))))\n");
  const okR = xanVerifySource(okSrc);
  const badSrcs = [
    "(def f () (let (((x i64) \"bad\")) 0))",
    "(def f () -> i64 (let (((x i64) \"bad\")) 0))",
    "(def f () -> i64 (let* (((x i64) 1) ((x str) x)) 0))",
    "(def f () -> i64 (par-let (((x i64) 1) ((y str) 2)) x))",
    "(def f ((n i64)) -> i64 (let (((x NoSuchType) n)) x))",
    "(def f ((v (vec i64))) -> i64 (let (((x (!vec !vec)) v)) 0))",
    "(def f ((n i64)) -> i64 (let (((x i64 extra) n)) x))"
  ];
  const badR = xanStAllRejected(badSrcs, 0n);
  const ok = (al_truthy(head(okR)) ? head(badR) : null);
  return xanStReport(
    "typed-let-bindings",
    ok,
    (al_truthy(ok) ? ("typed let/let*/par-let/!unique/with-arena proved, invalid let types and RHS mismatches rejected=" + al_str(tail(badR)) + "/" + al_str(xanProperListLen(badSrcs))) : ((head(okR) === null) ? ("valid typed-let suite failed: " + al_str(tail(okR))) : tail(badR)))
  );
}

/**
 * Verify Wave-8 verifier bug fixes: unguarded def (values ...), bare lambda params, unannotated lambda returns,
 * effectful typed-let auditing, T7 --equiv-orig (values/tuple/fn/!e), and (? T) cond/and/or narrowing.
 */
/** @caps (!io !try) */
export function xanStW8BugFixes(): unknown {
  const okSrc = ("(def good-1v ((x i64)) -> (values i64) (requires (< x 100)) (values (+ x 1)))\n" + "(def good-mv ((x i64)) -> (values i64 str) (values x \"ok\"))\n" + "(def good-lam-mv ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) 0)))\n" + "(def mk-typed () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (if (> x 1152921504606846975) (/ 1 0) (fx+ x 0))))\n" + "(def mk-valid-unann () -> (fn (i64) i64) (lambda ((x i64)) (fx+ x 0)))\n" + "(def eff-shadow () -> i64 !io (let (((lambda (fn (i64) i64)) (lambda ((z i64)) -> i64 z))) (lambda 2)))\n" + "(def f-cond-opt ((x i64)) -> (? i64) (cond ((> x 0) x)))\n" + "(def f-and-val ((x (? i64))) -> bool (and (not (null x)) (> x 0)))\n" + "(def f-or-val ((x (? i64))) -> bool (or (null x) (> x 0)))\n" + "(def f-or-cond ((x (? i64))) -> i64 (if (or (null x) (> x 0)) 1 0))\n" + "(def f-or-else ((x (? i64)) (y (? i64))) -> i64 (if (or (null x) (null y)) 0 (if (and (< x 100) (< y 100) (> x -100) (> y -100)) (+ x y) 0)))\n");
  const okR = xanVerifySource(okSrc);
  const badSrcs = [
    "(def prove-false-1v ((v (vec i64))) -> (values i64) (ensures (<= result 1152921504606846975)) (values (vec-get-or v 0 0)))",
    "(def rec-mv ((n i64) (v (vec i64))) -> (values i64 i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values (vec-get-or v 0 0) 0) (rec-mv (- n 1) v)))",
    "(def bad-def-mv ((v (vec i64))) -> (values i64 str) (values (vec-get-or v 0 0) \"ok\"))",
    "(def mk-bad () -> (fn (i64) i64) (lambda (x) -> i64 (if (> x 1152921504606846975) (/ 1 0) (fx+ x 0))))",
    "(def mk-bad-fx () -> (fn (i64) i64) (lambda (x) -> i64 (fx+ x 0)))",
    "(def mk-bad-tup () -> (fn ((tuple i64 str)) i64) (lambda (tp) -> i64 (if (= (vec-len tp) 2) 0 (/ 1 0))))",
    "(def mk-bad-ret ((v (vec i64))) -> (fn () i64) (lambda () (vec-get-or v 0 0)))",
    "(def mk-bad-ret-mv ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () (values (vec-get-or v 0 0) 0)))",
    "(def eff-bad () -> i64 !io (let (((x i64) (lambda ((v !vec)) -> !vec v))) 0))",
    "(def eff-bad-star () -> i64 !io (let* (((x i64) 1) ((y i64) (lambda ((v !vec)) -> i64 0))) 0))",
    "(def bad-opt-bool ((b (? bool))) -> bool (and (not (null b)) (equal b t)))",
    "(def bad-shadow-null ((x (? i64))) -> bool (let ((null (lambda ((z (? i64))) -> bool nil))) (and (not (null x)) (> x 0))))",
    "(def bad-or-bool ((b (? bool))) -> bool (or (null b) (equal b t)))"
  ];
  const badR = xanStAllRejected(badSrcs, 0n);
  const eqGood = [
    cons(
      "(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 0) \"ok\"))\n(def f-tup ((n i64)) -> (tuple i64 str) (vec (fx+ n 0) \"ok\"))",
      "(def f-val ((n i64)) -> (values i64 str) (values n \"ok\"))\n(def f-tup ((n i64)) -> (tuple i64 str) (vec n \"ok\"))"
    ),
    cons(
      "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 0)))",
      "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 n))"
    ),
    cons(
      "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))",
      "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e n)"
    )
  ];
  const eqBad = [
    cons(
      "(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 0) \"ok\"))",
      "(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 1) \"ok\"))"
    ),
    cons(
      "(def f-tup ((n i64)) -> (tuple i64 str) (vec (fx+ n 0) \"ok\"))",
      "(def f-tup ((n i64)) -> (tuple i64 str) (vec n \"bad\"))"
    ),
    cons(
      "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 0)))",
      "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 1)))"
    ),
    cons(
      "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))",
      "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 1))"
    ),
    cons(
      "(def (eff-imp !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (funcall g (fx+ n 0)))",
      "(def (eff-imp !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (funcall g n))"
    ),
    cons(
      "(type Foo i64)\n(def (f !e) ((n i64)) -> (fn (i64) i64) !e (lambda ((x Foo)) -> i64 0))",
      "(type Foo any)\n(def (f !e) ((n i64)) -> (fn (i64) i64) !e (lambda ((x Foo)) -> i64 (if (> x 1152921504606846975) (/ 1 0) 0)))"
    )
  ];
  const eqFail = xanStEquivSuiteFail(eqGood, eqBad, "eq", "an invalid T7 equivalence was unexpectedly accepted", 1n);
  const ok = (al_truthy(head(okR)) ? (al_truthy(head(badR)) ? al_bool((eqFail === null)) : null) : null);
  return xanStReport(
    "w8-bug-fixes",
    ok,
    (al_truthy(ok) ? ("positive=ok " + xanStRejCount(badR, badSrcs) + xanStEquivCounts(eqGood, eqBad)) : ((head(okR) === null) ? ("positive suite failed: " + al_str(tail(okR))) : ((head(badR) === null) ? tail(badR) : eqFail)))
  );
}

/** Self-test table chunk 1/2 of xan-st-t9a-unions-pid-rest ok-src (source lines). */
// local
function xanStT9aUnionsPidRestOkSrc1(): unknown {
  return ("(type IntPid (pid i64))\n" + "(type (BoxPid m) (pid m))\n" + "(struct Worker (w (pid i64)) (id i64))\n" + "(data Target (TNone) (TWorker (wp (pid i64))))\n" + "(def pid-id ((p (pid i64))) -> IntPid p)\n" + "(def pid-opt ((p (? (pid i64)))) -> (? (pid i64)) (if (null p) nil p))\n" + "(def pid-union-msg ((p (pid (or i64 str)))) -> (pid (or str i64)) p)\n" + "(def pid-list-msg ((p (pid (list i64)))) -> (pid (list i64)) p)\n" + "(def (pid-poly m) ((p (pid m))) -> (BoxPid m) p)\n" + "(def pid-let-bind ((p (pid i64))) -> (pid i64)\n" + "  (let (((q (pid i64)) p))\n" + "    (bind ((r (pid i64)) (n i64)) (values q 1) r)))\n" + "(def pid-lam () -> (fn ((pid i64)) (pid i64))\n" + "  (lambda ((p (pid i64))) -> (pid i64) p))\n" + "(def pid-struct ((p (pid i64))) -> i64\n" + "  (ensures (= result 7))\n" + "  (let ((wk (make-worker p 7))) (worker-id wk)))\n" + "(def pid-data ((tgt Target)) -> i64\n" + "  (match tgt (TNone 0) ((TWorker p) 1)))\n" + "(def pid-narrow ((x (or (pid i64) i64))) -> i64\n" + "  (if (pidp x) 1 (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" + "(def pid-opt-narrow ((x (? (pid i64)))) -> i64\n" + "  (if (pidp x) 1 (if (null x) 0 (/ 1 0))))\n" + "(type Atom (or i64 str sym))\n" + "(type (Either a b) (or a b))\n" + "(type (Maybe a) (or a nil))\n" + "(type FlatU (or i64 (or str sym)))\n" + "(type CollI (or i64 i64))\n" + "(type CollInt (or i64 fixnum))\n" + "(struct Cell (v (or i64 str)))\n" + "(data UBox (UVal (v (or i64 str))))\n" + "(def u-from-int ((n i64)) -> (or i64 str) n)\n" + "(def u-from-str ((s str)) -> (or i64 str) s)\n" + "(def u-reorder ((x (or i64 str))) -> (or str i64) x)\n" + "(def u-flat ((x FlatU)) -> Atom x)\n" + "(def u-widen ((x (or i64 str))) -> Atom x)\n" + "(def u-collapse-i ((x CollI) (y CollInt)) -> i64\n" + "  (requires (and (>= x 0) (< x 100) (>= y 0) (< y 100)))\n" + "  (ensures (= result (+ x y)))\n" + "  (+ x y))\n" + "(def u-maybe-opt ((x (Maybe i64))) -> (? i64) x)\n" + "(def u-opt-maybe ((x (? i64))) -> (or nil i64) x)\n" + "(def u-opt-union ((x (or (? i64) str))) -> (? (or i64 str)) x)\n" + "(def u-nil-union ((x (or i64 str nil))) -> (or (? i64) str) x)\n" + "(def u-let-bind ((x (or i64 str))) -> (or i64 str)\n" + "  (let (((y (or i64 str)) x))\n" + "    (bind ((z (or i64 str)) (k i64)) (values y 1) z)))\n" + "(def u-lam () -> (fn ((or i64 str)) i64)\n" + "  (lambda ((x (or i64 str))) -> i64 (if (stringp x) (len x) 0)))\n" + "(def u-struct-data ((x (or i64 str))) -> i64\n" + "  (let ((c (make-cell x)) (b (UVal x)))\n" + "    (match b ((UVal v) 1))))\n" + "(def n-if-num ((x (or i64 str))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (numberp x)\n" + "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)\n" + "    (len x)))\n" + "(def n-if-str ((x (or i64 str))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (stringp x)\n" + "    (len x)\n" + "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" + "(def n-if-not ((x (or i64 str))) -> i64\n" + "  (if (not (numberp x)) (len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" + "(def n-if-sym ((x (or i64 sym))) -> i64\n" + "  (if (symbolp x)\n" + "    (if (eq x 'ok) 1 2)\n" + "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" + "(def n-cond-tri ((x Atom)) -> i64\n" + "  (ensures (>= result 0))\n" + "  (cond\n" + "    ((numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0))\n" + "    ((stringp x) (len x))\n" + "    ((symbolp x) (if (eq x 'a) 1 2))\n" + "    (t (/ 1 0))))\n" + "(def n-and-chain ((x Atom)) -> bool\n" + "  (and (not (stringp x)) (not (symbolp x)) (> x 0)))\n" + "(def n-or-demorgan ((x Atom)) -> bool\n" + "  (or (stringp x) (symbolp x) (> x 0)))\n" + "(def n-or-not ((x (or i64 str))) -> bool\n" + "  (or (not (numberp x)) (> x 0)))\n" + "(def n-opt-union-null ((x (or i64 str nil))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (null x)\n" + "    0\n" + "    (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x))))\n" + "(def n-opt-union-direct ((x (or i64 str nil))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (cond\n" + "    ((numberp x) 1)\n" + "    ((stringp x) (len x))\n" + "    ((null x) 0)\n" + "    (t (/ 1 0))))\n" + "(def n-pair-int ((x (or (pair i64 str) i64))) -> i64\n" + "  (if (pairp x) 1 (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" + "(def n-list-str ((x (or (list i64) str))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (pairp x) (len x) (if (stringp x) (len x) (len x))))\n" + "(def n-vec-int ((x (or (vec i64) i64))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (vecp x) (vec-len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" + "(def n-i64vec-int ((x (or i64-vec i64))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (if (i64-vecp x) (i64-vec-len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n" + "(def n-req-narrow ((x (or i64 str))) -> i64\n" + "  (requires (and (numberp x) (>= x 0) (< x 100)))\n" + "  (ensures (= result (+ x 1)))\n");
}

/** Self-test table chunk 2/2 of xan-st-t9a-unions-pid-rest ok-src (source lines). */
// local
function xanStT9aUnionsPidRestOkSrc2(): unknown {
  return ("  (+ x 1))\n" + "(def n-either ((x (Either i64 str))) -> i64\n" + "  (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x)))\n" + "(type IntList (list i64))\n" + "(def rest-typed ((tag str) &rest (xs (list i64))) -> i64 !io (print tag) 0)\n" + "(def rest-only (&rest (xs (list str))) -> i64 !io 0)\n" + "(def rest-alias ((a i64) &rest (xs IntList)) -> i64 !io a)\n" + "(def rest-bare-list (&rest (xs list)) -> i64 !io 0)\n" + "(def rest-untyped (a &rest xs) !io a)\n" + "(def rest-lam-eff () -> i64 !io\n" + "  (let ((f (lambda ((a i64) &rest (xs (list str))) -> i64 a))) 0))\n" + "(def rest-syn-or (&rest (xs (or (list i64) (list fixnum)))) -> i64 !io 0)\n" + "(def (pid-eff-or !e) ((p (pid (or (fn (i64) i64 !e) i64)))) -> (pid (or (fn (i64) i64 !e) i64)) !e p)\n" + "(def (list-eff-or !e) ((xs (list (or (fn (i64) i64 !e) i64)))) -> (list (or (fn (i64) i64 !e) i64)) xs)\n" + "(module t9am\n" + "  (export Msg MsgPid MBox handle-msg log-msgs box-or pid-ref-or)\n" + "  (type Msg (or i64 str))\n" + "  (type MsgPid (pid Msg))\n" + "  (struct (MBox a) (v a))\n" + "  (def m-ok () -> bool t)\n" + "  (def box-or ((msg (MBox (or Msg str)))) -> (MBox (or Msg str)) msg)\n" + "  (def pid-ref-or ((p pid)) -> (pid (or (m-ok) (= 1 1))) p)\n" + "  (def handle-msg ((m Msg)) -> i64\n" + "    (ensures (>= result 0))\n" + "    (if (stringp m) (len m) (if (and (>= m 0) (< m 100)) (+ m 1) 0)))\n" + "  (def log-msgs ((p MsgPid) &rest (ms (list Msg))) -> i64 !io 0))\n" + "(import t9am :as m9)\n" + "(def use-m9 ((m m9/Msg) (p m9/MsgPid)) -> i64\n" + "  (ensures (>= result 0))\n" + "  (m9/handle-msg m))\n");
}

/** Assemble the ok-src table of xan-st-t9a-unions-pid-rest from its ordered chunks. */
// local
function xanStT9aUnionsPidRestOkSrc(): unknown {
  return (xanStT9aUnionsPidRestOkSrc1() + xanStT9aUnionsPidRestOkSrc2());
}

/** Self-test table: the bad-srcs binding of xan-st-t9a-unions-pid-rest. */
// local
function xanStT9aUnionsPidRestBadSrcs(): unknown {
  return [
    "(def bad ((p (pid))) -> i64 0)",
    "(def bad ((p (pid i64 str))) -> i64 0)",
    "(def bad ((p (pid !vec))) -> i64 0)",
    "(def bad ((p (pid (!vec i64)))) -> i64 0)",
    "(type UV (!vec i64)) (def bad ((p (pid UV))) -> i64 0)",
    "(def bad ((p (pid nil))) -> i64 0)",
    "(def bad ((p (pid (values i64 str)))) -> i64 0)",
    "(def bad ((p (pid i64))) -> (pid str) p)",
    "(def bad ((p (pid i64))) -> i64 (send p 1))",
    "(def bad () -> i64 (recv))",
    "(def bad () -> i64 (recv-timeout 10))",
    "(def bad () -> (pid i64) (self))",
    "(def bad () -> (pid i64) (make-pid 1 2))",
    "(def bad ((p (pid i64))) -> i64 (monitor p))",
    "(def bad () -> i64 (spawn (lambda () 0) nil))",
    "(def bad () -> i64 (recv-match (x x)))",
    "(def bad ((x (or))) -> i64 0)",
    "(def bad ((x (or i64))) -> i64 0)",
    "(def bad ((x (or nil))) -> i64 0)",
    "(def bad ((x (or nil nil))) -> i64 0)",
    "(def bad ((x (or i64 !vec))) -> i64 0)",
    "(def bad ((x (or i64 (!vec i64)))) -> i64 0)",
    "(type UV (!vec i64)) (def bad ((x (or i64 UV))) -> i64 0)",
    "(type UV (!vec i64)) (def bad ((x (or UV UV))) -> i64 0)",
    "(type or i64)",
    "(def bad ((x (or i64 any))) -> (or i64 any) x)",
    "(def bad ((x (or i64 any))) -> i64 (if (numberp x) (fx+ x 0) 0))",
    "(def bad ((x (or i64 (values i64 str)))) -> i64 0)",
    "(def bad () -> (or i64 str) (+ 1152921504606846975 1))",
    "(def bad () -> (or i64 str) nil)",
    "(def bad ((x (or i64 str))) -> i64 (+ x 1))",
    "(def bad ((x (or i64 str))) -> i64 (len x))",
    "(def bad ((x (or i64 str))) -> bool (< x 10))",
    "(def bad ((x (or i64 str))) -> i64 x)",
    "(def bad ((x (or i64 str))) -> bool (if x t nil))",
    "(def bad ((x (or i64 str))) -> bool (equal x 1))",
    "(def bad ((x (or i64 str))) -> i64 (if (numberp x) (len x) 0))",
    "(def bad ((x (or i64 str))) -> i64 (if (stringp x) 0 (len x)))",
    "(def bad ((x (or i64 str sym))) -> i64 (if (stringp x) (len x) (+ x 1)))",
    "(def bad ((x (or (vec i64) (pvec i64)))) -> i64 (if (vecp x) (vec-len x) 0))",
    "(def bad ((x (or (list i64) str))) -> i64 (if (pairp x) 0 (len x)))",
    "(def bad ((x (or bool i64))) -> bool (and (not (numberp x)) (equal x t)))",
    "(def bad ((x (or bool i64))) -> i64 (if (numberp x) (fx+ x 0) 0))",
    "(def bad ((v (vec (or i64 str)))) -> i64 (requires (> (len v) 0)) (let ((x (vec-ref v 0))) (if (symbolp x) (/ 1 0) 0)))",
    "(def bad ((x (or i64 str))) -> bool (let ((numberp (lambda ((z (or i64 str))) -> bool t))) (and (numberp x) (> x 0))))",
    "(def bad ((a i64)) -> i64 (let ((x (= a 0))) (if (symbolp x) (/ 1 0) 0)))",
    "(def bad () -> i64 (if (symbolp t) (/ 1 0) 0))",
    "(def bad () -> bool (ensures (not (symbolp result))) t)",
    "(def bad ((a i64)) -> i64 (bind ((x (or bool i64)) (y i64)) (values (= a 0) 1) (if (symbolp x) (/ 1 0) 0)))",
    "(def bad ((x (or i64 str))) -> i64 (let ((r (or (numberp x) (len x)))) (if (symbolp r) (/ 1 0) 0)))",
    "(def bad ((m (map str (or i64 str)))) -> i64 (let ((v (map-get-or m \"k\" (+ 1152921504606846975 1)))) 0))",
    "(def __xa_recv_mbox_raw () -> i64 0)",
    "(def bad ((a i64) &rest (xs (list i64))) -> i64 a)",
    "(def bad (a &rest xs) a)",
    "(def bad () -> i64 (let ((f (lambda ((a i64) &rest (xs (list i64))) -> i64 a))) 0))",
    "(def bad (a &rest) !io a)",
    "(def bad (a &rest xs ys) !io a)",
    "(def bad (&rest &rest) !io 0)",
    "(def bad ((a i64) &rest (a (list i64))) -> i64 !io a)",
    "(def bad (&rest (xs i64)) -> i64 !io 0)",
    "(def bad (&rest (xs (vec i64))) -> i64 !io 0)",
    "(def bad (&rest (xs (? (list i64)))) -> i64 !io 0)",
    "(def bad (&rest (xs (list !vec))) -> i64 !io 0)",
    "(type UV (!vec i64)) (def bad (&rest (xs (list UV))) -> i64 !io 0)",
    "(def bad () -> i64 !io (let ((f (lambda (&rest (xs i64)) -> i64 0))) 0))",
    "(def bad () -> i64 (let ((&rest 1)) 0))",
    "(def bad () -> i64 (let (((&rest i64) 1)) 0))",
    "(def bad () -> i64 (let* ((&rest 1)) 0))",
    "(def bad () -> i64 (par-let (((&rest i64) 1)) 0))",
    "(module mrest (def bad () -> i64 (let ((&rest 1)) 0)))"
  ];
}

/** Test 18: Wave-T9A (pid M), (or T1 T2 ...) unions + flow-sensitive narrowing, and &rest (xs (list T)) validation. */
/** @caps (!io !try) */
export function xanStT9aUnionsPidRest(): unknown {
  const okSrc = xanStT9aUnionsPidRestOkSrc();
  const okR = xanVerifySource(okSrc);
  const badSrcs = xanStT9aUnionsPidRestBadSrcs();
  const badR = xanStAllRejected(badSrcs, 0n);
  const eqGood = [
    cons(
      "(def f ((x (or i64 (or str sym)))) -> (or i64 str sym) x)",
      "(def f ((x (or i64 str sym))) -> (or (or i64 str) sym) x)"
    ),
    cons(
      "(def f ((x (or i64 nil))) -> (or nil i64) (if (null x) nil x))",
      "(def f ((x (? i64))) -> (? i64) (if (null x) nil x))"
    ),
    cons(
      "(def f ((x (or i64 i64))) -> i64 (requires (and (>= x 0) (< x 100))) (+ x 0))",
      "(def f ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) x)"
    ),
    cons(
      "(def f ((x (or i64 str))) -> i64 (if (numberp x) (fx+ x 0) (len x)))",
      "(def f ((x (or i64 str))) -> i64 (if (stringp x) (len x) x))"
    ),
    cons("(def f ((x (or i64 fixnum))) -> i64 x)", "(def f ((x i64)) -> i64 x)")
  ];
  const eqBad = [
    cons("(def f ((x (or i64 str))) -> (or i64 str) x)", "(def f ((x (or i64 sym))) -> (or i64 sym) x)"),
    cons(
      "(def f ((x (or i64 str))) -> i64 (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 0) 0) (len x)))",
      "(def f ((x (or i64 str))) -> i64 (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x)))"
    ),
    cons("(def f ((p (pid i64))) -> (pid i64) p)", "(def f ((p (pid str))) -> (pid str) p)"),
    cons("(def f ((xs (list i64))) -> i64 !io 0)", "(def f (&rest (xs (list i64))) -> i64 !io 0)"),
    cons("(def f ((a i64)) -> i64 (if (symbolp (= a 0)) 1 0))", "(def f ((a i64)) -> i64 0)")
  ];
  const eqFail = xanStEquivSuiteFail(eqGood, eqBad, "eq", "an invalid T9A equivalence was unexpectedly accepted", 1n);
  const ok = (al_truthy(head(okR)) ? (al_truthy(head(badR)) ? al_bool((eqFail === null)) : null) : null);
  return xanStReport(
    "t9a-unions-pid-rest",
    ok,
    (al_truthy(ok) ? ("positive=ok " + xanStRejCount(badR, badSrcs) + xanStEquivCounts(eqGood, eqBad)) : ((head(okR) === null) ? ("positive suite failed: " + al_str(tail(okR))) : ((head(badR) === null) ? tail(badR) : eqFail)))
  );
}

/** Self-test table: the ok-src binding of xan-st-t9b-eff-data-and-len-vecs. */
// local
function xanStT9bEffDataAndLenVecsOkSrc(): unknown {
  return ("(type (Handler !e) (fn (i64) i64 !e))\n" + "(type Vec4 (i64-vec 4))\n" + "(struct (Router !e) (handler (fn (i64) i64 !e)) (tag i64))\n" + "(struct (Slot a !e) (h (fn (a) a !e)) (n i64))\n" + "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n" + "(def (r-tag !e) ((r (Router !e))) -> i64 (ensures (= result (Router-tag r))) (Router-tag r))\n" + "(def r-tag-io ((r (Router !io))) -> i64 (Router-tag r))\n" + "(def r-tag-pure ((r (Router ()))) -> i64 (Router-tag r))\n" + "(def (r-mk !e) ((h (Handler !e))) -> (Router !e) (make-Router h 7))\n" + "(def (p-mk !e) () -> (Pipe i64 !e) (PNone))\n" + "(def h-io ((h (Handler !io))) -> i64 1)\n" + "(def (read-slot-n !e) ((p (Slot i64 !e))) -> i64 (Slot-n p))\n" + "(def (pipe-tag !e) ((p (Pipe i64 !e))) -> i64\n" + "  (ensures (>= result 0))\n" + "  (match p ((PNone) 0) ((PStep f) 1)))\n" + "(def len-i64 ((v (i64-vec 4))) -> i64 (ensures (= result 4)) (i64-vec-len v))\n" + "(def get-u8 ((v (u8-vec 4))) -> i64\n" + "  (ensures (and (>= result 0) (<= result 255)))\n" + "  (u8-vec-ref v 3))\n" + "(def sum-i32 ((v (i32-vec 2))) -> i64 (+ (i32-vec-ref v 0) (i32-vec-ref v 1)))\n" + "(def third ((v (vec i64 3))) -> i64 (vec-ref v 2))\n" + "(def uniq-len ((v (!i64-vec 8))) -> i64 (ensures (= result 8)) (i64-vec-len v))\n" + "(def uniq-vec ((v (!vec i64 3))) -> i64 (ensures (= result 3)) (vec-len v))\n" + "(def zero-len ((v (i64-vec 0))) -> i64 (ensures (= result 0)) (i64-vec-len v))\n" + "(def big-ok ((v (u8-vec 1048576))) -> i64 (ensures (= result 1048576)) (u8-vec-len v))\n" + "(def alias-len ((v Vec4)) -> i64 (ensures (= result 4)) (i64-vec-len v))\n" + "(def eff-len ((v (i64-vec 4))) -> i64 !io (i64-vec-len v))\n" + "(def mk4 () -> (i64-vec 4) (i64-vec-make 4 0))\n" + "(def chain () -> i64 (ensures (= result 4)) (len-i64 (mk4)))\n" + "(module t9bm\n" + "  (export Gate Gate-tag gate-sum)\n" + "  (struct (Gate !e) (h (fn (i64) i64 !e)) (tag i64))\n" + "  (def gate-sum ((v (u8-vec 2))) -> i64\n" + "    (ensures (>= result 0))\n" + "    (+ (u8-vec-ref v 0) (u8-vec-ref v 1))))\n" + "(import t9bm :as g9)\n" + "(def use-g9 ((v (u8-vec 2))) -> i64 (ensures (>= result 0)) (g9/gate-sum v))\n" + "(def use-gate ((r (g9/Gate !io))) -> i64 (g9/Gate-tag r))\n" + "(struct (Two !a !b) (f (fn (i64) i64 !a)) (g (fn (i64) i64 !b)))\n" + "(def (two-same !a !b) ((x (Two !a !b))) -> (fn (i64) i64 !a) (Two-f x))\n" + "(def two-mk-io ((h (fn (i64) i64 !io))) -> (Router !io) (make-Router h 1))\n" + "(def two-pure ((r (Router ()))) -> (fn (i64) i64) (Router-handler r))\n" + "(type (WrapEff !e) (fn (i64) i64 (!io !e)))\n" + "(type (WrapEff2 !e) (Handler (!io !e)))\n" + "(def wrap-eff-pure ((h (WrapEff !pure))) -> (fn (i64) i64 !io) h)\n" + "(def wrap-eff-empty ((h (WrapEff ()))) -> (fn (i64) i64 !io) h)\n" + "(def wrap-eff-list ((h (WrapEff (!fs !net)))) -> (fn (i64) i64 (!io !fs !net)) h)\n" + "(def wrap-eff2-pure ((h (WrapEff2 !pure))) -> (fn (i64) i64 !io) h)\n");
}

/** Self-test table: the bad-srcs binding of xan-st-t9b-eff-data-and-len-vecs. */
// local
function xanStT9bEffDataAndLenVecsBadSrcs(): unknown {
  return [
    "(struct (S !io) (x i64))",
    "(struct (S !dyn) (x i64))",
    "(data (D !io) (Mk (x i64)))",
    "(type (Tz !io) (fn (i64) i64 !io))",
    "(struct (S !vec) (x i64))",
    "(struct (S !i64-vec) (x i64))",
    "(struct (S !pure) (x i64))",
    "(struct (S !e !e) (x i64))",
    "(struct (S !) (x i64))",
    "(struct (S !e2) (h (fn (i64) i64 !e)))",
    "(data (D !e2) (Mk (f (fn (i64) i64 !e))))",
    "(type (Tz !e2) (fn (i64) i64 !e))",
    "(struct (Router !e) (tag i64)) (def bad ((r (Router i64))) -> i64 (Router-tag r))",
    "(struct (Router !e) (tag i64)) (def bad ((r (Router !vec))) -> i64 (Router-tag r))",
    "(struct (Router !e) (tag i64)) (def bad ((r Router)) -> i64 (Router-tag r))",
    "(struct (Router !e) (tag i64)) (def bad ((r (Router !e !io))) -> i64 7)",
    "(struct (Router !e) (tag i64)) (def bad ((r (Router !e))) -> i64 7)",
    "(struct (Router a) (tag a)) (def bad ((r (Router !io))) -> i64 7)",
    "(struct (S !e) (x i64)) (def bad ((s (S i64))) -> i64 (S-x s))",
    "(type (Handler !e) (fn (i64) i64 !e)) (def bad ((h (Handler i64))) -> i64 7)",
    ("(struct (Two !a !b) (f (fn (i64) i64 !a)) (g (fn (i64) i64 !b)))" + " (def (p !a !b) ((x (Two !b !a))) -> (fn (i64) i64 !a) (Two-f x))"),
    ("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))" + " (def (f !e) ((r (Router !io))) -> (fn (i64) i64 !e) (Router-h r))"),
    ("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))" + " (def bad ((r (Router !io))) -> (fn (i64) i64) (Router-h r))"),
    ("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))" + " (def bad ((h (fn (i64) i64 !io))) -> (Router ()) (make-Router h 1))"),
    ("(struct (Router !e) (h (fn (i64) i64 !e)))" + " (def (c !e) ((s (Router !e)) (x i64)) -> i64 (funcall (Router-h s) x))"),
    ("(struct (Router !e) (tag i64)) (def p ((r (Router ()))) -> i64 (Router-tag r))" + " (def q ((r (Router !io))) -> i64 (p r))"),
    "(def bad ((v (i64-vec -1))) -> i64 0)",
    "(def bad ((v (i64-vec 1048577))) -> i64 0)",
    "(def bad ((v (i64-vec x))) -> i64 0)",
    "(def bad ((v (i64-vec))) -> i64 0)",
    "(def bad ((v (i64-vec 4 4))) -> i64 0)",
    "(def bad ((v (vec i64 -3))) -> i64 0)",
    "(def bad ((v (vec i64 4 4))) -> i64 0)",
    "(def bad ((v (!vec i64 -1))) -> i64 0)",
    "(def bad ((v (!i64-vec -1))) -> i64 0)",
    "(def bad ((v (u8-vec \"4\"))) -> i64 0)",
    "(def bad ((v (pvec i64 3))) -> i64 0)",
    "(def bad ((v (map i64 str 2))) -> i64 0)",
    "(struct S (v (i64-vec -2)))",
    "(def bad ((v (list (i64-vec -1)))) -> i64 0)",
    "(type Vec4 (i64-vec 4)) (def bad ((v (Vec4 3))) -> i64 0)",
    "(struct Holder (v (i64-vec 4)) (k i64))",
    "(data Dv (Mk (v (u8-vec 4))))",
    "(def bad () -> i64 (let (((w (u8-vec 4)) (u8-vec-make 1 0))) 7))",
    "(def bad () -> i64 (let ((g (lambda ((v (i64-vec 4))) -> i64 0))) 0))",
    "(def bad () -> i64 (let ((g (lambda ((v i64)) -> (i64-vec 4) (i64-vec-make 4 0)))) 0))",
    "(def bad ((v (list (i64-vec 4)))) -> i64 0)",
    "(def bad ((v (vec (i64-vec 2) 3))) -> i64 0)",
    "(def bad ((p (pair (i64-vec 4) i64))) -> i64 0)",
    "(def bad ((v (? (i64-vec 4)))) -> i64 0)",
    "(def bad ((v (or (i64-vec 4) str))) -> i64 0)",
    "(def bad (&rest (xs (list (i64-vec 4)))) -> i64 !io 0)",
    "(def bad () -> (values (i64-vec 4) i64) (values (i64-vec-make 4 0) 1))",
    "(type Vec4 (i64-vec 4)) (struct Holder (v Vec4))",
    "(def bad ((v (u8-vec 4))) -> i64 (u8-vec-ref v 4))",
    "(def bad ((v (i32-vec 2))) -> i64 (i32-vec-ref v 2))",
    "(def bad ((v (vec i64 3))) -> i64 (vec-ref v 3))",
    "(def bad ((v (u8-vec 4))) -> i64 (ensures (= result 5)) (u8-vec-len v))",
    "(def bad () -> (i64-vec 4) (i64-vec-make 5 0))",
    "(def g3 ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3)) (def bad ((w u8-vec)) -> i64 (g3 w))",
    "(def g3 ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3)) (def bad ((w (u8-vec 3))) -> i64 (g3 w))",
    "(def bad-f64 ((v (f64-vec 8))) -> (f64-vec 4) v)",
    "(def bad-f32 ((v (f32-vec 8))) -> (f32-vec 4) v)",
    "(def bad ((v (f64-vec 4))) -> (f64-vec 4) v)",
    "(def bad ((v (f32-vec 2))) -> (f32-vec 2) v)",
    "(def bad ((v (f64-vec 4))) -> i64 7)",
    "(def bad ((v (!f64-vec 4))) -> i64 7)",
    "(def bad ((v (!f32-vec 4))) -> i64 7)",
    "(def bad ((v f64-vec)) -> (f64-vec 4) v)",
    "(def bad ((v f32-vec)) -> (f32-vec 4) v)",
    "(type Cells (f64-vec 4)) (def bad ((v Cells)) -> i64 7)",
    "(struct Lanes (v (f64-vec 4)))",
    "(def bad ((v (list (f64-vec 4)))) -> i64 0)",
    "(def bad ((v (f32-vec 4))) -> i64 (ensures (= result 4)) (f32-vec-len v))",
    "(def bad ((v (f64-vec 4))) -> f64 (f64-vec-ref v 0))"
  ];
}

/**
 * Test 19: Wave-T9B effect-parameterized struct/data/type headers and length-indexed vectors, proving bounds
 * obligations discharge from the injected length invariant alone and that every unmodelled form fails closed.
 */
/** @caps (!io !try) */
export function xanStT9bEffDataAndLenVecs(): unknown {
  const okSrc = xanStT9bEffDataAndLenVecsOkSrc();
  const okR = xanVerifySource(okSrc);
  const badSrcs = xanStT9bEffDataAndLenVecsBadSrcs();
  const badR = xanStAllRejected(badSrcs, 0n);
  const eqGood = [
    cons("(def f ((v (i64-vec 4))) -> i64 (+ (i64-vec-len v) 0))", "(def f ((v (i64-vec 4))) -> i64 4)"),
    cons(
      ("(struct (Router !e) (tag i64))" + " (def (f !e) ((r (Router !e)) (x i64)) -> i64" + " (requires (and (>= x 0) (< x 100))) (+ x 0))"),
      ("(struct (Router !e) (tag i64))" + " (def (f !e) ((r (Router !e)) (x i64)) -> i64" + " (requires (and (>= x 0) (< x 100))) x)")
    ),
    cons("(def f ((v (vec i64 3))) -> i64 (vec-len v))", "(def f ((v (vec i64 3))) -> i64 3)")
  ];
  const eqBad = [
    cons("(def f ((v (i64-vec 4))) -> i64 (i64-vec-len v))", "(def f ((v (i64-vec 4))) -> i64 5)"),
    cons(
      "(def f ((v (i64-vec 4))) -> i64 (i64-vec-len v))",
      "(def f ((v (i64-vec 5))) -> i64 (i64-vec-len v))"
    ),
    cons(
      "(def f ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3))",
      "(def f ((v (u8-vec 4))) -> i64 (u8-vec-ref v 2))"
    ),
    cons(
      ("(struct (Router !e) (tag i64))" + " (def f ((r (Router !io)) (x i64)) -> i64" + " (requires (and (>= x 0) (< x 100))) x)"),
      ("(struct (Router !e) (tag i64))" + " (def f ((r (Router ())) (x i64)) -> i64" + " (requires (and (>= x 0) (< x 100))) x)")
    )
  ];
  const eqFail = xanStEquivSuiteFail(eqGood, eqBad, "eq", "an invalid T9B equivalence was unexpectedly accepted", 1n);
  const ok = (al_truthy(head(okR)) ? (al_truthy(head(badR)) ? al_bool((eqFail === null)) : null) : null);
  return xanStReport(
    "t9b-eff-data-and-len-vecs",
    ok,
    (al_truthy(ok) ? ("positive=ok " + xanStRejCount(badR, badSrcs) + xanStEquivCounts(eqGood, eqBad)) : ((head(okR) === null) ? ("positive suite failed: " + al_str(tail(okR))) : ((head(badR) === null) ? tail(badR) : eqFail)))
  );
}

/** Self-test table: the ok-src binding of xan-st-t9c-traits-constrained-generics. */
// local
function xanStT9cTraitsConstrainedGenericsOkSrc(ord: unknown, ordImpl: unknown): unknown {
  return (ord + "(trait (Show b) (shw ((x b)) -> i64 (ensures (>= result 0))))\n" + "(trait (Tag c) (tg ((x c)) -> i64))\n" + ordImpl + "(impl (Show i64) (def shw ((x i64)) -> i64 (ensures (>= result 1)) 1))\n" + "(impl (Show str) (def shw ((x str)) -> i64 2))\n" + "(impl (Tag bool) (def tg ((x bool)) -> i64 (if x 1 0)))\n" + "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a\n" + "  (ensures (and (>= result x) (>= result y)))\n" + "  (if (>= (cmp x y) 0) x y))\n" + "(def (tagged (b Show)) ((v b)) -> i64 (ensures (>= result 0)) (shw v))\n" + "(def (flag (c Tag)) ((v c)) -> i64\n" + "  (ensures (>= result 0))\n" + "  (let ((r (tg v))) (if (>= r 0) r 0)))\n" + "(def max-i64 ((p i64) (q i64)) -> i64\n" + "  (ensures (and (>= result p) (>= result q))) (max-of p q 0))\n" + "(def max-i64-str ((p i64) (q i64)) -> i64 (ensures (>= result q)) (max-of p q \"k\"))\n" + "(def tag-both ((n i64) (s str)) -> i64 (ensures (>= result 0)) (+ (tagged n) (tagged s)))\n" + "(def flag-bool ((b bool)) -> i64 (ensures (>= result 0)) (flag b))\n" + "(def cmp-direct ((p i64) (q i64)) -> i64\n" + "  (ensures (or (not (>= result 0)) (>= p q))) (cmp p q))\n" + "(def let-recv ((p i64)) -> i64 (ensures (>= result 1)) (let (((u i64) p)) (shw u)))\n" + "(def sum-recv ((p i64)) -> i64 (requires (and (>= p 0) (< p 100)))\n" + "  (ensures (>= result 1)) (shw (+ p 1)))\n" + "(def nested ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (shw (max-of p q 7)))\n" + "(def threaded ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (->> p (max-of q 7) (shw)))\n" + "(def (ord-show (a Ord Show)) ((x a) (y a)) -> i64\n" + "  (ensures (>= result 1))\n" + "  (if (>= (cmp x y) 0) (shw x) (shw y)))\n" + "(def use-ord-show ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (ord-show p q))\n" + "(def ens-result-trait ((p i64)) -> i64\n" + "  (requires (and (>= p 0) (< p 100)))\n" + "  (ensures (>= (cmp result p) 0))\n" + "  (+ p 1))\n" + "(def ref-param-trait ((p i64 (> p 0))) -> i64 (ensures (>= result 1)) (shw p))\n" + "(def parlet-rebind-trait ((x i64)) -> i64 (ensures (= result 2)) (par-let ((x \"k\")) (shw x)))\n");
}

/** Self-test table: the str-src binding of xan-st-t9c-traits-constrained-generics. */
// local
function xanStT9cTraitsConstrainedGenericsStrSrc(ordb: unknown, ordbImpl: unknown): unknown {
  return ("(struct Score (tag str) (pts i64))\n" + "(struct Seg (tag str) (lo Score))\n" + "(data Lvl (Low) (High (n i64)))\n" + ordb + ordbImpl + "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64\n" + "  (cond ((fx< (Score-pts x) (Score-pts y)) -1) ((fx> (Score-pts x) (Score-pts y)) 1) (t 0))))\n" + "(impl (Ord Seg) (def cmp ((x Seg) (y Seg)) -> i64 (cmp (Seg-lo x) (Seg-lo y))))\n" + "(def- lvl-rank ((l Lvl)) -> i64 (match l ((Low) 0) ((High n) 1)))\n" + "(impl (Ord Lvl) (def cmp ((x Lvl) (y Lvl)) -> i64 (cmp (lvl-rank x) (lvl-rank y))))\n" + "(def ctor-recv ((s str) (p i64)) -> i64\n" + "  (ensures (and (>= result -1) (<= result 1))) (cmp (make-Score s p) (make-Score s p)))\n" + "(def (bigger (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))\n" + "(def top-score ((p Score) (q Score)) -> Score (bigger p q))\n" + "(def top-lvl ((p Lvl) (q Lvl)) -> Lvl (bigger p q))\n" + "(def (vhead (a Ord)) ((v (vec a 4))) -> i64\n" + "  (ensures (and (>= result -1) (<= result 1))) (cmp (vec-ref v 0) (vec-ref v 1)))\n" + "(def vhead-score ((v (vec Score 4))) -> i64\n" + "  (ensures (and (>= result -1) (<= result 1))) (vhead v))\n");
}

/** Self-test table chunk 1/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items). */
// local
function xanStT9cTraitsConstrainedGenericsBadSrcs1(ord: unknown, ordImpl: unknown, ordb: unknown, ordPlain: unknown, shPlain: unknown): unknown {
  return [
    ("(struct Bad (tag str) (v f64)) " + ord + "(impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))"),
    (ord + "(impl (Ord Nope) (def cmp ((x Nope) (y Nope)) -> i64 0))"),
    ("(struct Box (tag str) (v (list i64))) " + ord + "(impl (Ord Box) (def cmp ((x Box) (y Box)) -> i64 0))"),
    ("(struct (G a) (tag str) (v a)) " + ord + "(impl (Ord G) (def cmp ((x G) (y G)) -> i64 0))"),
    ("(data Bad (A) (B (v f64))) " + ord + "(impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))"),
    ("(struct A (tag str) (v B)) (struct B (tag str) (v f64)) " + ord + "(impl (Ord A) (def cmp ((x A) (y A)) -> i64 0))"),
    ("(struct Score (tag str) (pts i64)) " + ordb + "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 5))"),
    ("(struct Score (tag str) (pts i64)) " + ordb + "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 0))" + " (def h ((xs (list Score))) -> i64 (cmp xs xs))"),
    (ord + ordImpl + "(trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def (g (b Sh)) ((xs (list b))) -> i64 (cmp (car xs) (car xs)))" + " (def top ((v (list i64))) -> i64 (g v))"),
    (ord + ordImpl + "(trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def (inner (b Sh)) ((ys (list b))) -> i64 (if (null ys) 0 (shw (car ys))))" + " (def (outer (a Ord)) ((xs (list a))) -> i64 (inner xs))" + " (def top ((v (list i64))) -> i64 (outer v))"),
    ("(struct A (tag str) (v i64)) (trait (Tag x) (tag ((p x)) -> i64))" + " (impl (Tag i64) (def tag ((p i64)) -> i64 1))" + " (impl (Tag A) (def tag ((p A)) -> i64 2))" + " (def (foo a) ((x a)) -> i64 (ensures (= result 2)) (tag x))" + " (def top () -> i64 (ensures (= result 2)) (foo 42))"),
    (ordPlain + shPlain + " (def (id a) ((x a)) -> a x)" + " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0)) (cmp (id x) (id x)))" + " (def top () -> i64 (bad 5))"),
    (ordPlain + shPlain + " (def (ord-vec (a Ord)) ((v (vec a 2))) -> i64 0)" + " (def (bad (b Sh)) ((v (vec b 2))) -> (vec b 2) (ensures (= (ord-vec result) 0)) v)" + " (def top ((v (vec i64 2))) -> (vec i64 2) (bad v))"),
    (ordPlain + shPlain + " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0))" + "   (bind ((y b) (z b)) (if t (values x x) (values x x)) (cmp y z)))" + " (def top () -> i64 (bad 5))"),
    (ordPlain + shPlain + " (def (bad (a Ord) (b Sh)) ((x a) (y b)) -> i64 (ensures (= result 0)) (cmp x y))" + " (def top () -> i64 (bad 1 2))"),
    ("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1))" + " (def top () -> i64 (ensures (= result 1)) (let (((y any) 42)) (tg y)))"),
    ("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1))" + " (impl (Tag str) (def tg ((x str)) -> i64 2))" + " (def (g (a Tag)) ((x (vec a 2)) (y (vec a 2))) -> i64 (tg (vec-ref y 0)))" + " (def top ((x (vec i64 2)) (y (vec str 2))) -> i64 (ensures (= result 1)) (g x y))"),
    ("(struct S1 (tag str) (v i64)) (struct S2 (tag str) (v i64))" + " (struct S3 (tag str) (v i64)) (struct S4 (tag str) (v i64))" + " (trait (Tag a) (tg ((x a)) -> i64))" + " (impl (Tag i64) (def tg ((x i64)) -> i64 1))" + " (impl (Tag S1) (def tg ((x S1)) -> i64 1)) (impl (Tag S2) (def tg ((x S2)) -> i64 1))" + " (impl (Tag S3) (def tg ((x S3)) -> i64 1)) (impl (Tag S4) (def tg ((x S4)) -> i64 1))" + " (def (big (p Tag) (q Tag) (r Tag)) ((a p) (b q) (c r)) -> i64 (tg a))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64" + " (requires (and (>= x 0) (< x 100))) (ensures (>= result 0))))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) 0 1)))" + " (def h ((v (vec i64 4))) -> i64 (ensures (>= result 0)) (cmp (vec-ref v 0) 1))"),
    (ord + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
    (ord + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64" + " (cond ((< x y) 1) ((> x y) -1) (t 0))))"),
    (ord + ordImpl + "(impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 0))"),
    "(trait Ord (cmp ((x a) (y a)) -> i64))",
    "(trait (Ord a b) (cmp ((x a) (y a)) -> i64))",
    "(trait (Ord a))",
    "(trait (i64 a) (cmp ((x a) (y a)) -> i64))",
    "(trait (Ord i64) (cmp ((x i64) (y i64)) -> i64))",
    "(trait (Ord !e) (cmp ((x !e) (y !e)) -> i64))",
    "(trait (Ord a) (cmp ((x a) (y a)) i64))",
    "(trait (Ord a) (cmp ((x a) (y f64)) -> i64))",
    "(trait (Ord a) (cmp ((x a) (y a)) -> f64))",
    "(trait (Ord a) (cmp ((x i64) (y a)) -> i64))",
    "(trait (Ord a) (cmp () -> i64))",
    "(trait (Ord a) (cmp ((x a) (x a)) -> i64))",
    "(trait (Ord a) (cmp ((x a) (y a)) -> i64 0))",
    "(trait (Ord a) (cmp ((x a) (y a)) -> i64 !io))",
    "(trait (Ord a) (cmp ((x a) (y a)) -> i64) (cmp ((x a)) -> i64))",
    "(trait (P a) (len ((x a)) -> i64)) (impl (P str) (def len ((x str)) -> i64 0))",
    "(trait (P a) (+ ((x a) (y a)) -> i64)) (impl (P i64) (def + ((x i64) (y i64)) -> i64 0))",
    "(trait (P a) (>= ((x a) (y a)) -> bool)) (impl (P i64) (def >= ((x i64) (y i64)) -> bool t))",
    "(trait (P a) (if ((x a)) -> i64)) (impl (P i64) (def if ((x i64)) -> i64 0))",
    "(trait (P a) (and ((x a)) -> i64)) (impl (P i64) (def and ((x i64)) -> i64 0))",
    "(trait (P a) (ensures ((x a)) -> i64)) (impl (P i64) (def ensures ((x i64)) -> i64 0))",
    "(trait (P a) (decreases ((x a)) -> i64)) (impl (P i64) (def decreases ((x i64)) -> i64 0))",
    "(trait (P a) (case ((x a)) -> i64)) (impl (P i64) (def case ((x i64)) -> i64 0))",
    "(trait (P a) (result ((x a)) -> i64)) (impl (P i64) (def result ((x i64)) -> i64 0))"
  ];
}

/** Self-test table chunk 2/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items). */
// local
function xanStT9cTraitsConstrainedGenericsBadSrcs2(ord: unknown, ordImpl: unknown, ordb: unknown, ordPlain: unknown, shPlain: unknown): unknown {
  return [
    ("(trait (P a) (quasiquote ((x a)) -> i64))" + " (impl (P i64) (def quasiquote ((x i64)) -> i64 0))" + " (def h ((n i64)) -> i64 (ensures (= result 0)) `5)"),
    "(trait (P a) (assert ((x a)) -> i64)) (impl (P i64) (def assert ((x i64)) -> i64 0))",
    "(trait (P a) (when ((x a)) -> i64)) (impl (P i64) (def when ((x i64)) -> i64 0))",
    "(trait (P a) (unless ((x a)) -> i64)) (impl (P i64) (def unless ((x i64)) -> i64 0))",
    "(trait (P a) (defmacro ((x a)) -> i64)) (impl (P i64) (def defmacro ((x i64)) -> i64 0))",
    "(trait (P a) (unquote ((x a)) -> i64)) (impl (P i64) (def unquote ((x i64)) -> i64 0))",
    "(trait (P a) (setq ((x a)) -> i64)) (impl (P i64) (def setq ((x i64)) -> i64 0))",
    ("(extern-c c-strlen \"strlen\" ((p i64)) -> i64)" + " (trait (P a) (c-strlen ((x a)) -> i64))" + " (impl (P i64) (def c-strlen ((x i64)) -> i64 0))" + " (def h ((n i64)) -> i64 (ensures (= result 0)) (c-strlen n))"),
    ("(module a (export f) (def f ((x i64)) -> i64 (requires (> x 0)) (ensures (> result 0)) x))" + " (import a) (trait (Q b) (f ((x b)) -> i64)) (impl (Q i64) (def f ((x i64)) -> i64 0))" + " (def g ((n i64)) -> i64 (ensures (= result 0)) (f -5))"),
    ("(type Alias9 i64) (trait (Q b) (Alias9 ((x b)) -> i64))" + " (impl (Q i64) (def Alias9 ((x i64)) -> i64 0))"),
    ("(struct P ((v i64))) (trait (Q a) (make-P ((x a)) -> i64))" + " (impl (Q i64) (def make-P ((x i64)) -> i64 0))" + " (def f ((n i64)) -> i64 (ensures (= result 0)) (make-P n))"),
    ("(data Opt (Some (v i64)) None) (trait (Q a) (none-p ((x a)) -> bool))" + " (impl (Q i64) (def none-p ((x i64)) -> bool t))" + " (def f ((n i64)) -> bool (ensures result) (none-p n))"),
    ("(data shape (circ r)) (trait (P zz) (ff ((x zz)) -> i64))" + " (impl (P i64) (def ff ((x i64)) -> i64 0)) (def h ((n i64)) -> i64 (ff n))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Shw b) (shw ((x b)) -> i64))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl (Shw str) (def shw ((x str)) -> i64 0))" + " (def (gen (a Ord) (b Shw)) ((p a) (q b)) -> i64 (let ((q p) (r q)) (cmp r r)))" + " (def top ((n i64) (s str)) -> i64 (gen n s))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord str) (def cmp ((x str) (y str)) -> i64 0))" + " (def (len (a Ord)) ((x a)) -> i64 (ensures (= result 0)) 0)" + " (def f ((s str)) -> i64 (ensures (= result 0)) (len s))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (def (not (a Ord)) ((x a)) -> i64 0) (def f ((p i64)) -> i64 (not p))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))" + " (trait (Cmp2 b) (cmp ((x b) (y b)) -> i64))"),
    (ord + ord),
    "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))",
    (ord + "(impl (Ord f64) (def cmp ((x f64) (y f64)) -> i64 0))"),
    (ord + "(impl (Ord (vec i64)) (def cmp ((x i64) (y i64)) -> i64 0))"),
    (ord + "(impl Ord (def cmp ((x i64) (y i64)) -> i64 0))"),
    (ord + "(impl (Ord i64))"),
    (ord + ordImpl + ordImpl),
    (ord + "(impl (Ord i64) (def cmp ((x i64)) -> i64 0))"),
    (ord + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> bool t))"),
    (ord + "(impl (Ord i64) (def cmp ((p i64) (q i64)) -> i64 0))"),
    (ord + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 !io 0))"),
    (ord + "(impl (Ord i64) (def- cmp ((x i64) (y i64)) -> i64 0))"),
    (ord + "(impl (Ord i64) (struct S (v i64)))"),
    (ord + "(impl (Ord i64) (def zzz ((x i64)) -> i64 0))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
    (ord + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0)))" + " (def cmp ((x i64) (y i64)) -> i64 0))"),
    (ord + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cmp x y)))"),
    (ord + ordImpl + "(def (f (a Ord) b) ((x a) (y b)) -> i64 (cmp x x))"),
    (ord + ordImpl + "(def (f (a Ord) (a Ord)) ((x a) (y a)) -> i64 (cmp x y))"),
    (ord + ordImpl + "(def (f (a Nope)) ((x a)) -> i64 (cmp x x))"),
    (ord + ordImpl + "(def (f (a Ord) (b Ord)) ((x a) &rest (ys (list b))) -> i64 (cmp x x))"),
    (ord + ordImpl + "(def (f (i64 Ord)) ((x i64)) -> i64 (cmp x x))"),
    (ord + "(def (f (a Ord)) ((x a)) -> i64 (cmp x x))"),
    ("(trait (Show b) (shw ((x b)) -> i64 (ensures (>= result 0))))" + " (impl (Show i64) (def shw ((x i64)) -> i64 1))" + " (impl (Show str) (def shw ((x str)) -> i64 0))" + " (def (g (b Show)) ((v b)) -> i64 (ensures (>= result 1)) (shw v))"),
    (ord + ordImpl + " (def (mx (a Ord)) ((x a) (y a)) -> a (ensures (> result x)) (if (>= (cmp x y) 0) x y))"),
    (ord + ordImpl + "(def h ((v (vec i64))) -> i64 (cmp (vec-ref v 0) 1))"),
    (ord + ordImpl + "(def h ((x i64)) -> i64 (cmp x))"),
    (ord + ordImpl + "(def h ((x i64)) -> i64 (cmp x x x))"),
    (ord + ordImpl + "(def h ((x i64)) -> i64 (funcall cmp x x))"),
    (ord + ordImpl + "(def h ((s str)) -> i64 (cmp s s))"),
    (ord + ordImpl + "(def h ((x bool)) -> i64 (cmp x x))"),
    (ord + ordImpl + "(trait (Show b) (shw ((x b)) -> i64))" + " (impl (Show i64) (def shw ((x i64)) -> i64 1))" + " (def (g (a Show)) ((x a)) -> i64 (cmp x x))"),
    (ord + ordImpl + "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" + " (def h ((x i64)) -> i64 (mx x))"),
    (ord + ordImpl + "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" + " (def h ((x i64) (s str)) -> i64 (mx x s))"),
    (ord + ordImpl + "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" + " (def h ((x i64)) -> i64 (funcall mx x x))"),
    (ord + ordImpl + "(def h ((x i64)) -> i64 (let ((cmp 1)) (+ cmp 1)))"),
    (ord + ordImpl + "(def h ((cmp i64)) -> i64 (+ cmp 1))"),
    (ord + ordImpl + "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" + " (def h ((x i64)) -> i64 (let ((mx 1)) (+ mx 1)))"),
    (ord + ordImpl + "(def cmp ((x i64)) -> i64 0)"),
    ("(struct P (v i64)) " + ordImpl + "(trait (Q a) (P-v ((x a)) -> i64)) (impl (Q i64) (def P-v ((x i64)) -> i64 0))"),
    ("(struct P (v i64)) (trait (Q a) (make-P ((x a)) -> i64))" + " (impl (Q i64) (def make-P ((x i64)) -> i64 0))"),
    ("(data D (A) (B (n i64))) (trait (Q a) (B ((x a)) -> i64))" + " (impl (Q i64) (def B ((x i64)) -> i64 0))"),
    ("(data D (A) (B (n i64))) (trait (Q a) (cmp ((x a)) -> i64))" + " (impl (Q i64) (def cmp ((x i64)) -> i64 0))" + " (def (d-p (a Q)) ((x a)) -> i64 0)")
  ];
}

/** Self-test table chunk 3/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items). */
// local
function xanStT9cTraitsConstrainedGenericsBadSrcs3(ord: unknown, ordImpl: unknown, ordb: unknown, ordPlain: unknown, shPlain: unknown): unknown {
  return [
    ("(trait (Sh a) (shw ((x a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def f () -> i64 (ensures (= result 2)) (case 'shw (shw 1) (else 2)))"),
    ("(trait (Sh a) (shw ((x a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def f ((s sym)) -> i64 (ensures (= result 2)) (case s (shw 1) (else 2)))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def (g (b Sh)) ((v b)) -> i64 (let ((u v)) (cmp u u)))" + " (def top ((n i64)) -> i64 (g n))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def (g (a Ord) (b Sh)) ((u a) (v b)) -> i64 (ensures (= result 0)) (par-let ((u v)) (cmp u u)))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def (g (a Ord) (b Sh)) ((u a) (v b)) -> i64 (ensures (= result 0)) (bind (u) (values v) (cmp u u)))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (cmp (if t v v) v))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (let ((u (if t v v))) (cmp u u)))"),
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))" + " (def (f (a Ord)) ((x a)) -> i64 (cmp x x))" + " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (f v))"),
    (ord + ordImpl + "(def (f (a Ord Ord)) ((x a)) -> i64 (cmp x x))"),
    (ord + ordImpl + "(trait (OnlyStr b) (os ((x b)) -> i64))" + " (impl (OnlyStr str) (def os ((x str)) -> i64 0))" + " (def (f (a Ord OnlyStr)) ((x a)) -> i64 (cmp x x))"),
    (ord + ordImpl + "(def __xat_impl_ord_i64_cmp ((x i64) (y i64)) -> i64 0)"),
    (ord + ordImpl + "(def h ((__xat_x i64)) -> i64 __xat_x)"),
    (ord + ordImpl + "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" + " (def h ((x i64)) -> i64 (mx__xat_i64 x x))"),
    ("(module m (export f) " + ord + ordImpl + " (def f ((x i64)) -> i64 (cmp x x)))" + " (module n (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
    ("(module m (export f)" + " (trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqp ((x a) (y a)) -> bool))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (def f ((x i64)) -> i64 (cmp x x)))")
  ];
}

/** Assemble the bad-srcs table of xan-st-t9c-traits-constrained-generics from its ordered chunks. */
// local
function xanStT9cTraitsConstrainedGenericsBadSrcs(ord: unknown, ordImpl: unknown, ordb: unknown, ordPlain: unknown, shPlain: unknown): unknown {
  return append(
    xanStT9cTraitsConstrainedGenericsBadSrcs1(ord, ordImpl, ordb, ordPlain, shPlain),
    append(
      xanStT9cTraitsConstrainedGenericsBadSrcs2(ord, ordImpl, ordb, ordPlain, shPlain),
      xanStT9cTraitsConstrainedGenericsBadSrcs3(ord, ordImpl, ordb, ordPlain, shPlain)
    )
  );
}

/** Self-test table: the eq-good binding of xan-st-t9c-traits-constrained-generics. */
// local
function xanStT9cTraitsConstrainedGenericsEqGood(tag: unknown): unknown {
  return [
    cons((tag + "(def h ((p i64)) -> i64 (+ (tg p) 0))"), (tag + "(def h ((p i64)) -> i64 (tg p))")),
    cons(
      ("(trait (Tag c) (tg ((x c)) -> i64))" + " (impl (Tag i64) (def tg ((x i64)) -> i64 (+ 7 0)))" + " (def h ((p i64)) -> i64 (tg p))"),
      (tag + "(def h ((p i64)) -> i64 (tg p))")
    ),
    cons(
      (tag + "(def (gg (c Tag)) ((x c)) -> i64 (+ (tg x) 0))" + " (def h ((p i64)) -> i64 (gg p))"),
      (tag + "(def (gg (c Tag)) ((x c)) -> i64 (tg x))" + " (def h ((p i64)) -> i64 (gg p))")
    )
  ];
}

/** Self-test table: the eq-bad binding of xan-st-t9c-traits-constrained-generics. */
// local
function xanStT9cTraitsConstrainedGenericsEqBad(tag: unknown): unknown {
  return [
    cons(
      (tag + "(def h ((p i64)) -> i64 (tg p))"),
      ("(trait (Tag c) (tg ((x c)) -> i64))" + " (impl (Tag i64) (def tg ((x i64)) -> i64 8))" + " (def h ((p i64)) -> i64 (tg p))")
    ),
    cons(
      (tag + "(def (gg (c Tag)) ((x c)) -> i64 (tg x))" + " (def h ((p i64)) -> i64 (gg p))"),
      (tag + "(def (gg (c Tag)) ((x c)) -> i64 (+ (tg x) 1))" + " (def h ((p i64)) -> i64 (gg p))")
    ),
    cons(
      (tag + "(def h ((p i64)) -> i64 (tg p))"),
      ("(trait (Tag c) (tg ((x c)) -> i64 (ensures (>= result 7))))" + " (impl (Tag i64) (def tg ((x i64)) -> i64 7))" + " (def h ((p i64)) -> i64 (tg p))")
    ),
    cons(
      (tag + "(def h ((p i64)) -> i64 (tg p))"),
      ("(trait (Tag c) (tg ((x c)) -> i64))" + " (impl (Tag i64) (def tg ((x i64)) -> i64 7))" + " (impl (Tag str) (def tg ((x str)) -> i64 7))" + " (def h ((p i64)) -> i64 (tg p))")
    )
  ];
}

/** Self-test table: the launder-srcs binding of xan-st-t9c-traits-constrained-generics. */
// local
function xanStT9cTraitsConstrainedGenericsLaunderSrcs(sink: unknown, lstTop: unknown): unknown {
  return [
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0))" + " (let (((u b) (bind ((y b)) (if t (values x) (values x)) y))) (cmp u u))) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((v (list b))) -> i64" + " (fl (bind ((y (list b))) (if t (values v) (values v)) y) 5))" + lstTop),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (fl (list x) 5)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (fv (vec x x) 5)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (let ((l (list x))) (fl l 5))) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (fp (pvec x) 5)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (fv (vec-make 2 x) 5)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b) (v (vec b))) -> i64 (fv (vec-set v 0 x) 5))" + " (def top ((w (vec i64))) -> i64 (bad 5 w))"),
    (sink + " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (append v v) 5))" + lstTop),
    (sink + " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (reverse v) 5))" + lstTop),
    (sink + " (def (bad (b Sh)) ((x b) (pv (pvec b))) -> i64 (fp (pvec-push pv x) 5))" + " (def top ((w (pvec i64))) -> i64 (bad 5 w))"),
    (sink + " (def (bad (b Sh)) ((x b) (pv (pvec b))) -> i64 (fp (pvec-set pv 0 x) 5))" + " (def top ((w (pvec i64))) -> i64 (bad 5 w))"),
    (sink + " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (if t v) 5))" + lstTop),
    (sink + " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (and t v) 5))" + lstTop),
    (sink + " (def (bad (b Sh)) ((v (list b))) -> i64 (match v (z (fl z 5))))" + lstTop),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (cmp (fx+ x 1) 0)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (cmp (string-length x) 0)) (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (cmp (char-code x) 0)) (def top () -> i64 (bad 5))"),
    (sink + " (def len ((x any)) -> any x) (def (bad (b Sh)) ((x b)) -> i64 (cmp (len x) 0))" + " (def top () -> i64 (bad 5))"),
    (sink + " (def (bad (b Sh)) ((x b)) -> i64 (let ((len (lambda (q) x))) (cmp (len 1) 0)))" + " (def top () -> i64 (bad 5))")
  ];
}

/**
 * Test 20: Wave-T9C traits, impls, and constrained generics. Every trait contract must prove at every impl,
 * every constrained generic must prove at every monomorphic instance, concrete callers must inherit those
 * contracts through the lowered names, and every unresolved, duplicated, impure, shadowed, or unmodelled trait
 * construct must fail closed instead of passing vacuously.
 */
/** @caps (!io !try) */
export function xanStT9cTraitsConstrainedGenerics(): unknown {
  const ord = ("(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64\n" + "    (ensures (and (or (not (>= result 0)) (>= x y))\n" + "                  (or (not (< result 0)) (< x y))))))\n");
  const ordImpl = ("(impl (Ord i64)\n" + "  (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n");
  const tag = ("(trait (Tag c) (tg ((x c)) -> i64))" + " (impl (Tag i64) (def tg ((x i64)) -> i64 7)) ");
  const ordb = ("(trait (Ord a)\n" + "  (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1)))))\n");
  const ordbImpl = ("(impl (Ord i64)\n" + "  (def cmp ((x i64) (y i64)) -> i64" + " (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))\n");
  const ordPlain = ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))");
  const shPlain = (" (trait (Sh b) (shw ((x b)) -> i64))" + " (impl (Sh i64) (def shw ((x i64)) -> i64 1))");
  const okSrc = xanStT9cTraitsConstrainedGenericsOkSrc(ord, ordImpl);
  const okR = xanVerifySource(okSrc);
  const strSrc = xanStT9cTraitsConstrainedGenericsStrSrc(ordb, ordbImpl);
  const strR = xanVerifySource(strSrc);
  const badSrcs = xanStT9cTraitsConstrainedGenericsBadSrcs(ord, ordImpl, ordb, ordPlain, shPlain);
  const badR = xanStAllRejected(badSrcs, 0n);
  const eqGood = xanStT9cTraitsConstrainedGenericsEqGood(tag);
  const eqBad = xanStT9cTraitsConstrainedGenericsEqBad(tag);
  const eqFail = xanStEquivSuiteFail(eqGood, eqBad, "eq", "an invalid T9C equivalence was unexpectedly accepted", 1n);
  const sink = (ordPlain + shPlain + " (def (fl (a Ord)) ((xs (list a)) (n a)) -> i64 (cmp n n))" + " (def (fv (a Ord)) ((xs (vec a)) (n a)) -> i64 (cmp n n))" + " (def (fp (a Ord)) ((xs (pvec a)) (n a)) -> i64 (cmp n n))");
  const lstTop = " (def top ((w (list i64))) -> i64 (bad w))";
  const ordb2 = (ordPlain + " (impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 (if x 1 0)))" + shPlain);
  const launderSrcs = xanAppendFast(
    xanStT9cTraitsConstrainedGenericsLaunderSrcs(sink, lstTop),
    xanStT9cR55LaunderSrcs(sink)
  );
  const launderR = xanStAllRejectedWith(launderSrcs, "Unconstrained", 0n);
  const launderOkSrcs = xanAppendFast(
    [
      (sink + " (def (good (b Ord)) ((x b)) -> i64 (fl (list x) x)) (def top () -> i64 (good 5))"),
      (sink + " (def (good (b Ord Sh)) ((x b) (v (list b))) -> i64 (+ (fl (cons x v) x) (shw x)))" + " (def top ((w (list i64))) -> i64 (good 5 w))"),
      (sink + " (def (good (b Ord)) ((x b)) -> i64" + " (let (((u b) (bind ((y b)) (if t (values x) (values x)) y))) (cmp u u))) (def top () -> i64 (good 5))"),
      (ordb2 + " (def (good (b Sh)) ((xs (list b))) -> i64 (cmp (len xs) 0))" + " (def top ((w (list i64))) -> i64 (good w))"),
      (ordb2 + " (def (good (b Sh)) ((x b) (y b)) -> i64 (+ (cmp (equal x y) t) (cmp (eq x y) t)))" + " (def top () -> i64 (good 1 2))"),
      (ordb2 + " (def (good (b Sh)) ((xs (list b))) -> i64 (cmp (null xs) nil))" + " (def top ((w (list i64))) -> i64 (good w))")
    ],
    xanStT9cR55OkSrcs(sink)
  );
  const launderOkR = xanStAllRejectedNot(launderOkSrcs, 0n);
  const bombR = xanStAllRejectedWith(xanStT9cR63BombSrcs(sink), "size limit exceeded", 0n);
  const csBombR = xanStAllRejectedWith(xanStT9cR65CallsubBombSrcs(sink), "type size budget", 0n);
  const ok = (
    al_truthy(head(okR))
      ? (
        al_truthy(head(strR))
          ? (
            al_truthy(head(badR))
              ? (
                (eqFail === null)
                  ? (
                    al_truthy(head(launderR))
                      ? (al_truthy(head(launderOkR)) ? (al_truthy(head(bombR)) ? head(csBombR) : null) : null)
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
  return xanStReport(
    "t9c-traits-constrained-generics",
    ok,
    (al_truthy(ok) ? ("positive=ok defuns=" + al_str(al_at(tail(okR), 0n)) + " kernel_certs=" + al_str(al_at(tail(okR), 4n)) + " struct_adt_container_positive=ok defuns=" + al_str(al_at(tail(strR), 0n)) + " kernel_certs=" + al_str(al_at(tail(strR), 4n)) + " " + xanStRejCount(badR, badSrcs) + xanStEquivCounts(eqGood, eqBad) + " launder_rejected=" + al_str(tail(launderR)) + "/" + al_str(xanProperListLen(launderSrcs)) + " launder_controls_ok=" + al_str(tail(launderOkR)) + "/" + al_str(xanProperListLen(launderOkSrcs))) : ((head(okR) === null) ? ("positive suite failed: " + al_str(tail(okR))) : ((head(strR) === null) ? ("struct/ADT/container suite failed: " + al_str(tail(strR))) : ((head(badR) === null) ? tail(badR) : ((head(launderR) === null) ? tail(launderR) : ((head(launderOkR) === null) ? tail(launderOkR) : ((head(bombR) === null) ? tail(bombR) : ((head(csBombR) === null) ? tail(csBombR) : eqFail))))))))
  );
}

/**
 * Assert that every source is rejected by the verifier with an error message containing `token`, so a case refused
 * for an unrelated reason (an unmodelled op checked later, say) cannot pass for the property under test.
 */
export function xanStAllRejectedWith(srcs: XanStrlist, token: string, idx: bigint): XanRespair {
  if ((srcs === null)) {
    return cons(true, idx);
  } else {
    const r = xanVerifySource(head(srcs));
    if (al_truthy(head(r))) {
      return cons(null, ("case #" + al_str(idx) + " unexpectedly PASSED: " + head(srcs)));
    } else if ((stringFind(al_str(tail(r)), token, 0n) < 0n)) {
      return cons(
        null,
        ("case #" + al_str(idx) + " was rejected without '" + token + "' (" + al_str(tail(r)) + "): " + head(srcs))
      );
    } else {
      return xanStAllRejectedWith(tail(srcs), token, al_wrap((idx + 1n)));
    }
  }
}

/** Run --equiv-orig on each (orig-f . opt-f) pair over shared declarations and count the rejected pairs. */
export function xanStEqvRejected(decls: unknown, pairs: unknown, n: unknown): unknown {
  if ((pairs === null)) {
    return n;
  } else {
    const r = xanVerifyOptEquiv((decls + " " + head(head(pairs))), (decls + " " + tail(head(pairs))));
    return xanStEqvRejected(decls, tail(pairs), (al_truthy(head(r)) ? n : al_wrap((n + 1n))));
  }
}

/** Return nil when every (orig-f . opt-f) pair is proved equivalent over shared declarations, else the first failure. */
export function xanStEqvFirstFail(decls: unknown, pairs: unknown): unknown {
  if ((pairs === null)) {
    return null;
  } else {
    const r = xanVerifyOptEquiv((decls + " " + head(head(pairs))), (decls + " " + tail(head(pairs))));
    if (al_truthy(head(r))) {
      return xanStEqvFirstFail(decls, tail(pairs));
    } else {
      return (head(head(pairs)) + ": " + tail(r));
    }
  }
}

/**
 * Test 19 (R17): --equiv-orig trap model. Most bad pairs have equal values on every returning path, yet on a guard-passing
 * forged input (float or BigInt element, forged boxed field, payload-less ADT) exactly one side traps (live-verified at
 * -O1/-O2/GC64K/alien-eval, see tests/regress/sol3_r17_equiv_trap_asym.aln); the last two fail closed by design.
 */
/** @caps !io */
export function xanStEquivTrapModel(): unknown {
  const decls = ("(data Sm (S0) (S1 (v i64))) (data W (Wr (m Sm))) (struct bx (a i64) (s str)) (struct (G a) (v a) (n i64)) " + "(def id64 ((x i64)) -> i64 x) (def h ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))");
  const bad = [
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))",
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) 1))"
    ),
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (> e 1152921504606846975) 1 0)))",
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (let ((z (id64 e))) (if (> e 1152921504606846975) 1 0))))"
    ),
    cons("(def f ((p bx)) -> i64 (let ((d (bx-a p))) 0))", "(def f ((p bx)) -> i64 0)"),
    cons("(def f ((m Sm)) -> i64 (match m ((S0) 0) ((S1 q) 0)))", "(def f ((m Sm)) -> i64 0)"),
    cons("(def f ((v (vec i64))) -> i64 (let ((d (h v))) 1))", "(def f ((v (vec i64))) -> i64 1)"),
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((z (+ (vec-get-or v 0 0) (vec-get-or v 1 0)))) 0))",
      "(def f ((v (vec i64))) -> i64 0)"
    ),
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((w (S1 (vec-get-or v 0 0)))) 0))",
      "(def f ((v (vec i64))) -> i64 0)"
    ),
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((w (make-bx (vec-get-or v 0 0) \"s\"))) 0))",
      "(def f ((v (vec i64))) -> i64 0)"
    ),
    cons(
      "(def f ((p bx) (v (vec i64))) -> i64 (let ((q (bx-with-a p (vec-get-or v 0 0)))) 0))",
      "(def f ((p bx) (v (vec i64))) -> i64 0)"
    ),
    cons(
      "(def f ((m Sm)) -> i64 (match m ((S0) 0) ((S1 q) 1)))",
      "(def f ((m Sm)) -> i64 (match m ((S0) 0) (_ 1)))"
    ),
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (= e 0) e 0)))",
      "(def f ((v (vec i64))) -> i64 0)"
    ),
    cons(
      "(def f ((m Sm)) -> i64 (match (Wr m) ((Wr (S1 q)) 1) ((Wr (S0)) 1)))",
      "(def f ((m Sm)) -> i64 1)"
    ),
    cons(
      "(def f ((g (G i64)) (w (vec i64))) -> i64 (let ((q (G-with-v g (vec-get-or w 0 0)))) 0))",
      "(def f ((g (G i64)) (w (vec i64))) -> i64 (let ((q (G-with-n g (vec-get-or w 0 0)))) 0))"
    ),
    cons(
      "(def f ((m Sm)) -> i64 (match m ((S1 q) :when (> q 0) 1) (_ 0)))",
      "(def f ((m Sm)) -> i64 (+ (match m ((S1 q) :when (> q 0) 1) (_ 0)) 0))"
    ),
    cons(
      "(def f ((v (vec i64))) -> (list i64) (list (+ (vec-get-or v 0 0) (vec-get-or v 1 0))))",
      "(def f ((v (vec i64))) -> (list i64) (list (+ (vec-get-or v 1 0) (vec-get-or v 0 0))))"
    )
  ];
  const good = [
    cons(
      "(def f ((v (vec i64)) (p bx) (m Sm)) -> i64 (mod (+ (+ (vec-get-or v 0 0) 1) (+ (bx-a p) (match m ((S0) 0) ((S1 q) 1)))) 100))",
      "(def f ((v (vec i64)) (p bx) (m Sm)) -> i64 (mod (+ (+ 1 (vec-get-or v 0 0)) (+ (+ (bx-a p) 0) (match m ((S0) 0) ((S1 r) 1)))) 100))"
    ),
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (< e 5) (> e 0)) (+ e 1) 0)))",
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) (+ 1 e) 0)))"
    ),
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) e 0)))",
      "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) (+ e 0) 0)))"
    ),
    cons("(def f ((v (vec i64))) -> i64 (+ (h v) 0))", "(def f ((v (vec i64))) -> i64 (h v))"),
    cons(
      "(def f ((v (vec i64))) -> Sm (S1 (vec-get-or v 0 0)))",
      "(def f ((v (vec i64))) -> Sm (let ((e (vec-get-or v 0 0))) (S1 e)))"
    ),
    cons(
      "(def f ((v (vec i64)) (p bx)) -> bx (bx-with-a p (vec-get-or v 0 0)))",
      "(def f ((v (vec i64)) (p bx)) -> bx (let ((e (vec-get-or v 0 0))) (bx-with-a p e)))"
    ),
    cons(
      "(def f ((v (vec i64))) -> i64 (let ((z (+ (vec-get-or v 0 0) (vec-get-or v 1 0)))) 0))",
      "(def f ((v (vec i64))) -> i64 (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (let ((z (+ a b))) 0)))"
    ),
    cons(
      "(def f ((v (vec i64))) -> i64 (* 2 (mod (+ (vec-get-or v 0 0) (vec-get-or v 1 0)) 9)))",
      "(def f ((v (vec i64))) -> i64 (let ((m (mod (+ (vec-get-or v 0 0) (vec-get-or v 1 0)) 9))) (+ m m)))"
    ),
    cons(
      "(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 (+ x 1)) ((S1 q) (+ q 0)) ((S0) 0)))",
      "(def f ((x i64)) -> i64 (requires (< x 100)) (+ (+ x 1) 0))"
    ),
    cons(
      "(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G (+ x 1) 0)) 0))",
      "(def f ((x i64)) -> i64 (requires (< x 100)) (+ x 1))"
    )
  ];
  const rej = xanStEqvRejected(decls, bad, 0n);
  const gfail = xanStEqvFirstFail(decls, good);
  const nbad = xanProperListLen(bad);
  const dupSrcs = [
    "(def f ((s str)) -> i64 (case s (\"abc\" 1) ((\"\" \"abc\") 2) (else 3)))",
    "(def f ((x i64)) -> i64 (case x ((1 2) 7) ((3 2) 8) (else 0)))",
    "(def f ((x i64)) -> i64 (case x ((4 4) 7) (else 0)))",
    "(def f ((y sym)) -> i64 (case y (aa 1) (bb 2) (aa 3) (else 0)))",
    "(def f ((x i64)) -> i64 (if (> x 0) 1 (if (< x 1) 0 (case x ((1 2) 7) ((3 2) 8) (else 0)))))",
    "(def f ((s str)) -> i64 (ensures (or (= result 1) (= 0 (case s (\"k\" 1) ((\"k\") 2) (else 0))))) 1)"
  ];
  const dupR = xanStAllRejected(dupSrcs, 0n);
  const dupOk = head(xanVerifySource("(def f ((s str)) -> i64 (case s (\"abc\" 1) ((\"\" \"k\") 2) (nil 4) (else 3)))"));
  const ok = ((rej === nbad) ? ((gfail === null) ? (al_truthy(head(dupR)) ? dupOk : null) : null) : null);
  return xanStReport(
    "equiv-trap-model",
    ok,
    (al_truthy(ok) ? ("same runtime checks proved valid=" + al_str(xanProperListLen(good)) + "/" + al_str(xanProperListLen(good)) + " trap-asymmetric/fail-closed rejected=" + al_str(rej) + "/" + al_str(nbad) + " dup-case-keys rejected=" + al_str(tail(dupR)) + "/" + al_str(xanProperListLen(dupSrcs))) : ((!(gfail === null)) ? ("valid trap-equivalent pair failed: " + gfail) : ((!al_truthy(head(dupR))) ? tail(dupR) : ((!al_truthy(dupOk)) ? "a case with distinct keys was rejected" : ("a trap-asymmetric equivalence was accepted: rejected=" + al_str(rej) + "/" + al_str(nbad))))))
  );
}

/**
 * Test 20 (R17): contracts never run, so a guarded call inside a requires/ensures/decreases predicate on an unvalidated
 * value must not assume its guard. All four bad programs were accepted before, yet `g`/`k` return 0 at runtime despite
 * `(ensures (= result 1))` (live-verified, see tests/regress/sol3_r17_contract_guard_leak.aln); validated uses verify.
 */
/** @caps !io */
export function xanStContractGuards(): unknown {
  const kRec = ("(def id64 ((x i64)) -> i64 x) " + "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ");
  const bad = [
    (kRec + "(ensures (= (id64 (list-head-or xs 0)) (id64 (list-head-or xs 0)))) (if (= n 0) 0 (k xs (- n 1)))) " + "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) " + "(let ((d (k xs 0))) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0))))"),
    ("(def id64 ((x i64)) -> i64 x) " + "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (> (id64 (list-head-or xs 0)) 0))) " + "(decreases n) (ensures (= result 1)) " + "(if (= n 0) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0) (k xs (- n 1)))) " + "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) (if (> (+ (list-head-or xs 0) 0) 0) (k xs 0) 1))"),
    ("(def gethead ((xs (list i64))) -> i64 (list-head-or xs 0)) " + "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " + "(ensures (= (gethead xs) (gethead xs))) (if (= n 0) 0 (k xs (- n 1)))) " + "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) " + "(let ((d (k xs 0))) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0))))"),
    ("(def id64 ((x i64)) -> i64 x) " + "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (>= (+ (list-head-or xs 0) 0) 0))) " + "(decreases n (id64 (list-head-or xs 0))) (ensures (= result 1)) " + "(if (= n 0) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0) (k xs (- n 1))))")
  ];
  const good = [
    (kRec + "(ensures (= result (id64 n))) (if (= n 0) 0 (+ 1 (k xs (- n 1))))) " + "(def g ((xs (list i64)) (m i64)) -> i64 (requires (and (>= m 0) (<= m 1000))) (ensures (= result m)) (k xs m))"),
    ("(struct bx (a i64) (s str)) (def h ((p bx) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " + "(ensures (>= (bx-a p) (- result 1))) (if (= n 0) (bx-a p) (h p (- n 1)))) " + "(def f ((p bx)) -> i64 (+ (h p 0) 0))")
  ];
  const badR = xanStAllRejected(bad, 0n);
  const goodR = xanStAllRejectedNot(good, 0n);
  const ok = (al_truthy(head(badR)) ? head(goodR) : null);
  return xanStReport(
    "contract-guards-never-run",
    ok,
    (al_truthy(ok) ? ("guarded calls on unvalidated values in requires/ensures/decreases rejected=" + al_str(tail(badR)) + "/" + al_str(xanProperListLen(bad)) + ", validated uses verified=" + al_str(xanProperListLen(good)) + "/" + al_str(xanProperListLen(good))) : ((!al_truthy(head(badR))) ? tail(badR) : ("valid contract suite failed: " + al_str(tail(goodR)))))
  );
}

/**
 * Return nil when every (src . needle) case is rejected with an error mentioning needle, else the first case that
 * verified or failed for another reason (a fail-closed regression must fail for its intended reason).
 */
export function xanStRejectedWhy(cases: unknown): unknown {
  if ((cases === null)) {
    return null;
  } else {
    const r = xanVerifySource(head(head(cases)));
    if (al_truthy(head(r))) {
      return ("unexpectedly PASSED: " + head(head(cases)));
    } else if ((!(al_truthy(xanStrContainsP(al_str(tail(r)), tail(head(cases))))))) {
      return ("rejected for another reason (" + al_str(tail(r)) + "), expected '" + tail(head(cases)) + "': " + head(head(cases)));
    } else {
      return xanStRejectedWhy(tail(cases));
    }
  }
}

/**
 * Return nil when every (orig opt needle) --equiv-orig case over shared declarations is rejected with an error
 * mentioning needle, else the first pair that was accepted or rejected for another reason.
 */
export function xanStEqvRejectedWhy(decls: unknown, cases: unknown): unknown {
  if ((cases === null)) {
    return null;
  } else {
    const c = head(cases);
    const r = xanVerifyOptEquiv((decls + " " + nth(0n, c)), (decls + " " + nth(1n, c)));
    if (al_truthy(head(r))) {
      return ("trap-asymmetric pair unexpectedly ACCEPTED: " + nth(0n, c));
    } else if ((!(al_truthy(xanStrContainsP(al_str(tail(r)), nth(2n, c)))))) {
      return ("pair rejected for another reason (" + al_str(tail(r)) + "), expected '" + nth(2n, c) + "': " + nth(0n, c));
    } else {
      return xanStEqvRejectedWhy(decls, tail(cases));
    }
  }
}

/**
 * Test 21 (rev-1 R29): requires/ensures/decreases/law are never executed, so no runtime guard inside one may be assumed
 * and no trap event logged there may justify a body check. Every bad case verified OK before, yet at runtime returns 0
 * despite `(ensures (= result 1))` on a BigInt head, or has exactly one side trap on a forged input (live-verified at
 * -O1/-O2/GC64K/alien-eval, see tests/regress/sol4_r19_contract_mode.aln); each now fails closed for its intended reason.
 */
/** @caps !io */
export function xanStR29ContractMode(): unknown {
  const bigOk = "(if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0)";
  const id64 = "(def id64 ((x i64)) -> i64 x) ";
  const gethead = "(def gethead ((xs (list i64))) -> i64 (list-head-or xs 0)) ";
  const bx = "(struct bx (a i64) (s str)) ";
  const kHd = "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ";
  const gHd = ("(def g ((xs (list i64))) -> i64 (ensures (= result 1)) (let ((d (k xs 0))) " + bigOk + "))");
  const cg = "Contract calls ";
  const bad = [
    cons(
      (id64 + "(def g ((xs (list i64))) -> i64 (requires (= (id64 (list-head-or xs 0)) " + "(id64 (list-head-or xs 0)))) (ensures (= result 1)) " + bigOk + ")"),
      (cg + "id64")
    ),
    cons(
      (gethead + "(def g ((xs (list i64))) -> i64 (requires (= (gethead xs) (gethead xs))) " + "(ensures (= result 1)) " + bigOk + ")"),
      "requires int operands"
    ),
    cons(
      (gethead + "(def g ((xs (list i64))) -> i64 (requires (>= (gethead xs) 0)) (ensures (= result 1)) " + bigOk + ")"),
      "could not prove ensures in g"
    ),
    cons(
      (bx + kHd + "(ensures (= (bx-a (make-bx (list-head-or xs 0) \"s\")) (bx-a (make-bx (list-head-or xs 0) \"s\")))) " + "(if (= n 0) 0 (k xs (- n 1)))) " + gHd),
      (cg + "make-bx")
    ),
    cons(
      (bx + "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (>= (+ (list-head-or xs 0) 0) 0))) " + "(decreases n (bx-a (make-bx (list-head-or xs 0) \"s\"))) (ensures (= result 1)) " + "(if (= n 0) " + bigOk + " (k xs (- n 1))))"),
      (cg + "make-bx")
    ),
    cons(
      (bx + "(def k ((p bx) (xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " + "(ensures (= (bx-a (bx-with-a p (list-head-or xs 0))) (bx-a (bx-with-a p (list-head-or xs 0))))) " + "(if (= n 0) 0 (k p xs (- n 1)))) " + "(def g ((p bx) (xs (list i64))) -> i64 (ensures (= result 1)) (let ((d (k p xs 0))) " + bigOk + "))"),
      (cg + "bx-with-a")
    ),
    cons(
      (bx + "(def g ((xs (list i64))) -> i64 (requires (= (bx-a (make-bx (list-head-or xs 0) \"s\")) " + "(bx-a (make-bx (list-head-or xs 0) \"s\")))) (ensures (= result 1)) " + bigOk + ")"),
      (cg + "make-bx")
    ),
    cons(
      ("(data Sm (S0) (S1 (v i64))) (def g ((xs (list i64))) -> i64 " + "(requires (let ((w (S1 (list-head-or xs 0)))) (= 1 1))) (ensures (= result 1)) " + bigOk + ")"),
      (cg + "s1")
    ),
    cons(
      (bx + "(def g ((xs (list i64))) -> i64 (requires (let ((w (make-bx (list-head-or xs 0) \"s\"))) (= 1 1))) " + "(ensures (= result 1)) " + bigOk + ")"),
      (cg + "make-bx")
    ),
    cons(
      ("(def f ((v (vec i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " + "(ensures (= result (+ (vec-get-or v 0 0) 0))) (if (= n 0) (vec-get-or v 0 0) (f v (- n 1)))) " + "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) (= (f v 0) (+ (vec-get-or v 0 0) 0)))) " + "(decreases n) (ensures (= result 1)) " + "(if (= n 0) (if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0) (k v (- n 1)))) " + "(def g ((v (vec i64))) -> i64 (ensures (= result 1)) (k v 0))"),
      "could not prove ensures in k"
    )
  ];
  const good = [
    (id64 + "(def g ((x i64)) -> i64 (requires (> (id64 x) 0)) (ensures (> result 0)) x)"),
    (bx + "(def h ((p bx)) -> i64 (requires (> (bx-a p) 0)) (ensures (> result 0)) (bx-a p)) " + "(def m ((x i64)) -> i64 (requires (and (> x 0) (< x 100))) (ensures (= result (bx-a (make-bx x \"s\")))) x)"),
    ("(def s ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (decreases n) " + "(ensures (and (>= result 0) (<= result n))) (if (= n 0) 0 (+ 1 (s (- n 1))))) " + "(def u ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (ensures (and (= result (s n)) (>= result 0))) (s n))")
  ];
  const eqvDecls = "(struct bx (a i64) (s str))";
  const eqvBad = [
    [
      ("(def f ((v (vec i64))) -> i64 (requires (= (+ (vec-get-or v 0 0) 0) (+ (vec-get-or v 0 0) 0))) " + "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      "(def f ((v (vec i64))) -> i64 (requires (= (+ (vec-get-or v 0 0) 0) (+ (vec-get-or v 0 0) 0))) 1)",
      "runtime check (int)"
    ],
    [
      "(def f ((p bx)) -> i64 (requires (= (+ (bx-a p) 0) (+ (bx-a p) 0))) (let ((d (bx-a p))) 0))",
      "(def f ((p bx)) -> i64 (requires (= (+ (bx-a p) 0) (+ (bx-a p) 0))) 0)",
      "runtime check ((acc"
    ],
    [
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e x) e))))",
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 x))",
      "runtime check (int)"
    ],
    [
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 x))",
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e x) e))))",
      "runtime check (int)"
    ],
    [
      ("(def f ((v (vec i64))) -> (fn () (values i64 i64)) " + "(lambda () -> (values i64 i64) (let ((e (vec-get-or v 0 0))) (values (- (+ e 1) e) 0))))"),
      "(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values 1 0)))",
      "runtime check (int)"
    ]
  ];
  const eqvGood = [
    cons(
      "(def f ((v (vec i64))) -> i64 (requires (> (+ (vec-get-or v 0 0) 0) 0)) (mod (+ (vec-get-or v 0 0) 1) 10))",
      "(def f ((v (vec i64))) -> i64 (requires (> (+ (vec-get-or v 0 0) 0) 0)) (mod (+ 1 (vec-get-or v 0 0)) 10))"
    ),
    cons(
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (mod (+ (vec-get-or v 0 0) x) 100)))",
      "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (mod (+ x (vec-get-or v 0 0)) 100)))"
    ),
    cons(
      ("(def f ((v (vec i64))) -> (fn (i64) i64) (let ((e (vec-get-or v 0 0))) (let ((z (+ e 0))) " + "(lambda ((x i64)) -> i64 (mod (+ e x) 100)))))"),
      ("(def f ((v (vec i64))) -> (fn (i64) i64) (let ((e (vec-get-or v 0 0))) (let ((z (+ e 0))) " + "(lambda ((x i64)) -> i64 (mod (+ x z) 100)))))")
    ),
    cons(
      "(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) 0)))",
      "(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) (+ 0 0))))"
    )
  ];
  const bfail = xanStRejectedWhy(bad);
  const gr = xanStAllRejectedNot(good, 0n);
  const efail = xanStEqvRejectedWhy(eqvDecls, eqvBad);
  const egfail = xanStEqvFirstFail(eqvDecls, eqvGood);
  const ok = (
    (bfail === null)
      ? (al_truthy(head(gr)) ? (al_bool((efail === null)) && al_bool((egfail === null))) : null)
      : null
  );
  return xanStReport(
    "r29-contract-mode",
    ok,
    (al_truthy(ok) ? ("contract-mode leaks rejected=" + al_str(xanProperListLen(bad)) + "/" + al_str(xanProperListLen(bad)) + " requires/lambda trap asymmetries rejected=" + al_str(xanProperListLen(eqvBad)) + "/" + al_str(xanProperListLen(eqvBad)) + " valid contracts verified=" + al_str(xanProperListLen(good)) + "/" + al_str(xanProperListLen(good)) + " valid equivalences proved=" + al_str(xanProperListLen(eqvGood)) + "/" + al_str(xanProperListLen(eqvGood))) : ((!(bfail === null)) ? bfail : ((!al_truthy(head(gr))) ? ("valid contract suite failed: " + al_str(tail(gr))) : ((!(efail === null)) ? efail : ("valid equivalence failed: " + egfail)))))
  );
}

/**
 * MED-1 white-box check: a guarded lambda `(values ...)` slot holding an unvalidated non-int value is re-checked by the
 * slot's return guard, so normal mode logs that trap event (none for a validated slot), check mode demands it from the
 * log (failing closed on an empty one) and an unguarded `(values ...)` rejects the slot. Nil on success, else the failure.
 */
export function xanStValuesSlotEvents(): unknown {
  const a1 = xanStAllocFresh(xanStInit(), [sym("var"), "s", sym("str")]);
  const sid = head(a1);
  const a2 = xanStAllocFresh(tail(a1), [sym("var"), "w", sym("str")]);
  const wid = head(a2);
  const st = tail(a2);
  const uk = xanUtdKind(sym("str"));
  const rn = xanVcCheckValuesRetRanges(
    [sid, wid],
    [uk, sym("str")],
    [sym("str"), sym("str")],
    true,
    st,
    "slot test"
  );
  const evs = (al_truthy(head(rn)) ? xanStEvs(tail(rn)) : null);
  const rc = xanVcCheckValuesRetRanges(
    [sid],
    [uk],
    [sym("str")],
    true,
    xanStWithEvs(st, null, true),
    "slot test"
  );
  const ru = xanVcCheckValuesRetRanges([sid], [uk], [sym("str")], null, st, "slot test");
  if ((!al_truthy(head(rn)))) {
    return ("guarded (values str str) slot check failed: " + al_str(tail(rn)));
  } else if ((!((xanProperListLen(evs) === 1n) &&
    al_equal(al_at(head(evs), 0n), xanEvGuardKind(sym("str"))) &&
    al_equal(al_at(head(evs), 1n), [sid])))) {
    return ("expected exactly one (ret . \"str\") event on the unvalidated slot, got " + al_str(evs));
  } else if (al_truthy(head(rc))) {
    return "check mode accepted an unjustified guarded (values ...) str slot re-check";
  } else if ((!(al_truthy(xanStrContainsP(al_str(tail(rc)), "runtime check"))))) {
    return ("check mode rejected the slot for another reason: " + al_str(tail(rc)));
  } else if (al_truthy(head(ru))) {
    return "an unguarded (values ...) accepted an unvalidated slot";
  } else {
    return null;
  }
}

/**
 * Test 22 (rev-1 R32): four more contract-mode and trap-model gaps, each verified OK before although it is unsound or
 * unguarded at runtime (live-verified at -O1/-O2/GC64K/alien-eval, see tests/regress/sol1_r21_contract_equiv.aln). An
 * opaque multi-value call bound inside a requires leaked its slots' fix61 facts (CRIT-1); dropping a guarded read of a
 * generic struct's concrete field or a (? T)/tuple field left no trap event (CRIT-2); generic struct/ADT constructors
 * and updaters skipped the contract guard check on concrete fields (HIGH-1); a guarded lambda (values ...) slot's
 * non-int re-check logged no trap event (MED-1). Each now fails closed for its intended reason.
 */
/** @caps !io */
export function xanStR32ContractEquiv(): unknown {
  const bigOk = "(if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0)";
  const mvF = ("(def id64 ((x i64)) -> i64 x) " + "(def f ((v (vec i64)) (n i64)) -> (values i64 i64) (requires (>= n 0)) (decreases n) " + "(if (= n 0) (values (id64 (vec-get-or v 0 0)) 0) (f v (- n 1)))) " + "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) ");
  const kTl = (")) (decreases n) (ensures (= result 1)) (if (= n 0) " + bigOk + " (k v (- n 1))))");
  const kfail = "could not prove ensures in k";
  const gdecl = "(struct (G a) (v a) (n i64)) (struct (Gs a) (v a) (s str)) (data (D a) (C (x a) (n i64)) (E)) ";
  const cg = "Contract calls ";
  const bad = [
    cons((mvF + "(bind (a b) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))" + kTl), kfail),
    cons((mvF + "(bind (a b) (f v 0) (>= a (+ (vec-get-or v 0 0) 0)))" + kTl), kfail),
    cons((mvF + "(bind ((a i64) (b i64)) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))" + kTl), kfail),
    cons((mvF + "(mv-let (a b) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))" + kTl), kfail),
    cons(
      (gdecl + "(def r ((xs (list i64))) -> i64 (requires (let ((q (make-G 1 (list-head-or xs 0)))) (= 1 1))) 0)"),
      (cg + "make-g ")
    ),
    cons(
      (gdecl + "(def r ((xs (list i64)) (q (G i64))) -> i64 " + "(requires (let ((q2 (G-with-n q (list-head-or xs 0)))) (= 1 1))) 0)"),
      (cg + "g-with-n ")
    ),
    cons(
      (gdecl + "(def r ((xs (list i64))) -> i64 (requires (let ((d (C 1 (list-head-or xs 0)))) (= 1 1))) 0)"),
      (cg + "c ")
    ),
    cons(
      (gdecl + "(def r ((ss (list str))) -> i64 (requires (let ((q (make-Gs 1 (list-head-or ss \"\")))) (= 1 1))) 0)"),
      (cg + "make-gs ")
    ),
    cons(
      (gdecl + "(def r ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) " + "(ensures (let ((q (make-G 1 (list-head-or xs 0)))) (= 1 1))) (if (= n 0) 0 (r xs (- n 1))))"),
      (cg + "make-g ")
    )
  ];
  const good = [
    ("(def f ((v (vec i64)) (n i64)) -> (values i64 i64) (requires (>= n 0)) (decreases n) " + "(if (= n 0) (values 1 2) (f v (- n 1)))) " + "(def k ((v (vec i64)) (m i64)) -> i64 (requires (bind (a b) (f v 0) (= a m))) (ensures (= result m)) " + "(bind (a b) (f v 0) a))"),
    (gdecl + "(def r ((xs (list i64)) (m i64) (q (G i64))) -> i64 " + "(requires (let ((p (make-G (list-head-or xs 0) m)) (p2 (G-with-v q (list-head-or xs 0)))) (= 1 1))) 0)"),
    (gdecl + "(def r ((x i64) (q (G i64))) -> i64 (requires (and (> x 0) (< x 100) " + "(let ((p (make-G 1 x)) (p2 (G-with-n q x)) (d (C 2 x))) (= 1 1)))) (ensures (= result (+ x 0))) x)"),
    (gdecl + "(def r ((xs (list i64))) -> (G i64) (make-G 1 (list-head-or xs 0)))")
  ];
  const eqvDecls = ("(struct (G a) (v a) (n i64)) (struct (Gs a) (v a) (s str)) (struct (Gl a) (xs (list a))) " + "(struct mb (o (? i64)) (tp (tuple i64 i64))) (struct (Go a) (o (? a)) (b bool) (w any) (u a))");
  const acc = "runtime check ((acc";
  const eqvBad = [
    ["(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))", "(def f ((g (G i64))) -> i64 0)", acc],
    ["(def f ((g (Gs i64))) -> i64 (let ((d (Gs-s g))) 0))", "(def f ((g (Gs i64))) -> i64 0)", acc],
    ["(def f ((g (Gl i64))) -> i64 (let ((d (Gl-xs g))) 0))", "(def f ((g (Gl i64))) -> i64 0)", acc],
    ["(def f ((p mb)) -> i64 (let ((d (mb-o p))) 0))", "(def f ((p mb)) -> i64 0)", acc],
    ["(def f ((p mb)) -> i64 (let ((d (mb-tp p))) 0))", "(def f ((p mb)) -> i64 0)", acc],
    ["(def f ((g (G i64))) -> i64 0)", "(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))", acc],
    [
      "(def f ((g (G i64))) -> i64 (let ((d (G-v g))) 0))",
      "(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))",
      acc
    ]
  ];
  const eqvGood = [
    cons(
      "(def f ((g (Go i64))) -> i64 (let ((d (Go-o g)) (e (Go-b g)) (w (Go-w g)) (u (Go-u g))) 0))",
      "(def f ((g (Go i64))) -> i64 0)"
    ),
    cons(
      "(def f ((g (G i64))) -> i64 (let ((d (G-n g))) (if (> d 0) 1 0)))",
      "(def f ((g (G i64))) -> i64 (let ((e (G-n g))) (if (> e 0) 1 0)))"
    ),
    cons(
      "(def f ((x i64)) -> i64 (let ((g (make-G 1 x))) (G-n g)))",
      "(def f ((x i64)) -> i64 (G-n (make-G 1 x)))"
    ),
    cons(
      "(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G (+ x 1) 0)) 0))",
      "(def f ((x i64)) -> i64 (requires (< x 100)) (+ x 1))"
    ),
    cons(
      ("(def f ((ss (list str))) -> (fn () (values i64 str)) " + "(lambda () -> (values i64 str) (values 1 (list-head-or ss \"\"))))"),
      ("(def f ((ss (list str))) -> (fn () (values i64 str)) " + "(lambda () -> (values i64 str) (values (+ 0 1) (list-head-or ss \"\"))))")
    )
  ];
  const bfail = xanStRejectedWhy(bad);
  const gr = xanStAllRejectedNot(good, 0n);
  const efail = xanStEqvRejectedWhy(eqvDecls, eqvBad);
  const egfail = xanStEqvFirstFail(eqvDecls, eqvGood);
  const mfail = xanStValuesSlotEvents();
  const ok = (
    (bfail === null)
      ? (
        al_truthy(head(gr))
          ? (al_bool((efail === null)) && (al_bool((egfail === null)) && al_bool((mfail === null))))
          : null
      )
      : null
  );
  return xanStReport(
    "r32-contract-equiv",
    ok,
    (al_truthy(ok) ? ("contract-mode leaks rejected=" + al_str(xanProperListLen(bad)) + "/" + al_str(xanProperListLen(bad)) + " accessor trap asymmetries rejected=" + al_str(xanProperListLen(eqvBad)) + "/" + al_str(xanProperListLen(eqvBad)) + " values-slot guard events=ok valid contracts verified=" + al_str(xanProperListLen(good)) + "/" + al_str(xanProperListLen(good)) + " valid equivalences proved=" + al_str(xanProperListLen(eqvGood)) + "/" + al_str(xanProperListLen(eqvGood))) : ((!(bfail === null)) ? bfail : ((!al_truthy(head(gr))) ? ("valid contract suite failed: " + al_str(tail(gr))) : ((!(efail === null)) ? efail : ((!(egfail === null)) ? ("valid equivalence failed: " + egfail) : mfail)))))
  );
}

/**
 * HIGH-2 white-box check: an int-ok fact justifies exactly the read-backs of its constructor argument (the argument term
 * itself, an accessor applied directly to an smake of it, a derivation over such terms), never a term that a requires
 * equality made provably equal to the argument, nor an accessor on a receiver that is not an smake; and a check on such
 * a read-back, which can never trap, is not logged as a trap event. Nil on success, else the failure.
 */
export function xanStIntOkReadbacks(): unknown {
  const a1 = xanStAllocFresh(xanStInit(), [sym("var"), "x", sym("int")]);
  const xid = head(a1);
  const a2 = xanStAllocFresh(tail(a1), [sym("var"), "e", sym("int")]);
  const eid = head(a2);
  const a3 = xanStAllocFresh(tail(a2), [sym("var"), "p", [sym("struct"), sym("g"), sym("int")]]);
  const pid = head(a3);
  const st0 = xanStAddEvFact(xanStAddTeq(tail(a3), xid, eid), sym("int-ok"), [xid]);
  const cr = xanStIntConst(st0, 0n);
  const sm = xanStApp(
    tail(cr),
    "smake:g",
    cons(sym("smake"), sym("g")),
    [xid, head(cr)],
    [sym("struct"), sym("g"), sym("int")]
  );
  const gv = xanStApp(tail(sm), "sget:g:0", cons(sym("sget"), cons(sym("g"), 0n)), [head(sm)], sym("int"));
  const pv = xanStApp(tail(gv), "sget:g:0", cons(sym("sget"), cons(sym("g"), 0n)), [pid], sym("int"));
  const ur = xanStAllocCached(tail(pv), "utdarith:+:wb", [sym("var"), "__utd_arith", sym("int")]);
  const st = xanStAddEvFact(tail(ur), sym("deriv"), [head(ur), head(gv), xid]);
  const nv = xanStEvent(st, sym("int"), [head(gv)]);
  const ne = xanStEvent(st, sym("int"), [eid]);
  const n0 = xanProperListLen(xanStEvs(st));
  if ((!(al_truthy(xanEvIntKnownP(st, xid))))) {
    return "the validated constructor argument itself is not integer-known";
  } else if ((!(al_truthy(xanEvIntKnownP(st, head(gv)))))) {
    return "an accessor read-back of a fresh smake argument is not integer-known";
  } else if ((!(al_truthy(xanEvIntKnownP(st, head(ur)))))) {
    return "a derivation over read-backs is not integer-known";
  } else if (al_truthy(xanEvIntKnownP(st, eid))) {
    return "a term equal to the argument only through a requires equality is integer-known";
  } else if (al_truthy(xanEvIntKnownP(st, head(pv)))) {
    return "an accessor on a receiver that is not an smake is integer-known";
  } else if ((!(al_truthy(head(nv)) && (xanProperListLen(xanStEvs(tail(nv))) === n0)))) {
    return "a vacuous integer check on a read-back was logged as a trap event";
  } else if ((!(al_truthy(head(ne)) && (xanProperListLen(xanStEvs(tail(ne))) === al_wrap((n0 + 1n)))))) {
    return "a real integer check on an unvalidated term was not logged";
  } else {
    return null;
  }
}

/**
 * LOW-1 white-box check: a guarded lambda forwarding an opaque `(values str i64)` producer re-checks its slots like an
 * explicit `(values ...)` of them: normal mode logs exactly one (ret . "str") event, on the producer's (val-slot 0) term
 * (the term a bind of the producer binds), check mode demands it (failing closed on an empty log, passing on the bind
 * form's log), and an unguarded return rejects the unvalidated slot. Nil on success, else the failure.
 */
export function xanStValuesForwardEvents(): unknown {
  const a1 = xanStAllocFresh(xanStInit(), [sym("var"), "e", sym("str")]);
  const pr = xanStApp(
    tail(a1),
    "fn:mk",
    cons(sym("fn"), sym("mk")),
    [head(a1)],
    [sym("values"), sym("str"), sym("int")]
  );
  const rid = head(pr);
  const st = tail(pr);
  const rk = [sym("values"), xanUtdKind(sym("str")), sym("int")];
  const retK = [sym("values"), sym("str"), sym("int")];
  const bp = xanVcProjectValSlots(rid, tail(rk), 0n, st, null, null);
  const slot0 = head(al_at(bp, 0n));
  const rn = xanVcCheckRetValue(rid, rk, retK, true, st, "forward test");
  const evs = (al_truthy(head(rn)) ? xanStEvs(tail(rn)) : null);
  const rc = xanVcCheckRetValue(rid, rk, retK, true, xanStWithEvs(st, null, true), "forward test");
  const rb = xanVcCheckValuesRetRanges(
    al_at(bp, 0n),
    al_at(bp, 1n),
    tail(retK),
    true,
    al_at(bp, 2n),
    "bind test"
  );
  const rj = (
    al_truthy(head(rb))
      ? xanVcCheckRetValue(
        rid,
        rk,
        retK,
        true,
        xanStWithEvs(tail(rb), xanStEvs(tail(rb)), true),
        "forward test"
      )
      : rb
  );
  const ru = xanVcCheckRetValue(rid, rk, retK, null, st, "forward test");
  if ((!al_truthy(head(rn)))) {
    return ("guarded forwarding of (values str i64) failed: " + al_str(tail(rn)));
  } else if ((!((xanProperListLen(evs) === 1n) &&
    al_equal(al_at(head(evs), 0n), xanEvGuardKind(sym("str"))) &&
    al_equal(al_at(head(evs), 1n), [slot0])))) {
    return ("expected exactly one (ret . \"str\") event on the producer's slot-0 term, got " + al_str(evs));
  } else if (al_truthy(head(rc))) {
    return "check mode accepted an unjustified forwarded slot re-check";
  } else if ((!(al_truthy(xanStrContainsP(al_str(tail(rc)), "runtime check"))))) {
    return ("check mode rejected the forwarded slot for another reason: " + al_str(tail(rc)));
  } else if ((!al_truthy(head(rj)))) {
    return ("the bind form's slot event did not justify the forwarded re-check: " + al_str(tail(rj)));
  } else if (al_truthy(head(ru))) {
    return "an unguarded return accepted a forwarded unvalidated slot";
  } else {
    return null;
  }
}

/**
 * Test 23 (rev-1 R34): three more contract-mode and trap-model gaps, each verified OK before although it is unsound at
 * runtime (live-verified at -O1/-O2/GC64K/alien-eval/a64, see tests/regress/sol4_r22_*.aln). A self-recursive, 5-deep or
 * otherwise opaque call inside a contract kept a validated result kind, so a (? i64) narrowing assumed fix61, a tuple
 * vec-len assumed the length and a guarded callee skipped the contract guard check (CRIT-1); a polymorphic parameter with
 * a concrete outer type, guarded at runtime, skipped that check (HIGH-1); a constructor call on a validated x made every
 * term a requires equality equated with x "integer-known" in --equiv-orig, and a check that merely re-reads x out of such a
 * constructor (it can never trap) counted as a trap event that justified one on such a term (HIGH-2). A guarded lambda
 * forwarding an opaque (values ...) now logs its slot guards like an explicit (values ...) (LOW-1). Each fails closed for
 * its intended reason.
 */
/** @caps !io */
export function xanStR34ContractEquiv(): unknown {
  const bigOk = "(if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0)";
  const id64 = "(def id64 ((x i64)) -> i64 x) ";
  const frec = (id64 + "(def f ((v (vec i64)) (n i64)) -> (? i64) (requires (>= n 0)) (decreases n) " + "(if (= n 0) (id64 (vec-get-or v 0 0)) (f v (- n 1)))) ");
  const deep = (id64 + "(def d5 ((v (vec i64))) -> (? i64) (id64 (vec-get-or v 0 0))) " + "(def d4 ((v (vec i64))) -> (? i64) (d5 v)) (def d3 ((v (vec i64))) -> (? i64) (d4 v)) " + "(def d2 ((v (vec i64))) -> (? i64) (d3 v)) (def d1 ((v (vec i64))) -> (? i64) (d2 v)) ");
  const kHd = "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) ";
  const kTl = (")) (decreases n) (ensures (= result 1)) (if (= n 0) " + bigOk + " (k v (- n 1))))");
  const kfail = "could not prove ensures in k";
  const cg = "Contract calls ";
  const pdecl = ("(struct (G a) (v a) (n i64)) (def (h-list a) ((xs (list a))) -> i64 0) " + "(def (h-g a) ((g (G a))) -> i64 0) (def (h-vec a) ((v (vec a))) -> i64 0) " + "(def (h-map k v) ((m (map k v))) -> i64 0) (def (h-pair a b) ((p (pair a b))) -> i64 0) " + "(def (h-fn a b) ((f (fn (a) b))) -> i64 0) (def (h-any a) ((x a)) -> i64 0) ");
  const bad = [
    cons(
      (frec + kHd + "(let ((o (f v 0))) (and (not (null o)) (= o (+ (vec-get-or v 0 0) 0))))" + kTl),
      kfail
    ),
    cons(
      (deep + kHd + "(let ((o (d1 v))) (and (not (null o)) (= o (+ (vec-get-or v 0 0) 0))))" + kTl),
      kfail
    ),
    cons(
      (frec + "(def unwrap0 ((o (? i64))) -> i64 (if (null o) 0 o)) " + kHd + "(= (unwrap0 (f v 0)) (+ (vec-get-or v 0 0) 0))" + kTl),
      "Type mismatch in call to unwrap0"
    ),
    cons(
      (id64 + "(def f ((v (vec i64)) (n i64)) -> (tuple i64 i64) (requires (>= n 0)) (decreases n) " + "(if (= n 0) (vec (id64 (vec-get-or v 0 0)) 0) (f v (- n 1)))) " + "(def k ((v (vec i64)) (w (vec i64)) (n i64)) -> i64 " + "(requires (and (>= n 0) (= (vec-len (f v 0)) (vec-len w)))) (decreases n) (ensures (= result 1)) " + "(if (= n 0) (if (= (vec-len w) 2) 1 0) (k v w (- n 1))))"),
      "vec-len unsupported on type (utd"
    ),
    cons(
      ("(struct bx (a i64) (s str)) " + id64 + "(def f ((v (vec i64)) (n i64)) -> bx (requires (>= n 0)) (decreases n) " + "(if (= n 0) (make-bx (id64 (vec-get-or v 0 0)) \"s\") (f v (- n 1)))) " + "(def use-bx ((p bx)) -> i64 (bx-a p)) " + kHd + "(= (use-bx (f v 0)) (+ (vec-get-or v 0 0) 0))" + kTl),
      (cg + "use-bx ")
    ),
    cons(
      (pdecl + "(def r ((v (vec (list i64)))) -> i64 (requires (= (h-list (vec-get-or v 0 nil)) 0)) 0)"),
      (cg + "h-list ")
    ),
    cons(
      (pdecl + "(def r ((v (vec (G i64)))) -> i64 (requires (= (h-g (vec-get-or v 0 (make-G 1 2))) 0)) 0)"),
      (cg + "h-g ")
    ),
    cons(
      (pdecl + "(def r ((xs (list (vec i64))) (d (vec i64))) -> i64 (requires (= (h-vec (list-head-or xs d)) 0)) 0)"),
      (cg + "h-vec ")
    ),
    cons(
      (pdecl + "(def r ((xs (list (map i64 i64))) (d (map i64 i64))) -> i64 " + "(requires (= (h-map (list-head-or xs d)) 0)) 0)"),
      (cg + "h-map ")
    ),
    cons(
      (pdecl + "(def r ((xs (list (pair i64 i64))) (d (pair i64 i64))) -> i64 " + "(requires (= (h-pair (list-head-or xs d)) 0)) 0)"),
      (cg + "h-pair ")
    ),
    cons(
      (pdecl + "(def r ((xs (list (fn (i64) i64))) (d (fn (i64) i64))) -> i64 " + "(requires (= (h-fn (list-head-or xs d)) 0)) 0)"),
      (cg + "h-fn ")
    )
  ];
  const good = [
    ("(def s ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (decreases n) " + "(ensures (and (>= result 0) (<= result n))) (if (= n 0) 0 (+ 1 (s (- n 1))))) " + "(def u ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (ensures (and (= result (s n)) (>= result 0))) (s n))"),
    ("(def fo ((v (vec i64)) (n i64)) -> (? i64) (requires (>= n 0)) (decreases n) (if (= n 0) nil (fo v (- n 1)))) " + "(def w ((v (vec i64))) -> i64 (requires (null (fo v 0))) (ensures (= result 1)) 1) " + "(def even ((n i64)) -> bool (requires (>= n 0)) (decreases n) (if (= n 0) t (if (= n 1) nil (even (- n 2))))) " + "(def ev2 ((n i64)) -> i64 (requires (and (>= n 0) (even n))) (ensures (>= result 0)) n)"),
    (pdecl + "(def r ((xs (list i64)) (vs (list (vec i64))) (d (vec i64))) -> i64 " + "(requires (and (= (h-any (list-head-or xs 0)) 0) (= (h-list xs) 0) (= (h-vec d) 0))) 0)")
  ];
  const eqvDecls = "(data Sm (S0) (S1 (v i64))) (struct bx (a i64) (s str)) (struct (G a) (v a) (n i64))";
  const rq = "(requires (= x (+ (vec-get-or v 0 0) 0))) ";
  const rqLe = "(requires (and (<= x (+ (vec-get-or v 0 0) 0)) (<= (+ (vec-get-or v 0 0) 0) x))) ";
  const rqM = "(requires (match m ((S1 q) (= q x)) ((S0) nil))) ";
  const fxv = "(def f ((x i64) (v (vec i64))) -> i64 ";
  const rci = "runtime check (int)";
  const eqvBad = [
    [
      (fxv + rq + "(let ((w (S1 x)) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      (fxv + rq + "(let ((w (S1 x))) 1))"),
      rci
    ],
    [
      (fxv + rq + "(let ((w (make-G 1 x))) (vec-get-or v 0 0)))"),
      (fxv + rq + "(let ((w (make-G 1 x))) x))"),
      "runtime check (fix)"
    ],
    [
      (fxv + rqLe + "(let ((w (S1 x)) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      (fxv + rqLe + "(let ((w (S1 x))) 1))"),
      rci
    ],
    [
      (fxv + "(requires (= x (vec-get-or v 0 0))) (let ((w (make-bx x \"s\")) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      (fxv + "(requires (= x (vec-get-or v 0 0))) (let ((w (make-bx x \"s\"))) 1))"),
      rci
    ],
    [
      ("(def f ((x i64) (m Sm)) -> i64 " + rqM + "(let ((w (S1 x))) (match m ((S1 q) (- (+ q 1) q)) ((S0) 1))))"),
      ("(def f ((x i64) (m Sm)) -> i64 " + rqM + "(let ((w (S1 x))) (match m ((S1 q) 1) ((S0) 1))))"),
      rci
    ],
    [
      (fxv + rq + "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      (fxv + rq + "(- (+ (G-v (make-G x 0)) 1) x))"),
      rci
    ],
    [
      (fxv + rq + "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
      (fxv + rq + "(match (S1 x) ((S1 q) (- (+ q 1) x)) ((S0) 1)))"),
      rci
    ],
    [(fxv + rq + "(vec-get-or v 0 0))"), (fxv + rq + "(G-v (make-G x 0)))"), "runtime check (fix)"]
  ];
  const eqvGood = [
    cons((fxv + rq + "(match (S1 x) ((S1 q) (+ q 0)) ((S0) 0)))"), (fxv + rq + "x)")),
    cons(
      "(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G x 0)) 0))",
      "(def f ((x i64)) -> i64 (requires (< x 100)) x)"
    ),
    cons(
      "(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (G-with-v (make-G 0 0) x)) 0))",
      "(def f ((x i64)) -> i64 (requires (< x 100)) (let ((w (S1 x))) x))"
    ),
    cons(
      "(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 x) ((S1 q) (mod (+ q q) 9)) ((S0) 1)))",
      "(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 x) ((S1 r) (+ (mod (+ r r) 9) 0)) ((S0) 1)))"
    ),
    cons(
      "(def f ((x i64)) -> i64 (requires (< x 100)) (G-v (make-G x 0)))",
      "(def f ((x i64)) -> i64 (requires (< x 100)) x)"
    )
  ];
  const bfail = xanStRejectedWhy(bad);
  const gr = xanStAllRejectedNot(good, 0n);
  const efail = xanStEqvRejectedWhy(eqvDecls, eqvBad);
  const egfail = xanStEqvFirstFail(eqvDecls, eqvGood);
  const ifail = xanStIntOkReadbacks();
  const vfail = xanStValuesForwardEvents();
  const ok = (
    (bfail === null)
      ? (
        al_truthy(head(gr))
          ? (
            al_bool((efail === null)) &&
            (al_bool((egfail === null)) && (al_bool((ifail === null)) && al_bool((vfail === null))))
          )
          : null
      )
      : null
  );
  return xanStReport(
    "r34-contract-equiv",
    ok,
    (al_truthy(ok) ? ("contract call/param leaks rejected=" + al_str(xanProperListLen(bad)) + "/" + al_str(xanProperListLen(bad)) + " int-ok requires-equality justifications rejected=" + al_str(xanProperListLen(eqvBad)) + "/" + al_str(xanProperListLen(eqvBad)) + " int-ok read-backs=ok values-forward slot events=ok" + " valid contracts verified=" + al_str(xanProperListLen(good)) + "/" + al_str(xanProperListLen(good)) + " valid equivalences proved=" + al_str(xanProperListLen(eqvGood)) + "/" + al_str(xanProperListLen(eqvGood))) : ((!(bfail === null)) ? bfail : ((!al_truthy(head(gr))) ? ("valid contract suite failed: " + al_str(tail(gr))) : ((!(efail === null)) ? efail : ((!(egfail === null)) ? ("valid equivalence failed: " + egfail) : ((!(ifail === null)) ? ifail : vfail))))))
  );
}

/**
 * Test 26 (Wave-T11): the exact unbounded `int`, the numeric `num` union, module-scoped traits and impls,
 * and traits v2 (`:super` supertraits, default methods and parameterized impls monomorphized on demand).
 * Every positive carries real kernel certificates,
 * every negative fails closed for its own stated reason, and the equivalence checker still sees through the
 * lowered impls. The headline obligations are that `int` carries no fix61 range (so `fx` ops on one are
 * refused and a 2^62 literal is a fine `int` but never an `i64`), that nothing narrows back out of `int` or
 * `num` without a proof, and that a module's trait is private unless the module exports it.
 */
/** @caps (!io !try) */
export function xanStT11IntNumModtraitsV2(): unknown {
  const eqtr = ("(trait (Eqv a) (eqp ((x a) (y a)) -> bool))" + " (impl (Eqv i64) (def eqp ((x i64) (y i64)) -> bool (= x y)))");
  const ordtr = ("(trait (Ordr a) :super (Eqv a)" + " (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))" + " (def le ((x a) (y a)) -> bool (<= (cmp x y) 0)))");
  const ordim = ("(impl (Ordr i64)" + " (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))");
  const modtr = ("(module m (export f)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (def f ((x i64)) -> i64 (cmp x x)))");
  const ptr = ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))");
  const pim = (" (impl ((a Ordr)) (Ordr (list a))" + "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))");
  const deepty = "(list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list i64))))))))))))))))))";
  const good = append(
    xanStT11GoodCore(eqtr, ordtr, ordim, modtr, ptr, pim),
    xanStT11GoodContainers(eqtr, ptr, pim)
  );
  const bad = append(xanStT11BadCore(eqtr, ordtr, modtr, ptr, pim, deepty), xanStT11BadRedteam(ptr, pim));
  const gr = xanStAllRejectedNot(good, 0n);
  const br = xanStAllRejected(bad, 0n);
  const cnt = xanVerifySource((eqtr + ordtr + ordim + " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))" + " (def usesame ((p i64)) -> bool (same p p))" + " (def usele ((p i64) (q i64)) -> bool (le p q))"));
  const eq1 = xanVerifyOptEquiv("(def f ((x int)) -> int (+ x 0))", "(def f ((x int)) -> int x)");
  const eq2 = xanVerifyOptEquiv(
    (modtr + " (import m) (def h ((p i64)) -> i64 (+ (m/f p) 0))"),
    (modtr + " (import m) (def h ((p i64)) -> i64 (m/f p))")
  );
  const eq3 = xanVerifyOptEquiv(
    (eqtr + ordtr + ordim + " (def h ((p i64) (q i64)) -> bool (le p q))"),
    (eqtr + ordtr + ordim + " (def h ((p i64) (q i64)) -> bool (le p q))")
  );
  const eqb1 = xanVerifyOptEquiv("(def f ((x int)) -> int (+ x 0))", "(def f ((x int)) -> int (+ x 1))");
  const eqb2 = xanVerifyOptEquiv(
    (eqtr + ordtr + ordim + " (def h ((p i64) (q i64)) -> bool (le p q))"),
    (eqtr + "(trait (Ordr a) :super (Eqv a)" + " (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))" + " (def le ((x a) (y a)) -> bool (< (cmp x y) 0)))" + ordim + " (def h ((p i64) (q i64)) -> bool (le p q))")
  );
  const eqb3 = xanVerifyOptEquiv(
    (modtr + " (import m) (def h ((p i64)) -> i64 (m/f p))"),
    ("(module m (export f)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 1))" + " (def f ((x i64)) -> i64 (cmp x x)))" + " (import m) (def h ((p i64)) -> i64 (m/f p))")
  );
  const ok = (
    al_truthy(head(gr))
      ? (
        al_truthy(head(br))
          ? (
            al_truthy(head(cnt))
              ? (
                al_truthy(head(eq1))
                  ? (
                    al_truthy(head(eq2))
                      ? (
                        al_truthy(head(eq3))
                          ? (
                            al_bool((head(eqb1) === null)) &&
                            (al_bool((head(eqb2) === null)) && al_bool((head(eqb3) === null)))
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
  return xanStReport(
    "t11-int-num-modtraits-v2",
    ok,
    ((!al_truthy(head(gr))) ? ("positive suite failed: " + al_str(tail(gr))) : ((!al_truthy(head(br))) ? ("negative suite failed: " + al_str(tail(br))) : ((!al_truthy(head(cnt))) ? ("counted positive failed: " + al_str(tail(cnt))) : ((!al_truthy(head(eq1))) ? ("int equivalence failed: " + al_str(tail(eq1))) : ((!al_truthy(head(eq2))) ? ("module-trait equivalence failed: " + al_str(tail(eq2))) : ((!al_truthy(head(eq3))) ? ("default-method equivalence failed: " + al_str(tail(eq3))) : (al_truthy(head(eqb1)) ? "a drifted exact-int body was accepted as equivalent" : (al_truthy(head(eqb2)) ? "a drifted default-method body was accepted as equivalent" : (al_truthy(head(eqb3)) ? "a drifted module impl was accepted as equivalent" : ("positive=" + al_str(tail(gr)) + " rejected=" + al_str(tail(br)) + "/" + al_str(tail(br)) + " defuns=" + al_str(al_at(tail(cnt), 0n)) + " vcs=" + al_str(al_at(tail(cnt), 3n)) + " kernel_certs=" + al_str(al_at(tail(cnt), 4n)) + " equiv_valid=3/3 equiv_bad_rejected=3/3"))))))))))
  );
}

/**
 * Wave-T11 positives, part 1: exact `int` arithmetic and widening, traits at `int`, module-scoped traits and
 * impls, `:super` bounds, default methods, and the first parameterized-impl monomorphizations.
 */
// local
function xanStT11GoodCore(eqtr: unknown, ordtr: unknown, ordim: unknown, modtr: unknown, ptr: unknown, pim: unknown): unknown {
  return [
    "(def sq ((x int)) -> int (ensures (= result (* x x))) (* x x))",
    "(def addx ((x int) (y int)) -> int (+ x y))",
    "(def big () -> int 4611686018427387904)",
    "(def pos ((x int)) -> bool (> x 0))",
    "(def m0 ((x int)) -> int (match x (0 1) (_ (* x 2))))",
    "(def wid ((x i64)) -> int x)",
    "(def widn ((x i64)) -> num x)",
    "(def widi ((x int)) -> num x)",
    "(def keeps ((x i64)) -> int (requires (and (>= x 0) (<= x 10))) (fx+ x 1))",
    "(def passn ((x num)) -> num x)",
    "(def opti ((x (? int))) -> int (if (null x) 0 x))",
    "(struct Rec (v int) (n i64)) (def getv ((r Rec)) -> int (Rec-v r))",
    ("(trait (Tg c) (tg ((x c)) -> i64))" + " (impl (Tg int) (def tg ((x int)) -> i64 (cond ((< x 0) -1) (t 1))))" + " (def useit ((p int)) -> i64 (tg p))"),
    modtr,
    ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (module m (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
    ("(module m (export f)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (def- (mx (a Ordr)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))" + " (def f ((x i64)) -> i64 (mx x x)))"),
    ("(module m (export Ordr cmp)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))" + " (module n (import m) (export h) (def h ((x i64)) -> i64 (cmp x x)))"),
    (eqtr + ordtr + ordim + " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))" + " (def usesame ((p i64)) -> bool (same p p))"),
    (eqtr + ordtr + ordim + " (def usele ((p i64) (q i64)) -> bool (le p q))"),
    (eqtr + ordtr + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0) (def le ((x i64) (y i64)) -> bool t))" + " (def usele ((p i64) (q i64)) -> bool (le p q))"),
    ("(module m (export f)" + " (trait (Eqv a) (eqp ((x a) (y a)) -> bool))" + " (trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64)" + "   (def ne ((x a) (y a)) -> bool (not (eqp x y))))" + " (impl (Eqv i64) (def eqp ((x i64) (y i64)) -> bool (= x y)))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (def f ((p i64) (q i64)) -> bool (ne p q)))"),
    (eqtr + "(trait (Ordr a) :super ((Eqv a)) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))" + " (def usesame ((p i64)) -> bool (same p p))"),
    (ptr + " (impl (Ordr (list i64)) (def cmp ((x (list i64)) (y (list i64))) -> i64 0))" + " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    (ptr + pim + " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    (ptr + pim + " (def h ((xs (list (list i64)))) -> i64 (cmp xs xs))"),
    (ptr + pim + " (def h ((xs (list i64)) (n i64)) -> i64 (+ (cmp xs xs) (cmp n n)))"),
    (ptr + " (impl (Ordr str) (def cmp ((x str) (y str)) -> i64 0))" + " (impl ((a Ordr) (b Ordr)) (Ordr (pair a b))" + "  (def cmp ((x (pair a b)) (y (pair a b))) -> i64 7))" + " (def h ((p (pair i64 str))) -> i64 (cmp p p))"),
    ("(struct Score (tag str) (pts i64))" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64" + "   (ensures (and (>= result -1) (<= result 1)))))" + " (impl (Ordr Score) (def cmp ((x Score) (y Score)) -> i64 0))" + " (impl ((a Ordr)) (Ordr (list a))" + "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))" + " (def h ((xs (list Score))) -> i64 (cmp xs xs))"),
    ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr int)" + "  (def cmp ((x int) (y int)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))" + pim + " (def h ((xs (list int))) -> i64 (cmp xs xs))")
  ];
}

/**
 * Wave-T11 positives, part 2: constrained generics at container instances, supertrait chains over parameterized
 * impls, and the red-team and review-finding programs that must still verify.
 */
// local
function xanStT11GoodContainers(eqtr: unknown, ptr: unknown, pim: unknown): unknown {
  return [
    (ptr + pim + " (def (mx (c Ordr)) ((x c) (y c)) -> i64 (cmp x y))" + " (def h ((xs (list i64))) -> i64 (mx xs xs))"),
    ("(module m (export f)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl ((a Ordr)) (Ordr (list a))" + "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))" + " (def f ((xs (list i64))) -> i64 (cmp xs xs)))"),
    (eqtr + "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (impl ((a Eqv)) (Eqv (list a))" + "  (def eqp ((x (list a)) (y (list a))) -> bool (null x)))" + pim + " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    "(def f ((x int)) -> int (+ x x)) (def g ((x i64) (y int)) -> int (+ x y))",
    ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64)" + "  (def le ((x a) (y a)) -> bool (<= (cmp x y) 0)))" + " (impl (Ordr (list i64))" + "  (def cmp ((x (list i64)) (y (list i64))) -> i64 0))" + " (def h ((xs (list i64))) -> bool (le xs xs))"),
    (ptr + " (module m (export f)" + "  (def (f (a Ordr)) ((x a) (y a)) -> i64 (cmp x y)))"),
    ("(module m (export Ordr cmp)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))" + " (import m) (struct Bx (w i64))" + " (impl (m/Ordr Bx) (def cmp ((x Bx) (y Bx)) -> i64 0))" + " (def h ((b Bx)) -> i64 (cmp b b))"),
    ("(module m (export Ordr)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64)" + "  (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0)))))" + " (import m) (def h ((p i64)) -> i64 (cmp p p))"),
    ("(trait (Dbl a) (sq ((x a)) -> a))" + " (impl (Dbl int) (def sq ((x int)) -> int (* x x)))" + " (def main () -> int (sq 1000000000000000000000000))"),
    "(def f ((x int)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
    "(def f ((x num)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
    "(def f ((x int)) -> bool (fixnump x))",
    "(def f ((x int)) -> i64 (if (and (fixnump x) (fx> x 0)) (fx- x 1) 0))",
    "(def f ((x int)) -> (i64 (>= result 0)) (if (fixnump x) (if (fx>= x 0) x 0) 0))",
    ("(trait (Ab a) (v ((x a)) -> i64)" + " (def absv ((x a)) -> (i64 (>= result 0))" + "  (let ((n (v x))) (if (fx>= n 0) n 0))))" + " (impl (Ab i64) (def v ((x i64)) -> i64 x))" + " (def g ((p i64)) -> i64 (absv p))"),
    ("(trait (Sc a) (sc ((x a)) -> (i64 (>= result 0))))" + " (impl (Sc i64) (def sc ((x i64)) -> (i64 (>= result 0)) 1))" + " (def g ((p i64)) -> i64 (sc p))"),
    ("(trait (Sc a) (sc ((x a) (y i64)) -> i64))" + " (impl (Sc i64)" + "  (def sc ((x i64 (and (>= x 0) (<= x 10))) (y i64 (and (> y 0) (< y 10)))) -> i64 (fx+ x y)))" + " (def g ((p i64)) -> i64 (requires (and (>= p 0) (<= p 10))) (sc p 1))"),
    "(struct Num (v int)) (def f ((n Num)) -> int (Num-v n))",
    "(type Num i64) (def f ((n Num)) -> i64 n)",
    "(data Num (Small (v i64)) (Big (v int))) (def f ((n Num)) -> i64 (match n ((Small v) 0) ((Big v) 1)))",
    ("(trait (Num a) (nv ((x a)) -> i64))" + " (impl (Num i64) (def nv ((x i64)) -> i64 x))" + " (def g ((p i64)) -> i64 (nv p))"),
    "(def f ((x num)) -> num x)"
  ];
}

/**
 * Wave-T11 negatives, part 1: fixnum-only operators and narrowing out of `int`/`num`, unmodelled `num` and `f64`
 * impl types, module trait privacy, supertrait and default-method obligations, and parameterized-impl errors.
 */
// local
function xanStT11BadCore(eqtr: unknown, ordtr: unknown, modtr: unknown, ptr: unknown, pim: unknown, deepty: unknown): unknown {
  return [
    "(def f ((x int)) -> int (fx+ x 1))",
    "(def f ((x int) (y int)) -> int (fx* x y))",
    "(def f ((x int) (y int)) -> bool (fx< x y))",
    "(def f ((x int)) -> int (fxshl x 2))",
    "(def f ((x int)) -> i64 x)",
    "(def f ((x num)) -> i64 x)",
    "(def f ((x num)) -> int x)",
    "(def f ((x int)) -> i64 (requires (and (>= x 0) (<= x 10))) x)",
    "(def big () -> i64 4611686018427387904)",
    "(def f ((v (vec i64)) (i int)) -> i64 (requires (and (>= i 0) (< i (len v)))) (vec-ref v i))",
    "(def f ((x num) (y num)) -> num (+ x y))",
    "(def f ((x num) (y num)) -> bool (< x y))",
    "(def f ((x num) (y num)) -> bool (= x y))",
    "(def f ((x (or i64 int))) -> int (+ x 0))",
    "(trait (Tg c) (tg ((x c)) -> i64)) (impl (Tg num) (def tg ((x num)) -> i64 0))",
    "(trait (Tg c) (tg ((x c)) -> i64)) (impl (Tg f64) (def tg ((x f64)) -> i64 0))",
    (modtr + " (module n (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
    ("(module m (export f) (trait (Int a) (cm ((x a)) -> i64))" + " (impl (Int i64) (def cm ((x i64)) -> i64 0)) (def f ((x i64)) -> i64 (cm x)))"),
    ("(module m (export f)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64) (eqp ((x a) (y a)) -> bool))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (def f ((x i64)) -> i64 (cmp x x)))"),
    "(trait (Ordr a) :super (Nope a) (cmp ((x a) (y a)) -> i64))",
    "(trait (Ordr a) :super (Ordr a) (cmp ((x a) (y a)) -> i64))",
    (eqtr + "(trait (Ordr a) :super (Eqv b) (cmp ((x a) (y a)) -> i64))"),
    (eqtr + "(trait (Ordr a) :super ((Eqv a) (Eqv a)) (cmp ((x a) (y a)) -> i64))"),
    ("(trait (Eqv a) (eqp ((x a) (y a)) -> bool))" + " (trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + " (def u ((p i64)) -> i64 (cmp p p))"),
    ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64" + "   (ensures (and (>= result -1) (<= result 1))))" + "  (def dbl ((x a) (y a)) -> i64 (ensures (>= result 0)) (cmp x y)))" + " (impl (Ordr i64)" + "  (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))"),
    (eqtr + "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64)" + "  (shw ((x a)) -> str))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
    (eqtr + ordtr + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)" + "  (def zz ((x i64) (y i64)) -> bool t))"),
    ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + pim + " (def h ((xs (list str))) -> i64 (cmp xs xs))"),
    (ptr + pim + " (impl ((b Ordr)) (Ordr (list b)) (def cmp ((x (list b)) (y (list b))) -> i64 1))"),
    (ptr + pim + " (def h ((xs " + deepty + ")) -> i64 (cmp xs xs))"),
    (eqtr + "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))" + pim + " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    (ptr + " (impl ((a Ordr)) (Ordr (list a))" + "  (def cmp ((x (list a)) (y (list a))) -> i64 (ensures (>= result 1)) 0))" + " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    (ptr + " (impl ((a Ordr)) (Ordr a) (def cmp ((x a) (y a)) -> i64 0))"),
    (ptr + " (impl ((a Ordr) (b Ordr)) (Ordr (list a))" + "  (def cmp ((x (list a)) (y (list a))) -> i64 0))"),
    (ptr + " (impl ((a Ordr)) (Ordr (list a))" + "  (def cmp ((x (list a)) (y (list a))) -> str !io 0))" + " (def h ((n i64)) -> i64 n)"),
    (ptr + " (impl ((a Ordr)) (Ordr (list a))" + "  (def zzz ((x (list a)) (y (list a))) -> i64 0))" + " (def h ((n i64)) -> i64 n)"),
    ("(trait (Ordr a) (cmp ((x a) (y a)) -> i64) (shw ((x a)) -> str))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)" + "  (def shw ((x i64)) -> str \"i\"))" + " (impl ((a Ordr)) (Ordr (list a))" + "  (def cmp ((x (list a)) (y (list a))) -> i64 0))" + " (def h ((n i64)) -> i64 n)")
  ];
}

/**
 * Wave-T11 negatives, part 2: the red-team regressions and adversarial-review findings, each a verified-OK false
 * pass before this wave, which must now fail closed.
 */
// local
function xanStT11BadRedteam(ptr: unknown, pim: unknown): unknown {
  return [
    "(data Bxx (Mkx (v int))) (def f ((b Bxx)) -> i64 (match b ((Mkx v) (+ v v))))",
    "(def f ((x int)) -> i64 (let (((y i64) (+ x 0))) y))",
    "(struct ISx (n i64) (s str)) (def f ((x int)) -> ISx (make-ISx (+ x x) \"a\"))",
    ("(def (id-rec a) ((n i64) (x a)) -> a (requires (>= n 0)) (decreases n)" + "  (if (= n 0) x (id-rec (- n 1) x)))" + " (def f ((x int)) -> i64 (ensures (<= result 1152921504606846975))" + "  (+ (id-rec 0 x) (id-rec 0 x)))"),
    ("(trait (Tgx a) (tgx ((x a)) -> i64))" + " (impl (Tgx int) (def tgx ((x int)) -> i64 1))" + " (impl (Tgx integer) (def tgx ((x integer)) -> i64 2))" + " (def f ((x int)) -> i64 (ensures (= result 3)) (+ (tgx x) (tgx x)))"),
    "(def f ((x i64)) -> i64 (let (((y num) x)) (fx+ y 0)))",
    "(def f ((x i64)) -> i64 (bind ((y num)) (values x) (fx+ y 0)))",
    "(def f ((x i64)) -> i64 (let (((y int) x)) (fx+ y 0)))",
    ("(module m (export f)" + " (trait (Sec a) (sec ((x a)) -> i64))" + " (impl (Sec i64) (def sec ((x i64)) -> i64 42))" + " (def f ((x i64)) -> i64 (sec x)))" + " (def g ((s i64)) -> i64 (m__sec s))"),
    (ptr + " (impl (Ordr (list i64))" + "  (def cmp ((x (list i64)) (y (list i64))) -> i64 1))" + pim + " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
    ("(module m (export Ordr cmp)" + " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))" + " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))" + " (import m) (struct Bx (w i64))" + " (impl (m/Ordr Bx) (def m/cmp ((x Bx) (y Bx)) -> i64 0))" + " (def h ((b Bx)) -> i64 (cmp b b))"),
    "(def f ((x int)) -> i64 (if (fixnump x) 0 (fx+ x 0)))",
    "(def f ((x int)) -> i64 (if (not (fixnump x)) (fx+ x 0) 0))",
    "(def f ((x int) (b bool)) -> i64 (if b (fx+ x 0) 0))",
    "(def fixnump ((y int)) -> bool t) (def f ((x int)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
    "(def f ((x num)) -> i64 (if (fixnump x) 0 (fx+ x 0)))",
    ("(trait (Dbl a) (sq ((x a)) -> a))" + " (impl (Dbl i64) (def sq ((x i64)) -> i64 (fx* x x)))" + " (def main () -> i64 (sq 1000000000000000000000000))"),
    ("(trait (Ab a) (v ((x a)) -> i64) (def absv ((x a)) -> (i64 (>= result 0)) (fx- 0 1)))" + " (impl (Ab i64) (def v ((x i64)) -> i64 x))" + " (def g ((p i64)) -> i64 (absv p))"),
    ("(trait (Sc a) (sc ((x a) (y i64)) -> i64))" + " (impl (Sc i64)" + "  (def sc ((x i64 (and (>= x 0) (<= x 10))) (y i64 (and (> y 0) (< y 10)))) -> i64 (fx+ x y)))" + " (def g ((p i64)) -> i64 (sc p 1))"),
    "(trait (Ord num) (cmp ((x num)) -> i64)) (def f ((p i64)) -> i64 1)",
    "(trait (Ord number) (cmp ((x number)) -> i64)) (def f ((p i64)) -> i64 1)",
    ("(trait (Shw a) (shw ((x a)) -> i64)) (impl (Shw i64) (def shw ((x i64)) -> i64 0))" + " (def (pick (num Shw)) ((x num)) -> i64 (shw x)) (def g ((p i64)) -> i64 (pick p))"),
    ("(trait (Shw a) (shw ((x a)) -> i64)) (impl (Shw i64) (def shw ((x i64)) -> i64 0))" + " (impl ((num Shw)) (Shw (list num)) (def shw ((x (list num))) -> i64 1))" + " (def g ((p (list i64))) -> i64 (shw p))")
  ];
}

/** Build a nested Alien source fragment `pre` repeated `n` times around `core` with `suf` repeated `n` times. */
// local
function xanStNestSrc(pre: string, n: bigint, core: string, suf: string, ps: readonly string[], ss: readonly string[]): string {
  if ((n <= 0n)) {
    return bytesConcat(xanAppendFast(ps, cons(core, ss)));
  } else {
    return xanStNestSrc(pre, al_wrap((n - 1n)), core, suf, cons(pre, ps), cons(suf, ss));
  }
}

/** Verify deep `(cons 1 ...)`, `(and ...)`, and `(if ...)` chains discharge kernel-certified VCs without O(N^3) blowup. */
/** @caps !io */
export function xanStDeepVcScaling(): boolean {
  const sCons = ("(def f () -> (list i64) " + xanStNestSrc("(cons 1 ", 300n, "nil", ")", null, null) + ")");
  const sAnd = ("(def f ((x i64)) -> bool (requires (fx> x 0)) " + xanStNestSrc("(and (fx> x 0) ", 600n, "t", ")", null, null) + ")");
  const sIf = ("(def f ((x i64)) -> i64 (requires (fx>= x 0)) " + xanStNestSrc("(if (fx> x 0) 1 ", 600n, "0", ")", null, null) + ")");
  const rCons = xanVerifySource(sCons);
  const rAnd = xanVerifySource(sAnd);
  const rIf = xanVerifySource(sIf);
  const ok = (al_truthy(head(rCons)) ? (al_truthy(head(rAnd)) ? head(rIf) : null) : null);
  print(((al_truthy(ok) ? "[PASS] " : "[FAIL] ") + "deep-vc-scaling -- cons=300 and=600 if=600 kernel-certified ok"));
  return ok;
}

