// [Alien pure view (ts) | 179 fns, 0 structs | 25 effectful]
// effects: sys-exec=3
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Verify Phase 0 auditor handles Wave T7 forms (typed lambda/bind, effect-poly def, ?/tuple/future/values) while catching bugs and non-tail recursion. */
export function xatPhase0T7Selfcheck(): unknown {
  const okSrc = ("(type xa-OptInt (? i64))\n" + "(type xa-PairIS (tuple i64 str))\n" + "(type xa-FutInt (future i64))\n" + "(type xa-MvIS (values i64 str))\n" + "(struct xa-s-opt (v ?))\n" + "(struct xa-s-tup (v tuple))\n" + "(struct xa-s-fut (v future))\n" + "(struct xa-s-val (v values))\n" + "(def (xa-t7-poly a !e) ((x a) (f (fn (a) a !e))) -> a !e (funcall f x))\n" + "(def (xa-t7-poly2 a !e) ((x a) (f (fn (a) a !e))) -> a (!io !e) (funcall f x))\n" + "(def xa-t7-tail-bind ((x i64)) -> i64\n" + "  (if (fx<= x 0) 0 (bind ((a i64)) (values (fx- x 1)) (xa-t7-tail-bind a))))\n" + "(def xa-t7-use ((o (? i64)) (p (tuple i64 str)) (fut (future i64))) -> (values i64 str)\n" + "  (let ((inc (lambda ((n i64) d) -> i64 (+ n d)))\n" + "        (so (make-xa-s-opt o))\n" + "        (st (make-xa-s-tup p))\n" + "        (sf (make-xa-s-fut fut))\n" + "        (sv (make-xa-s-val (values 1 2))))\n" + "    (bind ((a i64) (b str)) (values (funcall inc (if (null o) 0 o) (at p 0)) (at p 1))\n" + "      (mv-let ((k i64) s) (values (+ a (force fut)) b)\n" + "        (let ((_keep (list so st sf sv)))\n" + "          (values (xa-t7-poly k inc) s))))))\n");
  const btr = xatAuditTailRec(xaStdParseLisp(("(def xa-t7-nt-lam ((x i64)) -> i64 (let ((f (lambda ((y i64)) -> i64 (xa-t7-nt-lam y)))) (funcall f x)))\n" + "(def xa-t7-nt-bind1 ((x i64)) -> i64 (bind ((a i64)) (values (xa-t7-nt-bind1 x)) a))\n" + "(def xa-t7-nt-bind2 ((x i64)) -> i64 (bind ((a i64)) (values x) (+ 1 (xa-t7-nt-bind2 a))))\n")));
  const bst = xatScAudit(xaStdParseLisp(("(def xa-t7-ub-lam ((x i64)) -> i64 (funcall (lambda ((y i64)) -> i64 (+ y z)) x))\n" + "(def xa-t7-ub-bind ((x i64)) -> i64 (bind ((a i64)) (values x) (+ a w)))\n" + "(def xa-t7-bad-lu () (lambda ((v !vec)) (at v 0)))\n" + "(def xa-t7-bad-lup () (lambda ((v (!vec i64))) (at v 0)))\n" + "(def xa-t7-bad-lus () (lambda ((v \"!vec\")) (at v 0)))\n" + "(def xa-t7-bad-lret () (lambda ((x i64)) -> !vec x))\n" + "(def xa-t7-bad-ldup () (lambda ((x i64) x) x))\n" + "(def xa-t7-bad-lnb () (lambda ((x i64)) -> i64))\n" + "(def xa-t7-bad-bu () (bind ((v !vec)) (values (vec 1)) v))\n" + "(def xa-t7-bad-bus () (bind ((v \"!vec\")) (values (vec 1)) v))\n" + "(def xa-t7-bad-bd () (bind ((a i64) (a str)) (values 1 \"x\") a))\n" + "(def (xa-t7-bad-cl a !e) ((x a)) -> a (!io missing-v) x)\n" + "(type (xa-t7-bad-te !io) i64)\n" + "(struct (xa-t7-bad-se !vec) (x i64))\n" + "(data (xa-t7-bad-de !dyn) (xa-c i64))\n")));
  const bcap = xatStaticAudit(xaStdParseLisp("(def (xa-t7-bad-cap !io) ((x i64)) x)\n"), new Map());
  const buniq = xatStaticAudit(xaStdParseLisp("(def (xa-t7-bad-uniq !vec) ((x i64)) x)\n"), new Map());
  const bemp = xatStaticAudit(xaStdParseLisp("(def (xa-t7-bad-empty !) ((x i64)) x)\n"), new Map());
  const [okErr, _ar, _names, _tnames] = xatScPositive("t7 positive", okSrc);
  if (al_truthy(okErr)) {
    return okErr;
  } else if (al_truthy(xatMissingAny(btr, ["xa-t7-nt-lam", "xa-t7-nt-bind1", "xa-t7-nt-bind2"]))) {
    return "t7 missed non-tail self-rec in typed lambda or bind";
  } else if (al_truthy(xatMissingAny(
    bst,
    ["xa-t7-ub-lam:unbound:z", "xa-t7-ub-bind:unbound:w", "xa-t7-bad-cl:unbound:missing-v"]
  ))) {
    return "t7 missed unbound var in typed lambda, bind, or malformed cap list";
  } else if (al_truthy(xatMissingAny(
    bst,
    [
      "xa-t7-bad-lu:bad_lambda",
      "xa-t7-bad-lup:bad_lambda",
      "xa-t7-bad-lus:bad_lambda",
      "xa-t7-bad-lret:bad_lambda",
      "xa-t7-bad-ldup:bad_lambda",
      "xa-t7-bad-lnb:bad_lambda",
      "xa-t7-bad-bu:bad_mv_let",
      "xa-t7-bad-bus:bad_mv_let",
      "xa-t7-bad-bd:bad_mv_let"
    ]
  ))) {
    return "t7 missed invalid typed lambda or bind form";
  } else if (((member("def:bad_hdr", bcap) === null) ||
    (member("def:bad_hdr", buniq) === null) ||
    (member("def:bad_hdr", bemp) === null) ||
    al_truthy(xatMissingAny(bst, ["type:bad_decl", "struct:bad_hdr", "data:bad_hdr"])))) {
    return "t7 missed invalid effect/type parameter header";
  } else {
    return null;
  }
}

/**
 * Verify the Phase 0 auditor reads Wave-T9A forms (typed &rest binders, typed actors (pid M), closed unions)
 * cleanly: no false static issues, arity counts only the fixed leading parameters, a variadic call with
 * any number of rest arguments passes, and under-application plus bad rest/lambda shapes are still caught.
 */
export function xatPhase0T9aSelfcheck(): unknown {
  const okSrc = ("(type xa-t9a-u (or i64 str))\n" + "(type xa-t9a-ou (? (or i64 str)))\n" + "(struct xa-s-t9a (v (or i64 str)) (p (pid i64)))\n" + "(def xa-t9a-pick ((x (or i64 str))) -> (or i64 str) x)\n" + "(def xa-t9a-pid ((p (pid i64))) -> (pid i64) p)\n" + "(def xa-t9a-rest ((a i64) &rest (xs (list i64))) -> i64 (fx+ a (len xs)))\n" + "(def xa-t9a-rest-bare ((a i64) &rest xs) -> i64 (fx+ a (len xs)))\n" + "(def xa-t9a-use ((n i64) (p (pid i64))) -> i64\n" + "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n" + "    (fx+ (xa-t9a-rest n)\n" + "         (fx+ (xa-t9a-rest n n n)\n" + "              (fx+ (xa-t9a-rest-bare n n)\n" + "                   (fx+ (funcall f n n n)\n" + "                        (len (list (xa-t9a-pick n)\n" + "                                   (make-xa-s-t9a n (xa-t9a-pid p))))))))))\n");
  const badIss = xatScAudit(xaStdParseLisp(("(def xa-t9a-bad-lu () (lambda ((a i64) &rest (zs !vec)) a))\n" + "(def xa-t9a-bad-ub ((a i64) &rest (zs (list i64))) (fx+ a (len qq)))\n")));
  const baIss = xatScAudit(xaStdParseLisp(("(def xa-t9a-r2 ((a i64) &rest (xs (list i64))) -> i64 a)\n" + "(def xa-t9a-f1 ((a i64)) -> i64 a)\n" + "(def xa-t9a-call3 ((a i64)) -> i64 (xa-t9a-r2 a a a))\n" + "(def xa-t9a-call1 ((a i64)) -> i64 (xa-t9a-r2 a))\n" + "(def xa-t9a-call0 () -> i64 (xa-t9a-r2))\n" + "(def xa-t9a-call2 ((a i64)) -> i64 (xa-t9a-f1 a a))\n")));
  const [okErr, okAr, _names, _tnames] = xatScPositive("t9a positive", okSrc);
  if (al_truthy(okErr)) {
    return okErr;
  } else if ((!(al_map_get_or(okAr, "xa-t9a-rest", -1n) === 1n))) {
    return "t9a &rest arity must count only the fixed leading parameters";
  } else if ((!(al_map_get_or(okAr, "xa-t9a-rest-bare", -1n) === 1n))) {
    return "t9a bare &rest arity must count only the fixed leading parameters";
  } else if ((!okAr.has(xatVarfnKey("xa-t9a-rest")))) {
    return "t9a arity table lost the variadic marker for a typed &rest def";
  } else if ((!okAr.has(xatVarfnKey("xa-t9a-rest-bare")))) {
    return "t9a arity table lost the variadic marker for a bare &rest def";
  } else if (okAr.has(xatVarfnKey("xa-t9a-pick"))) {
    return "t9a marked a fixed-arity def as variadic";
  } else if ((member("xa-t9a-bad-lu:bad_lambda", badIss) === null)) {
    return "t9a missed a !unique typed &rest lambda binder";
  } else if ((member("xa-t9a-bad-ub:unbound:qq", badIss) === null)) {
    return "t9a missed an unbound variable in a typed &rest def body";
  } else if ((!(member("xa-t9a-call3:arity:xa-t9a-r2", baIss) === null))) {
    return "t9a flagged a valid variadic call with two rest arguments as over-application";
  } else if ((!(member("xa-t9a-call1:arity:xa-t9a-r2", baIss) === null))) {
    return "t9a flagged a valid variadic call with zero rest arguments as an arity error";
  } else if ((member("xa-t9a-call0:arity:xa-t9a-r2", baIss) === null)) {
    return "t9a missed an under-applied call to a typed &rest def";
  } else if ((member("xa-t9a-call2:arity:xa-t9a-f1", baIss) === null)) {
    return "t9a missed an over-applied call to a fixed-arity def";
  } else {
    return null;
  }
}

/**
 * Verify the Phase 0 auditor handles Wave-T9B forms (effect-parameterized struct/data/type headers and
 * length-indexed vector annotations) while still catching body bugs and rejecting concrete capability binders.
 */
export function xatPhase0T9bSelfcheck(): unknown {
  const okSrc = ("(type (xa-t9b-handler !e) (fn (i64) i64 !e))\n" + "(type xa-t9b-v4 (f64-vec 4))\n" + "(struct (xa-s-t9b !e) (h (fn (i64) i64 !e)) (v (f64-vec 4)))\n" + "(data (xa-d-t9b !e) (xa-t9b-mk (f (fn () i64 !e))))\n" + "(def (xa-t9b-run !e) ((s (xa-s-t9b !e)) (x i64)) -> i64 !e (funcall (xa-s-t9b-h s) x))\n" + "(def xa-t9b-lanes ((v (f64-vec 4)) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n" + "  (fx+ (f64-vec-len v) (fx+ (len w) (i64-vec-len b))))\n" + "(def xa-t9b-use ((s (xa-s-t9b !io)) (v xa-t9b-v4) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n" + "  (fx+ (xa-t9b-run s 1) (xa-t9b-lanes v w b)))\n");
  const badIss = xatScAudit(xaStdParseLisp("(def xa-t9b-bad-ub ((v (f64-vec 4))) -> i64 (fx+ (f64-vec-len v) qq))\n"));
  const badHdrTnames = xatCollectTypeNamesLoop(
    xaStdParseLisp(("(struct (xa-s-t9b-bad !io) (x i64))\n" + "(type (xa-t9b-bad-u !vec) i64)\n" + "(struct (xa-s-t9b-dup !e !e) (x i64))\n")),
    null
  );
  const [okErr, okAr, _names, okTnames] = xatScPositive("t9b positive", okSrc);
  if (al_truthy(okErr)) {
    return okErr;
  } else if ((member("xa-s-t9b", okTnames) === null)) {
    return "t9b dropped an effect-parameterized struct type name";
  } else if ((member("xa-t9b-handler", okTnames) === null)) {
    return "t9b dropped an effect-parameterized type alias name";
  } else if ((!(al_map_get_or(okAr, "xa-t9b-run", -1n) === 2n))) {
    return "t9b miscounted the arity of a def taking an effect-parameterized struct";
  } else if ((!(al_map_get_or(okAr, "xa-t9b-lanes", -1n) === 3n))) {
    return "t9b miscounted the arity of a def taking length-indexed vector parameters";
  } else if ((!(al_map_get_or(okAr, "make-xa-s-t9b", -1n) === 2n))) {
    return "t9b miscounted the constructor arity of an effect-parameterized struct";
  } else if ((!(al_map_get_or(okAr, "xa-s-t9b-h", -1n) === 1n))) {
    return "t9b lost a field accessor of an effect-parameterized struct";
  } else if ((!(badHdrTnames === null))) {
    return "t9b accepted a concrete capability, uniqueness, or duplicate effect binder in a type header";
  } else if ((member("xa-t9b-bad-ub:unbound:qq", badIss) === null)) {
    return "t9b missed an unbound variable in a length-indexed vector def body";
  } else {
    return null;
  }
}

/**
 * Verify the Phase 0 auditor handles Wave-T9C forms (trait declarations, impl method clauses, and
 * trait-constrained generic def headers) while still catching body bugs, non-tail impl recursion, and
 * malformed trait/impl declarations.
 * Verify the Phase 0 auditor handles Wave T11 syntax: `int`/`num` primitive type annotations, a trait header
 * carrying `:super <spec>`, default `(def ...)` methods inside a trait body, and parameterized
 * `(impl ((a Ord)) (Ord (list a)) ...)` blocks, while still catching real bugs inside both of the new shapes.
 */
export function xatPhase0T11Selfcheck(): unknown {
  const okSrc = ("(struct xa-t11-pi (v int))\n" + "(struct xa-t11-pn (v num))\n" + "(trait (xa-t11-eq a) (xa-t11-eqp ((x a) (y a)) -> bool))\n" + "(trait (xa-t11-ord a) :super (xa-t11-eq a)\n" + "  (xa-t11-cmp ((x a) (y a)) -> int)\n" + "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n" + "(impl (xa-t11-ord i64)\n" + "  (def xa-t11-cmp ((x int) (y int)) -> int (fx- x y)))\n" + "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n" + "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int 0))\n" + "(def xa-t11-scale ((x num) (k num)) -> num (* x k))\n" + "(def (xa-t11-max (a xa-t11-ord)) ((x a) (y a)) -> a (if (xa-t11-lt x y) y x))\n");
  const badIss = xatScAudit(xaStdParseLisp(("(trait (xa-t11-ord a)\n" + "  (xa-t11-cmp ((x a) (y a)) -> int)\n" + "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n" + "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n" + "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int (fx+ 1 zz)))\n" + "(def xa-t11-call ((x int)) -> bool (xa-t11-lt x))\n")));
  const badDefIss = xatScAudit(xaStdParseLisp(("(trait (xa-t11-bad a) :super (xa-t11-eq a)\n" + "  (def xa-t11-dflt ((x a)) -> int (fx+ 1 ww)))\n")));
  const badTr = xatAuditTailRec(xaStdParseLisp(("(trait (xa-t11-num a)\n" + "  (def xa-t11-dbl ((x a)) -> int (if (fx= x 0) 0 (fx+ 1 (xa-t11-dbl (fx- x 1))))))\n" + "(impl ((a xa-t11-num)) (xa-t11-num (list a))\n" + "  (def xa-t11-tri ((x (list a))) -> int (fx+ 1 (xa-t11-tri x))))\n")));
  const badDeclIss = xatScAudit(xaStdParseLisp(("(trait (xa-t11-bad2 a) :super (xa-t11-eq a) (xa-t11-m))\n" + "(impl ((a xa-t11-bad2)) xa-t11-bad2 (def xa-t11-m ((x int)) -> int 1))\n")));
  const [okErr, okAr, okNames, okTnames] = xatScPositive("t11 positive", okSrc);
  if (al_truthy(okErr)) {
    return okErr;
  } else if ((!(al_map_get_or(okAr, "make-xa-t11-pi", -1n) === 1n))) {
    return "t11 misread an `int` struct field type as a second field";
  } else if ((!(al_map_get_or(okAr, "make-xa-t11-pn", -1n) === 1n))) {
    return "t11 misread a `num` struct field type as a second field";
  } else if ((member("xa-t11-ord", okTnames) === null)) {
    return "t11 dropped the type name of a trait declaring a supertrait";
  } else if ((!(al_map_get_or(okAr, "xa-t11-cmp", -1n) === 2n))) {
    return "t11 miscounted the declared arity of a trait method past a :super entry";
  } else if ((!(al_map_get_or(okAr, "xa-t11-lt", -1n) === 2n))) {
    return "t11 miscounted the arity of a trait default method";
  } else if ((member("xa-t11-lt", okNames) === null)) {
    return "t11 dropped a trait default method from the namespace audit";
  } else if (okAr.has("def")) {
    return "t11 registered a trait default method under the `def` keyword";
  } else if ((member("xa-t11-cmp:unbound:zz", badIss) === null)) {
    return "t11 missed an unbound variable in a parameterized impl method body";
  } else if ((member("xa-t11-call:arity:xa-t11-lt", badIss) === null)) {
    return "t11 missed an under-applied call to a trait default method";
  } else if ((member("xa-t11-dflt:unbound:ww", badDefIss) === null)) {
    return "t11 missed an unbound variable in a trait default method body";
  } else if ((member("xa-t11-dbl", badTr) === null)) {
    return "t11 missed non-tail direct self-recursion in a trait default method";
  } else if ((member("xa-t11-tri", badTr) === null)) {
    return "t11 missed non-tail direct self-recursion in a parameterized impl method";
  } else if ((member("trait:bad_hdr", badDeclIss) === null)) {
    return "t11 accepted a trait method signature with no parameter list past a :super entry";
  } else if ((member("impl:bad_hdr", badDeclIss) === null)) {
    return "t11 accepted a parameterized impl with no (Trait Type) header";
  } else {
    return null;
  }
}

export function xatPhase0T9cSelfcheck(): unknown {
  const okSrc = ("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n" + "(trait (xa-t9c-show b) (xa-t9c-shw ((x b)) -> str))\n" + "(impl (xa-t9c-ord i64)\n" + "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 1)))\n" + "(impl (xa-t9c-show sym)\n" + "  (def xa-t9c-shw ((x sym)) -> str (str x)))\n" + "(def (xa-t9c-max (a xa-t9c-ord) (b xa-t9c-show) !e) ((x a) (y a) (tg b)) -> str !e\n" + "  (cat (xa-t9c-shw tg) (str (if (fx> (xa-t9c-cmp x y) 0) x y))))\n");
  const badIss = xatScAudit(xaStdParseLisp(("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n" + "(impl (xa-t9c-ord i64)\n" + "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (fx+ x qq)))\n" + "(def xa-t9c-call ((x i64)) -> i64 (xa-t9c-cmp x))\n")));
  const badTr = xatAuditTailRec(xaStdParseLisp(("(trait (xa-t9c-num a) (xa-t9c-dbl ((x a)) -> a))\n" + "(impl (xa-t9c-num i64)\n" + "  (def xa-t9c-dbl ((x i64)) -> i64 (if (fx= x 0) 0 (fx+ 1 (xa-t9c-dbl (fx- x 1))))))\n")));
  const badDeclIss = xatScAudit(xaStdParseLisp(("(trait xa-t9c-flat (xa-t9c-m ((x a)) -> i64))\n" + "(impl xa-t9c-ord (def xa-t9c-m ((x i64)) -> i64 1))\n")));
  const modSrc = ("(trait (xa-t9cm/ord a) (xa-t9cm/cmp ((x a) (y a)) -> i64))\n" + "(struct xa-t9cm/pt (x i64))\n" + "(impl (xa-t9cm/ord xa-t9cm/pt)\n" + "  (def xa-t9cm/cmp ((p xa-t9cm/pt) (q xa-t9cm/pt)) -> i64\n" + "    (fx- (xa-t9cm/pt-x p) (xa-t9cm/pt-x q))))\n" + "(def (xa-t9cm/max (a xa-t9cm/ord)) ((x a) (y a)) -> a\n" + "  (if (fx> (xa-t9cm/cmp x y) 0) x y))\n");
  const [okErr, okAr, okNames, okTnames] = xatScPositive("t9c positive", okSrc);
  const [modErr, modAr, modNames, modTnames] = xatScPositive("t9c module-scoped", modSrc);
  if (al_truthy(okErr)) {
    return okErr;
  } else if ((member("xa-t9c-ord", okTnames) === null)) {
    return "t9c dropped a trait declaration type name";
  } else if ((!(al_map_get_or(okAr, "xa-t9c-cmp", -1n) === 2n))) {
    return "t9c miscounted the declared arity of a trait method";
  } else if ((!(al_map_get_or(okAr, "xa-t9c-max", -1n) === 3n))) {
    return "t9c miscounted the arity of a trait-constrained generic def";
  } else if ((member("xa-t9c-cmp", okNames) === null)) {
    return "t9c dropped a trait method from the namespace audit";
  } else if (al_truthy(modErr)) {
    return modErr;
  } else if ((member("xa-t9cm/ord", modTnames) === null)) {
    return "t9c dropped the type name of a trait declared inside a module";
  } else if ((!(al_map_get_or(modAr, "xa-t9cm/cmp", -1n) === 2n))) {
    return "t9c miscounted the declared arity of a module trait method";
  } else if ((!(al_map_get_or(modAr, "xa-t9cm/max", -1n) === 2n))) {
    return "t9c miscounted the arity of a module constrained generic def";
  } else if ((member("xa-t9cm/cmp", modNames) === null)) {
    return "t9c dropped a module trait method from the namespace audit";
  } else if ((member("xa-t9c-cmp:unbound:qq", badIss) === null)) {
    return "t9c missed an unbound variable in an impl method body";
  } else if ((member("xa-t9c-call:arity:xa-t9c-cmp", badIss) === null)) {
    return "t9c missed an under-applied call to a trait method";
  } else if ((member("xa-t9c-dbl", badTr) === null)) {
    return "t9c missed non-tail direct self-recursion in an impl method body";
  } else if ((member("trait:bad_hdr", badDeclIss) === null)) {
    return "t9c accepted a trait declaration without a (Name a) header";
  } else if ((member("impl:bad_hdr", badDeclIss) === null)) {
    return "t9c accepted an impl declaration without a (Trait Type) header";
  } else {
    return null;
  }
}

