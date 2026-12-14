// [Alien pure view (go) | 228 fns, 0 structs | 0 effectful]
// effects: pmap=1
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

// Parses an S-expression scalar or (v/vec elem lanes) vector type into canonical AIR representation.
func xaAirParseType(form any) any {
	if symbolp(form) {
		s := alStr(form)
		if alTruthy(xaAirTypeValidP(s)) {
			return xaAirOk(s)
		} else {
			return xaAirErr(alCat("air-parse: invalid type ", s))
		}
	} else if stringp(form) {
		if alTruthy(xaAirTypeValidP(form)) {
			return xaAirOk(form)
		} else {
			return xaAirErr(alCat("air-parse: invalid type ", form))
		}
	} else if (pairp(form) && alTruthy(xaAirProperListP(form)) && alEqual(xaListLen(form), 3)) {
		hd := xaAirIdentStr(alHead(form))
		el := xaAirIdentStr(nth(1, form))
		lanes := nth(2, form)
		if ((alEqual(hd, "v") || alEqual(hd, "vec")) && stringp(el)) {
			vty := []any{alSym("vec"), el, lanes}
			if alTruthy(xaAirTypeValidP(vty)) {
				return xaAirOk(vty)
			} else {
				return xaAirErr("air-parse: invalid vector type")
			}
		} else {
			return xaAirErr("air-parse: invalid type form")
		}
	} else {
		return xaAirErr("air-parse: invalid type form")
	}
}

// Parses an S-expression refinement fact (fix, kind, tag, range, len-of, len-is, len-class, the W13-C claims
// `len-lin` / `shape`, etc.) with domain validation; the internal `cert` wrapper is rejected.
func xaAirParseFact(form any) any {
	if symbolp(form) {
		s := alStr(form)
		if alTruthy(xaAirFactValidP(s)) {
			return xaAirOk(s)
		} else {
			return xaAirErr(alCat("air-parse: invalid fact ", s))
		}
	} else if stringp(form) {
		if alTruthy(xaAirFactValidP(form)) {
			return xaAirOk(form)
		} else {
			return xaAirErr(alCat("air-parse: invalid fact ", form))
		}
	} else if (pairp(form) && alTruthy(xaAirProperListP(form))) {
		hd := xaAirIdentStr(alHead(form))
		n := xaListLen(form)
		if (alEqual(hd, "kind") && alEqual(n, 2)) {
			k := xaAirIdentStr(nth(1, form))
			if (stringp(k) && (alEqual(k, "list") || (!(xaAirKindInfo(k) == nil)))) {
				return xaAirOk([]any{"kind", k})
			} else {
				return xaAirErr("air-parse: invalid kind in fact")
			}
		} else if (alEqual(hd, "tag") && alEqual(n, 2)) {
			tg := nth(1, form)
			if (numberp(tg) && (tg >= 0) && (tg <= 7)) {
				return xaAirOk([]any{"tag", tg})
			} else {
				return xaAirErr("air-parse: invalid tag in fact")
			}
		} else if (alEqual(hd, "range") && alEqual(n, 3)) {
			lo := nth(1, form)
			hi := nth(2, form)
			if (numberp(lo) && numberp(hi) && (lo <= hi)) {
				return xaAirOk([]any{"range", lo, hi})
			} else {
				return xaAirErr("air-parse: invalid range in fact")
			}
		} else if (alEqual(hd, "len-of") && alEqual(n, 2)) {
			vn := xaAirValIdentStr(nth(1, form))
			if stringp(vn) {
				return xaAirOk([]any{"len-of", vn})
			} else {
				return xaAirErr("air-parse: invalid len-of in fact")
			}
		} else if ((alEqual(hd, "len-is") || alEqual(hd, "len-class")) && alEqual(n, 2)) {
			f := []any{
				hd,
				func() any { if alEqual(hd, "len-is") { return nth(1, form) }; return xaAirIdentStr(nth(1, form)) }(),
			}
			if alTruthy(xaAirFactValidP(f)) {
				return xaAirOk(f)
			} else {
				return xaAirErr(alCat("air-parse: invalid ", alCat(hd, " in fact")))
			}
		} else if (alEqual(hd, "len-lin") || alEqual(hd, "shape") || alEqual(hd, "cert")) {
			return xaAirWproofParseFact(hd, form)
		} else {
			return xaAirErr("air-parse: invalid fact form")
		}
	} else {
		return xaAirErr("air-parse: invalid fact form")
	}
}

// Tail-recursively parses a list of refinement facts, short-circuiting on the first error.
func xaAirParseFactsLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		fr := xaAirParseFact(alHead(xs))
		if alTruthy(xaAirErrP(fr)) {
			return fr
		} else {
			return xaAirParseFactsLoop(alTail(xs), alCons(alTail(fr), acc))
		}
	}
}

// Parses a function or block parameter (bare name defaulting to val, or typed with optional facts).
func xaAirParseParam(form any) any {
	if symbolp(form) {
		nm := xaAirValIdentStr(form)
		if (nm == nil) {
			return xaAirErr("air-parse: invalid param name")
		} else {
			return xaAirOk([]any{nm, "val", nil})
		}
	} else if (pairp(form) && alTruthy(xaAirProperListP(form)) && (xaListLen(form) >= 2)) {
		nm := xaAirValIdentStr(alHead(form))
		if (nm == nil) {
			return xaAirErr("air-parse: param name must be non-empty symbol or string (not t)")
		} else {
			tr := xaAirParseType(nth(1, form))
			if alTruthy(xaAirErrP(tr)) {
				return tr
			} else {
				rest := alTail(alTail(form))
				if (rest == nil) {
					return xaAirOk([]any{nm, alTail(tr), nil})
				} else if (alTail(rest) == nil) {
					f1 := alHead(rest)
					if (f1 == nil) {
						return xaAirOk([]any{nm, alTail(tr), nil})
					} else {
						sfr := xaAirParseFact(f1)
						if (!alTruthy(xaAirErrP(sfr))) {
							return xaAirOk([]any{nm, alTail(tr), []any{alTail(sfr)}})
						} else if (pairp(f1) && alTruthy(xaAirProperListP(f1))) {
							lfr := xaAirParseFactsLoop(f1, nil)
							if alTruthy(xaAirErrP(lfr)) {
								return lfr
							} else {
								return xaAirOk([]any{nm, alTail(tr), alTail(lfr)})
							}
						} else {
							return sfr
						}
					}
				} else {
					fr := xaAirParseFactsLoop(rest, nil)
					if alTruthy(xaAirErrP(fr)) {
						return fr
					} else {
						return xaAirOk([]any{nm, alTail(tr), alTail(fr)})
					}
				}
			}
		}
	} else {
		return xaAirErr("air-parse: malformed parameter")
	}
}

// Tail-recursively parses a parameter list into canonical (name type facts) entries.
func xaAirParseParamsLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		pr := xaAirParseParam(alHead(xs))
		if alTruthy(xaAirErrP(pr)) {
			return pr
		} else {
			return xaAirParseParamsLoop(alTail(xs), alCons(alTail(pr), acc))
		}
	}
}

// Rejects duplicate SSA value names within a parameter list using a balanced string map.
func xaAirCheckDupParamsLoop(ps any, seen any) any {
	if (ps == nil) {
		return xaAirOk(true)
	} else {
		nm := nth(0, alHead(ps))
		if alTruthy(xaSbHasP(nm, seen)) {
			return xaAirErr(alCat("air-parse: duplicate SSA value ", nm))
		} else {
			return xaAirCheckDupParamsLoop(alTail(ps), xaSbPut(nm, true, seen))
		}
	}
}

// Tail-recursively parses a function's return type signature list.
func xaAirParseRetsLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		tr := xaAirParseType(alHead(xs))
		if alTruthy(xaAirErrP(tr)) {
			return tr
		} else {
			return xaAirParseRetsLoop(alTail(xs), alCons(alTail(tr), acc))
		}
	}
}

// Folds a list of effect names or integer masks into a validated 9-bit effect bitmask.
func xaAirParseEffsLoop(xs any, mask any) any {
	if (xs == nil) {
		return xaAirOk(mask)
	} else {
		x := alHead(xs)
		if numberp(x) {
			if ((x >= 0) && (x <= 511)) {
				return xaAirParseEffsLoop(alTail(xs), (mask | x))
			} else {
				return xaAirErr("air-parse: effect mask out of range 0..511")
			}
		} else {
			s := xaAirIdentStr(x)
			if (s == nil) {
				return xaAirErr("air-parse: invalid effect entry")
			} else {
				b := xaAirEffBit(s)
				if alEqual(b, 0) {
					return xaAirErr(alCat("air-parse: unknown effect ", s))
				} else {
					return xaAirParseEffsLoop(alTail(xs), (mask | b))
				}
			}
		}
	}
}

// Folds a list of capability names or integer masks into a validated 10-bit capability bitmask (0..1023).
func xaAirParseCapsLoop(xs any, mask any) any {
	if (xs == nil) {
		return xaAirOk(mask)
	} else {
		x := alHead(xs)
		if numberp(x) {
			if ((x >= 0) && (x <= 1023)) {
				return xaAirParseCapsLoop(alTail(xs), (mask | x))
			} else {
				return xaAirErr("air-parse: cap mask out of range 0..1023")
			}
		} else {
			s := xaAirIdentStr(x)
			if (s == nil) {
				return xaAirErr("air-parse: invalid cap entry")
			} else {
				b := xaAirCapBit(s)
				if alEqual(b, 0) {
					return xaAirErr(alCat("air-parse: unknown cap ", s))
				} else {
					return xaAirParseCapsLoop(alTail(xs), (mask | b))
				}
			}
		}
	}
}

// Canonicalizes textual special floating-point literals (inf, +inf, -inf, nan).
func xaAirSpecialFloatStr(s any) any {
	low := stringDowncase(s)
	if (alEqual(low, "inf") || alEqual(low, "+inf")) {
		return "inf"
	} else if alEqual(low, "-inf") {
		return "-inf"
	} else if alEqual(low, "nan") {
		return "nan"
	} else {
		return nil
	}
}

// Parses an (f ...) float immediate payload, accepting numbers, hex bit patterns, and special floats.
func xaAirParseOperandF(v any) any {
	if f64p(v) {
		return xaAirOk([]any{alSym("imm-f"), alStr(v)})
	} else if numberp(v) {
		return xaAirOk([]any{alSym("imm-f"), alStr(f64(v))})
	} else if symbolp(v) {
		s := alStr(v)
		if alTruthy(xaAirHexImmP(s)) {
			return xaAirOk([]any{alSym("imm-f"), s})
		} else {
			sp := xaAirSpecialFloatStr(s)
			if stringp(sp) {
				return xaAirOk([]any{alSym("imm-f"), sp})
			} else {
				return xaAirErr(alCat("air-parse: invalid (f ...) float literal ", s))
			}
		}
	} else if stringp(v) {
		if alTruthy(xaAirHexImmP(v)) {
			return xaAirOk([]any{alSym("imm-f"), v})
		} else if alTruthy(xaStdFlLitP(v)) {
			return xaAirOk([]any{alSym("imm-f"), alStr(f64(v))})
		} else {
			sp := xaAirSpecialFloatStr(v)
			if stringp(sp) {
				return xaAirOk([]any{alSym("imm-f"), sp})
			} else {
				return xaAirErr(alCat("air-parse: invalid (f ...) float literal ", v))
			}
		}
	} else {
		return xaAirErr("air-parse: invalid (f ...) operand")
	}
}

// Parses a non-block-ref AIR operand (literals, SSA vars, and tagged immediate forms).
func xaAirParseSimpleOperand(form any) any {
	if (form == nil) {
		return xaAirOk([]any{alSym("imm-nil")})
	} else if alEqual(form, true) {
		return xaAirOk([]any{alSym("imm-t")})
	} else if symbolp(form) {
		s := alStr(form)
		if (alLen(s) > 0) {
			return xaAirOk([]any{alSym("var"), s})
		} else {
			return xaAirErr("air-parse: empty var name")
		}
	} else if numberp(form) {
		return xaAirOk([]any{alSym("imm-i"), form})
	} else if f64p(form) {
		return xaAirOk([]any{alSym("imm-f"), alStr(form)})
	} else if stringp(form) {
		return xaAirOk([]any{alSym("imm-str"), form})
	} else if (pairp(form) && alTruthy(xaAirProperListP(form))) {
		hd := xaAirIdentStr(alHead(form))
		n := xaListLen(form)
		if (alEqual(hd, "i") && alEqual(n, 2) && numberp(nth(1, form))) {
			return xaAirOk([]any{alSym("imm-i"), nth(1, form)})
		} else if (alEqual(hd, "f") && alEqual(n, 2)) {
			return xaAirParseOperandF(nth(1, form))
		} else if (alEqual(hd, "sym") && alEqual(n, 2)) {
			v := nth(1, form)
			if symbolp(v) {
				return xaAirOk([]any{alSym("imm-sym"), alStr(v)})
			} else if stringp(v) {
				return xaAirOk([]any{alSym("imm-sym"), stringDowncase(v)})
			} else {
				return xaAirErr("air-parse: invalid (sym ...) operand")
			}
		} else if (alEqual(hd, "str") && alEqual(n, 2) && stringp(nth(1, form))) {
			return xaAirOk([]any{alSym("imm-str"), nth(1, form)})
		} else if (alEqual(hd, "data") && alEqual(n, 2)) {
			lbl := xaAirIdentStr(nth(1, form))
			if (lbl == nil) {
				return xaAirErr("air-parse: invalid (data ...) operand")
			} else {
				return xaAirOk([]any{alSym("imm-data"), lbl})
			}
		} else if (alEqual(hd, "type") && alEqual(n, 2)) {
			tr := xaAirParseType(nth(1, form))
			if alTruthy(xaAirErrP(tr)) {
				return tr
			} else {
				return xaAirOk([]any{alSym("imm-type"), alTail(tr)})
			}
		} else if (alEqual(hd, "kind") && alEqual(n, 2)) {
			k := xaAirIdentStr(nth(1, form))
			if alTruthy(xaAirGuardKindP(k)) {
				return xaAirOk([]any{alSym("imm-kind"), k})
			} else {
				return xaAirErr("air-parse: unknown kind in (kind ...)")
			}
		} else if (alEqual(hd, "fact") && alEqual(n, 2)) {
			fr := xaAirParseFact(nth(1, form))
			if alTruthy(xaAirErrP(fr)) {
				return fr
			} else {
				return xaAirOk([]any{alSym("imm-fact"), alTail(fr)})
			}
		} else if alEqual(hd, "blk") {
			return xaAirErr("air-parse: nested (blk ...) not allowed inside block-ref args")
		} else if (alEqual(hd, "v") || alEqual(hd, "vec")) {
			tr := xaAirParseType(form)
			if alTruthy(xaAirErrP(tr)) {
				return tr
			} else {
				return xaAirOk([]any{alSym("imm-type"), alTail(tr)})
			}
		} else {
			return xaAirErr("air-parse: malformed operand form")
		}
	} else {
		return xaAirErr("air-parse: malformed operand")
	}
}

// Tail-recursively parses the argument operands passed to a block target reference.
func xaAirParseBlkRefArgs(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		or1 := xaAirParseSimpleOperand(alHead(xs))
		if alTruthy(xaAirErrP(or1)) {
			return or1
		} else {
			return xaAirParseBlkRefArgs(alTail(xs), alCons(alTail(or1), acc))
		}
	}
}

// Parses a block jump target as either a bare label or (label arg...) carrying block arguments.
func xaAirParseBlkRef(form any) any {
	if (symbolp(form) || stringp(form)) {
		bn := xaAirIdentStr(form)
		if (bn == nil) {
			return xaAirErr("air-parse: block ref name must be non-empty symbol or string")
		} else {
			return xaAirOk([]any{alSym("blk-ref"), bn, nil})
		}
	} else if (pairp(form) && alTruthy(xaAirProperListP(form))) {
		bn := xaAirIdentStr(alHead(form))
		if (bn == nil) {
			return xaAirErr("air-parse: block ref name must be non-empty symbol or string")
		} else {
			ar := xaAirParseBlkRefArgs(alTail(form), nil)
			if alTruthy(xaAirErrP(ar)) {
				return ar
			} else {
				return xaAirOk([]any{alSym("blk-ref"), bn, alTail(ar)})
			}
		}
	} else {
		return xaAirErr("air-parse: malformed block ref")
	}
}

// Parses any instruction operand, routing (blk ...) forms to block-ref parsing and others to simple operands.
func xaAirParseOperand(form any) any {
	if (pairp(form) &&
		alTruthy(xaAirProperListP(form)) &&
		(xaListLen(form) >= 2) &&
		alEqual(xaAirIdentStr(alHead(form)), "blk")) {
		return xaAirParseBlkRef(alTail(form))
	} else {
		return xaAirParseSimpleOperand(form)
	}
}

