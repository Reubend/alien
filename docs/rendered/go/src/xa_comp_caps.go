// [Alien pure view (go) | 176 fns, 0 structs | 0 effectful]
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
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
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

// Maps one capability name to its bitmask (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16,
// `actors`=32, `jit`=64, `try`=128, `dyn`=256, `ffi`=512; composites `io+ffi`, `io+fs-ro`, `io+fs-rw` OR theirs).
func xaCapOneMask(c any) any {
	return xaStrCase(
		c,
		"io"(1),
		"fs-ro"(2),
		"fs-rw"(4),
		"fs"(6),
		"net"(8),
		"exec"(16),
		"actors"(32),
		"jit"(64),
		"try"(128),
		"dyn"(256),
		"ffi"(512),
		"io+ffi"(513),
		"io+fs-ro"(3),
		"io+fs-rw"(5),
		t(0),
	)
}

// Folds a list of capability names into a combined capability bitmask.
func xaCapsToMaskLoop(caps any, acc any) any {
	if (caps == nil) {
		return acc
	} else {
		return xaCapsToMaskLoop(alTail(caps), (acc | xaCapOneMask(alHead(caps))))
	}
}

// Converts a list of capability name strings into a single integer bitmask.
func xaCapsToMask(caps any) any {
	return xaCapsToMaskLoop(caps, 0)
}

// Decodes a capability bitmask back into its ordered list of capability name strings.
func xaMaskToCaps(mask any) any {
	c9 := func() any { if (!(alEqual((mask & 512), 0))) { return []any{"ffi"} }; return nil }()
	c8 := func() any { if (!(alEqual((mask & 256), 0))) { return alCons("dyn", c9) }; return c9 }()
	c7 := func() any { if (!(alEqual((mask & 128), 0))) { return alCons("try", c8) }; return c8 }()
	c6 := func() any { if (!(alEqual((mask & 64), 0))) { return alCons("jit", c7) }; return c7 }()
	c5 := func() any { if (!(alEqual((mask & 32), 0))) { return alCons("actors", c6) }; return c6 }()
	c4 := func() any { if (!(alEqual((mask & 16), 0))) { return alCons("exec", c5) }; return c5 }()
	c3 := func() any { if (!(alEqual((mask & 8), 0))) { return alCons("net", c4) }; return c4 }()
	c2 := func() any { if (!(alEqual((mask & 4), 0))) { return alCons("fs-rw", c3) }; return c3 }()
	c1 := func() any { if (!(alEqual((mask & 2), 0))) { return alCons("fs-ro", c2) }; return c2 }()
	if (!(alEqual((mask & 1), 0))) {
		return alCons("io", c1)
	} else {
		return c1
	}
}

// Inserts a non-nil string into a small deduplicated capability/callee list.
func xaFncapAddCap(c any, acc any) any {
	if (c == nil) {
		return acc
	} else if stringp(c) {
		if alTruthy(xaStrInListP(c, acc)) {
			return acc
		} else {
			return alCons(c, acc)
		}
	} else if alTruthy(xaFncapCapMemberP(c, acc)) {
		return acc
	} else {
		return alCons(c, acc)
	}
}

// Structural membership test for a non-string capability item, so an instantiated call-site effect
// variable `("euv" e)` merges into an effect union without tripping the string-only fast path.
func xaFncapCapMemberP(c any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), c) {
		return true
	} else {
		return xaFncapCapMemberP(c, alTail(xs))
	}
}

// Unions two deduplicated string lists used during per-function capability and escape scanning.
func xaFncapUnionCaps(cs any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xaFncapUnionCaps(alTail(cs), xaFncapAddCap(alHead(cs), acc))
	}
}

// Separates `"dyn"` from concrete capability names in a function's declared capability list.
func xaFncapSplitDyn(cs any, hasdyn any, acc any) any {
	if (cs == nil) {
		return alCons(hasdyn, reverse(acc))
	} else if alEqual(alHead(cs), "dyn") {
		return xaFncapSplitDyn(alTail(cs), true, acc)
	} else {
		return xaFncapSplitDyn(alTail(cs), hasdyn, alCons(alHead(cs), acc))
	}
}

// Looks up an external `.xao2` function's recorded capability bitmask under `" ?xc <name>"` in `globs`.
func xaFncapExtLookup(nm any, globs any) any {
	if (globs == nil) {
		return nil
	} else {
		h1 := xaSbGet(alCat(" ?xc ", stringDowncase(nm)), globs)
		if ((h1 == nil) == nil) {
			return h1
		} else {
			return xaSbGet(alCat(" ?xc ", nm), globs)
		}
	}
}

// Pushes all test and body expressions of `cond` clauses onto the per-function capability scan stack.
func xaFncapPushCond(cls any, bnd any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		s1 := func() any { if pairp(cl) { return xaPushExprsWith(bnd, stk, cl) }; return stk }()
		return xaFncapPushCond(alTail(cls), bnd, s1)
	}
}

// Pushes all `case` clause bodies onto the per-function capability scan stack.
func xaFncapPushCase(cls any, bnd any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		s1 := func() any { if pairp(cl) { return xaPushExprsWith(bnd, stk, alTail(cl)) }; return stk }()
		return xaFncapPushCase(alTail(cls), bnd, s1)
	}
}

// Pushes `let` initializer RHS expressions onto the per-function capability scan stack.
func xaFncapPushLetRhss(bnds any, bnd any, stk any) any {
	if (bnds == nil) {
		return stk
	} else {
		b := alHead(bnds)
		s1 := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(nth(1, b), bnd), stk) }; return stk }()
		return xaFncapPushLetRhss(alTail(bnds), bnd, s1)
	}
}

// Sequentially pushes `let*` initializer RHSs while extending lexical shadowing `bnd` for capability scanning.
func xaFncapPushLetstar(bnds any, bnd any, stk any) any {
	if (bnds == nil) {
		return alCons(bnd, stk)
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) || (pairp(alTail(b)) == nil)) {
			return xaFncapPushLetstar(alTail(bnds), bnd, stk)
		} else {
			s1 := alCons(alCons(nth(1, b), bnd), stk)
			nm := alStr(xaMacBndVar(b))
			return xaFncapPushLetstar(alTail(bnds), xaAvlPut(nm, true, bnd), s1)
		}
	}
}

// Scan state: (caps_mask calset callist ind effesc escfns esclams pmapfns pmaplams escbis hasu targs evars)
// Allocates an empty 13-slot capability scan state seeded with initial capability mask `caps0`.
func xaFncapStNew(caps0 any) any {
	return []any{caps0, nil, nil, nil, nil, nil, nil, nil, nil, nil, 0, nil, nil}
}

// Sets a required capability's bit in slot 0 of the capability scan state.
func xaFncapStCap(st any, rc any) any {
	if (rc == nil) {
		return st
	} else {
		cm := xaCapOneMask(rc)
		oldm := nth(0, st)
		if alEqual((oldm & cm), cm) {
			return st
		} else {
			return []any{
				(oldm | cm),
				nth(1, st),
				nth(2, st),
				nth(3, st),
				nth(4, st),
				nth(5, st),
				nth(6, st),
				nth(7, st),
				nth(8, st),
				nth(9, st),
				nth(10, st),
				nth(11, st),
				nth(12, st),
			}
		}
	}
}

// Bitwise-ORs a capability bitmask directly into slot 0 of the capability scan state.
func xaFncapStMask(st any, mask any) any {
	oldm := nth(0, st)
	if alEqual((oldm & mask), mask) {
		return st
	} else {
		return []any{
			(oldm | mask),
			nth(1, st),
			nth(2, st),
			nth(3, st),
			nth(4, st),
			nth(5, st),
			nth(6, st),
			nth(7, st),
			nth(8, st),
			nth(9, st),
			nth(10, st),
			nth(11, st),
			nth(12, st),
		}
	}
}

// Unions invoked polymorphic effect variable names `evs` into slot 12 (`evars`) of the capability scan state.
func xaFncapStEvars(st any, evs any) any {
	if (evs == nil) {
		return st
	} else {
		return []any{
			nth(0, st),
			nth(1, st),
			nth(2, st),
			nth(3, st),
			nth(4, st),
			nth(5, st),
			nth(6, st),
			nth(7, st),
			nth(8, st),
			nth(9, st),
			nth(10, st),
			nth(11, st),
			xaFncapUnionCaps(evs, nth(12, st)),
		}
	}
}

// Records a typed-effect call-site argument entry in slot 11 (`targs`) of the capability scan state.
func xaFncapStTarg(st any, item any) any {
	return []any{
		nth(0, st),
		nth(1, st),
		nth(2, st),
		nth(3, st),
		nth(4, st),
		nth(5, st),
		nth(6, st),
		nth(7, st),
		nth(8, st),
		nth(9, st),
		nth(10, st),
		alCons(item, nth(11, st)),
		nth(12, st),
	}
}

// Records a direct user-function call dependency in slots 1–2 of the capability scan state.
func xaFncapStCallee(st any, hn any) any {
	if (!(xaSbHasP(hn, nth(1, st)) == nil)) {
		return st
	} else {
		return []any{
			nth(0, st),
			xaAvlPut(hn, true, nth(1, st)),
			alCons(hn, nth(2, st)),
			nth(3, st),
			nth(4, st),
			nth(5, st),
			nth(6, st),
			nth(7, st),
			nth(8, st),
			nth(9, st),
			nth(10, st),
			nth(11, st),
			nth(12, st),
		}
	}
}

// Marks slot 3 (`ind`) when a function performs an indirect/dynamic closure call whose target carries no
// tracked effect; `t` always wins over an earlier effect-tracked `'tracked` marker.
func xaFncapStInd(st any) any {
	if alEq(nth(3, st), true) {
		return st
	} else {
		return []any{
			nth(0, st),
			nth(1, st),
			nth(2, st),
			true,
			nth(4, st),
			nth(5, st),
			nth(6, st),
			nth(7, st),
			nth(8, st),
			nth(9, st),
			nth(10, st),
			nth(11, st),
			nth(12, st),
		}
	}
}

// Marks slot 3 (`ind`) as an EFFECT-TRACKED dynamic closure call: the target's effect is published by a
// type the effect checker already charges the caller for (a callback read out of an `(Router !e)` field,
// say), so `!dyn` isolation does not have to cover it even when the module has escaping effectful closures.
func xaFncapStIndTracked(st any) any {
	if (nth(3, st) == nil) {
		return []any{
			nth(0, st),
			nth(1, st),
			nth(2, st),
			alSym("tracked"),
			nth(4, st),
			nth(5, st),
			nth(6, st),
			nth(7, st),
			nth(8, st),
			nth(9, st),
			nth(10, st),
			nth(11, st),
			nth(12, st),
		}
	} else {
		return st
	}
}

// Joins two indirection markers: an untracked call (`t`) wins over an effect-tracked one (`'tracked`),
// which wins over no indirection at all.
func xaFncapIndJoin(a any, b any) any {
	if (alEq(a, true) || alEq(b, true)) {
		return true
	} else if ((a == nil) && (b == nil)) {
		return nil
	} else if (((a == nil) || alEq(a, alSym("tracked"))) && ((b == nil) || alEq(b, alSym("tracked")))) {
		return alSym("tracked")
	} else {
		return true
	}
}

// Records an effectful builtin escaping as a first-class value (setting `effesc`, `caps_mask`, and `escbis`).
func xaFncapStEscbi(st any, nm any, rc any) any {
	nc := (nth(0, st) | xaCapOneMask(rc))
	nb := xaFncapAddCap(nm, nth(9, st))
	return []any{
		nc,
		nth(1, st),
		nth(2, st),
		nth(3, st),
		true,
		nth(5, st),
		nth(6, st),
		nth(7, st),
		nth(8, st),
		nb,
		nth(10, st),
		nth(11, st),
		nth(12, st),
	}
}

// Records an effect-carrying parameter or binding escaping as a first-class value: same bookkeeping as
// `xa-fncap-st-escbi`, but tagged so the `!dyn` diagnostic does not call it an effectful builtin.
func xaFncapStEscpv(st any, nm any, rc any) any {
	return xaFncapStEscbi(st, alCat(" ?pv ", nm), rc)
}

// Records a user function escaping as a first-class value in `escfns` (slot 5) for post-fixpoint effect checks.
func xaFncapStEscfn(st any, nm any) any {
	nf := xaFncapAddCap(nm, nth(5, st))
	return []any{
		nth(0, st),
		nth(1, st),
		nth(2, st),
		nth(3, st),
		nth(4, st),
		nf,
		nth(6, st),
		nth(7, st),
		nth(8, st),
		nth(9, st),
		nth(10, st),
		nth(11, st),
		nth(12, st),
	}
}

// Records an escaping `lambda` `(bnd body)` in `esclams` (slot 6) for deferred nested effect analysis.
func xaFncapStEsclam(st any, nbnd any, lbody any) any {
	return []any{
		nth(0, st),
		nth(1, st),
		nth(2, st),
		nth(3, st),
		nth(4, st),
		nth(5, st),
		alCons([]any{nbnd, lbody}, nth(6, st)),
		nth(7, st),
		nth(8, st),
		nth(9, st),
		nth(10, st),
		nth(11, st),
		nth(12, st),
	}
}

// Records a user function passed as a parallel worker (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) for
// purity verification.
func xaFncapStPmapfn(st any, nm any) any {
	np := xaFncapAddCap(nm, nth(7, st))
	return []any{
		nth(0, st),
		nth(1, st),
		nth(2, st),
		nth(3, st),
		nth(4, st),
		nth(5, st),
		nth(6, st),
		np,
		nth(8, st),
		nth(9, st),
		nth(10, st),
		nth(11, st),
		nth(12, st),
	}
}

// Records an inline lambda passed as a parallel worker in `pmaplams` (slot 8) for worker-purity verification.
func xaFncapStPmaplam(st any, nbnd any, lbody any) any {
	return []any{
		nth(0, st),
		nth(1, st),
		nth(2, st),
		nth(3, st),
		nth(4, st),
		nth(5, st),
		nth(6, st),
		nth(7, st),
		alCons([]any{nbnd, lbody}, nth(8, st)),
		nth(9, st),
		nth(10, st),
		nth(11, st),
		nth(12, st),
	}
}

// Sets bitmask flags in `hasu` (slot 10): bit 1 marks real uniqueness/arena use, bit 2 marks a typed
// `let`/`let*`/`lambda`/`bind` annotation wrapper requiring `xa-gtyp-check-mod-lim` and post-typecheck stripping.
func xaFncapStUniqBit(st any, bit any) any {
	old := nth(10, st)
	if ((old & bit) == bit) {
		return st
	} else {
		return []any{
			nth(0, st),
			nth(1, st),
			nth(2, st),
			nth(3, st),
			nth(4, st),
			nth(5, st),
			nth(6, st),
			nth(7, st),
			nth(8, st),
			nth(9, st),
			(old | bit),
			nth(11, st),
			nth(12, st),
		}
	}
}

// Sets bit 1 of `hasu` (slot 10) when `__xa_uniq`, `with-arena`, or a `!T` lambda param is encountered to
// trigger uniqueness checking.
func xaFncapStUniq(st any) any {
	return xaFncapStUniqBit(st, 1)
}

// Parses a raw parameter type as an explicit effect-annotated `(fn (A ...) R eff)` (unwrapping `(? ...)`), returning `("eff" mask evars)` or `nil`.
func xaFncapRawtFnEff(rawt any) any {
	if (pairp(rawt) &&
		alTruthy(xaProperListP(rawt)) &&
		symbolp(alHead(rawt)) &&
		alEqual(stringDowncase(alStr(alHead(rawt))), "?") &&
		alEqual(xaListLen(alTail(rawt)), 1)) {
		return xaFncapRawtFnEff(nth(1, rawt))
	} else if (pairp(rawt) &&
		alTruthy(xaProperListP(rawt)) &&
		symbolp(alHead(rawt)) &&
		alEqual(stringDowncase(alStr(alHead(rawt))), "or")) {
		return xaFncapRawtOrFnEff(alTail(rawt))
	} else if (pairp(rawt) &&
		alTruthy(xaProperListP(rawt)) &&
		symbolp(alHead(rawt)) &&
		alEqual(stringDowncase(alStr(alHead(rawt))), "fn") &&
		alEqual(xaListLen(alTail(rawt)), 3)) {
		return xaParseFnTypeEff(nth(3, rawt), nil, nil)
	} else {
		return nil
	}
}

// True when a raw union member without an explicit `(fn ... eff)` annotation may still hold an unannotated callable
// (`any`, bare `fn`/`function`, effect-less `(fn ...)`/`(function ...)`, or a nullable wrapper around one).
func xaFncapRawtMayBeFnP(rawt any) any {
	if (rawt == nil) {
		return nil
	} else if symbolp(rawt) {
		return xaStrIn(stringDowncase(alStr(rawt)), "any", "fn", "function")
	} else if (pairp(rawt) && alTruthy(xaProperListP(rawt)) && symbolp(alHead(rawt))) {
		hs := stringDowncase(alStr(alHead(rawt)))
		if alTruthy(xaStrIn(hs, "fn", "function")) {
			return true
		} else if (alEqual(hs, "?") && alEqual(xaListLen(alTail(rawt)), 1)) {
			return xaFncapRawtMayBeFnP(nth(1, rawt))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Worker of `xa-fncap-rawt-or-fn-eff` joining the effects of every effect-annotated callable member in a union,
// returning `nil` (opaque callable) if any member may hold an unannotated callable or if no member carries an effect.
func xaFncapRawtOrFnEffLoop(ms any, found any, mask any, evs any) any {
	if (pairp(ms) == nil) {
		if alTruthy(found) {
			return []any{"eff", mask, evs}
		} else {
			return nil
		}
	} else {
		m := alHead(ms)
		pe := xaFncapRawtFnEff(m)
		if (!(pe == nil)) {
			return xaFncapRawtOrFnEffLoop(alTail(ms), true, (mask | nth(1, pe)), xaFncapUnionCaps(nth(2, pe), evs))
		} else if alTruthy(xaFncapRawtMayBeFnP(m)) {
			return nil
		} else {
			return xaFncapRawtOrFnEffLoop(alTail(ms), found, mask, evs)
		}
	}
}

// Returns the joined effect spec of all effect-annotated `(fn ...)` members of a union annotation, or `nil` when any
// member is an unannotated callable (`any`/`fn`/effect-less `(fn ...)`) so impure union arms cannot masquerade as pure.
func xaFncapRawtOrFnEff(ms any) any {
	return xaFncapRawtOrFnEffLoop(ms, nil, 0, nil)
}

// Builds initial lexical binding map `bnd0` mapping each parameter to `("eff" mask evars)` if effect-annotated,
// to `("eff" mask evars "cont")` if it is a CONTAINER of effect-polymorphic callbacks, else `t`. A `"cont"`
// entry is read only by the effect-tracking test (`xa-fncap-eff-tracked-p`): every escape rule keeps
// ignoring it, because merely projecting a callback out of such a parameter is not an escape.
// Binds `nm` to `val` in `bnd`, recording `" ?has_eff_bnd"` whenever `val` carries an effect or tracked status.
func xaFncapPutBnd(nm any, val any, bnd any) any {
	if alEq(val, true) {
		return xaAvlPut(nm, true, bnd)
	} else {
		return xaAvlPut(" ?has_eff_bnd", true, xaAvlPut(nm, val, bnd))
	}
}

// Seeds the capability scanner's lexical binding map `bnd` from function parameters with effect-annotated entries marked.
func xaFncapInitBnd(params any, rawps any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		nm := alStr(alHead(params))
		rt := func() any { if pairp(rawps) { return alHead(rawps) }; return nil }()
		pe := xaFncapRawtFnEff(rt)
		ce := func() any { if (pe == nil) { return xaFncapRawtContEff(rt) }; return nil }()
		rnext := func() any { if pairp(rawps) { return alTail(rawps) }; return nil }()
		return xaFncapInitBnd(
			alTail(params),
			rnext,
			xaFncapPutBnd(
				nm,
				func() any {
					if (!(pe == nil)) {
						return pe
					} else if (!(ce == nil)) {
						return ce
					} else {
						return true
					}
				}(),
				acc,
			),
		)
	}
}

// Effect spec of a parameter whose effect-polymorphic callbacks sit inside a container type
// (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`), tagged `"cont"`, or `nil` when it carries none or when any
// other slot of it could hold an unannotated callable (`xa-fncap-rawt-calls-eff-p`), which a projection could read.
func xaFncapRawtContEff(rawt any) any {
	pe := xaFncapRawtArgEff(rawt)
	if (pairp(pe) && (!(nth(2, pe) == nil)) && alTruthy(xaFncapRawtCallsEffP([]any{rawt}))) {
		return []any{"eff", nth(1, pe), nth(2, pe), "cont"}
	} else {
		return nil
	}
}

// Extends `bnd` with lambda parameters from `rawps` as plain opaque bindings, never trusting a `(fn ... eff)`
// annotation on them: nothing verifies what a caller passes to a lambda, so calling one must stay an `ind`/`!dyn` call.
func xaFncapBindLamParams(rawps any, bnd any) any {
	if (rawps == nil) {
		return bnd
	} else {
		p := alHead(rawps)
		if (pairp(p) && symbolp(alHead(p)) && pairp(alTail(p))) {
			return xaFncapBindLamParams(alTail(rawps), xaAvlPut(alStr(alHead(p)), true, bnd))
		} else if symbolp(p) {
			return xaFncapBindLamParams(alTail(rawps), xaAvlPut(alStr(p), true, bnd))
		} else {
			return xaFncapBindLamParams(alTail(rawps), bnd)
		}
	}
}

// True when `ps` is a proper list of plain 2-element `(param type)` pairs with no `&rest`, refinements, or
// `error` parameter shadowing the builtin `error`.
func xaFncapStubParamsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (pairp(p) &&
			alTruthy(xaProperListP(p)) &&
			alEqual(xaListLen(p), 2) &&
			symbolp(alHead(p)) &&
			(!(alEqual(stringDowncase(alStr(alHead(p))), "error"))) &&
			(!(alEqual(stringDowncase(alStr(alHead(p))), "&rest")))) {
			return xaFncapStubParamsOkP(alTail(ps))
		} else {
			return nil
		}
	}
}

