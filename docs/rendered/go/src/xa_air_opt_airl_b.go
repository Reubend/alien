// [Alien pure view (go) | 208 fns, 0 structs | 0 effectful]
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

// Fast-path predicate for common pure/read-only AIR-H and AIR-L ops that never act as GVN memory/GC barriers
// when carrying no attribute overrides, dispatching by 1st and 3rd character to avoid xa-air-op-info scans.
func xaAirOptGvnNonbarrierFastP(op any) any {
	if (alLen(op) < 3) {
		return nil
	} else {
		c0 := alAt(op, 0)
		c2 := alAt(op, 2)
		if (c0 == 104) {
			if (c2 == 99) {
				return (alEqual(op, "h.const") || alEqual(op, "h.car") || alEqual(op, "h.cdr"))
			} else if (c2 == 101) {
				return alEqual(op, "h.eq")
			} else if (c2 == 102) {
				return (alEqual(op, "h.fx.add") ||
					alEqual(op, "h.fx.sub") ||
					alEqual(op, "h.fx.mul") ||
					alEqual(op, "h.fx.and") ||
					alEqual(op, "h.fx.or") ||
					alEqual(op, "h.fx.xor") ||
					alEqual(op, "h.fx.shl") ||
					alEqual(op, "h.fx.shr") ||
					alEqual(op, "h.fx.eq") ||
					alEqual(op, "h.fx.lt") ||
					alEqual(op, "h.fx.gt") ||
					alEqual(op, "h.fx.le") ||
					alEqual(op, "h.fx.ge"))
			} else if (c2 == 105) {
				return alEqual(op, "h.is")
			} else if (c2 == 110) {
				return alEqual(op, "h.null?")
			} else if (c2 == 114) {
				return alEqual(op, "h.refine")
			} else if (c2 == 115) {
				return (alEqual(op, "h.str.len") || alEqual(op, "h.str.byte"))
			} else if (c2 == 118) {
				return (alEqual(op, "h.vec.len") || alEqual(op, "h.vec.ref"))
			} else {
				return nil
			}
		} else if (!(c0 == 108)) {
			return nil
		} else if (c2 == 97) {
			return (alEqual(op, "l.add") || alEqual(op, "l.and") || alEqual(op, "l.add.ovf"))
		} else if (c2 == 101) {
			return alEqual(op, "l.eq")
		} else if (c2 == 102) {
			return (alEqual(op, "l.fix.word") ||
				alEqual(op, "l.fadd") ||
				alEqual(op, "l.fsub") ||
				alEqual(op, "l.fmul") ||
				alEqual(op, "l.fdiv") ||
				alEqual(op, "l.fsqrt") ||
				alEqual(op, "l.ffloor") ||
				alEqual(op, "l.fceil") ||
				alEqual(op, "l.ftrunc") ||
				alEqual(op, "l.fma") ||
				alEqual(op, "l.fmsub") ||
				alEqual(op, "l.fcmp") ||
				alEqual(op, "l.fmin") ||
				alEqual(op, "l.fmax"))
		} else if (c2 == 103) {
			return (alEqual(op, "l.gt") || alEqual(op, "l.ge"))
		} else if (c2 == 108) {
			return (alEqual(op, "l.load") ||
				alEqual(op, "l.loadx") ||
				alEqual(op, "l.load.imm") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.le"))
		} else if (c2 == 109) {
			return (alEqual(op, "l.mul") || alEqual(op, "l.mul.ovf"))
		} else if (c2 == 110) {
			return (alEqual(op, "l.ne") || alEqual(op, "l.neg") || alEqual(op, "l.not"))
		} else if (c2 == 111) {
			return alEqual(op, "l.or")
		} else if (c2 == 115) {
			return (alEqual(op, "l.sub") ||
				alEqual(op, "l.sub.ovf") ||
				alEqual(op, "l.shl") ||
				alEqual(op, "l.shr") ||
				alEqual(op, "l.sar") ||
				alEqual(op, "l.select") ||
				alEqual(op, "l.sext"))
		} else if (c2 == 116) {
			return (alEqual(op, "l.tag") || alEqual(op, "l.tc.load"))
		} else if (c2 == 117) {
			return (alEqual(op, "l.ult") || alEqual(op, "l.ule") || alEqual(op, "l.ugt") || alEqual(op, "l.uge"))
		} else if (c2 == 118) {
			return alEqual(op, "l.val.bits")
		} else if (c2 == 120) {
			return alEqual(op, "l.xor")
		} else if (c2 == 122) {
			return alEqual(op, "l.zext")
		} else {
			return nil
		}
	}
}

// Reuse is bounded by calls, allocation, mutation, synchronization and GC. In particular,
// raw l.val.bits (and raw loads from heap memory) must not be kept live across a safepoint.
func xaAirOptGvnBarrierP(op any, attrs any) any {
	if ((attrs == nil) && alTruthy(xaAirOptGvnNonbarrierFastP(op))) {
		return nil
	} else {
		info := xaAirOpInfo(op)
		return alOr(
			(info == nil),
			func() any {
				return alOr(
					(!((nth(4, info) & 158) == 0)),
					func() any {
						return alOr(
							(!((nth(5, info) & 193) == 0)),
							func() any {
								return alOr(
									alEqual(op, "l.gc.check"),
									func() any {
										return alOr(alEqual(op, "h.case"), func() any { return xaAirOptGvnSpecialAttrsP(attrs) })
									},
								)
							},
						)
					},
				)
			},
		)
	}
}

// Explicit effects, reuse, or safepoints must not be discarded or crossed by GVN.
func xaAirOptGvnSpecialAttrsP(attrs any) any {
	if (!pairp(attrs)) {
		return nil
	} else if alTruthy(xaAirOptGvnSpecialKeyP(alHead(attrs))) {
		return true
	} else {
		return xaAirOptGvnSpecialAttrsP(alTail(attrs))
	}
}

// Tests one attribute entry (an atom, or a list headed by its key) against eff/effects/safepoint/reuse.
func xaAirOptGvnSpecialKeyP(it any) any {
	k := alStr(func() any { if pairp(it) { return alHead(it) }; return it }())
	return (alEqual(k, "eff") || alEqual(k, "effects") || alEqual(k, "safepoint") || alEqual(k, "reuse"))
}

// Tests whether an attribute or fact list has an entry keyed `key` (an atom, or a list headed by it), matching
// xa-air-v-has-tag-p without printing list entries.
func xaAirOptTagsHasP(items any, key any) any {
	if (!pairp(items)) {
		return nil
	} else if alEqual(alStr(func() any { if pairp(alHead(items)) { return alHead(alHead(items)) }; return alHead(items) }()), key) {
		return true
	} else {
		return xaAirOptTagsHasP(alTail(items), key)
	}
}

// True for AIR-H numeric comparison opcodes that are total, NaN-free, and trap-free when both operands carry fix facts.
func xaAirOptHFix2CmpP(op any) any {
	if ((alLen(op) < 4) || (!(alAt(op, 0) == 104))) {
		return nil
	} else {
		c2 := alAt(op, 2)
		if (c2 == 108) {
			return (alEqual(op, "h.lt") || alEqual(op, "h.le"))
		} else if (c2 == 103) {
			return (alEqual(op, "h.gt") || alEqual(op, "h.ge"))
		} else if (c2 == 110) {
			return alEqual(op, "h.num.eq")
		} else if (c2 == 102) {
			return (alEqual(op, "h.fx.lt") ||
				alEqual(op, "h.fx.le") ||
				alEqual(op, "h.fx.gt") ||
				alEqual(op, "h.fx.ge") ||
				alEqual(op, "h.fx.eq"))
		} else {
			return nil
		}
	}
}

// Scans `attrs` once to confirm both `(k0 "fix")` and `(k1 "fix")` are present (`bits`: 1=k0, 2=k1).
func xaAirOptHBothFixAttrsLoop(attrs any, bits any) any {
	if (bits == 3) {
		return true
	} else if (!pairp(attrs)) {
		return nil
	} else {
		it := alHead(attrs)
		if (pairp(it) && pairp(alTail(it)) && alEqual(nth(1, it), "fix")) {
			k := func() any { if stringp(alHead(it)) { return alHead(it) }; return alStr(alHead(it)) }()
			if alEqual(k, "k0") {
				return xaAirOptHBothFixAttrsLoop(alTail(attrs), (bits | 1))
			} else if alEqual(k, "k1") {
				return xaAirOptHBothFixAttrsLoop(alTail(attrs), (bits | 2))
			} else {
				return xaAirOptHBothFixAttrsLoop(alTail(attrs), bits)
			}
		} else {
			return xaAirOptHBothFixAttrsLoop(alTail(attrs), bits)
		}
	}
}

// True when `attrs` carries both `(k0 "fix")` and `(k1 "fix")` from AIR-H fact narrowing.
func xaAirOptHBothFixAttrsP(attrs any) any {
	return alAnd(pairp(attrs), func() any { return xaAirOptHBothFixAttrsLoop(attrs, 0) })
}

// Returns the logical complement predicate key for AIR-H fixnum and AIR-L integer comparisons, else nil.
func xaAirOptGvnNegKey(key any) any {
	if ((!stringp(key)) || (alLen(key) < 5)) {
		return nil
	} else if ((alAt(key, 0) == 104) && (alLen(key) >= 11) && (alAt(key, 2) == 102)) {
		p := alSub(key, 0, 11)
		if alEqual(p, "h.fxcmp.lt:") {
			return alCat("h.fxcmp.ge:", alSub(key, 11, alLen(key)))
		} else if alEqual(p, "h.fxcmp.ge:") {
			return alCat("h.fxcmp.lt:", alSub(key, 11, alLen(key)))
		} else if alEqual(p, "h.fxcmp.le:") {
			return alCat("h.fxcmp.gt:", alSub(key, 11, alLen(key)))
		} else if alEqual(p, "h.fxcmp.gt:") {
			return alCat("h.fxcmp.le:", alSub(key, 11, alLen(key)))
		} else {
			return nil
		}
	} else if ((alAt(key, 0) == 108) && (alAt(key, 1) == 46)) {
		return xaAirOptGvnNegLKey(key)
	} else {
		return nil
	}
}

// Selects only single-result expressions whose reuse never creates an effect or hoists a trap,
// dispatching by prefix character to avoid scanning all op names on every instruction.
func xaAirOptGvnOpP(op any, hi any) any {
	if (alLen(op) < 3) {
		return nil
	} else {
		c0 := alAt(op, 0)
		c2 := alAt(op, 2)
		if alTruthy(hi) {
			return alAnd(
				(c0 == 104),
				func() any {
					return func() any {
						if (c2 == 99) {
							return (alEqual(op, "h.car") || alEqual(op, "h.cdr"))
						} else if (c2 == 102) {
							return (alEqual(op, "h.fx.lt") ||
								alEqual(op, "h.fx.le") ||
								alEqual(op, "h.fx.gt") ||
								alEqual(op, "h.fx.ge") ||
								alEqual(op, "h.fx.eq"))
						} else if (c2 == 103) {
							return (alEqual(op, "h.gt") || alEqual(op, "h.ge"))
						} else if (c2 == 105) {
							return alEqual(op, "h.is")
						} else if (c2 == 108) {
							return (alEqual(op, "h.lt") || alEqual(op, "h.le"))
						} else if (c2 == 110) {
							return (alEqual(op, "h.null?") || alEqual(op, "h.num.eq"))
						} else if (c2 == 115) {
							return (alEqual(op, "h.str.len") || alEqual(op, "h.str.byte"))
						} else if (c2 == 118) {
							return alEqual(op, "h.vec.len")
						} else {
							return nil
						}
					}()
				},
			)
		} else {
			return alAnd(
				(c0 == 108),
				func() any {
					return alOr(
						func() any {
							if (c2 == 97) {
								return alEqual(op, "l.and")
							} else if (c2 == 101) {
								return alEqual(op, "l.eq")
							} else if (c2 == 102) {
								return alEqual(op, "l.fix.word")
							} else if (c2 == 103) {
								return (alEqual(op, "l.gt") || alEqual(op, "l.ge"))
							} else if (c2 == 105) {
								return alEqual(op, "l.i64.to.ptr")
							} else if (c2 == 108) {
								return (alEqual(op, "l.load.imm") ||
									alEqual(op, "l.load") ||
									alEqual(op, "l.lt") ||
									alEqual(op, "l.le"))
							} else if (c2 == 110) {
								return alEqual(op, "l.ne")
							} else if (c2 == 117) {
								return (alEqual(op, "l.ult") || alEqual(op, "l.ule") || alEqual(op, "l.ugt") || alEqual(op, "l.uge"))
							} else if (c2 == 118) {
								return alEqual(op, "l.val.bits")
							} else {
								return nil
							}
						}(),
						func() any {
							return xaAirOptGvnArithOpP(op)
						},
					)
				},
			)
		}
	}
}

// Total, effect-free and trap-free AIR-L arithmetic, bitwise, shift, width-change, bitcast and float opcodes that
// GVN keys by opcode and operands (xa-air-opt-gvn-arith-key): equal operands give equal results, so a dominating
// computation can replace a recomputation (float ops included: IEEE results are deterministic for fixed operands).
func xaAirOptGvnArithOpP(op any) any {
	c2 := func() any { if (alLen(op) < 4) { return 0 }; return alAt(op, 2) }()
	if (c2 == 97) {
		return (alEqual(op, "l.add") || alEqual(op, "l.and"))
	} else if (c2 == 98) {
		return alEqual(op, "l.bitcast")
	} else if (c2 == 99) {
		return (alEqual(op, "l.cvt.f64.i64") || alEqual(op, "l.cvt.i64.f64"))
	} else if (c2 == 102) {
		return (alEqual(op, "l.fadd") ||
			alEqual(op, "l.fmul") ||
			alEqual(op, "l.fsub") ||
			alEqual(op, "l.fdiv") ||
			alEqual(op, "l.fsqrt") ||
			alEqual(op, "l.ffloor") ||
			alEqual(op, "l.fceil") ||
			alEqual(op, "l.ftrunc") ||
			alEqual(op, "l.fma") ||
			alEqual(op, "l.fmsub") ||
			alEqual(op, "l.fmin") ||
			alEqual(op, "l.fmax"))
	} else if (c2 == 109) {
		return (alEqual(op, "l.mul") || alEqual(op, "l.mulh"))
	} else if (c2 == 110) {
		return (alEqual(op, "l.neg") || alEqual(op, "l.not"))
	} else if (c2 == 111) {
		return alEqual(op, "l.or")
	} else if (c2 == 115) {
		return (alEqual(op, "l.sar") ||
			alEqual(op, "l.shl") ||
			alEqual(op, "l.shr") ||
			alEqual(op, "l.sub") ||
			alEqual(op, "l.sext"))
	} else if (c2 == 116) {
		return alEqual(op, "l.trunc")
	} else if (c2 == 117) {
		return alEqual(op, "l.umulh")
	} else if (c2 == 120) {
		return alEqual(op, "l.xor")
	} else if (c2 == 122) {
		return alEqual(op, "l.zext")
	} else {
		return nil
	}
}

// Key fragment of one operand of a GVN arithmetic op: `v<len>:<name>` for a variable, `i<n>;` for an integer,
// `f<text>;` for a float immediate and `t<type>;` for a scalar type operand; nil for any other operand (no key).
func xaAirOptGvnArithOpndKey(a any) any {
	tag := xaAirVOpTag(a)
	x := xaAirVOpArg1(a)
	if (alEq(tag, alSym("var")) && stringp(x)) {
		return alCat("v", alStr(alLen(x)), ":", x)
	} else if (alEq(tag, alSym("imm-i")) && numberp(x)) {
		return alCat("i", alStr(x), ";")
	} else if (alEq(tag, alSym("imm-f")) && stringp(x)) {
		return alCat("f", x, ";")
	} else if (alEq(tag, alSym("imm-type")) && stringp(x)) {
		return alCat("t", x, ";")
	} else {
		return nil
	}
}

// GVN key of an arithmetic op (xa-air-opt-gvn-arith-op-p): `acc` (`#`, the opcode and `|`) followed by every
// operand's self-delimiting fragment, so distinct operand lists never share a key; nil when an operand has no
// fragment. The `#` prefix marks the entry barrier-sensitive (xa-air-opt-gvn-barrier-safe-key-p) whatever its type.
func xaAirOptGvnArithKey(args any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		k := xaAirOptGvnArithOpndKey(alHead(args))
		if (k == nil) {
			return nil
		} else {
			return xaAirOptGvnArithKey(alTail(args), alCat(acc, k))
		}
	}
}

// Keys a proven-fixnum AIR-H comparison under canonical `h.fxcmp.<op>:` prefixes.
func xaAirOptGvnFxcmpKey(op any, a any, b any) any {
	atag := xaAirVOpTag(a)
	btag := xaAirVOpTag(b)
	ck := func() any {
		if (alEqual(op, "h.lt") || alEqual(op, "h.fx.lt")) {
			return "h.fxcmp.lt"
		} else if (alEqual(op, "h.ge") || alEqual(op, "h.fx.ge")) {
			return "h.fxcmp.ge"
		} else if (alEqual(op, "h.le") || alEqual(op, "h.fx.le")) {
			return "h.fxcmp.le"
		} else if (alEqual(op, "h.gt") || alEqual(op, "h.fx.gt")) {
			return "h.fxcmp.gt"
		} else if (alEqual(op, "h.num.eq") || alEqual(op, "h.fx.eq")) {
			return "h.fxcmp.eq"
		} else {
			return nil
		}
	}()
	if (ck == nil) {
		return nil
	} else if (alEq(atag, alSym("var")) && alEq(btag, alSym("var"))) {
		an := xaAirVOpArg1(a)
		return alCat(ck, ":v", alStr(alLen(an)), ":", an, xaAirVOpArg1(b))
	} else if (alEq(atag, alSym("var")) && alEq(btag, alSym("imm-i"))) {
		return alCat(ck, ":vi:", xaAirVOpArg1(a), ":", alStr(xaAirVOpArg1(b)))
	} else if (alEq(atag, alSym("imm-i")) && alEq(btag, alSym("var"))) {
		return alCat(ck, ":iv:", alStr(xaAirVOpArg1(a)), ":", xaAirVOpArg1(b))
	} else {
		return nil
	}
}

// Keys AIR-L integer comparison tests, canonicalizing only symmetric equality/inequality (`l.eq`/`l.ne`).
func xaAirOptGvnTestKey(op any, a any, b any) any {
	if (alEq(xaAirVOpTag(a), alSym("var")) && alEq(xaAirVOpTag(b), alSym("imm-i"))) {
		return alCat(op, ":i", alStr(xaAirVOpArg1(b)), ":", xaAirVOpArg1(a))
	} else if (alEq(xaAirVOpTag(b), alSym("var")) && alEq(xaAirVOpTag(a), alSym("imm-i"))) {
		return alCat(op, func() any { if (alEqual(op, "l.eq") || alEqual(op, "l.ne")) { return ":i" }; return ":ri" }(), alStr(xaAirVOpArg1(a)), ":", xaAirVOpArg1(b))
	} else if (alEq(xaAirVOpTag(a), alSym("var")) && alEq(xaAirVOpTag(b), alSym("var"))) {
		an := xaAirVOpArg1(a)
		return alCat(op, ":v", alStr(alLen(an)), ":", an, xaAirVOpArg1(b))
	} else {
		return nil
	}
}

// Keys an eligible expression; length-prefix the arbitrary part of a two-name key. AIR-L arithmetic ops
// (xa-air-opt-gvn-arith-op-p), single-operand ones included, always take their `#` key (xa-air-opt-gvn-arith-key).
func xaAirOptGvnKey(op any, args any, attrs any, hi any, valtbl any) any {
	a := alHead(args)
	b := alHead(alTail(args))
	atag := xaAirVOpTag(a)
	btag := xaAirVOpTag(b)
	if ((!alTruthy(hi)) && alEqual(op, "l.i64.to.ptr")) {
		if (pairp(args) && (alTail(args) == nil) && alEq(atag, alSym("var"))) {
			if (attrs == nil) {
				return alCat("#l.i64.to.ptr|0|", xaAirVOpArg1(a))
			} else if alEqual(attrs, []any{[]any{"cap", "ffi"}}) {
				return alCat("#l.i64.to.ptr|ffi|", xaAirVOpArg1(a))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (pairp(args) &&
		(alTail(args) == nil) &&
		alEq(atag, alSym("var")) &&
		(alTruthy(hi) || (!alTruthy(xaAirOptGvnArithOpP(op))))) {
		return alCat(op, ":", xaAirVOpArg1(a))
	} else if (alTruthy(hi) &&
		alEqual(op, "h.is") &&
		alEq(atag, alSym("imm-kind")) &&
		alEq(btag, alSym("var"))) {
		return alCat(op, ":", xaAirVOpArg1(a), ":", xaAirVOpArg1(b))
	} else if (alTruthy(hi) &&
		alEqual(op, "h.str.byte") &&
		alEq(atag, alSym("var")) &&
		(alEq(btag, alSym("var")) || alEq(btag, alSym("imm-i")))) {
		an := xaAirVOpArg1(a)
		if alEq(btag, alSym("var")) {
			return alCat("h.str.byte:v", alStr(alLen(an)), ":", an, xaAirVOpArg1(b))
		} else {
			return alCat("h.str.byte:i", alStr(xaAirVOpArg1(b)), ":", an)
		}
	} else if (alTruthy(hi) && alTruthy(xaAirOptHFix2CmpP(op)) && alTruthy(xaAirOptHBothFixAttrsP(attrs))) {
		return xaAirOptGvnFxcmpKey(op, a, b)
	} else if ((!alTruthy(hi)) &&
		alEqual(op, "l.and") &&
		alEq(atag, alSym("var")) &&
		alEq(btag, alSym("imm-i"))) {
		k := xaAirVOpArg1(b)
		if alEqual(k, 7) {
			return alCat("l.and:7:", xaAirVOpArg1(a))
		} else if alEqual(k, 248) {
			return alCat("l.and:248:", xaAirVOpArg1(a))
		} else {
			return xaAirOptGvnArithKey(args, "#l.and|")
		}
	} else if ((!alTruthy(hi)) && (attrs == nil) && alTruthy(xaAirOptLCmpOpP(op))) {
		return xaAirOptGvnTestKey(op, a, b)
	} else if ((!alTruthy(hi)) &&
		(alEqual(op, "l.load.imm") || alEqual(op, "l.load")) &&
		alEq(atag, alSym("imm-type")) &&
		(alEq(btag, alSym("var")) || alEq(btag, alSym("imm-data"))) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i")) &&
		(alEqual(op, "l.load.imm") ||
			alEq(btag, alSym("imm-data")) ||
			alTruthy(xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(b), valtbl), "val")) ||
			alTruthy(xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(b), valtbl), "immutable")))) {
		ty := xaAirVOpArg1(a)
		return alCat(op, func() any { if alEq(btag, alSym("var")) { return ":var:" }; return ":data:" }(), alStr(xaAirVOpArg1(nth(2, args))), ":", func() any { if stringp(ty) { return ty }; return formatSexp(ty) }(), ":", xaAirVOpArg1(b))
	} else if ((!alTruthy(hi)) && alTruthy(xaAirOptGvnArithOpP(op))) {
		return xaAirOptGvnArithKey(args, alCat("#", op, "|"))
	} else {
		return nil
	}
}

// Scans for at least two potentially reusable expressions before building predecessor maps.
func xaAirOptGvnCandsInsts(insts any, i any, n any, seen any, hi any) any {
	if ((i >= n) || (seen >= 2)) {
		return seen
	} else {
		op0 := xaAirInstOp(alVecRef(insts, i))
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		return xaAirOptGvnCandsInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(xaAirOptGvnOpP(op, hi)) { return alWrap((seen + 1)) }; return seen }(),
			hi,
		)
	}
}

// Avoids a dataflow pass on functions too small to have a redundant expression.
func xaAirOptGvnCandsBlksP(blocks any, b any, nb any, seen any, hi any) any {
	if (seen >= 2) {
		return true
	} else if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		nseen := xaAirOptGvnCandsInsts(insts, 0, alLen(insts), seen, hi)
		return xaAirOptGvnCandsBlksP(blocks, alWrap((b + 1)), nb, nseen, hi)
	}
}

// Source blocks are visited once, with all of a source's edges processed together. A duplicate can only be
// the head of the predecessor list. Do not scan the accumulated fan-in of shared traps and switch targets.
// local
func xaAirOptGvnPredAdd(s any, b int64, m any) any {
	prev := alGet(m, s)
	if alEq(prev, alSym("handler")) {
		return m
	} else if (pairp(prev) && (alHead(prev) == b)) {
		return m
	} else {
		return alPut(m, s, alCons(b, prev))
	}
}

// Records a source block's blk-ref and sw-arm targets during the single RPO visit to that source.
// local
func xaAirOptLSpredArgs(args any, b int64, blkidx any, spredM any) any {
	if (args == nil) {
		return spredM
	} else {
		a := alHead(args)
		tag := func() any { if pairp(a) { return alHead(a) }; return nil }()
		s := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return alGet(blkidx, nth(1, a))
			} else if alEq(tag, alSym("sw-arm")) {
				bref := nth(2, a)
				if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) {
					return alGet(blkidx, nth(1, bref))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		return xaAirOptLSpredArgs(
			alTail(args),
			b,
			blkidx,
			func() any { if (s == nil) { return spredM }; return xaAirOptGvnPredAdd(s, b, spredM) }(),
		)
	}
}

// Marks body-level transfers because they do not execute the source block's normal exit.
func xaAirOptGvnAbnormalArgs(args any, blkidx any, preds any) any {
	if (args == nil) {
		return preds
	} else {
		a := alHead(args)
		ref := func() any { if alEq(xaAirVOpTag(a), alSym("sw-arm")) { return nth(2, a) }; return a }()
		s := func() any { if alEq(xaAirVOpTag(ref), alSym("blk-ref")) { return alGet(blkidx, nth(1, ref)) }; return nil }()
		return xaAirOptGvnAbnormalArgs(
			alTail(args),
			blkidx,
			func() any { if (s == nil) { return preds }; return alPut(preds, s, alSym("handler")) }(),
		)
	}
}

// Marks handler targets so they cannot inherit a source block's normal-exit state.
// h.case is a body-level dispatch outside the optimizer's normal RPO model; skip GVN for that function.
func xaAirOptGvnBodyPreds(insts any, i any, n any, blkidx any, preds any) any {
	if (i >= n) {
		return preds
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		if (alEqual(op, "h.case") || alEq(op, alSym("h.case"))) {
			return nil
		} else if (alEqual(op, "h.catch.enter") || alEq(op, alSym("h.catch.enter"))) {
			return xaAirOptGvnBodyPreds(
				insts,
				alWrap((i + 1)),
				n,
				blkidx,
				xaAirOptGvnAbnormalArgs(xaAirInstArgs(ins), blkidx, preds),
			)
		} else {
			return xaAirOptGvnBodyPreds(insts, alWrap((i + 1)), n, blkidx, preds)
		}
	}
}

// Builds predecessor lists from reachable blocks, rejecting unmodelled transfers in the same scan.
func xaAirOptGvnPreds(rpo any, blocks any, blkidx any, preds any) any {
	if ((preds == nil) || (rpo == nil)) {
		return preds
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		p1 := func() any { if (term == nil) { return preds }; return xaAirOptLSpredArgs(xaAirTermArgs(term), b, blkidx, preds) }()
		insts := xaAirBlkInsts(blk)
		return xaAirOptGvnPreds(
			alTail(rpo),
			blocks,
			blkidx,
			xaAirOptGvnBodyPreds(insts, 0, alLen(insts), blkidx, p1),
		)
	}
}

