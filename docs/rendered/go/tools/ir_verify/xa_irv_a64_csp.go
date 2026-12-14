// [Alien pure view (go) | 173 fns, 0 structs | 0 effectful]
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
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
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
func alApply(fn any, args any) any { _ = args; return fn }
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

// Symbol or string name of evidence head `x` ("" for anything else).
// local
func xavA64CspHead(x any) string {
	if pairp(x) {
		h := alHead(x)
		if (symbolp(h) || stringp(h)) {
			return alStr(h)
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Name of an atom (symbol or string), else "".
// local
func xavA64CspAtom(x any) string {
	if (symbolp(x) || stringp(x)) {
		return alStr(x)
	} else {
		return ""
	}
}

// The unique `(csp-v1 ...)` section of evidence sections `secs`, or a diagnostic string (unknown or duplicate section).
// local
func xavA64CspFindSec(secs any, found any) any {
	if (secs == nil) {
		if (found == nil) {
			return "evidence lacks its (csp-v1 ...) section"
		} else {
			return found
		}
	} else if (!pairp(secs)) {
		return "malformed evidence section list"
	} else if alEqual(xavA64CspHead(alHead(secs)), "csp-v1") {
		if (found == nil) {
			return xavA64CspFindSec(alTail(secs), alHead(secs))
		} else {
			return "duplicate (csp-v1 ...) evidence section"
		}
	} else if alTruthy(func() any {
		h := xavA64CspHead(alHead(secs))
		return (alEqual(h, "tier2-v1") || alEqual(h, "air-fn") || alEqual(h, "rodata"))
	}()) {
		return xavA64CspFindSec(alTail(secs), found)
	} else {
		return alCat("unknown evidence section: ", xavA64CspHead(alHead(secs)))
	}
}

// Canonical path name of an imap / def / origin path form: "main", "fast", "slow", "rt-cold", "dup" (`(dup K)`, the
// K-th duplicate of an instruction's hot code a pass copied, K >= 1) or "pro" (`(pro)`, a shrink-wrapped frame push
// between a prefix and the body), else "".
// local
func xavA64CspPath(p any) string {
	s := func() any { if pairp(p) { return xavA64CspHead(p) }; return xavA64CspAtom(p) }()
	if (pairp(p) && alEqual(s, "rt-cold") && (xavListLen(p) == 2) && alTruthy(fixnump(nth(1, p)))) {
		return "rt-cold"
	} else if (pairp(p) &&
		alEqual(s, "dup") &&
		(xavListLen(p) == 2) &&
		alTruthy(fixnump(nth(1, p))) &&
		(nth(1, p) >= 1)) {
		return "dup"
	} else if (pairp(p) && alEqual(s, "pro") && (alTail(p) == nil)) {
		return "pro"
	} else if pairp(p) {
		return ""
	} else if (alEqual(s, "main") || alEqual(s, "fast") || alEqual(s, "slow")) {
		return s
	} else {
		return ""
	}
}

// Diagnostic for a malformed `(BLK IDX PATH START END)` imap entry list, or nil.
// local
func xavA64CspImapShapeErr(es any) *string {
	if (es == nil) {
		return nil
	} else if (!pairp(es)) {
		return "malformed (imap ...) section"
	} else if alTruthy(func() any {
		e := alHead(es)
		return (!(pairp(e) &&
			(xavListLen(e) == 5) &&
			alTruthy(fixnump(nth(0, e))) &&
			alTruthy(fixnump(nth(1, e))) &&
			(!(alEqual(xavA64CspPath(nth(2, e)), ""))) &&
			alTruthy(fixnump(nth(3, e))) &&
			alTruthy(fixnump(nth(4, e)))))
	}()) {
		return alCat("malformed imap range: ", alStr(alHead(es)))
	} else {
		return xavA64CspImapShapeErr(alTail(es))
	}
}

// True when `as` is a non-empty list of `(PATH MACH-IDX RES-POS)` anchors.
// local
func xavA64CspAnchorsP(as any) bool {
	return (pairp(as) &&
		alTruthy(xavListFold(
			func(ok bool, a any) bool {
				return (alTruthy(ok) &&
					pairp(a) &&
					(((xavListLen(a) == 3) && (!(alEqual(xavA64CspPath(nth(0, a)), "")))) ||
						((xavListLen(a) == 4) && alTruthy(xavA64CspDupAnchorP(a)) && stringp(nth(3, a)))) &&
					alTruthy(fixnump(nth(1, a))) &&
					alTruthy(fixnump(nth(2, a))))
			},
			true,
			as,
		)))
}

// True for a duplicate-range anchor `(dup J POS LOC)` (the value computed again by a copy of its position's code, in
// register LOC of its own).
// local
func xavA64CspDupAnchorP(a any) bool {
	return (pairp(a) && (xavListLen(a) == 4) && alEqual(xavA64CspAtom(nth(0, a)), "dup"))
}

// Location of anchor `a` of a def record of location `loc`: its own for a duplicate-range anchor.
// local
func xavA64CspAnchorLoc(a []any, loc string) string {
	if alTruthy(xavA64CspDupAnchorP(a)) {
		return nth(3, a)
	} else {
		return loc
	}
}

// Diagnostic for a malformed `(VID ((PATH J RES) | (dup J RES LOC) ...) LOC)` def list, or nil.
// local
func xavA64CspDefShapeErr(ds any) *string {
	if (ds == nil) {
		return nil
	} else if (!pairp(ds)) {
		return "malformed (def ...) section"
	} else if alTruthy(func() any {
		d := alHead(ds)
		return (!(pairp(d) &&
			(xavListLen(d) == 3) &&
			stringp(nth(0, d)) &&
			alTruthy(xavA64CspAnchorsP(nth(1, d))) &&
			stringp(nth(2, d))))
	}()) {
		return alCat("malformed def record: ", alStr(alHead(ds)))
	} else {
		return xavA64CspDefShapeErr(alTail(ds))
	}
}

// Diagnostic for a malformed `(IDX ORIGIN SP)` call record list, or nil.
// local
func xavA64CspCallsShapeErr(recs any) *string {
	if (recs == nil) {
		return nil
	} else if (!pairp(recs)) {
		return "malformed (calls ...) section"
	} else if alTruthy(func() any {
		r := alHead(recs)
		return (!(pairp(r) &&
			(xavListLen(r) == 3) &&
			alTruthy(fixnump(nth(0, r))) &&
			pairp(nth(1, r)) &&
			alTruthy(fixnump(nth(2, r)))))
	}()) {
		return alCat("malformed call record: ", alStr(alHead(recs)))
	} else {
		return xavA64CspCallsShapeErr(alTail(recs))
	}
}

// Diagnostic for a malformed `(site IDX (plan (REG CLASS OFF) ...))` record list, or nil (an empty plan is legal: a
// converted call with nothing live in caller-saved registers).
// local
func xavA64CspSitesShapeErr(sites any) *string {
	if (sites == nil) {
		return nil
	} else if (!pairp(sites)) {
		return "malformed site list"
	} else if alTruthy(func() any {
		s := alHead(sites)
		return (!(alEqual(xavA64CspHead(s), "site") &&
			(xavListLen(s) == 3) &&
			alTruthy(fixnump(nth(1, s))) &&
			alEqual(xavA64CspHead(nth(2, s)), "plan") &&
			alTruthy(xavA64CspPlanShapeP(alTail(nth(2, s))))))
	}()) {
		return alCat("malformed site record: ", alStr(alHead(sites)))
	} else {
		return xavA64CspSitesShapeErr(alTail(sites))
	}
}

// True when every plan entry is `("xN"|"dN" val|raw|fp OFF)`.
// local
func xavA64CspPlanShapeP(ents any) bool {
	if (ents == nil) {
		return true
	} else if (!pairp(ents)) {
		return nil
	} else if alTruthy(func() any {
		e := alHead(ents)
		return alAnd(
			pairp(e),
			func() any {
				return alAnd(
					(xavListLen(e) == 3),
					func() any {
						return alAnd(
							stringp(nth(0, e)),
							func() any {
								return alAnd(
									fixnump(nth(2, e)),
									func() any {
										return func() any {
											c := xavA64CspAtom(nth(1, e))
											return (alEqual(c, "val") || alEqual(c, "raw") || alEqual(c, "fp"))
										}()
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xavA64CspPlanShapeP(alTail(ents))
	} else {
		return nil
	}
}

// `xs` without its first `k` elements.
// local
func xavA64CspDrop(xs any, k int64) any {
	if ((k <= 0) || (!pairp(xs))) {
		return xs
	} else {
		return xavA64CspDrop(alTail(xs), alWrap((k - 1)))
	}
}

// True for an instruction that ends a straight-line run: a label, branch, call, return or trap.
// local
func xavA64CspCutP(ins []any) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("ret"), alSym("br"), alSym("bl"), alSym("blr"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// True for a branch or return that ends a machine basic block (calls do not).
// local
func xavA64CspBrP(ins []any) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("ret"), alSym("br"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// True for an unconditional transfer (no fallthrough successor).
// local
func xavA64CspUncondP(ins []any) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("b"), alSym("b-far"), alSym("ret"), alSym("br"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// Branch target label of `ins` (the last label-like operand of a branch), or nil.
// local
func xavA64CspBrTgt(ins []any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("b"), alSym("b-far"):
		return xavI1(ins)
	case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"):
		return xavI2(ins)
	case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
		return xavI3(ins)
	default:
		return nil
	}
}

// Verifier noreturn routine set (`bl` of one is followed by `brk #0`): every `rt_err_*` except returning `rt_err_i64_msg`,
// plus the bounds, divide, stack, fuel, capability and out-of-memory traps.
func xavA64CspNoreturnP(lbl any) bool {
	return (stringp(lbl) &&
		(!(alEqual(lbl, "rt_err_i64_msg"))) &&
		(alTruthy(xavStrStartsWithP(lbl, "rt_err_")) ||
			alEqual(lbl, "rt_prim_oob") ||
			alEqual(lbl, "rt_prim_oob_val") ||
			alEqual(lbl, "rt_div_zero") ||
			alEqual(lbl, "rt_sb_stack_err") ||
			alEqual(lbl, "rt_sandbox_fuel_err") ||
			alEqual(lbl, "rt_sb_cap_err") ||
			alEqual(lbl, "rt_gc_oom") ||
			alEqual(lbl, "rt_fatal_str")))
}

// GPR read mask of `ins`: value sources plus the base (and index) register of every memory access.
// local
func xavA64CspGprReads(ins []any) int64 {
	base := func() any {
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case alSym("ldur-x"), alSym("ldr-x"), alSym("ldur-w"), alSym("ldr-w"), alSym("ldur-h"), alSym("ldr-h"), alSym("ldur-b"), alSym("ldr-b"), alSym("ldursw-x"), alSym("ldrsw-x"), alSym("ldursh-x"), alSym("ldrsh-x"), alSym("ldursb-x"), alSym("ldrsb-x"), alSym("ldur-d"), alSym("ldr-d"), alSym("ldur-s"), alSym("ldr-s"), alSym("ldur-q"), alSym("ldr-q"), alSym("stur-x"), alSym("str-x"), alSym("stur-w"), alSym("str-w"), alSym("stur-h"), alSym("str-h"), alSym("stur-b"), alSym("str-b"), alSym("stur-d"), alSym("str-d"), alSym("stur-s"), alSym("str-s"), alSym("stur-q"), alSym("str-q"), alSym("ldr-rx"), alSym("ldr-rd"), alSym("str-rx"), alSym("str-rd"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldaxr-x"), alSym("ldaxr-w"):
			return xavI2(ins)
		case alSym("ldp-off"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("ldp-post"), alSym("stp-pre"):
			return xavI3(ins)
		default:
			return -1
		}
	}()
	dyn := xavA64DynIndex(ins)
	return ((xavA64GprValReadMask(ins) | func() any { if (alTruthy(fixnump(base)) && (base >= 0) && (base < 31)) { return xavBit(base) }; return 0 }()) | func() any { if (alTruthy(fixnump(dyn)) && (dyn >= 0) && (dyn < 31) && (!(alEqual(dyn, base)))) { return xavBit(dyn) }; return 0 }())
}

// FP/SIMD read mask of `ins`: compute sources plus the stored registers of FP and Q stores.
// local
func xavA64CspFpReads(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("stur-d"), alSym("str-d"), alSym("stur-s"), alSym("str-s"), alSym("stur-q"), alSym("str-q"), alSym("str-rd"):
		return xavA64Vbit(xavI1(ins))
	case alSym("stp-d-off"), alSym("stp-q-off"):
		return (xavA64Vbit(xavI1(ins)) | xavA64Vbit(xavI2(ins)))
	default:
		return xavA64FpSrcMask(ins)
	}
}

// `(base . (lo . hi))` of a store to `[base + off]` (single, pair, partial or FP), or nil.
// local
func xavA64CspStoreSpan(ins []any) any {
	isSt, base, lo, hi := xavA64StoreSpan(ins)
	if (alTruthy(isSt) && (!(alEq(alHead(ins), alSym("stp-pre"))))) {
		return alCons(base, alCons(lo, hi))
	} else {
		return nil
	}
}

// `(base . (lo . width))` of an immediate-offset load (single or pair), or nil.
// local
func xavA64CspLoadSpan(ins []any) any {
	op := alHead(ins)
	w := xavA64LoadWidth(op)
	pairP := member(op, []any{alSym("ldp-off"), alSym("ldp-d-off"), alSym("ldp-q-off")})
	if ((w == 0) || alEq(op, alSym("ldp-post")) || (xavA64DynIndex(ins) >= 0)) {
		return nil
	} else {
		return alCons(func() any { if alTruthy(pairP) { return xavI3(ins) }; return xavI2(ins) }(), alCons(xavA64LoadOff(ins), w))
	}
}

// True when op stores a full 8-byte X register word (single or pair).
// local
func xavA64CspXstoreP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stur-x"), alSym("str-x"), alSym("stp-off"):
		return true
	default:
		return nil
	}
}

// Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k), or -1 when unknown (xzr counts as 0).
// local
func xavA64CspConst(v []any, i int64, k int64, r int64, acc int64) int64 {
	if (r == 31) {
		return 0
	} else if (i >= k) {
		return acc
	} else {
		ins := alAt(v, i)
		return xavA64CspConst(
			v,
			alWrap((i + 1)),
			k,
			r,
			func() any {
				if (alEq(alHead(ins), alSym("movz")) && alEqual(xavI1(ins), r)) {
					return alWrap(alShl(xavI2(ins), alWrap((16 * xavI3(ins)))))
				} else if (alEq(alHead(ins), alSym("movk")) && alEqual(xavI1(ins), r) && (acc >= 0)) {
					return (alWrap((acc - (acc & alWrap(alShl(65535, alWrap((16 * xavI3(ins)))))))) | alWrap(alShl(xavI2(ins), alWrap((16 * xavI3(ins))))))
				} else if (!((xavA64GprWriteMask(ins) & xavBit(r)) == 0)) {
					return -1
				} else {
					return acc
				}
			}(),
		)
	}
}

// First index of the frame push `(stp-pre 29 30 31 -2)` in v[i, n), or -1.
// local
func xavA64CspPush(v []any, i int64, n int64) int64 {
	if (i >= n) {
		return -1
	} else if alEqual(alAt(v, i), []any{alSym("stp-pre"), 29, 30, 31, -2}) {
		return i
	} else {
		return xavA64CspPush(v, alWrap((i + 1)), n)
	}
}

// Association lookup of `k` in alist `xs`, or nil.
// local
func xavA64CspAlist(k any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(alHead(xs)), k) {
		return alHead(xs)
	} else {
		return xavA64CspAlist(k, alTail(xs))
	}
}

// `xb` without register `r` when the write mask `wm` (-1: unconditionally) covers it.
// local
func xavA64CspXbDrop(r int64, xb any, wm int64) any {
	if ((wm & xavBit(r)) == 0) {
		return xb
	} else {
		return xavListFold(
			func(acc any, e any) any {
				if alEqual(alHead(e), r) {
					return acc
				} else {
					return append(acc, []any{e})
				}
			},
			nil,
			xb,
		)
	}
}

// Straight-line x29-relative address registers `xb` (`(reg . off)`, `off` nil when x29-derived with an unknown
// offset) after `ins`, over every GPR: moves, `add`/`sub` immediates (`i12` forms shifted by 12) and register adds of
// a known `movz` constant (`kb`: constant registers) keep exact offsets; any other write of an x29-derived source makes
// the destination unknown; other writes drop the register.
// local
func xavA64CspXbStep(ins []any, xb any, kb any) any {
	op := alHead(ins)
	wm := xavA64GprWriteMask(ins)
	d := xavI1(ins)
	src := xavA64GprValReadMask(ins)
	b2 := xavA64CspFb(xavI2(ins), xb)
	b3 := xavA64CspFb(xavI3(ins), xb)
	subP := member(op, []any{alSym("sub-i"), alSym("sub-i12"), alSym("sub-r")})
	off := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("mov-rr"):
			return b2
		case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"):
			if alTruthy(fixnump(b2)) {
				k := func() any { if alTruthy(member(op, []any{alSym("add-i12"), alSym("sub-i12")})) { return alWrap((xavI3(ins) * 4096)) }; return xavI3(ins) }()
				if alTruthy(subP) {
					return alWrap((b2 - k))
				} else {
					return alWrap((b2 + k))
				}
			} else {
				return b2
			}
		case alSym("add-r"), alSym("sub-r"):
			c3 := xavA64CspAlist(xavI3(ins), kb)
			if (alTruthy(fixnump(b2)) && pairp(c3)) {
				if alTruthy(subP) {
					return alWrap((b2 - alTail(c3)))
				} else {
					return alWrap((b2 + alTail(c3)))
				}
			} else if ((!(b2 == nil)) || (!(b3 == nil))) {
				return alSym("unk")
			} else {
				return nil
			}
		default:
			if alTruthy(xavA64CspAnyFbP(src, xb)) {
				return alSym("unk")
			} else {
				return nil
			}
		}
	}()
	if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
		return xavA64CspXbDropMask(xb, wm)
	} else if ((wm == 0) || (!alTruthy(fixnump(d))) || (d >= 31)) {
		return xb
	} else if (off == nil) {
		return xavA64CspXbDrop(d, xb, -1)
	} else {
		return alCons(alCons(d, func() any { if alEq(off, alSym("unk")) { return nil }; return off }()), xavA64CspXbDrop(d, xb, -1))
	}
}

// x29 offset of address register `r` under `xb`: 0 for x29 itself, the recorded offset, `unk` for an x29-derived
// register of unknown offset, else nil.
// local
func xavA64CspFb(r any, xb any) any {
	if alEqual(r, 29) {
		return 0
	} else if (!alTruthy(fixnump(r))) {
		return nil
	} else if pairp(xavA64CspAlist(r, xb)) {
		o := alTail(xavA64CspAlist(r, xb))
		if (o == nil) {
			return alSym("unk")
		} else {
			return o
		}
	} else {
		return nil
	}
}

// True when a register of read mask `m` is x29 or x29-derived under `xb`.
// local
func xavA64CspAnyFbP(m int64, xb any) bool {
	return ((!((m & xavBit(29)) == 0)) ||
		alTruthy(xavListFold(
			func(acc bool, e any) bool {
				return (alTruthy(acc) || (!((m & xavBit(alHead(e))) == 0)))
			},
			nil,
			xb,
		)))
}

// `xb` without the registers of write mask `wm`.
// local
func xavA64CspXbDropMask(xb any, wm int64) any {
	return xavListFold(
		func(acc any, e any) any {
			if ((wm & xavBit(alHead(e))) == 0) {
				return append(acc, []any{e})
			} else {
				return acc
			}
		},
		nil,
		xb,
	)
}

// Constant registers `kb` (`(reg . value)`) after `ins`: `movz` defines, `movk` updates, any other write drops.
// local
func xavA64CspKbStep(ins []any, kb any) any {
	op := alHead(ins)
	d := xavI1(ins)
	wm := xavA64GprWriteMask(ins)
	old := func() any { if alTruthy(fixnump(d)) { return xavA64CspAlist(d, kb) }; return nil }()
	kb1 := xavA64CspXbDropMask(kb, wm)
	if alEq(op, alSym("movz")) {
		return alCons(alCons(d, alWrap(alShl(xavI2(ins), alWrap((16 * xavI3(ins)))))), kb1)
	} else if (alEq(op, alSym("movk")) && pairp(old)) {
		acc := alTail(old)
		return alCons(alCons(d, (alWrap((acc - (acc & alWrap(alShl(65535, alWrap((16 * xavI3(ins)))))))) | alWrap(alShl(xavI2(ins), alWrap((16 * xavI3(ins))))))), kb1)
	} else {
		return kb1
	}
}

// `(lo . hi)` x29-relative byte span of store `ins` under the address registers `xb`, `unk` for a store through an
// x29-derived register of unknown offset, or nil for a non-frame store.
// local
func xavA64CspFspan(ins []any, xb any) any {
	sp := xavA64CspStoreSpan(ins)
	adj := func() any { if pairp(sp) { return xavA64CspFb(alHead(sp), xb) }; return nil }()
	if (adj == nil) {
		return nil
	} else if alEq(adj, alSym("unk")) {
		return alSym("unk")
	} else {
		return alCons(alWrap((adj + alHead(alTail(sp)))), alWrap((adj + alTail(alTail(sp)))))
	}
}

// True when vector register `r` holds a nil vector at `j`: its last write in v(p, j] is `v-dup-gpr` of a GPR holding 7.
// local
func xavA64CspVnilP(v []any, p int64, j int64, r any) bool {
	if (j <= p) {
		return nil
	} else if (!((xavA64FpDestMask(alAt(v, j)) & xavA64Vbit(r)) == 0)) {
		ins := alAt(v, j)
		return (alEq(alHead(ins), alSym("v-dup-gpr")) &&
			(xavA64CspConst(v, alWrap((p + 1)), j, xavI3(ins), -1) == 7))
	} else {
		return xavA64CspVnilP(v, p, alWrap((j - 1)), r)
	}
}

// True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
// `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
// The GC footprint words are restricted further by xav-a64-csp-pro-store-err.
// local
func xavA64CspProSrcOk(v []any, p int64, i int64, r any, woff any) bool {
	if (!alTruthy(fixnump(r))) {
		return nil
	} else if ((r == 31) || ((r >= 19) && (r <= 25))) {
		return true
	} else if ((r == 16) || (r == 17)) {
		c := xavA64CspConst(v, alWrap((p + 1)), i, r, -1)
		if alEqual(woff, -8) {
			return (c >= 0)
		} else {
			return (c == 7)
		}
	} else {
		return nil
	}
}

// True for the instruction at `i` of the frame-setup sequence after the push at `p` (`xb`: x29-derived address
// registers): frame pointer and stack adjustments, `x16`/`x17` constants and frame addresses, the nil vector, stores of
// prologue sources (xav-a64-csp-pro-src-ok, `d8..d15`, nil vectors) and the uncounted `stp Rt, xzr, [x29, #-16]` raw
// save with its zero count. The first other instruction ends it.
func xavA64CspProP(v []any, p int64, i int64, xb any) bool {
	ins := alAt(v, i)
	op := alHead(ins)
	fs := xavA64CspFspan(ins, xb)
	w0 := func() any { if pairp(fs) { return alHead(fs) }; return nil }()
	w1 := func() any { if pairp(fs) { return alWrap((alHead(fs) + 8)) }; return nil }()
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("mov-rr"):
		return alEqual(ins, []any{alSym("mov-rr"), 29, 31})
	case alSym("sub-i"), alSym("sub-i12"):
		return ((alEqual(xavI1(ins), 31) && alEqual(xavI2(ins), 31)) ||
			((alEqual(xavI1(ins), 16) || alEqual(xavI1(ins), 17)) && alEqual(xavI2(ins), 29)))
	case alSym("add-i"):
		return ((alEqual(xavI1(ins), 16) || alEqual(xavI1(ins), 17)) && alEqual(xavI2(ins), 29))
	case alSym("sub-ext"):
		return (alEqual(xavI1(ins), 31) && alEqual(xavI2(ins), 31))
	case alSym("movz"), alSym("movk"):
		return (alEqual(xavI1(ins), 16) || alEqual(xavI1(ins), 17))
	case alSym("v-dup-gpr"):
		return (alEqual(xavI3(ins), 16) || alEqual(xavI3(ins), 17))
	case alSym("stur-x"), alSym("str-x"):
		return (pairp(fs) && alTruthy(xavA64CspProSrcOk(v, p, i, xavI1(ins), w0)))
	case alSym("stp-off"):
		return (pairp(fs) &&
			((alEqual(xavI2(ins), 31) && alEqual(xavI3(ins), 29) && alEqual(xavI4(ins), -2)) ||
				(alTruthy(xavA64CspProSrcOk(v, p, i, xavI1(ins), w0)) &&
					alTruthy(xavA64CspProSrcOk(v, p, i, xavI2(ins), w1)))))
	case alSym("stur-d"), alSym("str-d"):
		return (pairp(fs) && alTruthy(fixnump(xavI1(ins))) && (xavI1(ins) >= 8) && (xavI1(ins) <= 15))
	case alSym("stp-d-off"):
		return (pairp(fs) &&
			alTruthy(fixnump(xavI1(ins))) &&
			(xavI1(ins) >= 8) &&
			(xavI1(ins) <= 15) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(xavI2(ins) >= 8) &&
			(xavI2(ins) <= 15))
	case alSym("stur-q"), alSym("str-q"):
		return (pairp(fs) && alTruthy(xavA64CspVnilP(v, p, alWrap((i - 1)), xavI1(ins))))
	case alSym("stp-q-off"):
		return (pairp(fs) &&
			alTruthy(xavA64CspVnilP(v, p, alWrap((i - 1)), xavI1(ins))) &&
			alTruthy(xavA64CspVnilP(v, p, alWrap((i - 1)), xavI2(ins))))
	default:
		return nil
	}
}

// First index at or after `i` outside the prologue region of the push at `p`, or n.
func xavA64CspProEnd(v []any, p int64, i int64, n int64, xb any) int64 {
	if (i >= n) {
		return n
	} else if alTruthy(xavA64CspProP(v, p, i, xb)) {
		return xavA64CspProEnd(v, p, alWrap((i + 1)), n, xavA64CspXbStep(alAt(v, i), xb, nil))
	} else {
		return i
	}
}

// Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1.
// local
func xavA64CspHdr(v []any, i int64, e int64, xb any) int64 {
	if (i >= e) {
		return -1
	} else {
		fs := xavA64CspFspan(alAt(v, i), xb)
		if (pairp(fs) && (alHead(fs) < 0) && (alTail(fs) > -8)) {
			return i
		} else {
			return xavA64CspHdr(v, alWrap((i + 1)), e, xavA64CspXbStep(alAt(v, i), xb, nil))
		}
	}
}

// Last index in the region v[i, e) of a store overlapping `[x29 - 8*(N+1), x29)`, at least `last`.
// local
func xavA64CspLastFpStore(v []any, i int64, e int64, nn int64, last int64, xb any) int64 {
	if (i >= e) {
		return last
	} else {
		fs := xavA64CspFspan(alAt(v, i), xb)
		return xavA64CspLastFpStore(
			v,
			alWrap((i + 1)),
			e,
			nn,
			func() any { if (pairp(fs) && (alHead(fs) < 0) && (alTail(fs) > alWrap((-8 * alWrap((nn + 1)))))) { return i }; return last }(),
			xavA64CspXbStep(alAt(v, i), xb, nil),
		)
	}
}

// Slot count written by the header store `h` of the region of the push at `p`: the constant of `Rt2` of
// `stp Rt1, Rt2, [x29, #-16]` or of `Rt` of `stur Rt, [x29, #-8]`; 0 for any other shape.
// local
func xavA64CspHdrCount(v []any, p int64, h int64) int64 {
	ins := alAt(v, h)
	if (alEq(alHead(ins), alSym("stp-off")) && alEqual(xavI3(ins), 29) && alEqual(xavI4(ins), -2)) {
		return xavA64CspConst(v, alWrap((p + 1)), h, xavI2(ins), -1)
	} else if (alEq(alHead(ins), alSym("stur-x")) && alEqual(xavI2(ins), 29) && alEqual(xavI3(ins), -8)) {
		return xavA64CspConst(v, alWrap((p + 1)), h, xavI1(ins), -1)
	} else {
		return 0
	}
}

// `(N . PEND)` of the first counted prologue region of v[i, n): the count its header writes and the index of its last
// footprint store, or `(0 . -1)` when no frame-push region writes a count (frameless, uncounted, bare trap pads).
// local
func xavA64CspFrameFrom(v []any, i int64, n int64) any {
	p := xavA64CspPush(v, i, n)
	e := func() any { if (p < 0) { return -1 }; return xavA64CspProEnd(v, p, alWrap((p + 1)), n, nil) }()
	h := func() any { if (p < 0) { return -1 }; return xavA64CspHdr(v, alWrap((p + 1)), e, nil) }()
	nn := func() any { if (h < 0) { return 0 }; return xavA64CspHdrCount(v, p, h) }()
	if (p < 0) {
		return alCons(0, -1)
	} else if (nn > 0) {
		return alCons(nn, xavA64CspLastFpStore(v, alWrap((p + 1)), e, nn, h, nil))
	} else {
		return xavA64CspFrameFrom(v, alWrap((p + 1)), n)
	}
}

// `(N . PEND)` re-derived from the prologue regions of `v` (xav-a64-csp-frame-from).
func xavA64CspFrame(v []any) any {
	return xavA64CspFrameFrom(v, 0, alLen(v))
}

// Prologue-region map of `v`: a vector holding, at every index inside a frame-push region, the index of its push
// (-1 elsewhere).
// local
func xavA64CspProMap(v []any, i int64, n int64, acc []any, p int64, pe int64) []any {
	if (i >= n) {
		return alApply(vec, reverse(acc))
	} else {
		pushP := alEqual(alAt(v, i), []any{alSym("stp-pre"), 29, 30, 31, -2})
		p1 := func() any { if alTruthy(pushP) { return i }; return p }()
		pe1 := func() any {
			if alTruthy(pushP) {
				return xavA64CspProEnd(v, i, alWrap((i + 1)), n, nil)
			} else if (i >= pe) {
				return -1
			} else {
				return pe
			}
		}()
		return xavA64CspProMap(
			v,
			alWrap((i + 1)),
			n,
			alCons(func() any { if ((!alTruthy(pushP)) && (pe1 >= 0) && (i < pe1)) { return p1 }; return -1 }(), acc),
			p1,
			pe1,
		)
	}
}

// True when GPR `r` holds `7` at index `i` (region from `p`) or is a root register `x19..x22`.
// local
func xavA64CspRootOrNilP(v []any, p int64, i int64, r any) bool {
	return (alTruthy(fixnump(r)) &&
		(((r >= 19) && (r <= 22)) || (xavA64CspConst(v, alWrap((p + 1)), i, r, -1) == 7)))
}

// Diagnostic for a prologue-region store `ins` at `i` writing the count header (count `nn`, push at `p`), or nil:
// `stp Rt1, Rt2, [x29, #-16]` with `Rt2` the count and `Rt1` nil or a root register, `stur Rt, [x29, #-8]` with the
// count, or a zero count in an uncounted frame.
// local
func xavA64CspProHdrErr(v []any, p int64, i int64, nn int64, ins []any) *string {
	stpP := (alEq(alHead(ins), alSym("stp-off")) && alEqual(xavI3(ins), 29) && alEqual(xavI4(ins), -2))
	sturP := (alEq(alHead(ins), alSym("stur-x")) && alEqual(xavI2(ins), 29) && alEqual(xavI3(ins), -8))
	if (!(alTruthy(stpP) || alTruthy(sturP))) {
		return alCat("@", alStr(i), ": count header written by a store that is no counted header shape")
	} else if (!(xavA64CspHdrCount(v, p, i) == nn)) {
		return alCat("@", alStr(i), ": prologue count header does not store the slot count ", alStr(nn))
	} else if (alTruthy(stpP) && (nn > 0) && (!(alTruthy(xavA64CspRootOrNilP(v, p, i, xavI1(ins)))))) {
		return alCat("@", alStr(i), ": counted prologue stp slot 0 holds neither nil nor a root register")
	} else {
		return nil
	}
}

// True when the word at x29 offset `w` lies in the GC slot footprint `[x29 - 8*(N+1), x29 - 8)`.
// local
func xavA64CspInFpP(w int64, nn int64) bool {
	return ((nn > 0) && (w < -8) && (w >= alWrap((-8 * alWrap((nn + 1))))))
}

// Diagnostic for one prologue-region store at `i` (fs its x29 span, count `nn`, push at `p`), or nil: a header store
// must have a counted header shape (xav-a64-csp-pro-hdr-err); every GC slot word is written by an aligned 8-byte X
// store of nil or a root register `x19..x22` (never a D register, a raw callee-saved `x23..x25` or `xzr`) or by a
// nil Q vector.
// local
func xavA64CspProStoreErr(v []any, p int64, i int64, nn int64, fs any) *string {
	ins := alAt(v, i)
	op := alHead(ins)
	w0 := func() any { if pairp(fs) { return alHead(fs) }; return 0 }()
	if (!(pairp(fs) && (alHead(fs) < 0) && (alTail(fs) > alWrap((-8 * alWrap((nn + 1))))))) {
		return nil
	} else if (alTail(fs) > -8) {
		return xavA64CspProHdrErr(v, p, i, nn, ins)
	} else if (!((alWrap((0 - w0)) & 7) == 0)) {
		return alCat("@", alStr(i), ": prologue stores a misaligned word into a GC slot")
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("stur-x"), alSym("str-x"):
			return xavA64CspProWordOkP(v, p, i, nn, xavI1(ins), w0)
		case alSym("stp-off"):
			return alAnd(
				xavA64CspProWordOkP(v, p, i, nn, xavI1(ins), w0),
				func() any {
					return xavA64CspProWordOkP(v, p, i, nn, xavI2(ins), alWrap((w0 + 8)))
				},
			)
		case alSym("stur-q"), alSym("str-q"):
			return true
		case alSym("stp-q-off"):
			return true
		default:
			return nil
		}
	}()) {
		return nil
	} else {
		return alCat("@", alStr(i), ": prologue ", alStr(op), " writes a raw, FP or non-root word into the GC slot footprint")
	}
}

// True when GPR `r` may source the prologue word at x29 offset `w`: any prologue source outside the GC footprint, nil or
// a root register `x19..x22` inside it.
// local
func xavA64CspProWordOkP(v []any, p int64, i int64, nn int64, r any, w int64) bool {
	return ((!(alTruthy(xavA64CspInFpP(w, nn)))) || alTruthy(xavA64CspRootOrNilP(v, p, i, r)))
}

// Runtime routines the compiler lowers as non-safepoint `call.rt` (the verifier's copy of xa-be-a64-rt-nogc-p, its word
// builtins and the portable FFI helpers).
// local
func xavA64CspRtNogcNames() []any {
	return []any{
		"rt_cmp",
		"rt_b_eq",
		"rt_b_lt",
		"rt_b_gt",
		"rt_b_le",
		"rt_b_ge",
		"rt_b_not",
		"rt_cmp_i",
		"rt_b_len",
		"rt_b_nth",
		"rt_b_fxor",
		"rt_b_null",
		"rt_b_vecp",
		"rt_b_mapp",
		"rt_b_pidp",
		"rt_b_f64p",
		"rt_b_fx_lt",
		"rt_b_fx_gt",
		"rt_b_fx_le",
		"rt_b_fx_ge",
		"rt_b_fx_eq",
		"rt_b_fxand",
		"rt_b_fxxor",
		"rt_b_fxshl",
		"rt_b_fxshr",
		"rt_b_pairp",
		"rt_b_equal",
		"rt_el_core",
		"rt_b_fx_add",
		"rt_b_fx_sub",
		"rt_b_fx_mul",
		"rt_b_fx_div",
		"rt_b_fx_mod",
		"rt_b_slicep",
		"rt_b_length",
		"rt_b_f64_lt",
		"rt_b_f64_gt",
		"rt_b_f64_eq",
		"rt_rem_slot",
		"rt_b_num_eq",
		"rt_f64_both",
		"rt_b_symbolp",
		"rt_b_stringp",
		"rt_b_numberp",
		"rt_b_futurep",
		"rt_b_u8_vecp",
		"rt_b_vec_len",
		"rt_b_map_len",
		"rt_slice_chk",
		"rt_b_map_has",
		"rt_b_map_get",
		"rt_f64_unbox",
		"rt_f64_from_i64_u",
		"rt_crc32c_hw",
		"rt_b_fx_sub_v",
		"rt_b_f64_vecp",
		"rt_b_i64_vecp",
		"rt_b_f32_vecp",
		"rt_b_i32_vecp",
		"rt_equal_bool",
		"rt_b_slice_eq",
		"rt_val_to_i64",
		"rt_ryu_ent_mv",
		"rt_ryu_format",
		"rt_err_u8_rng",
		"rt_err_i32_rng",
		"rt_b_functionp",
		"rt_b_slice_len",
		"rt_b_char_code",
		"rt_b_slice_ref",
		"rt_arena_enter",
		"rt_big_cmp_abs",
		"rt_b_u8_vec_len",
		"rt_b_u8_vec_ref",
		"rt_b_u8_vec_sum",
		"rt_str_range_eq",
		"rt_b_bytes_byte",
		"rt_b_unix_close",
		"rt_b_f64_vec_len",
		"rt_b_i64_vec_len",
		"rt_b_f32_vec_len",
		"rt_b_i32_vec_len",
		"rt_b_string_find",
		"rt_b_i32_vec_ref",
		"rt_b_u8_vec_find",
		"rt_b_map_get_raw",
		"rt_b_map_has_raw",
		"rt_arena_exit_mv",
		"rt_b_char_code_at",
		"rt_b_string_eq_at",
		"rt_b_bytes_u32_at",
		"rt_val_to_raw_i64",
		"rt_w1d_in_nursery",
		"rt_b_string_length",
		"rt_b_bytes_skip_ws",
		"rt_arena_unwind_to",
		"rt_b_recv_deadline",
		"rt_b_f64_vec_sum_u",
		"rt_b_f64_vec_dot_u",
		"rt_b_recv_stash_put",
		"rt_b_shm_ring_close",
		"rt_w1d_vec_writable",
		"rt_w1d_hash_seed",
		"rt_map_get_str_range",
		"rt_b_map_get_sym_raw",
		"rt_b_map_has_sym_raw",
		"rt_b_map_get_id_sub",
		"rt_b_map_get_str_sub",
		"rt_b_bytes_find_byte",
		"rt_b_recv_stash_take",
		"rt_b_shm_ring_attach",
		"rt_sha1_blocks_shani",
		"rt_sha256_blocks_shani",
		"rt_arena_unwind_to_depth",
		"rt_b_bytes_find_non_ascii",
		"rt_b_bytes_find_html_special",
		"rt_b_i64_popcnt",
		"rt_b_i64_ctz",
		"rt_b_i64_clz",
		"rt_b_bytes_u16_at",
		"rt_b_bytes_u56_at",
		"rt_b_bytes_u16be_at",
		"rt_b_bytes_u32be_at",
		"rt_b_u8_vec_u16_at",
		"rt_b_u8_vec_u32_at",
		"rt_b_u8_vec_u56_at",
		"rt_b_fxmulhi",
		"rt_b_i64_bit_raw",
		"rt_w1d_strbuf_writable",
		"rt_aead_hw_probe",
		"rt_w1d_val_to_low_u64",
		"rt_b_u64_add_carry",
		"rt_b_u64_sub_borrow",
		"rt_b_u64_eq",
		"rt_b_u64_lt",
		"rt_b_u64_le",
		"rt_b_u64_gt",
		"rt_b_u64_ge",
		"rt_aead_aes128_ecb_hw",
		"rt_aead_aes_ecb_hw",
		"rt_aead_aes128_cbcmac_hw",
		"rt_aead_aes128_ctr_hw",
		"rt_aead_aes128_gcm_hw",
		"rt_aead_aes256_gcm_hw",
		"rt_aead_chacha20_avx2",
		"rt_aead_chacha20_avx512",
		"rt_aead_aes256_gcm_siv_hw",
		"rt_argon2_fill_block_avx512",
		"rt_argon2_fill_block_avx2",
		"rt_media_hw_probe",
		"rt_crc32_ieee_hw",
		"rt_adler32_hw",
		"rt_r4_byte_op_hw",
		"rt_r4_swizzle4_hw",
		"rt_r4_deinterleave_hw",
		"rt_r4_interleave_hw",
		"rt_r4_macc_u8_hw",
		"rt_r4_resample_h_hw",
		"rt_r4_resample_v16_hw",
		"rt_b_crc32_ieee_str",
		"rt_b_crc32_ieee_u8_vec",
		"rt_b_adler32_update",
		"rt_b_adler32_combine",
		"rt_ext_bytes_len",
		"rt_ext_bytes_u8_at",
		"rt_ext_bytes_u16_at",
		"rt_ext_bytes_u32_at",
		"rt_ext_bytes_eq",
		"rt_ext_bytes_eq_str_at",
		"rt_ext_bytes_cmp_str_range",
		"rt_ext_bytes_crc32c",
		"rt_mut_bytes_len",
		"rt_mut_bytes_u8_at",
		"rt_mut_bytes_u16_at",
		"rt_mut_bytes_u32_at",
		"rt_mut_bytes_set_u8",
		"rt_mut_bytes_set_u16",
		"rt_mut_bytes_set_u32",
		"rt_mut_bytes_set_i64",
		"rt_mut_bytes_fill",
		"rt_mut_bytes_copy_from",
		"rt_mut_bytes_swizzle4",
		"rt_mut_bytes_color_conv",
		"rt_mut_bytes_png_unfilter",
		"rt_mut_bytes_yuv420_to_rgba",
		"rt_ffi_find_json_special",
		"rt_ffi_skip_json_ws",
		"rt_ffi_span_eq",
		"rt_ffi_memeq",
		"rt_ffi_copy_at",
		"rt_ffi_memcpy",
		"rt_ffi_memset",
		"rt_ffi_read_u8",
		"rt_ffi_write_u8",
		"rt_ffi_read_i64_fx",
		"rt_ffi_read_i32",
		"rt_ffi_read_u32",
		"rt_ffi_write_i32",
		"rt_ffi_write_i64",
		"rt_ffi_write_f64",
		"rt_ffi_write_f32",
		"rt_ffi_read_u32_be",
		"rt_ffi_write_u32_be",
		"rt_ffi_write_u64_be",
		"rt_ffi_f64_dot_ptr_u",
		"rt_ffi_scan_copy_json_str",
		"rt_ffi_parse_i64_to",
		"rt_ffi_parse_f64_to",
		"rt_ffi_read_leb128_to",
		"rt_ffi_read_zigzag_to",
		"rt_ffi_read_zigzag_array",
		"rt_ffi_write_leb128",
		"rt_ffi_write_zigzag",
		"rt_ffi_write_zigzag_from",
		"rt_ffi_write_zigzag_array",
		"rt_ffi_write_bytes",
		"rt_ffi_write_i64_dec",
		"rt_ffi_zc_aes128_gcm_seal",
		"rt_ffi_zc_aes128_gcm_open",
		"rt_ffi_zc_aes256_gcm_seal",
		"rt_ffi_zc_aes256_gcm_open",
		"rt_ffi_zc_chacha20_poly1305_seal",
		"rt_ffi_zc_chacha20_poly1305_open",
		"rt_ffi_zc_sha256",
		"rt_ffi_zc_hmac_sha256",
		"rt_ext_bytes_f32_dot_at_u",
		"rt_ext_bytes_f32_l2_at_u",
		"rt_r5_fdct8x8_hw",
		"rt_r5_idct8x8_hw",
		"rt_r5_png_unfilter_hw",
		"rt_r5_media_ext_hw",
		"rt_r5_inflate_hw",
		"rt_r5_color_hw",
		"rt_r5_jdec_hw",
		"rt_r5_jenc_hw",
		"rt_r5_vp8_lpf_hw",
		"rt_r5_vp8l_xform_hw",
		"rt_ffi_memcpy_raw",
	}
}

// nogc runtime routines that are still no no-heap-regs callees (arena, variadic argv, GC metadata and the fixnum
// helpers that may promote), the verifier's copy of xa-be-a64-rt-nhr-p's exclusions.
// local
func xavA64CspRtNhrExclP(c string) bool {
	return (alTruthy(xavStrStartsWithP(c, "rt_arena_")) ||
		alTruthy(member(
			c,
			[]any{
				"rt_b_vec",
				"rt_b_add",
				"rt_b_sub",
				"rt_b_mul",
				"rt_b_list",
				"rt_b_print",
				"rt_b_apply",
				"rt_b_error",
				"rt_b_append",
				"rt_b_funcall",
				"rt_b_map_new",
				"rt_b_fx_sub_v",
				"rt_b_print_err",
				"rt_b_string_append",
				"rt_b_xa_jit_sandbox",
				"rt_b_xa_jit_sandbox_stats",
				"rt_b_xa_jit_sandbox_isolated",
				"rt_rem_slot",
				"rt_b_recv_stash_put",
				"rt_ffi_memset",
				"rt_fatal_str",
				"rt_w1d_in_nursery",
				"rt_w1d_vec_writable",
				"rt_w1d_hash_seed",
				"rt_w1d_strbuf_writable",
				"rt_b_fx_add",
				"rt_b_fx_sub",
				"rt_b_fx_mul",
				"rt_b_fx_div",
				"rt_b_fx_mod",
			},
		)))
}

// AIR-L `l.*` opcodes no no-heap-regs function may contain (allocation, polls, syscalls, barriers, heap and
// thread-context registers, arenas).
// local
func xavA64CspNhrLBadP(op string) bool {
	return (alTruthy(member(
			op,
			[]any{
				"l.alloc",
				"l.alloc.fill",
				"l.gc.poll",
				"l.sys",
				"l.store.wb",
				"l.fp.get",
				"l.hp.get",
				"l.hp.set",
				"l.hl.get",
				"l.hl.set",
				"l.tc.load",
				"l.tc.store",
			},
		)) ||
		alTruthy(xavStrStartsWithP(op, "l.arena")))
}

// Callee name of a call's operands (`(sym NAME)`, a string or a symbol first operand), or "".
// local
func xavA64CspCallee(args any) string {
	if (!pairp(args)) {
		return ""
	} else {
		a0 := alHead(args)
		if (pairp(a0) && alTruthy(member(xavA64CspHead(a0), []any{"sym", "str"})) && pairp(alTail(a0))) {
			return xavA64CspAtom(nth(1, a0))
		} else {
			return xavA64CspAtom(a0)
		}
	}
}

// No-heap-regs dependency state after one call (the verifier's copy of xa-be-a64-nhr-call-deps): `deps` (t: none yet,
// a list: module callees) or nil when the call is not provably heap-register free.
// local
func xavA64CspNhrCall(op string, args any, cls any, deps any, nogc map[any]any) any {
	c := xavA64CspCallee(args)
	if (alEqual(c, "") || alTruthy(xavAirClausesHasAttrP(cls, "safepoint"))) {
		return nil
	} else if alTruthy(member(op, []any{"call", "call.u", "tailcall", "tailcall.u"})) {
		return alCons(c, func() any { if alEq(deps, true) { return nil }; return deps }())
	} else if (alHas(nogc, c) && (!alTruthy(xavA64CspRtNhrExclP(c)))) {
		return deps
	} else {
		return nil
	}
}

// Dependency state of one parsed instruction `pi` = `(dsts op args clauses)`.
// local
func xavA64CspNhrInst(pi []any, deps any, nogc map[any]any) any {
	op := nth(1, pi)
	if (deps == nil) {
		return nil
	} else if (alTruthy(member(op, []any{"call", "call.u", "tailcall", "tailcall.u"})) ||
		alEqual(op, "call.rt") ||
		alEqual(op, "tailcall.rt")) {
		return xavA64CspNhrCall(op, nth(2, pi), nth(3, pi), deps, nogc)
	} else if (alEqual(op, "h.const") || alEqual(op, "h.refine") || alTruthy(xavStrStartsWithP(op, "v."))) {
		return deps
	} else if (alTruthy(xavStrStartsWithP(op, "l.")) && (!alTruthy(xavA64CspNhrLBadP(op)))) {
		return deps
	} else if alTruthy(member(op, []any{"ret", "jump", "br", "switch", "unreachable"})) {
		return deps
	} else if (alEqual(op, "trap") && (!(alEqual(xavA64CspCallee(nth(2, pi)), "user")))) {
		return deps
	} else {
		return nil
	}
}

// No-heap-regs dependency state of the parsed AIR function model `af` (xav-a64-csp-air-fn).
// local
func xavA64CspNhrFnDeps(af []any, nogc map[any]any) any {
	if alTruthy(alAt(af, 9)) {
		return nil
	} else {
		return xavListFold(
			func(deps any, b any) any {
				return xavA64CspNhrInst(
					alAt(b, 4),
					xavListFold(
						func(d any, pi any) any {
							return xavA64CspNhrInst(pi, d, nogc)
						},
						deps,
						alAt(b, 3),
					),
					nogc,
				)
			},
			true,
			alAt(af, 1),
		)
	}
}

// Greatest no-heap-regs fixpoint over `cands` (name -> deps): drop every candidate with a callee outside the set.
// local
func xavA64CspNhrFix(cands map[any]any) map[any]any {
	next := alMapFold(func(acc map[any]any, k string, deps any) map[any]any {
		if (pairp(deps) &&
			(!(alTruthy(xavListFold(
				func(ok bool, c any) bool {
					return (alTruthy(ok) && alHas(cands, c))
				},
				true,
				deps,
			))))) {
			return acc
		} else {
			return alNarrow[map[any]any](alPut(acc, k, deps))
		}
	}, map[any]any{}, cands)
	if (alLen(next) == alLen(cands)) {
		return cands
	} else {
		return xavA64CspNhrFix(next)
	}
}

// Prepared module of a dump for the csp shard: `(vec 'csp-prep lmod fns nhr legacy-p labels nogc)` with `fns` the parsed
// AIR function models by name, `nhr` the no-heap-regs function set, `labels` AIR name -> entry label from the entries'
// `(imap (fn NAME))` claims. A nil `lmod` prepares an AIR-free dump.
func xavA64CspPrep(lmod any, mirFns any, rtTbls []any) []any {
	nogc := xavListFold(
		func(m map[any]any, s any) map[any]any {
			return alNarrow[map[any]any](alPut(m, s, true))
		},
		map[any]any{},
		xavA64CspRtNogcNames(),
	)
	items := func() any { if (pairp(lmod) && pairp(alTail(lmod))) { return alTail(alTail(lmod)) }; return nil }()
	fns := xavListFold(
		func(m map[any]any, it any) map[any]any {
			if (pairp(it) && alEqual(xavA64CspHead(it), "func") && (xavListLen(it) >= 6)) {
				af := xavA64CspAirFn(it)
				if vecp(af) {
					return alNarrow[map[any]any](alPut(m, alAt(af, 0), af))
				} else {
					return m
				}
			} else {
				return m
			}
		},
		map[any]any{},
		func() any { if (xavListLen(items) >= 0) { return items }; return nil }(),
	)
	cands := alMapFold(func(m map[any]any, k string, af any) map[any]any {
		d := xavA64CspNhrFnDeps(af, nogc)
		if (d == nil) {
			return m
		} else {
			return alNarrow[map[any]any](alPut(m, k, d))
		}
	}, map[any]any{}, fns)
	return []any{
		alSym("csp-prep"),
		lmod,
		fns,
		xavA64CspNhrFix(cands),
		xavA64CspLegacyP(rtTbls),
		xavA64CspLabels(mirFns, map[any]any{}),
		nogc,
		xavA64GcAirGfpFixret(lmod),
	}
}

// Like xav-a64-csp-prep, recording whether `form` uses a historical `-v1` root under `--legacy-dump`.
func xavA64CspPrepForm(form any, lmod any, mirFns any, rtTbls []any) []any {
	p := xavA64CspPrep(lmod, mirFns, rtTbls)
	return alNarrow[[]any](alPut(p, 4, alAnd(alAt(p, 4), func() any { return alEqual(nth(1, xavMirDumpRootOf(form, "a64")), 1) })))
}

// `rt-tbls` for `--strict-binding`, kept for command-line compatibility: every binding inconsistency is fatal by default.
func xavA64CspStrictTbls(rtTbls []any) []any {
	return rtTbls
}

// AIR name -> entry label map of the entries `fents` (their `(imap (fn NAME) ...)` claims).
// local
func xavA64CspLabels(fents any, m map[any]any) map[any]any {
	if (!pairp(fents)) {
		return m
	} else {
		fe := alHead(fents)
		sec := func() any { if (pairp(fe) && (xavListLen(fe) == 7) && pairp(nth(6, fe))) { return xavA64CspFindSec(alTail(alTail(nth(6, fe))), nil) }; return nil }()
		im := func() any { if (pairp(sec) && (xavListLen(sec) >= 4)) { return nth(3, sec) }; return nil }()
		fnf := func() any { if (pairp(im) && pairp(alTail(im))) { return nth(1, im) }; return nil }()
		return xavA64CspLabels(
			alTail(fents),
			func() any { if (pairp(fnf) && alEqual(xavA64CspHead(fnf), "fn") && pairp(alTail(fnf)) && stringp(nth(0, fe))) { return alPut(m, xavA64CspAtom(nth(1, fnf)), nth(0, fe)) }; return m }(),
		)
	}
}

// The raw AIR-L module behind a prepared module (or `x` itself), for shards that read the dump's own AIR-L.
func xavA64CspRawLmod(x any) any {
	if (vecp(x) && (alLen(x) > 1) && alEq(alAt(x, 0), alSym("csp-prep"))) {
		return alAt(x, 1)
	} else {
		return x
	}
}

// `rt-tbls` marked to accept historical `-v1` dump roots (`--legacy-dump`).
func xavA64CspLegacyTbls(rtTbls []any) []any {
	return append(rtTbls, []any{alSym("legacy-dump")})
}

// True when `rt-tbls` carries the `--legacy-dump` mark.
func xavA64CspLegacyP(rtTbls []any) bool {
	return xavListFold(
		func(acc bool, x any) bool {
			return (alTruthy(acc) || alEq(x, alSym("legacy-dump")))
		},
		nil,
		rtTbls,
	)
}

// Raw `(attrs ...)` clause list of a raw block form (its 4th element when it is an attrs form), else nil.
// local
func xavA64CspBattrs(bf any) any {
	b0 := xavA64CspDrop(bf, 3)
	if (pairp(b0) && pairp(alHead(b0)) && alEqual(xavA64CspHead(alHead(b0)), "attrs")) {
		return alTail(alHead(b0))
	} else {
		return nil
	}
}

// Parsed model of a `(func NAME PARAMS -> RETS [attrs] blocks...)` form, or a diagnostic string:
// `(vec name blocks b2i val-ty fparams fattrs nblk succs fn-ok handler-p bvec fix-names)` with each block
// `(vec bid bname bparams insts term battrs insts-vec cold-p)` (instructions parsed `(dsts op args clauses)`).
func xavA64CspAirFn(form any) any {
	name := xavA64CspAtom(nth(1, form))
	body0 := xavA64CspDrop(form, 5)
	hasA := (pairp(body0) && pairp(alHead(body0)) && alEqual(xavA64CspHead(alHead(body0)), "attrs"))
	bforms := func() any { if alTruthy(hasA) { return alTail(body0) }; return body0 }()
	okP, fparams, errP := func() any { if (nth(2, form) == nil) { return alValues(true, nil, nil) }; return xavAirParseParamsLoop(nth(2, form), nil) }()
	okB, blks, b2i, _, _, errB := func() any { if alTruthy(okP) { return xavAirParseBlocksLoop(bforms, 0, nil, map[any]any{}, map[any]any{}, map[any]any{}, name) }; return alValues(nil, nil, nil, nil, nil, errP) }()
	if (!alTruthy(okB)) {
		return alCat("unparsable AIR-L function ", name, ": ", alStr(errB))
	} else {
		return xavA64CspAirFnMk(
			name,
			blks,
			bforms,
			b2i,
			fparams,
			func() any { if alTruthy(hasA) { return alTail(alHead(body0)) }; return nil }(),
			xavA64CspFixNames(form, map[any]any{}),
		)
	}
}

// Set of the value names form `x` (a raw AIR-L function) declares fixnums: a parameter `(NAME val (... fix ...))` and the
// single destination of an instruction carrying `(facts ... fix ...)` (the facts the register allocator keeps a value
// out of the roots by: a fixnum is no heap pointer).
// local
func xavA64CspFixNames(x any, m map[any]any) map[any]any {
	if (!pairp(x)) {
		return m
	} else if ((xavListLen(x) == 3) &&
		(symbolp(nth(0, x)) || stringp(nth(0, x))) &&
		alEqual(xavA64CspAtom(nth(1, x)), "val") &&
		pairp(nth(2, x)) &&
		alTruthy(xavListFold(
			func(a bool, f any) bool {
				return (alTruthy(a) || alEqual(xavA64CspAtom(f), "fix"))
			},
			nil,
			nth(2, x),
		))) {
		return alNarrow[map[any]any](alPut(m, xavA64CspAtom(nth(0, x)), true))
	} else if (alEqual(xavA64CspHead(x), "=") &&
		pairp(alTail(x)) &&
		pairp(nth(1, x)) &&
		(xavListLen(nth(1, x)) == 2) &&
		alTruthy(xavListFold(
			func(acc bool, c any) bool {
				return (alTruthy(acc) ||
					(pairp(c) &&
						alEqual(xavA64CspHead(c), "facts") &&
						alTruthy(xavListFold(
							func(a bool, f any) bool {
								return (alTruthy(a) || alEqual(xavA64CspAtom(f), "fix"))
							},
							nil,
							alTail(c),
						))))
			},
			nil,
			xavA64CspDrop(x, 3),
		))) {
		return alNarrow[map[any]any](alPut(m, xavA64CspAtom(nth(0, nth(1, x))), true))
	} else {
		return xavListFold(
			func(acc map[any]any, y any) map[any]any {
				return xavA64CspFixNames(y, acc)
			},
			m,
			x,
		)
	}
}

// Assemble the model of xav-a64-csp-air-fn from its parsed blocks.
// local
func xavA64CspAirFnMk(name string, blks []any, bforms []any, b2i map[any]any, fparams []any, fattrs any, fixm map[any]any) []any {
	bl := xavA64CspBlkModels(blks, bforms, nil)
	vt := xavListFold(
		func(m map[any]any, b any) map[any]any {
			return xavA64CspBlkTypes(b, m)
		},
		xavListFold(
			func(m map[any]any, p any) map[any]any {
				return alNarrow[map[any]any](alPut(m, alHead(p), alTail(p)))
			},
			map[any]any{},
			fparams,
		),
		bl,
	)
	hp := xavListFold(
		func(acc bool, b any) bool {
			return (alTruthy(acc) || alTruthy(xavAirListHasIdP(alAt(b, 5), "handler")))
		},
		nil,
		bl,
	)
	bad := xavListFold(
		func(acc bool, b any) bool {
			return (alTruthy(acc) ||
				alTruthy(xavListFold(
					func(a bool, pi any) bool {
						return (alTruthy(a) ||
							alTruthy(member(nth(1, pi), []any{"h.catch.enter", "h.arena.enter", "h.arena.exit"})))
					},
					nil,
					alAt(b, 3),
				)))
		},
		nil,
		bl,
	)
	ok := ((!alTruthy(hp)) &&
		(!alTruthy(bad)) &&
		(!(alTruthy(xavAirListHasIdP(fattrs, "isr")))) &&
		(!(alTruthy(xavAirListHasIdP(fattrs, "acr-preempt")))))
	return []any{
		name,
		bl,
		b2i,
		vt,
		fparams,
		fattrs,
		xavListLen(bl),
		xavA64CspSuccs(bl, b2i),
		ok,
		hp,
		alApply(vec, bl),
		fixm,
	}
}

// Block models of the parsed blocks `blks` with their raw forms `bfs`, on `acc`.
// local
func xavA64CspBlkModels(blks []any, bfs []any, acc []any) []any {
	if ((blks == nil) || (!pairp(bfs))) {
		return reverse(acc)
	} else {
		b := alHead(blks)
		ba := xavA64CspBattrs(alHead(bfs))
		return xavA64CspBlkModels(
			alTail(blks),
			alTail(bfs),
			alCons([]any{
				nth(0, b),
				nth(1, b),
				nth(2, b),
				nth(3, b),
				nth(4, b),
				ba,
				alApply(vec, nth(3, b)),
				xavAirListHasIdP(ba, "cold"),
			}, acc),
		)
	}
}

// `val-ty` extended with the types of block model `b`'s parameters and destinations.
// local
func xavA64CspBlkTypes(b []any, m map[any]any) map[any]any {
	return xavListFold(
		func(acc map[any]any, pi any) map[any]any {
			return xavListFold(
				func(a map[any]any, d any) map[any]any {
					return alNarrow[map[any]any](alPut(a, alHead(d), alTail(d)))
				},
				acc,
				nth(0, pi),
			)
		},
		xavListFold(
			func(acc map[any]any, p any) map[any]any {
				return alNarrow[map[any]any](alPut(acc, alHead(p), alTail(p)))
			},
			m,
			alAt(b, 2),
		),
		alAt(b, 3),
	)
}

// Successor vector of the block models `bl`: per block the `(target-bid . args)` edges of its terminator and of the
// `(blk ...)` operands of its instructions.
// local
func xavA64CspSuccs(bl []any, b2i map[any]any) []any {
	return alApply(vec, xavA64CspRevFold(
		func(acc []any, b any) []any {
			ok, tg, _, _ := xavAirTermInfo(alAt(b, 4))
			edges := append(
				func() any { if alTruthy(ok) { return tg }; return nil }(),
				xavListFold(
					func(a []any, pi any) []any {
						return append(a, xavAirCollectBlkOpndsLoop(nth(2, pi), nil))
					},
					nil,
					alAt(b, 3),
				),
			)
			return alCons(reverse(
				xavListFold(
					func(a []any, e any) []any {
						if alHas(b2i, alHead(e)) {
							return alCons(alCons(alGet(b2i, alHead(e)), alTail(e)), a)
						} else {
							return a
						}
					},
					nil,
					edges,
				),
			), acc)
		},
		nil,
		bl,
	))
}

// Value names an instruction or terminator `pi` reads (its operands, edge arguments included).
// local
func xavA64CspUses(pi []any, termP bool) []any {
	if alTruthy(termP) {
		ok, _, vs, _ := xavAirTermInfo(pi)
		if alTruthy(ok) {
			return vs
		} else {
			return xavAirOpndsVarsLoop(nth(2, pi), nil)
		}
	} else {
		return xavAirOpndsVarsLoop(nth(2, pi), nil)
	}
}

// `fold` of `f` over `xs` consing onto a list, reversed at the end (linear in the length of `xs`).
// local
func xavA64CspRevFold(f any, acc []any, xs []any) []any {
	return reverse(xavListFold(f, acc, xs))
}

// Live-in sets (vector of maps) of the AIR blocks of `af`, each block's live parameters included: backward SSA
// liveness to a fixpoint (an edge argument is a use of the predecessor's terminator when its target parameter is live,
// block parameters are definitions of the successor). The sweeps keep the sets in a `bid -> set` map, so one sweep is
// linear in the function size.
// local
func xavA64CspLiveIn(af []any) []any {
	m := xavA64CspLiveIter(af, map[any]any{}, 0)
	return alApply(vec, xavA64CspMapList(m, alWrap((alAt(af, 6) - 1)), map[any]any{}, nil))
}

// Values of map `m` at keys 0 .. `i` in order (`dflt` for an absent key), onto `acc`.
// local
func xavA64CspMapList(m map[any]any, i int64, dflt any, acc []any) []any {
	if (i < 0) {
		return acc
	} else {
		return xavA64CspMapList(m, alWrap((i - 1)), dflt, alCons(alMapGetOr(m, i, dflt), acc))
	}
}

// One backward sweep of xav-a64-csp-live-in, repeated until no set grows (bounded by the block count plus 2).
// local
func xavA64CspLiveIter(af []any, li map[any]any, it int64) map[any]any {
	nl := xavA64CspLiveSweep(af, li, alWrap((alAt(af, 6) - 1)))
	if ((it > alWrap((alAt(af, 6) + 2))) ||
		alTruthy(xavA64CspLiveSameP(nl, li, alWrap((alAt(af, 6) - 1))))) {
		return nl
	} else {
		return xavA64CspLiveIter(af, nl, alWrap((it + 1)))
	}
}

// True when the live-in maps `a` and `b` hold sets of equal sizes for blocks `i` down to 0 (sets only grow).
// local
func xavA64CspLiveSameP(a map[any]any, b map[any]any, i int64) bool {
	if (i < 0) {
		return true
	} else if (!(alLen(alMapGetOr(a, i, map[any]any{})) == alLen(alMapGetOr(b, i, map[any]any{})))) {
		return nil
	} else {
		return xavA64CspLiveSameP(a, b, alWrap((i - 1)))
	}
}

// Backward sweep over blocks `i` down to 0 updating their live-in sets.
// local
func xavA64CspLiveSweep(af []any, li map[any]any, i int64) map[any]any {
	if (i < 0) {
		return li
	} else {
		return xavA64CspLiveSweep(af, alPut(li, i, xavA64CspLiveEntry(af, li, i)), alWrap((i - 1)))
	}
}

// Values live at the entry of block `bid`, its live parameters included.
// local
func xavA64CspLiveEntry(af []any, li any, bid int64) map[any]any {
	iv := alAt(alAt(alAt(af, 10), bid), 6)
	return xavA64CspLiveBack(iv, alWrap((alLen(iv) - 1)), -1, xavA64CspLiveTerm(af, li, bid))
}

// Values live just before the terminator of block `bid`: its live-out set and the terminator's reads.
// local
func xavA64CspLiveTerm(af []any, li any, bid int64) map[any]any {
	return xavListFold(
		func(m map[any]any, u any) map[any]any {
			return alNarrow[map[any]any](alPut(m, u, true))
		},
		xavA64CspLiveOut(af, li, bid),
		xavA64CspTermUses(af, li, alAt(alAt(alAt(af, 10), bid), 4)),
	)
}

// Value names terminator `term` reads under the live-in sets `li`: its operands outside its edges and every edge
// argument whose target parameter is live (an argument of a dead parameter is no use, the register allocator drops it).
// local
func xavA64CspTermUses(af []any, li any, term []any) []any {
	ok, tg, vs, _ := xavAirTermInfo(term)
	if (!alTruthy(ok)) {
		return xavAirOpndsVarsLoop(nth(2, term), nil)
	} else {
		return xavListFold(
			func(acc []any, e any) []any {
				sb := alMapGetOr(alAt(af, 2), alHead(e), -1)
				ps := func() any { if (sb >= 0) { return alAt(alAt(alAt(af, 10), sb), 2) }; return nil }()
				lv := func() any { if (sb >= 0) { return xavA64CspLiAt(li, sb) }; return map[any]any{} }()
				return xavA64CspEdgeUses(alTail(e), ps, lv, (sb < 0), acc)
			},
			xavListFold(
				func(acc []any, e any) []any {
					return xavA64CspMsub(acc, xavAirOpndsVarsLoop(alTail(e), nil))
				},
				vs,
				tg,
			),
			tg,
		)
	}
}

// `acc` with the variables of the edge arguments `as` whose parameter of `ps` is live in `lv` (all when `all-p`).
// local
func xavA64CspEdgeUses(as any, ps []any, lv map[any]any, allP bool, acc []any) []any {
	if (!pairp(as)) {
		return acc
	} else {
		return xavA64CspEdgeUses(
			alTail(as),
			func() any { if pairp(ps) { return alTail(ps) }; return nil }(),
			lv,
			allP,
			func() any { if (alTruthy(allP) || (!pairp(ps)) || alHas(lv, alHead(alHead(ps)))) { return append(xavAirOpndVars(alHead(as), nil), acc) }; return acc }(),
		)
	}
}

// `xs` without one occurrence of each element of `ys`.
// local
func xavA64CspMsub(xs []any, ys []any) []any {
	if (ys == nil) {
		return xs
	} else {
		return xavA64CspMsub(xavA64CspDel1(xs, alHead(ys)), alTail(ys))
	}
}

// `xs` without its first occurrence of `y`.
// local
func xavA64CspDel1(xs []any, y any) []any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), y) {
		return alTail(xs)
	} else {
		return alCons(alHead(xs), xavA64CspDel1(alTail(xs), y))
	}
}

// Live-in set of block `i` from the live-in sets `li` (the final vector, or the sweep's map).
// local
func xavA64CspLiAt(li any, i int64) map[any]any {
	if vecp(li) {
		return alAt(li, i)
	} else {
		return alNarrow[map[any]any](alMapGetOr(li, i, map[any]any{}))
	}
}

// Live-out set of block `bid`: the union of its successors' live-in sets without their parameters.
// local
func xavA64CspLiveOut(af []any, li any, bid int64) map[any]any {
	return xavListFold(
		func(m map[any]any, e any) map[any]any {
			ps := alAt(alAt(alAt(af, 10), alHead(e)), 2)
			return alMapFold(func(a map[any]any, k string, v any) map[any]any {
				if alTruthy(xavA64CspAlist(k, ps)) {
					return a
				} else {
					return alNarrow[map[any]any](alPut(a, k, true))
				}
			}, m, xavA64CspLiAt(li, alHead(e)))
		},
		map[any]any{},
		alAt(alAt(af, 7), bid),
	)
}

// Values live just after instruction `idx` of block `bid` (-1: the block entry, block parameters removed).
// local
func xavA64CspLiveBefore(af []any, li any, bid int64, idx int64) map[any]any {
	b := alAt(alAt(af, 10), bid)
	iv := alAt(b, 6)
	l0 := xavA64CspLiveTerm(af, li, bid)
	l1 := xavA64CspLiveBack(iv, alWrap((alLen(iv) - 1)), idx, l0)
	if (idx < 0) {
		return xavListFold(
			func(m map[any]any, p any) map[any]any {
				return alNarrow[map[any]any](alDel(m, alHead(p)))
			},
			l1,
			alAt(b, 2),
		)
	} else {
		return l1
	}
}

// Backward liveness over instructions iv[k] down to (excluding) `stop`.
// local
func xavA64CspLiveBack(iv []any, k int64, stop int64, live map[any]any) map[any]any {
	if (k <= stop) {
		return live
	} else {
		pi := alAt(iv, k)
		l1 := xavListFold(
			func(m map[any]any, d any) map[any]any {
				return alNarrow[map[any]any](alDel(m, alHead(d)))
			},
			live,
			nth(0, pi),
		)
		return xavA64CspLiveBack(
			iv,
			alWrap((k - 1)),
			stop,
			xavListFold(
				func(m map[any]any, u any) map[any]any {
					return alNarrow[map[any]any](alPut(m, u, true))
				},
				l1,
				xavA64CspUses(pi, nil),
			),
		)
	}
}

// `L(c)`: names of the values live across instruction `idx` of block `bid` (live after it, its own results removed).
func xavA64CspLiveAcross(af []any, li []any, bid int64, idx int64) []any {
	if ((bid < 0) || (idx < 0) || (idx >= alLen(alAt(alAt(alAt(af, 10), bid), 6)))) {
		return nil
	} else {
		return xavA64CspLiveAcrossIns(af, li, bid, idx)
	}
}

// xav-a64-csp-live-across of an instruction (not a terminator) position.
// local
func xavA64CspLiveAcrossIns(af []any, li []any, bid int64, idx int64) []any {
	b := alAt(alAt(af, 10), bid)
	pi := alAt(alAt(b, 6), idx)
	l := xavListFold(
		func(m map[any]any, d any) map[any]any {
			return alNarrow[map[any]any](alDel(m, alHead(d)))
		},
		xavA64CspLiveBefore(af, li, bid, idx),
		nth(0, pi),
	)
	return mapKeys(l)
}

// Parsed AIR instruction `idx` of block `bid` (the terminator when `idx` is the instruction count), or nil.
// local
func xavA64CspAirIns(af []any, bid int64, idx int64) any {
	if ((bid < 0) || (bid >= alAt(af, 6))) {
		return nil
	} else {
		b := alAt(alAt(af, 10), bid)
		if (idx < 0) {
			return nil
		} else if (idx < alLen(alAt(b, 6))) {
			return alAt(alAt(b, 6), idx)
		} else if (idx == alLen(alAt(b, 6))) {
			return alAt(b, 4)
		} else {
			return nil
		}
	}
}

// True for the AIR call opcodes with a machine call per lowering path.
// local
func xavA64CspCallOpP(op any) bool {
	return member(
		op,
		[]any{"call", "call.u", "call.rt", "call.clo", "h.mv.call", "call.ext", "call.ext.raw"},
	)
}

// Recomputed safepoint bit of AIR call `pi` (the verifier's copy of the MIR rules): `call.ext*` none; `call.rt` none
// for a nogc routine or a pure `(nogc ...)` attribute without `safepoint`; `call` / `call.u` none for a no-heap-regs
// callee without `safepoint`; every other call one.
func xavA64CspAirSp(prep []any, pi []any) int64 {
	op := nth(1, pi)
	c := xavA64CspCallee(nth(2, pi))
	spAttr := xavAirClausesHasAttrP(nth(3, pi), "safepoint")
	if alTruthy(member(op, []any{"call.ext", "call.ext.raw"})) {
		return 0
	} else if alEqual(op, "call.rt") {
		if ((!alTruthy(spAttr)) && (alHas(alAt(prep, 6), c) || alTruthy(xavA64CspPureNogcP(nth(3, pi))))) {
			return 0
		} else {
			return 1
		}
	} else if alTruthy(member(op, []any{"call", "call.u"})) {
		if ((!alTruthy(spAttr)) && alHas(alAt(prep, 3), c)) {
			return 0
		} else {
			return 1
		}
	} else {
		return 1
	}
}

// True when the instruction clauses `cls` carry a non-empty `(attr nogc ...)` whose effect masks clear alloc, move
// and hp (bits 4, 8 and 16, as xa-air-v-attr-eff-mask reads them).
// local
func xavA64CspPureNogcP(cls any) bool {
	ng := xavListFold(
		func(acc any, c any) any {
			if ((acc == nil) &&
				pairp(c) &&
				alEqual(xavA64CspHead(c), "attr") &&
				pairp(alTail(c)) &&
				alEqual(xavA64CspAtom(nth(1, c)), "nogc") &&
				pairp(alTail(alTail(c)))) {
				return alTail(alTail(c))
			} else {
				return acc
			}
		},
		nil,
		func() any { if pairp(cls) { return cls }; return nil }(),
	)
	return (pairp(ng) && (!(alHead(ng) == nil)) && ((xavA64CspEffMask(cls, 0) & 28) == 0))
}

// Union of the numeric effect masks of an attribute list: `(eff N)` / `(effects N)` and `(attr eff N)` clauses.
// local
func xavA64CspEffMask(xs any, acc int64) int64 {
	if (!pairp(xs)) {
		return acc
	} else if alTruthy(func() any {
		c := alHead(xs)
		return alAnd(
			pairp(c),
			func() any {
				return alAnd(
					member(xavA64CspHead(c), []any{"eff", "effects"}),
					func() any {
						return alAnd(pairp(alTail(c)), func() any { return fixnump(nth(1, c)) })
					},
				)
			},
		)
	}()) {
		return xavA64CspEffMask(alTail(xs), (acc | nth(1, alHead(xs))))
	} else if alTruthy(func() any {
		c := alHead(xs)
		return alAnd(
			pairp(c),
			func() any {
				return alAnd(
					alEqual(xavA64CspHead(c), "attr"),
					func() any {
						return alAnd(
							(xavListLen(c) == 3),
							func() any {
								return alAnd(
									member(xavA64CspAtom(nth(1, c)), []any{"eff", "effects"}),
									func() any {
										return fixnump(nth(2, c))
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xavA64CspEffMask(alTail(xs), (acc | nth(2, alHead(xs))))
	} else {
		return xavA64CspEffMask(alTail(xs), acc)
	}
}

// True when AIR instruction `(bid, idx)` of `af` is an eligible A1 cold safepoint call: `call`, `call.u` or `call.rt`
// with a recomputed safepoint, in a cold block of a function without handler, catch or arena region (or `isr` /
// `acr-preempt` attribute).
func xavA64CspEligibleP(prep []any, af []any, bid int64, idx int64) bool {
	pi := xavA64CspAirIns(af, bid, idx)
	return (alTruthy(alAt(af, 8)) &&
		pairp(pi) &&
		(idx < alLen(alAt(alAt(alAt(af, 10), bid), 6))) &&
		alTruthy(member(nth(1, pi), []any{"call", "call.u", "call.rt"})) &&
		alTruthy(alAt(alAt(alAt(af, 10), bid), 7)) &&
		(xavA64CspAirSp(prep, pi) == 1))
}

// True for a frame address token `(f . OFF)` or `fpu`.
// local
func xavA64CspFrameTokP(x any) bool {
	return (alEq(x, alSym("fpu")) || (pairp(x) && alEq(alHead(x), alSym("f"))))
}

// Join of two tokens: equal tokens stay, two value tokens keep the names they share (weak unless both are strong), `clob` and
// `undef` dominate, mixing a frame address with anything else gives `fpu` (a store through it fails closed), two
// different words no path makes a heap pointer (xav-a64-csp-fxk-p) join to `fxk`, two other GC-safe words
// (xav-a64-csp-gc-safe-p over the GC-safe value names `gcs`) join to `gcok` (a word the
// collector may scan, of no known value), any other mix `unk`.
// local
func xavA64CspTjoin(a any, b any, gcs map[any]any) any {
	if alEqual(a, b) {
		return a
	} else if (pairp(xavA64CspTnames(a)) &&
		pairp(xavA64CspTnames(b)) &&
		pairp(xavA64CspTinter(xavA64CspTnames(a), xavA64CspTnames(b)))) {
		inter := xavA64CspTinter(xavA64CspTnames(a), xavA64CspTnames(b))
		res := xavA64CspTmk(
			func() any {
				if (alTruthy(xavA64CspTag0P(a, gcs)) &&
					alTruthy(xavA64CspTag0P(b, gcs)) &&
					(alEq(alHead(a), alSym("f0")) ||
						alEq(alHead(b), alSym("f0")) ||
						(!(alTruthy(xavA64CspTag0P(xavA64CspTmk(alSym("w"), inter), gcs)))))) {
					return alSym("f0")
				} else if (alEq(alHead(a), alSym("v")) && alEq(alHead(b), alSym("v"))) {
					return alSym("v")
				} else {
					return alSym("w")
				}
			}(),
			inter,
		)
		if ((alTruthy(xavA64CspDpJoinP(a, gcs)) || alTruthy(xavA64CspDpJoinP(b, gcs))) &&
			(!(alTruthy(xavA64CspDpJoinP(res, gcs))))) {
			if (alTruthy(xavA64CspGcSafeP(a, gcs)) && alTruthy(xavA64CspGcSafeP(b, gcs))) {
				return alSym("gcok")
			} else {
				return alSym("dp")
			}
		} else {
			return res
		}
	} else if (alEq(a, alSym("clob")) || alEq(b, alSym("clob"))) {
		return alSym("clob")
	} else if (alEq(a, alSym("stale")) || alEq(b, alSym("stale"))) {
		return alSym("stale")
	} else if (alEq(a, alSym("undef")) || alEq(b, alSym("undef"))) {
		return alSym("undef")
	} else if (alTruthy(xavA64CspFrameTokP(a)) || alTruthy(xavA64CspFrameTokP(b))) {
		return alSym("fpu")
	} else if (alTruthy(xavA64CspTcTokP(a)) || alTruthy(xavA64CspTcTokP(b))) {
		return alSym("tcu")
	} else if (alTruthy(xavA64CspTag0P(a, gcs)) && alTruthy(xavA64CspTag0P(b, gcs))) {
		return alSym("tag0")
	} else if (alTruthy(xavA64CspFxkP(a, gcs)) && alTruthy(xavA64CspFxkP(b, gcs))) {
		return alSym("fxk")
	} else if (alTruthy(xavA64CspGcSafeP(a, gcs)) && alTruthy(xavA64CspGcSafeP(b, gcs))) {
		return alSym("gcok")
	} else if ((alTruthy(xavA64CspGcSafeP(a, gcs)) ||
			alEq(a, alSym("eroot")) ||
			(pairp(a) && alEq(alHead(a), alSym("e")) && (alTail(a) >= 19) && (alTail(a) <= 22))) &&
		(alTruthy(xavA64CspGcSafeP(b, gcs)) ||
			alEq(b, alSym("eroot")) ||
			(pairp(b) && alEq(alHead(b), alSym("e")) && (alTail(b) >= 19) && (alTail(b) <= 22)))) {
		return alSym("eroot")
	} else if (alTruthy(xavA64CspDpJoinP(a, gcs)) || alTruthy(xavA64CspDpJoinP(b, gcs))) {
		return alSym("dp")
	} else {
		return alSym("unk")
	}
}

// True for a word no path makes a heap pointer: nil, t, a fixnum constant, a `b1` value or tag-0 fixnum (`gcs` maps
// their names to `b1`/`tag0`, xav-a64-csp-gc-names), `tag0`, or `fxk` (a join of such words).
// local
func xavA64CspFxkP(x any, gcs map[any]any) bool {
	if (alEq(x, alSym("fxk")) || alEq(x, alSym("tag0"))) {
		return true
	} else if (!pairp(x)) {
		return nil
	} else if alEq(alHead(x), alSym("f0")) {
		return true
	} else if alEq(alHead(x), alSym("csel")) {
		return (alTruthy(xavA64CspFxkP(nth(1, x), gcs)) && alTruthy(xavA64CspFxkP(nth(2, x), gcs)))
	} else if alEq(alHead(x), alSym("k")) {
		return ((alTail(x) == 7) || (alTail(x) == 15) || ((alTail(x) & 7) == 0))
	} else if alTruthy(member(alHead(x), []any{alSym("v"), alSym("w")})) {
		ns := xavA64CspTnames(x)
		return (pairp(ns) &&
			alTruthy(xavListFold(
				func(acc bool, nm any) bool {
					return (alTruthy(acc) ||
						(!(member(alMapGetOr(gcs, nm, nil), []any{alSym("b1"), alSym("tag0")}) == nil)))
				},
				nil,
				ns,
			)) &&
			alTruthy(xavListFold(
				func(acc bool, nm any) bool {
					return (alTruthy(acc) && (!(alEq(alMapGetOr(gcs, nm, nil), true))))
				},
				true,
				ns,
			)))
	} else {
		return nil
	}
}

// True for a token a GC slot may hold: nil or a fixnum constant, `gcok`, `fxk`, `tag0`, or a value whose name is in `gcs`
// (`val`, `b1`, and `tag0` values by identity class, xav-a64-csp-gc-names).
// local
func xavA64CspGcSafeP(x any, gcs map[any]any) bool {
	if (alEq(x, alSym("gcok")) || alEq(x, alSym("fxk")) || alEq(x, alSym("tag0"))) {
		return true
	} else if (!pairp(x)) {
		return nil
	} else if alEq(alHead(x), alSym("f0")) {
		return true
	} else if alEq(alHead(x), alSym("csel")) {
		return (alTruthy(xavA64CspGcSafeP(nth(1, x), gcs)) && alTruthy(xavA64CspGcSafeP(nth(2, x), gcs)))
	} else if alEq(alHead(x), alSym("k")) {
		return ((alTail(x) == 7) || (alTail(x) == 15) || ((alTail(x) & 7) == 0))
	} else if alTruthy(member(alHead(x), []any{alSym("v"), alSym("w")})) {
		return xavListFold(
			func(acc bool, nm any) bool {
				return (alTruthy(acc) || alHas(gcs, nm))
			},
			nil,
			xavA64CspTnames(x),
		)
	} else {
		return nil
	}
}

// Value names of a value token: `(v . NAME)` / `(w . NAME)` / `(f0 . NAME)` (strong / weak / tag-000), or
// `(kind . (NAME ...))` for the several SSA values whose bits one word holds; nil for any other token.
// local
func xavA64CspTnames(x any) []any {
	if (!(pairp(x) &&
		(alEq(alHead(x), alSym("v")) || alEq(alHead(x), alSym("w")) || alEq(alHead(x), alSym("f0"))))) {
		return nil
	} else if stringp(alTail(x)) {
		return []any{alTail(x)}
	} else {
		return alTail(x)
	}
}

// Value token of kind `kind` over the names `ns` (deduplicated and sorted, so equal sets are equal tokens), `unk` when
// empty.
// local
func xavA64CspTmk(kind any, ns []any) any {
	ss := xavListFold(
		func(acc []any, nm any) []any {
			return xavA64CspSins(acc, nm)
		},
		nil,
		ns,
	)
	if (ss == nil) {
		return alSym("unk")
	} else if (alTail(ss) == nil) {
		return alCons(kind, alHead(ss))
	} else {
		return alCons(kind, ss)
	}
}

// Sorted string list `xs` with `nm` inserted once.
// local
func xavA64CspSins(xs []any, nm any) []any {
	if (xs == nil) {
		return []any{nm}
	} else if alEqual(alHead(xs), nm) {
		return xs
	} else if alTruthy(xavA64CspStrLt(nm, alHead(xs), 0)) {
		return alCons(nm, xs)
	} else {
		return alCons(alHead(xs), xavA64CspSins(alTail(xs), nm))
	}
}

// True when string `a` sorts before `b` (bytewise from `i`, a prefix first).
// local
func xavA64CspStrLt(a string, b string, i int64) bool {
	if (i >= alLen(b)) {
		return nil
	} else if (i >= alLen(a)) {
		return true
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xavA64CspStrLt(a, b, alWrap((i + 1)))
	}
}

// Names of `a` also in `b`.
// local
func xavA64CspTinter(a []any, b []any) []any {
	return xavListFold(
		func(acc []any, nm any) []any {
			if alTruthy(member(nm, b)) {
				return alCons(nm, acc)
			} else {
				return acc
			}
		},
		nil,
		a,
	)
}

// True when value token `x` names `nm`.
// local
func xavA64CspTokHasP(x any, nm any) bool {
	return (!(member(nm, xavA64CspTnames(x)) == nil))
}

// Entry state of a function: registers hold their entry values, x28 the TC base, x29 the frame base, frame unwritten.
// local
func xavA64CspStEntry() []any {
	return xavA64CspStFill(
		0,
		[]any{map[any]any{}, alSym("undef"), map[any]any{}},
		func(r int64) any {
			if (r == 29) {
				return alCons(alSym("f"), 0)
			} else if (r == 28) {
				return alCons(alSym("tc"), 0)
			} else if (r == 31) {
				return alSym("unk")
			} else {
				return alCons(alSym("e"), r)
			}
		},
	)
}

// State of a block reached only by the unwinder or an address (no CFG predecessor): every token unknown.
// local
func xavA64CspStUnknown() []any {
	return xavA64CspStFill(
		0,
		[]any{map[any]any{}, alSym("unk"), map[any]any{}},
		func(r int64) any {
			if (r == 29) {
				return alCons(alSym("f"), 0)
			} else if (r == 28) {
				return alCons(alSym("tc"), 0)
			} else {
				return alSym("unk")
			}
		},
	)
}

// 67-slot state with register `r < 64` set by `f` and the three trailing slots `tail`, built from index `r`.
// local
func xavA64CspStFill(r int64, tail []any, f func(int64) any) []any {
	return alApply(vec, append(xavA64CspStRegs(63, f, nil), tail))
}

// Register tokens `f(0) .. f(r)` as a list.
// local
func xavA64CspStRegs(r int64, f func(int64) any, acc []any) []any {
	if (r < 0) {
		return acc
	} else {
		return xavA64CspStRegs(alWrap((r - 1)), f, alCons(f(r), acc))
	}
}

// Join of two states (slot by slot; frame words absent on one side read as its absent-word token; `kmap` intersected).
// local
func xavA64CspStJoin(a []any, b []any, gcs map[any]any) []any {
	da := alAt(a, 65)
	db := alAt(b, 65)
	fa := alAt(a, 64)
	fb := alAt(b, 64)
	ka := alAt(a, 66)
	kb := alAt(b, 66)
	tda := alMapGetOr(fa, 1000000, alSym("unk"))
	tdb := alMapGetOr(fb, 1000000, alSym("unk"))
	fm := func() any {
		if (alEq(fa, fb) && alEqual(da, db)) {
			return fa
		} else {
			return alMapFold(func(m map[any]any, k int64, t1 any) map[any]any {
				if alHas(fb, k) {
					return m
				} else {
					j1 := xavA64CspTjoin(t1, func() any { if (k >= 1000000) { return tdb }; return db }(), gcs)
					if alEqual(j1, t1) {
						return m
					} else {
						return alNarrow[map[any]any](alPut(m, k, j1))
					}
				}
			}, alMapFold(func(m map[any]any, k int64, t2 any) map[any]any {
				t1 := alMapGetOr(fa, k, func() any { if (k >= 1000000) { return tda }; return da }())
				j1 := xavA64CspTjoin(t1, t2, gcs)
				if (alHas(fa, k) && alEqual(j1, t1)) {
					return m
				} else {
					return alNarrow[map[any]any](alPut(m, k, j1))
				}
			}, fa, fb), fa)
		}
	}()
	km := func() any {
		if alEq(ka, kb) {
			return ka
		} else if ((alLen(ka) == 0) || (alLen(kb) == 0)) {
			return map[any]any{}
		} else {
			return alMapFold(func(m map[any]any, r int64, c1 any) map[any]any {
				if (alHas(kb, r) && (c1 == alGet(kb, r))) {
					return alNarrow[map[any]any](alPut(m, r, c1))
				} else {
					return m
				}
			}, map[any]any{}, ka)
		}
	}()
	return alNarrow[[]any](alPut(alPut(alPut(xavA64CspRegJoin(a, b, 0, a, gcs), 64, fm), 65, xavA64CspTjoin(da, db, gcs)), 66, km))
}

// `acc` with registers [r, 64) joined from `a` and `b`.
// local
func xavA64CspRegJoin(a []any, b []any, r int64, acc []any, gcs map[any]any) []any {
	if (r >= 64) {
		return acc
	} else if alEqual(alAt(a, r), alAt(b, r)) {
		return xavA64CspRegJoin(a, b, alWrap((r + 1)), acc, gcs)
	} else {
		return xavA64CspRegJoin(
			a,
			b,
			alWrap((r + 1)),
			alPut(acc, r, xavA64CspTjoin(alAt(a, r), alAt(b, r), gcs)),
			gcs,
		)
	}
}

// True when states `a` and `b` are equal.
// local
func xavA64CspStEqP(a []any, b []any) bool {
	return (alTruthy(xavA64CspRegEqP(a, b, 0)) &&
		alEqual(alAt(a, 65), alAt(b, 65)) &&
		(alLen(alAt(a, 64)) == alLen(alAt(b, 64))) &&
		(alLen(alAt(a, 66)) == alLen(alAt(b, 66))) &&
		alTruthy(alMapFold(func(ok bool, k int64, t1 any) bool {
			return (alTruthy(ok) && alEqual(t1, alMapGetOr(alAt(b, 64), k, alSym("none"))))
		}, true, alAt(a, 64))) &&
		alTruthy(alMapFold(func(ok bool, r int64, c1 any) bool {
			return (alTruthy(ok) && alHas(alAt(b, 66), r) && (c1 == alGet(alAt(b, 66), r)))
		}, true, alAt(a, 66))))
}

// True when the register slots [r, 64) of `a` and `b` are equal.
// local
func xavA64CspRegEqP(a []any, b []any, r int64) bool {
	if (r >= 64) {
		return true
	} else if (!(alEqual(alAt(a, r), alAt(b, r)))) {
		return nil
	} else {
		return xavA64CspRegEqP(a, b, alWrap((r + 1)))
	}
}

// State `st` renamed by the alist `pairs`, all at once. A `(from . to)` entry of value tokens adds the name of `to` to
// every word holding `from`'s name (the edge argument keeps its own: it may still be live); a token entry (`(e . r)`,
// the entry registers) replaces the token. A `(slot from . to)` entry names only register `slot`, when it holds
// `from`'s name or, for `from` = `(c . gc-names)` (a constant `val` argument, which the allocator may take from any
// register known to hold it), any GC-safe word, or, for `(sel . 0)`, a fresh word (the branchless select of two edges);
// else, the parameter not in its register, it acts like a plain entry. Every parameter name is first dropped from
// every word (it is redefined on this edge).
// local
func xavA64CspRename(st []any, pairs []any, gcs map[any]any) []any {
	if (pairs == nil) {
		return st
	} else {
		tn := func(pr any) any {
			if alTruthy(fixnump(alHead(pr))) {
				return alTail(alTail(alTail(pr)))
			} else {
				return alTail(alTail(pr))
			}
		}
		hits := xavListFold(
			func(m map[any]any, pr any) map[any]any {
				x := func() any {
					if (!alTruthy(fixnump(alHead(pr)))) {
						return nil
					} else if (alHead(pr) >= 0) {
						return alAt(st, alHead(pr))
					} else {
						return alMapGetOr(alAt(st, 64), alHead(pr), alAt(st, 65))
					}
				}()
				fr := func() any { if alTruthy(fixnump(alHead(pr))) { return alHead(alTail(pr)) }; return nil }()
				if (!alTruthy(fixnump(alHead(pr)))) {
					return m
				} else if (pairp(xavA64CspTnames(fr)) && alTruthy(xavA64CspTokHasP(x, alHead(xavA64CspTnames(fr))))) {
					return alNarrow[map[any]any](alPut(m, alHead(pr), tn(pr)))
				} else if (pairp(fr) && alEq(alHead(fr), alSym("k")) && alEqual(x, fr)) {
					return alNarrow[map[any]any](alPut(m, alHead(pr), tn(pr)))
				} else if (pairp(fr) && alEq(alHead(fr), alSym("c")) && alTruthy(xavA64CspGcSafeP(x, alTail(fr)))) {
					return alNarrow[map[any]any](alPut(m, alHead(pr), tn(pr)))
				} else if (pairp(fr) && alEq(alHead(fr), alSym("c0")) && alTruthy(xavA64CspTag0P(x, alTail(fr)))) {
					return alNarrow[map[any]any](alPut(m, alHead(pr), tn(pr)))
				} else if (pairp(fr) && alEq(alHead(fr), alSym("cf")) && alTruthy(xavA64CspFxkP(x, alTail(fr)))) {
					return alNarrow[map[any]any](alPut(m, alHead(pr), tn(pr)))
				} else if (pairp(fr) &&
					alEq(alHead(fr), alSym("sel")) &&
					alTruthy(xavA64CspSelMatchP(x, alTail(fr), gcs))) {
					return alNarrow[map[any]any](alPut(m, alHead(pr), tn(pr)))
				} else {
					return m
				}
			},
			map[any]any{},
			pairs,
		)
		ph := alMapFold(func(m map[any]any, k int64, x any) map[any]any {
			return alNarrow[map[any]any](alPut(m, x, true))
		}, map[any]any{}, hits)
		ent := xavListFold(
			func(acc any, pr any) any {
				fr := func() any { if alTruthy(fixnump(alHead(pr))) { return alHead(alTail(pr)) }; return alHead(pr) }()
				to_2 := func() any { if alTruthy(fixnump(alHead(pr))) { return alTail(alTail(pr)) }; return alTail(pr) }()
				fn := xavA64CspTnames(fr)
				if ((!alTruthy(fixnump(alHead(pr)))) &&
					pairp(fr) &&
					alTruthy(member(alHead(fr), []any{alSym("e"), alSym("k")}))) {
					tm := alAt(acc, 1)
					t1 := func() any { if (alHas(tm, fr) && pairp(to_2) && stringp(alTail(to_2))) { return xavA64CspTokAdd(alGet(tm, fr), alTail(to_2)) }; return to_2 }()
					return []any{alAt(acc, 0), alPut(tm, fr, t1), alAt(acc, 2)}
				} else if (fn == nil) {
					return []any{
						alAt(acc, 0),
						alAt(acc, 1),
						func() any { if pairp(to_2) { return alPut(alAt(acc, 2), alTail(to_2), true) }; return alAt(acc, 2) }(),
					}
				} else if (alTruthy(fixnump(alHead(pr))) && alHas(ph, alTail(to_2))) {
					return []any{alAt(acc, 0), alAt(acc, 1), alPut(alAt(acc, 2), alTail(to_2), true)}
				} else {
					return []any{
						alPut(alAt(acc, 0), alHead(fn), xavA64CspSins(alMapGetOr(alAt(acc, 0), alHead(fn), nil), alTail(to_2))),
						alAt(acc, 1),
						alPut(alAt(acc, 2), alTail(to_2), true),
					}
				}
			},
			[]any{map[any]any{}, map[any]any{}, map[any]any{}},
			pairs,
		)
		rn := func(x any) any {
			return xavA64CspRenTok(x, alAt(ent, 0), alAt(ent, 1), alAt(ent, 2), gcs)
		}
		s1 := alPut(xavA64CspStMapRegs(st, 0, rn), 64, alMapFold(func(m map[any]any, k int64, t1 any) map[any]any {
			return alNarrow[map[any]any](alPut(m, k, rn(t1)))
		}, map[any]any{}, alAt(st, 64)))
		return alMapFold(func(s2 []any, k int64, nm any) []any {
			if (k >= 0) {
				return alNarrow[[]any](alPut(s2, k, xavA64CspTokAdd(alAt(s2, k), nm)))
			} else {
				return alNarrow[[]any](alPut(s2, 64, alPut(alAt(s2, 64), k, xavA64CspTokAdd(alMapGetOr(alAt(s2, 64), k, alSym("unk")), nm))))
			}
		}, s1, hits)
	}
}

// Token `x` renamed (xav-a64-csp-rename): a replaced entry token, or a value token without the redefined names `tos`
// and with every name `gm` maps one of its names to (preserving `fxk`/`gcok` if the last name of a GC-safe word is
// dropped); any other token unchanged.
// local
func xavA64CspRenTok(x any, gm map[any]any, tm map[any]any, tos map[any]any, gcs map[any]any) any {
	ns := xavA64CspTnames(x)
	if (pairp(x) && alHas(tm, x)) {
		return alGet(tm, x)
	} else if (ns == nil) {
		return x
	} else {
		r := xavA64CspTmk(
			alHead(x),
			xavListFold(
				func(acc []any, nm any) []any {
					return append(
						alMapGetOr(gm, nm, nil),
						func() any { if alHas(tos, nm) { return acc }; return alCons(nm, acc) }(),
					)
				},
				nil,
				ns,
			),
		)
		if ((!(alEq(r, alSym("unk")))) &&
			((!(alTruthy(xavA64CspDpJoinP(x, gcs)))) || alTruthy(xavA64CspDpJoinP(r, gcs)))) {
			return r
		} else if alTruthy(xavA64CspTag0P(x, gcs)) {
			return alSym("tag0")
		} else if alTruthy(xavA64CspFxkP(x, gcs)) {
			return alSym("fxk")
		} else if alTruthy(xavA64CspGcSafeP(x, gcs)) {
			return alSym("gcok")
		} else {
			return alSym("unk")
		}
	}
}

// Token `x` with the name `nm` added (a weak token of `nm` when `x` names no value).
// local
func xavA64CspTokAdd(x any, nm any) any {
	if pairp(xavA64CspTnames(x)) {
		return xavA64CspTmk(alHead(x), alCons(nm, xavA64CspTnames(x)))
	} else {
		return alCons(alSym("w"), nm)
	}
}

// `st` with every register token [r, 64) mapped through `f`, skipping vector copy when unchanged.
// local
func xavA64CspStMapRegs(st []any, r int64, f func(any) any) []any {
	if (r >= 64) {
		return st
	} else {
		v := alAt(st, r)
		nv := f(v)
		return xavA64CspStMapRegs(
			func() any { if alEq(nv, v) { return st }; return alPut(st, r, nv) }(),
			alWrap((r + 1)),
			f,
		)
	}
}

// Token of GPR operand `r` (`sp-p`: register 31 is sp, else the zero register).
// local
func xavA64CspGtok(st []any, r any, spP bool) any {
	if (!alTruthy(fixnump(r))) {
		return alSym("unk")
	} else if (r == 31) {
		if alTruthy(spP) {
			return alAt(st, 31)
		} else {
			return alCons(alSym("k"), 0)
		}
	} else if (r < 0) {
		return alSym("unk")
	} else {
		return alAt(st, r)
	}
}

// `st` with GPR `r` set to `x` (writes to register 31 as the zero register are dropped).
// local
func xavA64CspGset(st []any, r any, x any) []any {
	if (alTruthy(fixnump(r)) && (r >= 0) && (r < 31)) {
		return alNarrow[[]any](alPut(st, r, x))
	} else {
		return st
	}
}

// Token of `a + k` for a token `a`: frame addresses and constants offset exactly, `fpu` stays, tag-000 words plus a
// multiple of 8 stay `tag0`, others become fresh.
// local
func xavA64CspTadd(a any, k int64, fresh any) any {
	if (pairp(a) && alEq(alHead(a), alSym("f"))) {
		return alCons(alSym("f"), alWrap((alTail(a) + k)))
	} else if alEq(a, alSym("fpu")) {
		return alSym("fpu")
	} else if (pairp(a) && alEq(alHead(a), alSym("tc"))) {
		return alCons(alSym("tc"), alWrap((alTail(a) + k)))
	} else if alEq(a, alSym("tcu")) {
		return alSym("tcu")
	} else if (pairp(a) && alEq(alHead(a), alSym("k"))) {
		return alCons(alSym("k"), alWrap((alTail(a) + k)))
	} else if (alEq(a, alSym("tag0")) && ((k & 7) == 0)) {
		return alSym("tag0")
	} else {
		return fresh
	}
}

// Token of a register add / subtract of tokens `a` and `b`: frame/TC address plus constant exact, any other mix with a
// frame/TC address `fpu`/`tcu`, two constants folded, two tag-000 words stay `tag0`, anything else fresh.
// local
func xavA64CspTaddR(a any, b any, subP bool, fresh any, gcs map[any]any) any {
	kc := func(x any) bool {
		return (pairp(x) && alEq(alHead(x), alSym("k")))
	}
	if (alTruthy(kc(b)) && (!alTruthy(kc(a)))) {
		return xavA64CspTadd(
			a,
			func() any { if alTruthy(subP) { return alWrap((0 - alTail(b))) }; return alTail(b) }(),
			func() any {
				if alTruthy(xavA64CspFrameTokP(a)) {
					return alSym("fpu")
				} else if alTruthy(xavA64CspTcTokP(a)) {
					return alSym("tcu")
				} else {
					return fresh
				}
			}(),
		)
	} else if (alTruthy(kc(a)) &&
		(!alTruthy(subP)) &&
		(alTruthy(xavA64CspFrameTokP(b)) || alTruthy(xavA64CspTcTokP(b)))) {
		return xavA64CspTadd(
			b,
			alTail(a),
			func() any { if alTruthy(xavA64CspFrameTokP(b)) { return alSym("fpu") }; return alSym("tcu") }(),
		)
	} else if (alTruthy(kc(a)) && alTruthy(kc(b))) {
		return alCons(alSym("k"), func() any { if alTruthy(subP) { return alWrap((alTail(a) - alTail(b))) }; return alWrap((alTail(a) + alTail(b))) }())
	} else if (alTruthy(xavA64CspFrameTokP(a)) || alTruthy(xavA64CspFrameTokP(b))) {
		return alSym("fpu")
	} else if (alTruthy(xavA64CspTcTokP(a)) || alTruthy(xavA64CspTcTokP(b))) {
		return alSym("tcu")
	} else if (alTruthy(xavA64CspTag0P(a, gcs)) && alTruthy(xavA64CspTag0P(b, gcs))) {
		return alSym("tag0")
	} else {
		return fresh
	}
}

// State after a fresh write of every GPR of mask `wm` and FP register of mask `fm` by instruction `j`, fresh tokens
// becoming `fpu`/`tcu` when a source operand (`src` GPR mask) is a frame/TC address or `(dp . j)` when `dp-p` holds.
// local
func xavA64CspWriteFresh(st []any, wm int64, fm int64, j int64, src int64, dpP bool) []any {
	x := func() any {
		if alTruthy(xavA64CspMaskFrameP(st, src, 0)) {
			return alSym("fpu")
		} else if alTruthy(xavA64CspMaskTcP(st, src, 0)) {
			return alSym("tcu")
		} else if alTruthy(dpP) {
			return alCons(alSym("dp"), j)
		} else {
			return alCons(alSym("i"), j)
		}
	}()
	return xavA64CspFreshLoop(
		xavA64CspFreshLoop(st, wm, 0, 31, 0, x),
		fm,
		0,
		32,
		32,
		func() any { if alTruthy(dpP) { return alCons(alSym("dp"), j) }; return alCons(alSym("i"), j) }(),
	)
}

// True when a GPR of mask `m` (from `r`) holds a frame address token.
// local
func xavA64CspMaskFrameP(st []any, m int64, r int64) bool {
	if (r >= 31) {
		return nil
	} else if ((!((m & xavBit(r)) == 0)) && alTruthy(xavA64CspFrameTokP(alAt(st, r)))) {
		return true
	} else {
		return xavA64CspMaskFrameP(st, m, alWrap((r + 1)))
	}
}

// `st` with slot `base + r` set to `x` for every bit `r < lim` of mask `m` (a fresh `(i . J)` / `(dp . J)` made
// distinct per slot, `(tag . 64 J + slot)`, since the written registers hold different words).
// local
func xavA64CspFreshLoop(st []any, m int64, r int64, lim int64, base int64, x any) []any {
	if ((r >= lim) || (m == 0)) {
		return st
	} else if ((m & xavBit(r)) == 0) {
		return xavA64CspFreshLoop(st, m, alWrap((r + 1)), lim, base, x)
	} else {
		return xavA64CspFreshLoop(
			alPut(st, alWrap((base + r)), func() any { if (pairp(x) && (alEq(alHead(x), alSym("i")) || alEq(alHead(x), alSym("dp")))) { return alCons(alHead(x), alWrap((alWrap((alTail(x) * 64)) + alWrap((base + r))))) }; return x }()),
			alWrap((m - xavBit(r))),
			alWrap((r + 1)),
			lim,
			base,
			x,
		)
	}
}

// Frame word map `fm` after a store of bytes [lo, hi): every overlapped word dropped, then the aligned 8-byte words
// of `ws` (`(off . token)`) written.
// local
func xavA64CspFmStore(fm map[any]any, lo int64, hi int64, ws []any) map[any]any {
	m1 := func() any {
		if (alLen(fm) < alWrap((hi - lo))) {
			return alMapFold(func(m map[any]any, k int64, t1 any) map[any]any {
				if ((k < hi) && (alWrap((k + 8)) > lo)) {
					return m
				} else {
					return alNarrow[map[any]any](alPut(m, k, t1))
				}
			}, map[any]any{}, fm)
		} else {
			return xavA64CspFmDel(fm, alWrap((lo - 7)), hi)
		}
	}()
	return xavListFold(
		func(m map[any]any, w any) map[any]any {
			return alNarrow[map[any]any](alPut(m, alHead(w), alTail(w)))
		},
		m1,
		ws,
	)
}

// `m` without the word keys [k, hi) (the words a store of [k + 7, hi) overlaps).
// local
func xavA64CspFmDel(m map[any]any, k int64, hi int64) map[any]any {
	if (k >= hi) {
		return m
	} else {
		return xavA64CspFmDel(
			func() any { if alHas(m, k) { return alDel(m, k) }; return m }(),
			alWrap((k + 1)),
			hi,
		)
	}
}

// State after store `ins` at `j` through a frame base of offset `o` (its span from xav-a64-csp-store-span): 8-byte X
// and D words take their source tokens, nil-vector Q words the vector's constant, partial and other words fresh.
// local
func xavA64CspStepStore(st []any, ins []any, j int64, o int64, cx []any) []any {
	sp := xavA64CspStoreSpan(ins)
	lo := alWrap((o + alHead(alTail(sp))))
	hi := alWrap((o + alTail(alTail(sp))))
	op := alHead(ins)
	fr := alCons(alSym("i"), alWrap((alWrap((j * 64)) + 62)))
	ws := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("stur-x"), alSym("str-x"):
			return []any{alCons(lo, xavA64CspGtok(st, xavI1(ins), nil))}
		case alSym("stur-d"), alSym("str-d"):
			return []any{alCons(lo, alAt(st, alWrap((32 + xavI1(ins)))))}
		case alSym("stp-off"):
			return []any{
				alCons(lo, xavA64CspGtok(st, xavI1(ins), nil)),
				alCons(alWrap((lo + 8)), xavA64CspGtok(st, xavI2(ins), nil)),
			}
		case alSym("stp-d-off"):
			return []any{
				alCons(lo, alAt(st, alWrap((32 + xavI1(ins))))),
				alCons(alWrap((lo + 8)), alAt(st, alWrap((32 + xavI2(ins))))),
			}
		case alSym("stur-q"), alSym("str-q"):
			q := xavA64CspQtok(alAt(st, alWrap((32 + xavI1(ins)))), fr, alAt(cx, 2), alAt(cx, 6))
			return []any{alCons(lo, q), alCons(alWrap((lo + 8)), q)}
		case alSym("stp-q-off"):
			q1 := xavA64CspQtok(alAt(st, alWrap((32 + xavI1(ins)))), fr, alAt(cx, 2), alAt(cx, 6))
			q2 := xavA64CspQtok(alAt(st, alWrap((32 + xavI2(ins)))), fr, alAt(cx, 2), alAt(cx, 6))
			return []any{
				alCons(lo, q1),
				alCons(alWrap((lo + 8)), q1),
				alCons(alWrap((lo + 16)), q2),
				alCons(alWrap((lo + 24)), q2),
			}
		default:
			return xavA64CspFreshWords(lo, hi, fr)
		}
	}()
	return alNarrow[[]any](alPut(st, 64, xavA64CspFmStore(alAt(st, 64), lo, hi, ws)))
}

// Fresh tokens for the aligned words of a partial store of [lo, hi) that lie fully inside it (none for a sub-word).
// local
func xavA64CspFreshWords(lo int64, hi int64, fr any) []any {
	if (((alWrap((0 - lo)) & 7) == 0) && (alWrap((hi - lo)) >= 8)) {
		return []any{alCons(lo, fr)}
	} else {
		panic("non-exhaustive")
	}
}

// State after a call at `j`: the result registers `x0 .. x(g-1)` and `d0 .. d(f-1)` fresh, every other caller-saved
// register (`x0..x18`, `x30`, `d0..d7`, `d16..d31`) clobbered; at a safepoint (`sp-p`) every `val` token outside the
// root registers and the GC footprint (`nn` slots) turns stale.
// local
func xavA64CspStepCall(st []any, j int64, g int64, f int64, spP bool, vt any, nn int64, raw map[any]any) []any {
	s1 := xavA64CspClobRange(st, 0, 19, g, j)
	s2a := alPut(xavA64CspClobRange(xavA64CspClobRange(s1, 32, 40, alWrap((32 + f)), j), 48, 64, 0, j), 30, alSym("clob"))
	td := func() any { if (alTruthy(spP) && mapp(vt)) { return alSym("stale") }; return alSym("clob") }()
	s2 := alPut(s2a, 64, alPut(alMapFold(func(m map[any]any, k int64, t1 any) map[any]any {
		return alNarrow[map[any]any](alPut(m, k, func() any { if (k >= 1000000) { return td }; return t1 }()))
	}, map[any]any{}, alAt(s2a, 64)), 1000000, td))
	if (alTruthy(spP) && mapp(vt)) {
		return xavA64CspStale(s2, vt, nn, raw)
	} else {
		return s2
	}
}

// `st` with slots [r, e) clobbered, except the slots below `keep`, which become fresh results of `j` (one distinct
// token per result register).
// local
func xavA64CspClobRange(st []any, r int64, e int64, keep int64, j int64) []any {
	if (r >= e) {
		return st
	} else {
		return xavA64CspClobRange(
			alPut(st, r, func() any { if (r < keep) { return alCons(alSym("i"), alWrap((alWrap((j * 64)) + r))) }; return alSym("clob") }()),
			alWrap((r + 1)),
			e,
			keep,
			j,
		)
	}
}

// True for a value token naming a value whose AIR type (`vt`) is `val`, unless a name of it is in `raw` (an identity
// class only raw members of which, `l.val.bits` copies, live across the call, or a pointer-free one: the token's bits,
// which all its names share, stay a raw word).
// local
func xavA64CspValTokP(x any, vt map[any]any, raw map[any]any) bool {
	return ((!(pairp(x) && alEq(alHead(x), alSym("f0")))) &&
		alTruthy(xavListFold(
			func(acc bool, nm any) bool {
				return (alTruthy(acc) || (alEqual(alMapGetOr(vt, nm, "val"), "val") && (!(alHas(raw, nm)))))
			},
			nil,
			xavA64CspTnames(x),
		)))
}

// Safepoint invalidation: `val` tokens and GC-safe words of unknown value (`gcok`, a `val` a join lost the name of) in
// `x23..x25`, FP registers and frame words outside the GC footprint become `stale` (the collector moves the object and
// updates only roots and GC slots); reading a stale word is rejected like a clobbered one (xav-a64-csp-clob-read-err).
// local
func xavA64CspStale(st []any, vt map[any]any, nn int64, raw map[any]any) []any {
	s1 := xavA64CspStaleRegs(st, vt, 23, 26, raw)
	s2 := xavA64CspStaleDpRegs(xavA64CspStaleRegs(s1, vt, 32, 64, raw), 19, 23)
	return alNarrow[[]any](alPut(s2, 64, alMapFold(func(m map[any]any, k int64, t1 any) map[any]any {
		return alNarrow[map[any]any](alPut(m, k, func() any {
			if (alTruthy(xavA64CspStaleTokP(t1, vt, raw)) &&
				(!(alTruthy(xavA64CspInFpP(k, nn)))) &&
				(k < 1000000)) {
				return alSym("stale")
			} else {
				return t1
			}
		}()))
	}, map[any]any{}, alAt(s2, 64))))
}

// `st` with the `val`, `gcok`, and entry-root tokens of slots [r, e) stale.
// local
func xavA64CspStaleRegs(st []any, vt map[any]any, r int64, e int64, raw map[any]any) []any {
	if (r >= e) {
		return st
	} else if alTruthy(xavA64CspStaleTokP(alAt(st, r), vt, raw)) {
		return xavA64CspStaleRegs(alPut(st, r, alSym("stale")), vt, alWrap((r + 1)), e, raw)
	} else {
		return xavA64CspStaleRegs(st, vt, alWrap((r + 1)), e, raw)
	}
}

// Step `csinc`/`csinv` in A-CSP using either an explicit `(k . C)` token or exact machine-computed `kmap` entry (slot 66).
// local
func xavA64CspStepCsop(op AlSym, st []any, ins []any, d any, j int64, cx []any) []any {
	a := xavA64CspGtok(st, xavI2(ins), nil)
	r2 := xavI3(ins)
	b := xavA64CspGtok(st, r2, nil)
	kb := func() any {
		if (pairp(b) && alEq(alHead(b), alSym("k")) && alTruthy(fixnump(alTail(b)))) {
			return alTail(b)
		} else if (alTruthy(fixnump(r2)) && (r2 >= 0) && (r2 < 31) && alHas(alAt(st, 66), r2)) {
			return alGet(alAt(st, 66), r2)
		} else {
			return nil
		}
	}()
	if (alTruthy(fixnump(kb)) && (kb >= -140737488355328) && (kb < 140737488355327)) {
		return xavA64CspGset(
			st,
			d,
			xavA64CspCselTok(
				a,
				alCons(alSym("k"), func() any { if alEq(op, alSym("csinc")) { return alWrap((kb + 1)) }; return (kb ^ -1) }()),
				alAt(cx, 6),
			),
		)
	} else {
		return xavA64CspStepMem(st, ins, j, cx)
	}
}

// State after instruction `ins` at `j` (`cx` = `(vec defs calls vt nn names raw)`: def anchors `j -> ((name . slot)
// ...)`, call facts `j -> (g f sp-p)`, fresh-word names of xav-a64-csp-move-names, the raw roots of each safepoint call,
// xav-a64-csp-raw-roots), before its def anchors are applied (xav-a64-csp-step).
// local
func xavA64CspStepRaw(st []any, ins []any, j int64, cx []any) []any {
	op := alHead(ins)
	d := xavI1(ins)
	fr := alCons(alSym("i"), alWrap((alWrap((j * 64)) + 63)))
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"):
		if (alAt(cx, 2) == nil) {
			return st
		} else {
			return alNarrow[[]any](alPut(alPut(st, 16, alSym("clob")), 17, alSym("clob")))
		}
	case alSym("mov-rr"):
		if (alEqual(d, 29) && alEqual(xavI2(ins), 31)) {
			return alNarrow[[]any](alPut(alPut(st, 29, alCons(alSym("f"), 0)), 31, alCons(alSym("f"), 0)))
		} else if alEqual(d, 31) {
			return alNarrow[[]any](alPut(st, 31, xavA64CspGtok(st, xavI2(ins), true)))
		} else {
			return xavA64CspGset(st, d, xavA64CspGtok(st, xavI2(ins), true))
		}
	case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"):
		k := func() any { if alTruthy(member(op, []any{alSym("add-i12"), alSym("sub-i12")})) { return alWrap((xavI3(ins) * 4096)) }; return xavI3(ins) }()
		src := xavA64CspGtok(st, xavI2(ins), true)
		x0 := xavA64CspTadd(
			src,
			func() any { if alTruthy(member(op, []any{alSym("sub-i"), alSym("sub-i12"), alSym("subs-i")})) { return alWrap((0 - k)) }; return k }(),
			fr,
		)
		x := func() any {
			if (alEqual(x0, fr) && ((k & 7) == 0) && alTruthy(xavA64CspTag0P(src, alAt(cx, 6)))) {
				return alSym("tag0")
			} else if (alEqual(x0, fr) && alTruthy(xavA64CspPtrSrcP(src, alAt(cx, 2), alAt(cx, 6)))) {
				return alCons(alSym("dp"), alTail(fr))
			} else {
				return x0
			}
		}()
		if alEqual(d, 31) {
			return alNarrow[[]any](alPut(st, 31, x))
		} else {
			return xavA64CspGset(st, d, x)
		}
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"):
		a := xavA64CspGtok(st, xavI2(ins), nil)
		b := xavA64CspGtok(st, xavI3(ins), nil)
		x0 := xavA64CspTaddR(a, b, member(op, []any{alSym("sub-r"), alSym("subs-r")}), fr, alAt(cx, 6))
		x := func() any {
			if (alEqual(x0, fr) &&
				(alTruthy(xavA64CspPtrSrcP(a, alAt(cx, 2), alAt(cx, 6))) ||
					alTruthy(xavA64CspPtrSrcP(b, alAt(cx, 2), alAt(cx, 6))))) {
				return alCons(alSym("dp"), alTail(fr))
			} else {
				return x0
			}
		}()
		return xavA64CspGset(st, d, x)
	case alSym("mul"):
		a := xavA64CspGtok(st, xavI2(ins), nil)
		b := xavA64CspGtok(st, xavI3(ins), nil)
		if ((!alTruthy(xavA64CspFrameTokP(a))) &&
			(!alTruthy(xavA64CspFrameTokP(b))) &&
			(!alTruthy(xavA64CspTcTokP(a))) &&
			(!alTruthy(xavA64CspTcTokP(b))) &&
			(!(alTruthy(xavA64CspPtrSrcP(a, alAt(cx, 2), alAt(cx, 6))))) &&
			(!(alTruthy(xavA64CspPtrSrcP(b, alAt(cx, 2), alAt(cx, 6))))) &&
			(alTruthy(xavA64CspTag0P(a, alAt(cx, 6))) || alTruthy(xavA64CspTag0P(b, alAt(cx, 6))))) {
			return xavA64CspGset(st, d, alSym("tag0"))
		} else {
			return xavA64CspStepMem(st, ins, j, cx)
		}
	case alSym("adr-ldr-x"):
		sym := xavI2(ins)
		if alEqual(sym, "rt_val_t") {
			return xavA64CspGset(st, d, alCons(alSym("k"), 15))
		} else if (stringp(sym) &&
			(alEqual(sym, "rt_val_empty_str") ||
				alTruthy(xavStrStartsWithP(sym, "xsym_")) ||
				alTruthy(xavStrStartsWithP(sym, "xq_")) ||
				alTruthy(xavStrStartsWithP(sym, "xbig_")))) {
			return xavA64CspGset(st, d, alSym("gcok"))
		} else {
			return xavA64CspStepMem(st, ins, j, cx)
		}
	case alSym("adr-lbl-add"):
		sym := xavI2(ins)
		if (stringp(sym) && alTruthy(xavStrStartsWithP(sym, "xstr_")) && alEqual(xavI3(ins), 2)) {
			return xavA64CspGset(st, d, alSym("gcok"))
		} else {
			return xavA64CspStepMem(st, ins, j, cx)
		}
	case alSym("movz"):
		return xavA64CspGset(st, d, alCons(alSym("k"), alWrap(alShl(xavI2(ins), alWrap((16 * xavI3(ins)))))))
	case alSym("movn"):
		return xavA64CspGset(
			st,
			d,
			alCons(alSym("k"), alWrap((-1 - alWrap(alShl(xavI2(ins), alWrap((16 * xavI3(ins)))))))),
		)
	case alSym("ubfm"):
		c := xavA64CspGtok(st, xavI2(ins), nil)
		if ((!alTruthy(xavA64CspFrameTokP(c))) &&
			(!alTruthy(xavA64CspTcTokP(c))) &&
			(!(alTruthy(xavA64CspPtrSrcP(c, alAt(cx, 2), alAt(cx, 6))))) &&
			alTruthy(fixnump(xavI3(ins))) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI3(ins) >= 1) &&
			(xavI3(ins) <= 61) &&
			(xavI4(ins) >= 0) &&
			(xavI4(ins) < xavI3(ins))) {
			return xavA64CspGset(st, d, alSym("tag0"))
		} else {
			return xavA64CspStepMem(st, ins, j, cx)
		}
	case alSym("csel"):
		return xavA64CspGset(
			st,
			d,
			xavA64CspCselTok(
				xavA64CspGtok(st, xavI2(ins), nil),
				xavA64CspGtok(st, xavI3(ins), nil),
				alAt(cx, 6),
			),
		)
	case alSym("csneg"):
		a := xavA64CspGtok(st, xavI2(ins), nil)
		b := xavA64CspGtok(st, xavI3(ins), nil)
		if ((!alTruthy(xavA64CspFrameTokP(b))) &&
			(!alTruthy(xavA64CspTcTokP(b))) &&
			(!(alTruthy(xavA64CspPtrSrcP(b, alAt(cx, 2), alAt(cx, 6))))) &&
			alTruthy(xavA64CspTag0P(b, alAt(cx, 6)))) {
			return xavA64CspGset(st, d, xavA64CspCselTok(a, alSym("tag0"), alAt(cx, 6)))
		} else {
			return xavA64CspStepMem(st, ins, j, cx)
		}
	case alSym("csinc"), alSym("csinv"):
		return xavA64CspStepCsop(op, st, ins, d, j, cx)
	case alSym("orr-r-lsl"), alSym("add-r-lsl"), alSym("sub-r-lsl"), alSym("eor-r-lsl"), alSym("and-r-lsl"):
		a := xavA64CspGtok(st, xavI2(ins), nil)
		b := xavA64CspGtok(st, xavI3(ins), nil)
		sh := xavI4(ins)
		if ((!alTruthy(xavA64CspFrameTokP(a))) &&
			(!alTruthy(xavA64CspFrameTokP(b))) &&
			(!alTruthy(xavA64CspTcTokP(a))) &&
			(!alTruthy(xavA64CspTcTokP(b))) &&
			(!(alTruthy(xavA64CspPtrSrcP(a, alAt(cx, 2), alAt(cx, 6))))) &&
			(!(alTruthy(xavA64CspPtrSrcP(b, alAt(cx, 2), alAt(cx, 6))))) &&
			alTruthy(fixnump(sh)) &&
			(sh >= 0) &&
			(sh < 64)) {
			if ((alEq(op, alSym("add-r-lsl")) || alEq(op, alSym("sub-r-lsl"))) &&
				pairp(a) &&
				alEq(alHead(a), alSym("k")) &&
				pairp(b) &&
				alEq(alHead(b), alSym("k")) &&
				(sh < 60)) {
				return xavA64CspGset(
					st,
					d,
					alCons(alSym("k"), func() any { if alEq(op, alSym("add-r-lsl")) { return alWrap((alTail(a) + alWrap(alShl(alTail(b), sh)))) }; return alWrap((alTail(a) - alWrap(alShl(alTail(b), sh)))) }()),
				)
			} else if (((sh >= 3) || alTruthy(xavA64CspTag0P(b, alAt(cx, 6)))) &&
				(alEq(op, alSym("and-r-lsl")) || alTruthy(xavA64CspTag0P(a, alAt(cx, 6))))) {
				return xavA64CspGset(st, d, alSym("tag0"))
			} else {
				return xavA64CspStepMem(st, ins, j, cx)
			}
		} else {
			return xavA64CspStepMem(st, ins, j, cx)
		}
	case alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"):
		c := xavA64CspGtok(st, xavI2(ins), nil)
		m8 := alAnd(
			fixnump(xavI3(ins)),
			func() any {
				return alAnd(
					fixnump(xavI4(ins)),
					func() any {
						return ((xavI3(ins) > 0) && (xavI3(ins) <= 61) && (xavI4(ins) >= 0) && (xavI4(ins) < xavI3(ins)))
					},
				)
			},
		)
		if (alTruthy(m8) &&
			(!alTruthy(xavA64CspFrameTokP(c))) &&
			(!alTruthy(xavA64CspTcTokP(c))) &&
			(!(alTruthy(xavA64CspPtrSrcP(c, alAt(cx, 2), alAt(cx, 6))))) &&
			(alEq(op, alSym("and-bm")) || alTruthy(xavA64CspTag0P(c, alAt(cx, 6))))) {
			return xavA64CspGset(st, d, alSym("tag0"))
		} else if (pairp(c) &&
			alEq(alHead(c), alSym("k")) &&
			alEqual(xavI3(ins), 0) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI4(ins) >= 0) &&
			(xavI4(ins) < 60)) {
			m := alWrap((alWrap(alShl(1, alWrap((xavI4(ins) + 1)))) - 1))
			return xavA64CspGset(
				st,
				d,
				alCons(alSym("k"), func() any {
					__xar_case_k_2 := op
					switch __xar_case_k_2 {
					case alSym("and-bm"):
						return (alTail(c) & m)
					case alSym("orr-bm"):
						return ((alTail(c) & alWrap((-1 - m))) | m)
					default:
						return (alTail(c) ^ m)
					}
				}()),
			)
		} else {
			return xavA64CspStepMem(st, ins, j, cx)
		}
	case alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"):
		c := xavA64CspGtok(st, xavI2(ins), nil)
		if (alTruthy(fixnump(xavI3(ins))) &&
			alTruthy(fixnump(xavI4(ins))) &&
			alTruthy(xavA64GcBm0FixP(xavI3(ins), xavI4(ins))) &&
			(!alTruthy(xavA64CspFrameTokP(c))) &&
			(!alTruthy(xavA64CspTcTokP(c))) &&
			(!(alTruthy(xavA64CspPtrSrcP(c, alAt(cx, 2), alAt(cx, 6))))) &&
			(alEq(op, alSym("and-bm0")) || alTruthy(xavA64CspTag0P(c, alAt(cx, 6))))) {
			return xavA64CspGset(st, d, alSym("tag0"))
		} else {
			return xavA64CspStepMem(st, ins, j, cx)
		}
	case alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("madd"), alSym("msub"), alSym("neg-r"), alSym("lslv"):
		s1 := xavA64CspStepTag0(st, ins, d, alAt(cx, 2), alAt(cx, 6))
		if (s1 == nil) {
			return xavA64CspStepMem(st, ins, j, cx)
		} else {
			return s1
		}
	case alSym("movk"):
		c := xavA64CspGtok(st, d, nil)
		return xavA64CspGset(
			st,
			d,
			func() any {
				if (pairp(c) && alEq(alHead(c), alSym("k"))) {
					return alCons(alSym("k"), (alWrap((alTail(c) - (alTail(c) & alWrap(alShl(65535, alWrap((16 * xavI3(ins)))))))) | alWrap(alShl(xavI2(ins), alWrap((16 * xavI3(ins)))))))
				} else if alTruthy(xavA64CspFrameTokP(c)) {
					return alSym("fpu")
				} else if alTruthy(xavA64CspTcTokP(c)) {
					return alSym("tcu")
				} else if alTruthy(xavA64CspPtrSrcP(c, alAt(cx, 2), alAt(cx, 6))) {
					return alCons(alSym("dp"), alTail(fr))
				} else {
					return fr
				}
			}(),
		)
	case alSym("fmov-dd"), alSym("v-mov"):
		return alNarrow[[]any](alPut(st, alWrap((32 + d)), alAt(st, alWrap((32 + xavI2(ins))))))
	case alSym("fmov-xd"):
		return xavA64CspGset(st, d, alAt(st, alWrap((32 + xavI2(ins)))))
	case alSym("fmov-dx"):
		return alNarrow[[]any](alPut(st, alWrap((32 + d)), xavA64CspGtok(st, xavI2(ins), nil)))
	case alSym("v-dup-gpr"):
		return alNarrow[[]any](alPut(st, alWrap((32 + xavI2(ins))), func() any {
			c := xavA64CspGtok(st, xavI3(ins), nil)
			if (pairp(c) && alEq(alHead(c), alSym("k"))) {
				return c
			} else if alTruthy(xavA64CspFrameTokP(c)) {
				return alSym("fpu")
			} else if alTruthy(xavA64CspTcTokP(c)) {
				return alSym("tcu")
			} else if alTruthy(xavA64CspPtrSrcP(c, alAt(cx, 2), alAt(cx, 6))) {
				return alCons(alSym("dp"), alTail(fr))
			} else {
				return fr
			}
		}()))
	case alSym("bl"), alSym("blr"):
		ci := alMapGetOr(alAt(cx, 1), j, []any{8, 8, true})
		s3 := xavA64CspStepCall(
			st,
			j,
			nth(0, ci),
			nth(1, ci),
			nth(2, ci),
			alAt(cx, 2),
			alAt(cx, 3),
			alMapGetOr(alAt(cx, 5), j, map[any]any{}),
		)
		if (alEq(op, alSym("bl")) && stringp(xavI1(ins)) && alTruthy(xavA64GcRtFixRetP(xavI1(ins)))) {
			return alNarrow[[]any](alPut(s3, 0, alSym("tag0")))
		} else if (alEq(op, alSym("bl")) && alTruthy(xavA64CspRtValRetP(xavI1(ins)))) {
			return alNarrow[[]any](alPut(s3, 0, alSym("gcok")))
		} else {
			return s3
		}
	case alSym("stp-pre"):
		return xavA64CspStepStpPre(st, ins)
	case alSym("ldp-post"):
		return xavA64CspStepLdpPost(st, ins, j, cx)
	case alSym("add-ext"), alSym("sub-ext"):
		if alEqual(d, 31) {
			return alNarrow[[]any](alPut(st, 31, xavA64CspTaddR(
				xavA64CspGtok(st, xavI2(ins), true),
				xavA64CspGtok(st, xavI3(ins), nil),
				alEq(op, alSym("sub-ext")),
				alSym("unk"),
				alAt(cx, 6),
			)))
		} else {
			src := xavA64GprValReadMask(ins)
			return xavA64CspWriteFresh(
				st,
				xavA64GprWriteMask(ins),
				0,
				j,
				src,
				xavA64CspMaskPtrP(st, src, 0, alAt(cx, 2), alAt(cx, 6)),
			)
		}
	default:
		return xavA64CspStepMem(st, ins, j, cx)
	}
}

// Apply one checked `l.select` def anchor `(sl tk)` onto `s` using `s0[sl]` and arm `specs`: accepts a matching `csel`
// or valid arm copy, clobbers a pure-variable heap-`val` `csel` with a definite wrong operand, and drops non-selects.
// local
func xavA64CspApplyLsel(s []any, s0 []any, sl int64, tk any, src any, specs []any, gcs map[any]any, nm any, killP any) []any {
	cur := alAt(s0, sl)
	s1 := xavA64CspKillIf(s, nm, killP, gcs)
	if (pairp(cur) && alEq(alHead(cur), alSym("csel"))) {
		if alTruthy(xavA64CspSelMatchP(cur, specs, gcs)) {
			return alNarrow[[]any](alPut(s1, sl, tk))
		} else if ((!alTruthy(xavA64CspSpecsHasKP(specs))) &&
			(alTruthy(xavA64CspDefWrongSelOpP(nth(1, cur), specs, gcs)) ||
				alTruthy(xavA64CspDefWrongSelOpP(nth(2, cur), specs, gcs)))) {
			return alNarrow[[]any](alPut(s1, sl, alSym("clob")))
		} else {
			return s1
		}
	} else if ((!(src == nil)) && alTruthy(xavA64CspSelOpOkP(cur, specs, gcs))) {
		return alNarrow[[]any](alPut(s1, sl, tk))
	} else if ((!alTruthy(xavA64CspSpecsHasKP(specs))) &&
		((pairp(cur) && alEq(alHead(cur), alSym("i"))) || alTruthy(xavA64CspDpTokP(cur)))) {
		return alNarrow[[]any](alPut(s1, sl, alSym("clob")))
	} else {
		return s1
	}
}

// State after instruction `ins` at `j` with its checked def anchors applied: each `(token slot . root-p)` writes the token
// into the slot (the anchor of an identity-class root first drops the name from every older copy).
// An anchor on a register move or frame reload (xav-a64-csp-copy-src) also names the copied bits: when the source held a fresh word `(i . J)`, every copy of
// that word takes the value's token (a pass may compute a value into a scratch register and move it to the RA's
// register later, keeping a copy); when the source holds another AIR value, the move copies that value and the anchor
// claim is dropped (conservative: the claimed value is then just not held there).
// Exact machine-computed constant map `kmap` (GPR 0..30 -> 64-bit constant) after `ins` stepped `st` -> `s0`.
// Clears every GPR written by `ins` (plus x0..x18/x30 on calls and x16/x17 on labels), then records exact `(k . c)`
// constants computed by `xav-a64-csp-step-raw` or copied via `mov-rr`.
// local
func xavA64CspStepKmap(st []any, s0 []any, ins []any) map[any]any {
	km0 := alAt(st, 66)
	op := alHead(ins)
	wm := func() any {
		if alTruthy(member(op, []any{alSym("bl"), alSym("blr")})) {
			return 1074266111
		} else if alEq(op, alSym("lbl")) {
			return 196608
		} else {
			return xavA64GprWriteMask(ins)
		}
	}()
	km1 := func() any {
		if ((alLen(km0) == 0) || (wm == 0)) {
			return km0
		} else {
			return alMapFold(func(m map[any]any, r int64, c any) map[any]any {
				if (!((wm & xavBit(r)) == 0)) {
					return m
				} else {
					return alNarrow[map[any]any](alPut(m, r, c))
				}
			}, map[any]any{}, km0)
		}
	}()
	d := xavI1(ins)
	if (alTruthy(fixnump(d)) &&
		(d >= 0) &&
		(d < 31) &&
		(!(alTruthy(member(op, []any{alSym("bl"), alSym("blr"), alSym("lbl")})))) &&
		(!((wm & xavBit(d)) == 0))) {
		t0 := alAt(s0, d)
		if (pairp(t0) && alEq(alHead(t0), alSym("k")) && alTruthy(fixnump(alTail(t0)))) {
			return alNarrow[map[any]any](alPut(km1, d, alTail(t0)))
		} else if (alEq(op, alSym("mov-rr")) && alTruthy(fixnump(xavI2(ins))) && alHas(km0, xavI2(ins))) {
			return alNarrow[map[any]any](alPut(km1, d, alGet(km0, xavI2(ins))))
		} else {
			return km1
		}
	} else {
		return km1
	}
}

// local
func xavA64CspStep(st []any, ins []any, j int64, cx []any) []any {
	s0 := xavA64CspStepRaw(st, ins, j, cx)
	nm := alMapGetOr(alAt(cx, 4), j, nil)
	s1 := func() any {
		if (nm == nil) {
			return s0
		} else {
			return xavListFold(
				func(s []any, pr any) []any {
					return xavA64CspSubstTok(xavA64CspKill(s, alTail(alTail(pr)), alAt(cx, 6)), alHead(pr), alTail(pr))
				},
				s0,
				nm,
			)
		}
	}()
	s2 := xavListFold(
		func(s []any, d any) []any {
			sl := alHead(alTail(d))
			src := xavA64CspCopySrc(st, ins, sl)
			tk := func() any {
				if (alTruthy(xavA64CspTag0P(alAt(s0, sl), alAt(cx, 6))) &&
					pairp(alHead(d)) &&
					alTruthy(member(alHead(alHead(d)), []any{alSym("v"), alSym("w")}))) {
					return alCons(alSym("f0"), alTail(alHead(d)))
				} else {
					return alHead(d)
				}
			}()
			specs := func() any { if ((alLen(cx) > 7) && pairp(alHead(d))) { return alMapGetOr(alAt(cx, 7), alTail(alHead(d)), nil) }; return nil }()
			if (alTruthy(xavA64CspFrameTokP(alAt(s0, sl))) || alTruthy(xavA64CspTcTokP(alAt(s0, sl)))) {
				return s
			} else if pairp(specs) {
				return xavA64CspApplyLsel(s, s0, sl, tk, src, specs, alAt(cx, 6), alTail(alHead(d)), alTail(alTail(d)))
			} else if pairp(xavA64CspTnames(src)) {
				return s
			} else if (pairp(src) && alEq(alHead(src), alSym("i"))) {
				return xavA64CspSubstTok(
					alPut(xavA64CspKillIf(s, alTail(alHead(d)), alTail(alTail(d)), alAt(cx, 6)), sl, tk),
					src,
					tk,
				)
			} else {
				return alNarrow[[]any](alPut(xavA64CspKillIf(s, alTail(alHead(d)), alTail(alTail(d)), alAt(cx, 6)), sl, tk))
			}
		},
		s1,
		alMapGetOr(alAt(cx, 0), j, nil),
	)
	km := xavA64CspStepKmap(st, s0, ins)
	if alEq(km, alAt(s2, 66)) {
		return s2
	} else {
		return alNarrow[[]any](alPut(s2, 66, km))
	}
}

// `st` with the value name `nm` dropped from every word (a def anchor of `nm` redefines it: older copies hold an older
// instance's bits, preserving `fxk`/`gcok` GC-safety when the last name of a GC-safe token is dropped).
// local
func xavA64CspKill(st []any, nm any, gcs map[any]any) []any {
	rn := func(x any) any {
		if alTruthy(xavA64CspTokHasP(x, nm)) {
			r := xavA64CspTmk(
				alHead(x),
				xavListFold(
					func(a []any, n any) []any {
						if alEqual(n, nm) {
							return a
						} else {
							return alCons(n, a)
						}
					},
					nil,
					xavA64CspTnames(x),
				),
			)
			if ((!(alEq(r, alSym("unk")))) &&
				((!(alTruthy(xavA64CspDpJoinP(x, gcs)))) || alTruthy(xavA64CspDpJoinP(r, gcs)))) {
				return r
			} else if alTruthy(xavA64CspTag0P(x, gcs)) {
				return alSym("tag0")
			} else if alTruthy(xavA64CspFxkP(x, gcs)) {
				return alSym("fxk")
			} else if alTruthy(xavA64CspGcSafeP(x, gcs)) {
				return alSym("gcok")
			} else {
				return alSym("unk")
			}
		} else {
			return x
		}
	}
	s1 := xavA64CspStMapRegs(st, 0, rn)
	m0 := alAt(s1, 64)
	m1 := alMapFold(func(m map[any]any, k int64, t1 any) map[any]any {
		t2 := rn(t1)
		if alEq(t2, t1) {
			return m
		} else {
			return alNarrow[map[any]any](alPut(m, k, t2))
		}
	}, m0, m0)
	if alEq(m1, m0) {
		return s1
	} else {
		return alNarrow[[]any](alPut(s1, 64, m1))
	}
}

// `st` with `nm` dropped (xav-a64-csp-kill) when `kill-p` (an anchor of the identity class's root itself; a copy's
// anchor names the same bits).
// local
func xavA64CspKillIf(st []any, nm any, killP any, gcs map[any]any) []any {
	if alTruthy(killP) {
		return xavA64CspKill(st, nm, gcs)
	} else {
		return st
	}
}

// `st` with every word holding token `from` set to `to`.
// local
func xavA64CspSubstTok(st []any, from any, to_2 any) []any {
	rn := func(x any) any {
		if alEqual(x, from) {
			return to_2
		} else {
			return x
		}
	}
	s1 := xavA64CspStMapRegs(st, 0, rn)
	m0 := alAt(s1, 64)
	m1 := alMapFold(func(m map[any]any, k int64, t1 any) map[any]any {
		t2 := rn(t1)
		if alEq(t2, t1) {
			return m
		} else {
			return alNarrow[map[any]any](alPut(m, k, t2))
		}
	}, m0, m0)
	if alEq(m1, m0) {
		return s1
	} else {
		return alNarrow[[]any](alPut(s1, 64, m1))
	}
}

// Token a copying instruction `ins` copies in state `st`: the source of a register move, or the frame word of an 8-byte
// load through a frame address (a reload); nil for any other instruction.
// local
func xavA64CspCopySrc(st []any, ins []any, sl int64) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("mov-rr"):
		return xavA64CspGtok(st, xavI2(ins), true)
	case alSym("fmov-xd"), alSym("fmov-dd"), alSym("v-mov"):
		return alAt(st, alWrap((32 + xavI2(ins))))
	case alSym("fmov-dx"):
		return xavA64CspGtok(st, xavI2(ins), nil)
	case alSym("ldur-x"), alSym("ldr-x"), alSym("ldur-d"), alSym("ldr-d"):
		b := xavA64CspGtok(st, xavI2(ins), true)
		if (pairp(b) && alEq(alHead(b), alSym("f")) && alTruthy(fixnump(xavI3(ins)))) {
			return alMapGetOr(alAt(st, 64), alWrap((alTail(b) + alHead(alTail(xavA64CspLoadSpan(ins))))), alAt(st, 65))
		} else {
			return nil
		}
	case alSym("ldp-off"):
		b := xavA64CspGtok(st, xavI3(ins), true)
		if (pairp(b) && alEq(alHead(b), alSym("f")) && alTruthy(fixnump(xavI4(ins)))) {
			lo := alWrap((alTail(b) + alHead(alTail(xavA64CspLoadSpan(ins)))))
			if alEqual(sl, xavI1(ins)) {
				return alMapGetOr(alAt(st, 64), lo, alAt(st, 65))
			} else if alEqual(sl, xavI2(ins)) {
				return alMapGetOr(alAt(st, 64), alWrap((lo + 8)), alAt(st, 65))
			} else {
				return nil
			}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// True when runtime helper `tgt` always returns a tagged fixnum (`(w & 7) == 0`) in `x0`.
func xavA64GcRtFixRetP(tgt string) bool {
	return (alEqual(tgt, "rt_b_len") ||
		alEqual(tgt, "rt_b_length") ||
		alEqual(tgt, "rt_b_string_length") ||
		alEqual(tgt, "rt_b_vec_len") ||
		alEqual(tgt, "rt_b_u8_vec_len") ||
		alEqual(tgt, "rt_b_i64_vec_len") ||
		alEqual(tgt, "rt_b_f64_vec_len") ||
		alEqual(tgt, "rt_b_i32_vec_len") ||
		alEqual(tgt, "rt_b_f32_vec_len") ||
		alEqual(tgt, "rt_b_map_len") ||
		alEqual(tgt, "rt_b_slice_len") ||
		alEqual(tgt, "rt_b_strbuf_len") ||
		alEqual(tgt, "rt_b_u8_vec_ref") ||
		alEqual(tgt, "rt_b_i32_vec_ref") ||
		alEqual(tgt, "rt_b_char_code") ||
		alEqual(tgt, "rt_b_char_code_at") ||
		alEqual(tgt, "rt_b_bytes_byte") ||
		alEqual(tgt, "rt_b_bytes_u16_at") ||
		alEqual(tgt, "rt_b_bytes_u32_at") ||
		alEqual(tgt, "rt_b_bytes_find_byte") ||
		alEqual(tgt, "rt_b_bytes_find_byte_in") ||
		alEqual(tgt, "rt_b_bytes_find_json_special") ||
		alEqual(tgt, "rt_b_bytes_find_html_special") ||
		alEqual(tgt, "rt_b_bytes_skip_ws") ||
		alEqual(tgt, "rt_b_bytes_skip_json_ws") ||
		alEqual(tgt, "rt_b_bytes_scan_atom") ||
		alEqual(tgt, "rt_b_bytes_crc32c") ||
		alEqual(tgt, "rt_b_string_find") ||
		alEqual(tgt, "rt_b_string_index_of") ||
		alEqual(tgt, "rt_ext_bytes_len") ||
		alEqual(tgt, "rt_ext_bytes_u8_at") ||
		alEqual(tgt, "rt_ext_bytes_u16_at") ||
		alEqual(tgt, "rt_ext_bytes_u32_at") ||
		alEqual(tgt, "rt_ext_bytes_crc32c") ||
		alEqual(tgt, "rt_ext_bytes_cmp_str_range") ||
		alEqual(tgt, "rt_mut_bytes_len") ||
		alEqual(tgt, "rt_mut_bytes_u8_at") ||
		alEqual(tgt, "rt_mut_bytes_u16_at") ||
		alEqual(tgt, "rt_mut_bytes_u32_at") ||
		alEqual(tgt, "rt_b_i64_popcnt") ||
		alEqual(tgt, "rt_b_i64_ctz") ||
		alEqual(tgt, "rt_b_i64_clz") ||
		alTruthy(xavStrStartsWithP(tgt, "rt_b_fx_")))
}

// Mark multi-value `call`/`call.u` destinations `dsts[i]` whose lane `i < 8` is set in callee fixnum mask `cm`.
func xavA64GcMvCallFix(dsts any, i int64, cm int64, acc XaiStrSet) XaiStrSet {
	if ((!pairp(dsts)) || (i >= 8) || (cm == 0)) {
		return acc
	} else {
		d := alHead(dsts)
		dnm := func() any { if pairp(d) { return xavAirId(alHead(d)) }; return nil }()
		dty := func() any { if (pairp(d) && pairp(alTail(d))) { return xavAirId(nth(1, d)) }; return "" }()
		hit := (stringp(dnm) && alEqual(dty, "val") && (!((cm & xavBit(i)) == 0)))
		return xavA64GcMvCallFix(
			alTail(dsts),
			alWrap((i + 1)),
			cm,
			func() any { if alTruthy(hit) { return alPut(acc, dnm, true) }; return acc }(),
		)
	}
}

// Scan prologue/preheader `imap[k..lim)` tracking regs/slots holding `rstr` (`sp` set: reg `0..29` or `1000-off` for
// `[x29+off]`) and regs/slots holding `sat_sub([rstr + 6], slack)` (`lm` map: key -> slack `>= 0`).
// local
func xavA64BcsScanLen(imap []any, k int64, lim int64, sp XaiIntIntMap, lm XaiIntIntMap) XaiIntIntMap {
	if (k >= lim) {
		return lm
	} else {
		ins := alAt(imap, k)
		op := alHead(ins)
		if (alEq(op, alSym("ldur-x")) &&
			alEqual(xavI3(ins), 6) &&
			alTruthy(fixnump(xavI1(ins))) &&
			alTruthy(fixnump(xavI2(ins))) &&
			alHas(sp, xavI2(ins))) {
			return xavA64BcsScanLen(imap, alWrap((k + 1)), lim, alDel(sp, xavI1(ins)), alPut(lm, xavI1(ins), 0))
		} else if (alEq(op, alSym("ldur-x")) &&
			alEqual(xavI2(ins), 29) &&
			alTruthy(fixnump(xavI1(ins))) &&
			alTruthy(fixnump(xavI3(ins))) &&
			(xavI3(ins) < 0)) {
			d := xavI1(ins)
			sk := alWrap((1000 - xavI3(ins)))
			sp1 := func() any { if alHas(sp, sk) { return alPut(sp, d, 1) }; return alDel(sp, d) }()
			lm1 := func() any { if alHas(lm, sk) { return alPut(lm, d, alGet(lm, sk)) }; return alDel(lm, d) }()
			return xavA64BcsScanLen(imap, alWrap((k + 1)), lim, sp1, lm1)
		} else if (alEq(op, alSym("stur-x")) &&
			alEqual(xavI2(ins), 29) &&
			alTruthy(fixnump(xavI1(ins))) &&
			alTruthy(fixnump(xavI3(ins))) &&
			(xavI3(ins) < 0)) {
			s := xavI1(ins)
			sk := alWrap((1000 - xavI3(ins)))
			sp1 := func() any { if alHas(sp, s) { return alPut(sp, sk, 1) }; return alDel(sp, sk) }()
			lm1 := func() any { if alHas(lm, s) { return alPut(lm, sk, alGet(lm, s)) }; return alDel(lm, sk) }()
			return xavA64BcsScanLen(imap, alWrap((k + 1)), lim, sp1, lm1)
		} else if (alEq(op, alSym("ldp-off")) &&
			alEqual(xavI3(ins), 29) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI4(ins) < 0)) {
			r0 := xavI1(ins)
			r1 := xavI2(ins)
			o0 := alWrap((8 * xavI4(ins)))
			k0 := alWrap((1000 - o0))
			k1 := alWrap((1000 - alWrap((o0 + 8))))
			sp0 := func() any { if alHas(sp, k0) { return alPut(sp, r0, 1) }; return alDel(sp, r0) }()
			sp1 := func() any { if alHas(sp, k1) { return alPut(sp0, r1, 1) }; return alDel(sp0, r1) }()
			lm0 := func() any { if alHas(lm, k0) { return alPut(lm, r0, alGet(lm, k0)) }; return alDel(lm, r0) }()
			lm1 := func() any { if alHas(lm, k1) { return alPut(lm0, r1, alGet(lm, k1)) }; return alDel(lm0, r1) }()
			return xavA64BcsScanLen(imap, alWrap((k + 1)), lim, sp1, lm1)
		} else if (alEq(op, alSym("stp-off")) &&
			alEqual(xavI3(ins), 29) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI4(ins) < 0)) {
			r0 := xavI1(ins)
			r1 := xavI2(ins)
			o0 := alWrap((8 * xavI4(ins)))
			k0 := alWrap((1000 - o0))
			k1 := alWrap((1000 - alWrap((o0 + 8))))
			sp0 := func() any { if alHas(sp, r0) { return alPut(sp, k0, 1) }; return alDel(sp, k0) }()
			sp1 := func() any { if alHas(sp, r1) { return alPut(sp0, k1, 1) }; return alDel(sp0, k1) }()
			lm0 := func() any { if alHas(lm, r0) { return alPut(lm, k0, alGet(lm, r0)) }; return alDel(lm, k0) }()
			lm1 := func() any { if alHas(lm, r1) { return alPut(lm0, k1, alGet(lm, r1)) }; return alDel(lm0, k1) }()
			return xavA64BcsScanLen(imap, alWrap((k + 1)), lim, sp1, lm1)
		} else if (alEq(op, alSym("mov-rr")) && alTruthy(fixnump(xavI1(ins))) && alTruthy(fixnump(xavI2(ins)))) {
			d := xavI1(ins)
			s := xavI2(ins)
			sp1 := func() any { if alHas(sp, s) { return alPut(sp, d, 1) }; return alDel(sp, d) }()
			lm1 := func() any { if alHas(lm, s) { return alPut(lm, d, alGet(lm, s)) }; return alDel(lm, d) }()
			return xavA64BcsScanLen(imap, alWrap((k + 1)), lim, sp1, lm1)
		} else if (alEq(op, alSym("csel")) &&
			alEqual(xavI3(ins), 31) &&
			((alEqual(xavI4(ins), "cs") &&
					(k >= 2) &&
					alTruthy(func() any {
						i1 := alAt(imap, alWrap((k - 1)))
						i2 := alAt(imap, alWrap((k - 2)))
						return alAnd(
							alEq(alHead(i1), alSym("sub-i")),
							func() any {
								return alAnd(
									alEqual(xavI1(i1), xavI2(ins)),
									func() any {
										return alAnd(
											fixnump(xavI3(i1)),
											func() any {
												return ((xavI3(i1) > 0) &&
													alEq(alHead(i2), alSym("cmp-i")) &&
													alEqual(xavI1(i2), xavI2(i1)) &&
													alEqual(xavI2(i2), xavI3(i1)) &&
													alHas(lm, xavI2(i1)))
											},
										)
									},
								)
							},
						)
					}())) ||
				(alEqual(xavI4(ins), "ne") &&
					(k >= 4) &&
					alTruthy(func() any {
						i1 := alAt(imap, alWrap((k - 1)))
						i2 := alAt(imap, alWrap((k - 2)))
						i3 := alAt(imap, alWrap((k - 3)))
						i4 := alAt(imap, alWrap((k - 4)))
						return alAnd(
							alEq(alHead(i1), alSym("cmp-i")),
							func() any {
								return alAnd(
									alEqual(xavI2(i1), 0),
									func() any {
										return alAnd(
											alEq(alHead(i3), alSym("cset")),
											func() any {
												return alAnd(
													alEqual(xavI1(i3), xavI1(i1)),
													func() any {
														return alAnd(
															alEqual(xavI2(i3), "cs"),
															func() any {
																return alAnd(
																	alEq(alHead(i2), alSym("sub-i")),
																	func() any {
																		return alAnd(
																			alEqual(xavI1(i2), xavI2(ins)),
																			func() any {
																				return alAnd(
																					fixnump(xavI3(i2)),
																					func() any {
																						return ((xavI3(i2) > 0) &&
																							alEq(alHead(i4), alSym("cmp-i")) &&
																							alEqual(xavI1(i4), xavI2(i2)) &&
																							alEqual(xavI2(i4), xavI3(i2)) &&
																							alHas(lm, xavI2(i2)))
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
					}())))) {
			d := xavI1(ins)
			subi := alAt(imap, func() any { if alEqual(xavI4(ins), "cs") { return alWrap((k - 1)) }; return alWrap((k - 2)) }())
			sl := alWrap((alGet(lm, xavI2(subi)) + xavI3(subi)))
			return xavA64BcsScanLen(imap, alWrap((k + 1)), lim, alDel(sp, d), alPut(lm, d, sl))
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("bl"), alSym("blr"):
				return true
			default:
				return nil
			}
		}()) {
			return xavA64BcsScanLen(
				imap,
				alWrap((k + 1)),
				lim,
				xavA64BcsDelCaller(sp, 0),
				xavA64BcsDelCaller(lm, 0),
			)
		} else {
			wm := xavA64GprWriteMask(ins)
			return xavA64BcsScanLen(
				imap,
				alWrap((k + 1)),
				lim,
				xavA64BcsDelMask(sp, wm, 0),
				xavA64BcsDelMask(lm, wm, 0),
			)
		}
	}
}

// Delete caller-saved GPR keys `0..18` from `m`.
// local
func xavA64BcsDelCaller(m XaiIntIntMap, r int64) XaiIntIntMap {
	if (r >= 19) {
		return m
	} else {
		return xavA64BcsDelCaller(
			func() any { if alHas(m, r) { return alDel(m, r) }; return m }(),
			alWrap((r + 1)),
		)
	}
}

// Delete GPR keys `0..29` set in bitmask `wm` from `m`.
// local
func xavA64BcsDelMask(m XaiIntIntMap, wm int64, r int64) XaiIntIntMap {
	if ((wm == 0) || (r >= 30)) {
		return m
	} else if (!((wm & xavBit(r)) == 0)) {
		return xavA64BcsDelMask(
			func() any { if alHas(m, r) { return alDel(m, r) }; return m }(),
			wm,
			alWrap((r + 1)),
		)
	} else {
		return xavA64BcsDelMask(m, wm, alWrap((r + 1)))
	}
}

// Scan backward `imap[j..lim)` (stopping on any write to `rlen`, label, or call) for `(ldur-x rlen 29 off)` in `lm`.
// local
func xavA64BcsFindRlenLd(imap []any, j int64, lim int64, rlen int64, lm XaiIntIntMap) int64 {
	if (j < lim) {
		return -1
	} else {
		p := alAt(imap, j)
		op := alHead(p)
		if (alEq(op, alSym("ldur-x")) &&
			alEqual(xavI1(p), rlen) &&
			alEqual(xavI2(p), 29) &&
			alTruthy(fixnump(xavI3(p))) &&
			(xavI3(p) < 0) &&
			alHas(lm, alWrap((1000 - xavI3(p))))) {
			return alNarrow[int64](alGet(lm, alWrap((1000 - xavI3(p)))))
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"), alSym("bl"), alSym("blr"), alSym("b"), alSym("b-far"), alSym("ret"), alSym("br"), alSym("brk"):
				return true
			default:
				return nil
			}
		}()) {
			return -1
		} else if (!((xavA64GprWriteMask(p) & xavBit(rlen)) == 0)) {
			return -1
		} else {
			return xavA64BcsFindRlenLd(imap, alWrap((j - 1)), lim, rlen, lm)
		}
	}
}

// Resolve string-length slack (`>= 0`) of register `rlen` at `imap[k]` using `lm` (directly or via `(ldur-x rlen 29 off)`).
// local
func xavA64BcsRlenSlack(imap []any, k int64, rlen int64, lm XaiIntIntMap) int64 {
	if alHas(lm, rlen) {
		return alNarrow[int64](alGet(lm, rlen))
	} else {
		return xavA64BcsFindRlenLd(
			imap,
			alWrap((k - 1)),
			func() any { if (alWrap((k - 10)) > 0) { return alWrap((k - 10)) }; return 0 }(),
			rlen,
			lm,
		)
	}
}

// Find the tagged fixnum source register `rfix` of `(sbfm didx rfix 3 63)` in `imap[j..lim)` without overwriting `didx`.
// local
func xavA64BcsFixSrc(imap []any, j int64, lim int64, didx int64) int64 {
	if (j < lim) {
		return -1
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if (alEq(op, alSym("sbfm")) &&
			alEqual(xavI1(ins), didx) &&
			alEqual(xavI3(ins), 3) &&
			alEqual(xavI4(ins), 63) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) < 28)) {
			return xavI2(ins)
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"), alSym("bl"), alSym("blr"), alSym("b"), alSym("b-far"), alSym("ret"), alSym("br"), alSym("brk"):
				return true
			default:
				return nil
			}
		}()) {
			return -1
		} else if (!((xavA64GprWriteMask(ins) & xavBit(didx)) == 0)) {
			return -1
		} else {
			return xavA64BcsFixSrc(imap, alWrap((j - 1)), lim, didx)
		}
	}
}

// Find sole branch targeting `lbl` in `imap[k..n)` (`-1` if none, `-2` if multiple).
// local
func xavA64BcsSoleBr(imap []any, k int64, n int64, lbl any, found int64) int64 {
	if (k >= n) {
		return found
	} else {
		ins := alAt(imap, k)
		op := alHead(ins)
		tg := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("b"), alSym("b-far"):
				return xavI1(ins)
			case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"):
				return xavI2(ins)
			case alSym("tbz"), alSym("tbnz"):
				return xavI3(ins)
			default:
				return nil
			}
		}()
		if ((!(tg == nil)) && alEqual(tg, lbl)) {
			if (found >= 0) {
				return -2
			} else {
				return xavA64BcsSoleBr(imap, alWrap((k + 1)), n, lbl, k)
			}
		} else {
			return xavA64BcsSoleBr(imap, alWrap((k + 1)), n, lbl, found)
		}
	}
}

// Scan backward `j..lim` for `(cmp-r didx rlen); (bcond "cs" _)` (and optional `+M` high-byte check) proving
// `0 <= didx` and `didx + req < len(rstr)`. `has-lo` tracks `didx < len`, `max-m` tracks proved margin `>= req`.
// local
func xavA64BcsFindChk(imap []any, j int64, lim int64, didx int64, rfix int64, req int64, lm XaiIntIntMap, hasLo bool, maxM int64, allowLbl bool) bool {
	if (alTruthy(hasLo) && (maxM >= req)) {
		return true
	} else if (j < lim) {
		return nil
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if (alEq(op, alSym("bcond")) &&
			alEqual(xavI1(ins), "cs") &&
			(j > 0) &&
			alEq(alHead(alAt(imap, alWrap((j - 1)))), alSym("cmp-r")) &&
			alTruthy(fixnump(xavI2(alAt(imap, alWrap((j - 1))))))) {
			ci := alAt(imap, alWrap((j - 1)))
			r1 := xavI1(ci)
			sl := xavA64BcsRlenSlack(imap, alWrap((j - 1)), xavI2(ci), lm)
			ak := func() any {
				if ((j >= 3) &&
					alEq(alHead(alAt(imap, alWrap((j - 2)))), alSym("ldur-x")) &&
					alEqual(xavI1(alAt(imap, alWrap((j - 2)))), xavI2(ci))) {
					return alWrap((j - 3))
				} else {
					return alWrap((j - 2))
				}
			}()
			if ((sl >= 0) && alEqual(r1, didx)) {
				return xavA64BcsFindChk(
					imap,
					alWrap((j - 2)),
					lim,
					didx,
					rfix,
					req,
					lm,
					true,
					func() any { if (sl > maxM) { return sl }; return maxM }(),
					allowLbl,
				)
			} else if ((sl >= 0) &&
				(ak >= 0) &&
				alEq(alHead(alAt(imap, ak)), alSym("add-i")) &&
				alEqual(xavI1(alAt(imap, ak)), r1) &&
				alEqual(xavI2(alAt(imap, ak)), didx) &&
				alTruthy(fixnump(xavI3(alAt(imap, ak)))) &&
				(xavI3(alAt(imap, ak)) > 0)) {
				m1 := alWrap((sl + xavI3(alAt(imap, ak))))
				return xavA64BcsFindChk(
					imap,
					alWrap((ak - 1)),
					lim,
					didx,
					rfix,
					req,
					lm,
					hasLo,
					func() any { if (m1 > maxM) { return m1 }; return maxM }(),
					allowLbl,
				)
			} else if ((sl >= 0) &&
				(rfix >= 0) &&
				(j >= 3) &&
				alEq(alHead(alAt(imap, alWrap((j - 2)))), alSym("sbfm")) &&
				alEqual(xavI1(alAt(imap, alWrap((j - 2)))), r1) &&
				alEqual(xavI3(alAt(imap, alWrap((j - 2)))), 3) &&
				alEqual(xavI4(alAt(imap, alWrap((j - 2)))), 63) &&
				alEq(alHead(alAt(imap, alWrap((j - 3)))), alSym("add-i")) &&
				alEqual(xavI1(alAt(imap, alWrap((j - 3)))), xavI2(alAt(imap, alWrap((j - 2))))) &&
				alEqual(xavI2(alAt(imap, alWrap((j - 3)))), rfix) &&
				alTruthy(fixnump(xavI3(alAt(imap, alWrap((j - 3)))))) &&
				(xavI3(alAt(imap, alWrap((j - 3)))) > 0) &&
				((xavI3(alAt(imap, alWrap((j - 3)))) & 7) == 0)) {
				m1 := alWrap((sl + alShr(xavI3(alAt(imap, alWrap((j - 3)))), 3)))
				return xavA64BcsFindChk(
					imap,
					alWrap((j - 4)),
					lim,
					didx,
					rfix,
					req,
					lm,
					hasLo,
					func() any { if (m1 > maxM) { return m1 }; return maxM }(),
					allowLbl,
				)
			} else {
				return xavA64BcsFindChk(imap, alWrap((j - 1)), lim, didx, rfix, req, lm, hasLo, maxM, allowLbl)
			}
		} else if (alEq(op, alSym("lbl")) && alTruthy(allowLbl) && (req == 0)) {
			return xavA64BcsFindChk(imap, alWrap((j - 1)), lim, didx, rfix, req, lm, hasLo, maxM, nil)
		} else if (alEq(op, alSym("lbl")) &&
			alTruthy(allowLbl) &&
			(!alTruthy(hasLo)) &&
			(maxM >= req) &&
			(j > 0) &&
			alTruthy(func() any {
				__xar_case_k := alHead(alAt(imap, alWrap((j - 1))))
				switch __xar_case_k {
				case alSym("b"), alSym("b-far"), alSym("ret"), alSym("br"), alSym("brk"):
					return true
				default:
					return nil
				}
			}())) {
			pj := xavA64BcsSoleBr(imap, 0, alLen(imap), xavI1(ins), -1)
			return ((pj > 0) &&
				alTruthy(xavA64BcsFindChk(
					imap,
					alWrap((pj - 1)),
					func() any { if (alWrap((pj - 12)) > 0) { return alWrap((pj - 12)) }; return 0 }(),
					didx,
					-1,
					0,
					lm,
					nil,
					-1,
					nil,
				)))
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"), alSym("bl"), alSym("blr"), alSym("b"), alSym("b-far"), alSym("ret"), alSym("br"), alSym("brk"):
				return true
			default:
				return nil
			}
		}()) {
			return nil
		} else if (!((xavA64GprWriteMask(ins) & xavBit(didx)) == 0)) {
			if ((req == 0) &&
				alEq(op, alSym("add-i")) &&
				alEqual(xavI1(ins), didx) &&
				alTruthy(fixnump(xavI2(ins))) &&
				alTruthy(fixnump(xavI3(ins))) &&
				(xavI3(ins) >= 1) &&
				(xavI3(ins) <= 8)) {
				return xavA64BcsFindChk(imap, alWrap((j - 1)), lim, xavI2(ins), -1, xavI3(ins), lm, nil, -1, nil)
			} else {
				panic("non-exhaustive")
			}
		} else {
			return xavA64BcsFindChk(imap, alWrap((j - 1)), lim, didx, rfix, req, lm, hasLo, maxM, allowLbl)
		}
	}
}

// Find `(add-i base rstr 13/14)` in `imap[j..lim)` without intervening write to `base` or call, returning `(values pos rstr off)`.
// local
func xavA64BcsFindBase(imap []any, j int64, lim int64, base int64, w int64) (int64, int64, int64) {
	if (j < lim) {
		return -1, -1, 0
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if (alEq(op, alSym("add-i")) &&
			alEqual(xavI1(ins), base) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) < 28) &&
			(alEqual(xavI3(ins), 14) || (alEqual(xavI3(ins), 13) && (w == 8)))) {
			return j, xavI2(ins), xavI3(ins)
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("bl"), alSym("blr"), alSym("ret"), alSym("br"), alSym("brk"):
				return true
			default:
				return nil
			}
		}()) {
			return -1, -1, 0
		} else if (!((xavA64GprWriteMask(ins) & xavBit(base)) == 0)) {
			return -1, -1, 0
		} else {
			return xavA64BcsFindBase(imap, alWrap((j - 1)), lim, base, w)
		}
	}
}

// Find the entry register `s` copied into `rstr` via `(mov-rr rstr s)` or `(stur-x s 29 ssl)` in `imap[k..lim)`.
// local
func xavA64BcsOrigReg(imap []any, k int64, lim int64, rstr int64, ssl int64) int64 {
	if (k >= lim) {
		return -1
	} else {
		ins := alAt(imap, k)
		op := alHead(ins)
		if ((ssl == 0) &&
			alEq(op, alSym("mov-rr")) &&
			alEqual(xavI1(ins), rstr) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(xavI2(ins) < 8)) {
			return xavI2(ins)
		} else if ((ssl < 0) &&
			alEq(op, alSym("stur-x")) &&
			alEqual(xavI2(ins), 29) &&
			alEqual(xavI3(ins), ssl) &&
			alTruthy(fixnump(xavI1(ins))) &&
			(xavI1(ins) < 8)) {
			return xavI1(ins)
		} else if ((ssl < 0) &&
			alEq(op, alSym("stp-off")) &&
			alEqual(xavI3(ins), 29) &&
			alTruthy(fixnump(xavI4(ins)))) {
			o0 := alWrap((8 * xavI4(ins)))
			sr := func() any {
				if (o0 == ssl) {
					return xavI1(ins)
				} else if (alWrap((o0 + 8)) == ssl) {
					return xavI2(ins)
				} else {
					return -1
				}
			}()
			if (alTruthy(fixnump(sr)) && (sr >= 0) && (sr < 8)) {
				return sr
			} else if (alTruthy(fixnump(sr)) &&
				(sr >= 8) &&
				(k > 0) &&
				alEq(alHead(alAt(imap, alWrap((k - 1)))), alSym("ldur-x")) &&
				alEqual(xavI1(alAt(imap, alWrap((k - 1)))), sr) &&
				alEqual(xavI2(alAt(imap, alWrap((k - 1)))), 29) &&
				alTruthy(fixnump(xavI3(alAt(imap, alWrap((k - 1)))))) &&
				(xavI3(alAt(imap, alWrap((k - 1)))) < 0)) {
				return xavA64BcsOrigReg(imap, 0, k, rstr, xavI3(alAt(imap, alWrap((k - 1)))))
			} else {
				return xavA64BcsOrigReg(imap, alWrap((k + 1)), lim, rstr, ssl)
			}
		} else {
			return xavA64BcsOrigReg(imap, alWrap((k + 1)), lim, rstr, ssl)
		}
	}
}

// True when `sub` is a tag-5 vector subtype whose `[rb + 3]` word is an immutable 64-bit integer element count.
// local
func xavA64SaVecSubP(sub any) bool {
	return (alTruthy(fixnump(sub)) &&
		((sub == 56) || (sub == 88) || (sub == 104) || (sub == 136) || (sub == 184) || (sub == 248)))
}

// Backward scan in `[lo, k]` confirming straight-line dominating `(and-bm t2 rb 0 2; cmp-i t2 5; bcond ne)` and
// `(ldur-x t rb -5; and-bm t t 61 4; cmp-i t vec-sub; bcond ne)` guards on `rb` with no intervening label, call,
// store, or write to `rb`.
// local
func xavA64SaVecLenGuardP(imap []any, k int64, lo int64, rb int64, subOk bool) bool {
	if (k < lo) {
		return nil
	} else {
		ins := alAt(imap, k)
		op := alHead(ins)
		if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("brk"), alSym("stur-x"), alSym("str-x"), alSym("stp-off"), alSym("str-d"), alSym("stur-d"), alSym("stp-d-off"), alSym("str-w"), alSym("stur-w"), alSym("str-b"), alSym("stur-b"), alSym("str-h"), alSym("stur-h"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("stp-q-off"), alSym("str-rx"), alSym("str-rb"), alSym("str-rw"), alSym("str-rd"), alSym("str-rh"):
				return true
			default:
				return nil
			}
		}()) {
			return nil
		} else if (!((xavA64GprWriteMask(ins) & xavBit(rb)) == 0)) {
			return nil
		} else if ((!alTruthy(subOk)) &&
			(k >= 3) &&
			alEq(op, alSym("bcond")) &&
			alEqual(xavI1(ins), "ne") &&
			alTruthy(func() any {
				i1 := alAt(imap, alWrap((k - 1)))
				i2 := alAt(imap, alWrap((k - 2)))
				i3 := alAt(imap, alWrap((k - 3)))
				return alAnd(
					alEq(alHead(i1), alSym("cmp-i")),
					func() any {
						return alAnd(
							xavA64SaVecSubP(xavI2(i1)),
							func() any {
								return func() any {
									t1 := xavI1(i1)
									return alAnd(
										fixnump(t1),
										func() any {
											return ((t1 >= 0) &&
												(t1 < 30) &&
												(!(t1 == rb)) &&
												alEq(alHead(i2), alSym("and-bm")) &&
												alEqual(xavI1(i2), t1) &&
												alEqual(xavI2(i2), t1) &&
												alEqual(xavI3(i2), 61) &&
												alEqual(xavI4(i2), 4) &&
												alEq(alHead(i3), alSym("ldur-x")) &&
												alEqual(xavI1(i3), t1) &&
												alEqual(xavI2(i3), rb) &&
												alEqual(xavI3(i3), -5))
										},
									)
								}()
							},
						)
					},
				)
			}())) {
			return xavA64SaVecLenGuardP(imap, alWrap((k - 4)), lo, rb, true)
		} else if (alTruthy(subOk) &&
			(k >= 2) &&
			alEq(op, alSym("bcond")) &&
			alEqual(xavI1(ins), "ne") &&
			alTruthy(func() any {
				i1 := alAt(imap, alWrap((k - 1)))
				i2 := alAt(imap, alWrap((k - 2)))
				return alAnd(
					alEq(alHead(i1), alSym("cmp-i")),
					func() any {
						return alAnd(
							alEqual(xavI2(i1), 5),
							func() any {
								return func() any {
									t2 := xavI1(i1)
									return alAnd(
										fixnump(t2),
										func() any {
											return ((t2 >= 0) &&
												(t2 < 30) &&
												(!(t2 == rb)) &&
												alEq(alHead(i2), alSym("and-bm")) &&
												alEqual(xavI1(i2), t2) &&
												alEqual(xavI2(i2), rb) &&
												alEqual(xavI3(i2), 0) &&
												alEqual(xavI4(i2), 2))
										},
									)
								}()
							},
						)
					},
				)
			}())) {
			return true
		} else {
			return xavA64SaVecLenGuardP(imap, alWrap((k - 1)), lo, rb, subOk)
		}
	}
}

// True when `(ldur-x d rb 6)` reads a verified-AIR-L string length word, or `(ldur-x d rb 3)` reads a length word
// of a straight-line tag-5 vector-subtype-guarded register (never frame/TCB/sp-off).
func xavA64SaStrLenLdP(op AlSym, off int64, rb any, xlens XaiStrIntMap, spm int64, tcm int64, spOff any, imap []any, idx int64) bool {
	return (alEq(op, alSym("ldur-x")) &&
		alTruthy(fixnump(rb)) &&
		(rb >= 0) &&
		(rb < 28) &&
		(((spm | tcm) & xavBit(rb)) == 0) &&
		((spOff == nil) || (!(alHas(spOff, rb)))) &&
		(((off == 6) && (alLen(xlens) > 0)) ||
			((off == 3) &&
				(idx > 5) &&
				alTruthy(xavA64SaVecLenGuardP(
					imap,
					alWrap((idx - 1)),
					func() any { if (alWrap((idx - 24)) > 0) { return alWrap((idx - 24)) }; return 0 }(),
					rb,
					nil,
				)))))
}

// Compute tag-7 fixnum-proven mask for `(and-bm rd rn 0 2)`: for in-place `rd == rn`, expand live copies of `rn`
// before `rd` is overwritten and clear `rd`'s own bit.
func xavA64GcAndbmT7Mask(rd int64, rn int64, om XaiIntIntMap, expM int64) int64 {
	b := (func() any { if (rd == rn) { return expM }; return xavBit(rn) }() | alMapGetOr(om, rn, 0))
	if ((rd >= 0) && (rd < 31)) {
		return (b & (xavBit(rd) ^ -1))
	} else {
		return b
	}
}

// Drop or narrow `orr-m` entries affected by GPR write mask `wm` (narrowing `700..780` tag-test bitmasks when only
// a subset of tested registers is overwritten, and deleting when the tag/boolean register itself is written).
func xavA64GcOrrmKill(ks []any, om XaiIntIntMap, wm int64) XaiIntIntMap {
	if (ks == nil) {
		return om
	} else {
		k := alHead(ks)
		v := alGet(om, k)
		if (((k >= 700) && (k < 731)) || ((k >= 750) && (k < 781))) {
			r := func() any { if (k >= 750) { return alWrap((k - 750)) }; return alWrap((k - 700)) }()
			if (!((wm & xavBit(r)) == 0)) {
				return xavA64GcOrrmKill(alTail(ks), alDel(om, k), wm)
			} else if (!((wm & v) == 0)) {
				nv := (v & (wm ^ -1))
				return xavA64GcOrrmKill(
					alTail(ks),
					func() any { if (nv == 0) { return alDel(om, k) }; return alPut(om, k, nv) }(),
					wm,
				)
			} else {
				return xavA64GcOrrmKill(alTail(ks), om, wm)
			}
		} else {
			hit := func() any {
				if ((k >= 600) && (k < 631)) {
					return ((!((wm & xavBit(alWrap((k - 600)))) == 0)) ||
						((v >= 10) && (v <= 40) && (!((wm & xavBit(alWrap((v - 10)))) == 0))) ||
						((v >= 50) && (v <= 80) && (!((wm & xavBit(alWrap((v - 50)))) == 0))))
				} else if (k == 640) {
					return ((!((wm & xavBit(alShr(v, 5))) == 0)) || (!((wm & xavBit((v & 31))) == 0)))
				} else if ((k >= 512) && (k < 543)) {
					return (!((wm & xavBit(alWrap((k - 512)))) == 0))
				} else if ((k >= 800) && (k < 831)) {
					return (!((wm & xavBit(alWrap((k - 800)))) == 0))
				} else if ((k >= 256) && (k < 287)) {
					return ((!((wm & xavBit(alWrap((k - 256)))) == 0)) || (!((wm & xavBit(v)) == 0)))
				} else if ((k >= 64) && (k < 95)) {
					return (!((wm & xavBit(alWrap((k - 64)))) == 0))
				} else if ((k == 130) || (k == 132)) {
					return (!((wm & xavBit(v)) == 0))
				} else if ((k >= 0) && (k < 31)) {
					return ((!((wm & xavBit(k)) == 0)) || (!((wm & v) == 0)))
				} else {
					return nil
				}
			}()
			return xavA64GcOrrmKill(
				alTail(ks),
				func() any { if alTruthy(hit) { return alDel(om, k) }; return om }(),
				wm,
			)
		}
	}
}

// Intersect two `orr-m` maps at a CFG join: bitmask-intersect `700..780` tag-proof sets, exact-match all other keys.
func xavA64GcOmInter(ks []any, a XaiIntIntMap, b XaiIntIntMap, acc XaiIntIntMap) XaiIntIntMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if (!(alHas(b, k))) {
			return xavA64GcOmInter(alTail(ks), a, b, acc)
		} else {
			va := alGet(a, k)
			vb := alGet(b, k)
			if (((k >= 700) && (k < 731)) || ((k >= 750) && (k < 781))) {
				nv := (va & vb)
				return xavA64GcOmInter(
					alTail(ks),
					a,
					b,
					func() any { if (nv == 0) { return acc }; return alPut(acc, k, nv) }(),
				)
			} else if (va == vb) {
				return xavA64GcOmInter(alTail(ks), a, b, alPut(acc, k, va))
			} else {
				return xavA64GcOmInter(alTail(ks), a, b, acc)
			}
		}
	}
}

// Preserve callee-saved (`x19..x25`, mask `66584576`) `700..780` tag-proof entries across a call (ABI preserves
// `x19..x25`, and GC relocation preserves low 3 tag bits of `x19..x22`).
func xavA64GcOmCallKeep(ks []any, om XaiIntIntMap, acc XaiIntIntMap) XaiIntIntMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if (((k >= 719) && (k <= 725)) || ((k >= 769) && (k <= 775))) {
			nv := (alGet(om, k) & 66584576)
			return xavA64GcOmCallKeep(
				alTail(ks),
				om,
				func() any { if (nv == 0) { return acc }; return alPut(acc, k, nv) }(),
			)
		} else {
			return xavA64GcOmCallKeep(alTail(ks), om, acc)
		}
	}
}