// True when `val` is a literal 5-element `(lambda ((p0 T0) ...) -> R (error "<msg>"))` stub with no header
// contracts/refinements and unshadowed builtin `error` (not in `bnd`, `funs`, or its own parameters), so its
// declared effect annotation stays sound even under `--no-typecheck`.
func xaFncapPureErrLamP(val any, bnd any, funs any) any {
	return alAnd(
		pairp(val),
		func() any {
			return alAnd(
				xaProperListP(val),
				func() any {
					return alAnd(
						alEqual(xaListLen(val), 5),
						func() any {
							return alAnd(
								symbolp(alHead(val)),
								func() any {
									return alAnd(
										alEqual(stringDowncase(alStr(alHead(val))), "lambda"),
										func() any {
											return alAnd(
												xaFncapStubParamsOkP(nth(1, val)),
												func() any {
													return alAnd(
														symbolp(nth(2, val)),
														func() any {
															return alAnd(
																alEqual(alStr(nth(2, val)), "->"),
																func() any {
																	return alAnd(
																		(xaSbHasP("error", bnd) == nil),
																		func() any {
																			return alAnd(
																				(xaSbHasP("error", funs) == nil),
																				func() any {
																					return func() any {
																						body := nth(4, val)
																						return alAnd(
																							pairp(body),
																							func() any {
																								return alAnd(
																									xaProperListP(body),
																									func() any {
																										return (alEqual(xaListLen(body), 2) &&
																											symbolp(alHead(body)) &&
																											alEqual(alStr(alHead(body)), "error") &&
																											stringp(nth(1, body)))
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
						},
					)
				},
			)
		},
	)
}

// Extracts an explicit `(fn ... eff)` effect annotation from a typed `let` binding's 3-arg `(__xa_uniq _ rhs (quote T))`
// RHS, trusting it only for a literal lambda whose body the checker itself walks (or an unshadowed pure
// `(error "<msg>")` stub when `--no-typecheck` is set), never for an opaque value.
func xaFncapLetBndPeff(b any, notc any, bnd any, funs any) any {
	if ((pairp(b) == nil) || (pairp(alTail(b)) == nil)) {
		return nil
	} else {
		rhs := nth(1, b)
		if (pairp(rhs) &&
			symbolp(alHead(rhs)) &&
			alEqual(alStr(alHead(rhs)), "__xa_uniq") &&
			pairp(alTail(rhs)) &&
			pairp(alTail(alTail(rhs))) &&
			pairp(alTail(alTail(alTail(rhs)))) &&
			pairp(nth(3, rhs)) &&
			alEqual(alHead(nth(3, rhs)), alSym("quote")) &&
			pairp(alTail(nth(3, rhs)))) {
			pe := xaFncapRawtFnEff(nth(1, nth(3, rhs)))
			val := nth(2, rhs)
			if (pairp(val) &&
				symbolp(alHead(val)) &&
				alEqual(stringDowncase(alStr(alHead(val))), "lambda") &&
				((notc == nil) ||
					((!(alEq(funs, alSym("no-funs")))) && alTruthy(xaFncapPureErrLamP(val, bnd, funs))))) {
				return pe
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Extends `bnd` with parallel `let` bindings, preserving typed `(fn ... eff)` annotations when typechecking is enabled.
func xaFncapBindLetBnds(bnds any, bnd any, notc any) any {
	if (bnds == nil) {
		return bnd
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b))) {
			nm := alStr(xaMacBndVar(b))
			pe := xaFncapLetBndPeff(b, notc, bnd, alSym("no-funs"))
			return xaFncapBindLetBnds(
				alTail(bnds),
				xaFncapPutBnd(nm, func() any { if (pe == nil) { return true }; return pe }(), bnd),
				notc,
			)
		} else {
			return xaFncapBindLetBnds(alTail(bnds), bnd, notc)
		}
	}
}

// Sequentially pushes `let*` initializer RHSs while extending `bnd` with explicit `(fn ... eff)` annotations when typechecking is enabled.
func xaFncapPushLetstarEff(bnds any, bnd any, stk any, notc any) any {
	if (bnds == nil) {
		return alCons(bnd, stk)
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) || (pairp(alTail(b)) == nil)) {
			return xaFncapPushLetstarEff(alTail(bnds), bnd, stk, notc)
		} else {
			s1 := alCons(alCons(nth(1, b), bnd), stk)
			nm := alStr(xaMacBndVar(b))
			pe := xaFncapLetBndPeff(b, notc, bnd, alSym("no-funs"))
			return xaFncapPushLetstarEff(
				alTail(bnds),
				xaFncapPutBnd(nm, func() any { if (pe == nil) { return true }; return pe }(), bnd),
				s1,
				notc,
			)
		}
	}
}

// Effect carried by a parameter whose EFFECT-POLYMORPHIC callbacks sit INSIDE a container
// (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`, `(tuple i64 (fn (A) R !e))`), so an effectful function
// may be built into such an argument exactly as it may be passed directly, bounded by the effect the call
// site instantiates. Only the argument-checking path uses this wider search; a parameter's own binding
// keeps the narrow `xa-fncap-rawt-fn-eff` reading, and a nominal effect argument such as `(Router !e)` is
// left to the precise generic checker.
func xaFncapRawtArgEff(rawt any) any {
	direct := xaFncapRawtFnEff(rawt)
	if (!(direct == nil)) {
		return direct
	} else if ((pairp(rawt) == nil) || (xaProperListP(rawt) == nil) || (symbolp(alHead(rawt)) == nil)) {
		return nil
	} else {
		hs := stringDowncase(alStr(alHead(rawt)))
		if alEqual(hs, "fn") {
			return nil
		} else {
			return xaFncapRawtArgEffList(alTail(rawt), nil)
		}
	}
}

// Returns the single EFFECT-POLYMORPHIC callback effect a container type's arguments agree on, `nil` when
// there is none, or `'multi` when two different ones appear (which no single positional effect can
// describe). Only an effect variable widens the escape rule: a container of concretely effectful callbacks
// keeps the historical "cannot escape as first-class value without !dyn" treatment.
func xaFncapRawtArgEffList(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return acc
	} else {
		pe := xaFncapRawtArgEff(alHead(xs))
		if alEq(pe, alSym("multi")) {
			return alSym("multi")
		} else if ((pe == nil) || (nth(2, pe) == nil)) {
			return xaFncapRawtArgEffList(alTail(xs), acc)
		} else if (acc == nil) {
			return xaFncapRawtArgEffList(alTail(xs), pe)
		} else if alEqual(acc, pe) {
			return xaFncapRawtArgEffList(alTail(xs), acc)
		} else {
			return alSym("multi")
		}
	}
}

// Collects `(idx . ("eff" mask evars))` entries for all effect-carrying parameters of `rawps`.
// Effect an argument at this parameter must satisfy. A direct `(fn ... eff)` annotation always counts; a
// container's element effect counts only when the callee itself declares every effect variable it names,
// because only then can the callee propagate that effect to its own caller.
func xaFncapParamEff(rawt any, decl any) any {
	direct := xaFncapRawtFnEff(rawt)
	if (!(direct == nil)) {
		return direct
	} else {
		pe := xaFncapRawtArgEff(rawt)
		if (pairp(pe) && alTruthy(xaFncapEvarsAllInP(nth(2, pe), decl))) {
			return pe
		} else {
			return nil
		}
	}
}

// Tests whether every effect variable name in `evs` is declared in `target`.
func xaFncapEvarsAllInP(evs any, target any) any {
	if (evs == nil) {
		return true
	} else if (stringp(alHead(evs)) && alTruthy(xaStrInListP(alHead(evs), target))) {
		return xaFncapEvarsAllInP(alTail(evs), target)
	} else {
		return nil
	}
}

// Collect declared effect-parameter indices for a generic function signature.
func xaFncapEffParamsLoop(rawps any, idx any, decl any, acc any) any {
	if (rawps == nil) {
		return reverse(acc)
	} else {
		pe := xaFncapParamEff(alHead(rawps), decl)
		return xaFncapEffParamsLoop(
			alTail(rawps),
			(idx + 1),
			decl,
			func() any { if (pe == nil) { return acc }; return alCons(alCons(idx, pe), acc) }(),
		)
	}
}

// Looks up the list of effect-annotated `(idx . eff)` parameters for `callee` from `stypes` (`nil` if none).
func xaFncapCalleeEffParams(callee any, stypes any) any {
	if (stypes == nil) {
		return nil
	} else {
		ghit := xaSbGetVal(alCat(" ?gfn:", callee), stypes)
		if (ghit == nil) {
			return nil
		} else {
			return xaFncapEffParamsLoop(alHead(ghit), 0, xaSbGetVal(alCat(" ?fneffdecl:", callee), stypes), nil)
		}
	}
}

// Returns the `("eff" mask evars)` spec for positional index `idx` from an `eps` alist, or `nil`.
func xaFncapEffParamAt(idx any, eps any) any {
	if (eps == nil) {
		return nil
	} else if alEqual(alHead(alHead(eps)), idx) {
		return alTail(alHead(eps))
	} else {
		return xaFncapEffParamAt(idx, alTail(eps))
	}
}

// Checks whether `bnd` binds `nm` to an unshadowed effect-annotated parameter `("eff" mask evars)`, returning it or `nil`.
// A `"cont"` container binding is deliberately NOT returned here: projecting a callback out of a container
// is not a call of it and not an escape of it, so every caller of this lookup keeps its previous behavior.
func xaFncapBndPeff(nm any, bnd any) any {
	pe := xaFncapBndPeffAny(nm, bnd)
	if ((!(pe == nil)) && (xaNthSafe(3, pe) == nil)) {
		return pe
	} else {
		return nil
	}
}

// Same lookup as `xa-fncap-bnd-peff`, but container (`"cont"`) bindings count too: used only to decide
// whether a dynamic call target is effect-tracked.
func xaFncapBndPeffAny(nm any, bnd any) any {
	bh := xaAvlGet(nm, bnd)
	if ((!(bh == nil)) && pairp(alTail(bh)) && alEqual(alHead(alTail(bh)), "eff")) {
		return alTail(bh)
	} else {
		return nil
	}
}

// Builtins that read a callback back out of a container: the effect an effect-tracked container publishes
// travels with the element, so calling that element is still an accounted dynamic call.
func xaFncapProjBiP(bn any) any {
	return xaStrIn(
		bn,
		"car",
		"cdr",
		"at",
		"vec-ref",
		"pvec-get",
		"get",
		"get-or",
		"map-get",
		"map-get-or",
		"vec-get-or",
		"pvec-get-or",
		"list-head-or",
		"first",
		"second",
		"third",
		"last",
		"rest",
	)
}

// True when module function `fn` publishes an effect variable in its declared return type, EVERY such variable
// also occurs in one of its parameter types, and every callable slot of that return type is an effect-annotated
// function type (`xa-fncap-rawt-calls-eff-p`), so whatever a projection reads out of the result carries an effect
// the call site binds from an argument (a generated `Router-routes` field accessor, say). A return effect variable
// no parameter mentions is bound by nothing at a call site (`(def (get-h !e) ((r any)) -> (fn (map) map !e) ...)`),
// and an `any` or effect-less slot (`(pair (fn (i64) i64 !e) any)`) charges no effect, so neither makes a dynamic
// call through the result effect-tracked.
func xaFncapFnRetEvarsP(fn any, stypes any) any {
	ghit := func() any { if (stypes == nil) { return nil }; return xaSbGetVal(alCat(" ?gfn:", fn), stypes) }()
	if (ghit == nil) {
		return nil
	} else {
		revs := xaFncapRawtEvars([]any{alTail(ghit)}, nil)
		return alAnd(
			(!(revs == nil)),
			func() any {
				return alAnd(
					xaFncapEvarsAllInP(revs, xaFncapRawtEvars(alHead(ghit), nil)),
					func() any {
						return xaFncapRawtCallsEffP([]any{alTail(ghit)})
					},
				)
			},
		)
	}
}

// True when every component of the raw types in worklist `stk` that can hold a callable is a function type with an
// explicit effect annotation. Scalars qualify; `any`, a bare `fn`, an effect-less `(fn (A) R)`, a bare container
// name, a type parameter and a nominal type do not, since a call through such a slot charges no known effect.
func xaFncapRawtCallsEffP(stk any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if numberp(x) {
			return xaFncapRawtCallsEffP(rem)
		} else if symbolp(x) {
			if alTruthy(xaFncapRawtScalarP(stringDowncase(alStr(x)))) {
				return xaFncapRawtCallsEffP(rem)
			} else {
				return nil
			}
		} else if ((pairp(x) == nil) || (xaProperListP(x) == nil) || (symbolp(alHead(x)) == nil)) {
			return nil
		} else {
			hs := stringDowncase(alStr(alHead(x)))
			if alEqual(hs, "fn") {
				if (xaFncapRawtFnEff(x) == nil) {
					return nil
				} else {
					return xaFncapRawtCallsEffP(rem)
				}
			} else if alTruthy(xaStrIn(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "map", "future")) {
				return xaFncapRawtCallsEffP(xaRevPrepend(alTail(x), rem))
			} else if alTruthy(xaFncapRawtScalarP(hs)) {
				return xaFncapRawtCallsEffP(rem)
			} else {
				return nil
			}
		}
	}
}

// Base type names whose values are never callable (numbers, strings, symbols, actor handles, strbuf, packed vectors).
func xaFncapRawtScalarP(s any) any {
	return alOr(
		xaStrIn(
			s,
			"i64",
			"f64",
			"f32",
			"i32",
			"u8",
			"bool",
			"str",
			"sym",
			"nil",
			"slice",
			"strbuf",
			"ext-bytes",
			"mut-bytes",
			"pid",
		),
		func() any {
			return xaStrIn(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
		},
	)
}

// Collects the effect variables a worklist of raw types passes as NOMINAL effect arguments (the `!e` of
// `(r (Router !e))` or `(r (Router (!e !io)))`). A function type's own effect slot is skipped: the typed-effect
// argument checks already cover a callback passed there, while nothing outside the type checker sees a nominal arg.
func xaFncapRawtNomEvars(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			ev := xaEffTokenName(x)
			return xaFncapRawtNomEvars(
				rem,
				func() any { if stringp(ev) { return xaFncapAddCap(ev, acc) }; return acc }(),
			)
		} else if ((pairp(x) == nil) || (xaProperListP(x) == nil)) {
			return xaFncapRawtNomEvars(rem, acc)
		} else if (symbolp(alHead(x)) && alEqual(stringDowncase(alStr(alHead(x))), "fn")) {
			ps := xaNthSafe(1, x)
			r1 := alCons(xaNthSafe(2, x), rem)
			return xaFncapRawtNomEvars(
				func() any { if alTruthy(xaProperListP(ps)) { return xaRevPrepend(ps, r1) }; return r1 }(),
				acc,
			)
		} else if alTruthy(xaEffListTargP(x)) {
			return xaFncapRawtNomEvars(xaRevPrepend(x, rem), acc)
		} else {
			return xaFncapRawtNomEvars(xaRevPrepend(alTail(x), rem), acc)
		}
	}
}

// True when module function `fn` declares an effect variable that one of its parameters takes as a nominal
// effect argument (`(r (Router !e))`). Only a DIRECT call lets the type checker instantiate that variable from
// the argument and charge the caller for it, so a `funcall`/`apply`/`spawn` naming `fn` is an unaccounted
// dynamic call (`(funcall dispatch io-router req)` would otherwise run the `!io` handler uncharged).
func xaFncapFnNomEvarsP(fn any, stypes any) any {
	ghit := func() any { if (stypes == nil) { return nil }; return xaSbGetVal(alCat(" ?gfn:", fn), stypes) }()
	return ((!(ghit == nil)) &&
		(!(xaSbGetVal(alCat(" ?fneffdecl:", fn), stypes) == nil)) &&
		(!(xaFncapRawtNomEvars(alHead(ghit), nil) == nil)))
}

// Tests whether a dynamic call target expression is EFFECT-TRACKED: an effect-annotated binding, a
// projection out of one (seen through a `__xa_uniq` binder tag), an ADT `match` field read whose accessor would be
// tracked (the checker types the binder as that accessor call), or a call to a function whose declared return type
// publishes an effect variable.
// The effect checker already charges the caller for such a call, so it is not the unaccounted `any`-typed
// dynamic call that `!dyn` isolation exists to catch; `xa-fncap-pass2-loop` exempts it.
func xaFncapEffTrackedP(e any, bnd any, stypes any, depth any) any {
	if (depth > 8) {
		return nil
	} else if symbolp(e) {
		bh := xaAvlGet(alStr(e), bnd)
		return ((!(bh == nil)) &&
			(alEq(alTail(bh), alSym("tracked-val")) || (!(xaFncapBndPeffAny(alStr(e), bnd) == nil))))
	} else if ((pairp(e) == nil) ||
		(xaProperListP(e) == nil) ||
		(symbolp(alHead(e)) == nil) ||
		(pairp(alTail(e)) == nil)) {
		return nil
	} else if (!(xaSbHasP(alStr(alHead(e)), bnd) == nil)) {
		return nil
	} else if alTruthy(xaTrdynDynmCalleeP(e)) {
		return true
	} else if (alEqual(alStr(alHead(e)), "__xa_uniq") && pairp(alTail(alTail(e)))) {
		spec := xaGtypMfldSpec(alTail(e))
		return alOr(
			alAnd((!(spec == nil)), func() any { return xaFncapFnRetEvarsP(alStr(alHead(spec)), stypes) }),
			func() any {
				return xaFncapEffTrackedP(nth(2, e), bnd, stypes, (depth + 1))
			},
		)
	} else {
		hn := stringDowncase(alStr(alHead(e)))
		if alTruthy(xaFncapFnRetEvarsP(hn, stypes)) {
			return true
		} else if alEqual(xaBiName(hn), "nth") {
			return xaFncapEffTrackedP(xaNthSafe(2, e), bnd, stypes, (depth + 1))
		} else if alTruthy(xaFncapProjBiP(xaBiName(hn))) {
			return xaFncapEffTrackedP(nth(1, e), bnd, stypes, (depth + 1))
		} else {
			return nil
		}
	}
}

// Marks `bnd` as being OUTSIDE the enclosing function's return position, so an effect-polymorphic value
// escaping here is not covered by the declared return type's effect variables. Only a function whose return
// type publishes an effect variable pays for the marker, so the common path allocates nothing.
func xaFncapNoret(bnd any, effctx any) any {
	if ((xaNthSafe(4, effctx) == nil) || (!(xaSbHasP(" ?noret", bnd) == nil))) {
		return bnd
	} else {
		return xaAvlPut(" ?noret", true, bnd)
	}
}

// Pure constructors that build the returned value itself (including the in-place field update a generated
// struct updater emits): return-position status propagates into their arguments and into nothing else, so a
// callback reaching the return value through one of them is still published by the declared return type.
// `values` is excluded on purpose: nothing here says WHICH component a callback lands in, and C2's
// `(values (NoBox 0) (vec-set slot 0 f))` hides `f` in the component that publishes no effect.
func xaFncapRetCtorP(hn any, bnd any) any {
	return alAnd(
		(xaSbHasP(hn, bnd) == nil),
		func() any {
			return xaStrIn(
				xaBiName(hn),
				"list",
				"vec",
				"__xa_vec_lit",
				"cons",
				"tuple",
				"pair",
				"vec-set",
				"put",
				"map-put",
				"__xa_raw_i64_struct",
				"__xa_raw_f64_struct",
			)
		},
	)
}

// Fast-guarded wrapper around `xa-fncap-eff-tracked-p` skipping the walk when neither `bnd` has effect-tracked
// bindings nor the module declares any return-effect-polymorphic functions.
func xaFncapEffTrackedCtxP(rhs any, bnd any, effctx any) any {
	idx := xaNthSafe(6, effctx)
	if ((!(idx == nil)) && (alAt(idx, 3) == nil) && (xaSbHasP(" ?has_eff_bnd", bnd) == nil)) {
		return xaTrdynDynmCalleeP(rhs)
	} else {
		return xaFncapEffTrackedP(rhs, bnd, nth(0, effctx), 0)
	}
}

// Binding value a `let`/`let*` name takes in the capability scanner: a trusted explicit `(fn ... eff)`
// annotation when there is one, `'tracked-val` when the initializer is an effect-tracked projection (so
// calling the name later stays an accounted dynamic call), else an opaque `t`.
func xaFncapLetBndVal(b any, rhs any, bnd any, funs any, effctx any) any {
	pe := xaFncapLetBndPeff(b, xaNthSafe(3, effctx), bnd, funs)
	if (!(pe == nil)) {
		return pe
	} else if alTruthy(xaFncapEffTrackedCtxP(rhs, bnd, effctx)) {
		return alSym("tracked-val")
	} else {
		return true
	}
}

// Verifies every effect variable in `evars` is declared in `effdecl-set` on `curfn`, raising a capability error if missing.
func xaFncapChkEvarsDecl(evars any, effdeclSet any, curfn any, what any) any {
	if (evars == nil) {
		return true
	} else if ((!(effdeclSet == nil)) && alTruthy(xaSbHasP(alHead(evars), effdeclSet))) {
		return xaFncapChkEvarsDecl(alTail(evars), effdeclSet, curfn, what)
	} else {
		panic(alCat("Capability error in ", alCat(curfn, alCat(": ", alCat(what, alCat(" requires effect !", alCat(alHead(evars), alCat(" not declared on ", curfn))))))))
	}
}

// Formats a capability bitmask as `()`, `!cap`, or `(!c1 !c2 ...)` for effect error diagnostics.
func xaFncapFmtMaskLoop(cs any, acc any) any {
	if (cs == nil) {
		return alCat(acc, ")")
	} else {
		sep := func() any { if alEqual(alLen(acc), 1) { return "" }; return " " }()
		return xaFncapFmtMaskLoop(alTail(cs), alCat(acc, alCat(sep, alCat("!", alHead(cs)))))
	}
}

// Formats a capability bitmask into readable surface syntax (`()`, `!io`, `(!io !fs)`).
func xaFncapFmtMask(mask any) any {
	if alEqual(mask, 0) {
		return "()"
	} else {
		cs := xaMaskToCaps(mask)
		if (alTail(cs) == nil) {
			return alCat("!", alHead(cs))
		} else {
			return xaFncapFmtMaskLoop(cs, "(")
		}
	}
}

// Tests whether any effect variable in `evs` appears in `target-list`.
func xaFncapAnyInListP(evs any, targetList any) any {
	if ((evs == nil) || (targetList == nil)) {
		return nil
	} else if alTruthy(xaStrInListP(alHead(evs), targetList)) {
		return true
	} else {
		return xaFncapAnyInListP(alTail(evs), targetList)
	}
}

// Classifies higher-order builtins (`spawn`=0, `xa-try`=1, `pmap`=2, `funcall`/`apply`=3, `pmap-vec`=4,
// `pfold`=5, `__xa_future`=6, `__xa_par_run`=7), stripping `__xa_b_` builtin aliases.
func xaFncapHoKind(hn0 any) any {
	hn := xaBiName(hn0)
	if (alLen(hn) < 4) {
		return nil
	} else {
		__xar_case_k := alAt(hn, 0)
		switch __xar_case_k {
		case 95:
			if alEqual(hn, "__xa_future") {
				return 6
			} else if alEqual(hn, "__xa_par_run") {
				return 7
			} else {
				return nil
			}
		case 97:
			if alEqual(hn, "apply") {
				return 3
			} else {
				return nil
			}
		case 102:
			if alEqual(hn, "funcall") {
				return 3
			} else {
				return nil
			}
		case 109:
			if alEqual(hn, "map-fold") {
				return 3
			} else {
				return nil
			}
		case 112:
			if alEqual(hn, "pmap") {
				return 2
			} else if alEqual(hn, "pmap-vec") {
				return 4
			} else if alEqual(hn, "pfold") {
				return 5
			} else {
				return nil
			}
		case 115:
			if alEqual(hn, "spawn") {
				return 0
			} else {
				return nil
			}
		case 120:
			if alEqual(hn, "xa-try") {
				return 1
			} else {
				return nil
			}
		default:
			return nil
		}
	}
}

// Returns the capability required directly by a higher-order op (`"actors"` for `spawn`/`pmap`, `"try"` for `xa-try`).
func xaFncapHoReq(kind any) any {
	if (alEqual(kind, 0) || alEqual(kind, 2)) {
		return "actors"
	} else if alEqual(kind, 1) {
		return "try"
	} else {
		return nil
	}
}

// Recognizes an inline `(lambda ...)` argument so higher-order calls can analyze its body directly.
func xaFncapIsInlineLamP(x any) any {
	return (pairp(x) && symbolp(alHead(x)) && alEqual(alStr(alHead(x)), "lambda") && pairp(alTail(x)))
}

// Identifies parallel worker forms (`pmap`, `pmap-vec`, `pfold`, `__xa_future`, `__xa_par_run`) whose
// worker must be pure.
func xaFncapPureWorkerKindP(kind any) any {
	return (alEqual(kind, 2) ||
		alEqual(kind, 4) ||
		alEqual(kind, 5) ||
		alEqual(kind, 6) ||
		alEqual(kind, 7))
}

// Validates a worker argument passed to a parallel form, rejecting effectful builtins and `extern-c` foreign
// functions (`stypes`) and recording user fns/lambdas for purity checks.
func xaFncapScanPureArg(targ any, kind any, bnd any, funs any, stypes any, st any, sr any) any {
	if (symbolp(targ) && (xaSbHasP(alStr(targ), bnd) == nil)) {
		tn := alStr(targ)
		if alTruthy(xaSbHasP(tn, funs)) {
			return alCons(xaFncapStPmapfn(st, tn), sr)
		} else {
			extP := xaExternCP(tn, stypes)
			rc := func() any { if alTruthy(extP) { return "ffi" }; return xaOpRequiredCap(tn) }()
			thk := func() any { if alTruthy(extP) { return nil }; return xaFncapHoKind(tn) }()
			if (!(rc == nil)) {
				panic(func() any { if alEqual(kind, 2) { return "Capability error: pmap worker function must be pure" }; return "Capability error: worker function must be pure" }())
			} else if (alEqual(thk, 4) || alEqual(thk, 5) || alEqual(thk, 6) || alEqual(thk, 7)) {
				panic(alCat("Capability error: ", alCat(tn, " cannot be used as first-class value (worker purity requires direct call)")))
			} else if alEqual(thk, 2) {
				panic("Capability error: indirect pmap call cannot verify worker purity")
			} else if ((!(thk == nil)) || (xaBuiltinInfo(tn) == nil)) {
				return alCons(xaFncapStPmaplam(st, bnd, []any{[]any{alSym("funcall"), nil}}), sr)
			} else {
				return alCons(st, sr)
			}
		}
	} else if (symbolp(targ) && (!(xaFncapBndPeff(alStr(targ), bnd) == nil))) {
		pe := xaFncapBndPeff(alStr(targ), bnd)
		if (alEqual(nth(1, pe), 0) && (nth(2, pe) == nil)) {
			return alCons(st, sr)
		} else {
			panic(func() any { if alEqual(kind, 2) { return "Capability error: pmap worker function must be pure" }; return "Capability error: worker function must be pure" }())
		}
	} else if alTruthy(xaFncapIsInlineLamP(targ)) {
		lh := xaParseLambdaHdr(alTail(targ))
		_lhok := xaChkLamHdrTypes(lh)
		nbnd := xaSymSetAddList(nth(1, lh), bnd)
		lbody := nth(4, lh)
		st1 := func() any { if alTruthy(xaUqPsHasUniqP(nth(0, lh))) { return xaFncapStUniq(st) }; return st }()
		st2 := func() any { if (alTruthy(xaPureTypedBinderP(nth(0, lh))) || alTruthy(nth(2, lh))) { return xaFncapStUniqBit(st1, 2) }; return st1 }()
		return alCons(xaFncapStPmaplam(st2, nbnd, lbody), sr)
	} else {
		return alCons(xaFncapStPmaplam(st, bnd, []any{[]any{alSym("funcall"), nil}}), alCons(alCons(targ, bnd), sr))
	}
}

// Scans every thunk inside `(__xa_par_vec ...)` for `par-let` worker purity.
func xaFncapScanParVec(elems any, kind any, bnd any, funs any, stypes any, st any, sr any) any {
	if (elems == nil) {
		return alCons(st, sr)
	} else {
		res := xaFncapScanPureArg(alHead(elems), kind, bnd, funs, stypes, st, sr)
		return xaFncapScanParVec(alTail(elems), kind, bnd, funs, stypes, alHead(res), alTail(res))
	}
}

// Analyzes higher-order calls (`spawn`, `xa-try`, `funcall`/`apply`, `pmap*`, `pfold`, `par-let`, `future`)
// for caps, indirection, and worker purity.
func xaFncapScanHo(kind any, args any, bnd any, rem any, funs any, st any, effctx any) any {
	st0 := xaFncapStCap(st, xaFncapHoReq(kind))
	nbd := xaFncapNoret(bnd, effctx)
	if (pairp(args) == nil) {
		if alEqual(kind, 7) {
			return xaFncapScanLoop(
				rem,
				funs,
				xaFncapStPmaplam(st0, bnd, []any{[]any{alSym("funcall"), nil}}),
				effctx,
			)
		} else {
			return xaFncapScanLoop(rem, funs, st0, effctx)
		}
	} else if alEqual(kind, 7) {
		a0 := alHead(args)
		if ((alTail(args) == nil) &&
			pairp(a0) &&
			symbolp(alHead(a0)) &&
			alEqual(alStr(alHead(a0)), "__xa_par_vec")) {
			pr := xaFncapScanParVec(alTail(a0), kind, bnd, funs, nth(0, effctx), st0, rem)
			return xaFncapScanLoop(alTail(pr), funs, alHead(pr), effctx)
		} else {
			return xaFncapScanLoop(
				xaPushExprsWith(nbd, rem, args),
				funs,
				xaFncapStPmaplam(st0, bnd, []any{[]any{alSym("funcall"), nil}}),
				effctx,
			)
		}
	} else if alEqual(kind, 5) {
		rest1 := alTail(args)
		if pairp(rest1) {
			sr0 := xaPushExprsWith(nbd, rem, alTail(rest1))
			p0 := xaFncapScanPureArg(alHead(args), kind, bnd, funs, nth(0, effctx), st0, sr0)
			p1 := xaFncapScanPureArg(alHead(rest1), kind, bnd, funs, nth(0, effctx), alHead(p0), alTail(p0))
			return xaFncapScanLoop(alTail(p1), funs, alHead(p1), effctx)
		} else {
			p0 := xaFncapScanPureArg(alHead(args), kind, bnd, funs, nth(0, effctx), st0, rem)
			return xaFncapScanLoop(alTail(p0), funs, alHead(p0), effctx)
		}
	} else if alTruthy(xaFncapPureWorkerKindP(kind)) {
		sr0 := xaPushExprsWith(nbd, rem, alTail(args))
		p0 := xaFncapScanPureArg(alHead(args), kind, bnd, funs, nth(0, effctx), st0, sr0)
		return xaFncapScanLoop(alTail(p0), funs, alHead(p0), effctx)
	} else {
		targ := alHead(args)
		sr := xaPushExprsWith(nbd, rem, alTail(args))
		if (symbolp(targ) && (!(xaFncapBndPeff(alStr(targ), bnd) == nil))) {
			pe := xaFncapBndPeff(alStr(targ), bnd)
			_evok := xaFncapChkEvarsDecl(nth(2, pe), nth(2, effctx), nth(1, effctx), alCat("calling ", alStr(targ)))
			return xaFncapScanLoop(sr, funs, xaFncapStEvars(xaFncapStMask(st0, nth(1, pe)), nth(2, pe)), effctx)
		} else if (symbolp(targ) && (xaSbHasP(alStr(targ), bnd) == nil)) {
			tn := alStr(targ)
			if alTruthy(xaSbHasP(tn, funs)) {
				return xaFncapScanLoop(
					sr,
					funs,
					xaFncapStCallee(
						func() any { if alTruthy(xaFncapFnNomEvarsP(tn, nth(0, effctx))) { return xaFncapStInd(st0) }; return st0 }(),
						tn,
					),
					effctx,
				)
			} else {
				extP := xaExternCP(tn, nth(0, effctx))
				rc := func() any { if alTruthy(extP) { return "ffi" }; return xaOpRequiredCap(tn) }()
				thk := func() any { if alTruthy(extP) { return nil }; return xaFncapHoKind(tn) }()
				if (!(rc == nil)) {
					if alEqual(thk, 2) {
						panic("Capability error: indirect pmap call cannot verify worker purity")
					} else {
						st1 := xaFncapStCap(st0, rc)
						st2 := func() any { if (alTruthy(extP) || (!(thk == nil))) { return xaFncapStInd(st1) }; return st1 }()
						return xaFncapScanLoop(sr, funs, st2, effctx)
					}
				} else if (alEqual(thk, 4) || alEqual(thk, 5) || alEqual(thk, 6) || alEqual(thk, 7)) {
					panic(alCat("Capability error: ", alCat(tn, " cannot be used as first-class value (worker purity requires direct call)")))
				} else if ((!(thk == nil)) || (xaBuiltinInfo(tn) == nil)) {
					return xaFncapScanLoop(sr, funs, xaFncapStInd(st0), effctx)
				} else {
					return xaFncapScanLoop(sr, funs, st0, effctx)
				}
			}
		} else if alTruthy(xaFncapIsInlineLamP(targ)) {
			lh := xaParseLambdaHdr(alTail(targ))
			_lhok := xaChkLamHdrTypes(lh)
			nbnd := xaSymSetAddList(nth(1, lh), bnd)
			lbody := nth(4, lh)
			st1 := func() any { if alTruthy(xaUqPsHasUniqP(nth(0, lh))) { return xaFncapStUniq(st0) }; return st0 }()
			st2 := xaFncapStUniqBit(
				st1,
				func() any { if (alTruthy(xaPureTypedBinderP(nth(0, lh))) || alTruthy(nth(2, lh))) { return 10 }; return 8 }(),
			)
			return xaFncapScanLoop(xaPushExprsWith(nbnd, sr, lbody), funs, st2, effctx)
		} else {
			return xaFncapScanLoop(
				alCons(alCons(targ, nbd), sr),
				funs,
				func() any {
					if (alEqual(kind, 3) &&
						(xaNthSafe(3, effctx) == nil) &&
						alTruthy(xaFncapEffTrackedCtxP(targ, bnd, effctx))) {
						return xaFncapStIndTracked(st0)
					} else {
						return xaFncapStInd(st0)
					}
				}(),
				effctx,
			)
		}
	}
}

// Checks direct call arguments against a callee's effect-annotated parameters, expanding an inline
// container constructor in an effect-checked position first so its elements are checked one by one.
func xaFncapScanEffArgs(callee any, args any, idx any, eps any, bnd any, funs any, stypes any, notc any, st any, sr any) any {
	ex := xaFncapExpandEffArgs(args, idx, eps, bnd, nil, nil, idx)
	return xaFncapScanEffArgsLoop(callee, alHead(ex), idx, alTail(ex), bnd, funs, stypes, notc, st, sr)
}

// Expands an inline container constructor sitting in an effect-checked argument position into its own
// elements (each inheriting the container's element effect), returning `(args . eps)` for one flat
// tail-recursive scan. The non-element parts of the constructor (a `put` receiver and key) follow the
// elements with no effect entry, so they are still scanned as ordinary arguments. Everything else is
// passed through unchanged.
func xaFncapExpandEffArgs(args any, idx any, eps any, bnd any, aacc any, eacc any, nidx any) any {
	if (args == nil) {
		return alCons(reverse(aacc), eacc)
	} else {
		a := alHead(args)
		pe := xaFncapEffParamAt(idx, eps)
		sp := func() any { if (pe == nil) { return nil }; return xaFncapContSplit(a, bnd) }()
		if (!(sp == nil)) {
			es := alHead(sp)
			os := alTail(sp)
			ne := xaListLen(es)
			return xaFncapExpandEffArgs(
				alTail(args),
				(idx + 1),
				eps,
				bnd,
				xaRevPrepend(os, xaRevPrepend(es, aacc)),
				xaFncapAllEffEps(es, nidx, pe, eacc),
				(nidx + (ne + xaListLen(os))),
			)
		} else {
			return xaFncapExpandEffArgs(
				alTail(args),
				(idx + 1),
				eps,
				bnd,
				alCons(a, aacc),
				func() any { if (pe == nil) { return eacc }; return alCons(alCons(nidx, pe), eacc) }(),
				(nidx + 1),
			)
		}
	}
}

// Worker of `xa-fncap-scan-eff-args` partitioning already-expanded call arguments into `targs` vs normal
func xaFncapScanEffArgsLoop(callee any, args any, idx any, eps any, bnd any, funs any, stypes any, notc any, st any, sr any) any {
	if (args == nil) {
		return alCons(st, sr)
	} else {
		a := alHead(args)
		pe := xaFncapEffParamAt(idx, eps)
		if (pe == nil) {
			return xaFncapScanEffArgsLoop(
				callee,
				alTail(args),
				(idx + 1),
				eps,
				bnd,
				funs,
				stypes,
				notc,
				st,
				alCons(alCons(a, bnd), sr),
			)
		} else {
			emask := nth(1, pe)
			eevars := nth(2, pe)
			ecnt := xaNthSafe(3, pe)
			if ((a == nil) || numberp(a) || stringp(a)) {
				return xaFncapScanEffArgsLoop(callee, alTail(args), (idx + 1), eps, bnd, funs, stypes, notc, st, sr)
			} else if alTruthy(xaFncapIsInlineLamP(a)) {
				lh := xaParseLambdaHdr(alTail(a))
				_lhok := xaChkLamHdrTypes(lh)
				nbnd := xaSymSetAddList(nth(1, lh), bnd)
				st1 := func() any { if alTruthy(xaUqPsHasUniqP(nth(0, lh))) { return xaFncapStUniq(st) }; return st }()
				st2 := func() any { if (alTruthy(xaPureTypedBinderP(nth(0, lh))) || alTruthy(nth(2, lh))) { return xaFncapStUniqBit(st1, 2) }; return st1 }()
				st3 := xaFncapStTarg(st2, []any{callee, emask, eevars, alSym("lam"), []any{nbnd, nth(4, lh)}, ecnt})
				return xaFncapScanEffArgsLoop(callee, alTail(args), (idx + 1), eps, bnd, funs, stypes, notc, st3, sr)
			} else if (symbolp(a) && (!(xaFncapBndPeff(alStr(a), bnd) == nil))) {
				st1 := xaFncapStTarg(
					st,
					[]any{callee, emask, eevars, alSym("peff"), xaFncapBndPeff(alStr(a), bnd), ecnt},
				)
				return xaFncapScanEffArgsLoop(callee, alTail(args), (idx + 1), eps, bnd, funs, stypes, notc, st1, sr)
			} else if (symbolp(a) && (xaSbHasP(alStr(a), bnd) == nil)) {
				sn := alStr(a)
				if alTruthy(xaSbHasP(sn, funs)) {
					return xaFncapScanEffArgsLoop(
						callee,
						alTail(args),
						(idx + 1),
						eps,
						bnd,
						funs,
						stypes,
						notc,
						func() any {
							if (!(xaFncapCalleeEffParams(sn, stypes) == nil)) {
								return xaFncapStTarg(
									xaFncapStCallee(xaFncapStInd(st), sn),
									[]any{callee, emask, eevars, alSym("dyn"), nil, ecnt},
								)
							} else if ((!(stypes == nil)) && (!(xaSbGetVal(alCat(" ?fneffdecl:", sn), stypes) == nil))) {
								return xaFncapStTarg(xaFncapStInd(st), []any{callee, emask, eevars, alSym("dyn"), nil, ecnt})
							} else {
								return xaFncapStTarg(st, []any{callee, emask, eevars, alSym("fn"), sn, ecnt})
							}
						}(),
						sr,
					)
				} else if (!(xaBuiltinInfo(xaBiName(sn)) == nil)) {
					extP := xaExternCP(sn, stypes)
					rc := func() any { if alTruthy(extP) { return "ffi" }; return xaOpRequiredCap(sn) }()
					thk := func() any { if alTruthy(extP) { return nil }; return xaFncapHoKind(sn) }()
					bm := func() any { if (rc == nil) { return 0 }; return xaCapOneMask(rc) }()
					if (alEqual(thk, 2) || alEqual(thk, 4) || alEqual(thk, 5) || alEqual(thk, 6) || alEqual(thk, 7)) {
						panic(alCat("Capability error: ", alCat(sn, " cannot be used as first-class value (worker purity requires direct call)")))
					} else if (!(thk == nil)) {
						return xaFncapScanEffArgsLoop(
							callee,
							alTail(args),
							(idx + 1),
							eps,
							bnd,
							funs,
							stypes,
							notc,
							xaFncapStTarg(
								xaFncapStMask(xaFncapStInd(st), bm),
								[]any{callee, emask, eevars, alSym("dyn"), nil, ecnt},
							),
							sr,
						)
					} else {
						return xaFncapScanEffArgsLoop(
							callee,
							alTail(args),
							(idx + 1),
							eps,
							bnd,
							funs,
							stypes,
							notc,
							xaFncapStTarg(st, []any{callee, emask, eevars, alSym("bi"), alCons(sn, bm), ecnt}),
							sr,
						)
					}
				} else {
					return xaFncapScanEffArgsLoop(
						callee,
						alTail(args),
						(idx + 1),
						eps,
						bnd,
						funs,
						stypes,
						notc,
						xaFncapStTarg(xaFncapStInd(st), []any{callee, emask, eevars, alSym("dyn"), nil, ecnt}),
						alCons(alCons(a, bnd), sr),
					)
				}
			} else {
				return xaFncapScanEffArgsLoop(
					callee,
					alTail(args),
					(idx + 1),
					eps,
					bnd,
					funs,
					stypes,
					notc,
					xaFncapStTarg(
						func() any { if ((notc == nil) && alTruthy(xaFncapEffTrackedP(a, bnd, stypes, 0))) { return xaFncapStIndTracked(st) }; return xaFncapStInd(st) }(),
						[]any{callee, emask, eevars, alSym("dyn"), nil, ecnt},
					),
					alCons(alCons(a, bnd), sr),
				)
			}
		}
	}
}

// Classifies an inline container constructor argument whose elements land in a parameter whose element
// type carries the callee's effect: `1` for a `list`/`vec` literal (every argument is an element), `2` for
// a `put`/`map-put` insertion (only the value is), `0` for anything else.
func xaFncapContKind(a any, bnd any) any {
	if ((pairp(a) == nil) ||
		(symbolp(alHead(a)) == nil) ||
		(xaProperListP(a) == nil) ||
		(pairp(alTail(a)) == nil) ||
		(!(xaSbHasP(alStr(alHead(a)), bnd) == nil))) {
		return 0
	} else {
		bn := xaBiName(alStr(alHead(a)))
		if alTruthy(xaStrIn(bn, "list", "vec", "__xa_vec_lit")) {
			return 1
		} else if (alTruthy(xaStrIn(bn, "put", "map-put")) && alEqual(xaListLen(alTail(a)), 3)) {
			return 2
		} else {
			return 0
		}
	}
}

// Recognizes an inline container constructor argument (`(list ...)`, `(vec ...)`, `#(...)`,
// `(put m k v)`) whose elements land in a parameter whose element type carries the callee's effect, so
// each element is checked against that effect instead of counting as an unconstrained escape.
func xaFncapContainerCtorP(a any, bnd any) any {
	return (xaFncapContKind(a, bnd) > 0)
}

// Tags each argument of a `list`/`vec` literal as an element candidate for `xa-fncap-cont-split-loop`.
func xaFncapContItems(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		return xaFncapContItems(alTail(xs), alCons(alCons(alHead(xs), true), acc))
	}
}

// Worklist flattening nested container constructors into `(elems . others)`: an item marked an element
// candidate becomes an element unless it is itself a container, in which case its own parts are queued.
// `n` bounds the work so a pathological literal cannot blow up the scan; exceeding it gives up (`nil`),
// which leaves the argument opaque exactly as before this expansion existed.
func xaFncapContSplitLoop(stk any, bnd any, elems any, others any, n any) any {
	if (stk == nil) {
		return alCons(reverse(elems), reverse(others))
	} else if (n > 512) {
		return nil
	} else {
		it := alHead(stk)
		x := alHead(it)
		rem := alTail(stk)
		k := xaFncapContKind(x, bnd)
		if alEqual(k, 1) {
			return xaFncapContSplitLoop(
				xaAppendFast(xaFncapContItems(alTail(x), nil), rem),
				bnd,
				elems,
				others,
				(n + 1),
			)
		} else if alEqual(k, 2) {
			as := alTail(x)
			return xaFncapContSplitLoop(
				alCons(alCons(nth(0, as), nil), alCons(alCons(nth(1, as), nil), alCons(alCons(nth(2, as), true), rem))),
				bnd,
				elems,
				others,
				(n + 1),
			)
		} else if (alTail(it) == nil) {
			return xaFncapContSplitLoop(rem, bnd, elems, alCons(x, others), (n + 1))
		} else {
			return xaFncapContSplitLoop(rem, bnd, alCons(x, elems), others, (n + 1))
		}
	}
}

// Splits a container-constructor argument into the element expressions that inherit the parameter's
// element effect and the remaining sub-expressions that stay ordinary arguments, flattening nested
// containers so `(list (list io-fn))` and `(put (make-map) "k" io-fn)` are checked element by element.
// Returns `(elems . others)`, or `nil` when the argument is not a container constructor.
func xaFncapContSplit(a any, bnd any) any {
	if (xaFncapContainerCtorP(a, bnd) == nil) {
		return nil
	} else {
		return xaFncapContSplitLoop([]any{alCons(a, true)}, bnd, nil, nil, 0)
	}
}

// Prepends onto `acc` a positional effect entry for EVERY element of a container constructor, each
// carrying the element effect `pe` of the parameter the container flows into, tagged `"cont"` so the
// module-wide laundering check can tell a closure built into a container from one passed directly.
func xaFncapAllEffEps(xs any, idx any, pe any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaFncapAllEffEps(
			alTail(xs),
			(idx + 1),
			pe,
			alCons(alCons(idx, []any{"eff", nth(1, pe), nth(2, pe), "cont"}), acc),
		)
	}
}

// Returns `(name . eps)` when the target of a `funcall`/`apply`/`spawn` is an unshadowed user function with
// effect-typed callback parameters (whose arguments must be checked like a direct call's), else `nil`.
func xaFncapCbTarget(args any, bnd any, funs any, stypes any) any {
	if (pairp(args) &&
		symbolp(alHead(args)) &&
		(!(alHead(args) == nil)) &&
		(xaSbHasP(alStr(alHead(args)), bnd) == nil)) {
		tn := alStr(alHead(args))
		if alTruthy(xaSbHasP(tn, funs)) {
			eps := xaFncapCalleeEffParams(tn, stypes)
			if (eps == nil) {
				return nil
			} else {
				return alCons(tn, eps)
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Records an unchecked dynamic (`'dyn`, plus `ind`) argument for every effect-typed parameter at index >= `from`
// (the ones an `apply`/`spawn` feeds from a runtime list).
func xaFncapDynEffParams(callee any, eps any, from any, st any) any {
	if (eps == nil) {
		return st
	} else if (alHead(alHead(eps)) >= from) {
		pe := alTail(alHead(eps))
		return xaFncapDynEffParams(
			callee,
			alTail(eps),
			from,
			xaFncapStTarg(xaFncapStInd(st), []any{callee, nth(1, pe), nth(2, pe), alSym("dyn"), nil}),
		)
	} else {
		return xaFncapDynEffParams(callee, alTail(eps), from, st)
	}
}

// Scans `(funcall F a ...)`, `(apply F a ... xs)` or `(spawn F xs)` for a user function F with effect-typed
// callback parameters: positional arguments get the direct-call typed-effect checks, list-fed ones count as `'dyn`.
func xaFncapScanHoCb(bn any, cbt any, args any, bnd any, rem any, funs any, st any, effctx any) any {
	tn := alHead(cbt)
	eps := alTail(cbt)
	rest := alTail(args)
	nrest := xaListLen(rest)
	abnd := xaFncapNoret(bnd, effctx)
	npos := func() any {
		if alEqual(bn, "funcall") {
			return nrest
		} else if (alEqual(bn, "apply") && (nrest > 0)) {
			return (nrest - 1)
		} else {
			return 0
		}
	}()
	td := xaTakeDrop(rest, npos, nil)
	pr := xaFncapScanEffArgs(
		tn,
		alHead(td),
		0,
		eps,
		abnd,
		funs,
		nth(0, effctx),
		xaNthSafe(3, effctx),
		xaFncapStCallee(st, tn),
		xaPushExprsWith(abnd, rem, alTail(td)),
	)
	st1 := func() any { if alEqual(bn, "funcall") { return alHead(pr) }; return xaFncapDynEffParams(tn, eps, npos, alHead(pr)) }()
	st2 := func() any { if alTruthy(xaFncapFnNomEvarsP(tn, nth(0, effctx))) { return xaFncapStInd(st1) }; return st1 }()
	return xaFncapScanLoop(alTail(pr), funs, st2, effctx)
}

// Pushes only compound expressions and symbols from `xs` paired with `bnd` onto the capability scan stack,
// skipping inert literals (numbers, strings, `nil`, `t`, floats).
func xaFncapPushExprs(bnd any, acc any, xs any) any {
	if (xs == nil) {
		return acc
	} else {
		x := alHead(xs)
		return xaFncapPushExprs(
			bnd,
			func() any { if (pairp(x) || symbolp(x)) { return alCons(alCons(x, bnd), acc) }; return acc }(),
			alTail(xs),
		)
	}
}

// Sets `hasu` bit 16 on capability scan state `st` when `nm` names a function with `!unique` parameters in `fidx`.
func xaFncapMarkUqName(st any, nm any, effctx any) any {
	idx := xaNthSafe(6, effctx)
	if ((idx == nil) || (alLen(idx) < 5)) {
		return st
	} else {
		up := alAt(idx, 4)
		if (up == nil) {
			return st
		} else if alHas(alHead(up), nm) {
			return xaFncapStUniqBit(st, 16)
		} else if (alTruthy(xaStrHasUpperP(nm, 0, alLen(nm))) && alHas(alTail(up), stringDowncase(nm))) {
			return xaFncapStUniqBit(st, 16)
		} else {
			return st
		}
	}
}

// True when any name in list `nms` matches an entry in string-keyed uniqueness table `up` `(exact-map . low-map)`.
func xaFncapNamesInUpP(nms any, up any) any {
	if (nms == nil) {
		return nil
	} else {
		nm := alHead(nms)
		if (alHas(alHead(up), nm) ||
			(alTruthy(xaStrHasUpperP(nm, 0, alLen(nm))) && alHas(alTail(up), stringDowncase(nm)))) {
			return true
		} else {
			return xaFncapNamesInUpP(alTail(nms), up)
		}
	}
}

// True when any typed-effect argument in `targs` (recursing into `'lamrec`) references a `!unique`-param function in `up`.
func xaFncapTargsInUpP(stk any, up any) any {
	if (stk == nil) {
		return nil
	} else {
		ta := alHead(stk)
		rem := alTail(stk)
		kind := nth(3, ta)
		aval := nth(4, ta)
		if alEq(kind, alSym("fn")) {
			if (alHas(alHead(up), aval) ||
				(alTruthy(xaStrHasUpperP(aval, 0, alLen(aval))) && alHas(alTail(up), stringDowncase(aval)))) {
				return true
			} else {
				return xaFncapTargsInUpP(rem, up)
			}
		} else if alEq(kind, alSym("lamrec")) {
			return xaFncapTargsInUpP(xaAppendFast(nth(9, aval), rem), up)
		} else {
			return xaFncapTargsInUpP(rem, up)
		}
	}
}

// Builds a string-keyed `(exact-map . low-map)` of `!unique`-parameter function names from `utbl` for fused scanning.
func xaFncapBuildUpstrLoop(ks any, utbl any, em any, lm any) any {
	if (ks == nil) {
		if (alLen(em) == 0) {
			return nil
		} else {
			return alCons(em, lm)
		}
	} else {
		fn := alHead(ks)
		uhit := xaSbGetVal(fn, utbl)
		if (pairp(uhit) && (!(alHead(uhit) == nil))) {
			return xaFncapBuildUpstrLoop(
				alTail(ks),
				utbl,
				alPut(em, fn, true),
				alPut(lm, stringDowncase(fn), true),
			)
		} else {
			return xaFncapBuildUpstrLoop(alTail(ks), utbl, em, lm)
		}
	}
}

// Builds the string-keyed `!unique`-parameter set from `utbl`'s `" ?uq_pfns"` list (falling back to all `utbl` keys).
func xaFncapBuildUpstr(utbl any) any {
	if (utbl == nil) {
		return nil
	} else {
		pfns := xaSbGetVal(" ?uq_pfns", utbl)
		if (!(pfns == nil)) {
			return xaFncapBuildUpstrLoop(pfns, utbl, map[any]any{}, map[any]any{})
		} else {
			return xaFncapBuildUpstrLoop(mapKeys(utbl), utbl, map[any]any{}, map[any]any{})
		}
	}
}

// True when capability summary `rec1` needs uniqueness checking (uses `with-arena`/`__xa_uniq`/unique lambda or
// references any `!unique`-parameter function via calls, escapes, parallel workers, or typed-effect args).
func xaFncapRecNeedsUqP(rec1 any, fidx any) any {
	h := nth(9, rec1)
	if (!((h & 17) == 0)) {
		return true
	} else if ((fidx == nil) || (alLen(fidx) < 5) || (alAt(fidx, 4) == nil)) {
		return nil
	} else {
		up := alAt(fidx, 4)
		return alOr(
			xaFncapNamesInUpP(nth(2, rec1), up),
			func() any {
				return alOr(
					xaFncapNamesInUpP(nth(6, rec1), up),
					func() any {
						return alAnd((!(nth(10, rec1) == nil)), func() any { return xaFncapTargsInUpP(nth(10, rec1), up) })
					},
				)
			},
		)
	}
}

// Scans a non-special call form `(hn args...)`, validating `xa-try` thunk arity, higher-order calls,
// `extern-c` calls, local effect variables, and callee typed-effect arguments.
func xaFncapScanCall(hn any, args any, bnd any, rem any, funs any, st any, effctx any) any {
	abnd := func() any { if ((xaNthSafe(4, effctx) == nil) || alTruthy(xaFncapRetCtorP(hn, bnd))) { return bnd }; return xaFncapNoret(bnd, effctx) }()
	s1 := xaFncapPushExprs(abnd, rem, args)
	st0 := xaFncapMarkUqName(st, hn, effctx)
	st_2 := func() any { if (alEqual(hn, "vec-make") || alEqual(hn, "__xa_b_vec-make")) { return xaFncapStUniqBit(st0, 16) }; return st0 }()
	if ((alEqual(hn, "__xa_b_xa-try") ||
			(alEqual(hn, "xa-try") &&
				(xaSbHasP(hn, bnd) == nil) &&
				(xaSbGetVal(hn, funs) == nil) &&
				(xaExternCP(hn, nth(0, effctx)) == nil))) &&
		pairp(args) &&
		(alTail(args) == nil) &&
		alTruthy(xaFncapIsInlineLamP(alHead(args))) &&
		pairp(alHead(alTail(alHead(args))))) {
		panic(alCat("Type error: xa-try expects a 0-argument thunk, got ", alCat(alStr(xaListLen(alHead(alTail(alHead(args))))), "-arg lambda")))
	} else if (alEqual(hn, "__xa_par_run") || alEqual(hn, "__xa_future")) {
		return xaFncapScanHo(xaFncapHoKind(hn), args, bnd, rem, funs, st_2, effctx)
	} else if (alEqual(hn, "__xa_par_vec") || alEqual(hn, "__xa_par_ref")) {
		return xaFncapScanLoop(s1, funs, st_2, effctx)
	} else {
		bh := xaAvlGet(hn, bnd)
		if (!(bh == nil)) {
			bv := alTail(bh)
			if (pairp(bv) && alEqual(alHead(bv), "eff") && (xaNthSafe(3, bv) == nil)) {
				_evok := xaFncapChkEvarsDecl(nth(2, bv), nth(2, effctx), nth(1, effctx), alCat("calling ", hn))
				st1 := xaFncapStEvars(xaFncapStMask(st_2, nth(1, bv)), nth(2, bv))
				return xaFncapScanLoop(s1, funs, st1, effctx)
			} else if alEq(bv, alSym("local-lam")) {
				return xaFncapScanLoop(s1, funs, st_2, effctx)
			} else {
				return xaFncapScanLoop(s1, funs, xaFncapStInd(st_2), effctx)
			}
		} else if alTruthy(xaExternCP(hn, nth(0, effctx))) {
			return xaFncapScanLoop(s1, funs, xaFncapStCap(st_2, "ffi"), effctx)
		} else {
			frec := xaSbGetVal(hn, funs)
			if (!(frec == nil)) {
				if (xaListLen(args) == nth(1, frec)) {
					st1 := xaFncapStCallee(st_2, hn)
					idx := xaNthSafe(6, effctx)
					eps := func() any {
						if (!(idx == nil)) {
							epm := alAt(idx, 2)
							if (epm == nil) {
								return nil
							} else {
								return alGet(epm, hn)
							}
						} else {
							return xaFncapCalleeEffParams(hn, nth(0, effctx))
						}
					}()
					if (eps == nil) {
						return xaFncapScanLoop(s1, funs, st1, effctx)
					} else {
						pr := xaFncapScanEffArgs(hn, args, 0, eps, abnd, funs, nth(0, effctx), xaNthSafe(3, effctx), st1, rem)
						return xaFncapScanLoop(alTail(pr), funs, alHead(pr), effctx)
					}
				} else {
					return xaFncapScanLoop(s1, funs, xaFncapStInd(st_2), effctx)
				}
			} else {
				hk := xaFncapHoKind(hn)
				cbt := func() any { if (alEqual(hk, 0) || alEqual(hk, 3)) { return xaFncapCbTarget(args, bnd, funs, nth(0, effctx)) }; return nil }()
				if (!(cbt == nil)) {
					return xaFncapScanHoCb(
						xaBiName(hn),
						cbt,
						args,
						bnd,
						rem,
						funs,
						xaFncapStCap(st_2, xaFncapHoReq(hk)),
						effctx,
					)
				} else if (!(hk == nil)) {
					return xaFncapScanHo(hk, args, bnd, rem, funs, st_2, effctx)
				} else {
					bn := xaBiName(hn)
					s2 := func() any {
						if ((alEqual(bn, "null") || alEqual(bn, "not") || alEqual(bn, "functionp")) &&
							pairp(args) &&
							(alTail(args) == nil) &&
							symbolp(alHead(args)) &&
							alTruthy(xaSbHasP(" ?has_eff_bnd", bnd)) &&
							(!(xaFncapBndPeff(alStr(alHead(args)), bnd) == nil))) {
							return rem
						} else {
							return s1
						}
					}()
					return xaFncapScanLoop(s2, funs, xaFncapStCap(st_2, xaOpCallRequiredCap(hn, args)), effctx)
				}
			}
		}
	}
}

// Tests whether symbol name `nm` appears in a list of binding symbols `syms`.
func xaFncapSymInListP(nm any, syms any) any {
	if (syms == nil) {
		return nil
	} else if (symbolp(alHead(syms)) && alEqual(alStr(alHead(syms)), nm)) {
		return true
	} else {
		return xaFncapSymInListP(nm, alTail(syms))
	}
}

// Counts bindings in `bnds` whose bound variable name equals `nm` to detect duplicate parallel `let` binders.
func xaFncapDupBndP(nm any, bnds any, cnt any) any {
	if (pairp(bnds) == nil) {
		return (cnt > 1)
	} else if (pairp(alHead(bnds)) &&
		symbolp(xaMacBndVar(alHead(bnds))) &&
		alEqual(alStr(xaMacBndVar(alHead(bnds))), nm)) {
		return xaFncapDupBndP(nm, alTail(bnds), (cnt + 1))
	} else {
		return xaFncapDupBndP(nm, alTail(bnds), cnt)
	}
}

// Tests whether any parameter spec in a lambda's `rawps` carries an explicit `(fn ... eff)` effect annotation.
func xaFncapLamHasEffParamP(rawps any) any {
	if (pairp(rawps) == nil) {
		return nil
	} else if (pairp(alHead(rawps)) &&
		pairp(alTail(alHead(rawps))) &&
		(!(xaFncapRawtFnEff(nth(1, alHead(rawps))) == nil))) {
		return true
	} else {
		return xaFncapLamHasEffParamP(alTail(rawps))
	}
}

// Pushes every RHS of a `let` binding list onto the direct-call escape-check stack, returning `'bad` on malformed entries.
func xaFncapDirectPushLetRhss(bnds any, inLam any, stk any) any {
	if (bnds == nil) {
		return stk
	} else if (pairp(bnds) == nil) {
		return alSym("bad")
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) || (pairp(alTail(b)) == nil)) {
			return alSym("bad")
		} else {
			return xaFncapDirectPushLetRhss(alTail(bnds), inLam, alCons(alCons(nth(1, b), inLam), stk))
		}
	}
}

// Checks whether any binding in a `let` binding list shadows `nm`, returning `'bad` on malformed binding lists.
func xaFncapDirectLetShadowsP(bnds any, nm any) any {
	if (bnds == nil) {
		return nil
	} else if (pairp(bnds) == nil) {
		return alSym("bad")
	} else if ((pairp(alHead(bnds)) == nil) || (symbolp(xaMacBndVar(alHead(bnds))) == nil)) {
		return alSym("bad")
	} else if alEqual(alStr(xaMacBndVar(alHead(bnds))), nm) {
		return true
	} else {
		return xaFncapDirectLetShadowsP(alTail(bnds), nm)
	}
}

// Sequentially pushes `let*` RHSs (and `body` if `nm` is never shadowed) onto the direct-call escape-check stack.
func xaFncapDirectPushLetstar(bnds any, body any, nm any, inLam any, stk any) any {
	if (bnds == nil) {
		return xaPushExprsWith(inLam, stk, body)
	} else if (pairp(bnds) == nil) {
		return alSym("bad")
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) || (pairp(alTail(b)) == nil) || (symbolp(xaMacBndVar(b)) == nil)) {
			return alSym("bad")
		} else {
			s1 := alCons(alCons(nth(1, b), inLam), stk)
			if alEqual(alStr(xaMacBndVar(b)), nm) {
				return s1
			} else {
				return xaFncapDirectPushLetstar(alTail(bnds), body, nm, inLam, s1)
			}
		}
	}
}

// Pushes all `cond` clause expressions onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
func xaFncapDirectPushCond(cls any, inLam any, stk any) any {
	if (cls == nil) {
		return stk
	} else if ((pairp(cls) == nil) || (pairp(alHead(cls)) == nil) || (xaProperListP(alHead(cls)) == nil)) {
		return alSym("bad")
	} else {
		return xaFncapDirectPushCond(alTail(cls), inLam, xaPushExprsWith(inLam, stk, alHead(cls)))
	}
}

// Pushes all `case` clause bodies (skipping key datums) onto the direct-call escape-check stack, returning `'bad` on malformed clauses.
func xaFncapDirectPushCase(cls any, inLam any, stk any) any {
	if (cls == nil) {
		return stk
	} else if ((pairp(cls) == nil) || (pairp(alHead(cls)) == nil) || (xaProperListP(alHead(cls)) == nil)) {
		return alSym("bad")
	} else {
		return xaFncapDirectPushCase(alTail(cls), inLam, xaPushExprsWith(inLam, stk, alTail(alHead(cls))))
	}
}

// Explicit-stack escape verifier proving local binding `nm` is never mutated, never captured by any nested `lambda`,
// and never referenced outside direct same-level call head position `(nm arg ...)`.
func xaFncapVarDirectLoop(stk any, nm any) any {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := alHead(it)
		inLam := alTail(it)
		if symbolp(expr) {
			if alEqual(alStr(expr), nm) {
				return nil
			} else {
				return xaFncapVarDirectLoop(rem, nm)
			}
		} else if (pairp(expr) == nil) {
			return xaFncapVarDirectLoop(rem, nm)
		} else if (xaProperListP(expr) == nil) {
			return nil
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, expr), nm)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaFncapVarDirectLoop(rem, nm)
				case alSym("let"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						s1 := xaFncapDirectPushLetRhss(alHead(args), inLam, rem)
						sh := xaFncapDirectLetShadowsP(alHead(args), nm)
						if (alEq(s1, alSym("bad")) || alEq(sh, alSym("bad"))) {
							return nil
						} else {
							return xaFncapVarDirectLoop(
								func() any { if alTruthy(sh) { return s1 }; return xaPushExprsWith(inLam, s1, alTail(args)) }(),
								nm,
							)
						}
					}
				case alSym("let*"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						s1 := xaFncapDirectPushLetstar(alHead(args), alTail(args), nm, inLam, rem)
						if alEq(s1, alSym("bad")) {
							return nil
						} else {
							return xaFncapVarDirectLoop(s1, nm)
						}
					}
				case alSym("mv-let"), alSym("bind"):
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(pairp(alTail(alTail(args))) == nil) ||
						(xaProperListP(alHead(args)) == nil)) {
						return nil
					} else {
						sh := xaFncapSymInListP(nm, xaPureParamNames(alHead(args), nil))
						s1 := alCons(alCons(nth(1, args), inLam), func() any { if alTruthy(sh) { return rem }; return xaPushExprsWith(inLam, rem, alTail(alTail(args))) }())
						return xaFncapVarDirectLoop(s1, nm)
					}
				case alSym("lambda"):
					if (pairp(args) == nil) {
						return nil
					} else {
						lh := xaParseLambdaHdr(args)
						if alTruthy(xaFncapSymInListP(nm, nth(1, lh))) {
							return xaFncapVarDirectLoop(rem, nm)
						} else {
							return xaFncapVarDirectLoop(xaPushExprsWith(true, rem, nth(4, lh)), nm)
						}
					}
				case alSym("cond"):
					s1 := xaFncapDirectPushCond(args, inLam, rem)
					if alEq(s1, alSym("bad")) {
						return nil
					} else {
						return xaFncapVarDirectLoop(s1, nm)
					}
				case alSym("case"):
					if (pairp(args) == nil) {
						return nil
					} else {
						s1 := xaFncapDirectPushCase(alTail(args), inLam, alCons(alCons(alHead(args), inLam), rem))
						if alEq(s1, alSym("bad")) {
							return nil
						} else {
							return xaFncapVarDirectLoop(s1, nm)
						}
					}
				case alSym("if"), alSym("and"), alSym("or"), alSym("progn"), alSym("catch-return"), alSym("return-val"), alSym("values"), alSym("with-arena"):
					return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, args), nm)
				default:
					hn := alStr(hd)
					if alEqual(hn, "__xa_vec_lit") {
						return xaFncapVarDirectLoop(rem, nm)
					} else if alEqual(hn, "__xa_setq") {
						if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (symbolp(alHead(args)) == nil)) {
							return nil
						} else if alEqual(alStr(alHead(args)), nm) {
							return nil
						} else {
							return xaFncapVarDirectLoop(alCons(alCons(nth(1, args), inLam), rem), nm)
						}
					} else if alEqual(hn, "__xa_uniq") {
						if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
							return nil
						} else {
							return xaFncapVarDirectLoop(alCons(alCons(nth(1, args), inLam), rem), nm)
						}
					} else if alEqual(hn, "__xa_while") {
						return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, args), nm)
					} else if alEqual(hn, nm) {
						if alTruthy(inLam) {
							return nil
						} else {
							return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, args), nm)
						}
					} else {
						return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, args), nm)
					}
				}
			}
		}
	}
}

