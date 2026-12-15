// [Alien pure view (go) | 41 fns, 0 structs | 13 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
	}
}
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Round-6 soundness & regression suite: intra-clause `(or ...)` V-05 bypass rejection, exact impure op names
// (`Node` ADT variant), n-ary subtraction, `(pair A B)` cons, bidirectional `if` ADT inference, empty `case` keys,
// `cond`/`case` list fallthrough, and multi-field nested `(or ...)` ADT exhaustiveness.
// !caps: (!io !try)
func xanStR6SoundnessAndRegressions() any {
	okSrc := alCat("(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n", "(def tree-leaf-p ((t0 (Tree i64))) -> i64 (ensures (or (= result 0) (= result 1))) (match t0 ((Leaf _) 1) ((Node _ _) 0)))\n", "(type IntOp (fn (i64) i64))\n", "(type BinOp (fn (i64 i64) i64))\n", "(def keep-pair-fn ((f IntOp) (g BinOp)) -> (pair IntOp BinOp) (cons f g))\n", "(def cond-list ((x i64)) -> (list i64) (ensures (>= (len result) 0)) (cond ((> x 0) (list x))))\n", "(def case-list ((x i64)) -> (list i64) (ensures (>= (len result) 0)) (case x (1 (list x)) (() (list 9))))\n", "(data (OptR6 a) (NoneR6) (SomeR6 (v a)))\n", "(def phantom-let ((x i64)) -> (OptR6 i64) (let ((o (if (> x 0) (NoneR6) (SomeR6 x)))) o))\n", "(data ColR6 (RedR6) (GreenR6) (BlueR6))\n", "(data WrapR6 (WrR6 (c ColR6) (n i64)))\n", "(def wrap-score ((w WrapR6)) -> i64 (ensures (and (>= result 0) (<= result 2)))\n", "  (match w ((WrR6 (or RedR6 GreenR6) n) :when (> n 0) 2) ((WrR6 (or RedR6 GreenR6) _) 1) ((WrR6 BlueR6 _) 0)))\n", "(def sub3 ((a i64) (b i64) (c i64)) -> i64\n", "  (requires (and (>= a 0) (<= a 100) (>= b 0) (<= b 100) (>= c 0) (<= c 100)))\n", "  (ensures (= result (- (- a b) c))) (- a b c))\n")
	okR := xanVerifySource(okSrc)
	badSrcs := []any{
		"(data ColE (RedE) (BlueE)) (data (QuadE a) (MkQE (c a) (d ColE) (u i64) (v i64))) (def evil ((q (QuadE ColE))) -> i64 (ensures (= result 1)) (match q ((MkQE c _ _ _) (match (MkQE c (RedE) 1 0) ((or (MkQE RedE RedE x _) (MkQE BlueE RedE x _) (MkQE _ _ _ x)) x)))))",
		"(data ColE (RedE) (BlueE)) (data (TrioE a) (MkTE (c a) (u i64) (v i64))) (def evil2 ((tr (TrioE ColE))) -> i64 (ensures (= result 1)) (match tr ((MkTE c _ _) (match (MkTE c 1 0) ((or (MkTE RedE x _) (MkTE BlueE x _) (MkTE _ _ x)) x)))))",
		"(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil3 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((or (MkBE RedE) (MkBE BlueE) _) 1)))",
		"(data ColE (RedE) (BlueE)) (data (BoxE a) (MkBE (c a))) (def evil4 ((b (BoxE ColE))) -> i64 (ensures (= result 1)) (match b ((MkBE (or RedE BlueE _)) 1)))",
		"(data ColR6 (RedR6) (GreenR6) (BlueR6)) (data WrapR6 (WrR6 (c ColR6) (n i64))) (def bad-wrap ((w WrapR6)) -> i64 (match w ((WrR6 (or RedR6 GreenR6) _) 1)))",
	}
	badR := xanStAllRejected(badSrcs, 0)
	ok := alAnd(alHead(okR), func() any { return alHead(badR) })
	return xanStReport(
		"r6-soundness-and-regressions",
		ok,
		func() any {
			if alTruthy(ok) {
				v := alTail(okR)
				return alCat("defuns=", alStr(alAt(v, 0)), " specs=", alStr(alAt(v, 1)), " ", xanStRejCount(badR, badSrcs))
			} else if (alHead(okR) == nil) {
				return alCat("positive suite failed: ", alStr(alTail(okR)))
			} else {
				return alTail(badR)
			}
		}(),
	)
}

// Verify typed let/let*/par-let bindings (plain, !unique, with-arena, aliased, and module-qualified) and reject invalid let types.
// !caps: (!io !try)
func xanStTypedLets() any {
	okSrc := alCat("(type Pos i64)\n", "(def (typed-id a) ((x a)) -> a (let (((y a) x)) y))\n", "(def typed-let-any () -> i64 (let (((unused any) (typed-id 1))) 0))\n", "(module tm\n", "  (export wrap-id Box)\n", "  (struct Box (v i64))\n", "  (def wrap-id ((n i64 (>= n 0))) -> (i64 (>= result 0))\n", "    (let (((a i64) n)) a)))\n", "(module tm2\n", "  (import tm)\n", "  (export gid gid-imp)\n", "  (struct a (x i64))\n", "  (def (gid a) ((v a)) -> a\n", "    (let (((y a) v)) y))\n", "  (def (gid-imp Box) ((v Box)) -> Box\n", "    (if t (let* (((y Box) v)) y) v)))\n", "(import tm)\n", "(import tm2)\n", "(def typed-let-mod-gen ((n i64)) -> (i64 (= result n))\n", "  (gid-imp (gid n)))\n", "(def typed-let-i64 ((n i64 (and (>= n 0) (<= n 1000)))) -> (i64 (>= result 1))\n", "  (let (((a Pos) (+ n 1)))\n", "    (let* (((b i64) (+ a 1)))\n", "      (par-let (((c i64) a) ((d i64) b))\n", "        (+ (wrap-id c) (- d b))))))\n", "(def arena-typed-let ((n i64 (and (>= n 1) (<= n 1024)))) -> (i64 (= result n))\n", "  (with-arena\n", "    (let* (((v0 !i64-vec) (i64-vec-make n 0))\n", "           ((v1 !i64-vec) (i64-vec-set v0 0 42)))\n", "      (i64-vec-len v1))))\n")
	okR := xanVerifySource(okSrc)
	badSrcs := []any{
		"(def f () (let (((x i64) \"bad\")) 0))",
		"(def f () -> i64 (let (((x i64) \"bad\")) 0))",
		"(def f () -> i64 (let* (((x i64) 1) ((x str) x)) 0))",
		"(def f () -> i64 (par-let (((x i64) 1) ((y str) 2)) x))",
		"(def f ((n i64)) -> i64 (let (((x NoSuchType) n)) x))",
		"(def f ((v (vec i64))) -> i64 (let (((x (!vec !vec)) v)) 0))",
		"(def f ((n i64)) -> i64 (let (((x i64 extra) n)) x))",
	}
	badR := xanStAllRejected(badSrcs, 0)
	ok := alAnd(alHead(okR), func() any { return alHead(badR) })
	return xanStReport(
		"typed-let-bindings",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("typed let/let*/par-let/!unique/with-arena proved, invalid let types and RHS mismatches rejected=", alStr(alTail(badR)), "/", alStr(xanProperListLen(badSrcs)))
			} else if (alHead(okR) == nil) {
				return alCat("valid typed-let suite failed: ", alStr(alTail(okR)))
			} else {
				return alTail(badR)
			}
		}(),
	)
}

// Verify Wave-8 verifier bug fixes: unguarded def (values ...), bare lambda params, unannotated lambda returns,
// effectful typed-let auditing, T7 --equiv-orig (values/tuple/fn/!e), and (? T) cond/and/or narrowing.
// !caps: (!io !try)
func xanStW8BugFixes() any {
	okSrc := alCat("(def good-1v ((x i64)) -> (values i64) (requires (< x 100)) (values (+ x 1)))\n", "(def good-mv ((x i64)) -> (values i64 str) (values x \"ok\"))\n", "(def good-lam-mv ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) 0)))\n", "(def mk-typed () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (if (> x 1152921504606846975) (/ 1 0) (fx+ x 0))))\n", "(def mk-valid-unann () -> (fn (i64) i64) (lambda ((x i64)) (fx+ x 0)))\n", "(def eff-shadow () -> i64 !io (let (((lambda (fn (i64) i64)) (lambda ((z i64)) -> i64 z))) (lambda 2)))\n", "(def f-cond-opt ((x i64)) -> (? i64) (cond ((> x 0) x)))\n", "(def f-and-val ((x (? i64))) -> bool (and (not (null x)) (> x 0)))\n", "(def f-or-val ((x (? i64))) -> bool (or (null x) (> x 0)))\n", "(def f-or-cond ((x (? i64))) -> i64 (if (or (null x) (> x 0)) 1 0))\n", "(def f-or-else ((x (? i64)) (y (? i64))) -> i64 (if (or (null x) (null y)) 0 (if (and (< x 100) (< y 100) (> x -100) (> y -100)) (+ x y) 0)))\n")
	okR := xanVerifySource(okSrc)
	badSrcs := []any{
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
		"(def bad-or-bool ((b (? bool))) -> bool (or (null b) (equal b t)))",
	}
	badR := xanStAllRejected(badSrcs, 0)
	eqGood := []any{
		alCons("(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 0) \"ok\"))\n(def f-tup ((n i64)) -> (tuple i64 str) (vec (fx+ n 0) \"ok\"))", "(def f-val ((n i64)) -> (values i64 str) (values n \"ok\"))\n(def f-tup ((n i64)) -> (tuple i64 str) (vec n \"ok\"))"),
		alCons("(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 0)))", "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 n))"),
		alCons("(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))", "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e n)"),
	}
	eqBad := []any{
		alCons("(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 0) \"ok\"))", "(def f-val ((n i64)) -> (values i64 str) (values (fx+ n 1) \"ok\"))"),
		alCons("(def f-tup ((n i64)) -> (tuple i64 str) (vec (fx+ n 0) \"ok\"))", "(def f-tup ((n i64)) -> (tuple i64 str) (vec n \"bad\"))"),
		alCons("(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 0)))", "(def lam-f ((n i64)) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (fx+ n 1)))"),
		alCons("(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))", "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 1))"),
		alCons("(def (eff-imp !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (funcall g (fx+ n 0)))", "(def (eff-imp !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (funcall g n))"),
		alCons("(type Foo i64)\n(def (f !e) ((n i64)) -> (fn (i64) i64) !e (lambda ((x Foo)) -> i64 0))", "(type Foo any)\n(def (f !e) ((n i64)) -> (fn (i64) i64) !e (lambda ((x Foo)) -> i64 (if (> x 1152921504606846975) (/ 1 0) 0)))"),
	}
	eqFail := xanStEquivSuiteFail(
		eqGood,
		eqBad,
		"eq",
		"an invalid T7 equivalence was unexpectedly accepted",
		1,
	)
	ok := alAnd(
		alHead(okR),
		func() any {
			return alAnd(alHead(badR), func() any { return (eqFail == nil) })
		},
	)
	return xanStReport(
		"w8-bug-fixes",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("positive=ok ", xanStRejCount(badR, badSrcs), xanStEquivCounts(eqGood, eqBad))
			} else if (alHead(okR) == nil) {
				return alCat("positive suite failed: ", alStr(alTail(okR)))
			} else if (alHead(badR) == nil) {
				return alTail(badR)
			} else {
				return eqFail
			}
		}(),
	)
}

// Self-test table chunk 1/2 of xan-st-t9a-unions-pid-rest ok-src (source lines).
// local
func xanStT9aUnionsPidRestOkSrc1() any {
	return alCat("(type IntPid (pid i64))\n", "(type (BoxPid m) (pid m))\n", "(struct Worker (w (pid i64)) (id i64))\n", "(data Target (TNone) (TWorker (wp (pid i64))))\n", "(def pid-id ((p (pid i64))) -> IntPid p)\n", "(def pid-opt ((p (? (pid i64)))) -> (? (pid i64)) (if (null p) nil p))\n", "(def pid-union-msg ((p (pid (or i64 str)))) -> (pid (or str i64)) p)\n", "(def pid-list-msg ((p (pid (list i64)))) -> (pid (list i64)) p)\n", "(def (pid-poly m) ((p (pid m))) -> (BoxPid m) p)\n", "(def pid-let-bind ((p (pid i64))) -> (pid i64)\n", "  (let (((q (pid i64)) p))\n", "    (bind ((r (pid i64)) (n i64)) (values q 1) r)))\n", "(def pid-lam () -> (fn ((pid i64)) (pid i64))\n", "  (lambda ((p (pid i64))) -> (pid i64) p))\n", "(def pid-struct ((p (pid i64))) -> i64\n", "  (ensures (= result 7))\n", "  (let ((wk (make-worker p 7))) (worker-id wk)))\n", "(def pid-data ((tgt Target)) -> i64\n", "  (match tgt (TNone 0) ((TWorker p) 1)))\n", "(def pid-narrow ((x (or (pid i64) i64))) -> i64\n", "  (if (pidp x) 1 (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def pid-opt-narrow ((x (? (pid i64)))) -> i64\n", "  (if (pidp x) 1 (if (null x) 0 (/ 1 0))))\n", "(type Atom (or i64 str sym))\n", "(type (Either a b) (or a b))\n", "(type (Maybe a) (or a nil))\n", "(type FlatU (or i64 (or str sym)))\n", "(type CollI (or i64 i64))\n", "(type CollInt (or i64 fixnum))\n", "(struct Cell (v (or i64 str)))\n", "(data UBox (UVal (v (or i64 str))))\n", "(def u-from-int ((n i64)) -> (or i64 str) n)\n", "(def u-from-str ((s str)) -> (or i64 str) s)\n", "(def u-reorder ((x (or i64 str))) -> (or str i64) x)\n", "(def u-flat ((x FlatU)) -> Atom x)\n", "(def u-widen ((x (or i64 str))) -> Atom x)\n", "(def u-collapse-i ((x CollI) (y CollInt)) -> i64\n", "  (requires (and (>= x 0) (< x 100) (>= y 0) (< y 100)))\n", "  (ensures (= result (+ x y)))\n", "  (+ x y))\n", "(def u-maybe-opt ((x (Maybe i64))) -> (? i64) x)\n", "(def u-opt-maybe ((x (? i64))) -> (or nil i64) x)\n", "(def u-opt-union ((x (or (? i64) str))) -> (? (or i64 str)) x)\n", "(def u-nil-union ((x (or i64 str nil))) -> (or (? i64) str) x)\n", "(def u-let-bind ((x (or i64 str))) -> (or i64 str)\n", "  (let (((y (or i64 str)) x))\n", "    (bind ((z (or i64 str)) (k i64)) (values y 1) z)))\n", "(def u-lam () -> (fn ((or i64 str)) i64)\n", "  (lambda ((x (or i64 str))) -> i64 (if (stringp x) (len x) 0)))\n", "(def u-struct-data ((x (or i64 str))) -> i64\n", "  (let ((c (make-cell x)) (b (UVal x)))\n", "    (match b ((UVal v) 1))))\n", "(def n-if-num ((x (or i64 str))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (numberp x)\n", "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)\n", "    (len x)))\n", "(def n-if-str ((x (or i64 str))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (stringp x)\n", "    (len x)\n", "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-if-not ((x (or i64 str))) -> i64\n", "  (if (not (numberp x)) (len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-if-sym ((x (or i64 sym))) -> i64\n", "  (if (symbolp x)\n", "    (if (eq x 'ok) 1 2)\n", "    (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-cond-tri ((x Atom)) -> i64\n", "  (ensures (>= result 0))\n", "  (cond\n", "    ((numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0))\n", "    ((stringp x) (len x))\n", "    ((symbolp x) (if (eq x 'a) 1 2))\n", "    (t (/ 1 0))))\n", "(def n-and-chain ((x Atom)) -> bool\n", "  (and (not (stringp x)) (not (symbolp x)) (> x 0)))\n", "(def n-or-demorgan ((x Atom)) -> bool\n", "  (or (stringp x) (symbolp x) (> x 0)))\n", "(def n-or-not ((x (or i64 str))) -> bool\n", "  (or (not (numberp x)) (> x 0)))\n", "(def n-opt-union-null ((x (or i64 str nil))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (null x)\n", "    0\n", "    (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x))))\n", "(def n-opt-union-direct ((x (or i64 str nil))) -> i64\n", "  (ensures (>= result 0))\n", "  (cond\n", "    ((numberp x) 1)\n", "    ((stringp x) (len x))\n", "    ((null x) 0)\n", "    (t (/ 1 0))))\n", "(def n-pair-int ((x (or (pair i64 str) i64))) -> i64\n", "  (if (pairp x) 1 (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-list-str ((x (or (list i64) str))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (pairp x) (len x) (if (stringp x) (len x) (len x))))\n", "(def n-vec-int ((x (or (vec i64) i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (vecp x) (vec-len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-i64vec-int ((x (or i64-vec i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (i64-vecp x) (i64-vec-len x) (if (and (>= x 0) (< x 100)) (+ x 1) 0)))\n", "(def n-req-narrow ((x (or i64 str))) -> i64\n", "  (requires (and (numberp x) (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n")
}