// Record `cset rd eq/ne` tag-test boolean provenance in `om[750+rd]` (`eq`) or `om[700+rd]` (`ne`) when `st0` holds
// an active NZCV fixnum test (`cinv == -1`, `cfxm != 0`), clearing `rd`'s own bit from the proven register mask.
func xavA64GcCsetOm(st0 []any, s1 []any, rd int64, cc any) []any {
	cfxm := alAt(st0, 12)
	cinv := alAt(st0, 13)
	if ((cinv == -1) && (!(cfxm == 0)) && (rd >= 0) && (rd < 31) && stringp(cc)) {
		fm := (cfxm & (xavBit(rd) ^ -1))
		if (fm == 0) {
			return s1
		} else if (alEqual(cc, "eq") || alEqual(cc, "e")) {
			return alNarrow[[]any](alPut(s1, 15, alPut(alAt(s1, 15), alWrap((750 + rd)), fm)))
		} else if alEqual(cc, "ne") {
			return alNarrow[[]any](alPut(s1, 15, alPut(alAt(s1, 15), alWrap((700 + rd)), fm)))
		} else {
			return s1
		}
	} else {
		return s1
	}
}

// Upgrade a proven-tagged stack slot `[x29 + w]` (`sl[w] == 1`) to `3` (`pfix`) on a proven `(slot & 7) == 0` edge.
func xavA64GcRefineSlotPfix(st []any, w int64) []any {
	if ((w <= -16) && ((w & 7) == 0) && (alMapGetOr(alAt(st, 8), w, 2) == 1)) {
		return alNarrow[[]any](alPut(st, 8, alPut(alAt(st, 8), w, 3)))
	} else {
		return st
	}
}

