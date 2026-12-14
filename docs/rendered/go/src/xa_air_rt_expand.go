// [Alien pure view (go) | 247 fns, 0 structs | 0 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Returns true if form x is a proper list of exact length n.
func xaAirRtSFormP(x any, n any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(xaAirProperListP(x), func() any { return (xaListLen(x) == n) })
		},
	)
}

// Validates a typed Alien-S identifier symbol, rejecting empty, nil/t, and reserved xa-s- names.
func xaAirRtSName(x any) any {
	if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		s := alStr(x)
		if (alLen(s) == 0) {
			panic("Alien-S: empty identifier")
		} else if ((alLen(s) >= 5) && alEqual(alSub(s, 0, 5), "xa-s-")) {
			panic("Alien-S: names beginning with xa-s- are reserved")
		} else {
			return s
		}
	} else {
		panic("Alien-S: expected an identifier")
	}
}

// Looks up an identifier in the typed Alien-S lexical environment or fails on unbound names.
func xaAirRtSBinding(x any, env any) any {
	nm := xaAirRtSName(x)
	entry := xaSbGet(nm, env)
	if (entry == nil) {
		panic(alCat("Alien-S: unbound name ", nm))
	} else {
		return alTail(entry)
	}
}

// Resolves a borrowed byte-slice parameter binding, rejecting scalar i64 locals.
func xaAirRtSSlice(x any, env any) any {
	b := xaAirRtSBinding(x, env)
	if pairp(b) {
		return b
	} else {
		panic("Alien-S: expected a (slice u8) parameter")
	}
}

// Resolve a writable (slice u8 mut) parameter binding, rejecting read-only slices and scalars.
func xaAirRtSMutSlice(x any, env any) any {
	b := xaAirRtSBinding(x, env)
	if (pairp(b) && alTruthy(nth(2, b))) {
		return b
	} else {
		panic("Alien-S: put! requires a (slice u8 mut) parameter")
	}
}

// Parses typed Alien-S parameters into the lexical env, flattened 64-bit ABI params, and hoisted ptr binds.
func xaAirRtSParams(ps any, env any, abiRev any, ptrRev any) any {
	if (ps == nil) {
		return []any{env, reverse(abiRev), reverse(ptrRev)}
	} else {
		p := alHead(ps)
		valid := func() any { if alTruthy(xaAirRtSFormP(p, 2)) { return true }; return func() any { panic("Alien-S: expected (name type) parameter") }() }()
		nm := xaAirRtSName(alHead(p))
		ty := nth(1, p)
		if (!(xaSbGet(nm, env) == nil)) {
			panic(alCat("Alien-S: duplicate parameter ", nm))
		} else if alEq(ty, alSym("i64")) {
			return xaAirRtSParams(alTail(ps), xaSbPut(nm, alSym("i64"), env), alCons(p, abiRev), ptrRev)
		} else if (alEqual(ty, []any{alSym("slice"), alSym("u8")}) ||
			alEqual(ty, []any{alSym("slice"), alSym("u8"), alSym("mut")})) {
			base := alSym(alCat("xa-s-base-", nm))
			len_2 := alSym(alCat("xa-s-len-", nm))
			ptr := alSym(alCat("xa-s-ptr-", nm))
			mut := alEqual(ty, []any{alSym("slice"), alSym("u8"), alSym("mut")})
			return xaAirRtSParams(
				alTail(ps),
				xaSbPut(nm, []any{ptr, len_2, mut, base}, env),
				alCons([]any{len_2, alSym("i64")}, alCons([]any{base, alSym("i64")}, abiRev)),
				alCons([]any{ptr, alSym("ptr"), []any{alSym("i64->ptr"), base}}, ptrRev),
			)
		} else {
			panic("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")
		}
	}
}

// Atom naming the constant zero in bounds facts.
func xaAirRtSZero() any {
	return "xa-s-zero"
}

// Returns true if k is an integer with |k| < 2^31, the only constants bounds facts carry.
func xaAirRtSSmallP(k any) any {
	return (numberp(k) && (!f64p(k)) && (k >= -2147483648) && (k <= 2147483647))
}

// Records the tightest fact per pair. Bounds relative to zero may describe the entire signed range.
func xaAirRtSFactAdd(fs any, a any, b any, c any) any {
	if (!(alTruthy(xaAirRtSSmallP(c)) ||
		((alEqual(a, xaAirRtSZero()) || alEqual(b, xaAirRtSZero())) &&
			(c >= -9223372036854775808) &&
			(c <= alBigInt("9223372036854775808"))))) {
		return fs
	} else if (alEqual(a, b) && (c >= 0)) {
		return fs
	} else {
		return xaAirRtSFactAddLoop(fs, fs, a, b, c, nil)
	}
}

// Scans for an existing (a b c') fact: keeps fs when c' <= c, replaces it when c is tighter, else prepends.
func xaAirRtSFactAddLoop(fs any, xs any, a any, b any, c any, acc any) any {
	if (xs == nil) {
		return alCons([]any{a, b, c}, fs)
	} else if (alEqual(nth(0, alHead(xs)), a) && alEqual(nth(1, alHead(xs)), b)) {
		if (nth(2, alHead(xs)) <= c) {
			return fs
		} else {
			return xaRevPrepend(acc, alCons([]any{a, b, c}, alTail(xs)))
		}
	} else {
		return xaAirRtSFactAddLoop(fs, alTail(xs), a, b, c, alCons(alHead(xs), acc))
	}
}

// Records every fact of xs into fs.
func xaAirRtSFactAddAll(fs any, xs any) any {
	if (xs == nil) {
		return fs
	} else {
		return xaAirRtSFactAddAll(
			xaAirRtSFactAdd(fs, nth(0, alHead(xs)), nth(1, alHead(xs)), nth(2, alHead(xs))),
			alTail(xs),
		)
	}
}

// One Bellman-Ford pass: each fact (a b c) relaxes edge b -> a with weight c; returns (changed . dist).
func xaAirRtSRelax(cs any, dist any, changed any) any {
	if (cs == nil) {
		return alCons(changed, dist)
	} else {
		c := alHead(cs)
		db := xaSbGetVal(nth(1, c), dist)
		if (db == nil) {
			return xaAirRtSRelax(alTail(cs), dist, changed)
		} else {
			nd := (db + nth(2, c))
			da := xaSbGetVal(nth(0, c), dist)
			if ((da == nil) || (nd < da)) {
				return xaAirRtSRelax(alTail(cs), xaSbPut(nth(0, c), nd, dist), true)
			} else {
				return xaAirRtSRelax(alTail(cs), dist, changed)
			}
		}
	}
}

// Repeats relaxation passes until stable; returns nil if a pass still changes after the bound (contradictory facts).
func xaAirRtSDistsLoop(fs any, dist any, rounds any) any {
	r := xaAirRtSRelax(fs, dist, nil)
	if (alHead(r) == nil) {
		return alTail(r)
	} else if (rounds <= 0) {
		return nil
	} else {
		return xaAirRtSDistsLoop(fs, alTail(r), alWrap((rounds - 1)))
	}
}

// Maps each atom x reachable from src to the tightest c with x - src <= c, or nil when the facts contradict.
func xaAirRtSDists(fs any, src any) any {
	return xaAirRtSDistsLoop(fs, xaSbPut(src, 0, map[any]any{}), xaListLen(fs))
}

// Returns the tightest derivable c with a - b <= c, or nil when unbounded or contradictory.
func xaAirRtSBound(fs any, a any, b any) any {
	if alEqual(a, b) {
		return 0
	} else {
		d := xaAirRtSDists(fs, b)
		if (d == nil) {
			return nil
		} else {
			return xaSbGetVal(a, d)
		}
	}
}

// Returns true if fs holds a direct fact (a b c') with c' <= c (the common one-step case, no path search).
func xaAirRtSDirectP(fs any, a any, b any, c any) any {
	if (fs == nil) {
		return nil
	} else if (alEqual(nth(0, alHead(fs)), a) && alEqual(nth(1, alHead(fs)), b) && (nth(2, alHead(fs)) <= c)) {
		return true
	} else {
		return xaAirRtSDirectP(alTail(fs), a, b, c)
	}
}

// Returns true if a - b <= c follows from fs.
func xaAirRtSProve(fs any, a any, b any, c any) any {
	if alTruthy(xaAirRtSDirectP(fs, a, b, c)) {
		return true
	} else {
		k := xaAirRtSBound(fs, a, b)
		return ((!(k == nil)) && (k <= c))
	}
}

// Reverses every fact edge, so distances from x give bounds of x - y instead of y - x.
func xaAirRtSRev(fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		return xaAirRtSRev(
			alTail(fs),
			alCons([]any{nth(1, alHead(fs)), nth(0, alHead(fs)), nth(2, alHead(fs))}, acc),
		)
	}
}

// Collects the distinct atoms mentioned by fs onto acc.
func xaAirRtSAtoms(fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		a := nth(0, alHead(fs))
		b := nth(1, alHead(fs))
		acc1 := func() any { if alTruthy(xaAirRtInListP(a, acc)) { return acc }; return alCons(a, acc) }()
		return xaAirRtSAtoms(
			alTail(fs),
			func() any { if alTruthy(xaAirRtInListP(b, acc1)) { return acc1 }; return alCons(b, acc1) }(),
		)
	}
}

// Adds edge (atom src 0) for every atom, giving one source that reaches the whole fact graph.
func xaAirRtSSrcEdges(atoms any, src any, acc any) any {
	if (atoms == nil) {
		return acc
	} else {
		return xaAirRtSSrcEdges(alTail(atoms), src, alCons([]any{alHead(atoms), src, 0}, acc))
	}
}

// Returns true unless fs is contradictory (a negative cycle, i.e. an unreachable program point).
func xaAirRtSFeasibleP(fs any) any {
	return (!(xaAirRtSDists(xaAirRtSSrcEdges(xaAirRtSAtoms(fs, nil), "xa-s-src", fs), "xa-s-src") == nil))
}

// Splits fs around atom x into (ins outs rest): ins are (u x c) facts and outs are (x v c) facts. A self-loop
// (x x c) (c < 0: contradictory facts, an unreachable point) moves to rest as (zero zero c), keeping the
// contradiction without mentioning x.
func xaAirRtSSplit(fs any, x any, ins any, outs any, rest any) any {
	if (fs == nil) {
		return []any{ins, outs, rest}
	} else if (alEqual(nth(0, alHead(fs)), x) && alEqual(nth(1, alHead(fs)), x)) {
		return xaAirRtSSplit(
			alTail(fs),
			x,
			ins,
			outs,
			alCons([]any{xaAirRtSZero(), xaAirRtSZero(), nth(2, alHead(fs))}, rest),
		)
	} else if alEqual(nth(1, alHead(fs)), x) {
		return xaAirRtSSplit(alTail(fs), x, alCons(alHead(fs), ins), outs, rest)
	} else if alEqual(nth(0, alHead(fs)), x) {
		return xaAirRtSSplit(alTail(fs), x, ins, alCons(alHead(fs), outs), rest)
	} else {
		return xaAirRtSSplit(alTail(fs), x, ins, outs, alCons(alHead(fs), rest))
	}
}

// Combines one (u x c1) fact with every (x v c2) fact into u - v <= c1 + c2.
func xaAirRtSElimPair(in any, outs any, fs any) any {
	if (outs == nil) {
		return fs
	} else {
		return xaAirRtSElimPair(
			in,
			alTail(outs),
			xaAirRtSFactAdd(fs, nth(0, in), nth(1, alHead(outs)), (nth(2, in) + nth(2, alHead(outs)))),
		)
	}
}

// Combines every (u x c1) fact with every (x v c2) fact.
func xaAirRtSElimIns(ins any, outs any, fs any) any {
	if (ins == nil) {
		return fs
	} else {
		return xaAirRtSElimIns(alTail(ins), outs, xaAirRtSElimPair(alHead(ins), outs, fs))
	}
}

// True when string s[i..end-1] consists of one or more ASCII digits.
func xaAirRtSDigitsP(s any, i any, end any) any {
	if (i >= end) {
		return true
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xaAirRtSDigitsP(s, alWrap((i + 1)), end)
		} else {
			return nil
		}
	}
}

// True when atom a is a derived `xa-s-sar-<k>-<len-nm>` atom for slice length atom `len-nm`.
func xaAirRtSSarOfLenP(a any, lenNm any) any {
	slen := (1 + alLen(lenNm))
	alen := alLen(a)
	return alAnd(
		(alen > (9 + slen)),
		func() any {
			return alAnd(
				alEqual(alSub(a, 0, 9), "xa-s-sar-"),
				func() any {
					return alAnd(
						alEqual(alSub(a, (alen - slen), alen), alCat("-", lenNm)),
						func() any {
							return xaAirRtSDigitsP(a, 9, (alen - slen))
						},
					)
				},
			)
		},
	)
}

// Collects all derived `xa-s-sar-<k>-<len-nm>` atoms present in `atoms`.
func xaAirRtSSarAtomsFor(atoms any, lenNm any, acc any) any {
	if (atoms == nil) {
		return acc
	} else {
		a := alHead(atoms)
		return xaAirRtSSarAtomsFor(
			alTail(atoms),
			lenNm,
			func() any { if alTruthy(xaAirRtSSarOfLenP(a, lenNm)) { return alCons(a, acc) }; return acc }(),
		)
	}
}

// Forgets a single atom x while keeping every implied fact between other atoms (Fourier-Motzkin elimination).
func xaAirRtSElimOne(fs any, x any) any {
	sp := xaAirRtSSplit(fs, x, nil, nil, nil)
	return xaAirRtSElimIns(nth(0, sp), nth(1, sp), nth(2, sp))
}

// Eliminates each atom in xs using single-atom Fourier-Motzkin elimination.
func xaAirRtSElimOnes(fs any, xs any) any {
	if (xs == nil) {
		return fs
	} else {
		return xaAirRtSElimOnes(xaAirRtSElimOne(fs, alHead(xs)), alTail(xs))
	}
}

// Forgets derived MMIO base-alignment atoms (`xa-s-al4-<len-nm>`, `xa-s-al8-<len-nm>`) for slice length `len-nm`.
func xaAirRtSElimMmioAlign(fs any, lenNm any) any {
	return xaAirRtSElimOnes(fs, []any{alCat("xa-s-al4-", lenNm), alCat("xa-s-al8-", lenNm)})
}

// Forgets atom x (and any derived `xa-s-sar-*-<x>` and MMIO-alignment atoms when x is a slice length), keeping implied facts.
func xaAirRtSElim(fs any, x any) any {
	fs1 := xaAirRtSElimOne(fs, x)
	if ((alLen(x) >= 9) && alEqual(alSub(x, 0, 9), "xa-s-len-")) {
		return xaAirRtSElimMmioAlign(
			xaAirRtSElimOnes(fs1, xaAirRtSSarAtomsFor(xaAirRtSAtoms(fs1, nil), x, nil)),
			x,
		)
	} else {
		return fs1
	}
}

// Eliminates every atom named in xs.
func xaAirRtSElimAll(fs any, xs any) any {
	if (xs == nil) {
		return fs
	} else {
		return xaAirRtSElimAll(xaAirRtSElim(fs, alHead(xs)), alTail(xs))
	}
}

// Rewrites facts for x := x + k: (x b c) becomes (x b c+k) and (a x c) becomes (a x c-k); a self-loop
// (x x c) is unchanged by the shift.
func xaAirRtSShift(fs any, x any, k any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		a := nth(0, f)
		b := nth(1, f)
		c := nth(2, f)
		return xaAirRtSShift(
			alTail(fs),
			x,
			k,
			func() any {
				if (alEqual(a, x) && alEqual(b, x)) {
					return xaAirRtSFactAdd(acc, a, b, c)
				} else if alEqual(a, x) {
					return xaAirRtSFactAdd(acc, a, b, (c + k))
				} else if alEqual(b, x) {
					return xaAirRtSFactAdd(acc, a, b, (c - k))
				} else {
					return xaAirRtSFactAdd(acc, a, b, c)
				}
			}(),
		)
	}
}

// Returns the larger of two bounds.
func xaAirRtSMax(a any, b any) any {
	if (a > b) {
		return a
	} else {
		return b
	}
}

// Adds the join of both paths' bounds of each a - src (a in atoms) to acc.
func xaAirRtSJoinDst(atoms any, src any, d1 any, d2 any, acc any) any {
	if (atoms == nil) {
		return acc
	} else {
		a := alHead(atoms)
		e1 := func() any { if ((d1 == nil) || alEqual(a, src)) { return nil }; return xaSbGetVal(a, d1) }()
		e2 := func() any { if ((d2 == nil) || alEqual(a, src)) { return nil }; return xaSbGetVal(a, d2) }()
		return xaAirRtSJoinDst(
			alTail(atoms),
			src,
			d1,
			d2,
			func() any { if ((e1 == nil) || (e2 == nil)) { return acc }; return xaAirRtSFactAdd(acc, a, src, xaAirRtSMax(e1, e2)) }(),
		)
	}
}

// Adds joined bounds for every source atom in srcs.
func xaAirRtSJoinSrc(srcs any, atoms any, f1 any, f2 any, acc any) any {
	if (srcs == nil) {
		return acc
	} else {
		b := alHead(srcs)
		return xaAirRtSJoinSrc(
			alTail(srcs),
			atoms,
			f1,
			f2,
			xaAirRtSJoinDst(atoms, b, xaAirRtSDists(f1, b), xaAirRtSDists(f2, b), acc),
		)
	}
}

// Keeps the atoms of xs that also occur in ys.
func xaAirRtSCommon(xs any, ys any, acc any) any {
	if (xs == nil) {
		return acc
	} else if alTruthy(xaAirRtInListP(alHead(xs), ys)) {
		return xaAirRtSCommon(alTail(xs), ys, alCons(alHead(xs), acc))
	} else {
		return xaAirRtSCommon(alTail(xs), ys, acc)
	}
}

// Facts holding after either of two paths: every bound derivable on both, at the weaker constant
// (only atoms mentioned on both paths can be bounded on both; a contradictory path contributes nothing).
func xaAirRtSJoin(f1 any, f2 any) any {
	if alEqual(f1, f2) {
		return f1
	} else if (!alTruthy(xaAirRtSFeasibleP(f1))) {
		return f2
	} else if (!alTruthy(xaAirRtSFeasibleP(f2))) {
		return f1
	} else {
		atoms := xaAirRtSCommon(xaAirRtSAtoms(f1, nil), xaAirRtSAtoms(f2, nil), nil)
		return xaAirRtSJoinSrc(atoms, atoms, f1, f2, nil)
	}
}

// Joins a list of break-point fact sets into fs.
func xaAirRtSJoinAll(fss any, fs any) any {
	if (fss == nil) {
		return fs
	} else {
		return xaAirRtSJoinAll(alTail(fss), xaAirRtSJoin(alHead(fss), fs))
	}
}

// Returns true if the source expression x mentions any symbol in names.
func xaAirRtSMentionsP(stk any, names any) any {
	if (stk == nil) {
		return nil
	} else if symbolp(alHead(stk)) {
		if alTruthy(xaAirRtInListP(alHead(stk), names)) {
			return true
		} else {
			return xaAirRtSMentionsP(alTail(stk), names)
		}
	} else if pairp(alHead(stk)) {
		return xaAirRtSMentionsP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), names)
	} else {
		return xaAirRtSMentionsP(alTail(stk), names)
	}
}

// Collects the names assigned by set! anywhere in a statement worklist (conservatively ignoring shadowing).
func xaAirRtSAssigned(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!pairp(alHead(stk))) {
		return xaAirRtSAssigned(alTail(stk), acc)
	} else if (alEq(alHead(alHead(stk)), alSym("set!")) &&
		pairp(alTail(alHead(stk))) &&
		symbolp(nth(1, alHead(stk)))) {
		nm := alStr(nth(1, alHead(stk)))
		return xaAirRtSAssigned(
			alTail(stk),
			func() any { if alTruthy(xaAirRtInListP(nm, acc)) { return acc }; return alCons(nm, acc) }(),
		)
	} else {
		return xaAirRtSAssigned(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), acc)
	}
}

// Returns true if atom p plus constant k stays in i64 range: some fact bounds p away from the end k moves toward.
// Against zero the bound itself must leave room (k > 0: p <= e needs e <= INT64_MAX - k; k < 0: p >= -e needs
// e <= 2^63 + k); against another atom y (itself in i64 range) it must keep a margin of |k|.
func xaAirRtSRoomP(fs any, p any, k any) any {
	if (alEqual(p, xaAirRtSZero()) || (k == 0)) {
		return true
	} else if ((alLen(p) >= 9) && alEqual(alSub(p, 0, 9), "xa-s-sar-") && alTruthy(xaAirRtSSmallP(k))) {
		return true
	} else if (k > 0) {
		return xaAirRtSRoomKeys(
			xaAirRtSAtoms(fs, nil),
			xaAirRtSDists(xaAirRtSRev(fs, nil), p),
			p,
			(0 - k),
			(9223372036854775807 - k),
		)
	} else {
		return xaAirRtSRoomKeys(
			xaAirRtSAtoms(fs, nil),
			xaAirRtSDists(fs, p),
			p,
			k,
			(alBigInt("9223372036854775808") + k),
		)
	}
}

// Scans atoms ks for zero bounded by at most zcap in distance map d, or another non-p atom bounded by at most lim.
func xaAirRtSRoomKeys(ks any, d any, p any, lim any, zcap any) any {
	if ((ks == nil) || (d == nil)) {
		return nil
	} else {
		e := func() any { if alEqual(alHead(ks), p) { return nil }; return xaSbGetVal(alHead(ks), d) }()
		if (e == nil) {
			return xaAirRtSRoomKeys(alTail(ks), d, p, lim, zcap)
		} else if alEqual(alHead(ks), xaAirRtSZero()) {
			if (e <= zcap) {
				return true
			} else {
				return xaAirRtSRoomKeys(alTail(ks), d, p, lim, zcap)
			}
		} else if (e <= lim) {
			return true
		} else {
			return xaAirRtSRoomKeys(alTail(ks), d, p, lim, zcap)
		}
	}
}

// Collects the symbols occurring anywhere in the forms of worklist stk onto acc.
func xaAirRtSSyms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if symbolp(alHead(stk)) {
		return xaAirRtSSyms(
			alTail(stk),
			func() any { if ((alHead(stk) == nil) || alTruthy(xaAirRtInListP(alHead(stk), acc))) { return acc }; return alCons(alHead(stk), acc) }(),
		)
	} else if pairp(alHead(stk)) {
		return xaAirRtSSyms(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), acc)
	} else {
		return xaAirRtSSyms(alTail(stk), acc)
	}
}

// Collects the symbols of the forms in stk that can carry an index-relevant value onto acc: subforms headed by
// slice/field loads yield loaded data, so neither their slice nor their index symbols count.
func xaAirRtSFlowSyms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if symbolp(alHead(stk)) {
		return xaAirRtSFlowSyms(
			alTail(stk),
			func() any { if ((alHead(stk) == nil) || alTruthy(xaAirRtInListP(alHead(stk), acc))) { return acc }; return alCons(alHead(stk), acc) }(),
		)
	} else if (pairp(alHead(stk)) &&
		alTruthy(xaAirRtInListP(
			alHead(alHead(stk)),
			[]any{
				alSym("at"),
				alSym("at-unchecked"),
				alSym("load-u16"),
				alSym("load-u32"),
				alSym("load-u64"),
				alSym("field-get"),
			},
		))) {
		return xaAirRtSFlowSyms(alTail(stk), acc)
	} else if pairp(alHead(stk)) {
		return xaAirRtSFlowSyms(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), acc)
	} else {
		return xaAirRtSFlowSyms(alTail(stk), acc)
	}
}

// Collects locals and slice lengths that can affect an index through a linear alias or a bounded ALU op.
func xaAirRtSValueSyms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		if symbolp(x) {
			return xaAirRtSValueSyms(
				alTail(stk),
				func() any { if ((x == nil) || alTruthy(xaAirRtInListP(x, acc))) { return acc }; return alCons(x, acc) }(),
			)
		} else if (alTruthy(xaAirRtSFormP(x, 2)) && alEq(alHead(x), alSym("len"))) {
			return xaAirRtSValueSyms(alCons(nth(1, x), alTail(stk)), acc)
		} else if (alTruthy(xaAirRtSFormP(x, 3)) &&
			alTruthy(xaAirRtInListP(
				alHead(x),
				[]any{
					alSym("+"),
					alSym("-"),
					alSym("*"),
					alSym("bit-and"),
					alSym("shr"),
					alSym("shl"),
					alSym("sar"),
				},
			))) {
			return xaAirRtSValueSyms(alCons(nth(1, x), alCons(nth(2, x), alTail(stk))), acc)
		} else if (alTruthy(xaAirRtSFormP(x, 4)) && alEq(alHead(x), alSym("if"))) {
			return xaAirRtSValueSyms(alCons(nth(2, x), alCons(nth(3, x), alTail(stk))), acc)
		} else {
			return xaAirRtSValueSyms(alTail(stk), acc)
		}
	}
}

// Adds the symbols of xs missing from rel; returns (changed . rel).
func xaAirRtSRelAdd(xs any, rel any, changed any) any {
	if (xs == nil) {
		return alCons(changed, rel)
	} else if alTruthy(xaAirRtInListP(alHead(xs), rel)) {
		return xaAirRtSRelAdd(alTail(xs), rel, changed)
	} else {
		return xaAirRtSRelAdd(alTail(xs), alCons(alHead(xs), rel), true)
	}
}

// Returns true if any symbol of xs is in rel.
func xaAirRtSRelAnyP(xs any, rel any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaAirRtInListP(alHead(xs), rel)) {
		return true
	} else {
		return xaAirRtSRelAnyP(alTail(xs), rel)
	}
}

// Relevance flows both ways across one assignment or binding of name x to e: a relevant x makes the symbols
// e may alias relevant, and a relevant one of them makes x relevant (x may alias it). Returns (changed . rel).
func xaAirRtSRelFlow(x any, e any, rel any, changed any) any {
	xs := xaAirRtSValueSyms([]any{e}, nil)
	if alTruthy(xaAirRtInListP(x, rel)) {
		return xaAirRtSRelAdd(xs, rel, changed)
	} else if alTruthy(xaAirRtSRelAnyP(xs, rel)) {
		return xaAirRtSRelAdd([]any{x}, rel, changed)
	} else {
		return alCons(changed, rel)
	}
}

// Applies the relevance flow rule to every (name i64 init) binding of a let/let* list.
func xaAirRtSRelBinds(bs any, rel any, changed any) any {
	if (!pairp(bs)) {
		return alCons(changed, rel)
	} else if (alTruthy(xaAirRtSFormP(alHead(bs), 3)) && symbolp(alHead(alHead(bs)))) {
		r := xaAirRtSRelFlow(alHead(alHead(bs)), nth(2, alHead(bs)), rel, changed)
		return xaAirRtSRelBinds(alTail(bs), alTail(r), alHead(r))
	} else {
		return xaAirRtSRelBinds(alTail(bs), rel, changed)
	}
}