/**
 * Phase 0 lint of the Phase 23 corpus: a missing or malformed `;; regress:` header or NAME.expected fails here, in the
 * cheap static gate, instead of only in a full corpus run. Returns nil, or the first problem found.
 */
/** @caps !fs-ro */
export function xatPhase0RegressLint(rdir: unknown): unknown {
  const st = sysStat(rdir);
  if (((st === null) || (!((nth(2n, st) & 61440n) === 16384n)))) {
    return null;
  } else {
    return xatPhase0RegressLintLoop(rdir, xatRgCollectFiles(sysReaddir(rdir), null));
  }
}

/** Applies Phase 23's case checks (header prefix, strict mode list, NAME.expected) to each corpus file in turn. */
/** @caps !fs-ro */
export function xatPhase0RegressLintLoop(rdir: unknown, files: unknown): unknown {
  if ((files === null)) {
    return null;
  } else {
    const f = head(files);
    const name = al_sub(f, 0n, al_wrap((al_len(f) - 4n)));
    const hdr = xatFirstLine(readFile(xatPathJoin(rdir, f)));
    const hdrOk = xatStartswith(hdr, ";; regress:");
    const mpos = stringFind(hdr, "modes=", 0n);
    const mres = (
      al_truthy(hdrOk)
        ? xatRgModesLoop(
          ((mpos < 0n) ? "o1,o2,gc64k,eval" : al_sub(hdr, al_wrap((mpos + 6n)), al_len(hdr))),
          null
        )
        : cons(null, null)
    );
    if ((!al_truthy(hdrOk))) {
      return (f + ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '" + xatTrunc(hdr, 80n) + "')");
    } else if ((!(head(mres) === null))) {
      return (f + ": bad header modes: " + head(mres));
    } else if ((tail(mres) === null)) {
      return (f + ": no modes would execute");
    } else if ((!(al_truthy(xatStatExists(xatPathJoin(rdir, (name + ".expected"))))))) {
      return (f + ": missing " + name + ".expected");
    } else {
      return xatPhase0RegressLintLoop(rdir, tail(files));
    }
  }
}

/** Map the Phase 0 `--dir` source directory to its checkout root (`.` for a bare relative `src`). */
export function xatSlRoot(dir: unknown): unknown {
  const d = al_sub(dir, 0n, xatStripTrailingSlash(dir, al_len(dir)));
  if (al_truthy(xatContains(d, "/"))) {
    return xatDirname(d);
  } else {
    return ".";
  }
}

