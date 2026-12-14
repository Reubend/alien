// [Alien pure view (go) | 196 fns, 0 structs | 0 effectful]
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
		return n
	default:
		return 0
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alValues(xs ...any) []any { return xs }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Extract the first section tagged `tag` from an `(ev 1 ...)` evidence element, or nil.
func xavT2FindEvSec(ev any, tag string) any {
	if (!(pairp(ev) && (xavListLen(ev) >= 2) && alEqual(xavAirId(alHead(ev)), "ev"))) {
		return nil
	} else {
		return xavT2FindSecLoop(alTail(alTail(ev)), tag)
	}
}

// Tail loop finding a section tagged `tag` in evidence sections `xs`.
// local
func xavT2FindSecLoop(xs any, tag string) any {
	if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) && alEqual(xavAirId(alHead(alHead(xs))), tag)) {
		return alHead(xs)
	} else {
		return xavT2FindSecLoop(alTail(xs), tag)
	}
}

// Extract the `(tier2-v1 ...)` section from an `(ev 1 ...)` evidence element, or nil.
func xavT2FindSection(ev any) any {
	return xavT2FindEvSec(ev, "tier2-v1")
}

// Extract the AIR function name from an `(ev 1 ... (air-fn NAME) ...)` evidence element, or nil.
func xavT2FindAirFnTag(ev any) any {
	s := xavT2FindEvSec(ev, "air-fn")
	if (pairp(s) && (xavListLen(s) == 2)) {
		return xavAirId(nth(1, s))
	} else {
		return nil
	}
}

// True when convention descriptor `conv` contains `tag`.
func xavT2ConvHasP(conv any, tag string) bool {
	if (conv == nil) {
		return nil
	} else if pairp(conv) {
		return (alTruthy(xavT2ConvHasP(alHead(conv), tag)) || alTruthy(xavT2ConvHasP(alTail(conv), tag)))
	} else {
		return alEqual(xavAirId(conv), tag)
	}
}

// True when representation `r` is SIMD (list `(vec ...)` or `"simd"`).
// local
func xavT2RepSimdP(r any) bool {
	return ((pairp(r) && alEqual(xavAirId(alHead(r)), "vec")) || alEqual(xavAirId(r), "simd"))
}

// True when representation `r` is scalar FP (`f64` or `f32`).
// local
func xavT2RepFpP(r any) bool {
	id := xavAirId(r)
	return (alEqual(id, "f64") || alEqual(id, "f32"))
}

// True when any representation in `reps` is SIMD.
// local
func xavT2AnySimdP(reps any) bool {
	if (!pairp(reps)) {
		return nil
	} else if alTruthy(xavT2RepSimdP(alHead(reps))) {
		return true
	} else {
		return xavT2AnySimdP(alTail(reps))
	}
}

// FP register name at index `fidx` for `arch` ("x64" or "a64").
// local
func xavT2FpRegName(arch string, fidx int64) string {
	if alEqual(arch, "a64") {
		return alCat("d", alStr(func() any { if (fidx < 8) { return fidx }; return alWrap((fidx + 8)) }()))
	} else {
		return alCat("xmm", alStr(fidx))
	}
}

// Independently recompute `(layout-rows . m-tier2)` for `arch`, convention `conv`, and parameter reps `preps`.
func xavT2RecomputeLayout(arch string, conv any, preps any) any {
	v2P := alAnd(
		xavT2ConvHasP(conv, "raw-f64-v2"),
		func() any {
			return (!alTruthy(xavT2AnySimdP(preps)))
		},
	)
	a64P := alEqual(arch, "a64")
	gcap := func() any { if alTruthy(a64P) { return 8 }; return 6 }()
	fcap := func() any {
		if (!alTruthy(v2P)) {
			return 8
		} else if alTruthy(a64P) {
			return 16
		} else {
			return 15
		}
	}()
	return xavT2RecomputeLoop(arch, v2P, gcap, fcap, preps, 0, 0, 0, 0, 0, nil)
}

// Tail loop for xav-t2-recompute-layout building `(POS REP CLASS LOC)` entries.
// local
func xavT2RecomputeLoop(arch string, v2P bool, gcap int64, fcap int64, reps any, pos int64, gi int64, fi int64, t2 int64, ei int64, acc any) any {
	if (!pairp(reps)) {
		return alCons(reverse(acc), t2)
	} else {
		r := alHead(reps)
		simdP := xavT2RepSimdP(r)
		fpP := xavT2RepFpP(r)
		if (alTruthy(v2P) && alTruthy(fpP) && (fi < fcap)) {
			return xavT2RecomputeLoop(
				arch,
				v2P,
				gcap,
				fcap,
				alTail(reps),
				alWrap((pos + 1)),
				gi,
				alWrap((fi + 1)),
				t2,
				ei,
				alCons([]any{pos, r, "fp", xavT2FpRegName(arch, fi)}, acc),
			)
		} else if (alTruthy(v2P) && alTruthy(fpP) && (fi < 32)) {
			return xavT2RecomputeLoop(
				arch,
				v2P,
				gcap,
				fcap,
				alTail(reps),
				alWrap((pos + 1)),
				gi,
				alWrap((fi + 1)),
				alWrap((t2 + 1)),
				ei,
				alCons([]any{pos, r, "tier2", t2}, acc),
			)
		} else if (alTruthy(v2P) && alTruthy(fpP)) {
			return xavT2RecomputeLoop(
				arch,
				v2P,
				gcap,
				fcap,
				alTail(reps),
				alWrap((pos + 1)),
				gi,
				alWrap((fi + 1)),
				t2,
				ei,
				alCons([]any{pos, r, "boxed", nil}, acc),
			)
		} else if ((!alTruthy(v2P)) && (alTruthy(fpP) || alTruthy(simdP)) && (fi < fcap)) {
			return xavT2RecomputeLoop(
				arch,
				v2P,
				gcap,
				fcap,
				alTail(reps),
				alWrap((pos + 1)),
				gi,
				alWrap((fi + 1)),
				t2,
				ei,
				alCons([]any{pos, r, "fp", xavT2FpRegName(arch, fi)}, acc),
			)
		} else if ((!alTruthy(v2P)) && (alTruthy(fpP) || alTruthy(simdP))) {
			return xavT2RecomputeLoop(
				arch,
				v2P,
				gcap,
				fcap,
				alTail(reps),
				alWrap((pos + 1)),
				gi,
				alWrap((fi + 1)),
				t2,
				alWrap((ei + func() any { if alTruthy(simdP) { return 2 }; return 1 }())),
				alCons([]any{
					pos,
					r,
					"extra",
					[]any{ei, func() any { if alTruthy(simdP) { return "simd" }; return "fp" }()},
				}, acc),
			)
		} else if (gi < gcap) {
			return xavT2RecomputeLoop(
				arch,
				v2P,
				gcap,
				fcap,
				alTail(reps),
				alWrap((pos + 1)),
				alWrap((gi + 1)),
				fi,
				t2,
				ei,
				alCons([]any{pos, r, "gpr", gi}, acc),
			)
		} else {
			return xavT2RecomputeLoop(
				arch,
				v2P,
				gcap,
				fcap,
				alTail(reps),
				alWrap((pos + 1)),
				alWrap((gi + 1)),
				fi,
				t2,
				alWrap((ei + 1)),
				alCons([]any{pos, r, "extra", []any{ei, "gpr"}}, acc),
			)
		}
	}
}

// Compare two representation S-expressions (handles atoms and `(vec ...)` lists).
// local
func xavT2RepEqP(a any, b any) bool {
	if (pairp(a) && pairp(b)) {
		return (alTruthy(xavT2RepEqP(alHead(a), alHead(b))) && alTruthy(xavT2RepEqP(alTail(a), alTail(b))))
	} else if (pairp(a) || pairp(b)) {
		return nil
	} else {
		return alEqual(xavAirId(a), xavAirId(b))
	}
}

// Compare two representation lists element-by-element.
// local
func xavT2RepsEqP(xs any, ys any) bool {
	if ((xs == nil) && (ys == nil)) {
		return true
	} else if ((!pairp(xs)) || (!pairp(ys))) {
		return nil
	} else if alTruthy(xavT2RepEqP(alHead(xs), alHead(ys))) {
		return xavT2RepsEqP(alTail(xs), alTail(ys))
	} else {
		return nil
	}
}

// Compare one dumped layout row `(POS REP CLASS LOC)` against an expected recomputed row.
// local
func xavT2RowEqP(got any, exp any) bool {
	return (pairp(got) &&
		(xavListLen(got) == 4) &&
		alEqual(nth(0, got), nth(0, exp)) &&
		alTruthy(xavT2RepEqP(nth(1, got), nth(1, exp))) &&
		alEqual(xavAirId(nth(2, got)), nth(2, exp)) &&
		alTruthy(func() any {
			gl := nth(3, got)
			el := nth(3, exp)
			if (stringp(el) && alEqual(xavAirId(gl), el)) {
				return true
			} else if (alTruthy(fixnump(el)) && alEqual(gl, el)) {
				return true
			} else if ((el == nil) && (gl == nil)) {
				return true
			} else if (pairp(el) &&
				pairp(gl) &&
				(xavListLen(gl) == 2) &&
				alEqual(nth(0, gl), nth(0, el)) &&
				alEqual(xavAirId(nth(1, gl)), nth(1, el))) {
				return true
			} else {
				return nil
			}
		}()))
}

// True when dumped layout row list `gots` matches recomputed rows `exps` entry for entry.
// local
func xavT2LayoutEqP(gots any, exps any) bool {
	if ((gots == nil) && (exps == nil)) {
		return true
	} else if ((!pairp(gots)) || (!pairp(exps))) {
		return nil
	} else if alTruthy(xavT2RowEqP(alHead(gots), alHead(exps))) {
		return xavT2LayoutEqP(alTail(gots), alTail(exps))
	} else {
		return nil
	}
}

// 16-byte aligned Tier-2 stack reservation in bytes for `m` slots.
func xavT2Bytes(m int64) int64 {
	if (m <= 0) {
		return 0
	} else {
		return alWrap((alWrap(alDiv(alWrap((alWrap((m * 8)) + 15)), 16)) * 16))
	}
}

// Extract `(attr abi VAL)` payload from an AIR-L S-expr instruction/terminator's trailing clauses, or nil.
// local
func xavT2ClausesAbi(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) &&
		(xavListLen(alHead(xs)) >= 3) &&
		alEqual(xavAirId(alHead(alHead(xs))), "attr") &&
		alEqual(xavAirId(nth(1, alHead(xs))), "abi")) {
		return nth(2, alHead(xs))
	} else {
		return xavT2ClausesAbi(alTail(xs))
	}
}

// Collect all `(func ...)` forms from AIR-L module `lmod` in order.
func xavT2LmodFuncs(lmod any) any {
	if (!(pairp(lmod) && alEqual(xavAirId(alHead(lmod)), "air-module"))) {
		return nil
	} else {
		return xavT2LmodFuncsLoop(alTail(alTail(lmod)), nil)
	}
}

// Tail loop collecting `(func ...)` items from `items`.
// local
func xavT2LmodFuncsLoop(items any, acc any) any {
	if (!pairp(items)) {
		return reverse(acc)
	} else {
		it := alHead(items)
		return xavT2LmodFuncsLoop(
			alTail(items),
			func() any { if (pairp(it) && alEqual(xavAirId(alHead(it)), "func") && pairp(alTail(it))) { return alCons(it, acc) }; return acc }(),
		)
	}
}

// Build map `air-fn-name -> (func ...)` from list of AIR-L functions `afns`.
// local
func xavT2AirFnMap(afns any, acc any) any {
	if (!pairp(afns)) {
		return acc
	} else {
		it := alHead(afns)
		return xavT2AirFnMap(alTail(afns), alPut(acc, xavAirId(nth(1, it)), it))
	}
}

// Find matching `(func NAME ...)` form in AIR-L module `lmod` for MIR label `fn-name` (exact or `fn_` prefixed).
func xavT2FindAirFn(lmod any, fnName string) any {
	afns := xavT2LmodFuncs(lmod)
	return xavT2FindFnLoop(afns, fnName)
}

// Tail loop scanning `afns` for a `(func NAME ...)` matching `fn-name`.
// local
func xavT2FindFnLoop(afns any, fnName string) any {
	if (!pairp(afns)) {
		return nil
	} else {
		it := alHead(afns)
		nm := xavAirId(nth(1, it))
		if (alEqual(nm, fnName) || alEqual(alCat("fn_", nm), fnName)) {
			return it
		} else {
			return xavT2FindFnLoop(alTail(afns), fnName)
		}
	}
}

// Bind one MIR entry `fe` to its AIR-L function from `lmod` (using `(air-fn NAME)`, exact name, or positional `pos-afn`).
// Returns `(values ok msg afn)`.
// local
func xavT2BindOneAirFn(fe []any, fnName string, afnMap any, posAfn any, hasLmod bool) (any, any, any) {
	if (!alTruthy(hasLmod)) {
		return true, "OK", nil
	} else {
		ev := func() any { if (xavListLen(fe) == 7) { return nth(6, fe) }; return nil }()
		tag := func() any { if (ev == nil) { return nil }; return xavT2FindAirFnTag(ev) }()
		byTag := func() any { if (stringp(tag) && alHas(afnMap, tag)) { return alGet(afnMap, tag) }; return nil }()
		byNm := func() any {
			if alHas(afnMap, fnName) {
				return alGet(afnMap, fnName)
			} else if ((alLen(fnName) > 3) &&
				alTruthy(stringEqAt(fnName, 0, "fn_")) &&
				alHas(afnMap, alSub(fnName, 3, alLen(fnName)))) {
				return alGet(afnMap, alSub(fnName, 3, alLen(fnName)))
			} else {
				return nil
			}
		}()
		if (stringp(tag) && (byTag == nil)) {
			return nil, alCat(fnName, ": (air-fn ", tag, ") names unknown AIR-L function"), nil
		} else if ((!(byTag == nil)) &&
			(!(posAfn == nil)) &&
			(!(alEqual(xavAirId(nth(1, byTag)), xavAirId(nth(1, posAfn)))))) {
			return nil, alCat(fnName, ": (air-fn ", tag, ") disagrees with positional AIR-L binding ", xavAirId(nth(1, posAfn))), nil
		} else if (!(byTag == nil)) {
			return true, "OK", byTag
		} else if (!(byNm == nil)) {
			return true, "OK", byNm
		} else if (!(posAfn == nil)) {
			return true, "OK", posAfn
		} else {
			return nil, alCat(fnName, ": no AIR-L function binding for MIR entry"), nil
		}
	}
}

// Extract `(params-reps rets-reps fn-attrs blocks)` from a parsed AIR-L `(func NAME PARAMS -> RETS [ATTRS] BLOCKS...)`.
func xavT2AirFnParts(afn any) any {
	if (!(pairp(afn) && (xavListLen(afn) >= 5))) {
		return nil
	} else {
		params := nth(2, afn)
		preps := xavT2ParamReps(params, nil)
		rreps := nth(4, afn)
		rest := alTail(alTail(alTail(alTail(alTail(afn)))))
		hasA := (pairp(rest) && pairp(alHead(rest)) && alEqual(xavAirId(alHead(alHead(rest))), "attrs"))
		attrs := func() any { if alTruthy(hasA) { return alTail(alHead(rest)) }; return nil }()
		blks := func() any { if alTruthy(hasA) { return alTail(rest) }; return rest }()
		return []any{preps, rreps, attrs, blks}
	}
}

// Extract parameter rep types from AIR-L parameter list `((name type) ...)`.
// local
func xavT2ParamReps(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xavT2ParamReps(
			alTail(ps),
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return nth(1, p) }; return "val" }(), acc),
		)
	}
}

// Derive convention list (`(raw-f64-v2 raw-mv)` / `(raw-f64-v2)` / `(raw-mv)` / `'legacy`) from AIR-L function attrs.
// local
func xavT2AirConv(attrs any) any {
	c0 := func() any { if alTruthy(xavT2ConvHasP(attrs, "raw-mv")) { return []any{"raw-mv"} }; return nil }()
	c1 := func() any { if alTruthy(xavT2ConvHasP(attrs, "raw-f64-v2")) { return alCons("raw-f64-v2", c0) }; return c0 }()
	if (c1 == nil) {
		return "legacy"
	} else {
		return c1
	}
}

// True when two convention descriptors represent the exact same subset of `{raw-f64-v2, raw-mv}`.
// local
func xavT2ConvEqP(a any, b any) bool {
	return (alEq(xavT2ConvHasP(a, "raw-f64-v2"), xavT2ConvHasP(b, "raw-f64-v2")) &&
		alEq(xavT2ConvHasP(a, "raw-mv"), xavT2ConvHasP(b, "raw-mv")))
}

// Extract destination binding rep types from an AIR-L `=` LHS: either `(v ty)` or `((v1 t1) (v2 t2) ...)`.
// local
func xavT2LhsReps(lhs any) any {
	if (!pairp(lhs)) {
		return nil
	} else if pairp(alHead(lhs)) {
		return xavT2ParamReps(lhs, nil)
	} else if pairp(alTail(lhs)) {
		return []any{nth(1, lhs)}
	} else {
		return nil
	}
}

// Extract callee symbol name from an AIR-L call RHS `(call (sym NAME) ...)`, or nil.
// local
func xavT2CallCallee(rhs any) any {
	if (pairp(rhs) &&
		pairp(alTail(rhs)) &&
		pairp(nth(1, rhs)) &&
		alEqual(xavAirId(alHead(nth(1, rhs))), "sym") &&
		pairp(alTail(nth(1, rhs)))) {
		return xavAirId(nth(1, nth(1, rhs)))
	} else {
		return nil
	}
}

// Verify AIR-L call-vs-callee `(abi ...)` agreement across every function in `lmod` (Sections 6.1 & 6.2).
func xavT2CheckAirAbiMod(lmod any) (bool, string) {
	afns := xavT2LmodFuncs(lmod)
	if (afns == nil) {
		return true, "OK"
	} else {
		fmap := xavT2AirFnMap(afns, map[any]any{})
		return xavT2CheckAirAbiFns(afns, fmap)
	}
}

// Check all AIR-L functions in `afns` against callee map `fmap`.
// local
func xavT2CheckAirAbiFns(afns any, fmap any) (bool, string) {
	if (!pairp(afns)) {
		return true, "OK"
	} else {
		afn := alHead(afns)
		fnm := xavAirId(nth(1, afn))
		parts := xavT2AirFnParts(afn)
		if (parts == nil) {
			return xavT2CheckAirAbiFns(alTail(afns), fmap)
		} else {
			ok, msg := xavT2CheckAirAbiBlks(fnm, nth(3, parts), fmap)
			if (!alTruthy(ok)) {
				return nil, msg
			} else {
				return xavT2CheckAirAbiFns(alTail(afns), fmap)
			}
		}
	}
}

// Check all blocks of `fnm` for AIR-L call-vs-callee `(abi ...)` agreement.
// local
func xavT2CheckAirAbiBlks(fnm string, blks any, fmap any) (bool, string) {
	if (!pairp(blks)) {
		return true, "OK"
	} else {
		blk := alHead(blks)
		if (!(pairp(blk) && alEqual(xavAirId(alHead(blk)), "block"))) {
			return xavT2CheckAirAbiBlks(fnm, alTail(blks), fmap)
		} else {
			b0 := alTail(alTail(alTail(blk)))
			body := func() any { if (pairp(b0) && pairp(alHead(b0)) && alEqual(xavAirId(alHead(alHead(b0))), "attrs")) { return alTail(b0) }; return b0 }()
			ok, msg := xavT2CheckAirAbiBody(fnm, body, fmap)
			if (!alTruthy(ok)) {
				return nil, msg
			} else {
				return xavT2CheckAirAbiBlks(fnm, alTail(blks), fmap)
			}
		}
	}
}

