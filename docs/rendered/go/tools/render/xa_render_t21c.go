// [Alien pure view (go) | 59 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alValues(xs ...any) []any { return xs }
func alVecMaxLen[T any](v []T) int {
	switch any(v).(type) {
	case []uint8:
		return 268435456
	case []int32, []float32:
		return 134217724
	default:
		return 33554432
	}
}
func alVecAppend[T any](a, b []T) []T {
	if len(a)+len(b) > alVecMaxLen(a) {
		panic("vector size limit exceeded")
	}
	out := make([]T, len(a)+len(b))
	copy(out, a)
	copy(out[len(a):], b)
	return out
}
func alVecPush[T any](v []T, x T) []T {
	if len(v) >= 33554432 {
		panic("vector size limit exceeded")
	}
	out := make([]T, len(v)+1)
	copy(out, v)
	out[len(v)] = x
	return out
}
func alVecPushI32(v []int32, x int64) []int32 {
	if x < -2147483648 || x > 2147483647 {
		panic("i32 out of range")
	}
	if len(v) >= 134217724 {
		panic("vector size limit exceeded")
	}
	out := make([]int32, len(v)+1)
	copy(out, v)
	out[len(v)] = int32(x)
	return out
}
func alVecPushU8(v []uint8, x int64) []uint8 {
	if x < 0 || x > 255 {
		panic("u8 out of range")
	}
	if len(v) >= 268435456 {
		panic("vector size limit exceeded")
	}
	out := make([]uint8, len(v)+1)
	copy(out, v)
	out[len(v)] = uint8(x)
	return out
}
func alVecPushF32(v []float32, x float64) []float32 {
	if len(v) >= 134217724 {
		panic("vector size limit exceeded")
	}
	out := make([]float32, len(v)+1)
	copy(out, v)
	out[len(v)] = float32(x)
	return out
}
func alVecSub[T any](v []T, lo, hi int64) []T {
	if lo < 0 || hi < lo || hi > int64(len(v)) {
		panic("Index out of bounds")
	}
	out := make([]T, hi-lo)
	copy(out, v[lo:hi])
	return out
}
func alVecTake[T any](v []T, k int64) []T { return alVecSub(v, 0, k) }
func alVecDrop[T any](v []T, k int64) []T { return alVecSub(v, k, int64(len(v))) }
func alVecTail[T any](v []T) []T { return alVecSub(v, 1, int64(len(v))) }

// Recognize an exact non-negative surface length integer literal in 0..1048576.
// local
func xarT21LenLitP(x any) bool {
	return (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= 1048576))
}

// Recognize a linear length arithmetic operator head (`+`, `-`, or `*`).
// local
func xarT21LenOpP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		(!(alEq(x, true))) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(x))
			return (alEqual(s, "+") || alEqual(s, "-") || alEqual(s, "*"))
		}()))
}

// Syntactic shape check for a compound length slot (`(+ ...)`, `(- ...)`, or `(* ...)`), used during header pre-scan.
func xarT21LenShapeP(x any) bool {
	return (pairp(x) &&
		alTruthy(xarProperListP(x)) &&
		alTruthy(xarT21LenOpP(alHead(x))) &&
		pairp(alTail(x)) &&
		pairp(alTail(alTail(x))))
}

// Collect every symbol inside a compound length expression into the length-parameter set `lens`.
func xarT21CollectLenVars(x any, lens any) any {
	return xarT21CollectLenVarsLoop([]any{x}, lens, 64)
}

// Explicit-stack walk recording every variable symbol occurring inside a compound length slot into `lens`.
// local
func xarT21CollectLenVarsLoop(stk any, lens any, fuel int64) any {
	if ((stk == nil) || (fuel <= 0)) {
		return lens
	} else {
		cur := alHead(stk)
		rem := alTail(stk)
		if (symbolp(cur) && (!(cur == nil)) && (!(alEq(cur, true)))) {
			return xarT21CollectLenVarsLoop(rem, alPut(lens, stringDowncase(alStr(cur)), true), alWrap((fuel - 1)))
		} else if (pairp(cur) && alTruthy(xarProperListP(cur)) && alTruthy(xarT21LenOpP(alHead(cur)))) {
			return xarT21CollectLenVarsLoop(xarPushListRev(alTail(cur), rem), lens, alWrap((fuel - 1)))
		} else {
			return xarT21CollectLenVarsLoop(rem, lens, alWrap((fuel - 1)))
		}
	}
}

// Validate a list of operands of a `(+ ...)` compound length expression within depth/node budgets.
// local
func xarT21LenArgsOkP(xs any, stbl any, tpset any, depth int64, budget int64) struct{ Head bool; Tail int64 } {
	if (xs == nil) {
		return struct{ Head bool; Tail int64 }{Head: true, Tail: budget}
	} else {
		r := xarT21LenNodeOkP(alHead(xs), stbl, tpset, depth, budget)
		if (alHead(r) == nil) {
			return r
		} else {
			return xarT21LenArgsOkP(alTail(xs), stbl, tpset, depth, alTail(r))
		}
	}
}

// Validate one length AST node against Section 4.1 grammar (`n`, `N`, `(+ ...)`, `(- l1 l2)`, `(* k l)` / `(* l k)`).
// local
func xarT21LenNodeOkP(x any, stbl any, tpset any, depth int64, budget int64) struct{ Head bool; Tail int64 } {
	b1 := alWrap((budget - 1))
	if ((depth > 8) || (b1 < 0)) {
		return struct{ Head bool; Tail int64 }{Head: nil, Tail: b1}
	} else if alTruthy(xarT21LenLitP(x)) {
		return struct{ Head bool; Tail int64 }{Head: true, Tail: b1}
	} else if alTruthy(xarT12LenVarP(x, stbl, tpset)) {
		return struct{ Head bool; Tail int64 }{Head: true, Tail: b1}
	} else if (pairp(x) && alTruthy(xarProperListP(x)) && alTruthy(xarT21LenOpP(alHead(x)))) {
		op := stringDowncase(alStr(alHead(x)))
		args := alTail(x)
		n := xarProperListLen(args)
		d1 := alWrap((depth + 1))
		if (alEqual(op, "+") && (n >= 2) && (n <= 8)) {
			return xarT21LenArgsOkP(args, stbl, tpset, d1, b1)
		} else if (alEqual(op, "-") && (n == 2)) {
			return xarT21LenArgsOkP(args, stbl, tpset, d1, b1)
		} else if (alEqual(op, "*") && (n == 2)) {
			a := alHead(args)
			b := alHead(alTail(args))
			if alTruthy(xarT21LenLitP(a)) {
				return xarT21LenNodeOkP(b, stbl, tpset, d1, alWrap((b1 - 1)))
			} else if alTruthy(xarT21LenLitP(b)) {
				return xarT21LenNodeOkP(a, stbl, tpset, d1, alWrap((b1 - 1)))
			} else {
				return struct{ Head bool; Tail int64 }{Head: nil, Tail: b1}
			}
		} else {
			return struct{ Head bool; Tail int64 }{Head: nil, Tail: b1}
		}
	} else {
		return struct{ Head bool; Tail int64 }{Head: nil, Tail: b1}
	}
}

// Return true when `x` is a compound linear length expression (`+`/`-`/`*`) valid under `stbl`/`tpset`.
func xarT21CompoundLenP(x any, stbl any, tpset any) bool {
	return (alTruthy(xarT21LenShapeP(x)) && alTruthy(alHead(xarT21LenNodeOkP(x, stbl, tpset, 0, 32))))
}

// Print a compound length expression in lowercase canonical S-exp form (`(+ m n)`) for `xar-t12-len-ident`.
func xarT21LenRawStr(x any) string {
	if alTruthy(xarT21LenLitP(x)) {
		return alStr(x)
	} else if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		return stringDowncase(alStr(x))
	} else if (pairp(x) && alTruthy(xarProperListP(x))) {
		return alCat("(", stringDowncase(alStr(alHead(x))), " ", stringJoin(xarMapList(alTail(x), xarT21LenRawStr), " "), ")")
	} else {
		return ""
	}
}

// Check whether byte `b` is an ASCII identifier character inside a printed compound length string.
// local
func xarT21IdentByteP(b int64) bool {
	return (((b >= 97) && (b <= 122)) ||
		((b >= 65) && (b <= 90)) ||
		((b >= 48) && (b <= 57)) ||
		(b == 95) ||
		(b == 45))
}

// Advance past one identifier token inside a printed compound length string.
// local
func xarT21ScanIdentEnd(s string, i int64, n int64) int64 {
	if ((i < n) && alTruthy(xarT21IdentByteP(alAt(s, i)))) {
		return xarT21ScanIdentEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Pascal-case every variable identifier token inside a printed compound length string `(+ m n)` -> `(+ M N)`.
// local
func xarT21LenIdentLoop(s string, i int64, n int64, kw any, acc []string) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		b := alAt(s, i)
		if (((b >= 97) && (b <= 122)) || ((b >= 65) && (b <= 90)) || (b == 95)) {
			j := xarT21ScanIdentEnd(s, i, n)
			tok := alSub(s, i, j)
			return xarT21LenIdentLoop(s, j, n, kw, alCons(xarPascalIdent(tok, kw), acc))
		} else {
			return xarT21LenIdentLoop(s, alWrap((i + 1)), n, kw, alCons(alSub(s, i, alWrap((i + 1))), acc))
		}
	}
}

// Format a symbolic or compound length string for target provenance comments, keeping compound structure intact.
func xarT21LenIdent(s string, kw any) string {
	if ((alLen(s) > 0) && (alAt(s, 0) == 40)) {
		return xarT21LenIdentLoop(s, 0, alLen(s), kw, nil)
	} else if (alLen(s) == 0) {
		return s
	} else {
		return xarPascalIdent(s, kw)
	}
}

// Recognize the six Pillar C vector builtins and return their fixed arity, or -1 for any other head.
// local
func xarT21VecopArity(hn string) int64 {
	if (alEqual(hn, "vec-append") ||
		alEqual(hn, "vec-push") ||
		alEqual(hn, "vec-take") ||
		alEqual(hn, "vec-drop")) {
		return 2
	} else if alEqual(hn, "vec-sub") {
		return 3
	} else if alEqual(hn, "vec-tail") {
		return 1
	} else {
		return -1
	}
}