/** Return the smaller of two fixnum indices. */
// local
function xatSlMin(a: unknown, b: unknown): unknown {
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/** Return the next index >= i of byte b (n when absent), reusing a cached hit p that is still at or past i. */
// local
function xatSlNext(s: unknown, i: unknown, n: unknown, b: unknown, p: unknown): unknown {
  if ((p >= i)) {
    return p;
  } else {
    const q = bytesFindByte(s, i, b);
    if ((q < 0n)) {
      return n;
    } else {
      return q;
    }
  }
}

/** Recognize the shared reader's atom delimiters: whitespace, `"`, `'`, `(`, `)`, `,`, `;` and backtick. */
// local
function xatSlDelimP(cc: unknown): unknown {
  return (
    al_bool((cc === 32n)) ||
    (
      al_bool((cc === 10n)) ||
      (
        al_bool((cc === 9n)) ||
        (
          al_bool((cc === 13n)) ||
          (
            al_bool((cc === 34n)) ||
            (
              al_bool((cc === 39n)) ||
              (
                al_bool((cc === 40n)) ||
                (
                  al_bool((cc === 41n)) ||
                  (al_bool((cc === 44n)) || (al_bool((cc === 59n)) || al_bool((cc === 96n))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Count the run of backslashes ending just before index q, stopping at lo. */
// local
function xatSlBsRun(s: unknown, q: unknown, lo: unknown, k: unknown): unknown {
  if (((q > lo) && (al_at(s, al_wrap((q - 1n))) === 92n))) {
    return xatSlBsRun(s, al_wrap((q - 1n)), lo, al_wrap((k + 1n)));
  } else {
    return k;
  }
}

/**
 * Return the index just past the closing `term` of a `"..."` or `|...|` body starting at lo; a `term` preceded by an
 * odd backslash run is escaped (the shared reader's backslash-escapes-next-byte rule). -1 when unterminated.
 */
// local
function xatSlDelimEnd(s: unknown, i: unknown, lo: unknown, term: unknown): unknown {
  const q = bytesFindByte(s, i, term);
  if ((q < 0n)) {
    return -1n;
  } else if (((xatSlBsRun(s, q, lo, 0n) & 1n) === 0n)) {
    return al_wrap((q + 1n));
  } else {
    return xatSlDelimEnd(s, al_wrap((q + 1n)), lo, term);
  }
}

/**
 * Report whether a `|` at m opens a quoted symbol: only at a token start (after a delimiter, a `,@` prefix, or the
 * end le of the previous string or `|sym|` token), since the reader keeps a mid-atom `|` inside the atom.
 */
// local
function xatSlBarStartP(s: unknown, m: unknown, le: unknown): unknown {
  return (
    (m === 0n)
      ? true
      : (
        (m === le)
          ? true
          : al_or(
            xatSlDelimP(al_at(s, al_wrap((m - 1n)))),
            () => (
              al_bool((m >= 2n)) &&
              (
                al_bool((al_at(s, al_wrap((m - 1n))) === 64n)) &&
                al_bool((al_at(s, al_wrap((m - 2n))) === 44n))
              )
            )
          )
      )
  );
}

/**
 * Return the index just past the `)` closing the list being skipped at the given depth, hopping between cached next
 * `(` po, `)` pc, `"` pq, `;` ps and `|` pb hits (each the first at or after the cursor, n when absent); -1 when
 * unterminated. Parens refresh only their own cache; xat-sl-skip-rare handles the reader's other tokens.
 */
// local
function xatSlSkip(s: unknown, n: unknown, depth: unknown, po: unknown, pc: unknown, pq: unknown, ps: unknown, pb: unknown, le: unknown): unknown {
  const m = xatSlMin(xatSlMin(xatSlMin(po, pc), xatSlMin(pq, ps)), pb);
  if ((m >= n)) {
    return -1n;
  } else if ((m === po)) {
    const q = bytesFindByte(s, al_wrap((m + 1n)), 40n);
    return xatSlSkip(s, n, al_wrap((depth + 1n)), ((q < 0n) ? n : q), pc, pq, ps, pb, le);
  } else if ((m === pc)) {
    if ((depth === 1n)) {
      return al_wrap((m + 1n));
    } else {
      const q = bytesFindByte(s, al_wrap((m + 1n)), 41n);
      return xatSlSkip(s, n, al_wrap((depth - 1n)), po, ((q < 0n) ? n : q), pq, ps, pb, le);
    }
  } else {
    return xatSlSkipRare(s, m, n, depth, po, pc, pq, ps, pb, le);
  }
}

/**
 * Handle a `;` comment, a `"..."` string, or a `|` (a quoted symbol only at a token start) at m inside a skipped
 * list, then resume xat-sl-skip with every stale cache refreshed past the consumed token.
 */
// local
function xatSlSkipRare(s: unknown, m: unknown, n: unknown, depth: unknown, po: unknown, pc: unknown, pq: unknown, ps: unknown, pb: unknown, le: unknown): unknown {
  const c = al_at(s, m);
  const m1 = al_wrap((m + 1n));
  const e = ((c === 59n) ? (() => {
    const nl = bytesFindByte(s, m1, 10n);
    if ((nl < 0n)) {
      return -1n;
    } else {
      return al_wrap((nl + 1n));
    }
  })() : (((c === 124n) && (!(al_truthy(xatSlBarStartP(s, m, le))))) ? m1 : xatSlDelimEnd(s, m1, m1, c)));
  if ((e < 0n)) {
    return -1n;
  } else {
    return xatSlSkip(s, n, depth, xatSlNext(s, e, n, 40n, po), xatSlNext(s, e, n, 41n, pc), xatSlNext(s, e, n, 34n, pq), xatSlNext(s, e, n, 59n, ps), xatSlNext(s, e, n, 124n, pb), (((c === 34n) || ((c === 124n) && (!(e === m1)))) ? e : le));
  }
}

/** Skip the rest of a list from body index i (depth 1), where le is the end of a just-read string or `|sym|` token. */
// local
function xatSlSkipFrom(s: unknown, i: unknown, n: unknown, le: unknown): unknown {
  return xatSlSkip(s, n, 1n, xatSlNext(s, i, n, 40n, -1n), xatSlNext(s, i, n, 41n, -1n), xatSlNext(s, i, n, 34n, -1n), xatSlNext(s, i, n, 59n, -1n), xatSlNext(s, i, n, 124n, -1n), le);
}

/** Skip whitespace and `;` line comments from i, returning the next datum index (n at EOF). */
// local
function xatSlWs(s: unknown, i: unknown, n: unknown): unknown {
  const j = bytesSkipWs(s, i);
  if (((j < n) && (al_at(s, j) === 59n))) {
    const e = bytesFindByte(s, j, 10n);
    if ((e < 0n)) {
      return n;
    } else {
      return xatSlWs(s, al_wrap((e + 1n)), n);
    }
  } else {
    return j;
  }
}

/**
 * Return the index just past the datum at i (after any `'`, backtick, `,` or `,@` prefixes), or -1 when it is missing
 * or unterminated.
 */
// local
function xatSlSkipDatum(s: unknown, i: unknown, n: unknown): unknown {
  const j = xatSlWs(s, i, n);
  if ((j >= n)) {
    return -1n;
  } else {
    const c = al_at(s, j);
    const j1 = al_wrap((j + 1n));
    if ((c === 40n)) {
      return xatSlSkipFrom(s, j1, n, -1n);
    } else if ((c === 41n)) {
      return -1n;
    } else if (((c === 35n) && (j1 < n) && (al_at(s, j1) === 40n))) {
      return xatSlSkipFrom(s, al_wrap((j + 2n)), n, -1n);
    } else if (((c === 39n) || (c === 96n))) {
      return xatSlSkipDatum(s, j1, n);
    } else if ((c === 44n)) {
      return xatSlSkipDatum(s, (((j1 < n) && (al_at(s, j1) === 64n)) ? al_wrap((j + 2n)) : j1), n);
    } else if (((c === 34n) || (c === 124n))) {
      return xatSlDelimEnd(s, j1, j1, c);
    } else {
      return bytesScanAtom(s, j);
    }
  }
}

/** Read the symbol at i (bare atom or unescaped `|sym|`) as `(values text end)`; text is nil for any other datum. */
// local
function xatSlToken(s: unknown, i: unknown, n: unknown): unknown {
  const j = xatSlWs(s, i, n);
  if ((j >= n)) {
    return [null, j];
  } else {
    const c = al_at(s, j);
    if ((c === 124n)) {
      const [ni, sv] = xaStdReadDelimited(s, al_wrap((j + 1n)), n, 124n);
      if ((ni === null)) {
        return [null, n];
      } else {
        return [sv, ni];
      }
    } else if (al_truthy(xatSlDelimP(c))) {
      return [null, j];
    } else {
      const e = bytesScanAtom(s, j);
      return [al_sub(s, j, e), e];
    }
  }
}

/** Recognize the definition heads the fn cap applies to (`def`, `def-`, `defun`, `defun-local`, `defmacro`). */
// local
function xatSlDefHeadP(h: unknown): unknown {
  return (
    al_equal(h, "def") ||
    (
      al_equal(h, "def-") ||
      (al_equal(h, "defun") || (al_equal(h, "defun-local") || al_equal(h, "defmacro")))
    )
  );
}

/** Return the name after a definition head, also inside a generic `(name a !e)` header, or nil. */
// local
function xatSlDefName(s: unknown, i: unknown, n: unknown): unknown {
  const j = xatSlWs(s, i, n);
  const [nm, _e] = xatSlToken(s, (((j < n) && (al_at(s, j) === 40n)) ? al_wrap((j + 1n)) : j), n);
  return nm;
}

/**
 * Parse an `impl` header at i into `(values trait types end)` (trait nil when malformed): the concrete
 * `(Trait T1 ... Tn)` or, for a parameterized `(impl (vars ...) (Trait P1 ... Pn) ...)`, the trait application after
 * the variable list (the shared Wave-T15 rule: the second element is a list headed by a symbol that is no
 * definition keyword and no keyword). Each target keeps its raw source text, the tuple space-joined, so distinct
 * instantiations never share a scope and a single-target key reads exactly as before.
 */
// local
function xatSlImplHdr(s: unknown, i: unknown, n: unknown): unknown {
  const j = xatSlWs(s, i, n);
  if (((j >= n) || (!(al_at(s, j) === 40n)))) {
    return [null, null, j];
  } else {
    const xe = xatSlSkipDatum(s, j, n);
    const k = ((xe < 0n) ? n : xatSlWs(s, xe, n));
    if (al_truthy(xatSlPimplYP(s, k, n))) {
      return xatSlHdrList(s, k, n);
    } else {
      return xatSlHdrList(s, j, n);
    }
  }
}

/**
 * Report whether the datum at k is a list headed by a symbol that is no definition keyword (by base name) and no
 * keyword: the trait application of a parameterized impl.
 */
// local
function xatSlPimplYP(s: unknown, k: unknown, n: unknown): unknown {
  return (
    (k < n)
      ? (
        (al_at(s, k) === 40n)
          ? (() => {
            const [h, _he] = xatSlToken(s, al_wrap((k + 1n)), n);
            return (
              al_bool((!(h === null))) &&
              (
                al_bool((al_len(h) > 0n)) &&
                (
                  al_bool((!(al_at(h, 0n) === 58n))) &&
                  al_bool((!al_truthy(xatSlDefHeadP(stringDowncase(xatSlBaseName(h))))))
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

/** Base name of a possibly module-qualified symbol text: everything after its last `/`. */
// local
function xatSlBaseName(h: unknown): unknown {
  const sl = xatSlLastSlash(h, 0n, -1n);
  if ((sl < 0n)) {
    return h;
  } else {
    return al_sub(h, al_wrap((sl + 1n)), al_len(h));
  }
}

/** Index of the last `/` of a string, or -1. */
// local
function xatSlLastSlash(h: unknown, i: unknown, best: unknown): unknown {
  if ((i >= al_len(h))) {
    return best;
  } else if ((al_at(h, i) === 47n)) {
    return xatSlLastSlash(h, al_wrap((i + 1n)), i);
  } else {
    return xatSlLastSlash(h, al_wrap((i + 1n)), best);
  }
}

/** Read the trait application list at j as `(values trait "T1 ... Tn" end)`, trait nil when malformed or empty. */
// local
function xatSlHdrList(s: unknown, j: unknown, n: unknown): unknown {
  const [tr, te] = xatSlToken(s, al_wrap((j + 1n)), n);
  if ((tr === null)) {
    return [null, null, j];
  } else {
    return xatSlHdrTys(s, te, n, tr, null, j);
  }
}

/** Collect the raw target texts of a trait application up to its `)`. */
// local
function xatSlHdrTys(s: unknown, i: unknown, n: unknown, tr: unknown, acc: unknown, j0: unknown): unknown {
  const k = xatSlWs(s, i, n);
  if ((k >= n)) {
    return [null, null, j0];
  } else if ((al_at(s, k) === 41n)) {
    if ((acc === null)) {
      return [null, null, j0];
    } else {
      return [tr, stringJoin(reverse(acc), " "), al_wrap((k + 1n))];
    }
  } else {
    const ke = xatSlSkipDatum(s, k, n);
    if ((ke < 0n)) {
      return [null, null, j0];
    } else {
      return xatSlHdrTys(s, ke, n, tr, cons(al_sub(s, k, ke), acc), j0);
    }
  }
}

/**
 * Classify the list at j by its head: a definition is recorded as `(vec scope name start end)` and skipped whole (so
 * quoted templates inside it never count), `module`/`impl` bodies are walked at their allowed depth, and any other list
 * is skipped; returns `(values end acc err)`.
 */
// local
function xatSlForm(s: unknown, j: unknown, n: unknown, mode: unknown, scope: unknown, mname: unknown, acc: unknown): unknown {
  const [head_2, he] = xatSlToken(s, al_wrap((j + 1n)), n);
  const h = ((head_2 === null) ? "" : stringDowncase(head_2));
  if (al_truthy(xatSlDefHeadP(h))) {
    const e = xatSlSkipFrom(s, he, n, he);
    if ((e < 0n)) {
      return [n, acc, "unterminated definition"];
    } else {
      const nm = xatSlDefName(s, he, n);
      return [e, ((nm === null) ? acc : cons([scope, stringDowncase(nm), j, e], acc)), null];
    }
  } else if (((mode === 0n) && al_equal(h, "module"))) {
    const [mn, me] = xatSlToken(s, he, n);
    if ((mn === null)) {
      return xatSlSkipList(s, j, n, acc);
    } else {
      return xatSlBody(s, me, n, 1n, formatSexp([sym("mod"), mn]), mn, acc);
    }
  } else if (((mode < 2n) && al_equal(h, "impl"))) {
    const [tr, ty, ie] = xatSlImplHdr(s, he, n);
    if ((tr === null)) {
      return xatSlSkipList(s, j, n, acc);
    } else if ((mode === 0n)) {
      return xatSlBody(s, ie, n, 2n, formatSexp([sym("impl"), tr, ty]), mname, acc);
    } else {
      return xatSlBody(s, ie, n, 3n, formatSexp([sym("mod-impl"), mname, tr, ty]), mname, acc);
    }
  } else {
    return xatSlSkipList(s, j, n, acc);
  }
}

/** Skip the uninteresting list opening at j, returning `(values end acc err)`. */
// local
function xatSlSkipList(s: unknown, j: unknown, n: unknown, acc: unknown): unknown {
  const e = xatSlSkipFrom(s, al_wrap((j + 1n)), n, -1n);
  if ((e < 0n)) {
    return [n, acc, "unterminated list"];
  } else {
    return [e, acc, null];
  }
}

/**
 * Walk a form sequence from i (mode 0 top level to EOF; 1 module, 2 impl, 3 module impl bodies ending at their `)`),
 * collecting definitions onto acc; returns `(values end acc err)`.
 */
// local
function xatSlBody(s: unknown, i: unknown, n: unknown, mode: unknown, scope: unknown, mname: unknown, acc: unknown): unknown {
  const j = xatSlWs(s, i, n);
  if ((j >= n)) {
    return [n, acc, ((mode === 0n) ? null : ("unterminated " + scope + " body"))];
  } else {
    const c = al_at(s, j);
    if ((c === 41n)) {
      if ((mode === 0n)) {
        return [j, acc, "unbalanced ')'"];
      } else {
        return [al_wrap((j + 1n)), acc, null];
      }
    } else if ((c === 40n)) {
      const [e, acc2, err] = xatSlForm(s, j, n, mode, scope, mname, acc);
      if ((err === null)) {
        return xatSlBody(s, e, n, mode, scope, mname, acc2);
      } else {
        return [j, acc2, err];
      }
    } else {
      const e = xatSlSkipDatum(s, j, n);
      if ((e < 0n)) {
        return [j, acc, "unterminated datum"];
      } else {
        return xatSlBody(s, e, n, mode, scope, mname, acc);
      }
    }
  }
}

/** Count LF bytes in s[i, lim) by hopping between hits, accumulating onto acc. */
// local
function xatSlCountNl(s: unknown, i: unknown, lim: unknown, acc: unknown): unknown {
  const q = bytesFindByte(s, i, 10n);
  if (((q < 0n) || (q >= lim))) {
    return acc;
  } else {
    return xatSlCountNl(s, al_wrap((q + 1n)), lim, al_wrap((acc + 1n)));
  }
}

/** Physical line count with `wc -l` semantics plus one for a non-empty final line lacking its LF. */
export function xatSlLoc(s: unknown): unknown {
  const n = al_len(s);
  const k = xatSlCountNl(s, 0n, n, 0n);
  if (((n > 0n) && (!(al_at(s, al_wrap((n - 1n))) === 10n)))) {
    return al_wrap((k + 1n));
  } else {
    return k;
  }
}

/** Scan one source text into `(values defs err)` with defs in source order, skipping a line-0 `#!` like the reader. */
export function xatSlScanDefs(s: unknown): unknown {
  const n = al_len(s);
  const e0 = (((n >= 2n) && al_truthy(stringEqAt(s, 0n, "#!"))) ? bytesFindByte(s, 0n, 10n) : 0n);
  const i0 = ((e0 < 0n) ? n : e0);
  const [e, acc, err] = xatSlBody(s, i0, n, 0n, "top", "", null);
  return [reverse(acc), (
    (err === null)
      ? null
      : (err + " near line " + al_str(al_wrap((xatSlCountNl(s, 0n, xatSlMin(e, n), 0n) + 1n))))
  )];
}

/**
 * Attach line facts to ordered definitions with one forward LF cursor: each becomes `(vec scope name line span w)`,
 * where w is the docblock waiver state (0, 1, or an error string) when wok says the text has a waiver marker.
 */
// local
function xatSlSpans(s: unknown, defs: unknown, pos: unknown, line: unknown, wok: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const st = al_vec_ref(d, 2n);
    const cl = al_wrap((al_vec_ref(d, 3n) - 1n));
    const l1 = xatSlCountNl(s, pos, st, line);
    const l2 = xatSlCountNl(s, st, cl, l1);
    return xatSlSpans(s, tail(defs), cl, l2, wok, cons(
      [
        al_vec_ref(d, 0n),
        al_vec_ref(d, 1n),
        al_wrap((l1 + 1n)),
        al_wrap((al_wrap((l2 - l1)) + 1n)),
        (al_truthy(wok) ? xatSlWaiver(s, st) : 0n)
      ],
      acc
    ));
  }
}

/** Pure per-file facts for the lint fold (run in parallel): `(vec path loc scan-err defs)` with spanned definitions. */
// local
function xatSlFileFacts(src: unknown): unknown {
  const path = head(src);
  const s = tail(src);
  const loc = xatSlLoc(s);
  const [defs, err] = xatSlScanDefs(s);
  if ((err === null)) {
    return [path, loc, null, xatSlSpans(s, defs, 0n, 0n, xatContains(s, "lint:allow-long-fn"), null)];
  } else {
    return [path, loc, err, null];
  }
}

/** Return the index of the first byte of the line containing p. */
// local
function xatSlLineStart(s: unknown, p: unknown): unknown {
  if ((p <= 0n)) {
    return 0n;
  } else if ((al_at(s, al_wrap((p - 1n))) === 10n)) {
    return p;
  } else {
    return xatSlLineStart(s, al_wrap((p - 1n)));
  }
}

/** Report whether s[i, j) holds only spaces and tabs. */
// local
function xatSlBlankP(s: unknown, i: unknown, j: unknown): unknown {
  if ((i >= j)) {
    return true;
  } else if (((al_at(s, i) === 32n) || (al_at(s, i) === 9n))) {
    return xatSlBlankP(s, al_wrap((i + 1n)), j);
  } else {
    return null;
  }
}

/**
 * Walk the contiguous `;;` docblock ending just above line start ls (a blank or code line ends it); returns found
 * (0 none, 1 waived) or an error string for a waiver marker without a reason.
 */
// local
function xatSlDocWaiver(s: unknown, ls: unknown, found: unknown): unknown {
  if ((ls <= 0n)) {
    return found;
  } else {
    const ps = xatSlLineStart(s, al_wrap((ls - 1n)));
    const ln = xatTrim(al_sub(s, ps, al_wrap((ls - 1n))));
    if ((!(al_truthy(xatStartswith(ln, ";;"))))) {
      return found;
    } else if (al_truthy(xatStartswith(ln, ";; lint:allow-long-fn"))) {
      const rest = al_sub(ln, 21n, al_len(ln));
      if ((al_equal(xatTrim(rest), "") || (!(al_truthy(xatIsWsCc(al_at(rest, 0n))))))) {
        return "`;; lint:allow-long-fn` waiver needs a non-empty reason";
      } else {
        return xatSlDocWaiver(s, ps, 1n);
      }
    } else {
      return xatSlDocWaiver(s, ps, found);
    }
  }
}

/** Waiver state of the definition starting at p: its `(` must lead its line so the adjacent docblock attaches. */
// local
function xatSlWaiver(s: unknown, p: unknown): unknown {
  const ls = xatSlLineStart(s, p);
  if (al_truthy(xatSlBlankP(s, ls, p))) {
    return xatSlDocWaiver(s, ls, 0n);
  } else {
    return 0n;
  }
}

/** File LOC cap for a repo-relative path: 2,000 under lib/, 3,000 under src/ and tools/. */
// local
function xatSlFileCap(p: unknown): unknown {
  if (al_truthy(xatStartswith(p, "lib/"))) {
    return 2000n;
  } else {
    return 3000n;
  }
}

/** Report whether a ratchet path is canonical: relative, `.aln`, under src/, tools/ or lib/, with no `./`, `..` or `//`. */
// local
function xatSlCanonPathP(p: unknown): unknown {
  return (
    stringp(p)
      ? (
        (al_len(p) > 4n)
          ? (
            al_truthy(xatEndswith(p, ".aln"))
              ? (
                al_truthy(al_or(
                  xatStartswith(p, "src/"),
                  () => al_or(xatStartswith(p, "tools/"), () => xatStartswith(p, "lib/"))
                ))
                  ? (
                    al_bool((!(al_truthy(xatContains(p, "//"))))) &&
                    (
                      al_bool((!(al_truthy(xatContains(p, "/./"))))) &&
                      al_bool((!(al_truthy(xatContains(p, "..")))))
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
}

/** Report whether every element of a proper list is a string. */
// local
function xatSlAllStrP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && stringp(head(xs)))) {
    return xatSlAllStrP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Validate a ratchet scope datum (`top`, `(mod M)`, `(impl T Ty)`, `(mod-impl M T Ty)`, string fields) and return its
 * canonical printed text (the same text the scanner builds), or nil.
 */
// local
function xatSlScopeText(sc: unknown): unknown {
  if (symbolp(sc)) {
    if (al_equal(al_str(sc), "top")) {
      return "top";
    } else {
      return null;
    }
  } else if ((pairp(sc) && symbolp(head(sc)) && al_truthy(xatSlAllStrP(tail(sc))))) {
    const h = al_str(head(sc));
    const k = xatListLen(tail(sc));
    if (((al_equal(h, "mod") && (k === 1n)) ||
      (al_equal(h, "impl") && (k === 2n)) ||
      (al_equal(h, "mod-impl") && (k === 3n)))) {
      return formatSexp(sc);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Report whether x is an integer limit in (lo, 10^9]. */
// local
function xatSlLimitP(x: unknown, lo: unknown): unknown {
  return (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x > lo)) && al_bool((x <= 1000000000n)))));
}

/** Join the path, scope text and lowercase name of a definition into its ratchet map key. */
// local
function xatSlKey(path: unknown, scope: unknown, name: unknown): unknown {
  return (path + "\t" + scope + "\t" + name);
}

/**
 * Validate `(files ...)` entries `("path" ceiling)` into `(values err fmap order)`, rejecting non-canonical paths,
 * duplicates and ceilings that do not exceed the path's file cap.
 */
// local
function xatSlParseFiles(es: unknown, fmap: unknown, order: unknown): unknown {
  if ((es === null)) {
    return [null, fmap, reverse(order)];
  } else {
    const e = head(es);
    const txt = formatSexp(e);
    const ok = (
      pairp(e)
        ? (
          (xatListLen(e) === 2n)
            ? (al_truthy(xatSlCanonPathP(head(e))) ? xatSlLimitP(nth(1n, e), 0n) : null)
            : null
        )
        : null
    );
    if ((!al_truthy(ok))) {
      return [("bad (files ...) entry " + txt + " (want (\"<canonical path>\" <positive ceiling>))"), fmap, order];
    } else if (fmap.has(head(e))) {
      return [("duplicate (files ...) entry " + txt), fmap, order];
    } else if ((nth(1n, e) <= xatSlFileCap(head(e)))) {
      return [("(files ...) entry " + txt + " is within the " + al_str(xatSlFileCap(head(e))) + "-LOC cap; remove it"), fmap, order];
    } else {
      return xatSlParseFiles(tail(es), mapPut(fmap, head(e), nth(1n, e)), cons(head(e), order));
    }
  }
}

/**
 * Validate `(funcs ...)` entries `("path" scope "name" ceiling)` into `(values err fnmap order)`, rejecting bad scopes,
 * non-lowercase names, duplicate keys and ceilings that do not exceed the 150-LOC fn cap.
 */
// local
function xatSlParseFuncs(es: unknown, fnmap: unknown, order: unknown): unknown {
  if ((es === null)) {
    return [null, fnmap, reverse(order)];
  } else {
    const e = head(es);
    const txt = formatSexp(e);
    const ok = (
      pairp(e)
        ? (
          (xatListLen(e) === 4n)
            ? (
              al_truthy(xatSlCanonPathP(head(e)))
                ? (
                  (!(xatSlScopeText(nth(1n, e)) === null))
                    ? (
                      stringp(nth(2n, e))
                        ? (
                          (al_len(nth(2n, e)) > 0n)
                            ? (al_equal(nth(2n, e), stringDowncase(nth(2n, e))) ? xatSlLimitP(nth(3n, e), 0n) : null)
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
    const key = (al_truthy(ok) ? xatSlKey(head(e), xatSlScopeText(nth(1n, e)), nth(2n, e)) : "");
    if ((!al_truthy(ok))) {
      return [("bad (funcs ...) entry " + txt + " (want (\"<canonical path>\" <scope> \"<lowercase name>\" <ceiling>))"), fnmap, order];
    } else if (fnmap.has(key)) {
      return [("duplicate (funcs ...) entry " + txt), fnmap, order];
    } else if ((nth(3n, e) <= 150n)) {
      return [("(funcs ...) entry " + txt + " is within the 150-LOC fn cap; remove it"), fnmap, order];
    } else {
      return xatSlParseFuncs(tail(es), mapPut(fnmap, key, nth(3n, e)), cons([key, txt, nth(3n, e), head(e)], order));
    }
  }
}

/** Report whether form f is a list headed by the symbol named h. */
// local
function xatSlHeadP(f: unknown, h: unknown): unknown {
  return (pairp(f) && (symbolp(head(f)) && al_equal(al_str(head(f)), h)));
}

/**
 * Parse and validate tools/size_ratchet.sexp text into a state map (`max-waivers`, `fmap`, `forder`, `fnmap`,
 * `fnorder`) or an error string, enforcing the exact `(size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...))`
 * shape with the fixed caps.
 */
export function xatSlParseRatchet(txt: unknown): unknown {
  const r = xaStdParseLispTry(txt);
  if ((!(al_eq(al_vec_ref(r, 0n), sym("ok"))))) {
    return ("tools/size_ratchet.sexp: unreadable: " + al_vec_ref(r, 1n));
  } else {
    const forms = al_vec_ref(r, 1n);
    const f = ((pairp(forms) && (tail(forms) === null)) ? head(forms) : null);
    const ok = (
      al_truthy(xatSlHeadP(f, "size-ratchet"))
        ? (
          (xatListLen(f) === 5n)
            ? (
              al_truthy(xatSlHeadP(nth(1n, f), "caps"))
                ? (
                  al_truthy(xatSlHeadP(nth(2n, f), "max-waivers"))
                    ? (al_truthy(xatSlHeadP(nth(3n, f), "files")) ? xatSlHeadP(nth(4n, f), "funcs") : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const mw = (al_truthy(ok) ? nth(2n, f) : null);
    if ((!al_truthy(ok))) {
      return "tools/size_ratchet.sexp: want exactly one (size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...)) form";
    } else if ((!(al_equal(formatSexp(nth(1n, f)), "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))")))) {
      return "tools/size_ratchet.sexp: (caps ...) must stay exactly (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))";
    } else if ((!((xatListLen(mw) === 2n) && al_truthy(xatSlLimitP(nth(1n, mw), -1n))))) {
      return "tools/size_ratchet.sexp: want (max-waivers <non-negative integer>)";
    } else {
      const [e1, fmap, forder] = xatSlParseFiles(tail(nth(3n, f)), new Map(), null);
      const [e2, fnmap, fnorder] = ((e1 === null) ? xatSlParseFuncs(tail(nth(4n, f)), new Map(), null) : [null, null, null]);
      if ((!(e1 === null))) {
        return ("tools/size_ratchet.sexp: " + e1);
      } else if ((!(e2 === null))) {
        return ("tools/size_ratchet.sexp: " + e2);
      } else {
        const m = mapPut(new Map(), "max-waivers", nth(1n, mw));
        const m_2 = mapPut(m, "fmap", fmap);
        const m_3 = mapPut(m_2, "forder", forder);
        const m_4 = mapPut(m_3, "fnmap", fnmap);
        return mapPut(m_4, "fnorder", fnorder);
      }
    }
  }
}

/** Push one violation onto the lint state's error list. */
// local
function xatSlErr(st: unknown, msg: unknown): unknown {
  return mapPut(st, "errs", cons(msg, (st.get("errs") ?? null)));
}

/**
 * Check one definition: waiver accounting, ratcheted keys (max span recorded for the final pass, looked up only in
 * files with funcs entries) and the fn cap.
 */
// local
function xatSlCheckDef(st: unknown, path: unknown, d: unknown, rat: unknown): unknown {
  const scope = al_vec_ref(d, 0n);
  const nm = al_vec_ref(d, 1n);
  const span = al_vec_ref(d, 3n);
  const wr = al_vec_ref(d, 4n);
  const w = (stringp(wr) ? 0n : wr);
  const key = (al_truthy(rat) ? xatSlKey(path, scope, nm) : "");
  const st_2 = ((w === 1n) ? mapPut(st, "waivers", al_wrap(((st.get("waivers") ?? null) + 1n))) : st);
  if (stringp(wr)) {
    return xatSlErr(st_2, (path + ":" + al_str(al_vec_ref(d, 2n)) + " " + scope + " \"" + nm + "\": " + wr));
  } else if ((al_truthy(rat) && (st_2.get("fnmap") ?? null).has(key))) {
    const fs = (st_2.get("fspan") ?? null);
    return mapPut(st_2, "fspan", mapPut(fs, key, ((w === 1n) ? -1n : (fs.has(key) ? xatSlMaxSpan((fs.get(key) ?? null), span) : span))));
  } else if (((span > 150n) && (w === 0n))) {
    return xatSlErr(st_2, (path + ":" + al_str(al_vec_ref(d, 2n)) + " " + scope + " \"" + nm + "\": " + al_str(span) + " LOC exceeds the 150-LOC fn cap (decompose it into named helpers;" + " tools/size_ratchet.sexp admits no new exemptions)"));
  } else {
    return st_2;
  }
}

/** Combine two recorded spans for a duplicated key, keeping the waiver sentinel -1 sticky. */
// local
function xatSlMaxSpan(a: unknown, b: unknown): unknown {
  if ((a < 0n)) {
    return a;
  } else if ((a > b)) {
    return a;
  } else {
    return b;
  }
}

/** Fold xat-sl-check-def over a file's definitions. */
// local
function xatSlCheckDefs(st: unknown, path: unknown, ds: unknown, rat: unknown): unknown {
  if ((ds === null)) {
    return st;
  } else {
    return xatSlCheckDefs(xatSlCheckDef(st, path, head(ds), rat), path, tail(ds), rat);
  }
}

/** Fold one file's facts: record ratcheted file LOC, flag new over-cap files and scan errors, then check definitions. */
// local
function xatSlCheckFile(st: unknown, f: unknown): unknown {
  const path = al_vec_ref(f, 0n);
  const loc = al_vec_ref(f, 1n);
  const cap = xatSlFileCap(path);
  const st_2 = mapPut(st, "nfiles", al_wrap(((st.get("nfiles") ?? null) + 1n)));
  const st_3 = ((st_2.get("fmap") ?? null).has(path) ? mapPut(st_2, "floc", mapPut((st_2.get("floc") ?? null), path, loc)) : ((loc > cap) ? xatSlErr(st_2, (path + ": " + al_str(loc) + " LOC exceeds the " + al_str(cap) + "-LOC file cap (split it; tools/size_ratchet.sexp admits no new exemptions)")) : st_2));
  if ((!(al_vec_ref(f, 2n) === null))) {
    return xatSlErr(st_3, (path + ": size-lint scanner: " + al_vec_ref(f, 2n)));
  } else {
    return xatSlCheckDefs(mapPut(st_3, "ndefs", al_wrap(((st_3.get("ndefs") ?? null) + xatListLen(al_vec_ref(f, 3n))))), path, al_vec_ref(f, 3n), al_bool((st_3.get("fnpaths") ?? null).has(path)));
  }
}

/** Final pass over `(files ...)` entries in ratchet order: stale, now-under-cap, and over-ceiling checks. */
// local
function xatSlFinalFiles(st: unknown, ps: unknown): unknown {
  if ((ps === null)) {
    return st;
  } else {
    const p = head(ps);
    const c = ((st.get("fmap") ?? null).get(p) ?? null);
    const cap = xatSlFileCap(p);
    const fl = (st.get("floc") ?? null);
    const st_2 = ((!fl.has(p)) ? xatSlErr(st, ("stale tools/size_ratchet.sexp (files ...) entry " + p + ": file not found; remove it")) : (((fl.get(p) ?? null) <= cap) ? xatSlErr(st, (p + ": " + al_str((fl.get(p) ?? null)) + " LOC is now within the " + al_str(cap) + "-LOC cap; remove its (files ...) entry from tools/size_ratchet.sexp")) : (((fl.get(p) ?? null) > c) ? xatSlErr(st, (p + ": " + al_str((fl.get(p) ?? null)) + " LOC exceeds its tools/size_ratchet.sexp ceiling " + al_str(c) + " (ceilings only ratchet down)")) : st)));
    return xatSlFinalFiles(st_2, tail(ps));
  }
}

/** Final pass over `(funcs ...)` entries in ratchet order: stale, waived, now-under-cap, and over-ceiling checks. */
// local
function xatSlFinalFuncs(st: unknown, es: unknown): unknown {
  if ((es === null)) {
    return st;
  } else {
    const e = head(es);
    const key = al_vec_ref(e, 0n);
    const txt = al_vec_ref(e, 1n);
    const c = al_vec_ref(e, 2n);
    const fs = (st.get("fspan") ?? null);
    const sp = (fs.has(key) ? (fs.get(key) ?? null) : 0n);
    const st_2 = ((!fs.has(key)) ? xatSlErr(st, ("stale tools/size_ratchet.sexp (funcs ...) entry " + txt + ": definition not found; remove it")) : ((sp < 0n) ? xatSlErr(st, (txt + ": waived definition must not also have a (funcs ...) entry")) : ((sp <= 150n) ? xatSlErr(st, (txt + ": " + al_str(sp) + " LOC is now within the 150-LOC fn cap;" + " remove its (funcs ...) entry from tools/size_ratchet.sexp")) : ((sp > c) ? xatSlErr(st, (txt + ": " + al_str(sp) + " LOC exceeds its tools/size_ratchet.sexp ceiling " + al_str(c) + " (ceilings only ratchet down)")) : st))));
    return xatSlFinalFuncs(st_2, tail(es));
  }
}

/** Fold xat-sl-check-file over the facts list in source order. */
// local
function xatSlCheckFiles(st: unknown, fs: unknown): unknown {
  if ((fs === null)) {
    return st;
  } else {
    return xatSlCheckFiles(xatSlCheckFile(st, head(fs)), tail(fs));
  }
}

/** Insert an `(idx size . src)` item into a list kept in descending size order. */
// local
function xatSlInsDesc(x: unknown, xs: unknown, acc: unknown): unknown {
  if (((xs === null) || (head(tail(x)) >= head(tail(head(xs)))))) {
    return xatRevPrepend(acc, cons(x, xs));
  } else {
    return xatSlInsDesc(x, tail(xs), cons(head(xs), acc));
  }
}

/** Tag each source with its index and byte size, sorted largest first for longest-processing-time packing. */
// local
function xatSlBySize(srcs: unknown, i: unknown, acc: unknown): unknown {
  if ((srcs === null)) {
    return acc;
  } else {
    return xatSlBySize(tail(srcs), al_wrap((i + 1n)), xatSlInsDesc(cons(i, cons(al_len(tail(head(srcs))), head(srcs))), acc, null));
  }
}

/** Add item x to the least-loaded `(load . items)` group (first on ties), rebuilding the group list. */
// local
function xatSlAddMin(gs: unknown, x: unknown): unknown {
  const lo = xatSlMinLoad(gs, head(head(gs)));
  return xatSlAddAt(gs, x, lo, null);
}

/** Return the smallest group load. */
// local
function xatSlMinLoad(gs: unknown, m: unknown): unknown {
  if ((gs === null)) {
    return m;
  } else {
    return xatSlMinLoad(tail(gs), xatSlMin(m, head(head(gs))));
  }
}

/** Put x into the first group whose load equals lo. */
// local
function xatSlAddAt(gs: unknown, x: unknown, lo: unknown, acc: unknown): unknown {
  const g = head(gs);
  if ((head(g) === lo)) {
    return xatRevPrepend(acc, cons(cons(al_wrap((lo + head(tail(x)))), cons(x, tail(g))), tail(gs)));
  } else {
    return xatSlAddAt(tail(gs), x, lo, cons(g, acc));
  }
}

/** Pack size-sorted items greedily into the least-loaded group. */
// local
function xatSlPack(items: unknown, gs: unknown): unknown {
  if ((items === null)) {
    return gs;
  } else {
    return xatSlPack(tail(items), xatSlAddMin(gs, head(items)));
  }
}

/** Pure worker: facts for one packed group as `(idx . facts)` pairs. */
// local
function xatSlGroupFacts(g: unknown): unknown {
  return xatSlGroupFactsLoop(tail(g), null);
}

/** Accumulate `(idx . facts)` for each `(idx size . src)` item of a group. */
// local
function xatSlGroupFactsLoop(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    const x = head(items);
    return xatSlGroupFactsLoop(tail(items), cons(cons(head(x), xatSlFileFacts(tail(tail(x)))), acc));
  }
}

/** Index every `(idx . facts)` pair of every group result into one map. */
// local
function xatSlIndexFacts(rs: unknown, i: unknown, m: unknown): unknown {
  if ((i >= al_len(rs))) {
    return m;
  } else {
    return xatSlIndexFacts(rs, al_wrap((i + 1n)), xatSlIndexPairs(al_vec_ref(rs, i), m));
  }
}

/** Insert a group's `(idx . facts)` pairs into the index map. */
// local
function xatSlIndexPairs(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xatSlIndexPairs(tail(ps), mapPut(m, head(head(ps)), tail(head(ps))));
  }
}

/** Rebuild the facts list in source order from the index map. */
// local
function xatSlFactsInOrder(m: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xatSlFactsInOrder(m, al_wrap((i - 1n)), cons((m.get(i) ?? null), acc));
  }
}

/**
 * Compute per-file facts in parallel: files are packed largest first into 32 byte-balanced groups (pmap-vec splits
 * its input into contiguous chunks, so one group per chunk keeps the critical path near the largest file).
 */
// local
function xatSlFactsPar(srcs: unknown): unknown {
  const n = xatListLen(srcs);
  const gs = xatSlPack(xatSlBySize(srcs, 0n, null), xatSlRepList(cons(0n, null), 32n, null));
  const rs = pmapVec(xatSlGroupFacts, vec(...gs));
  return xatSlFactsInOrder(xatSlIndexFacts(rs, 0n, new Map()), al_wrap((n - 1n)), null);
}

/** Build a list of k copies of x. */
// local
function xatSlRepList(x: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xatSlRepList(x, al_wrap((k - 1n)), cons(x, acc));
  }
}

/** Collect the set of paths that own at least one `(funcs ...)` entry. */
// local
function xatSlFnPaths(es: unknown, m: unknown): unknown {
  if ((es === null)) {
    return m;
  } else {
    return xatSlFnPaths(tail(es), mapPut(m, al_vec_ref(head(es), 3n), true));
  }
}

/**
 * Pure size-lint core over ratchet text and `(path . text)` sources: returns the final state map whose "errs" holds
 * every violation in order (empty when the tree conforms), or a ratchet schema error string.
 */
export function xatSlCheck(rtxt: unknown, srcs: unknown): unknown {
  const st0 = xatSlParseRatchet(rtxt);
  if (stringp(st0)) {
    return st0;
  } else {
    const st = mapPut(mapPut(mapPut(st0, "errs", null), "floc", new Map()), "fspan", new Map());
    const st_2 = mapPut(mapPut(mapPut(st, "waivers", 0n), "nfiles", 0n), "ndefs", 0n);
    const st_3 = mapPut(st_2, "fnpaths", xatSlFnPaths((st_2.get("fnorder") ?? null), new Map()));
    const st_4 = xatSlCheckFiles(st_3, xatSlFactsPar(srcs));
    const st_5 = xatSlFinalFiles(st_4, (st_4.get("forder") ?? null));
    const st_6 = xatSlFinalFuncs(st_5, (st_5.get("fnorder") ?? null));
    const st_7 = (
      ((st_6.get("waivers") ?? null) > (st_6.get("max-waivers") ?? null))
        ? xatSlErr(st_6, (al_str((st_6.get("waivers") ?? null)) + " `;; lint:allow-long-fn` waivers exceed (max-waivers " + al_str((st_6.get("max-waivers") ?? null)) + ") in tools/size_ratchet.sexp"))
        : st_6
    );
    return mapPut(st_7, "errs", reverse((st_7.get("errs") ?? null)));
  }
}

/** Return the violation list of a lint result (a schema error string becomes a one-element list). */
export function xatSlErrs(res: unknown): unknown {
  if (stringp(res)) {
    return [res];
  } else {
    return (res.get("errs") ?? null);
  }
}

/** Take at most k leading elements of a list. */
// local
function xatSlTake(xs: unknown, k: unknown, acc: unknown): unknown {
  if (((xs === null) || (k <= 0n))) {
    return reverse(acc);
  } else {
    return xatSlTake(tail(xs), al_wrap((k - 1n)), cons(head(xs), acc));
  }
}

/** Report whether a path names a generated compiler source exempt from the size policy. */
// local
function xatSlGeneratedP(p: unknown): unknown {
  return (al_equal(p, "src/xa_compiler_all.aln") ? true : xatStartswith(p, "src/xa_air_rt_x64_tmpl_"));
}

/** Split entries into `prefix/name` `.aln` files (minus generated ones) and visible subdirectories that are not symlinks. */
// local
/** @caps !fs-ro */
function xatSlLs(dir: unknown, prefix: unknown, ents: unknown, files: unknown, dirs: unknown): unknown {
  if ((ents === null)) {
    return [files, dirs];
  } else {
    const e = head(ents);
    const st = (al_truthy(xatStartswith(e, ".")) ? null : sysStat(xatPathJoin(dir, e)));
    if ((st === null)) {
      return xatSlLs(dir, prefix, tail(ents), files, dirs);
    } else if (al_truthy(nth(3n, st))) {
      return xatSlLs(dir, prefix, tail(ents), files, (al_truthy(nth(3n, sysLstat(xatPathJoin(dir, e)))) ? cons(e, dirs) : dirs));
    } else if ((al_truthy(xatEndswith(e, ".aln")) && (!(al_truthy(xatSlGeneratedP((prefix + e))))))) {
      return xatSlLs(dir, prefix, tail(ents), cons((prefix + e), files), dirs);
    } else {
      return xatSlLs(dir, prefix, tail(ents), files, dirs);
    }
  }
}

/** Prefix each name with `pfx`. */
// local
function xatSlPrefixAll(pfx: unknown, names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xatSlPrefixAll(pfx, tail(names), cons((pfx + head(names)), acc));
  }
}

/** Collect `.aln` files of each pending repo-relative directory, recursing into every subdirectory when deep. */
// local
/** @caps !fs-ro */
function xatSlWalk(root: unknown, pend: unknown, deep: unknown, acc: unknown): unknown {
  const abs_2 = ((pend === null) ? "" : xatPathJoin(root, head(pend)));
  if ((pend === null)) {
    return acc;
  } else if ((!al_truthy(xatStatExists(abs_2)))) {
    return xatSlWalk(root, tail(pend), deep, acc);
  } else {
    const [fs, ds] = xatSlLs(abs_2, (head(pend) + "/"), sysReaddir(abs_2), null, null);
    return xatSlWalk(root, xatAppendList((al_truthy(deep) ? xatSlPrefixAll((head(pend) + "/"), ds, null) : null), tail(pend)), deep, xatAppendList(fs, acc));
  }
}

/** Discover every policy-scoped hand-written `.aln` file (src/ *.aln, tools/ ** and lib/ ** at any depth), sorted. */
/** @caps !fs-ro */
export function xatSlDiscover(root: unknown): unknown {
  return xatSortStrs(xatAppendList(xatSlWalk(root, ["src"], null, null), xatSlWalk(root, ["tools", "lib"], true, null)));
}

/** Read each repo-relative path into a `(path . text)` pair, preserving order. */
// local
/** @caps !fs-ro */
function xatSlReadAll(root: unknown, rels: unknown, acc: unknown): unknown {
  if ((rels === null)) {
    return reverse(acc);
  } else {
    return xatSlReadAll(root, tail(rels), cons(cons(head(rels), readFile(xatPathJoin(root, head(rels)))), acc));
  }
}

/**
 * Phase 0 size ratchet lint (docs/REFACTORING-PLAN.md sections 2.1 and 2.2): nil when every policy-scoped file and
 * definition conforms to tools/size_ratchet.sexp, else a summary; a missing ratchet fails closed if a Makefile exists.
 */
/** @caps !fs-ro */
export function xatPhase0SizeLint(root: unknown): unknown {
  const rp = xatPathJoin(root, "tools/size_ratchet.sexp");
  if ((!al_truthy(xatStatExists(rp)))) {
    if (al_truthy(xatStatExists(xatPathJoin(root, "Makefile")))) {
      return (rp + " is missing from a checkout (fail closed)");
    } else {
      return null;
    }
  } else {
    const errs = xatSlErrs(xatSlCheck(readFile(rp), xatSlReadAll(root, xatSlDiscover(root), null)));
    if ((errs === null)) {
      return null;
    } else {
      return (al_str(xatListLen(errs)) + " violation(s): " + stringJoin(xatSlTake(errs, 8n, null), "; ") + ((xatListLen(errs) > 8n) ? "; ..." : ""));
    }
  }
}

/** Strip an optional `src/` prefix and `.aln` suffix from a module path, yielding its bare `xa_*` stem. */
// local
function xatMsStem(p: unknown): unknown {
  const a = (al_truthy(xatStartswith(p, "src/")) ? al_sub(p, 4n, al_len(p)) : p);
  if (al_truthy(xatEndswith(a, ".aln"))) {
    return al_sub(a, 0n, al_wrap((al_len(a) - 4n)));
  } else {
    return a;
  }
}

/** Map module paths to stems, adding an `xa_` prefix to bare Makefile names. */
// local
function xatMsStems(ps: unknown, pfx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xatMsStems(tail(ps), pfx, (al_equal(head(ps), "") ? acc : cons((pfx + xatMsStem(head(ps))), acc)));
  }
}

/** Return the index of the first ASCII whitespace byte (space, tab, LF, VT, FF, CR) in s[i, n), or n. */
// local
function xatMsWordEnd(s: unknown, i: unknown, n: unknown): unknown {
  if (((i >= n) || (al_at(s, i) === 32n) || ((al_at(s, i) >= 9n) && (al_at(s, i) <= 13n)))) {
    return i;
  } else {
    return xatMsWordEnd(s, al_wrap((i + 1n)), n);
  }
}

/** Split s[i, n) on runs of ASCII whitespace into non-empty words. */
// local
function xatMsWords(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  const e = xatMsWordEnd(s, i, n);
  if ((i >= n)) {
    return reverse(acc);
  } else if ((e === i)) {
    return xatMsWords(s, al_wrap((i + 1n)), n, acc);
  } else {
    return xatMsWords(s, e, n, cons(al_sub(s, i, e), acc));
  }
}

/** Extract the ordered `COMPILER_MODULES` stems from the Makefile's single-line `$(addprefix src/xa_,...)`, or nil. */
// local
function xatMsMakefileMods(txt: unknown): unknown {
  const pat = "\nCOMPILER_MODULES := $(addprefix src/xa_,";
  const p = stringFind(txt, pat, 0n);
  if ((p < 0n)) {
    return null;
  } else {
    const st = al_wrap((p + al_len(pat)));
    const en = bytesFindByte(txt, st, 41n);
    const nl = bytesFindByte(txt, st, 10n);
    if (((en < 0n) || ((nl >= 0n) && (nl < en)))) {
      return null;
    } else {
      return xatMsStems(xatMsWords(txt, st, en, null), "xa_", null);
    }
  }
}

/** Return the module stems of the first top-level definition named name among a text's scanned defs, or nil. */
// local
function xatMsDefModsIn(txt: unknown, defs: unknown, name: unknown): unknown {
  if ((defs === null)) {
    return null;
  } else if ((!(al_equal(al_vec_ref(head(defs), 0n), "top") && al_equal(al_vec_ref(head(defs), 1n), name)))) {
    return xatMsDefModsIn(txt, tail(defs), name);
  } else {
    const r = xaStdParseLispTry(al_sub(txt, al_vec_ref(head(defs), 2n), al_vec_ref(head(defs), 3n)));
    if (al_eq(al_vec_ref(r, 0n), sym("ok"))) {
      return xatMsStems(reverse(xatCollectStrs(head(al_vec_ref(r, 1n)), null)), "", null);
    } else {
      return null;
    }
  }
}

/**
 * Return the ordered module stems listed by the top-level `(def name ...)` in a source text (any line, head case or
 * spacing, via the size lint's scanner), or nil when absent.
 */
// local
function xatMsDefMods(txt: unknown, name: unknown): unknown {
  const [defs, err] = xatSlScanDefs(txt);
  if ((err === null)) {
    return xatMsDefModsIn(txt, defs, name);
  } else {
    return null;
  }
}

/** Describe the first ordered difference between two module lists, or nil when equal. */
// local
function xatMsDiff(a: unknown, b: unknown, k: unknown): unknown {
  if (((a === null) && (b === null))) {
    return null;
  } else if ((a === null)) {
    return ("extra module " + head(b) + " at position " + al_str(k));
  } else if ((b === null)) {
    return ("missing module " + head(a) + " at position " + al_str(k));
  } else if (al_equal(head(a), head(b))) {
    return xatMsDiff(tail(a), tail(b), al_wrap((k + 1n)));
  } else {
    return ("position " + al_str(k) + ": Makefile has " + head(a) + " but found " + head(b));
  }
}

/** Check each `(rel-path . def-name)` list source against the Makefile order, returning the first mismatch. */
// local
/** @caps !fs-ro */
function xatMsCheckAll(root: unknown, want: unknown, srcs: unknown): unknown {
  if ((srcs === null)) {
    return null;
  } else {
    const rel = head(head(srcs));
    const p = xatPathJoin(root, rel);
    const got = (al_truthy(xatStatExists(p)) ? xatMsDefMods(readFile(p), tail(head(srcs))) : null);
    const d = ((got === null) ? "list not found" : xatMsDiff(want, got, 0n));
    if ((d === null)) {
      return xatMsCheckAll(root, want, tail(srcs));
    } else {
      return (rel + " (" + tail(head(srcs)) + "): " + d);
    }
  }
}

/** Extract the substring of `txt` for `(routine "<rname>" ...` up to the next `(routine "` or EOF. */
// local
function xatR2RoutineSlice(txt: unknown, rname: unknown): unknown {
  const needle = ("(routine \"" + (rname + "\""));
  const s = stringFind(txt, needle, 0n);
  if ((s < 0n)) {
    return "";
  } else {
    const e = stringFind(txt, "(routine \"", al_wrap((s + al_len(needle))));
    if ((e < 0n)) {
      return al_sub(txt, s, al_len(txt));
    } else {
      return al_sub(txt, s, e);
    }
  }
}

/** Parse a non-negative decimal integer starting at index `i` in `s`, returning `(val . next-i)` or `nil`. */
// local
function xatR2ParseNat(s: unknown, i: unknown, acc: unknown, any: unknown): unknown {
  if ((i >= al_len(s))) {
    if (al_truthy(any)) {
      return cons(acc, i);
    } else {
      return null;
    }
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xatR2ParseNat(s, al_wrap((i + 1n)), al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))), true);
    } else if (al_truthy(any)) {
      return cons(acc, i);
    } else {
      return null;
    }
  }
}

/** Scan all `(+ tc <N>)` raw offsets in `txt` and fail if any 8-byte access overlaps TC+73728..73759. */
// local
function xatR2ScanRawTcOffs(rel: unknown, txt: unknown, pos: unknown): unknown {
  const hit = stringFind(txt, "(+ tc ", pos);
  if ((hit < 0n)) {
    return null;
  } else {
    const p0 = al_wrap((hit + 6n));
    const pr = xatR2ParseNat(txt, p0, 0n, null);
    if (((!(pr === null)) && (head(pr) >= 73721n) && (head(pr) <= 73759n))) {
      return (rel + ": raw (+ tc " + (al_str(head(pr)) + ") overlaps TC+73728..73759 (ext-bytes slots)"));
    } else {
      return xatR2ScanRawTcOffs(rel, txt, p0);
    }
  }
}

/** Check one file for stale pre-R2 bitmasks and (optionally) forbidden raw `(+ tc N)` overlaps. */
// local
/** @caps !fs-ro */
function xatR2Kind64CheckFile(root: unknown, rel: unknown, chkTc: unknown): unknown {
  const p = xatPathJoin(root, rel);
  const txt = (al_truthy(xatStatExists(p)) ? readFile(p) : "");
  if ((al_len(txt) === 0n)) {
    return null;
  } else if (al_truthy(xatContains(txt, "38305832"))) {
    return (rel + ": stale one-slot bitmask 38305832 (missing kind 64 -> 38306088)");
  } else if (al_truthy(xatContains(txt, "577282104"))) {
    return (rel + ": stale ptr-bearing bitmask 577282104 (missing kind 64 -> 577282360)");
  } else if (al_truthy(xatContains(txt, "577282106"))) {
    return (rel + ": stale freeze bitmask 577282106 (missing kind 64 -> 577282362)");
  } else if (al_truthy(chkTc)) {
    return xatR2ScanRawTcOffs(rel, txt, 0n);
  } else {
    return null;
  }
}

/** Verify each `(rel rname token)` entry contains `token` inside that specific routine's body. */
// local
/** @caps !fs-ro */
function xatR2CheckRoutines(root: unknown, specs: unknown): unknown {
  if ((specs === null)) {
    return null;
  } else {
    const sp = head(specs);
    const rel = nth(0n, sp);
    const rname = nth(1n, sp);
    const tok = nth(2n, sp);
    const p = xatPathJoin(root, rel);
    const txt = (al_truthy(xatStatExists(p)) ? readFile(p) : "");
    if ((al_len(txt) === 0n)) {
      return xatR2CheckRoutines(root, tail(specs));
    } else {
      const body = xatR2RoutineSlice(txt, rname);
      if ((al_len(body) === 0n)) {
        return (rel + ": missing expected R2 scanner routine " + rname);
      } else if ((!(al_truthy(xatContains(body, tok))))) {
        return (rel + ": routine " + (rname + (" missing kind-64 marker " + tok)));
      } else {
        return xatR2CheckRoutines(root, tail(specs));
      }
    }
  }
}

/** Scan the R2 kind-64 inventory files and return the first violation, or nil. */
// local
/** @caps !fs-ro */
function xatR2Kind64Loop(root: unknown, files: unknown, chkTc: unknown): unknown {
  if ((files === null)) {
    return null;
  } else {
    const e = xatR2Kind64CheckFile(root, head(files), chkTc);
    if ((e === null)) {
      return xatR2Kind64Loop(root, tail(files), chkTc);
    } else {
      return e;
    }
  }
}

/** Verify TC+73728..73759 named slots exist in src/xa_air.aln and no other TC slot or raw (+ tc N) overlaps them. */
// local
/** @caps !fs-ro */
function xatR2TcOverlapCheck(root: unknown): unknown {
  const airP = xatPathJoin(root, "src/xa_air.aln");
  const airS = (al_truthy(xatStatExists(airP)) ? readFile(airP) : "");
  if ((al_len(airS) === 0n)) {
    return null;
  } else if ((!(al_truthy(xatContains(airS, "\"ext-bytes-owner-id\"")) &&
    al_truthy(xatContains(airS, "(73728 nil)")) &&
    al_truthy(xatContains(airS, "\"ext-bytes-tab-ptr\"")) &&
    al_truthy(xatContains(airS, "(73736 nil)")) &&
    al_truthy(xatContains(airS, "\"ext-bytes-tab-cap\"")) &&
    al_truthy(xatContains(airS, "(73744 nil)")) &&
    al_truthy(xatContains(airS, "\"ext-bytes-live-cnt\"")) &&
    al_truthy(xatContains(airS, "(73752 nil)"))))) {
    return "src/xa_air.aln: missing ext-bytes TC+73728..73759 named slot definitions";
  } else {
    return xatR2Kind64Loop(root, [
      "src/xa_acr_runtime_core.aln",
      "src/xa_acr_runtime.aln",
      "src/xa_acr_par.aln",
      "src/xa_air_rt_core.aln",
      "src/xa_air_rt_w1_sys_gc.aln",
      "src/xa_air_rt_w1_sys_gc_b.aln",
      "src/xa_air_rt_w2_par.aln",
      "src/xa_air_rt_w2_par_lock.aln",
      "src/xa_air_rt_w2_par_pool.aln",
      "src/xa_air_rt_w2_par_tcp.aln",
      "src/xa_air_rt_w2_sb.aln",
      "src/xa_air_rt_w2_sb_iso.aln",
      "src/xa_air_rt_w1_data_hamt_a.aln",
      "src/xa_air_rt_w1_data_poly.aln"
    ], true);
  }
}

/** Combined Phase 0 R2 lint returning nil on success or an error message. */
/** @caps !fs-ro */
export function xatPhase0R2Lint(root: unknown): unknown {
  const rerr = xatR2CheckRoutines(root, [
    ["src/xa_air_rt_core.aln", "rt_gc_scan_obj", "38306088"],
    ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_2gen", "(== sub 64)"],
    ["src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_evac_slots", "(== sub 64)"],
    ["src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_remset_ptr_obj_p", "(== sub 64)"],
    ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_minor", "(== sub 64)"],
    ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_freeze_copy_nolock", "577282362"],
    ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_fwd_obj", "38306088"],
    ["src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_fields", "(== sub 64)"],
    ["src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_reloc_range", "(== sub 64)"],
    ["src/xa_air_rt_w2_sb_iso.aln", "rt_w2s_jev_rec", "(== sub 64)"],
    ["src/xa_air_rt_w2_sb.aln", "rt_w2s_iso_enc_val", "(== sub 64)"],
    ["src/xa_air_rt_w1_data_siv.aln", "rt_ext_bytes_prescan_no_host_chk", "(== sub 64)"]
  ]);
  if ((rerr === null)) {
    return xatR2TcOverlapCheck(root);
  } else {
    return rerr;
  }
}

/**
 * True when non-comment line txt[pos..end) contains a bare (non-`$(...)`/`${...}`) occurrence of `var-name`.
 * Only lines whose first non-whitespace byte is `#` are treated as comments, so mid-line `\#$(eval ...)` is scanned.
 */
// local
function xatMsLineAssignsVarP(txt: unknown, varName: unknown, pos: unknown, end: unknown): unknown {
  const i = xatMsSkipHws(txt, pos, end);
  if (((i >= end) || (al_at(txt, i) === 35n))) {
    return null;
  } else {
    const line = al_sub(txt, i, end);
    return xatMsLineBareVarP(line, varName, al_len(varName), 0n, al_len(line));
  }
}

/** Count consecutive backslashes immediately before index `j` in `txt` (for Make `\` line-continuation detection). */
// local
function xatMsTrailingBs(txt: unknown, j: unknown, acc: unknown): unknown {
  if (((j >= 0n) && (al_at(txt, j) === 92n))) {
    return xatMsTrailingBs(txt, al_wrap((j - 1n)), al_wrap((acc + 1n)));
  } else {
    return acc;
  }
}

/** True when the line immediately preceding newline index `p` in `padded` ends with an odd count of backslashes. */
// local
function xatMsPrevLineContinuedP(padded: unknown, p: unknown): unknown {
  if ((p <= 0n)) {
    return null;
  } else {
    const j0 = al_wrap((p - 1n));
    const j = (((j0 >= 0n) && (al_at(padded, j0) === 13n)) ? al_wrap((j0 - 1n)) : j0);
    return al_bool(((xatMsTrailingBs(padded, j, 0n) & 1n) === 1n));
  }
}

/** Scan `line` from `i` for a whole-word occurrence of `var-name` not immediately preceded by `$(` or `${`. */
// local
function xatMsLineBareVarP(line: unknown, varName: unknown, vlen: unknown, i: unknown, n: unknown): unknown {
  const hit = stringFind(line, varName, i);
  if ((hit < 0n)) {
    return null;
  } else {
    const after = al_wrap((hit + vlen));
    const prevOk = (
      al_bool((hit === 0n)) ||
      al_bool((!(al_truthy(xatMsIdentByteP(al_at(line, al_wrap((hit - 1n))))))))
    );
    const nextOk = (al_bool((after >= n)) || al_bool((!(al_truthy(xatMsIdentByteP(al_at(line, after)))))));
    const isRef = (
      al_bool((hit >= 2n)) &&
      (
        al_bool((al_at(line, al_wrap((hit - 2n))) === 36n)) &&
        (
          al_bool((al_at(line, al_wrap((hit - 1n))) === 40n)) ||
          al_bool((al_at(line, al_wrap((hit - 1n))) === 123n))
        )
      )
    );
    if ((al_truthy(prevOk) && al_truthy(nextOk) && (!al_truthy(isRef)))) {
      return true;
    } else {
      return xatMsLineBareVarP(line, varName, vlen, al_wrap((hit + 1n)), n);
    }
  }
}

/** True when byte `c` is an ASCII identifier character (`A-Z`, `a-z`, `0-9`, `_`). */
// local
function xatMsIdentByteP(c: unknown): unknown {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    (
      (al_bool((c >= 97n)) && al_bool((c <= 122n))) ||
      ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_bool((c === 95n)))
    )
  );
}

/** Count non-comment Makefile lines containing a bare (non-`$(...)`) occurrence of `var-name` (catches `override`, `!=`, `+=`, `\#$(eval ...)`, etc.). */
// local
function xatMsCountVarAssigns(txt: unknown, varName: unknown, pos: unknown, n: unknown, acc: unknown): unknown {
  if ((pos >= n)) {
    return acc;
  } else {
    const nl = bytesFindByte(txt, pos, 10n);
    const end = ((nl < 0n) ? n : nl);
    const hit = xatMsLineAssignsVarP(txt, varName, pos, end);
    return xatMsCountVarAssigns(txt, varName, al_wrap((end + 1n)), n, (al_truthy(hit) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Skip leading spaces and tabs in txt[i..end). */
// local
function xatMsSkipHws(txt: unknown, i: unknown, end: unknown): unknown {
  if (((i < end) && ((al_at(txt, i) === 32n) || (al_at(txt, i) === 9n)))) {
    return xatMsSkipHws(txt, al_wrap((i + 1n)), end);
  } else {
    return i;
  }
}

/**
 * Extract the ordered `COMPILER_SELFTEST_MODULES` relative paths from the Makefile's unique single-line
 * `$(addprefix tests/compiler/selftest/xa_,...)`, or nil on missing/duplicate/continued/malformed assignments.
 */
// local
function xatMsMakefileSelftestMods(txt: unknown): unknown {
  if ((!(xatMsCountVarAssigns(txt, "COMPILER_SELFTEST_MODULES", 0n, al_len(txt), 0n) === 1n))) {
    return null;
  } else {
    const padded = ("\n" + txt);
    const pat = "\nCOMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,";
    const p = stringFind(padded, pat, 0n);
    if (((p < 0n) || al_truthy(xatMsPrevLineContinuedP(padded, p)))) {
      return null;
    } else {
      const st = al_wrap((p + al_len(pat)));
      const en = bytesFindByte(padded, st, 41n);
      const nl = bytesFindByte(padded, st, 10n);
      const rawEnd = ((nl < 0n) ? al_len(padded) : nl);
      const lineEnd = (
        ((nl >= 0n) && (rawEnd > st) && (al_at(padded, al_wrap((rawEnd - 1n))) === 13n))
          ? al_wrap((rawEnd - 1n))
          : rawEnd
      );
      const trail = ((en < 0n) ? lineEnd : xatMsSkipHws(padded, al_wrap((en + 1n)), lineEnd));
      if (((en < 0n) || (en >= lineEnd) || ((trail < lineEnd) && (!(al_at(padded, trail) === 35n))))) {
        return null;
      } else {
        return xatMsPrefixWords(xatMsWords(padded, st, en, null), "tests/compiler/selftest/xa_", null);
      }
    }
  }
}

/** Prepend prefix to each word in xs, returning the resulting list in order. */
// local
function xatMsPrefixWords(xs: unknown, pfx: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xatMsPrefixWords(tail(xs), pfx, cons((pfx + head(xs)), acc));
  }
}

/** Keep only strings in xs that begin with prefix pfx, preserving order. */
// local
function xatMsFilterPrefix(xs: unknown, pfx: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const s = head(xs);
    return xatMsFilterPrefix(tail(xs), pfx, (al_truthy(xatStartswith(s, pfx)) ? cons(s, acc) : acc));
  }
}

/** Extract ordered selftest module paths from the first definition matching scope and name in defs, or nil. */
// local
function xatMsSelftestModsIn(txt: unknown, defs: unknown, scope: unknown, name: unknown): unknown {
  if ((defs === null)) {
    return null;
  } else if ((!(al_equal(al_vec_ref(head(defs), 0n), scope) && al_equal(al_vec_ref(head(defs), 1n), name)))) {
    return xatMsSelftestModsIn(txt, tail(defs), scope, name);
  } else {
    const r = xaStdParseLispTry(al_sub(txt, al_vec_ref(head(defs), 2n), al_vec_ref(head(defs), 3n)));
    if (al_eq(al_vec_ref(r, 0n), sym("ok"))) {
      return xatMsFilterPrefix(reverse(xatCollectStrs(head(al_vec_ref(r, 1n)), null)), "tests/compiler/selftest/", null);
    } else {
      return null;
    }
  }
}

/** Return ordered selftest module paths from `(def name ...)` at `scope` in source text `txt`, or nil. */
// local
function xatMsDefSelftestMods(txt: unknown, scope: unknown, name: unknown): unknown {
  const [defs, err] = xatSlScanDefs(txt);
  if ((err === null)) {
    return xatMsSelftestModsIn(txt, defs, scope, name);
  } else {
    return null;
  }
}

/** Verify every selftest module path in `paths` exists on disk under `root`, returning the first missing error or nil. */
// local
/** @caps !fs-ro */
function xatMsSelftestCheckFiles(root: unknown, paths: unknown): unknown {
  if ((paths === null)) {
    return null;
  } else if ((!(al_truthy(xatStatExists(xatPathJoin(root, head(paths))))))) {
    return ("COMPILER_SELFTEST_MODULES: missing file " + head(paths));
  } else {
    return xatMsSelftestCheckFiles(root, tail(paths));
  }
}

/** Check each `(rel-path scope def-name)` selftest list against Makefile order, returning the first mismatch. */
// local
/** @caps !fs-ro */
function xatMsSelftestCheckAll(root: unknown, want: unknown, srcs: unknown): unknown {
  if ((srcs === null)) {
    return null;
  } else {
    const sp = head(srcs);
    const rel = nth(0n, sp);
    const scope = nth(1n, sp);
    const dname = nth(2n, sp);
    const p = xatPathJoin(root, rel);
    const got = (al_truthy(xatStatExists(p)) ? xatMsDefSelftestMods(readFile(p), scope, dname) : null);
    const d = ((got === null) ? "list not found" : xatMsDiff(want, got, 0n));
    if ((d === null)) {
      return xatMsSelftestCheckAll(root, want, tail(srcs));
    } else {
      return (rel + " (" + dname + "): " + d);
    }
  }
}

/** Verify Makefile COMPILER_SELFTEST_MODULES exists on disk and matches all hardcoded copies in exact order. */
// local
/** @caps !fs-ro */
function xatPhase0SelftestModlistSync(root: unknown, mkTxt: unknown): unknown {
  const want = xatMsMakefileSelftestMods(mkTxt);
  if ((want === null)) {
    return "Makefile: single-line COMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,...) not found";
  } else {
    const fErr = xatMsSelftestCheckFiles(root, want);
    if ((!(fErr === null))) {
      return fErr;
    } else {
      return xatMsSelftestCheckAll(root, want, [
        ["lib/testkit.aln", "(mod \"testkit\")", "selftest-inputs"],
        ["tools/xa_run_tests.aln", "top", "xrt-compiler-selftest-modules"],
        ["tools/self_test/xa_st_phases18plus.aln", "top", "xat-rg-selftest-modules"]
      ]);
    }
  }
}

/**
 * Phase 0 module-list parity (docs/REFACTORING-PLAN.md section 3.1): Makefile COMPILER_MODULES and
 * COMPILER_SELFTEST_MODULES must equal, in order, every hardcoded copy; fails closed if Makefile is absent.
 */
/** @caps !fs-ro */
export function xatPhase0ModlistSync(root: unknown): unknown {
  const mk = xatPathJoin(root, "Makefile");
  if ((!al_truthy(xatStatExists(mk)))) {
    return "Makefile: missing (cannot verify COMPILER_MODULES and COMPILER_SELFTEST_MODULES)";
  } else {
    const mkTxt = readFile(mk);
    const want = xatMsMakefileMods(mkTxt);
    const self = ((want === null) ? null : xatMsDiff(want, xatCompilerModules(), 0n));
    if ((want === null)) {
      return "Makefile: single-line COMPILER_MODULES := $(addprefix src/xa_,...) not found";
    } else if ((!(self === null))) {
      return ("tools/xa_self_test.aln (xat-compiler-modules): " + self);
    } else {
      const cErr = xatMsCheckAll(root, want, [
        cons("tools/xa_cli.aln", "xac-compiler-modules"),
        cons("tools/xa_run_tests.aln", "xrt-compiler-modules"),
        cons("tests/run_air_m5b_selftest.aln", "compiler-module-paths"),
        cons("tests/run_alien_s_num_selftest.aln", "compiler-modules")
      ]);
      if ((!(cErr === null))) {
        return cErr;
      } else {
        return xatPhase0SelftestModlistSync(root, mkTxt);
      }
    }
  }
}

/**
 * Wave-T18 Stage-0 source guard: compiler modules may not use record or type patterns, the four optional binding
 * forms, `pack-dyn` or a borrow type (exact symbols, so `&rest` / `&open` never trip it). Returns nil or a message.
 */
/** @caps !fs-ro */
export function xatPhase0T18Selfcheck(root: unknown): unknown {
  if ((!(al_truthy(xatStatExists(xatPathJoin(root, "Makefile")))))) {
    return null;
  } else {
    return xatT18ModsLoop(root, xatCompilerModules());
  }
}

/** Scans each compiler module in turn for a Wave-T18 form. */
// local
/** @caps !fs-ro */
function xatT18ModsLoop(root: unknown, mods: unknown): unknown {
  if ((mods === null)) {
    return null;
  } else {
    const rel = ("src/" + head(mods) + ".aln");
    const hit = xatT18Scan(xaStdParseLisp(readFile(xatPathJoin(root, rel))), 0n);
    if ((hit === null)) {
      return xatT18ModsLoop(root, tail(mods));
    } else {
      return (rel + ": " + hit);
    }
  }
}

/** True for a symbol spelling one of the Wave-T18 forms or borrow types a compiler module may not use. */
// local
function xatT18BadSymP(s: string): boolean {
  return xatMemberStrP(s, [
    "if-some",
    "when-some",
    "if-match",
    "when-match",
    "pack-dyn",
    "&vec",
    "&map",
    "&record",
    "&strbuf",
    "&i64-vec",
    "&f64-vec",
    "&f32-vec",
    "&i32-vec",
    "&u8-vec"
  ]);
}

/** True when `s` is `equal` to an element of `xs`. */
// local
function xatMemberStrP(s: string, xs: readonly string[]): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xatMemberStrP(s, tail(xs));
  }
}

/** Lowercased head name of a list form, or "". */
// local
function xatT18Head(x: unknown): unknown {
  if ((pairp(x) && symbolp(head(x)) && (!(head(x) === null)))) {
    return stringDowncase(al_str(head(x)));
  } else {
    return "";
  }
}

/** True when a `match` clause list holds a record or type pattern at any depth of a clause pattern. */
// local
function xatT18ClsRichP(cls: unknown): unknown {
  if ((pairp(cls) === null)) {
    return null;
  } else if ((pairp(head(cls)) && al_truthy(xatT18PatRichP([head(head(cls))])))) {
    return true;
  } else {
    return xatT18ClsRichP(tail(cls));
  }
}

/** Explicit-stack scan of patterns for a `record` or `:` head (quoted data skipped). */
// local
function xatT18PatRichP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xatT18PatRichP(tail(stk));
  } else if (al_truthy(xatMemberStrP(xatT18Head(head(stk)), ["record", ":"]))) {
    return true;
  } else if (al_truthy(xatMemberStrP(xatT18Head(head(stk)), ["quote", "__xa_vec_lit"]))) {
    return xatT18PatRichP(tail(stk));
  } else {
    return xatT18PatRichP(xatT18Push(tail(head(stk)), tail(stk)));
  }
}

/** Pushes the elements of a (possibly dotted) list. */
// local
function xatT18Push(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xatT18Push(tail(xs), cons(head(xs), stk));
  } else if ((xs === null)) {
    return stk;
  } else {
    return cons(xs, stk);
  }
}

/** Explicit-stack scan of forms: a banned symbol anywhere outside quoted data, or a rich `match` clause pattern. */
// local
function xatT18Scan(stk: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (symbolp(head(stk))) {
    if (((!(head(stk) === null)) && al_truthy(xatT18BadSymP(stringDowncase(al_str(head(stk))))))) {
      return ("Wave-T18 form " + al_str(head(stk)) + " is not allowed in a Stage-0 compiler module");
    } else {
      return xatT18Scan(tail(stk), n);
    }
  } else if ((pairp(head(stk)) === null)) {
    return xatT18Scan(tail(stk), n);
  } else if (al_truthy(xatMemberStrP(xatT18Head(head(stk)), ["quote", "__xa_vec_lit"]))) {
    return xatT18Scan(tail(stk), n);
  } else if ((al_equal(xatT18Head(head(stk)), "match") &&
    pairp(tail(head(stk))) &&
    al_truthy(xatT18ClsRichP(tail(tail(head(stk))))))) {
    return "a record or type pattern is not allowed in a Stage-0 compiler module";
  } else {
    return xatT18Scan(xatT18Push(head(stk), tail(stk)), (n + 1n));
  }
}

/** Build size-ratchet text with the fixed caps, a waiver budget, and raw `(files ...)` / `(funcs ...)` entry text. */
// local
function xatSlRt(maxw: unknown, files: unknown, funcs: unknown): unknown {
  return ("(size-ratchet\n  (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))\n  (max-waivers " + al_str(maxw) + ")\n  (files" + files + ")\n  (funcs" + funcs + "))\n");
}

/** Repeat a string k times. */
// local
function xatSlRep(s: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return stringJoin(acc, "");
  } else {
    return xatSlRep(s, al_wrap((k - 1n)), cons(s, acc));
  }
}

/** Build an n-line (n >= 2) `(head name () ...)` definition ending in a newline, as a lint fixture. */
// local
function xatSlFakeFn(head_2: unknown, name: unknown, n: unknown): unknown {
  return ("(" + head_2 + " " + name + " ()\n" + xatSlRep("  1\n", al_wrap((n - 2n)), null) + "  0)\n");
}

/** Report whether any string in xs contains needle. */
// local
function xatSlAnyHas(xs: unknown, needle: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xatContains(head(xs), needle))) {
    return true;
  } else {
    return xatSlAnyHas(tail(xs), needle);
  }
}

/** Run one lint fixture: a nil needle demands zero violations, otherwise some violation must contain needle. */
// local
function xatSlExpect(label: unknown, rtxt: unknown, srcs: unknown, needle: unknown): unknown {
  const errs = xatSlErrs(xatSlCheck(rtxt, srcs));
  if ((needle === null)) {
    if ((errs === null)) {
      return null;
    } else {
      return (label + ": unexpected violation: " + head(errs));
    }
  } else if (al_truthy(xatSlAnyHas(errs, needle))) {
    return null;
  } else {
    return (label + ": expected a violation containing '" + needle + "', got " + ((errs === null) ? "none" : head(errs)));
  }
}

/** Ratchet schema fixtures: modified caps, unknown forms, duplicates, non-canonical paths, bad limits and scopes. */
// local
function xatSlSelfcheckSchema(): unknown {
  const ok = [cons("src/a.aln", "(def a () 1)\n")];
  const caps = "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))";
  return xatFirstErr(
    [
      xatSlExpect("schema-clean", xatSlRt(0n, "", ""), ok, null),
      xatSlExpect("caps-modified", "(size-ratchet (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 200)) (max-waivers 0) (files) (funcs))", ok, "(caps ...) must stay"),
      xatSlExpect("unknown-form", ("(size-ratchet " + caps + " (max-waivers 0) (files) (funcs) (extra 1))"), ok, "want exactly one"),
      xatSlExpect("second-top-form", (xatSlRt(0n, "", "") + "(files)"), ok, "want exactly one"),
      xatSlExpect("bad-max-waivers", ("(size-ratchet " + caps + " (max-waivers -1) (files) (funcs))"), ok, "max-waivers <non-negative"),
      xatSlExpect("unreadable", "(size-ratchet", ok, "unreadable"),
      xatSlExpect("dup-file", xatSlRt(0n, " (\"src/b.aln\" 3100) (\"src/b.aln\" 3200)", ""), ok, "duplicate (files"),
      xatSlExpect("dup-func", xatSlRt(0n, "", " (\"src/b.aln\" top \"f\" 170) (\"src/b.aln\" top \"f\" 180)"), ok, "duplicate (funcs"),
      xatSlExpect("path-dot", xatSlRt(0n, " (\"./src/b.aln\" 3100)", ""), ok, "bad (files"),
      xatSlExpect("path-abs", xatSlRt(0n, " (\"/src/b.aln\" 3100)", ""), ok, "bad (files"),
      xatSlExpect("path-dslash", xatSlRt(0n, " (\"src//b.aln\" 3100)", ""), ok, "bad (files"),
      xatSlExpect("path-dotdot", xatSlRt(0n, " (\"src/../b.aln\" 3100)", ""), ok, "bad (files"),
      xatSlExpect("path-func", xatSlRt(0n, "", " (\"tools/./x.aln\" top \"f\" 170)"), ok, "bad (funcs"),
      xatSlExpect("limit-zero", xatSlRt(0n, " (\"src/b.aln\" 0)", ""), ok, "bad (files"),
      xatSlExpect("limit-neg", xatSlRt(0n, "", " (\"src/b.aln\" top \"f\" -3)"), ok, "bad (funcs"),
      xatSlExpect("limit-float", xatSlRt(0n, " (\"src/b.aln\" 3100.5)", ""), ok, "bad (files"),
      xatSlExpect("file-ceiling-at-cap", xatSlRt(0n, " (\"src/b.aln\" 3000)", ""), ok, "-LOC cap; remove it"),
      xatSlExpect("lib-ceiling-at-cap", xatSlRt(0n, " (\"lib/b.aln\" 2000)", ""), ok, "2000-LOC cap; remove it"),
      xatSlExpect("fn-ceiling-at-cap", xatSlRt(0n, "", " (\"src/b.aln\" top \"f\" 150)"), ok, "fn cap; remove it"),
      xatSlExpect("bad-scope", xatSlRt(0n, "", " (\"src/b.aln\" (mod) \"f\" 170)"), ok, "bad (funcs"),
      xatSlExpect("bad-scope-sym", xatSlRt(0n, "", " (\"src/b.aln\" module \"f\" 170)"), ok, "bad (funcs"),
      xatSlExpect("upper-name", xatSlRt(0n, "", " (\"src/b.aln\" top \"F\" 170)"), ok, "bad (funcs"),
      xatSlExpect("short-entry", xatSlRt(0n, "", " (\"src/b.aln\" top 170)"), ok, "bad (funcs")
    ]
  );
}

/** Cap, ceiling, stale, under-cap and waiver fixtures over synthetic sources. */
// local
function xatSlSelfcheckCaps(): unknown {
  const big = xatSlFakeFn("def", "xa-big", 155n);
  const one = [cons("src/a.aln", ("(def a () 1)\n" + big))];
  const rt0 = xatSlRt(0n, "", "");
  const doc = ";; Declarative opcode table.\n";
  const wOk = (doc + ";; lint:allow-long-fn declarative opcode table\n" + big);
  return xatFirstErr(
    [
      xatSlExpect("new-long-fn", rt0, one, "\"xa-big\": 155 LOC exceeds the 150-LOC fn cap"),
      xatSlExpect("fn-150-ok", rt0, [cons("src/a.aln", xatSlFakeFn("def-", "xa-ok", 150n))], null),
      xatSlExpect("fn-ratcheted", xatSlRt(0n, "", " (\"src/a.aln\" top \"xa-big\" 165)"), one, null),
      xatSlExpect("fn-over-ceiling", xatSlRt(0n, "", " (\"src/a.aln\" top \"xa-big\" 154)"), one, "ceiling 154"),
      xatSlExpect("fn-under-cap", xatSlRt(0n, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"a\" 160)"), one, "now within the 150-LOC fn cap"),
      xatSlExpect("fn-stale", xatSlRt(0n, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"gone\" 160)"), one, "definition not found"),
      xatSlExpect("fn-wrong-scope", xatSlRt(0n, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 165)"), one, "definition not found"),
      xatSlExpect("file-stale", xatSlRt(0n, " (\"src/gone.aln\" 3100)", ""), [cons("src/a.aln", "1\n")], "file not found"),
      xatSlExpect("file-under-cap", xatSlRt(0n, " (\"src/a.aln\" 3100)", ""), [cons("src/a.aln", "1\n")], "now within the 3000-LOC cap"),
      xatSlExpect("lib-over-cap", rt0, [cons("lib/x.aln", xatSlRep("1\n", 2001n, null))], "2001 LOC exceeds the 2000-LOC"),
      xatSlExpect("lib-at-cap", rt0, [cons("lib/x.aln", xatSlRep("1\n", 2000n, null))], null),
      xatSlExpect("lib-ratcheted", xatSlRt(0n, " (\"lib/x.aln\" 2100)", ""), [cons("lib/x.aln", xatSlRep("1\n", 2001n, null))], null),
      xatSlExpect("tools-over-cap", rt0, [cons("tools/x/y.aln", (xatSlRep("1\n", 3000n, null) + "2"))], "3001 LOC exceeds"),
      xatSlExpect("file-over-ceiling", xatSlRt(0n, " (\"src/a.aln\" 3050)", ""), [cons("src/a.aln", xatSlRep("1\n", 3100n, null))], "ceiling 3050"),
      xatSlExpect("waiver-ok", xatSlRt(1n, "", ""), [cons("src/a.aln", wOk)], null),
      xatSlExpect("waiver-budget", rt0, [cons("src/a.aln", wOk)], "exceed (max-waivers 0)"),
      xatSlExpect("waiver-blank-line", xatSlRt(1n, "", ""), [cons("src/a.aln", (doc + ";; lint:allow-long-fn declarative table\n\n" + big))], "150-LOC fn cap"),
      xatSlExpect("waiver-empty-reason", xatSlRt(1n, "", ""), [cons("src/a.aln", (doc + ";; lint:allow-long-fn   \n" + big))], "non-empty reason"),
      xatSlExpect("waiver-glued", xatSlRt(1n, "", ""), [cons("src/a.aln", (";; lint:allow-long-fnx reason\n" + big))], "non-empty reason"),
      xatSlExpect("waiver-and-entry", xatSlRt(1n, "", " (\"src/a.aln\" top \"xa-big\" 165)"), [cons("src/a.aln", wOk)], "must not also have")
    ]
  );
}

/** Render scanned definitions as `scope name line span` strings for exact scanner assertions. */
// local
function xatSlDefStrs(s: unknown): unknown {
  const [defs, err] = xatSlScanDefs(s);
  if ((!(err === null))) {
    return [("ERR " + err)];
  } else {
    return xatSlDefStrsLoop(xatSlSpans(s, defs, 0n, 0n, null, null), null);
  }
}

/** Accumulate the rendering of each spanned definition in order. */
// local
function xatSlDefStrsLoop(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    return xatSlDefStrsLoop(tail(ds), cons(
      (al_vec_ref(d, 0n) + " " + al_vec_ref(d, 1n) + " " + al_str(al_vec_ref(d, 2n)) + " " + al_str(al_vec_ref(d, 3n))),
      acc
    ));
  }
}

/** Compare a fixture's scanned definitions with the expected renderings. */
// local
function xatSlExpectDefs(label: unknown, s: unknown, want: unknown): unknown {
  const got = xatSlDefStrs(s);
  if (al_equal(got, want)) {
    return null;
  } else {
    return (label + ": scanned " + formatSexp(got) + " want " + formatSexp(want));
  }
}

/**
 * Reader-compatibility and scope fixtures: strings, comments, `|sym|`, mid-atom bars, `#(`, quote prefixes, macro
 * templates, generic headers, and module / impl / module-impl nesting.
 */
// local
function xatSlSelfcheckScan(): unknown {
  const big = xatSlFakeFn("def", "xa-big", 155n);
  const tricky = ("#!/usr/bin/env alien-run\n(def a () \"(def x) \\\" ) (\")\n; (def y (\n" + "(def b () '|odd ) \\| sym| x|y #(1 2 \")\") `(def w ,@(list 1)) ,@|p)|)\n" + "'(def q () 1)\n`(def r () 1)\n,(def u () 1)\n#((def v))\n\"(def s)\"\n|(def t|\n" + "(defmacro c (x)\n  `(def ,x ()\n     (def inner () 1)))\n(DEF-  Up () 1)\n" + "(def (xa-gen a !e) (x) 1)\n(defun-local |Bar Name| () 1)\n(foo (def nested () 1))\n");
  const nest = ("(module m (export xa-big)\n  (def- f () 1)\n  (impl (Ord str)\n    (def cmp (x y) 0))\n" + "  (foo (def no () 1)))\n(impl (Show (list i64))\n  (def show (x) \"s\"))\n(defun g () 2)\n");
  const rt0 = xatSlRt(0n, "", "");
  return xatFirstErr(
    [
      xatSlExpectDefs("scan-tricky", tricky, ["top a 2 1", "top b 4 1", "top c 11 3", "top up 14 1", "top xa-gen 15 1", "top bar name 16 1"]),
      xatSlExpectDefs("scan-nest", nest, [
        "(mod \"m\") f 2 1",
        "(mod-impl \"m\" \"Ord\" \"str\") cmp 4 1",
        "(impl \"Show\" \"(list i64)\") show 7 1",
        "top g 8 1"
      ]),
      xatSlExpectDefs("scan-unterminated", "(def a ()\n  \"oops)\n", ["ERR unterminated definition near line 1"]),
      xatSlExpectDefs("scan-stray-close", "(def a () 1))\n", ["ERR unbalanced ')' near line 1"]),
      xatSlExpect("macro-template", rt0, [
        cons(
          "src/a.aln",
          ("(defmacro xa-m (x)\n  `(def ,x ()\n" + xatSlRep("  1\n", 100n, null) + "  0))\n'" + big + "`" + big + "\"" + big + "\"\n")
        )
      ], null),
      xatSlExpect("module-long", rt0, [cons("src/a.aln", ("(module m\n" + big + ")\n"))], "(mod \"m\") \"xa-big\": 155 LOC"),
      xatSlExpect("module-ratcheted", xatSlRt(0n, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 170)"), [cons("src/a.aln", ("(module m\n" + big + ")\n"))], null),
      xatSlExpect("impl-long", rt0, [cons("src/a.aln", ("(impl (Show i64)\n" + big + ")\n"))], "(impl \"Show\" \"i64\") \"xa-big\": 155 LOC"),
      xatSlExpect("impl-nary-long", rt0, [cons("src/a.aln", ("(impl (Convert i64 str)\n" + big + ")\n"))], "(impl \"Convert\" \"i64 str\") \"xa-big\": 155 LOC"),
      xatSlExpect("impl-param-151", rt0, [
        cons(
          "src/a.aln",
          ("(impl ((a Show) b) (Convert (pair a b) str)\n" + xatSlFakeFn("def", "xa-p", 151n) + ")\n")
        )
      ], "(impl \"Convert\" \"(pair a b) str\") \"xa-p\": 151 LOC"),
      xatSlExpect("impl-param-150-ok", rt0, [
        cons(
          "src/a.aln",
          ("(impl (a) (Seq (list a))\n  (:type Elem a)\n" + xatSlFakeFn("def", "xa-p", 150n) + ")\n")
        )
      ], null),
      xatSlExpect("impl-defminus-151", rt0, [cons("src/a.aln", ("(impl (T i64)\n" + xatSlFakeFn("def-", "xa-q", 151n) + ")\n"))], "(impl \"T\" \"i64\") \"xa-q\": 151 LOC"),
      xatSlExpect("mod-impl-long", rt0, [cons("lib/a.aln", ("(module m\n  (impl (Ord str)\n" + big + "))\n"))], "(mod-impl \"m\" \"Ord\" \"str\") \"xa-big\": 155 LOC"),
      xatSlExpect("generic-long", rt0, [cons("tools/t.aln", xatSlFakeFn("def", "(xa-gen a !e)", 155n))], "top \"xa-gen\": 155 LOC"),
      xatSlExpect("defmacro-long", rt0, [cons("tools/t.aln", xatSlFakeFn("defmacro", "xa-mac", 151n))], "top \"xa-mac\": 151 LOC")
    ]
  );
}

/** Return top-level `def`/`def-` forms in `forms` whose name is in `names`. */
// local
function xatIrvpDefs(forms: unknown, names: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    return xatIrvpDefs(tail(forms), names, (
      (pairp(f) &&
        pairp(tail(f)) &&
        symbolp(head(f)) &&
        symbolp(head(tail(f))) &&
        (al_equal(al_str(head(f)), "def") || al_equal(al_str(head(f)), "def-")) &&
        al_truthy(xatMemberStrP(al_str(head(tail(f))), names)))
        ? cons(f, acc)
        : acc
    ));
  }
}

/** Collect string literals inside S-expression worklist `todo` matching predicate `pred` into set map `acc`. */
// local
function xatIrvpStrs(todo: unknown, pred: unknown, acc: unknown): unknown {
  if ((todo === null)) {
    return acc;
  } else {
    const x = head(todo);
    const r = tail(todo);
    if (stringp(x)) {
      return xatIrvpStrs(r, pred, (al_truthy(pred(x)) ? mapPut(acc, x, true) : acc));
    } else if (pairp(x)) {
      return xatIrvpStrs(cons(head(x), cons(tail(x), r)), pred, acc);
    } else {
      return xatIrvpStrs(r, pred, acc);
    }
  }
}

/** True when string `s` is an `rt_*` runtime symbol literal. */
// local
function xatIrvpRtP(s: unknown): unknown {
  return (al_bool((al_len(s) > 3n)) && al_equal(al_sub(s, 0n, 3n), "rt_"));
}

/** Return the first key in list `ks` absent from map `have`, or nil. */
// local
function xatIrvpFirstMissing(ks: unknown, have: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if (((have.get(head(ks)) ?? null) === null)) {
    return head(ks);
  } else {
    return xatIrvpFirstMissing(tail(ks), have);
  }
}

/** Collect `(builtin-name . "rt_clo_...")` pairs from `xa-builtin-info` clauses in worklist `todo`. */
// local
function xatIrvpBiPairs(todo: unknown, acc: unknown): unknown {
  if ((todo === null)) {
    return acc;
  } else {
    const x = head(todo);
    const r = tail(todo);
    if ((!pairp(x))) {
      return xatIrvpBiPairs(r, acc);
    } else {
      const hit = (
        pairp(head(x))
          ? (
            pairp(tail(x))
              ? (
                pairp(head(tail(x)))
                  ? (
                    (tail(tail(x)) === null)
                      ? (() => {
                        const tst = head(x);
                        const res = head(tail(x));
                        return (
                          al_eq(head(tst), sym("equal")) &&
                          (
                            pairp(tail(tst)) &&
                            (
                              al_eq(head(tail(tst)), sym("name")) &&
                              (
                                pairp(tail(tail(tst))) &&
                                (
                                  stringp(nth(2n, tst)) &&
                                  (
                                    al_eq(head(res), sym("list")) &&
                                    (
                                      al_bool((xatListLen(res) === 4n)) &&
                                      (
                                        stringp(nth(3n, res)) &&
                                        (al_bool((al_len(nth(3n, res)) > 7n)) && al_equal(al_sub((nth(3n, res)), 0n, 7n), "rt_clo_"))
                                      )
                                    )
                                  )
                                )
                              )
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
      );
      return xatIrvpBiPairs(cons(head(x), cons(tail(x), r)), (al_truthy(hit) ? cons(cons(nth(2n, head(x)), nth(3n, head(tail(x)))), acc) : acc));
    }
  }
}

/** Collect `"rt_clo_<name>"` keys from `xa-air-rt-bclo-table-{a,b}` descriptors in worklist `todo`. */
// local
function xatIrvpBcloDescs(todo: unknown, acc: unknown): unknown {
  if ((todo === null)) {
    return acc;
  } else {
    const x = head(todo);
    const r = tail(todo);
    if ((!pairp(x))) {
      return xatIrvpBcloDescs(r, acc);
    } else {
      const acc1 = (
        (stringp(head(x)) && pairp(tail(x)) && numberp(head(tail(x))))
          ? mapPut(acc, ("rt_clo_" + head(x)), true)
          : acc
      );
      return xatIrvpBcloDescs(cons(head(x), cons(tail(x), r)), acc1);
    }
  }
}

/** Return the first builtin in `pairs` whose closure is in `descs` but whose name is absent from `have`, or nil. */
// local
function xatIrvpBcloMissing(pairs: unknown, descs: unknown, have: unknown): unknown {
  if ((pairs === null)) {
    return null;
  } else {
    const p = head(pairs);
    if (((!((descs.get(tail(p)) ?? null) === null)) && ((have.get(head(p)) ?? null) === null))) {
      return head(p);
    } else {
      return xatIrvpBcloMissing(tail(pairs), descs, have);
    }
  }
}

/** Parse top-level forms of `rel` under `root` and extract definitions named in `names`. */
// local
/** @caps !fs-ro */
function xatIrvpReadDefs(root: unknown, rel: unknown, names: unknown): unknown {
  return xatIrvpDefs(xaStdParseLisp(readFile(xatPathJoin(root, rel))), names, null);
}

/** True when string `s` is an `l.*` AIR-L opcode literal. */
// local
function xatIrvpLopP(s: unknown): unknown {
  return (al_bool((al_len(s) > 2n)) && al_equal(al_sub(s, 0n, 2n), "l."));
}

/** Return the first relative path in `rels` missing under `root`, or nil. */
// local
/** @caps !fs-ro */
function xatIrvpMissingFile(root: unknown, rels: unknown): unknown {
  if ((rels === null)) {
    return null;
  } else if ((!(al_truthy(xatStatExists(xatPathJoin(root, head(rels))))))) {
    return head(rels);
  } else {
    return xatIrvpMissingFile(root, tail(rels));
  }
}

/** Check bidirectional AArch64 NHR runtime-exclusion and forbidden `l.*` opcode parity between compiler and verifier. */
// local
/** @caps !fs-ro */
function xatIrvpCheckNhr(root: unknown): unknown {
  const nhrSrc = xatIrvpStrs(append(
    xatIrvpReadDefs(root, "src/xa_be_a64_peep.aln", ["xa-be-a64-rt-nhr-p"]),
    xatIrvpReadDefs(root, "src/xa_be_a64_abi.aln", ["xa-be-a64-rt-variadic-p"])
  ), xatIrvpRtP, new Map());
  const nhrIrv = xatIrvpStrs(xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-rt-nhr-excl-p"]), xatIrvpRtP, new Map());
  const mNhr = xatIrvpFirstMissing(mapKeys(nhrSrc), nhrIrv);
  const xNhr = xatIrvpFirstMissing(mapKeys(nhrIrv), nhrSrc);
  const lopSrc = xatIrvpStrs(xatIrvpReadDefs(root, "src/xa_be_a64_peep.aln", ["xa-be-a64-nhr-l-op-ok-p"]), xatIrvpLopP, new Map());
  const lopIrv = xatIrvpStrs(xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-nhr-l-bad-p"]), xatIrvpLopP, new Map());
  const mLop = xatIrvpFirstMissing(mapKeys(lopSrc), lopIrv);
  const xLop = xatIrvpFirstMissing(mapKeys(lopIrv), lopSrc);
  if ((al_len(nhrSrc) < 20n)) {
    return "failed to extract AArch64 NHR exclusions from src/";
  } else if ((al_len(lopSrc) < 10n)) {
    return "failed to extract AArch64 NHR forbidden l.* ops from src/xa_be_a64_peep.aln";
  } else if ((!(mNhr === null))) {
    return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) missing compiler NHR exclusion: " + mNhr);
  } else if ((!(xNhr === null))) {
    return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) has stale NHR exclusion absent from src/: " + xNhr);
  } else if ((!(mLop === null))) {
    return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) missing forbidden NHR l.* op: " + mLop);
  } else if ((!(xLop === null))) {
    return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) has stale NHR l.* op absent from src/: " + xLop);
  } else {
    return null;
  }
}

/** Self-check for the Phase 0 compiler<->verifier helper-table parity helpers (both directions & fail-closed guards). */
// local
function xatIrvpSelfcheck(): unknown {
  const srcM = xatIrvpStrs(xatIrvpDefs(xaStdParseLisp("(def f () (or (equal x \"rt_a\") (equal x \"rt_b\")))"), ["f"], null), xatIrvpRtP, new Map());
  const lopM = xatIrvpStrs(xatIrvpDefs(xaStdParseLisp("(def g () (or (equal op \"l.alloc\") (equal op \"l.sys\")))"), ["g"], null), xatIrvpLopP, new Map());
  const irvOk = mapPut(mapPut(new Map(), "rt_a", true), "rt_b", true);
  const irvMiss = mapPut(new Map(), "rt_a", true);
  const irvExtra = mapPut(mapPut(mapPut(new Map(), "rt_a", true), "rt_b", true), "rt_stale", true);
  return xatFirstErr(
    [
      ((xatIrvpFirstMissing(mapKeys(srcM), irvOk) === null) ? null : "irv-parity false positive"),
      (
        al_equal(xatIrvpFirstMissing(mapKeys(srcM), irvMiss), "rt_b")
          ? null
          : "irv-parity missed dropped rt_b"
      ),
      (
        al_equal(xatIrvpFirstMissing(mapKeys(irvExtra), srcM), "rt_stale")
          ? null
          : "irv-parity missed stale verifier helper"
      ),
      (
        al_equal(xatIrvpFirstMissing(mapKeys(lopM), mapPut(new Map(), "l.alloc", true)), "l.sys")
          ? null
          : "irv-parity missed dropped l.sys"
      ),
      (
        al_equal(xatIrvpBcloMissing([cons("foo", "rt_clo_foo")], mapPut(new Map(), "rt_clo_foo", true), new Map()), "foo")
          ? null
          : "irv-parity missed dropped builtin closure"
      )
    ]
  );
}

/**
 * Phase 0 compiler<->verifier helper-table parity gate: verifies bidirectional AArch64 nogc & NHR equality,
 * x86-64 fpx-soft nogc coverage, and bclo builtin closure parity; fails closed on missing verifier files or empty defs.
 */
/** @caps !fs-ro */
export function xatPhase0IrvParity(root: unknown): unknown {
  if ((!(al_truthy(xatStatExists(xatPathJoin(root, "src/xa_be_a64_abi.aln")))))) {
    return null;
  } else {
    const missF = xatIrvpMissingFile(root, [
      "src/xa_be_a64_peep.aln",
      "src/xa_air.aln",
      "src/xa_comp_word.aln",
      "src/xa_be_x64.aln",
      "src/xa_comp_mac.aln",
      "src/xa_air_rt_link.aln",
      "tools/ir_verify/xa_irv_a64_csp.aln",
      "tools/ir_verify/xa_irv_core.aln",
      "tools/ir_verify/xa_irv_air.aln"
    ]);
    if ((!(missF === null))) {
      return ("missing required compiler/verifier parity source file: " + missF);
    } else {
      const a64Src = xatIrvpStrs(append(
        xatIrvpReadDefs(root, "src/xa_be_a64_abi.aln", ["xa-be-a64-rt-nogc-p"]),
        append(
          xatIrvpReadDefs(root, "src/xa_air.aln", ["xa-air-ffi-nogc-p"]),
          xatIrvpReadDefs(root, "src/xa_comp_word.aln", ["xa-word-rt-nogc-p", "xa-word-rt-fix-p", "xa-word-rt-bitop-p"])
        )
      ), xatIrvpRtP, new Map());
      const a64Irv = xatIrvpStrs(xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-rt-nogc-names"]), xatIrvpRtP, new Map());
      const mA64 = xatIrvpFirstMissing(mapKeys(a64Src), a64Irv);
      const xA64 = xatIrvpFirstMissing(mapKeys(a64Irv), a64Src);
      const nhrErr = xatIrvpCheckNhr(root);
      const fpxSrc = xatIrvpStrs(xatIrvpReadDefs(root, "src/xa_be_x64.aln", ["xa-be-x64-fpx-soft-nogc-p"]), xatIrvpRtP, new Map());
      const fpxIrv = xatIrvpStrs(xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_core.aln", ["xav-rt-strict-noalloc-set"]), xatIrvpRtP, new Map());
      const mFpx = xatIrvpFirstMissing(mapKeys(fpxSrc), fpxIrv);
      const biPairs = xatIrvpBiPairs(xaStdParseLisp(readFile(xatPathJoin(root, "src/xa_comp_mac.aln"))), null);
      const bcloDescs = xatIrvpBcloDescs(append(
        xatIrvpReadDefs(root, "src/xa_air_rt_link.aln", ["xa-air-rt-bclo-table-a", "xa-air-rt-bclo-table-b"]),
        xatIrvpReadDefs(root, "src/xa_comp_word.aln", ["xa-word-u64-bclo-specs"])
      ), new Map());
      const bcloIrv = xatIrvpStrs(xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_air.aln", ["xav-air-builtin-clo-names"]), ((s) => {
        return stringp(s);
      }), new Map());
      const mBclo = xatIrvpBcloMissing(biPairs, bcloDescs, bcloIrv);
      if ((al_len(a64Src) < 150n)) {
        return "failed to extract AArch64 nogc helpers from src/ (check predicate names)";
      } else if ((al_len(fpxSrc) < 8n)) {
        return "failed to extract x86-64 fpx-soft nogc helpers from src/xa_be_x64.aln";
      } else if ((xatListLen(biPairs) < 100n)) {
        return "failed to extract xa-builtin-info clauses from src/xa_comp_mac.aln";
      } else if ((al_len(bcloDescs) < 100n)) {
        return "failed to extract xa-air-rt-bclo-table descriptors from src/xa_air_rt_link.aln";
      } else if ((!(mA64 === null))) {
        return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) missing compiler nogc helper: " + mA64);
      } else if ((!(xA64 === null))) {
        return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) has stale/unsound nogc helper absent from src/: " + xA64);
      } else if ((!(nhrErr === null))) {
        return nhrErr;
      } else if ((!(mFpx === null))) {
        return ("tools/ir_verify/xa_irv_core.aln (xav-rt-strict-noalloc-set) missing fpx-soft nogc helper: " + mFpx);
      } else if ((!(mBclo === null))) {
        return ("tools/ir_verify/xa_irv_air.aln (xav-air-builtin-clo-names) missing bclo builtin: " + mBclo);
      } else {
        return null;
      }
    }
  }
}

/** Phase 0 unit self-test for the size ratchet lint and module-list parity helpers (positive and negative fixtures). */
export function xatPhase0SizeLintSelfcheck(): unknown {
  const mk = "all:\nCOMPILER_MODULES := $(addprefix src/xa_,ir_asm.aln obj_elf.aln)\nX := 1\n";
  const src = "x\n(def xx-mods ()\n  (list \"src/xa_ir_asm.aln\" ;; first\n        \"xa_obj_elf\"))\n";
  return xatFirstErr(
    [
      (
        al_equal([xatSlLoc(""), xatSlLoc("a"), xatSlLoc("a\n"), xatSlLoc("a\n\nb")], [0n, 1n, 1n, 3n])
          ? null
          : "xat-sl-loc disagrees with wc -l semantics"
      ),
      (
        al_equal([xatSlRoot("src"), xatSlRoot("/r/x/src/"), xatSlRoot("./src")], [".", "/r/x", "."])
          ? null
          : "xat-sl-root mis-derived the checkout root"
      ),
      (
        al_equal(xatMsMakefileMods(mk), ["xa_ir_asm", "xa_obj_elf"])
          ? null
          : "Makefile COMPILER_MODULES parse"
      ),
      (
        al_equal(xatMsDefMods(src, "xx-mods"), ["xa_ir_asm", "xa_obj_elf"])
          ? null
          : "def module-list parse"
      ),
      (
        (al_equal(xatMsMakefileMods("\nCOMPILER_MODULES := $(addprefix src/xa_,a\tb \t\r c)\n"), ["xa_a", "xa_b", "xa_c"]) &&
          al_equal(xatMsDefMods("(DEF xx-mods\t()\n (list \"xa_a\"))\n(def xx-mods-b () (list \"xa_b\"))", "xx-mods"), ["xa_a"]))
          ? null
          : "COMPILER_MODULES tab/CR split or line-1 DEF module-list parse"
      ),
      ((xatMsDiff(["a", "b"], ["a", "b"], 0n) === null) ? null : "modlist diff false positive"),
      ((xatMsDiff(["a", "b"], ["b", "a"], 0n) === null) ? "modlist diff missed a reorder" : null),
      ((xatMsDiff(["a", "b"], ["a"], 0n) === null) ? "modlist diff missed a dropped module" : null),
      xatSlSelfcheckSchema(),
      xatSlSelfcheckCaps(),
      xatSlSelfcheckScan(),
      xatIrvpSelfcheck()
    ]
  );
}

/**
 * Init-prefix budget in bytes: the heap `xa_init_program` builds before any `--call` code runs (interned symbols and
 * the quotes below `xa-qs-min-cells`), read as ALLOC_BYTES of an allocation-free call. 0.80 MiB when this gate landed;
 * quotes split under the old 1,024-cell static-image bound had grown it to 8.1 MiB (docs/internals.md).
 */
export function xatPhase0InitPrefixBudget(): unknown {
  return 1572864n;
}

/**
 * True on host OS/arch combinations whose native ELF `_start` prints `ALLOC_BYTES=` under `--gc-stats`
 * and whose compiler emits global static-quote DAG images.
 */
export function xatPhase0InitPrefixHostP(sm: unknown): unknown {
  return (al_equal(sm, "Linux x86_64\n") || al_equal(sm, "Linux aarch64\n"));
}

/**
 * Phase 0 init-prefix gate: run the compiler's allocation-free `--gc-stats --call xa-qs-min-cells` and check its
 * ALLOC_BYTES against the budget. Returns the byte count, -1 where it does not apply (no compiler binary, or a host
 * outside Linux x86_64 / Linux aarch64), or a failure string.
 */
/** @caps (!fs-ro !exec) */
export function xatPhase0InitPrefix(comp: unknown): unknown {
  if (((!al_truthy(xatStatExists(comp))) ||
    (!(al_truthy(xatPhase0InitPrefixHostP(head(tail(sysExec(["uname", "-sm"], ""))))))))) {
    return -1n;
  } else {
    const res = sysExec([comp, "--gc-stats", "--call", "xa-qs-min-cells"], "");
    const ab = xatExtractIntAfter(nth(2n, res), "ALLOC_BYTES=");
    if (((!(head(res) === 0n)) || (ab < 0n))) {
      return ("probe `" + comp + " --gc-stats --call xa-qs-min-cells` failed (rc " + al_str(head(res)) + "): " + xatTrunc(xatTrim(nth(2n, res)), 200n));
    } else if ((ab > xatPhase0InitPrefixBudget())) {
      return ("compiler init prefix " + al_str(ab) + " B exceeds the " + al_str(xatPhase0InitPrefixBudget()) + " B budget; quoted data or symbols built at startup grew (see xa-qs-min-cells in src/xa_comp_mod_m4b.aln)");
    } else {
      return ab;
    }
  }
}

/**
 * Phase 0: verify module assembly, embedded-stdlib parity, static/tail-rec/namespace audits, objdump self-check, 0 src/tools
 * collisions (tools/<subdir> shards included), tests/regress headers, the size ratchet lint, module-list parity, and the
 * compiler init-prefix budget.
 */
/** @caps (!io !fs-ro !exec) */
export function xatRunPhase0(cfg: unknown): unknown {
  const t0 = sysTimeNs();
  const dir = (cfg.get("dir") ?? null);
  const comp = (cfg.get("compiler") ?? null);
  const parentDir = xatDirname(dir);
  const allPath = xatPathJoin(dir, "xa_compiler_all.aln");
  const assembled = xatReadModsLoop(dir, xatCompilerModules(), null);
  const existing = (al_truthy(xatStatExists(allPath)) ? readFile(allPath) : "");
  if (((!(al_equal(existing, ""))) && (!(al_equal(assembled, existing))))) {
    return ("Phase 0: " + al_str(xatListLen(xatCompilerModules())) + "-module concat != xa_compiler_all.aln (" + al_str(al_len(assembled)) + " vs " + al_str(al_len(existing)) + ")");
  } else {
    const rawForms = xaStdParseLisp(assembled);
    const hasMac = xatFormsHasDefmacro(rawForms);
    const badMns = (al_truthy(hasMac) ? xatCheckDefmacroNs(rawForms) : null);
    if ((!(badMns === null))) {
      return ("Phase 0 defmacro namespace violation: " + badMns);
    } else {
      const expRes = (
        al_truthy(hasMac)
          ? (
            al_equal(existing, "")
              ? cons(null, ("Phase 0: missing " + allPath + " (run make assemble first)"))
              : (() => {
                const ex = sysExec([comp, "--call", "xa-expand-program", "--aln-file-arg", allPath, "--format-program"], "");
                const rc = nth(0n, ex);
                if ((rc === 0n)) {
                  return cons(true, xaStdParseLisp(nth(1n, ex)));
                } else {
                  return cons(null, ("Phase 0 defmacro expansion failed: " + xatTrim(nth(2n, ex))));
                }
              })()
          )
          : cons(true, rawForms)
      );
      if ((head(expRes) === null)) {
        return tail(expRes);
      } else {
        const forms = tail(expRes);
        const tnames = xatCollectTypeNamesLoop(forms, null);
        const tdecls = xatMapPutList(new Map(), tnames);
        const [arities, names] = xatCollectAritiesLoop(forms, new Map(), null, tdecls);
        const ndefs = xatListLen(names);
        const dupDefs = xatFindDupNamesLoop(names, new Map(), null);
        const dupTypes = xatFindDupNamesLoop(tnames, new Map(), null);
        const issues = xatStaticAudit(forms, arities);
        const badTr = xatAuditTailRec(forms);
        const badNs = xatAppendList(xatCheckNsLoop(names, null), xatCheckTypeNsLoop(tnames, null));
        const borG = xatPhase0T21Selfcheck(rawForms);
        const fmG = al_or(xatPhase0ForwardMacroSelfcheck(), () => xatPhase0ForwardMacroGuardCompiler(rawForms));
        const t18g = al_or(
          xatPhase0T18cGuardSelfcheck(),
          () => al_or(xatPhase0T18cBorrowGuard(rawForms), () => xatPhase0T21aGuard(rawForms))
        );
        if (al_truthy(borG)) {
          return ("Phase 0 linear length source guard: " + borG);
        } else if (al_truthy(fmG)) {
          return ("Phase 0 forward-macro ordering guard: " + fmG);
        } else if (al_truthy(t18g)) {
          return ("Phase 0 Wave-T18 borrow source guard: " + t18g);
        } else if ((!(dupDefs === null))) {
          return ("Phase 0 duplicate def: " + head(dupDefs));
        } else if ((!(dupTypes === null))) {
          return ("Phase 0 duplicate type alias: " + head(dupTypes));
        } else if ((!(issues === null))) {
          return ("Phase 0 static issues (" + al_str(xatListLen(issues)) + "): " + stringJoin(issues, ", "));
        } else if ((!(badTr === null))) {
          return ("Phase 0 non-tail self-rec: " + head(badTr));
        } else if ((!(badNs === null))) {
          return ("Phase 0 namespace violation: " + head(badNs));
        } else {
          const toolsDir = (al_truthy(xatContains(dir, "/")) ? xatPathJoin(parentDir, "tools") : "tools");
          const entries = sysReaddir(toolsDir);
          const [sibMap0, fcnt0] = xatScanSiblingsLoop(toolsDir, entries, new Map(), 0n);
          const [sibMap, fcnt] = xatScanToolSubdirsLoop(toolsDir, entries, sibMap0, fcnt0);
          const dups = xatFindCollisionsLoop(names, sibMap, null);
          const w12Sc = xatPhase0Wave12Selfcheck();
          const t7Sc = xatPhase0T7Selfcheck();
          const t9aSc = xatPhase0T9aSelfcheck();
          const t9bSc = xatPhase0T9bSelfcheck();
          const t9cSc = xatPhase0T9cSelfcheck();
          const t11Sc = xatPhase0T11Selfcheck();
          const slSc = xatPhase0SizeLintSelfcheck();
          const objErr = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc))
              ? null
              : xatObjdumpSelfcheck()
          );
          const embedErr = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc) ||
              al_truthy(objErr))
              ? null
              : xatCheckStdEmbedParity(dir)
          );
          const rgErr = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc) ||
              al_truthy(objErr) ||
              al_truthy(embedErr))
              ? null
              : xatPhase0RegressLint((cfg.get("regress-dir") ?? null))
          );
          const root = xatSlRoot(dir);
          const tSl = sysTimeNs();
          const mlErr = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc) ||
              al_truthy(objErr) ||
              al_truthy(embedErr) ||
              al_truthy(rgErr))
              ? null
              : xatPhase0ModlistSync(root)
          );
          const t18Err = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc) ||
              al_truthy(objErr) ||
              al_truthy(embedErr) ||
              al_truthy(rgErr) ||
              al_truthy(mlErr))
              ? null
              : xatPhase0T18Selfcheck(root)
          );
          const sizeErr = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc) ||
              al_truthy(objErr) ||
              al_truthy(embedErr) ||
              al_truthy(rgErr) ||
              al_truthy(mlErr) ||
              al_truthy(t18Err))
              ? null
              : xatPhase0SizeLint(root)
          );
          const r2Err = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc) ||
              al_truthy(objErr) ||
              al_truthy(embedErr) ||
              al_truthy(rgErr) ||
              al_truthy(mlErr) ||
              al_truthy(t18Err) ||
              al_truthy(sizeErr))
              ? null
              : xatPhase0R2Lint(root)
          );
          const irvpErr = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc) ||
              al_truthy(objErr) ||
              al_truthy(embedErr) ||
              al_truthy(rgErr) ||
              al_truthy(mlErr) ||
              al_truthy(t18Err) ||
              al_truthy(sizeErr) ||
              al_truthy(r2Err))
              ? null
              : xatPhase0IrvParity(root)
          );
          const slMs = xatMsSince(tSl);
          const ip = (
            (al_truthy(dups) ||
              al_truthy(w12Sc) ||
              al_truthy(t7Sc) ||
              al_truthy(t9aSc) ||
              al_truthy(t9bSc) ||
              al_truthy(t9cSc) ||
              al_truthy(t11Sc) ||
              al_truthy(slSc) ||
              al_truthy(objErr) ||
              al_truthy(embedErr) ||
              al_truthy(rgErr) ||
              al_truthy(mlErr) ||
              al_truthy(t18Err) ||
              al_truthy(sizeErr) ||
              al_truthy(r2Err) ||
              al_truthy(irvpErr))
              ? null
              : xatPhase0InitPrefix(comp)
          );
          const ms = xatMsSince(t0);
          if ((!(dups === null))) {
            return ("Phase 0 tools/src name collision: " + head(dups));
          } else if ((!(w12Sc === null))) {
            return ("Phase 0 Wave 1+2 auditor self-check: " + w12Sc);
          } else if ((!(t7Sc === null))) {
            return ("Phase 0 Wave T7 auditor self-check: " + t7Sc);
          } else if ((!(t9aSc === null))) {
            return ("Phase 0 Wave T9A auditor self-check: " + t9aSc);
          } else if ((!(t9bSc === null))) {
            return ("Phase 0 Wave T9B auditor self-check: " + t9bSc);
          } else if ((!(t9cSc === null))) {
            return ("Phase 0 Wave T9C auditor self-check: " + t9cSc);
          } else if ((!(t11Sc === null))) {
            return ("Phase 0 Wave T11 auditor self-check: " + t11Sc);
          } else if ((!(slSc === null))) {
            return ("Phase 0 size-lint self-check: " + slSc);
          } else if (al_truthy(objErr)) {
            return ("Phase 0 objdump sanity self-check: " + objErr);
          } else if (al_truthy(embedErr)) {
            return embedErr;
          } else if (al_truthy(rgErr)) {
            return ("Phase 0 regress corpus lint: " + rgErr);
          } else if (al_truthy(mlErr)) {
            return ("Phase 0 compiler module-list parity: " + mlErr);
          } else if (al_truthy(t18Err)) {
            return ("Phase 0 Wave-T18 Stage-0 source guard: " + t18Err);
          } else if (al_truthy(sizeErr)) {
            return ("Phase 0 size ratchet (docs/REFACTORING-PLAN.md section 2): " + sizeErr);
          } else if (al_truthy(r2Err)) {
            return ("Phase 0 R2 kind-64 / TC-offset lint: " + r2Err);
          } else if (al_truthy(irvpErr)) {
            return ("Phase 0 compiler<->ir-verify helper-table parity: " + irvpErr);
          } else if (stringp(ip)) {
            return ("Phase 0 init-prefix budget (docs/internals.md): " + ip);
          } else if ((fcnt < 8n)) {
            return ("Phase 0 tools scan found only " + al_str(fcnt) + " tools/*.aln files (expected >= 8) in " + toolsDir);
          } else {
            print(
              ("  [PASS] Phase 0 (" + al_str(ms) + " ms): " + al_str(ndefs) + " defuns (" + al_str(al_len(assembled)) + " B), " + al_str(xatListLen(xatCompilerModules())) + "-mod==all, stdlib==embed, 0 static, 0 non-tail, xa- ns, 0 src/tools name collisions across " + al_str(al_len(sibMap)) + " tool defuns (" + al_str(fcnt) + " tools/*.aln + tools/<subdir>/*.aln files), tests/regress headers OK, " + (
                (ip < 0n)
                  ? "init prefix skipped (unsupported host), "
                  : ("init prefix " + al_str(ip) + " B <= " + al_str(xatPhase0InitPrefixBudget()) + " B, ")
              ) + (
                al_truthy(xatStatExists(xatPathJoin(root, "tools/size_ratchet.sexp")))
                  ? "module lists in sync + size ratchet OK ("
                  : "module lists + size ratchet skipped (scratch --dir without a Makefile) ("
              ) + al_str(slMs) + " ms)")
            );
            return null;
          }
        }
      }
    }
  }
}