// Tests whether an S-expression is a trailing metadata clause (facts, src, ord, reuse, cap, eff, attr).
func xaAirClauseHeadP(x any) any {
	if (pairp(x) && alTruthy(xaAirProperListP(x))) {
		hd := xaAirIdentStr(alHead(x))
		return alOr(
			alEqual(hd, "facts"),
			func() any {
				return alOr(
					alEqual(hd, "src"),
					func() any {
						return alOr(
							alEqual(hd, "ord"),
							func() any {
								return alOr(
									alEqual(hd, "reuse"),
									func() any {
										return alOr(
											alEqual(hd, "cap"),
											func() any {
												return alOr(
													alEqual(hd, "eff"),
													func() any {
														return alOr(alEqual(hd, "attr"), func() any { return xaAirReservedClauseP(hd) })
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
	} else {
		return nil
	}
}

// Wave-13 internal trailing clauses: only the compiler creates them in memory, so parsed input must not carry them.
func xaAirReservedClauseP(hd any) bool {
	return (alEqual(hd, "wproof") ||
		alEqual(hd, "wproof-body") ||
		alEqual(hd, "wproof-calls") ||
		alEqual(hd, "abi") ||
		alEqual(hd, "fma3") ||
		alEqual(hd, "f16c") ||
		alEqual(hd, "sse41") ||
		alEqual(hd, "fpre") ||
		alEqual(hd, "nz") ||
		alEqual(hd, "u32"))
}

// Internal function attributes (`wproof-body`, `wproof-calls`, `fpre`, `h-final`, `mod-local`, `raw-mv`, `raw-f64-v2`,
// `closed-world`, and the leaf clone compile's `leaf-nojt`), rejected in parsed input as atoms and as list heads since
// `xa-air-v-has-tag-p` matches both shapes.
func xaAirReservedFnAttrP(x any) bool {
	k := func() any {
		if (pairp(x) && alTruthy(xaAirProperListP(x))) {
			return xaAirIdentStr(alHead(x))
		} else if (symbolp(x) || stringp(x)) {
			return xaAirIdentStr(x)
		} else {
			return nil
		}
	}()
	return (alEqual(k, "h-final") ||
		alEqual(k, "wproof-body") ||
		alEqual(k, "wproof-calls") ||
		alEqual(k, "fpre") ||
		alEqual(k, "mod-local") ||
		alEqual(k, "raw-mv") ||
		alEqual(k, "raw-f64-v2") ||
		alEqual(k, "closed-world") ||
		alEqual(k, "leaf-nojt"))
}

// Rejects (attr k v) keys that have dedicated first-class clause syntax.
func xaAirReservedAttrKeyP(k any) any {
	return alOr(
		alEqual(k, "ord"),
		func() any {
			return alOr(
				alEqual(k, "reuse"),
				func() any {
					return alOr(
						alEqual(k, "cap"),
						func() any {
							return alOr(
								alEqual(k, "eff"),
								func() any {
									return alOr(
										alEqual(k, "facts"),
										func() any {
											return alOr(alEqual(k, "src"), func() any { return xaAirReservedClauseP(k) })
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

// Checks whether an attribute alist already contains a key to detect duplicate clauses.
func xaAirAttrHasKeyP(attrs any, k any) any {
	if (attrs == nil) {
		return nil
	} else if alEqual(nth(0, alHead(attrs)), k) {
		return true
	} else {
		return xaAirAttrHasKeyP(alTail(attrs), k)
	}
}

// Strips trailing metadata clauses off a reversed raw argument list, separating operands from clauses.
func xaAirSplitTailClausesLoop(revXs any, clauses any) any {
	if (pairp(revXs) && alTruthy(xaAirClauseHeadP(alHead(revXs)))) {
		return xaAirSplitTailClausesLoop(alTail(revXs), alCons(alHead(revXs), clauses))
	} else {
		return alCons(reverse(revXs), clauses)
	}
}

// Parses trailing instruction/terminator clauses into (facts src attrs), enforcing uniqueness and domains.
func xaAirParseClausesLoop(xs any, facts any, src any, attrs any) any {
	if (xs == nil) {
		return xaAirOk([]any{facts, src, reverse(attrs)})
	} else {
		cl := alHead(xs)
		if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
			return xaAirErr("air-parse: malformed trailing clause")
		} else {
			hd := xaAirIdentStr(alHead(cl))
			n := xaListLen(cl)
			if alTruthy(xaAirReservedClauseP(hd)) {
				return xaAirErr(xaCat3("air-parse: reserved (", hd, " ...) clause"))
			} else if alEqual(hd, "facts") {
				fr := xaAirParseFactsLoop(alTail(cl), nil)
				if alTruthy(xaAirErrP(fr)) {
					return fr
				} else {
					return xaAirParseClausesLoop(alTail(xs), xaAppendFast(facts, alTail(fr)), src, attrs)
				}
			} else if (alEqual(hd, "src") && alEqual(n, 2)) {
				v := nth(1, cl)
				if ((v == nil) || (numberp(v) && (v >= 0) && (v <= 2305843009213693951))) {
					return xaAirParseClausesLoop(alTail(xs), facts, v, attrs)
				} else {
					return xaAirErr("air-parse: (src ...) expects non-negative fixnum or nil")
				}
			} else if (alEqual(hd, "ord") && alEqual(n, 2)) {
				o := xaAirIdentStr(nth(1, cl))
				if ((!stringp(o)) || (!alTruthy(xaAirOrdValidP(o)))) {
					return xaAirErr("air-parse: invalid (ord ...) clause")
				} else if alTruthy(xaAirAttrHasKeyP(attrs, "ord")) {
					return xaAirErr("air-parse: duplicate (ord ...) clause")
				} else {
					return xaAirParseClausesLoop(alTail(xs), facts, src, alCons([]any{"ord", o}, attrs))
				}
			} else if (alEqual(hd, "reuse") && (n <= 2)) {
				rv := func() any { if (n == 2) { return nth(1, cl) }; return true }()
				if ((!(rv == nil)) && (!(alEqual(rv, true)))) {
					return xaAirErr("air-parse: (reuse ...) expects boolean or no args")
				} else if alTruthy(xaAirAttrHasKeyP(attrs, "reuse")) {
					return xaAirErr("air-parse: duplicate (reuse ...) clause")
				} else {
					return xaAirParseClausesLoop(
						alTail(xs),
						facts,
						src,
						alCons([]any{"reuse", func() any { if (rv == nil) { return nil }; return true }()}, attrs),
					)
				}
			} else if (alEqual(hd, "cap") && alEqual(n, 2)) {
				cp := xaAirIdentStr(nth(1, cl))
				if ((!stringp(cp)) || alEqual(xaAirCapBit(cp), 0)) {
					return xaAirErr(alCat("air-parse: invalid (cap ...) clause ", func() any { if stringp(cp) { return cp }; return "" }()))
				} else if alTruthy(xaAirAttrHasKeyP(attrs, "cap")) {
					return xaAirErr("air-parse: duplicate (cap ...) clause")
				} else {
					return xaAirParseClausesLoop(alTail(xs), facts, src, alCons([]any{"cap", cp}, attrs))
				}
			} else if (alEqual(hd, "eff") && (n >= 2)) {
				if alTruthy(xaAirAttrHasKeyP(attrs, "eff")) {
					return xaAirErr("air-parse: duplicate (eff ...) clause")
				} else {
					er := xaAirParseEffsLoop(alTail(cl), 0)
					if alTruthy(xaAirErrP(er)) {
						return er
					} else {
						return xaAirParseClausesLoop(alTail(xs), facts, src, alCons([]any{"eff", alTail(er)}, attrs))
					}
				}
			} else if (alEqual(hd, "attr") && alEqual(n, 3)) {
				ak := xaAirIdentStr(nth(1, cl))
				if (!stringp(ak)) {
					return xaAirErr("air-parse: invalid (attr ...) key")
				} else if alTruthy(xaAirReservedAttrKeyP(ak)) {
					return xaAirErr(alCat("air-parse: reserved attr key ", ak))
				} else {
					return xaAirParseClausesLoop(alTail(xs), facts, src, alCons([]any{ak, nth(2, cl)}, attrs))
				}
			} else {
				return xaAirErr(alCat("air-parse: invalid or unknown clause ", func() any { if stringp(hd) { return hd }; return "" }()))
			}
		}
	}
}

// Tail-recursively parses a homogeneous list of general AIR operands.
func xaAirParseOpListLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		or1 := xaAirParseOperand(alHead(xs))
		if alTruthy(xaAirErrP(or1)) {
			return or1
		} else {
			return xaAirParseOpListLoop(alTail(xs), alCons(alTail(or1), acc))
		}
	}
}

// Identifies memory and atomic ops whose first argument is a type token rather than a regular operand.
func xaAirOpTakesType0P(op any) any {
	return (alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.vol") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc") ||
		alEqual(op, "l.cas") ||
		alEqual(op, "l.xchg") ||
		alEqual(op, "l.xadd") ||
		alEqual(op, "v.load") ||
		alEqual(op, "v.store"))
}

// Identifies call, trap, syscall, and symbol ops whose first argument is a bare symbol name.
func xaAirOpTakesSym0P(op any) any {
	return (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "call.ext.raw") ||
		alEqual(op, "tailcall") ||
		alEqual(op, "tailcall.u") ||
		alEqual(op, "tailcall.rt") ||
		alEqual(op, "h.clo.new") ||
		alEqual(op, "l.cpu.has") ||
		alEqual(op, "l.sys") ||
		alEqual(op, "l.sym.addr") ||
		alEqual(op, "trap"))
}

// Identifies guard ops (h.is, h.check) whose first argument is a runtime kind tag.
func xaAirOpTakesKind0P(op any) any {
	return (alEqual(op, "h.is") || alEqual(op, "h.check"))
}

// Tests whether a raw argument parses as an explicit (type ...) form or a bare AIR type name.
func xaAirTypeFormP(x any) any {
	return alOr(
		alAnd(
			pairp(x),
			func() any {
				return alAnd(xaAirProperListP(x), func() any { return alEqual(xaAirIdentStr(alHead(x)), "type") })
			},
		),
		func() any {
			return (!alTruthy(xaAirErrP(xaAirParseType(x))))
		},
	)
}

// Parses a leading type argument, accepting either bare type syntax or explicit (type ...).
func xaAirParseTypeArg0(a0 any) any {
	if (pairp(a0) && alTruthy(xaAirProperListP(a0)) && alEqual(xaAirIdentStr(alHead(a0)), "type")) {
		return xaAirParseSimpleOperand(a0)
	} else {
		tr := xaAirParseType(a0)
		if alTruthy(xaAirErrP(tr)) {
			return tr
		} else {
			return xaAirOk([]any{alSym("imm-type"), alTail(tr)})
		}
	}
}

// Parses a leading symbol argument, promoting bare symbols or strings to (imm-sym ...) immediates.
func xaAirParseSymArg0(a0 any) any {
	if (symbolp(a0) && (!(alEqual(a0, true)))) {
		s := alStr(a0)
		if (alLen(s) > 0) {
			return xaAirOk([]any{alSym("imm-sym"), s})
		} else {
			return xaAirErr("air-parse: empty symbol arg")
		}
	} else if stringp(a0) {
		if (alLen(a0) > 0) {
			return xaAirOk([]any{alSym("imm-sym"), a0})
		} else {
			return xaAirErr("air-parse: empty string arg")
		}
	} else {
		return xaAirParseOperand(a0)
	}
}

// Checks whether a string is a valid runtime guard kind (header kinds plus fix, nil, number, and list).
func xaAirGuardKindP(k any) any {
	return (stringp(k) &&
		(!(alEqual(k, "t"))) &&
		(alEqual(k, "fix") ||
			alEqual(k, "nil") ||
			alEqual(k, "number") ||
			alEqual(k, "list") ||
			(!(xaAirKindInfo(k) == nil))))
}

// Parses a leading kind argument for h.is/h.check, accepting bare names or (kind ...).
func xaAirParseKindArg0(a0 any) any {
	if (pairp(a0) && alTruthy(xaAirProperListP(a0)) && alEqual(xaAirIdentStr(alHead(a0)), "kind")) {
		return xaAirParseSimpleOperand(a0)
	} else {
		k := xaAirIdentStr(a0)
		if alTruthy(xaAirGuardKindP(k)) {
			return xaAirOk([]any{alSym("imm-kind"), k})
		} else {
			return xaAirErr(alCat("air-parse: unknown kind ", func() any { if stringp(k) { return k }; return "" }()))
		}
	}
}

// Parses the refinement fact argument of h.refine, accepting bare fact syntax or (fact ...).
func xaAirParseFactArg(a1 any) any {
	if (pairp(a1) && alTruthy(xaAirProperListP(a1)) && alEqual(xaAirIdentStr(alHead(a1)), "fact")) {
		return xaAirParseSimpleOperand(a1)
	} else {
		fr := xaAirParseFact(a1)
		if alTruthy(xaAirErrP(fr)) {
			return fr
		} else {
			return xaAirOk([]any{alSym("imm-fact"), alTail(fr)})
		}
	}
}

// Parses a switch or h.case arm key (integer, symbol, string, (i ...), or (sym ...)).
func xaAirParseSwKey(k any) any {
	if numberp(k) {
		return xaAirOk(k)
	} else if symbolp(k) {
		s := alStr(k)
		if (alLen(s) > 0) {
			return xaAirOk(s)
		} else {
			return xaAirErr("air-parse: empty switch key")
		}
	} else if stringp(k) {
		if (alLen(k) > 0) {
			return xaAirOk(k)
		} else {
			return xaAirErr("air-parse: empty switch key")
		}
	} else if (pairp(k) &&
		alTruthy(xaAirProperListP(k)) &&
		alEqual(xaAirIdentStr(alHead(k)), "sym") &&
		alEqual(xaListLen(k), 2)) {
		s := xaAirIdentStr(nth(1, k))
		if stringp(s) {
			return xaAirOk(s)
		} else {
			return xaAirErr("air-parse: invalid switch key")
		}
	} else if (pairp(k) &&
		alTruthy(xaAirProperListP(k)) &&
		alEqual(xaAirIdentStr(alHead(k)), "i") &&
		alEqual(xaListLen(k), 2) &&
		numberp(nth(1, k))) {
		return xaAirOk(nth(1, k))
	} else {
		return xaAirErr("air-parse: invalid switch key")
	}
}

// Parses a single (key target) branch arm into a (sw-arm key blk-ref) record.
func xaAirParseSwArm(arm any) any {
	if (!(pairp(arm) && alTruthy(xaAirProperListP(arm)) && alEqual(xaListLen(arm), 2))) {
		return xaAirErr("air-parse: malformed switch arm")
	} else {
		kr := xaAirParseSwKey(alHead(arm))
		if alTruthy(xaAirErrP(kr)) {
			return kr
		} else {
			br1 := xaAirParseBlkRef(nth(1, arm))
			if alTruthy(xaAirErrP(br1)) {
				return br1
			} else {
				return xaAirOk([]any{alSym("sw-arm"), alTail(kr), alTail(br1)})
			}
		}
	}
}

// Tail-recursively parses a list of switch arms into sw-arm records.
func xaAirParseSwArmsLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		ar := xaAirParseSwArm(alHead(xs))
		if alTruthy(xaAirErrP(ar)) {
			return ar
		} else {
			return xaAirParseSwArmsLoop(alTail(xs), alCons(alTail(ar), acc))
		}
	}
}

// Checks whether an element has the 2-item proper-list shape of a grouped switch arm.
func xaAirGroupedSwArmElemP(a any) any {
	return alAnd(
		pairp(a),
		func() any {
			return alAnd(xaAirProperListP(a), func() any { return alEqual(xaListLen(a), 2) })
		},
	)
}

// Verifies that every entry in a candidate grouped switch-arm list has valid 2-item arm shape.
func xaAirAllSwArmsP(xs any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaAirGroupedSwArmElemP(alHead(xs))) {
		return xaAirAllSwArmsP(alTail(xs))
	} else {
		return nil
	}
}

// Distinguishes grouped ((k blk) ...) switch syntax from flat arm lists or tagged (i/sym ...) operands.
func xaAirGroupedSwArmsP(r1 any) any {
	if (r1 == nil) {
		return true
	} else if (pairp(r1) && alTruthy(xaAirProperListP(r1)) && alTruthy(xaAirAllSwArmsP(r1))) {
		a0 := alHead(r1)
		hd := xaAirIdentStr(alHead(a0))
		return (((!(alEqual(hd, "i"))) && (!(alEqual(hd, "sym")))) || pairp(nth(1, a0)))
	} else {
		return nil
	}
}

// Recognizes a (default target) clause in switch and h.case forms.
func xaAirDefaultClauseP(x any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				xaAirProperListP(x),
				func() any {
					return (alEqual(xaListLen(x), 2) && alEqual(xaAirIdentStr(alHead(x)), "default"))
				},
			)
		},
	)
}

// Identifies S-expression heads that denote tagged AIR operands rather than h.case dispatch arms.
func xaAirOperandTagHdP(hd any) any {
	return (alEqual(hd, "i") ||
		alEqual(hd, "f") ||
		alEqual(hd, "sym") ||
		alEqual(hd, "str") ||
		alEqual(hd, "data") ||
		alEqual(hd, "type") ||
		alEqual(hd, "kind") ||
		alEqual(hd, "fact") ||
		alEqual(hd, "blk"))
}

// Parses flat h.case arguments, disambiguating (default ...), tagged operands, and (key target) arms.
func xaAirParseHcaseFlatLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		x := alHead(xs)
		if (pairp(x) && alTruthy(xaAirProperListP(x)) && alEqual(xaListLen(x), 2)) {
			hd := xaAirIdentStr(alHead(x))
			x1 := nth(1, x)
			if alEqual(hd, "default") {
				dr := xaAirParseBlkRef(x1)
				if alTruthy(xaAirErrP(dr)) {
					return dr
				} else {
					return xaAirParseHcaseFlatLoop(alTail(xs), alCons(alTail(dr), acc))
				}
			} else if (alTruthy(xaAirOperandTagHdP(hd)) && (!pairp(x1))) {
				or1 := xaAirParseOperand(x)
				if alTruthy(xaAirErrP(or1)) {
					return or1
				} else {
					return xaAirParseHcaseFlatLoop(alTail(xs), alCons(alTail(or1), acc))
				}
			} else {
				ar := xaAirParseSwArm(x)
				if alTruthy(xaAirErrP(ar)) {
					return ar
				} else {
					return xaAirParseHcaseFlatLoop(alTail(xs), alCons(alTail(ar), acc))
				}
			}
		} else {
			or1 := xaAirParseOperand(x)
			if alTruthy(xaAirErrP(or1)) {
				return or1
			} else {
				return xaAirParseHcaseFlatLoop(alTail(xs), alCons(alTail(or1), acc))
			}
		}
	}
}

// Parses h.case arms and optional default target in either grouped or flat textual syntax.
func xaAirParseHcaseTail(rest any) any {
	if (rest == nil) {
		return xaAirOk(nil)
	} else {
		r1 := alHead(rest)
		tail := alTail(rest)
		if (alTruthy(xaAirGroupedSwArmsP(r1)) &&
			((tail == nil) || alTruthy(xaAirDefaultClauseP(alHead(tail))))) {
			ar := xaAirParseSwArmsLoop(r1, nil)
			if alTruthy(xaAirErrP(ar)) {
				return ar
			} else if (tail == nil) {
				return xaAirOk(alTail(ar))
			} else {
				dr := xaAirParseBlkRef(nth(1, alHead(tail)))
				rr := xaAirParseOpListLoop(alTail(tail), nil)
				if alTruthy(xaAirErrP(dr)) {
					return dr
				} else if alTruthy(xaAirErrP(rr)) {
					return rr
				} else {
					return xaAirOk(xaAppendFast(alTail(ar), alCons(alTail(dr), alTail(rr))))
				}
			}
		} else {
			return xaAirParseHcaseFlatLoop(rest, nil)
		}
	}
}

// Parses a leading type argument followed by standard operands for typed memory and cast ops.
func xaAirParseTyped0AndRest(a0 any, rest any) any {
	r0 := xaAirParseTypeArg0(a0)
	if alTruthy(xaAirErrP(r0)) {
		return r0
	} else {
		rr := xaAirParseOpListLoop(rest, nil)
		if alTruthy(xaAirErrP(rr)) {
			return rr
		} else {
			return xaAirOk(alCons(alTail(r0), alTail(rr)))
		}
	}
}

// Parses a leading symbol argument followed by standard operands for calls, traps, and intrinsics.
func xaAirParseSym0AndRest(a0 any, rest any) any {
	r0 := xaAirParseSymArg0(a0)
	if alTruthy(xaAirErrP(r0)) {
		return r0
	} else {
		rr := xaAirParseOpListLoop(rest, nil)
		if alTruthy(xaAirErrP(rr)) {
			return rr
		} else {
			return xaAirOk(alCons(alTail(r0), alTail(rr)))
		}
	}
}

// Parses l.tc.load/l.tc.store arguments, handling the optional leading type before the TC slot name.
func xaAirParseTcArgs(op any, a0 any, rest any, n any) any {
	if ((alEqual(op, "l.tc.load") && (alEqual(n, 2) || alEqual(n, 3))) ||
		(alEqual(op, "l.tc.store") && (alEqual(n, 3) || alEqual(n, 4)))) {
		if alTruthy(xaAirTypeFormP(a0)) {
			r0 := xaAirParseTypeArg0(a0)
			r1 := xaAirParseSymArg0(alHead(rest))
			rr := xaAirParseOpListLoop(alTail(rest), nil)
			if alTruthy(xaAirErrP(r0)) {
				return r0
			} else if alTruthy(xaAirErrP(r1)) {
				return r1
			} else if alTruthy(xaAirErrP(rr)) {
				return rr
			} else {
				return xaAirOk(alCons(alTail(r0), alCons(alTail(r1), alTail(rr))))
			}
		} else {
			return xaAirParseSym0AndRest(a0, rest)
		}
	} else {
		return xaAirParseSym0AndRest(a0, rest)
	}
}

// Identifies conversion and broadcast ops that accept an optional leading target-type argument.
func xaAirParseOptWidthOpP(op any) any {
	return (alEqual(op, "l.zext") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.bitcast") ||
		(alEqual(op, "v.broadcast") || alEqual(op, "v.pack") || alEqual(op, "v.packh")) ||
		alEqual(op, "v.movemask") ||
		alEqual(op, "v.widen") ||
		alEqual(op, "v.extract"))
}

// Dispatches op-specific argument parsing so bare types, symbols, kinds, facts, and h.case arms normalize cleanly.
func xaAirParseOpArgs(op any, rawArgs any) any {
	if (rawArgs == nil) {
		return xaAirOk(nil)
	} else {
		a0 := alHead(rawArgs)
		rest := alTail(rawArgs)
		n := xaListLen(rawArgs)
		if alTruthy(xaAirOpTakesType0P(op)) {
			return xaAirParseTyped0AndRest(a0, rest)
		} else if (alEqual(op, "l.tc.load") || alEqual(op, "l.tc.store")) {
			return xaAirParseTcArgs(op, a0, rest, n)
		} else if (alEqual(op, "l.store.wb") && alEqual(n, 4) && alTruthy(xaAirTypeFormP(a0))) {
			return xaAirParseTyped0AndRest(a0, rest)
		} else if (alTruthy(xaAirParseOptWidthOpP(op)) && alEqual(n, 2) && alTruthy(xaAirTypeFormP(a0))) {
			return xaAirParseTyped0AndRest(a0, rest)
		} else if alTruthy(xaAirOpTakesSym0P(op)) {
			return xaAirParseSym0AndRest(a0, rest)
		} else if alTruthy(xaAirOpTakesKind0P(op)) {
			r0 := xaAirParseKindArg0(a0)
			if alTruthy(xaAirErrP(r0)) {
				return r0
			} else {
				rr := xaAirParseOpListLoop(rest, nil)
				if alTruthy(xaAirErrP(rr)) {
					return rr
				} else {
					return xaAirOk(alCons(alTail(r0), alTail(rr)))
				}
			}
		} else if (alEqual(op, "h.refine") && alEqual(n, 2)) {
			r0 := xaAirParseOperand(a0)
			if alTruthy(xaAirErrP(r0)) {
				return r0
			} else {
				r1 := xaAirParseFactArg(nth(1, rawArgs))
				if alTruthy(xaAirErrP(r1)) {
					return r1
				} else {
					return xaAirOk([]any{alTail(r0), alTail(r1)})
				}
			}
		} else if (alEqual(op, "h.catch.enter") && alEqual(n, 1)) {
			br1 := func() any { if (pairp(a0) && alTruthy(xaAirProperListP(a0)) && alEqual(xaAirIdentStr(alHead(a0)), "blk")) { return xaAirParseBlkRef(alTail(a0)) }; return xaAirParseBlkRef(a0) }()
			if alTruthy(xaAirErrP(br1)) {
				return br1
			} else {
				return xaAirOk([]any{alTail(br1)})
			}
		} else if (alEqual(op, "l.fcmp") &&
			alEqual(n, 3) &&
			(symbolp(a0) ||
				stringp(a0) ||
				(pairp(a0) && alTruthy(xaAirProperListP(a0)) && alEqual(xaAirIdentStr(alHead(a0)), "sym")))) {
			return xaAirParseSym0AndRest(a0, rest)
		} else if (alEqual(op, "v.reduce") &&
			(alEqual(n, 2) || alEqual(n, 3)) &&
			(symbolp(a0) ||
				stringp(a0) ||
				(pairp(a0) && alTruthy(xaAirProperListP(a0)) && alEqual(xaAirIdentStr(alHead(a0)), "sym")))) {
			return xaAirParseSym0AndRest(a0, rest)
		} else if (alEqual(op, "l.fence") && alEqual(n, 1) && symbolp(a0)) {
			s := xaAirIdentStr(a0)
			if (s == nil) {
				return xaAirErr("air-parse: empty fence ordering")
			} else {
				return xaAirOk([]any{[]any{alSym("imm-sym"), s}})
			}
		} else if alEqual(op, "h.struct.new") {
			k0 := xaAirIdentStr(a0)
			if (stringp(k0) && (!(xaAirKindInfo(k0) == nil))) {
				rr := xaAirParseOpListLoop(rest, nil)
				if alTruthy(xaAirErrP(rr)) {
					return rr
				} else {
					return xaAirOk(alCons([]any{alSym("imm-kind"), k0}, alTail(rr)))
				}
			} else {
				return xaAirParseOpListLoop(rawArgs, nil)
			}
		} else if (alEqual(op, "h.struct.get") && alEqual(n, 3)) {
			k0 := xaAirIdentStr(a0)
			if (stringp(k0) && (!(xaAirKindInfo(k0) == nil))) {
				rr := xaAirParseOpListLoop(rest, nil)
				if alTruthy(xaAirErrP(rr)) {
					return rr
				} else {
					return xaAirOk(alCons([]any{alSym("imm-kind"), k0}, alTail(rr)))
				}
			} else {
				return xaAirParseOpListLoop(rawArgs, nil)
			}
		} else if alEqual(op, "h.case") {
			r0 := xaAirParseOperand(a0)
			if alTruthy(xaAirErrP(r0)) {
				return r0
			} else {
				rr := xaAirParseHcaseTail(rest)
				if alTruthy(xaAirErrP(rr)) {
					return rr
				} else {
					return xaAirOk(alCons(alTail(r0), alTail(rr)))
				}
			}
		} else {
			return xaAirParseOpListLoop(rawArgs, nil)
		}
	}
}

// Parses a single SSA destination as either a bare name (defaulting to val) or (name type).
func xaAirParseDstSpec(spec any) any {
	if symbolp(spec) {
		nm := xaAirValIdentStr(spec)
		if (nm == nil) {
			return xaAirErr("air-parse: invalid dst name")
		} else {
			return xaAirOk([]any{nm, "val"})
		}
	} else if stringp(spec) {
		nm := xaAirValIdentStr(spec)
		if (nm == nil) {
			return xaAirErr("air-parse: invalid dst name")
		} else {
			return xaAirOk([]any{nm, "val"})
		}
	} else if (pairp(spec) && alTruthy(xaAirProperListP(spec)) && alEqual(xaListLen(spec), 2)) {
		nm := xaAirValIdentStr(alHead(spec))
		if (nm == nil) {
			return xaAirErr("air-parse: dst name must be non-empty symbol or string (not t)")
		} else {
			tr := xaAirParseType(nth(1, spec))
			if alTruthy(xaAirErrP(tr)) {
				return tr
			} else {
				return xaAirOk([]any{nm, alTail(tr)})
			}
		}
	} else {
		return xaAirErr("air-parse: malformed dst spec")
	}
}

// Tail-recursively parses a multi-destination list for instructions returning multiple SSA values.
func xaAirParseDstsLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		dr := xaAirParseDstSpec(alHead(xs))
		if alTruthy(xaAirErrP(dr)) {
			return dr
		} else {
			return xaAirParseDstsLoop(alTail(xs), alCons(alTail(dr), acc))
		}
	}
}

// Disambiguates a single typed destination (v i64) from a 2-element list of untyped destinations.
func xaAirSingleTypedDstP(dstForm any) any {
	if (pairp(dstForm) && alTruthy(xaAirProperListP(dstForm)) && alEqual(xaListLen(dstForm), 2)) {
		nm := alHead(dstForm)
		ty := nth(1, dstForm)
		return ((!(xaAirValIdentStr(nm) == nil)) && (!alTruthy(xaAirErrP(xaAirParseType(ty)))))
	} else {
		return nil
	}
}

// Parses the destination clause of (= dst ...) for bare, single-typed, or multi-value bindings.
func xaAirParseDsts(dstForm any) any {
	if (dstForm == nil) {
		return xaAirOk(nil)
	} else if symbolp(dstForm) {
		nm := xaAirValIdentStr(dstForm)
		if (nm == nil) {
			return xaAirErr("air-parse: invalid dst name")
		} else {
			return xaAirOk([]any{[]any{nm, "val"}})
		}
	} else if alTruthy(xaAirSingleTypedDstP(dstForm)) {
		tr := xaAirParseType(nth(1, dstForm))
		return xaAirOk([]any{[]any{xaAirValIdentStr(alHead(dstForm)), alTail(tr)}})
	} else if (pairp(dstForm) && alTruthy(xaAirProperListP(dstForm))) {
		return xaAirParseDstsLoop(dstForm, nil)
	} else {
		return xaAirErr("air-parse: malformed dst list")
	}
}

// Parses a single AIR instruction in either (= dst (op ...)) or void (op ...) form with trailing clauses.
func xaAirParseInst(form any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)))) {
		return xaAirErr("air-parse: malformed instruction")
	} else {
		hd := xaAirIdentStr(alHead(form))
		if alEqual(hd, "=") {
			if (xaListLen(form) < 3) {
				return xaAirErr("air-parse: (= dst (op ...)) requires dst and op form")
			} else {
				dr := xaAirParseDsts(nth(1, form))
				opform := nth(2, form)
				clauses := alTail(alTail(alTail(form)))
				if alTruthy(xaAirErrP(dr)) {
					return dr
				} else if (alTail(dr) == nil) {
					return xaAirErr("air-parse: = requires at least one destination")
				} else if (!(pairp(opform) && alTruthy(xaAirProperListP(opform)))) {
					return xaAirErr("air-parse: expected (op args...) in =")
				} else {
					op := xaAirIdentStr(alHead(opform))
					if (op == nil) {
						return xaAirErr("air-parse: op must be non-empty symbol or string")
					} else {
						ar := xaAirParseOpArgs(op, alTail(opform))
						cr := xaAirParseClausesLoop(clauses, nil, nil, nil)
						if alTruthy(xaAirErrP(ar)) {
							return ar
						} else if alTruthy(xaAirErrP(cr)) {
							return cr
						} else {
							cinfo := alTail(cr)
							return xaAirOk(xaAirMkInst(alTail(dr), op, alTail(ar), nth(0, cinfo), nth(1, cinfo), nth(2, cinfo)))
						}
					}
				}
			}
		} else {
			split := xaAirSplitTailClausesLoop(reverse(alTail(form)), nil)
			rawArgs := alHead(split)
			clauses := alTail(split)
			if (hd == nil) {
				return xaAirErr("air-parse: op must be non-empty symbol or string")
			} else {
				ar := xaAirParseOpArgs(hd, rawArgs)
				cr := xaAirParseClausesLoop(clauses, nil, nil, nil)
				if alTruthy(xaAirErrP(ar)) {
					return ar
				} else if alTruthy(xaAirErrP(cr)) {
					return cr
				} else {
					cinfo := alTail(cr)
					return xaAirOk(xaAirMkInst(nil, hd, alTail(ar), nth(0, cinfo), nth(1, cinfo), nth(2, cinfo)))
				}
			}
		}
	}
}

// Parses a jump terminator supporting both (jump (blk args...)) and shorthand (jump blk args...).
func xaAirParseJumpTerm(rawArgs any) any {
	if (rawArgs == nil) {
		return xaAirErr("air-parse: jump requires target block")
	} else if (alEqual(xaListLen(rawArgs), 1) && pairp(alHead(rawArgs))) {
		br1 := xaAirParseBlkRef(alHead(rawArgs))
		if alTruthy(xaAirErrP(br1)) {
			return br1
		} else {
			return xaAirOk([]any{alTail(br1)})
		}
	} else {
		bn := xaAirIdentStr(alHead(rawArgs))
		if (bn == nil) {
			return xaAirErr("air-parse: jump target must be block name")
		} else {
			ar := xaAirParseBlkRefArgs(alTail(rawArgs), nil)
			if alTruthy(xaAirErrP(ar)) {
				return ar
			} else {
				return xaAirOk([]any{[]any{alSym("blk-ref"), bn, alTail(ar)}})
			}
		}
	}
}

// Parses a conditional br terminator's condition operand and true/false block references.
func xaAirParseBrTerm(rawArgs any) any {
	if (!(alEqual(xaListLen(rawArgs), 3))) {
		return xaAirErr("air-parse: br requires cond and 2 branch targets")
	} else {
		cnd := xaAirParseOperand(nth(0, rawArgs))
		b1 := xaAirParseBlkRef(nth(1, rawArgs))
		b2 := xaAirParseBlkRef(nth(2, rawArgs))
		if alTruthy(xaAirErrP(cnd)) {
			return cnd
		} else if alTruthy(xaAirErrP(b1)) {
			return b1
		} else if alTruthy(xaAirErrP(b2)) {
			return b2
		} else {
			return xaAirOk([]any{alTail(cnd), alTail(b1), alTail(b2)})
		}
	}
}

// Splits flat switch arguments at the (default ...) clause into arms, default, and trailing clauses.
func xaAirSplitSwitchFlat(xs any, acc any) any {
	if (xs == nil) {
		return xaAirErr("air-parse: switch missing (default ...) clause")
	} else if alTruthy(xaAirDefaultClauseP(alHead(xs))) {
		return xaAirOk([]any{reverse(acc), alHead(xs), alTail(xs)})
	} else {
		return xaAirSplitSwitchFlat(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Parses a switch terminator in grouped or flat arm syntax along with its default target and clauses.
func xaAirParseSwitchTerm(rawArgs any) any {
	if (xaListLen(rawArgs) < 2) {
		return xaAirErr("air-parse: switch requires value, arms, and default")
	} else {
		vr := xaAirParseOperand(alHead(rawArgs))
		rest := alTail(rawArgs)
		if alTruthy(xaAirErrP(vr)) {
			return vr
		} else {
			r1 := alHead(rest)
			if (alTruthy(xaAirGroupedSwArmsP(r1)) &&
				(xaListLen(rest) >= 2) &&
				alTruthy(xaAirDefaultClauseP(nth(1, rest)))) {
				ar := xaAirParseSwArmsLoop(r1, nil)
				dr := xaAirParseBlkRef(nth(1, nth(1, rest)))
				cr := xaAirParseClausesLoop(alTail(alTail(rest)), nil, nil, nil)
				if alTruthy(xaAirErrP(ar)) {
					return ar
				} else if alTruthy(xaAirErrP(dr)) {
					return dr
				} else if alTruthy(xaAirErrP(cr)) {
					return cr
				} else {
					return xaAirOk([]any{alCons(alTail(vr), xaAppendFast(alTail(ar), []any{alTail(dr)})), alTail(cr)})
				}
			} else {
				sr := xaAirSplitSwitchFlat(rest, nil)
				if alTruthy(xaAirErrP(sr)) {
					return sr
				} else {
					sinfo := alTail(sr)
					ar := xaAirParseSwArmsLoop(nth(0, sinfo), nil)
					dr := xaAirParseBlkRef(nth(1, nth(1, sinfo)))
					cr := xaAirParseClausesLoop(nth(2, sinfo), nil, nil, nil)
					if alTruthy(xaAirErrP(ar)) {
						return ar
					} else if alTruthy(xaAirErrP(dr)) {
						return dr
					} else if alTruthy(xaAirErrP(cr)) {
						return cr
					} else {
						return xaAirOk([]any{alCons(alTail(vr), xaAppendFast(alTail(ar), []any{alTail(dr)})), alTail(cr)})
					}
				}
			}
		}
	}
}

// Validates that a parsed terminator carries no (facts ...) clause and constructs the air-term record.
func xaAirFinishTerm(op any, args any, ci any) any {
	if (!(nth(0, ci) == nil)) {
		return xaAirErr("air-parse: terminators cannot have (facts ...) clause")
	} else {
		return xaAirOk(xaAirMkTerm(op, args, nth(1, ci), nth(2, ci)))
	}
}

// Parses a basic block's final terminator form (br, switch, jump, ret, tailcall, trap, unreachable, h.catch-ret).
func xaAirParseTerm(form any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)))) {
		return xaAirErr("air-parse: malformed terminator")
	} else {
		op := xaAirIdentStr(alHead(form))
		if (op == nil) {
			return xaAirErr("air-parse: terminator op must be symbol or string")
		} else if alEqual(op, "=") {
			return xaAirErr("air-parse: block cannot end with = instruction")
		} else if alEqual(op, "br") {
			raw := alTail(form)
			if (xaListLen(raw) < 3) {
				return xaAirErr("air-parse: br requires cond and 2 targets")
			} else {
				fixed := []any{nth(0, raw), nth(1, raw), nth(2, raw)}
				clauses := alTail(alTail(alTail(raw)))
				brr := xaAirParseBrTerm(fixed)
				cr := xaAirParseClausesLoop(clauses, nil, nil, nil)
				if alTruthy(xaAirErrP(brr)) {
					return brr
				} else if alTruthy(xaAirErrP(cr)) {
					return cr
				} else {
					return xaAirFinishTerm(op, alTail(brr), alTail(cr))
				}
			}
		} else if alEqual(op, "switch") {
			swr := xaAirParseSwitchTerm(alTail(form))
			if alTruthy(xaAirErrP(swr)) {
				return swr
			} else {
				swi := alTail(swr)
				return xaAirFinishTerm(op, nth(0, swi), nth(1, swi))
			}
		} else if alEqual(op, "jump") {
			raw := alTail(form)
			if (raw == nil) {
				return xaAirErr("air-parse: jump requires target block")
			} else {
				split := xaAirSplitTailClausesLoop(reverse(alTail(raw)), nil)
				rawArgs := alCons(alHead(raw), alHead(split))
				clauses := alTail(split)
				ar := xaAirParseJumpTerm(rawArgs)
				cr := xaAirParseClausesLoop(clauses, nil, nil, nil)
				if alTruthy(xaAirErrP(ar)) {
					return ar
				} else if alTruthy(xaAirErrP(cr)) {
					return cr
				} else {
					return xaAirFinishTerm(op, alTail(ar), alTail(cr))
				}
			}
		} else {
			split := xaAirSplitTailClausesLoop(reverse(alTail(form)), nil)
			rawArgs := alHead(split)
			clauses := alTail(split)
			ar := xaAirParseOpArgs(op, rawArgs)
			cr := xaAirParseClausesLoop(clauses, nil, nil, nil)
			if alTruthy(xaAirErrP(ar)) {
				return ar
			} else if alTruthy(xaAirErrP(cr)) {
				return cr
			} else {
				return xaAirFinishTerm(op, alTail(ar), alTail(cr))
			}
		}
	}
}

// Tests whether an opcode mnemonic names a block terminator rather than an ordinary instruction.
func xaAirTermOpP(op any) any {
	info := xaAirOpInfoTerm(op)
	return (!(info == nil))
}

// Tail-recursively parses a list of non-empty symbol or string attribute tags.
func xaAirParseStrAttrsLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirOk(reverse(acc))
	} else {
		s := xaAirIdentStr(alHead(xs))
		if stringp(s) {
			return xaAirParseStrAttrsLoop(alTail(xs), alCons(s, acc))
		} else {
			return xaAirErr("air-parse: attr must be non-empty symbol or string")
		}
	}
}

// Parses a block's body forms into sequential instructions and requires the final form to be a terminator.
func xaAirParseBlkInstsLoop(xs any, acc any) any {
	if (xs == nil) {
		return xaAirErr("air-parse: block missing terminator")
	} else if (alTail(xs) == nil) {
		lastf := alHead(xs)
		if (!(pairp(lastf) && alTruthy(xaAirProperListP(lastf)))) {
			return xaAirErr("air-parse: malformed block terminator")
		} else {
			hd := xaAirIdentStr(alHead(lastf))
			if alEqual(hd, "=") {
				return xaAirErr("air-parse: block cannot end with = instruction")
			} else if (stringp(hd) && (!alTruthy(xaAirTermOpP(hd))) && (!(xaAirOpInfo(hd) == nil))) {
				return xaAirErr(alCat("air-parse: block missing terminator after ", hd))
			} else {
				tr := xaAirParseTerm(lastf)
				if alTruthy(xaAirErrP(tr)) {
					return tr
				} else {
					return xaAirOk(alCons(reverse(acc), alTail(tr)))
				}
			}
		}
	} else {
		ir := xaAirParseInst(alHead(xs))
		if alTruthy(xaAirErrP(ir)) {
			return ir
		} else {
			return xaAirParseBlkInstsLoop(alTail(xs), alCons(alTail(ir), acc))
		}
	}
}

// Parses a (block name (params...) [(attrs ...)] insts... term) form into an air-blk record.
func xaAirParseBlock(form any, blkId any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)) && (xaListLen(form) >= 4))) {
		return xaAirErr("air-parse: malformed block form")
	} else {
		hd := xaAirIdentStr(alHead(form))
		bname := xaAirIdentStr(nth(1, form))
		pforms := nth(2, form)
		rest := alTail(alTail(alTail(form)))
		if (!(alEqual(hd, "block"))) {
			return xaAirErr("air-parse: expected (block ...)")
		} else if (bname == nil) {
			return xaAirErr("air-parse: block name must be non-empty symbol or string")
		} else if (!alTruthy(xaAirProperListP(pforms))) {
			return xaAirErr("air-parse: block params must be a proper list")
		} else {
			pr := xaAirParseParamsLoop(pforms, nil)
			if alTruthy(xaAirErrP(pr)) {
				return pr
			} else {
				hasAttrs := alAnd(
					pairp(rest),
					func() any {
						return alAnd(
							pairp(alHead(rest)),
							func() any {
								return alAnd(
									xaAirProperListP(alHead(rest)),
									func() any {
										return alEqual(xaAirIdentStr(alHead(alHead(rest))), "attrs")
									},
								)
							},
						)
					},
				)
				ar := func() any { if alTruthy(hasAttrs) { return xaAirParseStrAttrsLoop(alTail(alHead(rest)), nil) }; return xaAirOk(nil) }()
				body := func() any { if alTruthy(hasAttrs) { return alTail(rest) }; return rest }()
				if alTruthy(xaAirErrP(ar)) {
					return ar
				} else {
					br1 := xaAirParseBlkInstsLoop(body, nil)
					if alTruthy(xaAirErrP(br1)) {
						return br1
					} else {
						ilist := alHead(alTail(br1))
						term := alTail(alTail(br1))
						return xaAirOk(xaAirMkBlk(blkId, bname, alTail(pr), xaAirListToVec(ilist), term, alTail(ar)))
					}
				}
			}
		}
	}
}

