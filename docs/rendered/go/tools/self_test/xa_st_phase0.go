// [Alien pure view (go) | 179 fns, 0 structs | 25 effectful]
// effects: sys-exec=3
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
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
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
func alVecRef(v any, i int64) any { return alAt(v, i) }
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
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
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alApply(fn any, args any) any { _ = args; return fn }
func alValues(xs ...any) []any { return xs }

// Verify Phase 0 auditor handles Wave T7 forms (typed lambda/bind, effect-poly def, ?/tuple/future/values) while catching bugs and non-tail recursion.
func xatPhase0T7Selfcheck() any {
	okSrc := alCat("(type xa-OptInt (? i64))\n", "(type xa-PairIS (tuple i64 str))\n", "(type xa-FutInt (future i64))\n", "(type xa-MvIS (values i64 str))\n", "(struct xa-s-opt (v ?))\n", "(struct xa-s-tup (v tuple))\n", "(struct xa-s-fut (v future))\n", "(struct xa-s-val (v values))\n", "(def (xa-t7-poly a !e) ((x a) (f (fn (a) a !e))) -> a !e (funcall f x))\n", "(def (xa-t7-poly2 a !e) ((x a) (f (fn (a) a !e))) -> a (!io !e) (funcall f x))\n", "(def xa-t7-tail-bind ((x i64)) -> i64\n", "  (if (fx<= x 0) 0 (bind ((a i64)) (values (fx- x 1)) (xa-t7-tail-bind a))))\n", "(def xa-t7-use ((o (? i64)) (p (tuple i64 str)) (fut (future i64))) -> (values i64 str)\n", "  (let ((inc (lambda ((n i64) d) -> i64 (+ n d)))\n", "        (so (make-xa-s-opt o))\n", "        (st (make-xa-s-tup p))\n", "        (sf (make-xa-s-fut fut))\n", "        (sv (make-xa-s-val (values 1 2))))\n", "    (bind ((a i64) (b str)) (values (funcall inc (if (null o) 0 o) (at p 0)) (at p 1))\n", "      (mv-let ((k i64) s) (values (+ a (force fut)) b)\n", "        (let ((_keep (list so st sf sv)))\n", "          (values (xa-t7-poly k inc) s))))))\n")
	btr := xatAuditTailRec(xaStdParseLisp(alCat("(def xa-t7-nt-lam ((x i64)) -> i64 (let ((f (lambda ((y i64)) -> i64 (xa-t7-nt-lam y)))) (funcall f x)))\n", "(def xa-t7-nt-bind1 ((x i64)) -> i64 (bind ((a i64)) (values (xa-t7-nt-bind1 x)) a))\n", "(def xa-t7-nt-bind2 ((x i64)) -> i64 (bind ((a i64)) (values x) (+ 1 (xa-t7-nt-bind2 a))))\n")))
	bst := xatScAudit(xaStdParseLisp(alCat("(def xa-t7-ub-lam ((x i64)) -> i64 (funcall (lambda ((y i64)) -> i64 (+ y z)) x))\n", "(def xa-t7-ub-bind ((x i64)) -> i64 (bind ((a i64)) (values x) (+ a w)))\n", "(def xa-t7-bad-lu () (lambda ((v !vec)) (at v 0)))\n", "(def xa-t7-bad-lup () (lambda ((v (!vec i64))) (at v 0)))\n", "(def xa-t7-bad-lus () (lambda ((v \"!vec\")) (at v 0)))\n", "(def xa-t7-bad-lret () (lambda ((x i64)) -> !vec x))\n", "(def xa-t7-bad-ldup () (lambda ((x i64) x) x))\n", "(def xa-t7-bad-lnb () (lambda ((x i64)) -> i64))\n", "(def xa-t7-bad-bu () (bind ((v !vec)) (values (vec 1)) v))\n", "(def xa-t7-bad-bus () (bind ((v \"!vec\")) (values (vec 1)) v))\n", "(def xa-t7-bad-bd () (bind ((a i64) (a str)) (values 1 \"x\") a))\n", "(def (xa-t7-bad-cl a !e) ((x a)) -> a (!io missing-v) x)\n", "(type (xa-t7-bad-te !io) i64)\n", "(struct (xa-t7-bad-se !vec) (x i64))\n", "(data (xa-t7-bad-de !dyn) (xa-c i64))\n")))
	bcap := xatStaticAudit(xaStdParseLisp("(def (xa-t7-bad-cap !io) ((x i64)) x)\n"), map[any]any{})
	buniq := xatStaticAudit(xaStdParseLisp("(def (xa-t7-bad-uniq !vec) ((x i64)) x)\n"), map[any]any{})
	bemp := xatStaticAudit(xaStdParseLisp("(def (xa-t7-bad-empty !) ((x i64)) x)\n"), map[any]any{})
	okErr, _, _, _ := xatScPositive("t7 positive", okSrc)
	if alTruthy(okErr) {
		return okErr
	} else if alTruthy(xatMissingAny(btr, []any{"xa-t7-nt-lam", "xa-t7-nt-bind1", "xa-t7-nt-bind2"})) {
		return "t7 missed non-tail self-rec in typed lambda or bind"
	} else if alTruthy(xatMissingAny(
		bst,
		[]any{"xa-t7-ub-lam:unbound:z", "xa-t7-ub-bind:unbound:w", "xa-t7-bad-cl:unbound:missing-v"},
	)) {
		return "t7 missed unbound var in typed lambda, bind, or malformed cap list"
	} else if alTruthy(xatMissingAny(
		bst,
		[]any{
			"xa-t7-bad-lu:bad_lambda",
			"xa-t7-bad-lup:bad_lambda",
			"xa-t7-bad-lus:bad_lambda",
			"xa-t7-bad-lret:bad_lambda",
			"xa-t7-bad-ldup:bad_lambda",
			"xa-t7-bad-lnb:bad_lambda",
			"xa-t7-bad-bu:bad_mv_let",
			"xa-t7-bad-bus:bad_mv_let",
			"xa-t7-bad-bd:bad_mv_let",
		},
	)) {
		return "t7 missed invalid typed lambda or bind form"
	} else if ((member("def:bad_hdr", bcap) == nil) ||
		(member("def:bad_hdr", buniq) == nil) ||
		(member("def:bad_hdr", bemp) == nil) ||
		alTruthy(xatMissingAny(bst, []any{"type:bad_decl", "struct:bad_hdr", "data:bad_hdr"}))) {
		return "t7 missed invalid effect/type parameter header"
	} else {
		return nil
	}
}

// Verify the Phase 0 auditor reads Wave-T9A forms (typed &rest binders, typed actors (pid M), closed unions)
// cleanly: no false static issues, arity counts only the fixed leading parameters, a variadic call with
// any number of rest arguments passes, and under-application plus bad rest/lambda shapes are still caught.
func xatPhase0T9aSelfcheck() any {
	okSrc := alCat("(type xa-t9a-u (or i64 str))\n", "(type xa-t9a-ou (? (or i64 str)))\n", "(struct xa-s-t9a (v (or i64 str)) (p (pid i64)))\n", "(def xa-t9a-pick ((x (or i64 str))) -> (or i64 str) x)\n", "(def xa-t9a-pid ((p (pid i64))) -> (pid i64) p)\n", "(def xa-t9a-rest ((a i64) &rest (xs (list i64))) -> i64 (fx+ a (len xs)))\n", "(def xa-t9a-rest-bare ((a i64) &rest xs) -> i64 (fx+ a (len xs)))\n", "(def xa-t9a-use ((n i64) (p (pid i64))) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n", "    (fx+ (xa-t9a-rest n)\n", "         (fx+ (xa-t9a-rest n n n)\n", "              (fx+ (xa-t9a-rest-bare n n)\n", "                   (fx+ (funcall f n n n)\n", "                        (len (list (xa-t9a-pick n)\n", "                                   (make-xa-s-t9a n (xa-t9a-pid p))))))))))\n")
	badIss := xatScAudit(xaStdParseLisp(alCat("(def xa-t9a-bad-lu () (lambda ((a i64) &rest (zs !vec)) a))\n", "(def xa-t9a-bad-ub ((a i64) &rest (zs (list i64))) (fx+ a (len qq)))\n")))
	baIss := xatScAudit(xaStdParseLisp(alCat("(def xa-t9a-r2 ((a i64) &rest (xs (list i64))) -> i64 a)\n", "(def xa-t9a-f1 ((a i64)) -> i64 a)\n", "(def xa-t9a-call3 ((a i64)) -> i64 (xa-t9a-r2 a a a))\n", "(def xa-t9a-call1 ((a i64)) -> i64 (xa-t9a-r2 a))\n", "(def xa-t9a-call0 () -> i64 (xa-t9a-r2))\n", "(def xa-t9a-call2 ((a i64)) -> i64 (xa-t9a-f1 a a))\n")))
	okErr, okAr, _, _ := xatScPositive("t9a positive", okSrc)
	if alTruthy(okErr) {
		return okErr
	} else if (!(alMapGetOr(okAr, "xa-t9a-rest", -1) == 1)) {
		return "t9a &rest arity must count only the fixed leading parameters"
	} else if (!(alMapGetOr(okAr, "xa-t9a-rest-bare", -1) == 1)) {
		return "t9a bare &rest arity must count only the fixed leading parameters"
	} else if (!(alHas(okAr, xatVarfnKey("xa-t9a-rest")))) {
		return "t9a arity table lost the variadic marker for a typed &rest def"
	} else if (!(alHas(okAr, xatVarfnKey("xa-t9a-rest-bare")))) {
		return "t9a arity table lost the variadic marker for a bare &rest def"
	} else if alHas(okAr, xatVarfnKey("xa-t9a-pick")) {
		return "t9a marked a fixed-arity def as variadic"
	} else if (member("xa-t9a-bad-lu:bad_lambda", badIss) == nil) {
		return "t9a missed a !unique typed &rest lambda binder"
	} else if (member("xa-t9a-bad-ub:unbound:qq", badIss) == nil) {
		return "t9a missed an unbound variable in a typed &rest def body"
	} else if (!(member("xa-t9a-call3:arity:xa-t9a-r2", baIss) == nil)) {
		return "t9a flagged a valid variadic call with two rest arguments as over-application"
	} else if (!(member("xa-t9a-call1:arity:xa-t9a-r2", baIss) == nil)) {
		return "t9a flagged a valid variadic call with zero rest arguments as an arity error"
	} else if (member("xa-t9a-call0:arity:xa-t9a-r2", baIss) == nil) {
		return "t9a missed an under-applied call to a typed &rest def"
	} else if (member("xa-t9a-call2:arity:xa-t9a-f1", baIss) == nil) {
		return "t9a missed an over-applied call to a fixed-arity def"
	} else {
		return nil
	}
}

// Verify the Phase 0 auditor handles Wave-T9B forms (effect-parameterized struct/data/type headers and
// length-indexed vector annotations) while still catching body bugs and rejecting concrete capability binders.
func xatPhase0T9bSelfcheck() any {
	okSrc := alCat("(type (xa-t9b-handler !e) (fn (i64) i64 !e))\n", "(type xa-t9b-v4 (f64-vec 4))\n", "(struct (xa-s-t9b !e) (h (fn (i64) i64 !e)) (v (f64-vec 4)))\n", "(data (xa-d-t9b !e) (xa-t9b-mk (f (fn () i64 !e))))\n", "(def (xa-t9b-run !e) ((s (xa-s-t9b !e)) (x i64)) -> i64 !e (funcall (xa-s-t9b-h s) x))\n", "(def xa-t9b-lanes ((v (f64-vec 4)) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n", "  (fx+ (f64-vec-len v) (fx+ (len w) (i64-vec-len b))))\n", "(def xa-t9b-use ((s (xa-s-t9b !io)) (v xa-t9b-v4) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n", "  (fx+ (xa-t9b-run s 1) (xa-t9b-lanes v w b)))\n")
	badIss := xatScAudit(xaStdParseLisp("(def xa-t9b-bad-ub ((v (f64-vec 4))) -> i64 (fx+ (f64-vec-len v) qq))\n"))
	badHdrTnames := xatCollectTypeNamesLoop(
		xaStdParseLisp(alCat("(struct (xa-s-t9b-bad !io) (x i64))\n", "(type (xa-t9b-bad-u !vec) i64)\n", "(struct (xa-s-t9b-dup !e !e) (x i64))\n")),
		nil,
	)
	okErr, okAr, _, okTnames := xatScPositive("t9b positive", okSrc)
	if alTruthy(okErr) {
		return okErr
	} else if (member("xa-s-t9b", okTnames) == nil) {
		return "t9b dropped an effect-parameterized struct type name"
	} else if (member("xa-t9b-handler", okTnames) == nil) {
		return "t9b dropped an effect-parameterized type alias name"
	} else if (!(alMapGetOr(okAr, "xa-t9b-run", -1) == 2)) {
		return "t9b miscounted the arity of a def taking an effect-parameterized struct"
	} else if (!(alMapGetOr(okAr, "xa-t9b-lanes", -1) == 3)) {
		return "t9b miscounted the arity of a def taking length-indexed vector parameters"
	} else if (!(alMapGetOr(okAr, "make-xa-s-t9b", -1) == 2)) {
		return "t9b miscounted the constructor arity of an effect-parameterized struct"
	} else if (!(alMapGetOr(okAr, "xa-s-t9b-h", -1) == 1)) {
		return "t9b lost a field accessor of an effect-parameterized struct"
	} else if (!(badHdrTnames == nil)) {
		return "t9b accepted a concrete capability, uniqueness, or duplicate effect binder in a type header"
	} else if (member("xa-t9b-bad-ub:unbound:qq", badIss) == nil) {
		return "t9b missed an unbound variable in a length-indexed vector def body"
	} else {
		return nil
	}
}

// Verify the Phase 0 auditor handles Wave-T9C forms (trait declarations, impl method clauses, and
// trait-constrained generic def headers) while still catching body bugs, non-tail impl recursion, and
// malformed trait/impl declarations.
// Verify the Phase 0 auditor handles Wave T11 syntax: `int`/`num` primitive type annotations, a trait header
// carrying `:super <spec>`, default `(def ...)` methods inside a trait body, and parameterized
// `(impl ((a Ord)) (Ord (list a)) ...)` blocks, while still catching real bugs inside both of the new shapes.
func xatPhase0T11Selfcheck() any {
	okSrc := alCat("(struct xa-t11-pi (v int))\n", "(struct xa-t11-pn (v num))\n", "(trait (xa-t11-eq a) (xa-t11-eqp ((x a) (y a)) -> bool))\n", "(trait (xa-t11-ord a) :super (xa-t11-eq a)\n", "  (xa-t11-cmp ((x a) (y a)) -> int)\n", "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n", "(impl (xa-t11-ord i64)\n", "  (def xa-t11-cmp ((x int) (y int)) -> int (fx- x y)))\n", "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n", "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int 0))\n", "(def xa-t11-scale ((x num) (k num)) -> num (* x k))\n", "(def (xa-t11-max (a xa-t11-ord)) ((x a) (y a)) -> a (if (xa-t11-lt x y) y x))\n")
	badIss := xatScAudit(xaStdParseLisp(alCat("(trait (xa-t11-ord a)\n", "  (xa-t11-cmp ((x a) (y a)) -> int)\n", "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n", "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n", "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int (fx+ 1 zz)))\n", "(def xa-t11-call ((x int)) -> bool (xa-t11-lt x))\n")))
	badDefIss := xatScAudit(xaStdParseLisp(alCat("(trait (xa-t11-bad a) :super (xa-t11-eq a)\n", "  (def xa-t11-dflt ((x a)) -> int (fx+ 1 ww)))\n")))
	badTr := xatAuditTailRec(xaStdParseLisp(alCat("(trait (xa-t11-num a)\n", "  (def xa-t11-dbl ((x a)) -> int (if (fx= x 0) 0 (fx+ 1 (xa-t11-dbl (fx- x 1))))))\n", "(impl ((a xa-t11-num)) (xa-t11-num (list a))\n", "  (def xa-t11-tri ((x (list a))) -> int (fx+ 1 (xa-t11-tri x))))\n")))
	badDeclIss := xatScAudit(xaStdParseLisp(alCat("(trait (xa-t11-bad2 a) :super (xa-t11-eq a) (xa-t11-m))\n", "(impl ((a xa-t11-bad2)) xa-t11-bad2 (def xa-t11-m ((x int)) -> int 1))\n")))
	okErr, okAr, okNames, okTnames := xatScPositive("t11 positive", okSrc)
	if alTruthy(okErr) {
		return okErr
	} else if (!(alMapGetOr(okAr, "make-xa-t11-pi", -1) == 1)) {
		return "t11 misread an `int` struct field type as a second field"
	} else if (!(alMapGetOr(okAr, "make-xa-t11-pn", -1) == 1)) {
		return "t11 misread a `num` struct field type as a second field"
	} else if (member("xa-t11-ord", okTnames) == nil) {
		return "t11 dropped the type name of a trait declaring a supertrait"
	} else if (!(alMapGetOr(okAr, "xa-t11-cmp", -1) == 2)) {
		return "t11 miscounted the declared arity of a trait method past a :super entry"
	} else if (!(alMapGetOr(okAr, "xa-t11-lt", -1) == 2)) {
		return "t11 miscounted the arity of a trait default method"
	} else if (member("xa-t11-lt", okNames) == nil) {
		return "t11 dropped a trait default method from the namespace audit"
	} else if alHas(okAr, "def") {
		return "t11 registered a trait default method under the `def` keyword"
	} else if (member("xa-t11-cmp:unbound:zz", badIss) == nil) {
		return "t11 missed an unbound variable in a parameterized impl method body"
	} else if (member("xa-t11-call:arity:xa-t11-lt", badIss) == nil) {
		return "t11 missed an under-applied call to a trait default method"
	} else if (member("xa-t11-dflt:unbound:ww", badDefIss) == nil) {
		return "t11 missed an unbound variable in a trait default method body"
	} else if (member("xa-t11-dbl", badTr) == nil) {
		return "t11 missed non-tail direct self-recursion in a trait default method"
	} else if (member("xa-t11-tri", badTr) == nil) {
		return "t11 missed non-tail direct self-recursion in a parameterized impl method"
	} else if (member("trait:bad_hdr", badDeclIss) == nil) {
		return "t11 accepted a trait method signature with no parameter list past a :super entry"
	} else if (member("impl:bad_hdr", badDeclIss) == nil) {
		return "t11 accepted a parameterized impl with no (Trait Type) header"
	} else {
		return nil
	}
}

func xatPhase0T9cSelfcheck() any {
	okSrc := alCat("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n", "(trait (xa-t9c-show b) (xa-t9c-shw ((x b)) -> str))\n", "(impl (xa-t9c-ord i64)\n", "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 1)))\n", "(impl (xa-t9c-show sym)\n", "  (def xa-t9c-shw ((x sym)) -> str (str x)))\n", "(def (xa-t9c-max (a xa-t9c-ord) (b xa-t9c-show) !e) ((x a) (y a) (tg b)) -> str !e\n", "  (cat (xa-t9c-shw tg) (str (if (fx> (xa-t9c-cmp x y) 0) x y))))\n")
	badIss := xatScAudit(xaStdParseLisp(alCat("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n", "(impl (xa-t9c-ord i64)\n", "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (fx+ x qq)))\n", "(def xa-t9c-call ((x i64)) -> i64 (xa-t9c-cmp x))\n")))
	badTr := xatAuditTailRec(xaStdParseLisp(alCat("(trait (xa-t9c-num a) (xa-t9c-dbl ((x a)) -> a))\n", "(impl (xa-t9c-num i64)\n", "  (def xa-t9c-dbl ((x i64)) -> i64 (if (fx= x 0) 0 (fx+ 1 (xa-t9c-dbl (fx- x 1))))))\n")))
	badDeclIss := xatScAudit(xaStdParseLisp(alCat("(trait xa-t9c-flat (xa-t9c-m ((x a)) -> i64))\n", "(impl xa-t9c-ord (def xa-t9c-m ((x i64)) -> i64 1))\n")))
	modSrc := alCat("(trait (xa-t9cm/ord a) (xa-t9cm/cmp ((x a) (y a)) -> i64))\n", "(struct xa-t9cm/pt (x i64))\n", "(impl (xa-t9cm/ord xa-t9cm/pt)\n", "  (def xa-t9cm/cmp ((p xa-t9cm/pt) (q xa-t9cm/pt)) -> i64\n", "    (fx- (xa-t9cm/pt-x p) (xa-t9cm/pt-x q))))\n", "(def (xa-t9cm/max (a xa-t9cm/ord)) ((x a) (y a)) -> a\n", "  (if (fx> (xa-t9cm/cmp x y) 0) x y))\n")
	okErr, okAr, okNames, okTnames := xatScPositive("t9c positive", okSrc)
	modErr, modAr, modNames, modTnames := xatScPositive("t9c module-scoped", modSrc)
	if alTruthy(okErr) {
		return okErr
	} else if (member("xa-t9c-ord", okTnames) == nil) {
		return "t9c dropped a trait declaration type name"
	} else if (!(alMapGetOr(okAr, "xa-t9c-cmp", -1) == 2)) {
		return "t9c miscounted the declared arity of a trait method"
	} else if (!(alMapGetOr(okAr, "xa-t9c-max", -1) == 3)) {
		return "t9c miscounted the arity of a trait-constrained generic def"
	} else if (member("xa-t9c-cmp", okNames) == nil) {
		return "t9c dropped a trait method from the namespace audit"
	} else if alTruthy(modErr) {
		return modErr
	} else if (member("xa-t9cm/ord", modTnames) == nil) {
		return "t9c dropped the type name of a trait declared inside a module"
	} else if (!(alMapGetOr(modAr, "xa-t9cm/cmp", -1) == 2)) {
		return "t9c miscounted the declared arity of a module trait method"
	} else if (!(alMapGetOr(modAr, "xa-t9cm/max", -1) == 2)) {
		return "t9c miscounted the arity of a module constrained generic def"
	} else if (member("xa-t9cm/cmp", modNames) == nil) {
		return "t9c dropped a module trait method from the namespace audit"
	} else if (member("xa-t9c-cmp:unbound:qq", badIss) == nil) {
		return "t9c missed an unbound variable in an impl method body"
	} else if (member("xa-t9c-call:arity:xa-t9c-cmp", badIss) == nil) {
		return "t9c missed an under-applied call to a trait method"
	} else if (member("xa-t9c-dbl", badTr) == nil) {
		return "t9c missed non-tail direct self-recursion in an impl method body"
	} else if (member("trait:bad_hdr", badDeclIss) == nil) {
		return "t9c accepted a trait declaration without a (Name a) header"
	} else if (member("impl:bad_hdr", badDeclIss) == nil) {
		return "t9c accepted an impl declaration without a (Trait Type) header"
	} else {
		return nil
	}
}

