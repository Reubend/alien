// [Alien pure view (go) | 162 fns, 0 structs | 46 effectful]
// effects: sys-exec=13, spawn=1
package alien

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
func alTail(x any) any { return x.(AlPair).Tail }
func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }
func alList(xs ...any) []any { return xs }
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
func alRecv() any { return nil }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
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
func alSliceHeadOpt[T any](xs []T) *T {
	if len(xs) == 0 { return nil }
	v := xs[0]
	return &v
}

// List of string tokens (argument vectors, generator pools, variable names, lines).
type XafzStrList = []string

// In-scope generated variable binding paired with its fix61-safety flag.
type XafzVarEntry = struct{ Head string; Tail bool }

// Lexical environment of generated integer variables.
type XafzVarList = []XafzVarEntry

// Map from string case ID to formatted JIT output string.
type XafzStrMap = map[string]string

// Heterogeneous runtime configuration map for fuzz flags and helper binary paths.
type XafzCfg = map[string]any

// Sampled JIT-batch case pairing case index with Alien source text.
type XafzEvalCase = struct{ Head int64; Tail string }

// List of sampled JIT-batch cases to cross-check against alien-eval.
type XafzEvalCaseList = []XafzEvalCase

// Success/failure status paired with a string payload (path or diagnostic message).
type XafzOkStr = struct{ Head bool; Tail string }

// Success/failure status paired with an optional payload or diagnostic value.
type XafzOkAny = struct{ Head bool; Tail any }

// List of actor pool job descriptors.
type XafzJobList = [][]any

// Curated self-test case descriptor #(mode name src).
type XafzCuratedCase = []any

// List of curated self-test case descriptors.
type XafzCuratedList = []XafzCuratedCase

// Active-worker job metadata #(idx case-id).
type XafzJobMetaT = []any

// Settled worker result #(idx case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
type XafzWorkerRes = []any

// Stored pool result #(case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
type XafzPoolRes = []any

// List of worker actor process IDs in the bounded parallel pool.
type XafzPidList = []AlPid[any]

// Map from worker actor PID to active job metadata.
type XafzActiveMap = map[AlPid[any]]XafzJobMetaT

// Map from deterministic job index to settled worker result tuple.
type XafzPoolResMap = map[int64]XafzPoolRes

// Pure predicate over an ASCII byte code for string scanning helpers.
type XafzBytePred = func(int64) bool

// Thread the (seed vid) pair SV through one `xaf-gen-int-expr` call per name in NAMES (each at DEPTH over
// VARS with FIX), binding every generated subexpression in order, then bind OUT to the final pair for BODY.
// macro
func xafzMGenChain(sv any, depth any, vars any, fix any, names any, out any, body ...any) any {
	if (names == nil) {
		return alQuasiquote(alList(alSym("let"), alList(alList(alUnquote(alHead(out)), alUnquote(alHead(sv))), alList(alUnquote(alHead(alTail(out))), alUnquote(alHead(alTail(sv))))), alUnquoteSplice(body)))
	} else {
		return alQuasiquote(alList(alSym("bind"), alList(alSym("s#"), alSym("v#"), alUnquote(alHead(names))), alList(alSym("xaf-gen-int-expr"), alUnquote(alHead(sv)), alUnquote(depth), alUnquote(vars), alUnquote(alHead(alTail(sv))), alUnquote(fix)), alList(alSym("xafz-m-gen-chain"), alList(alSym("s#"), alSym("v#")), alUnquote(depth), alUnquote(vars), alUnquote(fix), alUnquote(alTail(names)), alUnquote(out), alUnquoteSplice(body))))
	}
}

// Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
func xafIsWs(cc int64) bool {
	return ((cc == 32) || (cc == 9) || (cc == 10) || (cc == 13))
}

// Check whether a byte code is an ASCII newline byte (LF or CR).
func xafIsNl(cc int64) bool {
	return ((cc == 10) || (cc == 13))
}

// Advance from idx up to n while ASCII bytes satisfy the given effect-polymorphic byte predicate.
// !caps: !e
func xafScanLeftWhile(s string, idx int64, n int64, pred func(int64) bool) int64 {
	if (idx >= n) {
		return n
	} else if alTruthy(pred(alAt(s, idx))) {
		return xafScanLeftWhile(s, alWrap((idx + 1)), n, pred)
	} else {
		return idx
	}
}

// Retreat from end down to lo while preceding ASCII bytes satisfy the given effect-polymorphic byte predicate.
// !caps: !e
func xafScanRightWhile(s string, end int64, lo int64, pred func(int64) bool) int64 {
	if (end <= lo) {
		return lo
	} else if alTruthy(pred(alAt(s, alWrap((end - 1))))) {
		return xafScanRightWhile(s, alWrap((end - 1)), lo, pred)
	} else {
		return end
	}
}

// Advance past leading ASCII whitespace to find the first non-blank index.
func xafTrimLeft(s string, idx int64, n int64) int64 {
	return xafScanLeftWhile(s, idx, n, xafIsWs)
}

// Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
func xafTrimRight(s string, end int64, lo int64) int64 {
	return xafScanRightWhile(s, end, lo, xafIsWs)
}

// Strip leading and trailing ASCII whitespace from captured tool output.
func xafTrim(s string) string {
	n := alLen(s)
	lo := xafTrimLeft(s, 0, n)
	hi := xafTrimRight(s, n, lo)
	if (lo >= hi) {
		return ""
	} else {
		return alSub(s, lo, hi)
	}
}

// Test whether a substring appears anywhere in a string (used for output/axiom checks).
func xafContains(hay string, needle string) bool {
	return (stringFind(hay, needle, 0) >= 0)
}

// Truncate diagnostic output to a bounded prefix for compact failure reports.
func xafTrunc(s string, maxn int64) string {
	if (alLen(s) <= maxn) {
		return s
	} else {
		return alSub(s, 0, maxn)
	}
}

// Join a directory and relative filename with a single slash separator.
func xafPathJoin(dir string, name string) string {
	n := alLen(dir)
	if (n == 0) {
		return name
	} else if (alAt(dir, alWrap((n - 1))) == 47) {
		return alCat(dir, name)
	} else {
		return alCat(dir, "/", name)
	}
}

// Check that a path is a regular file (S_IFREG) with at least one execute mode bit set, failing closed on stat errors.
// !caps: (!fs-ro !try)
func xafExecutableP(path string) bool {
	sr := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	st := func() any { if (vecp(sr) && alEq(alAt(sr, 0), alSym("ok"))) { return alAt(sr, 1) }; return nil }()
	return ((!(st == nil)) && ((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 73) == 0)))
}

// Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// !caps: !io
func xafMsSince(t0 any) any {
	dt := (sysTimeNs() - t0)
	if (dt < 0) {
		return 0
	} else {
		return alDiv(dt, 1000000)
	}
}

// Tail-recursively parse unsigned base-10 ASCII digits in 61-bit fixnum range, returning nil on non-digits or overflow.
func xafParseUintLoop(s string, i int64, n int64, acc int64) *int64 {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			d := alWrap((c - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return nil
			} else {
				return xafParseUintLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		} else {
			panic("non-exhaustive")
		}
	}
}

// Parse a non-empty unsigned 61-bit decimal integer string for CLI flags and batch counts.
func xafParseUint(s string) *int64 {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		return xafParseUintLoop(s, 0, n, 0)
	}
}

// Return the element at a zero-based index in a list, or default if out of range.
func xafNthListOr[A any](xs []A, idx int64, default_ A) A {
	if (idx <= 0) {
		return alListHeadOr(xs, default_)
	} else if (xs == nil) {
		return default_
	} else {
		return xafNthListOr(alTail(xs), alWrap((idx - 1)), default_)
	}
}

// Return the element at a zero-based index in a list, or nil if out of range.
func xafNthList[A any](xs []A, idx int64) *A {
	if (xs == nil) {
		return nil
	} else if (idx <= 0) {
		return alSliceHeadOpt(xs)
	} else {
		return xafNthList(alTail(xs), alWrap((idx - 1)))
	}
}

// Tail-recursive accumulator helper counting elements in a list.
func xafListLenLoop[A any](xs []A, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		return xafListLenLoop(alTail(xs), alWrap((acc + 1)))
	}
}

// Compute the length of a list without deep call-stack growth.
func xafListLen[A any](xs []A) int64 {
	return xafListLenLoop(xs, 0)
}

// Deduplicate shadowed variables and retain only fix61-safe bindings for Lean-compatible generation.
func xafFilterFixVars(vars XafzVarList, seen XafzStrList, acc XafzVarList) XafzVarList {
	if (vars == nil) {
		return reverse(acc)
	} else {
		ent := alHead(vars)
		nm := alHead(ent)
		if alTruthy(member(nm, seen)) {
			return xafFilterFixVars(alTail(vars), seen, acc)
		} else {
			return xafFilterFixVars(
				alTail(vars),
				alCons(nm, seen),
				func() any { if alTruthy(alTail(ent)) { return alCons(ent, acc) }; return acc }(),
			)
		}
	}
}

// Step the deterministic 32-bit Xorshift PRNG (seeding 0 to a nonzero default) and return state + 31-bit value.
func xafRngNext(seed int64) (int64, int64) {
	s0 := (seed & 4294967295)
	s1 := func() any { if (s0 == 0) { return 2463534242 }; return s0 }()
	x1 := ((s1 ^ alWrap(alShl(s1, 13))) & 4294967295)
	x2 := (x1 ^ alShr(x1, 17))
	x3 := ((x2 ^ alWrap(alShl(x2, 5))) & 4294967295)
	return x3, (x3 & 2147483647)
}

// Sample a uniform integer in [0, n) from the pure Xorshift32 PRNG stream.
func xafRngRange(seed int64, n int64) (int64, int64) {
	s2, r := xafRngNext(seed)
	return s2, func() any { if (n <= 0) { return 0 }; return alMod(r, n) }()
}

// Select a random element from a list using the pure PRNG stream, returning default if empty.
func xafRngPickOr[A any](seed int64, xs []A, default_ A) (int64, A) {
	n := xafListLen(xs)
	s2, idx := xafRngRange(seed, n)
	return s2, xafNthListOr(xs, idx, default_)
}

// Select a random element from a list using the pure PRNG stream.
func xafRngPick[A any](seed int64, xs []A) (int64, *A) {
	n := xafListLen(xs)
	s2, idx := xafRngRange(seed, n)
	return s2, xafNthList(xs, idx)
}

// Pool of integer literals emphasizing zero, small values, and signed 61-bit fixnum extremes.
func xafIntBoundaryPool() XafzStrList {
	return []any{
		"0",
		"1",
		"-1",
		"2",
		"-3",
		"7",
		"42",
		"1000",
		"1152921504606846975",
		"-1152921504606846976",
	}
}

// Pool of small integer constants used for ADT leaves, struct fields, and stress parameters.
func xafSmallIntPool() XafzStrList {
	return []any{"0", "1", "-1", "2", "3", "5", "7", "11", "42", "100"}
}

// Map an index to a generic arbitrary-precision integer comparison operator.
func xafIntCmpOp(idx int64) string {
	return xafNthListOr([]any{"<", "<=", ">", ">=", "="}, idx, "<")
}

// Map an index to a fixnum-specialized comparison operator.
func xafFxCmpOp(idx int64) string {
	return xafNthListOr([]any{"fx<", "fx<=", "fx>", "fx>=", "fx="}, idx, "fx<")
}

// Map an index to a generic arbitrary-precision integer binary arithmetic operator.
func xafIntBinOp(idx int64) string {
	return xafNthListOr([]any{"+", "-", "*"}, idx, "+")
}

// Map an index to a fixnum-specialized binary arithmetic operator.
func xafFxBinOp(idx int64) string {
	return xafNthListOr([]any{"fx+", "fx-", "fx*"}, idx, "fx+")
}

// Map an index to a fixnum-specialized bitwise operator.
func xafFxBitOp(idx int64) string {
	return xafNthListOr([]any{"fxand", "fxor", "fxxor"}, idx, "fxand")
}

// Pool of valid shift counts within [0, 63] for fixnum left/right shift testing.
func xafShiftAmtPool() XafzStrList {
	return []any{"0", "1", "2", "3", "5", "7", "13", "31", "59"}
}

// Generate an integer expression leaf, picking an in-scope variable 50% of the time or a boundary constant.
func xafGenIntLeaf(seed int64, vars XafzVarList, fixOnly bool) (int64, string) {
	pool := func() any { if alTruthy(fixOnly) { return xafFilterFixVars(vars, nil, nil) }; return vars }()
	s2, k := xafRngRange(seed, 4)
	if ((!(pool == nil)) && (k < 2)) {
		s3, ent := xafRngPick(s2, pool)
		return s3, func() any { if (!(ent == nil)) { return alHead(ent) }; return "0" }()
	} else {
		return xafRngPickOr(s2, xafIntBoundaryPool(), "0")
	}
}

// Emit a binary `(op e1 e2)` node whose two operands are generated in order at depth-1, threading the PRNG
// seed and fresh-variable counter exactly like a hand-written pair of `xaf-gen-int-expr` binds.
// local
func xafMGenBinNode(seed int64, depth int64, vars XafzVarList, vid int64, fix bool, op string) (int64, int64, string) {
	s1, v1, e1 := xafGenIntExpr(seed, alWrap((depth - 1)), vars, vid, fix)
	s2, v2, e2 := xafGenIntExpr(s1, alWrap((depth - 1)), vars, v1, fix)
	return s2, v2, alCat("(", op, " ", e1, " ", e2, ")")
}

// Note: xa_lean.aln xal-fix61-expr-p accepts constants, fix-marked vars,
// fx* binary/unary ops, and (if ...) of fix61 exprs (never let/let*/cond/case inside fx args).
// Recursively synthesize a random integer/fixnum S-expression with arithmetic, div/mod, bitwise, shifts, unary -, cond, case, let, and shadowing let*.
func xafGenIntExpr(seed int64, depth int64, vars XafzVarList, vid int64, fixOnly bool) (int64, int64, string) {
	if (depth <= 0) {
		s2, leaf := xafGenIntLeaf(seed, vars, fixOnly)
		return s2, vid, leaf
	} else {
		s2, mode := xafRngRange(seed, func() any { if alTruthy(fixOnly) { return 9 }; return 13 }())
		if (mode == 0) {
			s3, leaf := xafGenIntLeaf(s2, vars, fixOnly)
			return s3, vid, leaf
		} else if ((mode == 1) || (mode == 2)) {
			s3, opIdx := xafRngRange(s2, 3)
			return xafMGenBinNode(
				s3,
				depth,
				vars,
				vid,
				fixOnly,
				func() any { if alTruthy(fixOnly) { return xafFxBinOp(opIdx) }; return xafIntBinOp(opIdx) }(),
			)
		} else if (mode == 3) {
			s3, opIdx := xafRngRange(s2, 5)
			cop := func() any { if alTruthy(fixOnly) { return xafFxCmpOp(opIdx) }; return xafIntCmpOp(opIdx) }()
			return xafzMGenChain(
				s3(vid),
				alWrap((depth - 1)),
				vars,
				fixOnly,
				c1(c2, t1, t2),
				s7(v5),
				alValues(s7, v5, alCat("(if (", cop, " ", c1, " ", c2, ") ", t1, " ", t2, ")")),
			)
		} else if (mode == 4) {
			s3, opIdx := xafRngRange(s2, 3)
			return xafMGenBinNode(s3, depth, vars, vid, true, xafFxBinOp(opIdx))
		} else if (mode == 5) {
			s3, opIdx := xafRngRange(s2, 3)
			return xafMGenBinNode(s3, depth, vars, vid, true, xafFxBitOp(opIdx))
		} else if (mode == 6) {
			s3, shDir := xafRngRange(s2, 2)
			s4, dynR := xafRngRange(s3, 2)
			op := func() any { if (shDir == 0) { return "fxshl" }; return "fxshr" }()
			s5, v2, e1 := xafGenIntExpr(s4, alWrap((depth - 1)), vars, vid, true)
			if (dynR == 0) {
				s6, amt := xafRngPickOr(s5, xafShiftAmtPool(), "0")
				return s6, v2, alCat("(", op, " ", e1, " ", amt, ")")
			} else {
				s6, leaf := xafGenIntLeaf(s5, vars, true)
				return s6, v2, alCat("(", op, " ", e1, " (fxand ", leaf, " 63))")
			}
		} else if (mode == 7) {
			s3, dmR := xafRngRange(s2, 2)
			op := func() any { if (dmR == 0) { return "fx/" }; return "fxmod" }()
			s4, v2, e1 := xafGenIntExpr(s3, alWrap((depth - 1)), vars, vid, true)
			s5, dleaf := xafGenIntLeaf(s4, vars, true)
			return s5, v2, alCat("(", op, " ", e1, " (if (fx= ", dleaf, " 0) 1 ", dleaf, "))")
		} else if (mode == 8) {
			op := func() any { if alTruthy(fixOnly) { return "fx-" }; return "-" }()
			s3, v2, e1 := xafGenIntExpr(s2, alWrap((depth - 1)), vars, vid, fixOnly)
			return s3, v2, alCat("(", op, " ", e1, ")")
		} else if (mode == 9) {
			dn := alCat("v", alStr(vid))
			vid1 := alWrap((vid + 1))
			s3, dmR := xafRngRange(s2, 2)
			op := func() any { if (dmR == 0) { return "/" }; return "mod" }()
			s4, v2, e1 := xafGenIntExpr(s3, alWrap((depth - 1)), vars, vid1, nil)
			s5, v3, d1 := xafGenIntExpr(s4, alWrap((depth - 1)), vars, v2, nil)
			return s5, v3, alCat("(let ((", dn, " ", d1, ")) (if (= ", dn, " 0) ", e1, " (", op, " ", e1, " ", dn, ")))")
		} else if (mode == 10) {
			cd := func() any { if (depth > 1) { return alWrap((depth - 2)) }; return 0 }()
			s3, op1 := xafRngRange(s2, 5)
			s4, op2 := xafRngRange(s3, 5)
			return xafzMGenChain(
				s4(vid),
				cd,
				vars,
				nil,
				c1(c2, t1, c3, c4, t2, t3),
				s11(v8),
				alValues(s11, v8, alCat("(cond ((", xafIntCmpOp(op1), " ", c1, " ", c2, ") ", t1, ") ", "((", xafIntCmpOp(op2), " ", c3, " ", c4, ") ", t2, ") ", "(t ", t3, "))")),
			)
		} else if (mode == 11) {
			cd := func() any { if (depth > 1) { return alWrap((depth - 2)) }; return 0 }()
			s3, v2, sc := xafGenIntExpr(s2, cd, vars, vid, true)
			return xafzMGenChain(
				s3(v2),
				cd,
				vars,
				nil,
				b0(b1, b2, b3),
				s7(v6),
				alValues(s7, v6, alCat("(case (fxand ", sc, " 3) (0 ", b0, ") (1 ", b1, ") (2 ", b2, ") (else ", b3, "))")),
			)
		} else {
			s3, kind := xafRngRange(s2, 2)
			if (kind == 0) {
				n1 := alCat("v", alStr(vid))
				n2 := alCat("v", alStr(alWrap((vid + 1))))
				vid2 := alWrap((vid + 2))
				s4, f1r := xafRngRange(s3, 2)
				s5, f2r := xafRngRange(s4, 2)
				f1 := (f1r == 0)
				f2 := (f2r == 0)
				s6, v3, e1 := xafGenIntExpr(s5, alWrap((depth - 1)), vars, vid2, f1)
				s7, v4, e2 := xafGenIntExpr(s6, alWrap((depth - 1)), vars, v3, f2)
				vars2 := alCons(alCons(n1, f1), alCons(alCons(n2, f2), vars))
				s8, v5, bd := xafGenIntExpr(s7, alWrap((depth - 1)), vars2, v4, nil)
				return s8, v5, alCat("(let ((", n1, " ", e1, ") (", n2, " ", e2, ")) ", bd, ")")
			} else {
				n1 := alCat("v", alStr(vid))
				vid1 := alWrap((vid + 1))
				s4, shR := xafRngRange(s3, 3)
				s5, f1r := xafRngRange(s4, 2)
				s6, f2r := xafRngRange(s5, 2)
				f1 := (f1r == 0)
				f2 := (f2r == 0)
				shad := ((shR == 0) && (!(vars == nil)))
				n2 := func() any { if alTruthy(shad) { return alHead(alHead(vars)) }; return alCat("v", alStr(vid1)) }()
				vid2 := func() any { if alTruthy(shad) { return vid1 }; return alWrap((vid1 + 1)) }()
				s7, v3, e1 := xafGenIntExpr(s6, alWrap((depth - 1)), vars, vid2, f1)
				vars1 := alCons(alCons(n1, f1), vars)
				s8, v4, e2 := xafGenIntExpr(s7, alWrap((depth - 1)), vars1, v3, f2)
				vars2 := alCons(alCons(n2, f2), vars1)
				s9, v5, bd := xafGenIntExpr(s8, alWrap((depth - 1)), vars2, v4, nil)
				return s9, v5, alCat("(let* ((", n1, " ", e1, ") (", n2, " ", e2, ")) ", bd, ")")
			}
		}
	}
}

// Synthesize a full typed integer/fixnum fuzz program (f-rec + f-help + fuzz-main) compatible with Lean 4 and AIR-eval oracles.
func xafGenIntProg(seed int64) (int64, string) {
	hvars := []any{alCons("a", true), alCons("b", true)}
	s1, rk := xafRngPickOr(seed, []any{"1", "2", "3", "5", "7"}, "1")
	s2, rnRaw := xafRngRange(s1, 8)
	s3, rinitRaw := xafRngRange(s2, 11)
	s4, v1, hbody := xafGenIntExpr(s3, 2, hvars, 0, nil)
	s5, v2, arg1 := xafGenIntExpr(s4, 2, nil, v1, true)
	s6, v3, arg2 := xafGenIntExpr(s5, 2, nil, v2, true)
	s7, _, mbody := xafGenIntExpr(s6, 3, nil, v3, nil)
	rn := alWrap((rnRaw + 1))
	src := stringJoin(
		[]any{
			"(def f-rec ((n i64) (acc i64)) -> i64",
			alCat("  (if (fx<= n 0) acc (f-rec (fx- n 1) (fx+ acc (fx* n ", rk, ")))))"),
			alCat("(def f-help ((a i64) (b i64)) ", hbody, ")"),
			alCat("(def fuzz-main () (+ (f-help ", arg1, " ", arg2, ") (+ (f-rec ", alStr(rn), " ", alStr(rinitRaw), ") ", mbody, ")))"),
		},
		"\n",
	)
	return s7, src
}