// Processes parallel `let` bindings for `xa-fncap-scan-loop`: inlines non-escaping local lambda bodies directly into
// the enclosing scan state (binding `'local-lam` in `nbnd`) so direct calls require no `!dyn`. An initializer is
// scanned outside return position, and a name bound to an effect-tracked projection keeps that status.
func xaFncapScanLetBnds(bnds any, allb any, body any, obnd any, nbnd any, funs any, st any, stk any, effctx any) any {
	if (pairp(bnds) == nil) {
		return []any{nbnd, st, stk}
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) || (pairp(alTail(b)) == nil)) {
			return xaFncapScanLetBnds(alTail(bnds), allb, body, obnd, nbnd, funs, st, stk, effctx)
		} else {
			v0 := alHead(b)
			rhs := nth(1, b)
			nm := alStr(xaMacBndVar(b))
			if (symbolp(v0) &&
				(!(v0 == nil)) &&
				(alTail(alTail(b)) == nil) &&
				alTruthy(xaFncapIsInlineLamP(rhs)) &&
				(xaFncapDupBndP(nm, allb, 0) == nil) &&
				alTruthy(func() any {
					lh := xaParseLambdaHdr(alTail(rhs))
					return alAnd(
						(xaFncapLamHasEffParamP(nth(0, lh)) == nil),
						func() any {
							return xaFncapVarDirectLoop(xaPushExprsWith(nil, nil, body), nm)
						},
					)
				}())) {
				lh := xaParseLambdaHdr(alTail(rhs))
				lbnd := xaFncapBindLamParams(nth(0, lh), xaFncapNoret(obnd, effctx))
				st1 := func() any { if alTruthy(xaUqPsHasUniqP(nth(0, lh))) { return xaFncapStUniq(st) }; return st }()
				st2 := xaFncapStUniqBit(
					st1,
					func() any { if (alTruthy(xaPureTypedBinderP(nth(0, lh))) || alTruthy(nth(2, lh))) { return 10 }; return 8 }(),
				)
				stk1 := xaPushExprsWith(lbnd, stk, nth(4, lh))
				return xaFncapScanLetBnds(
					alTail(bnds),
					allb,
					body,
					obnd,
					xaAvlPut(nm, alSym("local-lam"), nbnd),
					funs,
					st2,
					stk1,
					effctx,
				)
			} else {
				return xaFncapScanLetBnds(
					alTail(bnds),
					allb,
					body,
					obnd,
					xaFncapPutBnd(nm, xaFncapLetBndVal(b, rhs, obnd, funs, effctx), nbnd),
					funs,
					st,
					alCons(alCons(rhs, xaFncapNoret(obnd, effctx)), stk),
					effctx,
				)
			}
		}
	}
}