// Self-test table chunk 2/2 of xan-st-t9a-unions-pid-rest ok-src (source lines).
// local
func xanStT9aUnionsPidRestOkSrc2() any {
	return alCat("  (+ x 1))\n", "(def n-either ((x (Either i64 str))) -> i64\n", "  (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x)))\n", "(type IntList (list i64))\n", "(def rest-typed ((tag str) &rest (xs (list i64))) -> i64 !io (print tag) 0)\n", "(def rest-only (&rest (xs (list str))) -> i64 !io 0)\n", "(def rest-alias ((a i64) &rest (xs IntList)) -> i64 !io a)\n", "(def rest-bare-list (&rest (xs list)) -> i64 !io 0)\n", "(def rest-untyped (a &rest xs) !io a)\n", "(def rest-lam-eff () -> i64 !io\n", "  (let ((f (lambda ((a i64) &rest (xs (list str))) -> i64 a))) 0))\n", "(def rest-syn-or (&rest (xs (or (list i64) (list fixnum)))) -> i64 !io 0)\n", "(def (pid-eff-or !e) ((p (pid (or (fn (i64) i64 !e) i64)))) -> (pid (or (fn (i64) i64 !e) i64)) !e p)\n", "(def (list-eff-or !e) ((xs (list (or (fn (i64) i64 !e) i64)))) -> (list (or (fn (i64) i64 !e) i64)) xs)\n", "(module t9am\n", "  (export Msg MsgPid MBox handle-msg log-msgs box-or pid-ref-or)\n", "  (type Msg (or i64 str))\n", "  (type MsgPid (pid Msg))\n", "  (struct (MBox a) (v a))\n", "  (def m-ok () -> bool t)\n", "  (def box-or ((msg (MBox (or Msg str)))) -> (MBox (or Msg str)) msg)\n", "  (def pid-ref-or ((p pid)) -> (pid (or (m-ok) (= 1 1))) p)\n", "  (def handle-msg ((m Msg)) -> i64\n", "    (ensures (>= result 0))\n", "    (if (stringp m) (len m) (if (and (>= m 0) (< m 100)) (+ m 1) 0)))\n", "  (def log-msgs ((p MsgPid) &rest (ms (list Msg))) -> i64 !io 0))\n", "(import t9am :as m9)\n", "(def use-m9 ((m m9/Msg) (p m9/MsgPid)) -> i64\n", "  (ensures (>= result 0))\n", "  (m9/handle-msg m))\n")
}

// Assemble the ok-src table of xan-st-t9a-unions-pid-rest from its ordered chunks.
// local
func xanStT9aUnionsPidRestOkSrc() any {
	return alCat(xanStT9aUnionsPidRestOkSrc1(), xanStT9aUnionsPidRestOkSrc2())
}

// Self-test table: the bad-srcs binding of xan-st-t9a-unions-pid-rest.
// local
func xanStT9aUnionsPidRestBadSrcs() any {
	return []any{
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
		"(module mrest (def bad () -> i64 (let ((&rest 1)) 0)))",
	}
}

// Test 18: Wave-T9A (pid M), (or T1 T2 ...) unions + flow-sensitive narrowing, and &rest (xs (list T)) validation.
// !caps: (!io !try)
func xanStT9aUnionsPidRest() any {
	okSrc := xanStT9aUnionsPidRestOkSrc()
	okR := xanVerifySource(okSrc)
	badSrcs := xanStT9aUnionsPidRestBadSrcs()
	badR := xanStAllRejected(badSrcs, 0)
	eqGood := []any{
		alCons("(def f ((x (or i64 (or str sym)))) -> (or i64 str sym) x)", "(def f ((x (or i64 str sym))) -> (or (or i64 str) sym) x)"),
		alCons("(def f ((x (or i64 nil))) -> (or nil i64) (if (null x) nil x))", "(def f ((x (? i64))) -> (? i64) (if (null x) nil x))"),
		alCons("(def f ((x (or i64 i64))) -> i64 (requires (and (>= x 0) (< x 100))) (+ x 0))", "(def f ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) x)"),
		alCons("(def f ((x (or i64 str))) -> i64 (if (numberp x) (fx+ x 0) (len x)))", "(def f ((x (or i64 str))) -> i64 (if (stringp x) (len x) x))"),
		alCons("(def f ((x (or i64 fixnum))) -> i64 x)", "(def f ((x i64)) -> i64 x)"),
	}
	eqBad := []any{
		alCons("(def f ((x (or i64 str))) -> (or i64 str) x)", "(def f ((x (or i64 sym))) -> (or i64 sym) x)"),
		alCons("(def f ((x (or i64 str))) -> i64 (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 0) 0) (len x)))", "(def f ((x (or i64 str))) -> i64 (if (numberp x) (if (and (>= x 0) (< x 100)) (+ x 1) 0) (len x)))"),
		alCons("(def f ((p (pid i64))) -> (pid i64) p)", "(def f ((p (pid str))) -> (pid str) p)"),
		alCons("(def f ((xs (list i64))) -> i64 !io 0)", "(def f (&rest (xs (list i64))) -> i64 !io 0)"),
		alCons("(def f ((a i64)) -> i64 (if (symbolp (= a 0)) 1 0))", "(def f ((a i64)) -> i64 0)"),
	}
	eqFail := xanStEquivSuiteFail(
		eqGood,
		eqBad,
		"eq",
		"an invalid T9A equivalence was unexpectedly accepted",
		1,
	)
	ok := alAnd(
		alHead(okR),
		func() any {
			return alAnd(alHead(badR), func() any { return (eqFail == nil) })
		},
	)
	return xanStReport(
		"t9a-unions-pid-rest",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("positive=ok ", xanStRejCount(badR, badSrcs), xanStEquivCounts(eqGood, eqBad))
			} else if (alHead(okR) == nil) {
				return alCat("positive suite failed: ", alStr(alTail(okR)))
			} else if (alHead(badR) == nil) {
				return alTail(badR)
			} else {
				return eqFail
			}
		}(),
	)
}

// Self-test table: the ok-src binding of xan-st-t9b-eff-data-and-len-vecs.
// local
func xanStT9bEffDataAndLenVecsOkSrc() any {
	return alCat("(type (Handler !e) (fn (i64) i64 !e))\n", "(type Vec4 (i64-vec 4))\n", "(struct (Router !e) (handler (fn (i64) i64 !e)) (tag i64))\n", "(struct (Slot a !e) (h (fn (a) a !e)) (n i64))\n", "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n", "(def (r-tag !e) ((r (Router !e))) -> i64 (ensures (= result (Router-tag r))) (Router-tag r))\n", "(def r-tag-io ((r (Router !io))) -> i64 (Router-tag r))\n", "(def r-tag-pure ((r (Router ()))) -> i64 (Router-tag r))\n", "(def (r-mk !e) ((h (Handler !e))) -> (Router !e) (make-Router h 7))\n", "(def (p-mk !e) () -> (Pipe i64 !e) (PNone))\n", "(def h-io ((h (Handler !io))) -> i64 1)\n", "(def (read-slot-n !e) ((p (Slot i64 !e))) -> i64 (Slot-n p))\n", "(def (pipe-tag !e) ((p (Pipe i64 !e))) -> i64\n", "  (ensures (>= result 0))\n", "  (match p ((PNone) 0) ((PStep f) 1)))\n", "(def len-i64 ((v (i64-vec 4))) -> i64 (ensures (= result 4)) (i64-vec-len v))\n", "(def get-u8 ((v (u8-vec 4))) -> i64\n", "  (ensures (and (>= result 0) (<= result 255)))\n", "  (u8-vec-ref v 3))\n", "(def sum-i32 ((v (i32-vec 2))) -> i64 (+ (i32-vec-ref v 0) (i32-vec-ref v 1)))\n", "(def third ((v (vec i64 3))) -> i64 (vec-ref v 2))\n", "(def uniq-len ((v (!i64-vec 8))) -> i64 (ensures (= result 8)) (i64-vec-len v))\n", "(def uniq-vec ((v (!vec i64 3))) -> i64 (ensures (= result 3)) (vec-len v))\n", "(def zero-len ((v (i64-vec 0))) -> i64 (ensures (= result 0)) (i64-vec-len v))\n", "(def big-ok ((v (u8-vec 1048576))) -> i64 (ensures (= result 1048576)) (u8-vec-len v))\n", "(def alias-len ((v Vec4)) -> i64 (ensures (= result 4)) (i64-vec-len v))\n", "(def eff-len ((v (i64-vec 4))) -> i64 !io (i64-vec-len v))\n", "(def mk4 () -> (i64-vec 4) (i64-vec-make 4 0))\n", "(def chain () -> i64 (ensures (= result 4)) (len-i64 (mk4)))\n", "(module t9bm\n", "  (export Gate Gate-tag gate-sum)\n", "  (struct (Gate !e) (h (fn (i64) i64 !e)) (tag i64))\n", "  (def gate-sum ((v (u8-vec 2))) -> i64\n", "    (ensures (>= result 0))\n", "    (+ (u8-vec-ref v 0) (u8-vec-ref v 1))))\n", "(import t9bm :as g9)\n", "(def use-g9 ((v (u8-vec 2))) -> i64 (ensures (>= result 0)) (g9/gate-sum v))\n", "(def use-gate ((r (g9/Gate !io))) -> i64 (g9/Gate-tag r))\n", "(struct (Two !a !b) (f (fn (i64) i64 !a)) (g (fn (i64) i64 !b)))\n", "(def (two-same !a !b) ((x (Two !a !b))) -> (fn (i64) i64 !a) (Two-f x))\n", "(def two-mk-io ((h (fn (i64) i64 !io))) -> (Router !io) (make-Router h 1))\n", "(def two-pure ((r (Router ()))) -> (fn (i64) i64) (Router-handler r))\n", "(type (WrapEff !e) (fn (i64) i64 (!io !e)))\n", "(type (WrapEff2 !e) (Handler (!io !e)))\n", "(def wrap-eff-pure ((h (WrapEff !pure))) -> (fn (i64) i64 !io) h)\n", "(def wrap-eff-empty ((h (WrapEff ()))) -> (fn (i64) i64 !io) h)\n", "(def wrap-eff-list ((h (WrapEff (!fs !net)))) -> (fn (i64) i64 (!io !fs !net)) h)\n", "(def wrap-eff2-pure ((h (WrapEff2 !pure))) -> (fn (i64) i64 !io) h)\n")
}

// Self-test table: the bad-srcs binding of xan-st-t9b-eff-data-and-len-vecs.
// local
func xanStT9bEffDataAndLenVecsBadSrcs() any {
	return []any{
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
		alCat("(struct (Two !a !b) (f (fn (i64) i64 !a)) (g (fn (i64) i64 !b)))", " (def (p !a !b) ((x (Two !b !a))) -> (fn (i64) i64 !a) (Two-f x))"),
		alCat("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))", " (def (f !e) ((r (Router !io))) -> (fn (i64) i64 !e) (Router-h r))"),
		alCat("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))", " (def bad ((r (Router !io))) -> (fn (i64) i64) (Router-h r))"),
		alCat("(struct (Router !e) (h (fn (i64) i64 !e)) (tag i64))", " (def bad ((h (fn (i64) i64 !io))) -> (Router ()) (make-Router h 1))"),
		alCat("(struct (Router !e) (h (fn (i64) i64 !e)))", " (def (c !e) ((s (Router !e)) (x i64)) -> i64 (funcall (Router-h s) x))"),
		alCat("(struct (Router !e) (tag i64)) (def p ((r (Router ()))) -> i64 (Router-tag r))", " (def q ((r (Router !io))) -> i64 (p r))"),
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
		"(def bad ((v (f64-vec 4))) -> f64 (f64-vec-ref v 0))",
	}
}

// Test 19: Wave-T9B effect-parameterized struct/data/type headers and length-indexed vectors, proving bounds
// obligations discharge from the injected length invariant alone and that every unmodelled form fails closed.
// !caps: (!io !try)
func xanStT9bEffDataAndLenVecs() any {
	okSrc := xanStT9bEffDataAndLenVecsOkSrc()
	okR := xanVerifySource(okSrc)
	badSrcs := xanStT9bEffDataAndLenVecsBadSrcs()
	badR := xanStAllRejected(badSrcs, 0)
	eqGood := []any{
		alCons("(def f ((v (i64-vec 4))) -> i64 (+ (i64-vec-len v) 0))", "(def f ((v (i64-vec 4))) -> i64 4)"),
		alCons(alCat("(struct (Router !e) (tag i64))", " (def (f !e) ((r (Router !e)) (x i64)) -> i64", " (requires (and (>= x 0) (< x 100))) (+ x 0))"), alCat("(struct (Router !e) (tag i64))", " (def (f !e) ((r (Router !e)) (x i64)) -> i64", " (requires (and (>= x 0) (< x 100))) x)")),
		alCons("(def f ((v (vec i64 3))) -> i64 (vec-len v))", "(def f ((v (vec i64 3))) -> i64 3)"),
	}
	eqBad := []any{
		alCons("(def f ((v (i64-vec 4))) -> i64 (i64-vec-len v))", "(def f ((v (i64-vec 4))) -> i64 5)"),
		alCons("(def f ((v (i64-vec 4))) -> i64 (i64-vec-len v))", "(def f ((v (i64-vec 5))) -> i64 (i64-vec-len v))"),
		alCons("(def f ((v (u8-vec 4))) -> i64 (u8-vec-ref v 3))", "(def f ((v (u8-vec 4))) -> i64 (u8-vec-ref v 2))"),
		alCons(alCat("(struct (Router !e) (tag i64))", " (def f ((r (Router !io)) (x i64)) -> i64", " (requires (and (>= x 0) (< x 100))) x)"), alCat("(struct (Router !e) (tag i64))", " (def f ((r (Router ())) (x i64)) -> i64", " (requires (and (>= x 0) (< x 100))) x)")),
	}
	eqFail := xanStEquivSuiteFail(
		eqGood,
		eqBad,
		"eq",
		"an invalid T9B equivalence was unexpectedly accepted",
		1,
	)
	ok := alAnd(
		alHead(okR),
		func() any {
			return alAnd(alHead(badR), func() any { return (eqFail == nil) })
		},
	)
	return xanStReport(
		"t9b-eff-data-and-len-vecs",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("positive=ok ", xanStRejCount(badR, badSrcs), xanStEquivCounts(eqGood, eqBad))
			} else if (alHead(okR) == nil) {
				return alCat("positive suite failed: ", alStr(alTail(okR)))
			} else if (alHead(badR) == nil) {
				return alTail(badR)
			} else {
				return eqFail
			}
		}(),
	)
}

// Self-test table: the ok-src binding of xan-st-t9c-traits-constrained-generics.
// local
func xanStT9cTraitsConstrainedGenericsOkSrc(ord any, ordImpl any) any {
	return alCat(ord, "(trait (Show b) (shw ((x b)) -> i64 (ensures (>= result 0))))\n", "(trait (Tag c) (tg ((x c)) -> i64))\n", ordImpl, "(impl (Show i64) (def shw ((x i64)) -> i64 (ensures (>= result 1)) 1))\n", "(impl (Show str) (def shw ((x str)) -> i64 2))\n", "(impl (Tag bool) (def tg ((x bool)) -> i64 (if x 1 0)))\n", "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a\n", "  (ensures (and (>= result x) (>= result y)))\n", "  (if (>= (cmp x y) 0) x y))\n", "(def (tagged (b Show)) ((v b)) -> i64 (ensures (>= result 0)) (shw v))\n", "(def (flag (c Tag)) ((v c)) -> i64\n", "  (ensures (>= result 0))\n", "  (let ((r (tg v))) (if (>= r 0) r 0)))\n", "(def max-i64 ((p i64) (q i64)) -> i64\n", "  (ensures (and (>= result p) (>= result q))) (max-of p q 0))\n", "(def max-i64-str ((p i64) (q i64)) -> i64 (ensures (>= result q)) (max-of p q \"k\"))\n", "(def tag-both ((n i64) (s str)) -> i64 (ensures (>= result 0)) (+ (tagged n) (tagged s)))\n", "(def flag-bool ((b bool)) -> i64 (ensures (>= result 0)) (flag b))\n", "(def cmp-direct ((p i64) (q i64)) -> i64\n", "  (ensures (or (not (>= result 0)) (>= p q))) (cmp p q))\n", "(def let-recv ((p i64)) -> i64 (ensures (>= result 1)) (let (((u i64) p)) (shw u)))\n", "(def sum-recv ((p i64)) -> i64 (requires (and (>= p 0) (< p 100)))\n", "  (ensures (>= result 1)) (shw (+ p 1)))\n", "(def nested ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (shw (max-of p q 7)))\n", "(def threaded ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (->> p (max-of q 7) (shw)))\n", "(def (ord-show (a Ord Show)) ((x a) (y a)) -> i64\n", "  (ensures (>= result 1))\n", "  (if (>= (cmp x y) 0) (shw x) (shw y)))\n", "(def use-ord-show ((p i64) (q i64)) -> i64 (ensures (>= result 1)) (ord-show p q))\n", "(def ens-result-trait ((p i64)) -> i64\n", "  (requires (and (>= p 0) (< p 100)))\n", "  (ensures (>= (cmp result p) 0))\n", "  (+ p 1))\n", "(def ref-param-trait ((p i64 (> p 0))) -> i64 (ensures (>= result 1)) (shw p))\n", "(def parlet-rebind-trait ((x i64)) -> i64 (ensures (= result 2)) (par-let ((x \"k\")) (shw x)))\n")
}