// Recursively synthesize a random FTree ADT literal up to the requested nesting depth.
func xafGenFtree(seed int64, depth int64) (int64, string) {
	if (depth <= 0) {
		s2, kind := xafRngRange(seed, 3)
		if (kind == 0) {
			return s2, "(FZero)"
		} else {
			s3, c := xafRngPickOr(s2, xafSmallIntPool(), "0")
			return s3, alCat("(FLeaf ", c, ")")
		}
	} else {
		s2, kind := xafRngRange(seed, 4)
		if (kind == 0) {
			return s2, "(FZero)"
		} else if (kind == 1) {
			s3, c := xafRngPickOr(s2, xafSmallIntPool(), "0")
			return s3, alCat("(FLeaf ", c, ")")
		} else {
			s3, l := xafGenFtree(s2, alWrap((depth - 1)))
			s4, r := xafGenFtree(s3, alWrap((depth - 1)))
			return s4, alCat("(FNode ", l, " ", r, ")")
		}
	}
}

// Synthesize an ADT/struct/nested-match fuzz program exercising FTree constructors, FPair updates, and wildcards.
func xafGenAdtProg(seed int64) (int64, string) {
	s2, w1 := xafRngPickOr(seed, xafSmallIntPool(), "0")
	s3, w2 := xafRngPickOr(s2, xafSmallIntPool(), "0")
	s4, w3 := xafRngPickOr(s3, xafSmallIntPool(), "0")
	s5, w4 := xafRngPickOr(s4, xafSmallIntPool(), "0")
	s6, t1 := xafGenFtree(s5, 3)
	s7, t2 := xafGenFtree(s6, 2)
	s8, wildKind := xafRngRange(s7, 2)
	s9, useUpdate := xafRngRange(s8, 2)
	wildTok := func() any { if (wildKind == 0) { return "_" }; return "t" }()
	pExpr := func() any { if (useUpdate == 0) { return alCat("(make-fpair ", w1, " ", w2, ")") }; return alCat("(fpair-with-a (make-fpair ", w1, " ", w2, ") ", w3, ")") }()
	src := stringJoin(
		[]any{
			"(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
			"(struct FPair (a i64) (b i64))",
			"(def eval-ft ((tr FTree)) -> i64",
			"  (match tr",
			alCat("    ((FZero) ", w1, ")"),
			"    ((FLeaf v) v)",
			alCat("    ((FNode (FLeaf x) (FLeaf y)) (+ ", w2, " (+ x y)))"),
			alCat("    ((FNode (FLeaf x) _) (+ ", w3, " x))"),
			"    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
			"(def mix-fp ((p FPair) (k i64)) -> i64",
			"  (+ (fpair-a p) (+ (fpair-b p) k)))",
			"(def nested-chk ((tr FTree)) -> i64",
			"  (match tr",
			alCat("    ((FNode (FNode (FLeaf a) _) _) (+ a ", w4, "))"),
			"    ((FNode _ (FLeaf b)) b)",
			"    ((FLeaf v) v)",
			alCat("    (", wildTok, " ", w1, ")))"),
			"(def fuzz-main () -> i64",
			alCat("  (let* ((tr1 ", t1, ")"),
			alCat("         (tr2 ", t2, ")"),
			alCat("         (fp ", pExpr, "))"),
			"    (+ (eval-ft tr1) (+ (nested-chk tr2) (mix-fp fp (eval-ft tr2))))))",
		},
		"\n",
	)
	return s9, src
}

// Synthesize a -O2 stress program covering lexical shadowing, closure capture, FBIP vector loops, aliasing, real XMM/GPR LICM hoisting, and LICM hygiene bailout.
// Avoids reserved __xa_licm_0 naming when generating programs destined for the JIT batch harness.
func xafGenO2StressProgEx(seed int64, forJit bool) (int64, string) {
	s2, nRaw := xafRngRange(seed, 20)
	s3, itRaw := xafRngRange(s2, 35)
	s4, k1 := xafRngPickOr(s3, xafSmallIntPool(), "0")
	s5, k2 := xafRngPickOr(s4, xafSmallIntPool(), "0")
	s6, k3 := xafRngPickOr(s5, xafSmallIntPool(), "0")
	s7, licmN := xafRngRange(s6, 15)
	vlen := alWrap((8 + nRaw))
	iters := alWrap((12 + itRaw))
	ln := alWrap((3 + licmN))
	guardVar := func() any { if alTruthy(forJit) { return "licm-tmp" }; return "__xa_licm_0" }()
	src := stringJoin(
		[]any{
			"(def- o2-let-shad ((x i64) (y i64) (z i64) g)",
			"  (let ((a (cons x y)) (fx+ g))",
			"    (fx+ (fx+ x y) (fx+ (car a) z))))",
			"(def- o2-let-clo ((x i64) (k i64))",
			"  (let* ((a (cons x k))",
			"         (f (let ((c (car a))) (lambda (u) (+ u c))))",
			"         (k (fx+ k 7)))",
			"    (list (funcall f k) (cdr a))))",
			"(def- o2-iv-loop ((i i64) (n i64) (v i64-vec) (m i64)) -> i64-vec",
			"  (if (fx>= i n) v",
			"    (o2-iv-loop (fx+ i 1) n (i64-vec-set v (fxmod i m) (fx+ i 1)) m)))",
			"(def- o2-fv-loop ((i i64) (n i64) (v f64-vec) (m i64)) -> f64-vec",
			"  (if (fx>= i n) v",
			"    (o2-fv-loop (fx+ i 1) n (f64-vec-set v (fxmod i m) (f64 (fx+ i 2))) m)))",
			"(def- o2-vv-loop ((i i64) (n i64) (v vec) (m i64)) -> vec",
			"  (if (fx>= i n) v",
			"    (o2-vv-loop (fx+ i 1) n (vec-set v (fxmod i m) (fx+ i 3)) m)))",
			"(def- o2-mk-f64-list ((n i64) (acc list)) -> list",
			"  (if (fx<= n 0) acc (o2-mk-f64-list (fx- n 1) (cons (f64 1) acc))))",
			"(def- o2-vec-sum ((v vec) (i i64) (n i64) (acc i64)) -> i64",
			"  (if (fx>= i n) acc (o2-vec-sum v (fx+ i 1) n (fx+ acc (vec-ref v i)))))",
			"(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
			"  (if (fx<= n 0) (f64->int a)",
			"    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
			"(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
			"  (if (fx>= i n) acc",
			"    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
			"(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
			"  (if (fx<= n 0) (f64->int a)",
			alCat("    (let ((", guardVar, " (f64+ a (f64 1))))"),
			alCat("      (o2-licm-guard (f64+ (f64- (f64+ ", guardVar, " ", guardVar, ") a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))"),
			"(def fuzz-main ()",
			alCat("  (let* ((sh (o2-let-shad ", k1, " ", k2, " ", k3, " (lambda (u v) (+ u (* v 2)))))"),
			alCat("         (cl (o2-let-clo ", k1, " ", k2, "))"),
			alCat("         (iv0 (i64-vec-make ", alStr(vlen), " 5))"),
			alCat("         (iv1 (o2-iv-loop 0 ", alStr(iters), " iv0 ", alStr(vlen), "))"),
			alCat("         (fv0 (f64-vec-from-list (o2-mk-f64-list ", alStr(vlen), " nil)))"),
			alCat("         (fv1 (o2-fv-loop 0 ", alStr(iters), " fv0 ", alStr(vlen), "))"),
			"         (vv0 (vec 0 0 0 0 0 0 0 0))",
			alCat("         (vv1 (o2-vv-loop 0 ", alStr(iters), " vv0 8))"),
			"         (al0 (i64-vec-make 4 7))",
			"         (al1 (o2-iv-loop 0 4 al0 4))",
			alCat("         (lh (o2-licm-hoist (f64 0) (f64 ", k1, ") (f64 ", k2, ") ", alStr(ln), "))"),
			alCat("         (lg (o2-licm-gpr 0 ", alStr(ln), " ", k3, " iv1 0))"),
			alCat("         (lgr (o2-licm-guard (f64 0) (f64 ", k1, ") (f64 ", k2, ") ", alStr(ln), ")))"),
			"    (list sh cl (i64-vec-sum iv1) (f64->int (f64-vec-sum fv1))",
			"          (o2-vec-sum vv1 0 8 0) (i64-vec-ref al0 0) (i64-vec-ref al1 0) lh lg lgr)))",
		},
		"\n",
	)
	return s7, src
}

// Synthesize the default AOT -O2 stress program (including __xa_licm_0 collision testing).
func xafGenO2StressProg(seed int64) (int64, string) {
	return xafGenO2StressProgEx(seed, nil)
}

// Pool of out-of-bounds and fixnum-extreme indices for adversarial bounds-check fuzzing.
func xafAdvOobPool() XafzStrList {
	return []any{"1000", "-1000", "99", "-99", "1152921504606846975", "-1152921504606846976"}
}

// Pool of ill-typed runtime values used to provoke dynamic type-tag errors under xa-try.
func xafAdvBadPool() XafzStrList {
	return []any{"0", "nil", "t", "(vec 1 2)", "'(1 2)", "(f64 1)"}
}

// Synthesize one adversarial xa-try check probing OOB indexing or wrong-type string/vector operations.
func xafAdvPickOne(seed int64, idx int64) (int64, string) {
	s2, oob := xafRngPickOr(seed, xafAdvOobPool(), "1000")
	s3, bad := xafRngPickOr(s2, xafAdvBadPool(), "0")
	s4, kind := xafRngRange(s3, 14)
	expr := func() any {
		__xar_case_k := kind
		switch __xar_case_k {
		case 0:
			return alCat("(adv-err-p (xa-try (lambda () (string-ref \"a\" ", oob, "))))")
		case 1:
			return alCat("(adv-err-p (xa-try (lambda () (char-code-at \"abc\" ", oob, "))))")
		case 2:
			return alCat("(adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) ", oob, "))))")
		case 3:
			return alCat("(adv-err-p (xa-try (lambda () (i64-vec-ref (i64-vec-make 2 7) ", oob, "))))")
		case 4:
			return alCat("(adv-err-p (xa-try (lambda () (f64-vec-ref (f64-vec-from-list (list (f64 1) (f64 1))) ", oob, "))))")
		case 5:
			return alCat("(stringp (substring \"abc\" ", oob, " 2))")
		case 6:
			return alCat("(adv-err-p (xa-try (lambda () (string-ref (adv-dyn ", bad, ") 0))))")
		case 7:
			return alCat("(adv-err-p (xa-try (lambda () (substring (adv-dyn ", bad, ") 0 1))))")
		case 8:
			return alCat("(adv-err-p (xa-try (lambda () (string-length (adv-dyn ", bad, ")))))")
		case 9:
			return alCat("(adv-err-p (xa-try (lambda () (char-code (adv-dyn ", bad, ")))))")
		case 10:
			return alCat("(adv-err-p (xa-try (lambda () (string-downcase (adv-dyn ", bad, ")))))")
		case 11:
			return alCat("(adv-err-p (xa-try (lambda () (string-append (adv-dyn ", bad, ") \"x\"))))")
		case 12:
			return alCat("(adv-err-p (xa-try (lambda () (string-eq-at (adv-dyn ", bad, ") 0 \"a\"))))")
		default:
			return alCat("(adv-err-p (xa-try (lambda () (string-find (adv-dyn ", bad, ") \"a\" 0))))")
		}
	}()
	return s4, expr
}

// Generate a list of k adversarial safety check expressions for a single fuzz program.
func xafAdvGenList(seed int64, k int64, acc XafzStrList) (int64, XafzStrList) {
	if (k <= 0) {
		return seed, reverse(acc)
	} else {
		s2, e := xafAdvPickOne(seed, k)
		return xafAdvGenList(s2, alWrap((k - 1)), alCons(e, acc))
	}
}

// Synthesize a !try adversarial safety program pairing mandatory core probes with randomized OOB/type checks.
func xafGenAdvProg(seed int64) (int64, string) {
	s2, checks := xafAdvGenList(seed, 7, nil)
	allChks := alCons("(adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))", alCons("(adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))", alCons("(adv-err-p (xa-try (lambda () (symbol-to-string (adv-dyn 0)))))", alCons("(adv-err-p (xa-try (lambda () (string-to-number (adv-dyn 0)))))", checks))))
	src := stringJoin(
		[]any{
			"(def adv-dyn (x) x)",
			"(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
			"(def fuzz-main () !try",
			alCat("  (list ", stringJoin(allChks, " "), "))"),
		},
		"\n",
	)
	return s2, src
}

// Pool of large f64 factors whose product overflows fixnum into BigInt during f64->int conversion.
func xafBigF64MulPool() XafzStrList {
	return []any{
		"1500000000",
		"2000000000",
		"2500000000",
		"3000000000",
		"4000000000",
		"-2000000000",
		"-3000000000",
	}
}

// Pool of small prime multipliers for closure and multi-value stress expressions.
func xafSmallCoefPool() XafzStrList {
	return []any{"2", "3", "5", "7", "11"}
}

// First disjoint pool of string keys for HAMT map put/get/del stress.
func xafStrKeyPoolA() XafzStrList {
	return []any{"\"ka\"", "\"alpha\"", "\"k0\"", "\"red\""}
}

// Second disjoint pool of string keys for HAMT map put/get/del stress.
func xafStrKeyPoolB() XafzStrList {
	return []any{"\"kb\"", "\"beta\"", "\"k1\"", "\"blue\""}
}

// Third disjoint pool of string keys for HAMT map put/get/del stress.
func xafStrKeyPoolC() XafzStrList {
	return []any{"\"kc\"", "\"gamma\"", "\"k2\"", "\"green\""}
}

// First disjoint pool of integer keys for HAMT map put/get/del stress.
func xafIntKeyPoolA() XafzStrList {
	return []any{"-7", "-3", "101", "505"}
}

// Second disjoint pool of integer keys for HAMT map put/get/del stress.
func xafIntKeyPoolB() XafzStrList {
	return []any{"77", "202", "999", "-42"}
}

// Synthesize a comprehensive stress program targeting builtin shadowing, closures, multi-values, HAMT maps, f64->int BigInt, and GC64K TCO.
func xafGenJitStressProg(seed int64) (int64, string) {
	s1, k1 := xafRngPickOr(seed, xafSmallIntPool(), "0")
	s2, k2 := xafRngPickOr(s1, xafSmallIntPool(), "0")
	s3, k3 := xafRngPickOr(s2, xafSmallIntPool(), "0")
	s4, c1 := xafRngPickOr(s3, xafSmallCoefPool(), "2")
	s5, c2 := xafRngPickOr(s4, xafSmallCoefPool(), "2")
	s6, c3 := xafRngPickOr(s5, xafSmallCoefPool(), "2")
	s7, sk1 := xafRngPickOr(s6, xafStrKeyPoolA(), "\"ka\"")
	s8, sk2 := xafRngPickOr(s7, xafStrKeyPoolB(), "\"kb\"")
	s9, sk3 := xafRngPickOr(s8, xafStrKeyPoolC(), "\"kc\"")
	s10, ik1 := xafRngPickOr(s9, xafIntKeyPoolA(), "-7")
	s11, ik2 := xafRngPickOr(s10, xafIntKeyPoolB(), "77")
	s12, bigMul := xafRngPickOr(s11, xafBigF64MulPool(), "1500000000")
	s13, mvRaw := xafRngRange(s12, 12)
	s14, itRaw := xafRngRange(s13, 141)
	s15, topShKind := xafRngRange(s14, 2)
	s16, biShKind := xafRngRange(s15, 2)
	mvN := alWrap((4 + mvRaw))
	tcoIters := alWrap((120 + itRaw))
	topShDef := func() any { if (topShKind == 0) { return "(def i64-vec-len (x) (cat \"sh:\" (str x)))" }; return "(def i64-vec-len (x) (list \"sh\" x (+ x 1)))" }()
	biClo := func() any { if (biShKind == 0) { return alCat("(lambda (v) (cat \"v:\" (str (+ (* v ", c1, ") ", c2, "))))") }; return alCat("(lambda (v) (+ (* v ", c1, ") ", c2, "))") }()
	src := stringJoin(
		[]any{
			topShDef,
			alCat("(def error (x) (if (numberp x) (+ x ", k1, ") 0))"),
			"(def- f-id (v) v)",
			"(def f-typed-id ((n int)) -> int n)",
			"(def f-shad-bi (vec-len x) (vec-len x))",
			"(def f-shad-fx (fx+ x y) (fx+ x y))",
			"(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
			"(def- f-mv2 ((a i64) (b i64))",
			"  (values (+ a b) (- a b)))",
			"(def- f-mv3 ((n i64) (s i64) (p i64))",
			"  (if (fx<= n 0)",
			"    (values s p (+ s p))",
			alCat("    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n ", c2, ")))))"),
			"(def- f-mk-clo ((base i64) (mult i64))",
			"  (let ((tag (cons base mult)))",
			"    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
			"(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
			"  (if (fx>= i n)",
			"    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
			"    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
			"           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
			"           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
			"      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
			"(def fuzz-main ()",
			alCat("  (bind (mv-a mv-b) (f-mv2 ", k1, " ", k2, ")"),
			alCat("    (bind (mv-s mv-p mv-t) (f-mv3 ", alStr(mvN), " mv-a mv-b)"),
			alCat("      (let* ((sh-top (f-id (i64-vec-len ", k2, ")))"),
			alCat("             (sh-err (if nil \"dead\" (error ", k3, ")))"),
			alCat("             (sh-bi (f-shad-bi ", biClo, " ", k1, "))"),
			alCat("             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v ", c3, "))) ", k2, " ", k3, "))"),
			alCat("             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id ", k2, ")))"),
			alCat("             (clo (f-mk-clo ", k1, " ", c2, "))"),
			alCat("             (fc1 (funcall clo ", k2, " ", k3, "))"),
			alCat("             (fc2 (apply clo (list ", k3, " ", k1, ")))"),
			alCat("             (m0 (map ", sk1, " ", k1, " ", ik1, " ", k2, "))"),
			alCat("             (m1 (put (put m0 ", sk2, " ", k3, ") ", ik2, " (+ ", k1, " ", k2, ")))"),
			alCat("             (m2 (del m1 ", sk1, "))"),
			alCat("             (m3 (put (del m2 ", ik1, ") ", sk3, " (+ ", k2, " ", k3, ")))"),
			alCat("             (m-res (list (get m0 ", sk1, ") (has m2 ", sk1, ") (has m1 ", sk1, ")"),
			alCat("                          (get m3 ", sk2, ") (get m3 ", sk3, ") (has m3 ", ik1, ")"),
			alCat("                          (get m3 ", ik2, ") (len m3)))"),
			alCat("             (fi-sm (f64->int (f64+ (f64 ", k1, ") (f64* (f64 ", k2, ") (f64 ", c3, ")))))"),
			alCat("             (ii-sm (int (f64- (f64 ", k3, ") (f64 ", k1, "))))"),
			alCat("             (fb-big (f64* (f64 1000000000) (f64 ", bigMul, ")))"),
			"             (bi1 (f64->int fb-big))",
			"             (bi2 (int fb-big))",
			alCat("             (bi-res (list bi1 (+ bi1 ", k1, ") bi2 (- bi2 ", k2, ") (+ bi1 bi2)))"),
			alCat("             (tco-res (f-gc-tco 0 ", alStr(tcoIters), " nil (vec 0 0 0 0) (map) 0)))"),
			"        (list sh-top sh-err sh-bi sh-fx sh-fx2",
			"              (list mv-a mv-b mv-s mv-p mv-t)",
			"              (list fc1 fc2) m-res",
			"              (list fi-sm ii-sm) bi-res tco-res)))))",
		},
		"\n",
	)
	return s16, src
}