// Check every call/tailcall form in one AIR-L block body against `fmap` (fast symbol identity check before string alloc).
// local
func xavT2CheckAirAbiBody(fnm string, forms any, fmap any) (bool, string) {
	if (!pairp(forms)) {
		return true, "OK"
	} else {
		f := alHead(forms)
		fh := func() any { if pairp(f) { return alHead(f) }; return nil }()
		isEq := (pairp(f) &&
			(alEq(fh, alSym("=")) || (stringp(fh) && alEqual(fh, "="))) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f))))
		rhs := func() any { if alTruthy(isEq) { return nth(2, f) }; return f }()
		rh := func() any { if pairp(rhs) { return alHead(rhs) }; return nil }()
		isDir := alOr(
			alEq(rh, alSym("call")),
			func() any {
				return alOr(
					alEq(rh, alSym("call.u")),
					func() any {
						return alOr(
							alEq(rh, alSym("tailcall")),
							func() any {
								return alOr(
									alEq(rh, alSym("tailcall.u")),
									func() any {
										return alOr(
											alAnd(
												stringp(rh),
												func() any {
													return func() any {
														op := stringDowncase(rh)
														return (alEqual(op, "call") ||
															alEqual(op, "call.u") ||
															alEqual(op, "tailcall") ||
															alEqual(op, "tailcall.u"))
													}()
												},
											),
											func() any {
												return alAnd(
													symbolp(rh),
													func() any {
														return alAnd(
															(!(rh == nil)),
															func() any {
																return func() any {
																	s := alStr(rh)
																	return alAnd(
																		(alLen(s) > 0),
																		func() any {
																			return alAnd(
																				(alAt(s, 0) <= 90),
																				func() any {
																					return func() any {
																						op := stringDowncase(s)
																						return (alEqual(op, "call") ||
																							alEqual(op, "call.u") ||
																							alEqual(op, "tailcall") ||
																							alEqual(op, "tailcall.u"))
																					}()
																				},
																			)
																		},
																	)
																}()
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
		cname := func() any { if alTruthy(isDir) { return xavT2CallCallee(rhs) }; return nil }()
		if ((cname == nil) || (!(alHas(fmap, cname)))) {
			return xavT2CheckAirAbiBody(fnm, alTail(forms), fmap)
		} else {
			lhs := func() any { if alTruthy(isEq) { return nth(1, f) }; return nil }()
			cls := func() any {
				if alTruthy(isEq) {
					return alTail(alTail(alTail(f)))
				} else if pairp(f) {
					return alTail(f)
				} else {
					return nil
				}
			}()
			callee := alGet(fmap, cname)
			cp := xavT2AirFnParts(callee)
			fconv := xavT2AirConv(nth(2, cp))
			needP := (!(alEqual(fconv, "legacy")))
			abi := xavT2ClausesAbi(cls)
			if (alTruthy(needP) && (abi == nil)) {
				return nil, alCat(fnm, ": call to ", cname, " missing required (abi ...) clause")
			} else if ((!alTruthy(needP)) && (!(abi == nil))) {
				return nil, alCat(fnm, ": unexpected (abi ...) clause on call to legacy callee ", cname)
			} else if (abi == nil) {
				return xavT2CheckAirAbiBody(fnm, alTail(forms), fmap)
			} else if (!(pairp(abi) &&
				(xavListLen(abi) == 3) &&
				pairp(nth(1, abi)) &&
				alEqual(xavAirId(alHead(nth(1, abi))), "params") &&
				pairp(nth(2, abi)) &&
				alEqual(xavAirId(alHead(nth(2, abi))), "rets"))) {
				return nil, alCat(fnm, ": malformed (abi ...) clause on call to ", cname)
			} else if (!(alTruthy(xavT2ConvEqP(nth(0, abi), fconv)))) {
				return nil, alCat(fnm, ": (abi ...) CONVS disagrees with callee ", cname, " header")
			} else if (!(alTruthy(xavT2RepsEqP(alTail(nth(1, abi)), nth(0, cp))))) {
				return nil, alCat(fnm, ": (abi ...) param reps disagree with callee ", cname, " header")
			} else if (!(alTruthy(xavT2RepsEqP(alTail(nth(2, abi)), nth(1, cp))))) {
				return nil, alCat(fnm, ": (abi ...) ret reps disagree with callee ", cname, " header")
			} else if (alTruthy(isEq) &&
				alTruthy(xavT2ConvHasP(fconv, "raw-mv")) &&
				(!(alTruthy(xavT2RepsEqP(xavT2LhsReps(lhs), nth(1, cp)))))) {
				return nil, alCat(fnm, ": raw-mv call destination reps disagree with callee ", cname, " return reps")
			} else {
				return xavT2CheckAirAbiBody(fnm, alTail(forms), fmap)
			}
		}
	}
}

// Extract AIR-L operand identifier string (`var` symbol name or `"_imm"` for immediate forms).
// local
func xavT2SexpOpVid(op any) string {
	if pairp(op) {
		return "_imm"
	} else {
		return xavAirId(op)
	}
}

// Map Tier-2 slot index `J -> AIR-VID` for a call's argument list `cargs` under recomputed layout `rows`.
// local
func xavT2CallSlotVids(cargs any, rows any, acc any) any {
	if ((!pairp(cargs)) || (!pairp(rows))) {
		return acc
	} else if alEqual(nth(2, alHead(rows)), "tier2") {
		return xavT2CallSlotVids(
			alTail(cargs),
			alTail(rows),
			alPut(acc, nth(3, alHead(rows)), xavT2SexpOpVid(alHead(cargs))),
		)
	} else {
		return xavT2CallSlotVids(alTail(cargs), alTail(rows), acc)
	}
}

// Scan AIR-L blocks for Tier-2 calls and forbidden Tier-2 tailcalls: `(call-specs max-m bad-tc-p)`, where each
// call-spec is `(callee-name m-call slot-vid-map)`.
func xavT2ScanAirCalls(arch string, blks any, acc any, maxm int64, badTc bool) any {
	if (!pairp(blks)) {
		return []any{reverse(acc), maxm, badTc}
	} else {
		blk := alHead(blks)
		if (!(pairp(blk) && alEqual(xavAirId(alHead(blk)), "block"))) {
			return xavT2ScanAirCalls(arch, alTail(blks), acc, maxm, badTc)
		} else {
			b0 := alTail(alTail(alTail(blk)))
			body := func() any { if (pairp(b0) && pairp(alHead(b0)) && alEqual(xavAirId(alHead(alHead(b0))), "attrs")) { return alTail(b0) }; return b0 }()
			r := xavT2ScanAirBody(arch, body, acc, maxm, badTc)
			return xavT2ScanAirCalls(arch, alTail(blks), nth(0, r), nth(1, r), nth(2, r))
		}
	}
}

// Scan one AIR-L block's instructions and terminator for `(attr abi ...)` Tier-2 calls/tailcalls.
// local
func xavT2ScanAirBody(arch string, forms any, acc any, maxm int64, badTc bool) any {
	if (!pairp(forms)) {
		return []any{acc, maxm, badTc}
	} else {
		f := alHead(forms)
		isEq := (pairp(f) && alEqual(xavAirId(alHead(f)), "=") && (xavListLen(f) >= 3))
		rhs := func() any { if alTruthy(isEq) { return nth(2, f) }; return f }()
		cls := func() any {
			if alTruthy(isEq) {
				return alTail(alTail(alTail(f)))
			} else if pairp(f) {
				return alTail(f)
			} else {
				return nil
			}
		}()
		op := func() any { if pairp(rhs) { return xavAirId(alHead(rhs)) }; return "" }()
		abi := xavT2ClausesAbi(cls)
		if (abi == nil) {
			return xavT2ScanAirBody(arch, alTail(forms), acc, maxm, badTc)
		} else {
			convs := func() any { if pairp(abi) { return nth(0, abi) }; return nil }()
			preps := func() any {
				if (pairp(abi) &&
					pairp(alTail(abi)) &&
					pairp(nth(1, abi)) &&
					alEqual(xavAirId(alHead(nth(1, abi))), "params")) {
					return alTail(nth(1, abi))
				} else {
					return nil
				}
			}()
			rc := xavT2RecomputeLayout(arch, convs, preps)
			rows := alHead(rc)
			m := alTail(rc)
			if ((alEqual(op, "call") || alEqual(op, "call.u")) && (m > 0)) {
				cname := xavT2CallCallee(rhs)
				cargs := func() any { if (pairp(rhs) && pairp(alTail(rhs))) { return alTail(alTail(rhs)) }; return nil }()
				svmap := xavT2CallSlotVids(cargs, rows, map[any]any{})
				return xavT2ScanAirBody(
					arch,
					alTail(forms),
					alCons([]any{func() any { if (cname == nil) { return "" }; return cname }(), m, svmap}, acc),
					func() any { if (m > maxm) { return m }; return maxm }(),
					badTc,
				)
			} else if ((alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) && (m > 0)) {
				return xavT2ScanAirBody(arch, alTail(forms), acc, maxm, true)
			} else {
				return xavT2ScanAirBody(arch, alTail(forms), acc, maxm, badTc)
			}
		}
	}
}

// True when AIR-L instruction stream contains any use of parameter name `pnm`.
// local
func xavT2SexpHasIdP(x any, pnm string) bool {
	if pairp(x) {
		return (alTruthy(xavT2SexpHasIdP(alHead(x), pnm)) || alTruthy(xavT2SexpHasIdP(alTail(x), pnm)))
	} else {
		return alEqual(xavAirId(x), pnm)
	}
}

// Build map `slot-j -> param-name` for all Tier-2 incoming params, and count live ones in `blks`.
// local
func xavT2InParamInfo(params any, rows any, blks any, slotM any, pset any, live int64) any {
	if ((!pairp(params)) || (!pairp(rows))) {
		return []any{slotM, pset, live}
	} else {
		pnm := func() any { if pairp(alHead(params)) { return xavAirId(alHead(alHead(params))) }; return "" }()
		row := alHead(rows)
		pset1 := func() any { if (alLen(pnm) > 0) { return alPut(pset, pnm, true) }; return pset }()
		if alEqual(nth(2, row), "tier2") {
			return xavT2InParamInfo(
				alTail(params),
				alTail(rows),
				blks,
				alPut(slotM, nth(3, row), pnm),
				pset1,
				func() any { if alTruthy(xavT2BlksUseP(blks, pnm)) { return alWrap((live + 1)) }; return live }(),
			)
		} else {
			return xavT2InParamInfo(alTail(params), alTail(rows), blks, slotM, pset1, live)
		}
	}
}

// True when any block body in `blks` references `pnm`.
// local
func xavT2BlksUseP(blks any, pnm string) bool {
	if (!pairp(blks)) {
		return nil
	} else {
		blk := alHead(blks)
		b0 := func() any { if (pairp(blk) && (xavListLen(blk) >= 4)) { return alTail(alTail(alTail(blk))) }; return nil }()
		body := func() any { if (pairp(b0) && pairp(alHead(b0)) && alEqual(xavAirId(alHead(alHead(b0))), "attrs")) { return alTail(b0) }; return b0 }()
		if alTruthy(xavT2SexpHasIdP(body, pnm)) {
			return true
		} else {
			return xavT2BlksUseP(alTail(blks), pnm)
		}
	}
}

// Index of first call instruction (`bl`/`blr` on a64, op `9`/`59` on x64) in `imap`, or `n`.
// local
func xavT2FirstCallIdx(arch string, imap any, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else {
		ins := alVecRef(imap, i)
		if alTruthy(func() any { if alEqual(arch, "a64") { return (pairp(ins) && (alEq(alHead(ins), alSym("bl")) || alEq(alHead(ins), alSym("blr")))) }; return (pairp(ins) && (alEqual(alHead(ins), 9) || alEqual(alHead(ins), 59))) }()) {
			return i
		} else {
			return xavT2FirstCallIdx(arch, imap, alWrap((i + 1)), n)
		}
	}
}

// Destination register written by Tier-2 incoming load instruction `ins` for slot `j`, or -1 if `ins` is not a valid
// load from `[fp + 16 + 8*j]`.
// local
func xavT2InLoadDst(arch string, ins any, j int64) int64 {
	want := alWrap((16 + alWrap((8 * j))))
	if alEqual(arch, "a64") {
		if (pairp(ins) &&
			(alEq(alHead(ins), alSym("ldr-d")) || alEq(alHead(ins), alSym("ldr-x"))) &&
			(xavListLen(ins) >= 4) &&
			alEqual(nth(2, ins), 29) &&
			alEqual(nth(3, ins), want) &&
			alTruthy(fixnump(nth(1, ins)))) {
			return nth(1, ins)
		} else if (pairp(ins) &&
			(alEq(alHead(ins), alSym("ldp-d-off")) || alEq(alHead(ins), alSym("ldp-off"))) &&
			(xavListLen(ins) >= 5) &&
			alEqual(nth(3, ins), 29) &&
			alTruthy(fixnump(nth(4, ins)))) {
			if ((nth(4, ins) == alWrap((j + 2))) && alTruthy(fixnump(nth(1, ins)))) {
				return nth(1, ins)
			} else if ((alWrap((nth(4, ins) + 1)) == alWrap((j + 2))) && alTruthy(fixnump(nth(2, ins)))) {
				return nth(2, ins)
			} else {
				return -1
			}
		} else {
			return -1
		}
	} else if (pairp(ins) &&
		(alEqual(alHead(ins), 2) || alEqual(alHead(ins), 95)) &&
		(xavListLen(ins) >= 4) &&
		alEqual(nth(2, ins), 5) &&
		alEqual(nth(3, ins), want) &&
		alTruthy(fixnump(nth(1, ins)))) {
		return nth(1, ins)
	} else {
		return -1
	}
}

// Return true when `xs` has at least `n` cons cells (O(n) without walking the entire tail).
// local
func xavT2AtLeastP(xs any, n int64) bool {
	if (n <= 0) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		return xavT2AtLeastP(alTail(xs), alWrap((n - 1)))
	}
}

// Validate `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` against `imap` and bound `slot-m`.
// Returns `(values ok msg cdef-map)` where `cdef-map` maps `MACH-IDX -> (list (cons dst-reg air-vid) ...)`.
// local
func xavT2CheckEntry(arch string, fnName string, ec any, mIn int64, liveIn int64, slotM any, imap any) (any, any, any) {
	if (!(pairp(ec) &&
		(xavListLen(ec) >= 3) &&
		alEqual(xavAirId(alHead(ec)), "entry-copy") &&
		alTruthy(fixnump(nth(1, ec))) &&
		alTruthy(fixnump(nth(2, ec))))) {
		return nil, alCat(fnName, ": malformed tier2-v1 entry-copy clause"), map[any]any{}
	} else {
		s0 := nth(1, ec)
		e0 := nth(2, ec)
		rows := alTail(alTail(alTail(ec)))
		if ((mIn == 0) && (!(rows == nil))) {
			return nil, alCat(fnName, ": non-empty entry-copy for M-IN=0"), map[any]any{}
		} else if ((liveIn > 0) && (xavListLen(rows) < liveIn)) {
			return nil, alCat(fnName, ": missing Tier-2 entry-copy row for live incoming parameter"), map[any]any{}
		} else if ((mIn == 0) && (rows == nil)) {
			return true, "OK", map[any]any{}
		} else {
			n := alLen(imap)
			firstCall := func() any { if (rows == nil) { return n }; return xavT2FirstCallIdx(arch, imap, 0, n) }()
			if ((!(rows == nil)) && ((s0 < 0) || (e0 > n) || (s0 > e0) || (e0 > firstCall))) {
				return nil, alCat(fnName, ": Tier-2 entry-copy range lies after first call or out of bounds"), map[any]any{}
			} else {
				ok, msg, _, cdefs := xavT2CheckEntryRows(arch, fnName, rows, s0, e0, mIn, slotM, imap, map[any]any{}, map[any]any{})
				if (!alTruthy(ok)) {
					return nil, msg, cdefs
				} else {
					ok2, msg2 := xavT2CheckNoStrayInLoads(arch, fnName, imap, 0, n, s0, e0, mIn)
					return ok2, msg2, cdefs
				}
			}
		}
	}
}

// Check every `(J AIR-VID MACH-IDX LOC)` row in `entry-copy`: in-range `J`, unique `J`, `AIR-VID` & `LOC` match.
// local
func xavT2CheckEntryRows(arch string, fnName string, rows any, s0 int64, e0 int64, mIn int64, slotM any, imap any, seen any, cdefs any) (any, any, any, any) {
	if (!pairp(rows)) {
		return true, "OK", seen, cdefs
	} else {
		r := alHead(rows)
		if (!(pairp(r) &&
			(xavListLen(r) == 4) &&
			alTruthy(fixnump(nth(0, r))) &&
			alTruthy(fixnump(nth(2, r))) &&
			alTruthy(fixnump(nth(3, r))))) {
			return nil, alCat(fnName, ": malformed entry-copy row (expected (J AIR-VID MACH-IDX LOC))"), seen, cdefs
		} else {
			j := nth(0, r)
			vid := xavAirId(nth(1, r))
			idx := nth(2, r)
			loc := nth(3, r)
			dst := func() any { if ((idx >= 0) && (idx < alLen(imap))) { return xavT2InLoadDst(arch, alVecRef(imap, idx), j) }; return -1 }()
			expVid := func() any { if alHas(slotM, j) { return alGet(slotM, j) }; return nil }()
			if ((j < 0) || (j >= mIn)) {
				return nil, alCat(fnName, ": entry-copy slot out of range: ", alStr(j)), seen, cdefs
			} else if alHas(seen, j) {
				return nil, alCat(fnName, ": duplicate entry-copy row for slot ", alStr(j)), seen, cdefs
			} else if (stringp(expVid) && (!(alEqual(vid, expVid)))) {
				return nil, alCat(fnName, ": entry-copy AIR-VID '", vid, "' disagrees with layout param '", expVid, "'"), seen, cdefs
			} else if ((idx < s0) || (idx >= e0)) {
				return nil, alCat(fnName, ": entry-copy load outside [START, END)"), seen, cdefs
			} else if (dst < 0) {
				return nil, alCat(fnName, ": entry-copy instruction does not load [fp + 16 + 8*J] for slot ", alStr(j)), seen, cdefs
			} else if (!(dst == loc)) {
				return nil, alCat(fnName, ": entry-copy LOC (", alStr(loc), ") disagrees with load destination (", alStr(dst), ")"), seen, cdefs
			} else {
				__th_1 := func() any { if alHas(cdefs, idx) { return alGet(cdefs, idx) }; return nil }()
				__th_2 := alCons(alCons(dst, vid), __th_1)
				__th_3 := alPut(cdefs, idx, __th_2)
				return xavT2CheckEntryRows(
					arch,
					fnName,
					alTail(rows),
					s0,
					e0,
					mIn,
					slotM,
					imap,
					alPut(seen, j, true),
					__th_3,
				)
			}
		}
	}
}

// Reject any load from `[fp + 16, fp + 16 + 8*m-in)` outside `[s0, e0)`.
// local
func xavT2CheckNoStrayInLoads(arch string, fnName string, imap any, i int64, n int64, s0 int64, e0 int64, mIn int64) any {
	if ((mIn <= 0) || (i >= n)) {
		return alValues(true, "OK")
	} else if ((i >= s0) && (i < e0)) {
		return xavT2CheckNoStrayInLoads(arch, fnName, imap, alWrap((i + 1)), n, s0, e0, mIn)
	} else {
		ins := alVecRef(imap, i)
		hi := alWrap((16 + alWrap((8 * mIn))))
		hit := func() any {
			if (!pairp(ins)) {
				return nil
			} else if alEqual(arch, "a64") {
				op := alHead(ins)
				w := xavA64LoadWidth(op)
				di := xavA64DynIndex(ins)
				if ((w > 0) && (di < 0)) {
					b := func() any {
						if (alEq(op, alSym("ldp-off")) ||
							alEq(op, alSym("ldp-post")) ||
							alEq(op, alSym("ldp-d-off")) ||
							alEq(op, alSym("ldp-q-off"))) {
							return xavI3(ins)
						} else {
							return xavI2(ins)
						}
					}()
					lo := xavA64LoadOff(ins)
					return (alEqual(b, 29) && (lo < hi) && (alWrap((lo + w)) > 16))
				} else {
					return nil
				}
			} else {
				mk, base, disp, w := xavAmirMemInfo(ins)
				return (((mk == 1) || (mk == 2)) && (base == 5) && (disp < hi) && (alWrap((disp + w)) > 16))
			}
		}()
		if alTruthy(hit) {
			return alValues(nil, alCat(fnName, "@", alStr(i), ": Tier-2 incoming slot read outside entry-copy window"))
		} else {
			return xavT2CheckNoStrayInLoads(arch, fnName, imap, alWrap((i + 1)), n, s0, e0, mIn)
		}
	}
}

// Source register + class (`"fp"` or `"gpr"`) stored to outgoing Tier-2 slot `j` by `ins`, or nil if `ins` does not
// store `[sp + 8*j]`.
// local
func xavT2OutStoreSrc(arch string, ins any, j int64) any {
	want := alWrap((8 * j))
	if alEqual(arch, "a64") {
		if (pairp(ins) &&
			alEq(alHead(ins), alSym("str-d")) &&
			(xavListLen(ins) >= 4) &&
			alEqual(nth(2, ins), 31) &&
			alEqual(nth(3, ins), want) &&
			alTruthy(fixnump(nth(1, ins)))) {
			return alCons("fp", nth(1, ins))
		} else if (pairp(ins) &&
			alEq(alHead(ins), alSym("str-x")) &&
			(xavListLen(ins) >= 4) &&
			alEqual(nth(2, ins), 31) &&
			alEqual(nth(3, ins), want) &&
			alTruthy(fixnump(nth(1, ins)))) {
			return alCons("gpr", nth(1, ins))
		} else if (pairp(ins) &&
			(alEq(alHead(ins), alSym("stp-d-off")) || alEq(alHead(ins), alSym("stp-off"))) &&
			(xavListLen(ins) >= 5) &&
			alEqual(nth(3, ins), 31) &&
			alTruthy(fixnump(nth(4, ins)))) {
			cls := func() any { if alEq(alHead(ins), alSym("stp-d-off")) { return "fp" }; return "gpr" }()
			if ((nth(4, ins) == j) && alTruthy(fixnump(nth(1, ins)))) {
				return alCons(cls, nth(1, ins))
			} else if ((alWrap((nth(4, ins) + 1)) == j) && alTruthy(fixnump(nth(2, ins)))) {
				return alCons(cls, nth(2, ins))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (pairp(ins) &&
		alEqual(alHead(ins), 96) &&
		(xavListLen(ins) >= 4) &&
		alEqual(nth(1, ins), 4) &&
		alEqual(nth(2, ins), want) &&
		alTruthy(fixnump(nth(3, ins)))) {
		return alCons("fp", nth(3, ins))
	} else if (pairp(ins) &&
		alEqual(alHead(ins), 3) &&
		(xavListLen(ins) >= 4) &&
		alEqual(nth(1, ins), 4) &&
		alEqual(nth(2, ins), want) &&
		alTruthy(fixnump(nth(3, ins)))) {
		return alCons("gpr", nth(3, ins))
	} else {
		return nil
	}
}

// True when machine instruction `ins` changes `sp` or transfers control between a Tier-2 store and its call.
// local
func xavT2BarInstP(arch string, ins any) bool {
	if (!pairp(ins)) {
		return nil
	} else if alEqual(arch, "a64") {
		op := alHead(ins)
		return (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk")) ||
			alEq(op, alSym("stp-pre")) ||
			alEq(op, alSym("ldp-post")) ||
			((alEq(op, alSym("sub-i")) ||
					alEq(op, alSym("add-i")) ||
					alEq(op, alSym("sub-i12")) ||
					alEq(op, alSym("add-i12")) ||
					alEq(op, alSym("sub-r")) ||
					alEq(op, alSym("add-r")) ||
					alEq(op, alSym("sub-ext")) ||
					alEq(op, alSym("add-ext")) ||
					alEq(op, alSym("mov-rr"))) &&
				pairp(alTail(ins)) &&
				alEqual(nth(1, ins), 31)))
	} else {
		op := alHead(ins)
		return (alEqual(op, 0) ||
			alEqual(op, 5) ||
			alEqual(op, 6) ||
			alEqual(op, 7) ||
			alEqual(op, 8) ||
			alEqual(op, 9) ||
			alEqual(op, 18) ||
			alEqual(op, 19) ||
			alEqual(op, 20) ||
			alEqual(op, 21) ||
			alEqual(op, 59) ||
			alEqual(op, 60) ||
			alTruthy(func() any {
				_, wm, _, _ := xavAmirRwMasks(ins)
				return (!((wm & 16) == 0))
			}()))
	}
}

// Check that no control-flow or `sp`-modifying instruction appears in `[lo, hi)` of `imap`.
// local
func xavT2NoBarP(arch string, imap any, lo int64, hi int64) bool {
	if (lo >= hi) {
		return true
	} else if alTruthy(xavT2BarInstP(arch, alVecRef(imap, lo))) {
		return nil
	} else {
		return xavT2NoBarP(arch, imap, alWrap((lo + 1)), hi)
	}
}

// Map x86-64 SysV ABI argument index `0..5` to physical register number (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
// local
func xavT2X64GprArg(i int64) int64 {
	if (i == 0) {
		return 7
	} else if (i == 1) {
		return 6
	} else if (i == 2) {
		return 2
	} else if (i == 3) {
		return 1
	} else if (i == 4) {
		return 8
	} else {
		return 9
	}
}

// Parse FP register number from `"xmmN"` or `"dN"`.
// local
func xavT2FpRegNum(nm string) int64 {
	n := alLen(nm)
	if ((n > 3) && alTruthy(stringEqAt(nm, 0, "xmm"))) {
		return alInt(alSub(nm, 3, n))
	} else if ((n > 1) && alTruthy(stringEqAt(nm, 0, "d"))) {
		return alInt(alSub(nm, 1, n))
	} else {
		return -1
	}
}

// Seed initial value-token map (`"g:R"` / `"f:R"` / `"m:DISP" -> token`) from entry register parameters and closure-self.
// local
func xavT2SeedEntryTokens(arch string, params any, rows any, acc any) any {
	if ((!pairp(params)) || (!pairp(rows))) {
		ck := func() any { if alEqual(arch, "a64") { return "g:9" }; return "g:10" }()
		if alHas(acc, ck) {
			return acc
		} else {
			return alPut(acc, ck, "clo:self")
		}
	} else {
		pnm := func() any { if pairp(alHead(params)) { return xavAirId(alHead(alHead(params))) }; return "" }()
		row := alHead(rows)
		cls := nth(2, row)
		loc := nth(3, row)
		tok := alCat("param:", pnm)
		if (alEqual(cls, "gpr") && alTruthy(fixnump(loc))) {
			r := func() any { if alEqual(arch, "a64") { return loc }; return xavT2X64GprArg(loc) }()
			return xavT2SeedEntryTokens(arch, alTail(params), alTail(rows), alPut(acc, alCat("g:", alStr(r)), tok))
		} else if (alEqual(cls, "fp") && stringp(loc)) {
			r := xavT2FpRegNum(loc)
			return xavT2SeedEntryTokens(
				arch,
				alTail(params),
				alTail(rows),
				func() any { if (r >= 0) { return alPut(acc, alCat("f:", alStr(r)), tok) }; return acc }(),
			)
		} else if (alEqual(cls, "extra") && pairp(loc) && alTruthy(fixnump(alHead(loc)))) {
			off := alWrap((512 + alWrap((8 * alHead(loc)))))
			return xavT2SeedEntryTokens(
				arch,
				alTail(params),
				alTail(rows),
				alPut(acc, alCat("tc:", alStr(off)), tok),
			)
		} else {
			return xavT2SeedEntryTokens(arch, alTail(params), alTail(rows), acc)
		}
	}
}

// Apply `cdefs` bindings at `idx` (list of `(dst-reg . vid)`) onto token map `tmap` for `ins`.
// local
func xavT2ApplyCdefs(arch string, ins any, binds any, tmap any) any {
	if (!pairp(binds)) {
		return tmap
	} else {
		b := alHead(binds)
		r := alHead(b)
		vid := alTail(b)
		fpP := func() any { if alEqual(arch, "a64") { return (pairp(ins) && (alEq(alHead(ins), alSym("ldr-d")) || alEq(alHead(ins), alSym("ldp-d-off")))) }; return (pairp(ins) && alEqual(alHead(ins), 95)) }()
		k := alCat(func() any { if alTruthy(fpP) { return "f:" }; return "g:" }(), alStr(r))
		return xavT2ApplyCdefs(arch, ins, alTail(binds), alPut(tmap, k, alCat("param:", vid)))
	}
}

// True when token key `k` names an ABI callee-saved register on `arch` (x64: rbx/rbp/r12..r15; a64: x19..x29/d8..d15).
// local
func xavT2CalleeSavedKeyP(arch string, k string) bool {
	if alEqual(arch, "a64") {
		if ((alLen(k) > 2) && alTruthy(stringEqAt(k, 0, "g:"))) {
			r := alInt(alSub(k, 2, alLen(k)))
			return ((r >= 19) && (r <= 29))
		} else if ((alLen(k) > 2) && alTruthy(stringEqAt(k, 0, "f:"))) {
			r := alInt(alSub(k, 2, alLen(k)))
			return ((r >= 8) && (r <= 15))
		} else {
			return nil
		}
	} else if ((alLen(k) > 2) && alTruthy(stringEqAt(k, 0, "g:"))) {
		r := alInt(alSub(k, 2, alLen(k)))
		return ((r == 3) || (r == 5) || ((r >= 12) && (r <= 15)))
	} else {
		return nil
	}
}

// Clear volatile register keys and all `"tc:*"` keys across a call, keeping frame spill slots (`"m:*"`),
// call counters (`"cc:*"`/`"rcc:*"`), `"sp"`, `"f64clean"`, and ABI callee-saved registers.
// local
func xavT2KeepCallTokens(arch string, ks any, tmap any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		return xavT2KeepCallTokens(
			arch,
			alTail(ks),
			tmap,
			func() any {
				if (stringp(k) &&
					(((alLen(k) >= 2) && alTruthy(stringEqAt(k, 0, "m:"))) ||
						alTruthy(xavT2CcKeyP(k)) ||
						alTruthy(xavT2UsKeyP(k)) ||
						alEqual(k, "sp") ||
						alEqual(k, "f64clean") ||
						alTruthy(xavT2CalleeSavedKeyP(arch, k)))) {
					return alPut(acc, k, alGet(tmap, k))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Remove every `<pfx><DISP>` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
// local
func xavT2DropPfxOverlap(ks any, pfx string, plen int64, lo int64, hi int64, tmap any) any {
	if (!pairp(ks)) {
		return tmap
	} else {
		k := alHead(ks)
		if (stringp(k) && (alLen(k) > plen) && alTruthy(stringEqAt(k, 0, pfx))) {
			d := alInt(alSub(k, plen, alLen(k)))
			if ((d < hi) && (lo < alWrap((d + 8)))) {
				return xavT2DropPfxOverlap(alTail(ks), pfx, plen, lo, hi, alDel(tmap, k))
			} else {
				return xavT2DropPfxOverlap(alTail(ks), pfx, plen, lo, hi, tmap)
			}
		} else {
			return xavT2DropPfxOverlap(alTail(ks), pfx, plen, lo, hi, tmap)
		}
	}
}

// Remove every `"m:DISP"` key in `tmap` whose 8-byte interval `[DISP, DISP+8)` overlaps `[lo, hi)`.
// local
func xavT2DropMemOverlap(ks any, lo int64, hi int64, tmap any) any {
	return xavT2DropPfxOverlap(ks, "m:", 2, lo, hi, tmap)
}

// Remove every `"tc:OFF"` key in `tmap` whose 8-byte interval `[OFF, OFF+8)` overlaps `[lo, hi)`.
// local
func xavT2DropTcOverlap(ks any, lo int64, hi int64, tmap any) any {
	return xavT2DropPfxOverlap(ks, "tc:", 3, lo, hi, tmap)
}

// Remove all `"m:*"` keys from `tmap` when an aliased or unknown-base store may clobber frame spill slots.
// local
func xavT2DropAllMem(ks any, tmap any) any {
	if (!pairp(ks)) {
		return tmap
	} else {
		k := alHead(ks)
		if (stringp(k) && (alLen(k) > 2) && alTruthy(stringEqAt(k, 0, "m:"))) {
			return xavT2DropAllMem(alTail(ks), alDel(tmap, k))
		} else {
			return xavT2DropAllMem(alTail(ks), tmap)
		}
	}
}

// Remove all `"tc:*"` keys from `tmap` when a TC-derived store may clobber TC extra-arg slots.
// local
func xavT2DropAllTc(ks any, tmap any) any {
	if (!pairp(ks)) {
		return tmap
	} else {
		k := alHead(ks)
		if (stringp(k) && (alLen(k) > 3) && alTruthy(stringEqAt(k, 0, "tc:"))) {
			return xavT2DropAllTc(alTail(ks), alDel(tmap, k))
		} else {
			return xavT2DropAllTc(alTail(ks), tmap)
		}
	}
}

// Filter `tmap` across a catch-unwind edge: keep only frame spills (`"m:*"`), `"sp"`, `"f64clean"`, and call counters
// (`"cc:*"`/`"rcc:*"`); drop all registers, `"tc:*"`, and `"hclean"` (callee may have mutated the heap before unwinding).
// local
func xavT2CatchKeepTokens(ks any, tmap any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		return xavT2CatchKeepTokens(
			alTail(ks),
			tmap,
			func() any {
				if (stringp(k) &&
					(((alLen(k) >= 2) && alTruthy(stringEqAt(k, 0, "m:"))) ||
						alTruthy(xavT2CcKeyP(k)) ||
						alTruthy(xavT2UsKeyP(k)) ||
						alEqual(k, "sp") ||
						alEqual(k, "f64clean"))) {
					return alPut(acc, k, alGet(tmap, k))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Stringify a label operand safely (handles symbols, strings, and numeric local labels without crashing `cat`).
// local
func xavT2LblStr(x any) string {
	id := xavAirId(x)
	if stringp(id) {
		return id
	} else {
		return alStr(x)
	}
}

// Parse `"fp:DISP"` token into integer `DISP`, or return `nil`.
// local
func xavT2ParseFpOff(tok any) any {
	if (stringp(tok) && (alLen(tok) > 3) && alTruthy(stringEqAt(tok, 0, "fp:"))) {
		return alInt(alSub(tok, 3, alLen(tok)))
	} else {
		return nil
	}
}

// True when `imap` at index `i` is an x86-64 epilogue `mov rsp, rbp; pop rbp; ret/jmp`.
// local
func xavT2X64EpiP(imap any, i int64, n int64) bool {
	return ((alWrap((i + 2)) < n) &&
		alEqual(alVecRef(imap, i), []any{1, 4, 5}) &&
		alEqual(alVecRef(imap, alWrap((i + 1))), []any{19, 5}) &&
		alTruthy(func() any {
			t2 := alVecRef(imap, alWrap((i + 2)))
			return (pairp(t2) && (alEqual(alHead(t2), 21) || alEqual(alHead(t2), 7) || alEqual(alHead(t2), 60)))
		}()))
}

// Prove constant `sp = fp + pro-sp` at every label/branch/call across `imap[0..n)` (allowing balanced intra-block
// AArch64 scratch-spill `sub-i/add-i 31 31 K` pairs), or return `nil` on any unbalanced or unknown `sp`/`fp` write.
// local
func xavT2ProveFrameSp(arch string, imap any, i int64, n int64, proSp any, curSp any, inPro bool, seenBp bool) any {
	if (i >= n) {
		if (alTruthy(seenBp) && alTruthy(fixnump(proSp)) && (curSp == proSp)) {
			return proSp
		} else {
			return nil
		}
	} else {
		ins := alVecRef(imap, i)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEqual(arch, "a64") {
			if alEqual(ins, []any{alSym("mov-rr"), 29, 31}) {
				if (alTruthy(inPro) && (!alTruthy(seenBp))) {
					return xavT2ProveFrameSp(arch, imap, alWrap((i + 1)), n, 0, 0, true, true)
				} else {
					return nil
				}
			} else if (alEq(op, alSym("sub-i")) &&
				(xavListLen(ins) >= 4) &&
				alEqual(nth(1, ins), 31) &&
				alEqual(nth(2, ins), 31) &&
				alTruthy(fixnump(nth(3, ins)))) {
				if (!(alTruthy(seenBp) && alTruthy(fixnump(proSp)))) {
					return nil
				} else if alTruthy(inPro) {
					ns := alWrap((proSp - nth(3, ins)))
					return xavT2ProveFrameSp(arch, imap, alWrap((i + 1)), n, ns, ns, true, true)
				} else {
					return xavT2ProveFrameSp(
						arch,
						imap,
						alWrap((i + 1)),
						n,
						proSp,
						alWrap((curSp - nth(3, ins))),
						nil,
						true,
					)
				}
			} else if (alEq(op, alSym("add-i")) &&
				(xavListLen(ins) >= 4) &&
				alEqual(nth(1, ins), 31) &&
				alEqual(nth(2, ins), 31) &&
				alTruthy(fixnump(nth(3, ins)))) {
				if (alTruthy(seenBp) && alTruthy(fixnump(proSp)) && (!alTruthy(inPro))) {
					return xavT2ProveFrameSp(
						arch,
						imap,
						alWrap((i + 1)),
						n,
						proSp,
						alWrap((curSp + nth(3, ins))),
						nil,
						true,
					)
				} else {
					return nil
				}
			} else if (alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
				(alWrap((i + 1)) < n) &&
				alEqual(alVecRef(imap, alWrap((i + 1))), []any{alSym("ldp-post"), 29, 30, 31, 2})) {
				return xavT2ProveFrameSp(arch, imap, alWrap((i + 2)), n, proSp, proSp, nil, seenBp)
			} else if (alTruthy(seenBp) &&
				(((alEq(op, alSym("sub-i")) ||
							alEq(op, alSym("add-i")) ||
							alEq(op, alSym("sub-r")) ||
							alEq(op, alSym("add-r")) ||
							alEq(op, alSym("mov-rr"))) &&
						pairp(alTail(ins)) &&
						(alEqual(nth(1, ins), 31) || alEqual(nth(1, ins), 29))) ||
					alEq(op, alSym("stp-pre")) ||
					alEq(op, alSym("ldp-post")))) {
				return nil
			} else {
				cf := ((i > 0) &&
					(alEq(op, alSym("lbl")) ||
						alEq(op, alSym("b")) ||
						alEq(op, alSym("bcond")) ||
						alEq(op, alSym("cbz")) ||
						alEq(op, alSym("cbnz")) ||
						alEq(op, alSym("tbz")) ||
						alEq(op, alSym("tbnz")) ||
						alEq(op, alSym("bl")) ||
						alEq(op, alSym("blr"))))
				if (alTruthy(seenBp) && alTruthy(cf) && alTruthy(fixnump(proSp)) && (!(curSp == proSp))) {
					return nil
				} else {
					return xavT2ProveFrameSp(
						arch,
						imap,
						alWrap((i + 1)),
						n,
						proSp,
						curSp,
						alAnd(inPro, func() any { return ((!alTruthy(seenBp)) || (!alTruthy(cf))) }),
						seenBp,
					)
				}
			}
		} else if alEqual(ins, []any{1, 5, 4}) {
			if (alTruthy(inPro) && (!alTruthy(seenBp))) {
				return xavT2ProveFrameSp(arch, imap, alWrap((i + 1)), n, 0, 0, true, true)
			} else {
				return nil
			}
		} else if ((alEqual(op, 20) || alEqual(op, 18)) &&
			alTruthy(inPro) &&
			alTruthy(seenBp) &&
			alTruthy(fixnump(proSp))) {
			ns := alWrap((proSp - 8))
			return xavT2ProveFrameSp(arch, imap, alWrap((i + 1)), n, ns, ns, true, true)
		} else if (alEqual(op, 12) &&
			(xavListLen(ins) >= 3) &&
			alEqual(nth(1, ins), 4) &&
			alTruthy(fixnump(nth(2, ins)))) {
			if (alTruthy(inPro) && alTruthy(seenBp) && alTruthy(fixnump(proSp))) {
				ns := alWrap((proSp - nth(2, ins)))
				return xavT2ProveFrameSp(arch, imap, alWrap((i + 1)), n, ns, ns, true, true)
			} else {
				return nil
			}
		} else if alTruthy(xavT2X64EpiP(imap, i, n)) {
			return xavT2ProveFrameSp(arch, imap, alWrap((i + 2)), n, proSp, proSp, nil, seenBp)
		} else if (alTruthy(seenBp) &&
			(alEqual(op, 18) ||
				alEqual(op, 19) ||
				alEqual(op, 20) ||
				alTruthy(func() any {
					_, wm, _, _ := xavAmirRwMasks(ins)
					return (!((wm & 48) == 0))
				}()))) {
			return nil
		} else {
			pro1 := alAnd(
				inPro,
				func() any {
					return ((!alTruthy(seenBp)) ||
						(!((i > 0) &&
							(alEqual(op, 0) || alEqual(op, 5) || alEqual(op, 7) || alEqual(op, 9) || alEqual(op, 59)))))
				},
			)
			return xavT2ProveFrameSp(arch, imap, alWrap((i + 1)), n, proSp, curSp, pro1, seenBp)
		}
	}
}

// Build `MIR-label -> AIR-fn-name` map across `fents` from each entry's `(ev 1 (air-fn ...) ...)` tag.
// local
func xavT2LblToAirMap(fents any, acc any) any {
	if (!pairp(fents)) {
		return acc
	} else {
		fe := alHead(fents)
		lbl := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return nil }()
		anm := func() any { if (pairp(fe) && (xavListLen(fe) >= 7)) { return xavT2FindAirFnTag(nth(6, fe)) }; return nil }()
		return xavT2LblToAirMap(
			alTail(fents),
			func() any { if (stringp(lbl) && stringp(anm)) { return alPut(acc, lbl, anm) }; return acc }(),
		)
	}
}

// Update token map across a direct or indirect call: drop volatile regs, `tc:*`, and `hclean` (except for pure
// runtime `rt_f64_unbox`), keep `m:*`/`cc:*`/`rcc:*`/`sp`/callee-saved, model runtime `rt_f64_unbox(arg0)` as
// `(load <arg0> 3)`, bind `f:0`/`g:0` to `"call:C#K"` for user AIR calls resolved via `lbl-to-air` (`"cc:C"`), and
// isolate runtime symbols in `"rtcall:T#K"` / `"rcc:T"` so they never collide with user AIR call ordinals.
// local
func xavT2StepCallTok(arch string, tgt any, lblToAir any, idx int64, tmap any) any {
	if (alEqual(arch, "x64") &&
		stringp(tgt) &&
		(!(alHas(lblToAir, tgt))) &&
		alEqual(tgt, "rt_x64_wr_slow")) {
		return alPut(alDel(tmap, "g:11"), "g:10", alCat("inst:", alStr(idx)))
	} else {
		t1 := xavT2KeepCallTokens(arch, mapKeys(tmap), tmap, map[any]any{})
		if (!stringp(tgt)) {
			return t1
		} else if ((!(alHas(lblToAir, tgt))) && alEqual(tgt, "rt_f64_unbox")) {
			t1c := func() any { if alHas(tmap, "hclean") { return alPut(t1, "hclean", "1") }; return t1 }()
			a0k := func() any { if alEqual(arch, "a64") { return "g:0" }; return "g:7" }()
			a0t := func() any { if alHas(tmap, a0k) { return alGet(tmap, a0k) }; return nil }()
			if stringp(a0t) {
				return alPut(t1c, "f:0", alCat("(load ", a0t, " 3)"))
			} else {
				ck := "rcc:rt_f64_unbox"
				k := func() any { if alHas(t1c, ck) { return alGet(t1c, ck) }; return 0 }()
				if alTruthy(fixnump(k)) {
					ctok := alCat("rtcall:rt_f64_unbox#", alStr(k))
					return alPut(alPut(alPut(t1c, ck, alWrap((k + 1))), "f:0", ctok), "g:0", ctok)
				} else {
					itok := alCat("inst:", alStr(idx))
					return alPut(alPut(alPut(t1c, ck, "?"), "f:0", itok), "g:0", itok)
				}
			}
		} else {
			isAir := alHas(lblToAir, tgt)
			t1a := func() any { if ((!alTruthy(isAir)) && alEqual(tgt, "rt_w1d_vec_writable") && alHas(tmap, "hclean")) { return alPut(t1, "hclean", "1") }; return t1 }()
			cname := func() any { if alTruthy(isAir) { return alGet(lblToAir, tgt) }; return tgt }()
			ck := alCat(func() any { if alTruthy(isAir) { return "cc:" }; return "rcc:" }(), cname)
			pfx := func() any { if alTruthy(isAir) { return "call:" }; return "rtcall:" }()
			k := func() any { if alHas(t1a, ck) { return alGet(t1a, ck) }; return 0 }()
			uk := alCat("us:", cname)
			me := alStr(idx)
			pvU := alMapGetOr(t1a, uk, nil)
			nu := func() any {
				if (pvU == nil) {
					return me
				} else if alEqual(pvU, me) {
					return me
				} else {
					return "!"
				}
			}()
			t1u := func() any { if alTruthy(isAir) { return alPut(t1a, uk, nu) }; return t1a }()
			if alTruthy(fixnump(k)) {
				ctok := alCat(pfx, cname, "#", alStr(k))
				return alPut(alPut(alPut(t1u, ck, alWrap((k + 1))), "f:0", ctok), "g:0", ctok)
			} else if (alTruthy(isAir) && alEqual(nu, me)) {
				ctok := alCat("call:", cname, "#0")
				t1b := xavT2DropTokSub(mapKeys(t1u), ctok, t1u)
				return alPut(alPut(alPut(t1b, ck, "?"), "f:0", ctok), "g:0", ctok)
			} else {
				itok := alCat("inst:", alStr(idx))
				return alPut(alPut(alPut(t1u, ck, "?"), "f:0", itok), "g:0", itok)
			}
		}
	}
}

// Decode ARM64 8-bit VFP `fmov` immediate `imm8` into its exact 64-bit IEEE-754 decimal bit string.
// local
func xavT2A64FmovImm8Str(imm8 int64) string {
	sgn := (alShr(imm8, 7) & 1)
	b6 := (alShr(imm8, 6) & 1)
	nb6 := alWrap((1 - b6))
	e10 := (alShr(imm8, 4) & 3)
	exp11 := (alWrap(alShl(nb6, 10)) | (alWrap(alShl(func() any { if (b6 == 1) { return 255 }; return 0 }(), 2)) | e10))
	mant := (imm8 & 15)
	p48 := 281474976710656
	p52 := 4503599627370496
	mag := ((exp11 * p52) + (mant * p48))
	return alStr(func() any { if (sgn == 0) { return mag }; return (mag - alBigInt("18446744073709551616")) }())
}

// Lexicographical `<` on two strings (for canonical commutative expression tokens).
// local
func xavT2StrLtP(a string, b string) bool {
	return xavT2StrLtLoop(a, b, 0, alLen(a), alLen(b))
}

// Tail loop for xav-t2-str-lt-p.
// local
func xavT2StrLtLoop(a string, b string, i int64, na int64, nb int64) bool {
	if (i >= na) {
		return (na < nb)
	} else if (i >= nb) {
		return nil
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca < cb) {
			return true
		} else if (ca > cb) {
			return nil
		} else {
			return xavT2StrLtLoop(a, b, alWrap((i + 1)), na, nb)
		}
	}
}

// Canonical structural expression token for binary FP op `op` (`"fadd"`, `"fsub"`, `"fmul"`, `"fdiv"`).
// local
func xavT2BinTok(op string, ta string, tb string) string {
	if ((alEqual(op, "fadd") || alEqual(op, "fmul")) && alTruthy(xavT2StrLtP(tb, ta))) {
		return alCat("(", op, " ", tb, " ", ta, ")")
	} else {
		return alCat("(", op, " ", ta, " ", tb, ")")
	}
}

// Look up expected token for AIR-L operand `op` in `air-toks` (variable name or inline `(i N)` immediate), or nil.
// local
func xavT2AirOpTok(op any, airToks any) any {
	if (pairp(op) &&
		(xavListLen(op) == 2) &&
		alEqual(xavAirId(alHead(op)), "i") &&
		numberp(nth(1, op))) {
		return alCat("imm:", alStr(nth(1, op)))
	} else if (!pairp(op)) {
		id := xavAirId(op)
		if alHas(airToks, id) {
			return alGet(airToks, id)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extract parameter name list from an AIR-L block's param list `((p0 t0) ...)`.
// local
func xavT2AirBlkPnames(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xavT2AirBlkPnames(
			alTail(ps),
			alCons(func() any { if pairp(p) { return xavAirId(alHead(p)) }; return "" }(), acc),
		)
	}
}

// Target block name of a bare label `lbl` or parameterized branch target `(lbl a0 ...)`.
// local
func xavT2AirArmTgt(arm any) string {
	return xavAirId(func() any { if pairp(arm) { return alHead(arm) }; return arm }())
}

// Record incoming edge arguments of branch target `arm` (`lbl` or `(lbl a0 ...)`) into `jmap`.
// local
func xavT2AirAddArm(arm any, jmap any) any {
	tgt := xavT2AirArmTgt(arm)
	if (alLen(tgt) > 0) {
		return alPut(jmap, tgt, alCons(func() any { if pairp(arm) { return alTail(arm) }; return nil }(), alMapGetOr(jmap, tgt, nil)))
	} else {
		return jmap
	}
}

// Record incoming edge arguments of `switch` case pairs `((k arm) ...)` into `jmap`.
// local
func xavT2AirAddSwArms(cases any, jmap any) any {
	if (!pairp(cases)) {
		return jmap
	} else {
		c := alHead(cases)
		return xavT2AirAddSwArms(
			alTail(cases),
			func() any { if (pairp(c) && (xavListLen(c) >= 2)) { return xavT2AirAddArm(nth(1, c), jmap) }; return jmap }(),
		)
	}
}

// Record incoming edge arguments from an AIR-L terminator (`jump`, `br`, `switch`) into `jmap`.
// local
func xavT2AirAddTermJumps(term any, jmap any) any {
	if (!pairp(term)) {
		return jmap
	} else {
		op := xavAirId(alHead(term))
		n := xavListLen(term)
		if (alEqual(op, "jump") && (n >= 2)) {
			if pairp(nth(1, term)) {
				return xavT2AirAddArm(nth(1, term), jmap)
			} else {
				tgt := xavAirId(nth(1, term))
				if (alLen(tgt) > 0) {
					return alPut(jmap, tgt, alCons(alTail(alTail(term)), alMapGetOr(jmap, tgt, nil)))
				} else {
					return jmap
				}
			}
		} else if (alEqual(op, "br") && (n >= 4)) {
			return xavT2AirAddArm(nth(3, term), xavT2AirAddArm(nth(2, term), jmap))
		} else if (alEqual(op, "switch") && (n >= 3)) {
			return xavT2AirAddSwArms(alTail(alTail(alTail(term))), xavT2AirAddArm(nth(2, term), jmap))
		} else {
			return jmap
		}
	}
}

// Collect `(bname -> param-names)` and `(bname -> list-of-incoming-arg-lists)` across AIR-L blocks `blks`.
// local
func xavT2AirCollectJumps(blks any, bparams any, jmap any) (any, any) {
	if (!pairp(blks)) {
		return bparams, jmap
	} else {
		blk := alHead(blks)
		if (!(pairp(blk) && alEqual(xavAirId(alHead(blk)), "block") && (xavListLen(blk) >= 4))) {
			return xavT2AirCollectJumps(alTail(blks), bparams, jmap)
		} else {
			bnm := xavAirId(nth(1, blk))
			bps := xavT2AirBlkPnames(nth(2, blk), nil)
			bp1 := func() any { if pairp(bps) { return alPut(bparams, bnm, bps) }; return bparams }()
			b0 := alTail(alTail(alTail(blk)))
			body := func() any { if (pairp(b0) && pairp(alHead(b0)) && alEqual(xavAirId(alHead(alHead(b0))), "attrs")) { return alTail(b0) }; return b0 }()
			term := func() any { if pairp(body) { return alHead(reverse(body)) }; return nil }()
			jm1 := xavT2AirAddTermJumps(term, jmap)
			return xavT2AirCollectJumps(alTail(blks), bp1, jm1)
		}
	}
}

// Return the joined expected token (unanimous or 2-way `(phi A B)`) for block param `k` across all incoming edges, or nil.
// local
func xavT2AirJumpParamTok(jlists any, k int64, airToks any, cur any) any {
	if (!pairp(jlists)) {
		return cur
	} else {
		args := alHead(jlists)
		tok := func() any { if (k < xavListLen(args)) { return xavT2AirOpTok(nth(k, args), airToks) }; return nil }()
		if (!stringp(tok)) {
			return nil
		} else if (cur == nil) {
			return xavT2AirJumpParamTok(alTail(jlists), k, airToks, tok)
		} else {
			m := xavT2PhiMeet(cur, tok)
			if stringp(m) {
				return xavT2AirJumpParamTok(alTail(jlists), k, airToks, m)
			} else {
				return nil
			}
		}
	}
}

// Bind block parameters `pnames` of one block whose incoming `(jump ...)` arguments all agree on one expected token.
// local
func xavT2AirBindBparams(pnames any, k int64, jlists any, airToks any) any {
	if (!pairp(pnames)) {
		return airToks
	} else {
		pn := alHead(pnames)
		tok := func() any { if ((alLen(pn) > 0) && (!(alHas(airToks, pn)))) { return xavT2AirJumpParamTok(jlists, k, airToks, nil) }; return nil }()
		return xavT2AirBindBparams(
			alTail(pnames),
			alWrap((k + 1)),
			jlists,
			func() any { if stringp(tok) { return alPut(airToks, pn, tok) }; return airToks }(),
		)
	}
}

// Propagate unanimous incoming `(jump ...)` tokens into all AIR-L block parameters.
// local
func xavT2AirPropBparams(bks any, bparams any, jmap any, airToks any) any {
	if (!pairp(bks)) {
		return airToks
	} else {
		b := alHead(bks)
		jlists := alMapGetOr(jmap, b, nil)
		return xavT2AirPropBparams(
			alTail(bks),
			bparams,
			jmap,
			func() any { if pairp(jlists) { return xavT2AirBindBparams(alGet(bparams, b), 0, jlists, airToks) }; return airToks }(),
		)
	}
}

// Extract successor block names from an AIR-L block terminator (`jump`, `br`, `switch`).
// local
func xavT2AirTermSuccs(term any) any {
	if (!pairp(term)) {
		return nil
	} else {
		op := xavAirId(alHead(term))
		n := xavListLen(term)
		if (alEqual(op, "jump") && (n >= 2)) {
			return []any{xavT2AirArmTgt(nth(1, term))}
		} else if (alEqual(op, "br") && (n >= 4)) {
			return []any{xavT2AirArmTgt(nth(2, term)), xavT2AirArmTgt(nth(3, term))}
		} else if (alEqual(op, "switch") && (n >= 3)) {
			return xavT2AirSwitchSuccs(alTail(alTail(alTail(term))), []any{xavT2AirArmTgt(nth(2, term))})
		} else {
			return nil
		}
	}
}

// Collect target block names from AIR-L `switch` case pairs `((k lbl) ...)`.
// local
func xavT2AirSwitchSuccs(cases any, acc any) any {
	if (!pairp(cases)) {
		return acc
	} else {
		c := alHead(cases)
		return xavT2AirSwitchSuccs(
			alTail(cases),
			func() any { if (pairp(c) && (xavListLen(c) >= 2)) { return alCons(xavT2AirArmTgt(nth(1, c)), acc) }; return acc }(),
		)
	}
}

// True when any statement in AIR-L block body `forms` may write mutable heap memory.
// local
func xavT2AirBlkWritesP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else {
		f := alHead(forms)
		isEq := (pairp(f) && alEqual(xavAirId(alHead(f)), "=") && (xavListLen(f) >= 3))
		rhs := func() any { if alTruthy(isEq) { return nth(2, f) }; return f }()
		op := func() any { if pairp(rhs) { return xavAirId(alHead(rhs)) }; return "" }()
		if (stringp(op) && alTruthy(xavT2AirHeapWriteP(op, rhs))) {
			return true
		} else {
			return xavT2AirBlkWritesP(alTail(forms))
		}
	}
}

// Mark all block names in `succs` as heap-dirty in `hdirty`, returning `(values hdirty chg)`.
// local
func xavT2AirMarkDirty(succs any, hdirty any, chg bool) (any, any) {
	if (!pairp(succs)) {
		return hdirty, chg
	} else {
		s := alHead(succs)
		if (stringp(s) && (!(alHas(hdirty, s)))) {
			return xavT2AirMarkDirty(alTail(succs), alPut(hdirty, s, true), true)
		} else {
			return xavT2AirMarkDirty(alTail(succs), hdirty, chg)
		}
	}
}

// One pass propagating AIR-L heap-dirty status across block terminators.
// local
func xavT2AirDirtyPass(blks any, hdirty any, chg bool) (any, any) {
	if (!pairp(blks)) {
		return hdirty, chg
	} else {
		blk := alHead(blks)
		if (!(pairp(blk) && alEqual(xavAirId(alHead(blk)), "block") && (xavListLen(blk) >= 4))) {
			return xavT2AirDirtyPass(alTail(blks), hdirty, chg)
		} else {
			bnm := xavAirId(nth(1, blk))
			b0 := alTail(alTail(alTail(blk)))
			body := func() any { if (pairp(b0) && pairp(alHead(b0)) && alEqual(xavAirId(alHead(alHead(b0))), "attrs")) { return alTail(b0) }; return b0 }()
			if (alHas(hdirty, bnm) || alTruthy(xavT2AirBlkWritesP(body))) {
				term := func() any { if pairp(body) { return alHead(reverse(body)) }; return nil }()
				hd1, chg1 := xavT2AirMarkDirty(xavT2AirTermSuccs(term), hdirty, chg)
				return xavT2AirDirtyPass(alTail(blks), hd1, chg1)
			} else {
				return xavT2AirDirtyPass(alTail(blks), hdirty, chg)
			}
		}
	}
}

// Compute the fixed-point set of AIR-L block names whose entry is reachable after any heap store or call.
// local
func xavT2AirDirtyFix(blks any, hdirty any, steps int64) any {
	if (steps <= 0) {
		return hdirty
	} else {
		hd1, chg := xavT2AirDirtyPass(blks, hdirty, nil)
		if alTruthy(chg) {
			return xavT2AirDirtyFix(blks, hd1, alWrap((steps - 1)))
		} else {
			return hd1
		}
	}
}

// True when s-expr `x` contains `(kind f64)` (boxed f64 fact on an AIR-L parameter or `=` statement).
// local
func xavT2HasF64KindP(x any) bool {
	if (!pairp(x)) {
		return nil
	} else if ((xavListLen(x) == 2) &&
		alEqual(xavAirId(alHead(x)), "kind") &&
		alEqual(xavAirId(nth(1, x)), "f64")) {
		return true
	} else {
		return (alTruthy(xavT2HasF64KindP(alHead(x))) || alTruthy(xavT2HasF64KindP(alTail(x))))
	}
}

// Record any parameter in `ps` carrying `(kind f64)` into boxed-f64 set `f64v`.
// local
func xavT2AirF64Params(ps any, f64v any) any {
	if (!pairp(ps)) {
		return f64v
	} else {
		p := alHead(ps)
		pnm := func() any { if pairp(p) { return xavAirId(alHead(p)) }; return "" }()
		return xavT2AirF64Params(
			alTail(ps),
			func() any { if ((alLen(pnm) > 0) && alTruthy(xavT2HasF64KindP(p))) { return alPut(f64v, pnm, true) }; return f64v }(),
		)
	}
}

// Poison any callee key in `m2` that is absent from `m1`.
// local
func xavT2AirCcntMeet2(ks any, m1 any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		return xavT2AirCcntMeet2(
			alTail(ks),
			m1,
			func() any { if alHas(m1, k) { return acc }; return alPut(acc, k, "?") }(),
		)
	}
}

// Meet two AIR per-callee call-ordinal maps: keep equal counters, poison any disagreeing or one-sided callee to `"?"`.
// local
func xavT2AirCcntMeet(ks any, m1 any, m2 any, acc any) any {
	if (!pairp(ks)) {
		return xavT2AirCcntMeet2(mapKeys(m2), m1, acc)
	} else {
		k := alHead(ks)
		return xavT2AirCcntMeet(
			alTail(ks),
			m1,
			m2,
			func() any { if (alHas(m2, k) && alEqual(alGet(m1, k), alGet(m2, k))) { return alPut(acc, k, alGet(m1, k)) }; return alPut(acc, k, "?") }(),
		)
	}
}

// Extract the body statement list from an AIR-L `(block BNM PARAMS [(attrs ...)] ...)` form.
// local
func xavT2AirBlkBody(blk any) any {
	b0 := alTail(alTail(alTail(blk)))
	if (pairp(b0) && pairp(alHead(b0)) && alEqual(xavAirId(alHead(alHead(b0))), "attrs")) {
		return alTail(b0)
	} else {
		return b0
	}
}

// Build `(values entry-bnm bmap)` mapping AIR-L block names to body statement lists.
// local
func xavT2AirBmap(blks any, acc any, entry any) (any, any) {
	if (!pairp(blks)) {
		return entry, acc
	} else {
		blk := alHead(blks)
		if (pairp(blk) && alEqual(xavAirId(alHead(blk)), "block") && (xavListLen(blk) >= 4)) {
			bnm := xavAirId(nth(1, blk))
			return xavT2AirBmap(
				alTail(blks),
				alPut(acc, bnm, xavT2AirBlkBody(blk)),
				func() any { if (entry == nil) { return bnm }; return entry }(),
			)
		} else {
			return xavT2AirBmap(alTail(blks), acc, entry)
		}
	}
}

// Step per-callee call counters `cc` and active catch handlers `act` across one AIR-L block body `forms`,
// recording `(handler-bnm cc outer-act)` catch-unwind edges in `cedges`.
// local
func xavT2AirCcntStepBody(forms any, cc any, act any, cedges any) (any, any, any) {
	if (!pairp(forms)) {
		return cc, act, cedges
	} else {
		f := alHead(forms)
		isEq := (pairp(f) && alEqual(xavAirId(alHead(f)), "=") && (xavListLen(f) >= 3))
		rhs := func() any { if alTruthy(isEq) { return nth(2, f) }; return f }()
		op := func() any { if pairp(rhs) { return xavAirId(alHead(rhs)) }; return "" }()
		n := func() any { if pairp(rhs) { return xavListLen(rhs) }; return 0 }()
		if (alEqual(op, "h.catch.enter") &&
			(n >= 2) &&
			pairp(nth(1, rhs)) &&
			alEqual(xavAirId(alHead(nth(1, rhs))), "blk") &&
			(xavListLen(nth(1, rhs)) >= 2)) {
			hb := xavAirId(nth(1, nth(1, rhs)))
			act1 := alPut(act, hb, true)
			return xavT2AirCcntStepBody(alTail(forms), cc, act1, alCons([]any{hb, cc, alDel(act1, hb)}, cedges))
		} else if (alEqual(op, "call") ||
			alEqual(op, "call.dir") ||
			alEqual(op, "l.call.dir") ||
			alEqual(op, "call.clo") ||
			alEqual(op, "call.ind") ||
			alEqual(op, "call.rt")) {
			ce1 := func() any { if (alLen(act) > 0) { return xavT2PushCatchEdges(mapKeys(act), cc, act, cedges) }; return cedges }()
			cname := func() any { if ((alEqual(op, "call") || alEqual(op, "call.dir") || alEqual(op, "l.call.dir")) && (n >= 2)) { return xavT2AirCallName(nth(1, rhs)) }; return nil }()
			cc1 := func() any {
				if (stringp(cname) && (alLen(cname) > 0)) {
					k := func() any { if alHas(cc, cname) { return alGet(cc, cname) }; return 0 }()
					return alPut(cc, cname, func() any { if alTruthy(fixnump(k)) { return alWrap((k + 1)) }; return "?" }())
				} else {
					return cc
				}
			}()
			return xavT2AirCcntStepBody(alTail(forms), cc1, act, ce1)
		} else {
			return xavT2AirCcntStepBody(alTail(forms), cc, act, cedges)
		}
	}
}

// Propagate `(out-cc, out-act)` into AIR successor block names `succs`, meeting `ccnt` and enqueueing changed blocks.
// local
func xavT2AirCcntMeetSuccs(succs any, outCc any, outAct any, inM any, actM any, wl any) (any, any, any) {
	if (!pairp(succs)) {
		return inM, actM, wl
	} else {
		s := alHead(succs)
		oldA := alMapGetOr(actM, s, map[any]any{})
		newA := func() any { if (alLen(outAct) == 0) { return oldA }; return xavT2SetUnion(mapKeys(outAct), outAct, oldA) }()
		aChg := (!(alLen(newA) == alLen(oldA)))
		actM1 := func() any { if alTruthy(aChg) { return alPut(actM, s, newA) }; return actM }()
		if (!(alHas(inM, s))) {
			return xavT2AirCcntMeetSuccs(alTail(succs), outCc, outAct, alPut(inM, s, outCc), actM1, alCons(s, wl))
		} else {
			old := alGet(inM, s)
			m := xavT2AirCcntMeet(mapKeys(old), old, outCc, map[any]any{})
			chg := alOr(
				aChg,
				func() any {
					return ((!(alLen(m) == alLen(old))) || (!(alTruthy(xavT2TmapEqP(mapKeys(m), m, old)))))
				},
			)
			return xavT2AirCcntMeetSuccs(
				alTail(succs),
				outCc,
				outAct,
				func() any { if alTruthy(chg) { return alPut(inM, s, m) }; return inM }(),
				actM1,
				func() any { if alTruthy(chg) { return alCons(s, wl) }; return wl }(),
			)
		}
	}
}

// Propagate collected AIR catch-unwind edges `((hb cc outer-act) ...)` into handler entry maps.
// local
func xavT2AirCcntMeetCedges(cedges any, inM any, actM any, wl any) (any, any, any) {
	if (!pairp(cedges)) {
		return inM, actM, wl
	} else {
		e := alHead(cedges)
		in1, am1, wl1 := xavT2AirCcntMeetSuccs([]any{nth(0, e)}, nth(1, e), nth(2, e), inM, actM, wl)
		return xavT2AirCcntMeetCedges(alTail(cedges), in1, am1, wl1)
	}
}

// CFG worklist computing path-sensitive per-block entry call-ordinal maps (`bnm -> ccnt`), failing closed on timeout.
// local
func xavT2AirCcntWl(bmap any, inM any, actM any, wl any, steps int64) any {
	if (!pairp(wl)) {
		return inM
	} else if (steps <= 0) {
		return map[any]any{}
	} else {
		b := alHead(wl)
		body := alMapGetOr(bmap, b, nil)
		cc0 := alMapGetOr(inM, b, map[any]any{})
		act0 := alMapGetOr(actM, b, map[any]any{})
		if (!pairp(body)) {
			return xavT2AirCcntWl(bmap, inM, actM, alTail(wl), alWrap((steps - 1)))
		} else {
			outCc, outAct, cedges := xavT2AirCcntStepBody(body, cc0, act0, nil)
			succs := xavT2AirTermSuccs(alHead(reverse(body)))
			in1, am1, wl1 := xavT2AirCcntMeetSuccs(succs, outCc, outAct, inM, actM, alTail(wl))
			in2, am2, wl2 := xavT2AirCcntMeetCedges(cedges, in1, am1, wl1)
			return xavT2AirCcntWl(bmap, in2, am2, wl2, alWrap((steps - 1)))
		}
	}
}

// Compute path-sensitive per-block entry call-ordinal map (`bnm -> ccnt`) over AIR-L blocks `blks`.
// local
func xavT2AirCcntFix(blks any) any {
	entry, bmap := xavT2AirBmap(blks, map[any]any{}, nil)
	if (entry == nil) {
		return map[any]any{}
	} else {
		return xavT2AirCcntWl(
			bmap,
			alPut(map[any]any{}, entry, map[any]any{}),
			map[any]any{},
			[]any{entry},
			alWrap((32 * alWrap((2 + xavListLen(blks))))),
		)
	}
}

// Fixed-point iteration of AIR-L expected-token discovery across block bodies and `(jump ...)` block params.
// local
func xavT2AirTokFix(blks any, entry any, bmap any, bparams any, jmap any, hdirty any, inCcnt any, inUs any, acc any, f64v any, steps int64) any {
	inPc := xavT2AirPcFix(entry, bmap, bparams, acc, xavT2AirBlkWritesP, xavT2AirTermSuccs)
	r := xavT2AirTokBlks(blks, hdirty, inCcnt, inPc, inUs, acc, f64v)
	acc1 := nth(0, r)
	f64v1 := nth(1, r)
	acc2 := xavT2AirPropBparams(mapKeys(bparams), bparams, jmap, acc1)
	if ((steps <= 1) || ((alLen(acc2) == alLen(acc)) && (alLen(f64v1) == alLen(f64v)))) {
		return acc2
	} else {
		return xavT2AirTokFix(
			blks,
			entry,
			bmap,
			bparams,
			jmap,
			hdirty,
			inCcnt,
			inUs,
			acc2,
			f64v1,
			alWrap((steps - 1)),
		)
	}
}

// Build expected value-token map (`AIR-VID -> expected-token`) across all parameters and AIR-L blocks `blks`.
// local
func xavT2BuildAirTokens(params any, blks any) any {
	bparams, jmap := xavT2AirCollectJumps(blks, map[any]any{}, map[any]any{})
	entry, bmap := xavT2AirBmap(blks, map[any]any{}, nil)
	hdirty := xavT2AirDirtyFix(blks, map[any]any{}, alWrap((2 + xavListLen(blks))))
	inCcnt := xavT2AirCcntFix(blks)
	inUs := xavT2AirUsFix(entry, bmap, xavT2AirTermSuccs)
	f64v0 := xavT2AirF64Params(params, map[any]any{})
	return xavT2AirTokFix(
		blks,
		entry,
		bmap,
		bparams,
		jmap,
		hdirty,
		inCcnt,
		inUs,
		xavT2AirTokParams(params, map[any]any{}),
		f64v0,
		6,
	)
}

// Seed expected token map with `"param:<pnm>"` for every function parameter.
// local
func xavT2AirTokParams(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		p := alHead(ps)
		pnm := func() any { if pairp(p) { return xavAirId(alHead(p)) }; return "" }()
		return xavT2AirTokParams(
			alTail(ps),
			func() any { if (alLen(pnm) > 0) { return alPut(acc, pnm, alCat("param:", pnm)) }; return acc }(),
		)
	}
}

// True when AIR-L operation `op` / `rhs` may write mutable heap memory (invalidating subsequent `l.load` tokens).
// local
func xavT2AirHeapWriteP(op string, rhs any) bool {
	if (alTruthy(xavStrStartsWithP(op, "l.store")) ||
		alTruthy(xavStrStartsWithP(op, "l.atomic")) ||
		alEqual(op, "call") ||
		alEqual(op, "call.dir") ||
		alEqual(op, "l.call.dir") ||
		alEqual(op, "call.clo") ||
		alEqual(op, "call.ind")) {
		return true
	} else if (alEqual(op, "call.rt") && pairp(rhs) && (xavListLen(rhs) >= 2)) {
		cn := xavT2AirCallName(nth(1, rhs))
		return (!(alEqual(cn, "rt_f64_unbox") || alEqual(cn, "rt_w1d_vec_writable")))
	} else {
		return nil
	}
}

// Walk AIR-L blocks `blks` recording expected tokens for constants, copies, refinements, FP ops, conversions & calls
// using each block's CFG-computed entry call-ordinal map (`in-ccnt`), clean phi-epoch (`in-pc`), and single-site (`in-us`).
// local
func xavT2AirTokBlks(blks any, hdirty any, inCcnt any, inPc any, inUs any, acc any, f64v any) any {
	if (!pairp(blks)) {
		return []any{acc, f64v}
	} else {
		blk := alHead(blks)
		if (!(pairp(blk) && alEqual(xavAirId(alHead(blk)), "block") && (xavListLen(blk) >= 4))) {
			return xavT2AirTokBlks(alTail(blks), hdirty, inCcnt, inPc, inUs, acc, f64v)
		} else {
			bnm := xavAirId(nth(1, blk))
			f64v0 := xavT2AirF64Params(nth(2, blk), f64v)
			body := xavT2AirBlkBody(blk)
			cc0 := alMapGetOr(inCcnt, bnm, nil)
			pc0 := alMapGetOr(inPc, bnm, map[any]any{})
			us0 := alMapGetOr(inUs, bnm, map[any]any{})
			r := xavT2AirTokBody(body, bnm, 0, acc, cc0, f64v0, (!(alHas(hdirty, bnm))), pc0, us0)
			return xavT2AirTokBlks(alTail(blks), hdirty, inCcnt, inPc, inUs, nth(0, r), nth(2, r))
		}
	}
}

// Extract callee name string from AIR-L direct call operand `(sym NAME)` or bare symbol/string, or nil.
// local
func xavT2AirCallName(op any) any {
	if (pairp(op) && (xavListLen(op) >= 2) && alEqual(xavAirId(alHead(op)), "sym")) {
		return xavAirId(nth(1, op))
	} else if (!pairp(op)) {
		return xavAirId(op)
	} else {
		return nil
	}
}

// True when `l.load` form `rhs` is an immutable boxed-f64 payload load `(l.load (type f64) X (i 3))` with `X` in `f64v`.
// local
func xavT2AirF64UnboxLoadP(rhs any, f64v any) bool {
	return ((xavListLen(rhs) >= 4) &&
		pairp(nth(3, rhs)) &&
		alEqual(xavAirId(alHead(nth(3, rhs))), "i") &&
		alEqual(nth(1, nth(3, rhs)), 3) &&
		pairp(nth(1, rhs)) &&
		(xavListLen(nth(1, rhs)) >= 2) &&
		alEqual(xavAirId(alHead(nth(1, rhs))), "type") &&
		alEqual(xavAirId(nth(1, nth(1, rhs))), "f64") &&
		(!(pairp(nth(2, rhs)))) &&
		alHas(f64v, xavAirId(nth(2, rhs))))
}

// Record expected tokens for one AIR-L block body `forms`, tracking path-sensitive per-callee call ordinals in `ccnt`
// (or `nil` if unreachable), boxed-f64 value IDs in `f64v`, `hclean`, per-phi clean epoch `pc`, and single-site map `us`.
// local
func xavT2AirTokBody(forms any, bnm string, si int64, acc any, ccnt any, f64v any, hclean bool, pc any, us any) any {
	if (!pairp(forms)) {
		return []any{acc, ccnt, f64v, hclean}
	} else {
		f := alHead(forms)
		isEq := (pairp(f) &&
			alEqual(xavAirId(alHead(f)), "=") &&
			(xavListLen(f) >= 3) &&
			pairp(nth(1, f)) &&
			(!(pairp(alHead(nth(1, f))))))
		if (!alTruthy(isEq)) {
			fop := func() any { if pairp(f) { return xavAirId(alHead(f)) }; return "" }()
			hw := alAnd(stringp(fop), func() any { return xavT2AirHeapWriteP(fop, f) })
			hc1 := func() any { if alTruthy(hw) { return nil }; return hclean }()
			pc1 := func() any { if alTruthy(hw) { return map[any]any{} }; return pc }()
			cn0 := func() any {
				if ((alEqual(fop, "call") || alEqual(fop, "call.dir") || alEqual(fop, "l.call.dir")) &&
					(xavListLen(f) >= 2)) {
					return xavT2AirCallName(nth(1, f))
				} else {
					return nil
				}
			}()
			cc1 := func() any {
				if ((!(ccnt == nil)) && stringp(cn0) && (alLen(cn0) > 0)) {
					k := func() any { if alHas(ccnt, cn0) { return alGet(ccnt, cn0) }; return 0 }()
					return alPut(ccnt, cn0, func() any { if alTruthy(fixnump(k)) { return alWrap((k + 1)) }; return "?" }())
				} else {
					return ccnt
				}
			}()
			us1 := func() any {
				if (stringp(cn0) && (alLen(cn0) > 0)) {
					sid := alCat(bnm, ":", alStr(si))
					pv := alMapGetOr(us, cn0, nil)
					return alPut(us, cn0, func() any {
						if (pv == nil) {
							return sid
						} else if alEqual(pv, sid) {
							return sid
						} else {
							return "!"
						}
					}())
				} else {
					return us
				}
			}()
			return xavT2AirTokBody(alTail(forms), bnm, alWrap((si + 1)), acc, cc1, f64v, hc1, pc1, us1)
		} else {
			vid := xavAirId(alHead(nth(1, f)))
			rhs := nth(2, f)
			op := func() any { if pairp(rhs) { return xavAirId(alHead(rhs)) }; return "" }()
			n := func() any { if pairp(rhs) { return xavListLen(rhs) }; return 0 }()
			hw := alAnd(stringp(op), func() any { return xavT2AirHeapWriteP(op, rhs) })
			hc1 := func() any { if alTruthy(hw) { return nil }; return hclean }()
			pc1 := func() any { if alTruthy(hw) { return map[any]any{} }; return pc }()
			isF64b := alOr(
				alEqual(op, "h.f64.box"),
				func() any {
					return alOr(
						xavT2HasF64KindP(alTail(alTail(f))),
						func() any {
							return ((alEqual(op, "l.copy") || alEqual(op, "h.refine")) &&
								(n >= 2) &&
								(!(pairp(nth(1, rhs)))) &&
								alHas(f64v, xavAirId(nth(1, rhs))))
						},
					)
				},
			)
			f64v1 := func() any { if alTruthy(isF64b) { return alPut(f64v, vid, true) }; return f64v }()
			if ((alEqual(op, "call") || alEqual(op, "call.dir") || alEqual(op, "l.call.dir")) && (n >= 2)) {
				cname := xavT2AirCallName(nth(1, rhs))
				sid := alCat(bnm, ":", alStr(si))
				pv := func() any { if (stringp(cname) && (alLen(cname) > 0)) { return alMapGetOr(us, cname, nil) }; return nil }()
				nu := func() any {
					if (pv == nil) {
						return sid
					} else if alEqual(pv, sid) {
						return sid
					} else {
						return "!"
					}
				}()
				us1 := func() any { if (stringp(cname) && (alLen(cname) > 0)) { return alPut(us, cname, nu) }; return us }()
				if (stringp(cname) && (alLen(cname) > 0) && (!(ccnt == nil))) {
					k := func() any { if alHas(ccnt, cname) { return alGet(ccnt, cname) }; return 0 }()
					if alTruthy(fixnump(k)) {
						tok := alCat("call:", cname, "#", alStr(k))
						return xavT2AirTokBody(
							alTail(forms),
							bnm,
							alWrap((si + 1)),
							alPut(acc, vid, tok),
							alPut(ccnt, cname, alWrap((k + 1))),
							f64v1,
							nil,
							map[any]any{},
							us1,
						)
					} else {
						acc1 := func() any { if alEqual(nu, sid) { return alPut(acc, vid, alCat("call:", cname, "#0")) }; return acc }()
						return xavT2AirTokBody(
							alTail(forms),
							bnm,
							alWrap((si + 1)),
							acc1,
							alPut(ccnt, cname, "?"),
							f64v1,
							nil,
							map[any]any{},
							us1,
						)
					}
				} else {
					return xavT2AirTokBody(alTail(forms), bnm, alWrap((si + 1)), acc, ccnt, f64v1, nil, map[any]any{}, us1)
				}
			} else {
				tok := func() any {
					if (alEqual(op, "l.bitcast") && (n >= 3)) {
						return xavT2AirOpTok(nth(2, rhs), acc)
					} else if ((alEqual(op, "l.const.i64") || alEqual(op, "l.const") || alEqual(op, "l.const.f64")) &&
						(n >= 2) &&
						pairp(nth(1, rhs)) &&
						alEqual(xavAirId(alHead(nth(1, rhs))), "i") &&
						numberp(nth(1, nth(1, rhs)))) {
						return alCat("imm:", alStr(nth(1, nth(1, rhs))))
					} else if (alEqual(op, "h.const") &&
						(n >= 2) &&
						pairp(nth(1, rhs)) &&
						alEqual(xavAirId(alHead(nth(1, rhs))), "i") &&
						alTruthy(fixnump(nth(1, nth(1, rhs))))) {
						return alCat("imm:", alStr(alWrap(alShl(nth(1, nth(1, rhs)), 3))))
					} else if ((alEqual(op, "l.copy") ||
							alEqual(op, "h.refine") ||
							alEqual(op, "l.bits.f64") ||
							alEqual(op, "l.f64.bits")) &&
						(n >= 2)) {
						return xavT2AirOpTok(nth(1, rhs), acc)
					} else if ((alEqual(op, "l.fadd") ||
							alEqual(op, "l.fsub") ||
							alEqual(op, "l.fmul") ||
							alEqual(op, "l.fdiv") ||
							alEqual(op, "l.fmin") ||
							alEqual(op, "l.fmax")) &&
						(n >= 3)) {
						ta := xavT2AirOpTok(nth(1, rhs), acc)
						tb := xavT2AirOpTok(nth(2, rhs), acc)
						if (stringp(ta) && stringp(tb)) {
							return xavT2BinTok(alSub(op, 2, alLen(op)), ta, tb)
						} else {
							return nil
						}
					} else if (alEqual(op, "l.fneg") && (n >= 2)) {
						ta := xavT2AirOpTok(nth(1, rhs), acc)
						if stringp(ta) {
							return alCat("(fneg ", ta, ")")
						} else {
							return nil
						}
					} else if ((alEqual(op, "l.fsqrt") ||
							alEqual(op, "l.ffloor") ||
							alEqual(op, "l.fceil") ||
							alEqual(op, "l.ftrunc")) &&
						(n >= 2)) {
						ta := xavT2AirOpTok(nth(1, rhs), acc)
						tag := func() any {
							if alEqual(op, "l.fsqrt") {
								return "(fsqrt "
							} else if alEqual(op, "l.ffloor") {
								return "(ffloor "
							} else if alEqual(op, "l.fceil") {
								return "(fceil "
							} else {
								return "(ftrunc "
							}
						}()
						if stringp(ta) {
							return alCat(tag, ta, ")")
						} else {
							return nil
						}
					} else if ((alEqual(op, "l.cvt.f64.i64") || alEqual(op, "l.i64.to.f64")) && (n >= 2)) {
						ta := xavT2AirOpTok(nth(1, rhs), acc)
						if stringp(ta) {
							return alCat("(i2f ", ta, ")")
						} else {
							return nil
						}
					} else if alEqual(op, "l.clo.self") {
						return "clo:self"
					} else if (alEqual(op, "h.f64.unbox") && (n >= 2)) {
						ta := xavT2AirOpTok(nth(1, rhs), acc)
						if stringp(ta) {
							return alCat("(load ", ta, " 3)")
						} else {
							return nil
						}
					} else if (alEqual(op, "call.rt") && (n >= 3) && alEqual(xavT2AirCallName(nth(1, rhs)), "rt_f64_unbox")) {
						ta := xavT2AirOpTok(nth(2, rhs), acc)
						if stringp(ta) {
							return alCat("(load ", ta, " 3)")
						} else {
							return nil
						}
					} else if (alEqual(op, "l.load") &&
						(n >= 4) &&
						pairp(nth(3, rhs)) &&
						alEqual(xavAirId(alHead(nth(3, rhs))), "i") &&
						alTruthy(fixnump(nth(1, nth(3, rhs))))) {
						ta := xavT2AirOpTok(nth(2, rhs), acc)
						if (stringp(ta) &&
							(alTruthy(hclean) || alTruthy(xavT2AirF64UnboxLoadP(rhs, f64v1)) || alHas(pc, ta))) {
							return alCat("(load ", ta, " ", alStr(nth(1, nth(3, rhs))), ")")
						} else {
							return nil
						}
					} else if ((alEqual(op, "l.cvt.f64.f32") || alEqual(op, "l.f32.to.f64")) && (n >= 2)) {
						ta := xavT2AirOpTok(nth(1, rhs), acc)
						if stringp(ta) {
							return alCat("(f32tof64 ", ta, ")")
						} else {
							return nil
						}
					} else {
						return nil
					}
				}()
				return xavT2AirTokBody(
					alTail(forms),
					bnm,
					alWrap((si + 1)),
					func() any { if stringp(tok) { return alPut(acc, vid, tok) }; return acc }(),
					ccnt,
					f64v1,
					hc1,
					pc1,
					us,
				)
			}
		}
	}
}

// Parse `(rodata (LBL BITS) ...)` rows into a `lbl -> str(bits)` map.
// local
func xavT2ParseRodataRows(rows any, acc any) any {
	if (!pairp(rows)) {
		return acc
	} else {
		r := alHead(rows)
		return xavT2ParseRodataRows(
			alTail(rows),
			func() any { if (pairp(r) && (xavListLen(r) == 2) && stringp(nth(0, r)) && numberp(nth(1, r))) { return alPut(acc, nth(0, r), alStr(nth(1, r))) }; return acc }(),
		)
	}
}

// Extract optional `lbl -> str(bits)` rodata constant pool map from `(ev 1 ... (rodata ...) ...)`.
// local
func xavT2RodataMap(ev any) any {
	ro := xavT2FindEvSec(ev, "rodata")
	if pairp(ro) {
		return xavT2ParseRodataRows(alTail(ro), map[any]any{})
	} else {
		return map[any]any{}
	}
}

// True when observed MIR token `tok` exactly equals expected AIR-L token `exp-tok` (fail-closed, no wildcards).
// local
func xavT2TokMatchP(tok any, expTok string) bool {
	return (stringp(tok) && alEqual(tok, expTok))
}

// Invalidate every register in `[0, nreg)` whose bit is set in `mask` to fresh token `tok` under prefix `pfx`.
// local
func xavT2InvalMask(mask int64, r int64, nreg int64, pfx string, tok string, tmap any) any {
	if ((mask == 0) || (r >= nreg)) {
		return tmap
	} else if (!((mask & 1) == 0)) {
		return xavT2InvalMask(
			alShr(mask, 1),
			alWrap((r + 1)),
			nreg,
			pfx,
			tok,
			alPut(tmap, alCat(pfx, alStr(r)), tok),
		)
	} else {
		return xavT2InvalMask(alShr(mask, 1), alWrap((r + 1)), nreg, pfx, tok, tmap)
	}
}

// True when x86-64 MIR opcode `op` writes neither GPRs nor XMMs (stores, branches, compares, fences, nops).
// local
func xavT2X64NowriteOpP(op any) bool {
	return (alTruthy(fixnump(op)) &&
		alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 0, 3, 5, 6, 7, 8, 9, 10, 13, 17, 18, 20, 21, 22, 28, 39, 41, 43, 45, 46, 47, 48, 49, 50, 51, 59, 60, 71, 75, 91, 96, 98, 105, 107, 115, 122, 128, 136, 142, 144, 150, 151, 178, 186, 188, 190, 191, 211, 248, 267:
				return true
			default:
				return nil
			}
		}()))
}

// Fallback x86-64 token invalidation using exact `xav-amir-rw-masks` (fails closed on unknown opcodes by invalidating
// both `g:dst` and `f:dst`).
// local
func xavT2StepTokX64Default(ins any, idx int64, tmap any) any {
	_, wm, _, xw := xavAmirRwMasks(ins)
	tok := alCat("inst:", alStr(idx))
	if ((!(wm == 0)) || (!(xw == 0))) {
		return xavT2InvalMask(xw, 0, 16, "f:", tok, xavT2InvalMask(wm, 0, 16, "g:", tok, tmap))
	} else if ((!alTruthy(xavT2X64NowriteOpP(alHead(ins)))) &&
		(xavListLen(ins) >= 2) &&
		alTruthy(fixnump(nth(1, ins)))) {
		d := alStr(nth(1, ins))
		return alPut(alPut(tmap, alCat("g:", d), tok), alCat("f:", d), tok)
	} else {
		return tmap
	}
}

// Resolve x86-64 base register `base` (`5`=rbp, `4`=rsp via `"sp"`, or `g:base` `"fp:D"`) to its fp-relative offset,
// or `nil` when unknown.
// local
func xavT2X64BaseFpOff(base int64, tmap any) any {
	if (base == 5) {
		return 0
	} else if (base == 4) {
		if alHas(tmap, "sp") {
			return xavT2ParseFpOff(alGet(tmap, "sp"))
		} else {
			return nil
		}
	} else {
		bk := alCat("g:", alStr(base))
		if alHas(tmap, bk) {
			return xavT2ParseFpOff(alGet(tmap, bk))
		} else {
			return nil
		}
	}
}

// True when `tok` provably names a heap/rodata object disjoint from the current stack frame (`param:*`, `call:*`,
// `rtcall:*`, `(load ...)`, `rodata:*`, or `clo:self`).
// local
func xavT2HeapBaseTokP(tok any) bool {
	return (stringp(tok) &&
		(alTruthy(xavStrStartsWithP(tok, "param:")) ||
			alTruthy(xavStrStartsWithP(tok, "call:")) ||
			alTruthy(xavStrStartsWithP(tok, "rtcall:")) ||
			alTruthy(xavStrStartsWithP(tok, "(load ")) ||
			alTruthy(xavStrStartsWithP(tok, "(phi ")) ||
			alTruthy(xavStrStartsWithP(tok, "rodata:")) ||
			alEqual(tok, "clo:self")))
}

// True when `tok` is a fresh in-function runtime `rtcall:rt_alloc*#k` box-initialization base token.
// local
func xavT2FreshAllocTokP(tok any) bool {
	return (stringp(tok) && alTruthy(xavStrStartsWithP(tok, "rtcall:rt_alloc")))
}

// Parse `"tc:off:DISP"` token into integer `DISP`, or return `nil`.
// local
func xavT2ParseTcOff(tok any) any {
	if (stringp(tok) && (alLen(tok) > 7) && alTruthy(stringEqAt(tok, 0, "tc:off:"))) {
		return alInt(alSub(tok, 7, alLen(tok)))
	} else {
		return nil
	}
}

// Parse `"imm:N"` token into bounded fixnum `N` (`|N| <= 1<<30`) for pointer arithmetic, or return `nil`.
// local
func xavT2ParseImmFx(tok any) any {
	if (stringp(tok) && (alLen(tok) > 4) && alTruthy(stringEqAt(tok, 0, "imm:"))) {
		v := alInt(alSub(tok, 4, alLen(tok)))
		if (alTruthy(fixnump(v)) && (v >= -1073741824) && (v <= 1073741824)) {
			return v
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Advance a TC catch-stack (`"tc:catch"`) or TC offset (`"tc:off:D"`) token by `delta`, promoting offsets `>= 8704`
// into `"tc:catch"`, or return `nil`.
// local
func xavT2TcAdd(tok any, delta int64) any {
	if (alEqual(tok, "tc:catch") && (delta >= 0)) {
		return "tc:catch"
	} else {
		d := xavT2ParseTcOff(tok)
		if (!alTruthy(fixnump(d))) {
			return nil
		} else {
			no := alWrap((d + delta))
			if (no >= 8704) {
				return "tc:catch"
			} else if (no >= 0) {
				return alCat("tc:off:", alStr(no))
			} else {
				return nil
			}
		}
	}
}

// Step x86-64 `add`/`sub reg, imm` (`11`/`12`): track `rsp` fp-offset, carry `fp:D±imm` on frame-derived GPRs,
// advance `tc:off:D`/`tc:catch`, and drop frame spills on `rbp` writes.
// local
func xavT2X64StepAddsub(op int64, dst int64, imm int64, idx int64, tmap any) any {
	delta := func() any { if (op == 12) { return alWrap((0 - imm)) }; return imm }()
	if (dst == 4) {
		so := func() any { if alHas(tmap, "sp") { return xavT2ParseFpOff(alGet(tmap, "sp")) }; return nil }()
		if alTruthy(fixnump(so)) {
			return alPut(tmap, "sp", alCat("fp:", alStr(alWrap((so + delta)))))
		} else {
			return tmap
		}
	} else if (dst == 5) {
		return xavT2DropAllMem(mapKeys(tmap), alDel(alPut(tmap, "g:5", alCat("inst:", alStr(idx))), "sp"))
	} else {
		dk := alCat("g:", alStr(dst))
		cur := alMapGetOr(tmap, dk, nil)
		boff := xavT2ParseFpOff(cur)
		tc1 := xavT2TcAdd(cur, delta)
		if alTruthy(fixnump(boff)) {
			return alPut(tmap, dk, alCat("fp:", alStr(alWrap((boff + delta)))))
		} else if stringp(tc1) {
			return alPut(tmap, dk, tc1)
		} else {
			return alPut(tmap, dk, alCat("inst:", alStr(idx)))
		}
	}
}

// Step x86-64 memory store `ins` classified by `xav-amir-mem-info`: preserve `m:*` ONLY on proven frame offsets
// (invalidating overlaps & recording 8-byte `mov`/`movsd`), proven TC catch-stack slots (`"tc:catch"`), or provably
// heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/SIB/non-heap base drops ALL `m:*` & `hclean`.
// local
func xavT2StepStoreX64(ins any, idx int64, mkind int64, base int64, disp int64, width int64, tmap any) any {
	op := alHead(ins)
	boff := func() any { if (mkind == 7) { return nil }; return xavT2X64BaseFpOff(base, tmap) }()
	bt := func() any { if (mkind == 7) { return nil }; return alMapGetOr(tmap, alCat("g:", alStr(base)), nil) }()
	t1 := func() any {
		if alEqual(bt, "tc:catch") {
			return xavT2DropAllTc(mapKeys(tmap), tmap)
		} else if alTruthy(fixnump(boff)) {
			lo := alWrap((boff + disp))
			hi := alWrap((lo + func() any { if (width > 0) { return width }; return 8 }()))
			td := xavT2DropMemOverlap(mapKeys(tmap), lo, hi, tmap)
			if (alEqual(op, 3) && (width == 8) && (xavListLen(ins) >= 4) && alTruthy(fixnump(nth(3, ins)))) {
				sk := alCat("g:", alStr(nth(3, ins)))
				return alPut(td, alCat("m:", alStr(lo)), func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
			} else if (alEqual(op, 96) && (width == 8) && (xavListLen(ins) >= 4) && alTruthy(fixnump(nth(3, ins)))) {
				sk := alCat("f:", alStr(nth(3, ins)))
				return alPut(td, alCat("m:", alStr(lo)), func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
			} else if (alEqual(op, 142) &&
				(width == 8) &&
				(xavListLen(ins) >= 4) &&
				alTruthy(fixnump(nth(3, ins))) &&
				(nth(3, ins) >= -2147483648) &&
				(nth(3, ins) <= 2147483647)) {
				return alPut(td, alCat("m:", alStr(lo)), alCat("imm:", alStr(nth(3, ins))))
			} else {
				return td
			}
		} else if ((!(mkind == 7)) && ((base == 4) || (base == 5))) {
			return xavT2DropAllMem(mapKeys(tmap), tmap)
		} else if ((!(mkind == 7)) && alTruthy(xavT2HeapBaseTokP(bt))) {
			t0 := xavT2DropHclean(tmap)
			ov := ((width <= 0) || ((disp < 11) && (3 < alWrap((disp + width)))))
			if (alTruthy(ov) && (!alTruthy(xavT2FreshAllocTokP(bt)))) {
				return alDel(t0, "f64clean")
			} else {
				return t0
			}
		} else {
			return xavT2DropAllMem(mapKeys(tmap), alDel(xavT2DropHclean(tmap), "f64clean"))
		}
	}()
	if (mkind == 4) {
		return xavT2StepTokX64Default(ins, idx, t1)
	} else {
		return t1
	}
}

// Advance value-token map `tmap` across one x86-64 MIR instruction `ins` at `idx` using exact opcode semantics from
// `xa_irv_mir.aln` / `xa_irv_dataflow.aln`, rodata map `rmap`, proven frame `pro-sp`, and `lbl-to-air`.
// local
func xavT2StepTokX64(ins any, idx int64, rmap any, proSp any, lblToAir any, tmap any) any {
	if (!pairp(ins)) {
		return tmap
	} else {
		op := alHead(ins)
		if alEqual(op, 0) {
			return tmap
		} else if (alEqual(op, 9) || alEqual(op, 59)) {
			tgt := func() any { if (alEqual(op, 9) && pairp(alTail(ins)) && stringp(nth(1, ins))) { return nth(1, ins) }; return nil }()
			return xavT2StepCallTok("x64", tgt, lblToAir, idx, tmap)
		} else if ((alEqual(op, 71) || alEqual(op, 150)) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins)))) {
			return xavT2DropTcOverlap(mapKeys(tmap), nth(1, ins), alWrap((nth(1, ins) + 8)), tmap)
		} else if alEqual(ins, []any{1, 5, 4}) {
			return alPut(alPut(tmap, "sp", "fp:0"), "g:5", "fp:0")
		} else if (alEqual(op, 1) &&
			(xavListLen(ins) >= 3) &&
			alEqual(nth(1, ins), 4) &&
			alTruthy(fixnump(nth(2, ins)))) {
			boff := xavT2X64BaseFpOff(nth(2, ins), tmap)
			if alTruthy(fixnump(boff)) {
				return alPut(tmap, "sp", alCat("fp:", alStr(boff)))
			} else {
				return alDel(tmap, "sp")
			}
		} else if (alEqual(op, 1) && (xavListLen(ins) >= 3) && alEqual(nth(1, ins), 5)) {
			return xavT2DropAllMem(mapKeys(tmap), alDel(alPut(tmap, "g:5", alCat("inst:", alStr(idx))), "sp"))
		} else if ((alEqual(op, 12) || alEqual(op, 11)) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			return xavT2X64StepAddsub(op, nth(1, ins), nth(2, ins), idx, tmap)
		} else if (alEqual(op, 18) || alEqual(op, 20)) {
			so := func() any { if alHas(tmap, "sp") { return xavT2ParseFpOff(alGet(tmap, "sp")) }; return nil }()
			if alTruthy(fixnump(so)) {
				ns := alWrap((so - 8))
				return alPut(xavT2DropMemOverlap(mapKeys(tmap), ns, so, tmap), "sp", alCat("fp:", alStr(ns)))
			} else {
				return xavT2DropAllMem(mapKeys(tmap), tmap)
			}
		} else if (alEqual(op, 19) && (xavListLen(ins) >= 2) && alTruthy(fixnump(nth(1, ins)))) {
			dst := nth(1, ins)
			so := func() any { if alHas(tmap, "sp") { return xavT2ParseFpOff(alGet(tmap, "sp")) }; return nil }()
			t1 := func() any {
				if (dst == 5) {
					return xavT2DropAllMem(mapKeys(tmap), alDel(tmap, "sp"))
				} else if alTruthy(fixnump(so)) {
					return alPut(tmap, "sp", alCat("fp:", alStr(alWrap((so + 8)))))
				} else {
					return tmap
				}
			}()
			return alPut(t1, alCat("g:", alStr(dst)), alCat("inst:", alStr(idx)))
		} else if (alEqual(op, 54) || alEqual(op, 55) || alEqual(op, 243) || alEqual(op, 244)) {
			return xavT2StepTokX64Default(
				ins,
				idx,
				xavT2DropAllMem(mapKeys(tmap), alDel(xavT2DropHclean(tmap), "f64clean")),
			)
		} else if (alEqual(op, 4) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			numberp(nth(2, ins))) {
			return alPut(tmap, alCat("g:", alStr(nth(1, ins))), alCat("imm:", alStr(nth(2, ins))))
		} else if ((alEqual(op, 24) || alEqual(op, 27) || alEqual(op, 163)) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alEqual(nth(1, ins), nth(2, ins))) {
			return alPut(tmap, alCat("g:", alStr(nth(1, ins))), "imm:0")
		} else if (alEqual(op, 168) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alEqual(nth(1, ins), nth(2, ins))) {
			return alPut(tmap, alCat("f:", alStr(nth(1, ins))), "imm:0")
		} else if (alEqual(op, 113) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alEqual(nth(2, ins), nth(3, ins))) {
			return alPut(tmap, alCat("f:", alStr(nth(1, ins))), "imm:0")
		} else if (alEqual(op, 180) && (xavListLen(ins) >= 3) && alTruthy(fixnump(nth(1, ins)))) {
			lbl := xavT2LblStr(nth(2, ins))
			return alPut(tmap, alCat("f:", alStr(nth(1, ins))), func() any { if alHas(rmap, lbl) { return alCat("imm:", alGet(rmap, lbl)) }; return alCat("rodata:", lbl) }())
		} else if (alEqual(op, 14) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			boff := xavT2X64BaseFpOff(nth(2, ins), tmap)
			tc1 := xavT2TcAdd(alMapGetOr(tmap, alCat("g:", alStr(nth(2, ins))), nil), nth(3, ins))
			return alPut(tmap, alCat("g:", alStr(nth(1, ins))), func() any {
				if alTruthy(fixnump(boff)) {
					return alCat("fp:", alStr(alWrap((boff + nth(3, ins)))))
				} else if stringp(tc1) {
					return tc1
				} else {
					return alCat("inst:", alStr(idx))
				}
			}())
		} else if (alEqual(op, 1) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			sr := nth(2, ins)
			dk := alCat("g:", alStr(nth(1, ins)))
			if (sr == 5) {
				return alPut(tmap, dk, "fp:0")
			} else if (sr == 4) {
				return alPut(tmap, dk, func() any { if alHas(tmap, "sp") { return alGet(tmap, "sp") }; return alCat("inst:", alStr(idx)) }())
			} else {
				sk := alCat("g:", alStr(sr))
				return alPut(tmap, dk, func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
			}
		} else if ((alEqual(op, 94) || alEqual(op, 152)) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			sk := alCat("f:", alStr(nth(2, ins)))
			dk := alCat("f:", alStr(nth(1, ins)))
			return alPut(tmap, dk, func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
		} else if (alTruthy(fixnump(op)) &&
			(((op >= 86) && (op <= 89)) || (op == 184) || (op == 185)) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			dk := alCat("f:", alStr(nth(1, ins)))
			sk := alCat("f:", alStr(nth(2, ins)))
			ta := func() any { if alHas(tmap, dk) { return alGet(tmap, dk) }; return nil }()
			tb := func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return nil }()
			bop := func() any {
				if (op == 86) {
					return "fadd"
				} else if (op == 87) {
					return "fsub"
				} else if (op == 88) {
					return "fmul"
				} else if (op == 89) {
					return "fdiv"
				} else if (op == 184) {
					return "fmin"
				} else {
					return "fmax"
				}
			}()
			return alPut(tmap, dk, func() any { if (stringp(ta) && stringp(tb)) { return xavT2BinTok(bop, ta, tb) }; return alCat("inst:", alStr(idx)) }())
		} else if ((alEqual(op, 90) ||
				(alEqual(op, 262) &&
					(xavListLen(ins) >= 4) &&
					alTruthy(fixnump(nth(3, ins))) &&
					(nth(3, ins) >= 9) &&
					(nth(3, ins) <= 11))) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			dk := alCat("f:", alStr(nth(1, ins)))
			sk := alCat("f:", alStr(nth(2, ins)))
			ta := func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return nil }()
			tag := func() any {
				if alEqual(op, 90) {
					return "(fsqrt "
				} else if (nth(3, ins) == 9) {
					return "(ffloor "
				} else if (nth(3, ins) == 10) {
					return "(fceil "
				} else {
					return "(ftrunc "
				}
			}()
			return alPut(tmap, dk, func() any { if stringp(ta) { return alCat(tag, ta, ")") }; return alCat("inst:", alStr(idx)) }())
		} else if ((alEqual(op, 92) || alEqual(op, 116)) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			dk := alCat("f:", alStr(nth(1, ins)))
			sk := alCat(func() any { if alEqual(op, 92) { return "g:" }; return "f:" }(), alStr(nth(2, ins)))
			ta := func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return nil }()
			tag := func() any { if alEqual(op, 92) { return "(i2f " }; return "(f32tof64 " }()
			return alPut(tmap, dk, func() any { if stringp(ta) { return alCat(tag, ta, ")") }; return alCat("inst:", alStr(idx)) }())
		} else if ((alEqual(op, 79) || alEqual(op, 259)) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			sk := alCat("g:", alStr(nth(2, ins)))
			dk := alCat("f:", alStr(nth(1, ins)))
			return alPut(tmap, dk, func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
		} else if ((alEqual(op, 80) || alEqual(op, 260)) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			sk := alCat("f:", alStr(nth(2, ins)))
			dk := alCat("g:", alStr(nth(1, ins)))
			return alPut(tmap, dk, func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
		} else if (alEqual(op, 70) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			off := nth(2, ins)
			tk := alCat("tc:", alStr(nth(2, ins)))
			dk := alCat("g:", alStr(nth(1, ins)))
			return alPut(tmap, dk, func() any {
				if alHas(tmap, tk) {
					return alGet(tmap, tk)
				} else if (off == 208) {
					return "tc:catch"
				} else if (off == 0) {
					return "tc:off:0"
				} else {
					return alCat("inst:", alStr(idx))
				}
			}())
		} else if ((alEqual(op, 2) || alEqual(op, 95)) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			boff := xavT2X64BaseFpOff(nth(2, ins), tmap)
			bk := alCat("g:", alStr(nth(2, ins)))
			bt := func() any { if alHas(tmap, bk) { return alGet(tmap, bk) }; return nil }()
			dk := alCat(func() any { if alEqual(op, 95) { return "f:" }; return "g:" }(), alStr(nth(1, ins)))
			if alTruthy(fixnump(boff)) {
				mk := alCat("m:", alStr(alWrap((boff + nth(3, ins)))))
				return alPut(tmap, dk, func() any { if alHas(tmap, mk) { return alGet(tmap, mk) }; return alCat("inst:", alStr(idx)) }())
			} else if (alTruthy(xavT2HeapBaseTokP(bt)) &&
				(alHas(tmap, "hclean") ||
					((nth(3, ins) == 3) && alHas(tmap, "f64clean")) ||
					alHas(tmap, alCat("pc:", bt)))) {
				return alPut(tmap, dk, alCat("(load ", bt, " ", alStr(nth(3, ins)), ")"))
			} else {
				return alPut(tmap, dk, alCat("inst:", alStr(idx)))
			}
		} else {
			mkind, base, disp, width := xavAmirMemInfo(ins)
			if ((mkind == 3) || (mkind == 4) || (mkind == 5) || (mkind == 7)) {
				return xavT2StepStoreX64(ins, idx, mkind, base, disp, width, tmap)
			} else {
				return xavT2StepTokX64Default(ins, idx, tmap)
			}
		}
	}
}

// Power-of-two multiplier for AArch64 16-bit lane shift `sh` (`0..3` or `0/16/32/48`), or `0` if invalid.
// local
func xavT2U16Mult(sh int64) any {
	if (sh == 0) {
		return 1
	} else if ((sh == 1) || (sh == 16)) {
		return 65536
	} else if ((sh == 2) || (sh == 32)) {
		return 4294967296
	} else if ((sh == 3) || (sh == 48)) {
		return 281474976710656
	} else {
		return 0
	}
}

// Shift unsigned 16-bit immediate `imm` left by `sh` (AArch64 hw `0..3` or bit-shift `0/16/32/48`) as full 64-bit integer.
// local
func xavT2U16Shift(imm int64, sh int64) any {
	return ((imm & 65535) * xavT2U16Mult(sh))
}

// Replace the 16-bit lane at shift `sh` of unsigned 64-bit integer `ov` with `(imm & 0xffff)` (AArch64 `movk`).
// local
func xavT2U16Insert(ov any, imm int64, sh int64) any {
	m := xavT2U16Mult(sh)
	if alEqual(m, 0) {
		return nil
	} else {
		oldLane := alMod(alDiv(ov, m), 65536)
		return ((ov - (oldLane * m)) + ((imm & 65535) * m))
	}
}

// Format unsigned 64-bit integer `u` as signed two's-complement decimal string matching AIR-L `(i N)`.
// local
func xavT2U64Sstr(u any) string {
	return alStr(func() any { if (u >= alBigInt("9223372036854775808")) { return (u - alBigInt("18446744073709551616")) }; return u }())
}

// True when AArch64 MIR opcode `op` writes no GPR/FP destination register (stores, branches, compares, barriers).
// local
func xavT2A64NowriteOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("str-x"), alSym("str-d"), alSym("stur-x"), alSym("stur-d"), alSym("str-w"), alSym("str-h"), alSym("str-b"), alSym("str-q"), alSym("stur-q"), alSym("stp-off"), alSym("stp-d-off"), alSym("stp-pre"), alSym("stp-q-off"), alSym("cmp-r"), alSym("cmp-i"), alSym("cmn-i"), alSym("tst-i"), alSym("tst-r"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("b"), alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"), alSym("ret"), alSym("br"), alSym("nop"), alSym("dmb"), alSym("dsb"), alSym("isb"), alSym("svc"):
		return true
	default:
		return nil
	}
}

// Fallback AArch64 token invalidation: uses exact `xav-a64-fp-dest-mask` for all FP/SIMD ops (including `fsqrt-d`)
// and invalidates `g:dst` for GPR-writing ops.
// local
func xavT2StepTokA64Default(ins any, idx int64, tmap any) any {
	fm := xavA64FpDestMask(ins)
	tok := alCat("inst:", alStr(idx))
	if (!(fm == 0)) {
		return xavT2InvalMask(fm, 0, 32, "f:", tok, tmap)
	} else if ((!alTruthy(xavT2A64NowriteOpP(alHead(ins)))) &&
		(xavListLen(ins) >= 2) &&
		alTruthy(fixnump(nth(1, ins)))) {
		return alPut(tmap, alCat("g:", alStr(nth(1, ins))), tok)
	} else {
		return tmap
	}
}

// Classify AArch64 fixed-offset store byte span `[lo, hi)` relative to `base`, returning `(values is-store base lo hi)`.
// local
func xavT2A64StoreSpan(ins []any) (bool, int64, int64, int64) {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stur-x"), alSym("str-x"), alSym("stur-d"), alSym("str-d"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 8))
	case alSym("stur-w"), alSym("str-w"), alSym("stur-s"), alSym("str-s"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 4))
	case alSym("stur-h"), alSym("str-h"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 2))
	case alSym("stur-b"), alSym("str-b"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 1))
	case alSym("stur-q"), alSym("str-q"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 16))
	case alSym("stp-off"), alSym("stp-d-off"), alSym("stp-pre"):
		o := alWrap((8 * xavI4(ins)))
		return true, xavI3(ins), o, alWrap((o + 16))
	case alSym("stp-q-off"):
		o := alWrap((16 * xavI4(ins)))
		return true, xavI3(ins), o, alWrap((o + 32))
	default:
		return nil, -1, 0, 0
	}
}

// True when AArch64 instruction `ins` is a register-indexed or atomic store (unknown byte offset -> drop all `m:*`).
// local
func xavT2A64DynStoreP(ins []any) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return true
	default:
		return nil
	}
}

// Resolve AArch64 base register `base` (`29`=x29, `31`=sp via `"sp"`, `28`=TC `'tc`, or `g:base` `"fp:D"`).
// local
func xavT2A64BaseFpOff(base int64, tmap any) any {
	if (base == 29) {
		return 0
	} else if (base == 28) {
		return alSym("tc")
	} else if (base == 31) {
		if alHas(tmap, "sp") {
			return xavT2ParseFpOff(alGet(tmap, "sp"))
		} else {
			return nil
		}
	} else {
		bk := alCat("g:", alStr(base))
		if alHas(tmap, bk) {
			return xavT2ParseFpOff(alGet(tmap, bk))
		} else {
			return nil
		}
	}
}

// Look up AArch64 stored source value token (`fp-p` for `dN`, else `xN` with `31` = `xzr` -> `"imm:0"`).
// local
func xavT2A64SrcTok(r int64, fpP bool, idx int64, tmap any) string {
	if ((!alTruthy(fpP)) && (r == 31)) {
		return "imm:0"
	} else {
		sk := alCat(func() any { if alTruthy(fpP) { return "f:" }; return "g:" }(), alStr(r))
		if alHas(tmap, sk) {
			return alNarrow[string](alGet(tmap, sk))
		} else {
			return alCat("inst:", alStr(idx))
		}
	}
}

// Step AArch64 fixed-offset store `ins` spanning `[lo, hi)` relative to `base`: preserve `m:*` ONLY on `x28` TC
// stores, proven TC catch-stack slots (`"tc:catch"`), proven frame offsets (invalidating overlaps & recording 8-byte
// `str`/`stur`/`stp`), or provably heap bases (`xav-t2-heap-base-tok-p`, clearing `"hclean"`); any unknown/non-heap
// base drops ALL `m:*` & `hclean`.
// local
func xavT2StepStoreA64(ins any, idx int64, base int64, lo int64, hi int64, tmap any) any {
	op := alHead(ins)
	boff := xavT2A64BaseFpOff(base, tmap)
	bt := alMapGetOr(tmap, alCat("g:", alStr(base)), nil)
	if alEq(boff, alSym("tc")) {
		return xavT2DropTcOverlap(mapKeys(tmap), lo, hi, tmap)
	} else if alEqual(bt, "tc:catch") {
		return xavT2DropAllTc(mapKeys(tmap), tmap)
	} else if alTruthy(fixnump(boff)) {
		elo := alWrap((boff + lo))
		ehi := alWrap((boff + hi))
		td := xavT2DropMemOverlap(mapKeys(tmap), elo, ehi, tmap)
		if ((alEq(op, alSym("str-x")) ||
				alEq(op, alSym("str-d")) ||
				alEq(op, alSym("stur-x")) ||
				alEq(op, alSym("stur-d"))) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins)))) {
			return alPut(td, alCat("m:", alStr(elo)), xavT2A64SrcTok(nth(1, ins), (alEq(op, alSym("str-d")) || alEq(op, alSym("stur-d"))), idx, tmap))
		} else if ((alEq(op, alSym("stp-off")) || alEq(op, alSym("stp-d-off"))) &&
			(xavListLen(ins) >= 5) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			fpP := alEq(op, alSym("stp-d-off"))
			t1 := alPut(td, alCat("m:", alStr(elo)), xavT2A64SrcTok(nth(1, ins), fpP, idx, tmap))
			return alPut(t1, alCat("m:", alStr(alWrap((elo + 8)))), xavT2A64SrcTok(nth(2, ins), fpP, idx, tmap))
		} else if (alEq(op, alSym("stp-pre")) && (base == 31)) {
			return alPut(td, "sp", alCat("fp:", alStr(elo)))
		} else {
			return td
		}
	} else if ((base == 29) || (base == 31)) {
		return xavT2DropAllMem(mapKeys(tmap), tmap)
	} else if ((!(base == 28)) && alTruthy(xavT2HeapBaseTokP(bt))) {
		t0 := xavT2DropHclean(tmap)
		if ((lo < 11) && (3 < hi) && (!alTruthy(xavT2FreshAllocTokP(bt)))) {
			return alDel(t0, "f64clean")
		} else {
			return t0
		}
	} else {
		return xavT2DropAllMem(mapKeys(tmap), alDel(xavT2DropHclean(tmap), "f64clean"))
	}
}

// Step AArch64 `sub-i`/`add-i`/`add-i12`: propagate `fp:D±imm` (including `sp` updates) and exact TC catch-stack
// offsets (`tc:off:D` -> `tc:catch` at `>= 8704`).
// local
func xavT2A64StepAddsubI(op any, dst int64, src int64, imm int64, idx int64, tmap any) any {
	delta := func() any { if alEq(op, alSym("sub-i")) { return alWrap((0 - imm)) }; return imm }()
	boff := xavT2A64BaseFpOff(src, tmap)
	if (dst == 29) {
		return xavT2DropAllMem(mapKeys(tmap), alDel(alPut(tmap, "g:29", alCat("inst:", alStr(idx))), "sp"))
	} else if alTruthy(fixnump(boff)) {
		tok := alCat("fp:", alStr(alWrap((boff + delta))))
		if (dst == 31) {
			return alPut(tmap, "sp", tok)
		} else {
			return alPut(tmap, alCat("g:", alStr(dst)), tok)
		}
	} else if alEq(boff, alSym("tc")) {
		tc1 := xavT2TcAdd("tc:off:0", delta)
		return alPut(tmap, alCat("g:", alStr(dst)), func() any { if stringp(tc1) { return tc1 }; return alCat("inst:", alStr(idx)) }())
	} else {
		tc1 := xavT2TcAdd(alMapGetOr(tmap, alCat("g:", alStr(src)), nil), delta)
		return alPut(tmap, alCat("g:", alStr(dst)), func() any { if stringp(tc1) { return tc1 }; return alCat("inst:", alStr(idx)) }())
	}
}

// Step AArch64 `add-r`/`sub-r`: carry `fp:D±K` forward when one operand is `fp:D` and the offset is `imm:K`.
// local
func xavT2A64StepAddsubR(op any, dst int64, s1 int64, s2 int64, idx int64, tmap any) any {
	if (dst == 29) {
		return xavT2DropAllMem(mapKeys(tmap), alDel(alPut(tmap, "g:29", alCat("inst:", alStr(idx))), "sp"))
	} else if (dst == 31) {
		return tmap
	} else {
		b1 := func() any { if (s1 == 31) { return nil }; return xavT2A64BaseFpOff(s1, tmap) }()
		k2 := xavT2ParseImmFx(func() any { if (s2 == 31) { return "imm:0" }; return alMapGetOr(tmap, alCat("g:", alStr(s2)), nil) }())
		b2 := func() any { if (alEq(op, alSym("add-r")) && (!(s2 == 31))) { return xavT2A64BaseFpOff(s2, tmap) }; return nil }()
		k1 := func() any { if alEq(op, alSym("add-r")) { return xavT2ParseImmFx(func() any { if (s1 == 31) { return "imm:0" }; return alMapGetOr(tmap, alCat("g:", alStr(s1)), nil) }()) }; return nil }()
		dk := alCat("g:", alStr(dst))
		if (alTruthy(fixnump(b1)) && alTruthy(fixnump(k2))) {
			return alPut(tmap, dk, alCat("fp:", alStr(func() any { if alEq(op, alSym("sub-r")) { return alWrap((b1 - k2)) }; return alWrap((b1 + k2)) }())))
		} else if (alTruthy(fixnump(b2)) && alTruthy(fixnump(k1))) {
			return alPut(tmap, dk, alCat("fp:", alStr(alWrap((b2 + k1)))))
		} else {
			return alPut(tmap, dk, alCat("inst:", alStr(idx)))
		}
	}
}

// Advance value-token map `tmap` across one AArch64 MIR instruction `ins` at `idx` using rodata map `rmap`, proven
// frame `pro-sp`, and `lbl-to-air`.
// local
func xavT2StepTokA64(ins any, idx int64, rmap any, proSp any, lblToAir any, tmap any) any {
	if (!pairp(ins)) {
		return tmap
	} else {
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return tmap
		} else if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
			tgt := func() any { if (alEq(op, alSym("bl")) && pairp(alTail(ins)) && stringp(nth(1, ins))) { return nth(1, ins) }; return nil }()
			return xavT2StepCallTok("a64", tgt, lblToAir, idx, tmap)
		} else if alEqual(ins, []any{alSym("mov-rr"), 29, 31}) {
			return alPut(alPut(tmap, "sp", "fp:0"), "g:29", "fp:0")
		} else if alEqual(ins, []any{alSym("mov-rr"), 31, 29}) {
			return alPut(tmap, "sp", "fp:0")
		} else if (alEq(op, alSym("fmov-di")) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			return alPut(tmap, alCat("f:", alStr(nth(1, ins))), alCat("imm:", xavT2A64FmovImm8Str(nth(2, ins))))
		} else if (alEq(op, alSym("v-movi0")) && (xavListLen(ins) >= 2) && alTruthy(fixnump(nth(1, ins)))) {
			return alPut(tmap, alCat("f:", alStr(nth(1, ins))), "imm:0")
		} else if (alEq(op, alSym("movz")) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			return alPut(tmap, alCat("g:", alStr(nth(1, ins))), alCat("imm:", xavT2U64Sstr(xavT2U16Shift(nth(2, ins), nth(3, ins)))))
		} else if (alEq(op, alSym("movn")) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			return alPut(tmap, alCat("g:", alStr(nth(1, ins))), alCat("imm:", xavT2U64Sstr((alBigInt("18446744073709551615") - xavT2U16Shift(nth(2, ins), nth(3, ins))))))
		} else if (alEq(op, alSym("movk")) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			dk := alCat("g:", alStr(nth(1, ins)))
			old := func() any { if alHas(tmap, dk) { return alGet(tmap, dk) }; return nil }()
			if (stringp(old) && (alLen(old) > 4) && alTruthy(stringEqAt(old, 0, "imm:"))) {
				ov0 := alInt(alSub(old, 4, alLen(old)))
				ov := func() any { if (ov0 < 0) { return (ov0 + alBigInt("18446744073709551616")) }; return ov0 }()
				nv := xavT2U16Insert(ov, nth(2, ins), nth(3, ins))
				return alPut(tmap, dk, func() any { if (nv == nil) { return alCat("inst:", alStr(idx)) }; return alCat("imm:", xavT2U64Sstr(nv)) }())
			} else {
				return alPut(tmap, dk, alCat("inst:", alStr(idx)))
			}
		} else if ((alEq(op, alSym("adrp")) || alEq(op, alSym("adr-lbl"))) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins)))) {
			return alPut(tmap, alCat("g:", alStr(nth(1, ins))), alCat("rodata:", xavT2LblStr(nth(2, ins))))
		} else if (alEq(op, alSym("add-lo12")) && (xavListLen(ins) >= 4) && alTruthy(fixnump(nth(1, ins)))) {
			return alPut(tmap, alCat("g:", alStr(nth(1, ins))), alCat("rodata:", xavT2LblStr(nth(3, ins))))
		} else if (alEq(op, alSym("mov-rr")) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			sr := nth(2, ins)
			dk := alCat("g:", alStr(nth(1, ins)))
			if (sr == 29) {
				return alPut(tmap, dk, "fp:0")
			} else if (sr == 31) {
				return alPut(tmap, dk, alMapGetOr(tmap, "sp", alCat("inst:", alStr(idx))))
			} else {
				sk := alCat("g:", alStr(sr))
				return alPut(tmap, dk, func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
			}
		} else if ((alEq(op, alSym("fmov-dd")) || alEq(op, alSym("v-mov"))) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			sk := alCat("f:", alStr(nth(2, ins)))
			dk := alCat("f:", alStr(nth(1, ins)))
			return alPut(tmap, dk, func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
		} else if (alEq(op, alSym("fmov-dx")) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			dk := alCat("f:", alStr(nth(1, ins)))
			sk := alCat("g:", alStr(nth(2, ins)))
			return alPut(tmap, dk, func() any {
				if (nth(2, ins) == 31) {
					return "imm:0"
				} else if alHas(tmap, sk) {
					return alGet(tmap, sk)
				} else {
					return alCat("inst:", alStr(idx))
				}
			}())
		} else if (alEq(op, alSym("fmov-xd")) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			sk := alCat("f:", alStr(nth(2, ins)))
			dk := alCat("g:", alStr(nth(1, ins)))
			return alPut(tmap, dk, func() any { if alHas(tmap, sk) { return alGet(tmap, sk) }; return alCat("inst:", alStr(idx)) }())
		} else if ((alEq(op, alSym("fadd-d")) ||
				alEq(op, alSym("fsub-d")) ||
				alEq(op, alSym("fmul-d")) ||
				alEq(op, alSym("fdiv-d")) ||
				alEq(op, alSym("fmin-d")) ||
				alEq(op, alSym("fmax-d"))) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			dk := alCat("f:", alStr(nth(1, ins)))
			ta := func() any { if alHas(tmap, alCat("f:", alStr(nth(2, ins)))) { return alGet(tmap, alCat("f:", alStr(nth(2, ins)))) }; return nil }()
			tb := func() any { if alHas(tmap, alCat("f:", alStr(nth(3, ins)))) { return alGet(tmap, alCat("f:", alStr(nth(3, ins)))) }; return nil }()
			bop := func() any {
				if alEq(op, alSym("fadd-d")) {
					return "fadd"
				} else if alEq(op, alSym("fsub-d")) {
					return "fsub"
				} else if alEq(op, alSym("fmul-d")) {
					return "fmul"
				} else if alEq(op, alSym("fdiv-d")) {
					return "fdiv"
				} else if alEq(op, alSym("fmin-d")) {
					return "fmin"
				} else {
					return "fmax"
				}
			}()
			return alPut(tmap, dk, func() any { if (stringp(ta) && stringp(tb)) { return xavT2BinTok(bop, ta, tb) }; return alCat("inst:", alStr(idx)) }())
		} else if ((alEq(op, alSym("fneg-d")) ||
				alEq(op, alSym("fsqrt-d")) ||
				alEq(op, alSym("frintm-d")) ||
				alEq(op, alSym("frintp-d")) ||
				alEq(op, alSym("frintz-d")) ||
				alEq(op, alSym("fcvt-ds")) ||
				alEq(op, alSym("scvtf-dx"))) &&
			(xavListLen(ins) >= 3) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins)))) {
			dk := alCat("f:", alStr(nth(1, ins)))
			sk := alCat(func() any { if alEq(op, alSym("scvtf-dx")) { return "g:" }; return "f:" }(), alStr(nth(2, ins)))
			ta := func() any {
				if (alEq(op, alSym("scvtf-dx")) && (nth(2, ins) == 31)) {
					return "imm:0"
				} else if alHas(tmap, sk) {
					return alGet(tmap, sk)
				} else {
					return nil
				}
			}()
			tag := func() any {
				if alEq(op, alSym("fneg-d")) {
					return "(fneg "
				} else if alEq(op, alSym("fsqrt-d")) {
					return "(fsqrt "
				} else if alEq(op, alSym("frintm-d")) {
					return "(ffloor "
				} else if alEq(op, alSym("frintp-d")) {
					return "(fceil "
				} else if alEq(op, alSym("frintz-d")) {
					return "(ftrunc "
				} else if alEq(op, alSym("scvtf-dx")) {
					return "(i2f "
				} else {
					return "(f32tof64 "
				}
			}()
			return alPut(tmap, dk, func() any { if stringp(ta) { return alCat(tag, ta, ")") }; return alCat("inst:", alStr(idx)) }())
		} else if ((alEq(op, alSym("sub-i")) || alEq(op, alSym("add-i")) || alEq(op, alSym("add-i12"))) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			imm := func() any { if alEq(op, alSym("add-i12")) { return alWrap(alShl(nth(3, ins), 12)) }; return nth(3, ins) }()
			return xavT2A64StepAddsubI(op, nth(1, ins), nth(2, ins), imm, idx, tmap)
		} else if ((alEq(op, alSym("add-r")) || alEq(op, alSym("sub-r"))) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			return xavT2A64StepAddsubR(op, nth(1, ins), nth(2, ins), nth(3, ins), idx, tmap)
		} else if ((alEq(op, alSym("ldr-x")) ||
				alEq(op, alSym("ldr-d")) ||
				alEq(op, alSym("ldur-x")) ||
				alEq(op, alSym("ldur-d"))) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			boff := xavT2A64BaseFpOff(nth(2, ins), tmap)
			bk := alCat("g:", alStr(nth(2, ins)))
			bt := func() any { if alHas(tmap, bk) { return alGet(tmap, bk) }; return nil }()
			dk := alCat(func() any { if (alEq(op, alSym("ldr-d")) || alEq(op, alSym("ldur-d"))) { return "f:" }; return "g:" }(), alStr(nth(1, ins)))
			if alTruthy(fixnump(boff)) {
				mk := alCat("m:", alStr(alWrap((boff + nth(3, ins)))))
				return alPut(tmap, dk, func() any { if alHas(tmap, mk) { return alGet(tmap, mk) }; return alCat("inst:", alStr(idx)) }())
			} else if (alEq(boff, alSym("tc")) && (alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x")))) {
				off := nth(3, ins)
				tk := alCat("tc:", alStr(nth(3, ins)))
				return alPut(tmap, dk, func() any {
					if alHas(tmap, tk) {
						return alGet(tmap, tk)
					} else if (off == 208) {
						return "tc:catch"
					} else {
						return alCat("inst:", alStr(idx))
					}
				}())
			} else if ((nth(3, ins) == 0) && stringp(bt) && (alLen(bt) > 7) && alTruthy(stringEqAt(bt, 0, "rodata:"))) {
				lbl := alSub(bt, 7, alLen(bt))
				return alPut(tmap, dk, func() any { if alHas(rmap, lbl) { return alCat("imm:", alGet(rmap, lbl)) }; return bt }())
			} else if (alTruthy(xavT2HeapBaseTokP(bt)) &&
				(alHas(tmap, "hclean") ||
					((nth(3, ins) == 3) && alHas(tmap, "f64clean")) ||
					alHas(tmap, alCat("pc:", bt)))) {
				return alPut(tmap, dk, alCat("(load ", bt, " ", alStr(nth(3, ins)), ")"))
			} else {
				return alPut(tmap, dk, alCat("inst:", alStr(idx)))
			}
		} else if ((alEq(op, alSym("ldp-off")) || alEq(op, alSym("ldp-d-off"))) &&
			(xavListLen(ins) >= 5) &&
			alTruthy(fixnump(nth(3, ins))) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(4, ins)))) {
			boff := xavT2A64BaseFpOff(nth(3, ins), tmap)
			pfx := func() any { if alEq(op, alSym("ldp-d-off")) { return "f:" }; return "g:" }()
			if alTruthy(fixnump(boff)) {
				d0 := alWrap((boff + alWrap((nth(4, ins) * 8))))
				m1 := alCat("m:", alStr(d0))
				m2 := alCat("m:", alStr(alWrap((d0 + 8))))
				t1 := alPut(tmap, alCat(pfx, alStr(nth(1, ins))), func() any { if alHas(tmap, m1) { return alGet(tmap, m1) }; return alCat("inst:", alStr(idx)) }())
				return alPut(t1, alCat(pfx, alStr(nth(2, ins))), func() any { if alHas(tmap, m2) { return alGet(tmap, m2) }; return alCat("inst:", alStr(idx)) }())
			} else {
				return alPut(alPut(tmap, alCat(pfx, alStr(nth(1, ins))), alCat("inst:", alStr(idx))), alCat(pfx, alStr(nth(2, ins))), alCat("inst:", alStr(idx)))
			}
		} else if alTruthy(xavT2A64DynStoreP(ins)) {
			b := func() any { if (xavListLen(ins) >= 3) { return nth(2, ins) }; return -1 }()
			bt := func() any { if alTruthy(fixnump(b)) { return alMapGetOr(tmap, alCat("g:", alStr(b)), nil) }; return nil }()
			t1 := func() any {
				if (alTruthy(fixnump(b)) &&
					(!(b == 29)) &&
					(!(b == 31)) &&
					(!(b == 28)) &&
					alTruthy(xavT2HeapBaseTokP(bt))) {
					return alDel(xavT2DropHclean(tmap), "f64clean")
				} else {
					return xavT2DropAllMem(mapKeys(tmap), alDel(xavT2DropHclean(tmap), "f64clean"))
				}
			}()
			return xavT2StepTokA64Default(ins, idx, t1)
		} else {
			isSt, base, lo, hi := xavT2A64StoreSpan(ins)
			if alTruthy(isSt) {
				return xavT2StepStoreA64(ins, idx, base, lo, hi, tmap)
			} else {
				return xavT2StepTokA64Default(ins, idx, tmap)
			}
		}
	}
}

// True when token map key `k` is a per-callee call ordinal (`"cc:C"` or `"rcc:T"`).
// local
func xavT2CcKeyP(k any) bool {
	return (stringp(k) &&
		(((alLen(k) >= 3) && alTruthy(stringEqAt(k, 0, "cc:"))) ||
			((alLen(k) >= 4) && alTruthy(stringEqAt(k, 0, "rcc:")))))
}

// Poison any `"cc:C"` key present in `m2` that is absent from `m1`.
// local
func xavT2TmapMeetCc2(ks any, m1 any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		return xavT2TmapMeetCc2(
			alTail(ks),
			m1,
			func() any { if (alTruthy(xavT2CcKeyP(k)) && (!(alHas(m1, k)))) { return alPut(acc, k, "?") }; return acc }(),
		)
	}
}

