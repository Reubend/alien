// [Alien pure view (go) | 292 fns, 0 structs | 0 effectful]
// effects: pmap=3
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

// Alien `int` is an exact integer; this Go view spells it as 64-bit AlInt: int arithmetic is checked and
// panics past the int64 range, and an integer literal beyond it is a compile error.
type AlInt = int64

// List of AIR identifiers, names, tokens, or verifier diagnostic messages.
type XaAirStrList = []string

// List of AIR integer block IDs or indices.
type XaAirIntList = []int64

// String-to-string AIR lookup map alias.
type XaAirStrMap = map[string]string

// String-to-integer AIR index map alias (e.g., block-name to block-ID maps).
type XaAirIdMap = map[string]int64

// String membership set alias for AIR passes.
type XaAirSet = map[string]bool

// Integer membership set alias for AIR CFG and verifier passes.
type XaAirIntSet = map[int64]bool

// Pair of fixnum integers for AIR bounds and counts.
type XaAirIntPair = struct{ Head int64; Tail int64 }

// Tagged AIR parse/verify result pair: `(t . val)` on success, `(nil . msg)` on error.
type XaAirRes = AlPair

// Checked unary mapping function type for AIR list transformers.
type XaAirMapper[A any, B any] = func(A) B

// Wraps a successful AIR parse or verification result in a (t . value) pair.
func xaAirOk(v any) XaAirRes {
	return alCons(true, v)
}

// Constructs a tagged AIR error result (nil . msg) for uniform failure propagation.
func xaAirErr(msg any) XaAirRes {
	return alCons(nil, msg)
}

// Tests whether an AIR result pair represents an error (car is nil).
func xaAirErrP(res XaAirRes) bool {
	return (alHead(res) == nil)
}

// Converts a Lisp list into a fixed-length vector, handling the empty-list case. Lists of up to 16 elements build the
// vector with one direct `vec` call: `apply` on the variadic `vec` walks the list twice and allocates twice.
func xaAirListToVec(xs []any) []any {
	if (xs == nil) {
		return []any{}
	} else {
		t1 := alTail(xs)
		if (t1 == nil) {
			return []any{alHead(xs)}
		} else {
			t2 := alTail(t1)
			if (t2 == nil) {
				return []any{alHead(xs), alHead(t1)}
			} else {
				t3 := alTail(t2)
				if (t3 == nil) {
					return []any{alHead(xs), alHead(t1), alHead(t2)}
				} else {
					t4 := alTail(t3)
					if (t4 == nil) {
						return []any{alHead(xs), alHead(t1), alHead(t2), alHead(t3)}
					} else {
						t5 := alTail(t4)
						if (t5 == nil) {
							return []any{alHead(xs), alHead(t1), alHead(t2), alHead(t3), alHead(t4)}
						} else {
							t6 := alTail(t5)
							if (t6 == nil) {
								return []any{alHead(xs), alHead(t1), alHead(t2), alHead(t3), alHead(t4), alHead(t5)}
							} else {
								t7 := alTail(t6)
								if (t7 == nil) {
									return []any{alHead(xs), alHead(t1), alHead(t2), alHead(t3), alHead(t4), alHead(t5), alHead(t6)}
								} else if (alTail(t7) == nil) {
									return []any{
										alHead(xs),
										alHead(t1),
										alHead(t2),
										alHead(t3),
										alHead(t4),
										alHead(t5),
										alHead(t6),
										alHead(t7),
									}
								} else {
									return xaAirListToVecLong(xs, alTail(t7))
								}
							}
						}
					}
				}
			}
		}
	}
}

// xa-air-list-to-vec for a list of more than 8 elements (`t8`: the cell of its ninth): one direct `vec` call up to 16
// elements, `apply` beyond.
func xaAirListToVecLong(xs []any, t8 any) []any {
	c1 := alTail(xs)
	c2 := alTail(c1)
	c3 := alTail(c2)
	c4 := alTail(c3)
	c5 := alTail(c4)
	c6 := alTail(c5)
	c7 := alTail(c6)
	t9 := alTail(t8)
	if (t9 == nil) {
		return []any{
			alHead(xs),
			alHead(c1),
			alHead(c2),
			alHead(c3),
			alHead(c4),
			alHead(c5),
			alHead(c6),
			alHead(c7),
			alHead(t8),
		}
	} else {
		t10 := alTail(t9)
		if (t10 == nil) {
			return []any{
				alHead(xs),
				alHead(c1),
				alHead(c2),
				alHead(c3),
				alHead(c4),
				alHead(c5),
				alHead(c6),
				alHead(c7),
				alHead(t8),
				alHead(t9),
			}
		} else {
			t11 := alTail(t10)
			if (t11 == nil) {
				return []any{
					alHead(xs),
					alHead(c1),
					alHead(c2),
					alHead(c3),
					alHead(c4),
					alHead(c5),
					alHead(c6),
					alHead(c7),
					alHead(t8),
					alHead(t9),
					alHead(t10),
				}
			} else {
				t12 := alTail(t11)
				if (t12 == nil) {
					return []any{
						alHead(xs),
						alHead(c1),
						alHead(c2),
						alHead(c3),
						alHead(c4),
						alHead(c5),
						alHead(c6),
						alHead(c7),
						alHead(t8),
						alHead(t9),
						alHead(t10),
						alHead(t11),
					}
				} else {
					t13 := alTail(t12)
					if (t13 == nil) {
						return []any{
							alHead(xs),
							alHead(c1),
							alHead(c2),
							alHead(c3),
							alHead(c4),
							alHead(c5),
							alHead(c6),
							alHead(c7),
							alHead(t8),
							alHead(t9),
							alHead(t10),
							alHead(t11),
							alHead(t12),
						}
					} else {
						t14 := alTail(t13)
						if (t14 == nil) {
							return []any{
								alHead(xs),
								alHead(c1),
								alHead(c2),
								alHead(c3),
								alHead(c4),
								alHead(c5),
								alHead(c6),
								alHead(c7),
								alHead(t8),
								alHead(t9),
								alHead(t10),
								alHead(t11),
								alHead(t12),
								alHead(t13),
							}
						} else {
							t15 := alTail(t14)
							if (t15 == nil) {
								return []any{
									alHead(xs),
									alHead(c1),
									alHead(c2),
									alHead(c3),
									alHead(c4),
									alHead(c5),
									alHead(c6),
									alHead(c7),
									alHead(t8),
									alHead(t9),
									alHead(t10),
									alHead(t11),
									alHead(t12),
									alHead(t13),
									alHead(t14),
								}
							} else if (alTail(t15) == nil) {
								return []any{
									alHead(xs),
									alHead(c1),
									alHead(c2),
									alHead(c3),
									alHead(c4),
									alHead(c5),
									alHead(c6),
									alHead(c7),
									alHead(t8),
									alHead(t9),
									alHead(t10),
									alHead(t11),
									alHead(t12),
									alHead(t13),
									alHead(t14),
									alHead(t15),
								}
							} else {
								return alApply(vec, xs)
							}
						}
					}
				}
			}
		}
	}
}

// Tail-recursively maps a unary function over a list into an accumulator, preserving order.
func xaAirMapListLoop[A any, B any](f XaAirMapper[A, B], xs []A, acc []B) []B {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirMapListLoop(f, alTail(xs), alCons(f(alHead(xs)), acc))
	}
}