// Fast O(N) scan checking whether `forms` mentions any of the six Pillar C vector builtins outside quotes.
// local
func xarT21FormsHasVecopP(stk any) bool {
	if (stk == nil) {
		return nil
	} else {
		cur := alHead(stk)
		rem := alTail(stk)
		if (symbolp(cur) && (!(cur == nil)) && (!(alEq(cur, true)))) {
			if (xarT21VecopArity(stringDowncase(alStr(cur))) > 0) {
				return true
			} else {
				return xarT21FormsHasVecopP(rem)
			}
		} else if pairp(cur) {
			if (symbolp(alHead(cur)) &&
				(!(alHead(cur) == nil)) &&
				(alEqual(stringDowncase(alStr(alHead(cur))), "quote") ||
					alEqual(stringDowncase(alStr(alHead(cur))), "quasiquote"))) {
				return xarT21FormsHasVecopP(rem)
			} else {
				return xarT21FormsHasVecopP(alCons(alHead(cur), alCons(alTail(cur), rem)))
			}
		} else {
			return xarT21FormsHasVecopP(rem)
		}
	}
}

// Qualify a lowercased declaration name with the enclosing module scope when inside a `(module ...)` body.
// local
func xarT21ScopeKey(scope string, nm string) string {
	if alEqual(scope, "") {
		return nm
	} else {
		return alCat(scope, "/", nm)
	}
}

// Look up an indexed key (`"alias/"`, `"ret/"`, `"def/"`) in current module scope first, then top level.
// local
func xarT21IdxGet(idx any, pfx string, nm string, scope string) any {
	hit := func() any { if (alEqual(scope, "") || (bytesFindByte(nm, 0, 47) >= 0)) { return nil }; return alGet(idx, alCat(pfx, scope, "/", nm)) }()
	if (!(hit == nil)) {
		return hit
	} else {
		return alGet(idx, alCat(pfx, nm))
	}
}

// Register struct field accessors (`<skey>-<field> -> fty`) in `idx` for family inference on field reads.
// local
func xarT21IndexStructFields(fields any, skey string, idx any) any {
	if (!pairp(fields)) {
		return idx
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		fl := stringDowncase(alStr(fsym))
		i1 := func() any { if alTruthy(hasTy) { return alPut(idx, alCat("ret/", skey, "-", fl), ty) }; return idx }()
		return xarT21IndexStructFields(alTail(fields), skey, i1)
	}
}

// Index top-level and module declarations (`type` aliases, `def` return types & shadow defs, `struct` fields, `trait` methods).
// local
func xarT21BuildIdx(forms any, scope string, idx any) any {
	if (!pairp(forms)) {
		return idx
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
			return xarT21BuildIdx(rem, scope, idx)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			flen := xarProperListLen(f)
			if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				return xarT21BuildIdx(
					rem,
					scope,
					xarT21BuildIdx(alTail(alTail(f)), stringDowncase(alStr(alHead(alTail(f)))), idx),
				)
			} else if (alEqual(hn, "type") && (flen == 3)) {
				_, traw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				return xarT21BuildIdx(
					rem,
					scope,
					alPut(idx, alCat("alias/", xarT21ScopeKey(scope, stringDowncase(traw))), nth(2, f)),
				)
			} else if ((flen >= 3) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "defun-local")) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				hasRet, rawRet, _, _, _, _, _, _ := xarSplitDefunPartsEv(alTail(alTail(alTail(f))), nil)
				fk := xarT21ScopeKey(scope, stringDowncase(fraw))
				i1 := alPut(idx, alCat("def/", fk), true)
				i2 := func() any { if alTruthy(hasRet) { return alPut(i1, alCat("ret/", fk), rawRet) }; return i1 }()
				return xarT21BuildIdx(rem, scope, i2)
			} else if ((alEqual(hn, "struct") || alEqual(hn, "defstruct")) &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, sraw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				sk := xarT21ScopeKey(scope, stringDowncase(sraw))
				return xarT21BuildIdx(rem, scope, xarT21IndexStructFields(alTail(alTail(f)), sk, idx))
			} else if alTruthy(xarImplFormP(f)) {
				return xarT21BuildIdx(rem, scope, xarT21BuildIdx(xarImplMembers(f), scope, idx))
			} else {
				return xarT21BuildIdx(rem, scope, idx)
			}
		}
	}
}

// Strip a leading `!` or `&` qualifier sigil from a lowercased type name.
// local
func xarT21StripSigil(s string) string {
	if ((alLen(s) > 1) && ((alAt(s, 0) == 33) || (alAt(s, 0) == 38))) {
		return alSub(s, 1, alLen(s))
	} else {
		return s
	}
}

// Map a bare lowercased type head (after stripping `!`/`&`) to one of the six vector family names, or nil.
// local
func xarT21HeadToFamily(nm string) any {
	if (alEqual(nm, "vec") || alEqual(nm, "vector")) {
		return "vec"
	} else if (alEqual(nm, "i64-vec") ||
		alEqual(nm, "f64-vec") ||
		alEqual(nm, "f32-vec") ||
		alEqual(nm, "i32-vec") ||
		alEqual(nm, "u8-vec")) {
		return nm
	} else {
		return nil
	}
}

// Resolve a raw Alien type expression (following aliases and unwrapping refinements) to one of the six vector families, or nil.
// local
func xarT21TypeFamily(ty any, idx any, scope string, depth int64) any {
	if ((ty == nil) || (depth >= 8)) {
		return nil
	} else if (symbolp(ty) && (!(alEq(ty, true)))) {
		low := xarT21StripSigil(stringDowncase(alStr(ty)))
		fam := xarT21HeadToFamily(low)
		if (!(fam == nil)) {
			return fam
		} else {
			al := xarT21IdxGet(idx, "alias/", low, scope)
			if (!(al == nil)) {
				return xarT21TypeFamily(al, idx, scope, alWrap((depth + 1)))
			} else {
				return nil
			}
		}
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		low := xarT21StripSigil(stringDowncase(alStr(alHead(ty))))
		fam := xarT21HeadToFamily(low)
		if (!(fam == nil)) {
			return fam
		} else {
			al := xarT21IdxGet(idx, "alias/", low, scope)
			if (!(al == nil)) {
				return xarT21TypeFamily(al, idx, scope, alWrap((depth + 1)))
			} else if (pairp(alTail(ty)) &&
				pairp(alTail(alTail(ty))) &&
				symbolp(alHead(alTail(ty))) &&
				pairp(alHead(alTail(alTail(ty))))) {
				return xarT21TypeFamily(alHead(ty), idx, scope, alWrap((depth + 1)))
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Human-readable label for a non-vector or unknown operand type in fail-closed diagnostics.
// local
func xarT21NonvecLabel(ty any, idx any, scope string, depth int64) string {
	if ((ty == nil) || (depth >= 8)) {
		return "unknown"
	} else if (symbolp(ty) && (!(alEq(ty, true)))) {
		low := stringDowncase(alStr(ty))
		if (alEqual(low, "any") || alEqual(low, "val")) {
			return "unknown"
		} else {
			al := xarT21IdxGet(idx, "alias/", xarT21StripSigil(low), scope)
			if (!(al == nil)) {
				return xarT21NonvecLabel(al, idx, scope, alWrap((depth + 1)))
			} else {
				return low
			}
		}
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return stringDowncase(alStr(alHead(ty)))
	} else {
		return "unknown"
	}
}

// Infer the vector family produced by a built-in vector constructor or vector-preserving builtin head, or nil.
// local
func xarT21BuiltinRetTy(hn string) any {
	if (alEqual(hn, "vec") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "vec-make") ||
		alEqual(hn, "vec-set") ||
		alEqual(hn, "list->vec") ||
		alEqual(hn, "list-to-vec")) {
		return alSym("vec")
	} else if (alEqual(hn, "i64-vec-make") || alEqual(hn, "i64-vec-from-list") || alEqual(hn, "i64-vec-set")) {
		return alSym("i64-vec")
	} else if (alEqual(hn, "f64-vec-make") ||
		alEqual(hn, "f64-vec-from-list") ||
		alEqual(hn, "f64-vec-set") ||
		alEqual(hn, "f64-vec-add") ||
		alEqual(hn, "f64-vec-mul") ||
		alEqual(hn, "f64-vec-scale") ||
		alEqual(hn, "f64-vec-axpy")) {
		return alSym("f64-vec")
	} else if (alEqual(hn, "f32-vec-make") ||
		alEqual(hn, "f32-vec-from-list") ||
		alEqual(hn, "f32-vec-set") ||
		alEqual(hn, "f32-vec-add") ||
		alEqual(hn, "f32-vec-scale")) {
		return alSym("f32-vec")
	} else if (alEqual(hn, "i32-vec-make") ||
		alEqual(hn, "i32-vec-from-list") ||
		alEqual(hn, "i32-vec-set") ||
		alEqual(hn, "i32-vec-add")) {
		return alSym("i32-vec")
	} else if (alEqual(hn, "u8-vec-make") || alEqual(hn, "u8-vec-from-list") || alEqual(hn, "u8-vec-set")) {
		return alSym("u8-vec")
	} else {
		return nil
	}
}

// Bind a list of `bind`/`mv-let` variables (possibly typed) into `vmap`.
// local
func xarT21BindVars(vs any, vmap any) any {
	if (!pairp(vs)) {
		return vmap
	} else {
		sym, ht, ty := xarSplitLetLhs(alHead(vs))
		return xarT21BindVars(
			alTail(vs),
			alPut(vmap, stringDowncase(alStr(sym)), func() any { if alTruthy(ht) { return ty }; return nil }()),
		)
	}
}

// Clear pattern-bound symbols from `vmap` (setting them to nil so they shadow outer names cleanly).
// local
func xarT21ShadowPat(pat any, vmap any) any {
	if (symbolp(pat) && (!(pat == nil)) && (!(alEq(pat, true)))) {
		s := stringDowncase(alStr(pat))
		if (alEqual(s, "_") || alEqual(s, "else") || (alAt(s, 0) == 58)) {
			return vmap
		} else {
			return alPut(vmap, s, nil)
		}
	} else if pairp(pat) {
		if (symbolp(alHead(pat)) &&
			(!(alHead(pat) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(pat))), "quote")) {
			return vmap
		} else {
			return xarT21ShadowPatList(alTail(pat), vmap)
		}
	} else {
		return vmap
	}
}

// Shadow every pattern variable across a sub-pattern list.
// local
func xarT21ShadowPatList(ps any, vmap any) any {
	if (!pairp(ps)) {
		return vmap
	} else {
		return xarT21ShadowPatList(alTail(ps), xarT21ShadowPat(alHead(ps), vmap))
	}
}

// Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
// local
func xarT21WalkExprs(xs any, vmap any, idx any, scope string, lang string, accE any, accT any) (any, any) {
	if (!pairp(xs)) {
		return reverse(accE), reverse(accT)
	} else {
		e, ty := xarT21WalkExpr(alHead(xs), vmap, idx, scope, lang)
		return xarT21WalkExprs(alTail(xs), vmap, idx, scope, lang, alCons(e, accE), alCons(ty, accT))
	}
}

// Walk `let` / `let*` / `par-let` bindings, propagating declared or inferred RHS types into `inner`.
// local
func xarT21WalkLet(bs any, outer any, inner any, star bool, idx any, scope string, lang string, acc any) (any, any) {
	if (!pairp(bs)) {
		return reverse(acc), inner
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xarT21WalkLet(alTail(bs), outer, inner, star, idx, scope, lang, alCons(b, acc))
		} else {
			sym, ht, dty := xarSplitLetLhs(alHead(b))
			e, ity := xarT21WalkExpr(
	alHead(alTail(b)),
	func() any { if alTruthy(star) { return inner }; return outer }(),
	idx,
	scope,
	lang,
)
			ty := func() any { if alTruthy(ht) { return dty }; return ity }()
			return xarT21WalkLet(
				alTail(bs),
				outer,
				alPut(inner, stringDowncase(alStr(sym)), ty),
				star,
				idx,
				scope,
				lang,
				alCons(alCons(alHead(b), alCons(e, alTail(alTail(b)))), acc),
			)
		}
	}
}

// Walk `cond`, `case`, or `match` clauses, respecting pattern binder shadowing in `match`.
// local
func xarT21WalkClauses(cls any, mode string, vmap any, idx any, scope string, lang string, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		c := alHead(cls)
		if (!pairp(c)) {
			return xarT21WalkClauses(alTail(cls), mode, vmap, idx, scope, lang, alCons(c, acc))
		} else {
			vm1 := func() any { if alEqual(mode, "match") { return xarT21ShadowPat(alHead(c), vmap) }; return vmap }()
			hd, _ := func() any { if alEqual(mode, "cond") { return xarT21WalkExpr(alHead(c), vmap, idx, scope, lang) }; return alValues(alHead(c), nil) }()
			bs, _ := xarT21WalkExprs(alTail(c), vm1, idx, scope, lang, nil, nil)
			return xarT21WalkClauses(alTail(cls), mode, vmap, idx, scope, lang, alCons(alCons(hd, bs), acc))
		}
	}
}

