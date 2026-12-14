// [Alien pure view (go) | 4 fns, 0 structs | 1 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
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

// Shared prelude: a helper whose precondition makes an eagerly evaluated default unprovable.
// local
func xanStT18aPre() string {
	return "(def need-pos ((n i64)) -> i64 (requires (> n 0)) n)"
}

// Positives: every program must verify.
// local
func xanStT18aGood() any {
	p := xanStT18aPre()
	return []any{
		"(def f ((v int)) -> i64 (match v ((: n i64) n) ((: b int) 0)))",
		"(def f ((v int)) -> i64 (ensures (or (= result 1) (= result 2))) (match v ((: n i64) 1) ((: b int) 2)))",
		"(def f ((v int)) -> i64 (ensures (<= result 1152921504606846975)) (match v ((: n i64) n) (_ 0)))",
		"(def f ((v int)) -> i64 (ensures (= result 1)) (match v ((: n i64) (if (= n v) 1 0)) (_ 1)))",
		"(def f ((v num)) -> i64 (match v ((: n i64) n) (_ 0)))",
		"(def u (v) (match v ((: n i64) n) (_ 0)))",
		"(def d ((v (or i64 str))) -> i64 (match v ((: n i64) n) ((: s str) (len s))))",
		"(def d ((v (? (or i64 str)))) -> i64 (match v (nil 0) ((: n i64) n) ((: s str) (len s))))",
		"(def d ((v (? str))) -> i64 (ensures (>= result 0)) (match v (\"ab\" 7) ((: s str) (len s)) (nil 0)))",
		"(def b ((a i64)) -> i64 (ensures (= result 1)) (match (> a 0) ((: x bool) 1)))",
		"(def b ((v (or sym i64))) -> i64 (match v ((: s sym) 1) ((: n num) 2)))",
		"(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) (nil 0) ((: n i64) n))))",
		"(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v ((: n i64) n) (nil 0) (t 1))))",
		"(def g ((a i64)) -> i64 (ensures (or (= result 1) (= result 0))) (let ((v (< a 3))) (match v (t 1) (nil 0))))",
		"(def f ((m (map sym i64))) -> i64 (match m ((record (:a x)) 1) (_ 0)))",
		"(def g ((m (map sym i64))) -> i64 (if-match (record (:a (: x i64)) &open) m x -1))",
		"(def g ((m (map sym str))) -> i64 (match m ((record (:path (: p str)) &open) (len p)) (_ 0)))",
		"(def g ((m (map sym str))) -> i64 (match m ((record (:method \"GET\") (:path (: p str)) &open) (len p)) (_ 0)))",
		"(def g ((m (map sym i64))) -> i64 (match m ((record (:a :opt _) (:b :opt x) &open) 1) (_ 0)))",
		"(def g ((v any)) -> i64 (match v ((record (:a (: x i64)) &open) x) ((: s str) (len s)) (_ 0)))",
		alCat("(def f ((m (map sym i64))) -> i64 (ensures (= result 0))", " (if-match (record (:a _) (:b _) &open) m (match m ((record (:a x)) 1) (_ 0)) 0))"),
		alCat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))", " (def route ((q Req)) -> i64 (ensures (>= result 0)) (match q", " ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (if (> tmo 0) (len p) 0))", " ((record (:method m) (:path _) (:timeout :opt _)) (len m))))"),
		alCat("(type R (record (:a i64) (:b i64))) (def f ((r R)) -> i64 (ensures (= result 2))", " (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))"),
		"(type R (record (:a i64))) (def f ((r R)) -> i64 (ensures (= result 0)) (match r ((record (:zz x) &open) 1) (_ 0)))",
		alCat(p, " (type R (record (:a :opt (? i64)))) (def f ((r R) (k i64)) -> i64 (requires (has r ':a))", " (match r ((record (:a :opt x (need-pos k))) 1)))"),
		alCat(p, " (def f ((m (map sym i64)) (k i64)) -> i64", " (if-match (record (:a _) &open) m (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2)) 0))"),
		alCat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (requires (> k 0))", " (match m ((record (:a :opt x (need-pos k)) &open) (if (> x 0) 1 0)) (_ 2)))"),
		alCat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (requires (> k 0)) (ensures (= result 1))", " (if-match (record (:a _) &open) m 1 (match m ((record (:a :opt x (need-pos k)) &open) (if (> x 0) 1 0)) (_ 2))))"),
		"(def f ((m (map sym i64))) -> i64 (match m ((record (:t :opt x 5) &open) :when (> x 0) 1) (_ 0)))",
		alCat("(data Box (Full (m (map sym i64))) (Empty))", " (def f ((b Box)) -> i64 (match b ((Full (record (:a :opt x 3) &open)) 1) ((Full _) 2) ((Empty) 0)))"),
		"(data Opt (None) (Some (v i64))) (def u ((o (? Opt))) -> i64 (match o ((Some x) x) (nil 0) ((None) 1)))",
		alCat("(data Opt (None) (Some (v i64))) (data B (Y) (N)) (def u ((o (or Opt B))) -> i64 (ensures (> result 1))", " (match o ((Some x) 7) ((None) 2) ((Y) 3) ((N) 4)))"),
		"(data Opt (None) (Some (v i64))) (def u ((o Opt)) -> i64 (match o ((: x Opt) 1)))",
		"(type Req (record (:path str))) (def d ((v (or i64 Req))) -> i64 (ensures (= result 0)) (match v ((: n vec) 1) (_ 0)))",
		"(def s1 ((a (? i64))) -> i64 (ensures (>= result 0)) (if-some (x a) (if (> x 0) x 0) 0))",
		"(def h ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (y b)) (if (> x y) 1 0) 7))",
		"(def h ((a (? i64))) -> i64 (if-some (((x i64) a) (y (if (> x 0) x nil))) y 0))",
		"(def w ((a (? i64))) -> (? i64) (when-some (x a) (if (> x 0) x 0)))",
		"(def w ((m (map sym i64))) -> (? i64) (when-match (record (:a _) &open) m 1))",
		"(def h ((a (? i64))) -> i64 (if-some (x a) (if-some (y a) (if (> y x) 1 0) 2) 3))",
	}
}

