// [Alien pure view (go) | 72 fns, 0 structs | 0 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// True when string s starts with prefix p.
func xaBeLeafMdPrefixP(s any, p any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd((alLen(s) >= alLen(p)), func() any { return stringEqAt(s, 0, p) })
		},
	)
}

// Label of a label instruction (x86-64 `(0 l)`, AArch64 `(lbl l)`), or nil.
func xaBeLeafMdLbl(ins any, isa any) any {
	if (pairp(ins) &&
		alEqual(alHead(ins), func() any { if alEqual(isa, "x86-64") { return 0 }; return alSym("lbl") }())) {
		return nth(1, ins)
	} else {
		return nil
	}
}

// Collect `(c-sym . fast-insts)` for every `xa_lf_fast_<c-sym>` body of code (instructions after the fast label up to
// the `xa_lf_slow_<c-sym>` label).
func xaBeLeafMdBodies(code any, isa any, acc any) any {
	if (code == nil) {
		return reverse(acc)
	} else {
		l := xaBeLeafMdLbl(alHead(code), isa)
		if alTruthy(xaBeLeafMdPrefixP(l, "xa_lf_fast_")) {
			c := alSub(l, 11, alLen(l))
			r := xaBeLeafMdUntil(alTail(code), isa, xaBeLeafSlowLbl(c), nil)
			return xaBeLeafMdBodies(
				alTail(r),
				isa,
				func() any { if (alHead(r) == nil) { return acc }; return alCons(alCons(c, alHead(r)), acc) }(),
			)
		} else {
			return xaBeLeafMdBodies(alTail(code), isa, acc)
		}
	}
}

// `(insts . rest)`: the instructions of xs before label stop (insts nil when stop never appears).
func xaBeLeafMdUntil(xs any, isa any, stop any, acc any) any {
	if (xs == nil) {
		return alCons(nil, nil)
	} else if alEqual(xaBeLeafMdLbl(alHead(xs), isa), stop) {
		return alCons(reverse(acc), xs)
	} else {
		return xaBeLeafMdUntil(alTail(xs), isa, stop, alCons(alHead(xs), acc))
	}
}

// Instructions of xs after label l (nil when absent).
func xaBeLeafMdAfter(xs any, isa any, l any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(xaBeLeafMdLbl(alHead(xs), isa), l) {
		return alTail(xs)
	} else {
		return xaBeLeafMdAfter(alTail(xs), isa, l)
	}
}

// x86-64 save slots `(kind reg off)` read from the bailout stub's restores (`mov r, [rbp+off]` / `movsd x, [rbp+off]`).
func xaBeX64LeafMdRestores(xs any, acc any) any {
	if (pairp(xs) && alEqual(alHead(alHead(xs)), 2) && alEqual(nth(2, alHead(xs)), 5)) {
		return xaBeX64LeafMdRestores(
			alTail(xs),
			alCons([]any{alSym("g"), nth(1, alHead(xs)), nth(3, alHead(xs))}, acc),
		)
	} else if (pairp(xs) && alEqual(alHead(alHead(xs)), 95) && alEqual(nth(2, alHead(xs)), 5)) {
		return xaBeX64LeafMdRestores(
			alTail(xs),
			alCons([]any{alSym("f"), nth(1, alHead(xs)), nth(3, alHead(xs))}, acc),
		)
	} else {
		return reverse(acc)
	}
}

// AArch64 save slots read from the bailout stub's `ldur-x` / `ldur-d` restores via x29.
func xaBeA64LeafMdRestores(xs any, acc any) any {
	if (pairp(xs) && alEq(alHead(alHead(xs)), alSym("ldur-x")) && alEqual(nth(2, alHead(xs)), 29)) {
		return xaBeA64LeafMdRestores(
			alTail(xs),
			alCons([]any{alSym("g"), nth(1, alHead(xs)), nth(3, alHead(xs))}, acc),
		)
	} else if (pairp(xs) && alEq(alHead(alHead(xs)), alSym("ldur-d")) && alEqual(nth(2, alHead(xs)), 29)) {
		return xaBeA64LeafMdRestores(
			alTail(xs),
			alCons([]any{alSym("f"), nth(1, alHead(xs)), nth(3, alHead(xs))}, acc),
		)
	} else {
		return reverse(acc)
	}
}

// x86-64 pushes after `push rbp; mov rbp, rsp` (callee-saved set in push order).
func xaBeX64LeafMdPushes(xs any, acc any) any {
	if (pairp(xs) && alEqual(alHead(alHead(xs)), 18)) {
		return xaBeX64LeafMdPushes(alTail(xs), alCons(nth(1, alHead(xs)), acc))
	} else {
		return reverse(acc)
	}
}

// AArch64 callee-saved registers of the `stp-off r1 r2 29 k` pairs after the allocation (an xzr partner skipped).
func xaBeA64LeafMdPairs(xs any, acc any) any {
	if (pairp(xs) && alEq(alHead(alHead(xs)), alSym("stp-off")) && alEqual(nth(3, alHead(xs)), 29)) {
		return xaBeA64LeafMdPairs(
			alTail(xs),
			func() any {
				a1 := alCons(nth(1, alHead(xs)), acc)
				if alEqual(nth(2, alHead(xs)), 31) {
					return a1
				} else {
					return alCons(nth(2, alHead(xs)), a1)
				}
			}(),
		)
	} else {
		return reverse(acc)
	}
}