// Processes sequential `let*` bindings for `xa-fncap-scan-loop`, inlining non-escaping local lambda bodies directly
// into the enclosing scan state (binding `'local-lam`) when remaining bindings and body only direct-call it.
func xaFncapScanLetstarBnds(bnds any, body any, cbnd any, funs any, st any, stk any, effctx any) any {
	if (pairp(bnds) == nil) {
		return []any{cbnd, st, stk}
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) || (pairp(alTail(b)) == nil)) {
			return xaFncapScanLetstarBnds(alTail(bnds), body, cbnd, funs, st, stk, effctx)
		} else {
			v0 := alHead(b)
			rhs := nth(1, b)
			nm := alStr(xaMacBndVar(b))
			tail := alTail(bnds)
			if (symbolp(v0) &&
				(!(v0 == nil)) &&
				(alTail(alTail(b)) == nil) &&
				alTruthy(xaFncapIsInlineLamP(rhs)) &&
				alTruthy(func() any {
					lh := xaParseLambdaHdr(alTail(rhs))
					return alAnd(
						(xaFncapLamHasEffParamP(nth(0, lh)) == nil),
						func() any {
							return func() any {
								s0 := xaFncapDirectPushLetstar(tail, body, nm, nil, nil)
								return alAnd((!(alEq(s0, alSym("bad")))), func() any { return xaFncapVarDirectLoop(s0, nm) })
							}()
						},
					)
				}())) {
				lh := xaParseLambdaHdr(alTail(rhs))
				lbnd := xaFncapBindLamParams(nth(0, lh), xaFncapNoret(cbnd, effctx))
				st1 := func() any { if alTruthy(xaUqPsHasUniqP(nth(0, lh))) { return xaFncapStUniq(st) }; return st }()
				st2 := xaFncapStUniqBit(
					st1,
					func() any { if (alTruthy(xaPureTypedBinderP(nth(0, lh))) || alTruthy(nth(2, lh))) { return 10 }; return 8 }(),
				)
				stk1 := xaPushExprsWith(lbnd, stk, nth(4, lh))
				return xaFncapScanLetstarBnds(
					tail,
					body,
					xaAvlPut(nm, alSym("local-lam"), cbnd),
					funs,
					st2,
					stk1,
					effctx,
				)
			} else {
				return xaFncapScanLetstarBnds(
					tail,
					body,
					xaFncapPutBnd(nm, xaFncapLetBndVal(b, rhs, cbnd, funs, effctx), cbnd),
					funs,
					st,
					alCons(alCons(rhs, xaFncapNoret(cbnd, effctx)), stk),
					effctx,
				)
			}
		}
	}
}