// Self-test table: the str-src binding of xan-st-t9c-traits-constrained-generics.
// local
func xanStT9cTraitsConstrainedGenericsStrSrc(ordb any, ordbImpl any) any {
	return alCat("(struct Score (tag str) (pts i64))\n", "(struct Seg (tag str) (lo Score))\n", "(data Lvl (Low) (High (n i64)))\n", ordb, ordbImpl, "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64\n", "  (cond ((fx< (Score-pts x) (Score-pts y)) -1) ((fx> (Score-pts x) (Score-pts y)) 1) (t 0))))\n", "(impl (Ord Seg) (def cmp ((x Seg) (y Seg)) -> i64 (cmp (Seg-lo x) (Seg-lo y))))\n", "(def- lvl-rank ((l Lvl)) -> i64 (match l ((Low) 0) ((High n) 1)))\n", "(impl (Ord Lvl) (def cmp ((x Lvl) (y Lvl)) -> i64 (cmp (lvl-rank x) (lvl-rank y))))\n", "(def ctor-recv ((s str) (p i64)) -> i64\n", "  (ensures (and (>= result -1) (<= result 1))) (cmp (make-Score s p) (make-Score s p)))\n", "(def (bigger (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))\n", "(def top-score ((p Score) (q Score)) -> Score (bigger p q))\n", "(def top-lvl ((p Lvl) (q Lvl)) -> Lvl (bigger p q))\n", "(def (vhead (a Ord)) ((v (vec a 4))) -> i64\n", "  (ensures (and (>= result -1) (<= result 1))) (cmp (vec-ref v 0) (vec-ref v 1)))\n", "(def vhead-score ((v (vec Score 4))) -> i64\n", "  (ensures (and (>= result -1) (<= result 1))) (vhead v))\n")
}

// Self-test table chunk 1/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
// local
func xanStT9cTraitsConstrainedGenericsBadSrcs1(ord any, ordImpl any, ordb any, ordPlain any, shPlain any) any {
	return []any{
		alCat("(struct Bad (tag str) (v f64)) ", ord, "(impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))"),
		alCat(ord, "(impl (Ord Nope) (def cmp ((x Nope) (y Nope)) -> i64 0))"),
		alCat("(struct Box (tag str) (v (list i64))) ", ord, "(impl (Ord Box) (def cmp ((x Box) (y Box)) -> i64 0))"),
		alCat("(struct (G a) (tag str) (v a)) ", ord, "(impl (Ord G) (def cmp ((x G) (y G)) -> i64 0))"),
		alCat("(data Bad (A) (B (v f64))) ", ord, "(impl (Ord Bad) (def cmp ((x Bad) (y Bad)) -> i64 0))"),
		alCat("(struct A (tag str) (v B)) (struct B (tag str) (v f64)) ", ord, "(impl (Ord A) (def cmp ((x A) (y A)) -> i64 0))"),
		alCat("(struct Score (tag str) (pts i64)) ", ordb, "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 5))"),
		alCat("(struct Score (tag str) (pts i64)) ", ordb, "(impl (Ord Score) (def cmp ((x Score) (y Score)) -> i64 0))", " (def h ((xs (list Score))) -> i64 (cmp xs xs))"),
		alCat(ord, ordImpl, "(trait (Sh b) (shw ((x b)) -> i64))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (b Sh)) ((xs (list b))) -> i64 (cmp (car xs) (car xs)))", " (def top ((v (list i64))) -> i64 (g v))"),
		alCat(ord, ordImpl, "(trait (Sh b) (shw ((x b)) -> i64))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (inner (b Sh)) ((ys (list b))) -> i64 (if (null ys) 0 (shw (car ys))))", " (def (outer (a Ord)) ((xs (list a))) -> i64 (inner xs))", " (def top ((v (list i64))) -> i64 (outer v))"),
		alCat("(struct A (tag str) (v i64)) (trait (Tag x) (tag ((p x)) -> i64))", " (impl (Tag i64) (def tag ((p i64)) -> i64 1))", " (impl (Tag A) (def tag ((p A)) -> i64 2))", " (def (foo a) ((x a)) -> i64 (ensures (= result 2)) (tag x))", " (def top () -> i64 (ensures (= result 2)) (foo 42))"),
		alCat(ordPlain, shPlain, " (def (id a) ((x a)) -> a x)", " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0)) (cmp (id x) (id x)))", " (def top () -> i64 (bad 5))"),
		alCat(ordPlain, shPlain, " (def (ord-vec (a Ord)) ((v (vec a 2))) -> i64 0)", " (def (bad (b Sh)) ((v (vec b 2))) -> (vec b 2) (ensures (= (ord-vec result) 0)) v)", " (def top ((v (vec i64 2))) -> (vec i64 2) (bad v))"),
		alCat(ordPlain, shPlain, " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0))", "   (bind ((y b) (z b)) (if t (values x x) (values x x)) (cmp y z)))", " (def top () -> i64 (bad 5))"),
		alCat(ordPlain, shPlain, " (def (bad (a Ord) (b Sh)) ((x a) (y b)) -> i64 (ensures (= result 0)) (cmp x y))", " (def top () -> i64 (bad 1 2))"),
		alCat("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1))", " (def top () -> i64 (ensures (= result 1)) (let (((y any) 42)) (tg y)))"),
		alCat("(trait (Tag a) (tg ((x a)) -> i64)) (impl (Tag i64) (def tg ((x i64)) -> i64 1))", " (impl (Tag str) (def tg ((x str)) -> i64 2))", " (def (g (a Tag)) ((x (vec a 2)) (y (vec a 2))) -> i64 (tg (vec-ref y 0)))", " (def top ((x (vec i64 2)) (y (vec str 2))) -> i64 (ensures (= result 1)) (g x y))"),
		alCat("(struct S1 (tag str) (v i64)) (struct S2 (tag str) (v i64))", " (struct S3 (tag str) (v i64)) (struct S4 (tag str) (v i64))", " (trait (Tag a) (tg ((x a)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 1))", " (impl (Tag S1) (def tg ((x S1)) -> i64 1)) (impl (Tag S2) (def tg ((x S2)) -> i64 1))", " (impl (Tag S3) (def tg ((x S3)) -> i64 1)) (impl (Tag S4) (def tg ((x S4)) -> i64 1))", " (def (big (p Tag) (q Tag) (r Tag)) ((a p) (b q) (c r)) -> i64 (tg a))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64", " (requires (and (>= x 0) (< x 100))) (ensures (>= result 0))))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) 0 1)))", " (def h ((v (vec i64 4))) -> i64 (ensures (>= result 0)) (cmp (vec-ref v 0) 1))"),
		alCat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
		alCat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64", " (cond ((< x y) 1) ((> x y) -1) (t 0))))"),
		alCat(ord, ordImpl, "(impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 0))"),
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
		"(trait (P a) (result ((x a)) -> i64)) (impl (P i64) (def result ((x i64)) -> i64 0))",
	}
}

// Self-test table chunk 2/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
// local
func xanStT9cTraitsConstrainedGenericsBadSrcs2(ord any, ordImpl any, ordb any, ordPlain any, shPlain any) any {
	return []any{
		alCat("(trait (P a) (quasiquote ((x a)) -> i64))", " (impl (P i64) (def quasiquote ((x i64)) -> i64 0))", " (def h ((n i64)) -> i64 (ensures (= result 0)) `5)"),
		"(trait (P a) (assert ((x a)) -> i64)) (impl (P i64) (def assert ((x i64)) -> i64 0))",
		"(trait (P a) (when ((x a)) -> i64)) (impl (P i64) (def when ((x i64)) -> i64 0))",
		"(trait (P a) (unless ((x a)) -> i64)) (impl (P i64) (def unless ((x i64)) -> i64 0))",
		"(trait (P a) (defmacro ((x a)) -> i64)) (impl (P i64) (def defmacro ((x i64)) -> i64 0))",
		"(trait (P a) (unquote ((x a)) -> i64)) (impl (P i64) (def unquote ((x i64)) -> i64 0))",
		"(trait (P a) (setq ((x a)) -> i64)) (impl (P i64) (def setq ((x i64)) -> i64 0))",
		alCat("(extern-c c-strlen \"strlen\" ((p i64)) -> i64)", " (trait (P a) (c-strlen ((x a)) -> i64))", " (impl (P i64) (def c-strlen ((x i64)) -> i64 0))", " (def h ((n i64)) -> i64 (ensures (= result 0)) (c-strlen n))"),
		alCat("(module a (export f) (def f ((x i64)) -> i64 (requires (> x 0)) (ensures (> result 0)) x))", " (import a) (trait (Q b) (f ((x b)) -> i64)) (impl (Q i64) (def f ((x i64)) -> i64 0))", " (def g ((n i64)) -> i64 (ensures (= result 0)) (f -5))"),
		alCat("(type Alias9 i64) (trait (Q b) (Alias9 ((x b)) -> i64))", " (impl (Q i64) (def Alias9 ((x i64)) -> i64 0))"),
		alCat("(struct P ((v i64))) (trait (Q a) (make-P ((x a)) -> i64))", " (impl (Q i64) (def make-P ((x i64)) -> i64 0))", " (def f ((n i64)) -> i64 (ensures (= result 0)) (make-P n))"),
		alCat("(data Opt (Some (v i64)) None) (trait (Q a) (none-p ((x a)) -> bool))", " (impl (Q i64) (def none-p ((x i64)) -> bool t))", " (def f ((n i64)) -> bool (ensures result) (none-p n))"),
		alCat("(data shape (circ r)) (trait (P zz) (ff ((x zz)) -> i64))", " (impl (P i64) (def ff ((x i64)) -> i64 0)) (def h ((n i64)) -> i64 (ff n))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Shw b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Shw str) (def shw ((x str)) -> i64 0))", " (def (gen (a Ord) (b Shw)) ((p a) (q b)) -> i64 (let ((q p) (r q)) (cmp r r)))", " (def top ((n i64) (s str)) -> i64 (gen n s))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord str) (def cmp ((x str) (y str)) -> i64 0))", " (def (len (a Ord)) ((x a)) -> i64 (ensures (= result 0)) 0)", " (def f ((s str)) -> i64 (ensures (= result 0)) (len s))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def (not (a Ord)) ((x a)) -> i64 0) (def f ((p i64)) -> i64 (not p))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))", " (trait (Cmp2 b) (cmp ((x b) (y b)) -> i64))"),
		alCat(ord, ord),
		"(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))",
		alCat(ord, "(impl (Ord f64) (def cmp ((x f64) (y f64)) -> i64 0))"),
		alCat(ord, "(impl (Ord (vec i64)) (def cmp ((x i64) (y i64)) -> i64 0))"),
		alCat(ord, "(impl Ord (def cmp ((x i64) (y i64)) -> i64 0))"),
		alCat(ord, "(impl (Ord i64))"),
		alCat(ord, ordImpl, ordImpl),
		alCat(ord, "(impl (Ord i64) (def cmp ((x i64)) -> i64 0))"),
		alCat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> bool t))"),
		alCat(ord, "(impl (Ord i64) (def cmp ((p i64) (q i64)) -> i64 0))"),
		alCat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 !io 0))"),
		alCat(ord, "(impl (Ord i64) (def- cmp ((x i64) (y i64)) -> i64 0))"),
		alCat(ord, "(impl (Ord i64) (struct S (v i64)))"),
		alCat(ord, "(impl (Ord i64) (def zzz ((x i64)) -> i64 0))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
		alCat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0)))", " (def cmp ((x i64) (y i64)) -> i64 0))"),
		alCat(ord, "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cmp x y)))"),
		alCat(ord, ordImpl, "(def (f (a Ord) b) ((x a) (y b)) -> i64 (cmp x x))"),
		alCat(ord, ordImpl, "(def (f (a Ord) (a Ord)) ((x a) (y a)) -> i64 (cmp x y))"),
		alCat(ord, ordImpl, "(def (f (a Nope)) ((x a)) -> i64 (cmp x x))"),
		alCat(ord, ordImpl, "(def (f (a Ord) (b Ord)) ((x a) &rest (ys (list b))) -> i64 (cmp x x))"),
		alCat(ord, ordImpl, "(def (f (i64 Ord)) ((x i64)) -> i64 (cmp x x))"),
		alCat(ord, "(def (f (a Ord)) ((x a)) -> i64 (cmp x x))"),
		alCat("(trait (Show b) (shw ((x b)) -> i64 (ensures (>= result 0))))", " (impl (Show i64) (def shw ((x i64)) -> i64 1))", " (impl (Show str) (def shw ((x str)) -> i64 0))", " (def (g (b Show)) ((v b)) -> i64 (ensures (>= result 1)) (shw v))"),
		alCat(ord, ordImpl, " (def (mx (a Ord)) ((x a) (y a)) -> a (ensures (> result x)) (if (>= (cmp x y) 0) x y))"),
		alCat(ord, ordImpl, "(def h ((v (vec i64))) -> i64 (cmp (vec-ref v 0) 1))"),
		alCat(ord, ordImpl, "(def h ((x i64)) -> i64 (cmp x))"),
		alCat(ord, ordImpl, "(def h ((x i64)) -> i64 (cmp x x x))"),
		alCat(ord, ordImpl, "(def h ((x i64)) -> i64 (funcall cmp x x))"),
		alCat(ord, ordImpl, "(def h ((s str)) -> i64 (cmp s s))"),
		alCat(ord, ordImpl, "(def h ((x bool)) -> i64 (cmp x x))"),
		alCat(ord, ordImpl, "(trait (Show b) (shw ((x b)) -> i64))", " (impl (Show i64) (def shw ((x i64)) -> i64 1))", " (def (g (a Show)) ((x a)) -> i64 (cmp x x))"),
		alCat(ord, ordImpl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64)) -> i64 (mx x))"),
		alCat(ord, ordImpl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64) (s str)) -> i64 (mx x s))"),
		alCat(ord, ordImpl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64)) -> i64 (funcall mx x x))"),
		alCat(ord, ordImpl, "(def h ((x i64)) -> i64 (let ((cmp 1)) (+ cmp 1)))"),
		alCat(ord, ordImpl, "(def h ((cmp i64)) -> i64 (+ cmp 1))"),
		alCat(ord, ordImpl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64)) -> i64 (let ((mx 1)) (+ mx 1)))"),
		alCat(ord, ordImpl, "(def cmp ((x i64)) -> i64 0)"),
		alCat("(struct P (v i64)) ", ordImpl, "(trait (Q a) (P-v ((x a)) -> i64)) (impl (Q i64) (def P-v ((x i64)) -> i64 0))"),
		alCat("(struct P (v i64)) (trait (Q a) (make-P ((x a)) -> i64))", " (impl (Q i64) (def make-P ((x i64)) -> i64 0))"),
		alCat("(data D (A) (B (n i64))) (trait (Q a) (B ((x a)) -> i64))", " (impl (Q i64) (def B ((x i64)) -> i64 0))"),
		alCat("(data D (A) (B (n i64))) (trait (Q a) (cmp ((x a)) -> i64))", " (impl (Q i64) (def cmp ((x i64)) -> i64 0))", " (def (d-p (a Q)) ((x a)) -> i64 0)"),
	}
}

// Self-test table chunk 3/3 of xan-st-t9c-traits-constrained-generics bad-srcs (list items).
// local
func xanStT9cTraitsConstrainedGenericsBadSrcs3(ord any, ordImpl any, ordb any, ordPlain any, shPlain any) any {
	return []any{
		alCat("(trait (Sh a) (shw ((x a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def f () -> i64 (ensures (= result 2)) (case 'shw (shw 1) (else 2)))"),
		alCat("(trait (Sh a) (shw ((x a)) -> i64)) (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def f ((s sym)) -> i64 (ensures (= result 2)) (case s (shw 1) (else 2)))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (b Sh)) ((v b)) -> i64 (let ((u v)) (cmp u u)))", " (def top ((n i64)) -> i64 (g n))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (a Ord) (b Sh)) ((u a) (v b)) -> i64 (ensures (= result 0)) (par-let ((u v)) (cmp u u)))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (a Ord) (b Sh)) ((u a) (v b)) -> i64 (ensures (= result 0)) (bind (u) (values v) (cmp u u)))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (cmp (if t v v) v))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (let ((u (if t v v))) (cmp u u)))"),
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64)) (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))", " (def (f (a Ord)) ((x a)) -> i64 (cmp x x))", " (def (g (b Sh)) ((v b)) -> i64 (ensures (= result 0)) (f v))"),
		alCat(ord, ordImpl, "(def (f (a Ord Ord)) ((x a)) -> i64 (cmp x x))"),
		alCat(ord, ordImpl, "(trait (OnlyStr b) (os ((x b)) -> i64))", " (impl (OnlyStr str) (def os ((x str)) -> i64 0))", " (def (f (a Ord OnlyStr)) ((x a)) -> i64 (cmp x x))"),
		alCat(ord, ordImpl, "(def __xat_impl_ord_i64_cmp ((x i64) (y i64)) -> i64 0)"),
		alCat(ord, ordImpl, "(def h ((__xat_x i64)) -> i64 __xat_x)"),
		alCat(ord, ordImpl, "(def (mx (a Ord)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def h ((x i64)) -> i64 (mx__xat_i64 x x))"),
		alCat("(module m (export f) ", ord, ordImpl, " (def f ((x i64)) -> i64 (cmp x x)))", " (module n (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
		alCat("(module m (export f)", " (trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqp ((x a) (y a)) -> bool))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def f ((x i64)) -> i64 (cmp x x)))"),
	}
}