// Registers block parameter SSA bindings into the function value table, rejecting duplicate names.
func xaAirRegParamsValtbl(params any, blkId any, valtbl any, valordRev any, vid any) any {
	if (params == nil) {
		return xaAirOk([]any{valtbl, valordRev, vid})
	} else {
		p := alHead(params)
		pname := nth(0, p)
		pty := nth(1, p)
		pfacts := nth(2, p)
		if alTruthy(xaSbHasP(pname, valtbl)) {
			return xaAirErr(alCat("air-parse: duplicate SSA value ", pname))
		} else {
			return xaAirRegParamsValtbl(
				alTail(params),
				blkId,
				xaSbPut(pname, []any{vid, pty, pfacts, blkId, -1, "param"}, valtbl),
				alCons(pname, valordRev),
				alWrap((vid + 1)),
			)
		}
	}
}

// Registers an instruction's SSA destination bindings into the value table, rejecting duplicate names.
func xaAirRegDstsValtbl(dsts any, op any, facts any, blkId any, idx any, valtbl any, valordRev any, vid any) any {
	if (dsts == nil) {
		return xaAirOk([]any{valtbl, valordRev, vid})
	} else {
		d := alHead(dsts)
		dname := nth(0, d)
		dty := nth(1, d)
		if alTruthy(xaSbHasP(dname, valtbl)) {
			return xaAirErr(alCat("air-parse: duplicate SSA value ", dname))
		} else {
			return xaAirRegDstsValtbl(
				alTail(dsts),
				op,
				facts,
				blkId,
				idx,
				xaSbPut(dname, []any{vid, dty, facts, blkId, idx, op}, valtbl),
				alCons(dname, valordRev),
				alWrap((vid + 1)),
			)
		}
	}
}

// Walks all instructions in a block to populate the function's SSA value table and definition order.
func xaAirRegInstsValtbl(insts any, i any, n any, blkId any, valtbl any, valordRev any, vid any) any {
	if (i >= n) {
		return xaAirOk([]any{valtbl, valordRev, vid})
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		op := xaAirInstOp(ins)
		facts := xaAirInstFacts(ins)
		str := xaAirRegDstsValtbl(dsts, op, facts, blkId, i, valtbl, valordRev, vid)
		if alTruthy(xaAirErrP(str)) {
			return str
		} else {
			st := alTail(str)
			return xaAirRegInstsValtbl(insts, alWrap((i + 1)), n, blkId, nth(0, st), nth(1, st), nth(2, st))
		}
	}
}

// Parses all blocks in a function while building its value table, definition order, and block-name index.
func xaAirParseBlocksLoop(bforms any, blkId any, blkAcc any, valtbl any, valordRev any, vid any, blkidx any) any {
	if (bforms == nil) {
		return xaAirOk([]any{reverse(blkAcc), valtbl, reverse(valordRev), blkidx})
	} else {
		br1 := xaAirParseBlock(alHead(bforms), blkId)
		if alTruthy(xaAirErrP(br1)) {
			return br1
		} else {
			blk := alTail(br1)
			bname := xaAirBlkName(blk)
			nblkidx := func() any { if (!(alTruthy(xaSbHasP(bname, blkidx)))) { return xaSbPut(bname, blkId, blkidx) }; return blkidx }()
			stpr := xaAirRegParamsValtbl(xaAirBlkParams(blk), blkId, valtbl, valordRev, vid)
			if alTruthy(xaAirErrP(stpr)) {
				return stpr
			} else {
				stp := alTail(stpr)
				insts := xaAirBlkInsts(blk)
				stir := xaAirRegInstsValtbl(insts, 0, alLen(insts), blkId, nth(0, stp), nth(1, stp), nth(2, stp))
				if alTruthy(xaAirErrP(stir)) {
					return stir
				} else {
					sti := alTail(stir)
					return xaAirParseBlocksLoop(
						alTail(bforms),
						alWrap((blkId + 1)),
						alCons(blk, blkAcc),
						nth(0, sti),
						nth(1, sti),
						nth(2, sti),
						nblkidx,
					)
				}
			}
		}
	}
}

// Validates that an (entry ...) function attribute lists at least one valid exported alias.
func xaAirEntryAttrValidP(xs any) any {
	return alAnd(pairp(xs), func() any { return xaAirEntryAliasesOkP(xs) })
}

// Checks that every entry-point alias in an (entry ...) attribute is a non-empty string or non-t symbol.
func xaAirEntryAliasesOkP(xs any) any {
	if (xs == nil) {
		return true
	} else {
		a := alHead(xs)
		if ((stringp(a) && (alLen(a) > 0)) ||
			(symbolp(a) && (!(alEqual(a, true))) && (alLen(alStr(a)) > 0))) {
			return xaAirEntryAliasesOkP(alTail(xs))
		} else {
			return nil
		}
	}
}

// Parses a function's (attrs ...) clause, folding effects/caps bitmasks and preserving extra attributes.
func xaAirParseFnAttrsLoop(xs any, effs any, caps any, attrs any) any {
	if (xs == nil) {
		return xaAirOk([]any{effs, caps, reverse(attrs)})
	} else {
		x := alHead(xs)
		if alTruthy(xaAirReservedFnAttrP(x)) {
			return xaAirErr(
				xaCat3(
					"air-parse: reserved (",
					xaAirIdentStr(func() any { if pairp(x) { return alHead(x) }; return x }()),
					" ...) clause",
				),
			)
		} else if (pairp(x) && alTruthy(xaAirProperListP(x)) && alEqual(xaAirIdentStr(alHead(x)), "effects")) {
			er := xaAirParseEffsLoop(alTail(x), effs)
			if alTruthy(xaAirErrP(er)) {
				return er
			} else {
				return xaAirParseFnAttrsLoop(alTail(xs), alTail(er), caps, attrs)
			}
		} else if (pairp(x) && alTruthy(xaAirProperListP(x)) && alEqual(xaAirIdentStr(alHead(x)), "caps")) {
			cr := xaAirParseCapsLoop(alTail(x), caps)
			if alTruthy(xaAirErrP(cr)) {
				return cr
			} else {
				return xaAirParseFnAttrsLoop(alTail(xs), effs, alTail(cr), attrs)
			}
		} else if (pairp(x) && alTruthy(xaAirProperListP(x)) && alEqual(xaAirIdentStr(alHead(x)), "entry")) {
			if alTruthy(xaAirEntryAttrValidP(alTail(x))) {
				return xaAirParseFnAttrsLoop(alTail(xs), effs, caps, alCons(alCons(alSym("entry"), alTail(x)), attrs))
			} else {
				return xaAirErr("air-parse: (entry ...) requires non-empty string or symbol aliases")
			}
		} else if (symbolp(x) || stringp(x)) {
			s := xaAirIdentStr(x)
			if stringp(s) {
				return xaAirParseFnAttrsLoop(alTail(xs), effs, caps, alCons(s, attrs))
			} else {
				return xaAirErr("air-parse: empty function attr")
			}
		} else if (pairp(x) && alTruthy(xaAirProperListP(x))) {
			return xaAirParseFnAttrsLoop(alTail(xs), effs, caps, alCons(x, attrs))
		} else {
			return xaAirErr("air-parse: invalid function attr")
		}
	}
}

// Parses a (func name (params) [-> (rets)] [(attrs ...)] blocks...) form into an air-fn record.
func xaAirParseFunc(form any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)) && (xaListLen(form) >= 4))) {
		return xaAirErr("air-parse: malformed func form")
	} else {
		hd := xaAirIdentStr(alHead(form))
		fname := xaAirIdentStr(nth(1, form))
		pforms := nth(2, form)
		afterP := alTail(alTail(alTail(form)))
		if (!(alEqual(hd, "func"))) {
			return xaAirErr("air-parse: expected (func ...)")
		} else if (fname == nil) {
			return xaAirErr("air-parse: func name must be non-empty symbol or string")
		} else if (!alTruthy(xaAirProperListP(pforms))) {
			return xaAirErr("air-parse: func params must be a proper list")
		} else {
			pr := xaAirParseParamsLoop(pforms, nil)
			if alTruthy(xaAirErrP(pr)) {
				return pr
			} else {
				dpr := xaAirCheckDupParamsLoop(alTail(pr), nil)
				if alTruthy(xaAirErrP(dpr)) {
					return dpr
				} else {
					hasArrow := (pairp(afterP) && alEqual(xaAirIdentStr(alHead(afterP)), "->"))
					rr := func() any { if alTruthy(hasArrow) { return func() any { if (pairp(alTail(afterP)) && alTruthy(xaAirProperListP(nth(1, afterP)))) { return xaAirParseRetsLoop(nth(1, afterP), nil) }; return xaAirErr("air-parse: -> must be followed by proper return type list") }() }; return xaAirOk(nil) }()
					body0 := func() any { if alTruthy(hasArrow) { return alTail(alTail(afterP)) }; return afterP }()
					if alTruthy(xaAirErrP(rr)) {
						return rr
					} else {
						hasAttrs := alAnd(
							pairp(body0),
							func() any {
								return alAnd(
									pairp(alHead(body0)),
									func() any {
										return alAnd(
											xaAirProperListP(alHead(body0)),
											func() any {
												return alEqual(xaAirIdentStr(alHead(alHead(body0))), "attrs")
											},
										)
									},
								)
							},
						)
						ar := func() any { if alTruthy(hasAttrs) { return xaAirParseFnAttrsLoop(alTail(alHead(body0)), 0, 0, nil) }; return xaAirOk([]any{0, 0, nil}) }()
						bforms := func() any { if alTruthy(hasAttrs) { return alTail(body0) }; return body0 }()
						if alTruthy(xaAirErrP(ar)) {
							return ar
						} else if (bforms == nil) {
							return xaAirErr("air-parse: func requires at least one block")
						} else {
							br1 := xaAirParseBlocksLoop(bforms, 0, nil, nil, nil, 0, nil)
							if alTruthy(xaAirErrP(br1)) {
								return br1
							} else {
								ai := alTail(ar)
								bi := alTail(br1)
								return xaAirOk(
									xaAirMkFn(
										fname,
										alTail(pr),
										alTail(rr),
										nth(0, ai),
										nth(1, ai),
										xaAirListToVec(nth(0, bi)),
										nth(1, bi),
										nth(2, bi),
										nth(3, bi),
										nth(2, ai),
									),
								)
							}
						}
					}
				}
			}
		}
	}
}

// Tests whether a value is a non-float integer in the unsigned byte range 0..255.
func xaAirVByteIntP(x any) any {
	return (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= 255))
}

// Validates that a proper list contains only unsigned byte integers (0..255) for static data payloads.
func xaAirVByteListOkP(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if alTruthy(xaAirVByteIntP(alHead(xs))) {
			return xaAirVByteListOkP(alTail(xs))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Tail-recursively verifies that every element of a vector is an unsigned byte (0..255).
func xaAirVByteVecOkLoop(v any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirVByteIntP(alVecRef(v, i))) {
		return xaAirVByteVecOkLoop(v, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Tests whether a value is a vector of valid unsigned bytes (0..255).
func xaAirVByteVecOkP(v any) any {
	return alAnd(vecp(v), func() any { return xaAirVByteVecOkLoop(v, 0, alLen(v)) })
}

// Validates static (data ...) payload shapes for bytes (string/byte-list/byte-vec) and raw (plus integers).
func xaAirVDataPayloadOkP(kind any, payload any) any {
	if alEqual(kind, "bytes") {
		return alOr(
			stringp(payload),
			func() any {
				return alOr(xaAirVByteListOkP(payload), func() any { return xaAirVByteVecOkP(payload) })
			},
		)
	} else if alEqual(kind, "raw") {
		return alOr(
			(numberp(payload) && (!f64p(payload))),
			func() any {
				return alOr(
					stringp(payload),
					func() any {
						return alOr(xaAirVByteListOkP(payload), func() any { return xaAirVByteVecOkP(payload) })
					},
				)
			},
		)
	} else {
		return true
	}
}

// Checks whether a static data kind is a known heap header kind, bytes, or raw.
func xaAirDataKindValidP(k any) any {
	return ((!(xaAirKindInfo(k) == nil)) || alEqual(k, "bytes") || alEqual(k, "raw"))
}

// Parses a module-level (data label kind payload) declaration after validating its kind and payload.
func xaAirParseData(form any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)) && alEqual(xaListLen(form), 4))) {
		return xaAirErr("air-parse: (data LABEL KIND PAYLOAD) expects 3 arguments")
	} else {
		lbl := xaAirIdentStr(nth(1, form))
		kind := xaAirIdentStr(nth(2, form))
		payload := nth(3, form)
		if ((!stringp(lbl)) || (!stringp(kind))) {
			return xaAirErr("air-parse: data label and kind must be non-empty symbols or strings")
		} else if (!alTruthy(xaAirDataKindValidP(kind))) {
			return xaAirErr(alCat("air-parse: invalid data kind ", kind))
		} else if (!(alTruthy(xaAirVDataPayloadOkP(kind, payload)))) {
			return xaAirErr(xaCat4("air-parse: invalid ", kind, " data payload on ", lbl))
		} else {
			return xaAirOk([]any{lbl, kind, payload})
		}
	}
}

// Partitions top-level module body forms into (attrs ...), (data ...), and (func ...) lists.
func xaAirParseModItems(items any, dataAcc any, fnAcc any, attrAcc any) any {
	if (items == nil) {
		return xaAirOk([]any{reverse(dataAcc), reverse(fnAcc), reverse(attrAcc)})
	} else {
		it := alHead(items)
		if (!(pairp(it) && alTruthy(xaAirProperListP(it)))) {
			return xaAirErr("air-parse: malformed module item")
		} else {
			hd := xaAirIdentStr(alHead(it))
			if alEqual(hd, "attrs") {
				ar := xaAirParseStrAttrsLoop(alTail(it), nil)
				if alTruthy(xaAirErrP(ar)) {
					return ar
				} else {
					return xaAirParseModItems(alTail(items), dataAcc, fnAcc, xaRevPrepend(alTail(ar), attrAcc))
				}
			} else if alEqual(hd, "data") {
				dr := xaAirParseData(it)
				if alTruthy(xaAirErrP(dr)) {
					return dr
				} else {
					return xaAirParseModItems(alTail(items), alCons(alTail(dr), dataAcc), fnAcc, attrAcc)
				}
			} else if alEqual(hd, "func") {
				fr := xaAirParseFunc(it)
				if alTruthy(xaAirErrP(fr)) {
					return fr
				} else {
					return xaAirParseModItems(alTail(items), dataAcc, alCons(alTail(fr), fnAcc), attrAcc)
				}
			} else {
				return xaAirErr(alCat("air-parse: unknown module item ", func() any { if stringp(hd) { return hd }; return "" }()))
			}
		}
	}
}

// Parses an (air-module name ...) S-expression into a complete air-mod record.
func xaAirParseMod(form any) any {
	if (!(pairp(form) && alTruthy(xaAirProperListP(form)) && (xaListLen(form) >= 2))) {
		return xaAirErr("air-parse: expected (air-module NAME ...)")
	} else {
		hd := xaAirIdentStr(alHead(form))
		mname := xaAirIdentStr(nth(1, form))
		if (!(alEqual(hd, "air-module"))) {
			return xaAirErr("air-parse: expected air-module")
		} else if (mname == nil) {
			return xaAirErr("air-parse: module name must be non-empty symbol or string")
		} else {
			ir := xaAirParseModItems(alTail(alTail(form)), nil, nil, nil)
			if alTruthy(xaAirErrP(ir)) {
				return ir
			} else {
				info := alTail(ir)
				return xaAirOk(xaAirMkMod(mname, nth(0, info), nth(1, info), nth(2, info)))
			}
		}
	}
}

// Reads textual AIR source via xa-std-parse-lisp and parses its single top-level air-module.
func xaAirParseStr(src any) any {
	if (!stringp(src)) {
		return xaAirErr("air-parse: expected string source")
	} else {
		forms := xaStdParseLisp(src)
		if (forms == nil) {
			return xaAirErr("air-parse: empty input")
		} else if (!alTruthy(xaAirProperListP(forms))) {
			return xaAirErr("air-parse: malformed top-level forms")
		} else if pairp(alTail(forms)) {
			return xaAirErr("air-parse: expected single air-module form")
		} else {
			return xaAirParseMod(alHead(forms))
		}
	}
}

// Renders a normalized scalar or SIMD vector AIR type to its canonical S-expression string.
func xaAirFmtType(ty any) string {
	if stringp(ty) {
		return xaAirSymRepr(ty)
	} else if (pairp(ty) && alEqual(alHead(ty), alSym("vec"))) {
		return xaCat5("(v ", xaAirSymRepr(nth(1, ty)), " ", alStr(nth(2, ty)), ")")
	} else {
		return "val"
	}
}

// Renders an atomic or structured AIR refinement fact (kind, tag, range, len-of, len-is, len-class) to canonical text.
func xaAirFmtFact(f any) string {
	if stringp(f) {
		return xaAirSymRepr(f)
	} else if pairp(f) {
		hd := alHead(f)
		if alEqual(hd, "kind") {
			return alCat("(kind ", alCat(xaAirSymRepr(nth(1, f)), ")"))
		} else if alEqual(hd, "tag") {
			return alCat("(tag ", alCat(alStr(nth(1, f)), ")"))
		} else if alEqual(hd, "range") {
			return xaCat5("(range ", alStr(nth(1, f)), " ", alStr(nth(2, f)), ")")
		} else if alEqual(hd, "len-of") {
			return alCat("(len-of ", alCat(xaAirSymRepr(nth(1, f)), ")"))
		} else if alEqual(hd, "len-is") {
			return alCat("(len-is ", alCat(alStr(nth(1, f)), ")"))
		} else if alEqual(hd, "len-class") {
			return alCat("(len-class ", alCat(xaAirSymRepr(nth(1, f)), ")"))
		} else if (alEqual(hd, "len-lin") || alEqual(hd, "shape") || alEqual(hd, "cert")) {
			return xaAirWproofFmtFact(f)
		} else {
			return xaStdFormatSexp(f)
		}
	} else {
		return xaStdFormatSexp(f)
	}
}

// Tail-recursively formats a list of refinement facts into printable strings.
func xaAirFmtFactsLoop(fs []any, acc XaAirStrList) XaAirStrList {
	return xaAirMapListLoop(xaAirFmtFact, fs, acc)
}

// Formats a function or block parameter as (name type) or (name type (facts...)).
func xaAirFmtParam(p []any) string {
	nm := xaAirSymRepr(nth(0, p))
	ty := xaAirFmtType(nth(1, p))
	fs := nth(2, p)
	if (fs == nil) {
		return xaCat5("(", nm, " ", ty, ")")
	} else {
		return xaCat5("(", nm, " ", ty, xaCat3(" (", xaAirJoinSp(xaAirFmtFactsLoop(fs, nil)), "))"))
	}
}