// Validates that an S-expression is nil-terminated rather than an improper dotted pair.
func xaAirProperListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return xaAirProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Normalizes a non-empty symbol or string into an AIR identifier string (downcasing strings).
func xaAirIdentStr(x any) any {
	if symbolp(x) {
		s := alStr(x)
		if (alLen(s) > 0) {
			return s
		} else {
			return nil
		}
	} else if stringp(x) {
		if (alLen(x) > 0) {
			return stringDowncase(x)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extracts a valid SSA value identifier, rejecting empty names and the reserved boolean t.
func xaAirValIdentStr(x any) any {
	s := xaAirIdentStr(x)
	if ((s == nil) || alEqual(s, "t")) {
		return nil
	} else {
		return s
	}
}

// Formats a symbol name for canonical AIR printing, bar-escaping nil and t so they round-trip.
func xaAirSymRepr(s any) string {
	if (!stringp(s)) {
		return xaStdFormatSexp(s)
	} else {
		low := stringDowncase(s)
		if (alEqual(low, "nil") || alEqual(low, "t")) {
			return xaStdSymBarEsc(s, 0, alLen(s), []any{"|"})
		} else {
			return xaStdSymRepr(s)
		}
	}
}

// Tests whether an ASCII byte code is a valid hexadecimal digit (0-9, a-f, A-F).
func xaAirHexCharP(c int64) bool {
	return (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102)) || ((c >= 65) && (c <= 70)))
}

// Tail-recursively checks that all remaining characters from the given index are hex digits.
func xaAirHexDigitsLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirHexCharP(alAt(s, i))) {
		return xaAirHexDigitsLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Recognizes #x... / #X... hexadecimal float bit-pattern immediates of 1 to 16 digits.
func xaAirHexImmP(s string) bool {
	n := alLen(s)
	if ((n < 3) || (n > 18)) {
		return nil
	} else {
		c0 := alAt(s, 0)
		c1 := alAt(s, 1)
		if ((c0 == 35) && ((c1 == 120) || (c1 == 88))) {
			return xaAirHexDigitsLoop(s, 2, n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Tail-recursively accumulates string tokens separated by single spaces in reverse order.
func xaAirJoinSpLoop(xs XaAirStrList, acc XaAirStrList) string {
	if (xs == nil) {
		return xaJoinRev(acc)
	} else {
		nxt := alTail(xs)
		if (nxt == nil) {
			return xaJoinRev(alCons(alHead(xs), acc))
		} else {
			return xaAirJoinSpLoop(nxt, alCons(" ", alCons(alHead(xs), acc)))
		}
	}
}

// Joins a list of string tokens with single spaces for canonical AIR rendering.
func xaAirJoinSp(xs XaAirStrList) string {
	if (xs == nil) {
		return ""
	} else {
		return xaAirJoinSpLoop(xs, nil)
	}
}

// Module: (list 'air-mod name data funcs attrs)
func xaAirMkMod(name any, data any, funcs any, attrs any) any {
	return []any{alSym("air-mod"), name, data, funcs, attrs}
}

// Extracts the module name string from an air-mod record.
func xaAirModName(m any) any {
	return nth(1, m)
}

// Extracts the list of static data definitions from an air-mod record.
func xaAirModData(m any) any {
	return nth(2, m)
}

// Extracts the list of air-fn function records from an air-mod record.
func xaAirModFuncs(m any) any {
	return nth(3, m)
}

// Extracts the module-level attribute list from an air-mod record.
func xaAirModAttrs(m any) any {
	return nth(3, func() any { if pairp(m) { return alTail(m) }; return nil }())
}

// Function: (list 'air-fn name params rets effects caps blocks valtbl valord blkidx attrs)
func xaAirMkFn(name any, params any, rets any, effects any, caps any, blocks any, valtbl any, valord any, blkidx any, attrs any) any {
	return []any{alSym("air-fn"), name, params, rets, effects, caps, blocks, valtbl, valord, blkidx, attrs}
}

// Extracts the function symbol name from an air-fn record.
func xaAirFnName(f any) any {
	return nth(1, f)
}

// Extracts the parameter specification list from an air-fn record.
func xaAirFnParams(f any) any {
	return nth(2, f)
}

// Extracts the declared return type list from an air-fn record.
func xaAirFnRets(f any) any {
	return nth(3, f)
}

// Extracts the declared effect bitmask from an air-fn record.
func xaAirFnEffects(f any) any {
	return nth(3, func() any { if pairp(f) { return alTail(f) }; return nil }())
}

// Extracts the declared capability bitmask from an air-fn record.
func xaAirFnCaps(f any) any {
	t1 := func() any { if pairp(f) { return alTail(f) }; return nil }()
	t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
	return nth(3, t2)
}

// Extracts the ordered list of air-blk basic blocks from an air-fn record.
func xaAirFnBlocks(f any) any {
	t1 := func() any { if pairp(f) { return alTail(f) }; return nil }()
	t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
	t3 := func() any { if pairp(t2) { return alTail(t2) }; return nil }()
	return nth(3, t3)
}

// Extracts the SSA value table mapping names to type and definition metadata.
func xaAirFnValtbl(f any) any {
	t1 := func() any { if pairp(f) { return alTail(f) }; return nil }()
	t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
	t3 := func() any { if pairp(t2) { return alTail(t2) }; return nil }()
	t4 := func() any { if pairp(t3) { return alTail(t3) }; return nil }()
	return nth(3, t4)
}

// Extracts the canonical definition-order list of SSA value names in a function.
func xaAirFnValord(f any) any {
	t1 := func() any { if pairp(f) { return alTail(f) }; return nil }()
	t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
	t3 := func() any { if pairp(t2) { return alTail(t2) }; return nil }()
	t4 := func() any { if pairp(t3) { return alTail(t3) }; return nil }()
	t5 := func() any { if pairp(t4) { return alTail(t4) }; return nil }()
	return nth(3, t5)
}

// Extracts the block-name-to-index map used for fast CFG target lookups.
func xaAirFnBlkidx(f any) any {
	t1 := func() any { if pairp(f) { return alTail(f) }; return nil }()
	t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
	t3 := func() any { if pairp(t2) { return alTail(t2) }; return nil }()
	t4 := func() any { if pairp(t3) { return alTail(t3) }; return nil }()
	t5 := func() any { if pairp(t4) { return alTail(t4) }; return nil }()
	t6 := func() any { if pairp(t5) { return alTail(t5) }; return nil }()
	return nth(3, t6)
}

// Extracts the function-level attribute list from an air-fn record.
func xaAirFnAttrs(f any) any {
	t1 := func() any { if pairp(f) { return alTail(f) }; return nil }()
	t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
	t3 := func() any { if pairp(t2) { return alTail(t2) }; return nil }()
	t4 := func() any { if pairp(t3) { return alTail(t3) }; return nil }()
	t5 := func() any { if pairp(t4) { return alTail(t4) }; return nil }()
	t6 := func() any { if pairp(t5) { return alTail(t5) }; return nil }()
	t7 := func() any { if pairp(t6) { return alTail(t6) }; return nil }()
	return nth(3, t7)
}

// Block: `#('air-blk id name params insts term attrs)`, flat 7-slot vector (1 GC object vs 7 cons cells, O(1) reads).
func xaAirMkBlk(id any, name any, params any, insts any, term any, attrs any) any {
	return []any{alSym("air-blk"), id, name, params, insts, term, attrs}
}

// Extracts the numeric block index from an air-blk record.
func xaAirBlkId(b any) any {
	if vecp(b) {
		return alVecRef(b, 1)
	} else {
		return nth(1, b)
	}
}

// Extracts the label string from an air-blk record.
func xaAirBlkName(b any) any {
	if vecp(b) {
		return alVecRef(b, 2)
	} else {
		return nth(2, b)
	}
}

// Extracts the block-argument (SSA phi) parameter list from an air-blk record.
func xaAirBlkParams(b any) any {
	if vecp(b) {
		return alVecRef(b, 3)
	} else {
		return nth(3, b)
	}
}

// Extracts the sequential air-inst instruction vector from an air-blk record.
func xaAirBlkInsts(b any) any {
	if vecp(b) {
		return alVecRef(b, 4)
	} else {
		return nth(3, func() any { if pairp(b) { return alTail(b) }; return nil }())
	}
}

// Extracts the terminating air-term record that ends a basic block.
func xaAirBlkTerm(b any) any {
	if vecp(b) {
		return alVecRef(b, 5)
	} else {
		t1 := func() any { if pairp(b) { return alTail(b) }; return nil }()
		t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
		return nth(3, t2)
	}
}

// Extracts the block-level attribute list from an air-blk record.
func xaAirBlkAttrs(b any) any {
	if vecp(b) {
		return alVecRef(b, 6)
	} else {
		t1 := func() any { if pairp(b) { return alTail(b) }; return nil }()
		t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
		t3 := func() any { if pairp(t2) { return alTail(t2) }; return nil }()
		return nth(3, t3)
	}
}

// Inst: `#('air-inst dsts op args facts src attrs)`, flat 7-slot vector (1 GC object vs 4-7 cons cells, O(1) reads).
func xaAirMkInst(dsts any, op any, args any, facts any, src any, attrs any) any {
	return []any{alSym("air-inst"), dsts, op, args, facts, src, attrs}
}

// Extracts the list of (name type) SSA destinations defined by an instruction.
func xaAirInstDsts(ins any) any {
	if vecp(ins) {
		return alVecRef(ins, 1)
	} else {
		return nth(1, ins)
	}
}

// Extracts the operation mnemonic string from an air-inst record.
func xaAirInstOp(ins any) any {
	if vecp(ins) {
		return alVecRef(ins, 2)
	} else {
		return nth(2, ins)
	}
}

// Extracts the parsed operand list from an air-inst record.
func xaAirInstArgs(ins any) any {
	if vecp(ins) {
		return alVecRef(ins, 3)
	} else {
		return nth(3, ins)
	}
}

// Extracts the refinement facts attached to an instruction's result.
func xaAirInstFacts(ins any) any {
	if vecp(ins) {
		return alVecRef(ins, 4)
	} else {
		return nth(3, func() any { if pairp(ins) { return alTail(ins) }; return nil }())
	}
}

// Extracts the optional source-location span tag from an air-inst record.
func xaAirInstSrc(ins any) any {
	if vecp(ins) {
		return alVecRef(ins, 5)
	} else {
		t1 := func() any { if pairp(ins) { return alTail(ins) }; return nil }()
		t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
		return nth(3, t2)
	}
}

// Extracts the trailing (key value) attribute alist from an air-inst record.
func xaAirInstAttrs(ins any) any {
	if vecp(ins) {
		return alVecRef(ins, 6)
	} else {
		t1 := func() any { if pairp(ins) { return alTail(ins) }; return nil }()
		t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
		t3 := func() any { if pairp(t2) { return alTail(t2) }; return nil }()
		return nth(3, t3)
	}
}

// Term: `#('air-term op args src attrs)`, flat 5-slot vector (1 GC object vs 3-5 cons cells, O(1) reads).
func xaAirMkTerm(op any, args any, src any, attrs any) any {
	return []any{alSym("air-term"), op, args, src, attrs}
}

// Extracts the terminator mnemonic string from an air-term record.
func xaAirTermOp(tm any) any {
	if vecp(tm) {
		return alVecRef(tm, 1)
	} else {
		return nth(1, tm)
	}
}

// Extracts the parsed operand and branch-target list from an air-term record.
func xaAirTermArgs(tm any) any {
	if vecp(tm) {
		return alVecRef(tm, 2)
	} else {
		return nth(2, tm)
	}
}

// Extracts the optional source-location span tag from an air-term record.
func xaAirTermSrc(tm any) any {
	if vecp(tm) {
		return alVecRef(tm, 3)
	} else {
		return nth(3, tm)
	}
}

// Extracts the trailing (key value) attribute alist from an air-term record.
func xaAirTermAttrs(tm any) any {
	if vecp(tm) {
		return alVecRef(tm, 4)
	} else {
		return nth(3, func() any { if pairp(tm) { return alTail(tm) }; return nil }())
	}
}

// Maximum object byte size (32 KiB) eligible for young-generation nursery allocation.
func xaAirYoungMax() int64 {
	return 32768
}

// Maps each AIR scalar type name to its byte width (0 for b1, -1 if unknown).
func xaAirScalarTypeBytes(ty string) int64 {
	if alEqual(ty, "val") {
		return 8
	} else if alEqual(ty, "i64") {
		return 8
	} else if alEqual(ty, "f64") {
		return 8
	} else if alEqual(ty, "ptr") {
		return 8
	} else if alEqual(ty, "i32") {
		return 4
	} else if alEqual(ty, "f32") {
		return 4
	} else if alEqual(ty, "i16") {
		return 2
	} else if alEqual(ty, "i8") {
		return 1
	} else if alEqual(ty, "b1") {
		return 0
	} else {
		return -1
	}
}

// Tests whether a scalar type is a valid SIMD vector lane element (i8..i64, f32, f64).
func xaAirVecElemTypeP(ty string) bool {
	return (alEqual(ty, "i64") ||
		alEqual(ty, "i32") ||
		alEqual(ty, "i16") ||
		alEqual(ty, "i8") ||
		alEqual(ty, "f64") ||
		alEqual(ty, "f32"))
}

// Validates that an AIR type is a known scalar or a (vec elem lanes) with 1..65536 lanes.
func xaAirTypeValidP(ty any) bool {
	if stringp(ty) {
		return (xaAirScalarTypeBytes(ty) >= 0)
	} else if (pairp(ty) &&
		alEqual(alHead(ty), alSym("vec")) &&
		pairp(alTail(ty)) &&
		pairp(alTail(alTail(ty))) &&
		(alTail(alTail(alTail(ty))) == nil)) {
		elem := nth(1, ty)
		lanes := nth(2, ty)
		return (stringp(elem) &&
			alTruthy(xaAirVecElemTypeP(elem)) &&
			numberp(lanes) &&
			(lanes >= 1) &&
			(lanes <= 65536))
	} else {
		return nil
	}
}

// Checks structural equality between two normalized AIR scalar or vector types.
func xaAirTypeEqP(t1 any, t2 any) bool {
	if (stringp(t1) && stringp(t2)) {
		return alEqual(t1, t2)
	} else if (pairp(t1) &&
		pairp(t2) &&
		alEqual(alHead(t1), alSym("vec")) &&
		alEqual(alHead(t2), alSym("vec"))) {
		return (alEqual(nth(1, t1), nth(1, t2)) && alEqual(nth(2, t1), nth(2, t2)))
	} else {
		return nil
	}
}

// Computes the total storage size in bytes for a scalar or SIMD vector AIR type.
func xaAirTypeBytes(ty any) int64 {
	if stringp(ty) {
		b := xaAirScalarTypeBytes(ty)
		if (b >= 0) {
			return b
		} else {
			return 0
		}
	} else if (pairp(ty) &&
		alEqual(alHead(ty), alSym("vec")) &&
		pairp(alTail(ty)) &&
		pairp(alTail(alTail(ty))) &&
		(alTail(alTail(alTail(ty))) == nil)) {
		eb := func() any { if stringp(nth(1, ty)) { return xaAirScalarTypeBytes(nth(1, ty)) }; return -1 }()
		lanes := nth(2, ty)
		if ((eb > 0) && numberp(lanes) && (lanes >= 1) && (lanes <= 65536)) {
			return (eb * lanes)
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Maps a canonical AIR effect name (read..noreturn) to its single-bit mask value.
func xaAirEffBit(name string) int64 {
	if alEqual(name, "read") {
		return 1
	} else if alEqual(name, "write") {
		return 2
	} else if alEqual(name, "alloc") {
		return 4
	} else if alEqual(name, "move") {
		return 8
	} else if alEqual(name, "hp") {
		return 16
	} else if alEqual(name, "trap") {
		return 32
	} else if alEqual(name, "div") {
		return 64
	} else if alEqual(name, "sync") {
		return 128
	} else if alEqual(name, "noreturn") {
		return 256
	} else {
		return 0
	}
}

// Decodes a 9-bit effect bitmask into its canonical ordered list of effect names.
func xaAirEffNames(mask any) XaAirStrList {
	if ((!numberp(mask)) || (mask < 0) || (mask > 511)) {
		return nil
	} else {
		e8 := func() any { if (!(alEqual((mask & 256), 0))) { return []any{"noreturn"} }; return nil }()
		e7 := func() any { if (!(alEqual((mask & 128), 0))) { return alCons("sync", e8) }; return e8 }()
		e6 := func() any { if (!(alEqual((mask & 64), 0))) { return alCons("div", e7) }; return e7 }()
		e5 := func() any { if (!(alEqual((mask & 32), 0))) { return alCons("trap", e6) }; return e6 }()
		e4 := func() any { if (!(alEqual((mask & 16), 0))) { return alCons("hp", e5) }; return e5 }()
		e3 := func() any { if (!(alEqual((mask & 8), 0))) { return alCons("move", e4) }; return e4 }()
		e2 := func() any { if (!(alEqual((mask & 4), 0))) { return alCons("alloc", e3) }; return e3 }()
		e1 := func() any { if (!(alEqual((mask & 2), 0))) { return alCons("write", e2) }; return e2 }()
		if (!(alEqual((mask & 1), 0))) {
			return alCons("read", e1)
		} else {
			return e1
		}
	}
}

// Maps a capability name (io, fs-ro, fs-rw, fs, net, ..., ffi) to its bitmask value.
func xaAirCapBit(name string) int64 {
	if alEqual(name, "io") {
		return 1
	} else if alEqual(name, "fs-ro") {
		return 2
	} else if alEqual(name, "fs-rw") {
		return 4
	} else if alEqual(name, "fs") {
		return 6
	} else if alEqual(name, "net") {
		return 8
	} else if alEqual(name, "exec") {
		return 16
	} else if alEqual(name, "actors") {
		return 32
	} else if alEqual(name, "jit") {
		return 64
	} else if alEqual(name, "try") {
		return 128
	} else if alEqual(name, "dyn") {
		return 256
	} else if alEqual(name, "ffi") {
		return 512
	} else if alEqual(name, "io+ffi") {
		return 513
	} else if alEqual(name, "io+fs-ro") {
		return 3
	} else if alEqual(name, "io+fs-rw") {
		return 5
	} else {
		return 0
	}
}

// Decodes a 10-bit capability bitmask (0..1023) into its canonical ordered list of capability names.
func xaAirCapNames(mask any) XaAirStrList {
	if ((!numberp(mask)) || (mask < 0) || (mask > 1023)) {
		return nil
	} else {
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
}

// Checks whether required capabilities are permitted, treating fs-rw as implying fs-ro.
func xaAirCapAllowedP(req any, allowed any) bool {
	if ((!numberp(req)) ||
		(!numberp(allowed)) ||
		(req < 0) ||
		(req > 1023) ||
		(allowed < 0) ||
		(allowed > 1023)) {
		return nil
	} else {
		eff := func() any { if (!(alEqual((allowed & 4), 0))) { return (allowed | 2) }; return allowed }()
		return alEqual((req & eff), req)
	}
}

// Named target capability-deny bitmasks derived directly from canonical capability bits (io=1..ffi=512).
func xaTgtCapDenyIos() AlInt {
	return (xaAirCapBit("exec") | xaAirCapBit("jit"))
}

// Return the Windows x64 denied capability bitmask (!jit until W^X JIT support is added).
func xaTgtCapDenyWin64() AlInt {
	return xaAirCapBit("jit")
}

// Return the Android NDK denied capability bitmask (!exec | !jit): app sandboxes forbid exec and W^X JIT pages, while
// actors run on Bionic pthreads (stock OS-thread actors and the --acr epoll green-actor runtime).
func xaTgtCapDenyAndroid() AlInt {
	return (xaAirCapBit("exec") | xaAirCapBit("jit"))
}

// Reject capabilities without a runtime implementation on browser wasm32.
func xaTgtCapDenyWasmUnknown() AlInt {
	return (xaAirCapBit("try") | (xaAirCapBit("fs-ro") | (xaAirCapBit("fs-rw") | (xaAirCapBit("net") | (xaAirCapBit("exec") | (xaAirCapBit("actors") | xaAirCapBit("jit")))))))
}

// WASI implements stdio and clocks but not filesystem access or xa-try, so use the same deny mask.
func xaTgtCapDenyWasmWasi() AlInt {
	return xaTgtCapDenyWasmUnknown()
}

// Return the freestanding denied capability bitmask covering all 10 canonical capability bits (io=1..ffi=512).
func xaTgtCapDenyFreestanding() AlInt {
	return 1023
}

// Lookup canonical target descriptor (name isa os obj-fmt sym-pfx macho-plat caps-deny impl-chain) or nil.
func xaTgtLookup(rawName any) any {
	if (!stringp(rawName)) {
		return nil
	} else {
		s := stringDowncase(rawName)
		if (alEqual(s, "x86-64-linux") || alEqual(s, "x86_64-linux") || alEqual(s, "x86-64")) {
			return []any{
				"x86-64-linux",
				"x86-64",
				"linux",
				"elf64",
				"",
				0,
				0,
				[]any{"x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"},
			}
		} else if (alEqual(s, "aarch64-linux") || alEqual(s, "arm64-linux") || alEqual(s, "aarch64")) {
			return []any{
				"aarch64-linux",
				"aarch64",
				"linux",
				"elf64",
				"",
				0,
				0,
				[]any{"aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"},
			}
		} else if (alEqual(s, "aarch64-apple-darwin") ||
			alEqual(s, "arm64-apple-darwin") ||
			alEqual(s, "arm64-macos") ||
			alEqual(s, "aarch64-darwin")) {
			return []any{
				"aarch64-apple-darwin",
				"aarch64",
				"darwin",
				"macho64",
				"_",
				1,
				0,
				[]any{"aarch64-apple-darwin", "darwin", "apple", "aarch64", "portable"},
			}
		} else if (alEqual(s, "aarch64-apple-ios") || alEqual(s, "arm64-ios")) {
			return []any{
				"aarch64-apple-ios",
				"aarch64",
				"ios",
				"macho64",
				"_",
				2,
				xaTgtCapDenyIos(),
				[]any{"aarch64-apple-ios", "ios", "apple", "aarch64", "portable"},
			}
		} else if (alEqual(s, "aarch64-apple-ios-sim") || alEqual(s, "arm64-ios-sim")) {
			return []any{
				"aarch64-apple-ios-sim",
				"aarch64",
				"ios-sim",
				"macho64",
				"_",
				7,
				xaTgtCapDenyIos(),
				[]any{"aarch64-apple-ios-sim", "ios-sim", "ios", "apple", "aarch64", "portable"},
			}
		} else if (alEqual(s, "aarch64-linux-android") ||
			alEqual(s, "aarch64-android") ||
			alEqual(s, "arm64-android") ||
			alEqual(s, "android-arm64")) {
			return []any{
				"aarch64-linux-android",
				"aarch64",
				"android",
				"elf64",
				"",
				0,
				xaTgtCapDenyAndroid(),
				[]any{"aarch64-linux-android", "android", "linux-kernel", "aarch64", "portable"},
			}
		} else if (alEqual(s, "x86-64-linux-android") ||
			alEqual(s, "x86_64-linux-android") ||
			alEqual(s, "android-x64")) {
			return []any{
				"x86-64-linux-android",
				"x86-64",
				"android",
				"elf64",
				"",
				0,
				xaTgtCapDenyAndroid(),
				[]any{"x86-64-linux-android", "android", "linux-kernel", "x86-64", "portable"},
			}
		} else if (alEqual(s, "x86-64-pc-windows-msvc") ||
			alEqual(s, "x86_64-pc-windows-msvc") ||
			alEqual(s, "x86-64-windows") ||
			alEqual(s, "win64")) {
			return []any{
				"x86-64-pc-windows-msvc",
				"x86-64",
				"windows",
				"coff64",
				"",
				0,
				xaTgtCapDenyWin64(),
				[]any{"x86-64-pc-windows-msvc", "windows", "x86-64", "portable"},
			}
		} else if (alEqual(s, "wasm32-unknown-unknown") || alEqual(s, "wasm32") || alEqual(s, "wasm32-web")) {
			return []any{
				"wasm32-unknown-unknown",
				"wasm32",
				"wasm",
				"wasm32",
				"",
				0,
				xaTgtCapDenyWasmUnknown(),
				[]any{"wasm32-unknown-unknown", "wasm32", "portable"},
			}
		} else if (alEqual(s, "wasm32-wasi") || alEqual(s, "wasm32-wasip1")) {
			return []any{
				"wasm32-wasi",
				"wasm32",
				"wasi",
				"wasm32",
				"",
				0,
				xaTgtCapDenyWasmWasi(),
				[]any{"wasm32-wasi", "wasi", "wasm32", "portable"},
			}
		} else if (alEqual(s, "x86-64-none") ||
			alEqual(s, "x86_64-none") ||
			alEqual(s, "x86_64-unknown-none") ||
			alEqual(s, "x86-64-unknown-none") ||
			alEqual(s, "x86_64-none-elf")) {
			return []any{
				"x86-64-none",
				"x86-64",
				"none",
				"elf64",
				"",
				0,
				xaTgtCapDenyFreestanding(),
				[]any{"x86-64-none", "freestanding", "x86-64", "portable"},
			}
		} else if (alEqual(s, "aarch64-none") ||
			alEqual(s, "arm64-none") ||
			alEqual(s, "aarch64-unknown-none") ||
			alEqual(s, "aarch64-none-elf")) {
			return []any{
				"aarch64-none",
				"aarch64",
				"none",
				"elf64",
				"",
				0,
				xaTgtCapDenyFreestanding(),
				[]any{"aarch64-none", "freestanding", "aarch64", "portable"},
			}
		} else {
			return nil
		}
	}
}

// Return the canonical triple name string of a target descriptor.
func xaTgtName(td any) any {
	return nth(0, td)
}

// Return the ISA string ("x86-64", "aarch64", or "wasm32") of a target descriptor.
func xaTgtIsa(td any) any {
	return nth(1, td)
}

// Return the OS string ("linux", "darwin", "ios", "ios-sim", "android", "windows", "wasm", or "wasi").
func xaTgtOs(td any) any {
	return nth(2, td)
}

// Return the object format string ("elf64", "macho64", "coff64", or "wasm32") of a target descriptor.
func xaTgtObjFmt(td any) any {
	return nth(3, td)
}

// Return the C symbol prefix string ("" on Linux/Android/Win64/Wasm32, "_" on Apple).
func xaTgtSymPfx(td any) any {
	return nth(4, td)
}

// Return the bitmask of capabilities denied at compile time on this target.
func xaTgtCapsDeny(td any) any {
	return nth(6, td)
}

// Return the ordered (impl ...) fallback key chain for this target descriptor.
func xaTgtImplChain(td any) any {
	return nth(7, td)
}

// Return true when target descriptor represents any Apple OS (macOS, iOS, or iOS Simulator).
func xaTgtAppleP(td any) any {
	return alEqual(nth(3, td), "macho64")
}

// Return true when target descriptor represents macOS (aarch64-apple-darwin).
func xaTgtDarwinP(td any) any {
	return alEqual(nth(2, td), "darwin")
}

// Return true when target descriptor represents iOS device or iOS Simulator.
func xaTgtIosP(td any) any {
	return (alEqual(nth(2, td), "ios") || alEqual(nth(2, td), "ios-sim"))
}

// Return true when target descriptor represents pure GNU/static Linux (x86-64 or AArch64).
func xaTgtLinuxP(td any) any {
	return alEqual(nth(2, td), "linux")
}

// Return true when target descriptor represents Android NDK (aarch64 or x86-64).
func xaTgtAndroidP(td any) any {
	return alEqual(nth(2, td), "android")
}

// Return true when target descriptor uses the Linux kernel ABI (Linux or Android).
func xaTgtLinuxKernelP(td any) any {
	return alOr(xaTgtLinuxP(td), func() any { return xaTgtAndroidP(td) })
}

// Return true when target descriptor represents Windows x64.
func xaTgtWindowsP(td any) any {
	return alEqual(nth(2, td), "windows")
}

// Return true when target descriptor uses the Windows x64 ABI.
func xaTgtWin64AbiP(td any) any {
	return alAnd(xaTgtX64P(td), func() any { return xaTgtWindowsP(td) })
}

// Return true when target impl-chain list contains tag string.
func xaTgtImplHasP(xs any, tag any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), tag) {
		return true
	} else {
		return xaTgtImplHasP(alTail(xs), tag)
	}
}

// Return true when x86-64 target pins r15 as TC instead of gs: (Win64, Android x64, or Linux --lib-tc=r15).
func xaTgtTcR15P(td any) any {
	return alOr(
		xaTgtWin64AbiP(td),
		func() any {
			return alAnd(
				xaTgtX64P(td),
				func() any {
					return alOr(xaTgtAndroidP(td), func() any { return xaTgtImplHasP(nth(7, td), "tc-r15") })
				},
			)
		},
	)
}

// Return true when target descriptor uses the WebAssembly 32-bit ISA.
func xaTgtWasmP(td any) any {
	return alEqual(nth(1, td), "wasm32")
}

// Return true when target descriptor represents WASI Preview 1 (wasm32-wasi).
func xaTgtWasiP(td any) any {
	return alEqual(nth(2, td), "wasi")
}

// Return true when target descriptor emits PE/COFF x86-64 relocatable objects.
func xaTgtCoffP(td any) any {
	return alEqual(nth(3, td), "coff64")
}

// Return true when target descriptor uses the x86-64 ISA.
func xaTgtX64P(td any) any {
	return alEqual(nth(1, td), "x86-64")
}

// Return true when target descriptor uses the AArch64 ISA.
func xaTgtA64P(td any) any {
	return alEqual(nth(1, td), "aarch64")
}

// Return true when target descriptor represents a freestanding bare-metal target (os = "none").
func xaTgtFreestandingP(td any) any {
	return alEqual(nth(2, td), "none")
}

// Validates that a trap reason name belongs to the fixed set of AIR runtime traps.
func xaAirTrapValidP(name string) bool {
	return (alEqual(name, "type") ||
		alEqual(name, "pair") ||
		alEqual(name, "int") ||
		alEqual(name, "i64") ||
		alEqual(name, "bounds") ||
		alEqual(name, "div0") ||
		alEqual(name, "arity") ||
		alEqual(name, "overflow") ||
		alEqual(name, "cap") ||
		alEqual(name, "stack") ||
		alEqual(name, "fuel") ||
		alEqual(name, "oom") ||
		alEqual(name, "user"))
}

// Recognizes explicit hardware I/O orderings, which are valid only on l.fence.
func xaAirIoOrdP(name any) bool {
	return (alEqual(name, "io-acq") || alEqual(name, "io-rel") || alEqual(name, "io-seq"))
}

// Recognizes the shared AIR ordering vocabulary; the verifier enforces per-op legality.
func xaAirOrdValidP(name any) bool {
	return (alEqual(name, "rlx") ||
		alEqual(name, "acq") ||
		alEqual(name, "rel") ||
		alEqual(name, "acqrel") ||
		alEqual(name, "sc") ||
		alTruthy(xaAirIoOrdP(name)))
}

// Returns (list kind-num tag min-off max-off var-size-p) or nil
func xaAirKindInfoLo(name any) any {
	if alEqual(name, "bigint") {
		return []any{48, 6, -6, -1, true}
	} else if alEqual(name, "cell") {
		return []any{40, 5, -5, 3, nil}
	} else if alEqual(name, "closure") {
		return []any{32, 4, -4, -1, true}
	} else if alEqual(name, "ext-bytes") {
		return []any{64, 5, -5, 35, nil}
	} else if alEqual(name, "f32-vec") {
		return []any{88, 5, -5, -1, true}
	} else if alEqual(name, "f64") {
		return []any{216, 5, -5, 3, nil}
	} else if alEqual(name, "f64-vec") {
		return []any{56, 5, -5, -1, true}
	} else if alEqual(name, "future") {
		return []any{176, 5, -5, 11, nil}
	} else if alEqual(name, "hnode") {
		return []any{232, 5, -5, -1, true}
	} else if alEqual(name, "i32-vec") {
		return []any{184, 5, -5, -1, true}
	} else if alEqual(name, "i64-vec") {
		return []any{136, 5, -5, -1, true}
	} else if alEqual(name, "map") {
		return []any{168, 5, -5, 11, nil}
	} else if alEqual(name, "mut-bytes") {
		return []any{96, 5, -5, 27, nil}
	} else {
		return nil
	}
}

// Upper lookup partition (pair..vec) mapping heap header kinds to (kind-num tag min-off max-off var-size-p).
func xaAirKindInfoHi(name any) any {
	if alEqual(name, "pair") {
		return []any{8, 1, -1, 15, nil}
	} else if alEqual(name, "pid") {
		return []any{72, 5, -5, 3, nil}
	} else if alEqual(name, "raw-f64-struct") {
		return []any{120, 5, -5, -1, true}
	} else if alEqual(name, "raw-i64-struct") {
		return []any{152, 5, -5, -1, true}
	} else if alEqual(name, "slice") {
		return []any{200, 5, -5, 19, nil}
	} else if alEqual(name, "strbuf") {
		return []any{208, 5, -5, -1, true}
	} else if alEqual(name, "string") {
		return []any{16, 2, -2, -1, true}
	} else if alEqual(name, "symbol") {
		return []any{24, 3, -3, 21, nil}
	} else if alEqual(name, "u8-vec") {
		return []any{248, 5, -5, -1, true}
	} else if alEqual(name, "vec") {
		return []any{104, 5, -5, -1, true}
	} else {
		return nil
	}
}

// Dispatches heap object header kind metadata lookup across the split alphabetical tables.
func xaAirKindInfo(name any) any {
	if ((!stringp(name)) || (alLen(name) == 0)) {
		return nil
	} else if (alAt(name, 0) < 112) {
		return xaAirKindInfoLo(name)
	} else {
		return xaAirKindInfoHi(name)
	}
}

// Returns (list off scanned-p) or nil
func xaAirTcSlotInfoLo(name any) any {
	if alEqual(name, "arena-base") {
		return []any{65488, nil}
	} else if alEqual(name, "arena-depth") {
		return []any{65496, nil}
	} else if alEqual(name, "arena-epoch") {
		return []any{70112, nil}
	} else if alEqual(name, "arena-epoch-gen") {
		return []any{70120, nil}
	} else if alEqual(name, "arena-epochs") {
		return []any{72192, nil}
	} else if alEqual(name, "arena-stack") {
		return []any{63424, nil}
	} else if alEqual(name, "base") {
		return []any{0, nil}
	} else if alEqual(name, "caps-mask") {
		return []any{496, nil}
	} else if alEqual(name, "catch-records") {
		return []any{8704, nil}
	} else if alEqual(name, "catch-top") {
		return []any{208, nil}
	} else if alEqual(name, "efw") {
		return []any{66560, nil}
	} else if alEqual(name, "equal-depth") {
		return []any{440, nil}
	} else if alEqual(name, "errbuf") {
		return []any{65536, nil}
	} else if alEqual(name, "extra-argc") {
		return []any{200, nil}
	} else if alEqual(name, "extra-args") {
		return []any{512, true}
	} else if alEqual(name, "ext-bytes-live-cnt") {
		return []any{73752, nil}
	} else if alEqual(name, "ext-bytes-owner-id") {
		return []any{73728, nil}
	} else if alEqual(name, "ext-bytes-tab-cap") {
		return []any{73744, nil}
	} else if alEqual(name, "ext-bytes-tab-ptr") {
		return []any{73736, nil}
	} else if alEqual(name, "ffi-cleanup-top") {
		return []any{70064, nil}
	} else if alEqual(name, "ffi-depth") {
		return []any{70040, nil}
	} else if alEqual(name, "ffi-host-gs") {
		return []any{70032, nil}
	} else if alEqual(name, "ffi-last-err") {
		return []any{70048, nil}
	} else if alEqual(name, "ffi-saved-fp") {
		return []any{70056, nil}
	} else if alEqual(name, "ffi-saved-hl") {
		return []any{70024, nil}
	} else if alEqual(name, "ffi-saved-hp") {
		return []any{70016, nil}
	} else if alEqual(name, "ffi-tramp-prev") {
		return []any{70072, nil}
	} else if alEqual(name, "fmt-depth") {
		return []any{448, nil}
	} else if alEqual(name, "gc-bytes-alloc") {
		return []any{160, nil}
	} else if alEqual(name, "gc-bytes-live") {
		return []any{168, nil}
	} else if alEqual(name, "gc-major-cnt") {
		return []any{152, nil}
	} else if alEqual(name, "gc-minor-cnt") {
		return []any{144, nil}
	} else {
		return nil
	}
}

// Middle lookup partition (is-major..old-start) mapping TC slot names to (offset scanned-p).
func xaAirTcSlotInfoMid(name any) any {
	if alEqual(name, "is-major") {
		return []any{96, nil}
	} else if alEqual(name, "jit-chain") {
		return []any{400, true}
	} else if alEqual(name, "jit-roots") {
		return []any{280, true}
	} else if alEqual(name, "mv-count") {
		return []any{216, nil}
	} else if alEqual(name, "mv-marker") {
		return []any{224, nil}
	} else if alEqual(name, "mv-roots") {
		return []any{232, true}
	} else if alEqual(name, "non-main") {
		return []any{272, nil}
	} else if alEqual(name, "nursery-end") {
		return []any{24, nil}
	} else if alEqual(name, "nursery-size") {
		return []any{32, nil}
	} else if alEqual(name, "nursery-start") {
		return []any{16, nil}
	} else if alEqual(name, "old-alt-end") {
		return []any{72, nil}
	} else if alEqual(name, "old-alt-start") {
		return []any{64, nil}
	} else if alEqual(name, "old-bump") {
		return []any{56, nil}
	} else if alEqual(name, "old-end") {
		return []any{48, nil}
	} else if alEqual(name, "old-start") {
		return []any{40, nil}
	} else {
		return nil
	}
}

// Upper lookup partition (remset-buf..weak-sym-head) mapping TC slot names to (offset scanned-p).
func xaAirTcSlotInfoHi(name any) any {
	if alEqual(name, "remset-buf") {
		return []any{120, nil}
	} else if alEqual(name, "remset-cap") {
		return []any{136, nil}
	} else if alEqual(name, "remset-count") {
		return []any{128, nil}
	} else if alEqual(name, "root-stash") {
		return []any{65480, true}
	} else if alEqual(name, "sandbox") {
		return []any{320, nil}
	} else if alEqual(name, "sb-stack-limit") {
		return []any{65472, nil}
	} else if alEqual(name, "semi-size") {
		return []any{80, nil}
	} else if alEqual(name, "stack-limit") {
		return []any{504, nil}
	} else if alEqual(name, "thread-kind") {
		return []any{8, nil}
	} else if alEqual(name, "weak-sym-dirty") {
		return []any{112, nil}
	} else if alEqual(name, "weak-sym-head") {
		return []any{104, nil}
	} else {
		return nil
	}
}

// Dispatches thread-context (TC) slot metadata lookup by first character across three partitions.
func xaAirTcSlotInfo(name any) any {
	if ((!stringp(name)) || (alLen(name) == 0)) {
		return nil
	} else {
		c0 := alAt(name, 0)
		if (c0 < 105) {
			return xaAirTcSlotInfoLo(name)
		} else if (c0 < 114) {
			return xaAirTcSlotInfoMid(name)
		} else {
			return xaAirTcSlotInfoHi(name)
		}
	}
}

// Identifies the small set of TC slots accessible to non-privileged AIR code (extra-args and mv slots).
func xaAirTcSlotPublicP(slot any) any {
	return (alEqual(slot, "extra-args") ||
		alEqual(slot, "mv-roots") ||
		alEqual(slot, "extra-argc") ||
		alEqual(slot, "mv-count") ||
		alEqual(slot, "mv-marker"))
}

// Returns the 64-bit word count of a named TC slot for bounds-checking indexed TC accesses.
func xaAirTcSlotQwords(slot any) any {
	if alEqual(slot, "mv-roots") {
		return 4
	} else if alEqual(slot, "extra-args") {
		return 1024
	} else if alEqual(slot, "jit-roots") {
		return 2
	} else if alEqual(slot, "sandbox") {
		return 10
	} else if alEqual(slot, "catch-records") {
		return 6836
	} else if alEqual(slot, "arena-stack") {
		return 256
	} else if alEqual(slot, "arena-epochs") {
		return 64
	} else if alEqual(slot, "errbuf") {
		return 128
	} else if alEqual(slot, "efw") {
		return 8
	} else if (!(xaAirTcSlotInfo(slot) == nil)) {
		return 1
	} else {
		return 0
	}
}

// Validates an atomic or structured AIR refinement fact (fix, kind, tag, range, len-of, len-is, len-class, etc.).
func xaAirFactValidP(f any) any {
	if stringp(f) {
		return (alEqual(f, "fix") ||
			alEqual(f, "nonzero") ||
			alEqual(f, "immutable") ||
			alEqual(f, "unique") ||
			alEqual(f, "young") ||
			alEqual(f, "noescape") ||
			alEqual(f, "nogc-imm"))
	} else if (pairp(f) && alTruthy(xaAirProperListP(f))) {
		hd := alHead(f)
		n := xaListLen(f)
		if (alEqual(hd, "kind") && alEqual(n, 2)) {
			return (stringp(nth(1, f)) && (alEqual(nth(1, f), "list") || (!(xaAirKindInfo(nth(1, f)) == nil))))
		} else if (alEqual(hd, "tag") && alEqual(n, 2)) {
			tg := nth(1, f)
			return (numberp(tg) && (tg >= 0) && (tg <= 7))
		} else if (alEqual(hd, "range") && alEqual(n, 3)) {
			lo := nth(1, f)
			hi := nth(2, f)
			return (numberp(lo) && numberp(hi) && (lo <= hi))
		} else if (alEqual(hd, "len-of") && alEqual(n, 2)) {
			return (stringp(nth(1, f)) && (alLen(nth(1, f)) > 0))
		} else if (alEqual(hd, "len-is") && alEqual(n, 2)) {
			k := nth(1, f)
			return (numberp(k) && (f64p(k) == nil) && (k >= 0) && (k <= 1048576))
		} else if (alEqual(hd, "len-class") && alEqual(n, 2)) {
			return (stringp(nth(1, f)) && (alLen(nth(1, f)) > 0))
		} else if (alEqual(hd, "len-lin") && (n >= 2) && (n <= 6)) {
			return xaAirFactLenLinOkP(nth(1, f), alTail(alTail(f)))
		} else if (alEqual(hd, "shape") && alEqual(n, 2)) {
			return (stringp(nth(1, f)) && (alLen(nth(1, f)) > 0))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True for one `(C P)` term of a `len-lin` fact: integer coefficient `1 <= C <= 2^16` over a named peer `P`.
func xaAirFactLenLinTermOkP(tm any) any {
	return alAnd(
		pairp(tm),
		func() any {
			return alAnd(
				xaAirProperListP(tm),
				func() any {
					return alAnd(
						(xaListLen(tm) == 2),
						func() any {
							return func() any {
								c := nth(0, tm)
								p := nth(1, tm)
								return (numberp(c) && (f64p(c) == nil) && (c >= 1) && (c <= 65536) && stringp(p) && (alLen(p) > 0))
							}()
						},
					)
				},
			)
		},
	)
}

// Validates the `len-lin` schema of Section 7.2: integer `K` with `|K| < 2^40` (`K >= 0` without terms) and
// 0..4 well-formed peer terms.
func xaAirFactLenLinOkP(k any, terms any) any {
	return alAnd(
		numberp(k),
		func() any {
			return alAnd(
				(f64p(k) == nil),
				func() any {
					return alAnd(
						(k < 1099511627776),
						func() any {
							return alAnd(
								(k > -1099511627776),
								func() any {
									return alAnd(
										(pairp(terms) || (k >= 0)),
										func() any {
											return alAnd((xaListLen(terms) <= 4), func() any { return xaAirFactLenLinTermsOkP(terms) })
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

// True when every element of a proper `len-lin` term list passes `xa-air-fact-len-lin-term-ok-p`.
func xaAirFactLenLinTermsOkP(terms any) any {
	if (terms == nil) {
		return true
	} else if (!pairp(terms)) {
		return nil
	} else if alTruthy(xaAirFactLenLinTermOkP(alHead(terms))) {
		return xaAirFactLenLinTermsOkP(alTail(terms))
	} else {
		return nil
	}
}

// True for a valid fact that names another value of the same function (`len-of`, `len-lin` with peer terms);
// such facts must be dropped or renamed whenever their carrier is copied out of that function.
func xaAirFactPeerP(f any) any {
	return alAnd(
		pairp(f),
		func() any {
			return alAnd(
				xaAirFactValidP(f),
				func() any {
					return (alEqual(alHead(f), "len-of") || (alEqual(alHead(f), "len-lin") && pairp(alTail(alTail(f)))))
				},
			)
		},
	)
}

// Tests whether a valid AIR fact is dynamically checkable at runtime vs. static ownership metadata.
func xaAirFactDynP(f any) any {
	if (!alTruthy(xaAirFactValidP(f))) {
		return nil
	} else if stringp(f) {
		return (alEqual(f, "fix") || alEqual(f, "nonzero"))
	} else if (alEqual(alHead(f), "len-is") ||
		alEqual(alHead(f), "len-class") ||
		alEqual(alHead(f), "len-lin")) {
		return nil
	} else if alEqual(alHead(f), "shape") {
		return true
	} else {
		return true
	}
}

// Operation metadata table for AIR-H fixnum arithmetic, bitwise, and comparison ops (h.fx.*).
func xaAirOpInfoHFx(op any) any {
	if alEqual(op, "h.fx.add") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.sub") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.mul") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.div") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.mod") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.and") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.or") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.xor") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.shl") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.shr") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.eq") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.lt") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.le") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.gt") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.fx.ge") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else {
		return nil
	}
}

// Operation metadata table for AIR-H h.c* ops (constants, checks, pairs, closures, catches, cases).
func xaAirOpInfoHC(op any) any {
	if alEqual(op, "h.const") {
		return []any{"h", "op", 1, 1, 0, 0}
	} else if alEqual(op, "h.check") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.cons") {
		return []any{"h", "op", 2, 2, 28, 17}
	} else if alEqual(op, "h.car") {
		return []any{"h", "op", 1, 1, 33, 16}
	} else if alEqual(op, "h.cdr") {
		return []any{"h", "op", 1, 1, 33, 16}
	} else if alEqual(op, "h.clo.new") {
		return []any{"h", "op", 1, -1, 28, 17}
	} else if alEqual(op, "h.catch.enter") {
		return []any{"h", "op", 1, 1, 56, 128}
	} else if alEqual(op, "h.catch.exit") {
		return []any{"h", "op", 0, -1, 24, 273}
	} else if alEqual(op, "h.catch-ret") {
		return []any{"h", "term", 0, -1, 280, 17}
	} else if alEqual(op, "h.case") {
		return []any{"h", "op", 2, -1, 32, 0}
	} else {
		return nil
	}
}

// Operation metadata table for AIR-H h.a*..h.m* ops (generic arithmetic, arenas, f64 box, maps, mv-call).
func xaAirOpInfoHAm(op any) any {
	if alEqual(op, "h.add") {
		return []any{"h", "op", 2, 2, 60, 17}
	} else if alEqual(op, "h.arena.enter") {
		return []any{"h", "op", 0, 0, 48, 32}
	} else if alEqual(op, "h.arena.exit") {
		return []any{"h", "op", 1, -1, 60, 65}
	} else if alEqual(op, "h.div") {
		return []any{"h", "op", 2, 2, 60, 17}
	} else if alEqual(op, "h.eq") {
		return []any{"h", "op", 2, 2, 0, 0}
	} else if alEqual(op, "h.equal") {
		return []any{"h", "op", 2, 2, 1, 16}
	} else if alEqual(op, "h.f64.box") {
		return []any{"h", "op", 1, 1, 28, 17}
	} else if alEqual(op, "h.f64.unbox") {
		return []any{"h", "op", 1, 1, 32, 0}
	} else if alEqual(op, "h.fuel") {
		return []any{"h", "op", 0, 1, 32, 16}
	} else if alEqual(op, "h.ge") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.gt") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.is") {
		return []any{"h", "op", 2, 2, 0, 0}
	} else if alEqual(op, "h.le") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.lt") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.mul") {
		return []any{"h", "op", 2, 2, 60, 17}
	} else if alEqual(op, "h.mod") {
		return []any{"h", "op", 2, 2, 60, 17}
	} else if alEqual(op, "h.map.get") {
		return []any{"h", "op", 2, 2, 33, 16}
	} else if alEqual(op, "h.map.put") {
		return []any{"h", "op", 3, 3, 60, 17}
	} else if alEqual(op, "h.map.put.reuse") {
		return []any{"h", "op", 3, 3, 62, 19}
	} else if alEqual(op, "h.mv.call") {
		return []any{"h", "op", 1, -1, 127, 17}
	} else {
		return nil
	}
}

// Operation metadata table for AIR-H h.n*..h.z* ops (predicates, refinement, strings, structs, vectors).
func xaAirOpInfoHNz(op any) any {
	if alEqual(op, "h.null?") {
		return []any{"h", "op", 1, 1, 0, 0}
	} else if alEqual(op, "h.num.eq") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.ne") {
		return []any{"h", "op", 2, 2, 0, 0}
	} else if alEqual(op, "h.refine") {
		return []any{"h", "op", 2, 2, 0, 4}
	} else if alEqual(op, "h.rev.reuse") {
		return []any{"h", "op", 1, 2, 62, 19}
	} else if alEqual(op, "h.sub") {
		return []any{"h", "op", 2, 2, 60, 17}
	} else if alEqual(op, "h.str.len") {
		return []any{"h", "op", 1, 1, 32, 0}
	} else if alEqual(op, "h.str.byte") {
		return []any{"h", "op", 2, 2, 32, 0}
	} else if alEqual(op, "h.str.cat") {
		return []any{"h", "op", 2, -1, 60, 17}
	} else if alEqual(op, "h.struct.new") {
		return []any{"h", "op", 1, -1, 60, 17}
	} else if alEqual(op, "h.struct.get") {
		return []any{"h", "op", 2, 3, 32, 0}
	} else if alEqual(op, "h.vec.new") {
		return []any{"h", "op", 0, -1, 60, 17}
	} else if alEqual(op, "h.vec.ref") {
		return []any{"h", "op", 2, 2, 33, 16}
	} else if alEqual(op, "h.vec.len") {
		return []any{"h", "op", 1, 1, 32, 0}
	} else if alEqual(op, "h.vec.set") {
		return []any{"h", "op", 3, 3, 60, 17}
	} else if alEqual(op, "h.vec.set.reuse") {
		return []any{"h", "op", 3, 3, 62, 19}
	} else {
		return nil
	}
}

// Dispatches AIR-H operation descriptor lookup by prefix character to keep Stage-0 cond chains shallow.
func xaAirOpInfoH(op any) any {
	if ((alLen(op) < 3) || (!(alAt(op, 1) == 46))) {
		return nil
	} else {
		c2 := alAt(op, 2)
		if (c2 == 99) {
			return xaAirOpInfoHC(op)
		} else if (c2 == 102) {
			if ((alLen(op) >= 4) && (alAt(op, 3) == 120)) {
				return xaAirOpInfoHFx(op)
			} else {
				return xaAirOpInfoHAm(op)
			}
		} else if (c2 <= 109) {
			return xaAirOpInfoHAm(op)
		} else {
			return xaAirOpInfoHNz(op)
		}
	}
}

// Operation metadata table for AIR-L l.a*..l.e* ops (integer arithmetic, alloc, bitcasts, CAS, casts).
func xaAirOpInfoLAe(op any) any {
	if alEqual(op, "l.add") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.add.ovf") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.add.c") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.and") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.alloc") {
		return []any{"l", "op", 2, 2, 28, 17}
	} else if alEqual(op, "l.alloc.fill") {
		return []any{"l", "op", 3, 3, 28, 17}
	} else if alEqual(op, "l.addr") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.alloca") {
		return []any{"l", "op", 1, 1, 0, 1024}
	} else if alEqual(op, "l.bitcast") {
		return []any{"l", "op", 1, 2, 0, 0}
	} else if alEqual(op, "l.bswap") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.cas") {
		return []any{"l", "op", 5, 5, 131, 24}
	} else if alEqual(op, "l.clz") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.ctz") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.cycles") {
		return []any{"l", "op", 0, 0, 129, 528}
	} else if alEqual(op, "l.clo.self") {
		return []any{"l", "op", 0, 0, 0, 0}
	} else if alEqual(op, "l.cpu.has") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.cvt.i64.f64") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.cvt.f64.i64") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.cvt.f32.f64") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.cvt.f64.f32") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.eq") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else {
		return nil
	}
}

// Operation metadata table for AIR-L l.f*..l.l* ops (floats, fences, heap/frame pointers, loads).
func xaAirOpInfoLFl(op any) any {
	if alEqual(op, "l.fadd") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.fsub") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.fmul") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.fdiv") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if (alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc")) {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.fma") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "l.fmsub") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "l.f16.widen") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.f16.narrow") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.fcmp") {
		return []any{"l", "op", 2, 3, 0, 0}
	} else if alEqual(op, "l.fmin") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.fmax") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.fence") {
		return []any{"l", "op", 0, 1, 128, 24}
	} else if alEqual(op, "l.fp.get") {
		return []any{"l", "op", 0, 0, 1, 1040}
	} else if alEqual(op, "l.fix.word") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.ge") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.gt") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.hp.get") {
		return []any{"l", "op", 0, 0, 1, 1040}
	} else if alEqual(op, "l.hp.set") {
		return []any{"l", "op", 1, 1, 16, 1040}
	} else if alEqual(op, "l.hl.get") {
		return []any{"l", "op", 0, 0, 1, 1040}
	} else if alEqual(op, "l.hl.set") {
		return []any{"l", "op", 1, 1, 16, 1040}
	} else if alEqual(op, "l.i64.to.ptr") {
		return []any{"l", "op", 1, 1, 0, 1024}
	} else if alEqual(op, "l.icache.flush") {
		return []any{"l", "op", 2, 2, 128, 1024}
	} else if alEqual(op, "l.isa") {
		return []any{"l", "op", 0, 4, 131, 1552}
	} else if alEqual(op, "l.le") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.lt") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.load") {
		return []any{"l", "op", 3, 3, 1, 16}
	} else if alEqual(op, "l.load.imm") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "l.load.vol") {
		return []any{"l", "op", 3, 3, 129, 528}
	} else if alEqual(op, "l.loadx") {
		return []any{"l", "op", 4, 5, 1, 16}
	} else if alEqual(op, "l.load.acq") {
		return []any{"l", "op", 3, 3, 129, 24}
	} else if alEqual(op, "l.load.sc") {
		return []any{"l", "op", 3, 3, 129, 24}
	} else {
		return nil
	}
}