// Returns `(list v)` if `while` form `f` has a constant-bound `(while (<|<= v HI) ... (set! v (+ v STEP)))` shape.
// local
func xaAirRtSConstLoopVar(f any) any {
	c := nth(1, f)
	body := alTail(alTail(f))
	if (alTruthy(xaAirRtSFormP(c, 3)) &&
		(alEq(alHead(c), alSym("<")) || alEq(alHead(c), alSym("<="))) &&
		symbolp(nth(1, c)) &&
		pairp(body) &&
		pairp(alTail(body)) &&
		alTruthy(func() any {
			hi := nth(2, c)
			return ((numberp(hi) && (!f64p(hi))) ||
				(pairp(hi) && (alEq(alHead(hi), alSym("sizeof")) || alEq(alHead(hi), alSym("offsetof")))))
		}())) {
		v := nth(1, c)
		last := alTail(xaAirRtSSplitLast(body, nil))
		if (alTruthy(xaAirRtSFormP(last, 3)) &&
			alEq(alHead(last), alSym("set!")) &&
			alEq(nth(1, last), v) &&
			alTruthy(xaAirRtSFormP(nth(2, last), 3)) &&
			alEq(alHead(nth(2, last)), alSym("+")) &&
			alEq(nth(1, nth(2, last)), v) &&
			numberp(nth(2, nth(2, last))) &&
			(!(f64p(nth(2, nth(2, last))))) &&
			(nth(2, nth(2, last)) >= 1)) {
			return []any{v}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// One relevance pass over a worklist of source forms: index operands of slice/field loads and stores are relevant;
// relevance flows both ways across assignments and bindings and to every symbol of a comparison that mentions a
// relevant one, plus counters of constant-bound loops eligible for unrolling. Returns (changed . rel).
func xaAirRtSRelPass(stk any, rel any, changed any) any {
	if (stk == nil) {
		return alCons(changed, rel)
	} else {
		f := alHead(stk)
		if (!(pairp(f) && alTruthy(xaAirProperListP(f)))) {
			return xaAirRtSRelPass(alTail(stk), rel, changed)
		} else {
			op := alHead(f)
			n := xaListLen(f)
			r := func() any {
				if (alTruthy(xaAirRtInListP(
						op,
						[]any{
							alSym("at"),
							alSym("load-u16"),
							alSym("load-u32"),
							alSym("load-u64"),
							alSym("put!"),
							alSym("put-u16!"),
							alSym("put-u32!"),
							alSym("put-u64!"),
							alSym("mmio-load-u8"),
							alSym("mmio-load-u16"),
							alSym("mmio-load-u32"),
							alSym("mmio-load-u64"),
							alSym("mmio-put-u8!"),
							alSym("mmio-put-u16!"),
							alSym("mmio-put-u32!"),
							alSym("mmio-put-u64!"),
							alSym("atomic-load-acq-u64"),
							alSym("atomic-store-rel-u64!"),
							alSym("atomic-cas-u64!"),
							alSym("atomic-xadd-u64!"),
						},
					)) &&
					(n >= 3)) {
					return xaAirRtSRelAdd(xaAirRtSSyms([]any{nth(2, f)}, nil), rel, changed)
				} else if ((alEq(op, alSym("field-get")) || alEq(op, alSym("field-put!"))) && (n >= 5)) {
					return xaAirRtSRelAdd(xaAirRtSSyms([]any{nth(4, f)}, nil), rel, changed)
				} else if (alEq(op, alSym("set!")) && (n == 3) && symbolp(nth(1, f))) {
					return xaAirRtSRelFlow(nth(1, f), nth(2, f), rel, changed)
				} else if ((alEq(op, alSym("let")) || alEq(op, alSym("let*"))) && (n >= 2)) {
					return xaAirRtSRelBinds(nth(1, f), rel, changed)
				} else if (alEq(op, alSym("while")) && (n >= 3)) {
					cv := xaAirRtSConstLoopVar(f)
					if (cv == nil) {
						return alCons(changed, rel)
					} else {
						return xaAirRtSRelAdd(cv, rel, changed)
					}
				} else if ((n == 3) &&
					alTruthy(xaAirRtInListP(
						op,
						[]any{
							alSym("<"),
							alSym("<="),
							alSym(">"),
							alSym(">="),
							alSym("="),
							alSym("!="),
							alSym("u<"),
							alSym("u<="),
							alSym("u>"),
							alSym("u>="),
						},
					))) {
					xs := xaAirRtSFlowSyms(alTail(f), nil)
					if alTruthy(xaAirRtSRelAnyP(xs, rel)) {
						return xaAirRtSRelAdd(xs, rel, changed)
					} else {
						return alCons(changed, rel)
					}
				} else {
					return alCons(changed, rel)
				}
			}()
			return xaAirRtSRelPass(
				xaAppendFast(func() any { if pairp(op) { return f }; return alTail(f) }(), alTail(stk)),
				alTail(r),
				alHead(r),
			)
		}
	}
}

// Repeats relevance passes over the body until no symbol is added.
func xaAirRtSRelFix(body any, rel any) any {
	r := xaAirRtSRelPass(body, rel, nil)
	if alTruthy(alHead(r)) {
		return xaAirRtSRelFix(body, alTail(r))
	} else {
		return alTail(r)
	}
}

// Map of locals that can matter to a bounds proof (by name, flow-insensitively), seeded with the slice
// parameter names so locals tied to a length count; facts about other locals are never recorded, which keeps
// the fact graph small and only ever loses precision.
func xaAirRtSRelevant(body any, seeds any) any {
	return xaAirRtSRelMap(xaAirRtSRelFix(body, seeds), map[any]any{})
}

// Symbols of the slice parameters in a typed parameter list (the relevance seeds).
func xaAirRtSSliceSyms(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else if (alTruthy(xaAirRtSFormP(alHead(ps), 2)) &&
		pairp(nth(1, alHead(ps))) &&
		symbolp(alHead(alHead(ps)))) {
		return xaAirRtSSliceSyms(alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaAirRtSSliceSyms(alTail(ps), acc)
	}
}

// Converts a symbol list into a name-string set.
func xaAirRtSRelMap(syms any, m any) any {
	if (syms == nil) {
		return m
	} else {
		return xaAirRtSRelMap(alTail(syms), xaSbPut(alStr(alHead(syms)), true, m))
	}
}

// Returns true if fact atom a may carry facts: zero, slice lengths, sar-scaled lengths, and relevant locals.
func xaAirRtSRelP(a any, env any) any {
	rel := xaSbGetVal("xa-s-rel", env)
	return alOr(
		(rel == nil),
		func() any {
			return alOr(
				alEqual(a, xaAirRtSZero()),
				func() any {
					return alOr(
						((alLen(a) >= 9) && alEqual(alSub(a, 0, 9), "xa-s-len-")),
						func() any {
							return alOr(
								((alLen(a) >= 9) && alEqual(alSub(a, 0, 9), "xa-s-sar-")),
								func() any {
									return xaSbHasP(a, rel)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Returns k when x is an integer literal usable as a bounds-fact constant (|k| < 2^31), else nil.
func xaAirRtSSmallLit(x any) any {
	if (numberp(x) && (!f64p(x)) && alTruthy(xaAirRtSSmallP(x))) {
		return x
	} else {
		return nil
	}
}

// Resolves a compile-time `(sizeof S)` or `(offsetof S f)` constant against env's struct-layout table, or nil.
func xaAirRtSConstForm(x any, env any) any {
	stbl := xaSbGetVal("xa-s-structs", env)
	if ((stbl == nil) || (!pairp(x))) {
		return nil
	} else if (alTruthy(xaAirRtSFormP(x, 2)) && alEq(alHead(x), alSym("sizeof")) && symbolp(nth(1, x))) {
		se := xaSbGet(alStr(nth(1, x)), stbl)
		if (se == nil) {
			return nil
		} else {
			return nth(0, alTail(se))
		}
	} else if (alTruthy(xaAirRtSFormP(x, 3)) &&
		alEq(alHead(x), alSym("offsetof")) &&
		symbolp(nth(1, x)) &&
		symbolp(nth(2, x))) {
		se := xaSbGet(alStr(nth(1, x)), stbl)
		if (se == nil) {
			return nil
		} else {
			fe := xaSbGet(alStr(nth(2, x)), nth(2, alTail(se)))
			if (fe == nil) {
				return nil
			} else {
				return nth(0, alTail(fe))
			}
		}
	} else {
		return nil
	}
}

// Returns k when x is an integer literal or struct sizeof/offsetof constant with |k| < 2^31, else nil.
func xaAirRtSSmallLitEnv(x any, env any) any {
	k := xaAirRtSSmallLit(x)
	if (!(k == nil)) {
		return k
	} else {
		ck := xaAirRtSConstForm(x, env)
		if ((!(ck == nil)) && alTruthy(xaAirRtSSmallP(ck))) {
			return ck
		} else {
			return nil
		}
	}
}

// Canonical fact atom name for `(sar (len s) k)` given shift k and slice length atom `len-nm`.
func xaAirRtSSarAtom(k any, lenNm any) any {
	return alCat("xa-s-sar-", alCat(alStr(k), alCat("-", lenNm)))
}

// Resolves the innermost term of a constant chain: an i64 local, `(len s)`, `(sar (len s) k)`, or a literal/const.
func xaAirRtSLinAtom(x any, env any) any {
	k := xaAirRtSSmallLitEnv(x, env)
	if (!(k == nil)) {
		return alCons(xaAirRtSZero(), k)
	} else if symbolp(x) {
		e := func() any { if (x == nil) { return nil }; return xaSbGet(alStr(x), env) }()
		if ((!(e == nil)) && alEq(alTail(e), alSym("i64"))) {
			return alCons(alStr(x), 0)
		} else {
			return nil
		}
	} else if (alTruthy(xaAirRtSFormP(x, 2)) && alEq(alHead(x), alSym("len")) && symbolp(nth(1, x))) {
		e := func() any { if (nth(1, x) == nil) { return nil }; return xaSbGet(alStr(nth(1, x)), env) }()
		if ((!(e == nil)) && pairp(alTail(e))) {
			return alCons(alStr(nth(1, alTail(e))), 0)
		} else {
			return nil
		}
	} else if (alTruthy(xaAirRtSFormP(x, 3)) &&
		alEq(alHead(x), alSym("sar")) &&
		alTruthy(xaAirRtSFormP(nth(1, x), 2)) &&
		alEq(alHead(nth(1, x)), alSym("len")) &&
		symbolp(nth(1, nth(1, x)))) {
		sh := xaAirRtSSmallLitEnv(nth(2, x), env)
		e := func() any { if (nth(1, nth(1, x)) == nil) { return nil }; return xaSbGet(alStr(nth(1, nth(1, x))), env) }()
		if ((!(sh == nil)) && (sh >= 1) && (sh <= 30) && (!(e == nil)) && pairp(alTail(e))) {
			return alCons(xaAirRtSSarAtom(sh, alStr(nth(1, alTail(e)))), 0)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Peels `(+ e k)`, `(+ k e)` and `(- e k)` layers off x, pushing each constant (outermost last) onto ks.
// Returns (innermost-term . constants innermost-first).
func xaAirRtSLinPeel(x any, env any, ks any) any {
	if (alTruthy(xaAirRtSFormP(x, 3)) && (alEq(alHead(x), alSym("+")) || alEq(alHead(x), alSym("-")))) {
		kr := xaAirRtSSmallLitEnv(nth(2, x), env)
		kl := func() any { if alEq(alHead(x), alSym("+")) { return xaAirRtSSmallLitEnv(nth(1, x), env) }; return nil }()
		if (!(kr == nil)) {
			return xaAirRtSLinPeel(
				nth(1, x),
				env,
				alCons(func() any { if alEq(alHead(x), alSym("+")) { return kr }; return (0 - kr) }(), ks),
			)
		} else if (!(kl == nil)) {
			return xaAirRtSLinPeel(nth(2, x), env, alCons(kl, ks))
		} else {
			return alCons(x, ks)
		}
	} else {
		return alCons(x, ks)
	}
}

// Adds the peeled constants innermost-first, requiring each partial sum atom + k to stay in i64 range.
func xaAirRtSLinSum(fs any, p any, k any, ks any) any {
	if (ks == nil) {
		return alCons(p, k)
	} else {
		k1 := (k + alHead(ks))
		if (alTruthy(xaAirRtSSmallP(k1)) && alTruthy(xaAirRtSRoomP(fs, p, k1))) {
			return xaAirRtSLinSum(fs, p, k1, alTail(ks))
		} else {
			return nil
		}
	}
}

// Returns (atom . k) when expression x equals atom + k without wrapping, or nil when x is not such a linear term.
func xaAirRtSLin(x any, env any, fs any) any {
	pk := xaAirRtSLinPeel(x, env, nil)
	base := xaAirRtSLinAtom(alHead(pk), env)
	if (base == nil) {
		return nil
	} else {
		return xaAirRtSLinSum(fs, alHead(base), alTail(base), alTail(pk))
	}
}

// Records lin(a) - lin(b) <= c when both sides are linear terms.
func xaAirRtSFactLin(fs any, la any, lb any, c any) any {
	if ((la == nil) || (lb == nil)) {
		return fs
	} else {
		return xaAirRtSFactAdd(fs, alHead(la), alHead(lb), ((c - alTail(la)) + alTail(lb)))
	}
}

// Linear term of x when its atom may carry facts (see xa-air-rt-s-rel-p), else nil.
func xaAirRtSRelLin(x any, env any, fs any) any {
	l := xaAirRtSLin(x, env, fs)
	if ((!(l == nil)) && alTruthy(xaAirRtSRelP(alHead(l), env))) {
		return l
	} else {
		return nil
	}
}

// Returns true if linear term l is provably >= 0.
func xaAirRtSNonnegP(fs any, l any) any {
	return alAnd(
		(!(l == nil)),
		func() any {
			return xaAirRtSProve(fs, xaAirRtSZero(), alHead(l), alTail(l))
		},
	)
}

// Adds the facts implied by comparison `(op a b)` evaluating to pol.
func xaAirRtSCmpFacts(op any, a any, b any, pol any, env any, fs any) any {
	if alEq(op, alSym(">")) {
		return xaAirRtSCmpFactsLin(alSym("<"), b, a, pol, env, fs)
	} else if alEq(op, alSym(">=")) {
		return xaAirRtSCmpFactsLin(alSym("<="), b, a, pol, env, fs)
	} else if alEq(op, alSym("u>")) {
		return xaAirRtSCmpFactsLin(alSym("u<"), b, a, pol, env, fs)
	} else if alEq(op, alSym("u>=")) {
		return xaAirRtSCmpFactsLin(alSym("u<="), b, a, pol, env, fs)
	} else {
		return xaAirRtSCmpFactsLin(op, a, b, pol, env, fs)
	}
}

// Adds the facts of a normalized comparison (op is <, <=, =, !=, u< or u<=) evaluating to pol.
func xaAirRtSCmpFactsLin(op any, a any, b any, pol any, env any, fs any) any {
	fa := xaAirRtSAfterRead(a, env, fs, fs)
	fs_2 := xaAirRtSAfterRead(b, env, fs, fa)
	la := xaAirRtSRelLin(a, env, fs_2)
	lb := xaAirRtSRelLin(b, env, fs_2)
	z := alCons(xaAirRtSZero(), 0)
	if alEq(op, alSym("<")) {
		if alTruthy(pol) {
			return xaAirRtSFactLin(fs_2, la, lb, -1)
		} else {
			return xaAirRtSFactLin(fs_2, lb, la, 0)
		}
	} else if alEq(op, alSym("<=")) {
		if alTruthy(pol) {
			return xaAirRtSFactLin(fs_2, la, lb, 0)
		} else {
			return xaAirRtSFactLin(fs_2, lb, la, -1)
		}
	} else if ((alEq(op, alSym("=")) && alTruthy(pol)) || (alEq(op, alSym("!=")) && (!alTruthy(pol)))) {
		return xaAirRtSFactLin(xaAirRtSFactLin(fs_2, la, lb, 0), lb, la, 0)
	} else if (alEq(op, alSym("u<")) || alEq(op, alSym("u<="))) {
		strict := func() any { if alEq(op, alSym("u<")) { return -1 }; return 0 }()
		if (alTruthy(pol) && alTruthy(xaAirRtSNonnegP(fs_2, lb))) {
			return xaAirRtSFactLin(xaAirRtSFactLin(fs_2, z, la, 0), la, lb, strict)
		} else if ((!alTruthy(pol)) && alTruthy(xaAirRtSNonnegP(fs_2, la))) {
			return xaAirRtSFactLin(xaAirRtSFactLin(fs_2, z, lb, 0), lb, la, (-1 - strict))
		} else {
			return fs_2
		}
	} else {
		return fs_2
	}
}

// Adds the facts implied by bool condition c evaluating to pol (and/or/not follow short-circuit order).
func xaAirRtSCondFacts(c any, pol any, env any, fs any) any {
	if (!(pairp(c) && alTruthy(xaAirProperListP(c)))) {
		return fs
	} else {
		op := alHead(c)
		n := xaListLen(c)
		if (alEq(op, alSym("not")) && (n == 2)) {
			return xaAirRtSCondFacts(nth(1, c), (!alTruthy(pol)), env, fs)
		} else if alEq(op, alSym("and")) {
			if alTruthy(pol) {
				return xaAirRtSConjFacts(alTail(c), true, env, fs)
			} else {
				return fs
			}
		} else if alEq(op, alSym("or")) {
			if alTruthy(pol) {
				return fs
			} else {
				return xaAirRtSConjFacts(alTail(c), nil, env, fs)
			}
		} else if ((n == 3) &&
			alTruthy(xaAirRtInListP(
				op,
				[]any{
					alSym("<"),
					alSym("<="),
					alSym(">"),
					alSym(">="),
					alSym("="),
					alSym("!="),
					alSym("u<"),
					alSym("u<="),
					alSym("u>"),
					alSym("u>="),
				},
			))) {
			return xaAirRtSCmpFacts(op, nth(1, c), nth(2, c), pol, env, fs)
		} else {
			return fs
		}
	}
}

// Adds the facts of every operand of an and (pol true) or or (pol false) in evaluation order.
func xaAirRtSConjFacts(cs any, pol any, env any, fs any) any {
	if (cs == nil) {
		return fs
	} else {
		return xaAirRtSConjFacts(alTail(cs), pol, env, xaAirRtSCondFacts(alHead(cs), pol, env, fs))
	}
}

// Facts after local x takes the value of an if-expression: the join of both arms under their conditions.
func xaAirRtSAssignIf(fs any, x any, e any, env any) any {
	return xaAirRtSJoin(
		xaAirRtSAssign(xaAirRtSCondFacts(nth(1, e), true, env, fs), x, nth(2, e), env),
		xaAirRtSAssign(xaAirRtSCondFacts(nth(1, e), nil, env, fs), x, nth(3, e), env),
	)
}

// Returns the absolute upper bound of a linear expression, if known against zero.
func xaAirRtSUpper(e any, env any, fs any) any {
	l := xaAirRtSLin(e, env, fs)
	hi := func() any { if (l == nil) { return nil }; return xaAirRtSBound(fs, alHead(l), xaAirRtSZero()) }()
	if (hi == nil) {
		return nil
	} else {
		return (hi + alTail(l))
	}
}

// A nonnegative AND operand bounds the result above and clears its sign bit.
func xaAirRtSMaskUpper(e any, env any, fs any) any {
	c := xaAirRtSConstForm(e, env)
	k := func() any { if numberp(e) { return e }; return c }()
	hi := func() any { if (k == nil) { return xaAirRtSUpper(e, env, fs) }; return k }()
	if ((!(hi == nil)) &&
		(hi >= 0) &&
		((!(k == nil)) || alTruthy(xaAirRtSNonnegP(fs, xaAirRtSLin(e, env, fs))))) {
		return hi
	} else {
		return nil
	}
}

// Bounds directly recognizable unsigned loads, logical shifts, and nonnegative linear expressions.
func xaAirRtSUpperAtom(e any, env any, fs any) any {
	span := xaAirRtSReadSpan(e, env)
	if (!(span == nil)) {
		w := nth(3, span)
		if (w < 8) {
			return (xaAirH2lPow2ValLoop((8 * w), 1) - 1)
		} else {
			return nil
		}
	} else if (alTruthy(xaAirRtSFormP(e, 3)) && alEq(alHead(e), alSym("shr"))) {
		k := nth(2, e)
		n := func() any { if numberp(k) { return alMod((alMod(k, 64) + 64), 64) }; return 0 }()
		if (n > 0) {
			return (xaAirH2lPow2ValLoop((64 - n), 1) - 1)
		} else {
			return nil
		}
	} else {
		return xaAirRtSMaskUpper(e, env, fs)
	}
}

// Combines two bounds, rejecting additions and multiplications that can wrap into the signed range.
func xaAirRtSUpperMerge(op any, a any, b any) any {
	if alEq(op, alSym("bit-and")) {
		if (a == nil) {
			return b
		} else if (b == nil) {
			return a
		} else if (a < b) {
			return a
		} else {
			return b
		}
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else {
		hi := func() any { if alEq(op, alSym("*")) { return (a * b) }; return (a + b) }()
		if (hi <= 9223372036854775807) {
			return hi
		} else {
			return nil
		}
	}
}

// Evaluates bounds in postorder using an explicit stack, keeping Stage-0 recursion tail-only.
func xaAirRtSUpperLoop(work any, vals any, env any, fs any) any {
	if (work == nil) {
		return alHead(vals)
	} else {
		op := alHead(alHead(work))
		rest := alTail(work)
		if alEq(op, alSym("expr")) {
			e := nth(1, alHead(work))
			bin := func() any { if alTruthy(xaAirRtSFormP(e, 3)) { return alHead(e) }; return nil }()
			if alTruthy(xaAirRtInListP(bin, []any{alSym("bit-and"), alSym("+"), alSym("*")})) {
				return xaAirRtSUpperLoop(
					alCons([]any{alSym("expr"), nth(1, e)}, alCons([]any{alSym("expr"), nth(2, e)}, alCons([]any{bin}, rest))),
					vals,
					env,
					fs,
				)
			} else if (alEq(bin, alSym("shl")) &&
				alTruthy(func() any {
					k0 := nth(2, e)
					k := func() any { if numberp(k0) { return k0 }; return xaAirRtSConstForm(k0, env) }()
					return (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 62))
				}())) {
				k0 := nth(2, e)
				k := func() any { if numberp(k0) { return k0 }; return xaAirRtSConstForm(k0, env) }()
				return xaAirRtSUpperLoop(
					alCons([]any{alSym("expr"), nth(1, e)}, alCons([]any{alSym("shl-k"), k}, rest)),
					vals,
					env,
					fs,
				)
			} else {
				return xaAirRtSUpperLoop(rest, alCons(xaAirRtSUpperAtom(e, env, fs), vals), env, fs)
			}
		} else if alEq(op, alSym("shl-k")) {
			a := alHead(vals)
			k := nth(1, alHead(work))
			hi := func() any { if (a == nil) { return nil }; return (a * xaAirH2lPow2ValLoop(k, 1)) }()
			return xaAirRtSUpperLoop(
				rest,
				alCons(func() any { if ((!(hi == nil)) && (hi <= 9223372036854775807)) { return hi }; return nil }(), alTail(vals)),
				env,
				fs,
			)
		} else {
			return xaAirRtSUpperLoop(
				rest,
				alCons(xaAirRtSUpperMerge(op, alHead(vals), nth(1, vals)), alTail(alTail(vals))),
				env,
				fs,
			)
		}
	}
}

// Returns an absolute upper bound for a nonnegative expression, or nil when it cannot be proved.
func xaAirRtSUnsignedUpper(e any, env any, fs any) any {
	return xaAirRtSUpperLoop([]any{[]any{alSym("expr"), e}}, nil, env, fs)
}

// Returns exponent k (1..30) when c == 2^k, or nil otherwise.
func xaAirRtSPow2Shift(c any) any {
	if (numberp(c) && (!f64p(c)) && (c >= 2) && (c <= 1073741824)) {
		k := xaAirOptU64Pow2Exp(c)
		if ((k >= 1) && (k <= 30)) {
			return k
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Recognizes a power-of-two scaled expression `(* base 2^k)`, `(* 2^k base)`, or `(shl base k)` for 1 <= k <= 30.
func xaAirRtSScaleExpr(e any, env any) any {
	if (!(alTruthy(xaAirRtSFormP(e, 3)))) {
		return nil
	} else {
		op := alHead(e)
		if alEq(op, alSym("shl")) {
			k := xaAirRtSSmallLitEnv(nth(2, e), env)
			if ((!(k == nil)) && (k >= 1) && (k <= 30)) {
				return alCons(nth(1, e), k)
			} else {
				return nil
			}
		} else if alEq(op, alSym("*")) {
			kr := xaAirRtSPow2Shift(xaAirRtSSmallLitEnv(nth(2, e), env))
			kl := xaAirRtSPow2Shift(xaAirRtSSmallLitEnv(nth(1, e), env))
			if (!(kr == nil)) {
				return alCons(nth(1, e), kr)
			} else if (!(kl == nil)) {
				return alCons(nth(2, e), kl)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Given linear term lb >= 0 and shift k (1..30), proves margin c*2^k when fs shows lb <= sar(len, k) - c (c >= 1).
// Since floor(len / 2^k) >= lb + c >= 1 and len <= INT64_MAX, lb * 2^k cannot wrap and satisfies 0 <= lb*2^k <= len - margin.
func xaAirRtSSarMargin(fs any, lb any, sarAtom any, k any) any {
	if (!(alTruthy(xaAirRtSNonnegP(fs, lb)))) {
		return nil
	} else {
		ub := xaAirRtSBound(fs, alHead(lb), sarAtom)
		if (ub == nil) {
			return nil
		} else {
			d := (ub + alTail(lb))
			if (d >= 0) {
				return nil
			} else {
				c := (0 - d)
				stride := xaAirH2lPow2ValLoop(k, 1)
				m := (c * stride)
				if alTruthy(xaAirRtSSmallP(m)) {
					return m
				} else {
					return stride
				}
			}
		}
	}
}

// Collects (len-name . margin) bounds implied by `e = base * 2^k` against every `xa-s-sar-k-<len>` atom in fs.
func xaAirRtSSarBoundsLoop(atoms any, pfx any, plen any, fs any, lb any, k any, acc any) any {
	if (atoms == nil) {
		return acc
	} else {
		a := alHead(atoms)
		if ((alLen(a) > plen) && alEqual(alSub(a, 0, plen), pfx)) {
			m := xaAirRtSSarMargin(fs, lb, a, k)
			return xaAirRtSSarBoundsLoop(
				alTail(atoms),
				pfx,
				plen,
				fs,
				lb,
				k,
				func() any { if (m == nil) { return acc }; return alCons(alCons(alSub(a, plen, alLen(a)), m), acc) }(),
			)
		} else {
			return xaAirRtSSarBoundsLoop(alTail(atoms), pfx, plen, fs, lb, k, acc)
		}
	}
}

// Adds proven `(0 <= x <= len - margin)` and `(len >= margin)` facts for every `(len . margin)` pair in bs.
func xaAirRtSSarAddBounds(fs any, x any, bs any) any {
	if (bs == nil) {
		return fs
	} else {
		lenNm := alHead(alHead(bs))
		m := alTail(alHead(bs))
		fs1 := xaAirRtSFactAdd(fs, xaAirRtSZero(), x, 0)
		fs2 := xaAirRtSFactAdd(fs1, x, lenNm, (0 - m))
		fs3 := xaAirRtSFactAdd(fs2, xaAirRtSZero(), lenNm, (0 - m))
		return xaAirRtSSarAddBounds(fs3, x, alTail(bs))
	}
}

// Derives slice-relative bounds when local x is assigned a power-of-two multiple of a `sar(len, k)`-bounded index.
func xaAirRtSSarBounds(fs any, e any, env any) any {
	sc := xaAirRtSScaleExpr(e, env)
	if (sc == nil) {
		return nil
	} else {
		lb := xaAirRtSLin(alHead(sc), env, fs)
		k := alTail(sc)
		pfx := alCat("xa-s-sar-", alCat(alStr(k), "-"))
		if alTruthy(xaAirRtSNonnegP(fs, lb)) {
			return xaAirRtSSarBoundsLoop(xaAirRtSAtoms(fs, nil), pfx, alLen(pfx), fs, lb, k, nil)
		} else {
			return nil
		}
	}
}

// Checks that every partial constant offset sum stays inside `[0, max-disp]`, preventing intermediate i64 wraparound.
func xaAirRtSDispSafeP(ks any, cur any, maxDisp any) any {
	if (ks == nil) {
		return true
	} else {
		s := (cur + alHead(ks))
		if ((s >= 0) && (s <= maxDisp)) {
			return xaAirRtSDispSafeP(alTail(ks), s, maxDisp)
		} else {
			return nil
		}
	}
}

// Proves direct scaled index `(* base 2^k) + disp` in bounds for slice length `n` and span `w` from `sar(len, k)` facts.
func xaAirRtSScaledInboundsP(idx any, n any, w any, env any, fs any) any {
	pk := xaAirRtSLinPeel(idx, env, nil)
	sc := xaAirRtSScaleExpr(alHead(pk), env)
	if (sc == nil) {
		return nil
	} else {
		lb := xaAirRtSLin(alHead(sc), env, fs)
		k := alTail(sc)
		sarAtom := xaAirRtSSarAtom(k, n)
		margin := func() any { if (lb == nil) { return nil }; return xaAirRtSSarMargin(fs, lb, sarAtom, k) }()
		return alAnd(
			(!(margin == nil)),
			func() any {
				return alAnd((margin >= w), func() any { return xaAirRtSDispSafeP(alTail(pk), 0, (margin - w)) })
			},
		)
	}
}

// Facts after local x takes the value of e: use linear relations first, then sar-scaled and nonnegative intervals.
func xaAirRtSAssign(fs any, x any, e any, env any) any {
	if (!(alTruthy(xaAirRtSRelP(x, env)))) {
		return xaAirRtSElim(fs, x)
	} else if (alTruthy(xaAirRtSFormP(e, 4)) && alEq(alHead(e), alSym("if"))) {
		return xaAirRtSAssignIf(fs, x, e, env)
	} else {
		l := xaAirRtSRelLin(e, env, fs)
		sbs := func() any { if (l == nil) { return xaAirRtSSarBounds(fs, e, env) }; return nil }()
		next := xaAirRtSSarAddBounds(xaAirRtSAssignLin(fs, x, l), x, sbs)
		hi := func() any { if (l == nil) { return xaAirRtSUnsignedUpper(e, env, fs) }; return nil }()
		if (hi == nil) {
			return next
		} else {
			return xaAirRtSFactAdd(xaAirRtSFactAdd(next, xaAirRtSZero(), x, 0), x, xaAirRtSZero(), hi)
		}
	}
}

// Facts after local x takes the value lin l = (atom . k) (or an unknown value when l is nil).
func xaAirRtSAssignLin(fs any, x any, l any) any {
	if (l == nil) {
		return xaAirRtSElim(fs, x)
	} else if alEqual(alHead(l), x) {
		return xaAirRtSShift(fs, x, alTail(l), nil)
	} else {
		fs1 := xaAirRtSElim(fs, x)
		return xaAirRtSFactAdd(xaAirRtSFactAdd(fs1, x, alHead(l), alTail(l)), alHead(l), x, (0 - alTail(l)))
	}
}

// Selects residual guards. A proven minimum length permits one unsigned index comparison for wide accesses.
func xaAirRtSCheckMode(idx any, sl any, w any, env any, fs any) any {
	l := xaAirRtSLin(idx, env, fs)
	n := alStr(nth(1, sl))
	lo := xaAirRtSNonnegP(fs, l)
	hi := alAnd(
		(!(l == nil)),
		func() any {
			return xaAirRtSProve(fs, alHead(l), n, (0 - (alTail(l) + w)))
		},
	)
	if ((alTruthy(lo) && alTruthy(hi)) || alTruthy(xaAirRtSScaledInboundsP(idx, n, w, env, fs))) {
		return alSym("none")
	} else if alTruthy(hi) {
		return alSym("neg")
	} else if ((w > 1) && alTruthy(xaAirRtSProve(fs, xaAirRtSZero(), n, (0 - w)))) {
		return alSym("range")
	} else if (alTruthy(lo) && (w > 1) && alTruthy(xaAirRtSSmallTopP(fs, l, w))) {
		return alSym("bounded")
	} else if alTruthy(lo) {
		return alSym("end")
	} else {
		return alSym("both")
	}
}

// True when linear term l has a derivable upper bound that keeps `l + w` far from i64 overflow, so the single
// guard `len < idx + w` is exact for a nonnegative index ("bounded" check mode).
func xaAirRtSSmallTopP(fs any, l any, w any) any {
	u := xaAirRtSBound(fs, alHead(l), xaAirRtSZero())
	return ((!(u == nil)) && ((u + (alTail(l) + w)) <= 4611686018427387904))
}

// Keeps the facts of cands that still follow from fs.
func xaAirRtSProvable(fs any, cands any, acc any) any {
	if (cands == nil) {
		return reverse(acc)
	} else {
		c := alHead(cands)
		return xaAirRtSProvable(
			fs,
			alTail(cands),
			func() any { if alTruthy(xaAirRtSProve(fs, nth(0, c), nth(1, c), nth(2, c))) { return alCons(c, acc) }; return acc }(),
		)
	}
}

// Adds candidate invariants relating assigned local x to every atom y the loop leaves unchanged.
func xaAirRtSCandsYs(ys any, x any, dfw any, dbw any, assigned any, acc any) any {
	if (ys == nil) {
		return acc
	} else {
		y := alHead(ys)
		ef := func() any { if ((dfw == nil) || alTruthy(xaAirRtInListP(y, assigned))) { return nil }; return xaSbGetVal(y, dfw) }()
		eb := func() any { if ((dbw == nil) || alTruthy(xaAirRtInListP(y, assigned))) { return nil }; return xaSbGetVal(y, dbw) }()
		acc1 := func() any { if (ef == nil) { return acc }; return xaAirRtSFactAdd(acc, y, x, ef) }()
		return xaAirRtSCandsYs(
			alTail(ys),
			x,
			dfw,
			dbw,
			assigned,
			func() any { if (eb == nil) { return acc1 }; return xaAirRtSFactAdd(acc1, x, y, eb) }(),
		)
	}
}

// Candidate loop invariants: every bound between an assigned local and an atom the loop leaves unchanged.
func xaAirRtSLoopCands(xs any, fs any, assigned any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		x := alHead(xs)
		return xaAirRtSLoopCands(
			alTail(xs),
			fs,
			assigned,
			xaAirRtSCandsYs(
				xaAirRtSAtoms(fs, nil),
				x,
				xaAirRtSDists(fs, x),
				xaAirRtSDists(xaAirRtSRev(fs, nil), x),
				assigned,
				acc,
			),
		)
	}
}

// Drops facts about names from the break-point fact sets recorded since old (they leave a let scope).
func xaAirRtSBrkElim(brk any, old any, names any, acc any) any {
	if (alEq(brk, old) || (!pairp(brk))) {
		return xaRevPrepend(acc, brk)
	} else {
		return xaAirRtSBrkElim(alTail(brk), old, names, alCons(xaAirRtSElimAll(alHead(brk), names), acc))
	}
}

// Typechecks and expands a typed Alien-S expression, enforcing that its inferred type equals want.
func xaAirRtSExpr(x any, want any, env any, fs any) any {
	typed := xaAirRtSExprType(x, env, fs)
	actual := alHead(typed)
	if alEq(actual, want) {
		return alTail(typed)
	} else {
		panic(alCat("Alien-S: expected ", alStr(want), ", got ", alStr(actual)))
	}
}

// Expands and/or operands in order, each under the facts its evaluation implies (and: earlier true, or: earlier false).
func xaAirRtSBoolArgs(xs any, pol any, env any, fs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		e := xaAirRtSExpr(alHead(xs), alSym("bool"), env, fs)
		return xaAirRtSBoolArgs(
			alTail(xs),
			pol,
			env,
			xaAirRtSCondFacts(alHead(xs), pol, env, fs),
			alCons(e, acc),
		)
	}
}

// Infers type ('i64 or 'bool) and expands a whitelisted typed Alien-S expression into routine-DSL form.
func xaAirRtSExprType(x any, env any, fs any) any {
	if (numberp(x) && (!f64p(x))) {
		if ((x < -9223372036854775808) || (x > 9223372036854775807)) {
			panic("Alien-S: i64 literal out of range")
		} else {
			return alCons(alSym("i64"), x)
		}
	} else if symbolp(x) {
		if alEq(xaAirRtSBinding(x, env), alSym("i64")) {
			return alCons(alSym("i64"), x)
		} else {
			panic("Alien-S: a slice isn't a scalar; use len or at")
		}
	} else if (pairp(x) && alTruthy(xaAirProperListP(x))) {
		op := alHead(x)
		if (alEq(op, alSym("len")) && alTruthy(xaAirRtSFormP(x, 2))) {
			return alCons(alSym("i64"), nth(1, xaAirRtSSlice(nth(1, x), env)))
		} else if (alEq(op, alSym("at")) && alTruthy(xaAirRtSFormP(x, 3))) {
			sl := xaAirRtSSlice(nth(1, x), env)
			idx := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
			mode := xaAirRtSCheckMode(nth(2, x), sl, 1, env, fs)
			return alCons(alSym("i64"), func() any { if alEq(mode, alSym("none")) { return xaAirRtSEmitElidedLoad(1, 0, sl, nth(2, x), idx, env, fs) }; return []any{alSym("xa-s-byte-at"), mode, alHead(sl), nth(1, sl), idx} }())
		} else if (alEq(op, alSym("at-unchecked")) && alTruthy(xaAirRtSFormP(x, 3))) {
			sl := xaAirRtSSlice(nth(1, x), env)
			idx := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
			return alCons(alSym("i64"), []any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alHead(sl), idx}})
		} else if (alEq(op, alSym("load-u64")) && alTruthy(xaAirRtSFormP(x, 3))) {
			sl := xaAirRtSSlice(nth(1, x), env)
			idx := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
			mode := xaAirRtSCheckMode(nth(2, x), sl, 8, env, fs)
			return alCons(alSym("i64"), func() any { if alEq(mode, alSym("none")) { return xaAirRtSEmitElidedLoad(8, 0, sl, nth(2, x), idx, env, fs) }; return []any{alSym("xa-s-load-u64"), mode, alHead(sl), nth(1, sl), idx} }())
		} else if ((alEq(op, alSym("load-u16")) || alEq(op, alSym("load-u32"))) && alTruthy(xaAirRtSFormP(x, 3))) {
			w := func() any { if alEq(op, alSym("load-u16")) { return 2 }; return 4 }()
			sl := xaAirRtSSlice(nth(1, x), env)
			idx := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
			mode := xaAirRtSCheckMode(nth(2, x), sl, w, env, fs)
			return alCons(alSym("i64"), func() any { if alEq(mode, alSym("none")) { return xaAirRtSEmitElidedLoad(w, 0, sl, nth(2, x), idx, env, fs) }; return []any{alSym("xa-s-load-w"), w, 0, mode, alHead(sl), nth(1, sl), idx} }())
		} else if (alTruthy(xaAirRtInListP(
				op,
				[]any{
					alSym("mmio-load-u8"),
					alSym("mmio-load-u16"),
					alSym("mmio-load-u32"),
					alSym("mmio-load-u64"),
				},
			)) &&
			alTruthy(xaAirRtSFormP(x, 3))) {
			return alCons(alSym("i64"), xaAirRtSMmioForm(x, env, fs, nil))
		} else if alTruthy(xaAirRtSIsaExprP(op)) {
			return alCons(alSym("i64"), xaAirRtSExpandIsaExpr(x, env, fs))
		} else if ((alEq(op, alSym("atomic-load-acq-u64")) && alTruthy(xaAirRtSFormP(x, 3))) ||
			(alEq(op, alSym("atomic-xadd-u64!")) && alTruthy(xaAirRtSFormP(x, 4))) ||
			(alEq(op, alSym("atomic-cas-u64!")) && alTruthy(xaAirRtSFormP(x, 5)))) {
			return alCons(alSym("i64"), xaAirRtSAtomicForm(x, env, fs))
		} else if (alEq(op, alSym("sizeof")) && alTruthy(xaAirRtSFormP(x, 2))) {
			return alCons(alSym("i64"), nth(0, xaAirRtSLookupStruct(nth(1, x), env)))
		} else if (alEq(op, alSym("offsetof")) && alTruthy(xaAirRtSFormP(x, 3))) {
			return alCons(alSym("i64"), nth(0, xaAirRtSLookupField(nth(1, x), nth(2, x), env)))
		} else if (alEq(op, alSym("field-get")) && alTruthy(xaAirRtSFormP(x, 5))) {
			fld := xaAirRtSLookupField(nth(1, x), nth(2, x), env)
			off := nth(0, fld)
			w := nth(1, fld)
			sl := xaAirRtSSlice(nth(3, x), env)
			idx := xaAirRtSExpr(nth(4, x), alSym("i64"), env, fs)
			mode := xaAirRtSCheckMode(nth(4, x), sl, (off + w), env, fs)
			return alCons(alSym("i64"), func() any { if alEq(mode, alSym("none")) { return xaAirRtSEmitElidedLoad(w, off, sl, nth(4, x), idx, env, fs) }; return []any{alSym("xa-s-load-w"), w, off, mode, alHead(sl), nth(1, sl), idx} }())
		} else if (alEq(op, alSym("call-leaf")) && (xaListLen(x) >= 2)) {
			return alCons(alSym("i64"), xaAirRtSExpandCallLeaf(nth(1, x), alTail(alTail(x)), env, fs))
		} else if (alTruthy(xaAirRtSUnopP(op)) && alTruthy(xaAirRtSFormP(x, 2))) {
			_isr := func() any { if (alEq(op, alSym("popcnt")) && alTruthy(xaSbGetVal("xa-s-isr", env))) { return func() any { panic("Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves") }() }; return true }()
			e := xaAirRtSExpr(nth(1, x), alSym("i64"), env, fs)
			return alCons(alSym("i64"), func() any { if alEq(op, alSym("bit-not")) { return []any{alSym("xor"), e, -1} }; return []any{op, e} }())
		} else if (alEq(op, alSym("if")) &&
			alTruthy(xaAirRtSFormP(x, 4)) &&
			(!(xaAirRtSBlIf(nth(1, x), nth(2, x), nth(3, x), env, fs) == nil))) {
			return alCons(alSym("i64"), xaAirRtSBlIf(nth(1, x), nth(2, x), nth(3, x), env, fs))
		} else if (alEq(op, alSym("if")) && alTruthy(xaAirRtSFormP(x, 4))) {
			c := xaAirRtSExpr(nth(1, x), alSym("bool"), env, fs)
			a := xaAirRtSExpr(nth(2, x), alSym("i64"), env, xaAirRtSCondFacts(nth(1, x), true, env, fs))
			b := xaAirRtSExpr(nth(3, x), alSym("i64"), env, xaAirRtSCondFacts(nth(1, x), nil, env, fs))
			return alCons(alSym("i64"), func() any {
				if ((!(xaSbGet("xa-s-fns", env) == nil)) &&
					alTruthy(xaAirRtSBlCondP(nth(1, x), env)) &&
					((alTruthy(xaAirRtSFormP(nth(2, x), 3)) &&
							alEq(alHead(nth(2, x)), alSym("-")) &&
							alEqual(nth(1, nth(2, x)), 0) &&
							symbolp(nth(3, x)) &&
							alEq(nth(2, nth(2, x)), nth(3, x))) ||
						(alTruthy(xaAirRtSFormP(nth(3, x), 3)) &&
							alEq(alHead(nth(3, x)), alSym("-")) &&
							alEqual(nth(1, nth(3, x)), 0) &&
							symbolp(nth(2, x)) &&
							alEq(nth(2, nth(3, x)), nth(2, x))))) {
					return []any{alSym("select"), c, a, b}
				} else {
					return xaAirRtSIfValue(c, a, b)
				}
			}())
		} else if ((alEq(op, alSym("and")) || alEq(op, alSym("or"))) && (xaListLen(x) >= 2)) {
			return alCons(alSym("bool"), alCons(op, xaAirRtSBoolArgs(alTail(x), alEq(op, alSym("and")), env, fs, nil)))
		} else if (alEq(op, alSym("not")) && alTruthy(xaAirRtSFormP(x, 2))) {
			return alCons(alSym("bool"), []any{alSym("not"), xaAirRtSExpr(nth(1, x), alSym("bool"), env, fs)})
		} else if (alTruthy(xaAirRtSFormP(x, 3)) && alTruthy(xaAirRtSBinopP(op))) {
			math := xaAirRtInListP(
				op,
				[]any{
					alSym("+"),
					alSym("-"),
					alSym("*"),
					alSym("umulh"),
					alSym("mulh"),
					alSym("bit-and"),
					alSym("bit-or"),
					alSym("bit-xor"),
				},
			)
			a := xaAirRtSExpr(nth(1, x), alSym("i64"), env, fs)
			b := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
			return alCons(func() any { if alTruthy(math) { return alSym("i64") }; return alSym("bool") }(), []any{xaAirRtSBinopTarget(op), a, b})
		} else if (alTruthy(xaAirRtSFormP(x, 3)) && alTruthy(xaAirRtSShiftP(op))) {
			a := xaAirRtSExpr(nth(1, x), alSym("i64"), env, fs)
			b := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
			return alCons(alSym("i64"), xaAirRtSShiftExpr(op, a, b))
		} else {
			panic("Alien-S: unsupported expression or wrong operand count")
		}
	} else {
		panic("Alien-S: expected an i64 expression")
	}
}

// Returns true if op is a whitelisted total 64-bit unary ALU operator.
func xaAirRtSUnopP(op any) any {
	return xaAirRtInListP(
		op,
		[]any{
			alSym("ctz"),
			alSym("clz"),
			alSym("popcnt"),
			alSym("popcnt-swar"),
			alSym("bswap64"),
			alSym("neg"),
			alSym("bit-not"),
		},
	)
}

// Returns true if op is a whitelisted binary arithmetic, bitwise, or signed/unsigned comparison operator.
func xaAirRtSBinopP(op any) any {
	return xaAirRtInListP(
		op,
		[]any{
			alSym("+"),
			alSym("-"),
			alSym("*"),
			alSym("umulh"),
			alSym("mulh"),
			alSym("bit-and"),
			alSym("bit-or"),
			alSym("bit-xor"),
			alSym("="),
			alSym("!="),
			alSym("<"),
			alSym("<="),
			alSym(">"),
			alSym(">="),
			alSym("u<"),
			alSym("u<="),
			alSym("u>"),
			alSym("u>="),
		},
	)
}

// Map a typed Alien-S binary operator symbol to the underlying routine-DSL operator.
func xaAirRtSBinopTarget(op any) any {
	if alEq(op, alSym("bit-and")) {
		return alSym("and")
	} else if alEq(op, alSym("bit-or")) {
		return alSym("or")
	} else if alEq(op, alSym("bit-xor")) {
		return alSym("xor")
	} else if alEq(op, alSym("=")) {
		return alSym("==")
	} else {
		return op
	}
}

// Return true if op is one of the 64-bit i64 shift operators (shl, shr, sar).
func xaAirRtSShiftP(op any) any {
	return xaAirRtInListP(op, []any{alSym("shl"), alSym("shr"), alSym("sar")})
}

// Fold constant left shifts to the signed i64 bit pattern; other shifts keep AIR's modulo-64 semantics.
func xaAirRtSShiftExpr(op any, a any, b any) any {
	n := func() any { if numberp(b) { return alMod((alMod(b, 64) + 64), 64) }; return b }()
	if (alEq(op, alSym("shl")) && numberp(a) && numberp(n)) {
		u := alMod((alMod((a * xaAirH2lPow2ValLoop(n, 1)), alBigInt("18446744073709551616")) + alBigInt("18446744073709551616")), alBigInt("18446744073709551616"))
		return xaAirOptI64Wrap(u)
	} else {
		return []any{op, a, n}
	}
}

// Materialize a single-bit mask from a boolean without branching. All other conditional arms stay lazy.
func xaAirRtSIfValue(c any, a any, b any) any {
	if (numberp(a) && numberp(b)) {
		flip := (a == 0)
		bit := func() any { if alTruthy(flip) { return b }; return a }()
		z := func() any { if alTruthy(flip) { return a }; return b }()
		k := xaAirOptU64Pow2Exp(xaAirOptU64Wrap(bit))
		if ((z == 0) && (bit == 1)) {
			return []any{
				alSym("zext"),
				alSym("i64"),
				func() any { if alTruthy(flip) { return []any{alSym("not"), c} }; return c }(),
			}
		} else if ((z == 0) && (k >= 0)) {
			return []any{
				alSym("shl"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					func() any { if alTruthy(flip) { return []any{alSym("not"), c} }; return c }(),
				},
				k,
			}
		} else {
			return []any{alSym("if"), c, a, b}
		}
	} else {
		return []any{alSym("if"), c, a, b}
	}
}

// Finds the tightest strictly smaller exact-equality local `root` in `fs` with `atom == root + d` (`d > 0`)
// such that `0 <= base-k + d <= max-off`; returns `(root . (+ base-k d))` or `(atom . base-k)`.
func xaAirRtSEqRoot(fs any, cur any, atom any, baseK any, maxOff any, env any, bestR any, bestD any) any {
	if (cur == nil) {
		if (bestR == nil) {
			return alCons(atom, baseK)
		} else {
			return alCons(bestR, (baseK + bestD))
		}
	} else {
		f := alHead(cur)
		a := nth(0, f)
		b := nth(1, f)
		d := nth(2, f)
		if (alEqual(a, atom) &&
			(!(alEqual(b, atom))) &&
			(d > bestD) &&
			alEq(xaSbGetVal(b, env), alSym("i64")) &&
			((baseK + d) >= 0) &&
			((baseK + d) <= maxOff) &&
			alTruthy(xaAirRtSDirectP(fs, b, atom, (0 - d)))) {
			return xaAirRtSEqRoot(fs, alTail(cur), atom, baseK, maxOff, env, b, d)
		} else {
			return xaAirRtSEqRoot(fs, alTail(cur), atom, baseK, maxOff, env, bestR, bestD)
		}
	}
}

// Splits a proven-in-bounds index expression into `('const . k)` or `(base-sym . off)` (with `0 <= off <= 65544 - w`),
// canonicalizing linear offsets and exact equality aliases so nearby accesses share one `l.ptr.add` base pointer.
func xaAirRtSSplitBaseOff(idxSrc any, extraOff any, w any, env any, fs any) any {
	l := xaAirRtSLin(idxSrc, env, fs)
	if (l == nil) {
		return nil
	} else {
		atom := alHead(l)
		k := (alTail(l) + extraOff)
		maxOff := (65544 - w)
		if alEqual(atom, xaAirRtSZero()) {
			if ((k >= 0) && ((k + w) <= 2147483647)) {
				return alCons(alSym("const"), k)
			} else {
				return nil
			}
		} else if alEq(xaSbGetVal(atom, env), alSym("i64")) {
			rr := xaAirRtSEqRoot(fs, fs, atom, k, maxOff, env, nil, 0)
			if ((alTail(rr) >= 0) && (alTail(rr) <= maxOff)) {
				return alCons(alSym(alHead(rr)), alTail(rr))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Maps byte width 1/2/4/8 to its Alien-S v2 memory type symbol (`i8`/`i16`/`i32`/`i64`).
func xaAirRtSMemSym(w any) any {
	if (w == 1) {
		return alSym("i8")
	} else if (w == 2) {
		return alSym("i16")
	} else if (w == 4) {
		return alSym("i32")
	} else {
		return alSym("i64")
	}
}

// Maximum unsigned value for sub-64-bit store widths 1/2/4, or -1 for u64.
func xaAirRtSVmax(w any) any {
	if (w == 1) {
		return 255
	} else if (w == 2) {
		return 65535
	} else if (w == 4) {
		return 4294967295
	} else {
		return -1
	}
}

// Single-node non-recursive check that expression `e` lies in `[0, vmax]` (literals, narrow reads, linear bounds).
func xaAirRtSValAtomInRangeP(e any, vmax any, env any, fs any) any {
	if (numberp(e) && (!f64p(e))) {
		return ((e >= 0) && (e <= vmax))
	} else if (!(xaAirRtSReadSpan(e, env) == nil)) {
		rw := nth(3, xaAirRtSReadSpan(e, env))
		return ((rw < 8) && ((xaAirH2lPow2ValLoop((8 * rw), 1) - 1) <= vmax))
	} else {
		l := xaAirRtSLin(e, env, fs)
		hi := func() any { if alTruthy(xaAirRtSNonnegP(fs, l)) { return xaAirRtSUpper(e, env, fs) }; return nil }()
		return ((!(hi == nil)) && (hi <= vmax))
	}
}

// Tail-recursive worklist proving every `(expr vmax fs)` obligation in `stk` lies in `[0, vmax]` (`vmax = 2^k - 1`).
func xaAirRtSValRangeLoop(stk any, env any, fuel any) any {
	if (stk == nil) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		it := alHead(stk)
		rest := alTail(stk)
		e := nth(0, it)
		vmax := nth(1, it)
		fs := nth(2, it)
		if (vmax < 0) {
			return nil
		} else if alTruthy(xaAirRtSValAtomInRangeP(e, vmax, env, fs)) {
			return xaAirRtSValRangeLoop(rest, env, alWrap((fuel - 1)))
		} else if (alTruthy(xaAirRtSFormP(e, 3)) && alEq(alHead(e), alSym("bit-and"))) {
			if (alTruthy(xaAirRtSValAtomInRangeP(nth(1, e), vmax, env, fs)) ||
				alTruthy(xaAirRtSValAtomInRangeP(nth(2, e), vmax, env, fs))) {
				return xaAirRtSValRangeLoop(rest, env, alWrap((fuel - 1)))
			} else {
				return xaAirRtSValRangeLoop(alCons([]any{nth(2, e), vmax, fs}, rest), env, alWrap((fuel - 1)))
			}
		} else if (alTruthy(xaAirRtSFormP(e, 3)) &&
			(alEq(alHead(e), alSym("bit-or")) || alEq(alHead(e), alSym("bit-xor")))) {
			return xaAirRtSValRangeLoop(
				alCons([]any{nth(1, e), vmax, fs}, alCons([]any{nth(2, e), vmax, fs}, rest)),
				env,
				alWrap((fuel - 1)),
			)
		} else if (alTruthy(xaAirRtSFormP(e, 3)) &&
			alEq(alHead(e), alSym("shr")) &&
			numberp(nth(2, e)) &&
			(!(f64p(nth(2, e))))) {
			n := alMod((alMod(nth(2, e), 64) + 64), 64)
			if ((n > 0) && ((xaAirH2lPow2ValLoop((64 - n), 1) - 1) <= vmax)) {
				return xaAirRtSValRangeLoop(rest, env, alWrap((fuel - 1)))
			} else if ((n > 0) && (n <= 30)) {
				hi := (((vmax + 1) * xaAirH2lPow2ValLoop(n, 1)) - 1)
				return xaAirRtSValRangeLoop(
					alCons([]any{
						nth(1, e),
						func() any { if (hi > 9223372036854775807) { return 9223372036854775807 }; return hi }(),
						fs,
					}, rest),
					env,
					alWrap((fuel - 1)),
				)
			} else {
				return nil
			}
		} else if (alTruthy(xaAirRtSFormP(e, 4)) && alEq(alHead(e), alSym("if"))) {
			return xaAirRtSValRangeLoop(
				alCons([]any{nth(2, e), vmax, xaAirRtSCondFacts(nth(1, e), true, env, fs)}, alCons([]any{nth(3, e), vmax, xaAirRtSCondFacts(nth(1, e), nil, env, fs)}, rest)),
				env,
				alWrap((fuel - 1)),
			)
		} else {
			return nil
		}
	}
}

// True when expression `e` is statically proven to lie in `[0, vmax]` (with `vmax = 2^k - 1`), eliding `l.ugt`.
func xaAirRtSValInRangeP(e any, vmax any, env any, fs any, fuel any) any {
	return xaAirRtSValRangeLoop([]any{[]any{e, vmax, fs}}, env, alWrap((fuel * 4)))
}

// Emits a proven-in-bounds slice load, sharing `ptr+` base pointers across offsets and direct displacements for constants.
func xaAirRtSEmitElidedLoad(w any, extraOff any, sl any, idxSrc any, idx any, env any, fs any) any {
	ptr := alHead(sl)
	slen := nth(1, sl)
	ms := xaAirRtSMemSym(w)
	sp := xaAirRtSSplitBaseOff(idxSrc, extraOff, w, env, fs)
	if ((!(sp == nil)) && alEq(alHead(sp), alSym("const"))) {
		ld := []any{alSym("load"), ms, ptr, alTail(sp)}
		if (w == 8) {
			return ld
		} else {
			return []any{alSym("zext"), alSym("i64"), ld}
		}
	} else if ((w == 8) && (extraOff == 0)) {
		return []any{alSym("load"), alSym("i64"), ptr, idx}
	} else if ((!(sp == nil)) && (alTail(sp) > 0)) {
		return []any{alSym("xa-s-load-w"), w, alTail(sp), alSym("none"), ptr, slen, alHead(sp)}
	} else if ((!(sp == nil)) && ((w == 2) || (w == 4))) {
		return []any{
			alSym("zext"),
			alSym("i64"),
			[]any{alSym("load"), ms, []any{alSym("ptr+"), ptr, alHead(sp)}, 0},
		}
	} else if (extraOff == 0) {
		if (w == 8) {
			return []any{alSym("load"), alSym("i64"), ptr, idx}
		} else if (w == 1) {
			return []any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), ptr, idx}}
		} else {
			return []any{alSym("xa-s-load-w"), w, 0, alSym("none"), ptr, slen, idx}
		}
	} else {
		return []any{alSym("xa-s-load-w"), w, extraOff, alSym("none"), ptr, slen, idx}
	}
}

// Emits a proven-in-bounds slice store, sharing `ptr+` base pointers and dropping `l.ugt` when value range is proven.
func xaAirRtSEmitElidedStore(w any, extraOff any, sl any, idxSrc any, idx any, valSrc any, val any, env any, fs any) any {
	ptr := alHead(sl)
	slen := nth(1, sl)
	ms := xaAirRtSMemSym(w)
	vmax := xaAirRtSVmax(w)
	litOk := ((vmax >= 0) && numberp(val) && (!f64p(val)) && (val >= 0) && (val <= vmax))
	valOk := alOr(
		(w == 8),
		func() any {
			return alOr(litOk, func() any { return xaAirRtSValInRangeP(valSrc, vmax, env, fs, 8) })
		},
	)
	sp := xaAirRtSSplitBaseOff(idxSrc, extraOff, w, env, fs)
	vform := func() any { if (w == 8) { return val }; return []any{alSym("trunc"), ms, val} }()
	if (alTruthy(valOk) && (!(sp == nil)) && alEq(alHead(sp), alSym("const"))) {
		return []any{alSym("store"), ms, ptr, alTail(sp), vform}
	} else if ((!(sp == nil)) && alEq(alHead(sp), alSym("const"))) {
		if (w == 1) {
			return []any{alSym("xa-s-byte-put"), alSym("none"), ptr, slen, alTail(sp), val}
		} else {
			return []any{alSym("xa-s-put-w"), w, 0, alSym("none"), ptr, slen, alTail(sp), val}
		}
	} else if (((w == 8) || alTruthy(litOk)) && (!(sp == nil)) && (alTail(sp) > 0)) {
		return []any{alSym("xa-s-put-w"), w, alTail(sp), alSym("none"), ptr, slen, alHead(sp), val}
	} else if (alTruthy(valOk) && (!(sp == nil)) && ((alTail(sp) > 0) || (w == 2) || (w == 4))) {
		return []any{alSym("store"), ms, []any{alSym("ptr+"), ptr, alHead(sp)}, alTail(sp), vform}
	} else if (alTruthy(valOk) && (extraOff == 0) && ((w == 1) || (w == 8))) {
		return []any{alSym("store"), ms, ptr, idx, vform}
	} else if ((!(sp == nil)) && (alTail(sp) > 0)) {
		return []any{alSym("xa-s-put-w"), w, alTail(sp), alSym("none"), ptr, slen, alHead(sp), val}
	} else if ((w == 1) && (extraOff == 0)) {
		return []any{alSym("xa-s-byte-put"), alSym("none"), ptr, slen, idx, val}
	} else {
		return []any{alSym("xa-s-put-w"), w, extraOff, alSym("none"), ptr, slen, idx, val}
	}
}

// Records proven natural base alignment (`2`, `4`, or `8` bytes) for slice `sl` only when `idx` is an integer literal
// divisible by `w` (`idx mod w == 0`, so `(base | idx) & (w-1) == 0` / `(base + idx) & (w-1) == 0` strictly implies `base mod w == 0`).
func xaAirRtSAddMmioAlign(sl any, idx any, w any, fs any) any {
	if ((w >= 2) && numberp(idx) && (!f64p(idx)) && (alMod(idx, w) == 0)) {
		n := alStr(nth(1, sl))
		z := xaAirRtSZero()
		fs1 := xaAirRtSFactAdd(fs, alCat("xa-s-al2-", n), z, 0)
		fs2 := func() any { if (w >= 4) { return xaAirRtSFactAdd(fs1, alCat("xa-s-al4-", n), z, 0) }; return fs1 }()
		if (w == 8) {
			return xaAirRtSFactAdd(fs2, alCat("xa-s-al8-", n), z, 0)
		} else {
			return fs2
		}
	} else {
		return fs
	}
}

// True when `fs` already proves slice `sl` is naturally `w`-byte aligned and `idx` is an aligned constant offset.
func xaAirRtSMmioAlignedP(sl any, idx any, w any, fs any) any {
	return alOr(
		(w == 1),
		func() any {
			return alAnd(
				numberp(idx),
				func() any {
					return alAnd(
						(!f64p(idx)),
						func() any {
							return alAnd(
								(alMod(idx, w) == 0),
								func() any {
									return xaAirRtSDirectP(
										fs,
										alCat(func() any {
											if (w == 8) {
												return "xa-s-al8-"
											} else if (w == 4) {
												return "xa-s-al4-"
											} else {
												return "xa-s-al2-"
											}
										}(), alStr(nth(1, sl))),
										xaAirRtSZero(),
										0,
									)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Describes a checked read as (slice index span width), or nil for a different expression.
func xaAirRtSReadSpan(e any, env any) any {
	if (!pairp(e)) {
		return nil
	} else if alTruthy(xaAirRtSFormP(e, 3)) {
		op := alHead(e)
		if alEq(op, alSym("at")) {
			return []any{nth(1, e), nth(2, e), 1, 1}
		} else if alEq(op, alSym("load-u16")) {
			return []any{nth(1, e), nth(2, e), 2, 2}
		} else if alEq(op, alSym("load-u32")) {
			return []any{nth(1, e), nth(2, e), 4, 4}
		} else if alEq(op, alSym("load-u64")) {
			return []any{nth(1, e), nth(2, e), 8, 8}
		} else if alEq(op, alSym("mmio-load-u8")) {
			return []any{nth(1, e), nth(2, e), 1, 1}
		} else if alEq(op, alSym("mmio-load-u16")) {
			return []any{nth(1, e), nth(2, e), 2, 2}
		} else if alEq(op, alSym("mmio-load-u32")) {
			return []any{nth(1, e), nth(2, e), 4, 4}
		} else if alEq(op, alSym("mmio-load-u64")) {
			return []any{nth(1, e), nth(2, e), 8, 8}
		} else if alEq(op, alSym("atomic-load-acq-u64")) {
			return []any{nth(1, e), nth(2, e), 8, 8}
		} else {
			return nil
		}
	} else if (alEq(alHead(e), alSym("atomic-xadd-u64!")) && alTruthy(xaAirRtSFormP(e, 4))) {
		return []any{nth(1, e), nth(2, e), 8, 8}
	} else if (alEq(alHead(e), alSym("atomic-cas-u64!")) && alTruthy(xaAirRtSFormP(e, 5))) {
		return []any{nth(1, e), nth(2, e), 8, 8}
	} else if (alEq(alHead(e), alSym("field-get")) && alTruthy(xaAirRtSFormP(e, 5))) {
		fld := xaAirRtSLookupField(nth(1, e), nth(2, e), env)
		return []any{nth(3, e), nth(4, e), (nth(0, fld) + nth(1, fld)), nth(1, fld)}
	} else {
		return nil
	}
}

// Learns the minimum length and index bounds on the continuation of a checked access.
// Linearization uses entry facts; the caller ensures neither operand is shadowed in fs.
func xaAirRtSAfterAccess(sl any, index any, span any, env any, entry any, fs any) any {
	n := alStr(nth(1, sl))
	z := xaAirRtSZero()
	idx := xaAirRtSRelLin(index, env, entry)
	next := xaAirRtSFactAdd(fs, z, n, (0 - span))
	if (idx == nil) {
		return next
	} else {
		return xaAirRtSFactAdd(
			xaAirRtSFactAdd(next, z, alHead(idx), alTail(idx)),
			alHead(idx),
			n,
			(0 - (alTail(idx) + span)),
		)
	}
}

// Worklist walk learning bounds and MMIO alignment from strictly evaluated checked reads (never into if/and/or).
func xaAirRtSAfterReadLoop(stk any, env any, entry any, fs any) any {
	if (stk == nil) {
		return fs
	} else {
		e := alHead(stk)
		rest := alTail(stk)
		span := xaAirRtSReadSpan(e, env)
		if (!(span == nil)) {
			sl := xaAirRtSSlice(alHead(span), env)
			op := alHead(e)
			fs1 := xaAirRtSAfterAccess(sl, nth(1, span), nth(2, span), env, entry, fs)
			fs2 := func() any {
				if alEq(op, alSym("mmio-load-u16")) {
					return xaAirRtSAddMmioAlign(sl, nth(1, span), 2, fs1)
				} else if alEq(op, alSym("mmio-load-u32")) {
					return xaAirRtSAddMmioAlign(sl, nth(1, span), 4, fs1)
				} else if (alEq(op, alSym("mmio-load-u64")) ||
					alEq(op, alSym("atomic-load-acq-u64")) ||
					alEq(op, alSym("atomic-xadd-u64!")) ||
					alEq(op, alSym("atomic-cas-u64!"))) {
					return xaAirRtSAddMmioAlign(sl, nth(1, span), 8, fs1)
				} else {
					return fs1
				}
			}()
			return xaAirRtSAfterReadLoop(alCons(nth(1, span), rest), env, entry, fs2)
		} else if (pairp(e) && alTruthy(xaAirProperListP(e))) {
			op := alHead(e)
			n := xaListLen(e)
			if ((n == 2) && alTruthy(xaAirRtSUnopP(op))) {
				return xaAirRtSAfterReadLoop(alCons(nth(1, e), rest), env, entry, fs)
			} else if ((n == 3) && (alTruthy(xaAirRtSBinopP(op)) || alTruthy(xaAirRtSShiftP(op)))) {
				return xaAirRtSAfterReadLoop(alCons(nth(1, e), alCons(nth(2, e), rest)), env, entry, fs)
			} else {
				return xaAirRtSAfterReadLoop(rest, env, entry, fs)
			}
		} else {
			return xaAirRtSAfterReadLoop(rest, env, entry, fs)
		}
	}
}

// Learn from strictly evaluated checked reads (and MMIO alignment), never from unchecked or conditional subexpressions.
func xaAirRtSAfterRead(e any, env any, entry any, fs any) any {
	return xaAirRtSAfterReadLoop([]any{e}, env, entry, fs)
}

// Expands sequential let* scalar bindings left-to-right, returning (bindings env facts names).
func xaAirRtSBindings(bs any, env any, fs any, acc any, names any) any {
	if (bs == nil) {
		return []any{reverse(acc), env, fs, names}
	} else {
		b := alHead(bs)
		valid := func() any { if (alTruthy(xaAirRtSFormP(b, 3)) && alEq(nth(1, b), alSym("i64"))) { return true }; return func() any { panic("Alien-S: expected (name i64 initializer)") }() }()
		nm := xaAirRtSName(alHead(b))
		e := nth(2, b)
		init := xaAirRtSExpr(e, alSym("i64"), env, fs)
		return xaAirRtSBindings(
			alTail(bs),
			xaSbPut(nm, alSym("i64"), env),
			xaAirRtSAssign(xaAirRtSAfterRead(e, env, fs, fs), nm, e, env),
			alCons([]any{alHead(b), alSym("i64"), init}, acc),
			alCons(nm, names),
		)
	}
}

// Expand parallel let bindings in outer-env, rejecting duplicate names in the same binding list.
// Initializers expand under the entry facts fs0 (they read the outer scope); fs accumulates the bindings.
// Returns (bindings body-env facts names); an initializer naming an earlier sibling records no facts.
func xaAirRtSLetBindings(bs any, outerEnv any, bodyEnv any, fs0 any, fs any, seen any, acc any, syms any) any {
	if (bs == nil) {
		return []any{reverse(acc), bodyEnv, fs, xaAirRtSSymNames(syms, nil)}
	} else {
		b := alHead(bs)
		valid := func() any { if (alTruthy(xaAirRtSFormP(b, 3)) && alEq(nth(1, b), alSym("i64"))) { return true }; return func() any { panic("Alien-S: expected (name i64 initializer)") }() }()
		nm := xaAirRtSName(alHead(b))
		dup := func() any { if (xaSbGet(nm, seen) == nil) { return true }; return func() any { panic(alCat("Alien-S: duplicate let binding ", nm)) }() }()
		e := nth(2, b)
		init := xaAirRtSExpr(e, alSym("i64"), outerEnv, fs0)
		fs1 := func() any { if alTruthy(xaAirRtSMentionsP([]any{e}, syms)) { return xaAirRtSElim(fs, nm) }; return xaAirRtSAssign(xaAirRtSAfterRead(e, outerEnv, fs0, fs), nm, e, outerEnv) }()
		return xaAirRtSLetBindings(
			alTail(bs),
			outerEnv,
			xaSbPut(nm, alSym("i64"), bodyEnv),
			fs0,
			fs1,
			xaSbPut(nm, true, seen),
			alCons([]any{alHead(b), alSym("i64"), init}, acc),
			alCons(alHead(b), syms),
		)
	}
}

// Converts bound symbols to their name strings.
func xaAirRtSSymNames(syms any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		return xaAirRtSSymNames(alTail(syms), alCons(alStr(alHead(syms)), acc))
	}
}

// Expands statements in order, threading facts; returns (stmts facts exits brk).
// After a statement that never falls through, the rest is unreachable and keeps the earlier facts.
func xaAirRtSStmts(xs any, env any, fs any, brk any, acc any, exits any) any {
	if (xs == nil) {
		return []any{reverse(acc), fs, exits, brk}
	} else {
		ys := xaAirRtSBlRetPair(xs, env)
		r := xaAirRtSStmt(alHead(ys), env, fs, brk)
		return xaAirRtSStmts(
			alTail(ys),
			env,
			func() any { if alTruthy(nth(2, r)) { return fs }; return nth(1, r) }(),
			nth(3, r),
			alCons(nth(0, r), acc),
			alOr(exits, func() any { return nth(2, r) }),
		)
	}
}

// Expands a let/let* body and leaves its scope: facts about the bound names are forgotten (also at breaks inside).
func xaAirRtSScope(head any, b any, body any, brk any) any {
	r := xaAirRtSStmts(body, nth(1, b), nth(2, b), brk, nil, nil)
	names := nth(3, b)
	return []any{
		alCons(head, alCons(nth(0, b), nth(0, r))),
		xaAirRtSElimAll(nth(1, r), names),
		nth(2, r),
		xaAirRtSBrkElim(nth(3, r), brk, names, nil),
	}
}

// Expands one if arm as a single statement, returning (stmt facts exits brk) like xa-air-rt-s-stmt.
func xaAirRtSArm(x any, env any, fs any, brk any) any {
	r := xaAirRtSStmts([]any{x}, env, fs, brk, nil, nil)
	return []any{alHead(nth(0, r)), nth(1, r), nth(2, r), nth(3, r)}
}

// Returns `(i-sym k bound-form bound-atom)` when `c` is `(<=|< (+ i K) bound)` (or `(+ K i)`) with `1 <= K <= 4096`
// and loop-invariant `i64` `bound` (local symbol or `(len s)`), else `nil`.
// local
func xaAirRtSMatchAddCmp(c any, env any, assigned any) any {
	if (!(alTruthy(xaAirRtSFormP(c, 3)) &&
		(alEq(alHead(c), alSym("<=")) || alEq(alHead(c), alSym("<"))) &&
		alTruthy(xaAirRtSFormP(nth(1, c), 3)) &&
		alEq(alHead(nth(1, c)), alSym("+")))) {
		return nil
	} else {
		lhs := nth(1, c)
		rhs := nth(2, c)
		a := nth(1, lhs)
		b := nth(2, lhs)
		ik := func() any {
			if (symbolp(a) &&
				alEq(xaAirRtSBinding(a, env), alSym("i64")) &&
				numberp(b) &&
				(!f64p(b)) &&
				(b >= 1) &&
				(b <= 4096)) {
				return alCons(a, b)
			} else if (symbolp(b) &&
				alEq(xaAirRtSBinding(b, env), alSym("i64")) &&
				numberp(a) &&
				(!f64p(a)) &&
				(a >= 1) &&
				(a <= 4096)) {
				return alCons(b, a)
			} else {
				return nil
			}
		}()
		if (ik == nil) {
			return nil
		} else {
			bat := func() any {
				if (symbolp(rhs) &&
					alEq(xaAirRtSBinding(rhs, env), alSym("i64")) &&
					(!(alTruthy(xaAirRtInListP(alStr(rhs), assigned))))) {
					return alStr(rhs)
				} else if (alTruthy(xaAirRtSFormP(rhs, 2)) && alEq(alHead(rhs), alSym("len")) && symbolp(nth(1, rhs))) {
					e := xaSbGet(alStr(nth(1, rhs)), env)
					if ((!(e == nil)) && pairp(alTail(e))) {
						return alStr(nth(1, alTail(e)))
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			if (bat == nil) {
				return nil
			} else {
				return []any{alHead(ik), alTail(ik), rhs, bat}
			}
		}
	}
}

// Rewrites `(<=|< (+ i K) bound)` to `(<=|< i (- bound K))` when `fs` proves neither `i + K` nor `bound - K` wraps.
// local
func xaAirRtSRewriteAddCmp(c any, env any, fs any, assigned any) any {
	m := xaAirRtSMatchAddCmp(c, env, assigned)
	if ((!(m == nil)) &&
		alTruthy(xaAirRtSRoomP(fs, alStr(nth(0, m)), nth(1, m))) &&
		alTruthy(xaAirRtSRoomP(fs, nth(3, m), (0 - nth(1, m))))) {
		return []any{alHead(c), nth(0, m), []any{alSym("-"), nth(2, m), nth(1, m)}}
	} else {
		return c
	}
}

// Expands a while loop: candidate invariants that fail at the end of the body are dropped and the body re-expanded.
func xaAirRtSWhileFix(x any, env any, base any, cands any, brk any, assigned any) any {
	head := xaAirRtSFactAddAll(base, cands)
	c0 := xaAirRtSRewriteAddCmp(xaAirRtSFoldAnd(nth(1, x), env, head), env, head, assigned)
	c := xaAirRtSExpr(c0, alSym("bool"), env, head)
	r := xaAirRtSStmts(
		alTail(alTail(x)),
		env,
		xaAirRtSCondFacts(nth(1, x), true, env, head),
		nil,
		nil,
		nil,
	)
	kept := func() any { if alTruthy(nth(2, r)) { return cands }; return xaAirRtSProvable(nth(1, r), cands, nil) }()
	if (xaListLen(kept) < xaListLen(cands)) {
		return xaAirRtSWhileFix(x, env, base, kept, brk, assigned)
	} else {
		return []any{
			alCons(alSym("while"), alCons(c, nth(0, r))),
			xaAirRtSJoinAll(nth(3, r), xaAirRtSCondFacts(nth(1, x), nil, env, head)),
			nil,
			brk,
		}
	}
}

// Expands a checked aligned 64-bit atomic slice op (`atomic-load-acq-u64`, `atomic-store-rel-u64!`,
// `atomic-cas-u64!`, `atomic-xadd-u64!`), reusing BCE bounds mode and proven 8-byte alignment facts from `fs`.
func xaAirRtSAtomicForm(x any, env any, fs any) any {
	op := alHead(x)
	isLd := alEq(op, alSym("atomic-load-acq-u64"))
	sl := func() any { if alTruthy(isLd) { return xaAirRtSSlice(nth(1, x), env) }; return xaAirRtSMutSlice(nth(1, x), env) }()
	mode := xaAirRtSCheckMode(nth(2, x), sl, 8, env, fs)
	idx := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
	alP := xaAirRtSMmioAlignedP(sl, idx, 8, fs)
	tag := alCons(alP, mode)
	baseArgs := []any{tag, alHead(sl), nth(1, sl), nth(3, sl), idx}
	if alTruthy(isLd) {
		if (alTruthy(alP) && alEq(mode, alSym("none"))) {
			return []any{alSym("load-acq"), alSym("i64"), alHead(sl), idx}
		} else {
			return alCons(alSym("xa-s-atomic-load"), baseArgs)
		}
	} else if alEq(op, alSym("atomic-store-rel-u64!")) {
		val := xaAirRtSExpr(nth(3, x), alSym("i64"), env, fs)
		if (alTruthy(alP) && alEq(mode, alSym("none"))) {
			return []any{alSym("store-rel"), alSym("i64"), alHead(sl), idx, val}
		} else {
			return alCons(alSym("xa-s-atomic-store"), append(baseArgs, []any{val}))
		}
	} else if alEq(op, alSym("atomic-xadd-u64!")) {
		delta := xaAirRtSExpr(nth(3, x), alSym("i64"), env, fs)
		if (alTruthy(alP) && alEq(mode, alSym("none"))) {
			return []any{alSym("xadd"), alSym("i64"), alHead(sl), idx, delta}
		} else {
			return alCons(alSym("xa-s-atomic-xadd"), append(baseArgs, []any{delta}))
		}
	} else {
		exp := xaAirRtSExpr(nth(3, x), alSym("i64"), env, fs)
		des := xaAirRtSExpr(nth(4, x), alSym("i64"), env, fs)
		return alCons(alSym("xa-s-atomic-cas"), append(baseArgs, []any{exp, des}))
	}
}

// Keeps the slice's raw ABI base for alignment and selects residual bounds mode from `fs`.
// Emits a direct volatile load when bounds and natural base+offset alignment are already proven in `fs`.
func xaAirRtSMmioForm(x any, env any, fs any, writeP any) any {
	op := alHead(x)
	w := func() any {
		if (alEq(op, alSym("mmio-load-u8")) || alEq(op, alSym("mmio-put-u8!"))) {
			return 1
		} else if (alEq(op, alSym("mmio-load-u16")) || alEq(op, alSym("mmio-put-u16!"))) {
			return 2
		} else if (alEq(op, alSym("mmio-load-u32")) || alEq(op, alSym("mmio-put-u32!"))) {
			return 4
		} else {
			return 8
		}
	}()
	sl := func() any { if alTruthy(writeP) { return xaAirRtSMutSlice(nth(1, x), env) }; return xaAirRtSSlice(nth(1, x), env) }()
	mode := xaAirRtSCheckMode(nth(2, x), sl, w, env, fs)
	idx := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
	args := []any{alCons(w, mode), alHead(sl), nth(1, sl), nth(3, sl), idx}
	if alTruthy(writeP) {
		return alCons(alSym("xa-s-mmio-put"), append(args, []any{xaAirRtSExpr(nth(3, x), alSym("i64"), env, fs)}))
	} else if (alEq(mode, alSym("none")) && alTruthy(xaAirRtSMmioAlignedP(sl, idx, w, fs))) {
		if (w == 8) {
			return []any{alSym("load-vol"), alSym("i64"), alHead(sl), idx}
		} else {
			return []any{alSym("zext"), alSym("i64"), []any{alSym("load-vol"), xaAirRtSMemSym(w), alHead(sl), idx}}
		}
	} else {
		return alCons(alSym("xa-s-mmio-load"), args)
	}
}

// Typechecks and expands one statement; returns (stmt facts exits brk), where brk lists break-point facts
// of the innermost while (or is 'none outside loops) and exits is true when control never falls through.
func xaAirRtSStmt(x any, env any, fs any, brk any) any {
	if (!(pairp(x) && alTruthy(xaAirProperListP(x)))) {
		panic("Alien-S: expected a statement")
	} else {
		op := alHead(x)
		n := xaListLen(x)
		if (alEq(op, alSym("return")) && (n == 2)) {
			return []any{[]any{alSym("ret"), xaAirRtSExpr(nth(1, x), alSym("i64"), env, fs)}, fs, true, brk}
		} else if (alEq(op, alSym("set!")) && (n == 3)) {
			v := nth(1, x)
			if alEq(xaAirRtSBinding(v, env), alSym("i64")) {
				return []any{
					[]any{alSym("set!"), v, xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)},
					xaAirRtSAssign(xaAirRtSAfterRead(nth(2, x), env, fs, fs), alStr(v), nth(2, x), env),
					nil,
					brk,
				}
			} else {
				panic("Alien-S: slice parameters cannot be assigned")
			}
		} else if (alEq(op, alSym("put!")) && (n == 4)) {
			sl := xaAirRtSMutSlice(nth(1, x), env)
			idx := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
			fs1 := xaAirRtSAfterRead(nth(2, x), env, fs, fs)
			val := xaAirRtSExpr(nth(3, x), alSym("i64"), env, fs1)
			fs2 := xaAirRtSAfterRead(nth(3, x), env, fs1, fs1)
			mode := xaAirRtSCheckMode(nth(2, x), sl, 1, env, fs1)
			return []any{
				func() any { if alEq(mode, alSym("none")) { return xaAirRtSEmitElidedStore(1, 0, sl, nth(2, x), idx, nth(3, x), val, env, fs1) }; return []any{alSym("xa-s-byte-put"), mode, alHead(sl), nth(1, sl), idx, val} }(),
				xaAirRtSAfterAccess(sl, nth(2, x), 1, env, fs2, fs2),
				nil,
				brk,
			}
		} else if ((alEq(op, alSym("put-u16!")) || alEq(op, alSym("put-u32!")) || alEq(op, alSym("put-u64!"))) &&
			(n == 4)) {
			w := func() any {
				if alEq(op, alSym("put-u16!")) {
					return 2
				} else if alEq(op, alSym("put-u32!")) {
					return 4
				} else {
					return 8
				}
			}()
			sl := xaAirRtSMutSlice(nth(1, x), env)
			idx := xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs)
			fs1 := xaAirRtSAfterRead(nth(2, x), env, fs, fs)
			val := xaAirRtSExpr(nth(3, x), alSym("i64"), env, fs1)
			fs2 := xaAirRtSAfterRead(nth(3, x), env, fs1, fs1)
			mode := xaAirRtSCheckMode(nth(2, x), sl, w, env, fs1)
			return []any{
				func() any { if alEq(mode, alSym("none")) { return xaAirRtSEmitElidedStore(w, 0, sl, nth(2, x), idx, nth(3, x), val, env, fs1) }; return []any{alSym("xa-s-put-w"), w, 0, mode, alHead(sl), nth(1, sl), idx, val} }(),
				xaAirRtSAfterAccess(sl, nth(2, x), w, env, fs2, fs2),
				nil,
				brk,
			}
		} else if (alTruthy(xaAirRtInListP(
				op,
				[]any{
					alSym("mmio-put-u8!"),
					alSym("mmio-put-u16!"),
					alSym("mmio-put-u32!"),
					alSym("mmio-put-u64!"),
				},
			)) &&
			(n == 4)) {
			w := func() any {
				if alEq(op, alSym("mmio-put-u8!")) {
					return 1
				} else if alEq(op, alSym("mmio-put-u16!")) {
					return 2
				} else if alEq(op, alSym("mmio-put-u32!")) {
					return 4
				} else {
					return 8
				}
			}()
			sl := xaAirRtSMutSlice(nth(1, x), env)
			return []any{
				xaAirRtSMmioForm(x, env, fs, true),
				xaAirRtSAddMmioAlign(sl, nth(2, x), w, xaAirRtSAfterAccess(sl, nth(2, x), w, env, fs, fs)),
				nil,
				brk,
			}
		} else if alTruthy(xaAirRtSIsaStmtP(op)) {
			return []any{xaAirRtSExpandIsaStmt(x, env, fs), fs, nil, brk}
		} else if (alEq(op, alSym("let-mv")) && (n >= 4) && alTruthy(xaAirProperListP(nth(1, x)))) {
			return xaAirRtSExpandLetMv(x, env, fs, brk)
		} else if (((alEq(op, alSym("atomic-store-rel-u64!")) || alEq(op, alSym("atomic-xadd-u64!"))) && (n == 4)) ||
			(alEq(op, alSym("atomic-cas-u64!")) && (n == 5))) {
			sl := xaAirRtSMutSlice(nth(1, x), env)
			return []any{
				xaAirRtSAtomicForm(x, env, fs),
				xaAirRtSAddMmioAlign(sl, nth(2, x), 8, xaAirRtSAfterAccess(sl, nth(2, x), 8, env, fs, fs)),
				nil,
				brk,
			}
		} else if ((n == 1) &&
			alTruthy(xaAirRtInListP(op, []any{alSym("fence-acq"), alSym("fence-rel"), alSym("fence-seq")}))) {
			return []any{
				[]any{
					alSym("fence"),
					func() any {
						if alEq(op, alSym("fence-acq")) {
							return alSym("io-acq")
						} else if alEq(op, alSym("fence-rel")) {
							return alSym("io-rel")
						} else {
							return alSym("io-seq")
						}
					}(),
				},
				fs,
				nil,
				brk,
			}
		} else if (alEq(op, alSym("field-put!")) && (n == 6)) {
			fld := xaAirRtSLookupField(nth(1, x), nth(2, x), env)
			off := nth(0, fld)
			w := nth(1, fld)
			sl := xaAirRtSMutSlice(nth(3, x), env)
			idx := xaAirRtSExpr(nth(4, x), alSym("i64"), env, fs)
			fs1 := xaAirRtSAfterRead(nth(4, x), env, fs, fs)
			val := xaAirRtSExpr(nth(5, x), alSym("i64"), env, fs1)
			fs2 := xaAirRtSAfterRead(nth(5, x), env, fs1, fs1)
			mode := xaAirRtSCheckMode(nth(4, x), sl, (off + w), env, fs1)
			return []any{
				func() any { if alEq(mode, alSym("none")) { return xaAirRtSEmitElidedStore(w, off, sl, nth(4, x), idx, nth(5, x), val, env, fs1) }; return []any{alSym("xa-s-put-w"), w, off, mode, alHead(sl), nth(1, sl), idx, val} }(),
				xaAirRtSAfterAccess(sl, nth(4, x), (off + w), env, fs2, fs2),
				nil,
				brk,
			}
		} else if (alEq(op, alSym("break")) && (n == 1)) {
			if alEq(brk, alSym("none")) {
				panic("Alien-S: break outside while")
			} else {
				return []any{[]any{alSym("break")}, fs, true, alCons(fs, brk)}
			}
		} else if (alEq(op, alSym("let")) && (n >= 3) && alTruthy(xaAirProperListP(nth(1, x)))) {
			return xaAirRtSScope(
				alSym("let"),
				xaAirRtSLetBindings(nth(1, x), env, env, fs, fs, map[any]any{}, nil, nil),
				alTail(alTail(x)),
				brk,
			)
		} else if (alEq(op, alSym("let*")) && (n >= 3) && alTruthy(xaAirProperListP(nth(1, x)))) {
			return xaAirRtSScope(
				alSym("let*"),
				xaAirRtSBindings(nth(1, x), env, fs, nil, nil),
				alTail(alTail(x)),
				brk,
			)
		} else if (alEq(op, alSym("if")) && ((n == 3) || (n == 4))) {
			c := xaAirRtSExpr(xaAirRtSFoldCond(nth(1, x), env, fs), alSym("bool"), env, fs)
			rt := xaAirRtSArm(nth(2, x), env, xaAirRtSCondFacts(nth(1, x), true, env, fs), brk)
			fe := xaAirRtSCondFacts(nth(1, x), nil, env, fs)
			re := func() any { if (n == 4) { return xaAirRtSArm(nth(3, x), env, fe, nth(3, rt)) }; return []any{nil, fe, nil, nth(3, rt)} }()
			ext := nth(2, rt)
			exe := nth(2, re)
			return []any{
				xaAirRtSEmitIfFused(c, nth(0, rt), nth(0, re), (n == 4)),
				func() any {
					if (alTruthy(ext) && alTruthy(exe)) {
						return fs
					} else if alTruthy(ext) {
						return nth(1, re)
					} else if alTruthy(exe) {
						return nth(1, rt)
					} else {
						return xaAirRtSJoin(nth(1, rt), nth(1, re))
					}
				}(),
				alAnd(ext, func() any { return exe }),
				nth(3, re),
			}
		} else if (alEq(op, alSym("while")) && (n >= 3)) {
			return xaAirRtSWhile(x, env, fs, brk)
		} else if alEq(op, alSym("progn")) {
			r := xaAirRtSStmts(alTail(x), env, fs, brk, nil, nil)
			return []any{alCons(alSym("progn"), nth(0, r)), nth(1, r), nth(2, r), nth(3, r)}
		} else {
			panic("Alien-S: unsupported statement or wrong operand count")
		}
	}
}

// True when x is an integer literal in the i64 range (the only literals xa-air-rt-s-expr-type accepts).
func xaAirRtSI64LitP(x any) any {
	return (numberp(x) && (!f64p(x)) && (x >= -9223372036854775808) && (x <= 9223372036854775807))
}

// True when x is an integer literal or an i64 local: an operand that costs nothing to evaluate and cannot trap.
func xaAirRtSBlAtomP(x any, env any) any {
	if numberp(x) {
		return xaAirRtSI64LitP(x)
	} else if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		e := xaSbGet(alStr(x), env)
		return ((!(e == nil)) && alEq(alTail(e), alSym("i64")))
	} else {
		return nil
	}
}

// True when x is an atom or one total ALU operation over atoms (no slice access or call, so evaluating it never traps).
func xaAirRtSBlTermP(x any, env any) any {
	if alTruthy(xaAirRtSBlAtomP(x, env)) {
		return true
	} else if (alTruthy(xaAirRtSFormP(x, 2)) && alTruthy(xaAirRtSUnopP(alHead(x)))) {
		return xaAirRtSBlAtomP(nth(1, x), env)
	} else if (alTruthy(xaAirRtSFormP(x, 3)) &&
		(alTruthy(xaAirRtInListP(
				alHead(x),
				[]any{alSym("+"), alSym("-"), alSym("*"), alSym("bit-and"), alSym("bit-or"), alSym("bit-xor")},
			)) ||
			alTruthy(xaAirRtSShiftP(alHead(x))))) {
		return alAnd(xaAirRtSBlAtomP(nth(1, x), env), func() any { return xaAirRtSBlAtomP(nth(2, x), env) })
	} else {
		return nil
	}
}

// Worklist check for xa-air-rt-s-bl-cond-p: k counts the comparisons seen so far (at most 4 are eager).
func xaAirRtSBlCondLoop(stk any, env any, k any) any {
	if (k > 4) {
		return nil
	} else if (stk == nil) {
		return true
	} else {
		c := alHead(stk)
		if (!(pairp(c) && alTruthy(xaAirProperListP(c)))) {
			return nil
		} else if (alEq(alHead(c), alSym("not")) && alTruthy(xaAirRtSFormP(c, 2))) {
			return xaAirRtSBlCondLoop(alCons(nth(1, c), alTail(stk)), env, k)
		} else if ((alEq(alHead(c), alSym("and")) || alEq(alHead(c), alSym("or"))) && (xaListLen(c) >= 2)) {
			return xaAirRtSBlCondLoop(xaAppendFast(alTail(c), alTail(stk)), env, k)
		} else if (alTruthy(xaAirRtSFormP(c, 3)) &&
			alTruthy(xaAirRtInListP(
				alHead(c),
				[]any{
					alSym("<"),
					alSym("<="),
					alSym(">"),
					alSym(">="),
					alSym("="),
					alSym("!="),
					alSym("u<"),
					alSym("u<="),
					alSym("u>"),
					alSym("u>="),
				},
			))) {
			return alAnd(
				xaAirRtSBlTermP(nth(1, c), env),
				func() any {
					return alAnd(
						xaAirRtSBlTermP(nth(2, c), env),
						func() any {
							return xaAirRtSBlCondLoop(alTail(stk), env, alWrap((k + 1)))
						},
					)
				},
			)
		} else {
			return nil
		}
	}
}

// True when condition c is at most 4 comparisons of trap-free terms joined by and/or/not, so evaluating all of it
// eagerly (no short circuit) has the same result and no effect.
func xaAirRtSBlCondP(c any, env any) any {
	return xaAirRtSBlCondLoop([]any{c}, env, 0)
}

// The comparison that holds exactly when `(op a b)` does not.
func xaAirRtSNegCmp(op any) any {
	if alEq(op, alSym("<")) {
		return alSym(">=")
	} else if alEq(op, alSym(">=")) {
		return alSym("<")
	} else if alEq(op, alSym(">")) {
		return alSym("<=")
	} else if alEq(op, alSym("<=")) {
		return alSym(">")
	} else if alEq(op, alSym("=")) {
		return alSym("!=")
	} else if alEq(op, alSym("!=")) {
		return alSym("=")
	} else if alEq(op, alSym("u<")) {
		return alSym("u>=")
	} else if alEq(op, alSym("u>=")) {
		return alSym("u<")
	} else if alEq(op, alSym("u>")) {
		return alSym("u<=")
	} else {
		return alSym("u>")
	}
}

// Expands an eager condition (xa-air-rt-s-bl-cond-p) to an i64 that is 1 when c evaluates to pol and 0 otherwise:
// each comparison (negated for pol false) becomes a zext bit and and/or become bitwise and/or (De Morgan).
func xaAirRtSBlBits(c any, pol any, env any, fs any) any {
	op := alHead(c)
	if alEq(op, alSym("not")) {
		return xaAirRtSBlBits(nth(1, c), (!alTruthy(pol)), env, fs)
	} else if (alEq(op, alSym("and")) || alEq(op, alSym("or"))) {
		bits := xaAirRtSBlBitsArgs(alTail(c), pol, env, fs, nil)
		return xaAirRtSBlFold(
			func() any { if alEq(alEq(op, alSym("and")), pol) { return alSym("and") }; return alSym("or") }(),
			alHead(bits),
			alTail(bits),
		)
	} else {
		return []any{
			alSym("zext"),
			alSym("i64"),
			xaAirRtSExpr(
				func() any { if alTruthy(pol) { return c }; return []any{xaAirRtSNegCmp(op), nth(1, c), nth(2, c)} }(),
				alSym("bool"),
				env,
				fs,
			),
		}
	}
}

// Folds expanded 0/1 operands into nested binary bitwise `(op (op a b) c)` forms (a single operand is itself).
func xaAirRtSBlFold(op any, acc any, xs any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirRtSBlFold(op, []any{op, acc, alHead(xs)}, alTail(xs))
	}
}

// Expands each operand of an eager and/or with xa-air-rt-s-bl-bits.
func xaAirRtSBlBitsArgs(xs any, pol any, env any, fs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirRtSBlBitsArgs(
			alTail(xs),
			pol,
			env,
			fs,
			alCons(xaAirRtSBlBits(alHead(xs), pol, env, fs), acc),
		)
	}
}

// Branch-free `(if c a b)` for eager `c`: handles `{0, 2^k}` on all leaves, and `{-1, 1}` / 3-way `(-1, 1, 0)` on module leaves.
func xaAirRtSBlIf(c any, a any, b any, env any, fs any) any {
	if (!(alTruthy(xaAirRtSBlCondP(c, env)))) {
		return nil
	} else if ((!(xaSbGet("xa-s-fns", env) == nil)) &&
		alEqual(a, -1) &&
		alTruthy(xaAirRtSFormP(c, 3)) &&
		alEq(alHead(c), alSym("<")) &&
		alTruthy(xaAirRtSFormP(b, 4)) &&
		alEq(alHead(b), alSym("if")) &&
		alEqual(nth(2, b), 1) &&
		alEqual(nth(3, b), 0) &&
		alTruthy(xaAirRtSFormP(nth(1, b), 3)) &&
		alEq(alHead(nth(1, b)), alSym(">")) &&
		alEqual(nth(1, c), nth(1, nth(1, b))) &&
		alEqual(nth(2, c), nth(2, nth(1, b)))) {
		return []any{alSym("-"), xaAirRtSBlBits(nth(1, b), true, env, fs), xaAirRtSBlBits(c, true, env, fs)}
	} else if (!(alTruthy(xaAirRtSI64LitP(a)) && alTruthy(xaAirRtSI64LitP(b)) && (!(a == b)))) {
		return nil
	} else if ((a == 0) || (b == 0)) {
		pol := (!(a == 0))
		bit := func() any { if alTruthy(pol) { return a }; return b }()
		k := xaAirOptU64Pow2Exp(xaAirOptU64Wrap(bit))
		if (bit == 1) {
			return xaAirRtSBlBits(c, pol, env, fs)
		} else if (k >= 0) {
			return []any{alSym("shl"), xaAirRtSBlBits(c, pol, env, fs), k}
		} else {
			return nil
		}
	} else if ((!(xaSbGet("xa-s-fns", env) == nil)) && (((a == -1) && (b == 1)) || ((a == 1) && (b == -1)))) {
		return []any{alSym("-"), []any{alSym("shl"), xaAirRtSBlBits(c, (a == 1), env, fs), 1}, 1}
	} else {
		return nil
	}
}

// Rewrites `(if c (return a))` followed by `(return b)`, for integer literals a/b, into `(return (if c a b))`, which
// xa-air-rt-s-bl-if can then expand branch-free; other statement lists are returned unchanged.
func xaAirRtSBlRetPair(xs any, env any) any {
	s1 := alHead(xs)
	s2 := func() any { if pairp(alTail(xs)) { return alHead(alTail(xs)) }; return nil }()
	if (alTruthy(xaAirRtSFormP(s1, 3)) &&
		alEq(alHead(s1), alSym("if")) &&
		alTruthy(xaAirRtSFormP(nth(2, s1), 2)) &&
		alEq(alHead(nth(2, s1)), alSym("return")) &&
		alTruthy(xaAirRtSFormP(s2, 2)) &&
		alEq(alHead(s2), alSym("return")) &&
		alTruthy(xaAirRtSI64LitP(nth(1, nth(2, s1)))) &&
		alTruthy(xaAirRtSI64LitP(nth(1, s2))) &&
		alTruthy(xaAirRtSBlCondP(nth(1, s1), env))) {
		return alCons([]any{alSym("return"), []any{alSym("if"), nth(1, s1), nth(1, nth(2, s1)), nth(1, s2)}}, alTail(alTail(xs)))
	} else {
		return xs
	}
}

// True when facts fs prove that eager condition c holds: assuming its negation leaves the facts contradictory.
func xaAirRtSProvenP(c any, env any, fs any) any {
	return alAnd(
		xaAirRtSBlCondP(c, env),
		func() any {
			return (!(alTruthy(xaAirRtSFeasibleP(xaAirRtSCondFacts(c, nil, env, fs)))))
		},
	)
}

// Drops the operands of a top-level `and` that the facts (plus the earlier operands) already prove, keeping at
// least the last operand; c is unchanged when it is not an `and`. The result evaluates the same under fs.
func xaAirRtSFoldAnd(c any, env any, fs any) any {
	if (pairp(c) &&
		alEq(alHead(c), alSym("and")) &&
		alTruthy(xaAirProperListP(c)) &&
		(xaListLen(c) >= 3)) {
		kept := xaAirRtSFoldAndLoop(alTail(c), env, fs, nil)
		if (kept == nil) {
			return alHead(reverse(alTail(c)))
		} else if (alTail(kept) == nil) {
			return alHead(kept)
		} else {
			return alCons(alSym("and"), kept)
		}
	} else {
		return c
	}
}

// Keeps each operand of xs not proven by fs, threading every operand's facts left to right.
func xaAirRtSFoldAndLoop(xs any, env any, fs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirRtSFoldAndLoop(
			alTail(xs),
			env,
			xaAirRtSCondFacts(alHead(xs), true, env, fs),
			func() any { if alTruthy(xaAirRtSProvenP(alHead(xs), env, fs)) { return acc }; return alCons(alHead(xs), acc) }(),
		)
	}
}

// Counts the residual bounds guards (accesses with a mode other than none) in an expanded statement worklist.
func xaAirRtSGuardCount(stk any, k any) any {
	if (stk == nil) {
		return k
	} else if (!pairp(alHead(stk))) {
		return xaAirRtSGuardCount(alTail(stk), k)
	} else {
		f := alHead(stk)
		hd := alHead(f)
		mode := func() any {
			if (alTruthy(xaAirRtInListP(hd, []any{alSym("xa-s-byte-at"), alSym("xa-s-load-u64"), alSym("xa-s-byte-put")})) &&
				pairp(alTail(f))) {
				return nth(1, f)
			} else if (alTruthy(xaAirRtInListP(hd, []any{alSym("xa-s-load-w"), alSym("xa-s-put-w")})) &&
				(xaListLen(f) >= 4)) {
				return nth(3, f)
			} else if (alTruthy(xaAirRtInListP(
					hd,
					[]any{
						alSym("xa-s-mmio-load"),
						alSym("xa-s-mmio-put"),
						alSym("xa-s-atomic-load"),
						alSym("xa-s-atomic-store"),
						alSym("xa-s-atomic-cas"),
						alSym("xa-s-atomic-xadd"),
					},
				)) &&
				pairp(alTail(f)) &&
				pairp(nth(1, f))) {
				return alTail(nth(1, f))
			} else {
				return alSym("none")
			}
		}()
		return xaAirRtSGuardCount(
			alCons(alHead(f), alCons(alTail(f), alTail(stk))),
			func() any { if alEq(mode, alSym("none")) { return k }; return alWrap((k + 1)) }(),
		)
	}
}

// True when `sym` is proven equal to any symbol in `xs` under bounds facts `fs`.
// local
func xaAirRtSSymEqAnyP(sym any, xs any, fs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaAirRtSSymEqP(sym, alHead(xs), fs)) {
		return true
	} else {
		return xaAirRtSSymEqAnyP(sym, alTail(xs), fs)
	}
}

// True when atom `nm` is already proven to lie in `[0, 2^62 - 1]` under `fs`.
// local
func xaAirRtSLenInRangeP(fs any, nm any) any {
	return alAnd(
		xaAirRtSProve(fs, xaAirRtSZero(), nm, 0),
		func() any {
			return xaAirRtSProve(fs, nm, xaAirRtSZero(), 4611686018427387903)
		},
	)
}

// Length atoms (xa-s-len-NAME symbols) of the slices loop x mentions whose length fs does not prove in `[0, 2^62 - 1]`.
func xaAirRtSLoopLens(syms any, env any, fs any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		e := xaSbGet(alStr(alHead(syms)), env)
		ln := func() any { if ((!(e == nil)) && pairp(alTail(e))) { return nth(1, alTail(e)) }; return nil }()
		return xaAirRtSLoopLens(
			alTail(syms),
			env,
			fs,
			func() any {
				if ((ln == nil) ||
					alTruthy(xaAirRtSSymEqAnyP(ln, acc, fs)) ||
					alTruthy(xaAirRtSLenInRangeP(fs, alStr(ln)))) {
					return acc
				} else {
					return alCons(ln, acc)
				}
			}(),
		)
	}
}

// Also appends loop-invariant `bound` symbol of `(<=|< (+ i K) bound)` to `lens` when not proven in `[0, 2^62 - 1]`.
// local
func xaAirRtSAddCondBound(c any, env any, fs any, assigned any, lens any) any {
	m := xaAirRtSMatchAddCmp(c, env, assigned)
	if ((!(m == nil)) &&
		symbolp(nth(2, m)) &&
		(!(alTruthy(xaAirRtSSymEqAnyP(nth(2, m), lens, fs)))) &&
		(!(alTruthy(xaAirRtSLenInRangeP(fs, nth(3, m)))))) {
		return alCons(nth(2, m), lens)
	} else {
		return lens
	}
}

// Adds `0 <= s <= 2^62 - 1` (`4611686018427387903`) for every symbol in `lens` to `fs`.
func xaAirRtSNonnegLens(lens any, fs any) any {
	if (lens == nil) {
		return fs
	} else {
		nm := alStr(alHead(lens))
		z := xaAirRtSZero()
		fs1 := xaAirRtSFactAdd(fs, z, nm, 0)
		fs2 := xaAirRtSFactAdd(fs1, nm, z, 4611686018427387903)
		return xaAirRtSNonnegLens(alTail(lens), fs2)
	}
}

// Folds a non-empty symbol list into nested routine-DSL bitwise `(or ...)` expressions.
// local
func xaAirRtSOrSyms(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirRtSOrSyms(alTail(xs), []any{alSym("or"), acc, alHead(xs)})
	}
}

// Routine-DSL test that some symbol in `lens` lies outside `[0, 2^62 - 1]` (`(!= (shr (or l1 ...) 62) 0)`).
func xaAirRtSLensTest(lens any) any {
	return []any{alSym("!="), []any{alSym("shr"), xaAirRtSOrSyms(alTail(lens), alHead(lens)), 62}, 0}
}

// True when `rhs` is `(+ v step)` or `(+ step v)` matching `k` (`k == 0` accepts any literal `1..4096`; `k > 0` requires exact `k`).
// local
func xaAirRtSStepRhsP(v any, rhs any, k any) any {
	return alAnd(
		xaAirRtSFormP(rhs, 3),
		func() any {
			return alAnd(
				alEq(alHead(rhs), alSym("+")),
				func() any {
					return func() any {
						c := func() any {
							if alEq(nth(1, rhs), v) {
								return nth(2, rhs)
							} else if alEq(nth(2, rhs), v) {
								return nth(1, rhs)
							} else {
								return nil
							}
						}()
						return alAnd(
							numberp(c),
							func() any {
								return alAnd(
									(!f64p(c)),
									func() any {
										return func() any { if (k == 0) { return ((c >= 1) && (c <= 4096)) }; return alEqual(c, k) }()
									},
								)
							},
						)
					}()
				},
			)
		},
	)
}

// Worklist check: returns `t` when `v` has >= 1 `set!` in `stk` and every `set!` matches `xa-air-rt-s-step-rhs-p` with `k`.
// local
func xaAirRtSStepWalk(stk any, v any, k any, seen any) any {
	if (stk == nil) {
		return seen
	} else if (!pairp(alHead(stk))) {
		return xaAirRtSStepWalk(alTail(stk), v, k, seen)
	} else {
		f := alHead(stk)
		if (alEq(alHead(f), alSym("set!")) && pairp(alTail(f)) && alEq(nth(1, f), v)) {
			if (alTruthy(xaAirRtSFormP(f, 3)) && alTruthy(xaAirRtSStepRhsP(v, nth(2, f), k))) {
				return xaAirRtSStepWalk(alTail(stk), v, k, true)
			} else {
				return nil
			}
		} else if ((alEq(alHead(f), alSym("let")) || alEq(alHead(f), alSym("let*"))) &&
			pairp(alTail(f)) &&
			alTruthy(xaAirRtSBindsSymP(nth(1, f), v))) {
			return nil
		} else {
			return xaAirRtSStepWalk(alCons(alHead(f), alCons(alTail(f), alTail(stk))), v, k, seen)
		}
	}
}

// Collects relevant monotonically-incremented `i64` IVs in `assigned` not yet proven `>= 0` in `fs`.
// local
func xaAirRtSMonoIvs(assigned any, body any, env any, fs any, acc any) any {
	if (assigned == nil) {
		return reverse(acc)
	} else {
		nm := alHead(assigned)
		sym := alSym(nm)
		e := xaSbGet(nm, env)
		ok := alAnd(
			(!(e == nil)),
			func() any {
				return alAnd(
					alEq(alTail(e), alSym("i64")),
					func() any {
						return alAnd(
							xaAirRtSRelP(nm, env),
							func() any {
								return alAnd(
									(!(alTruthy(xaAirRtSProve(fs, xaAirRtSZero(), nm, 0)))),
									func() any {
										return xaAirRtSStepWalk(body, sym, 0, nil)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirRtSMonoIvs(
			alTail(assigned),
			body,
			env,
			fs,
			func() any { if alTruthy(ok) { return alCons(sym, acc) }; return acc }(),
		)
	}
}

// Adds `0 <= v` for each IV symbol in `ivs` to `fs`.
// local
func xaAirRtSNonnegIvs(ivs any, fs any) any {
	if (ivs == nil) {
		return fs
	} else {
		return xaAirRtSNonnegIvs(alTail(ivs), xaAirRtSFactAdd(fs, xaAirRtSZero(), alStr(alHead(ivs)), 0))
	}
}

// Routine-DSL test that some IV in `ivs` is negative (`(< (or v1 ...) 0)`).
// local
func xaAirRtSIvsTest(ivs any) any {
	return []any{alSym("<"), xaAirRtSOrSyms(alTail(ivs), alHead(ivs)), 0}
}

// True when x is an integer literal or a symbol the loop never assigns (names in assigned).
func xaAirRtSInvAtomP(x any, assigned any) any {
	if numberp(x) {
		return (!f64p(x))
	} else if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		return (!(alTruthy(xaAirRtInListP(alStr(x), assigned))))
	} else {
		return nil
	}
}

// True when routine-DSL x is a total i64 ALU operation of two loop-invariant atoms, at least one a symbol. `and`/`or`
// are never hoisted: in a loop test they may be the boolean short-circuit forms rather than bitwise ops.
func xaAirRtSInvP(x any, assigned any) any {
	return alAnd(
		xaAirRtSFormP(x, 3),
		func() any {
			return alAnd(
				xaAirRtInListP(
					alHead(x),
					[]any{
						alSym("+"),
						alSym("-"),
						alSym("*"),
						alSym("shl"),
						alSym("shr"),
						alSym("sar"),
						alSym("xor"),
					},
				),
				func() any {
					return alAnd(
						xaAirRtSInvAtomP(nth(1, x), assigned),
						func() any {
							return alAnd(
								xaAirRtSInvAtomP(nth(2, x), assigned),
								func() any {
									return (!(numberp(nth(1, x)) && numberp(nth(2, x))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Replaces each loop-invariant term (xa-air-rt-s-inv-p) of routine-DSL form x by a fresh local named pfx + K;
// st is (next-K . reversed let bindings). Returns (x' . st').
func xaAirRtSInvTerm(x any, assigned any, pfx any, st any) any {
	if alTruthy(xaAirRtSInvP(x, assigned)) {
		nm := alSym(alCat(pfx, alStr(alHead(st))))
		return alCons(nm, alCons(alWrap((alHead(st) + 1)), alCons([]any{nm, alSym("i64"), x}, alTail(st))))
	} else if (pairp(x) && alTruthy(xaAirProperListP(x))) {
		r := xaAirRtSInvArgs(alTail(x), assigned, pfx, st, nil)
		return alCons(alCons(alHead(x), alHead(r)), alTail(r))
	} else {
		return alCons(x, st)
	}
}

// Applies xa-air-rt-s-inv-term to each operand of a routine-DSL form.
func xaAirRtSInvArgs(xs any, assigned any, pfx any, st any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), st)
	} else {
		r := xaAirRtSInvTerm(alHead(xs), assigned, pfx, st)
		return xaAirRtSInvArgs(alTail(xs), assigned, pfx, alTail(r), alCons(alHead(r), acc))
	}
}

// Inverts an expanded `(while c body...)` to bottom-tested form when `fs` proves eager condition `src-c` holds on
// entry and `body` contains no `continue`, eliminating the initial jump and redundant entry test.
// local
func xaAirRtSInvertProven(stmt any, srcC any, env any, fs any) any {
	if (pairp(stmt) &&
		alEq(alHead(stmt), alSym("while")) &&
		(!(alEqual(nth(1, stmt), []any{alSym("=="), 1, 1}))) &&
		alTruthy(xaAirRtSFeasibleP(fs)) &&
		alTruthy(xaAirRtSProvenP(srcC, env, fs)) &&
		(!alTruthy(xaAirRtSHasContinueP(alTail(alTail(stmt)))))) {
		return alCons(alSym("while"), alCons([]any{alSym("=="), 1, 1}, append(
			alTail(alTail(stmt)),
			[]any{[]any{alSym("if"), []any{alSym("not"), nth(1, stmt)}, []any{alSym("break")}}},
		)))
	} else {
		return stmt
	}
}

// Hoists the loop-invariant total ALU terms of an expanded `(while c body...)` test into a `let` around the loop, so
// they are computed once (operands never change in the loop and the operations cannot trap). The locals are named
// xa-s-inv-<loop depth>-<k>, so a nested loop's hoisted names never shadow an enclosing loop's.
func xaAirRtSHoistWhile(stmt any, assigned any, depth any) any {
	r := xaAirRtSInvTerm(nth(1, stmt), assigned, alCat("xa-s-inv-", alStr(depth), "-"), alCons(0, nil))
	if (alTail(alTail(r)) == nil) {
		return stmt
	} else {
		return []any{
			alSym("let"),
			reverse(alTail(alTail(r))),
			alCons(alSym("while"), alCons(alHead(r), alTail(alTail(stmt)))),
		}
	}
}

// Hoists invariant loop test terms and inverts the loop to bottom-tested form when entry facts prove `src-c`.
// local
func xaAirRtSHoistAndInvert(stmt any, srcC any, env any, fs any, assigned any, depth any) any {
	r := xaAirRtSInvTerm(nth(1, stmt), assigned, alCat("xa-s-inv-", alStr(depth), "-"), alCons(0, nil))
	w1 := xaAirRtSInvertProven(
		alCons(alSym("while"), alCons(alHead(r), alTail(alTail(stmt)))),
		srcC,
		env,
		fs,
	)
	if (alTail(alTail(r)) == nil) {
		return w1
	} else {
		return []any{alSym("let"), reverse(alTail(alTail(r))), w1}
	}
}

// Splits non-empty list `xs` into `(prefix . last)` (tail-recursive for Stage-0).
func xaAirRtSSplitLast(xs any, acc any) any {
	if (alTail(xs) == nil) {
		return alCons(reverse(acc), alHead(xs))
	} else {
		return xaAirRtSSplitLast(alTail(xs), alCons(alHead(xs), acc))
	}
}

// True when any binding in `bs` declares symbol `v` or names `v` as its type.
// local
func xaAirRtSBindsSymP(bs any, v any) any {
	if (!pairp(bs)) {
		return nil
	} else if (pairp(alHead(bs)) &&
		(alEq(alHead(alHead(bs)), v) || (pairp(alTail(alHead(bs))) && alEq(nth(1, alHead(bs)), v)))) {
		return true
	} else {
		return xaAirRtSBindsSymP(alTail(bs), v)
	}
}

// Checks that worklist `wl` has <= `lim` nodes and no disallowed ops (mutating/shadowing `v`, loops, exits, calls,
// MMIO, quoted data, or `v` appearing in a non-expression struct/field/slice name slot).
// local
func xaAirRtSUnrollBodyOkP(wl any, v any, lim int64) any {
	if (lim < 0) {
		return nil
	} else if (wl == nil) {
		return true
	} else {
		f := alHead(wl)
		if (f == nil) {
			return xaAirRtSUnrollBodyOkP(alTail(wl), v, lim)
		} else if (!pairp(f)) {
			return xaAirRtSUnrollBodyOkP(alTail(wl), v, alWrap((lim - 1)))
		} else {
			hd := alHead(f)
			if alEq(hd, v) {
				return nil
			} else if alTruthy(xaAirRtInListP(
				hd,
				[]any{
					alSym("while"),
					alSym("break"),
					alSym("continue"),
					alSym("return"),
					alSym("call-leaf"),
					alSym("quote"),
					alSym("quasiquote"),
					alSym("let-mv"),
					alSym("mmio-load-u8"),
					alSym("mmio-load-u16"),
					alSym("mmio-load-u32"),
					alSym("mmio-load-u64"),
					alSym("mmio-put-u8!"),
					alSym("mmio-put-u16!"),
					alSym("mmio-put-u32!"),
					alSym("mmio-put-u64!"),
					alSym("fence-acq"),
					alSym("fence-rel"),
					alSym("fence-seq"),
					alSym("x64-in8"),
					alSym("x64-in16"),
					alSym("x64-in32"),
					alSym("x64-out8!"),
					alSym("x64-out16!"),
					alSym("x64-out32!"),
					alSym("x64-rdmsr"),
					alSym("x64-wrmsr!"),
					alSym("x64-cpuid"),
					alSym("x64-rdtsc"),
					alSym("x64-rdrand"),
					alSym("x64-rdseed"),
					alSym("x64-hlt"),
					alSym("a64-mrs"),
					alSym("a64-msr!"),
					alSym("a64-rndr"),
					alSym("a64-rndrrs"),
					alSym("a64-hvc0"),
					alSym("a64-smc0"),
					alSym("a64-wfi"),
					alSym("a64-dc-cvac"),
					alSym("a64-dc-civac"),
					alSym("a64-dc-ivac"),
					alSym("a64-ic-ivau"),
					alSym("a64-dsb-sy"),
					alSym("a64-dsb-ish"),
					alSym("a64-dsb-ishst"),
					alSym("a64-isb"),
				},
			)) {
				return nil
			} else if (alEq(hd, alSym("set!")) && pairp(alTail(f)) && alEq(nth(1, f), v)) {
				return nil
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*"))) &&
				pairp(alTail(f)) &&
				alTruthy(xaAirRtSBindsSymP(nth(1, f), v))) {
				return nil
			} else if ((alEq(hd, alSym("field-get")) || alEq(hd, alSym("field-put!"))) &&
				(xaListLen(f) >= 4) &&
				(alEq(nth(1, f), v) || alEq(nth(2, f), v) || alEq(nth(3, f), v))) {
				return nil
			} else if (alTruthy(xaAirRtInListP(
					hd,
					[]any{
						alSym("sizeof"),
						alSym("offsetof"),
						alSym("len"),
						alSym("at"),
						alSym("at-unchecked"),
						alSym("load-u16"),
						alSym("load-u32"),
						alSym("load-u64"),
						alSym("put!"),
						alSym("put-u16!"),
						alSym("put-u32!"),
						alSym("put-u64!"),
						alSym("atomic-load-acq-u64"),
						alSym("atomic-store-rel-u64!"),
						alSym("atomic-xadd-u64!"),
						alSym("atomic-cas-u64!"),
					},
				)) &&
				pairp(alTail(f)) &&
				alEq(nth(1, f), v)) {
				return nil
			} else if pairp(hd) {
				return xaAirRtSUnrollBodyOkP(alCons(hd, xaAppendFast(alTail(f), alTail(wl))), v, alWrap((lim - 1)))
			} else {
				return xaAirRtSUnrollBodyOkP(xaAppendFast(alTail(f), alTail(wl)), v, alWrap((lim - 1)))
			}
		}
	}
}

// Number of leading non-expression list items (operator + non-expr name/binder slots) preserved verbatim by `subst`.
// local
func xaAirRtSSubstKeepN(hd any) any {
	if (alEq(hd, alSym("field-get")) || alEq(hd, alSym("field-put!"))) {
		return 4
	} else if alEq(hd, alSym("set!")) {
		return 2
	} else if alTruthy(xaAirRtInListP(
		hd,
		[]any{
			alSym("len"),
			alSym("at"),
			alSym("at-unchecked"),
			alSym("load-u16"),
			alSym("load-u32"),
			alSym("load-u64"),
			alSym("put!"),
			alSym("put-u16!"),
			alSym("put-u32!"),
			alSym("put-u64!"),
			alSym("atomic-load-acq-u64"),
			alSym("atomic-store-rel-u64!"),
			alSym("atomic-xadd-u64!"),
			alSym("atomic-cas-u64!"),
		},
	)) {
		return 2
	} else {
		return 1
	}
}

// Pushes `('lit . elem)` for the first `keep` items of `xs` and `('down . elem)` for the remaining expression items.
// local
func xaAirRtSPushForm(xs any, keep int64, rest any) any {
	return xaObjWasmBs(reverse(xaAirRtSTagForm(xs, keep, nil)), rest)
}

// Tags the first `keep` elements of `xs` as `'lit` (non-expression positions) and the rest as `'down` (expressions).
// local
func xaAirRtSTagForm(xs any, keep int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirRtSTagForm(
			alTail(xs),
			alWrap((keep - 1)),
			alCons(alCons(func() any { if (keep > 0) { return alSym("lit") }; return alSym("down") }(), alHead(xs)), acc),
		)
	}
}

// Pushes `let`/`let*` bindings `(name [ty] init)` so `name`/`ty` stay `'lit` and `init` substitutes as `'down`.
// local
func xaAirRtSPushBinds(binds any, rest any) any {
	return xaAirRtSPushBindsRev(reverse(binds), alCons(alCons(alSym("up"), xaListLen(binds)), rest))
}

// Reversed helper for `xa-air-rt-s-push-binds`.
// local
func xaAirRtSPushBindsRev(rbs any, rest any) any {
	if (rbs == nil) {
		return rest
	} else {
		b := alHead(rbs)
		return xaAirRtSPushBindsRev(
			alTail(rbs),
			func() any {
				if (pairp(b) && pairp(alTail(b))) {
					n := xaListLen(b)
					return xaAirRtSPushForm(
						b,
						func() any { if (n >= 3) { return 2 }; return 1 }(),
						alCons(alCons(alSym("up"), n), rest),
					)
				} else {
					return alCons(alCons(alSym("lit"), b), rest)
				}
			}(),
		)
	}
}

// Expression-position-only substitution of `v -> k` inside a statement list (skips quotes, binders, and name slots).
// local
func xaAirRtSSubstSymStk(stmts any, v any, k any) any {
	w0 := xaObjWasmBs(
		reverse(xaAirRtSTagForm(stmts, 0, nil)),
		[]any{alCons(alSym("up"), xaListLen(stmts))},
	)
	return xaAirRtSSubstStkLoop(w0, nil, v, k)
}

// Stack machine for `xa-air-rt-s-subst-sym-stk`: `work` entries are `('down . node)`, `('lit . node)`, or `('up . n)`.
// local
func xaAirRtSSubstStkLoop(work any, vals any, v any, k any) any {
	if (work == nil) {
		return alHead(vals)
	} else {
		item := alHead(work)
		rest := alTail(work)
		if alEq(alHead(item), alSym("up")) {
			r := xaAirRtSPopN(vals, alTail(item), nil)
			return xaAirRtSSubstStkLoop(rest, alCons(alHead(r), alTail(r)), v, k)
		} else if alEq(alHead(item), alSym("lit")) {
			return xaAirRtSSubstStkLoop(rest, alCons(alTail(item), vals), v, k)
		} else {
			nd := alTail(item)
			if alEq(nd, v) {
				return xaAirRtSSubstStkLoop(rest, alCons(k, vals), v, k)
			} else if (!pairp(nd)) {
				return xaAirRtSSubstStkLoop(rest, alCons(nd, vals), v, k)
			} else if alTruthy(xaAirRtInListP(
				alHead(nd),
				[]any{alSym("quote"), alSym("quasiquote"), alSym("sizeof"), alSym("offsetof")},
			)) {
				return xaAirRtSSubstStkLoop(rest, alCons(nd, vals), v, k)
			} else if ((alEq(alHead(nd), alSym("let")) || alEq(alHead(nd), alSym("let*"))) &&
				pairp(alTail(nd)) &&
				pairp(nth(1, nd))) {
				wBody := xaAirRtSPushForm(alTail(alTail(nd)), 0, alCons(alCons(alSym("up"), xaListLen(nd)), rest))
				wBnd := xaAirRtSPushBinds(nth(1, nd), wBody)
				return xaAirRtSSubstStkLoop(alCons(alCons(alSym("lit"), alHead(nd)), wBnd), vals, v, k)
			} else {
				w1 := xaAirRtSPushForm(
					nd,
					xaAirRtSSubstKeepN(alHead(nd)),
					alCons(alCons(alSym("up"), xaListLen(nd)), rest),
				)
				return xaAirRtSSubstStkLoop(w1, vals, v, k)
			}
		}
	}
}

// Pops `n` values from `vals` into a list in order, returning `(list . remaining-vals)`.
// local
func xaAirRtSPopN(vals any, n int64, acc any) any {
	if (n <= 0) {
		return alCons(acc, vals)
	} else {
		return xaAirRtSPopN(alTail(vals), alWrap((n - 1)), alCons(alHead(vals), acc))
	}
}

// Computes `f^n(u)` over GF(2) where `f(x) = (x >> 1) ^ (if (x & 1) == 1 then c else 0)` for non-negative `u, c`.
// local
func xaAirRtSGf2Pow(u any, c any, n int64) any {
	if (n <= 0) {
		return u
	} else {
		odd := (alMod(u, 2) == 1)
		h := alDiv(u, 2)
		return xaAirRtSGf2Pow(
			func() any { if alTruthy(odd) { return (h ^ c) }; return h }(),
			c,
			alWrap((n - 1)),
		)
	}
}

// Builds the list of bit-masked GF(2) terms `(bit-and (sar (shl acc (63 - b)) 63) f^n(2^b))` for `b = 0..n-1`.
// local
func xaAirRtSGf2Terms(acc any, c any, b int64, n int64, out any) any {
	if (b >= n) {
		return reverse(out)
	} else {
		mb := xaAirRtSGf2Pow(xaAirH2lPow2ValLoop(b, 1), c, n)
		term := func() any { if (mb == 0) { return nil }; return []any{alSym("bit-and"), []any{alSym("sar"), []any{alSym("shl"), acc, alWrap((63 - b))}, 63}, mb} }()
		return xaAirRtSGf2Terms(
			acc,
			c,
			alWrap((b + 1)),
			n,
			func() any { if (term == nil) { return out }; return alCons(term, out) }(),
		)
	}
}

// Folds expression list `xs` into a left-associative `bit-xor` chain onto `acc`.
// local
func xaAirRtSXorChain(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirRtSXorChain(alTail(xs), []any{alSym("bit-xor"), acc, alHead(xs)})
	}
}

// Splits `xs` into alternating even/odd lists `(evens . odds)` for low-register 2-accumulator XOR reduction.
// local
func xaAirRtSSplitEo(xs any, ev any, od any) any {
	if (xs == nil) {
		return alCons(reverse(ev), reverse(od))
	} else if (alTail(xs) == nil) {
		return alCons(reverse(alCons(alHead(xs), ev)), reverse(od))
	} else {
		return xaAirRtSSplitEo(alTail(alTail(xs)), alCons(alHead(xs), ev), alCons(nth(1, xs), od))
	}
}

// Reduces `xs` into a 2-accumulator `bit-xor` tree (halves serial depth while keeping at most 2 live temps).
// local
func xaAirRtSXorTree(xs any) any {
	sp := xaAirRtSSplitEo(xs, nil, nil)
	ev := alHead(sp)
	od := alTail(sp)
	if (od == nil) {
		return xaAirRtSXorChain(alTail(ev), alHead(ev))
	} else {
		return []any{
			alSym("bit-xor"),
			xaAirRtSXorChain(alTail(ev), alHead(ev)),
			xaAirRtSXorChain(alTail(od), alHead(od)),
		}
	}
}

// True when `e` matches `(- 0 (bit-and acc 1))` or `(- 0 (bit-and 1 acc))`.
// local
func xaAirRtSBit0MaskP(e any, acc any) any {
	return alAnd(
		xaAirRtSFormP(e, 3),
		func() any {
			return alAnd(
				alEq(alHead(e), alSym("-")),
				func() any {
					return alAnd(
						alEqual(nth(1, e), 0),
						func() any {
							return alAnd(
								xaAirRtSFormP(nth(2, e), 3),
								func() any {
									return (alEq(alHead(nth(2, e)), alSym("bit-and")) &&
										((alEq(nth(1, nth(2, e)), acc) && alEqual(nth(2, nth(2, e)), 1)) ||
											(alEqual(nth(1, nth(2, e)), 1) && alEq(nth(2, nth(2, e)), acc))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Matches `(bit-and C (- 0 (bit-and acc 1)))` (either operand order) for non-negative constant `C < 2^60`; returns `C` or `nil`.
// local
func xaAirRtSLfsrPoly(e any, acc any) any {
	if (!(alTruthy(xaAirRtSFormP(e, 3)) && alEq(alHead(e), alSym("bit-and")))) {
		return nil
	} else {
		a := nth(1, e)
		b := nth(2, e)
		if (numberp(a) &&
			(!f64p(a)) &&
			(a >= 1) &&
			(a <= 1152921504606846975) &&
			alTruthy(xaAirRtSBit0MaskP(b, acc))) {
			return a
		} else if (numberp(b) &&
			(!f64p(b)) &&
			(b >= 1) &&
			(b <= 1152921504606846975) &&
			alTruthy(xaAirRtSBit0MaskP(a, acc))) {
			return b
		} else {
			return nil
		}
	}
}

// Matches a 1-bit shift-xor LFSR/CRC step `(set! acc (bit-xor (shr acc 1) (bit-and C (- 0 (bit-and acc 1)))))`
// (either `bit-xor` operand order) where `acc != v` and `1 <= C < 2^60`; returns `(acc . C)` or `nil`.
// local
func xaAirRtSMatchLfsr(prefix any, v any) any {
	if ((prefix == nil) || (!(alTail(prefix) == nil))) {
		return nil
	} else {
		s := alHead(prefix)
		if (!(alTruthy(xaAirRtSFormP(s, 3)) &&
			alEq(alHead(s), alSym("set!")) &&
			symbolp(nth(1, s)) &&
			(!(alEq(nth(1, s), v))) &&
			alTruthy(xaAirRtSFormP(nth(2, s), 3)) &&
			alEq(alHead(nth(2, s)), alSym("bit-xor")))) {
			return nil
		} else {
			acc := nth(1, s)
			x := nth(2, s)
			a := nth(1, x)
			b := nth(2, x)
			sa := alAnd(
				xaAirRtSFormP(a, 3),
				func() any {
					return (alEq(alHead(a), alSym("shr")) && alEq(nth(1, a), acc) && alEqual(nth(2, a), 1))
				},
			)
			sb := alAnd(
				xaAirRtSFormP(b, 3),
				func() any {
					return (alEq(alHead(b), alSym("shr")) && alEq(nth(1, b), acc) && alEqual(nth(2, b), 1))
				},
			)
			poly := func() any {
				if alTruthy(sa) {
					return xaAirRtSLfsrPoly(b, acc)
				} else if alTruthy(sb) {
					return xaAirRtSLfsrPoly(a, acc)
				} else {
					return nil
				}
			}()
			if (poly == nil) {
				return nil
			} else {
				return alCons(acc, poly)
			}
		}
	}
}

// Builds a single parallel GF(2) `n`-bit (`2 <= n <= 8`) linear-composed LFSR/CRC step followed by `(set! v endv)`.
// local
func xaAirRtSLfsrUnroll(acc any, c any, ntrips int64, v any, endv any) any {
	terms := alCons([]any{alSym("shr"), acc, ntrips}, xaAirRtSGf2Terms(acc, c, 0, ntrips, nil))
	step := []any{alSym("set!"), acc, xaAirRtSXorTree(terms)}
	return []any{step, []any{alSym("set!"), v, endv}}
}

// Builds the `N`-iteration unrolled statement list for `v = lo, lo+step, ..., lo+(n-1)*step` followed by `(set! v end)`.
// local
func xaAirRtSUnrollBuild(prefix any, v any, cur int64, step int64, rem int64, acc any) any {
	if (rem <= 0) {
		return xaAppendFast(reverse(acc), []any{[]any{alSym("set!"), v, cur}})
	} else {
		return xaAirRtSUnrollBuild(
			prefix,
			v,
			(cur + step),
			step,
			alWrap((rem - 1)),
			xaRevPrepend(xaAirRtSSubstSymStk(prefix, v, cur), acc),
		)
	}
}

// Fully unrolls a tiny constant-trip-count (2..8 iters) `(while (<|<= v HI) prefix... (set! v (+ v STEP)))`
// when `fs` proves `v == LO` on entry and `prefix` is small, `v`/`HI` are unmutated, and `prefix` is exit/call/MMIO-free.
// local
func xaAirRtSTryUnrollConst(x any, env any, fs any, brk any) any {
	c := nth(1, x)
	body := alTail(alTail(x))
	if (!(alTruthy(xaAirRtSFormP(c, 3)) &&
		(alEq(alHead(c), alSym("<")) || alEq(alHead(c), alSym("<="))) &&
		symbolp(nth(1, c)) &&
		alEq(xaAirRtSBinding(nth(1, c), env), alSym("i64")) &&
		pairp(body) &&
		pairp(alTail(body)) &&
		alTruthy(xaAirRtSFeasibleP(fs)))) {
		return nil
	} else {
		v := nth(1, c)
		vn := alStr(v)
		z := xaAirRtSZero()
		hi := func() any { if (numberp(nth(2, c)) && (!(f64p(nth(2, c))))) { return nth(2, c) }; return xaAirRtSConstForm(nth(2, c), env) }()
		hiV := xaAirRtSBound(fs, vn, z)
		loNeg := xaAirRtSBound(fs, z, vn)
		lo := func() any { if ((!(hiV == nil)) && (!(loNeg == nil)) && (hiV == (0 - loNeg))) { return hiV }; return nil }()
		sp := xaAirRtSSplitLast(body, nil)
		prefix := alHead(sp)
		last := alTail(sp)
		step := func() any {
			if (alTruthy(xaAirRtSFormP(last, 3)) &&
				alEq(alHead(last), alSym("set!")) &&
				alEq(nth(1, last), v) &&
				alTruthy(xaAirRtSFormP(nth(2, last), 3)) &&
				alEq(alHead(nth(2, last)), alSym("+")) &&
				alEq(nth(1, nth(2, last)), v) &&
				numberp(nth(2, nth(2, last))) &&
				(!(f64p(nth(2, nth(2, last)))))) {
				return nth(2, nth(2, last))
			} else {
				return nil
			}
		}()
		if (!((!(lo == nil)) && (!(hi == nil)) && (!(step == nil)) && (step >= 1) && (step <= 4096))) {
			return nil
		} else {
			incP := alEq(alHead(c), alSym("<="))
			lim := func() any { if alTruthy(incP) { return hi }; return (hi - 1) }()
			ntrips := func() any { if (lo > lim) { return 0 }; return (alDiv((lim - lo), step) + 1) }()
			endv := (lo + (ntrips * step))
			pAsgn := xaAirRtSAssigned(prefix, nil)
			if ((ntrips >= 2) &&
				(ntrips <= 8) &&
				(endv <= 2147483647) &&
				(endv >= -2147483648) &&
				(!(alTruthy(xaAirRtInListP(vn, pAsgn)))) &&
				(!(alTruthy(xaAirRtSMentionsP([]any{nth(2, c)}, xaAirRtSAssigned(body, nil))))) &&
				alTruthy(xaAirRtSUnrollBodyOkP(prefix, v, 80))) {
				lfsr := xaAirRtSMatchLfsr(prefix, v)
				unrolled := func() any { if (lfsr == nil) { return xaAirRtSUnrollBuild(prefix, v, lo, step, ntrips, nil) }; return xaAirRtSLfsrUnroll(alHead(lfsr), alTail(lfsr), ntrips, v, endv) }()
				r := xaAirRtSStmts(unrolled, env, fs, brk, nil, nil)
				return []any{alCons(alSym("progn"), nth(0, r)), nth(1, r), nth(2, r), nth(3, r)}
			} else {
				return nil
			}
		}
	}
}

// True when expression worklist `stk` strictly evaluates a checked slice access at index `iv` with span >= `min-w`
// (never descending into short-circuit/conditional `if`/`and`/`or` subexpressions).
// local
func xaAirRtSExprStrictHitP(stk any, iv any, minW any, env any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rest := alTail(stk)
		sp := xaAirRtSReadSpan(e, env)
		if ((!(sp == nil)) && alEq(nth(1, sp), iv) && (nth(2, sp) >= minW)) {
			return true
		} else if (!(sp == nil)) {
			return xaAirRtSExprStrictHitP(alCons(nth(1, sp), rest), iv, minW, env)
		} else if (pairp(e) && alTruthy(xaAirProperListP(e))) {
			op := alHead(e)
			n := xaListLen(e)
			if ((n == 2) && alTruthy(xaAirRtSUnopP(op))) {
				return xaAirRtSExprStrictHitP(alCons(nth(1, e), rest), iv, minW, env)
			} else if ((n == 3) && (alTruthy(xaAirRtSBinopP(op)) || alTruthy(xaAirRtSShiftP(op)))) {
				return xaAirRtSExprStrictHitP(alCons(nth(1, e), alCons(nth(2, e), rest)), iv, minW, env)
			} else {
				return xaAirRtSExprStrictHitP(rest, iv, minW, env)
			}
		} else {
			return xaAirRtSExprStrictHitP(rest, iv, minW, env)
		}
	}
}

// True when expression worklist `wl` has <= `lim` nodes and uses ONLY the strict positive allowlist of pure
// side-effect-free Typed Alien-S operators (no calls, writes, MMIO, atomics, fences, or ISA intrinsics).
// local
func xaAirRtSRoSmallP(wl any, lim int64) any {
	if (lim < 0) {
		return nil
	} else if (wl == nil) {
		return true
	} else if (!pairp(alHead(wl))) {
		return xaAirRtSRoSmallP(alTail(wl), alWrap((lim - 1)))
	} else {
		hd := alHead(alHead(wl))
		if (symbolp(hd) &&
			alTruthy(xaAirRtInListP(
				hd,
				[]any{
					alSym("+"),
					alSym("-"),
					alSym("*"),
					alSym("umulh"),
					alSym("mulh"),
					alSym("bit-and"),
					alSym("bit-or"),
					alSym("bit-xor"),
					alSym("shl"),
					alSym("shr"),
					alSym("sar"),
					alSym("ctz"),
					alSym("clz"),
					alSym("popcnt"),
					alSym("popcnt-swar"),
					alSym("bswap64"),
					alSym("neg"),
					alSym("bit-not"),
					alSym("="),
					alSym("!="),
					alSym("<"),
					alSym("<="),
					alSym(">"),
					alSym(">="),
					alSym("u<"),
					alSym("u<="),
					alSym("u>"),
					alSym("u>="),
					alSym("and"),
					alSym("or"),
					alSym("not"),
					alSym("if"),
					alSym("len"),
					alSym("at"),
					alSym("at-unchecked"),
					alSym("load-u16"),
					alSym("load-u32"),
					alSym("load-u64"),
					alSym("field-get"),
					alSym("sizeof"),
					alSym("offsetof"),
				},
			))) {
			return xaAirRtSRoSmallP(xaAppendFast(alTail(alHead(wl)), alTail(wl)), alWrap((lim - 1)))
		} else {
			return nil
		}
	}
}

// True when every `(name ty init)` binding in `bs` does not shadow `iv` and has a pure `init` within `lim` nodes.
// local
func xaAirRtSRoBindsP(bs any, iv any, lim int64) any {
	if (bs == nil) {
		return true
	} else if (pairp(bs) &&
		alTruthy(xaAirRtSFormP(alHead(bs), 3)) &&
		symbolp(alHead(alHead(bs))) &&
		(!(alEq(alHead(alHead(bs)), iv))) &&
		alTruthy(xaAirRtSRoSmallP([]any{nth(2, alHead(bs))}, lim))) {
		return xaAirRtSRoBindsP(alTail(bs), iv, lim)
	} else {
		return nil
	}
}

// Checks `let`/`let*` binding initializers strictly for a checked access at `iv` (`span >= min-w`), stopping
// immediately if any initializer is not strictly pure or shadows `iv`. Returns `'hit`, `'stop`, or `'cont`.
// local
func xaAirRtSBindsStrictHit(bs any, iv any, minW any, env any) any {
	if (!pairp(bs)) {
		return alSym("cont")
	} else if (alTruthy(xaAirRtSFormP(alHead(bs), 3)) && symbolp(alHead(alHead(bs)))) {
		init := nth(2, alHead(bs))
		if (!(alTruthy(xaAirRtSRoSmallP([]any{init}, 64)))) {
			return alSym("stop")
		} else if alTruthy(xaAirRtSExprStrictHitP([]any{init}, iv, minW, env)) {
			return alSym("hit")
		} else if alEq(alHead(alHead(bs)), iv) {
			return alSym("stop")
		} else {
			return xaAirRtSBindsStrictHit(alTail(bs), iv, minW, env)
		}
	} else {
		return alSym("stop")
	}
}

// True when statement list `xs` unconditionally evaluates a checked slice access at `iv` (`span >= min-w`)
// before any observable side effect (writes, calls, MMIO, atomics, ISA), control-flow branch/exit, or `iv` mutation.
// local
func xaAirRtSStrictAccessP(xs any, iv any, minW any, env any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		s := alHead(xs)
		if (!(pairp(s) && alTruthy(xaAirProperListP(s)))) {
			return nil
		} else {
			op := alHead(s)
			n := xaListLen(s)
			if ((alEq(op, alSym("let")) || alEq(op, alSym("let*"))) && (n >= 3)) {
				br := xaAirRtSBindsStrictHit(nth(1, s), iv, minW, env)
				if alEq(br, alSym("hit")) {
					return true
				} else if alEq(br, alSym("stop")) {
					return nil
				} else {
					return xaAirRtSStrictAccessP(alTail(alTail(s)), iv, minW, env)
				}
			} else if (alEq(op, alSym("set!")) && (n == 3)) {
				rhs := nth(2, s)
				if (!(alTruthy(xaAirRtSRoSmallP([]any{rhs}, 64)))) {
					return nil
				} else if alTruthy(xaAirRtSExprStrictHitP([]any{rhs}, iv, minW, env)) {
					return true
				} else if alEq(nth(1, s), iv) {
					return nil
				} else {
					return xaAirRtSStrictAccessP(alTail(xs), iv, minW, env)
				}
			} else if (alEq(op, alSym("if")) && ((n == 3) || (n == 4))) {
				return alAnd(
					xaAirRtSRoSmallP([]any{nth(1, s)}, 64),
					func() any {
						return xaAirRtSExprStrictHitP([]any{nth(1, s)}, iv, minW, env)
					},
				)
			} else if (alEq(op, alSym("return")) && (n == 2)) {
				return alAnd(
					xaAirRtSRoSmallP([]any{nth(1, s)}, 64),
					func() any {
						return xaAirRtSExprStrictHitP([]any{nth(1, s)}, iv, minW, env)
					},
				)
			} else if (alTruthy(xaAirRtInListP(
					op,
					[]any{alSym("put!"), alSym("put-u16!"), alSym("put-u32!"), alSym("put-u64!")},
				)) &&
				(n == 4)) {
				w := func() any {
					if alEq(op, alSym("put!")) {
						return 1
					} else if alEq(op, alSym("put-u16!")) {
						return 2
					} else if alEq(op, alSym("put-u32!")) {
						return 4
					} else {
						return 8
					}
				}()
				return alAnd(
					xaAirRtSRoSmallP([]any{nth(2, s), nth(3, s)}, 64),
					func() any {
						return alOr(
							(alEq(nth(2, s), iv) && (w >= minW)),
							func() any {
								return xaAirRtSExprStrictHitP([]any{nth(2, s), nth(3, s)}, iv, minW, env)
							},
						)
					},
				)
			} else if alEq(op, alSym("progn")) {
				return xaAirRtSStrictAccessP(xaAppendFast(alTail(s), alTail(xs)), iv, minW, env)
			} else {
				return nil
			}
		}
	}
}

// Shared 2x stride-`2*k` bottom-tested loop builder; returns `(cons inv2 bot2)` when zero guards remain, else `nil`.
// local
func xaAirRtSU2Build(iSym any, k any, bForm any, bAtom any, brkStep any, env2 any, fs any, assigned any, depth any) any {
	k2 := alWrap((k * 2))
	step1 := xaAirRtSSubstSymStk(brkStep, iSym, []any{alSym("+"), iSym, k})
	u2Body := xaAppendFast(
		brkStep,
		xaAppendFast(step1, []any{[]any{alSym("set!"), iSym, []any{alSym("+"), iSym, k2}}}),
	)
	xU2 := alCons(alSym("while"), alCons([]any{alSym("<="), iSym, []any{alSym("-"), bForm, k2}}, u2Body))
	fsU2 := xaAirRtSFactAdd(fs, xaAirRtSZero(), bAtom, (0 - k2))
	rU2 := xaAirRtSWhileFix(
		xU2,
		env2,
		xaAirRtSElimAll(fsU2, assigned),
		xaAirRtSLoopCands(assigned, fsU2, assigned, nil),
		nil,
		assigned,
	)
	if (!(xaAirRtSGuardCount([]any{alHead(rU2)}, 0) == 0)) {
		return nil
	} else {
		inv2 := alSym(alCat("xa-s-inv2-", alStr(depth), "-0"))
		return alCons(inv2, alCons(alSym("while"), alCons([]any{alSym("=="), 1, 1}, append(
			alTail(alTail(alHead(rU2))),
			[]any{[]any{alSym("if"), []any{alSym(">"), iSym, inv2}, []any{alSym("break")}}},
		))))
	}
}

// True when statement `s` unconditionally exits via `return` or `break` (directly or as the tail of `let`/`let*`/`progn`).
// local
func xaAirRtSExitStmtP(s any) any {
	if (!(pairp(s) && alTruthy(xaAirProperListP(s)))) {
		return nil
	} else if (alEq(alHead(s), alSym("return")) || alEq(alHead(s), alSym("break"))) {
		return true
	} else if ((alEq(alHead(s), alSym("let")) || alEq(alHead(s), alSym("let*"))) && (xaListLen(s) >= 3)) {
		return xaAirRtSExitStmtP(alTail(xaAirRtSSplitLast(alTail(alTail(s)), nil)))
	} else if (alEq(alHead(s), alSym("progn")) && pairp(alTail(s))) {
		return xaAirRtSExitStmtP(alTail(xaAirRtSSplitLast(alTail(s), nil)))
	} else {
		return nil
	}
}

// Rewrites a read-only single-statement early-exit scan `body` ending literally in `(set! i (+ i k))` (or `(+ k i)`)
// into `(cons direct-p rewritten-step)`, or `nil` when ineligible.
// local
func xaAirRtSScanToBreak(body any, iSym any, k any) any {
	sp := xaAirRtSSplitLast(body, nil)
	prefix := alHead(sp)
	last := alTail(sp)
	stepOk := alAnd(
		xaAirRtSFormP(last, 3),
		func() any {
			return alAnd(
				alEq(alHead(last), alSym("set!")),
				func() any {
					return alAnd(
						alEq(nth(1, last), iSym),
						func() any {
							return alAnd(
								xaAirRtSFormP(nth(2, last), 3),
								func() any {
									return (alEq(alHead(nth(2, last)), alSym("+")) &&
										((alEq(nth(1, nth(2, last)), iSym) && alEqual(nth(2, nth(2, last)), k)) ||
											(alEqual(nth(1, nth(2, last)), k) && alEq(nth(2, nth(2, last)), iSym))))
								},
							)
						},
					)
				},
			)
		},
	)
	if ((!alTruthy(stepOk)) || (prefix == nil) || (!(alTail(prefix) == nil))) {
		return nil
	} else {
		s := alHead(prefix)
		if (alTruthy(xaAirRtSFormP(s, 3)) &&
			alEq(alHead(s), alSym("if")) &&
			alTruthy(xaAirRtSExitStmtP(nth(2, s))) &&
			alTruthy(xaAirRtSRoSmallP([]any{nth(1, s)}, 30))) {
			litRet := alAnd(
				xaAirRtSFormP(nth(2, s), 2),
				func() any {
					return alAnd(
						alEq(alHead(nth(2, s)), alSym("return")),
						func() any {
							return xaAirRtSI64LitP(nth(1, nth(2, s)))
						},
					)
				},
			)
			return alCons(litRet, []any{
				[]any{
					alSym("if"),
					nth(1, s),
					func() any { if alTruthy(litRet) { return nth(2, s) }; return []any{alSym("break")} }(),
				},
			})
		} else if (pairp(s) &&
			(alEq(alHead(s), alSym("let*")) || alEq(alHead(s), alSym("let"))) &&
			(xaListLen(s) == 3) &&
			alTruthy(xaAirRtSFormP(nth(2, s), 3)) &&
			alEq(alHead(nth(2, s)), alSym("if")) &&
			alTruthy(xaAirRtSExitStmtP(nth(2, nth(2, s)))) &&
			alTruthy(xaAirRtSRoBindsP(nth(1, s), iSym, 30)) &&
			alTruthy(xaAirRtSRoSmallP([]any{nth(1, nth(2, s))}, 25))) {
			return alCons(nil, []any{[]any{alHead(s), nth(1, s), []any{alSym("if"), nth(1, nth(2, s)), []any{alSym("break")}}}})
		} else {
			return nil
		}
	}
}

// Builds a 2x-unrolled stride-`2*k` pre-loop before the 1x cleanup when `body` is a small read-only early-exit scan
// ending strictly in `(set! i (+ i k))` and `i` is the sole loop-mutated local, else `nil`.
// local
func xaAirRtSTryUnroll2x(iSym any, k any, bForm any, bExp any, bAtom any, body any, env any, env2 any, fs any, assigned any, depth any, r1 any) any {
	sb := func() any {
		if ((!(xaSbGet("xa-s-fns", env) == nil)) &&
			alEqual(assigned, []any{alStr(iSym)}) &&
			pairp(body) &&
			pairp(alTail(body))) {
			return xaAirRtSScanToBreak(body, iSym, k)
		} else {
			return nil
		}
	}()
	if (sb == nil) {
		return nil
	} else {
		ub := xaAirRtSU2Build(iSym, k, bForm, bAtom, alTail(sb), env2, fs, assigned, depth)
		if (ub == nil) {
			return nil
		} else {
			inv2 := alHead(ub)
			bot2 := alTail(ub)
			k2 := alWrap((k * 2))
			inv1 := alSym(alCat("xa-s-inv-", alStr(depth), "-0"))
			wrapE := []any{alSym("+"), iSym, k}
			r1Body := alTail(alTail(alHead(r1)))
			tail1 := func() any { if alTruthy(alHead(sb)) { return []any{alSym("if"), []any{alSym("<="), iSym, inv1}, alCons(alSym("progn"), r1Body)} }; return alCons(alSym("while"), alCons([]any{alSym("<="), iSym, inv1}, r1Body)) }()
			u2If := []any{
				alSym("if"),
				[]any{alSym(">="), bExp, k2},
				[]any{alSym("let"), []any{[]any{inv2, alSym("i64"), []any{alSym("-"), inv1, k}}}, bot2},
			}
			return []any{
				alSym("if"),
				[]any{alSym(">="), bExp, k},
				[]any{
					alSym("let"),
					[]any{[]any{inv1, alSym("i64"), []any{alSym("-"), bExp, k}}},
					u2If,
					tail1,
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym(">"), iSym, inv1}, []any{alSym("<"), wrapE, 0}},
						[]any{alSym("trap"), alSym("bounds")},
					},
				},
			}
		}
	}
}

// Theorem 1: zero-slow-loop lowering for `(while (<= (+ i K) bound) body...)` when `i == 0` on entry, exact step `K`,
// no `continue`, strict checked slice access of span >= `K` at `i`, and `fs + (K <= bound)` elides every guard.
// local
func xaAirRtSTryZeroSlowAdd(x any, env any, env2 any, fs any, assigned any, depth any, brk any) any {
	c := nth(1, x)
	body := alTail(alTail(x))
	if (!((!(xaSbGet("xa-s-fns", env) == nil)) &&
		alTruthy(xaAirRtSFormP(c, 3)) &&
		alEq(alHead(c), alSym("<=")) &&
		(!alTruthy(xaAirRtSHasContinueP(body))))) {
		return nil
	} else {
		m := xaAirRtSMatchAddCmp(c, env, assigned)
		if (m == nil) {
			return nil
		} else {
			iSym := nth(0, m)
			k := nth(1, m)
			bForm := nth(2, m)
			bAtom := nth(3, m)
			iNm := alStr(iSym)
			z := xaAirRtSZero()
			if (!(alTruthy(xaAirRtSProve(fs, z, iNm, 0)) &&
				alTruthy(xaAirRtSProve(fs, iNm, z, 0)) &&
				alTruthy(xaAirRtSStepWalk(body, iSym, k, nil)) &&
				alTruthy(xaAirRtSStrictAccessP(body, iSym, k, env)))) {
				return nil
			} else {
				fsF := xaAirRtSFactAdd(fs, z, bAtom, (0 - k))
				xInv := alCons(alSym("while"), alCons([]any{alSym("<="), iSym, []any{alSym("-"), bForm, k}}, body))
				cands := xaAirRtSLoopCands(assigned, fsF, assigned, nil)
				base := xaAirRtSElimAll(fsF, assigned)
				r2 := xaAirRtSWhileFix(xInv, env2, base, cands, brk, assigned)
				if (!(xaAirRtSGuardCount([]any{alHead(r2)}, 0) == 0)) {
					return nil
				} else {
					bExp := xaAirRtSExpr(bForm, alSym("i64"), env, fs)
					u2 := xaAirRtSTryUnroll2x(iSym, k, bForm, bExp, bAtom, body, env, env2, fs, assigned, depth, r2)
					if (!(u2 == nil)) {
						return []any{u2, xaAirRtSJoin(fs, nth(1, r2)), nil, brk}
					} else {
						invSym := alSym(alCat("xa-s-inv-", alStr(depth), "-0"))
						wrapE := []any{alSym("+"), iSym, k}
						exitChk := []any{
							alSym("if"),
							[]any{alSym(">"), iSym, invSym},
							[]any{
								alSym("progn"),
								[]any{alSym("if"), []any{alSym("<"), wrapE, 0}, []any{alSym("trap"), alSym("bounds")}},
								[]any{alSym("break")},
							},
						}
						botLoop := alCons(alSym("while"), alCons([]any{alSym("=="), 1, 1}, append(alTail(alTail(alHead(r2))), []any{exitChk})))
						stmt := []any{
							alSym("if"),
							[]any{alSym(">="), bExp, k},
							[]any{alSym("let"), []any{[]any{invSym, alSym("i64"), []any{alSym("-"), bExp, k}}}, botLoop},
						}
						return []any{stmt, xaAirRtSJoin(fs, nth(1, r2)), nil, brk}
					}
				}
			}
		}
	}
}

// Theorem 2: zero-slow-loop lowering for `(while (<|<= i bound) body...)` with single monotonic IV `i` not proven `>= 0`
// on entry, no `continue`, strict checked slice access at `i`, and `fs + (0 <= i)` eliding every guard in `body`.
// Emits `(if (<|<= i bound) (progn (if (< i 0) (trap bounds)) (while 1 fast-body (if (not-op i bound) (break)))))`.
// local
func xaAirRtSTryZeroSlowIv(x any, env any, fs any, ivs any, r2 any, depth any, assigned any, brk any) any {
	c := nth(1, x)
	body := alTail(alTail(x))
	if (!((!(xaSbGet("xa-s-fns", env) == nil)) &&
		pairp(ivs) &&
		(alTail(ivs) == nil) &&
		alTruthy(xaAirRtSFormP(c, 3)) &&
		(alEq(alHead(c), alSym("<")) || alEq(alHead(c), alSym("<="))) &&
		alEq(nth(1, c), alHead(ivs)) &&
		(!alTruthy(xaAirRtSHasContinueP(body))) &&
		alTruthy(xaAirRtSStrictAccessP(body, alHead(ivs), 1, env)))) {
		return nil
	} else {
		iSym := alHead(ivs)
		bExp := xaAirRtSExpr(nth(2, c), alSym("i64"), env, fs)
		cExp := []any{alHead(c), iSym, bExp}
		negC := []any{
			func() any { if alEq(alHead(c), alSym("<")) { return alSym(">=") }; return alSym(">") }(),
			iSym,
			bExp,
		}
		botLoop := alCons(alSym("while"), alCons([]any{alSym("=="), 1, 1}, append(alTail(alTail(alHead(r2))), []any{[]any{alSym("if"), negC, []any{alSym("break")}}})))
		stmt := []any{
			alSym("if"),
			cExp,
			[]any{
				alSym("progn"),
				[]any{alSym("if"), []any{alSym("<"), iSym, 0}, []any{alSym("trap"), alSym("bounds")}},
				botLoop,
			},
		}
		return []any{stmt, xaAirRtSJoin(xaAirRtSCondFacts(c, nil, env, fs), nth(1, r2)), nil, brk}
	}
}

// Tries one versioning fact set `fs-cand` for loop `x`; returns `(list r-cand guard-count)`.
// local
func xaAirRtSTryVer(x any, env2 any, fsCand any, assigned any, brk any) any {
	rc := xaAirRtSWhileFix(
		x,
		env2,
		xaAirRtSElimAll(fsCand, assigned),
		xaAirRtSLoopCands(assigned, fsCand, assigned, nil),
		brk,
		assigned,
	)
	return []any{rc, xaAirRtSGuardCount([]any{alHead(rc)}, 0)}
}

// Selects and emits the cleanest versioned loop (preferring zero-slow-loop, IV-only, lens-only, then combined) or `r1`.
// local
func xaAirRtSWhileVersion(x any, env any, env2 any, fs any, assigned any, depth any, brk any, r1 any, g1 any, lens any, ivs any) any {
	zsAdd := xaAirRtSTryZeroSlowAdd(x, env, env2, fs, assigned, depth, brk)
	if (!(zsAdd == nil)) {
		return zsAdd
	} else {
		tryIv := func() any { if (ivs == nil) { return nil }; return xaAirRtSTryVer(x, env2, xaAirRtSNonnegIvs(ivs, fs), assigned, brk) }()
		gIv := func() any { if (tryIv == nil) { return g1 }; return nth(1, tryIv) }()
		zsIv := func() any { if ((!(tryIv == nil)) && (gIv == 0)) { return xaAirRtSTryZeroSlowIv(x, env, fs, ivs, nth(0, tryIv), depth, assigned, brk) }; return nil }()
		if (!(zsIv == nil)) {
			return zsIv
		} else {
			tryLn := func() any { if ((gIv == 0) || (lens == nil)) { return nil }; return xaAirRtSTryVer(x, env2, xaAirRtSNonnegLens(lens, fs), assigned, brk) }()
			gLn := func() any { if (tryLn == nil) { return g1 }; return nth(1, tryLn) }()
			tryB := func() any { if ((gIv == 0) || (gLn == 0) || (ivs == nil) || (lens == nil)) { return nil }; return xaAirRtSTryVer(x, env2, xaAirRtSNonnegIvs(ivs, xaAirRtSNonnegLens(lens, fs)), assigned, brk) }()
			gB := func() any { if (tryB == nil) { return g1 }; return nth(1, tryB) }()
			if ((!(tryIv == nil)) && (gIv < g1) && (gIv <= gLn) && (gIv <= gB)) {
				r2 := nth(0, tryIv)
				return []any{
					[]any{
						alSym("if"),
						xaAirRtSIvsTest(ivs),
						xaAirRtSHoistWhile(alHead(r1), assigned, depth),
						xaAirRtSHoistWhile(alHead(r2), assigned, depth),
					},
					xaAirRtSJoin(nth(1, r2), nth(1, r1)),
					nil,
					brk,
				}
			} else if ((!(tryLn == nil)) && (gLn < g1) && (gLn <= gB)) {
				r2 := nth(0, tryLn)
				return []any{
					xaAirRtSEmitVersioned(lens, alHead(r1), alHead(r2), fs, depth, assigned),
					xaAirRtSJoin(nth(1, r2), nth(1, r1)),
					nil,
					brk,
				}
			} else if ((!(tryB == nil)) && (gB < g1)) {
				r2 := nth(0, tryB)
				return []any{
					[]any{
						alSym("if"),
						[]any{alSym("or"), xaAirRtSLensTest(lens), xaAirRtSIvsTest(ivs)},
						xaAirRtSHoistWhile(alHead(r1), assigned, depth),
						xaAirRtSHoistWhile(alHead(r2), assigned, depth),
					},
					xaAirRtSJoin(nth(1, r2), nth(1, r1)),
					nil,
					brk,
				}
			} else {
				return []any{
					xaAirRtSHoistAndInvert(alHead(r1), nth(1, x), env, fs, assigned, depth),
					nth(1, r1),
					nth(2, r1),
					nth(3, r1),
				}
			}
		}
	}
}

// 2x-unrolls an already-proven zero-guard counted stride-8 scan `(while (<|<= i bound) ... (set! i (+ i 8)))`
// on module leaves using `inv2 = bound - 16` (`bound >= 16`, so `i + 16 <= bound` never wraps even at `INT64_MAX`).
// local
func xaAirRtSTryUnroll2xG0(x any, env any, env2 any, fs any, assigned any, depth any, r1 any) any {
	c := nth(1, x)
	body := alTail(alTail(x))
	sb := func() any {
		if ((!(xaSbGet("xa-s-fns", env) == nil)) &&
			(xaSbGet("xa-s-nover", env) == nil) &&
			alTruthy(xaAirRtSFormP(c, 3)) &&
			(alEq(alHead(c), alSym("<")) || alEq(alHead(c), alSym("<="))) &&
			symbolp(nth(1, c)) &&
			symbolp(nth(2, c)) &&
			alEqual(assigned, []any{alStr(nth(1, c))}) &&
			(!(alTruthy(xaAirRtInListP(alStr(nth(2, c)), assigned)))) &&
			alEq(xaAirRtSBinding(nth(1, c), env), alSym("i64")) &&
			alEq(xaAirRtSBinding(nth(2, c), env), alSym("i64")) &&
			alTruthy(xaAirRtSProve(fs, xaAirRtSZero(), alStr(nth(1, c)), 0)) &&
			(!alTruthy(xaAirRtSHasContinueP(body))) &&
			pairp(body) &&
			pairp(alTail(body)) &&
			alTruthy(xaAirRtSStepWalk(body, nth(1, c), 8, nil))) {
			return xaAirRtSScanToBreak(body, nth(1, c), 8)
		} else {
			return nil
		}
	}()
	if (sb == nil) {
		return nil
	} else {
		iSym := nth(1, c)
		bSym := nth(2, c)
		ub := xaAirRtSU2Build(iSym, 8, bSym, alStr(bSym), alTail(sb), env2, fs, assigned, depth)
		if (ub == nil) {
			return nil
		} else {
			return []any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym(">="), bSym, 16},
					[]any{
						alSym("let"),
						[]any{[]any{alHead(ub), alSym("i64"), []any{alSym("-"), bSym, 16}}},
						[]any{alSym("if"), []any{alSym("<="), iSym, alHead(ub)}, alTail(ub)},
					},
				},
				xaAirRtSHoistWhile(alHead(r1), assigned, depth),
			}
		}
	}
}

// Expands a while loop, unrolling tiny constant-trip loops or hoisting invariant test terms and versioning lengths/IVs.
func xaAirRtSWhile(x any, env any, fs any, brk any) any {
	ur := xaAirRtSTryUnrollConst(x, env, fs, brk)
	if (!(ur == nil)) {
		return ur
	} else {
		assigned := xaAirRtSAssigned(alTail(alTail(x)), nil)
		d0 := xaSbGetVal("xa-s-depth", env)
		depth := func() any { if (d0 == nil) { return 0 }; return d0 }()
		env2 := xaSbPut("xa-s-depth", alWrap((depth + 1)), xaSbPut("xa-s-nover", true, env))
		r1 := xaAirRtSWhileFix(
			x,
			env2,
			xaAirRtSElimAll(fs, assigned),
			xaAirRtSLoopCands(assigned, fs, assigned, nil),
			brk,
			assigned,
		)
		g1 := xaAirRtSGuardCount([]any{alHead(r1)}, 0)
		u2g0 := func() any { if (g1 == 0) { return xaAirRtSTryUnroll2xG0(x, env, env2, fs, assigned, depth, r1) }; return nil }()
		if (!(u2g0 == nil)) {
			return []any{u2g0, nth(1, r1), nth(2, r1), nth(3, r1)}
		} else {
			canVer := ((g1 > 0) && (xaSbGet("xa-s-nover", env) == nil))
			lens0 := func() any { if alTruthy(canVer) { return xaAirRtSLoopLens(xaAirRtSSyms([]any{x}, nil), env, fs, nil) }; return nil }()
			lens := func() any { if (lens0 == nil) { return nil }; return xaAirRtSAddCondBound(nth(1, x), env, fs, assigned, lens0) }()
			ivs := func() any { if alTruthy(canVer) { return xaAirRtSMonoIvs(assigned, alTail(alTail(x)), env, fs, nil) }; return nil }()
			if ((lens == nil) && (ivs == nil)) {
				return []any{
					xaAirRtSHoistAndInvert(alHead(r1), nth(1, x), env, fs, assigned, depth),
					nth(1, r1),
					nth(2, r1),
					nth(3, r1),
				}
			} else {
				return xaAirRtSWhileVersion(x, env, env2, fs, assigned, depth, brk, r1, g1, lens, ivs)
			}
		}
	}
}

// Looks up a declared struct-layout descriptor `(size align field-map)` in env or fails with an error.
func xaAirRtSLookupStruct(sname any, env any) any {
	nm := xaAirRtSName(sname)
	stbl := xaSbGetVal("xa-s-structs", env)
	e := func() any { if (stbl == nil) { return nil }; return xaSbGet(nm, stbl) }()
	if (e == nil) {
		panic(alCat("Alien-S: unknown struct-layout ", nm))
	} else {
		return alTail(e)
	}
}

// Looks up a field descriptor `(offset width)` inside a declared struct-layout or fails with an error.
func xaAirRtSLookupField(sname any, fname any, env any) any {
	sd := xaAirRtSLookupStruct(sname, env)
	fnm := xaAirRtSName(fname)
	fe := xaSbGet(fnm, nth(2, sd))
	if (fe == nil) {
		panic(alCat("Alien-S: unknown field ", fnm, " in struct-layout ", xaAirRtSName(sname)))
	} else {
		return alTail(fe)
	}
}

// Returns the byte width of a supported struct-layout field type (`u8`/`u16`/`u32`/`u64`/`i64`) or errors.
func xaAirRtSFieldWidth(ty any) any {
	if alEq(ty, alSym("u8")) {
		return 1
	} else if alEq(ty, alSym("u16")) {
		return 2
	} else if alEq(ty, alSym("u32")) {
		return 4
	} else if (alEq(ty, alSym("u64")) || alEq(ty, alSym("i64"))) {
		return 8
	} else {
		panic("Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64")
	}
}

// Rounds non-negative byte offset up to the next multiple of power-of-two alignment `align`.
func xaAirRtSAlignUp(off any, align any) any {
	rem := alMod(off, align)
	if (rem == 0) {
		return off
	} else {
		return (off + (align - rem))
	}
}

// Parses struct-layout fields into `(total-size max-align field-map)`, enforcing natural or packed alignment.
func xaAirRtSParseFields(fs any, packedP any, off any, maxa any, fmap any) any {
	if (fs == nil) {
		tot := func() any { if alTruthy(packedP) { return off }; return xaAirRtSAlignUp(off, maxa) }()
		if (tot > 65536) {
			panic("Alien-S: struct-layout exceeds 65536-byte limit")
		} else {
			return []any{tot, maxa, fmap}
		}
	} else {
		f := alHead(fs)
		ok := func() any { if alTruthy(xaAirRtSFormP(f, 2)) { return true }; return func() any { panic("Alien-S: expected (field type) in struct-layout") }() }()
		fnm := xaAirRtSName(alHead(f))
		dup := func() any { if (xaSbGet(fnm, fmap) == nil) { return true }; return func() any { panic(alCat("Alien-S: duplicate struct field ", fnm)) }() }()
		w := xaAirRtSFieldWidth(nth(1, f))
		fa := func() any { if alTruthy(packedP) { return 1 }; return w }()
		aoff := xaAirRtSAlignUp(off, fa)
		nmaxa := func() any { if (fa > maxa) { return fa }; return maxa }()
		return xaAirRtSParseFields(alTail(fs), packedP, (aoff + w), nmaxa, xaSbPut(fnm, []any{aoff, w}, fmap))
	}
}

// Parses one `(struct-layout [:packed] Name (field ty) ...)` form and inserts it into `stbl`.
func xaAirRtSParseStruct(form any, stbl any) any {
	rest := alTail(form)
	packedP := (pairp(rest) && symbolp(alHead(rest)) && alEqual(alStr(alHead(rest)), ":packed"))
	after := func() any { if alTruthy(packedP) { return alTail(rest) }; return rest }()
	if (!(pairp(after) && pairp(alTail(after)))) {
		panic("Alien-S: expected (struct-layout [:packed] Name (field ty) ...)")
	} else {
		snm := xaAirRtSName(alHead(after))
		dup := func() any { if (xaSbGet(snm, stbl) == nil) { return true }; return func() any { panic(alCat("Alien-S: duplicate struct-layout ", snm)) }() }()
		desc := xaAirRtSParseFields(alTail(after), packedP, 0, 1, map[any]any{})
		return xaSbPut(snm, desc, stbl)
	}
}

// Returns true if `s` starts with prefix `pfx`.
func xaAirRtSPfxP(s any, pfx any) any {
	n := alLen(pfx)
	return ((alLen(s) >= n) && alEqual(alSub(s, 0, n), pfx))
}

// Validates a module-level typed Alien-S leaf name, rejecting reserved runtime and assembler namespaces.
func xaAirRtSModFnName(x any) any {
	nm := xaAirRtSName(x)
	if (alTruthy(xaAirRtSPfxP(nm, "rt_")) ||
		alTruthy(xaAirRtSPfxP(nm, "_")) ||
		alTruthy(xaAirRtSPfxP(nm, "xa_")) ||
		alTruthy(xaAirRtSPfxP(nm, "m4b_")) ||
		alTruthy(xaAirRtSPfxP(nm, "acr_")) ||
		alTruthy(xaAirRtSPfxP(nm, "xfn_")) ||
		alTruthy(xaAirRtSPfxP(nm, "alien_")) ||
		alEqual(nm, "main")) {
		panic(alCat("Alien-S: reserved leaf name ", nm))
	} else {
		return nm
	}
}

// Extracts parameter kinds (`i64`, `slice-ro`, `slice-mut`) and flattened ABI word count for a leaf signature.
func xaAirRtSParamKinds(ps any, kindsRev any, nwords any) any {
	if (ps == nil) {
		if (nwords > 6) {
			panic("Alien-S: leaf exceeds 6 flattened ABI parameter words")
		} else {
			return reverse(kindsRev)
		}
	} else {
		p := alHead(ps)
		ok := func() any { if alTruthy(xaAirRtSFormP(p, 2)) { return true }; return func() any { panic("Alien-S: expected (name type) parameter") }() }()
		ty := nth(1, p)
		if alEq(ty, alSym("i64")) {
			return xaAirRtSParamKinds(alTail(ps), alCons(alSym("i64"), kindsRev), alWrap((nwords + 1)))
		} else if alEqual(ty, []any{alSym("slice"), alSym("u8")}) {
			return xaAirRtSParamKinds(alTail(ps), alCons(alSym("slice-ro"), kindsRev), alWrap((nwords + 2)))
		} else if alEqual(ty, []any{alSym("slice"), alSym("u8"), alSym("mut")}) {
			return xaAirRtSParamKinds(alTail(ps), alCons(alSym("slice-mut"), kindsRev), alWrap((nwords + 2)))
		} else {
			panic("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")
		}
	}
}

// Typechecks and lowers arguments for `(call-leaf callee arg...)`, checking slice mutability and double-mut lint.
func xaAirRtSCallArgs(args any, kinds any, env any, fs any, seenSl any, acc any) any {
	if ((args == nil) && (kinds == nil)) {
		return reverse(acc)
	} else if ((args == nil) || (kinds == nil)) {
		panic("Alien-S: call-leaf argument count mismatch")
	} else {
		a := alHead(args)
		k := alHead(kinds)
		if alEq(k, alSym("i64")) {
			return xaAirRtSCallArgs(
				alTail(args),
				alTail(kinds),
				env,
				fs,
				seenSl,
				alCons(xaAirRtSExpr(a, alSym("i64"), env, fs), acc),
			)
		} else if (alEq(k, alSym("slice-ro")) || alEq(k, alSym("slice-mut"))) {
			sl := func() any { if alEq(k, alSym("slice-mut")) { return xaAirRtSMutSlice(a, env) }; return xaAirRtSSlice(a, env) }()
			snm := xaAirRtSName(a)
			prev := xaSbGet(snm, seenSl)
			isMut := alEq(k, alSym("slice-mut"))
			aliasOk := func() any { if ((!(prev == nil)) && (alTruthy(isMut) || alTruthy(alTail(prev)))) { return func() any { panic(alCat("Alien-S: call-leaf passes same slice twice with mutable access: ", snm)) }() }; return true }()
			seen1 := xaSbPut(
				snm,
				alOr(isMut, func() any { return alAnd((!(prev == nil)), func() any { return alTail(prev) }) }),
				seenSl,
			)
			return xaAirRtSCallArgs(
				alTail(args),
				alTail(kinds),
				env,
				fs,
				seen1,
				alCons(nth(1, sl), alCons(nth(3, sl), acc)),
			)
		} else {
			panic("Alien-S: internal invalid call-leaf parameter kind")
		}
	}
}

// Parses optional `(attrs isr)` immediately after `-> i64` on a Typed Alien-S `def`, returning `(isr-p . body-stmts)`.
func xaAirRtSParseDefAttrs(tail any) any {
	if (pairp(tail) &&
		pairp(alHead(tail)) &&
		alTruthy(xaAirProperListP(alHead(tail))) &&
		alEq(alHead(alHead(tail)), alSym("attrs"))) {
		as := alTail(alHead(tail))
		body := alTail(tail)
		_body := func() any { if pairp(body) { return true }; return func() any { panic("Alien-S: missing body statements after (attrs ...)") }() }()
		return alCons(xaAirRtSCheckDefAttrs(as, nil), body)
	} else {
		return alCons(nil, tail)
	}
}

// Validates Typed Alien-S leaf attributes (currently only `isr`) and returns true when `isr` is present.
func xaAirRtSCheckDefAttrs(as any, isrP any) any {
	if (as == nil) {
		return isrP
	} else {
		a := alHead(as)
		if alEq(a, alSym("isr")) {
			return xaAirRtSCheckDefAttrs(alTail(as), true)
		} else {
			panic(alCat("Alien-S: unsupported leaf attribute ", formatSexp(a)))
		}
	}
}

// Selects a sync-bearing call only when the checked module graph marks the callee as doing I/O.
// Enforces that `(attrs isr)` leaves may only call other `(attrs isr)` leaves.
func xaAirRtSExpandCallLeaf(callee any, args any, env any, fs any) any {
	cnm := xaAirRtSName(callee)
	ftbl := xaSbGetVal("xa-s-fns", env)
	e := func() any { if (ftbl == nil) { return nil }; return xaSbGet(cnm, ftbl) }()
	if (e == nil) {
		panic(alCat("Alien-S: unknown call-leaf callee ", cnm))
	} else {
		info := alTail(e)
		calleeIsr := alHead(info)
		kinds := alTail(info)
		_isr := func() any { if (alTruthy(xaSbGetVal("xa-s-isr", env)) && (!alTruthy(calleeIsr))) { return func() any { panic(alCat("Alien-S: ISR leaf cannot call non-ISR leaf ", cnm)) }() }; return true }()
		syncs := xaSbGetVal("xa-s-syncs", env)
		op := func() any { if alEq(xaSbGetVal(cnm, syncs), alSym("sync")) { return alSym("xa-s-call-leaf-sync") }; return alSym("xa-s-call-leaf") }()
		return alCons(op, alCons(cnm, xaAirRtSCallArgs(args, kinds, env, fs, map[any]any{}, nil)))
	}
}

// Identifies the Typed Alien-S operations that introduce hardware I/O, ISA, or atomic synchronization.
func xaAirRtSIoOpP(op any) any {
	return alOr(
		alEq(op, alSym("fence-acq")),
		func() any {
			return alOr(
				alEq(op, alSym("fence-rel")),
				func() any {
					return alOr(
						alEq(op, alSym("fence-seq")),
						func() any {
							return alOr(
								alEq(op, alSym("mmio-load-u8")),
								func() any {
									return alOr(
										alEq(op, alSym("mmio-load-u16")),
										func() any {
											return alOr(
												alEq(op, alSym("mmio-load-u32")),
												func() any {
													return alOr(
														alEq(op, alSym("mmio-load-u64")),
														func() any {
															return alOr(
																alEq(op, alSym("mmio-put-u8!")),
																func() any {
																	return alOr(
																		alEq(op, alSym("mmio-put-u16!")),
																		func() any {
																			return alOr(
																				alEq(op, alSym("mmio-put-u32!")),
																				func() any {
																					return alOr(
																						alEq(op, alSym("mmio-put-u64!")),
																						func() any {
																							return alOr(
																								alEq(op, alSym("atomic-load-acq-u64")),
																								func() any {
																									return alOr(
																										alEq(op, alSym("atomic-store-rel-u64!")),
																										func() any {
																											return alOr(
																												alEq(op, alSym("atomic-cas-u64!")),
																												func() any {
																													return alOr(
																														alEq(op, alSym("atomic-xadd-u64!")),
																														func() any {
																															return alOr(
																																xaAirRtSIsaExprP(op),
																																func() any {
																																	return alOr(xaAirRtSIsaStmtP(op), func() any { return xaAirRtSIsaMvP(op) })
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
				},
			)
		},
	)
}

// Pushes let initializers, not bindings themselves: a variable name is not an operator.
func xaAirRtSPushInits(bindings any, stk any) any {
	if (!pairp(bindings)) {
		return stk
	} else {
		b := alHead(bindings)
		return xaAirRtSPushInits(
			alTail(bindings),
			func() any { if (pairp(b) && alTruthy(xaAirProperListP(b)) && (xaListLen(b) == 3)) { return alCons(nth(2, b), stk) }; return stk }(),
		)
	}
}

// Collects dependencies as (distinct-callees . direct-sync) from expression and statement nodes.
func xaAirRtSCollectDeps(stk any, callees any, sync any) any {
	if (stk == nil) {
		return alCons(callees, sync)
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if (!(pairp(x) && alTruthy(xaAirProperListP(x)))) {
			return xaAirRtSCollectDeps(rest, callees, sync)
		} else {
			op := alHead(x)
			args := alTail(x)
			if ((alEq(op, alSym("let")) || alEq(op, alSym("let*"))) && pairp(args)) {
				return xaAirRtSCollectDeps(
					xaAirRtSPushInits(alHead(args), xaAppendFast(alTail(args), rest)),
					callees,
					sync,
				)
			} else if (alEq(op, alSym("let-mv")) && pairp(args) && pairp(alTail(args))) {
				return xaAirRtSCollectDeps(xaAppendFast(alTail(args), rest), callees, sync)
			} else if (alEq(op, alSym("call-leaf")) && pairp(args) && symbolp(alHead(args))) {
				nm := alStr(alHead(args))
				cs := func() any { if alTruthy(xaAirRtInListP(nm, callees)) { return callees }; return alCons(nm, callees) }()
				return xaAirRtSCollectDeps(xaAppendFast(alTail(args), rest), cs, sync)
			} else {
				tail := xaAppendFast(args, rest)
				todo := func() any { if pairp(op) { return alCons(op, tail) }; return tail }()
				return xaAirRtSCollectDeps(todo, callees, alOr(sync, func() any { return xaAirRtSIoOpP(op) }))
			}
		}
	}
}

// Queries already-completed callees in dependency order to propagate synchronization transitively.
func xaAirRtSSyncCalleeP(callees any, state any) any {
	if (callees == nil) {
		return nil
	} else if alEq(xaSbGetVal(alHead(callees), state), alSym("sync")) {
		return true
	} else {
		return xaAirRtSSyncCalleeP(alTail(callees), state)
	}
}

// Checks the leaf graph for cycles and finalizes each callee's synchronization effect before its callers.
func xaAirRtSDagDfs(stk any, edges any, state any) any {
	if (stk == nil) {
		return state
	} else {
		top := alHead(stk)
		kind := alHead(top)
		nm := alTail(top)
		mark := xaSbGetVal(nm, state)
		if alEq(kind, alSym("done")) {
			dep := xaSbGetVal(nm, edges)
			sync := alAnd(
				pairp(dep),
				func() any {
					return alOr(alTail(dep), func() any { return xaAirRtSSyncCalleeP(alHead(dep), state) })
				},
			)
			return xaAirRtSDagDfs(
				alTail(stk),
				edges,
				xaSbPut(
					nm,
					func() any { if alTruthy(sync) { return alSym("sync") }; return alSym("nosync") }(),
					state,
				),
			)
		} else if alEq(mark, alSym("gray")) {
			panic(alCat("Alien-S: recursive call-leaf cycle involving ", nm))
		} else if (!(mark == nil)) {
			return xaAirRtSDagDfs(alTail(stk), edges, state)
		} else {
			dep := xaSbGetVal(nm, edges)
			return xaAirRtSDagDfs(
				xaAirRtSPushVisits(
					func() any { if pairp(dep) { return alHead(dep) }; return nil }(),
					alCons(alCons(alSym("done"), nm), alTail(stk)),
				),
				edges,
				xaSbPut(nm, alSym("gray"), state),
			)
		}
	}
}

// Pushes `(visit . callee)` entries onto the DFS worklist.
func xaAirRtSPushVisits(cs any, stk any) any {
	if (cs == nil) {
		return stk
	} else {
		return xaAirRtSPushVisits(alTail(cs), alCons(alCons(alSym("visit"), alHead(cs)), stk))
	}
}

// Checks every leaf and returns the finalized name-to-sync-mark map.
func xaAirRtSCheckDag(names any, edges any, state any) any {
	if (names == nil) {
		return state
	} else {
		return xaAirRtSCheckDag(
			alTail(names),
			edges,
			xaAirRtSDagDfs([]any{alCons(alSym("visit"), alHead(names))}, edges, state),
		)
	}
}

// Scans a typed Alien-S module's forms into `(structs fns edges def-forms def-names)`.
func xaAirRtSScanMod(forms any, stbl any, ftbl any, edges any, defs any, names any) any {
	if (forms == nil) {
		return []any{stbl, ftbl, edges, reverse(defs), reverse(names)}
	} else {
		f := alHead(forms)
		if (!(pairp(f) && alTruthy(xaAirProperListP(f)))) {
			panic("Alien-S: expected (struct-layout ...) or (def ...) in module")
		} else if alEq(alHead(f), alSym("struct-layout")) {
			return xaAirRtSScanMod(alTail(forms), xaAirRtSParseStruct(f, stbl), ftbl, edges, defs, names)
		} else if (alEq(alHead(f), alSym("def")) &&
			(xaListLen(f) >= 6) &&
			alTruthy(xaAirProperListP(nth(2, f))) &&
			alEq(nth(3, f), alSym("->")) &&
			alEq(nth(4, f), alSym("i64"))) {
			nm := xaAirRtSModFnName(nth(1, f))
			dup := func() any { if (xaSbGet(nm, ftbl) == nil) { return true }; return func() any { panic(alCat("Alien-S: duplicate leaf def ", nm)) }() }()
			kinds := xaAirRtSParamKinds(nth(2, f), nil, 0)
			ap := xaAirRtSParseDefAttrs(alTail(alTail(alTail(alTail(alTail(f))))))
			isrP := alHead(ap)
			src := alTail(ap)
			dep := xaAirRtSCollectDeps(src, nil, nil)
			return xaAirRtSScanMod(
				alTail(forms),
				stbl,
				xaSbPut(nm, alCons(isrP, kinds), ftbl),
				xaSbPut(nm, dep, edges),
				alCons(f, defs),
				alCons(nm, names),
			)
		} else {
			panic("Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...) in module")
		}
	}
}

// Expands a typed Alien-S leaf with explicit struct-layout and sibling-leaf tables into a noguard routine form.
func xaAirRtSExpandIn(form any, stbl any, ftbl any, syncs any) any {
	if (!(pairp(form) &&
		alTruthy(xaAirProperListP(form)) &&
		(xaListLen(form) >= 6) &&
		alEq(alHead(form), alSym("def")) &&
		alTruthy(xaAirProperListP(nth(2, form))) &&
		alEq(nth(3, form), alSym("->")) &&
		alEq(nth(4, form), alSym("i64")))) {
		panic("Alien-S: expected (def name (params...) -> i64 statements...)")
	} else {
		name := xaAirRtSName(nth(1, form))
		p := xaAirRtSParams(nth(2, form), map[any]any{}, nil, nil)
		ap := xaAirRtSParseDefAttrs(alTail(alTail(alTail(alTail(alTail(form))))))
		isrP := alHead(ap)
		src := alTail(ap)
		env0 := xaSbPut("xa-s-rel", xaAirRtSRelevant(src, xaAirRtSSliceSyms(nth(2, form), nil)), nth(0, p))
		env1 := func() any { if (stbl == nil) { return env0 }; return xaSbPut("xa-s-structs", stbl, env0) }()
		env2 := func() any { if (ftbl == nil) { return env1 }; return xaSbPut("xa-s-syncs", syncs, xaSbPut("xa-s-fns", ftbl, env1)) }()
		env := func() any { if alTruthy(isrP) { return xaSbPut("xa-s-isr", true, env2) }; return env2 }()
		body := nth(0, xaAirRtSStmts(src, env, nil, alSym("none"), nil, nil))
		ptrs := nth(2, p)
		stmts := func() any { if (ptrs == nil) { return body }; return []any{alCons(alSym("let"), alCons(ptrs, body))} }()
		rattrs := func() any {
			if alTruthy(isrP) {
				return []any{alSym("attrs"), alSym("noguard"), alSym("no-tc"), alSym("isr")}
			} else if (ftbl == nil) {
				return []any{alSym("attrs"), alSym("noguard")}
			} else {
				return []any{alSym("attrs"), alSym("noguard"), alSym("no-tc")}
			}
		}()
		return append(
			[]any{alSym("routine"), name, nth(1, p), alSym("->"), []any{alSym("i64")}, rattrs},
			stmts,
		)
	}
}

// Expands a single standalone typed Alien-S leaf `(def name (params...) -> i64 stmts...)` into a noguard routine form.
func xaAirRtSExpand(form any) any {
	return xaAirRtSExpandIn(form, nil, nil, nil)
}

// Expands all def forms in a scanned module into routine ASTs in declaration order.
func xaAirRtSExpandDefs(defs any, stbl any, ftbl any, syncs any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		return xaAirRtSExpandDefs(
			alTail(defs),
			stbl,
			ftbl,
			syncs,
			alCons(xaAirRtSExpandIn(alHead(defs), stbl, ftbl, syncs), acc),
		)
	}
}

// Expands a typed Alien-S module containing `(struct-layout ...)` and `(def ...)` leaves into noguard routines.
func xaAirRtSExpandMod(forms any) any {
	sc := xaAirRtSScanMod(forms, map[any]any{}, map[any]any{}, map[any]any{}, nil, nil)
	stbl := nth(0, sc)
	ftbl := nth(1, sc)
	edges := nth(2, sc)
	defs := nth(3, sc)
	names := nth(4, sc)
	syncs := xaAirRtSCheckDag(names, edges, map[any]any{})
	return xaAirRtSExpandDefs(defs, stbl, ftbl, syncs, nil)
}

// Returns `(e . K)` (`0 <= K <= 2147483647`) matching signed upper-bound on `i64` local `e` (`hi-p` = `t`: `>`/`>=`; `nil`: `<=`/`<`).
// local
func xaAirRtSUrangeK(c any, env any, hiP any) any {
	if (!(alTruthy(xaAirRtSFormP(c, 3)))) {
		return nil
	} else {
		op := alHead(c)
		a := nth(1, c)
		b := nth(2, c)
		s1 := func() any { if alTruthy(hiP) { return alSym(">") }; return alSym("<=") }()
		s2 := func() any { if alTruthy(hiP) { return alSym("<") }; return alSym(">=") }()
		w1 := func() any { if alTruthy(hiP) { return alSym(">=") }; return alSym("<") }()
		w2 := func() any { if alTruthy(hiP) { return alSym("<=") }; return alSym(">") }()
		p := func() any {
			if (alEq(op, s1) || alEq(op, w1)) {
				return alCons(a, b)
			} else if (alEq(op, s2) || alEq(op, w2)) {
				return alCons(b, a)
			} else {
				return nil
			}
		}()
		adj := func() any { if (alEq(op, w1) || alEq(op, w2)) { return 1 }; return 0 }()
		if ((!(p == nil)) &&
			symbolp(alHead(p)) &&
			numberp(alTail(p)) &&
			(!f64p(alTail(p))) &&
			(alTail(p) >= adj) &&
			(alTail(p) <= (2147483647 + adj)) &&
			alEq(xaAirRtSBinding(alHead(p), env), alSym("i64"))) {
			return alCons(alHead(p), (alTail(p) - adj))
		} else {
			return nil
		}
	}
}

// Returns local `i64` symbol `e` when `c` is `(< e 0)`/`(> 0 e)` (`or-p` true) or `(>= e 0)`/`(<= 0 e)` (`or-p` nil).
// local
func xaAirRtSZeroCmpSym(c any, env any, orP any) any {
	o1 := func() any { if alTruthy(orP) { return alSym("<") }; return alSym(">=") }()
	o2 := func() any { if alTruthy(orP) { return alSym(">") }; return alSym("<=") }()
	if (!(alTruthy(xaAirRtSFormP(c, 3)))) {
		return nil
	} else {
		s := func() any {
			if (alEq(alHead(c), o1) && alEqual(nth(2, c), 0)) {
				return nth(1, c)
			} else if (alEq(alHead(c), o2) && alEqual(nth(1, c), 0)) {
				return nth(2, c)
			} else {
				return nil
			}
		}()
		if (symbolp(s) && alEq(xaAirRtSBinding(s, env), alSym("i64"))) {
			return s
		} else {
			return nil
		}
	}
}

// Fuses adjacent 1-bit-differing `(!= e C1)`+`(!= e C2)` (`and`) or `(= e C1)`+`(= e C2)` (`or`) on `i64` local `e`.
// local
func xaAirRtSFuse1bit(c1 any, c2 any, env any, orP any) any {
	op := func() any { if alTruthy(orP) { return alSym("=") }; return alSym("!=") }()
	if (alTruthy(xaAirRtSFormP(c1, 3)) &&
		alTruthy(xaAirRtSFormP(c2, 3)) &&
		alEq(alHead(c1), op) &&
		alEq(alHead(c2), op) &&
		symbolp(nth(1, c1)) &&
		alEq(nth(1, c1), nth(1, c2)) &&
		alEq(xaAirRtSBinding(nth(1, c1), env), alSym("i64")) &&
		numberp(nth(2, c1)) &&
		(!(f64p(nth(2, c1)))) &&
		numberp(nth(2, c2)) &&
		(!(f64p(nth(2, c2)))) &&
		(nth(2, c1) >= 0) &&
		(nth(2, c1) <= 2147483647) &&
		(nth(2, c2) >= 0) &&
		(nth(2, c2) <= 2147483647)) {
		d := (nth(2, c1) ^ nth(2, c2))
		if ((d > 0) && ((d & alWrap((d - 1))) == 0)) {
			return []any{
				op,
				[]any{alSym("bit-and"), nth(1, c1), []any{alSym("bit-not"), d}},
				(nth(2, c1) & nth(2, c2)),
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Fuses adjacent signed zero+bound comparisons or 1-bit-differing constant equalities in `or`/`and`.
// Bit-exact for all 64-bit signed `e` (including `INT64_MIN` and `-1`) when `0 <= K <= 2^31 - 1`.
// local
func xaAirRtSFuseUrange(cs any, env any, orP any, acc any) any {
	joinOp := func() any { if alTruthy(orP) { return alSym("or") }; return alSym("and") }()
	uop := func() any { if alTruthy(orP) { return alSym("u>") }; return alSym("u<=") }()
	if (cs == nil) {
		r := reverse(acc)
		if (alTail(r) == nil) {
			return alHead(r)
		} else {
			return alCons(joinOp, r)
		}
	} else if (alTail(cs) == nil) {
		return xaAirRtSFuseUrange(nil, env, orP, alCons(alHead(cs), acc))
	} else {
		c1 := alHead(cs)
		c2 := alHead(alTail(cs))
		b1 := xaAirRtSFuse1bit(c1, c2, env, orP)
		s1 := func() any { if (b1 == nil) { return xaAirRtSZeroCmpSym(c1, env, orP) }; return nil }()
		p2 := func() any { if (s1 == nil) { return nil }; return xaAirRtSUrangeK(c2, env, orP) }()
		s2 := func() any { if ((b1 == nil) && (p2 == nil)) { return xaAirRtSZeroCmpSym(c2, env, orP) }; return nil }()
		p1 := func() any { if (s2 == nil) { return nil }; return xaAirRtSUrangeK(c1, env, orP) }()
		if (!(b1 == nil)) {
			return xaAirRtSFuseUrange(alTail(alTail(cs)), env, orP, alCons(b1, acc))
		} else if ((!(s1 == nil)) && (!(p2 == nil)) && alEq(s1, alHead(p2))) {
			return xaAirRtSFuseUrange(alTail(alTail(cs)), env, orP, alCons([]any{uop, s1, alTail(p2)}, acc))
		} else if ((!(s2 == nil)) && (!(p1 == nil)) && alEq(s2, alHead(p1))) {
			return xaAirRtSFuseUrange(alTail(alTail(cs)), env, orP, alCons([]any{uop, s2, alTail(p1)}, acc))
		} else {
			return xaAirRtSFuseUrange(alTail(cs), env, orP, alCons(c1, acc))
		}
	}
}

// Drops operands of a top-level `and` proven true (or `or` proven false) by `fs`, fuses signed range checks on pure
// `i64` locals into unsigned `(u> e K)` / `(u<= e K)`, and simplifies `(>=|< a (+ b 1))` when `b + 1` cannot overflow.
func xaAirRtSFoldCond(c any, env any, fs any) any {
	if (pairp(c) && alEq(alHead(c), alSym("and")) && pairp(alTail(c))) {
		c1 := xaAirRtSFoldAnd(c, env, fs)
		if (pairp(c1) && alEq(alHead(c1), alSym("and")) && pairp(alTail(c1))) {
			return xaAirRtSFuseUrange(alTail(c1), env, nil, nil)
		} else {
			return c1
		}
	} else if (pairp(c) && alEq(alHead(c), alSym("or")) && pairp(alTail(c))) {
		c1 := xaAirRtSFoldOrLoop(alTail(c), env, fs, nil)
		if (pairp(c1) && alEq(alHead(c1), alSym("or")) && pairp(alTail(c1))) {
			return xaAirRtSFuseUrange(alTail(c1), env, true, nil)
		} else {
			return c1
		}
	} else if (alTruthy(xaAirRtSFormP(c, 3)) &&
		(alEq(alHead(c), alSym(">=")) || alEq(alHead(c), alSym("<"))) &&
		alTruthy(xaAirRtSFormP(nth(2, c), 3)) &&
		alEq(alHead(nth(2, c)), alSym("+")) &&
		symbolp(nth(1, nth(2, c))) &&
		alEqual(nth(2, nth(2, c)), 1) &&
		alTruthy(xaAirRtSProve(fs, alStr(nth(1, nth(2, c))), xaAirRtSZero(), 4294967295))) {
		return []any{
			func() any { if alEq(alHead(c), alSym(">=")) { return alSym(">") }; return alSym("<=") }(),
			nth(1, c),
			nth(1, nth(2, c)),
		}
	} else {
		return c
	}
}

// Walks `or` operands, skipping any proven false under `fs` and assuming each kept operand false for the rest.
func xaAirRtSFoldOrLoop(cs any, env any, fs any, acc any) any {
	if (cs == nil) {
		if (alTail(acc) == nil) {
			return alHead(acc)
		} else {
			return alCons(alSym("or"), reverse(acc))
		}
	} else if ((alTail(cs) == nil) && (acc == nil)) {
		return alHead(cs)
	} else if alTruthy(xaAirRtSProvenP([]any{alSym("not"), alHead(cs)}, env, fs)) {
		return xaAirRtSFoldOrLoop(alTail(cs), env, fs, acc)
	} else {
		return xaAirRtSFoldOrLoop(
			alTail(cs),
			env,
			xaAirRtSCondFacts(alHead(cs), nil, env, fs),
			alCons(alHead(cs), acc),
		)
	}
}

// Combines `(or (< a 0) (< b K) rest...)` (`a`, `b` symbols, `1 <= K <= 4096`) into a single sign test
// `(< (or (or a b) (- b K)) 0)`, sharing `xa-s-lim-0 = (- b K)` when `rest` checks `(> off (- b K))`.
// Exact for all 64-bit signed `(a, b)` including `INT64_MIN`.
func xaAirRtSEmitIfFused(c any, thenS any, elseS any, hasElse any) any {
	if (pairp(c) && alEq(alHead(c), alSym("or")) && pairp(alTail(c)) && pairp(alTail(alTail(c)))) {
		c1 := nth(1, c)
		c2 := nth(2, c)
		rest := alTail(alTail(alTail(c)))
		if (alTruthy(xaAirRtSFormP(c1, 3)) &&
			alEq(alHead(c1), alSym("<")) &&
			symbolp(nth(1, c1)) &&
			alEqual(nth(2, c1), 0) &&
			alTruthy(xaAirRtSFormP(c2, 3)) &&
			alEq(alHead(c2), alSym("<")) &&
			symbolp(nth(1, c2)) &&
			alTruthy(func() any {
				k := nth(2, c2)
				return (numberp(k) && (!f64p(k)) && (k >= 1) && (k <= 4096))
			}())) {
			a := nth(1, c1)
			b := nth(1, c2)
			k := nth(2, c2)
			if (pairp(rest) &&
				(alTail(rest) == nil) &&
				alTruthy(xaAirRtSFormP(alHead(rest), 3)) &&
				alEq(alHead(alHead(rest)), alSym(">")) &&
				alEqual(nth(2, alHead(rest)), []any{alSym("-"), b, k})) {
				lim := alSym("xa-s-lim-0")
				nc := []any{
					alSym("or"),
					[]any{alSym("<"), []any{alSym("or"), []any{alSym("or"), a, b}, lim}, 0},
					[]any{alSym(">"), nth(1, alHead(rest)), lim},
				}
				return []any{
					alSym("let"),
					[]any{[]any{lim, alSym("i64"), []any{alSym("-"), b, k}}},
					func() any { if alTruthy(hasElse) { return []any{alSym("if"), nc, thenS, elseS} }; return []any{alSym("if"), nc, thenS} }(),
				}
			} else {
				sTest := []any{alSym("<"), []any{alSym("or"), []any{alSym("or"), a, b}, []any{alSym("-"), b, k}}, 0}
				nc := func() any { if (rest == nil) { return sTest }; return alCons(alSym("or"), alCons(sTest, rest)) }()
				if alTruthy(hasElse) {
					return []any{alSym("if"), nc, thenS, elseS}
				} else {
					return []any{alSym("if"), nc, thenS}
				}
			}
		} else if alTruthy(hasElse) {
			return []any{alSym("if"), c, thenS, elseS}
		} else {
			return []any{alSym("if"), c, thenS}
		}
	} else if alTruthy(hasElse) {
		return []any{alSym("if"), c, thenS, elseS}
	} else {
		return []any{alSym("if"), c, thenS}
	}
}

// True when worklist `wl` contains a `(continue)` outside any nested `while` loop (tail-recursive for Stage-0).
func xaAirRtSHasContinueP(wl any) any {
	if (!pairp(wl)) {
		return nil
	} else {
		f := alHead(wl)
		if (pairp(f) && alEq(alHead(f), alSym("continue"))) {
			return true
		} else if (pairp(f) && alEq(alHead(f), alSym("while"))) {
			return xaAirRtSHasContinueP(alTail(wl))
		} else if pairp(f) {
			return xaAirRtSHasContinueP(alCons(alHead(f), alCons(alTail(f), alTail(wl))))
		} else {
			return xaAirRtSHasContinueP(alTail(wl))
		}
	}
}

// True when symbol `a` is proven equal to symbol `b` in bounds facts `fs` (or syntactically identical).
func xaAirRtSSymEqP(a any, b any, fs any) any {
	return alOr(
		alEq(a, b),
		func() any {
			return alAnd(
				symbolp(a),
				func() any {
					return alAnd(
						symbolp(b),
						func() any {
							return func() any {
								an := alStr(a)
								bn := alStr(b)
								return alAnd(xaAirRtSProve(fs, an, bn, 0), func() any { return xaAirRtSProve(fs, bn, an, 0) })
							}()
						},
					)
				},
			)
		},
	)
}

// Inverts a versioned fast loop `(while (<= v (- bound K)) body...)` into a single range guard plus bottom-tested loop
// `(if (lens-test lens) slow (if (>= bound K) (let ((inv (- bound K))) (while 1 body... (if (> v inv) (break))))))`
// whenever `v` is proven 0 on entry, `1 <= K <= 4096`, `bound` is invariant and non-wrapping for `bound - K`, and `body` has no `continue`.
func xaAirRtSTryInvertVersioned(lens any, slowHoisted any, fastStmt any, fs any, depth any, assigned any) any {
	if ((lens == nil) || (!pairp(fastStmt)) || (!(alEq(alHead(fastStmt), alSym("while"))))) {
		return nil
	} else {
		condE := nth(1, fastStmt)
		body := alTail(alTail(fastStmt))
		if (alTruthy(xaAirRtSFormP(condE, 3)) &&
			alEq(alHead(condE), alSym("<=")) &&
			symbolp(nth(1, condE)) &&
			alTruthy(xaAirRtSFormP(nth(2, condE), 3)) &&
			alEq(alHead(nth(2, condE)), alSym("-")) &&
			symbolp(nth(1, nth(2, condE))) &&
			(!(alTruthy(xaAirRtInListP(alStr(nth(1, nth(2, condE))), assigned)))) &&
			alTruthy(func() any {
				k := nth(2, nth(2, condE))
				bs := nth(1, nth(2, condE))
				return alAnd(
					numberp(k),
					func() any {
						return alAnd(
							(!f64p(k)),
							func() any {
								return alAnd(
									(k >= 1),
									func() any {
										return alAnd(
											(k <= 4096),
											func() any {
												return alOr(
													xaAirRtSSymEqAnyP(bs, lens, fs),
													func() any {
														return xaAirRtSRoomP(fs, alStr(bs), (0 - k))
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
			}()) &&
			alTruthy(func() any {
				vn := alStr(nth(1, condE))
				return alAnd(
					xaAirRtSProve(fs, xaAirRtSZero(), vn, 0),
					func() any {
						return xaAirRtSProve(fs, vn, xaAirRtSZero(), 0)
					},
				)
			}()) &&
			(!alTruthy(xaAirRtSHasContinueP(body)))) {
			vSym := nth(1, condE)
			boundSym := nth(1, nth(2, condE))
			k := nth(2, nth(2, condE))
			invSym := alSym(alCat("xa-s-inv-", alStr(depth), "-0"))
			botLoop := alCons(alSym("while"), alCons([]any{alSym("=="), 1, 1}, append(body, []any{[]any{alSym("if"), []any{alSym(">"), vSym, invSym}, []any{alSym("break")}}})))
			return []any{
				alSym("if"),
				xaAirRtSLensTest(lens),
				slowHoisted,
				[]any{
					alSym("if"),
					[]any{alSym(">="), boundSym, k},
					[]any{alSym("let"), []any{[]any{invSym, alSym("i64"), []any{alSym("-"), boundSym, k}}}, botLoop},
				},
			}
		} else {
			return nil
		}
	}
}

// Emit a versioned while loop, preferring bottom-tested single-guard inversion when eligible.
func xaAirRtSEmitVersioned(lens any, slow any, fast any, fs any, depth any, assigned any) any {
	slowH := xaAirRtSHoistWhile(slow, assigned, depth)
	inv := xaAirRtSTryInvertVersioned(lens, slowH, fast, fs, depth, assigned)
	if (!(inv == nil)) {
		return inv
	} else {
		return []any{alSym("if"), xaAirRtSLensTest(lens), slowH, xaAirRtSHoistWhile(fast, assigned, depth)}
	}
}

// True when `op` is a single-value Typed Alien-S ISA expression intrinsic.
func xaAirRtSIsaExprP(op any) any {
	return xaAirRtInListP(
		op,
		[]any{
			alSym("x64-in8"),
			alSym("x64-in16"),
			alSym("x64-in32"),
			alSym("x64-rdmsr"),
			alSym("x64-rdtsc"),
			alSym("a64-mrs"),
		},
	)
}

// True when `op` is a void Typed Alien-S ISA statement intrinsic.
func xaAirRtSIsaStmtP(op any) any {
	return xaAirRtInListP(
		op,
		[]any{
			alSym("x64-out8!"),
			alSym("x64-out16!"),
			alSym("x64-out32!"),
			alSym("x64-wrmsr!"),
			alSym("x64-hlt"),
			alSym("a64-msr!"),
			alSym("a64-wfi"),
			alSym("a64-dc-cvac"),
			alSym("a64-dc-civac"),
			alSym("a64-dc-ivac"),
			alSym("a64-ic-ivau"),
			alSym("a64-dsb-sy"),
			alSym("a64-dsb-ish"),
			alSym("a64-dsb-ishst"),
			alSym("a64-isb"),
		},
	)
}

// True when `op` is a multi-value Typed Alien-S ISA intrinsic bound via `let-mv`.
func xaAirRtSIsaMvP(op any) any {
	return xaAirRtInListP(
		op,
		[]any{
			alSym("x64-cpuid"),
			alSym("x64-rdrand"),
			alSym("x64-rdseed"),
			alSym("a64-rndr"),
			alSym("a64-rndrrs"),
			alSym("a64-hvc0"),
			alSym("a64-smc0"),
		},
	)
}

// Validates an allowlisted AArch64 system register symbol for read (`"r"`) or write (`"w"`) access.
// local
func xaAirRtSChkSysreg(sym any, dir any) any {
	okSym := func() any { if (symbolp(sym) && (!(sym == nil))) { return true }; return func() any { panic("Alien-S: a64-mrs/a64-msr! expects a system register symbol") }() }()
	nm := alStr(sym)
	info := xaAirA64SysregInfo(nm)
	if (info == nil) {
		panic(alCat("Alien-S: disallowed or unknown AArch64 sysreg ", nm))
	} else if (alEqual(dir, "r") && alEqual(nth(1, info), "wo")) {
		panic(alCat("Alien-S: cannot read write-only AArch64 sysreg ", nm))
	} else if (alEqual(dir, "w") && alEqual(nth(1, info), "ro")) {
		panic(alCat("Alien-S: cannot write read-only AArch64 sysreg ", nm))
	} else {
		return nm
	}
}

// Expands a list of `i64` ISA arguments left-to-right.
// local
func xaAirRtSIsaArgs(xs any, env any, fs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirRtSIsaArgs(
			alTail(xs),
			env,
			fs,
			alCons(xaAirRtSExpr(alHead(xs), alSym("i64"), env, fs), acc),
		)
	}
}

// Expands a single-value Typed Alien-S ISA expression into an Alien-S v2 `(isa ...)` form.
func xaAirRtSExpandIsaExpr(x any, env any, fs any) any {
	op := alHead(x)
	n := xaListLen(x)
	if (alEq(op, alSym("a64-mrs")) && (n == 2)) {
		return []any{alSym("isa"), "a64-mrs", xaAirRtSChkSysreg(nth(1, x), "r")}
	} else if (alEq(op, alSym("x64-rdtsc")) && (n == 1)) {
		return []any{alSym("isa"), "x64-rdtsc"}
	} else if (alTruthy(xaAirRtInListP(
			op,
			[]any{alSym("x64-in8"), alSym("x64-in16"), alSym("x64-in32"), alSym("x64-rdmsr")},
		)) &&
		(n == 2)) {
		return []any{alSym("isa"), alStr(op), xaAirRtSExpr(nth(1, x), alSym("i64"), env, fs)}
	} else {
		panic(alCat("Alien-S: wrong operand count for ISA intrinsic ", alStr(op)))
	}
}

// Expands a void Typed Alien-S ISA statement into an Alien-S v2 `(isa-void ...)` form.
func xaAirRtSExpandIsaStmt(x any, env any, fs any) any {
	op := alHead(x)
	n := xaListLen(x)
	if (alEq(op, alSym("a64-msr!")) && (n == 3)) {
		return []any{
			alSym("isa-void"),
			"a64-msr",
			xaAirRtSChkSysreg(nth(1, x), "w"),
			xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs),
		}
	} else if (alTruthy(xaAirRtInListP(
			op,
			[]any{
				alSym("x64-hlt"),
				alSym("a64-wfi"),
				alSym("a64-dsb-sy"),
				alSym("a64-dsb-ish"),
				alSym("a64-dsb-ishst"),
				alSym("a64-isb"),
			},
		)) &&
		(n == 1)) {
		return []any{alSym("isa-void"), alStr(op)}
	} else if (alTruthy(xaAirRtInListP(
			op,
			[]any{alSym("a64-dc-cvac"), alSym("a64-dc-civac"), alSym("a64-dc-ivac"), alSym("a64-ic-ivau")},
		)) &&
		(n == 2)) {
		return []any{alSym("isa-void"), alStr(op), xaAirRtSExpr(nth(1, x), alSym("i64"), env, fs)}
	} else if (alTruthy(xaAirRtInListP(
			op,
			[]any{alSym("x64-out8!"), alSym("x64-out16!"), alSym("x64-out32!"), alSym("x64-wrmsr!")},
		)) &&
		(n == 3)) {
		kind := func() any {
			if alEq(op, alSym("x64-out8!")) {
				return "x64-out8"
			} else if alEq(op, alSym("x64-out16!")) {
				return "x64-out16"
			} else if alEq(op, alSym("x64-out32!")) {
				return "x64-out32"
			} else {
				return "x64-wrmsr"
			}
		}()
		return []any{
			alSym("isa-void"),
			kind,
			xaAirRtSExpr(nth(1, x), alSym("i64"), env, fs),
			xaAirRtSExpr(nth(2, x), alSym("i64"), env, fs),
		}
	} else {
		panic(alCat("Alien-S: wrong operand count for ISA statement ", alStr(op)))
	}
}

// Validates `(let-mv ((name i64) ...) ...)` binding slots, returning `(bindings body-env facts names)`.
// local
func xaAirRtSMvBinds(bs any, env any, fs any, seen any, acc any, names any) any {
	if (bs == nil) {
		return []any{reverse(acc), env, fs, names}
	} else {
		b := alHead(bs)
		_ok := func() any { if (alTruthy(xaAirRtSFormP(b, 2)) && alEq(nth(1, b), alSym("i64"))) { return true }; return func() any { panic("Alien-S: let-mv binding must be (name i64)") }() }()
		nm := xaAirRtSName(alHead(b))
		_dup := func() any { if (xaSbGet(nm, seen) == nil) { return true }; return func() any { panic(alCat("Alien-S: duplicate let-mv binding ", nm)) }() }()
		return xaAirRtSMvBinds(
			alTail(bs),
			xaSbPut(nm, alSym("i64"), env),
			xaAirRtSElim(fs, nm),
			xaSbPut(nm, true, seen),
			alCons([]any{alHead(b), alSym("i64")}, acc),
			alCons(nm, names),
		)
	}
}

// Expands `(let-mv ((name i64) ...) <mv-isa-form> body...)` into Alien-S v2 `let-mv` over `(isa ...)`.
func xaAirRtSExpandLetMv(x any, env any, fs any, brk any) any {
	bsRaw := nth(1, x)
	mve := nth(2, x)
	body := alTail(alTail(alTail(x)))
	_ok := func() any { if (pairp(mve) && alTruthy(xaAirProperListP(mve)) && alTruthy(xaAirRtSIsaMvP(alHead(mve)))) { return true }; return func() any { panic("Alien-S: let-mv expects a multi-value ISA intrinsic") }() }()
	kind := alStr(alHead(mve))
	info := xaAirIsaInfo(kind)
	nargs := nth(1, info)
	ndsts := nth(2, info)
	_aok := func() any { if (xaListLen(alTail(mve)) == nargs) { return true }; return func() any { panic(alCat("Alien-S: wrong operand count for ", kind)) }() }()
	_dok := func() any { if (xaListLen(bsRaw) == ndsts) { return true }; return func() any { panic(alCat("Alien-S: wrong let-mv binding count for ", kind)) }() }()
	eargs := xaAirRtSIsaArgs(alTail(mve), env, fs, nil)
	b := xaAirRtSMvBinds(bsRaw, env, fs, map[any]any{}, nil, nil)
	r := xaAirRtSStmts(body, nth(1, b), nth(2, b), brk, nil, nil)
	names := nth(3, b)
	return []any{
		alCons(alSym("let-mv"), alCons(nth(0, b), alCons(alCons(alSym("isa"), alCons(kind, eargs)), nth(0, r)))),
		xaAirRtSElimAll(nth(1, r), names),
		nth(2, r),
		xaAirRtSBrkElim(nth(3, r), brk, names, nil),
	}
}