// Phase 0 lint of the Phase 23 corpus: a missing or malformed `;; regress:` header or NAME.expected fails here, in the
// cheap static gate, instead of only in a full corpus run. Returns nil, or the first problem found.
// !caps: !fs-ro
func xatPhase0RegressLint(rdir any) any {
	st := sysStat(rdir)
	if ((st == nil) || (!((nth(2, st) & 61440) == 16384))) {
		return nil
	} else {
		return xatPhase0RegressLintLoop(rdir, xatRgCollectFiles(sysReaddir(rdir), nil))
	}
}

// Applies Phase 23's case checks (header prefix, strict mode list, NAME.expected) to each corpus file in turn.
// !caps: !fs-ro
func xatPhase0RegressLintLoop(rdir any, files any) any {
	if (files == nil) {
		return nil
	} else {
		f := alHead(files)
		name := alSub(f, 0, alWrap((alLen(f) - 4)))
		hdr := xatFirstLine(readFile(xatPathJoin(rdir, f)))
		hdrOk := xatStartswith(hdr, ";; regress:")
		mpos := stringFind(hdr, "modes=", 0)
		mres := func() any {
			if alTruthy(hdrOk) {
				return xatRgModesLoop(
					func() any { if (mpos < 0) { return "o1,o2,gc64k,eval" }; return alSub(hdr, alWrap((mpos + 6)), alLen(hdr)) }(),
					nil,
				)
			} else {
				return alCons(nil, nil)
			}
		}()
		if (!alTruthy(hdrOk)) {
			return alCat(f, ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '", xatTrunc(hdr, 80), "')")
		} else if (!(alHead(mres) == nil)) {
			return alCat(f, ": bad header modes: ", alHead(mres))
		} else if (alTail(mres) == nil) {
			return alCat(f, ": no modes would execute")
		} else if (!(alTruthy(xatStatExists(xatPathJoin(rdir, alCat(name, ".expected")))))) {
			return alCat(f, ": missing ", name, ".expected")
		} else {
			return xatPhase0RegressLintLoop(rdir, alTail(files))
		}
	}
}

// Map the Phase 0 `--dir` source directory to its checkout root (`.` for a bare relative `src`).
func xatSlRoot(dir any) any {
	d := alSub(dir, 0, xatStripTrailingSlash(dir, alLen(dir)))
	if alTruthy(xatContains(d, "/")) {
		return xatDirname(d)
	} else {
		return "."
	}
}

// Return the smaller of two fixnum indices.
// local
func xatSlMin(a any, b any) any {
	if (a < b) {
		return a
	} else {
		return b
	}
}

// Return the next index >= i of byte b (n when absent), reusing a cached hit p that is still at or past i.
// local
func xatSlNext(s any, i any, n any, b any, p any) any {
	if (p >= i) {
		return p
	} else {
		q := bytesFindByte(s, i, b)
		if (q < 0) {
			return n
		} else {
			return q
		}
	}
}

// Recognize the shared reader's atom delimiters: whitespace, `"`, `'`, `(`, `)`, `,`, `;` and backtick.
// local
func xatSlDelimP(cc any) any {
	return ((cc == 32) ||
		(cc == 10) ||
		(cc == 9) ||
		(cc == 13) ||
		(cc == 34) ||
		(cc == 39) ||
		(cc == 40) ||
		(cc == 41) ||
		(cc == 44) ||
		(cc == 59) ||
		(cc == 96))
}

// Count the run of backslashes ending just before index q, stopping at lo.
// local
func xatSlBsRun(s any, q any, lo any, k any) any {
	if ((q > lo) && (alAt(s, alWrap((q - 1))) == 92)) {
		return xatSlBsRun(s, alWrap((q - 1)), lo, alWrap((k + 1)))
	} else {
		return k
	}
}

// Return the index just past the closing `term` of a `"..."` or `|...|` body starting at lo; a `term` preceded by an
// odd backslash run is escaped (the shared reader's backslash-escapes-next-byte rule). -1 when unterminated.
// local
func xatSlDelimEnd(s any, i any, lo any, term any) any {
	q := bytesFindByte(s, i, term)
	if (q < 0) {
		return -1
	} else if ((xatSlBsRun(s, q, lo, 0) & 1) == 0) {
		return alWrap((q + 1))
	} else {
		return xatSlDelimEnd(s, alWrap((q + 1)), lo, term)
	}
}

// Report whether a `|` at m opens a quoted symbol: only at a token start (after a delimiter, a `,@` prefix, or the
// end le of the previous string or `|sym|` token), since the reader keeps a mid-atom `|` inside the atom.
// local
func xatSlBarStartP(s any, m any, le any) any {
	return alOr(
		(m == 0),
		func() any {
			return alOr(
				(m == le),
				func() any {
					return alOr(
						xatSlDelimP(alAt(s, alWrap((m - 1)))),
						func() any {
							return ((m >= 2) && (alAt(s, alWrap((m - 1))) == 64) && (alAt(s, alWrap((m - 2))) == 44))
						},
					)
				},
			)
		},
	)
}

// Return the index just past the `)` closing the list being skipped at the given depth, hopping between cached next
// `(` po, `)` pc, `"` pq, `;` ps and `|` pb hits (each the first at or after the cursor, n when absent); -1 when
// unterminated. Parens refresh only their own cache; xat-sl-skip-rare handles the reader's other tokens.
// local
func xatSlSkip(s any, n any, depth any, po any, pc any, pq any, ps any, pb any, le any) any {
	m := xatSlMin(xatSlMin(xatSlMin(po, pc), xatSlMin(pq, ps)), pb)
	if (m >= n) {
		return -1
	} else if (m == po) {
		q := bytesFindByte(s, alWrap((m + 1)), 40)
		return xatSlSkip(
			s,
			n,
			alWrap((depth + 1)),
			func() any { if (q < 0) { return n }; return q }(),
			pc,
			pq,
			ps,
			pb,
			le,
		)
	} else if (m == pc) {
		if (depth == 1) {
			return alWrap((m + 1))
		} else {
			q := bytesFindByte(s, alWrap((m + 1)), 41)
			return xatSlSkip(
				s,
				n,
				alWrap((depth - 1)),
				po,
				func() any { if (q < 0) { return n }; return q }(),
				pq,
				ps,
				pb,
				le,
			)
		}
	} else {
		return xatSlSkipRare(s, m, n, depth, po, pc, pq, ps, pb, le)
	}
}

// Handle a `;` comment, a `"..."` string, or a `|` (a quoted symbol only at a token start) at m inside a skipped
// list, then resume xat-sl-skip with every stale cache refreshed past the consumed token.
// local
func xatSlSkipRare(s any, m any, n any, depth any, po any, pc any, pq any, ps any, pb any, le any) any {
	c := alAt(s, m)
	m1 := alWrap((m + 1))
	e := func() any {
		if (c == 59) {
			nl := bytesFindByte(s, m1, 10)
			if (nl < 0) {
				return -1
			} else {
				return alWrap((nl + 1))
			}
		} else if ((c == 124) && (!(alTruthy(xatSlBarStartP(s, m, le))))) {
			return m1
		} else {
			return xatSlDelimEnd(s, m1, m1, c)
		}
	}()
	if (e < 0) {
		return -1
	} else {
		return xatSlSkip(
			s,
			n,
			depth,
			xatSlNext(s, e, n, 40, po),
			xatSlNext(s, e, n, 41, pc),
			xatSlNext(s, e, n, 34, pq),
			xatSlNext(s, e, n, 59, ps),
			xatSlNext(s, e, n, 124, pb),
			func() any { if ((c == 34) || ((c == 124) && (!(e == m1)))) { return e }; return le }(),
		)
	}
}

// Skip the rest of a list from body index i (depth 1), where le is the end of a just-read string or `|sym|` token.
// local
func xatSlSkipFrom(s any, i any, n any, le any) any {
	return xatSlSkip(
		s,
		n,
		1,
		xatSlNext(s, i, n, 40, -1),
		xatSlNext(s, i, n, 41, -1),
		xatSlNext(s, i, n, 34, -1),
		xatSlNext(s, i, n, 59, -1),
		xatSlNext(s, i, n, 124, -1),
		le,
	)
}

// Skip whitespace and `;` line comments from i, returning the next datum index (n at EOF).
// local
func xatSlWs(s any, i any, n any) any {
	j := bytesSkipWs(s, i)
	if ((j < n) && (alAt(s, j) == 59)) {
		e := bytesFindByte(s, j, 10)
		if (e < 0) {
			return n
		} else {
			return xatSlWs(s, alWrap((e + 1)), n)
		}
	} else {
		return j
	}
}

// Return the index just past the datum at i (after any `'`, backtick, `,` or `,@` prefixes), or -1 when it is missing
// or unterminated.
// local
func xatSlSkipDatum(s any, i any, n any) any {
	j := xatSlWs(s, i, n)
	if (j >= n) {
		return -1
	} else {
		c := alAt(s, j)
		j1 := alWrap((j + 1))
		if (c == 40) {
			return xatSlSkipFrom(s, j1, n, -1)
		} else if (c == 41) {
			return -1
		} else if ((c == 35) && (j1 < n) && (alAt(s, j1) == 40)) {
			return xatSlSkipFrom(s, alWrap((j + 2)), n, -1)
		} else if ((c == 39) || (c == 96)) {
			return xatSlSkipDatum(s, j1, n)
		} else if (c == 44) {
			return xatSlSkipDatum(
				s,
				func() any { if ((j1 < n) && (alAt(s, j1) == 64)) { return alWrap((j + 2)) }; return j1 }(),
				n,
			)
		} else if ((c == 34) || (c == 124)) {
			return xatSlDelimEnd(s, j1, j1, c)
		} else {
			return bytesScanAtom(s, j)
		}
	}
}

// Read the symbol at i (bare atom or unescaped `|sym|`) as `(values text end)`; text is nil for any other datum.
// local
func xatSlToken(s any, i any, n any) (any, any) {
	j := xatSlWs(s, i, n)
	if (j >= n) {
		return nil, j
	} else {
		c := alAt(s, j)
		if (c == 124) {
			ni, sv := xaStdReadDelimited(s, alWrap((j + 1)), n, 124)
			if (ni == nil) {
				return nil, n
			} else {
				return sv, ni
			}
		} else if alTruthy(xatSlDelimP(c)) {
			return nil, j
		} else {
			e := bytesScanAtom(s, j)
			return alSub(s, j, e), e
		}
	}
}

// Recognize the definition heads the fn cap applies to (`def`, `def-`, `defun`, `defun-local`, `defmacro`).
// local
func xatSlDefHeadP(h any) any {
	return (alEqual(h, "def") ||
		alEqual(h, "def-") ||
		alEqual(h, "defun") ||
		alEqual(h, "defun-local") ||
		alEqual(h, "defmacro"))
}

// Return the name after a definition head, also inside a generic `(name a !e)` header, or nil.
// local
func xatSlDefName(s any, i any, n any) any {
	j := xatSlWs(s, i, n)
	nm, _ := xatSlToken(
	s,
	func() any { if ((j < n) && (alAt(s, j) == 40)) { return alWrap((j + 1)) }; return j }(),
	n,
)
	return nm
}

// Parse an `impl` header at i into `(values trait types end)` (trait nil when malformed): the concrete
// `(Trait T1 ... Tn)` or, for a parameterized `(impl (vars ...) (Trait P1 ... Pn) ...)`, the trait application after
// the variable list (the shared Wave-T15 rule: the second element is a list headed by a symbol that is no
// definition keyword and no keyword). Each target keeps its raw source text, the tuple space-joined, so distinct
// instantiations never share a scope and a single-target key reads exactly as before.
// local
func xatSlImplHdr(s any, i any, n any) (any, any, any) {
	j := xatSlWs(s, i, n)
	if ((j >= n) || (!(alAt(s, j) == 40))) {
		return nil, nil, j
	} else {
		xe := xatSlSkipDatum(s, j, n)
		k := func() any { if (xe < 0) { return n }; return xatSlWs(s, xe, n) }()
		if alTruthy(xatSlPimplYP(s, k, n)) {
			return xatSlHdrList(s, k, n)
		} else {
			return xatSlHdrList(s, j, n)
		}
	}
}

// Report whether the datum at k is a list headed by a symbol that is no definition keyword (by base name) and no
// keyword: the trait application of a parameterized impl.
// local
func xatSlPimplYP(s any, k any, n any) any {
	return alAnd(
		(k < n),
		func() any {
			return alAnd(
				(alAt(s, k) == 40),
				func() any {
					return func() any {
						h, _ := xatSlToken(s, alWrap((k + 1)), n)
						return ((!(h == nil)) &&
							(alLen(h) > 0) &&
							(!(alAt(h, 0) == 58)) &&
							(!alTruthy(xatSlDefHeadP(stringDowncase(xatSlBaseName(h))))))
					}()
				},
			)
		},
	)
}

// Base name of a possibly module-qualified symbol text: everything after its last `/`.
// local
func xatSlBaseName(h any) any {
	sl := xatSlLastSlash(h, 0, -1)
	if (sl < 0) {
		return h
	} else {
		return alSub(h, alWrap((sl + 1)), alLen(h))
	}
}

// Index of the last `/` of a string, or -1.
// local
func xatSlLastSlash(h any, i any, best any) any {
	if (i >= alLen(h)) {
		return best
	} else if (alAt(h, i) == 47) {
		return xatSlLastSlash(h, alWrap((i + 1)), i)
	} else {
		return xatSlLastSlash(h, alWrap((i + 1)), best)
	}
}

// Read the trait application list at j as `(values trait "T1 ... Tn" end)`, trait nil when malformed or empty.
// local
func xatSlHdrList(s any, j any, n any) (any, any, any) {
	tr, te := xatSlToken(s, alWrap((j + 1)), n)
	if (tr == nil) {
		return nil, nil, j
	} else {
		return xatSlHdrTys(s, te, n, tr, nil, j)
	}
}

// Collect the raw target texts of a trait application up to its `)`.
// local
func xatSlHdrTys(s any, i any, n any, tr any, acc any, j0 any) any {
	k := xatSlWs(s, i, n)
	if (k >= n) {
		return alValues(nil, nil, j0)
	} else if (alAt(s, k) == 41) {
		if (acc == nil) {
			return alValues(nil, nil, j0)
		} else {
			return alValues(tr, stringJoin(reverse(acc), " "), alWrap((k + 1)))
		}
	} else {
		ke := xatSlSkipDatum(s, k, n)
		if (ke < 0) {
			return alValues(nil, nil, j0)
		} else {
			return xatSlHdrTys(s, ke, n, tr, alCons(alSub(s, k, ke), acc), j0)
		}
	}
}

// Classify the list at j by its head: a definition is recorded as `(vec scope name start end)` and skipped whole (so
// quoted templates inside it never count), `module`/`impl` bodies are walked at their allowed depth, and any other list
// is skipped; returns `(values end acc err)`.
// local
func xatSlForm(s any, j any, n any, mode any, scope any, mname any, acc any) any {
	head, he := xatSlToken(s, alWrap((j + 1)), n)
	h := func() any { if (head == nil) { return "" }; return stringDowncase(head) }()
	if alTruthy(xatSlDefHeadP(h)) {
		e := xatSlSkipFrom(s, he, n, he)
		if (e < 0) {
			return alValues(n, acc, "unterminated definition")
		} else {
			nm := xatSlDefName(s, he, n)
			return alValues(e, func() any { if (nm == nil) { return acc }; return alCons([]any{scope, stringDowncase(nm), j, e}, acc) }(), nil)
		}
	} else if ((mode == 0) && alEqual(h, "module")) {
		mn, me := xatSlToken(s, he, n)
		if (mn == nil) {
			return xatSlSkipList(s, j, n, acc)
		} else {
			return xatSlBody(s, me, n, 1, formatSexp([]any{alSym("mod"), mn}), mn, acc)
		}
	} else if ((mode < 2) && alEqual(h, "impl")) {
		tr, ty, ie := xatSlImplHdr(s, he, n)
		if (tr == nil) {
			return xatSlSkipList(s, j, n, acc)
		} else if (mode == 0) {
			return xatSlBody(s, ie, n, 2, formatSexp([]any{alSym("impl"), tr, ty}), mname, acc)
		} else {
			return xatSlBody(s, ie, n, 3, formatSexp([]any{alSym("mod-impl"), mname, tr, ty}), mname, acc)
		}
	} else {
		return xatSlSkipList(s, j, n, acc)
	}
}

// Skip the uninteresting list opening at j, returning `(values end acc err)`.
// local
func xatSlSkipList(s any, j any, n any, acc any) (any, any, any) {
	e := xatSlSkipFrom(s, alWrap((j + 1)), n, -1)
	if (e < 0) {
		return n, acc, "unterminated list"
	} else {
		return e, acc, nil
	}
}

// Walk a form sequence from i (mode 0 top level to EOF; 1 module, 2 impl, 3 module impl bodies ending at their `)`),
// collecting definitions onto acc; returns `(values end acc err)`.
// local
func xatSlBody(s any, i any, n any, mode any, scope any, mname any, acc any) (any, any, any) {
	j := xatSlWs(s, i, n)
	if (j >= n) {
		return n, acc, func() any { if (mode == 0) { return nil }; return alCat("unterminated ", scope, " body") }()
	} else {
		c := alAt(s, j)
		if (c == 41) {
			if (mode == 0) {
				return j, acc, "unbalanced ')'"
			} else {
				return alWrap((j + 1)), acc, nil
			}
		} else if (c == 40) {
			e, acc2, err := xatSlForm(s, j, n, mode, scope, mname, acc)
			if (err == nil) {
				return xatSlBody(s, e, n, mode, scope, mname, acc2)
			} else {
				return j, acc2, err
			}
		} else {
			e := xatSlSkipDatum(s, j, n)
			if (e < 0) {
				return j, acc, "unterminated datum"
			} else {
				return xatSlBody(s, e, n, mode, scope, mname, acc)
			}
		}
	}
}

// Count LF bytes in s[i, lim) by hopping between hits, accumulating onto acc.
// local
func xatSlCountNl(s any, i any, lim any, acc any) any {
	q := bytesFindByte(s, i, 10)
	if ((q < 0) || (q >= lim)) {
		return acc
	} else {
		return xatSlCountNl(s, alWrap((q + 1)), lim, alWrap((acc + 1)))
	}
}

// Physical line count with `wc -l` semantics plus one for a non-empty final line lacking its LF.
func xatSlLoc(s any) any {
	n := alLen(s)
	k := xatSlCountNl(s, 0, n, 0)
	if ((n > 0) && (!(alAt(s, alWrap((n - 1))) == 10))) {
		return alWrap((k + 1))
	} else {
		return k
	}
}

// Scan one source text into `(values defs err)` with defs in source order, skipping a line-0 `#!` like the reader.
func xatSlScanDefs(s any) (any, any) {
	n := alLen(s)
	e0 := func() any { if ((n >= 2) && alTruthy(stringEqAt(s, 0, "#!"))) { return bytesFindByte(s, 0, 10) }; return 0 }()
	i0 := func() any { if (e0 < 0) { return n }; return e0 }()
	e, acc, err := xatSlBody(s, i0, n, 0, "top", "", nil)
	return reverse(acc), func() any { if (err == nil) { return nil }; return alCat(err, " near line ", alStr(alWrap((xatSlCountNl(s, 0, xatSlMin(e, n), 0) + 1)))) }()
}

// Attach line facts to ordered definitions with one forward LF cursor: each becomes `(vec scope name line span w)`,
// where w is the docblock waiver state (0, 1, or an error string) when wok says the text has a waiver marker.
// local
func xatSlSpans(s any, defs any, pos any, line any, wok any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		st := alVecRef(d, 2)
		cl := alWrap((alVecRef(d, 3) - 1))
		l1 := xatSlCountNl(s, pos, st, line)
		l2 := xatSlCountNl(s, st, cl, l1)
		return xatSlSpans(
			s,
			alTail(defs),
			cl,
			l2,
			wok,
			alCons([]any{
				alVecRef(d, 0),
				alVecRef(d, 1),
				alWrap((l1 + 1)),
				alWrap((alWrap((l2 - l1)) + 1)),
				func() any { if alTruthy(wok) { return xatSlWaiver(s, st) }; return 0 }(),
			}, acc),
		)
	}
}

// Pure per-file facts for the lint fold (run in parallel): `(vec path loc scan-err defs)` with spanned definitions.
// local
func xatSlFileFacts(src any) any {
	path := alHead(src)
	s := alTail(src)
	loc := xatSlLoc(s)
	defs, err := xatSlScanDefs(s)
	if (err == nil) {
		return []any{path, loc, nil, xatSlSpans(s, defs, 0, 0, xatContains(s, "lint:allow-long-fn"), nil)}
	} else {
		return []any{path, loc, err, nil}
	}
}

// Return the index of the first byte of the line containing p.
// local
func xatSlLineStart(s any, p any) any {
	if (p <= 0) {
		return 0
	} else if (alAt(s, alWrap((p - 1))) == 10) {
		return p
	} else {
		return xatSlLineStart(s, alWrap((p - 1)))
	}
}

