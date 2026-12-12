// [Alien pure view (go) | 10 fns, 0 structs | 3 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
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

// Shared refined Port newtype declaration (raw source form).
// local
func xanStT21aPort() string {
	return "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))"
}

// Shared refined Port newtype declaration in the compiler `--macroexpand` carrier form.
// local
func xanStT21aPortCarrier() string {
	return "(struct port (val (__xa_ntbase (i64 p (and (>= p 1) (<= p 65535))))))"
}

// Wave-T21A positive verification programs: each must verify cleanly with zero errors.
// local
func xanStT21aGood() any {
	port := xanStT21aPort()
	portc := xanStT21aPortCarrier()
	return []any{
		alCat("(newtype UserId i64)", " (def ok-id ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))", " (def ok-upd ((u UserId) (y i64)) -> i64 (ensures (= result y)) (userid-val (userid-with-val u y)))", " (def ok-p ((u UserId)) -> bool (ensures result) (userid-p u))"),
		alCat("(struct userid (val (__xa_ntbase i64)))", " (def ok-c ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
		alCat("(newtype Meters f64)", " (def ok-m ((m Meters)) -> Meters (make-meters (meters-val m)))", " (def ok-mp ((m Meters)) -> bool (ensures result) (meters-p m))"),
		alCat("(newtype Price f64 amount)", " (def ok-pr ((p Price)) -> Price (price-with-amount p (price-amount p)))"),
		alCat("(newtype Name str)", " (def ok-s ((s str)) -> i64 (ensures (= result (len s))) (len (name-val (make-name s))))", " (def ok-sp ((n Name)) -> bool (ensures result) (name-p n))"),
		alCat("(newtype (Tagged a) a)", " (def ok-tg ((x i64)) -> i64 (ensures (= result x)) (tagged-val (make-tagged x)))"),
		alCat("(struct User (uid i64)) (newtype (Id a) i64)", " (def ok-ph ((u (Id User))) -> i64 (ensures (= result (id-val u))) (id-val (make-id (id-val u))))"),
		alCat("(newtype (Cb !e) (fn (i64) i64 !e))", " (def ok-cb ((x i64)) -> i64 (ensures (= result x)) x)"),
		alCat(port, " (struct Server (port Port))", " (def mk-srv ((x i64)) -> Server (requires (and (>= x 1) (<= x 65535))) (make-Server (make-port x)))", " (def get-p ((s Server)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val (Server-port s)))", " (def ok-80 () -> i64 (ensures (= result 80)) (port-val (make-port 80)))", " (def ok-upd ((p Port)) -> i64 (ensures (= result 443)) (port-val (port-with-val p 443)))"),
		alCat(portc, " (def ok-car ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def ok-car-mk () -> Port (make-port 443))"),
		alCat("(struct port (val (__xa_ntbase i64) (and (>= val 1) (<= val 65535))))", " (def ok-car2 ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def ok-car2-mk () -> Port (make-port 443))"),
		alCat("(newtype A i64) (newtype B A)", " (def ok-ch ((x i64)) -> i64 (ensures (= result x)) (a-val (b-val (make-b (make-a x)))))"),
		alCat(port, " (newtype PrivPort (Port q (<= q 1023)))", " (def ok-pp ((p PrivPort)) -> i64 (ensures (and (>= result 1) (<= result 1023))) (port-val (privport-val p)))", " (def ok-pp-mk () -> PrivPort (make-privport (make-port 80)))"),
		alCat("(module acct (export UserId make-userid userid-val) (newtype UserId i64))", " (import acct)", " (def ok-mod ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
		alCat("(newtype Buf (!vec i64))", " (def peek ((b &Buf)) -> i64 (ensures (>= result 0)) (len (buf-val b)))"),
		alCat("(newtype Names (vec str)) (newtype Ids i64-vec)", " (def nn ((n &Names)) -> i64 (ensures (>= result 0)) (vec-len (names-val n)))", " (def il ((m &Ids)) -> i64 (ensures (>= result 0)) (i64-vec-len (ids-val m)))", " (def both ((n &Names) (m &Ids)) -> i64 (ensures (>= result 0)) (+ (nn n) (il m)))"),
		alCat("(struct OldBox ((val i64)))", " (def ok-old ((x i64)) -> i64 (ensures (= result x)) (OldBox-val (make-OldBox x)))"),
		alCat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def ok-w ((w Wrap)) -> bool (ensures (eq result t)) (wrap-p w))", " (def ok-opt ((x (? Wrap))) -> bool (ensures (if (null x) (not result) (eq result t))) (if (null x) (wrap-p x) (wrap-p x)))", " (def ok-str ((s str)) -> bool (ensures (not result)) (wrap-p s))"),
		alCat("(data Color Red Blue) (newtype CWrap Color)", " (def ok-c ((c CWrap)) -> bool (ensures (eq result t)) (cwrap-p c))", " (def ok-cs ((s str)) -> bool (ensures (not result)) (cwrap-p s))"),
		alCat("(newtype Flag bool)", " (def ok-fs ((s str)) -> bool (ensures (eq result t)) (flag-p s))", " (def ok-ft ((x i64)) -> bool (ensures (eq result (> x 0))) (flag-val (make-flag (> x 0))))"),
		alCat("(newtype BigChk i64)", " (def ok-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (not result)) (bigchk-p x))"),
		"(def ok-some-shad ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (x b)) x 0))",
		alCat("(type Pos (i64 x (> x 0)))", " (def take-pos ((xs (list Pos))) -> i64 (len xs))", " (def ok-mul-pos ((x i64) (y i64)) -> i64 (requires (and (>= x 1) (<= x 100) (>= y 1) (<= y 100)))", "   (let ((xs (list (* x y)))) (take-pos xs)))"),
	}
}

// Wave-T21A negative programs: `(source . expected-substring)`. Every case MUST be rejected.
// local
func xanStT21aBad() any {
	port := xanStT21aPort()
	portc := xanStT21aPortCarrier()
	return []any{
		alCons(alCat(port, " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
		alCons(alCat(portc, " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
		alCons(alCat(port, " (def bad () -> Port (make-port 70000))"), "could not prove requires of make-port"),
		alCons(alCat(port, " (def bad ((p Port)) -> Port (port-with-val p 0))"), "could not prove requires of port-with-val"),
		alCons(alCat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"), "Type mismatch in call to use-port"),
		alCons(alCat(portc, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"), "Type mismatch in call to use-port"),
		alCons(alCat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge (x) (use-port x))"), "cannot call typed/contracted function"),
		alCons(alCat(port, " (def forge ((x any)) -> Port x)"), "Return type mismatch"),
		alCons(alCat(port, " (def forge ((x any)) -> Port (make-port x))"), "Type mismatch in call to make-port"),
		alCons(alCat("(newtype NonNull (any x (not (null x))))", " (def use-nn ((v NonNull)) -> bool (ensures result) (not (null (nonnull-val v))))", " (def forge ((x any)) -> bool (ensures result) (use-nn x))"), "got any"),
		alCons(alCat("(type MaybeInt (? i64)) (newtype SomeInt (MaybeInt x (not (null x))))", " (def use-si ((v SomeInt)) -> bool (ensures result) (not (null (someint-val v))))", " (def forge ((x MaybeInt)) -> bool (ensures result) (use-si x))"), "could not prove requires of use-si"),
		alCons(alCat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def bad ((x i64)) -> i64 (ensures (>= result 1)) (use-port x))"), "could not prove requires of use-port"),
		alCons(alCat(port, " (struct Server (port Port)) (def bad () -> Server (make-Server 0))"), "could not prove"),
		alCons("(def bad ((x i64)) -> i64 (->> x newtype))", "Invalid ->> step"),
		alCons("(newtype or i64)", "newtype: invalid type name"),
		alCons("(newtype (Box tuple) (list tuple))", "newtype: invalid type parameter"),
		alCons("(newtype (Bad a a) a)", "newtype: duplicate type parameter"),
		alCons("(newtype Bad !nil)", "newtype: invalid base type"),
		alCons("(newtype Bad i64 p)", "newtype: invalid field name"),
		alCons("(newtype Bad i64 _)", "newtype: invalid field name"),
		alCons("(newtype A B) (newtype B A)", "newtype: cyclic newtype definition"),
		alCons("(newtype (Buf N) (vec i64 N))", "newtype: length parameter"),
		alCons(alCat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def f ((x (or Wrap str))) -> bool (ensures (eq result t)) (wrap-p x))", " (def main () -> bool (f \"not-a-pt\"))"), "could not prove ensures in f"),
		alCons(alCat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def f ((x (? Wrap))) -> bool (ensures (eq result t)) (wrap-p x))", " (def main () -> bool (f nil))"), "could not prove ensures in f"),
		alCons(alCat("(data Color Red Blue) (newtype CWrap Color)", " (def f ((x (or CWrap str))) -> bool (ensures (eq result t)) (cwrap-p x))"), "could not prove ensures in f"),
		alCons(alCat("(newtype Flag bool)", " (def bad-flag ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (flag-val (make-flag b)))"), "Return type mismatch in bad-flag"),
		alCons(alCat("(newtype Flag bool)", " (def bad-flag-eq ((b bool)) -> i64 (ensures (= result 1)) (if (or (eq (flag-val (make-flag b)) t) (eq (flag-val (make-flag b)) nil)) 1 0))"), "eq is unmodeled"),
		alCons(alCat("(newtype BigChk i64)", " (def bad-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (eq result t)) (bigchk-p x))"), "could not prove ensures in bad-big"),
		alCons("(newtype BadStrbuf strbuf) (def f ((x any)) -> bool (badstrbuf-p x))", "Unmodelled newtype predicate"),
	}
}

// Shared trait for the nominal-receiver cases: one `i64` method.
// local
func xanStT21aShow() string {
	return "(trait (Show a) (show ((x a)) -> i64))"
}

// Wave-T21A trait cases that must verify: an `impl` on an unrefined and on a refined newtype, called directly and
// through `(pack-dyn Show ...)`, a newtype impl next to its base's impl (distinct nominal dispatch), a struct field
// of newtype type, and the impl and `dyn` contracts proved from the refinement invariant.
// local
func xanStT21aTraitGood() any {
	port := xanStT21aPort()
	show := xanStT21aShow()
	return []any{
		alCat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def ok-u ((n i64)) -> i64 (ensures (= result n)) (show (make-userid n)))"),
		alCat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 1000))", " (impl (Show i64) (def show ((x i64)) -> i64 x))", " (def ok-two () -> i64 (ensures (= result 1007)) (+ (show (make-userid 5)) (show 7)))"),
		alCat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def run ((d (dyn Show))) -> i64 (show d))", " (def ok-ud ((n i64)) -> i64 (run (pack-dyn Show (make-userid n))))"),
		alCat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 1)) (port-val x)))", " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))", " (def ok-pd () -> i64 (run (pack-dyn Show (make-port 443))))", " (def ok-pp ((p Port)) -> i64 (ensures (<= result 65535)) (show p))"),
		alCat(port, " (struct Server (port Port)) ", show, " (impl (Show Server) (def show ((x Server)) -> i64 (port-val (Server-port x))))", " (def ok-srv ((s Server)) -> i64 (ensures (>= result 1)) (show s))"),
	}
}