// Assemble the bad-srcs table of xan-st-t9c-traits-constrained-generics from its ordered chunks.
// local
func xanStT9cTraitsConstrainedGenericsBadSrcs(ord any, ordImpl any, ordb any, ordPlain any, shPlain any) any {
	return append(
		xanStT9cTraitsConstrainedGenericsBadSrcs1(ord, ordImpl, ordb, ordPlain, shPlain),
		append(
			xanStT9cTraitsConstrainedGenericsBadSrcs2(ord, ordImpl, ordb, ordPlain, shPlain),
			xanStT9cTraitsConstrainedGenericsBadSrcs3(ord, ordImpl, ordb, ordPlain, shPlain),
		),
	)
}

// Self-test table: the eq-good binding of xan-st-t9c-traits-constrained-generics.
// local
func xanStT9cTraitsConstrainedGenericsEqGood(tag any) any {
	return []any{
		alCons(alCat(tag, "(def h ((p i64)) -> i64 (+ (tg p) 0))"), alCat(tag, "(def h ((p i64)) -> i64 (tg p))")),
		alCons(alCat("(trait (Tag c) (tg ((x c)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 (+ 7 0)))", " (def h ((p i64)) -> i64 (tg p))"), alCat(tag, "(def h ((p i64)) -> i64 (tg p))")),
		alCons(alCat(tag, "(def (gg (c Tag)) ((x c)) -> i64 (+ (tg x) 0))", " (def h ((p i64)) -> i64 (gg p))"), alCat(tag, "(def (gg (c Tag)) ((x c)) -> i64 (tg x))", " (def h ((p i64)) -> i64 (gg p))")),
	}
}

// Self-test table: the eq-bad binding of xan-st-t9c-traits-constrained-generics.
// local
func xanStT9cTraitsConstrainedGenericsEqBad(tag any) any {
	return []any{
		alCons(alCat(tag, "(def h ((p i64)) -> i64 (tg p))"), alCat("(trait (Tag c) (tg ((x c)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 8))", " (def h ((p i64)) -> i64 (tg p))")),
		alCons(alCat(tag, "(def (gg (c Tag)) ((x c)) -> i64 (tg x))", " (def h ((p i64)) -> i64 (gg p))"), alCat(tag, "(def (gg (c Tag)) ((x c)) -> i64 (+ (tg x) 1))", " (def h ((p i64)) -> i64 (gg p))")),
		alCons(alCat(tag, "(def h ((p i64)) -> i64 (tg p))"), alCat("(trait (Tag c) (tg ((x c)) -> i64 (ensures (>= result 7))))", " (impl (Tag i64) (def tg ((x i64)) -> i64 7))", " (def h ((p i64)) -> i64 (tg p))")),
		alCons(alCat(tag, "(def h ((p i64)) -> i64 (tg p))"), alCat("(trait (Tag c) (tg ((x c)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 7))", " (impl (Tag str) (def tg ((x str)) -> i64 7))", " (def h ((p i64)) -> i64 (tg p))")),
	}
}

// Self-test table: the launder-srcs binding of xan-st-t9c-traits-constrained-generics.
// local
func xanStT9cTraitsConstrainedGenericsLaunderSrcs(sink any, lstTop any) any {
	return []any{
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (ensures (= result 0))", " (let (((u b) (bind ((y b)) (if t (values x) (values x)) y))) (cmp u u))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64", " (fl (bind ((y (list b))) (if t (values v) (values v)) y) 5))", lstTop),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (fl (list x) 5)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (fv (vec x x) 5)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (let ((l (list x))) (fl l 5))) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (fp (pvec x) 5)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (fv (vec-make 2 x) 5)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b) (v (vec b))) -> i64 (fv (vec-set v 0 x) 5))", " (def top ((w (vec i64))) -> i64 (bad 5 w))"),
		alCat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (append v v) 5))", lstTop),
		alCat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (reverse v) 5))", lstTop),
		alCat(sink, " (def (bad (b Sh)) ((x b) (pv (pvec b))) -> i64 (fp (pvec-push pv x) 5))", " (def top ((w (pvec i64))) -> i64 (bad 5 w))"),
		alCat(sink, " (def (bad (b Sh)) ((x b) (pv (pvec b))) -> i64 (fp (pvec-set pv 0 x) 5))", " (def top ((w (pvec i64))) -> i64 (bad 5 w))"),
		alCat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (if t v) 5))", lstTop),
		alCat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (fl (and t v) 5))", lstTop),
		alCat(sink, " (def (bad (b Sh)) ((v (list b))) -> i64 (match v (z (fl z 5))))", lstTop),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (cmp (fx+ x 1) 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (cmp (string-length x) 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (cmp (char-code x) 0)) (def top () -> i64 (bad 5))"),
		alCat(sink, " (def len ((x any)) -> any x) (def (bad (b Sh)) ((x b)) -> i64 (cmp (len x) 0))", " (def top () -> i64 (bad 5))"),
		alCat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (let ((len (lambda (q) x))) (cmp (len 1) 0)))", " (def top () -> i64 (bad 5))"),
	}
}

// Test 20: Wave-T9C traits, impls, and constrained generics. Every trait contract must prove at every impl,
// every constrained generic must prove at every monomorphic instance, concrete callers must inherit those
// contracts through the lowered names, and every unresolved, duplicated, impure, shadowed, or unmodelled trait
// construct must fail closed instead of passing vacuously.
// !caps: (!io !try)
func xanStT9cTraitsConstrainedGenerics() any {
	ord := alCat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64\n", "    (ensures (and (or (not (>= result 0)) (>= x y))\n", "                  (or (not (< result 0)) (< x y))))))\n")
	ordImpl := alCat("(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n")
	tag := alCat("(trait (Tag c) (tg ((x c)) -> i64))", " (impl (Tag i64) (def tg ((x i64)) -> i64 7)) ")
	ordb := alCat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1)))))\n")
	ordbImpl := alCat("(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64", " (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))\n")
	ordPlain := alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))", " (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))")
	shPlain := alCat(" (trait (Sh b) (shw ((x b)) -> i64))", " (impl (Sh i64) (def shw ((x i64)) -> i64 1))")
	okSrc := xanStT9cTraitsConstrainedGenericsOkSrc(ord, ordImpl)
	okR := xanVerifySource(okSrc)
	strSrc := xanStT9cTraitsConstrainedGenericsStrSrc(ordb, ordbImpl)
	strR := xanVerifySource(strSrc)
	badSrcs := xanStT9cTraitsConstrainedGenericsBadSrcs(ord, ordImpl, ordb, ordPlain, shPlain)
	badR := xanStAllRejected(badSrcs, 0)
	eqGood := xanStT9cTraitsConstrainedGenericsEqGood(tag)
	eqBad := xanStT9cTraitsConstrainedGenericsEqBad(tag)
	eqFail := xanStEquivSuiteFail(
		eqGood,
		eqBad,
		"eq",
		"an invalid T9C equivalence was unexpectedly accepted",
		1,
	)
	sink := alCat(ordPlain, shPlain, " (def (fl (a Ord)) ((xs (list a)) (n a)) -> i64 (cmp n n))", " (def (fv (a Ord)) ((xs (vec a)) (n a)) -> i64 (cmp n n))", " (def (fp (a Ord)) ((xs (pvec a)) (n a)) -> i64 (cmp n n))")
	lstTop := " (def top ((w (list i64))) -> i64 (bad w))"
	ordb2 := alCat(ordPlain, " (impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 (if x 1 0)))", shPlain)
	launderSrcs := xanAppendFast(
		xanStT9cTraitsConstrainedGenericsLaunderSrcs(sink, lstTop),
		xanStT9cR55LaunderSrcs(sink),
	)
	launderR := xanStAllRejectedWith(launderSrcs, "Unconstrained", 0)
	launderOkSrcs := xanAppendFast(
		[]any{
			alCat(sink, " (def (good (b Ord)) ((x b)) -> i64 (fl (list x) x)) (def top () -> i64 (good 5))"),
			alCat(sink, " (def (good (b Ord Sh)) ((x b) (v (list b))) -> i64 (+ (fl (cons x v) x) (shw x)))", " (def top ((w (list i64))) -> i64 (good 5 w))"),
			alCat(sink, " (def (good (b Ord)) ((x b)) -> i64", " (let (((u b) (bind ((y b)) (if t (values x) (values x)) y))) (cmp u u))) (def top () -> i64 (good 5))"),
			alCat(ordb2, " (def (good (b Sh)) ((xs (list b))) -> i64 (cmp (len xs) 0))", " (def top ((w (list i64))) -> i64 (good w))"),
			alCat(ordb2, " (def (good (b Sh)) ((x b) (y b)) -> i64 (+ (cmp (equal x y) t) (cmp (eq x y) t)))", " (def top () -> i64 (good 1 2))"),
			alCat(ordb2, " (def (good (b Sh)) ((xs (list b))) -> i64 (cmp (null xs) nil))", " (def top ((w (list i64))) -> i64 (good w))"),
		},
		xanStT9cR55OkSrcs(sink),
	)
	launderOkR := xanStAllRejectedNot(launderOkSrcs, 0)
	bombR := xanStAllRejectedWith(xanStT9cR63BombSrcs(sink), "size limit exceeded", 0)
	csBombR := xanStAllRejectedWith(xanStT9cR65CallsubBombSrcs(sink), "type size budget", 0)
	ok := alAnd(
		alHead(okR),
		func() any {
			return alAnd(
				alHead(strR),
				func() any {
					return alAnd(
						alHead(badR),
						func() any {
							return alAnd(
								(eqFail == nil),
								func() any {
									return alAnd(
										alHead(launderR),
										func() any {
											return alAnd(
												alHead(launderOkR),
												func() any {
													return alAnd(alHead(bombR), func() any { return alHead(csBombR) })
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	return xanStReport(
		"t9c-traits-constrained-generics",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("positive=ok defuns=", alStr(alAt(alTail(okR), 0)), " kernel_certs=", alStr(alAt(alTail(okR), 4)), " struct_adt_container_positive=ok defuns=", alStr(alAt(alTail(strR), 0)), " kernel_certs=", alStr(alAt(alTail(strR), 4)), " ", xanStRejCount(badR, badSrcs), xanStEquivCounts(eqGood, eqBad), " launder_rejected=", alStr(alTail(launderR)), "/", alStr(xanProperListLen(launderSrcs)), " launder_controls_ok=", alStr(alTail(launderOkR)), "/", alStr(xanProperListLen(launderOkSrcs)))
			} else if (alHead(okR) == nil) {
				return alCat("positive suite failed: ", alStr(alTail(okR)))
			} else if (alHead(strR) == nil) {
				return alCat("struct/ADT/container suite failed: ", alStr(alTail(strR)))
			} else if (alHead(badR) == nil) {
				return alTail(badR)
			} else if (alHead(launderR) == nil) {
				return alTail(launderR)
			} else if (alHead(launderOkR) == nil) {
				return alTail(launderOkR)
			} else if (alHead(bombR) == nil) {
				return alTail(bombR)
			} else if (alHead(csBombR) == nil) {
				return alTail(csBombR)
			} else {
				return eqFail
			}
		}(),
	)
}

// Assert that every source is rejected by the verifier with an error message containing `token`, so a case refused
// for an unrelated reason (an unmodelled op checked later, say) cannot pass for the property under test.
func xanStAllRejectedWith(srcs XanStrlist, token string, idx int64) XanRespair {
	if (srcs == nil) {
		return alCons(true, idx)
	} else {
		r := xanVerifySource(alHead(srcs))
		if alTruthy(alHead(r)) {
			return alCons(nil, alCat("case #", alStr(idx), " unexpectedly PASSED: ", alHead(srcs)))
		} else if (stringFind(alStr(alTail(r)), token, 0) < 0) {
			return alCons(nil, alCat("case #", alStr(idx), " was rejected without '", token, "' (", alStr(alTail(r)), "): ", alHead(srcs)))
		} else {
			return xanStAllRejectedWith(alTail(srcs), token, alWrap((idx + 1)))
		}
	}
}

// Run --equiv-orig on each (orig-f . opt-f) pair over shared declarations and count the rejected pairs.
func xanStEqvRejected(decls any, pairs any, n any) any {
	if (pairs == nil) {
		return n
	} else {
		r := xanVerifyOptEquiv(
			alCat(decls, " ", alHead(alHead(pairs))),
			alCat(decls, " ", alTail(alHead(pairs))),
		)
		return xanStEqvRejected(
			decls,
			alTail(pairs),
			func() any { if alTruthy(alHead(r)) { return n }; return alWrap((n + 1)) }(),
		)
	}
}

// Return nil when every (orig-f . opt-f) pair is proved equivalent over shared declarations, else the first failure.
func xanStEqvFirstFail(decls any, pairs any) any {
	if (pairs == nil) {
		return nil
	} else {
		r := xanVerifyOptEquiv(
			alCat(decls, " ", alHead(alHead(pairs))),
			alCat(decls, " ", alTail(alHead(pairs))),
		)
		if alTruthy(alHead(r)) {
			return xanStEqvFirstFail(decls, alTail(pairs))
		} else {
			return alCat(alHead(alHead(pairs)), ": ", alTail(r))
		}
	}
}

// Test 19 (R17): --equiv-orig trap model. Most bad pairs have equal values on every returning path, yet on a guard-passing
// forged input (float or BigInt element, forged boxed field, payload-less ADT) exactly one side traps (live-verified at
// -O1/-O2/GC64K/alien-eval, see tests/regress/sol3_r17_equiv_trap_asym.aln); the last two fail closed by design.
// !caps: !io
func xanStEquivTrapModel() any {
	decls := alCat("(data Sm (S0) (S1 (v i64))) (data W (Wr (m Sm))) (struct bx (a i64) (s str)) (struct (G a) (v a) (n i64)) ", "(def id64 ((x i64)) -> i64 x) (def h ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))")
	bad := []any{
		alCons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) 1))"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (> e 1152921504606846975) 1 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (let ((z (id64 e))) (if (> e 1152921504606846975) 1 0))))"),
		alCons("(def f ((p bx)) -> i64 (let ((d (bx-a p))) 0))", "(def f ((p bx)) -> i64 0)"),
		alCons("(def f ((m Sm)) -> i64 (match m ((S0) 0) ((S1 q) 0)))", "(def f ((m Sm)) -> i64 0)"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((d (h v))) 1))", "(def f ((v (vec i64))) -> i64 1)"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((z (+ (vec-get-or v 0 0) (vec-get-or v 1 0)))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((w (S1 (vec-get-or v 0 0)))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((w (make-bx (vec-get-or v 0 0) \"s\"))) 0))", "(def f ((v (vec i64))) -> i64 0)"),
		alCons("(def f ((p bx) (v (vec i64))) -> i64 (let ((q (bx-with-a p (vec-get-or v 0 0)))) 0))", "(def f ((p bx) (v (vec i64))) -> i64 0)"),
		alCons("(def f ((m Sm)) -> i64 (match m ((S0) 0) ((S1 q) 1)))", "(def f ((m Sm)) -> i64 (match m ((S0) 0) (_ 1)))"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (= e 0) e 0)))", "(def f ((v (vec i64))) -> i64 0)"),
		alCons("(def f ((m Sm)) -> i64 (match (Wr m) ((Wr (S1 q)) 1) ((Wr (S0)) 1)))", "(def f ((m Sm)) -> i64 1)"),
		alCons("(def f ((g (G i64)) (w (vec i64))) -> i64 (let ((q (G-with-v g (vec-get-or w 0 0)))) 0))", "(def f ((g (G i64)) (w (vec i64))) -> i64 (let ((q (G-with-n g (vec-get-or w 0 0)))) 0))"),
		alCons("(def f ((m Sm)) -> i64 (match m ((S1 q) :when (> q 0) 1) (_ 0)))", "(def f ((m Sm)) -> i64 (+ (match m ((S1 q) :when (> q 0) 1) (_ 0)) 0))"),
		alCons("(def f ((v (vec i64))) -> (list i64) (list (+ (vec-get-or v 0 0) (vec-get-or v 1 0))))", "(def f ((v (vec i64))) -> (list i64) (list (+ (vec-get-or v 1 0) (vec-get-or v 0 0))))"),
	}
	good := []any{
		alCons("(def f ((v (vec i64)) (p bx) (m Sm)) -> i64 (mod (+ (+ (vec-get-or v 0 0) 1) (+ (bx-a p) (match m ((S0) 0) ((S1 q) 1)))) 100))", "(def f ((v (vec i64)) (p bx) (m Sm)) -> i64 (mod (+ (+ 1 (vec-get-or v 0 0)) (+ (+ (bx-a p) 0) (match m ((S0) 0) ((S1 r) 1)))) 100))"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (< e 5) (> e 0)) (+ e 1) 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) (+ 1 e) 0)))"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) e 0)))", "(def f ((v (vec i64))) -> i64 (let ((e (vec-get-or v 0 0))) (if (and (> e 0) (< e 5)) (+ e 0) 0)))"),
		alCons("(def f ((v (vec i64))) -> i64 (+ (h v) 0))", "(def f ((v (vec i64))) -> i64 (h v))"),
		alCons("(def f ((v (vec i64))) -> Sm (S1 (vec-get-or v 0 0)))", "(def f ((v (vec i64))) -> Sm (let ((e (vec-get-or v 0 0))) (S1 e)))"),
		alCons("(def f ((v (vec i64)) (p bx)) -> bx (bx-with-a p (vec-get-or v 0 0)))", "(def f ((v (vec i64)) (p bx)) -> bx (let ((e (vec-get-or v 0 0))) (bx-with-a p e)))"),
		alCons("(def f ((v (vec i64))) -> i64 (let ((z (+ (vec-get-or v 0 0) (vec-get-or v 1 0)))) 0))", "(def f ((v (vec i64))) -> i64 (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (let ((z (+ a b))) 0)))"),
		alCons("(def f ((v (vec i64))) -> i64 (* 2 (mod (+ (vec-get-or v 0 0) (vec-get-or v 1 0)) 9)))", "(def f ((v (vec i64))) -> i64 (let ((m (mod (+ (vec-get-or v 0 0) (vec-get-or v 1 0)) 9))) (+ m m)))"),
		alCons("(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 (+ x 1)) ((S1 q) (+ q 0)) ((S0) 0)))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ (+ x 1) 0))"),
		alCons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G (+ x 1) 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ x 1))"),
	}
	rej := xanStEqvRejected(decls, bad, 0)
	gfail := xanStEqvFirstFail(decls, good)
	nbad := xanProperListLen(bad)
	dupSrcs := []any{
		"(def f ((s str)) -> i64 (case s (\"abc\" 1) ((\"\" \"abc\") 2) (else 3)))",
		"(def f ((x i64)) -> i64 (case x ((1 2) 7) ((3 2) 8) (else 0)))",
		"(def f ((x i64)) -> i64 (case x ((4 4) 7) (else 0)))",
		"(def f ((y sym)) -> i64 (case y (aa 1) (bb 2) (aa 3) (else 0)))",
		"(def f ((x i64)) -> i64 (if (> x 0) 1 (if (< x 1) 0 (case x ((1 2) 7) ((3 2) 8) (else 0)))))",
		"(def f ((s str)) -> i64 (ensures (or (= result 1) (= 0 (case s (\"k\" 1) ((\"k\") 2) (else 0))))) 1)",
	}
	dupR := xanStAllRejected(dupSrcs, 0)
	dupOk := alHead(xanVerifySource("(def f ((s str)) -> i64 (case s (\"abc\" 1) ((\"\" \"k\") 2) (nil 4) (else 3)))"))
	ok := alAnd(
		(rej == nbad),
		func() any {
			return alAnd((gfail == nil), func() any { return alAnd(alHead(dupR), func() any { return dupOk }) })
		},
	)
	return xanStReport(
		"equiv-trap-model",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("same runtime checks proved valid=", alStr(xanProperListLen(good)), "/", alStr(xanProperListLen(good)), " trap-asymmetric/fail-closed rejected=", alStr(rej), "/", alStr(nbad), " dup-case-keys rejected=", alStr(alTail(dupR)), "/", alStr(xanProperListLen(dupSrcs)))
			} else if (!(gfail == nil)) {
				return alCat("valid trap-equivalent pair failed: ", gfail)
			} else if (!alTruthy(alHead(dupR))) {
				return alTail(dupR)
			} else if (!alTruthy(dupOk)) {
				return "a case with distinct keys was rejected"
			} else {
				return alCat("a trap-asymmetric equivalence was accepted: rejected=", alStr(rej), "/", alStr(nbad))
			}
		}(),
	)
}