// Pushes a sequential expression list onto `stk`, marking every non-final expression outside return position (`?noret`).
func xaFncapPushSeq(bnd any, stk any, exprs any, effctx any) any {
	if ((xaNthSafe(4, effctx) == nil) || alTruthy(xaSbHasP(" ?noret", bnd))) {
		return xaPushExprsWith(bnd, stk, exprs)
	} else {
		return xaFncapPushBodyLoop(bnd, xaFncapNoret(bnd, effctx), exprs, stk)
	}
}

// Pushes `cond` clauses onto `stk`: a body-less clause `(test)` returns `test` (keeps `bnd`); otherwise `test` and
// non-final body expressions are marked outside return position (`?noret`).
func xaFncapPushCondRet(cls any, bnd any, stk any, effctx any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		s1 := func() any { if pairp(cl) { return func() any { if (alTail(cl) == nil) { return alCons(alCons(alHead(cl), bnd), stk) }; return alCons(alCons(alHead(cl), xaFncapNoret(bnd, effctx)), xaFncapPushSeq(bnd, stk, alTail(cl), effctx)) }() }; return stk }()
		return xaFncapPushCondRet(alTail(cls), bnd, s1, effctx)
	}
}

// Pushes `case` clause bodies onto `stk`, marking non-final body expressions outside return position (`?noret`).
func xaFncapPushCaseRet(cls any, bnd any, stk any, effctx any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		s1 := func() any { if pairp(cl) { return xaFncapPushSeq(bnd, stk, alTail(cl), effctx) }; return stk }()
		return xaFncapPushCaseRet(alTail(cls), bnd, s1, effctx)
	}
}

// Pushes an `if` form's test (outside return position, skipped when testing an effect-tracked param) and branches.
func xaFncapPushIfRet(args any, bnd any, stk any, effctx any) any {
	if (pairp(args) == nil) {
		return stk
	} else {
		skipTest := alAnd(
			symbolp(alHead(args)),
			func() any {
				return alAnd(
					xaSbHasP(" ?has_eff_bnd", bnd),
					func() any {
						return (!(xaFncapBndPeff(alStr(alHead(args)), bnd) == nil))
					},
				)
			},
		)
		if alTruthy(skipTest) {
			return xaFncapPushExprs(bnd, stk, alTail(args))
		} else {
			return alCons(alCons(alHead(args), xaFncapNoret(bnd, effctx)), xaFncapPushExprs(bnd, stk, alTail(args)))
		}
	}
}

// Component types of a declared `(values T0 T1 ...)` return type, or `nil` for any other return type.
func xaFncapValuesComps(rawret any) any {
	if (pairp(rawret) &&
		alTruthy(xaProperListP(rawret)) &&
		symbolp(alHead(rawret)) &&
		alEqual(stringDowncase(alStr(alHead(rawret))), "values")) {
		return alTail(rawret)
	} else {
		return nil
	}
}

// Pushes the operands of a `(values ...)`, keeping return-position status only on the components whose
// declared return-type slot publishes an effect variable. C2 hid an effectful callback in the `(vec any)`
// component of a `(values (Box !e) (vec any))` return, which publishes none and must not be covered.
func xaFncapPushValuesLoop(args any, idx any, comps any, bnd any, nbnd any, stk any) any {
	if (pairp(args) == nil) {
		return stk
	} else {
		return xaFncapPushValuesLoop(
			alTail(args),
			(idx + 1),
			comps,
			bnd,
			nbnd,
			alCons(alCons(alHead(args), func() any { if (xaFncapRawtEvars([]any{xaNthSafe(idx, comps)}, nil) == nil) { return nbnd }; return bnd }()), stk),
		)
	}
}

// Entry point of `xa-fncap-push-values-loop`, skipped when the function publishes no effect variable at all.
func xaFncapPushValues(args any, bnd any, rem any, effctx any) any {
	if (xaNthSafe(4, effctx) == nil) {
		return xaPushExprsWith(bnd, rem, args)
	} else {
		return xaFncapPushValuesLoop(
			args,
			0,
			xaFncapValuesComps(xaNthSafe(5, effctx)),
			bnd,
			xaFncapNoret(bnd, effctx),
			rem,
		)
	}
}

// Explicit-stack per-function capability/effect scanner tracking caps, callees, escapes (escaping `!e` callbacks need
// `!e` declared), parallel workers, typed-effect args, and `!T`/typed binders (alias-expanded `!` binders rejected).
func xaFncapScanLoop(stk any, funs any, st any, effctx any) any {
	if (stk == nil) {
		return st
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := alHead(it)
		bnd := alTail(it)
		if symbolp(expr) {
			nm := alStr(expr)
			bh := xaAvlGet(nm, bnd)
			if (bh == nil) {
				if (((alLen(nm) > 0) &&
						(alAt(nm, 0) == 95) &&
						(alEqual(nm, "__xa_par_run") || alEqual(nm, "__xa_future"))) ||
					alEq(expr, alSym("pmap")) ||
					alEq(expr, alSym("pmap-vec")) ||
					alEq(expr, alSym("pfold"))) {
					panic(alCat("Capability error: ", alCat(nm, " cannot be used as first-class value (worker purity requires direct call)")))
				} else {
					st0 := xaFncapMarkUqName(st, nm, effctx)
					rc := func() any { if alTruthy(xaExternCP(nm, nth(0, effctx))) { return "ffi" }; return xaOpRequiredCap(nm) }()
					if (!(rc == nil)) {
						return xaFncapScanLoop(rem, funs, xaFncapStEscbi(st0, nm, rc), effctx)
					} else if alTruthy(xaSbHasP(nm, funs)) {
						return xaFncapScanLoop(rem, funs, xaFncapStEscfn(st0, nm), effctx)
					} else {
						return xaFncapScanLoop(rem, funs, st0, effctx)
					}
				}
			} else if (xaSbHasP(" ?has_eff_bnd", bnd) == nil) {
				return xaFncapScanLoop(rem, funs, st, effctx)
			} else {
				bv := alTail(bh)
				if (pairp(bv) &&
					alEqual(alHead(bv), "eff") &&
					(xaNthSafe(3, bv) == nil) &&
					((!(alEqual(nth(1, bv), 0))) || (!(nth(2, bv) == nil)))) {
					_evok := xaFncapChkEvarsDecl(nth(2, bv), nth(2, effctx), nth(1, effctx), alCat("escaping ", nm))
					retok := alAnd(
						(xaSbHasP(" ?noret", bnd) == nil),
						func() any {
							return xaFncapEvarsAllInP(nth(2, bv), xaNthSafe(4, effctx))
						},
					)
					st1 := xaFncapStEvars(xaFncapStMask(st, nth(1, bv)), nth(2, bv))
					return xaFncapScanLoop(
						rem,
						funs,
						func() any {
							if (!(alEqual(nth(1, bv), 0))) {
								return xaFncapStEscpv(st1, nm, alHead(xaMaskToCaps(nth(1, bv))))
							} else if alTruthy(retok) {
								return st1
							} else {
								return xaFncapStEscpv(st1, nm, "dyn")
							}
						}(),
						effctx,
					)
				} else {
					return xaFncapScanLoop(rem, funs, st, effctx)
				}
			}
		} else if (pairp(expr) == nil) {
			return xaFncapScanLoop(rem, funs, st, effctx)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaFncapScanLoop(xaPushExprsWith(bnd, rem, expr), funs, xaFncapStInd(st), effctx)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaFncapScanLoop(rem, funs, st, effctx)
				case alSym("let"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaFncapScanLoop(rem, funs, st, effctx)
					} else {
						bnds := alHead(args)
						body := alTail(args)
						lr := xaFncapScanLetBnds(bnds, bnds, body, bnd, bnd, funs, st, rem, effctx)
						return xaFncapScanLoop(xaFncapPushSeq(nth(0, lr), nth(2, lr), body, effctx), funs, nth(1, lr), effctx)
					}
				case alSym("let*"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaFncapScanLoop(rem, funs, st, effctx)
					} else {
						body := alTail(args)
						lr := xaFncapScanLetstarBnds(alHead(args), body, bnd, funs, st, rem, effctx)
						return xaFncapScanLoop(xaFncapPushSeq(nth(0, lr), nth(2, lr), body, effctx), funs, nth(1, lr), effctx)
					}
				case alSym("mv-let"), alSym("bind"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
						return xaFncapScanLoop(rem, funs, st, effctx)
					} else {
						_uqok := xaChkBinderUniqLoop(alHead(args))
						_nvok := xaChkBinderNotValuesLoop(alHead(args))
						nbnd := xaSymSetAddList(xaPureParamNames(alHead(args), nil), bnd)
						st1 := func() any { if alTruthy(xaPureTypedBinderP(alHead(args))) { return xaFncapStUniqBit(st, 10) }; return st }()
						s1 := alCons(alCons(nth(1, args), xaFncapNoret(bnd, effctx)), xaFncapPushSeq(nbnd, rem, alTail(alTail(args)), effctx))
						return xaFncapScanLoop(s1, funs, st1, effctx)
					}
				case alSym("lambda"):
					if (pairp(args) == nil) {
						return xaFncapScanLoop(rem, funs, st, effctx)
					} else {
						lh := xaParseLambdaHdr(args)
						_rtok := func() any { if (alTruthy(nth(2, lh)) && alTruthy(xaLamRetHasUniqP(nth(3, lh)))) { return func() any { panic("Type error: uniqueness annotation ! is not supported in lambda return type") }() }; return true }()
						_lhok := xaChkLamHdrTypes(lh)
						nbnd := xaSymSetAddList(nth(1, lh), bnd)
						st1 := func() any { if alTruthy(xaUqPsHasUniqP(nth(0, lh))) { return xaFncapStUniq(st) }; return st }()
						st2 := xaFncapStUniqBit(
							st1,
							func() any { if (alTruthy(xaPureTypedBinderP(nth(0, lh))) || alTruthy(nth(2, lh))) { return 10 }; return 8 }(),
						)
						return xaFncapScanLoop(rem, funs, xaFncapStEsclam(st2, nbnd, nth(4, lh)), effctx)
					}
				case alSym("cond"):
					return xaFncapScanLoop(xaFncapPushCondRet(args, bnd, rem, effctx), funs, st, effctx)
				case alSym("case"):
					if (pairp(args) == nil) {
						return xaFncapScanLoop(rem, funs, st, effctx)
					} else {
						s1 := alCons(alCons(alHead(args), xaFncapNoret(bnd, effctx)), rem)
						return xaFncapScanLoop(xaFncapPushCaseRet(alTail(args), bnd, s1, effctx), funs, st, effctx)
					}
				case alSym("if"):
					return xaFncapScanLoop(xaFncapPushIfRet(args, bnd, rem, effctx), funs, st, effctx)
				case alSym("and"), alSym("progn"), alSym("catch-return"):
					return xaFncapScanLoop(xaFncapPushSeq(bnd, rem, args, effctx), funs, st, effctx)
				case alSym("or"):
					return xaFncapScanLoop(xaFncapPushExprs(bnd, rem, args), funs, st, effctx)
				case alSym("return-val"):
					return xaFncapScanLoop(xaFncapPushExprs(xaFncapNoret(bnd, effctx), rem, args), funs, st, effctx)
				case alSym("values"):
					return xaFncapScanLoop(xaFncapPushValues(args, bnd, rem, effctx), funs, st, effctx)
				case alSym("with-arena"):
					return xaFncapScanLoop(xaFncapPushSeq(bnd, rem, args, effctx), funs, xaFncapStUniq(st), effctx)
				default:
					hn := alStr(hd)
					if ((alLen(hn) > 0) && (alAt(hn, 0) == 95)) {
						if alEqual(hn, "__xa_vec_lit") {
							return xaFncapScanLoop(rem, funs, st, effctx)
						} else if alEqual(hn, "__xa_setq") {
							s1 := func() any { if pairp(alTail(args)) { return alCons(alCons(nth(1, args), xaFncapNoret(bnd, effctx)), rem) }; return rem }()
							return xaFncapScanLoop(s1, funs, xaFncapStUniqBit(st, 4), effctx)
						} else if (alTruthy(xaNtCastHeadP(hn)) && pairp(alTail(args))) {
							return xaFncapScanLoop(alCons(alCons(nth(1, args), bnd), rem), funs, st, effctx)
						} else if alEqual(hn, "__xa_uniq") {
							s1 := func() any { if pairp(alTail(args)) { return alCons(alCons(nth(1, args), bnd), rem) }; return rem }()
							b1 := func() any { if (pairp(args) && (!(alHead(args) == nil))) { return 1 }; return 0 }()
							b2 := func() any { if (pairp(alTail(args)) && pairp(alTail(alTail(args)))) { return 2 }; return 0 }()
							bits := (8 | (b1 | b2))
							st1 := xaFncapStUniqBit(st, bits)
							return xaFncapScanLoop(s1, funs, st1, effctx)
						} else if alEqual(hn, "__xa_while") {
							return xaFncapScanLoop(xaPushExprsWith(xaFncapNoret(bnd, effctx), rem, args), funs, st, effctx)
						} else {
							return xaFncapScanCall(hn, args, bnd, rem, funs, st, effctx)
						}
					} else {
						return xaFncapScanCall(hn, args, bnd, rem, funs, st, effctx)
					}
				}
			}
		}
	}
}

// Extracts `'lam` payload `(nbnd lbody)` entries from `targs` onto `acc` for transitive worklist scanning.
func xaFncapTargsLams(targs any, acc any) any {
	if (targs == nil) {
		return acc
	} else {
		ta := alHead(targs)
		return xaFncapTargsLams(
			alTail(targs),
			func() any { if alEq(nth(3, ta), alSym("lam")) { return alCons(nth(4, ta), acc) }; return acc }(),
		)
	}
}

// Bitwise-ORs required capability masks of escaping effectful builtins from typed-effect callbacks into `mask`;
// a name an `(extern-c ...)` of the module binds (`stypes`) is a foreign function, charged `!ffi`.
func xaFncapEscbisMask(escbis any, stypes any, mask any) any {
	if (escbis == nil) {
		return mask
	} else {
		rc := func() any { if alTruthy(xaExternCP(alHead(escbis), stypes)) { return "ffi" }; return xaOpRequiredCap(alHead(escbis)) }()
		return xaFncapEscbisMask(
			alTail(escbis),
			stypes,
			func() any { if (rc == nil) { return mask }; return (mask | xaCapOneMask(rc)) }(),
		)
	}
}

// Explicit-worklist analyzer computing transitive caps, indirection, escaping/worker refs, nested typed-effect
// args, invoked effect variables, and nested escaping lambdas of an escaping or worker lambda.
func xaFncapAnalyzeLamWork(work any, funs any, caps any, ind any, effesc any, callist any, escfns any, pmapfns any, pmaplams any, escbis any, hasu any, targs any, evars any, esclams any, effctx any) any {
	if (work == nil) {
		return []any{
			caps,
			ind,
			effesc,
			callist,
			escfns,
			pmapfns,
			pmaplams,
			escbis,
			hasu,
			targs,
			evars,
			esclams,
		}
	} else {
		lam := alHead(work)
		nbnd := nth(0, lam)
		lbody := nth(1, lam)
		lst := xaFncapScanLoop(xaPushExprsWith(nbnd, nil, lbody), funs, xaFncapStNew(0), effctx)
		nwork0 := xaAppendFast(nth(6, lst), alTail(work))
		nwork := xaFncapTargsLams(nth(11, lst), nwork0)
		return xaFncapAnalyzeLamWork(
			nwork,
			funs,
			(nth(0, lst) | caps),
			alOr(ind, func() any { return nth(3, lst) }),
			alOr(effesc, func() any { return nth(4, lst) }),
			xaFncapUnionCaps(nth(2, lst), callist),
			xaFncapUnionCaps(nth(5, lst), escfns),
			xaFncapUnionCaps(nth(7, lst), pmapfns),
			xaAppendFast(nth(8, lst), pmaplams),
			xaFncapUnionCaps(nth(9, lst), escbis),
			(hasu | nth(10, lst)),
			xaAppendFast(nth(11, lst), targs),
			xaFncapUnionCaps(nth(12, lst), evars),
			xaAppendFast(nth(6, lst), esclams),
			effctx,
		)
	}
}

// Analyzes all typed-effect call-site arguments (`'lam` entries scanned into `'lamrec` records that keep slot 5, the
// container-expansion flag `xa-fncap-targs-cont-ee-p` reads), propagating worker-purity targets, indirection, `hasu`,
// and nested escaping closures/fns/builtins while keeping outer callbacks out of `esclams`.
func xaFncapAnalyzeTargsLoop(todo any, funs any, effctx any, ind any, effesc any, escfns any, pmapfns any, pmaplams any, escbis any, hasu any, esclams any, acc any) any {
	if (todo == nil) {
		return []any{ind, pmapfns, pmaplams, hasu, reverse(acc), effesc, escfns, escbis, esclams}
	} else {
		ta := alHead(todo)
		kind := nth(3, ta)
		if alEq(kind, alSym("lam")) {
			lr := xaFncapAnalyzeLamWork(
				[]any{nth(4, ta)},
				funs,
				0,
				nil,
				nil,
				nil,
				nil,
				nil,
				nil,
				nil,
				0,
				nil,
				nil,
				nil,
				effctx,
			)
			ntodo := xaAppendFast(nth(9, lr), alTail(todo))
			nta := []any{nth(0, ta), nth(1, ta), nth(2, ta), alSym("lamrec"), lr, xaNthSafe(5, ta)}
			return xaFncapAnalyzeTargsLoop(
				ntodo,
				funs,
				effctx,
				alOr(ind, func() any { return nth(1, lr) }),
				alOr(effesc, func() any { return nth(2, lr) }),
				xaFncapUnionCaps(nth(4, lr), escfns),
				xaFncapUnionCaps(nth(5, lr), pmapfns),
				xaAppendFast(nth(6, lr), pmaplams),
				xaFncapUnionCaps(nth(7, lr), escbis),
				(hasu | nth(8, lr)),
				xaAppendFast(nth(11, lr), esclams),
				alCons(nta, acc),
			)
		} else {
			return xaFncapAnalyzeTargsLoop(
				alTail(todo),
				funs,
				effctx,
				ind,
				effesc,
				escfns,
				pmapfns,
				pmaplams,
				escbis,
				hasu,
				esclams,
				alCons(ta, acc),
			)
		}
	}
}