// Unwrap a nullable `(? T)` type when passing through `__xar_t18_nonnil`.
// local
func xarT21UnwrapOpt(ty any) any {
	if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "?") &&
		pairp(alTail(ty))) {
		return alHead(alTail(ty))
	} else {
		return ty
	}
}

// Lower an unshadowed Pillar C vector builtin call into `(__xar_t21_vecop op fam args...)`, failing closed when unknown or mismatched.
// local
func xarT21LowerVecop(hn string, es any, ts any, idx any, scope string, lang string) any {
	want := xarT21VecopArity(hn)
	got := xarProperListLen(es)
	if (!(got == want)) {
		panic(alCat("render: ", hn, " arity mismatch is not supported in ", lang))
	} else {
		t0 := func() any { if pairp(ts) { return alHead(ts) }; return nil }()
		fam0 := xarT21TypeFamily(t0, idx, scope, 0)
		if (fam0 == nil) {
			panic(alCat("render: ", hn, " on ", xarT21NonvecLabel(t0, idx, scope, 0), " is not supported in ", lang))
		} else if alEqual(hn, "vec-append") {
			t1 := alHead(alTail(ts))
			fam1 := xarT21TypeFamily(t1, idx, scope, 0)
			if (fam1 == nil) {
				panic(alCat("render: vec-append on ", xarT21NonvecLabel(t1, idx, scope, 0), " is not supported in ", lang))
			} else if (!(alEqual(fam0, fam1))) {
				panic(alCat("render: vec-append on ", fam0, " and ", fam1, " is not supported in ", lang))
			} else {
				return alValues(alCons(alSym("__xar_t21_vecop"), alCons(hn, alCons(fam0, es))), t0)
			}
		} else {
			return alValues(alCons(alSym("__xar_t21_vecop"), alCons(hn, alCons(fam0, es))), t0)
		}
	}
}

// Walk one expression for Pillar C vector builtins, preserving all metadata slots of T15/T18/T18B markers.
// local
func xarT21WalkExpr(x any, vmap any, idx any, scope string, lang string) any {
	if (x == nil) {
		return alValues(nil, nil)
	} else if alEq(x, true) {
		return alValues(true, alSym("bool"))
	} else if numberp(x) {
		return alValues(x, func() any { if f64p(x) { return alSym("f64") }; return alSym("i64") }())
	} else if stringp(x) {
		return alValues(x, alSym("str"))
	} else if symbolp(x) {
		return alValues(x, alGet(vmap, stringDowncase(alStr(x))))
	} else if (!(pairp(x) && alTruthy(xarProperListP(x)) && symbolp(alHead(x)) && (!(alHead(x) == nil)))) {
		if pairp(x) {
			es, _ := xarT21WalkExprs(x, vmap, idx, scope, lang, nil, nil)
			return alValues(es, nil)
		} else {
			return alValues(x, nil)
		}
	} else {
		hd := alHead(x)
		hn := stringDowncase(alStr(alHead(x)))
		if (alEqual(hn, "quote") || alEqual(hn, "quasiquote")) {
			return alValues(x, nil)
		} else if (alEqual(hn, "->>") &&
			(!(alHas(vmap, "->>"))) &&
			alTruthy(xarT21FormsHasVecopP([]any{alTail(x)}))) {
			return xarT21WalkExpr(xarDesugarThread(alTail(x), nil), vmap, idx, scope, lang)
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(alTail(x))) {
			bs, vm2 := xarT21WalkLet(alHead(alTail(x)), vmap, vmap, alEqual(hn, "let*"), idx, scope, lang, nil)
			es, ts := xarT21WalkExprs(alTail(alTail(x)), vm2, idx, scope, lang, nil, nil)
			return alValues(alCons(hd, alCons(bs, es)), func() any { if (ts == nil) { return nil }; return alHead(reverse(ts)) }())
		} else if ((alEqual(hn, "bind") || alEqual(hn, "mv-let")) && pairp(alTail(x)) && pairp(alTail(alTail(x)))) {
			rhs, _ := xarT21WalkExpr(nth(2, x), vmap, idx, scope, lang)
			vm2 := xarT21BindVars(alHead(alTail(x)), vmap)
			es, ts := xarT21WalkExprs(alTail(alTail(alTail(x))), vm2, idx, scope, lang, nil, nil)
			return alValues(alCons(hd, alCons(alHead(alTail(x)), alCons(rhs, es))), func() any { if (ts == nil) { return nil }; return alHead(reverse(ts)) }())
		} else if (alEqual(hn, "lambda") && pairp(alTail(x))) {
			vm2 := xarT18bBindParams(alHead(alTail(x)), vmap)
			es, _ := xarT21WalkExprs(alTail(alTail(x)), vm2, idx, scope, lang, nil, nil)
			return alValues(alCons(hd, alCons(alHead(alTail(x)), es)), nil)
		} else if (alEqual(hn, "if") && (xarProperListLen(x) >= 3)) {
			es, ts := xarT21WalkExprs(alTail(x), vmap, idx, scope, lang, nil, nil)
			ft := func() any { if pairp(alTail(ts)) { return xarT21TypeFamily(alHead(alTail(ts)), idx, scope, 0) }; return nil }()
			fe := func() any { if pairp(alTail(alTail(ts))) { return xarT21TypeFamily(nth(2, ts), idx, scope, 0) }; return nil }()
			rt := func() any { if ((!(ft == nil)) && alEqual(ft, fe)) { return alHead(alTail(ts)) }; return nil }()
			return alValues(alCons(hd, es), rt)
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
			es, ts := xarT21WalkExprs(alTail(x), vmap, idx, scope, lang, nil, nil)
			return alValues(alCons(hd, es), func() any { if (ts == nil) { return nil }; return alHead(reverse(ts)) }())
		} else if alEqual(hn, "cond") {
			return alValues(alCons(hd, xarT21WalkClauses(alTail(x), "cond", vmap, idx, scope, lang, nil)), nil)
		} else if ((alEqual(hn, "case") || alEqual(hn, "match")) && pairp(alTail(x))) {
			sc, _ := xarT21WalkExpr(alHead(alTail(x)), vmap, idx, scope, lang)
			return alValues(alCons(hd, alCons(sc, xarT21WalkClauses(alTail(alTail(x)), hn, vmap, idx, scope, lang, nil))), nil)
		} else if (alEqual(hn, "__xar_t18_nonnil") && pairp(alTail(x))) {
			e2, t2 := xarT21WalkExpr(alHead(alTail(x)), vmap, idx, scope, lang)
			return alValues([]any{hd, e2}, xarT21UnwrapOpt(t2))
		} else if (alEqual(hn, "__xar_t18_as") && pairp(alTail(x)) && pairp(alTail(alTail(x)))) {
			e2, _ := xarT21WalkExpr(nth(2, x), vmap, idx, scope, lang)
			return alValues([]any{hd, alHead(alTail(x)), e2}, alHead(alTail(x)))
		} else if (alEqual(hn, "__xar_t18b_dyn_pack") ||
			alEqual(hn, "__xar_t18b_dyn_call") ||
			alEqual(hn, "__xar_t15_call") ||
			alEqual(hn, "__xar_t15_generic") ||
			alEqual(hn, "__xar_t18_kind") ||
			alEqual(hn, "__xar_t18_nominal")) {
			if pairp(alTail(x)) {
				es, _ := xarT21WalkExprs(alTail(alTail(x)), vmap, idx, scope, lang, nil, nil)
				return alValues(alCons(hd, alCons(alHead(alTail(x)), es)), nil)
			} else {
				return alValues(x, nil)
			}
		} else if (alEqual(hn, "__xar_t18_field") && (xarProperListLen(x) == 4)) {
			e2, _ := xarT21WalkExpr(nth(2, x), vmap, idx, scope, lang)
			return alValues([]any{hd, alHead(alTail(x)), e2, nth(3, x)}, nil)
		} else {
			es, ts := xarT21WalkExprs(alTail(x), vmap, idx, scope, lang, nil, nil)
			isVecop := ((xarT21VecopArity(hn) > 0) &&
				(!(alHas(vmap, hn))) &&
				(xarT21IdxGet(idx, "def/", hn, scope) == nil))
			if alTruthy(isVecop) {
				return xarT21LowerVecop(hn, es, ts, idx, scope, lang)
			} else {
				bty := func() any { if alHas(vmap, hn) { return nil }; return xarT21BuiltinRetTy(hn) }()
				return alValues(alCons(hd, es), func() any {
					if (!(bty == nil)) {
						return bty
					} else if alHas(vmap, hn) {
						return nil
					} else {
						return xarT21IdxGet(idx, "ret/", hn, scope)
					}
				}())
			}
		}
	}
}