// Recover and check the descriptor of a fast body: `#(desc tier)` or nil. The descriptor is rebuilt from the
// canonical prologue / stub, regenerated by the template emitter and compared exactly, and checked by
// `xa-be-leaf-desc-ok-p`.
func xaBeLeafMdDesc(insts any, cSym any, isa any, abi any) any {
	bail := xaBeLeafBailLbl(cSym)
	stub := xaBeLeafMdAfter(insts, isa, bail)
	tier := func() any { if alTruthy(xaBeLeafMdHasLblP(insts, isa, bail)) { return 2 }; return 1 }()
	x64P := alEqual(isa, "x86-64")
	if (alTruthy(x64P) && (!(alEqual(alHead(insts), []any{18, 5})))) {
		return []any{xaBeLeafFramelessDesc(isa, abi), tier}
	} else if ((!alTruthy(x64P)) && (!(alEqual(alHead(insts), []any{alSym("stp-pre"), 29, 30, 31, -2})))) {
		return []any{xaBeLeafFramelessDesc(isa, abi), tier}
	} else {
		saves := func() any { if (tier == 2) { return func() any { if alTruthy(x64P) { return xaBeX64LeafMdRestores(stub, nil) }; return xaBeA64LeafMdRestores(stub, nil) }() }; return nil }()
		a64SubP := alAnd(
			(!alTruthy(x64P)),
			func() any {
				return func() any {
					si := xaBeLeafMdNth(insts, 2)
					return (pairp(si) &&
						alEq(alHead(si), alSym("sub-i")) &&
						alEqual(nth(1, si), 31) &&
						alEqual(nth(2, si), 31))
				}()
			},
		)
		cs := func() any {
			if alTruthy(x64P) {
				return xaBeX64LeafMdPushes(alTail(alTail(insts)), nil)
			} else {
				return xaBeA64LeafMdPairs(
					func() any { if alTruthy(a64SubP) { return alTail(alTail(alTail(insts))) }; return alTail(alTail(insts)) }(),
					nil,
				)
			}
		}()
		k := xaListLen(cs)
		subIns := func() any { if alTruthy(x64P) { return xaBeLeafMdNth(insts, alWrap((2 + k))) }; return xaBeLeafMdNth(insts, 2) }()
		n := func() any {
			if (alTruthy(x64P) && pairp(subIns) && alEqual(alHead(subIns), 12) && alEqual(nth(1, subIns), 4)) {
				return nth(2, subIns)
			} else if alTruthy(x64P) {
				return 0
			} else if alTruthy(a64SubP) {
				return nth(3, subIns)
			} else {
				return 0
			}
		}()
		d := xaBeLeafMkDesc(isa, abi, true, (tier == 2), cs, n, saves)
		pro := func() any { if alTruthy(x64P) { return xaBeX64LeafPrologue(d) }; return xaBeA64LeafPrologue(d) }()
		if ((n >= 0) && alTruthy(xaBeLeafMdStartsP(insts, pro)) && alTruthy(xaBeLeafDescOkP(d, tier))) {
			return []any{d, tier}
		} else {
			return nil
		}
	}
}

// True when label l is defined in xs.
func xaBeLeafMdHasLblP(xs any, isa any, l any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(xaBeLeafMdLbl(alHead(xs), isa), l) {
		return true
	} else {
		return xaBeLeafMdHasLblP(alTail(xs), isa, l)
	}
}

// Element i of xs, or nil.
func xaBeLeafMdNth(xs any, i any) any {
	if (i < xaListLen(xs)) {
		return nth(i, xs)
	} else {
		return nil
	}
}

// True when list xs begins with list p.
func xaBeLeafMdStartsP(xs any, p any) any {
	if (p == nil) {
		return true
	} else if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), alHead(p)) {
		return xaBeLeafMdStartsP(alTail(xs), alTail(p))
	} else {
		return nil
	}
}

// Byte size of instruction ins at absolute text offset pos.
func xaBeLeafMdSize(ins any, pos any, isa any) any {
	if alEqual(isa, "x86-64") {
		return xaInstSizeOpts(ins, pos, nil)
	} else {
		return xaBeA64FormSize(ins, pos)
	}
}

// Vector of the end offset (relative to base) of every instruction of xs, starting at absolute offset base.
func xaBeLeafMdEnds(xs any, isa any, base any, pos any, acc any) any {
	if (xs == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		np := alWrap((pos + xaBeLeafMdSize(alHead(xs), pos, isa)))
		return xaBeLeafMdEnds(alTail(xs), isa, base, np, alCons(alWrap((np - base)), acc))
	}
}

// Number of prologue instructions that change the CFA or save a nonvolatile: x86-64 `push rbp`, `mov rbp, rsp`,
// the k pushes and the allocation when n > 0; AArch64 `stp x29, x30`, `mov x29, sp`, optional `sub sp`, and pairs.
func xaBeLeafMdNpro(d any) any {
	k := xaListLen(xaBeLeafDescCs(d))
	allocP := (xaBeLeafDescN(d) > 0)
	if (!alTruthy(xaBeLeafDescFramedP(d))) {
		return 0
	} else if alEqual(xaBeLeafDescIsa(d), "x86-64") {
		return alWrap((2 + alWrap((k + func() any { if alTruthy(allocP) { return 1 }; return 0 }()))))
	} else {
		return alWrap((2 + alWrap((func() any { if alTruthy(allocP) { return 1 }; return 0 }() + alShr(alWrap((k + 1)), 1)))))
	}
}

// Epilogue instruction count before the tail (x86-64 `[add] pops pop-rbp`; AArch64 `ldp pairs, mov sp, ldp-post`).
func xaBeLeafMdEpiN(d any) any {
	k := xaListLen(xaBeLeafDescCs(d))
	if alEqual(xaBeLeafDescIsa(d), "x86-64") {
		return alWrap((k + func() any { if (xaBeLeafDescN(d) > 0) { return 2 }; return 1 }()))
	} else {
		return alWrap((alShr(alWrap((k + 1)), 1) + 2))
	}
}