// Operation metadata table for AIR-L l.m*..l.p* ops (memcpy/memset, multiply, bitwise, raw pointer math).
func xaAirOpInfoLMp(op any) any {
	if alEqual(op, "l.memcpy") {
		return []any{"l", "op", 3, 3, 3, 16}
	} else if alEqual(op, "l.memset") {
		return []any{"l", "op", 3, 3, 2, 16}
	} else if alEqual(op, "l.mul") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.mul.ovf") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.mulh") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.ne") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.neg") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.not") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.or") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.popcnt") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.ptr.to.i64") {
		return []any{"l", "op", 1, 1, 0, 1024}
	} else if alEqual(op, "l.ptr.add") {
		return []any{"l", "op", 2, 2, 0, 1024}
	} else {
		return nil
	}
}

// Operation metadata table for AIR-L l.r*..l.s* ops (shifts, signed div/rem, select, stores, syscalls).
func xaAirOpInfoLRs(op any) any {
	if alEqual(op, "l.rotr32") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.sar") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.sdiv") {
		return []any{"l", "op", 2, 2, 32, 0}
	} else if alEqual(op, "l.select") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "l.sext") {
		return []any{"l", "op", 1, 2, 0, 0}
	} else if alEqual(op, "l.shl") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.shr") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.spin-hint") {
		return []any{"l", "op", 0, 0, 128, 24}
	} else if alEqual(op, "l.srem") {
		return []any{"l", "op", 2, 2, 32, 0}
	} else if alEqual(op, "l.store") {
		return []any{"l", "op", 4, 4, 2, 16}
	} else if alEqual(op, "l.store.vol") {
		return []any{"l", "op", 4, 4, 130, 528}
	} else if alEqual(op, "l.storex") {
		return []any{"l", "op", 5, 6, 2, 16}
	} else if alEqual(op, "l.store.wb") {
		return []any{"l", "op", 3, 4, 2, 16}
	} else if alEqual(op, "l.store.rel") {
		return []any{"l", "op", 4, 4, 130, 24}
	} else if alEqual(op, "l.store.sc") {
		return []any{"l", "op", 4, 4, 130, 24}
	} else if alEqual(op, "l.sub") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.sub.ovf") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.sub.c") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.sym.addr") {
		return []any{"l", "op", 1, 1, 0, 1024}
	} else if alEqual(op, "l.sys") {
		return []any{"l", "op", 1, 7, 227, 16}
	} else {
		return nil
	}
}

// Operation metadata table for AIR-L l.t*..l.z* ops (tagging, TC access, unsigned div/rem, atomics, casts).
func xaAirOpInfoLTz(op any) any {
	if alEqual(op, "l.tag") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.tc.load") {
		return []any{"l", "op", 1, 3, 1, 16}
	} else if alEqual(op, "l.tc.store") {
		return []any{"l", "op", 2, 4, 2, 16}
	} else if alEqual(op, "l.trunc") {
		return []any{"l", "op", 1, 2, 0, 0}
	} else if alEqual(op, "l.udiv") {
		return []any{"l", "op", 2, 2, 32, 0}
	} else if alEqual(op, "l.uge") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.ugt") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.ule") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.ult") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.umulh") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.urem") {
		return []any{"l", "op", 2, 2, 32, 0}
	} else if alEqual(op, "l.val.bits") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "l.val.from.i64") {
		return []any{"l", "op", 1, 1, 0, 1024}
	} else if alEqual(op, "l.xadd") {
		return []any{"l", "op", 4, 4, 131, 24}
	} else if alEqual(op, "l.xchg") {
		return []any{"l", "op", 4, 4, 131, 24}
	} else if alEqual(op, "l.xor") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "l.zext") {
		return []any{"l", "op", 1, 2, 0, 0}
	} else {
		return nil
	}
}

// Dispatches AIR-L operation descriptor lookup across the five alphabetical sub-tables.
func xaAirOpInfoL(op any) any {
	if ((alLen(op) < 3) || (!(alAt(op, 1) == 46))) {
		return nil
	} else {
		c2 := alAt(op, 2)
		if (c2 <= 101) {
			return xaAirOpInfoLAe(op)
		} else if (c2 <= 108) {
			return xaAirOpInfoLFl(op)
		} else if (c2 <= 112) {
			return xaAirOpInfoLMp(op)
		} else if (c2 <= 115) {
			return xaAirOpInfoLRs(op)
		} else {
			return xaAirOpInfoLTz(op)
		}
	}
}

// Operation metadata table for AIR-L SIMD vector ops (v.*). `v.widen` widens the low lanes of a vector to
// double-width lanes (f32 -> f64 exactly, i32 -> i64 sign-extended); `v.or` is the lane-wise bitwise OR; `v.extract` reads lane k (scalar type) or the k-th narrower sub-vector (vector type);
// `v.div` / `v.sqrt` are the lane-wise IEEE-754 `(vec f64 2)` (or x86-64 `(vec f64 4)`) quotient and square root (each
// lane exactly `l.fdiv` / `l.fsqrt`); `v.zeroupper` marks the end of a 256-bit region (x86-64 `vzeroupper`, a no-op elsewhere).
// `v.sdot` accumulates signed i16/i8 dot products in i32 lanes; FP16 conversions have separate width and lane rules.
func xaAirOpInfoV(op any) any {
	if alEqual(op, "v.load") {
		return []any{"l", "op", 3, 3, 1, 16}
	} else if alEqual(op, "v.store") {
		return []any{"l", "op", 4, 4, 2, 16}
	} else if alEqual(op, "v.add") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.sub") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.mul") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.div") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.sqrt") {
		return []any{"l", "op", 1, 1, 0, 0}
	} else if alEqual(op, "v.min") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.max") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.or") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.and") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.xor") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.fma") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "v.sdot") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "v.f16.widen") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.f16.narrow") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.broadcast") {
		return []any{"l", "op", 1, 2, 0, 0}
	} else if alEqual(op, "v.pack") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "v.packh") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "v.cmpeq") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.cmpgt") {
		return []any{"l", "op", 2, 2, 0, 0}
	} else if alEqual(op, "v.movemask") {
		return []any{"l", "op", 1, 2, 0, 0}
	} else if alEqual(op, "v.reduce") {
		return []any{"l", "op", 1, 3, 0, 0}
	} else if alEqual(op, "v.widen") {
		return []any{"l", "op", 1, 2, 0, 0}
	} else if alEqual(op, "v.extract") {
		return []any{"l", "op", 3, 3, 0, 0}
	} else if alEqual(op, "v.zeroupper") {
		return []any{"l", "op", 0, 0, 128, 0}
	} else {
		return nil
	}
}

// Operation metadata table for direct, unboxed, closure, runtime, and external C call instructions.
func xaAirOpInfoCall(op any) any {
	if alEqual(op, "call") {
		return []any{"both", "op", 1, -1, 127, 17}
	} else if alEqual(op, "call.u") {
		return []any{"both", "op", 1, -1, 127, 17}
	} else if alEqual(op, "call.clo") {
		return []any{"both", "op", 1, -1, 127, 17}
	} else if alEqual(op, "call.rt") {
		return []any{"both", "op", 1, -1, 127, 17}
	} else if alEqual(op, "call.ext") {
		return []any{"l", "op", 2, -1, 127, 1041}
	} else if alEqual(op, "call.ext.raw") {
		return []any{"l", "op", 2, -1, 35, 1040}
	} else {
		return nil
	}
}

// Operation metadata table for all AIR block terminators (jump, br, switch, ret, tailcalls, trap, etc.).
func xaAirOpInfoTerm(op any) any {
	if alEqual(op, "jump") {
		return []any{"both", "term", 1, -1, 0, 0}
	} else if alEqual(op, "br") {
		return []any{"both", "term", 3, 3, 0, 0}
	} else if alEqual(op, "switch") {
		return []any{"both", "term", 2, -1, 0, 0}
	} else if alEqual(op, "ret") {
		return []any{"both", "term", 0, -1, 0, 0}
	} else if alEqual(op, "tailcall") {
		return []any{"both", "term", 1, -1, 127, 16}
	} else if alEqual(op, "tailcall.u") {
		return []any{"both", "term", 1, -1, 127, 16}
	} else if alEqual(op, "tailcall.clo") {
		return []any{"both", "term", 1, -1, 127, 16}
	} else if alEqual(op, "tailcall.rt") {
		return []any{"both", "term", 1, -1, 127, 16}
	} else if alEqual(op, "h.catch-ret") {
		return []any{"h", "term", 0, -1, 280, 17}
	} else if alEqual(op, "trap") {
		return []any{"both", "term", 1, -1, 288, 16}
	} else if alEqual(op, "unreachable") {
		return []any{"both", "term", 0, 0, 256, 0}
	} else {
		return nil
	}
}

// Top-level operation table lookup returning (level cat min-args max-args eff-mask flags) for any opcode.
func xaAirOpInfo(op any) any {
	if ((!stringp(op)) || (alLen(op) == 0)) {
		return nil
	} else {
		c0 := alAt(op, 0)
		if (c0 == 104) {
			return xaAirOpInfoH(op)
		} else if (c0 == 108) {
			return xaAirOpInfoL(op)
		} else if (c0 == 118) {
			return xaAirOpInfoV(op)
		} else if (c0 == 99) {
			return xaAirOpInfoCall(op)
		} else {
			return xaAirOpInfoTerm(op)
		}
	}
}

// Formats a verifier diagnostic prefixed with [AIR verify], function name, optional block, and src span.
func xaAirVErrFmt(fnName any, blkName any, src any, msg string) string {
	p0 := alCat("[AIR verify] ", alStr(fnName))
	p1 := func() any { if (blkName == nil) { return p0 }; return xaCat4(p0, " (", alStr(blkName), ")") }()
	spos := func() any {
		if numberp(src) {
			return src
		} else if (vecp(src) && (alLen(src) >= 2) && alEq(alVecRef(src, 0), alSym("inl"))) {
			return alVecRef(src, 1)
		} else {
			return src
		}
	}()
	p2 := func() any { if (spos == nil) { return p1 }; return xaCat4(p1, " (src ", alStr(spos), ")") }()
	return xaCat3(p2, ": ", msg)
}

// Prepends a formatted AIR verifier diagnostic message to the accumulated error list.
func xaAirVPushErr(errs XaAirStrList, fnName any, blkName any, src any, msg string) XaAirStrList {
	return alCons(xaAirVErrFmt(fnName, blkName, src, msg), errs)
}

// Returns the number of basic blocks whether stored as a vector or a plain list.
func xaAirVNblks(blocks any) int64 {
	if vecp(blocks) {
		return alLen(blocks)
	} else {
		return xaListLen(blocks)
	}
}