// Formats a parameter list as a parenthesized, space-separated sequence.
func xaAirFmtParamsLoop(ps []any, acc XaAirStrList) string {
	if (ps == nil) {
		return xaCat3("(", xaAirJoinSp(reverse(acc)), ")")
	} else {
		return xaAirFmtParamsLoop(alTail(ps), alCons(xaAirFmtParam(alHead(ps)), acc))
	}
}

// Formats a function's return type list as a parenthesized, space-separated sequence.
func xaAirFmtRetsLoop(rs []any, acc XaAirStrList) string {
	if (rs == nil) {
		return xaCat3("(", xaAirJoinSp(reverse(acc)), ")")
	} else {
		return xaAirFmtRetsLoop(alTail(rs), alCons(xaAirFmtType(alHead(rs)), acc))
	}
}

// Renders a float immediate as (f literal) for hex/numeric literals or (f "str") for special values.
func xaAirFmtImmF(s string) string {
	if (alTruthy(xaAirHexImmP(s)) || alTruthy(xaStdFlLitP(s))) {
		return xaCat3("(f ", s, ")")
	} else {
		return xaCat3("(f ", xaStdEscapeStr(s), ")")
	}
}

// Renders a non-block-ref AIR operand (SSA var or tagged immediate) into canonical syntax.
func xaAirFmtSimpleOperand(opnd any) string {
	if (!pairp(opnd)) {
		return xaStdFormatSexp(opnd)
	} else {
		tag := alHead(opnd)
		if alEqual(tag, alSym("var")) {
			return xaAirSymRepr(nth(1, opnd))
		} else if alEqual(tag, alSym("imm-i")) {
			return xaCat3("(i ", alStr(nth(1, opnd)), ")")
		} else if alEqual(tag, alSym("imm-f")) {
			return xaAirFmtImmF(nth(1, opnd))
		} else if alEqual(tag, alSym("imm-nil")) {
			return "nil"
		} else if alEqual(tag, alSym("imm-t")) {
			return "t"
		} else if alEqual(tag, alSym("imm-sym")) {
			return xaCat3("(sym ", xaAirSymRepr(nth(1, opnd)), ")")
		} else if alEqual(tag, alSym("imm-str")) {
			return xaCat3("(str ", xaStdEscapeStr(nth(1, opnd)), ")")
		} else if alEqual(tag, alSym("imm-data")) {
			return xaCat3("(data ", xaAirSymRepr(nth(1, opnd)), ")")
		} else if alEqual(tag, alSym("imm-type")) {
			return xaCat3("(type ", xaAirFmtType(nth(1, opnd)), ")")
		} else if alEqual(tag, alSym("imm-kind")) {
			return xaCat3("(kind ", xaAirSymRepr(nth(1, opnd)), ")")
		} else if alEqual(tag, alSym("imm-fact")) {
			return xaCat3("(fact ", xaAirFmtFact(nth(1, opnd)), ")")
		} else if alEqual(tag, alSym("blk-ref")) {
			panic("air-print: nested blk-ref not allowed in block-ref args")
		} else {
			return xaStdFormatSexp(opnd)
		}
	}
}

// Tail-recursively formats a list of simple operands into canonical text fragments.
func xaAirFmtSimpleOpListLoop(xs []any, acc XaAirStrList) XaAirStrList {
	return xaAirMapListLoop(xaAirFmtSimpleOperand, xs, acc)
}

// Renders a block reference as a parenthesized (label args...) form (used in switch and h.case arms).
func xaAirFmtBlkRefList(br1 []any) string {
	bn := xaAirSymRepr(nth(1, br1))
	args := nth(2, br1)
	if (args == nil) {
		return xaCat3("(", bn, ")")
	} else {
		return xaCat4("(", bn, " ", alCat(xaAirJoinSp(xaAirFmtSimpleOpListLoop(args, nil)), ")"))
	}
}

// Renders a br target as bare label when nullary or (label args...) when passing block arguments.
func xaAirFmtBlkRefBr(br1 []any) string {
	bn := xaAirSymRepr(nth(1, br1))
	args := nth(2, br1)
	if (args == nil) {
		return bn
	} else {
		return xaCat4("(", bn, " ", alCat(xaAirJoinSp(xaAirFmtSimpleOpListLoop(args, nil)), ")"))
	}
}

// Renders a switch arm key as a decimal integer or canonical AIR symbol.
func xaAirFmtSwKey(k any) string {
	if numberp(k) {
		return alStr(k)
	} else {
		return xaAirSymRepr(k)
	}
}

// Renders a (sw-arm key blk-ref) entry as (key (label args...)).
func xaAirFmtSwArm(arm []any) string {
	k := xaAirFmtSwKey(nth(1, arm))
	br1 := xaAirFmtBlkRefList(nth(2, arm))
	return xaCat5("(", k, " ", br1, ")")
}

// Renders any instruction operand, including (blk label args...) references and sw-arm entries.
func xaAirFmtOperand(opnd any) string {
	if (!pairp(opnd)) {
		return xaStdFormatSexp(opnd)
	} else {
		tag := alHead(opnd)
		if alEqual(tag, alSym("blk-ref")) {
			bn := xaAirSymRepr(nth(1, opnd))
			args := nth(2, opnd)
			if (args == nil) {
				return xaCat3("(blk ", bn, ")")
			} else {
				return xaCat3("(blk ", bn, alCat(" ", alCat(xaAirJoinSp(xaAirFmtSimpleOpListLoop(args, nil)), ")")))
			}
		} else if alEqual(tag, alSym("sw-arm")) {
			return xaAirFmtSwArm(opnd)
		} else {
			return xaAirFmtSimpleOperand(opnd)
		}
	}
}

// Tail-recursively formats a list of general AIR operands into canonical strings.
func xaAirFmtOpListLoop(xs []any, acc XaAirStrList) XaAirStrList {
	return xaAirMapListLoop(xaAirFmtOperand, xs, acc)
}

// Renders an attribute entry as its dedicated clause (ord/reuse/cap/eff) or generic (attr k v).
func xaAirFmtAttr(kv any) any {
	if (!(pairp(kv) && pairp(alTail(kv)))) {
		return xaCat3("(attr unknown ", xaStdFormatSexp(kv), ")")
	} else {
		k := nth(0, kv)
		v := nth(1, kv)
		if alEqual(k, "ord") {
			return xaCat3(
				"(ord ",
				func() any { if stringp(v) { return xaAirSymRepr(v) }; return xaStdFormatSexp(v) }(),
				")",
			)
		} else if alEqual(k, "reuse") {
			if (v == nil) {
				return "(reuse nil)"
			} else {
				return "(reuse t)"
			}
		} else if alEqual(k, "wproof") {
			return xaAirWproofFmtClause(v)
		} else if alEqual(k, "cap") {
			return xaCat3(
				"(cap ",
				func() any { if stringp(v) { return xaAirSymRepr(v) }; return xaStdFormatSexp(v) }(),
				")",
			)
		} else if alEqual(k, "eff") {
			if numberp(v) {
				names := xaAirEffNames(v)
				if (names == nil) {
					return "(eff 0)"
				} else {
					return xaCat3("(eff ", xaAirJoinSp(names), ")")
				}
			} else {
				return xaCat3(
					"(eff ",
					func() any { if stringp(v) { return xaAirSymRepr(v) }; return xaStdFormatSexp(v) }(),
					")",
				)
			}
		} else {
			return xaCat5(
				"(attr ",
				func() any { if stringp(k) { return xaAirSymRepr(k) }; return xaStdFormatSexp(k) }(),
				" ",
				xaStdFormatSexp(v),
				")",
			)
		}
	}
}

// Tail-recursively formats an instruction or terminator attribute list into trailing clause strings.
func xaAirFmtAttrsClauses(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else {
		return xaAirFmtAttrsClauses(alTail(attrs), alCons(xaAirFmtAttr(alHead(attrs)), acc))
	}
}

// Extracts the integer source position from a plain fixnum or an inlined `#(inl pos chain)` tag.
func xaAirFmtSrcPos(src any) any {
	if numberp(src) {
		return src
	} else if (vecp(src) && (alLen(src) >= 2) && alEq(alVecRef(src, 0), alSym("inl"))) {
		return alVecRef(src, 1)
	} else {
		return nil
	}
}

// Assembles trailing (facts ...), (src ...), and attribute clauses for canonical printing.
func xaAirFmtTailClauses(facts any, src any, attrs any) any {
	c1 := func() any { if (facts == nil) { return nil }; return []any{xaCat3("(facts ", xaAirJoinSp(xaAirFmtFactsLoop(facts, nil)), ")")} }()
	spos := xaAirFmtSrcPos(src)
	c2 := func() any { if (spos == nil) { return c1 }; return xaAppendFast(c1, []any{xaCat3("(src ", alStr(spos), ")")}) }()
	c3 := func() any { if (attrs == nil) { return c2 }; return xaAppendFast(c2, xaAirFmtAttrsClauses(attrs, nil)) }()
	return c3
}

// Formats a single SSA destination binding as (name type).
func xaAirFmtDst(d any) any {
	return xaCat5("(", xaAirSymRepr(nth(0, d)), " ", xaAirFmtType(nth(1, d)), ")")
}

// Formats a multi-value SSA destination list as ((v1 t1) (v2 t2) ...).
func xaAirFmtDstsLoop(ds any, acc any) any {
	if (ds == nil) {
		return xaCat3("(", xaAirJoinSp(reverse(acc)), ")")
	} else {
		return xaAirFmtDstsLoop(alTail(ds), alCons(xaAirFmtDst(alHead(ds)), acc))
	}
}

// Formats an instruction's destination list, omitting outer parens for single-result bindings.
func xaAirFmtDsts(ds any) any {
	if (alTail(ds) == nil) {
		return xaAirFmtDst(alHead(ds))
	} else {
		return xaAirFmtDstsLoop(ds, nil)
	}
}

// Separates h.case arguments into formatted arms, the optional default block ref, and trailing operands.
func xaAirSplitHcaseArgs(xs any, armsAcc any, defBlk any, extraAcc any) any {
	if (xs == nil) {
		return []any{reverse(armsAcc), defBlk, reverse(extraAcc)}
	} else {
		x := alHead(xs)
		if (pairp(x) && alEqual(alHead(x), alSym("sw-arm")) && (defBlk == nil) && (extraAcc == nil)) {
			return xaAirSplitHcaseArgs(alTail(xs), alCons(xaAirFmtSwArm(x), armsAcc), defBlk, extraAcc)
		} else if (pairp(x) && alEqual(alHead(x), alSym("blk-ref")) && (defBlk == nil) && (extraAcc == nil)) {
			return xaAirSplitHcaseArgs(alTail(xs), armsAcc, x, extraAcc)
		} else {
			return xaAirSplitHcaseArgs(alTail(xs), armsAcc, defBlk, alCons(xaAirFmtOperand(x), extraAcc))
		}
	}
}

// Formats h.case into its canonical grouped-arms and (default ...) token sequence.
func xaAirFmtHcaseParts(args any) any {
	if (args == nil) {
		return []any{"h.case"}
	} else {
		vstr := xaAirFmtOperand(alHead(args))
		hc := xaAirSplitHcaseArgs(alTail(args), nil, nil, nil)
		arms := nth(0, hc)
		defBlk := nth(1, hc)
		extras := nth(2, hc)
		armsStr := xaCat3("(", xaAirJoinSp(arms), ")")
		p1 := []any{"h.case", vstr, armsStr}
		p2 := func() any { if (defBlk == nil) { return p1 }; return xaAppendFast(p1, []any{xaCat3("(default ", xaAirFmtBlkRefList(defBlk), ")")}) }()
		return xaAppendFast(p2, extras)
	}
}

// Renders the (op args...) RHS expression of an assignment instruction, special-casing h.case.
func xaAirFmtCallStr(op any, args any) any {
	if alEqual(op, "h.case") {
		return xaCat3("(", xaAirJoinSp(xaAirFmtHcaseParts(args)), ")")
	} else {
		sop := xaAirSymRepr(op)
		if (args == nil) {
			return xaCat3("(", sop, ")")
		} else {
			return xaCat5("(", sop, " ", xaAirJoinSp(xaAirFmtOpListLoop(args, nil)), ")")
		}
	}
}

// Renders a single AIR instruction line (assignment or void form) with 6-space indentation and clauses.
func xaAirFmtInst(ins any) any {
	dsts := xaAirInstDsts(ins)
	op := xaAirInstOp(ins)
	args := xaAirInstArgs(ins)
	facts := xaAirInstFacts(ins)
	src := xaAirInstSrc(ins)
	attrs := xaAirInstAttrs(ins)
	clauses := xaAirFmtTailClauses(facts, src, attrs)
	if (dsts == nil) {
		baseParts := func() any { if alEqual(op, "h.case") { return xaAirFmtHcaseParts(args) }; return alCons(xaAirSymRepr(op), xaAirFmtOpListLoop(args, nil)) }()
		parts := xaAppendFast(baseParts, clauses)
		return xaCat3("      (", xaAirJoinSp(parts), ")")
	} else {
		dstr := xaAirFmtDsts(dsts)
		cstr := xaAirFmtCallStr(op, args)
		if (clauses == nil) {
			return xaCat5("      (= ", dstr, " ", cstr, ")")
		} else {
			return xaCat5("      (= ", dstr, alCat(" ", cstr), alCat(" ", xaAirJoinSp(clauses)), ")")
		}
	}
}

// Splits a switch terminator's argument tail into formatted arms and the final default block ref.
func xaAirFmtSwitchArms(xs any, armsAcc any) any {
	if (xs == nil) {
		return alCons(reverse(armsAcc), nil)
	} else if (alTail(xs) == nil) {
		return alCons(reverse(armsAcc), alHead(xs))
	} else {
		return xaAirFmtSwitchArms(alTail(xs), alCons(xaAirFmtSwArm(alHead(xs)), armsAcc))
	}
}

// Renders a block's terminator line with canonical syntax for jump, br, switch, and general terminators.
func xaAirFmtTerm(tm any) any {
	op := xaAirTermOp(tm)
	args := xaAirTermArgs(tm)
	src := xaAirTermSrc(tm)
	attrs := xaAirTermAttrs(tm)
	clauses := xaAirFmtTailClauses(nil, src, attrs)
	core := func() any {
		if (alEqual(op, "jump") &&
			pairp(args) &&
			pairp(alHead(args)) &&
			alEqual(alHead(alHead(args)), alSym("blk-ref"))) {
			br1 := alHead(args)
			bn := xaAirSymRepr(nth(1, br1))
			bargs := nth(2, br1)
			return alCons("jump", alCons(bn, xaAirFmtSimpleOpListLoop(bargs, nil)))
		} else if (alEqual(op, "br") && alEqual(xaListLen(args), 3)) {
			return []any{
				"br",
				xaAirFmtOperand(nth(0, args)),
				xaAirFmtBlkRefBr(nth(1, args)),
				xaAirFmtBlkRefBr(nth(2, args)),
			}
		} else if (alEqual(op, "switch") && (xaListLen(args) >= 2)) {
			vstr := xaAirFmtOperand(alHead(args))
			sa := xaAirFmtSwitchArms(alTail(args), nil)
			armsStr := xaCat3("(", xaAirJoinSp(alHead(sa)), ")")
			defStr := xaCat3("(default ", xaAirFmtBlkRefList(alTail(sa)), ")")
			return []any{"switch", vstr, armsStr, defStr}
		} else {
			return alCons(xaAirSymRepr(op), xaAirFmtOpListLoop(args, nil))
		}
	}()
	return xaCat3("      (", xaAirJoinSp(xaAppendFast(core, clauses)), ")")
}

// Tail-recursively formats a list of attribute symbol names using canonical escaping.
func xaAirFmtSymList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirFmtSymList(alTail(xs), alCons(xaAirSymRepr(alHead(xs)), acc))
	}
}

// Appends all formatted instructions of a basic block onto a reversed string accumulator.
func xaAirFmtBlkInsts(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirFmtBlkInsts(
			insts,
			alWrap((i + 1)),
			n,
			alCons("\n", alCons(xaAirFmtInst(alVecRef(insts, i)), acc)),
		)
	}
}

// Appends a formatted (block ...) form (header, attrs, instructions, terminator) onto a reversed accumulator.
func xaAirFmtBlock(blk any, acc any) any {
	bname := xaAirSymRepr(xaAirBlkName(blk))
	pstr := xaAirFmtParamsLoop(xaAirBlkParams(blk), nil)
	attrs := xaAirBlkAttrs(blk)
	insts := xaAirBlkInsts(blk)
	term := xaAirBlkTerm(blk)
	acc1 := alCons("\n", alCons(xaCat4("    (block ", bname, " ", pstr), acc))
	acc2 := func() any { if (attrs == nil) { return acc1 }; return alCons("\n", alCons(xaCat3("      (attrs ", xaAirJoinSp(xaAirFmtSymList(attrs, nil)), ")"), acc1)) }()
	acc3 := xaAirFmtBlkInsts(insts, 0, alLen(insts), acc2)
	acc4 := alCons(")", alCons(xaAirFmtTerm(term), acc3))
	return acc4
}

// Appends all formatted basic blocks of a function onto a reversed string accumulator.
func xaAirFmtFnBlocks(blocks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirFmtFnBlocks(
			blocks,
			alWrap((i + 1)),
			n,
			xaAirFmtBlock(alVecRef(blocks, i), alCons("\n", acc)),
		)
	}
}

// Formats non-effects/non-caps function attributes for inclusion in a function's (attrs ...) clause.
func xaAirFmtFnExtraAttrs(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if alEqual(x, "mod-local") {
			return xaAirFmtFnExtraAttrs(alTail(xs), acc)
		} else {
			return xaAirFmtFnExtraAttrs(
				alTail(xs),
				alCons(func() any {
					if stringp(x) {
						return xaAirSymRepr(x)
					} else if (pairp(x) && alEqual(alHead(x), "wproof-body")) {
						return xaAirWproofFmtBody(x)
					} else {
						return xaStdFormatSexp(x)
					}
				}(), acc),
			)
		}
	}
}

// Collects formatted (effects ...), (caps ...), and extra attribute entries for a function header.
func xaAirFmtFnAttrs(fn any) any {
	effs := xaAirFnEffects(fn)
	caps := xaAirFnCaps(fn)
	extra := xaAirFnAttrs(fn)
	p1 := func() any { if alEqual(effs, 0) { return nil }; return []any{xaCat3("(effects ", xaAirJoinSp(xaAirEffNames(effs)), ")")} }()
	p2 := func() any { if alEqual(caps, 0) { return p1 }; return xaAppendFast(p1, []any{xaCat3("(caps ", xaAirJoinSp(xaAirCapNames(caps)), ")")}) }()
	p3 := func() any { if (extra == nil) { return p2 }; return xaAppendFast(p2, xaAirFmtFnExtraAttrs(extra, nil)) }()
	return p3
}

// Appends a complete formatted (func ...) definition onto a reversed string accumulator.
func xaAirFmtFnInto(fn any, acc any) any {
	fname := xaAirSymRepr(xaAirFnName(fn))
	pstr := xaAirFmtParamsLoop(xaAirFnParams(fn), nil)
	rstr := xaAirFmtRetsLoop(xaAirFnRets(fn), nil)
	fattrs := xaAirFmtFnAttrs(fn)
	blocks := xaAirFnBlocks(fn)
	hdr := xaCat5("  (func ", fname, " ", pstr, alCat(" -> ", rstr))
	acc1 := alCons(hdr, acc)
	__th_1 := func() any { if (fattrs == nil) { return acc1 }; return alCons(xaCat3("    (attrs ", xaAirJoinSp(fattrs), ")"), alCons("\n", acc1)) }()
	__th_2 := xaAirFmtFnBlocks(blocks, 0, alLen(blocks), __th_1)
	return alCons(")", __th_2)
}

// Renders a single air-fn record to a canonical S-expression string.
func xaAirPrintFn(fn any) any {
	return xaJoinRev(xaAirFmtFnInto(fn, nil))
}

// Appends all formatted (data ...) declarations of a module onto a reversed string accumulator.
func xaAirFmtModData(ds any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		d := alHead(ds)
		line := xaCat5(
			"  (data ",
			xaAirSymRepr(nth(0, d)),
			" ",
			xaAirSymRepr(nth(1, d)),
			alCat(" ", alCat(xaStdFormatSexp(nth(2, d)), ")")),
		)
		return xaAirFmtModData(alTail(ds), alCons(line, alCons("\n", acc)))
	}
}

// Appends all formatted (func ...) definitions of a module onto a reversed string accumulator.
func xaAirFmtModFuncs(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaAirFmtModFuncs(alTail(fns), xaAirFmtFnInto(alHead(fns), alCons("\n", acc)))
	}
}

// Renders a complete air-mod record to a canonical round-trippable S-expression string.
func xaAirPrintMod(mod any) any {
	mname := xaAirSymRepr(xaAirModName(mod))
	attrs := xaAirModAttrs(mod)
	data := xaAirModData(mod)
	funcs := xaAirModFuncs(mod)
	acc0 := []any{alCat("(air-module ", mname)}
	__th_1 := func() any { if (attrs == nil) { return acc0 }; return alCons(xaCat3("  (attrs ", xaAirJoinSp(xaAirFmtSymList(attrs, nil)), ")"), alCons("\n", acc0)) }()
	__th_2 := xaAirFmtModData(data, __th_1)
	__th_3 := xaAirFmtModFuncs(funcs, __th_2)
	__th_4 := alCons(")", __th_3)
	return xaJoinRev(__th_4)
}

// Claim-fact errors of function `fn` (consed onto `acc`): C-F1 `len-lin` / `shape` only on entry and `body_0` loop
// parameters with peers among the same parameters and never on an instruction; C-F2 no `cert` wrapper anywhere and
// no claim in AIR-L (a function with no AIR-H operation beyond `h.const` / `h.refine`); C-F3 a `shape` names a
// `__struct_` symbol; C-N1 no `nt:` string in an attribute, a fact or an `h.const` type.
func xaAirWproofFactErrs(fn any, fname any, acc any) any {
	blocks := xaAirFnBlocks(fn)
	lP := (!(alTruthy(xaAirWproofHOpsP(blocks, 0))))
	e0 := xaAirWproofPsErrs(xaAirFnParams(fn), xaAirFnParams(fn), true, lP, fname, acc)
	e1 := func() any { if alTruthy(xaAirWproofNtP(xaAirFnAttrs(fn), 4096)) { return alCons(alCat("[AIR verify] ", alCat(fname, ": nt: string survives (C-N1)")), e0) }; return e0 }()
	return xaAirWproofBlkErrs(blocks, 0, lP, fname, e1)
}

// True when a block of `blocks` from `b` holds an AIR-H operation other than `h.const` / `h.refine`.
func xaAirWproofHOpsP(blocks any, b any) any {
	if (b >= alLen(blocks)) {
		return nil
	} else if alTruthy(xaAirWproofHInstsP(xaAirBlkInsts(alVecRef(blocks, b)), 0)) {
		return true
	} else {
		return xaAirWproofHOpsP(blocks, alWrap((b + 1)))
	}
}

// Scan of instructions `i..` for xa-air-wproof-h-ops-p.
func xaAirWproofHInstsP(insts any, i any) any {
	if (i >= alLen(insts)) {
		return nil
	} else if alTruthy(func() any {
		o := alStr(xaAirInstOp(alVecRef(insts, i)))
		return alAnd(
			stringEqAt(o, 0, "h."),
			func() any {
				return ((!(alEqual(o, "h.const"))) && (!(alEqual(o, "h.refine"))))
			},
		)
	}()) {
		return true
	} else {
		return xaAirWproofHInstsP(insts, alWrap((i + 1)))
	}
}

// Errors of blocks `b..`: their parameters (claims allowed only on block 0 and `body_0` of AIR-H) and instructions.
func xaAirWproofBlkErrs(blocks any, b any, lP any, fname any, acc any) any {
	if (b >= alLen(blocks)) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		e1 := xaAirWproofPsErrs(ps, ps, ((b == 0) || alEqual(xaAirBlkName(blk), "body_0")), lP, fname, acc)
		return xaAirWproofBlkErrs(
			blocks,
			alWrap((b + 1)),
			lP,
			fname,
			xaAirWproofInstErrs(xaAirBlkInsts(blk), 0, fname, e1),
		)
	}
}

// Errors of parameters `ps` (peer scope `all`, claims placed legally when `ok-place` and not AIR-L `l-p`).
func xaAirWproofPsErrs(ps any, all any, okPlace any, lP any, fname any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaAirWproofPsErrs(
			alTail(ps),
			all,
			okPlace,
			lP,
			fname,
			xaAirWproofFsErrs(xaAirVParamFacts(alHead(ps)), all, okPlace, lP, fname, acc),
		)
	}
}

// Errors of the fact list `fs` of one parameter.
func xaAirWproofFsErrs(fs any, all any, okPlace any, lP any, fname any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		h := func() any { if pairp(f) { return alStr(alHead(f)) }; return "" }()
		e := func() any {
			if alTruthy(xaAirWproofNtP(f, 256)) {
				return "nt: string survives (C-N1)"
			} else if alEqual(h, "cert") {
				return "internal (cert ...) fact (C-F2)"
			} else if (!(alEqual(h, "len-lin") || alEqual(h, "shape"))) {
				return nil
			} else if alTruthy(lP) {
				return "len-lin / shape claim survives into AIR-L (C-F2)"
			} else if (!alTruthy(okPlace)) {
				return "len-lin / shape claim off an entry or body_0 parameter (C-F1)"
			} else if (alEqual(h, "shape") && (!(alTruthy(stringEqAt(alStr(nth(1, f)), 0, "__struct_"))))) {
				return "shape names no struct symbol (C-F3)"
			} else if (alEqual(h, "len-lin") && (!(alTruthy(xaAirWproofPeersInP(alTail(alTail(f)), all))))) {
				return "len-lin peer is no parameter of the same list (C-F1)"
			} else {
				return nil
			}
		}()
		return xaAirWproofFsErrs(
			alTail(fs),
			all,
			okPlace,
			lP,
			fname,
			func() any { if (e == nil) { return acc }; return alCons(alCat("[AIR verify] ", alCat(fname, alCat(": ", e))), acc) }(),
		)
	}
}