// Epilogues `(kind start ends)` of the code vector: one per `ret` or bailout jump to slow (framed bodies only).
func xaBeLeafMdEpis(code any, ends any, i any, d any, slow any, acc any) any {
	if (i >= alLen(code)) {
		return reverse(acc)
	} else {
		ins := alVecRef(code, i)
		isa := xaBeLeafDescIsa(d)
		retP := alEqual(ins, func() any { if alEqual(isa, "x86-64") { return []any{21} }; return []any{alSym("ret")} }())
		bailP := alEqual(ins, func() any { if alEqual(isa, "x86-64") { return []any{7, slow} }; return []any{alSym("b"), slow} }())
		m := xaBeLeafMdEpiN(d)
		if ((alTruthy(retP) || alTruthy(bailP)) && (i >= m)) {
			return xaBeLeafMdEpis(
				code,
				ends,
				alWrap((i + 1)),
				d,
				slow,
				alCons([]any{
					func() any { if alTruthy(retP) { return 0 }; return 1 }(),
					func() any { if (alWrap((i - m)) > 0) { return alVecRef(ends, alWrap((alWrap((i - m)) - 1))) }; return 0 }(),
					xaBeLeafMdSlice(ends, alWrap((i - m)), alWrap((i + 1)), nil),
				}, acc),
			)
		} else {
			return xaBeLeafMdEpis(code, ends, alWrap((i + 1)), d, slow, acc)
		}
	}
}

// Elements [i, j) of vector v as a list.
func xaBeLeafMdSlice(v any, i any, j any, acc any) any {
	if (i >= j) {
		return reverse(acc)
	} else {
		return xaBeLeafMdSlice(v, alWrap((i + 1)), j, alCons(alVecRef(v, i), acc))
	}
}

// Offset of the text symbol named nm among ObjBundle symbol records defs, or -1.
func xaBeLeafMdOff(defs any, nm any) any {
	if (defs == nil) {
		return -1
	} else if (alEqual(xaObjSymName(alHead(defs)), nm) && alEq(xaObjSymSec(alHead(defs)), alSym("text"))) {
		return xaObjSymOff(alHead(defs))
	} else {
		return xaBeLeafMdOff(alTail(defs), nm)
	}
}

// Smallest offset > off of a non-dot text symbol of defs (the next owner), else lim.
func xaBeLeafMdNext(defs any, off any, lim any) any {
	if (defs == nil) {
		return lim
	} else if alTruthy(func() any {
		d := alHead(defs)
		return (alEq(xaObjSymSec(d), alSym("text")) &&
			(xaObjSymOff(d) > off) &&
			(xaObjSymOff(d) < lim) &&
			stringp(xaObjSymName(d)) &&
			(!alTruthy(xaObjDotLblP(xaObjSymName(d)))))
	}()) {
		return xaBeLeafMdNext(alTail(defs), off, xaObjSymOff(alHead(defs)))
	} else {
		return xaBeLeafMdNext(alTail(defs), off, lim)
	}
}

// x86-64 instruction end offsets (relative to fast-off) of every MIR instruction of insts, read from the ENCODED
// bytes of text (the assembler may shorten branches, so MIR sizes are not used): each non-label instruction consumes
// one decoded instruction, alignment padding consumes decoded NOPs up to the next 16-byte boundary, labels are empty.
// Returns the vector of ends, or nil unless the walk ends exactly at slow-off.
func xaBeLeafMdX64Ends(insts any, text any, pos any, fastOff any, slowOff any, acc any) any {
	if (insts == nil) {
		if (pos == slowOff) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		op := alHead(alHead(insts))
		if alEqual(op, 0) {
			return xaBeLeafMdX64Ends(
				alTail(insts),
				text,
				pos,
				fastOff,
				slowOff,
				alCons(alWrap((pos - fastOff)), acc),
			)
		} else if (alEqual(op, 51) || alEqual(op, 191)) {
			np := xaBeLeafMdX64Pad(text, pos, slowOff)
			if (np < 0) {
				return nil
			} else {
				return xaBeLeafMdX64Ends(
					alTail(insts),
					text,
					np,
					fastOff,
					slowOff,
					alCons(alWrap((np - fastOff)), acc),
				)
			}
		} else {
			n := func() any { if (pos < slowOff) { return xaDwcPkLen(xaDwcDecode(text, pos, slowOff)) }; return 0 }()
			if (n <= 0) {
				return nil
			} else {
				return xaBeLeafMdX64Ends(
					alTail(insts),
					text,
					alWrap((pos + n)),
					fastOff,
					slowOff,
					alCons(alWrap((alWrap((pos + n)) - fastOff)), acc),
				)
			}
		}
	}
}

// Skip decoded padding instructions from pos to the next 16-byte boundary (-1 when it overshoots the range).
func xaBeLeafMdX64Pad(text any, pos any, lim any) any {
	if ((pos & 15) == 0) {
		return pos
	} else if (pos >= lim) {
		return -1
	} else {
		n := xaDwcPkLen(xaDwcDecode(text, pos, lim))
		if (n <= 0) {
			return -1
		} else {
			return xaBeLeafMdX64Pad(text, alWrap((pos + n)), lim)
		}
	}
}

// One record `#(c-sym c-off fast-off slow-off slow-end isa abi tier desc pro-ends epis)` or nil.
func xaBeLeafMdRecord(cSym any, insts any, defs any, textSz any, isa any, abi any, text any) any {
	cOff := xaBeLeafMdOff(defs, cSym)
	fastOff := xaBeLeafMdOff(defs, xaBeLeafFastLbl(cSym))
	slowOff := xaBeLeafMdOff(defs, xaBeLeafSlowLbl(cSym))
	dt := func() any { if ((cOff < 0) || (fastOff < 0) || (slowOff < 0) || (insts == nil)) { return nil }; return xaBeLeafMdDesc(insts, cSym, isa, abi) }()
	if (dt == nil) {
		return nil
	} else {
		d := alVecRef(dt, 0)
		code := xaAirListToVec(insts)
		ends := func() any { if alEqual(isa, "x86-64") { return xaBeLeafMdX64Ends(insts, text, fastOff, fastOff, slowOff, nil) }; return xaBeLeafMdEnds(insts, isa, fastOff, fastOff, nil) }()
		total := func() any { if (vecp(ends) && (alLen(ends) > 0)) { return alVecRef(ends, alWrap((alLen(ends) - 1))) }; return -1 }()
		if ((ends == nil) || (!(alWrap((fastOff + total)) == slowOff)) || (cOff > fastOff)) {
			return nil
		} else {
			return []any{
				cSym,
				cOff,
				fastOff,
				slowOff,
				xaBeLeafMdNext(defs, slowOff, textSz),
				isa,
				abi,
				alVecRef(dt, 1),
				d,
				xaBeLeafMdSlice(ends, 0, xaBeLeafMdNpro(d), nil),
				func() any { if alTruthy(xaBeLeafDescFramedP(d)) { return xaBeLeafMdEpis(code, ends, 0, d, xaBeLeafSlowLbl(cSym), nil) }; return nil }(),
			}
		}
	}
}