// Records a value and its guaranteed facts so reuse cannot discard a stronger SSA fact.
func xaAirOptGvnDef(dst any, facts any) any {
	return []any{xaAirVDstName(dst), xaAirVDstType(dst), facts}
}

// Copies an unchanged prefix into a reverse accumulator once GVN first edits a block.
func xaAirOptGvnPrefix(insts any, i any, end any, acc any) any {
	if (i >= end) {
		return acc
	} else {
		return xaAirOptGvnPrefix(insts, alWrap((i + 1)), end, alCons(alVecRef(insts, i), acc))
	}
}

// True for GVN keys that depend on a load from heap, raw memory, or TLS (`l.load`, `l.loadx`, `l.tc.load`).
// `l.load.imm` reads an immutable static and is left pure. Predicate aliases (keys prefixed with `?`) are
// classified by their underlying expression key so complementary branch facts stay consistent.
func xaAirOptGvnKeyMemP(key string) any {
	if (!stringp(key)) {
		return nil
	} else {
		n := alLen(key)
		off := func() any { if ((n > 0) && (alAt(key, 0) == 63)) { return 1 }; return 0 }()
		return alAnd(
			(n >= alWrap((off + 7))),
			func() any {
				return alAnd(
					(alAt(key, off) == 108),
					func() any {
						return alAnd(
							(alAt(key, alWrap((off + 1))) == 46),
							func() any {
								return alOr(
									alAnd(
										(alAt(key, alWrap((off + 2))) == 108),
										func() any {
											return alAnd(
												(alAt(key, alWrap((off + 3))) == 111),
												func() any {
													return alAnd(
														(alAt(key, alWrap((off + 4))) == 97),
														func() any {
															return alAnd(
																(alAt(key, alWrap((off + 5))) == 100),
																func() any {
																	return func() any {
																		c6 := alAt(key, alWrap((off + 6)))
																		return ((c6 == 58) ||
																			((c6 == 120) && (n >= alWrap((off + 8))) && (alAt(key, alWrap((off + 7))) == 58)))
																	}()
																},
															)
														},
													)
												},
											)
										},
									),
									func() any {
										return ((n >= alWrap((off + 10))) &&
											(alAt(key, alWrap((off + 2))) == 116) &&
											(alAt(key, alWrap((off + 3))) == 99) &&
											(alAt(key, alWrap((off + 4))) == 46) &&
											(alAt(key, alWrap((off + 5))) == 108) &&
											(alAt(key, alWrap((off + 6))) == 111) &&
											(alAt(key, alWrap((off + 7))) == 97) &&
											(alAt(key, alWrap((off + 8))) == 100) &&
											(alAt(key, alWrap((off + 9))) == 58))
									},
								)
							},
						)
					},
				)
			},
		)
	}
}

// True when a stored pmap entry's dst type is safe to live across a call-level barrier without triggering
// AIR MIR rule R1 (raw unboxed values in callee-saved GC-root registers at a call). `val`-typed entries
// are GC-rooted; `b1`-typed predicate results are never placed in GC-root registers. Raw `i64`/`f64`/`ptr`
// dst types are rejected: extending their SSA live range across a call would be the R1 violation itself.
func xaAirOptGvnEntrySafeAcrossCallP(ent any) any {
	return alAnd(
		pairp(ent),
		func() any {
			return alAnd(
				pairp(alTail(ent)),
				func() any {
					return func() any {
						ty := nth(1, ent)
						return (alEqual(ty, "val") || alEqual(ty, "b1"))
					}()
				},
			)
		},
	)
}

// Iterator rebuilding a pmap on a GVN barrier, keeping only entries whose key is not memory-dependent and
// whose stored dst type is safe to keep live across a call (`val`/`b1`). Raw `i64`/`f64`/`ptr` dst types
// are dropped: extending their SSA live range across a safepoint would trigger AIR MIR rule R1.
func xaAirOptGvnFilterKeys(keys any, src any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		h := xaSbGet(k, src)
		ent := func() any { if (h == nil) { return nil }; return alTail(h) }()
		keep := alAnd(
			(!(ent == nil)),
			func() any {
				return alAnd(xaAirOptGvnBarrierSafeKeyP(k), func() any { return xaAirOptGvnEntrySafeAcrossCallP(ent) })
			},
		)
		return xaAirOptGvnFilterKeys(
			alTail(keys),
			src,
			func() any { if alTruthy(keep) { return xaAirOptPmapPut(acc, k, ent) }; return acc }(),
		)
	}
}

// Replaces the full wipe on a call/safepoint GVN barrier: keeps call-safe pure `val`/`b1` keys (R1-safe).
func xaAirOptGvnFilterPure(pm any) any {
	if (alLen(alVecRef(pm, 0)) == 0) {
		return pm
	} else {
		return xaAirOptGvnAvOf(xaAirOptGvnAvSafe(pm))
	}
}

// GVN availability state: a persistent-LCA scalar map whose slot 3 carries the pmap of its barrier-safe entries
// (xa-air-opt-gvn-safe-p), kept in step on every insert and join so a barrier swaps to it in O(1).
func xaAirOptGvnAvOf(spm any) any {
	return []any{alVecRef(spm, 0), alVecRef(spm, 1), alVecRef(spm, 2), spm}
}

// The empty GVN availability state.
func xaAirOptGvnAvEmpty() any {
	return xaAirOptGvnAvOf(xaAirOptPmapEmpty())
}

// True when entry `ent` under `key` survives a GVN barrier (the same test as xa-air-opt-gvn-filter-keys).
func xaAirOptGvnSafeP(key any, ent any) any {
	return alAnd(
		(!(ent == nil)),
		func() any {
			return alAnd(
				xaAirOptGvnBarrierSafeKeyP(key),
				func() any {
					return xaAirOptGvnEntrySafeAcrossCallP(ent)
				},
			)
		},
	)
}

// True when a GVN key may survive a barrier: not memory-dependent (xa-air-opt-gvn-key-mem-p) and not an arithmetic
// key (`#` prefix), whose operands may be raw pointer bits that a moving GC invalidates.
func xaAirOptGvnBarrierSafeKeyP(key any) any {
	return ((!alTruthy(xaAirOptGvnKeyMemP(key))) && (!alTruthy(xaAirOptGvnArithKeyP(key))))
}

// True for an arithmetic GVN key (xa-air-opt-gvn-arith-key), which its `#` prefix marks.
func xaAirOptGvnArithKeyP(key any) any {
	return (stringp(key) && (alLen(key) > 0) && (alAt(key, 0) == 35))
}

// Barrier-safe pmap of a GVN state (rebuilt by filtering when the state lacks slot 3).
func xaAirOptGvnAvSafe(av any) any {
	m := alVecRef(av, 0)
	if (alLen(av) > 3) {
		return alVecRef(av, 3)
	} else if (alLen(m) == 0) {
		return av
	} else {
		return xaAirOptGvnFilterKeys(mapKeys(m), m, xaAirOptPmapEmpty())
	}
}

// Adds an entry the caller proved absent to a GVN state, mirroring it into the safe pmap when it survives barriers.
func xaAirOptGvnAvAdd(av any, key any, ent any) any {
	f := xaAirOptPmapAdd(av, key, ent)
	s := xaAirOptGvnAvSafe(av)
	return []any{
		alVecRef(f, 0),
		alVecRef(f, 1),
		alVecRef(f, 2),
		func() any {
			if (!(alTruthy(xaAirOptGvnSafeP(key, ent)))) {
				return s
			} else if alEq(alVecRef(s, 0), alVecRef(av, 0)) {
				return f
			} else {
				return xaAirOptPmapAdd(s, key, ent)
			}
		}(),
	}
}

// Inserts an entry into a GVN state only when its key is absent.
func xaAirOptGvnAvPut(av any, key any, ent any) any {
	if alHas(alVecRef(av, 0), key) {
		return av
	} else {
		return xaAirOptGvnAvAdd(av, key, ent)
	}
}

// Joins two GVN states: the full maps intersect as before and the safe pmaps intersect alongside (reusing `f` directly
// whenever both inputs are already barrier-safe, cutting AIR-H and pure AIR-L join work in half).
func xaAirOptGvnAvInter(a1 any, a2 any) any {
	f := xaAirOptPmapInter(a1, a2)
	if alEq(f, a1) {
		return a1
	} else if alEq(f, a2) {
		return a2
	} else if (alVecRef(f, 2) == 0) {
		return xaAirOptGvnAvEmpty()
	} else {
		s1 := xaAirOptGvnAvSafe(a1)
		s2 := xaAirOptGvnAvSafe(a2)
		return []any{
			alVecRef(f, 0),
			alVecRef(f, 1),
			alVecRef(f, 2),
			func() any { if (alEq(alVecRef(s1, 0), alVecRef(a1, 0)) && alEq(alVecRef(s2, 0), alVecRef(a2, 0))) { return f }; return xaAirOptPmapInter(s1, s2) }(),
		}
	}
}

// Give only the unindexed, plain i64 sandbox load a canonical key. Ordinary GVN barriers
// invalidate it (including raw stores that may alias TC), and joins require a common definition.
func xaAirOptGvnSandboxKey(args any, attrs any) any {
	a := alHead(args)
	b := alHead(alTail(args))
	if ((attrs == nil) &&
		(alTail(alTail(args)) == nil) &&
		alEq(xaAirVOpTag(a), alSym("imm-type")) &&
		alEqual(xaAirVOpArg1(a), "i64") &&
		alEq(xaAirVOpTag(b), alSym("imm-sym")) &&
		alEqual(xaAirVOpArg1(b), "sandbox")) {
		return "l.tc.load:sandbox"
	} else {
		return nil
	}
}

// Reuses an available definition or materializes a predicate whose outcome is known on this path. In a `cold`
// block (`cold`) arithmetic entries (`#` keys) are neither reused nor recorded: reusing a hot-path value there would
// stretch its live range over the hot path (often into a spill slot stored on every iteration) to save work that
// rarely runs.
// local
func xaAirOptGvnInsts(insts []any, i int64, n int64, av any, cold any, subst any, tests any, acc any, chg any, hi any, valtbl any, vctx any, lb1 any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			av,
			subst,
			tests,
			chg,
			vctx,
			lb1,
		}
	} else {
		orig := alVecRef(insts, i)
		ins := func() any { if (alLen(subst) == 0) { return orig }; return xaAirOptSubstInst(orig, subst) }()
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		sbLoad := ((!alTruthy(hi)) && alEqual(op, "l.tc.load"))
		eligible := alOr(sbLoad, func() any { return xaAirOptGvnOpP(op, hi) })
		dsts := func() any { if alTruthy(eligible) { return xaAirInstDsts(ins) }; return nil }()
		one := (pairp(dsts) && (alTail(dsts) == nil))
		vctx1 := func() any {
			if ((!(vctx == nil)) &&
				alTruthy(func() any {
					n_2 := alLen(op)
					return (((n_2 == 10) && (alAt(op, 2) == 118)) ||
						((n_2 == 8) && (alAt(op, 2) == 114)) ||
						((n_2 == 5) && (alAt(op, 2) == 97) && (alAt(op, 3) == 110) && (alLen(nth(1, vctx)) > 0)))
				}())) {
				ds := func() any { if alTruthy(eligible) { return dsts }; return xaAirInstDsts(ins) }()
				if (pairp(ds) && (alTail(ds) == nil)) {
					return xaAirOptGvnTrackVdef(
						op,
						xaAirInstArgs(ins),
						xaAirVDstName(alHead(ds)),
						xaAirInstFacts(ins),
						valtbl,
						vctx,
					)
				} else {
					return vctx
				}
			} else {
				return vctx
			}
		}()
		avM := alVecRef(av, 0)
		avNonempty := (alLen(avM) > 0)
		facts := func() any { if alTruthy(one) { return xaAirInstFacts(ins) }; return nil }()
		attrs := func() any { if (alTruthy(one) || alTruthy(avNonempty)) { return xaAirInstAttrs(ins) }; return nil }()
		iargs := func() any { if alTruthy(one) { return xaAirInstArgs(ins) }; return nil }()
		key0 := func() any {
			if (alTruthy(one) &&
				((facts == nil) ||
					(!(alTruthy(xaAirOptTagsHasP(facts, "unique")) || alTruthy(xaAirOptTagsHasP(facts, "young"))))) &&
				(!alTruthy(xaAirOptGvnSpecialAttrsP(attrs)))) {
				if alTruthy(sbLoad) {
					return xaAirOptGvnSandboxKey(iargs, attrs)
				} else if ((vctx1 == nil) || (alLen(nth(0, vctx1)) == 0)) {
					return xaAirOptGvnKey(op, iargs, attrs, hi, valtbl)
				} else {
					return xaAirOptGvnKeyRef(op, iargs, attrs, hi, valtbl, nth(0, vctx1))
				}
			} else {
				return nil
			}
		}()
		key := func() any { if (alTruthy(cold) && alTruthy(xaAirOptGvnArithKeyP(key0))) { return nil }; return key0 }()
		subChg := alOr(chg, func() any { return (!(alEq(orig, ins))) })
		if (key == nil) {
			next := func() any {
				if (!alTruthy(avNonempty)) {
					return av
				} else if alEqual(op, "h.arena.exit") {
					return xaAirOptGvnAvEmpty()
				} else if ((!alTruthy(hi)) && (attrs == nil) && (alEqual(op, "l.store") || alEqual(op, "l.storex"))) {
					return xaAirOptGvnFilterStore(av, op, xaAirInstArgs(ins), valtbl)
				} else if alTruthy(xaAirOptGvnBarrierP(op, attrs)) {
					return xaAirOptGvnOnBarrier(op, attrs, av, vctx1, valtbl)
				} else {
					return av
				}
			}()
			nacc := func() any {
				if alTruthy(chg) {
					return alCons(ins, acc)
				} else if alTruthy(subChg) {
					return alCons(ins, xaAirOptGvnPrefix(insts, 0, i, nil))
				} else {
					return nil
				}
			}()
			return xaAirOptGvnInsts(
				insts,
				alWrap((i + 1)),
				n,
				next,
				cold,
				subst,
				tests,
				nacc,
				subChg,
				hi,
				valtbl,
				vctx1,
				xaAirOptGvnLb1Next(op, attrs, lb1),
			)
		} else {
			dst := alHead(dsts)
			name := xaAirVDstName(dst)
			hit := func() any { if alTruthy(avNonempty) { return alGet(avM, key) }; return nil }()
			pred := func() any {
				if alTruthy(hi) {
					return alOr(
						alEqual(op, "h.is"),
						func() any {
							return alOr(alEqual(op, "h.null?"), func() any { return xaAirOptHFix2CmpP(op) })
						},
					)
				} else {
					return xaAirOptLCmpOpP(op)
				}
			}()
			vinfo := func() any {
				if ((!(vctx1 == nil)) &&
					alTruthy(pred) &&
					(attrs == nil) &&
					(alLen(op) == 4) &&
					alTruthy(func() any {
						c2 := alAt(op, 2)
						return ((c2 == 101) || (c2 == 110))
					}()) &&
					((alLen(nth(1, vctx1)) > 0) || (alLen(nth(2, vctx1)) > 0))) {
					return xaAirOptGvnVpredInfo(op, iargs, attrs, vctx1)
				} else {
					return nil
				}
			}()
			known0 := func() any { if (alTruthy(pred) && alTruthy(avNonempty)) { return nth(3, alGet(avM, alCat("?", key))) }; return nil }()
			known := func() any { if ((known0 == nil) && (!(vinfo == nil)) && alTruthy(avNonempty)) { return xaAirOptGvnVpredLookup(vinfo, avM) }; return known0 }()
			if ((!(known == nil)) && (alTruthy(hi) || alTruthy(xaAirVTypeIsP(xaAirVDstType(dst), "b1")))) {
				src := xaAirInstSrc(ins)
				truth := alEq(known, alSym("true"))
				prefix := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
				return xaAirOptGvnInsts(
					insts,
					alWrap((i + 1)),
					n,
					av,
					cold,
					subst,
					alPut(tests, name, known),
					alCons(func() any { if alTruthy(hi) { return xaAirOptHB1FoldInst(dsts, src, attrs, truth) }; return xaAirOptLB1FoldInst(dsts, src, attrs, truth) }(), prefix),
					true,
					hi,
					valtbl,
					vctx1,
					lb1,
				)
			} else if (pairp(hit) &&
				alTruthy(xaAirTypeEqP(xaAirVDstType(dst), nth(1, hit))) &&
				(alTruthy(hi) || (!alTruthy(pred)) || alHas(lb1, alHead(hit))) &&
				((facts == nil) || alEqual(facts, nth(2, hit)))) {
				return xaAirOptGvnInsts(
					insts,
					alWrap((i + 1)),
					n,
					av,
					cold,
					alPut(subst, name, []any{alSym("var"), alHead(hit)}),
					tests,
					func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
					true,
					hi,
					valtbl,
					vctx1,
					lb1,
				)
			} else {
				nacc := func() any {
					if alTruthy(chg) {
						return alCons(ins, acc)
					} else if alTruthy(subChg) {
						return alCons(ins, xaAirOptGvnPrefix(insts, 0, i, nil))
					} else {
						return nil
					}
				}()
				vctx2 := func() any { if (vinfo == nil) { return vctx1 }; return []any{nth(0, vctx1), nth(1, vctx1), nth(2, vctx1), alPut(nth(3, vctx1), name, vinfo)} }()
				return xaAirOptGvnInsts(
					insts,
					alWrap((i + 1)),
					n,
					func() any { if (hit == nil) { return xaAirOptGvnAvAdd(av, key, xaAirOptGvnDef(dst, facts)) }; return av }(),
					cold,
					subst,
					func() any { if alTruthy(pred) { return alPut(tests, name, key) }; return tests }(),
					nacc,
					subChg,
					hi,
					valtbl,
					vctx2,
					func() any { if ((!alTruthy(hi)) && alTruthy(pred)) { return alPut(lb1, name, true) }; return lb1 }(),
				)
			}
		}
	}
}

// Applies branch outcome (and logical complement for proven-fixnum AIR-H comparisons) on just the corresponding edge.
func xaAirOptGvnInEdge(state any, bname any) any {
	av := alHead(state)
	br := alTail(state)
	if ((!pairp(br)) || alEq(alHead(br), alSym("only"))) {
		return av
	} else {
		key := nth(0, br)
		truth := func() any {
			if alEqual(bname, nth(1, br)) {
				return alSym("true")
			} else if alEqual(bname, nth(2, br)) {
				return alSym("false")
			} else {
				return nil
			}
		}()
		if (truth == nil) {
			return av
		} else {
			def := alGet(alVecRef(av, 0), key)
			av1 := xaAirOptGvnAvPut(av, alCat("?", key), []any{alHead(def), nth(1, def), nth(2, def), truth})
			nkey := xaAirOptGvnNegKey(key)
			av2 := func() any {
				if (nkey == nil) {
					return av1
				} else {
					ndef := alGet(alVecRef(av, 0), nkey)
					origin := func() any { if (ndef == nil) { return def }; return ndef }()
					return xaAirOptGvnAvPut(
						av1,
						alCat("?", nkey),
						[]any{
							alHead(origin),
							nth(1, origin),
							nth(2, origin),
							func() any { if alEq(truth, alSym("true")) { return alSym("false") }; return alSym("true") }(),
						},
					)
				}
			}()
			if pairp(alTail(alTail(alTail(br)))) {
				return xaAirOptGvnVpredEdge(av2, nth(3, br), alEq(truth, alSym("true")))
			} else {
				return av2
			}
		}
	}
}

// Fast GVN join with dead-edge skipping enabled only after a branch fold (`has-dead-p`).
// local
func xaAirOptGvnInOpt(preds any, exitM any, bname any, hasDeadP any) any {
	if (!pairp(preds)) {
		return xaAirOptGvnAvEmpty()
	} else {
		state := alGet(exitM, alHead(preds))
		if (state == nil) {
			return xaAirOptGvnAvEmpty()
		} else if (alTail(preds) == nil) {
			if (alTail(state) == nil) {
				return alHead(state)
			} else if (alTruthy(hasDeadP) && alTruthy(xaAirOptGvnEdgeDeadP(state, bname))) {
				return alSym("dead")
			} else {
				return xaAirOptGvnInEdge(state, bname)
			}
		} else if alTruthy(hasDeadP) {
			return xaAirOptGvnInMulti(preds, exitM, bname)
		} else if ((!pairp(alTail(state))) && (alVecRef(alHead(state), 2) == 0)) {
			return xaAirOptGvnAvEmpty()
		} else if (!(alTruthy(xaAirOptGvnPredsOkP(alTail(preds), exitM)))) {
			return xaAirOptGvnAvEmpty()
		} else {
			return xaAirOptGvnInRest(alTail(preds), exitM, bname, xaAirOptGvnInEdge(state, bname))
		}
	}
}

// Starts handler or loop-entry paths without facts not proven on each incoming edge; skips dead edges folded away in RPO.
func xaAirOptGvnIn(preds any, exitM any, bname any) any {
	return xaAirOptGvnInOpt(preds, exitM, bname, true)
}

// Describes a branch only if its defining test is still available after walking the block.
func xaAirOptGvnBranch(term any, av any, tests any) any {
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br") && (alLen(alVecRef(av, 0)) > 0)) {
		args := xaAirTermArgs(term)
		c := alHead(args)
		name := func() any { if alEq(xaAirVOpTag(c), alSym("var")) { return xaAirVOpArg1(c) }; return nil }()
		key := func() any { if (name == nil) { return nil }; return alGet(tests, name) }()
		tn := xaAirVOpArg1(nth(1, args))
		fn := xaAirVOpArg1(nth(2, args))
		if (stringp(key) && (!(alEqual(tn, fn))) && alEqual(alHead(alGet(alVecRef(av, 0), key)), name)) {
			return []any{key, tn, fn}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Folds a branch using its known predicate or collapses two identical edges.
func xaAirOptGvnTerm(term any, av any, tests any) any {
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) {
		args := xaAirTermArgs(term)
		c := alHead(args)
		name := func() any { if alEq(xaAirVOpTag(c), alSym("var")) { return xaAirVOpArg1(c) }; return nil }()
		key := func() any { if (name == nil) { return nil }; return alGet(tests, name) }()
		avM := alVecRef(av, 0)
		edge := func() any { if (stringp(key) && (alLen(avM) > 0)) { return alGet(avM, alCat("?", key)) }; return nil }()
		truth := func() any { if stringp(key) { return func() any { if alEqual(name, alHead(edge)) { return nth(3, edge) }; return nil }() }; return key }()
		a := nth(1, args)
		b := nth(2, args)
		if (alEq(truth, alSym("true")) || alEqual(a, b)) {
			return xaAirMkTerm("jump", []any{a}, xaAirTermSrc(term), xaAirTermAttrs(term))
		} else if alEq(truth, alSym("false")) {
			return xaAirMkTerm("jump", []any{b}, xaAirTermSrc(term), xaAirTermAttrs(term))
		} else {
			return term
		}
	} else {
		return term
	}
}

// True when a terminator names no successor block (`ret`, `trap`, tail calls): its block's exit state is never read.
func xaAirOptGvnNoSuccP(term any) any {
	return alOr((term == nil), func() any { return xaAirOptGvnNoBlkrefP(xaAirTermArgs(term)) })
}

// True when no operand is a `blk-ref` or `sw-arm` CFG edge.
func xaAirOptGvnNoBlkrefP(args any) any {
	if (args == nil) {
		return true
	} else if (pairp(alHead(args)) &&
		(alEq(alHead(alHead(args)), alSym("blk-ref")) || alEq(alHead(alHead(args)), alSym("sw-arm")))) {
		return nil
	} else {
		return xaAirOptGvnNoBlkrefP(alTail(args))
	}
}

// Visits reachable blocks in RPO, keeping separate availability, copy, and predicate tables. An instruction-free
// terminal (a shared trap or bare `ret`) cannot introduce a normal or exceptional successor. Rewrite any operands but
// skip its potentially quadratic predecessor intersection, instruction walk, and unused exit-state insertion.
// local
// !unique: edits: !map
func xaAirOptGvnRpoOpt(rpo any, blocks []any, predM any, exitM any, subst any, tests any, edits map[any]any, cfgChg any, hi any, valtbl any, hasHnd any, vctx any) any {
	if (rpo == nil) {
		return []any{subst, edits, cfgChg, exitM, tests}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		bparams := xaAirBlkParams(blk)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		term0 := xaAirBlkTerm(blk)
		battrs := xaAirBlkAttrs(blk)
		if ((ni == 0) && alTruthy(xaAirOptGvnNoSuccP(term0))) {
			nt := func() any { if (alLen(subst) == 0) { return term0 }; return xaAirOptSubstTerm(term0, subst) }()
			return xaAirOptGvnRpoOpt(
				alTail(rpo),
				blocks,
				predM,
				exitM,
				subst,
				tests,
				func() any { if alEq(nt, term0) { return edits }; return alPut(edits, b, xaAirMkBlk(b, bname, bparams, insts, nt, battrs)) }(),
				cfgChg,
				hi,
				valtbl,
				hasHnd,
				vctx,
			)
		} else {
			preds := func() any { if ((b == 0) || (alTruthy(hasHnd) && alTruthy(xaAirOptTagsHasP(battrs, "handler")))) { return nil }; return alGet(predM, b) }()
			in := xaAirOptGvnInOpt(preds, exitM, bname, cfgChg)
			if alEq(in, alSym("dead")) {
				ni2 := func() any { if (alLen(subst) == 0) { return insts }; return xaAirOptSubstInstsIfChanged(insts, 0, ni, subst) }()
				nt2 := func() any { if (alLen(subst) == 0) { return term0 }; return xaAirOptSubstTerm(term0, subst) }()
				return xaAirOptGvnRpoOpt(
					alTail(rpo),
					blocks,
					predM,
					alPut(exitM, b, alCons(xaAirOptGvnAvEmpty(), alSym("dead"))),
					subst,
					tests,
					func() any { if (alEq(ni2, insts) && alEq(nt2, term0)) { return edits }; return alPut(edits, b, xaAirMkBlk(b, bname, bparams, ni2, nt2, battrs)) }(),
					cfgChg,
					hi,
					valtbl,
					hasHnd,
					vctx,
				)
			} else {
				ir := xaAirOptGvnInsts(
					insts,
					0,
					ni,
					in,
					alAnd((!alTruthy(hi)), func() any { return xaAirOptTagsHasP(battrs, "cold") }),
					subst,
					tests,
					nil,
					nil,
					hi,
					valtbl,
					vctx,
					map[any]any{},
				)
				av := nth(1, ir)
				nsubst := nth(2, ir)
				ntests := nth(3, ir)
				nvctx := nth(5, ir)
				term := func() any { if (alLen(nsubst) == 0) { return term0 }; return xaAirOptSubstTerm(term0, nsubst) }()
				nterm := xaAirOptGvnTerm(term, av, ntests)
				edP := alOr(nth(4, ir), func() any { return (!(alEq(nterm, term0))) })
				noS := xaAirOptGvnNoSuccP(nterm)
				foldedJ := ((!alTruthy(noS)) && (!(alEq(nterm, term))) && alEqual(alStr(xaAirTermOp(nterm)), "jump"))
				br0 := func() any { if (alTruthy(noS) || alTruthy(foldedJ)) { return nil }; return xaAirOptGvnBranchEx(nterm, av, ntests, nth(6, ir)) }()
				br1 := func() any {
					if alTruthy(foldedJ) {
						return alCons(alSym("only"), xaAirVOpArg1(alHead(xaAirTermArgs(nterm))))
					} else if ((br0 == nil) || (nvctx == nil) || (alLen(nth(3, nvctx)) == 0)) {
						return br0
					} else {
						vi := alGet(nth(3, nvctx), xaAirVOpArg1(alHead(xaAirTermArgs(nterm))))
						if (vi == nil) {
							return br0
						} else {
							return []any{nth(0, br0), nth(1, br0), nth(2, br0), vi}
						}
					}
				}()
				return xaAirOptGvnRpoOpt(
					alTail(rpo),
					blocks,
					predM,
					func() any { if alTruthy(noS) { return exitM }; return alPut(exitM, b, alCons(av, br1)) }(),
					nsubst,
					ntests,
					func() any { if alTruthy(edP) { return alPut(edits, b, xaAirMkBlk(b, bname, bparams, nth(0, ir), nterm, battrs)) }; return edits }(),
					alOr(cfgChg, func() any { return (!(alEq(nterm, term))) }),
					hi,
					valtbl,
					hasHnd,
					nvctx,
				)
			}
		}
	}
}

// Compatibility wrapper running GVN RPO walk with handler checks enabled.
func xaAirOptGvnRpo(rpo any, blocks any, predM any, exitM any, subst any, tests any, edits any, cfgChg any, hi any, valtbl any) any {
	return xaAirOptGvnRpoOpt(
		rpo,
		blocks,
		predM,
		exitM,
		subst,
		tests,
		func() any { if (alLen(edits) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(edits), edits, map[any]any{}) }(),
		cfgChg,
		hi,
		valtbl,
		true,
		func() any { if alTruthy(hi) { return nil }; return []any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}} }(),
	)
}