// Test 20 (R17): contracts never run, so a guarded call inside a requires/ensures/decreases predicate on an unvalidated
// value must not assume its guard. All four bad programs were accepted before, yet `g`/`k` return 0 at runtime despite
// `(ensures (= result 1))` (live-verified, see tests/regress/sol3_r17_contract_guard_leak.aln); validated uses verify.
// !caps: !io
func xanStContractGuards() any {
	kRec := alCat("(def id64 ((x i64)) -> i64 x) ", "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ")
	bad := []any{
		alCat(kRec, "(ensures (= (id64 (list-head-or xs 0)) (id64 (list-head-or xs 0)))) (if (= n 0) 0 (k xs (- n 1)))) ", "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) ", "(let ((d (k xs 0))) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0))))"),
		alCat("(def id64 ((x i64)) -> i64 x) ", "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (> (id64 (list-head-or xs 0)) 0))) ", "(decreases n) (ensures (= result 1)) ", "(if (= n 0) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0) (k xs (- n 1)))) ", "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) (if (> (+ (list-head-or xs 0) 0) 0) (k xs 0) 1))"),
		alCat("(def gethead ((xs (list i64))) -> i64 (list-head-or xs 0)) ", "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (= (gethead xs) (gethead xs))) (if (= n 0) 0 (k xs (- n 1)))) ", "(def g ((xs (list i64))) -> i64 (ensures (= result 1)) ", "(let ((d (k xs 0))) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0))))"),
		alCat("(def id64 ((x i64)) -> i64 x) ", "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (>= (+ (list-head-or xs 0) 0) 0))) ", "(decreases n (id64 (list-head-or xs 0))) (ensures (= result 1)) ", "(if (= n 0) (if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0) (k xs (- n 1))))"),
	}
	good := []any{
		alCat(kRec, "(ensures (= result (id64 n))) (if (= n 0) 0 (+ 1 (k xs (- n 1))))) ", "(def g ((xs (list i64)) (m i64)) -> i64 (requires (and (>= m 0) (<= m 1000))) (ensures (= result m)) (k xs m))"),
		alCat("(struct bx (a i64) (s str)) (def h ((p bx) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (>= (bx-a p) (- result 1))) (if (= n 0) (bx-a p) (h p (- n 1)))) ", "(def f ((p bx)) -> i64 (+ (h p 0) 0))"),
	}
	badR := xanStAllRejected(bad, 0)
	goodR := xanStAllRejectedNot(good, 0)
	ok := alAnd(alHead(badR), func() any { return alHead(goodR) })
	return xanStReport(
		"contract-guards-never-run",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("guarded calls on unvalidated values in requires/ensures/decreases rejected=", alStr(alTail(badR)), "/", alStr(xanProperListLen(bad)), ", validated uses verified=", alStr(xanProperListLen(good)), "/", alStr(xanProperListLen(good)))
			} else if (!alTruthy(alHead(badR))) {
				return alTail(badR)
			} else {
				return alCat("valid contract suite failed: ", alStr(alTail(goodR)))
			}
		}(),
	)
}

// Return nil when every (src . needle) case is rejected with an error mentioning needle, else the first case that
// verified or failed for another reason (a fail-closed regression must fail for its intended reason).
func xanStRejectedWhy(cases any) any {
	if (cases == nil) {
		return nil
	} else {
		r := xanVerifySource(alHead(alHead(cases)))
		if alTruthy(alHead(r)) {
			return alCat("unexpectedly PASSED: ", alHead(alHead(cases)))
		} else if (!(alTruthy(xanStrContainsP(alStr(alTail(r)), alTail(alHead(cases)))))) {
			return alCat("rejected for another reason (", alStr(alTail(r)), "), expected '", alTail(alHead(cases)), "': ", alHead(alHead(cases)))
		} else {
			return xanStRejectedWhy(alTail(cases))
		}
	}
}

// Return nil when every (orig opt needle) --equiv-orig case over shared declarations is rejected with an error
// mentioning needle, else the first pair that was accepted or rejected for another reason.
func xanStEqvRejectedWhy(decls any, cases any) any {
	if (cases == nil) {
		return nil
	} else {
		c := alHead(cases)
		r := xanVerifyOptEquiv(alCat(decls, " ", nth(0, c)), alCat(decls, " ", nth(1, c)))
		if alTruthy(alHead(r)) {
			return alCat("trap-asymmetric pair unexpectedly ACCEPTED: ", nth(0, c))
		} else if (!(alTruthy(xanStrContainsP(alStr(alTail(r)), nth(2, c))))) {
			return alCat("pair rejected for another reason (", alStr(alTail(r)), "), expected '", nth(2, c), "': ", nth(0, c))
		} else {
			return xanStEqvRejectedWhy(decls, alTail(cases))
		}
	}
}

// Test 21 (rev-1 R29): requires/ensures/decreases/law are never executed, so no runtime guard inside one may be assumed
// and no trap event logged there may justify a body check. Every bad case verified OK before, yet at runtime returns 0
// despite `(ensures (= result 1))` on a BigInt head, or has exactly one side trap on a forged input (live-verified at
// -O1/-O2/GC64K/alien-eval, see tests/regress/sol4_r19_contract_mode.aln); each now fails closed for its intended reason.
// !caps: !io
func xanStR29ContractMode() any {
	bigOk := "(if (<= (+ (list-head-or xs 0) 0) 1152921504606846975) 1 0)"
	id64 := "(def id64 ((x i64)) -> i64 x) "
	gethead := "(def gethead ((xs (list i64))) -> i64 (list-head-or xs 0)) "
	bx := "(struct bx (a i64) (s str)) "
	kHd := "(def k ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) "
	gHd := alCat("(def g ((xs (list i64))) -> i64 (ensures (= result 1)) (let ((d (k xs 0))) ", bigOk, "))")
	cg := "Contract calls "
	bad := []any{
		alCons(alCat(id64, "(def g ((xs (list i64))) -> i64 (requires (= (id64 (list-head-or xs 0)) ", "(id64 (list-head-or xs 0)))) (ensures (= result 1)) ", bigOk, ")"), alCat(cg, "id64")),
		alCons(alCat(gethead, "(def g ((xs (list i64))) -> i64 (requires (= (gethead xs) (gethead xs))) ", "(ensures (= result 1)) ", bigOk, ")"), "requires int operands"),
		alCons(alCat(gethead, "(def g ((xs (list i64))) -> i64 (requires (>= (gethead xs) 0)) (ensures (= result 1)) ", bigOk, ")"), "could not prove ensures in g"),
		alCons(alCat(bx, kHd, "(ensures (= (bx-a (make-bx (list-head-or xs 0) \"s\")) (bx-a (make-bx (list-head-or xs 0) \"s\")))) ", "(if (= n 0) 0 (k xs (- n 1)))) ", gHd), alCat(cg, "make-bx")),
		alCons(alCat(bx, "(def k ((xs (list i64)) (n i64)) -> i64 (requires (and (>= n 0) (>= (+ (list-head-or xs 0) 0) 0))) ", "(decreases n (bx-a (make-bx (list-head-or xs 0) \"s\"))) (ensures (= result 1)) ", "(if (= n 0) ", bigOk, " (k xs (- n 1))))"), alCat(cg, "make-bx")),
		alCons(alCat(bx, "(def k ((p bx) (xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (= (bx-a (bx-with-a p (list-head-or xs 0))) (bx-a (bx-with-a p (list-head-or xs 0))))) ", "(if (= n 0) 0 (k p xs (- n 1)))) ", "(def g ((p bx) (xs (list i64))) -> i64 (ensures (= result 1)) (let ((d (k p xs 0))) ", bigOk, "))"), alCat(cg, "bx-with-a")),
		alCons(alCat(bx, "(def g ((xs (list i64))) -> i64 (requires (= (bx-a (make-bx (list-head-or xs 0) \"s\")) ", "(bx-a (make-bx (list-head-or xs 0) \"s\")))) (ensures (= result 1)) ", bigOk, ")"), alCat(cg, "make-bx")),
		alCons(alCat("(data Sm (S0) (S1 (v i64))) (def g ((xs (list i64))) -> i64 ", "(requires (let ((w (S1 (list-head-or xs 0)))) (= 1 1))) (ensures (= result 1)) ", bigOk, ")"), alCat(cg, "s1")),
		alCons(alCat(bx, "(def g ((xs (list i64))) -> i64 (requires (let ((w (make-bx (list-head-or xs 0) \"s\"))) (= 1 1))) ", "(ensures (= result 1)) ", bigOk, ")"), alCat(cg, "make-bx")),
		alCons(alCat("(def f ((v (vec i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (= result (+ (vec-get-or v 0 0) 0))) (if (= n 0) (vec-get-or v 0 0) (f v (- n 1)))) ", "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) (= (f v 0) (+ (vec-get-or v 0 0) 0)))) ", "(decreases n) (ensures (= result 1)) ", "(if (= n 0) (if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0) (k v (- n 1)))) ", "(def g ((v (vec i64))) -> i64 (ensures (= result 1)) (k v 0))"), "could not prove ensures in k"),
	}
	good := []any{
		alCat(id64, "(def g ((x i64)) -> i64 (requires (> (id64 x) 0)) (ensures (> result 0)) x)"),
		alCat(bx, "(def h ((p bx)) -> i64 (requires (> (bx-a p) 0)) (ensures (> result 0)) (bx-a p)) ", "(def m ((x i64)) -> i64 (requires (and (> x 0) (< x 100))) (ensures (= result (bx-a (make-bx x \"s\")))) x)"),
		alCat("(def s ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (decreases n) ", "(ensures (and (>= result 0) (<= result n))) (if (= n 0) 0 (+ 1 (s (- n 1))))) ", "(def u ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (ensures (and (= result (s n)) (>= result 0))) (s n))"),
	}
	eqvDecls := "(struct bx (a i64) (s str))"
	eqvBad := []any{
		[]any{
			alCat("(def f ((v (vec i64))) -> i64 (requires (= (+ (vec-get-or v 0 0) 0) (+ (vec-get-or v 0 0) 0))) ", "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
			"(def f ((v (vec i64))) -> i64 (requires (= (+ (vec-get-or v 0 0) 0) (+ (vec-get-or v 0 0) 0))) 1)",
			"runtime check (int)",
		},
		[]any{
			"(def f ((p bx)) -> i64 (requires (= (+ (bx-a p) 0) (+ (bx-a p) 0))) (let ((d (bx-a p))) 0))",
			"(def f ((p bx)) -> i64 (requires (= (+ (bx-a p) 0) (+ (bx-a p) 0))) 0)",
			"runtime check ((acc",
		},
		[]any{
			"(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e x) e))))",
			"(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 x))",
			"runtime check (int)",
		},
		[]any{
			"(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 x))",
			"(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (let ((e (vec-get-or v 0 0))) (- (+ e x) e))))",
			"runtime check (int)",
		},
		[]any{
			alCat("(def f ((v (vec i64))) -> (fn () (values i64 i64)) ", "(lambda () -> (values i64 i64) (let ((e (vec-get-or v 0 0))) (values (- (+ e 1) e) 0))))"),
			"(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values 1 0)))",
			"runtime check (int)",
		},
	}
	eqvGood := []any{
		alCons("(def f ((v (vec i64))) -> i64 (requires (> (+ (vec-get-or v 0 0) 0) 0)) (mod (+ (vec-get-or v 0 0) 1) 10))", "(def f ((v (vec i64))) -> i64 (requires (> (+ (vec-get-or v 0 0) 0) 0)) (mod (+ 1 (vec-get-or v 0 0)) 10))"),
		alCons("(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (mod (+ (vec-get-or v 0 0) x) 100)))", "(def f ((v (vec i64))) -> (fn (i64) i64) (lambda ((x i64)) -> i64 (mod (+ x (vec-get-or v 0 0)) 100)))"),
		alCons(alCat("(def f ((v (vec i64))) -> (fn (i64) i64) (let ((e (vec-get-or v 0 0))) (let ((z (+ e 0))) ", "(lambda ((x i64)) -> i64 (mod (+ e x) 100)))))"), alCat("(def f ((v (vec i64))) -> (fn (i64) i64) (let ((e (vec-get-or v 0 0))) (let ((z (+ e 0))) ", "(lambda ((x i64)) -> i64 (mod (+ x z) 100)))))")),
		alCons("(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) 0)))", "(def f ((v (vec i64))) -> (fn () (values i64 i64)) (lambda () -> (values i64 i64) (values (vec-get-or v 0 0) (+ 0 0))))"),
	}
	bfail := xanStRejectedWhy(bad)
	gr := xanStAllRejectedNot(good, 0)
	efail := xanStEqvRejectedWhy(eqvDecls, eqvBad)
	egfail := xanStEqvFirstFail(eqvDecls, eqvGood)
	ok := alAnd(
		(bfail == nil),
		func() any {
			return alAnd(alHead(gr), func() any { return ((efail == nil) && (egfail == nil)) })
		},
	)
	return xanStReport(
		"r29-contract-mode",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("contract-mode leaks rejected=", alStr(xanProperListLen(bad)), "/", alStr(xanProperListLen(bad)), " requires/lambda trap asymmetries rejected=", alStr(xanProperListLen(eqvBad)), "/", alStr(xanProperListLen(eqvBad)), " valid contracts verified=", alStr(xanProperListLen(good)), "/", alStr(xanProperListLen(good)), " valid equivalences proved=", alStr(xanProperListLen(eqvGood)), "/", alStr(xanProperListLen(eqvGood)))
			} else if (!(bfail == nil)) {
				return bfail
			} else if (!alTruthy(alHead(gr))) {
				return alCat("valid contract suite failed: ", alStr(alTail(gr)))
			} else if (!(efail == nil)) {
				return efail
			} else {
				return alCat("valid equivalence failed: ", egfail)
			}
		}(),
	)
}