// Report whether s[i, j) holds only spaces and tabs.
// local
func xatSlBlankP(s any, i any, j any) any {
	if (i >= j) {
		return true
	} else if ((alAt(s, i) == 32) || (alAt(s, i) == 9)) {
		return xatSlBlankP(s, alWrap((i + 1)), j)
	} else {
		return nil
	}
}

// Walk the contiguous `;;` docblock ending just above line start ls (a blank or code line ends it); returns found
// (0 none, 1 waived) or an error string for a waiver marker without a reason.
// local
func xatSlDocWaiver(s any, ls any, found any) any {
	if (ls <= 0) {
		return found
	} else {
		ps := xatSlLineStart(s, alWrap((ls - 1)))
		ln := xatTrim(alSub(s, ps, alWrap((ls - 1))))
		if (!(alTruthy(xatStartswith(ln, ";;")))) {
			return found
		} else if alTruthy(xatStartswith(ln, ";; lint:allow-long-fn")) {
			rest := alSub(ln, 21, alLen(ln))
			if (alEqual(xatTrim(rest), "") || (!(alTruthy(xatIsWsCc(alAt(rest, 0)))))) {
				return "`;; lint:allow-long-fn` waiver needs a non-empty reason"
			} else {
				return xatSlDocWaiver(s, ps, 1)
			}
		} else {
			return xatSlDocWaiver(s, ps, found)
		}
	}
}

// Waiver state of the definition starting at p: its `(` must lead its line so the adjacent docblock attaches.
// local
func xatSlWaiver(s any, p any) any {
	ls := xatSlLineStart(s, p)
	if alTruthy(xatSlBlankP(s, ls, p)) {
		return xatSlDocWaiver(s, ls, 0)
	} else {
		return 0
	}
}

// File LOC cap for a repo-relative path: 2,000 under lib/, 3,000 under src/ and tools/.
// local
func xatSlFileCap(p any) any {
	if alTruthy(xatStartswith(p, "lib/")) {
		return 2000
	} else {
		return 3000
	}
}

