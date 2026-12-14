// [Alien pure view (go) | 115 fns, 0 structs | 0 effectful]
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

// Test whether static data label `lbl` names an immutable startup-initialized `.data` constant safe to read speculatively.
// local
func xaBeA64PeepConstDataLblP(lbl any) any {
	return alAnd(
		stringp(lbl),
		func() any {
			return alOr(
				alEqual(lbl, "rt_val_t"),
				func() any {
					return alOr(
						alEqual(lbl, "rt_val_empty_str"),
						func() any {
							return alOr(
								alAnd(
									(alLen(lbl) >= 5),
									func() any {
										return func() any {
											p5 := alSub(lbl, 0, 5)
											return (alEqual(p5, "xsym_") || alEqual(p5, "xstr_") || alEqual(p5, "xbig_"))
										}()
									},
								),
								func() any {
									return ((alLen(lbl) >= 3) && alEqual(alSub(lbl, 0, 3), "xq_"))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Return the destination GPR `d` (`0..28`, `d != 16`) if `ins` is a pure non-faulting non-flag-setting op reading no `x16`, else `-1`.
// local
func xaBeA64PeepCselOpDst(ins any) any {
	op := alHead(ins)
	d := nth(1, ins)
	if (!(numberp(d) && (d >= 0) && (d <= 28) && (!(d == 16)))) {
		return -1
	} else {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("movz"), alSym("movn"), alSym("adr-lbl"), alSym("adr-lbl-add"):
			return d
		case alSym("adr-ldr-x"):
			if alTruthy(xaBeA64PeepConstDataLblP(nth(2, ins))) {
				return d
			} else {
				return -1
			}
		case alSym("mov-rr"), alSym("neg-r"), alSym("mvn-r"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("ubfm"), alSym("sbfm"):
			s := nth(2, ins)
			if ((s >= 0) && (s < 31) && (!(s == 16))) {
				return d
			} else {
				return -1
			}
		case alSym("add-r"), alSym("sub-r"), alSym("and-r"), alSym("orr-r"), alSym("eor-r"), alSym("bic-r"), alSym("orn-r"), alSym("mul"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"):
			a := nth(2, ins)
			b := nth(3, ins)
			if ((a >= 0) && (a < 31) && (!(a == 16)) && (b >= 0) && (b < 31) && (!(b == 16))) {
				return d
			} else {
				return -1
			}
		default:
			return -1
		}
	}
}

// Classify a pure `csel` diamond arm as `'zero`, `'one`, `'neg1`, `(cons 'reg s)`, or `'op`.
// local
func xaBeA64PeepCselKind(ins any) any {
	op := alHead(ins)
	if (alEq(op, alSym("movz")) && (nth(3, ins) == 0) && (nth(2, ins) == 0)) {
		return alSym("zero")
	} else if (alEq(op, alSym("movz")) && (nth(3, ins) == 0) && (nth(2, ins) == 1)) {
		return alSym("one")
	} else if (alEq(op, alSym("movn")) && (nth(3, ins) == 0) && (nth(2, ins) == 0)) {
		return alSym("neg1")
	} else if alEq(op, alSym("mov-rr")) {
		return alCons(alSym("reg"), nth(2, ins))
	} else {
		return alSym("op")
	}
}

// Rewrite the destination GPR of a `csel-op-dst`-verified instruction to `nd` (`16`).
// local
func xaBeA64PeepCselRetgt(ins any, nd any) any {
	return alCons(alHead(ins), alCons(nd, alTail(alTail(ins))))
}

// Decode signed 16-bit immediate from `(movz/movn _ imm 0)`, or nil.
// local
func xaBeA64PeepMovw0Val(ins any) any {
	op := alHead(ins)
	if (alEq(op, alSym("movz")) && (nth(3, ins) == 0)) {
		return nth(2, ins)
	} else if (alEq(op, alSym("movn")) && (nth(3, ins) == 0)) {
		return alWrap((-1 - nth(2, ins)))
	} else {
		return nil
	}
}

// Build a branchless `csel`/`csinc`/`csinv`/`csneg`/`cset` sequence computing `ins-t` when `cc` holds else `ins-f` into `d`, or nil.
// local
func xaBeA64PeepCselPair(d any, insT any, insF any, cc any, x16Dead any) any {
	kt := xaBeA64PeepCselKind(insT)
	kf := xaBeA64PeepCselKind(insF)
	inv := xaBeA64InvertCc(cc)
	if (inv == nil) {
		return nil
	} else if alEqual(insT, insF) {
		return []any{insT}
	} else if (alEq(kt, alSym("one")) && alEq(kf, alSym("zero"))) {
		return []any{[]any{alSym("cset"), d, cc}}
	} else if (alEq(kt, alSym("zero")) && alEq(kf, alSym("one"))) {
		return []any{[]any{alSym("cset"), d, inv}}
	} else if (alEq(kt, alSym("neg1")) && alEq(kf, alSym("zero"))) {
		return []any{[]any{alSym("csinv"), d, 31, 31, inv}}
	} else if (alEq(kt, alSym("zero")) && alEq(kf, alSym("neg1"))) {
		return []any{[]any{alSym("csinv"), d, 31, 31, cc}}
	} else if (pairp(kt) && pairp(kf)) {
		return []any{[]any{alSym("csel"), d, alTail(kt), alTail(kf), cc}}
	} else if (pairp(kt) && alEq(kf, alSym("zero"))) {
		return []any{[]any{alSym("csel"), d, alTail(kt), 31, cc}}
	} else if (alEq(kt, alSym("zero")) && pairp(kf)) {
		return []any{[]any{alSym("csel"), d, 31, alTail(kf), cc}}
	} else if (pairp(kt) && alEq(kf, alSym("one"))) {
		return []any{[]any{alSym("csinc"), d, alTail(kt), 31, cc}}
	} else if (alEq(kt, alSym("one")) && pairp(kf)) {
		return []any{[]any{alSym("csinc"), d, alTail(kf), 31, inv}}
	} else if (pairp(kt) && alEq(kf, alSym("neg1"))) {
		return []any{[]any{alSym("csinv"), d, alTail(kt), 31, cc}}
	} else if (alEq(kt, alSym("neg1")) && pairp(kf)) {
		return []any{[]any{alSym("csinv"), d, alTail(kf), 31, inv}}
	} else if alEq(kf, alSym("zero")) {
		return []any{insT, []any{alSym("csel"), d, d, 31, cc}}
	} else if alEq(kt, alSym("zero")) {
		return []any{insF, []any{alSym("csel"), d, 31, d, cc}}
	} else if alEq(kf, alSym("one")) {
		return []any{insT, []any{alSym("csinc"), d, d, 31, cc}}
	} else if alEq(kt, alSym("one")) {
		return []any{insF, []any{alSym("csinc"), d, d, 31, inv}}
	} else if alEq(kf, alSym("neg1")) {
		return []any{insT, []any{alSym("csinv"), d, d, 31, cc}}
	} else if alEq(kt, alSym("neg1")) {
		return []any{insF, []any{alSym("csinv"), d, d, 31, inv}}
	} else if alTruthy(func() any {
		vt := xaBeA64PeepMovw0Val(insT)
		vf := xaBeA64PeepMovw0Val(insF)
		return ((!(vt == nil)) &&
			(!(vf == nil)) &&
			((vf == alWrap((vt + 1))) ||
				(vt == alWrap((vf + 1))) ||
				(vf == alWrap((0 - vt))) ||
				(vf == alWrap((-1 - vt)))))
	}()) {
		vt := xaBeA64PeepMovw0Val(insT)
		vf := xaBeA64PeepMovw0Val(insF)
		if (vf == alWrap((vt + 1))) {
			return []any{insT, []any{alSym("csinc"), d, d, d, cc}}
		} else if (vt == alWrap((vf + 1))) {
			return []any{insF, []any{alSym("csinc"), d, d, d, inv}}
		} else if (vf == alWrap((0 - vt))) {
			return []any{insT, []any{alSym("csneg"), d, d, d, cc}}
		} else {
			return []any{insT, []any{alSym("csinv"), d, d, d, cc}}
		}
	} else if pairp(kf) {
		if (!(alTail(kf) == d)) {
			return []any{insT, []any{alSym("csel"), d, d, alTail(kf), cc}}
		} else if alTruthy(x16Dead) {
			return []any{xaBeA64PeepCselRetgt(insT, 16), []any{alSym("csel"), d, 16, alTail(kf), cc}}
		} else {
			return nil
		}
	} else if pairp(kt) {
		if (!(alTail(kt) == d)) {
			return []any{insF, []any{alSym("csel"), d, alTail(kt), d, cc}}
		} else if alTruthy(x16Dead) {
			return []any{xaBeA64PeepCselRetgt(insF, 16), []any{alSym("csel"), d, alTail(kt), 16, cc}}
		} else {
			return nil
		}
	} else if alTruthy(x16Dead) {
		return []any{xaBeA64PeepCselRetgt(insT, 16), insF, []any{alSym("csel"), d, 16, d, cc}}
	} else {
		return nil
	}
}

// Fold zero-scratch skip-1 conditional updates and full 4/5-instruction non-faulting diamonds (`bcond`, `cbz`/`cbnz`,
// `tbz`/`tbnz`) into branchless `csel`/`csinc`/`csinv`/`cset` sequences while strictly preserving NZCV, `x16` hygiene, and refcounts.
func xaBeA64PeepFoldSelectEx(br any, r1 any, tgt any, refM any, backM any, flagM any, x16OkP any) any {
	op := alHead(br)
	if (r1 == nil) {
		return nil
	} else if (alEq(op, alSym("bcond")) && alTruthy(xaBeA64PeepLeadingLblP(alTail(r1), tgt))) {
		sel0 := xaBeA64PeepBranchSelect(br, r1, tgt)
		if (sel0 == nil) {
			return nil
		} else {
			return alCons([]any{sel0}, alTail(r1))
		}
	} else if (alTruthy(xaBeA64PeepLocalLblP(tgt)) &&
		alEqual(alGet(refM, tgt), 1) &&
		(!(alHas(backM, tgt))) &&
		pairp(alTail(r1)) &&
		alEq(alHead(alHead(alTail(r1))), alSym("b")) &&
		pairp(alTail(alTail(r1))) &&
		alEq(alHead(alHead(alTail(alTail(r1)))), alSym("lbl")) &&
		alEqual(nth(1, alHead(alTail(alTail(r1)))), tgt) &&
		pairp(alTail(alTail(alTail(r1))))) {
		insF := alHead(r1)
		lj := nth(1, alHead(alTail(r1)))
		r3 := alTail(alTail(alTail(r1)))
		insT := alHead(r3)
		tail := alTail(r3)
		if (alEqual(tgt, lj) || (!(alTruthy(xaBeA64PeepLeadingLblP(tail, lj))))) {
			return nil
		} else {
			d := xaBeA64PeepCselOpDst(insF)
			tpost := xaBeA64PeepSkipLbls(tail)
			skipCmpbr := alAnd(
				(d >= 0),
				func() any {
					return alAnd(
						pairp(tpost),
						func() any {
							return alAnd(
								(alEq(alHead(insF), alSym("movz")) ||
									alEq(alHead(insF), alSym("adr-ldr-x")) ||
									alEq(alHead(insT), alSym("movz")) ||
									alEq(alHead(insT), alSym("adr-ldr-x"))),
								func() any {
									return func() any {
										ti := alHead(tpost)
										return ((alEq(alHead(ti), alSym("cmp-i")) &&
												alEqual(nth(1, ti), d) &&
												pairp(alTail(tpost)) &&
												alEq(alHead(alHead(alTail(tpost))), alSym("bcond"))) ||
											((alEq(alHead(ti), alSym("cbz")) || alEq(alHead(ti), alSym("cbnz"))) && alEqual(nth(1, ti), d)))
									}()
								},
							)
						},
					)
				},
			)
			if ((d < 0) || alTruthy(skipCmpbr) || (!(xaBeA64PeepCselOpDst(insT) == d))) {
				return nil
			} else {
				condOk := func() any {
					if alEq(op, alSym("bcond")) {
						if (xaBeA64CcCode(nth(1, br)) < 14) {
							return alCons(nil, nth(1, br))
						} else {
							return nil
						}
					} else if (alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) {
						r := nth(1, br)
						if ((r >= 0) && (r <= 28) && (!(r == 16)) && alTruthy(xaBeA64PeepFlagsDeadNextP(tail, flagM, 16))) {
							return alCons([]any{alSym("cmp-i"), r, 0}, func() any { if alEq(op, alSym("cbz")) { return "eq" }; return "ne" }())
						} else {
							return nil
						}
					} else if (alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) {
						r := nth(1, br)
						bit := nth(2, br)
						if ((r >= 0) &&
							(r <= 28) &&
							(!(r == 16)) &&
							(bit >= 0) &&
							(bit <= 63) &&
							alTruthy(xaBeA64PeepFlagsDeadNextP(tail, flagM, 16))) {
							return alCons([]any{alSym("tst-bm"), r, (alWrap((64 - bit)) & 63), 0}, func() any { if alEq(op, alSym("tbz")) { return "eq" }; return "ne" }())
						} else {
							return nil
						}
					} else {
						return nil
					}
				}()
				if (condOk == nil) {
					return nil
				} else {
					preCmp := alHead(condOk)
					cc := alTail(condOk)
					x16Dead := xaBeA64PeepX16DeadTailP(tail, x16OkP, 12)
					seq := xaBeA64PeepCselPair(d, insT, insF, cc, x16Dead)
					if (seq == nil) {
						return nil
					} else {
						return alCons(func() any { if (preCmp == nil) { return seq }; return alCons(preCmp, seq) }(), tail)
					}
				}
			}
		}
	} else {
		return nil
	}
}

// Replace a branch over one register-only assignment with the corresponding conditional select.
// The fallthrough assignment is not an independent entry point; the join label and NZCV stay intact.
func xaBeA64PeepBranchSelect(br any, rest any, tgt any) any {
	if (alEq(alHead(br), alSym("bcond")) &&
		pairp(rest) &&
		alTruthy(xaBeA64PeepLeadingLblP(alTail(rest), tgt)) &&
		(xaBeA64CcCode(nth(1, br)) < 14)) {
		ins := alHead(rest)
		op := alHead(ins)
		d := nth(1, ins)
		s := nth(2, ins)
		cc := nth(1, br)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("mov-rr"), alSym("neg-r"), alSym("mvn-r"), alSym("add-i"):
			if ((d < 31) && (s < 31) && ((!(alEq(op, alSym("add-i")))) || alEqual(nth(3, ins), 1))) {
				return []any{
					func() any {
						__xar_case_k_2 := op
						switch __xar_case_k_2 {
						case alSym("mov-rr"):
							return alSym("csel")
						case alSym("neg-r"):
							return alSym("csneg")
						case alSym("mvn-r"):
							return alSym("csinv")
						default:
							return alSym("csinc")
						}
					}(),
					d,
					d,
					s,
					cc,
				}
			} else {
				return nil
			}
		case alSym("movn"), alSym("movz"):
			if ((d < 31) && (nth(3, ins) == 0) && ((s == 0) || (alEq(op, alSym("movz")) && (s == 1)))) {
				return []any{
					func() any {
						if alEq(op, alSym("movn")) {
							return alSym("csinv")
						} else if (s == 1) {
							return alSym("csinc")
						} else {
							return alSym("csel")
						}
					}(),
					d,
					d,
					31,
					cc,
				}
			} else {
				return nil
			}
		default:
			return nil
		}
	} else {
		return nil
	}
}

// Exact key-value intersection of two association lists `a1` and `a2`.
func xaBeA64PeepAlIsect(a1 any, a2 any, acc any) any {
	if ((a1 == nil) || (a2 == nil)) {
		return acc
	} else {
		p := alHead(a1)
		hit := xaBeA64PeepAlGet(alHead(p), a2)
		if ((!(hit == nil)) && alEqual(hit, alTail(p))) {
			return xaBeA64PeepAlIsect(alTail(a1), a2, alCons(p, acc))
		} else {
			return xaBeA64PeepAlIsect(alTail(a1), a2, acc)
		}
	}
}

// Intersect two constant-fact alists `(reg . int|'nz)`, preserving exact constants and joining distinct non-zero facts to `'nz`.
func xaBeA64PeepConstIsect(c1 any, c2 any, acc any) any {
	if ((c1 == nil) || (c2 == nil)) {
		return acc
	} else {
		p := alHead(c1)
		k := alHead(p)
		v1 := alTail(p)
		v2 := xaBeA64PeepAlGet(k, c2)
		if (v2 == nil) {
			return xaBeA64PeepConstIsect(alTail(c1), c2, acc)
		} else if alEqual(v1, v2) {
			return xaBeA64PeepConstIsect(alTail(c1), c2, alCons(p, acc))
		} else if ((alEq(v1, alSym("nz")) || (numberp(v1) && (!(v1 == 0)))) &&
			(alEq(v2, alSym("nz")) || (numberp(v2) && (!(v2 == 0))))) {
			return xaBeA64PeepConstIsect(alTail(c1), c2, alCons(alCons(k, alSym("nz")), acc))
		} else {
			return xaBeA64PeepConstIsect(alTail(c1), c2, acc)
		}
	}
}

// Read-only key presence check for single-key alists (`const-m`, `tag-m`).
func xaBeA64PeepAlHasKeyP(k any, al any) any {
	if (al == nil) {
		return nil
	} else if (alHead(alHead(al)) == k) {
		return true
	} else {
		return xaBeA64PeepAlHasKeyP(k, alTail(al))
	}
}

// Tail-recursive single-key filter for `const-m`/`tag-m`.
func xaBeA64PeepAlDelKeyLoop(k any, al any, acc any) any {
	if (al == nil) {
		return acc
	} else {
		p := alHead(al)
		if (alHead(p) == k) {
			return xaBeA64PeepAlDelKeyLoop(k, alTail(al), acc)
		} else {
			return xaBeA64PeepAlDelKeyLoop(k, alTail(al), alCons(p, acc))
		}
	}
}

// Remove key `k` from a single-key alist without allocating when `k` is absent.
func xaBeA64PeepAlDelKey(k any, al any) any {
	if ((al == nil) || (!(alTruthy(xaBeA64PeepAlHasKeyP(k, al))))) {
		return al
	} else {
		return xaBeA64PeepAlDelKeyLoop(k, al, nil)
	}
}

// Kill GPR `d` from `(const-m . tag-m)` pair `kt`.
func xaBeA64PeepKtKill(d any, kt any) any {
	if ((d >= 31) || ((alHead(kt) == nil) && (alTail(kt) == nil))) {
		return kt
	} else {
		return alCons(xaBeA64PeepAlDelKey(d, alHead(kt)), xaBeA64PeepAlDelKey(d, alTail(kt)))
	}
}

// Kill `d` and optionally bind `(d . cval)` in `const-m` and `(d . tval)` in `tag-m`.
func xaBeA64PeepKtSet(d any, cval any, tval any, kt any) any {
	if (d >= 31) {
		return kt
	} else {
		c0 := xaBeA64PeepAlDelKey(d, alHead(kt))
		t0 := xaBeA64PeepAlDelKey(d, alTail(kt))
		c1 := func() any { if (cval == nil) { return c0 }; return alCons(alCons(d, cval), c0) }()
		t1 := func() any { if (tval == nil) { return t0 }; return alCons(alCons(d, tval), t0) }()
		return alCons(c1, t1)
	}
}

// Filter `tag-m` across a call (`bl`): callee-saved `x19..x25` preserve their low 3 tag bits even across copying GC.
func xaBeA64PeepTagKeepCs(tm any, acc any) any {
	if (tm == nil) {
		return acc
	} else {
		p := alHead(tm)
		r := alHead(p)
		if ((r >= 19) && (r <= 25)) {
			return xaBeA64PeepTagKeepCs(alTail(tm), alCons(p, acc))
		} else {
			return xaBeA64PeepTagKeepCs(alTail(tm), acc)
		}
	}
}

// Update `(const-m . tag-m)` across a `bl` call (clearing `const-m` and caller-saved `tag-m`, preserving callee-saved `tag-m`).
func xaBeA64PeepKtBl(kt any) any {
	if (alTail(kt) == nil) {
		return alCons(nil, nil)
	} else {
		return alCons(nil, xaBeA64PeepTagKeepCs(alTail(kt), nil))
	}
}

// Single-pass check returning bitmask of whether `x16` (bit 0) and/or `x17` (bit 1) are upward-exposed after any label in `xs`.
func xaBeA64PeepRegs1617UeLoop(xs any, in16 any, in17 any, ue any) any {
	if ((xs == nil) || (ue == 3)) {
		return ue
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return xaBeA64PeepRegs1617UeLoop(alTail(xs), ((ue & 1) == 0), ((ue & 2) == 0), ue)
		} else if ((!alTruthy(in16)) && (!alTruthy(in17))) {
			return xaBeA64PeepRegs1617UeLoop(alTail(xs), nil, nil, ue)
		} else if (alEq(op, alSym("bl")) || alEq(op, alSym("ret")) || alEq(op, alSym("brk"))) {
			return xaBeA64PeepRegs1617UeLoop(alTail(xs), nil, nil, ue)
		} else if (alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("stp-pre")) ||
			alEq(op, alSym("ldp-post")) ||
			alEq(op, alSym("nop"))) {
			return xaBeA64PeepRegs1617UeLoop(alTail(xs), in16, in17, ue)
		} else if (alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far"))) {
			r := alHead(alTail(ins))
			u16 := alAnd(in16, func() any { return alEqual(r, 16) })
			u17 := alAnd(in17, func() any { return alEqual(r, 17) })
			ue1 := (ue | (func() any { if alTruthy(u16) { return 1 }; return 0 }() | func() any { if alTruthy(u17) { return 2 }; return 0 }()))
			return xaBeA64PeepRegs1617UeLoop(
				alTail(xs),
				alAnd(in16, func() any { return (!alTruthy(u16)) }),
				alAnd(in17, func() any { return (!alTruthy(u17)) }),
				ue1,
			)
		} else {
			n16 := func() any {
				if (!alTruthy(in16)) {
					return nil
				} else if alTruthy(xaBeA64PeepKillsGprP(ins, 16)) {
					return nil
				} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, 16)) {
					return true
				} else {
					return alSym("ue")
				}
			}()
			n17 := func() any {
				if (!alTruthy(in17)) {
					return nil
				} else if alTruthy(xaBeA64PeepKillsGprP(ins, 17)) {
					return nil
				} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, 17)) {
					return true
				} else {
					return alSym("ue")
				}
			}()
			ue1 := (ue | (func() any { if alEq(n16, alSym("ue")) { return 1 }; return 0 }() | func() any { if alEq(n17, alSym("ue")) { return 2 }; return 0 }()))
			return xaBeA64PeepRegs1617UeLoop(alTail(xs), alEq(n16, true), alEq(n17, true), ue1)
		}
	}
}

// Check whether GPR `reg` (`16` or `17`) is ever upward-exposed (read before written) after any label in `xs`.
func xaBeA64PeepRegUeP(xs any, reg any, inBlk any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return xaBeA64PeepRegUeP(alTail(xs), reg, true)
		} else if (!alTruthy(inBlk)) {
			return xaBeA64PeepRegUeP(alTail(xs), reg, nil)
		} else if (alTruthy(xaBeA64PeepKillsGprP(ins, reg)) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk"))) {
			return xaBeA64PeepRegUeP(alTail(xs), reg, nil)
		} else if (alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("stp-pre")) ||
			alEq(op, alSym("ldp-post")) ||
			alEq(op, alSym("nop"))) {
			return xaBeA64PeepRegUeP(alTail(xs), reg, inBlk)
		} else if (alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far"))) {
			if alEqual(nth(1, ins), reg) {
				return true
			} else {
				return xaBeA64PeepRegUeP(alTail(xs), reg, inBlk)
			}
		} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, reg)) {
			return xaBeA64PeepRegUeP(alTail(xs), reg, inBlk)
		} else {
			return true
		}
	}
}

// Check whether `x16` is ever upward-exposed (read before written) after any label in `xs`.
func xaBeA64PeepX16UeP(xs any, inBlk any) any {
	return xaBeA64PeepRegUeP(xs, 16, inBlk)
}