// Split a `def` tail past optional `-> ret`, `!caps`, and `requires`/`ensures`/`decreases` clauses into `(values pre body)`.
// local
func xarT21SplitDefPrefix(rest any, acc any) any {
	if (!pairp(rest)) {
		return alValues(reverse(acc), nil)
	} else if (symbolp(alHead(rest)) &&
		alEq(alHead(rest), alSym("->")) &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest)))) {
		return xarT21SplitDefPrefix(
			alTail(alTail(rest)),
			alCons(alHead(alTail(rest)), alCons(alHead(rest), acc)),
		)
	} else if (pairp(alTail(rest)) &&
		((symbolp(alHead(rest)) &&
				(!(alHead(rest) == nil)) &&
				(alLen(alStr(alHead(rest))) > 1) &&
				(alAt(alStr(alHead(rest)), 0) == 33)) ||
			(pairp(alHead(rest)) &&
				symbolp(alHead(alHead(rest))) &&
				(!(alHead(alHead(rest)) == nil)) &&
				(alLen(alStr(alHead(alHead(rest)))) > 1) &&
				(alAt(alStr(alHead(alHead(rest))), 0) == 33)))) {
		return xarT21SplitDefPrefix(alTail(rest), alCons(alHead(rest), acc))
	} else if (pairp(alTail(rest)) &&
		pairp(alHead(rest)) &&
		symbolp(alHead(alHead(rest))) &&
		(!(alHead(alHead(rest)) == nil)) &&
		alTruthy(func() any {
			ch := stringDowncase(alStr(alHead(alHead(rest))))
			return (alEqual(ch, "requires") || alEqual(ch, "ensures") || alEqual(ch, "decreases"))
		}())) {
		return xarT21SplitDefPrefix(alTail(rest), alCons(alHead(rest), acc))
	} else {
		return alValues(reverse(acc), rest)
	}
}

// Walk a `def`/`def-`/`defun`/`defun-local` body under its declared parameter types.
// local
func xarT21WalkDef(f any, idx any, scope string, lang string) any {
	params := nth(2, f)
	vmap := xarT18bBindParams(params, map[any]any{})
	rest := alTail(alTail(alTail(f)))
	pre, body := xarT21SplitDefPrefix(rest, nil)
	b2, _ := xarT21WalkExprs(body, vmap, idx, scope, lang, nil, nil)
	return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(params, xarAppendFast(pre, b2))))
}

// Walk top-level and inline-module forms for Pillar C vector builtins.
// local
func xarT21WalkForms(forms any, idx any, scope string, lang string, acc any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
			e2, _ := xarT21WalkExpr(f, map[any]any{}, idx, scope, lang)
			return xarT21WalkForms(rem, idx, scope, lang, alCons(e2, acc))
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			flen := xarProperListLen(f)
			if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				body2 := xarT21WalkForms(alTail(alTail(f)), idx, stringDowncase(alStr(alHead(alTail(f)))), lang, nil)
				return xarT21WalkForms(
					rem,
					idx,
					scope,
					lang,
					alCons(alCons(alHead(f), alCons(alHead(alTail(f)), body2)), acc),
				)
			} else if ((flen >= 3) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "defun-local")) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				return xarT21WalkForms(rem, idx, scope, lang, alCons(xarT21WalkDef(f, idx, scope, lang), acc))
			} else if alTruthy(xarImplFormP(f)) {
				mems := xarImplMembers(f)
				mems2 := xarT21WalkForms(mems, idx, scope, lang, nil)
				nf := func() any { if alEq(alTail(alTail(f)), mems) { return alCons(alHead(f), alCons(alHead(alTail(f)), mems2)) }; return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(nth(2, f), mems2))) }()
				return xarT21WalkForms(rem, idx, scope, lang, alCons(nf, acc))
			} else if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type") ||
				alEqual(hn, "trait") ||
				alEqual(hn, "import") ||
				alEqual(hn, "export") ||
				alEqual(hn, "defmacro")) {
				return xarT21WalkForms(rem, idx, scope, lang, alCons(f, acc))
			} else {
				e2, _ := xarT21WalkExpr(f, map[any]any{}, idx, scope, lang)
				return xarT21WalkForms(rem, idx, scope, lang, alCons(e2, acc))
			}
		}
	}
}

// Entry point called by `xar-t11-prepare`: lower Pillar C vector builtins with six-family checking and fail-closed diagnostics.
func xarT21PrepareVecops(forms any, lang string) any {
	if (!alTruthy(xarT21FormsHasVecopP([]any{forms}))) {
		return forms
	} else {
		idx := xarT21BuildIdx(forms, "", map[any]any{})
		return xarT21WalkForms(forms, idx, "", lang, nil)
	}
}

// Map `(op, fam)` to the checked Python or Erlang helper function name.
// local
func xarT21SnakeHelper(op string, fam string, isErl bool) string {
	if alEqual(op, "vec-append") {
		if alTruthy(isErl) {
			if alEqual(fam, "u8-vec") {
				return "al_vec_append_u8"
			} else if (alEqual(fam, "i32-vec") || alEqual(fam, "f32-vec")) {
				return "al_vec_append32"
			} else {
				return "al_vec_append"
			}
		} else if alEqual(fam, "i64-vec") {
			return "al_i64_vec_append"
		} else if alEqual(fam, "f64-vec") {
			return "al_f64_vec_append"
		} else if alEqual(fam, "f32-vec") {
			return "al_f32_vec_append"
		} else if alEqual(fam, "i32-vec") {
			return "al_i32_vec_append"
		} else if alEqual(fam, "u8-vec") {
			return "al_u8_vec_append"
		} else {
			return "al_vec_append"
		}
	} else if alEqual(op, "vec-push") {
		if alEqual(fam, "i64-vec") {
			return "al_i64_vec_push"
		} else if alEqual(fam, "f64-vec") {
			return "al_f64_vec_push"
		} else if alEqual(fam, "f32-vec") {
			return "al_f32_vec_push"
		} else if alEqual(fam, "i32-vec") {
			return "al_i32_vec_push"
		} else if alEqual(fam, "u8-vec") {
			return "al_u8_vec_push"
		} else {
			return "al_vec_push"
		}
	} else if alEqual(op, "vec-sub") {
		return "al_vec_sub"
	} else if alEqual(op, "vec-take") {
		return "al_vec_take"
	} else if alEqual(op, "vec-drop") {
		return "al_vec_drop"
	} else {
		return "al_vec_tail"
	}
}

// Map `(op, fam)` to the checked Rust helper function name.
// local
func xarT21RustHelper(op string, fam string) string {
	if alEqual(op, "vec-append") {
		if alEqual(fam, "u8-vec") {
			return "al_vec_append_u8"
		} else if (alEqual(fam, "i32-vec") || alEqual(fam, "f32-vec")) {
			return "al_vec_append_32"
		} else {
			return "al_vec_append"
		}
	} else if alEqual(op, "vec-push") {
		if alEqual(fam, "i32-vec") {
			return "al_vec_push_i32"
		} else if alEqual(fam, "u8-vec") {
			return "al_vec_push_u8"
		} else if alEqual(fam, "f32-vec") {
			return "al_vec_push_f32"
		} else {
			return "al_vec_push"
		}
	} else if alEqual(op, "vec-sub") {
		return "al_vec_sub"
	} else if alEqual(op, "vec-take") {
		return "al_vec_take"
	} else if alEqual(op, "vec-drop") {
		return "al_vec_drop"
	} else {
		return "al_vec_tail"
	}
}

// Map `(op, fam)` to the checked camelCase helper name for JS/TS, Go, Swift, or Kotlin.
// local
func xarT21CamelHelper(op string, fam string, lang string) string {
	if alEqual(op, "vec-append") {
		return "alVecAppend"
	} else if alEqual(op, "vec-push") {
		if ((alEqual(lang, "js") || alEqual(lang, "ts")) && alEqual(fam, "i64-vec")) {
			return "alVecPushI64"
		} else if ((alEqual(lang, "go") || alEqual(lang, "swift")) && alEqual(fam, "i32-vec")) {
			return "alVecPushI32"
		} else if ((alEqual(lang, "go") || alEqual(lang, "swift")) && alEqual(fam, "u8-vec")) {
			return "alVecPushU8"
		} else if ((alEqual(lang, "go") || alEqual(lang, "swift")) && alEqual(fam, "f32-vec")) {
			return "alVecPushF32"
		} else {
			return "alVecPush"
		}
	} else if alEqual(op, "vec-sub") {
		return "alVecSub"
	} else if alEqual(op, "vec-take") {
		return "alVecTake"
	} else if alEqual(op, "vec-drop") {
		return "alVecDrop"
	} else {
		return "alVecTail"
	}
}

// Render `(__xar_t21_vecop op fam args...)` for Python, JavaScript, TypeScript, and Rust.
func xarT21RenderPjtr(args any, env any, stbl any, lang string) string {
	op := alHead(args)
	fam := alHead(alTail(args))
	vals := xarRenderExprList(alTail(alTail(args)), env, stbl, lang, nil)
	if alEqual(lang, "py") {
		return alCat(xarT21SnakeHelper(op, fam, nil), "(", stringJoin(vals, ", "), ")")
	} else if (alEqual(lang, "js") || alEqual(lang, "ts")) {
		return alCat(xarT21CamelHelper(op, fam, lang), "(", stringJoin(vals, ", "), ")")
	} else {
		fn := xarT21RustHelper(op, fam)
		raws := alTail(alTail(args))
		a0 := func() any { if alTruthy(xarT21RustIsBorVarP(alHead(raws), stbl)) { return alHead(vals) }; return alCat("&(", alHead(vals), ")") }()
		if alEqual(op, "vec-append") {
			a1 := func() any { if alTruthy(xarT21RustIsBorVarP(alHead(alTail(raws)), stbl)) { return alHead(alTail(vals)) }; return alCat("&(", alHead(alTail(vals)), ")") }()
			return alCat(fn, "(", a0, ", ", a1, ")")
		} else if alEqual(op, "vec-tail") {
			return alCat(fn, "(", a0, ")")
		} else {
			return alCat(fn, "(", a0, ", ", stringJoin(alTail(vals), ", "), ")")
		}
	}
}

