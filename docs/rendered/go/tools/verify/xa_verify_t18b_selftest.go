// [Alien pure view (go) | 6 fns, 0 structs | 2 effectful]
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

// Shared Store prelude: effect-parameterized trait with pure Mem and impure Disk (!fs) impls.
// local
func xanStT18bStore() string {
	return alCat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Mem (v i64)) (struct Disk (v i64))", " (impl (Store Mem) (def store-get ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))", " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))")
}

// Shared Source prelude for dyn fail-closed tests.
// local
func xanStT18bSource() string {
	return alCat("(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e))", " (struct Mem (v i64)) (struct Disk (v i64))", " (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))", " (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))")
}

// Wave-T18B positives: every program must verify with real VCs and zero vacuous skips.
// local
func xanStT18bGood() any {
	st := xanStT18bStore()
	src := xanStT18bSource()
	return []any{
		alCat(st, " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-get m \"k\"))"),
		alCat(st, " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))", " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (lookup m \"k\"))"),
		alCat(src, " (def pure-ok ((m Mem)) -> i64 (ensures (>= result 0)) (read-key m \"k\"))", " (def io-shell ((d Disk) (xs (list (dyn (Source !fs))))) -> i64 !fs (progn (read-key d \"k\") (pack-dyn (Source !fs) d) 0))"),
		alCat(st, " (struct (Cached s) (inner s))", " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)", "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (+ 1 (store-get (Cached-inner x) k))))", " (def demo ((c (Cached Mem))) -> i64 (ensures (>= result 1)) (store-get c \"k\"))"),
		alCat("(trait (Seq s !e) (:type Elem) (seq-head ((xs s)) -> Elem !e))", " (struct MemSeq (xs (list i64))) (struct DiskSeq (v i64))", " (impl (Seq MemSeq) (:type Elem i64) (def seq-head ((xs MemSeq)) -> i64 (len (MemSeq-xs xs))))", " (impl (Seq DiskSeq !fs) (:type Elem i64) (def seq-head ((xs DiskSeq)) -> i64 !fs (progn (read-file \"x\") 0)))", " (def (first-i64 c !e :where (Seq c !e) (= (Elem c) i64)) ((xs c)) -> i64 !e (seq-head xs))", " (def demo ((m MemSeq)) -> i64 (ensures (>= result 0)) (first-i64 m))"),
		alCat(st, " (trait (Store2 s !e) :super (Store s !e)", "   (def store-twice ((x s) (k str)) -> i64 !e (+ (store-get x k) (store-get x k))))", " (impl (Store2 Mem))", " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-twice m \"k\"))"),
		alCat(st, " (def demo ((m Mem)) -> (i64 (>= result 0)) (store-get m \"k\"))"),
		alCat("(module st (export Store store-get Mem make-Mem Mem-v Disk make-Disk lookup)", "   (trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", "   (struct Mem (v i64)) (struct Disk (v i64))", "   (impl (Store Mem) (def store-get ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))", "   (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))", "   (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k)))", " (import st)", " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (lookup m \"k\"))"),
	}
}