// Negatives: each must be rejected for the expected reason (`(source . message-substring)`).
// local
func xanStT18aBad() any {
	p := xanStT18aPre()
	return []any{
		alCons("(def f ((v int)) -> i64 (ensures (= result 1)) (match v ((: n i64) 1) ((: b int) 2)))", "could not prove"),
		alCons("(def f ((v int)) -> i64 (match v ((: n int) n) ((: b i64) 0)))", "expected int, got exint"),
		alCons("(def f ((v (or i64 str))) -> i64 (match v ((: n i64) n)))", "Match failure"),
		alCons("(def f ((xs (list i64))) -> i64 (ensures (= result 2)) (match xs ((: s (? str)) 1) (_ 2)))", "could not prove"),
		alCons("(def f ((n i64)) -> i64 (ensures (= result 2)) (let ((b (= n 0))) (match b ((: s (? str)) 1) (_ 2))))", "could not prove"),
		alCons("(def f ((m (map sym i64))) -> i64 (match m ((record (:a x)) 1)))", "Match failure"),
		alCons("(def f ((v (? i64))) -> i64 (match v ((: n i64) n)))", "Match failure"),
		alCons("(def u (v) (match v ((: n i64) n)))", "catch-all"),
		alCons("(def f ((v (or i64 str))) -> i64 (match v ((: n i64) :when (> n 0) n) ((: s str) (len s))))", "Match failure"),
		alCons("(data Opt (None) (Some (v i64))) (def u ((o (? Opt))) -> i64 (match o ((Some x) x) (nil 0)))", "Match failure"),
		alCons("(data Opt (None) (Some (v i64))) (data B (Y) (N)) (def u ((o (or Opt B))) -> i64 (match o ((Some x) 1) ((None) 2) ((Y) 3)))", "Match failure"),
		alCons("(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) ((: n i64) n))))", "Match failure"),
		alCons("(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (nil 1) ((: n i64) n))))", "Match failure"),
		alCons("(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) (nil 0))))", "not a valid wildcard"),
		alCons("(def g ((v (or bool i64))) -> i64 (match v (t 1) (nil 0) ((: n i64) n)))", "Match failure"),
		alCons("(def f ((v any)) -> i64 (match v ((: g fn) 1) (_ 0)))", "Unmodelled type pattern fn"),
		alCons("(def f ((v any)) -> i64 (match v ((: g slice) 1) (_ 0)))", "Unmodelled type pattern slice"),
		alCons("(def f ((v any)) -> i64 (match v ((: g pid) 1) (_ 0)))", "Unmodelled type pattern pid"),
		alCons("(def f ((v any)) -> i64 (match v ((: g future) 1) (_ 0)))", "Unmodelled type pattern future"),
		alCons("(def f ((v any)) -> i64 (match v ((: g (fn (i64) i64)) 1) (_ 0)))", "Unmodelled type pattern (fn"),
		alCons("(def (f a) ((v a)) -> i64 (match v ((: x a) 1) (_ 0)))", "type pattern cannot test a"),
		alCons("(def f ((v any)) -> i64 (match v ((: x NoSuchType) 1) (_ 0)))", "type pattern cannot test nosuchtype"),
		alCons(alCat("(type R (record (:a i64) (:b :opt i64))) (def f ((r R)) -> i64 (ensures (= result 2))", " (match r ((record (:a x)) 1) ((record (:a x) (:b :opt y)) 2)))"), "could not prove ensures"),
		alCons("(type R (record (:a i64) &open)) (def f ((r R)) -> i64 (match r ((record (:a x)) 1) (_ 0)))", "a closed pattern on an open record type"),
		alCons("(type R (record (:a i64) &open)) (def f ((r R)) -> i64 (match r ((record (:b x) &open) 1) (_ 0)))", "is not declared by an open record type"),
		alCons(alCat(p, " (type R (record (:a :opt (? i64)))) (def f ((r R) (k i64)) -> i64 (match r ((record (:a :opt x (need-pos k))) 1)))"), "could not prove requires of need-pos"),
		alCons(alCat("(type Req (record (:path str) (:m :opt i64))) (def d ((v (or i64 Req))) -> i64", " (match v ((: n i64) n) ((record (:path p) &open) (len p))))"), "structural record member"),
		alCons(alCat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2)))"), "could not prove"),
		alCons(alCat(p, " (def f ((m (map sym i64)) (k i64)) -> i64", " (if-match (record (:a _) &open) m 0 (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2))))"), "could not prove"),
		alCons("(def f ((m (map sym i64))) -> i64 (match m ((record (:a x) (:b :opt y x)) 1) (_ 0)))", "a default names x"),
		alCons("(def f ((m (map sym i64))) -> i64 (match m ((record (:a :opt x (print 1))) 1) (_ 0)))", "Purity violation"),
		alCons("(def f ((m (map sym i64))) -> i64 (ensures (= result 1)) (match m ((record (:a x)) 1) (_ 0)))", "could not prove"),
		alCons("(def f ((m (map sym i64))) -> i64 (ensures (= result 1)) (match m ((record (:a x) &open) 1) (_ 0)))", "could not prove"),
		alCons("(def f ((m any)) -> i64 (match m ((record (a x)) 1) (_ 0)))", "Match error: record pattern key must be a keyword symbol, got a"),
		alCons("(def f ((m any)) -> i64 (match m ((record (:a x) (:a y)) 1) (_ 0)))", "Match error: duplicate record pattern key :a"),
		alCons("(def f ((m any)) -> i64 (match m ((record (:a x y z q)) 1) (_ 0)))", "Match error: malformed record field pattern (:a x y z q), expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"),
		alCons("(def f ((m any)) -> i64 (match m ((record (:a :opt (cons x y) 1)) 1) (_ 0)))", "Match error: record pattern default for :a needs a binder or _ (a refutable pattern cannot follow a default)"),
		alCons("(def f ((m any)) -> i64 (match m ((record (:t)) 1) (_ 0)))", "Match error: record pattern pun (:t) cannot bind t; write (:t name)"),
		alCons("(def f ((m any)) -> i64 (match m ((record (:a :opt nil 1)) 1) (_ 0)))", "Match error: record pattern pun (:a :opt nil 1) cannot bind nil; write (:a name)"),
		alCons("(def f ((m any)) -> i64 (match m ((or (record (:a :opt x 1)) (record (:b x))) 1) (_ 0)))", "Match error: record pattern defaults are not allowed inside an or pattern"),
		alCons("(def f ((m any)) -> i64 (match m ((record &open (:a x)) 1) (_ 0)))", "Match error: &open must end a record pattern"),
		alCons("(def f ((m any)) -> i64 (match m ((: x) 1) (_ 0)))", "Match error: type pattern expects (: pattern type), got (: x)"),
		alCons("(def f ((a (? i64))) -> i64 (if-some (1 a) 1 0))", "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"),
		alCons("(def f ((a (? i64))) -> i64 (when-some ((x)) 1))", "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols"),
		alCons("(def f ((a (? i64))) -> i64 (if-some (x a) 1 0 2))", "if-some: expected at most 1 else expression"),
		alCons("(def f ((a (? i64))) -> i64 (if-match x a))", "if-match: expected (if-match pattern expr then [else])"),
		alCons("(def f ((a (? i64))) -> i64 (when-match x))", "when-match: expected (when-match pattern expr body ...)"),
		alCons("(def if-some ((a i64)) -> i64 a)", "Cannot redefine builtin/special op 'if-some'"),
		alCons("(def f ((a i64)) -> i64 (->> a (when-some (x 1))))", "Invalid ->> step"),
		alCons("(def f ((a i64)) -> i64 (let ((__xt18a_g0_0 a)) 1))", "Reserved verifier name"),
	}
}