// True when every `(C P)` term of `ts` names a parameter of `ps`.
func xaAirWproofPeersInP(ts any, ps any) any {
	if (ts == nil) {
		return true
	} else if (pairp(alHead(ts)) && alTruthy(xaAirWproofParamNamedP(ps, alStr(nth(1, alHead(ts)))))) {
		return xaAirWproofPeersInP(alTail(ts), ps)
	} else {
		return nil
	}
}

// True when a parameter of `ps` is named `n`.
func xaAirWproofParamNamedP(ps any, n any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(xaAirVParamName(alHead(ps)), n) {
		return true
	} else {
		return xaAirWproofParamNamedP(alTail(ps), n)
	}
}

// Errors of instructions `i..`: a claim or `cert` in instruction facts (C-F1 / C-F2) and `nt:` strings (C-N1).
func xaAirWproofInstErrs(insts any, i any, fname any, acc any) any {
	if (i >= alLen(insts)) {
		return acc
	} else {
		x := alVecRef(insts, i)
		e := func() any {
			if alTruthy(xaAirWproofFactsClaimP(xaAirInstFacts(x))) {
				return "claim or (cert ...) fact on an instruction (C-F1/C-F2)"
			} else if (alTruthy(xaAirWproofNtP(xaAirInstFacts(x), 256)) ||
				alTruthy(xaAirWproofNtP(xaAirInstAttrs(x), 256)) ||
				(alEqual(alStr(xaAirInstOp(x)), "h.const") &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(x))), alSym("imm-type")) &&
					alTruthy(xaAirWproofNtP(xaAirInstArgs(x), 64)))) {
				return "nt: string survives (C-N1)"
			} else {
				return nil
			}
		}()
		return xaAirWproofInstErrs(
			insts,
			alWrap((i + 1)),
			fname,
			func() any { if (e == nil) { return acc }; return alCons(alCat("[AIR verify] ", alCat(fname, alCat(": ", e))), acc) }(),
		)
	}
}

// True when the tree `x` (at most `k` nodes visited) holds a string or symbol starting with `nt:`.
func xaAirWproofNtP(x any, k any) any {
	return xaAirWproofNtLoop([]any{x}, k)
}

// Worklist loop of xa-air-wproof-nt-p.
func xaAirWproofNtLoop(stk any, k any) any {
	if ((stk == nil) || (k <= 0)) {
		return nil
	} else if pairp(alHead(stk)) {
		return xaAirWproofNtLoop(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			alWrap((k - 1)),
		)
	} else if ((stringp(alHead(stk)) || (symbolp(alHead(stk)) && (!(alHead(stk) == nil)))) &&
		alTruthy(stringEqAt(alStr(alHead(stk)), 0, "nt:"))) {
		return true
	} else {
		return xaAirWproofNtLoop(alTail(stk), alWrap((k - 1)))
	}
}

// Defensive peer drop (Section 7.1) at the start of the AIR-L pipeline: every `len-of` fact on a parameter that names
// no value of `fn`, and every `len-lin` / `shape` / `cert` claim, is removed; `fn` itself when none is present.
func xaAirWproofPeerDrop(fn any) any {
	blocks := xaAirFnBlocks(fn)
	if (!(vecp(blocks) &&
		(alTruthy(xaAirWproofPdPsP(xaAirFnParams(fn), xaAirFnValtbl(fn))) ||
			alTruthy(xaAirWproofPdBlksP(blocks, 0, xaAirFnValtbl(fn)))))) {
		return fn
	} else {
		return xaAirMkFn(
			xaAirFnName(fn),
			xaAirWproofPdPs(xaAirFnParams(fn), xaAirFnValtbl(fn), nil),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			xaAirListToVec(xaAirWproofPdBlks(blocks, 0, xaAirFnValtbl(fn), nil)),
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			xaAirFnAttrs(fn),
		)
	}
}

// True for a parameter fact the peer drop removes.
func xaAirWproofPdFactP(f any, vt any) any {
	return alOr(
		xaAirWproofClaimP(f),
		func() any {
			return (pairp(f) &&
				alEqual(alStr(alHead(f)), "len-of") &&
				pairp(alTail(f)) &&
				(xaAirVValEntry(alStr(nth(1, f)), vt) == nil))
		},
	)
}

// True when a parameter of `ps` carries a fact the peer drop removes.
func xaAirWproofPdPsP(ps any, vt any) any {
	if (ps == nil) {
		return nil
	} else if alTruthy(xaAirWproofPdFsP(xaAirVParamFacts(alHead(ps)), vt)) {
		return true
	} else {
		return xaAirWproofPdPsP(alTail(ps), vt)
	}
}

// True when the fact list `fs` holds a fact the peer drop removes.
func xaAirWproofPdFsP(fs any, vt any) any {
	if (fs == nil) {
		return nil
	} else if alTruthy(xaAirWproofPdFactP(alHead(fs), vt)) {
		return true
	} else {
		return xaAirWproofPdFsP(alTail(fs), vt)
	}
}

// True when the function or a block of `blocks` (from `b`) carries a fact the peer drop removes.
func xaAirWproofPdBlksP(blocks any, b any, vt any) any {
	if (b >= alLen(blocks)) {
		return nil
	} else if alTruthy(xaAirWproofPdPsP(xaAirBlkParams(alVecRef(blocks, b)), vt)) {
		return true
	} else {
		return xaAirWproofPdBlksP(blocks, alWrap((b + 1)), vt)
	}
}

// Parameters `ps` with the dropped facts removed.
func xaAirWproofPdPs(ps any, vt any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		fs := xaAirWproofPdFs(xaAirVParamFacts(p), vt, nil)
		return xaAirWproofPdPs(
			alTail(ps),
			vt,
			alCons(func() any { if (fs == nil) { return []any{nth(0, p), nth(1, p)} }; return []any{nth(0, p), nth(1, p), fs} }(), acc),
		)
	}
}

// Fact list `fs` without the dropped facts.
func xaAirWproofPdFs(fs any, vt any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if alTruthy(xaAirWproofPdFactP(alHead(fs), vt)) {
		return xaAirWproofPdFs(alTail(fs), vt, acc)
	} else {
		return xaAirWproofPdFs(alTail(fs), vt, alCons(alHead(fs), acc))
	}
}

// Blocks `b..` with the dropped parameter facts removed.
func xaAirWproofPdBlks(blocks any, b any, vt any, acc any) any {
	if (b >= alLen(blocks)) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		return xaAirWproofPdBlks(
			blocks,
			alWrap((b + 1)),
			vt,
			alCons(func() any {
				if alTruthy(xaAirWproofPdPsP(xaAirBlkParams(blk), vt)) {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirWproofPdPs(xaAirBlkParams(blk), vt, nil),
						xaAirBlkInsts(blk),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				} else {
					return blk
				}
			}(), acc),
		)
	}
}

// Parse a W13-C claim fact form `(len-lin K (C P) ...)` or `(shape NAME)` (head `hd`) into its validated fact; the
// internal `(cert ...)` wrapper is never accepted from input.
func xaAirWproofParseFact(hd any, form any) any {
	if alEqual(hd, "cert") {
		return xaAirErr("air-parse: reserved (cert ...) fact")
	} else if alEqual(hd, "shape") {
		f := []any{"shape", xaAirIdentStr(nth(1, form))}
		if ((xaListLen(form) == 2) && alTruthy(xaAirFactValidP(f))) {
			return xaAirOk(f)
		} else {
			return xaAirErr("air-parse: invalid shape in fact")
		}
	} else {
		ts := xaAirWproofParseTerms(alTail(alTail(form)), nil)
		f := func() any { if alEq(ts, alSym("bad")) { return nil }; return alCons("len-lin", alCons(nth(1, form), ts)) }()
		if (pairp(f) && alTruthy(xaAirFactValidP(f))) {
			return xaAirOk(f)
		} else {
			return xaAirErr("air-parse: invalid len-lin in fact")
		}
	}
}

// `(C "P")` terms of a parsed `len-lin` form, or 'bad.
func xaAirWproofParseTerms(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) &&
		alTruthy(xaAirProperListP(alHead(xs))) &&
		(xaListLen(alHead(xs)) == 2) &&
		numberp(nth(0, alHead(xs)))) {
		p := xaAirValIdentStr(nth(1, alHead(xs)))
		if stringp(p) {
			return xaAirWproofParseTerms(alTail(xs), alCons([]any{nth(0, alHead(xs)), p}, acc))
		} else {
			return alSym("bad")
		}
	} else {
		return alSym("bad")
	}
}

// Canonical text of a claim fact (`len-lin`, `shape`) or of the internal `cert` wrapper (dumps only).
func xaAirWproofFmtFact(f any) any {
	if alEqual(alHead(f), "cert") {
		return alCat("(cert ", alCat(xaAirWproofFmtClaim(nth(1, f)), ")"))
	} else {
		return xaAirWproofFmtClaim(f)
	}
}

// Canonical text of a `len-lin` or `shape` claim.
func xaAirWproofFmtClaim(f any) any {
	if (!pairp(f)) {
		return xaStdFormatSexp(f)
	} else if alEqual(alHead(f), "shape") {
		return alCat("(shape ", alCat(xaAirSymRepr(alStr(nth(1, f))), ")"))
	} else {
		return alCat("(len-lin ", alCat(alStr(nth(1, f)), alCat(xaAirWproofFmtNamed(alTail(alTail(f)), nil), ")")))
	}
}

// ` (C P)` texts of named `len-lin` terms.
func xaAirWproofFmtNamed(ts any, acc any) any {
	if (ts == nil) {
		return xaJoinRev(acc)
	} else {
		return xaAirWproofFmtNamed(
			alTail(ts),
			alCons(alCat(" (", alCat(alStr(nth(0, alHead(ts))), alCat(" ", alCat(xaAirSymRepr(alStr(nth(1, alHead(ts)))), ")")))), acc),
		)
	}
}

// Text `(len-lin K (C J) ...)` of a canonical fact `(K . ((J . C) ...))`, peers named by parameter index, or
// `(shape S)` of a `shape` fact.
func xaAirWproofFmtCanon(cn any) any {
	if alTruthy(xaAirWproofShapeP(cn)) {
		return alCat("(shape ", alCat(xaAirSymRepr(alStr(nth(1, cn))), ")"))
	} else {
		return alCat("(len-lin ", alCat(alStr(alHead(cn)), alCat(xaAirWproofFmtIdx(alTail(cn), nil), ")")))
	}
}

// ` (C J)` texts of canonical terms.
func xaAirWproofFmtIdx(ts any, acc any) any {
	if (ts == nil) {
		return xaJoinRev(acc)
	} else {
		return xaAirWproofFmtIdx(
			alTail(ts),
			alCons(alCat(" (", alCat(alStr(alTail(alHead(ts))), alCat(" ", alCat(alStr(alHead(alHead(ts))), ")")))), acc),
		)
	}
}

// Text of a `wproof` clause `(ID ("ops" V ...) ("wit" (I KIND canon) ...))`: `(attr wproof (ID (ops V ...) (wit (I KIND
// FACT) ...)))`, printed for dumps only. The compiler parser rejects the reserved `wproof` attribute key, and the
// generic `(attr ...)` shape keeps the dump readable by `alien-ir-verify`, which treats it as an untrusted claim.
func xaAirWproofFmtClause(v any) any {
	if (!(pairp(v) && pairp(alTail(v)) && pairp(alTail(alTail(v))))) {
		return "(attr wproof ?)"
	} else {
		return alCat("(attr wproof (", alCat(xaAirSymRepr(alStr(alHead(v))), alCat(" (ops", alCat(xaAirWproofFmtOps(alTail(nth(1, v)), nil), alCat(") (wit", alCat(xaAirWproofFmtWits(alTail(nth(2, v)), nil), ")))"))))))
	}
}

// ` V` texts of clause operands (`_` for a non-variable operand).
func xaAirWproofFmtOps(xs any, acc any) any {
	if (xs == nil) {
		return xaJoinRev(acc)
	} else {
		return xaAirWproofFmtOps(
			alTail(xs),
			alCons(alCat(" ", func() any { if stringp(alHead(xs)) { return xaAirSymRepr(alHead(xs)) }; return "_" }()), acc),
		)
	}
}

// ` (I KIND FACT)` texts of clause witnesses.
func xaAirWproofFmtWits(ws any, acc any) any {
	if (ws == nil) {
		return xaJoinRev(acc)
	} else {
		w := alHead(ws)
		return xaAirWproofFmtWits(
			alTail(ws),
			alCons(func() any { if (pairp(w) && pairp(alTail(w)) && pairp(alTail(alTail(w))) && pairp(nth(2, w))) { return alCat(" (", alCat(alStr(nth(0, w)), alCat(" ", alCat(alStr(nth(1, w)), alCat(" ", alCat(xaAirWproofFmtCanon(nth(2, w)), ")")))))) }; return " ?" }(), acc),
		)
	}
}

// Text of the internal function attribute `("wproof-body" ("twin" ("entry" (I . canon) ...)))` (or `checked`).
func xaAirWproofFmtBody(x any) any {
	b := func() any { if pairp(alTail(x)) { return nth(1, x) }; return nil }()
	k := func() any { if pairp(b) { return alStr(alHead(b)) }; return "checked" }()
	es := func() any { if (pairp(b) && pairp(alTail(b))) { return alTail(nth(1, b)) }; return nil }()
	if alEqual(k, "twin") {
		return alCat("(wproof-body twin (entry", alCat(xaAirWproofFmtEntry(es, nil), "))"))
	} else {
		return alCat("(wproof-body ", alCat(k, ")"))
	}
}

// ` (I FACT)` texts of a twin's entry facts.
func xaAirWproofFmtEntry(es any, acc any) any {
	if (es == nil) {
		return xaJoinRev(acc)
	} else {
		return xaAirWproofFmtEntry(
			alTail(es),
			alCons(alCat(" (", alCat(alStr(alHead(alHead(es))), alCat(" ", alCat(xaAirWproofFmtCanon(alTail(alHead(es))), ")")))), acc),
		)
	}
}

// AIR-L caller text of the self-test: `len(a) = len(b) + 1` guarded by the value-word `l.eq` H2L emits (compare word
// `cmp`, success branch order `ord`), then `pre` instructions and the site `site` in block `ok`.
func xaAirWproofStSrc(cmp any, ord any, pre any, site any) any {
	return alCat("(air-module st (attrs target-independent)\n  (func c ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n", alCat("      (= (r0 val) (call.rt (sym rt_b_len) a))\n      (= (r1 val) (call.rt (sym rt_b_len) b))\n", alCat("      (= (v2 val) (h.const (i 1)))\n      (= (s val) (call.rt (sym rt_add2) r1 v2))\n", alCat("      (= (x0 i64) (l.val.bits r0))\n      (= (x1 i64) (l.val.bits ", alCat(cmp, alCat("))\n      (= (c0 b1) (l.eq x0 x1))\n      (br c0 ", alCat(ord, alCat("))\n    (block ok ()\n", alCat(pre, alCat(site, "\n    (block bad ()\n      (trap (sym type)))))\n"))))))))))
}

// First function of parsed AIR text `src`, or nil.
func xaAirWproofStFn(src any) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		return nil
	} else {
		return alHead(xaAirModFuncs(alTail(pr)))
	}
}

// `fn` with the `wproof` clause `wits` attached to every worker call (instructions and terminators).
func xaAirWproofStAttach(fn any, wits any) any {
	blocks := xaAirFnBlocks(fn)
	sm := xaAirWproofStSites(blocks, 0, wits, map[any]any{})
	return xaAirWproofRetargetFn(fn, sm)
}

// Retarget map naming each worker call of blocks `b..` with itself as the target and the claimed `wits`.
func xaAirWproofStSites(blocks any, b any, wits any, acc any) any {
	if (b >= alLen(blocks)) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		a1 := func() any {
			if ((!(term == nil)) &&
				alTruthy(xaAirWproofStCallP(alStr(xaAirTermOp(term)), xaAirTermArgs(term)))) {
				return alPut(acc, xaAirWproofSiteKey(b, -1), []any{xaAirVCalleeName(xaAirTermArgs(term)), wits})
			} else {
				return acc
			}
		}()
		return xaAirWproofStSites(
			blocks,
			alWrap((b + 1)),
			wits,
			xaAirWproofStIsites(xaAirBlkInsts(blk), 0, b, wits, a1),
		)
	}
}

// Instruction part of xa-air-wproof-st-sites.
func xaAirWproofStIsites(insts any, i any, b any, wits any, acc any) any {
	if (i >= alLen(insts)) {
		return acc
	} else {
		x := alVecRef(insts, i)
		return xaAirWproofStIsites(
			insts,
			alWrap((i + 1)),
			b,
			wits,
			func() any { if alTruthy(xaAirWproofStCallP(alStr(xaAirInstOp(x)), xaAirInstArgs(x))) { return alPut(acc, xaAirWproofSiteKey(b, i), []any{xaAirVCalleeName(xaAirInstArgs(x)), wits}) }; return acc }(),
		)
	}
}

// True for a self-test call whose callee has a worker prefix (fixtures only; production uses worker sets).
func xaAirWproofStCallP(op any, args any) any {
	return alAnd(
		(alEqual(op, "call") || alEqual(op, "tailcall")),
		func() any {
			return alAnd(pairp(args), func() any { return xaAirWproofWorkerSymP(xaAirVCalleeName(args)) })
		},
	)
}

// `fn` with every `wproof` clause dropped (its `wproof-calls` attribute kept): a pass that lost the clauses.
func xaAirWproofStStrip(fn any) any {
	blocks := xaAirFnBlocks(fn)
	return xaAirMkFn(
		xaAirFnName(fn),
		xaAirFnParams(fn),
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		xaAirListToVec(xaAirWproofStStripBlks(blocks, 0, nil)),
		xaAirFnValtbl(fn),
		xaAirFnValord(fn),
		xaAirFnBlkidx(fn),
		xaAirFnAttrs(fn),
	)
}