// Records of every fast body of code in a bundle (isa "x86-64" or "aarch64").
func xaBeLeafMdRecords(bodies any, defs any, textSz any, isa any, abi any, text any, acc any) any {
	if (bodies == nil) {
		return reverse(acc)
	} else {
		r := xaBeLeafMdRecord(alHead(alHead(bodies)), alTail(alHead(bodies)), defs, textSz, isa, abi, text)
		return xaBeLeafMdRecords(
			alTail(bodies),
			defs,
			textSz,
			isa,
			abi,
			text,
			func() any { if (r == nil) { return acc }; return alCons(r, acc) }(),
		)
	}
}

// Byte length of an ObjBundle text payload.
func xaBeLeafMdTextLen(p any) any {
	if stringp(p) {
		return alLen(p)
	} else {
		return xaObjElfPayloadLen(p)
	}
}

// Attach the leaf metadata of the final code: ObjBundle field 16 gets the Section 6.3 gate payload (one record per
// export of exps, see `src/xa_be_leaf_meta.aln`) and field 17 the per-PC unwind descriptors of the accepted fast
// bodies (read only by the `-g` post-passes). A bundle with neither is returned unchanged, so its bytes do not change.
func xaObjLeafAttach(bundle any, code any, isa any, exps any) any {
	bodies := xaBeLeafMdBodies(code, isa, nil)
	abi := func() any {
		if (!(alEqual(isa, "x86-64"))) {
			return "aapcs64"
		} else if alEqual(xaObjBFmt(bundle), "coff64") {
			return "win64"
		} else {
			return "sysv"
		}
	}()
	recs := func() any {
		if (bodies == nil) {
			return nil
		} else {
			return xaBeLeafMdRecords(
				bodies,
				xaAppendFast(xaObjBLocals(bundle), xaObjBGlobals(bundle)),
				xaBeLeafMdTextLen(xaObjBText(bundle)),
				isa,
				abi,
				func() any { if alEqual(isa, "x86-64") { return xaObjElfPayloadStr(xaObjBText(bundle)) }; return "" }(),
				nil,
			)
		}
	}()
	unw := func() any { if (recs == nil) { return nil }; return xaBeLeafMdEncode(recs) }()
	gate := xaBeLeafGmPayload(bundle, code, isa, exps)
	if ((unw == nil) && (gate == nil)) {
		return bundle
	} else {
		return xaBeLeafGmSet(bundle, gate, unw)
	}
}

// List xs with element n replaced by v.
func xaBeLeafMdSetNth(xs any, n any, v any, i any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafMdSetNth(
			alTail(xs),
			n,
			v,
			alWrap((i + 1)),
			alCons(func() any { if (i == n) { return v }; return alHead(xs) }(), acc),
		)
	}
}

// The leaf metadata bytes of a bundle (field 16), or nil.
func xaObjBLeafMeta(b any) any {
	if (xaListLen(b) > 16) {
		m := nth(16, b)
		if (stringp(m) && (alLen(m) > 0)) {
			return m
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Push the little-endian bytes of v (n bytes) onto reversed byte list acc.
func xaBeLeafMdU(v any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaBeLeafMdU(alShr(v, 8), alWrap((n - 1)), alCons((v & 255), acc))
	}
}

// Push a list of u16 values.
func xaBeLeafMdU16s(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeLeafMdU16s(alTail(xs), xaBeLeafMdU(alHead(xs), 2, acc))
	}
}

// Push the bytes of string s.
func xaBeLeafMdStr(s any, i any, acc any) any {
	if (i >= alLen(s)) {
		return acc
	} else {
		return xaBeLeafMdStr(s, alWrap((i + 1)), alCons(alAt(s, i), acc))
	}
}

// Push zero padding until the byte count n is a multiple of 4.
func xaBeLeafMdPad4(n any, acc any) any {
	if ((n & 3) == 0) {
		return acc
	} else {
		return xaBeLeafMdPad4(alWrap((n + 1)), alCons(0, acc))
	}
}

// Encode one record onto reversed acc.
func xaBeLeafMdEncRec(r any, acc any) any {
	d := alVecRef(r, 8)
	cs := xaBeLeafDescCs(d)
	sv := xaBeLeafDescSaves(d)
	pro := alVecRef(r, 9)
	epis := alVecRef(r, 10)
	fl := (func() any { if alTruthy(xaBeLeafDescFramedP(d)) { return 1 }; return 0 }() | (func() any { if alTruthy(xaBeLeafDescRawP(d)) { return 2 }; return 0 }() | func() any { if (alVecRef(r, 7) == 2) { return 4 }; return 0 }()))
	__th_1 := func() any {
		__th_1 := acc
		__th_2 := xaBeLeafMdU(alVecRef(r, 1), 4, __th_1)
		__th_3 := xaBeLeafMdU(alVecRef(r, 2), 4, __th_2)
		__th_4 := xaBeLeafMdU(alVecRef(r, 3), 4, __th_3)
		__th_5 := xaBeLeafMdU(alVecRef(r, 4), 4, __th_4)
		__th_6 := alCons(func() any { if alEqual(alVecRef(r, 5), "x86-64") { return 1 }; return 2 }(), __th_5)
		__th_7 := alCons(func() any {
			if alEqual(alVecRef(r, 6), "win64") {
				return 2
			} else if alEqual(alVecRef(r, 6), "aapcs64") {
				return 3
			} else {
				return 1
			}
		}(), __th_6)
		__th_8 := alCons(alVecRef(r, 7), __th_7)
		__th_9 := alCons(fl, __th_8)
		__th_10 := xaBeLeafMdU(xaBeLeafDescN(d), 4, __th_9)
		__th_11 := alCons(xaListLen(cs), __th_10)
		__th_12 := alCons(xaListLen(sv), __th_11)
		__th_13 := alCons(xaListLen(pro), __th_12)
		__th_14 := alCons(xaListLen(epis), __th_13)
		__th_15 := xaBeLeafMdU(alLen(alVecRef(r, 0)), 2, __th_14)
		return xaBeLeafMdStr(alVecRef(r, 0), 0, __th_15)
	}()
	__th_2 := xaBeLeafMdEncBytes(cs, __th_1)
	__th_3 := xaBeLeafMdEncSaves(sv, __th_2)
	__th_4 := xaBeLeafMdU16s(pro, __th_3)
	return xaBeLeafMdEncEpis(epis, __th_4)
}

func xaBeLeafMdEncBytes(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeLeafMdEncBytes(alTail(xs), alCons(alHead(xs), acc))
	}
}