// In-place `!map` predecessor-edge builder for `xa-air-opt-gvn-preds-opt`; returns `nil` on `h.case`.
// local
// !unique: preds: !map
func xaAirOptGvnPredsU(rpo any, blocks []any, blkidx any, scanInstsP any, b int64, targs any, insts any, i int64, ni int64, abArgs any, preds map[any]any) any {
	if pairp(targs) {
		a := alHead(targs)
		tag := func() any { if pairp(a) { return alHead(a) }; return nil }()
		s := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return alGet(blkidx, nth(1, a))
			} else if alEq(tag, alSym("sw-arm")) {
				bref := nth(2, a)
				if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) {
					return alGet(blkidx, nth(1, bref))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		prev := func() any { if (s == nil) { return nil }; return alGet(preds, s) }()
		skip := ((s == nil) || alEq(prev, alSym("handler")) || (pairp(prev) && (alHead(prev) == b)))
		return xaAirOptGvnPredsU(
			rpo,
			blocks,
			blkidx,
			scanInstsP,
			b,
			alTail(targs),
			insts,
			i,
			ni,
			nil,
			func() any { if alTruthy(skip) { return preds }; return alPut(preds, s, alCons(b, prev)) }(),
		)
	} else if pairp(abArgs) {
		a := alHead(abArgs)
		ref := func() any { if alEq(xaAirVOpTag(a), alSym("sw-arm")) { return nth(2, a) }; return a }()
		s := func() any { if alEq(xaAirVOpTag(ref), alSym("blk-ref")) { return alGet(blkidx, nth(1, ref)) }; return nil }()
		return xaAirOptGvnPredsU(
			rpo,
			blocks,
			blkidx,
			scanInstsP,
			b,
			nil,
			insts,
			i,
			ni,
			alTail(abArgs),
			func() any { if (s == nil) { return preds }; return alPut(preds, s, alSym("handler")) }(),
		)
	} else if (i < ni) {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		if (alEqual(op, "h.case") || alEq(op, alSym("h.case"))) {
			return nil
		} else if (alEqual(op, "h.catch.enter") || alEq(op, alSym("h.catch.enter"))) {
			return xaAirOptGvnPredsU(
				rpo,
				blocks,
				blkidx,
				scanInstsP,
				b,
				nil,
				insts,
				alWrap((i + 1)),
				ni,
				xaAirInstArgs(ins),
				preds,
			)
		} else {
			return xaAirOptGvnPredsU(
				rpo,
				blocks,
				blkidx,
				scanInstsP,
				b,
				nil,
				insts,
				alWrap((i + 1)),
				ni,
				nil,
				preds,
			)
		}
	} else if (rpo == nil) {
		return preds
	} else {
		nb := alHead(rpo)
		blk := alVecRef(blocks, nb)
		term := xaAirBlkTerm(blk)
		is := func() any { if alTruthy(scanInstsP) { return xaAirBlkInsts(blk) }; return nil }()
		return xaAirOptGvnPredsU(
			alTail(rpo),
			blocks,
			blkidx,
			scanInstsP,
			nb,
			func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }(),
			is,
			0,
			func() any { if (is == nil) { return 0 }; return alLen(is) }(),
			nil,
			preds,
		)
	}
}

// Builds predecessor lists from reachable blocks, skipping instruction scans when no handler/h.case is possible.
func xaAirOptGvnPredsOpt(rpo any, blocks any, blkidx any, preds any, scanInstsP any) any {
	if (preds == nil) {
		return nil
	} else {
		return xaAirOptGvnPredsU(
			rpo,
			blocks,
			blkidx,
			scanInstsP,
			0,
			nil,
			nil,
			0,
			0,
			nil,
			func() any { if (alLen(preds) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(preds), preds, map[any]any{}) }(),
		)
	}
}

// Runs availability-driven GVN and branch folding; tracks `h.refine` / `vtag` predicates only when `vtrack-p` is true.
// local
func xaAirOptGvnOptAuxV(blocks any, blkidx any, rrOpt any, hi any, valtbl any, hasHnd any, scanBodyP any, vtrackP any) any {
	nb := alLen(blocks)
	if (!(alTruthy(xaAirOptGvnCandsBlksP(blocks, 0, nb, 0, hi)))) {
		return []any{blocks, nil, nil, rrOpt, nil}
	} else if ((nb == 1) &&
		(!alTruthy(hi)) &&
		(!alTruthy(hasHnd)) &&
		(!alTruthy(scanBodyP)) &&
		alTruthy(xaAirOptGvnNoSuccP(xaAirBlkTerm(alVecRef(blocks, 0))))) {
		blk := alVecRef(blocks, 0)
		insts := xaAirBlkInsts(blk)
		term0 := xaAirBlkTerm(blk)
		battrs := xaAirBlkAttrs(blk)
		ir := xaAirOptGvnInsts(
			insts,
			0,
			alLen(insts),
			xaAirOptGvnAvEmpty(),
			xaAirOptTagsHasP(battrs, "cold"),
			map[any]any{},
			map[any]any{},
			nil,
			nil,
			nil,
			valtbl,
			func() any { if alTruthy(vtrackP) { return []any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}} }; return nil }(),
			map[any]any{},
		)
		nsubst := nth(2, ir)
		term := func() any { if (alLen(nsubst) == 0) { return term0 }; return xaAirOptSubstTerm(term0, nsubst) }()
		if (alTruthy(nth(4, ir)) || (!(alEq(term, term0)))) {
			return []any{
				[]any{xaAirMkBlk(0, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, ir), term, battrs)},
				true,
				nil,
				rrOpt,
				nil,
			}
		} else {
			return []any{blocks, nil, nil, rrOpt, nil}
		}
	} else {
		rrIn := func() any { if (rrOpt == nil) { return xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd) }; return rrOpt }()
		rpo := alHead(rrIn)
		predM := xaAirOptGvnPredsOpt(
			rpo,
			blocks,
			blkidx,
			map[any]any{},
			alOr(hi, func() any { return alOr(hasHnd, func() any { return scanBodyP }) }),
		)
		if (predM == nil) {
			return []any{blocks, nil, nil, rrIn, nil}
		} else {
			rr := xaAirOptGvnRpoOpt(
				rpo,
				blocks,
				predM,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
				hi,
				valtbl,
				hasHnd,
				func() any { if alTruthy(vtrackP) { return []any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}} }; return nil }(),
			)
			subst := nth(0, rr)
			edits := nth(1, rr)
			aux := []any{nth(3, rr), nth(4, rr), predM, rrIn, nth(2, rr)}
			if (alLen(edits) == 0) {
				return []any{blocks, nil, nil, rrIn, aux}
			} else {
				merged := xaAirOptHMergeBlks(blocks, 0, nb, edits, nil)
				allVis := (xaListLen(rpo) == nb)
				cfgChg := nth(2, rr)
				return []any{
					func() any { if ((alLen(subst) == 0) || alTruthy(allVis)) { return merged }; return xaAirOptApplySubstBlks(merged, 0, nb, subst, nil) }(),
					true,
					cfgChg,
					func() any { if alTruthy(cfgChg) { return nil }; return rrIn }(),
					aux,
				}
			}
		}
	}
}

// Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p; returns (blocks changed
// cfg-changed rpo-pair aux), preserving any RPO rebuilt here when edges did not change.
func xaAirOptGvnOptAux(blocks any, blkidx any, rrOpt any, hi any, valtbl any, hasHnd any, scanBodyP any) any {
	return xaAirOptGvnOptAuxV(blocks, blkidx, rrOpt, hi, valtbl, hasHnd, scanBodyP, (!alTruthy(hi)))
}

// Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p;
// returns (blocks changed cfg-changed rpo-pair) preserving any RPO rebuilt here when edges did not change.
func xaAirOptGvnOpt(blocks any, blkidx any, rrOpt any, hi any, valtbl any, hasHnd any, scanBodyP any) any {
	r := xaAirOptGvnOptAux(blocks, blkidx, rrOpt, hi, valtbl, hasHnd, scanBodyP)
	return []any{nth(0, r), nth(1, r), nth(2, r), nth(3, r)}
}

// Jump threading over GVN facts (AIR-H and AIR-L)
// A join instruction can be bypassed only when it is pure and non-trapping: zero effects, zero op flags (rejecting
// loads, stores, volatiles, fences, calls, traps, and divs), not `l.load.imm`, not protected, no explicit effects.
func xaAirOptJtPureInstsP(insts any, i any, n any, hi any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		attrs := xaAirInstAttrs(ins)
		info := xaAirOpInfo(op)
		if ((!(info == nil)) &&
			(!(alEqual(op, "l.load.imm"))) &&
			(alTruthy(hi) || (alEqual(nth(0, info), "l") && (xaAirInstFacts(ins) == nil))) &&
			(((nth(4, info) == 0) && (nth(5, info) == 0)) ||
				(alTruthy(hi) && alTruthy(xaAirOptHFix2CmpP(op)) && alTruthy(xaAirOptHBothFixAttrsP(attrs)))) &&
			(!alTruthy(xaAirOptProtectedOpP(op))) &&
			(!alTruthy(xaAirOptGvnSpecialAttrsP(attrs)))) {
			return xaAirOptJtPureInstsP(insts, alWrap((i + 1)), n, hi)
		} else {
			return nil
		}
	}
}

// Returns (cond-name t-ref f-ref) when a block is a bypassable two-way join: not a handler or a loop header, at most
// `lim` pure non-trapping instructions, and a `br` on a var between two distinct blk-refs not naming the block itself.
func xaAirOptJtCand(blk any, lim int64, hi any) any {
	term := xaAirBlkTerm(blk)
	insts := xaAirBlkInsts(blk)
	battrs := xaAirBlkAttrs(blk)
	bname := xaAirBlkName(blk)
	if ((!(term == nil)) &&
		alEqual(alStr(xaAirTermOp(term)), "br") &&
		(alLen(insts) <= lim) &&
		(!(alTruthy(xaAirOptTagsHasP(battrs, "handler")))) &&
		(!(alTruthy(xaAirOptTagsHasP(battrs, "loop-header"))))) {
		targs := xaAirTermArgs(term)
		c := nth(0, targs)
		tr := nth(1, targs)
		fr := nth(2, targs)
		if (alEq(xaAirVOpTag(c), alSym("var")) &&
			alEq(xaAirVOpTag(tr), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(fr), alSym("blk-ref")) &&
			(!(alEqual(xaAirVOpArg1(tr), xaAirVOpArg1(fr)))) &&
			(!(alEqual(xaAirVOpArg1(tr), bname))) &&
			(!(alEqual(xaAirVOpArg1(fr), bname))) &&
			alTruthy(xaAirOptJtPureInstsP(insts, 0, alLen(insts), hi))) {
			return []any{xaAirVOpArg1(c), tr, fr}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Lists non-entry candidate joins: up to eight pure instructions at AIR-H, or up to four pure instructions at AIR-L.
// Reject CFG backedges even without a loop-header attr: incoming args and GVN facts can refer to a prior
// execution of the join, but the edge evaluator keys both executions by the same SSA names.
func xaAirOptJtFindCands(blocks any, b any, nb any, predM any, rpoNum any, hi any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		lim := func() any { if alTruthy(hi) { return 8 }; return 4 }()
		ps := func() any { if ((b > 0) && (alLen(xaAirBlkInsts(blk)) <= lim)) { return alGet(predM, b) }; return nil }()
		cand := func() any {
			if (pairp(ps) &&
				pairp(alTail(ps)) &&
				(!(alTruthy(xaAirOptHHasBackedgeP(ps, xaAirOptRnGet(rpoNum, b), rpoNum))))) {
				return xaAirOptJtCand(blk, lim, hi)
			} else {
				return nil
			}
		}()
		return xaAirOptJtFindCands(
			blocks,
			alWrap((b + 1)),
			nb,
			predM,
			rpoNum,
			hi,
			func() any { if (cand == nil) { return acc }; return alCons(alCons(b, cand), acc) }(),
		)
	}
}

// Low three bits (the tag) of an integer word, BigInt-safe so an out-of-range constant can never reach `fxand`.
func xaAirOptJtLow3(n any) any {
	if alTruthy(xaAirLFixnumFits(n)) {
		return (n & 7)
	} else {
		r := alMod(n, 8)
		if (r < 0) {
			return (r + 8)
		} else {
			return r
		}
	}
}

// Value info used by threading evaluation: ('b . n) exact word bits (always fixnum-sized), ('t . k) known low-3-bit
// tag, or nil. Reads an immediate as a raw i64 (`raw`, AIR-L ops) or as a tagged fixnum (AIR-H ops and h.const);
// a fixnum outside +-2^57 has a tagged word beyond the fixnum range, so it yields only its tag 0.
func xaAirOptJtImmInfo(o any, raw any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("imm-i")) {
		n := xaAirVOpArg1(o)
		if (!(numberp(n) && (!f64p(n)) && alTruthy(xaAirLFixnumFits(n)))) {
			return nil
		} else if alTruthy(raw) {
			return alCons(alSym("b"), n)
		} else if ((n >= -144115188075855872) && (n <= 144115188075855871)) {
			return alCons(alSym("b"), (n * 8))
		} else {
			return alCons(true, 0)
		}
	} else if alEq(tg, alSym("imm-nil")) {
		return alCons(alSym("b"), 7)
	} else if (alEq(tg, alSym("imm-t")) || alEq(tg, alSym("imm-sym"))) {
		return xaAirOptJtFactsInfo([]any{[]any{"kind", "symbol"}})
	} else {
		return nil
	}
}

// Derives value info from a fact list (fix, tag or kind facts); a tag-7 value is exactly nil.
func xaAirOptJtFactsInfo(flist any) any {
	tg := xaAirOptHFactsKnownTag(flist)
	if (tg == 7) {
		return alCons(alSym("b"), 7)
	} else if (tg >= 0) {
		return alCons(true, tg)
	} else {
		return nil
	}
}

// Value info proven by a val-producing definition: constants, pointer tagging, fixnum words, or its facts.
func xaAirOptJtDefInfo(ins any) any {
	op0 := xaAirInstOp(ins)
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	args := xaAirInstArgs(ins)
	if (alEqual(op, "h.const") && pairp(args)) {
		ci := xaAirOptJtImmInfo(alHead(args), nil)
		if (ci == nil) {
			return xaAirOptJtFactsInfo(xaAirInstFacts(ins))
		} else {
			return ci
		}
	} else if (alEqual(op, "l.tag") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
		tg := xaAirVOpArg1(nth(1, args))
		if (!(numberp(tg) && (tg >= 0) && (tg <= 6))) {
			return nil
		} else {
			return alCons(true, tg)
		}
	} else if alEqual(op, "l.fix.word") {
		return alCons(true, 0)
	} else {
		return xaAirOptJtFactsInfo(xaAirInstFacts(ins))
	}
}

// Records value info for val block parameters carrying fix/tag/kind facts.
func xaAirOptJtParamInfo(params any, cst any) any {
	if (params == nil) {
		return cst
	} else {
		p := alHead(params)
		inf := func() any { if alEqual(alStr(xaAirVParamType(p)), "val") { return xaAirOptJtFactsInfo(xaAirVParamFacts(p)) }; return nil }()
		return xaAirOptJtParamInfo(
			alTail(params),
			func() any { if (inf == nil) { return cst }; return alPut(cst, xaAirVParamName(p), inf) }(),
		)
	}
}

// Records value info for every single-destination val or constant i64 definition in a block's instructions.
func xaAirOptJtInstInfo(insts any, i any, n any, cst any) any {
	if (i >= n) {
		return cst
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		dty := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alStr(xaAirVDstType(alHead(dsts))) }; return "" }()
		inf := func() any {
			if alEqual(dty, "val") {
				return xaAirOptJtDefInfo(ins)
			} else if (alEqual(dty, "i64") &&
				alEqual(alStr(xaAirInstOp(ins)), "l.add") &&
				pairp(xaAirInstArgs(ins)) &&
				pairp(alTail(xaAirInstArgs(ins))) &&
				alEqual(nth(1, xaAirInstArgs(ins)), []any{alSym("imm-i"), 0})) {
				return xaAirOptJtImmInfo(alHead(xaAirInstArgs(ins)), true)
			} else {
				return nil
			}
		}()
		return xaAirOptJtInstInfo(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (inf == nil) { return cst }; return alPut(cst, xaAirVDstName(alHead(dsts)), inf) }(),
		)
	}
}

// Records value info for one block's parameters and instructions unless the block was already scanned.
func xaAirOptJtScanBlk(blocks any, b any, cst any) any {
	if (!(alGet(cst, b) == nil)) {
		return cst
	} else {
		blk := alVecRef(blocks, b)
		c1 := xaAirOptJtParamInfo(xaAirBlkParams(blk), alPut(cst, b, true))
		insts := xaAirBlkInsts(blk)
		return xaAirOptJtInstInfo(insts, 0, alLen(insts), c1)
	}
}

// Records value info for a list of block ids.
func xaAirOptJtScanBlks(blocks any, bs any, cst any) any {
	if (!pairp(bs)) {
		return cst
	} else {
		return xaAirOptJtScanBlks(blocks, alTail(bs), xaAirOptJtScanBlk(blocks, alHead(bs), cst))
	}
}

// Builds the name -> value-info map from candidate joins and their predecessors only (where edge constants are
// defined), keeping the threader linear in the size of the candidate neighbourhoods for both AIR-H and AIR-L.
func xaAirOptJtConstScan(cands any, blocks any, predM any, cst any) any {
	if (cands == nil) {
		return cst
	} else {
		b := alHead(alHead(cands))
		return xaAirOptJtConstScan(
			alTail(cands),
			blocks,
			predM,
			xaAirOptJtScanBlks(blocks, alGet(predM, b), xaAirOptJtScanBlk(blocks, b, cst)),
		)
	}
}

// Resolves an operand to value info: evaluated join results first, then scanned definitions, declared facts, and
// immediates. `cst` is (info-map . valtbl).
func xaAirOptJtInfo(o any, raw any, kap any, cst any) any {
	if alEq(xaAirVOpTag(o), alSym("var")) {
		nm := xaAirVOpArg1(o)
		k := xaAirOptJtAget(kap, nm)
		if (!(k == nil)) {
			return k
		} else {
			c := alGet(alHead(cst), nm)
			if (c == nil) {
				return xaAirOptJtValFactsInfo(nm, alTail(cst))
			} else {
				return c
			}
		}
	} else {
		return xaAirOptJtImmInfo(o, raw)
	}
}

// Value info from the declared facts of a val-typed SSA name, or nil for any other type.
func xaAirOptJtValFactsInfo(nm any, valtbl any) any {
	e := xaAirVValEntry(nm, valtbl)
	if (pairp(e) && alTruthy(xaAirVTypeIsP(nth(1, e), "val"))) {
		return xaAirOptJtFactsInfo(nth(2, e))
	} else {
		return nil
	}
}

// Wraps a boolean as exact b1 value info.
func xaAirOptJtB1(v any) any {
	return alCons(alSym("b"), func() any { if alTruthy(v) { return 1 }; return 0 }())
}

// Equality (`eqp`) or inequality of two operands: same var, two exact words, or a word whose tag rules out the other.
func xaAirOptJtEqInfo(eqp any, a0 any, a1 any, a any, b any) any {
	same := func() any {
		if (alEq(xaAirVOpTag(a0), alSym("var")) &&
			alEq(xaAirVOpTag(a1), alSym("var")) &&
			alEqual(xaAirVOpArg1(a0), xaAirVOpArg1(a1))) {
			return alSym("yes")
		} else if ((a == nil) || (b == nil)) {
			return nil
		} else if (alEq(alHead(a), alSym("b")) && alEq(alHead(b), alSym("b"))) {
			if (alTail(a) == alTail(b)) {
				return alSym("yes")
			} else {
				return alSym("no")
			}
		} else if (alEq(alHead(a), alSym("b")) && alEq(alHead(b), true)) {
			if (xaAirOptJtLow3(alTail(a)) == alTail(b)) {
				return nil
			} else {
				return alSym("no")
			}
		} else if (alEq(alHead(a), true) && alEq(alHead(b), alSym("b"))) {
			if (xaAirOptJtLow3(alTail(b)) == alTail(a)) {
				return nil
			} else {
				return alSym("no")
			}
		} else if (!(alTail(a) == alTail(b))) {
			return alSym("no")
		} else {
			return nil
		}
	}()
	if (same == nil) {
		return nil
	} else {
		return xaAirOptJtB1(func() any { if alTruthy(eqp) { return alEq(same, alSym("yes")) }; return alEq(same, alSym("no")) }())
	}
}

// Bitwise and of two infos: fixnum-sized exact words fold, and masking a word with 7 yields its tag.
func xaAirOptJtAndInfo(a any, b any) any {
	if (alEq(alHead(a), alSym("b")) && alEq(alHead(b), alSym("b"))) {
		if (alTruthy(xaAirLFixnumFits(alTail(a))) && alTruthy(xaAirLFixnumFits(alTail(b)))) {
			return alCons(alSym("b"), (alTail(a) & alTail(b)))
		} else if (alTail(b) == 7) {
			return alCons(alSym("b"), xaAirOptJtLow3(alTail(a)))
		} else if (alTail(a) == 7) {
			return alCons(alSym("b"), xaAirOptJtLow3(alTail(b)))
		} else {
			return nil
		}
	} else if (alEq(alHead(a), true) && alEq(alHead(b), alSym("b")) && (alTail(b) == 7)) {
		return alCons(alSym("b"), alTail(a))
	} else if (alEq(alHead(a), alSym("b")) && alEq(alHead(b), true) && (alTail(a) == 7)) {
		return alCons(alSym("b"), alTail(b))
	} else {
		return nil
	}
}

// Folds `h.is kind x` from x's value info through the AIR-H fact satisfaction and disjointness rules.
func xaAirOptJtIsInfo(kind any, x any) any {
	if (x == nil) {
		return nil
	} else {
		tg := func() any { if alEq(alHead(x), alSym("b")) { return xaAirOptJtLow3(alTail(x)) }; return alTail(x) }()
		f := func() any { if (tg == 0) { return "fix" }; return []any{"tag", tg} }()
		if alTruthy(xaAirOptHFactSatisfyP(f, kind)) {
			return xaAirOptJtB1(true)
		} else if alTruthy(xaAirOptHFactDisjointP(f, kind)) {
			return xaAirOptJtB1(nil)
		} else {
			return nil
		}
	}
}