// Report whether a ratchet path is canonical: relative, `.aln`, under src/, tools/ or lib/, with no `./`, `..` or `//`.
// local
func xatSlCanonPathP(p any) any {
	return alAnd(
		stringp(p),
		func() any {
			return alAnd(
				(alLen(p) > 4),
				func() any {
					return alAnd(
						xatEndswith(p, ".aln"),
						func() any {
							return alAnd(
								alOr(
									xatStartswith(p, "src/"),
									func() any {
										return alOr(xatStartswith(p, "tools/"), func() any { return xatStartswith(p, "lib/") })
									},
								),
								func() any {
									return ((!(alTruthy(xatContains(p, "//")))) &&
										(!(alTruthy(xatContains(p, "/./")))) &&
										(!(alTruthy(xatContains(p, "..")))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Report whether every element of a proper list is a string.
// local
func xatSlAllStrP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && stringp(alHead(xs))) {
		return xatSlAllStrP(alTail(xs))
	} else {
		return nil
	}
}

// Validate a ratchet scope datum (`top`, `(mod M)`, `(impl T Ty)`, `(mod-impl M T Ty)`, string fields) and return its
// canonical printed text (the same text the scanner builds), or nil.
// local
func xatSlScopeText(sc any) any {
	if symbolp(sc) {
		if alEqual(alStr(sc), "top") {
			return "top"
		} else {
			return nil
		}
	} else if (pairp(sc) && symbolp(alHead(sc)) && alTruthy(xatSlAllStrP(alTail(sc)))) {
		h := alStr(alHead(sc))
		k := xatListLen(alTail(sc))
		if ((alEqual(h, "mod") && (k == 1)) ||
			(alEqual(h, "impl") && (k == 2)) ||
			(alEqual(h, "mod-impl") && (k == 3))) {
			return formatSexp(sc)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Report whether x is an integer limit in (lo, 10^9].
// local
func xatSlLimitP(x any, lo any) any {
	return (numberp(x) && (!f64p(x)) && (x > lo) && (x <= 1000000000))
}

// Join the path, scope text and lowercase name of a definition into its ratchet map key.
// local
func xatSlKey(path any, scope any, name any) any {
	return alCat(path, "\t", scope, "\t", name)
}

// Validate `(files ...)` entries `("path" ceiling)` into `(values err fmap order)`, rejecting non-canonical paths,
// duplicates and ceilings that do not exceed the path's file cap.
// local
func xatSlParseFiles(es any, fmap any, order any) (any, any, any) {
	if (es == nil) {
		return nil, fmap, reverse(order)
	} else {
		e := alHead(es)
		txt := formatSexp(e)
		ok := alAnd(
			pairp(e),
			func() any {
				return alAnd(
					(xatListLen(e) == 2),
					func() any {
						return alAnd(xatSlCanonPathP(alHead(e)), func() any { return xatSlLimitP(nth(1, e), 0) })
					},
				)
			},
		)
		if (!alTruthy(ok)) {
			return alCat("bad (files ...) entry ", txt, " (want (\"<canonical path>\" <positive ceiling>))"), fmap, order
		} else if alHas(fmap, alHead(e)) {
			return alCat("duplicate (files ...) entry ", txt), fmap, order
		} else if (nth(1, e) <= xatSlFileCap(alHead(e))) {
			return alCat("(files ...) entry ", txt, " is within the ", alStr(xatSlFileCap(alHead(e))), "-LOC cap; remove it"), fmap, order
		} else {
			return xatSlParseFiles(alTail(es), alPut(fmap, alHead(e), nth(1, e)), alCons(alHead(e), order))
		}
	}
}

// Validate `(funcs ...)` entries `("path" scope "name" ceiling)` into `(values err fnmap order)`, rejecting bad scopes,
// non-lowercase names, duplicate keys and ceilings that do not exceed the 150-LOC fn cap.
// local
func xatSlParseFuncs(es any, fnmap any, order any) (any, any, any) {
	if (es == nil) {
		return nil, fnmap, reverse(order)
	} else {
		e := alHead(es)
		txt := formatSexp(e)
		ok := alAnd(
			pairp(e),
			func() any {
				return alAnd(
					(xatListLen(e) == 4),
					func() any {
						return alAnd(
							xatSlCanonPathP(alHead(e)),
							func() any {
								return alAnd(
									(!(xatSlScopeText(nth(1, e)) == nil)),
									func() any {
										return alAnd(
											stringp(nth(2, e)),
											func() any {
												return alAnd(
													(alLen(nth(2, e)) > 0),
													func() any {
														return alAnd(
															alEqual(nth(2, e), stringDowncase(nth(2, e))),
															func() any {
																return xatSlLimitP(nth(3, e), 0)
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
			},
		)
		key := func() any { if alTruthy(ok) { return xatSlKey(alHead(e), xatSlScopeText(nth(1, e)), nth(2, e)) }; return "" }()
		if (!alTruthy(ok)) {
			return alCat("bad (funcs ...) entry ", txt, " (want (\"<canonical path>\" <scope> \"<lowercase name>\" <ceiling>))"), fnmap, order
		} else if alHas(fnmap, key) {
			return alCat("duplicate (funcs ...) entry ", txt), fnmap, order
		} else if (nth(3, e) <= 150) {
			return alCat("(funcs ...) entry ", txt, " is within the 150-LOC fn cap; remove it"), fnmap, order
		} else {
			return xatSlParseFuncs(
				alTail(es),
				alPut(fnmap, key, nth(3, e)),
				alCons([]any{key, txt, nth(3, e), alHead(e)}, order),
			)
		}
	}
}

// Report whether form f is a list headed by the symbol named h.
// local
func xatSlHeadP(f any, h any) any {
	return (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), h))
}

// Parse and validate tools/size_ratchet.sexp text into a state map (`max-waivers`, `fmap`, `forder`, `fnmap`,
// `fnorder`) or an error string, enforcing the exact `(size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...))`
// shape with the fixed caps.
func xatSlParseRatchet(txt any) any {
	r := xaStdParseLispTry(txt)
	if (!(alEq(alVecRef(r, 0), alSym("ok")))) {
		return alCat("tools/size_ratchet.sexp: unreadable: ", alVecRef(r, 1))
	} else {
		forms := alVecRef(r, 1)
		f := func() any { if (pairp(forms) && (alTail(forms) == nil)) { return alHead(forms) }; return nil }()
		ok := alAnd(
			xatSlHeadP(f, "size-ratchet"),
			func() any {
				return alAnd(
					(xatListLen(f) == 5),
					func() any {
						return alAnd(
							xatSlHeadP(nth(1, f), "caps"),
							func() any {
								return alAnd(
									xatSlHeadP(nth(2, f), "max-waivers"),
									func() any {
										return alAnd(xatSlHeadP(nth(3, f), "files"), func() any { return xatSlHeadP(nth(4, f), "funcs") })
									},
								)
							},
						)
					},
				)
			},
		)
		mw := func() any { if alTruthy(ok) { return nth(2, f) }; return nil }()
		if (!alTruthy(ok)) {
			return "tools/size_ratchet.sexp: want exactly one (size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...)) form"
		} else if (!(alEqual(formatSexp(nth(1, f)), "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))"))) {
			return "tools/size_ratchet.sexp: (caps ...) must stay exactly (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))"
		} else if (!((xatListLen(mw) == 2) && alTruthy(xatSlLimitP(nth(1, mw), -1)))) {
			return "tools/size_ratchet.sexp: want (max-waivers <non-negative integer>)"
		} else {
			e1, fmap, forder := xatSlParseFiles(alTail(nth(3, f)), map[any]any{}, nil)
			e2, fnmap, fnorder := func() any { if (e1 == nil) { return xatSlParseFuncs(alTail(nth(4, f)), map[any]any{}, nil) }; return alValues(nil, nil, nil) }()
			if (!(e1 == nil)) {
				return alCat("tools/size_ratchet.sexp: ", e1)
			} else if (!(e2 == nil)) {
				return alCat("tools/size_ratchet.sexp: ", e2)
			} else {
				m := alPut(map[any]any{}, "max-waivers", nth(1, mw))
				m_2 := alPut(m, "fmap", fmap)
				m_3 := alPut(m_2, "forder", forder)
				m_4 := alPut(m_3, "fnmap", fnmap)
				return alPut(m_4, "fnorder", fnorder)
			}
		}
	}
}

// Push one violation onto the lint state's error list.
// local
func xatSlErr(st any, msg any) any {
	return alPut(st, "errs", alCons(msg, alGet(st, "errs")))
}

// Check one definition: waiver accounting, ratcheted keys (max span recorded for the final pass, looked up only in
// files with funcs entries) and the fn cap.
// local
func xatSlCheckDef(st any, path any, d any, rat any) any {
	scope := alVecRef(d, 0)
	nm := alVecRef(d, 1)
	span := alVecRef(d, 3)
	wr := alVecRef(d, 4)
	w := func() any { if stringp(wr) { return 0 }; return wr }()
	key := func() any { if alTruthy(rat) { return xatSlKey(path, scope, nm) }; return "" }()
	st_2 := func() any { if (w == 1) { return alPut(st, "waivers", alWrap((alGet(st, "waivers") + 1))) }; return st }()
	if stringp(wr) {
		return xatSlErr(st_2, alCat(path, ":", alStr(alVecRef(d, 2)), " ", scope, " \"", nm, "\": ", wr))
	} else if (alTruthy(rat) && alHas(alGet(st_2, "fnmap"), key)) {
		fs := alGet(st_2, "fspan")
		return alPut(st_2, "fspan", alPut(fs, key, func() any {
			if (w == 1) {
				return -1
			} else if alHas(fs, key) {
				return xatSlMaxSpan(alGet(fs, key), span)
			} else {
				return span
			}
		}()))
	} else if ((span > 150) && (w == 0)) {
		return xatSlErr(
			st_2,
			alCat(path, ":", alStr(alVecRef(d, 2)), " ", scope, " \"", nm, "\": ", alStr(span), " LOC exceeds the 150-LOC fn cap (decompose it into named helpers;", " tools/size_ratchet.sexp admits no new exemptions)"),
		)
	} else {
		return st_2
	}
}

// Combine two recorded spans for a duplicated key, keeping the waiver sentinel -1 sticky.
// local
func xatSlMaxSpan(a any, b any) any {
	if (a < 0) {
		return a
	} else if (a > b) {
		return a
	} else {
		return b
	}
}

// Fold xat-sl-check-def over a file's definitions.
// local
func xatSlCheckDefs(st any, path any, ds any, rat any) any {
	if (ds == nil) {
		return st
	} else {
		return xatSlCheckDefs(xatSlCheckDef(st, path, alHead(ds), rat), path, alTail(ds), rat)
	}
}

// Fold one file's facts: record ratcheted file LOC, flag new over-cap files and scan errors, then check definitions.
// local
func xatSlCheckFile(st any, f any) any {
	path := alVecRef(f, 0)
	loc := alVecRef(f, 1)
	cap_2 := xatSlFileCap(path)
	st_2 := alPut(st, "nfiles", alWrap((alGet(st, "nfiles") + 1)))
	st_3 := func() any {
		if alHas(alGet(st_2, "fmap"), path) {
			return alPut(st_2, "floc", alPut(alGet(st_2, "floc"), path, loc))
		} else if (loc > cap_2) {
			return xatSlErr(
				st_2,
				alCat(path, ": ", alStr(loc), " LOC exceeds the ", alStr(cap_2), "-LOC file cap (split it; tools/size_ratchet.sexp admits no new exemptions)"),
			)
		} else {
			return st_2
		}
	}()
	if (!(alVecRef(f, 2) == nil)) {
		return xatSlErr(st_3, alCat(path, ": size-lint scanner: ", alVecRef(f, 2)))
	} else {
		return xatSlCheckDefs(
			alPut(st_3, "ndefs", alWrap((alGet(st_3, "ndefs") + xatListLen(alVecRef(f, 3))))),
			path,
			alVecRef(f, 3),
			alHas(alGet(st_3, "fnpaths"), path),
		)
	}
}

// Final pass over `(files ...)` entries in ratchet order: stale, now-under-cap, and over-ceiling checks.
// local
func xatSlFinalFiles(st any, ps any) any {
	if (ps == nil) {
		return st
	} else {
		p := alHead(ps)
		c := alGet(alGet(st, "fmap"), p)
		cap_2 := xatSlFileCap(p)
		fl := alGet(st, "floc")
		st_2 := func() any {
			if (!(alHas(fl, p))) {
				return xatSlErr(
					st,
					alCat("stale tools/size_ratchet.sexp (files ...) entry ", p, ": file not found; remove it"),
				)
			} else if (alGet(fl, p) <= cap_2) {
				return xatSlErr(
					st,
					alCat(p, ": ", alStr(alGet(fl, p)), " LOC is now within the ", alStr(cap_2), "-LOC cap; remove its (files ...) entry from tools/size_ratchet.sexp"),
				)
			} else if (alGet(fl, p) > c) {
				return xatSlErr(
					st,
					alCat(p, ": ", alStr(alGet(fl, p)), " LOC exceeds its tools/size_ratchet.sexp ceiling ", alStr(c), " (ceilings only ratchet down)"),
				)
			} else {
				return st
			}
		}()
		return xatSlFinalFiles(st_2, alTail(ps))
	}
}

// Final pass over `(funcs ...)` entries in ratchet order: stale, waived, now-under-cap, and over-ceiling checks.
// local
func xatSlFinalFuncs(st any, es any) any {
	if (es == nil) {
		return st
	} else {
		e := alHead(es)
		key := alVecRef(e, 0)
		txt := alVecRef(e, 1)
		c := alVecRef(e, 2)
		fs := alGet(st, "fspan")
		sp := func() any { if alHas(fs, key) { return alGet(fs, key) }; return 0 }()
		st_2 := func() any {
			if (!(alHas(fs, key))) {
				return xatSlErr(
					st,
					alCat("stale tools/size_ratchet.sexp (funcs ...) entry ", txt, ": definition not found; remove it"),
				)
			} else if (sp < 0) {
				return xatSlErr(st, alCat(txt, ": waived definition must not also have a (funcs ...) entry"))
			} else if (sp <= 150) {
				return xatSlErr(
					st,
					alCat(txt, ": ", alStr(sp), " LOC is now within the 150-LOC fn cap;", " remove its (funcs ...) entry from tools/size_ratchet.sexp"),
				)
			} else if (sp > c) {
				return xatSlErr(
					st,
					alCat(txt, ": ", alStr(sp), " LOC exceeds its tools/size_ratchet.sexp ceiling ", alStr(c), " (ceilings only ratchet down)"),
				)
			} else {
				return st
			}
		}()
		return xatSlFinalFuncs(st_2, alTail(es))
	}
}

// Fold xat-sl-check-file over the facts list in source order.
// local
func xatSlCheckFiles(st any, fs any) any {
	if (fs == nil) {
		return st
	} else {
		return xatSlCheckFiles(xatSlCheckFile(st, alHead(fs)), alTail(fs))
	}
}

// Insert an `(idx size . src)` item into a list kept in descending size order.
// local
func xatSlInsDesc(x any, xs any, acc any) any {
	if ((xs == nil) || (alHead(alTail(x)) >= alHead(alTail(alHead(xs))))) {
		return xatRevPrepend(acc, alCons(x, xs))
	} else {
		return xatSlInsDesc(x, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Tag each source with its index and byte size, sorted largest first for longest-processing-time packing.
// local
func xatSlBySize(srcs any, i any, acc any) any {
	if (srcs == nil) {
		return acc
	} else {
		return xatSlBySize(
			alTail(srcs),
			alWrap((i + 1)),
			xatSlInsDesc(alCons(i, alCons(alLen(alTail(alHead(srcs))), alHead(srcs))), acc, nil),
		)
	}
}

// Add item x to the least-loaded `(load . items)` group (first on ties), rebuilding the group list.
// local
func xatSlAddMin(gs any, x any) any {
	lo := xatSlMinLoad(gs, alHead(alHead(gs)))
	return xatSlAddAt(gs, x, lo, nil)
}

// Return the smallest group load.
// local
func xatSlMinLoad(gs any, m any) any {
	if (gs == nil) {
		return m
	} else {
		return xatSlMinLoad(alTail(gs), xatSlMin(m, alHead(alHead(gs))))
	}
}

// Put x into the first group whose load equals lo.
// local
func xatSlAddAt(gs any, x any, lo any, acc any) any {
	g := alHead(gs)
	if (alHead(g) == lo) {
		return xatRevPrepend(
			acc,
			alCons(alCons(alWrap((lo + alHead(alTail(x)))), alCons(x, alTail(g))), alTail(gs)),
		)
	} else {
		return xatSlAddAt(alTail(gs), x, lo, alCons(g, acc))
	}
}

// Pack size-sorted items greedily into the least-loaded group.
// local
func xatSlPack(items any, gs any) any {
	if (items == nil) {
		return gs
	} else {
		return xatSlPack(alTail(items), xatSlAddMin(gs, alHead(items)))
	}
}

// Pure worker: facts for one packed group as `(idx . facts)` pairs.
// local
func xatSlGroupFacts(g any) any {
	return xatSlGroupFactsLoop(alTail(g), nil)
}

// Accumulate `(idx . facts)` for each `(idx size . src)` item of a group.
// local
func xatSlGroupFactsLoop(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		x := alHead(items)
		return xatSlGroupFactsLoop(
			alTail(items),
			alCons(alCons(alHead(x), xatSlFileFacts(alTail(alTail(x)))), acc),
		)
	}
}

// Index every `(idx . facts)` pair of every group result into one map.
// local
func xatSlIndexFacts(rs any, i any, m any) any {
	if (i >= alLen(rs)) {
		return m
	} else {
		return xatSlIndexFacts(rs, alWrap((i + 1)), xatSlIndexPairs(alVecRef(rs, i), m))
	}
}

// Insert a group's `(idx . facts)` pairs into the index map.
// local
func xatSlIndexPairs(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xatSlIndexPairs(alTail(ps), alPut(m, alHead(alHead(ps)), alTail(alHead(ps))))
	}
}

// Rebuild the facts list in source order from the index map.
// local
func xatSlFactsInOrder(m any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xatSlFactsInOrder(m, alWrap((i - 1)), alCons(alGet(m, i), acc))
	}
}

// Compute per-file facts in parallel: files are packed largest first into 32 byte-balanced groups (pmap-vec splits
// its input into contiguous chunks, so one group per chunk keeps the critical path near the largest file).
// local
func xatSlFactsPar(srcs any) any {
	n := xatListLen(srcs)
	gs := xatSlPack(xatSlBySize(srcs, 0, nil), xatSlRepList(alCons(0, nil), 32, nil))
	rs := pmapVec(xatSlGroupFacts, alApply(vec, gs))
	return xatSlFactsInOrder(xatSlIndexFacts(rs, 0, map[any]any{}), alWrap((n - 1)), nil)
}

// Build a list of k copies of x.
// local
func xatSlRepList(x any, k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xatSlRepList(x, alWrap((k - 1)), alCons(x, acc))
	}
}

// Collect the set of paths that own at least one `(funcs ...)` entry.
// local
func xatSlFnPaths(es any, m any) any {
	if (es == nil) {
		return m
	} else {
		return xatSlFnPaths(alTail(es), alPut(m, alVecRef(alHead(es), 3), true))
	}
}

// Pure size-lint core over ratchet text and `(path . text)` sources: returns the final state map whose "errs" holds
// every violation in order (empty when the tree conforms), or a ratchet schema error string.
func xatSlCheck(rtxt any, srcs any) any {
	st0 := xatSlParseRatchet(rtxt)
	if stringp(st0) {
		return st0
	} else {
		st := alPut(alPut(alPut(st0, "errs", nil), "floc", map[any]any{}), "fspan", map[any]any{})
		st_2 := alPut(alPut(alPut(st, "waivers", 0), "nfiles", 0), "ndefs", 0)
		st_3 := alPut(st_2, "fnpaths", xatSlFnPaths(alGet(st_2, "fnorder"), map[any]any{}))
		st_4 := xatSlCheckFiles(st_3, xatSlFactsPar(srcs))
		st_5 := xatSlFinalFiles(st_4, alGet(st_4, "forder"))
		st_6 := xatSlFinalFuncs(st_5, alGet(st_5, "fnorder"))
		st_7 := func() any {
			if (alGet(st_6, "waivers") > alGet(st_6, "max-waivers")) {
				return xatSlErr(
					st_6,
					alCat(alStr(alGet(st_6, "waivers")), " `;; lint:allow-long-fn` waivers exceed (max-waivers ", alStr(alGet(st_6, "max-waivers")), ") in tools/size_ratchet.sexp"),
				)
			} else {
				return st_6
			}
		}()
		return alPut(st_7, "errs", reverse(alGet(st_7, "errs")))
	}
}

// Return the violation list of a lint result (a schema error string becomes a one-element list).
func xatSlErrs(res any) any {
	if stringp(res) {
		return []any{res}
	} else {
		return alGet(res, "errs")
	}
}

// Take at most k leading elements of a list.
// local
func xatSlTake(xs any, k any, acc any) any {
	if ((xs == nil) || (k <= 0)) {
		return reverse(acc)
	} else {
		return xatSlTake(alTail(xs), alWrap((k - 1)), alCons(alHead(xs), acc))
	}
}

// Report whether a path names a generated compiler source exempt from the size policy.
// local
func xatSlGeneratedP(p any) any {
	return alOr(
		alEqual(p, "src/xa_compiler_all.aln"),
		func() any {
			return xatStartswith(p, "src/xa_air_rt_x64_tmpl_")
		},
	)
}

// Split entries into `prefix/name` `.aln` files (minus generated ones) and visible subdirectories that are not symlinks.
// local
// !caps: !fs-ro
func xatSlLs(dir any, prefix any, ents any, files any, dirs any) (any, any) {
	if (ents == nil) {
		return files, dirs
	} else {
		e := alHead(ents)
		st := func() any { if alTruthy(xatStartswith(e, ".")) { return nil }; return sysStat(xatPathJoin(dir, e)) }()
		if (st == nil) {
			return xatSlLs(dir, prefix, alTail(ents), files, dirs)
		} else if alTruthy(nth(3, st)) {
			return xatSlLs(
				dir,
				prefix,
				alTail(ents),
				files,
				func() any { if alTruthy(nth(3, sysLstat(xatPathJoin(dir, e)))) { return alCons(e, dirs) }; return dirs }(),
			)
		} else if (alTruthy(xatEndswith(e, ".aln")) && (!(alTruthy(xatSlGeneratedP(alCat(prefix, e)))))) {
			return xatSlLs(dir, prefix, alTail(ents), alCons(alCat(prefix, e), files), dirs)
		} else {
			return xatSlLs(dir, prefix, alTail(ents), files, dirs)
		}
	}
}

// Prefix each name with `pfx`.
// local
func xatSlPrefixAll(pfx any, names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xatSlPrefixAll(pfx, alTail(names), alCons(alCat(pfx, alHead(names)), acc))
	}
}

// Collect `.aln` files of each pending repo-relative directory, recursing into every subdirectory when deep.
// local
// !caps: !fs-ro
func xatSlWalk(root any, pend any, deep any, acc any) any {
	abs := func() any { if (pend == nil) { return "" }; return xatPathJoin(root, alHead(pend)) }()
	if (pend == nil) {
		return acc
	} else if (!alTruthy(xatStatExists(abs))) {
		return xatSlWalk(root, alTail(pend), deep, acc)
	} else {
		fs, ds := xatSlLs(abs, alCat(alHead(pend), "/"), sysReaddir(abs), nil, nil)
		return xatSlWalk(
			root,
			xatAppendList(
				func() any { if alTruthy(deep) { return xatSlPrefixAll(alCat(alHead(pend), "/"), ds, nil) }; return nil }(),
				alTail(pend),
			),
			deep,
			xatAppendList(fs, acc),
		)
	}
}

// Discover every policy-scoped hand-written `.aln` file (src/*.aln, tools/** and lib/** at any depth), sorted.
// !caps: !fs-ro
func xatSlDiscover(root any) any {
	return xatSortStrs(
		xatAppendList(
			xatSlWalk(root, []any{"src"}, nil, nil),
			xatSlWalk(root, []any{"tools", "lib"}, true, nil),
		),
	)
}

// Read each repo-relative path into a `(path . text)` pair, preserving order.
// local
// !caps: !fs-ro
func xatSlReadAll(root any, rels any, acc any) any {
	if (rels == nil) {
		return reverse(acc)
	} else {
		return xatSlReadAll(
			root,
			alTail(rels),
			alCons(alCons(alHead(rels), readFile(xatPathJoin(root, alHead(rels)))), acc),
		)
	}
}

// Phase 0 size ratchet lint (docs/REFACTORING-PLAN.md sections 2.1 and 2.2): nil when every policy-scoped file and
// definition conforms to tools/size_ratchet.sexp, else a summary; a missing ratchet fails closed if a Makefile exists.
// !caps: !fs-ro
func xatPhase0SizeLint(root any) any {
	rp := xatPathJoin(root, "tools/size_ratchet.sexp")
	if (!alTruthy(xatStatExists(rp))) {
		if alTruthy(xatStatExists(xatPathJoin(root, "Makefile"))) {
			return alCat(rp, " is missing from a checkout (fail closed)")
		} else {
			return nil
		}
	} else {
		errs := xatSlErrs(xatSlCheck(readFile(rp), xatSlReadAll(root, xatSlDiscover(root), nil)))
		if (errs == nil) {
			return nil
		} else {
			return alCat(alStr(xatListLen(errs)), " violation(s): ", stringJoin(xatSlTake(errs, 8, nil), "; "), func() any { if (xatListLen(errs) > 8) { return "; ..." }; return "" }())
		}
	}
}

// Strip an optional `src/` prefix and `.aln` suffix from a module path, yielding its bare `xa_*` stem.
// local
func xatMsStem(p any) any {
	a := func() any { if alTruthy(xatStartswith(p, "src/")) { return alSub(p, 4, alLen(p)) }; return p }()
	if alTruthy(xatEndswith(a, ".aln")) {
		return alSub(a, 0, alWrap((alLen(a) - 4)))
	} else {
		return a
	}
}

// Map module paths to stems, adding an `xa_` prefix to bare Makefile names.
// local
func xatMsStems(ps any, pfx any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xatMsStems(
			alTail(ps),
			pfx,
			func() any { if alEqual(alHead(ps), "") { return acc }; return alCons(alCat(pfx, xatMsStem(alHead(ps))), acc) }(),
		)
	}
}

// Return the index of the first ASCII whitespace byte (space, tab, LF, VT, FF, CR) in s[i, n), or n.
// local
func xatMsWordEnd(s any, i any, n any) any {
	if ((i >= n) || (alAt(s, i) == 32) || ((alAt(s, i) >= 9) && (alAt(s, i) <= 13))) {
		return i
	} else {
		return xatMsWordEnd(s, alWrap((i + 1)), n)
	}
}

// Split s[i, n) on runs of ASCII whitespace into non-empty words.
// local
func xatMsWords(s any, i any, n any, acc any) any {
	e := xatMsWordEnd(s, i, n)
	if (i >= n) {
		return reverse(acc)
	} else if (e == i) {
		return xatMsWords(s, alWrap((i + 1)), n, acc)
	} else {
		return xatMsWords(s, e, n, alCons(alSub(s, i, e), acc))
	}
}

// Extract the ordered `COMPILER_MODULES` stems from the Makefile's single-line `$(addprefix src/xa_,...)`, or nil.
// local
func xatMsMakefileMods(txt any) any {
	pat := "\nCOMPILER_MODULES := $(addprefix src/xa_,"
	p := stringFind(txt, pat, 0)
	if (p < 0) {
		return nil
	} else {
		st := alWrap((p + alLen(pat)))
		en := bytesFindByte(txt, st, 41)
		nl := bytesFindByte(txt, st, 10)
		if ((en < 0) || ((nl >= 0) && (nl < en))) {
			return nil
		} else {
			return xatMsStems(xatMsWords(txt, st, en, nil), "xa_", nil)
		}
	}
}

// Return the module stems of the first top-level definition named name among a text's scanned defs, or nil.
// local
func xatMsDefModsIn(txt any, defs any, name any) any {
	if (defs == nil) {
		return nil
	} else if (!(alEqual(alVecRef(alHead(defs), 0), "top") && alEqual(alVecRef(alHead(defs), 1), name))) {
		return xatMsDefModsIn(txt, alTail(defs), name)
	} else {
		r := xaStdParseLispTry(alSub(txt, alVecRef(alHead(defs), 2), alVecRef(alHead(defs), 3)))
		if alEq(alVecRef(r, 0), alSym("ok")) {
			return xatMsStems(reverse(xatCollectStrs(alHead(alVecRef(r, 1)), nil)), "", nil)
		} else {
			return nil
		}
	}
}

// Return the ordered module stems listed by the top-level `(def name ...)` in a source text (any line, head case or
// spacing, via the size lint's scanner), or nil when absent.
// local
func xatMsDefMods(txt any, name any) any {
	defs, err := xatSlScanDefs(txt)
	if (err == nil) {
		return xatMsDefModsIn(txt, defs, name)
	} else {
		return nil
	}
}

// Describe the first ordered difference between two module lists, or nil when equal.
// local
func xatMsDiff(a any, b any, k any) any {
	if ((a == nil) && (b == nil)) {
		return nil
	} else if (a == nil) {
		return alCat("extra module ", alHead(b), " at position ", alStr(k))
	} else if (b == nil) {
		return alCat("missing module ", alHead(a), " at position ", alStr(k))
	} else if alEqual(alHead(a), alHead(b)) {
		return xatMsDiff(alTail(a), alTail(b), alWrap((k + 1)))
	} else {
		return alCat("position ", alStr(k), ": Makefile has ", alHead(a), " but found ", alHead(b))
	}
}

// Check each `(rel-path . def-name)` list source against the Makefile order, returning the first mismatch.
// local
// !caps: !fs-ro
func xatMsCheckAll(root any, want any, srcs any) any {
	if (srcs == nil) {
		return nil
	} else {
		rel := alHead(alHead(srcs))
		p := xatPathJoin(root, rel)
		got := func() any { if alTruthy(xatStatExists(p)) { return xatMsDefMods(readFile(p), alTail(alHead(srcs))) }; return nil }()
		d := func() any { if (got == nil) { return "list not found" }; return xatMsDiff(want, got, 0) }()
		if (d == nil) {
			return xatMsCheckAll(root, want, alTail(srcs))
		} else {
			return alCat(rel, " (", alTail(alHead(srcs)), "): ", d)
		}
	}
}

// Extract the substring of `txt` for `(routine "<rname>" ...` up to the next `(routine "` or EOF.
// local
func xatR2RoutineSlice(txt any, rname any) any {
	needle := alCat("(routine \"", alCat(rname, "\""))
	s := stringFind(txt, needle, 0)
	if (s < 0) {
		return ""
	} else {
		e := stringFind(txt, "(routine \"", alWrap((s + alLen(needle))))
		if (e < 0) {
			return alSub(txt, s, alLen(txt))
		} else {
			return alSub(txt, s, e)
		}
	}
}

// Parse a non-negative decimal integer starting at index `i` in `s`, returning `(val . next-i)` or `nil`.
// local
func xatR2ParseNat(s any, i any, acc any, any_2 any) any {
	if (i >= alLen(s)) {
		if alTruthy(any_2) {
			return alCons(acc, i)
		} else {
			return nil
		}
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xatR2ParseNat(s, alWrap((i + 1)), alWrap((alWrap((acc * 10)) + alWrap((c - 48)))), true)
		} else if alTruthy(any_2) {
			return alCons(acc, i)
		} else {
			return nil
		}
	}
}

// Scan all `(+ tc <N>)` raw offsets in `txt` and fail if any 8-byte access overlaps TC+73728..73759.
// local
func xatR2ScanRawTcOffs(rel any, txt any, pos any) any {
	hit := stringFind(txt, "(+ tc ", pos)
	if (hit < 0) {
		return nil
	} else {
		p0 := alWrap((hit + 6))
		pr := xatR2ParseNat(txt, p0, 0, nil)
		if ((!(pr == nil)) && (alHead(pr) >= 73721) && (alHead(pr) <= 73759)) {
			return alCat(rel, ": raw (+ tc ", alCat(alStr(alHead(pr)), ") overlaps TC+73728..73759 (ext-bytes slots)"))
		} else {
			return xatR2ScanRawTcOffs(rel, txt, p0)
		}
	}
}

// Check one file for stale pre-R2 bitmasks and (optionally) forbidden raw `(+ tc N)` overlaps.
// local
// !caps: !fs-ro
func xatR2Kind64CheckFile(root any, rel any, chkTc any) any {
	p := xatPathJoin(root, rel)
	txt := func() any { if alTruthy(xatStatExists(p)) { return readFile(p) }; return "" }()
	if (alLen(txt) == 0) {
		return nil
	} else if alTruthy(xatContains(txt, "38305832")) {
		return alCat(rel, ": stale one-slot bitmask 38305832 (missing kind 64 -> 38306088)")
	} else if alTruthy(xatContains(txt, "577282104")) {
		return alCat(rel, ": stale ptr-bearing bitmask 577282104 (missing kind 64 -> 577282360)")
	} else if alTruthy(xatContains(txt, "577282106")) {
		return alCat(rel, ": stale freeze bitmask 577282106 (missing kind 64 -> 577282362)")
	} else if alTruthy(chkTc) {
		return xatR2ScanRawTcOffs(rel, txt, 0)
	} else {
		return nil
	}
}

// Verify each `(rel rname token)` entry contains `token` inside that specific routine's body.
// local
// !caps: !fs-ro
func xatR2CheckRoutines(root any, specs any) any {
	if (specs == nil) {
		return nil
	} else {
		sp := alHead(specs)
		rel := nth(0, sp)
		rname := nth(1, sp)
		tok := nth(2, sp)
		p := xatPathJoin(root, rel)
		txt := func() any { if alTruthy(xatStatExists(p)) { return readFile(p) }; return "" }()
		if (alLen(txt) == 0) {
			return xatR2CheckRoutines(root, alTail(specs))
		} else {
			body := xatR2RoutineSlice(txt, rname)
			if (alLen(body) == 0) {
				return alCat(rel, ": missing expected R2 scanner routine ", rname)
			} else if (!(alTruthy(xatContains(body, tok)))) {
				return alCat(rel, ": routine ", alCat(rname, alCat(" missing kind-64 marker ", tok)))
			} else {
				return xatR2CheckRoutines(root, alTail(specs))
			}
		}
	}
}

// Scan the R2 kind-64 inventory files and return the first violation, or nil.
// local
// !caps: !fs-ro
func xatR2Kind64Loop(root any, files any, chkTc any) any {
	if (files == nil) {
		return nil
	} else {
		e := xatR2Kind64CheckFile(root, alHead(files), chkTc)
		if (e == nil) {
			return xatR2Kind64Loop(root, alTail(files), chkTc)
		} else {
			return e
		}
	}
}

// Verify TC+73728..73759 named slots exist in src/xa_air.aln and no other TC slot or raw (+ tc N) overlaps them.
// local
// !caps: !fs-ro
func xatR2TcOverlapCheck(root any) any {
	airP := xatPathJoin(root, "src/xa_air.aln")
	airS := func() any { if alTruthy(xatStatExists(airP)) { return readFile(airP) }; return "" }()
	if (alLen(airS) == 0) {
		return nil
	} else if (!(alTruthy(xatContains(airS, "\"ext-bytes-owner-id\"")) &&
		alTruthy(xatContains(airS, "(73728 nil)")) &&
		alTruthy(xatContains(airS, "\"ext-bytes-tab-ptr\"")) &&
		alTruthy(xatContains(airS, "(73736 nil)")) &&
		alTruthy(xatContains(airS, "\"ext-bytes-tab-cap\"")) &&
		alTruthy(xatContains(airS, "(73744 nil)")) &&
		alTruthy(xatContains(airS, "\"ext-bytes-live-cnt\"")) &&
		alTruthy(xatContains(airS, "(73752 nil)")))) {
		return "src/xa_air.aln: missing ext-bytes TC+73728..73759 named slot definitions"
	} else {
		return xatR2Kind64Loop(
			root,
			[]any{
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
				"src/xa_air_rt_w1_data_poly.aln",
			},
			true,
		)
	}
}

// Combined Phase 0 R2 lint returning nil on success or an error message.
// !caps: !fs-ro
func xatPhase0R2Lint(root any) any {
	rerr := xatR2CheckRoutines(
		root,
		[]any{
			[]any{"src/xa_air_rt_core.aln", "rt_gc_scan_obj", "38306088"},
			[]any{"src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_2gen", "(== sub 64)"},
			[]any{"src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_evac_slots", "(== sub 64)"},
			[]any{"src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_remset_ptr_obj_p", "(== sub 64)"},
			[]any{"src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_minor", "(== sub 64)"},
			[]any{"src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_freeze_copy_nolock", "577282362"},
			[]any{"src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_fwd_obj", "38306088"},
			[]any{"src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_fields", "(== sub 64)"},
			[]any{"src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_reloc_range", "(== sub 64)"},
			[]any{"src/xa_air_rt_w2_sb_iso.aln", "rt_w2s_jev_rec", "(== sub 64)"},
			[]any{"src/xa_air_rt_w2_sb.aln", "rt_w2s_iso_enc_val", "(== sub 64)"},
			[]any{"src/xa_air_rt_w1_data_siv.aln", "rt_ext_bytes_prescan_no_host_chk", "(== sub 64)"},
		},
	)
	if (rerr == nil) {
		return xatR2TcOverlapCheck(root)
	} else {
		return rerr
	}
}

// True when non-comment line txt[pos..end) contains a bare (non-`$(...)`/`${...}`) occurrence of `var-name`.
// Only lines whose first non-whitespace byte is `#` are treated as comments, so mid-line `\#$(eval ...)` is scanned.
// local
func xatMsLineAssignsVarP(txt any, varName any, pos any, end any) any {
	i := xatMsSkipHws(txt, pos, end)
	if ((i >= end) || (alAt(txt, i) == 35)) {
		return nil
	} else {
		line := alSub(txt, i, end)
		return xatMsLineBareVarP(line, varName, alLen(varName), 0, alLen(line))
	}
}

// Count consecutive backslashes immediately before index `j` in `txt` (for Make `\` line-continuation detection).
// local
func xatMsTrailingBs(txt any, j any, acc any) any {
	if ((j >= 0) && (alAt(txt, j) == 92)) {
		return xatMsTrailingBs(txt, alWrap((j - 1)), alWrap((acc + 1)))
	} else {
		return acc
	}
}

// True when the line immediately preceding newline index `p` in `padded` ends with an odd count of backslashes.
// local
func xatMsPrevLineContinuedP(padded any, p any) any {
	if (p <= 0) {
		return nil
	} else {
		j0 := alWrap((p - 1))
		j := func() any { if ((j0 >= 0) && (alAt(padded, j0) == 13)) { return alWrap((j0 - 1)) }; return j0 }()
		return ((xatMsTrailingBs(padded, j, 0) & 1) == 1)
	}
}

// Scan `line` from `i` for a whole-word occurrence of `var-name` not immediately preceded by `$(` or `${`.
// local
func xatMsLineBareVarP(line any, varName any, vlen any, i any, n any) any {
	hit := stringFind(line, varName, i)
	if (hit < 0) {
		return nil
	} else {
		after := alWrap((hit + vlen))
		prevOk := ((hit == 0) || (!(alTruthy(xatMsIdentByteP(alAt(line, alWrap((hit - 1))))))))
		nextOk := ((after >= n) || (!(alTruthy(xatMsIdentByteP(alAt(line, after))))))
		isRef := ((hit >= 2) &&
			(alAt(line, alWrap((hit - 2))) == 36) &&
			((alAt(line, alWrap((hit - 1))) == 40) || (alAt(line, alWrap((hit - 1))) == 123)))
		if (alTruthy(prevOk) && alTruthy(nextOk) && (!alTruthy(isRef))) {
			return true
		} else {
			return xatMsLineBareVarP(line, varName, vlen, alWrap((hit + 1)), n)
		}
	}
}

// True when byte `c` is an ASCII identifier character (`A-Z`, `a-z`, `0-9`, `_`).
// local
func xatMsIdentByteP(c any) any {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 95))
}

// Count non-comment Makefile lines containing a bare (non-`$(...)`) occurrence of `var-name` (catches `override`, `!=`, `+=`, `\#$(eval ...)`, etc.).
// local
func xatMsCountVarAssigns(txt any, varName any, pos any, n any, acc any) any {
	if (pos >= n) {
		return acc
	} else {
		nl := bytesFindByte(txt, pos, 10)
		end := func() any { if (nl < 0) { return n }; return nl }()
		hit := xatMsLineAssignsVarP(txt, varName, pos, end)
		return xatMsCountVarAssigns(
			txt,
			varName,
			alWrap((end + 1)),
			n,
			func() any { if alTruthy(hit) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Skip leading spaces and tabs in txt[i..end).
// local
func xatMsSkipHws(txt any, i any, end any) any {
	if ((i < end) && ((alAt(txt, i) == 32) || (alAt(txt, i) == 9))) {
		return xatMsSkipHws(txt, alWrap((i + 1)), end)
	} else {
		return i
	}
}

// Extract the ordered `COMPILER_SELFTEST_MODULES` relative paths from the Makefile's unique single-line
// `$(addprefix tests/compiler/selftest/xa_,...)`, or nil on missing/duplicate/continued/malformed assignments.
// local
func xatMsMakefileSelftestMods(txt any) any {
	if (!(xatMsCountVarAssigns(txt, "COMPILER_SELFTEST_MODULES", 0, alLen(txt), 0) == 1)) {
		return nil
	} else {
		padded := alCat("\n", txt)
		pat := "\nCOMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,"
		p := stringFind(padded, pat, 0)
		if ((p < 0) || alTruthy(xatMsPrevLineContinuedP(padded, p))) {
			return nil
		} else {
			st := alWrap((p + alLen(pat)))
			en := bytesFindByte(padded, st, 41)
			nl := bytesFindByte(padded, st, 10)
			rawEnd := func() any { if (nl < 0) { return alLen(padded) }; return nl }()
			lineEnd := func() any { if ((nl >= 0) && (rawEnd > st) && (alAt(padded, alWrap((rawEnd - 1))) == 13)) { return alWrap((rawEnd - 1)) }; return rawEnd }()
			trail := func() any { if (en < 0) { return lineEnd }; return xatMsSkipHws(padded, alWrap((en + 1)), lineEnd) }()
			if ((en < 0) || (en >= lineEnd) || ((trail < lineEnd) && (!(alAt(padded, trail) == 35)))) {
				return nil
			} else {
				return xatMsPrefixWords(xatMsWords(padded, st, en, nil), "tests/compiler/selftest/xa_", nil)
			}
		}
	}
}

// Prepend prefix to each word in xs, returning the resulting list in order.
// local
func xatMsPrefixWords(xs any, pfx any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xatMsPrefixWords(alTail(xs), pfx, alCons(alCat(pfx, alHead(xs)), acc))
	}
}

// Keep only strings in xs that begin with prefix pfx, preserving order.
// local
func xatMsFilterPrefix(xs any, pfx any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		s := alHead(xs)
		return xatMsFilterPrefix(
			alTail(xs),
			pfx,
			func() any { if alTruthy(xatStartswith(s, pfx)) { return alCons(s, acc) }; return acc }(),
		)
	}
}

// Extract ordered selftest module paths from the first definition matching scope and name in defs, or nil.
// local
func xatMsSelftestModsIn(txt any, defs any, scope any, name any) any {
	if (defs == nil) {
		return nil
	} else if (!(alEqual(alVecRef(alHead(defs), 0), scope) && alEqual(alVecRef(alHead(defs), 1), name))) {
		return xatMsSelftestModsIn(txt, alTail(defs), scope, name)
	} else {
		r := xaStdParseLispTry(alSub(txt, alVecRef(alHead(defs), 2), alVecRef(alHead(defs), 3)))
		if alEq(alVecRef(r, 0), alSym("ok")) {
			return xatMsFilterPrefix(
				reverse(xatCollectStrs(alHead(alVecRef(r, 1)), nil)),
				"tests/compiler/selftest/",
				nil,
			)
		} else {
			return nil
		}
	}
}

// Return ordered selftest module paths from `(def name ...)` at `scope` in source text `txt`, or nil.
// local
func xatMsDefSelftestMods(txt any, scope any, name any) any {
	defs, err := xatSlScanDefs(txt)
	if (err == nil) {
		return xatMsSelftestModsIn(txt, defs, scope, name)
	} else {
		return nil
	}
}

// Verify every selftest module path in `paths` exists on disk under `root`, returning the first missing error or nil.
// local
// !caps: !fs-ro
func xatMsSelftestCheckFiles(root any, paths any) any {
	if (paths == nil) {
		return nil
	} else if (!(alTruthy(xatStatExists(xatPathJoin(root, alHead(paths)))))) {
		return alCat("COMPILER_SELFTEST_MODULES: missing file ", alHead(paths))
	} else {
		return xatMsSelftestCheckFiles(root, alTail(paths))
	}
}

// Check each `(rel-path scope def-name)` selftest list against Makefile order, returning the first mismatch.
// local
// !caps: !fs-ro
func xatMsSelftestCheckAll(root any, want any, srcs any) any {
	if (srcs == nil) {
		return nil
	} else {
		sp := alHead(srcs)
		rel := nth(0, sp)
		scope := nth(1, sp)
		dname := nth(2, sp)
		p := xatPathJoin(root, rel)
		got := func() any { if alTruthy(xatStatExists(p)) { return xatMsDefSelftestMods(readFile(p), scope, dname) }; return nil }()
		d := func() any { if (got == nil) { return "list not found" }; return xatMsDiff(want, got, 0) }()
		if (d == nil) {
			return xatMsSelftestCheckAll(root, want, alTail(srcs))
		} else {
			return alCat(rel, " (", dname, "): ", d)
		}
	}
}

// Verify Makefile COMPILER_SELFTEST_MODULES exists on disk and matches all hardcoded copies in exact order.
// local
// !caps: !fs-ro
func xatPhase0SelftestModlistSync(root any, mkTxt any) any {
	want := xatMsMakefileSelftestMods(mkTxt)
	if (want == nil) {
		return "Makefile: single-line COMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,...) not found"
	} else {
		fErr := xatMsSelftestCheckFiles(root, want)
		if (!(fErr == nil)) {
			return fErr
		} else {
			return xatMsSelftestCheckAll(
				root,
				want,
				[]any{
					[]any{"lib/testkit.aln", "(mod \"testkit\")", "selftest-inputs"},
					[]any{"tools/xa_run_tests.aln", "top", "xrt-compiler-selftest-modules"},
					[]any{"tools/self_test/xa_st_phases18plus.aln", "top", "xat-rg-selftest-modules"},
				},
			)
		}
	}
}

// Phase 0 module-list parity (docs/REFACTORING-PLAN.md section 3.1): Makefile COMPILER_MODULES and
// COMPILER_SELFTEST_MODULES must equal, in order, every hardcoded copy; fails closed if Makefile is absent.
// !caps: !fs-ro
func xatPhase0ModlistSync(root any) any {
	mk := xatPathJoin(root, "Makefile")
	if (!alTruthy(xatStatExists(mk))) {
		return "Makefile: missing (cannot verify COMPILER_MODULES and COMPILER_SELFTEST_MODULES)"
	} else {
		mkTxt := readFile(mk)
		want := xatMsMakefileMods(mkTxt)
		self := func() any { if (want == nil) { return nil }; return xatMsDiff(want, xatCompilerModules(), 0) }()
		if (want == nil) {
			return "Makefile: single-line COMPILER_MODULES := $(addprefix src/xa_,...) not found"
		} else if (!(self == nil)) {
			return alCat("tools/xa_self_test.aln (xat-compiler-modules): ", self)
		} else {
			cErr := xatMsCheckAll(
				root,
				want,
				[]any{
					alCons("tools/xa_cli.aln", "xac-compiler-modules"),
					alCons("tools/xa_run_tests.aln", "xrt-compiler-modules"),
					alCons("tests/run_air_m5b_selftest.aln", "compiler-module-paths"),
					alCons("tests/run_alien_s_num_selftest.aln", "compiler-modules"),
				},
			)
			if (!(cErr == nil)) {
				return cErr
			} else {
				return xatPhase0SelftestModlistSync(root, mkTxt)
			}
		}
	}
}

// Wave-T18 Stage-0 source guard: compiler modules may not use record or type patterns, the four optional binding
// forms, `pack-dyn` or a borrow type (exact symbols, so `&rest` / `&open` never trip it). Returns nil or a message.
// !caps: !fs-ro
func xatPhase0T18Selfcheck(root any) any {
	if (!(alTruthy(xatStatExists(xatPathJoin(root, "Makefile"))))) {
		return nil
	} else {
		return xatT18ModsLoop(root, xatCompilerModules())
	}
}

// Scans each compiler module in turn for a Wave-T18 form.
// local
// !caps: !fs-ro
func xatT18ModsLoop(root any, mods any) any {
	if (mods == nil) {
		return nil
	} else {
		rel := alCat("src/", alHead(mods), ".aln")
		hit := xatT18Scan(xaStdParseLisp(readFile(xatPathJoin(root, rel))), 0)
		if (hit == nil) {
			return xatT18ModsLoop(root, alTail(mods))
		} else {
			return alCat(rel, ": ", hit)
		}
	}
}

// True for a symbol spelling one of the Wave-T18 forms or borrow types a compiler module may not use.
// local
func xatT18BadSymP(s string) bool {
	return xatMemberStrP(
		s,
		[]any{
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
			"&u8-vec",
		},
	)
}

// True when `s` is `equal` to an element of `xs`.
// local
func xatMemberStrP(s string, xs []string) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xatMemberStrP(s, alTail(xs))
	}
}

// Lowercased head name of a list form, or "".
// local
func xatT18Head(x any) any {
	if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) {
		return stringDowncase(alStr(alHead(x)))
	} else {
		return ""
	}
}

// True when a `match` clause list holds a record or type pattern at any depth of a clause pattern.
// local
func xatT18ClsRichP(cls any) any {
	if (pairp(cls) == nil) {
		return nil
	} else if (pairp(alHead(cls)) && alTruthy(xatT18PatRichP([]any{alHead(alHead(cls))}))) {
		return true
	} else {
		return xatT18ClsRichP(alTail(cls))
	}
}

// Explicit-stack scan of patterns for a `record` or `:` head (quoted data skipped).
// local
func xatT18PatRichP(stk any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xatT18PatRichP(alTail(stk))
	} else if alTruthy(xatMemberStrP(xatT18Head(alHead(stk)), []any{"record", ":"})) {
		return true
	} else if alTruthy(xatMemberStrP(xatT18Head(alHead(stk)), []any{"quote", "__xa_vec_lit"})) {
		return xatT18PatRichP(alTail(stk))
	} else {
		return xatT18PatRichP(xatT18Push(alTail(alHead(stk)), alTail(stk)))
	}
}

// Pushes the elements of a (possibly dotted) list.
// local
func xatT18Push(xs any, stk any) any {
	if pairp(xs) {
		return xatT18Push(alTail(xs), alCons(alHead(xs), stk))
	} else if (xs == nil) {
		return stk
	} else {
		return alCons(xs, stk)
	}
}

// Explicit-stack scan of forms: a banned symbol anywhere outside quoted data, or a rich `match` clause pattern.
// local
func xatT18Scan(stk any, n any) any {
	if (stk == nil) {
		return nil
	} else if symbolp(alHead(stk)) {
		if ((!(alHead(stk) == nil)) && alTruthy(xatT18BadSymP(stringDowncase(alStr(alHead(stk)))))) {
			return alCat("Wave-T18 form ", alStr(alHead(stk)), " is not allowed in a Stage-0 compiler module")
		} else {
			return xatT18Scan(alTail(stk), n)
		}
	} else if (pairp(alHead(stk)) == nil) {
		return xatT18Scan(alTail(stk), n)
	} else if alTruthy(xatMemberStrP(xatT18Head(alHead(stk)), []any{"quote", "__xa_vec_lit"})) {
		return xatT18Scan(alTail(stk), n)
	} else if (alEqual(xatT18Head(alHead(stk)), "match") &&
		pairp(alTail(alHead(stk))) &&
		alTruthy(xatT18ClsRichP(alTail(alTail(alHead(stk)))))) {
		return "a record or type pattern is not allowed in a Stage-0 compiler module"
	} else {
		return xatT18Scan(xatT18Push(alHead(stk), alTail(stk)), (n + 1))
	}
}

// Build size-ratchet text with the fixed caps, a waiver budget, and raw `(files ...)` / `(funcs ...)` entry text.
// local
func xatSlRt(maxw any, files any, funcs any) any {
	return alCat("(size-ratchet\n  (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))\n  (max-waivers ", alStr(maxw), ")\n  (files", files, ")\n  (funcs", funcs, "))\n")
}

// Repeat a string k times.
// local
func xatSlRep(s any, k any, acc any) any {
	if (k <= 0) {
		return stringJoin(acc, "")
	} else {
		return xatSlRep(s, alWrap((k - 1)), alCons(s, acc))
	}
}

// Build an n-line (n >= 2) `(head name () ...)` definition ending in a newline, as a lint fixture.
// local
func xatSlFakeFn(head any, name any, n any) any {
	return alCat("(", head, " ", name, " ()\n", xatSlRep("  1\n", alWrap((n - 2)), nil), "  0)\n")
}

// Report whether any string in xs contains needle.
// local
func xatSlAnyHas(xs any, needle any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xatContains(alHead(xs), needle)) {
		return true
	} else {
		return xatSlAnyHas(alTail(xs), needle)
	}
}

// Run one lint fixture: a nil needle demands zero violations, otherwise some violation must contain needle.
// local
func xatSlExpect(label any, rtxt any, srcs any, needle any) any {
	errs := xatSlErrs(xatSlCheck(rtxt, srcs))
	if (needle == nil) {
		if (errs == nil) {
			return nil
		} else {
			return alCat(label, ": unexpected violation: ", alHead(errs))
		}
	} else if alTruthy(xatSlAnyHas(errs, needle)) {
		return nil
	} else {
		return alCat(label, ": expected a violation containing '", needle, "', got ", func() any { if (errs == nil) { return "none" }; return alHead(errs) }())
	}
}

// Ratchet schema fixtures: modified caps, unknown forms, duplicates, non-canonical paths, bad limits and scopes.
// local
func xatSlSelfcheckSchema() any {
	ok := []any{alCons("src/a.aln", "(def a () 1)\n")}
	caps := "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))"
	return xatFirstErr(
		[]any{
			xatSlExpect("schema-clean", xatSlRt(0, "", ""), ok, nil),
			xatSlExpect(
				"caps-modified",
				"(size-ratchet (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 200)) (max-waivers 0) (files) (funcs))",
				ok,
				"(caps ...) must stay",
			),
			xatSlExpect(
				"unknown-form",
				alCat("(size-ratchet ", caps, " (max-waivers 0) (files) (funcs) (extra 1))"),
				ok,
				"want exactly one",
			),
			xatSlExpect("second-top-form", alCat(xatSlRt(0, "", ""), "(files)"), ok, "want exactly one"),
			xatSlExpect(
				"bad-max-waivers",
				alCat("(size-ratchet ", caps, " (max-waivers -1) (files) (funcs))"),
				ok,
				"max-waivers <non-negative",
			),
			xatSlExpect("unreadable", "(size-ratchet", ok, "unreadable"),
			xatSlExpect(
				"dup-file",
				xatSlRt(0, " (\"src/b.aln\" 3100) (\"src/b.aln\" 3200)", ""),
				ok,
				"duplicate (files",
			),
			xatSlExpect(
				"dup-func",
				xatSlRt(0, "", " (\"src/b.aln\" top \"f\" 170) (\"src/b.aln\" top \"f\" 180)"),
				ok,
				"duplicate (funcs",
			),
			xatSlExpect("path-dot", xatSlRt(0, " (\"./src/b.aln\" 3100)", ""), ok, "bad (files"),
			xatSlExpect("path-abs", xatSlRt(0, " (\"/src/b.aln\" 3100)", ""), ok, "bad (files"),
			xatSlExpect("path-dslash", xatSlRt(0, " (\"src//b.aln\" 3100)", ""), ok, "bad (files"),
			xatSlExpect("path-dotdot", xatSlRt(0, " (\"src/../b.aln\" 3100)", ""), ok, "bad (files"),
			xatSlExpect("path-func", xatSlRt(0, "", " (\"tools/./x.aln\" top \"f\" 170)"), ok, "bad (funcs"),
			xatSlExpect("limit-zero", xatSlRt(0, " (\"src/b.aln\" 0)", ""), ok, "bad (files"),
			xatSlExpect("limit-neg", xatSlRt(0, "", " (\"src/b.aln\" top \"f\" -3)"), ok, "bad (funcs"),
			xatSlExpect("limit-float", xatSlRt(0, " (\"src/b.aln\" 3100.5)", ""), ok, "bad (files"),
			xatSlExpect(
				"file-ceiling-at-cap",
				xatSlRt(0, " (\"src/b.aln\" 3000)", ""),
				ok,
				"-LOC cap; remove it",
			),
			xatSlExpect(
				"lib-ceiling-at-cap",
				xatSlRt(0, " (\"lib/b.aln\" 2000)", ""),
				ok,
				"2000-LOC cap; remove it",
			),
			xatSlExpect(
				"fn-ceiling-at-cap",
				xatSlRt(0, "", " (\"src/b.aln\" top \"f\" 150)"),
				ok,
				"fn cap; remove it",
			),
			xatSlExpect("bad-scope", xatSlRt(0, "", " (\"src/b.aln\" (mod) \"f\" 170)"), ok, "bad (funcs"),
			xatSlExpect(
				"bad-scope-sym",
				xatSlRt(0, "", " (\"src/b.aln\" module \"f\" 170)"),
				ok,
				"bad (funcs",
			),
			xatSlExpect("upper-name", xatSlRt(0, "", " (\"src/b.aln\" top \"F\" 170)"), ok, "bad (funcs"),
			xatSlExpect("short-entry", xatSlRt(0, "", " (\"src/b.aln\" top 170)"), ok, "bad (funcs"),
		},
	)
}

// Cap, ceiling, stale, under-cap and waiver fixtures over synthetic sources.
// local
func xatSlSelfcheckCaps() any {
	big := xatSlFakeFn("def", "xa-big", 155)
	one := []any{alCons("src/a.aln", alCat("(def a () 1)\n", big))}
	rt0 := xatSlRt(0, "", "")
	doc := ";; Declarative opcode table.\n"
	wOk := alCat(doc, ";; lint:allow-long-fn declarative opcode table\n", big)
	return xatFirstErr(
		[]any{
			xatSlExpect("new-long-fn", rt0, one, "\"xa-big\": 155 LOC exceeds the 150-LOC fn cap"),
			xatSlExpect(
				"fn-150-ok",
				rt0,
				[]any{alCons("src/a.aln", xatSlFakeFn("def-", "xa-ok", 150))},
				nil,
			),
			xatSlExpect("fn-ratcheted", xatSlRt(0, "", " (\"src/a.aln\" top \"xa-big\" 165)"), one, nil),
			xatSlExpect(
				"fn-over-ceiling",
				xatSlRt(0, "", " (\"src/a.aln\" top \"xa-big\" 154)"),
				one,
				"ceiling 154",
			),
			xatSlExpect(
				"fn-under-cap",
				xatSlRt(0, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"a\" 160)"),
				one,
				"now within the 150-LOC fn cap",
			),
			xatSlExpect(
				"fn-stale",
				xatSlRt(0, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"gone\" 160)"),
				one,
				"definition not found",
			),
			xatSlExpect(
				"fn-wrong-scope",
				xatSlRt(0, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 165)"),
				one,
				"definition not found",
			),
			xatSlExpect(
				"file-stale",
				xatSlRt(0, " (\"src/gone.aln\" 3100)", ""),
				[]any{alCons("src/a.aln", "1\n")},
				"file not found",
			),
			xatSlExpect(
				"file-under-cap",
				xatSlRt(0, " (\"src/a.aln\" 3100)", ""),
				[]any{alCons("src/a.aln", "1\n")},
				"now within the 3000-LOC cap",
			),
			xatSlExpect(
				"lib-over-cap",
				rt0,
				[]any{alCons("lib/x.aln", xatSlRep("1\n", 2001, nil))},
				"2001 LOC exceeds the 2000-LOC",
			),
			xatSlExpect("lib-at-cap", rt0, []any{alCons("lib/x.aln", xatSlRep("1\n", 2000, nil))}, nil),
			xatSlExpect(
				"lib-ratcheted",
				xatSlRt(0, " (\"lib/x.aln\" 2100)", ""),
				[]any{alCons("lib/x.aln", xatSlRep("1\n", 2001, nil))},
				nil,
			),
			xatSlExpect(
				"tools-over-cap",
				rt0,
				[]any{alCons("tools/x/y.aln", alCat(xatSlRep("1\n", 3000, nil), "2"))},
				"3001 LOC exceeds",
			),
			xatSlExpect(
				"file-over-ceiling",
				xatSlRt(0, " (\"src/a.aln\" 3050)", ""),
				[]any{alCons("src/a.aln", xatSlRep("1\n", 3100, nil))},
				"ceiling 3050",
			),
			xatSlExpect("waiver-ok", xatSlRt(1, "", ""), []any{alCons("src/a.aln", wOk)}, nil),
			xatSlExpect("waiver-budget", rt0, []any{alCons("src/a.aln", wOk)}, "exceed (max-waivers 0)"),
			xatSlExpect(
				"waiver-blank-line",
				xatSlRt(1, "", ""),
				[]any{alCons("src/a.aln", alCat(doc, ";; lint:allow-long-fn declarative table\n\n", big))},
				"150-LOC fn cap",
			),
			xatSlExpect(
				"waiver-empty-reason",
				xatSlRt(1, "", ""),
				[]any{alCons("src/a.aln", alCat(doc, ";; lint:allow-long-fn   \n", big))},
				"non-empty reason",
			),
			xatSlExpect(
				"waiver-glued",
				xatSlRt(1, "", ""),
				[]any{alCons("src/a.aln", alCat(";; lint:allow-long-fnx reason\n", big))},
				"non-empty reason",
			),
			xatSlExpect(
				"waiver-and-entry",
				xatSlRt(1, "", " (\"src/a.aln\" top \"xa-big\" 165)"),
				[]any{alCons("src/a.aln", wOk)},
				"must not also have",
			),
		},
	)
}

// Render scanned definitions as `scope name line span` strings for exact scanner assertions.
// local
func xatSlDefStrs(s any) any {
	defs, err := xatSlScanDefs(s)
	if (!(err == nil)) {
		return []any{alCat("ERR ", err)}
	} else {
		return xatSlDefStrsLoop(xatSlSpans(s, defs, 0, 0, nil, nil), nil)
	}
}

// Accumulate the rendering of each spanned definition in order.
// local
func xatSlDefStrsLoop(ds any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		return xatSlDefStrsLoop(
			alTail(ds),
			alCons(alCat(alVecRef(d, 0), " ", alVecRef(d, 1), " ", alStr(alVecRef(d, 2)), " ", alStr(alVecRef(d, 3))), acc),
		)
	}
}

// Compare a fixture's scanned definitions with the expected renderings.
// local
func xatSlExpectDefs(label any, s any, want any) any {
	got := xatSlDefStrs(s)
	if alEqual(got, want) {
		return nil
	} else {
		return alCat(label, ": scanned ", formatSexp(got), " want ", formatSexp(want))
	}
}

// Reader-compatibility and scope fixtures: strings, comments, `|sym|`, mid-atom bars, `#(`, quote prefixes, macro
// templates, generic headers, and module / impl / module-impl nesting.
// local
func xatSlSelfcheckScan() any {
	big := xatSlFakeFn("def", "xa-big", 155)
	tricky := alCat("#!/usr/bin/env alien-run\n(def a () \"(def x) \\\" ) (\")\n; (def y (\n", "(def b () '|odd ) \\| sym| x|y #(1 2 \")\") `(def w ,@(list 1)) ,@|p)|)\n", "'(def q () 1)\n`(def r () 1)\n,(def u () 1)\n#((def v))\n\"(def s)\"\n|(def t|\n", "(defmacro c (x)\n  `(def ,x ()\n     (def inner () 1)))\n(DEF-  Up () 1)\n", "(def (xa-gen a !e) (x) 1)\n(defun-local |Bar Name| () 1)\n(foo (def nested () 1))\n")
	nest := alCat("(module m (export xa-big)\n  (def- f () 1)\n  (impl (Ord str)\n    (def cmp (x y) 0))\n", "  (foo (def no () 1)))\n(impl (Show (list i64))\n  (def show (x) \"s\"))\n(defun g () 2)\n")
	rt0 := xatSlRt(0, "", "")
	return xatFirstErr(
		[]any{
			xatSlExpectDefs(
				"scan-tricky",
				tricky,
				[]any{
					"top a 2 1",
					"top b 4 1",
					"top c 11 3",
					"top up 14 1",
					"top xa-gen 15 1",
					"top bar name 16 1",
				},
			),
			xatSlExpectDefs(
				"scan-nest",
				nest,
				[]any{
					"(mod \"m\") f 2 1",
					"(mod-impl \"m\" \"Ord\" \"str\") cmp 4 1",
					"(impl \"Show\" \"(list i64)\") show 7 1",
					"top g 8 1",
				},
			),
			xatSlExpectDefs(
				"scan-unterminated",
				"(def a ()\n  \"oops)\n",
				[]any{"ERR unterminated definition near line 1"},
			),
			xatSlExpectDefs("scan-stray-close", "(def a () 1))\n", []any{"ERR unbalanced ')' near line 1"}),
			xatSlExpect(
				"macro-template",
				rt0,
				[]any{alCons("src/a.aln", alCat("(defmacro xa-m (x)\n  `(def ,x ()\n", xatSlRep("  1\n", 100, nil), "  0))\n'", big, "`", big, "\"", big, "\"\n"))},
				nil,
			),
			xatSlExpect(
				"module-long",
				rt0,
				[]any{alCons("src/a.aln", alCat("(module m\n", big, ")\n"))},
				"(mod \"m\") \"xa-big\": 155 LOC",
			),
			xatSlExpect(
				"module-ratcheted",
				xatSlRt(0, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 170)"),
				[]any{alCons("src/a.aln", alCat("(module m\n", big, ")\n"))},
				nil,
			),
			xatSlExpect(
				"impl-long",
				rt0,
				[]any{alCons("src/a.aln", alCat("(impl (Show i64)\n", big, ")\n"))},
				"(impl \"Show\" \"i64\") \"xa-big\": 155 LOC",
			),
			xatSlExpect(
				"impl-nary-long",
				rt0,
				[]any{alCons("src/a.aln", alCat("(impl (Convert i64 str)\n", big, ")\n"))},
				"(impl \"Convert\" \"i64 str\") \"xa-big\": 155 LOC",
			),
			xatSlExpect(
				"impl-param-151",
				rt0,
				[]any{alCons("src/a.aln", alCat("(impl ((a Show) b) (Convert (pair a b) str)\n", xatSlFakeFn("def", "xa-p", 151), ")\n"))},
				"(impl \"Convert\" \"(pair a b) str\") \"xa-p\": 151 LOC",
			),
			xatSlExpect(
				"impl-param-150-ok",
				rt0,
				[]any{alCons("src/a.aln", alCat("(impl (a) (Seq (list a))\n  (:type Elem a)\n", xatSlFakeFn("def", "xa-p", 150), ")\n"))},
				nil,
			),
			xatSlExpect(
				"impl-defminus-151",
				rt0,
				[]any{alCons("src/a.aln", alCat("(impl (T i64)\n", xatSlFakeFn("def-", "xa-q", 151), ")\n"))},
				"(impl \"T\" \"i64\") \"xa-q\": 151 LOC",
			),
			xatSlExpect(
				"mod-impl-long",
				rt0,
				[]any{alCons("lib/a.aln", alCat("(module m\n  (impl (Ord str)\n", big, "))\n"))},
				"(mod-impl \"m\" \"Ord\" \"str\") \"xa-big\": 155 LOC",
			),
			xatSlExpect(
				"generic-long",
				rt0,
				[]any{alCons("tools/t.aln", xatSlFakeFn("def", "(xa-gen a !e)", 155))},
				"top \"xa-gen\": 155 LOC",
			),
			xatSlExpect(
				"defmacro-long",
				rt0,
				[]any{alCons("tools/t.aln", xatSlFakeFn("defmacro", "xa-mac", 151))},
				"top \"xa-mac\": 151 LOC",
			),
		},
	)
}

// Return top-level `def`/`def-` forms in `forms` whose name is in `names`.
// local
func xatIrvpDefs(forms any, names any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		return xatIrvpDefs(
			alTail(forms),
			names,
			func() any {
				if (pairp(f) &&
					pairp(alTail(f)) &&
					symbolp(alHead(f)) &&
					symbolp(alHead(alTail(f))) &&
					(alEqual(alStr(alHead(f)), "def") || alEqual(alStr(alHead(f)), "def-")) &&
					alTruthy(xatMemberStrP(alStr(alHead(alTail(f))), names))) {
					return alCons(f, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collect string literals inside S-expression worklist `todo` matching predicate `pred` into set map `acc`.
// local
func xatIrvpStrs(todo any, pred any, acc any) any {
	if (todo == nil) {
		return acc
	} else {
		x := alHead(todo)
		r := alTail(todo)
		if stringp(x) {
			return xatIrvpStrs(
				r,
				pred,
				func() any { if alTruthy(pred(x)) { return alPut(acc, x, true) }; return acc }(),
			)
		} else if pairp(x) {
			return xatIrvpStrs(alCons(alHead(x), alCons(alTail(x), r)), pred, acc)
		} else {
			return xatIrvpStrs(r, pred, acc)
		}
	}
}

// True when string `s` is an `rt_*` runtime symbol literal.
// local
func xatIrvpRtP(s any) any {
	return ((alLen(s) > 3) && alEqual(alSub(s, 0, 3), "rt_"))
}

// Return the first key in list `ks` absent from map `have`, or nil.
// local
func xatIrvpFirstMissing(ks any, have any) any {
	if (ks == nil) {
		return nil
	} else if (alGet(have, alHead(ks)) == nil) {
		return alHead(ks)
	} else {
		return xatIrvpFirstMissing(alTail(ks), have)
	}
}

// Collect `(builtin-name . "rt_clo_...")` pairs from `xa-builtin-info` clauses in worklist `todo`.
// local
func xatIrvpBiPairs(todo any, acc any) any {
	if (todo == nil) {
		return acc
	} else {
		x := alHead(todo)
		r := alTail(todo)
		if (!pairp(x)) {
			return xatIrvpBiPairs(r, acc)
		} else {
			hit := alAnd(
				pairp(alHead(x)),
				func() any {
					return alAnd(
						pairp(alTail(x)),
						func() any {
							return alAnd(
								pairp(alHead(alTail(x))),
								func() any {
									return alAnd(
										(alTail(alTail(x)) == nil),
										func() any {
											return func() any {
												tst := alHead(x)
												res := alHead(alTail(x))
												return (alEq(alHead(tst), alSym("equal")) &&
													pairp(alTail(tst)) &&
													alEq(alHead(alTail(tst)), alSym("name")) &&
													pairp(alTail(alTail(tst))) &&
													stringp(nth(2, tst)) &&
													alEq(alHead(res), alSym("list")) &&
													(xatListLen(res) == 4) &&
													stringp(nth(3, res)) &&
													(alLen(nth(3, res)) > 7) &&
													alEqual(alSub(nth(3, res), 0, 7), "rt_clo_"))
											}()
										},
									)
								},
							)
						},
					)
				},
			)
			return xatIrvpBiPairs(
				alCons(alHead(x), alCons(alTail(x), r)),
				func() any { if alTruthy(hit) { return alCons(alCons(nth(2, alHead(x)), nth(3, alHead(alTail(x)))), acc) }; return acc }(),
			)
		}
	}
}

// Collect `"rt_clo_<name>"` keys from `xa-air-rt-bclo-table-{a,b}` descriptors in worklist `todo`.
// local
func xatIrvpBcloDescs(todo any, acc any) any {
	if (todo == nil) {
		return acc
	} else {
		x := alHead(todo)
		r := alTail(todo)
		if (!pairp(x)) {
			return xatIrvpBcloDescs(r, acc)
		} else {
			acc1 := func() any { if (stringp(alHead(x)) && pairp(alTail(x)) && numberp(alHead(alTail(x)))) { return alPut(acc, alCat("rt_clo_", alHead(x)), true) }; return acc }()
			return xatIrvpBcloDescs(alCons(alHead(x), alCons(alTail(x), r)), acc1)
		}
	}
}

// Return the first builtin in `pairs` whose closure is in `descs` but whose name is absent from `have`, or nil.
// local
func xatIrvpBcloMissing(pairs any, descs any, have any) any {
	if (pairs == nil) {
		return nil
	} else {
		p := alHead(pairs)
		if ((!(alGet(descs, alTail(p)) == nil)) && (alGet(have, alHead(p)) == nil)) {
			return alHead(p)
		} else {
			return xatIrvpBcloMissing(alTail(pairs), descs, have)
		}
	}
}

// Parse top-level forms of `rel` under `root` and extract definitions named in `names`.
// local
// !caps: !fs-ro
func xatIrvpReadDefs(root any, rel any, names any) any {
	return xatIrvpDefs(xaStdParseLisp(readFile(xatPathJoin(root, rel))), names, nil)
}

// True when string `s` is an `l.*` AIR-L opcode literal.
// local
func xatIrvpLopP(s any) any {
	return ((alLen(s) > 2) && alEqual(alSub(s, 0, 2), "l."))
}

// Return the first relative path in `rels` missing under `root`, or nil.
// local
// !caps: !fs-ro
func xatIrvpMissingFile(root any, rels any) any {
	if (rels == nil) {
		return nil
	} else if (!(alTruthy(xatStatExists(xatPathJoin(root, alHead(rels)))))) {
		return alHead(rels)
	} else {
		return xatIrvpMissingFile(root, alTail(rels))
	}
}

// Check bidirectional AArch64 NHR runtime-exclusion and forbidden `l.*` opcode parity between compiler and verifier.
// local
// !caps: !fs-ro
func xatIrvpCheckNhr(root any) any {
	nhrSrc := xatIrvpStrs(
		append(
			xatIrvpReadDefs(root, "src/xa_be_a64_peep.aln", []any{"xa-be-a64-rt-nhr-p"}),
			xatIrvpReadDefs(root, "src/xa_be_a64_abi.aln", []any{"xa-be-a64-rt-variadic-p"}),
		),
		xatIrvpRtP,
		map[any]any{},
	)
	nhrIrv := xatIrvpStrs(
		xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_a64_csp.aln", []any{"xav-a64-csp-rt-nhr-excl-p"}),
		xatIrvpRtP,
		map[any]any{},
	)
	mNhr := xatIrvpFirstMissing(mapKeys(nhrSrc), nhrIrv)
	xNhr := xatIrvpFirstMissing(mapKeys(nhrIrv), nhrSrc)
	lopSrc := xatIrvpStrs(
		xatIrvpReadDefs(root, "src/xa_be_a64_peep.aln", []any{"xa-be-a64-nhr-l-op-ok-p"}),
		xatIrvpLopP,
		map[any]any{},
	)
	lopIrv := xatIrvpStrs(
		xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_a64_csp.aln", []any{"xav-a64-csp-nhr-l-bad-p"}),
		xatIrvpLopP,
		map[any]any{},
	)
	mLop := xatIrvpFirstMissing(mapKeys(lopSrc), lopIrv)
	xLop := xatIrvpFirstMissing(mapKeys(lopIrv), lopSrc)
	if (alLen(nhrSrc) < 20) {
		return "failed to extract AArch64 NHR exclusions from src/"
	} else if (alLen(lopSrc) < 10) {
		return "failed to extract AArch64 NHR forbidden l.* ops from src/xa_be_a64_peep.aln"
	} else if (!(mNhr == nil)) {
		return alCat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) missing compiler NHR exclusion: ", mNhr)
	} else if (!(xNhr == nil)) {
		return alCat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) has stale NHR exclusion absent from src/: ", xNhr)
	} else if (!(mLop == nil)) {
		return alCat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) missing forbidden NHR l.* op: ", mLop)
	} else if (!(xLop == nil)) {
		return alCat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) has stale NHR l.* op absent from src/: ", xLop)
	} else {
		return nil
	}
}

// Self-check for the Phase 0 compiler<->verifier helper-table parity helpers (both directions & fail-closed guards).
// local
func xatIrvpSelfcheck() any {
	srcM := xatIrvpStrs(
		xatIrvpDefs(
			xaStdParseLisp("(def f () (or (equal x \"rt_a\") (equal x \"rt_b\")))"),
			[]any{"f"},
			nil,
		),
		xatIrvpRtP,
		map[any]any{},
	)
	lopM := xatIrvpStrs(
		xatIrvpDefs(
			xaStdParseLisp("(def g () (or (equal op \"l.alloc\") (equal op \"l.sys\")))"),
			[]any{"g"},
			nil,
		),
		xatIrvpLopP,
		map[any]any{},
	)
	irvOk := alPut(alPut(map[any]any{}, "rt_a", true), "rt_b", true)
	irvMiss := alPut(map[any]any{}, "rt_a", true)
	irvExtra := alPut(alPut(alPut(map[any]any{}, "rt_a", true), "rt_b", true), "rt_stale", true)
	return xatFirstErr(
		[]any{
			func() any { if (xatIrvpFirstMissing(mapKeys(srcM), irvOk) == nil) { return nil }; return "irv-parity false positive" }(),
			func() any { if alEqual(xatIrvpFirstMissing(mapKeys(srcM), irvMiss), "rt_b") { return nil }; return "irv-parity missed dropped rt_b" }(),
			func() any { if alEqual(xatIrvpFirstMissing(mapKeys(irvExtra), srcM), "rt_stale") { return nil }; return "irv-parity missed stale verifier helper" }(),
			func() any { if alEqual(xatIrvpFirstMissing(mapKeys(lopM), alPut(map[any]any{}, "l.alloc", true)), "l.sys") { return nil }; return "irv-parity missed dropped l.sys" }(),
			func() any {
				if alEqual(xatIrvpBcloMissing(
					[]any{alCons("foo", "rt_clo_foo")},
					alPut(map[any]any{}, "rt_clo_foo", true),
					map[any]any{},
				), "foo") {
					return nil
				} else {
					return "irv-parity missed dropped builtin closure"
				}
			}(),
		},
	)
}

// Phase 0 compiler<->verifier helper-table parity gate: verifies bidirectional AArch64 nogc & NHR equality,
// x86-64 fpx-soft nogc coverage, and bclo builtin closure parity; fails closed on missing verifier files or empty defs.
// !caps: !fs-ro
func xatPhase0IrvParity(root any) any {
	if (!(alTruthy(xatStatExists(xatPathJoin(root, "src/xa_be_a64_abi.aln"))))) {
		return nil
	} else {
		missF := xatIrvpMissingFile(
			root,
			[]any{
				"src/xa_be_a64_peep.aln",
				"src/xa_air.aln",
				"src/xa_comp_word.aln",
				"src/xa_be_x64.aln",
				"src/xa_comp_mac.aln",
				"src/xa_air_rt_link.aln",
				"tools/ir_verify/xa_irv_a64_csp.aln",
				"tools/ir_verify/xa_irv_core.aln",
				"tools/ir_verify/xa_irv_air.aln",
			},
		)
		if (!(missF == nil)) {
			return alCat("missing required compiler/verifier parity source file: ", missF)
		} else {
			a64Src := xatIrvpStrs(
				append(
					xatIrvpReadDefs(root, "src/xa_be_a64_abi.aln", []any{"xa-be-a64-rt-nogc-p"}),
					append(
						xatIrvpReadDefs(root, "src/xa_air.aln", []any{"xa-air-ffi-nogc-p"}),
						xatIrvpReadDefs(
							root,
							"src/xa_comp_word.aln",
							[]any{"xa-word-rt-nogc-p", "xa-word-rt-fix-p", "xa-word-rt-bitop-p"},
						),
					),
				),
				xatIrvpRtP,
				map[any]any{},
			)
			a64Irv := xatIrvpStrs(
				xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_a64_csp.aln", []any{"xav-a64-csp-rt-nogc-names"}),
				xatIrvpRtP,
				map[any]any{},
			)
			mA64 := xatIrvpFirstMissing(mapKeys(a64Src), a64Irv)
			xA64 := xatIrvpFirstMissing(mapKeys(a64Irv), a64Src)
			nhrErr := xatIrvpCheckNhr(root)
			fpxSrc := xatIrvpStrs(
				xatIrvpReadDefs(root, "src/xa_be_x64.aln", []any{"xa-be-x64-fpx-soft-nogc-p"}),
				xatIrvpRtP,
				map[any]any{},
			)
			fpxIrv := xatIrvpStrs(
				xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_core.aln", []any{"xav-rt-strict-noalloc-set"}),
				xatIrvpRtP,
				map[any]any{},
			)
			mFpx := xatIrvpFirstMissing(mapKeys(fpxSrc), fpxIrv)
			biPairs := xatIrvpBiPairs(xaStdParseLisp(readFile(xatPathJoin(root, "src/xa_comp_mac.aln"))), nil)
			bcloDescs := xatIrvpBcloDescs(
				append(
					xatIrvpReadDefs(
						root,
						"src/xa_air_rt_link.aln",
						[]any{"xa-air-rt-bclo-table-a", "xa-air-rt-bclo-table-b"},
					),
					xatIrvpReadDefs(root, "src/xa_comp_word.aln", []any{"xa-word-u64-bclo-specs"}),
				),
				map[any]any{},
			)
			bcloIrv := xatIrvpStrs(
				xatIrvpReadDefs(root, "tools/ir_verify/xa_irv_air.aln", []any{"xav-air-builtin-clo-names"}),
				func(s any) any {
					return stringp(s)
				},
				map[any]any{},
			)
			mBclo := xatIrvpBcloMissing(biPairs, bcloDescs, bcloIrv)
			if (alLen(a64Src) < 150) {
				return "failed to extract AArch64 nogc helpers from src/ (check predicate names)"
			} else if (alLen(fpxSrc) < 8) {
				return "failed to extract x86-64 fpx-soft nogc helpers from src/xa_be_x64.aln"
			} else if (xatListLen(biPairs) < 100) {
				return "failed to extract xa-builtin-info clauses from src/xa_comp_mac.aln"
			} else if (alLen(bcloDescs) < 100) {
				return "failed to extract xa-air-rt-bclo-table descriptors from src/xa_air_rt_link.aln"
			} else if (!(mA64 == nil)) {
				return alCat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) missing compiler nogc helper: ", mA64)
			} else if (!(xA64 == nil)) {
				return alCat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) has stale/unsound nogc helper absent from src/: ", xA64)
			} else if (!(nhrErr == nil)) {
				return nhrErr
			} else if (!(mFpx == nil)) {
				return alCat("tools/ir_verify/xa_irv_core.aln (xav-rt-strict-noalloc-set) missing fpx-soft nogc helper: ", mFpx)
			} else if (!(mBclo == nil)) {
				return alCat("tools/ir_verify/xa_irv_air.aln (xav-air-builtin-clo-names) missing bclo builtin: ", mBclo)
			} else {
				return nil
			}
		}
	}
}

// Phase 0 unit self-test for the size ratchet lint and module-list parity helpers (positive and negative fixtures).
func xatPhase0SizeLintSelfcheck() any {
	mk := "all:\nCOMPILER_MODULES := $(addprefix src/xa_,ir_asm.aln obj_elf.aln)\nX := 1\n"
	src := "x\n(def xx-mods ()\n  (list \"src/xa_ir_asm.aln\" ;; first\n        \"xa_obj_elf\"))\n"
	return xatFirstErr(
		[]any{
			func() any { if alEqual([]any{xatSlLoc(""), xatSlLoc("a"), xatSlLoc("a\n"), xatSlLoc("a\n\nb")}, []any{0, 1, 1, 3}) { return nil }; return "xat-sl-loc disagrees with wc -l semantics" }(),
			func() any { if alEqual([]any{xatSlRoot("src"), xatSlRoot("/r/x/src/"), xatSlRoot("./src")}, []any{".", "/r/x", "."}) { return nil }; return "xat-sl-root mis-derived the checkout root" }(),
			func() any { if alEqual(xatMsMakefileMods(mk), []any{"xa_ir_asm", "xa_obj_elf"}) { return nil }; return "Makefile COMPILER_MODULES parse" }(),
			func() any { if alEqual(xatMsDefMods(src, "xx-mods"), []any{"xa_ir_asm", "xa_obj_elf"}) { return nil }; return "def module-list parse" }(),
			func() any {
				if (alEqual(xatMsMakefileMods("\nCOMPILER_MODULES := $(addprefix src/xa_,a\tb \t\r c)\n"), []any{"xa_a", "xa_b", "xa_c"}) &&
					alEqual(xatMsDefMods(
						"(DEF xx-mods\t()\n (list \"xa_a\"))\n(def xx-mods-b () (list \"xa_b\"))",
						"xx-mods",
					), []any{"xa_a"})) {
					return nil
				} else {
					return "COMPILER_MODULES tab/CR split or line-1 DEF module-list parse"
				}
			}(),
			func() any { if (xatMsDiff([]any{"a", "b"}, []any{"a", "b"}, 0) == nil) { return nil }; return "modlist diff false positive" }(),
			func() any { if (xatMsDiff([]any{"a", "b"}, []any{"b", "a"}, 0) == nil) { return "modlist diff missed a reorder" }; return nil }(),
			func() any { if (xatMsDiff([]any{"a", "b"}, []any{"a"}, 0) == nil) { return "modlist diff missed a dropped module" }; return nil }(),
			xatSlSelfcheckSchema(),
			xatSlSelfcheckCaps(),
			xatSlSelfcheckScan(),
			xatIrvpSelfcheck(),
		},
	)
}

// Init-prefix budget in bytes: the heap `xa_init_program` builds before any `--call` code runs (interned symbols and
// the quotes below `xa-qs-min-cells`), read as ALLOC_BYTES of an allocation-free call. 0.80 MiB when this gate landed;
// quotes split under the old 1,024-cell static-image bound had grown it to 8.1 MiB (docs/internals.md).
func xatPhase0InitPrefixBudget() any {
	return 1572864
}

// True on host OS/arch combinations whose native ELF `_start` prints `ALLOC_BYTES=` under `--gc-stats`
// and whose compiler emits global static-quote DAG images.
func xatPhase0InitPrefixHostP(sm any) any {
	return (alEqual(sm, "Linux x86_64\n") || alEqual(sm, "Linux aarch64\n"))
}

// Phase 0 init-prefix gate: run the compiler's allocation-free `--gc-stats --call xa-qs-min-cells` and check its
// ALLOC_BYTES against the budget. Returns the byte count, -1 where it does not apply (no compiler binary, or a host
// outside Linux x86_64 / Linux aarch64), or a failure string.
// !caps: (!fs-ro !exec)
func xatPhase0InitPrefix(comp any) any {
	if ((!alTruthy(xatStatExists(comp))) ||
		(!(alTruthy(xatPhase0InitPrefixHostP(alHead(alTail(sysExec([]any{"uname", "-sm"}, "")))))))) {
		return -1
	} else {
		res := sysExec([]any{comp, "--gc-stats", "--call", "xa-qs-min-cells"}, "")
		ab := xatExtractIntAfter(nth(2, res), "ALLOC_BYTES=")
		if ((!(alHead(res) == 0)) || (ab < 0)) {
			return alCat("probe `", comp, " --gc-stats --call xa-qs-min-cells` failed (rc ", alStr(alHead(res)), "): ", xatTrunc(xatTrim(nth(2, res)), 200))
		} else if (ab > xatPhase0InitPrefixBudget()) {
			return alCat("compiler init prefix ", alStr(ab), " B exceeds the ", alStr(xatPhase0InitPrefixBudget()), " B budget; quoted data or symbols built at startup grew (see xa-qs-min-cells in src/xa_comp_mod_m4b.aln)")
		} else {
			return ab
		}
	}
}

// Phase 0: verify module assembly, embedded-stdlib parity, static/tail-rec/namespace audits, objdump self-check, 0 src/tools
// collisions (tools/<subdir> shards included), tests/regress headers, the size ratchet lint, module-list parity, and the
// compiler init-prefix budget.
// !caps: (!io !fs-ro !exec)
func xatRunPhase0(cfg any) any {
	t0 := sysTimeNs()
	dir := alGet(cfg, "dir")
	comp := alGet(cfg, "compiler")
	parentDir := xatDirname(dir)
	allPath := xatPathJoin(dir, "xa_compiler_all.aln")
	assembled := xatReadModsLoop(dir, xatCompilerModules(), nil)
	existing := func() any { if alTruthy(xatStatExists(allPath)) { return readFile(allPath) }; return "" }()
	if ((!(alEqual(existing, ""))) && (!(alEqual(assembled, existing)))) {
		return alCat("Phase 0: ", alStr(xatListLen(xatCompilerModules())), "-module concat != xa_compiler_all.aln (", alStr(alLen(assembled)), " vs ", alStr(alLen(existing)), ")")
	} else {
		rawForms := xaStdParseLisp(assembled)
		hasMac := xatFormsHasDefmacro(rawForms)
		badMns := func() any { if alTruthy(hasMac) { return xatCheckDefmacroNs(rawForms) }; return nil }()
		if (!(badMns == nil)) {
			return alCat("Phase 0 defmacro namespace violation: ", badMns)
		} else {
			expRes := func() any {
				if alTruthy(hasMac) {
					if alEqual(existing, "") {
						return alCons(nil, alCat("Phase 0: missing ", allPath, " (run make assemble first)"))
					} else {
						ex := sysExec(
							[]any{comp, "--call", "xa-expand-program", "--aln-file-arg", allPath, "--format-program"},
							"",
						)
						rc := nth(0, ex)
						if (rc == 0) {
							return alCons(true, xaStdParseLisp(nth(1, ex)))
						} else {
							return alCons(nil, alCat("Phase 0 defmacro expansion failed: ", xatTrim(nth(2, ex))))
						}
					}
				} else {
					return alCons(true, rawForms)
				}
			}()
			if (alHead(expRes) == nil) {
				return alTail(expRes)
			} else {
				forms := alTail(expRes)
				tnames := xatCollectTypeNamesLoop(forms, nil)
				tdecls := xatMapPutList(map[any]any{}, tnames)
				arities, names := xatCollectAritiesLoop(forms, map[any]any{}, nil, tdecls)
				ndefs := xatListLen(names)
				dupDefs := xatFindDupNamesLoop(names, map[any]any{}, nil)
				dupTypes := xatFindDupNamesLoop(tnames, map[any]any{}, nil)
				issues := xatStaticAudit(forms, arities)
				badTr := xatAuditTailRec(forms)
				badNs := xatAppendList(xatCheckNsLoop(names, nil), xatCheckTypeNsLoop(tnames, nil))
				borG := xatPhase0T21Selfcheck(rawForms)
				fmG := alOr(
					xatPhase0ForwardMacroSelfcheck(),
					func() any {
						return xatPhase0ForwardMacroGuardCompiler(rawForms)
					},
				)
				t18g := alOr(
					xatPhase0T18cGuardSelfcheck(),
					func() any {
						return alOr(xatPhase0T18cBorrowGuard(rawForms), func() any { return xatPhase0T21aGuard(rawForms) })
					},
				)
				if alTruthy(borG) {
					return alCat("Phase 0 linear length source guard: ", borG)
				} else if alTruthy(fmG) {
					return alCat("Phase 0 forward-macro ordering guard: ", fmG)
				} else if alTruthy(t18g) {
					return alCat("Phase 0 Wave-T18 borrow source guard: ", t18g)
				} else if (!(dupDefs == nil)) {
					return alCat("Phase 0 duplicate def: ", alHead(dupDefs))
				} else if (!(dupTypes == nil)) {
					return alCat("Phase 0 duplicate type alias: ", alHead(dupTypes))
				} else if (!(issues == nil)) {
					return alCat("Phase 0 static issues (", alStr(xatListLen(issues)), "): ", stringJoin(issues, ", "))
				} else if (!(badTr == nil)) {
					return alCat("Phase 0 non-tail self-rec: ", alHead(badTr))
				} else if (!(badNs == nil)) {
					return alCat("Phase 0 namespace violation: ", alHead(badNs))
				} else {
					toolsDir := func() any { if alTruthy(xatContains(dir, "/")) { return xatPathJoin(parentDir, "tools") }; return "tools" }()
					entries := sysReaddir(toolsDir)
					sibMap0, fcnt0 := xatScanSiblingsLoop(toolsDir, entries, map[any]any{}, 0)
					sibMap, fcnt := xatScanToolSubdirsLoop(toolsDir, entries, sibMap0, fcnt0)
					dups := xatFindCollisionsLoop(names, sibMap, nil)
					w12Sc := xatPhase0Wave12Selfcheck()
					t7Sc := xatPhase0T7Selfcheck()
					t9aSc := xatPhase0T9aSelfcheck()
					t9bSc := xatPhase0T9bSelfcheck()
					t9cSc := xatPhase0T9cSelfcheck()
					t11Sc := xatPhase0T11Selfcheck()
					slSc := xatPhase0SizeLintSelfcheck()
					objErr := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc)) {
							return nil
						} else {
							return xatObjdumpSelfcheck()
						}
					}()
					embedErr := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc) ||
							alTruthy(objErr)) {
							return nil
						} else {
							return xatCheckStdEmbedParity(dir)
						}
					}()
					rgErr := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc) ||
							alTruthy(objErr) ||
							alTruthy(embedErr)) {
							return nil
						} else {
							return xatPhase0RegressLint(alGet(cfg, "regress-dir"))
						}
					}()
					root := xatSlRoot(dir)
					tSl := sysTimeNs()
					mlErr := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc) ||
							alTruthy(objErr) ||
							alTruthy(embedErr) ||
							alTruthy(rgErr)) {
							return nil
						} else {
							return xatPhase0ModlistSync(root)
						}
					}()
					t18Err := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc) ||
							alTruthy(objErr) ||
							alTruthy(embedErr) ||
							alTruthy(rgErr) ||
							alTruthy(mlErr)) {
							return nil
						} else {
							return xatPhase0T18Selfcheck(root)
						}
					}()
					sizeErr := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc) ||
							alTruthy(objErr) ||
							alTruthy(embedErr) ||
							alTruthy(rgErr) ||
							alTruthy(mlErr) ||
							alTruthy(t18Err)) {
							return nil
						} else {
							return xatPhase0SizeLint(root)
						}
					}()
					r2Err := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc) ||
							alTruthy(objErr) ||
							alTruthy(embedErr) ||
							alTruthy(rgErr) ||
							alTruthy(mlErr) ||
							alTruthy(t18Err) ||
							alTruthy(sizeErr)) {
							return nil
						} else {
							return xatPhase0R2Lint(root)
						}
					}()
					irvpErr := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc) ||
							alTruthy(objErr) ||
							alTruthy(embedErr) ||
							alTruthy(rgErr) ||
							alTruthy(mlErr) ||
							alTruthy(t18Err) ||
							alTruthy(sizeErr) ||
							alTruthy(r2Err)) {
							return nil
						} else {
							return xatPhase0IrvParity(root)
						}
					}()
					slMs := xatMsSince(tSl)
					ip := func() any {
						if (alTruthy(dups) ||
							alTruthy(w12Sc) ||
							alTruthy(t7Sc) ||
							alTruthy(t9aSc) ||
							alTruthy(t9bSc) ||
							alTruthy(t9cSc) ||
							alTruthy(t11Sc) ||
							alTruthy(slSc) ||
							alTruthy(objErr) ||
							alTruthy(embedErr) ||
							alTruthy(rgErr) ||
							alTruthy(mlErr) ||
							alTruthy(t18Err) ||
							alTruthy(sizeErr) ||
							alTruthy(r2Err) ||
							alTruthy(irvpErr)) {
							return nil
						} else {
							return xatPhase0InitPrefix(comp)
						}
					}()
					ms := xatMsSince(t0)
					if (!(dups == nil)) {
						return alCat("Phase 0 tools/src name collision: ", alHead(dups))
					} else if (!(w12Sc == nil)) {
						return alCat("Phase 0 Wave 1+2 auditor self-check: ", w12Sc)
					} else if (!(t7Sc == nil)) {
						return alCat("Phase 0 Wave T7 auditor self-check: ", t7Sc)
					} else if (!(t9aSc == nil)) {
						return alCat("Phase 0 Wave T9A auditor self-check: ", t9aSc)
					} else if (!(t9bSc == nil)) {
						return alCat("Phase 0 Wave T9B auditor self-check: ", t9bSc)
					} else if (!(t9cSc == nil)) {
						return alCat("Phase 0 Wave T9C auditor self-check: ", t9cSc)
					} else if (!(t11Sc == nil)) {
						return alCat("Phase 0 Wave T11 auditor self-check: ", t11Sc)
					} else if (!(slSc == nil)) {
						return alCat("Phase 0 size-lint self-check: ", slSc)
					} else if alTruthy(objErr) {
						return alCat("Phase 0 objdump sanity self-check: ", objErr)
					} else if alTruthy(embedErr) {
						return embedErr
					} else if alTruthy(rgErr) {
						return alCat("Phase 0 regress corpus lint: ", rgErr)
					} else if alTruthy(mlErr) {
						return alCat("Phase 0 compiler module-list parity: ", mlErr)
					} else if alTruthy(t18Err) {
						return alCat("Phase 0 Wave-T18 Stage-0 source guard: ", t18Err)
					} else if alTruthy(sizeErr) {
						return alCat("Phase 0 size ratchet (docs/REFACTORING-PLAN.md section 2): ", sizeErr)
					} else if alTruthy(r2Err) {
						return alCat("Phase 0 R2 kind-64 / TC-offset lint: ", r2Err)
					} else if alTruthy(irvpErr) {
						return alCat("Phase 0 compiler<->ir-verify helper-table parity: ", irvpErr)
					} else if stringp(ip) {
						return alCat("Phase 0 init-prefix budget (docs/internals.md): ", ip)
					} else if (fcnt < 8) {
						return alCat("Phase 0 tools scan found only ", alStr(fcnt), " tools/*.aln files (expected >= 8) in ", toolsDir)
					} else {
						print(alCat("  [PASS] Phase 0 (", alStr(ms), " ms): ", alStr(ndefs), " defuns (", alStr(alLen(assembled)), " B), ", alStr(xatListLen(xatCompilerModules())), "-mod==all, stdlib==embed, 0 static, 0 non-tail, xa- ns, 0 src/tools name collisions across ", alStr(alLen(sibMap)), " tool defuns (", alStr(fcnt), " tools/*.aln + tools/<subdir>/*.aln files), tests/regress headers OK, ", func() any { if (ip < 0) { return "init prefix skipped (unsupported host), " }; return alCat("init prefix ", alStr(ip), " B <= ", alStr(xatPhase0InitPrefixBudget()), " B, ") }(), func() any { if alTruthy(xatStatExists(xatPathJoin(root, "tools/size_ratchet.sexp"))) { return "module lists in sync + size ratchet OK (" }; return "module lists + size ratchet skipped (scratch --dir without a Makefile) (" }(), alStr(slMs), " ms)"))
						return nil
					}
				}
			}
		}
	}
}