// Analyzes a list of captured lambdas individually (including nested typed-effect call args) and aggregates
// their combined capabilities, dependencies, uniqueness flags, and analyzed typed-effect arguments.
func xaFncapAnalyzeLams(lams any, funs any, caps any, ind any, callist any, escfns any, pmapfns any, pmaplams any, hasu any, targs any, effctx any, acc any) any {
	if (lams == nil) {
		return []any{caps, ind, callist, escfns, pmapfns, pmaplams, hasu, reverse(acc), targs}
	} else {
		r0 := xaFncapAnalyzeLamWork(
			[]any{alHead(lams)},
			funs,
			0,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			0,
			nil,
			nil,
			nil,
			effctx,
		)
		tr := func() any { if (nth(9, r0) == nil) { return []any{nil, nil, nil, 0, nil, nil, nil, nil, nil} }; return xaFncapAnalyzeTargsLoop(nth(9, r0), funs, effctx, nil, nil, nil, nil, nil, nil, 0, nil, nil) }()
		atargs := nth(4, tr)
		r := []any{
			nth(0, r0),
			alOr(nth(1, r0), func() any { return nth(0, tr) }),
			alOr(nth(2, r0), func() any { return nth(5, tr) }),
			nth(3, r0),
			xaFncapUnionCaps(nth(6, tr), nth(4, r0)),
			xaFncapUnionCaps(nth(1, tr), nth(5, r0)),
			xaAppendFast(nth(2, tr), nth(6, r0)),
			xaFncapUnionCaps(nth(7, tr), nth(7, r0)),
			(nth(8, r0) | nth(3, tr)),
			atargs,
			nth(10, r0),
		}
		return xaFncapAnalyzeLams(
			alTail(lams),
			funs,
			(nth(0, r) | caps),
			alOr(ind, func() any { return nth(1, r) }),
			xaFncapUnionCaps(nth(3, r), callist),
			xaFncapUnionCaps(nth(4, r), escfns),
			xaFncapUnionCaps(nth(5, r), pmapfns),
			xaAppendFast(nth(6, r), pmaplams),
			(hasu | nth(8, r)),
			xaAppendFast(atargs, targs),
			effctx,
			alCons(r, acc),
		)
	}
}

// Tests whether any callee dependency is an external declaration lacking `.xao2` capability metadata
// (forcing conservative `ind`).
func xaFncapHasUnknownExtP(deps any, funs any, globs any) any {
	if (deps == nil) {
		return nil
	} else {
		d := alHead(deps)
		frec := xaSbGetVal(d, funs)
		if ((!(frec == nil)) && (nth(3, frec) == nil) && (xaFncapExtLookup(d, globs) == nil)) {
			return true
		} else {
			return xaFncapHasUnknownExtP(alTail(deps), funs, globs)
		}
	}
}

// Transitively analyzes nested parallel-worker lambdas discovered inside outer parallel workers,
// preserving all nested typed-effect arguments for capability propagation and checking.
func xaFncapCollectPlamsLoop(todo any, funs any, ind any, pmapfns any, pelams any, hasu any, ptargs any, effctx any) any {
	if (todo == nil) {
		return []any{ind, pmapfns, pelams, hasu, ptargs}
	} else {
		pr := xaFncapAnalyzeLams(todo, funs, 0, nil, nil, nil, nil, nil, 0, nil, effctx, nil)
		return xaFncapCollectPlamsLoop(
			nth(5, pr),
			funs,
			alOr(ind, func() any { return nth(1, pr) }),
			xaFncapUnionCaps(nth(4, pr), pmapfns),
			xaAppendFast(nth(7, pr), pelams),
			(hasu | nth(6, pr)),
			xaAppendFast(nth(8, pr), ptargs),
			effctx,
		)
	}
}

// Pushes a function body onto the scan stack, marking every form but the last as outside return position:
// only the value the function actually returns is published by its declared return type, so a callback
// escaping into an earlier statement is not covered by the return type's effect variables.
func xaFncapPushBodyLoop(bnd any, nbnd any, exprs any, acc any) any {
	if (pairp(exprs) == nil) {
		return acc
	} else if (pairp(alTail(exprs)) == nil) {
		return alCons(alCons(alHead(exprs), bnd), acc)
	} else {
		return xaFncapPushBodyLoop(bnd, nbnd, alTail(exprs), alCons(alCons(alHead(exprs), nbnd), acc))
	}
}

// Entry point of `xa-fncap-push-body-loop`, skipped entirely when the function publishes no effect
// variable in its return type (then no escape is ever covered and the marker would only cost work).
func xaFncapPushBody(bnd any, exprs any, effctx any) any {
	if (xaNthSafe(4, effctx) == nil) {
		return xaPushExprsWith(bnd, nil, exprs)
	} else {
		return xaFncapPushBodyLoop(bnd, xaFncapNoret(bnd, effctx), exprs, nil)
	}
}

// Scans an expression list and all nested escaping/worker/typed-effect lambdas into an 11-slot function capability summary record.
func xaFncapScanExprs(exprs any, bnd0 any, funs any, globs any, effctx any) any {
	st0 := xaFncapScanLoop(xaFncapPushBody(bnd0, exprs, effctx), funs, xaFncapStNew(0), effctx)
	if ((nth(6, st0) == nil) && (nth(8, st0) == nil) && (nth(11, st0) == nil)) {
		prop0 := xaFncapUnionCaps(xaTrdynDropThunks(nth(5, st0), nil), nth(2, st0))
		ownInd := xaFncapIndJoin(
			nth(3, st0),
			func() any { if alTruthy(xaFncapHasUnknownExtP(prop0, funs, globs)) { return true }; return nil }(),
		)
		return []any{
			nth(0, st0),
			ownInd,
			prop0,
			nth(4, st0),
			nth(5, st0),
			nil,
			nth(7, st0),
			nil,
			nth(9, st0),
			nth(10, st0),
			nil,
		}
	} else {
		tr := xaFncapAnalyzeTargsLoop(nth(11, st0), funs, effctx, nil, nil, nil, nil, nil, nil, 0, nil, nil)
		allElamRaw := xaAppendFast(nth(8, tr), nth(6, st0))
		er := xaFncapAnalyzeLams(allElamRaw, funs, 0, nil, nil, nil, nil, nil, 0, nil, effctx, nil)
		allPlams := xaAppendFast(nth(2, tr), xaAppendFast(nth(8, st0), nth(5, er)))
		pr := xaFncapCollectPlamsLoop(allPlams, funs, nil, nil, nil, 0, nil, effctx)
		allTargs := xaAppendFast(nth(4, tr), xaAppendFast(nth(8, er), nth(4, pr)))
		allEffesc := alOr(nth(4, st0), func() any { return nth(5, tr) })
		allEscfns := xaFncapUnionCaps(nth(6, tr), nth(5, st0))
		allEscbis := xaFncapUnionCaps(nth(7, tr), nth(9, st0))
		prop0 := xaFncapUnionCaps(
			xaTrdynDropThunks(nth(3, er), nil),
			xaFncapUnionCaps(nth(2, er), xaFncapUnionCaps(xaTrdynDropThunks(allEscfns, nil), nth(2, st0))),
		)
		ownInd := xaFncapIndJoin(
			nth(3, st0),
			xaFncapIndJoin(
				nth(1, er),
				xaFncapIndJoin(
					nth(0, tr),
					xaFncapIndJoin(
						nth(0, pr),
						func() any { if alTruthy(xaFncapHasUnknownExtP(prop0, funs, globs)) { return true }; return nil }(),
					),
				),
			),
		)
		caps0 := (xaFncapEscbisMask(nth(7, tr), nth(0, effctx), 0) | (nth(0, er) | nth(0, st0)))
		allPfns := xaFncapUnionCaps(
			nth(1, tr),
			xaFncapUnionCaps(nth(1, pr), xaFncapUnionCaps(nth(4, er), nth(7, st0))),
		)
		hasu := (nth(10, st0) | (nth(6, er) | (nth(3, tr) | nth(3, pr))))
		return []any{
			caps0,
			ownInd,
			prop0,
			allEffesc,
			allEscfns,
			nth(7, er),
			allPfns,
			nth(2, pr),
			allEscbis,
			hasu,
			allTargs,
		}
	}
}

// Collects every effect variable a raw type expression mentions, so an escaping effect-polymorphic value
// is allowed exactly when the function's declared return type publishes that effect to its caller.
func xaFncapRawtEvars(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			ev := xaEffTokenName(x)
			return xaFncapRawtEvars(
				rem,
				func() any { if stringp(ev) { return xaFncapAddCap(ev, acc) }; return acc }(),
			)
		} else if pairp(x) {
			return xaFncapRawtEvars(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else {
			return xaFncapRawtEvars(rem, acc)
		}
	}
}

// Early-out predicate testing whether a raw type expression tree contains any `!e` effect variable token.
func xaFncapRawtHasEvarP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			if stringp(xaEffTokenName(x)) {
				return true
			} else {
				return xaFncapRawtHasEvarP(rem)
			}
		} else if pairp(x) {
			return xaFncapRawtHasEvarP(alCons(alHead(x), alCons(alTail(x), rem)))
		} else {
			return xaFncapRawtHasEvarP(rem)
		}
	}
}

// True when any element of a raw parameter type list is a compound list (only compound types can carry `(fn ... eff)`).
func xaFncapRawpsHasPairP(ps any) any {
	if (ps == nil) {
		return nil
	} else if pairp(alHead(ps)) {
		return true
	} else {
		return xaFncapRawpsHasPairP(alTail(ps))
	}
}

// Single pass over `stypes` keys indexing `" ?gfn:"` and `" ?fneffdecl:"` entries and detecting return-effect polymorphism.
func xaFncapIndexStypes(ks any, stypes any, gfn any, fneff any, retp any) any {
	if (ks == nil) {
		return []any{gfn, fneff, retp}
	} else {
		k := alHead(ks)
		n := alLen(k)
		if ((n >= 6) && alTruthy(stringEqAt(k, 0, " ?gfn:"))) {
			fn := alSub(k, 6, n)
			g := alGet(stypes, k)
			nretp := func() any { if (alTruthy(retp) || (alTail(g) == nil)) { return retp }; return xaFncapRawtHasEvarP([]any{alTail(g)}) }()
			return xaFncapIndexStypes(alTail(ks), stypes, alPut(gfn, fn, g), fneff, nretp)
		} else if ((n >= 12) && alTruthy(stringEqAt(k, 0, " ?fneffdecl:"))) {
			return xaFncapIndexStypes(
				alTail(ks),
				stypes,
				gfn,
				alPut(fneff, alSub(k, 12, n), alGet(stypes, k)),
				retp,
			)
		} else {
			return xaFncapIndexStypes(alTail(ks), stypes, gfn, fneff, retp)
		}
	}
}

// Precomputes effect-annotated parameter lists for every function in `gfn` that declares compound parameter types.
func xaFncapBuildEpm(ks any, gfn any, fneff any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		fn := alHead(ks)
		rawps := alHead(alGet(gfn, fn))
		if alTruthy(xaFncapRawpsHasPairP(rawps)) {
			eps := xaFncapEffParamsLoop(
				rawps,
				0,
				func() any { if (fneff == nil) { return nil }; return alGet(fneff, fn) }(),
				nil,
			)
			return xaFncapBuildEpm(
				alTail(ks),
				gfn,
				fneff,
				func() any { if (eps == nil) { return acc }; return alPut(acc, fn, eps) }(),
			)
		} else {
			return xaFncapBuildEpm(alTail(ks), gfn, fneff, acc)
		}
	}
}

// Builds compact lookup tables `#(gfn-idx fneff-idx eff-params-idx has-ret-evars-p upstr)` once per `xa-check-fn-caps-mod`.
func xaFncapBuildIdx(stypes any, upstr any) any {
	if ((stypes == nil) ||
		((xaSbHasP(" ?has_gen", stypes) == nil) && (xaSbHasP(" ?has_fneffdecl", stypes) == nil))) {
		return []any{nil, nil, nil, nil, upstr}
	} else {
		ir := xaFncapIndexStypes(mapKeys(stypes), stypes, map[any]any{}, map[any]any{}, nil)
		gfn0 := nth(0, ir)
		fneff0 := nth(1, ir)
		retp := nth(2, ir)
		gfn := func() any { if (alLen(gfn0) == 0) { return nil }; return gfn0 }()
		fneff := func() any { if (alLen(fneff0) == 0) { return nil }; return fneff0 }()
		epm0 := func() any { if (gfn == nil) { return nil }; return xaFncapBuildEpm(mapKeys(gfn), gfn, fneff, map[any]any{}) }()
		epm := func() any { if ((epm0 == nil) || (alLen(epm0) == 0)) { return nil }; return epm0 }()
		return []any{gfn, fneff, epm, retp, upstr}
	}
}

// Scans one function into `(rec1 . has5-p)`, or `nil` for extern/bodyless declarations, using precomputed `fidx`.
func xaFncapInitOne(fn any, fncaps any, funs any, globs any, stypes any, notc any, fidx any) any {
	frec := xaSbGetVal(fn, funs)
	if ((frec == nil) || (nth(3, frec) == nil)) {
		return nil
	} else {
		params := nth(2, frec)
		body := nth(3, frec)
		gfn := func() any { if (fidx == nil) { return nil }; return alAt(fidx, 0) }()
		fneff := func() any { if (fidx == nil) { return nil }; return alAt(fidx, 1) }()
		ghit := func() any {
			if (!(fidx == nil)) {
				if (gfn == nil) {
					return nil
				} else {
					return alGet(gfn, fn)
				}
			} else if (stypes == nil) {
				return nil
			} else {
				return xaSbGetVal(alCat(" ?gfn:", fn), stypes)
			}
		}()
		rawps := func() any { if (ghit == nil) { return nil }; return alHead(ghit) }()
		bnd0 := xaFncapInitBnd(params, rawps, nil)
		efdecl := func() any {
			if (!(fidx == nil)) {
				if (fneff == nil) {
					return nil
				} else {
					return alGet(fneff, fn)
				}
			} else if ((stypes == nil) || (xaSbHasP(" ?has_fneffdecl", stypes) == nil)) {
				return nil
			} else {
				return xaSbGetVal(alCat(" ?fneffdecl:", fn), stypes)
			}
		}()
		efset := func() any { if (efdecl == nil) { return nil }; return xaStrListToAvl(efdecl, nil) }()
		retefs := func() any { if ((ghit == nil) || (alTail(ghit) == nil) || ((!(fidx == nil)) && (alAt(fidx, 3) == nil))) { return nil }; return xaFncapRawtEvars([]any{alTail(ghit)}, nil) }()
		effctx := []any{
			stypes,
			fn,
			efset,
			notc,
			retefs,
			func() any { if (ghit == nil) { return nil }; return alTail(ghit) }(),
			fidx,
		}
		rec := xaFncapScanExprs(body, bnd0, funs, globs, effctx)
		chit := xaSbGet(fn, fncaps)
		cspec := func() any { if ((chit == nil) || (alTail(chit) == nil)) { return nil }; return alTail(chit) }()
		dcaps := func() any { if (cspec == nil) { return nil }; return alHead(cspec) }()
		rec1 := func() any {
			if alTruthy(xaStrInListP("dyn", dcaps)) {
				c1 := (256 | nth(0, rec))
				return []any{
					c1,
					nth(1, rec),
					nth(2, rec),
					nth(3, rec),
					nth(4, rec),
					nth(5, rec),
					nth(6, rec),
					nth(7, rec),
					nth(8, rec),
					nth(9, rec),
					nth(10, rec),
				}
			} else {
				return rec
			}
		}()
		return alCons(rec1, (!(alTail(alTail(alTail(alTail(frec)))) == nil)))
	}
}

// True when a scanned function summary may need post-typecheck let/lambda annotation stripping.
func xaFncapRecNeedsLaP(rec1 any, has5 any) any {
	return alOr(
		has5,
		func() any {
			return ((!((nth(9, rec1) & 10) == 0)) ||
				(!(nth(5, rec1) == nil)) ||
				(!(nth(7, rec1) == nil)) ||
				(!(nth(10, rec1) == nil)))
		},
	)
}

// Sequential capability-summary scanner over `names`, collecting `tbl`, `depnames`, `hasu`, and per-feature function sets.
func xaFncapInitInfoSeq(names any, fncaps any, funs any, globs any, stypes any, notc any, fidx any, tbl any, depnames any, hasu any, uqfns any, lafns any, sqfns any) any {
	if (names == nil) {
		return []any{tbl, reverse(depnames), hasu, uqfns, reverse(lafns), reverse(sqfns)}
	} else {
		fn := alHead(names)
		r := xaFncapInitOne(fn, fncaps, funs, globs, stypes, notc, fidx)
		if (r == nil) {
			return xaFncapInitInfoSeq(
				alTail(names),
				fncaps,
				funs,
				globs,
				stypes,
				notc,
				fidx,
				tbl,
				depnames,
				hasu,
				uqfns,
				lafns,
				sqfns,
			)
		} else {
			rec1 := alHead(r)
			has5 := alTail(r)
			h := nth(9, rec1)
			ndep := func() any { if ((nth(2, rec1) == nil) && (nth(10, rec1) == nil)) { return depnames }; return alCons(fn, depnames) }()
			nuq := func() any { if alTruthy(xaFncapRecNeedsUqP(rec1, fidx)) { return alPut(uqfns, fn, true) }; return uqfns }()
			nla := func() any { if alTruthy(xaFncapRecNeedsLaP(rec1, has5)) { return alCons(fn, lafns) }; return lafns }()
			nsq := func() any { if ((h & 4) == 0) { return sqfns }; return alCons(fn, sqfns) }()
			return xaFncapInitInfoSeq(
				alTail(names),
				fncaps,
				funs,
				globs,
				stypes,
				notc,
				fidx,
				xaSbPut(fn, rec1, tbl),
				ndep,
				(hasu | h),
				nuq,
				nla,
				nsq,
			)
		}
	}
}

// Worker loop scanning one slice of function names into IPC-safe `(fn rec1 has5)` or `('deep . fn)` entries.
func xaFncapInitChunkLoop(names any, fncaps any, funs any, globs any, stypes any, notc any, fidx any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fn := alHead(names)
		r := xaFncapInitOne(fn, fncaps, funs, globs, stypes, notc, fidx)
		if (r == nil) {
			return xaFncapInitChunkLoop(alTail(names), fncaps, funs, globs, stypes, notc, fidx, acc)
		} else {
			rec1 := alHead(r)
			has5 := alTail(r)
			return xaFncapInitChunkLoop(
				alTail(names),
				fncaps,
				funs,
				globs,
				stypes,
				notc,
				fidx,
				alCons(func() any { if alTruthy(xaAstExceedsDepthP(rec1, 200)) { return alCons(alSym("deep"), fn) }; return []any{fn, rec1, has5} }(), acc),
			)
		}
	}
}

// `pmap-vec` worker entry scanning one slice of functions for `xa-fncap-init-info-par`.
func xaFncapInitChunkWorker(task any) any {
	return xaFncapInitChunkLoop(
		alAt(task, 0),
		alAt(task, 1),
		alAt(task, 2),
		alAt(task, 3),
		alAt(task, 4),
		alAt(task, 5),
		alAt(task, 6),
		nil,
	)
}

// Builds the vector of chunk tasks for parallel `xa-fncap-init-info-par`.
func xaFncapMkInitTasks(chunks any, fncaps any, funs any, globs any, stypes any, notc any, fidx any, acc any) any {
	if (chunks == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaFncapMkInitTasks(
			alTail(chunks),
			fncaps,
			funs,
			globs,
			stypes,
			notc,
			fidx,
			alCons([]any{alHead(chunks), fncaps, funs, globs, stypes, notc, fidx}, acc),
		)
	}
}

// Merges one chunk's `(fn rec1 has5)` / `('deep . fn)` records into the capability summary tables in exact order.
func xaFncapMergeInitItems(items any, tbl any, depnames any, hasu any, uqfns any, lafns any, sqfns any, fncaps any, funs any, globs any, stypes any, notc any, fidx any) any {
	if (items == nil) {
		return []any{tbl, depnames, hasu, uqfns, lafns, sqfns}
	} else {
		it := alHead(items)
		if alEq(alHead(it), alSym("deep")) {
			fn := alTail(it)
			r := xaFncapInitOne(fn, fncaps, funs, globs, stypes, notc, fidx)
			rec1 := alHead(r)
			has5 := alTail(r)
			h := nth(9, rec1)
			ndep := func() any { if ((nth(2, rec1) == nil) && (nth(10, rec1) == nil)) { return depnames }; return alCons(fn, depnames) }()
			nuq := func() any { if alTruthy(xaFncapRecNeedsUqP(rec1, fidx)) { return alPut(uqfns, fn, true) }; return uqfns }()
			nla := func() any { if alTruthy(xaFncapRecNeedsLaP(rec1, has5)) { return alCons(fn, lafns) }; return lafns }()
			nsq := func() any { if ((h & 4) == 0) { return sqfns }; return alCons(fn, sqfns) }()
			return xaFncapMergeInitItems(
				alTail(items),
				xaSbPut(fn, rec1, tbl),
				ndep,
				(hasu | h),
				nuq,
				nla,
				nsq,
				fncaps,
				funs,
				globs,
				stypes,
				notc,
				fidx,
			)
		} else {
			fn := nth(0, it)
			rec1 := nth(1, it)
			has5 := nth(2, it)
			h := nth(9, rec1)
			ndep := func() any { if ((nth(2, rec1) == nil) && (nth(10, rec1) == nil)) { return depnames }; return alCons(fn, depnames) }()
			nuq := func() any { if alTruthy(xaFncapRecNeedsUqP(rec1, fidx)) { return alPut(uqfns, fn, true) }; return uqfns }()
			nla := func() any { if alTruthy(xaFncapRecNeedsLaP(rec1, has5)) { return alCons(fn, lafns) }; return lafns }()
			nsq := func() any { if ((h & 4) == 0) { return sqfns }; return alCons(fn, sqfns) }()
			return xaFncapMergeInitItems(
				alTail(items),
				xaSbPut(fn, rec1, tbl),
				ndep,
				(hasu | h),
				nuq,
				nla,
				nsq,
				fncaps,
				funs,
				globs,
				stypes,
				notc,
				fidx,
			)
		}
	}
}