/** Build the serialized IR/data/BSS program exercising x86-64 IR opcodes 0..75 (RIP-rel, SIB, rep-movsq, popcnt, lock atomics, pause). */
export function xatIrTestArgsStr(): unknown {
  return formatSexp(
    [
      [
        ["label", "_start"],
        ["push", 5n],
        ["mov-rr", 5n, 4n],
        ["sub-ri", 4n, 64n],
        ["lea-rip", 12n, "xa_bss_base"],
        ["mov-ri", 8n, 100n],
        ["mov-ripr", "g_slot", 8n],
        ["mov-rrip", 9n, "g_slot"],
        ["cmp-ri", 9n, 100n],
        ["jcc", "ne", "fail_exit"],
        ["mov-mr", 12n, 0n, 9n],
        ["mov-rm", 10n, 12n, 0n],
        ["mov-rr", 13n, 12n],
        ["mov-mr", 13n, 0n, 10n],
        ["mov-rm", 11n, 13n, 0n],
        ["mov-mr", 5n, -8n, 11n],
        ["mov-rm", 14n, 5n, -8n],
        ["mov-mr", 4n, 16n, 14n],
        ["mov-rm", 15n, 4n, 16n],
        ["cmp-rr", 15n, 8n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 1n, 3n],
        ["mov-ri", 0n, 305419896n],
        ["mov-xr32", 12n, 1n, 0n],
        ["mov-rx32", 2n, 12n, 1n],
        ["cmp-rr", 2n, 0n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 0n, 18838586676582n],
        ["mov-xr64", 12n, 1n, 0n],
        ["mov-rx64", 2n, 12n, 1n],
        ["cmp-rr", 2n, 0n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 0n, 0n],
        ["mov-ri", 8n, 0n],
        ["mov-ri", 15n, 0n],
        ["cmp-rr", 0n, 15n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 3n, 7n],
        ["test-ri", 3n, 7n],
        ["jcc", "e", "fail_exit"],
        ["mov-ri", 7n, 8n],
        ["test-ri", 7n, 7n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 15n, 16n],
        ["test-ri", 15n, 7n],
        ["jcc", "ne", "fail_exit"],
        ["push-i", 7n],
        ["pop", 0n],
        ["cmp-ri", 0n, 7n],
        ["jcc", "ne", "fail_exit"],
        ["push-i", 1000n],
        ["pop", 0n],
        ["cmp-ri", 0n, 1000n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 0n, 18838586676582n],
        ["mov-mr", 12n, 64n, 0n],
        ["mov-mr", 12n, 72n, 0n],
        ["lea-rm", 6n, 12n, 64n],
        ["lea-rm", 7n, 12n, 96n],
        ["mov-ri", 1n, 2n],
        ["rep-movsq"],
        ["mov-rm", 2n, 12n, 104n],
        ["cmp-rr", 2n, 0n],
        ["jcc", "ne", "fail_exit"],
        ["align16"],
        ["lea-rip", 3n, "sum_sq"],
        ["mov-ri", 7n, 10n],
        ["call-r", 3n],
        ["cmp-ri", 0n, 385n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 0n, -17n],
        ["cqo"],
        ["mov-ri", 1n, 5n],
        ["idiv-r", 1n],
        ["cmp-ri", 0n, -3n],
        ["jcc", "ne", "fail_exit"],
        ["cmp-ri", 2n, -2n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 0n, 7n],
        ["shl-ri", 0n, 3n],
        ["sar-ri", 0n, 1n],
        ["neg-r", 0n],
        ["cmp-ri", 0n, -28n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 8n, 21930n],
        ["popcnt-rr", 9n, 8n],
        ["cmp-ri", 9n, 8n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 0n, 10n],
        ["mov-mr", 12n, 128n, 0n],
        ["mov-ri", 1n, 5n],
        ["lock-xadd-mr", 12n, 128n, 1n],
        ["cmp-ri", 1n, 10n],
        ["jcc", "ne", "fail_exit"],
        ["mov-rm", 0n, 12n, 128n],
        ["cmp-ri", 0n, 15n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 1n, 20n],
        ["lock-xchg-mr", 12n, 128n, 1n],
        ["cmp-ri", 1n, 15n],
        ["jcc", "ne", "fail_exit"],
        ["mov-ri", 0n, 20n],
        ["mov-ri", 1n, 33n],
        ["lock-cmpxchg-mr", 12n, 128n, 1n],
        ["jcc", "ne", "fail_exit"],
        ["mov-rm", 0n, 12n, 128n],
        ["cmp-ri", 0n, 33n],
        ["jcc", "ne", "fail_exit"],
        ["pause"],
        ["lea-rip", 6n, "msg_ok"],
        ["mov-ri", 1n, 0n],
        ["label", "cp_loop"],
        ["cmp-ri", 1n, 7n],
        ["jcc", "ge", "cp_done"],
        ["movzx-rx8", 0n, 6n, 1n],
        ["mov-xr8", 12n, 1n, 0n],
        ["add-ri", 1n, 1n],
        ["jmp", "cp_loop"],
        ["label", "cp_done"],
        ["mov-ri", 0n, 1n],
        ["mov-ri", 7n, 1n],
        ["mov-rr", 6n, 12n],
        ["mov-ri", 2n, 7n],
        ["syscall"],
        ["mov-ri", 0n, 60n],
        ["mov-ri", 7n, 42n],
        ["syscall"],
        ["label", "fail_exit"],
        ["mov-ri", 0n, 60n],
        ["mov-ri", 7n, 1n],
        ["syscall"],
        ["label", "sum_sq"],
        ["mov-ri", 0n, 0n],
        ["label", "sq_loop"],
        ["cmp-ri", 7n, 0n],
        ["jcc", "le", "sq_done"],
        ["mov-rr", 1n, 7n],
        ["imul-rr", 1n, 7n],
        ["add-rr", 0n, 1n],
        ["sub-ri", 7n, 1n],
        ["jmp", "sq_loop"],
        ["label", "sq_done"],
        ["ret"]
      ],
      [["label", "g_slot"], ["quad-data", 0n], ["label", "msg_ok"], ["ascii", "OK:385\n"], ["align8"]],
      256n
    ]
  );
}