// Build the serialized IR/data/BSS program exercising x86-64 IR opcodes 0..75 (RIP-rel, SIB, rep-movsq, popcnt, lock atomics, pause).
func xatIrTestArgsStr() any {
	return formatSexp(
		[]any{
			[]any{
				[]any{"label", "_start"},
				[]any{"push", 5},
				[]any{"mov-rr", 5, 4},
				[]any{"sub-ri", 4, 64},
				[]any{"lea-rip", 12, "xa_bss_base"},
				[]any{"mov-ri", 8, 100},
				[]any{"mov-ripr", "g_slot", 8},
				[]any{"mov-rrip", 9, "g_slot"},
				[]any{"cmp-ri", 9, 100},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-mr", 12, 0, 9},
				[]any{"mov-rm", 10, 12, 0},
				[]any{"mov-rr", 13, 12},
				[]any{"mov-mr", 13, 0, 10},
				[]any{"mov-rm", 11, 13, 0},
				[]any{"mov-mr", 5, -8, 11},
				[]any{"mov-rm", 14, 5, -8},
				[]any{"mov-mr", 4, 16, 14},
				[]any{"mov-rm", 15, 4, 16},
				[]any{"cmp-rr", 15, 8},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 1, 3},
				[]any{"mov-ri", 0, 305419896},
				[]any{"mov-xr32", 12, 1, 0},
				[]any{"mov-rx32", 2, 12, 1},
				[]any{"cmp-rr", 2, 0},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 0, 18838586676582},
				[]any{"mov-xr64", 12, 1, 0},
				[]any{"mov-rx64", 2, 12, 1},
				[]any{"cmp-rr", 2, 0},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 0, 0},
				[]any{"mov-ri", 8, 0},
				[]any{"mov-ri", 15, 0},
				[]any{"cmp-rr", 0, 15},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 3, 7},
				[]any{"test-ri", 3, 7},
				[]any{"jcc", "e", "fail_exit"},
				[]any{"mov-ri", 7, 8},
				[]any{"test-ri", 7, 7},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 15, 16},
				[]any{"test-ri", 15, 7},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"push-i", 7},
				[]any{"pop", 0},
				[]any{"cmp-ri", 0, 7},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"push-i", 1000},
				[]any{"pop", 0},
				[]any{"cmp-ri", 0, 1000},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 0, 18838586676582},
				[]any{"mov-mr", 12, 64, 0},
				[]any{"mov-mr", 12, 72, 0},
				[]any{"lea-rm", 6, 12, 64},
				[]any{"lea-rm", 7, 12, 96},
				[]any{"mov-ri", 1, 2},
				[]any{"rep-movsq"},
				[]any{"mov-rm", 2, 12, 104},
				[]any{"cmp-rr", 2, 0},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"align16"},
				[]any{"lea-rip", 3, "sum_sq"},
				[]any{"mov-ri", 7, 10},
				[]any{"call-r", 3},
				[]any{"cmp-ri", 0, 385},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 0, -17},
				[]any{"cqo"},
				[]any{"mov-ri", 1, 5},
				[]any{"idiv-r", 1},
				[]any{"cmp-ri", 0, -3},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"cmp-ri", 2, -2},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 0, 7},
				[]any{"shl-ri", 0, 3},
				[]any{"sar-ri", 0, 1},
				[]any{"neg-r", 0},
				[]any{"cmp-ri", 0, -28},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 8, 21930},
				[]any{"popcnt-rr", 9, 8},
				[]any{"cmp-ri", 9, 8},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 0, 10},
				[]any{"mov-mr", 12, 128, 0},
				[]any{"mov-ri", 1, 5},
				[]any{"lock-xadd-mr", 12, 128, 1},
				[]any{"cmp-ri", 1, 10},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-rm", 0, 12, 128},
				[]any{"cmp-ri", 0, 15},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 1, 20},
				[]any{"lock-xchg-mr", 12, 128, 1},
				[]any{"cmp-ri", 1, 15},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-ri", 0, 20},
				[]any{"mov-ri", 1, 33},
				[]any{"lock-cmpxchg-mr", 12, 128, 1},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"mov-rm", 0, 12, 128},
				[]any{"cmp-ri", 0, 33},
				[]any{"jcc", "ne", "fail_exit"},
				[]any{"pause"},
				[]any{"lea-rip", 6, "msg_ok"},
				[]any{"mov-ri", 1, 0},
				[]any{"label", "cp_loop"},
				[]any{"cmp-ri", 1, 7},
				[]any{"jcc", "ge", "cp_done"},
				[]any{"movzx-rx8", 0, 6, 1},
				[]any{"mov-xr8", 12, 1, 0},
				[]any{"add-ri", 1, 1},
				[]any{"jmp", "cp_loop"},
				[]any{"label", "cp_done"},
				[]any{"mov-ri", 0, 1},
				[]any{"mov-ri", 7, 1},
				[]any{"mov-rr", 6, 12},
				[]any{"mov-ri", 2, 7},
				[]any{"syscall"},
				[]any{"mov-ri", 0, 60},
				[]any{"mov-ri", 7, 42},
				[]any{"syscall"},
				[]any{"label", "fail_exit"},
				[]any{"mov-ri", 0, 60},
				[]any{"mov-ri", 7, 1},
				[]any{"syscall"},
				[]any{"label", "sum_sq"},
				[]any{"mov-ri", 0, 0},
				[]any{"label", "sq_loop"},
				[]any{"cmp-ri", 7, 0},
				[]any{"jcc", "le", "sq_done"},
				[]any{"mov-rr", 1, 7},
				[]any{"imul-rr", 1, 7},
				[]any{"add-rr", 0, 1},
				[]any{"sub-ri", 7, 1},
				[]any{"jmp", "sq_loop"},
				[]any{"label", "sq_done"},
				[]any{"ret"},
			},
			[]any{
				[]any{"label", "g_slot"},
				[]any{"quad-data", 0},
				[]any{"label", "msg_ok"},
				[]any{"ascii", "OK:385\n"},
				[]any{"align8"},
			},
			256,
		},
	)
}