// Refine an NZCV stack-slot tag-test (`om[850] == w`) to `pfix` on a matching `bcond` edge (`eq` taken / `ne` fallthrough).
func xavA64GcBcondSlotPfix(st []any, top AlSym, okP bool) []any {
	if (alEq(top, alSym("bcond")) && alTruthy(okP) && alHas(alAt(st, 15), 850)) {
		return xavA64GcRefineSlotPfix(st, alGet(alAt(st, 15), 850))
	} else {
		return st
	}
}

// Record GPR tag-test (`om[700+rd] = fm`) and stack-slot tag-test (`om[800+rd] = w` from `om[512+rn]`) after `and-bm rd rn 0 2`.
func xavA64GcAndbmSlotOm(s1 []any, om XaiIntIntMap, isT7 bool, rd int64, rn int64, fm int64) []any {
	if (!((rd >= 0) && (rd < 31))) {
		return s1
	} else {
		m0 := alAt(s1, 15)
		m1 := func() any { if (!(fm == 0)) { return alPut(m0, alWrap((700 + rd)), fm) }; return m0 }()
		sw := func() any { if (alTruthy(isT7) && (rn >= 0) && (rn < 31) && alHas(om, alWrap((512 + rn)))) { return alGet(om, alWrap((512 + rn))) }; return 0 }()
		m2 := func() any { if ((sw <= -16) && ((sw & 7) == 0)) { return alPut(m1, alWrap((800 + rd)), sw) }; return m1 }()
		if alEq(m2, m0) {
			return s1
		} else {
			return alNarrow[[]any](alPut(s1, 15, m2))
		}
	}
}