// Blocks `b..` with clause-free terminators.
func xaAirWproofStStripBlks(blocks any, b any, acc any) any {
	if (b >= alLen(blocks)) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		return xaAirWproofStStripBlks(
			blocks,
			alWrap((b + 1)),
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirBlkInsts(blk),
				func() any {
					if (term == nil) {
						return term
					} else {
						return xaAirMkTerm(
							xaAirTermOp(term),
							xaAirTermArgs(term),
							xaAirTermSrc(term),
							xaAirWproofDropClause(xaAirTermAttrs(term), nil),
						)
					}
				}(),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// `fn` carrying the twin attribute with entry facts `efs` (in memory; no parser accepts it).
func xaAirWproofStTwin(fn any, efs any) any {
	return xaAirMkFn(
		xaAirFnName(fn),
		xaAirFnParams(fn),
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		xaAirFnBlocks(fn),
		xaAirFnValtbl(fn),
		xaAirFnValord(fn),
		xaAirFnBlkidx(fn),
		alCons([]any{"wproof-body", []any{"twin", alCons("entry", efs)}}, xaAirFnAttrs(fn)),
	)
}

// Callee of the terminator call of `fn`'s block named `bname`, else of its first call instruction, else nil.
func xaAirWproofStCallee(fn any, bname any) any {
	b := alGet(xaAirFnBlkidx(fn), bname)
	blk := func() any { if (b == nil) { return nil }; return alVecRef(xaAirFnBlocks(fn), b) }()
	if (blk == nil) {
		return nil
	} else {
		return xaAirWproofStFirstCall(alCons([]any{xaAirTermOp(xaAirBlkTerm(blk)), xaAirTermArgs(xaAirBlkTerm(blk)), nil}, reverse(xaAirWproofTriplesInsts(xaAirBlkInsts(blk), 0, nil))))
	}
}

// Callee of the first call triple of `ts`.
func xaAirWproofStFirstCall(ts any) any {
	if (ts == nil) {
		return nil
	} else if alTruthy(func() any {
		o := alStr(alHead(alHead(ts)))
		return (alEqual(o, "call") || alEqual(o, "tailcall"))
	}()) {
		return xaAirVCalleeName(nth(1, alHead(ts)))
	} else {
		return xaAirWproofStFirstCall(alTail(ts))
	}
}

// True when AIR-L function `fn` (with `wits` attached unless `bare`) keeps its site in block `ok` on the worker when
// `keep`, or demotes it to `partner` otherwise, and the strict backstop agrees (no error exactly when kept).
func xaAirWproofStCaseP(fn any, wits any, bare any, keep any, partner any) any {
	if (fn == nil) {
		return nil
	} else {
		f1 := func() any { if alTruthy(bare) { return fn }; return xaAirWproofStAttach(fn, wits) }()
		l := xaAirWproofLCheck(f1)
		errs := xaAirWproofVerifyMod([]any{f1, xaAirWproofStCalleeTwin()}, nil)
		cn := xaAirWproofStCallee(l, "ok")
		if alTruthy(keep) {
			return alAnd(xaAirWproofWorkerSymP(cn), func() any { return (errs == nil) })
		} else {
			return (alEqual(cn, partner) && pairp(errs) && (xaAirWproofClauseOf(xaAirWproofStSiteAttrs(l)) == nil))
		}
	}
}

// The self-test callee twin `__air_u_f` (entry fact `len(a) = 1 + len(b)`), so the backstop knows it is a worker.
func xaAirWproofStCalleeTwin() any {
	return xaAirWproofStTwin(
		xaAirWproofStFn("(air-module st (attrs target-independent)\n  (func __air_u_f ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n      (ret a))))\n"),
		[]any{alCons(0, alCons(1, []any{alCons(1, 1)}))},
	)
}

// Attributes of the site in block `ok` of `fn` (terminator first, else the first call instruction).
func xaAirWproofStSiteAttrs(fn any) any {
	b := alGet(xaAirFnBlkidx(fn), "ok")
	term := func() any { if (b == nil) { return nil }; return xaAirBlkTerm(alVecRef(xaAirFnBlocks(fn), b)) }()
	if (term == nil) {
		return nil
	} else {
		return xaAirTermAttrs(term)
	}
}

// Pillar C arithmetic bound pins: `x + (2^28 - 2)` and `(-200000000) + 3 * 100000000 + x` normalize, while a literal
// `2^28` and an accumulator `c0 + sc*k = 2^28 - 1` do not.
func xaAirWproofStBoundsP() any {
	fn := xaAirWproofStFn(alCat("(air-module st (attrs target-independent)\n  (func h ((x val)) -> (val)\n    (block entry ((x val))\n", alCat("      (= (n val) (call.rt (sym rt_b_len) x))\n      (= (k1 val) (h.const (i 268435454)))\n", alCat("      (= (e1 val) (h.add n k1))\n      (= (m val) (h.const (i -200000000)))\n      (= (k3 val) (h.const (i 3)))\n", alCat("      (= (h8 val) (h.const (i 100000000)))\n      (= (p val) (h.mul k3 h8))\n      (= (q val) (h.add m p))\n", alCat("      (= (e2 val) (h.add q n))\n      (= (big val) (h.const (i 268435456)))\n      (= (e3 val) (h.add n big))\n", alCat("      (= (one val) (h.const (i 1)))\n      (= (w val) (h.add e1 one))\n", "      (ret n))))\n")))))))
	if (fn == nil) {
		return nil
	} else {
		fi := xaAirWproofHInfo(fn)
		return (pairp(xaAirWproofHEval(fi, []any{alSym("var"), "e1"})) &&
			pairp(xaAirWproofHEval(fi, []any{alSym("var"), "e2"})) &&
			(xaAirWproofHEval(fi, []any{alSym("var"), "e3"}) == nil) &&
			(xaAirWproofHEval(fi, []any{alSym("var"), "w"}) == nil) &&
			alEqual(xaAirWproofLinCanon(
				alCons(1, []any{alCons("q", 2), alCons("p", 1)}),
				xaSbPut("q", 1, xaSbPut("p", 0, map[any]any{})),
			), alCons(1, []any{alCons(0, 1), alCons(1, 2)})))
	}
}

// Self-test entry: certify the parsed AIR-H module `src`, then lower its first relied-upon base body after an extra
// function attribute changed its text; the gate must stop with `wproof: <fn> changed after certification`.
func xaAirWproofStChanged(src any) any {
	pr := xaAirParseStr(src)
	fns := func() any { if (alHead(pr) == nil) { return nil }; return xaAirModFuncs(alTail(pr)) }()
	dk := func() any { if (fns == nil) { return map[any]any{} }; return xaAirH2lBuildDataKinds(xaAirModData(alTail(pr)), map[any]any{}) }()
	wcr := xaAirWproofCertifyFns(fns, dk)
	tbl := xaAirWproofTbl(alTail(wcr))
	fn := xaAirWproofStRelied(alHead(wcr), tbl)
	if (fn == nil) {
		return "no certified body"
	} else {
		m := xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			xaAirFnBlocks(fn),
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			alCons("no-loop-vec", xaAirFnAttrs(fn)),
		)
		return xaAirPrintFn(xaAirH2lFnWithData(m, alTail(wcr)))
	}
}

// First function of `fns` whose table entry pins its text (a base or twin something relies on), else nil.
func xaAirWproofStRelied(fns any, tbl any) any {
	if ((fns == nil) || (tbl == nil)) {
		return nil
	} else if alTruthy(func() any {
		e := xaSbGetVal(xaAirFnName(alHead(fns)), tbl)
		return ((!(e == nil)) && stringp(alVecRef(e, 1)))
	}()) {
		return alHead(fns)
	} else {
		return xaAirWproofStRelied(alTail(fns), tbl)
	}
}

// Self-test entry over AIR-L text `src` (driven by tests/compiler/w13c_wproof_airl_test.aln): the first function,
// marked a twin with entry facts `efs` when given, gets the `wproof` clause `wits` on every worker call; then
// xa-air-wproof-l-check runs, and the backstop verifies the clause beside the second function marked a twin with
// entry facts `cefs`. Returns `(callee-of-block-ok backstop-error-count)`, or `("parse-error" -1)`.
func xaAirWproofStL(src any, wits any, efs any, cefs any) any {
	pr := xaAirParseStr(src)
	fs := func() any { if (alHead(pr) == nil) { return nil }; return xaAirModFuncs(alTail(pr)) }()
	if (fs == nil) {
		return []any{"parse-error", -1}
	} else {
		f0 := func() any { if (efs == nil) { return alHead(fs) }; return xaAirWproofStTwin(alHead(fs), efs) }()
		f1 := xaAirWproofStAttach(f0, wits)
		l := xaAirWproofLCheck(f1)
		tw := func() any { if pairp(alTail(fs)) { return []any{xaAirWproofStTwin(nth(1, fs), cefs)} }; return nil }()
		return []any{xaAirWproofStCallee(l, "ok"), xaListLen(xaAirWproofVerifyMod(alCons(f1, tw), nil))}
	}
}

// Peer-drop pin (Section 7.1): a block parameter `len-of` fact naming a value the function lacks is removed by
// xa-air-wproof-peer-drop while one naming a live value stays, and a function without such facts comes back `eq`.
func xaAirWproofStPeerDropP() any {
	fn := xaAirWproofStFn(alCat("(air-module st (attrs target-independent)\n  (func h ((a val)) -> (val)\n    (block entry ((a val))\n", "      (jump k a a))\n    (block k ((x val ((len-of zz))) (y val ((len-of a))))\n      (ret x))))\n"))
	d := func() any { if (fn == nil) { return nil }; return xaAirWproofPeerDrop(fn) }()
	ps := func() any { if (d == nil) { return nil }; return xaAirBlkParams(alVecRef(xaAirFnBlocks(d), 1)) }()
	return (pairp(ps) &&
		(xaAirVParamFacts(nth(0, ps)) == nil) &&
		alEqual(xaAirVParamFacts(nth(1, ps)), []any{[]any{"len-of", "a"}}) &&
		alEq(xaAirWproofPeerDrop(d), d))
}

// Self-test helper: verify AIR-L len/range IPA (call + tailcall), AIR-H plist IPA, x86-64 sv-nomv promotion,
// and KD constant seeding all propagate W13-C worker (`__air_u_*`) call sites into their checked fallback partners.
func xaAirWproofIpaStP() any {
	lrSrc := alCat("(air-module st_wp_lr\n", "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n", "      (= (o val) (h.const (i 1)) (facts fix)) (= (r0 val) (call (sym __air_u_f) z))\n", "      (= (r1 val) (call (sym f) o)) (ret r1))))")
	tcSrc := alCat("(air-module st_wp_tc\n", "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n", "      (= (o val) (h.const (i 2)) (facts fix)) (= (r1 val) (call (sym f) o))\n", "      (tailcall (sym __air_u_f) z))))")
	plSrc := alCat("(air-module st_wp_pl\n", "  (func f ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (ret x)))\n", "  (func __air_u_f ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (ret x)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (n val) (h.const (i 42)) (facts fix))\n", "      (= (e val) (h.const nil) (facts (tag 7))) (= (r0 val) (call (sym __air_u_f) n))\n", "      (= (r1 val) (call (sym f) e)) (ret r1))))")
	svSrc := alCat("(air-module st_wp_sv\n", "  (func f ((x val)) -> (val) (attrs (effects read write alloc))\n", "    (block entry ((x val)) (= (r val) (call.rt (sym rt_b_apply) x x)) (ret r)))\n", "  (func __air_u_f ((x val)) -> (val)\n", "    (block entry ((x val)) (ret x)))\n", "  (func caller ((x val)) -> (val) (attrs (ipa-owner main))\n", "    (block entry ((x val)) (= (r val) (call (sym __air_u_f) x)) (ret r))))")
	kdSrc := alCat("(air-module st_wp_kd\n", "  (func f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n", "  (func __air_u_f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n", "  (func main ((k val)) -> (val) (attrs entry)\n", "    (block entry ((k val)) (= (a val) (h.const (i -5)) (facts fix))\n", "      (= (b val) (h.const (i 10)) (facts fix)) (= (r0 val) (call (sym __air_u_f) a))\n", "      (= (r1 val) (call (sym f) b)) (ret r1))))")
	lrP := xaAirParseStr(lrSrc)
	tcP := xaAirParseStr(tcSrc)
	plP := xaAirParseStr(plSrc)
	svP := xaAirParseStr(svSrc)
	kdP := xaAirParseStr(kdSrc)
	lrFns := func() any { if alTruthy(xaAirErrP(lrP)) { return nil }; return xaAirIpaLenRangeLMod(xaAirModFuncs(alTail(lrP)), nil) }()
	tcFns := func() any { if alTruthy(xaAirErrP(tcP)) { return nil }; return xaAirIpaLenRangeLMod(xaAirModFuncs(alTail(tcP)), nil) }()
	plFns := func() any { if alTruthy(xaAirErrP(plP)) { return nil }; return xaAirIpaPlistMod(xaAirModFuncs(alTail(plP)), map[any]any{}) }()
	svFns0 := func() any { if alTruthy(xaAirErrP(svP)) { return nil }; return xaAirModFuncs(alTail(svP)) }()
	svC0 := func() any { if (pairp(svFns0) && pairp(alTail(svFns0)) && pairp(alTail(alTail(svFns0)))) { return nth(2, svFns0) }; return nil }()
	svC1 := func() any {
		if (svC0 == nil) {
			return nil
		} else {
			return xaAirMkFn(
				xaAirFnName(svC0),
				xaAirFnParams(svC0),
				xaAirFnRets(svC0),
				xaAirFnEffects(svC0),
				xaAirFnCaps(svC0),
				xaAirFnBlocks(svC0),
				xaAirFnValtbl(svC0),
				xaAirFnValord(svC0),
				xaAirFnBlkidx(svC0),
				alCons("sv-nomv-a64", xaAirFnAttrs(svC0)),
			)
		}
	}()
	svFns := func() any { if (svC1 == nil) { return nil }; return xaAirIpaSvnmPromoteX64([]any{nth(0, svFns0), nth(1, svFns0), svC1}) }()
	kdSr := func() any { if alTruthy(xaAirErrP(kdP)) { return nil }; return xaAirOptKdCollectSeeds(xaAirModFuncs(alTail(kdP)), nil) }()
	lrR := func() any { if pairp(lrFns) { return xaAirOptKbParamRng(xaAirVParamFacts(alHead(xaAirFnParams(alHead(lrFns))))) }; return nil }()
	tcR := func() any { if pairp(tcFns) { return xaAirOptKbParamRng(xaAirVParamFacts(alHead(xaAirFnParams(alHead(tcFns))))) }; return nil }()
	plFs := func() any { if pairp(plFns) { return xaAirVParamFacts(alHead(xaAirFnParams(alHead(plFns)))) }; return nil }()
	svOk := (pairp(svFns) &&
		pairp(alTail(alTail(svFns))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(nth(2, svFns)), "sv-nomv")))))
	kdTup := func() any { if pairp(kdSr) { return alGet(alTail(kdSr), "f") }; return nil }()
	kdOk := (pairp(kdTup) && pairp(alHead(kdTup)) && (alHead(alHead(kdTup)) <= -40))
	return alAnd(
		pairp(lrR),
		func() any {
			return alAnd(
				(alHead(lrR) <= 0),
				func() any {
					return alAnd(
						(alTail(lrR) >= 1),
						func() any {
							return alAnd(
								pairp(tcR),
								func() any {
									return alAnd(
										(alHead(tcR) <= 0),
										func() any {
											return alAnd(
												(alTail(tcR) >= 2),
												func() any {
													return alAnd((plFs == nil), func() any { return alAnd(svOk, func() any { return kdOk }) })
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

// True when `pred` is a valid IEEE-754 floating-point comparison predicate for `l.fcmp`.
func xaAirVFcmpPredOkP(pred any) bool {
	p := stringDowncase(alStr(pred))
	return (alEqual(p, "eq") ||
		alEqual(p, "ne") ||
		alEqual(p, "lt") ||
		alEqual(p, "le") ||
		alEqual(p, "gt") ||
		alEqual(p, "ge") ||
		alEqual(p, "oeq") ||
		alEqual(p, "one") ||
		alEqual(p, "olt") ||
		alEqual(p, "ole") ||
		alEqual(p, "ogt") ||
		alEqual(p, "oge") ||
		alEqual(p, "ueq") ||
		alEqual(p, "une") ||
		alEqual(p, "ult") ||
		alEqual(p, "ule") ||
		alEqual(p, "ugt") ||
		alEqual(p, "uge") ||
		alEqual(p, "ord") ||
		alEqual(p, "uno") ||
		alEqual(p, "==") ||
		alEqual(p, "!=") ||
		alEqual(p, "<") ||
		alEqual(p, "<=") ||
		alEqual(p, ">") ||
		alEqual(p, ">="))
}

// Validate optional `scale` and `off` operands of `l.loadx` (`has-val-p` nil) / `l.storex` (`has-val-p` t) are i64.
func xaAirVCheckIdxTail(rem any, hasValP any, valtbl any, fnName any, blkName any, src any, opstr any, errs any) any {
	nrem := xaListLen(rem)
	hasSc := (nrem >= func() any { if alTruthy(hasValP) { return 4 }; return 3 }())
	hasOff := (nrem >= func() any { if alTruthy(hasValP) { return 5 }; return 4 }())
	sty := func() any { if alTruthy(hasSc) { return xaAirVOpType(nth(2, rem), valtbl) }; return nil }()
	oty := func() any { if alTruthy(hasOff) { return xaAirVOpType(nth(3, rem), valtbl) }; return nil }()
	e1 := func() any { if ((!alTruthy(hasSc)) || ((!(sty == nil)) && alTruthy(xaAirVTypeIsP(sty, "i64")))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " scale must be i64")) }()
	if ((!alTruthy(hasOff)) || ((!(oty == nil)) && alTruthy(xaAirVTypeIsP(oty, "i64")))) {
		return e1
	} else {
		return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " offset must be i64"))
	}
}

// Reject writes or atomic RMWs targeting static read-only `(data ...)` in unprivileged AIR modules.
func xaAirVCheckMutBase(baseOp any, privP any, fnName any, blkName any, src any, opstr any, errs any) any {
	if ((privP == nil) && alEq(xaAirVOpTag(baseOp), alSym("imm-data"))) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			src,
			alCat(opstr, " illegal on immutable static data base"),
		)
	} else {
		return errs
	}
}

// Check typing of `l.fcmp` (valid IEEE-754 predicate, 1 b1 dst, matching float operands).
func xaAirVCheckFcmp(args any, ndsts any, d0ty any, valtbl any, fnName any, blkName any, src any, errs any) any {
	hasP := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
	rem := func() any { if alTruthy(hasP) { return alTail(args) }; return args }()
	a0ty := func() any { if pairp(rem) { return xaAirVOpType(nth(0, rem), valtbl) }; return nil }()
	a1ty := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpType(nth(1, rem), valtbl) }; return nil }()
	e0 := func() any { if ((!alTruthy(hasP)) || alTruthy(xaAirVFcmpPredOkP(xaAirVOpArg1(alHead(args))))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.fcmp unknown predicate") }()
	e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "b1"))) { return e0 }; return xaAirVPushErr(e0, fnName, blkName, src, "l.fcmp must produce 1 b1 dst") }()
	if (alTruthy(xaAirVFloatTypeP(a0ty)) &&
		alTruthy(xaAirVFloatTypeP(a1ty)) &&
		alTruthy(xaAirTypeEqP(a0ty, a1ty))) {
		return e1
	} else {
		return xaAirVPushErr(e1, fnName, blkName, src, "l.fcmp expects matching float operands")
	}
}

// Rename ops/insts/blocks of one unrolled copy `k` (blocks in `lset` get suffix `sfx`; header back-edges target `nxt-h`).
// local
func xaAirR2uRenBargs(ops any, vren any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		nv := func() any { if alEq(xaAirVOpTag(op), alSym("var")) { return alGet(vren, xaAirVOpArg1(op)) }; return nil }()
		return xaAirR2uRenBargs(
			alTail(ops),
			vren,
			alCons(func() any { if (nv == nil) { return op }; return []any{alSym("var"), nv} }(), acc),
		)
	}
}

// local
func xaAirR2uRenBref(op any, vren any, lsetN any, hname any, nxtH any, sfx any) any {
	bn := alStr(xaAirVOpArg1(op))
	nbn := func() any {
		if alEqual(bn, hname) {
			return nxtH
		} else if alHas(lsetN, bn) {
			return alCat(bn, sfx)
		} else {
			return bn
		}
	}()
	return []any{alSym("blk-ref"), nbn, xaAirR2uRenBargs(xaAirVOpArg2(op), vren, nil)}
}

func xaAirR2uRenOps(ops any, vren any, lsetN any, hname any, nxtH any, sfx any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		nop := func() any {
			if alEq(tg, alSym("var")) {
				nv := alGet(vren, xaAirVOpArg1(op))
				if (nv == nil) {
					return op
				} else {
					return []any{alSym("var"), nv}
				}
			} else if alEq(tg, alSym("blk-ref")) {
				return xaAirR2uRenBref(op, vren, lsetN, hname, nxtH, sfx)
			} else if alEq(tg, alSym("sw-arm")) {
				br := nth(2, op)
				return []any{
					alSym("sw-arm"),
					nth(1, op),
					func() any { if alEq(xaAirVOpTag(br), alSym("blk-ref")) { return xaAirR2uRenBref(br, vren, lsetN, hname, nxtH, sfx) }; return br }(),
				}
			} else {
				return op
			}
		}()
		return xaAirR2uRenOps(alTail(ops), vren, lsetN, hname, nxtH, sfx, alCons(nop, acc))
	}
}

func xaAirR2uRenDsts(ds any, vren any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		nm := xaAirVDstName(d)
		nv := alGet(vren, nm)
		return xaAirR2uRenDsts(
			alTail(ds),
			vren,
			alCons(func() any { if (nv == nil) { return d }; return alCons(nv, alTail(d)) }(), acc),
		)
	}
}

func xaAirR2uRenInsts(insts []any, i int64, n int64, vren any, lsetN any, hname any, nxtH any, sfx any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		return xaAirR2uRenInsts(
			insts,
			alWrap((i + 1)),
			n,
			vren,
			lsetN,
			hname,
			nxtH,
			sfx,
			alCons(xaAirMkInst(
				xaAirR2uRenDsts(xaAirInstDsts(ins), vren, nil),
				xaAirInstOp(ins),
				xaAirR2uRenOps(xaAirInstArgs(ins), vren, lsetN, hname, nxtH, sfx, nil),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

func xaAirR2uStripLh(at any, acc any) any {
	if (at == nil) {
		return reverse(acc)
	} else {
		return xaAirR2uStripLh(
			alTail(at),
			func() any { if alEqual(alStr(alHead(at)), "loop-header") { return acc }; return alCons(alHead(at), acc) }(),
		)
	}
}

func xaAirR2uBuildVren(keys any, sfx any, m any) any {
	if (keys == nil) {
		return m
	} else {
		return xaAirR2uBuildVren(alTail(keys), sfx, alPut(m, alHead(keys), alCat(alHead(keys), sfx)))
	}
}

// local
func xaAirR2uPinIv(insts []any, i int64, n int64, ivbNm any, vk int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		hit := (pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(xaAirVDstName(alHead(ds)), ivbNm) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.val.bits"))
		nins := func() any {
			if alTruthy(hit) {
				return xaAirMkInst(
					ds,
					"l.add",
					[]any{[]any{alSym("imm-i"), vk}, []any{alSym("imm-i"), 0}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
			} else {
				return ins
			}
		}()
		return xaAirR2uPinIv(insts, alWrap((i + 1)), n, ivbNm, vk, alCons(nins, acc))
	}
}

// local
func xaAirR2uCloneCopy(lbids any, hbid int64, blocks any, hname any, nxtH any, lsetN any, sfx any, vren any, exitOnTrue any, ivbNm any, vk int64, pinP any, acc any) any {
	if (lbids == nil) {
		return reverse(acc)
	} else {
		b := alHead(lbids)
		blk := alVecRef(blocks, b)
		bn := alCat(alStr(xaAirBlkName(blk)), sfx)
		nps := xaAirR2uRenDsts(xaAirBlkParams(blk), vren, nil)
		nis0 := xaAirR2uRenInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			vren,
			lsetN,
			hname,
			nxtH,
			sfx,
			nil,
		)
		nis := func() any { if (alTruthy(pinP) && (b == hbid) && (!(ivbNm == nil))) { return xaAirR2uPinIv(nis0, 0, alLen(nis0), alCat(ivbNm, sfx), vk, nil) }; return nis0 }()
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else if (b == hbid) {
				tas := xaAirR2uRenOps(xaAirTermArgs(tm), vren, lsetN, hname, nxtH, sfx, nil)
				return xaAirMkTerm(
					"jump",
					[]any{func() any { if alTruthy(exitOnTrue) { return nth(2, tas) }; return nth(1, tas) }()},
					xaAirTermSrc(tm),
					nil,
				)
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirR2uRenOps(xaAirTermArgs(tm), vren, lsetN, hname, nxtH, sfx, nil),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		nat := func() any { if (b == hbid) { return xaAirR2uStripLh(xaAirBlkAttrs(blk), nil) }; return xaAirBlkAttrs(blk) }()
		return xaAirR2uCloneCopy(
			alTail(lbids),
			hbid,
			blocks,
			hname,
			nxtH,
			lsetN,
			sfx,
			vren,
			exitOnTrue,
			ivbNm,
			vk,
			pinP,
			alCons(xaAirMkBlk(-1, bn, nps, nis, ntm, nat), acc),
		)
	}
}

func xaAirR2uCloneAll(k int64, trip int64, lbids any, hbid int64, blocks any, hname any, lsetN any, defkeys any, pfx any, exitOnTrue any, ivbNm any, start int64, stp int64, pinP any, acc any) any {
	if (k >= trip) {
		return acc
	} else {
		sfx := alCat(pfx, alStr(k))
		nxt := alCat(hname, alCat(pfx, alStr(alWrap((k + 1)))))
		vren := xaAirR2uBuildVren(defkeys, sfx, map[any]any{})
		cl := xaAirR2uCloneCopy(
			lbids,
			hbid,
			blocks,
			hname,
			nxt,
			lsetN,
			sfx,
			vren,
			exitOnTrue,
			ivbNm,
			(start + (k * stp)),
			pinP,
			nil,
		)
		return xaAirR2uCloneAll(
			alWrap((k + 1)),
			trip,
			lbids,
			hbid,
			blocks,
			hname,
			lsetN,
			defkeys,
			pfx,
			exitOnTrue,
			ivbNm,
			start,
			stp,
			pinP,
			xaAppendFast(acc, cl),
		)
	}
}

// local
func xaAirR2NoFrefsP(ks any, frefs any) any {
	if (ks == nil) {
		return true
	} else if alHas(frefs, alHead(ks)) {
		return nil
	} else {
		return xaAirR2NoFrefsP(alTail(ks), frefs)
	}
}

func xaAirR2uFactsCleanP(fn any, blocks any, defset any) any {
	return xaAirR2NoFrefsP(
		mapKeys(defset),
		xaAirUivFactRefs(
			fn,
			blocks,
			0,
			alLen(blocks),
			xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}),
		),
	)
}

func xaAirR2uTryHeader(fn any, blocks any, hbid int64, predsM any, idom any, instTgts any, defM any, vt any) any {
	nb := alLen(blocks)
	hblk := alVecRef(blocks, hbid)
	hname := alStr(xaAirBlkName(hblk))
	ps := alGet(predsM, hbid)
	if ((!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(hblk), "loop-header")))) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(hblk), "handler")) ||
		alHas(instTgts, hname) ||
		(ps == nil)) {
		return nil
	} else {
		pp := xaAirR2uPartPreds(ps, hbid, idom, nb, nil, nil)
		exts := alHead(pp)
		lats := alTail(pp)
		if ((exts == nil) || pairp(alTail(exts)) || (lats == nil)) {
			return nil
		} else {
			preBid := alHead(exts)
			pblk := alVecRef(blocks, preBid)
			ptm := xaAirBlkTerm(pblk)
			lsetRaw := xaAirR2uBfs(lats, hbid, predsM, idom, nb, alPut(map[any]any{}, hbid, true))
			htm := xaAirBlkTerm(hblk)
			htas := func() any { if (htm == nil) { return nil }; return xaAirTermArgs(htm) }()
			blkidx := xaAirFnBlkidx(fn)
			hexit := func() any {
				if ((!(lsetRaw == nil)) &&
					(!(htm == nil)) &&
					alEqual(alStr(xaAirTermOp(htm)), "br") &&
					(xaListLen(htas) >= 3) &&
					alEq(xaAirVOpTag(nth(1, htas)), alSym("blk-ref")) &&
					alEq(xaAirVOpTag(nth(2, htas)), alSym("blk-ref"))) {
					tb := alGet(blkidx, xaAirVOpArg1(nth(1, htas)))
					fb := alGet(blkidx, xaAirVOpArg1(nth(2, htas)))
					if ((!(tb == nil)) && (!(alHas(lsetRaw, tb)))) {
						return tb
					} else if ((!(fb == nil)) && (!(alHas(lsetRaw, fb)))) {
						return fb
					} else {
						return -1
					}
				} else {
					return -1
				}
			}()
			lset0 := func() any { if (lsetRaw == nil) { return nil }; return xaAirR2uAddExits(blocks, 0, nb, hbid, hexit, predsM, idom, lsetRaw) }()
			heBlk := func() any { if (hexit >= 0) { return alVecRef(blocks, hexit) }; return nil }()
			heOk := ((!(heBlk == nil)) &&
				alEqual(xaListLen(alGet(predsM, hexit)), 1) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(heBlk), "handler")))) &&
				(!(alHas(instTgts, alStr(xaAirBlkName(heBlk))))) &&
				((lset0 == nil) || (!(alTruthy(xaAirR2uHeReentersP(heBlk, lset0, blkidx))))))
			escSet := func() any { if ((!(lset0 == nil)) && alTruthy(heOk)) { return alPut(lset0, hexit, true) }; return lset0 }()
			if ((lset0 == nil) ||
				(ptm == nil) ||
				(!(alEqual(alStr(xaAirTermOp(ptm)), "jump"))) ||
				(!(xaAirTermAttrs(htm) == nil))) {
				return nil
			} else {
				lbids := mapKeys(lset0)
				ck := xaAirR2uCheckBody(lbids, hbid, blocks, predsM, lset0, instTgts, 0, 0, map[any]any{})
				if (ck == nil) {
					return nil
				} else {
					nins := nth(0, ck)
					ninner := nth(1, ck)
					defset := nth(2, ck)
					heClone := alAnd(
						heOk,
						func() any {
							return (!(alTruthy(xaAirR2uNoEsc(blocks, hexit, alWrap((hexit + 1)), map[any]any{}, defset))))
						},
					)
					escSet1 := func() any { if alTruthy(heClone) { return escSet }; return lset0 }()
					maxT := func() any {
						if (ninner == 0) {
							return 8
						} else if (ninner <= 2) {
							return 4
						} else {
							return 0
						}
					}()
					szOk := alAnd(
						(maxT > 0),
						func() any {
							return func() any { if (ninner == 0) { return ((xaListLen(lbids) <= 12) && (nins <= 52)) }; return ((xaListLen(lbids) <= 22) && (nins <= 205)) }()
						},
					)
					if ((!alTruthy(szOk)) ||
						(!(alTruthy(xaAirR2uNoEsc(blocks, 0, nb, escSet1, defset)))) ||
						(!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, defset))))) {
						return nil
					} else {
						return xaAirR2uMatchIv(fn, blocks, hbid, preBid, lbids, lset0, defset, maxT, defM, vt)
					}
				}
			}
		}
	}
}

// local
func xaAirR2uLsetNames(lbids any, blocks any, m any) any {
	if (lbids == nil) {
		return m
	} else {
		return xaAirR2uLsetNames(
			alTail(lbids),
			blocks,
			alPut(m, alStr(xaAirBlkName(alVecRef(blocks, alHead(lbids)))), true),
		)
	}
}

// local
func xaAirR2uPickBase(vkeys any, bkeys any, vt any, bi any, k int64, trip int64) any {
	pfx := alCat("_u", alCat(alStr(k), "_"))
	if alTruthy(xaAirR2uBaseFreeP(0, alWrap((trip + 1)), pfx, vkeys, bkeys, vt, bi)) {
		return pfx
	} else {
		return xaAirR2uPickBase(vkeys, bkeys, vt, bi, alWrap((k + 1)), trip)
	}
}

// local
func xaAirR2uBaseFreeP(j int64, lim int64, pfx any, vkeys any, bkeys any, vt any, bi any) any {
	if (j >= lim) {
		return true
	} else {
		sfx := alCat(pfx, alStr(j))
		if (alTruthy(xaAirR2SfxFreeP(vkeys, sfx, vt)) && alTruthy(xaAirR2SfxFreeP(bkeys, sfx, bi))) {
			return xaAirR2uBaseFreeP(alWrap((j + 1)), lim, pfx, vkeys, bkeys, vt, bi)
		} else {
			return nil
		}
	}
}