// Evaluates one pure join instruction (operands already parameter-substituted) to value info, or nil when unknown.
// `dty` is the result type and `oty` the operand type of a raw AIR-L op: arithmetic, masking and ordered comparisons
// are evaluated only at i64, since narrower integer types wrap, and exact-word equality only on i64, val or ptr words.
// `l.fix.word` clears the low three bits (as both backends do).
func xaAirOptJtEvalOp(op any, args any, kap any, cst any, dty any, oty any) any {
	raw := ((alLen(op) > 1) && (alAt(op, 0) == 108))
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	a1 := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
	a := func() any { if (a0 == nil) { return nil }; return xaAirOptJtInfo(a0, raw, kap, cst) }()
	b := func() any { if (a1 == nil) { return nil }; return xaAirOptJtInfo(a1, raw, kap, cst) }()
	if alEqual(op, "h.const") {
		return a
	} else if alEqual(op, "l.val.bits") {
		if alEq(xaAirVOpTag(a0), alSym("var")) {
			return a
		} else {
			return nil
		}
	} else if alEqual(op, "l.fix.word") {
		if (pairp(a) && alEq(alHead(a), alSym("b"))) {
			return alCons(alSym("b"), (alTail(a) - xaAirOptJtLow3(alTail(a))))
		} else {
			return alCons(true, 0)
		}
	} else if alEqual(op, "h.null?") {
		if (a == nil) {
			return nil
		} else if alEq(alHead(a), alSym("b")) {
			return xaAirOptJtB1((alTail(a) == 7))
		} else {
			return xaAirOptJtB1((alTail(a) == 7))
		}
	} else if alEqual(op, "h.is") {
		if alEq(xaAirVOpTag(a0), alSym("imm-kind")) {
			return xaAirOptJtIsInfo(xaAirVOpArg1(a0), b)
		} else {
			return nil
		}
	} else if (alEqual(op, "h.eq") || alEqual(op, "h.ne")) {
		return xaAirOptJtEqInfo(alEqual(op, "h.eq"), a0, a1, a, b)
	} else if (alEqual(op, "l.eq") || alEqual(op, "l.ne")) {
		ok := alOr(
			xaAirVTypeIsP(oty, "i64"),
			func() any {
				return alOr(xaAirVTypeIsP(oty, "val"), func() any { return xaAirVTypeIsP(oty, "ptr") })
			},
		)
		return xaAirOptJtEqInfo(
			alEqual(op, "l.eq"),
			a0,
			a1,
			func() any { if alTruthy(ok) { return a }; return nil }(),
			func() any { if alTruthy(ok) { return b }; return nil }(),
		)
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else if alEqual(op, "l.and") {
		if alTruthy(xaAirVTypeIsP(dty, "i64")) {
			return xaAirOptJtAndInfo(a, b)
		} else {
			return nil
		}
	} else if (!(alEq(alHead(a), alSym("b")) && alEq(alHead(b), alSym("b")))) {
		return nil
	} else if alTruthy(xaAirOptLCmpOpP(op)) {
		if alTruthy(xaAirVTypeIsP(oty, "i64")) {
			return xaAirOptJtB1(alTail(xaAirOptLEvalCmp(op, alTail(a), alTail(b))))
		} else {
			return nil
		}
	} else if alTruthy(xaAirOptLBinOpP(op)) {
		if alTruthy(xaAirVTypeIsP(dty, "i64")) {
			r := xaAirOptLEvalBin(op, alTail(a), alTail(b))
			if ((!(r == nil)) && alTruthy(xaAirLFixnumFits(alTail(r)))) {
				return alCons(alSym("b"), alTail(r))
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

// Type of the first SSA var among an instruction's operands, or nil when it has none.
func xaAirOptJtOpndTy(args any, valtbl any) any {
	if (args == nil) {
		return nil
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("var")) {
		return xaAirVValType(xaAirVOpArg1(alHead(args)), valtbl)
	} else {
		return xaAirOptJtOpndTy(alTail(args), valtbl)
	}
}

// Looks up a name in a small association list of (name . value) bindings, or nil.
func xaAirOptJtAget(al any, nm any) any {
	if (al == nil) {
		return nil
	} else if alEqual(alHead(alHead(al)), nm) {
		return alTail(alHead(al))
	} else {
		return xaAirOptJtAget(alTail(al), nm)
	}
}

// Tests whether an operand list mentions a var bound in `sig`.
func xaAirOptJtArgsBoundP(args any, sig any) any {
	if (args == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		(!(xaAirOptJtAget(sig, xaAirVOpArg1(alHead(args))) == nil))) {
		return true
	} else {
		return xaAirOptJtArgsBoundP(alTail(args), sig)
	}
}

// Substitutes join parameters (and earlier reused join results) in an operand list, keeping it when none applies.
func xaAirOptJtSubstArgs(args any, sig any) any {
	if ((sig == nil) || (!(alTruthy(xaAirOptJtArgsBoundP(args, sig))))) {
		return args
	} else {
		return xaAirOptJtSubstArgsLoop(args, sig, nil)
	}
}

// Rebuilds an operand list with `sig` bindings applied.
func xaAirOptJtSubstArgsLoop(args any, sig any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		r := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirOptJtAget(sig, xaAirVOpArg1(a)) }; return nil }()
		return xaAirOptJtSubstArgsLoop(
			alTail(args),
			sig,
			alCons(func() any { if (r == nil) { return a }; return r }(), acc),
		)
	}
}

// Truth of GVN predicate `key` (or its logical complement) on the edge from a predecessor with exit state `st` into `bname`.
func xaAirOptJtKeyTruth(st any, bname any, key any) any {
	e := alGet(alVecRef(alHead(st), 0), alCat("?", key))
	tr := func() any { if pairp(e) { return nth(3, e) }; return nil }()
	br := alTail(st)
	if (!(tr == nil)) {
		return tr
	} else if ((!pairp(br)) || alEq(alHead(br), alSym("only")) || alEqual(nth(1, br), nth(2, br))) {
		return nil
	} else if alEqual(nth(0, br), key) {
		if alEqual(bname, nth(1, br)) {
			return alSym("true")
		} else if alEqual(bname, nth(2, br)) {
			return alSym("false")
		} else {
			return nil
		}
	} else {
		nk := xaAirOptGvnNegKey(key)
		if ((!(nk == nil)) && alEqual(nth(0, br), nk)) {
			if alEqual(bname, nth(1, br)) {
				return alSym("false")
			} else if alEqual(bname, nth(2, br)) {
				return alSym("true")
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Evaluates a join block's instructions along one edge: exact infos where computable, else GVN predicate truths and
// available equivalent values from the predecessor's exit state `st`. `sig` and `kap` are association lists.
// Returns (sig . kap).
func xaAirOptJtEvalInsts(insts any, i any, n any, sig any, kap any, st any, bname any, hi any, valtbl any, cst any) any {
	if (i >= n) {
		return alCons(sig, kap)
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		args0 := xaAirInstArgs(ins)
		args := xaAirOptJtSubstArgs(args0, sig)
		rawP := ((alLen(op) > 1) && (alAt(op, 0) == 108))
		info := func() any {
			if (d0 == nil) {
				return nil
			} else {
				return xaAirOptJtEvalOp(
					op,
					args,
					kap,
					cst,
					func() any { if alTruthy(rawP) { return xaAirVDstType(alHead(dsts)) }; return nil }(),
					func() any { if alTruthy(rawP) { return xaAirOptJtOpndTy(args0, valtbl) }; return nil }(),
				)
			}
		}()
		key := func() any { if (stringp(d0) && alTruthy(xaAirOptGvnOpP(op, hi))) { return xaAirOptGvnKey(op, args, xaAirInstAttrs(ins), hi, valtbl) }; return nil }()
		tr := func() any { if (key == nil) { return nil }; return xaAirOptJtKeyTruth(st, bname, key) }()
		hit := func() any { if (key == nil) { return nil }; return alGet(alVecRef(alHead(st), 0), key) }()
		return xaAirOptJtEvalInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if pairp(hit) { return alCons(alCons(d0, []any{alSym("var"), alHead(hit)}), sig) }; return sig }(),
			func() any {
				if ((!(info == nil)) && pairp(hit)) {
					return alCons(alCons(d0, info), alCons(alCons(alHead(hit), info), kap))
				} else if (!(info == nil)) {
					return alCons(alCons(d0, info), kap)
				} else if alEq(tr, alSym("true")) {
					return alCons(alCons(d0, xaAirOptJtB1(true)), kap)
				} else if alEq(tr, alSym("false")) {
					return alCons(alCons(d0, xaAirOptJtB1(nil)), kap)
				} else {
					return kap
				}
			}(),
			st,
			bname,
			hi,
			valtbl,
			cst,
		)
	}
}

// Decides a join's branch condition on one edge: exact evaluated info, else the GVN predicate truth of the
// (substituted) condition on the edge. Returns 'true, 'false or nil.
func xaAirOptJtCondTruth(c any, sig any, kap any, tests any, st any, bname any, cst any) any {
	r := xaAirOptJtAget(sig, c)
	cop := func() any { if (r == nil) { return []any{alSym("var"), c} }; return r }()
	inf := xaAirOptJtInfo(cop, true, kap, cst)
	if (pairp(inf) && alEq(alHead(inf), alSym("b")) && (alTail(inf) == 0)) {
		return alSym("false")
	} else if (pairp(inf) && alEq(alHead(inf), alSym("b")) && (alTail(inf) == 1)) {
		return alSym("true")
	} else if (!(alEq(xaAirVOpTag(cop), alSym("var")))) {
		return nil
	} else {
		tk := alGet(tests, xaAirVOpArg1(cop))
		if stringp(tk) {
			return xaAirOptJtKeyTruth(st, bname, tk)
		} else if (alEq(tk, alSym("true")) || alEq(tk, alSym("false"))) {
			return tk
		} else {
			return nil
		}
	}
}

// Returns a predecessor terminator's single blk-ref to block `bname` (jump or br only), or nil.
func xaAirOptJtEdgeRef(pblk any, bname any) any {
	term := xaAirBlkTerm(pblk)
	if (term == nil) {
		return nil
	} else {
		top := alStr(xaAirTermOp(term))
		if (!(alEqual(top, "jump") || alEqual(top, "br"))) {
			return nil
		} else {
			return xaAirOptJtEdgeRefLoop(xaAirTermArgs(term), bname, nil, 0)
		}
	}
}

// Scans terminator operands for blk-refs to `bname`, returning the ref only when there is exactly one.
func xaAirOptJtEdgeRefLoop(args any, bname any, found any, cnt int64) any {
	if (args == nil) {
		if (cnt == 1) {
			return found
		} else {
			return nil
		}
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref")) &&
		alEqual(xaAirVOpArg1(alHead(args)), bname)) {
		return xaAirOptJtEdgeRefLoop(alTail(args), bname, alHead(args), alWrap((cnt + 1)))
	} else {
		return xaAirOptJtEdgeRefLoop(alTail(args), bname, found, cnt)
	}
}

// Binds join parameter names to a predecessor's edge arguments as an association list.
func xaAirOptJtBindParams(params any, args any, sig any) any {
	if ((params == nil) || (args == nil)) {
		return sig
	} else {
		return xaAirOptJtBindParams(
			alTail(params),
			alTail(args),
			alCons(alCons(xaAirVParamName(alHead(params)), alHead(args)), sig),
		)
	}
}

// Decides one predecessor edge into candidate `cand` = (b c t-ref f-ref): returns (p b s-ref o-name sig0) when the
// branch outcome is known on that edge, else nil.
func xaAirOptJtDecideEdge(p any, pref any, cand any, blk any, st any, tests any, cst any, hi any, valtbl any) any {
	bparams := xaAirBlkParams(blk)
	pargs := xaAirVOpArg2(pref)
	if (!(xaListLen(bparams) == xaListLen(pargs))) {
		return nil
	} else {
		sig0 := xaAirOptJtBindParams(bparams, pargs, nil)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		ev := xaAirOptJtEvalInsts(insts, 0, alLen(insts), sig0, nil, st, bname, hi, valtbl, cst)
		truth := xaAirOptJtCondTruth(nth(1, cand), alHead(ev), alTail(ev), tests, st, bname, cst)
		tref := nth(2, cand)
		fref := nth(3, cand)
		if alEq(truth, alSym("true")) {
			return []any{p, alHead(cand), tref, xaAirVOpArg1(fref), sig0}
		} else if alEq(truth, alSym("false")) {
			return []any{p, alHead(cand), fref, xaAirVOpArg1(tref), sig0}
		} else {
			return nil
		}
	}
}

// Collects the decided predecessor edges of one candidate join.
func xaAirOptJtDecidePreds(preds any, cand any, blk any, blocks any, exitM any, tests any, cst any, hi any, valtbl any, acc any) any {
	if (preds == nil) {
		return acc
	} else {
		p := alHead(preds)
		st := alGet(exitM, p)
		pref := func() any {
			if ((st == nil) ||
				alTruthy(xaAirOptGvnEdgeDeadP(st, xaAirBlkName(blk))) ||
				((xaAirBlkParams(blk) == nil) &&
					((!pairp(alTail(st))) || alEq(alHead(alTail(st)), alSym("only"))) &&
					(alLen(alVecRef(alHead(st), 0)) == 0))) {
				return nil
			} else {
				return xaAirOptJtEdgeRef(alVecRef(blocks, p), xaAirBlkName(blk))
			}
		}()
		dec := func() any { if (pref == nil) { return nil }; return xaAirOptJtDecideEdge(p, pref, cand, blk, st, tests, cst, hi, valtbl) }()
		return xaAirOptJtDecidePreds(
			alTail(preds),
			cand,
			blk,
			blocks,
			exitM,
			tests,
			cst,
			hi,
			valtbl,
			func() any { if (dec == nil) { return acc }; return alCons(dec, acc) }(),
		)
	}
}

// Collects decided edges across all candidate joins.
func xaAirOptJtDecideCands(cands any, blocks any, exitM any, tests any, predM any, cst any, hi any, valtbl any, acc any) any {
	if (cands == nil) {
		return acc
	} else {
		cand := alHead(cands)
		return xaAirOptJtDecideCands(
			alTail(cands),
			blocks,
			exitM,
			tests,
			predM,
			cst,
			hi,
			valtbl,
			xaAirOptJtDecidePreds(
				alGet(predM, alHead(cand)),
				cand,
				alVecRef(blocks, alHead(cand)),
				blocks,
				exitM,
				tests,
				cst,
				hi,
				valtbl,
				acc,
			),
		)
	}
}

// Maps a block's parameter and destination names to its id.
func xaAirOptJtBlkDefs(insts any, i any, n any, b any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirOptJtBlkDefs(
			insts,
			alWrap((i + 1)),
			n,
			b,
			xaAirOptJtDstsPut(xaAirInstDsts(alVecRef(insts, i)), b, m),
		)
	}
}

// Maps each destination name to block id `b`.
func xaAirOptJtDstsPut(dsts any, b any, m any) any {
	if (dsts == nil) {
		return m
	} else {
		return xaAirOptJtDstsPut(alTail(dsts), b, alPut(m, xaAirVDstName(alHead(dsts)), b))
	}
}

// Maps each block parameter name to block id `b`.
func xaAirOptJtParamsPut(params any, b any, m any) any {
	if (params == nil) {
		return m
	} else {
		return xaAirOptJtParamsPut(alTail(params), b, alPut(m, xaAirVParamName(alHead(params)), b))
	}
}

// Maps every name defined by a decided join (parameters and instruction results) to the join's id.
func xaAirOptJtDefsMap(decs any, blocks any, m any) any {
	if (decs == nil) {
		return m
	} else {
		b := nth(1, alHead(decs))
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		return xaAirOptJtDefsMap(
			alTail(decs),
			blocks,
			xaAirOptJtBlkDefs(insts, 0, alLen(insts), b, xaAirOptJtParamsPut(xaAirBlkParams(blk), b, m)),
		)
	}
}

// Records block `b` as a use site of the decided join defining SSA name `nm` (other than the join itself).
func xaAirOptJtUseName(nm any, b any, defsM any, acc any) any {
	d := alGet(defsM, nm)
	if ((d == nil) || (d == b)) {
		return acc
	} else {
		prev := alGet(acc, d)
		if (pairp(prev) && (alHead(prev) == b)) {
			return acc
		} else {
			return alPut(acc, d, alCons(b, prev))
		}
	}
}

// Records use sites for the SSA names among a blk-ref's edge arguments.
func xaAirOptJtUseArgs(args any, b any, defsM any, acc any) any {
	if (args == nil) {
		return acc
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("var")) {
		return xaAirOptJtUseArgs(
			alTail(args),
			b,
			defsM,
			xaAirOptJtUseName(xaAirVOpArg1(alHead(args)), b, defsM, acc),
		)
	} else {
		return xaAirOptJtUseArgs(alTail(args), b, defsM, acc)
	}
}

// Records use sites for every SSA name in an operand list, including blk-ref and sw-arm edge arguments.
func xaAirOptJtUseOps(ops any, b any, defsM any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		return xaAirOptJtUseOps(
			alTail(ops),
			b,
			defsM,
			func() any {
				if alEq(tag, alSym("var")) {
					return xaAirOptJtUseName(nth(1, op), b, defsM, acc)
				} else if alEq(tag, alSym("blk-ref")) {
					return xaAirOptJtUseArgs(nth(2, op), b, defsM, acc)
				} else if (alEq(tag, alSym("sw-arm")) && pairp(nth(2, op)) && alEq(alHead(nth(2, op)), alSym("blk-ref"))) {
					return xaAirOptJtUseArgs(nth(2, nth(2, op)), b, defsM, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Records the use sites in one block's instructions.
func xaAirOptJtUseInsts(insts any, i any, n any, b any, defsM any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptJtUseInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			defsM,
			xaAirOptJtUseOps(xaAirInstArgs(alVecRef(insts, i)), b, defsM, acc),
		)
	}
}

// Records the use sites in one block's instructions and terminator.
func xaAirOptJtUseBlk(blocks any, b any, defsM any, acc any) any {
	blk := alVecRef(blocks, b)
	insts := xaAirBlkInsts(blk)
	a1 := xaAirOptJtUseInsts(insts, 0, alLen(insts), b, defsM, acc)
	term := xaAirBlkTerm(blk)
	if (term == nil) {
		return a1
	} else {
		return xaAirOptJtUseOps(xaAirTermArgs(term), b, defsM, a1)
	}
}

// Maps each decided join id to the other blocks that use one of its names, scanning every block.
func xaAirOptJtUseBlocks(blocks any, b any, nb any, defsM any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		return xaAirOptJtUseBlocks(blocks, alWrap((b + 1)), nb, defsM, xaAirOptJtUseBlk(blocks, b, defsM, acc))
	}
}

// Same map, scanning only the RPO suffix after the earliest decided join: every reachable use of a join's names
// is dominated by that join and so follows it in RPO, and unreachable blocks stay unreachable after threading.
func xaAirOptJtUseRpo(rpo any, skip int64, blocks any, defsM any, acc any) any {
	if (rpo == nil) {
		return acc
	} else if (skip > 0) {
		return xaAirOptJtUseRpo(alTail(rpo), alWrap((skip - 1)), blocks, defsM, acc)
	} else {
		return xaAirOptJtUseRpo(
			alTail(rpo),
			0,
			blocks,
			defsM,
			xaAirOptJtUseBlk(blocks, alHead(rpo), defsM, acc),
		)
	}
}

// Smallest RPO position among the decided joins.
func xaAirOptJtMinRpo(decs any, rpoNum any, m int64) any {
	if (decs == nil) {
		return m
	} else {
		r := xaAirOptRnGet(rpoNum, nth(1, alHead(decs)))
		return xaAirOptJtMinRpo(
			alTail(decs),
			rpoNum,
			func() any { if ((!(r == nil)) && (r < m)) { return r }; return m }(),
		)
	}
}

// Tests whether some decided edge bypasses a join whose names are used outside it (a dominance check is then needed).
func xaAirOptJtNeedDomP(decs any, usesM any) any {
	if (decs == nil) {
		return nil
	} else if pairp(alGet(usesM, nth(1, alHead(decs)))) {
		return true
	} else {
		return xaAirOptJtNeedDomP(alTail(decs), usesM)
	}
}

// Substitutes the bypassed join's parameters in the chosen successor's edge arguments; 'bad if an argument names
// one of the join's instruction results, which the predecessor cannot supply.
func xaAirOptJtSubstSargs(args any, sig0 any, b any, defsM any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		nm := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
		r := func() any { if (nm == nil) { return nil }; return xaAirOptJtAget(sig0, nm) }()
		if (!(r == nil)) {
			return xaAirOptJtSubstSargs(alTail(args), sig0, b, defsM, alCons(r, acc))
		} else if (stringp(nm) && alEqual(alGet(defsM, nm), b)) {
			return alSym("bad")
		} else {
			return xaAirOptJtSubstSargs(alTail(args), sig0, b, defsM, alCons(a, acc))
		}
	}
}

// Intersects two dominator-tree paths (Cooper-Harvey-Kennedy) by RPO number; -1 stands for the virtual root that
// joins the entry and handler roots.
func xaAirOptJtIsect(a int64, b int64, idom any, rpoNum any, fuel int64) int64 {
	if ((a < 0) || (b < 0) || (fuel <= 0)) {
		return -1
	} else if (a == b) {
		return a
	} else if (xaAirOptRnGet(rpoNum, a) > xaAirOptRnGet(rpoNum, b)) {
		pa := alGet(idom, a)
		if ((pa == nil) || (pa == a)) {
			return -1
		} else {
			return xaAirOptJtIsect(pa, b, idom, rpoNum, alWrap((fuel - 1)))
		}
	} else {
		pb := alGet(idom, b)
		if ((pb == nil) || (pb == b)) {
			return -1
		} else {
			return xaAirOptJtIsect(a, pb, idom, rpoNum, alWrap((fuel - 1)))
		}
	}
}

// Folds the processed predecessors of a block into its immediate-dominator candidate.
func xaAirOptJtIdomPreds(ps any, cur any, idom any, rpoNum any, fuel int64) any {
	if (!pairp(ps)) {
		return cur
	} else if (alGet(idom, alHead(ps)) == nil) {
		return xaAirOptJtIdomPreds(alTail(ps), cur, idom, rpoNum, fuel)
	} else if (cur == nil) {
		return xaAirOptJtIdomPreds(alTail(ps), alHead(ps), idom, rpoNum, fuel)
	} else {
		return xaAirOptJtIdomPreds(
			alTail(ps),
			xaAirOptJtIsect(alHead(ps), cur, idom, rpoNum, fuel),
			idom,
			rpoNum,
			fuel,
		)
	}
}

// One RPO pass of the iterative dominator computation; returns (idom . changed). Roots (entry, handler targets)
// are their own immediate dominators.
func xaAirOptJtIdomPass(rpo any, predM any, idom any, rpoNum any, fuel int64, chg any) any {
	if (rpo == nil) {
		return alCons(idom, chg)
	} else {
		b := alHead(rpo)
		ps := alGet(predM, b)
		if ((b == 0) || (!pairp(ps))) {
			return xaAirOptJtIdomPass(
				alTail(rpo),
				predM,
				func() any { if (alGet(idom, b) == nil) { return alPut(idom, b, b) }; return idom }(),
				rpoNum,
				fuel,
				chg,
			)
		} else {
			nd := xaAirOptJtIdomPreds(ps, nil, idom, rpoNum, fuel)
			if ((nd == nil) || alEqual(nd, alGet(idom, b))) {
				return xaAirOptJtIdomPass(alTail(rpo), predM, idom, rpoNum, fuel, chg)
			} else {
				return xaAirOptJtIdomPass(alTail(rpo), predM, alPut(idom, b, nd), rpoNum, fuel, true)
			}
		}
	}
}

// Computes immediate dominators over GVN's RPO and predecessor map, or nil if not stable within a few passes.
func xaAirOptJtIdom(rpo any, predM any, rpoNum any, idom any, rem int64) any {
	r := xaAirOptJtIdomPass(rpo, predM, idom, rpoNum, alWrap((xaAirOptRnCount(rpoNum) + 2)), nil)
	if (alTail(r) == nil) {
		return alHead(r)
	} else if (rem <= 1) {
		return nil
	} else {
		return xaAirOptJtIdom(rpo, predM, rpoNum, alHead(r), alWrap((rem - 1)))
	}
}

// Tests whether `o` dominates block `x` by walking x's immediate-dominator chain.
func xaAirOptJtDomP(o int64, x int64, idom any, fuel int64) any {
	if (o == x) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		p := alGet(idom, x)
		if ((p == nil) || (p < 0) || (p == x)) {
			return nil
		} else {
			return xaAirOptJtDomP(o, p, idom, alWrap((fuel - 1)))
		}
	}
}

// Tests whether every block in `us` is dominated by `o`.
func xaAirOptJtAllDomP(us any, o any, idom any, fuel int64) any {
	if (us == nil) {
		return true
	} else if alTruthy(xaAirOptJtDomP(o, alHead(us), idom, fuel)) {
		return xaAirOptJtAllDomP(alTail(us), o, idom, fuel)
	} else {
		return nil
	}
}

// A bypass of join `b` toward `s` keeps every outside use of b's names fresh when those uses lie in the dominator
// subtree of the other successor `o`, `o` is entered only from `b`, and `s` is outside that subtree: any path from
// `s` to such a use must then pass through `b`. `dm` is (idom . pred-m) over the unthreaded CFG.
func xaAirOptJtDomOkP(b any, o any, s any, us any, dm any) any {
	idom := alHead(dm)
	ops := func() any { if (o == nil) { return nil }; return alGet(alTail(dm), o) }()
	fuel := alWrap((alLen(idom) + 2))
	return alAnd(
		(!(o == nil)),
		func() any {
			return alAnd(
				(!(o == 0)),
				func() any {
					return alAnd(
						(!(s == nil)),
						func() any {
							return alAnd(
								pairp(ops),
								func() any {
									return alAnd(
										(alTail(ops) == nil),
										func() any {
											return alAnd(
												(alHead(ops) == b),
												func() any {
													return alAnd(
														(!(alTruthy(xaAirOptJtDomP(o, s, idom, fuel)))),
														func() any {
															return xaAirOptJtAllDomP(us, o, idom, fuel)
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

// Maps only instruction-defined names (excluding block parameters) of decided joins to their join id.
func xaAirOptJtInstDefsMap(decs any, blocks any, m any) any {
	if (decs == nil) {
		return m
	} else {
		b := nth(1, alHead(decs))
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptJtInstDefsMap(alTail(decs), blocks, xaAirOptJtBlkDefs(insts, 0, alLen(insts), b, m))
	}
}

// Renames a join's block parameters with a fresh `__jt<bid>` suffix; returns `(renamed-params subst-map var-args)`
// or nil if any renamed name collides with `valtbl`.
func xaAirOptJtRenameParams(params any, sfx any, valtbl any, pacc any, sm any, vacc any) any {
	if (params == nil) {
		return []any{reverse(pacc), sm, reverse(vacc)}
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		nnm := alCat(nm, sfx)
		if (!(xaAirVValEntry(nnm, valtbl) == nil)) {
			return nil
		} else {
			np := func() any { if (xaAirVParamFacts(p) == nil) { return []any{nnm, xaAirVParamType(p)} }; return []any{nnm, xaAirVParamType(p), xaAirVParamFacts(p)} }()
			return xaAirOptJtRenameParams(
				alTail(params),
				sfx,
				valtbl,
				alCons(np, pacc),
				alPut(sm, nm, []any{alSym("var"), nnm}),
				alCons([]any{alSym("var"), nnm}, vacc),
			)
		}
	}
}

// Reconstructs the predecessor's edge argument list in the exact order of `bparams` from `sig0`.
func xaAirOptJtSigArgs(bparams any, sig0 any, acc any) any {
	if (bparams == nil) {
		return reverse(acc)
	} else {
		v := xaAirOptJtAget(sig0, xaAirVParamName(alHead(bparams)))
		if (v == nil) {
			return nil
		} else {
			return xaAirOptJtSigArgs(alTail(bparams), sig0, alCons(v, acc))
		}
	}
}

// Tests whether decided edge `p -> b -> s` qualifies for AIR-H single-pred parameter lifting:
// `b` has parameters, zero instruction defs of `b` escape `b`, `s` is a non-handler/non-loop parameter-less
// block whose sole predecessor is `b`, `s` dominates all outside uses of `b` and does not dominate `p`.
func xaAirOptJtLiftOkP(p any, b any, s any, sref any, blocks any, us any, instUsesM any, cr any, liftsM any, liftTgtsM any, valtbl any) any {
	blk := alVecRef(blocks, b)
	bparams := xaAirBlkParams(blk)
	idom := alHead(cr)
	fuel := alWrap((alLen(idom) + 2))
	prev := alGet(liftsM, b)
	if ((s == nil) || (s == 0) || (s == b) || (p == b) || (p == s)) {
		return nil
	} else if ((bparams == nil) || pairp(xaAirVOpArg2(sref))) {
		return nil
	} else if (!(alGet(instUsesM, b) == nil)) {
		return nil
	} else if (!(prev == nil)) {
		return ((nth(0, prev) == s) && (!(alTruthy(xaAirOptJtDomP(s, p, idom, fuel)))))
	} else if (alHas(liftTgtsM, b) || alHas(liftTgtsM, s) || alHas(liftsM, s)) {
		return nil
	} else {
		sblk := alVecRef(blocks, s)
		sattrs := xaAirBlkAttrs(sblk)
		sps := alGet(alTail(cr), s)
		return alAnd(
			(xaAirBlkParams(sblk) == nil),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirOptTagsHasP(sattrs, "handler")))),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirOptTagsHasP(sattrs, "loop-header")))),
							func() any {
								return alAnd(
									pairp(sps),
									func() any {
										return alAnd(
											(alTail(sps) == nil),
											func() any {
												return alAnd(
													(alHead(sps) == b),
													func() any {
														return alAnd(
															(!(alTruthy(xaAirOptJtDomP(s, p, idom, fuel)))),
															func() any {
																return alAnd(
																	xaAirOptJtAllDomP(us, s, idom, fuel),
																	func() any {
																		return (!(xaAirOptJtRenameParams(bparams, alCat("__jt", alStr(b)), valtbl, nil, map[any]any{}, nil) == nil))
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
}

// Validates decided edges, returning `(oks . lifts-m)` where `oks` are `(p join-name new-ref)` rewrites and
// `lifts-m` maps lifted join ids `b -> (list s renamed-params subst-m var-args sname orig-params)`.
func xaAirOptJtValidLoop(decs any, blocks any, blkidx any, defsM any, usesM any, instUsesM any, cr any, hi any, valtbl any, oks any, liftsM any, liftTgtsM any) any {
	if (decs == nil) {
		return alCons(oks, liftsM)
	} else {
		dec := alHead(decs)
		p := nth(0, dec)
		b := nth(1, dec)
		sRef := nth(2, dec)
		sName := xaAirVOpArg1(sRef)
		nargs := xaAirOptJtSubstSargs(xaAirVOpArg2(sRef), nth(4, dec), b, defsM, nil)
		us := alGet(usesM, b)
		ok := func() any {
			if alEq(nargs, alSym("bad")) {
				return nil
			} else if (us == nil) {
				return true
			} else if (cr == nil) {
				return nil
			} else {
				return xaAirOptJtDomOkP(b, alGet(blkidx, nth(3, dec)), alGet(blkidx, sName), us, cr)
			}
		}()
		if alTruthy(ok) {
			return xaAirOptJtValidLoop(
				alTail(decs),
				blocks,
				blkidx,
				defsM,
				usesM,
				instUsesM,
				cr,
				hi,
				valtbl,
				alCons([]any{p, xaAirBlkName(alVecRef(blocks, b)), []any{alSym("blk-ref"), sName, nargs}}, oks),
				liftsM,
				liftTgtsM,
			)
		} else {
			s := func() any { if (alTruthy(hi) && (!(cr == nil)) && (nargs == nil)) { return alGet(blkidx, sName) }; return nil }()
			if ((!(s == nil)) &&
				alTruthy(xaAirOptJtLiftOkP(p, b, s, sRef, blocks, us, instUsesM, cr, liftsM, liftTgtsM, valtbl))) {
				blk := alVecRef(blocks, b)
				bparams := xaAirBlkParams(blk)
				pargs := xaAirOptJtSigArgs(bparams, nth(4, dec), nil)
				if (pargs == nil) {
					return xaAirOptJtValidLoop(
						alTail(decs),
						blocks,
						blkidx,
						defsM,
						usesM,
						instUsesM,
						cr,
						hi,
						valtbl,
						oks,
						liftsM,
						liftTgtsM,
					)
				} else {
					prev := alGet(liftsM, b)
					nlifts := func() any {
						if (!(prev == nil)) {
							return liftsM
						} else {
							rn := xaAirOptJtRenameParams(bparams, alCat("__jt", alStr(b)), valtbl, nil, map[any]any{}, nil)
							return alPut(liftsM, b, []any{s, nth(0, rn), nth(1, rn), nth(2, rn), sName, bparams})
						}
					}()
					ntgts := func() any { if (!(prev == nil)) { return liftTgtsM }; return alPut(liftTgtsM, s, b) }()
					return xaAirOptJtValidLoop(
						alTail(decs),
						blocks,
						blkidx,
						defsM,
						usesM,
						instUsesM,
						cr,
						hi,
						valtbl,
						alCons([]any{p, xaAirBlkName(blk), []any{alSym("blk-ref"), sName, pargs}}, oks),
						nlifts,
						ntgts,
					)
				}
			} else {
				return xaAirOptJtValidLoop(
					alTail(decs),
					blocks,
					blkidx,
					defsM,
					usesM,
					instUsesM,
					cr,
					hi,
					valtbl,
					oks,
					liftsM,
					liftTgtsM,
				)
			}
		}
	}
}

// Substitutes renamed parameters across all instructions of a lifted join block.
func xaAirOptJtSubstInstsVec(insts any, i any, n any, sm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptJtSubstInstsVec(
			insts,
			alWrap((i + 1)),
			n,
			sm,
			alCons(xaAirOptSubstInst(alVecRef(insts, i), sm), acc),
		)
	}
}

// Builds `target-id -> orig-params` from `lifts-m` so `xa-air-opt-jt-apply` installs lifted parameters in O(1).
func xaAirOptJtLiftTgtsMap(ks any, liftsM any, m any) any {
	if (ks == nil) {
		return m
	} else {
		ent := alGet(liftsM, alHead(ks))
		return xaAirOptJtLiftTgtsMap(alTail(ks), liftsM, alPut(m, nth(0, ent), nth(5, ent)))
	}
}

// Replaces terminator blk-refs to bypassed joins (assoc list name -> new ref) in one operand list.
func xaAirOptJtRewriteArgs(args any, reps any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		hit := func() any { if alEq(xaAirVOpTag(a), alSym("blk-ref")) { return xaAirOptJtRepGet(reps, xaAirVOpArg1(a)) }; return nil }()
		return xaAirOptJtRewriteArgs(
			alTail(args),
			reps,
			alCons(func() any { if (hit == nil) { return a }; return hit }(), acc),
		)
	}
}

// Looks up the replacement blk-ref recorded for a bypassed join name in a (name . ref) list.
func xaAirOptJtRepGet(reps any, nm any) any {
	if (reps == nil) {
		return nil
	} else if alEqual(alHead(alHead(reps)), nm) {
		return alTail(alHead(reps))
	} else {
		return xaAirOptJtRepGet(alTail(reps), nm)
	}
}

// Groups threading rewrites by predecessor id: p -> assoc list (join-name . new-ref).
func xaAirOptJtGroup(oks any, m any) any {
	if (oks == nil) {
		return m
	} else {
		ok := alHead(oks)
		p := nth(0, ok)
		return xaAirOptJtGroup(alTail(oks), alPut(m, p, alCons(alCons(nth(1, ok), nth(2, ok)), alGet(m, p))))
	}
}

// Applies grouped terminator rewrites and any single-pred lifted parameters to the block vector,
// rewriting terminator blk-refs before applying `sm` so threaded edges out of a lifted join rename cleanly.
func xaAirOptJtApply(blocks any, b any, nb any, grp any, liftsM any, ltgtM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		reps := alGet(grp, b)
		lift := func() any { if (liftsM == nil) { return nil }; return alGet(liftsM, b) }()
		lpar := func() any { if (ltgtM == nil) { return nil }; return alGet(ltgtM, b) }()
		nblk := func() any {
			if ((reps == nil) && (lift == nil) && (lpar == nil)) {
				return blk
			} else if (!(lift == nil)) {
				nparams := nth(1, lift)
				sm := nth(2, lift)
				vargs := nth(3, lift)
				sname := nth(4, lift)
				insts := xaAirBlkInsts(blk)
				ninsts := xaAirOptJtSubstInstsVec(insts, 0, alLen(insts), sm, nil)
				term0 := xaAirBlkTerm(blk)
				reps1 := alCons(alCons(sname, []any{alSym("blk-ref"), sname, vargs}), reps)
				term1 := xaAirOptCollapseSameBr(
					xaAirMkTerm(
						xaAirTermOp(term0),
						xaAirOptJtRewriteArgs(xaAirTermArgs(term0), reps1, nil),
						xaAirTermSrc(term0),
						xaAirTermAttrs(term0),
					),
				)
				nterm := xaAirOptSubstTerm(term1, sm)
				return xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), nparams, ninsts, nterm, xaAirBlkAttrs(blk))
			} else {
				term := xaAirBlkTerm(blk)
				nterm := func() any {
					if (reps == nil) {
						return term
					} else {
						return xaAirOptCollapseSameBr(
							xaAirMkTerm(
								xaAirTermOp(term),
								xaAirOptJtRewriteArgs(xaAirTermArgs(term), reps, nil),
								xaAirTermSrc(term),
								xaAirTermAttrs(term),
							),
						)
					}
				}()
				nparams := func() any { if (lpar == nil) { return xaAirBlkParams(blk) }; return lpar }()
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					nparams,
					xaAirBlkInsts(blk),
					nterm,
					xaAirBlkAttrs(blk),
				)
			}
		}()
		return xaAirOptJtApply(blocks, alWrap((b + 1)), nb, grp, liftsM, ltgtM, alCons(nblk, acc))
	}
}

// Threads every predecessor edge whose target join's branch the GVN dataflow state decides, sending it straight to
// the known successor; returns the rewritten blocks, or nil when nothing was threaded. Joins whose names are used
// later are dominance-checked on GVN's unchanged CFG (and AIR-H also lifts parameters onto a single-pred target
// when all outside uses lie under that target).
func xaAirOptJt(blocks any, blkidx any, aux any, hi any, valtbl any) any {
	exitM := nth(0, aux)
	tests := nth(1, aux)
	predM := nth(2, aux)
	rr := nth(3, aux)
	nb := alLen(blocks)
	cands := xaAirOptJtFindCands(blocks, 0, nb, predM, alTail(rr), hi, nil)
	if (cands == nil) {
		return nil
	} else {
		cst := alCons(xaAirOptJtConstScan(cands, blocks, predM, map[any]any{}), valtbl)
		decs := xaAirOptJtDecideCands(cands, blocks, exitM, tests, predM, cst, hi, valtbl, nil)
		if (decs == nil) {
			return nil
		} else {
			defsM := xaAirOptJtDefsMap(decs, blocks, map[any]any{})
			rpoOk := ((!(alTruthy(nth(4, aux)))) && pairp(rr))
			minRpo := func() any { if (alTruthy(rpoOk) && (alLen(defsM) > 0)) { return alWrap((xaAirOptJtMinRpo(decs, alTail(rr), nb) + 1)) }; return 0 }()
			usesM := func() any {
				if (alLen(defsM) == 0) {
					return defsM
				} else if alTruthy(rpoOk) {
					return xaAirOptJtUseRpo(alHead(rr), minRpo, blocks, defsM, map[any]any{})
				} else {
					return xaAirOptJtUseBlocks(blocks, 0, nb, defsM, map[any]any{})
				}
			}()
			needDom := alAnd(rpoOk, func() any { return xaAirOptJtNeedDomP(decs, usesM) })
			idom := func() any { if alTruthy(needDom) { return xaAirOptJtIdom(alHead(rr), predM, alTail(rr), map[any]any{}, 6) }; return nil }()
			cr := func() any { if (idom == nil) { return nil }; return alCons(idom, predM) }()
			idefsM := func() any { if (cr == nil) { return map[any]any{} }; return xaAirOptJtInstDefsMap(decs, blocks, map[any]any{}) }()
			iusesM := func() any {
				if (alLen(idefsM) == 0) {
					return idefsM
				} else if alTruthy(rpoOk) {
					return xaAirOptJtUseRpo(alHead(rr), minRpo, blocks, idefsM, map[any]any{})
				} else {
					return xaAirOptJtUseBlocks(blocks, 0, nb, idefsM, map[any]any{})
				}
			}()
			vr := xaAirOptJtValidLoop(
				decs,
				blocks,
				blkidx,
				defsM,
				usesM,
				iusesM,
				cr,
				hi,
				valtbl,
				nil,
				map[any]any{},
				map[any]any{},
			)
			oks := alHead(vr)
			liftsM := alTail(vr)
			if (oks == nil) {
				return nil
			} else {
				hasLifts := (alLen(liftsM) > 0)
				ltgtM := func() any { if alTruthy(hasLifts) { return xaAirOptJtLiftTgtsMap(mapKeys(liftsM), liftsM, map[any]any{}) }; return nil }()
				return xaAirOptJtApply(
					blocks,
					0,
					nb,
					xaAirOptJtGroup(oks, map[any]any{}),
					func() any { if alTruthy(hasLifts) { return liftsM }; return nil }(),
					ltgtM,
					nil,
				)
			}
		}
	}
}

// Pure read-only AIR-H opcodes eligible for first-instruction Partial Redundancy Elimination across a join.
func xaAirOptHPreOpP(op any) any {
	return (alEqual(op, "h.str.byte") ||
		alEqual(op, "h.str.len") ||
		alEqual(op, "h.vec.len") ||
		alEqual(op, "h.car") ||
		alEqual(op, "h.cdr"))
}

// Classifies every predecessor of candidate join `s` into HIT `(p . (pref . vhit))` or MISS `(p . (pref . iargs))`.
// Returns `(hits . misses)` or nil if any predecessor cannot be safely rewritten.
func xaAirOptHPreClassify(preds any, sname any, sparams any, npar any, op any, iargs0 any, dty any, f0 any, attrs any, blocks any, exitM any, valtbl any, hits any, misses any) any {
	if (preds == nil) {
		return alCons(hits, misses)
	} else {
		p := alHead(preds)
		st := alGet(exitM, p)
		pref := func() any { if ((st == nil) || alTruthy(xaAirOptGvnEdgeDeadP(st, sname))) { return nil }; return xaAirOptJtEdgeRef(alVecRef(blocks, p), sname) }()
		if (pref == nil) {
			return nil
		} else {
			pargs := xaAirVOpArg2(pref)
			if (!(xaListLen(pargs) == npar)) {
				return nil
			} else {
				sig := xaAirOptJtBindParams(sparams, pargs, nil)
				iargs := xaAirOptJtSubstArgs(iargs0, sig)
				key := xaAirOptGvnKey(op, iargs, attrs, true, valtbl)
				hit := func() any { if (key == nil) { return nil }; return alGet(alVecRef(alHead(st), 0), key) }()
				if (pairp(hit) &&
					alTruthy(xaAirTypeEqP(dty, nth(1, hit))) &&
					((f0 == nil) || alEqual(f0, nth(2, hit)))) {
					return xaAirOptHPreClassify(
						alTail(preds),
						sname,
						sparams,
						npar,
						op,
						iargs0,
						dty,
						f0,
						attrs,
						blocks,
						exitM,
						valtbl,
						alCons([]any{p, pref, alHead(hit)}, hits),
						misses,
					)
				} else {
					return xaAirOptHPreClassify(
						alTail(preds),
						sname,
						sparams,
						npar,
						op,
						iargs0,
						dty,
						f0,
						attrs,
						blocks,
						exitM,
						valtbl,
						hits,
						alCons([]any{p, pref, iargs}, misses),
					)
				}
			}
		}
	}
}

// Checks that no predecessor in `preds` is the PRE split block `s` itself or was already touched by an
// earlier insertion, which is what makes inserting into every missing predecessor safe.
func xaAirOptHPrePredsOkP(preds any, s any, touched any) any {
	if (preds == nil) {
		return true
	} else if ((alHead(preds) == s) || alHas(touched, alHead(preds))) {
		return nil
	} else {
		return xaAirOptHPrePredsOkP(alTail(preds), s, touched)
	}
}

// Marks every predecessor id in `preds` in `touched`.
func xaAirOptHPreMark(preds any, touched any) any {
	if (preds == nil) {
		return touched
	} else {
		return xaAirOptHPreMark(alTail(preds), alPut(touched, alHead(preds), true))
	}
}

// Slices instructions `i..n` of `insts` into a fresh vector (dropping instruction 0 after PRE).
func xaAirOptHPreDrop0(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptHPreDrop0(insts, alWrap((i + 1)), n, alCons(alVecRef(insts, i), acc))
	}
}

// Records terminator rewrites for every HIT predecessor of a PRE join (appending `(var vhit)` to the edge args).
func xaAirOptHPreHitReps(hits any, sname any, grp any) any {
	if (hits == nil) {
		return grp
	} else {
		h := alHead(hits)
		ph := nth(0, h)
		nargs := xaAppendFast(xaAirVOpArg2(nth(1, h)), []any{[]any{alSym("var"), nth(2, h)}})
		nref := []any{alSym("blk-ref"), sname, nargs}
		return xaAirOptHPreHitReps(
			alTail(hits),
			sname,
			alPut(grp, ph, alCons(alCons(sname, nref), alGet(grp, ph))),
		)
	}
}

// Scans joins `b..nb` for first-instruction read-only PRE candidates with >= 1 HIT pred and exactly 1 MISS pred.
func xaAirOptHPreScan(blocks any, b any, nb any, blkidx any, valtbl any, predM any, exitM any, touched any, grp any, modS any, newBlks any, nextId any) any {
	if (b >= nb) {
		return []any{grp, modS, reverse(newBlks)}
	} else {
		blk := alVecRef(blocks, b)
		sparams := xaAirBlkParams(blk)
		insts := xaAirBlkInsts(blk)
		sattrs := xaAirBlkAttrs(blk)
		preds := func() any {
			if ((b > 0) &&
				pairp(sparams) &&
				(alLen(insts) > 0) &&
				(!(alHas(touched, b))) &&
				(!(alTruthy(xaAirOptTagsHasP(sattrs, "handler")))) &&
				(!(alTruthy(xaAirOptTagsHasP(sattrs, "loop-header"))))) {
				return alGet(predM, b)
			} else {
				return nil
			}
		}()
		if (!(pairp(preds) && pairp(alTail(preds)) && alTruthy(xaAirOptHPrePredsOkP(preds, b, touched)))) {
			return xaAirOptHPreScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				valtbl,
				predM,
				exitM,
				touched,
				grp,
				modS,
				newBlks,
				nextId,
			)
		} else {
			ins0 := alVecRef(insts, 0)
			op0 := xaAirInstOp(ins0)
			op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
			dsts := xaAirInstDsts(ins0)
			f0 := xaAirInstFacts(ins0)
			attrs := xaAirInstAttrs(ins0)
			iargs0 := xaAirInstArgs(ins0)
			sigChk := xaAirOptJtBindParams(sparams, sparams, nil)
			if (!(pairp(dsts) &&
				(alTail(dsts) == nil) &&
				alTruthy(xaAirOptHPreOpP(op)) &&
				alTruthy(xaAirOptJtArgsBoundP(iargs0, sigChk)) &&
				((f0 == nil) ||
					(!(alTruthy(xaAirOptTagsHasP(f0, "unique")) || alTruthy(xaAirOptTagsHasP(f0, "young"))))) &&
				(!alTruthy(xaAirOptGvnSpecialAttrsP(attrs))))) {
				return xaAirOptHPreScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					valtbl,
					predM,
					exitM,
					touched,
					grp,
					modS,
					newBlks,
					nextId,
				)
			} else {
				dst0 := alHead(dsts)
				d0 := xaAirVDstName(dst0)
				dty := xaAirVDstType(dst0)
				sname := xaAirBlkName(blk)
				cls := xaAirOptHPreClassify(
					preds,
					sname,
					sparams,
					xaListLen(sparams),
					op,
					iargs0,
					dty,
					f0,
					attrs,
					blocks,
					exitM,
					valtbl,
					nil,
					nil,
				)
				if ((cls == nil) ||
					(alHead(cls) == nil) ||
					(alTail(cls) == nil) ||
					(!(alTail(alTail(cls)) == nil))) {
					return xaAirOptHPreScan(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						valtbl,
						predM,
						exitM,
						touched,
						grp,
						modS,
						newBlks,
						nextId,
					)
				} else {
					hits := alHead(cls)
					miss := alHead(alTail(cls))
					pm := nth(0, miss)
					pmRef := nth(1, miss)
					pmIargs := nth(2, miss)
					preName := alCat("__pre_", alStr(b), "_", alStr(pm))
					nd0 := alCat(d0, "__pre_", alStr(pm))
					if (alHas(blkidx, preName) || (!(xaAirVValEntry(nd0, valtbl) == nil))) {
						return xaAirOptHPreScan(
							blocks,
							alWrap((b + 1)),
							nb,
							blkidx,
							valtbl,
							predM,
							exitM,
							touched,
							grp,
							modS,
							newBlks,
							nextId,
						)
					} else {
						preIns := xaAirMkInst([]any{[]any{nd0, dty}}, op, pmIargs, f0, xaAirInstSrc(ins0), attrs)
						preArgs := xaAppendFast(xaAirVOpArg2(pmRef), []any{[]any{alSym("var"), nd0}})
						preTerm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), sname, preArgs}}, xaAirInstSrc(ins0), nil)
						preBlk := xaAirMkBlk(nextId, preName, nil, []any{preIns}, preTerm, nil)
						newPar := func() any { if (f0 == nil) { return []any{d0, dty} }; return []any{d0, dty, f0} }()
						sNblk := xaAirMkBlk(
							xaAirBlkId(blk),
							sname,
							xaAppendFast(sparams, []any{newPar}),
							xaAirOptHPreDrop0(insts, 1, alLen(insts), nil),
							xaAirBlkTerm(blk),
							sattrs,
						)
						grp1 := xaAirOptHPreHitReps(hits, sname, grp)
						grp2 := alPut(grp1, pm, alCons(alCons(sname, []any{alSym("blk-ref"), preName, nil}), alGet(grp1, pm)))
						touched1 := xaAirOptHPreMark(preds, alPut(touched, b, true))
						return xaAirOptHPreScan(
							blocks,
							alWrap((b + 1)),
							nb,
							blkidx,
							valtbl,
							predM,
							exitM,
							touched1,
							grp2,
							alPut(modS, b, sNblk),
							alCons(preBlk, newBlks),
							alWrap((nextId + 1)),
						)
					}
				}
			}
		}
	}
}

// Rebuilds the block vector with PRE terminator rewrites, updated joins, and appended edge-split blocks.
func xaAirOptHPreApply(blocks any, b any, nb any, grp any, modS any, newBlks any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(xaAppendFast(reverse(acc), newBlks))
	} else {
		mblk := alGet(modS, b)
		blk := func() any { if (mblk == nil) { return alVecRef(blocks, b) }; return mblk }()
		reps := alGet(grp, b)
		nblk := func() any {
			if (reps == nil) {
				return blk
			} else {
				term := xaAirBlkTerm(blk)
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					xaAirMkTerm(
						xaAirTermOp(term),
						xaAirOptJtRewriteArgs(xaAirTermArgs(term), reps, nil),
						xaAirTermSrc(term),
						xaAirTermAttrs(term),
					),
					xaAirBlkAttrs(blk),
				)
			}
		}()
		return xaAirOptHPreApply(blocks, alWrap((b + 1)), nb, grp, modS, newBlks, alCons(nblk, acc))
	}
}

// Runs a fresh GVN pass after AIR-H jump threading and hoists partially redundant first-instruction
// immutable reads (`h.str.byte`/`h.str.len`/`h.vec.len`/`h.car`/`h.cdr`) off hot paths via single-edge splits.
func xaAirOptHPreAfterJt(blocks any, blkidx any, valtbl any, hasHnd any) any {
	g := xaAirOptGvnOptAux(blocks, blkidx, nil, true, valtbl, hasHnd, true)
	gb := nth(0, g)
	aux := nth(4, g)
	if (aux == nil) {
		return alCons(gb, nth(1, g))
	} else {
		nb := alLen(gb)
		pr := xaAirOptHPreScan(
			gb,
			0,
			nb,
			blkidx,
			valtbl,
			nth(2, aux),
			nth(0, aux),
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			nb,
		)
		if (nth(2, pr) == nil) {
			return alCons(gb, nth(1, g))
		} else {
			return alCons(xaAirOptHPreApply(gb, 0, nb, nth(0, pr), nth(1, pr), nth(2, pr), nil), true)
		}
	}
}

// GVN + jump-threading with explicit `vtrack-p` control (disabled on `-O1` to keep fast-compile overhead zero).
// local
func xaAirOptGvnJtV(blocks any, blkidx any, rrOpt any, hi any, valtbl any, hasHnd any, scanBodyP any, vtrackP any) any {
	g := xaAirOptGvnOptAuxV(blocks, blkidx, rrOpt, hi, valtbl, hasHnd, scanBodyP, vtrackP)
	gb := nth(0, g)
	aux := nth(4, g)
	jb := func() any { if (aux == nil) { return nil }; return xaAirOptJt(gb, blkidx, aux, hi, valtbl) }()
	if (jb == nil) {
		return []any{gb, nth(1, g), nth(2, g), nth(3, g)}
	} else {
		return []any{jb, true, true, nil}
	}
}

// GVN followed by one jump-threading pass over its dataflow facts; returns (blocks changed cfg-changed rpo-pair).
func xaAirOptGvnJt(blocks any, blkidx any, rrOpt any, hi any, valtbl any, hasHnd any, scanBodyP any) any {
	return xaAirOptGvnJtV(blocks, blkidx, rrOpt, hi, valtbl, hasHnd, scanBodyP, (!alTruthy(hi)))
}

// Runs availability-driven GVN and branch folding; returns (blocks changed cfg-changed rpo-pair).
func xaAirOptGvn(blocks any, blkidx any, rrOpt any, hi any, valtbl any) any {
	nb := alLen(blocks)
	return xaAirOptGvnOpt(
		blocks,
		blkidx,
		rrOpt,
		hi,
		valtbl,
		func() any { if (nb <= 1) { return nil }; return xaAirOptHasHandlerP(blocks, 0, nb) }(),
		true,
	)
}

// Records every incoming blk-ref edge count, and edge arguments only for blocks that declare block parameters.
// Unified in-place `!map` scan of reachable blocks in RPO collecting incoming edge lists/counts and abnormal/catch info.
// local
// !unique: inEdgesM: !map, inCntM: !map, abnormalM: !map, hasCeM: !map
func xaAirOptLScScanU(rpo any, blocks []any, blkidx any, scanBodyP any, b int64, targs any, insts any, i int64, ni int64, abArgs any, inEdgesM map[any]any, inCntM map[any]any, abnormalM map[any]any, hasCeM map[any]any) any {
	if pairp(targs) {
		a := alHead(targs)
		tag := func() any { if pairp(a) { return alHead(a) }; return nil }()
		bref := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return a
			} else if (alEq(tag, alSym("sw-arm")) && pairp(nth(2, a)) && alEq(alHead(nth(2, a)), alSym("blk-ref"))) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		tid := func() any { if (bref == nil) { return nil }; return alGet(blkidx, nth(1, bref)) }()
		if (tid == nil) {
			return xaAirOptLScScanU(
				rpo,
				blocks,
				blkidx,
				scanBodyP,
				b,
				alTail(targs),
				insts,
				i,
				ni,
				nil,
				inEdgesM,
				inCntM,
				abnormalM,
				hasCeM,
			)
		} else {
			prevC := alGet(inCntM, tid)
			nc := func() any { if (prevC == nil) { return 1 }; return alWrap((prevC + 1)) }()
			hasP := pairp(xaAirBlkParams(alVecRef(blocks, tid)))
			return xaAirOptLScScanU(
				rpo,
				blocks,
				blkidx,
				scanBodyP,
				b,
				alTail(targs),
				insts,
				i,
				ni,
				nil,
				func() any { if alTruthy(hasP) { return alPut(inEdgesM, tid, alCons(nth(2, bref), alGet(inEdgesM, tid))) }; return inEdgesM }(),
				alPut(inCntM, tid, nc),
				abnormalM,
				hasCeM,
			)
		}
	} else if pairp(abArgs) {
		a := alHead(abArgs)
		ref := func() any { if alEq(xaAirVOpTag(a), alSym("sw-arm")) { return nth(2, a) }; return a }()
		s := func() any { if alEq(xaAirVOpTag(ref), alSym("blk-ref")) { return alGet(blkidx, nth(1, ref)) }; return nil }()
		return xaAirOptLScScanU(
			rpo,
			blocks,
			blkidx,
			scanBodyP,
			b,
			nil,
			insts,
			i,
			ni,
			alTail(abArgs),
			inEdgesM,
			inCntM,
			func() any { if (s == nil) { return abnormalM }; return alPut(abnormalM, s, true) }(),
			hasCeM,
		)
	} else if (i < ni) {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		if (alEqual(op, "h.catch.enter") || alEq(op, alSym("h.catch.enter"))) {
			return xaAirOptLScScanU(
				rpo,
				blocks,
				blkidx,
				scanBodyP,
				b,
				nil,
				insts,
				alWrap((i + 1)),
				ni,
				xaAirInstArgs(ins),
				inEdgesM,
				inCntM,
				abnormalM,
				alPut(hasCeM, b, true),
			)
		} else if (alEqual(op, "h.case") || alEq(op, alSym("h.case"))) {
			return xaAirOptLScScanU(
				rpo,
				blocks,
				blkidx,
				scanBodyP,
				b,
				nil,
				insts,
				alWrap((i + 1)),
				ni,
				xaAirInstArgs(ins),
				inEdgesM,
				inCntM,
				abnormalM,
				hasCeM,
			)
		} else {
			return xaAirOptLScScanU(
				rpo,
				blocks,
				blkidx,
				scanBodyP,
				b,
				nil,
				insts,
				alWrap((i + 1)),
				ni,
				nil,
				inEdgesM,
				inCntM,
				abnormalM,
				hasCeM,
			)
		}
	} else if (rpo == nil) {
		return []any{inEdgesM, inCntM, abnormalM, hasCeM}
	} else {
		nb := alHead(rpo)
		blk := alVecRef(blocks, nb)
		term := xaAirBlkTerm(blk)
		is := func() any { if alTruthy(scanBodyP) { return xaAirBlkInsts(blk) }; return nil }()
		return xaAirOptLScScanU(
			alTail(rpo),
			blocks,
			blkidx,
			scanBodyP,
			nb,
			func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }(),
			is,
			0,
			func() any { if (is == nil) { return 0 }; return alLen(is) }(),
			nil,
			inEdgesM,
			inCntM,
			abnormalM,
			hasCeM,
		)
	}
}

// Scans reachable blocks in RPO to collect exact incoming edge lists/counts and abnormal/catch metadata via `!map`.
func xaAirOptLScScanRpo(rpo any, blocks any, blkidx any, scanBodyP any, inEdgesM any, inCntM any, abnormalM any, hasCeM any) any {
	return xaAirOptLScScanU(
		rpo,
		blocks,
		blkidx,
		scanBodyP,
		0,
		nil,
		nil,
		0,
		0,
		nil,
		func() any { if (alLen(inEdgesM) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(inEdgesM), inEdgesM, map[any]any{}) }(),
		func() any { if (alLen(inCntM) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(inCntM), inCntM, map[any]any{}) }(),
		func() any { if (alLen(abnormalM) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(abnormalM), abnormalM, map[any]any{}) }(),
		func() any { if (alLen(hasCeM) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(hasCeM), hasCeM, map[any]any{}) }(),
	)
}

// Checks whether a single fact on a block parameter is safely preserved when substituted with `rep-facts` at AIR-L:
// `"fix"` is always safe to drop; `("kind" K)` and `("tag" T)` require the exact fact on `rep-facts` (needed by atomic
// and offset-checked ops); all other facts (ownership, immutability, range, len-of, noescape, unknown) stay protected.
func xaAirOptLScFactCompatP(f any, repFacts any) any {
	if alEqual(f, "fix") {
		return true
	} else if (pairp(f) && (alEqual(alHead(f), "kind") || alEqual(alHead(f), "tag"))) {
		return xaAirOptListHasEqP(repFacts, f)
	} else {
		return nil
	}
}

// Checks whether every fact in `facts` is preserved by `rep-facts` during AIR-L block-parameter elimination.
func xaAirOptLScFactsCompatP(facts any, repFacts any) any {
	if (facts == nil) {
		return true
	} else if (!(alTruthy(xaAirOptLScFactCompatP(alHead(facts), repFacts)))) {
		return nil
	} else {
		return xaAirOptLScFactsCompatP(alTail(facts), repFacts)
	}
}

// Checks whether a single fact is an AIR-L candidate (safe to inspect against `rep-facts`).
func xaAirOptLScDroppableFactP(f any) any {
	return (alEqual(f, "fix") || (pairp(f) && (alEqual(alHead(f), "kind") || alEqual(alHead(f), "tag"))))
}

// Checks whether a fact list carries any ownership, immutability, range, len-of, noescape, or unknown fact
// that is not guaranteed to be preserved when replacing a block parameter at AIR-L.
func xaAirOptLScProtectedFactP(facts any) any {
	if (facts == nil) {
		return nil
	} else if (!alTruthy(xaAirOptLScDroppableFactP(alHead(facts)))) {
		return true
	} else {
		return xaAirOptLScProtectedFactP(alTail(facts))
	}
}

// Builds a membership set of a block's formal parameter names to prevent simultaneous-param substitution cycles.
func xaAirOptLScBparamSet(bparams any, acc any) any {
	if (bparams == nil) {
		return acc
	} else {
		return xaAirOptLScBparamSet(alTail(bparams), alPut(acc, xaAirVParamName(alHead(bparams)), true))
	}
}

// Checks whether every incoming edge slot j passes either self (pname) or a single agreeing 'var name; returns rep or nil.
func xaAirOptLScCheckParam(edges any, j any, pname any, rep any) any {
	if (edges == nil) {
		return rep
	} else {
		arg := nth(j, alHead(edges))
		if (!(alEq(xaAirVOpTag(arg), alSym("var")))) {
			return nil
		} else {
			aname := xaAirVOpArg1(arg)
			if alEqual(aname, pname) {
				return xaAirOptLScCheckParam(alTail(edges), j, pname, rep)
			} else if (rep == nil) {
				return xaAirOptLScCheckParam(alTail(edges), j, pname, aname)
			} else if alEqual(rep, aname) {
				return xaAirOptLScCheckParam(alTail(edges), j, pname, rep)
			} else {
				return nil
			}
		}
	}
}

// Inspects one block's parameters for trivial single-pred or loop-invariant SSA definitions; returns (kept mask subst any-drop).
// Path-compresses rep through subst so long trivial chains always resolve in 1 hop, and guards immutable/unique/young reps.
func xaAirOptLScParamsLoop(bparams any, j any, edges any, bpSet any, bRpo any, rpoNum any, valtbl any, origBlocks any, mutM any, keptAcc any, maskAcc any, subst any, anyDrop any) any {
	if (bparams == nil) {
		return []any{reverse(keptAcc), reverse(maskAcc), subst, anyDrop}
	} else {
		p := alHead(bparams)
		pname := xaAirVParamName(p)
		pty := xaAirVParamType(p)
		pfacts := xaAirVParamFacts(p)
		vfacts := xaAirVValFacts(pname, valtbl)
		rootOp := xaWordLScResolveParam(
			pname,
			pty,
			pfacts,
			vfacts,
			edges,
			j,
			bpSet,
			bRpo,
			rpoNum,
			valtbl,
			origBlocks,
			mutM,
			subst,
		)
		if (!(rootOp == nil)) {
			return xaAirOptLScParamsLoop(
				alTail(bparams),
				alWrap((j + 1)),
				edges,
				bpSet,
				bRpo,
				rpoNum,
				valtbl,
				origBlocks,
				mutM,
				keptAcc,
				alCons(nil, maskAcc),
				alPut(subst, pname, rootOp),
				true,
			)
		} else {
			return xaAirOptLScParamsLoop(
				alTail(bparams),
				alWrap((j + 1)),
				edges,
				bpSet,
				bRpo,
				rpoNum,
				valtbl,
				origBlocks,
				mutM,
				alCons(p, keptAcc),
				alCons(true, maskAcc),
				subst,
				anyDrop,
			)
		}
	}
}

// Collects all trivial and loop-invariant block parameters across reachable non-entry, non-handler blocks.
func xaAirOptLScFindElim(rpo any, blocks any, origBlocks any, inEdgesM any, abnormalM any, rpoNum any, valtbl any, mutM any, dropM any, newBpM any, subst any) any {
	if (rpo == nil) {
		return []any{dropM, newBpM, subst}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bparams := xaAirBlkParams(blk)
		if ((b == 0) ||
			(bparams == nil) ||
			alHas(abnormalM, b) ||
			alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler"))) {
			return xaAirOptLScFindElim(
				alTail(rpo),
				blocks,
				origBlocks,
				inEdgesM,
				abnormalM,
				rpoNum,
				valtbl,
				mutM,
				dropM,
				newBpM,
				subst,
			)
		} else {
			edges := alGet(inEdgesM, b)
			if (edges == nil) {
				return xaAirOptLScFindElim(
					alTail(rpo),
					blocks,
					origBlocks,
					inEdgesM,
					abnormalM,
					rpoNum,
					valtbl,
					mutM,
					dropM,
					newBpM,
					subst,
				)
			} else {
				bpSet := xaAirOptLScBparamSet(bparams, map[any]any{})
				pr := xaAirOptLScParamsLoop(
					bparams,
					0,
					edges,
					bpSet,
					xaAirOptRnGet(rpoNum, b),
					rpoNum,
					valtbl,
					origBlocks,
					mutM,
					nil,
					nil,
					subst,
					nil,
				)
				if (nth(3, pr) == nil) {
					return xaAirOptLScFindElim(
						alTail(rpo),
						blocks,
						origBlocks,
						inEdgesM,
						abnormalM,
						rpoNum,
						valtbl,
						mutM,
						dropM,
						newBpM,
						subst,
					)
				} else {
					return xaAirOptLScFindElim(
						alTail(rpo),
						blocks,
						origBlocks,
						inEdgesM,
						abnormalM,
						rpoNum,
						valtbl,
						mutM,
						alPut(dropM, xaAirBlkName(blk), nth(1, pr)),
						alPut(newBpM, b, nth(0, pr)),
						nth(2, pr),
					)
				}
			}
		}
	}
}

// Filters a block-reference argument list according to a boolean keep-mask.
func xaAirOptLScFilterMask(args any, mask any, acc any) any {
	if ((args == nil) || (mask == nil)) {
		return reverse(acc)
	} else {
		return xaAirOptLScFilterMask(
			alTail(args),
			alTail(mask),
			func() any { if alTruthy(alHead(mask)) { return alCons(alHead(args), acc) }; return acc }(),
		)
	}
}

// Strips eliminated parameter slots from a single 'blk-ref operand without self-recursion.
func xaAirOptLScStripBlkref(opnd any, dropM any) any {
	if (pairp(opnd) && alEq(alHead(opnd), alSym("blk-ref"))) {
		mask := alGet(dropM, nth(1, opnd))
		if (mask == nil) {
			return opnd
		} else {
			return []any{alSym("blk-ref"), nth(1, opnd), xaAirOptLScFilterMask(nth(2, opnd), mask, nil)}
		}
	} else {
		return opnd
	}
}

// Strips eliminated parameter slots from a single 'blk-ref or 'sw-arm operand.
func xaAirOptLScStripOp(opnd any, dropM any) any {
	if (!pairp(opnd)) {
		return opnd
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("blk-ref")) {
			return xaAirOptLScStripBlkref(opnd, dropM)
		} else if alEq(tag, alSym("sw-arm")) {
			bref := nth(2, opnd)
			nbref := xaAirOptLScStripBlkref(bref, dropM)
			if alEq(nbref, bref) {
				return opnd
			} else {
				return []any{alSym("sw-arm"), nth(1, opnd), nbref}
			}
		} else {
			return opnd
		}
	}
}

// Strips eliminated parameter slots across a terminator's operand list, preserving identity when unchanged.
func xaAirOptLScStripOps(ops any, dropM any, acc any, chg any) any {
	if (ops == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		o0 := alHead(ops)
		o1 := xaAirOptLScStripOp(o0, dropM)
		return xaAirOptLScStripOps(
			alTail(ops),
			dropM,
			alCons(o1, acc),
			alOr(chg, func() any { return (!(alEq(o0, o1))) }),
		)
	}
}

// Rewrites a terminator's blk-ref argument lists to match stripped target block parameters.
func xaAirOptLScStripTerm(term any, dropM any) any {
	if ((term == nil) || (alLen(dropM) == 0)) {
		return term
	} else {
		args := xaAirTermArgs(term)
		nargs := xaAirOptLScStripOps(args, dropM, nil, nil)
		if (nargs == nil) {
			return term
		} else {
			return xaAirMkTerm(xaAirTermOp(term), nargs, xaAirTermSrc(term), xaAirTermAttrs(term))
		}
	}
}

// Applies eliminated block params, stripped edge args, and transitive substitutions (parameter `len-of` facts too)
// across reachable blocks.
func xaAirOptLScApplyRpo(rpo any, blocks any, dropM any, newBpM any, subst any, blksM any) any {
	if (rpo == nil) {
		return blksM
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bp0 := func() any { if alHas(newBpM, b) { return alGet(newBpM, b) }; return xaAirBlkParams(blk) }()
		bp1 := xaAirOptSubstParams(bp0, subst)
		hasNbp := (alHas(newBpM, b) || (!(alEq(bp1, bp0))))
		insts0 := xaAirBlkInsts(blk)
		insts1 := xaAirOptSubstInstsIfChanged(insts0, 0, alLen(insts0), subst)
		term0 := xaAirBlkTerm(blk)
		term1 := xaAirOptLScStripTerm(term0, dropM)
		term2 := xaAirOptSubstTerm(term1, subst)
		nblksM := func() any { if (alTruthy(hasNbp) || (!(alEq(insts1, insts0))) || (!(alEq(term2, term0)))) { return alPut(blksM, b, xaAirMkBlk(b, xaAirBlkName(blk), bp1, insts1, term2, xaAirBlkAttrs(blk))) }; return blksM }()
		return xaAirOptLScApplyRpo(alTail(rpo), blocks, dropM, newBpM, subst, nblksM)
	}
}

// Looks up a block's latest version from an edit overlay map or falls back to the original block vector.
func xaAirOptLScBlkAt(b any, blocks any, blksM any) any {
	eb := alGet(blksM, b)
	if (eb == nil) {
		return alVecRef(blocks, b)
	} else {
		return eb
	}
}

// Checks whether target block tblk has compatible attributes for merging into a predecessor with cold flag cur-cold.
func xaAirOptLScMergeAttrsOkP(tattrs any, curCold any) any {
	return alOr(
		(tattrs == nil),
		func() any {
			return alAnd(
				curCold,
				func() any {
					return alAnd(
						pairp(tattrs),
						func() any {
							return alAnd((alTail(tattrs) == nil), func() any { return xaAirOptTagsHasP(tattrs, "cold") })
						},
					)
				},
			)
		},
	)
}

// Checks whether a block's first instruction is a pinned op (such as h.refine) that must stay in the leading prefix.
func xaAirOptLScStartsPinnedP(insts any) any {
	if (alLen(insts) <= 0) {
		return nil
	} else {
		op := xaAirInstOp(alVecRef(insts, 0))
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		info := xaAirOpInfo(opstr)
		return ((!(info == nil)) && (!((nth(5, info) & 4) == 0)))
	}
}

// Checks if a terminator is a parameterless unconditional jump and returns its target block ID, or nil.
func xaAirOptLScJumpTargetId(term any, blkidx any) any {
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "jump")) {
		targs := xaAirTermArgs(term)
		if (pairp(targs) &&
			(alTail(targs) == nil) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")) &&
			(xaAirVOpArg2(alHead(targs)) == nil)) {
			return alGet(blkidx, xaAirVOpArg1(alHead(targs)))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Follows a chain of single-predecessor parameterless unconditional jumps from head block b, absorbing each target.
func xaAirOptLScMergeChain(b any, curTerm any, curCold any, curHasCe any, revAcc any, blocks any, blksM any, blkidx any, inCntM any, abnormalM any, hasCeM any, absorbed any, mergedAny any) any {
	tid := func() any { if alTruthy(curHasCe) { return nil }; return xaAirOptLScJumpTargetId(curTerm, blkidx) }()
	if ((tid == nil) ||
		(tid == 0) ||
		(tid == b) ||
		alHas(absorbed, tid) ||
		alHas(abnormalM, tid) ||
		(!(alEqual(alGet(inCntM, tid), 1)))) {
		return []any{revAcc, curTerm, absorbed, mergedAny}
	} else {
		tblk := xaAirOptLScBlkAt(tid, blocks, blksM)
		tparams := xaAirBlkParams(tblk)
		tattrs := xaAirBlkAttrs(tblk)
		ti := xaAirBlkInsts(tblk)
		predNonempty := func() any { if alTruthy(mergedAny) { return pairp(revAcc) }; return (alLen(xaAirBlkInsts(xaAirOptLScBlkAt(b, blocks, blksM))) > 0) }()
		if ((!(tparams == nil)) ||
			(!(alTruthy(xaAirOptLScMergeAttrsOkP(tattrs, curCold)))) ||
			(alTruthy(predNonempty) && alTruthy(xaAirOptLScStartsPinnedP(ti)))) {
			return []any{revAcc, curTerm, absorbed, mergedAny}
		} else {
			baseRev := func() any {
				if alTruthy(mergedAny) {
					return revAcc
				} else {
					bi := xaAirBlkInsts(xaAirOptLScBlkAt(b, blocks, blksM))
					return xaAirOptVecToRevList(bi, 0, alLen(bi), nil)
				}
			}()
			nrev := xaAirOptVecToRevList(ti, 0, alLen(ti), baseRev)
			return xaAirOptLScMergeChain(
				b,
				xaAirBlkTerm(tblk),
				curCold,
				alHas(hasCeM, tid),
				nrev,
				blocks,
				blksM,
				blkidx,
				inCntM,
				abnormalM,
				hasCeM,
				alPut(absorbed, tid, true),
				true,
			)
		}
	}
}

// Merges single-predecessor unconditional-jump blocks in forward RPO order (always starting at chain heads).
func xaAirOptLScMergeRpo(rpo any, blocks any, blksM any, blkidx any, inCntM any, abnormalM any, hasCeM any, mergedM any, absorbed any) any {
	if (rpo == nil) {
		return alCons(mergedM, absorbed)
	} else {
		b := alHead(rpo)
		if alHas(absorbed, b) {
			return xaAirOptLScMergeRpo(
				alTail(rpo),
				blocks,
				blksM,
				blkidx,
				inCntM,
				abnormalM,
				hasCeM,
				mergedM,
				absorbed,
			)
		} else {
			blk := xaAirOptLScBlkAt(b, blocks, blksM)
			coldP := xaAirOptTagsHasP(xaAirBlkAttrs(blk), "cold")
			mc := xaAirOptLScMergeChain(
				b,
				xaAirBlkTerm(blk),
				coldP,
				alHas(hasCeM, b),
				nil,
				blocks,
				blksM,
				blkidx,
				inCntM,
				abnormalM,
				hasCeM,
				absorbed,
				nil,
			)
			if (nth(3, mc) == nil) {
				return xaAirOptLScMergeRpo(
					alTail(rpo),
					blocks,
					blksM,
					blkidx,
					inCntM,
					abnormalM,
					hasCeM,
					mergedM,
					absorbed,
				)
			} else {
				nblk := xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirListToVec(reverse(nth(0, mc))),
					nth(1, mc),
					xaAirBlkAttrs(blk),
				)
				return xaAirOptLScMergeRpo(
					alTail(rpo),
					blocks,
					blksM,
					blkidx,
					inCntM,
					abnormalM,
					hasCeM,
					alPut(mergedM, b, nblk),
					nth(2, mc),
				)
			}
		}
	}
}

// Compacts surviving reachable, non-absorbed blocks contiguously from 0 while recording old-to-new IDs and blkidx.
func xaAirOptLScCompactLoop(blocks any, b any, nb any, rpoNum any, blksM any, mergedM any, absorbed any, nextId any, acc any, blkidx any, idMap any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), blkidx, idMap}
	} else if (((b == 0) || alTruthy(xaAirOptRnHas(rpoNum, b))) && (!(alHas(absorbed, b)))) {
		mb := alGet(mergedM, b)
		blk0 := func() any { if (!(mb == nil)) { return mb }; return xaAirOptLScBlkAt(b, blocks, blksM) }()
		bname := xaAirBlkName(blk0)
		nblk := func() any {
			if (xaAirBlkId(blk0) == nextId) {
				return blk0
			} else {
				return xaAirMkBlk(
					nextId,
					bname,
					xaAirBlkParams(blk0),
					xaAirBlkInsts(blk0),
					xaAirBlkTerm(blk0),
					xaAirBlkAttrs(blk0),
				)
			}
		}()
		return xaAirOptLScCompactLoop(
			blocks,
			alWrap((b + 1)),
			nb,
			rpoNum,
			blksM,
			mergedM,
			absorbed,
			alWrap((nextId + 1)),
			alCons(nblk, acc),
			alPut(blkidx, bname, nextId),
			func() any { if (idMap == nil) { return nil }; return alPut(idMap, b, nextId) }(),
		)
	} else {
		return xaAirOptLScCompactLoop(
			blocks,
			alWrap((b + 1)),
			nb,
			rpoNum,
			blksM,
			mergedM,
			absorbed,
			nextId,
			acc,
			blkidx,
			idMap,
		)
	}
}

// Runs AIR-L trivial/loop-invariant block-parameter elimination, single-predecessor jump block merging,
// and unreachable-block compaction; returns (blocks blkidx changed rpo-pair).
func xaAirOptLSimpCfgCore(blocks any, origBlocks any, blkidx any, valtbl any, rrOpt any, hasHnd any, hasHcase any) any {
	nb := alLen(blocks)
	if (nb <= 1) {
		return []any{
			blocks,
			blkidx,
			nil,
			func() any { if (nb == 1) { return alCons([]any{0}, alPut(map[any]any{}, 0, 0)) }; return nil }(),
		}
	} else {
		rr := func() any { if (rrOpt == nil) { return xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd) }; return rrOpt }()
		rpo := alHead(rr)
		rpoNum := alTail(rr)
		sc := xaAirOptLScScanRpo(
			rpo,
			blocks,
			blkidx,
			alOr(hasHnd, func() any { return hasHcase }),
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		inEdgesM := nth(0, sc)
		inCntM := nth(1, sc)
		abnormalM := nth(2, sc)
		hasCeM := nth(3, sc)
		rw := func() any { if (alTruthy(hasHnd) || alTruthy(hasHcase)) { return nil }; return xaAirOptLPairFirst(blocks, blkidx, inCntM, valtbl) }()
		bs := func() any { if (rw == nil) { return blocks }; return xaAirOptHMergeBlks(blocks, 0, nb, rw, nil) }()
		rr1 := func() any { if (rw == nil) { return rr }; return xaAirOptBlksRpoOpt(bs, blkidx, nil) }()
		rpo1 := alHead(rr1)
		rn1 := alTail(rr1)
		mutM := xaAirOptLScBuildMutSet(origBlocks, inEdgesM, valtbl)
		el := xaAirOptLScFindElim(
			rpo1,
			bs,
			origBlocks,
			inEdgesM,
			abnormalM,
			rn1,
			valtbl,
			mutM,
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		dropM := nth(0, el)
		newBpM := nth(1, el)
		subst := nth(2, el)
		blksM := func() any { if (alLen(dropM) == 0) { return map[any]any{} }; return xaAirOptLScApplyRpo(rpo1, bs, dropM, newBpM, subst, map[any]any{}) }()
		mr := xaAirOptLScMergeRpo(
			rpo1,
			bs,
			blksM,
			blkidx,
			inCntM,
			abnormalM,
			hasCeM,
			map[any]any{},
			map[any]any{},
		)
		mergedM := alHead(mr)
		absorbed := alTail(mr)
		hasUnreach := (xaAirOptRnCount(rn1) < nb)
		if ((alLen(dropM) == 0) && (alLen(mergedM) == 0) && (!alTruthy(hasUnreach))) {
			return []any{bs, blkidx, (!(rw == nil)), rr1}
		} else {
			cp := xaAirOptLScCompactLoop(
				bs,
				0,
				nb,
				rn1,
				blksM,
				mergedM,
				absorbed,
				0,
				nil,
				map[any]any{},
				xaAirOptIdmInit(nb),
			)
			nblks := nth(0, cp)
			nblkidx := nth(1, cp)
			idMap := xaAirOptIdmTable(nb, rn1, absorbed, nth(2, cp))
			nrpo := xaAirOptRemapRpo(rpo1, idMap, nil)
			nrpoNum := xaAirOptRpoRank(nrpo, alLen(nblks))
			return []any{nblks, nblkidx, true, alCons(nrpo, nrpoNum)}
		}
	}
}

// Extracts `(cond-var h-id c-id)` from a 0-arg `br` terminator between two distinct non-self blocks, else nil.
func xaAirOptLFdBr(blk any, b any, blkidx any) any {
	term := xaAirBlkTerm(blk)
	if ((term == nil) ||
		(!(alEqual(func() any {
			o := xaAirTermOp(term)
			if stringp(o) {
				return o
			} else {
				return alStr(o)
			}
		}(), "br")))) {
		return nil
	} else {
		targs := xaAirTermArgs(term)
		c := nth(0, targs)
		tr := nth(1, targs)
		fr := nth(2, targs)
		if (alEq(xaAirVOpTag(c), alSym("var")) &&
			alEq(xaAirVOpTag(tr), alSym("blk-ref")) &&
			(xaAirVOpArg2(tr) == nil) &&
			alEq(xaAirVOpTag(fr), alSym("blk-ref")) &&
			(xaAirVOpArg2(fr) == nil)) {
			hi := alGet(blkidx, xaAirVOpArg1(tr))
			ci := alGet(blkidx, xaAirVOpArg1(fr))
			if ((!(hi == nil)) &&
				(!(ci == nil)) &&
				(!(hi == ci)) &&
				(!(hi == b)) &&
				(!(ci == b)) &&
				(hi > 0) &&
				(ci > 0)) {
				return []any{xaAirVOpArg1(c), hi, ci}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Extracts `(tgt-id . edge-args)` from an unconditional `jump` terminator, else nil.
func xaAirOptLFdJump(blk any, blkidx any) any {
	term := xaAirBlkTerm(blk)
	if ((term == nil) ||
		(!(alEqual(func() any {
			o := xaAirTermOp(term)
			if stringp(o) {
				return o
			} else {
				return alStr(o)
			}
		}(), "jump")))) {
		return nil
	} else {
		r := alHead(xaAirTermArgs(term))
		if alEq(xaAirVOpTag(r), alSym("blk-ref")) {
			tid := alGet(blkidx, xaAirVOpArg1(r))
			if ((!(tid == nil)) && (tid > 0)) {
				return alCons(tid, xaAirVOpArg2(r))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Fast zero-map probe checking whether any block in `blocks` starts two consecutive diamond shapes
// `P->(h1,c1)->j1->(h2,c2)->j2` whose join `j1` has at most 3 instructions.
func xaAirOptLFdHasCandP(blocks any, b any, nb any, blkidx any) any {
	if (b >= nb) {
		return nil
	} else {
		br1 := xaAirOptLFdBr(alVecRef(blocks, b), b, blkidx)
		if (br1 == nil) {
			return xaAirOptLFdHasCandP(blocks, alWrap((b + 1)), nb, blkidx)
		} else {
			j1a := xaAirOptLFdJump(alVecRef(blocks, nth(1, br1)), blkidx)
			j1b := func() any { if (j1a == nil) { return nil }; return xaAirOptLFdJump(alVecRef(blocks, nth(2, br1)), blkidx) }()
			if ((!(j1b == nil)) && (alHead(j1a) == alHead(j1b))) {
				bj1 := alVecRef(blocks, alHead(j1a))
				br2 := func() any { if (alLen(xaAirBlkInsts(bj1)) <= 3) { return xaAirOptLFdBr(bj1, alHead(j1a), blkidx) }; return nil }()
				if (br2 == nil) {
					return xaAirOptLFdHasCandP(blocks, alWrap((b + 1)), nb, blkidx)
				} else {
					j2a := xaAirOptLFdJump(alVecRef(blocks, nth(1, br2)), blkidx)
					j2b := func() any { if (j2a == nil) { return nil }; return xaAirOptLFdJump(alVecRef(blocks, nth(2, br2)), blkidx) }()
					if ((!(j2b == nil)) && (alHead(j2a) == alHead(j2b))) {
						return true
					} else {
						return xaAirOptLFdHasCandP(blocks, alWrap((b + 1)), nb, blkidx)
					}
				}
			} else {
				return xaAirOptLFdHasCandP(blocks, alWrap((b + 1)), nb, blkidx)
			}
		}
	}
}

// Tail-recursive counting worklist: `ops` is the operand list being scanned and `rest` the stack of operand lists
// suspended at a nested blk-ref or sw-arm, keeping the nested walk free of non-tail direct self-recursion.
func xaAirOptLFdUseOpsWl(ops any, rest any, want any, um any) any {
	if (ops == nil) {
		if (rest == nil) {
			return um
		} else {
			return xaAirOptLFdUseOpsWl(alHead(rest), alTail(rest), want, um)
		}
	} else {
		o := alHead(ops)
		tg := func() any { if pairp(o) { return alHead(o) }; return nil }()
		if alEq(tg, alSym("var")) {
			nm := nth(1, o)
			if ((!(want == nil)) && (!(alHas(want, nm)))) {
				return xaAirOptLFdUseOpsWl(alTail(ops), rest, want, um)
			} else {
				c := alGet(um, nm)
				return xaAirOptLFdUseOpsWl(
					alTail(ops),
					rest,
					want,
					alPut(um, nm, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
				)
			}
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirOptLFdUseOpsWl(nth(2, o), alCons(alTail(ops), rest), want, um)
		} else if (alEq(tg, alSym("sw-arm")) && pairp(nth(2, o)) && alEq(alHead(nth(2, o)), alSym("blk-ref"))) {
			return xaAirOptLFdUseOpsWl(nth(2, nth(2, o)), alCons(alTail(ops), rest), want, um)
		} else {
			return xaAirOptLFdUseOpsWl(alTail(ops), rest, want, um)
		}
	}
}

// Increments SSA var use counts in `um` for an operand list (only for vars in `want` when `want` is non-nil).
func xaAirOptLFdUseOps(ops any, want any, um any) any {
	return xaAirOptLFdUseOpsWl(ops, nil, want, um)
}

// Records canonical unattributed `l.eq`/`l.ne` definitions in `eq-m` across one block's instructions.
func xaAirOptLFdScanEq(insts any, i any, n any, eqM any) any {
	if (i >= n) {
		return eqM
	} else {
		ins := alVecRef(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		eq1 := func() any {
			if (pairp(dsts) &&
				(alTail(dsts) == nil) &&
				(xaAirInstAttrs(ins) == nil) &&
				(alEqual(op, "l.eq") || alEqual(op, "l.ne")) &&
				pairp(args) &&
				pairp(alTail(args))) {
				k := xaAirOptGvnTestKey(op, nth(0, args), nth(1, args))
				if (k == nil) {
					return eqM
				} else {
					return alPut(eqM, xaAirVDstName(alHead(dsts)), k)
				}
			} else {
				return eqM
			}
		}()
		return xaAirOptLFdScanEq(insts, alWrap((i + 1)), n, eq1)
	}
}

// Adds single-dst names of `insts` to `want` so global use counting ignores unrelated SSA variables.
func xaAirOptLFdAddWant(insts any, i any, n any, want any) any {
	if (i >= n) {
		return want
	} else {
		dsts := xaAirInstDsts(alVecRef(insts, i))
		return xaAirOptLFdAddWant(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alPut(want, xaAirVDstName(alHead(dsts)), true) }; return want }(),
		)
	}
}

// Counts incoming terminator edges into each block id.
func xaAirOptLFdIncntOps(ops any, blkidx any, ic any) any {
	if (ops == nil) {
		return ic
	} else {
		o := alHead(ops)
		tg := func() any { if pairp(o) { return alHead(o) }; return nil }()
		bref := func() any {
			if alEq(tg, alSym("blk-ref")) {
				return o
			} else if (alEq(tg, alSym("sw-arm")) && pairp(nth(2, o)) && alEq(alHead(nth(2, o)), alSym("blk-ref"))) {
				return nth(2, o)
			} else {
				return nil
			}
		}()
		tid := func() any { if (bref == nil) { return nil }; return alGet(blkidx, nth(1, bref)) }()
		return xaAirOptLFdIncntOps(
			alTail(ops),
			blkidx,
			func() any {
				if (tid == nil) {
					return ic
				} else {
					c := alGet(ic, tid)
					return alPut(ic, tid, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }())
				}
			}(),
		)
	}
}

// Pass 1: builds `in-cnt-m` and `eq-def-m` across all blocks without counting unrelated SSA variable uses.
func xaAirOptLFdAnalyze1(blocks any, b any, nb any, blkidx any, ic any, eqM any) any {
	if (b >= nb) {
		return alCons(ic, eqM)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		return xaAirOptLFdAnalyze1(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			xaAirOptLFdIncntOps(targs, blkidx, ic),
			xaAirOptLFdScanEq(insts, 0, alLen(insts), eqM),
		)
	}
}

// Collects dst names of candidate diamond joins `j1` whose branch condition matches their predecessor diamond's,
// returning `(want . any-candidate)` so a 0-instruction `j1` still reports a candidate and fusion stays local.
func xaAirOptLFdCollectWant(blocks any, b any, nb any, blkidx any, ic any, eqM any, want any, cand any) any {
	if (b >= nb) {
		return alCons(want, cand)
	} else {
		br1 := xaAirOptLFdBr(alVecRef(blocks, b), b, blkidx)
		if (br1 == nil) {
			return xaAirOptLFdCollectWant(blocks, alWrap((b + 1)), nb, blkidx, ic, eqM, want, cand)
		} else {
			h1 := nth(1, br1)
			c1b := nth(2, br1)
			j1a := func() any { if (alEqual(alGet(ic, h1), 1) && alEqual(alGet(ic, c1b), 1)) { return xaAirOptLFdJump(alVecRef(blocks, h1), blkidx) }; return nil }()
			j1b := func() any { if (j1a == nil) { return nil }; return xaAirOptLFdJump(alVecRef(blocks, c1b), blkidx) }()
			if ((!(j1b == nil)) && (alHead(j1a) == alHead(j1b)) && alEqual(alGet(ic, alHead(j1a)), 2)) {
				j1 := alHead(j1a)
				bj1 := alVecRef(blocks, j1)
				j1i := xaAirBlkInsts(bj1)
				br2 := func() any { if (alLen(j1i) <= 3) { return xaAirOptLFdBr(bj1, j1, blkidx) }; return nil }()
				if ((!(br2 == nil)) && alTruthy(xaAirOptLFdSameCondP(nth(0, br1), nth(0, br2), eqM))) {
					return xaAirOptLFdCollectWant(
						blocks,
						alWrap((b + 1)),
						nb,
						blkidx,
						ic,
						eqM,
						xaAirOptLFdAddWant(j1i, 0, alLen(j1i), want),
						true,
					)
				} else {
					return xaAirOptLFdCollectWant(blocks, alWrap((b + 1)), nb, blkidx, ic, eqM, want, cand)
				}
			} else {
				return xaAirOptLFdCollectWant(blocks, alWrap((b + 1)), nb, blkidx, ic, eqM, want, cand)
			}
		}
	}
}

// Counts uses inside one block's instruction range `i..n`, restricted to the tiny `want` set of
// candidate join-block SSA values so unrelated variables never enter the count map.
func xaAirOptLFdCountWantInsts(insts any, i any, n any, want any, um any) any {
	if (i >= n) {
		return um
	} else {
		return xaAirOptLFdCountWantInsts(
			insts,
			alWrap((i + 1)),
			n,
			want,
			xaAirOptLFdUseOps(xaAirInstArgs(alVecRef(insts, i)), want, um),
		)
	}
}

// Counts uses across all blocks restricted to `want`.
func xaAirOptLFdCountWant(blocks any, b any, nb any, want any, um any) any {
	if (b >= nb) {
		return um
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		u1 := xaAirOptLFdCountWantInsts(insts, 0, alLen(insts), want, um)
		term := xaAirBlkTerm(blk)
		return xaAirOptLFdCountWant(
			blocks,
			alWrap((b + 1)),
			nb,
			want,
			func() any { if (term == nil) { return u1 }; return xaAirOptLFdUseOps(xaAirTermArgs(term), want, u1) }(),
		)
	}
}

// Counts only candidate join definitions used by an arm; unrelated SSA values need no counts.
func xaAirOptLFdBlkUses(blk any, want any) any {
	insts := xaAirBlkInsts(blk)
	u1 := xaAirOptLFdCountWantInsts(insts, 0, alLen(insts), want, map[any]any{})
	term := xaAirBlkTerm(blk)
	if (term == nil) {
		return u1
	} else {
		return xaAirOptLFdUseOps(xaAirTermArgs(term), want, u1)
	}
}

// Partitions `j1`'s instructions into `(h-insts . c-insts)` (dropping the redundant `br` condition `c2`),
// returning nil if any instruction has effects or escapes beyond a single successor arm (`h2` or `c2b`).
func xaAirOptLFdSplitJ1(insts any, i any, n any, c2 any, um any, uh2 any, uc2 any, hAcc any, cAcc any) any {
	if (i >= n) {
		return alCons(reverse(hAcc), reverse(cAcc))
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (d0 == nil) {
			return nil
		} else if (alEqual(d0, c2) && alEqual(alGet(um, d0), 1)) {
			return xaAirOptLFdSplitJ1(insts, alWrap((i + 1)), n, c2, um, uh2, uc2, hAcc, cAcc)
		} else if (!((xaAirInstAttrs(ins) == nil) && alTruthy(xaAirOptDcePureFastP(op)))) {
			return nil
		} else {
			tot := alGet(um, d0)
			nh := alGet(uh2, d0)
			nc := alGet(uc2, d0)
			if ((!(nc == nil)) && (nh == nil) && alEqual(tot, nc)) {
				return xaAirOptLFdSplitJ1(insts, alWrap((i + 1)), n, c2, um, uh2, uc2, hAcc, alCons(ins, cAcc))
			} else if ((!(nh == nil)) && (nc == nil) && alEqual(tot, nh)) {
				return xaAirOptLFdSplitJ1(insts, alWrap((i + 1)), n, c2, um, uh2, uc2, alCons(ins, hAcc), cAcc)
			} else {
				return nil
			}
		}
	}
}

// Builds substitution map `param-name -> arg-op` from block parameters and edge arguments.
func xaAirOptLFdSubstMap(params any, args any, sm any) any {
	if ((params == nil) || (args == nil)) {
		return sm
	} else {
		return xaAirOptLFdSubstMap(
			alTail(params),
			alTail(args),
			alPut(sm, xaAirVParamName(alHead(params)), alHead(args)),
		)
	}
}

// Appends vector `v` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
func xaAirOptLFdAppendVec(v any, i any, n any, sm any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(v, i)
		return xaAirOptLFdAppendVec(
			v,
			alWrap((i + 1)),
			n,
			sm,
			alCons(func() any { if (sm == nil) { return ins }; return xaAirOptSubstInst(ins, sm) }(), acc),
		)
	}
}

// Appends list `ls` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`).
func xaAirOptLFdAppendList(ls any, sm any, acc any) any {
	if (ls == nil) {
		return acc
	} else {
		ins := alHead(ls)
		return xaAirOptLFdAppendList(
			alTail(ls),
			sm,
			alCons(func() any { if (sm == nil) { return ins }; return xaAirOptSubstInst(ins, sm) }(), acc),
		)
	}
}

// Substitutes an operand list with `sm` (or returns `args` unchanged when `sm` is nil).
func xaAirOptLFdSubstOps(args any, sm any, acc any) any {
	if (sm == nil) {
		return args
	} else if (args == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLFdSubstOps(alTail(args), sm, alCons(xaAirOptSubstOp(alHead(args), sm), acc))
	}
}

// True when two branch condition vars `c1` and `c2` are provably identical (`eq` or same pure `l.eq`/`l.ne` key).
func xaAirOptLFdSameCondP(c1 any, c2 any, eqM any) any {
	return alOr(
		alEqual(c1, c2),
		func() any {
			return func() any {
				k1 := alGet(eqM, c1)
				return ((!(k1 == nil)) && alEqual(k1, alGet(eqM, c2)))
			}()
		},
	)
}

// True when a block has no handler or loop-header attribute.
func xaAirOptLFdPlainBlkP(blk any) any {
	a := xaAirBlkAttrs(blk)
	return ((!(alTruthy(xaAirOptTagsHasP(a, "handler")))) &&
		(!(alTruthy(xaAirOptTagsHasP(a, "loop-header")))))
}

// Looks up current version of block `id` in `blks-m` fallback `blocks`.
func xaAirOptLFdGetBlk(id any, blocks any, blksM any) any {
	b := alGet(blksM, id)
	if (b == nil) {
		return alVecRef(blocks, id)
	} else {
		return b
	}
}

// True when every edge argument in `args` is a `'var` operand (preserving var-only ops and `h.refine` dominance).
func xaAirOptLFdAllVarsP(args any) any {
	if (args == nil) {
		return true
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("var")) {
		return xaAirOptLFdAllVarsP(alTail(args))
	} else {
		return nil
	}
}

// Rejects a join parameter whose value cannot be carried across the second diamond's arms once fused:
// a `ptr` param would be re-read after an intervening safepoint (Rule P1) and any non-droppable fact
// (`unique`, `young`, arena/immutable ownership) stops holding once the incoming value outlives the join.
func xaAirOptLFdParamFusableP(p any) any {
	return ((!(alTruthy(xaAirVTypeIsP(xaAirVParamType(p), "ptr")))) &&
		(!alTruthy(xaAirOptLScProtectedFactP(xaAirVParamFacts(p)))))
}

// Gates a join's whole parameter list for fusion, symmetric with `xa-air-opt-l-sc-params-loop`'s rejections.
func xaAirOptLFdParamsFusableP(ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaAirOptLFdParamFusableP(alHead(ps))) {
		return xaAirOptLFdParamsFusableP(alTail(ps))
	} else {
		return nil
	}
}

// True when an instruction ends the lifetime of a value a fused arm would carry past it: `h.arena.exit`
// kills every val of the closing arena region and a consuming reuse op invalidates its unique operand.
func xaAirOptLFdKillsCarriedP(ins any) any {
	op0 := xaAirInstOp(ins)
	opstr := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	return alOr(
		alEqual(opstr, "h.arena.exit"),
		func() any {
			return alOr(
				(!((xaAirVOpFlags(xaAirOpInfo(opstr)) & 64) == 0)),
				func() any {
					return xaAirVIsConsumingP(ins)
				},
			)
		},
	)
}

// Scans `insts[i..n)` for any instruction that would kill a join-parameter value carried into the fused terminator.
func xaAirOptLFdKillsCarriedInstsP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirOptLFdKillsCarriedP(alVecRef(insts, i))) {
		return true
	} else {
		return xaAirOptLFdKillsCarriedInstsP(insts, alWrap((i + 1)), n)
	}
}

// True when either second-diamond arm kills a value that the join parameters would carry to the new terminator.
func xaAirOptLFdArmsKillP(h2i any, c2i any) any {
	return alOr(
		xaAirOptLFdKillsCarriedInstsP(h2i, 0, alLen(h2i)),
		func() any {
			return xaAirOptLFdKillsCarriedInstsP(c2i, 0, alLen(c2i))
		},
	)
}

// Attempts to fuse consecutive same-condition diamonds starting at header `p` (`c1`, `h1`, `c1b` -> `j1` -> ...).
// Returns `(list blks-m dead-m fused-p)`.
func xaAirOptLFdFuseFrom(p any, c1 any, h1 any, c1b any, blocks any, blkidx any, ic any, um any, eqM any, blksM any, deadM any, fused any) any {
	bh1 := xaAirOptLFdGetBlk(h1, blocks, blksM)
	bc1 := xaAirOptLFdGetBlk(c1b, blocks, blksM)
	j1a := xaAirOptLFdJump(bh1, blkidx)
	j1b := func() any { if (j1a == nil) { return nil }; return xaAirOptLFdJump(bc1, blkidx) }()
	if ((j1b == nil) || (!(alHead(j1a) == alHead(j1b)))) {
		return []any{blksM, deadM, fused}
	} else {
		j1 := alHead(j1a)
		bj1 := xaAirOptLFdGetBlk(j1, blocks, blksM)
		j1i := xaAirBlkInsts(bj1)
		br2 := func() any {
			if ((j1 == p) ||
				(j1 == h1) ||
				(j1 == c1b) ||
				alHas(deadM, j1) ||
				(alLen(j1i) > 3) ||
				(!(alEqual(alGet(ic, j1), 2))) ||
				(!alTruthy(xaAirOptLFdPlainBlkP(bj1)))) {
				return nil
			} else {
				return xaAirOptLFdBr(bj1, j1, blkidx)
			}
		}()
		if ((br2 == nil) || (!(alTruthy(xaAirOptLFdSameCondP(c1, nth(0, br2), eqM))))) {
			return []any{blksM, deadM, fused}
		} else {
			c2 := nth(0, br2)
			h2 := nth(1, br2)
			c2b := nth(2, br2)
			bh2 := xaAirOptLFdGetBlk(h2, blocks, blksM)
			bc2 := xaAirOptLFdGetBlk(c2b, blocks, blksM)
			j2a := func() any {
				if (alHas(deadM, h2) ||
					alHas(deadM, c2b) ||
					alHas(blksM, h2) ||
					alHas(blksM, c2b) ||
					(h2 == p) ||
					(h2 == h1) ||
					(h2 == c1b) ||
					(c2b == p) ||
					(c2b == h1) ||
					(c2b == c1b) ||
					(!(alEqual(alGet(ic, h2), 1))) ||
					(!(alEqual(alGet(ic, c2b), 1))) ||
					pairp(xaAirBlkParams(bh2)) ||
					pairp(xaAirBlkParams(bc2)) ||
					(!alTruthy(xaAirOptLFdPlainBlkP(bh2))) ||
					(!alTruthy(xaAirOptLFdPlainBlkP(bc2)))) {
					return nil
				} else {
					return xaAirOptLFdJump(bh2, blkidx)
				}
			}()
			j2b := func() any { if (j2a == nil) { return nil }; return xaAirOptLFdJump(bc2, blkidx) }()
			if ((j2b == nil) || (!(alHead(j2a) == alHead(j2b)))) {
				return []any{blksM, deadM, fused}
			} else {
				j2 := alHead(j2a)
				bj2 := xaAirOptLFdGetBlk(j2, blocks, blksM)
				j1p := xaAirBlkParams(bj1)
				j2p := xaAirBlkParams(bj2)
				if (alHas(deadM, j2) ||
					alHas(blksM, j2) ||
					(j2 == p) ||
					(j2 == h1) ||
					(j2 == c1b) ||
					(j2 == j1) ||
					(j2 == h2) ||
					(j2 == c2b) ||
					(!(alEqual(alGet(ic, j2), 2))) ||
					(!alTruthy(xaAirOptLFdPlainBlkP(bj2))) ||
					(!(xaListLen(j1p) == xaListLen(alTail(j1a)))) ||
					(!(xaListLen(j1p) == xaListLen(alTail(j1b)))) ||
					(!(xaListLen(j2p) == xaListLen(alTail(j2a)))) ||
					(!(xaListLen(j2p) == xaListLen(alTail(j2b)))) ||
					alTruthy(xaAirOptLScStartsPinnedP(xaAirBlkInsts(bh2))) ||
					alTruthy(xaAirOptLScStartsPinnedP(xaAirBlkInsts(bc2))) ||
					(pairp(j1p) &&
						((!alTruthy(xaAirOptLFdParamsFusableP(j1p))) ||
							alTruthy(xaAirOptLFdArmsKillP(xaAirBlkInsts(bh2), xaAirBlkInsts(bc2))) ||
							(!(alTruthy(xaAirOptLFdAllVarsP(alTail(j1a))) && alTruthy(xaAirOptLFdAllVarsP(alTail(j1b)))))))) {
					return []any{blksM, deadM, fused}
				} else {
					ni := alLen(j1i)
					sp := func() any {
						if (ni == 0) {
							return alCons(nil, nil)
						} else {
							return xaAirOptLFdSplitJ1(
								j1i,
								0,
								ni,
								c2,
								um,
								xaAirOptLFdBlkUses(bh2, um),
								xaAirOptLFdBlkUses(bc2, um),
								nil,
								nil,
							)
						}
					}()
					if (sp == nil) {
						return []any{blksM, deadM, fused}
					} else {
						smH := func() any { if (j1p == nil) { return nil }; return xaAirOptLFdSubstMap(j1p, alTail(j1a), map[any]any{}) }()
						smC := func() any { if (j1p == nil) { return nil }; return xaAirOptLFdSubstMap(j1p, alTail(j1b), map[any]any{}) }()
						h1i := xaAirBlkInsts(bh1)
						h2i := xaAirBlkInsts(bh2)
						c1i := xaAirBlkInsts(bc1)
						c2i := xaAirBlkInsts(bc2)
						nh1i := xaAirListToVec(
							reverse(
								xaAirOptLFdAppendVec(
									h2i,
									0,
									alLen(h2i),
									smH,
									xaAirOptLFdAppendList(alHead(sp), smH, xaAirOptLFdAppendVec(h1i, 0, alLen(h1i), nil, nil)),
								),
							),
						)
						nc1i := xaAirListToVec(
							reverse(
								xaAirOptLFdAppendVec(
									c2i,
									0,
									alLen(c2i),
									smC,
									xaAirOptLFdAppendList(alTail(sp), smC, xaAirOptLFdAppendVec(c1i, 0, alLen(c1i), nil, nil)),
								),
							),
						)
						j2name := xaAirBlkName(bj2)
						nh1args := xaAppendFast(alTail(j1a), xaAirOptLFdSubstOps(alTail(j2a), smH, nil))
						nc1args := xaAppendFast(alTail(j1b), xaAirOptLFdSubstOps(alTail(j2b), smC, nil))
						nh1 := xaAirMkBlk(
							xaAirBlkId(bh1),
							xaAirBlkName(bh1),
							nil,
							nh1i,
							xaAirMkTerm(
								"jump",
								[]any{[]any{alSym("blk-ref"), j2name, nh1args}},
								xaAirTermSrc(xaAirBlkTerm(bh1)),
								nil,
							),
							xaAirBlkAttrs(bh1),
						)
						nc1 := xaAirMkBlk(
							xaAirBlkId(bc1),
							xaAirBlkName(bc1),
							nil,
							nc1i,
							xaAirMkTerm(
								"jump",
								[]any{[]any{alSym("blk-ref"), j2name, nc1args}},
								xaAirTermSrc(xaAirBlkTerm(bc1)),
								nil,
							),
							xaAirBlkAttrs(bc1),
						)
						nj2 := xaAirMkBlk(
							xaAirBlkId(bj2),
							j2name,
							xaAppendFast(j1p, j2p),
							xaAirBlkInsts(bj2),
							xaAirBlkTerm(bj2),
							xaAirBlkAttrs(bj2),
						)
						bm1 := alPut(alPut(alPut(blksM, h1, nh1), c1b, nc1), j2, nj2)
						dm1 := alPut(alPut(alPut(deadM, j1, true), h2, true), c2b, true)
						return xaAirOptLFdFuseFrom(p, c1, h1, c1b, blocks, blkidx, ic, um, eqM, bm1, dm1, true)
					}
				}
			}
		}
	}
}

// Drives consecutive same-condition diamond fusion across all blocks `b..nb`.
func xaAirOptLFdLoop(blocks any, b any, nb any, blkidx any, ic any, um any, eqM any, blksM any, deadM any, chg any) any {
	if (b >= nb) {
		return alCons(blksM, chg)
	} else if alHas(deadM, b) {
		return xaAirOptLFdLoop(blocks, alWrap((b + 1)), nb, blkidx, ic, um, eqM, blksM, deadM, chg)
	} else {
		blk := xaAirOptLFdGetBlk(b, blocks, blksM)
		br := xaAirOptLFdBr(blk, b, blkidx)
		if (br == nil) {
			return xaAirOptLFdLoop(blocks, alWrap((b + 1)), nb, blkidx, ic, um, eqM, blksM, deadM, chg)
		} else {
			h1 := nth(1, br)
			c1b := nth(2, br)
			bh1 := xaAirOptLFdGetBlk(h1, blocks, blksM)
			bc1 := xaAirOptLFdGetBlk(c1b, blocks, blksM)
			if (alHas(deadM, h1) ||
				alHas(deadM, c1b) ||
				(!(alEqual(alGet(ic, h1), 1))) ||
				(!(alEqual(alGet(ic, c1b), 1))) ||
				pairp(xaAirBlkParams(bh1)) ||
				pairp(xaAirBlkParams(bc1)) ||
				(!alTruthy(xaAirOptLFdPlainBlkP(bh1))) ||
				(!alTruthy(xaAirOptLFdPlainBlkP(bc1)))) {
				return xaAirOptLFdLoop(blocks, alWrap((b + 1)), nb, blkidx, ic, um, eqM, blksM, deadM, chg)
			} else {
				fr := xaAirOptLFdFuseFrom(b, nth(0, br), h1, c1b, blocks, blkidx, ic, um, eqM, blksM, deadM, nil)
				return xaAirOptLFdLoop(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					ic,
					um,
					eqM,
					nth(0, fr),
					nth(1, fr),
					alOr(chg, func() any { return nth(2, fr) }),
				)
			}
		}
	}
}

// Rebuilds the block vector applying fused diamond updates from `blks-m`.
func xaAirOptLFdRebuild(blocks any, b any, nb any, blksM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		u := alGet(blksM, b)
		return xaAirOptLFdRebuild(
			blocks,
			alWrap((b + 1)),
			nb,
			blksM,
			alCons(func() any { if (u == nil) { return alVecRef(blocks, b) }; return u }(), acc),
		)
	}
}

// Fuses consecutive same-condition AIR-L diamonds (such as repeated `vec-ref` mutable-vs-immutable kind checks)
// into a single branch with straight-line hot loads and a unified cold fallback; zero-map fast exit when absent.
func xaAirOptLFuseDiamondsCore(blocks any, blkidx any, hasHnd any, hasHcase any) any {
	nb := alLen(blocks)
	if (alTruthy(hasHnd) ||
		alTruthy(hasHcase) ||
		(nb < 7) ||
		(!(alTruthy(xaAirOptLFdHasCandP(blocks, 0, nb, blkidx))))) {
		return alCons(blocks, nil)
	} else {
		an := xaAirOptLFdAnalyze1(blocks, 0, nb, blkidx, map[any]any{}, map[any]any{})
		ic := alHead(an)
		eqM := alTail(an)
		wr := xaAirOptLFdCollectWant(blocks, 0, nb, blkidx, ic, eqM, map[any]any{}, nil)
		want := alHead(wr)
		if (alTail(wr) == nil) {
			return alCons(blocks, nil)
		} else {
			um := func() any { if (alLen(want) == 0) { return map[any]any{} }; return xaAirOptLFdCountWant(blocks, 0, nb, want, map[any]any{}) }()
			lr := xaAirOptLFdLoop(blocks, 0, nb, blkidx, ic, um, eqM, map[any]any{}, map[any]any{}, nil)
			if (alTail(lr) == nil) {
				return alCons(blocks, nil)
			} else {
				return alCons(xaAirOptLFdRebuild(blocks, 0, nb, alHead(lr), nil), true)
			}
		}
	}
}

// Kind-Contradicted Guard Folding
// Defining instruction of SSA value `vname` from its valtbl block/index, or nil for params and unknown names.
func xaAirOptLKgfDef(vname any, valtbl any, blocks any) any {
	ve := xaAirVValEntry(vname, valtbl)
	if (ve == nil) {
		return nil
	} else {
		db := nth(3, ve)
		di := nth(4, ve)
		if (numberp(db) && numberp(di) && (db >= 0) && (di >= 0) && (db < alLen(blocks))) {
			insts := xaAirBlkInsts(alVecRef(blocks, db))
			if (di < xaAirVNinsts(insts)) {
				return xaAirVInstAt(insts, di)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Mnemonic string of an instruction whose op may be a string or a symbol ("" for nil).
func xaAirOptLKgfOp(ins any) any {
	if (ins == nil) {
		return ""
	} else {
		op := xaAirInstOp(ins)
		if stringp(op) {
			return op
		} else {
			return alStr(op)
		}
	}
}

// `(var-name . imm)` for a two-operand list holding one SSA var and one `imm-i` in either order, else nil.
func xaAirOptLKgfVarImm(args any) any {
	if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		a := alHead(args)
		b := nth(1, args)
		if (alEq(xaAirVOpTag(a), alSym("var")) && alEq(xaAirVOpTag(b), alSym("imm-i"))) {
			return alCons(xaAirVOpArg1(a), xaAirVOpArg1(b))
		} else if (alEq(xaAirVOpTag(b), alSym("var")) && alEq(xaAirVOpTag(a), alSym("imm-i"))) {
			return alCons(xaAirVOpArg1(b), xaAirVOpArg1(a))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Base SSA name of a raw tag-5 header read `(l.load (type i64) x (i -5))`, or nil for any other load.
func xaAirOptLKgfHdrBase(args any) any {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		(alTail(alTail(alTail(args))) == nil) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(args))), "i64") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(nth(2, args)), -5)) {
		return xaAirVOpArg1(nth(1, args))
	} else {
		return nil
	}
}

// True when integer `x` is one of the subtag codes in `xs`.
func xaAirOptLKgfMemq(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaAirOptLKgfMemq(x, alTail(xs))
	}
}

// True when every value admitted by kind spec `spec` (xa-air-h2l-kind-spec, the representation test `h.is`/`h.check`
// lower to) fails a guard comparing the masked low tag (`mask` 7) or header subtag (`mask` 248) with `want`. A family
// kind admits each of its members: "vec" and "struct" cover subtags 104, 120 and 152 (raw structs pass `vec` checks
// and keep their raw subtag through `vec-set`), so a raw-struct predicate on a `vec` value never folds.
func xaAirOptLKgfContraP(spec any, mask any, want any) any {
	if (!pairp(spec)) {
		return nil
	} else if alEqual(mask, 7) {
		if alEq(alHead(spec), alSym("tag")) {
			return (!(alEqual(alTail(spec), want)))
		} else if alEq(alHead(spec), alSym("subtags")) {
			return (!(alEqual(want, 5)))
		} else if alEq(alHead(spec), alSym("word")) {
			return (!(alEqual((alTail(spec) & 7), want)))
		} else {
			return nil
		}
	} else {
		return (alEq(alHead(spec), alSym("subtags")) && (!(alTruthy(xaAirOptLKgfMemq(want, alTail(spec))))))
	}
}

// Static value of branch condition `cname` when it is an H-to-L fast-path guard that the tested value's `kind`
// fact (the verifier's h.refine chain lookup) contradicts: `(l.eq (l.and (l.val.bits x) 7) tag)` or
// `(l.eq (l.and (l.load i64 x -5) 248) subtag)` gives 'false (`l.ne` gives 'true); nil otherwise.
func xaAirOptLKgfCond(cname any, valtbl any, blocks any) any {
	ci := xaAirOptLKgfDef(cname, valtbl, blocks)
	cop := xaAirOptLKgfOp(ci)
	isEq := alEqual(cop, "l.eq")
	if (!(alTruthy(isEq) || alEqual(cop, "l.ne"))) {
		return nil
	} else {
		vk := xaAirOptLKgfVarImm(xaAirInstArgs(ci))
		if (vk == nil) {
			return nil
		} else {
			mi := xaAirOptLKgfDef(alHead(vk), valtbl, blocks)
			mk := func() any { if alEqual(xaAirOptLKgfOp(mi), "l.and") { return xaAirOptLKgfVarImm(xaAirInstArgs(mi)) }; return nil }()
			mask := func() any { if (mk == nil) { return nil }; return alTail(mk) }()
			si := func() any { if (alEqual(mask, 7) || alEqual(mask, 248)) { return xaAirOptLKgfDef(alHead(mk), valtbl, blocks) }; return nil }()
			sop := xaAirOptLKgfOp(si)
			sargs := func() any { if (si == nil) { return nil }; return xaAirInstArgs(si) }()
			x := func() any {
				if (alEqual(mask, 7) &&
					alEqual(sop, "l.val.bits") &&
					pairp(sargs) &&
					(alTail(sargs) == nil) &&
					alEq(xaAirVOpTag(alHead(sargs)), alSym("var"))) {
					return xaAirVOpArg1(alHead(sargs))
				} else if (alEqual(mask, 248) && alEqual(sop, "l.load")) {
					return xaAirOptLKgfHdrBase(sargs)
				} else {
					return nil
				}
			}()
			kf := func() any { if (x == nil) { return nil }; return xaAirVChainGetFactLoop(x, "kind", valtbl, blocks, map[any]any{}, 0) }()
			spec := func() any { if ((kf == nil) || (!stringp(alTail(kf)))) { return nil }; return xaAirH2lKindSpec(alTail(kf)) }()
			contra := xaAirOptLKgfContraP(spec, mask, alTail(vk))
			if (!alTruthy(contra)) {
				return nil
			} else if alTruthy(isEq) {
				return alSym("false")
			} else {
				return alSym("true")
			}
		}
	}
}

// Collects `(block-index . folded-term)` for every `br` on a kind-contradicted guard (nil when none folds).
func xaAirOptLKgfScan(blocks any, b any, nb any, valtbl any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		args := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) { return xaAirTermArgs(term) }; return nil }()
		cOp := func() any { if pairp(args) { return alHead(args) }; return nil }()
		cv := func() any { if alEq(xaAirVOpTag(cOp), alSym("var")) { return xaAirOptLKgfCond(xaAirVOpArg1(cOp), valtbl, blocks) }; return nil }()
		return xaAirOptLKgfScan(
			blocks,
			alWrap((b + 1)),
			nb,
			valtbl,
			func() any { if (cv == nil) { return acc }; return alCons(alCons(b, xaAirOptCfoldTerm(term, alPut(map[any]any{}, xaAirVOpArg1(cOp), cv))), acc) }(),
		)
	}
}

// Copies the block vector, replacing the terminator of each block listed in `fm` (a block-index -> term map).
func xaAirOptLKgfRebuild(blocks any, b any, nb any, fm any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		nt := alGet(fm, b)
		return xaAirOptLKgfRebuild(
			blocks,
			alWrap((b + 1)),
			nb,
			fm,
			alCons(func() any {
				if (nt == nil) {
					return blk
				} else {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirBlkInsts(blk),
						nt,
						xaAirBlkAttrs(blk),
					)
				}
			}(), acc),
		)
	}
}

// Converts a `(block-index . term)` list into a block-index -> term map.
func xaAirOptLKgfPairsMap(fl any, m any) any {
	if (fl == nil) {
		return m
	} else {
		return xaAirOptLKgfPairsMap(alTail(fl), alPut(m, alHead(alHead(fl)), alTail(alHead(fl))))
	}
}

// Folds fast-path guards whose tested tag or header subtag contradicts the operand's kind fact into jumps to the
// generic path, so statically dead inline fast paths (fixed-offset loads past the known kind's bounds, e.g. `at`
// on a map or a symbol-key `get` with an f64 key) are pruned before the AIR verifier sees them. Only contradicted
// guards fold, never a passing one, so every surviving path keeps its dynamic checks. A folding function is cleaned
// (xa-air-opt-l-cfg-dce) at once, so a guard block left with only its dead test empties into a pass-through the main
// pipeline threads away; a surviving empty block would reach the backend as an orphan label after its branch
// threading, which the ACR post-RA CFG check must treat as a possible landing-pad root.
func xaAirOptLKindGuardFold(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if (nb <= 1) {
		return fn
	} else {
		fl := xaAirOptLKgfScan(blocks, 0, nb, xaAirFnValtbl(fn), nil)
		if (fl == nil) {
			return fn
		} else {
			return xaAirOptLCfgDce(
				xaAirOptRebuildFn(
					fn,
					xaAirOptLKgfRebuild(blocks, 0, nb, xaAirOptLKgfPairsMap(fl, map[any]any{}), nil),
				),
			)
		}
	}
}

// Public AIR-L Entry Points
// Main AIR-L pipeline: kind-contradicted guard folding, strength reduction, jump threading, sandbox/pos constant
// folding, CFG/param simplification, availability GVN, consecutive same-condition diamond fusion, post-GVN CFG
// merge when edges changed, pruning, DCE, and alloc coalescing, then on `-O2` (`loop-opt`) functions cold-path f64
// box sinking (xa-air-opt-licm-sink-fn), branchless f64 min/max fusion (xa-air-opt-l-fminmax-fn), natural-loop
// invariant code motion (xa-air-opt-licm-fn), on `loop-opt` functions the counted-loop pass (xa-air-opt-loop-fn) and
// straight-line bounds-check window coalescing (xa-air-opt-bw-fn), writable-flag threading between chained in-place
// FBIP updates (xa-air-opt-pwf-fn) and back-edge identity trampoline collapse (xa-air-opt-lv-id-tramp-fn, final CFG);
// W13-C first drops stale peer facts (xa-air-wproof-peer-drop) and last revalidates (or demotes) `wproof` sites.
func xaAirOptLFnPre(fn0 any) any {
	wasmP := xaAirVHasAttrP(xaAirFnAttrs(fn0), "tgt-wasm")
	f0 := xaAirOptLAlgFoldFn(xaAirOptLIfconvFn(xaAirOptLFminmaxFn(xaAirOptLStrBypassFn(xaAirOptLUnswitchFn(xaAirOptLicmSinkFn(xaAirOptLBswapFn(xaAirOptLFnCore(xaAirWproofPeerDrop(fn0)))))))))
	f1 := xaAirOptLicmFn(xaAirOptLicmVsumFn(f0))
	caps1 := xaAirFnCaps(f1)
	f2 := func() any {
		if ((!(alEq(f1, f0))) &&
			numberp(caps1) &&
			(!((caps1 & 512) == 0)) &&
			(!(alLen(xaAirFnBlocks(f1)) == alLen(xaAirFnBlocks(f0))))) {
			return xaAirOptLFnCore(f1)
		} else {
			return f1
		}
	}()
	f3 := func() any { if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(f2), "opt-size")) { return xaAirOptLO2Pre(f2) }; return xaAirOptBwFn(xaAirOptLoopFn(xaAirOptLO2Pre(xaAirOptLUnrollScanFn(f2)))) }()
	return xaAirOptLO2PostPre(func() any { if alTruthy(wasmP) { return f3 }; return xaAirOptLCseImm64Fn(xaAirOptLHoistImm64Fn(f3)) }())
}