func xaBeLeafMdEncSaves(sv any, acc any) any {
	if (sv == nil) {
		return acc
	} else {
		return xaBeLeafMdEncSaves(
			alTail(sv),
			xaBeLeafMdU(
				(nth(2, alHead(sv)) & 65535),
				2,
				alCons(nth(1, alHead(sv)), alCons(func() any { if alEq(nth(0, alHead(sv)), alSym("g")) { return 0 }; return 1 }(), acc)),
			),
		)
	}
}

func xaBeLeafMdEncEpis(es any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		e := alHead(es)
		return xaBeLeafMdEncEpis(
			alTail(es),
			xaBeLeafMdU16s(
				nth(2, e),
				xaBeLeafMdU(nth(1, e), 2, alCons(xaListLen(nth(2, e)), alCons(nth(0, e), acc))),
			),
		)
	}
}

// Encode records as the metadata desc bytes (header + records + padding).
func xaBeLeafMdEncode(recs any) any {
	body := xaBeLeafMdEncRecs(recs, xaBeLeafMdU(xaListLen(recs), 4, xaBeLeafMdU(1, 4, nil)))
	padded := xaBeLeafMdPad4(xaListLen(body), body)
	return xaDwcBytes(padded)
}

func xaBeLeafMdEncRecs(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeLeafMdEncRecs(alTail(rs), xaBeLeafMdEncRec(alHead(rs), acc))
	}
}

// Little-endian unsigned n-byte read of string s at off.
func xaBeLeafMdRd(s any, off any, n any) any {
	return xaBeLeafMdRdLoop(s, off, alWrap((n - 1)), 0)
}

func xaBeLeafMdRdLoop(s any, off any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaBeLeafMdRdLoop(s, off, alWrap((i - 1)), (alWrap(alShl(acc, 8)) | alAt(s, alWrap((off + i)))))
	}
}

// Decode metadata desc bytes into records `#(name c-off fast-off slow-off slow-end isa abi tier flags n cs saves pro
// epis)` (cs a list, saves `(kind reg off)`, pro a list of ends, epis `(kind start ends)`), or nil when malformed.
func xaBeLeafMdDecode(s any) any {
	if ((!stringp(s)) || (alLen(s) < 8) || (!(xaBeLeafMdRd(s, 0, 4) == 1))) {
		return nil
	} else {
		return xaBeLeafMdDecRecs(s, 8, xaBeLeafMdRd(s, 4, 4), nil)
	}
}

func xaBeLeafMdDecRecs(s any, p any, k any, acc any) any {
	sz := alLen(s)
	if (k <= 0) {
		return reverse(acc)
	} else if (alWrap((p + 30)) > sz) {
		return nil
	} else {
		ncs := alAt(s, alWrap((p + 24)))
		nsv := alAt(s, alWrap((p + 25)))
		npro := alAt(s, alWrap((p + 26)))
		nepi := alAt(s, alWrap((p + 27)))
		nl := xaBeLeafMdRd(s, alWrap((p + 28)), 2)
		q0 := alWrap((p + 30))
		q1 := alWrap((q0 + nl))
		q2 := alWrap((q1 + ncs))
		q3 := alWrap((q2 + alWrap((4 * nsv))))
		q4 := alWrap((q3 + alWrap((2 * npro))))
		if (q4 > sz) {
			return nil
		} else {
			er := xaBeLeafMdDecEpis(s, q4, nepi, sz, nil)
			if alEq(er, alSym("bad")) {
				return nil
			} else {
				return xaBeLeafMdDecRecs(
					s,
					alTail(er),
					alWrap((k - 1)),
					alCons([]any{
						alSub(s, q0, q1),
						xaBeLeafMdRd(s, p, 4),
						xaBeLeafMdRd(s, alWrap((p + 4)), 4),
						xaBeLeafMdRd(s, alWrap((p + 8)), 4),
						xaBeLeafMdRd(s, alWrap((p + 12)), 4),
						func() any { if (alAt(s, alWrap((p + 16))) == 1) { return "x86-64" }; return "aarch64" }(),
						alAt(s, alWrap((p + 17))),
						alAt(s, alWrap((p + 18))),
						alAt(s, alWrap((p + 19))),
						xaBeLeafMdRd(s, alWrap((p + 20)), 4),
						xaBeLeafMdDecBytes(s, q1, ncs, nil),
						xaBeLeafMdDecSaves(s, q2, nsv, nil),
						xaBeLeafMdDecU16s(s, q3, npro, nil),
						alHead(er),
					}, acc),
				)
			}
		}
	}
}

func xaBeLeafMdDecBytes(s any, p any, n any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else {
		return xaBeLeafMdDecBytes(s, alWrap((p + 1)), alWrap((n - 1)), alCons(alAt(s, p), acc))
	}
}