// Render `(__xar_t21_vecop op fam args...)` for Go.
func xarT21RenderGo(args any, env any, stbl any) string {
	op := alHead(args)
	fam := alHead(alTail(args))
	vals := xarGoRenderExprList(alTail(alTail(args)), env, stbl, nil)
	return alCat(xarT21CamelHelper(op, fam, "go"), "(", stringJoin(vals, ", "), ")")
}

// Render `(__xar_t21_vecop op fam args...)` for C++20.
func xarT21RenderCpp(args any, env any, stbl any) string {
	op := alHead(args)
	vals := xarCppRenderExprList(alTail(alTail(args)), env, stbl, nil)
	fn := func() any {
		if alEqual(op, "vec-append") {
			return "al_vec_append"
		} else if alEqual(op, "vec-push") {
			return "al_vec_push"
		} else if alEqual(op, "vec-sub") {
			return "al_vec_sub"
		} else if alEqual(op, "vec-take") {
			return "al_vec_take"
		} else if alEqual(op, "vec-drop") {
			return "al_vec_drop"
		} else {
			return "al_vec_tail"
		}
	}()
	return alCat(fn, "(", stringJoin(vals, ", "), ")")
}

// Render `(__xar_t21_vecop op fam args...)` for Erlang, returning `(values code used)`.
func xarT21RenderErl(args any, env any, stbl any) (any, any) {
	op := alHead(args)
	fam := alHead(alTail(args))
	vals, u1 := xarErlExprList(alTail(alTail(args)), env, stbl, nil)
	return alCat(xarT21SnakeHelper(op, fam, true), "(", stringJoin(vals, ", "), ")"), u1
}

// Render `(__xar_t21_vecop op fam args...)` for Swift.
func xarT21RenderSwift(args any, env any, stbl any) string {
	op := alHead(args)
	fam := alHead(alTail(args))
	vals := xarSwRenderExprList(alTail(alTail(args)), env, stbl, nil)
	return alCat(xarT21CamelHelper(op, fam, "swift"), "(", stringJoin(vals, ", "), ")")
}

// Render `(__xar_t21_vecop op fam args...)` for Kotlin.
func xarT21RenderKotlin(args any, env any, stbl any) string {
	op := alHead(args)
	fam := alHead(alTail(args))
	vals := xarKtRenderExprList(alTail(alTail(args)), env, stbl, nil)
	return alCat(xarT21CamelHelper(op, fam, "kotlin"), "(", stringJoin(vals, ", "), ")")
}

// Test whether `body` calls helper `name(` so preludes emit only referenced helpers.
// local
func xarT21UsesP(body string, name string) bool {
	return xarStrContainsP(body, alCat(name, "("))
}

// Emit checked Python prelude helpers for all six vector families used in `body`.
// local
func xarT21PyPrelude(body string) string {
	uApp := xarT21UsesP(body, "al_vec_append")
	uAi64 := xarT21UsesP(body, "al_i64_vec_append")
	uAf64 := xarT21UsesP(body, "al_f64_vec_append")
	uAf32 := xarT21UsesP(body, "al_f32_vec_append")
	uAi32 := xarT21UsesP(body, "al_i32_vec_append")
	uAu8 := xarT21UsesP(body, "al_u8_vec_append")
	uP := xarT21UsesP(body, "al_vec_push")
	uPi64 := xarT21UsesP(body, "al_i64_vec_push")
	uPf64 := xarT21UsesP(body, "al_f64_vec_push")
	uPf32 := xarT21UsesP(body, "al_f32_vec_push")
	uPi32 := xarT21UsesP(body, "al_i32_vec_push")
	uPu8 := xarT21UsesP(body, "al_u8_vec_push")
	uTk := xarT21UsesP(body, "al_vec_take")
	uDr := xarT21UsesP(body, "al_vec_drop")
	uTl := xarT21UsesP(body, "al_vec_tail")
	uSub := alOr(
		xarT21UsesP(body, "al_vec_sub"),
		func() any {
			return alOr(uTk, func() any { return alOr(uDr, func() any { return uTl }) })
		},
	)
	uAnyApp := alOr(
		uApp,
		func() any {
			return alOr(
				uAi64,
				func() any {
					return alOr(
						uAf64,
						func() any {
							return alOr(uAf32, func() any { return alOr(uAi32, func() any { return uAu8 }) })
						},
					)
				},
			)
		},
	)
	return alCat(func() any { if alTruthy(uAnyApp) { return alCat("def _al_vec_append_max(a, b, max_len):\n", "    if not isinstance(a, list) or not isinstance(b, list): raise TypeError(\"vec-append: expected vector\")\n", "    if len(a) + len(b) > max_len: raise IndexError(\"vector size limit exceeded\")\n", "    return [*a, *b]\n") }; return "" }(), func() any { if alTruthy(uApp) { return "def al_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n" }; return "" }(), func() any { if alTruthy(uAi64) { return "def al_i64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n" }; return "" }(), func() any { if alTruthy(uAf64) { return "def al_f64_vec_append(a, b): return _al_vec_append_max(a, b, 33554432)\n" }; return "" }(), func() any { if alTruthy(uAf32) { return "def al_f32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n" }; return "" }(), func() any { if alTruthy(uAi32) { return "def al_i32_vec_append(a, b): return _al_vec_append_max(a, b, 134217724)\n" }; return "" }(), func() any { if alTruthy(uAu8) { return "def al_u8_vec_append(a, b): return _al_vec_append_max(a, b, 268435456)\n" }; return "" }(), func() any { if alTruthy(uP) { return alCat("def al_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected vector\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n") }; return "" }(), func() any { if alTruthy(uPi64) { return alCat("def al_i64_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i64-vec\")\n", "    if type(x) is not int or x < -(1 << 63) or x > (1 << 63) - 1: raise ValueError(\"i64 out of range\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n") }; return "" }(), func() any { if alTruthy(uPf64) { return alCat("def al_f64_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f64-vec\")\n", "    if type(x) not in (int, float): raise TypeError(\"f64-vec: expected number\")\n", "    if len(v) >= 33554432: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, float(x)]\n") }; return "" }(), func() any { if alTruthy(uPf32) { return alCat("def al_f32_vec_push(v, x):\n", "    import math, struct\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected f32-vec\")\n", "    if type(x) not in (int, float): raise TypeError(\"f32-vec: expected number\")\n", "    fx = float(x)\n", "    try: fx = struct.unpack(\"f\", struct.pack(\"f\", fx))[0]\n", "    except OverflowError: fx = math.copysign(float(\"inf\"), fx)\n", "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, fx]\n") }; return "" }(), func() any { if alTruthy(uPi32) { return alCat("def al_i32_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected i32-vec\")\n", "    if type(x) is not int or x < -2147483648 or x > 2147483647: raise ValueError(\"i32 out of range\")\n", "    if len(v) >= 134217724: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n") }; return "" }(), func() any { if alTruthy(uPu8) { return alCat("def al_u8_vec_push(v, x):\n", "    if not isinstance(v, list): raise TypeError(\"vec-push: expected u8-vec\")\n", "    if type(x) is not int or x < 0 or x > 255: raise ValueError(\"u8 out of range\")\n", "    if len(v) >= 268435456: raise IndexError(\"vector size limit exceeded\")\n", "    return [*v, x]\n") }; return "" }(), func() any { if alTruthy(uSub) { return alCat("def al_vec_sub(v, lo, hi):\n", "    if not isinstance(v, list): raise TypeError(\"vec-sub: expected vector\")\n", "    if type(lo) is not int or type(hi) is not int: raise TypeError(\"vec-sub: expected integer bounds\")\n", "    if lo < 0 or hi < lo or hi > len(v): raise IndexError(\"Index out of bounds\")\n", "    return v[lo:hi]\n") }; return "" }(), func() any { if alTruthy(uTk) { return alCat("def al_vec_take(v, k):\n", "    if not isinstance(v, list): raise TypeError(\"vec-take: expected vector\")\n", "    if type(k) is not int: raise TypeError(\"vec-take: expected integer\")\n", "    return al_vec_sub(v, 0, k)\n") }; return "" }(), func() any { if alTruthy(uDr) { return alCat("def al_vec_drop(v, k):\n", "    if not isinstance(v, list): raise TypeError(\"vec-drop: expected vector\")\n", "    if type(k) is not int: raise TypeError(\"vec-drop: expected integer\")\n", "    return al_vec_sub(v, k, len(v))\n") }; return "" }(), func() any { if alTruthy(uTl) { return alCat("def al_vec_tail(v):\n", "    if not isinstance(v, list): raise TypeError(\"vec-tail: expected vector\")\n", "    return al_vec_sub(v, 1, len(v))\n") }; return "" }())
}