// Synthesize a randomized Wave-2 fuzz program covering module/import, generic data/struct, !unique, contracts, match :when/or, defmacro, packed vectors, f64 NaN/Inf, catch-return, and !actors.
func xafGenWave2Prog(seed int64) (int64, string) {
	s1, k1Raw := xafRngRange(seed, 25)
	s2, k2Raw := xafRngRange(s1, 20)
	s3, bvRaw := xafRngRange(s2, 30)
	s4, thRaw := xafRngRange(s3, 20)
	s5, bkind := xafRngRange(s4, 3)
	s6, cr1Raw := xafRngRange(s5, 12)
	s7, cr2Raw := xafRngRange(s6, 12)
	s8, actRaw := xafRngRange(s7, 50)
	s9, u8Raw := xafRngRange(s8, 100)
	s10, i32Raw := xafRngRange(s9, 25)
	s11, f32Raw := xafRngRange(s10, 5)
	k1 := alWrap((k1Raw + 1))
	k2 := alWrap((k2Raw + 1))
	bv := alWrap((bvRaw + 1))
	th := alWrap((thRaw + 1))
	boxExpr := func() any {
		__xar_case_k := bkind
		switch __xar_case_k {
		case 0:
			return "(WEmpty)"
		case 1:
			return alCat("(WFull ", alStr(bv), ")")
		default:
			return alCat("(WAlt ", alStr(bv), ")")
		}
	}()
	actV := alWrap((actRaw + 1))
	i32V := alWrap((i32Raw - 10))
	f32V := alWrap((f32Raw + 1))
	src := stringJoin(
		[]any{
			"(module w2m",
			"  (export add-k mk-pair)",
			"  (def add-k ((x i64) (k i64)) -> i64",
			"    (requires (>= k 0))",
			"    (ensures (>= result x))",
			"    (+ x k))",
			"  (def mk-pair ((v i64)) -> (list i64)",
			"    (list v (+ v 1))))",
			"(import w2m :as wm)",
			"(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
			"(struct (WPair a b) (fst a) (snd b))",
			"(defmacro w2-twice (x)",
			"  `(let ((g# ,x)) (+ g# g#)))",
			"(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
			"  (if (fx>= i n) v",
			"    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
			"      (w2-uniq-sum v2 (fx+ i 1) n))))",
			"(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
			"  (vec-set v 0 (+ (vec-ref v 0) d)))",
			"(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
			"  (match b",
			"    ((WEmpty) -1)",
			"    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
			"    ((or (WFull x) (WAlt x)) x)))",
			"(def w2-catch ((n i64)) -> i64",
			"  (catch-return",
			"    (if (> n 5) (return-val (* n 3)) nil)",
			"    (+ n 1)))",
			"(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
			"  (send parent (+ x 100)))",
			"(def fuzz-main () !actors",
			alCat("  (let* ((m1 (wm/add-k ", alStr(k1), " ", alStr(k2), "))"),
			alCat("         (m2 (car (wm/mk-pair ", alStr(k1), ")))"),
			alCat("         (p (make-wpair ", alStr(k1), " ", alStr(k2), "))"),
			alCat("         (mg1 (w2-match-guard ", boxExpr, " ", alStr(th), "))"),
			alCat("         (mg2 (w2-match-guard (WAlt ", alStr(alWrap((th + 5))), ") ", alStr(th), "))"),
			alCat("         (mc (w2-twice ", alStr(k2), "))"),
			"         ((uv0 !i64-vec) (i64-vec-make 4 0))",
			"         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
			alCat("         ((pv0 (!vec i64)) (vec ", alStr(k1), " ", alStr(k2), "))"),
			alCat("         ((pv1 (!vec i64)) (w2-uniq-bump pv0 ", alStr(k2), "))"),
			alCat("         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 ", alStr(f32V), ")))"),
			alCat("         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 ", alStr(i32V), "))"),
			alCat("         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 ", alStr(u8Raw), "))"),
			"         (inf (f64/ (f64 1) (f64 0)))",
			"         (ninf (f64/ (f64 -1) (f64 0)))",
			"         (nan (f64/ (f64 0) (f64 0)))",
			"         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
			"                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
			alCat("         (cr (list (w2-catch ", alStr(cr1Raw), ") (w2-catch ", alStr(cr2Raw), ")))"),
			alCat("         (w (spawn w2-act-worker (list (self) ", alStr(actV), ")))"),
			"         (ar (recv)))",
			"    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mc",
			"          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
			"          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))",
		},
		"\n",
	)
	return s11, src
}

// Return curated regression cases 0-3 covering fixnum/BigInt boundaries, ADTs/structs, -O2 stress, and safety traps.
// local
func xafCuratedCasesCore() XafzCuratedList {
	return []any{
		[]any{
			0,
			"curated-int-boundary",
			stringJoin(
				[]any{
					"(def f-help ((a i64) (b i64)) -> i64",
					"  (if (fx< a b) (fx+ a 1) (fx- b 1)))",
					"(def fuzz-main ()",
					"  (let* ((x 1152921504606846975)",
					"         (y (- 0 1152921504606846976))",
					"         (z (fx+ x 1)))",
					"    (+ (+ x y) (+ z (f-help x 0)))))",
				},
				"\n",
			),
		},
		[]any{
			1,
			"curated-adt-struct",
			stringJoin(
				[]any{
					"(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
					"(struct FPair (a i64) (b i64))",
					"(def eval-ft ((tr FTree)) -> i64",
					"  (match tr",
					"    ((FZero) 0)",
					"    ((FLeaf v) v)",
					"    ((FNode (FLeaf x) (FLeaf y)) (+ x y))",
					"    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
					"(def fuzz-main () -> i64",
					"  (let ((p (fpair-with-a (make-fpair 10 20) 30))",
					"        (tr (FNode (FLeaf 7) (FNode (FLeaf 8) (FZero)))))",
					"    (match tr",
					"      ((FNode (FLeaf a) (FNode (FLeaf b) _)) (+ (+ a b) (+ (fpair-a p) (fpair-b p))))",
					"      (t (eval-ft tr)))))",
				},
				"\n",
			),
		},
		[]any{
			2,
			"curated-o2-stress",
			stringJoin(
				[]any{
					"(def- o2-shad ((x i64) (y i64) (z i64) g)",
					"  (let ((a (cons x y)) (fx+ g))",
					"    (fx+ (fx+ x y) (fx+ (car a) z))))",
					"(def- o2-iv ((i i64) (n i64) (v i64-vec)) -> i64-vec",
					"  (if (fx>= i n) v (o2-iv (fx+ i 1) n (i64-vec-set v i (fx* i 2)))))",
					"(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
					"  (if (fx<= n 0) (f64->int a)",
					"    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
					"(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
					"  (if (fx>= i n) acc",
					"    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
					"(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
					"  (if (fx<= n 0) (f64->int a)",
					"    (let ((__xa_licm_0 (f64+ a (f64 1))))",
					"      (o2-licm-guard (f64+ (f64- (f64+ __xa_licm_0 __xa_licm_0) a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))",
					"(def fuzz-main ()",
					"  (let ((v (o2-iv 0 10 (i64-vec-make 10 0))))",
					"    (list (o2-shad 3 4 5 (lambda (u v) (+ u (* v 2)))) (i64-vec-sum v)",
					"          (o2-licm-hoist (f64 0) (f64 3) (f64 5) 4)",
					"          (o2-licm-gpr 0 6 3 v 0)",
					"          (o2-licm-guard (f64 0) (f64 3) (f64 5) 4))))",
				},
				"\n",
			),
		},
		[]any{
			3,
			"curated-adv-safety",
			stringJoin(
				[]any{
					"(def adv-dyn (x) x)",
					"(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
					"(def fuzz-main () !try",
					"  (list",
					"    (adv-err-p (xa-try (lambda () (string-ref \"a\" 1000))))",
					"    (adv-err-p (xa-try (lambda () (string-ref \"a\" -1000))))",
					"    (adv-err-p (xa-try (lambda () (string-ref (adv-dyn 0) 0))))",
					"    (adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))",
					"    (adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))",
					"    (adv-err-p (xa-try (lambda () (substring (adv-dyn 0) 0 1))))",
					"    (adv-err-p (xa-try (lambda () (char-code-at \"abc\" 99))))",
					"    (adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) 9))))))",
				},
				"\n",
			),
		},
	}
}

// Return curated regression case 4 covering closures, builtin shadowing, HAMT maps, multi-value returns, and GC64K TCO.
// local
func xafCuratedCasesJit() XafzCuratedList {
	return []any{
		[]any{
			4,
			"curated-jit-shadow-hamt-mv",
			stringJoin(
				[]any{
					"(def i64-vec-len (x) (cat \"sh:\" (str x)))",
					"(def error (x) (if (numberp x) (+ x 11) 0))",
					"(def- f-id (v) v)",
					"(def f-typed-id ((n int)) -> int n)",
					"(def f-shad-bi (vec-len x) (vec-len x))",
					"(def f-shad-fx (fx+ x y) (fx+ x y))",
					"(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
					"(def- f-mv2 ((a i64) (b i64)) (values (+ a b) (- a b)))",
					"(def- f-mv3 ((n i64) (s i64) (p i64))",
					"  (if (fx<= n 0) (values s p (+ s p))",
					"    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n 3)))))",
					"(def- f-mk-clo ((base i64) (mult i64))",
					"  (let ((tag (cons base mult)))",
					"    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
					"(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
					"  (if (fx>= i n)",
					"    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
					"    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
					"           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
					"           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
					"      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
					"(def fuzz-main ()",
					"  (bind (mv-a mv-b) (f-mv2 17 5)",
					"    (bind (mv-s mv-p mv-t) (f-mv3 10 mv-a mv-b)",
					"      (let* ((sh-top (f-id (i64-vec-len 42)))",
					"             (sh-err (if nil \"dead\" (error 9)))",
					"             (sh-bi (f-shad-bi (lambda (v) (cat \"v:\" (str (+ v 5)))) 7))",
					"             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v 3))) 4 6))",
					"             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id 7)))",
					"             (clo (f-mk-clo 10 3))",
					"             (fc1 (funcall clo 4 5))",
					"             (fc2 (apply clo (list 6 7)))",
					"             (m0 (map \"alpha\" 10 -7 20))",
					"             (m1 (put (put m0 \"beta\" 30) 202 40))",
					"             (m2 (del m1 \"alpha\"))",
					"             (m3 (put (del m2 -7) \"gamma\" 50))",
					"             (m-res (list (get m0 \"alpha\") (has m2 \"alpha\") (has m1 \"alpha\")",
					"                          (get m3 \"beta\") (get m3 \"gamma\") (has m3 -7)",
					"                          (get m3 202) (len m3)))",
					"             (fi-sm (f64->int (f64+ (f64 7) (f64* (f64 11) (f64 3)))))",
					"             (ii-sm (int (f64- (f64 42) (f64 17))))",
					"             (fb-big (f64* (f64 1000000000) (f64 2000000000)))",
					"             (bi1 (f64->int fb-big))",
					"             (bi2 (int fb-big))",
					"             (bi-res (list bi1 (+ bi1 1) bi2 (+ bi2 2) (+ bi1 bi2)))",
					"             (tco-res (f-gc-tco 0 180 nil (vec 0 0 0 0) (map) 0)))",
					"        (list sh-top sh-err sh-bi sh-fx sh-fx2",
					"              (list mv-a mv-b mv-s mv-p mv-t)",
					"              (list fc1 fc2) m-res",
					"              (list fi-sm ii-sm) bi-res tco-res)))))",
				},
				"\n",
			),
		},
	}
}

// Return curated regression case 5 covering Wave-2 modules, generics, !unique, contracts, macros, packed vecs, and actors.
// local
func xafCuratedCasesWave2() XafzCuratedList {
	return []any{
		[]any{
			5,
			"curated-wave2",
			stringJoin(
				[]any{
					"(module w2m",
					"  (export add-k mk-pair)",
					"  (def add-k ((x i64) (k i64)) -> i64",
					"    (requires (>= k 0))",
					"    (ensures (>= result x))",
					"    (+ x k))",
					"  (def mk-pair ((v i64)) -> (list i64)",
					"    (list v (+ v 1))))",
					"(import w2m :as wm)",
					"(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
					"(struct (WPair a b) (fst a) (snd b))",
					"(defmacro w2-twice (x)",
					"  `(let ((g# ,x)) (+ g# g#)))",
					"(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
					"  (if (fx>= i n) v",
					"    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
					"      (w2-uniq-sum v2 (fx+ i 1) n))))",
					"(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
					"  (vec-set v 0 (+ (vec-ref v 0) d)))",
					"(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
					"  (match b",
					"    ((WEmpty) -1)",
					"    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
					"    ((or (WFull x) (WAlt x)) x)))",
					"(def w2-catch ((n i64)) -> i64",
					"  (catch-return",
					"    (if (> n 5) (return-val (* n 3)) nil)",
					"    (+ n 1)))",
					"(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
					"  (send parent (+ x 100)))",
					"(def fuzz-main () !actors",
					"  (let* ((m1 (wm/add-k 10 5))",
					"         (m2 (car (wm/mk-pair 7)))",
					"         (p (make-wpair 3 4))",
					"         (mg1 (w2-match-guard (WFull 20) 10))",
					"         (mg2 (w2-match-guard (WAlt 5) 10))",
					"         (mg3 (w2-match-guard (WEmpty) 10))",
					"         (mc (w2-twice 6))",
					"         ((uv0 !i64-vec) (i64-vec-make 4 0))",
					"         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
					"         ((pv0 (!vec i64)) (vec 10 20))",
					"         ((pv1 (!vec i64)) (w2-uniq-bump pv0 5))",
					"         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 2)))",
					"         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 5))",
					"         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 25))",
					"         (inf (f64/ (f64 1) (f64 0)))",
					"         (ninf (f64/ (f64 -1) (f64 0)))",
					"         (nan (f64/ (f64 0) (f64 0)))",
					"         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
					"                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
					"         (cr (list (w2-catch 10) (w2-catch 3)))",
					"         (w (spawn w2-act-worker (list (self) 23)))",
					"         (ar (recv)))",
					"    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mg3 mc",
					"          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
					"          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))",
				},
				"\n",
			),
		},
	}
}

// Return the 6 deterministic curated regression programs run under --self-test across all generator families.
func xafCuratedCases() XafzCuratedList {
	return append(xafCuratedCasesCore(), append(xafCuratedCasesJit(), xafCuratedCasesWave2()))
}

// Locate an executable Lean 4 binary from an explicit path (failing closed without fallback) or owner-verified host installs/PATH.
// !caps: (!fs-ro !exec !try)
func xafResolveLean(explicit *string) *string {
	if (!(explicit == nil)) {
		if alTruthy(xafExecutableP(explicit)) {
			return explicit
		} else {
			panic("non-exhaustive")
		}
	} else {
		shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac"
		ex := sysExec([]any{"/bin/sh", "-c", shCmd}, "")
		found := func() any { if (nth(0, ex) == 0) { return xafTrim(nth(1, ex)) }; return "" }()
		if ((alLen(found) > 0) && alTruthy(xafExecutableP(found))) {
			return found
		} else if alTruthy(xafExecutableP("/usr/local/bin/lean")) {
			return "/usr/local/bin/lean"
		} else if alTruthy(xafExecutableP("/usr/bin/lean")) {
			return "/usr/bin/lean"
		} else {
			return nil
		}
	}
}

// Execute a subprocess under a bounded wall timeout and classify exit codes into ok output, timeout, failure, or signal crash.
// !caps: !exec
func xafRunCmd(argv XafzStrList, label string) (bool, string) {
	res := sysExec(alCons("timeout", alCons("-k", alCons("5", alCons("120", argv)))), "")
	rc := nth(0, res)
	out := nth(1, res)
	err := nth(2, res)
	if (rc == 124) {
		return nil, alCat(label, " TIMEOUT (120s) out=", xafTrunc(out, 160), " err=", xafTrunc(err, 160))
	} else if ((rc < 0) || (rc >= 128)) {
		return nil, alCat(label, " SIGNAL CRASH rc=", alStr(rc), " out=", xafTrunc(out, 160), " err=", xafTrunc(err, 160))
	} else if (!(rc == 0)) {
		return nil, alCat(label, " failed rc=", alStr(rc), " out=", xafTrunc(out, 160), " err=", xafTrunc(err, 160))
	} else {
		return true, out
	}
}

// Parenthesize negative integer literals so they parse unambiguously in Lean 4 theorem statements.
func xafFormatLeanInt(s string) string {
	if ((alLen(s) > 0) && (alAt(s, 0) == 45)) {
		return alCat("(", s, ")")
	} else {
		return s
	}
}

// Scan to the next LF byte without calling a predicate for each byte; preserve the end-of-input sentinel.
func xafFindNl(s string, i int64, n int64) int64 {
	hit := bytesFindByte(s, i, 10)
	if ((hit < 0) || (hit >= n)) {
		return n
	} else {
		return hit
	}
}

// Whitelist standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound) for oracle proofs.
func xafAllowedAxiomP(ax string) bool {
	return (alEqual(ax, "propext") || alEqual(ax, "Classical.choice") || alEqual(ax, "Quot.sound"))
}

// Validate every comma-separated axiom name reported by Lean's #print axioms against the whitelist.
func xafCheckAxiomsCsv(s string, i int64, n int64) XafzOkAny {
	if (i > n) {
		return alCons(true, nil)
	} else {
		comma := stringFind(s, ",", i)
		end := func() any { if (comma < 0) { return n }; return comma }()
		item := xafTrim(alSub(s, i, end))
		nxt := func() any { if (comma < 0) { return alWrap((n + 1)) }; return alWrap((comma + 1)) }()
		if (alLen(item) == 0) {
			return xafCheckAxiomsCsv(s, nxt, n)
		} else if alTruthy(xafAllowedAxiomP(item)) {
			return xafCheckAxiomsCsv(s, nxt, n)
		} else {
			return alCons(nil, item)
		}
	}
}

// Scan Lean 4 output line by line to reject warnings/forbidden axioms and require an oracle_match axiom report.
func xafVerifyOracleAxiomsLoop(text string, i int64, n int64, foundOk bool) XafzOkAny {
	if (i >= n) {
		if alTruthy(foundOk) {
			return alCons(true, nil)
		} else {
			return alCons(nil, "missing #print axioms oracle_match report")
		}
	} else {
		nl := xafFindNl(text, i, n)
		line := alSub(text, i, nl)
		nxt := func() any { if (nl < n) { return alWrap((nl + 1)) }; return n }()
		low := stringDowncase(line)
		if alTruthy(xafContains(low, "warning:")) {
			return alCons(nil, alCat("lean emitted warning: ", xafTrunc(line, 160)))
		} else {
			noaxP := xafContains(line, "'oracle_match' does not depend on any axioms")
			depPos := stringFind(line, "' depends on axioms: [", 0)
			if alTruthy(noaxP) {
				return xafVerifyOracleAxiomsLoop(text, nxt, n, true)
			} else if (depPos >= 0) {
				lb := alWrap((depPos + 22))
				rb := stringFind(line, "]", lb)
				if (rb < 0) {
					return alCons(nil, alCat("malformed axiom line: ", xafTrunc(line, 160)))
				} else {
					chk := xafCheckAxiomsCsv(alSub(line, lb, rb), 0, alWrap((rb - lb)))
					if (alHead(chk) == nil) {
						return alCons(nil, alCat("forbidden axiom in Lean oracle: ", alTail(chk)))
					} else {
						return xafVerifyOracleAxiomsLoop(
							text,
							nxt,
							n,
							alOr(foundOk, func() any { return xafContains(line, "'oracle_match' depends on axioms:") }),
						)
					}
				}
			} else {
				return xafVerifyOracleAxiomsLoop(text, nxt, n, foundOk)
			}
		}
	}
}

// Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
// local
func xafProcEnvFind(buf string, pos int64, n int64, name string, nlen int64) *string {
	if (pos >= n) {
		return nil
	} else {
		nul := bytesFindByte(buf, pos, 0)
		end := func() any { if (nul < 0) { return n }; return nul }()
		elen := alWrap((end - pos))
		if ((elen > nlen) &&
			(alAt(buf, alWrap((pos + nlen))) == 61) &&
			alTruthy(stringEqAt(buf, pos, name))) {
			return alSub(buf, alWrap((pos + alWrap((nlen + 1)))), end)
		} else {
			return xafProcEnvFind(buf, alWrap((end + 1)), n, name, nlen)
		}
	}
}

// Read /proc/self/environ without forking, returning (cons t buf) on success or (cons nil "") when procfs is unavailable.
// local
// !caps: (!fs-ro !try)
func xafProcEnvRead() XafzOkStr {
	r := xaTry(
		func() string {
			return readFile("/proc/self/environ")
		},
	)
	if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) {
		return alCons(true, alAt(r, 1))
	} else {
		return alCons(nil, "")
	}
}

// Look up an environment variable directly from /proc/self/environ without forking, returning nil if absent or procfs unreadable.
// local
// !caps: (!fs-ro !try)
func xafGetenv(name string) *string {
	pr := xafProcEnvRead()
	if alTruthy(alHead(pr)) {
		buf := alTail(pr)
		return xafProcEnvFind(buf, 0, alLen(buf), name, alLen(name))
	} else {
		panic("non-exhaustive")
	}
}

// Return true iff td is safe as a single colon-delimited LEAN_PATH directory entry (no ':', NUL, LF, CR).
// local
func xafLeanPathDirSafeP(td string) bool {
	return ((alLen(td) > 0) &&
		(bytesFindByte(td, 0, 58) < 0) &&
		(bytesFindByte(td, 0, 0) < 0) &&
		(bytesFindByte(td, 0, 10) < 0) &&
		(bytesFindByte(td, 0, 13) < 0))
}

// Construct LEAN_PATH=<td_dir>[:<existing>] env entry for importing the fresh per-run FuzzPrelude.olean.
// local
// !caps: (!fs-ro !try)
func xafLeanPathEnv(td string) string {
	old := xafGetenv("LEAN_PATH")
	if ((!(old == nil)) && (alLen(old) > 0)) {
		return alCat("LEAN_PATH=", td, ":", old)
	} else {
		return alCat("LEAN_PATH=", td)
	}
}

// Extract the exact live alien-lean FuzzCheck prelude into td/FuzzPrelude.lean and return its exact prefix string, or nil.
// Disables prelude caching cleanly when td contains ':' (unsafe for LEAN_PATH), procfs is unavailable, or extraction produces no file.
// local
// !caps: (!fs !exec !try)
func xafPrepareLeanPrelude(leanTool string, td string) *string {
	if ((!alTruthy(xafLeanPathDirSafeP(td))) || (!alTruthy(alHead(xafProcEnvRead())))) {
		return nil
	} else {
		probeAln := xafPathJoin(td, "_prelude_probe.aln")
		probeLean := xafPathJoin(td, "_prelude_probe.lean")
		preLean := xafPathJoin(td, "FuzzPrelude.lean")
		w1 := xaTry(
			func() bool {
				return writeFile(probeAln, "(def fuzz-main () 0)\n")
			},
		)
		if (!(vecp(w1) && alEq(alAt(w1, 0), alSym("ok")))) {
			return nil
		} else {
			okEx, _ := xafRunCmd(
	[]any{leanTool, "--file", probeAln, "--module", "FuzzCheck", "--out", probeLean},
	"lean prelude probe",
)
			if (okEx == nil) {
				return nil
			} else {
				st := sysStat(probeLean)
				if ((st == nil) || alTruthy(nth(3, st)) || (nth(0, st) <= 0)) {
					return nil
				} else {
					rr := xaTry(
						func() string {
							return readFile(probeLean)
						},
					)
					if (!(vecp(rr) && alEq(alAt(rr, 0), alSym("ok")))) {
						return nil
					} else {
						psrc := alAt(rr, 1)
						pos := stringFind(psrc, "\ndef fuzz_main : AVal :=", 0)
						if (pos <= 0) {
							return nil
						} else {
							prefix := alSub(psrc, 0, alWrap((pos + 1)))
							if alTruthy(xafContains(prefix, "sorry")) {
								return nil
							} else {
								w2 := xaTry(
									func() bool {
										return writeFile(preLean, alCat(prefix, "\nend FuzzCheck\n"))
									},
								)
								if (vecp(w2) && alEq(alAt(w2, 0), alSym("ok"))) {
									return prefix
								} else {
									panic("non-exhaustive")
								}
							}
						}
					}
				}
			}
		}
	}
}