// True for an exact Wave-T18 borrow head name (lowercased): never a prefix match, so `&rest` and `&open` are not.
func xatT18cBorHeadP(s string) bool {
	return (alEqual(s, "&vec") ||
		alEqual(s, "&map") ||
		alEqual(s, "&record") ||
		alEqual(s, "&strbuf") ||
		alEqual(s, "&i64-vec") ||
		alEqual(s, "&f64-vec") ||
		alEqual(s, "&f32-vec") ||
		alEqual(s, "&i32-vec") ||
		alEqual(s, "&u8-vec"))
}

// Wave-T18 Stage-0 source guard (docs/WAVE-T18-DESIGN.md Section 11.5, borrow part): no compiler module may use a
// `&` borrow type, so the cold bootstrap never needs to understand one. String literals naming the heads (the
// compiler's own tables) are not symbols and pass. Returns an error string or nil.
func xatPhase0T18cBorrowGuard(forms any) any {
	return xatT18cGuardLoop([]any{forms})
}

// Explicit-stack worker of `xat-phase0-t18c-borrow-guard`: a message naming the offending symbol, or nil.
func xatT18cGuardLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		if pairp(x) {
			return xatT18cGuardLoop(alCons(alHead(x), alCons(alTail(x), alTail(stk))))
		} else if (symbolp(x) && (!(x == nil)) && alTruthy(xatT18cBorHeadP(stringDowncase(alStr(x))))) {
			return alCat("borrow type ", alCat(alStr(x), " used in a compiler module"))
		} else {
			return xatT18cGuardLoop(alTail(stk))
		}
	}
}