// Update NZCV stack-slot tag-test `om[850]` on a flag-setting instruction: bind `om[800+r]` on `cmp-i r 0`, else clear.
func xavA64GcCmpSlotOm(om XaiIntIntMap, op AlSym, r any, imm any) XaiIntIntMap {
	if (alEq(op, alSym("cmp-i")) &&
		alEqual(imm, 0) &&
		alTruthy(fixnump(r)) &&
		(r >= 0) &&
		(r < 31) &&
		alHas(om, alWrap((800 + r)))) {
		return alNarrow[XaiIntIntMap](alPut(om, 850, alGet(om, alWrap((800 + r)))))
	} else if alHas(om, 850) {
		return alNarrow[XaiIntIntMap](alDel(om, 850))
	} else {
		return om
	}
}

// True when `ins` at `imap[i]` is either an `ro` string load or a verified-AIR-L in-bounds tag-2 string payload read.
func xavA64SaStrPayLdP(op AlSym, ins []any, imap []any, i int64, spOff any, xlens XaiStrIntMap) bool {
	return ((alEq(op, alSym("ldr-rb")) ||
			alEq(op, alSym("ldr-rx")) ||
			alEq(op, alSym("ldr-rw")) ||
			alEq(op, alSym("ldr-rh"))) &&
		(alTruthy(xavA64RoSaLoadOkP(ins, spOff)) ||
			((alLen(xlens) > 0) &&
				alEqual(xavI4(ins), 0) &&
				alTruthy(xavA64SaBcStrReadP(imap, i, xavI2(ins), xavI3(ins), xavA64LoadWidth(op))))))
}