// Meet two token maps `m1` and `m2`: keep equal `(k . v)`, join 2-way `(phi A B)` base tokens on value keys (minting
// `"pc:<phi>"` when neither side carried `phi` dirty), join `"us:*"` single-site call maps, and poison `"cc:C"` to `"?"`.
// local
func xavT2TmapMeet(ks any, m1 any, m2 any, acc any) any {
	if (!pairp(ks)) {
		return xavT2TmapMeetUs2(mapKeys(m2), m1, m2, xavT2TmapMeetCc2(mapKeys(m2), m1, acc))
	} else {
		k := alHead(ks)
		return xavT2TmapMeet(
			alTail(ks),
			m1,
			m2,
			func() any {
				if (alHas(m2, k) && alEqual(alGet(m1, k), alGet(m2, k))) {
					return alPut(acc, k, alGet(m1, k))
				} else if alTruthy(xavT2UsKeyP(k)) {
					return alPut(acc, k, func() any { if alHas(m2, k) { return "!" }; return alGet(m1, k) }())
				} else if (alHas(m2, k) && alTruthy(xavT2ValKeyP(k))) {
					j := xavT2PhiMeet(alGet(m1, k), alGet(m2, k))
					if stringp(j) {
						a1 := alPut(acc, k, j)
						if (alTruthy(xavStrStartsWithP(j, "(phi ")) && alTruthy(xavT2PhiCanMintP(m1, m2, j))) {
							return alPut(a1, alCat("pc:", j), "1")
						} else {
							return a1
						}
					} else {
						return acc
					}
				} else if alTruthy(xavT2CcKeyP(k)) {
					return alPut(acc, k, "?")
				} else {
					return acc
				}
			}(),
		)
	}
}