// Wave-T18B negatives: each `(source . expected-substring)` must fail closed with the exact diagnostic.
// local
func xanStT18bBad() any {
	st := xanStT18bStore()
	src := xanStT18bSource()
	return []any{
		alCons(alCat(st, " (def bad ((d Disk)) -> i64 (store-get d \"k\"))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
		alCons(alCat(st, " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))", " (def bad ((d Disk)) -> i64 (lookup d \"k\"))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
		alCons(alCat(st, " (struct (Cached s) (inner s))", " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)", "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (store-get (Cached-inner x) k)))", " (def bad ((c (Cached Disk))) -> i64 (store-get c \"k\"))"), "Impure trait instance: store for (cached disk) binds !e to !fs; only pure instances are verified"),
		alCons(alCat(src, " (def bad ((d (dyn Source))) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun bad)"),
		alCons(alCat(src, " (def bad ((xs (list (dyn (Source !fs))))) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun bad)"),
		alCons(alCat(src, " (def bad ((d Disk)) -> any (pack-dyn (Source !fs) d))"), "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"),
		alCons(alCat(src, " (def bad (m) (pack-dyn (Source !fs) m))"), "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn (source !fs) ...) in defun bad"),
		alCons(alCat(src, " (type DynSrc (dyn Source)) (def bad ((d DynSrc)) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program"),
		alCons("(trait (Show s) (shw ((x s)) -> i64)) (struct Pt (x i64)) (impl (Show Pt) (def shw ((x Pt)) -> i64 (Pt-x x))) (def bad ((d (dyn Show))) -> i64 0)", "Unmodelled dyn value: (dyn show) has no pack site in the verified program (needed by defun bad)"),
		alCons(alCat(src, " (law bad-dyn (m) (pack-dyn Source m) m)"), "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn source ...) in law bad-dyn"),
		alCons(alCat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Disk (v i64))", " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))", " (def (pure-only a :where (Store a !pure)) ((s a) (k str)) -> i64 (store-get s k))"), "Verification target pure-only has zero checked instances"),
		alCons(alCat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Disk (v i64))", " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))", " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))"), "Verification target lookup has zero checked instances"),
		alCons(alCat("(trait (D s !e) (def dd ((x s)) -> i64 !e 1))", " (struct Disk (v i64)) (impl (D Disk !fs))"), "Verification target default method dd of trait d has zero checked instances"),
		alCons(alCat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct (Cached s) (inner s))", " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)", "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (store-get (Cached-inner x) k)))"), "has zero checked instances"),
		alCons(alCat(src, " (def io-h ((d (dyn (Source !fs)))) -> i64 !fs 0) (def pure-bad ((d (dyn (Source !fs)))) -> i64 (io-h d))"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun pure-bad)"),
		alCons(alCat(st, " (def io-h ((d Disk)) -> i64 !fs (store-get d \"k\")) (def pure-bad ((d Disk)) -> i64 (io-h d))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
		alCons(alCat("(trait (Log s !e) (emit ((x s)) -> i64 (!io !e)))", " (struct Mem (v i64))", " (impl (Log Mem) (def emit ((x Mem)) -> i64 !io (progn (print (Mem-v x)) 1)))", " (def bad ((m Mem)) -> i64 (emit m))"), "Impure trait instance: log for mem binds !e to !io; only pure instances are verified"),
		alCons(alCat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Bad (v i64))", " (def io-helper ((n i64)) -> i64 !io (print n) n)", " (impl (Store Bad) (def store-get ((x Bad) (k str)) -> i64 (io-helper (Bad-v x))))", " (def demo ((b Bad)) -> i64 (store-get b \"k\"))"), "io-helper"),
		alCons(alCat("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))", " (struct Bad (v i64))", " (impl (Store Bad) (def store-get ((x Bad) (k str)) -> i64 (progn (print (Bad-v x)) 1)))", " (def demo ((b Bad)) -> i64 (store-get b \"k\"))"), "print"),
		alCons("(trait (Bad s !io) (m ((x s)) -> i64 !io))", "Trait error: invalid effect parameter !io in the header of trait bad"),
		alCons("(trait (Bad s (!e Show)) (m ((x s)) -> i64 !e))", "Trait error: effect parameter !e of trait bad cannot carry trait constraints"),
		alCons("(trait (Bad s !e) (m ((x s)) -> i64 !z))", "Trait error: undeclared effect variable !z in method m of trait bad"),
		alCons("(trait (Plain s) (m ((x s)) -> i64 !z))", "Trait error: undeclared effect variable !z in method m of trait plain"),
		alCons("(trait (Unused s !e) (m ((x s)) -> i64))", "Trait error: effect parameter !e of trait unused is not used by any method"),
		alCons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Store Mem !e) (def m ((x Mem)) -> i64 !e 1))", "Impl error: concrete impl of trait store for mem cannot use effect variable !e"),
		alCons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Store Mem) (def m ((x Mem)) -> i64 !io 1))", "Impl error: method m of trait store for mem declares effects that differ from the trait"),
		alCons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct (Wrap s) (x s)) (impl (s !e) (Store (Wrap s) !e) (def m ((x (Wrap s))) -> i64 !e 1))", "Impl error: effect parameter !e of impl of trait store is not determined by a :where constraint"),
		alCons(alCat(st, " (def (bad (a Store)) ((s a)) -> i64 (store-get s \"k\"))"), "Type error: constraint (a store) in bad must give the effect arguments of trait store"),
		alCons(alCat("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64))", " (impl (Store Mem) (def m ((x Mem)) -> i64 1))", " (impl (Store Mem !io) (def m ((x Mem)) -> i64 !io 2))"), "Impl error: overlapping impls of trait store"),
		alCons(alCat(st, " (def (pure-only a :where (Store a !pure)) ((s a) (k str)) -> i64 (store-get s k))", " (def bad ((d Disk)) -> i64 (pure-only d \"k\"))"), "Type error: impl store for disk has effects !fs incompatible with !pure required by pure-only (covariant effect parameter !e)"),
		alCons(alCat(st, " (def bad ((m Mem)) -> i64 (ensures (>= result 2)) (store-get m \"k\"))"), "could not prove ensures in bad"),
		alCons(alCat(st, " (def __xt18_forged () -> i64 1)"), "uses the reserved __xt18_ namespace"),
	}
}

// Run every negative case and confirm its diagnostic contains the expected substring.
// local
// !caps: (!try)
func xanStT18bAllBad(cases any, n int64) any {
	if (cases == nil) {
		return alCons(true, n)
	} else {
		r := xanVerifySource(alHead(alHead(cases)))
		if alTruthy(alHead(r)) {
			return alCons(nil, alCat("accepted: ", alHead(alHead(cases))))
		} else if (!(alTruthy(xanStrContainsP(alTail(r), alTail(alHead(cases)))))) {
			return alCons(nil, alCat("wrong reason (", alTail(r), ") expected (", alTail(alHead(cases)), ") for: ", alHead(alHead(cases))))
		} else {
			return xanStT18bAllBad(alTail(cases), alWrap((n + 1)))
		}
	}
}

// Wave-T18B self-test suite for alien-verify: pure effect traits, fail-closed impure & dyn paths, zero-instance ok:false.
// !caps: (!io !try)
func xanStT18bEffTraitsDyn() any {
	gr := xanStT15AllGood(xanStT18bGood(), 0)
	br := xanStT18bAllBad(xanStT18bBad(), 0)
	cnt := xanVerifySource(alCat(xanStT18bStore(), " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-get m \"k\"))"))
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
		"t18b-eff-traits-dyn",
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