// True when `(ldr-r{b,h,w,x} d base didx 0)` at `imap[idx]` is a proven in-bounds read of a tag-2 string's UTF-8 payload
// (`base = rstr + 14` with `didx + w - 1 < [rstr + 6]`, or `base = rstr + 13` with `w == 8` and `didx + 6 < [rstr + 6]`).
func xavA64SaBcStrReadP(imap []any, idx int64, base int64, didx int64, w int64) bool {
	if ((idx < 3) || (base < 0) || (base >= 28) || (didx < 0) || (didx >= 30) || (base == didx)) {
		return nil
	} else {
		jb, rstr, off := xavA64BcsFindBase(
	imap,
	alWrap((idx - 1)),
	func() any { if (alWrap((idx - 80)) > 0) { return alWrap((idx - 80)) }; return 0 }(),
	base,
	w,
)
		if (jb < 1) {
			return nil
		} else {
			req := func() any { if (off == 13) { return 6 }; return alWrap((w - 1)) }()
			pv := alAt(imap, alWrap((jb - 1)))
			ssl := func() any {
				if (alEq(alHead(pv), alSym("ldur-x")) &&
					alEqual(xavI1(pv), rstr) &&
					alEqual(xavI2(pv), 29) &&
					alTruthy(fixnump(xavI3(pv))) &&
					(xavI3(pv) < 0)) {
					return xavI3(pv)
				} else {
					return 0
				}
			}()
			oreg := xavA64BcsOrigReg(imap, 0, func() any { if (40 < idx) { return 40 }; return idx }(), rstr, ssl)
			sp0a := func() any { if (ssl < 0) { return alPut(map[any]any{}, alWrap((1000 - ssl)), 1) }; return alPut(map[any]any{}, rstr, 1) }()
			sp0 := func() any { if (oreg >= 0) { return alPut(sp0a, oreg, 1) }; return sp0a }()
			lm := xavA64BcsScanLen(
				imap,
				0,
				func() any { if (100 < idx) { return 100 }; return idx }(),
				sp0,
				map[any]any{},
			)
			if (alLen(lm) == 0) {
				return nil
			} else {
				lim := func() any { if (alWrap((idx - 16)) > 0) { return alWrap((idx - 16)) }; return 0 }()
				rfix := xavA64BcsFixSrc(
					imap,
					alWrap((idx - 1)),
					func() any { if (alWrap((idx - 16)) > 0) { return alWrap((idx - 16)) }; return 0 }(),
					didx,
				)
				return xavA64BcsFindChk(imap, alWrap((idx - 1)), lim, didx, rfix, req, lm, nil, -1, true)
			}
		}
	}
}