// True when token maps `m1` and `m2` have identical keys and equal values.
// local
func xavT2TmapEqP(ks any, m1 any, m2 any) bool {
	if (!pairp(ks)) {
		return true
	} else if (alHas(m2, alHead(ks)) && alEqual(alGet(m1, alHead(ks)), alGet(m2, alHead(ks)))) {
		return xavT2TmapEqP(alTail(ks), m1, m2)
	} else {
		return nil
	}
}

// True when AArch64 opcode `op` terminates a basic block.
// local
func xavT2A64TermP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("b"), alSym("br"), alSym("ret"), alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// Build `(bmap l2b)` for an AArch64 instruction vector `imap[0..n)`.
// local
func xavT2A64IndexLoop(imap any, idx int64, n int64, curS int64, nb int64, prevTerm bool, blksRev any, l2b any) (any, any) {
	if (idx >= n) {
		b2 := func() any { if (idx > curS) { return alCons(alCons(curS, idx), blksRev) }; return blksRev }()
		return xavT2ListToVec(reverse(b2)), l2b
	} else {
		ins := alVecRef(imap, idx)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		isLbl := alEq(op, alSym("lbl"))
		split := alAnd((idx > curS), func() any { return alOr(isLbl, func() any { return prevTerm }) })
		blks1 := func() any { if alTruthy(split) { return alCons(alCons(curS, idx), blksRev) }; return blksRev }()
		ns := func() any { if alTruthy(split) { return idx }; return curS }()
		nb1 := func() any { if alTruthy(split) { return alWrap((nb + 1)) }; return nb }()
		l2b1 := func() any { if (alTruthy(isLbl) && pairp(alTail(ins))) { return alPut(l2b, xavLblKey(nth(1, ins)), nb1) }; return l2b }()
		return xavT2A64IndexLoop(imap, alWrap((idx + 1)), n, ns, nb1, xavT2A64TermP(op), blks1, l2b1)
	}
}