// MED-1 white-box check: a guarded lambda `(values ...)` slot holding an unvalidated non-int value is re-checked by the
// slot's return guard, so normal mode logs that trap event (none for a validated slot), check mode demands it from the
// log (failing closed on an empty one) and an unguarded `(values ...)` rejects the slot. Nil on success, else the failure.
func xanStValuesSlotEvents() any {
	a1 := xanStAllocFresh(xanStInit(), []any{alSym("var"), "s", alSym("str")})
	sid := alHead(a1)
	a2 := xanStAllocFresh(alTail(a1), []any{alSym("var"), "w", alSym("str")})
	wid := alHead(a2)
	st := alTail(a2)
	uk := xanUtdKind(alSym("str"))
	rn := xanVcCheckValuesRetRanges(
		[]any{sid, wid},
		[]any{uk, alSym("str")},
		[]any{alSym("str"), alSym("str")},
		true,
		st,
		"slot test",
	)
	evs := func() any { if alTruthy(alHead(rn)) { return xanStEvs(alTail(rn)) }; return nil }()
	rc := xanVcCheckValuesRetRanges(
		[]any{sid},
		[]any{uk},
		[]any{alSym("str")},
		true,
		xanStWithEvs(st, nil, true),
		"slot test",
	)
	ru := xanVcCheckValuesRetRanges([]any{sid}, []any{uk}, []any{alSym("str")}, nil, st, "slot test")
	if (!alTruthy(alHead(rn))) {
		return alCat("guarded (values str str) slot check failed: ", alStr(alTail(rn)))
	} else if (!((xanProperListLen(evs) == 1) &&
		alEqual(alAt(alHead(evs), 0), xanEvGuardKind(alSym("str"))) &&
		alEqual(alAt(alHead(evs), 1), []any{sid}))) {
		return alCat("expected exactly one (ret . \"str\") event on the unvalidated slot, got ", alStr(evs))
	} else if alTruthy(alHead(rc)) {
		return "check mode accepted an unjustified guarded (values ...) str slot re-check"
	} else if (!(alTruthy(xanStrContainsP(alStr(alTail(rc)), "runtime check")))) {
		return alCat("check mode rejected the slot for another reason: ", alStr(alTail(rc)))
	} else if alTruthy(alHead(ru)) {
		return "an unguarded (values ...) accepted an unvalidated slot"
	} else {
		return nil
	}
}

// Test 22 (rev-1 R32): four more contract-mode and trap-model gaps, each verified OK before although it is unsound or
// unguarded at runtime (live-verified at -O1/-O2/GC64K/alien-eval, see tests/regress/sol1_r21_contract_equiv.aln). An
// opaque multi-value call bound inside a requires leaked its slots' fix61 facts (CRIT-1); dropping a guarded read of a
// generic struct's concrete field or a (? T)/tuple field left no trap event (CRIT-2); generic struct/ADT constructors
// and updaters skipped the contract guard check on concrete fields (HIGH-1); a guarded lambda (values ...) slot's
// non-int re-check logged no trap event (MED-1). Each now fails closed for its intended reason.
// !caps: !io
func xanStR32ContractEquiv() any {
	bigOk := "(if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0)"
	mvF := alCat("(def id64 ((x i64)) -> i64 x) ", "(def f ((v (vec i64)) (n i64)) -> (values i64 i64) (requires (>= n 0)) (decreases n) ", "(if (= n 0) (values (id64 (vec-get-or v 0 0)) 0) (f v (- n 1)))) ", "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) ")
	kTl := alCat(")) (decreases n) (ensures (= result 1)) (if (= n 0) ", bigOk, " (k v (- n 1))))")
	kfail := "could not prove ensures in k"
	gdecl := "(struct (G a) (v a) (n i64)) (struct (Gs a) (v a) (s str)) (data (D a) (C (x a) (n i64)) (E)) "
	cg := "Contract calls "
	bad := []any{
		alCons(alCat(mvF, "(bind (a b) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))", kTl), kfail),
		alCons(alCat(mvF, "(bind (a b) (f v 0) (>= a (+ (vec-get-or v 0 0) 0)))", kTl), kfail),
		alCons(alCat(mvF, "(bind ((a i64) (b i64)) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))", kTl), kfail),
		alCons(alCat(mvF, "(mv-let (a b) (f v 0) (= a (+ (vec-get-or v 0 0) 0)))", kTl), kfail),
		alCons(alCat(gdecl, "(def r ((xs (list i64))) -> i64 (requires (let ((q (make-G 1 (list-head-or xs 0)))) (= 1 1))) 0)"), alCat(cg, "make-g ")),
		alCons(alCat(gdecl, "(def r ((xs (list i64)) (q (G i64))) -> i64 ", "(requires (let ((q2 (G-with-n q (list-head-or xs 0)))) (= 1 1))) 0)"), alCat(cg, "g-with-n ")),
		alCons(alCat(gdecl, "(def r ((xs (list i64))) -> i64 (requires (let ((d (C 1 (list-head-or xs 0)))) (= 1 1))) 0)"), alCat(cg, "c ")),
		alCons(alCat(gdecl, "(def r ((ss (list str))) -> i64 (requires (let ((q (make-Gs 1 (list-head-or ss \"\")))) (= 1 1))) 0)"), alCat(cg, "make-gs ")),
		alCons(alCat(gdecl, "(def r ((xs (list i64)) (n i64)) -> i64 (requires (>= n 0)) (decreases n) ", "(ensures (let ((q (make-G 1 (list-head-or xs 0)))) (= 1 1))) (if (= n 0) 0 (r xs (- n 1))))"), alCat(cg, "make-g ")),
	}
	good := []any{
		alCat("(def f ((v (vec i64)) (n i64)) -> (values i64 i64) (requires (>= n 0)) (decreases n) ", "(if (= n 0) (values 1 2) (f v (- n 1)))) ", "(def k ((v (vec i64)) (m i64)) -> i64 (requires (bind (a b) (f v 0) (= a m))) (ensures (= result m)) ", "(bind (a b) (f v 0) a))"),
		alCat(gdecl, "(def r ((xs (list i64)) (m i64) (q (G i64))) -> i64 ", "(requires (let ((p (make-G (list-head-or xs 0) m)) (p2 (G-with-v q (list-head-or xs 0)))) (= 1 1))) 0)"),
		alCat(gdecl, "(def r ((x i64) (q (G i64))) -> i64 (requires (and (> x 0) (< x 100) ", "(let ((p (make-G 1 x)) (p2 (G-with-n q x)) (d (C 2 x))) (= 1 1)))) (ensures (= result (+ x 0))) x)"),
		alCat(gdecl, "(def r ((xs (list i64))) -> (G i64) (make-G 1 (list-head-or xs 0)))"),
	}
	eqvDecls := alCat("(struct (G a) (v a) (n i64)) (struct (Gs a) (v a) (s str)) (struct (Gl a) (xs (list a))) ", "(struct mb (o (? i64)) (tp (tuple i64 i64))) (struct (Go a) (o (? a)) (b bool) (w any) (u a))")
	acc := "runtime check ((acc"
	eqvBad := []any{
		[]any{
			"(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))",
			"(def f ((g (G i64))) -> i64 0)",
			acc,
		},
		[]any{
			"(def f ((g (Gs i64))) -> i64 (let ((d (Gs-s g))) 0))",
			"(def f ((g (Gs i64))) -> i64 0)",
			acc,
		},
		[]any{
			"(def f ((g (Gl i64))) -> i64 (let ((d (Gl-xs g))) 0))",
			"(def f ((g (Gl i64))) -> i64 0)",
			acc,
		},
		[]any{"(def f ((p mb)) -> i64 (let ((d (mb-o p))) 0))", "(def f ((p mb)) -> i64 0)", acc},
		[]any{"(def f ((p mb)) -> i64 (let ((d (mb-tp p))) 0))", "(def f ((p mb)) -> i64 0)", acc},
		[]any{
			"(def f ((g (G i64))) -> i64 0)",
			"(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))",
			acc,
		},
		[]any{
			"(def f ((g (G i64))) -> i64 (let ((d (G-v g))) 0))",
			"(def f ((g (G i64))) -> i64 (let ((d (G-n g))) 0))",
			acc,
		},
	}
	eqvGood := []any{
		alCons("(def f ((g (Go i64))) -> i64 (let ((d (Go-o g)) (e (Go-b g)) (w (Go-w g)) (u (Go-u g))) 0))", "(def f ((g (Go i64))) -> i64 0)"),
		alCons("(def f ((g (G i64))) -> i64 (let ((d (G-n g))) (if (> d 0) 1 0)))", "(def f ((g (G i64))) -> i64 (let ((e (G-n g))) (if (> e 0) 1 0)))"),
		alCons("(def f ((x i64)) -> i64 (let ((g (make-G 1 x))) (G-n g)))", "(def f ((x i64)) -> i64 (G-n (make-G 1 x)))"),
		alCons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G (+ x 1) 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (+ x 1))"),
		alCons(alCat("(def f ((ss (list str))) -> (fn () (values i64 str)) ", "(lambda () -> (values i64 str) (values 1 (list-head-or ss \"\"))))"), alCat("(def f ((ss (list str))) -> (fn () (values i64 str)) ", "(lambda () -> (values i64 str) (values (+ 0 1) (list-head-or ss \"\"))))")),
	}
	bfail := xanStRejectedWhy(bad)
	gr := xanStAllRejectedNot(good, 0)
	efail := xanStEqvRejectedWhy(eqvDecls, eqvBad)
	egfail := xanStEqvFirstFail(eqvDecls, eqvGood)
	mfail := xanStValuesSlotEvents()
	ok := alAnd(
		(bfail == nil),
		func() any {
			return alAnd(alHead(gr), func() any { return ((efail == nil) && (egfail == nil) && (mfail == nil)) })
		},
	)
	return xanStReport(
		"r32-contract-equiv",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("contract-mode leaks rejected=", alStr(xanProperListLen(bad)), "/", alStr(xanProperListLen(bad)), " accessor trap asymmetries rejected=", alStr(xanProperListLen(eqvBad)), "/", alStr(xanProperListLen(eqvBad)), " values-slot guard events=ok valid contracts verified=", alStr(xanProperListLen(good)), "/", alStr(xanProperListLen(good)), " valid equivalences proved=", alStr(xanProperListLen(eqvGood)), "/", alStr(xanProperListLen(eqvGood)))
			} else if (!(bfail == nil)) {
				return bfail
			} else if (!alTruthy(alHead(gr))) {
				return alCat("valid contract suite failed: ", alStr(alTail(gr)))
			} else if (!(efail == nil)) {
				return efail
			} else if (!(egfail == nil)) {
				return alCat("valid equivalence failed: ", egfail)
			} else {
				return mfail
			}
		}(),
	)
}

// HIGH-2 white-box check: an int-ok fact justifies exactly the read-backs of its constructor argument (the argument term
// itself, an accessor applied directly to an smake of it, a derivation over such terms), never a term that a requires
// equality made provably equal to the argument, nor an accessor on a receiver that is not an smake; and a check on such
// a read-back, which can never trap, is not logged as a trap event. Nil on success, else the failure.
func xanStIntOkReadbacks() any {
	a1 := xanStAllocFresh(xanStInit(), []any{alSym("var"), "x", alSym("int")})
	xid := alHead(a1)
	a2 := xanStAllocFresh(alTail(a1), []any{alSym("var"), "e", alSym("int")})
	eid := alHead(a2)
	a3 := xanStAllocFresh(
		alTail(a2),
		[]any{alSym("var"), "p", []any{alSym("struct"), alSym("g"), alSym("int")}},
	)
	pid := alHead(a3)
	st0 := xanStAddEvFact(xanStAddTeq(alTail(a3), xid, eid), alSym("int-ok"), []any{xid})
	cr := xanStIntConst(st0, 0)
	sm := xanStApp(
		alTail(cr),
		"smake:g",
		alCons(alSym("smake"), alSym("g")),
		[]any{xid, alHead(cr)},
		[]any{alSym("struct"), alSym("g"), alSym("int")},
	)
	gv := xanStApp(
		alTail(sm),
		"sget:g:0",
		alCons(alSym("sget"), alCons(alSym("g"), 0)),
		[]any{alHead(sm)},
		alSym("int"),
	)
	pv := xanStApp(
		alTail(gv),
		"sget:g:0",
		alCons(alSym("sget"), alCons(alSym("g"), 0)),
		[]any{pid},
		alSym("int"),
	)
	ur := xanStAllocCached(alTail(pv), "utdarith:+:wb", []any{alSym("var"), "__utd_arith", alSym("int")})
	st := xanStAddEvFact(alTail(ur), alSym("deriv"), []any{alHead(ur), alHead(gv), xid})
	nv := xanStEvent(st, alSym("int"), []any{alHead(gv)})
	ne := xanStEvent(st, alSym("int"), []any{eid})
	n0 := xanProperListLen(xanStEvs(st))
	if (!(alTruthy(xanEvIntKnownP(st, xid)))) {
		return "the validated constructor argument itself is not integer-known"
	} else if (!(alTruthy(xanEvIntKnownP(st, alHead(gv))))) {
		return "an accessor read-back of a fresh smake argument is not integer-known"
	} else if (!(alTruthy(xanEvIntKnownP(st, alHead(ur))))) {
		return "a derivation over read-backs is not integer-known"
	} else if alTruthy(xanEvIntKnownP(st, eid)) {
		return "a term equal to the argument only through a requires equality is integer-known"
	} else if alTruthy(xanEvIntKnownP(st, alHead(pv))) {
		return "an accessor on a receiver that is not an smake is integer-known"
	} else if (!(alTruthy(alHead(nv)) && (xanProperListLen(xanStEvs(alTail(nv))) == n0))) {
		return "a vacuous integer check on a read-back was logged as a trap event"
	} else if (!(alTruthy(alHead(ne)) && (xanProperListLen(xanStEvs(alTail(ne))) == alWrap((n0 + 1))))) {
		return "a real integer check on an unvalidated term was not logged"
	} else {
		return nil
	}
}

// LOW-1 white-box check: a guarded lambda forwarding an opaque `(values str i64)` producer re-checks its slots like an
// explicit `(values ...)` of them: normal mode logs exactly one (ret . "str") event, on the producer's (val-slot 0) term
// (the term a bind of the producer binds), check mode demands it (failing closed on an empty log, passing on the bind
// form's log), and an unguarded return rejects the unvalidated slot. Nil on success, else the failure.
func xanStValuesForwardEvents() any {
	a1 := xanStAllocFresh(xanStInit(), []any{alSym("var"), "e", alSym("str")})
	pr := xanStApp(
		alTail(a1),
		"fn:mk",
		alCons(alSym("fn"), alSym("mk")),
		[]any{alHead(a1)},
		[]any{alSym("values"), alSym("str"), alSym("int")},
	)
	rid := alHead(pr)
	st := alTail(pr)
	rk := []any{alSym("values"), xanUtdKind(alSym("str")), alSym("int")}
	retK := []any{alSym("values"), alSym("str"), alSym("int")}
	bp := xanVcProjectValSlots(rid, alTail(rk), 0, st, nil, nil)
	slot0 := alHead(alAt(bp, 0))
	rn := xanVcCheckRetValue(rid, rk, retK, true, st, "forward test")
	evs := func() any { if alTruthy(alHead(rn)) { return xanStEvs(alTail(rn)) }; return nil }()
	rc := xanVcCheckRetValue(rid, rk, retK, true, xanStWithEvs(st, nil, true), "forward test")
	rb := xanVcCheckValuesRetRanges(
		alAt(bp, 0),
		alAt(bp, 1),
		alTail(retK),
		true,
		alAt(bp, 2),
		"bind test",
	)
	rj := func() any {
		if alTruthy(alHead(rb)) {
			return xanVcCheckRetValue(
				rid,
				rk,
				retK,
				true,
				xanStWithEvs(alTail(rb), xanStEvs(alTail(rb)), true),
				"forward test",
			)
		} else {
			return rb
		}
	}()
	ru := xanVcCheckRetValue(rid, rk, retK, nil, st, "forward test")
	if (!alTruthy(alHead(rn))) {
		return alCat("guarded forwarding of (values str i64) failed: ", alStr(alTail(rn)))
	} else if (!((xanProperListLen(evs) == 1) &&
		alEqual(alAt(alHead(evs), 0), xanEvGuardKind(alSym("str"))) &&
		alEqual(alAt(alHead(evs), 1), []any{slot0}))) {
		return alCat("expected exactly one (ret . \"str\") event on the producer's slot-0 term, got ", alStr(evs))
	} else if alTruthy(alHead(rc)) {
		return "check mode accepted an unjustified forwarded slot re-check"
	} else if (!(alTruthy(xanStrContainsP(alStr(alTail(rc)), "runtime check")))) {
		return alCat("check mode rejected the forwarded slot for another reason: ", alStr(alTail(rc)))
	} else if (!alTruthy(alHead(rj))) {
		return alCat("the bind form's slot event did not justify the forwarded re-check: ", alStr(alTail(rj)))
	} else if alTruthy(alHead(ru)) {
		return "an unguarded return accepted a forwarded unvalidated slot"
	} else {
		return nil
	}
}