/** True for an exact Wave-T18 borrow head name (lowercased): never a prefix match, so `&rest` and `&open` are not. */
export function xatT18cBorHeadP(s: string): boolean {
  return (
    al_equal(s, "&vec") ||
    (
      al_equal(s, "&map") ||
      (
        al_equal(s, "&record") ||
        (
          al_equal(s, "&strbuf") ||
          (
            al_equal(s, "&i64-vec") ||
            (
              al_equal(s, "&f64-vec") ||
              (al_equal(s, "&f32-vec") || (al_equal(s, "&i32-vec") || al_equal(s, "&u8-vec")))
            )
          )
        )
      )
    )
  );
}

/**
 * Wave-T18 Stage-0 source guard (docs/WAVE-T18-DESIGN.md Section 11.5, borrow part): no compiler module may use a
 * `&` borrow type, so the cold bootstrap never needs to understand one. String literals naming the heads (the
 * compiler's own tables) are not symbols and pass. Returns an error string or nil.
 */
export function xatPhase0T18cBorrowGuard(forms: unknown): unknown {
  return xatT18cGuardLoop([forms]);
}

/** Explicit-stack worker of `xat-phase0-t18c-borrow-guard`: a message naming the offending symbol, or nil. */
export function xatT18cGuardLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    if (pairp(x)) {
      return xatT18cGuardLoop(cons(head(x), cons(tail(x), tail(stk))));
    } else if ((symbolp(x) && (!(x === null)) && al_truthy(xatT18cBorHeadP(stringDowncase(al_str(x)))))) {
      return ("borrow type " + (al_str(x) + " used in a compiler module"));
    } else {
      return xatT18cGuardLoop(tail(stk));
    }
  }
}