// Build `tbl-lbl -> target-lbls` map from AArch64 jump-table metadata `jtbls`.
// local
func xavT2A64JtblMap(jtbls any, acc any) any {
	if (!pairp(jtbls)) {
		return acc
	} else {
		jt := alHead(jtbls)
		return xavT2A64JtblMap(
			alTail(jtbls),
			func() any { if (pairp(jt) && stringp(alHead(jt))) { return alPut(acc, alHead(jt), alTail(jt)) }; return acc }(),
		)
	}
}

// Scan AArch64 block `[i, e)` backwards for a jump-table label reference in `jtbl-m`, returning its slot list or nil.
// local
func xavT2A64FindJtbl(imap any, s int64, i int64, jtblM any) any {
	if (i < s) {
		return nil
	} else {
		ins := alVecRef(imap, i)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		lbl := func() any {
			if ((alEq(op, alSym("adrp")) || alEq(op, alSym("adr-lbl"))) && (xavListLen(ins) >= 3)) {
				return xavAirId(nth(2, ins))
			} else if (alEq(op, alSym("add-lo12")) && (xavListLen(ins) >= 4)) {
				return xavAirId(nth(3, ins))
			} else {
				return nil
			}
		}()
		if (stringp(lbl) && alHas(jtblM, lbl)) {
			return alGet(jtblM, lbl)
		} else {
			return xavT2A64FindJtbl(imap, s, alWrap((i - 1)), jtblM)
		}
	}
}