// Indexes the i-th basic block in the compiler's vector representation or in a list fixture.
func xaAirVBlkAt(blocks any, i int64) any {
	if pairp(blocks) {
		return nth(i, blocks)
	} else if (blocks == nil) {
		return nil
	} else {
		return alVecRef(blocks, i)
	}
}

// Returns the instruction count of a block whether stored as a vector or a list.
func xaAirVNinsts(insts any) int64 {
	if vecp(insts) {
		return alLen(insts)
	} else {
		return xaListLen(insts)
	}
}

// Indexes the i-th instruction in the compiler's vector representation or in a list fixture.
func xaAirVInstAt(insts any, i int64) any {
	if pairp(insts) {
		return nth(i, insts)
	} else if (insts == nil) {
		return nil
	} else {
		return alVecRef(insts, i)
	}
}

// Safely extracts the SSA name from a (name type [facts]) parameter entry.
func xaAirVParamName(p any) any {
	if pairp(p) {
		return alHead(p)
	} else {
		return nil
	}
}

// Safely extracts the AIR type from a parameter entry.
func xaAirVParamType(p any) any {
	if (pairp(p) && pairp(alTail(p))) {
		return nth(1, p)
	} else {
		return nil
	}
}

// Safely extracts the refinement fact list from a parameter entry.
func xaAirVParamFacts(p any) any {
	if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) {
		return nth(2, p)
	} else {
		return nil
	}
}

// Safely extracts the SSA variable name from a (name type) instruction destination.
func xaAirVDstName(d any) any {
	if pairp(d) {
		return alHead(d)
	} else {
		return nil
	}
}

// Safely extracts the leading tag symbol (var, imm-i, blk-ref, etc.) from a parsed operand.
func xaAirVOpTag(op any) any {
	if pairp(op) {
		return alHead(op)
	} else {
		return nil
	}
}

// Reads the first payload field, returning nil on a short or malformed operand (inline cadr, zero `rt_b_nth` call).
func xaAirVOpArg1(op any) any {
	if pairp(op) {
		d := alTail(op)
		if pairp(d) {
			return alHead(d)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Reads the second payload field, returning nil on a short or malformed operand (inline caddr, zero `rt_b_nth` call).
func xaAirVOpArg2(op any) any {
	if pairp(op) {
		d := alTail(op)
		if pairp(d) {
			d2 := alTail(d)
			if pairp(d2) {
				return alHead(d2)
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Linearly tests whether a value is equal to any element of a list.
func xaAirVInListP[A any](x A, xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaAirVInListP(x, alTail(xs))
	}
}

// Tail-recursively deduplicates a list of integer block IDs while preserving first-seen order.
func xaAirVDedupIntsLoop(xs XaAirIntList, seen any, acc XaAirIntList) XaAirIntList {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if (!(alTruthy(xaSbHasP(x, seen)))) {
			return xaAirVDedupIntsLoop(alTail(xs), xaSbPut(x, true, seen), alCons(x, acc))
		} else {
			return xaAirVDedupIntsLoop(alTail(xs), seen, acc)
		}
	}
}

// Removes duplicate integer IDs from a list while preserving order.
func xaAirVDedupInts(xs XaAirIntList) XaAirIntList {
	return xaAirVDedupIntsLoop(xs, nil, nil)
}

// Tests bare tags and pair heads without formatting the whole pair for a normal tag key.
func xaAirVHasTagP(items []any, key string) bool {
	if (items == nil) {
		return nil
	} else {
		it := alHead(items)
		if alTruthy(func() any {
			if pairp(it) {
				return alOr(
					alEqual(alStr(alHead(it)), key),
					func() any {
						return alAnd(
							alOr(stringEqAt(key, 0, "("), func() any { return stringEqAt(key, 0, "'") }),
							func() any {
								return alEqual(alStr(it), key)
							},
						)
					},
				)
			} else {
				return alEqual(alStr(it), key)
			}
		}()) {
			return true
		} else {
			return xaAirVHasTagP(alTail(items), key)
		}
	}
}

// Looks up a (key val) pair in an attribute or fact list, returning (t . val) or nil.
func xaAirVGetTagVal(items []any, key string) any {
	if (items == nil) {
		return nil
	} else {
		it := alHead(items)
		tail := func() any { if pairp(it) { return alTail(it) }; return nil }()
		if (pairp(tail) && alEqual(alStr(alHead(it)), key)) {
			return alCons(true, alHead(tail))
		} else {
			return xaAirVGetTagVal(alTail(items), key)
		}
	}
}

// Counts how many (key ...) pair entries in a list match a given tag name.
func xaAirVCountTag(items []any, key string, acc int64) int64 {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		if (pairp(it) && alEqual(alStr(alHead(it)), key)) {
			return xaAirVCountTag(alTail(items), key, alWrap((acc + 1)))
		} else {
			return xaAirVCountTag(alTail(items), key, acc)
		}
	}
}

// Tests whether an attribute list contains a given attribute key.
func xaAirVHasAttrP(attrs []any, key string) bool {
	return xaAirVHasTagP(attrs, key)
}

// Retrieves the value associated with a key in an attribute list as (t . val) or nil.
func xaAirVGetAttr(attrs []any, key string) any {
	return xaAirVGetTagVal(attrs, key)
}

// Tests whether a refinement fact list contains a given fact name.
func xaAirVHasFactP(facts []any, fname string) bool {
	return xaAirVHasTagP(facts, fname)
}

// Retrieves the payload of a structured refinement fact as (t . val) or nil.
func xaAirVGetFact(facts []any, fname string) any {
	return xaAirVGetTagVal(facts, fname)
}

// Removes a key from a map-backed verifier set, treating nil as the empty set.
func xaAirVSetDel(k any, m any) any {
	if (m == nil) {
		return nil
	} else {
		return alDel(m, k)
	}
}

// Removes all block parameter SSA names from a map set (killing block-entry definitions).
func xaAirVSetDelParams(params any, m any) any {
	if (params == nil) {
		return m
	} else {
		return xaAirVSetDelParams(alTail(params), xaAirVSetDel(xaAirVParamName(alHead(params)), m))
	}
}

// Removes all instruction destination SSA names from a map set (killing instruction definitions).
func xaAirVSetDelDsts(dsts any, m any) any {
	if (dsts == nil) {
		return m
	} else {
		return xaAirVSetDelDsts(alTail(dsts), xaAirVSetDel(xaAirVDstName(alHead(dsts)), m))
	}
}

// Computes the union of two map-backed verifier sets with first-map values winning: one native unsorted `map-merge`
// (m2 overwritten by m1), avoiding a redundant pre-merge subset allocation.
func xaAirVSetUnion(m1 any, m2 any, orderedKeys any) any {
	if ((m1 == nil) || (alLen(m1) == 0)) {
		if (m2 == nil) {
			return map[any]any{}
		} else {
			return m2
		}
	} else if ((m2 == nil) || (alLen(m2) == 0) || alEq(m1, m2)) {
		return m1
	} else {
		return mapMerge(m2, m1)
	}
}

// True when every key of the non-empty map `m1` is a key of the map `m2` (one native unsorted merge).
func xaAirVSetKeysSubP(m1 any, m2 any) any {
	return (alEq(m1, m2) || (alLen(mapMerge(m2, m1)) == alLen(m2)))
}

// Retains keys present in both maps while keeping values from the first map.
func xaAirVSetInterLoop(keys any, m1 any, m2 any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		h1 := xaSbGet(k, m1)
		if ((!(h1 == nil)) && alTruthy(xaSbHasP(k, m2))) {
			return xaAirVSetInterLoop(alTail(keys), m1, m2, xaSbPut(k, alTail(h1), acc))
		} else {
			return xaAirVSetInterLoop(alTail(keys), m1, m2, acc)
		}
	}
}

// Computes the intersection of two map-backed verifier sets (values from the first map): `m1` itself when its keys
// all lie in `m2`, else a scan of the smaller map's keys.
func xaAirVSetInter(m1 any, m2 any, orderedKeys any) any {
	if ((m1 == nil) || (alLen(m1) == 0)) {
		return map[any]any{}
	} else if ((m2 == nil) || (alLen(m2) == 0)) {
		return map[any]any{}
	} else if (alLen(m1) <= alLen(m2)) {
		if alTruthy(xaAirVSetKeysSubP(m1, m2)) {
			return m1
		} else {
			return xaAirVSetInterLoop(mapKeys(m1), m1, m2, map[any]any{})
		}
	} else {
		return xaAirVSetInterLoop(mapKeys(m2), m1, m2, map[any]any{})
	}
}

// Tests set equality between two map-backed sets via cardinality and key containment.
func xaAirVSetEqP(m1 any, m2 any, orderedKeys any) any {
	n1 := func() any { if (m1 == nil) { return 0 }; return alLen(m1) }()
	n2 := func() any { if (m2 == nil) { return 0 }; return alLen(m2) }()
	if (!(n1 == n2)) {
		return nil
	} else if (n1 == 0) {
		return true
	} else {
		return xaAirVSetKeysSubP(m1, m2)
	}
}

// True when `new`, the xa-air-v-set-union of the set `old` (nil for empty) with another set, has more members than
// `old`: a union contains `old`, so equal sizes mean equal sets and no key scan is needed.
func xaAirVSetGrewP(old any, new_2 any) any {
	return (!(func() any { if (old == nil) { return 0 }; return alLen(old) }() == func() any { if (new_2 == nil) { return 0 }; return alLen(new_2) }()))
}

// Pushes a block ID onto a dataflow worklist if not already queued, updating the membership map.
func xaAirVWlPush(b any, wl any, inWl any) any {
	if (!(alTruthy(xaSbHasP(b, inWl)))) {
		return alCons(alCons(b, wl), xaSbPut(b, true, inWl))
	} else {
		return alCons(wl, inWl)
	}
}

// Enqueues a list of block IDs onto a deduplicated dataflow worklist.
func xaAirVWlPushList(bs any, wl any, inWl any) any {
	if (bs == nil) {
		return alCons(wl, inWl)
	} else {
		p := xaAirVWlPush(alHead(bs), wl, inWl)
		return xaAirVWlPushList(alTail(bs), alHead(p), alTail(p))
	}
}

// Initializes a deduplicated dataflow worklist and membership map from an ordered block list.
func xaAirVWlInitLoop(bs any, wl any, inWl any) any {
	if (bs == nil) {
		return alCons(reverse(wl), inWl)
	} else {
		b := alHead(bs)
		if (!(alTruthy(xaSbHasP(b, inWl)))) {
			return xaAirVWlInitLoop(alTail(bs), alCons(b, wl), xaSbPut(b, true, inWl))
		} else {
			return xaAirVWlInitLoop(alTail(bs), wl, inWl)
		}
	}
}

// Records unique SSA destination names of an instruction into a seen-set and ordered list.
func xaAirVCollectAllVarsDsts(dsts any, seen any, acc any) any {
	if (dsts == nil) {
		return alCons(seen, acc)
	} else {
		nm := xaAirVDstName(alHead(dsts))
		if (!(alTruthy(xaSbHasP(nm, seen)))) {
			return xaAirVCollectAllVarsDsts(alTail(dsts), xaSbPut(nm, true, seen), alCons(nm, acc))
		} else {
			return xaAirVCollectAllVarsDsts(alTail(dsts), seen, acc)
		}
	}
}

// Records unique SSA parameter names into a seen-set and ordered list.
func xaAirVCollectAllVarsParams(params any, seen any, acc any) any {
	if (params == nil) {
		return alCons(seen, acc)
	} else {
		nm := xaAirVParamName(alHead(params))
		if (!(alTruthy(xaSbHasP(nm, seen)))) {
			return xaAirVCollectAllVarsParams(alTail(params), xaSbPut(nm, true, seen), alCons(nm, acc))
		} else {
			return xaAirVCollectAllVarsParams(alTail(params), seen, acc)
		}
	}
}

// Collects unique SSA variable names defined across a block's instruction array.
func xaAirVCollectAllVarsInsts(insts any, i any, n any, seen any, acc any) any {
	if (i >= n) {
		return alCons(seen, acc)
	} else {
		inst := xaAirVInstAt(insts, i)
		res := xaAirVCollectAllVarsDsts(xaAirInstDsts(inst), seen, acc)
		return xaAirVCollectAllVarsInsts(insts, alWrap((i + 1)), n, alHead(res), alTail(res))
	}
}

// Collects all SSA variable names defined across every block when valord is not pre-populated.
func xaAirVCollectAllVarsBlks(blocks any, b any, nb any, seen any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := xaAirVBlkAt(blocks, b)
		r1 := xaAirVCollectAllVarsParams(xaAirBlkParams(blk), seen, acc)
		insts := xaAirBlkInsts(blk)
		r2 := xaAirVCollectAllVarsInsts(insts, 0, xaAirVNinsts(insts), alHead(r1), alTail(r1))
		return xaAirVCollectAllVarsBlks(blocks, alWrap((b + 1)), nb, alHead(r2), alTail(r2))
	}
}

// Returns the function's canonical SSA variable order, scanning blocks if valord is absent.
func xaAirVOrderedVars(fn any) any {
	vo := xaAirFnValord(fn)
	if (!(vo == nil)) {
		return vo
	} else {
		blocks := xaAirFnBlocks(fn)
		return xaAirVCollectAllVarsBlks(blocks, 0, xaAirVNblks(blocks), nil, nil)
	}
}

// Looks up an SSA variable's metadata tuple (vid ty facts blk idx op) in valtbl (nil when absent or without a table).
func xaAirVValEntry(vname any, valtbl any) any {
	if (valtbl == nil) {
		return nil
	} else {
		return alGet(valtbl, vname)
	}
}

// Looks up an SSA variable's declared AIR type from valtbl; nth already handles an absent entry.
func xaAirVValType(vname any, valtbl any) any {
	return nth(1, func() any { if (valtbl == nil) { return nil }; return alGet(valtbl, vname) }())
}

// Looks up an SSA variable's declared refinement facts from valtbl.
func xaAirVValFacts(vname any, valtbl any) any {
	return nth(2, func() any { if (valtbl == nil) { return nil }; return alGet(valtbl, vname) }())
}

// Infers an operand's AIR type from valtbl for SSA vars or from immediate literal tags.
func xaAirVOpType(op any, valtbl any) any {
	tag := xaAirVOpTag(op)
	if alEq(tag, alSym("var")) {
		return xaAirVValType(xaAirVOpArg1(op), valtbl)
	} else if alEq(tag, alSym("imm-i")) {
		return "i64"
	} else if alEq(tag, alSym("imm-f")) {
		return "f64"
	} else if alEq(tag, alSym("imm-nil")) {
		return "val"
	} else if alEq(tag, alSym("imm-t")) {
		return "val"
	} else if alEq(tag, alSym("imm-sym")) {
		return "val"
	} else if alEq(tag, alSym("imm-str")) {
		return "val"
	} else if alEq(tag, alSym("imm-data")) {
		return "val"
	} else {
		return nil
	}
}

// Tests whether a non-nil AIR type equals a given scalar type name.
func xaAirVTypeIsP(ty any, name any) any {
	return ((!(ty == nil)) && alEqual(alStr(ty), name))
}

// Checks whether a static data kind represents a tagged heap `val` constant.
func xaAirVDataKindValP(kind any) any {
	return (alEqual(kind, "string") ||
		alEqual(kind, "bytes") ||
		alEqual(kind, "symbol") ||
		alEqual(kind, "bigint") ||
		alEqual(kind, "u8-vec") ||
		alEqual(kind, "i32-vec") ||
		alEqual(kind, "i64-vec") ||
		alEqual(kind, "pair") ||
		alEqual(kind, "vec") ||
		alEqual(kind, "map"))
}

// Checks whether an operand evaluates to a tagged `val`, resolving `imm-data` via the module data-kind map.
func xaAirVOpIsValP(op any, valtbl any, dataMap any) any {
	if alEq(xaAirVOpTag(op), alSym("imm-data")) {
		kind := xaSbGetVal(xaAirVOpArg1(op), dataMap)
		return xaAirVDataKindValP(kind)
	} else {
		return xaAirVTypeIsP(xaAirVOpType(op, valtbl), "val")
	}
}

// Tests whether a type is one of the unboxed raw integer types (i8, i16, i32, i64).
func xaAirVRawIntTypeP(ty any) any {
	s := func() any {
		if stringp(ty) {
			return ty
		} else if symbolp(ty) {
			return alStr(ty)
		} else {
			return ""
		}
	}()
	return (alEqual(s, "i64") || alEqual(s, "i32") || alEqual(s, "i16") || alEqual(s, "i8"))
}

// Tests whether a type is an unboxed scalar float type (f32 or f64).
func xaAirVFloatTypeP(ty any) any {
	s := func() any {
		if stringp(ty) {
			return ty
		} else if symbolp(ty) {
			return alStr(ty)
		} else {
			return ""
		}
	}()
	return (alEqual(s, "f64") || alEqual(s, "f32"))
}

// Tests whether a type is a structured (vec elem lanes) SIMD vector type.
func xaAirVVecTypeP(ty any) any {
	return (pairp(ty) &&
		alEqual(alHead(ty), alSym("vec")) &&
		pairp(alTail(ty)) &&
		pairp(alTail(alTail(ty))))
}

// Identifies the signed-dot and FP16 conversion ops that use the W13-D operand shape checks.
func xaAirVTypingW13OpP(opstr any) bool {
	return (alEqual(opstr, "v.sdot") ||
		alEqual(opstr, "v.f16.widen") ||
		alEqual(opstr, "v.f16.narrow") ||
		alEqual(opstr, "l.f16.widen") ||
		alEqual(opstr, "l.f16.narrow"))
}

// True when `ty` is exactly the vector type `(vec EL N)`.
func xaAirVVecShapeP(ty any, el string, n int64) bool {
	return (alTruthy(xaAirVVecTypeP(ty)) && alEqual(alStr(nth(1, ty)), el) && alEqual(nth(2, ty), n))
}

// Operand and result types of the W13-D ops (Section 8.1): `v.sdot` into `(vec i32 4)` from i16x8 or i8x16 pairs,
// the f16 widen/narrow lane forms between `(vec i16 8)` and `(vec f32 4)`, and the scalar `i64` <-> `f32` forms.
func xaAirVCheckInstTypingW13(inst any, valtbl any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	d0ty := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVParamType(alHead(dsts)) }; return nil }()
	nargs := xaListLen(args)
	t0 := func() any { if (nargs >= 1) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
	t1 := func() any { if (nargs >= 2) { return xaAirVOpType(nth(1, args), valtbl) }; return nil }()
	t2 := func() any { if (nargs >= 3) { return xaAirVOpType(nth(2, args), valtbl) }; return nil }()
	ok := func() any {
		if alEqual(opstr, "v.sdot") {
			return alAnd(
				(nargs == 3),
				func() any {
					return alAnd(
						xaAirVVecShapeP(d0ty, "i32", 4),
						func() any {
							return alAnd(
								xaAirVVecShapeP(t0, "i32", 4),
								func() any {
									return alOr(
										alAnd(xaAirVVecShapeP(t1, "i16", 8), func() any { return xaAirVVecShapeP(t2, "i16", 8) }),
										func() any {
											return alAnd(xaAirVVecShapeP(t1, "i8", 16), func() any { return xaAirVVecShapeP(t2, "i8", 16) })
										},
									)
								},
							)
						},
					)
				},
			)
		} else if alEqual(opstr, "v.f16.widen") {
			h := nth(1, args)
			return alAnd(
				(nargs == 2),
				func() any {
					return alAnd(
						xaAirVVecShapeP(d0ty, "f32", 4),
						func() any {
							return alAnd(
								xaAirVVecShapeP(t0, "i16", 8),
								func() any {
									return (alEq(xaAirVOpTag(h), alSym("imm-i")) &&
										(alEqual(xaAirVOpArg1(h), 0) || alEqual(xaAirVOpArg1(h), 1)))
								},
							)
						},
					)
				},
			)
		} else if alEqual(opstr, "v.f16.narrow") {
			return alAnd(
				(nargs == 2),
				func() any {
					return alAnd(
						xaAirVVecShapeP(d0ty, "i16", 8),
						func() any {
							return alAnd(xaAirVVecShapeP(t0, "f32", 4), func() any { return xaAirVVecShapeP(t1, "f32", 4) })
						},
					)
				},
			)
		} else if alEqual(opstr, "l.f16.widen") {
			return alAnd(
				(nargs == 1),
				func() any {
					return alAnd(xaAirVTypeIsP(d0ty, "f32"), func() any { return xaAirVTypeIsP(t0, "i64") })
				},
			)
		} else {
			return alAnd(
				(nargs == 1),
				func() any {
					return alAnd(xaAirVTypeIsP(d0ty, "i64"), func() any { return xaAirVTypeIsP(t0, "f32") })
				},
			)
		}
	}()
	if alTruthy(ok) {
		return errs
	} else {
		return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " has invalid operand or result types"))
	}
}

// Whether a `v.extract` sub-vector result is 4, 8 or 16 bytes (the part sizes both backends move as one unit).
func xaAirVExtractPartBytesOkP(vty any) any {
	ety := alStr(nth(1, vty))
	eb := func() any {
		if (alEqual(ety, "i8") || alEqual(ety, "u8")) {
			return 1
		} else if alEqual(ety, "i16") {
			return 2
		} else if (alEqual(ety, "i32") || alEqual(ety, "f32")) {
			return 4
		} else {
			return 8
		}
	}()
	nb := (eb * nth(2, vty))
	return ((nb == 4) || (nb == 8) || (nb == 16))
}

// Tests whether a type belongs to the FP/SIMD register class (scalar float or vector).
func xaAirVFpTypeP(ty any) any {
	return alOr(xaAirVFloatTypeP(ty), func() any { return xaAirVVecTypeP(ty) })
}

// Enforces the ABI limit of at most 8 GPR-class and 8 FP-class multi-value returns.
func xaAirVCheckMvCounts(gcnt any, fcnt any, ctx any, fnName any, blkName any, src any, errs any) any {
	e1 := func() any {
		if (gcnt > 8) {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				xaCat4(ctx, " exceeds max 8 GPR-class return values (got ", alStr(gcnt), ")"),
			)
		} else {
			return errs
		}
	}()
	if (fcnt > 8) {
		return xaAirVPushErr(
			e1,
			fnName,
			blkName,
			src,
			xaCat4(ctx, " exceeds max 8 FP-class return values (got ", alStr(fcnt), ")"),
		)
	} else {
		return e1
	}
}

// Tallies GPR-class vs. FP-class return slots across a function's return type signature.
func xaAirVCountMvTypes(tys any, gcnt any, fcnt any) any {
	if (tys == nil) {
		return alCons(gcnt, fcnt)
	} else if alTruthy(xaAirVFpTypeP(alHead(tys))) {
		return xaAirVCountMvTypes(alTail(tys), gcnt, alWrap((fcnt + 1)))
	} else {
		return xaAirVCountMvTypes(alTail(tys), alWrap((gcnt + 1)), fcnt)
	}
}

// Tallies GPR-class vs. FP-class return slots across the operands of a ret terminator.
func xaAirVCountMvOps(ops any, valtbl any, gcnt any, fcnt any) any {
	if (ops == nil) {
		return alCons(gcnt, fcnt)
	} else {
		ty := xaAirVOpType(alHead(ops), valtbl)
		if alTruthy(xaAirVFpTypeP(ty)) {
			return xaAirVCountMvOps(alTail(ops), valtbl, gcnt, alWrap((fcnt + 1)))
		} else {
			return xaAirVCountMvOps(alTail(ops), valtbl, alWrap((gcnt + 1)), fcnt)
		}
	}
}

// Tallies GPR-class vs. FP-class return slots across the destinations of a multi-value call.
func xaAirVCountMvDsts(dsts any, gcnt any, fcnt any) any {
	if (dsts == nil) {
		return alCons(gcnt, fcnt)
	} else {
		ty := xaAirVParamType(alHead(dsts))
		if alTruthy(xaAirVFpTypeP(ty)) {
			return xaAirVCountMvDsts(alTail(dsts), gcnt, alWrap((fcnt + 1)))
		} else {
			return xaAirVCountMvDsts(alTail(dsts), alWrap((gcnt + 1)), fcnt)
		}
	}
}