// Merges all parallel chunk vectors from `xa-fncap-init-info-par` in exact chunk order.
func xaFncapMergeInitVec(resVec any, idx any, n any, tbl any, depnames any, hasu any, uqfns any, lafns any, sqfns any, fncaps any, funs any, globs any, stypes any, notc any, fidx any) any {
	if (idx >= n) {
		return []any{tbl, reverse(depnames), hasu, uqfns, reverse(lafns), reverse(sqfns)}
	} else {
		m := xaFncapMergeInitItems(
			alAt(resVec, idx),
			tbl,
			depnames,
			hasu,
			uqfns,
			lafns,
			sqfns,
			fncaps,
			funs,
			globs,
			stypes,
			notc,
			fidx,
		)
		return xaFncapMergeInitVec(
			resVec,
			alWrap((idx + 1)),
			n,
			nth(0, m),
			nth(1, m),
			nth(2, m),
			nth(3, m),
			nth(4, m),
			nth(5, m),
			fncaps,
			funs,
			globs,
			stypes,
			notc,
			fidx,
		)
	}
}

// Scans all module functions to build initial capability records using precomputed `fidx`, parallelizing via
// `pmap-vec` only for large non-sandbox modules (>=1024 defs) so small/medium compiles stay single-threaded with no extra GC.
func xaFncapInitInfoPar(names any, fncaps any, funs any, globs any, stypes any, notc any, fidx any, sb any) any {
	n := xaListLen(names)
	if ((sb == nil) && (n >= 1024)) {
		nw := 8
		chunks := xaO2SplitNamesLoop(names, nw, alWrap(alDiv(n, nw)), alMod(n, nw), nil)
		tasks := xaFncapMkInitTasks(chunks, fncaps, funs, globs, stypes, notc, fidx, nil)
		rv := pmapVec(xaFncapInitChunkWorker, tasks)
		return xaFncapMergeInitVec(
			rv,
			0,
			alLen(rv),
			map[any]any{},
			nil,
			0,
			map[any]any{},
			nil,
			nil,
			fncaps,
			funs,
			globs,
			stypes,
			notc,
			fidx,
		)
	} else {
		return xaFncapInitInfoSeq(
			names,
			fncaps,
			funs,
			globs,
			stypes,
			notc,
			fidx,
			map[any]any{},
			nil,
			0,
			map[any]any{},
			nil,
			nil,
		)
	}
}

// Scans all module functions to build initial capability records (adding bit 256 for `!dyn`, seeding effect-annotated
// params in `bnd0`) and tracks uniqueness/typed-binder usage.
func xaFncapInitInfo(names any, fncaps any, funs any, globs any, stypes any, tbl any, depnames any, hasu any, notc any) any {
	fidx := xaFncapBuildIdx(stypes, nil)
	r := xaFncapInitInfoSeq(
		names,
		fncaps,
		funs,
		globs,
		stypes,
		notc,
		fidx,
		func() any { if (tbl == nil) { return map[any]any{} }; return tbl }(),
		depnames,
		hasu,
		map[any]any{},
		nil,
		nil,
	)
	return []any{nth(0, r), nth(1, r), nth(2, r)}
}

// Bitwise-ORs inferred capability masks from all direct and external `.xao2` dependencies into `mask`.
func xaFncapMergeDeps(deps any, info any, globs any, mask any) any {
	if (deps == nil) {
		return mask
	} else {
		d := alHead(deps)
		irec := xaSbGetVal(d, info)
		if (!(irec == nil)) {
			return xaFncapMergeDeps(alTail(deps), info, globs, (nth(0, irec) | mask))
		} else {
			xhit := xaFncapExtLookup(d, globs)
			if (xhit == nil) {
				return xaFncapMergeDeps(alTail(deps), info, globs, mask)
			} else {
				return xaFncapMergeDeps(alTail(deps), info, globs, (alTail(xhit) | mask))
			}
		}
	}
}

// Explicit-worklist helper computing the transitive capability bitmask of analyzed typed-effect arguments.
func xaFncapTargMaskWork(stk any, info any, globs any, stypes any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		ta := alHead(stk)
		rem := alTail(stk)
		kind := nth(3, ta)
		aval := nth(4, ta)
		if alEq(kind, alSym("fn")) {
			return xaFncapTargMaskWork(rem, info, globs, stypes, (acc | xaFncapFnMask(aval, info, globs)))
		} else if alEq(kind, alSym("bi")) {
			return xaFncapTargMaskWork(rem, info, globs, stypes, (acc | alTail(aval)))
		} else if alEq(kind, alSym("peff")) {
			return xaFncapTargMaskWork(rem, info, globs, stypes, (acc | nth(1, aval)))
		} else if alEq(kind, alSym("lamrec")) {
			m1 := xaFncapMergeDeps(nth(3, aval), info, globs, nth(0, aval))
			m2 := xaFncapMergeDeps(xaTrdynDropThunks(nth(4, aval), nil), info, globs, m1)
			nrem := xaAppendFast(nth(9, aval), rem)
			return xaFncapTargMaskWork(nrem, info, globs, stypes, (acc | m2))
		} else {
			return xaFncapTargMaskWork(rem, info, globs, stypes, acc)
		}
	}
}

// Explicit-worklist predicate testing whether any typed-effect arg (including those nested in analyzed lambda
// arguments) passes an unchecked dynamic value (`'dyn`).
func xaFncapTargsHasDynP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		ta := alHead(stk)
		kind := nth(3, ta)
		if alEq(kind, alSym("dyn")) {
			return true
		} else if alEq(kind, alSym("lamrec")) {
			return xaFncapTargsHasDynP(xaAppendFast(nth(9, nth(4, ta)), alTail(stk)))
		} else {
			return xaFncapTargsHasDynP(alTail(stk))
		}
	}
}

// Explicit-worklist predicate testing whether any typed-effect arg invokes a polymorphic effect var, effect-poly fn, or dynamic call (`ind`).
func xaFncapTargsHasPolyOrIndP(stk any, funs any, info any, globs any, stypes any) any {
	if (stk == nil) {
		return nil
	} else {
		ta := alHead(stk)
		rem := alTail(stk)
		kind := nth(3, ta)
		aval := nth(4, ta)
		if alEq(kind, alSym("dyn")) {
			return true
		} else if (alEq(kind, alSym("peff")) && (!(nth(2, aval) == nil))) {
			return true
		} else if alEq(kind, alSym("fn")) {
			irec := xaSbGetVal(aval, info)
			if (((!(stypes == nil)) && (!(xaSbGetVal(alCat(" ?fneffdecl:", aval), stypes) == nil))) ||
				alTruthy(xaFncapUnknownExtP(aval, funs, info, globs)) ||
				((!(irec == nil)) && alTruthy(nth(1, irec)))) {
				return true
			} else {
				return xaFncapTargsHasPolyOrIndP(rem, funs, info, globs, stypes)
			}
		} else if alEq(kind, alSym("lamrec")) {
			if (alTruthy(nth(1, aval)) || (!(nth(10, aval) == nil))) {
				return true
			} else {
				return xaFncapTargsHasPolyOrIndP(xaAppendFast(nth(9, aval), rem), funs, info, globs, stypes)
			}
		} else {
			return xaFncapTargsHasPolyOrIndP(rem, funs, info, globs, stypes)
		}
	}
}

// Propagates polymorphic call-site argument capability masks into the caller's bitmask when `callee` declares `!e` or `!dyn`.
func xaFncapMergeTargs(targs any, fncaps any, info any, globs any, stypes any, mask any) any {
	if (targs == nil) {
		return mask
	} else {
		ta := alHead(targs)
		callee := nth(0, ta)
		eevars := nth(2, ta)
		cdecl := func() any { if ((eevars == nil) || (stypes == nil)) { return nil }; return xaSbGetVal(alCat(" ?fneffdecl:", callee), stypes) }()
		prop := alOr(
			xaFncapAnyInListP(eevars, cdecl),
			func() any {
				return alAnd((!(eevars == nil)), func() any { return xaFncapFnHasdynP(callee, fncaps, info, globs) })
			},
		)
		if alTruthy(prop) {
			am := xaFncapTargMaskWork([]any{ta}, info, globs, stypes, 0)
			return xaFncapMergeTargs(alTail(targs), fncaps, info, globs, stypes, (mask | am))
		} else {
			return xaFncapMergeTargs(alTail(targs), fncaps, info, globs, stypes, mask)
		}
	}
}

// Enforces monomorphic and polymorphic capability bounds on all typed-effect call-site arguments in `targs`.
func xaFncapCheckTargsLoop(fn any, effdeclSet any, targs any, funs any, fncaps any, info any, globs any, stypes any) any {
	if (targs == nil) {
		return true
	} else {
		ta := alHead(targs)
		callee := nth(0, ta)
		emask := nth(1, ta)
		eevars := nth(2, ta)
		kind := nth(3, ta)
		aval := nth(4, ta)
		amask := xaFncapTargMaskWork([]any{ta}, info, globs, stypes, 0)
		if (eevars == nil) {
			if (!(alEqual((amask & emask), amask))) {
				panic(alCat("Capability error in ", alCat(fn, alCat(": argument to ", alCat(callee, alCat(" has effect ", alCat(xaFncapFmtMask(amask), alCat(" exceeding expected ", xaFncapFmtMask(emask)))))))))
			} else if alTruthy(xaFncapTargsHasPolyOrIndP([]any{ta}, funs, info, globs, stypes)) {
				panic(alCat("Capability error in ", alCat(fn, alCat(": polymorphic or dynamic effect argument to ", alCat(callee, alCat(" exceeds expected ", xaFncapFmtMask(emask)))))))
			} else {
				return xaFncapCheckTargsLoop(fn, effdeclSet, alTail(targs), funs, fncaps, info, globs, stypes)
			}
		} else {
			cdecl := func() any { if (stypes == nil) { return nil }; return xaSbGetVal(alCat(" ?fneffdecl:", callee), stypes) }()
			prop := alOr(
				xaFncapAnyInListP(eevars, cdecl),
				func() any {
					return xaFncapFnHasdynP(callee, fncaps, info, globs)
				},
			)
			_evok := func() any {
				if (alEq(kind, alSym("peff")) && alTruthy(prop)) {
					return xaFncapChkEvarsDecl(nth(2, aval), effdeclSet, fn, alCat("call to ", callee))
				} else if (alEq(kind, alSym("lamrec")) && alTruthy(prop) && (!(nth(10, aval) == nil))) {
					return xaFncapChkEvarsDecl(nth(10, aval), effdeclSet, fn, alCat("call to ", callee))
				} else {
					return true
				}
			}()
			return xaFncapCheckTargsLoop(fn, effdeclSet, alTail(targs), funs, fncaps, info, globs, stypes)
		}
	}
}

// Tests whether any typed-effect call-site argument passes an effectful callable into a `!dyn` callee (escaping effects).
func xaFncapTargsDynEeP(targs any, funs any, fncaps any, info any, globs any, stypes any) any {
	if (targs == nil) {
		return nil
	} else {
		ta := alHead(targs)
		callee := nth(0, ta)
		eevars := nth(2, ta)
		if ((!(eevars == nil)) &&
			alTruthy(xaFncapFnHasdynP(callee, fncaps, info, globs)) &&
			((!(alEqual(xaFncapTargMaskWork([]any{ta}, info, globs, stypes, 0), 0))) ||
				alTruthy(xaFncapTargsHasPolyOrUnkP([]any{ta}, funs, info, globs)))) {
			return true
		} else {
			return xaFncapTargsDynEeP(alTail(targs), funs, fncaps, info, globs, stypes)
		}
	}
}

// Tests whether any typed-effect call-site argument admitted an EFFECTFUL (or effect-unknown) callable where it
// becomes a first-class value the callee hands back: a container expanded at an effect-checked parameter, or a
// parameter whose effect variable the callee publishes in its declared return type, so the callable may come
// back out through the return value (a generated constructor such as `make-Router` or `HBox` always does, and
// so does `(def (wrap !e) ((f (fn (i64) i64 !e))) -> (fn (i64) i64 !e) !e f)`). Either way the closure can reach
// an `any`-typed or otherwise untyped slot, where an unaccounted dynamic call invokes it with no effect charged.
// Marking the module `has-ee` forces every such unaccounted dynamic call to declare `!dyn` (and every parallel
// worker to stay free of dynamic calls), while an effect-tracked one stays legal. `encl` names the function whose
// arguments `targs` are (nil at top level): a merely polymorphic argument it re-publishes is left to its callers.
func xaFncapTargsContEeP(targs any, encl any, funs any, info any, globs any, stypes any) any {
	if (targs == nil) {
		return nil
	} else {
		ta := alHead(targs)
		cont := (!(xaNthSafe(5, ta) == nil))
		if ((alTruthy(cont) || alTruthy(xaFncapRetPubsEvarsP(nth(0, ta), nth(2, ta), stypes))) &&
			((!(alEqual(xaFncapTargMaskWork([]any{ta}, info, globs, stypes, 0), 0))) ||
				(alTruthy(xaFncapTargsHasPolyOrUnkP([]any{ta}, funs, info, globs)) &&
					(alTruthy(cont) || (xaFncapTargRepubP(ta, encl, funs, info, globs, stypes) == nil))))) {
			return true
		} else {
			return xaFncapTargsContEeP(alTail(targs), encl, funs, info, globs, stypes)
		}
	}
}

// True when a polymorphic typed-effect argument `ta` carries only effect variables (a parameter's own `!e`, or
// those a lambda calls through) that the enclosing function `encl` publishes in its declared return type, as
// `(acr-child-spec id start)` does passing `start` on to `make-ChildSpec`. The callable then leaves `encl` only
// with a value whose type names those variables, so every caller instantiating them with an effectful callable
// is itself marked by `xa-fncap-targs-cont-ee-p`, the same rule that lets `encl` return such a value at all.
func xaFncapTargRepubP(ta any, encl any, funs any, info any, globs any, stypes any) any {
	kind := nth(3, ta)
	aval := nth(4, ta)
	evs := func() any {
		if alEq(kind, alSym("peff")) {
			return nth(2, aval)
		} else if (alEq(kind, alSym("lamrec")) &&
			(xaFncapTargsHasPolyOrUnkP(nth(9, aval), funs, info, globs) == nil)) {
			return nth(10, aval)
		} else {
			return nil
		}
	}()
	ghit := func() any { if ((encl == nil) || (stypes == nil)) { return nil }; return xaSbGetVal(alCat(" ?gfn:", encl), stypes) }()
	return ((!(evs == nil)) &&
		(!(ghit == nil)) &&
		(xaGtypEvarsMinus(evs, xaFncapRawtEvars([]any{alTail(ghit)}, nil), nil) == nil))
}

// True when `callee`'s declared return type mentions one of the effect variables `evs` that a typed-effect
// parameter of it carries, so a callable passed at that parameter may be returned or built into the result.
func xaFncapRetPubsEvarsP(callee any, evs any, stypes any) any {
	if ((evs == nil) || (stypes == nil)) {
		return nil
	} else {
		ghit := xaSbGetVal(alCat(" ?gfn:", callee), stypes)
		return alAnd(
			(!(ghit == nil)),
			func() any {
				return xaFncapAnyInListP(evs, xaFncapRawtEvars([]any{alTail(ghit)}, nil))
			},
		)
	}
}

// Module-wide `xa-fncap-targs-cont-ee-p` sweep across every analyzed function record.
func xaFncapAnyContEeP(names any, funs any, info any, globs any, stypes any) any {
	if (names == nil) {
		return nil
	} else {
		rec := xaSbGetVal(alHead(names), info)
		if ((!(rec == nil)) &&
			alTruthy(xaFncapTargsContEeP(nth(10, rec), alHead(names), funs, info, globs, stypes))) {
			return true
		} else {
			return xaFncapAnyContEeP(alTail(names), funs, info, globs, stypes)
		}
	}
}

// Runs one inter-procedural capability propagation sweep across functions with dependencies or polymorphic effect calls.
func xaFncapFpStep(names any, fncaps any, info any, globs any, stypes any, changed any) any {
	if (names == nil) {
		return alCons(changed, info)
	} else {
		fn := alHead(names)
		rec := xaSbGetVal(fn, info)
		if (rec == nil) {
			return xaFncapFpStep(alTail(names), fncaps, info, globs, stypes, changed)
		} else {
			ocaps := nth(0, rec)
			ncaps0 := xaFncapMergeDeps(nth(2, rec), info, globs, ocaps)
			ncaps := xaFncapMergeTargs(nth(10, rec), fncaps, info, globs, stypes, ncaps0)
			if (!(alEqual(ncaps, ocaps))) {
				nrec := []any{
					ncaps,
					nth(1, rec),
					nth(2, rec),
					nth(3, rec),
					nth(4, rec),
					nth(5, rec),
					nth(6, rec),
					nth(7, rec),
					nth(8, rec),
					nth(9, rec),
					nth(10, rec),
				}
				return xaFncapFpStep(alTail(names), fncaps, xaSbPut(fn, nrec, info), globs, stypes, true)
			} else {
				return xaFncapFpStep(alTail(names), fncaps, info, globs, stypes, changed)
			}
		}
	}
}

// Iterates `xa-fncap-fp-step` to a least fixpoint computing transitive capability masks across the call graph.
func xaFncapFpLoop(names any, fncaps any, info any, globs any, stypes any) any {
	if (names == nil) {
		return info
	} else {
		st := xaFncapFpStep(names, fncaps, info, globs, stypes, nil)
		if alTruthy(alHead(st)) {
			return xaFncapFpLoop(names, fncaps, alTail(st), globs, stypes)
		} else {
			return alTail(st)
		}
	}
}

// Verifies every capability declared on a function (other than `!dyn`) is permitted by the module's `--caps` allowlist.
func xaFncapChkDeclAllowed(fn any, dcaps any, allowed any) any {
	if (dcaps == nil) {
		return true
	} else {
		dc := alHead(dcaps)
		if (alEqual(dc, "dyn") || alTruthy(xaCapAllowedP(dc, allowed))) {
			return xaFncapChkDeclAllowed(fn, alTail(dcaps), allowed)
		} else {
			panic(alCat("Capability error in ", alCat(fn, alCat(": declared !", alCat(dc, " not allowed by module --caps")))))
		}
	}
}

// Verifies every transitively required capability is declared on the function (enforcing pure-by-default semantics).
func xaFncapChkInfCaps(fn any, icaps any, deffcaps any, hasdecl any, rawstr any) any {
	if (icaps == nil) {
		return true
	} else {
		ic := alHead(icaps)
		if alTruthy(xaCapAllowedP(ic, deffcaps)) {
			return xaFncapChkInfCaps(fn, alTail(icaps), deffcaps, hasdecl, rawstr)
		} else if alTruthy(hasdecl) {
			panic(alCat("Capability error in ", alCat(fn, alCat(": requires !", alCat(ic, alCat(" not in ", rawstr))))))
		} else {
			panic(alCat("Capability error in ", alCat(fn, alCat(": requires !", alCat(ic, alCat(" (functions are pure by default; annotate !", alCat(ic, " if intended)")))))))
		}
	}
}

// Looks up a function's transitive capability bitmask from local `info` or external `.xao2` `globs`.
func xaFncapFnMask(nm any, info any, globs any) any {
	irec := xaSbGetVal(nm, info)
	if (!(irec == nil)) {
		return nth(0, irec)
	} else {
		xhit := xaFncapExtLookup(nm, globs)
		if (xhit == nil) {
			return 0
		} else {
			return alTail(xhit)
		}
	}
}

// Checks whether a function is an external declaration with no `.xao2` capability summary (treated as
// potentially effectful).
func xaFncapUnknownExtP(nm any, funs any, info any, globs any) any {
	return alAnd(
		(xaSbHasP(nm, info) == nil),
		func() any {
			return alAnd(
				(xaFncapExtLookup(nm, globs) == nil),
				func() any {
					return func() any {
						frec := xaSbGetVal(nm, funs)
						return ((!(frec == nil)) && (nth(3, frec) == nil))
					}()
				},
			)
		},
	)
}

// Tests whether a local or external function carries the `!dyn` dynamic-effect permission.
func xaFncapFnHasdynP(nm any, fncaps any, info any, globs any) any {
	irec := xaSbGetVal(nm, info)
	if (!(irec == nil)) {
		if (!(alEqual((nth(0, irec) & 256), 0))) {
			return true
		} else {
			chit := xaSbGet(nm, fncaps)
			if ((chit == nil) || (alTail(chit) == nil)) {
				return nil
			} else {
				return alHead(xaFncapSplitDyn(alHead(alTail(chit)), nil, nil))
			}
		}
	} else {
		xhit := xaFncapExtLookup(nm, globs)
		if (xhit == nil) {
			return nil
		} else {
			return (!(alEqual((alTail(xhit) & 256), 0)))
		}
	}
}

// Enforces that every user function passed as a parallel worker
// (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) is strictly pure.
func xaFncapCheckPmapfns(fn any, pmapfns any, funs any, info any, globs any) any {
	if (pmapfns == nil) {
		return true
	} else {
		pfn := alHead(pmapfns)
		if ((!(alEqual(xaFncapFnMask(pfn, info, globs), 0))) ||
			alTruthy(xaFncapUnknownExtP(pfn, funs, info, globs))) {
			panic(alCat("Capability error in ", alCat(fn, alCat(": pmap target ", alCat(pfn, " must be pure")))))
		} else {
			return xaFncapCheckPmapfns(fn, alTail(pmapfns), funs, info, globs)
		}
	}
}

// Tests whether any dependency of a lambda is effectful, unknown-extern, or (when `chk-dyn`) carries `!dyn`.
func xaFncapAnyDepEffP(deps any, funs any, info any, globs any, chkDyn any, fncaps any) any {
	if (deps == nil) {
		return nil
	} else {
		d := alHead(deps)
		if ((!(alEqual(xaFncapFnMask(d, info, globs), 0))) ||
			alTruthy(xaFncapUnknownExtP(d, funs, info, globs)) ||
			(alTruthy(chkDyn) && alTruthy(xaFncapFnHasdynP(d, fncaps, info, globs)))) {
			return true
		} else {
			return xaFncapAnyDepEffP(alTail(deps), funs, info, globs, chkDyn, fncaps)
		}
	}
}