// Wave-T18A suite: positives verify, negatives fail for their own reason, and a counted proof ran.
// !caps: (!io !try)
func xanStT18aPatterns() any {
	gr := xanStT15AllGood(xanStT18aGood(), 0)
	br := xanStT15AllBad(xanStT18aBad(), 0)
	cnt := xanVerifySource("(def d ((v (? (or i64 str)))) -> i64 (match v (nil 0) ((: n i64) n) ((: s str) (len s))))")
	ok := alAnd(alHead(gr), func() any { return alAnd(alHead(br), func() any { return alHead(cnt) }) })
	return xanStReport(
		"t18a-record-type-patterns",
		ok,
		func() any {
			if (!alTruthy(alHead(gr))) {
				return alCat("positive suite failed: ", alStr(alTail(gr)))
			} else if (!alTruthy(alHead(br))) {
				return alCat("negative suite failed: ", alStr(alTail(br)))
			} else if (!alTruthy(alHead(cnt))) {
				return alCat("counted positive failed: ", alStr(alTail(cnt)))
			} else {
				return alCat("positive=", alStr(alTail(gr)), " rejected=", alStr(alTail(br)), "/", alStr(alTail(br)), " typed_match_vcs=", alStr(alAt(alTail(cnt), 3)), " typed_match_kernel_certs=", alStr(alAt(alTail(cnt), 4)))
			}
		}(),
	)
}