// Test 23 (rev-1 R34): three more contract-mode and trap-model gaps, each verified OK before although it is unsound at
// runtime (live-verified at -O1/-O2/GC64K/alien-eval/a64, see tests/regress/sol4_r22_*.aln). A self-recursive, 5-deep or
// otherwise opaque call inside a contract kept a validated result kind, so a (? i64) narrowing assumed fix61, a tuple
// vec-len assumed the length and a guarded callee skipped the contract guard check (CRIT-1); a polymorphic parameter with
// a concrete outer type, guarded at runtime, skipped that check (HIGH-1); a constructor call on a validated x made every
// term a requires equality equated with x "integer-known" in --equiv-orig, and a check that merely re-reads x out of such a
// constructor (it can never trap) counted as a trap event that justified one on such a term (HIGH-2). A guarded lambda
// forwarding an opaque (values ...) now logs its slot guards like an explicit (values ...) (LOW-1). Each fails closed for
// its intended reason.
// !caps: !io
func xanStR34ContractEquiv() any {
	bigOk := "(if (<= (+ (vec-get-or v 0 0) 0) 1152921504606846975) 1 0)"
	id64 := "(def id64 ((x i64)) -> i64 x) "
	frec := alCat(id64, "(def f ((v (vec i64)) (n i64)) -> (? i64) (requires (>= n 0)) (decreases n) ", "(if (= n 0) (id64 (vec-get-or v 0 0)) (f v (- n 1)))) ")
	deep := alCat(id64, "(def d5 ((v (vec i64))) -> (? i64) (id64 (vec-get-or v 0 0))) ", "(def d4 ((v (vec i64))) -> (? i64) (d5 v)) (def d3 ((v (vec i64))) -> (? i64) (d4 v)) ", "(def d2 ((v (vec i64))) -> (? i64) (d3 v)) (def d1 ((v (vec i64))) -> (? i64) (d2 v)) ")
	kHd := "(def k ((v (vec i64)) (n i64)) -> i64 (requires (and (>= n 0) "
	kTl := alCat(")) (decreases n) (ensures (= result 1)) (if (= n 0) ", bigOk, " (k v (- n 1))))")
	kfail := "could not prove ensures in k"
	cg := "Contract calls "
	pdecl := alCat("(struct (G a) (v a) (n i64)) (def (h-list a) ((xs (list a))) -> i64 0) ", "(def (h-g a) ((g (G a))) -> i64 0) (def (h-vec a) ((v (vec a))) -> i64 0) ", "(def (h-map k v) ((m (map k v))) -> i64 0) (def (h-pair a b) ((p (pair a b))) -> i64 0) ", "(def (h-fn a b) ((f (fn (a) b))) -> i64 0) (def (h-any a) ((x a)) -> i64 0) ")
	bad := []any{
		alCons(alCat(frec, kHd, "(let ((o (f v 0))) (and (not (null o)) (= o (+ (vec-get-or v 0 0) 0))))", kTl), kfail),
		alCons(alCat(deep, kHd, "(let ((o (d1 v))) (and (not (null o)) (= o (+ (vec-get-or v 0 0) 0))))", kTl), kfail),
		alCons(alCat(frec, "(def unwrap0 ((o (? i64))) -> i64 (if (null o) 0 o)) ", kHd, "(= (unwrap0 (f v 0)) (+ (vec-get-or v 0 0) 0))", kTl), "Type mismatch in call to unwrap0"),
		alCons(alCat(id64, "(def f ((v (vec i64)) (n i64)) -> (tuple i64 i64) (requires (>= n 0)) (decreases n) ", "(if (= n 0) (vec (id64 (vec-get-or v 0 0)) 0) (f v (- n 1)))) ", "(def k ((v (vec i64)) (w (vec i64)) (n i64)) -> i64 ", "(requires (and (>= n 0) (= (vec-len (f v 0)) (vec-len w)))) (decreases n) (ensures (= result 1)) ", "(if (= n 0) (if (= (vec-len w) 2) 1 0) (k v w (- n 1))))"), "vec-len unsupported on type (utd"),
		alCons(alCat("(struct bx (a i64) (s str)) ", id64, "(def f ((v (vec i64)) (n i64)) -> bx (requires (>= n 0)) (decreases n) ", "(if (= n 0) (make-bx (id64 (vec-get-or v 0 0)) \"s\") (f v (- n 1)))) ", "(def use-bx ((p bx)) -> i64 (bx-a p)) ", kHd, "(= (use-bx (f v 0)) (+ (vec-get-or v 0 0) 0))", kTl), alCat(cg, "use-bx ")),
		alCons(alCat(pdecl, "(def r ((v (vec (list i64)))) -> i64 (requires (= (h-list (vec-get-or v 0 nil)) 0)) 0)"), alCat(cg, "h-list ")),
		alCons(alCat(pdecl, "(def r ((v (vec (G i64)))) -> i64 (requires (= (h-g (vec-get-or v 0 (make-G 1 2))) 0)) 0)"), alCat(cg, "h-g ")),
		alCons(alCat(pdecl, "(def r ((xs (list (vec i64))) (d (vec i64))) -> i64 (requires (= (h-vec (list-head-or xs d)) 0)) 0)"), alCat(cg, "h-vec ")),
		alCons(alCat(pdecl, "(def r ((xs (list (map i64 i64))) (d (map i64 i64))) -> i64 ", "(requires (= (h-map (list-head-or xs d)) 0)) 0)"), alCat(cg, "h-map ")),
		alCons(alCat(pdecl, "(def r ((xs (list (pair i64 i64))) (d (pair i64 i64))) -> i64 ", "(requires (= (h-pair (list-head-or xs d)) 0)) 0)"), alCat(cg, "h-pair ")),
		alCons(alCat(pdecl, "(def r ((xs (list (fn (i64) i64))) (d (fn (i64) i64))) -> i64 ", "(requires (= (h-fn (list-head-or xs d)) 0)) 0)"), alCat(cg, "h-fn ")),
	}
	good := []any{
		alCat("(def s ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (decreases n) ", "(ensures (and (>= result 0) (<= result n))) (if (= n 0) 0 (+ 1 (s (- n 1))))) ", "(def u ((n i64)) -> i64 (requires (and (>= n 0) (<= n 100))) (ensures (and (= result (s n)) (>= result 0))) (s n))"),
		alCat("(def fo ((v (vec i64)) (n i64)) -> (? i64) (requires (>= n 0)) (decreases n) (if (= n 0) nil (fo v (- n 1)))) ", "(def w ((v (vec i64))) -> i64 (requires (null (fo v 0))) (ensures (= result 1)) 1) ", "(def even ((n i64)) -> bool (requires (>= n 0)) (decreases n) (if (= n 0) t (if (= n 1) nil (even (- n 2))))) ", "(def ev2 ((n i64)) -> i64 (requires (and (>= n 0) (even n))) (ensures (>= result 0)) n)"),
		alCat(pdecl, "(def r ((xs (list i64)) (vs (list (vec i64))) (d (vec i64))) -> i64 ", "(requires (and (= (h-any (list-head-or xs 0)) 0) (= (h-list xs) 0) (= (h-vec d) 0))) 0)"),
	}
	eqvDecls := "(data Sm (S0) (S1 (v i64))) (struct bx (a i64) (s str)) (struct (G a) (v a) (n i64))"
	rq := "(requires (= x (+ (vec-get-or v 0 0) 0))) "
	rqLe := "(requires (and (<= x (+ (vec-get-or v 0 0) 0)) (<= (+ (vec-get-or v 0 0) 0) x))) "
	rqM := "(requires (match m ((S1 q) (= q x)) ((S0) nil))) "
	fxv := "(def f ((x i64) (v (vec i64))) -> i64 "
	rci := "runtime check (int)"
	eqvBad := []any{
		[]any{
			alCat(fxv, rq, "(let ((w (S1 x)) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
			alCat(fxv, rq, "(let ((w (S1 x))) 1))"),
			rci,
		},
		[]any{
			alCat(fxv, rq, "(let ((w (make-G 1 x))) (vec-get-or v 0 0)))"),
			alCat(fxv, rq, "(let ((w (make-G 1 x))) x))"),
			"runtime check (fix)",
		},
		[]any{
			alCat(fxv, rqLe, "(let ((w (S1 x)) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
			alCat(fxv, rqLe, "(let ((w (S1 x))) 1))"),
			rci,
		},
		[]any{
			alCat(fxv, "(requires (= x (vec-get-or v 0 0))) (let ((w (make-bx x \"s\")) (e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
			alCat(fxv, "(requires (= x (vec-get-or v 0 0))) (let ((w (make-bx x \"s\"))) 1))"),
			rci,
		},
		[]any{
			alCat("(def f ((x i64) (m Sm)) -> i64 ", rqM, "(let ((w (S1 x))) (match m ((S1 q) (- (+ q 1) q)) ((S0) 1))))"),
			alCat("(def f ((x i64) (m Sm)) -> i64 ", rqM, "(let ((w (S1 x))) (match m ((S1 q) 1) ((S0) 1))))"),
			rci,
		},
		[]any{
			alCat(fxv, rq, "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
			alCat(fxv, rq, "(- (+ (G-v (make-G x 0)) 1) x))"),
			rci,
		},
		[]any{
			alCat(fxv, rq, "(let ((e (vec-get-or v 0 0))) (- (+ e 1) e)))"),
			alCat(fxv, rq, "(match (S1 x) ((S1 q) (- (+ q 1) x)) ((S0) 1)))"),
			rci,
		},
		[]any{
			alCat(fxv, rq, "(vec-get-or v 0 0))"),
			alCat(fxv, rq, "(G-v (make-G x 0)))"),
			"runtime check (fix)",
		},
	}
	eqvGood := []any{
		alCons(alCat(fxv, rq, "(match (S1 x) ((S1 q) (+ q 0)) ((S0) 0)))"), alCat(fxv, rq, "x)")),
		alCons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (make-G x 0)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) x)"),
		alCons("(def f ((x i64)) -> i64 (requires (< x 100)) (+ (G-v (G-with-v (make-G 0 0) x)) 0))", "(def f ((x i64)) -> i64 (requires (< x 100)) (let ((w (S1 x))) x))"),
		alCons("(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 x) ((S1 q) (mod (+ q q) 9)) ((S0) 1)))", "(def f ((x i64)) -> i64 (requires (< x 100)) (match (S1 x) ((S1 r) (+ (mod (+ r r) 9) 0)) ((S0) 1)))"),
		alCons("(def f ((x i64)) -> i64 (requires (< x 100)) (G-v (make-G x 0)))", "(def f ((x i64)) -> i64 (requires (< x 100)) x)"),
	}
	bfail := xanStRejectedWhy(bad)
	gr := xanStAllRejectedNot(good, 0)
	efail := xanStEqvRejectedWhy(eqvDecls, eqvBad)
	egfail := xanStEqvFirstFail(eqvDecls, eqvGood)
	ifail := xanStIntOkReadbacks()
	vfail := xanStValuesForwardEvents()
	ok := alAnd(
		(bfail == nil),
		func() any {
			return alAnd(
				alHead(gr),
				func() any {
					return ((efail == nil) && (egfail == nil) && (ifail == nil) && (vfail == nil))
				},
			)
		},
	)
	return xanStReport(
		"r34-contract-equiv",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("contract call/param leaks rejected=", alStr(xanProperListLen(bad)), "/", alStr(xanProperListLen(bad)), " int-ok requires-equality justifications rejected=", alStr(xanProperListLen(eqvBad)), "/", alStr(xanProperListLen(eqvBad)), " int-ok read-backs=ok values-forward slot events=ok", " valid contracts verified=", alStr(xanProperListLen(good)), "/", alStr(xanProperListLen(good)), " valid equivalences proved=", alStr(xanProperListLen(eqvGood)), "/", alStr(xanProperListLen(eqvGood)))
			} else if (!(bfail == nil)) {
				return bfail
			} else if (!alTruthy(alHead(gr))) {
				return alCat("valid contract suite failed: ", alStr(alTail(gr)))
			} else if (!(efail == nil)) {
				return efail
			} else if (!(egfail == nil)) {
				return alCat("valid equivalence failed: ", egfail)
			} else if (!(ifail == nil)) {
				return ifail
			} else {
				return vfail
			}
		}(),
	)
}