// Wave-T21A trait cases that must be refuted or rejected: an unguarded `make-port` behind direct and `dyn` dispatch,
// a false impl contract, an unrefined newtype that breaks a `dyn` contract, and the base type with no impl of its own.
// local
func xanStT21aTraitBad() any {
	port := xanStT21aPort()
	show := xanStT21aShow()
	return []any{
		alCons(alCat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (def mk ((n i64)) -> i64 (show (make-port n)))"), "could not prove requires of make-port"),
		alCons(alCat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (def run ((d (dyn Show))) -> i64 (show d))", " (def mk ((n i64)) -> i64 (run (pack-dyn Show (make-port n))))"), "could not prove requires of make-port"),
		alCons(alCat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 2)) (port-val x)))"), "could not prove ensures in __xat_impl_show_port_show"),
		alCons(alCat(port, " (newtype UserId i64) ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))", " (def main () -> i64 (+ (run (pack-dyn Show (make-port 80))) (run (pack-dyn Show (make-userid 0)))))"), "could not prove ensures in run"),
		alCons(alCat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def f ((x i64)) -> i64 (show x))"), "Missing impl for trait method call show at type i64"),
	}
}

// Runs every positive Wave-T21A case, returning `(cons ok count-or-detail)`.
// local
// !caps: (!try)
func xanStT21aAllGood(srcs any, n int64) any {
	if (srcs == nil) {
		return alCons(true, n)
	} else {
		r := xanVerifySource(alHead(srcs))
		if alTruthy(alHead(r)) {
			return xanStT21aAllGood(alTail(srcs), alWrap((n + 1)))
		} else {
			return alCons(nil, alCat(alTail(r), " in: ", alHead(srcs)))
		}
	}
}