// Prove `x16` is dead in straight-line `tail` (assuming `x16-ok-p` proves `x16` is never upward-exposed at any label).
func xaBeA64PeepX16DeadTailP(xs any, x16OkP any, fuel any) any {
	if (!alTruthy(x16OkP)) {
		return nil
	} else if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alTruthy(xaBeA64PeepKillsGprP(ins, 16)) ||
			alEq(op, alSym("lbl")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk"))) {
			return true
		} else if (alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("stp-pre")) ||
			alEq(op, alSym("ldp-post")) ||
			alEq(op, alSym("nop"))) {
			return xaBeA64PeepX16DeadTailP(alTail(xs), x16OkP, alWrap((fuel - 1)))
		} else if (alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far"))) {
			if alEqual(nth(1, ins), 16) {
				return nil
			} else {
				return xaBeA64PeepX16DeadTailP(alTail(xs), x16OkP, alWrap((fuel - 1)))
			}
		} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, 16)) {
			return xaBeA64PeepX16DeadTailP(alTail(xs), x16OkP, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Statically evaluate `cmp c, imm` (`0 <= imm <= 4095`, signed fixnum `c`) under ARMv8 condition `cc`; returns `'t`, `'f`, or `'unk`.
func xaBeA64PeepEvalCmpCc(cc any, c any, imm any) any {
	if (alEqual(cc, "eq") || alEqual(cc, "e")) {
		if (c == imm) {
			return true
		} else {
			return alSym("f")
		}
	} else if alEqual(cc, "ne") {
		if (!(c == imm)) {
			return true
		} else {
			return alSym("f")
		}
	} else if (alEqual(cc, "lt") || alEqual(cc, "l")) {
		if (c < imm) {
			return true
		} else {
			return alSym("f")
		}
	} else if alEqual(cc, "ge") {
		if (c >= imm) {
			return true
		} else {
			return alSym("f")
		}
	} else if alEqual(cc, "le") {
		if (c <= imm) {
			return true
		} else {
			return alSym("f")
		}
	} else if (alEqual(cc, "gt") || alEqual(cc, "g")) {
		if (c > imm) {
			return true
		} else {
			return alSym("f")
		}
	} else if (alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) {
		if ((c >= 0) && (c < imm)) {
			return true
		} else {
			return alSym("f")
		}
	} else if (alEqual(cc, "cs") || alEqual(cc, "hs") || alEqual(cc, "ae")) {
		if ((c < 0) || (c >= imm)) {
			return true
		} else {
			return alSym("f")
		}
	} else if (alEqual(cc, "ls") || alEqual(cc, "be")) {
		if ((c >= 0) && (c <= imm)) {
			return true
		} else {
			return alSym("f")
		}
	} else if (alEqual(cc, "hi") || alEqual(cc, "a")) {
		if ((c < 0) || (c > imm)) {
			return true
		} else {
			return alSym("f")
		}
	} else {
		return alSym("unk")
	}
}

// Skip an optional `(b L_out)` before leading `(lbl L_out)` so un-inverted `b.le L_in; b L_out; L_out:` matches range fusion.
func xaBeA64PeepRangeSkipB(tail any, lOut any) any {
	if (pairp(tail) &&
		alEq(alHead(alHead(tail)), alSym("b")) &&
		alEqual(nth(1, alHead(tail)), lOut) &&
		alTruthy(xaBeA64PeepLeadingLblP(alTail(tail), lOut))) {
		return alTail(tail)
	} else {
		return tail
	}
}

// Emit folded range-check sequence `(sub-i 16 r lo1)?; cmp-i; bcond u-cc tgt` onto `tail`, omitting `sub-i` when `lo1 == 0`.
// local
func xaBeA64PeepEmitRange(r any, lo1 any, hi any, uCc any, tgt any, tail any) any {
	if (lo1 == 0) {
		return alCons([]any{alSym("cmp-i"), r, hi}, alCons([]any{alSym("bcond"), uCc, tgt}, tail))
	} else {
		return alCons([]any{alSym("sub-i"), 16, r, lo1}, alCons([]any{alSym("cmp-i"), 16, alWrap((hi - lo1))}, alCons([]any{alSym("bcond"), uCc, tgt}, tail)))
	}
}

// Try signed range-check fusion on `(cmp-i r lo)` + `r1` with active `copy-m` substitution on the second compare
// (handling `b.lt`/`b.le` and un-inverted `b.ge`/`b.gt`, closed `[lo1, hi]`, and half-open `[lo1, hi)`):
// 1) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.le L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.ls L_in`
// 2) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.gt L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.hi L_out`
// 3) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.lt L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cc L_in`
// 4) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.ge L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cs L_out`
// Valid for all 64-bit signed `r` when `0 <= lo1 <= hi <= 4095` (`lo1 < hi` for half-open), NZCV flags (and `x16` if `lo1 > 0`) are dead.
func xaBeA64PeepFoldRangeCm(r any, lo any, r1 any, refM any, flagM any, x16OkP any, copyM any) any {
	if ((r < 0) ||
		(r > 28) ||
		(lo < 0) ||
		(lo > 4095) ||
		(!(pairp(r1) && pairp(alTail(r1)) && pairp(alTail(alTail(r1)))))) {
		return nil
	} else {
		b1 := alHead(r1)
		s1 := func() any {
			if (alEq(alHead(b1), alSym("bcond")) && (alEqual(nth(1, b1), "lt") || alEqual(nth(1, b1), "l"))) {
				return []any{lo, nth(2, b1), alTail(r1)}
			} else if (alEq(alHead(b1), alSym("bcond")) && alEqual(nth(1, b1), "le") && (lo < 4095)) {
				return []any{alWrap((lo + 1)), nth(2, b1), alTail(r1)}
			} else if (alEq(alHead(b1), alSym("bcond")) &&
				(alEqual(nth(1, b1), "ge") || alEqual(nth(1, b1), "gt") || alEqual(nth(1, b1), "g")) &&
				alEq(alHead(nth(1, r1)), alSym("b")) &&
				alEq(alHead(nth(2, r1)), alSym("lbl")) &&
				alEqual(nth(1, nth(2, r1)), nth(2, b1)) &&
				(!(refM == nil)) &&
				alEqual(alGet(refM, nth(2, b1)), 1) &&
				(alEqual(nth(1, b1), "ge") || (lo < 4095))) {
				return []any{
					func() any { if alEqual(nth(1, b1), "ge") { return lo }; return alWrap((lo + 1)) }(),
					nth(1, nth(1, r1)),
					alTail(alTail(alTail(r1))),
				}
			} else {
				return nil
			}
		}()
		if ((s1 == nil) || (!(pairp(nth(2, s1)) && pairp(alTail(nth(2, s1)))))) {
			return nil
		} else {
			lo1 := nth(0, s1)
			lOut := nth(1, s1)
			after1 := nth(2, s1)
			c2 := alHead(after1)
			b2 := nth(1, after1)
			tail0 := alTail(alTail(after1))
			if (((lo1 == 0) || (alTruthy(x16OkP) && (!(r == 16)))) &&
				alEq(alHead(c2), alSym("cmp-i")) &&
				(xaBeA64PeepCpReg(nth(1, c2), copyM) == r) &&
				alTruthy(func() any {
					hi := nth(2, c2)
					return ((hi >= lo1) && (hi <= 4095))
				}()) &&
				alEq(alHead(b2), alSym("bcond"))) {
				hi := nth(2, c2)
				cc2 := nth(1, b2)
				lTgt := nth(2, b2)
				tail1 := xaBeA64PeepRangeSkipB(tail0, lOut)
				if (alEqual(cc2, "le") &&
					alTruthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM)) &&
					((lo1 == 0) || alTruthy(xaBeA64PeepX16DeadTailP(tail1, x16OkP, 12)))) {
					return xaBeA64PeepEmitRange(r, lo1, hi, "ls", lTgt, tail1)
				} else if ((alEqual(cc2, "gt") || alEqual(cc2, "g")) &&
					alEqual(lTgt, lOut) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM)) &&
					((lo1 == 0) || alTruthy(xaBeA64PeepX16DeadTailP(tail0, x16OkP, 12)))) {
					return xaBeA64PeepEmitRange(r, lo1, hi, "hi", lOut, tail0)
				} else if ((hi > lo1) &&
					(alEqual(cc2, "lt") || alEqual(cc2, "l")) &&
					alTruthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM)) &&
					((lo1 == 0) || alTruthy(xaBeA64PeepX16DeadTailP(tail1, x16OkP, 12)))) {
					return xaBeA64PeepEmitRange(r, lo1, hi, "cc", lTgt, tail1)
				} else if ((hi > lo1) &&
					alEqual(cc2, "ge") &&
					alEqual(lTgt, lOut) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM)) &&
					((lo1 == 0) || alTruthy(xaBeA64PeepX16DeadTailP(tail0, x16OkP, 12)))) {
					return xaBeA64PeepEmitRange(r, lo1, hi, "cs", lOut, tail0)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Fuse sign-bit check `tbnz r, #63, L_out` (or un-inverted `tbz r, #63, L_mid; b L_out; L_mid:`) followed by
// `cmp r, #hi; b.gt/ge/le/lt` (`0 <= hi < 2^63`) into one unsigned `cmp r, #hi; b.hi/cs/ls/cc` without clobbering `x16`.
func xaBeA64PeepFoldTbnz63Range(ins any, r1 any, refM any, flagM any, copyM any) any {
	op := alHead(ins)
	if (!((alEq(op, alSym("tbnz")) || alEq(op, alSym("tbz"))) &&
		(nth(2, ins) == 63) &&
		(nth(1, ins) < 31) &&
		pairp(r1) &&
		pairp(alTail(r1)))) {
		return nil
	} else {
		r := nth(1, ins)
		s1 := func() any {
			if alEq(op, alSym("tbnz")) {
				return alCons(nth(3, ins), r1)
			} else if (pairp(alTail(alTail(r1))) &&
				alEq(alHead(alHead(r1)), alSym("b")) &&
				alEq(alHead(nth(1, r1)), alSym("lbl")) &&
				alEqual(nth(1, nth(1, r1)), nth(3, ins)) &&
				(!(refM == nil)) &&
				alEqual(alGet(refM, nth(3, ins)), 1)) {
				return alCons(nth(1, alHead(r1)), alTail(alTail(r1)))
			} else {
				return nil
			}
		}()
		if ((s1 == nil) || (!(pairp(alTail(s1)) && pairp(alTail(alTail(s1)))))) {
			return nil
		} else {
			lOut := alHead(s1)
			after1 := alTail(s1)
			c2 := alHead(after1)
			b2 := nth(1, after1)
			tail0 := alTail(alTail(after1))
			c2Ok := ((alEq(alHead(c2), alSym("cmp-i")) || alEq(alHead(c2), alSym("cmp-i12"))) &&
				(xaBeA64PeepCpReg(nth(1, c2), copyM) == r) &&
				(nth(2, c2) >= 0) &&
				(nth(2, c2) <= 4095) &&
				alEq(alHead(b2), alSym("bcond")))
			if (!alTruthy(c2Ok)) {
				return nil
			} else {
				c2Out := []any{alHead(c2), r, nth(2, c2)}
				cc2 := nth(1, b2)
				lTgt := nth(2, b2)
				tail1 := xaBeA64PeepRangeSkipB(tail0, lOut)
				if ((alEqual(cc2, "gt") || alEqual(cc2, "g")) &&
					alEqual(lTgt, lOut) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM))) {
					return alCons(c2Out, alCons([]any{alSym("bcond"), "hi", lOut}, tail0))
				} else if (alEqual(cc2, "ge") &&
					alEqual(lTgt, lOut) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM))) {
					return alCons(c2Out, alCons([]any{alSym("bcond"), "cs", lOut}, tail0))
				} else if (alEqual(cc2, "le") &&
					alTruthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM))) {
					return alCons(c2Out, alCons([]any{alSym("bcond"), "ls", lTgt}, tail1))
				} else if ((alEqual(cc2, "lt") || alEqual(cc2, "l")) &&
					alTruthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM))) {
					return alCons(c2Out, alCons([]any{alSym("bcond"), "cc", lTgt}, tail1))
				} else {
					return nil
				}
			}
		}
	}
}

// Skip leading `(lbl ...)` entries in `xs` to locate the first real instruction of a label block.
// local
func xaBeA64PeepSkipLbls(xs any) any {
	if (pairp(xs) && alEq(alHead(alHead(xs)), alSym("lbl"))) {
		return xaBeA64PeepSkipLbls(alTail(xs))
	} else {
		return xs
	}
}