func xaAirR2uEmit(fn any, blocks any, hbid int64, preBid int64, lbids any, lset any, defset any, trip int64, pos int64, ic any, stp int64, ivBits any, exitOnTrue any, hexit int64, vt any) any {
	nb := alLen(blocks)
	bi := xaAirFnBlkidx(fn)
	hblk := alVecRef(blocks, hbid)
	hname := alStr(xaAirBlkName(hblk))
	pblk := alVecRef(blocks, preBid)
	ptm := xaAirBlkTerm(pblk)
	lsetN := xaAirR2uLsetNames(lbids, blocks, map[any]any{})
	heBlk := func() any { if ((hexit >= 0) && (!(alHas(lset, hexit)))) { return alVecRef(blocks, hexit) }; return nil }()
	heCloneP := ((!(heBlk == nil)) &&
		(!(alTruthy(xaAirR2uNoEsc(blocks, hexit, alWrap((hexit + 1)), map[any]any{}, defset)))))
	defkeys := mapKeys(defset)
	pfx := xaAirR2uPickBase(defkeys, mapKeys(lsetN), vt, bi, hbid, trip)
	tsfx := alCat(pfx, alStr(trip))
	h0Nm := alCat(hname, alCat(pfx, "0"))
	htNm := alCat(hname, tsfx)
	pinP := (!(alHead(ic) == nil))
	clones := xaAirR2uCloneAll(
		0,
		trip,
		lbids,
		hbid,
		blocks,
		hname,
		lsetN,
		defkeys,
		pfx,
		exitOnTrue,
		ivBits,
		alTail(ic),
		stp,
		pinP,
		nil,
	)
	vrenT := xaAirR2uBuildVren(defkeys, tsfx, map[any]any{})
	htTas := xaAirR2uRenOps(xaAirTermArgs(xaAirBlkTerm(hblk)), vrenT, lsetN, hname, htNm, tsfx, nil)
	htNtm := xaAirMkTerm(
		"jump",
		[]any{func() any { if alTruthy(exitOnTrue) { return nth(1, htTas) }; return nth(2, htTas) }()},
		xaAirTermSrc(xaAirBlkTerm(hblk)),
		nil,
	)
	htBlk := xaAirMkBlk(
		-1,
		htNm,
		xaAirR2uRenDsts(xaAirBlkParams(hblk), vrenT, nil),
		xaAirR2uRenInsts(
			xaAirBlkInsts(hblk),
			0,
			alLen(xaAirBlkInsts(hblk)),
			vrenT,
			lsetN,
			hname,
			htNm,
			tsfx,
			nil,
		),
		htNtm,
		xaAirR2uStripLh(xaAirBlkAttrs(hblk), nil),
	)
	heCl := func() any {
		if (!alTruthy(heCloneP)) {
			return nil
		} else {
			heIs := xaAirR2uRenHeInsts(xaAirBlkInsts(heBlk), 0, alLen(xaAirBlkInsts(heBlk)), vrenT, nil)
			heTm := xaAirBlkTerm(heBlk)
			heNtm := func() any {
				if (heTm == nil) {
					return nil
				} else {
					return xaAirMkTerm(
						xaAirTermOp(heTm),
						xaAirR2uRenOps(xaAirTermArgs(heTm), vrenT, map[any]any{}, "", "", "", nil),
						xaAirTermSrc(heTm),
						xaAirTermAttrs(heTm),
					)
				}
			}()
			return []any{xaAirMkBlk(-1, xaAirBlkName(heBlk), xaAirBlkParams(heBlk), heIs, heNtm, xaAirBlkAttrs(heBlk))}
		}
	}()
	needHc := alEq(alHead(ic), alSym("range"))
	hcNm := func() any { if alTruthy(needHc) { return xaAirOptLoopFreshBlk("_r2u_c", "", hbid, vt, map[any]any{}) }; return nil }()
	pinsts := func() any {
		if alTruthy(needHc) {
			kv := alShr(alTail(ic), 3)
			return xaAirListToVec(
				xaAppendFast(
					reverse(xaAirOptGvnPrefix(xaAirBlkInsts(pblk), 0, alLen(xaAirBlkInsts(pblk)), nil)),
					[]any{
						xaAirMkInst(
							[]any{[]any{hcNm, "val"}},
							"h.const",
							[]any{[]any{alSym("imm-i"), kv}},
							[]any{"fix", []any{"range", kv, kv}},
							nil,
							nil,
						),
					},
				),
			)
		} else {
			return xaAirBlkInsts(pblk)
		}
	}()
	pBref := alHead(xaAirTermArgs(ptm))
	pArgs := func() any { if alTruthy(needHc) { return xaAirUivSetNth(nth(2, pBref), pos, []any{alSym("var"), hcNm}, nil) }; return nth(2, pBref) }()
	npblk := xaAirMkBlk(
		preBid,
		xaAirBlkName(pblk),
		xaAirBlkParams(pblk),
		pinsts,
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), h0Nm, pArgs}},
			xaAirTermSrc(ptm),
			xaAirTermAttrs(ptm),
		),
		xaAirBlkAttrs(pblk),
	)
	dropM := func() any { if alTruthy(heCloneP) { return alPut(lset, hexit, true) }; return lset }()
	blks1 := xaAirR2uKeepBlks(blocks, 0, nb, preBid, npblk, dropM, nil)
	blks2 := xaAirOptLAppendBlks(blks1, 0, alLen(blks1), xaAppendFast(clones, alCons(htBlk, heCl)), nil)
	return xaAirOptLFnCore(xaAirOptLAlgFoldFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn, blks2))))
}

// local
func xaAirR2uKeepBlks(blocks []any, b int64, nb int64, preBid int64, npblk any, dropM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		if (b == preBid) {
			return xaAirR2uKeepBlks(blocks, alWrap((b + 1)), nb, preBid, npblk, dropM, alCons(npblk, acc))
		} else if alHas(dropM, b) {
			return xaAirR2uKeepBlks(blocks, alWrap((b + 1)), nb, preBid, npblk, dropM, acc)
		} else {
			return xaAirR2uKeepBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				preBid,
				npblk,
				dropM,
				alCons(alVecRef(blocks, b), acc),
			)
		}
	}
}

// Constant-offset `v.load`/`v.store` & `l.load`/`l.store` forwarding + self-store DSE.
// Caps store->load forwarding distance at `<= 160` insts on large blocks (`> 64` insts) to avoid extending live ranges across hundreds of FP ops and causing XMM stack spills.
// local
func xaAirR2mFwdInsts(insts []any, i int64, n int64, vt any, ents any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			subM,
			chg,
		}
	} else {
		ins0 := alVecRef(insts, i)
		ins := func() any {
			if (alLen(subM) == 0) {
				return ins0
			} else {
				return xaAirMkInst(
					xaAirInstDsts(ins0),
					xaAirInstOp(ins0),
					xaAirOptSubstOps(xaAirInstArgs(ins0), subM, nil),
					xaAirInstFacts(ins0),
					xaAirInstSrc(ins0),
					xaAirInstAttrs(ins0),
				)
			}
		}()
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if ((alEqual(op, "l.load") || alEqual(op, "v.load")) &&
			(xaListLen(as) == 3) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
			(xaAirVOpArg1(nth(2, as)) >= 0)) {
			ty0 := xaAirVOpArg1(nth(0, as))
			tk := xaAirR2mTyKey(ty0)
			sz := xaAirR2mTySz(ty0)
			base := xaAirVOpArg1(nth(1, as))
			d := xaAirVOpArg1(nth(2, as))
			hit := func() any { if (sz > 0) { return xaAirR2mFind(ents, base, tk, d) }; return nil }()
			distOk := alAnd(
				(!(hit == nil)),
				func() any {
					return alOr(
						(n <= 64),
						func() any {
							return func() any {
								hp := nth(6, hit)
								return (numberp(hp) && (alWrap((i - hp)) <= 160))
							}()
						},
					)
				},
			)
			hitOk := alAnd(
				distOk,
				func() any {
					return alOr(
						alEq(nth(5, hit), alSym("ld")),
						func() any {
							return alAnd(
								((sz == 8) || (sz == 16)),
								func() any {
									return xaAirTypeEqP(xaAirVOpType(nth(4, hit), vt), xaAirVDstType(alHead(ds)))
								},
							)
						},
					)
				},
			)
			if alTruthy(hitOk) {
				return xaAirR2mFwdInsts(
					insts,
					alWrap((i + 1)),
					n,
					vt,
					ents,
					alPut(subM, xaAirVDstName(alHead(ds)), nth(4, hit)),
					acc,
					true,
				)
			} else {
				e1 := func() any { if ((n <= 40) && (sz > 0)) { return alCons([]any{base, tk, d, sz, []any{alSym("var"), xaAirVDstName(alHead(ds))}, alSym("ld"), i}, ents) }; return ents }()
				return xaAirR2mFwdInsts(insts, alWrap((i + 1)), n, vt, e1, subM, alCons(ins, acc), chg)
			}
		} else if ((alEqual(op, "l.store") || alEqual(op, "v.store")) &&
			(xaListLen(as) == 4) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
			(xaAirVOpArg1(nth(2, as)) >= 0)) {
			ty0 := xaAirVOpArg1(nth(0, as))
			tk := xaAirR2mTyKey(ty0)
			sz := xaAirR2mTySz(ty0)
			base := xaAirVOpArg1(nth(1, as))
			d := xaAirVOpArg1(nth(2, as))
			val := nth(3, as)
			cur := func() any { if (sz > 0) { return xaAirR2mFind(ents, base, tk, d) }; return nil }()
			if (sz <= 0) {
				return xaAirR2mFwdInsts(insts, alWrap((i + 1)), n, vt, nil, subM, alCons(ins, acc), chg)
			} else if ((!(cur == nil)) && alEq(nth(5, cur), alSym("st")) && alEqual(nth(4, cur), val)) {
				return xaAirR2mFwdInsts(insts, alWrap((i + 1)), n, vt, ents, subM, acc, true)
			} else {
				e1 := func() any { if alEq(xaAirVOpTag(val), alSym("var")) { return alCons([]any{base, tk, d, sz, val, alSym("st"), i}, xaAirR2mKill(ents, base, d, sz, nil)) }; return xaAirR2mKill(ents, base, d, sz, nil) }()
				return xaAirR2mFwdInsts(insts, alWrap((i + 1)), n, vt, e1, subM, alCons(ins, acc), chg)
			}
		} else if (alEqual(op, "l.loadx") ||
			alEqual(op, "l.val.bits") ||
			alEqual(op, "l.fix.word") ||
			alEqual(op, "l.bitcast") ||
			alEqual(op, "l.fadd") ||
			alEqual(op, "l.fsub") ||
			alEqual(op, "l.fmul") ||
			alEqual(op, "l.fdiv") ||
			alEqual(op, "l.fsqrt") ||
			alEqual(op, "l.ffloor") ||
			alEqual(op, "l.fceil") ||
			alEqual(op, "l.ftrunc") ||
			alEqual(op, "v.add") ||
			alEqual(op, "v.sub") ||
			alEqual(op, "v.mul") ||
			alEqual(op, "v.div") ||
			alEqual(op, "v.sqrt") ||
			alEqual(op, "v.broadcast") ||
			alEqual(op, "v.pack") ||
			alEqual(op, "v.packh") ||
			alEqual(op, "v.extract") ||
			alEqual(op, "l.add") ||
			alEqual(op, "l.sub") ||
			alEqual(op, "l.mul") ||
			alEqual(op, "l.sar") ||
			alEqual(op, "l.shl") ||
			alEqual(op, "l.sext") ||
			alEqual(op, "l.zext") ||
			alEqual(op, "l.trunc") ||
			alEqual(op, "l.and") ||
			alEqual(op, "l.or") ||
			alEqual(op, "l.xor") ||
			alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "l.lt") ||
			alEqual(op, "l.le") ||
			alEqual(op, "l.gt") ||
			alEqual(op, "l.ge") ||
			alEqual(op, "l.ult") ||
			alEqual(op, "l.ule") ||
			alEqual(op, "l.select") ||
			alEqual(op, "h.const")) {
			return xaAirR2mFwdInsts(insts, alWrap((i + 1)), n, vt, ents, subM, alCons(ins, acc), chg)
		} else {
			return xaAirR2mFwdInsts(insts, alWrap((i + 1)), n, vt, nil, subM, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR2mDseInsts(insts []any, i int64, liveSt any, acc any, chg any) any {
	if (i < 0) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(acc) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if ((alEqual(op, "l.store") || alEqual(op, "v.store")) &&
			(xaListLen(as) == 4) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as)))) &&
			(xaAirVOpArg1(nth(2, as)) >= 0)) {
			ty0 := xaAirVOpArg1(nth(0, as))
			tk := xaAirR2mTyKey(ty0)
			sz := xaAirR2mTySz(ty0)
			base := xaAirVOpArg1(nth(1, as))
			d := xaAirVOpArg1(nth(2, as))
			if (sz <= 0) {
				return xaAirR2mDseInsts(insts, alWrap((i - 1)), nil, alCons(ins, acc), chg)
			} else if (!(xaAirR2mFind(liveSt, base, tk, d) == nil)) {
				return xaAirR2mDseInsts(insts, alWrap((i - 1)), liveSt, acc, true)
			} else {
				return xaAirR2mDseInsts(
					insts,
					alWrap((i - 1)),
					alCons([]any{base, tk, d, sz, true}, xaAirR2mKill(liveSt, base, d, sz, nil)),
					alCons(ins, acc),
					chg,
				)
			}
		} else if ((alEqual(op, "l.load") || alEqual(op, "v.load")) &&
			(xaListLen(as) == 3) &&
			(xaAirInstAttrs(ins) == nil) &&
			(xaAirInstFacts(ins) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2, as))))) {
			sz := xaAirR2mTySz(xaAirVOpArg1(nth(0, as)))
			base := xaAirVOpArg1(nth(1, as))
			d := xaAirVOpArg1(nth(2, as))
			return xaAirR2mDseInsts(
				insts,
				alWrap((i - 1)),
				func() any { if (sz > 0) { return xaAirR2mKill(liveSt, base, d, sz, nil) }; return nil }(),
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(op, "l.val.bits") ||
			alEqual(op, "l.fix.word") ||
			alEqual(op, "l.bitcast") ||
			alEqual(op, "l.fadd") ||
			alEqual(op, "l.fsub") ||
			alEqual(op, "l.fmul") ||
			alEqual(op, "l.fdiv") ||
			alEqual(op, "l.fsqrt") ||
			alEqual(op, "l.ffloor") ||
			alEqual(op, "l.fceil") ||
			alEqual(op, "l.ftrunc") ||
			alEqual(op, "v.add") ||
			alEqual(op, "v.sub") ||
			alEqual(op, "v.mul") ||
			alEqual(op, "v.div") ||
			alEqual(op, "v.sqrt") ||
			alEqual(op, "v.broadcast") ||
			alEqual(op, "v.pack") ||
			alEqual(op, "v.packh") ||
			alEqual(op, "v.extract") ||
			alEqual(op, "l.add") ||
			alEqual(op, "l.sub") ||
			alEqual(op, "l.mul") ||
			alEqual(op, "l.sar") ||
			alEqual(op, "l.shl") ||
			alEqual(op, "l.sext") ||
			alEqual(op, "l.zext") ||
			alEqual(op, "l.trunc") ||
			alEqual(op, "l.and") ||
			alEqual(op, "l.or") ||
			alEqual(op, "l.xor") ||
			alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "l.lt") ||
			alEqual(op, "l.le") ||
			alEqual(op, "l.gt") ||
			alEqual(op, "l.ge") ||
			alEqual(op, "l.ult") ||
			alEqual(op, "l.ule") ||
			alEqual(op, "l.select") ||
			alEqual(op, "h.const")) {
			return xaAirR2mDseInsts(insts, alWrap((i - 1)), liveSt, alCons(ins, acc), chg)
		} else {
			return xaAirR2mDseInsts(insts, alWrap((i - 1)), nil, alCons(ins, acc), chg)
		}
	}
}

// local
func xaAirR2mBlks(blocks []any, b int64, nb int64, vt any, subM any, acc any, chg any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), subM, chg}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		fr := xaAirR2mFwdInsts(iv, 0, alLen(iv), vt, nil, map[any]any{}, nil, nil)
		dr := xaAirR2mDseInsts(nth(0, fr), alWrap((alLen(nth(0, fr)) - 1)), nil, nil, nil)
		bchg := alOr(nth(2, fr), func() any { return alTail(dr) })
		nblk := func() any {
			if alTruthy(bchg) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(dr),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		sm1 := func() any { if (alLen(nth(1, fr)) == 0) { return subM }; return xaAirR2mMergeMap(mapKeys(nth(1, fr)), nth(1, fr), subM) }()
		return xaAirR2mBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			vt,
			sm1,
			alCons(nblk, acc),
			alOr(chg, func() any { return bchg }),
		)
	}
}

func xaAirR2mMergeMap(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		return xaAirR2mMergeMap(alTail(ks), src, alPut(dst, alHead(ks), alGet(src, alHead(ks))))
	}
}

func xaAirOptR2MemfwdFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		vt := xaAirFnValtbl(fn)
		r := xaAirR2mBlks(blocks, 0, nb, vt, map[any]any{}, nil, nil)
		if (!(alTruthy(nth(2, r)))) {
			return fn
		} else {
			blks1 := nth(0, r)
			sm0 := nth(1, r)
			n0 := alLen(sm0)
			sm := func() any { if (n0 == 0) { return sm0 }; return xaAirR2mFlatten(mapKeys(sm0), sm0, alWrap((n0 + 2)), map[any]any{}) }()
			if ((sm == nil) || ((alLen(sm) > 0) && (!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, sm)))))) {
				return fn
			} else {
				blks2 := func() any { if (alLen(sm) == 0) { return blks1 }; return xaAirOptApplySubstBlks(blks1, 0, nb, sm, nil) }()
				return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, blks2))
			}
		}
	}
}

func xaAirR2jBindParams(ps any, args any, sm any) any {
	if ((ps == nil) || (args == nil)) {
		return sm
	} else {
		return xaAirR2jBindParams(
			alTail(ps),
			alTail(args),
			alPut(sm, xaAirVParamName(alHead(ps)), alHead(args)),
		)
	}
}

// Preserve `handler`, `loop-header`, `lv-avx2`, `lv-wdisp`, `pwf-cold`, `cold` (unless `cur-cold`), and `lv-wfh`
// whenever the function has any `lv-wdisp` ACR-revocable dispatch block; allow benign unrolled metadata attrs.
// local
func xaAirR2jAttrsOkP(tat any, curCold any, hasWdisp any) any {
	if (tat == nil) {
		return true
	} else if alTruthy(func() any {
		s := alStr(func() any { if pairp(alHead(tat)) { return alHead(alHead(tat)) }; return alHead(tat) }())
		return alOr(
			alEqual(s, "r3wg-done"),
			func() any {
				return alOr(
					alEqual(s, "lv-bce-fh"),
					func() any {
						return alOr(
							alAnd(curCold, func() any { return alEqual(s, "cold") }),
							func() any {
								return ((!alTruthy(hasWdisp)) && alEqual(s, "lv-wfh"))
							},
						)
					},
				)
			},
		)
	}()) {
		return xaAirR2jAttrsOkP(alTail(tat), curCold, hasWdisp)
	} else {
		return nil
	}
}

// local
func xaAirR2jHasWdispP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "lv-wdisp")) {
		return true
	} else {
		return xaAirR2jHasWdispP(blocks, alWrap((b + 1)), nb)
	}
}

// Find a single-pred jump target `tid` safe to merge into `b`, preserving target block attributes (`lv-avx2`, `cold`, etc.).
// local
func xaAirR2jFind(blocks []any, b int64, nb int64, blkidx any, predCnt any, instTgts any, frefs any, maxBi int64, hasWdisp any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "jump"))) || (!(xaAirTermAttrs(tm) == nil))) {
			return xaAirR2jFind(blocks, alWrap((b + 1)), nb, blkidx, predCnt, instTgts, frefs, maxBi, hasWdisp)
		} else {
			tas := xaAirTermArgs(tm)
			bref := func() any { if (pairp(tas) && (alTail(tas) == nil) && alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref"))) { return alHead(tas) }; return nil }()
			tnm := func() any { if (bref == nil) { return nil }; return alStr(xaAirVOpArg1(bref)) }()
			tid := func() any { if (tnm == nil) { return nil }; return alGet(blkidx, tnm) }()
			if ((tid == nil) ||
				(tid == 0) ||
				(tid == b) ||
				(!(alEqual(alGet(predCnt, tid), 1))) ||
				alHas(instTgts, tnm)) {
				return xaAirR2jFind(blocks, alWrap((b + 1)), nb, blkidx, predCnt, instTgts, frefs, maxBi, hasWdisp)
			} else {
				tblk := alVecRef(blocks, tid)
				tat := xaAirBlkAttrs(tblk)
				tps := xaAirBlkParams(tblk)
				if ((!(alTruthy(xaAirR2jAttrsOkP(tat, xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"), hasWdisp)))) ||
					alTruthy(xaAirOptLScStartsPinnedP(xaAirBlkInsts(tblk))) ||
					((maxBi >= 0) && (alLen(xaAirBlkInsts(tblk)) > maxBi)) ||
					(!(xaListLen(tps) == xaListLen(nth(2, bref)))) ||
					(!(alTruthy(xaAirR2NoFrefsP(mapKeys(xaAirOptLoopDset(tps, map[any]any{})), frefs))))) {
					return xaAirR2jFind(blocks, alWrap((b + 1)), nb, blkidx, predCnt, instTgts, frefs, maxBi, hasWdisp)
				} else {
					return []any{b, tid, nth(2, bref)}
				}
			}
		}
	}
}

// local
func xaAirR2jApply(fn any, blocks []any, nb int64, hit any) any {
	aid := nth(0, hit)
	bid := nth(1, hit)
	eargs := nth(2, hit)
	ablk := alVecRef(blocks, aid)
	bblk := alVecRef(blocks, bid)
	sm := xaAirR2jBindParams(xaAirBlkParams(bblk), eargs, map[any]any{})
	ai := xaAirBlkInsts(ablk)
	bi := xaAirBlkInsts(bblk)
	comb := xaAirListToVec(
		xaAppendFast(
			reverse(xaAirOptGvnPrefix(ai, 0, alLen(ai), nil)),
			reverse(xaAirOptGvnPrefix(bi, 0, alLen(bi), nil)),
		),
	)
	nablk := xaAirMkBlk(
		aid,
		xaAirBlkName(ablk),
		xaAirBlkParams(ablk),
		comb,
		xaAirBlkTerm(bblk),
		xaAirBlkAttrs(ablk),
	)
	blks1 := xaAirR2uKeepBlks(blocks, 0, nb, aid, nablk, alPut(map[any]any{}, bid, true), nil)
	blks2 := func() any { if (alLen(sm) == 0) { return blks1 }; return xaAirOptApplySubstBlks(blks1, 0, alLen(blks1), sm, nil) }()
	return xaAirOptRebuildFn(fn, blks2)
}

func xaAirR2jLoopEx(fn any, rem int64, maxBi int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 2) {
			return fn
		} else {
			blkidx := xaAirFnBlkidx(fn)
			predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
			instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			frefs := xaAirUivFactRefs(fn, blocks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
			hasWdisp := xaAirR2jHasWdispP(blocks, 0, nb)
			hit := xaAirR2jFind(blocks, 0, nb, blkidx, predCnt, instTgts, frefs, maxBi, hasWdisp)
			if (hit == nil) {
				return fn
			} else {
				return xaAirR2jLoopEx(xaAirR2jApply(fn, blocks, nb, hit), alWrap((rem - 1)), maxBi)
			}
		}
	}
}

func xaAirR2jLoop(fn any, rem int64) any {
	return xaAirR2jLoopEx(fn, rem, -1)
}

// Recognize a self-recursive call/alloc-free leaf base case at entry (stores allowed; cloned faithfully):
//   entry -> [optional cold-trap-guarded fallthrough b1] -> br (l.eq (l.val.bits p_k) (i C)) base_blk rec_blk
// where `base_blk` is call/alloc-free (<= 6 insts) ending in `(ret rv)`.
// local
func xaAirR2rlPureInstsP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		if (alTruthy(xaAirVAnyCallOpP(op)) ||
			alEqual(op, "h.refine") ||
			alEqual(op, "l.alloc") ||
			alEqual(op, "l.alloc.clo") ||
			alEqual(op, "h.arena.enter") ||
			alEqual(op, "h.arena.exit") ||
			alEqual(op, "h.catch.enter") ||
			alEqual(op, "h.catch.exit")) {
			return nil
		} else {
			return xaAirR2rlPureInstsP(insts, alWrap((i + 1)), n)
		}
	}
}

func xaAirR2rlColdTrapP(blk any) any {
	tm := xaAirBlkTerm(blk)
	return ((!(tm == nil)) &&
		(alEqual(alStr(xaAirTermOp(tm)), "trap") || alEqual(alStr(xaAirTermOp(tm)), "unreachable")) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))))
}

// local
func xaAirR2rlBlkPlainP(blk any, instTgts any) any {
	at := xaAirBlkAttrs(blk)
	return ((!(alTruthy(xaAirVHasAttrP(at, "handler")))) &&
		(!(alTruthy(xaAirVHasAttrP(at, "loop-header")))) &&
		(!(alHas(instTgts, alStr(xaAirBlkName(blk))))))
}

// local
func xaAirR2rlMatchBase(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	if ((nb < 4) ||
		(!(xaListLen(xaAirFnRets(fn)) == 1)) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wproof-body"))) {
		return nil
	} else {
		instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
		b0 := alVecRef(blocks, 0)
		tm0 := xaAirBlkTerm(b0)
		i0 := xaAirBlkInsts(b0)
		if ((tm0 == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm0)), "br"))) ||
			(!(xaAirTermAttrs(tm0) == nil)) ||
			(!(alTruthy(xaAirR2rlBlkPlainP(b0, instTgts)))) ||
			(!(alTruthy(xaAirR2rlPureInstsP(i0, 0, alLen(i0))))) ||
			(alLen(i0) > 8)) {
			return nil
		} else {
			tas0 := xaAirTermArgs(tm0)
			t0 := func() any { if ((xaListLen(tas0) >= 3) && alEq(xaAirVOpTag(nth(1, tas0)), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(nth(1, tas0))) }; return nil }()
			f0 := func() any { if ((xaListLen(tas0) >= 3) && alEq(xaAirVOpTag(nth(2, tas0)), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(nth(2, tas0))) }; return nil }()
			step1 := func() any {
				if ((!(t0 == nil)) &&
					(!(f0 == nil)) &&
					alTruthy(xaAirR2rlColdTrapP(alVecRef(blocks, f0))) &&
					(nth(2, nth(1, tas0)) == nil) &&
					(nth(2, nth(2, tas0)) == nil)) {
					return []any{t0, f0, true}
				} else if ((!(t0 == nil)) &&
					(!(f0 == nil)) &&
					alTruthy(xaAirR2rlColdTrapP(alVecRef(blocks, t0))) &&
					(nth(2, nth(1, tas0)) == nil) &&
					(nth(2, nth(2, tas0)) == nil)) {
					return []any{f0, t0, nil}
				} else {
					return nil
				}
			}()
			chkBid := func() any { if (step1 == nil) { return 0 }; return nth(0, step1) }()
			trapBid := func() any { if (step1 == nil) { return -1 }; return nth(1, step1) }()
			bchk := alVecRef(blocks, chkBid)
			ichk := xaAirBlkInsts(bchk)
			tmc := xaAirBlkTerm(bchk)
			if ((tmc == nil) ||
				(!(alEqual(alStr(xaAirTermOp(tmc)), "br"))) ||
				(!(xaAirTermAttrs(tmc) == nil)) ||
				(!(alTruthy(xaAirR2rlBlkPlainP(bchk, instTgts)))) ||
				((trapBid >= 0) && alHas(instTgts, alStr(xaAirBlkName(alVecRef(blocks, trapBid))))) ||
				(!(alTruthy(xaAirR2rlPureInstsP(ichk, 0, alLen(ichk))))) ||
				(alLen(ichk) > 8)) {
				return nil
			} else {
				tasc := xaAirTermArgs(tmc)
				nc := alLen(ichk)
				cins := func() any { if (nc >= 1) { return alVecRef(ichk, alWrap((nc - 1))) }; return nil }()
				cop := func() any { if (cins == nil) { return "" }; return alStr(xaAirInstOp(cins)) }()
				cas := func() any { if (cins == nil) { return nil }; return xaAirInstArgs(cins) }()
				condOk := ((!(cins == nil)) &&
					(alEqual(cop, "l.eq") || alEqual(cop, "l.ne")) &&
					(xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
					alEq(xaAirVOpTag(nth(0, tasc)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, tasc)), xaAirVDstName(alHead(xaAirInstDsts(cins)))))
				baseRef := func() any { if (!alTruthy(condOk)) { return nil }; return func() any { if alEqual(cop, "l.eq") { return nth(1, tasc) }; return nth(2, tasc) }() }()
				baseId := func() any {
					if ((!(baseRef == nil)) &&
						alEq(xaAirVOpTag(baseRef), alSym("blk-ref")) &&
						(nth(2, baseRef) == nil)) {
						return alGet(blkidx, xaAirVOpArg1(baseRef))
					} else {
						return nil
					}
				}()
				bbase := func() any { if (baseId == nil) { return nil }; return alVecRef(blocks, baseId) }()
				tmb := func() any { if (bbase == nil) { return nil }; return xaAirBlkTerm(bbase) }()
				rv := func() any {
					if ((!(tmb == nil)) &&
						alEqual(alStr(xaAirTermOp(tmb)), "ret") &&
						(xaAirTermAttrs(tmb) == nil) &&
						alTruthy(xaAirR2rlBlkPlainP(bbase, instTgts)) &&
						(xaListLen(xaAirTermArgs(tmb)) == 1) &&
						alTruthy(xaAirR2rlPureInstsP(xaAirBlkInsts(bbase), 0, alLen(xaAirBlkInsts(bbase)))) &&
						(alLen(xaAirBlkInsts(bbase)) <= 6)) {
						return alHead(xaAirTermArgs(tmb))
					} else {
						return nil
					}
				}()
				vbP := ((!(rv == nil)) &&
					(!(alTruthy(xaAirR2rlIsParamP(xaAirVOpArg1(nth(0, cas)), xaAirBlkParams(b0))))))
				pidx := func() any { if (rv == nil) { return -1 }; return xaAirR2rlParamOf(xaAirVOpArg1(nth(0, cas)), xaAirBlkParams(b0), i0, ichk, 0) }()
				if (pidx < 0) {
					return nil
				} else {
					return []any{
						pidx,
						xaAirVOpArg1(nth(1, cas)),
						chkBid,
						trapBid,
						baseId,
						rv,
						func() any { if (step1 == nil) { return nil }; return nth(2, step1) }(),
						vbP,
					}
				}
			}
		}
	}
}