// Self-check of the borrow guard: a `(&vec i64)` parameter is caught, while `&rest`, `&open` and a string are not.
func xatPhase0T18cGuardSelfcheck() any {
	if (xatPhase0T18cBorrowGuard(xaStdParseLisp("(def xa-f ((v (&vec i64))) 0)")) == nil) {
		return "auditor self-check: a (&vec i64) parameter was not caught"
	} else if alTruthy(xatPhase0T18cBorrowGuard(xaStdParseLisp("(def xa-g (a &rest r) (list a \"&vec\" (quote &open)))"))) {
		return "auditor self-check: &rest, &open or a string literal was taken for a borrow type"
	} else {
		return nil
	}
}

// Lowercase symbol name string, or nil when `x` is not a non-nil symbol.
// local
func xatFmSymName(x any) any {
	if (symbolp(x) && (!(x == nil))) {
		return stringDowncase(alStr(x))
	} else {
		return nil
	}
}

// Collect `(defmacro <name> ...)` inside a `(module <name> <body...>)` form, failing on duplicate `defmacro`.
// local
func xatFmCollectModDefs(body any, idx int64, defs any) any {
	if (!pairp(body)) {
		return alCons(true, defs)
	} else {
		f := alHead(body)
		h := func() any { if pairp(f) { return xatFmSymName(alHead(f)) }; return nil }()
		if (alEqual(h, "defmacro") && pairp(alTail(f))) {
			mn := xatFmSymName(alHead(alTail(f)))
			if (mn == nil) {
				return xatFmCollectModDefs(alTail(body), idx, defs)
			} else if alHas(defs, mn) {
				return alCons(nil, alCat("duplicate defmacro ", mn, " inside module at top-level form #", alStr(idx), " (first defined at form #", alStr(alGet(defs, mn)), ")"))
			} else {
				return xatFmCollectModDefs(alTail(body), idx, alPut(defs, mn, idx))
			}
		} else {
			return xatFmCollectModDefs(alTail(body), idx, defs)
		}
	}
}