// Explicit-worklist predicate testing whether any typed-effect arg inside an escaping or worker lambda
// invokes a polymorphic effect var or passes an unknown external function (excluding plain `'dyn` indirection,
// which already sets `ind` and is enforced by pass 2 and `xa-fncap-check-pmap-ind`).
func xaFncapTargsHasPolyOrUnkP(stk any, funs any, info any, globs any) any {
	if (stk == nil) {
		return nil
	} else {
		ta := alHead(stk)
		rem := alTail(stk)
		kind := nth(3, ta)
		aval := nth(4, ta)
		if (alEq(kind, alSym("peff")) && (!(nth(2, aval) == nil))) {
			return true
		} else if (alEq(kind, alSym("fn")) && alTruthy(xaFncapUnknownExtP(aval, funs, info, globs))) {
			return true
		} else if alEq(kind, alSym("lamrec")) {
			if (!(nth(10, aval) == nil)) {
				return true
			} else {
				return xaFncapTargsHasPolyOrUnkP(xaAppendFast(nth(9, aval), rem), funs, info, globs)
			}
		} else {
			return xaFncapTargsHasPolyOrUnkP(rem, funs, info, globs)
		}
	}
}

// Decides whether a lambda record can perform or escape any side effect (directly or via callees,
// polymorphic effect vars, nested typed-effect calls, or nested escapes). A dyn pack's thunks do not make the
// lambda effectful (packing is a pure allocation), though an effectful one still marks the module's escape flag
// in `xa-fncap-check-elams`.
func xaFncapLamEffP(lam any, funs any, info any, globs any, fncaps any, stypes any) any {
	return alOr(
		(!(alEqual(nth(0, lam), 0))),
		func() any {
			return alOr(
				nth(2, lam),
				func() any {
					return alOr(
						(!(nth(7, lam) == nil)),
						func() any {
							return alOr(
								(!(xaNthSafe(10, lam) == nil)),
								func() any {
									return alOr(
										(!(alEqual(xaFncapTargMaskWork(nth(9, lam), info, globs, stypes, 0), 0))),
										func() any {
											return alOr(
												xaFncapTargsHasPolyOrUnkP(nth(9, lam), funs, info, globs),
												func() any {
													return alOr(
														xaFncapAnyDepEffP(nth(3, lam), funs, info, globs, true, fncaps),
														func() any {
															return alOr(
																xaFncapAnyDepEffP(xaTrdynDropThunks(nth(4, lam), nil), funs, info, globs, true, fncaps),
																func() any {
																	return xaFncapAnyDepEffP(nth(5, lam), funs, info, globs, true, fncaps)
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

// Enforces that every inline parallel-worker lambda is strictly pure.
func xaFncapCheckPelams(fn any, pelams any, funs any, info any, globs any, fncaps any, stypes any) any {
	if (pelams == nil) {
		return true
	} else if alTruthy(xaFncapLamEffP(alHead(pelams), funs, info, globs, fncaps, stypes)) {
		panic(alCat("Capability error in ", alCat(fn, ": pmap worker function must be pure")))
	} else {
		return xaFncapCheckPelams(fn, alTail(pelams), funs, info, globs, fncaps, stypes)
	}
}

// Describes an escaping first-class value in the `!dyn` diagnostic: an effect-carrying parameter or
// binding recorded by `xa-fncap-st-escpv` reads as one (a struct field carrying both `!e` and a concrete
// effect is not a builtin), every other entry is an effectful builtin.
func xaFncapEscWhat(nm any) any {
	if ((alLen(nm) > 5) && alEqual(alSub(nm, 0, 5), " ?pv ")) {
		return alCat("effect-carrying value ", alSub(nm, 5, alLen(nm)))
	} else {
		return alCat("effectful builtin ", nm)
	}
}

// Enforces that effectful builtins cannot escape as first-class values from non-`!dyn` functions and tracks
// module-wide `has-ee`.
func xaFncapCheckEscbis(fn any, hasdyn any, istop any, escbis any, hasEe any) any {
	if (escbis == nil) {
		return hasEe
	} else if ((istop == nil) && (hasdyn == nil)) {
		panic(alCat("Capability error in ", alCat(fn, alCat(": ", alCat(xaFncapEscWhat(alHead(escbis)), " cannot escape as first-class value without !dyn")))))
	} else {
		return true
	}
}

// Enforces that effectful user functions cannot escape as first-class values from non-`!dyn` functions and
// updates `has-ee`.
func xaFncapCheckEscfns(fn any, hasdyn any, istop any, escfns any, funs any, info any, globs any, hasEe any) any {
	if (escfns == nil) {
		return hasEe
	} else {
		efn := alHead(escfns)
		if ((!(alEqual(xaFncapFnMask(efn, info, globs), 0))) ||
			alTruthy(xaFncapUnknownExtP(efn, funs, info, globs))) {
			if ((istop == nil) && (hasdyn == nil) && (xaTrdynThunkFnP(efn) == nil)) {
				panic(alCat("Capability error in ", alCat(fn, alCat(": effectful function ", alCat(efn, " cannot escape as first-class value without !dyn")))))
			} else {
				return xaFncapCheckEscfns(fn, hasdyn, istop, alTail(escfns), funs, info, globs, true)
			}
		} else {
			return xaFncapCheckEscfns(fn, hasdyn, istop, alTail(escfns), funs, info, globs, hasEe)
		}
	}
}

// Enforces that effectful closures cannot escape as first-class values from non-`!dyn` functions and updates `has-ee`.
func xaFncapCheckElams(fn any, hasdyn any, istop any, elams any, funs any, info any, globs any, fncaps any, stypes any, hasEe any) any {
	if (elams == nil) {
		return hasEe
	} else if alTruthy(xaFncapLamEffP(alHead(elams), funs, info, globs, fncaps, stypes)) {
		if ((istop == nil) && (hasdyn == nil)) {
			panic(alCat("Capability error in ", alCat(fn, ": effectful closure cannot escape as first-class value without !dyn")))
		} else {
			return xaFncapCheckElams(fn, hasdyn, istop, alTail(elams), funs, info, globs, fncaps, stypes, true)
		}
	} else {
		return xaFncapCheckElams(
			fn,
			hasdyn,
			istop,
			alTail(elams),
			funs,
			info,
			globs,
			fncaps,
			stypes,
			alOr(
				hasEe,
				func() any {
					return xaFncapAnyDepEffP(
						xaTrdynKeepThunks(nth(4, alHead(elams)), nil),
						funs,
						info,
						globs,
						true,
						fncaps,
					)
				},
			),
		)
	}
}

// Checks whether any external `.xao2` dependency carries `!dyn` (bit 256), propagating `has-ee` across
// compilation units.
func xaFncapDepsExtDyneffP(deps any, info any, globs any) any {
	if (deps == nil) {
		return nil
	} else {
		d := alHead(deps)
		if (xaSbHasP(d, info) == nil) {
			xhit := xaFncapExtLookup(d, globs)
			if ((!(xhit == nil)) && numberp(alTail(xhit)) && (!(alEqual((alTail(xhit) & 256), 0)))) {
				return true
			} else {
				return xaFncapDepsExtDyneffP(alTail(deps), info, globs)
			}
		} else {
			return xaFncapDepsExtDyneffP(alTail(deps), info, globs)
		}
	}
}

// Pass 1 of capability enforcement: checks declared caps, typed-effect call-site bounds, parallel-worker purity,
// effectful escapes, and records ` ?xf <fn>` masks.
func xaFncapPass1Loop(names any, fncaps any, funs any, info any, globs any, stypes any, checkModP any, allowedMod any, hasModcaps any, hasEe any) any {
	if (names == nil) {
		return alCons(hasEe, globs)
	} else {
		fn := alHead(names)
		rec := xaSbGetVal(fn, info)
		if (rec == nil) {
			return xaFncapPass1Loop(
				alTail(names),
				fncaps,
				funs,
				info,
				globs,
				stypes,
				checkModP,
				allowedMod,
				hasModcaps,
				hasEe,
			)
		} else {
			chit := xaSbGet(fn, fncaps)
			cspec := func() any { if ((chit == nil) || (alTail(chit) == nil)) { return nil }; return alTail(chit) }()
			hasdecl := (!(cspec == nil))
			dcaps := func() any { if alTruthy(hasdecl) { return alHead(cspec) }; return nil }()
			rawstr := func() any { if alTruthy(hasdecl) { return alTail(cspec) }; return "" }()
			hasdyn := xaStrInListP("dyn", dcaps)
			efdecl := func() any { if ((stypes == nil) || (xaSbHasP(" ?has_fneffdecl", stypes) == nil)) { return nil }; return xaSbGetVal(alCat(" ?fneffdecl:", fn), stypes) }()
			efset := func() any { if (efdecl == nil) { return nil }; return xaStrListToAvl(efdecl, nil) }()
			_mck := func() any { if (alTruthy(checkModP) && alTruthy(hasModcaps)) { return xaFncapChkDeclAllowed(fn, dcaps, allowedMod) }; return true }()
			_tck := xaFncapCheckTargsLoop(fn, efset, nth(10, rec), funs, fncaps, info, globs, stypes)
			_pfk := xaFncapCheckPmapfns(fn, nth(6, rec), funs, info, globs)
			_plk := xaFncapCheckPelams(fn, nth(7, rec), funs, info, globs, fncaps, stypes)
			ee1 := xaFncapCheckEscbis(fn, hasdyn, nil, nth(8, rec), hasEe)
			ee2 := xaFncapCheckEscfns(fn, hasdyn, nil, nth(4, rec), funs, info, globs, ee1)
			ee3 := xaFncapCheckElams(fn, hasdyn, nil, nth(5, rec), funs, info, globs, fncaps, stypes, ee2)
			imask := nth(0, rec)
			_cck := func() any { if alEqual(imask, 0) { return true }; return xaFncapChkInfCaps(fn, xaMaskToCaps(imask), dcaps, hasdecl, rawstr) }()
			ee4 := alOr(
				ee3,
				func() any {
					return alOr(
						xaFncapTargsDynEeP(nth(10, rec), funs, fncaps, info, globs, stypes),
						func() any {
							return xaFncapDepsExtDyneffP(nth(2, rec), info, globs)
						},
					)
				},
			)
			dmask := xaCapsToMask(dcaps)
			globs1 := xaSbPut(
				alCat(" ?xd ", stringDowncase(fn)),
				dmask,
				xaSbPut(alCat(" ?xf ", stringDowncase(fn)), imask, globs),
			)
			return xaFncapPass1Loop(
				alTail(names),
				fncaps,
				funs,
				info,
				globs1,
				stypes,
				checkModP,
				allowedMod,
				hasModcaps,
				ee4,
			)
		}
	}
}

// Checks whether any parallel-worker lambda performs an indirect/dynamic closure call, directly or through a callee
// it calls (`xa-fncap-deps-poly-or-ind-p`).
func xaFncapPelamsIndP(pelams any, info any, stypes any) any {
	if (pelams == nil) {
		return nil
	} else if alTruthy(nth(1, alHead(pelams))) {
		return true
	} else if alTruthy(xaFncapDepsPolyOrIndP(nth(3, alHead(pelams)), info, stypes)) {
		return true
	} else {
		return xaFncapPelamsIndP(alTail(pelams), info, stypes)
	}
}

// True when one of the direct callees `deps` of a parallel worker is effect-polymorphic (` ?fneffdecl:`), so its
// effect at the call depends on arguments this pass cannot see (`(dispatch r x)` on an `(Router !io)`), or makes an
// effect-tracked dynamic call of its own (`ind` = `'tracked`), whose callback the type checker charges only to that
// callee's caller. Once effectful closures escape, either can run one inside the worker, which must stay pure. A
// callee with an untracked dynamic call is left to pass 2, which requires `!dyn` of it (and so purity checks reject it).
func xaFncapDepsPolyOrIndP(deps any, info any, stypes any) any {
	if (deps == nil) {
		return nil
	} else if alTruthy(xaFncapDepPolyOrIndP(alHead(deps), info, stypes)) {
		return true
	} else {
		return xaFncapDepsPolyOrIndP(alTail(deps), info, stypes)
	}
}

// One callee of `xa-fncap-deps-poly-or-ind-p`.
func xaFncapDepPolyOrIndP(d any, info any, stypes any) any {
	irec := xaSbGetVal(d, info)
	return (((!(irec == nil)) && alEq(nth(1, irec), alSym("tracked"))) ||
		((!(stypes == nil)) && (!(xaSbGetVal(alCat(" ?fneffdecl:", d), stypes) == nil))))
}

// Checks whether any parallel-worker target function performs an indirect/dynamic or effect-polymorphic call, itself
// or through a direct callee (`xa-fncap-deps-poly-or-ind-p`); a worker with effect-typed callback parameters counts
// too, since its arguments (list elements, fold accumulators) are unchecked.
func xaFncapPmapfnsIndP(pmapfns any, info any, stypes any) any {
	if (pmapfns == nil) {
		return nil
	} else {
		pfn := alHead(pmapfns)
		irec := xaSbGetVal(pfn, info)
		if (((!(irec == nil)) && alTruthy(nth(1, irec))) ||
			((!(irec == nil)) && alTruthy(xaFncapDepsPolyOrIndP(nth(2, irec), info, stypes))) ||
			((!(stypes == nil)) && (!(xaSbGetVal(alCat(" ?fneffdecl:", pfn), stypes) == nil))) ||
			(!(xaFncapCalleeEffParams(pfn, stypes) == nil))) {
			return true
		} else {
			return xaFncapPmapfnsIndP(alTail(pmapfns), info, stypes)
		}
	}
}

// Rejects dynamic closure calls inside parallel workers whenever the module has escaping effectful closures (`has-ee`).
func xaFncapCheckPmapInd(fn any, pmapfns any, pelams any, info any, stypes any, hasEe any, hasPi any) any {
	if ((pmapfns == nil) && (pelams == nil)) {
		return hasPi
	} else {
		lInd := xaFncapPelamsIndP(pelams, info, stypes)
		fInd := xaFncapPmapfnsIndP(pmapfns, info, stypes)
		if (alTruthy(lInd) && alTruthy(hasEe)) {
			panic("Capability error: pmap worker lambda cannot perform dynamic closure call when module has escaping effectful closures")
		} else if (alTruthy(fInd) && alTruthy(hasEe)) {
			panic(alCat("Capability error in ", alCat(fn, ": pmap target cannot perform dynamic closure call when module has escaping effectful closures")))
		} else {
			return alOr(hasPi, func() any { return alOr(lInd, func() any { return fInd }) })
		}
	}
}

// Maps each parameter symbol of a function to its 0-based positional index (keyed by name string) in an AVL table.
func xaFncapParamIdxMap(pnames any, idx any, acc any) any {
	if (pnames == nil) {
		return acc
	} else {
		return xaFncapParamIdxMap(alTail(pnames), (idx + 1), xaAvlPut(alStr(alHead(pnames)), idx, acc))
	}
}

// Checks whether an integer parameter index is already recorded in `xs`.
func xaFncapIntInListP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaFncapIntInListP(x, alTail(xs))
	}
}

// Walks a function body to verify all dynamic calls target unshadowed parameters of the function directly,
// returning the list of invoked parameter indices or `'bad` if any other indirect call occurs.
func xaFncapParamIndLoop(stk any, pmap any, pset any, funs any, info any, globs any, stypes any, pidxs any) any {
	if (stk == nil) {
		return pidxs
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := alHead(it)
		sh := alTail(it)
		if (pairp(expr) == nil) {
			return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return alSym("bad")
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
				case alSym("let"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
					} else {
						bnds := alHead(args)
						s1 := xaFncapPushLetRhss(bnds, sh, rem)
						nsh := xaSymSetAddList(xaO2LetBndNames(bnds, nil), sh)
						return xaFncapParamIndLoop(
							xaPushExprsWith(nsh, s1, alTail(args)),
							pmap,
							pset,
							funs,
							info,
							globs,
							stypes,
							pidxs,
						)
					}
				case alSym("let*"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
					} else {
						lr := xaFncapPushLetstar(alHead(args), sh, rem)
						return xaFncapParamIndLoop(
							xaPushExprsWith(alHead(lr), alTail(lr), alTail(args)),
							pmap,
							pset,
							funs,
							info,
							globs,
							stypes,
							pidxs,
						)
					}
				case alSym("mv-let"), alSym("bind"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
						return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
					} else {
						nsh := xaSymSetAddList(xaPureParamNames(alHead(args), nil), sh)
						s1 := alCons(alCons(nth(1, args), sh), xaPushExprsWith(nsh, rem, alTail(alTail(args))))
						return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
					}
				case alSym("lambda"):
					if (pairp(args) == nil) {
						return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
					} else {
						lh := xaParseLambdaHdr(args)
						allb := xaSymSetAddList(nth(1, lh), xaSymSetAddList(pset, sh))
						lr := xaFncapAnalyzeLamWork(
							[]any{[]any{allb, nth(4, lh)}},
							funs,
							0,
							nil,
							nil,
							nil,
							nil,
							nil,
							nil,
							nil,
							0,
							nil,
							nil,
							nil,
							[]any{stypes, "", nil},
						)
						if (alTruthy(nth(1, lr)) || alTruthy(xaFncapHasUnknownExtP(nth(3, lr), funs, globs))) {
							return alSym("bad")
						} else {
							return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
						}
					}
				case alSym("cond"):
					return xaFncapParamIndLoop(
						xaFncapPushCond(args, sh, rem),
						pmap,
						pset,
						funs,
						info,
						globs,
						stypes,
						pidxs,
					)
				case alSym("case"):
					if (pairp(args) == nil) {
						return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
					} else {
						return xaFncapParamIndLoop(
							alCons(alCons(alHead(args), sh), xaFncapPushCase(alTail(args), sh, rem)),
							pmap,
							pset,
							funs,
							info,
							globs,
							stypes,
							pidxs,
						)
					}
				case alSym("if"), alSym("and"), alSym("or"), alSym("progn"), alSym("catch-return"), alSym("return-val"), alSym("values"), alSym("with-arena"):
					return xaFncapParamIndLoop(
						xaPushExprsWith(sh, rem, args),
						pmap,
						pset,
						funs,
						info,
						globs,
						stypes,
						pidxs,
					)
				default:
					hn := alStr(hd)
					if alEqual(hn, "__xa_vec_lit") {
						return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs)
					} else if (alEqual(hn, "__xa_setq") || alEqual(hn, "__xa_uniq")) {
						s1 := func() any { if pairp(alTail(args)) { return alCons(alCons(nth(1, args), sh), rem) }; return rem }()
						return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
					} else if alEqual(hn, "__xa_while") {
						return xaFncapParamIndLoop(
							xaPushExprsWith(sh, rem, args),
							pmap,
							pset,
							funs,
							info,
							globs,
							stypes,
							pidxs,
						)
					} else if alTruthy(xaSbHasP(hn, sh)) {
						return alSym("bad")
					} else if (!(xaAvlGet(hn, pmap) == nil)) {
						pidx := alTail(xaAvlGet(hn, pmap))
						np := func() any { if alTruthy(xaFncapIntInListP(pidx, pidxs)) { return pidxs }; return alCons(pidx, pidxs) }()
						return xaFncapParamIndLoop(xaPushExprsWith(sh, rem, args), pmap, pset, funs, info, globs, stypes, np)
					} else if (!(xaSbGetVal(hn, funs) == nil)) {
						frec := xaSbGetVal(hn, funs)
						if ((xaListLen(args) == nth(1, frec)) &&
							(xaFncapUnknownExtP(hn, funs, info, globs) == nil) &&
							(xaFncapCalleeEffParams(hn, stypes) == nil) &&
							((stypes == nil) || (xaSbGetVal(alCat(" ?fneffdecl:", hn), stypes) == nil))) {
							return xaFncapParamIndLoop(
								xaPushExprsWith(sh, rem, args),
								pmap,
								pset,
								funs,
								info,
								globs,
								stypes,
								pidxs,
							)
						} else {
							return alSym("bad")
						}
					} else {
						hk := xaFncapHoKind(hn)
						if (hk == nil) {
							return xaFncapParamIndLoop(
								xaPushExprsWith(sh, rem, args),
								pmap,
								pset,
								funs,
								info,
								globs,
								stypes,
								pidxs,
							)
						} else if alEqual(hk, 3) {
							if (pairp(args) == nil) {
								return alSym("bad")
							} else {
								t0 := alHead(args)
								s1 := xaPushExprsWith(sh, rem, alTail(args))
								if (symbolp(t0) && (xaSbHasP(alStr(t0), sh) == nil)) {
									tn := alStr(t0)
									ph := xaAvlGet(tn, pmap)
									if (!(ph == nil)) {
										pidx := alTail(ph)
										np := func() any { if alTruthy(xaFncapIntInListP(pidx, pidxs)) { return pidxs }; return alCons(pidx, pidxs) }()
										return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, np)
									} else if (alTruthy(xaSbHasP(tn, funs)) &&
										(xaFncapUnknownExtP(tn, funs, info, globs) == nil) &&
										((stypes == nil) || (xaSbGetVal(alCat(" ?fneffdecl:", tn), stypes) == nil))) {
										return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
									} else if ((!(xaBuiltinInfo(xaBiName(tn)) == nil)) &&
										(xaFncapHoKind(tn) == nil) &&
										(xaExternCP(tn, stypes) == nil)) {
										return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
									} else {
										return alSym("bad")
									}
								} else if alTruthy(xaFncapIsInlineLamP(t0)) {
									lh := xaParseLambdaHdr(alTail(t0))
									nsh := xaSymSetAddList(nth(1, lh), sh)
									return xaFncapParamIndLoop(
										xaPushExprsWith(nsh, s1, nth(4, lh)),
										pmap,
										pset,
										funs,
										info,
										globs,
										stypes,
										pidxs,
									)
								} else {
									return alSym("bad")
								}
							}
						} else if (alEqual(hk, 0) || alEqual(hk, 1)) {
							if (pairp(args) == nil) {
								return alSym("bad")
							} else {
								t0 := alHead(args)
								s1 := xaPushExprsWith(sh, rem, alTail(args))
								if alTruthy(xaFncapIsInlineLamP(t0)) {
									lh := xaParseLambdaHdr(alTail(t0))
									nsh := xaSymSetAddList(nth(1, lh), sh)
									return xaFncapParamIndLoop(
										xaPushExprsWith(nsh, s1, nth(4, lh)),
										pmap,
										pset,
										funs,
										info,
										globs,
										stypes,
										pidxs,
									)
								} else if (symbolp(t0) &&
									(xaSbHasP(alStr(t0), sh) == nil) &&
									alTruthy(xaSbHasP(alStr(t0), funs)) &&
									(xaFncapUnknownExtP(alStr(t0), funs, info, globs) == nil) &&
									((stypes == nil) || (xaSbGetVal(alCat(" ?fneffdecl:", alStr(t0)), stypes) == nil))) {
									return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs)
								} else {
									return alSym("bad")
								}
							}
						} else {
							return xaFncapParamIndLoop(
								xaPushExprsWith(sh, rem, args),
								pmap,
								pset,
								funs,
								info,
								globs,
								stypes,
								pidxs,
							)
						}
					}
				}
			}
		}
	}
}