// True when an `N=0` AArch64 logical bitmask immediate `(immr, imms)` clears all low 3 bits `(w & 7) == 0`.
func xavA64GcBm0FixP(immr int64, imms int64) bool {
	if ((immr < 0) || (immr > 63) || (imms < 0) || (imms > 59)) {
		return nil
	} else {
		es := func() any {
			if (imms < 32) {
				return 32
			} else if (imms < 48) {
				return 16
			} else if (imms < 56) {
				return 8
			} else {
				return 4
			}
		}()
		m := alWrap((es - 1))
		r := (immr & m)
		s := (imms & m)
		return ((r >= 1) && (r <= alWrap((es - 3))) && (s < r))
	}
}

// True when `(add-r rd r1 r2)` computes `v + 8*k` for verified all-fixnum quote vector `v` and bounds-checked byte offset `8*k`.
func xavA64GcFxvAddrP(om XaiIntIntMap, r1 int64, r2 int64) bool {
	return ((r1 >= 0) &&
		(r1 < 31) &&
		(r2 >= 0) &&
		(r2 < 31) &&
		(((alMapGetOr(om, alWrap((600 + r1)), 0) == 1) &&
				(alMapGetOr(om, alWrap((600 + r2)), 0) == alWrap((50 + r1)))) ||
			((alMapGetOr(om, alWrap((600 + r2)), 0) == 1) &&
				(alMapGetOr(om, alWrap((600 + r1)), 0) == alWrap((50 + r2))))))
}