// Collect top-level and module-level `(defmacro <name> ...)` first definition indices; fails on duplicate `defmacro`.
// local
func xatFmCollectDefs(forms any, idx int64, defs any) any {
	if (forms == nil) {
		return alCons(true, defs)
	} else {
		f := alHead(forms)
		h := func() any { if pairp(f) { return xatFmSymName(alHead(f)) }; return nil }()
		if (alEqual(h, "defmacro") && pairp(alTail(f))) {
			mn := xatFmSymName(alHead(alTail(f)))
			if (mn == nil) {
				return xatFmCollectDefs(alTail(forms), alWrap((idx + 1)), defs)
			} else if alHas(defs, mn) {
				return alCons(nil, alCat("duplicate defmacro ", mn, " at top-level form #", alStr(idx), " (first defined at form #", alStr(alGet(defs, mn)), ")"))
			} else {
				return xatFmCollectDefs(alTail(forms), alWrap((idx + 1)), alPut(defs, mn, idx))
			}
		} else if (alEqual(h, "module") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
			mr := xatFmCollectModDefs(alTail(alTail(f)), idx, defs)
			if (alHead(mr) == nil) {
				return mr
			} else {
				return xatFmCollectDefs(alTail(forms), alWrap((idx + 1)), alTail(mr))
			}
		} else {
			return xatFmCollectDefs(alTail(forms), alWrap((idx + 1)), defs)
		}
	}
}

// Bind parameter names from a `def`/`lambda`/`fn` parameter list (supporting typed `(p T)` and `&rest`) into `env`.
// local
func xatFmBindParams(ps any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		pn := func() any {
			if symbolp(p) {
				return xatFmSymName(p)
			} else if (pairp(p) && symbolp(alHead(p))) {
				return xatFmSymName(alHead(p))
			} else {
				return nil
			}
		}()
		if ((pn == nil) || alEqual(pn, "&rest")) {
			return xatFmBindParams(alTail(ps), env)
		} else {
			return xatFmBindParams(alTail(ps), alPut(env, pn, true))
		}
	}
}

// Skip optional `-> <ret>` and `!cap` / `(!cap ...)` effect specs at the start of a `def` body.
// local
func xatFmSkipDefSig(body any) any {
	b1 := func() any { if (pairp(body) && alEqual(xatFmSymName(alHead(body)), "->") && pairp(alTail(body))) { return alTail(alTail(body)) }; return body }()
	h := func() any { if pairp(b1) { return alHead(b1) }; return nil }()
	isEff := ((symbolp(h) && (!(h == nil)) && (alLen(alStr(h)) > 1) && (alAt(alStr(h), 0) == 33)) ||
		(pairp(h) &&
			symbolp(alHead(h)) &&
			(!(alHead(h) == nil)) &&
			(alLen(alStr(alHead(h))) > 1) &&
			(alAt(alStr(alHead(h)), 0) == 33)))
	if (alTruthy(isEff) && pairp(alTail(b1))) {
		return alTail(b1)
	} else {
		return b1
	}
}

// Push every expression in `xs` onto the forward-macro walker stack with `(env . qq-depth)`.
// local
func xatFmPushAll(xs any, env any, qq int64, stk any) any {
	if (!pairp(xs)) {
		return stk
	} else {
		return xatFmPushAll(alTail(xs), env, qq, alCons([]any{alHead(xs), env, qq}, stk))
	}
}

// Push `let` binding init expressions in `env` and collect bound variable names into `env2`.
// local
func xatFmPushLet(binds any, env any, stk any, env2 any) any {
	if (!pairp(binds)) {
		return alCons(stk, env2)
	} else {
		b := alHead(binds)
		if (pairp(b) && symbolp(alHead(b))) {
			vn := xatFmSymName(alHead(b))
			stk1 := func() any { if pairp(alTail(b)) { return alCons([]any{alHead(alTail(b)), env, 0}, stk) }; return stk }()
			return xatFmPushLet(
				alTail(binds),
				env,
				stk1,
				func() any { if alTruthy(vn) { return alPut(env2, vn, true) }; return env2 }(),
			)
		} else if symbolp(b) {
			vn := xatFmSymName(b)
			return xatFmPushLet(
				alTail(binds),
				env,
				stk,
				func() any { if alTruthy(vn) { return alPut(env2, vn, true) }; return env2 }(),
			)
		} else {
			return xatFmPushLet(alTail(binds), env, stk, env2)
		}
	}
}

// Push `let*` binding init expressions sequentially, extending `env` after each binding.
// local
func xatFmPushLetStar(binds any, env any, stk any) any {
	if (!pairp(binds)) {
		return alCons(stk, env)
	} else {
		b := alHead(binds)
		if (pairp(b) && symbolp(alHead(b))) {
			vn := xatFmSymName(alHead(b))
			stk1 := func() any { if pairp(alTail(b)) { return alCons([]any{alHead(alTail(b)), env, 0}, stk) }; return stk }()
			return xatFmPushLetStar(
				alTail(binds),
				func() any { if alTruthy(vn) { return alPut(env, vn, true) }; return env }(),
				stk1,
			)
		} else if symbolp(b) {
			vn := xatFmSymName(b)
			return xatFmPushLetStar(
				alTail(binds),
				func() any { if alTruthy(vn) { return alPut(env, vn, true) }; return env }(),
				stk,
			)
		} else {
			return xatFmPushLetStar(alTail(binds), env, stk)
		}
	}
}

// Push `cond` clause test and body expressions onto `stk` without treating clause heads as calls.
// local
func xatFmPushCond(clauses any, env any, stk any) any {
	if (!pairp(clauses)) {
		return stk
	} else {
		cl := alHead(clauses)
		return xatFmPushCond(
			alTail(clauses),
			env,
			func() any { if pairp(cl) { return xatFmPushAll(cl, env, 0, stk) }; return stk }(),
		)
	}
}

// Push `case` clause body expressions onto `stk` while skipping quoted key datums.
// local
func xatFmPushCase(clauses any, env any, stk any) any {
	if (!pairp(clauses)) {
		return stk
	} else {
		cl := alHead(clauses)
		return xatFmPushCase(
			alTail(clauses),
			env,
			func() any { if (pairp(cl) && pairp(alTail(cl))) { return xatFmPushAll(alTail(cl), env, 0, stk) }; return stk }(),
		)
	}
}

// Bind pattern variable names from a `match` pattern (skipping `_`, literals, and constructor heads) into `env`.
// local
func xatFmBindPatStk(pstk any, env any) any {
	if (pstk == nil) {
		return env
	} else {
		p := alHead(pstk)
		rest := alTail(pstk)
		if (symbolp(p) && (!(p == nil))) {
			pn := xatFmSymName(p)
			if ((pn == nil) || alEqual(pn, "_") || alEqual(pn, "t") || alEqual(pn, "nil")) {
				return xatFmBindPatStk(rest, env)
			} else {
				return xatFmBindPatStk(rest, alPut(env, pn, true))
			}
		} else if pairp(p) {
			return xatFmBindPatStk(xatFmPushPatArgs(alTail(p), rest), env)
		} else {
			return xatFmBindPatStk(rest, env)
		}
	}
}

// Push sub-patterns of a compound `match` pattern onto the pattern-binding stack.
// local
func xatFmPushPatArgs(xs any, pstk any) any {
	if (!pairp(xs)) {
		return pstk
	} else {
		return xatFmPushPatArgs(alTail(xs), alCons(alHead(xs), pstk))
	}
}

// Push `match` clause bodies onto `stk` with each clause's pattern variables bound in `env`.
// local
func xatFmPushMatch(clauses any, env any, stk any) any {
	if (!pairp(clauses)) {
		return stk
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && pairp(alTail(cl))) {
			env2 := xatFmBindPatStk([]any{alHead(cl)}, env)
			return xatFmPushMatch(alTail(clauses), env, xatFmPushAll(alTail(cl), env2, 0, stk))
		} else {
			return xatFmPushMatch(alTail(clauses), env, stk)
		}
	}
}

// Explicit-stack worker checking one top-level form at `idx` for calls to any `defmacro` defined at `def-idx > idx`.
// Returns `(cons err used)` where `err` is nil on success and `used` tracks hit allowlist keys.
// local
func xatFmWalk(stk any, idx int64, caller string, defs any, allow any, used any) any {
	if (stk == nil) {
		return alCons(nil, used)
	} else {
		item := alHead(stk)
		rest := alTail(stk)
		ex := alAt(item, 0)
		env := alAt(item, 1)
		qq := alAt(item, 2)
		if (!pairp(ex)) {
			return xatFmWalk(rest, idx, caller, defs, allow, used)
		} else {
			h := xatFmSymName(alHead(ex))
			args := alTail(ex)
			if (qq > 0) {
				if alEqual(h, "quasiquote") {
					return xatFmWalk(
						func() any { if pairp(args) { return alCons([]any{alHead(args), env, alWrap((qq + 1))}, rest) }; return rest }(),
						idx,
						caller,
						defs,
						allow,
						used,
					)
				} else if (alEqual(h, "unquote") || alEqual(h, "unquote-splicing")) {
					return xatFmWalk(
						func() any { if pairp(args) { return alCons([]any{alHead(args), env, alWrap((qq - 1))}, rest) }; return rest }(),
						idx,
						caller,
						defs,
						allow,
						used,
					)
				} else {
					return xatFmWalk(
						alCons([]any{alHead(ex), env, qq}, alCons([]any{args, env, qq}, rest)),
						idx,
						caller,
						defs,
						allow,
						used,
					)
				}
			} else if (alEqual(h, "quote") ||
				alEqual(h, "defmacro") ||
				alEqual(h, "struct") ||
				alEqual(h, "defstruct")) {
				return xatFmWalk(rest, idx, caller, defs, allow, used)
			} else if alEqual(h, "quasiquote") {
				return xatFmWalk(
					func() any { if pairp(args) { return alCons([]any{alHead(args), env, 1}, rest) }; return rest }(),
					idx,
					caller,
					defs,
					allow,
					used,
				)
			} else if (alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local")) {
				if (pairp(args) && pairp(alTail(args))) {
					env2 := xatFmBindParams(alHead(alTail(args)), env)
					body := xatFmSkipDefSig(alTail(alTail(args)))
					return xatFmWalk(xatFmPushAll(body, env2, 0, rest), idx, caller, defs, allow, used)
				} else {
					return xatFmWalk(rest, idx, caller, defs, allow, used)
				}
			} else if (alEqual(h, "lambda") || alEqual(h, "fn")) {
				if pairp(args) {
					env2 := xatFmBindParams(alHead(args), env)
					return xatFmWalk(xatFmPushAll(alTail(args), env2, 0, rest), idx, caller, defs, allow, used)
				} else {
					return xatFmWalk(rest, idx, caller, defs, allow, used)
				}
			} else if alEqual(h, "let") {
				if pairp(args) {
					if (symbolp(alHead(args)) && (!(alHead(args) == nil)) && pairp(alTail(args))) {
						ln := xatFmSymName(alHead(args))
						lr := xatFmPushLet(
							alHead(alTail(args)),
							env,
							rest,
							func() any { if alTruthy(ln) { return alPut(env, ln, true) }; return env }(),
						)
						return xatFmWalk(
							xatFmPushAll(alTail(alTail(args)), alTail(lr), 0, alHead(lr)),
							idx,
							caller,
							defs,
							allow,
							used,
						)
					} else {
						lr := xatFmPushLet(alHead(args), env, rest, env)
						return xatFmWalk(xatFmPushAll(alTail(args), alTail(lr), 0, alHead(lr)), idx, caller, defs, allow, used)
					}
				} else {
					return xatFmWalk(rest, idx, caller, defs, allow, used)
				}
			} else if alEqual(h, "let*") {
				if pairp(args) {
					lr := xatFmPushLetStar(alHead(args), env, rest)
					return xatFmWalk(xatFmPushAll(alTail(args), alTail(lr), 0, alHead(lr)), idx, caller, defs, allow, used)
				} else {
					return xatFmWalk(rest, idx, caller, defs, allow, used)
				}
			} else if alEqual(h, "bind") {
				if (pairp(args) && pairp(alTail(args))) {
					env2 := xatFmBindParams(alHead(args), env)
					stk1 := alCons([]any{alHead(alTail(args)), env, 0}, rest)
					return xatFmWalk(xatFmPushAll(alTail(alTail(args)), env2, 0, stk1), idx, caller, defs, allow, used)
				} else {
					return xatFmWalk(rest, idx, caller, defs, allow, used)
				}
			} else if alEqual(h, "cond") {
				return xatFmWalk(xatFmPushCond(args, env, rest), idx, caller, defs, allow, used)
			} else if alEqual(h, "case") {
				if pairp(args) {
					stk1 := alCons([]any{alHead(args), env, 0}, xatFmPushCase(alTail(args), env, rest))
					return xatFmWalk(stk1, idx, caller, defs, allow, used)
				} else {
					return xatFmWalk(rest, idx, caller, defs, allow, used)
				}
			} else if alEqual(h, "match") {
				if pairp(args) {
					stk1 := alCons([]any{alHead(args), env, 0}, xatFmPushMatch(alTail(args), env, rest))
					return xatFmWalk(stk1, idx, caller, defs, allow, used)
				} else {
					return xatFmWalk(rest, idx, caller, defs, allow, used)
				}
			} else if ((!(h == nil)) && alHas(defs, h) && (!(alHas(env, h))) && (idx < alGet(defs, h))) {
				akey := alCat(caller, ":", h)
				if (alTruthy(allow) && alHas(allow, akey)) {
					return xatFmWalk(xatFmPushAll(args, env, 0, rest), idx, caller, defs, allow, alPut(used, akey, true))
				} else {
					return alCons(alCat("forward macro call (", h, ") in ", caller, " (top-level form #", alStr(idx), ") before (defmacro ", h, " ...) at form #", alStr(alGet(defs, h))), used)
				}
			} else {
				stk1 := func() any { if pairp(alHead(ex)) { return alCons([]any{alHead(ex), env, 0}, rest) }; return rest }()
				return xatFmWalk(xatFmPushAll(args, env, 0, stk1), idx, caller, defs, allow, used)
			}
		}
	}
}

// Extract a human-readable top-level caller name for diagnostics.
// local
func xatFmCallerName(f any, idx int64) string {
	h := func() any { if pairp(f) { return xatFmSymName(alHead(f)) }; return nil }()
	if ((alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local")) &&
		pairp(alTail(f))) {
		hdr := alHead(alTail(f))
		if symbolp(hdr) {
			return alStr(hdr)
		} else if (pairp(hdr) && symbolp(alHead(hdr))) {
			return alStr(alHead(hdr))
		} else {
			return alCat("top-level#", alStr(idx))
		}
	} else {
		return alCat("top-level#", alStr(idx))
	}
}

// Verify every key in `allow` was exercised by the scan so stale allowlist entries fail closed as a ratchet.
// local
func xatFmCheckStaleAllow(keys any, used any) any {
	if (keys == nil) {
		return nil
	} else {
		k := alHead(keys)
		if (!(alHas(used, k))) {
			return alCat("stale forward-macro allowlist entry: ", k, " (remove from allowlist)")
		} else {
			return xatFmCheckStaleAllow(alTail(keys), used)
		}
	}
}

// Scan all top-level forms in order, failing on any forward macro invocation or stale allowlist entry.
// local
func xatFmScanForms(forms any, idx int64, defs any, allow any, used any) any {
	if (forms == nil) {
		if alTruthy(allow) {
			return xatFmCheckStaleAllow(mapKeys(allow), used)
		} else {
			return nil
		}
	} else {
		f := alHead(forms)
		caller := xatFmCallerName(f, idx)
		wr := xatFmWalk([]any{[]any{f, map[any]any{}, 0}}, idx, caller, defs, allow, used)
		if alTruthy(alHead(wr)) {
			return alHead(wr)
		} else {
			return xatFmScanForms(alTail(forms), alWrap((idx + 1)), defs, allow, alTail(wr))
		}
	}
}

// Run the forward-macro ordering guard with an optional allowlist (ratcheted for stale entries).
// local
func xatFmRunGuard(rawForms any, allow any) any {
	dr := xatFmCollectDefs(rawForms, 0, map[any]any{})
	if (alHead(dr) == nil) {
		return alTail(dr)
	} else if (alLen(alTail(dr)) == 0) {
		if alTruthy(allow) {
			return xatFmCheckStaleAllow(mapKeys(allow), map[any]any{})
		} else {
			return nil
		}
	} else {
		return xatFmScanForms(rawForms, 0, alTail(dr), allow, map[any]any{})
	}
}

// Phase 0 static forward-macro ordering guard (strict, zero allowlist): every call to a `defmacro` must appear
// after its `(defmacro ...)` definition so cold Stage-0 bootstrap never fails where warm Stage-2 passes.
func xatPhase0ForwardMacroGuard(rawForms any) any {
	return xatFmRunGuard(rawForms, nil)
}

// Compiler-tree wrapper for `xat-phase0-forward-macro-guard`: strictly zero waivers (`nil` allowlist).
func xatPhase0ForwardMacroGuardCompiler(rawForms any) any {
	return xatFmRunGuard(rawForms, nil)
}

// Self-check of the forward-macro ordering guard covering post-def use, forward use, lexical shadowing,
// struct/match/named-let forms, quote/quasiquote data, duplicate defmacro (top & module), and stale allowlist.
func xatPhase0ForwardMacroSelfcheck() any {
	okPost := "(defmacro xa-m (x) x) (def xa-f (a) (xa-m a))"
	badFwd := "(def xa-f (a) (xa-m a)) (defmacro xa-m (x) x)"
	okShadow := "(def xa-f (xa-m) (xa-m 1)) (def xa-g (x) (let ((xa-m x)) (xa-m 1))) (def xa-h (x) (let* ((xa-m x)) (xa-m 1))) (def xa-k () (lambda (xa-m) (xa-m 1))) (defmacro xa-m (x) x)"
	okForms := "(struct xa-s (xa-m i64)) (defstruct xa-s2 (xa-m i64)) (def xa-f (v) (match v ((Some xa-m) (xa-m 1)))) (def xa-g () (let xa-m ((n 0)) (if (= n 0) 0 (xa-m 0)))) (defmacro xa-m (x) x)"
	okQuote := "(def xa-f () (list '(xa-m 1) `(xa-m 2))) (defmacro xa-m (x) x)"
	badUnq := "(def xa-f () `(ok ,(xa-m 1))) (defmacro xa-m (x) x)"
	badDup := "(defmacro xa-m (x) x) (defmacro xa-m (x) x)"
	badMdup := "(module M (defmacro xa-m (x) x) (defmacro xa-m (y) y))"
	if alTruthy(xatPhase0ForwardMacroGuard(xaStdParseLisp(okPost))) {
		return "forward-macro self-check: valid post-defmacro use was rejected"
	} else if (xatPhase0ForwardMacroGuard(xaStdParseLisp(badFwd)) == nil) {
		return "forward-macro self-check: forward macro call before defmacro was not caught"
	} else if alTruthy(xatPhase0ForwardMacroGuard(xaStdParseLisp(okShadow))) {
		return "forward-macro self-check: lexically shadowed macro name was falsely rejected"
	} else if alTruthy(xatPhase0ForwardMacroGuard(xaStdParseLisp(okForms))) {
		return "forward-macro self-check: struct/match/named-let binding was falsely rejected"
	} else if alTruthy(xatPhase0ForwardMacroGuard(xaStdParseLisp(okQuote))) {
		return "forward-macro self-check: quoted/quasiquoted macro name was falsely rejected"
	} else if (xatPhase0ForwardMacroGuard(xaStdParseLisp(badUnq)) == nil) {
		return "forward-macro self-check: unquoted forward macro call inside quasiquote was not caught"
	} else if (xatPhase0ForwardMacroGuard(xaStdParseLisp(badDup)) == nil) {
		return "forward-macro self-check: duplicate defmacro was not caught"
	} else if (xatPhase0ForwardMacroGuard(xaStdParseLisp(badMdup)) == nil) {
		return "forward-macro self-check: duplicate defmacro inside module was not caught"
	} else if (xatFmRunGuard(xaStdParseLisp(okPost), map[any]any{"xa-f:xa-m": true}) == nil) {
		return "forward-macro self-check: stale allowlist entry was not caught"
	} else {
		return nil
	}
}