// local
func xaAirR2rlIsParamP(vnm any, ps any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(xaAirVParamName(alHead(ps)), vnm) {
		return true
	} else {
		return xaAirR2rlIsParamP(vnm, alTail(ps))
	}
}

func xaAirR2rlParamOf(vnm any, ps any, i0 any, ichk any, i int64) int64 {
	if (ps == nil) {
		return -1
	} else {
		pn := xaAirVParamName(alHead(ps))
		if (alEqual(pn, vnm) ||
			alEqual(xaAirUivFindVbits(i0, 0, alLen(i0), pn), vnm) ||
			alEqual(xaAirUivFindVbits(ichk, 0, alLen(ichk), pn), vnm)) {
			return i
		} else {
			return xaAirR2rlParamOf(vnm, alTail(ps), i0, ichk, alWrap((i + 1)))
		}
	}
}

func xaAirR2rlNoRegP(iv []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(iv, i)))
		if (((alLen(op) >= 8) && alTruthy(stringEqAt(op, 0, "h.catch."))) ||
			((alLen(op) >= 8) && alTruthy(stringEqAt(op, 0, "h.arena.")))) {
			return nil
		} else {
			return xaAirR2rlNoRegP(iv, alWrap((i + 1)), n)
		}
	}
}

// local
func xaAirR2rlFindInst(insts []any, i int64, n int64, fname any, np int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(as))), fname) &&
			(xaListLen(alTail(as)) == np)) {
			return []any{i, ins}
		} else {
			return xaAirR2rlFindInst(insts, alWrap((i + 1)), n, fname, np)
		}
	}
}

// local
func xaAirR2rlFindSite(blocks []any, b int64, lim int64, fname any, np int64, skipM any, instTgts any) any {
	if (b >= lim) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		if (alHas(skipM, b) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
			alHas(instTgts, alStr(xaAirBlkName(blk))) ||
			(!(alTruthy(xaAirR2rlNoRegP(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk))))))) {
			return xaAirR2rlFindSite(blocks, alWrap((b + 1)), lim, fname, np, skipM, instTgts)
		} else {
			iv := xaAirBlkInsts(blk)
			hit := xaAirR2rlFindInst(iv, 0, alLen(iv), fname, np)
			if (hit == nil) {
				return xaAirR2rlFindSite(blocks, alWrap((b + 1)), lim, fname, np, skipM, instTgts)
			} else {
				return alCons(b, hit)
			}
		}
	}
}

// Inline the matched leaf base case at self-call site `(bid idx call-ins)` in `fn`.
// local
func xaAirR2rlApply(fn any, spec any, site any, seq int64) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	vt := xaAirFnValtbl(fn)
	bi := xaAirFnBlkidx(fn)
	pidx := nth(0, spec)
	kval := nth(1, spec)
	chkBid := nth(2, spec)
	trapBid := nth(3, spec)
	baseId := nth(4, spec)
	rv := nth(5, spec)
	tIsChk := nth(6, spec)
	vbP := nth(7, spec)
	bid := nth(0, site)
	idx := nth(1, site)
	cins := nth(2, site)
	cdst := alHead(xaAirInstDsts(cins))
	rty := xaAirVDstType(cdst)
	cargs := alTail(xaAirInstArgs(cins))
	blk := alVecRef(blocks, bid)
	iv := xaAirBlkInsts(blk)
	ni := alLen(iv)
	b0 := alVecRef(blocks, 0)
	bchk := alVecRef(blocks, chkBid)
	bbase := alVecRef(blocks, baseId)
	ps0 := xaAirBlkParams(b0)
	pmap := xaAirR2jBindParams(ps0, cargs, map[any]any{})
	dset0 := xaAirOptLoopDsetInsts(xaAirBlkInsts(b0), 0, alLen(xaAirBlkInsts(b0)), map[any]any{})
	dset1 := func() any { if (chkBid == 0) { return dset0 }; return xaAirOptLoopDsetInsts(xaAirBlkInsts(bchk), 0, alLen(xaAirBlkInsts(bchk)), dset0) }()
	dset2 := xaAirOptLoopDsetInsts(xaAirBlkInsts(bbase), 0, alLen(xaAirBlkInsts(bbase)), dset1)
	dset3 := func() any {
		if (trapBid < 0) {
			return dset2
		} else {
			return xaAirOptLoopDsetInsts(
				xaAirBlkInsts(alVecRef(blocks, trapBid)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blocks, trapBid))),
				dset2,
			)
		}
	}()
	rvSub := func() any { if (alEq(xaAirVOpTag(rv), alSym("var")) && alHas(pmap, xaAirVOpArg1(rv))) { return alGet(pmap, xaAirVOpArg1(rv)) }; return rv }()
	cFs := xaAirInstFacts(cins)
	if ((!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, dset3)))) ||
		(!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, pmap)))) ||
		((!(cFs == nil)) &&
			(!(((!(alEq(xaAirVOpTag(rv), alSym("var")))) || alHas(pmap, xaAirVOpArg1(rv))) &&
				alTruthy(xaAirOptLlFactsCoverP(cFs, xaAirOptLlArgFacts(rvSub, vt, blocks))))))) {
		return fn
	} else {
		sfx := xaAirR2PickSfx("_rl", mapKeys(dset3), nil, vt, bi, seq)
		vren := xaAirR2uBuildVren(mapKeys(dset3), sfx, map[any]any{})
		lsetN := map[any]any{}
		argk := nth(pidx, cargs)
		vbNm := xaAirOptLoopFreshBlk("_rlb_", "", seq, vt, map[any]any{})
		cmpNm := xaAirOptLoopFreshBlk("_rlc_", "", seq, vt, alPut(map[any]any{}, vbNm, true))
		rslNm := xaAirOptLoopFreshBlk("_rls_", "", seq, vt, alPut(alPut(map[any]any{}, vbNm, true), cmpNm, true))
		fastNm := xaAirOptLoopFreshBlk("rl_fast_", "", seq, bi, map[any]any{})
		fchkNm := xaAirOptLoopFreshBlk("rl_fchk_", "", seq, bi, alPut(map[any]any{}, fastNm, true))
		ftrapNm := xaAirOptLoopFreshBlk(
			"rl_ftrap_",
			"",
			seq,
			bi,
			alPut(alPut(map[any]any{}, fastNm, true), fchkNm, true),
		)
		slowNm := xaAirOptLoopFreshBlk(
			"rl_slow_",
			"",
			seq,
			bi,
			alPut(alPut(alPut(map[any]any{}, fastNm, true), fchkNm, true), ftrapNm, true),
		)
		contNm := xaAirOptLoopFreshBlk(
			"rl_cont_",
			"",
			seq,
			bi,
			alPut(alPut(alPut(alPut(map[any]any{}, fastNm, true), fchkNm, true), ftrapNm, true), slowNm, true),
		)
		preIs := reverse(xaAirOptGvnPrefix(iv, 0, idx, nil))
		chkIs := func() any {
			if alTruthy(vbP) {
				return []any{
					xaAirMkInst([]any{[]any{vbNm, "i64"}}, "l.val.bits", []any{argk}, nil, nil, nil),
					xaAirMkInst(
						[]any{[]any{cmpNm, "b1"}},
						"l.eq",
						[]any{[]any{alSym("var"), vbNm}, []any{alSym("imm-i"), kval}},
						nil,
						nil,
						nil,
					),
				}
			} else {
				return []any{
					xaAirMkInst(
						[]any{[]any{cmpNm, "b1"}},
						"l.eq",
						[]any{argk, []any{alSym("imm-i"), kval}},
						nil,
						nil,
						nil,
					),
				}
			}
		}()
		nbHead := xaAirMkBlk(
			bid,
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			xaAirListToVec(xaAppendFast(preIs, chkIs)),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), cmpNm},
					[]any{alSym("blk-ref"), fastNm, nil},
					[]any{alSym("blk-ref"), slowNm, nil},
				},
				nil,
				nil,
			),
			xaAirBlkAttrs(blk),
		)
		postIs := xaAirR1VecSlice(iv, alWrap((idx + 1)), ni, nil)
		cdstP := func() any { if (xaAirInstFacts(cins) == nil) { return []any{xaAirVDstName(cdst), rty} }; return []any{xaAirVDstName(cdst), rty, xaAirInstFacts(cins)} }()
		nbCont := xaAirMkBlk(
			-1,
			contNm,
			[]any{cdstP},
			postIs,
			xaAirBlkTerm(blk),
			xaAirR2uStripLh(xaAirBlkAttrs(blk), nil),
		)
		cins2 := xaAirMkInst(
			[]any{[]any{rslNm, rty}},
			xaAirInstOp(cins),
			xaAirInstArgs(cins),
			xaAirInstFacts(cins),
			xaAirInstSrc(cins),
			xaAirInstAttrs(cins),
		)
		nbSlow := xaAirMkBlk(
			-1,
			slowNm,
			nil,
			xaAirListToVec([]any{cins2}),
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), contNm, []any{[]any{alSym("var"), rslNm}}}},
				nil,
				nil,
			),
			nil,
		)
		rvR := alHead(xaAirOptSubstOps(xaAirR2uRenOps([]any{rv}, vren, lsetN, "", "", sfx, nil), pmap, nil))
		i0R := xaAirR2rlSubInsts(
			xaAirR2uRenInsts(xaAirBlkInsts(b0), 0, alLen(xaAirBlkInsts(b0)), vren, lsetN, "", "", sfx, nil),
			pmap,
		)
		ibR := xaAirR2rlSubInsts(
			xaAirR2uRenInsts(
				xaAirBlkInsts(bbase),
				0,
				alLen(xaAirBlkInsts(bbase)),
				vren,
				lsetN,
				"",
				"",
				sfx,
				nil,
			),
			pmap,
		)
		extra := func() any {
			if (chkBid == 0) {
				fi := xaAirListToVec(
					xaAppendFast(
						reverse(xaAirOptGvnPrefix(i0R, 0, alLen(i0R), nil)),
						reverse(xaAirOptGvnPrefix(ibR, 0, alLen(ibR), nil)),
					),
				)
				nbFast := xaAirMkBlk(
					-1,
					fastNm,
					nil,
					fi,
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), contNm, []any{rvR}}}, nil, nil),
					nil,
				)
				return []any{nbFast, nbSlow, nbCont}
			} else {
				icR := xaAirR2rlSubInsts(
					xaAirR2uRenInsts(
						xaAirBlkInsts(bchk),
						0,
						alLen(xaAirBlkInsts(bchk)),
						vren,
						lsetN,
						"",
						"",
						sfx,
						nil,
					),
					pmap,
				)
				c0Op := alHead(xaAirOptSubstOps(
					xaAirR2uRenOps([]any{nth(0, xaAirTermArgs(xaAirBlkTerm(b0)))}, vren, lsetN, "", "", sfx, nil),
					pmap,
					nil,
				))
				nbFast := xaAirMkBlk(
					-1,
					fastNm,
					nil,
					i0R,
					xaAirMkTerm(
						"br",
						func() any { if alTruthy(tIsChk) { return []any{c0Op, []any{alSym("blk-ref"), fchkNm, nil}, []any{alSym("blk-ref"), ftrapNm, nil}} }; return []any{c0Op, []any{alSym("blk-ref"), ftrapNm, nil}, []any{alSym("blk-ref"), fchkNm, nil}} }(),
						nil,
						nil,
					),
					nil,
				)
				fcIs := xaAirListToVec(
					xaAppendFast(
						reverse(xaAirOptGvnPrefix(icR, 0, alLen(icR), nil)),
						reverse(xaAirOptGvnPrefix(ibR, 0, alLen(ibR), nil)),
					),
				)
				nbFchk := xaAirMkBlk(
					-1,
					fchkNm,
					nil,
					fcIs,
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), contNm, []any{rvR}}}, nil, nil),
					nil,
				)
				btr := alVecRef(blocks, trapBid)
				trTm := xaAirBlkTerm(btr)
				trIs := xaAirR2rlSubInsts(
					xaAirR2uRenInsts(
						xaAirBlkInsts(btr),
						0,
						alLen(xaAirBlkInsts(btr)),
						vren,
						lsetN,
						"",
						"",
						sfx,
						nil,
					),
					pmap,
				)
				trTm1 := xaAirMkTerm(
					xaAirTermOp(trTm),
					xaAirOptSubstOps(xaAirR2uRenOps(xaAirTermArgs(trTm), vren, lsetN, "", "", sfx, nil), pmap, nil),
					xaAirTermSrc(trTm),
					xaAirTermAttrs(trTm),
				)
				nbFtrap := xaAirMkBlk(-1, ftrapNm, nil, trIs, trTm1, []any{"cold"})
				return []any{nbFast, nbFchk, nbFtrap, nbSlow, nbCont}
			}
		}()
		blks1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, bid, nbHead), nil)
		blks2 := xaAirOptLAppendBlks(blks1, 0, nb, extra, nil)
		return xaAirOptRebuildFn(fn, blks2)
	}
}

func xaAirR2rlSubInsts(insts []any, sm any) any {
	return xaAirR2rlSubLoop(insts, 0, alLen(insts), sm, nil)
}

// local
func xaAirR2rlSubLoop(insts []any, i int64, n int64, sm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		return xaAirR2rlSubLoop(
			insts,
			alWrap((i + 1)),
			n,
			sm,
			alCons(xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// local
func xaAirR2rlRounds(fn any, spec any, origNb int64, seq int64, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		skipM := alPut(alPut(alPut(alPut(map[any]any{}, 0, true), nth(2, spec), true), nth(3, spec), true), nth(4, spec), true)
		instTgts := xaAirDbpInstTgtsBlks(blocks, 0, alLen(blocks), map[any]any{})
		site := xaAirR2rlFindSite(
			blocks,
			1,
			origNb,
			alStr(xaAirFnName(fn)),
			xaListLen(xaAirFnParams(fn)),
			skipM,
			instTgts,
		)
		if (site == nil) {
			return fn
		} else {
			fn1 := xaAirR2rlApply(fn, spec, site, seq)
			if alEq(fn1, fn) {
				return fn
			} else {
				return xaAirR2rlRounds(fn1, spec, origNb, alWrap((seq + 1)), alWrap((rem - 1)))
			}
		}
	}
}

func xaAirOptR2RecLeafFn(fn any) any {
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body"))) {
		return fn
	} else {
		spec := xaAirR2rlMatchBase(fn)
		if (spec == nil) {
			return fn
		} else {
			f1 := xaAirR2rlRounds(fn, spec, alLen(xaAirFnBlocks(fn)), 0, 3)
			if alEq(f1, fn) {
				return fn
			} else {
				return xaAirOptLFnCore(f1)
			}
		}
	}
}

// local
func xaAirR2eqReach(wl any, blocks any, blkidx any, seen any) any {
	if (wl == nil) {
		return seen
	} else {
		b := alHead(wl)
		if alHas(seen, b) {
			return xaAirR2eqReach(alTail(wl), blocks, blkidx, seen)
		} else {
			tm := xaAirBlkTerm(alVecRef(blocks, b))
			nx := func() any { if (tm == nil) { return nil }; return xaAirR2eqTargs(xaAirTermArgs(tm), blkidx, nil) }()
			return xaAirR2eqReach(xaRevPrepend(nx, alTail(wl)), blocks, blkidx, alPut(seen, b, true))
		}
	}
}

func xaAirR2eqTargs(ops any, bi any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("blk-ref")) {
			id := alGet(bi, alStr(xaAirVOpArg1(a)))
			return xaAirR2eqTargs(
				alTail(ops),
				bi,
				func() any { if (id == nil) { return acc }; return alCons(id, acc) }(),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			br := nth(2, a)
			id := func() any { if alEq(xaAirVOpTag(br), alSym("blk-ref")) { return alGet(bi, alStr(xaAirVOpArg1(br))) }; return nil }()
			return xaAirR2eqTargs(
				alTail(ops),
				bi,
				func() any { if (id == nil) { return acc }; return alCons(id, acc) }(),
			)
		} else {
			return xaAirR2eqTargs(alTail(ops), bi, acc)
		}
	}
}

// local
func xaAirR2eqHasEq(bids any, blocks any, v any, k int64) any {
	if (bids == nil) {
		return nil
	} else if alTruthy(xaAirR2eqInstsHas(
		xaAirBlkInsts(alVecRef(blocks, alHead(bids))),
		0,
		alLen(xaAirBlkInsts(alVecRef(blocks, alHead(bids)))),
		v,
		k,
	)) {
		return true
	} else {
		return xaAirR2eqHasEq(alTail(bids), blocks, v, k)
	}
}

// local
func xaAirR2eqInstsHas(insts []any, i int64, n int64, v any, k int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.eq") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), v) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), k)) {
			return true
		} else {
			return xaAirR2eqInstsHas(insts, alWrap((i + 1)), n, v, k)
		}
	}
}

// local
func xaAirR2eqFindFastJmp(b int64, blocks any, blkidx any, predCnt any, fuel int64) any {
	if (fuel <= 0) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if alEqual(top, "jump") {
			jid := alGet(blkidx, alStr(xaAirVOpArg1(alHead(xaAirTermArgs(tm)))))
			if ((!(jid == nil)) && (!(alEqual(alGet(predCnt, jid), 1)))) {
				return alCons(b, jid)
			} else {
				return nil
			}
		} else if alEqual(top, "br") {
			tas := xaAirTermArgs(tm)
			t1 := alGet(blkidx, alStr(xaAirVOpArg1(nth(1, tas))))
			f1 := alGet(blkidx, alStr(xaAirVOpArg1(nth(2, tas))))
			if ((!(t1 == nil)) &&
				(!(f1 == nil)) &&
				alTruthy(xaAirR2rlColdTrapP(alVecRef(blocks, f1))) &&
				alEqual(alGet(predCnt, t1), 1)) {
				return xaAirR2eqFindFastJmp(t1, blocks, blkidx, predCnt, alWrap((fuel - 1)))
			} else if ((!(t1 == nil)) &&
				(!(f1 == nil)) &&
				alTruthy(xaAirR2rlColdTrapP(alVecRef(blocks, t1))) &&
				alEqual(alGet(predCnt, f1), 1)) {
				return xaAirR2eqFindFastJmp(f1, blocks, blkidx, predCnt, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// local
func xaAirR2eqScan(blocks []any, b int64, nb int64, bi any, predCnt any, defM any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header"))) {
			return xaAirR2eqScan(blocks, alWrap((b + 1)), nb, bi, predCnt, defM)
		} else {
			tas := xaAirTermArgs(tm)
			ci := func() any { if ((xaListLen(tas) >= 3) && alEq(xaAirVOpTag(nth(0, tas)), alSym("var"))) { return alGet(defM, xaAirVOpArg1(nth(0, tas))) }; return nil }()
			cas := func() any { if ((!(ci == nil)) && alEqual(alStr(xaAirInstOp(ci)), "l.eq")) { return xaAirInstArgs(ci) }; return nil }()
			tid := func() any {
				if ((xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas)))) &&
					alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref"))) {
					return alGet(bi, alStr(xaAirVOpArg1(nth(1, tas))))
				} else {
					return nil
				}
			}()
			fj := func() any { if ((!(tid == nil)) && alEqual(alGet(predCnt, tid), 1)) { return xaAirR2eqFindFastJmp(tid, blocks, bi, predCnt, 3) }; return nil }()
			if (fj == nil) {
				return xaAirR2eqScan(blocks, alWrap((b + 1)), nb, bi, predCnt, defM)
			} else {
				v := xaAirVOpArg1(nth(0, cas))
				k := xaAirVOpArg1(nth(1, cas))
				rset := xaAirR2eqReach([]any{alTail(fj)}, blocks, bi, map[any]any{})
				rbids := mapKeys(rset)
				if ((xaListLen(rbids) <= 12) &&
					(!(alHas(rset, b))) &&
					(!(alHas(rset, alHead(fj)))) &&
					alTruthy(xaAirR2eqHasEq(rbids, blocks, v, k))) {
					return []any{alHead(fj), alTail(fj), v, k, rset, rbids}
				} else {
					return xaAirR2eqScan(blocks, alWrap((b + 1)), nb, bi, predCnt, defM)
				}
			}
		}
	}
}

func xaAirR2eqDset(bids any, blocks any, dset any, bsetN any) any {
	if (bids == nil) {
		return alCons(dset, bsetN)
	} else {
		blk := alVecRef(blocks, alHead(bids))
		iv := xaAirBlkInsts(blk)
		d1 := xaAirOptLoopDset(xaAirBlkParams(blk), xaAirOptLoopDsetInsts(iv, 0, alLen(iv), dset))
		return xaAirR2eqDset(alTail(bids), blocks, d1, alPut(bsetN, alStr(xaAirBlkName(blk)), true))
	}
}

// local
func xaAirR2eqClone(bids any, blocks any, vren any, bsetN any, sfx any, v any, k int64, acc any) any {
	if (bids == nil) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, alHead(bids))
		bn := alCat(alStr(xaAirBlkName(blk)), sfx)
		nps := xaAirR2uRenDsts(xaAirBlkParams(blk), vren, nil)
		is0 := xaAirR2uRenInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			vren,
			bsetN,
			"",
			"",
			sfx,
			nil,
		)
		nis := xaAirR2rlSubInsts(is0, alPut(map[any]any{}, v, []any{alSym("imm-i"), k}))
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if (tm == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm),
					xaAirOptSubstOps(
						xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, nil),
						alPut(map[any]any{}, v, []any{alSym("imm-i"), k}),
						nil,
					),
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			}
		}()
		return xaAirR2eqClone(
			alTail(bids),
			blocks,
			vren,
			bsetN,
			sfx,
			v,
			k,
			alCons(xaAirMkBlk(-1, bn, nps, nis, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

func xaAirR2eqNoTgtsP(ks any, instTgts any) any {
	if (ks == nil) {
		return true
	} else if alHas(instTgts, alHead(ks)) {
		return nil
	} else {
		return xaAirR2eqNoTgtsP(alTail(ks), instTgts)
	}
}

func xaAirOptR2SplitDomEqFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	at := xaAirFnAttrs(fn)
	if ((!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirVHasAttrP(at, "opt-size")) ||
		alTruthy(xaAirVHasAttrP(at, "wproof-body")) ||
		(nb < 4) ||
		(nb > 24) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, bi, map[any]any{})
		defM := nth(
			0,
			xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
		)
		instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
		hit := xaAirR2eqScan(blocks, 0, nb, bi, predCnt, defM)
		if (hit == nil) {
			return fn
		} else {
			fbid := nth(0, hit)
			jbid := nth(1, hit)
			v := nth(2, hit)
			k := nth(3, hit)
			rset := nth(4, hit)
			rbids := nth(5, hit)
			db := xaAirR2eqDset(rbids, blocks, map[any]any{}, map[any]any{})
			if ((!(alEqual(alStr(xaAirVValType(v, vt)), "i64"))) ||
				(!(alTruthy(xaAirR2eqNoTgtsP(mapKeys(alTail(db)), instTgts)))) ||
				(!(alTruthy(xaAirR2uFactsCleanP(fn, blocks, alPut(alHead(db), v, true)))))) {
				return fn
			} else {
				sfx := xaAirR2PickSfx("_eq", mapKeys(alHead(db)), mapKeys(alTail(db)), vt, bi, 1)
				vren := xaAirR2uBuildVren(mapKeys(alHead(db)), sfx, map[any]any{})
				clones := xaAirR2eqClone(rbids, blocks, vren, alTail(db), sfx, v, k, nil)
				fblk := alVecRef(blocks, fbid)
				ftm := xaAirBlkTerm(fblk)
				fbref := alHead(xaAirTermArgs(ftm))
				nfblk := xaAirMkBlk(
					fbid,
					xaAirBlkName(fblk),
					xaAirBlkParams(fblk),
					xaAirBlkInsts(fblk),
					xaAirMkTerm(
						"jump",
						[]any{[]any{alSym("blk-ref"), alCat(alStr(xaAirVOpArg1(fbref)), sfx), nth(2, fbref)}},
						xaAirTermSrc(ftm),
						xaAirTermAttrs(ftm),
					),
					xaAirBlkAttrs(fblk),
				)
				blks1 := xaAirR2ApplyEdits(blocks, 0, nb, alPut(map[any]any{}, fbid, nfblk), nil)
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(blks1, 0, nb, clones, nil)))
			}
		}
	}
}

