// [Alien pure view (go) | 4 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Verifies ret operand count and types against the function's return signature (honoring var-results).
func xaAirVCheckRetTypes(targs any, rets any, varResults any, idx any, fnName any, blkName any, src any, valtbl any, errs any) any {
	if ((targs == nil) && (alTruthy(varResults) || (rets == nil))) {
		return errs
	} else if ((targs == nil) || (rets == nil)) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			src,
			"Return operand count does not match function signature",
		)
	} else {
		aty := xaAirVOpType(alHead(targs), valtbl)
		rty := alHead(rets)
		e1 := func() any {
			if ((aty == nil) ||
				(rty == nil) ||
				(!alTruthy(xaAirTypeValidP(rty))) ||
				alTruthy(xaAirTypeEqP(aty, rty))) {
				if ((aty == nil) && (!(alEq(xaAirVOpTag(alHead(targs)), alSym("var"))))) {
					return xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						xaCat4("Invalid ret operand #", alStr(idx), " for expected type ", formatSexp(rty)),
					)
				} else {
					return errs
				}
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4(
						"Return type mismatch at #",
						alStr(idx),
						": expected ",
						xaCat3(formatSexp(rty), ", got ", formatSexp(aty)),
					),
				)
			}
		}()
		return xaAirVCheckRetTypes(
			alTail(targs),
			alTail(rets),
			varResults,
			alWrap((idx + 1)),
			fnName,
			blkName,
			src,
			valtbl,
			e1,
		)
	}
}

// Normalize a trap terminator kind operand exactly as every accepted spelling reads (`imm-kind`, `imm-sym`,
// `imm-str`, or a bare string/symbol), returning the kind string or nil.
func xaAirVTrapKindNorm(a0 any) any {
	tag := xaAirVOpTag(a0)
	if (alEq(tag, alSym("imm-kind")) || alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-str"))) {
		return alStr(xaAirVOpArg1(a0))
	} else if (stringp(a0) || symbolp(a0)) {
		return alStr(a0)
	} else {
		return nil
	}
}

// Verifies that a trap terminator supplies a recognized AIR runtime trap kind. The internal leaf-clone bailout kind
// `"leaf_bail"` (normalized over every accepted spelling) is accepted ONLY when `allow-leaf-bail-p` is `t` (the
// unprivileged leaf-clone entry `xa-air-v-verify-fn-opts2`), and then only with zero extra operands.
func xaAirVCheckTrapTerm(targs any, fnName any, blkName any, src any, allowLeafBailP any, errs any) any {
	if (targs == nil) {
		return xaAirVPushErr(errs, fnName, blkName, src, "trap terminator missing kind operand")
	} else {
		a0 := alHead(targs)
		k := xaAirVTrapKindNorm(a0)
		if (alEqual(k, "leaf_bail") && (!alTruthy(allowLeafBailP))) {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				"Trap kind leaf_bail is reserved for verified leaf clones",
			)
		} else if alEqual(k, "leaf_bail") {
			if (alTail(targs) == nil) {
				return errs
			} else {
				return xaAirVPushErr(errs, fnName, blkName, src, "Trap kind leaf_bail takes no extra operands")
			}
		} else if ((k == nil) || (xaAirTrapValidP(k) == nil)) {
			return xaAirVPushErr(errs, fnName, blkName, src, alCat("Invalid trap kind ", formatSexp(a0)))
		} else {
			return errs
		}
	}
}

// Verifies that a switch terminator has unique arm keys and ends with a default blk-ref.
func xaAirVCheckSwitchArms(rest any, seenKeys any, fnName any, blkName any, src any, errs any) any {
	if (rest == nil) {
		return xaAirVPushErr(errs, fnName, blkName, src, "switch missing default blk-ref")
	} else if (alTail(rest) == nil) {
		if alEq(xaAirVOpTag(alHead(rest)), alSym("blk-ref")) {
			return errs
		} else {
			return xaAirVPushErr(errs, fnName, blkName, src, "switch final arg must be default blk-ref")
		}
	} else {
		a := alHead(rest)
		if (!(alEq(xaAirVOpTag(a), alSym("sw-arm")))) {
			return xaAirVPushErr(errs, fnName, blkName, src, "switch arm must be sw-arm")
		} else {
			k := xaAirVOpArg1(a)
			if alTruthy(xaSbHasP(k, seenKeys)) {
				return xaAirVCheckSwitchArms(
					alTail(rest),
					seenKeys,
					fnName,
					blkName,
					src,
					xaAirVPushErr(errs, fnName, blkName, src, alCat("Duplicate switch arm key ", formatSexp(k))),
				)
			} else {
				return xaAirVCheckSwitchArms(alTail(rest), xaSbPut(k, true, seenKeys), fnName, blkName, src, errs)
			}
		}
	}
}