/** Self-check of the borrow guard: a `(&vec i64)` parameter is caught, while `&rest`, `&open` and a string are not. */
export function xatPhase0T18cGuardSelfcheck(): unknown {
  if ((xatPhase0T18cBorrowGuard(xaStdParseLisp("(def xa-f ((v (&vec i64))) 0)")) === null)) {
    return "auditor self-check: a (&vec i64) parameter was not caught";
  } else if (al_truthy(xatPhase0T18cBorrowGuard(xaStdParseLisp("(def xa-g (a &rest r) (list a \"&vec\" (quote &open)))")))) {
    return "auditor self-check: &rest, &open or a string literal was taken for a borrow type";
  } else {
    return null;
  }
}

/** Lowercase symbol name string, or nil when `x` is not a non-nil symbol. */
// local
function xatFmSymName(x: unknown): unknown {
  if ((symbolp(x) && (!(x === null)))) {
    return stringDowncase(al_str(x));
  } else {
    return null;
  }
}

/** Collect `(defmacro <name> ...)` inside a `(module <name> <body...>)` form, failing on duplicate `defmacro`. */
// local
function xatFmCollectModDefs(body: unknown, idx: bigint, defs: unknown): unknown {
  if ((!pairp(body))) {
    return cons(true, defs);
  } else {
    const f = head(body);
    const h = (pairp(f) ? xatFmSymName(head(f)) : null);
    if ((al_equal(h, "defmacro") && pairp(tail(f)))) {
      const mn = xatFmSymName(head(tail(f)));
      if ((mn === null)) {
        return xatFmCollectModDefs(tail(body), idx, defs);
      } else if (defs.has(mn)) {
        return cons(
          null,
          ("duplicate defmacro " + mn + " inside module at top-level form #" + al_str(idx) + " (first defined at form #" + al_str((defs.get(mn) ?? null)) + ")")
        );
      } else {
        return xatFmCollectModDefs(tail(body), idx, mapPut(defs, mn, idx));
      }
    } else {
      return xatFmCollectModDefs(tail(body), idx, defs);
    }
  }
}