// Update pending verified-fixvec bounds check `om[640]` on a flag-setting instruction (`cmp-r-lsl ridx rlen 3` sets `ridx*32+rv`; others clear).
func xavA64GcFxvFlagOm(ins []any, om XaiIntIntMap, pfix int64) XaiIntIntMap {
	om0 := func() any { if alHas(om, 640) { return alDel(om, 640) }; return om }()
	op := alHead(ins)
	if (alEq(op, alSym("cmp-r-lsl")) &&
		alEqual(xavI3(ins), 3) &&
		alTruthy(fixnump(xavI1(ins))) &&
		alTruthy(fixnump(xavI2(ins)))) {
		ri := xavI1(ins)
		rl := xavI2(ins)
		lv := func() any { if ((rl >= 0) && (rl < 31)) { return alMapGetOr(om0, alWrap((600 + rl)), 0) }; return 0 }()
		if ((lv >= 10) &&
			(lv <= 40) &&
			(ri >= 0) &&
			(ri < 31) &&
			(!(ri == alWrap((lv - 10)))) &&
			(!((pfix & xavBit(ri)) == 0))) {
			return alNarrow[XaiIntIntMap](alPut(om0, 640, (alWrap(alShl(ri, 5)) | alWrap((lv - 10)))))
		} else {
			return om0
		}
	} else {
		return om0
	}
}