// Compile td/FuzzPrelude.lean fresh via live Lean 4 into td/FuzzPrelude.olean, requiring rc=0, zero warnings, and non-empty output.
// local
// !caps: (!fs-ro !exec)
func xafCompileLeanPrelude(leanBin string, td string) bool {
	preLean := xafPathJoin(td, "FuzzPrelude.lean")
	olean := xafPathJoin(td, "FuzzPrelude.olean")
	res := sysExec([]any{leanBin, "-R", td, "-j", "4", "-o", olean, preLean}, "")
	rc := nth(0, res)
	out := xafTrim(nth(1, res))
	err := xafTrim(nth(2, res))
	if ((rc == 0) && (alLen(out) == 0) && (alLen(err) == 0)) {
		st := sysStat(olean)
		return ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && (nth(0, st) > 0))
	} else {
		panic("non-exhaustive")
	}
}

// Extract one fuzz case to Lean 4 via alien-lean into td/<case-id>.lean, verifying a non-empty file was written.
// local
// !caps: (!fs !exec !try)
func xafLeanExtractCase(leanTool string, td string, caseId string, lp string) *string {
	if (!alTruthy(xafExecutableP(leanTool))) {
		return alCat(caseId, " Lean oracle requested but alien-lean unavailable")
	} else {
		leanFile := xafPathJoin(td, alCat(caseId, ".lean"))
		okEx, msgEx := xafRunCmd(
	[]any{leanTool, "--file", lp, "--module", "FuzzCheck", "--out", leanFile},
	alCat(caseId, " alien-lean"),
)
		if (okEx == nil) {
			return msgEx
		} else {
			st := sysStat(leanFile)
			if ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && (nth(0, st) > 0)) {
				return nil
			} else {
				return alCat(caseId, " alien-lean produced no output file: ", leanFile)
			}
		}
	}
}

// Build the oracle_match suffix appended after an extracted `end FuzzCheck`. Extracted model-dependent ops take an
// arbitrary AValModel, so the interpretation is always declared; non-recursive helpers are unfolded by `simp` before
// falling back to fully-unfolding `rfl` (avoiding exponential call-by-name `whnf` on nested `let __xg1` guards).
// local
func xafLeanOracleThm(lsrc string, nativeOut string) string {
	lint := xafFormatLeanInt(nativeOut)
	hasTyped := xafContains(lsrc, "def fuzz_main_typed")
	hasFuel := xafContains(lsrc, "def fuzz_main (fuel : Nat)")
	hasCase := xafContains(lsrc, "aCaseHit")
	hasFhelp := xafContains(lsrc, "def f_help")
	hasNested := xafContains(lsrc, "def nested_chk")
	hasMixfp := xafContains(lsrc, "def mix_fp")
	caseLem := func() any { if alTruthy(hasCase) { return alCat("-- A NaN or data-tag/int comparison against the key depends on the interpretation.\n", "private theorem aCaseHit_int (sc : FuzzCheck.AVal) (y : Int) :\n", "    FuzzCheck.aCaseHit sc [FuzzCheck.AVal.int y] =\n", "      (if FuzzCheck.aHasNaN sc || FuzzCheck.aHasDataTagIntCmp sc (FuzzCheck.AVal.int y) then\n", "         FuzzCheck.aUnmodelled \"case-opaque\" (FuzzCheck.AVal.pair sc (FuzzCheck.AVal.int y))\n", "       else FuzzCheck.aBool (FuzzCheck.aValEq sc (FuzzCheck.AVal.int y))) := by\n", "  simp [FuzzCheck.aCaseHit, FuzzCheck.aBool]\n") }; return "" }()
	simpArgs := alCat("FuzzCheck.fuzz_main", func() any { if alTruthy(hasFhelp) { return ", FuzzCheck.f_help" }; return "" }(), func() any { if alTruthy(hasNested) { return ", FuzzCheck.nested_chk" }; return "" }(), func() any { if alTruthy(hasMixfp) { return ", FuzzCheck.mix_fp" }; return "" }(), func() any { if alTruthy(hasCase) { return ", aCaseHit_int" }; return "" }())
	unfoldDec := "(apply of_decide_eq_true; with_unfolding_all rfl)"
	tactic := alCat("by\n  first\n  | decide\n  | decide +kernel\n", "  | (simp [", simpArgs, "]; first | rfl | decide | ", unfoldDec, ")\n", "  | (simp only [", simpArgs, "]; first | decide | ", unfoldDec, ")\n", "  | ", unfoldDec)
	lhs := func() any {
		if alTruthy(hasTyped) {
			return "FuzzCheck.fuzz_main_typed"
		} else if alTruthy(hasFuel) {
			return "FuzzCheck.fuzz_main 100"
		} else {
			return "FuzzCheck.fuzz_main"
		}
	}()
	rhs := func() any { if alTruthy(hasTyped) { return lint }; return alCat(".int ", lint) }()
	return alCat("\n-- Extracted model-dependent ops take the interpretation; the oracle must hold for every one.\n", "set_option linter.unusedSectionVars false\n", "variable [FuzzCheck.AValModel]\n", caseLem, "\n-- Differential fuzz oracle\n", "set_option maxHeartbeats 1000000 in\n", "set_option linter.unusedSimpArgs false in\n", "theorem oracle_match : ", lhs, " = ", rhs, " := ", tactic, "\n", "#print axioms oracle_match\n")
}

// Header reopening FuzzCheck over the imported FuzzPrelude.olean. Section variables do not cross module boundaries,
// so the extracted definitions re-declare the interpretation that the prelude's model-dependent ops require.
// local
func xafLeanFastHeader() string {
	return alCat("import FuzzPrelude\nnamespace FuzzCheck\nset_option linter.unusedVariables false\n", "set_option linter.unusedSectionVars false\nvariable [AValModel]\n")
}

// True when both markers occur in `s` and `a` comes first (ordering checks on generated Lean text).
// local
func xafBeforeP(s string, a string, b string) bool {
	i := stringFind(s, a, 0)
	j := stringFind(s, b, 0)
	return ((i >= 0) && (j > i))
}

// Pin the oracle template: every extraction shape (no `case`, `case` + helper + fuel, ADT helpers, typed) declares the
// model before any statement that needs it, unfolds non-recursive helpers via `simp` before bare full-unfolding `rfl`
// (excluding fuel-recursive helpers), and the fast path re-declares the model.
// local
func xafLeanOracleTemplateSelfTest() bool {
	var_ := "\nvariable [FuzzCheck.AValModel]\n"
	unfoldDec := "(apply of_decide_eq_true; with_unfolding_all rfl)"
	bareUnfold := alCat("\n  | ", unfoldDec, "\n")
	plain := xafLeanOracleThm(
		"def fuzz_main : AVal :=\n  (aVecRef (AVal.vec [AVal.int 1]) (AVal.int 0))\nend FuzzCheck\n",
		"1",
	)
	cased := xafLeanOracleThm(
		alCat("def f_rec (fuel : Nat) (n : AVal) : AVal := n\n", "def f_help (a : AVal) : AVal := a\n", "def fuzz_main (fuel : Nat) : AVal :=\n", "  (if aTruth (aCaseHit (AVal.int 1) [(AVal.int 1)]) then (AVal.int 2) else (AVal.int 3))\n"),
		"-5",
	)
	adt := xafLeanOracleThm(
		alCat("def eval_ft (fuel : Nat) (tr : AVal) : AVal := tr\n", "def mix_fp (p : AVal) (k : AVal) : AVal := k\n", "def nested_chk (tr : AVal) : AVal := tr\n", "def fuzz_main : AVal := (nested_chk (mix_fp (AVal.int 1) (AVal.int 2)))\n"),
		"189",
	)
	typed := xafLeanOracleThm("def fuzz_main_typed : Int := 3\n", "-3")
	fast := xafLeanFastHeader()
	return (alTruthy(xafBeforeP(plain, var_, "theorem oracle_match : FuzzCheck.fuzz_main = .int 1 := ")) &&
		alTruthy(xafContains(plain, unfoldDec)) &&
		alTruthy(xafBeforeP(plain, "  | (simp [FuzzCheck.fuzz_main]; first | rfl | decide | ", bareUnfold)) &&
		alTruthy(xafContains(plain, "simp only [FuzzCheck.fuzz_main]; ")) &&
		(!(alTruthy(xafContains(plain, "aCaseHit_int")))) &&
		(!(alTruthy(xafContains(plain, "of_decide_eq_true; rfl")))) &&
		alTruthy(xafBeforeP(cased, var_, "private theorem aCaseHit_int")) &&
		alTruthy(xafBeforeP(
			cased,
			"private theorem aCaseHit_int",
			"theorem oracle_match : FuzzCheck.fuzz_main 100 = .int (-5) := ",
		)) &&
		alTruthy(xafBeforeP(
			cased,
			"  | (simp [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; first | rfl | decide | ",
			bareUnfold,
		)) &&
		alTruthy(xafContains(cased, "simp only [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; ")) &&
		(!(alTruthy(xafContains(cased, "f_rec")))) &&
		(!(alTruthy(xafContains(cased, "of_decide_eq_true; rfl")))) &&
		alTruthy(xafBeforeP(adt, var_, "theorem oracle_match : FuzzCheck.fuzz_main = .int 189 := ")) &&
		alTruthy(xafBeforeP(
			adt,
			"  | (simp [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; first | rfl | decide | ",
			bareUnfold,
		)) &&
		alTruthy(xafContains(adt, "simp only [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; ")) &&
		(!(alTruthy(xafContains(adt, "eval_ft")))) &&
		alTruthy(xafBeforeP(typed, var_, "theorem oracle_match : FuzzCheck.fuzz_main_typed = (-3) := ")) &&
		alTruthy(xafBeforeP(fast, "\nnamespace FuzzCheck\n", "\nvariable [AValModel]\n")) &&
		alTruthy(xafBeforeP(fast, "import FuzzPrelude\n", "\nnamespace FuzzCheck\n")))
}

// Append oracle_match proof to extracted td/<case-id>.lean and kernel-check via live Lean 4 (importing fresh td/FuzzPrelude.olean when available).
// local
// !caps: (!fs !exec !try)
func xafLeanCheckExtracted(leanBin string, td string, caseId string, nativeOut string, preludePrefix *string, preludeOk bool, leanPathEnv string) *string {
	leanFile := xafPathJoin(td, alCat(caseId, ".lean"))
	rr := xaTry(
		func() string {
			return readFile(leanFile)
		},
	)
	if (!(vecp(rr) && alEq(alAt(rr, 0), alSym("ok")))) {
		return alCat(caseId, " failed to read extracted Lean file: ", leanFile)
	} else {
		lsrc := alAt(rr, 1)
		thm := xafLeanOracleThm(lsrc, nativeOut)
		if (alTruthy(xafContains(lsrc, "sorry")) || alTruthy(xafContains(thm, "sorry"))) {
			return alCat(caseId, " generated Lean file contains sorry")
		} else {
			useFast := alAnd(
				preludeOk,
				func() any {
					return alAnd(
						(!(preludePrefix == nil)),
						func() any {
							return alAnd(xafLeanPathDirSafeP(td), func() any { return stringEqAt(lsrc, 0, preludePrefix) })
						},
					)
				},
			)
			res := func() any {
				if alTruthy(useFast) {
					fastFile := xafPathJoin(td, alCat(caseId, "_fast.lean"))
					rest := alSub(lsrc, alLen(preludePrefix), alLen(lsrc))
					fastSrc := alCat(xafLeanFastHeader(), rest, thm)
					writeFile(fastFile, fastSrc)
					return sysExec([]any{"/usr/bin/env", leanPathEnv, leanBin, "-j", "2", fastFile}, "")
				} else {
					writeFile(leanFile, alCat(lsrc, thm))
					return sysExec([]any{leanBin, leanFile}, "")
				}
			}()
			rc := nth(0, res)
			out := nth(1, res)
			err := nth(2, res)
			fullOut := alCat(out, "\n", err)
			btSorry := alCat("uses ", bytesByte(96), "sorry", bytesByte(96))
			if ((rc < 0) || (rc >= 128)) {
				return alCat(caseId, " lean SIGNAL CRASH rc=", alStr(rc))
			} else if (!(rc == 0)) {
				return alCat(caseId, " lean oracle mismatch rc=", alStr(rc), " expected=", nativeOut, " err=", xafTrunc(err, 240), " out=", xafTrunc(out, 240))
			} else if (alTruthy(xafContains(fullOut, "sorryAx")) ||
				alTruthy(xafContains(fullOut, "uses 'sorry'")) ||
				alTruthy(xafContains(fullOut, btSorry))) {
				return alCat(caseId, " lean oracle used sorryAx/sorry")
			} else {
				axChk := xafVerifyOracleAxiomsLoop(fullOut, 0, alLen(fullOut), nil)
				if (alHead(axChk) == nil) {
					return alCat(caseId, " lean oracle axiom/warning check failed: ", alTail(axChk))
				} else {
					panic("non-exhaustive")
				}
			}
		}
	}
}

// Extract a fuzz case to Lean 4 via alien-lean, append an oracle_match proof, and kernel-check it with zero sorry/warnings.
// !caps: (!fs !exec !try)
func xafVerifyLeanOracle(cfg XafzCfg, td string, caseId string, lp string, nativeOut string) *string {
	leanTool := alGet(cfg, "lean")
	leanBin := alGet(cfg, "lean-bin")
	if ((leanBin == nil) || (!alTruthy(xafExecutableP(leanTool)))) {
		return alCat(caseId, " Lean oracle requested but lean tool/binary unavailable")
	} else {
		eEx := xafLeanExtractCase(leanTool, td, caseId, lp)
		if (!(eEx == nil)) {
			return eEx
		} else {
			return xafLeanCheckExtracted(
				leanBin,
				td,
				caseId,
				nativeOut,
				alMapGetOr(cfg, "prelude-prefix", nil),
				alMapGetOr(cfg, "prelude-ok", nil),
				alMapGetOr(cfg, "lean-path-env", ""),
			)
		}
	}
}

// Scan a numeric field in a live IR verification summary without copying a substring.
// local
func xafIrSummaryDigits(out string, pos int64, end int64) int64 {
	if (pos < end) {
		c := alAt(out, pos)
		if ((c >= 48) && (c <= 57)) {
			return xafIrSummaryDigits(out, alWrap((pos + 1)), end)
		} else {
			return pos
		}
	} else {
		return pos
	}
}

// Require one structured PASS line, not a mention inside other output or a mixed PASS/FAIL log.
// local
func xafIrPassSummaryP(out string, pos int64, n int64, seen bool) bool {
	if (pos >= n) {
		return seen
	} else {
		end := xafFindNl(out, pos, n)
		if alTruthy(stringEqAt(out, pos, "IR-VERIFY FAIL")) {
			return nil
		} else if alTruthy(stringEqAt(out, pos, "IR-VERIFY PASS (")) {
			start := alWrap((pos + 16))
			after := xafIrSummaryDigits(out, start, end)
			return ((!alTruthy(seen)) &&
				(after > start) &&
				(alWrap((after + 6)) < end) &&
				alTruthy(stringEqAt(out, after, " ms): ")) &&
				alTruthy(xafIrPassSummaryP(out, alWrap((end + 1)), n, true)))
		} else {
			return xafIrPassSummaryP(out, alWrap((end + 1)), n, seen)
		}
	}
}

// Return true when alien-ir-verify output contains a skipped-subcheck marker (e.g. elf_vs_gas=SKIPPED or [SKIP]).
// local
func xafIrOutputHasSkipP(out string, err string) bool {
	return (alTruthy(xafContains(out, "SKIPPED")) ||
		alTruthy(xafContains(out, "[SKIP]")) ||
		alTruthy(xafContains(err, "[SKIP]")))
}

// Check statement boundaries, duplicate summaries, malformed durations, and skip detection in the IR result parser.
// local
func xafIrSummarySelfTest() bool {
	pass := "IR-VERIFY PASS (10 ms): verified"
	passSkip := "IR-VERIFY PASS (10 ms): sizes=10 elf_vs_gas=SKIPPED(as not found)"
	mixed := alCat(pass, "\nIR-VERIFY FAIL (12 ms): failed\n")
	duplicate := alCat(pass, "\n", pass, "\n")
	mention := alCat("warning: expected ", pass)
	malformed := "IR-VERIFY PASS ( ms): verified"
	return (alTruthy(xafIrPassSummaryP(pass, 0, alLen(pass), nil)) &&
		(!(alTruthy(xafIrPassSummaryP(mixed, 0, alLen(mixed), nil)))) &&
		(!(alTruthy(xafIrPassSummaryP(duplicate, 0, alLen(duplicate), nil)))) &&
		(!(alTruthy(xafIrPassSummaryP(mention, 0, alLen(mention), nil)))) &&
		(!(alTruthy(xafIrPassSummaryP(malformed, 0, alLen(malformed), nil)))) &&
		(!(alTruthy(xafIrOutputHasSkipP(pass, "")))) &&
		alTruthy(xafIrOutputHasSkipP(passSkip, "")) &&
		alTruthy(xafIrOutputHasSkipP("[SKIP] encoder: as not found\n", "")) &&
		alEqual(xafParseUint("1152921504606846975"), 1152921504606846975) &&
		(xafParseUint("1152921504606846976") == nil) &&
		(xafParseUint("9999999999999999999999999999") == nil) &&
		alTruthy(func() any {
			bok, _, _, _ := xafParseBatchOutLoop(
			"BATCH_OK 9999999999999999999999999999 0\n",
			0,
			40,
			1,
			0,
			map[any]any{},
			nil,
			0,
		)
			return (bok == nil)
		}()))
}

// Run the live alien-ir-verify CFG verifier under a timeout, requiring an IR-VERIFY PASS marker and returning (values err ir-skip-count).
// local
// !caps: !exec
func xafVerifyIrCaseEx(cfg XafzCfg, caseId string, lp string) (*string, int64) {
	if (!(alTruthy(alGet(cfg, "ir-verify")))) {
		return nil, 0
	} else {
		irVer := alGet(cfg, "ir-verifier")
		comp := alGet(cfg, "compiler")
		res := sysExec([]any{"timeout", "-k", "5", "120", irVer, "--compiler", comp, "--file", lp}, "")
		rc := nth(0, res)
		out := nth(1, res)
		err := nth(2, res)
		if (rc == 124) {
			return alCat(caseId, " alien-ir-verify TIMEOUT (120s) out=", xafTrunc(out, 320), " err=", xafTrunc(err, 320)), 0
		} else if ((rc < 0) || (rc >= 128)) {
			return alCat(caseId, " alien-ir-verify SIGNAL CRASH rc=", alStr(rc), " out=", xafTrunc(out, 320), " err=", xafTrunc(err, 320)), 0
		} else if (!(rc == 0)) {
			return alCat(caseId, " alien-ir-verify FAILED rc=", alStr(rc), " out=", xafTrunc(out, 320), " err=", xafTrunc(err, 320)), 0
		} else if (!(alTruthy(xafIrPassSummaryP(out, 0, alLen(out), nil)))) {
			return alCat(caseId, " alien-ir-verify missing or invalid IR-VERIFY PASS summary", " out=", xafTrunc(out, 320), " err=", xafTrunc(err, 320)), 0
		} else {
			return nil, func() any { if alTruthy(xafIrOutputHasSkipP(out, err)) { return 1 }; return 0 }()
		}
	}
}

// Emit AIR-H via the compiler and cross-check fuzz-main execution under alien-air-eval --check-facts.
// !caps: (!fs !exec !try)
func xafVerifyAirEvalCase(cfg XafzCfg, td string, caseId string, lp string, expected string) *string {
	comp := alGet(cfg, "compiler")
	airBin := alGet(cfg, "air-eval")
	airLp := xafPathJoin(td, alCat(caseId, ".air"))
	if (!alTruthy(xafExecutableP(airBin))) {
		return alCat(caseId, " alien-air-eval binary not executable: ", airBin)
	} else {
		okEm, outEm := xafRunCmd(
	[]any{
		comp,
		"--call",
		"xa-emit-air-text",
		"--aln-file-arg",
		lp,
		"--args",
		"(\"all\" nil nil)",
		"--raw",
	},
	alCat(caseId, " emit-air"),
)
		if (okEm == nil) {
			return outEm
		} else {
			writeFile(airLp, outEm)
			okEv, outEv := xafRunCmd(
	[]any{airBin, "--check-facts", "--file", airLp, "--call", "fuzz-main"},
	alCat(caseId, " alien-air-eval"),
)
			if (okEv == nil) {
				return outEv
			} else if alEqual(xafTrim(outEv), expected) {
				return nil
			} else {
				return alCat(caseId, " air-eval mismatch: O1=", expected, " AIR=", xafTrim(outEv))
			}
		}
	}
}

// Tail-recursively build a list of k copies of "t" for exact adversarial expected-output construction.
func xafMakeTTokens(k int64, acc XafzStrList) XafzStrList {
	if (k <= 0) {
		return acc
	} else {
		return xafMakeTTokens(alWrap((k - 1)), alCons("t", acc))
	}
}

// Construct the exact expected formatted output string "(t t ... t)" for n adversarial checks.
func xafMakeTListStr(n int64) string {
	return alCat("(", stringJoin(xafMakeTTokens(n, nil), " "), ")")
}

// Return the last element of a non-empty list tail-recursively.
func xafLastElem(xs []any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xafLastElem(alTail(xs))
	}
}

// Locate the top-level (def fuzz-main ...) form inside parsed Alien source forms.
func xafFindFuzzMain(forms []any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("def")) &&
		pairp(alTail(alHead(forms))) &&
		alEq(alHead(alTail(alHead(forms))), alSym("fuzz-main"))) {
		return alHead(forms)
	} else {
		return xafFindFuzzMain(alTail(forms))
	}
}