// Counts overflow qwords spilled into TC extra-args beyond 6 GPR and 8 XMM parameter registers.
func xaAirVExtraQwordsParams(params any, gidx any, fidx any, eidx any) any {
	if (params == nil) {
		return eidx
	} else {
		ty := xaAirVParamType(alHead(params))
		if alTruthy(xaAirVVecTypeP(ty)) {
			if (fidx < 8) {
				return xaAirVExtraQwordsParams(alTail(params), gidx, alWrap((fidx + 1)), eidx)
			} else {
				return xaAirVExtraQwordsParams(alTail(params), gidx, alWrap((fidx + 1)), alWrap((eidx + 2)))
			}
		} else if alTruthy(xaAirVFloatTypeP(ty)) {
			if (fidx < 8) {
				return xaAirVExtraQwordsParams(alTail(params), gidx, alWrap((fidx + 1)), eidx)
			} else {
				return xaAirVExtraQwordsParams(alTail(params), gidx, alWrap((fidx + 1)), alWrap((eidx + 1)))
			}
		} else if (gidx < 6) {
			return xaAirVExtraQwordsParams(alTail(params), alWrap((gidx + 1)), fidx, eidx)
		} else {
			return xaAirVExtraQwordsParams(alTail(params), alWrap((gidx + 1)), fidx, alWrap((eidx + 1)))
		}
	}
}

// Counts overflow qwords needed in TC extra-args for a call site's argument operands.
func xaAirVExtraQwordsOps(ops any, valtbl any, gidx any, fidx any, eidx any) any {
	if (ops == nil) {
		return eidx
	} else {
		ty := xaAirVOpType(alHead(ops), valtbl)
		if alTruthy(xaAirVVecTypeP(ty)) {
			if (fidx < 8) {
				return xaAirVExtraQwordsOps(alTail(ops), valtbl, gidx, alWrap((fidx + 1)), eidx)
			} else {
				return xaAirVExtraQwordsOps(alTail(ops), valtbl, gidx, alWrap((fidx + 1)), alWrap((eidx + 2)))
			}
		} else if alTruthy(xaAirVFloatTypeP(ty)) {
			if (fidx < 8) {
				return xaAirVExtraQwordsOps(alTail(ops), valtbl, gidx, alWrap((fidx + 1)), eidx)
			} else {
				return xaAirVExtraQwordsOps(alTail(ops), valtbl, gidx, alWrap((fidx + 1)), alWrap((eidx + 1)))
			}
		} else if (gidx < 6) {
			return xaAirVExtraQwordsOps(alTail(ops), valtbl, alWrap((gidx + 1)), fidx, eidx)
		} else {
			return xaAirVExtraQwordsOps(alTail(ops), valtbl, alWrap((gidx + 1)), fidx, alWrap((eidx + 1)))
		}
	}
}

// Verifies that overflow call arguments fit within the 1024-qword TC extra-args buffer.
func xaAirVCheckExtraArgs(eidx any, ctx any, fnName any, blkName any, src any, errs any) any {
	if (eidx > 1024) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			src,
			alCat(ctx, ": Too many call arguments (max 1030; extra-args exceeds 1024 qwords)"),
		)
	} else {
		return errs
	}
}

// Extracts all referenced SSA variable names from operands, descending into blk-ref and sw-arm args.
func xaAirVCollectVarsWl(wl any, acc any) any {
	if (wl == nil) {
		return reverse(acc)
	} else {
		op := alHead(wl)
		rem := alTail(wl)
		tag := xaAirVOpTag(op)
		if alEq(tag, alSym("var")) {
			return xaAirVCollectVarsWl(rem, alCons(xaAirVOpArg1(op), acc))
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirVCollectVarsWl(xaAppendFast(xaAirVOpArg2(op), rem), acc)
		} else if alEq(tag, alSym("sw-arm")) {
			bref := xaAirVOpArg2(op)
			if alEq(xaAirVOpTag(bref), alSym("blk-ref")) {
				return xaAirVCollectVarsWl(xaAppendFast(xaAirVOpArg2(bref), rem), acc)
			} else {
				return xaAirVCollectVarsWl(rem, acc)
			}
		} else {
			return xaAirVCollectVarsWl(rem, acc)
		}
	}
}

// Returns all SSA variable names read by an instruction's operands.
func xaAirVInstVars(inst any) any {
	return xaAirVCollectVarsWl(xaAirInstArgs(inst), nil)
}

// Returns all SSA variable names read by a block terminator's operands and branch arguments.
func xaAirVTermVars(term any) any {
	return xaAirVCollectVarsWl(xaAirTermArgs(term), nil)
}