// Refine `st` on `bcond cc` (`taken-p`: branch taken vs fallthrough) using pending `om[640]` (`ridx < len(rv)*8` unsigned).
func xavA64GcFxvBcond(st []any, cc string, takenP bool) []any {
	om := alAt(st, 15)
	if (!(alHas(om, 640))) {
		return st
	} else {
		p := alGet(om, 640)
		ri := alShr(p, 5)
		rv := (p & 31)
		om0 := alDel(om, 640)
		ok := func() any { if alTruthy(takenP) { return (alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) }; return (alEqual(cc, "cs") || alEqual(cc, "hs") || alEqual(cc, "ae")) }()
		return alNarrow[[]any](alPut(st, 15, func() any { if (alTruthy(ok) && (alMapGetOr(om0, alWrap((600 + rv)), 0) == 1)) { return alPut(om0, alWrap((600 + ri)), alWrap((50 + rv))) }; return om0 }()))
	}
}

// Evaluate AArch64 condition code `cc` against 4-bit NZCV flags (`N=8, Z=4, C=2, V=1`): 1=true, 0=false, -1=unknown.
func xavA64NzcvCcEval(cc string, nzcv int64) int64 {
	n := (!((nzcv & 8) == 0))
	z := (!((nzcv & 4) == 0))
	c := (!((nzcv & 2) == 0))
	v := (!((nzcv & 1) == 0))
	nv := alEq(n, v)
	if (alEqual(cc, "eq") || alEqual(cc, "e")) {
		if alTruthy(z) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(cc, "ne") {
		if alTruthy(z) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(cc, "cs") || alEqual(cc, "hs") || alEqual(cc, "ae")) {
		if alTruthy(c) {
			return 1
		} else {
			return 0
		}
	} else if (alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) {
		if alTruthy(c) {
			return 0
		} else {
			return 1
		}
	} else if alEqual(cc, "mi") {
		if alTruthy(n) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(cc, "pl") {
		if alTruthy(n) {
			return 0
		} else {
			return 1
		}
	} else if alEqual(cc, "vs") {
		if alTruthy(v) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(cc, "vc") {
		if alTruthy(v) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(cc, "hi") || alEqual(cc, "a")) {
		if (alTruthy(c) && (!alTruthy(z))) {
			return 1
		} else {
			return 0
		}
	} else if (alEqual(cc, "ls") || alEqual(cc, "be")) {
		if ((!alTruthy(c)) || alTruthy(z)) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(cc, "ge") {
		if alTruthy(nv) {
			return 1
		} else {
			return 0
		}
	} else if (alEqual(cc, "lt") || alEqual(cc, "l")) {
		if alTruthy(nv) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(cc, "gt") || alEqual(cc, "g")) {
		if ((!alTruthy(z)) && alTruthy(nv)) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(cc, "le") {
		if (alTruthy(z) || (!alTruthy(nv))) {
			return 1
		} else {
			return 0
		}
	} else {
		return -1
	}
}