func xaBeLeafMdDecU16s(s any, p any, n any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else {
		return xaBeLeafMdDecU16s(s, alWrap((p + 2)), alWrap((n - 1)), alCons(xaBeLeafMdRd(s, p, 2), acc))
	}
}

func xaBeLeafMdDecSaves(s any, p any, n any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else {
		o := xaBeLeafMdRd(s, alWrap((p + 2)), 2)
		return xaBeLeafMdDecSaves(
			s,
			alWrap((p + 4)),
			alWrap((n - 1)),
			alCons([]any{
				func() any { if (alAt(s, p) == 0) { return alSym("g") }; return alSym("f") }(),
				alAt(s, alWrap((p + 1))),
				func() any { if (o >= 32768) { return alWrap((o - 65536)) }; return o }(),
			}, acc),
		)
	}
}

func xaBeLeafMdDecEpis(s any, p any, n any, sz any, acc any) any {
	if (n <= 0) {
		return alCons(reverse(acc), p)
	} else if (alWrap((p + 4)) > sz) {
		return alSym("bad")
	} else {
		m := alAt(s, alWrap((p + 1)))
		nxt := alWrap((alWrap((p + 4)) + alWrap((2 * m))))
		if (nxt > sz) {
			return alSym("bad")
		} else {
			return xaBeLeafMdDecEpis(
				s,
				nxt,
				alWrap((n - 1)),
				sz,
				alCons([]any{
					alAt(s, p),
					xaBeLeafMdRd(s, alWrap((p + 2)), 2),
					xaBeLeafMdDecU16s(s, alWrap((p + 4)), m, nil),
				}, acc),
			)
		}
	}
}

// DWARF register number of x86-64 register id r (Alien ids rax rcx rdx rbx rsp rbp rsi rdi r8..r15).
func xaBeLeafCfiX64Dw(r any) any {
	if (r < 8) {
		return nth(r, []any{0, 2, 1, 3, 7, 6, 4, 5})
	} else {
		return r
	}
}

// Push a ULEB128 value onto the reversed op list.
func xaBeLeafCfiUleb(v any, acc any) any {
	return xaDwcUleb(v, acc)
}

// `DW_CFA_same_value r` (0x08) for each register of rs.
func xaBeLeafCfiSame(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeLeafCfiSame(alTail(rs), xaBeLeafCfiUleb(alHead(rs), alCons(8, acc)))
	}
}

// `DW_CFA_offset r, f` (0x80 | r) with factored offset f.
func xaBeLeafCfiOff(r any, f any, acc any) any {
	return xaBeLeafCfiUleb(f, alCons((128 | r), acc))
}

// Advance from loc to pc (code units of `unit` bytes): `(new-loc . acc)`.
func xaBeLeafCfiAdv(loc any, pc any, unit any, acc any) any {
	if (pc <= loc) {
		return alCons(loc, acc)
	} else {
		return alCons(pc, xaDwcEmitAdvance(alDiv(alWrap((pc - loc)), unit), acc))
	}
}

// Reversed CFI ops of a decoded record (see `xa-be-leaf-md-decode`): a frameless body keeps the CIE rule (one
// `DW_CFA_nop`); a framed body gets the initial same_value rows, per-prologue rows and per-epilogue rows.
func xaBeLeafCfiOps(r any) any {
	if ((alVecRef(r, 8) & 1) == 0) {
		return []any{0}
	} else if alEqual(alVecRef(r, 5), "x86-64") {
		return xaBeLeafCfiX64(r)
	} else {
		return xaBeLeafCfiA64(r)
	}
}

// x86-64: initial same_value rbp + <cs>; after `push rbp`: def_cfa_offset 16, offset rbp at CFA-16; after
// `mov rbp, rsp`: def_cfa_register rbp; after each `push <cs_i>` (1-based i): offset <cs_i> at CFA-(16+8i).
func xaBeLeafCfiX64(r any) any {
	cs := xaBeLeafCfiX64Dws(alVecRef(r, 10), nil)
	pro := alVecRef(r, 12)
	a0 := xaBeLeafCfiSame(alCons(6, cs), nil)
	s1 := xaBeLeafCfiAdv(0, nth(0, pro), 1, a0)
	a1 := xaBeLeafCfiOff(6, 2, xaBeLeafCfiUleb(16, alCons(14, alTail(s1))))
	s2 := xaBeLeafCfiAdv(alHead(s1), nth(1, pro), 1, a1)
	a2 := xaBeLeafCfiUleb(6, alCons(13, alTail(s2)))
	s3 := xaBeLeafCfiX64Pushes(cs, alTail(alTail(pro)), 3, alHead(s2), a2)
	return alTail(xaBeLeafCfiX64Epis(alVecRef(r, 13), cs, alHead(s3), alTail(s3)))
}

func xaBeLeafCfiX64Dws(rs any, acc any) any {
	if (rs == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafCfiX64Dws(alTail(rs), alCons(xaBeLeafCfiX64Dw(alHead(rs)), acc))
	}
}

func xaBeLeafCfiX64Pushes(cs any, pro any, f any, loc any, acc any) any {
	if ((cs == nil) || (pro == nil)) {
		return alCons(loc, acc)
	} else {
		s := xaBeLeafCfiAdv(loc, alHead(pro), 1, acc)
		return xaBeLeafCfiX64Pushes(
			alTail(cs),
			alTail(pro),
			alWrap((f + 1)),
			alHead(s),
			xaBeLeafCfiOff(alHead(cs), f, alTail(s)),
		)
	}
}