// Parse an adversarial case source to derive its exact expected "(t ... t)" output matching the fuzz-main check count.
func xafAdvExpectedOutput(src string) XafzOkStr {
	forms := parseLisp(src)
	fdef := xafFindFuzzMain(forms)
	if ((fdef == nil) || (!pairp(alTail(fdef)))) {
		return alCons(nil, "adv case missing (def fuzz-main ...)")
	} else {
		body := xafLastElem(fdef)
		if (pairp(body) && alEq(alHead(body), alSym("list"))) {
			n := xafListLen(alTail(body))
			if (n > 0) {
				return alCons(true, xafMakeTListStr(n))
			} else {
				return alCons(nil, "adv case fuzz-main check list is empty")
			}
		} else {
			return alCons(nil, "adv case fuzz-main body is not a (list ...) of checks")
		}
	}
}

// Compile a case at -O1 (C-O1) and -O2 (C-O2), then run -O1, -O2 and -O2 under GC64K, returning
// (values err-or-nil o1-out o2-out gc64k-out) with trimmed outputs; the first failing step's diagnostic wins.
// local
// !caps: !exec
func xafMBuildRun3(cfg XafzCfg, td string, caseId string, lp string, cO1 string, cO2 string) (*string, string, string, string) {
	comp := alGet(cfg, "compiler")
	bp1 := xafPathJoin(td, alCat(caseId, "_o1"))
	bp2 := xafPathJoin(td, alCat(caseId, "_o2"))
	okC1, mC1 := xafRunCmd(
	[]any{comp, "--call", cO1, "--aln-file-arg", lp, "--out-elf", bp1},
	alCat(caseId, " compile -O1"),
)
	if (okC1 == nil) {
		return mC1, "", "", ""
	} else {
		okC2, mC2 := xafRunCmd(
	[]any{comp, "--call", cO2, "--aln-file-arg", lp, "--out-elf", bp2},
	alCat(caseId, " compile -O2"),
)
		if (okC2 == nil) {
			return mC2, "", "", ""
		} else {
			ok1, out1 := xafRunCmd([]any{bp1, "--call", "fuzz-main"}, alCat(caseId, " run -O1"))
			if (ok1 == nil) {
				return out1, "", "", ""
			} else {
				ok2, out2 := xafRunCmd([]any{bp2, "--call", "fuzz-main"}, alCat(caseId, " run -O2"))
				if (ok2 == nil) {
					return out2, "", "", ""
				} else {
					okg, outg := xafRunCmd([]any{bp2, "--gc-size", "65536", "--call", "fuzz-main"}, alCat(caseId, " run GC64K"))
					if (okg == nil) {
						return outg, "", "", ""
					} else {
						return nil, xafTrim(out1), xafTrim(out2), xafTrim(outg)
					}
				}
			}
		}
	}
}

// Cross-check a case against WANT through alien-opt + -O2 (C-O2) and then alien-eval, returning nil or the
// first diagnostic; OPT-PFX and EVAL-PFX label a mismatch (e.g. " OPT-O2 mismatch: O1=").
// local
// !caps: (!fs-ro !exec !try)
func xafMOptEvalCheck(cfg XafzCfg, td string, caseId string, lp string, cO2 string, want string, optPfx string, evalPfx string) *string {
	comp := alGet(cfg, "compiler")
	evalBin := alGet(cfg, "eval")
	optBin := alGet(cfg, "opt")
	lpOpt := xafPathJoin(td, alCat(caseId, "_opt.aln"))
	bpOpt := xafPathJoin(td, alCat(caseId, "_opt_o2"))
	eOpt := func() any {
		if (!alTruthy(xafExecutableP(optBin))) {
			return alCat(caseId, " alien-opt binary not executable: ", optBin)
		} else {
			oko, mo := xafRunCmd([]any{optBin, "--file", lp, "--out", lpOpt}, alCat(caseId, " alien-opt"))
			if (oko == nil) {
				return mo
			} else {
				okco, mco := xafRunCmd(
		[]any{comp, "--call", cO2, "--aln-file-arg", lpOpt, "--out-elf", bpOpt},
		alCat(caseId, " compile opt-O2"),
	)
				if (okco == nil) {
					return mco
				} else {
					okro, outo := xafRunCmd([]any{bpOpt, "--call", "fuzz-main"}, alCat(caseId, " run opt-O2"))
					if (okro == nil) {
						return outo
					} else if alEqual(xafTrim(outo), want) {
						return nil
					} else {
						return alCat(caseId, optPfx, want, " OPT=", xafTrim(outo))
					}
				}
			}
		}
	}()
	if (!(eOpt == nil)) {
		return eOpt
	} else if (!alTruthy(xafExecutableP(evalBin))) {
		return alCat(caseId, " alien-eval binary not executable: ", evalBin)
	} else {
		okev, outev := xafRunCmd(
	[]any{evalBin, "--eval-file", lp, "--call", "fuzz-main"},
	alCat(caseId, " alien-eval"),
)
		if (okev == nil) {
			return outev
		} else if alEqual(xafTrim(outev), want) {
			return nil
		} else {
			return alCat(caseId, evalPfx, want, " EVAL=", xafTrim(outev))
		}
	}
}

// Compile and execute an adversarial !try case across -O1, -O2, GC64K, alien-opt + -O2, alien-eval, and IR verify, returning (values err ir-skips).
// local
// !caps: (!fs !exec !try)
func xafVerifyAdvCaseEx(cfg XafzCfg, td string, caseId string, lp string, src string) (*string, int64) {
	expRes := xafAdvExpectedOutput(src)
	if (alHead(expRes) == nil) {
		return alCat(caseId, " ", alTail(expRes)), 0
	} else {
		exp := alTail(expRes)
		cO2 := "xa-compile-air-m4b-elf-o2"
		err, s1, s2, sg := xafMBuildRun3(cfg, td, caseId, lp, "xa-compile-air-m4b-elf-packed", cO2)
		if (!(err == nil)) {
			return err, 0
		} else if (!(alEqual(s1, exp))) {
			return alCat(caseId, " adv -O1 oracle mismatch: expected=", exp, " got=", s1), 0
		} else if (!(alEqual(s2, exp))) {
			return alCat(caseId, " adv -O2 oracle mismatch: expected=", exp, " got=", s2), 0
		} else if (!(alEqual(sg, exp))) {
			return alCat(caseId, " adv GC64K oracle mismatch: expected=", exp, " got=", sg), 0
		} else {
			eOe := xafMOptEvalCheck(
				cfg,
				td,
				caseId,
				lp,
				cO2,
				exp,
				" adv OPT-O2 mismatch: expected=",
				" adv eval mismatch: expected=",
			)
			if (!(eOe == nil)) {
				return eOe, 0
			} else {
				return xafVerifyIrCaseEx(cfg, caseId, lp)
			}
		}
	}
}

// Run the full differential pipeline on a pure case, returning (values err-or-nil deferred-lean-out ir-skips).
// When defer-lean is set in cfg, runs alien-lean extraction now and returns s1 so live Lean 4 runs in Wave 2 against FuzzPrelude.olean.
// local
// !caps: (!fs !exec !try)
func xafVerifyPureCaseEx(cfg XafzCfg, td string, caseId string, mode int64, lp string) (*string, string, int64) {
	cO1 := func() any { if (mode == 5) { return "xa-compile-air-m4b-elf-contracts" }; return "xa-compile-air-m4b-elf-packed" }()
	cO2 := func() any { if (mode == 5) { return "xa-compile-air-m4b-elf-contracts-o2" }; return "xa-compile-air-m4b-elf-o2" }()
	err, s1, s2, sg := xafMBuildRun3(cfg, td, caseId, lp, cO1, cO2)
	if (!(err == nil)) {
		return err, "", 0
	} else if (!(alEqual(s1, s2))) {
		return alCat(caseId, " -O1 vs -O2 mismatch: O1=", s1, " O2=", s2), "", 0
	} else if (!(alEqual(s1, sg))) {
		return alCat(caseId, " -O2 vs GC64K mismatch: O2=", s2, " GC=", sg), "", 0
	} else {
		eOe := xafMOptEvalCheck(cfg, td, caseId, lp, cO2, s1, " OPT-O2 mismatch: O1=", " eval mismatch: O1=")
		if (!(eOe == nil)) {
			return eOe, "", 0
		} else {
			eAir := func() any { if ((mode == 0) || (mode == 1)) { return xafVerifyAirEvalCase(cfg, td, caseId, lp, s1) }; return nil }()
			if (!(eAir == nil)) {
				return eAir, "", 0
			} else {
				eIr, irSk := xafVerifyIrCaseEx(cfg, caseId, lp)
				if (!(eIr == nil)) {
					return eIr, "", irSk
				} else if (alTruthy(alGet(cfg, "lean-oracle")) && ((mode == 0) || (mode == 1))) {
					if alTruthy(alMapGetOr(cfg, "defer-lean", nil)) {
						eEx := xafLeanExtractCase(alGet(cfg, "lean"), td, caseId, lp)
						if (!(eEx == nil)) {
							return eEx, "", irSk
						} else {
							return nil, s1, irSk
						}
					} else {
						return xafVerifyLeanOracle(cfg, td, caseId, lp, s1), "", irSk
					}
				} else {
					return nil, "", irSk
				}
			}
		}
	}
}

// Run the full differential pipeline on a pure case: -O1, -O2, GC64K, alien-opt + -O2, alien-eval, AIR-eval (modes 0/1), IR verify, and Lean 4 oracle.
// !caps: (!fs !exec !try)
func xafVerifyPureCase(cfg XafzCfg, td string, caseId string, mode int64, lp string) *string {
	err, _, _ := xafVerifyPureCaseEx(cfg, td, caseId, mode, lp)
	return err
}

// Materialize a fuzz case source file and dispatch to adversarial or pure verification, returning (values err-or-nil deferred-lean-out ir-skips).
// local
// !caps: (!fs !exec !try)
func xafRunCaseEx(cfg XafzCfg, td string, caseId string, mode int64, src string) (*string, string, int64) {
	lp := xafPathJoin(td, alCat(caseId, ".aln"))
	writeFile(lp, src)
	if (mode == 3) {
		err, irSk := xafVerifyAdvCaseEx(cfg, td, caseId, lp, src)
		return err, "", irSk
	} else {
		return xafVerifyPureCaseEx(cfg, td, caseId, mode, lp)
	}
}

// Advance the (lean ir air) oracle tallies for one case: AIR-eval (and Lean when wanted) cover only the
// integer/ADT generator modes 0 and 1, IR verification covers every case when enabled.
// local
func xafMBumpCounts(wantLean any, wantIr any, mode int64, leanCnt int64, irCnt int64, airCnt int64) (int64, int64, int64) {
	heavy := ((mode == 0) || (mode == 1))
	return func() any { if (alTruthy(wantLean) && alTruthy(heavy)) { return alWrap((leanCnt + 1)) }; return leanCnt }(), func() any { if alTruthy(wantIr) { return alWrap((irCnt + 1)) }; return irCnt }(), func() any { if alTruthy(heavy) { return alWrap((airCnt + 1)) }; return airCnt }()
}

// Sequentially execute curated --self-test cases, stopping on the first mismatch while tallying Lean, IR, AIR-eval, and IR-skip counts.
// !caps: (!fs !exec !try)
func xafRunCuratedLoop(cfg XafzCfg, td string, cases XafzCuratedList, leanCnt int64, irCnt int64, airCnt int64, irSkCnt int64) (*string, int64, int64, int64, int64) {
	if (cases == nil) {
		return nil, leanCnt, irCnt, airCnt, irSkCnt
	} else {
		c := alHead(cases)
		mode := alAt(c, 0)
		cname := alAt(c, 1)
		src := alAt(c, 2)
		err, _, irSk := xafRunCaseEx(cfg, td, cname, mode, src)
		if (!(err == nil)) {
			return err, leanCnt, irCnt, airCnt, alWrap((irSkCnt + irSk))
		} else {
			nlean, nir, nair := xafMBumpCounts(
	alMapGetOr(cfg, "lean-oracle", nil),
	alMapGetOr(cfg, "ir-verify", nil),
	mode,
	leanCnt,
	irCnt,
	airCnt,
)
			return xafRunCuratedLoop(cfg, td, alTail(cases), nlean, nir, nair, alWrap((irSkCnt + irSk)))
		}
	}
}

// Dispatch a PRNG seed and generator mode (0..5 default, 6 opt-in t18a) to the corresponding fuzz program synthesizer.
func xafGenByMode(seed int64, mode int64) (int64, string) {
	__xar_case_k := mode
	switch __xar_case_k {
	case 0:
		return xafGenIntProg(seed)
	case 1:
		return xafGenAdtProg(seed)
	case 2:
		return xafGenO2StressProg(seed)
	case 3:
		return xafGenAdvProg(seed)
	case 4:
		return xafGenJitStressProg(seed)
	case 6:
		return xafGenT18aProg(seed)
	default:
		return xafGenWave2Prog(seed)
	}
}

// Sequentially synthesize and differentially verify random fuzz cases cycling across all 6 generator modes.
// !caps: (!fs !exec !try)
func xafRunFuzzLoop(cfg XafzCfg, td string, i int64, total int64, seed int64, leanCnt int64, irCnt int64, airCnt int64, irSkCnt int64) (*string, int64, int64, int64, int64, int64) {
	if (i >= total) {
		return nil, leanCnt, irCnt, airCnt, seed, irSkCnt
	} else {
		mode := alMod(i, 6)
		cid := alCat("fuzz_", alStr(i))
		s2, src := xafGenByMode(seed, mode)
		err, _, irSk := xafRunCaseEx(cfg, td, cid, mode, src)
		if (!(err == nil)) {
			return err, leanCnt, irCnt, airCnt, s2, alWrap((irSkCnt + irSk))
		} else {
			nlean, nir, nair := xafMBumpCounts(
	alMapGetOr(cfg, "lean-oracle", nil),
	alMapGetOr(cfg, "ir-verify", nil),
	mode,
	leanCnt,
	irCnt,
	airCnt,
)
			return xafRunFuzzLoop(cfg, td, alWrap((i + 1)), total, s2, nlean, nir, nair, alWrap((irSkCnt + irSk)))
		}
	}
}

// Deterministic sampling predicate selecting 25% of JIT-batch cases evenly across all 4 generator modes for Tier-2 seccomp-bpf.
func xafJitT2SampleP(idx int64) bool {
	return (alMod(idx, 4) == alMod(alShr(idx, 2), 4))
}

// Dispatch a JIT-batch generator mode (0,1,2,4) to a pure synthesizer safe for in-process JIT sandboxing.
func xafGenJitBatchByMode(seed int64, mode int64) (int64, string) {
	__xar_case_k := mode
	switch __xar_case_k {
	case 0:
		return xafGenIntProg(seed)
	case 1:
		return xafGenAdtProg(seed)
	case 2:
		return xafGenO2StressProgEx(seed, true)
	default:
		return xafGenJitStressProg(seed)
	}
}

// Synthesize all JIT-batch cases into one S-expression table while retaining every case for batched alien-eval and sampled cases for GC64K Tier-2 seccomp-bpf.
func xafGenJitBatchLoop(i int64, n int64, seed int64, accLines XafzStrList, evalCases XafzEvalCaseList, t2Cases XafzEvalCaseList) (int64, string, XafzEvalCaseList, XafzEvalCaseList) {
	if (i >= n) {
		return seed, stringJoin(reverse(accLines), "\n"), reverse(evalCases), reverse(t2Cases)
	} else {
		mode := xafNthListOr([]any{0, 1, 2, 4}, alMod(i, 4), 0)
		s2, src := xafGenJitBatchByMode(seed, mode)
		datum := alCat("(", alStr(i), " ", formatSexp(src), " (", src, "))")
		ent := alCons(i, src)
		nevs := alCons(ent, evalCases)
		nt2s := func() any { if alTruthy(xafJitT2SampleP(i)) { return alCons(ent, t2Cases) }; return t2Cases }()
		return xafGenJitBatchLoop(alWrap((i + 1)), n, s2, alCons(datum, accLines), nevs, nt2s)
	}
}

// Return the Alien driver source executed inside --jit-aln for Tier-1 + Tier-2 normal runs and GC64K Tier-1 runs.
func xafJitBatchDriverSrc() string {
	return stringJoin(
		[]any{
			"(def xaf-jb-ok-p (r)",
			"  (and (vecp r) (and (fx>= (len r) 2) (eq (at r 0) 'ok))))",
			"(def xaf-jb-loop (cases idx total t2-cnt run-t2) (!io !jit)",
			"  (if (null cases)",
			"    (progn",
			"      (print (cat \"BATCH_OK \" (str total) \" \" (str t2-cnt)))",
			"      0)",
			"    (let* ((ent (car cases))",
			"           (cid (nth 0 ent))",
			"           (src-str (nth 1 ent))",
			"           (forms (nth 2 ent))",
			"           (r1 (xa-jit-sandbox forms \"fuzz-main\" nil \"none\" 16777216 500000)))",
			"      (if (not (xaf-jb-ok-p r1))",
			"        (progn",
			"          (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 JIT failed: \" (format-sexp r1)))",
			"          1)",
			"        (let ((s1 (format-sexp (at r1 1)))",
			"              (do-t2 (and run-t2 (fx= (fxmod cid 4) (fxmod (fxshr cid 2) 4)))))",
			"          (if (not do-t2)",
			"            (progn",
			"              (print (cat \"CASE \" (str cid) \" \" s1))",
			"              (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) t2-cnt run-t2))",
			"            (let ((r2 (xa-jit-sandbox-isolated src-str \"fuzz-main\" nil \"none\" 16777216 500000 5000)))",
			"              (if (not (xaf-jb-ok-p r2))",
			"                (progn",
			"                  (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier2 seccomp JIT failed: \" (format-sexp r2)))",
			"                  1)",
			"                (let ((s2 (format-sexp (at r2 1))))",
			"                  (if (not (equal s1 s2))",
			"                    (progn",
			"                      (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 vs Tier2 seccomp mismatch: T1=\" s1 \" T2=\" s2))",
			"                      1)",
			"                    (progn",
			"                      (print (cat \"CASE \" (str cid) \" \" s1))",
			"                      (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) (fx+ t2-cnt 1) run-t2))))))))))))",
			"(def xaf-jit-batch-run (cases) (!io !jit)",
			"  (xaf-jb-loop cases 0 0 0 t))",
			"(def xaf-jit-batch-run-t1 (cases) (!io !jit)",
			"  (xaf-jb-loop cases 0 0 0 nil))",
		},
		"\n",
	)
}

// Parse CASE, BATCH_OK, and BATCH_ERR lines from the JIT batch driver and verify exact case and Tier-2 counts.
func xafParseBatchOutLoop(text string, i int64, n int64, expN int64, expT2 int64, resMap XafzStrMap, okP bool, t2Cnt int64) (bool, XafzStrMap, int64, *string) {
	if (i >= n) {
		if (alTruthy(okP) && (alLen(resMap) == expN)) {
			return true, resMap, t2Cnt, nil
		} else {
			return nil, resMap, t2Cnt, alCat("jit-batch incomplete output: parsed=", alStr(alLen(resMap)), " expected=", alStr(expN))
		}
	} else {
		nl := xafFindNl(text, i, n)
		line := xafTrim(alSub(text, i, nl))
		ln := alLen(line)
		nxt := func() any { if (nl < n) { return alWrap((nl + 1)) }; return n }()
		if ((ln >= 10) && alEqual(alSub(line, 0, 10), "BATCH_ERR ")) {
			return nil, resMap, t2Cnt, alSub(line, 10, ln)
		} else if ((ln >= 5) && alEqual(alSub(line, 0, 5), "CASE ")) {
			sp := stringFind(line, " ", 5)
			if (sp <= 5) {
				return nil, resMap, t2Cnt, alCat("malformed CASE line: ", xafTrunc(line, 160))
			} else {
				cidS := alSub(line, 5, sp)
				valS := xafTrim(alSub(line, alWrap((sp + 1)), ln))
				return xafParseBatchOutLoop(text, nxt, n, expN, expT2, alPut(resMap, cidS, valS), okP, t2Cnt)
			}
		} else if ((ln >= 9) && alEqual(alSub(line, 0, 9), "BATCH_OK ")) {
			sp := stringFind(line, " ", 9)
			if (sp <= 9) {
				return nil, resMap, t2Cnt, alCat("malformed BATCH_OK line: ", xafTrunc(line, 160))
			} else {
				cntN := xafParseUint(alSub(line, 9, sp))
				t2N := xafParseUint(xafTrim(alSub(line, alWrap((sp + 1)), ln)))
				if ((cntN == nil) || (t2N == nil) || (!((cntN == expN) && (t2N == expT2)))) {
					return nil, resMap, t2Cnt, alCat("unexpected BATCH_OK counts: ", xafTrunc(line, 160))
				} else {
					return xafParseBatchOutLoop(text, nxt, n, expN, expT2, resMap, true, t2N)
				}
			}
		} else {
			return xafParseBatchOutLoop(text, nxt, n, expN, expT2, resMap, okP, t2Cnt)
		}
	}
}

// Compare two JIT result maps for every case index 0..n-1, returning nil on exact parity or the first mismatch diagnostic.
func xafDiffResMaps(m1 XafzStrMap, m2 XafzStrMap, i int64, n int64, label string) *string {
	if (i >= n) {
		return nil
	} else {
		k := alStr(i)
		v1 := alMapGetOr(m1, k, "")
		v2 := alMapGetOr(m2, k, "")
		if (!(alHas(m1, k))) {
			return alCat("jit_batch_", k, " missing from Run 1 map")
		} else if (!(alHas(m2, k))) {
			return alCat("jit_batch_", k, " missing from ", label, " map")
		} else if (!(alEqual(v1, v2))) {
			return alCat("jit_batch_", k, " Run 1 vs ", label, " mismatch: NORM=", v1, " ", label, "=", v2)
		} else {
			return xafDiffResMaps(m1, m2, alWrap((i + 1)), n, label)
		}
	}
}

// Emit bytes 0..I of N in little-endian order, consing from the most significant byte down.
// local
func xafMWireLe(n int64, i int64, acc XafzStrList) string {
	if (i < 0) {
		return bytesConcat(acc)
	} else {
		return xafMWireLe(n, alWrap((i - 1)), alCons(bytesByte((alShr(n, alWrap((i * 8))) & 255)), acc))
	}
}

// Encode a 32-bit unsigned little-endian integer into 4 wire bytes for --sandbox-worker IPC.
func xafWireU32(n int64) string {
	return xafMWireLe(n, 3, nil)
}