// Resolve AArch64 jump-table label list `slots` into intra-function block IDs via `l2b`.
// local
func xavT2A64JtblSuccs(slots any, l2b any, acc any) any {
	if (!pairp(slots)) {
		return acc
	} else {
		tk := xavLblKey(alHead(slots))
		return xavT2A64JtblSuccs(
			alTail(slots),
			l2b,
			func() any { if alHas(l2b, tk) { return alCons(alGet(l2b, tk), acc) }; return acc }(),
		)
	}
}

// Compute intra-function CFG successor block IDs for AArch64 block `b` in `[0, nb)`.
// local
func xavT2A64BlkSuccs(b int64, nb int64, bmap any, imap any, l2b any, jtblM any) any {
	rng := alAt(bmap, b)
	s := alHead(rng)
	e := alTail(rng)
	ins0 := alVecRef(imap, alWrap((e - 1)))
	op0 := func() any { if pairp(ins0) { return alHead(ins0) }; return nil }()
	fall := func() any { if (alWrap((b + 1)) < nb) { return []any{alWrap((b + 1))} }; return nil }()
	__xar_case_k := op0
	switch __xar_case_k {
	case alSym("ret"), alSym("brk"):
		return nil
	case alSym("b"):
		tk := func() any { if pairp(alTail(ins0)) { return xavLblKey(nth(1, ins0)) }; return nil }()
		if ((!(tk == nil)) && alHas(l2b, tk)) {
			return []any{alGet(l2b, tk)}
		} else {
			return nil
		}
	case alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"):
		tgt := func() any {
			if ((alEq(op0, alSym("tbz")) || alEq(op0, alSym("tbnz"))) && (xavListLen(ins0) >= 4)) {
				return nth(3, ins0)
			} else if (xavListLen(ins0) >= 3) {
				return nth(2, ins0)
			} else {
				return nil
			}
		}()
		tk := func() any { if (tgt == nil) { return nil }; return xavLblKey(tgt) }()
		if ((!(tk == nil)) && alHas(l2b, tk)) {
			return alCons(alGet(l2b, tk), fall)
		} else {
			return fall
		}
	case alSym("br"):
		if (alLen(jtblM) > 0) {
			slots := xavT2A64FindJtbl(imap, s, alWrap((e - 2)), jtblM)
			if pairp(slots) {
				return xavT2A64JtblSuccs(slots, l2b, nil)
			} else {
				return nil
			}
		} else {
			return nil
		}
	default:
		return fall
	}
}

