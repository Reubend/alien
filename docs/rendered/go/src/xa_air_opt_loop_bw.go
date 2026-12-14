// [Alien pure view (go) | 236 fns, 0 structs | 0 effectful]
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

// Function context #(blocks blkidx valtbl preds rpo idom nil rpo-num) in the layout of xa-air-opt-loop-fcx, so the
// loop pass's definition and immediate helpers apply to it.
func xaAirOptBwCx(fn any) any {
	blocks := xaAirFnBlocks(fn)
	blkidx := xaAirFnBlkidx(fn)
	pri := xaAirOptBlksPri(blocks, blkidx)
	return []any{
		blocks,
		blkidx,
		xaAirFnValtbl(fn),
		nth(0, pri),
		nth(1, pri),
		nth(2, pri),
		nil,
		xaAirOptBuildRpoNum(nth(1, pri), 0, map[any]any{}),
	}
}

// Block record of block id `b`.
func xaAirOptBwBlk(b int64, cx any) any {
	return alVecRef(alVecRef(cx, 0), b)
}

// Block id of the target of operand `r` when it is a `blk-ref`, else nil.
func xaAirOptBwRid(r any, cx any) any {
	if alTruthy(xaAirOptLoopRefP(r)) {
		return alGet(alVecRef(cx, 1), nth(1, r))
	} else {
		return nil
	}
}

// True when block id `b` carries the `cold` attribute.
func xaAirOptBwColdP(b any, cx any) any {
	return alAnd(
		numberp(b),
		func() any {
			return xaAirOptLicmTagP(xaAirBlkAttrs(xaAirOptBwBlk(b, cx)), "cold")
		},
	)
}

// `(root . k)` when |k| < 2^20, else nil.
func xaAirOptBwLk(root any, k any) any {
	if ((k < 1048576) && (k > -1048576)) {
		return alCons(root, k)
	} else {
		return nil
	}
}

// `(root . k)` of integer operand `a` read as `root + k` (wrapping) through `l.add`/`l.sub` of constants and the
// `l.val.bits` of a `tag0` `l.fix.word` (see the section notes), |k| < 2^20: root is an SSA name, `(bits x)` for the
// raw word of a non-pointer value x (one root however many `l.val.bits x` compute it), or nil for a constant.
func xaAirOptBwLin(a any, cx any, k any, d int64) any {
	c := xaAirOptLoopImm(a)
	if (!(c == nil)) {
		return xaAirOptBwLk(nil, (k + c))
	} else if (!alTruthy(xaAirOptLicmVarP(a))) {
		return nil
	} else if (d > 8) {
		return xaAirOptBwLk(nth(1, a), k)
	} else {
		op := xaAirOptLoopDefOp(a, cx)
		as := xaAirOptLoopDefArgs(a, cx)
		n := xaListLen(as)
		c1 := func() any { if (n == 2) { return xaAirOptLoopImm(nth(1, as)) }; return nil }()
		c0 := func() any { if (n == 2) { return xaAirOptLoopImm(nth(0, as)) }; return nil }()
		if (alEqual(op, "l.add") && numberp(c1) && alTruthy(xaAirOptLicmVarP(nth(0, as)))) {
			return xaAirOptBwLin(nth(0, as), cx, (k + c1), alWrap((d + 1)))
		} else if (alEqual(op, "l.add") && numberp(c0) && alTruthy(xaAirOptLicmVarP(nth(1, as)))) {
			return xaAirOptBwLin(nth(1, as), cx, (k + c0), alWrap((d + 1)))
		} else if (alEqual(op, "l.sub") && numberp(c1) && alTruthy(xaAirOptLicmVarP(nth(0, as)))) {
			return xaAirOptBwLin(nth(0, as), cx, (k - c1), alWrap((d + 1)))
		} else if (alEqual(op, "l.or") && numberp(c1) && alTruthy(xaAirOptOrDisjointP(nth(0, as), c1, cx))) {
			return xaAirOptBwLin(nth(0, as), cx, (k + c1), alWrap((d + 1)))
		} else if (alEqual(op, "l.or") && numberp(c0) && alTruthy(xaAirOptOrDisjointP(nth(1, as), c0, cx))) {
			return xaAirOptBwLin(nth(1, as), cx, (k + c0), alWrap((d + 1)))
		} else if (alEqual(op, "l.val.bits") && (n == 1) && alTruthy(xaAirOptBwTag0FwP(nth(0, as), cx))) {
			return xaAirOptBwLin(alHead(xaAirOptLoopDefArgs(nth(0, as), cx)), cx, k, alWrap((d + 1)))
		} else if (alEqual(op, "l.val.bits") &&
			(n == 1) &&
			alTruthy(xaAirOptLicmVarP(nth(0, as))) &&
			alTruthy(xaAirOptBwNonptrP(nth(1, nth(0, as)), cx))) {
			return xaAirOptBwLk([]any{alSym("bits"), nth(1, nth(0, as))}, k)
		} else {
			return xaAirOptBwLk(nth(1, a), k)
		}
	}
}

// True when operand `a` is defined by an `l.fix.word` with `(attr tag0 t)`, whose input has clear low three bits,
// so the word equals that input (without the attribute the backend emits `and -8`, which changes the low bits).
func xaAirOptBwTag0FwP(a any, cx any) any {
	ins := func() any { if alTruthy(xaAirOptLicmVarP(a)) { return xaAirOptLoopDef(nth(1, a), cx) }; return nil }()
	return alAnd(
		(!(ins == nil)),
		func() any {
			return alAnd(
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word"),
				func() any {
					return alAnd(
						(xaListLen(xaAirInstArgs(ins)) == 1),
						func() any {
							return xaAirOptTagsHasP(xaAirInstAttrs(ins), "tag0")
						},
					)
				},
			)
		},
	)
}

// True when `val` value `vn` is a proven non-pointer word (a fixnum or immediate fact, or an `l.fix.word` or integer
// or nil `h.const` definition): a moving GC changes a pointer's bits, so only such a value has one `(bits x)` root.
func xaAirOptBwNonptrP(vn any, cx any) any {
	ins := xaAirOptLoopDef(vn, cx)
	return alOr(
		xaAirOptLicmNonptrFactsP(xaAirOptLicmFactsOf(vn, alVecRef(cx, 2))),
		func() any {
			return alAnd(
				(!(ins == nil)),
				func() any {
					return xaAirOptLicmNonptrDefP(xaAirOptLicmOpstr(xaAirInstOp(ins)), xaAirInstArgs(ins))
				},
			)
		},
	)
}

// True when the facts of SSA value `vn` prove a packed vector, whose element count at +3 never changes, or a
// dominator of block `b` proves a packed or plain vector by a subtag test (xa-air-opt-bw-kind-dom-p). A `(kind vec)`
// fact alone does not do: it also holds for a raw struct (subtags 120 and 152), whose word at +3 is no length.
func xaAirOptBwVecP(vn any, b int64, cx any) any {
	return alOr(
		xaAirOptLicmPvecKindP(xaAirOptLicmFactsOf(vn, alVecRef(cx, 2))),
		func() any {
			return xaAirOptBwKindDomP(xaAirOptBwUnref(vn, cx, 0), b, cx, 64)
		},
	)
}

// Root of SSA name `vn` through `h.refine` copies.
func xaAirOptBwUnref(vn any, cx any, d int64) any {
	r := []any{alSym("var"), vn}
	if ((d < 8) &&
		alEqual(xaAirOptLoopDefOp(r, cx), "h.refine") &&
		alTruthy(xaAirOptLicmVarP(alHead(xaAirOptLoopDefArgs(r, cx))))) {
		return xaAirOptBwUnref(nth(1, alHead(xaAirOptLoopDefArgs(r, cx))), cx, alWrap((d + 1)))
	} else {
		return vn
	}
}

// True when operand `a` is the constant `k`.
func xaAirOptBwImmIsP(a any, k any) any {
	return alEqual(xaAirOptLoopImm(a), k)
}