func xaAirOptLFn(fn0 any) any {
	return xaAirOptLFnPost(xaAirOptLFnPre(fn0))
}

// The AIR-L cleanup pipeline of xa-air-opt-l-fn without loop-invariant code motion; exact f64 constant folding and
// strength reduction (xa-air-opt-kb-f64-fn) and the known-bits pass (xa-air-opt-kb-fn) run first, so strength
// reduction folds the branches they decide.
func xaAirOptLFnCore(fn0 any) any {
	fn := xaWordLCseAddcFn(xaAirOptLDomPropFn(xaAirOptKdFn(xaAirOptKbFn(xaAirOptKbF64Fn(xaAirOptLKindGuardFold(xaDwsAirlUnboxLocals(fn0)))))))
	blocks0 := xaAirFnBlocks(fn)
	valtbl0 := xaAirFnValtbl(fn)
	blkidx0 := xaAirFnBlkidx(fn)
	nb := alLen(blocks0)
	hasHnd := func() any { if (nb <= 1) { return nil }; return xaAirOptHasHandlerP(blocks0, 0, nb) }()
	sr := xaAirOptLSrWithRpoOpt(blocks0, valtbl0, blkidx0, hasHnd)
	srBlks := nth(0, sr)
	srChg := nth(1, sr)
	srRr := nth(2, sr)
	hasHcase := nth(3, sr)
	tr := func() any { if (nb <= 1) { return alCons(srBlks, nil) }; return xaAirOptLJumpThreadCoreOpt(srBlks, hasHcase) }()
	rr0 := func() any { if (alTruthy(alTail(tr)) || alTruthy(hasHcase)) { return nil }; return srRr }()
	sp := func() any { if (nb <= 1) { return alCons(alHead(tr), nil) }; return xaAirOptLSbPosCore(alHead(tr), blkidx0, rr0, hasHnd, hasHcase) }()
	spBlks := alHead(sp)
	spNb := alLen(spBlks)
	spGrown := (!(spNb == nb))
	blkidx1 := func() any { if alTruthy(spGrown) { return xaAirOptLBuildBlkidx(spBlks, 0, spNb, map[any]any{}) }; return blkidx0 }()
	valtbl1 := func() any {
		if alTruthy(spGrown) {
			vr1 := xaAirOptRebuildVtLoop(spBlks, 0, spNb, map[any]any{}, nil, 0)
			if (vr1 == nil) {
				return valtbl0
			} else {
				return nth(0, vr1)
			}
		} else {
			return valtbl0
		}
	}()
	sp2 := func() any { if alTruthy(alTail(sp)) { return xaAirOptLSbPosCore(spBlks, blkidx1, nil, hasHnd, hasHcase) }; return alCons(spBlks, nil) }()
	spBlks2a := alHead(sp2)
	sp2aNb := alLen(spBlks2a)
	sp2Grown := (!(sp2aNb == spNb))
	blkidx2a := func() any { if alTruthy(sp2Grown) { return xaAirOptLBuildBlkidx(spBlks2a, 0, sp2aNb, map[any]any{}) }; return blkidx1 }()
	sp3 := func() any { if alTruthy(sp2Grown) { return xaAirOptLSbPosCore(spBlks2a, blkidx2a, nil, hasHnd, hasHcase) }; return alCons(spBlks2a, nil) }()
	spBlks2 := alHead(sp3)
	sp2Nb := alLen(spBlks2)
	sp3Grown := (!(sp2Nb == sp2aNb))
	blkidx2 := func() any { if alTruthy(sp3Grown) { return xaAirOptLBuildBlkidx(spBlks2, 0, sp2Nb, map[any]any{}) }; return blkidx2a }()
	valtbl2 := func() any {
		if (alTruthy(sp2Grown) || alTruthy(sp3Grown)) {
			vr2 := xaAirOptRebuildVtLoop(spBlks2, 0, sp2Nb, map[any]any{}, nil, 0)
			if (vr2 == nil) {
				return valtbl1
			} else {
				return nth(0, vr2)
			}
		} else {
			return valtbl1
		}
	}()
	tr0 := func() any { if (alTruthy(alTail(sp)) || alTruthy(alTail(sp2)) || alTruthy(alTail(sp3))) { return xaAirOptLJumpThreadCoreOpt(spBlks2, hasHcase) }; return alCons(spBlks2, nil) }()
	rr1 := func() any { if (alTruthy(alTail(sp)) || alTruthy(alTail(sp2)) || alTruthy(alTail(sp3))) { return nil }; return rr0 }()
	sc0 := func() any {
		if (sp2Nb <= 1) {
			return []any{
				alHead(tr0),
				blkidx2,
				nil,
				func() any { if (sp2Nb == 1) { return alCons([]any{0}, alPut(map[any]any{}, 0, 0)) }; return nil }(),
			}
		} else {
			return xaAirOptLSimpCfgCore(
				alHead(tr0),
				blocks0,
				blkidx2,
				valtbl2,
				rr1,
				alOr(hasHnd, func() any { return hasHcase }),
				hasHcase,
			)
		}
	}()
	o2P := xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt")
	sc := func() any { if (alTruthy(o2P) && alTruthy(nth(2, sc0)) && (alLen(nth(0, sc0)) > 1)) { return xaAirOptLScSrCascade(nth(0, sc0), nth(1, sc0), valtbl2, nth(3, sc0), hasHnd, hasHcase, true, 6) }; return sc0 }()
	scBlks := nth(0, sc)
	scBlkidx := nth(1, sc)
	scChg := nth(2, sc)
	scRr := nth(3, sc)
	valtbl3 := func() any {
		if alEq(sc, sc0) {
			return valtbl2
		} else {
			vr3 := xaAirOptRebuildVtLoop(scBlks, 0, alLen(scBlks), map[any]any{}, nil, 0)
			if (vr3 == nil) {
				return valtbl2
			} else {
				return nth(0, vr3)
			}
		}
	}()
	gv := xaAirOptGvnJtV(scBlks, scBlkidx, scRr, nil, valtbl3, hasHnd, hasHcase, o2P)
	tr1 := func() any { if alTruthy(nth(2, gv)) { return xaAirOptLJumpThreadCoreOpt(alHead(gv), hasHcase) }; return alCons(alHead(gv), nil) }()
	fd := xaAirOptLFuseDiamondsCore(alHead(tr1), scBlkidx, hasHnd, hasHcase)
	pr := xaAirOptPruneUnreachableWithRpo(
		alHead(fd),
		scBlkidx,
		func() any { if (alTruthy(alTail(tr1)) || alTruthy(alTail(fd))) { return nil }; return nth(3, gv) }(),
	)
	dr0 := xaAirOptDceAfterPrune(pr, alOr(hasHnd, func() any { return hasHcase }))
	tr2 := func() any {
		if (alTruthy(alTail(dr0)) &&
			(alTruthy(alTail(tr)) || alTruthy(alTail(tr0)) || alTruthy(alTail(tr1)))) {
			return xaAirOptLJumpThreadCoreOpt(alHead(dr0), hasHcase)
		} else {
			return alCons(alHead(dr0), nil)
		}
	}()
	pr2 := func() any { if alTruthy(alTail(tr2)) { return xaAirOptPruneUnreachableWithRpo(alHead(tr2), nth(1, pr), nil) }; return []any{alHead(dr0), nth(1, pr), nil} }()
	dr := alCons(nth(0, pr2), alOr(alTail(dr0), func() any { return alOr(alTail(tr2), func() any { return nth(2, pr2) }) }))
	pc := func() any {
		if (alTruthy(o2P) &&
			alTruthy(nth(2, gv)) &&
			alTruthy(alTail(dr)) &&
			alTruthy(xaAirOptLCanCascadeP(alHead(dr), 1, alLen(alHead(dr))))) {
			return xaAirOptLPostDceCascade(alHead(dr), nth(1, pr2), nil, hasHnd, hasHcase, 2)
		} else {
			return []any{alHead(dr), nth(1, pr2), nil}
		}
	}()
	cr := xaAirOptLCoalesceBlks(nth(0, pc), 0, alLen(nth(0, pc)), nil, nil)
	if (alTruthy(srChg) ||
		alTruthy(alTail(tr)) ||
		alTruthy(alTail(sp)) ||
		alTruthy(alTail(tr0)) ||
		alTruthy(scChg) ||
		alTruthy(nth(1, gv)) ||
		alTruthy(alTail(tr1)) ||
		alTruthy(alTail(fd)) ||
		alTruthy(nth(2, pr)) ||
		alTruthy(alTail(dr)) ||
		alTruthy(nth(2, pc))) {
		nfn := xaAirOptRebuildFnBi(fn, alHead(cr), nth(1, pc))
		if (alTruthy(o2P) && (alTruthy(srChg) || alTruthy(nth(2, gv)) || alTruthy(nth(2, pc)))) {
			dfn := xaAirOptLDomPropFn(nfn)
			if alEq(dfn, nfn) {
				return nfn
			} else {
				return xaAirOptLCfgDce(dfn)
			}
		} else {
			return nfn
		}
	} else if alTruthy(alTail(cr)) {
		return xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			alHead(cr),
			valtbl0,
			xaAirFnValord(fn),
			blkidx0,
			xaAirFnAttrs(fn),
		)
	} else {
		return fn
	}
}