// Encode a signed 64-bit little-endian fixnum value into 8 wire bytes for --sandbox-worker IPC.
func xafWireI64(n int64) string {
	return xafMWireLe(n, 7, nil)
}

// Encode a string in rt_msg_encode wire format (tag 3 + u32 length + raw bytes).
func xafWireStr(s string) string {
	return bytesConcat([]any{bytesByte(3), xafWireU32(alLen(s)), s})
}

// Encode a fixnum in rt_msg_encode wire format (tag 1 + i64 LE).
func xafWireFix(n int64) string {
	return bytesConcat([]any{bytesByte(1), xafWireI64(n)})
}

// Decode a 32-bit unsigned little-endian integer from raw wire bytes at off.
func xafWireDecU32(s string, off int64) int64 {
	return (alAt(s, off) | (alWrap(alShl(alAt(s, alWrap((off + 1))), 8)) | (alWrap(alShl(alAt(s, alWrap((off + 2))), 16)) | alWrap(alShl(alAt(s, alWrap((off + 3))), 24)))))
}

// Build a length-prefixed --sandbox-worker request frame running (format-sexp (fuzz-main)) under seccomp-bpf.
func xafWireSbwReq(src string) string {
	src2 := alCat(src, "\n(def __xaf-t2-str () (format-sexp (fuzz-main)))")
	payload := bytesConcat(
		[]any{
			bytesByte(6),
			xafWireU32(5),
			xafWireStr(src2),
			xafWireStr("__xaf-t2-str"),
			bytesByte(0),
			xafWireFix(16777216),
			xafWireFix(500000),
		},
	)
	return bytesConcat([]any{xafWireU32(alLen(payload)), payload})
}

// Strictly decode a length-prefixed --sandbox-worker #(sym str) reply frame into (t . (sym-str . val-str)) or (nil . err).
func xafWireDecSbwReply(raw string) XafzOkAny {
	rlen := alLen(raw)
	if (rlen < 15) {
		return alCons(nil, alCat("truncated sandbox-worker reply bytes=", alStr(rlen)))
	} else {
		plen := xafWireDecU32(raw, 0)
		if (!(rlen == alWrap((4 + plen)))) {
			return alCons(nil, alCat("sandbox-worker reply length mismatch header=", alStr(plen), " actual=", alStr(alWrap((rlen - 4)))))
		} else if (!(alAt(raw, 4) == 6)) {
			return alCons(nil, alCat("sandbox-worker reply expected vec tag 6, got ", alStr(alAt(raw, 4))))
		} else if (!(xafWireDecU32(raw, 5) == 2)) {
			return alCons(nil, alCat("sandbox-worker reply expected vec len 2, got ", alStr(xafWireDecU32(raw, 5))))
		} else if (!(alAt(raw, 9) == 4)) {
			return alCons(nil, alCat("sandbox-worker reply expected sym tag 4, got ", alStr(alAt(raw, 9))))
		} else {
			s0len := xafWireDecU32(raw, 10)
			p1 := alWrap((14 + s0len))
			if ((s0len < 0) || (alWrap((p1 + 5)) > rlen)) {
				return alCons(nil, "sandbox-worker reply symbol length out of bounds")
			} else {
				symS := alSub(raw, 14, p1)
				if (!(alAt(raw, p1) == 3)) {
					return alCons(nil, alCat("sandbox-worker reply expected str tag 3, got ", alStr(alAt(raw, p1))))
				} else {
					s1len := xafWireDecU32(raw, alWrap((p1 + 1)))
					p2 := alWrap((p1 + 5))
					if ((s1len < 0) || (!(alWrap((p2 + s1len)) == rlen))) {
						return alCons(nil, "sandbox-worker reply string length mismatch")
					} else {
						return alCons(true, alCons(symS, alSub(raw, p2, rlen)))
					}
				}
			}
		}
	}
}

// Run every sampled Tier-2 case directly under comp --sandbox-worker --gc-size 65536 and assert exact parity with Run 1.
// !caps: !exec
func xafVerifyJitT2Gc64kLoop(comp string, t2Cases XafzEvalCaseList, resMap XafzStrMap, checked int64) (*string, int64) {
	if (t2Cases == nil) {
		return nil, checked
	} else {
		ent := alHead(t2Cases)
		cidS := alStr(alHead(ent))
		src := alTail(ent)
		frame := xafWireSbwReq(src)
		res := sysExec([]any{comp, "--sandbox-worker", "--gc-size", "65536"}, frame)
		rc := nth(0, res)
		out := nth(1, res)
		err := nth(2, res)
		if ((rc < 0) || (rc >= 128)) {
			return alCat("jit_batch_", cidS, " Tier2 GC64K seccomp SIGNAL CRASH rc=", alStr(rc), " err=", xafTrunc(err, 160)), checked
		} else if (!(rc == 0)) {
			return alCat("jit_batch_", cidS, " Tier2 GC64K seccomp failed rc=", alStr(rc), " err=", xafTrunc(err, 160)), checked
		} else {
			dec := xafWireDecSbwReply(out)
			if (alHead(dec) == nil) {
				return alCat("jit_batch_", cidS, " Tier2 GC64K seccomp bad reply: ", alTail(dec)), checked
			} else {
				symS := alHead(alTail(dec))
				valS := alTail(alTail(dec))
				exp := alMapGetOr(resMap, cidS, "")
				if alEqual(symS, "err") {
					return alCat("jit_batch_", cidS, " Tier2 GC64K seccomp error: ", valS), checked
				} else if (!(alEqual(symS, "ok"))) {
					return alCat("jit_batch_", cidS, " Tier2 GC64K seccomp unexpected tag: ", symS), checked
				} else if (!(alEqual(valS, exp))) {
					return alCat("jit_batch_", cidS, " Tier1 vs Tier2 GC64K seccomp mismatch: T1=", exp, " T2_GC64K=", valS), checked
				} else {
					return xafVerifyJitT2Gc64kLoop(comp, alTail(t2Cases), resMap, alWrap((checked + 1)))
				}
			}
		}
	}
}

// Split up to k elements off the front of a JIT-batch case list for chunked alien-eval verification.
func xafTakeChunk(xs XafzEvalCaseList, k int64, acc XafzEvalCaseList) (XafzEvalCaseList, XafzEvalCaseList) {
	if ((xs == nil) || (k <= 0)) {
		return reverse(acc), xs
	} else {
		return xafTakeChunk(alTail(xs), alWrap((k - 1)), alCons(alHead(xs), acc))
	}
}

// Build one module-isolated Alien source file evaluating a chunk of JIT-batch cases inside alien-eval without name/builtin collisions.
func xafBuildEvalChunkSrc(chunk XafzEvalCaseList, modLines XafzStrList, callLines XafzStrList, cnt int64) string {
	if (chunk == nil) {
		return stringJoin(
			[]any{
				stringJoin(reverse(modLines), "\n"),
				"(def xaf-ev-batch-run () !io",
				"  (progn",
				stringJoin(reverse(callLines), "\n"),
				alCat("    (print \"EVAL_OK ", alStr(cnt), "\")"),
				"    0))",
			},
			"\n",
		)
	} else {
		ent := alHead(chunk)
		cidS := alStr(alHead(ent))
		src := alTail(ent)
		mname := alCat("c", cidS)
		mdef := alCat("(module ", mname, " (export fuzz-main)\n", src, "\n)\n(import ", mname, " :as ", mname, ")")
		cline := alCat("    (print (cat \"CASE ", cidS, " \" (format-sexp (", mname, "/fuzz-main))))")
		return xafBuildEvalChunkSrc(
			alTail(chunk),
			alCons(mdef, modLines),
			alCons(cline, callLines),
			alWrap((cnt + 1)),
		)
	}
}

// Parse batched alien-eval CASE/EVAL_OK lines, asserting every case in the chunk is unique across chunks and matches JIT Tier-1 exactly.
func xafParseEvalChunkOut(text string, i int64, n int64, expN int64, resMap XafzStrMap, seen XafzStrMap, gotN int64, okP bool) (*string, XafzStrMap) {
	if (i >= n) {
		if (alTruthy(okP) && (gotN == expN)) {
			return nil, seen
		} else {
			return alCat("jit-batch alien-eval incomplete output: parsed=", alStr(gotN), " expected=", alStr(expN)), seen
		}
	} else {
		nl := xafFindNl(text, i, n)
		line := xafTrim(alSub(text, i, nl))
		ln := alLen(line)
		nxt := func() any { if (nl < n) { return alWrap((nl + 1)) }; return n }()
		if ((ln >= 5) && alEqual(alSub(line, 0, 5), "CASE ")) {
			sp := stringFind(line, " ", 5)
			if (sp <= 5) {
				return alCat("jit-batch alien-eval malformed CASE line: ", xafTrunc(line, 160)), seen
			} else {
				cidS := alSub(line, 5, sp)
				evS := xafTrim(alSub(line, alWrap((sp + 1)), ln))
				if (!(alHas(resMap, cidS))) {
					return alCat("jit_batch_", cidS, " missing JIT result for eval cross-check"), seen
				} else if alHas(seen, cidS) {
					return alCat("jit_batch_", cidS, " duplicate eval output"), seen
				} else if (!(alEqual(evS, alMapGetOr(resMap, cidS, "")))) {
					return alCat("jit_batch_", cidS, " JIT vs alien-eval mismatch: JIT=", alMapGetOr(resMap, cidS, ""), " EVAL=", evS), seen
				} else {
					return xafParseEvalChunkOut(
						text,
						nxt,
						n,
						expN,
						resMap,
						alPut(seen, cidS, "1"),
						alWrap((gotN + 1)),
						okP,
					)
				}
			}
		} else if ((ln >= 8) && alEqual(alSub(line, 0, 8), "EVAL_OK ")) {
			cntN := xafParseUint(xafTrim(alSub(line, 8, ln)))
			if ((cntN == nil) || (!(cntN == expN))) {
				return alCat("jit-batch alien-eval unexpected EVAL_OK count: ", xafTrunc(line, 160)), seen
			} else {
				return xafParseEvalChunkOut(text, nxt, n, expN, resMap, seen, gotN, true)
			}
		} else {
			return xafParseEvalChunkOut(text, nxt, n, expN, resMap, seen, gotN, okP)
		}
	}
}

// Cross-check 100% of JIT-batch cases against standalone alien-eval in module-isolated chunks of 50 with a custom file prefix.
// local
// !caps: (!fs !exec)
func xafVerifyJitEvalBatchedPfx(evalBin string, td string, pfx string, evalCases XafzEvalCaseList, resMap XafzStrMap, seen XafzStrMap, chunkIdx int64, checked int64) (*string, int64) {
	if (evalCases == nil) {
		return nil, checked
	} else {
		chunk, rem := xafTakeChunk(evalCases, 50, nil)
		cn := xafListLen(chunk)
		lp := xafPathJoin(td, alCat(pfx, alStr(chunkIdx), ".aln"))
		csrc := xafBuildEvalChunkSrc(chunk, nil, nil, 0)
		writeFile(lp, csrc)
		okev, outev := xafRunCmd(
	[]any{evalBin, "--eval-file", lp, "--call", "xaf-ev-batch-run"},
	alCat("jit-batch alien-eval chunk ", alStr(chunkIdx)),
)
		if (okev == nil) {
			return outev, checked
		} else {
			perr, seen2 := xafParseEvalChunkOut(outev, 0, alLen(outev), cn, resMap, seen, 0, nil)
			if (!(perr == nil)) {
				return perr, checked
			} else {
				return xafVerifyJitEvalBatchedPfx(
					evalBin,
					td,
					pfx,
					rem,
					resMap,
					seen2,
					alWrap((chunkIdx + 1)),
					alWrap((checked + cn)),
				)
			}
		}
	}
}

// Execute one sharded slice [start-i .. end-i) of the JIT batch across Tier-1/Tier-2, GC64K Tier-1, GC64K Tier-2 seccomp-bpf, and alien-eval.
// local
// !caps: (!fs !exec)
func xafRunJitShard(cfg XafzCfg, td string, drvLp string, shardId int64, startI int64, endI int64, dataSrc string, evalCases XafzEvalCaseList, t2Cases XafzEvalCaseList) (*string, int64, int64) {
	comp := alGet(cfg, "compiler")
	evalBin := alGet(cfg, "eval")
	shardN := alWrap((endI - startI))
	expT2 := xafListLen(t2Cases)
	dataLp := xafPathJoin(td, alCat("jit_batch_s", alStr(shardId), ".aln"))
	writeFile(dataLp, dataSrc)
	ok1, out1 := xafRunCmd(
	[]any{comp, "--jit-aln", drvLp, "--call", "xaf-jit-batch-run", "--aln-file-arg", dataLp},
	"jit-batch Run 1 (Tier1 + Tier2 seccomp)",
)
	if (ok1 == nil) {
		return out1, 0, 0
	} else {
		pok1, resMap, t2Cnt, perr1 := xafParseBatchOutLoop(out1, 0, alLen(out1), shardN, expT2, map[any]any{}, nil, 0)
		if (pok1 == nil) {
			return alCat("jit-batch Run 1 failed: ", alOr(perr1, func() any { return "unknown" })), 0, 0
		} else {
			ok2, out2 := xafRunCmd(
	[]any{
		comp,
		"--gc-size",
		"65536",
		"--jit-aln",
		drvLp,
		"--call",
		"xaf-jit-batch-run-t1",
		"--aln-file-arg",
		dataLp,
	},
	"jit-batch Run 2 (GC64K Tier1)",
)
			if (ok2 == nil) {
				return out2, 0, 0
			} else {
				pok2, resMap2, _, perr2 := xafParseBatchOutLoop(out2, 0, alLen(out2), shardN, 0, map[any]any{}, nil, 0)
				if (pok2 == nil) {
					return alCat("jit-batch Run 2 failed: ", alOr(perr2, func() any { return "unknown" })), 0, 0
				} else {
					derr := xafDiffResMaps(resMap, resMap2, startI, endI, "GC64K_T1")
					if (!(derr == nil)) {
						return derr, 0, 0
					} else {
						et2, t2GcCnt := xafVerifyJitT2Gc64kLoop(comp, t2Cases, resMap, 0)
						if (!(et2 == nil)) {
							return et2, 0, 0
						} else if (!(t2GcCnt == t2Cnt)) {
							return alCat("jit-batch Tier2 GC64K count mismatch: expected=", alStr(t2Cnt), " got=", alStr(t2GcCnt)), 0, 0
						} else {
							eev, jeCnt := xafVerifyJitEvalBatchedPfx(
	evalBin,
	td,
	alCat("jit_ev_s", alStr(shardId), "_chunk_"),
	evalCases,
	resMap,
	map[any]any{},
	0,
	0,
)
							if (!(eev == nil)) {
								return eev, 0, 0
							} else {
								return nil, t2Cnt, jeCnt
							}
						}
					}
				}
			}
		}
	}
}

// Execute the fast JIT batch harness across normal Tier-1/Tier-2, GC64K Tier-1, real GC64K Tier-2 seccomp-bpf, and 100% batched alien-eval oracle.
// !caps: (!fs !exec)
func xafRunJitBatch(cfg XafzCfg, td string, jitN int64, seed int64) (*string, int64, int64) {
	if (jitN <= 0) {
		return nil, 0, 0
	} else {
		drvLp := xafPathJoin(td, "jit_batch_drv.aln")
		_, dataSrc, evalCases, t2Cases := xafGenJitBatchLoop(0, jitN, (seed ^ 1659781337), nil, nil, nil)
		writeFile(drvLp, xafJitBatchDriverSrc())
		return xafRunJitShard(cfg, td, drvLp, 0, 0, jitN, dataSrc, evalCases, t2Cases)
	}
}

// Return the smaller of two fixnum integers.
func xafMin2(a int64, b int64) int64 {
	if (a < b) {
		return a
	} else {
		return b
	}
}

// Pack the read-only worker tool paths, flags, and prelude/driver settings into a map for actor pool workers.
func xafWorkerCfg(comp string, optBin string, evalBin string, airEvalBin string, irVer string, irVerify bool, leanTool string, leanBin any, leanOracle bool, deferLean bool, preludePrefix any, preludeOk bool, leanPathEnv string, jitDrv string) XafzCfg {
	m := map[any]any{}
	m_2 := alPut(m, "compiler", comp)
	m_3 := alPut(m_2, "opt", optBin)
	m_4 := alPut(m_3, "eval", evalBin)
	m_5 := alPut(m_4, "air-eval", airEvalBin)
	m_6 := alPut(m_5, "ir-verifier", irVer)
	m_7 := alPut(m_6, "ir-verify", irVerify)
	m_8 := alPut(m_7, "lean", leanTool)
	m_9 := alPut(m_8, "lean-bin", leanBin)
	m_10 := alPut(m_9, "lean-oracle", leanOracle)
	m_11 := alPut(m_10, "defer-lean", deferLean)
	m_12 := alPut(m_11, "prelude-prefix", preludePrefix)
	m_13 := alPut(m_12, "prelude-ok", preludeOk)
	m_14 := alPut(m_13, "lean-path-env", leanPathEnv)
	m_15 := alPut(m_14, "jit-drv", jitDrv)
	return m_15
}

// Execute one queued pool job (case, JIT shard, Lean prelude compile, or deferred Lean oracle check) inside a worker actor.
// !caps: (!fs !exec !try)
func xafExecPoolJob(cfg XafzCfg, td string, job []any) XafzWorkerRes {
	kind := nth(0, job)
	idx := nth(1, job)
	if alEq(kind, alSym("case")) {
		cid := nth(2, job)
		mode := nth(3, job)
		src := nth(4, job)
		err, leanOut, irSk := xafRunCaseEx(cfg, td, cid, mode, src)
		return []any{idx, cid, err, irSk, 0, leanOut}
	} else if alEq(kind, alSym("jit-shard")) {
		sid := nth(2, job)
		sStart := nth(3, job)
		sEnd := nth(4, job)
		dsrc := nth(5, job)
		evs := nth(6, job)
		t2s := nth(7, job)
		err, t2N, jeN := xafRunJitShard(cfg, td, alGet(cfg, "jit-drv"), sid, sStart, sEnd, dsrc, evs, t2s)
		return []any{idx, alCat("jit-shard-", alStr(sid)), err, t2N, jeN, ""}
	} else if alEq(kind, alSym("lean-prelude")) {
		ok := xafCompileLeanPrelude(alGet(cfg, "lean-bin"), td)
		return []any{
			idx,
			"lean-prelude",
			func() any { if alTruthy(ok) { return nil }; return "prelude-fallback" }(),
			0,
			0,
			"",
		}
	} else if alEq(kind, alSym("lean-check")) {
		cid := nth(2, job)
		nativeOut := nth(3, job)
		err := xafLeanCheckExtracted(
			alGet(cfg, "lean-bin"),
			td,
			cid,
			nativeOut,
			alMapGetOr(cfg, "prelude-prefix", nil),
			alMapGetOr(cfg, "prelude-ok", nil),
			alMapGetOr(cfg, "lean-path-env", ""),
		)
		return []any{idx, cid, err, 0, 0, ""}
	} else {
		jitN := nth(2, job)
		seedAfter := nth(3, job)
		err, t2N, jeN := xafRunJitBatch(cfg, td, jitN, seedAfter)
		return []any{idx, "jit-batch", err, t2N, jeN, ""}
	}
}

// Extract the job index and human-readable case id for active-worker tracking and crash attribution.
func xafJobMeta(job []any) XafzJobMetaT {
	kind := nth(0, job)
	idx := nth(1, job)
	if (alEq(kind, alSym("case")) || alEq(kind, alSym("lean-check"))) {
		return []any{idx, nth(2, job)}
	} else if alEq(kind, alSym("lean-prelude")) {
		return []any{idx, "lean-prelude"}
	} else if alEq(kind, alSym("jit-shard")) {
		return []any{idx, alCat("jit-shard-", alStr(nth(2, job)))}
	} else {
		return []any{idx, "jit-batch"}
	}
}

// Receive fuzz jobs from the coordinator, run each under xa-try, and send tagged results back until nil shutdown.
// !caps: (!actors !fs !exec !try)
func xafPoolWorkerLoop(parent AlPid[any], cfg XafzCfg, td string) any {
	cont := func() any {
		__xar_msg := alRecv() // recv-match
		if (__xar_msg == nil) {
			return nil
		}
		job := __xar_msg
		_ = job
		tr := xaTry(
			func() XafzWorkerRes {
				return xafExecPoolJob(cfg, td, job)
			},
		)
		res := func() any {
			if (vecp(tr) && alEq(alVecGetOr(tr, 0, nil), alSym("ok"))) {
				return alVecGetOr(tr, 1, nil)
			} else {
				meta := xafJobMeta(job)
				idx := alAt(meta, 0)
				cid := alAt(meta, 1)
				return []any{idx, cid, alCat("fuzz worker exception: ", alStr(alVecGetOr(tr, 1, nil))), 0, 0, ""}
			}
		}()
		send(parent, alCons(self(), res))
		return true
	}()
	if alTruthy(cont) {
		return xafPoolWorkerLoop(parent, cfg, td)
	} else {
		return nil
	}
}

// Actor entrypoint that reconstructs worker config from spawn arguments and enters the job loop.
// !caps: (!actors !fs !exec !try)
func xafPoolWorker(parent AlPid[any], td string, comp string, optBin string, evalBin string, airEvalBin string, irVer string, irVerify bool, leanTool string, leanBin any, leanOracle bool, deferLean bool, preludePrefix any, preludeOk bool, leanPathEnv string, jitDrv string) any {
	cfg := xafWorkerCfg(
		comp,
		optBin,
		evalBin,
		airEvalBin,
		irVer,
		irVerify,
		leanTool,
		leanBin,
		leanOracle,
		deferLean,
		preludePrefix,
		preludeOk,
		leanPathEnv,
		jitDrv,
	)
	return xafPoolWorkerLoop(parent, cfg, td)
}