/** Collect top-level and module-level `(defmacro <name> ...)` first definition indices; fails on duplicate `defmacro`. */
// local
function xatFmCollectDefs(forms: unknown, idx: bigint, defs: unknown): unknown {
  if ((forms === null)) {
    return cons(true, defs);
  } else {
    const f = head(forms);
    const h = (pairp(f) ? xatFmSymName(head(f)) : null);
    if ((al_equal(h, "defmacro") && pairp(tail(f)))) {
      const mn = xatFmSymName(head(tail(f)));
      if ((mn === null)) {
        return xatFmCollectDefs(tail(forms), al_wrap((idx + 1n)), defs);
      } else if (defs.has(mn)) {
        return cons(
          null,
          ("duplicate defmacro " + mn + " at top-level form #" + al_str(idx) + " (first defined at form #" + al_str((defs.get(mn) ?? null)) + ")")
        );
      } else {
        return xatFmCollectDefs(tail(forms), al_wrap((idx + 1n)), mapPut(defs, mn, idx));
      }
    } else if ((al_equal(h, "module") && pairp(tail(f)) && pairp(tail(tail(f))))) {
      const mr = xatFmCollectModDefs(tail(tail(f)), idx, defs);
      if ((head(mr) === null)) {
        return mr;
      } else {
        return xatFmCollectDefs(tail(forms), al_wrap((idx + 1n)), tail(mr));
      }
    } else {
      return xatFmCollectDefs(tail(forms), al_wrap((idx + 1n)), defs);
    }
  }
}