// Optional fallthrough target immediately after a conditional branch (either a leading local label or an unconditional `b`).
// local
func xaBeA64PeepBrFallTgt(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (alEq(alHead(alHead(xs)), alSym("lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(1, alHead(xs))))) {
		return nth(1, alHead(xs))
	} else if alEq(alHead(alHead(xs)), alSym("b")) {
		return nth(1, alHead(xs))
	} else {
		return nil
	}
}

// Build forward-only `cmpbr-m` mapping non-backedge local labels whose body begins with `cmp-i; bcond` or `cbz`/`cbnz`
// to `(kind reg imm cc taken-tgt fall-tgt)` for static jump threading.
// local
func xaBeA64PeepBuildCmpbr(xs any, backM any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if (alEq(alHead(ins), alSym("lbl")) &&
			alTruthy(xaBeA64PeepLocalLblP(nth(1, ins))) &&
			(!(alHas(backM, nth(1, ins))))) {
			lbl := nth(1, ins)
			body := xaBeA64PeepSkipLbls(r1)
			i1 := func() any { if pairp(body) { return alHead(body) }; return nil }()
			r2 := func() any { if pairp(body) { return alTail(body) }; return nil }()
			if (pairp(i1) &&
				alEq(alHead(i1), alSym("cmp-i")) &&
				(nth(1, i1) < 31) &&
				pairp(r2) &&
				alEq(alHead(alHead(r2)), alSym("bcond"))) {
				b1 := alHead(r2)
				return xaBeA64PeepBuildCmpbr(
					r1,
					backM,
					alPut(m, lbl, []any{
						alSym("cmp"),
						nth(1, i1),
						nth(2, i1),
						nth(1, b1),
						nth(2, b1),
						xaBeA64PeepBrFallTgt(alTail(r2)),
					}),
				)
			} else if (pairp(i1) &&
				(alEq(alHead(i1), alSym("cbz")) || alEq(alHead(i1), alSym("cbnz"))) &&
				(nth(1, i1) < 31)) {
				return xaBeA64PeepBuildCmpbr(
					r1,
					backM,
					alPut(m, lbl, []any{alHead(i1), nth(1, i1), 0, "", nth(2, i1), xaBeA64PeepBrFallTgt(r2)}),
				)
			} else {
				return xaBeA64PeepBuildCmpbr(r1, backM, m)
			}
		} else {
			return xaBeA64PeepBuildCmpbr(r1, backM, m)
		}
	}
}

// Upgrade a 6-element `cfg` vector to an 8-element vector carrying `cmpbr-m` and `user-fn-p` (`xfn_*` entry) once at `peep-run-r6` entry.
// Only `xfn_*` functions run strictly after `_start` and `xa_init_program` finish initializing `rt_val_t`/`rt_val_empty_str`/`xsym_*`/`xbig_*`.
// local
func xaBeA64PeepCfgUpgrade(xs any, cfg any) any {
	userFnP := alAnd(
		pairp(xs),
		func() any {
			return alAnd(
				alEq(alHead(alHead(xs)), alSym("lbl")),
				func() any {
					return alAnd(
						stringp(alHead(alTail(alHead(xs)))),
						func() any {
							return xaBeA64StrPfxP(alHead(alTail(alHead(xs))), "xfn_")
						},
					)
				},
			)
		},
	)
	return []any{
		alVecRef(cfg, 0),
		alVecRef(cfg, 1),
		alVecRef(cfg, 2),
		alVecRef(cfg, 3),
		alVecRef(cfg, 4),
		alVecRef(cfg, 5),
		xaBeA64PeepBuildCmpbr(xs, alVecRef(cfg, 3), map[any]any{}),
		userFnP,
	}
}

// Try statically threading an unconditional `(b tgt)` through a forward `cmp-i; bcond` or `cbz`/`cbnz` label using `kt`.
// local
func xaBeA64PeepThreadCmpbr(tgt any, kt any, cmpbrM any, flagM any) any {
	if ((cmpbrM == nil) || (!(alHas(cmpbrM, tgt))) || ((alHead(kt) == nil) && (alTail(kt) == nil))) {
		return nil
	} else {
		ent := alGet(cmpbrM, tgt)
		kind := nth(0, ent)
		r := nth(1, ent)
		imm := nth(2, ent)
		cc := nth(3, ent)
		btgt := nth(4, ent)
		fl := nth(5, ent)
		cv := func() any { if (alHead(kt) == nil) { return nil }; return xaBeA64PeepAlGet(r, alHead(kt)) }()
		tv := func() any { if (alTail(kt) == nil) { return nil }; return xaBeA64PeepAlGet(r, alTail(kt)) }()
		stat := func() any {
			if alEq(kind, alSym("cmp")) {
				if numberp(cv) {
					return xaBeA64PeepEvalCmpCc(cc, cv, imm)
				} else if (alEq(cv, alSym("nz")) && (imm == 0) && (alEqual(cc, "eq") || alEqual(cc, "e"))) {
					return alSym("f")
				} else if (alEq(cv, alSym("nz")) && (imm == 0) && alEqual(cc, "ne")) {
					return true
				} else if ((!(tv == nil)) && (!((imm & 7) == tv)) && (alEqual(cc, "eq") || alEqual(cc, "e"))) {
					return alSym("f")
				} else if ((!(tv == nil)) && (!((imm & 7) == tv)) && alEqual(cc, "ne")) {
					return true
				} else {
					return alSym("unk")
				}
			} else if alEqual(cv, 0) {
				if alEq(kind, alSym("cbz")) {
					return true
				} else {
					return alSym("f")
				}
			} else if ((!(cv == nil)) || ((!(tv == nil)) && (!(tv == 0)))) {
				if alEq(kind, alSym("cbz")) {
					return alSym("f")
				} else {
					return true
				}
			} else {
				return alSym("unk")
			}
		}()
		if (alEq(stat, true) &&
			(!(alEqual(btgt, tgt))) &&
			((!(alEq(kind, alSym("cmp")))) || (!alTruthy(xaBeA64PeepLocalLblP(btgt))) || alHas(flagM, btgt))) {
			return btgt
		} else if (alEq(stat, alSym("f")) &&
			(!(fl == nil)) &&
			(!(alEqual(fl, tgt))) &&
			((!(alEq(kind, alSym("cmp")))) || (!alTruthy(xaBeA64PeepLocalLblP(fl))) || alHas(flagM, fl))) {
			return fl
		} else {
			return nil
		}
	}
}

// Update `ref-m` (saturated at 2) in 8-element `cfg` when `(b old-tgt)` threads to `(b new-tgt)`.
// Only an exact single-ref count (`1`) drops to 0; saturated counts (`>= 2`) stay saturated so live refs are never orphaned.
// local
func xaBeA64PeepCfgRetarget(cfg any, oldTgt any, newTgt any) any {
	rm0 := alVecRef(cfg, 0)
	rc := alGet(rm0, oldTgt)
	rm1 := func() any { if alEqual(rc, 1) { return alDel(rm0, oldTgt) }; return rm0 }()
	rm2 := func() any { if alTruthy(xaBeA64PeepLocalLblP(newTgt)) { return alPut(rm1, newTgt, func() any { if alHas(rm1, newTgt) { return 2 }; return 1 }()) }; return rm1 }()
	return []any{
		rm2,
		alVecRef(cfg, 1),
		alVecRef(cfg, 2),
		alVecRef(cfg, 3),
		alVecRef(cfg, 4),
		alVecRef(cfg, 5),
		alVecRef(cfg, 6),
		alVecRef(cfg, 7),
	}
}

// Look up known low-3-bit tag `0..7` for GPR `r` (treating `xzr=31` as 0), or nil if unknown.
// local
func xaBeA64PeepRegTag(r any, kt any) any {
	if (r == 31) {
		return 0
	} else if (alTail(kt) == nil) {
		return nil
	} else {
		return xaBeA64PeepAlGet(r, alTail(kt))
	}
}

// Static tag `(0..7)` for startup-initialized immutable global value slots loaded by `adr-ldr-x`, or nil.
// local
func xaBeA64PeepConstLblTag(lbl any) any {
	if (!stringp(lbl)) {
		return nil
	} else if (alEqual(lbl, "rt_val_t") || alTruthy(xaBeA64StrPfxP(lbl, "xsym_"))) {
		return 3
	} else if alEqual(lbl, "rt_val_empty_str") {
		return 2
	} else if alTruthy(xaBeA64StrPfxP(lbl, "xbig_")) {
		return 6
	} else {
		return nil
	}
}

// Compute updated `kt` `(const-m . tag-m)` after a single-GPR-def op in `peep-run-r6`, propagating tag-0 and user-fn const-data tags.
// local
func xaBeA64PeepKtForOp(op any, ins any, d any, kt any, userFnP any) any {
	if (!(d < 31)) {
		return kt
	} else {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("adr-ldr-x"):
			tv := func() any { if alTruthy(userFnP) { return xaBeA64PeepConstLblTag(nth(2, ins)) }; return nil }()
			if (tv == nil) {
				return xaBeA64PeepKtKill(d, kt)
			} else {
				return xaBeA64PeepKtSet(d, alSym("nz"), tv, kt)
			}
		case alSym("adr-lbl-add"):
			lbl := nth(2, ins)
			off := nth(3, ins)
			if (alTruthy(xaBeA64PeepAligned8LblP(lbl)) && (off >= 0) && (off <= 7)) {
				return xaBeA64PeepKtSet(d, alSym("nz"), off, kt)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		case alSym("add-i"), alSym("sub-i"):
			rn := nth(2, ins)
			ta := func() any { if ((rn < 31) && (!(alTail(kt) == nil))) { return xaBeA64PeepAlGet(rn, alTail(kt)) }; return nil }()
			if (ta == nil) {
				return xaBeA64PeepKtKill(d, kt)
			} else {
				return xaBeA64PeepKtSet(
					d,
					nil,
					(func() any { if alEq(op, alSym("sub-i")) { return alWrap((ta - nth(3, ins))) }; return alWrap((ta + nth(3, ins))) }() & 7),
					kt,
				)
			}
		case alSym("add-r"), alSym("sub-r"):
			ta := xaBeA64PeepRegTag(nth(2, ins), kt)
			tb := xaBeA64PeepRegTag(nth(3, ins), kt)
			if ((!(ta == nil)) && (!(tb == nil))) {
				return xaBeA64PeepKtSet(
					d,
					nil,
					(func() any { if alEq(op, alSym("sub-r")) { return alWrap((ta - tb)) }; return alWrap((ta + tb)) }() & 7),
					kt,
				)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		case alSym("add-r-lsl"), alSym("sub-r-lsl"):
			ta := xaBeA64PeepRegTag(nth(2, ins), kt)
			tb := xaBeA64PeepRegTag(nth(3, ins), kt)
			sh := nth(4, ins)
			if ((!(ta == nil)) && (sh >= 3)) {
				return xaBeA64PeepKtSet(d, nil, ta, kt)
			} else if ((!(ta == nil)) && (!(tb == nil)) && (sh >= 0) && (sh < 3)) {
				return xaBeA64PeepKtSet(
					d,
					nil,
					(func() any { if alEq(op, alSym("sub-r-lsl")) { return alWrap((ta - alWrap(alShl(tb, sh)))) }; return alWrap((ta + alWrap(alShl(tb, sh)))) }() & 7),
					kt,
				)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		case alSym("mul"):
			ta := xaBeA64PeepRegTag(nth(2, ins), kt)
			tb := xaBeA64PeepRegTag(nth(3, ins), kt)
			if (alEqual(ta, 0) || alEqual(tb, 0)) {
				return xaBeA64PeepKtSet(d, nil, 0, kt)
			} else if ((!(ta == nil)) && (!(tb == nil))) {
				return xaBeA64PeepKtSet(d, nil, (alWrap((ta * tb)) & 7), kt)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		case alSym("madd"), alSym("msub"):
			ta := xaBeA64PeepRegTag(nth(2, ins), kt)
			tb := xaBeA64PeepRegTag(nth(3, ins), kt)
			tc := xaBeA64PeepRegTag(nth(4, ins), kt)
			pt := func() any {
				if (alEqual(ta, 0) || alEqual(tb, 0)) {
					return 0
				} else if ((!(ta == nil)) && (!(tb == nil))) {
					return (alWrap((ta * tb)) & 7)
				} else {
					return nil
				}
			}()
			if ((!(pt == nil)) && (!(tc == nil))) {
				return xaBeA64PeepKtSet(
					d,
					nil,
					(func() any { if alEq(op, alSym("msub")) { return alWrap((tc - pt)) }; return alWrap((tc + pt)) }() & 7),
					kt,
				)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		case alSym("and-r"):
			ta := xaBeA64PeepRegTag(nth(2, ins), kt)
			tb := xaBeA64PeepRegTag(nth(3, ins), kt)
			if (alEqual(ta, 0) || alEqual(tb, 0)) {
				return xaBeA64PeepKtSet(d, nil, 0, kt)
			} else if ((!(ta == nil)) && (!(tb == nil))) {
				return xaBeA64PeepKtSet(d, nil, (ta & tb), kt)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		case alSym("orr-r"), alSym("eor-r"):
			ta := xaBeA64PeepRegTag(nth(2, ins), kt)
			tb := xaBeA64PeepRegTag(nth(3, ins), kt)
			if ((!(ta == nil)) && (!(tb == nil))) {
				return xaBeA64PeepKtSet(
					d,
					nil,
					func() any { if alEq(op, alSym("orr-r")) { return (ta | tb) }; return (ta ^ tb) }(),
					kt,
				)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		case alSym("neg-r"):
			ta := xaBeA64PeepRegTag(nth(2, ins), kt)
			if (!(ta == nil)) {
				return xaBeA64PeepKtSet(d, nil, (alWrap((0 - ta)) & 7), kt)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		case alSym("csel"):
			ta := xaBeA64PeepRegTag(nth(2, ins), kt)
			tb := xaBeA64PeepRegTag(nth(3, ins), kt)
			if ((!(ta == nil)) && (!(tb == nil)) && (ta == tb)) {
				return xaBeA64PeepKtSet(d, nil, ta, kt)
			} else {
				return xaBeA64PeepKtKill(d, kt)
			}
		default:
			return xaBeA64PeepKtKill(d, kt)
		}
	}
}

// Derive `ext-m` sign/zero-extension fact produced by a general-group op in `peep-run-r6-g7`, or nil.
// local
func xaBeA64PeepExtForOp(op any, ins any, extM any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("csel"):
		return xaBeA64PeepJoinExt(xaBeA64PeepRegExt(nth(2, ins), extM), xaBeA64PeepRegExt(nth(3, ins), extM))
	case alSym("csinc"):
		if (nth(3, ins) == 31) {
			return xaBeA64PeepJoinExt(xaBeA64PeepRegExt(nth(2, ins), extM), alCons(alSym("zext"), 0))
		} else {
			return nil
		}
	case alSym("csinv"):
		if (nth(3, ins) == 31) {
			return xaBeA64PeepJoinExt(xaBeA64PeepRegExt(nth(2, ins), extM), alCons(alSym("sext"), 0))
		} else {
			return nil
		}
	case alSym("and-r"):
		ea := xaBeA64PeepRegExt(nth(2, ins), extM)
		eb := xaBeA64PeepRegExt(nth(3, ins), extM)
		if (pairp(ea) && alEq(alHead(ea), alSym("zext")) && pairp(eb) && alEq(alHead(eb), alSym("zext"))) {
			return alCons(alSym("zext"), func() any { if (alTail(ea) <= alTail(eb)) { return alTail(ea) }; return alTail(eb) }())
		} else if (pairp(ea) && alEq(alHead(ea), alSym("zext"))) {
			return ea
		} else if (pairp(eb) && alEq(alHead(eb), alSym("zext"))) {
			return eb
		} else {
			return nil
		}
	case alSym("orr-r"), alSym("eor-r"):
		ea := xaBeA64PeepRegExt(nth(2, ins), extM)
		eb := xaBeA64PeepRegExt(nth(3, ins), extM)
		if (pairp(ea) && alEq(alHead(ea), alSym("zext")) && pairp(eb) && alEq(alHead(eb), alSym("zext"))) {
			return alCons(alSym("zext"), func() any { if (alTail(ea) >= alTail(eb)) { return alTail(ea) }; return alTail(eb) }())
		} else {
			return nil
		}
	case alSym("eor-bm"):
		if ((nth(3, ins) == 0) &&
			(nth(4, ins) == 0) &&
			alEqual(xaBeA64PeepRegExt(nth(2, ins), extM), alCons(alSym("zext"), 0))) {
			return alCons(alSym("zext"), 0)
		} else {
			return nil
		}
	default:
		return xaBeA64PeepOpExt(op)
	}
}

// Decode `-2^w` (`1 <= w <= 62`) materialized into `x16` by `orr-bm` or `movn`; return `w` or `-1`.
// local
func xaBeA64PeepNegPow2W(ins any) any {
	op := alHead(ins)
	if (alEq(op, alSym("orr-bm")) &&
		alEqual(nth(1, ins), 16) &&
		alEqual(nth(2, ins), 31) &&
		alTruthy(func() any {
			immr := nth(3, ins)
			imms := nth(4, ins)
			return ((immr >= 2) && (immr <= 63) && (imms == alWrap((immr - 1))))
		}())) {
		return alWrap((64 - nth(3, ins)))
	} else if (alEq(op, alSym("movn")) && alEqual(nth(1, ins), 16) && alEqual(nth(3, ins), 0)) {
		return xaBeA64ImmPow2K(alWrap((nth(2, ins) + 1)))
	} else {
		return -1
	}
}

// True when `ins` loads `+(2^w - 1)` into `x16` (`orr-bm` or `movz`).
// local
func xaBeA64PeepPosMaskWP(ins any, w any) any {
	op := alHead(ins)
	if (alEq(op, alSym("orr-bm")) &&
		alEqual(nth(1, ins), 16) &&
		alEqual(nth(2, ins), 31) &&
		alEqual(nth(3, ins), 0) &&
		alEqual(nth(4, ins), alWrap((w - 1)))) {
		return true
	} else if (alEq(op, alSym("movz")) && alEqual(nth(1, ins), 16) && alEqual(nth(3, ins), 0)) {
		return (xaBeA64ImmPow2K(alWrap((nth(2, ins) + 1))) == w)
	} else {
		return nil
	}
}

// Fuse signed bit-width range check `r < -2^w || r > 2^w - 1` (`1 <= w <= 62`, e.g. `i32` `w=31`, fixnum `w=60`)
// from 6 insns / 2 branches into 3 insns / 1 branch: `(sbfm 16 r 0 w); (cmp-r r 16); (bcond "ne"|"eq" tgt)`.
func xaBeA64PeepFoldSwidthRange(ins any, r1 any, flagM any, x16OkP any, copyM any) any {
	w := func() any { if alTruthy(x16OkP) { return xaBeA64PeepNegPow2W(ins) }; return -1 }()
	if ((w < 1) ||
		(!(pairp(r1) &&
			pairp(alTail(r1)) &&
			pairp(alTail(alTail(r1))) &&
			pairp(alTail(alTail(alTail(r1))))))) {
		return nil
	} else {
		cm1 := func() any { if (copyM == nil) { return nil }; return xaBeA64PeepAlDelCopy(16, copyM, nil) }()
		c1 := nth(0, r1)
		b1 := nth(1, r1)
		r0 := func() any {
			if (alEq(alHead(c1), alSym("cmp-r")) &&
				alEqual(nth(2, c1), 16) &&
				(nth(1, c1) < 29) &&
				(!(nth(1, c1) == 16))) {
				return xaBeA64PeepCpReg(nth(1, c1), cm1)
			} else {
				return -1
			}
		}()
		r := func() any { if ((r0 >= 0) && (r0 < 29) && (!(r0 == 16))) { return r0 }; return -1 }()
		if ((r < 0) ||
			(!(alEq(alHead(b1), alSym("bcond")))) ||
			(!(alEqual(nth(1, b1), "lt") || alEqual(nth(1, b1), "l")))) {
			return nil
		} else {
			lOut := nth(2, b1)
			after1 := alTail(alTail(r1))
			i3 := alHead(after1)
			hiPair := func() any {
				if (pairp(alTail(after1)) &&
					pairp(alTail(alTail(after1))) &&
					alTruthy(xaBeA64PeepPosMaskWP(i3, w)) &&
					alEq(alHead(alHead(alTail(after1))), alSym("cmp-r")) &&
					alEqual(nth(2, alHead(alTail(after1))), 16) &&
					(xaBeA64PeepCpReg(nth(1, alHead(alTail(after1))), cm1) == r) &&
					alEq(alHead(alHead(alTail(alTail(after1)))), alSym("bcond"))) {
					return alCons(alHead(alTail(alTail(after1))), alTail(alTail(alTail(after1))))
				} else if ((w <= 12) &&
					pairp(alTail(after1)) &&
					alEq(alHead(i3), alSym("cmp-i")) &&
					(xaBeA64PeepCpReg(nth(1, i3), cm1) == r) &&
					(nth(2, i3) == alWrap((alWrap(alShl(1, w)) - 1))) &&
					alEq(alHead(alHead(alTail(after1))), alSym("bcond"))) {
					return alCons(alHead(alTail(after1)), alTail(alTail(after1)))
				} else {
					return nil
				}
			}()
			if (hiPair == nil) {
				return nil
			} else {
				b2 := alHead(hiPair)
				tail0 := alTail(hiPair)
				cc2 := nth(1, b2)
				lTgt := nth(2, b2)
				tail1 := xaBeA64PeepRangeSkipB(tail0, lOut)
				if ((alEqual(cc2, "gt") || alEqual(cc2, "g")) &&
					alEqual(lTgt, lOut) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM)) &&
					alTruthy(xaBeA64PeepX16DeadTailP(tail0, x16OkP, 12))) {
					return alCons([]any{alSym("sbfm"), 16, r, 0, w}, alCons([]any{alSym("cmp-r"), r, 16}, alCons([]any{alSym("bcond"), "ne", lOut}, tail0)))
				} else if (alEqual(cc2, "le") &&
					alTruthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM)) &&
					alTruthy(xaBeA64PeepX16DeadTailP(tail1, x16OkP, 12))) {
					return alCons([]any{alSym("sbfm"), 16, r, 0, w}, alCons([]any{alSym("cmp-r"), r, 16}, alCons([]any{alSym("bcond"), "eq", lTgt}, tail1)))
				} else if (alEqual(cc2, "le") &&
					pairp(tail0) &&
					alEq(alHead(alHead(tail0)), alSym("b")) &&
					alEqual(alHead(alTail(alHead(tail0))), lOut) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail0, lTgt, flagM)) &&
					alTruthy(xaBeA64PeepX16DeadTailP(tail0, x16OkP, 12))) {
					return alCons([]any{alSym("sbfm"), 16, r, 0, w}, alCons([]any{alSym("cmp-r"), r, 16}, alCons([]any{alSym("bcond"), "eq", lTgt}, tail0)))
				} else {
					return nil
				}
			}
		}
	}
}

// Return an NZCV 4-bit immediate (`N=8, Z=4, C=2, V=1`) that forces condition `cc` to evaluate TRUE, or nil if unsupported.
// local
func xaBeA64PeepCcNzcvTrue(cc any) any {
	if (alEqual(cc, "eq") ||
		alEqual(cc, "e") ||
		alEqual(cc, "le") ||
		alEqual(cc, "ls") ||
		alEqual(cc, "be")) {
		return 4
	} else if (alEqual(cc, "ne") ||
		alEqual(cc, "ge") ||
		alEqual(cc, "gt") ||
		alEqual(cc, "g") ||
		alEqual(cc, "cc") ||
		alEqual(cc, "lo") ||
		alEqual(cc, "b") ||
		alEqual(cc, "pl")) {
		return 0
	} else if (alEqual(cc, "lt") || alEqual(cc, "l") || alEqual(cc, "mi")) {
		return 8
	} else if (alEqual(cc, "cs") ||
		alEqual(cc, "hs") ||
		alEqual(cc, "ae") ||
		alEqual(cc, "hi") ||
		alEqual(cc, "a")) {
		return 2
	} else {
		return nil
	}
}

// Fuse two same-target branches `(bcond cc1 tgt) (cmp-i r2 imm5) (bcond cc2 tgt)` (`0 <= imm5 <= 31`) or
// `(bcond cc1 tgt) (cbz/cbnz r2 tgt)` into one branchless `(ccmp-i r2 imm5 nzcv (inv cc1)) (bcond cc2 tgt)`.
func xaBeA64PeepFoldCcmp(ins any, r1 any, flagM any, copyM any) any {
	if ((!(alEq(alHead(ins), alSym("bcond")))) || (flagM == nil) || (!pairp(r1))) {
		return nil
	} else {
		cc1 := nth(1, ins)
		tgt := nth(2, ins)
		inv1 := func() any { if (xaBeA64CcCode(cc1) < 14) { return xaBeA64InvertCc(cc1) }; return nil }()
		i1 := alHead(r1)
		op1 := alHead(i1)
		if (inv1 == nil) {
			return nil
		} else if (alEq(op1, alSym("cmp-i")) &&
			(nth(1, i1) < 31) &&
			(nth(2, i1) >= 0) &&
			(nth(2, i1) <= 31) &&
			pairp(alTail(r1)) &&
			alEq(alHead(alHead(alTail(r1))), alSym("bcond")) &&
			alEqual(nth(2, alHead(alTail(r1))), tgt)) {
			b2 := alHead(alTail(r1))
			cc2 := nth(1, b2)
			nzcv := xaBeA64PeepCcNzcvTrue(cc2)
			tail := alTail(alTail(r1))
			r2 := xaBeA64PeepCpReg(nth(1, i1), copyM)
			if ((!(nzcv == nil)) && (r2 < 31) && alTruthy(xaBeA64PeepFlagsDeadBothP(tail, tgt, flagM))) {
				return alCons([]any{alSym("ccmp-i"), r2, nth(2, i1), nzcv, inv1}, alCons(b2, tail))
			} else {
				return nil
			}
		} else if ((alEq(op1, alSym("cbz")) || alEq(op1, alSym("cbnz"))) &&
			(nth(1, i1) < 31) &&
			alEqual(nth(2, i1), tgt)) {
			tail := alTail(r1)
			r2 := xaBeA64PeepCpReg(nth(1, i1), copyM)
			isZ := alEq(op1, alSym("cbz"))
			if ((r2 < 31) && alTruthy(xaBeA64PeepFlagsDeadBothP(tail, tgt, flagM))) {
				return alCons([]any{alSym("ccmp-i"), r2, 0, func() any { if alTruthy(isZ) { return 4 }; return 0 }(), inv1}, alCons([]any{alSym("bcond"), func() any { if alTruthy(isZ) { return "eq" }; return "ne" }(), tgt}, tail))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Collect labels referenced by non-branch forms (`adr-lbl`/`u64-lbl`/`addr`/etc.) that must not be deduplicated.
// local
func xaBeA64PeepTrapNonbrRefs(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("u64-lbl"), alSym("addr"):
			return xaBeA64PeepTrapNonbrRefs(alTail(xs), alPut(m, nth(1, ins), true))
		case alSym("bl"):
			return xaBeA64PeepTrapNonbrRefs(
				alTail(xs),
				func() any { if alTruthy(xaBeA64PeepLocalLblP(nth(1, ins))) { return alPut(m, nth(1, ins), true) }; return m }(),
			)
		case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-ldr-w"), alSym("adr-ldr-h"), alSym("adr-ldr-b"), alSym("adrp-lbl"), alSym("adrp-add-lbl"), alSym("adrp-ldr-lbl"):
			return xaBeA64PeepTrapNonbrRefs(alTail(xs), alPut(m, nth(2, ins), true))
		case alSym("adr-str-x"), alSym("adr-str-w"), alSym("adr-str-h"), alSym("adr-str-b"), alSym("adrp-str-lbl"):
			return xaBeA64PeepTrapNonbrRefs(alTail(xs), alPut(m, nth(3, ins), true))
		default:
			return xaBeA64PeepTrapNonbrRefs(alTail(xs), m)
		}
	}
}

// True when `lbl` is a verified noreturn trap target safe inside a deduplicated cold `(brk ...)` stub.
// local
func xaBeA64PeepTrapBlOkP(lbl any) any {
	return alAnd(
		stringp(lbl),
		func() any {
			return alAnd(
				(!(alEqual(lbl, "rt_err_i64_msg"))),
				func() any {
					return alOr(
						xaBeA64PeepNoreturnTrapP(lbl),
						func() any {
							return alOr(
								xaBeA64StrPfxP(lbl, "rt_err_"),
								func() any {
									return (alEqual(lbl, "rt_b_error") ||
										alEqual(lbl, "rt_fatal_str") ||
										alEqual(lbl, "rt_fx_ovf") ||
										alEqual(lbl, "rt_type_err") ||
										alEqual(lbl, "rt_bad_ret") ||
										alEqual(lbl, "rt_error") ||
										alEqual(lbl, "rt_unwind_return"))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Extract a short (`1..6` insns) branch-free noreturn trap body ending in `(brk ...)` starting at `xs`; returns `(body . after)` or nil.
// local
func xaBeA64PeepTrapTake(xs any, acc any, n any) any {
	if ((xs == nil) || (n >= 6)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("brk")) {
			return alCons(reverse(alCons(ins, acc)), alTail(xs))
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("blr")) ||
			(alEq(op, alSym("bl")) && (!(alTruthy(xaBeA64PeepTrapBlOkP(nth(1, ins))))))) {
			return nil
		} else {
			return xaBeA64PeepTrapTake(alTail(xs), alCons(ins, acc), alWrap((n + 1)))
		}
	}
}

// Scan `xs` for identical unreachable-by-fallthrough local-labeled `(brk ...)` cold stubs, building `dup-m` (`L_dup -> L_first`).
// local
func xaBeA64PeepTrapScan(xs any, deadFt any, nonbrM any, seenM any, dupM any) any {
	if (xs == nil) {
		return dupM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alTruthy(deadFt) &&
			alEq(op, alSym("lbl")) &&
			alTruthy(xaBeA64PeepLocalLblP(nth(1, ins))) &&
			(!(alHas(nonbrM, nth(1, ins))))) {
			tk := xaBeA64PeepTrapTake(r1, nil, 0)
			if (tk == nil) {
				return xaBeA64PeepTrapScan(r1, nil, nonbrM, seenM, dupM)
			} else {
				l := nth(1, ins)
				body := alHead(tk)
				first := alGet(seenM, body)
				if (first == nil) {
					return xaBeA64PeepTrapScan(alTail(tk), true, nonbrM, alPut(seenM, body, l), dupM)
				} else {
					return xaBeA64PeepTrapScan(alTail(tk), true, nonbrM, seenM, alPut(dupM, l, first))
				}
			}
		} else {
			dft1 := (alEq(op, alSym("b")) ||
				alEq(op, alSym("b-far")) ||
				alEq(op, alSym("ret")) ||
				alEq(op, alSym("brk")))
			return xaBeA64PeepTrapScan(r1, dft1, nonbrM, seenM, dupM)
		}
	}
}

// Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (brk ...)` stubs.
// local
func xaBeA64PeepTrapRw(xs any, dupM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alEq(op, alSym("lbl")) && alHas(dupM, nth(1, ins))) {
			tk := xaBeA64PeepTrapTake(r1, nil, 0)
			if (tk == nil) {
				return xaBeA64PeepTrapRw(r1, dupM, alCons(ins, acc))
			} else {
				return xaBeA64PeepTrapRw(alTail(tk), dupM, acc)
			}
		} else if (alEq(op, alSym("b")) || alEq(op, alSym("b-far"))) {
			hit := alGet(dupM, nth(1, ins))
			return xaBeA64PeepTrapRw(
				r1,
				dupM,
				alCons(func() any { if (hit == nil) { return ins }; return []any{op, hit} }(), acc),
			)
		} else if (alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbnz-far"))) {
			hit := alGet(dupM, nth(2, ins))
			return xaBeA64PeepTrapRw(
				r1,
				dupM,
				alCons(func() any { if (hit == nil) { return ins }; return []any{op, nth(1, ins), hit} }(), acc),
			)
		} else if (alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbnz-far"))) {
			hit := alGet(dupM, nth(3, ins))
			return xaBeA64PeepTrapRw(
				r1,
				dupM,
				alCons(func() any { if (hit == nil) { return ins }; return []any{op, nth(1, ins), nth(2, ins), hit} }(), acc),
			)
		} else {
			return xaBeA64PeepTrapRw(r1, dupM, alCons(ins, acc))
		}
	}
}

// True when store `ins` writes any byte of the TC catch-record top `[x28 + 208, x28 + 216)`.
// local
func xaBeA64PeepCtopStoreP(ins any) any {
	op := alHead(ins)
	w := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("str-x"), alSym("stur-x"), alSym("str-d"), alSym("stur-d"):
			return 8
		case alSym("str-w"), alSym("stur-w"), alSym("str-s"), alSym("stur-s"):
			return 4
		case alSym("str-h"), alSym("stur-h"):
			return 2
		case alSym("str-b"), alSym("stur-b"):
			return 1
		case alSym("str-q"), alSym("stur-q"), alSym("stp-off"), alSym("stp-d-off"):
			return 16
		case alSym("stp-q-off"):
			return 32
		default:
			return 0
		}
	}()
	pp := (alEq(op, alSym("stp-off")) || alEq(op, alSym("stp-d-off")) || alEq(op, alSym("stp-q-off")))
	o := func() any {
		if (w == 0) {
			return 0
		} else if (!alTruthy(pp)) {
			return nth(3, ins)
		} else if alEq(op, alSym("stp-q-off")) {
			return alWrap((nth(4, ins) * 16))
		} else {
			return alWrap((nth(4, ins) * 8))
		}
	}()
	return ((w > 0) &&
		alEqual(func() any { if alTruthy(pp) { return nth(3, ins) }; return nth(2, ins) }(), 28) &&
		(o < 216) &&
		(alWrap((o + w)) > 208))
}

// True when `xs` writes the TC catch-record top `[x28 + 208]`, disabling trap deduplication across handler depths.
// local
func xaBeA64PeepHasCatchTopP(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaBeA64PeepCtopStoreP(alHead(xs))) {
		return true
	} else {
		return xaBeA64PeepHasCatchTopP(alTail(xs))
	}
}

// Deduplicate identical local-labeled cold `(brk ...)` trap stubs inside a function (zero-alloc when <2 `brk`s or no dups).
func xaBeA64PeepDedupTraps(xs any) any {
	if ((xaBeA64IrCountOpLoop(xs, alSym("brk"), 0) < 2) || alTruthy(xaBeA64PeepHasCatchTopP(xs))) {
		return xs
	} else {
		nonbrM := xaBeA64PeepTrapNonbrRefs(xs, map[any]any{})
		dupM := xaBeA64PeepTrapScan(xs, nil, nonbrM, map[any]any{}, map[any]any{})
		if (alLen(dupM) == 0) {
			return xs
		} else {
			return xaBeA64PeepTrapRw(xs, dupM, nil)
		}
	}
}

// Public wrapper for signed range-check fusion with empty `copy-m`.
func xaBeA64PeepFoldRange(r any, lo any, r1 any, refM any, flagM any, x16OkP any) any {
	return xaBeA64PeepFoldRangeCm(r, lo, r1, refM, flagM, x16OkP, nil)
}

// Record/intersect forward-only incoming edge state `(copy and slot ext const tag csig mvclr)` at local label `tgt`.
// Strip `x16`/`x17` from every register-tracked map to preserve strict intra-block scratch register discipline.
func xaBeA64PeepRecordEdge(tgt any, copyM any, andM any, slotM any, extM any, kt any, cmpSig any, mvclrP any, backM any, edgeM any) any {
	if ((!alTruthy(xaBeA64PeepLocalLblP(tgt))) || alHas(backM, tgt)) {
		return edgeM
	} else {
		cm0 := func() any { if (copyM == nil) { return nil }; return xaBeA64PeepAlDelCopy(17, xaBeA64PeepAlDelCopy(16, copyM, nil), nil) }()
		am0 := func() any { if (andM == nil) { return nil }; return xaBeA64PeepAlDelAnd(17, xaBeA64PeepAlDelAnd(16, andM, nil), nil) }()
		sm0 := func() any { if (slotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(17, xaBeA64PeepAlDelSlotReg(16, slotM, nil), nil) }()
		em0 := func() any { if (extM == nil) { return nil }; return xaBeA64PeepAlDelExt(17, xaBeA64PeepAlDelExt(16, extM, nil), nil) }()
		kc0 := xaBeA64PeepAlDelKey(17, xaBeA64PeepAlDelKey(16, alHead(kt)))
		kt0 := xaBeA64PeepAlDelKey(17, xaBeA64PeepAlDelKey(16, alTail(kt)))
		cs0 := xaBeA64PeepCsigKill(17, xaBeA64PeepCsigKill(16, cmpSig))
		if (!(alHas(edgeM, tgt))) {
			return alPut(edgeM, tgt, []any{cm0, am0, sm0, em0, kc0, kt0, cs0, mvclrP})
		} else {
			prev := alGet(edgeM, tgt)
			return alPut(edgeM, tgt, []any{
				xaBeA64PeepAlIsect(nth(0, prev), cm0, nil),
				xaBeA64PeepAlIsect(nth(1, prev), am0, nil),
				xaBeA64PeepAlIsect(nth(2, prev), sm0, nil),
				xaBeA64PeepAlIsect(nth(3, prev), em0, nil),
				xaBeA64PeepConstIsect(nth(4, prev), kc0, nil),
				xaBeA64PeepAlIsect(nth(5, prev), kt0, nil),
				func() any { if alEqual(nth(6, prev), cs0) { return cs0 }; return nil }(),
				alAnd(nth(7, prev), func() any { return mvclrP }),
			})
		}
	}
}

// Derive branch-sensitive `(taken-kt . fall-kt)` for `(bcond cc tgt)` using `cmp-sig` and `and-m`.
func xaBeA64PeepRefineBcond(cc any, cmpSig any, andM any, kt any) any {
	if (cmpSig == nil) {
		return alCons(kt, kt)
	} else {
		ci := nth(0, cmpSig)
		cop := alHead(ci)
		if (alEq(cop, alSym("cmp-i")) && (nth(1, ci) < 31)) {
			r := nth(1, ci)
			imm := nth(2, ci)
			amHit := func() any { if ((imm >= 0) && (imm <= 7) && (!(andM == nil))) { return xaBeA64PeepAlGet(r, andM) }; return nil }()
			tagBase := func() any {
				if (pairp(amHit) &&
					alEq(nth(1, amHit), alSym("and-bm")) &&
					alEqual(nth(2, amHit), 0) &&
					alEqual(nth(3, amHit), 2)) {
					return nth(0, amHit)
				} else {
					return -1
				}
			}()
			eqKt0 := xaBeA64PeepKtSet(r, imm, (imm & 7), kt)
			eqKt := func() any { if (tagBase >= 0) { return xaBeA64PeepKtSet(tagBase, xaBeA64PeepAlGet(tagBase, alHead(eqKt0)), imm, eqKt0) }; return eqKt0 }()
			neKt := func() any { if ((imm == 0) && (xaBeA64PeepAlGet(r, alHead(kt)) == nil)) { return xaBeA64PeepKtSet(r, alSym("nz"), xaBeA64PeepAlGet(r, alTail(kt)), kt) }; return kt }()
			if (alEqual(cc, "eq") || alEqual(cc, "e")) {
				return alCons(eqKt, neKt)
			} else if alEqual(cc, "ne") {
				return alCons(neKt, eqKt)
			} else {
				return alCons(kt, kt)
			}
		} else if (alEq(cop, alSym("tst-bm")) &&
			(nth(1, ci) < 31) &&
			alEqual(nth(2, ci), 0) &&
			alEqual(nth(3, ci), 2)) {
			r := nth(1, ci)
			zKt0 := xaBeA64PeepKtSet(r, xaBeA64PeepAlGet(r, alHead(kt)), 0, kt)
			ohit := func() any { if (andM == nil) { return nil }; return xaBeA64PeepAlGet(r, andM) }()
			zKt := func() any {
				if (pairp(ohit) && alEq(nth(1, ohit), alSym("orr-r"))) {
					ra := nth(0, ohit)
					rb := nth(2, ohit)
					kt1 := xaBeA64PeepKtSet(ra, xaBeA64PeepAlGet(ra, alHead(zKt0)), 0, zKt0)
					return xaBeA64PeepKtSet(rb, xaBeA64PeepAlGet(rb, alHead(kt1)), 0, kt1)
				} else {
					return zKt0
				}
			}()
			if (alEqual(cc, "eq") || alEqual(cc, "e")) {
				return alCons(zKt, kt)
			} else if alEqual(cc, "ne") {
				return alCons(kt, zKt)
			} else {
				return alCons(kt, kt)
			}
		} else {
			return alCons(kt, kt)
		}
	}
}

// Update `kt` after an `and-bm`/`and-bm0` instruction (propagating tag-extract constants, cleared low-3-bit tag0, or preserved low tags).
// local
func xaBeA64PeepKtAndBm(op any, d any, rn any, immr any, imms any, kt any) any {
	rt := func() any { if ((rn < 31) && (!(alTail(kt) == nil))) { return xaBeA64PeepAlGet(rn, alTail(kt)) }; return nil }()
	if (alEq(op, alSym("and-bm")) && (immr == 0) && (imms == 2) && (!(rt == nil))) {
		return xaBeA64PeepKtSet(d, rt, rt, kt)
	} else if (alEq(op, alSym("and-bm")) && (immr >= 1) && (immr <= 61) && (imms == alWrap((immr - 1)))) {
		return xaBeA64PeepKtSet(d, nil, 0, kt)
	} else if (alEq(op, alSym("and-bm")) && (immr == 0) && (imms >= 2) && (!(rt == nil))) {
		return xaBeA64PeepKtSet(d, nil, rt, kt)
	} else {
		return xaBeA64PeepKtKill(d, kt)
	}
}

// Single-pass O(n) forward AArch64 peephole optimizer with forward-edge state intersection (`edge-m`),
// branch-sensitive `const-m`/`tag-m` propagation, static branch folding, compare-branch jump threading,
// signed range-check fusion, `[x28+224]` clear tracking, and `fpd-env` x29-derived alias tracking.
// `cfg` is `(vec ref-m flag-m ret1-m back-m sv-m x16-ok-p [cmpbr-m])`.
func xaBeA64PeepRunR6(xs any, cfg any, safeSlotMin any, fpdEnv any, fpd any, copyM any, andM any, slotM0 any, qslotM0 any, extM any, kt any, cmpSig any, mvclrP any, edgeM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if ((acc == nil) && (alLen(cfg) == 6)) {
		return xaBeA64PeepRunR6(
			xs,
			xaBeA64PeepCfgUpgrade(xs, cfg),
			safeSlotMin,
			fpdEnv,
			fpd,
			copyM,
			andM,
			slotM0,
			qslotM0,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			acc,
		)
	} else {
		ins0 := alHead(xs)
		ins := func() any { if (copyM == nil) { return ins0 }; return xaBeA64PeepCopyPropFpd(ins0, copyM, fpd) }()
		r1 := alTail(xs)
		op := alHead(ins)
		fpdHit := alAnd((!(fpd == 0)), func() any { return xaBeA64PeepFpdStoreHitP(ins, fpd) })
		slotM := func() any { if alTruthy(fpdHit) { return nil }; return slotM0 }()
		qslotM := func() any { if alTruthy(fpdHit) { return nil }; return qslotM0 }()
		fpd1 := func() any { if (fpdEnv == nil) { return 0 }; return xaBeA64PeepFpdStep(ins, fpd, fpdEnv, safeSlotMin) }()
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			lbl := alHead(alTail(ins))
			refM := alVecRef(cfg, 0)
			backM := alVecRef(cfg, 3)
			fallP := ((acc == nil) ||
				(!(alTruthy(func() any {
					__xar_case_k_2 := alHead(alHead(acc))
					switch __xar_case_k_2 {
					case alSym("b"), alSym("b-far"), alSym("ret"), alSym("brk"), alSym("br"):
						return true
					default:
						return nil
					}
				}()))))
			acc1 := xaBeA64PeepTrimAccLbl(acc, lbl)
			if (alTruthy(xaBeA64PeepLocalLblP(lbl)) && (!(alHas(refM, lbl)))) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc1,
				)
			} else if (alTruthy(xaBeA64PeepLocalLblP(lbl)) && (!(alHas(backM, lbl))) && alHas(edgeM, lbl)) {
				ec := alGet(edgeM, lbl)
				cmIn := func() any { if alTruthy(fallP) { return xaBeA64PeepAlIsect(copyM, nth(0, ec), nil) }; return nth(0, ec) }()
				amIn := func() any { if alTruthy(fallP) { return xaBeA64PeepAlIsect(andM, nth(1, ec), nil) }; return nth(1, ec) }()
				smIn := func() any { if alTruthy(fallP) { return xaBeA64PeepAlIsect(slotM, nth(2, ec), nil) }; return nth(2, ec) }()
				emIn := func() any { if alTruthy(fallP) { return xaBeA64PeepAlIsect(extM, nth(3, ec), nil) }; return nth(3, ec) }()
				kcIn := func() any { if alTruthy(fallP) { return xaBeA64PeepConstIsect(alHead(kt), nth(4, ec), nil) }; return nth(4, ec) }()
				ktIn := func() any { if alTruthy(fallP) { return xaBeA64PeepAlIsect(alTail(kt), nth(5, ec), nil) }; return nth(5, ec) }()
				csIn := func() any { if alTruthy(fallP) { return func() any { if alEqual(cmpSig, nth(6, ec)) { return cmpSig }; return nil }() }; return nth(6, ec) }()
				mvIn := func() any { if alTruthy(fallP) { return alAnd(mvclrP, func() any { return nth(7, ec) }) }; return nth(7, ec) }()
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					cmIn,
					amIn,
					smIn,
					nil,
					emIn,
					alCons(kcIn, ktIn),
					csIn,
					mvIn,
					edgeM,
					alCons(ins, acc1),
				)
			} else {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					nil,
					nil,
					nil,
					nil,
					nil,
					alCons(nil, nil),
					nil,
					nil,
					edgeM,
					alCons(ins, acc1),
				)
			}
		case alSym("mov-rr"):
			d := alHead(alTail(ins))
			s := nth(2, ins)
			fmo := func() any {
				if ((d < 31) && (s < 31) && (!(d == 29)) && (!(d == s)) && pairp(r1)) {
					f0 := xaBeA64PeepFoldMovOp(d, s, alHead(r1))
					if (!(f0 == nil)) {
						return f0
					} else {
						return xaBeA64PeepFoldMovMem(d, s, alHead(r1), alTail(r1))
					}
				} else {
					return nil
				}
			}()
			fmc := func() any { if ((fmo == nil) && (d < 31) && (s < 31) && (!(d == 29)) && (!(d == s))) { return xaBeA64PeepFoldMovCmpBr(d, s, r1, alVecRef(cfg, 2)) }; return nil }()
			if alEqual(d, s) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if (!(fmo == nil)) {
				return xaBeA64PeepRunR6(
					alCons(fmo, alTail(r1)),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if (!(fmc == nil)) {
				return xaBeA64PeepRunR6(
					fmc,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if ((d < 31) && (!(d == 29)) && pairp(r1) && alTruthy(xaBeA64PeepKillsGprP(alHead(r1), d))) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if ((d < 31) &&
				(s < 31) &&
				(!(copyM == nil)) &&
				alTruthy(func() any {
					c1 := xaBeA64PeepAlGet(d, copyM)
					c2 := xaBeA64PeepAlGet(s, copyM)
					return (((!(c1 == nil)) && (c1 == s)) || ((!(c2 == nil)) && (c2 == d)))
				}())) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if ((d < 31) && (s < 31)) {
				cm1 := alCons(alCons(d, s), func() any { if (copyM == nil) { return nil }; return xaBeA64PeepAlDelCopy(d, copyM, nil) }())
				am1 := func() any { if (andM == nil) { return nil }; return xaBeA64PeepAlDelAnd(d, andM, nil) }()
				fpRef := (s == 29)
				sm1 := func() any {
					if alTruthy(fpRef) {
						return nil
					} else if (slotM == nil) {
						return nil
					} else {
						return xaBeA64PeepAlDelSlotReg(d, slotM, nil)
					}
				}()
				qsm1 := func() any { if alTruthy(fpRef) { return nil }; return qslotM }()
				sext := func() any { if (extM == nil) { return nil }; return xaBeA64PeepAlGet(s, extM) }()
				em0 := func() any { if (extM == nil) { return nil }; return xaBeA64PeepAlDelExt(d, extM, nil) }()
				em1 := func() any { if (sext == nil) { return em0 }; return alCons(alCons(d, sext), em0) }()
				sc := func() any { if (alHead(kt) == nil) { return nil }; return xaBeA64PeepAlGet(s, alHead(kt)) }()
				st := func() any { if (alTail(kt) == nil) { return nil }; return xaBeA64PeepAlGet(s, alTail(kt)) }()
				kt1 := xaBeA64PeepKtSet(d, sc, st, kt)
				cs1 := xaBeA64PeepCsigKill(d, cmpSig)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					cm1,
					am1,
					sm1,
					qsm1,
					em1,
					kt1,
					cs1,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			} else {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					nil,
					nil,
					nil,
					nil,
					nil,
					alCons(nil, nil),
					nil,
					nil,
					edgeM,
					alCons(ins, acc),
				)
			}
		case alSym("b"):
			tgt := alHead(alTail(ins))
			backM := alVecRef(cfg, 3)
			th := xaBeA64PeepThreadCmpbr(tgt, kt, alVecRef(cfg, 6), alVecRef(cfg, 1))
			if (!(th == nil)) {
				return xaBeA64PeepRunR6(
					alCons([]any{alSym("b"), th}, r1),
					xaBeA64PeepCfgRetarget(cfg, tgt, th),
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if alTruthy(xaBeA64PeepLeadingLblP(r1, tgt)) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if (pairp(acc) &&
				alTruthy(func() any {
					op0 := alHead(alHead(acc))
					return alAnd(
						(alEq(op0, alSym("bcond")) ||
							alEq(op0, alSym("cbz")) ||
							alEq(op0, alSym("cbnz")) ||
							alEq(op0, alSym("tbz")) ||
							alEq(op0, alSym("tbnz"))),
						func() any {
							return xaBeA64PeepLeadingLblP(r1, xaBeA64PeepBrTgt(alHead(acc)))
						},
					)
				}())) {
				inv := xaBeA64PeepInvertBr(alHead(acc), tgt)
				em1 := xaBeA64PeepRecordEdge(tgt, copyM, andM, slotM, extM, kt, cmpSig, mvclrP, backM, edgeM)
				if (!(inv == nil)) {
					return xaBeA64PeepRunR6(
						r1,
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						nil,
						nil,
						nil,
						nil,
						nil,
						alCons(nil, nil),
						nil,
						nil,
						em1,
						alCons(inv, alTail(acc)),
					)
				} else {
					return xaBeA64PeepRunR6(
						r1,
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						nil,
						nil,
						nil,
						nil,
						nil,
						alCons(nil, nil),
						nil,
						nil,
						em1,
						alCons(ins, acc),
					)
				}
			} else {
				em1 := xaBeA64PeepRecordEdge(tgt, copyM, andM, slotM, extM, kt, cmpSig, mvclrP, backM, edgeM)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					nil,
					nil,
					nil,
					nil,
					nil,
					alCons(nil, nil),
					nil,
					nil,
					em1,
					alCons(ins, acc),
				)
			}
		default:
			return xaBeA64PeepRunR6G2(
				cfg,
				safeSlotMin,
				fpdEnv,
				copyM,
				andM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
				ins,
				r1,
				op,
				slotM,
				qslotM,
				fpd1,
			)
		}
	}
}

// Dispatch group 2 of `xa-be-a64-peep-run-r6` covering the `bcond cbz cbnz tbz tbnz` arm, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g3`.
// local
func xaBeA64PeepRunR6G2(cfg any, safeSlotMin any, fpdEnv any, copyM any, andM any, extM any, kt any, cmpSig any, mvclrP any, edgeM any, acc any, ins any, r1 any, op any, slotM any, qslotM any, fpd1 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"):
		tgt := xaBeA64PeepBrTgt(ins)
		refM := alVecRef(cfg, 0)
		flagM := alVecRef(cfg, 1)
		r1s := xaBeA64PeepSkipUnrefLbls(r1, refM)
		backM := alVecRef(cfg, 3)
		selectEx := xaBeA64PeepFoldSelectEx(ins, r1, tgt, refM, backM, flagM, alVecRef(cfg, 5))
		tbr := func() any { if (selectEx == nil) { return xaBeA64PeepFoldTbnz63Range(ins, r1, refM, flagM, copyM) }; return nil }()
		ccmp := func() any { if ((selectEx == nil) && (tbr == nil) && alEq(op, alSym("bcond"))) { return xaBeA64PeepFoldCcmp(ins, r1, flagM, copyM) }; return nil }()
		td := func() any { if ((selectEx == nil) && (tbr == nil) && (ccmp == nil)) { return xaBeA64PeepFoldTailDiamond(ins, r1, tgt, refM, backM) }; return nil }()
		stat := func() any {
			if (alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) {
				cv := func() any { if (alHead(kt) == nil) { return nil }; return xaBeA64PeepAlGet(nth(1, ins), alHead(kt)) }()
				if (cv == nil) {
					return alSym("unk")
				} else if alEqual(cv, 0) {
					if alEq(op, alSym("cbz")) {
						return true
					} else {
						return alSym("f")
					}
				} else {
					if alEq(op, alSym("cbz")) {
						return alSym("f")
					} else {
						return true
					}
				}
			} else if (alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) {
				r := nth(1, ins)
				bit := nth(2, ins)
				cv := func() any { if (alHead(kt) == nil) { return nil }; return xaBeA64PeepAlGet(r, alHead(kt)) }()
				tv := func() any { if ((bit <= 2) && (!(alTail(kt) == nil))) { return xaBeA64PeepAlGet(r, alTail(kt)) }; return nil }()
				if (numberp(cv) && ((bit <= 59) || (bit == 63))) {
					setP := func() any { if (bit == 63) { return (cv < 0) }; return (!((cv & alWrap(alShl(1, bit))) == 0)) }()
					if alEq(op, alSym("tbnz")) {
						if alTruthy(setP) {
							return true
						} else {
							return alSym("f")
						}
					} else if alTruthy(setP) {
						return alSym("f")
					} else {
						return true
					}
				} else if (!(tv == nil)) {
					setP := (!((tv & alWrap(alShl(1, bit))) == 0))
					if alEq(op, alSym("tbnz")) {
						if alTruthy(setP) {
							return true
						} else {
							return alSym("f")
						}
					} else if alTruthy(setP) {
						return alSym("f")
					} else {
						return true
					}
				} else {
					return alSym("unk")
				}
			} else if (alEq(op, alSym("bcond")) && (!(cmpSig == nil)) && alEq(alHead(nth(0, cmpSig)), alSym("cmp-i"))) {
				ci := nth(0, cmpSig)
				r := nth(1, ci)
				imm := nth(2, ci)
				cc := nth(1, ins)
				cv := func() any { if (alHead(kt) == nil) { return nil }; return xaBeA64PeepAlGet(r, alHead(kt)) }()
				tv := func() any { if (alTail(kt) == nil) { return nil }; return xaBeA64PeepAlGet(r, alTail(kt)) }()
				if numberp(cv) {
					return xaBeA64PeepEvalCmpCc(cc, cv, imm)
				} else if (alEq(cv, alSym("nz")) && (imm == 0) && (alEqual(cc, "eq") || alEqual(cc, "e"))) {
					return alSym("f")
				} else if (alEq(cv, alSym("nz")) && (imm == 0) && alEqual(cc, "ne")) {
					return true
				} else if ((!(tv == nil)) && (!((imm & 7) == tv)) && (alEqual(cc, "eq") || alEqual(cc, "e"))) {
					return alSym("f")
				} else if ((!(tv == nil)) && (!((imm & 7) == tv)) && alEqual(cc, "ne")) {
					return true
				} else {
					return alSym("unk")
				}
			} else {
				return alSym("unk")
			}
		}()
		if alEq(stat, alSym("f")) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if alEq(stat, true) {
			return xaBeA64PeepRunR6(
				alCons([]any{alSym("b"), tgt}, r1),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(selectEx == nil)) {
			return xaBeA64PeepRunR6(
				xaAppendFast(alHead(selectEx), alTail(selectEx)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(tbr == nil)) {
			return xaBeA64PeepRunR6(
				tbr,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(ccmp == nil)) {
			return xaBeA64PeepRunR6(
				ccmp,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				nil,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(td == nil)) {
			return xaBeA64PeepRunR6(
				td,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if alTruthy(xaBeA64PeepLeadingLblP(r1, tgt)) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (pairp(r1s) &&
			alEq(alHead(alHead(r1s)), alSym("b")) &&
			alTruthy(xaBeA64PeepLeadingLblP(alTail(r1s), tgt))) {
			tgt2 := nth(1, alHead(r1s))
			inv := xaBeA64PeepInvertBr(ins, tgt2)
			if (!(inv == nil)) {
				if alTruthy(xaBeA64PeepLeadingLblP(alTail(r1s), tgt2)) {
					return xaBeA64PeepRunR6(
						alTail(r1s),
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						cmpSig,
						mvclrP,
						edgeM,
						acc,
					)
				} else {
					return xaBeA64PeepRunR6(
						alCons(inv, alTail(r1s)),
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						cmpSig,
						mvclrP,
						edgeM,
						acc,
					)
				}
			} else {
				em1 := xaBeA64PeepRecordEdge(tgt, copyM, andM, slotM, extM, kt, cmpSig, mvclrP, backM, edgeM)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					em1,
					alCons(ins, acc),
				)
			}
		} else {
			refPr := func() any {
				if alEq(op, alSym("cbz")) {
					r := nth(1, ins)
					return alCons(xaBeA64PeepKtSet(r, 0, 0, kt), func() any { if (xaBeA64PeepAlGet(r, alHead(kt)) == nil) { return xaBeA64PeepKtSet(r, alSym("nz"), xaBeA64PeepAlGet(r, alTail(kt)), kt) }; return kt }())
				} else if alEq(op, alSym("cbnz")) {
					r := nth(1, ins)
					return alCons(func() any { if (xaBeA64PeepAlGet(r, alHead(kt)) == nil) { return xaBeA64PeepKtSet(r, alSym("nz"), xaBeA64PeepAlGet(r, alTail(kt)), kt) }; return kt }(), xaBeA64PeepKtSet(r, 0, 0, kt))
				} else if alEq(op, alSym("bcond")) {
					return xaBeA64PeepRefineBcond(nth(1, ins), cmpSig, andM, kt)
				} else {
					return alCons(kt, kt)
				}
			}()
			em1 := xaBeA64PeepRecordEdge(
				tgt,
				copyM,
				andM,
				slotM,
				extM,
				alHead(refPr),
				cmpSig,
				mvclrP,
				backM,
				edgeM,
			)
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				alTail(refPr),
				cmpSig,
				mvclrP,
				em1,
				alCons(ins, acc),
			)
		}
	default:
		return xaBeA64PeepRunR6G3(
			cfg,
			safeSlotMin,
			fpdEnv,
			copyM,
			andM,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			acc,
			ins,
			r1,
			op,
			slotM,
			qslotM,
			fpd1,
		)
	}
}

// Dispatch group 3 of `xa-be-a64-peep-run-r6` covering the `cmp-i` through `cmp-r tst-r cmp-r-lsl cmp-r-lsr cmp-r...` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g4`.
// local
func xaBeA64PeepRunR6G3(cfg any, safeSlotMin any, fpdEnv any, copyM any, andM any, extM any, kt any, cmpSig any, mvclrP any, edgeM any, acc any, ins any, r1 any, op any, slotM any, qslotM any, fpd1 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("cmp-i"):
		r := alHead(alTail(ins))
		imm := nth(2, ins)
		flagM := alVecRef(cfg, 1)
		nextBcond := (pairp(r1) && alEq(alHead(alHead(r1)), alSym("bcond")))
		stBr := func() any {
			if (alTruthy(nextBcond) && (r < 31) && ((!(alHead(kt) == nil)) || (!(alTail(kt) == nil)))) {
				cv := func() any { if (alHead(kt) == nil) { return nil }; return xaBeA64PeepAlGet(r, alHead(kt)) }()
				tv := func() any { if (alTail(kt) == nil) { return nil }; return xaBeA64PeepAlGet(r, alTail(kt)) }()
				if ((!(cv == nil)) || (!(tv == nil))) {
					cc1 := nth(1, alHead(r1))
					raw := func() any {
						if numberp(cv) {
							return xaBeA64PeepEvalCmpCc(cc1, cv, imm)
						} else if (alEq(cv, alSym("nz")) && (imm == 0) && (alEqual(cc1, "eq") || alEqual(cc1, "e"))) {
							return alSym("f")
						} else if (alEq(cv, alSym("nz")) && (imm == 0) && alEqual(cc1, "ne")) {
							return true
						} else if ((!(tv == nil)) && (!((imm & 7) == tv)) && (alEqual(cc1, "eq") || alEqual(cc1, "e"))) {
							return alSym("f")
						} else if ((!(tv == nil)) && (!((imm & 7) == tv)) && alEqual(cc1, "ne")) {
							return true
						} else {
							return alSym("unk")
						}
					}()
					if (alEq(raw, alSym("f")) && alTruthy(xaBeA64PeepFlagsDeadNextP(alTail(r1), flagM, 16))) {
						return alSym("f")
					} else if (alEq(raw, true) &&
						alTruthy(func() any {
							btgt := nth(2, alHead(r1))
							return ((!alTruthy(xaBeA64PeepLocalLblP(btgt))) || alHas(flagM, btgt))
						}())) {
						return true
					} else {
						return alSym("unk")
					}
				} else {
					return alSym("unk")
				}
			} else {
				return alSym("unk")
			}
		}()
		rng := func() any { if (alTruthy(nextBcond) && alEq(stBr, alSym("unk"))) { return xaBeA64PeepFoldRangeCm(r, imm, r1, alVecRef(cfg, 0), flagM, alVecRef(cfg, 5), copyM) }; return nil }()
		c1b := func() any { if (alTruthy(nextBcond) && alEq(stBr, alSym("unk")) && (rng == nil)) { return xaBeA64PeepFoldCmp1bit(r, imm, r1, flagM, alVecRef(cfg, 5), copyM) }; return nil }()
		if alEq(stBr, alSym("f")) {
			return xaBeA64PeepRunR6(
				alTail(r1),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if alEq(stBr, true) {
			return xaBeA64PeepRunR6(
				alCons([]any{alSym("b"), nth(2, alHead(r1))}, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(rng == nil)) {
			return xaBeA64PeepRunR6(
				rng,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(c1b == nil)) {
			return xaBeA64PeepRunR6(
				c1b,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (alEqual(imm, 0) &&
			(r < 29) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("cset")) &&
			(nth(1, alHead(r1)) < 29) &&
			(alEqual(nth(2, alHead(r1)), "ne") ||
				alEqual(nth(2, alHead(r1)), "eq") ||
				alEqual(nth(2, alHead(r1)), "e")) &&
			alEqual(xaBeA64PeepRegExt(r, extM), alCons(alSym("zext"), 0)) &&
			alTruthy(xaBeA64PeepFlagsDeadNextP(alTail(r1), flagM, 16))) {
			cd := nth(1, alHead(r1))
			ccc := nth(2, alHead(r1))
			rw := func() any { if alEqual(ccc, "ne") { return func() any { if (cd == r) { return alTail(r1) }; return alCons([]any{alSym("mov-rr"), cd, r}, alTail(r1)) }() }; return alCons([]any{alSym("eor-bm"), cd, r, 0, 0}, alTail(r1)) }()
			return xaBeA64PeepRunR6(
				rw,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (alEqual(imm, 0) &&
			(r < 31) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("bcond")) &&
			alTruthy(func() any {
				cc1 := nth(1, alHead(r1))
				return (alEqual(cc1, "eq") ||
					alEqual(cc1, "e") ||
					alEqual(cc1, "ne") ||
					alEqual(cc1, "lt") ||
					alEqual(cc1, "l") ||
					alEqual(cc1, "ge") ||
					alEqual(cc1, "ls") ||
					alEqual(cc1, "be") ||
					alEqual(cc1, "hi") ||
					alEqual(cc1, "a") ||
					alEqual(cc1, "cc") ||
					alEqual(cc1, "lo") ||
					alEqual(cc1, "b") ||
					alEqual(cc1, "cs") ||
					alEqual(cc1, "hs") ||
					alEqual(cc1, "ae"))
			}())) {
			cc1 := nth(1, alHead(r1))
			tgt1 := nth(2, alHead(r1))
			if (alEqual(cc1, "cc") || alEqual(cc1, "lo") || alEqual(cc1, "b")) {
				if alTruthy(xaBeA64PeepFlagsDeadNextP(alTail(r1), flagM, 16)) {
					return xaBeA64PeepRunR6(
						alTail(r1),
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						cmpSig,
						mvclrP,
						edgeM,
						acc,
					)
				} else {
					return xaBeA64PeepRunR6(
						r1,
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						[]any{ins, r, -1},
						mvclrP,
						edgeM,
						alCons(ins, acc),
					)
				}
			} else if (alEqual(cc1, "cs") || alEqual(cc1, "hs") || alEqual(cc1, "ae")) {
				if ((!alTruthy(xaBeA64PeepLocalLblP(tgt1))) || alHas(flagM, tgt1)) {
					return xaBeA64PeepRunR6(
						alCons([]any{alSym("b"), tgt1}, alTail(r1)),
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						cmpSig,
						mvclrP,
						edgeM,
						acc,
					)
				} else {
					return xaBeA64PeepRunR6(
						r1,
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						[]any{ins, r, -1},
						mvclrP,
						edgeM,
						alCons(ins, acc),
					)
				}
			} else if alTruthy(xaBeA64PeepFlagsDeadBothP(alTail(r1), tgt1, flagM)) {
				br1 := func() any {
					if (alEqual(cc1, "eq") || alEqual(cc1, "e") || alEqual(cc1, "ls") || alEqual(cc1, "be")) {
						return []any{alSym("cbz"), r, tgt1}
					} else if (alEqual(cc1, "ne") || alEqual(cc1, "hi") || alEqual(cc1, "a")) {
						return []any{alSym("cbnz"), r, tgt1}
					} else if (alEqual(cc1, "lt") || alEqual(cc1, "l")) {
						return []any{alSym("tbnz"), r, 63, tgt1}
					} else {
						return []any{alSym("tbz"), r, 63, tgt1}
					}
				}()
				return xaBeA64PeepRunR6(
					alCons(br1, alTail(r1)),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					[]any{ins, r, -1},
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		} else if ((!(cmpSig == nil)) && alEqual(nth(0, cmpSig), ins)) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				[]any{ins, r, -1},
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("tst-bm"):
		r := alHead(alTail(ins))
		flagM := alVecRef(cfg, 1)
		tagSt := func() any {
			if (alEqual(nth(2, ins), 0) &&
				alEqual(nth(3, ins), 2) &&
				(r < 31) &&
				(!(alTail(kt) == nil)) &&
				pairp(r1) &&
				alEq(alHead(alHead(r1)), alSym("bcond")) &&
				(alEqual(nth(1, alHead(r1)), "eq") ||
					alEqual(nth(1, alHead(r1)), "e") ||
					alEqual(nth(1, alHead(r1)), "ne"))) {
				tv := xaBeA64PeepAlGet(r, alTail(kt))
				if (tv == nil) {
					return alSym("unk")
				} else {
					taken := func() any { if alEqual(nth(1, alHead(r1)), "ne") { return (!(tv == 0)) }; return (tv == 0) }()
					btgt := nth(2, alHead(r1))
					if (alTruthy(taken) && ((!alTruthy(xaBeA64PeepLocalLblP(btgt))) || alHas(flagM, btgt))) {
						return true
					} else if ((!alTruthy(taken)) && alTruthy(xaBeA64PeepFlagsDeadNextP(alTail(r1), flagM, 16))) {
						return alSym("f")
					} else {
						return alSym("unk")
					}
				}
			} else {
				return alSym("unk")
			}
		}()
		if alEq(tagSt, alSym("f")) {
			return xaBeA64PeepRunR6(
				alTail(r1),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if alEq(tagSt, true) {
			return xaBeA64PeepRunR6(
				alCons([]any{alSym("b"), nth(2, alHead(r1))}, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (alEqual(nth(3, ins), 0) &&
			(r < 31) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("bcond")) &&
			(alEqual(nth(1, alHead(r1)), "eq") || alEqual(nth(1, alHead(r1)), "ne")) &&
			alTruthy(xaBeA64PeepFlagsDeadBothP(alTail(r1), nth(2, alHead(r1)), flagM))) {
			tb := []any{
				func() any { if alEqual(nth(1, alHead(r1)), "eq") { return alSym("tbz") }; return alSym("tbnz") }(),
				r,
				(alWrap((64 - nth(2, ins))) & 63),
				nth(2, alHead(r1)),
			}
			return xaBeA64PeepRunR6(
				alCons(tb, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if ((!(cmpSig == nil)) && alEqual(nth(0, cmpSig), ins)) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				[]any{ins, r, -1},
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("tst-bm0"):
		if ((!(cmpSig == nil)) && alEqual(nth(0, cmpSig), ins)) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				[]any{ins, nth(1, ins), -1},
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("cmp-r"), alSym("tst-r"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		if ((!(cmpSig == nil)) && alEqual(nth(0, cmpSig), ins)) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				[]any{ins, nth(1, ins), nth(2, ins)},
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	default:
		return xaBeA64PeepRunR6G4(
			cfg,
			safeSlotMin,
			fpdEnv,
			copyM,
			andM,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			acc,
			ins,
			r1,
			op,
			slotM,
			qslotM,
			fpd1,
		)
	}
}

// Dispatch group 4 of `xa-be-a64-peep-run-r6` covering the `add-i sub-i` through `ubfm sbfm` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g5`.
// local
func xaBeA64PeepRunR6G4(cfg any, safeSlotMin any, fpdEnv any, copyM any, andM any, extM any, kt any, cmpSig any, mvclrP any, edgeM any, acc any, ins any, r1 any, op any, slotM any, qslotM any, fpd1 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("add-i"), alSym("sub-i"):
		retgt := xaBeA64PeepTryRetarget(ins, r1)
		if (alEqual(nth(1, ins), nth(2, ins)) && alEqual(nth(3, ins), 0)) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(retgt == nil)) {
			return xaBeA64PeepRunR6(
				alCons(retgt, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			aa := func() any { if pairp(r1) { return xaBeA64PeepFoldAddAdd(ins, alHead(r1)) }; return nil }()
			if alEq(aa, alSym("nop")) {
				return xaBeA64PeepRunR6(
					alTail(r1),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if (!(aa == nil)) {
				return xaBeA64PeepRunR6(
					alCons(aa, alTail(r1)),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				folded := func() any { if pairp(r1) { return xaBeA64PeepFoldAddLoad(ins, alHead(r1)) }; return nil }()
				if (!(folded == nil)) {
					return xaBeA64PeepRunR6(
						alCons(folded, alTail(r1)),
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						cmpSig,
						mvclrP,
						edgeM,
						acc,
					)
				} else {
					d := nth(1, ins)
					rn := nth(2, ins)
					imm := nth(3, ins)
					sig := func() any { if ((d < 31) && (rn < 31) && (!(d == rn)) && (!(rn == 29))) { return []any{rn, op, imm} }; return nil }()
					cur := func() any { if ((sig == nil) || (andM == nil)) { return nil }; return xaBeA64PeepAlGet(d, andM) }()
					if ((!(sig == nil)) && alEqual(cur, sig)) {
						return xaBeA64PeepRunR6(
							r1,
							cfg,
							safeSlotMin,
							fpdEnv,
							fpd1,
							copyM,
							andM,
							slotM,
							qslotM,
							extM,
							kt,
							cmpSig,
							mvclrP,
							edgeM,
							acc,
						)
					} else {
						cm1 := func() any { if ((d < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(d, copyM, nil) }; return copyM }()
						am0 := func() any { if ((d < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(d, andM, nil) }; return andM }()
						am1 := func() any { if (sig == nil) { return am0 }; return alCons(alCons(d, sig), am0) }()
						em1 := func() any { if ((d < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(d, extM, nil) }; return extM }()
						fpRef := alEqual(rn, 29)
						sm1 := func() any {
							if alTruthy(fpRef) {
								return nil
							} else if ((d < 31) && (!(slotM == nil))) {
								return xaBeA64PeepAlDelSlotReg(d, slotM, nil)
							} else {
								return slotM
							}
						}()
						qsm1 := func() any { if alTruthy(fpRef) { return nil }; return qslotM }()
						kt1 := xaBeA64PeepKtForOp(op, ins, d, kt, alVecRef(cfg, 7))
						cs1 := xaBeA64PeepCsigKill(d, cmpSig)
						return xaBeA64PeepRunR6(
							r1,
							cfg,
							safeSlotMin,
							fpdEnv,
							fpd1,
							cm1,
							am1,
							sm1,
							qsm1,
							em1,
							kt1,
							cs1,
							mvclrP,
							edgeM,
							alCons(ins, acc),
						)
					}
				}
			}
		}
	case alSym("ubfm"), alSym("sbfm"):
		d := nth(1, ins)
		rn := nth(2, ins)
		immr := nth(3, ins)
		imms := nth(4, ins)
		isLsl := (alEq(op, alSym("ubfm")) && (immr >= 1) && (imms == alWrap((immr - 1))))
		lslK := func() any { if alTruthy(isLsl) { return alWrap((64 - immr)) }; return 0 }()
		retgt := xaBeA64PeepTryRetarget(ins, r1)
		shAlu := func() any { if ((retgt == nil) && pairp(r1)) { return xaBeA64PeepFoldShiftAluEx(ins, alHead(r1), alTail(r1)) }; return nil }()
		if (!(retgt == nil)) {
			return xaBeA64PeepRunR6(
				alCons(retgt, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if ((immr == 0) &&
			(d < 31) &&
			(rn < 31) &&
			(!(extM == nil)) &&
			alTruthy(xaBeA64PeepExtRedundantP(xaBeA64PeepAlGet(rn, extM), alEq(op, alSym("sbfm")), imms))) {
			if (d == rn) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				return xaBeA64PeepRunR6(
					alCons([]any{alSym("mov-rr"), d, rn}, r1),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			}
		} else if (alTruthy(isLsl) &&
			(d < 31) &&
			(rn < 31) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("and-bm")) &&
			(nth(1, alHead(r1)) < 31) &&
			alEqual(nth(2, alHead(r1)), d) &&
			(nth(3, alHead(r1)) >= 1) &&
			(nth(4, alHead(r1)) == alWrap((nth(3, alHead(r1)) - 1))) &&
			(alWrap((64 - nth(3, alHead(r1)))) <= lslK)) {
			d2 := nth(1, alHead(r1))
			return xaBeA64PeepRunR6(
				func() any { if alEqual(d2, d) { return alCons(ins, alTail(r1)) }; return alCons(ins, alCons([]any{alSym("mov-rr"), d2, d}, alTail(r1))) }(),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (alTruthy(isLsl) &&
			(d < 31) &&
			(rn < 31) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("and-bm")) &&
			alEqual(nth(1, alHead(r1)), d) &&
			alEqual(nth(2, alHead(r1)), d) &&
			alTruthy(func() any {
				ir1 := nth(3, alHead(r1))
				lo := func() any { if (ir1 == 0) { return 0 }; return alWrap((64 - ir1)) }()
				hi := alWrap((lo + nth(4, alHead(r1))))
				return ((lo <= lslK) && (hi < 63))
			}())) {
			ir1 := nth(3, alHead(r1))
			lo := func() any { if (ir1 == 0) { return 0 }; return alWrap((64 - ir1)) }()
			hi := alWrap((lo + nth(4, alHead(r1))))
			repl := func() any { if (hi < lslK) { return []any{alSym("movz"), d, 0, 0} }; return []any{alSym("ubfm"), d, rn, immr, alWrap((hi - lslK))} }()
			return xaBeA64PeepRunR6(
				alCons(repl, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (alTruthy(isLsl) &&
			(d < 31) &&
			(rn < 31) &&
			pairp(r1) &&
			(alEq(alHead(alHead(r1)), alSym("sbfm")) || alEq(alHead(alHead(r1)), alSym("ubfm"))) &&
			alEqual(nth(1, alHead(r1)), d) &&
			alEqual(nth(2, alHead(r1)), d) &&
			(nth(3, alHead(r1)) >= lslK) &&
			alEqual(nth(4, alHead(r1)), 63)) {
			return xaBeA64PeepRunR6(
				alCons([]any{alHead(alHead(r1)), d, rn, alWrap((nth(3, alHead(r1)) - lslK)), alWrap((63 - lslK))}, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (alEq(op, alSym("sbfm")) &&
			(imms == 63) &&
			(d < 31) &&
			(rn < 31) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("sbfm")) &&
			alEqual(nth(1, alHead(r1)), d) &&
			alEqual(nth(2, alHead(r1)), d) &&
			alEqual(nth(3, alHead(r1)), 0) &&
			(alWrap((immr + nth(4, alHead(r1)))) <= 63)) {
			return xaBeA64PeepRunR6(
				alCons([]any{alSym("sbfm"), d, rn, immr, alWrap((immr + nth(4, alHead(r1))))}, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if ((alEq(op, alSym("ubfm")) || alEq(op, alSym("sbfm"))) &&
			(imms == 63) &&
			(d < 31) &&
			(rn < 31) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("and-bm")) &&
			alEqual(nth(1, alHead(r1)), d) &&
			alEqual(nth(2, alHead(r1)), d) &&
			alEqual(nth(3, alHead(r1)), 0) &&
			(alWrap((immr + nth(4, alHead(r1)))) <= 63)) {
			return xaBeA64PeepRunR6(
				alCons([]any{alSym("ubfm"), d, rn, immr, alWrap((immr + nth(4, alHead(r1))))}, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(shAlu == nil)) {
			return xaBeA64PeepRunR6(
				alCons(shAlu, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			cm1 := func() any { if ((d < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(d, copyM, nil) }; return copyM }()
			am1 := func() any { if ((d < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(d, andM, nil) }; return andM }()
			sm1 := func() any { if ((d < 31) && (!(slotM == nil))) { return xaBeA64PeepAlDelSlotReg(d, slotM, nil) }; return slotM }()
			em0 := func() any { if ((d < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(d, extM, nil) }; return extM }()
			em1 := func() any { if ((d < 31) && (imms >= immr)) { return alCons(alCons(d, alCons(func() any { if alEq(op, alSym("sbfm")) { return alSym("sext") }; return alSym("zext") }(), alWrap((imms - immr)))), em0) }; return em0 }()
			kt1 := func() any { if (alTruthy(isLsl) && (lslK >= 3)) { return xaBeA64PeepKtSet(d, nil, 0, kt) }; return xaBeA64PeepKtKill(d, kt) }()
			cs1 := xaBeA64PeepCsigKill(d, cmpSig)
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				cm1,
				am1,
				sm1,
				qslotM,
				em1,
				kt1,
				cs1,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	default:
		return xaBeA64PeepRunR6G5(
			cfg,
			safeSlotMin,
			fpdEnv,
			copyM,
			andM,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			acc,
			ins,
			r1,
			op,
			slotM,
			qslotM,
			fpd1,
		)
	}
}

// Dispatch group 5 of `xa-be-a64-peep-run-r6` covering the `and-bm and-bm0` through `cmp-sp cmp-r-asr63 ccmp-i fcmp-d fcmp-s` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g6`.
// local
func xaBeA64PeepRunR6G5(cfg any, safeSlotMin any, fpdEnv any, copyM any, andM any, extM any, kt any, cmpSig any, mvclrP any, edgeM any, acc any, ins any, r1 any, op any, slotM any, qslotM any, fpd1 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("and-bm"), alSym("and-bm0"):
		d := nth(1, ins)
		rn := nth(2, ins)
		immr := nth(3, ins)
		imms := nth(4, ins)
		retgt := xaBeA64PeepTryRetarget(ins, r1)
		if (!(retgt == nil)) {
			return xaBeA64PeepRunR6(
				alCons(retgt, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (alEq(op, alSym("and-bm")) &&
			(immr == 0) &&
			(d < 31) &&
			(rn < 31) &&
			(!(extM == nil)) &&
			alTruthy(xaBeA64PeepExtRedundantP(xaBeA64PeepAlGet(rn, extM), nil, imms))) {
			if (d == rn) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				return xaBeA64PeepRunR6(
					alCons([]any{alSym("mov-rr"), d, rn}, r1),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			}
		} else if (alEq(op, alSym("and-bm")) &&
			(immr == 61) &&
			(imms == 60) &&
			(d < 31) &&
			(rn < 31) &&
			alEqual(xaBeA64PeepRegTag(rn, kt), 0)) {
			if (d == rn) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				return xaBeA64PeepRunR6(
					alCons([]any{alSym("mov-rr"), d, rn}, r1),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			}
		} else if ((d < 31) && (rn < 31)) {
			sig := []any{rn, op, immr, imms}
			cur := func() any { if (andM == nil) { return nil }; return xaBeA64PeepAlGet(d, andM) }()
			if alEqual(cur, sig) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				cm1 := func() any { if (copyM == nil) { return nil }; return xaBeA64PeepAlDelCopy(d, copyM, nil) }()
				am0 := func() any { if (andM == nil) { return nil }; return xaBeA64PeepAlDelAnd(d, andM, nil) }()
				am1 := func() any { if (d == rn) { return am0 }; return alCons(alCons(d, sig), am0) }()
				sm1 := func() any { if (slotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(d, slotM, nil) }()
				em0 := func() any { if (extM == nil) { return nil }; return xaBeA64PeepAlDelExt(d, extM, nil) }()
				em1 := func() any { if (alEq(op, alSym("and-bm")) && (immr == 0)) { return alCons(alCons(d, alCons(alSym("zext"), imms)), em0) }; return em0 }()
				kt1 := xaBeA64PeepKtAndBm(op, d, rn, immr, imms, kt)
				cs1 := xaBeA64PeepCsigKill(d, cmpSig)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					cm1,
					am1,
					sm1,
					qslotM,
					em1,
					kt1,
					cs1,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		} else if (d < 31) {
			cm1 := func() any { if (copyM == nil) { return nil }; return xaBeA64PeepAlDelCopy(d, copyM, nil) }()
			am1 := func() any { if (andM == nil) { return nil }; return xaBeA64PeepAlDelAnd(d, andM, nil) }()
			sm1 := func() any { if (slotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(d, slotM, nil) }()
			em0 := func() any { if (extM == nil) { return nil }; return xaBeA64PeepAlDelExt(d, extM, nil) }()
			em1 := func() any { if (alEq(op, alSym("and-bm")) && (immr == 0)) { return alCons(alCons(d, alCons(alSym("zext"), imms)), em0) }; return em0 }()
			kt1 := xaBeA64PeepKtAndBm(op, d, rn, immr, imms, kt)
			cs1 := xaBeA64PeepCsigKill(d, cmpSig)
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				cm1,
				am1,
				sm1,
				qslotM,
				em1,
				kt1,
				cs1,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("mul"):
		retgt := xaBeA64PeepTryRetarget(ins, r1)
		ma := func() any { if ((retgt == nil) && pairp(r1)) { return xaBeA64PeepFoldMulAddEx(ins, alHead(r1), alTail(r1)) }; return nil }()
		if (!(retgt == nil)) {
			return xaBeA64PeepRunR6(
				alCons(retgt, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(ma == nil)) {
			return xaBeA64PeepRunR6(
				alCons(ma, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			d := nth(1, ins)
			cm1 := func() any { if ((d < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(d, copyM, nil) }; return copyM }()
			am1 := func() any { if ((d < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(d, andM, nil) }; return andM }()
			sm1 := func() any { if ((d < 31) && (!(slotM == nil))) { return xaBeA64PeepAlDelSlotReg(d, slotM, nil) }; return slotM }()
			em1 := func() any { if ((d < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(d, extM, nil) }; return extM }()
			kt1 := xaBeA64PeepKtForOp(op, ins, d, kt, alVecRef(cfg, 7))
			cs1 := xaBeA64PeepCsigKill(d, cmpSig)
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				cm1,
				am1,
				sm1,
				qslotM,
				em1,
				kt1,
				cs1,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("ldur-x"):
		retgt := xaBeA64PeepTryRetarget(ins, r1)
		if (!(retgt == nil)) {
			return xaBeA64PeepRunR6(
				alCons(retgt, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			rt := nth(1, ins)
			rn := nth(2, ins)
			off := nth(3, ins)
			if (alEqual(rn, 29) && (rt < 31) && (off < 0) && (off >= safeSlotMin)) {
				cached := func() any { if (slotM == nil) { return nil }; return xaBeA64PeepAlGet(off, slotM) }()
				if ((!(cached == nil)) && (cached == rt)) {
					return xaBeA64PeepRunR6(
						r1,
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						cmpSig,
						mvclrP,
						edgeM,
						acc,
					)
				} else if (!(cached == nil)) {
					return xaBeA64PeepRunR6(
						alCons([]any{alSym("mov-rr"), rt, cached}, r1),
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						copyM,
						andM,
						slotM,
						qslotM,
						extM,
						kt,
						cmpSig,
						mvclrP,
						edgeM,
						acc,
					)
				} else {
					cm1 := func() any { if (copyM == nil) { return nil }; return xaBeA64PeepAlDelCopy(rt, copyM, nil) }()
					am1 := func() any { if (andM == nil) { return nil }; return xaBeA64PeepAlDelAnd(rt, andM, nil) }()
					sm0 := func() any { if (slotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(rt, xaBeA64PeepAlDelSlotOff(off, slotM, nil), nil) }()
					sm1 := func() any { if (rt == 29) { return sm0 }; return alCons(alCons(off, rt), sm0) }()
					em1 := func() any { if (extM == nil) { return nil }; return xaBeA64PeepAlDelExt(rt, extM, nil) }()
					kt1 := xaBeA64PeepKtKill(rt, kt)
					cs1 := xaBeA64PeepCsigKill(rt, cmpSig)
					return xaBeA64PeepRunR6(
						r1,
						cfg,
						safeSlotMin,
						fpdEnv,
						fpd1,
						cm1,
						am1,
						sm1,
						qslotM,
						em1,
						kt1,
						cs1,
						mvclrP,
						edgeM,
						alCons(ins, acc),
					)
				}
			} else {
				cm1 := func() any { if ((rt < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(rt, copyM, nil) }; return copyM }()
				am1 := func() any { if ((rt < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(rt, andM, nil) }; return andM }()
				sm1 := func() any { if ((rt < 31) && (!(slotM == nil))) { return xaBeA64PeepAlDelSlotReg(rt, slotM, nil) }; return slotM }()
				em1 := func() any { if ((rt < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(rt, extM, nil) }; return extM }()
				kt1 := xaBeA64PeepKtKill(rt, kt)
				cs1 := xaBeA64PeepCsigKill(rt, cmpSig)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					cm1,
					am1,
					sm1,
					qslotM,
					em1,
					kt1,
					cs1,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		}
	case alSym("stur-x"):
		rt := nth(1, ins)
		rn := nth(2, ins)
		off := nth(3, ins)
		if (!(alEqual(rn, 29))) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				nil,
				edgeM,
				alCons(ins, acc),
			)
		} else if ((off < 0) && (off >= safeSlotMin)) {
			cached := func() any { if (slotM == nil) { return nil }; return xaBeA64PeepAlGet(off, slotM) }()
			if ((rt < 31) && (!(cached == nil)) && (cached == rt)) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				sm0 := func() any { if (slotM == nil) { return nil }; return xaBeA64PeepAlDelSlotOverlap(off, 8, slotM, nil) }()
				sm1 := func() any { if ((rt < 31) && (!(rt == 29))) { return alCons(alCons(off, rt), sm0) }; return sm0 }()
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					sm1,
					nil,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				nil,
				nil,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("ldur-q"):
		rt := nth(1, ins)
		rn := nth(2, ins)
		off := nth(3, ins)
		if (alEqual(rn, 29) && (off < 0) && (off >= safeSlotMin)) {
			cached := func() any { if (qslotM == nil) { return nil }; return xaBeA64PeepAlGet(off, qslotM) }()
			if ((!(cached == nil)) && (cached == rt)) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else if (!(cached == nil)) {
				qsm1 := xaBeA64PeepAlDelSlotReg(rt, qslotM, nil)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qsm1,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					alCons([]any{alSym("v-mov"), rt, cached}, acc),
				)
			} else {
				qsm0 := func() any { if (qslotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(rt, xaBeA64PeepAlDelSlotOff(off, qslotM, nil), nil) }()
				qsm1 := alCons(alCons(off, rt), qsm0)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qsm1,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		} else {
			qsm1 := func() any { if (qslotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(rt, qslotM, nil) }()
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qsm1,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("stur-q"):
		rt := nth(1, ins)
		rn := nth(2, ins)
		off := nth(3, ins)
		if (!(alEqual(rn, 29))) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				nil,
				edgeM,
				alCons(ins, acc),
			)
		} else if ((off < 0) && (off >= safeSlotMin)) {
			cached := func() any { if (qslotM == nil) { return nil }; return xaBeA64PeepAlGet(off, qslotM) }()
			if ((!(cached == nil)) && (cached == rt)) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				qsm0 := func() any { if (qslotM == nil) { return nil }; return xaBeA64PeepAlDelSlotOverlap(off, 16, qslotM, nil) }()
				qsm1 := alCons(alCons(off, rt), qsm0)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					nil,
					qsm1,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				nil,
				nil,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("ccmp-i"), alSym("fcmp-d"), alSym("fcmp-s"):
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			copyM,
			andM,
			slotM,
			qslotM,
			extM,
			kt,
			nil,
			mvclrP,
			edgeM,
			alCons(ins, acc),
		)
	default:
		return xaBeA64PeepRunR6G6(
			cfg,
			safeSlotMin,
			fpdEnv,
			copyM,
			andM,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			acc,
			ins,
			r1,
			op,
			slotM,
			qslotM,
			fpd1,
		)
	}
}

// True when `(bl "rt_alloc_clo")` follows within `k` straight-line setup instructions (before any label, branch, or other call).
// local
func xaBeA64PeepNearAllocCloP(xs any, k any) any {
	if ((xs == nil) || (k <= 0)) {
		return nil
	} else if alEqual(alHead(xs), []any{alSym("bl"), "rt_alloc_clo"}) {
		return true
	} else if alTruthy(member(
		alHead(alHead(xs)),
		[]any{
			alSym("lbl"),
			alSym("b"),
			alSym("bcond"),
			alSym("cbz"),
			alSym("cbnz"),
			alSym("tbz"),
			alSym("tbnz"),
			alSym("bl"),
			alSym("blr"),
			alSym("br"),
			alSym("ret"),
			alSym("brk"),
		},
	)) {
		return nil
	} else {
		return xaBeA64PeepNearAllocCloP(alTail(xs), alWrap((k - 1)))
	}
}

// Dispatch group 6 of `xa-be-a64-peep-run-r6` covering the `bcond-far cbz-far cbnz-far tbz-far tb...` through `add-r add-r-lsl` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g7`.
// local
func xaBeA64PeepRunR6G6(cfg any, safeSlotMin any, fpdEnv any, copyM any, andM any, extM any, kt any, cmpSig any, mvclrP any, edgeM any, acc any, ins any, r1 any, op any, slotM any, qslotM any, fpd1 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("bcond-far"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz-far"), alSym("tbnz-far"):
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			copyM,
			andM,
			slotM,
			qslotM,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			alCons(ins, acc),
		)
	case alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fmov-dx"), alSym("scvtf-dx"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"):
		qsm1 := func() any { if (qslotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(nth(1, ins), qslotM, nil) }()
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			copyM,
			andM,
			slotM,
			qsm1,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			alCons(ins, acc),
		)
	case alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-gpr"), alSym("v-dup-elt"):
		vd := func() any { if (alEq(op, alSym("v-eor")) && numberp(nth(1, ins))) { return nth(1, ins) }; return nth(2, ins) }()
		qsm1 := func() any { if (qslotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(vd, qslotM, nil) }()
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			copyM,
			andM,
			slotM,
			qsm1,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			alCons(ins, acc),
		)
	case alSym("ldp-d-off"), alSym("ldp-q-off"):
		qsm0 := func() any { if (qslotM == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(nth(1, ins), qslotM, nil) }()
		qsm1 := func() any { if (qsm0 == nil) { return nil }; return xaBeA64PeepAlDelSlotReg(nth(2, ins), qsm0, nil) }()
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			copyM,
			andM,
			slotM,
			qsm1,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			alCons(ins, acc),
		)
	case alSym("ldp-off"):
		r0 := nth(1, ins)
		r2 := nth(2, ins)
		cm0 := func() any { if ((r0 < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(r0, copyM, nil) }; return copyM }()
		cm1 := func() any { if ((r2 < 31) && (!(cm0 == nil))) { return xaBeA64PeepAlDelCopy(r2, cm0, nil) }; return cm0 }()
		am0 := func() any { if ((r0 < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(r0, andM, nil) }; return andM }()
		am1 := func() any { if ((r2 < 31) && (!(am0 == nil))) { return xaBeA64PeepAlDelAnd(r2, am0, nil) }; return am0 }()
		sm0 := func() any { if ((r0 < 31) && (!(slotM == nil))) { return xaBeA64PeepAlDelSlotReg(r0, slotM, nil) }; return slotM }()
		sm1 := func() any { if ((r2 < 31) && (!(sm0 == nil))) { return xaBeA64PeepAlDelSlotReg(r2, sm0, nil) }; return sm0 }()
		em0 := func() any { if ((r0 < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(r0, extM, nil) }; return extM }()
		em1 := func() any { if ((r2 < 31) && (!(em0 == nil))) { return xaBeA64PeepAlDelExt(r2, em0, nil) }; return em0 }()
		kt1 := xaBeA64PeepKtKill(r2, xaBeA64PeepKtKill(r0, kt))
		cs1 := xaBeA64PeepCsigKill(r2, xaBeA64PeepCsigKill(r0, cmpSig))
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			cm1,
			am1,
			sm1,
			qslotM,
			em1,
			kt1,
			cs1,
			mvclrP,
			edgeM,
			alCons(ins, acc),
		)
	case alSym("adr-str-x"):
		d := nth(2, ins)
		cm1 := func() any { if ((d < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(d, copyM, nil) }; return copyM }()
		sm1 := func() any { if ((d < 31) && (!(slotM == nil))) { return xaBeA64PeepAlDelSlotReg(d, slotM, nil) }; return slotM }()
		em1 := func() any { if ((d < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(d, extM, nil) }; return extM }()
		kt1 := xaBeA64PeepKtKill(d, kt)
		cs1 := xaBeA64PeepCsigKill(d, cmpSig)
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			cm1,
			nil,
			sm1,
			qslotM,
			em1,
			kt1,
			cs1,
			nil,
			edgeM,
			alCons(ins, acc),
		)
	case alSym("str-x"):
		rt := nth(1, ins)
		rn := nth(2, ins)
		off := nth(3, ins)
		if (alEqual(rt, 31) && alEqual(rn, 28) && alEqual(off, 224)) {
			if alTruthy(mvclrP) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					true,
					edgeM,
					acc,
				)
			} else {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					true,
					edgeM,
					alCons(ins, acc),
				)
			}
		} else if alEqual(rn, 29) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				nil,
				nil,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				nil,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"):
		if (!(alEqual(nth(2, ins), 29))) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				nil,
				edgeM,
				alCons(ins, acc),
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				nil,
				nil,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		if (alEqual(nth(2, ins), 29) || alEqual(nth(3, ins), 29)) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				nil,
				nil,
				extM,
				kt,
				cmpSig,
				nil,
				edgeM,
				alCons(ins, acc),
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				nil,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"):
		if (!(alEqual(nth(3, ins), 29))) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				nil,
				edgeM,
				alCons(ins, acc),
			)
		} else {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				nil,
				nil,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("movz"), alSym("movn"):
		swr := func() any { if alEq(op, alSym("movn")) { return xaBeA64PeepFoldSwidthRange(ins, r1, alVecRef(cfg, 1), alVecRef(cfg, 5), copyM) }; return nil }()
		retgt := func() any { if (swr == nil) { return xaBeA64PeepTryRetarget(ins, r1) }; return nil }()
		if (!(swr == nil)) {
			return xaBeA64PeepRunR6(
				swr,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(retgt == nil)) {
			return xaBeA64PeepRunR6(
				alCons(retgt, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			d := nth(1, ins)
			imm := nth(2, ins)
			hw := nth(3, ins)
			cval := func() any { if (hw == 0) { return func() any { if alEq(op, alSym("movz")) { return imm }; return alWrap((-1 - imm)) }() }; return nil }()
			hasMovk := (pairp(r1) && alEq(alHead(alHead(r1)), alSym("movk")) && alEqual(nth(1, alHead(r1)), d))
			curC := func() any { if ((!alTruthy(hasMovk)) && (!(cval == nil)) && (d < 31) && (!(alHead(kt) == nil))) { return xaBeA64PeepAlGet(d, alHead(kt)) }; return nil }()
			sig := func() any { if ((d < 31) && (!(d == 29))) { return []any{-1, op, imm, hw} }; return nil }()
			cur := func() any { if ((sig == nil) || (andM == nil)) { return nil }; return xaBeA64PeepAlGet(d, andM) }()
			if ((!(alEq(op, alSym("movz")) &&
					(d == 0) &&
					pairp(r1) &&
					alEqual(alHead(r1), []any{alSym("bl"), "rt_alloc"}))) &&
				(!(alEq(op, alSym("movz")) && ((d == 1) || (d == 2)) && alTruthy(xaBeA64PeepNearAllocCloP(r1, 4)))) &&
				(((!(sig == nil)) && alEqual(cur, sig)) ||
					((!alTruthy(hasMovk)) && (!(cval == nil)) && numberp(curC) && (curC == cval)))) {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				cm1 := func() any { if ((d < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(d, copyM, nil) }; return copyM }()
				am0 := func() any { if ((d < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(d, andM, nil) }; return andM }()
				am1 := func() any { if (sig == nil) { return am0 }; return alCons(alCons(d, sig), am0) }()
				sm1 := func() any { if ((d < 31) && (!(slotM == nil))) { return xaBeA64PeepAlDelSlotReg(d, slotM, nil) }; return slotM }()
				em0 := func() any { if ((d < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(d, extM, nil) }; return extM }()
				mext := func() any { if (d < 31) { return func() any { if alEq(op, alSym("movz")) { return xaBeA64PeepMovzExt(imm, hw) }; return xaBeA64PeepMovnExt(imm, hw) }() }; return nil }()
				em1 := func() any { if (mext == nil) { return em0 }; return alCons(alCons(d, mext), em0) }()
				kt1 := func() any { if ((!alTruthy(hasMovk)) && (!(cval == nil))) { return xaBeA64PeepKtSet(d, cval, (cval & 7), kt) }; return xaBeA64PeepKtKill(d, kt) }()
				cs1 := xaBeA64PeepCsigKill(d, cmpSig)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					cm1,
					am1,
					sm1,
					qslotM,
					em1,
					kt1,
					cs1,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		}
	case alSym("add-r"), alSym("add-r-lsl"):
		rx := func() any { if pairp(r1) { return xaBeA64PeepFoldAddrRx(ins, alHead(r1), alTail(r1)) }; return nil }()
		if (!(rx == nil)) {
			return xaBeA64PeepRunR6(
				alCons(rx, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			retgt := xaBeA64PeepTryRetarget(ins, r1)
			if (!(retgt == nil)) {
				return xaBeA64PeepRunR6(
					alCons(retgt, alTail(r1)),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					qslotM,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				d := nth(1, ins)
				cm1 := func() any { if ((d < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(d, copyM, nil) }; return copyM }()
				am1 := func() any { if ((d < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(d, andM, nil) }; return andM }()
				fpRef := (alEqual(nth(2, ins), 29) || alEqual(nth(3, ins), 29))
				sm1 := func() any {
					if alTruthy(fpRef) {
						return nil
					} else if ((d < 31) && (!(slotM == nil))) {
						return xaBeA64PeepAlDelSlotReg(d, slotM, nil)
					} else {
						return slotM
					}
				}()
				qsm1 := func() any { if alTruthy(fpRef) { return nil }; return qslotM }()
				em1 := func() any { if ((d < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(d, extM, nil) }; return extM }()
				kt1 := xaBeA64PeepKtForOp(op, ins, d, kt, alVecRef(cfg, 7))
				cs1 := xaBeA64PeepCsigKill(d, cmpSig)
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					cm1,
					am1,
					sm1,
					qsm1,
					em1,
					kt1,
					cs1,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		}
	default:
		return xaBeA64PeepRunR6G7(
			cfg,
			safeSlotMin,
			fpdEnv,
			copyM,
			andM,
			extM,
			kt,
			cmpSig,
			mvclrP,
			edgeM,
			acc,
			ins,
			r1,
			op,
			slotM,
			qslotM,
			fpd1,
		)
	}
}

// Dispatch group 7 of `xa-be-a64-peep-run-r6` covering the `movk add-i12 sub-i12 adds-i subs-i ad...` through `bl` arms, split out to
// respect the function size cap; it also holds the original fallback.
// Find a GPR in `and-m` currently holding exact CSE signature `sig`, or -1.
// local
func xaBeA64PeepAlFindSig(sig any, al any) any {
	if (al == nil) {
		return -1
	} else if alEqual(alTail(alHead(al)), sig) {
		return alHead(alHead(al))
	} else {
		return xaBeA64PeepAlFindSig(sig, alTail(al))
	}
}

// Dispatch group 7 of `xa-be-a64-peep-run-r6` covering `adr-ldr-x` CSE and the single-GPR-def catch-all arm.
// local
func xaBeA64PeepRunR6G7(cfg any, safeSlotMin any, fpdEnv any, copyM any, andM any, extM any, kt any, cmpSig any, mvclrP any, edgeM any, acc any, ins any, r1 any, op any, slotM any, qslotM any, fpd1 any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("adr-ldr-x"):
		d := nth(1, ins)
		lbl := nth(2, ins)
		roP := alAnd(
			alVecRef(cfg, 7),
			func() any {
				return alAnd(
					(d < 31),
					func() any {
						return alAnd((!(d == 29)), func() any { return xaBeA64PeepConstDataLblP(lbl) })
					},
				)
			},
		)
		sig := func() any { if alTruthy(roP) { return []any{-1, alSym("adr-ldr-x"), lbl} }; return nil }()
		prevR := func() any { if (alTruthy(roP) && (!(andM == nil))) { return xaBeA64PeepAlFindSig(sig, andM) }; return -1 }()
		retgt := func() any { if (prevR >= 0) { return nil }; return xaBeA64PeepTryRetarget(ins, r1) }()
		if ((prevR >= 0) && (prevR == d)) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (prevR >= 0) {
			return xaBeA64PeepRunR6(
				alCons([]any{alSym("mov-rr"), d, prevR}, r1),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(retgt == nil)) {
			return xaBeA64PeepRunR6(
				alCons(retgt, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			cm1 := func() any { if ((d < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(d, copyM, nil) }; return copyM }()
			am0 := func() any { if ((d < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(d, andM, nil) }; return andM }()
			am1 := func() any { if alTruthy(roP) { return alCons(alCons(d, sig), am0) }; return am0 }()
			sm1 := func() any { if ((d < 31) && (!(slotM == nil))) { return xaBeA64PeepAlDelSlotReg(d, slotM, nil) }; return slotM }()
			em1 := func() any { if ((d < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(d, extM, nil) }; return extM }()
			kt1 := xaBeA64PeepKtForOp(op, ins, d, kt, alVecRef(cfg, 7))
			cs1 := xaBeA64PeepCsigKill(d, cmpSig)
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				cm1,
				am1,
				sm1,
				qslotM,
				em1,
				kt1,
				cs1,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("movk"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("madd"), alSym("msub"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("ror-i32"), alSym("ror-i64"), alSym("rbit"), alSym("clz"), alSym("rev"), alSym("rev32"), alSym("neg-r"), alSym("mvn-r"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("ldr-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		swr := func() any { if alEq(op, alSym("orr-bm")) { return xaBeA64PeepFoldSwidthRange(ins, r1, alVecRef(cfg, 1), alVecRef(cfg, 5), copyM) }; return nil }()
		csb := func() any { if ((swr == nil) && alEq(op, alSym("cset")) && pairp(r1)) { return xaBeA64PeepFoldCsetBitop(ins, alHead(r1), alTail(r1), extM) }; return nil }()
		csSame := ((swr == nil) &&
			(csb == nil) &&
			alEq(op, alSym("csel")) &&
			alEqual(nth(2, ins), nth(3, ins)) &&
			(nth(1, ins) < 29))
		idBin := ((swr == nil) &&
			(csb == nil) &&
			(!alTruthy(csSame)) &&
			(alEq(op, alSym("orr-r")) ||
				alEq(op, alSym("and-r")) ||
				alEq(op, alSym("eor-r")) ||
				alEq(op, alSym("sub-r"))) &&
			alEqual(nth(2, ins), nth(3, ins)) &&
			(nth(1, ins) < 29) &&
			(nth(2, ins) < 31))
		retgt := func() any {
			if ((!(swr == nil)) ||
				(!(csb == nil)) ||
				alTruthy(csSame) ||
				alTruthy(idBin) ||
				alEq(op, alSym("movk"))) {
				return nil
			} else {
				return xaBeA64PeepTryRetarget(ins, r1)
			}
		}()
		if (!(swr == nil)) {
			return xaBeA64PeepRunR6(
				swr,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(csb == nil)) {
			return xaBeA64PeepRunR6(
				alCons(csb, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if alTruthy(csSame) {
			d := nth(1, ins)
			s := nth(2, ins)
			return xaBeA64PeepRunR6(
				func() any {
					if (s == 31) {
						return alCons([]any{alSym("movz"), d, 0, 0}, r1)
					} else if (d == s) {
						return r1
					} else {
						return alCons([]any{alSym("mov-rr"), d, s}, r1)
					}
				}(),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if alTruthy(idBin) {
			d := nth(1, ins)
			s := nth(2, ins)
			return xaBeA64PeepRunR6(
				func() any {
					if (alEq(op, alSym("eor-r")) || alEq(op, alSym("sub-r"))) {
						return alCons([]any{alSym("movz"), d, 0, 0}, r1)
					} else if (d == s) {
						return r1
					} else {
						return alCons([]any{alSym("mov-rr"), d, s}, r1)
					}
				}(),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else if (!(retgt == nil)) {
			return xaBeA64PeepRunR6(
				alCons(retgt, alTail(r1)),
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				qslotM,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			d := nth(1, ins)
			cm1 := func() any { if ((d < 31) && (!(copyM == nil))) { return xaBeA64PeepAlDelCopy(d, copyM, nil) }; return copyM }()
			am0 := func() any { if ((d < 31) && (!(andM == nil))) { return xaBeA64PeepAlDelAnd(d, andM, nil) }; return andM }()
			am1 := func() any {
				if (alEq(op, alSym("orr-r")) &&
					(d < 31) &&
					(!(d == 29)) &&
					(nth(2, ins) < 31) &&
					(nth(3, ins) < 31) &&
					(!(nth(2, ins) == d)) &&
					(!(nth(3, ins) == d))) {
					return alCons(alCons(d, []any{nth(2, ins), alSym("orr-r"), nth(3, ins)}), am0)
				} else {
					return am0
				}
			}()
			fpRef := alOr(
				alAnd(
					func() any {
						__xar_case_k_2 := op
						switch __xar_case_k_2 {
						case alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"):
							return true
						default:
							return nil
						}
					}(),
					func() any {
						return alEqual(nth(2, ins), 29)
					},
				),
				func() any {
					return alAnd(
						func() any {
							__xar_case_k_2 := op
							switch __xar_case_k_2 {
							case alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"):
								return true
							default:
								return nil
							}
						}(),
						func() any {
							return alEqual(nth(3, ins), 29)
						},
					)
				},
			)
			sm1 := func() any {
				if alTruthy(fpRef) {
					return nil
				} else if ((d < 31) && (!(slotM == nil))) {
					return xaBeA64PeepAlDelSlotReg(d, slotM, nil)
				} else {
					return slotM
				}
			}()
			qsm1 := func() any { if alTruthy(fpRef) { return nil }; return qslotM }()
			em0 := func() any { if ((d < 31) && (!(extM == nil))) { return xaBeA64PeepAlDelExt(d, extM, nil) }; return extM }()
			oext := func() any { if (d < 31) { return xaBeA64PeepExtForOp(op, ins, extM) }; return nil }()
			em1 := func() any { if (oext == nil) { return em0 }; return alCons(alCons(d, oext), em0) }()
			kt1 := xaBeA64PeepKtForOp(op, ins, d, kt, alVecRef(cfg, 7))
			cs1 := func() any { if alTruthy(xaBeA64PeepFlagSinkP(op)) { return nil }; return xaBeA64PeepCsigKill(d, cmpSig) }()
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				cm1,
				am1,
				sm1,
				qsm1,
				em1,
				kt1,
				cs1,
				mvclrP,
				edgeM,
				alCons(ins, acc),
			)
		}
	case alSym("bl"):
		tgt := alHead(alTail(ins))
		svM := alVecRef(cfg, 4)
		mv1 := alOr(
			xaBeA64PeepRtSvP(tgt),
			func() any {
				return ((!(svM == nil)) && (!(alEq(svM, true))) && alHas(svM, tgt))
			},
		)
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			nil,
			nil,
			nil,
			nil,
			nil,
			xaBeA64PeepKtBl(kt),
			nil,
			mv1,
			edgeM,
			alCons(ins, acc),
		)
	case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fmov-dd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"):
		if (alEq(op, alSym("fmov-dd")) && alEqual(nth(1, ins), nth(2, ins))) {
			return xaBeA64PeepRunR6(
				r1,
				cfg,
				safeSlotMin,
				fpdEnv,
				fpd1,
				copyM,
				andM,
				slotM,
				nil,
				extM,
				kt,
				cmpSig,
				mvclrP,
				edgeM,
				acc,
			)
		} else {
			fret := xaBeA64PeepTryFpRetarget(ins, r1)
			if (!(fret == nil)) {
				return xaBeA64PeepRunR6(
					alCons(fret, alTail(r1)),
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					nil,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					acc,
				)
			} else {
				return xaBeA64PeepRunR6(
					r1,
					cfg,
					safeSlotMin,
					fpdEnv,
					fpd1,
					copyM,
					andM,
					slotM,
					nil,
					extM,
					kt,
					cmpSig,
					mvclrP,
					edgeM,
					alCons(ins, acc),
				)
			}
		}
	default:
		return xaBeA64PeepRunR6(
			r1,
			cfg,
			safeSlotMin,
			fpdEnv,
			fpd1,
			nil,
			nil,
			nil,
			nil,
			nil,
			alCons(nil, nil),
			nil,
			nil,
			edgeM,
			alCons(ins, acc),
		)
	}
}

// Single-pass O(n) local peephole optimizer core wrapper delegating to `xa-be-a64-peep-run-r6`.
func xaBeA64PeepRunLoop(xs any, refM any, flagM any, ret1M any, safeSlotMin any, hasJtblP any, fpdEnv any, fpd any, copyM any, andM any, slotM0 any, qslotM0 any, extM any, cmpSig any, mvclrP any, acc any) any {
	return xaBeA64PeepRunR6(
		xs,
		[]any{
			refM,
			flagM,
			ret1M,
			map[any]any{},
			func() any { if alEq(hasJtblP, true) { return nil }; return hasJtblP }(),
			(!(alTruthy(xaBeA64PeepX16UeP(xs, nil)))),
		},
		safeSlotMin,
		fpdEnv,
		fpd,
		copyM,
		andM,
		slotM0,
		qslotM0,
		extM,
		alCons(nil, nil),
		cmpSig,
		mvclrP,
		map[any]any{},
		acc,
	)
}

// Single-pass O(n) local peephole optimizer over lowered AArch64 IR tracking copies, CSE, frame slots, Q-slots, extensions, and NZCV cmp-sig.
// With slot forwarding on (`safe-slot-min < 0`) a pre-scan fixes which registers may hold x29-derived addresses at each label.
func xaBeA64PeepRun(xs any, info any, safeSlotMin any, hasJtblP any, copyM any, andM any, slotM any, qslotM any, extM any, cmpSig any, acc any) any {
	return xaBeA64PeepRunR6(
		xs,
		[]any{
			nth(0, info),
			nth(1, info),
			nth(2, info),
			map[any]any{},
			nil,
			(!(alTruthy(xaBeA64PeepX16UeP(xs, nil)))),
		},
		safeSlotMin,
		xaBeA64PeepFpdEnv(xs, safeSlotMin),
		0,
		copyM,
		andM,
		slotM,
		qslotM,
		extM,
		alCons(nil, nil),
		cmpSig,
		nil,
		map[any]any{},
		acc,
	)
}

// Convert GPR index `0..28` to its 29-bit fixnum liveness bitmask (returns 0 for `x29`/`x30`/`x31`).
func xaBeA64PeepGbit(r int64) int64 {
	if ((r >= 0) && (r <= 28)) {
		return alWrap(alShl(1, r))
	} else {
		return 0
	}
}

// Check whether string `s` begins with ASCII prefix `pfx` without allocating substrings.
func xaBeA64StrPfxLoop(s any, pfx any, i any, n any) any {
	if (i >= n) {
		return true
	} else if (alAt(s, i) == alAt(pfx, i)) {
		return xaBeA64StrPfxLoop(s, pfx, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Fast zero-alloc string prefix check used to identify 8-byte-aligned static data symbols.
func xaBeA64StrPfxP(s any, pfx any) any {
	np := alLen(pfx)
	return alAnd((alLen(s) >= np), func() any { return xaBeA64StrPfxLoop(s, pfx, 0, np) })
}

// Identify static `.data` labels guaranteed 8-byte aligned so `adr-lbl + ldr/str/add` can fuse safely.
// Uses exact names for `rt_*` globals (never prefix-matching code labels like `rt_gc_run` or `rt_cli_file_arg`).
func xaBeA64PeepAligned8LblP(lbl any) any {
	if (!stringp(lbl)) {
		return nil
	} else {
		n := alLen(lbl)
		if (n < 3) {
			return nil
		} else {
			__xar_case_k := alAt(lbl, 0)
			switch __xar_case_k {
			case 120:
				__xar_case_k_2 := alAt(lbl, 1)
				switch __xar_case_k_2 {
				case 115:
					return alOr(xaBeA64StrPfxP(lbl, "xsym_"), func() any { return xaBeA64StrPfxP(lbl, "xstr_") })
				case 98:
					return alOr(xaBeA64StrPfxP(lbl, "xbig_"), func() any { return xaBeA64StrPfxP(lbl, "xba_d") })
				case 113:
					return xaBeA64StrPfxP(lbl, "xq_")
				case 112:
					return xaBeA64StrPfxP(lbl, "xpc_")
				case 99:
					return xaBeA64StrPfxP(lbl, "xclo_")
				case 97:
					return (alEqual(lbl, "xa_bss_base") ||
						alEqual(lbl, "xa_exports_table") ||
						alEqual(lbl, "xa_prof_table"))
				default:
					return nil
				}
			case 114:
				if ((n < 8) || (!(alAt(lbl, 1) == 116)) || (!(alAt(lbl, 2) == 95))) {
					return nil
				} else {
					__xar_case_k_2 := alAt(lbl, 3)
					switch __xar_case_k_2 {
					case 97:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 13:
							return alEqual(lbl, "rt_actor_lock")
						case 16:
							return alEqual(lbl, "rt_actor_buckets")
						case 18:
							return alEqual(lbl, "rt_arena_epoch_gen")
						default:
							return nil
						}
					case 99:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 11:
							return (alEqual(lbl, "rt_cli_argc") || alEqual(lbl, "rt_cli_argv") || alEqual(lbl, "rt_cli_envp"))
						case 12:
							return alEqual(lbl, "rt_conn_pend")
						case 13:
							return alEqual(lbl, "rt_cpend_next")
						case 15:
							return alEqual(lbl, "rt_const_frozen")
						case 16:
							return alEqual(lbl, "rt_cli_call_args")
						default:
							return nil
						}
					case 100:
						return ((n == 16) && (alEqual(lbl, "rt_dead_thr_head") || alEqual(lbl, "rt_dead_thr_lock")))
					case 101:
						return (((n == 18) && alEqual(lbl, "rt_ext_bytes_state")) ||
							((n == 20) && alEqual(lbl, "rt_ext_bytes_reg_ptr")) ||
							((n == 24) && alEqual(lbl, "rt_ext_bytes_default_reg")))
					case 102:
						return (((n == 17) && alEqual(lbl, "rt_ffi_state_root")) ||
							((n == 22) && alEqual(lbl, "rt_ffi_handle_next_gen")))
					case 104:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 10:
							return alEqual(lbl, "rt_hs_next")
						case 11:
							return alEqual(lbl, "rt_hs_slots")
						case 12:
							return (alEqual(lbl, "rt_hash_seed") || alEqual(lbl, "rt_has_sse42"))
						case 13:
							return alEqual(lbl, "rt_has_sha_ni")
						case 15:
							return alEqual(lbl, "rt_has_avx2_fma")
						default:
							return nil
						}
					case 106:
						return ((n == 13) && alEqual(lbl, "rt_jit_symtab"))
					case 108:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 12:
							return alEqual(lbl, "rt_listen_fd")
						case 14:
							return alEqual(lbl, "rt_listen_port")
						default:
							return nil
						}
					case 109:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 11:
							return alEqual(lbl, "rt_mmap_tab")
						case 14:
							return alEqual(lbl, "rt_mon_fl_lock")
						case 15:
							return (alEqual(lbl, "rt_mon_freelist") || alEqual(lbl, "rt_msg_slab_cnt"))
						case 16:
							return (alEqual(lbl, "rt_msg_slab_head") ||
								alEqual(lbl, "rt_msg_slab_lock") ||
								alEqual(lbl, "rt_mut_bytes_gen"))
						case 17:
							return (alEqual(lbl, "rt_main_stk_limit") || alEqual(lbl, "rt_media_hw_flags"))
						case 19:
							return alEqual(lbl, "rt_multicore_active")
						default:
							return nil
						}
					case 110:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 10:
							return alEqual(lbl, "rt_node_id")
						case 14:
							return alEqual(lbl, "rt_nur_rsv_end")
						case 15:
							return alEqual(lbl, "rt_nur_rsv_base")
						case 16:
							return alEqual(lbl, "rt_next_local_id")
						default:
							return nil
						}
					case 111:
						return ((n == 15) && alEqual(lbl, "rt_opt_sbworker"))
					case 112:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 11:
							return (alEqual(lbl, "rt_perm_end") || alEqual(lbl, "rt_perm_ptr") || alEqual(lbl, "rt_proc_tab"))
						case 12:
							return (alEqual(lbl, "rt_peer_lock") ||
								alEqual(lbl, "rt_perm_lock") ||
								alEqual(lbl, "rt_pool_lock") ||
								alEqual(lbl, "rt_proc_lock"))
						case 14:
							return (alEqual(lbl, "rt_pool_inited") ||
								alEqual(lbl, "rt_pool_l0_gen") ||
								alEqual(lbl, "rt_pool_l0_job") ||
								alEqual(lbl, "rt_pool_l1_job"))
						case 15:
							return (alEqual(lbl, "rt_peer_buckets") ||
								alEqual(lbl, "rt_pool_l0_done") ||
								alEqual(lbl, "rt_pool_l0_lock") ||
								alEqual(lbl, "rt_pool_l1_done") ||
								alEqual(lbl, "rt_pool_l1_lock"))
						case 16:
							return (alEqual(lbl, "rt_pool_fut_head") ||
								alEqual(lbl, "rt_pool_fut_lock") ||
								alEqual(lbl, "rt_pool_fut_ring") ||
								alEqual(lbl, "rt_pool_fut_tail") ||
								alEqual(lbl, "rt_pool_nworkers") ||
								alEqual(lbl, "rt_pool_wake_seq"))
						case 18:
							return (alEqual(lbl, "rt_pool_l0_scratch") ||
								alEqual(lbl, "rt_pool_l1_helpers") ||
								alEqual(lbl, "rt_proc_generation"))
						case 21:
							return (alEqual(lbl, "rt_pool_l0_inline_job") || alEqual(lbl, "rt_pool_l1_inline_job"))
						default:
							return nil
						}
					case 114:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 14:
							return alEqual(lbl, "rt_remote_pend")
						case 18:
							return alEqual(lbl, "rt_rl_stdin_poison")
						default:
							return nil
						}
					case 115:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 10:
							return alEqual(lbl, "rt_shm_tab")
						case 11:
							return alEqual(lbl, "rt_sym_lock")
						case 12:
							return (alEqual(lbl, "rt_semi_size") || alEqual(lbl, "rt_slab_pool") || alEqual(lbl, "rt_str_empty"))
						case 14:
							return alEqual(lbl, "rt_sym_buckets")
						case 17:
							return alEqual(lbl, "rt_shm_generation")
						case 19:
							return alEqual(lbl, "rt_static_roots_end")
						case 21:
							return alEqual(lbl, "rt_static_roots_start")
						default:
							return nil
						}
					case 116:
						return ((n == 15) && alEqual(lbl, "rt_tcp_conn_cnt"))
					case 117:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 12:
							return alEqual(lbl, "rt_uring_tab")
						case 13:
							return alEqual(lbl, "rt_ux_fd_lock")
						case 14:
							return alEqual(lbl, "rt_unix_fd_tab")
						case 16:
							return alEqual(lbl, "rt_user_cli_list")
						case 19:
							return alEqual(lbl, "rt_ux_fd_generation")
						default:
							return nil
						}
					case 118:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 8:
							return alEqual(lbl, "rt_val_t")
						case 16:
							return alEqual(lbl, "rt_val_empty_str")
						default:
							return nil
						}
					case 119:
						return ((n == 13) && alEqual(lbl, "rt_weak_swept"))
					case 120:
						__xar_case_k_3 := n
						switch __xar_case_k_3 {
						case 13:
							return alEqual(lbl, "rt_xf_blk_cnt")
						case 14:
							return (alEqual(lbl, "rt_xf_blk_head") || alEqual(lbl, "rt_xf_blk_lock"))
						default:
							return nil
						}
					default:
						return nil
					}
				}
			default:
				return nil
			}
		}
	}
}

// Identify known noreturn runtime error labels (reads at most `x0`, never returns to caller).
func xaBeA64PeepNoreturnTrapP(lbl any) any {
	return (stringp(lbl) &&
		(alLen(lbl) >= 9) &&
		(alAt(lbl, 0) == 114) &&
		(alAt(lbl, 1) == 116) &&
		(alEqual(lbl, "rt_sb_stack_err") ||
			alEqual(lbl, "rt_sandbox_fuel_err") ||
			alEqual(lbl, "rt_err_type") ||
			alEqual(lbl, "rt_err_pair") ||
			alEqual(lbl, "rt_err_not_num") ||
			alEqual(lbl, "rt_err_i64_val") ||
			alEqual(lbl, "rt_prim_oob") ||
			alEqual(lbl, "rt_div_zero") ||
			alEqual(lbl, "rt_err_arity") ||
			alEqual(lbl, "rt_err_i64raw_ovf") ||
			alEqual(lbl, "rt_sb_cap_err") ||
			alEqual(lbl, "rt_gc_oom") ||
			alEqual(lbl, "rt_err_catch_depth")))
}

// Return exact GPR argument bitmask (`0`, `1`, `3`, or `7`) for fixed-arity runtime helpers, or `-1` if unknown.
// local
func xaBeA64PeepRtArityMask(lbl any) any {
	if (!(stringp(lbl) &&
		(alLen(lbl) >= 7) &&
		(alAt(lbl, 0) == 114) &&
		(alAt(lbl, 1) == 116) &&
		(alAt(lbl, 2) == 95))) {
		return -1
	} else if alEqual(lbl, "rt_f64_box") {
		return 0
	} else if (alEqual(lbl, "rt_alloc") ||
		alEqual(lbl, "rt_w1d_vec_writable") ||
		alEqual(lbl, "rt_w1d_in_nursery") ||
		alEqual(lbl, "rt_f64_unbox") ||
		alEqual(lbl, "rt_f64_from_i64_u") ||
		alEqual(lbl, "rt_b_string_length") ||
		alEqual(lbl, "rt_b_vec_len") ||
		alEqual(lbl, "rt_b_i64_vec_len") ||
		alEqual(lbl, "rt_b_f64_vec_len") ||
		alEqual(lbl, "rt_b_f32_vec_len") ||
		alEqual(lbl, "rt_b_i32_vec_len") ||
		alEqual(lbl, "rt_b_u8_vec_len")) {
		return 1
	} else if (alEqual(lbl, "rt_rem_slot") ||
		alEqual(lbl, "rt_add2") ||
		alEqual(lbl, "rt_sub2") ||
		alEqual(lbl, "rt_mul2") ||
		alEqual(lbl, "rt_div2") ||
		alEqual(lbl, "rt_mod2") ||
		alEqual(lbl, "rt_equal_bool") ||
		alEqual(lbl, "rt_b_char_code_at") ||
		alEqual(lbl, "rt_str_append2") ||
		alEqual(lbl, "rt_b_string_ref") ||
		alEqual(lbl, "rt_b_vec_ref") ||
		alEqual(lbl, "rt_b_i64_vec_ref") ||
		alEqual(lbl, "rt_b_f64_vec_ref") ||
		alEqual(lbl, "rt_b_f32_vec_ref") ||
		alEqual(lbl, "rt_b_i32_vec_ref") ||
		alEqual(lbl, "rt_b_u8_vec_ref")) {
		return 3
	} else if (alEqual(lbl, "rt_b_vec_set") ||
		alEqual(lbl, "rt_b_i64_vec_set") ||
		alEqual(lbl, "rt_fbip_i64_vec_set") ||
		alEqual(lbl, "rt_b_f64_vec_set") ||
		alEqual(lbl, "rt_fbip_f64_vec_set") ||
		alEqual(lbl, "rt_b_f32_vec_set") ||
		alEqual(lbl, "rt_fbip_f32_vec_set") ||
		alEqual(lbl, "rt_b_i32_vec_set") ||
		alEqual(lbl, "rt_fbip_i32_vec_set") ||
		alEqual(lbl, "rt_b_u8_vec_set") ||
		alEqual(lbl, "rt_fbip_u8_vec_set")) {
		return 7
	} else {
		return -1
	}
}

// Compute the 29-bit GPR use mask of `(bl lbl)`, honoring noreturn traps, `rt_tail_guard_chk` (`x0, x11`), exact
// per-callee argument masks in `call-use-m`, and fixed-arity runtime helpers while always preserving GC roots.
func xaBeA64PeepBlUse(lbl any, blUse any, trapLive any, callUseM any) any {
	if alTruthy(xaBeA64PeepNoreturnTrapP(lbl)) {
		return trapLive
	} else if ((!(callUseM == nil)) && alHas(callUseM, lbl)) {
		v := alGet(callUseM, lbl)
		return ((blUse & 536346624) | func() any { if pairp(v) { return alHead(v) }; return v }())
	} else if alEqual(lbl, "rt_tail_guard_chk") {
		return (trapLive | 2048)
	} else {
		rm := xaBeA64PeepRtArityMask(lbl)
		if (rm >= 0) {
			return ((blUse & 536346624) | rm)
		} else {
			return blUse
		}
	}
}

// Return packed 58-bit fixnum `(use-mask | (def-mask << 29))` for one AArch64 IR instruction (zero allocation).
func xaBeA64PeepLiveUd(ins any, blUse any, trapLive any, callUseM any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("ret"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"), alSym("nop"), alSym("align8"), alSym("align16"), alSym("align32"), alSym("brk"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-elt"):
		return 0
	case alSym("movz"), alSym("movn"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("cset"), alSym("mrs-cntvct"), alSym("mrs-tpidr"), alSym("mrs-ctr-el0"), alSym("mrs-sysreg"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		return alWrap(alShl(xaBeA64PeepGbit(alHead(alTail(ins))), 29))
	case alSym("movk"):
		return xaBeA64PeepGbit(alHead(alTail(ins)))
	case alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"):
		return (xaBeA64PeepGbit(nth(2, ins)) | alWrap(alShl(xaBeA64PeepGbit(alHead(alTail(ins))), 29)))
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"):
		return ((xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins))) | alWrap(alShl(xaBeA64PeepGbit(alHead(alTail(ins))), 29)))
	case alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"):
		return ((xaBeA64PeepGbit(alHead(alTail(ins))) | (xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins)))) | alWrap(alShl(xaBeA64PeepGbit(alHead(alTail(ins))), 29)))
	case alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return ((xaBeA64PeepGbit(alHead(alTail(ins))) | xaBeA64PeepGbit(nth(3, ins))) | alWrap(alShl(xaBeA64PeepGbit(nth(2, ins)), 29)))
	case alSym("madd"), alSym("msub"):
		return ((xaBeA64PeepGbit(nth(2, ins)) | (xaBeA64PeepGbit(nth(3, ins)) | xaBeA64PeepGbit(nth(4, ins)))) | alWrap(alShl(xaBeA64PeepGbit(alHead(alTail(ins))), 29)))
	case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("dc-cvau"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("msr-tpidr"), alSym("msr-sysreg"), alSym("br"):
		return xaBeA64PeepGbit(alHead(alTail(ins)))
	case alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"):
		return (xaBeA64PeepGbit(alHead(alTail(ins))) | xaBeA64PeepGbit(nth(2, ins)))
	case alSym("cmp-sp"), alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"):
		return xaBeA64PeepGbit(nth(2, ins))
	case alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return (xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins)))
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
		return (xaBeA64PeepGbit(alHead(alTail(ins))) | (xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins))))
	case alSym("adr-str-x"):
		return (xaBeA64PeepGbit(alHead(alTail(ins))) | alWrap(alShl(xaBeA64PeepGbit(nth(2, ins)), 29)))
	case alSym("ldp-off"):
		return (xaBeA64PeepGbit(nth(3, ins)) | alWrap(alShl((xaBeA64PeepGbit(alHead(alTail(ins))) | xaBeA64PeepGbit(nth(2, ins))), 29)))
	case alSym("ldp-post"):
		return (xaBeA64PeepGbit(nth(3, ins)) | alWrap(alShl((xaBeA64PeepGbit(alHead(alTail(ins))) | (xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins)))), 29)))
	case alSym("stp-off"):
		return (xaBeA64PeepGbit(alHead(alTail(ins))) | (xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins))))
	case alSym("stp-pre"):
		return ((xaBeA64PeepGbit(alHead(alTail(ins))) | (xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins)))) | alWrap(alShl(xaBeA64PeepGbit(nth(3, ins)), 29)))
	case alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"), alSym("v-dup-gpr"):
		return xaBeA64PeepGbit(nth(3, ins))
	case alSym("bl"):
		lbl := alHead(alTail(ins))
		v := func() any { if ((!(callUseM == nil)) && alHas(callUseM, lbl)) { return alGet(callUseM, lbl) }; return nil }()
		dmask := func() any { if pairp(v) { return alWrap(alShl(alTail(v), 29)) }; return 140736951484416 }()
		return (xaBeA64PeepBlUse(lbl, blUse, trapLive, callUseM) | dmask)
	case alSym("blr"):
		return ((blUse | xaBeA64PeepGbit(alHead(alTail(ins)))) | 140736951484416)
	case alSym("svc"):
		return 536871231
	default:
		return 536870911
	}
}

// Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination `0..25` is dead.
func xaBeA64PeepPureDceP(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("mov-rr"), alSym("movz"), alSym("movn"), alSym("movk"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("add-r"), alSym("sub-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("madd"), alSym("msub"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("ror-i32"), alSym("ror-i64"), alSym("ubfm"), alSym("sbfm"), alSym("rbit"), alSym("clz"), alSym("rev"), alSym("rev32"), alSym("neg-r"), alSym("mvn-r"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		d := nth(1, ins)
		return ((d >= 0) && (d <= 25))
	default:
		return nil
	}
}

// Check whether `ins` can be retargeted to a new destination GPR `0..25` by replacing `(nth 1 ins)` (never `x26..x28`).
func xaBeA64PeepRetargetableP(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("mov-rr"), alSym("movz"), alSym("movn"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("madd"), alSym("msub"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("ror-i32"), alSym("ror-i64"), alSym("ubfm"), alSym("sbfm"), alSym("rbit"), alSym("clz"), alSym("rev"), alSym("rev32"), alSym("neg-r"), alSym("mvn-r"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		d := nth(1, ins)
		return ((d >= 0) &&
			(d <= 25) &&
			(!(alTruthy(xaBeA64InListP(op, []any{alSym("ldr-x"), alSym("ldr-w"), alSym("ldrsw-x"), alSym("ldr-b")})) &&
				alEqual(nth(2, ins), 29) &&
				numberp(nth(3, ins)) &&
				(nth(3, ins) >= 16))))
	default:
		return nil
	}
}

// Partition `ir` into basic blocks `(bid rev-insns buse bdef succ-lbls exit-live fallthrough-p)`,
// computing `buse`/`bdef` incrementally in one pass and tracking local `adr-lbl` (catch handlers) without a pre-scan.
// When `raw-mv-p` is true, `(ret)` always preserves `x0..x7` (`536346879`) even if `(str-x 31 28 224)` ran earlier.
func xaBeA64PeepSplitBlksEx(xs any, bid any, curRev any, curNonlbl any, seenClr any, buse any, bdef any, blUse any, trapLive any, callUseM any, rawMvP any, hasLadr any, lblM any, acc any) any {
	if (xs == nil) {
		acc1 := func() any { if (curRev == nil) { return acc }; return alCons([]any{bid, curRev, buse, bdef, nil, 536870911, nil}, acc) }()
		return []any{acc1, lblM, hasLadr}
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			l := nth(1, ins)
			if alTruthy(curNonlbl) {
				nbid := alWrap((bid + 1))
				return xaBeA64PeepSplitBlksEx(
					r1,
					nbid,
					[]any{ins},
					nil,
					nil,
					0,
					0,
					blUse,
					trapLive,
					callUseM,
					rawMvP,
					hasLadr,
					alPut(lblM, l, nbid),
					alCons([]any{bid, curRev, buse, bdef, nil, 0, true}, acc),
				)
			} else {
				return xaBeA64PeepSplitBlksEx(
					r1,
					bid,
					alCons(ins, curRev),
					nil,
					seenClr,
					buse,
					bdef,
					blUse,
					trapLive,
					callUseM,
					rawMvP,
					hasLadr,
					alPut(lblM, l, bid),
					acc,
				)
			}
		case alSym("b"), alSym("b-far"):
			return xaBeA64PeepSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				blUse,
				trapLive,
				callUseM,
				rawMvP,
				hasLadr,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse, bdef, []any{nth(1, ins)}, 0, nil}, acc),
			)
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
			ud := xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM)
			buse1 := (buse | ((ud & 536870911) & (536870911 ^ bdef)))
			tgt := func() any {
				if (alEq(op, alSym("tbz")) ||
					alEq(op, alSym("tbz-far")) ||
					alEq(op, alSym("tbnz")) ||
					alEq(op, alSym("tbnz-far"))) {
					return nth(3, ins)
				} else {
					return nth(2, ins)
				}
			}()
			return xaBeA64PeepSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				blUse,
				trapLive,
				callUseM,
				rawMvP,
				hasLadr,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse1, bdef, []any{tgt}, 0, true}, acc),
			)
		case alSym("ret"):
			ex := func() any { if (alTruthy(seenClr) && (!alTruthy(rawMvP))) { return 536346625 }; return 536346879 }()
			return xaBeA64PeepSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				blUse,
				trapLive,
				callUseM,
				rawMvP,
				hasLadr,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse, bdef, nil, ex, nil}, acc),
			)
		case alSym("brk"):
			return xaBeA64PeepSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				blUse,
				trapLive,
				callUseM,
				rawMvP,
				hasLadr,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse, bdef, nil, 0, nil}, acc),
			)
		case alSym("br"):
			u := xaBeA64PeepGbit(nth(1, ins))
			buse1 := (buse | (u & (536870911 ^ bdef)))
			return xaBeA64PeepSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				blUse,
				trapLive,
				callUseM,
				rawMvP,
				hasLadr,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse1, bdef, nil, 536870911, nil}, acc),
			)
		default:
			ud := xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM)
			u := (ud & 536870911)
			d := alShr(ud, 29)
			buse1 := (buse | (u & (536870911 ^ bdef)))
			bdef1 := (bdef | d)
			ladr1 := alOr(
				hasLadr,
				func() any {
					return alOr(
						alAnd(alEq(op, alSym("adr-lbl")), func() any { return xaBeA64PeepLocalLblP(nth(2, ins)) }),
						func() any {
							return alAnd(
								(alEq(op, alSym("bl")) || alEq(op, alSym("u64-lbl")) || alEq(op, alSym("addr"))),
								func() any {
									return xaBeA64PeepLocalLblP(alHead(alTail(ins)))
								},
							)
						},
					)
				},
			)
			sc1 := func() any {
				if ((alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) &&
					alEqual(nth(2, ins), 28) &&
					alEqual(nth(3, ins), 224)) {
					return alEqual(nth(1, ins), 31)
				} else if (alEq(op, alSym("stp-off")) &&
					alEqual(nth(3, ins), 28) &&
					(alEqual(nth(4, ins), 27) || alEqual(nth(4, ins), 28))) {
					return nil
				} else if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
					return nil
				} else {
					return seenClr
				}
			}()
			return xaBeA64PeepSplitBlksEx(
				r1,
				bid,
				alCons(ins, curRev),
				true,
				sc1,
				buse1,
				bdef1,
				blUse,
				trapLive,
				callUseM,
				rawMvP,
				ladr1,
				lblM,
				acc,
			)
		}
	}
}

// Legacy single-ABI wrapper for `xa-be-a64-peep-split-blks-ex` (`raw-mv-p = nil`).
func xaBeA64PeepSplitBlks(xs any, bid any, curRev any, curNonlbl any, seenClr any, buse any, bdef any, blUse any, trapLive any, callUseM any, hasLadr any, lblM any, acc any) any {
	return xaBeA64PeepSplitBlksEx(
		xs,
		bid,
		curRev,
		curNonlbl,
		seenClr,
		buse,
		bdef,
		blUse,
		trapLive,
		callUseM,
		nil,
		hasLadr,
		lblM,
		acc,
	)
}

// True when `op` is a narrow load (`i8`/`i16`/`i32`, zero- or sign-extending) whose value fits in `[-2^31, 2^32 - 1]`,
// so `(val << 3)` never overflows signed 64-bit arithmetic and preserves all NZCV/sign-bit outcomes under `>> 3`.
func xaBeA64PostNarrowLdP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-rb"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldr-rh"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldr-rw"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldrsb-rx"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldrsh-rx"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldrsw-rx"):
		return true
	default:
		return nil
	}
}

// Look up 29-bit live-in mask for branch target `tgt` (treating noreturn traps with `trap-live` and unknown labels conservatively).
// local
func xaBeA64PostTgtLin(tgt any, lblM any, lin any, trapLive any) any {
	tbid := alGet(lblM, tgt)
	if (!(tbid == nil)) {
		if mapp(lin) {
			v := alGet(lin, tbid)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		} else if ((tbid >= 0) && (tbid < alLen(lin))) {
			v := alVecRef(lin, tbid)
			if (v < 0) {
				return 0
			} else {
				return v
			}
		} else {
			return 0
		}
	} else if alTruthy(xaBeA64PeepNoreturnTrapP(tgt)) {
		return trapLive
	} else {
		return 536870911
	}
}

// Rewrite one basic block's trailing `cset; cbz/cbnz` or `and-bm(1-bit); cbz/cbnz` when the temp reg is dead in `lout`.
// local
func xaBeA64PostRwBlkTail(revIns any, lout any) any {
	if (!(pairp(revIns) && pairp(alTail(revIns)))) {
		return alCons(nil, revIns)
	} else {
		br := alHead(revIns)
		bop := alHead(br)
		prev := alHead(alTail(revIns))
		pop := alHead(prev)
		if (!(alEq(bop, alSym("cbz")) || alEq(bop, alSym("cbnz")))) {
			return alCons(nil, revIns)
		} else {
			r := nth(1, br)
			tgt := nth(2, br)
			deadP := ((r >= 0) && (r <= 28) && ((lout & xaBeA64PeepGbit(r)) == 0))
			if (alTruthy(deadP) &&
				alEq(pop, alSym("cset")) &&
				alEqual(nth(1, prev), r) &&
				(xaBeA64CcCode(nth(2, prev)) < 14)) {
				cc := func() any { if alEq(bop, alSym("cbz")) { return xaBeA64InvertCc(nth(2, prev)) }; return nth(2, prev) }()
				return alCons(true, alCons([]any{alSym("bcond"), cc, tgt}, alTail(alTail(revIns))))
			} else if (alTruthy(deadP) &&
				alEq(pop, alSym("and-bm")) &&
				alEqual(nth(1, prev), r) &&
				alEqual(nth(4, prev), 0) &&
				(nth(2, prev) < 31)) {
				bit := (alWrap((64 - nth(3, prev))) & 63)
				return alCons(true, alCons([]any{
					func() any { if alEq(bop, alSym("cbz")) { return alSym("tbz") }; return alSym("tbnz") }(),
					nth(2, prev),
					bit,
					tgt,
				}, alTail(alTail(revIns))))
			} else {
				return alCons(nil, revIns)
			}
		}
	}
}

// Validate and unscale one block's forward instruction list for `r` (replacing `8*k` compares/cmn/masks/bit-tests with `k`).
// Returns `(status . new-fwd)` where `status` is `'done` (r killed/dead), `'cont` (need fallthrough), or `'fail`.
// local
func xaBeA64PostUnscaleInsns(xs any, r any, rbit any, lout any, lblM any, lin any, trapLive any, acc any) any {
	if (xs == nil) {
		return alCons(func() any { if ((lout & rbit) == 0) { return alSym("done") }; return alSym("cont") }(), reverse(acc))
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := alHead(ins)
		if ((alEq(op, alSym("cmp-i")) || alEq(op, alSym("cmn-i"))) &&
			alEqual(nth(1, ins), r) &&
			((nth(2, ins) & 7) == 0)) {
			return xaBeA64PostUnscaleInsns(
				rest,
				r,
				rbit,
				lout,
				lblM,
				lin,
				trapLive,
				alCons([]any{op, r, alShr(nth(2, ins), 3)}, acc),
			)
		} else if (alEq(op, alSym("and-bm")) &&
			alEqual(nth(1, ins), r) &&
			alEqual(nth(2, ins), r) &&
			(nth(3, ins) >= 2) &&
			(nth(3, ins) <= 61) &&
			(nth(4, ins) < alWrap((nth(3, ins) - 1)))) {
			nr := func() any { if (nth(3, ins) == 61) { return 0 }; return alWrap((nth(3, ins) + 3)) }()
			return xaBeA64PostUnscaleInsns(
				rest,
				r,
				rbit,
				lout,
				lblM,
				lin,
				trapLive,
				alCons([]any{alSym("and-bm"), r, r, nr, nth(4, ins)}, acc),
			)
		} else if (alEq(op, alSym("tst-bm")) &&
			alEqual(nth(1, ins), r) &&
			(nth(2, ins) >= 2) &&
			(nth(2, ins) <= 61) &&
			(nth(3, ins) < alWrap((nth(2, ins) - 1)))) {
			nr := func() any { if (nth(2, ins) == 61) { return 0 }; return alWrap((nth(2, ins) + 3)) }()
			return xaBeA64PostUnscaleInsns(
				rest,
				r,
				rbit,
				lout,
				lblM,
				lin,
				trapLive,
				alCons([]any{alSym("tst-bm"), r, nr, nth(3, ins)}, acc),
			)
		} else if (alEq(op, alSym("sub-i")) &&
			alEqual(nth(1, ins), 16) &&
			alEqual(nth(2, ins), r) &&
			(!(r == 16)) &&
			((nth(3, ins) & 7) == 0) &&
			pairp(rest) &&
			alEq(alHead(alHead(rest)), alSym("cmp-i")) &&
			alEqual(nth(1, alHead(rest)), 16) &&
			((nth(2, alHead(rest)) & 7) == 0) &&
			pairp(alTail(rest)) &&
			alEq(alHead(alHead(alTail(rest))), alSym("bcond")) &&
			(alTail(alTail(rest)) == nil) &&
			((lout & 65536) == 0) &&
			((xaBeA64PostTgtLin(nth(2, alHead(alTail(rest))), lblM, lin, trapLive) & rbit) == 0)) {
			c2 := alHead(rest)
			b2 := alHead(alTail(rest))
			return xaBeA64PostUnscaleInsns(
				nil,
				r,
				rbit,
				lout,
				lblM,
				lin,
				trapLive,
				alCons(b2, alCons([]any{alSym("cmp-i"), 16, alShr(nth(2, c2), 3)}, alCons([]any{alSym("sub-i"), 16, r, alShr(nth(3, ins), 3)}, acc))),
			)
		} else if (alEq(op, alSym("orr-bm")) &&
			alEqual(nth(1, ins), 16) &&
			alEqual(nth(2, ins), r) &&
			(!(r == 16)) &&
			(nth(3, ins) >= 2) &&
			(nth(3, ins) <= 61) &&
			(nth(4, ins) < alWrap((nth(3, ins) - 1))) &&
			pairp(rest) &&
			alEq(alHead(alHead(rest)), alSym("cmp-i")) &&
			alEqual(nth(1, alHead(rest)), 16) &&
			((nth(2, alHead(rest)) & 7) == 0) &&
			pairp(alTail(rest)) &&
			alEq(alHead(alHead(alTail(rest))), alSym("bcond")) &&
			(alTail(alTail(rest)) == nil) &&
			((lout & 65536) == 0) &&
			((xaBeA64PostTgtLin(nth(2, alHead(alTail(rest))), lblM, lin, trapLive) & rbit) == 0)) {
			nr := func() any { if (nth(3, ins) == 61) { return 0 }; return alWrap((nth(3, ins) + 3)) }()
			c2 := alHead(rest)
			b2 := alHead(alTail(rest))
			return xaBeA64PostUnscaleInsns(
				nil,
				r,
				rbit,
				lout,
				lblM,
				lin,
				trapLive,
				alCons(b2, alCons([]any{alSym("cmp-i"), 16, alShr(nth(2, c2), 3)}, alCons([]any{alSym("orr-bm"), 16, r, nr, nth(4, ins)}, acc))),
			)
		} else if ((alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) && alEqual(nth(1, ins), r)) {
			if ((xaBeA64PostTgtLin(nth(2, ins), lblM, lin, trapLive) & rbit) == 0) {
				return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, alCons(ins, acc))
			} else {
				return alCons(alSym("fail"), nil)
			}
		} else if ((alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) &&
			alEqual(nth(1, ins), r) &&
			(nth(2, ins) >= 3)) {
			if ((xaBeA64PostTgtLin(nth(3, ins), lblM, lin, trapLive) & rbit) == 0) {
				return xaBeA64PostUnscaleInsns(
					rest,
					r,
					rbit,
					lout,
					lblM,
					lin,
					trapLive,
					alCons([]any{op, r, alWrap((nth(2, ins) - 3)), nth(3, ins)}, acc),
				)
			} else {
				return alCons(alSym("fail"), nil)
			}
		} else if alTruthy(xaBeA64PeepKillsGprP(ins, r)) {
			return alCons(alSym("done"), xaAppendFast(reverse(acc), xs))
		} else if ((alEq(op, alSym("bcond")) ||
				alEq(op, alSym("cbz")) ||
				alEq(op, alSym("cbnz")) ||
				alEq(op, alSym("tbz")) ||
				alEq(op, alSym("tbnz"))) &&
			alTruthy(func() any {
				tgt := xaBeA64PeepBrTgt(ins)
				return (((xaBeA64PostTgtLin(tgt, lblM, lin, trapLive) & rbit) == 0) &&
					(alEq(op, alSym("bcond")) || (!(alEqual(nth(1, ins), r)))))
			}())) {
			return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, alCons(ins, acc))
		} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, r)) {
			return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, alCons(ins, acc))
		} else {
			return alCons(alSym("fail"), nil)
		}
	}
}

// True when block `fwd` has no referenced or non-local label at entry (pure fallthrough from predecessor).
// local
func xaBeA64PostPureFtP(fwd any, refM any) any {
	if (fwd == nil) {
		return true
	} else if alEq(alHead(alHead(fwd)), alSym("lbl")) {
		l := nth(1, alHead(fwd))
		return alAnd(
			xaBeA64PeepLocalLblP(l),
			func() any {
				return alAnd((!(alHas(refM, l))), func() any { return xaBeA64PostPureFtP(alTail(fwd), refM) })
			},
		)
	} else {
		return true
	}
}

// Extend unscaled narrow-load compare validation across up to `fuel` pure-fallthrough successor blocks.
// local
func xaBeA64PostUnscaleChain(rem any, r any, rbit any, lblM any, lin any, refM any, trapLive any, fuel any, outBlks any) any {
	if ((rem == nil) || (fuel <= 0)) {
		return nil
	} else {
		blk := alHead(rem)
		bid := nth(0, blk)
		fwd := reverse(nth(1, blk))
		lout := xaBeA64PeepBlkLiveOut(
			nth(4, blk),
			nth(5, blk),
			nth(6, blk),
			alWrap((bid + 1)),
			lblM,
			lin,
			trapLive,
			nil,
		)
		if (!(alTruthy(xaBeA64PostPureFtP(fwd, refM)))) {
			return nil
		} else {
			res := xaBeA64PostUnscaleInsns(fwd, r, rbit, lout, lblM, lin, trapLive, nil)
			if alEq(alHead(res), alSym("done")) {
				return alCons(reverse(alCons(alTail(res), outBlks)), alTail(rem))
			} else if (alEq(alHead(res), alSym("cont")) && alTruthy(nth(6, blk))) {
				return xaBeA64PostUnscaleChain(
					alTail(rem),
					r,
					rbit,
					lblM,
					lin,
					refM,
					trapLive,
					alWrap((fuel - 1)),
					alCons(alTail(res), outBlks),
				)
			} else {
				return nil
			}
		}
	}
}

// Find `(narrow-load r ...); (ubfm r r 61 60)` inside `fwd`, returning `(pref-rev r . tail)` or nil.
// local
func xaBeA64PostFindZldLsl3(fwd any, prefRev any) any {
	if ((fwd == nil) || (alTail(fwd) == nil)) {
		return nil
	} else {
		i0 := alHead(fwd)
		i1 := alHead(alTail(fwd))
		if (alTruthy(xaBeA64PostNarrowLdP(alHead(i0))) &&
			alEq(alHead(i1), alSym("ubfm")) &&
			alTruthy(func() any {
				r := nth(1, i0)
				return ((r >= 0) &&
					(r <= 28) &&
					alEqual(nth(1, i1), r) &&
					alEqual(nth(2, i1), r) &&
					alEqual(nth(3, i1), 61) &&
					alEqual(nth(4, i1), 60))
			}())) {
			return alCons(alCons(i0, prefRev), alCons(nth(1, i0), alTail(alTail(fwd))))
		} else {
			return xaBeA64PostFindZldLsl3(alTail(fwd), alCons(i0, prefRev))
		}
	}
}

// Flatten a list of forward instruction lists onto `acc` (reversed).
// local
func xaBeA64PostFlatBlks(lists any, acc any) any {
	if (lists == nil) {
		return acc
	} else {
		return xaBeA64PostFlatBlks(alTail(lists), xaRevPrepend(alHead(lists), acc))
	}
}

// Walk forward basic blocks, applying exact-liveness `cset + and-r/orr-r`, `cset/and-bit + cbz`,
// `cset + tst-r + bcond -> ccmp-i`, and narrow-load `lsl #3` compare/mask unscaling.
// local
func xaBeA64PostLiveWalk(blks any, lblM any, lin any, refM any, flagM any, b1M any, tcM any, trapLive any, acc any, chg any) any {
	if (blks == nil) {
		return alCons(chg, reverse(acc))
	} else {
		blk := alHead(blks)
		bid := nth(0, blk)
		lout := xaBeA64PeepBlkLiveOut(
			nth(4, blk),
			nth(5, blk),
			nth(6, blk),
			alWrap((bid + 1)),
			lblM,
			lin,
			trapLive,
			nil,
		)
		b1In := func() any {
			if (b1M == nil) {
				return 0
			} else {
				v := alGet(b1M, bid)
				if (v == nil) {
					return 0
				} else {
					return v
				}
			}
		}()
		nextFwd := func() any { if (alTruthy(nth(6, blk)) && pairp(alTail(blks))) { return reverse(nth(1, alHead(alTail(blks)))) }; return nil }()
		tr := xaBeA64PostRwBlkTailEx(nth(1, blk), lout, b1In, nextFwd, flagM, tcM)
		chg1 := alOr(chg, func() any { return alHead(tr) })
		fwd := reverse(alTail(tr))
		zf := xaBeA64PostFindZldLsl3(fwd, nil)
		if (zf == nil) {
			return xaBeA64PostLiveWalk(
				alTail(blks),
				lblM,
				lin,
				refM,
				flagM,
				b1M,
				tcM,
				trapLive,
				xaRevPrepend(fwd, acc),
				chg1,
			)
		} else {
			prefRev := alHead(zf)
			r := alHead(alTail(zf))
			tail := alTail(alTail(zf))
			rbit := xaBeA64PeepGbit(r)
			r0 := xaBeA64PostUnscaleInsns(tail, r, rbit, lout, lblM, lin, trapLive, nil)
			if alEq(alHead(r0), alSym("done")) {
				nfwd := xaAppendFast(reverse(prefRev), alTail(r0))
				return xaBeA64PostLiveWalk(
					alTail(blks),
					lblM,
					lin,
					refM,
					flagM,
					b1M,
					tcM,
					trapLive,
					xaRevPrepend(nfwd, acc),
					true,
				)
			} else if (alEq(alHead(r0), alSym("cont")) && alTruthy(nth(6, blk))) {
				ch := xaBeA64PostUnscaleChain(alTail(blks), r, rbit, lblM, lin, refM, trapLive, 16, nil)
				if (ch == nil) {
					return xaBeA64PostLiveWalk(
						alTail(blks),
						lblM,
						lin,
						refM,
						flagM,
						b1M,
						tcM,
						trapLive,
						xaRevPrepend(fwd, acc),
						chg1,
					)
				} else {
					nfwd0 := xaAppendFast(reverse(prefRev), alTail(r0))
					acc1 := xaBeA64PostFlatBlks(alHead(ch), xaRevPrepend(nfwd0, acc))
					return xaBeA64PostLiveWalk(alTail(ch), lblM, lin, refM, flagM, b1M, tcM, trapLive, acc1, true)
				}
			} else {
				return xaBeA64PostLiveWalk(
					alTail(blks),
					lblM,
					lin,
					refM,
					flagM,
					b1M,
					tcM,
					trapLive,
					xaRevPrepend(fwd, acc),
					chg1,
				)
			}
		}
	}
}

// True when `op` is a reg-indexed load/store whose base register is operand 2 (`(op rt base idx ...)`).
// local
func xaBeA64PostIdxMemP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rx"), alSym("str-rb"), alSym("str-rh"), alSym("str-rw"), alSym("str-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return true
	default:
		return nil
	}
}

// True when `(add-i 16 base disp)` + `i1` is an atomic `x16` base-displacement indexed load/store pair.
// local
func xaBeA64PostAdd16PairP(i0 any, i1 any) any {
	return alAnd(
		alEq(alHead(i0), alSym("add-i")),
		func() any {
			return alAnd(
				alEqual(nth(1, i0), 16),
				func() any {
					return alAnd(
						func() any {
							b := nth(2, i0)
							disp := nth(3, i0)
							return ((b >= 0) && (b <= 28) && (!(b == 16)) && (disp >= 1) && (disp <= 4095))
						}(),
						func() any {
							return alAnd(
								xaBeA64PostIdxMemP(alHead(i1)),
								func() any {
									return (alEqual(nth(2, i1), 16) &&
										(!(alEqual(nth(3, i1), 16))) &&
										((!(alTruthy(func() any {
												__xar_case_k := alHead(i1)
												switch __xar_case_k {
												case alSym("str-rb"), alSym("str-rh"), alSym("str-rw"), alSym("str-rx"):
													return true
												default:
													return nil
												}
											}()))) ||
											(!(alEqual(nth(1, i1), 16)))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Return the first local label at the start of a block's forward instructions `fwd`, or nil.
// local
func xaBeA64PostBlkEntryLbl(fwd any) any {
	if (pairp(fwd) &&
		alEq(alHead(alHead(fwd)), alSym("lbl")) &&
		alTruthy(xaBeA64PeepLocalLblP(nth(1, alHead(fwd))))) {
		return nth(1, alHead(fwd))
	} else {
		return nil
	}
}

// Find the largest block id `>= bid-h` in `bvec[i..n)` that branches to `lh`, or -1.
// local
func xaBeA64PostFindMaxBack(bvec any, i any, n any, lh any, best any) any {
	if (i >= n) {
		return best
	} else {
		succs := nth(4, alVecRef(bvec, i))
		nb := func() any { if (pairp(succs) && alEqual(alHead(succs), lh)) { return i }; return best }()
		return xaBeA64PostFindMaxBack(bvec, alWrap((i + 1)), n, lh, nb)
	}
}

// True when no block outside `[lo .. hi]` has a branch targeting block `target-bid`.
// local
func xaBeA64PostOnlyInRangeP(bvec any, i any, n any, lo any, hi any, targetBid any, lblM any) any {
	if (i >= n) {
		return true
	} else if ((i >= lo) && (i <= hi)) {
		return xaBeA64PostOnlyInRangeP(bvec, alWrap((i + 1)), n, lo, hi, targetBid, lblM)
	} else {
		succs := nth(4, alVecRef(bvec, i))
		sl := func() any { if pairp(succs) { return alHead(succs) }; return nil }()
		tb := func() any { if (sl == nil) { return nil }; return alGet(lblM, sl) }()
		if ((!(tb == nil)) && (tb == targetBid)) {
			return nil
		} else {
			return xaBeA64PostOnlyInRangeP(bvec, alWrap((i + 1)), n, lo, hi, targetBid, lblM)
		}
	}
}

// Collect out-of-line cold loop-wrap blocks `k > hi` (no fallthrough entry, only entered from `[lo .. hi]`, e.g. negative-index
// checks) jumping back into `[lo .. hi]`; returns `(ok . cold-bids)` or `(nil . nil)` if any true external entry exists.
// local
func xaBeA64PostCheckExtEntries(bvec any, i any, n any, lo any, hi any, lblM any, coldAcc any) any {
	if (i >= n) {
		return alCons(true, coldAcc)
	} else if ((i >= lo) && (i <= hi)) {
		return xaBeA64PostCheckExtEntries(bvec, alWrap((i + 1)), n, lo, hi, lblM, coldAcc)
	} else {
		succs := nth(4, alVecRef(bvec, i))
		sl := func() any { if pairp(succs) { return alHead(succs) }; return nil }()
		tb := func() any { if (sl == nil) { return nil }; return alGet(lblM, sl) }()
		if ((!(tb == nil)) && (tb >= lo) && (tb <= hi)) {
			if ((i > hi) &&
				(!(alTruthy(nth(6, alVecRef(bvec, alWrap((i - 1))))))) &&
				alTruthy(xaBeA64PostOnlyInRangeP(bvec, 0, n, lo, hi, i, lblM))) {
				return xaBeA64PostCheckExtEntries(bvec, alWrap((i + 1)), n, lo, hi, lblM, alCons(i, coldAcc))
			} else {
				return alCons(nil, nil)
			}
		} else {
			return xaBeA64PostCheckExtEntries(bvec, alWrap((i + 1)), n, lo, hi, lblM, coldAcc)
		}
	}
}

// Merge call-freedom and touch/write/exit-live masks of out-of-line cold wrap blocks `cold-bids` into loop summary `sum`.
// local
func xaBeA64PostMergeColdWrap(bvec any, coldBids any, lo any, hi any, lblM any, lin any, trapLive any, touch any, write any, exLive any) any {
	if (coldBids == nil) {
		return []any{true, touch, write, exLive}
	} else {
		bid := alHead(coldBids)
		blk := alVecRef(bvec, bid)
		im := xaBeA64PostLoopInsMasks(nth(1, blk), touch, write)
		if (!(alTruthy(nth(0, im)))) {
			return []any{nil, 0, 0, 0}
		} else {
			el1 := func() any {
				if alTruthy(nth(6, blk)) {
					return (exLive | func() any {
						nb := alWrap((bid + 1))
						if mapp(lin) {
							v := alGet(lin, nb)
							if (v == nil) {
								return 0
							} else {
								return v
							}
						} else if ((nb >= 0) && (nb < alLen(lin))) {
							v := alVecRef(lin, nb)
							if (v < 0) {
								return 0
							} else {
								return v
							}
						} else {
							return 0
						}
					}())
				} else {
					return exLive
				}
			}()
			return xaBeA64PostMergeColdWrap(
				bvec,
				alTail(coldBids),
				lo,
				hi,
				lblM,
				lin,
				trapLive,
				nth(1, im),
				nth(2, im),
				(el1 | nth(5, blk)),
			)
		}
	}
}

// Scan instructions of one loop block for call-freedom and accumulate `(ok touch write)` masks.
// local
func xaBeA64PostLoopInsMasks(insns any, touch any, write any) any {
	if (insns == nil) {
		return []any{true, touch, write}
	} else {
		ins := alHead(insns)
		op := alHead(ins)
		if (alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("svc")) ||
			alEq(op, alSym("b-far"))) {
			return []any{nil, 0, 0}
		} else {
			ud := xaBeA64PeepLiveUd(ins, 477630463, 477626369, nil)
			u := (ud & 536870911)
			d := (alShr(ud, 29) & 536870911)
			return xaBeA64PostLoopInsMasks(alTail(insns), (touch | (u | d)), (write | d))
		}
	}
}

// Scan loop blocks `[i .. hi]` for call-freedom, reg touch/write masks, and exit live-in mask.
// local
func xaBeA64PostLoopSummary(bvec any, i any, hi any, lo any, lblM any, lin any, trapLive any, touch any, write any, exLive any) any {
	if (i > hi) {
		return []any{true, touch, write, exLive}
	} else {
		blk := alVecRef(bvec, i)
		im := xaBeA64PostLoopInsMasks(nth(1, blk), touch, write)
		if (!(alTruthy(nth(0, im)))) {
			return []any{nil, 0, 0, 0}
		} else {
			succs := nth(4, blk)
			sl := func() any { if pairp(succs) { return alHead(succs) }; return nil }()
			tb := func() any { if (sl == nil) { return nil }; return alGet(lblM, sl) }()
			el1 := func() any {
				if (sl == nil) {
					return exLive
				} else if ((!(tb == nil)) && (tb >= lo) && (tb <= hi)) {
					return exLive
				} else {
					return (exLive | xaBeA64PostTgtLin(sl, lblM, lin, trapLive))
				}
			}()
			el2 := func() any {
				if ((i == hi) && alTruthy(nth(6, blk))) {
					return (el1 | func() any {
						nb := alWrap((hi + 1))
						if mapp(lin) {
							v := alGet(lin, nb)
							if (v == nil) {
								return 0
							} else {
								return v
							}
						} else if ((nb >= 0) && (nb < alLen(lin))) {
							v := alVecRef(lin, nb)
							if (v < 0) {
								return 0
							} else {
								return v
							}
						} else {
							return 0
						}
					}())
				} else {
					return (el1 | nth(5, blk))
				}
			}()
			return xaBeA64PostLoopSummary(
				bvec,
				alWrap((i + 1)),
				hi,
				lo,
				lblM,
				lin,
				trapLive,
				nth(1, im),
				nth(2, im),
				el2,
			)
		}
	}
}

// Build list of free caller-saved scratch registers in `{15..8}` absent from `busy`.
// local
func xaBeA64PostFreeRegs(r any, busy any, acc any) any {
	if (r > 15) {
		return acc
	} else {
		return xaBeA64PostFreeRegs(
			alWrap((r + 1)),
			busy,
			func() any { if ((busy & alWrap(alShl(1, r))) == 0) { return alCons(r, acc) }; return acc }(),
		)
	}
}

// Prove `x16` is dead across the remainder of a basic block `tail` given exact block live-out `lout`.
func xaBeA64PostX16DeadBlkP(tail any, lout any) any {
	if (tail == nil) {
		return ((lout & 65536) == 0)
	} else {
		ins := alHead(tail)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepKillsGprP(ins, 16)) {
			return true
		} else if (alEq(op, alSym("b")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk"))) {
			return xaBeA64PostX16DeadBlkP(alTail(tail), lout)
		} else if (alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz"))) {
			if alEqual(nth(1, ins), 16) {
				return nil
			} else {
				return xaBeA64PostX16DeadBlkP(alTail(tail), lout)
			}
		} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, 16)) {
			return xaBeA64PostX16DeadBlkP(alTail(tail), lout)
		} else {
			return nil
		}
	}
}

// Collect loop-invariant `(base . disp)` pairs inside `fwd` eligible for hoisting into `free-rs`.
// local
func xaBeA64PostCollectA16(fwd any, lout any, lwrite any, freeRs any, pm any, hoists any) any {
	if ((fwd == nil) || (alTail(fwd) == nil) || (freeRs == nil)) {
		return []any{pm, hoists, freeRs}
	} else {
		i0 := alHead(fwd)
		i1 := alHead(alTail(fwd))
		tail := alTail(alTail(fwd))
		if (alTruthy(xaBeA64PostAdd16PairP(i0, i1)) &&
			alTruthy(func() any {
				b := nth(2, i0)
				return ((lwrite & alWrap(alShl(1, b))) == 0)
			}()) &&
			alTruthy(xaBeA64PostX16DeadBlkP(tail, lout))) {
			key := alCons(nth(2, i0), nth(3, i0))
			if alHas(pm, key) {
				return xaBeA64PostCollectA16(tail, lout, lwrite, freeRs, pm, hoists)
			} else {
				rf := alHead(freeRs)
				return xaBeA64PostCollectA16(
					tail,
					lout,
					lwrite,
					alTail(freeRs),
					alPut(pm, key, rf),
					alCons([]any{alSym("add-i"), rf, nth(2, i0), nth(3, i0)}, hoists),
				)
			}
		} else {
			return xaBeA64PostCollectA16(alTail(fwd), lout, lwrite, freeRs, pm, hoists)
		}
	}
}

// Collect hoistable `(base . disp)` pairs across loop blocks `[i .. hi]`.
// local
func xaBeA64PostCollectLoopA16(bvec any, i any, hi any, lblM any, lin any, trapLive any, lwrite any, freeRs any, pm any, hoists any) any {
	if ((i > hi) || (freeRs == nil)) {
		return alCons(pm, reverse(hoists))
	} else {
		blk := alVecRef(bvec, i)
		lout := xaBeA64PeepBlkLiveOut(
			nth(4, blk),
			nth(5, blk),
			nth(6, blk),
			alWrap((i + 1)),
			lblM,
			lin,
			trapLive,
			nil,
		)
		r := xaBeA64PostCollectA16(reverse(nth(1, blk)), lout, lwrite, freeRs, pm, hoists)
		return xaBeA64PostCollectLoopA16(
			bvec,
			alWrap((i + 1)),
			hi,
			lblM,
			lin,
			trapLive,
			lwrite,
			nth(2, r),
			nth(0, r),
			nth(1, r),
		)
	}
}

// Rewrite hoisted `(add-i 16 base disp); (op rt 16 idx ...)` pairs in `fwd` to `(op rt rf idx ...)`,
// verifying `x16` is dead after each individual rewritten site so live `x16` consumers are never broken.
// local
func xaBeA64PostRwA16(fwd any, lout any, pm any, acc any) any {
	if (fwd == nil) {
		return reverse(acc)
	} else if (alTail(fwd) == nil) {
		return reverse(alCons(alHead(fwd), acc))
	} else {
		i0 := alHead(fwd)
		i1 := alHead(alTail(fwd))
		tail := alTail(alTail(fwd))
		if (alTruthy(xaBeA64PostAdd16PairP(i0, i1)) && alTruthy(xaBeA64PostX16DeadBlkP(tail, lout))) {
			rf := alGet(pm, alCons(nth(2, i0), nth(3, i0)))
			if (rf == nil) {
				return xaBeA64PostRwA16(alTail(fwd), lout, pm, alCons(i0, acc))
			} else {
				ni1 := alCons(alHead(i1), alCons(nth(1, i1), alCons(rf, alTail(alTail(alTail(i1))))))
				return xaBeA64PostRwA16(tail, lout, pm, alCons(ni1, acc))
			}
		} else {
			return xaBeA64PostRwA16(alTail(fwd), lout, pm, alCons(i0, acc))
		}
	}
}

// Emit rewritten loop blocks `[i .. hi]` onto reversed `acc`, passing each block's exact `lout` for per-site `x16` safety.
// local
func xaBeA64PostEmitHoistedLoop(bvec any, i any, hi any, lblM any, lin any, trapLive any, pm any, acc any) any {
	if (i > hi) {
		return acc
	} else {
		blk := alVecRef(bvec, i)
		lout := xaBeA64PeepBlkLiveOut(
			nth(4, blk),
			nth(5, blk),
			nth(6, blk),
			alWrap((i + 1)),
			lblM,
			lin,
			trapLive,
			nil,
		)
		nfwd := xaBeA64PostRwA16(reverse(nth(1, blk)), lout, pm, nil)
		return xaBeA64PostEmitHoistedLoop(
			bvec,
			alWrap((i + 1)),
			hi,
			lblM,
			lin,
			trapLive,
			pm,
			xaRevPrepend(nfwd, acc),
		)
	}
}

// Walk block vector `bvec[i..n)`, hoisting loop-invariant `(add-i 16 base disp)` out of call-free single-entry loops
// into dead caller-saved registers `x8..x15` right before the loop header label (0 privileged AIR ops, 100% GC-safe).
// local
func xaBeA64PostHoistLoopWalk(bvec any, i any, n any, lblM any, lin any, trapLive any, acc any, chg any) any {
	if (i >= n) {
		return alCons(chg, reverse(acc))
	} else {
		blk := alVecRef(bvec, i)
		fwd := reverse(nth(1, blk))
		lh := func() any { if ((i > 0) && alTruthy(nth(6, alVecRef(bvec, alWrap((i - 1)))))) { return xaBeA64PostBlkEntryLbl(fwd) }; return nil }()
		hi := func() any { if (lh == nil) { return -1 }; return xaBeA64PostFindMaxBack(bvec, i, n, lh, -1) }()
		ext := func() any { if (hi < i) { return alCons(nil, nil) }; return xaBeA64PostCheckExtEntries(bvec, 0, n, i, hi, lblM, nil) }()
		if (!alTruthy(alHead(ext))) {
			return xaBeA64PostHoistLoopWalk(
				bvec,
				alWrap((i + 1)),
				n,
				lblM,
				lin,
				trapLive,
				xaRevPrepend(fwd, acc),
				chg,
			)
		} else {
			sum0 := xaBeA64PostLoopSummary(bvec, i, hi, i, lblM, lin, trapLive, 0, 0, 0)
			sum := func() any {
				if alTruthy(nth(0, sum0)) {
					return xaBeA64PostMergeColdWrap(
						bvec,
						alTail(ext),
						i,
						hi,
						lblM,
						lin,
						trapLive,
						nth(1, sum0),
						nth(2, sum0),
						nth(3, sum0),
					)
				} else {
					return sum0
				}
			}()
			freeRs := func() any { if alTruthy(nth(0, sum)) { return xaBeA64PostFreeRegs(8, (nth(1, sum) | nth(3, sum)), nil) }; return nil }()
			if (freeRs == nil) {
				return xaBeA64PostHoistLoopWalk(
					bvec,
					alWrap((i + 1)),
					n,
					lblM,
					lin,
					trapLive,
					xaRevPrepend(fwd, acc),
					chg,
				)
			} else {
				hc := xaBeA64PostCollectLoopA16(
					bvec,
					i,
					hi,
					lblM,
					lin,
					trapLive,
					nth(2, sum),
					freeRs,
					map[any]any{},
					nil,
				)
				pm := alHead(hc)
				hoists := alTail(hc)
				if (hoists == nil) {
					return xaBeA64PostHoistLoopWalk(
						bvec,
						alWrap((i + 1)),
						n,
						lblM,
						lin,
						trapLive,
						xaRevPrepend(fwd, acc),
						chg,
					)
				} else {
					acc1 := xaBeA64PostEmitHoistedLoop(bvec, i, hi, lblM, lin, trapLive, pm, xaRevPrepend(hoists, acc))
					return xaBeA64PostHoistLoopWalk(bvec, alWrap((hi + 1)), n, lblM, lin, trapLive, acc1, true)
				}
			}
		}
	}
}

// True when `xs` contains an indirect branch (`br`) or any non-local label after function entry (e.g. jump-table targets `xjtb_*`).
// local
func xaBeA64PostUnsafeCfgP(xs any, firstP any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("br")) {
			return true
		} else if (alEq(op, alSym("lbl")) &&
			(!alTruthy(firstP)) &&
			(!(alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))))) {
			return true
		} else {
			return xaBeA64PostUnsafeCfgP(alTail(xs), nil)
		}
	}
}

// True when `xs` holds a `cbz`/`cbnz` on `r` within `fuel` steps of a preceding `cset r` or 1-bit `and-bm r`.
// local
func xaBeA64PostNearCbzP(xs any, r any, fuel any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) && alEqual(nth(1, alHead(xs)), r))
	}()) {
		return true
	} else if alEq(alHead(alHead(xs)), alSym("lbl")) {
		return nil
	} else {
		return xaBeA64PostNearCbzP(alTail(xs), r, alWrap((fuel - 1)))
	}
}

// Zero-alloc prescan for liveness-dependent post-RA rewrites (`cset`/`and-bm(1-bit)` before `cbz`/`cbnz`/`tst-r`/`and-r`/`orr-r`,
// narrow-ld + `lsl #3`, or `add-i 16` + indexed mem).
func xaBeA64PeepHasPostLiveP(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else if alTruthy(func() any {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		return alOr(
			alAnd(
				(alEq(alHead(i0), alSym("cset")) ||
					(alEq(alHead(i0), alSym("and-bm")) && alEqual(nth(4, i0), 0))),
				func() any {
					return alOr(
						(alEq(alHead(i0), alSym("cset")) &&
							(alEq(alHead(i1), alSym("tst-r")) ||
								alEq(alHead(i1), alSym("and-r")) ||
								alEq(alHead(i1), alSym("orr-r")))),
						func() any {
							return xaBeA64PostNearCbzP(alTail(xs), nth(1, i0), 5)
						},
					)
				},
			),
			func() any {
				return alOr(
					alAnd(
						xaBeA64PostNarrowLdP(alHead(i0)),
						func() any {
							return (alEq(alHead(i1), alSym("ubfm")) &&
								alEqual(nth(1, i0), nth(1, i1)) &&
								alEqual(nth(1, i1), nth(2, i1)) &&
								alEqual(nth(3, i1), 61) &&
								alEqual(nth(4, i1), 60))
						},
					),
					func() any {
						return alOr(
							alAnd(
								(alEq(alHead(i0), alSym("ubfm")) || alEq(alHead(i0), alSym("sbfm"))),
								func() any {
									return func() any {
										__xar_case_k := alHead(i1)
										switch __xar_case_k {
										case alSym("add-r"), alSym("sub-r"), alSym("and-r"), alSym("orr-r"), alSym("eor-r"), alSym("cmp-r"), alSym("tst-r"):
											return true
										default:
											return nil
										}
									}()
								},
							),
							func() any {
								return xaBeA64PostAdd16PairP(i0, i1)
							},
						)
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaBeA64PeepHasPostLiveP(alTail(xs))
	}
}

// True when `xs` contains at least one `(cset ...)` followed by `and-r`, `orr-r`, or `tst-r` (gate for cross-block `b1` solve).
// local
func xaBeA64PostHasCsetB1P(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else if (alEq(alHead(alHead(xs)), alSym("cset")) &&
		alTruthy(func() any {
			op1 := alHead(alHead(alTail(xs)))
			return (alEq(op1, alSym("and-r")) || alEq(op1, alSym("orr-r")) || alEq(op1, alSym("tst-r")))
		}())) {
		return true
	} else {
		return xaBeA64PostHasCsetB1P(alTail(xs))
	}
}

// Walk block vector `bvec[i..n)`, sharing `(add-i 16 idx 11)` across multi-array indexed vector ops per block.
// local
func xaBeA64PostShareIdx11Walk(bvec any, i any, n any, lblM any, lin any, trapLive any, acc any, chg any) any {
	if (i >= n) {
		return alCons(chg, reverse(acc))
	} else {
		blk := alVecRef(bvec, i)
		lout := xaBeA64PeepBlkLiveOut(
			nth(4, blk),
			nth(5, blk),
			nth(6, blk),
			alWrap((i + 1)),
			lblM,
			lin,
			trapLive,
			nil,
		)
		r := xaBeA64PostShareIdx11Blk(reverse(nth(1, blk)), lout, nil, nil)
		return xaBeA64PostShareIdx11Walk(
			bvec,
			alWrap((i + 1)),
			n,
			lblM,
			lin,
			trapLive,
			xaRevPrepend(alTail(r), acc),
			alOr(chg, func() any { return alHead(r) }),
		)
	}
}

// True when `xs` holds at least one `(add-i 16 _ 11)` instruction (fast zero-alloc gate for multi-array idx11 sharing).
// local
func xaBeA64PostHasAdd11P(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alEq(alHead(alHead(xs)), alSym("add-i")) &&
		alEqual(nth(1, alHead(xs)), 16) &&
		alEqual(nth(3, alHead(xs)), 11)) {
		return true
	} else {
		return xaBeA64PostHasAdd11P(alTail(xs))
	}
}

// Collect external `xfn_*` tail-call targets in `xs` into a conservative `call-use-m` (`x0..x11` live; `x12..x15` never AArch64 ABI args).
// local
func xaBeA64PostTcUseMap(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alEq(op, alSym("b")) && stringp(nth(1, ins)) && alTruthy(xaBeA64StrPfxP(nth(1, ins), "xfn_"))) {
			return xaBeA64PostTcUseMap(alTail(xs), alPut(m, nth(1, ins), 4095))
		} else {
			return xaBeA64PostTcUseMap(alTail(xs), m)
		}
	}
}

// Run GC-root-safe backward-liveness post-RA pass (skips functions with local `adr-lbl`, `br`, or non-entry non-local labels such as `xjtb_*`):
// applies `cset`/`and-bit` fusion, `cset + tst-r -> ccmp-i`, narrow-load `lsl #3` unscaling, call-free loop `(add-i 16 base disp)` hoisting,
// and multi-array `(add-i 16 idx 11)` intra-block sharing.
func xaBeA64PeepPostLiveEx(ir any, refM any, flagM any) any {
	if alTruthy(xaBeA64PostUnsafeCfgP(ir, true)) {
		return ir
	} else {
		tcM0 := xaBeA64PostTcUseMap(ir, map[any]any{})
		tcM := func() any { if (alLen(tcM0) > 0) { return tcM0 }; return nil }()
		sp := xaBeA64PeepSplitBlksEx(
			ir,
			0,
			nil,
			nil,
			nil,
			0,
			0,
			477630463,
			477626369,
			tcM,
			true,
			nil,
			map[any]any{},
			nil,
		)
		revBlks := nth(0, sp)
		lblM := nth(1, sp)
		hasLadr := nth(2, sp)
		if alTruthy(hasLadr) {
			return ir
		} else {
			lin := xaBeA64PeepLiveSolve(revBlks, lblM, map[any]any{}, 477626369, tcM, 32)
			fwdBlks := reverse(revBlks)
			bv0 := xaAirListToVec(fwdBlks)
			b1M := func() any { if alTruthy(xaBeA64PostHasCsetB1P(ir)) { return xaBeA64PostB1Solve(bv0, lblM, alPut(map[any]any{}, 0, 0), 32) }; return nil }()
			res := xaBeA64PostLiveWalk(fwdBlks, lblM, lin, refM, flagM, b1M, tcM, 477626369, nil, nil)
			ir1 := func() any { if alTruthy(alHead(res)) { return alTail(res) }; return ir }()
			bvec := func() any {
				if alTruthy(alHead(res)) {
					sp2 := xaBeA64PeepSplitBlksEx(
						ir1,
						0,
						nil,
						nil,
						nil,
						0,
						0,
						477630463,
						477626369,
						tcM,
						true,
						nil,
						map[any]any{},
						nil,
					)
					if alTruthy(nth(2, sp2)) {
						return nil
					} else {
						return []any{
							xaAirListToVec(reverse(nth(0, sp2))),
							nth(1, sp2),
							xaBeA64PeepLiveSolve(nth(0, sp2), nth(1, sp2), map[any]any{}, 477626369, tcM, 32),
						}
					}
				} else {
					return []any{bv0, lblM, lin}
				}
			}()
			if (bvec == nil) {
				return ir1
			} else {
				hr := xaBeA64PostHoistLoopWalk(
					nth(0, bvec),
					0,
					alLen(nth(0, bvec)),
					nth(1, bvec),
					nth(2, bvec),
					477626369,
					nil,
					nil,
				)
				ir2 := func() any { if alTruthy(alHead(hr)) { return alTail(hr) }; return ir1 }()
				if (!alTruthy(xaBeA64PostHasAdd11P(ir2))) {
					return ir2
				} else {
					bv2 := func() any {
						if alTruthy(alHead(hr)) {
							sp3 := xaBeA64PeepSplitBlksEx(
								ir2,
								0,
								nil,
								nil,
								nil,
								0,
								0,
								477630463,
								477626369,
								tcM,
								true,
								nil,
								map[any]any{},
								nil,
							)
							if alTruthy(nth(2, sp3)) {
								return nil
							} else {
								return []any{
									xaAirListToVec(reverse(nth(0, sp3))),
									nth(1, sp3),
									xaBeA64PeepLiveSolve(nth(0, sp3), nth(1, sp3), map[any]any{}, 477626369, tcM, 32),
								}
							}
						} else {
							return bvec
						}
					}()
					if (bv2 == nil) {
						return ir2
					} else {
						sr := xaBeA64PostShareIdx11Walk(
							nth(0, bv2),
							0,
							alLen(nth(0, bv2)),
							nth(1, bv2),
							nth(2, bv2),
							477626369,
							nil,
							nil,
						)
						if alTruthy(alHead(sr)) {
							return alTail(sr)
						} else {
							return ir2
						}
					}
				}
			}
		}
	}
}

// Backward-compatible wrapper around `xa-be-a64-peep-post-live-ex` with empty `flag-m`.
func xaBeA64PeepPostLive(ir any, refM any) any {
	return xaBeA64PeepPostLiveEx(ir, refM, nil)
}

// Save the 15 reentrant TC slots into `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_save` helper.
// local
func xaBeA64TrampSaveTcX9(specs any, acc any) any {
	if (specs == nil) {
		return alCons([]any{alSym("ret")}, acc)
	} else {
		sp := alHead(specs)
		tcOff := nth(0, sp)
		rel := alWrap((nth(1, sp) - 288))
		resetVal := nth(2, sp)
		a1 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 28, tcOff, 17, acc)
		a2 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 9, rel, 17, a1)
		a3 := func() any { if (resetVal == nil) { return a2 }; return xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, tcOff, 17, xaBeA64EmitImm64Onto(16, resetVal, a2)) }()
		return xaBeA64TrampSaveTcX9(alTail(specs), a3)
	}
}

// Restore the 15 reentrant TC slots from `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_rest` helper.
// local
func xaBeA64TrampRestTcX9(specs any, acc any) any {
	if (specs == nil) {
		return alCons([]any{alSym("ret")}, acc)
	} else {
		sp := alHead(specs)
		tcOff := nth(0, sp)
		rel := alWrap((nth(1, sp) - 288))
		__th_1 := acc
		__th_2 := xaBeA64EmitLoadOffOnto(alSym("x"), 16, 9, rel, 17, __th_1)
		__th_3 := xaBeA64EmitStoreOffOnto(alSym("x"), 16, 28, tcOff, 17, __th_2)
		return xaBeA64TrampRestTcX9(alTail(specs), __th_3)
	}
}

// Emit once-per-object shared AArch64 export-c TC save/restore helpers (`x9 = sp + base + 288`).
func xaBeA64TrampSharedHelpers() any {
	specs := xaBeA64TrampTcSpecs()
	__th_1 := xaBeA64TrampSaveTcX9(specs, []any{[]any{alSym("lbl"), "__xa_a64_tramp_tc_save"}})
	__th_2 := alCons([]any{alSym("lbl"), "__xa_a64_tramp_tc_rest"}, __th_1)
	__th_3 := xaBeA64TrampRestTcX9(specs, __th_2)
	return reverse(__th_3)
}

// Emit inline or outlined AArch64 15-slot TC save onto `acc`.
func xaBeA64TrampSaveTcOpt(tcSpecs any, base any, outP any, acc any) any {
	if alTruthy(outP) {
		return alCons([]any{alSym("bl"), "__xa_a64_tramp_tc_save"}, xaBeA64EmitAddOffOnto(9, 31, alWrap((base + 288)), 17, acc))
	} else {
		return xaBeA64TrampSaveTcLoop(tcSpecs, base, acc)
	}
}

// Emit inline or outlined AArch64 15-slot TC restore onto `acc`.
func xaBeA64TrampRestTcOpt(tcSpecs any, base any, outP any, acc any) any {
	if alTruthy(outP) {
		return alCons([]any{alSym("bl"), "__xa_a64_tramp_tc_rest"}, xaBeA64EmitAddOffOnto(9, 31, alWrap((base + 288)), 17, acc))
	} else {
		return xaBeA64TrampRestoreTcLoop(tcSpecs, base, acc)
	}
}