// Extracts the flags bitmask (field 5) from an xa-air-op-info descriptor.
func xaAirVOpFlags(info any) any {
	if pairp(info) {
		t5 := alTail(alTail(alTail(alTail(alTail(info)))))
		if pairp(t5) {
			return alHead(t5)
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Extracts the default effect bitmask (field 4) from an xa-air-op-info descriptor.
func xaAirVOpEff(info any) any {
	if pairp(info) {
		t4 := alTail(alTail(alTail(alTail(info))))
		if pairp(t4) {
			return alHead(t4)
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Extracts an optional extra capability tag (field 6) from an op descriptor if present.
func xaAirVOpExtraCap(info any) any {
	if pairp(info) {
		t5 := alTail(alTail(alTail(alTail(alTail(info)))))
		if (pairp(t5) && pairp(alTail(t5))) {
			return alHead(alTail(t5))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extracts the target function or runtime symbol name from the leading argument of a call op.
func xaAirVCalleeName(args any) any {
	if (args == nil) {
		return nil
	} else {
		a0 := alHead(args)
		tag := xaAirVOpTag(a0)
		if (alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-str"))) {
			return alStr(xaAirVOpArg1(a0))
		} else if stringp(a0) {
			return a0
		} else if symbolp(a0) {
			return alStr(a0)
		} else {
			return nil
		}
	}
}

// Tests whether an opcode is a direct function call or tailcall (call, call.u, tailcall, tailcall.u).
func xaAirVCallOpP(opstr any) any {
	return (alEqual(opstr, "call") ||
		alEqual(opstr, "call.u") ||
		alEqual(opstr, "tailcall") ||
		alEqual(opstr, "tailcall.u"))
}

// Module function an op charges at its effective mask: a direct call's callee, or the module function an h.clo.new
// packs (xa-air-v-clo-local) other than a (dyn Trait) thunk (whose packing charges nothing); nil for anything else.
func xaAirVEffDep(opstr any, args any, fnMap any) any {
	clo := alEqual(opstr, "h.clo.new")
	cn := func() any { if (alTruthy(clo) || alTruthy(xaAirVCallOpP(opstr))) { return xaAirVCalleeName(args) }; return nil }()
	if (stringp(cn) &&
		(!(alTruthy(clo) && alTruthy(xaAirVDynThunkP(cn)))) &&
		(!(func() any { if alTruthy(clo) { return xaAirVCloLocal(cn, fnMap) }; return xaSbGetVal(cn, fnMap) }() == nil))) {
		return cn
	} else {
		return nil
	}
}

// True for an h.clo.new target name that never denotes a module function: a `__xa_b_*` builtin alias, which every
// backend resolves to the builtin's closure first, or an `__acr_b_*` ACR builtin closure, which the ACR backends' label
// map (xa-acr-all-bclo-fn-lbls) binds over any module function of that name.
func xaAirVCloBuiltinNameP(name any) any {
	return alOr(stringEqAt(name, 0, "__xa_b_"), func() any { return stringEqAt(name, 0, "__acr_b_") })
}

// Module function record an h.clo.new of `name` packs, resolved as the backends' closure labels are: nil for a builtin
// closure name (xa-air-v-clo-builtin-name-p), even when a module function has that name.
func xaAirVCloLocal(name any, fnMap any) any {
	if (stringp(name) && (!alTruthy(xaAirVCloBuiltinNameP(name)))) {
		return xaSbGetVal(name, fnMap)
	} else {
		return nil
	}
}

// Compiler-validated sibling signature `(arity rets caps)` an h.clo.new of `name` packs when it names neither a module
// function nor a builtin closure, or nil.
func xaAirVCloExt(name any, fnMap any) any {
	if (stringp(name) && (!alTruthy(xaAirVCloBuiltinNameP(name))) && (xaSbGetVal(name, fnMap) == nil)) {
		return xaSbGetVal(name, xaSbGetVal(alSym("xa-verify-extern-sigs"), fnMap))
	} else {
		return nil
	}
}

// True when `nm` is a compiler-generated `(dyn Trait)` vtable thunk (`__xat_dyn_*`): user source cannot name it,
// and packing a dyn value does not charge the thunk's capabilities (each dyn method call charges its own effects).
func xaAirVDynThunkP(nm any) any {
	return (stringp(nm) && (alLen(nm) > 10) && alEqual(alSub(nm, 0, 10), "__xat_dyn_"))
}

// True for a capability mask, a fixnum in 0..1023.
func xaAirVCapMaskP(m any) any {
	return (numberp(m) && (m >= 0) && (m <= 1023))
}

// Declared caps of the module function an h.clo.new charges at its effective mask (xa-air-v-eff-dep): the lowering
// copies them onto the op's (cap ...) / (caps ...) attrs, so those attrs may name them too; 0 for any other op.
func xaAirVCloDeclMask(opstr any, args any, fnMap any) any {
	dep := func() any { if alEqual(opstr, "h.clo.new") { return xaAirVEffDep(opstr, args, fnMap) }; return nil }()
	d := func() any { if (dep == nil) { return nil }; return xaAirFnCaps(xaSbGetVal(dep, fnMap)) }()
	if alTruthy(xaAirVCapMaskP(d)) {
		return d
	} else {
		return 0
	}
}

// Capabilities an op's (cap ...) / (caps ...) attrs may name: the function's own, plus, once the module's effective
// masks are attached to `fn-map`, the declared caps of the module function an h.clo.new packs (xa-air-v-clo-decl-mask).
// Unknown names and bits beyond both still fail, and the target's effective mask is charged separately.
func xaAirVAttrAllowed(opstr any, args any, fnCaps any, fnMap any) any {
	if (alEqual(opstr, "h.clo.new") &&
		alTruthy(xaAirVCapMaskP(fnCaps)) &&
		(!(xaSbGetVal(alSym("xa-verify-eff-caps"), fnMap) == nil))) {
		return (fnCaps | xaAirVCloDeclMask(opstr, args, fnMap))
	} else {
		return fnCaps
	}
}

// Bits of the mask `req` that `allowed` does not grant (fs-rw also granting fs-ro, as xa-air-cap-allowed-p reads it).
func xaAirVCapMinus(req any, allowed any) any {
	return alWrap((req - (req & func() any { if ((allowed & 4) == 0) { return allowed }; return (allowed | 2) }())))
}

// The function map a module's functions are verified against, with an unprivileged module's effective capability masks
// (xa-air-v-eff-caps-map) attached; every module-level verifier entry builds it this way, so they agree.
func xaAirVAttachEffCaps(funcs any, fnMap any, privP any) any {
	if alTruthy(privP) {
		return fnMap
	} else {
		return alPut(fnMap, alSym("xa-verify-eff-caps"), xaAirVEffCapsMap(funcs, fnMap))
	}
}

// Mask a capability requirement charges (nil, a mask, a name or a list of them) OR'ed onto `acc`.
func xaAirVReqMask(req any, acc any) any {
	if (req == nil) {
		return acc
	} else if pairp(req) {
		return xaAirVReqMask(alTail(req), (acc | xaAirVCapAtomMask(alHead(req))))
	} else {
		return (acc | xaAirVCapAtomMask(req))
	}
}

// Mask one capability (a mask or a name) charges; an unknown name or a nested list, which the verifier's own check
// rejects, charges all 10 bits.
func xaAirVCapAtomMask(r any) any {
	if numberp(r) {
		return r
	} else if pairp(r) {
		return 1023
	} else {
		b := xaAirCapBit(alStr(r))
		if (b == 0) {
			return 1023
		} else {
			return b
		}
	}
}

// Mask of the (cap ...) / (caps ...) attrs of an op, as the AIR verifier checks them, OR'ed onto `acc`.
func xaAirVAttrsReqMask(attrs any, acc any) any {
	if (attrs == nil) {
		return acc
	} else {
		a := alHead(attrs)
		return xaAirVAttrsReqMask(
			alTail(attrs),
			func() any {
				if (!pairp(a)) {
					return acc
				} else if (alEqual(alStr(alHead(a)), "cap") && pairp(alTail(a))) {
					return xaAirVReqMask(nth(1, a), acc)
				} else if alEqual(alStr(alHead(a)), "caps") {
					return xaAirVReqMask(alTail(a), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Seed map of xa-air-v-eff-fp: the name of each `(name own . deps)` summary of `ss` to its own mask (OR'ed when a
// name repeats).
func xaAirVEffSeed(ss any, em any) any {
	if (ss == nil) {
		return em
	} else {
		s := alHead(ss)
		return xaAirVEffSeed(
			alTail(ss),
			alPut(em, alHead(s), (func() any { if alHas(em, alHead(s)) { return alGet(em, alHead(s)) }; return 0 }() | nth(1, s))),
		)
	}
}

// Least fixpoint of the capability summaries `ss` from the seed `em`: each mask grows by its dependencies' masks until a
// sweep changes none (masks only grow, so it ends); an unknown dependency charges all 10 bits.
func xaAirVEffFp(ss any, em any) any {
	r := xaAirVEffSweep(ss, em, nil)
	if alTruthy(alTail(r)) {
		return xaAirVEffFp(ss, alHead(r))
	} else {
		return alHead(r)
	}
}

// One sweep of xa-air-v-eff-fp over `ss`, returning `(em . changed)`.
func xaAirVEffSweep(ss any, em any, chg any) any {
	if (ss == nil) {
		return alCons(em, chg)
	} else {
		s := alHead(ss)
		old := alGet(em, alHead(s))
		new_2 := xaAirVEffDepsOr(alTail(alTail(s)), em, old)
		if (new_2 == old) {
			return xaAirVEffSweep(alTail(ss), em, chg)
		} else {
			return xaAirVEffSweep(alTail(ss), alPut(em, alHead(s), new_2), true)
		}
	}
}

// `acc` OR'ed with the masks in `em` of the names `deps`.
func xaAirVEffDepsOr(deps any, em any, acc any) any {
	if (deps == nil) {
		return acc
	} else {
		return xaAirVEffDepsOr(
			alTail(deps),
			em,
			(acc | func() any { if alHas(em, alHead(deps)) { return alGet(em, alHead(deps)) }; return 1023 }()),
		)
	}
}

// `(name own . deps)` summaries of `funcs` onto `acc`: own is the body's charges plus the declared !dyn, or the declared
// caps alone (every bit when not a mask) for a body with a direct call out of the module.
func xaAirVEffSumms(funcs any, fnMap any, acc any) any {
	if (funcs == nil) {
		return acc
	} else {
		f := alHead(funcs)
		d := xaAirFnCaps(f)
		bs := xaAirFnBlocks(f)
		s := func() any { if numberp(d) { return xaAirVEffBlks(bs, 0, xaAirVNblks(bs), fnMap, alCons((d & 256), nil)) }; return alSym("unk") }()
		return xaAirVEffSumms(
			alTail(funcs),
			fnMap,
			alCons(alCons(xaAirFnName(f), func() any { if alEq(s, alSym("unk")) { return []any{func() any { if numberp(d) { return d }; return 1023 }()} }; return s }()), acc),
		)
	}
}

// Effective capability masks (name -> mask) of `funcs`, the least fixpoint the frontend's transitive inference
// (xa-fncap-fp-loop) computes: calling or packing a function that declares more than it uses needs only what it uses.
func xaAirVEffCapsMap(funcs any, fnMap any) any {
	ss := xaAirVEffSumms(funcs, fnMap, nil)
	return xaAirVEffFp(ss, xaAirVEffSeed(ss, map[any]any{}))
}

// Capability mask a call or closure of module function `name` (record `f`) needs: its effective mask when the module's
// xa-air-v-eff-caps-map is attached to `fn-map`, else its declared caps.
func xaAirVFnEffCaps(name any, f any, fnMap any) any {
	em := xaSbGetVal(alSym("xa-verify-eff-caps"), fnMap)
	m := func() any { if ((!(em == nil)) && alHas(em, name)) { return alGet(em, name) }; return nil }()
	if numberp(m) {
		return m
	} else {
		return xaAirFnCaps(f)
	}
}

// Tests whether an instruction opcode is any non-tail call (call, call.u, call.clo, call.rt, call.ext, call.ext.raw, h.mv.call).
func xaAirVAnyCallOpP(opstr any) any {
	return (alEqual(opstr, "call") ||
		alEqual(opstr, "call.u") ||
		alEqual(opstr, "call.clo") ||
		alEqual(opstr, "call.rt") ||
		alEqual(opstr, "call.ext") ||
		alEqual(opstr, "call.ext.raw") ||
		alEqual(opstr, "h.mv.call"))
}

// Tests whether a terminator opcode is any tailcall variant.
func xaAirVTailcallOpP(opstr any) any {
	return (alEqual(opstr, "tailcall") ||
		alEqual(opstr, "tailcall.u") ||
		alEqual(opstr, "tailcall.clo") ||
		alEqual(opstr, "tailcall.rt"))
}

// Extracts and ORs numeric (eff ...)/(effects ...) override masks from an instruction's attributes.
func xaAirVAttrEffMask(attrs any, acc any, foundP any) any {
	if (attrs == nil) {
		return alCons(foundP, acc)
	} else {
		a := alHead(attrs)
		if (pairp(a) &&
			(alEqual(alStr(alHead(a)), "eff") || alEqual(alStr(alHead(a)), "effects")) &&
			pairp(alTail(a))) {
			v := nth(1, a)
			if numberp(v) {
				return xaAirVAttrEffMask(alTail(attrs), (acc | v), true)
			} else {
				return xaAirVAttrEffMask(alTail(attrs), acc, foundP)
			}
		} else {
			return xaAirVAttrEffMask(alTail(attrs), acc, foundP)
		}
	}
}

// Shares the safepoint rules with callers that have already decoded the opcode flags.
func xaAirVSafepointOpP(inst any, opstr any, flags any, fnMap any, privP any) any {
	if (alEqual(opstr, "call") || alEqual(opstr, "call.u")) {
		cname := xaAirVCalleeName(xaAirInstArgs(inst))
		callee := func() any { if (cname == nil) { return nil }; return xaSbGetVal(cname, fnMap) }()
		if (callee == nil) {
			return true
		} else {
			ceff := xaAirFnEffects(callee)
			return alAnd(
				(!(ceff == nil)),
				func() any {
					return alOr(
						(!((ceff & 28) == 0)),
						func() any {
							return xaAirVHasAttrP(xaAirInstAttrs(inst), "safepoint")
						},
					)
				},
			)
		}
	} else if (alEqual(opstr, "call.clo") || alEqual(opstr, "h.mv.call")) {
		return true
	} else if alEqual(opstr, "call.ext") {
		return true
	} else if alEqual(opstr, "call.ext.raw") {
		return nil
	} else if alEqual(opstr, "call.rt") {
		if (privP == nil) {
			return true
		} else {
			attrs := xaAirInstAttrs(inst)
			ng := xaAirVGetAttr(attrs, "nogc")
			return (!((!(ng == nil)) &&
				(!(alTail(ng) == nil)) &&
				((alTail(xaAirVAttrEffMask(attrs, 0, nil)) & 28) == 0) &&
				(xaAirVHasAttrP(attrs, "safepoint") == nil)))
		}
	} else if (alEqual(opstr, "l.alloc") || alEqual(opstr, "l.alloc.fill")) {
		return true
	} else {
		return ((!((flags & 65) == 0)) || alEqual(opstr, "h.arena.exit"))
	}
}

// Determines whether an instruction can trigger GC, honoring callee effects and privileged nogc attrs.
func xaAirVIsSafepointP(inst any, fnMap any, privP any) any {
	op := xaAirInstOp(inst)
	return xaAirVSafepointOpP(inst, alStr(op), xaAirVOpFlags(xaAirOpInfo(op)), fnMap, privP)
}

// Determines whether the opcode or its attributes consume a unique operand in place.
func xaAirVConsumingOpP(opstr any, flags any, attrs any) any {
	return alOr(
		(!((flags & 2) == 0)),
		func() any {
			return alOr(
				alEqual(opstr, "h.vec.set.reuse"),
				func() any {
					return alOr(
						alEqual(opstr, "h.map.put.reuse"),
						func() any {
							return alOr(
								alEqual(opstr, "h.rev.reuse"),
								func() any {
									return alAnd(
										(!(attrs == nil)),
										func() any {
											return func() any {
												rattr := xaAirVGetAttr(attrs, "reuse")
												return alOr(
													((!(rattr == nil)) && (!(alTail(rattr) == nil))),
													func() any {
														return alOr(xaAirVInListP("reuse", attrs), func() any { return xaAirVInListP(alSym("reuse"), attrs) })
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
}

// Determines whether an instruction consumes a unique operand in place (reuse flag, op, or attr).
func xaAirVIsConsumingP(inst any) any {
	op := xaAirInstOp(inst)
	return xaAirVConsumingOpP(alStr(op), xaAirVOpFlags(xaAirOpInfo(op)), xaAirInstAttrs(inst))
}

// For an SSA value defined by h.refine, returns (parent-var . refined-fact) for refinement-chain walks.
func xaAirVRefineInfo(vname any, valtbl any, blocks any) any {
	ve := xaAirVValEntry(vname, valtbl)
	if (ve == nil) {
		return nil
	} else {
		defOp := alStr(nth(5, ve))
		defBlk := nth(3, ve)
		defIdx := nth(4, ve)
		if (alEqual(defOp, "h.refine") && (defBlk >= 0) && (defIdx >= 0)) {
			blk := xaAirVBlkAt(blocks, defBlk)
			inst := xaAirVInstAt(xaAirBlkInsts(blk), defIdx)
			args := xaAirInstArgs(inst)
			pOp := func() any { if pairp(args) { return alHead(args) }; return nil }()
			fOp := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
			pname := func() any { if alEq(xaAirVOpTag(pOp), alSym("var")) { return xaAirVOpArg1(pOp) }; return nil }()
			rfact := func() any { if alEq(xaAirVOpTag(fOp), alSym("imm-fact")) { return xaAirVOpArg1(fOp) }; return nil }()
			return alCons(pname, rfact)
		} else {
			return nil
		}
	}
}

// Walks an SSA value's h.refine chain (up to 64 steps, cycle-guarded) to fetch a structured fact by key.
func xaAirVChainGetFactLoop(vname any, key any, valtbl any, blocks any, visited any, steps any) any {
	if ((vname == nil) || (steps >= 64) || alTruthy(xaSbHasP(vname, visited))) {
		return nil
	} else {
		vf := xaAirVValFacts(vname, valtbl)
		h0 := xaAirVGetFact(vf, key)
		if (!(h0 == nil)) {
			return h0
		} else {
			ri := xaAirVRefineInfo(vname, valtbl, blocks)
			if (ri == nil) {
				return nil
			} else {
				rf := alTail(ri)
				h1 := func() any { if (rf == nil) { return nil }; return xaAirVGetFact([]any{rf}, key) }()
				if (!(h1 == nil)) {
					return h1
				} else {
					return xaAirVChainGetFactLoop(
						alHead(ri),
						key,
						valtbl,
						blocks,
						xaSbPut(vname, true, visited),
						alWrap((steps + 1)),
					)
				}
			}
		}
	}
}

// Walks an SSA value's h.refine chain to test whether a named refinement fact holds on it or an ancestor.
func xaAirVChainHasFactLoop(vname any, key any, valtbl any, blocks any, visited any, steps any) any {
	if ((vname == nil) || (steps >= 64) || alTruthy(xaSbHasP(vname, visited))) {
		return nil
	} else {
		vf := xaAirVValFacts(vname, valtbl)
		if alTruthy(xaAirVHasFactP(vf, key)) {
			return true
		} else {
			ri := xaAirVRefineInfo(vname, valtbl, blocks)
			if (ri == nil) {
				return nil
			} else {
				rf := alTail(ri)
				if ((!(rf == nil)) && alTruthy(xaAirVHasFactP([]any{rf}, key))) {
					return true
				} else {
					return xaAirVChainHasFactLoop(
						alHead(ri),
						key,
						valtbl,
						blocks,
						xaSbPut(vname, true, visited),
						alWrap((steps + 1)),
					)
				}
			}
		}
	}
}

// Follows h.refine parents to test whether an SSA value originates from h.const or static imm-data.
func xaAirVValConstOriginLoop(vname any, valtbl any, blocks any, visited any, steps any) any {
	if ((vname == nil) || (steps >= 64) || alTruthy(xaSbHasP(vname, visited))) {
		return nil
	} else {
		ve := xaAirVValEntry(vname, valtbl)
		if (ve == nil) {
			return nil
		} else {
			defOp := alStr(nth(5, ve))
			if (alEqual(defOp, "h.const") || alEqual(defOp, "imm-data")) {
				return true
			} else if alEqual(defOp, "h.refine") {
				ri := xaAirVRefineInfo(vname, valtbl, blocks)
				if (ri == nil) {
					return nil
				} else {
					return xaAirVValConstOriginLoop(
						alHead(ri),
						valtbl,
						blocks,
						xaSbPut(vname, true, visited),
						alWrap((steps + 1)),
					)
				}
			} else {
				return nil
			}
		}
	}
}

// Checks whether an SSA value is guaranteed immutable via an immutable fact or constant/static-data origin.
func xaAirVValImmutableP(vname any, valtbl any, blocks any) any {
	return alOr(
		xaAirVChainHasFactLoop(vname, "immutable", valtbl, blocks, map[any]any{}, 0),
		func() any {
			return xaAirVValConstOriginLoop(vname, valtbl, blocks, map[any]any{}, 0)
		},
	)
}

// Walks h.refine links back to the underlying root SSA value for aliasing and ownership tracking.
func xaAirVRefineRoot(vname any, valtbl any, blocks any, visited any, steps any) any {
	if ((vname == nil) || (steps >= 64) || alTruthy(xaSbHasP(vname, visited))) {
		return vname
	} else {
		ri := xaAirVRefineInfo(vname, valtbl, blocks)
		if ((ri == nil) || (alHead(ri) == nil)) {
			return vname
		} else {
			return xaAirVRefineRoot(alHead(ri), valtbl, blocks, xaSbPut(vname, true, visited), alWrap((steps + 1)))
		}
	}
}

// Tests whether an instruction's operand list contains any static imm-data reference.
func xaAirVHasImmDataArgP(args any) any {
	if (args == nil) {
		return nil
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")) {
		return true
	} else {
		return xaAirVHasImmDataArgP(alTail(args))
	}
}

// `(kind x k dst)` for `dst = l.shl|l.shr x k` with an i64 var x and dst and a constant count 1..63 (kind 'shl or
// 'shr), else nil: one half of the 64-bit rotate idiom `xa-air-rotl-match` recognizes. The count is compared with
// generic `>=`/`<=` because an `imm-i` past the fixnum range (a BigInt such as 2^62) is a valid i64 immediate.
func xaAirRotHalf(ins any, valtbl any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	if ((alEqual(op, "l.shl") || alEqual(op, "l.shr")) &&
		pairp(ds) &&
		(alTail(ds) == nil) &&
		alTruthy(xaAirTypeEqP(xaAirVParamType(alHead(ds)), "i64")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		(alTail(alTail(args)) == nil) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alTruthy(xaAirTypeEqP(xaAirVOpType(alHead(args), valtbl), "i64")) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(nth(1, args))) &&
		(xaAirVOpArg1(nth(1, args)) >= 1) &&
		(xaAirVOpArg1(nth(1, args)) <= 63)) {
		return []any{
			func() any { if alEqual(op, "l.shl") { return alSym("shl") }; return alSym("shr") }(),
			xaAirVOpArg1(alHead(args)),
			xaAirVOpArg1(nth(1, args)),
			xaAirVDstName(alHead(ds)),
		}
	} else {
		return nil
	}
}

// Destination of `d = l.or|l.xor|l.add a b` (either operand order, i64 d), else nil. The two rotate halves have
// disjoint bits, so all three combine ops give the same word.
func xaAirRotComb(ins any, a any, b any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	if ((alEqual(op, "l.or") || alEqual(op, "l.xor") || alEqual(op, "l.add")) &&
		pairp(ds) &&
		(alTail(ds) == nil) &&
		alTruthy(xaAirTypeEqP(xaAirVParamType(alHead(ds)), "i64")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		(alTail(alTail(args)) == nil) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		((alEqual(xaAirVOpArg1(alHead(args)), a) && alEqual(xaAirVOpArg1(nth(1, args)), b)) ||
			(alEqual(xaAirVOpArg1(alHead(args)), b) && alEqual(xaAirVOpArg1(nth(1, args)), a)))) {
		return xaAirVDstName(alHead(ds))
	} else {
		return nil
	}
}

// The 64-bit rotate idiom in the three adjacent instructions at index i: `a = l.shl x k` and `b = l.shr x (64 - k)`
// in either order, then `d = l.or|l.xor|l.add a b`. Returns `(x k d a b)` (d = rotl(x, k) = rotr(x, 64 - k)) or
// nil; a backend may emit one rotate for the three only after proving a and b have no other use.
func xaAirRotlMatch(insts any, i any, n any, valtbl any) any {
	if (alWrap((i + 3)) > n) {
		return nil
	} else {
		h0 := xaAirRotHalf(xaAirVInstAt(insts, i), valtbl)
		h1 := func() any { if (h0 == nil) { return nil }; return xaAirRotHalf(xaAirVInstAt(insts, alWrap((i + 1))), valtbl) }()
		if ((h1 == nil) ||
			alEq(alHead(h0), alHead(h1)) ||
			(!(alEqual(nth(1, h0), nth(1, h1)))) ||
			(!(alWrap((nth(2, h0) + nth(2, h1))) == 64))) {
			return nil
		} else {
			d := xaAirRotComb(xaAirVInstAt(insts, alWrap((i + 2))), nth(3, h0), nth(3, h1))
			if (d == nil) {
				return nil
			} else {
				return []any{
					nth(1, h0),
					nth(2, func() any { if alEq(alHead(h0), alSym("shl")) { return h0 }; return h1 }()),
					d,
					nth(3, h0),
					nth(3, h1),
				}
			}
		}
	}
}

// Extracts outgoing CFG edges (target-bid arg-ops nil) from a terminator's blk-ref and sw-arm arguments.
func xaAirVTermEdgesLoop(args any, blkidx any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		if alEq(tag, alSym("blk-ref")) {
			bid := xaSbGetVal(xaAirVOpArg1(a), blkidx)
			if (bid == nil) {
				return xaAirVTermEdgesLoop(alTail(args), blkidx, acc)
			} else {
				return xaAirVTermEdgesLoop(alTail(args), blkidx, alCons([]any{bid, xaAirVOpArg2(a), nil}, acc))
			}
		} else if alEq(tag, alSym("sw-arm")) {
			bref := xaAirVOpArg2(a)
			if alEq(xaAirVOpTag(bref), alSym("blk-ref")) {
				bid := xaSbGetVal(xaAirVOpArg1(bref), blkidx)
				if (bid == nil) {
					return xaAirVTermEdgesLoop(alTail(args), blkidx, acc)
				} else {
					return xaAirVTermEdgesLoop(alTail(args), blkidx, alCons([]any{bid, xaAirVOpArg2(bref), nil}, acc))
				}
			} else {
				return xaAirVTermEdgesLoop(alTail(args), blkidx, acc)
			}
		} else {
			return xaAirVTermEdgesLoop(alTail(args), blkidx, acc)
		}
	}
}

// Extracts exception handler CFG edges (target-bid arg-ops t) from h.catch.enter arguments.
func xaAirVInstHandlerEdgesArgs(args any, blkidx any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		a := alHead(args)
		if alEq(xaAirVOpTag(a), alSym("blk-ref")) {
			bid := xaSbGetVal(xaAirVOpArg1(a), blkidx)
			if (bid == nil) {
				return xaAirVInstHandlerEdgesArgs(alTail(args), blkidx, acc)
			} else {
				return xaAirVInstHandlerEdgesArgs(alTail(args), blkidx, alCons([]any{bid, xaAirVOpArg2(a), true}, acc))
			}
		} else {
			return xaAirVInstHandlerEdgesArgs(alTail(args), blkidx, acc)
		}
	}
}

// Scans for the sole catch-enter opcode, collecting handler CFG edges and target IDs.
func xaAirVCatchEdgesInsts(insts any, i any, n any, blkidx any, acc any, targetsM any) any {
	if (i >= n) {
		return alCons(reverse(acc), targetsM)
	} else {
		inst := xaAirVInstAt(insts, i)
		op := xaAirInstOp(inst)
		if alEqual(func() any { if stringp(op) { return op }; return alStr(op) }(), "h.catch.enter") {
			hes := xaAirVInstHandlerEdgesArgs(xaAirInstArgs(inst), blkidx, nil)
			ntm := func() any { if pairp(hes) { return xaSbPut(alHead(alHead(hes)), true, targetsM) }; return targetsM }()
			return xaAirVCatchEdgesInsts(insts, alWrap((i + 1)), n, blkidx, xaRevPrepend(hes, acc), ntm)
		} else {
			return xaAirVCatchEdgesInsts(insts, alWrap((i + 1)), n, blkidx, acc, targetsM)
		}
	}
}

// Projects an edge list to unique successors in first-seen order, without a map for ordinary branches.
func xaAirVEdgesToSuccs(edges any, acc any) any {
	if (edges == nil) {
		return xaAirVDedupInts(reverse(acc))
	} else if ((acc == nil) && (alTail(edges) == nil)) {
		return []any{alHead(alHead(edges))}
	} else if ((acc == nil) && (alTail(alTail(edges)) == nil)) {
		first := alHead(alHead(edges))
		second := alHead(alHead(alTail(edges)))
		if (first == second) {
			return []any{first}
		} else {
			return []any{first, second}
		}
	} else {
		return xaAirVEdgesToSuccs(alTail(edges), alCons(alHead(alHead(edges)), acc))
	}
}

// Records a source block as a predecessor of each target block in the CFG predecessor map.
func xaAirVAddPreds(fromB any, tos any, predsMap any) any {
	if (tos == nil) {
		return predsMap
	} else {
		toB := alHead(tos)
		cur := xaSbGetVal(toB, predsMap)
		return xaAirVAddPreds(fromB, alTail(tos), xaSbPut(toB, alCons(fromB, cur), predsMap))
	}
}

// Records outgoing edges (from-b arg-ops handler-p) into each target block's incoming-edge list.
func xaAirVAddInEdges(fromB any, edges any, inEdgesMap any) any {
	if (edges == nil) {
		return inEdgesMap
	} else {
		ed := alHead(edges)
		toB := alHead(ed)
		argOps := nth(1, ed)
		handlerP := nth(2, ed)
		cur := xaSbGetVal(toB, inEdgesMap)
		return xaAirVAddInEdges(
			fromB,
			alTail(edges),
			xaSbPut(toB, alCons([]any{fromB, argOps, handlerP}, cur), inEdgesMap),
		)
	}
}

// Reverses accumulated predecessor or incoming-edge lists across all blocks to restore block order.
func xaAirVRevMapLists(b any, nb any, m any) any {
	if (b >= nb) {
		return m
	} else {
		xs := xaSbGetVal(b, m)
		if ((xs == nil) || (alTail(xs) == nil)) {
			return xaAirVRevMapLists(alWrap((b + 1)), nb, m)
		} else {
			return xaAirVRevMapLists(alWrap((b + 1)), nb, xaSbPut(b, reverse(xs), m))
		}
	}
}

// Builds the full CFG representation (edges, succs, preds, in-edges, handler-targets) across all blocks.
// A fresh build can prepend from the last block down; incremental callers retain the original accumulation order.
func xaAirVBuildCfgLoop(blocks any, b any, nb any, blkidx any, edgesM any, succsM any, predsM any, inEdgesM any, htargetsM any) any {
	if ((b == 0) &&
		mapp(edgesM) &&
		mapp(succsM) &&
		mapp(predsM) &&
		mapp(inEdgesM) &&
		mapp(htargetsM) &&
		(alLen(edgesM) == 0) &&
		(alLen(succsM) == 0) &&
		(alLen(predsM) == 0) &&
		(alLen(inEdgesM) == 0) &&
		(alLen(htargetsM) == 0)) {
		return xaAirVBuildCfgDesc(
			blocks,
			alWrap((nb - 1)),
			blkidx,
			edgesM,
			succsM,
			predsM,
			inEdgesM,
			htargetsM,
			true,
		)
	} else {
		return xaAirVBuildCfgOpts(blocks, b, nb, blkidx, edgesM, succsM, predsM, inEdgesM, htargetsM, true)
	}
}

// Build fresh predecessor and incoming-edge tables directly in canonical order. Reverse just a source's
// edges when it has more than one: duplicate-target switch arms and handler edges must keep their order.
// local
func xaAirVBuildCfgDesc(blocks any, b any, blkidx any, edgesM any, succsM any, predsM any, inEdgesM any, htargetsM any, catchP any) any {
	if (b < 0) {
		return []any{edgesM, succsM, predsM, inEdgesM, htargetsM}
	} else {
		blk := xaAirVBlkAt(blocks, b)
		term := xaAirBlkTerm(blk)
		tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, nil) }()
		cres := func() any {
			if alTruthy(catchP) {
				insts := xaAirBlkInsts(blk)
				return xaAirVCatchEdgesInsts(insts, 0, xaAirVNinsts(insts), blkidx, nil, htargetsM)
			} else {
				return nil
			}
		}()
		alledges := func() any { if (cres == nil) { return tedges }; return xaAppendFast(tedges, alHead(cres)) }()
		succs := xaAirVEdgesToSuccs(alledges, nil)
		incoming := func() any { if (pairp(alledges) && pairp(alTail(alledges))) { return reverse(alledges) }; return alledges }()
		return xaAirVBuildCfgDesc(
			blocks,
			alWrap((b - 1)),
			blkidx,
			xaSbPut(b, alledges, edgesM),
			xaSbPut(b, succs, succsM),
			xaAirVAddPreds(b, succs, predsM),
			xaAirVAddInEdges(b, incoming, inEdgesM),
			func() any { if (cres == nil) { return htargetsM }; return alTail(cres) }(),
			catchP,
		)
	}
}

// Shares the CFG construction path while eliding the catch-edge rescan for a known catch-free function.
func xaAirVBuildCfgOpts(blocks any, b any, nb any, blkidx any, edgesM any, succsM any, predsM any, inEdgesM any, htargetsM any, catchP any) any {
	if (b >= nb) {
		return []any{
			edgesM,
			succsM,
			xaAirVRevMapLists(0, nb, predsM),
			xaAirVRevMapLists(0, nb, inEdgesM),
			htargetsM,
		}
	} else {
		blk := xaAirVBlkAt(blocks, b)
		term := xaAirBlkTerm(blk)
		tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, nil) }()
		cres := func() any {
			if alTruthy(catchP) {
				insts := xaAirBlkInsts(blk)
				return xaAirVCatchEdgesInsts(insts, 0, xaAirVNinsts(insts), blkidx, nil, htargetsM)
			} else {
				return nil
			}
		}()
		alledges := func() any { if (cres == nil) { return tedges }; return xaAppendFast(tedges, alHead(cres)) }()
		succs := xaAirVEdgesToSuccs(alledges, nil)
		return xaAirVBuildCfgOpts(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			xaSbPut(b, alledges, edgesM),
			xaSbPut(b, succs, succsM),
			xaAirVAddPreds(b, succs, predsM),
			xaAirVAddInEdges(b, alledges, inEdgesM),
			func() any { if (cres == nil) { return htargetsM }; return alTail(cres) }(),
			catchP,
		)
	}
}

// Iterative DFS computing reverse postorder (RPO) over reachable CFG blocks from the entry block.
func xaAirVDfsRpoLoop(stk any, visited any, post any, succsM any) any {
	if (stk == nil) {
		return post
	} else {
		top := alHead(stk)
		return xaAirVDfsRpoCursor(alHead(top), alTail(top), alTail(stk), visited, post, succsM)
	}
}

// Keep the current DFS frame in arguments. Only descent saves a frame; already-visited edges
// advance their cursor without allocating, preserving the original successor and RPO order.
// local
func xaAirVDfsRpoCursor(b any, remS any, parents any, visited any, post any, succsM any) any {
	if (remS == nil) {
		next := alCons(b, post)
		if (parents == nil) {
			return next
		} else {
			top := alHead(parents)
			return xaAirVDfsRpoCursor(alHead(top), alTail(top), alTail(parents), visited, next, succsM)
		}
	} else {
		s := alHead(remS)
		rest := alTail(remS)
		if alTruthy(xaSbHasP(s, visited)) {
			return xaAirVDfsRpoCursor(b, rest, parents, visited, post, succsM)
		} else {
			return xaAirVDfsRpoCursor(
				s,
				xaSbGetVal(s, succsM),
				alCons(alCons(b, rest), parents),
				xaSbPut(s, true, visited),
				post,
				succsM,
			)
		}
	}
}

// Maps each reachable block ID to its 0-based RPO index for Cooper-Harvey-Kennedy dominator computation.
func xaAirVBuildRpoNum(rpo any, idx any, m any) any {
	if (rpo == nil) {
		return m
	} else {
		return xaAirVBuildRpoNum(alTail(rpo), alWrap((idx + 1)), xaSbPut(alHead(rpo), idx, m))
	}
}

// Walks a dominator-tree finger upward along idom links until its RPO index is at or before the target.
func xaAirVChkUp(f any, target any, idom any, rpoNum any) any {
	rf := xaSbGetVal(f, rpoNum)
	rt := xaSbGetVal(target, rpoNum)
	if (rf > rt) {
		return xaAirVChkUp(xaSbGetVal(f, idom), target, idom, rpoNum)
	} else {
		return f
	}
}

// Computes the nearest common dominator of two blocks using the Cooper-Harvey-Kennedy two-finger algorithm.
func xaAirVChkIntersect(b1 any, b2 any, idom any, rpoNum any) any {
	if (b1 == b2) {
		return b1
	} else {
		f1 := xaAirVChkUp(b1, b2, idom, rpoNum)
		f2 := xaAirVChkUp(b2, f1, idom, rpoNum)
		return xaAirVChkIntersect(f1, f2, idom, rpoNum)
	}
}

// Finds the first predecessor of a block that already has a computed idom entry.
func xaAirVChkFirstPred(preds any, idom any) any {
	if (preds == nil) {
		return nil
	} else if (!(alTruthy(xaSbHasP(alHead(preds), idom)))) {
		return xaAirVChkFirstPred(alTail(preds), idom)
	} else {
		return alCons(alHead(preds), alTail(preds))
	}
}

// Intersects all processed predecessors' dominator chains to compute a block's new immediate dominator.
func xaAirVChkMergePreds(preds any, curIdom any, idom any, rpoNum any) any {
	if (preds == nil) {
		return curIdom
	} else {
		p := alHead(preds)
		if (!(alTruthy(xaSbHasP(p, idom)))) {
			return xaAirVChkMergePreds(alTail(preds), curIdom, idom, rpoNum)
		} else {
			return xaAirVChkMergePreds(alTail(preds), xaAirVChkIntersect(p, curIdom, idom, rpoNum), idom, rpoNum)
		}
	}
}

// Runs one iterative Cooper-Harvey-Kennedy pass over RPO blocks, returning updated idom map and changed flag.
func xaAirVChkPass(rpo any, predsM any, idom any, rpoNum any, changed any) any {
	if (rpo == nil) {
		return alCons(idom, changed)
	} else {
		b := alHead(rpo)
		if (b == 0) {
			return xaAirVChkPass(alTail(rpo), predsM, idom, rpoNum, changed)
		} else {
			ps := xaSbGetVal(b, predsM)
			fp := xaAirVChkFirstPred(ps, idom)
			if (fp == nil) {
				return xaAirVChkPass(alTail(rpo), predsM, idom, rpoNum, changed)
			} else {
				newId := xaAirVChkMergePreds(alTail(fp), alHead(fp), idom, rpoNum)
				oldId := xaSbGetVal(b, idom)
				if ((oldId == nil) || (!(oldId == newId))) {
					return xaAirVChkPass(alTail(rpo), predsM, xaSbPut(b, newId, idom), rpoNum, true)
				} else {
					return xaAirVChkPass(alTail(rpo), predsM, idom, rpoNum, changed)
				}
			}
		}
	}
}

// Iterates CHK dominator passes until convergence to produce the exact immediate-dominator tree.
func xaAirVComputeIdomLoop(rpo any, predsM any, idom any, rpoNum any) any {
	res := xaAirVChkPass(rpo, predsM, idom, rpoNum, nil)
	if (alTail(res) == nil) {
		return alHead(res)
	} else {
		return xaAirVComputeIdomLoop(rpo, predsM, alHead(res), rpoNum)
	}
}

// Tests whether block a dominates block b by walking idom links toward the entry block.
func xaAirVDomP(a any, b any, idom any) any {
	if (a == b) {
		return true
	} else if (b == 0) {
		return nil
	} else {
		p := xaSbGetVal(b, idom)
		if (p == nil) {
			return nil
		} else if (p == b) {
			return nil
		} else {
			return xaAirVDomP(a, p, idom)
		}
	}
}

// Verifies that every SSA variable used at (b, idx) is strictly dominated by its defining site.
func xaAirVCheckVarDom(vars any, b any, idx any, reachableP any, valtbl any, idom any, fnName any, blkName any, src any, errs any) any {
	if (vars == nil) {
		return errs
	} else {
		vn := alHead(vars)
		ve := xaAirVValEntry(vn, valtbl)
		if (ve == nil) {
			return xaAirVCheckVarDom(alTail(vars), b, idx, reachableP, valtbl, idom, fnName, blkName, src, errs)
		} else {
			defBlk := nth(3, ve)
			defIdx := nth(4, ve)
			defOp := alStr(nth(5, ve))
			ok := func() any {
				if (defBlk == b) {
					return ((defIdx < 0) || (defIdx < idx) || alEqual(defOp, "param"))
				} else if (reachableP == nil) {
					return true
				} else {
					return xaAirVDomP(defBlk, b, idom)
				}
			}()
			if alTruthy(ok) {
				return xaAirVCheckVarDom(alTail(vars), b, idx, reachableP, valtbl, idom, fnName, blkName, src, errs)
			} else {
				return xaAirVCheckVarDom(
					alTail(vars),
					b,
					idx,
					reachableP,
					valtbl,
					idom,
					fnName,
					blkName,
					src,
					xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						xaCat5(
							"SSA dominance violation: use of ",
							alStr(vn),
							" (defined in blk ",
							alStr(defBlk),
							xaCat3(" idx ", alStr(defIdx), ") not dominated"),
						),
					),
				)
			}
		}
	}
}

// Checks SSA dominance for all operand uses across a block's instruction sequence.
func xaAirVCheckDomInsts(insts any, i any, n any, b any, reachableP any, valtbl any, idom any, fnName any, blkName any, errs any) any {
	if (i >= n) {
		return errs
	} else {
		inst := xaAirVInstAt(insts, i)
		vars := xaAirVInstVars(inst)
		e1 := xaAirVCheckVarDom(
			vars,
			b,
			i,
			reachableP,
			valtbl,
			idom,
			fnName,
			blkName,
			xaAirInstSrc(inst),
			errs,
		)
		return xaAirVCheckDomInsts(insts, alWrap((i + 1)), n, b, reachableP, valtbl, idom, fnName, blkName, e1)
	}
}

// Checks SSA dominance across all blocks and rejects orphan handler blocks untargeted by reachable h.catch.enter.
func xaAirVCheckDomBlks(blocks any, b any, nb any, rpoNum any, valtbl any, idom any, htargetsM any, fnName any, errs any) any {
	if (b >= nb) {
		return errs
	} else {
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		n := xaAirVNinsts(insts)
		reachableP := xaSbHasP(b, rpoNum)
		isH := xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")
		e0 := func() any {
			if (alTruthy(isH) && ((reachableP == nil) || (!(alTruthy(xaSbHasP(b, htargetsM)))))) {
				return xaAirVPushErr(
					errs,
					fnName,
					bname,
					nil,
					"Orphan handler block not targeted by any reachable h.catch.enter",
				)
			} else {
				return errs
			}
		}()
		e1 := xaAirVCheckDomInsts(insts, 0, n, b, reachableP, valtbl, idom, fnName, bname, e0)
		term := xaAirBlkTerm(blk)
		e2 := func() any {
			if (term == nil) {
				return e1
			} else {
				return xaAirVCheckVarDom(
					xaAirVTermVars(term),
					b,
					n,
					reachableP,
					valtbl,
					idom,
					fnName,
					bname,
					xaAirTermSrc(term),
					e1,
				)
			}
		}()
		return xaAirVCheckDomBlks(blocks, alWrap((b + 1)), nb, rpoNum, valtbl, idom, htargetsM, fnName, e2)
	}
}

// Enforces that edges into a unique block param pass a single-use, non-constant unique variable.
func xaAirVCheckUniqueEdgeParams(argOps any, bparams any, idx any, valtbl any, blocks any, usesM any, fnName any, blkName any, errs any) any {
	if ((argOps == nil) || (bparams == nil)) {
		return errs
	} else {
		bp := alHead(bparams)
		aop := alHead(argOps)
		bfacts := xaAirVParamFacts(bp)
		bname := xaAirVParamName(bp)
		isU := alOr(
			xaAirVHasFactP(bfacts, "unique"),
			func() any {
				return xaAirVHasFactP(xaAirVValFacts(bname, valtbl), "unique")
			},
		)
		if (isU == nil) {
			return xaAirVCheckUniqueEdgeParams(
				alTail(argOps),
				alTail(bparams),
				alWrap((idx + 1)),
				valtbl,
				blocks,
				usesM,
				fnName,
				blkName,
				errs,
			)
		} else if (alEq(xaAirVOpTag(aop), alSym("var")) &&
			alTruthy(func() any {
				anm := xaAirVOpArg1(aop)
				return alAnd(
					xaAirVHasFactP(xaAirVValFacts(anm, valtbl), "unique"),
					func() any {
						return (xaAirVValConstOriginLoop(anm, valtbl, blocks, map[any]any{}, 0) == nil)
					},
				)
			}())) {
			anm := xaAirVOpArg1(aop)
			aroot := xaAirVRefineRoot(anm, valtbl, blocks, map[any]any{}, 0)
			uc := func() any {
				u := xaSbGetVal(aroot, usesM)
				if (u == nil) {
					return 0
				} else {
					return u
				}
			}()
			e1 := func() any {
				if (uc > 1) {
					return xaAirVPushErr(
						errs,
						fnName,
						blkName,
						nil,
						alCat("Block param ", alCat(alStr(bname), alCat(" carries unique fact but edge arg ", alCat(alStr(anm), " has multiple uses")))),
					)
				} else {
					return errs
				}
			}()
			return xaAirVCheckUniqueEdgeParams(
				alTail(argOps),
				alTail(bparams),
				alWrap((idx + 1)),
				valtbl,
				blocks,
				usesM,
				fnName,
				blkName,
				e1,
			)
		} else {
			return xaAirVCheckUniqueEdgeParams(
				alTail(argOps),
				alTail(bparams),
				alWrap((idx + 1)),
				valtbl,
				blocks,
				usesM,
				fnName,
				blkName,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					nil,
					alCat("Block param ", alCat(alStr(bname), " carries unique fact but edge passes non-unique or constant arg")),
				),
			)
		}
	}
}

// Checks all incoming CFG edges to a block against its unique block parameters.
func xaAirVCheckUniqueEdgesLoop(inEdges any, bparams any, valtbl any, blocks any, usesM any, fnName any, blkName any, errs any) any {
	if (inEdges == nil) {
		return errs
	} else {
		ed := alHead(inEdges)
		return xaAirVCheckUniqueEdgesLoop(
			alTail(inEdges),
			bparams,
			valtbl,
			blocks,
			usesM,
			fnName,
			blkName,
			xaAirVCheckUniqueEdgeParams(
				nth(1, ed),
				bparams,
				0,
				valtbl,
				blocks,
				usesM,
				fnName,
				blkName,
				errs,
			),
		)
	}
}

// Audits unique block-parameter ownership transfer across all non-entry blocks using root use counts.
func xaAirVCheckUniqueBlksUses(blocks any, b any, nb any, inEdgesM any, valtbl any, usesM any, fnName any, errs any) any {
	if (b >= nb) {
		return errs
	} else {
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		bparams := xaAirBlkParams(blk)
		ies := xaSbGetVal(b, inEdgesM)
		e1 := func() any { if ((b == 0) || (ies == nil)) { return errs }; return xaAirVCheckUniqueEdgesLoop(ies, bparams, valtbl, blocks, usesM, fnName, bname, errs) }()
		return xaAirVCheckUniqueBlksUses(blocks, alWrap((b + 1)), nb, inEdgesM, valtbl, usesM, fnName, e1)
	}
}

// Find the data label recorded for the identical source datum object `src` in bucket `ents`, scanning at most `lim`
// recent entries to stay linear on pathological identical-content tables, or nil.
func xaAirLIdentFind(ents any, src any, lim any) any {
	if ((ents == nil) || (lim <= 0)) {
		return nil
	} else if alEq(alHead(alHead(ents)), src) {
		return alTail(alHead(ents))
	} else {
		return xaAirLIdentFind(alTail(ents), src, alWrap((lim - 1)))
	}
}

// Compute a cheap deterministic `datatbl` bucket key for source-identity lookup so distinct literals do not trigger
// O(n^2) linear scans and large (>128-node) literals avoid megabyte formatting.
func xaAirLIdentBkey(kind any, payload any) any {
	if alEqual(kind, "vec") {
		if alTruthy(xaAirLSmallSexpP(payload, nil, 128)) {
			return alCat("QV:", xaStdFormatSexp(payload))
		} else {
			return alCat("QVL:", alStr(alLen(payload)))
		}
	} else if alTruthy(xaAirLSmallSexpP(payload, nil, 128)) {
		return alCat("QP:", xaStdFormatSexp(payload))
	} else if symbolp(alHead(payload)) {
		return alCat("QPL:S:", alStr(alHead(payload)))
	} else {
		return "QPL:"
	}
}

// Reuse the module data label recorded for the identical source datum object `src` (bucketed by `kind` and compact
// content or coarse shape, checking the newest 256 entries), or allocate a fresh label preserving per-occurrence identity.
func xaAirLIdentData(pfx any, kind any, src any, payload any, st any) any {
	tbl := xaAirLStDatatbl(st)
	bkey := xaAirLIdentBkey(kind, payload)
	ents := alGet(tbl, bkey)
	hit := xaAirLIdentFind(ents, src, 256)
	if (!(hit == nil)) {
		return alCons(hit, st)
	} else {
		did := xaAirLStDataid(st)
		lbl := alCat(pfx, alStr(did))
		ntbl := alPut(tbl, bkey, alCons(alCons(src, lbl), ents))
		ndata := alCons([]any{lbl, kind, payload}, xaAirLStDatarev(st))
		st1 := xaAirLStSetData(st, ntbl, ndata, alWrap((did + 1)))
		return alCons(lbl, st1)
	}
}

// Classify portable non-allocating FFI runtime helpers shared by x86-64, AArch64, and wasm32 call.rt sites so they
// omit safepoint flags and avoid forcing counted GC frames.
func xaAirFfiNogcP(nm any) any {
	return alOr(
		alEqual(nm, "rt_ffi_find_json_special"),
		func() any {
			return alOr(
				alEqual(nm, "rt_ffi_skip_json_ws"),
				func() any {
					return alOr(
						alEqual(nm, "rt_ffi_span_eq"),
						func() any {
							return alOr(
								alEqual(nm, "rt_ffi_memeq"),
								func() any {
									return alOr(
										alEqual(nm, "rt_ffi_copy_at"),
										func() any {
											return alOr(
												alEqual(nm, "rt_ffi_memcpy"),
												func() any {
													return alOr(
														alEqual(nm, "rt_ffi_memset"),
														func() any {
															return alOr(
																alEqual(nm, "rt_ffi_read_u8"),
																func() any {
																	return alOr(
																		alEqual(nm, "rt_ffi_write_u8"),
																		func() any {
																			return alOr(
																				alEqual(nm, "rt_ffi_read_i64_fx"),
																				func() any {
																					return alOr(
																						alEqual(nm, "rt_ffi_read_i32"),
																						func() any {
																							return alOr(
																								alEqual(nm, "rt_ffi_read_u32"),
																								func() any {
																									return alOr(
																										alEqual(nm, "rt_ffi_write_i32"),
																										func() any {
																											return alOr(
																												alEqual(nm, "rt_ffi_write_i64"),
																												func() any {
																													return alOr(
																														alEqual(nm, "rt_ffi_write_f64"),
																														func() any {
																															return alOr(
																																alEqual(nm, "rt_ffi_write_f32"),
																																func() any {
																																	return alOr(
																																		alEqual(nm, "rt_ffi_read_u32_be"),
																																		func() any {
																																			return alOr(
																																				alEqual(nm, "rt_ffi_write_u32_be"),
																																				func() any {
																																					return alOr(
																																						alEqual(nm, "rt_ffi_write_u64_be"),
																																						func() any {
																																							return alOr(
																																								alEqual(nm, "rt_ffi_f64_dot_ptr_u"),
																																								func() any {
																																									return alOr(
																																										alEqual(nm, "rt_ffi_scan_copy_json_str"),
																																										func() any {
																																											return alOr(
																																												alEqual(nm, "rt_ffi_parse_i64_to"),
																																												func() any {
																																													return alOr(
																																														alEqual(nm, "rt_ffi_parse_f64_to"),
																																														func() any {
																																															return alOr(
																																																alEqual(nm, "rt_ffi_read_leb128_to"),
																																																func() any {
																																																	return alOr(
																																																		alEqual(nm, "rt_ffi_read_zigzag_to"),
																																																		func() any {
																																																			return alOr(
																																																				alEqual(nm, "rt_ffi_read_zigzag_array"),
																																																				func() any {
																																																					return alOr(
																																																						alEqual(nm, "rt_ffi_write_leb128"),
																																																						func() any {
																																																							return alOr(
																																																								alEqual(nm, "rt_ffi_write_zigzag"),
																																																								func() any {
																																																									return alOr(
																																																										alEqual(nm, "rt_ffi_write_zigzag_from"),
																																																										func() any {
																																																											return alOr(
																																																												alEqual(nm, "rt_ffi_write_zigzag_array"),
																																																												func() any {
																																																													return alOr(
																																																														alEqual(nm, "rt_ffi_write_bytes"),
																																																														func() any {
																																																															return alOr(alEqual(nm, "rt_ffi_write_i64_dec"), func() any { return xaWordRtZcFfiP(nm) })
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

// Returns `(arch nargs ndsts sysreg-dir)` for a known privileged `l.isa` intrinsic kind, or nil when unknown.
func xaAirIsaInfo(kind any) any {
	if (alEqual(kind, "x64-in8") ||
		alEqual(kind, "x64-in16") ||
		alEqual(kind, "x64-in32") ||
		alEqual(kind, "x64-rdmsr")) {
		return []any{"x64", 1, 1, nil}
	} else if (alEqual(kind, "x64-out8") ||
		alEqual(kind, "x64-out16") ||
		alEqual(kind, "x64-out32") ||
		alEqual(kind, "x64-wrmsr")) {
		return []any{"x64", 2, 0, nil}
	} else if alEqual(kind, "x64-cpuid") {
		return []any{"x64", 2, 4, nil}
	} else if alEqual(kind, "x64-rdtsc") {
		return []any{"x64", 0, 1, nil}
	} else if (alEqual(kind, "x64-rdrand") || alEqual(kind, "x64-rdseed")) {
		return []any{"x64", 0, 2, nil}
	} else if alEqual(kind, "x64-hlt") {
		return []any{"x64", 0, 0, nil}
	} else if alEqual(kind, "a64-mrs") {
		return []any{"a64", 0, 1, "r"}
	} else if alEqual(kind, "a64-msr") {
		return []any{"a64", 1, 0, "w"}
	} else if (alEqual(kind, "a64-rndr") || alEqual(kind, "a64-rndrrs")) {
		return []any{"a64", 0, 2, nil}
	} else if (alEqual(kind, "a64-hvc0") || alEqual(kind, "a64-smc0")) {
		return []any{"a64", 4, 4, nil}
	} else if (alEqual(kind, "a64-wfi") ||
		alEqual(kind, "a64-dsb-sy") ||
		alEqual(kind, "a64-dsb-ish") ||
		alEqual(kind, "a64-dsb-ishst") ||
		alEqual(kind, "a64-isb")) {
		return []any{"a64", 0, 0, nil}
	} else if (alEqual(kind, "a64-dc-cvac") ||
		alEqual(kind, "a64-dc-civac") ||
		alEqual(kind, "a64-dc-ivac") ||
		alEqual(kind, "a64-ic-ivau")) {
		return []any{"a64", 1, 0, nil}
	} else {
		return nil
	}
}

// Tail-recursively compares two strings of equal length ASCII case-insensitively.
// local
func xaAirAsciiEqCiLoop(a any, b any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		ua := func() any { if ((ca >= 97) && (ca <= 122)) { return alWrap((ca - 32)) }; return ca }()
		ub := func() any { if ((cb >= 97) && (cb <= 122)) { return alWrap((cb - 32)) }; return cb }()
		if (ua == ub) {
			return xaAirAsciiEqCiLoop(a, b, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// True when string `a` equals ASCII uppercase string `b` case-insensitively.
// local
func xaAirAsciiEqCi(a any, b any) any {
	return alAnd(
		stringp(a),
		func() any {
			return alAnd((alLen(a) == alLen(b)), func() any { return xaAirAsciiEqCiLoop(a, b, 0, alLen(b)) })
		},
	)
}

// Returns `(enc15 access)` (`"ro"`, `"wo"`, or `"rw"`) for an allowlisted AArch64 system register, or nil.
func xaAirA64SysregInfo(name any) any {
	if alTruthy(xaAirAsciiEqCi(name, "CNTVCT_EL0")) {
		return []any{24322, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "CNTFRQ_EL0")) {
		return []any{24320, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "CNTV_CTL_EL0")) {
		return []any{24345, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "CNTV_CVAL_EL0")) {
		return []any{24346, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "CNTV_TVAL_EL0")) {
		return []any{24344, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "MPIDR_EL1")) {
		return []any{16389, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ID_AA64ISAR0_EL1")) {
		return []any{16432, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "RNDR")) {
		return []any{22816, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "RNDRRS")) {
		return []any{22817, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_PMR_EL1")) {
		return []any{16944, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_IAR0_EL1")) {
		return []any{17984, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_EOIR0_EL1")) {
		return []any{17985, "wo"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_HPPIR0_EL1")) {
		return []any{17986, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_BPR0_EL1")) {
		return []any{17987, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_DIR_EL1")) {
		return []any{18009, "wo"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_RPR_EL1")) {
		return []any{18011, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_SGI1R_EL1")) {
		return []any{18013, "wo"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_ASGI1R_EL1")) {
		return []any{18014, "wo"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_SGI0R_EL1")) {
		return []any{18015, "wo"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_IAR1_EL1")) {
		return []any{18016, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_EOIR1_EL1")) {
		return []any{18017, "wo"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_HPPIR1_EL1")) {
		return []any{18018, "ro"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_BPR1_EL1")) {
		return []any{18019, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_CTLR_EL1")) {
		return []any{18020, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_SRE_EL1")) {
		return []any{18021, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_IGRPEN0_EL1")) {
		return []any{18022, "rw"}
	} else if alTruthy(xaAirAsciiEqCi(name, "ICC_IGRPEN1_EL1")) {
		return []any{18023, "rw"}
	} else {
		return nil
	}
}

// Checks that every operand in `args` has type `i64` for `l.isa`.
// local
func xaAirVCheckIsaArgs(args any, valtbl any, fnName any, blkName any, src any, errs any) any {
	if (args == nil) {
		return errs
	} else {
		ty := xaAirVOpType(alHead(args), valtbl)
		e1 := func() any { if ((!(ty == nil)) && alTruthy(xaAirVTypeIsP(ty, "i64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.isa operands must have type i64") }()
		return xaAirVCheckIsaArgs(alTail(args), valtbl, fnName, blkName, src, e1)
	}
}

// Checks that every destination in `dsts` has type `i64` for `l.isa`.
// local
func xaAirVCheckIsaDsts(dsts any, fnName any, blkName any, src any, errs any) any {
	if (dsts == nil) {
		return errs
	} else {
		ty := xaAirVParamType(alHead(dsts))
		e1 := func() any { if alTruthy(xaAirVTypeIsP(ty, "i64")) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.isa destinations must have type i64") }()
		return xaAirVCheckIsaDsts(alTail(dsts), fnName, blkName, src, e1)
	}
}

// Fail-closed AIR verifier check for privileged `l.isa` instructions (kind, arity, i64 types, and sysreg allowlist).
func xaAirVCheckIsaInst(inst any, valtbl any, fnName any, blkName any, errs any) any {
	attrs := xaAirInstAttrs(inst)
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ka := xaAirVGetAttr(attrs, "isa")
	kind := func() any { if ((!(ka == nil)) && stringp(alTail(ka))) { return alTail(ka) }; return nil }()
	info := func() any { if (kind == nil) { return nil }; return xaAirIsaInfo(kind) }()
	if (info == nil) {
		return xaAirVPushErr(errs, fnName, blkName, src, "l.isa requires valid (attr isa ...) kind")
	} else {
		nargs := nth(1, info)
		ndsts := nth(2, info)
		sdir := nth(3, info)
		e1 := func() any { if (xaListLen(args) == nargs) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat("l.isa wrong arg count for ", kind)) }()
		e2 := func() any { if (xaListLen(dsts) == ndsts) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, alCat("l.isa wrong dst count for ", kind)) }()
		e3 := xaAirVCheckIsaArgs(args, valtbl, fnName, blkName, src, e2)
		e4 := xaAirVCheckIsaDsts(dsts, fnName, blkName, src, e3)
		sa := xaAirVGetAttr(attrs, "sysreg")
		if (sdir == nil) {
			if (sa == nil) {
				return e4
			} else {
				return xaAirVPushErr(e4, fnName, blkName, src, alCat("l.isa unexpected sysreg attr for ", kind))
			}
		} else {
			sname := func() any { if ((!(sa == nil)) && stringp(alTail(sa))) { return alTail(sa) }; return nil }()
			sinfo := func() any { if (sname == nil) { return nil }; return xaAirA64SysregInfo(sname) }()
			if (sinfo == nil) {
				return xaAirVPushErr(e4, fnName, blkName, src, "l.isa unknown or disallowed AArch64 sysreg")
			} else if (alEqual(sdir, "r") && alEqual(nth(1, sinfo), "wo")) {
				return xaAirVPushErr(e4, fnName, blkName, src, alCat("l.isa cannot read write-only sysreg ", sname))
			} else if (alEqual(sdir, "w") && alEqual(nth(1, sinfo), "ro")) {
				return xaAirVPushErr(e4, fnName, blkName, src, alCat("l.isa cannot write read-only sysreg ", sname))
			} else {
				return e4
			}
		}
	}
}

// True when every word of multi-word bitset `bs` is zero.
// local
func xaAirVBsZeroLoop(bs []int64, i int64, nw int64) bool {
	if (i >= nw) {
		return true
	} else if (!(alVecRef(bs, i) == 0)) {
		return nil
	} else {
		return xaAirVBsZeroLoop(bs, alWrap((i + 1)), nw)
	}
}

// True when bitset `bs` (single `i64` for `nw = 1`, else `i64-vec` of `nw` words) is empty.
// local
func xaAirVBsEmptyP(bs any, nw int64) bool {
	if (nw == 1) {
		return (bs == 0)
	} else {
		return xaAirVBsZeroLoop(bs, 0, nw)
	}
}

// True when bit `bit` is set in bitset `bs`.
// local
func xaAirVBsHasP(bs any, bit int64, nw int64) bool {
	if (nw == 1) {
		return (!((bs & alWrap(alShl(1, bit))) == 0))
	} else {
		return (!((alVecRef(bs, alWrap(alDiv(bit, 58))) & alWrap(alShl(1, alMod(bit, 58)))) == 0))
	}
}

// Returns bitset `bs` with `bit` set (reusing `bs` when already set).
// local
func xaAirVBsSet(bs any, bit int64, nw int64) any {
	if (nw == 1) {
		return (bs | alWrap(alShl(1, bit)))
	} else {
		w := alWrap(alDiv(bit, 58))
		m := alWrap(alShl(1, alMod(bit, 58)))
		old := alVecRef(bs, w)
		if (!((old & m) == 0)) {
			return bs
		} else {
			return i64VecSet(bs, w, (old | m))
		}
	}
}

// Returns bitset `bs` with `bit` cleared (reusing `bs` when already clear).
// local
func xaAirVBsDel(bs any, bit int64, nw int64) any {
	if (nw == 1) {
		return (bs & (-1 ^ alWrap(alShl(1, bit))))
	} else {
		w := alWrap(alDiv(bit, 58))
		m := alWrap(alShl(1, alMod(bit, 58)))
		old := alVecRef(bs, w)
		if ((old & m) == 0) {
			return bs
		} else {
			return i64VecSet(bs, w, (old & (-1 ^ m)))
		}
	}
}

// True when every bit of `b` is already set in `a`.
// local
func xaAirVBsSubLoop(a []int64, b []int64, i int64, nw int64) bool {
	if (i >= nw) {
		return true
	} else if (!((alVecRef(b, i) & (-1 ^ alVecRef(a, i))) == 0)) {
		return nil
	} else {
		return xaAirVBsSubLoop(a, b, alWrap((i + 1)), nw)
	}
}

// Fills `!i64-vec` `dst` with word-wise OR of `a` and `b`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
func xaAirVBsOrLoop(a []int64, b []int64, i int64, nw int64, dst []int64) []int64 {
	if (i >= nw) {
		return dst
	} else {
		return xaAirVBsOrLoop(a, b, alWrap((i + 1)), nw, i64VecSet(dst, i, (alVecRef(a, i) | alVecRef(b, i))))
	}
}

// Union of bitsets `a` and `b`, returning `a` identically (zero allocation) whenever `b` is a subset of `a`.
// local
func xaAirVBsOr(a any, b any, nw int64) any {
	if (nw == 1) {
		return (a | b)
	} else if alEq(a, b) {
		return a
	} else if alTruthy(xaAirVBsSubLoop(a, b, 0, nw)) {
		return a
	} else {
		return xaAirVBsOrLoop(a, b, 0, nw, i64VecMake(nw, 0))
	}
}

// Registers `ptr` fparams, all block params, and `ptr` inst dsts into `(pmap nid has-ptr)` in one `!map` tail loop.
// local
// !unique: pmap: !map
func xaAirVP1ColAll(fparams any, blocks any, b int64, nb int64, bparams any, b0P bool, i int64, insts any, ni int64, dsts any, valtbl any, pmap map[any]any, nid int64, hasPtr any) any {
	if pairp(fparams) {
		p := alHead(fparams)
		nm := xaAirVParamName(p)
		isP := alOr(
			xaAirVTypeIsP(xaAirVParamType(p), "ptr"),
			func() any {
				return xaAirVTypeIsP(xaAirVValType(nm, valtbl), "ptr")
			},
		)
		if (alTruthy(isP) && (!(alHas(pmap, nm)))) {
			return xaAirVP1ColAll(
				alTail(fparams),
				blocks,
				b,
				nb,
				bparams,
				b0P,
				i,
				insts,
				ni,
				dsts,
				valtbl,
				alPut(pmap, nm, nid),
				alWrap((nid + 1)),
				true,
			)
		} else {
			return xaAirVP1ColAll(
				alTail(fparams),
				blocks,
				b,
				nb,
				bparams,
				b0P,
				i,
				insts,
				ni,
				dsts,
				valtbl,
				pmap,
				nid,
				alOr(hasPtr, func() any { return isP }),
			)
		}
	} else if pairp(bparams) {
		p := alHead(bparams)
		nm := xaAirVParamName(p)
		isP := alAnd(
			b0P,
			func() any {
				return alOr(
					xaAirVTypeIsP(xaAirVParamType(p), "ptr"),
					func() any {
						return xaAirVTypeIsP(xaAirVValType(nm, valtbl), "ptr")
					},
				)
			},
		)
		if (!(alHas(pmap, nm))) {
			return xaAirVP1ColAll(
				nil,
				blocks,
				b,
				nb,
				alTail(bparams),
				b0P,
				i,
				insts,
				ni,
				dsts,
				valtbl,
				alPut(pmap, nm, nid),
				alWrap((nid + 1)),
				alOr(hasPtr, func() any { return isP }),
			)
		} else {
			return xaAirVP1ColAll(
				nil,
				blocks,
				b,
				nb,
				alTail(bparams),
				b0P,
				i,
				insts,
				ni,
				dsts,
				valtbl,
				pmap,
				nid,
				alOr(hasPtr, func() any { return isP }),
			)
		}
	} else if pairp(dsts) {
		d := alHead(dsts)
		isP := xaAirVTypeIsP(xaAirVParamType(d), "ptr")
		nm := func() any { if alTruthy(isP) { return xaAirVDstName(d) }; return nil }()
		if (alTruthy(isP) && (!(alHas(pmap, nm)))) {
			return xaAirVP1ColAll(
				nil,
				blocks,
				b,
				nb,
				nil,
				nil,
				i,
				insts,
				ni,
				alTail(dsts),
				valtbl,
				alPut(pmap, nm, nid),
				alWrap((nid + 1)),
				true,
			)
		} else {
			return xaAirVP1ColAll(
				nil,
				blocks,
				b,
				nb,
				nil,
				nil,
				i,
				insts,
				ni,
				alTail(dsts),
				valtbl,
				pmap,
				nid,
				alOr(hasPtr, func() any { return isP }),
			)
		}
	} else if (i < ni) {
		ds := xaAirInstDsts(alVecRef(insts, i))
		return xaAirVP1ColAll(
			nil,
			blocks,
			b,
			nb,
			nil,
			nil,
			alWrap((i + 1)),
			insts,
			ni,
			ds,
			valtbl,
			pmap,
			nid,
			hasPtr,
		)
	} else if (b >= nb) {
		return []any{pmap, nid, hasPtr}
	} else {
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		return xaAirVP1ColAll(
			nil,
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirBlkParams(blk),
			(b == 0),
			0,
			is,
			alLen(is),
			nil,
			valtbl,
			pmap,
			nid,
			hasPtr,
		)
	}
}

// Seeds entry bitset with `ptr`-typed function or entry-block parameters.
// local
func xaAirVP1BsSeed(params any, valtbl any, pmap any, bs any, nw int64) any {
	if (params == nil) {
		return bs
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		isP := alOr(
			xaAirVTypeIsP(xaAirVParamType(p), "ptr"),
			func() any {
				return xaAirVTypeIsP(xaAirVValType(nm, valtbl), "ptr")
			},
		)
		bit := func() any { if alTruthy(isP) { return alGet(pmap, nm) }; return nil }()
		return xaAirVP1BsSeed(
			alTail(params),
			valtbl,
			pmap,
			func() any { if (bit == nil) { return bs }; return xaAirVBsSet(bs, bit, nw) }(),
			nw,
		)
	}
}

// Clears all names in `dsts` from bitset `bs`.
// local
func xaAirVP1BsDelDsts(dsts any, bs any, pmap any, nw int64) any {
	if (dsts == nil) {
		return bs
	} else {
		bit := alGet(pmap, xaAirVDstName(alHead(dsts)))
		return xaAirVP1BsDelDsts(
			alTail(dsts),
			func() any { if (bit == nil) { return bs }; return xaAirVBsDel(bs, bit, nw) }(),
			pmap,
			nw,
		)
	}
}

// Clears all names in `params` from bitset `bs`.
// local
func xaAirVP1BsDelParams(params any, bs any, pmap any, nw int64) any {
	if (params == nil) {
		return bs
	} else {
		bit := alGet(pmap, xaAirVParamName(alHead(params)))
		return xaAirVP1BsDelParams(
			alTail(params),
			func() any { if (bit == nil) { return bs }; return xaAirVBsDel(bs, bit, nw) }(),
			pmap,
			nw,
		)
	}
}

// Adds all `ptr`-typed names in `dsts` to bitset `bs`.
// local
func xaAirVP1BsAddPtrs(dsts any, bs any, pmap any, nw int64) any {
	if (dsts == nil) {
		return bs
	} else {
		d := alHead(dsts)
		bit := func() any { if alTruthy(xaAirVTypeIsP(xaAirVParamType(d), "ptr")) { return alGet(pmap, xaAirVDstName(d)) }; return nil }()
		return xaAirVP1BsAddPtrs(
			alTail(dsts),
			func() any { if (bit == nil) { return bs }; return xaAirVBsSet(bs, bit, nw) }(),
			pmap,
			nw,
		)
	}
}

// True when any top-level `var` operand of `args` is set in bitset `bs`.
// local
func xaAirVP1BsArgsAnyP(args any, bs any, pmap any, nw int64) any {
	if (args == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alTruthy(func() any {
			bit := alGet(pmap, xaAirVOpArg1(alHead(args)))
			return alAnd((!(bit == nil)), func() any { return xaAirVBsHasP(bs, bit, nw) })
		}())) {
		return true
	} else {
		return xaAirVP1BsArgsAnyP(alTail(args), bs, pmap, nw)
	}
}

// True when a store or atomic writes a live SSA `ptr` (set in `defd`) into memory.
// local
func xaAirVP1BsStoresPtrP(opstr any, args any, defd any, pmap any, nw int64) any {
	return alAnd(
		xaAirVPtrMemStoreOpP(opstr),
		func() any {
			return func() any {
				v := xaAirVLastArg(args)
				return alAnd(
					alEq(xaAirVOpTag(v), alSym("var")),
					func() any {
						return func() any {
							bit := alGet(pmap, xaAirVOpArg1(v))
							return alAnd((!(bit == nil)), func() any { return xaAirVBsHasP(defd, bit, nw) })
						}()
					},
				)
			}()
		},
	)
}

// Emits Rule P1 errors for any variable in `vars` set in `poisoned`.
// local
func xaAirVP1BsChkVars(vars any, poisoned any, pmap any, nw int64, fnName any, blkName any, src any, errs any) any {
	if (vars == nil) {
		return errs
	} else {
		vn := alHead(vars)
		bit := alGet(pmap, vn)
		if ((!(bit == nil)) && alTruthy(xaAirVBsHasP(poisoned, bit, nw))) {
			return xaAirVP1BsChkVars(
				alTail(vars),
				poisoned,
				pmap,
				nw,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat("Rule P1 violation: ptr ", alCat(alStr(vn), " used after a safepoint")),
				),
			)
		} else {
			return xaAirVP1BsChkVars(alTail(vars), poisoned, pmap, nw, fnName, blkName, src, errs)
		}
	}
}

// Emits Rule P1 errors for any live heap `ptr` in `vars` passed to a safepointing unknown call.
// local
func xaAirVP1BsChkCall(vars any, defd any, pmap any, nw int64, opstr any, fnName any, blkName any, src any, errs any) any {
	if (vars == nil) {
		return errs
	} else {
		vn := alHead(vars)
		bit := alGet(pmap, vn)
		if ((!(bit == nil)) && alTruthy(xaAirVBsHasP(defd, bit, nw))) {
			return xaAirVP1BsChkCall(
				alTail(vars),
				defd,
				pmap,
				nw,
				opstr,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4("Rule P1 violation: live heap ptr ", alStr(vn), " passed to safepointing ", opstr),
				),
			)
		} else {
			return xaAirVP1BsChkCall(alTail(vars), defd, pmap, nw, opstr, fnName, blkName, src, errs)
		}
	}
}

// Transfers live and poisoned `ptr` bits from edge arguments `arg-ops` to block parameters `params`.
// local
func xaAirVP1BsEdgeParams(argOps any, params any, dout any, pout any, dacc any, pacc any, pmap any, nw int64) any {
	if ((argOps == nil) || (params == nil)) {
		return alCons(dacc, pacc)
	} else {
		aop := alHead(argOps)
		if alEq(xaAirVOpTag(aop), alSym("var")) {
			abit := alGet(pmap, xaAirVOpArg1(aop))
			pbit := alGet(pmap, xaAirVParamName(alHead(params)))
			if ((abit == nil) || (pbit == nil)) {
				return xaAirVP1BsEdgeParams(alTail(argOps), alTail(params), dout, pout, dacc, pacc, pmap, nw)
			} else {
				return xaAirVP1BsEdgeParams(
					alTail(argOps),
					alTail(params),
					dout,
					pout,
					func() any { if alTruthy(xaAirVBsHasP(dout, abit, nw)) { return xaAirVBsSet(dacc, pbit, nw) }; return dacc }(),
					func() any { if alTruthy(xaAirVBsHasP(pout, abit, nw)) { return xaAirVBsSet(pacc, pbit, nw) }; return pacc }(),
					pmap,
					nw,
				)
			}
		} else {
			return xaAirVP1BsEdgeParams(alTail(argOps), alTail(params), dout, pout, dacc, pacc, pmap, nw)
		}
	}
}

// Bitset twin of `xa-air-v-step-p1-insts`: skips `inst-vars` when `emit-p` is nil and operates on 58-bit word bitsets.
// local
func xaAirVP1BsStep(insts any, i int64, n int64, rstk any, defd any, poisoned any, ctx any, emitP any, blkName any, errs any, hs any) any {
	if (i >= n) {
		return []any{rstk, defd, poisoned, errs, hs}
	} else {
		inst := alVecRef(insts, i)
		op := xaAirInstOp(inst)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		args := xaAirInstArgs(inst)
		dsts := xaAirInstDsts(inst)
		pmap := alVecRef(ctx, 0)
		nw := alVecRef(ctx, 1)
		zbs := alVecRef(ctx, 2)
		fnMap := alVecRef(ctx, 5)
		privP := alVecRef(ctx, 6)
		blkidx := alVecRef(ctx, 4)
		pEmpty := xaAirVBsEmptyP(poisoned, nw)
		dEmpty := xaAirVBsEmptyP(defd, nw)
		ivars := func() any { if (alTruthy(emitP) && ((!alTruthy(pEmpty)) || (!alTruthy(dEmpty)))) { return xaAirVInstVars(inst) }; return nil }()
		e1 := func() any {
			if ((!alTruthy(emitP)) || alTruthy(pEmpty)) {
				return errs
			} else {
				return xaAirVP1BsChkVars(
					ivars,
					poisoned,
					pmap,
					nw,
					alVecRef(ctx, 8),
					blkName,
					xaAirInstSrc(inst),
					errs,
				)
			}
		}()
		spP := xaAirVIsSafepointP(inst, fnMap, privP)
		isCall := xaAirVAnyCallOpP(opstr)
		calleeKnown := alAnd(
			spP,
			func() any {
				return alAnd(
					isCall,
					func() any {
						return alAnd(
							(alEqual(opstr, "call") || alEqual(opstr, "call.u")),
							func() any {
								return func() any {
									cn := xaAirVCalleeName(args)
									return alAnd((!(cn == nil)), func() any { return xaSbHasP(cn, fnMap) })
								}()
							},
						)
					},
				)
			},
		)
		e2 := func() any {
			if (alTruthy(emitP) &&
				alTruthy(spP) &&
				alTruthy(isCall) &&
				(calleeKnown == nil) &&
				(!alTruthy(dEmpty))) {
				return xaAirVP1BsChkCall(
					ivars,
					defd,
					pmap,
					nw,
					opstr,
					alVecRef(ctx, 8),
					blkName,
					xaAirInstSrc(inst),
					e1,
				)
			} else {
				return e1
			}
		}()
		p1 := func() any { if (alTruthy(spP) && (!alTruthy(dEmpty))) { return xaAirVBsOr(poisoned, defd, nw) }; return poisoned }()
		p2 := func() any { if ((dsts == nil) || alTruthy(xaAirVBsEmptyP(p1, nw))) { return p1 }; return xaAirVP1BsDelDsts(dsts, p1, pmap, nw) }()
		d0 := func() any { if (dsts == nil) { return func() any { if alTruthy(spP) { return zbs }; return defd }() }; return xaAirVP1BsAddPtrs(dsts, func() any { if alTruthy(spP) { return zbs }; return defd }(), pmap, nw) }()
		d1 := func() any { if ((!alTruthy(dEmpty)) && alTruthy(xaAirVP1BsStoresPtrP(opstr, args, defd, pmap, nw))) { return xaAirVBsSet(d0, 0, nw) }; return d0 }()
		p3 := func() any {
			if ((!(dsts == nil)) &&
				(!alTruthy(pEmpty)) &&
				(alTruthy(xaAirVP1BsArgsAnyP(args, poisoned, pmap, nw)) ||
					(alTruthy(xaAirVPtrMemLoadOpP(opstr)) && alTruthy(xaAirVBsHasP(poisoned, 0, nw))))) {
				return xaAirVP1BsAddPtrs(dsts, p2, pmap, nw)
			} else {
				return p2
			}
		}()
		flags := xaAirVOpFlags(xaAirOpInfo(op))
		cf := xaAirVStackCatchFrame(rstk)
		isCe := ((!((flags & 128) == 0)) || alEqual(opstr, "h.catch.enter"))
		needHs := alOr(
			isCe,
			func() any {
				return alAnd(
					(!(cf == nil)),
					func() any {
						return alAnd((!(nth(1, cf) == nil)), func() any { return isCall })
					},
				)
			},
		)
		p3c := func() any { if (alTruthy(needHs) && (!(alTruthy(xaAirVBsEmptyP(d1, nw))))) { return xaAirVBsOr(p3, d1, nw) }; return p3 }()
		hs1 := func() any { if ((!(cf == nil)) && (!(nth(1, cf) == nil)) && alTruthy(isCall)) { return alCons([]any{[]any{[]any{nth(1, cf), nil, true}}, d1, p3c}, hs) }; return hs }()
		if alTruthy(isCe) {
			hes := xaAirVInstHandlerEdgesArgs(args, blkidx, nil)
			hid := func() any { if pairp(hes) { return alHead(alHead(hes)) }; return nil }()
			return xaAirVP1BsStep(
				insts,
				alWrap((i + 1)),
				n,
				alCons([]any{alSym("catch"), hid, 0, 0}, rstk),
				d1,
				p3,
				ctx,
				emitP,
				blkName,
				e2,
				alCons([]any{hes, d1, p3c}, hs1),
			)
		} else if ((!((flags & 256) == 0)) || alEqual(opstr, "h.catch.exit")) {
			nr := func() any { if (pairp(rstk) && pairp(alHead(rstk)) && alEq(alHead(alHead(rstk)), alSym("catch"))) { return alTail(rstk) }; return rstk }()
			return xaAirVP1BsStep(insts, alWrap((i + 1)), n, nr, d1, p3, ctx, emitP, blkName, e2, hs1)
		} else if ((!((flags & 32) == 0)) || alEqual(opstr, "h.arena.enter")) {
			return xaAirVP1BsStep(
				insts,
				alWrap((i + 1)),
				n,
				alCons(alSym("arena"), rstk),
				d1,
				p3,
				ctx,
				emitP,
				blkName,
				e2,
				hs1,
			)
		} else if ((!((flags & 64) == 0)) || alEqual(opstr, "h.arena.exit")) {
			nr := func() any { if (pairp(rstk) && alEq(alHead(rstk), alSym("arena"))) { return alTail(rstk) }; return rstk }()
			return xaAirVP1BsStep(insts, alWrap((i + 1)), n, nr, d1, p3, ctx, emitP, blkName, e2, hs1)
		} else {
			return xaAirVP1BsStep(insts, alWrap((i + 1)), n, rstk, d1, p3, ctx, emitP, blkName, e2, hs1)
		}
	}
}

// Propagates all queued `(edges dout pout)` groups into dense `!vec`/`!i64-vec` tables, then resumes `xa-air-v-p1-bs-df`.
// local
// !unique: din: !vec, pin: !vec, seen: !i64-vec, inWl: !i64-vec
func xaAirVP1BsProp(edges any, dout any, pout any, pending any, wl any, ctx any, din []any, pin []any, seen []int64, inWl []int64) any {
	if pairp(edges) {
		ed := alHead(edges)
		tb := alHead(ed)
		blocks := alVecRef(ctx, 3)
		pmap := alVecRef(ctx, 0)
		nw := alVecRef(ctx, 1)
		tparams := xaAirBlkParams(alVecRef(blocks, tb))
		ep := func() any {
			if (tparams == nil) {
				return alCons(dout, pout)
			} else {
				return xaAirVP1BsEdgeParams(
					nth(1, ed),
					tparams,
					dout,
					pout,
					xaAirVP1BsDelParams(tparams, dout, pmap, nw),
					xaAirVP1BsDelParams(tparams, pout, pmap, nw),
					pmap,
					nw,
				)
			}
		}()
		edD := alHead(ep)
		edP := alTail(ep)
		wasSeen := (!(alVecRef(seen, tb) == 0))
		oldD := alVecRef(din, tb)
		oldP := alVecRef(pin, tb)
		newD := func() any { if alTruthy(wasSeen) { return xaAirVBsOr(oldD, edD, nw) }; return edD }()
		newP := func() any { if alTruthy(wasSeen) { return xaAirVBsOr(oldP, edP, nw) }; return edP }()
		chg := alOr(
			(!alTruthy(wasSeen)),
			func() any {
				return func() any { if (nw == 1) { return ((!(oldD == newD)) || (!(oldP == newP))) }; return ((!(alEq(oldD, newD))) || (!(alEq(oldP, newP)))) }()
			},
		)
		pushP := alAnd(chg, func() any { return (alVecRef(inWl, tb) == 0) })
		return xaAirVP1BsProp(
			alTail(edges),
			dout,
			pout,
			pending,
			func() any { if alTruthy(pushP) { return alCons(tb, wl) }; return wl }(),
			ctx,
			func() any { if alTruthy(chg) { return vecSet(din, tb, newD) }; return din }(),
			func() any { if alTruthy(chg) { return vecSet(pin, tb, newP) }; return pin }(),
			func() any { if alTruthy(wasSeen) { return seen }; return i64VecSet(seen, tb, 1) }(),
			func() any { if alTruthy(pushP) { return i64VecSet(inWl, tb, 1) }; return inWl }(),
		)
	} else if pairp(pending) {
		hs := alHead(pending)
		raw := alHead(hs)
		hedges := func() any { if (pairp(raw) && pairp(alHead(raw)) && numberp(alHead(alHead(raw)))) { return raw }; return xaAirVInstHandlerEdgesArgs(raw, alVecRef(ctx, 4), nil) }()
		return xaAirVP1BsProp(hedges, nth(1, hs), nth(2, hs), alTail(pending), wl, ctx, din, pin, seen, inWl)
	} else {
		return xaAirVP1BsDf(wl, ctx, din, pin, seen, inWl)
	}
}

// Dense bitset forward fixpoint computing per-block Rule P1 live and poisoned `ptr` sets.
// local
// !unique: din: !vec, pin: !vec, seen: !i64-vec, inWl: !i64-vec
func xaAirVP1BsDf(wl any, ctx any, din []any, pin []any, seen []int64, inWl []int64) any {
	if (wl == nil) {
		return []any{din, pin, seen}
	} else {
		b := alHead(wl)
		blocks := alVecRef(ctx, 3)
		nw := alVecRef(ctx, 1)
		rh := xaSbGet(b, alVecRef(ctx, 7))
		rstk := func() any { if (rh == nil) { return nil }; return alTail(rh) }()
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		sres := xaAirVP1BsStep(
			insts,
			0,
			alLen(insts),
			rstk,
			alVecRef(din, b),
			alVecRef(pin, b),
			ctx,
			nil,
			nil,
			nil,
			nil,
		)
		orstk := alHead(sres)
		dout := nth(1, sres)
		pout := nth(2, sres)
		hs0 := nth(4, sres)
		term := xaAirBlkTerm(blk)
		cf := xaAirVStackCatchFrame(orstk)
		hs := func() any {
			if ((!(term == nil)) &&
				(!(cf == nil)) &&
				(!(nth(1, cf) == nil)) &&
				alEqual(func() any {
					to_2 := xaAirTermOp(term)
					if stringp(to_2) {
						return to_2
					} else {
						return alStr(to_2)
					}
				}(), "h.catch-ret")) {
				return alCons([]any{
					[]any{[]any{nth(1, cf), nil, true}},
					dout,
					func() any { if alTruthy(xaAirVBsEmptyP(dout, nw)) { return pout }; return xaAirVBsOr(pout, dout, nw) }(),
				}, hs0)
			} else {
				return hs0
			}
		}()
		tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), alVecRef(ctx, 4), nil) }()
		return xaAirVP1BsProp(tedges, dout, pout, hs, alTail(wl), ctx, din, pin, seen, i64VecSet(inWl, b, 0))
	}
}

// Emits final Rule P1 diagnostics over all blocks using the converged dense bitsets `din`, `pin`, and `seen`.
// local
func xaAirVP1BsEmit(blocks any, b int64, nb int64, rpoNum any, din any, pin any, seen any, ctx any, errs any) any {
	if (b >= nb) {
		return errs
	} else {
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		rh := xaSbGet(b, alVecRef(ctx, 7))
		rstk := func() any { if (rh == nil) { return nil }; return alTail(rh) }()
		zbs := alVecRef(ctx, 2)
		ok := alAnd(xaSbHasP(b, rpoNum), func() any { return (!(alVecRef(seen, b) == 0)) })
		sres := xaAirVP1BsStep(
			insts,
			0,
			alLen(insts),
			rstk,
			func() any { if alTruthy(ok) { return alVecRef(din, b) }; return zbs }(),
			func() any { if alTruthy(ok) { return alVecRef(pin, b) }; return zbs }(),
			ctx,
			true,
			bname,
			errs,
			nil,
		)
		dout := nth(1, sres)
		pout := nth(2, sres)
		e1 := nth(3, sres)
		term := xaAirBlkTerm(blk)
		if (term == nil) {
			return xaAirVP1BsEmit(blocks, alWrap((b + 1)), nb, rpoNum, din, pin, seen, ctx, e1)
		} else {
			pmap := alVecRef(ctx, 0)
			nw := alVecRef(ctx, 1)
			fnMap := alVecRef(ctx, 5)
			pEmpty := xaAirVBsEmptyP(pout, nw)
			dEmpty := xaAirVBsEmptyP(dout, nw)
			tvars := func() any { if (alTruthy(pEmpty) && alTruthy(dEmpty)) { return nil }; return xaAirVTermVars(term) }()
			e2 := func() any { if alTruthy(pEmpty) { return e1 }; return xaAirVP1BsChkVars(tvars, pout, pmap, nw, alVecRef(ctx, 8), bname, xaAirTermSrc(term), e1) }()
			to_2 := xaAirTermOp(term)
			tcOp := func() any { if stringp(to_2) { return to_2 }; return alStr(to_2) }()
			tcKnown := alAnd(
				(!alTruthy(dEmpty)),
				func() any {
					return alAnd(
						(alEqual(tcOp, "tailcall") || alEqual(tcOp, "tailcall.u")),
						func() any {
							return func() any {
								cn := xaAirVCalleeName(xaAirTermArgs(term))
								return alAnd((!(cn == nil)), func() any { return xaSbHasP(cn, fnMap) })
							}()
						},
					)
				},
			)
			e3 := func() any {
				if ((!alTruthy(dEmpty)) &&
					(tcKnown == nil) &&
					alTruthy(xaAirVTailcallSafepointP(term, fnMap, alVecRef(ctx, 6)))) {
					return xaAirVP1BsChkCall(tvars, dout, pmap, nw, tcOp, alVecRef(ctx, 8), bname, xaAirTermSrc(term), e2)
				} else {
					return e2
				}
			}()
			return xaAirVP1BsEmit(blocks, alWrap((b + 1)), nb, rpoNum, din, pin, seen, ctx, e3)
		}
	}
}

// Builds an `n`-element list repeating `v`, tail-recursively.
// local
func xaAirRepVal(n int64, v any, acc any) []any {
	if (n <= 0) {
		return acc
	} else {
		return xaAirRepVal(alWrap((n - 1)), v, alCons(v, acc))
	}
}

// Allocates a fresh unique `n`-element vector filled with `v` (Stage-0 safe alternative to `vec-make`).
// !unique: -> !vec
func xaAirMkVecFill(n int64, v any) []any {
	return alApply(vec, xaAirRepVal(n, v, nil))
}