// Applies the per-function AIR-L optimization pipeline across a module's function list.
func xaAirOptLFnsLoop(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLFnsLoop(alTail(fns), alCons(xaAirOptLFn(alHead(fns)), acc))
	}
}

// Public AIR-L module optimizer entry point: optimizes all functions and recomputes effect fixpoints.
func xaAirOptLMod(lmod any) any {
	if (!(pairp(lmod) && alEq(alHead(lmod), alSym("air-mod")))) {
		return xaAirErr("xa-air-opt-l-mod: expected air-mod record")
	} else {
		fns0 := xaAirOptKdModPass(xaAirModFuncs(lmod), xaAirModData(lmod))
		fns0b := xaAirPtwModPassSafe(xaAirOptLFnsPreLoop(fns0, nil), xaAirModData(lmod))
		fns1 := xaAirPtwPostFnsData(fns0b, xaAirModData(lmod))
		privP := xaAirVHasAttrP(xaAirModAttrs(lmod), "privileged")
		fns := xaAirLFixEffectsOpts(fns1, privP)
		return xaAirOk(xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), fns, xaAirModAttrs(lmod)))
	}
}

// Computes constant byte offset `k * sc + disp` when `idx` is a constant i64 and result fits signed 32-bit.
// local
func xaAirOptLIdxConstDisp(idxOp any, scOp any, dispOp any, ci64M any) any {
	kc := xaAirOptLOpConstI64(idxOp, ci64M)
	if ((kc == nil) || (!(alEq(xaAirVOpTag(scOp), alSym("imm-i"))))) {
		return nil
	} else {
		k := alTail(kc)
		sc := xaAirVOpArg1(scOp)
		d := func() any {
			if (dispOp == nil) {
				return 0
			} else if alEq(xaAirVOpTag(dispOp), alSym("imm-i")) {
				return xaAirVOpArg1(dispOp)
			} else {
				return nil
			}
		}()
		if ((d == nil) ||
			(!numberp(k)) ||
			(!numberp(sc)) ||
			(!numberp(d)) ||
			((d > 0) && (k < 0)) ||
			(k < -2147483648) ||
			(k > 2147483647) ||
			(sc < 1) ||
			(sc > 8)) {
			return nil
		} else {
			comb := ((k * sc) + d)
			if ((comb >= -2147483648) && (comb <= 2147483647)) {
				return alCons(true, comb)
			} else {
				return nil
			}
		}
	}
}