/** Bind parameter names from a `def`/`lambda`/`fn` parameter list (supporting typed `(p T)` and `&rest`) into `env`. */
// local
function xatFmBindParams(ps: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    const pn = (symbolp(p) ? xatFmSymName(p) : ((pairp(p) && symbolp(head(p))) ? xatFmSymName(head(p)) : null));
    if (((pn === null) || al_equal(pn, "&rest"))) {
      return xatFmBindParams(tail(ps), env);
    } else {
      return xatFmBindParams(tail(ps), mapPut(env, pn, true));
    }
  }
}

/** Skip optional `-> <ret>` and `!cap` / `(!cap ...)` effect specs at the start of a `def` body. */
// local
function xatFmSkipDefSig(body: unknown): unknown {
  const b1 = (
    (pairp(body) && al_equal(xatFmSymName(head(body)), "->") && pairp(tail(body)))
      ? tail(tail(body))
      : body
  );
  const h = (pairp(b1) ? head(b1) : null);
  const isEff = (
    (
      symbolp(h) &&
      (
        al_bool((!(h === null))) &&
        (al_bool((al_len(al_str(h)) > 1n)) && al_bool((al_at(al_str(h), 0n) === 33n)))
      )
    ) ||
    (
      pairp(h) &&
      (
        symbolp(head(h)) &&
        (
          al_bool((!(head(h) === null))) &&
          (al_bool((al_len(al_str(head(h))) > 1n)) && al_bool((al_at(al_str(head(h)), 0n) === 33n)))
        )
      )
    )
  );
  if ((al_truthy(isEff) && pairp(tail(b1)))) {
    return tail(b1);
  } else {
    return b1;
  }
}

/** Push every expression in `xs` onto the forward-macro walker stack with `(env . qq-depth)`. */
// local
function xatFmPushAll(xs: unknown, env: unknown, qq: bigint, stk: unknown): unknown {
  if ((!pairp(xs))) {
    return stk;
  } else {
    return xatFmPushAll(tail(xs), env, qq, cons([head(xs), env, qq], stk));
  }
}

/** Push `let` binding init expressions in `env` and collect bound variable names into `env2`. */
// local
function xatFmPushLet(binds: unknown, env: unknown, stk: unknown, env2: unknown): unknown {
  if ((!pairp(binds))) {
    return cons(stk, env2);
  } else {
    const b = head(binds);
    if ((pairp(b) && symbolp(head(b)))) {
      const vn = xatFmSymName(head(b));
      const stk1 = (pairp(tail(b)) ? cons([head(tail(b)), env, 0n], stk) : stk);
      return xatFmPushLet(tail(binds), env, stk1, (al_truthy(vn) ? mapPut(env2, vn, true) : env2));
    } else if (symbolp(b)) {
      const vn = xatFmSymName(b);
      return xatFmPushLet(tail(binds), env, stk, (al_truthy(vn) ? mapPut(env2, vn, true) : env2));
    } else {
      return xatFmPushLet(tail(binds), env, stk, env2);
    }
  }
}

/** Push `let*` binding init expressions sequentially, extending `env` after each binding. */
// local
function xatFmPushLetStar(binds: unknown, env: unknown, stk: unknown): unknown {
  if ((!pairp(binds))) {
    return cons(stk, env);
  } else {
    const b = head(binds);
    if ((pairp(b) && symbolp(head(b)))) {
      const vn = xatFmSymName(head(b));
      const stk1 = (pairp(tail(b)) ? cons([head(tail(b)), env, 0n], stk) : stk);
      return xatFmPushLetStar(tail(binds), (al_truthy(vn) ? mapPut(env, vn, true) : env), stk1);
    } else if (symbolp(b)) {
      const vn = xatFmSymName(b);
      return xatFmPushLetStar(tail(binds), (al_truthy(vn) ? mapPut(env, vn, true) : env), stk);
    } else {
      return xatFmPushLetStar(tail(binds), env, stk);
    }
  }
}

/** Push `cond` clause test and body expressions onto `stk` without treating clause heads as calls. */
// local
function xatFmPushCond(clauses: unknown, env: unknown, stk: unknown): unknown {
  if ((!pairp(clauses))) {
    return stk;
  } else {
    const cl = head(clauses);
    return xatFmPushCond(tail(clauses), env, (pairp(cl) ? xatFmPushAll(cl, env, 0n, stk) : stk));
  }
}

/** Push `case` clause body expressions onto `stk` while skipping quoted key datums. */
// local
function xatFmPushCase(clauses: unknown, env: unknown, stk: unknown): unknown {
  if ((!pairp(clauses))) {
    return stk;
  } else {
    const cl = head(clauses);
    return xatFmPushCase(tail(clauses), env, ((pairp(cl) && pairp(tail(cl))) ? xatFmPushAll(tail(cl), env, 0n, stk) : stk));
  }
}

/** Bind pattern variable names from a `match` pattern (skipping `_`, literals, and constructor heads) into `env`. */
// local
function xatFmBindPatStk(pstk: unknown, env: unknown): unknown {
  if ((pstk === null)) {
    return env;
  } else {
    const p = head(pstk);
    const rest = tail(pstk);
    if ((symbolp(p) && (!(p === null)))) {
      const pn = xatFmSymName(p);
      if (((pn === null) || al_equal(pn, "_") || al_equal(pn, "t") || al_equal(pn, "nil"))) {
        return xatFmBindPatStk(rest, env);
      } else {
        return xatFmBindPatStk(rest, mapPut(env, pn, true));
      }
    } else if (pairp(p)) {
      return xatFmBindPatStk(xatFmPushPatArgs(tail(p), rest), env);
    } else {
      return xatFmBindPatStk(rest, env);
    }
  }
}

/** Push sub-patterns of a compound `match` pattern onto the pattern-binding stack. */
// local
function xatFmPushPatArgs(xs: unknown, pstk: unknown): unknown {
  if ((!pairp(xs))) {
    return pstk;
  } else {
    return xatFmPushPatArgs(tail(xs), cons(head(xs), pstk));
  }
}

/** Push `match` clause bodies onto `stk` with each clause's pattern variables bound in `env`. */
// local
function xatFmPushMatch(clauses: unknown, env: unknown, stk: unknown): unknown {
  if ((!pairp(clauses))) {
    return stk;
  } else {
    const cl = head(clauses);
    if ((pairp(cl) && pairp(tail(cl)))) {
      const env2 = xatFmBindPatStk([head(cl)], env);
      return xatFmPushMatch(tail(clauses), env, xatFmPushAll(tail(cl), env2, 0n, stk));
    } else {
      return xatFmPushMatch(tail(clauses), env, stk);
    }
  }
}

/**
 * Explicit-stack worker checking one top-level form at `idx` for calls to any `defmacro` defined at `def-idx > idx`.
 * Returns `(cons err used)` where `err` is nil on success and `used` tracks hit allowlist keys.
 */
// local
function xatFmWalk(stk: unknown, idx: bigint, caller: string, defs: unknown, allow: unknown, used: unknown): unknown {
  if ((stk === null)) {
    return cons(null, used);
  } else {
    const item = head(stk);
    const rest = tail(stk);
    const ex = al_at(item, 0n);
    const env = al_at(item, 1n);
    const qq = al_at(item, 2n);
    if ((!pairp(ex))) {
      return xatFmWalk(rest, idx, caller, defs, allow, used);
    } else {
      const h = xatFmSymName(head(ex));
      const args = tail(ex);
      if ((qq > 0n)) {
        if (al_equal(h, "quasiquote")) {
          return xatFmWalk((pairp(args) ? cons([head(args), env, al_wrap((qq + 1n))], rest) : rest), idx, caller, defs, allow, used);
        } else if ((al_equal(h, "unquote") || al_equal(h, "unquote-splicing"))) {
          return xatFmWalk((pairp(args) ? cons([head(args), env, al_wrap((qq - 1n))], rest) : rest), idx, caller, defs, allow, used);
        } else {
          return xatFmWalk(cons([head(ex), env, qq], cons([args, env, qq], rest)), idx, caller, defs, allow, used);
        }
      } else if ((al_equal(h, "quote") ||
        al_equal(h, "defmacro") ||
        al_equal(h, "struct") ||
        al_equal(h, "defstruct"))) {
        return xatFmWalk(rest, idx, caller, defs, allow, used);
      } else if (al_equal(h, "quasiquote")) {
        return xatFmWalk((pairp(args) ? cons([head(args), env, 1n], rest) : rest), idx, caller, defs, allow, used);
      } else if ((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local"))) {
        if ((pairp(args) && pairp(tail(args)))) {
          const env2 = xatFmBindParams(head(tail(args)), env);
          const body = xatFmSkipDefSig(tail(tail(args)));
          return xatFmWalk(xatFmPushAll(body, env2, 0n, rest), idx, caller, defs, allow, used);
        } else {
          return xatFmWalk(rest, idx, caller, defs, allow, used);
        }
      } else if ((al_equal(h, "lambda") || al_equal(h, "fn"))) {
        if (pairp(args)) {
          const env2 = xatFmBindParams(head(args), env);
          return xatFmWalk(xatFmPushAll(tail(args), env2, 0n, rest), idx, caller, defs, allow, used);
        } else {
          return xatFmWalk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "let")) {
        if (pairp(args)) {
          if ((symbolp(head(args)) && (!(head(args) === null)) && pairp(tail(args)))) {
            const ln = xatFmSymName(head(args));
            const lr = xatFmPushLet(head(tail(args)), env, rest, (al_truthy(ln) ? mapPut(env, ln, true) : env));
            return xatFmWalk(xatFmPushAll(tail(tail(args)), tail(lr), 0n, head(lr)), idx, caller, defs, allow, used);
          } else {
            const lr = xatFmPushLet(head(args), env, rest, env);
            return xatFmWalk(xatFmPushAll(tail(args), tail(lr), 0n, head(lr)), idx, caller, defs, allow, used);
          }
        } else {
          return xatFmWalk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "let*")) {
        if (pairp(args)) {
          const lr = xatFmPushLetStar(head(args), env, rest);
          return xatFmWalk(xatFmPushAll(tail(args), tail(lr), 0n, head(lr)), idx, caller, defs, allow, used);
        } else {
          return xatFmWalk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "bind")) {
        if ((pairp(args) && pairp(tail(args)))) {
          const env2 = xatFmBindParams(head(args), env);
          const stk1 = cons([head(tail(args)), env, 0n], rest);
          return xatFmWalk(xatFmPushAll(tail(tail(args)), env2, 0n, stk1), idx, caller, defs, allow, used);
        } else {
          return xatFmWalk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "cond")) {
        return xatFmWalk(xatFmPushCond(args, env, rest), idx, caller, defs, allow, used);
      } else if (al_equal(h, "case")) {
        if (pairp(args)) {
          const stk1 = cons([head(args), env, 0n], xatFmPushCase(tail(args), env, rest));
          return xatFmWalk(stk1, idx, caller, defs, allow, used);
        } else {
          return xatFmWalk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "match")) {
        if (pairp(args)) {
          const stk1 = cons([head(args), env, 0n], xatFmPushMatch(tail(args), env, rest));
          return xatFmWalk(stk1, idx, caller, defs, allow, used);
        } else {
          return xatFmWalk(rest, idx, caller, defs, allow, used);
        }
      } else if (((!(h === null)) && defs.has(h) && (!env.has(h)) && (idx < (defs.get(h) ?? null)))) {
        const akey = (caller + ":" + h);
        if ((al_truthy(allow) && allow.has(akey))) {
          return xatFmWalk(xatFmPushAll(args, env, 0n, rest), idx, caller, defs, allow, mapPut(used, akey, true));
        } else {
          return cons(
            ("forward macro call (" + h + ") in " + caller + " (top-level form #" + al_str(idx) + ") before (defmacro " + h + " ...) at form #" + al_str((defs.get(h) ?? null))),
            used
          );
        }
      } else {
        const stk1 = (pairp(head(ex)) ? cons([head(ex), env, 0n], rest) : rest);
        return xatFmWalk(xatFmPushAll(args, env, 0n, stk1), idx, caller, defs, allow, used);
      }
    }
  }
}

/** Extract a human-readable top-level caller name for diagnostics. */
// local
function xatFmCallerName(f: unknown, idx: bigint): string {
  const h = (pairp(f) ? xatFmSymName(head(f)) : null);
  if (((al_equal(h, "def") ||
      al_equal(h, "def-") ||
      al_equal(h, "defun") ||
      al_equal(h, "defun-local")) &&
    pairp(tail(f)))) {
    const hdr = head(tail(f));
    if (symbolp(hdr)) {
      return al_str(hdr);
    } else if ((pairp(hdr) && symbolp(head(hdr)))) {
      return al_str(head(hdr));
    } else {
      return ("top-level#" + al_str(idx));
    }
  } else {
    return ("top-level#" + al_str(idx));
  }
}

/** Verify every key in `allow` was exercised by the scan so stale allowlist entries fail closed as a ratchet. */
// local
function xatFmCheckStaleAllow(keys: unknown, used: unknown): unknown {
  if ((keys === null)) {
    return null;
  } else {
    const k = head(keys);
    if ((!used.has(k))) {
      return ("stale forward-macro allowlist entry: " + k + " (remove from allowlist)");
    } else {
      return xatFmCheckStaleAllow(tail(keys), used);
    }
  }
}

/** Scan all top-level forms in order, failing on any forward macro invocation or stale allowlist entry. */
// local
function xatFmScanForms(forms: unknown, idx: bigint, defs: unknown, allow: unknown, used: unknown): unknown {
  if ((forms === null)) {
    if (al_truthy(allow)) {
      return xatFmCheckStaleAllow(mapKeys(allow), used);
    } else {
      return null;
    }
  } else {
    const f = head(forms);
    const caller = xatFmCallerName(f, idx);
    const wr = xatFmWalk([[f, new Map(), 0n]], idx, caller, defs, allow, used);
    if (al_truthy(head(wr))) {
      return head(wr);
    } else {
      return xatFmScanForms(tail(forms), al_wrap((idx + 1n)), defs, allow, tail(wr));
    }
  }
}

/** Run the forward-macro ordering guard with an optional allowlist (ratcheted for stale entries). */
// local
function xatFmRunGuard(rawForms: unknown, allow: unknown): unknown {
  const dr = xatFmCollectDefs(rawForms, 0n, new Map());
  if ((head(dr) === null)) {
    return tail(dr);
  } else if ((al_len(tail(dr)) === 0n)) {
    if (al_truthy(allow)) {
      return xatFmCheckStaleAllow(mapKeys(allow), new Map());
    } else {
      return null;
    }
  } else {
    return xatFmScanForms(rawForms, 0n, tail(dr), allow, new Map());
  }
}

/**
 * Phase 0 static forward-macro ordering guard (strict, zero allowlist): every call to a `defmacro` must appear
 * after its `(defmacro ...)` definition so cold Stage-0 bootstrap never fails where warm Stage-2 passes.
 */
export function xatPhase0ForwardMacroGuard(rawForms: unknown): unknown {
  return xatFmRunGuard(rawForms, null);
}

/** Compiler-tree wrapper for `xat-phase0-forward-macro-guard`: strictly zero waivers (`nil` allowlist). */
export function xatPhase0ForwardMacroGuardCompiler(rawForms: unknown): unknown {
  return xatFmRunGuard(rawForms, null);
}

/**
 * Self-check of the forward-macro ordering guard covering post-def use, forward use, lexical shadowing,
 * struct/match/named-let forms, quote/quasiquote data, duplicate defmacro (top & module), and stale allowlist.
 */
export function xatPhase0ForwardMacroSelfcheck(): unknown {
  const okPost = "(defmacro xa-m (x) x) (def xa-f (a) (xa-m a))";
  const badFwd = "(def xa-f (a) (xa-m a)) (defmacro xa-m (x) x)";
  const okShadow = "(def xa-f (xa-m) (xa-m 1)) (def xa-g (x) (let ((xa-m x)) (xa-m 1))) (def xa-h (x) (let* ((xa-m x)) (xa-m 1))) (def xa-k () (lambda (xa-m) (xa-m 1))) (defmacro xa-m (x) x)";
  const okForms = "(struct xa-s (xa-m i64)) (defstruct xa-s2 (xa-m i64)) (def xa-f (v) (match v ((Some xa-m) (xa-m 1)))) (def xa-g () (let xa-m ((n 0)) (if (= n 0) 0 (xa-m 0)))) (defmacro xa-m (x) x)";
  const okQuote = "(def xa-f () (list '(xa-m 1) `(xa-m 2))) (defmacro xa-m (x) x)";
  const badUnq = "(def xa-f () `(ok ,(xa-m 1))) (defmacro xa-m (x) x)";
  const badDup = "(defmacro xa-m (x) x) (defmacro xa-m (x) x)";
  const badMdup = "(module M (defmacro xa-m (x) x) (defmacro xa-m (y) y))";
  if (al_truthy(xatPhase0ForwardMacroGuard(xaStdParseLisp(okPost)))) {
    return "forward-macro self-check: valid post-defmacro use was rejected";
  } else if ((xatPhase0ForwardMacroGuard(xaStdParseLisp(badFwd)) === null)) {
    return "forward-macro self-check: forward macro call before defmacro was not caught";
  } else if (al_truthy(xatPhase0ForwardMacroGuard(xaStdParseLisp(okShadow)))) {
    return "forward-macro self-check: lexically shadowed macro name was falsely rejected";
  } else if (al_truthy(xatPhase0ForwardMacroGuard(xaStdParseLisp(okForms)))) {
    return "forward-macro self-check: struct/match/named-let binding was falsely rejected";
  } else if (al_truthy(xatPhase0ForwardMacroGuard(xaStdParseLisp(okQuote)))) {
    return "forward-macro self-check: quoted/quasiquoted macro name was falsely rejected";
  } else if ((xatPhase0ForwardMacroGuard(xaStdParseLisp(badUnq)) === null)) {
    return "forward-macro self-check: unquoted forward macro call inside quasiquote was not caught";
  } else if ((xatPhase0ForwardMacroGuard(xaStdParseLisp(badDup)) === null)) {
    return "forward-macro self-check: duplicate defmacro was not caught";
  } else if ((xatPhase0ForwardMacroGuard(xaStdParseLisp(badMdup)) === null)) {
    return "forward-macro self-check: duplicate defmacro inside module was not caught";
  } else if ((xatFmRunGuard(xaStdParseLisp(okPost), new Map<any, any>([["xa-f:xa-m", true]])) === null)) {
    return "forward-macro self-check: stale allowlist entry was not caught";
  } else {
    return null;
  }
}