// Return target local block ID when `ins` takes the address of a local label (`(15 dst lbl)` on x64,
// `(adr-lbl dst lbl)` / `(adr-lbl-add dst lbl ...)` on AArch64), or `-1` otherwise.
// local
func xavT2InstAddrBlk(arch string, ins any, l2b any) int64 {
	if (!(pairp(ins) && (xavListLen(ins) >= 3))) {
		return -1
	} else if alEqual(arch, "a64") {
		if (alEq(alHead(ins), alSym("adr-lbl")) || alEq(alHead(ins), alSym("adr-lbl-add"))) {
			k := xavLblKey(nth(2, ins))
			if alHas(l2b, k) {
				return alNarrow[int64](alGet(l2b, k))
			} else {
				return -1
			}
		} else {
			return -1
		}
	} else if alEqual(alHead(ins), 15) {
		k := xavLblKey(nth(2, ins))
		if alHas(l2b, k) {
			return alNarrow[int64](alGet(l2b, k))
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// True when `ins` is a direct or indirect call instruction on `arch`.
// local
func xavT2InstCallP(arch string, ins any) bool {
	return (pairp(ins) &&
		alTruthy(func() any { if alEqual(arch, "a64") { return (alEq(alHead(ins), alSym("bl")) || alEq(alHead(ins), alSym("blr"))) }; return (alEqual(alHead(ins), 9) || alEqual(alHead(ins), 59)) }()))
}

// Append `(hb ct outer-act)` catch-unwind edges for every active handler block `hb` in `hks`.
// local
func xavT2PushCatchEdges(hks any, ct any, act1 any, acc any) any {
	if (!pairp(hks)) {
		return acc
	} else {
		hb := alHead(hks)
		return xavT2PushCatchEdges(alTail(hks), ct, act1, alCons([]any{hb, ct, alDel(act1, hb)}, acc))
	}
}

// Union keys of `m1` into `m2`.
// local
func xavT2SetUnion(ks any, m1 any, m2 any) any {
	if (!pairp(ks)) {
		return m2
	} else {
		k := alHead(ks)
		return xavT2SetUnion(
			alTail(ks),
			m1,
			func() any { if alHas(m2, k) { return m2 }; return alPut(m2, k, true) }(),
		)
	}
}

// Step value tokens through one basic block `[i, end)`, tracking active catch handlers `act`, collecting catch-unwind
// edges `cedges`, and optionally recording pre-instruction snapshots for `want-idxs`.
// local
func xavT2StepBlk(arch string, imap any, i int64, end int64, l2b any, cdefs any, rmap any, proSp any, lblToAir any, wantIdxs any, snapP bool, tmap any, snaps any, act any, cedges any) (any, any, any, any) {
	if (i >= end) {
		return tmap, snaps, act, cedges
	} else {
		snaps1 := func() any { if (alTruthy(snapP) && alHas(wantIdxs, i)) { return alPut(snaps, i, tmap) }; return snaps }()
		ins := alVecRef(imap, i)
		hb := func() any { if alTruthy(snapP) { return -1 }; return xavT2InstAddrBlk(arch, ins, l2b) }()
		act1 := func() any { if (hb >= 0) { return alPut(act, hb, true) }; return act }()
		cedges1 := func() any {
			if alTruthy(snapP) {
				return cedges
			} else if (hb >= 0) {
				return alCons([]any{hb, xavT2CatchKeepTokens(mapKeys(tmap), tmap, map[any]any{}), alDel(act1, hb)}, cedges)
			} else if ((alLen(act1) > 0) && alTruthy(xavT2InstCallP(arch, ins))) {
				return xavT2PushCatchEdges(
					mapKeys(act1),
					xavT2CatchKeepTokens(mapKeys(tmap), tmap, map[any]any{}),
					act1,
					cedges,
				)
			} else {
				return cedges
			}
		}()
		t1 := func() any {
			if alHas(cdefs, i) {
				return xavT2ApplyCdefs(arch, ins, alGet(cdefs, i), tmap)
			} else if alEqual(arch, "a64") {
				return xavT2StepTokA64(ins, i, rmap, proSp, lblToAir, tmap)
			} else {
				return xavT2StepTokX64(ins, i, rmap, proSp, lblToAir, tmap)
			}
		}()
		return xavT2StepBlk(
			arch,
			imap,
			alWrap((i + 1)),
			end,
			l2b,
			cdefs,
			rmap,
			proSp,
			lblToAir,
			wantIdxs,
			snapP,
			t1,
			snaps1,
			act1,
			cedges1,
		)
	}
}

// Propagate exit token map `out-t` and active handler set `out-act` to every CFG successor in `succs`, returning
// `(values in-m act-m wl)`.
// local
func xavT2TokMeetSuccs(succs any, outT any, outAct any, inM any, actM any, wl any) (any, any, any) {
	if (!pairp(succs)) {
		return inM, actM, wl
	} else {
		s := alHead(succs)
		oldA := alMapGetOr(actM, s, map[any]any{})
		newA := func() any { if (alLen(outAct) == 0) { return oldA }; return xavT2SetUnion(mapKeys(outAct), outAct, oldA) }()
		aChg := (!(alLen(newA) == alLen(oldA)))
		actM1 := func() any { if alTruthy(aChg) { return alPut(actM, s, newA) }; return actM }()
		if (!(alHas(inM, s))) {
			return xavT2TokMeetSuccs(alTail(succs), outT, outAct, alPut(inM, s, outT), actM1, alCons(s, wl))
		} else {
			old := alGet(inM, s)
			j := xavT2TmapMeet(mapKeys(old), old, outT, map[any]any{})
			tChg := (!((alLen(j) == alLen(old)) && alTruthy(xavT2TmapEqP(mapKeys(j), j, old))))
			if (alTruthy(tChg) || alTruthy(aChg)) {
				return xavT2TokMeetSuccs(
					alTail(succs),
					outT,
					outAct,
					func() any { if alTruthy(tChg) { return alPut(inM, s, j) }; return inM }(),
					actM1,
					alCons(s, wl),
				)
			} else {
				return xavT2TokMeetSuccs(alTail(succs), outT, outAct, inM, actM1, wl)
			}
		}
	}
}

// Propagate catch-unwind `(hb ct outer-act)` edges into `in-m` / `act-m` / `wl`, returning `(values in-m act-m wl)`.
// local
func xavT2TokMeetCedges(cedges any, inM any, actM any, wl any) (any, any, any) {
	if (!pairp(cedges)) {
		return inM, actM, wl
	} else {
		ce := alHead(cedges)
		inM1, actM1, wl1 := xavT2TokMeetSuccs([]any{nth(0, ce)}, nth(1, ce), nth(2, ce), inM, actM, wl)
		return xavT2TokMeetCedges(alTail(cedges), inM1, actM1, wl1)
	}
}

// CFG worklist solver computing converged block-entry token maps `in-m` for x86-64 or AArch64 (including catch edges).
// local
func xavT2TokWl(arch string, wl any, inM any, actM any, nb int64, bmap any, imap any, llist any, l2b any, fnName string, hasJtbl bool, jmap any, cdefs any, rmap any, proSp any, lblToAir any, fuel int64) (bool, string, map[any]any) {
	if (wl == nil) {
		return true, "OK", inM
	} else if (fuel <= 0) {
		return nil, alCat(fnName, ": Tier-2 token CFG dataflow exceeded step budget"), inM
	} else {
		b := alHead(wl)
		br := alAt(bmap, b)
		t0 := alGet(inM, b)
		a0 := alMapGetOr(actM, b, map[any]any{})
		outT, _, outA, cedges := xavT2StepBlk(
	arch,
	imap,
	alHead(br),
	alTail(br),
	l2b,
	cdefs,
	rmap,
	proSp,
	lblToAir,
	nil,
	nil,
	t0,
	nil,
	a0,
	nil,
)
		inMc, actMc, wlc := xavT2TokMeetCedges(cedges, inM, actM, alTail(wl))
		if alEqual(arch, "a64") {
			succs := xavT2A64BlkSuccs(b, nb, bmap, imap, l2b, jmap)
			inM1, actM1, wl1 := xavT2TokMeetSuccs(succs, outT, outA, inMc, actMc, wlc)
			return xavT2TokWl(
				arch,
				wl1,
				inM1,
				actM1,
				nb,
				bmap,
				imap,
				llist,
				l2b,
				fnName,
				hasJtbl,
				jmap,
				cdefs,
				rmap,
				proSp,
				lblToAir,
				alWrap((fuel - 1)),
			)
		} else {
			succs, _, err, _ := xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap)
			if (!(err == nil)) {
				return nil, alCat(fnName, ": Tier-2 token CFG error: ", err), inM
			} else {
				inM1, actM1, wl1 := xavT2TokMeetSuccs(succs, outT, outA, inMc, actMc, wlc)
				return xavT2TokWl(
					arch,
					wl1,
					inM1,
					actM1,
					nb,
					bmap,
					imap,
					llist,
					l2b,
					fnName,
					hasJtbl,
					jmap,
					cdefs,
					rmap,
					proSp,
					lblToAir,
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// Snapshot pre-instruction token maps for every index in `want-idxs` from converged block-entry maps `in-m`.
// local
func xavT2SnapBlocks(arch string, b int64, nb int64, bmap any, imap any, l2b any, inM any, cdefs any, rmap any, proSp any, lblToAir any, wantIdxs any, snaps any) any {
	if (b >= nb) {
		return snaps
	} else if (!(alHas(inM, b))) {
		return xavT2SnapBlocks(
			arch,
			alWrap((b + 1)),
			nb,
			bmap,
			imap,
			l2b,
			inM,
			cdefs,
			rmap,
			proSp,
			lblToAir,
			wantIdxs,
			snaps,
		)
	} else {
		br := alAt(bmap, b)
		_, snaps1, _, _ := xavT2StepBlk(
	arch,
	imap,
	alHead(br),
	alTail(br),
	l2b,
	cdefs,
	rmap,
	proSp,
	lblToAir,
	wantIdxs,
	true,
	alGet(inM, b),
	snaps,
	map[any]any{},
	nil,
)
		return xavT2SnapBlocks(
			arch,
			alWrap((b + 1)),
			nb,
			bmap,
			imap,
			l2b,
			inM,
			cdefs,
			rmap,
			proSp,
			lblToAir,
			wantIdxs,
			snaps1,
		)
	}
}

// Run CFG worklist value-token dataflow over `fent`/`imap` and snapshot converged store-time token maps for `want-idxs`.
// local
func xavT2RunTokensCfg(arch string, fnName string, fent any, imap any, cdefs any, rmap any, proSp any, lblToAir any, wantIdxs any, tmap0 any) (bool, string, map[any]any) {
	n := alLen(imap)
	if (n <= 0) {
		return true, "OK", map[any]any{}
	} else if alEqual(arch, "a64") {
		bmap, l2b := xavT2A64IndexLoop(imap, 0, n, 0, 0, nil, nil, map[any]any{})
		nb := alLen(bmap)
		jtbls := func() any { if (xavListLen(fent) >= 6) { return nth(5, fent) }; return nil }()
		jmap := xavT2A64JtblMap(jtbls, map[any]any{})
		ok, msg, inM := xavT2TokWl(
	"a64",
	[]any{0},
	alPut(map[any]any{}, 0, tmap0),
	map[any]any{},
	nb,
	bmap,
	imap,
	nil,
	l2b,
	fnName,
	nil,
	jmap,
	cdefs,
	rmap,
	proSp,
	lblToAir,
	alWrap((128 + alWrap((nb * 32)))),
)
		if (!alTruthy(ok)) {
			return nil, msg, map[any]any{}
		} else {
			return true, "OK", xavT2SnapBlocks(
				"a64",
				0,
				nb,
				bmap,
				imap,
				l2b,
				inM,
				cdefs,
				rmap,
				proSp,
				lblToAir,
				wantIdxs,
				map[any]any{},
			)
		}
	} else {
		ix := xavIndexFn(nth(4, fent))
		bmap := nth(2, ix)
		nb := nth(3, ix)
		l2b := nth(4, ix)
		llist := nth(5, ix)
		hasJtbl := ((xavListLen(fent) >= 6) && pairp(nth(5, fent)))
		jmap := func() any {
			if alTruthy(hasJtbl) {
				jok, _, jm, _ := xavAmirBuildJtblMap(nth(5, fent), l2b, fnName, map[any]any{}, map[any]any{})
				if alTruthy(jok) {
					return jm
				} else {
					return map[any]any{}
				}
			} else {
				return map[any]any{}
			}
		}()
		ok, msg, inM := xavT2TokWl(
	"x64",
	[]any{0},
	alPut(map[any]any{}, 0, tmap0),
	map[any]any{},
	nb,
	bmap,
	imap,
	llist,
	l2b,
	fnName,
	hasJtbl,
	jmap,
	cdefs,
	rmap,
	proSp,
	lblToAir,
	alWrap((128 + alWrap((nb * 32)))),
)
		if (!alTruthy(ok)) {
			return nil, msg, map[any]any{}
		} else {
			return true, "OK", xavT2SnapBlocks(
				"x64",
				0,
				nb,
				bmap,
				imap,
				l2b,
				inM,
				cdefs,
				rmap,
				proSp,
				lblToAir,
				wantIdxs,
				map[any]any{},
			)
		}
	}
}

// Collect all store instruction indices from `(calls ...)` records into a set for token snapshotting.
// local
func xavT2CollectStoreIdxs(recs any, acc any) any {
	if (!pairp(recs)) {
		return acc
	} else {
		rec := alHead(recs)
		return xavT2CollectStoreIdxs(
			alTail(recs),
			func() any { if (pairp(rec) && (xavListLen(rec) >= 3)) { return xavT2CollectSlotIdxs(alTail(alTail(alTail(rec))), acc) }; return acc }(),
		)
	}
}

// Helper for xav-t2-collect-store-idxs over one call's slot list `(J AIR-VID MACH-IDX)`.
// local
func xavT2CollectSlotIdxs(slots any, acc any) any {
	if (!pairp(slots)) {
		return acc
	} else {
		s := alHead(slots)
		return xavT2CollectSlotIdxs(
			alTail(slots),
			func() any { if (pairp(s) && (xavListLen(s) == 3) && alTruthy(fixnump(nth(2, s)))) { return alPut(acc, nth(2, s), true) }; return acc }(),
		)
	}
}

// Verify one `(CALL-IDX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` record against `imap`, matched AIR call `ac`, and
// value-token snapshots `snaps`.
// local
func xavT2CheckOneCall(arch string, fnName string, rec any, ac any, imap any, n int64, outBytes int64, pset any, snaps any, usedC any, usedS any) (any, any, any, any) {
	if (!(pairp(rec) &&
		(xavListLen(rec) >= 3) &&
		alTruthy(fixnump(nth(0, rec))) &&
		alTruthy(fixnump(nth(2, rec))))) {
		return nil, alCat(fnName, ": malformed tier2-v1 call record"), usedC, usedS
	} else {
		cidx := nth(0, rec)
		clbl := xavAirId(nth(1, rec))
		mc := nth(2, rec)
		slots := alTail(alTail(alTail(rec)))
		cins := func() any { if ((cidx >= 0) && (cidx < n)) { return alVecRef(imap, cidx) }; return nil }()
		mirTgt := func() any {
			if (alEqual(arch, "a64") && pairp(cins) && alEq(alHead(cins), alSym("bl")) && pairp(alTail(cins))) {
				return xavAirId(nth(1, cins))
			} else if ((!(alEqual(arch, "a64"))) && pairp(cins) && alEqual(alHead(cins), 9) && pairp(alTail(cins))) {
				return xavAirId(nth(1, cins))
			} else {
				return nil
			}
		}()
		if ((cidx < 0) || (cidx >= n)) {
			return nil, alCat(fnName, ": tier2-v1 call index out of bounds"), usedC, usedS
		} else if alHas(usedC, cidx) {
			return nil, alCat(fnName, "@", alStr(cidx), ": duplicate tier2-v1 call record"), usedC, usedS
		} else if (mirTgt == nil) {
			return nil, alCat(fnName, "@", alStr(cidx), ": tier2-v1 call index is not a direct call"), usedC, usedS
		} else if (!(alEqual(clbl, mirTgt))) {
			return nil, alCat(fnName, "@", alStr(cidx), ": tier2-v1 callee '", clbl, "' disagrees with MIR target '", mirTgt, "'"), usedC, usedS
		} else if ((!(ac == nil)) && (!(mc == nth(1, ac)))) {
			return nil, alCat(fnName, "@", alStr(cidx), ": tier2-v1 M-CALL (", alStr(mc), ") disagrees with AIR-L layout (", alStr(nth(1, ac)), ")"), usedC, usedS
		} else if ((mc <= 0) || (alWrap((mc * 8)) > outBytes) || (!(xavListLen(slots) == mc))) {
			return nil, alCat(fnName, "@", alStr(cidx), ": tier2-v1 call slot count mismatch or exceeds OUT-BYTES"), usedC, usedS
		} else {
			ok, msg, usedS1 := xavT2CheckCallSlots(
	arch,
	fnName,
	slots,
	cidx,
	mc,
	func() any { if (ac == nil) { return nil }; return nth(2, ac) }(),
	imap,
	pset,
	snaps,
	map[any]any{},
	map[any]any{},
	usedS,
)
			return ok, msg, alPut(usedC, cidx, true), usedS1
		}
	}
}

// Verify every `(J AIR-VID MACH-IDX)` slot of a Tier-2 call record, including full AIR-VID value-token checks.
// local
func xavT2CheckCallSlots(arch string, fnName string, slots any, cidx int64, mc int64, svmap any, imap any, airToks any, snaps any, seen any, tokVids any, used any) (any, any, any) {
	if (!pairp(slots)) {
		return true, "OK", used
	} else {
		s := alHead(slots)
		if (!(pairp(s) &&
			(xavListLen(s) == 3) &&
			alTruthy(fixnump(nth(0, s))) &&
			alTruthy(fixnump(nth(2, s))))) {
			return nil, alCat(fnName, ": malformed tier2-v1 call slot entry (expected (J AIR-VID MACH-IDX))"), used
		} else {
			j := nth(0, s)
			vid := xavAirId(nth(1, s))
			sidx := nth(2, s)
			expVid := func() any { if ((!(svmap == nil)) && alHas(svmap, j)) { return alGet(svmap, j) }; return nil }()
			srcP := func() any { if ((sidx >= 0) && (sidx < cidx)) { return xavT2OutStoreSrc(arch, alVecRef(imap, sidx), j) }; return nil }()
			tmap := func() any { if alHas(snaps, sidx) { return alGet(snaps, sidx) }; return map[any]any{} }()
			sk := func() any { if (srcP == nil) { return "" }; return alCat(func() any { if alEqual(alHead(srcP), "fp") { return "f:" }; return "g:" }(), alStr(alTail(srcP))) }()
			tok := func() any { if ((alLen(sk) > 0) && alHas(tmap, sk)) { return alGet(tmap, sk) }; return nil }()
			expTok := func() any { if alHas(airToks, vid) { return alGet(airToks, vid) }; return nil }()
			if ((j < 0) || (j >= mc)) {
				return nil, alCat(fnName, ": tier2-v1 call slot index out of range: ", alStr(j)), used
			} else if alHas(seen, j) {
				return nil, alCat(fnName, ": duplicate Tier-2 store to out slot ", alStr(j)), used
			} else if (stringp(expVid) && (!(alEqual(vid, expVid)))) {
				return nil, alCat(fnName, "@", alStr(cidx), ": slot ", alStr(j), " AIR-VID '", vid, "' disagrees with AIR-L arg '", expVid, "'"), used
			} else if ((sidx < 0) || (sidx >= cidx)) {
				return nil, alCat(fnName, ": Tier-2 store not before its call"), used
			} else if (srcP == nil) {
				return nil, alCat(fnName, "@", alStr(sidx), ": instruction is not a Tier-2 store to [sp + 8*J]"), used
			} else if (!(alTruthy(xavT2NoBarP(arch, imap, alWrap((sidx + 1)), cidx)))) {
				return nil, alCat(fnName, "@", alStr(sidx), ": sp change or control transfer between Tier-2 store and call"), used
			} else if (!stringp(expTok)) {
				return nil, alCat(fnName, "@", alStr(sidx), ": Tier-2 out slot ", alStr(j), " has unmodeled AIR value '", vid, "'"), used
			} else if (!(alTruthy(xavT2TokMatchP(tok, expTok)))) {
				return nil, alCat(fnName, "@", alStr(sidx), ": Tier-2 out slot ", alStr(j), " stores token '", func() any { if stringp(tok) { return tok }; return "<undef>" }(), "', expected '", expTok, "' for '", vid, "'"), used
			} else {
				return xavT2CheckCallSlots(
					arch,
					fnName,
					alTail(slots),
					cidx,
					mc,
					svmap,
					imap,
					airToks,
					snaps,
					alPut(seen, j, true),
					tokVids,
					alPut(used, sidx, true),
				)
			}
		}
	}
}

// Verify all `(calls ...)` records against derived `air-calls` (1-to-1) and reject any stray `[sp + 8*J]` store.
// local
func xavT2CheckCalls(arch string, fnName string, cs any, airCalls any, outBytes int64, totBytes int64, imap any, pset any, snaps any) (any, any) {
	if (!(pairp(cs) && alEqual(xavAirId(alHead(cs)), "calls"))) {
		return nil, alCat(fnName, ": malformed tier2-v1 calls clause")
	} else {
		recs := alTail(cs)
		n := alLen(imap)
		expCnt := xavListLen(airCalls)
		if ((outBytes > 0) && (totBytes < outBytes)) {
			return nil, alCat(fnName, ": frame tot-bytes smaller than Tier-2 OUT-BYTES")
		} else if (!(xavListLen(recs) == expCnt)) {
			return nil, alCat(fnName, ": tier2-v1 calls count (", alStr(xavListLen(recs)), ") disagrees with derived AIR-L Tier-2 call count (", alStr(expCnt), ")")
		} else {
			ok, msg, _, used := xavT2CheckCallsLoop(
	arch,
	fnName,
	recs,
	airCalls,
	imap,
	n,
	outBytes,
	pset,
	snaps,
	map[any]any{},
	map[any]any{},
)
			if (!alTruthy(ok)) {
				return nil, msg
			} else {
				return xavT2CheckNoStrayOutStores(arch, fnName, imap, 0, n, outBytes, used)
			}
		}
	}
}

// Tail loop checking each `(calls ...)` record in `recs` paired with its derived AIR-L call spec `acs`.
// local
func xavT2CheckCallsLoop(arch string, fnName string, recs any, acs any, imap any, n int64, outBytes int64, pset any, snaps any, uc any, us any) (any, any, any, any) {
	if (!pairp(recs)) {
		return true, "OK", uc, us
	} else {
		ac := func() any { if pairp(acs) { return alHead(acs) }; return nil }()
		ok, msg, uc1, us1 := xavT2CheckOneCall(arch, fnName, alHead(recs), ac, imap, n, outBytes, pset, snaps, uc, us)
		if (!alTruthy(ok)) {
			return nil, msg, uc1, us1
		} else {
			return xavT2CheckCallsLoop(
				arch,
				fnName,
				alTail(recs),
				func() any { if pairp(acs) { return alTail(acs) }; return nil }(),
				imap,
				n,
				outBytes,
				pset,
				snaps,
				uc1,
				us1,
			)
		}
	}
}

// Reject any `[sp + disp]` overlapping `[0, out-bytes)` store at base `sp` depth not covered by `used` (ignoring
// AArch64 temporary `(sub-i 31 31 16) (str-x 16 31 0)` scratch spills).
// local
func xavT2CheckNoStrayOutStores(arch string, fnName string, imap any, i int64, n int64, outBytes int64, used any) any {
	if ((outBytes <= 0) || (i >= n)) {
		return alValues(true, "OK")
	} else if alHas(used, i) {
		return xavT2CheckNoStrayOutStores(arch, fnName, imap, alWrap((i + 1)), n, outBytes, used)
	} else {
		ins := alVecRef(imap, i)
		prev := func() any { if (i > 0) { return alVecRef(imap, alWrap((i - 1))) }; return nil }()
		a64TmpSpill := (alEqual(arch, "a64") &&
			alEqual(ins, []any{alSym("str-x"), 16, 31, 0}) &&
			alEqual(prev, []any{alSym("sub-i"), 31, 31, 16}))
		hit := func() any {
			if (alTruthy(a64TmpSpill) || (!pairp(ins))) {
				return nil
			} else if alEqual(arch, "a64") {
				isSt, base, lo, hi := xavT2A64StoreSpan(ins)
				return alAnd(isSt, func() any { return ((base == 31) && (lo < outBytes) && (hi > 0)) })
			} else {
				mk, base, disp, w := xavAmirMemInfo(ins)
				return (((mk == 3) || (mk == 4) || (mk == 5)) &&
					(base == 4) &&
					(disp < outBytes) &&
					(alWrap((disp + w)) > 0))
			}
		}()
		if alTruthy(hit) {
			return alValues(nil, alCat(fnName, "@", alStr(i), ": stray store into Tier-2 outgoing stack area"))
		} else {
			return xavT2CheckNoStrayOutStores(arch, fnName, imap, alWrap((i + 1)), n, outBytes, used)
		}
	}
}

// True when `imap` contains at least one call instruction (`bl`/`blr` on a64, op `9`/`59` on x64).
// local
func xavT2HasAnyCallP(arch string, imap any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(imap, i)
		if alTruthy(func() any { if alEqual(arch, "a64") { return (pairp(ins) && (alEq(alHead(ins), alSym("bl")) || alEq(alHead(ins), alSym("blr")))) }; return (pairp(ins) && (alEqual(alHead(ins), 9) || alEqual(alHead(ins), 59))) }()) {
			return true
		} else {
			return xavT2HasAnyCallP(arch, imap, alWrap((i + 1)), n)
		}
	}
}

// Reject any TC `mv-count` (216), `mv-roots` (232..263), non-zero `mv-marker` (224), or zero `mv-marker` clear in a
// call-free `raw-mv` function (where no dynamic MV call exists).
// local
func xavT2CheckRawMvNoTc(arch string, fnName string, imap any, i int64, n int64) any {
	hasCall := xavT2HasAnyCallP(arch, imap, 0, n)
	return xavT2CheckRawMvNoTcLoop(arch, fnName, imap, i, n, hasCall)
}

// Tail loop of xav-t2-check-raw-mv-no-tc.
// local
func xavT2CheckRawMvNoTcLoop(arch string, fnName string, imap any, i int64, n int64, hasCall bool) (any, any) {
	if (i >= n) {
		return true, "OK"
	} else {
		ins := alVecRef(imap, i)
		hit := func() any {
			if (!pairp(ins)) {
				return nil
			} else if alEqual(arch, "a64") {
				isSt, base, lo, hi := xavT2A64StoreSpan(ins)
				if (alTruthy(isSt) && (base == 28) && (lo < 264) && (hi > 216)) {
					return (!(alTruthy(hasCall) &&
						(alEq(alHead(ins), alSym("str-x")) || alEq(alHead(ins), alSym("stur-x"))) &&
						alEqual(nth(1, ins), 31) &&
						(lo == 224)))
				} else {
					return nil
				}
			} else if (alEqual(alHead(ins), 71) &&
				(xavListLen(ins) >= 3) &&
				alTruthy(fixnump(nth(1, ins))) &&
				(nth(1, ins) < 264) &&
				(alWrap((nth(1, ins) + 8)) > 216)) {
				off := nth(1, ins)
				reg := nth(2, ins)
				prev := func() any { if (i > 0) { return alVecRef(imap, alWrap((i - 1))) }; return nil }()
				zeroClr := alAnd(hasCall, func() any { return ((off == 224) && alEqual(prev, []any{163, reg, reg})) })
				return (!alTruthy(zeroClr))
			} else if (alEqual(alHead(ins), 150) &&
				(xavListLen(ins) >= 3) &&
				alTruthy(fixnump(nth(1, ins))) &&
				(nth(1, ins) < 264) &&
				(alWrap((nth(1, ins) + 8)) > 216)) {
				return (!(alTruthy(hasCall) && (nth(1, ins) == 224) && alEqual(nth(2, ins), 0)))
			} else {
				return nil
			}
		}()
		if alTruthy(hit) {
			return nil, alCat(fnName, "@", alStr(i), ": raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)")
		} else {
			return xavT2CheckRawMvNoTcLoop(arch, fnName, imap, alWrap((i + 1)), n, hasCall)
		}
	}
}

// True when AIR-L function `afn` requires Tier-2 or `raw-mv` evidence.
// local
func xavT2AirFnNeedsEvP(arch string, afn any) bool {
	if (afn == nil) {
		return nil
	} else {
		parts := xavT2AirFnParts(afn)
		if (parts == nil) {
			return nil
		} else {
			attrs := nth(2, parts)
			acalls := xavT2ScanAirCalls(arch, nth(3, parts), nil, 0, nil)
			return (alTruthy(xavT2ConvHasP(attrs, "raw-f64-v2")) ||
				alTruthy(xavT2ConvHasP(attrs, "raw-mv")) ||
				pairp(nth(0, acalls)) ||
				alTruthy(nth(2, acalls)))
		}
	}
}

// Core Tier-2 + raw-mv verifier for one bound MIR entry `fent` against its bound AIR-L function `afn`.
// local
func xavTier2VerifyBound(arch string, fent []any, imap any, afn any, v2P bool, hasLmod bool, lblToAir any) (bool, string) {
	flen := xavListLen(fent)
	fnName := func() any { if (pairp(fent) && stringp(nth(0, fent))) { return nth(0, fent) }; return "?" }()
	totBytes := func() any { if (pairp(fent) && (flen >= 3) && alTruthy(fixnump(nth(2, fent)))) { return nth(2, fent) }; return 0 }()
	needT2 := alOr(
		alAnd(v2P, func() any { return hasLmod }),
		func() any {
			return xavT2AirFnNeedsEvP(arch, afn)
		},
	)
	if ((flen < 7) && alTruthy(needT2)) {
		return nil, alCat(fnName, ": missing required (ev 1 (tier2-v1 ...)) evidence")
	} else if (flen < 7) {
		return true, "OK"
	} else {
		t2 := xavT2FindSection(nth(6, fent))
		if ((t2 == nil) && (!alTruthy(needT2))) {
			return true, "OK"
		} else if (t2 == nil) {
			return nil, alCat(fnName, ": (ev 1 ...) evidence missing required (tier2-v1 ...) section")
		} else if (!(xavListLen(t2) == 7)) {
			return nil, alCat(fnName, ": malformed (tier2-v1 ...) section (expected 7 elements)")
		} else {
			sig := nth(1, t2)
			layCl := nth(2, t2)
			mIn := nth(3, t2)
			outB := nth(4, t2)
			ec := nth(5, t2)
			cs := nth(6, t2)
			sigOk := (pairp(sig) &&
				(xavListLen(sig) == 4) &&
				alEqual(xavAirId(alHead(sig)), "sig") &&
				pairp(nth(1, sig)) &&
				alEqual(xavAirId(alHead(nth(1, sig))), "params") &&
				pairp(nth(2, sig)) &&
				alEqual(xavAirId(alHead(nth(2, sig))), "rets"))
			layOk := alAnd(
				pairp(layCl),
				func() any {
					return alAnd(
						alEqual(xavAirId(alHead(layCl)), "layout"),
						func() any {
							return alAnd(fixnump(mIn), func() any { return fixnump(outB) })
						},
					)
				},
			)
			if (!(alTruthy(sigOk) && alTruthy(layOk))) {
				return nil, alCat(fnName, ": malformed tier2-v1 sig/layout header")
			} else if (afn == nil) {
				sigConv := nth(3, sig)
				if ((!alTruthy(hasLmod)) && alEqual(xavAirId(sigConv), "legacy") && (mIn == 0) && (outB == 0)) {
					recomp := xavT2RecomputeLayout(arch, sigConv, alTail(nth(1, sig)))
					if alTruthy(xavT2LayoutEqP(alTail(layCl), alHead(recomp))) {
						return true, "OK"
					} else {
						return nil, alCat(fnName, ": tier2-v1 layout disagrees with recomputed signature layout")
					}
				} else {
					return nil, alCat(fnName, ": tier2-v1 evidence requires a bound AIR-L function")
				}
			} else {
				parts := xavT2AirFnParts(afn)
				airPreps := nth(0, parts)
				airRreps := nth(1, parts)
				airConv := xavT2AirConv(nth(2, parts))
				airBlks := nth(3, parts)
				sigPreps := alTail(nth(1, sig))
				sigRreps := alTail(nth(2, sig))
				sigConv := nth(3, sig)
				recomp := xavT2RecomputeLayout(arch, airConv, airPreps)
				expRows := alHead(recomp)
				expMin := alTail(recomp)
				acalls := xavT2ScanAirCalls(arch, airBlks, nil, 0, nil)
				airCallList := nth(0, acalls)
				expOb := xavT2Bytes(nth(1, acalls))
				pinfo := func() any { if (expMin == 0) { return nil }; return xavT2InParamInfo(nth(2, afn), expRows, airBlks, map[any]any{}, map[any]any{}, 0) }()
				slotM := func() any { if (pinfo == nil) { return map[any]any{} }; return nth(0, pinfo) }()
				liveIn := func() any { if (pinfo == nil) { return 0 }; return nth(2, pinfo) }()
				if (!(alTruthy(xavT2RepsEqP(sigPreps, airPreps)) &&
					alTruthy(xavT2RepsEqP(sigRreps, airRreps)) &&
					alTruthy(xavT2ConvEqP(sigConv, airConv)))) {
					return nil, alCat(fnName, ": tier2-v1 sig disagrees with bound AIR-L function header")
				} else if (!(alTruthy(xavT2LayoutEqP(alTail(layCl), expRows)))) {
					return nil, alCat(fnName, ": tier2-v1 layout disagrees with recomputed signature layout")
				} else if (!(mIn == expMin)) {
					return nil, alCat(fnName, ": tier2-v1 M-IN disagrees with recomputed layout")
				} else if alTruthy(nth(2, acalls)) {
					return nil, alCat(fnName, ": forbidden Tier-2 tailcall in AIR-L")
				} else if (!(outB == expOb)) {
					return nil, alCat(fnName, ": tier2-v1 OUT-BYTES disagrees with derived AIR-L Tier-2 calls")
				} else {
					rawMvP := xavT2ConvHasP(airConv, "raw-mv")
					needImap := alOr(
						(mIn > 0),
						func() any {
							return alOr(
								(outB > 0),
								func() any {
									return alOr(
										pairp(airCallList),
										func() any {
											return alOr(
												rawMvP,
												func() any {
													return alOr(
														(pairp(cs) && pairp(alTail(cs))),
														func() any {
															return alAnd(pairp(ec), func() any { return xavT2AtLeastP(ec, 4) })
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
					imap1 := func() any {
						if (!alTruthy(needImap)) {
							return []any{}
						} else if vecp(imap) {
							return imap
						} else {
							ins := func() any { if (pairp(fent) && (flen >= 5)) { return nth(4, fent) }; return nil }()
							if pairp(ins) {
								return xavT2ListToVec(ins)
							} else {
								return []any{}
							}
						}
					}()
					ok1, msg1, cdefs := xavT2CheckEntry(arch, fnName, ec, mIn, liveIn, slotM, imap1)
					if (!alTruthy(ok1)) {
						return nil, msg1
					} else {
						wantS := func() any { if (pairp(cs) && pairp(alTail(cs)) && alEqual(xavAirId(alHead(cs)), "calls")) { return xavT2CollectStoreIdxs(alTail(cs), map[any]any{}) }; return map[any]any{} }()
						hasWs := (alLen(wantS) > 0)
						rmap := func() any { if alTruthy(hasWs) { return xavT2RodataMap(nth(6, fent)) }; return map[any]any{} }()
						proSp := func() any { if (!alTruthy(hasWs)) { return nil }; return xavT2ProveFrameSp(arch, imap1, 0, alLen(imap1), nil, nil, true, nil) }()
						tmap0 := func() any {
							if (!alTruthy(hasWs)) {
								return map[any]any{}
							} else {
								return xavT2SeedEntryTokens(
									arch,
									nth(2, afn),
									expRows,
									alPut(alPut(map[any]any{}, "hclean", "1"), "f64clean", "1"),
								)
							}
						}()
						okS, msgS, snaps := func() any { if (!alTruthy(hasWs)) { return alValues(true, "OK", map[any]any{}) }; return xavT2RunTokensCfg(arch, fnName, fent, imap1, cdefs, rmap, proSp, lblToAir, wantS, tmap0) }()
						if (!alTruthy(okS)) {
							return nil, msgS
						} else {
							airToks := func() any { if pairp(airCallList) { return xavT2BuildAirTokens(nth(2, afn), airBlks) }; return map[any]any{} }()
							ok2, msg2 := xavT2CheckCalls(arch, fnName, cs, airCallList, outB, totBytes, imap1, airToks, snaps)
							if (!alTruthy(ok2)) {
								return nil, msg2
							} else if alTruthy(rawMvP) {
								return xavT2CheckRawMvNoTc(arch, fnName, imap1, 0, alLen(imap1))
							} else {
								return true, "OK"
							}
						}
					}
				}
			}
		}
	}
}

// Fill mutable `!vec` `v` from index `i` with elements of list `xs` in O(N) in place.
// local
// !unique: v: (!vec any)
func xavT2FillVec(xs any, v []any, i int64) []any {
	if (!pairp(xs)) {
		return v
	} else {
		return xavT2FillVec(alTail(xs), alPut(v, i, alHead(xs)), alWrap((i + 1)))
	}
}

// Convert proper list `xs` into a vector of the same elements in O(N).
// local
func xavT2ListToVec(xs any) []any {
	n := xavListLen(xs)
	if (n <= 0) {
		return []any{}
	} else {
		return xavT2FillVec(xs, vecMake(n, nil), 0)
	}
}

// Count leading GPR `val` return lanes in `rreps` (ignoring `f64` lanes, stopping at any non-`val` GPR like `i64`).
// local
func xavT2RawMvValPrefix(rreps any, acc int64) int64 {
	if (!pairp(rreps)) {
		return acc
	} else {
		id := xavAirId(alHead(rreps))
		if (alEqual(id, "f64") || alEqual(id, "f32")) {
			return xavT2RawMvValPrefix(alTail(rreps), acc)
		} else if alEqual(id, "val") {
			return xavT2RawMvValPrefix(alTail(rreps), alWrap((acc + 1)))
		} else {
			return acc
		}
	}
}

// Bitmask of the first `nv` x86-64 GPR return registers (`rax=0, rdx=2, rcx=1, r8=8`).
// local
func xavT2X64RetMask(nv int64) int64 {
	if (nv <= 0) {
		return 0
	} else if (nv == 1) {
		return 1
	} else if (nv == 2) {
		return 5
	} else if (nv == 3) {
		return 7
	} else {
		return 263
	}
}

// Bitmask of incoming x86-64 GPR argument registers for `ng` GPR parameters (`rdi=7, rsi=6, rdx=2, rcx=1, r8=8, r9=9`).
// local
func xavT2X64EntryGprMask(preps any, gi int64, acc int64) int64 {
	if ((!pairp(preps)) || (gi >= 6)) {
		return acc
	} else if (alTruthy(xavT2RepFpP(alHead(preps))) || alTruthy(xavT2RepSimdP(alHead(preps)))) {
		return xavT2X64EntryGprMask(alTail(preps), gi, acc)
	} else {
		return xavT2X64EntryGprMask(
			alTail(preps),
			alWrap((gi + 1)),
			(acc | alWrap(alShl(1, xavT2X64GprArg(gi)))),
		)
	}
}

// Intersect two frame-slot sets (`disp -> t`).
// local
func xavT2SetInter(ks any, a any, b any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		return xavT2SetInter(
			alTail(ks),
			a,
			b,
			func() any { if alHas(b, k) { return alPut(acc, k, true) }; return acc }(),
		)
	}
}

// Update must-defined GPR bitmask `defs` across x86-64 direct call `(9 tgt)` using `cand`, `mvmin`, and `(rax-only . cca-set)`.
// local
func xavT2X64CallDefs(tgt any, defs int64, cand any, mvmin any, rtP any) int64 {
	if alEqual(tgt, "rt_x64_wr_slow") {
		return (defs & 63487)
	} else if (stringp(tgt) && alHas(alHead(rtP), tgt)) {
		return (defs | 1)
	} else if (stringp(tgt) && alHas(alTail(rtP), tgt)) {
		return ((defs & 65465) | 1)
	} else if (stringp(tgt) && alTruthy(xavStrEndsWithP(tgt, "$f64"))) {
		return (defs & 61480)
	} else {
		ntgt := func() any { if stringp(tgt) { return xavNormCalleeFn(tgt) }; return nil }()
		c1 := func() any { if (stringp(ntgt) && alHas(cand, ntgt)) { return alGet(cand, ntgt) }; return 1 }()
		c2 := func() any { if (stringp(ntgt) && alHas(mvmin, ntgt)) { return alGet(mvmin, ntgt) }; return 1 }()
		cnv := func() any { if (c1 > c2) { return c1 }; return c2 }()
		return ((defs & 61480) | xavT2X64RetMask(cnv))
	}
}

// Step must-defined GPR bitmask `defs` and must-written `[rbp+disp]` frame-slot set `slots` through x86-64 basic
// block `[i, end)` under candidate `raw-mv` map `cand` and already-verified `mvmin`. Returns `(values ok out-defs out-slots)`.
// local
func xavT2CfgBlkStep(imap any, i int64, end int64, need int64, defs int64, slots any, cand any, mvmin any, rtP any) (bool, int64, map[any]any) {
	if (i >= end) {
		return true, defs, slots
	} else {
		ins := alVecRef(imap, i)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if alEqual(op, 21) {
			if ((defs & need) == need) {
				return xavT2CfgBlkStep(imap, alWrap((i + 1)), end, need, defs, slots, cand, mvmin, rtP)
			} else {
				return nil, defs, slots
			}
		} else if alEqual(op, 9) {
			tgt := func() any { if (pairp(alTail(ins)) && stringp(nth(1, ins))) { return nth(1, ins) }; return nil }()
			d1 := xavT2X64CallDefs(tgt, defs, cand, mvmin, rtP)
			return xavT2CfgBlkStep(imap, alWrap((i + 1)), end, need, d1, slots, cand, mvmin, rtP)
		} else if alEqual(op, 59) {
			return xavT2CfgBlkStep(imap, alWrap((i + 1)), end, need, ((defs & 61480) | 1), slots, cand, mvmin, rtP)
		} else if (alEqual(op, 141) &&
			(xavListLen(ins) >= 2) &&
			alTruthy(fixnump(nth(1, ins))) &&
			(i > 0) &&
			alTruthy(func() any {
				prev := alVecRef(imap, alWrap((i - 1)))
				return (pairp(prev) &&
					alEqual(alHead(prev), 140) &&
					(xavListLen(prev) >= 3) &&
					alEqual(nth(2, prev), nth(1, ins)))
			}())) {
			dst := nth(1, ins)
			d1 := (defs | alWrap(alShl(1, dst)))
			return xavT2CfgBlkStep(
				imap,
				alWrap((i + 1)),
				end,
				need,
				d1,
				func() any { if (dst == 5) { return map[any]any{} }; return slots }(),
				cand,
				mvmin,
				rtP,
			)
		} else if (alEqual(op, 76) &&
			(xavListLen(ins) >= 4) &&
			alEqual(nth(1, ins), "le") &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins))) &&
			(i > 0)) {
			dst := nth(2, ins)
			src := nth(3, ins)
			prev := alVecRef(imap, alWrap((i - 1)))
			mvK := func() any {
				if (dst == 2) {
					return 1
				} else if (dst == 1) {
					return 2
				} else if (dst == 8) {
					return 3
				} else {
					return -1
				}
			}()
			mvCmov := ((mvK > 0) && alEqual(prev, []any{10, 11, mvK}) && (!((defs & alWrap(alShl(1, src))) == 0)))
			d1 := func() any { if alTruthy(mvCmov) { return (defs | alWrap(alShl(1, dst))) }; return defs }()
			return xavT2CfgBlkStep(imap, alWrap((i + 1)), end, need, d1, slots, cand, mvmin, rtP)
		} else if (alEqual(op, 3) &&
			(xavListLen(ins) >= 4) &&
			alEqual(nth(1, ins), 5) &&
			alTruthy(fixnump(nth(2, ins))) &&
			alTruthy(fixnump(nth(3, ins)))) {
			disp := nth(2, ins)
			src := nth(3, ins)
			known := ((defs | 12304) & 65535)
			srcOk := (!((known & alWrap(alShl(1, src))) == 0))
			s1 := func() any { if alTruthy(srcOk) { return alPut(slots, disp, true) }; return alDel(slots, disp) }()
			return xavT2CfgBlkStep(imap, alWrap((i + 1)), end, need, defs, s1, cand, mvmin, rtP)
		} else if (alEqual(op, 142) &&
			(xavListLen(ins) >= 4) &&
			alEqual(nth(1, ins), 5) &&
			alTruthy(fixnump(nth(2, ins)))) {
			return xavT2CfgBlkStep(
				imap,
				alWrap((i + 1)),
				end,
				need,
				defs,
				alPut(slots, nth(2, ins), true),
				cand,
				mvmin,
				rtP,
			)
		} else if (alEqual(op, 2) &&
			(xavListLen(ins) >= 4) &&
			alTruthy(fixnump(nth(1, ins))) &&
			alEqual(nth(2, ins), 5) &&
			alTruthy(fixnump(nth(3, ins)))) {
			dst := nth(1, ins)
			disp := nth(3, ins)
			bit := alWrap(alShl(1, dst))
			d1 := func() any { if alHas(slots, disp) { return (defs | bit) }; return (defs & (bit ^ 65535)) }()
			return xavT2CfgBlkStep(
				imap,
				alWrap((i + 1)),
				end,
				need,
				d1,
				func() any { if (dst == 5) { return map[any]any{} }; return slots }(),
				cand,
				mvmin,
				rtP,
			)
		} else {
			rm, wm, _, _ := xavAmirRwMasks(ins)
			fullW := (!(alEqual(op, 76) || alEqual(op, 140) || alEqual(op, 78) || alEqual(op, 139) || alEqual(op, 53)))
			rm16 := (rm & 65535)
			wm16 := (wm & 65535)
			known := ((defs | 12304) & 65535)
			undefR := (rm16 & (known ^ 65535))
			d1 := func() any {
				if (alTruthy(fullW) && (undefR == 0)) {
					return (defs | wm16)
				} else if (!(undefR == 0)) {
					return (defs & (wm16 ^ 65535))
				} else {
					return defs
				}
			}()
			s1 := func() any { if (!((wm & 32) == 0)) { return map[any]any{} }; return slots }()
			return xavT2CfgBlkStep(imap, alWrap((i + 1)), end, need, d1, s1, cand, mvmin, rtP)
		}
	}
}

// Propagate `(out-defs . out-slots)` to every CFG successor in `succs` using must-def meet, returning `(values in-m wl)`.
// local
func xavT2CfgMeetSuccs(succs any, outDefs int64, outSlots any, inM any, wl any) (any, any) {
	if (!pairp(succs)) {
		return inM, wl
	} else {
		s := alHead(succs)
		if (!(alHas(inM, s))) {
			return xavT2CfgMeetSuccs(
				alTail(succs),
				outDefs,
				outSlots,
				alPut(inM, s, alCons(outDefs, outSlots)),
				alCons(s, wl),
			)
		} else {
			old := alGet(inM, s)
			od := alHead(old)
			os := alTail(old)
			nd := (od & outDefs)
			ns := xavT2SetInter(mapKeys(os), os, outSlots, map[any]any{})
			if ((nd == od) && (alLen(ns) == alLen(os))) {
				return xavT2CfgMeetSuccs(alTail(succs), outDefs, outSlots, inM, wl)
			} else {
				return xavT2CfgMeetSuccs(
					alTail(succs),
					outDefs,
					outSlots,
					alPut(inM, s, alCons(nd, ns)),
					alCons(s, wl),
				)
			}
		}
	}
}

// Forward must-def CFG worklist checking that every reachable `ret` defines all bits in `need`.
// local
func xavT2CfgWl(wl any, inM any, need int64, nb int64, bmap any, imap any, llist any, l2b any, fnName string, hasJtbl bool, jmap any, cand any, mvmin any, rtP any, fuel int64) bool {
	if (wl == nil) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		b := alHead(wl)
		br := alAt(bmap, b)
		st0 := alGet(inM, b)
		ok, outD, outS := xavT2CfgBlkStep(imap, alHead(br), alTail(br), need, alHead(st0), alTail(st0), cand, mvmin, rtP)
		if (!alTruthy(ok)) {
			return nil
		} else {
			succs, _, err, _ := xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jmap)
			if (!(err == nil)) {
				return nil
			} else {
				inM1, wl1 := xavT2CfgMeetSuccs(succs, outD, outS, inM, alTail(wl))
				return xavT2CfgWl(
					wl1,
					inM1,
					need,
					nb,
					bmap,
					imap,
					llist,
					l2b,
					fnName,
					hasJtbl,
					jmap,
					cand,
					mvmin,
					rtP,
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// Seed every address-taken local label block `(15 dst lbl)` in `imap[i..n)` with zero must-def state `(0 . {})`
// into `(values in-m wl)` so catch handlers and their post-join successors are checked by `xav-t2-cfg-wl`.
// local
func xavT2SeedX64AddrBlks(imap any, i int64, n int64, l2b any, inM any, wl any) (any, any) {
	if (i >= n) {
		return inM, wl
	} else {
		ins := alVecRef(imap, i)
		hb := xavT2InstAddrBlk("x64", ins, l2b)
		if ((hb >= 0) && (!(alHas(inM, hb)))) {
			return xavT2SeedX64AddrBlks(
				imap,
				alWrap((i + 1)),
				n,
				l2b,
				alPut(inM, hb, alCons(0, map[any]any{})),
				alCons(hb, wl),
			)
		} else {
			return xavT2SeedX64AddrBlks(imap, alWrap((i + 1)), n, l2b, inM, wl)
		}
	}
}

// Path-sensitive CFG must-def check for x86-64 MIR entry `fe`: every path to every `ret` must define all `nv` GPR
// return registers (`rax`, `rdx`, `rcx`, `r8`). Fails closed on missing `icache`, unresolved CFG edges, or fuel limit.
// local
func xavT2X64RetPathsOkP(fnName string, fe any, nv int64, entryM int64, icache any, cand any, mvmin any, rtP any) bool {
	idxRes := func() any { if ((!(icache == nil)) && alHas(icache, fnName)) { return alGet(icache, fnName) }; return nil }()
	if (idxRes == nil) {
		return nil
	} else {
		imap := nth(1, idxRes)
		bmap := nth(2, idxRes)
		nb := nth(3, idxRes)
		l2b := nth(4, idxRes)
		llist := nth(5, idxRes)
		hasJtbl := ((xavListLen(fe) >= 6) && pairp(nth(5, fe)))
		jmap := func() any {
			if alTruthy(hasJtbl) {
				jok, _, jm, _ := xavAmirBuildJtblMap(nth(5, fe), l2b, fnName, map[any]any{}, map[any]any{})
				if alTruthy(jok) {
					return jm
				} else {
					return map[any]any{}
				}
			} else {
				return map[any]any{}
			}
		}()
		need := xavT2X64RetMask(nv)
		if (nb <= 0) {
			return nil
		} else {
			inM0, wl0 := xavT2SeedX64AddrBlks(
	imap,
	0,
	alLen(imap),
	l2b,
	alPut(map[any]any{}, 0, alCons(entryM, map[any]any{})),
	[]any{0},
)
			return xavT2CfgWl(
				wl0,
				inM0,
				need,
				nb,
				bmap,
				imap,
				llist,
				l2b,
				fnName,
				hasJtbl,
				jmap,
				cand,
				mvmin,
				rtP,
				alWrap((64 + alWrap((nb * 16)))),
			)
		}
	}
}

// Collect candidate `raw-mv` entries from `fents` + bound `lmod` AIR-L headers: `(values cand meta)`.
// local
func xavT2SeedMvminCands(fents any, posAfns any, fmap any, cand any, meta any) (any, any) {
	if (!pairp(fents)) {
		return cand, meta
	} else {
		fe := alHead(fents)
		posAfn := func() any { if pairp(posAfns) { return alHead(posAfns) }; return nil }()
		fnName := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return nil }()
		if (!stringp(fnName)) {
			return xavT2SeedMvminCands(
				alTail(fents),
				func() any { if pairp(posAfns) { return alTail(posAfns) }; return nil }(),
				fmap,
				cand,
				meta,
			)
		} else {
			ok, _, afn := xavT2BindOneAirFn(fe, fnName, fmap, posAfn, true)
			parts := func() any { if (alTruthy(ok) && (!(afn == nil))) { return xavT2AirFnParts(afn) }; return nil }()
			airConv := func() any { if (parts == nil) { return "legacy" }; return xavT2AirConv(nth(2, parts)) }()
			nv := func() any { if ((!(parts == nil)) && alTruthy(xavT2ConvHasP(airConv, "raw-mv"))) { return xavT2RawMvValPrefix(nth(1, parts), 0) }; return 0 }()
			entryM := func() any { if (parts == nil) { return 12304 }; return (12304 | xavT2X64EntryGprMask(nth(0, parts), 0, 0)) }()
			return xavT2SeedMvminCands(
				alTail(fents),
				func() any { if pairp(posAfns) { return alTail(posAfns) }; return nil }(),
				fmap,
				func() any { if (nv >= 2) { return alPut(cand, fnName, nv) }; return cand }(),
				func() any { if (nv >= 2) { return alCons([]any{fnName, nv, entryM, fe}, meta) }; return meta }(),
			)
		}
	}
}

// One greatest-fixpoint pruning pass of candidate `raw-mv` map `cand` via path-sensitive CFG must-def checks.
// local
func xavT2MvminCfgPass(meta any, cand any, mvmin any, icache any, rtP any, chg bool) (any, any) {
	if (!pairp(meta)) {
		return cand, chg
	} else {
		m := alHead(meta)
		fnName := nth(0, m)
		if (!(alHas(cand, fnName))) {
			return xavT2MvminCfgPass(alTail(meta), cand, mvmin, icache, rtP, chg)
		} else if alTruthy(xavT2X64RetPathsOkP(fnName, nth(3, m), nth(1, m), nth(2, m), icache, cand, mvmin, rtP)) {
			return xavT2MvminCfgPass(alTail(meta), cand, mvmin, icache, rtP, chg)
		} else {
			return xavT2MvminCfgPass(alTail(meta), alDel(cand, fnName), mvmin, icache, rtP, true)
		}
	}
}

// Iterate path-sensitive CFG must-def pruning to its greatest fixpoint (fails closed to empty map on fuel exhaustion).
// local
func xavT2MvminCfgFix(meta any, cand any, mvmin any, icache any, rtP any, steps int64) any {
	if (steps <= 0) {
		return map[any]any{}
	} else {
		c2, chg := xavT2MvminCfgPass(meta, cand, mvmin, icache, rtP, nil)
		if alTruthy(chg) {
			return xavT2MvminCfgFix(meta, c2, mvmin, icache, rtP, alWrap((steps - 1)))
		} else {
			return c2
		}
	}
}

// Merge verified `raw-mv` counts from `cand` into `mvmin` (taking max per function).
// local
func xavT2MergeMvmin(ks any, cand any, mvmin any) any {
	if (!pairp(ks)) {
		return mvmin
	} else {
		k := alHead(ks)
		nv := alGet(cand, k)
		cur := alMapGetOr(mvmin, k, 0)
		return xavT2MergeMvmin(
			alTail(ks),
			cand,
			func() any { if (nv > cur) { return alPut(mvmin, k, nv) }; return mvmin }(),
		)
	}
}

// Collect direct/indirect/conditional tailcall targets of x86-64 MIR `imap` (`op 5/6/7/8` to any non-local non-trap
// target, or non-jump-table `op 60` as `'indirect`); targets outside `fset` (such as `rt_*` helpers) record `'indirect`.
// local
func xavT2X64TailEdges(imap any, i int64, n int64, l2b any, fset any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(imap, i)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if (alEqual(op, 5) || alEqual(op, 6) || alEqual(op, 7) || alEqual(op, 8)) {
			tgt := func() any {
				if (alEqual(op, 5) || alEqual(op, 6)) {
					if (xavListLen(ins) >= 3) {
						return nth(2, ins)
					} else {
						return nil
					}
				} else if pairp(alTail(ins)) {
					return nth(1, ins)
				} else {
					return nil
				}
			}()
			if ((tgt == nil) || alHas(l2b, xavLblKey(tgt)) || alTruthy(xavTrapLabelP(tgt))) {
				return xavT2X64TailEdges(imap, alWrap((i + 1)), n, l2b, fset, acc)
			} else if (stringp(tgt) && alHas(fset, tgt)) {
				return xavT2X64TailEdges(imap, alWrap((i + 1)), n, l2b, fset, alCons(tgt, acc))
			} else {
				return xavT2X64TailEdges(imap, alWrap((i + 1)), n, l2b, fset, alCons(alSym("indirect"), acc))
			}
		} else if alEqual(op, 60) {
			_, tlbl := xavAmirJtblLoadSite(imap, 0, alWrap((i - 1)), xavI1(ins), 3)
			if (tlbl == nil) {
				return xavT2X64TailEdges(imap, alWrap((i + 1)), n, l2b, fset, alCons(alSym("indirect"), acc))
			} else {
				return xavT2X64TailEdges(imap, alWrap((i + 1)), n, l2b, fset, acc)
			}
		} else {
			return xavT2X64TailEdges(imap, alWrap((i + 1)), n, l2b, fset, acc)
		}
	}
}

// Collect `(fn-name . targets)` tail-edge list across `fents` using indexed `(imap, l2b)` from `icache`.
// local
func xavT2CollectTailEdges(fents any, fset any, icache any, acc any) any {
	if (!pairp(fents)) {
		return acc
	} else {
		fe := alHead(fents)
		fnName := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return nil }()
		idxRes := func() any { if (stringp(fnName) && (!(icache == nil)) && alHas(icache, fnName)) { return alGet(icache, fnName) }; return nil }()
		ts := func() any { if (idxRes == nil) { return func() any { if stringp(fnName) { return []any{alSym("indirect")} }; return nil }() }; return xavT2X64TailEdges(nth(1, idxRes), 0, nth(0, idxRes), nth(4, idxRes), fset, nil) }()
		return xavT2CollectTailEdges(
			alTail(fents),
			fset,
			icache,
			func() any { if (ts == nil) { return acc }; return alCons(alCons(fnName, ts), acc) }(),
		)
	}
}

// Minimum `mvmin` count across tailcall targets `ts` (indirect or unknown -> 1).
// local
func xavT2MvminTcs(ts any, mvmin any, acc int64) int64 {
	if (!pairp(ts)) {
		return acc
	} else {
		t0 := alHead(ts)
		ck := func() any { if stringp(t0) { return alMapGetOr(mvmin, t0, 1) }; return 1 }()
		return xavT2MvminTcs(alTail(ts), mvmin, func() any { if (ck < acc) { return ck }; return acc }())
	}
}

// One greatest-fixpoint pruning pass of `mvmin` over tail-call edges `edges`.
// local
func xavT2MvminPass(edges any, mvmin any, chg bool) (any, any) {
	if (!pairp(edges)) {
		return mvmin, chg
	} else {
		e := alHead(edges)
		fn := alHead(e)
		ov := alMapGetOr(mvmin, fn, 1)
		nv := xavT2MvminTcs(alTail(e), mvmin, ov)
		if (nv == ov) {
			return xavT2MvminPass(alTail(edges), mvmin, chg)
		} else {
			return xavT2MvminPass(
				alTail(edges),
				func() any { if (nv <= 1) { return alDel(mvmin, fn) }; return alPut(mvmin, fn, nv) }(),
				true,
			)
		}
	}
}

// Iterate `mvmin` tail-edge fixpoint to convergence (fails closed to empty map on fuel exhaustion).
// local
func xavT2MvminFix(edges any, mvmin any, steps int64) any {
	if (steps <= 0) {
		return map[any]any{}
	} else {
		m2, chg := xavT2MvminPass(edges, mvmin, nil)
		if alTruthy(chg) {
			return xavT2MvminFix(edges, m2, alWrap((steps - 1)))
		} else {
			return m2
		}
	}
}

// Build set of all MIR function names in `fents`.
// local
func xavT2FnNameSet(fents any, acc any) any {
	if (!pairp(fents)) {
		return acc
	} else {
		fe := alHead(fents)
		return xavT2FnNameSet(
			alTail(fents),
			func() any { if (pairp(fe) && stringp(nth(0, fe))) { return alPut(acc, nth(0, fe), true) }; return acc }(),
		)
	}
}

// Augment `mvmin` map ONLY from bound AIR-L `raw-mv` headers whose CFG passes path-sensitive must-def checks along
// every path to every `ret`, then re-run the tail-edge greatest fixpoint (never trusts dumped `tier2-v1` `sig`).
func xavT2SeedRawMvMvmin(fents any, lmod any, mvmin any, icache any) any {
	afns := xavT2LmodFuncs(lmod)
	if ((afns == nil) || (!pairp(fents))) {
		return mvmin
	} else {
		fmap := xavT2AirFnMap(afns, map[any]any{})
		posOk := (xavListLen(fents) == xavListLen(afns))
		cand0, meta := xavT2SeedMvminCands(
	fents,
	func() any { if alTruthy(posOk) { return afns }; return nil }(),
	fmap,
	map[any]any{},
	nil,
)
		if (alLen(cand0) == 0) {
			return mvmin
		} else {
			rtP := alCons(xavRtRaxOnlySet(), xavRtCcaPreserveSet())
			cand1 := xavT2MvminCfgFix(meta, cand0, mvmin, icache, rtP, alWrap((2 + alLen(cand0))))
			m1 := xavT2MergeMvmin(mapKeys(cand1), cand1, mvmin)
			fset := xavT2FnNameSet(fents, map[any]any{})
			edges := xavT2CollectTailEdges(fents, fset, icache, nil)
			if (edges == nil) {
				return m1
			} else {
				return xavT2MvminFix(edges, m1, alWrap((2 + alWrap((3 * xavListLen(fents))))))
			}
		}
	}
}

// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed 1-to-1 MIR<->AIR binding for `arch`.
func xavTier2VerifyMod(arch string, fents any, lmod any, v2P bool) (bool, string) {
	afns := xavT2LmodFuncs(lmod)
	hasLmod := pairp(afns)
	lblToAir := xavT2LblToAirMap(fents, map[any]any{})
	if (!alTruthy(hasLmod)) {
		return xavTier2VerifyLoop(arch, fents, nil, map[any]any{}, map[any]any{}, v2P, nil, lblToAir)
	} else {
		okA, msgA := xavT2CheckAirAbiMod(lmod)
		if (!alTruthy(okA)) {
			return nil, msgA
		} else {
			fmap := xavT2AirFnMap(afns, map[any]any{})
			nf := xavListLen(fents)
			na := xavListLen(afns)
			if ((nf > 0) && (!(nf == na))) {
				return nil, alCat("MIR entry count (", alStr(nf), ") disagrees with AIR-L function count (", alStr(na), ")")
			} else {
				return xavTier2VerifyLoop(arch, fents, afns, fmap, map[any]any{}, v2P, true, lblToAir)
			}
		}
	}
}

// Tail loop verifying each MIR entry paired 1-to-1 with its bound AIR-L function (positional + tag + no duplicates).
// local
func xavTier2VerifyLoop(arch string, fents any, posAfns any, fmap any, seenAfns any, v2P bool, hasLmod bool, lblToAir any) (bool, string) {
	if (!pairp(fents)) {
		return true, "OK"
	} else {
		fe := alHead(fents)
		posAfn := func() any { if pairp(posAfns) { return alHead(posAfns) }; return nil }()
		fnName := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return "?" }()
		okB, msgB, afn := xavT2BindOneAirFn(fe, fnName, fmap, posAfn, hasLmod)
		if (!alTruthy(okB)) {
			return nil, msgB
		} else {
			anm := func() any { if (alTruthy(hasLmod) && (!(afn == nil))) { return xavAirId(nth(1, afn)) }; return nil }()
			if (stringp(anm) && alHas(seenAfns, anm)) {
				return nil, alCat(fnName, ": AIR-L function '", anm, "' already bound to MIR entry '", alGet(seenAfns, anm), "'")
			} else {
				ok, msg := xavTier2VerifyBound(arch, fe, nil, afn, v2P, hasLmod, lblToAir)
				if (!alTruthy(ok)) {
					return nil, msg
				} else {
					return xavTier2VerifyLoop(
						arch,
						alTail(fents),
						func() any { if pairp(posAfns) { return alTail(posAfns) }; return nil }(),
						fmap,
						func() any { if stringp(anm) { return alPut(seenAfns, anm, fnName) }; return seenAfns }(),
						v2P,
						hasLmod,
						lblToAir,
					)
				}
			}
		}
	}
}

// Collect set of bound AIR-L `raw-mv` function names across MIR entries `fents` (empty map when `lmod` is absent).
// local
func xavT2RawMvSetLoop(fents any, posAfns any, fmap any, acc XaiStrSet) XaiStrSet {
	if (!pairp(fents)) {
		return acc
	} else {
		fe := alHead(fents)
		pafn := func() any { if pairp(posAfns) { return alHead(posAfns) }; return nil }()
		nextP := func() any { if pairp(posAfns) { return alTail(posAfns) }; return nil }()
		fnName := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return nil }()
		if (!stringp(fnName)) {
			return xavT2RawMvSetLoop(alTail(fents), nextP, fmap, acc)
		} else {
			ok, _, afn := xavT2BindOneAirFn(fe, fnName, fmap, pafn, true)
			parts := func() any { if (alTruthy(ok) && (!(afn == nil))) { return xavT2AirFnParts(afn) }; return nil }()
			conv := func() any { if (parts == nil) { return "legacy" }; return xavT2AirConv(nth(2, parts)) }()
			return xavT2RawMvSetLoop(
				alTail(fents),
				nextP,
				fmap,
				func() any { if alTruthy(xavT2ConvHasP(conv, "raw-mv")) { return alPut(acc, fnName, true) }; return acc }(),
			)
		}
	}
}

// Map each bound AIR-L `raw-mv` MIR function name in `fents` to `t` (empty map when `lmod` is absent).
func xavT2RawMvSet(fents any, lmod any) XaiStrSet {
	afns := func() any { if (lmod == nil) { return nil }; return xavT2LmodFuncs(lmod) }()
	if ((afns == nil) || (!pairp(fents))) {
		return map[any]any{}
	} else {
		return xavT2RawMvSetLoop(
			fents,
			func() any { if (xavListLen(fents) == xavListLen(afns)) { return afns }; return nil }(),
			xavT2AirFnMap(afns, map[any]any{}),
			map[any]any{},
		)
	}
}

// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all x86-64 entries.
func xavX64Tier2VerifyMod(fents any, lmod any, v2P bool) (bool, string) {
	return xavTier2VerifyMod("x64", fents, lmod, v2P)
}

// Verify Tier-2, raw-mv, AIR call-vs-callee `(abi ...)`, and fail-closed MIR<->AIR binding across all AArch64 entries.
func xavA64Tier2VerifyMod(fents any, lmod any, v2P bool) (bool, string) {
	return xavTier2VerifyMod("a64", fents, lmod, v2P)
}