// Folds `(l.loadx (type T) base (i k) (i sc) [(i d)])` to `(l.load (type T) base (i k*sc+d))`.
func xaAirOptLFoldLoadxInst(dsts any, args any, facts any, isrc any, attrs any, ci64M any) any {
	n := xaListLen(args)
	if ((n < 4) || (n > 5) || (!(alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type"))))) {
		return nil
	} else {
		c := xaAirOptLIdxConstDisp(
			nth(2, args),
			nth(3, args),
			func() any { if (n == 5) { return nth(4, args) }; return nil }(),
			ci64M,
		)
		if (c == nil) {
			return nil
		} else {
			return xaAirMkInst(
				dsts,
				"l.load",
				[]any{nth(0, args), nth(1, args), []any{alSym("imm-i"), alTail(c)}},
				facts,
				isrc,
				attrs,
			)
		}
	}
}

// Folds `(l.storex (type T) base (i k) (i sc) [(i d)] val)` to `(l.store (type T) base (i k*sc+d) val)`.
func xaAirOptLFoldStorexInst(args any, facts any, isrc any, attrs any, ci64M any) any {
	n := xaListLen(args)
	if ((n < 5) || (n > 6) || (!(alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type"))))) {
		return nil
	} else {
		c := xaAirOptLIdxConstDisp(
			nth(2, args),
			nth(3, args),
			func() any { if (n == 6) { return nth(4, args) }; return nil }(),
			ci64M,
		)
		valOp := func() any { if (n == 6) { return nth(5, args) }; return nth(4, args) }()
		if (c == nil) {
			return nil
		} else {
			return xaAirMkInst(
				nil,
				"l.store",
				[]any{nth(0, args), nth(1, args), []any{alSym("imm-i"), alTail(c)}, valOp},
				facts,
				isrc,
				attrs,
			)
		}
	}
}

// Handles void instructions in `xa-air-opt-l-sr-insts`: tracks f64 box stores, folds const-idx `l.storex` -> `l.store`.
func xaAirOptLSrVoidInst(insts any, i any, n any, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext any, tmpId any, acc any, chg any, iop any, iargs any, ifacts any, isrc any, iattrs any, ins any, subChg any, fit61M any, allocM any, fstoreM any) any {
	opstr := func() any { if stringp(iop) { return iop }; return alStr(iop) }()
	nalloc := func() any { if alEqual(opstr, "h.case") { return alPut(func() any { if (allocM == nil) { return map[any]any{} }; return allocM }(), "__hcase__", true) }; return allocM }()
	nfstore := func() any {
		if alEqual(opstr, "l.store") {
			return xaAirOptLUpdateFstore(iargs, valtbl, nalloc)
		} else if ((!(fstoreM == nil)) && alTruthy(xaAirOptLSrKillsMemP(ins))) {
			return nil
		} else {
			return fstoreM
		}
	}()
	next := func() any { if (alEq(nfstore, fstoreM) && alEq(nalloc, allocM)) { return ext }; return []any{fit61M, nalloc, nfstore} }()
	sxf0 := func() any { if alEqual(opstr, "l.storex") { return xaAirOptLFoldStorexInst(iargs, ifacts, isrc, iattrs, ci64M) }; return nil }()
	sxf := func() any { if ((sxf0 == nil) && alEqual(opstr, "l.storex")) { return xaWordLFoldStorexAdd(iargs, ifacts, isrc, iattrs, defM) }; return sxf0 }()
	ins1 := func() any { if (sxf == nil) { return ins }; return sxf }()
	schg1 := alOr(subChg, func() any { return (!(sxf == nil)) })
	return xaAirOptLSrInsts(
		insts,
		alWrap((i + 1)),
		n,
		valtbl,
		blocks,
		tag0M,
		ci64M,
		cb1M,
		notB1M,
		defM,
		subst,
		next,
		tmpId,
		xaAirOptLSrAcc(insts, i, ins1, acc, chg, schg1),
		alOr(chg, func() any { return schg1 }),
	)
}

// Returns the logical complement key for an AIR-L integer comparison predicate key (`l.eq:`..`l.ugt:`), else nil.
// local
func xaAirOptGvnNegLKey(key any) any {
	n := alLen(key)
	p5 := alSub(key, 0, 5)
	p6 := func() any { if (n >= 6) { return alSub(key, 0, 6) }; return "" }()
	if alEqual(p5, "l.eq:") {
		return alCat("l.ne:", alSub(key, 5, n))
	} else if alEqual(p5, "l.ne:") {
		return alCat("l.eq:", alSub(key, 5, n))
	} else if alEqual(p5, "l.lt:") {
		return alCat("l.ge:", alSub(key, 5, n))
	} else if alEqual(p5, "l.ge:") {
		return alCat("l.lt:", alSub(key, 5, n))
	} else if alEqual(p5, "l.le:") {
		return alCat("l.gt:", alSub(key, 5, n))
	} else if alEqual(p5, "l.gt:") {
		return alCat("l.le:", alSub(key, 5, n))
	} else if alEqual(p6, "l.ult:") {
		return alCat("l.uge:", alSub(key, 6, n))
	} else if alEqual(p6, "l.uge:") {
		return alCat("l.ult:", alSub(key, 6, n))
	} else if alEqual(p6, "l.ule:") {
		return alCat("l.ugt:", alSub(key, 6, n))
	} else if alEqual(p6, "l.ugt:") {
		return alCat("l.ule:", alSub(key, 6, n))
	} else {
		return nil
	}
}