// x86-64 epilogues: remember_state at the start; after `add rsp, N` no change; after each `pop <cs>` same_value;
// after `pop rbp` def_cfa rsp+8 and same_value rbp; restore_state after the `ret` / `jmp xa_lf_slow_<c-sym>`.
func xaBeLeafCfiX64Epis(es any, cs any, loc any, acc any) any {
	if (es == nil) {
		return alCons(loc, acc)
	} else {
		e := alHead(es)
		ends := nth(2, e)
		m := xaListLen(ends)
		s0 := xaBeLeafCfiAdv(loc, nth(1, e), 1, acc)
		nalloc := alWrap((alWrap((m - 2)) - xaListLen(cs)))
		s1 := xaBeLeafCfiX64Pops(
			reverse(cs),
			xaBeLeafMdDrop(ends, nalloc),
			alHead(s0),
			alCons(10, alTail(s0)),
		)
		pr := alHead(xaBeLeafMdDrop(ends, alWrap((nalloc + xaListLen(cs)))))
		s2 := xaBeLeafCfiAdv(alHead(s1), pr, 1, alTail(s1))
		a2 := xaBeLeafCfiSame([]any{6}, xaBeLeafCfiUleb(8, xaBeLeafCfiUleb(7, alCons(12, alTail(s2)))))
		s3 := xaBeLeafCfiAdv(alHead(s2), nth(alWrap((m - 1)), ends), 1, a2)
		return xaBeLeafCfiX64Epis(alTail(es), cs, alHead(s3), alCons(11, alTail(s3)))
	}
}

func xaBeLeafCfiX64Pops(rs any, ends any, loc any, acc any) any {
	if ((rs == nil) || (ends == nil)) {
		return alCons(loc, acc)
	} else {
		s := xaBeLeafCfiAdv(loc, alHead(ends), 1, acc)
		return xaBeLeafCfiX64Pops(
			alTail(rs),
			alTail(ends),
			alHead(s),
			xaBeLeafCfiSame([]any{alHead(rs)}, alTail(s)),
		)
	}
}

// The list xs without its first n elements.
func xaBeLeafMdDrop(xs any, n any) any {
	if ((xs == nil) || (n <= 0)) {
		return xs
	} else {
		return xaBeLeafMdDrop(alTail(xs), alWrap((n - 1)))
	}
}

// AArch64: initial same_value x29, x30, <cs>; after `stp x29, x30, [sp, #-16]!`: def_cfa_offset 16, offset x29 at
// CFA-16, x30 at CFA-8; after `mov x29, sp`: def_cfa_register x29; after pair j (`[x29, #-16(j+1)]`): offsets of its
// registers at CFA-(32+16j) and CFA-(24+16j) (an xzr partner gets no row).
func xaBeLeafCfiA64(r any) any {
	cs := alVecRef(r, 10)
	pro := alVecRef(r, 12)
	a0 := xaBeLeafCfiSame(alCons(29, alCons(30, cs)), nil)
	s1 := xaBeLeafCfiAdv(0, nth(0, pro), 4, a0)
	a1 := xaBeLeafCfiOff(30, 1, xaBeLeafCfiOff(29, 2, xaBeLeafCfiUleb(16, alCons(14, alTail(s1)))))
	s2 := xaBeLeafCfiAdv(alHead(s1), nth(1, pro), 4, a1)
	a2 := xaBeLeafCfiUleb(29, alCons(13, alTail(s2)))
	s3 := xaBeLeafCfiA64Pairs(
		cs,
		xaBeLeafMdDrop(pro, func() any { if (alVecRef(r, 9) > 0) { return 3 }; return 2 }()),
		4,
		alHead(s2),
		a2,
	)
	return alTail(xaBeLeafCfiA64Epis(alVecRef(r, 13), cs, alHead(s3), alTail(s3)))
}

func xaBeLeafCfiA64Pairs(cs any, pro any, f any, loc any, acc any) any {
	if ((cs == nil) || (pro == nil)) {
		return alCons(loc, acc)
	} else {
		s := xaBeLeafCfiAdv(loc, alHead(pro), 4, acc)
		a1 := xaBeLeafCfiOff(alHead(cs), f, alTail(s))
		a2 := func() any { if pairp(alTail(cs)) { return xaBeLeafCfiOff(alHead(alTail(cs)), alWrap((f - 1)), a1) }; return a1 }()
		return xaBeLeafCfiA64Pairs(
			func() any { if pairp(alTail(cs)) { return alTail(alTail(cs)) }; return nil }(),
			alTail(pro),
			alWrap((f + 2)),
			alHead(s),
			a2,
		)
	}
}

// AArch64 epilogues: remember_state; after each `ldp` pair same_value for its registers; after `mov sp, x29`
// def_cfa sp+16; after `ldp x29, x30, [sp], #16` def_cfa_offset 0 + same_value x29 + same_value x30; restore_state
// after the `ret` / `b xa_lf_slow_<c-sym>` (an advance past that 4-byte instruction precedes it).
func xaBeLeafCfiA64Epis(es any, cs any, loc any, acc any) any {
	if (es == nil) {
		return alCons(loc, acc)
	} else {
		e := alHead(es)
		ends := nth(2, e)
		m := xaListLen(ends)
		np := alShr(alWrap((xaListLen(cs) + 1)), 1)
		s0 := xaBeLeafCfiAdv(loc, nth(1, e), 4, acc)
		s1 := xaBeLeafCfiA64Lpairs(cs, ends, alHead(s0), alCons(10, alTail(s0)))
		s2 := xaBeLeafCfiAdv(alHead(s1), nth(np, ends), 4, alTail(s1))
		a2 := xaBeLeafCfiUleb(16, xaBeLeafCfiUleb(31, alCons(12, alTail(s2))))
		s3 := xaBeLeafCfiAdv(alHead(s2), nth(alWrap((np + 1)), ends), 4, a2)
		a3 := xaBeLeafCfiSame([]any{29, 30}, xaBeLeafCfiUleb(0, alCons(14, alTail(s3))))
		s4 := xaBeLeafCfiAdv(alHead(s3), nth(alWrap((m - 1)), ends), 4, a3)
		return xaBeLeafCfiA64Epis(alTail(es), cs, alHead(s4), alCons(11, alTail(s4)))
	}
}