// Runs every negative Wave-T21A case, asserting failure with the expected substring.
// local
// !caps: (!try)
func xanStT21aAllBad(cases any, n int64) any {
	if (cases == nil) {
		return alCons(true, n)
	} else {
		r := xanVerifySource(alHead(alHead(cases)))
		if alTruthy(alHead(r)) {
			return alCons(nil, alCat("accepted: ", alHead(alHead(cases))))
		} else if (!(alTruthy(xanStrContainsP(alTail(r), alTail(alHead(cases)))))) {
			return alCons(nil, alCat("wrong reason (", alTail(r), ") expected (", alTail(alHead(cases)), ") for: ", alHead(alHead(cases))))
		} else {
			return xanStT21aAllBad(alTail(cases), alWrap((n + 1)))
		}
	}
}

// Wave-T21 Pillar A self-test suite for alien-verify.
// !caps: (!io !try)
func xanStT21aNewtypes() any {
	gr := xanStT21aAllGood(xanAppendFast(xanStT21aGood(), xanStT21aTraitGood()), 0)
	br := xanStT21aAllBad(xanAppendFast(xanStT21aBad(), xanStT21aTraitBad()), 0)
	cnt := xanVerifySource(alCat(xanStT21aPort(), " (def ok ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def mk () -> Port (make-port 80))"))
	ok := alAnd(
		alHead(gr),
		func() any {
			return alAnd(
				alHead(br),
				func() any {
					return alAnd(
						alHead(cnt),
						func() any {
							return ((alAt(alTail(cnt), 3) > 0) && (alAt(alTail(cnt), 4) > 0))
						},
					)
				},
			)
		},
	)
	return xanStReport(
		"t21a-newtypes",
		ok,
		func() any {
			if (!alTruthy(alHead(gr))) {
				return alCat("positive suite failed: ", alStr(alTail(gr)))
			} else if (!alTruthy(alHead(br))) {
				return alCat("negative suite failed: ", alStr(alTail(br)))
			} else if (!alTruthy(alHead(cnt))) {
				return alCat("counted positive failed: ", alStr(alTail(cnt)))
			} else {
				return alCat("positive=", alStr(alTail(gr)), " rejected=", alStr(alTail(br)), "/", alStr(alTail(br)), " vcs=", alStr(alAt(alTail(cnt), 3)), " kernel_certs=", alStr(alAt(alTail(cnt), 4)))
			}
		}(),
	)
}