// True when `b1` operand `c` tests that the value whose root is `vr` has a vector subtag:
// `(l.eq (l.and (l.load i64 V -5) 248) K)` (either operand order) with K one of 56 88 104 136 184 248.
func xaAirOptBwSubtagTestP(c any, vr any, cx any) any {
	as := func() any { if alEqual(xaAirOptLoopDefOp(c, cx), "l.eq") { return xaAirOptLoopDefArgs(c, cx) }; return nil }()
	k := func() any {
		if (!(xaListLen(as) == 2)) {
			return nil
		} else if numberp(xaAirOptLoopImm(nth(1, as))) {
			return xaAirOptLoopImm(nth(1, as))
		} else {
			return xaAirOptLoopImm(nth(0, as))
		}
	}()
	x := func() any { if numberp(xaAirOptLoopImm(nth(1, as))) { return nth(0, as) }; return nth(1, as) }()
	ms := func() any { if alEqual(xaAirOptLoopDefOp(x, cx), "l.and") { return xaAirOptLoopDefArgs(x, cx) }; return nil }()
	ld := func() any {
		if (!(xaListLen(ms) == 2)) {
			return nil
		} else if alTruthy(xaAirOptBwImmIsP(nth(1, ms), 248)) {
			return nth(0, ms)
		} else if alTruthy(xaAirOptBwImmIsP(nth(0, ms), 248)) {
			return nth(1, ms)
		} else {
			return nil
		}
	}()
	la := func() any { if alEqual(xaAirOptLoopDefOp(ld, cx), "l.load") { return xaAirOptLoopDefArgs(ld, cx) }; return nil }()
	return alAnd(
		xaAirOptLicmStrInP(alStr(k), []any{"56", "88", "104", "136", "184", "248"}),
		func() any {
			return alAnd(
				(xaListLen(la) == 3),
				func() any {
					return alAnd(
						pairp(nth(0, la)),
						func() any {
							return alAnd(
								alEqual(alStr(nth(1, nth(0, la))), "i64"),
								func() any {
									return alAnd(
										xaAirOptLicmVarP(nth(1, la)),
										func() any {
											return alAnd(
												xaAirOptBwImmIsP(nth(2, la), -5),
												func() any {
													return alEqual(xaAirOptBwUnref(nth(1, nth(1, la)), cx, 0), vr)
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

// True when a dominator of block `b` (up to `n` steps) ends in a `br` whose true arm is the next block down the
// dominator chain, entered from nowhere else, on a subtag test (xa-air-opt-bw-subtag-test-p) of the value rooted `vr`:
// a value's kind never changes, so it is then a vector at `b`.
func xaAirOptBwKindDomP(vr any, b int64, cx any, n int64) any {
	p := alGet(alVecRef(cx, 5), b)
	tm := func() any { if ((p == nil) || (p == b)) { return nil }; return xaAirBlkTerm(xaAirOptBwBlk(p, cx)) }()
	as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if ((tm == nil) || (n <= 0)) {
		return nil
	} else if (alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
		(xaListLen(as) == 3) &&
		alEqual(xaAirOptBwRid(nth(1, as), cx), b) &&
		(!(alEqual(xaAirOptBwRid(nth(2, as), cx), b))) &&
		alEqual(alGet(alVecRef(cx, 3), b), []any{p}) &&
		alTruthy(xaAirOptBwSubtagTestP(nth(0, as), vr, cx))) {
		return true
	} else {
		return xaAirOptBwKindDomP(vr, p, cx, alWrap((n - 1)))
	}
}

// True when operand `o` names the slow path of an inline packed-vector setter, `rt_fbip_<kind>_vec_set`, whose
// result is as long as its first argument (`<kind>-vec-set` keeps the length) or which does not return.
func xaAirOptBwLsetP(o any) any {
	return alAnd(
		pairp(o),
		func() any {
			return alAnd(
				alEq(alHead(o), alSym("imm-sym")),
				func() any {
					return xaAirOptLicmStrInP(
						alStr(nth(1, o)),
						[]any{
							"rt_fbip_f64_vec_set",
							"rt_fbip_i64_vec_set",
							"rt_fbip_i32_vec_set",
							"rt_fbip_f32_vec_set",
							"rt_fbip_u8_vec_set",
							"rt_fbip_u8_vec_set_u16",
							"rt_fbip_u8_vec_set_u32",
							"rt_fbip_u8_vec_set_u56",
						},
					)
				},
			)
		},
	)
}

// Length root of SSA name `vn`: the value whose element count it shares, through `h.refine` copies, setter slow
// paths (xa-air-opt-bw-lset-p) and block parameters whose incoming values all share one root; `vn` itself
// otherwise. A parameter met again while it is being resolved (`stk`) keeps its own name, so a loop-carried vector
// is its own root. The root of every value a parameter receives dominates each edge into it, so between the root's
// definition and any use of the parameter the root is never redefined without the parameter being set again.
func xaAirOptBwLroot(vn any, cx any, d int64, stk any) any {
	p := xaAirOptBwPeel(vn, cx, 0)
	if ((d > 6) || alTruthy(xaAirOptLicmStrInP(p, stk))) {
		return p
	} else if (xaAirOptLoopDefOp([]any{alSym("var"), p}, cx) == nil) {
		return xaAirOptBwPlroot(p, cx, d, stk)
	} else {
		return p
	}
}

// Name `vn` past `h.refine` copies and setter slow paths (the steps of xa-air-opt-bw-lroot through instructions).
func xaAirOptBwPeel(vn any, cx any, d int64) any {
	r := []any{alSym("var"), vn}
	op := func() any { if (d > 16) { return nil }; return xaAirOptLoopDefOp(r, cx) }()
	as := func() any { if (op == nil) { return nil }; return xaAirOptLoopDefArgs(r, cx) }()
	if (alEqual(op, "h.refine") && alTruthy(xaAirOptLicmVarP(alHead(as)))) {
		return xaAirOptBwPeel(nth(1, alHead(as)), cx, alWrap((d + 1)))
	} else if (alEqual(op, "call.rt") &&
		alTruthy(xaAirOptBwLsetP(alHead(as))) &&
		pairp(alTail(as)) &&
		alTruthy(xaAirOptLicmVarP(nth(1, as)))) {
		return xaAirOptBwPeel(nth(1, nth(1, as)), cx, alWrap((d + 1)))
	} else {
		return vn
	}
}

// Length root of block parameter `vn` (xa-air-opt-bw-lroot): the root all its incoming values share, else `vn`. A
// parameter of the entry block is its own root: the function's arguments reach it too, along no edge, and a self
// tail call can make the entry block a loop header whose only edges are back edges (functions with handler blocks,
// also entered along no edge, never reach this pass).
func xaAirOptBwPlroot(vn any, cx any, d int64, stk any) any {
	b := xaAirOptLoopDblk(vn, cx)
	blk := func() any { if (numberp(b) && (!(b == 0))) { return xaAirOptBwBlk(b, cx) }; return nil }()
	j := func() any { if (blk == nil) { return nil }; return xaAirOptBwPidx(xaAirBlkParams(blk), vn, 0) }()
	args := func() any { if (j == nil) { return nil }; return xaAirOptBwInArgs(alGet(alVecRef(cx, 3), b), xaAirBlkName(blk), j, cx, nil) }()
	ns := func() any { if (args == nil) { return nil }; return xaAirOptBwPeelAll(args, cx, nil) }()
	r := func() any { if (ns == nil) { return nil }; return xaAirOptBwLrootAll(ns, cx, alWrap((d + 1)), alCons(vn, stk), nil) }()
	if stringp(r) {
		return r
	} else {
		return vn
	}
}

// Distinct names (xa-air-opt-bw-peel) of the operands `as`, onto `acc`; nil when one is not an SSA name.
func xaAirOptBwPeelAll(as any, cx any, acc any) any {
	if (as == nil) {
		return acc
	} else if (!alTruthy(xaAirOptLicmVarP(alHead(as)))) {
		return nil
	} else {
		p := xaAirOptBwPeel(nth(1, alHead(as)), cx, 0)
		return xaAirOptBwPeelAll(
			alTail(as),
			cx,
			func() any { if alTruthy(xaAirOptLicmStrInP(p, acc)) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Index of parameter `vn` in the `(name type ...)` entries `ps`, counting from `j`, or nil.
func xaAirOptBwPidx(ps any, vn any, j int64) any {
	if (ps == nil) {
		return nil
	} else if alEqual(alHead(alHead(ps)), vn) {
		return j
	} else {
		return xaAirOptBwPidx(alTail(ps), vn, alWrap((j + 1)))
	}
}

// Operands the edges from the predecessor blocks `ps` into block `bn` pass at parameter `j`, onto `acc`; nil when
// a predecessor's terminator is not a `jump` or `br` or an edge passes no such operand.
func xaAirOptBwInArgs(ps any, bn any, j int64, cx any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		tm := xaAirBlkTerm(xaAirOptBwBlk(alHead(ps), cx))
		op := func() any { if (tm == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(tm)) }()
		xs := func() any { if (alEqual(op, "jump") || alEqual(op, "br")) { return xaAirOptBwEdgeArgs(xaAirTermArgs(tm), bn, j, nil) }; return nil }()
		if ((xs == nil) || alTruthy(xaAirOptBwAnyNilP(xs))) {
			return nil
		} else {
			return xaAirOptBwInArgs(alTail(ps), bn, j, cx, xaAppendFast(xs, acc))
		}
	}
}

// Operand `j` of every `blk-ref` operand of `os` targeting block `bn`, onto `acc` (nil for a missing operand).
func xaAirOptBwEdgeArgs(os any, bn any, j int64, acc any) any {
	if (!pairp(os)) {
		return acc
	} else if (alTruthy(xaAirOptLoopRefP(alHead(os))) && alEqual(nth(1, alHead(os)), bn)) {
		return xaAirOptBwEdgeArgs(
			alTail(os),
			bn,
			j,
			alCons(func() any { if (j < xaListLen(nth(2, alHead(os)))) { return nth(j, nth(2, alHead(os))) }; return nil }(), acc),
		)
	} else {
		return xaAirOptBwEdgeArgs(alTail(os), bn, j, acc)
	}
}

// True when some element of list `xs` is nil.
func xaAirOptBwAnyNilP(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(xs) == nil) {
		return true
	} else {
		return xaAirOptBwAnyNilP(alTail(xs))
	}
}

// Length root shared by every SSA name of `ns`, else nil.
func xaAirOptBwLrootAll(ns any, cx any, d int64, stk any, r any) any {
	if (ns == nil) {
		return r
	} else {
		x := xaAirOptBwLroot(alHead(ns), cx, d, stk)
		if ((r == nil) || alEqual(x, r)) {
			return xaAirOptBwLrootAll(alTail(ns), cx, d, stk, x)
		} else {
			return nil
		}
	}
}

// True when the facts of SSA value `vn` prove an immutable string, whose byte length at +6 never changes.
func xaAirOptBwStrP(vn any, cx any) any {
	return xaAirOptLicmStrKindP(xaAirOptLicmFactsOf(vn, alVecRef(cx, 2)))
}

// Length root (xa-air-opt-bw-lroot) of S when operand `n` is `(l.load (type i64) S (i 6))` and that root is a string
// proven by its facts (xa-air-opt-bw-str-p), so `n` is its byte length; else nil.
func xaAirOptBwStrCount(n any, cx any) any {
	as := xaAirOptLoopDefArgs(n, cx)
	vr := func() any {
		if (alEqual(xaAirOptLoopDefOp(n, cx), "l.load") &&
			(xaListLen(as) == 3) &&
			pairp(nth(0, as)) &&
			alEq(alHead(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(nth(1, nth(0, as))), "i64") &&
			alTruthy(xaAirOptLicmVarP(nth(1, as))) &&
			alEqual(xaAirOptLoopImm(nth(2, as)), 6)) {
			return xaAirOptBwLroot(nth(1, nth(1, as)), cx, 0, nil)
		} else {
			return nil
		}
	}()
	if (stringp(vr) && alTruthy(xaAirOptBwStrP(vr, cx))) {
		return vr
	} else {
		return nil
	}
}

// Length root (xa-air-opt-bw-lroot) of V when operand `n` is `(l.load (type i64) V (i 3))` and that root is a vector
// proven at block `b` (xa-air-opt-bw-vec-p), so `n` is its element count; else nil.
func xaAirOptBwCount(n any, b int64, cx any) any {
	as := xaAirOptLoopDefArgs(n, cx)
	vr := func() any {
		if (alEqual(xaAirOptLoopDefOp(n, cx), "l.load") &&
			(xaListLen(as) == 3) &&
			pairp(nth(0, as)) &&
			alEq(alHead(nth(0, as)), alSym("imm-type")) &&
			alEqual(alStr(nth(1, nth(0, as))), "i64") &&
			alTruthy(xaAirOptLicmVarP(nth(1, as))) &&
			alEqual(xaAirOptLoopImm(nth(2, as)), 3)) {
			return xaAirOptBwLroot(nth(1, nth(1, as)), cx, 0, nil)
		} else {
			return nil
		}
	}()
	if (stringp(vr) && alTruthy(xaAirOptBwVecP(vr, b, cx))) {
		return vr
	} else {
		return nil
	}
}

// `(V . lk)` of bound operand `n` of a check in block `b`: lk 'r/'rs for the raw length of a vector/string, 't/'ts for
// that count shifted left by 3 (the bound of a tagged index). Nil for any other bound.
func xaAirOptBwBound(n any, b int64, cx any) any {
	op := xaAirOptLoopDefOp(n, cx)
	as := xaAirOptLoopDefArgs(n, cx)
	if (alEqual(op, "l.shl") && (xaListLen(as) == 2) && alEqual(xaAirOptLoopImm(nth(1, as)), 3)) {
		v := xaAirOptBwCount(nth(0, as), b, cx)
		if (!(v == nil)) {
			return alCons(v, true)
		} else {
			sv := xaAirOptBwStrCount(nth(0, as), cx)
			if (sv == nil) {
				return nil
			} else {
				return alCons(sv, alSym("ts"))
			}
		}
	} else if (alEqual(op, "l.sub") && (xaListLen(as) == 2) && alTruthy(xaAirOptLicmVarP(nth(0, as)))) {
		k := xaAirOptLoopImm(nth(1, as))
		v := xaAirOptBwCount(nth(0, as), b, cx)
		if (numberp(k) &&
			(k >= 1) &&
			(k <= 15) &&
			(!(v == nil)) &&
			alTruthy(xaAirOptBwUleDomP(v, k, b, cx, 16))) {
			return alCons(v, k)
		} else {
			return nil
		}
	} else {
		v := xaAirOptBwCount(n, b, cx)
		if (!(v == nil)) {
			return alCons(v, alSym("r"))
		} else {
			sv := xaAirOptBwStrCount(n, cx)
			if (sv == nil) {
				return nil
			} else {
				return alCons(sv, alSym("rs"))
			}
		}
	}
}

// `(form root k)` of the index `a` of a check against a bound of shape `lk`: 't a tagged root + k (for 't/'ts bounds),
// 's an untagged `(l.sar root+k 3)` (including `(l.add (l.sar W 3) d)` -> `root + (k + 8*d)` for |d| <= 131071),
// 'p a raw root + k, 'c a constant k in [0, 2^31). Nil otherwise.
func xaAirOptBwForm(a any, lk any, cx any) any {
	l := xaAirOptBwLin(a, cx, 0, 0)
	if (l == nil) {
		return nil
	} else if (alEq(lk, true) || alEq(lk, alSym("ts"))) {
		if (alHead(l) == nil) {
			return nil
		} else {
			return []any{true, alHead(l), alTail(l)}
		}
	} else if (alHead(l) == nil) {
		if ((alTail(l) >= 0) && (alTail(l) < 2147483648)) {
			return []any{alSym("c"), nil, alTail(l)}
		} else {
			return nil
		}
	} else {
		r := []any{alSym("var"), alHead(l)}
		d := alTail(l)
		as := xaAirOptLoopDefArgs(r, cx)
		w := func() any {
			if (numberp(d) &&
				(d >= -131071) &&
				(d <= 131071) &&
				alEqual(xaAirOptLoopDefOp(r, cx), "l.sar") &&
				(xaListLen(as) == 2) &&
				alEqual(xaAirOptLoopImm(nth(1, as)), 3)) {
				return xaAirOptBwLin(nth(0, as), cx, alWrap((d * 8)), 0)
			} else {
				return nil
			}
		}()
		if ((!(w == nil)) && (!(alHead(w) == nil)) && (alTail(w) >= -1048576) && (alTail(w) <= 1048576)) {
			return []any{alSym("s"), alHead(w), alTail(w)}
		} else {
			return []any{alSym("p"), alHead(l), alTail(l)}
		}
	}
}

// Bounds-check site of block `b`: its `br` tests `(l.ult A L)` defined in `b`, with a cold false arm and a non-cold
// true arm, L a bound of xa-air-opt-bw-bound and A an index of xa-air-opt-bw-form. Returns
// (b cname t-ref f-ref V lk form root k lname) or nil.
func xaAirOptBwSite(b int64, cx any) any {
	tm := xaAirBlkTerm(xaAirOptBwBlk(b, cx))
	as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	ok := alAnd(
		(!(tm == nil)),
		func() any {
			return alAnd(
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"),
				func() any {
					return alAnd(
						(xaListLen(as) == 3),
						func() any {
							return alAnd(
								xaAirOptLicmVarP(nth(0, as)),
								func() any {
									return alAnd(
										numberp(xaAirOptBwRid(nth(1, as), cx)),
										func() any {
											return alAnd(
												xaAirOptBwColdP(xaAirOptBwRid(nth(2, as), cx), cx),
												func() any {
													return ((!(alTruthy(xaAirOptBwColdP(xaAirOptBwRid(nth(1, as), cx), cx)))) &&
														alEqual(xaAirOptLoopDblk(nth(1, nth(0, as)), cx), b) &&
														alEqual(xaAirOptLoopDefOp(nth(0, as), cx), "l.ult"))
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
	ca := func() any { if alTruthy(ok) { return xaAirOptLoopDefArgs(nth(0, as), cx) }; return nil }()
	bd := func() any { if ((xaListLen(ca) == 2) && alTruthy(xaAirOptLicmVarP(nth(1, ca)))) { return xaAirOptBwBound(nth(1, ca), b, cx) }; return nil }()
	fm := func() any { if (bd == nil) { return nil }; return xaAirOptBwForm(nth(0, ca), alTail(bd), cx) }()
	if (fm == nil) {
		return nil
	} else {
		return []any{
			b,
			nth(1, nth(0, as)),
			nth(1, as),
			nth(2, as),
			alHead(bd),
			alTail(bd),
			nth(0, fm),
			nth(1, fm),
			nth(2, fm),
			nth(1, nth(1, ca)),
		}
	}
}

// Group key of site `s`: the members of one group share the vector, the bound shape, the index form and the root.
// Every part is length-prefixed (xa-air-opt-bw-kpart), so distinct parts never spell one key whatever the names hold.
func xaAirOptBwKey(s any) any {
	return alCat(xaAirOptBwKpart(nth(4, s)), xaAirOptBwKpart(alStr(nth(5, s))), xaAirOptBwKpart(alStr(nth(6, s))), xaAirOptBwKroot(nth(7, s)))
}

// Sign key of site `s`: one per root over the byte offsets of a tagged root ('t, 's) or the element offsets of a raw
// root ('p); nil for a constant index, which needs no lower bound.
func xaAirOptBwSkey(s any) any {
	if (alEq(nth(6, s), true) || alEq(nth(6, s), alSym("s"))) {
		return alCat("B", xaAirOptBwKroot(nth(7, s)))
	} else if alEq(nth(6, s), alSym("p")) {
		return alCat("E", xaAirOptBwKroot(nth(7, s)))
	} else {
		return nil
	}
}

// String `x` as a key part: its length, a colon, then `x`, so a concatenation of parts parses back uniquely.
func xaAirOptBwKpart(x any) any {
	return alCat(alStr(alLen(x)), ":", x)
}

// Index root `r` as a key part: `C` for none (a constant index), `V` and the part of an SSA name, `B` and the part of
// the value of a `(bits x)` root.
func xaAirOptBwKroot(r any) any {
	if (r == nil) {
		return "C"
	} else if stringp(r) {
		return alCat("V", xaAirOptBwKpart(r))
	} else {
		return alCat("B", xaAirOptBwKpart(alStr(nth(1, r))))
	}
}

// True when every block of `ps` is one of the block ids `ok` or is cold.
func xaAirOptBwColdPredsP(ps any, ok any, cx any) any {
	if (ps == nil) {
		return true
	} else if (alTruthy(xaAirOptIntInListP(alHead(ps), ok)) || alTruthy(xaAirOptBwColdP(alHead(ps), cx))) {
		return xaAirOptBwColdPredsP(alTail(ps), ok, cx)
	} else {
		return nil
	}
}

// Target block id of block `b`'s terminator when it is a plain `jump`, else nil.
func xaAirOptBwJumpTo(b int64, cx any) any {
	tm := xaAirBlkTerm(xaAirOptBwBlk(b, cx))
	as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if ((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "jump") && (xaListLen(as) == 1)) {
		return xaAirOptBwRid(nth(0, as), cx)
	} else {
		return nil
	}
}

// True when block `b` carries no attribute.
func xaAirOptBwBareP(b int64, cx any) any {
	return (xaAirBlkAttrs(xaAirOptBwBlk(b, cx)) == nil)
}

// Join of the two non-cold arms `x`, `y` of the branch ending block `b`: a diamond whose arms, each entered only from
// `b`, jump to one block J, or a triangle whose arm entered only from `b` jumps to the other arm J. J is neither `b`
// nor `h`, has no attribute and no non-cold predecessor but the diamond's. Nil otherwise.
func xaAirOptBwJoin(b int64, x int64, y int64, h int64, cx any) any {
	jx := xaAirOptBwJumpTo(x, cx)
	jy := xaAirOptBwJumpTo(y, cx)
	sx := alAnd(
		alEqual(alGet(alVecRef(cx, 3), x), []any{b}),
		func() any {
			return xaAirOptBwBareP(x, cx)
		},
	)
	sy := alAnd(
		alEqual(alGet(alVecRef(cx, 3), y), []any{b}),
		func() any {
			return xaAirOptBwBareP(y, cx)
		},
	)
	jp := func() any {
		if (alTruthy(sx) && alTruthy(sy) && numberp(jx) && alEqual(jx, jy)) {
			return alCons(jx, []any{x, y})
		} else if (alTruthy(sx) && alEqual(jx, y)) {
			return alCons(y, []any{b, x})
		} else if (alTruthy(sy) && alEqual(jy, x)) {
			return alCons(x, []any{b, y})
		} else {
			return nil
		}
	}()
	if ((!(jp == nil)) &&
		(!(alHead(jp) == b)) &&
		(!(alHead(jp) == h)) &&
		alTruthy(xaAirOptBwBareP(alHead(jp), cx)) &&
		alTruthy(xaAirOptBwColdPredsP(alGet(alVecRef(cx, 3), alHead(jp)), alTail(jp), cx))) {
		return alHead(jp)
	} else {
		return nil
	}
}

// Next hot-spine block after block `b` (never the head `h`): its sole non-cold successor (a jump target, or the
// non-cold arm of a branch whose other arm is cold) when that block has no attributes and every other predecessor is
// cold, or the join of a two-armed diamond or triangle (xa-air-opt-bw-join). Nil otherwise.
func xaAirOptBwNext(b int64, h int64, cx any) any {
	tm := xaAirBlkTerm(xaAirOptBwBlk(b, cx))
	op := func() any { if (tm == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(tm)) }()
	as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	x := func() any { if (alEqual(op, "br") && (xaListLen(as) == 3)) { return xaAirOptBwRid(nth(1, as), cx) }; return nil }()
	y := func() any { if (alEqual(op, "br") && (xaListLen(as) == 3)) { return xaAirOptBwRid(nth(2, as), cx) }; return nil }()
	cx1 := xaAirOptBwColdP(x, cx)
	cy := xaAirOptBwColdP(y, cx)
	r := func() any {
		if (alEqual(op, "jump") && (xaListLen(as) == 1)) {
			return xaAirOptBwRid(nth(0, as), cx)
		} else if ((x == nil) || (y == nil) || (x == y)) {
			return nil
		} else if (alTruthy(cy) && (!alTruthy(cx1))) {
			return x
		} else if (alTruthy(cx1) && (!alTruthy(cy))) {
			return y
		} else {
			return nil
		}
	}()
	if (numberp(r) &&
		(!(r == b)) &&
		(!(r == h)) &&
		alTruthy(xaAirOptBwBareP(r, cx)) &&
		alTruthy(xaAirOptBwColdPredsP(alGet(alVecRef(cx, 3), r), []any{b}, cx))) {
		return r
	} else if ((r == nil) && numberp(x) && numberp(y) && (!(x == y)) && (!alTruthy(cx1)) && (!alTruthy(cy))) {
		return xaAirOptBwJoin(b, x, y, h, cx)
	} else {
		return nil
	}
}

// Blocks of the hot spine from block `b` below head `h`, in order, within `nlim` blocks and `ilim` instructions.
func xaAirOptBwSpine(b int64, h int64, cx any, nlim int64, ilim int64, acc any) any {
	nx := func() any { if ((nlim <= 1) || (ilim <= 0)) { return nil }; return xaAirOptBwNext(b, h, cx) }()
	if (nx == nil) {
		return reverse(alCons(b, acc))
	} else {
		return xaAirOptBwSpine(
			nx,
			h,
			cx,
			alWrap((nlim - 1)),
			alWrap((ilim - alLen(xaAirBlkInsts(xaAirOptBwBlk(nx, cx))))),
			alCons(b, acc),
		)
	}
}

// Sites of the spine blocks `bs`, in order.
func xaAirOptBwSites(bs any, cx any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		s := xaAirOptBwSite(alHead(bs), cx)
		return xaAirOptBwSites(
			alTail(bs),
			cx,
			func() any { if (s == nil) { return acc }; return alCons(s, acc) }(),
		)
	}
}

// True when SSA value `vn` is available at the end of block `h`: defined in a block that dominates `h`.
func xaAirOptBwAvailP(vn any, h int64, cx any) any {
	d := func() any { if stringp(vn) { return xaAirOptLoopDblk(vn, cx) }; return nil }()
	return alAnd(numberp(d), func() any { return xaAirVDomP(d, h, alVecRef(cx, 5)) })
}

// True when index root `r` (an SSA name or `(bits x)`) is available at the end of block `h`.
func xaAirOptBwRootAvailP(r any, h int64, cx any) any {
	return xaAirOptBwAvailP(func() any { if pairp(r) { return nth(1, r) }; return r }(), h, cx)
}

// True when a guard at the end of head block `h` can evaluate member site `s`: its root is available there (or it
// has none), and so is its bound, or else its vector/string, proven there too, whose count the guard then reads.
func xaAirOptBwEligP(s any, h int64, cx any) any {
	return alAnd(
		alOr((nth(7, s) == nil), func() any { return xaAirOptBwRootAvailP(nth(7, s), h, cx) }),
		func() any {
			return alAnd(
				alOr(
					(!(numberp(nth(5, s)))),
					func() any {
						return xaAirOptBwUleDomP(nth(4, s), nth(5, s), h, cx, 16)
					},
				),
				func() any {
					return alOr(
						xaAirOptBwAvailP(nth(9, s), h, cx),
						func() any {
							return alAnd(
								xaAirOptBwAvailP(nth(4, s), h, cx),
								func() any {
									return func() any { if (alEq(nth(5, s), alSym("rs")) || alEq(nth(5, s), alSym("ts"))) { return xaAirOptBwStrP(nth(4, s), cx) }; return xaAirOptBwVecP(nth(4, s), h, cx) }()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Groups of the eligible sites `ss` as `(key . members)` in first-seen key order, members in spine order.
func xaAirOptBwGroups(ss any, h int64, cx any, gm any, keys any) any {
	if (ss == nil) {
		return xaAirOptBwGroupList(reverse(keys), gm, nil)
	} else if (!((alHead(alHead(ss)) == h) || alTruthy(xaAirOptBwEligP(alHead(ss), h, cx)))) {
		return xaAirOptBwGroups(alTail(ss), h, cx, gm, keys)
	} else {
		k := xaAirOptBwKey(alHead(ss))
		old := alGet(gm, k)
		return xaAirOptBwGroups(
			alTail(ss),
			h,
			cx,
			alPut(gm, k, alCons(alHead(ss), func() any { if (old == nil) { return nil }; return old }())),
			func() any { if (old == nil) { return alCons(k, keys) }; return keys }(),
		)
	}
}

// `(key . members)` pairs of the grouped sites, members back in spine order.
func xaAirOptBwGroupList(keys any, gm any, acc any) any {
	if (keys == nil) {
		return reverse(acc)
	} else {
		return xaAirOptBwGroupList(
			alTail(keys),
			gm,
			alCons(alCons(alHead(keys), reverse(alGet(gm, alHead(keys)))), acc),
		)
	}
}

// Member of `ss` with the greatest offset (the first such), or `best`.
func xaAirOptBwTop(ss any, best any) any {
	if (ss == nil) {
		return best
	} else if ((best == nil) || (nth(8, alHead(ss)) > nth(8, best))) {
		return xaAirOptBwTop(alTail(ss), alHead(ss))
	} else {
		return xaAirOptBwTop(alTail(ss), best)
	}
}

// `(hi top-site)` conditions of the groups `gs`, skipping a group whose top member is the head check itself.
func xaAirOptBwHconds(gs any, hs any, acc any) any {
	if (gs == nil) {
		return acc
	} else {
		top := xaAirOptBwTop(alTail(alHead(gs)), nil)
		return xaAirOptBwHconds(
			alTail(gs),
			hs,
			func() any { if ((top == nil) || ((alHead(top) == alHead(hs)) && alEqual(nth(8, top), nth(8, hs)))) { return acc }; return alCons([]any{alSym("hi"), top}, acc) }(),
		)
	}
}

// Map sign key -> `(least-offset site . greatest offset)` over the members of groups `gs`, keys listed in `ord`.
func xaAirOptBwSmap(ss any, sm any, ord any) any {
	if (ss == nil) {
		return alCons(sm, ord)
	} else {
		s := alHead(ss)
		sk := xaAirOptBwSkey(s)
		old := func() any { if (sk == nil) { return nil }; return alGet(sm, sk) }()
		if (sk == nil) {
			return xaAirOptBwSmap(alTail(ss), sm, ord)
		} else if (old == nil) {
			return xaAirOptBwSmap(alTail(ss), alPut(sm, sk, alCons(s, nth(8, s))), alCons(sk, ord))
		} else {
			return xaAirOptBwSmap(
				alTail(ss),
				alPut(sm, sk, alCons(func() any { if (nth(8, s) < nth(8, alHead(old))) { return s }; return alHead(old) }(), func() any { if (nth(8, s) > alTail(old)) { return nth(8, s) }; return alTail(old) }())),
				ord,
			)
		}
	}
}

// Members of groups `gs`, concatenated.
func xaAirOptBwMembers(gs any, acc any) any {
	if (gs == nil) {
		return acc
	} else {
		return xaAirOptBwMembers(alTail(gs), xaAppendFast(alTail(alHead(gs)), acc))
	}
}

// `(sign site)` conditions for the sign keys `ks` of map `sm`, skipping a key the head check covers (same key, offset
// no greater than the least) or the root's range facts prove non-negative over the key's offsets.
func xaAirOptBwSconds(ks any, sm any, hs any, cx any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		e := alGet(sm, alHead(ks))
		s := alHead(e)
		hk := xaAirOptBwSkey(hs)
		cov := alOr(
			(alEqual(hk, alHead(ks)) && (nth(8, hs) <= nth(8, s))),
			func() any {
				return xaAirOptBwNonnegP(nth(7, s), nth(8, s), alTail(e), cx)
			},
		)
		return xaAirOptBwSconds(
			alTail(ks),
			sm,
			hs,
			cx,
			func() any { if alTruthy(cov) { return acc }; return alCons([]any{alSym("sign"), s}, acc) }(),
		)
	}
}

// Guard conditions of the groups `gs` under head site `hs`: one compare each on the hot path.
func xaAirOptBwConds(gs any, hs any, cx any) any {
	sm := xaAirOptBwSmap(xaAirOptBwMembers(gs, nil), map[any]any{}, nil)
	return reverse(xaAirOptBwSconds(reverse(alTail(sm)), alHead(sm), hs, cx, xaAirOptBwHconds(gs, hs, nil)))
}

// Hot-path compares saved by guarding the groups `gs`: their members, less the head check that stays, less the guard.
func xaAirOptBwGain(gs any, hs any, cx any) any {
	return ((xaListLen(xaAirOptBwMembers(gs, nil)) - 1) - xaListLen(xaAirOptBwConds(gs, hs, cx)))
}

// Groups to guard: the head group, then each later group in spine order that raises the gain without a sign test of
// another root (xa-air-opt-bw-foreign-sign-p).
func xaAirOptBwPick(gs any, inc any, hs any, cx any) any {
	if (gs == nil) {
		return reverse(inc)
	} else {
		with := xaAppendFast(inc, []any{alHead(gs)})
		return xaAirOptBwPick(
			alTail(gs),
			func() any {
				if ((xaAirOptBwGain(with, hs, cx) > xaAirOptBwGain(inc, hs, cx)) &&
					(!(alTruthy(xaAirOptBwForeignSignP(xaAirOptBwConds(with, hs, cx), xaAirOptBwSkey(hs)))))) {
					return with
				} else {
					return inc
				}
			}(),
			hs,
			cx,
		)
	}
}

// True when the conditions `cs` test the sign of a root other than the head's (sign key `hk`). Negative indices are
// legitimate (a typed read wraps them, and code reads lane -1 of an unused slot), so such a test can fail on the hot
// path every time, running the guard and then the whole original region; the head's own root reaches the region
// only after its check has proven it non-negative, so only offsets below the head's can fail there.
func xaAirOptBwForeignSignP(cs any, hk any) any {
	if (cs == nil) {
		return nil
	} else if (alEq(alHead(alHead(cs)), alSym("sign")) &&
		(!(alEqual(xaAirOptBwSkey(nth(1, alHead(cs))), hk)))) {
		return true
	} else {
		return xaAirOptBwForeignSignP(alTail(cs), hk)
	}
}

// `(lo . hi)` of a `(range LO HI)` fact in `fs`, or nil.
func xaAirOptBwRangeFact(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		(xaListLen(alHead(fs)) == 3) &&
		numberp(nth(1, alHead(fs))) &&
		numberp(nth(2, alHead(fs)))) {
		return alCons(nth(1, alHead(fs)), nth(2, alHead(fs)))
	} else {
		return xaAirOptBwRangeFact(alTail(fs))
	}
}

// `(lo . hi)` when both lie within +-2^62, else nil.
func xaAirOptBwRok(lo any, hi any) any {
	if (numberp(lo) &&
		numberp(hi) &&
		(lo <= hi) &&
		(lo >= -4611686018427387904) &&
		(hi <= 4611686018427387904)) {
		return alCons(lo, hi)
	} else {
		return nil
	}
}

// Exact interval `(lo . hi)` of integer operand `a`: constants; the `l.val.bits` of a fixnum with a `(range LO HI)`
// fact (eight times its range) or an `i64` with one; `l.add`, and `l.shl`/`l.mul`/`l.sar` of a non-negative interval
// by a small constant. Nil when unbounded or beyond +-2^62.
func xaAirOptBwRng(a any, cx any, d int64) any {
	c := xaAirOptLoopImm(a)
	if (!(c == nil)) {
		return xaAirOptBwRok(c, c)
	} else if ((!alTruthy(xaAirOptLicmVarP(a))) || (d > 6)) {
		return nil
	} else {
		op := xaAirOptLoopDefOp(a, cx)
		as := xaAirOptLoopDefArgs(a, cx)
		fs := xaAirOptLicmFactsOf(nth(1, a), alVecRef(cx, 2))
		if (alEqual(op, "l.val.bits") && (xaListLen(as) == 1) && alTruthy(xaAirOptLicmVarP(nth(0, as)))) {
			return xaAirOptBwBitsRng(nth(1, nth(0, as)), cx)
		} else if (!(xaAirOptBwRangeFact(fs) == nil)) {
			if alEqual(xaAirOptLicmTypeOf(nth(1, a), alVecRef(cx, 2)), "i64") {
				r := xaAirOptBwRangeFact(fs)
				return xaAirOptBwRok(alHead(r), alTail(r))
			} else {
				return nil
			}
		} else if (xaListLen(as) == 2) {
			return xaAirOptBwRng2(op, nth(0, as), nth(1, as), cx, d)
		} else {
			return nil
		}
	}
}

// Interval of the raw word of fixnum value `x`: eight times its `(range LO HI)` fact, or nil.
func xaAirOptBwBitsRng(x any, cx any) any {
	vf := xaAirOptLicmFactsOf(x, alVecRef(cx, 2))
	r := func() any { if alTruthy(xaAirOptLicmTagP(vf, "fix")) { return xaAirOptBwRangeFact(vf) }; return nil }()
	if (r == nil) {
		return nil
	} else {
		return xaAirOptBwRok((8 * alHead(r)), (8 * alTail(r)))
	}
}

// Binary step of xa-air-opt-bw-rng.
func xaAirOptBwRng2(op any, x any, y any, cx any, d int64) any {
	rx := xaAirOptBwRng(x, cx, alWrap((d + 1)))
	c := xaAirOptLoopImm(y)
	ry := func() any { if (rx == nil) { return nil }; return xaAirOptBwRng(y, cx, alWrap((d + 1))) }()
	if ((rx == nil) || (ry == nil)) {
		return nil
	} else if alEqual(op, "l.add") {
		return xaAirOptBwRok((alHead(rx) + alHead(ry)), (alTail(rx) + alTail(ry)))
	} else if ((c == nil) || (alHead(rx) < 0) || (c < 0)) {
		return nil
	} else if (alEqual(op, "l.shl") && (c <= 16)) {
		return xaAirOptBwRok((alHead(rx) * xaAirOptKbPow2(c)), (alTail(rx) * xaAirOptKbPow2(c)))
	} else if (alEqual(op, "l.mul") && (c < 1048576)) {
		return xaAirOptBwRok((alHead(rx) * c), (alTail(rx) * c))
	} else if (alEqual(op, "l.sar") && (c < 63)) {
		return xaAirOptBwRok(xaAirOptKbSar(alHead(rx), c), xaAirOptKbSar(alTail(rx), c))
	} else {
		return nil
	}
}

// True when the range facts prove `root + kmin >= 0` with `root + kmax` below 2^62, so no offset of the key wraps.
func xaAirOptBwNonnegP(root any, kmin any, kmax any, cx any) any {
	r := func() any {
		if stringp(root) {
			return xaAirOptBwRng([]any{alSym("var"), root}, cx, 0)
		} else if pairp(root) {
			return xaAirOptBwBitsRng(nth(1, root), cx)
		} else {
			return nil
		}
	}()
	return ((!(r == nil)) && ((alHead(r) + kmin) >= 0) && ((alTail(r) + kmax) < 4611686018427387904))
}

// Successor block ids of block `b`.
func xaAirOptBwSuccs(b int64, cx any) any {
	return xaAirOptBlkSuccs(xaAirOptBwBlk(b, cx), alVecRef(cx, 1))
}

// Blocks reached from work list `wl` without passing merge block `m`: `(rset . xset)`, rset holding the blocks with
// successors and xset the successor-free ones. Nil when the walk meets head `h` or exceeds 320 blocks.
func xaAirOptBwWalk(wl any, h int64, m int64, cx any, rset any, xset any, n int64) any {
	if (wl == nil) {
		return alCons(rset, xset)
	} else if (n > 320) {
		return nil
	} else if ((alHead(wl) == m) || alHas(rset, alHead(wl)) || alHas(xset, alHead(wl))) {
		return xaAirOptBwWalk(alTail(wl), h, m, cx, rset, xset, n)
	} else if (alHead(wl) == h) {
		return nil
	} else {
		ss := xaAirOptBwSuccs(alHead(wl), cx)
		if (ss == nil) {
			return xaAirOptBwWalk(alTail(wl), h, m, cx, rset, alPut(xset, alHead(wl), true), alWrap((n + 1)))
		} else {
			return xaAirOptBwWalk(
				xaAppendFast(ss, alTail(wl)),
				h,
				m,
				cx,
				alPut(rset, alHead(wl), true),
				xset,
				alWrap((n + 1)),
			)
		}
	}
}

// True when every block of `ps` is in `rset`.
func xaAirOptBwPredsInP(ps any, rset any) any {
	if (ps == nil) {
		return true
	} else if alHas(rset, alHead(ps)) {
		return xaAirOptBwPredsInP(alTail(ps), rset)
	} else {
		return nil
	}
}

// Splits the successor-free blocks `xs`: one that reads a value the region defines (`dm`) joins the region when only
// region blocks precede it, one that reads none stays a shared exit. `(rset . shared)`, or nil when a block that
// reads a region value has another predecessor.
func xaAirOptBwAbsorb(xs any, cx any, rset any, dm any, shared any) any {
	if (xs == nil) {
		return alCons(rset, shared)
	} else if (xaAirOptBwBlkUses(xaAirOptBwBlk(alHead(xs), cx), dm) == nil) {
		return xaAirOptBwAbsorb(alTail(xs), cx, rset, dm, alCons(alHead(xs), shared))
	} else if alTruthy(xaAirOptBwPredsInP(alGet(alVecRef(cx, 3), alHead(xs)), rset)) {
		return xaAirOptBwAbsorb(alTail(xs), cx, alPut(rset, alHead(xs), true), dm, shared)
	} else {
		return nil
	}
}

// True when instruction vector `insts` from `i` holds no catch, case or arena instruction.
func xaAirOptBwPlainInstsP(insts []any, i int64) any {
	if (i >= alLen(insts)) {
		return true
	} else {
		op := xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i)))
		if (alEqual(op, "h.case") ||
			alTruthy(stringEqAt(op, 0, "h.catch")) ||
			alTruthy(stringEqAt(op, 0, "h.arena"))) {
			return nil
		} else {
			return xaAirOptBwPlainInstsP(insts, alWrap((i + 1)))
		}
	}
}

// True when attribute list `as` holds only `cold`.
func xaAirOptBwColdOnlyP(as any) any {
	if (as == nil) {
		return true
	} else if alEqual(alStr(alHead(as)), "cold") {
		return xaAirOptBwColdOnlyP(alTail(as))
	} else {
		return nil
	}
}

// True when each region block of `bs` has no attribute but `cold`, does not end in a `switch` and holds no catch,
// case or arena instruction.
func xaAirOptBwRegionOkP(bs any, cx any) any {
	if (bs == nil) {
		return true
	} else {
		blk := xaAirOptBwBlk(alHead(bs), cx)
		tm := xaAirBlkTerm(blk)
		return alAnd(
			xaAirOptBwColdOnlyP(xaAirBlkAttrs(blk)),
			func() any {
				return alAnd(
					(!((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "switch"))),
					func() any {
						return alAnd(
							xaAirOptBwPlainInstsP(xaAirBlkInsts(blk), 0),
							func() any {
								return xaAirOptBwRegionOkP(alTail(bs), cx)
							},
						)
					},
				)
			},
		)
	}
}

// True when no block of `rset` dominates block `b` (walking its immediate dominators up to the entry).
func xaAirOptBwIdomsClearP(b int64, rset any, idom any, n int64) any {
	p := alGet(idom, b)
	if ((n <= 0) || (p == nil) || (p == b)) {
		return (n > 0)
	} else if alHas(rset, p) {
		return nil
	} else {
		return xaAirOptBwIdomsClearP(p, rset, idom, alWrap((n - 1)))
	}
}

// Blocks reachable from work list `wl` without entering head `h` or a block of `rset`, as `(seen . zset)` (maps to
// t), zset holding the region blocks the walk reached; nil when more than `n` would have to be visited.
func xaAirOptBwAfter(wl any, h int64, cx any, rset any, seen any, zset any, n int64) any {
	if (wl == nil) {
		return alCons(seen, zset)
	} else if (n <= 0) {
		return nil
	} else if ((alHead(wl) == h) || alHas(seen, alHead(wl)) || alHas(zset, alHead(wl))) {
		return xaAirOptBwAfter(alTail(wl), h, cx, rset, seen, zset, n)
	} else if alHas(rset, alHead(wl)) {
		return xaAirOptBwAfter(alTail(wl), h, cx, rset, seen, alPut(zset, alHead(wl), true), n)
	} else {
		return xaAirOptBwAfter(
			xaAppendFast(xaAirOptBwSuccs(alHead(wl), cx), alTail(wl)),
			h,
			cx,
			rset,
			alPut(seen, alHead(wl), true),
			zset,
			alWrap((n - 1)),
		)
	}
}

// Map of every SSA name the blocks `bs` define (parameters and instruction results) to t, built in-place via `!map`.
// !unique: acc: !map, -> !map
func xaAirOptBwDefs(bs any, cx any, acc map[any]any) map[any]any {
	if (bs == nil) {
		return acc
	} else {
		blk := xaAirOptBwBlk(alHead(bs), cx)
		return xaAirOptBwDefs(
			alTail(bs),
			cx,
			xaAirOptBwDefInsts(xaAirBlkInsts(blk), 0, xaAirOptBwPutNames(xaAirBlkParams(blk), acc)),
		)
	}
}

// `acc` with the names of the `(name type ...)` entries `ds` mapped to t.
// !unique: acc: !map, -> !map
func xaAirOptBwPutNames(ds any, acc map[any]any) map[any]any {
	if (ds == nil) {
		return acc
	} else {
		return xaAirOptBwPutNames(alTail(ds), alPut(acc, alHead(alHead(ds)), true))
	}
}

// `acc` with the destinations of instructions `insts` from `i` mapped to t.
// !unique: acc: !map, -> !map
func xaAirOptBwDefInsts(insts []any, i int64, acc map[any]any) map[any]any {
	if (i >= alLen(insts)) {
		return acc
	} else {
		return xaAirOptBwDefInsts(
			insts,
			alWrap((i + 1)),
			xaAirOptBwPutNames(xaAirInstDsts(alVecRef(insts, i)), acc),
		)
	}
}

// `acc` (a list) extended with the names of `dm` that operand `o` mentions, through block arguments, switch arms and
// `len-of` fact operands.
func xaAirOptBwOpUses(o any, dm any, acc any) any {
	if (!pairp(o)) {
		return acc
	} else if alEq(alHead(o), alSym("var")) {
		if alHas(dm, nth(1, o)) {
			return alCons(nth(1, o), acc)
		} else {
			return acc
		}
	} else if alEq(alHead(o), alSym("blk-ref")) {
		return xaAirOptBwOpsUses(nth(2, o), dm, acc)
	} else if alEq(alHead(o), alSym("sw-arm")) {
		return xaAirOptBwOpUses(nth(2, o), dm, acc)
	} else if alEq(alHead(o), alSym("imm-fact")) {
		return xaAirOptBwFactUses(alTail(o), dm, acc)
	} else {
		return acc
	}
}

// xa-air-opt-bw-op-uses over the operand list `os`.
func xaAirOptBwOpsUses(os any, dm any, acc any) any {
	if (!pairp(os)) {
		return acc
	} else {
		return xaAirOptBwOpsUses(alTail(os), dm, xaAirOptBwOpUses(alHead(os), dm, acc))
	}
}

// `acc` extended with the names of `dm` that `len-of` facts in `fs` mention.
func xaAirOptBwFactUses(fs any, dm any, acc any) any {
	if (!pairp(fs)) {
		return acc
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "len-of") &&
		pairp(alTail(alHead(fs))) &&
		alHas(dm, nth(1, alHead(fs)))) {
		return xaAirOptBwFactUses(alTail(fs), dm, alCons(nth(1, alHead(fs)), acc))
	} else {
		return xaAirOptBwFactUses(alTail(fs), dm, acc)
	}
}

// `acc` extended with the names of `dm` that instructions `insts` from `i` read (operands and `len-of` facts).
func xaAirOptBwInstsUses(insts []any, i int64, dm any, acc any) any {
	if (i >= alLen(insts)) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		return xaAirOptBwInstsUses(
			insts,
			alWrap((i + 1)),
			dm,
			xaAirOptBwFactUses(xaAirInstFacts(ins), dm, xaAirOptBwOpsUses(xaAirInstArgs(ins), dm, acc)),
		)
	}
}

// Names of `dm` that block `blk` reads: instruction operands, `len-of` facts of its parameters and instructions, and
// its terminator's operands.
func xaAirOptBwBlkUses(blk any, dm any) any {
	tm := xaAirBlkTerm(blk)
	return xaAirOptBwInstsUses(
		xaAirBlkInsts(blk),
		0,
		dm,
		xaAirOptBwParamUses(
			xaAirBlkParams(blk),
			dm,
			func() any { if (tm == nil) { return nil }; return xaAirOptBwOpsUses(xaAirTermArgs(tm), dm, nil) }(),
		),
	)
}

// `acc` extended with the names of `dm` that `len-of` facts of parameters `ps` mention.
func xaAirOptBwParamUses(ps any, dm any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaAirOptBwParamUses(alTail(ps), dm, xaAirOptBwFactUses(xaAirVParamFacts(alHead(ps)), dm, acc))
	}
}

// Live-out values of the region: the names of `dm` read by the blocks `bs` (outside `rset`), in first-seen order.
// Nil (failure) when a shared exit of `shared`, or a block merge block `m` does not dominate, reads one, or when a
// live-out is a raw `ptr`. Only blocks reachable from `m` without passing the head, and the shared exits, can read
// a region value (each read is dominated by its definition), so `bs` lists just those.
func xaAirOptBwLiveouts(bs any, cx any, rset any, shared any, m int64, dm any, seen any, acc any) any {
	if (bs == nil) {
		return alCons(true, reverse(acc))
	} else if alHas(rset, alHead(bs)) {
		return xaAirOptBwLiveouts(alTail(bs), cx, rset, shared, m, dm, seen, acc)
	} else {
		us := xaAirOptBwBlkUses(xaAirOptBwBlk(alHead(bs), cx), dm)
		if (us == nil) {
			return xaAirOptBwLiveouts(alTail(bs), cx, rset, shared, m, dm, seen, acc)
		} else if (alTruthy(xaAirOptIntInListP(alHead(bs), shared)) ||
			(!(alTruthy(xaAirVDomP(m, alHead(bs), alVecRef(cx, 5)))))) {
			return alCons(nil, nil)
		} else {
			r := xaAirOptBwAddNew(us, seen, acc, cx)
			if (r == nil) {
				return alCons(nil, nil)
			} else {
				return xaAirOptBwLiveouts(alTail(bs), cx, rset, shared, m, dm, alHead(r), alTail(r))
			}
		}
	}
}

// True when the live-outs `los` hold more than 6 `f64` values, or when they and the `f64` values live across the
// region (defined in head block `h` or a dominator of it and read in `af`, the merge block and what it reaches)
// number more than 10. Every such value stays live through both copies of the region, so where the vector registers
// are that crowded the register allocator spills on the hot path, costing more than the saved compares.
func xaAirOptBwF64CrowdedP(los any, af any, h int64, cx any) any {
	nf := xaAirOptBwNf64(los, cx, 0)
	return ((nf > 6) ||
		(alWrap((nf + alLen(xaAirOptBwF64In(mapKeys(af), xaAirOptBwDoms(h, cx, map[any]any{}), cx, map[any]any{})))) > 10))
}

// Map (to t) of block `b` and its dominators.
func xaAirOptBwDoms(b int64, cx any, acc any) any {
	p := alGet(alVecRef(cx, 5), b)
	if ((p == nil) || (p == b) || alHas(acc, p)) {
		return alPut(acc, b, true)
	} else {
		return xaAirOptBwDoms(p, cx, alPut(acc, b, true))
	}
}

// Map (to t) of the `f64` SSA names the blocks `bs` read that a block of `in` defines, added to `acc`.
func xaAirOptBwF64In(bs any, in any, cx any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		blk := xaAirOptBwBlk(alHead(bs), cx)
		tm := xaAirBlkTerm(blk)
		return xaAirOptBwF64In(
			alTail(bs),
			in,
			cx,
			xaAirOptBwF64Insts(
				xaAirBlkInsts(blk),
				0,
				in,
				cx,
				func() any { if (tm == nil) { return acc }; return xaAirOptBwF64Ops(xaAirTermArgs(tm), in, cx, acc) }(),
			),
		)
	}
}

// xa-air-opt-bw-f64-in over the operands of instructions `insts` from `i`.
func xaAirOptBwF64Insts(insts []any, i int64, in any, cx any, acc any) any {
	if (i >= alLen(insts)) {
		return acc
	} else {
		return xaAirOptBwF64Insts(
			insts,
			alWrap((i + 1)),
			in,
			cx,
			xaAirOptBwF64Ops(xaAirInstArgs(alVecRef(insts, i)), in, cx, acc),
		)
	}
}

// xa-air-opt-bw-f64-in over the operand list `os`, through block arguments and switch arms.
func xaAirOptBwF64Ops(os any, in any, cx any, acc any) any {
	if (!pairp(os)) {
		return acc
	} else {
		return xaAirOptBwF64Ops(alTail(os), in, cx, xaAirOptBwF64Op(alHead(os), in, cx, acc))
	}
}

// xa-air-opt-bw-f64-in of operand `o`.
func xaAirOptBwF64Op(o any, in any, cx any, acc any) any {
	if (!pairp(o)) {
		return acc
	} else if alEq(alHead(o), alSym("var")) {
		d := xaAirOptLoopDblk(nth(1, o), cx)
		if ((!(alHas(acc, nth(1, o)))) &&
			numberp(d) &&
			alHas(in, d) &&
			alEqual(alStr(xaAirOptLicmTypeOf(nth(1, o), alVecRef(cx, 2))), "f64")) {
			return alPut(acc, nth(1, o), true)
		} else {
			return acc
		}
	} else if alEq(alHead(o), alSym("blk-ref")) {
		return xaAirOptBwF64Ops(nth(2, o), in, cx, acc)
	} else if alEq(alHead(o), alSym("sw-arm")) {
		return xaAirOptBwF64Ops(alTail(alTail(o)), in, cx, acc)
	} else {
		return acc
	}
}

// Number of `f64` names in `los`.
func xaAirOptBwNf64(los any, cx any, acc int64) any {
	if (los == nil) {
		return acc
	} else if alEqual(alStr(xaAirOptLicmTypeOf(alHead(los), alVecRef(cx, 2))), "f64") {
		return xaAirOptBwNf64(alTail(los), cx, alWrap((acc + 1)))
	} else {
		return xaAirOptBwNf64(alTail(los), cx, acc)
	}
}

// `(seen . acc)` with the unseen names of `us` added to both, or nil when one is a raw `ptr`.
func xaAirOptBwAddNew(us any, seen any, acc any, cx any) any {
	if (us == nil) {
		return alCons(seen, acc)
	} else if alHas(seen, alHead(us)) {
		return xaAirOptBwAddNew(alTail(us), seen, acc, cx)
	} else if alEqual(alStr(xaAirOptLicmTypeOf(alHead(us), alVecRef(cx, 2))), "ptr") {
		return nil
	} else {
		return xaAirOptBwAddNew(alTail(us), alPut(seen, alHead(us), true), alCons(alHead(us), acc), cx)
	}
}

// Last site of `ss` whose group key is one of the guarded groups `gs`, or `best`.
func xaAirOptBwLast(ss any, gs any, best any) any {
	if (ss == nil) {
		return best
	} else if alTruthy(xaAirOptBwGkeyInP(xaAirOptBwKey(alHead(ss)), gs)) {
		return xaAirOptBwLast(alTail(ss), gs, alHead(ss))
	} else {
		return xaAirOptBwLast(alTail(ss), gs, best)
	}
}

// True when `k` keys one of the groups `gs`.
func xaAirOptBwGkeyInP(k any, gs any) any {
	if (gs == nil) {
		return nil
	} else if alEqual(alHead(alHead(gs)), k) {
		return true
	} else {
		return xaAirOptBwGkeyInP(k, alTail(gs))
	}
}

// Map of the member blocks of groups `gs` other than head `h` to t.
func xaAirOptBwMemSet(ss any, h int64, acc any) any {
	if (ss == nil) {
		return acc
	} else if (alHead(alHead(ss)) == h) {
		return xaAirOptBwMemSet(alTail(ss), h, acc)
	} else {
		return xaAirOptBwMemSet(alTail(ss), h, alPut(acc, alHead(alHead(ss)), true))
	}
}

// Versioning plan of head check block `h`: #(h head-site conds merge rset shared live-outs members recheck), or nil
// when no group selection saves a compare or no merge block among the first 4 spine blocks past the last member
// closes a valid region. `recheck` is nil, or `(region-block-names . region-defs)` for xa-air-opt-bw-zcheck-blks.
func xaAirOptBwPlan(h int64, cx any) any {
	bs := xaAirOptBwSpine(h, h, cx, 192, 1600, nil)
	ss := xaAirOptBwSites(bs, cx, nil)
	hs := alHead(ss)
	gs := func() any { if ((hs == nil) || (!(alHead(hs) == h)) || (alTail(ss) == nil)) { return nil }; return xaAirOptBwGroups(ss, h, cx, map[any]any{}, nil) }()
	h0 := func() any { if (gs == nil) { return nil }; return xaAirOptBwHeadGroup(gs, xaAirOptBwKey(hs)) }()
	inc := func() any { if (h0 == nil) { return nil }; return xaAirOptBwPick(xaAirOptBwOtherGroups(gs, alHead(h0), nil), []any{h0}, hs, cx) }()
	last := func() any { if ((inc == nil) || (xaAirOptBwGain(inc, hs, cx) < 1)) { return nil }; return xaAirOptBwLast(ss, inc, nil) }()
	after := func() any { if ((last == nil) || (alHead(last) == h)) { return nil }; return alTail(xaAirOptBwFrom(bs, alHead(last))) }()
	if ((last == nil) || (alHead(last) == h)) {
		return nil
	} else {
		return xaAirOptBwTryMs(
			func() any { if (after == nil) { return []any{xaAirOptBwRid(nth(2, last), cx)} }; return after }(),
			4,
			h,
			hs,
			inc,
			xaAirOptBwMembers(inc, nil),
			alWrap((24 + alWrap((24 * xaAirOptBwGain(inc, hs, cx))))),
			cx,
			nil,
		)
	}
}

// Suffix of list `bs` starting at element `b`.
func xaAirOptBwFrom(bs any, b int64) any {
	if (bs == nil) {
		return nil
	} else if (alHead(bs) == b) {
		return bs
	} else {
		return xaAirOptBwFrom(alTail(bs), b)
	}
}

// First valid region plan over the merge candidates `ms` (at most `n` of them) whose region holds at most `ilim`
// instructions (a budget the plan's gain scales, bounding the code each saved compare duplicates), preferring one
// that needs no recheck (xa-air-opt-bw-zcheck-blks) to `alt`, the first one that does.
func xaAirOptBwTryMs(ms any, n int64, h int64, hs any, inc any, mems any, ilim int64, cx any, alt any) any {
	if ((ms == nil) || (n <= 0) || (!numberp(alHead(ms)))) {
		return alt
	} else {
		pl := xaAirOptBwPlanRegion(h, hs, inc, alHead(ms), mems, ilim, cx)
		if (pl == nil) {
			return xaAirOptBwTryMs(alTail(ms), alWrap((n - 1)), h, hs, inc, mems, ilim, cx, alt)
		} else if (alVecRef(pl, 8) == nil) {
			return pl
		} else {
			return xaAirOptBwTryMs(
				alTail(ms),
				alWrap((n - 1)),
				h,
				hs,
				inc,
				mems,
				ilim,
				cx,
				func() any { if (alt == nil) { return pl }; return alt }(),
			)
		}
	}
}

// The group of `gs` keyed `k`, or nil.
func xaAirOptBwHeadGroup(gs any, k any) any {
	if (gs == nil) {
		return nil
	} else if alEqual(alHead(alHead(gs)), k) {
		return alHead(gs)
	} else {
		return xaAirOptBwHeadGroup(alTail(gs), k)
	}
}

// Groups of `gs` other than the one keyed `k`, in order.
func xaAirOptBwOtherGroups(gs any, k any, acc any) any {
	if (gs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(alHead(gs)), k) {
		return xaAirOptBwOtherGroups(alTail(gs), k, acc)
	} else {
		return xaAirOptBwOtherGroups(alTail(gs), k, alCons(alHead(gs), acc))
	}
}

// Region half of xa-air-opt-bw-plan for head `h`, head site `hs`, groups `inc` with members `mems` and merge block
// `m`: the region is everything reached from the head's true arm before `m`, at most `ilim` instructions. Only
// region blocks may precede `m`, and no region block may dominate `h`, so values the original copy reads from earlier
// region blocks are never taken from around a loop. The original copy may have other entries (a shared slow path
// from above the head); when one is reachable from `m` without passing `h`, the plan asks the rounds to recheck the
// versioned function (xa-air-opt-bw-zcheck-blks) before keeping it. At most 16 live-outs, and few `f64` ones where the
// vector registers are crowded (xa-air-opt-bw-f64-crowded-p).
func xaAirOptBwPlanRegion(h int64, hs any, inc any, m int64, mems any, ilim int64, cx any) any {
	w := xaAirOptBwWalk([]any{xaAirOptBwRid(nth(2, hs), cx)}, h, m, cx, map[any]any{}, map[any]any{}, 0)
	wk := func() any { if (w == nil) { return nil }; return mapKeys(alHead(w)) }()
	wOk := ((!(w == nil)) && (xaAirOptBwNinsts(wk, cx, 0) <= ilim))
	dm := func() any { if alTruthy(wOk) { return xaAirOptBwDefs(wk, cx, map[any]any{}) }; return nil }()
	ab := func() any { if alTruthy(wOk) { return xaAirOptBwAbsorb(mapKeys(alTail(w)), cx, alHead(w), dm, nil) }; return nil }()
	rset := func() any { if (ab == nil) { return nil }; return alHead(ab) }()
	sameRset := ((!(ab == nil)) && (alLen(rset) == alLen(alHead(w))))
	rl := func() any {
		if (ab == nil) {
			return nil
		} else if alTruthy(sameRset) {
			return wk
		} else {
			return mapKeys(rset)
		}
	}()
	ok := alAnd(
		(!(ab == nil)),
		func() any {
			return alAnd(
				xaAirOptBwPredsInP(alGet(alVecRef(cx, 3), m), rset),
				func() any {
					return alAnd(
						alOr(sameRset, func() any { return (xaAirOptBwNinsts(rl, cx, 0) <= ilim) }),
						func() any {
							return alAnd(
								xaAirOptBwMemsInP(mems, rset, h),
								func() any {
									return alAnd(
										xaAirOptBwRegionOkP(rl, cx),
										func() any {
											return xaAirOptBwIdomsClearP(h, rset, alVecRef(cx, 5), alLen(alVecRef(cx, 0)))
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
	af := func() any {
		if alTruthy(ok) {
			return xaAirOptBwAfter(
				xaAirOptBwSuccs(m, cx),
				h,
				cx,
				rset,
				alPut(map[any]any{}, m, true),
				map[any]any{},
				alLen(alVecRef(cx, 0)),
			)
		} else {
			return nil
		}
	}()
	dr := func() any {
		if (af == nil) {
			return nil
		} else if alTruthy(sameRset) {
			return dm
		} else {
			return xaAirOptBwDefs(rl, cx, map[any]any{})
		}
	}()
	lo := func() any {
		if (af == nil) {
			return nil
		} else {
			return xaAirOptBwLiveouts(
				xaAppendFast(alTail(ab), mapKeys(alHead(af))),
				cx,
				rset,
				alTail(ab),
				m,
				dr,
				map[any]any{},
				nil,
			)
		}
	}()
	if ((lo == nil) ||
		(!alTruthy(alHead(lo))) ||
		(xaListLen(alTail(lo)) > 16) ||
		alTruthy(xaAirOptBwF64CrowdedP(alTail(lo), alHead(af), h, cx))) {
		return nil
	} else {
		return []any{
			h,
			hs,
			xaAirOptBwConds(inc, hs, cx),
			m,
			rset,
			alTail(ab),
			alTail(lo),
			xaAirOptBwMemSet(mems, h, map[any]any{}),
			func() any { if (alLen(alTail(af)) == 0) { return nil }; return alCons(xaAirOptBwBlkNamesOf(rl, cx, nil), dr) }(),
		}
	}
}

// Names of the block ids `bs`.
func xaAirOptBwBlkNamesOf(bs any, cx any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaAirOptBwBlkNamesOf(alTail(bs), cx, alCons(xaAirBlkName(xaAirOptBwBlk(alHead(bs), cx)), acc))
	}
}

// True when, in the versioned function of context `cx`, every use in the original region blocks named `rns` of a
// value the region defines (map `dm`) is dominated by its definition. Plans whose merge block can reach region
// blocks again (a shared slow path entering the region from above the head, run on a later loop trip) need this:
// since no region block dominates the head, a definition that dominates a use here also ran after the last hot copy
// before it, so no original block reads a value that only the hot copy computed.
func xaAirOptBwZcheckBlks(rns any, dm any, cx any) any {
	if (rns == nil) {
		return true
	} else {
		b := alGet(alVecRef(cx, 1), alHead(rns))
		us := func() any { if numberp(b) { return xaAirOptBwBlkUses(xaAirOptBwBlk(b, cx), dm) }; return nil }()
		return alAnd(
			numberp(b),
			func() any {
				return alAnd(
					xaAirOptBwZusesOk(us, b, cx),
					func() any {
						return xaAirOptBwZcheckBlks(alTail(rns), dm, cx)
					},
				)
			},
		)
	}
}

// True when the definition of each SSA name of `us` dominates block `b`.
func xaAirOptBwZusesOk(us any, b int64, cx any) any {
	if (us == nil) {
		return true
	} else {
		d := xaAirOptLoopDblk(alHead(us), cx)
		return alAnd(
			numberp(d),
			func() any {
				return alAnd(
					xaAirVDomP(d, b, alVecRef(cx, 5)),
					func() any {
						return xaAirOptBwZusesOk(alTail(us), b, cx)
					},
				)
			},
		)
	}
}

// Total instruction count of the blocks `bs`.
func xaAirOptBwNinsts(bs any, cx any, acc int64) any {
	if (bs == nil) {
		return acc
	} else {
		return xaAirOptBwNinsts(
			alTail(bs),
			cx,
			alWrap((acc + alLen(xaAirBlkInsts(xaAirOptBwBlk(alHead(bs), cx))))),
		)
	}
}

// True when every member site of `ss` other than the head `h` lies in `rset`.
func xaAirOptBwMemsInP(ss any, rset any, h int64) any {
	if (ss == nil) {
		return true
	} else if ((alHead(alHead(ss)) == h) || alHas(rset, alHead(alHead(ss)))) {
		return xaAirOptBwMemsInP(alTail(ss), rset, h)
	} else {
		return nil
	}
}

// Next head check after the blocks of RPO list `rpo`: the first non-cold site block not listed in `failed` (block
// names) whose plan exists. Returns `(plan . failed)`, the failed set extended with every head tried in vain.
func xaAirOptBwFind(rpo any, cx any, failed any, budget int64) any {
	if ((rpo == nil) || (budget <= 0)) {
		return alCons(nil, failed)
	} else {
		b := alHead(rpo)
		nm := xaAirBlkName(xaAirOptBwBlk(b, cx))
		try := ((!(alHas(failed, nm))) &&
			(!(alTruthy(xaAirOptBwColdP(b, cx)))) &&
			(!(xaAirOptBwSite(b, cx) == nil)))
		pl := func() any { if alTruthy(try) { return xaAirOptBwPlan(b, cx) }; return nil }()
		if (!(pl == nil)) {
			return alCons(pl, failed)
		} else if alTruthy(try) {
			return xaAirOptBwFind(alTail(rpo), cx, alPut(failed, nm, true), alWrap((budget - 1)))
		} else {
			return xaAirOptBwFind(alTail(rpo), cx, failed, budget)
		}
	}
}

// True when no key in map `m` starts with `pfx` (O(|m|) unordered `map-fold`, zero `map-keys` sort).
func xaAirOptBwPfxFreeM(m any, pfx string) bool {
	return alMapFold(func(ok any, k any, _v any) any {
		if (alTruthy(ok) &&
			alTruthy(stringEqAt(func() any { if stringp(k) { return k }; return alStr(k) }(), 0, pfx))) {
			return nil
		} else {
			return ok
		}
	}, true, m)
}

// Prefix `bw<k>#` that starts no block name and no SSA name of the function, from `k` up. When `fresh` (the function
// held no name starting `bw` before round 0, so only the rounds' own `bw<j>#` names, j < k, can start so), `bw<k>#`
// itself without a scan.
func xaAirOptBwPickPfx(k int64, cx any, fresh any) any {
	pfx := alCat("bw", alStr(k), "#")
	if (alTruthy(fresh) ||
		(alTruthy(xaAirOptBwPfxFreeM(alVecRef(cx, 1), pfx)) &&
			alTruthy(xaAirOptBwPfxFreeM(alVecRef(cx, 2), pfx)))) {
		return pfx
	} else {
		return xaAirOptBwPickPfx(alWrap((k + 1)), cx, nil)
	}
}

// Operand `o` with SSA names renamed through `vren` (name -> operand) and block names through `bren` (name -> name),
// through block arguments, switch arms and `len-of` fact operands.
func xaAirOptBwRenOp(o any, vren any, bren any) any {
	if (!pairp(o)) {
		return o
	} else if alEq(alHead(o), alSym("var")) {
		h := alGet(vren, nth(1, o))
		if (h == nil) {
			return o
		} else {
			return h
		}
	} else if alEq(alHead(o), alSym("blk-ref")) {
		nb := alGet(bren, nth(1, o))
		return []any{
			alSym("blk-ref"),
			func() any { if (nb == nil) { return nth(1, o) }; return nb }(),
			xaAirOptBwRenOps(nth(2, o), vren, bren, nil),
		}
	} else if alEq(alHead(o), alSym("sw-arm")) {
		return alCons(alSym("sw-arm"), alCons(nth(1, o), xaAirOptBwRenOps(alTail(alTail(o)), vren, bren, nil)))
	} else if alEq(alHead(o), alSym("imm-fact")) {
		return alCons(alSym("imm-fact"), xaAirOptBwRenFacts(alTail(o), vren, nil))
	} else {
		return o
	}
}

// xa-air-opt-bw-ren-op over the operand list `os`.
func xaAirOptBwRenOps(os any, vren any, bren any, acc any) any {
	if (!pairp(os)) {
		return reverse(acc)
	} else {
		return xaAirOptBwRenOps(alTail(os), vren, bren, alCons(xaAirOptBwRenOp(alHead(os), vren, bren), acc))
	}
}

// Facts `fs` with the value named by each `len-of` fact renamed through `vren`.
func xaAirOptBwRenFacts(fs any, vren any, acc any) any {
	if (!pairp(fs)) {
		return reverse(acc)
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "len-of") &&
		pairp(alTail(alHead(fs))) &&
		alHas(vren, nth(1, alHead(fs)))) {
		return xaAirOptBwRenFacts(
			alTail(fs),
			vren,
			alCons([]any{alHead(alHead(fs)), nth(1, alGet(vren, nth(1, alHead(fs))))}, acc),
		)
	} else {
		return xaAirOptBwRenFacts(alTail(fs), vren, alCons(alHead(fs), acc))
	}
}

// `(name type ...)` entries `ds` renamed through `vren` (their facts too).
func xaAirOptBwRenDefs(ds any, vren any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		h := alGet(vren, alHead(d))
		nm := func() any { if (h == nil) { return alHead(d) }; return nth(1, h) }()
		return xaAirOptBwRenDefs(
			alTail(ds),
			vren,
			alCons(func() any { if pairp(alTail(alTail(d))) { return []any{nm, nth(1, d), xaAirOptBwRenFacts(nth(2, d), vren, nil)} }; return []any{nm, nth(1, d)} }(), acc),
		)
	}
}

// Instructions `insts` from `i` with destinations, operands and `len-of` facts renamed through `vren`/`bren`.
func xaAirOptBwRenInsts(insts []any, i int64, vren any, bren any, acc any) any {
	if (i >= alLen(insts)) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		return xaAirOptBwRenInsts(
			insts,
			alWrap((i + 1)),
			vren,
			bren,
			alCons(xaAirMkInst(
				xaAirOptBwRenDefs(xaAirInstDsts(ins), vren, nil),
				xaAirInstOp(ins),
				xaAirOptBwRenOps(xaAirInstArgs(ins), vren, bren, nil),
				xaAirOptBwRenFacts(xaAirInstFacts(ins), vren, nil),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// Terminator operands `as` renamed through `vren`/`bren`, each edge to merge block `mname` given the extra arguments
// `extra` after its own.
func xaAirOptBwRenTargs(as any, vren any, bren any, mname any, extra any, acc any) any {
	if (!pairp(as)) {
		return reverse(acc)
	} else if (alTruthy(xaAirOptLoopRefP(alHead(as))) && alEqual(nth(1, alHead(as)), mname)) {
		return xaAirOptBwRenTargs(
			alTail(as),
			vren,
			bren,
			mname,
			extra,
			alCons([]any{
				alSym("blk-ref"),
				mname,
				xaAppendFast(xaAirOptBwRenOps(nth(2, alHead(as)), vren, bren, nil), extra),
			}, acc),
		)
	} else {
		return xaAirOptBwRenTargs(
			alTail(as),
			vren,
			bren,
			mname,
			extra,
			alCons(xaAirOptBwRenOp(alHead(as), vren, bren), acc),
		)
	}
}

// Terminator `tm` renamed through xa-air-opt-bw-ren-targs.
func xaAirOptBwRenTerm(tm any, vren any, bren any, mname any, extra any) any {
	if (tm == nil) {
		return nil
	} else {
		return xaAirMkTerm(
			xaAirTermOp(tm),
			xaAirOptBwRenTargs(xaAirTermArgs(tm), vren, bren, mname, extra, nil),
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
	}
}

// `(insts . operand)` of the word `root + k` (the root itself when k is 0) emitted as `gname` (a `(bits x)` root as
// `gname`b first), insts reversed onto `acc`.
func xaAirOptBwGAdd(root any, k any, gname any, acc any) any {
	acc1 := func() any {
		if pairp(root) {
			return alCons(xaAirMkInst(
				[]any{[]any{alCat(gname, "b"), "i64"}},
				"l.val.bits",
				[]any{[]any{alSym("var"), nth(1, root)}},
				nil,
				nil,
				nil,
			), acc)
		} else {
			return acc
		}
	}()
	r := func() any { if pairp(root) { return []any{alSym("var"), alCat(gname, "b")} }; return []any{alSym("var"), root} }()
	if alEqual(k, 0) {
		return alCons(acc1, r)
	} else {
		return alCons(alCons(xaAirMkInst(
			[]any{[]any{gname, "i64"}},
			"l.add",
			[]any{r, []any{alSym("imm-i"), k}},
			nil,
			nil,
			nil,
		), acc1), []any{alSym("var"), gname})
	}
}

// `(insts . operand)` of site `s`'s bound at head `h`: its own bound when available there, else the count word of its
// vector (+3) or string (+6) (shifted left by 3 for a 't/'ts bound) emitted as `gname` and `gname`s.
func xaAirOptBwGBound(s any, h int64, cx any, gname any, acc any) any {
	if alTruthy(xaAirOptBwAvailP(nth(9, s), h, cx)) {
		return alCons(acc, []any{alSym("var"), nth(9, s)})
	} else {
		lk := nth(5, s)
		off := func() any { if (alEq(lk, alSym("rs")) || alEq(lk, alSym("ts"))) { return 6 }; return 3 }()
		ld := xaAirMkInst(
			[]any{[]any{gname, "i64"}},
			"l.load",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				[]any{alSym("var"), nth(4, s)},
				[]any{alSym("imm-i"), off},
			},
			nil,
			nil,
			nil,
		)
		op2 := func() any { if (alEq(lk, true) || alEq(lk, alSym("ts"))) { return "l.shl" }; return func() any { if numberp(lk) { return "l.sub" }; return nil }() }()
		if (op2 == nil) {
			return alCons(alCons(ld, acc), []any{alSym("var"), gname})
		} else {
			return alCons(alCons(xaAirMkInst(
				[]any{[]any{alCat(gname, "s"), "i64"}},
				op2,
				[]any{
					[]any{alSym("var"), gname},
					[]any{alSym("imm-i"), func() any { if numberp(lk) { return lk }; return 3 }()},
				},
				nil,
				nil,
				nil,
			), alCons(ld, acc)), []any{alSym("var"), alCat(gname, "s")})
		}
	}
}

// Instructions of guard condition `cd` at head `h` with fresh names `gp`<...>, ending in the `b1` named `gp`c:
// `(hi s)` is `A(kmax) <u L` of site s, `(sign s)` is `root + kmin >= 0`.
func xaAirOptBwGInsts(cd any, h int64, cx any, gp any) any {
	s := nth(1, cd)
	form := nth(6, s)
	cn := alCat(gp, "c")
	ix := func() any {
		if alEq(form, alSym("c")) {
			return alCons(nil, []any{alSym("imm-i"), nth(8, s)})
		} else if alEq(alHead(cd), alSym("sign")) {
			return xaAirOptBwGAdd(nth(7, s), nth(8, s), alCat(gp, "a"), nil)
		} else if alEq(form, alSym("s")) {
			a := xaAirOptBwGAdd(nth(7, s), nth(8, s), alCat(gp, "a"), nil)
			return alCons(alCons(xaAirMkInst(
				[]any{[]any{alCat(gp, "x"), "i64"}},
				"l.sar",
				[]any{alTail(a), []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			), alHead(a)), []any{alSym("var"), alCat(gp, "x")})
		} else {
			return xaAirOptBwGAdd(nth(7, s), nth(8, s), alCat(gp, "a"), nil)
		}
	}()
	if alEq(alHead(cd), alSym("sign")) {
		return reverse(
			alCons(xaAirMkInst(
				[]any{[]any{cn, "b1"}},
				"l.ge",
				[]any{alTail(ix), []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			), alHead(ix)),
		)
	} else {
		bd := xaAirOptBwGBound(s, h, cx, alCat(gp, "n"), alHead(ix))
		return reverse(alCons(xaAirMkInst([]any{[]any{cn, "b1"}}, "l.ult", []any{alTail(ix), alTail(bd)}, nil, nil, nil), alHead(bd)))
	}
}

// Guard blocks `gpfx`<i> for conditions `cds` (numbered from `i`): each tests one condition and falls back to the
// head's original true arm `tref`; the last enters the hot copy through `hot`. Returns the blocks in order.
func xaAirOptBwGBlocks(cds any, i int64, h int64, cx any, gpfx any, tref any, hot any, acc any) any {
	if (cds == nil) {
		return reverse(acc)
	} else {
		gp := alCat(gpfx, alStr(i))
		next := func() any { if (alTail(cds) == nil) { return hot }; return []any{alSym("blk-ref"), alCat(gpfx, alStr(alWrap((i + 1)))), nil} }()
		blk := xaAirMkBlk(
			-1,
			gp,
			nil,
			xaAirListToVec(xaAirOptBwGInsts(alHead(cds), h, cx, gp)),
			xaAirMkTerm("br", []any{[]any{alSym("var"), alCat(gp, "c")}, next, tref}, nil, nil),
			nil,
		)
		return xaAirOptBwGBlocks(alTail(cds), alWrap((i + 1)), h, cx, gpfx, tref, hot, alCons(blk, acc))
	}
}

// Hot copy of region block `blk`: names renamed through `vren`/`bren`, a member's check (`mem-p`) folded to a jump to
// its true arm, edges to merge block `mname` extended with `extra` (the copies of the live-out values).
func xaAirOptBwCloneBlk(blk any, memP any, vren any, bren any, mname any, extra any) any {
	tm := xaAirBlkTerm(blk)
	ntm := func() any {
		if alTruthy(memP) {
			return xaAirMkTerm(
				"jump",
				xaAirOptBwRenTargs([]any{nth(1, xaAirTermArgs(tm))}, vren, bren, mname, extra, nil),
				xaAirTermSrc(tm),
				nil,
			)
		} else {
			return xaAirOptBwRenTerm(tm, vren, bren, mname, extra)
		}
	}()
	return xaAirMkBlk(
		-1,
		alGet(bren, xaAirBlkName(blk)),
		xaAirOptBwRenDefs(xaAirBlkParams(blk), vren, nil),
		xaAirOptBwRenInsts(xaAirBlkInsts(blk), 0, vren, bren, nil),
		ntm,
		xaAirBlkAttrs(blk),
	)
}

// Original region block `blk`, now the cold fallback: edges to merge block `mname` pass the live-out values `extra`.
func xaAirOptBwColdBlk(blk any, mname any, extra any) any {
	as := xaAirBlkAttrs(blk)
	return xaAirMkBlk(
		-1,
		xaAirBlkName(blk),
		xaAirBlkParams(blk),
		xaAirBlkInsts(blk),
		xaAirOptBwRenTerm(xaAirBlkTerm(blk), map[any]any{}, map[any]any{}, mname, extra),
		func() any { if alTruthy(xaAirOptLicmTagP(as, "cold")) { return as }; return alCons("cold", as) }(),
	)
}

// Block `blk` outside the region with live-out reads renamed through `mren` (unchanged when `mren` is empty).
func xaAirOptBwOutBlk(blk any, mren any) any {
	if (alLen(mren) == 0) {
		return blk
	} else {
		return xaAirMkBlk(
			-1,
			xaAirBlkName(blk),
			xaAirOptBwRenDefs(xaAirBlkParams(blk), mren, nil),
			xaAirOptBwRenInsts(xaAirBlkInsts(blk), 0, mren, map[any]any{}, nil),
			xaAirOptBwRenTerm(xaAirBlkTerm(blk), mren, map[any]any{}, "", nil),
			xaAirBlkAttrs(blk),
		)
	}
}

// Rename maps `(vren . bren)` sending each name defined in, and each block of, the region blocks `bs` to its `cp`
// prefixed copy.
func xaAirOptBwRenMaps(bs any, cx any, cp any, vren any, bren any) any {
	if (bs == nil) {
		return alCons(vren, bren)
	} else {
		blk := xaAirOptBwBlk(alHead(bs), cx)
		dm := xaAirOptBwDefs([]any{alHead(bs)}, cx, map[any]any{})
		return xaAirOptBwRenMaps(
			alTail(bs),
			cx,
			cp,
			xaAirOptBwPfxVars(mapKeys(dm), cp, vren),
			alPut(bren, xaAirBlkName(blk), alCat(cp, xaAirBlkName(blk))),
		)
	}
}

// `vren` with each name of `ns` sent to `(var cp<name>)`.
func xaAirOptBwPfxVars(ns any, cp any, vren any) any {
	if (ns == nil) {
		return vren
	} else {
		return xaAirOptBwPfxVars(
			alTail(ns),
			cp,
			alPut(vren, alHead(ns), []any{alSym("var"), alCat(cp, alHead(ns))}),
		)
	}
}

// Facts `fs` of a live-out minus the allocation-site facts (`young`, `unique`, `noescape`) a merged parameter cannot
// keep and the `len-of` facts naming a value of `dm` (the region's definitions) that `mren` does not rename.
func xaAirOptBwMergeFacts(fs any, mren any, dm any, acc any) any {
	if (!pairp(fs)) {
		return reverse(acc)
	} else if alTruthy(func() any {
		k := alStr(func() any { if pairp(alHead(fs)) { return alHead(alHead(fs)) }; return alHead(fs) }())
		return (alEqual(k, "young") ||
			alEqual(k, "unique") ||
			alEqual(k, "noescape") ||
			(alEqual(k, "len-of") &&
				pairp(alHead(fs)) &&
				pairp(alTail(alHead(fs))) &&
				alHas(dm, nth(1, alHead(fs))) &&
				(!(alHas(mren, nth(1, alHead(fs)))))))
	}()) {
		return xaAirOptBwMergeFacts(alTail(fs), mren, dm, acc)
	} else {
		return xaAirOptBwMergeFacts(alTail(fs), mren, dm, alCons(alHead(fs), acc))
	}
}

// Merge parameters `(mp<v> type facts)` for the live-out values `los`. A `len-of` fact naming a value the region
// defines (`dm`) that is no live-out is dropped: that value does not dominate the merge block, and a live-out it names
// is renamed to its own merge parameter.
func xaAirOptBwMergeParams(los any, mp any, cx any, mren any, dm any, acc any) any {
	if (los == nil) {
		return reverse(acc)
	} else {
		vn := alHead(los)
		return xaAirOptBwMergeParams(
			alTail(los),
			mp,
			cx,
			mren,
			dm,
			alCons([]any{
				alCat(mp, vn),
				xaAirOptLicmTypeOf(vn, alVecRef(cx, 2)),
				xaAirOptBwRenFacts(
					xaAirOptBwMergeFacts(xaAirOptLicmFactsOf(vn, alVecRef(cx, 2)), mren, dm, nil),
					mren,
					nil,
				),
			}, acc),
		)
	}
}

// Operands `(var x)` for each name of `ns` renamed through `ren` (identity when absent).
func xaAirOptBwVarOps(ns any, ren any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptBwVarOps(
			alTail(ns),
			ren,
			alCons(func() any {
				h := alGet(ren, alHead(ns))
				if (h == nil) {
					return []any{alSym("var"), alHead(ns)}
				} else {
					return h
				}
			}(), acc),
		)
	}
}

// Region blocks the hot copy reaches from work list `wl` (a map `acc` of block ids): every successor in `rset`, but only
// the true arm of a member check (`mems`), whose other arm the copy folds away.
func xaAirOptBwHotSet(wl any, rset any, mems any, cx any, acc any) any {
	if (wl == nil) {
		return acc
	} else if (alHas(acc, alHead(wl)) || (!(alHas(rset, alHead(wl))))) {
		return xaAirOptBwHotSet(alTail(wl), rset, mems, cx, acc)
	} else if alHas(mems, alHead(wl)) {
		tm := xaAirBlkTerm(xaAirOptBwBlk(alHead(wl), cx))
		return xaAirOptBwHotSet(
			alCons(xaAirOptBwRid(nth(1, xaAirTermArgs(tm)), cx), alTail(wl)),
			rset,
			mems,
			cx,
			alPut(acc, alHead(wl), true),
		)
	} else {
		return xaAirOptBwHotSet(
			xaAppendFast(xaAirOptBwSuccs(alHead(wl), cx), alTail(wl)),
			rset,
			mems,
			cx,
			alPut(acc, alHead(wl), true),
		)
	}
}

// Hot copies of the region blocks of `blocks` from block `b` on, in order, members (`mems`) folded.
func xaAirOptBwClones(blocks []any, b int64, rset any, mems any, vren any, bren any, mname any, extra any, acc any) any {
	if (b >= alLen(blocks)) {
		return reverse(acc)
	} else {
		return xaAirOptBwClones(
			blocks,
			alWrap((b + 1)),
			rset,
			mems,
			vren,
			bren,
			mname,
			extra,
			func() any { if alHas(rset, b) { return alCons(xaAirOptBwCloneBlk(alVecRef(blocks, b), alHas(mems, b), vren, bren, mname, extra), acc) }; return acc }(),
		)
	}
}

// `acc` with the elements of `xs` consed on in order, so that the final reverse keeps their order.
func xaAirOptBwRevOnto(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirOptBwRevOnto(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Blocks of the versioned function from block `b` on: head `h` with terminator `hterm` followed by the guard blocks
// and the hot copy (`after`), merge block `m` with the new parameters `mps`, every other block with its live-out reads
// renamed through `mren`, and last the region blocks as cold fallbacks (`colds`, reversed), out of the hot code's way.
func xaAirOptBwAssemble(blocks []any, b int64, h int64, hterm any, after any, rset any, m int64, mps any, mname any, extra any, mren any, acc any, colds any) any {
	if (b >= alLen(blocks)) {
		return xaAirOptBwRevOnto(acc, reverse(colds))
	} else {
		blk := alVecRef(blocks, b)
		if alHas(rset, b) {
			return xaAirOptBwAssemble(
				blocks,
				alWrap((b + 1)),
				h,
				hterm,
				after,
				rset,
				m,
				mps,
				mname,
				extra,
				mren,
				acc,
				alCons(xaAirOptBwColdBlk(blk, mname, extra), colds),
			)
		} else {
			return xaAirOptBwAssemble(
				blocks,
				alWrap((b + 1)),
				h,
				hterm,
				after,
				rset,
				m,
				mps,
				mname,
				extra,
				mren,
				func() any {
					if (b == h) {
						return xaAirOptBwRevOnto(
							after,
							alCons(xaAirMkBlk(
								-1,
								xaAirBlkName(blk),
								xaAirBlkParams(blk),
								xaAirBlkInsts(blk),
								hterm,
								xaAirBlkAttrs(blk),
							), acc),
						)
					} else if (b == m) {
						ob := xaAirOptBwOutBlk(blk, mren)
						return alCons(xaAirMkBlk(
							-1,
							xaAirBlkName(ob),
							xaAppendFast(xaAirBlkParams(ob), mps),
							xaAirBlkInsts(ob),
							xaAirBlkTerm(ob),
							xaAirBlkAttrs(ob),
						), acc)
					} else {
						return alCons(xaAirOptBwOutBlk(blk, mren), acc)
					}
				}(),
				colds,
			)
		}
	}
}

// Names of the blocks `bs`.
func xaAirOptBwBlkNames(bs any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaAirOptBwBlkNames(alTail(bs), alCons(xaAirBlkName(alHead(bs)), acc))
	}
}

// Applies plan `pl` (xa-air-opt-bw-plan) of round `k` to `fn` with context `cx` (`fresh` as in
// xa-air-opt-bw-pick-pfx). Returns `(new-fn . names)`, names being the head and guard blocks, which later rounds must
// not take as heads again.
func xaAirOptBwApply(fn any, cx any, pl any, k int64, fresh any) any {
	h := alVecRef(pl, 0)
	hs := alVecRef(pl, 1)
	m := alVecRef(pl, 3)
	rset := alVecRef(pl, 4)
	los := alVecRef(pl, 6)
	blocks := alVecRef(cx, 0)
	pfx := xaAirOptBwPickPfx(k, cx, fresh)
	rm := xaAirOptBwRenMaps(mapKeys(rset), cx, alCat(pfx, "c"), map[any]any{}, map[any]any{})
	mren := xaAirOptBwPfxVars(los, alCat(pfx, "m"), map[any]any{})
	mname := xaAirBlkName(alVecRef(blocks, m))
	hotRef := alHead(xaAirOptBwRenTargs([]any{nth(2, hs)}, alHead(rm), alTail(rm), "", nil, nil))
	gbs := xaAirOptBwGBlocks(alVecRef(pl, 2), 1, h, cx, alCat(pfx, "g"), nth(2, hs), hotRef, nil)
	htm := xaAirBlkTerm(alVecRef(blocks, h))
	hterm := xaAirMkTerm(
		"br",
		[]any{
			[]any{alSym("var"), nth(1, hs)},
			func() any { if (gbs == nil) { return hotRef }; return []any{alSym("blk-ref"), alCat(pfx, "g1"), nil} }(),
			nth(3, hs),
		},
		xaAirTermSrc(htm),
		xaAirTermAttrs(htm),
	)
	hot := xaAirOptBwClones(
		blocks,
		0,
		xaAirOptBwHotSet([]any{xaAirOptBwRid(nth(2, hs), cx)}, rset, alVecRef(pl, 7), cx, map[any]any{}),
		alVecRef(pl, 7),
		alHead(rm),
		alTail(rm),
		mname,
		xaAirOptBwVarOps(los, alHead(rm), nil),
		nil,
	)
	all := xaAirOptBwAssemble(
		blocks,
		0,
		h,
		hterm,
		xaAppendFast(gbs, hot),
		rset,
		m,
		xaAirOptBwMergeParams(los, alCat(pfx, "m"), cx, mren, alHead(rm), nil),
		mname,
		xaAirOptBwVarOps(los, map[any]any{}, nil),
		mren,
		nil,
		nil,
	)
	return alCons(xaAirOptRebuildFn(fn, xaAirListToVec(all)), alCons(xaAirBlkName(alVecRef(blocks, h)), xaAirOptBwBlkNames(gbs, nil)))
}

// `m` with each string of `xs` mapped to t.
func xaAirOptBwPutStrs(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xaAirOptBwPutStrs(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Rounds of xa-air-opt-bw-fn from round `n` while the block count stays within `cap`: each versions the region of the
// first head in RPO (skipping the blocks named in `failed`) whose plan saves a compare. `fresh` is nil in round 0 and
// computed there (xa-air-opt-bw-pick-pfx); `cx0` is the context of `fn` when a recheck already computed it, else nil.
func xaAirOptBwRounds(fn any, n int64, cap_2 int64, failed any, fresh any, cx0 any) any {
	if ((n >= 24) || (alLen(xaAirFnBlocks(fn)) > cap_2)) {
		return fn
	} else {
		cx := func() any { if (cx0 == nil) { return xaAirOptBwCx(fn) }; return cx0 }()
		fr := xaAirOptBwFind(alVecRef(cx, 4), cx, failed, 256)
		fr0 := func() any {
			if ((alHead(fr) == nil) || (n > 0)) {
				return fresh
			} else {
				return alAnd(
					xaAirOptBwPfxFreeM(alVecRef(cx, 1), "bw"),
					func() any {
						return xaAirOptBwPfxFreeM(alVecRef(cx, 2), "bw")
					},
				)
			}
		}()
		if (alHead(fr) == nil) {
			return fn
		} else {
			pl := alHead(fr)
			ar := xaAirOptBwApply(fn, cx, pl, n, fr0)
			zc := alVecRef(pl, 8)
			cx2 := func() any { if (zc == nil) { return nil }; return xaAirOptBwCx(alHead(ar)) }()
			if ((zc == nil) || alTruthy(xaAirOptBwZcheckBlks(alHead(zc), alTail(zc), cx2))) {
				return xaAirOptBwRounds(
					alHead(ar),
					alWrap((n + 1)),
					cap_2,
					xaAirOptBwPutStrs(alTail(ar), alTail(fr)),
					fr0,
					cx2,
				)
			} else {
				return xaAirOptBwRounds(
					fn,
					alWrap((n + 1)),
					cap_2,
					alPut(alTail(fr), xaAirBlkName(xaAirOptBwBlk(alVecRef(pl, 0), cx)), true),
					fr0,
					cx,
				)
			}
		}
	}
}

// Cleanup of a versioned function: xa-air-opt-l-fn-core without its known-bits, dominator-propagation and guard
// positioning passes, which already ran on the code the copies came from. Strength reduction, jump threading,
// block-parameter elimination with jump merging, GVN, diamond fusion, pruning, DCE and allocation coalescing merge
// each hot copy's straight-line blocks and share the guard's index words with it.
func xaAirOptBwTidy(fn any) any {
	blocks0 := xaAirFnBlocks(fn)
	valtbl0 := xaAirFnValtbl(fn)
	blkidx0 := xaAirFnBlkidx(fn)
	sr := xaAirOptLSrWithRpoOpt(blocks0, valtbl0, blkidx0, nil)
	hc := nth(3, sr)
	tr := xaAirOptLJumpThreadCoreOpt(nth(0, sr), hc)
	sc := xaAirOptLSimpCfgCore(
		alHead(tr),
		blocks0,
		blkidx0,
		valtbl0,
		func() any { if (alTruthy(alTail(tr)) || alTruthy(hc)) { return nil }; return nth(2, sr) }(),
		hc,
		hc,
	)
	gv := xaAirOptGvnJt(nth(0, sc), nth(1, sc), nth(3, sc), nil, valtbl0, nil, hc)
	tr1 := func() any { if alTruthy(nth(2, gv)) { return xaAirOptLJumpThreadCoreOpt(alHead(gv), hc) }; return alCons(alHead(gv), nil) }()
	fd := xaAirOptLFuseDiamondsCore(alHead(tr1), nth(1, sc), nil, hc)
	pr := xaAirOptPruneUnreachableWithRpo(
		alHead(fd),
		nth(1, sc),
		func() any { if (alTruthy(alTail(tr1)) || alTruthy(alTail(fd))) { return nil }; return nth(3, gv) }(),
	)
	dr := xaAirOptDceAfterPrune(pr, hc)
	cr := xaAirOptLCoalesceBlks(alHead(dr), 0, alLen(alHead(dr)), nil, nil)
	return xaAirOptRebuildFnBi(fn, alHead(cr), nth(1, pr))
}

// True when instructions `insts` below index `i` define `cn` by an `l.ult`.
func xaAirOptBwUltDefP(insts []any, i int64, cn any) any {
	ds := func() any { if (i < 0) { return nil }; return xaAirInstDsts(alVecRef(insts, i)) }()
	if (i < 0) {
		return nil
	} else if (pairp(ds) && alEqual(alHead(alHead(ds)), cn)) {
		return alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i))), "l.ult")
	} else {
		return xaAirOptBwUltDefP(insts, alWrap((i - 1)), cn)
	}
}

// True when at least `k` blocks of `blocks` from `b` on end in a `br` on an `l.ult` of their own, the shape of every
// bounds check: a cheap filter before the pass computes any CFG facts.
func xaAirOptBwHasChecksP(blocks []any, b int64, k int64) any {
	if (k <= 0) {
		return true
	} else if (b >= alLen(blocks)) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		hit := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"),
					func() any {
						return alAnd(
							pairp(as),
							func() any {
								return alAnd(
									xaAirOptLicmVarP(alHead(as)),
									func() any {
										return xaAirOptBwUltDefP(
											xaAirBlkInsts(blk),
											alWrap((alLen(xaAirBlkInsts(blk)) - 1)),
											nth(1, alHead(as)),
										)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirOptBwHasChecksP(
			blocks,
			alWrap((b + 1)),
			func() any { if alTruthy(hit) { return alWrap((k - 1)) }; return k }(),
		)
	}
}

// Straight-line bounds-check window coalescing of one `loop-opt` AIR-L function (see the section notes). A function
// with exception handlers, under 3 or over 3000 blocks, or fewer than two bounds-check shaped branches is returned
// unchanged, a versioned one after xa-air-opt-bw-tidy.
func xaAirOptBwFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 3) ||
		(nb > 3000) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		(!(alTruthy(xaAirOptBwHasChecksP(blocks, 0, 2)))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		r := xaAirOptBwRounds(fn, 0, alWrap((alWrap((nb * 4)) + 256)), map[any]any{}, nil, nil)
		if alEq(r, fn) {
			return fn
		} else {
			return xaAirOptBwTidy(r)
		}
	}
}

// Rebase arm `name` of a tagged f64 read at index word `w` against count `n`, entering `ld` (or the shared trap).
func xaAirOptBwStRb(name any, w any, ld any) any {
	return alCat("    (block ", name, " () (attrs cold)\n", "      (= (", name, "r i64) (l.sar ", w, " (i 3)))\n      (= (", name, "s i64) (l.add ", name, "r n))\n", "      (= (", name, "k b1) (l.ult ", name, "s n))\n      (= (", name, "o i64) (l.shl ", name, "s (i 3)))\n", "      (br ", name, "k (", ld, " ", name, "o) oob))\n")
}

// Read of lane word `w` of `v` in block `blk`: its check `cname`, then the load block `ld` (parameter `p`) holding `x`.
func xaAirOptBwStRd(blk any, w any, cname any, ld any, p any, x any, body any) any {
	return alCat("      (= (", cname, " b1) (l.ult ", w, " l))\n      (br ", cname, " (", ld, " ", w, ") ", blk, "rb))\n", xaAirOptBwStRb(alCat(blk, "rb"), w, ld), "    (block ", ld, " ((", p, " i64))\n      (= (", x, " f64) (l.loadx (type f64) v ", p, " (i 1) (i 11)))\n", body)
}

// Header and entry block of window fixture `name`: f64 vector `v`, fixnum base `b`, its word `w`, the count `n` and
// the tagged bound `l`.
func xaAirOptBwStHd(name any) any {
	return alCat("  (func ", name, " ((v val ((kind f64-vec))) (b val (fix))) -> (f64)\n", "    (attrs (effects read trap noreturn) loop-opt)\n", "    (block entry ((v val ((kind f64-vec))) (b val (fix)))\n", "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n", "      (= (l i64) (l.shl n (i 3)))\n")
}

// Window fixtures: `bw_xyz` reads lanes b, b+1, b+2 (versioned: two hot checks), `bw_two` lanes b, b+1 (kept: no
// compare to save), `bw_desc` lanes b+2, b+1, b (versioned with a sign test), and `bw_join` lanes b, b+1, b+2 whose
// middle read has a slow arm joining after the window, so the merge point must move past that join.
func xaAirOptBwStSrc() any {
	tl := "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n"
	return alCat(xaAirOptBwStHd("bw_xyz"), xaAirOptBwStRd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n"), xaAirOptBwStRd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (w2 i64) (l.add w (i 16)))\n"), xaAirOptBwStRd(
		"ld1",
		"w2",
		"c2",
		"ld2",
		"p2",
		"x2",
		"      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n",
	), tl, xaAirOptBwStHd("bw_two"), xaAirOptBwStRd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n"), xaAirOptBwStRd(
		"ld0",
		"w1",
		"c1",
		"ld1",
		"p1",
		"x1",
		"      (= (t1 f64) (l.fadd x0 x1))\n      (ret t1))\n",
	), tl, xaAirOptBwStHd("bw_desc"), "      (= (w2 i64) (l.add w (i 16)))\n", xaAirOptBwStRd("entry", "w2", "c2", "ld2", "p2", "x2", "      (= (w1 i64) (l.add w (i 8)))\n"), xaAirOptBwStRd("ld2", "w1", "c1", "ld1", "p1", "x1", ""), xaAirOptBwStRd(
		"ld1",
		"w",
		"c0",
		"ld0",
		"p0",
		"x0",
		"      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n",
	), tl, xaAirOptBwStHd("bw_join"), xaAirOptBwStRd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n"), "      (= (c1 b1) (l.ult w1 l))\n      (br c1 (ld1 w1) sl1))\n", "    (block sl1 () (attrs cold)\n      (= (z f64) (l.bitcast (type f64) (i 0)))\n      (jump jn z))\n", "    (block ld1 ((p1 i64))\n      (= (x1 f64) (l.loadx (type f64) v p1 (i 1) (i 11)))\n      (= (w2 i64) (l.add w (i 16)))\n", xaAirOptBwStRd(
		"ld1",
		"w2",
		"c2",
		"ld2",
		"p2",
		"x2",
		"      (= (t0 f64) (l.fadd x1 x2))\n      (jump jn t0))\n",
	), "    (block jn ((y f64))\n      (= (t1 f64) (l.fadd x0 y))\n      (ret t1))\n", tl)
}

// Soundness fixtures, three-lane windows: `bw_rv` over a value with only a `(kind vec)` fact (a raw struct has no
// length at +3), `bw_ft` whose first word is the `l.val.bits` of an `l.fix.word` without `tag0` (`and -8`, so not
// the raw word `r` the other lanes add to) and `bw_ft0` the same with `tag0`, and `bw_pb` taking the bits of a value
// that may be a pointer through two `l.val.bits` (a moving GC may change them in between, so no shared root).
func xaAirOptBwStSrc2() any {
	tl := "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n"
	nl := "      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n"
	return alCat(xaAirOptBwStFhd("bw_rv", "(v val ((kind vec))) (b val (fix))"), "      (= (w i64) (l.val.bits b))\n", nl, xaAirOptBwStLanes("w", "w"), tl, xaAirOptBwStFhd("bw_ft", "(v val ((kind f64-vec))) (r i64)"), "      (= (f val) (l.fix.word r))\n      (= (u i64) (l.val.bits f))\n", nl, xaAirOptBwStLanes("u", "r"), tl, xaAirOptBwStFhd("bw_ft0", "(v val ((kind f64-vec))) (r i64)"), "      (= (f val) (l.fix.word r) (attr tag0 t))\n      (= (u i64) (l.val.bits f))\n", nl, xaAirOptBwStLanes("u", "r"), tl, xaAirOptBwStFhd("bw_pb", "(v val ((kind f64-vec))) (q val)"), "      (= (u i64) (l.val.bits q))\n      (= (r i64) (l.val.bits q))\n", nl, xaAirOptBwStLanes("u", "r"), tl)
}

// Header and entry block line of fixture `name` with parameters `ps`.
func xaAirOptBwStFhd(name any, ps any) any {
	return alCat("  (func ", name, " (", ps, ") -> (f64)\n    (attrs (effects read trap noreturn) loop-opt)\n    (block entry (", ps, ")\n")
}

// Fixture `bw_ent` (Opus R113): the entry block is the header of a self-tail loop whose back edge passes `v` for `u`,
// so `u` holds the caller's vector on the first trip. Lanes b and b+1 of `v` and lane b+2 of `u` must not form one
// window, whose guard would test b+2 against `v`'s count and drop `u`'s own check.
func xaAirOptBwStSrc3() any {
	return alCat("  (func bw_ent ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix))) -> (f64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix)))\n", "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n", xaAirOptBwStRd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n"), xaAirOptBwStRd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (w2 i64) (l.add w (i 16)))\n"), "      (= (m i64) (l.load (type i64) u (i 3)))\n      (= (k i64) (l.shl m (i 3)))\n", "      (= (c2 b1) (l.ult w2 k))\n      (br c2 (ld2 w2) urb))\n", "    (block urb () (attrs cold)\n      (= (urbr i64) (l.sar w2 (i 3)))\n      (= (urbs i64) (l.add urbr m))\n", "      (= (urbk b1) (l.ult urbs m))\n      (= (urbo i64) (l.shl urbs (i 3)))\n      (br urbk (ld2 urbo) oob))\n", "    (block ld2 ((p2 i64))\n      (= (x2 f64) (l.loadx (type f64) u p2 (i 1) (i 11)))\n", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (= (c3 b1) (l.lt w (i 0)))\n", "      (br c3 back done))\n    (block back ()\n      (jump entry v v b))\n    (block done ()\n      (ret t1))\n", "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n")
}

// Diamond string float load steps `i`..7 at constant offsets 1+8*i (cold arms join with no shared trap block).
func xaAirOptBwStAbsRds(i int64, acc any) any {
	if (i >= 8) {
		return acc
	} else {
		k := alStr(i)
		return xaAirOptBwStAbsRds(
			alWrap((i + 1)),
			alCat(acc, "      (= (c", k, " b1) (l.ult (i ", alStr(alWrap((1 + alWrap((i * 8))))), ") n))\n", "      (br c", k, " ld", k, " sl", k, "))\n", "    (block ld", k, " ()\n      (= (x", k, " f64) (l.load (type f64) s (i ", alStr(alWrap((15 + alWrap((i * 8))))), ")))\n      (jump jn", k, " x", k, "))\n", "    (block sl", k, " () (attrs cold)\n      (= (z", k, " f64) (l.bitcast (type f64) (i 0)))\n      (jump jn", k, " z", k, "))\n", "    (block jn", k, " ((v", k, " f64))\n"),
		)
	}
}

// Fixture `bw_abs`: 8 diamond string float loads with no shared trap block before a branch into an absorbed return
// block reading 7 live-out f64 values; `m = ld7` is the recheck fallback once `jn7` and `done` fail f64 crowding, so
// `same-rset` must keep the absorbed block in `rl` for `zcheck-blks` to reject it before `jn0` versions the tail.
func xaAirOptBwStSrc4() any {
	return alCat("  (func bw_abs ((s val ((kind string)))) -> (f64)\n", "    (attrs (effects read) loop-opt)\n", "    (block entry ((s val ((kind string))))\n      (= (n i64) (l.load (type i64) s (i 6)))\n", xaAirOptBwStAbsRds(0, ""), "      (= (eq7 b1) (l.fcmp (sym oeq) v7 v7))\n      (br eq7 (done v7) alt))\n", "    (block alt ()\n      (= (za f64) (l.bitcast (type f64) (i 0)))\n      (jump done za))\n", "    (block done ((vy f64))\n", "      (= (s0 f64) (l.fadd v0 v1))\n      (= (s1 f64) (l.fadd s0 v2))\n      (= (s2 f64) (l.fadd s1 v3))\n", "      (= (s3 f64) (l.fadd s2 v4))\n      (= (s4 f64) (l.fadd s3 v5))\n      (= (s5 f64) (l.fadd s4 v6))\n", "      (= (s6 f64) (l.fadd s5 vy))\n      (ret s6)))\n")
}

// Blocks reading lane words `w0`, `w`+8 and `w`+16 of `v` from the entry block on and returning their sum.
func xaAirOptBwStLanes(w0 any, w any) any {
	return alCat(xaAirOptBwStRd(
		"entry",
		w0,
		"c0",
		"ld0",
		"p0",
		"x0",
		alCat("      (= (w1 i64) (l.add ", w, " (i 8)))\n"),
	), xaAirOptBwStRd(
		"ld0",
		"w1",
		"c1",
		"ld1",
		"p1",
		"x1",
		alCat("      (= (w2 i64) (l.add ", w, " (i 16)))\n"),
	), xaAirOptBwStRd(
		"ld1",
		"w2",
		"c2",
		"ld2",
		"p2",
		"x2",
		"      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n",
	))
}

// Unit checks: names holding the old separator spell distinct keys, a `(bits x)` root differs from an SSA name
// spelled as its printed form, a merge parameter drops a `len-of` fact naming a region value that is no live-out, and
// a `len-of` fact operand (`imm-fact`) counts as a use and is renamed.
func xaAirOptBwStUnits() any {
	s1 := []any{0, "c", nil, nil, "a|wt", alSym("w"), true, "b", 0, "l"}
	s2 := []any{0, "c", nil, nil, "a", alSym("w"), true, "wt|b", 0, "l"}
	s3 := []any{0, "c", nil, nil, "a", alSym("w"), true, []any{alSym("bits"), "x"}, 0, "l"}
	s4 := []any{0, "c", nil, nil, "a", alSym("w"), true, alStr([]any{alSym("bits"), "x"}), 0, "l"}
	dm := alPut(alPut(map[any]any{}, "x", true), "y", true)
	mren := alPut(map[any]any{}, "y", []any{alSym("var"), "mpy"})
	return []any{
		xaAirOptLicmStCheck((!(alEqual(xaAirOptBwKey(s1), xaAirOptBwKey(s2)))), "bw-key-injective"),
		xaAirOptLicmStCheck((!(alEqual(xaAirOptBwKey(s3), xaAirOptBwKey(s4)))), "bw-key-bits-root"),
		xaAirOptLicmStCheck((!(alEqual(xaAirOptBwSkey(s3), xaAirOptBwSkey(s4)))), "bw-skey-bits-root"),
		xaAirOptLicmStCheck(
			alEqual(xaAirOptBwMergeFacts(
				[]any{[]any{"len-of", "x"}, []any{"len-of", "y"}, []any{"len-of", "z"}},
				mren,
				dm,
				nil,
			), []any{[]any{"len-of", "y"}, []any{"len-of", "z"}}),
			"bw-merge-drops-region-len-of",
		),
		xaAirOptLicmStCheck(
			alEqual(xaAirOptBwOpUses([]any{alSym("imm-fact"), []any{"len-of", "x"}}, dm, nil), []any{"x"}),
			"bw-imm-fact-use",
		),
		xaAirOptLicmStCheck(
			alEqual(xaAirOptBwRenOp([]any{alSym("imm-fact"), []any{"len-of", "y"}}, mren, map[any]any{}), []any{alSym("imm-fact"), []any{"len-of", "mpy"}}),
			"bw-imm-fact-ren",
		),
	}
}

// Count of `op` instructions in the non-cold blocks of function `fname` of module `m`, or -1 when it is missing.
func xaAirOptBwStHot(m any, fname any, op any) any {
	fn := xaAirOptLicmStFindFn(m, fname)
	if (fn == nil) {
		return -1
	} else {
		return xaAirOptBwStHotBlks(xaAirFnBlocks(fn), 0, op, 0)
	}
}

// Loop of xa-air-opt-bw-st-hot over the blocks from `b`.
func xaAirOptBwStHotBlks(blocks []any, b int64, op any, acc int64) any {
	if (b >= alLen(blocks)) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		return xaAirOptBwStHotBlks(
			blocks,
			alWrap((b + 1)),
			op,
			func() any { if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")) { return acc }; return xaAirOptLoopStNopInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), op, acc) }(),
		)
	}
}

// Module `m` with xa-air-opt-bw-fn applied to every function.
func xaAirOptBwStMod(m any) any {
	return xaAirMkMod(
		xaAirModName(m),
		xaAirModData(m),
		xaAirOptBwStFns(xaAirModFuncs(m), nil),
		xaAirModAttrs(m),
	)
}

// xa-air-opt-bw-fn over the functions `fns`.
func xaAirOptBwStFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptBwStFns(alTail(fns), alCons(xaAirOptBwFn(alHead(fns)), acc))
	}
}

// Window self-test (part of xa-air-opt-lv-selftest): the fixtures verify before and after the pass, three reads keep
// two hot checks (the head's and one guard), two reads stay as they were, a descending window adds a sign test, a
// window whose slow arm joins later still verifies, the soundness fixtures (xa-air-opt-bw-st-src2) keep all three
// checks but `bw_ft0`, `bw_ent` keeps all three (xa-air-opt-bw-st-src3), `bw_abs` rejects the invalid absorbed-exit
// fallback and versions its 7-load tail to 3 hot checks (xa-air-opt-bw-st-src4), and the unit checks hold
// (xa-air-opt-bw-st-units). Returns the failing check names.
func xaAirOptBwSelftest() any {
	pr := xaAirParseStr(alCat("(air-module bw_st (attrs privileged)\n", xaAirOptBwStSrc(), xaAirOptBwStSrc2(), xaAirOptBwStSrc3(), xaAirOptBwStSrc4(), ")\n"))
	if alTruthy(xaAirErrP(pr)) {
		return []any{alCat("bw-parse: ", alStr(alTail(pr)))}
	} else {
		m := xaAirOptBwStMod(alTail(pr))
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptLicmStCheck(
					(!(alHead(xaAirVerifyModOpts(alTail(pr), true)) == nil)),
					"bw-fixture-verify",
				),
				xaAirOptLicmStCheck((!(alHead(xaAirVerifyModOpts(m, true)) == nil)), "bw-out-verify"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(alTail(pr), "bw_xyz", "l.ult") == 3), "bw-xyz-before"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_xyz", "l.ult") == 2), "bw-xyz-two-hot-checks"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_two", "l.ult") == 2), "bw-two-kept"),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "bw_two", "l.ult") == 4), "bw-two-unversioned"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_desc", "l.ult") == 1), "bw-desc-one-ult"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_desc", "l.ge") == 1), "bw-desc-sign"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_join", "l.ult") == 2), "bw-join-versioned"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_rv", "l.ult") == 3), "bw-rv-kind-vec-kept"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_ft", "l.ult") == 3), "bw-ft-untagged-kept"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_ft0", "l.ult") == 2), "bw-ft0-tag0-versioned"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_pb", "l.ult") == 3), "bw-pb-pointer-bits-kept"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_ent", "l.ult") == 3), "bw-ent-entry-param-own-root"),
				xaAirOptLicmStCheck((xaAirOptBwStHot(m, "bw_abs", "l.ult") == 3), "bw-abs-safe-tail-versioned"),
			},
			xaAirOptLicmStFails(xaAirOptBwStUnits(), nil),
		)
	}
}

// True when `op` is a pure privileged address-computation op safe to duplicate across unroll steps (never `l.alloca` or I/O).
// local
func xaAirOptSuPrivAddrOpP(op any) any {
	return (alEqual(op, "l.ptr.add") ||
		alEqual(op, "l.ptr.to.i64") ||
		alEqual(op, "l.i64.to.ptr") ||
		alEqual(op, "l.sym.addr") ||
		alEqual(op, "l.val.from.i64"))
}

// True when `ins` is a pure scalar/address op or plain non-volatile/non-atomic `l.load` safe to clone across steps.
// local
func xaAirOptSuInstOkP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	attrs := xaAirInstAttrs(ins)
	facts := xaAirInstFacts(ins)
	ds := xaAirInstDsts(ins)
	info := xaAirOpInfo(op)
	return alAnd(
		pairp(ds),
		func() any {
			return alAnd(
				(alTail(ds) == nil),
				func() any {
					return alAnd(
						(facts == nil),
						func() any {
							return alAnd(
								(attrs == nil),
								func() any {
									return alAnd(
										(!(info == nil)),
										func() any {
											return alAnd(
												alEqual(nth(0, info), "l"),
												func() any {
													return alAnd(
														((nth(4, info) & 510) == 0),
														func() any {
															return alAnd(
																((nth(5, info) & 1007) == 0),
																func() any {
																	return alAnd(
																		alOr(((nth(5, info) & 1024) == 0), func() any { return xaAirOptSuPrivAddrOpP(op) }),
																		func() any {
																			return (!(alEqual(op, "l.tc.load")))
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

// Constant non-negative byte offset (`0..1048576`) of `(l.add g c)` or `(l.load ty ptr c)` for disp8 unroll sizing.
// local
func xaAirOptSuInstOff(ins any, g any) any {
	op := alStr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	if (alEqual(op, "l.add") && pairp(as) && pairp(alTail(as))) {
		a := alHead(as)
		b := nth(1, as)
		if (alEq(xaAirVOpTag(a), alSym("var")) &&
			alEqual(xaAirVOpArg1(a), g) &&
			alEq(xaAirVOpTag(b), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(b)) &&
			(!f64p(xaAirVOpArg1(b))) &&
			(xaAirVOpArg1(b) >= 0)) {
			if (xaAirVOpArg1(b) > 1048576) {
				return 1048576
			} else {
				return xaAirVOpArg1(b)
			}
		} else if (alEq(xaAirVOpTag(b), alSym("var")) &&
			alEqual(xaAirVOpArg1(b), g) &&
			alEq(xaAirVOpTag(a), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(a)) &&
			(!f64p(xaAirVOpArg1(a))) &&
			(xaAirVOpArg1(a) >= 0)) {
			if (xaAirVOpArg1(a) > 1048576) {
				return 1048576
			} else {
				return xaAirVOpArg1(a)
			}
		} else {
			return 0
		}
	} else if (alEqual(op, "l.load") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		pairp(alTail(alTail(as))) &&
		alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(nth(2, as))) &&
		(!(f64p(xaAirVOpArg1(nth(2, as))))) &&
		(xaAirVOpArg1(nth(2, as)) >= 0)) {
		k := xaAirVOpArg1(nth(2, as))
		if (k > 1048576) {
			return 1048576
		} else {
			return k
		}
	} else {
		return 0
	}
}

// Checks all instructions of body `B` for scan-unroll eligibility and records max constant byte offset (`>= 0`).
// local
func xaAirOptSuBodyScan(insts []any, i int64, n int64, g any, maxOff int64) any {
	if (i >= n) {
		return maxOff
	} else {
		ins := alVecRef(insts, i)
		if (!alTruthy(xaAirOptSuInstOkP(ins))) {
			return -1
		} else {
			off := xaAirOptSuInstOff(ins, g)
			return xaAirOptSuBodyScan(
				insts,
				alWrap((i + 1)),
				n,
				g,
				func() any { if (off > maxOff) { return off }; return maxOff }(),
			)
		}
	}
}

// Checks a single simple operand (non-blk-ref) against `def-set` and `g`.
// local
func xaAirOptSuSimpleOkP(op any, defSet any, g any, allowG any) any {
	if (pairp(op) && alEq(alHead(op), alSym("var"))) {
		vn := nth(1, op)
		return alAnd(
			(!(alHas(defSet, vn))),
			func() any {
				return alOr(allowG, func() any { return (!(alEqual(vn, g))) })
			},
		)
	} else {
		return true
	}
}

// Tail-recursively checks a flat list of simple operands against `def-set` and `g`.
// local
func xaAirOptSuSimpleListOkP(xs any, defSet any, g any, allowG any) any {
	if (!pairp(xs)) {
		return true
	} else if (!(alTruthy(xaAirOptSuSimpleOkP(alHead(xs), defSet, g, allowG)))) {
		return nil
	} else {
		return xaAirOptSuSimpleListOkP(alTail(xs), defSet, g, allowG)
	}
}

// Tail-recursively checks an instruction or terminator operand list (including `blk-ref` and `sw-arm` arg lists).
// local
func xaAirOptSuOpsOkP(ops any, defSet any, g any, allowG any) any {
	if (!pairp(ops)) {
		return true
	} else {
		o := alHead(ops)
		ok := func() any {
			if (!pairp(o)) {
				return true
			} else if alEq(alHead(o), alSym("blk-ref")) {
				return xaAirOptSuSimpleListOkP(nth(2, o), defSet, g, allowG)
			} else if alEq(alHead(o), alSym("sw-arm")) {
				br := nth(2, o)
				if (pairp(br) && alEq(alHead(br), alSym("blk-ref"))) {
					return xaAirOptSuSimpleListOkP(nth(2, br), defSet, g, allowG)
				} else {
					return true
				}
			} else {
				return xaAirOptSuSimpleOkP(o, defSet, g, allowG)
			}
		}()
		if alTruthy(ok) {
			return xaAirOptSuOpsOkP(alTail(ops), defSet, g, allowG)
		} else {
			return nil
		}
	}
}

// Checks all instructions of one block for disallowed external uses of loop-local SSA names or `g`.
// local
func xaAirOptSuBlkUsesOkP(insts []any, i int64, n int64, defSet any, g any, allowG any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirOptSuOpsOkP(xaAirInstArgs(alVecRef(insts, i)), defSet, g, allowG)) {
		return xaAirOptSuBlkUsesOkP(insts, alWrap((i + 1)), n, defSet, g, allowG)
	} else {
		return nil
	}
}

// Verifies no block outside `{h, b, l}` uses any value in `def-set`, and every external use of `g` lies in `dom(e)`.
// local
func xaAirOptSuExtOkP(blocks []any, i int64, nb int64, h any, b any, l any, e any, idom any, defSet any, g any) any {
	if (i >= nb) {
		return true
	} else if ((i == h) || (i == b) || (i == l)) {
		return xaAirOptSuExtOkP(blocks, alWrap((i + 1)), nb, h, b, l, e, idom, defSet, g)
	} else {
		blk := alVecRef(blocks, i)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		allowG := xaAirVDomP(e, i, idom)
		if (alTruthy(xaAirOptSuBlkUsesOkP(insts, 0, alLen(insts), defSet, g, allowG)) &&
			((tm == nil) || alTruthy(xaAirOptSuOpsOkP(xaAirTermArgs(tm), defSet, g, allowG)))) {
			return xaAirOptSuExtOkP(blocks, alWrap((i + 1)), nb, h, b, l, e, idom, defSet, g)
		} else {
			return nil
		}
	}
}

// Collects all single-dst SSA names defined in `insts[i..n)` into set `m`.
// local
func xaAirOptSuAddDefs(insts []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ds := xaAirInstDsts(alVecRef(insts, i))
		return xaAirOptSuAddDefs(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if pairp(ds) { return alPut(m, xaAirVDstName(alHead(ds)), true) }; return m }(),
		)
	}
}

// Checks every predecessor of `h` other than `l` is not dominated by `h` (so `l` is the sole backedge).
// local
func xaAirOptSuSoleBeP(ps any, h any, l any, idom any) any {
	if (ps == nil) {
		return true
	} else if (alHead(ps) == l) {
		return xaAirOptSuSoleBeP(alTail(ps), h, l, idom)
	} else if alTruthy(xaAirVDomP(h, alHead(ps), idom)) {
		return nil
	} else {
		return xaAirOptSuSoleBeP(alTail(ps), h, l, idom)
	}
}

// Recognizes a 3-block counted early-exit scan loop `(H, B, L)` at header `h`, returning a plan vector or nil.
// local
func xaAirOptSuMatch(h int64, blocks any, blkidx any, predCnt any, predsM any, idom any) any {
	hblk := alVecRef(blocks, h)
	hattrs := xaAirBlkAttrs(hblk)
	hparams := xaAirBlkParams(hblk)
	hinsts := xaAirBlkInsts(hblk)
	htm := xaAirBlkTerm(hblk)
	if (!((h > 0) &&
		alTruthy(xaAirOptTagsHasP(hattrs, "loop-header")) &&
		(!(alTruthy(xaAirOptTagsHasP(hattrs, "cold")))) &&
		(!(alTruthy(xaAirOptTagsHasP(hattrs, "handler")))) &&
		pairp(hparams) &&
		(alTail(hparams) == nil) &&
		alEqual(alStr(xaAirVParamType(alHead(hparams))), "i64") &&
		(xaAirVParamFacts(alHead(hparams)) == nil) &&
		(alLen(hinsts) == 1) &&
		(!(htm == nil)) &&
		alEqual(alStr(xaAirTermOp(htm)), "br"))) {
		return nil
	} else {
		g := xaAirVParamName(alHead(hparams))
		hi0 := alVecRef(hinsts, 0)
		hop := alStr(xaAirInstOp(hi0))
		has := xaAirInstArgs(hi0)
		hds := xaAirInstDsts(hi0)
		htargs := xaAirTermArgs(htm)
		invH := (alEqual(hop, "l.gt") || alEqual(hop, "l.ge"))
		okH := alAnd(
			alOr(
				alEqual(hop, "l.le"),
				func() any {
					return alOr(alEqual(hop, "l.lt"), func() any { return invH })
				},
			),
			func() any {
				return alAnd(
					(xaAirInstAttrs(hi0) == nil),
					func() any {
						return alAnd(
							(xaAirInstFacts(hi0) == nil),
							func() any {
								return alAnd(
									pairp(hds),
									func() any {
										return alAnd(
											(alTail(hds) == nil),
											func() any {
												return alAnd(
													pairp(has),
													func() any {
														return alAnd(
															pairp(alTail(has)),
															func() any {
																return alAnd(
																	alEq(xaAirVOpTag(alHead(has)), alSym("var")),
																	func() any {
																		return alAnd(
																			alEqual(xaAirVOpArg1(alHead(has)), g),
																			func() any {
																				return alAnd(
																					alEq(xaAirVOpTag(nth(1, has)), alSym("imm-i")),
																					func() any {
																						return alAnd(
																							func() any {
																								lim := xaAirVOpArg1(nth(1, has))
																								return (numberp(lim) && (!f64p(lim)) && (lim >= -4611686018427387904) && (lim <= 4611686018427387903))
																							}(),
																							func() any {
																								return (alEq(xaAirVOpTag(alHead(htargs)), alSym("var")) &&
																									alEqual(xaAirVOpArg1(alHead(htargs)), xaAirVDstName(alHead(hds))))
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
		bref := func() any { if alTruthy(okH) { return func() any { if alTruthy(invH) { return nth(2, htargs) }; return nth(1, htargs) }() }; return nil }()
		bid := func() any { if (alTruthy(bref) && alEq(xaAirVOpTag(bref), alSym("blk-ref")) && (xaAirVOpArg2(bref) == nil)) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
		if ((bid == nil) || (bid == h) || (!(alEqual(alGet(predCnt, bid), 1)))) {
			return nil
		} else {
			return xaAirOptSuMatchBody(
				h,
				bid,
				g,
				hop,
				xaAirVOpArg1(nth(1, has)),
				invH,
				blocks,
				blkidx,
				predCnt,
				predsM,
				idom,
			)
		}
	}
}

// Completes scan-loop pattern matching on body `b`, latch `l`, and early-exit `e`.
// local
func xaAirOptSuMatchBody(h int64, b int64, g any, hop any, lim any, invH any, blocks any, blkidx any, predCnt any, predsM any, idom any) any {
	bblk := alVecRef(blocks, b)
	binsts := xaAirBlkInsts(bblk)
	bn := alLen(binsts)
	btm := xaAirBlkTerm(bblk)
	battrs := xaAirBlkAttrs(bblk)
	maxOff := func() any {
		if ((xaAirBlkParams(bblk) == nil) &&
			(bn >= 1) &&
			(bn <= 16) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "cold")))) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "handler")))) &&
			(!(alTruthy(xaAirOptTagsHasP(battrs, "loop-header")))) &&
			(!(btm == nil)) &&
			alEqual(alStr(xaAirTermOp(btm)), "br")) {
			return xaAirOptSuBodyScan(binsts, 0, bn, g, 0)
		} else {
			return -1
		}
	}()
	if (maxOff < 0) {
		return nil
	} else {
		btargs := xaAirTermArgs(btm)
		t1 := nth(1, btargs)
		f1 := nth(2, btargs)
		tid1 := func() any { if (alEq(xaAirVOpTag(t1), alSym("blk-ref")) && (xaAirVOpArg2(t1) == nil)) { return alGet(blkidx, xaAirVOpArg1(t1)) }; return nil }()
		fid1 := func() any { if (alEq(xaAirVOpTag(f1), alSym("blk-ref")) && (xaAirVOpArg2(f1) == nil)) { return alGet(blkidx, xaAirVOpArg1(f1)) }; return nil }()
		hname := xaAirBlkName(alVecRef(blocks, h))
		lT := alAnd(
			(!(tid1 == nil)),
			func() any {
				return alAnd(
					(!(tid1 == h)),
					func() any {
						return alAnd(
							(!(tid1 == b)),
							func() any {
								return alAnd(
									alEqual(alGet(predCnt, tid1), 1),
									func() any {
										return xaAirOptSuLatchStep(alVecRef(blocks, tid1), hname, g)
									},
								)
							},
						)
					},
				)
			},
		)
		lF := alAnd(
			(!alTruthy(lT)),
			func() any {
				return alAnd(
					(!(fid1 == nil)),
					func() any {
						return alAnd(
							(!(fid1 == h)),
							func() any {
								return alAnd(
									(!(fid1 == b)),
									func() any {
										return alAnd(
											alEqual(alGet(predCnt, fid1), 1),
											func() any {
												return xaAirOptSuLatchStep(alVecRef(blocks, fid1), hname, g)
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
		step := func() any { if alTruthy(lT) { return lT }; return lF }()
		lOnT := (!(lT == nil))
		l := func() any { if alTruthy(lOnT) { return tid1 }; return fid1 }()
		eeref := func() any { if alTruthy(lOnT) { return f1 }; return t1 }()
		e := func() any { if (alTruthy(step) && alEq(xaAirVOpTag(eeref), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(eeref)) }; return nil }()
		if ((step == nil) ||
			(e == nil) ||
			(e == h) ||
			(e == b) ||
			(e == l) ||
			(!(alEqual(alGet(predCnt, e), 1))) ||
			(!(alTruthy(xaAirOptSuSoleBeP(alGet(predsM, h), h, l, idom))))) {
			return nil
		} else {
			uf := func() any {
				if ((bn <= 12) && (((3 * step) + maxOff) <= 127)) {
					return 4
				} else if ((step + maxOff) <= 127) {
					return 2
				} else {
					return 0
				}
			}()
			defs0 := xaAirOptSuAddDefs(xaAirBlkInsts(alVecRef(blocks, h)), 0, 1, map[any]any{})
			bdefs := xaAirOptSuAddDefs(binsts, 0, bn, map[any]any{})
			defs1 := xaAirOptSuAddDefs(binsts, 0, bn, defs0)
			defs2 := xaAirOptSuAddDefs(xaAirBlkInsts(alVecRef(blocks, l)), 0, 1, defs1)
			bc := alHead(btargs)
			bcInB := (alEq(xaAirVOpTag(bc), alSym("var")) && alHas(bdefs, xaAirVOpArg1(bc)))
			if ((uf == 0) ||
				(!alTruthy(bcInB)) ||
				(!(alTruthy(xaAirOptSuBlkUsesOkP(binsts, 0, bn, defs0, "", true)))) ||
				(!(alTruthy(xaAirOptSuOpsOkP(btargs, defs0, "", true)))) ||
				(!(alTruthy(xaAirOptSuOpsOkP(xaAirVOpArg2(eeref), defs1, "", true)))) ||
				(!(alTruthy(xaAirOptSuExtOkP(blocks, 0, alLen(blocks), h, b, l, e, idom, defs2, g))))) {
				return nil
			} else {
				return []any{h, b, l, e, g, hop, lim, invH, step, lOnT, eeref, uf}
			}
		}
	}
}

// Returns positive step `S <= 64` if block `lblk` is a clean single-instruction latch `g2 = g + S; jump (hname g2)`.
// local
func xaAirOptSuLatchStep(lblk any, hname any, g any) any {
	li := xaAirBlkInsts(lblk)
	ltm := xaAirBlkTerm(lblk)
	lattrs := xaAirBlkAttrs(lblk)
	if (!((xaAirBlkParams(lblk) == nil) &&
		(alLen(li) == 1) &&
		(!(alTruthy(xaAirOptTagsHasP(lattrs, "cold")))) &&
		(!(alTruthy(xaAirOptTagsHasP(lattrs, "handler")))) &&
		(!(alTruthy(xaAirOptTagsHasP(lattrs, "loop-header")))) &&
		(!(ltm == nil)) &&
		alEqual(alStr(xaAirTermOp(ltm)), "jump"))) {
		return nil
	} else {
		ins := alVecRef(li, 0)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		op := alStr(xaAirInstOp(ins))
		tref := alHead(xaAirTermArgs(ltm))
		ta := func() any { if alEq(xaAirVOpTag(tref), alSym("blk-ref")) { return xaAirVOpArg2(tref) }; return nil }()
		if (alEqual(op, "l.add") &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			pairp(as) &&
			pairp(alTail(as)) &&
			alEq(xaAirVOpTag(tref), alSym("blk-ref")) &&
			alEqual(xaAirVOpArg1(tref), hname) &&
			pairp(ta) &&
			(alTail(ta) == nil) &&
			alEq(xaAirVOpTag(alHead(ta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(ta)), xaAirVDstName(alHead(ds)))) {
			a := alHead(as)
			b := nth(1, as)
			if (alEq(xaAirVOpTag(a), alSym("var")) &&
				alEqual(xaAirVOpArg1(a), g) &&
				alEq(xaAirVOpTag(b), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(b)) &&
				(!f64p(xaAirVOpArg1(b))) &&
				(xaAirVOpArg1(b) > 0) &&
				(xaAirVOpArg1(b) <= 64)) {
				return xaAirVOpArg1(b)
			} else if (alEq(xaAirVOpTag(b), alSym("var")) &&
				alEqual(xaAirVOpArg1(b), g) &&
				alEq(xaAirVOpTag(a), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(a)) &&
				(!f64p(xaAirVOpArg1(a))) &&
				(xaAirVOpArg1(a) > 0) &&
				(xaAirVOpArg1(a) <= 64)) {
				return xaAirVOpArg1(a)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Picks a fresh `su#<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
// local
func xaAirOptSuFreshPfx(k int64, names any) any {
	pfx := alCat("su#", alStr(k), "#")
	if alTruthy(xaAirOptSuPfxFreeP(names, pfx)) {
		return pfx
	} else {
		return xaAirOptSuFreshPfx(alWrap((k + 1)), names)
	}
}

// True when no string in `names` begins with `pfx`.
// local
func xaAirOptSuPfxFreeP(names any, pfx any) any {
	if (names == nil) {
		return true
	} else if ((alLen(alHead(names)) >= alLen(pfx)) && alEqual(alSub(alHead(names), 0, alLen(pfx)), pfx)) {
		return nil
	} else {
		return xaAirOptSuPfxFreeP(alTail(names), pfx)
	}
}

// Clones body instructions `insts[i..n)` for unroll step `j` with `delta = j * step`, folding `g + c` directly.
// Cloned defs use `spfx ++ "v#" ++ dn` and pass temporaries use `spfx ++ "t#*"`, so names never collide.
// local
func xaAirOptSuCloneInsts(insts []any, i int64, n int64, g any, gU any, delta int64, spfx any, sm any, acc any, offV any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), sm)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		dn := xaAirVDstName(alHead(ds))
		ndn := alCat(spfx, "v#", dn)
		nds := []any{[]any{ndn, xaAirVDstType(alHead(ds)), nil}}
		as := xaAirInstArgs(ins)
		sm1 := alPut(sm, dn, []any{alSym("var"), ndn})
		if ((delta > 0) &&
			alEqual(op, "l.add") &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "i64") &&
			pairp(as) &&
			pairp(alTail(as)) &&
			((alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
					alEqual(xaAirVOpArg1(alHead(as)), g) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					numberp(xaAirVOpArg1(nth(1, as))) &&
					(!(f64p(xaAirVOpArg1(nth(1, as))))) &&
					(xaAirVOpArg1(nth(1, as)) >= -1048576) &&
					(xaAirVOpArg1(nth(1, as)) <= 1048576)) ||
				(alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), g) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
					numberp(xaAirVOpArg1(alHead(as))) &&
					(!f64p(xaAirVOpArg1(alHead(as)))) &&
					(xaAirVOpArg1(alHead(as)) >= -1048576) &&
					(xaAirVOpArg1(alHead(as)) <= 1048576)))) {
			c := func() any { if alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) { return xaAirVOpArg1(alHead(as)) }; return xaAirVOpArg1(nth(1, as)) }()
			nins := xaAirMkInst(
				nds,
				"l.add",
				[]any{[]any{alSym("var"), gU}, []any{alSym("imm-i"), (c + delta)}},
				nil,
				xaAirInstSrc(ins),
				nil,
			)
			return xaAirOptSuCloneInsts(
				insts,
				alWrap((i + 1)),
				n,
				g,
				gU,
				delta,
				spfx,
				sm1,
				alCons(nins, acc),
				offV,
			)
		} else {
			usesG := ((delta > 0) && (!(alTruthy(xaAirOptSuOpsOkP(as, map[any]any{}, g, nil)))))
			needOff := alAnd(usesG, func() any { return (offV == nil) })
			ov := func() any { if alTruthy(needOff) { return alCat(spfx, "t#g") }; return offV }()
			acc0 := func() any {
				if alTruthy(needOff) {
					return alCons(xaAirMkInst(
						[]any{[]any{ov, "i64", nil}},
						"l.add",
						[]any{[]any{alSym("var"), gU}, []any{alSym("imm-i"), delta}},
						nil,
						xaAirInstSrc(ins),
						nil,
					), acc)
				} else {
					return acc
				}
			}()
			smCur := alPut(sm, g, []any{alSym("var"), func() any { if (delta > 0) { return ov }; return gU }()})
			nas := xaAirOptSubstOps(as, smCur, nil)
			nins := xaAirMkInst(nds, op, nas, nil, xaAirInstSrc(ins), nil)
			return xaAirOptSuCloneInsts(insts, alWrap((i + 1)), n, g, gU, delta, spfx, sm1, alCons(nins, acc0), ov)
		}
	}
}

// Builds unrolled step blocks `step_0..step_{U-1}` and early-exit stubs `exit_0..exit_{U-1}` in order.
// local
func xaAirOptSuBuildSteps(j int64, uf int64, plan any, pfx any, gU any, bblk any, ename any, acc any) any {
	if (j >= uf) {
		return reverse(acc)
	} else {
		g := alAt(plan, 4)
		step := alAt(plan, 8)
		lOnT := alAt(plan, 9)
		eeref := alAt(plan, 10)
		delta := alWrap((j * step))
		spfx := alCat(pfx, alStr(j), "#")
		bname := alCat(spfx, "b")
		exname := alCat(spfx, "ex")
		nextName := func() any { if (alWrap((j + 1)) < uf) { return alCat(pfx, alStr(alWrap((j + 1))), "#b") }; return alCat(pfx, "lat") }()
		binsts := xaAirBlkInsts(bblk)
		cr := xaAirOptSuCloneInsts(binsts, 0, alLen(binsts), g, gU, delta, spfx, map[any]any{}, nil, nil)
		bcond := alHead(xaAirTermArgs(xaAirBlkTerm(bblk)))
		nbcond := xaAirOptSubstOp(bcond, alTail(cr))
		nref := []any{alSym("blk-ref"), nextName, nil}
		exref := []any{alSym("blk-ref"), exname, nil}
		bterm := xaAirMkTerm(
			"br",
			func() any { if alTruthy(lOnT) { return []any{nbcond, nref, exref} }; return []any{nbcond, exref, nref} }(),
			xaAirTermSrc(xaAirBlkTerm(bblk)),
			nil,
		)
		sblk := xaAirMkBlk(0, bname, nil, alHead(cr), bterm, nil)
		geNm := func() any { if (delta == 0) { return gU }; return alCat(spfx, "t#ge") }()
		exInsts := func() any {
			if (delta == 0) {
				return []any{}
			} else {
				return []any{
					xaAirMkInst(
						[]any{[]any{geNm, "i64", nil}},
						"l.add",
						[]any{[]any{alSym("var"), gU}, []any{alSym("imm-i"), delta}},
						nil,
						nil,
						nil,
					),
				}
			}
		}()
		eeArgs0 := xaAirOptSubstOps(xaAirVOpArg2(eeref), alPut(map[any]any{}, g, []any{alSym("var"), geNm}), nil)
		exTerm := xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), ename, xaAppendFast(eeArgs0, []any{[]any{alSym("var"), geNm}})}},
			nil,
			nil,
		)
		exblk := xaAirMkBlk(0, exname, nil, exInsts, exTerm, nil)
		return xaAirOptSuBuildSteps(
			alWrap((j + 1)),
			uf,
			plan,
			pfx,
			gU,
			bblk,
			ename,
			alCons(exblk, alCons(sblk, acc)),
		)
	}
}

// Retargets `blk-ref`s naming `old-name` to `new-name` inside terminator operand list `ops`.
// local
func xaAirOptSuRetargetOps(ops any, oldName any, newName any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		return xaAirOptSuRetargetOps(
			alTail(ops),
			oldName,
			newName,
			alCons(func() any {
				if (alEq(xaAirVOpTag(o), alSym("blk-ref")) && alEqual(xaAirVOpArg1(o), oldName)) {
					return []any{alSym("blk-ref"), newName, xaAirVOpArg2(o)}
				} else if (alEq(xaAirVOpTag(o), alSym("sw-arm")) &&
					alEq(xaAirVOpTag(nth(2, o)), alSym("blk-ref")) &&
					alEqual(xaAirVOpArg1(nth(2, o)), oldName)) {
					return []any{alSym("sw-arm"), nth(1, o), []any{alSym("blk-ref"), newName, xaAirVOpArg2(nth(2, o))}}
				} else {
					return o
				}
			}(), acc),
		)
	}
}

// Rewrites original blocks: entries to `h` -> `hu`, `b`'s early exit passes `g`, `e` gains param `g-ee`, `dom(e)` uses `g-ee`.
// local
func xaAirOptSuRwBlks(blocks []any, i int64, nb int64, plan any, idom any, hname any, huname any, ename any, gEe any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, i)
		h := alAt(plan, 0)
		b := alAt(plan, 1)
		l := alAt(plan, 2)
		e := alAt(plan, 3)
		g := alAt(plan, 4)
		lOnT := alAt(plan, 9)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		domE := xaAirVDomP(e, i, idom)
		smE := func() any { if alTruthy(domE) { return alPut(map[any]any{}, g, []any{alSym("var"), gEe}) }; return nil }()
		insts1 := func() any { if alTruthy(domE) { return xaAirOptSubstInstsIfChanged(insts, 0, alLen(insts), smE) }; return insts }()
		params1 := func() any { if (i == e) { return xaAppendFast(xaAirBlkParams(blk), []any{[]any{gEe, "i64", nil}}) }; return xaAirBlkParams(blk) }()
		tm1 := func() any {
			if (tm == nil) {
				return nil
			} else if (i == b) {
				ta := xaAirTermArgs(tm)
				eeref := func() any { if alTruthy(lOnT) { return nth(2, ta) }; return nth(1, ta) }()
				neeref := []any{alSym("blk-ref"), ename, xaAppendFast(xaAirVOpArg2(eeref), []any{[]any{alSym("var"), g}})}
				nta := func() any { if alTruthy(lOnT) { return []any{nth(0, ta), nth(1, ta), neeref} }; return []any{nth(0, ta), neeref, nth(2, ta)} }()
				return xaAirMkTerm("br", nta, xaAirTermSrc(tm), xaAirTermAttrs(tm))
			} else {
				t0 := func() any { if alTruthy(domE) { return xaAirOptSubstTerm(tm, smE) }; return tm }()
				if (i == l) {
					return t0
				} else {
					return xaAirMkTerm(
						xaAirTermOp(t0),
						xaAirOptSuRetargetOps(xaAirTermArgs(t0), hname, huname, nil),
						xaAirTermSrc(t0),
						xaAirTermAttrs(t0),
					)
				}
			}
		}()
		nblk := xaAirMkBlk(0, xaAirBlkName(blk), params1, insts1, tm1, xaAirBlkAttrs(blk))
		return xaAirOptSuRwBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			plan,
			idom,
			hname,
			huname,
			ename,
			gEe,
			alCons(nblk, acc),
		)
	}
}

// Applies one scan-loop unroll plan `plan` to function `fn` and returns the rebuilt function.
// local
func xaAirOptSuApply(fn any, plan any, idom any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	h := alAt(plan, 0)
	b := alAt(plan, 1)
	e := alAt(plan, 3)
	hop := alAt(plan, 5)
	lim := alAt(plan, 6)
	invH := alAt(plan, 7)
	step := alAt(plan, 8)
	uf := alAt(plan, 11)
	hblk := alVecRef(blocks, h)
	bblk := alVecRef(blocks, b)
	eblk := alVecRef(blocks, e)
	hname := xaAirBlkName(hblk)
	ename := xaAirBlkName(eblk)
	names := xaAppendFast(mapKeys(xaAirFnValtbl(fn)), mapKeys(xaAirFnBlkidx(fn)))
	pfx := xaAirOptSuFreshPfx(0, names)
	huname := alCat(pfx, "hdr")
	gU := alCat(pfx, "gu")
	cU := alCat(pfx, "cu")
	gEe := alCat(pfx, "gee")
	ulim := (lim - ((uf - 1) * step))
	hInsts := []any{
		xaAirMkInst(
			[]any{[]any{cU, "b1", nil}},
			hop,
			[]any{[]any{alSym("var"), gU}, []any{alSym("imm-i"), ulim}},
			nil,
			nil,
			nil,
		),
	}
	s0ref := []any{alSym("blk-ref"), alCat(pfx, "0#b"), nil}
	tref := []any{alSym("blk-ref"), hname, []any{[]any{alSym("var"), gU}}}
	hTerm := xaAirMkTerm(
		"br",
		func() any { if alTruthy(invH) { return []any{[]any{alSym("var"), cU}, tref, s0ref} }; return []any{[]any{alSym("var"), cU}, s0ref, tref} }(),
		nil,
		nil,
	)
	hublk := xaAirMkBlk(0, huname, []any{[]any{gU, "i64", nil}}, hInsts, hTerm, []any{"loop-header"})
	latG := alCat(pfx, "gn")
	latblk := xaAirMkBlk(
		0,
		alCat(pfx, "lat"),
		nil,
		[]any{
			xaAirMkInst(
				[]any{[]any{latG, "i64", nil}},
				"l.add",
				[]any{[]any{alSym("var"), gU}, []any{alSym("imm-i"), alWrap((uf * step))}},
				nil,
				nil,
				nil,
			),
		},
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), huname, []any{[]any{alSym("var"), latG}}}},
			nil,
			nil,
		),
		nil,
	)
	steps := xaAirOptSuBuildSteps(0, uf, plan, pfx, gU, bblk, ename, nil)
	origRw := xaAirOptSuRwBlks(blocks, 0, nb, plan, idom, hname, huname, ename, gEe, nil)
	return xaAirOptRebuildFn(
		fn,
		xaAirListToVec(xaAppendFast(origRw, alCons(hublk, xaAppendFast(steps, []any{latblk})))),
	)
}

// Finds the first eligible counted early-exit scan loop in `blocks[i..nb)`.
// local
func xaAirOptSuFind(i int64, nb int64, blocks any, blkidx any, predCnt any, predsM any, idom any) any {
	if (i >= nb) {
		return nil
	} else {
		p := xaAirOptSuMatch(i, blocks, blkidx, predCnt, predsM, idom)
		if (!(p == nil)) {
			return p
		} else {
			return xaAirOptSuFind(alWrap((i + 1)), nb, blocks, blkidx, predCnt, predsM, idom)
		}
	}
}

// True when no instruction in `blocks[b..nb)` is an abnormal control-flow op (`h.case` or `h.catch.enter`).
// local
func xaAirOptSuNoAbnBlksP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return true
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirOptSuNoAbnInstsP(insts, 0, alLen(insts))) {
			return xaAirOptSuNoAbnBlksP(blocks, alWrap((b + 1)), nb)
		} else {
			return nil
		}
	}
}

// Scans `insts[i..n)` rejecting `h.case` and `h.catch.enter`.
// local
func xaAirOptSuNoAbnInstsP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		if (alEqual(op, "h.case") || alEqual(op, "h.catch.enter")) {
			return nil
		} else {
			return xaAirOptSuNoAbnInstsP(insts, alWrap((i + 1)), n)
		}
	}
}

// O(nb) zero-alloc precheck: true iff some non-entry block matches the minimal `xa-air-opt-su-match` header shape
// (1 plain `i64` param, 1 instruction, `loop-header` attr, `br` terminator). Avoids `blks-pri` on 99% of functions.
// local
func xaAirOptSuHasCandP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		if (pairp(ps) &&
			(alTail(ps) == nil) &&
			(alLen(xaAirBlkInsts(blk)) == 1) &&
			alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "loop-header")) &&
			alTruthy(func() any {
				ty := xaAirVParamType(alHead(ps))
				return alEqual(func() any { if stringp(ty) { return ty }; return alStr(ty) }(), "i64")
			}())) {
			return true
		} else {
			return xaAirOptSuHasCandP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// Unrolls small counted early-exit scan loops (2x or 4x with exact tail) in AIR-L function `fn`.
func xaAirOptLUnrollScanFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 5) ||
		(!(alTruthy(xaAirOptSuHasCandP(blocks, 1, nb)))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		(!(alTruthy(xaAirOptSuNoAbnBlksP(blocks, 0, nb))))) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		pri := xaAirOptBlksPri(blocks, blkidx)
		predsM := nth(0, pri)
		idom := nth(2, pri)
		predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
		plan := xaAirOptSuFind(1, nb, blocks, blkidx, predCnt, predsM, idom)
		if (plan == nil) {
			return fn
		} else {
			return xaAirOptSuApply(fn, plan, idom)
		}
	}
}

// Fixtures for scan-loop unrolling soundness & edge cases (name collision `g`/`ge`, 2x fallback, inverted `l.gt`, `l.alloca` reject).
// local
func xaAirOptSuStSrc() any {
	return alCat("(air-module su_st (attrs privileged)\n", "  (func su_name_clash ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n", "    (block body () (= (g i64) (l.load (type i64) p iv)) (= (ge i64) (l.add g (i 1)))\n", "      (= (z b1) (l.eq ge (i 1))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_u2_fb ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 320))) (br c body (dn (i -1))))\n", "    (block body () (= (q ptr) (l.ptr.add p iv)) (= (w i64) (l.load (type i64) q (i 24)))\n", "      (= (z b1) (l.eq w (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 40))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_inv_gt ((b i64) (init i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64) (init i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr init)))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.gt iv (i 256))) (br c (dn (i -1)) body))\n", "    (block body () (= (w i64) (l.load (type i64) p iv)) (= (z b1) (l.eq w (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r)))\n", "  (func su_alloca_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n", "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n", "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n", "    (block body () (= (sp ptr) (l.alloca (i 8))) (= (w i64) (l.load (type i64) p iv))\n", "      (= (pi i64) (l.ptr.to.i64 sp)) (= (o i64) (l.and w pi)) (= (z b1) (l.eq o (i 0))) (br z lat hit))\n", "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n", "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n", "    (block dn ((r i64)) (ret r))))\n")
}

// Unit & IR checks for scan-loop unrolling (body var `g`/`ge` hygiene, 2x fallback, inverted `l.gt`, `l.alloca` reject).
func xaAirOptSuSelftest() any {
	pr := xaAirParseStr(xaAirOptSuStSrc())
	if alTruthy(xaAirErrP(pr)) {
		return []any{alCat("su-parse: ", alStr(alTail(pr)))}
	} else {
		m0 := alTail(pr)
		v0 := xaAirVerifyModOpts(m0, true)
		lo := xaAirOptLMod(m0)
		m := func() any { if alTruthy(xaAirErrP(lo)) { return nil }; return alTail(lo) }()
		v1 := func() any { if (m == nil) { return []any{nil, nil} }; return xaAirVerifyModOpts(m, true) }()
		fCl := func() any { if (m == nil) { return nil }; return xaAirOptLicmStFindFn(m, "su_name_clash") }()
		fU2 := func() any { if (m == nil) { return nil }; return xaAirOptLicmStFindFn(m, "su_u2_fb") }()
		fInv := func() any { if (m == nil) { return nil }; return xaAirOptLicmStFindFn(m, "su_inv_gt") }()
		fAl := func() any { if (m == nil) { return nil }; return xaAirOptLicmStFindFn(m, "su_alloca_keep") }()
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptLicmStCheck((!(alHead(v0) == nil)), "su-in-verify"),
				xaAirOptLicmStCheck((!(alHead(v1) == nil)), "su-out-verify"),
				xaAirOptLicmStCheck(
					alAnd(fCl, func() any { return (xaAirOptLoopStN(m, "su_name_clash", "l.load") == 5) }),
					"su-name-clash-u4",
				),
				xaAirOptLicmStCheck(
					alAnd(fU2, func() any { return (xaAirOptLoopStN(m, "su_u2_fb", "l.load") == 3) }),
					"su-u2-fallback",
				),
				xaAirOptLicmStCheck(
					alAnd(fInv, func() any { return (xaAirOptLoopStN(m, "su_inv_gt", "l.load") == 5) }),
					"su-inv-gt-u4",
				),
				xaAirOptLicmStCheck(
					alAnd(fAl, func() any { return (xaAirOptLoopStN(m, "su_alloca_keep", "l.load") == 1) }),
					"su-alloca-kept",
				),
			},
			nil,
		)
	}
}

// Signed 64-bit interval endpoints (`MIN64` and `MAX64`).
// local
func xaAirOptKdMin64() any {
	return -9223372036854775808
}

// local
func xaAirOptKdMax64() any {
	return 9223372036854775807
}

// Construct a normalized signed 64-bit interval `(lo . hi)`, or `nil` for unknown/top.
// local
func xaAirOptKdMk(lo any, hi any) any {
	mn := xaAirOptKdMin64()
	mx := xaAirOptKdMax64()
	if (lo > hi) {
		return nil
	} else if ((lo <= mn) && (hi >= mx)) {
		return nil
	} else {
		return alCons(func() any { if (lo < mn) { return mn }; return lo }(), func() any { if (hi > mx) { return mx }; return hi }())
	}
}

// Least upper bound (union) of two intervals.
// local
func xaAirOptKdJoin(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else {
		return xaAirOptKdMk(
			func() any { if (alHead(a) < alHead(b)) { return alHead(a) }; return alHead(b) }(),
			func() any { if (alTail(a) > alTail(b)) { return alTail(a) }; return alTail(b) }(),
		)
	}
}

// Greatest lower bound (intersection) of two intervals (for branch refinement).
// local
func xaAirOptKdMeet(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else {
		lo := func() any { if (alHead(a) > alHead(b)) { return alHead(a) }; return alHead(b) }()
		hi := func() any { if (alTail(a) < alTail(b)) { return alTail(a) }; return alTail(b) }()
		if (lo > hi) {
			return nil
		} else {
			return xaAirOptKdMk(lo, hi)
		}
	}
}

// True when interval `a` is contained in interval `b` (`a <= b` in the interval lattice).
// local
func xaAirOptKdLeP(a any, b any) any {
	if (b == nil) {
		return true
	} else if (a == nil) {
		return nil
	} else {
		return ((alHead(a) >= alHead(b)) && (alTail(a) <= alTail(b)))
	}
}

// Interval of an AIR operand under `rng-m`: integer/nil immediates are point intervals, SSA vars read `rng-m`.
// local
func xaAirOptKdOpnd(op any, rngM any) any {
	tag := xaAirVOpTag(op)
	if alEq(tag, alSym("var")) {
		return alGet(rngM, xaAirVOpArg1(op))
	} else if alEq(tag, alSym("imm-i")) {
		c := xaAirVOpArg1(op)
		if (numberp(c) && (!f64p(c))) {
			w := xaAirOptKbWrap(c)
			return alCons(w, w)
		} else {
			return nil
		}
	} else if alEq(tag, alSym("imm-nil")) {
		return alCons(7, 7)
	} else {
		return nil
	}
}

// Fast scan checking whether any block in `blocks[b..nb)` contains an `l.sdiv`/`l.udiv`/`l.srem`/`l.urem`.
// local
func xaAirOptKdHasDivInsts(insts []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		if (alEqual(op, "l.sdiv") ||
			alEqual(op, "l.udiv") ||
			alEqual(op, "l.srem") ||
			alEqual(op, "l.urem")) {
			return true
		} else {
			return xaAirOptKdHasDivInsts(insts, alWrap((i + 1)), n)
		}
	}
}

// local
func xaAirOptKdHasDivBlks(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirOptKdHasDivInsts(insts, 0, alLen(insts))) {
			return true
		} else {
			return xaAirOptKdHasDivBlks(blocks, alWrap((b + 1)), nb)
		}
	}
}

// Predecessor count map across all reachable blocks `rpo` (counting every `blk-ref`/`sw-arm` terminator target).
// local
func xaAirOptKdPredArgs(args any, blkidx any, pm any) any {
	if (args == nil) {
		return pm
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		bref := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return a
			} else if alEq(tag, alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		s := func() any { if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
		return xaAirOptKdPredArgs(
			alTail(args),
			blkidx,
			func() any { if (s == nil) { return pm }; return alPut(pm, s, alWrap((func() any { if alHas(pm, s) { return alGet(pm, s) }; return 0 }() + 1))) }(),
		)
	}
}

// local
func xaAirOptKdPreds(rpo any, blocks any, blkidx any, pm any) any {
	if (rpo == nil) {
		return pm
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, alHead(rpo)))
		return xaAirOptKdPreds(
			alTail(rpo),
			blocks,
			blkidx,
			func() any { if (term == nil) { return pm }; return xaAirOptKdPredArgs(xaAirTermArgs(term), blkidx, pm) }(),
		)
	}
}

// Apply an alist of single-predecessor branch refinements `((var . rng) ...)` onto `rng-m` (intersection).
// local
func xaAirOptKdApplyRefs(refs any, rngM any) any {
	if (refs == nil) {
		return rngM
	} else {
		e := alHead(refs)
		v := alHead(e)
		nr := xaAirOptKdMeet(alGet(rngM, v), alTail(e))
		return xaAirOptKdApplyRefs(
			alTail(refs),
			func() any { if (nr == nil) { return rngM }; return alPut(rngM, v, nr) }(),
		)
	}
}

// Binary arithmetic/bitwise/shift interval transfer function for `xa-air-opt-kd-xfer`.
// local
func xaAirOptKdBinop(opstr any, o0 any, o1 any, rngM any) any {
	ra := xaAirOptKdOpnd(o0, rngM)
	rb := xaAirOptKdOpnd(o1, rngM)
	ca := func() any { if (pairp(ra) && (alHead(ra) == alTail(ra))) { return alHead(ra) }; return nil }()
	cb := func() any { if (pairp(rb) && (alHead(rb) == alTail(rb))) { return alHead(rb) }; return nil }()
	mn := xaAirOptKdMin64()
	mx := xaAirOptKdMax64()
	if (alEqual(opstr, "l.add") || alEqual(opstr, "l.sub")) {
		if ((ra == nil) || (rb == nil)) {
			return nil
		} else {
			subP := alEqual(opstr, "l.sub")
			lo := func() any { if alTruthy(subP) { return (alHead(ra) - alTail(rb)) }; return (alHead(ra) + alHead(rb)) }()
			hi := func() any { if alTruthy(subP) { return (alTail(ra) - alHead(rb)) }; return (alTail(ra) + alTail(rb)) }()
			if ((lo >= mn) && (hi <= mx)) {
				return xaAirOptKdMk(lo, hi)
			} else {
				return nil
			}
		}
	} else if alEqual(opstr, "l.mul") {
		if ((ra == nil) || (rb == nil)) {
			return nil
		} else {
			p1 := (alHead(ra) * alHead(rb))
			p2 := (alHead(ra) * alTail(rb))
			p3 := (alTail(ra) * alHead(rb))
			p4 := (alTail(ra) * alTail(rb))
			lo := func() any {
				if (p1 < p2) {
					if (p1 < p3) {
						if (p1 < p4) {
							return p1
						} else {
							return p4
						}
					} else if (p3 < p4) {
						return p3
					} else {
						return p4
					}
				} else if (p2 < p3) {
					if (p2 < p4) {
						return p2
					} else {
						return p4
					}
				} else if (p3 < p4) {
					return p3
				} else {
					return p4
				}
			}()
			hi := func() any {
				if (p1 > p2) {
					if (p1 > p3) {
						if (p1 > p4) {
							return p1
						} else {
							return p4
						}
					} else if (p3 > p4) {
						return p3
					} else {
						return p4
					}
				} else if (p2 > p3) {
					if (p2 > p4) {
						return p2
					} else {
						return p4
					}
				} else if (p3 > p4) {
					return p3
				} else {
					return p4
				}
			}()
			if ((lo >= mn) && (hi <= mx)) {
				return xaAirOptKdMk(lo, hi)
			} else {
				return nil
			}
		}
	} else if alEqual(opstr, "l.and") {
		if ((!(cb == nil)) && (cb >= 0)) {
			return xaAirOptKdMk(
				0,
				func() any { if (pairp(ra) && (alHead(ra) >= 0) && (alTail(ra) < cb)) { return alTail(ra) }; return cb }(),
			)
		} else if ((!(ca == nil)) && (ca >= 0)) {
			return xaAirOptKdMk(
				0,
				func() any { if (pairp(rb) && (alHead(rb) >= 0) && (alTail(rb) < ca)) { return alTail(rb) }; return ca }(),
			)
		} else if ((!(cb == nil)) && (cb < 0) && pairp(ra) && (alHead(ra) >= 0)) {
			lo := (alHead(ra) - (-1 - cb))
			return xaAirOptKdMk(func() any { if (lo < 0) { return 0 }; return lo }(), alTail(ra))
		} else if ((!(ca == nil)) && (ca < 0) && pairp(rb) && (alHead(rb) >= 0)) {
			lo := (alHead(rb) - (-1 - ca))
			return xaAirOptKdMk(func() any { if (lo < 0) { return 0 }; return lo }(), alTail(rb))
		} else if (pairp(ra) && pairp(rb) && (alHead(ra) >= 0) && (alHead(rb) >= 0)) {
			return xaAirOptKdMk(
				0,
				func() any { if (alTail(ra) < alTail(rb)) { return alTail(ra) }; return alTail(rb) }(),
			)
		} else {
			return nil
		}
	} else if (alEqual(opstr, "l.shl") && (!(cb == nil)) && pairp(ra)) {
		k := xaAirOptKbShcount(cb)
		p := xaAirOptKbPow2(k)
		lo := (alHead(ra) * p)
		hi := (alTail(ra) * p)
		if ((lo >= mn) && (hi <= mx)) {
			return xaAirOptKdMk(lo, hi)
		} else {
			return nil
		}
	} else if (alEqual(opstr, "l.sar") && (!(cb == nil))) {
		k := xaAirOptKbShcount(cb)
		la := func() any { if (ra == nil) { return mn }; return alHead(ra) }()
		ha := func() any { if (ra == nil) { return mx }; return alTail(ra) }()
		return xaAirOptKdMk(xaAirOptKbSar(la, k), xaAirOptKbSar(ha, k))
	} else if (alEqual(opstr, "l.shr") && (!(cb == nil))) {
		k := xaAirOptKbShcount(cb)
		if (k == 0) {
			return ra
		} else if (pairp(ra) && (alHead(ra) >= 0)) {
			return xaAirOptKdMk(xaAirOptKbShr(alHead(ra), k), xaAirOptKbShr(alTail(ra), k))
		} else {
			return xaAirOptKdMk(0, xaAirOptKbShr(-1, k))
		}
	} else if ((alEqual(opstr, "l.or") || alEqual(opstr, "l.xor")) &&
		pairp(ra) &&
		pairp(rb) &&
		(alHead(ra) >= 0) &&
		(alHead(rb) >= 0)) {
		hm := func() any { if (alTail(ra) > alTail(rb)) { return alTail(ra) }; return alTail(rb) }()
		cv := xaAirOptKbCover(hm)
		if (cv <= mx) {
			return xaAirOptKdMk(
				func() any { if alEqual(opstr, "l.or") { return func() any { if (alHead(ra) > alHead(rb)) { return alHead(ra) }; return alHead(rb) }() }; return 0 }(),
				cv,
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Static truth ('true, 'false, or nil) of signed comparison `ra op rb`.
// local
func xaAirOptKdCmpEval(opstr any, ra any, rb any) any {
	if ((ra == nil) || (rb == nil)) {
		return nil
	} else {
		la := alHead(ra)
		ha := alTail(ra)
		lb := alHead(rb)
		hb := alTail(rb)
		if alEqual(opstr, "l.lt") {
			if (ha < lb) {
				return alSym("true")
			} else if (la >= hb) {
				return alSym("false")
			} else {
				return nil
			}
		} else if alEqual(opstr, "l.le") {
			if (ha <= lb) {
				return alSym("true")
			} else if (la > hb) {
				return alSym("false")
			} else {
				return nil
			}
		} else if alEqual(opstr, "l.gt") {
			if (la > hb) {
				return alSym("true")
			} else if (ha <= lb) {
				return alSym("false")
			} else {
				return nil
			}
		} else if alEqual(opstr, "l.ge") {
			if (la >= hb) {
				return alSym("true")
			} else if (ha < lb) {
				return alSym("false")
			} else {
				return nil
			}
		} else if alEqual(opstr, "l.eq") {
			if ((la == ha) && (lb == hb) && (la == lb)) {
				return alSym("true")
			} else if ((ha < lb) || (hb < la)) {
				return alSym("false")
			} else {
				return nil
			}
		} else if alEqual(opstr, "l.ne") {
			if ((ha < lb) || (hb < la)) {
				return alSym("true")
			} else if ((la == ha) && (lb == hb) && (la == lb)) {
				return alSym("false")
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Flip a comparison opcode when swapping operands (`k op v` -> `v flip(op) k`).
// local
func xaAirOptKdFlipCmp(opstr any) any {
	if alEqual(opstr, "l.lt") {
		return "l.gt"
	} else if alEqual(opstr, "l.le") {
		return "l.ge"
	} else if alEqual(opstr, "l.gt") {
		return "l.lt"
	} else if alEqual(opstr, "l.ge") {
		return "l.le"
	} else {
		return opstr
	}
}

// Compute `(true-rng . false-rng)` bounds on variable `v` implied by `v op k`.
// local
func xaAirOptKdCmpBounds(opstr any, k any) any {
	mn := xaAirOptKdMin64()
	mx := xaAirOptKdMax64()
	if alEqual(opstr, "l.lt") {
		return alCons(func() any { if (k > mn) { return xaAirOptKdMk(mn, (k - 1)) }; return nil }(), xaAirOptKdMk(k, mx))
	} else if alEqual(opstr, "l.le") {
		return alCons(xaAirOptKdMk(mn, k), func() any { if (k < mx) { return xaAirOptKdMk((k + 1), mx) }; return nil }())
	} else if alEqual(opstr, "l.gt") {
		return alCons(func() any { if (k < mx) { return xaAirOptKdMk((k + 1), mx) }; return nil }(), xaAirOptKdMk(mn, k))
	} else if alEqual(opstr, "l.ge") {
		return alCons(xaAirOptKdMk(k, mx), func() any { if (k > mn) { return xaAirOptKdMk(mn, (k - 1)) }; return nil }())
	} else if alEqual(opstr, "l.eq") {
		return alCons(alCons(k, k), nil)
	} else if alEqual(opstr, "l.ne") {
		return alCons(nil, alCons(k, k))
	} else {
		return alCons(nil, nil)
	}
}

// Check whether `(l.sub a p)` is the exact non-negative remainder `a - trunc(a / b) * b` with `a >= 0, b >= 1`.
// local
func xaAirOptKdRemRng(a any, p any, mulM any, divM any) any {
	if (!(alEq(xaAirVOpTag(p), alSym("var")))) {
		return nil
	} else {
		mp := alGet(mulM, xaAirVOpArg1(p))
		if (mp == nil) {
			return nil
		} else {
			x := alHead(mp)
			y := alTail(mp)
			dx := func() any { if alEq(xaAirVOpTag(x), alSym("var")) { return alGet(divM, xaAirVOpArg1(x)) }; return nil }()
			dy := func() any { if ((dx == nil) && alEq(xaAirVOpTag(y), alSym("var"))) { return alGet(divM, xaAirVOpArg1(y)) }; return nil }()
			de := func() any { if (!(dx == nil)) { return dx }; return dy }()
			bop := func() any { if (!(dx == nil)) { return y }; return x }()
			if ((!(de == nil)) && alEqual(a, nth(0, de)) && alEqual(bop, nth(1, de))) {
				return xaAirOptKdMk(0, (nth(2, de) - 1))
			} else {
				return nil
			}
		}
	}
}

// True when the FIRST matching `key` entry in `attrs` enables boolean flag `key` (exact first-entry
// lookup matching backend `xa-be-{x64,a64}-attr-flag-p` so `(attr tag0 nil) (attr tag0 t)` returns nil).
func xaAirOptKdAttrTrueP(attrs any, key any) any {
	if (!pairp(attrs)) {
		return nil
	} else {
		a := alHead(attrs)
		if (pairp(a) && alEqual(alStr(alHead(a)), key)) {
			return (pairp(alTail(a)) && (!(alHead(alTail(a)) == nil)))
		} else if ((!pairp(a)) && alEqual(alStr(a), key)) {
			return true
		} else {
			return xaAirOptKdAttrTrueP(alTail(attrs), key)
		}
	}
}

// Step one instruction in block `b`, updating state vec:
//   0: rng-m (global def ranges)  1: loc-rng (with block refs)  2: fold-m  3: cmp-m
//   4: vbits-m (word -> alias vars: l.val.bits src & l.fix.word tag0 dsts)  5: div-m  6: mul-m  7: div-rw-m
// local
func xaAirOptKdAddAlias(m any, k any, v any) any {
	return alPut(m, k, alCons(v, alGet(m, k)))
}

// local
func xaAirOptKdAddRefAliases(as any, r any, acc any) any {
	if (as == nil) {
		return acc
	} else {
		return xaAirOptKdAddRefAliases(alTail(as), r, alCons(alCons(alHead(as), r), acc))
	}
}

// local
func xaAirOptKdStepInst(ins any, valtbl any, st any) any {
	dsts := xaAirInstDsts(ins)
	dn := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
	dty := func() any { if (dn == nil) { return "" }; return alStr(xaAirVDstType(alHead(dsts))) }()
	opstr := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	rngM := alVecRef(st, 0)
	locRng := alVecRef(st, 1)
	foldM := alVecRef(st, 2)
	cmpM := alVecRef(st, 3)
	vbitsM := alVecRef(st, 4)
	divM := alVecRef(st, 5)
	mulM := alVecRef(st, 6)
	divRwM := alVecRef(st, 7)
	if (dn == nil) {
		return st
	} else if (alEqual(dty, "b1") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		(alEqual(opstr, "l.lt") ||
			alEqual(opstr, "l.le") ||
			alEqual(opstr, "l.gt") ||
			alEqual(opstr, "l.ge") ||
			alEqual(opstr, "l.eq") ||
			alEqual(opstr, "l.ne")) &&
		alTruthy(func() any {
			t0 := alStr(xaAirVOpType(nth(0, args), valtbl))
			t1 := alStr(xaAirVOpType(nth(1, args), valtbl))
			return ((alEqual(t0, "i64") || alEqual(t0, "val")) && (alEqual(t1, "i64") || alEqual(t1, "val")))
		}())) {
		a0 := nth(0, args)
		a1 := nth(1, args)
		ra := xaAirOptKdOpnd(a0, locRng)
		rb := xaAirOptKdOpnd(a1, locRng)
		tv := xaAirOptKdCmpEval(opstr, ra, rb)
		nf := func() any { if (tv == nil) { return foldM }; return alPut(foldM, dn, tv) }()
		nc := alPut(cmpM, dn, []any{opstr, a0, a1})
		return []any{rngM, locRng, nf, nc, vbitsM, divM, mulM, divRwM}
	} else if (alEqual(dty, "i64") &&
		(alEqual(opstr, "l.sdiv") || alEqual(opstr, "l.udiv")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEqual(alStr(xaAirVOpType(nth(0, args), valtbl)), "i64")) {
		a0 := nth(0, args)
		a1 := nth(1, args)
		ra := xaAirOptKdOpnd(a0, locRng)
		rb := xaAirOptKdOpnd(a1, locRng)
		if (pairp(ra) && pairp(rb) && (alHead(ra) >= 0) && (alHead(rb) >= 1)) {
			qr := xaAirOptKdMk(alDiv(alHead(ra), alTail(rb)), alDiv(alTail(ra), alHead(rb)))
			u32P := ((alTail(ra) <= 4294967295) && (alTail(rb) <= 4294967295))
			nr0 := func() any { if (qr == nil) { return rngM }; return alPut(rngM, dn, qr) }()
			nr1 := func() any { if (qr == nil) { return locRng }; return alPut(locRng, dn, qr) }()
			return []any{
				nr0,
				nr1,
				foldM,
				cmpM,
				vbitsM,
				alPut(divM, dn, []any{a0, a1, alTail(rb)}),
				mulM,
				alPut(divRwM, dn, xaAirOptKdDrw(opstr, u32P, ra, rb, dn, valtbl)),
			}
		} else {
			return st
		}
	} else if (alEqual(dty, "i64") &&
		(alEqual(opstr, "l.srem") || alEqual(opstr, "l.urem")) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEqual(alStr(xaAirVOpType(nth(0, args), valtbl)), "i64")) {
		return xaAirOptKdRemSt(
			st,
			dn,
			opstr,
			xaAirOptKdOpnd(nth(0, args), locRng),
			xaAirOptKdOpnd(nth(1, args), locRng),
			valtbl,
		)
	} else if (alEqual(dty, "i64") || alEqual(dty, "val")) {
		remR := func() any { if (alEqual(opstr, "l.sub") && pairp(args) && pairp(alTail(args))) { return xaAirOptKdRemRng(nth(0, args), nth(1, args), mulM, divM) }; return nil }()
		rv := func() any {
			if (!(remR == nil)) {
				return remR
			} else if (pairp(args) && pairp(alTail(args)) && alTruthy(xaAirOptLBinOpP(opstr))) {
				return xaAirOptKdBinop(opstr, nth(0, args), nth(1, args), locRng)
			} else if (alEqual(opstr, "l.val.bits") || alEqual(opstr, "h.refine")) {
				return xaAirOptKdOpnd(alHead(args), locRng)
			} else if alEqual(opstr, "l.fix.word") {
				r0 := xaAirOptKdOpnd(alHead(args), locRng)
				if (r0 == nil) {
					return nil
				} else if alTruthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")) {
					return r0
				} else if (alHead(r0) >= 0) {
					lo := (alHead(r0) - 7)
					return xaAirOptKdMk(func() any { if (lo < 0) { return 0 }; return lo }(), alTail(r0))
				} else {
					return nil
				}
			} else if (alEqual(opstr, "h.const") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) &&
				alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(args))))) {
				w := (8 * xaAirVOpArg1(alHead(args)))
				return alCons(w, w)
			} else if (alEqual(opstr, "l.zext") && pairp(args) && pairp(alTail(args))) {
				w := xaAirOptKbWidth(xaAirVOpType(nth(1, args), valtbl))
				if (w > 0) {
					return xaAirOptKdMk(0, (xaAirOptKbPow2(w) - 1))
				} else {
					return nil
				}
			} else if (alEqual(opstr, "l.select") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				pairp(alTail(alTail(args)))) {
				cv := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("var")) { return alGet(foldM, xaAirVOpArg1(alHead(args))) }; return nil }()
				if alEq(cv, alSym("true")) {
					return xaAirOptKdOpnd(nth(1, args), locRng)
				} else if alEq(cv, alSym("false")) {
					return xaAirOptKdOpnd(nth(2, args), locRng)
				} else {
					return xaAirOptKdJoin(xaAirOptKdOpnd(nth(1, args), locRng), xaAirOptKdOpnd(nth(2, args), locRng))
				}
			} else {
				return nil
			}
		}()
		nvb := func() any {
			if (alEqual(opstr, "l.val.bits") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return xaAirOptKdAddAlias(vbitsM, dn, xaAirVOpArg1(alHead(args)))
			} else if (alEqual(opstr, "l.fix.word") &&
				alTruthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")) &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return xaAirOptKdAddAlias(vbitsM, xaAirVOpArg1(alHead(args)), dn)
			} else {
				return vbitsM
			}
		}()
		nmul := func() any {
			if (alEqual(opstr, "l.mul") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				((alEq(xaAirVOpTag(nth(0, args)), alSym("var")) && alHas(divM, xaAirVOpArg1(nth(0, args)))) ||
					(alEq(xaAirVOpTag(nth(1, args)), alSym("var")) && alHas(divM, xaAirVOpArg1(nth(1, args)))))) {
				return alPut(mulM, dn, alCons(nth(0, args), nth(1, args)))
			} else {
				return mulM
			}
		}()
		nr0 := func() any { if (rv == nil) { return rngM }; return alPut(rngM, dn, rv) }()
		nr1 := func() any { if (rv == nil) { return locRng }; return alPut(locRng, dn, rv) }()
		return []any{nr0, nr1, foldM, cmpM, nvb, divM, nmul, divRwM}
	} else {
		return st
	}
}

// Walk all instructions of one block.
// local
func xaAirOptKdInsts(insts []any, i int64, n int64, valtbl any, st any) any {
	if (i >= n) {
		return st
	} else {
		return xaAirOptKdInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			xaAirOptKdStepInst(alVecRef(insts, i), valtbl, st),
		)
	}
}

// Evaluate edge argument intervals under `loc-rng` (returns list of intervals, or `'top` if all nil).
// local
func xaAirOptKdArgRngs(args any, locRng any, acc any, any_2 any) any {
	if (args == nil) {
		if alTruthy(any_2) {
			return reverse(acc)
		} else {
			return alSym("top")
		}
	} else {
		r := xaAirOptKdOpnd(alHead(args), locRng)
		return xaAirOptKdArgRngs(
			alTail(args),
			locRng,
			alCons(r, acc),
			alOr(any_2, func() any { return (!(r == nil)) }),
		)
	}
}

// Record one outgoing edge `bref` from block at RPO rank `r` into `pend-m` (forward) or `bpend-m` (back),
// and propagate single-predecessor branch refinements `srefs` into `ref-m`. Returns `(pend-m bpend-m ref-m)`.
// local
func xaAirOptKdRecordEdge(bref any, r any, rn any, blkidx any, predM any, backM any, specM any, blocks any, locRng any, srefs any, pendM any, bpendM any, refM any) any {
	s := func() any { if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
	if (s == nil) {
		return []any{pendM, bpendM, refM}
	} else {
		rs := xaAirOptRnGet(rn, s)
		args := xaAirVOpArg2(bref)
		evs := func() any { if (args == nil) { return nil }; return xaAirOptKdArgRngs(args, locRng, nil, nil) }()
		if ((rs == nil) || (rs <= r)) {
			return []any{pendM, alPut(bpendM, s, alCons(evs, alGet(bpendM, s))), refM}
		} else {
			sblk := alVecRef(blocks, s)
			canRef := ((func() any { if alHas(predM, s) { return alGet(predM, s) }; return 0 }() == 1) &&
				(!(alHas(backM, s))) &&
				(!(alHas(specM, s))) &&
				(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(sblk), "handler")))))
			nref := func() any { if (alTruthy(canRef) && (!(srefs == nil))) { return alPut(refM, s, srefs) }; return refM }()
			return []any{alPut(pendM, s, alCons(evs, alGet(pendM, s))), bpendM, nref}
		}
	}
}

// Compute `(t-refs . f-refs)` from branch condition `c` under `cmp-m`, `vbits-m`, and `loc-rng`.
// Single orientation choice ensures `(v, k, nop)` never mixes operands when both sides have point ranges.
// local
func xaAirOptKdBrRefs(c any, cmpM any, vbitsM any, locRng any, curRefs any) any {
	ce := func() any { if alEq(xaAirVOpTag(c), alSym("var")) { return alGet(cmpM, xaAirVOpArg1(c)) }; return nil }()
	if (ce == nil) {
		return alCons(curRefs, curRefs)
	} else {
		op := nth(0, ce)
		a0 := nth(1, ce)
		a1 := nth(2, ce)
		r0 := xaAirOptKdOpnd(a0, locRng)
		r1 := xaAirOptKdOpnd(a1, locRng)
		c0 := func() any { if (pairp(r0) && (alHead(r0) == alTail(r0))) { return alHead(r0) }; return nil }()
		c1 := func() any { if (pairp(r1) && (alHead(r1) == alTail(r1))) { return alHead(r1) }; return nil }()
		orient := func() any {
			if (alEq(xaAirVOpTag(a0), alSym("var")) && (!(c1 == nil))) {
				return []any{xaAirVOpArg1(a0), c1, op}
			} else if (alEq(xaAirVOpTag(a1), alSym("var")) && (!(c0 == nil))) {
				return []any{xaAirVOpArg1(a1), c0, xaAirOptKdFlipCmp(op)}
			} else {
				return nil
			}
		}()
		if (orient == nil) {
			return alCons(curRefs, curRefs)
		} else {
			v := nth(0, orient)
			k := nth(1, orient)
			nop := nth(2, orient)
			bs := xaAirOptKdCmpBounds(nop, k)
			tr := alHead(bs)
			fr := alTail(bs)
			vb := alGet(vbitsM, v)
			trs0 := func() any { if (tr == nil) { return curRefs }; return alCons(alCons(v, tr), curRefs) }()
			trs := func() any { if ((!(tr == nil)) && (!(vb == nil))) { return xaAirOptKdAddRefAliases(vb, tr, trs0) }; return trs0 }()
			frs0 := func() any { if (fr == nil) { return curRefs }; return alCons(alCons(v, fr), curRefs) }()
			frs := func() any { if ((!(fr == nil)) && (!(vb == nil))) { return xaAirOptKdAddRefAliases(vb, fr, frs0) }; return frs0 }()
			return alCons(trs, frs)
		}
	}
}

// Record all live outgoing edges of `term`.
// local
func xaAirOptKdEdgesAll(args any, r any, rn any, blkidx any, predM any, backM any, specM any, blocks any, locRng any, curRefs any, pendM any, bpendM any, refM any) any {
	if (args == nil) {
		return []any{pendM, bpendM, refM}
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		bref := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return a
			} else if alEq(tag, alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		er := func() any {
			if (bref == nil) {
				return []any{pendM, bpendM, refM}
			} else {
				return xaAirOptKdRecordEdge(
					bref,
					r,
					rn,
					blkidx,
					predM,
					backM,
					specM,
					blocks,
					locRng,
					curRefs,
					pendM,
					bpendM,
					refM,
				)
			}
		}()
		return xaAirOptKdEdgesAll(
			alTail(args),
			r,
			rn,
			blkidx,
			predM,
			backM,
			specM,
			blocks,
			locRng,
			curRefs,
			nth(0, er),
			nth(1, er),
			nth(2, er),
		)
	}
}

// local
func xaAirOptKdEdges(term any, r any, rn any, blkidx any, predM any, backM any, specM any, blocks any, locRng any, foldM any, cmpM any, vbitsM any, curRefs any, pendM any, bpendM any, refM any) any {
	if (term == nil) {
		return []any{pendM, bpendM, refM}
	} else {
		op := alStr(xaAirTermOp(term))
		args := xaAirTermArgs(term)
		if (alEqual(op, "br") && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
			cv := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("var")) { return alGet(foldM, xaAirVOpArg1(alHead(args))) }; return nil }()
			if alEq(cv, alSym("true")) {
				return xaAirOptKdRecordEdge(
					nth(1, args),
					r,
					rn,
					blkidx,
					predM,
					backM,
					specM,
					blocks,
					locRng,
					curRefs,
					pendM,
					bpendM,
					refM,
				)
			} else if alEq(cv, alSym("false")) {
				return xaAirOptKdRecordEdge(
					nth(2, args),
					r,
					rn,
					blkidx,
					predM,
					backM,
					specM,
					blocks,
					locRng,
					curRefs,
					pendM,
					bpendM,
					refM,
				)
			} else {
				brs := xaAirOptKdBrRefs(alHead(args), cmpM, vbitsM, locRng, curRefs)
				tloc := xaAirOptKdApplyRefs(alHead(brs), locRng)
				floc := xaAirOptKdApplyRefs(alTail(brs), locRng)
				e1 := xaAirOptKdRecordEdge(
					nth(1, args),
					r,
					rn,
					blkidx,
					predM,
					backM,
					specM,
					blocks,
					tloc,
					alHead(brs),
					pendM,
					bpendM,
					refM,
				)
				return xaAirOptKdRecordEdge(
					nth(2, args),
					r,
					rn,
					blkidx,
					predM,
					backM,
					specM,
					blocks,
					floc,
					alTail(brs),
					nth(0, e1),
					nth(1, e1),
					nth(2, e1),
				)
			}
		} else {
			return xaAirOptKdEdgesAll(
				args,
				r,
				rn,
				blkidx,
				predM,
				backM,
				specM,
				blocks,
				locRng,
				curRefs,
				pendM,
				bpendM,
				refM,
			)
		}
	}
}

// Join incoming edge argument tuples `edges` into one list of intervals per block parameter.
// local
func xaAirOptKdJoinCol(edges any, acc any) any {
	if (edges == nil) {
		return acc
	} else if (acc == nil) {
		return nil
	} else {
		return xaAirOptKdJoinCol(alTail(edges), xaAirOptKdJoin(acc, alHead(alHead(edges))))
	}
}

// local
func xaAirOptKdJoinEdges(params any, edges any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		j := func() any { if (edges == nil) { return nil }; return xaAirOptKdJoinCol(alTail(edges), alHead(alHead(edges))) }()
		return xaAirOptKdJoinEdges(
			alTail(params),
			func() any { if (edges == nil) { return nil }; return xaAirOptKbTails(edges, nil) }(),
			alCons(j, acc),
		)
	}
}

// Bind a list of parameter intervals `pvals` into `rng-m`.
// local
func xaAirOptKdBindParams(params any, pvals any, rngM any) any {
	if ((params == nil) || (pvals == nil)) {
		return rngM
	} else {
		v := alHead(pvals)
		return xaAirOptKdBindParams(
			alTail(params),
			alTail(pvals),
			func() any { if (v == nil) { return rngM }; return alPut(rngM, xaAirVParamName(alHead(params)), v) }(),
		)
	}
}

// Single RPO walk for `xa-air-opt-kd-fn`; returns `(rng-m fold-m div-rw-m live-m seen-hdr-m bpend-m pend-m)`.
// local
func xaAirOptKdWalk(rpo any, blocks any, blkidx any, rn any, valtbl any, predM any, backM any, specM any, hdrInM any, st any, pendM any, bpendM any, refM any, liveM any, seenHdrM any) any {
	if (rpo == nil) {
		return []any{alVecRef(st, 0), alVecRef(st, 2), alVecRef(st, 7), liveM, seenHdrM, bpendM, pendM}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		edges := alGet(pendM, b)
		seeded0 := ((b == 0) && alHas(hdrInM, 0))
		special := alOr(
			((b == 0) && (!alTruthy(seeded0))),
			func() any {
				return alOr(alHas(specM, b), func() any { return xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler") })
			},
		)
		isHdr := ((!alTruthy(special)) && alHas(backM, b))
		if ((!alTruthy(special)) && (!alTruthy(seeded0)) && (edges == nil) && (!alTruthy(isHdr))) {
			return xaAirOptKdWalk(
				alTail(rpo),
				blocks,
				blkidx,
				rn,
				valtbl,
				predM,
				backM,
				specM,
				hdrInM,
				st,
				pendM,
				bpendM,
				refM,
				liveM,
				seenHdrM,
			)
		} else {
			params := xaAirBlkParams(blk)
			pvals := func() any {
				if (params == nil) {
					return nil
				} else if alTruthy(special) {
					return nil
				} else if ((alTruthy(isHdr) || alTruthy(seeded0)) && alHas(hdrInM, b)) {
					return alGet(hdrInM, b)
				} else if ((edges == nil) || alTruthy(xaAirOptKbAnyTopP(edges))) {
					return nil
				} else {
					return xaAirOptKdJoinEdges(params, edges, nil)
				}
			}()
			nseen := func() any { if alTruthy(isHdr) { return alPut(seenHdrM, b, pvals) }; return seenHdrM }()
			rng1 := xaAirOptKdBindParams(params, pvals, alVecRef(st, 0))
			curRefs := alGet(refM, b)
			loc1 := xaAirOptKdApplyRefs(curRefs, rng1)
			st0 := []any{
				rng1,
				loc1,
				alVecRef(st, 2),
				alVecRef(st, 3),
				alVecRef(st, 4),
				alVecRef(st, 5),
				alVecRef(st, 6),
				alVecRef(st, 7),
			}
			insts := xaAirBlkInsts(blk)
			st1 := xaAirOptKdInsts(insts, 0, alLen(insts), valtbl, st0)
			er := xaAirOptKdEdges(
				xaAirBlkTerm(blk),
				xaAirOptRnGet(rn, b),
				rn,
				blkidx,
				predM,
				backM,
				specM,
				blocks,
				alVecRef(st1, 1),
				alVecRef(st1, 2),
				alVecRef(st1, 3),
				alVecRef(st1, 4),
				curRefs,
				pendM,
				bpendM,
				refM,
			)
			return xaAirOptKdWalk(
				alTail(rpo),
				blocks,
				blkidx,
				rn,
				valtbl,
				predM,
				backM,
				specM,
				hdrInM,
				st1,
				nth(0, er),
				nth(1, er),
				nth(2, er),
				alPut(liveM, b, true),
				nseen,
			)
		}
	}
}

// Widen one header parameter from `old` to `joined` at pass `step` (1..3: exact join so multi-mode FSMs wake up,
// 4..5: widen moving ends keeping >=0, 6+: top).
// local
func xaAirOptKdWidenOne(old any, j any, step int64) any {
	if alTruthy(xaAirOptKdLeP(j, old)) {
		return old
	} else if ((j == nil) || (step >= 6)) {
		return nil
	} else if ((old == nil) || (step <= 3)) {
		return j
	} else {
		nlo := func() any {
			if (alHead(j) >= alHead(old)) {
				return alHead(old)
			} else if (alHead(j) >= 0) {
				return 0
			} else {
				return xaAirOptKdMin64()
			}
		}()
		nhi := func() any { if (alTail(j) <= alTail(old)) { return alTail(old) }; return xaAirOptKdMax64() }()
		return xaAirOptKdMk(nlo, nhi)
	}
}

// Check whether all parameters of one header converged (`joined <= seed`), building widened tuple if not.
// local
func xaAirOptKdCheckHdrPs(params any, seed any, bvals any, step int64, acc any, ok any) any {
	if (params == nil) {
		return alCons(ok, reverse(acc))
	} else {
		s0 := func() any { if pairp(seed) { return alHead(seed) }; return nil }()
		j0 := func() any { if pairp(bvals) { return xaAirOptKdJoin(s0, alHead(bvals)) }; return s0 }()
		ok1 := alAnd(ok, func() any { return xaAirOptKdLeP(j0, s0) })
		w := xaAirOptKdWidenOne(s0, j0, step)
		return xaAirOptKdCheckHdrPs(
			alTail(params),
			func() any { if pairp(seed) { return alTail(seed) }; return nil }(),
			func() any { if pairp(bvals) { return alTail(bvals) }; return nil }(),
			step,
			alCons(w, acc),
			ok1,
		)
	}
}

// Verify all loop headers in `hdrs` against ALL incoming edges (forward `pend-m`, back `bpend-m`, and
// entry seed `entry-seed` when `h == 0`); returns `(all-ok . next-hdr-m)`.
// local
func xaAirOptKdCheckHdrs(hdrs any, blocks any, seenHdrM any, bpendM any, pendM any, entrySeed any, step int64, nextM any, ok any) any {
	if (hdrs == nil) {
		return alCons(ok, nextM)
	} else {
		h := alHead(hdrs)
		blk := alVecRef(blocks, h)
		params := xaAirBlkParams(blk)
		fedges := alGet(pendM, h)
		bedges := alGet(bpendM, h)
		all0 := xaAppendFast(fedges, bedges)
		allEdges := func() any { if ((h == 0) && (!(entrySeed == nil))) { return alCons(entrySeed, all0) }; return all0 }()
		if ((params == nil) || (allEdges == nil)) {
			return xaAirOptKdCheckHdrs(alTail(hdrs), blocks, seenHdrM, bpendM, pendM, entrySeed, step, nextM, ok)
		} else if alTruthy(xaAirOptKbAnyTopP(allEdges)) {
			seed := alGet(seenHdrM, h)
			allTop := xaAirOptKdAllNilP(seed)
			zeros := xaAirOptKdNils(params, nil)
			return xaAirOptKdCheckHdrs(
				alTail(hdrs),
				blocks,
				seenHdrM,
				bpendM,
				pendM,
				entrySeed,
				step,
				alPut(nextM, h, zeros),
				alAnd(ok, func() any { return allTop }),
			)
		} else {
			seed := alGet(seenHdrM, h)
			aj := xaAirOptKdJoinEdges(params, allEdges, nil)
			cr := xaAirOptKdCheckHdrPs(params, seed, aj, step, nil, true)
			return xaAirOptKdCheckHdrs(
				alTail(hdrs),
				blocks,
				seenHdrM,
				bpendM,
				pendM,
				entrySeed,
				step,
				alPut(nextM, h, alTail(cr)),
				alAnd(ok, func() any { return alHead(cr) }),
			)
		}
	}
}

// local
func xaAirOptKdAllNilP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!(alHead(xs) == nil)) {
		return nil
	} else {
		return xaAirOptKdAllNilP(alTail(xs))
	}
}

// local
func xaAirOptKdNils(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirOptKdNils(alTail(xs), alCons(nil, acc))
	}
}

// Bounded fixed-point driver (up to 9 walks; returns nil conservatively if any header does not reach a
// verified post-fixed-point across all forward, back, and entry-seed edges).
// local
func xaAirOptKdFp(rpo any, blocks any, blkidx any, rn any, valtbl any, predM any, backM any, specM any, entrySeed any, hdrInM any, step int64) any {
	st0 := []any{
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	}
	wr := xaAirOptKdWalk(
		rpo,
		blocks,
		blkidx,
		rn,
		valtbl,
		predM,
		backM,
		specM,
		hdrInM,
		st0,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
	if (alLen(backM) == 0) {
		return wr
	} else {
		initM := func() any { if (entrySeed == nil) { return map[any]any{} }; return alPut(map[any]any{}, 0, entrySeed) }()
		cr := xaAirOptKdCheckHdrs(
			mapKeys(backM),
			blocks,
			nth(4, wr),
			nth(5, wr),
			nth(6, wr),
			entrySeed,
			step,
			initM,
			true,
		)
		if alTruthy(alHead(cr)) {
			return wr
		} else if (step >= 9) {
			return nil
		} else {
			return xaAirOptKdFp(
				rpo,
				blocks,
				blkidx,
				rn,
				valtbl,
				predM,
				backM,
				specM,
				entrySeed,
				alTail(cr),
				alWrap((step + 1)),
			)
		}
	}
}

// Rewrite instructions of one live block from verified `xa-air-opt-kd-fp` output.
// local
func xaAirOptKdRwInsts(insts []any, i int64, n int64, rngM any, foldM any, divRwM any, acc any, chg any) any {
	if (i >= n) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		dn := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		opstr := alStr(xaAirInstOp(ins))
		tv := func() any { if (dn == nil) { return nil }; return alGet(foldM, dn) }()
		drw := func() any { if (dn == nil) { return nil }; return alGet(divRwM, dn) }()
		rv := func() any { if (dn == nil) { return nil }; return alGet(rngM, dn) }()
		nins := func() any {
			if (dn == nil) {
				return nil
			} else if (!(tv == nil)) {
				return xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), xaAirInstAttrs(ins), alEq(tv, alSym("true")))
			} else if (!(drw == nil)) {
				return xaAirOptKdDivRw(ins, opstr, drw)
			} else if (alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				pairp(rv) &&
				(alHead(rv) == alTail(rv)) &&
				alTruthy(xaAirLFixnumFits(alHead(rv))) &&
				(alTruthy(xaAirOptKbIntOpP(opstr)) || alEqual(opstr, "l.val.bits")) &&
				(!(alTruthy(xaAirOptKbConstFormP(ins, alHead(rv)))))) {
				return xaAirMkInst(
					dsts,
					"l.add",
					[]any{[]any{alSym("imm-i"), alHead(rv)}, []any{alSym("imm-i"), 0}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					nil,
				)
			} else {
				return nil
			}
		}()
		return xaAirOptKdRwInsts(
			insts,
			alWrap((i + 1)),
			n,
			rngM,
			foldM,
			divRwM,
			func() any { if pairp(nins) { return xaAppendFast(nins, acc) }; return alCons(func() any { if (nins == nil) { return ins }; return nins }(), acc) }(),
			alOr(chg, func() any { return (!(nins == nil)) }),
		)
	}
}

// local
func xaAirOptKdRwBlks(rpo any, blocks any, liveM any, rngM any, foldM any, divRwM any, blksM any, folded any) any {
	if (rpo == nil) {
		return alCons(blksM, folded)
	} else {
		b := alHead(rpo)
		if (!(alHas(liveM, b))) {
			return xaAirOptKdRwBlks(alTail(rpo), blocks, liveM, rngM, foldM, divRwM, blksM, folded)
		} else {
			blk := alVecRef(blocks, b)
			insts := xaAirBlkInsts(blk)
			ni := xaAirOptKdRwInsts(insts, 0, alLen(insts), rngM, foldM, divRwM, nil, nil)
			term := xaAirBlkTerm(blk)
			nterm := xaAirOptCfoldTerm(term, foldM)
			tchg := (!(alEq(nterm, term)))
			return xaAirOptKdRwBlks(
				alTail(rpo),
				blocks,
				liveM,
				rngM,
				foldM,
				divRwM,
				func() any {
					if ((ni == nil) && (!alTruthy(tchg))) {
						return blksM
					} else {
						return alPut(blksM, b, xaAirMkBlk(
							xaAirBlkId(blk),
							xaAirBlkName(blk),
							xaAirBlkParams(blk),
							func() any { if (ni == nil) { return insts }; return ni }(),
							nterm,
							xaAirBlkAttrs(blk),
						))
					}
				}(),
				alOr(folded, func() any { return tchg }),
			)
		}
	}
}

// Public entry: range-aware division narrowing + floor-div sign-adjust folding + branch-refined constant folding.
// Optional `entry-seed` (list of initial parameter intervals for verified non-escaping `mod-local` functions) seeds block 0.
func xaAirOptKdFnSeeded(fn any, entrySeed any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb == 0) ||
		((!(alTruthy(xaAirOptKdHasDivBlks(blocks, 0, nb)))) &&
			((entrySeed == nil) || (!alTruthy(xaAirOptLoopEnabledP(fn))) || (nb > 128)))) {
		return fn
	} else {
		valtbl := xaAirFnValtbl(fn)
		blkidx := xaAirFnBlkidx(fn)
		hasHnd := xaAirOptHasHandlerP(blocks, 0, nb)
		rr := xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd)
		rpo := alHead(rr)
		rn := alTail(rr)
		backM := xaAirOptKbBack(rpo, blocks, rn, blkidx, map[any]any{})
		specM := xaAirOptKbSpecScan(rpo, blocks, blkidx, map[any]any{})
		predM := xaAirOptKdPreds(rpo, blocks, blkidx, map[any]any{})
		hdr0 := func() any { if (entrySeed == nil) { return map[any]any{} }; return alPut(map[any]any{}, 0, entrySeed) }()
		wr := xaAirOptKdFp(rpo, blocks, blkidx, rn, valtbl, predM, backM, specM, entrySeed, hdr0, 1)
		if ((wr == nil) || ((entrySeed == nil) && (alLen(nth(1, wr)) == 0) && (alLen(nth(2, wr)) == 0))) {
			return fn
		} else {
			rw := xaAirOptKdRwBlks(
				rpo,
				blocks,
				nth(3, wr),
				nth(0, wr),
				nth(1, wr),
				nth(2, wr),
				map[any]any{},
				nil,
			)
			if (alLen(alHead(rw)) == 0) {
				return fn
			} else if alTruthy(alTail(rw)) {
				return xaAirOptLCfgDce(xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0, nb, alHead(rw), nil), blkidx))
			} else {
				return xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0, nb, alHead(rw), nil), blkidx)
			}
		}
	}
}

func xaAirOptKdFn(fn any) any {
	return xaAirOptKdFnSeeded(fn, nil)
}

// Match constant multipliers `2^k - 1` (`sub`), `2^k + 1` (`add`), or `(2^k - 1) * 8` (`sub8`) for `k in 2..16`.
func xaAirOptLMulKShape(c any) any {
	if ((!numberp(c)) || f64p(c) || (c <= 2) || (c > 524280)) {
		return nil
	} else if alTruthy(func() any {
		k := xaAirOptPow2Exp((c + 1))
		return ((k >= 2) && (k <= 16))
	}()) {
		return []any{alSym("sub"), xaAirOptPow2Exp((c + 1))}
	} else if alTruthy(func() any {
		k := xaAirOptPow2Exp((c - 1))
		return ((k >= 2) && (k <= 16))
	}()) {
		return []any{alSym("add"), xaAirOptPow2Exp((c - 1))}
	} else if ((alMod(c, 8) == 0) &&
		alTruthy(func() any {
			k := xaAirOptPow2Exp((alDiv(c, 8) + 1))
			return ((k >= 2) && (k <= 16))
		}())) {
		return []any{alSym("sub8"), xaAirOptPow2Exp((alDiv(c, 8) + 1))}
	} else {
		return nil
	}
}

// Match `l.mul` by `2^k +/- 1` or tagged `(l.sar tag0_y 3) * (8 * C)`:
//   - `C = 2^k - 1`: returns `("l.sub" y k t)` (replaces sar+mul with `(y << k) - y`)
//   - general `C` fitting signed 32-bit (`|C| > 1`): returns `("l.mul" y C t)` (drops `asr 3` + shrinks imm64 -> imm32!)
//   - plain `2^k +/- 1`: returns `("l.sub"/"l.add" x k tag0-p)`.
func xaAirOptLMatchMulK(opstr any, a0 any, a1 any, ca any, cb any, defM any, tag0M any) any {
	if (!(alEqual(opstr, "l.mul"))) {
		return nil
	} else {
		rightP := ((!(cb == nil)) && (ca == nil))
		leftP := ((!(ca == nil)) && (cb == nil))
		xOp := func() any {
			if alTruthy(rightP) {
				return a0
			} else if alTruthy(leftP) {
				return a1
			} else {
				return nil
			}
		}()
		c := func() any {
			if alTruthy(rightP) {
				return alTail(cb)
			} else if alTruthy(leftP) {
				return alTail(ca)
			} else {
				return 0
			}
		}()
		sh := func() any { if (xOp == nil) { return nil }; return xaAirOptLMulKShape(c) }()
		if ((!(sh == nil)) && alEq(alHead(sh), alSym("sub8"))) {
			dx := func() any { if alEq(xaAirVOpTag(xOp), alSym("var")) { return alGet(defM, xaAirVOpArg1(xOp)) }; return nil }()
			if (pairp(dx) &&
				alEq(alHead(dx), alSym("sar")) &&
				(nth(2, dx) == 3) &&
				alTruthy(xaAirOptLOpTag0P(nth(1, dx), tag0M))) {
				return []any{"l.sub", nth(1, dx), nth(1, sh), true}
			} else {
				return nil
			}
		} else if (!(sh == nil)) {
			return []any{
				func() any { if alEq(alHead(sh), alSym("sub")) { return "l.sub" }; return "l.add" }(),
				xOp,
				nth(1, sh),
				xaAirOptLOpTag0P(xOp, tag0M),
			}
		} else if ((!(xOp == nil)) &&
			numberp(c) &&
			(!f64p(c)) &&
			(alMod(c, 8) == 0) &&
			alTruthy(func() any {
				q := alDiv(c, 8)
				return alAnd(
					(!(q == 0)),
					func() any {
						return alAnd(
							(!(q == 1)),
							func() any {
								return alAnd((!(q == -1)), func() any { return xaAirOptKbImm32P(q) })
							},
						)
					},
				)
			}())) {
			dx := func() any { if alEq(xaAirVOpTag(xOp), alSym("var")) { return alGet(defM, xaAirVOpArg1(xOp)) }; return nil }()
			if (pairp(dx) &&
				alEq(alHead(dx), alSym("sar")) &&
				(nth(2, dx) == 3) &&
				alTruthy(xaAirOptLOpTag0P(nth(1, dx), tag0M))) {
				return []any{"l.mul", nth(1, dx), alDiv(c, 8), true}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Emit the strength-reduced `l.mul` rewrite matched by `xa-air-opt-l-match-mul-k` and resume `xa-air-opt-l-sr-insts`.
func xaAirOptLSrMulK(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, d0 any, dsts any, facts any, isrc any, attrs any, mk any) any {
	nt0 := func() any { if alTruthy(nth(3, mk)) { return alPut(tag0M, d0, true) }; return tag0M }()
	if alEqual(nth(0, mk), "l.mul") {
		nins := xaAirMkInst(
			dsts,
			"l.mul",
			[]any{nth(1, mk), []any{alSym("imm-i"), nth(2, mk)}},
			facts,
			isrc,
			attrs,
		)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nt0,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
			true,
		)
	} else {
		tr := xaAirOptFreshVar("_sr_mk_", tmpId, valtbl)
		tv := alHead(tr)
		i1 := xaAirMkInst(
			[]any{[]any{tv, "i64"}},
			"l.shl",
			[]any{nth(1, mk), []any{alSym("imm-i"), nth(2, mk)}},
			nil,
			isrc,
			nil,
		)
		i2 := xaAirMkInst(dsts, nth(0, mk), []any{[]any{alSym("var"), tv}, nth(1, mk)}, facts, isrc, attrs)
		acc0 := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nt0,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			alTail(tr),
			alCons(i2, alCons(i1, acc0)),
			true,
		)
	}
}

// Call-free natural-loop non-imm32 constant hoisting (`xa-air-opt-l-hoist-imm64-fn`):
// Hoists up to 2 repeated or multi-insn non-imm32 `imm-i` constants (`> 32-bit`) out of call-free loops into the
// loop preheader (never crossing a GC safepoint).
// local
func xaAirOptLhBlkSafeP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirOptCi64BarrierP(alVecRef(insts, i))) {
		return nil
	} else {
		return xaAirOptLhBlkSafeP(insts, alWrap((i + 1)), n)
	}
}

func xaAirOptLhLoopSafeP(bids any, bm any) any {
	if (bids == nil) {
		return true
	} else if alTruthy(func() any {
		iv := alGet(bm, alHead(bids))
		return (!(alTruthy(xaAirOptLhBlkSafeP(iv, 0, alLen(iv)))))
	}()) {
		return nil
	} else {
		return xaAirOptLhLoopSafeP(alTail(bids), bm)
	}
}

// Hoist non-imm32 constants from 64-bit multiplies and wrapping ALU (`l.add`/`l.sub`/`l.xor`): keeps
// 1-insn AArch64 bitmask immediates (`and-bm`) and `tag0` bitmask proofs from `l.fix.word` untouched.
// local
func xaAirOptLhOpOkP(op any) any {
	return (alEqual(op, "l.umulh") ||
		alEqual(op, "l.mulh") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.xor"))
}

// local
func xaAirOptLhCountInsts(insts []any, i int64, n int64, cntM any, ks any) any {
	if (i >= n) {
		return alCons(cntM, ks)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		if (alTruthy(xaAirOptLhOpOkP(op)) &&
			pairp(dsts) &&
			alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			(!(alEqual(op, "l.add") && alEqual(nth(1, args), []any{alSym("imm-i"), 0}))) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
			c := xaAirVOpArg1(nth(1, args))
			if (numberp(c) && (!f64p(c)) && (!alTruthy(xaAirOptKbImm32P(c)))) {
				w := func() any { if (alEqual(op, "l.umulh") || alEqual(op, "l.mulh") || alEqual(op, "l.mul")) { return 6 }; return 2 }()
				prev := func() any { if alHas(cntM, c) { return alGet(cntM, c) }; return 0 }()
				nks := func() any { if (prev == 0) { return alCons(c, ks) }; return ks }()
				return xaAirOptLhCountInsts(insts, alWrap((i + 1)), n, alPut(cntM, c, alWrap((prev + w))), nks)
			} else {
				return xaAirOptLhCountInsts(insts, alWrap((i + 1)), n, cntM, ks)
			}
		} else {
			return xaAirOptLhCountInsts(insts, alWrap((i + 1)), n, cntM, ks)
		}
	}
}

// local
func xaAirOptLhCountBlks(bids any, bm any, cntM any, ks any) any {
	if (bids == nil) {
		return alCons(cntM, ks)
	} else {
		iv := alGet(bm, alHead(bids))
		r := xaAirOptLhCountInsts(iv, 0, alLen(iv), cntM, ks)
		return xaAirOptLhCountBlks(alTail(bids), bm, alHead(r), alTail(r))
	}
}

// local
func xaAirOptLhPickBest(ks any, cntM any, taken any, bestK any, bestW int64) any {
	if (ks == nil) {
		return bestK
	} else {
		k := alHead(ks)
		w := alGet(cntM, k)
		if ((!(alHas(taken, k))) && (w > bestW)) {
			return xaAirOptLhPickBest(alTail(ks), cntM, taken, k, w)
		} else {
			return xaAirOptLhPickBest(alTail(ks), cntM, taken, bestK, bestW)
		}
	}
}

// local
func xaAirOptLhPickN(ks any, cntM any, valtbl any, rem int64, id int64, km any, insAcc any) any {
	if (rem <= 0) {
		return []any{km, reverse(insAcc), id}
	} else {
		bk := xaAirOptLhPickBest(ks, cntM, km, nil, 1)
		if (bk == nil) {
			return []any{km, reverse(insAcc), id}
		} else {
			fr := xaAirOptFreshVar("_lhk_", id, valtbl)
			vn := alHead(fr)
			mi := xaAirMkInst(
				[]any{[]any{vn, "i64"}},
				"l.add",
				[]any{[]any{alSym("imm-i"), bk}, []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			)
			return xaAirOptLhPickN(
				ks,
				cntM,
				valtbl,
				alWrap((rem - 1)),
				alTail(fr),
				alPut(km, bk, vn),
				alCons(mi, insAcc),
			)
		}
	}
}

// local
func xaAirOptLhRwInsts(insts []any, i int64, n int64, km any, acc any, chg any) any {
	if (i >= n) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		hit := alAnd(
			xaAirOptLhOpOkP(op),
			func() any {
				return (pairp(dsts) &&
					alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
					pairp(args) &&
					pairp(alTail(args)) &&
					(!(alEqual(op, "l.add") && alEqual(nth(1, args), []any{alSym("imm-i"), 0}))) &&
					alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
					alHas(km, xaAirVOpArg1(nth(1, args))))
			},
		)
		if alTruthy(hit) {
			vn := alGet(km, xaAirVOpArg1(nth(1, args)))
			nargs := alCons(nth(0, args), alCons([]any{alSym("var"), vn}, alTail(alTail(args))))
			nins := xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				nargs,
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirOptLhRwInsts(insts, alWrap((i + 1)), n, km, alCons(nins, acc), true)
		} else {
			return xaAirOptLhRwInsts(insts, alWrap((i + 1)), n, km, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirOptLhRwBlks(bids any, bm any, km any) any {
	if (bids == nil) {
		return bm
	} else {
		b := alHead(bids)
		iv := alGet(bm, b)
		nv := xaAirOptLhRwInsts(iv, 0, alLen(iv), km, nil, nil)
		return xaAirOptLhRwBlks(
			alTail(bids),
			func() any { if (nv == nil) { return bm }; return alPut(bm, b, nv) }(),
			km,
		)
	}
}

// Zero-alloc pre-check: true when `insts` contains an `l.mul`/`l.mulh`/`l.umulh` with a non-imm32 `imm-i` operand.
// local
func xaAirOptLhInstsCandP(insts []any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		if (alTruthy(xaAirOptLhOpOkP(op)) &&
			alTruthy(func() any {
				args := xaAirInstArgs(ins)
				return alAnd(
					pairp(args),
					func() any {
						return alAnd(
							pairp(alTail(args)),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")),
									func() any {
										return func() any {
											c := xaAirVOpArg1(nth(1, args))
											return (numberp(c) && (!f64p(c)) && (!alTruthy(xaAirOptKbImm32P(c))))
										}()
									},
								)
							},
						)
					},
				)
			}())) {
			return true
		} else {
			return xaAirOptLhInstsCandP(insts, alWrap((i + 1)), n)
		}
	}
}

// Zero-alloc pre-check across blocks `b..nb-1` before running RPO/dominator analysis for imm64 loop hoisting.
// local
func xaAirOptLhHasCandP(blocks []any, b int64, nb int64) bool {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		is := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptLhInstsCandP(is, 0, alLen(is))
	}()) {
		return true
	} else {
		return xaAirOptLhHasCandP(blocks, alWrap((b + 1)), nb)
	}
}

// Hoist up to 2 non-imm32 constants from call-free natural loops into loop preheaders.
func xaAirOptLHoistImm64Fn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	blkidx := xaAirFnBlkidx(fn)
	if ((nb <= 1) ||
		(blkidx == nil) ||
		(!(alTruthy(xaAirOptLhHasCandP(blocks, 0, nb)))) ||
		(!(alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, nb, blkidx)))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0, nb, nil), blocks))) {
		return fn
	} else {
		valtbl := xaAirFnValtbl(fn)
		pri := xaAirOptBlksPri(blocks, blkidx)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		hm := xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, map[any]any{})
		if (alLen(hm) == 0) {
			return fn
		} else {
			rn := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			bm0 := xaAirOptLicmBmInit(blocks, 0, nb, map[any]any{})
			hdrs := xaAirOptLicmHeaders(rpo, hm, nil)
			res := xaAirOptLhLoops(hdrs, hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm0, nil, 0, nil)
			if (!(alTruthy(nth(3, res)))) {
				return fn
			} else {
				blks := xaAirOptLicmBlksFromBm(blocks, 0, nb, nth(0, res), nil)
				blks2 := func() any { if (nth(1, res) == nil) { return blks }; return xaAirOptLicmEntryPre(blks, nth(1, res), blkidx, valtbl) }()
				return xaAirOptRebuildFn(fn, xaAirListToVec(blks2))
			}
		}
	}
}

// local
func xaAirOptLhLoops(hdrs any, hm any, predsM any, rn any, rpo any, blocks any, blkidx any, valtbl any, bm any, entryIns any, id int64, chg any) any {
	if (hdrs == nil) {
		return []any{bm, entryIns, id, chg}
	} else {
		h := alHead(hdrs)
		li := xaAirOptLicmLoopInfo(h, hm, predsM, rn, rpo, bm, blocks, blkidx, valtbl)
		bids := nth(1, li)
		pre := nth(2, li)
		if ((pre == nil) ||
			(numberp(pre) && alHas(hm, pre)) ||
			(!(alTruthy(xaAirOptLhLoopSafeP(bids, bm))))) {
			return xaAirOptLhLoops(
				alTail(hdrs),
				hm,
				predsM,
				rn,
				rpo,
				blocks,
				blkidx,
				valtbl,
				bm,
				entryIns,
				id,
				chg,
			)
		} else {
			cr := xaAirOptLhCountBlks(bids, bm, map[any]any{}, nil)
			pr := xaAirOptLhPickN(alTail(cr), alHead(cr), valtbl, 4, id, map[any]any{}, nil)
			km := nth(0, pr)
			pins := nth(1, pr)
			if (pins == nil) {
				return xaAirOptLhLoops(
					alTail(hdrs),
					hm,
					predsM,
					rn,
					rpo,
					blocks,
					blkidx,
					valtbl,
					bm,
					entryIns,
					nth(2, pr),
					chg,
				)
			} else {
				bm1 := xaAirOptLhRwBlks(bids, bm, km)
				if alEq(pre, alSym("entry")) {
					return xaAirOptLhLoops(
						alTail(hdrs),
						hm,
						predsM,
						rn,
						rpo,
						blocks,
						blkidx,
						valtbl,
						bm1,
						xaAppendFast(entryIns, pins),
						nth(2, pr),
						true,
					)
				} else {
					pv := alGet(bm1, pre)
					npv := xaAirOptLicmVecAppend(pv, 0, alLen(pv), pins, nil)
					return xaAirOptLhLoops(
						alTail(hdrs),
						hm,
						predsM,
						rn,
						rpo,
						blocks,
						blkidx,
						valtbl,
						alPut(bm1, pre, npv),
						entryIns,
						nth(2, pr),
						true,
					)
				}
			}
		}
	}
}