func xaBeLeafCfiA64Lpairs(cs any, ends any, loc any, acc any) any {
	if ((cs == nil) || (ends == nil)) {
		return alCons(loc, acc)
	} else {
		s := xaBeLeafCfiAdv(loc, alHead(ends), 4, acc)
		return xaBeLeafCfiA64Lpairs(
			func() any { if pairp(alTail(cs)) { return alTail(alTail(cs)) }; return nil }(),
			alTail(ends),
			alHead(s),
			xaBeLeafCfiSame(
				func() any { if pairp(alTail(cs)) { return []any{alHead(cs), alHead(alTail(cs))} }; return []any{alHead(cs)} }(),
				alTail(s),
			),
		)
	}
}

// Replace the CFI seed of every function record `(off len seed)` that starts a fast body of recs with that body's
// descriptor-driven op list, and of every record that starts its frameless `c-sym` guard with the fast body's initial
// `DW_CFA_same_value` rows (Section 3.6: the guard writes none of the tracked registers; Sol R1 B2), both consumed by
// `xa-dw-fn-ops` for `.debug_frame` and `.eh_frame` alike; other functions keep their seed.
func xaBeLeafCfiFuncs(cf any, recs any, acc any) any {
	if (cf == nil) {
		return reverse(acc)
	} else {
		f := alHead(cf)
		r := xaBeLeafCfiFind(recs, nth(0, f), 2)
		g := xaBeLeafCfiFind(recs, nth(0, f), 1)
		return xaBeLeafCfiFuncs(
			alTail(cf),
			recs,
			alCons(func() any {
				if (alTruthy(r) && (nth(1, f) == alWrap((alVecRef(r, 3) - alVecRef(r, 2))))) {
					return []any{nth(0, f), nth(1, f), xaBeLeafCfiOps(r)}
				} else if (alTruthy(g) && (nth(1, f) == alWrap((alVecRef(g, 2) - alVecRef(g, 1))))) {
					return []any{nth(0, f), nth(1, f), xaBeLeafCfiGuardOps(g)}
				} else {
					return f
				}
			}(), acc),
		)
	}
}

func xaBeLeafCfiFind(recs any, off any, k any) any {
	if (recs == nil) {
		return nil
	} else if (alVecRef(alHead(recs), k) == off) {
		return alHead(recs)
	} else {
		return xaBeLeafCfiFind(alTail(recs), off, k)
	}
}

// Reversed CFI ops of the frameless `c-sym` guard of record r: the initial `DW_CFA_same_value` rows of its framed fast
// body (x86-64 rbp and every `<cs_i>`, AArch64 x29, x30 and every `<cs_i>`), or the CIE rule for a frameless fast body.
func xaBeLeafCfiGuardOps(r any) any {
	if ((alVecRef(r, 8) & 1) == 0) {
		return []any{0}
	} else if alEqual(alVecRef(r, 5), "x86-64") {
		return xaBeLeafCfiSame(alCons(6, xaBeLeafCfiX64Dws(alVecRef(r, 10), nil)), nil)
	} else {
		return xaBeLeafCfiSame(alCons(29, alCons(30, alVecRef(r, 10))), nil)
	}
}

// ELF note of the gate payload desc: namesz 6 ("Alien\0" padded to 8), descsz, type 1 (`NT_ALIEN_LEAF`), then the
// desc padded with zero bytes to a multiple of 4 (the padding lies outside descsz).
func xaObjLeafElfNote(desc any) any {
	acc := xaBeLeafMdStr(
		"Alien",
		0,
		xaBeLeafMdU(1, 4, xaBeLeafMdU(alLen(desc), 4, xaBeLeafMdU(6, 4, nil))),
	)
	hdr := xaDwcBytes(alCons(0, alCons(0, alCons(0, acc))))
	return bytesConcat([]any{hdr, desc, xaDwcBytes(xaBeLeafMdPad4(alLen(desc), nil))})
}

// COFF metadata section record `(name data patches relocs flags)` appended LAST after any DWARF sections:
// IMAGE_SCN_CNT_INITIALIZED_DATA | LNK_REMOVE | ALIGN_4BYTES | MEM_DISCARDABLE | MEM_READ (0x42300840), never loaded.
func xaObjLeafCoffDsecs(bundle any, dsecs any) any {
	m := xaObjBLeafMeta(bundle)
	if (m == nil) {
		return dsecs
	} else {
		return xaAppendFast(dsecs, []any{[]any{".alienlf", m, map[any]any{}, nil, 1110444096}})
	}
}

// Push the ELF section header of the optional `.note.alien.leaf` section (SHT_NOTE, no flags, align 4) onto acc.
func xaBeLeafElfNoteShdr(note any, nm any, off any, acc any) any {
	if (note == nil) {
		return acc
	} else {
		return xaObjElfPushShdr(nm, 7, 0, 0, off, alLen(note), 0, 0, 4, 0, acc)
	}
}

// The elements of xs that are not nil (in order).
func xaBeLeafDropNils(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alHead(xs) == nil) {
		return xaBeLeafDropNils(alTail(xs), acc)
	} else {
		return xaBeLeafDropNils(alTail(xs), alCons(alHead(xs), acc))
	}
}

// The desc bytes of an ELF `NT_ALIEN_LEAF` note section payload (12-byte header, 8-byte "Alien" name), or nil.
func xaBeLeafNoteDesc(s any) any {
	if ((!stringp(s)) || (alLen(s) < 20) || (!(xaBeLeafMdRd(s, 0, 4) == 6))) {
		return nil
	} else {
		n := xaBeLeafMdRd(s, 4, 4)
		if (alWrap((20 + n)) > alLen(s)) {
			return nil
		} else {
			return alSub(s, 20, alWrap((20 + n)))
		}
	}
}

// Decoded per-PC unwind records carried in slot 4 of a `-g` post-pass `extra` vector (ObjBundle field 17; the
// object's metadata section holds only the Section 6.3 gate payload), or nil.
func xaBeLeafExtraRecs(extra any) any {
	if (vecp(extra) && (alLen(extra) > 4) && stringp(alVecRef(extra, 4))) {
		return xaBeLeafMdDecode(alVecRef(extra, 4))
	} else {
		return nil
	}
}