// Spawn and monitor n worker actors for bounded parallel fuzz execution.
// !caps: (!actors !fs !exec !try)
func xafSpawnPoolWorkers(parent AlPid[any], n int64, td string, cfg XafzCfg, acc XafzPidList) XafzPidList {
	if (n <= 0) {
		return acc
	} else {
		pid := spawn(
			xafPoolWorker,
			[]any{
				parent,
				td,
				alGet(cfg, "compiler"),
				alGet(cfg, "opt"),
				alGet(cfg, "eval"),
				alGet(cfg, "air-eval"),
				alGet(cfg, "ir-verifier"),
				alGet(cfg, "ir-verify"),
				alGet(cfg, "lean"),
				alGet(cfg, "lean-bin"),
				alGet(cfg, "lean-oracle"),
				alMapGetOr(cfg, "defer-lean", nil),
				alMapGetOr(cfg, "prelude-prefix", nil),
				alMapGetOr(cfg, "prelude-ok", nil),
				alMapGetOr(cfg, "lean-path-env", ""),
				alMapGetOr(cfg, "jit-drv", ""),
			},
		)
		monitor(pid)
		return xafSpawnPoolWorkers(parent, alWrap((n - 1)), td, cfg, alCons(pid, acc))
	}
}

// Build a PID-to-bool membership map tracking monitored pool workers for clean DOWN draining between waves.
// local
func xafInitLivePids(pids XafzPidList, acc map[AlPid[any]]bool) map[AlPid[any]]bool {
	if (pids == nil) {
		return acc
	} else {
		return xafInitLivePids(alTail(pids), alPut(acc, alHead(pids), true))
	}
}

// Drain remaining worker monitor DOWN notices so none leak across Wave 1 and Wave 2.
// local
// !caps: !actors
func xafDrainWorkerDowns(live map[AlPid[any]]bool) any {
	if (alLen(live) <= 0) {
		return nil
	} else {
		wpid := func() any {
			__xar_msg := alRecv() // recv-match
			if (alIsPair(__xar_msg) &&
				(alHead(__xar_msg) == alSym("down")) &&
				(alIsPair(alTail(__xar_msg)) &&
					(alIsPair(alTail(alTail(__xar_msg))) && (alTail(alTail(alTail(__xar_msg))) == nil)))) {
				p := alHead(alTail(__xar_msg))
				_ = p
				if alHas(live, p) {
					return p
				}
			}
			return nil
		}()
		return xafDrainWorkerDowns(alDel(live, wpid))
	}
}

// Prime each spawned worker actor with its first queued job (or nil if fewer jobs than workers).
// !caps: !actors
func xafDispatchInit(pids XafzPidList, jobs XafzJobList, pending int64, active XafzActiveMap) (XafzJobList, int64, XafzActiveMap) {
	if (pids == nil) {
		return jobs, pending, active
	} else if (jobs == nil) {
		send(alHead(pids), nil)
		return xafDispatchInit(alTail(pids), nil, pending, active)
	} else {
		wpid := alHead(pids)
		job := alHead(jobs)
		send(wpid, job)
		return xafDispatchInit(
			alTail(pids),
			alTail(jobs),
			alWrap((pending + 1)),
			alPut(active, wpid, xafJobMeta(job)),
		)
	}
}

// Mark all remaining undispatched jobs as failed when no live workers remain after worker crashes.
func xafFailQueued(remJobs XafzJobList, reason any, resMap XafzPoolResMap) XafzPoolResMap {
	if (remJobs == nil) {
		return resMap
	} else {
		meta := xafJobMeta(alHead(remJobs))
		idx := alAt(meta, 0)
		cid := alAt(meta, 1)
		msg := alCat("fuzz worker crashed on ", cid, ": ", alStr(reason))
		return xafFailQueued(alTail(remJobs), reason, alPut(resMap, idx, []any{cid, msg, 0, 0, ""}))
	}
}

// Coordinate worker completions, monitor 'down crash notices, and feed queued jobs until all results settle.
// !caps: !actors
func xafPoolLoop(remJobs XafzJobList, pending int64, resMap XafzPoolResMap, active XafzActiveMap, live map[AlPid[any]]bool) (XafzPoolResMap, map[AlPid[any]]bool) {
	if (pending <= 0) {
		return resMap, live
	} else {
		wrap := recv()
		if (pairp(wrap) && alEq(alHead(wrap), alSym("down"))) {
			wpid := nth(1, wrap)
			reason := nth(2, wrap)
			live1 := func() any { if alHas(live, wpid) { return alDel(live, wpid) }; return live }()
			if (!(alHas(active, wpid))) {
				return xafPoolLoop(remJobs, pending, resMap, active, live1)
			} else {
				meta := alGet(active, wpid)
				idx := alAt(meta, 0)
				cid := alAt(meta, 1)
				msg := alCat("fuzz worker crashed on ", cid, ": ", alStr(reason))
				nactive := alDel(active, wpid)
				nrm := alPut(resMap, idx, []any{cid, msg, 0, 0, ""})
				npend := alWrap((pending - 1))
				if ((npend <= 0) && pairp(remJobs)) {
					return xafFailQueued(remJobs, reason, nrm), live1
				} else {
					return xafPoolLoop(remJobs, npend, nrm, nactive, live1)
				}
			}
		} else {
			wpid := alHead(wrap)
			res := alTail(wrap)
			idx := alAt(res, 0)
			nactive := func() any { if alHas(active, wpid) { return alDel(active, wpid) }; return active }()
			nrm := alPut(resMap, idx, []any{alAt(res, 1), alAt(res, 2), alAt(res, 3), alAt(res, 4), alAt(res, 5)})
			if (remJobs == nil) {
				send(wpid, nil)
				return xafPoolLoop(nil, alWrap((pending - 1)), nrm, nactive, live)
			} else {
				njob := alHead(remJobs)
				send(wpid, njob)
				return xafPoolLoop(alTail(remJobs), pending, nrm, alPut(nactive, wpid, xafJobMeta(njob)), live)
			}
		}
	}
}

// Run one wave of pool jobs across up to max-workers actors and drain worker DOWN notices before returning results.
// local
// !caps: (!actors !fs !exec !try)
func xafRunPoolWave(cfg XafzCfg, td string, jobsList XafzJobList, maxWorkers int64) XafzPoolResMap {
	tot := xafListLen(jobsList)
	if (tot <= 0) {
		return map[any]any{}
	} else {
		nw := xafMin2(maxWorkers, tot)
		pids := xafSpawnPoolWorkers(self(), nw, td, cfg, nil)
		live0 := xafInitLivePids(pids, map[any]any{})
		rem, pend, active := xafDispatchInit(pids, jobsList, 0, map[any]any{})
		resMap, liveRem := xafPoolLoop(rem, pend, map[any]any{}, active, live0)
		xafDrainWorkerDowns(liveRem)
		return resMap
	}
}

// Wrap curated --self-test cases into indexed actor pool jobs and pre-count expected Lean, IR, and AIR-eval checks.
func xafBuildCuratedJobs(cases XafzCuratedList, idx int64, wantLean bool, wantIr bool, leanCnt int64, irCnt int64, airCnt int64, acc XafzJobList) (XafzJobList, int64, int64, int64, int64) {
	if (cases == nil) {
		return reverse(acc), idx, leanCnt, irCnt, airCnt
	} else {
		c := alHead(cases)
		mode := alAt(c, 0)
		cname := alAt(c, 1)
		src := alAt(c, 2)
		job := []any{alSym("case"), idx, cname, mode, src}
		nlean, nir, nair := xafMBumpCounts(wantLean, wantIr, mode, leanCnt, irCnt, airCnt)
		return xafBuildCuratedJobs(
			alTail(cases),
			alWrap((idx + 1)),
			wantLean,
			wantIr,
			nlean,
			nir,
			nair,
			alCons(job, acc),
		)
	}
}

// Pre-generate deterministic random fuzz programs (6 modes) into indexed actor pool jobs so parallelism preserves seed order.
func xafBuildFuzzJobs(i int64, total int64, idx int64, seed int64, wantLean bool, wantIr bool, leanCnt int64, irCnt int64, airCnt int64, acc XafzJobList) (XafzJobList, int64, int64, int64, int64, int64) {
	if (i >= total) {
		return reverse(acc), idx, seed, leanCnt, irCnt, airCnt
	} else {
		mode := alMod(i, 6)
		cid := alCat("fuzz_", alStr(i))
		s2, src := xafGenByMode(seed, mode)
		nlean, nir, nair := xafMBumpCounts(wantLean, wantIr, mode, leanCnt, irCnt, airCnt)
		return xafBuildFuzzJobs(
			alWrap((i + 1)),
			total,
			alWrap((idx + 1)),
			s2,
			wantLean,
			wantIr,
			nlean,
			nir,
			nair,
			alCons([]any{alSym("case"), idx, cid, mode, src}, acc),
		)
	}
}

// Partition jit-n deterministic JIT-batch cases into balanced shard jobs while preserving global case IDs and PRNG sequence.
// local
func xafBuildJitShardJobs(i int64, jitN int64, shardSz int64, shardId int64, jobIdx int64, seed int64, acc XafzJobList) (XafzJobList, int64) {
	if (i >= jitN) {
		return reverse(acc), jobIdx
	} else {
		endI := xafMin2(alWrap((i + shardSz)), jitN)
		s2, dataSrc, evalCases, t2Cases := xafGenJitBatchLoop(i, endI, seed, nil, nil, nil)
		job := []any{alSym("jit-shard"), jobIdx, shardId, i, endI, dataSrc, evalCases, t2Cases}
		return xafBuildJitShardJobs(
			endI,
			jitN,
			shardSz,
			alWrap((shardId + 1)),
			alWrap((jobIdx + 1)),
			s2,
			alCons(job, acc),
		)
	}
}

// Scan settled pool results in deterministic index order [i .. total-1] and return the first missing or failing case error.
func xafCheckPoolCases(resMap XafzPoolResMap, i int64, total int64) *string {
	if (i >= total) {
		return nil
	} else if (!(alHas(resMap, i))) {
		return alCat("missing pool result for case idx=", alStr(i))
	} else {
		ent := alGet(resMap, i)
		err := alAt(ent, 1)
		if (!(err == nil)) {
			return err
		} else {
			return xafCheckPoolCases(resMap, alWrap((i + 1)), total)
		}
	}
}

// Verify all JIT-shard results [i .. end-idx-1] in deterministic order and sum Tier-2 and eval counts.
// local
func xafCheckJitShards(resMap XafzPoolResMap, i int64, endIdx int64, t2Acc int64, jeAcc int64) (*string, int64, int64) {
	if (i >= endIdx) {
		return nil, t2Acc, jeAcc
	} else if (!(alHas(resMap, i))) {
		return alCat("missing pool result for jit-shard idx=", alStr(i)), 0, 0
	} else {
		ent := alGet(resMap, i)
		err := alAt(ent, 1)
		if (!(err == nil)) {
			return err, 0, 0
		} else {
			return xafCheckJitShards(
				resMap,
				alWrap((i + 1)),
				endIdx,
				alWrap((t2Acc + alAt(ent, 2))),
				alWrap((jeAcc + alAt(ent, 3))),
			)
		}
	}
}

// Collect deferred Lean oracle check jobs from Wave 1 results in deterministic case index order [i .. idx2-1].
// local
func xafCollectDeferredLeanJobs(resMap XafzPoolResMap, i int64, idx2 int64, lidx int64, acc XafzJobList) (XafzJobList, int64) {
	if (i >= idx2) {
		return reverse(acc), lidx
	} else {
		ent := alGet(resMap, i)
		cid := alAt(ent, 0)
		lout := alAt(ent, 4)
		if (alLen(lout) > 0) {
			return xafCollectDeferredLeanJobs(
				resMap,
				alWrap((i + 1)),
				idx2,
				alWrap((lidx + 1)),
				alCons([]any{alSym("lean-check"), lidx, cid, lout}, acc),
			)
		} else {
			return xafCollectDeferredLeanJobs(resMap, alWrap((i + 1)), idx2, lidx, acc)
		}
	}
}

// Sum IR-verifier skip counts recorded in slot 2 across settled pool case results [i .. total-1].
// local
func xafSumPoolIrSkips(resMap XafzPoolResMap, i int64, total int64, acc int64) int64 {
	if (i >= total) {
		return acc
	} else {
		sk := func() any { if alHas(resMap, i) { return alAt(alGet(resMap, i), 2) }; return 0 }()
		return xafSumPoolIrSkips(resMap, alWrap((i + 1)), total, alWrap((acc + sk)))
	}
}

// Run curated, random, and JIT-batch fuzz suites sequentially (--jobs 1), sharing a fresh per-run FuzzPrelude.olean when >= 2 Lean cases run.
// !caps: (!fs !exec !try)
func xafRunSerial(cfg XafzCfg, td string, selfTest bool, count int64, jitN int64) (*string, int64, int64, int64, int64, int64, int64) {
	wantLean := alMapGetOr(cfg, "lean-oracle", nil)
	estLean := func() any { if alTruthy(wantLean) { return alWrap((func() any { if alTruthy(selfTest) { return 2 }; return 0 }() + alWrap((alDiv(count, 3) + func() any { if (alMod(count, 6) > 0) { return 1 }; return 0 }())))) }; return 0 }()
	cfgUse := func() any {
		if (alTruthy(wantLean) && (estLean >= 2)) {
			ppfx := xafPrepareLeanPrelude(alGet(cfg, "lean"), td)
			if (ppfx == nil) {
				return cfg
			} else {
				pok := xafCompileLeanPrelude(alGet(cfg, "lean-bin"), td)
				return alPut(alPut(alPut(cfg, "prelude-prefix", ppfx), "prelude-ok", pok), "lean-path-env", xafLeanPathEnv(td))
			}
		} else {
			return cfg
		}
	}()
	eCur, leanC0, irC0, airC0, irSk0 := func() any { if alTruthy(selfTest) { return xafRunCuratedLoop(cfgUse, td, xafCuratedCases(), 0, 0, 0, 0) }; return alValues(nil, 0, 0, 0, 0) }()
	if (!(eCur == nil)) {
		return eCur, leanC0, irC0, airC0, 0, 0, irSk0
	} else {
		eRnd, leanC1, irC1, airC1, seedAfter, irSk1 := xafRunFuzzLoop(
	cfgUse,
	td,
	0,
	count,
	alMapGetOr(cfgUse, "seed", 1337),
	leanC0,
	irC0,
	airC0,
	irSk0,
)
		if (!(eRnd == nil)) {
			return eRnd, leanC1, irC1, airC1, 0, 0, irSk1
		} else {
			eJb, t2N, jeN := xafRunJitBatch(cfgUse, td, jitN, seedAfter)
			if (!(eJb == nil)) {
				return eJb, leanC1, irC1, airC1, 0, 0, irSk1
			} else {
				return nil, leanC1, irC1, airC1, t2N, jeN, irSk1
			}
		}
	}
}

// Dispatch cases that also run AIR evaluation (and possibly Lean) ahead of cheaper cases.
// Case indices stay in seed order for result accounting; each group keeps its original order.
// local
func xafPrioritizeCases(jobs XafzJobList, heavy XafzJobList, light XafzJobList) XafzJobList {
	if (jobs == nil) {
		return append(reverse(heavy), reverse(light))
	} else {
		job := alHead(jobs)
		mode := nth(3, job)
		if ((mode == 0) || (mode == 1)) {
			return xafPrioritizeCases(alTail(jobs), alCons(job, heavy), light)
		} else {
			return xafPrioritizeCases(alTail(jobs), heavy, alCons(job, light))
		}
	}
}

// Return the smallest index in [i .. total-1] with a missing result or non-nil error, or total if all succeeded.
// local
func xafFirstPoolErrIdx(resMap XafzPoolResMap, i int64, total int64) int64 {
	if (i >= total) {
		return total
	} else if (!(alHas(resMap, i))) {
		return i
	} else if (!(alAt(alGet(resMap, i), 1) == nil)) {
		return i
	} else {
		return xafFirstPoolErrIdx(resMap, alWrap((i + 1)), total)
	}
}

// Run curated, random, and sharded JIT-batch fuzz suites across a bounded !actors pool with overlapped fresh FuzzPrelude.olean compilation.
// Preserves exact deterministic first-failure ordering: deferred Lean checks for cases < err-idx run BEFORE reporting err-idx or JIT-batch errors.
// !caps: (!actors !fs !exec !try)
func xafRunParallel(cfg XafzCfg, td string, selfTest bool, count int64, jitN int64, jobs int64) (*string, int64, int64, int64, int64, int64, int64) {
	wantLean := alMapGetOr(cfg, "lean-oracle", nil)
	wantIr := alMapGetOr(cfg, "ir-verify", nil)
	seed0 := alMapGetOr(cfg, "seed", 1337)
	curJobs, idx1, leanC0, irC0, airC0 := func() any { if alTruthy(selfTest) { return xafBuildCuratedJobs(xafCuratedCases(), 0, wantLean, wantIr, 0, 0, 0, nil) }; return alValues(nil, 0, 0, 0, 0) }()
	rndJobs, idx2, seedAfter, leanC1, irC1, airC1 := xafBuildFuzzJobs(0, count, idx1, seed0, wantLean, wantIr, leanC0, irC0, airC0, nil)
	drvLp := func() any { if (jitN > 0) { return xafPathJoin(td, "jit_batch_drv.aln") }; return "" }()
	_wdrv := func() any { if (jitN > 0) { return writeFile(drvLp, xafJitBatchDriverSrc()) }; return nil }()
	rawSsz := func() any { if (jitN > 0) { return alDiv(alWrap((jitN + alWrap((jobs - 1)))), jobs) }; return 0 }()
	shardSz := func() any { if (rawSsz < 2) { return 2 }; return rawSsz }()
	jitJobs, idx3 := func() any { if (jitN > 0) { return xafBuildJitShardJobs(0, jitN, shardSz, 0, idx2, (seedAfter ^ 1659781337), nil) }; return alValues(nil, idx2) }()
	preludePrefix := func() any { if (alTruthy(wantLean) && (leanC1 >= 2)) { return xafPrepareLeanPrelude(alGet(cfg, "lean"), td) }; return nil }()
	useDefer := (!(preludePrefix == nil))
	caseJobs := xafPrioritizeCases(append(curJobs, rndJobs), nil, nil)
	workJobs := append(jitJobs, caseJobs)
	allJobs := func() any { if alTruthy(useDefer) { return alCons([]any{alSym("lean-prelude"), idx3}, workJobs) }; return workJobs }()
	cfgW1 := alPut(alPut(cfg, "defer-lean", useDefer), "jit-drv", drvLp)
	if (allJobs == nil) {
		return nil, leanC1, irC1, airC1, 0, 0, 0
	} else {
		resMap := xafRunPoolWave(cfgW1, td, allJobs, jobs)
		errIdx := xafFirstPoolErrIdx(resMap, 0, idx2)
		irSk := xafSumPoolIrSkips(resMap, 0, idx2, 0)
		leanErr := func() any {
			if (!alTruthy(useDefer)) {
				return nil
			} else {
				leanJobs, ln := xafCollectDeferredLeanJobs(resMap, 0, errIdx, 0, nil)
				if ((errIdx == idx2) && (!(ln == leanC1))) {
					return alCat("deferred Lean oracle count mismatch: expected=", alStr(leanC1), " got=", alStr(ln))
				} else if (ln <= 0) {
					return nil
				} else {
					preludeOk := (alHas(resMap, idx3) && (alAt(alGet(resMap, idx3), 1) == nil))
					cfgW2 := alPut(alPut(alPut(cfg, "prelude-prefix", preludePrefix), "prelude-ok", preludeOk), "lean-path-env", xafLeanPathEnv(td))
					lmap := xafRunPoolWave(cfgW2, td, leanJobs, jobs)
					return xafCheckPoolCases(lmap, 0, ln)
				}
			}
		}()
		if (!(leanErr == nil)) {
			return leanErr, leanC1, irC1, airC1, 0, 0, irSk
		} else if (errIdx < idx2) {
			return xafCheckPoolCases(resMap, errIdx, idx2), leanC1, irC1, airC1, 0, 0, irSk
		} else {
			jitErr, t2N, jeN := xafCheckJitShards(resMap, idx2, idx3, 0, 0)
			if (!(jitErr == nil)) {
				return jitErr, leanC1, irC1, airC1, 0, 0, irSk
			} else if ((jitN > 0) && (!(jeN == jitN))) {
				return alCat("jit-batch eval count mismatch: expected=", alStr(jitN), " got=", alStr(jeN)), leanC1, irC1, airC1, 0, 0, irSk
			} else {
				return nil, leanC1, irC1, airC1, t2N, jeN, irSk
			}
		}
	}
}

// Print CLI usage, flags, and default sibling-binary paths for alien-fuzz.
// !caps: !io
func xafPrintHelp() int64 {
	print("Alien Pure Differential Fuzzer + IR Verifier + AIR-Eval + Batch JIT + Lean 4 Oracle")
	print("")
	print("Usage: alien-fuzz [options]")
	print("  --seed <N>            PRNG seed (default: 1337)")
	print("  --family <name>       Opt-in generator family (t18a or t21c; t18a supports --parse-only)")
	print("  --count <K>           Full ELF/opt/eval/AIR/IR fuzz count (default: 15 self-test, 25 default)")
	print("  --jit-batch <N>       Fast batch JIT/GC64K/seccomp count (default: 40 self-test, 60 default; 0 disables)")
	print("  --jobs <N>            Parallel worker actors 1..16 (default: 6)")
	print("  --compiler <path>     Compiler binary (default: next to this executable: alien-compiler)")
	print("  --eval <path>         Evaluator binary (default: next to this executable: alien-eval)")
	print("  --air-eval <path>     AIR evaluator binary (default: next to this executable: alien-air-eval)")
	print("  --opt <path>          Optimizer binary (default: next to this executable: alien-opt)")
	print("  --ir-verifier <path>  Live IR CFG verifier binary (default: next to this executable: alien-ir-verify)")
	print("  --ir-verify           Require live IR CFG verification on every full fuzz case")
	print("  --no-ir-verify        Disable live IR CFG verification")
	print("  --lean <path>         Lean extractor binary (default: next to this executable: alien-lean)")
	print("  --lean-bin <path>     Lean 4 binary (fails closed if non-executable; auto-detects when omitted)")
	print("  --lean-oracle         Require Lean 4 differential oracle (fails closed if lean/alien-lean unavailable)")
	print("  --keep-workspace      Preserve temporary workspace directory on failure (also ALIEN_FUZZ_KEEP_WORK=1)")
	print("  --self-test           Run deterministic curated + random + batch JIT fuzz suite")
	print("  --help, -h            Show this help message")
	return 0
}

// Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
// resolved), never CWD-relative: running a tool inside an untrusted checkout must not
// execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
// Scan backward to find the last '/' separator in an absolute executable path.
func xafLastSlash(s string, i int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 47) {
		return i
	} else {
		return xafLastSlash(s, alWrap((i - 1)))
	}
}

// Resolve the directory containing the running alien-fuzz binary via /proc/self/exe without forking (falling back to readlink).
// !caps: (!fs-ro !exec)
func xafSelfDir() *string {
	direct := sysReadlink("/proc/self/exe")
	if ((!(direct == nil)) && (alLen(direct) > 1) && (alAt(direct, 0) == 47)) {
		i := xafLastSlash(direct, alWrap((alLen(direct) - 1)))
		if (i > 0) {
			return alSub(direct, 0, i)
		} else {
			return "/"
		}
	} else {
		ex := sysExec([]any{"/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"}, "")
		raw := nth(1, ex)
		n0 := alLen(raw)
		out := func() any { if ((n0 > 0) && (alAt(raw, alWrap((n0 - 1))) == 10)) { return alSub(raw, 0, alWrap((n0 - 1))) }; return raw }()
		n := alLen(out)
		if ((nth(0, ex) == 0) && (n > 1) && (alAt(out, 0) == 47)) {
			i := xafLastSlash(out, alWrap((n - 1)))
			if (i > 0) {
				return alSub(out, 0, i)
			} else {
				return "/"
			}
		} else {
			panic("non-exhaustive")
		}
	}
}

// Construct a sibling binary path under the resolved executable directory.
func xafDefaultPath(dir *string, name string) string {
	if (dir == nil) {
		return ""
	} else if alEqual(dir, "/") {
		return alCat("/", name)
	} else {
		return alCat(dir, "/", name)
	}
}

// Populate an unset tool-path config key with its default sibling executable path.
func xafFillDefault(cfg XafzCfg, key string, name string, dir *string) XafzCfg {
	if (alMapGetOr(cfg, key, nil) == nil) {
		return alNarrow[XafzCfg](alPut(cfg, key, xafDefaultPath(dir, name)))
	} else {
		return cfg
	}
}

// Resolve sibling default paths for compiler, eval, air-eval, opt, ir-verifier, and lean helper binaries.
// !caps: (!fs-ro !exec)
func xafFillDefaults(cfg XafzCfg) XafzCfg {
	dir := xafSelfDir()
	c1 := xafFillDefault(cfg, "compiler", "alien-compiler", dir)
	c2 := xafFillDefault(c1, "eval", "alien-eval", dir)
	c3 := xafFillDefault(c2, "air-eval", "alien-air-eval", dir)
	c4 := xafFillDefault(c3, "opt", "alien-opt", dir)
	c5 := xafFillDefault(c4, "ir-verifier", "alien-ir-verify", dir)
	return xafFillDefault(c5, "lean", "alien-lean", dir)
}

// Build the initial configuration map with default seed, concurrency, and unset tool overrides.
func xafDefaultCfg() XafzCfg {
	m := map[any]any{}
	m_2 := alPut(m, "seed", 1337)
	m_3 := alPut(m_2, "count", nil)
	m_4 := alPut(m_3, "jit-batch", nil)
	m_5 := alPut(m_4, "jobs", 6)
	m_6 := alPut(m_5, "compiler", nil)
	m_7 := alPut(m_6, "eval", nil)
	m_8 := alPut(m_7, "air-eval", nil)
	m_9 := alPut(m_8, "opt", nil)
	m_10 := alPut(m_9, "ir-verifier", nil)
	m_11 := alPut(m_10, "ir-verify-mode", alSym("auto"))
	m_12 := alPut(m_11, "ir-verify", nil)
	m_13 := alPut(m_12, "lean", nil)
	m_14 := alPut(m_13, "lean-bin", nil)
	m_15 := alPut(m_14, "lean-oracle", nil)
	m_16 := alPut(m_15, "keep-workspace", nil)
	m_17 := alPut(m_16, "self-test", nil)
	m_18 := alPut(m_17, "help", nil)
	return m_18
}

// Map a numeric flag to its (max-value . error-prefix) validation spec, or nil for any other argument;
// --jobs alone also rejects 0.
// local
func xafMUintFlagSpec(a string) any {
	if alEqual(a, "--seed") {
		return alCons(4294967295, "invalid integer for --seed (expected 0..4294967295): ")
	} else if alEqual(a, "--count") {
		return alCons(1000000, "invalid integer for --count (expected 0..1000000): ")
	} else if alEqual(a, "--jit-batch") {
		return alCons(1000000, "invalid integer for --jit-batch (expected 0..1000000): ")
	} else if alEqual(a, "--jobs") {
		return alCons(16, "invalid value for --jobs (expected 1..16): ")
	} else {
		return nil
	}
}

// True for the flags that take one tool-path value stored under the flag name without its `--`.
// local
func xafMPathFlagP(a string) bool {
	return (!(member(
		a,
		[]any{"--compiler", "--eval", "--air-eval", "--opt", "--ir-verifier", "--lean", "--lean-bin"},
	) == nil))
}

// Consume the value of a validated numeric flag described by SPEC and continue parsing.
// local
func xafMTakeUint(a string, rem XafzStrList, cfg XafzCfg, spec any) XafzOkAny {
	if (rem == nil) {
		return alCons(nil, alCat("missing value for ", a))
	} else {
		v := xafParseUint(alHead(rem))
		if ((v == nil) || (alEqual(a, "--jobs") && (v < 1)) || (v > alHead(spec))) {
			return alCons(nil, alCat(alTail(spec), alHead(rem)))
		} else {
			return xafParseArgsLoop(alTail(rem), alPut(cfg, alSub(a, 2, alLen(a)), v))
		}
	}
}

// Parse and validate alien-fuzz CLI flags into the configuration map.
func xafParseArgsLoop(args XafzStrList, cfg XafzCfg) XafzOkAny {
	if (args == nil) {
		return alCons(true, cfg)
	} else {
		a := alHead(args)
		rem := alTail(args)
		uspec := xafMUintFlagSpec(a)
		if (alEqual(a, "--help") || alEqual(a, "-h")) {
			return xafParseArgsLoop(rem, alPut(cfg, "help", true))
		} else if (!(uspec == nil)) {
			return xafMTakeUint(a, rem, cfg, uspec)
		} else if alTruthy(xafMPathFlagP(a)) {
			if (rem == nil) {
				return alCons(nil, alCat("missing value for ", a))
			} else {
				return xafParseArgsLoop(alTail(rem), alPut(cfg, alSub(a, 2, alLen(a)), alHead(rem)))
			}
		} else if alEqual(a, "--ir-verify") {
			return xafParseArgsLoop(rem, alPut(cfg, "ir-verify-mode", alSym("on")))
		} else if alEqual(a, "--no-ir-verify") {
			return xafParseArgsLoop(rem, alPut(cfg, "ir-verify-mode", alSym("off")))
		} else if alEqual(a, "--lean-oracle") {
			return xafParseArgsLoop(rem, alPut(cfg, "lean-oracle", true))
		} else if alEqual(a, "--keep-workspace") {
			return xafParseArgsLoop(rem, alPut(cfg, "keep-workspace", true))
		} else if alEqual(a, "--self-test") {
			return xafParseArgsLoop(rem, alPut(cfg, "self-test", true))
		} else {
			return alCons(nil, alCat("unknown argument: ", a))
		}
	}
}

// Strip trailing LF/CR bytes up to end using the shared right-scan helper.
func xafRstripNlLoop(s string, end int64) string {
	hi := xafScanRightWhile(s, end, 0, xafIsNl)
	if (hi <= 0) {
		return ""
	} else {
		return alSub(s, 0, hi)
	}
}

// Strip trailing newline bytes from a string.
func xafRstripNl(s string) string {
	return xafRstripNlLoop(s, alLen(s))
}

// Create a private mode-0700 temporary workspace directory for per-run fuzz artifacts.
// Uses a single mktemp exec when /proc/self/environ is readable, falling back to /bin/sh to honor $TMPDIR without procfs.
// !caps: (!fs-ro !exec !try)
func xafMktempDir() XafzOkStr {
	pr := xafProcEnvRead()
	if (!alTruthy(alHead(pr))) {
		ex := sysExec(
			[]any{
				"/bin/sh",
				"-c",
				"PATH=/usr/bin:/bin; umask 077; base=\"${TMPDIR:-/tmp}\"; case \"$base\" in /*) ;; *) base=/tmp ;; esac; d=$(mktemp -d -- \"$base/xa_fuzz.XXXXXXXX\") && chmod 00700 -- \"$d\" && printf '%s' \"$d\"",
			},
			"",
		)
		rc := nth(0, ex)
		td := xafRstripNl(nth(1, ex))
		if ((rc == 0) && (alLen(td) > 0) && (alAt(td, 0) == 47)) {
			return alCons(true, td)
		} else {
			return alCons(nil, "failed to create private temporary directory")
		}
	} else {
		buf := alTail(pr)
		envTd := xafProcEnvFind(buf, 0, alLen(buf), "TMPDIR", 6)
		base := func() any { if ((!(envTd == nil)) && (alLen(envTd) > 0) && (alAt(envTd, 0) == 47)) { return envTd }; return "/tmp" }()
		template := xafPathJoin(base, "xa_fuzz.XXXXXXXX")
		ex := sysExec([]any{"mktemp", "-d", "--", template}, "")
		rc := nth(0, ex)
		td := xafRstripNl(nth(1, ex))
		if ((rc == 0) && (alLen(td) > 0) && (alAt(td, 0) == 47)) {
			st := sysLstat(td)
			if ((!(st == nil)) && ((nth(2, st) & 4095) == 448)) {
				return alCons(true, td)
			} else {
				ch := sysExec([]any{"chmod", "00700", "--", td}, "")
				if (nth(0, ch) == 0) {
					return alCons(true, td)
				} else {
					sysExec([]any{"/bin/rm", "-rf", "--", td}, "")
					return alCons(nil, "failed to create private temporary directory")
				}
			}
		} else {
			return alCons(nil, "failed to create private temporary directory")
		}
	}
}

// Remove the temporary fuzz workspace unless keep-work is set on failure, then print the final pass/fail banner.
// local
// !caps: (!io !exec)
func xafCleanupAndExitOpt(td *string, t0 any, okP any, msg string, keepWork bool) int64 {
	ms := xafMsSince(t0)
	preserve := alAnd((!alTruthy(okP)), func() any { return keepWork })
	if ((!alTruthy(preserve)) && (!(td == nil)) && (alLen(td) > 0) && (alAt(td, 0) == 47)) {
		sysExec([]any{"/bin/rm", "-rf", "--", td}, "")
	}
	if alTruthy(okP) {
		if stringp(okP) {
			print(alCat("FUZZ PASSED WITH SKIPPED CHECKS (", okP, ") (", alStr(ms), " ms): ", msg))
		} else {
			print(alCat("FUZZ PASS (", alStr(ms), " ms): ", msg))
		}
		return 0
	} else {
		print(alCat("FUZZ FAIL (", alStr(ms), " ms): ", msg))
		if (alTruthy(preserve) && (!(td == nil)) && (alLen(td) > 0)) {
			print(alCat("  reproducer workspace preserved at: ", td))
		}
		return 1
	}
}

// Default workspace cleanup/exit honoring ALIEN_FUZZ_KEEP_WORK=1 on failure (zero leak by default).
// !caps: (!io !fs-ro !exec !try)
func xafCleanupAndExit(td *string, t0 any, okP any, msg string) int64 {
	return xafCleanupAndExitOpt(td, t0, okP, msg, alEqual(xafGetenv("ALIEN_FUZZ_KEEP_WORK"), "1"))
}

// Finalize a completed fuzz run: fail closed when explicit --lean-oracle executed 0 checks, surface IR skips, and print summary.
// local
// !caps: (!io !exec)
func xafFinishRun(td string, t0 any, cfg XafzCfg, selfTest bool, count int64, jitN int64, expLeanOracle bool, leanSkip bool, leanSkipWhy string, irSkip bool, skipBanner any, keepWork bool, rv []any) int64 {
	runErr := alAt(rv, 0)
	leanC1 := alAt(rv, 1)
	irC1 := alAt(rv, 2)
	airC1 := alAt(rv, 3)
	t2N := alAt(rv, 4)
	jeN := alAt(rv, 5)
	irSk := alAt(rv, 6)
	seedS := alStr(alGet(cfg, "seed"))
	if (!(runErr == nil)) {
		return xafCleanupAndExitOpt(td, t0, nil, alCat(runErr, " (seed=", seedS, ")"), keepWork)
	} else if (alTruthy(expLeanOracle) && (leanC1 <= 0)) {
		return xafCleanupAndExitOpt(
			td,
			t0,
			nil,
			alCat("[FAIL] --lean-oracle requested but 0 Lean oracle comparisons executed (seed=", seedS, " count=", alStr(count), ")"),
			keepWork,
		)
	} else {
		curN := func() any { if alTruthy(selfTest) { return xafListLen(xafCuratedCases()) }; return 0 }()
		tot := alWrap((alWrap((curN + count)) + jitN))
		irSkNote := alCat("alien-ir-verify skipped ", alStr(irSk), " sub-check(s)")
		banner := func() any { if (irSk > 0) { return func() any { if stringp(skipBanner) { return alCat(skipBanner, "; ", irSkNote) }; return irSkNote }() }; return skipBanner }()
		return xafCleanupAndExitOpt(
			td,
			t0,
			banner,
			alCat("cases=", alStr(tot), " curated=", alStr(curN), " random=", alStr(count), " seed=", seedS, " lean_oracles=", alStr(leanC1), func() any { if alTruthy(leanSkip) { return alCat("(SKIPPED: ", leanSkipWhy, ")") }; return "" }(), " air_eval=", alStr(airC1), " ir_verified=", alStr(irC1), func() any { if alTruthy(irSkip) { return "(SKIPPED: alien-ir-verify not found)" }; return "" }(), " ir_skips=", alStr(irSk), " jit_batch=", alStr(jitN), " tier2_seccomp=", alStr(t2N), " jit_eval=", alStr(jeN), " mismatches=0 crashes=0"),
			keepWork,
		)
	}
}

// Standalone alien-fuzz entrypoint: parse flags, preflight tools (failing closed on explicit --lean-bin/--lean/--lean-oracle), run serial/parallel suites, and report results.
// !caps: (!io !fs !exec !actors !try)
func xaCliMain() int64 {
	t0 := sysTimeNs()
	argv := alTail(sysArgv())
	if alTruthy(xafT18CliInterceptP(argv)) {
		return xafT18CliMain(argv, t0)
	} else {
		pres := xafParseArgsLoop(argv, xafDefaultCfg())
		if (alHead(pres) == nil) {
			print(alCat("alien-fuzz: error: ", alTail(pres)))
			return 2
		} else {
			rawCfg := alTail(pres)
			expLeanTool := alGet(rawCfg, "lean")
			expIrVer := alGet(rawCfg, "ir-verifier")
			cfg0 := xafFillDefaults(rawCfg)
			if alTruthy(alGet(cfg0, "help")) {
				return xafPrintHelp()
			} else {
				selfTest := alGet(cfg0, "self-test")
				rawCnt := alGet(cfg0, "count")
				count := func() any { if (rawCnt == nil) { return func() any { if alTruthy(selfTest) { return 15 }; return 25 }() }; return rawCnt }()
				rawJb := alGet(cfg0, "jit-batch")
				jitN := func() any { if (rawJb == nil) { return func() any { if alTruthy(selfTest) { return 40 }; return 60 }() }; return rawJb }()
				expLeanBin := alGet(cfg0, "lean-bin")
				expLeanOracle := alGet(cfg0, "lean-oracle")
				leanTool := alGet(cfg0, "lean")
				leanToolOk := xafExecutableP(leanTool)
				expLeanBinBad := ((!(expLeanBin == nil)) && (!alTruthy(xafExecutableP(expLeanBin))))
				expLeanToolBad := ((!(expLeanTool == nil)) && (!alTruthy(xafExecutableP(expLeanTool))))
				expIrVerBad := ((!(expIrVer == nil)) && (!alTruthy(xafExecutableP(expIrVer))))
				leanBin := func() any {
					if (alTruthy(expLeanBinBad) ||
						((!alTruthy(selfTest)) && (!alTruthy(expLeanOracle)) && (expLeanBin == nil))) {
						return nil
					} else {
						return xafResolveLean(expLeanBin)
					}
				}()
				irVer := alGet(cfg0, "ir-verifier")
				irMode0 := alGet(cfg0, "ir-verify-mode")
				irMode := func() any { if (alTruthy(selfTest) && alEq(irMode0, alSym("auto"))) { return alSym("on") }; return irMode0 }()
				irAvail := xafExecutableP(irVer)
				wantIr := func() any {
					if alEq(irMode, alSym("on")) {
						return true
					} else if alEq(irMode, alSym("off")) {
						return nil
					} else {
						return irAvail
					}
				}()
				comp := alGet(cfg0, "compiler")
				optBin := alGet(cfg0, "opt")
				evalBin := alGet(cfg0, "eval")
				airEvalBin := alGet(cfg0, "air-eval")
				jobs := alGet(cfg0, "jobs")
				if alTruthy(expLeanBinBad) {
					print(alCat("alien-fuzz: --lean-bin not executable: ", expLeanBin))
					return 1
				} else if alTruthy(expLeanToolBad) {
					print(alCat("alien-fuzz: --lean not executable: ", expLeanTool))
					return 1
				} else if alTruthy(expIrVerBad) {
					print(alCat("alien-fuzz: --ir-verifier not executable: ", expIrVer))
					return 1
				} else if (alTruthy(expLeanOracle) && (leanBin == nil)) {
					print("alien-fuzz: --lean-oracle requested but lean binary not found")
					return 1
				} else if (alTruthy(expLeanOracle) && (!alTruthy(leanToolOk))) {
					print(alCat("alien-fuzz: --lean-oracle requested but alien-lean not executable: ", leanTool))
					return 1
				} else if (!alTruthy(xafExecutableP(comp))) {
					print(alCat("alien-fuzz: compiler not executable: ", comp))
					return 1
				} else if (!alTruthy(xafExecutableP(optBin))) {
					print(alCat("alien-fuzz: optimizer not executable: ", optBin))
					return 1
				} else if (!alTruthy(xafExecutableP(evalBin))) {
					print(alCat("alien-fuzz: evaluator not executable: ", evalBin))
					return 1
				} else if (!alTruthy(xafExecutableP(airEvalBin))) {
					print(alCat("alien-fuzz: AIR evaluator not executable: ", airEvalBin))
					return 1
				} else if (alEq(irMode, alSym("on")) && (!alTruthy(irAvail))) {
					print(alCat("alien-fuzz: --ir-verify enabled but verifier not executable: ", irVer))
					return 1
				} else if (alTruthy(selfTest) && (!alTruthy(xafIrSummarySelfTest()))) {
					print("alien-fuzz: IR summary parser self-test failed")
					return 1
				} else if (alTruthy(selfTest) && (!alTruthy(xafLeanOracleTemplateSelfTest()))) {
					print("alien-fuzz: Lean oracle template self-test failed")
					return 1
				} else {
					leanSkip := alAnd(
						selfTest,
						func() any {
							return ((!alTruthy(expLeanOracle)) && ((leanBin == nil) || (!alTruthy(leanToolOk))))
						},
					)
					leanSkipWhy := func() any { if (leanBin == nil) { return "lean not found" }; return "alien-lean not found" }()
					irSkip := (alEq(irMode, alSym("auto")) && (!alTruthy(irAvail)))
					_lsk := func() any { if alTruthy(leanSkip) { return print(alCat("[SKIP] Lean 4 differential oracle: ", leanSkipWhy)) }; return nil }()
					_isk := func() any { if alTruthy(irSkip) { return print("[SKIP] Live IR CFG verifier: alien-ir-verify not found") }; return nil }()
					skipBanner := func() any {
						if (alTruthy(leanSkip) && alTruthy(irSkip)) {
							return alCat(leanSkipWhy, "; alien-ir-verify not found")
						} else if alTruthy(leanSkip) {
							return alCat(leanSkipWhy, "; Lean oracle NOT verified")
						} else if alTruthy(irSkip) {
							return "alien-ir-verify not found; IR verification NOT run"
						} else {
							return true
						}
					}()
					wantLean := alAnd(
						(!(leanBin == nil)),
						func() any {
							return alAnd(leanToolOk, func() any { return alOr(expLeanOracle, func() any { return selfTest }) })
						},
					)
					cfg1 := alPut(cfg0, "lean-bin", leanBin)
					cfg2 := alPut(cfg1, "lean-oracle", wantLean)
					cfg := alPut(cfg2, "ir-verify", wantIr)
					keepWork := ((!(alGet(cfg0, "keep-workspace") == nil)) || alEqual(xafGetenv("ALIEN_FUZZ_KEEP_WORK"), "1"))
					tdRes := xafMktempDir()
					if (alHead(tdRes) == nil) {
						print(alCat("alien-fuzz: ", alTail(tdRes)))
						return 1
					} else {
						td := alTail(tdRes)
						tr := xaTry(
							func() []any {
								runErr, leanC1, irC1, airC1, t2N, jeN, irSk := func() any { if (jobs <= 1) { return xafRunSerial(cfg, td, selfTest, count, jitN) }; return xafRunParallel(cfg, td, selfTest, count, jitN, jobs) }()
								return []any{runErr, leanC1, irC1, airC1, t2N, jeN, irSk}
							},
						)
						if (!(vecp(tr) && alEq(alAt(tr, 0), alSym("ok")))) {
							return xafCleanupAndExitOpt(
								td,
								t0,
								nil,
								alCat("fuzz runtime error: ", alStr(alVecGetOr(tr, 1, nil)), " (seed=", alStr(alGet(cfg, "seed")), ")"),
								keepWork,
							)
						} else {
							return xafFinishRun(
								td,
								t0,
								cfg,
								selfTest,
								count,
								jitN,
								expLeanOracle,
								leanSkip,
								leanSkipWhy,
								irSkip,
								skipBanner,
								keepWork,
								alAt(tr, 1),
							)
						}
					}
				}
			}
		}
	}
}