// Emit checked family-preserving JavaScript or TypeScript prelude helpers for `alVecAppend` / `alVecPush*` / `alVecSub*`.
// local
func xarT21JstsPrelude(body string, ts bool) string {
	uApp := xarT21UsesP(body, "alVecAppend")
	uP := xarT21UsesP(body, "alVecPush")
	uPi64 := xarT21UsesP(body, "alVecPushI64")
	uTk := xarT21UsesP(body, "alVecTake")
	uDr := xarT21UsesP(body, "alVecDrop")
	uTl := xarT21UsesP(body, "alVecTail")
	uSub := alOr(
		xarT21UsesP(body, "alVecSub"),
		func() any {
			return alOr(uTk, func() any { return alOr(uDr, func() any { return uTl }) })
		},
	)
	uMax := alOr(uApp, func() any { return alOr(uP, func() any { return uSub }) })
	a := func() any { if alTruthy(ts) { return ": any" }; return "" }()
	r := func() any { if alTruthy(ts) { return ": any" }; return "" }()
	return alCat(func() any { if alTruthy(uMax) { return alCat("function _alVecMax(v", a, ")", func() any { if alTruthy(ts) { return ": number" }; return "" }(), " {\n", "  if (Array.isArray(v) || v instanceof Float64Array) return 33554432;\n", "  if (v instanceof Float32Array || v instanceof Int32Array) return 134217724;\n", "  if (v instanceof Uint8Array) return 268435456;\n", "  return -1;\n", "}\n") }; return "" }(), func() any { if alTruthy(uApp) { return alCat(func() any { if alTruthy(ts) { return alCat("function alVecAppend(a: Readonly<Float64Array>, b: Readonly<Float64Array>): Float64Array;\n", "function alVecAppend(a: Readonly<Float32Array>, b: Readonly<Float32Array>): Float32Array;\n", "function alVecAppend(a: Readonly<Int32Array>, b: Readonly<Int32Array>): Int32Array;\n", "function alVecAppend(a: Readonly<Uint8Array>, b: Readonly<Uint8Array>): Uint8Array;\n", "function alVecAppend<T>(a: readonly T[], b: readonly T[]): T[];\n") }; return "" }(), "function alVecAppend(a", a, ", b", a, ")", r, " {\n", "  const maxLen = _alVecMax(a);\n", "  if (maxLen < 0) throw new TypeError(\"vec-append: expected vector\");\n", "  if (_alVecMax(b) < 0 || a.constructor !== b.constructor) throw new TypeError(\"vec-append: vector family mismatch\");\n", "  if (a.length + b.length > maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "  if (Array.isArray(a)) return [...a, ...b];\n", "  const out = new a.constructor(a.length + b.length);\n", "  out.set(a, 0); out.set(b, a.length); return out;\n", "}\n") }; return "" }(), func() any { if alTruthy(uP) { return alCat(func() any { if alTruthy(ts) { return alCat("function alVecPush(v: Readonly<Float64Array>, x: number | bigint): Float64Array;\n", "function alVecPush(v: Readonly<Float32Array>, x: number | bigint): Float32Array;\n", "function alVecPush(v: Readonly<Int32Array>, x: bigint): Int32Array;\n", "function alVecPush(v: Readonly<Uint8Array>, x: bigint): Uint8Array;\n", "function alVecPush<T>(v: readonly T[], x: T): T[];\n") }; return "" }(), "function alVecPush(v", a, ", x", a, ")", r, " {\n", "  const maxLen = _alVecMax(v);\n", "  if (maxLen < 0) throw new TypeError(\"vec-push: expected vector\");\n", "  if (Array.isArray(v)) {\n", "    if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "    return [...v, x];\n", "  }\n", "  let elem", func() any { if alTruthy(ts) { return ": number" }; return "" }(), ";\n", "  if (v instanceof Float64Array) {\n", "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f64-vec: expected number\");\n", "    elem = Number(x);\n", "  } else if (v instanceof Float32Array) {\n", "    if (typeof x !== \"number\" && typeof x !== \"bigint\") throw new TypeError(\"f32-vec: expected number\");\n", "    elem = Math.fround(Number(x));\n", "  } else if (v instanceof Int32Array) {\n", "    if (typeof x !== \"bigint\" || x < -2147483648n || x > 2147483647n) throw new RangeError(\"i32 out of range\");\n", "    elem = Number(x);\n", "  } else {\n", "    if (typeof x !== \"bigint\" || x < 0n || x > 255n) throw new RangeError(\"u8 out of range\");\n", "    elem = Number(x);\n", "  }\n", "  if (v.length >= maxLen) throw new RangeError(\"vector size limit exceeded\");\n", "  const out = new v.constructor(v.length + 1);\n", "  out.set(v, 0); out[v.length] = elem; return out;\n", "}\n") }; return "" }(), func() any { if alTruthy(uPi64) { return alCat("function alVecPushI64(v", func() any { if alTruthy(ts) { return ": readonly bigint[]" }; return "" }(), ", x", func() any { if alTruthy(ts) { return ": bigint" }; return "" }(), ")", func() any { if alTruthy(ts) { return ": bigint[]" }; return "" }(), " {\n", "  if (!Array.isArray(v)) throw new TypeError(\"vec-push: expected i64-vec\");\n", "  if (typeof x !== \"bigint\" || x < -9223372036854775808n || x > 9223372036854775807n) throw new RangeError(\"i64 out of range\");\n", "  if (v.length >= 33554432) throw new RangeError(\"vector size limit exceeded\");\n", "  return [...v, x];\n", "}\n") }; return "" }(), func() any { if alTruthy(uSub) { return alCat(func() any { if alTruthy(ts) { return alCat("function alVecSub(v: Readonly<Float64Array>, lo: bigint, hi: bigint): Float64Array;\n", "function alVecSub(v: Readonly<Float32Array>, lo: bigint, hi: bigint): Float32Array;\n", "function alVecSub(v: Readonly<Int32Array>, lo: bigint, hi: bigint): Int32Array;\n", "function alVecSub(v: Readonly<Uint8Array>, lo: bigint, hi: bigint): Uint8Array;\n", "function alVecSub<T>(v: readonly T[], lo: bigint, hi: bigint): T[];\n") }; return "" }(), "function alVecSub(v", a, ", lo", a, ", hi", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-sub: expected vector\");\n", "  if (typeof lo !== \"bigint\" || typeof hi !== \"bigint\") throw new TypeError(\"index must be an integer\");\n", "  const i = Number(lo), j = Number(hi);\n", "  if (i < 0 || j < i || j > v.length) throw new RangeError(\"Index out of bounds\");\n", "  return Array.isArray(v) ? v.slice(i, j) : new v.constructor(v.subarray(i, j));\n", "}\n") }; return "" }(), func() any { if alTruthy(uTk) { return alCat(func() any { if alTruthy(ts) { return alCat("function alVecTake(v: Readonly<Float64Array>, k: bigint): Float64Array;\n", "function alVecTake(v: Readonly<Float32Array>, k: bigint): Float32Array;\n", "function alVecTake(v: Readonly<Int32Array>, k: bigint): Int32Array;\n", "function alVecTake(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n", "function alVecTake<T>(v: readonly T[], k: bigint): T[];\n") }; return "" }(), "function alVecTake(v", a, ", k", a, ")", r, " { return alVecSub(v, 0n, k); }\n") }; return "" }(), func() any { if alTruthy(uDr) { return alCat(func() any { if alTruthy(ts) { return alCat("function alVecDrop(v: Readonly<Float64Array>, k: bigint): Float64Array;\n", "function alVecDrop(v: Readonly<Float32Array>, k: bigint): Float32Array;\n", "function alVecDrop(v: Readonly<Int32Array>, k: bigint): Int32Array;\n", "function alVecDrop(v: Readonly<Uint8Array>, k: bigint): Uint8Array;\n", "function alVecDrop<T>(v: readonly T[], k: bigint): T[];\n") }; return "" }(), "function alVecDrop(v", a, ", k", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-drop: expected vector\");\n", "  return alVecSub(v, k, BigInt(v.length));\n", "}\n") }; return "" }(), func() any { if alTruthy(uTl) { return alCat(func() any { if alTruthy(ts) { return alCat("function alVecTail(v: Readonly<Float64Array>): Float64Array;\n", "function alVecTail(v: Readonly<Float32Array>): Float32Array;\n", "function alVecTail(v: Readonly<Int32Array>): Int32Array;\n", "function alVecTail(v: Readonly<Uint8Array>): Uint8Array;\n", "function alVecTail<T>(v: readonly T[]): T[];\n") }; return "" }(), "function alVecTail(v", a, ")", r, " {\n", "  if (_alVecMax(v) < 0) throw new TypeError(\"vec-tail: expected vector\");\n", "  return alVecSub(v, 1n, BigInt(v.length));\n", "}\n") }; return "" }())
}

// Emit checked family-preserving Rust prelude helpers for `al_vec_*` used in `body`.
// local
func xarT21RustPrelude(body string) string {
	uA := xarT21UsesP(body, "al_vec_append")
	uA32 := xarT21UsesP(body, "al_vec_append_32")
	uAu8 := xarT21UsesP(body, "al_vec_append_u8")
	uP := xarT21UsesP(body, "al_vec_push")
	uPi32 := xarT21UsesP(body, "al_vec_push_i32")
	uPu8 := xarT21UsesP(body, "al_vec_push_u8")
	uPf32 := xarT21UsesP(body, "al_vec_push_f32")
	uTk := xarT21UsesP(body, "al_vec_take")
	uDr := xarT21UsesP(body, "al_vec_drop")
	uTl := xarT21UsesP(body, "al_vec_tail")
	uSub := alOr(
		xarT21UsesP(body, "al_vec_sub"),
		func() any {
			return alOr(uTk, func() any { return alOr(uDr, func() any { return uTl }) })
		},
	)
	return alCat(func() any { if (alTruthy(uA) || alTruthy(uA32) || alTruthy(uAu8)) { return "fn _al_vec_append_max<T: Clone>(a: &[T], b: &[T], max_len: usize) -> Vec<T> { if a.len().checked_add(b.len()).map_or(true, |n| n > max_len) { panic!(\"vector size limit exceeded\"); } [a, b].concat() }\n" }; return "" }(), func() any { if alTruthy(uA) { return "fn al_vec_append<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 33554432) }\n" }; return "" }(), func() any { if alTruthy(uA32) { return "fn al_vec_append_32<T: Clone>(a: &[T], b: &[T]) -> Vec<T> { _al_vec_append_max(a, b, 134217724) }\n" }; return "" }(), func() any { if alTruthy(uAu8) { return "fn al_vec_append_u8(a: &[u8], b: &[u8]) -> Vec<u8> { _al_vec_append_max(a, b, 268435456) }\n" }; return "" }(), func() any { if alTruthy(uP) { return "fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x); out }\n" }; return "" }(), func() any { if alTruthy(uPi32) { return "fn al_vec_push_i32(v: &[i32], x: i64) -> Vec<i32> { let e = i32::try_from(x).expect(\"i32 out of range\"); if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n" }; return "" }(), func() any { if alTruthy(uPu8) { return "fn al_vec_push_u8(v: &[u8], x: i64) -> Vec<u8> { let e = u8::try_from(x).expect(\"u8 out of range\"); if v.len() >= 268435456 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(e); out }\n" }; return "" }(), func() any { if alTruthy(uPf32) { return "fn al_vec_push_f32(v: &[f32], x: f64) -> Vec<f32> { if v.len() >= 134217724 { panic!(\"vector size limit exceeded\"); } let mut out = v.to_vec(); out.push(x as f32); out }\n" }; return "" }(), func() any { if alTruthy(uSub) { return "fn al_vec_sub<T: Clone>(v: &[T], lo: i64, hi: i64) -> Vec<T> { if lo < 0 || hi < lo || (hi as usize) > v.len() { panic!(\"Index out of bounds\"); } v[lo as usize..hi as usize].to_vec() }\n" }; return "" }(), func() any { if alTruthy(uTk) { return "fn al_vec_take<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, 0, k) }\n" }; return "" }(), func() any { if alTruthy(uDr) { return "fn al_vec_drop<T: Clone>(v: &[T], k: i64) -> Vec<T> { al_vec_sub(v, k, v.len() as i64) }\n" }; return "" }(), func() any { if alTruthy(uTl) { return "fn al_vec_tail<T: Clone>(v: &[T]) -> Vec<T> { al_vec_sub(v, 1, v.len() as i64) }\n" }; return "" }())
}

// Dispatch Pillar C prelude emission for Python, JavaScript, TypeScript, and Rust.
func xarT21PjtrPrelude(body string, lang string) string {
	if alEqual(lang, "py") {
		return xarT21PyPrelude(body)
	} else if alEqual(lang, "js") {
		return xarT21JstsPrelude(body, nil)
	} else if alEqual(lang, "ts") {
		return xarT21JstsPrelude(body, true)
	} else {
		return xarT21RustPrelude(body)
	}
}

// Emit checked family-preserving Go prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
func xarT21GoPrelude(body string) string {
	uApp := xarT21UsesP(body, "alVecAppend")
	uP := xarT21UsesP(body, "alVecPush")
	uPi32 := xarT21UsesP(body, "alVecPushI32")
	uPu8 := xarT21UsesP(body, "alVecPushU8")
	uPf32 := xarT21UsesP(body, "alVecPushF32")
	uTk := xarT21UsesP(body, "alVecTake")
	uDr := xarT21UsesP(body, "alVecDrop")
	uTl := xarT21UsesP(body, "alVecTail")
	uSub := alOr(
		xarT21UsesP(body, "alVecSub"),
		func() any {
			return alOr(uTk, func() any { return alOr(uDr, func() any { return uTl }) })
		},
	)
	return alCat(func() any { if alTruthy(uApp) { return alCat("func alVecMaxLen[T any](v []T) int {\n", "\tswitch any(v).(type) {\n", "\tcase []uint8:\n\t\treturn 268435456\n", "\tcase []int32, []float32:\n\t\treturn 134217724\n", "\tdefault:\n\t\treturn 33554432\n", "\t}\n}\n", "func alVecAppend[T any](a, b []T) []T {\n", "\tif len(a)+len(b) > alVecMaxLen(a) {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]T, len(a)+len(b))\n", "\tcopy(out, a)\n\tcopy(out[len(a):], b)\n\treturn out\n}\n") }; return "" }(), func() any { if alTruthy(uP) { return alCat("func alVecPush[T any](v []T, x T) []T {\n", "\tif len(v) >= 33554432 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]T, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = x\n\treturn out\n}\n") }; return "" }(), func() any { if alTruthy(uPi32) { return alCat("func alVecPushI32(v []int32, x int64) []int32 {\n", "\tif x < -2147483648 || x > 2147483647 {\n\t\tpanic(\"i32 out of range\")\n\t}\n", "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]int32, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = int32(x)\n\treturn out\n}\n") }; return "" }(), func() any { if alTruthy(uPu8) { return alCat("func alVecPushU8(v []uint8, x int64) []uint8 {\n", "\tif x < 0 || x > 255 {\n\t\tpanic(\"u8 out of range\")\n\t}\n", "\tif len(v) >= 268435456 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]uint8, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = uint8(x)\n\treturn out\n}\n") }; return "" }(), func() any { if alTruthy(uPf32) { return alCat("func alVecPushF32(v []float32, x float64) []float32 {\n", "\tif len(v) >= 134217724 {\n\t\tpanic(\"vector size limit exceeded\")\n\t}\n", "\tout := make([]float32, len(v)+1)\n", "\tcopy(out, v)\n\tout[len(v)] = float32(x)\n\treturn out\n}\n") }; return "" }(), func() any { if alTruthy(uSub) { return alCat("func alVecSub[T any](v []T, lo, hi int64) []T {\n", "\tif lo < 0 || hi < lo || hi > int64(len(v)) {\n\t\tpanic(\"Index out of bounds\")\n\t}\n", "\tout := make([]T, hi-lo)\n", "\tcopy(out, v[lo:hi])\n\treturn out\n}\n") }; return "" }(), func() any { if alTruthy(uTk) { return "func alVecTake[T any](v []T, k int64) []T { return alVecSub(v, 0, k) }\n" }; return "" }(), func() any { if alTruthy(uDr) { return "func alVecDrop[T any](v []T, k int64) []T { return alVecSub(v, k, int64(len(v))) }\n" }; return "" }(), func() any { if alTruthy(uTl) { return "func alVecTail[T any](v []T) []T { return alVecSub(v, 1, int64(len(v))) }\n" }; return "" }())
}

// Checked C++20 `al_vec_push` definition validating six-family lane conversions, types, and max sizes.
func xarT21CppVecPushDef() string {
	return alCat("template <typename C, typename V> inline C al_vec_push(C c, const V& v) {\n", "  using DC = std::decay_t<C>;\n", "  if constexpr (requires { typename DC::value_type; c.size(); c.push_back(std::declval<typename DC::value_type>()); } && !std::is_same_v<DC, std::string>) {\n", "    using E = typename DC::value_type;\n", "    using DV = std::decay_t<V>;\n", "    constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n", "    if constexpr (std::is_same_v<E, uint8_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"u8-vec: expected integer\");\n", "      const int64_t iv = static_cast<int64_t>(v);\n", "      if (iv < 0 || iv > 255) throw std::runtime_error(\"u8 out of range\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<uint8_t>(iv));\n", "    } else if constexpr (std::is_same_v<E, int32_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i32-vec: expected integer\");\n", "      const int64_t iv = static_cast<int64_t>(v);\n", "      if (iv < -2147483648LL || iv > 2147483647LL) throw std::runtime_error(\"i32 out of range\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<int32_t>(iv));\n", "    } else if constexpr (std::is_same_v<E, int64_t>) {\n", "      if constexpr (!std::is_integral_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"i64-vec: expected integer\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<int64_t>(v));\n", "    } else if constexpr (std::is_same_v<E, float> || std::is_same_v<E, double>) {\n", "      if constexpr (!std::is_arithmetic_v<DV> || std::is_same_v<DV, bool>) throw std::runtime_error(\"float-vec: expected number\");\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<E>(v));\n", "    } else {\n", "      if (c.size() >= max_len) throw std::out_of_range(\"vector size limit exceeded\");\n", "      c.push_back(static_cast<E>(v));\n", "    }\n", "    return c;\n", "  } else { (void)v; throw std::runtime_error(\"vec-push: expected vector\"); }\n", "}\n")
}

// Emit checked C++20 prelude helpers for `al_vec_append`, `al_vec_sub`, `al_vec_take`, `al_vec_drop`, and `al_vec_tail`.
func xarT21CppPrelude(body string) string {
	uApp := xarT21UsesP(body, "al_vec_append")
	uTk := xarT21UsesP(body, "al_vec_take")
	uDr := xarT21UsesP(body, "al_vec_drop")
	uTl := xarT21UsesP(body, "al_vec_tail")
	uSub := alOr(
		xarT21UsesP(body, "al_vec_sub"),
		func() any {
			return alOr(uTk, func() any { return alOr(uDr, func() any { return uTl }) })
		},
	)
	return alCat(func() any { if alTruthy(uApp) { return alCat("template <typename E> inline std::vector<E> al_vec_append(const std::vector<E>& a, const std::vector<E>& b) {\n", "  constexpr std::size_t max_len = std::is_same_v<E, uint8_t> ? 268435456u : ((std::is_same_v<E, int32_t> || std::is_same_v<E, float>) ? 134217724u : 33554432u);\n", "  if (a.size() > max_len || b.size() > max_len - a.size()) throw std::out_of_range(\"vector size limit exceeded\");\n", "  std::vector<E> out; out.reserve(a.size() + b.size());\n", "  out.insert(out.end(), a.begin(), a.end());\n", "  out.insert(out.end(), b.begin(), b.end());\n", "  return out;\n", "}\n") }; return "" }(), func() any { if alTruthy(uSub) { return alCat("template <typename E> inline std::vector<E> al_vec_sub(const std::vector<E>& v, int64_t lo, int64_t hi) {\n", "  if (lo < 0 || hi < lo || static_cast<std::size_t>(hi) > v.size()) throw std::out_of_range(\"Index out of bounds\");\n", "  return std::vector<E>(v.begin() + lo, v.begin() + hi);\n", "}\n") }; return "" }(), func() any { if alTruthy(uTk) { return "template <typename E> inline std::vector<E> al_vec_take(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, 0, k); }\n" }; return "" }(), func() any { if alTruthy(uDr) { return "template <typename E> inline std::vector<E> al_vec_drop(const std::vector<E>& v, int64_t k) { return al_vec_sub(v, k, static_cast<int64_t>(v.size())); }\n" }; return "" }(), func() any { if alTruthy(uTl) { return "template <typename E> inline std::vector<E> al_vec_tail(const std::vector<E>& v) { return al_vec_sub(v, 1, static_cast<int64_t>(v.size())); }\n" }; return "" }())
}

// Emit checked Erlang prelude helpers for all six vector families used in `body`.
func xarT21ErlPrelude(body string) string {
	uA := xarT21UsesP(body, "al_vec_append")
	uA32 := xarT21UsesP(body, "al_vec_append32")
	uAu8 := xarT21UsesP(body, "al_vec_append_u8")
	uP := xarT21UsesP(body, "al_vec_push")
	uPi64 := xarT21UsesP(body, "al_i64_vec_push")
	uPi32 := xarT21UsesP(body, "al_i32_vec_push")
	uPu8 := xarT21UsesP(body, "al_u8_vec_push")
	uPf64 := xarT21UsesP(body, "al_f64_vec_push")
	uPf32 := xarT21UsesP(body, "al_f32_vec_push")
	uTk := xarT21UsesP(body, "al_vec_take")
	uDr := xarT21UsesP(body, "al_vec_drop")
	uTl := xarT21UsesP(body, "al_vec_tail")
	uSub := alOr(
		xarT21UsesP(body, "al_vec_sub"),
		func() any {
			return alOr(uTk, func() any { return alOr(uDr, func() any { return uTl }) })
		},
	)
	return alCat(func() any { if (alTruthy(uA) || alTruthy(uA32) || alTruthy(uAu8)) { return alCat("al_vec_append_max({al_vec, A}, {al_vec, B}, Max) when is_list(A), is_list(B) ->\n", "    case length(A) + length(B) =< Max of true -> {al_vec, A ++ B}; false -> erlang:error(badarg) end;\n", "al_vec_append_max(_, _, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uA) { return "al_vec_append(A, B) -> al_vec_append_max(A, B, 33554432).\n\n" }; return "" }(), func() any { if alTruthy(uA32) { return "al_vec_append32(A, B) -> al_vec_append_max(A, B, 134217724).\n\n" }; return "" }(), func() any { if alTruthy(uAu8) { return "al_vec_append_u8(A, B) -> al_vec_append_max(A, B, 268435456).\n\n" }; return "" }(), func() any { if alTruthy(uP) { return alCat("al_vec_push({al_vec, V}, X) when is_list(V) ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_vec_push(_, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uPi64) { return alCat("al_i64_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -9223372036854775808, X =< 9223372036854775807 ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_i64_vec_push(_, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uPi32) { return alCat("al_i32_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= -2147483648, X =< 2147483647 ->\n", "    case length(V) < 134217724 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_i32_vec_push(_, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uPu8) { return alCat("al_u8_vec_push({al_vec, V}, X) when is_list(V), is_integer(X), X >= 0, X =< 255 ->\n", "    case length(V) < 268435456 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;\n", "al_u8_vec_push(_, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uPf64) { return alCat("al_f64_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n", "    case length(V) < 33554432 of true -> {al_vec, V ++ [float(X)]}; false -> erlang:error(badarg) end;\n", "al_f64_vec_push(_, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uPf32) { return alCat("al_f32_vec_push({al_vec, V}, X) when is_list(V), is_number(X) ->\n", "    <<F:32/float>> = <<(float(X)):32/float>>,\n", "    case length(V) < 134217724 of true -> {al_vec, V ++ [F]}; false -> erlang:error(badarg) end;\n", "al_f32_vec_push(_, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uSub) { return alCat("al_vec_sub({al_vec, V}, Lo, Hi) when is_list(V), is_integer(Lo), is_integer(Hi), Lo >= 0, Lo =< Hi ->\n", "    case Hi =< length(V) of true -> {al_vec, lists:sublist(V, Lo + 1, Hi - Lo)}; false -> erlang:error(badarg) end;\n", "al_vec_sub(_, _, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uTk) { return alCat("al_vec_take({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, 0, K);\n", "al_vec_take(_, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uDr) { return alCat("al_vec_drop({al_vec, V}, K) when is_list(V), is_integer(K) -> al_vec_sub({al_vec, V}, K, length(V));\n", "al_vec_drop(_, _) -> erlang:error(badarg).\n\n") }; return "" }(), func() any { if alTruthy(uTl) { return alCat("al_vec_tail({al_vec, V}) when is_list(V) -> al_vec_sub({al_vec, V}, 1, length(V));\n", "al_vec_tail(_) -> erlang:error(badarg).\n\n") }; return "" }())
}

// Emit checked family-preserving Swift prelude helpers for `alVecAppend`, `alVecPush*`, and `alVecSub*`.
func xarT21SwiftPrelude(body string) string {
	uApp := xarT21UsesP(body, "alVecAppend")
	uP := xarT21UsesP(body, "alVecPush")
	uPi32 := xarT21UsesP(body, "alVecPushI32")
	uPu8 := xarT21UsesP(body, "alVecPushU8")
	uPf32 := xarT21UsesP(body, "alVecPushF32")
	uTk := xarT21UsesP(body, "alVecTake")
	uDr := xarT21UsesP(body, "alVecDrop")
	uTl := xarT21UsesP(body, "alVecTail")
	uSub := alOr(
		xarT21UsesP(body, "alVecSub"),
		func() any {
			return alOr(uTk, func() any { return alOr(uDr, func() any { return uTl }) })
		},
	)
	code := alCat(func() any { if alTruthy(uApp) { return alCat("private func alVecAppend<T>(_ a: [T], _ b: [T]) -> [T] {\n", "    let maxLen = T.self == UInt8.self ? 268435456 : ((T.self == Int32.self || T.self == Float.self) ? 134217724 : 33554432)\n", "    if a.count + b.count > maxLen { fatalError(\"vector size limit exceeded\") }\n", "    return a + b\n}\n") }; return "" }(), func() any { if alTruthy(uP) { return alCat("private func alVecPush<T>(_ v: [T], _ x: T) -> [T] {\n", "    if v.count >= 33554432 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [x]\n}\n") }; return "" }(), func() any { if alTruthy(uPi32) { return alCat("private func alVecPushI32(_ v: [Int32], _ x: Int64) -> [Int32] {\n", "    guard let e = Int32(exactly: x) else { fatalError(\"i32 out of range\") }\n", "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [e]\n}\n") }; return "" }(), func() any { if alTruthy(uPu8) { return alCat("private func alVecPushU8(_ v: [UInt8], _ x: Int64) -> [UInt8] {\n", "    guard let e = UInt8(exactly: x) else { fatalError(\"u8 out of range\") }\n", "    if v.count >= 268435456 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [e]\n}\n") }; return "" }(), func() any { if alTruthy(uPf32) { return alCat("private func alVecPushF32(_ v: [Float], _ x: Double) -> [Float] {\n", "    if v.count >= 134217724 { fatalError(\"vector size limit exceeded\") }\n", "    return v + [Float(x)]\n}\n") }; return "" }(), func() any { if alTruthy(uSub) { return alCat("private func alVecSub<T>(_ v: [T], _ lo: Int64, _ hi: Int64) -> [T] {\n", "    if lo < 0 || hi < lo || hi > Int64(v.count) { fatalError(\"Index out of bounds\") }\n", "    return Array(v[Int(lo)..<Int(hi)])\n}\n") }; return "" }(), func() any { if alTruthy(uTk) { return "private func alVecTake<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, 0, k) }\n" }; return "" }(), func() any { if alTruthy(uDr) { return "private func alVecDrop<T>(_ v: [T], _ k: Int64) -> [T] { alVecSub(v, k, Int64(v.count)) }\n" }; return "" }(), func() any { if alTruthy(uTl) { return "private func alVecTail<T>(_ v: [T]) -> [T] { alVecSub(v, 1, Int64(v.count)) }\n" }; return "" }())
	if (alLen(code) == 0) {
		return ""
	} else {
		return alCat(code, "\n")
	}
}

// Emit Kotlin six-family overloads for `alVecAppend` and `alVecPush`.
// local
func xarT21KotlinPreludeAp(uApp bool, uP bool) string {
	return alCat(func() any { if alTruthy(uApp) { return alCat("private fun <T> alVecAppend(a: List<T>, b: List<T>): List<T> { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: LongArray, b: LongArray): LongArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: DoubleArray, b: DoubleArray): DoubleArray { if (a.size + b.size > 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: FloatArray, b: FloatArray): FloatArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: IntArray, b: IntArray): IntArray { if (a.size + b.size > 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n", "private fun alVecAppend(a: ByteArray, b: ByteArray): ByteArray { if (a.size + b.size > 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return a + b }\n") }; return "" }(), func() any { if alTruthy(uP) { return alCat("private fun <T> alVecPush(v: List<T>, x: T): List<T> { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: LongArray, x: Long): LongArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: DoubleArray, x: Double): DoubleArray { if (v.size >= 33554432) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x }\n", "private fun alVecPush(v: FloatArray, x: Double): FloatArray { if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toFloat() }\n", "private fun alVecPush(v: IntArray, x: Long): IntArray { if (x < Int.MIN_VALUE || x > Int.MAX_VALUE) throw IllegalArgumentException(\"i32 out of range\"); if (v.size >= 134217724) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toInt() }\n", "private fun alVecPush(v: ByteArray, x: Long): ByteArray { if (x < 0L || x > 255L) throw IllegalArgumentException(\"u8 out of range\"); if (v.size >= 268435456) throw IndexOutOfBoundsException(\"vector size limit exceeded\"); return v + x.toByte() }\n") }; return "" }())
}

// Emit Kotlin six-family overloads for `alVecSub`, `alVecTake`, `alVecDrop`, and `alVecTail`.
// local
func xarT21KotlinPreludeSlice(uSub bool, uTk bool, uDr bool, uTl bool) string {
	return alCat(func() any { if alTruthy(uSub) { return alCat("private fun <T> alVecSub(v: List<T>, lo: Long, hi: Long): List<T> { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.subList(lo.toInt(), hi.toInt()).toList() }\n", "private fun alVecSub(v: LongArray, lo: Long, hi: Long): LongArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: DoubleArray, lo: Long, hi: Long): DoubleArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: FloatArray, lo: Long, hi: Long): FloatArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: IntArray, lo: Long, hi: Long): IntArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n", "private fun alVecSub(v: ByteArray, lo: Long, hi: Long): ByteArray { if (lo < 0L || hi < lo || hi > v.size.toLong()) throw IndexOutOfBoundsException(\"Index out of bounds\"); return v.copyOfRange(lo.toInt(), hi.toInt()) }\n") }; return "" }(), func() any { if alTruthy(uTk) { return alCat("private fun <T> alVecTake(v: List<T>, k: Long): List<T> = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: LongArray, k: Long): LongArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: FloatArray, k: Long): FloatArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: IntArray, k: Long): IntArray = alVecSub(v, 0L, k)\n", "private fun alVecTake(v: ByteArray, k: Long): ByteArray = alVecSub(v, 0L, k)\n") }; return "" }(), func() any { if alTruthy(uDr) { return alCat("private fun <T> alVecDrop(v: List<T>, k: Long): List<T> = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: LongArray, k: Long): LongArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: DoubleArray, k: Long): DoubleArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: FloatArray, k: Long): FloatArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: IntArray, k: Long): IntArray = alVecSub(v, k, v.size.toLong())\n", "private fun alVecDrop(v: ByteArray, k: Long): ByteArray = alVecSub(v, k, v.size.toLong())\n") }; return "" }(), func() any { if alTruthy(uTl) { return alCat("private fun <T> alVecTail(v: List<T>): List<T> = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: LongArray): LongArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: DoubleArray): DoubleArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: FloatArray): FloatArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: IntArray): IntArray = alVecSub(v, 1L, v.size.toLong())\n", "private fun alVecTail(v: ByteArray): ByteArray = alVecSub(v, 1L, v.size.toLong())\n") }; return "" }())
}

// Emit checked six-family Kotlin prelude helpers referenced by `body`.
func xarT21KotlinPrelude(body string) string {
	uApp := xarT21UsesP(body, "alVecAppend")
	uP := xarT21UsesP(body, "alVecPush")
	uTk := xarT21UsesP(body, "alVecTake")
	uDr := xarT21UsesP(body, "alVecDrop")
	uTl := xarT21UsesP(body, "alVecTail")
	uSub := alOr(
		xarT21UsesP(body, "alVecSub"),
		func() any {
			return alOr(uTk, func() any { return alOr(uDr, func() any { return uTl }) })
		},
	)
	code := alCat(xarT21KotlinPreludeAp(uApp, uP), xarT21KotlinPreludeSlice(uSub, uTk, uDr, uTl))
	if (alLen(code) == 0) {
		return ""
	} else {
		return alCat(code, "\n")
	}
}