// Test 26 (Wave-T11): the exact unbounded `int`, the numeric `num` union, module-scoped traits and impls,
// and traits v2 (`:super` supertraits, default methods and parameterized impls monomorphized on demand).
// Every positive carries real kernel certificates,
// every negative fails closed for its own stated reason, and the equivalence checker still sees through the
// lowered impls. The headline obligations are that `int` carries no fix61 range (so `fx` ops on one are
// refused and a 2^62 literal is a fine `int` but never an `i64`), that nothing narrows back out of `int` or
// `num` without a proof, and that a module's trait is private unless the module exports it.
// !caps: (!io !try)
func xanStT11IntNumModtraitsV2() any {
	eqtr := alCat("(trait (Eqv a) (eqp ((x a) (y a)) -> bool))", " (impl (Eqv i64) (def eqp ((x i64) (y i64)) -> bool (= x y)))")
	ordtr := alCat("(trait (Ordr a) :super (Eqv a)", " (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))", " (def le ((x a) (y a)) -> bool (<= (cmp x y) 0)))")
	ordim := alCat("(impl (Ordr i64)", " (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))")
	modtr := alCat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def f ((x i64)) -> i64 (cmp x x)))")
	ptr := alCat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))")
	pim := alCat(" (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))")
	deepty := "(list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list (list i64))))))))))))))))))"
	good := append(
		xanStT11GoodCore(eqtr, ordtr, ordim, modtr, ptr, pim),
		xanStT11GoodContainers(eqtr, ptr, pim),
	)
	bad := append(xanStT11BadCore(eqtr, ordtr, modtr, ptr, pim, deepty), xanStT11BadRedteam(ptr, pim))
	gr := xanStAllRejectedNot(good, 0)
	br := xanStAllRejected(bad, 0)
	cnt := xanVerifySource(alCat(eqtr, ordtr, ordim, " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))", " (def usesame ((p i64)) -> bool (same p p))", " (def usele ((p i64) (q i64)) -> bool (le p q))"))
	eq1 := xanVerifyOptEquiv("(def f ((x int)) -> int (+ x 0))", "(def f ((x int)) -> int x)")
	eq2 := xanVerifyOptEquiv(
		alCat(modtr, " (import m) (def h ((p i64)) -> i64 (+ (m/f p) 0))"),
		alCat(modtr, " (import m) (def h ((p i64)) -> i64 (m/f p))"),
	)
	eq3 := xanVerifyOptEquiv(
		alCat(eqtr, ordtr, ordim, " (def h ((p i64) (q i64)) -> bool (le p q))"),
		alCat(eqtr, ordtr, ordim, " (def h ((p i64) (q i64)) -> bool (le p q))"),
	)
	eqb1 := xanVerifyOptEquiv("(def f ((x int)) -> int (+ x 0))", "(def f ((x int)) -> int (+ x 1))")
	eqb2 := xanVerifyOptEquiv(
		alCat(eqtr, ordtr, ordim, " (def h ((p i64) (q i64)) -> bool (le p q))"),
		alCat(eqtr, "(trait (Ordr a) :super (Eqv a)", " (cmp ((x a) (y a)) -> i64 (ensures (and (>= result -1) (<= result 1))))", " (def le ((x a) (y a)) -> bool (< (cmp x y) 0)))", ordim, " (def h ((p i64) (q i64)) -> bool (le p q))"),
	)
	eqb3 := xanVerifyOptEquiv(
		alCat(modtr, " (import m) (def h ((p i64)) -> i64 (m/f p))"),
		alCat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 1))", " (def f ((x i64)) -> i64 (cmp x x)))", " (import m) (def h ((p i64)) -> i64 (m/f p))"),
	)
	ok := alAnd(
		alHead(gr),
		func() any {
			return alAnd(
				alHead(br),
				func() any {
					return alAnd(
						alHead(cnt),
						func() any {
							return alAnd(
								alHead(eq1),
								func() any {
									return alAnd(
										alHead(eq2),
										func() any {
											return alAnd(
												alHead(eq3),
												func() any {
													return ((alHead(eqb1) == nil) && (alHead(eqb2) == nil) && (alHead(eqb3) == nil))
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	return xanStReport(
		"t11-int-num-modtraits-v2",
		ok,
		func() any {
			if (!alTruthy(alHead(gr))) {
				return alCat("positive suite failed: ", alStr(alTail(gr)))
			} else if (!alTruthy(alHead(br))) {
				return alCat("negative suite failed: ", alStr(alTail(br)))
			} else if (!alTruthy(alHead(cnt))) {
				return alCat("counted positive failed: ", alStr(alTail(cnt)))
			} else if (!alTruthy(alHead(eq1))) {
				return alCat("int equivalence failed: ", alStr(alTail(eq1)))
			} else if (!alTruthy(alHead(eq2))) {
				return alCat("module-trait equivalence failed: ", alStr(alTail(eq2)))
			} else if (!alTruthy(alHead(eq3))) {
				return alCat("default-method equivalence failed: ", alStr(alTail(eq3)))
			} else if alTruthy(alHead(eqb1)) {
				return "a drifted exact-int body was accepted as equivalent"
			} else if alTruthy(alHead(eqb2)) {
				return "a drifted default-method body was accepted as equivalent"
			} else if alTruthy(alHead(eqb3)) {
				return "a drifted module impl was accepted as equivalent"
			} else {
				return alCat("positive=", alStr(alTail(gr)), " rejected=", alStr(alTail(br)), "/", alStr(alTail(br)), " defuns=", alStr(alAt(alTail(cnt), 0)), " vcs=", alStr(alAt(alTail(cnt), 3)), " kernel_certs=", alStr(alAt(alTail(cnt), 4)), " equiv_valid=3/3 equiv_bad_rejected=3/3")
			}
		}(),
	)
}

// Wave-T11 positives, part 1: exact `int` arithmetic and widening, traits at `int`, module-scoped traits and
// impls, `:super` bounds, default methods, and the first parameterized-impl monomorphizations.
// local
func xanStT11GoodCore(eqtr any, ordtr any, ordim any, modtr any, ptr any, pim any) any {
	return []any{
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
		alCat("(trait (Tg c) (tg ((x c)) -> i64))", " (impl (Tg int) (def tg ((x int)) -> i64 (cond ((< x 0) -1) (t 1))))", " (def useit ((p int)) -> i64 (tg p))"),
		modtr,
		alCat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (module m (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
		alCat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def- (mx (a Ordr)) ((x a) (y a)) -> a (if (>= (cmp x y) 0) x y))", " (def f ((x i64)) -> i64 (mx x x)))"),
		alCat("(module m (export Ordr cmp)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))", " (module n (import m) (export h) (def h ((x i64)) -> i64 (cmp x x)))"),
		alCat(eqtr, ordtr, ordim, " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))", " (def usesame ((p i64)) -> bool (same p p))"),
		alCat(eqtr, ordtr, ordim, " (def usele ((p i64) (q i64)) -> bool (le p q))"),
		alCat(eqtr, ordtr, " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0) (def le ((x i64) (y i64)) -> bool t))", " (def usele ((p i64) (q i64)) -> bool (le p q))"),
		alCat("(module m (export f)", " (trait (Eqv a) (eqp ((x a) (y a)) -> bool))", " (trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64)", "   (def ne ((x a) (y a)) -> bool (not (eqp x y))))", " (impl (Eqv i64) (def eqp ((x i64) (y i64)) -> bool (= x y)))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def f ((p i64) (q i64)) -> bool (ne p q)))"),
		alCat(eqtr, "(trait (Ordr a) :super ((Eqv a)) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def (same (a Ordr)) ((x a) (y a)) -> bool (eqp x y))", " (def usesame ((p i64)) -> bool (same p p))"),
		alCat(ptr, " (impl (Ordr (list i64)) (def cmp ((x (list i64)) (y (list i64))) -> i64 0))", " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
		alCat(ptr, pim, " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
		alCat(ptr, pim, " (def h ((xs (list (list i64)))) -> i64 (cmp xs xs))"),
		alCat(ptr, pim, " (def h ((xs (list i64)) (n i64)) -> i64 (+ (cmp xs xs) (cmp n n)))"),
		alCat(ptr, " (impl (Ordr str) (def cmp ((x str) (y str)) -> i64 0))", " (impl ((a Ordr) (b Ordr)) (Ordr (pair a b))", "  (def cmp ((x (pair a b)) (y (pair a b))) -> i64 7))", " (def h ((p (pair i64 str))) -> i64 (cmp p p))"),
		alCat("(struct Score (tag str) (pts i64))", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64", "   (ensures (and (>= result -1) (<= result 1)))))", " (impl (Ordr Score) (def cmp ((x Score) (y Score)) -> i64 0))", " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))", " (def h ((xs (list Score))) -> i64 (cmp xs xs))"),
		alCat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr int)", "  (def cmp ((x int) (y int)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))", pim, " (def h ((xs (list int))) -> i64 (cmp xs xs))"),
	}
}

// Wave-T11 positives, part 2: constrained generics at container instances, supertrait chains over parameterized
// impls, and the red-team and review-finding programs that must still verify.
// local
func xanStT11GoodContainers(eqtr any, ptr any, pim any) any {
	return []any{
		alCat(ptr, pim, " (def (mx (c Ordr)) ((x c) (y c)) -> i64 (cmp x y))", " (def h ((xs (list i64))) -> i64 (mx xs xs))"),
		alCat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 (if (null x) 0 1)))", " (def f ((xs (list i64))) -> i64 (cmp xs xs)))"),
		alCat(eqtr, "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (impl ((a Eqv)) (Eqv (list a))", "  (def eqp ((x (list a)) (y (list a))) -> bool (null x)))", pim, " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
		"(def f ((x int)) -> int (+ x x)) (def g ((x i64) (y int)) -> int (+ x y))",
		alCat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64)", "  (def le ((x a) (y a)) -> bool (<= (cmp x y) 0)))", " (impl (Ordr (list i64))", "  (def cmp ((x (list i64)) (y (list i64))) -> i64 0))", " (def h ((xs (list i64))) -> bool (le xs xs))"),
		alCat(ptr, " (module m (export f)", "  (def (f (a Ordr)) ((x a) (y a)) -> i64 (cmp x y)))"),
		alCat("(module m (export Ordr cmp)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))", " (import m) (struct Bx (w i64))", " (impl (m/Ordr Bx) (def cmp ((x Bx) (y Bx)) -> i64 0))", " (def h ((b Bx)) -> i64 (cmp b b))"),
		alCat("(module m (export Ordr)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64)", "  (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0)))))", " (import m) (def h ((p i64)) -> i64 (cmp p p))"),
		alCat("(trait (Dbl a) (sq ((x a)) -> a))", " (impl (Dbl int) (def sq ((x int)) -> int (* x x)))", " (def main () -> int (sq 1000000000000000000000000))"),
		"(def f ((x int)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
		"(def f ((x num)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
		"(def f ((x int)) -> bool (fixnump x))",
		"(def f ((x int)) -> i64 (if (and (fixnump x) (fx> x 0)) (fx- x 1) 0))",
		"(def f ((x int)) -> (i64 (>= result 0)) (if (fixnump x) (if (fx>= x 0) x 0) 0))",
		alCat("(trait (Ab a) (v ((x a)) -> i64)", " (def absv ((x a)) -> (i64 (>= result 0))", "  (let ((n (v x))) (if (fx>= n 0) n 0))))", " (impl (Ab i64) (def v ((x i64)) -> i64 x))", " (def g ((p i64)) -> i64 (absv p))"),
		alCat("(trait (Sc a) (sc ((x a)) -> (i64 (>= result 0))))", " (impl (Sc i64) (def sc ((x i64)) -> (i64 (>= result 0)) 1))", " (def g ((p i64)) -> i64 (sc p))"),
		alCat("(trait (Sc a) (sc ((x a) (y i64)) -> i64))", " (impl (Sc i64)", "  (def sc ((x i64 (and (>= x 0) (<= x 10))) (y i64 (and (> y 0) (< y 10)))) -> i64 (fx+ x y)))", " (def g ((p i64)) -> i64 (requires (and (>= p 0) (<= p 10))) (sc p 1))"),
		"(struct Num (v int)) (def f ((n Num)) -> int (Num-v n))",
		"(type Num i64) (def f ((n Num)) -> i64 n)",
		"(data Num (Small (v i64)) (Big (v int))) (def f ((n Num)) -> i64 (match n ((Small v) 0) ((Big v) 1)))",
		alCat("(trait (Num a) (nv ((x a)) -> i64))", " (impl (Num i64) (def nv ((x i64)) -> i64 x))", " (def g ((p i64)) -> i64 (nv p))"),
		"(def f ((x num)) -> num x)",
	}
}

// Wave-T11 negatives, part 1: fixnum-only operators and narrowing out of `int`/`num`, unmodelled `num` and `f64`
// impl types, module trait privacy, supertrait and default-method obligations, and parameterized-impl errors.
// local
func xanStT11BadCore(eqtr any, ordtr any, modtr any, ptr any, pim any, deepty any) any {
	return []any{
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
		alCat(modtr, " (module n (export g) (def g ((x i64)) -> i64 (cmp x x)))"),
		alCat("(module m (export f) (trait (Int a) (cm ((x a)) -> i64))", " (impl (Int i64) (def cm ((x i64)) -> i64 0)) (def f ((x i64)) -> i64 (cm x)))"),
		alCat("(module m (export f)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64) (eqp ((x a) (y a)) -> bool))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def f ((x i64)) -> i64 (cmp x x)))"),
		"(trait (Ordr a) :super (Nope a) (cmp ((x a) (y a)) -> i64))",
		"(trait (Ordr a) :super (Ordr a) (cmp ((x a) (y a)) -> i64))",
		alCat(eqtr, "(trait (Ordr a) :super (Eqv b) (cmp ((x a) (y a)) -> i64))"),
		alCat(eqtr, "(trait (Ordr a) :super ((Eqv a) (Eqv a)) (cmp ((x a) (y a)) -> i64))"),
		alCat("(trait (Eqv a) (eqp ((x a) (y a)) -> bool))", " (trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", " (def u ((p i64)) -> i64 (cmp p p))"),
		alCat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64", "   (ensures (and (>= result -1) (<= result 1))))", "  (def dbl ((x a) (y a)) -> i64 (ensures (>= result 0)) (cmp x y)))", " (impl (Ordr i64)", "  (def cmp ((x i64) (y i64)) -> i64 (cond ((fx< x y) -1) ((fx> x y) 1) (t 0))))"),
		alCat(eqtr, "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64)", "  (shw ((x a)) -> str))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))"),
		alCat(eqtr, ordtr, " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)", "  (def zz ((x i64) (y i64)) -> bool t))"),
		alCat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64))", pim, " (def h ((xs (list str))) -> i64 (cmp xs xs))"),
		alCat(ptr, pim, " (impl ((b Ordr)) (Ordr (list b)) (def cmp ((x (list b)) (y (list b))) -> i64 1))"),
		alCat(ptr, pim, " (def h ((xs ", deepty, ")) -> i64 (cmp xs xs))"),
		alCat(eqtr, "(trait (Ordr a) :super (Eqv a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0))", pim, " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
		alCat(ptr, " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 (ensures (>= result 1)) 0))", " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
		alCat(ptr, " (impl ((a Ordr)) (Ordr a) (def cmp ((x a) (y a)) -> i64 0))"),
		alCat(ptr, " (impl ((a Ordr) (b Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 0))"),
		alCat(ptr, " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> str !io 0))", " (def h ((n i64)) -> i64 n)"),
		alCat(ptr, " (impl ((a Ordr)) (Ordr (list a))", "  (def zzz ((x (list a)) (y (list a))) -> i64 0))", " (def h ((n i64)) -> i64 n)"),
		alCat("(trait (Ordr a) (cmp ((x a) (y a)) -> i64) (shw ((x a)) -> str))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)", "  (def shw ((x i64)) -> str \"i\"))", " (impl ((a Ordr)) (Ordr (list a))", "  (def cmp ((x (list a)) (y (list a))) -> i64 0))", " (def h ((n i64)) -> i64 n)"),
	}
}

// Wave-T11 negatives, part 2: the red-team regressions and adversarial-review findings, each a verified-OK false
// pass before this wave, which must now fail closed.
// local
func xanStT11BadRedteam(ptr any, pim any) any {
	return []any{
		"(data Bxx (Mkx (v int))) (def f ((b Bxx)) -> i64 (match b ((Mkx v) (+ v v))))",
		"(def f ((x int)) -> i64 (let (((y i64) (+ x 0))) y))",
		"(struct ISx (n i64) (s str)) (def f ((x int)) -> ISx (make-ISx (+ x x) \"a\"))",
		alCat("(def (id-rec a) ((n i64) (x a)) -> a (requires (>= n 0)) (decreases n)", "  (if (= n 0) x (id-rec (- n 1) x)))", " (def f ((x int)) -> i64 (ensures (<= result 1152921504606846975))", "  (+ (id-rec 0 x) (id-rec 0 x)))"),
		alCat("(trait (Tgx a) (tgx ((x a)) -> i64))", " (impl (Tgx int) (def tgx ((x int)) -> i64 1))", " (impl (Tgx integer) (def tgx ((x integer)) -> i64 2))", " (def f ((x int)) -> i64 (ensures (= result 3)) (+ (tgx x) (tgx x)))"),
		"(def f ((x i64)) -> i64 (let (((y num) x)) (fx+ y 0)))",
		"(def f ((x i64)) -> i64 (bind ((y num)) (values x) (fx+ y 0)))",
		"(def f ((x i64)) -> i64 (let (((y int) x)) (fx+ y 0)))",
		alCat("(module m (export f)", " (trait (Sec a) (sec ((x a)) -> i64))", " (impl (Sec i64) (def sec ((x i64)) -> i64 42))", " (def f ((x i64)) -> i64 (sec x)))", " (def g ((s i64)) -> i64 (m__sec s))"),
		alCat(ptr, " (impl (Ordr (list i64))", "  (def cmp ((x (list i64)) (y (list i64))) -> i64 1))", pim, " (def h ((xs (list i64))) -> i64 (cmp xs xs))"),
		alCat("(module m (export Ordr cmp)", " (trait (Ordr a) (cmp ((x a) (y a)) -> i64))", " (impl (Ordr i64) (def cmp ((x i64) (y i64)) -> i64 0)))", " (import m) (struct Bx (w i64))", " (impl (m/Ordr Bx) (def m/cmp ((x Bx) (y Bx)) -> i64 0))", " (def h ((b Bx)) -> i64 (cmp b b))"),
		"(def f ((x int)) -> i64 (if (fixnump x) 0 (fx+ x 0)))",
		"(def f ((x int)) -> i64 (if (not (fixnump x)) (fx+ x 0) 0))",
		"(def f ((x int) (b bool)) -> i64 (if b (fx+ x 0) 0))",
		"(def fixnump ((y int)) -> bool t) (def f ((x int)) -> i64 (if (fixnump x) (fx+ x 0) 0))",
		"(def f ((x num)) -> i64 (if (fixnump x) 0 (fx+ x 0)))",
		alCat("(trait (Dbl a) (sq ((x a)) -> a))", " (impl (Dbl i64) (def sq ((x i64)) -> i64 (fx* x x)))", " (def main () -> i64 (sq 1000000000000000000000000))"),
		alCat("(trait (Ab a) (v ((x a)) -> i64) (def absv ((x a)) -> (i64 (>= result 0)) (fx- 0 1)))", " (impl (Ab i64) (def v ((x i64)) -> i64 x))", " (def g ((p i64)) -> i64 (absv p))"),
		alCat("(trait (Sc a) (sc ((x a) (y i64)) -> i64))", " (impl (Sc i64)", "  (def sc ((x i64 (and (>= x 0) (<= x 10))) (y i64 (and (> y 0) (< y 10)))) -> i64 (fx+ x y)))", " (def g ((p i64)) -> i64 (sc p 1))"),
		"(trait (Ord num) (cmp ((x num)) -> i64)) (def f ((p i64)) -> i64 1)",
		"(trait (Ord number) (cmp ((x number)) -> i64)) (def f ((p i64)) -> i64 1)",
		alCat("(trait (Shw a) (shw ((x a)) -> i64)) (impl (Shw i64) (def shw ((x i64)) -> i64 0))", " (def (pick (num Shw)) ((x num)) -> i64 (shw x)) (def g ((p i64)) -> i64 (pick p))"),
		alCat("(trait (Shw a) (shw ((x a)) -> i64)) (impl (Shw i64) (def shw ((x i64)) -> i64 0))", " (impl ((num Shw)) (Shw (list num)) (def shw ((x (list num))) -> i64 1))", " (def g ((p (list i64))) -> i64 (shw p))"),
	}
}

// Build a nested Alien source fragment `pre` repeated `n` times around `core` with `suf` repeated `n` times.
// local
func xanStNestSrc(pre string, n int64, core string, suf string, ps []string, ss []string) string {
	if (n <= 0) {
		return bytesConcat(xanAppendFast(ps, alCons(core, ss)))
	} else {
		return xanStNestSrc(pre, alWrap((n - 1)), core, suf, alCons(pre, ps), alCons(suf, ss))
	}
}

// Verify deep `(cons 1 ...)`, `(and ...)`, and `(if ...)` chains discharge kernel-certified VCs without O(N^3) blowup.
// !caps: !io
func xanStDeepVcScaling() bool {
	sCons := alCat("(def f () -> (list i64) ", xanStNestSrc("(cons 1 ", 300, "nil", ")", nil, nil), ")")
	sAnd := alCat("(def f ((x i64)) -> bool (requires (fx> x 0)) ", xanStNestSrc("(and (fx> x 0) ", 600, "t", ")", nil, nil), ")")
	sIf := alCat("(def f ((x i64)) -> i64 (requires (fx>= x 0)) ", xanStNestSrc("(if (fx> x 0) 1 ", 600, "0", ")", nil, nil), ")")
	rCons := xanVerifySource(sCons)
	rAnd := xanVerifySource(sAnd)
	rIf := xanVerifySource(sIf)
	ok := alAnd(
		alHead(rCons),
		func() any {
			return alAnd(alHead(rAnd), func() any { return alHead(rIf) })
		},
	)
	print(alCat(func() any { if alTruthy(ok) { return "[PASS] " }; return "[FAIL] " }(), "deep-vc-scaling -- cons=300 and=600 if=600 kernel-certified ok"))
	return ok
}

