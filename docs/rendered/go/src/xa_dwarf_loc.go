// [Alien pure view (go) | 119 fns, 0 structs | 0 effectful]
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

// Name of one parameter spec (a symbol, or `(name type ...)`), or nil for `&`-markers and destructuring patterns.
func xaDwlParamName(p any) any {
	if symbolp(p) {
		n := alStr(p)
		if ((alLen(n) == 0) || (alAt(n, 0) == 38)) {
			return nil
		} else {
			return n
		}
	} else if (pairp(p) && symbolp(alHead(p))) {
		return xaDwlParamName(alHead(p))
	} else {
		return nil
	}
}

// True when a type-table parameter type is an FP/SIMD type (passed in xmm/v0..v7 rather than GPRs; aliases are
// already resolved there; a refinement keeps the base type at its head).
func xaDwlF64TypeP(ty any) any {
	if stringp(ty) {
		return (alEqual(ty, "f64") ||
			alEqual(ty, "f32") ||
			alEqual(ty, "f64x2") ||
			alEqual(ty, "f32x4") ||
			alEqual(ty, "i64x2") ||
			alEqual(ty, "i32x4") ||
			alEqual(ty, "i16x8") ||
			alEqual(ty, "i8x16"))
	} else if symbolp(ty) {
		return xaDwlF64TypeP(alStr(ty))
	} else if pairp(ty) {
		return xaDwlF64TypeP(alHead(ty))
	} else {
		return nil
	}
}

// True when function `name` has an `f64` parameter according to the type table `ftypes` (name -> `(ptypes . rtype)`).
func xaDwlF64FnP(name any, ftypes any) any {
	hit := func() any { if (ftypes == nil) { return nil }; return xaSbGet(name, ftypes) }()
	return alAnd(
		pairp(hit),
		func() any {
			return alAnd(pairp(alTail(hit)), func() any { return xaDwlAnyF64P(alHead(alTail(hit))) })
		},
	)
}

// True when a parameter type list holds an `f64`.
func xaDwlAnyF64P(tys any) any {
	if (!pairp(tys)) {
		return nil
	} else if alTruthy(xaDwlF64TypeP(alHead(tys))) {
		return true
	} else {
		return xaDwlAnyF64P(alTail(tys))
	}
}

// Parameter names of the function table entry `rec`, or nil (none, or not describable).
func xaDwlParams(rec any) any {
	if (pairp(rec) && pairp(alTail(rec)) && pairp(alTail(alTail(rec)))) {
		return xaDwlParamsLoop(nth(2, rec), nil)
	} else {
		return nil
	}
}

// Collect the names of the parameter specs `ps`; nil as soon as one cannot be described.
func xaDwlParamsLoop(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (!pairp(ps)) {
		return nil
	} else {
		n := xaDwlParamName(alHead(ps))
		if (n == nil) {
			return nil
		} else {
			return xaDwlParamsLoop(alTail(ps), alCons(n, acc))
		}
	}
}

// Bitmask of bits `0..min(n,30)-1` for loop-invariant parameter tracking.
func xaDwlInvAllMask(n any) any {
	c := func() any { if (n < 30) { return n }; return 30 }()
	if (c <= 0) {
		return 0
	} else {
		return alWrap((alWrap(alShl(1, c)) - 1))
	}
}

// Index of parameter name `nm` in `pnames` starting at `k`, or -1 when absent.
func xaDwlParamIdx(nm any, pnames any, k any) any {
	if (pnames == nil) {
		return -1
	} else if alEqual(nm, alHead(pnames)) {
		return k
	} else {
		return xaDwlParamIdx(nm, alTail(pnames), alWrap((k + 1)))
	}
}

// Add one bound parameter/variable name from pattern `pat` into shadow map `sh`.
func xaDwlShAddPat(pat any, sh any) any {
	if symbolp(pat) {
		return alPut(sh, alStr(pat), true)
	} else if (pairp(pat) && symbolp(alHead(pat))) {
		return alPut(sh, alStr(alHead(pat)), true)
	} else {
		return sh
	}
}

// Add every bound name in parameter/variable list `ps` into shadow map `sh`.
func xaDwlShAddList(ps any, sh any) any {
	if (!pairp(ps)) {
		return sh
	} else {
		return xaDwlShAddList(alTail(ps), xaDwlShAddPat(alHead(ps), sh))
	}
}

// Push each expression in `es` paired with shadow map `sh` onto worklist `wl`.
func xaDwlInvPushExprs(es any, sh any, wl any) any {
	if (!pairp(es)) {
		return wl
	} else {
		return xaDwlInvPushExprs(alTail(es), sh, alCons(alCons(alHead(es), sh), wl))
	}
}

// Push `let` binding init expressions under outer `sh` and collect bound names into `sh1`: `(wl . sh1)`.
func xaDwlInvPushLet(bnds any, sh any, wl any, sh1 any) any {
	if (!pairp(bnds)) {
		return alCons(wl, sh1)
	} else {
		b := alHead(bnds)
		if pairp(b) {
			return xaDwlInvPushLet(
				alTail(bnds),
				sh,
				xaDwlInvPushExprs(alTail(b), sh, wl),
				xaDwlShAddPat(alHead(b), sh1),
			)
		} else {
			return xaDwlInvPushLet(alTail(bnds), sh, wl, xaDwlShAddPat(b, sh1))
		}
	}
}

// Push `let*` binding init expressions sequentially under cumulative `sh`: `(wl . sh1)`.
func xaDwlInvPushLetstar(bnds any, sh any, wl any) any {
	if (!pairp(bnds)) {
		return alCons(wl, sh)
	} else {
		b := alHead(bnds)
		if pairp(b) {
			return xaDwlInvPushLetstar(
				alTail(bnds),
				xaDwlShAddPat(alHead(b), sh),
				xaDwlInvPushExprs(alTail(b), sh, wl),
			)
		} else {
			return xaDwlInvPushLetstar(alTail(bnds), xaDwlShAddPat(b, sh), wl)
		}
	}
}

// Push `case` clause bodies (skipping datum tags) under `sh` onto `wl`.
func xaDwlInvPushCase(cls any, sh any, wl any) any {
	if (!pairp(cls)) {
		return wl
	} else {
		c := alHead(cls)
		return xaDwlInvPushCase(
			alTail(cls),
			sh,
			func() any { if pairp(c) { return xaDwlInvPushExprs(alTail(c), sh, wl) }; return wl }(),
		)
	}
}

// Push `cond` clause expressions under `sh` onto `wl`.
func xaDwlInvPushCond(cls any, sh any, wl any) any {
	if (!pairp(cls)) {
		return wl
	} else {
		c := alHead(cls)
		return xaDwlInvPushCond(
			alTail(cls),
			sh,
			func() any { if pairp(c) { return xaDwlInvPushExprs(c, sh, wl) }; return wl }(),
		)
	}
}

// Clear bit `k` in `inv` for every self-call argument that is not the unshadowed parameter `p_k` (0 on arity mismatch).
func xaDwlInvCheckCall(args any, pnames any, k any, sh any, inv any) any {
	if ((args == nil) && (pnames == nil)) {
		return inv
	} else if ((!pairp(args)) || (!pairp(pnames))) {
		return 0
	} else {
		a := alHead(args)
		pn := alHead(pnames)
		same := (symbolp(a) && alEqual(alStr(a), pn) && (!(alHas(sh, pn))))
		inv1 := func() any { if (alTruthy(same) || (k >= 30)) { return inv }; return (inv & (xaDwlBit(k) ^ 1073741823)) }()
		return xaDwlInvCheckCall(alTail(args), alTail(pnames), alWrap((k + 1)), sh, inv1)
	}
}

// Iterative tail-recursive AST walk computing `(inv-mask . mut-mask)` for function `fname` with `pnames`.
// A parameter stays in `inv-mask` only if never `setq`'d and passed unchanged in every self-call; fails closed.
func xaDwlInvWalk(wl any, fname any, pnames any, inv any, mut any) any {
	if (wl == nil) {
		return alCons(inv, mut)
	} else {
		item := alHead(wl)
		expr := alHead(item)
		sh := alTail(item)
		rest := alTail(wl)
		if (!pairp(expr)) {
			return xaDwlInvWalk(rest, fname, pnames, inv, mut)
		} else if symbolp(alHead(expr)) {
			hn := stringDowncase(alStr(alHead(expr)))
			args := alTail(expr)
			if alEqual(hn, "quote") {
				return xaDwlInvWalk(rest, fname, pnames, inv, mut)
			} else if (alEqual(hn, "setq") || alEqual(hn, "__xa_setq")) {
				vs := func() any { if (pairp(args) && symbolp(alHead(args))) { return alStr(alHead(args)) }; return nil }()
				idx := func() any { if ((!(vs == nil)) && (!(alHas(sh, vs)))) { return xaDwlParamIdx(vs, pnames, 0) }; return -1 }()
				bit := func() any { if ((idx >= 0) && (idx < 30)) { return xaDwlBit(idx) }; return 0 }()
				inv1 := (inv & (bit ^ 1073741823))
				mut1 := (mut | bit)
				wl1 := func() any { if pairp(args) { return xaDwlInvPushExprs(alTail(args), sh, rest) }; return rest }()
				return xaDwlInvWalk(wl1, fname, pnames, inv1, mut1)
			} else if (alEqual(hn, "let") || alEqual(hn, "par-let")) {
				if pairp(args) {
					lr := xaDwlInvPushLet(alHead(args), sh, rest, sh)
					wl1 := xaDwlInvPushExprs(alTail(args), alTail(lr), alHead(lr))
					return xaDwlInvWalk(wl1, fname, pnames, inv, mut)
				} else {
					return xaDwlInvWalk(rest, fname, pnames, inv, mut)
				}
			} else if alEqual(hn, "let*") {
				if pairp(args) {
					lr := xaDwlInvPushLetstar(alHead(args), sh, rest)
					wl1 := xaDwlInvPushExprs(alTail(args), alTail(lr), alHead(lr))
					return xaDwlInvWalk(wl1, fname, pnames, inv, mut)
				} else {
					return xaDwlInvWalk(rest, fname, pnames, inv, mut)
				}
			} else if (alEqual(hn, "lambda") || alEqual(hn, "fn")) {
				if pairp(args) {
					wl1 := xaDwlInvPushExprs(alTail(args), xaDwlShAddList(alHead(args), sh), rest)
					return xaDwlInvWalk(wl1, fname, pnames, inv, mut)
				} else {
					return xaDwlInvWalk(rest, fname, pnames, inv, mut)
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind") || alEqual(hn, "multiple-value-bind")) {
				if (pairp(args) && pairp(alTail(args))) {
					wl1 := alCons(alCons(alHead(alTail(args)), sh), rest)
					wl2 := xaDwlInvPushExprs(alTail(alTail(args)), xaDwlShAddList(alHead(args), sh), wl1)
					return xaDwlInvWalk(wl2, fname, pnames, inv, mut)
				} else {
					return xaDwlInvWalk(rest, fname, pnames, inv, mut)
				}
			} else if alEqual(hn, "case") {
				if pairp(args) {
					return xaDwlInvWalk(
						xaDwlInvPushCase(alTail(args), sh, alCons(alCons(alHead(args), sh), rest)),
						fname,
						pnames,
						inv,
						mut,
					)
				} else {
					return xaDwlInvWalk(rest, fname, pnames, inv, mut)
				}
			} else if alEqual(hn, "cond") {
				return xaDwlInvWalk(xaDwlInvPushCond(args, sh, rest), fname, pnames, inv, mut)
			} else if (alEqual(hn, "funcall") || alEqual(hn, "apply")) {
				inv1 := func() any {
					if (pairp(args) &&
						symbolp(alHead(args)) &&
						alEqual(stringDowncase(alStr(alHead(args))), fname) &&
						(!(alHas(sh, alStr(alHead(args)))))) {
						return 0
					} else {
						return inv
					}
				}()
				return xaDwlInvWalk(xaDwlInvPushExprs(args, sh, rest), fname, pnames, inv1, mut)
			} else {
				inv1 := func() any { if (alEqual(hn, fname) && (!(alHas(sh, alStr(alHead(expr)))))) { return xaDwlInvCheckCall(args, pnames, 0, sh, inv) }; return inv }()
				return xaDwlInvWalk(xaDwlInvPushExprs(args, sh, rest), fname, pnames, inv1, mut)
			}
		} else {
			return xaDwlInvWalk(
				xaDwlInvPushExprs(alTail(expr), sh, alCons(alCons(alHead(expr), sh), rest)),
				fname,
				pnames,
				inv,
				mut,
			)
		}
	}
}

// Compute `(inv-mask . mut-mask)` for function `fname` from its `funs` record `rec` and `pnames`; fails closed `(0 . 0)`.
func xaDwlFnInv(fname any, rec any, pnames any) any {
	if (stringp(fname) &&
		pairp(rec) &&
		pairp(alTail(rec)) &&
		pairp(alTail(alTail(rec))) &&
		pairp(alTail(alTail(alTail(rec)))) &&
		(!(nth(3, rec) == nil))) {
		return xaDwlInvWalk(
			[]any{alCons(nth(3, rec), map[any]any{})},
			stringDowncase(fname),
			pnames,
			xaDwlInvAllMask(alLen(pnames)),
			0,
		)
	} else {
		return alCons(0, 0)
	}
}

// Mask of the x86-64 registers a call may change: rax, rcx, rdx, rsi, rdi and r8-r11 (rbx, r14 and r15 are
// preserved, r12, r13, rbp and rsp pinned).
func xaDwlCallMask() any {
	return 4039
}

// Mask of the AArch64 registers a call may change: x0..x18, x26, x27 and x30 (x19..x25, x28 and x29 survive calls).
func xaDwlCallMaskA64() any {
	return 1275592703
}

// Bit of hardware register `r`.
func xaDwlBit(r any) any {
	return alWrap(alShl(1, r))
}

// Bit of AArch64 GPR `r` (0 for xzr/sp = 31).
func xaDwlA64Bit(r any) any {
	if ((r < 0) || (r >= 31)) {
		return 0
	} else {
		return alWrap(alShl(1, r))
	}
}

// Write-mask effect for a single AArch64 destination GPR `r` (xzr/sp writes no tracked register).
func xaDwlA64W1(r any) any {
	return []any{1, xaDwlA64Bit(r)}
}

// ModRM reg field extended by REX.R.
func xaDwlReg(m any, rex any) any {
	return ((alShr(m, 3) & 7) | func() any { if ((rex & 4) == 0) { return 0 }; return 8 }())
}

// ModRM rm field extended by REX.B.
func xaDwlRm(m any, rex any) any {
	return ((m & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }())
}

// Register in the low three opcode bits, extended by REX.B.
func xaDwlOpreg(op any, rex any) any {
	return ((op & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }())
}

// Write effect on the rm operand: its register when the operand is a register (mod 3), nothing for memory.
func xaDwlRmWrite(m any, rex any) any {
	return []any{1, func() any { if (alShr(m, 6) == 3) { return xaDwlBit(xaDwlRm(m, rex)) }; return 0 }()}
}

// Effect of the instruction `[i, end)` of `s` (decoded length known).
func xaDwlEffect(s any, i any, end any) any {
	return xaDwlEffPfx(s, i, end)
}

// Skip legacy prefixes, then a REX byte, and classify the opcode.
func xaDwlEffPfx(s any, i any, end any) any {
	if (i >= end) {
		return []any{4}
	} else {
		b := alAt(s, i)
		if alTruthy(xaDwcLegacyPfxP(b)) {
			return xaDwlEffPfx(s, alWrap((i + 1)), end)
		} else if ((b >= 64) && (b <= 79)) {
			return xaDwlEffOp(s, alWrap((i + 1)), end, b)
		} else {
			return xaDwlEffOp(s, i, end, 0)
		}
	}
}

// ALU block `00`-`3F`: rows 0-6 write their destination, `cmp` (row 7) writes nothing.
func xaDwlEffAlu(op any, m any, rex any) any {
	lo := (op & 7)
	if (lo >= 6) {
		return []any{4}
	} else if ((op & 56) == 56) {
		return []any{1, 0}
	} else if (lo < 2) {
		return xaDwlRmWrite(m, rex)
	} else if (lo < 4) {
		return []any{1, xaDwlBit(xaDwlReg(m, rex))}
	} else {
		return []any{1, 1}
	}
}

// Groups `F6`/`F7` (test, not, neg, mul/imul/div/idiv) and `FE`/`FF` (inc, dec, call, jmp, push) by ModRM reg `g`.
func xaDwlEffGrp(op any, g any, m any, rex any) any {
	if (op < 254) {
		if (g < 2) {
			return []any{1, 0}
		} else if (g < 4) {
			return xaDwlRmWrite(m, rex)
		} else {
			return []any{1, 5}
		}
	} else if (g < 2) {
		return xaDwlRmWrite(m, rex)
	} else if (g < 4) {
		return []any{3}
	} else if (g < 6) {
		return []any{0}
	} else if (g == 6) {
		return []any{1, 0}
	} else {
		return []any{4}
	}
}

// One-byte opcodes `40`-`FF`.
func xaDwlEff1b(op any, m any, rex any) any {
	w := (!((rex & 8) == 0))
	mod3 := (alShr(m, 6) == 3)
	reg := xaDwlReg(m, rex)
	if ((op >= 80) && (op <= 87)) {
		return []any{1, 0}
	} else if ((op >= 88) && (op <= 95)) {
		return []any{1, xaDwlBit(xaDwlOpreg(op, rex))}
	} else if ((op == 104) || (op == 106) || (op == 132) || (op == 133) || (op == 168) || (op == 169)) {
		return []any{1, 0}
	} else if ((op == 105) || (op == 107) || (op == 138) || (op == 141)) {
		return []any{1, xaDwlBit(reg)}
	} else if ((op >= 112) && (op <= 127)) {
		return []any{1, 0}
	} else if ((op >= 128) && (op <= 131)) {
		if ((alShr(m, 3) & 7) == 7) {
			return []any{1, 0}
		} else {
			return xaDwlRmWrite(m, rex)
		}
	} else if ((op == 134) || (op == 135)) {
		return []any{
			1,
			(xaDwlBit(reg) | func() any { if alTruthy(mod3) { return xaDwlBit(xaDwlRm(m, rex)) }; return 0 }()),
		}
	} else if (op == 136) {
		return xaDwlRmWrite(m, rex)
	} else if (op == 137) {
		if (alTruthy(mod3) && alTruthy(w)) {
			return []any{2, xaDwlRm(m, rex), reg}
		} else {
			return xaDwlRmWrite(m, rex)
		}
	} else if (op == 139) {
		if (alTruthy(mod3) && alTruthy(w)) {
			return []any{2, reg, xaDwlRm(m, rex)}
		} else {
			return []any{1, xaDwlBit(reg)}
		}
	} else if ((op >= 144) && (op <= 151)) {
		r := xaDwlOpreg(op, rex)
		if (r == 0) {
			return []any{1, 0}
		} else {
			return []any{1, (1 | xaDwlBit(r))}
		}
	} else if (op == 152) {
		return []any{1, 1}
	} else if (op == 153) {
		return []any{1, 4}
	} else if ((op >= 176) && (op <= 191)) {
		return []any{1, xaDwlBit(xaDwlOpreg(op, rex))}
	} else if ((op == 192) || (op == 193) || ((op >= 208) && (op <= 211)) || (op == 198) || (op == 199)) {
		return xaDwlRmWrite(m, rex)
	} else if ((op == 194) || (op == 195) || (op == 204) || (op == 205) || (op == 233) || (op == 235)) {
		return []any{0}
	} else if (op == 201) {
		return []any{1, 48}
	} else if (op == 232) {
		return []any{3}
	} else if ((op == 246) || (op == 247) || (op == 254) || (op == 255)) {
		return xaDwlEffGrp(op, (alShr(m, 3) & 7), m, rex)
	} else {
		return []any{4}
	}
}

// Opcode at `i` (after prefixes and REX `rex`).
func xaDwlEffOp(s any, i any, end any, rex any) any {
	if (i >= end) {
		return []any{4}
	} else {
		op := alAt(s, i)
		m := func() any { if (alWrap((i + 1)) < end) { return alAt(s, alWrap((i + 1))) }; return 0 }()
		if (op == 15) {
			return xaDwlEff0f(s, alWrap((i + 1)), end, rex)
		} else if (op < 64) {
			return xaDwlEffAlu(op, m, rex)
		} else {
			return xaDwlEff1b(op, m, rex)
		}
	}
}

// Two-byte opcodes `0F xx`: the general-register forms used by the code generator and the SSE forms whose only
// destination is a vector register (or memory or flags).
func xaDwlEff0f(s any, i any, end any, rex any) any {
	if (i >= end) {
		return []any{4}
	} else {
		op := alAt(s, i)
		m := func() any { if (alWrap((i + 1)) < end) { return alAt(s, alWrap((i + 1))) }; return 0 }()
		reg := xaDwlReg(m, rex)
		if (op == 5) {
			return []any{1, 2051}
		} else if (op == 11) {
			return []any{0}
		} else if ((op == 31) || (op == 163) || ((op >= 128) && (op <= 143))) {
			return []any{1, 0}
		} else if (op == 49) {
			return []any{1, 5}
		} else if (op == 162) {
			return []any{1, 15}
		} else if (((op >= 64) && (op <= 79)) ||
			(op == 175) ||
			(op == 182) ||
			(op == 183) ||
			(op == 190) ||
			(op == 191) ||
			(op == 188) ||
			(op == 189) ||
			(op == 184) ||
			(op == 44) ||
			(op == 45) ||
			(op == 80) ||
			(op == 197) ||
			(op == 215)) {
			return []any{1, xaDwlBit(reg)}
		} else if (((op >= 144) && (op <= 159)) ||
			(op == 171) ||
			(op == 179) ||
			(op == 187) ||
			(op == 164) ||
			(op == 165) ||
			(op == 172) ||
			(op == 173) ||
			(op == 126)) {
			return xaDwlRmWrite(m, rex)
		} else if (op == 186) {
			if ((alShr(m, 3) & 7) == 4) {
				return []any{1, 0}
			} else {
				return xaDwlRmWrite(m, rex)
			}
		} else if ((op >= 200) && (op <= 207)) {
			return []any{1, xaDwlBit(xaDwlOpreg(op, rex))}
		} else if ((op == 16) ||
			(op == 17) ||
			(op == 40) ||
			(op == 41) ||
			(op == 46) ||
			(op == 47) ||
			((op >= 81) && (op <= 95)) ||
			(op == 110) ||
			(op == 194) ||
			(op == 198) ||
			(op == 214) ||
			(op == 127) ||
			(op == 111)) {
			return []any{1, 0}
		} else {
			return []any{4}
		}
	}
}

// AArch64 branch, exception and system register effects.
func xaDwlEffA64Br(w any) any {
	if ((w & 4227858432) == 335544320) {
		return []any{0}
	} else if ((w & 4227858432) == 2483027968) {
		return []any{3}
	} else if (((w & 4278190096) == 1409286144) ||
		((w & 2113929216) == 872415232) ||
		((w & 2113929216) == 905969664)) {
		return []any{1, 0}
	} else if ((w & 4294966303) == 3592355840) {
		return []any{0}
	} else if ((w & 4294966303) == 3594452992) {
		return []any{3}
	} else if ((w & 4294966303) == 3596550144) {
		return []any{0}
	} else if (((w & 4292870175) == 3558866944) || (alShr(w, 16) == 0)) {
		return []any{0}
	} else if ((((w & 4294967071) == 3573751839) && (w <= 3573751999)) ||
		((w & 4294967103) == 3573752863) ||
		(w == 3573752479) ||
		((w & 4294963231) == 3573755935)) {
		return []any{1, 0}
	} else if ((w & 4293918720) == 3576692736) {
		return xaDwlA64W1((w & 31))
	} else {
		return []any{4}
	}
}

// AArch64 data-processing immediate register effects.
func xaDwlEffA64Imm(w any) any {
	rd := (w & 31)
	rn := (alShr(w, 5) & 31)
	if (((w & 4294966272) == 2432696320) && (rd < 31) && (rn < 31)) {
		return []any{2, rd, rn}
	} else if (((w & 520093696) == 268435456) ||
		((w & 520093696) == 285212672) ||
		((w & 528482304) == 301989888) ||
		((w & 528482304) == 310378496) ||
		((w & 528482304) == 318767104) ||
		((w & 528482304) == 327155712)) {
		return xaDwlA64W1(rd)
	} else {
		return []any{4}
	}
}

// AArch64 data-processing register effects (GPR instructions).
func xaDwlEffA64Reg(w any) any {
	rd := (w & 31)
	rm := (alShr(w, 16) & 31)
	if ((w & 4292935648) == 2852127712) {
		if ((rd < 31) && (rm < 31)) {
			return []any{2, rd, rm}
		} else {
			return xaDwlA64W1(rd)
		}
	} else if ((w & 534773760) == 440401920) {
		return []any{1, 0}
	} else {
		return xaDwlA64W1(rd)
	}
}

// AArch64 load/store register effects (pairs, single-reg unscaled/scaled/reg-offset, literals).
func xaDwlEffA64Ldst(w any) any {
	rt := (w & 31)
	rn := (alShr(w, 5) & 31)
	rt2 := (alShr(w, 10) & 31)
	v := (!((w & 67108864) == 0))
	if ((w & 973078528) == 671088640) {
		load := (!((w & 4194304) == 0))
		idx := (alShr(w, 23) & 3)
		wb := ((idx == 1) || (idx == 3))
		m0 := func() any { if (alTruthy(load) && (!alTruthy(v))) { return (xaDwlA64Bit(rt) | xaDwlA64Bit(rt2)) }; return 0 }()
		return []any{1, func() any { if alTruthy(wb) { return (m0 | xaDwlA64Bit(rn)) }; return m0 }()}
	} else if (((w & 991952896) == 941621248) && (!((w & 3072) == 2048))) {
		return []any{4}
	} else if (((w & 989855744) == 939524096) || ((w & 989855744) == 956301312)) {
		opc := (alShr(w, 22) & 3)
		wb := ((w & 18875392) == 1024)
		m0 := func() any { if ((!alTruthy(v)) && (!(opc == 0))) { return xaDwlA64Bit(rt) }; return 0 }()
		return []any{1, func() any { if alTruthy(wb) { return (m0 | xaDwlA64Bit(rn)) }; return m0 }()}
	} else if ((w & 989855744) == 402653184) {
		if alTruthy(v) {
			return []any{1, 0}
		} else {
			return xaDwlA64W1(rt)
		}
	} else {
		return []any{4}
	}
}

// AArch64 scalar FP and Advanced SIMD register effects (vector-only ops write no GPR; FP/SIMD-to-GPR writes Rd).
func xaDwlEffA64Fp(w any) any {
	if (((w & 1595935744) == 505415680) ||
		((w & 1595964416) == 505430016) ||
		((w & 1593835520) == 520093696) ||
		((w & 1595935744) == 505416704) ||
		((w & 1595939840) == 505417728) ||
		((w & 1595948032) == 505421824)) {
		return []any{1, 0}
	} else if ((w & 520093696) == 234881024) {
		if (((w & 3219192832) == 234892288) || ((w & 3219192832) == 234896384)) {
			return xaDwlA64W1((w & 31))
		} else {
			return []any{1, 0}
		}
	} else {
		return xaDwlA64W1((w & 31))
	}
}

// General-register effect of one 32-bit AArch64 instruction word `w`.
func xaDwlEffectA64(w any) any {
	op0 := (alShr(w, 25) & 15)
	if ((op0 & 14) == 10) {
		return xaDwlEffA64Br(w)
	} else if ((op0 & 14) == 8) {
		return xaDwlEffA64Imm(w)
	} else if ((op0 & 5) == 4) {
		return xaDwlEffA64Ldst(w)
	} else if ((op0 & 7) == 5) {
		return xaDwlEffA64Reg(w)
	} else if ((op0 & 7) == 7) {
		return xaDwlEffA64Fp(w)
	} else {
		if (alShr(w, 16) == 0) {
			return []any{0}
		} else {
			return []any{4}
		}
	}
}

// Decode every instruction in `[i, end)` of `s` into `(ok . ascending-rel-pk-list)`.
func xaDwlDecodeAll(s any, i any, end any, base any, acc any, a64 any) any {
	if (i >= end) {
		return alCons((i == end), reverse(acc))
	} else {
		pk := func() any { if alTruthy(a64) { return xaDwaDecode(s, i, end) }; return xaDwcDecode(s, i, end) }()
		if (pk == 0) {
			return alCons(nil, nil)
		} else {
			return xaDwlDecodeAll(
				s,
				alWrap((i + xaDwcPkLen(pk))),
				end,
				base,
				alCons(alCons(alWrap((i - base)), pk), acc),
				a64,
			)
		}
	}
}

// Extract exact signed displacement `disp` when x86-64 ModRM `m` at `mi` addresses `[rbp + disp]` with no index.
func xaDwlX64RbpDisp(s any, mi any, end any, m any, rex any) any {
	md := alShr(m, 6)
	rm := (m & 7)
	if (!((rex & 1) == 0)) {
		return nil
	} else if (rm == 5) {
		if ((md == 1) && (alWrap((mi + 1)) < end)) {
			return xaDwlS8(alAt(s, alWrap((mi + 1))))
		} else if ((md == 2) && (alWrap((mi + 4)) < end)) {
			return xaDwlS32(s, alWrap((mi + 1)))
		} else {
			return nil
		}
	} else if ((rm == 4) && ((md == 1) || (md == 2)) && (alWrap((mi + 1)) < end)) {
		sib := alAt(s, alWrap((mi + 1)))
		if ((!((sib & 7) == 5)) || (!((rex & 2) == 0)) || (!((alShr(sib, 3) & 7) == 4))) {
			return nil
		} else if ((md == 1) && (alWrap((mi + 2)) < end)) {
			return xaDwlS8(alAt(s, alWrap((mi + 2))))
		} else if ((md == 2) && (alWrap((mi + 5)) < end)) {
			return xaDwlS32(s, alWrap((mi + 2)))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Decode x86-64 64-bit `mov %reg, disp(%rbp)` (want-op = 137) or `mov disp(%rbp), %reg` (want-op = 139): `(reg . disp)` or nil.
func xaDwlX64FpMov(s any, i any, end any, wantOp any) any {
	pf := xaDwlX64Pfx(s, i, end, nil)
	oi := alAt(pf, 0)
	rex := alAt(pf, 1)
	if ((alWrap((oi + 1)) >= end) || ((rex & 8) == 0) || (!(alAt(s, oi) == wantOp))) {
		return nil
	} else {
		mi := alWrap((oi + 1))
		m := alAt(s, mi)
		d := xaDwlX64RbpDisp(s, mi, end, m, rex)
		if (d == nil) {
			return nil
		} else {
			return alCons(xaDwlReg(m, rex), d)
		}
	}
}

// Decode AArch64 64-bit GPR store (`stur`/`str`/`stp`) or load (`ldur`/`ldr`/`ldp`) relative to `x29`/`x16`/`x17`:
// returns list of `(reg . fp-off)` pairs or nil.
func xaDwlA64FpMemOps(w any, x16o any, x17o any, loadP any) any {
	rn := (alShr(w, 5) & 31)
	boff := func() any {
		if (rn == 29) {
			return 0
		} else if (rn == 16) {
			return x16o
		} else if (rn == 17) {
			return x17o
		} else {
			return nil
		}
	}()
	if (boff == nil) {
		return nil
	} else {
		rt := (w & 31)
		rt2 := (alShr(w, 10) & 31)
		if ((w & 4292873216) == func() any { if alTruthy(loadP) { return 4164943872 }; return 4160749568 }()) {
			imm9 := (alShr(w, 12) & 511)
			d := alWrap((boff + func() any { if (imm9 >= 256) { return alWrap((imm9 - 512)) }; return imm9 }()))
			if ((!alTruthy(loadP)) || (rt < 31)) {
				return []any{alCons(rt, d)}
			} else {
				return nil
			}
		} else if ((w & 4290772992) == func() any { if alTruthy(loadP) { return 4181721088 }; return 4177526784 }()) {
			d := alWrap((boff + alWrap((8 * (alShr(w, 10) & 4095)))))
			if ((!alTruthy(loadP)) || (rt < 31)) {
				return []any{alCons(rt, d)}
			} else {
				return nil
			}
		} else if ((w & 4290772992) == func() any { if alTruthy(loadP) { return 2839543808 }; return 2835349504 }()) {
			imm7 := (alShr(w, 15) & 127)
			d := alWrap((boff + alWrap((8 * func() any { if (imm7 >= 64) { return alWrap((imm7 - 128)) }; return imm7 }()))))
			a1 := func() any { if ((!alTruthy(loadP)) || (rt2 < 31)) { return []any{alCons(rt2, alWrap((d + 8)))} }; return nil }()
			if ((!alTruthy(loadP)) || (rt < 31)) {
				return alCons(alCons(rt, d), a1)
			} else {
				return a1
			}
		} else {
			return nil
		}
	}
}

// Insert integer `x` into ascending deduplicated list `xs`.
func xaDwlSlotAdd(xs any, x any, acc any) any {
	if (xs == nil) {
		return xaDwcRevOnto(acc, []any{x})
	} else if (alHead(xs) == x) {
		return xaDwcRevOnto(acc, xs)
	} else if (alHead(xs) > x) {
		return xaDwcRevOnto(acc, alCons(x, xs))
	} else {
		return xaDwlSlotAdd(alTail(xs), x, alCons(alHead(xs), acc))
	}
}

// Remove any slot in `xs` overlapping `[lo, hi)`.
func xaDwlSlotKillRng(xs any, lo any, hi any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if ((alHead(xs) < hi) && (alWrap((alHead(xs) + 8)) > lo)) {
		return xaDwlSlotKillRng(alTail(xs), lo, hi, acc)
	} else {
		return xaDwlSlotKillRng(alTail(xs), lo, hi, alCons(alHead(xs), acc))
	}
}

// Remove any slot in `xs` that instruction `[i, end)` / `w` may overwrite.
func xaDwlSlotKillInst(xs any, s any, i any, end any, w any, x16o any, x17o any, a64 any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		sl := alHead(xs)
		hit := func() any { if alTruthy(a64) { return xaDwlA64FpStoreP(w, sl, x16o, x17o, nil) }; return xaDwlX64FpStoreP(s, i, end, sl, nil) }()
		return xaDwlSlotKillInst(
			alTail(xs),
			s,
			i,
			end,
			w,
			x16o,
			x17o,
			a64,
			func() any { if alTruthy(hit) { return acc }; return alCons(sl, acc) }(),
		)
	}
}

// Intersect two ascending integer lists `a` and `b`.
func xaDwlSlotsInter(a any, b any, acc any) any {
	if ((a == nil) || (b == nil)) {
		return reverse(acc)
	} else if (alHead(a) == alHead(b)) {
		return xaDwlSlotsInter(alTail(a), alTail(b), alCons(alHead(a), acc))
	} else if (alHead(a) < alHead(b)) {
		return xaDwlSlotsInter(alTail(a), b, acc)
	} else {
		return xaDwlSlotsInter(a, alTail(b), acc)
	}
}

// True when integer `x` occurs in ascending list `xs`.
func xaDwlSlotHasP(xs any, x any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(xs) == x) {
		return true
	} else if (alHead(xs) > x) {
		return nil
	} else {
		return xaDwlSlotHasP(alTail(xs), x)
	}
}

// Build initial multi-block parameter list for `n` parameters (`(reg-mask . mem-slots)` per param),
// dropping any parameter marked mutated by `setq` in `mut-mask`.
func xaDwlDfInitPs(k any, n any, acc any, a64 any, mutMask any) any {
	if (k >= n) {
		return reverse(acc)
	} else {
		mutP := ((k < 30) && (!((mutMask & xaDwlBit(k)) == 0)))
		r := func() any {
			if alTruthy(mutP) {
				return -1
			} else if alTruthy(a64) {
				if (k < 8) {
					return k
				} else {
					return -1
				}
			} else if (k < 6) {
				return nth(k, []any{7, 6, 2, 1, 8, 9})
			} else {
				return -1
			}
		}()
		return xaDwlDfInitPs(
			alWrap((k + 1)),
			n,
			alCons(alCons(func() any { if (r < 0) { return 0 }; return xaDwlBit(r) }(), nil), acc),
			a64,
			mutMask,
		)
	}
}

// Initial dataflow state `#(fp-ok x16o x17o params)` at function entry.
func xaDwlDfInit(n any, a64 any, mutMask any) any {
	return []any{nil, nil, nil, xaDwlDfInitPs(0, n, nil, a64, mutMask)}
}

// Drop entry-value homes for every parameter `k` not proven loop-invariant in `inv-mask`.
func xaDwlPsKillVarying(ps any, k any, invMask any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		keep := ((k < 30) && (!((invMask & xaDwlBit(k)) == 0)))
		return xaDwlPsKillVarying(
			alTail(ps),
			alWrap((k + 1)),
			invMask,
			alCons(func() any { if alTruthy(keep) { return alHead(ps) }; return alCons(0, nil) }(), acc),
		)
	}
}

// Clear non-invariant parameter homes on dataflow state `st` when crossing a backward branch edge.
func xaDwlStKillVarying(st any, invMask any) any {
	if (st == nil) {
		return nil
	} else {
		return []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), xaDwlPsKillVarying(alAt(st, 3), 0, invMask, nil)}
	}
}

// Meet two parameter lists component-wise (intersection of reg-masks and, when `fp`, mem-slots).
func xaDwlPsMeet(a any, b any, fp any, acc any) any {
	if ((a == nil) || (b == nil)) {
		return reverse(acc)
	} else {
		p1 := alHead(a)
		p2 := alHead(b)
		return xaDwlPsMeet(
			alTail(a),
			alTail(b),
			fp,
			alCons(alCons((alHead(p1) & alHead(p2)), func() any { if alTruthy(fp) { return xaDwlSlotsInter(alTail(p1), alTail(p2), nil) }; return nil }()), acc),
		)
	}
}

// Meet two dataflow states `a` and `b` (nil is top / unreached).
func xaDwlStMeet(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else {
		fp := alAnd(alAt(a, 0), func() any { return alAt(b, 0) })
		return []any{
			fp,
			func() any { if (alTruthy(fp) && alEqual(alAt(a, 1), alAt(b, 1))) { return alAt(a, 1) }; return nil }(),
			func() any { if (alTruthy(fp) && alEqual(alAt(a, 2), alAt(b, 2))) { return alAt(a, 2) }; return nil }(),
			xaDwlPsMeet(alAt(a, 3), alAt(b, 3), fp, nil),
		}
	}
}

// Apply spill pairs `spills` (`(reg . fp-off)`) to one parameter `(mask . slots)`.
func xaDwlApplySpills(mask any, slots any, spills any) any {
	if (spills == nil) {
		return slots
	} else {
		sp := alHead(spills)
		r := alHead(sp)
		d := alTail(sp)
		s1 := xaDwlSlotKillRng(slots, d, alWrap((d + 8)), nil)
		s2 := func() any { if ((r >= 0) && (r < 31) && (!((mask & xaDwlBit(r)) == 0))) { return xaDwlSlotAdd(s1, d, nil) }; return s1 }()
		return xaDwlApplySpills(mask, s2, alTail(spills))
	}
}

// Apply reload pairs `loads` (`(dst . fp-off)`) to one parameter `(mask . slots)`, returning updated `mask`.
func xaDwlApplyLoads(mask any, slots any, loads any, a64 any) any {
	if (loads == nil) {
		return mask
	} else {
		ld := alHead(loads)
		r := alHead(ld)
		d := alTail(ld)
		m1 := (mask & xaDwlNot(xaDwlBit(r), a64))
		m2 := func() any { if alTruthy(xaDwlSlotHasP(slots, d)) { return (m1 | xaDwlBit(r)) }; return m1 }()
		return xaDwlApplyLoads(m2, slots, alTail(loads), a64)
	}
}

// Transfer one parameter `(mask . slots)` through a single instruction's decoded effects.
func xaDwlStepOneP(p any, eff any, fpOk any, clearMem any, spills any, loads any, s any, i any, end any, w any, x16o any, x17o any, a64 any) any {
	m0 := alHead(p)
	s0 := func() any { if (alTruthy(clearMem) || (!alTruthy(fpOk))) { return nil }; return alTail(p) }()
	k := alHead(eff)
	if (k == 4) {
		return alCons(0, nil)
	} else {
		s1 := func() any {
			if (!alTruthy(fpOk)) {
				return nil
			} else if (!(spills == nil)) {
				return xaDwlApplySpills(m0, s0, spills)
			} else if (s0 == nil) {
				return nil
			} else {
				return xaDwlSlotKillInst(s0, s, i, end, w, x16o, x17o, a64, nil)
			}
		}()
		m1 := func() any {
			if (!(loads == nil)) {
				return xaDwlApplyLoads(m0, s0, loads, a64)
			} else if (k == 1) {
				return (m0 & xaDwlNot(alHead(alTail(eff)), a64))
			} else if (k == 2) {
				dstb := xaDwlBit(alHead(alTail(eff)))
				if ((m0 & xaDwlBit(nth(2, eff))) == 0) {
					return (m0 & xaDwlNot(dstb, a64))
				} else {
					return ((m0 & xaDwlNot(dstb, a64)) | dstb)
				}
			} else if (k == 3) {
				return (m0 & xaDwlNot(
					func() any { if alTruthy(a64) { return xaDwlCallMaskA64() }; return xaDwlCallMask() }(),
					a64,
				))
			} else {
				return m0
			}
		}()
		return alCons(m1, s1)
	}
}

// Transfer all parameters in `ps` through one instruction.
func xaDwlStepPs(ps any, eff any, fpOk any, clearMem any, spills any, loads any, s any, i any, end any, w any, x16o any, x17o any, a64 any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaDwlStepPs(
			alTail(ps),
			eff,
			fpOk,
			clearMem,
			spills,
			loads,
			s,
			i,
			end,
			w,
			x16o,
			x17o,
			a64,
			alCons(xaDwlStepOneP(alHead(ps), eff, fpOk, clearMem, spills, loads, s, i, end, w, x16o, x17o, a64), acc),
		)
	}
}

// Transfer full dataflow state `st` across instruction `[rel, nxt)` (`pk`): returns `(post-st . call-p)`.
func xaDwlStepInst(st any, s any, off any, rel any, nxt any, pk any, a64 any) any {
	i := alWrap((off + rel))
	end := alWrap((off + nxt))
	w := func() any { if alTruthy(a64) { return xaDwaWord(s, i) }; return 0 }()
	eff := func() any { if alTruthy(a64) { return xaDwlEffectA64(w) }; return xaDwlEffect(s, i, end) }()
	kind := xaDwcPkKind(pk)
	fp0 := alAt(st, 0)
	x16o := alAt(st, 1)
	x17o := alAt(st, 2)
	setupP := (kind == 5)
	tdP := alAnd((!alTruthy(setupP)), func() any { return xaDwlFrameTeardownP(pk, a64) })
	fp1 := func() any {
		if alTruthy(setupP) {
			return true
		} else if alTruthy(tdP) {
			return nil
		} else {
			return fp0
		}
	}()
	clearMem := alOr(setupP, func() any { return alOr(tdP, func() any { return (!alTruthy(fp1)) }) })
	spills := func() any {
		if (alTruthy(fp0) && (!alTruthy(clearMem))) {
			if alTruthy(a64) {
				return xaDwlA64FpMemOps(w, x16o, x17o, nil)
			} else {
				mv := xaDwlX64FpMov(s, i, end, 137)
				if (mv == nil) {
					return nil
				} else {
					return []any{mv}
				}
			}
		} else {
			return nil
		}
	}()
	loads := func() any {
		if (alTruthy(fp0) && (!alTruthy(clearMem))) {
			if alTruthy(a64) {
				return xaDwlA64FpMemOps(w, x16o, x17o, true)
			} else {
				mv := xaDwlX64FpMov(s, i, end, 139)
				if (mv == nil) {
					return nil
				} else {
					return []any{mv}
				}
			}
		} else {
			return nil
		}
	}()
	ps1 := xaDwlStepPs(alAt(st, 3), eff, fp1, clearMem, spills, loads, s, i, end, w, x16o, x17o, a64, nil)
	nx := func() any { if (alTruthy(a64) && alTruthy(fp1) && (!alTruthy(setupP))) { return xaDwlA64TrackX1617(w, eff, x16o, x17o) }; return alCons(nil, nil) }()
	return alCons([]any{fp1, alHead(nx), alTail(nx), ps1}, (alHead(eff) == 3))
}

// Propagate edge state `edge` into `in-map` at target `tg`: returns `(in-map1 . changed-p)`.
func xaDwlDfEdge(inMap any, tg any, edge any, changed any) any {
	old := alGet(inMap, tg)
	nv := xaDwlStMeet(old, edge)
	if alEqual(old, nv) {
		return alCons(inMap, changed)
	} else {
		return alCons(alPut(inMap, tg, nv), true)
	}
}

// Propagate edge state `edge` from `rel` to every jump-table target in `tgs`, killing loop-varying parameters
// on backward edges (`tg <= rel`): returns `(in-map1 . changed-p)`.
func xaDwlDfEdges(inMap any, tgs any, edge any, rel any, invMask any, changed any) any {
	if (tgs == nil) {
		return alCons(inMap, changed)
	} else {
		tg := alHead(tgs)
		e1 := func() any { if (tg <= rel) { return xaDwlStKillVarying(edge, invMask) }; return edge }()
		r := xaDwlDfEdge(inMap, tg, e1, changed)
		return xaDwlDfEdges(alHead(r), alTail(tgs), edge, rel, invMask, alTail(r))
	}
}

// True when x86-64 instruction at `off + rel` of length `ln` is the 2-byte `pause` (`F3 90`) trap tail.
func xaDwlX64PauseP(s any, off any, rel any, ln any, a64 any) any {
	return ((!alTruthy(a64)) &&
		(ln == 2) &&
		(alAt(s, alWrap((off + rel))) == 243) &&
		(alAt(s, alWrap((off + alWrap((rel + 1))))) == 144))
}

// One forward dataflow sweep over ascending `decs`: returns `(in-map1 . changed-p)`.
// Any backward edge (`tg <= rel`) kills entry-value homes for parameters not proven loop-invariant in `inv-mask`.
func xaDwlDfSweep(decs any, s any, off any, fnlen any, tgts any, jtRels any, inMap any, cur any, prevCall any, changed any, invMask any, a64 any) any {
	if (decs == nil) {
		return alCons(inMap, changed)
	} else {
		d := alHead(decs)
		rel := alHead(d)
		pk := alTail(d)
		ln := xaDwcPkLen(pk)
		nxt := alWrap((rel + ln))
		tgtP := alHas(tgts, rel)
		st := xaDwlStMeet(cur, alGet(inMap, rel))
		if (st == nil) {
			return xaDwlDfSweep(alTail(decs), s, off, fnlen, tgts, jtRels, inMap, nil, nil, changed, invMask, a64)
		} else {
			r0 := func() any { if alTruthy(tgtP) { return xaDwlDfEdge(inMap, rel, st, changed) }; return alCons(inMap, changed) }()
			im0 := alHead(r0)
			ch0 := alTail(r0)
			sr := xaDwlStepInst(st, s, off, rel, nxt, pk, a64)
			post := alHead(sr)
			kind := xaDwcPkKind(pk)
			trapPause := alAnd(
				prevCall,
				func() any {
					return alAnd((!alTruthy(tgtP)), func() any { return xaDwlX64PauseP(s, off, rel, ln, a64) })
				},
			)
			tg := func() any { if ((kind == 9) || (kind == 10)) { return xaDwcEvTarget(d, fnlen, a64) }; return -1 }()
			r1 := func() any {
				if (tg >= 0) {
					return xaDwlDfEdge(
						im0,
						tg,
						func() any { if (tg <= rel) { return xaDwlStKillVarying(post, invMask) }; return post }(),
						ch0,
					)
				} else if (kind == 11) {
					return xaDwlDfEdges(im0, jtRels, post, rel, invMask, ch0)
				} else {
					return alCons(im0, ch0)
				}
			}()
			cur2 := func() any { if (alTruthy(trapPause) || (kind == 8) || (kind == 9) || (kind == 11) || (kind == 12)) { return nil }; return post }()
			return xaDwlDfSweep(
				alTail(decs),
				s,
				off,
				fnlen,
				tgts,
				jtRels,
				alHead(r1),
				cur2,
				(kind == 18),
				alTail(r1),
				invMask,
				a64,
			)
		}
	}
}

// Iterate `xa-dwl-df-sweep` until fixed point (at most `left` passes); returns converged `in-map` or nil.
func xaDwlDfFix(decs any, s any, off any, fnlen any, tgts any, jtRels any, inMap any, left any, invMask any, a64 any) any {
	r := xaDwlDfSweep(decs, s, off, fnlen, tgts, jtRels, inMap, nil, nil, nil, invMask, a64)
	if (!alTruthy(alTail(r))) {
		return alHead(r)
	} else if (left <= 0) {
		return nil
	} else {
		return xaDwlDfFix(decs, s, off, fnlen, tgts, jtRels, alHead(r), alWrap((left - 1)), invMask, a64)
	}
}

// Lowest register of a non-zero mask.
func xaDwlLow(mask any, r any) any {
	if ((mask & xaDwlBit(r)) == 0) {
		return xaDwlLow(mask, alWrap((r + 1)))
	} else {
		return r
	}
}

// Complement of `x` within the target's general-purpose register bits (16 on x86-64, 31 on AArch64).
func xaDwlNot(x any, a64 any) any {
	all := func() any { if alTruthy(a64) { return 2147483647 }; return 65535 }()
	return ((x ^ all) & all)
}

// Bitmask of preferred callee-saved GPRs for parameter home selection (`rbx/r14/r15` on x64; `x19..x25` on AArch64).
func xaDwlCsPrefMask(a64 any) any {
	if alTruthy(a64) {
		return 66584576
	} else {
		return 49160
	}
}

// True when `home` (integer GPR or `(mem . fp-off)`) is still valid in parameter state `p` (`(mask . slots)`).
func xaDwlHomeValidP(home any, p any) any {
	if (home == nil) {
		return nil
	} else if numberp(home) {
		return (!((alHead(p) & xaDwlBit(home)) == 0))
	} else if (pairp(home) && alEq(alHead(home), alSym("mem"))) {
		return xaDwlSlotHasP(alTail(p), alTail(home))
	} else {
		return nil
	}
}

// Choose the best home for parameter state `p`: keep `cur-home` if still valid, else prefer callee-saved GPR,
// else lowest GPR, else first frame slot, else nil.
func xaDwlPickHome(curHome any, p any, a64 any) any {
	if alTruthy(xaDwlHomeValidP(curHome, p)) {
		return curHome
	} else {
		m := alHead(p)
		csm := (m & xaDwlCsPrefMask(a64))
		if (!(csm == 0)) {
			return xaDwlLow(csm, 0)
		} else if (!(m == 0)) {
			return xaDwlLow(m, 0)
		} else if pairp(alTail(p)) {
			return alCons(alSym("mem"), alHead(alTail(p)))
		} else {
			return nil
		}
	}
}

// Update per-parameter range accumulators `#(home start end ranges)` for instruction `[rel, nxt)` with state `ps`.
// Splits contiguous ranges at branch targets (`tgt-p`) so no single `.debug_loc` entry straddles an incoming branch.
func xaDwlEmitStep(accs any, ps any, rel any, nxt any, tgtP any, a64 any, out any) any {
	if (accs == nil) {
		return reverse(out)
	} else {
		a := alHead(accs)
		ch := alAt(a, 0)
		cs := alAt(a, 1)
		ce := alAt(a, 2)
		rs := alAt(a, 3)
		nh := func() any { if (ps == nil) { return nil }; return xaDwlPickHome(ch, alHead(ps), a64) }()
		na := func() any {
			if ((!(nh == nil)) && alEqual(nh, ch) && (ce == rel) && (!alTruthy(tgtP))) {
				return []any{ch, cs, nxt, rs}
			} else {
				rs1 := func() any { if ((!(ch == nil)) && (cs < ce)) { return alCons([]any{cs, ce, ch}, rs) }; return rs }()
				if (nh == nil) {
					return []any{nil, 0, 0, rs1}
				} else {
					return []any{nh, rel, nxt, rs1}
				}
			}
		}()
		return xaDwlEmitStep(
			alTail(accs),
			func() any { if (ps == nil) { return nil }; return alTail(ps) }(),
			rel,
			nxt,
			tgtP,
			a64,
			alCons(na, out),
		)
	}
}

// Build initial empty range accumulators for `n` parameters.
func xaDwlEmitInit(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaDwlEmitInit(alWrap((n - 1)), alCons([]any{nil, 0, 0, nil}, acc))
	}
}

// Finalize per-parameter range accumulators into ascending `(begin end home)` lists.
func xaDwlEmitFinish(accs any, out any) any {
	if (accs == nil) {
		return reverse(out)
	} else {
		a := alHead(accs)
		rs := func() any { if ((!(alAt(a, 0) == nil)) && (alAt(a, 1) < alAt(a, 2))) { return alCons([]any{alAt(a, 1), alAt(a, 2), alAt(a, 0)}, alAt(a, 3)) }; return alAt(a, 3) }()
		return xaDwlEmitFinish(alTail(accs), alCons(reverse(rs), out))
	}
}

// Single linear emission pass over `decs` using converged `in-map`, returning per-parameter range lists.
func xaDwlEmitSweep(decs any, s any, off any, tgts any, inMap any, cur any, prevCall any, accs any, a64 any) any {
	if (decs == nil) {
		return xaDwlEmitFinish(accs, nil)
	} else {
		d := alHead(decs)
		rel := alHead(d)
		pk := alTail(d)
		ln := xaDwcPkLen(pk)
		nxt := alWrap((rel + ln))
		tgtP := alHas(tgts, rel)
		st := xaDwlStMeet(cur, alGet(inMap, rel))
		if (st == nil) {
			return xaDwlEmitSweep(
				alTail(decs),
				s,
				off,
				tgts,
				inMap,
				nil,
				nil,
				xaDwlEmitStep(accs, nil, rel, nxt, tgtP, a64, nil),
				a64,
			)
		} else {
			sr := xaDwlStepInst(st, s, off, rel, nxt, pk, a64)
			effSt := func() any { if alTruthy(alTail(sr)) { return alHead(sr) }; return st }()
			accs1 := xaDwlEmitStep(accs, alAt(effSt, 3), rel, nxt, tgtP, a64, nil)
			kind := xaDwcPkKind(pk)
			trapPause := alAnd(
				prevCall,
				func() any {
					return alAnd((!alTruthy(tgtP)), func() any { return xaDwlX64PauseP(s, off, rel, ln, a64) })
				},
			)
			cur2 := func() any { if (alTruthy(trapPause) || (kind == 8) || (kind == 9) || (kind == 11) || (kind == 12)) { return nil }; return alHead(sr) }()
			return xaDwlEmitSweep(alTail(decs), s, off, tgts, inMap, cur2, (kind == 18), accs1, a64)
		}
	}
}

// Collect function-relative jump-table target offsets from sorted absolute `jts` within `[flo, fhi)`.
func xaDwlJtRelList(jts any, flo any, fhi any, acc any) any {
	if ((jts == nil) || (alHead(jts) >= fhi)) {
		return reverse(acc)
	} else if (alHead(jts) < flo) {
		return xaDwlJtRelList(alTail(jts), flo, fhi, acc)
	} else {
		return xaDwlJtRelList(alTail(jts), flo, fhi, alCons(alWrap((alHead(jts) - flo)), acc))
	}
}

// Count occurrences of each internal branch target offset in `xs`.
func xaDwlTargetCounts(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		k := alHead(xs)
		c := alGet(m, k)
		return xaDwlTargetCounts(
			alTail(xs),
			alPut(m, k, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
		)
	}
}

// Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`,
// killing non-invariant parameters on backward edges (`inv-mask`) and `setq`-mutated parameters at entry (`mut-mask`).
func xaDwlFnLocsJtInv(s any, off any, fnlen any, n any, a64 any, jtRels any, invMask any, mutMask any) any {
	if ((n <= 0) || (fnlen <= 0)) {
		return nil
	} else {
		dec := xaDwlDecodeAll(s, off, alWrap((off + fnlen)), off, nil, a64)
		if (!alTruthy(alHead(dec))) {
			return nil
		} else {
			decs := alTail(dec)
			tlist0 := xaDwcFnTargets(decs, fnlen, nil, a64)
			tlist := xaDwcDedup(xaDwcIsort(append(tlist0, jtRels)), -1, nil)
			if (!(alTruthy(xaDwcFnCheckTargets(s, off, alWrap((off + fnlen)), off, tlist, a64)))) {
				return nil
			} else {
				tgts := xaDwlTargetCounts(tlist, map[any]any{})
				im0 := alPut(map[any]any{}, 0, xaDwlDfInit(n, a64, mutMask))
				im := xaDwlDfFix(decs, s, off, fnlen, tgts, jtRels, im0, 12, invMask, a64)
				if (im == nil) {
					return nil
				} else {
					return xaDwlEmitSweep(decs, s, off, tgts, im, nil, nil, xaDwlEmitInit(n, nil), a64)
				}
			}
		}
	}
}

// Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`
// (fails closed on backward edges when loop invariance is unknown).
func xaDwlFnLocsJt(s any, off any, fnlen any, n any, a64 any, jtRels any) any {
	return xaDwlFnLocsJtInv(s, off, fnlen, n, a64, jtRels, 0, 0)
}

// Per-parameter ascending `(begin end home)` ranges (offsets in the function) of `n` parameters of the
// function `[off, off+fnlen)` of `s`, or nil when its code does not decode.
func xaDwlFnLocs(s any, off any, fnlen any, n any, a64 any) any {
	return xaDwlFnLocsJt(s, off, fnlen, n, a64, nil)
}

// DWARF register number of hardware register `r`: on AArch64 x0..x30 map directly to 0..30; on x86-64
// rax 0, rdx 1, rcx 2, rbx 3, rsi 4, rdi 5, rbp 6, rsp 7, r8-r15.
func xaDwlDwreg(r any, a64 any) any {
	if alTruthy(a64) {
		return r
	} else if (r >= 8) {
		return r
	} else {
		return nth(r, []any{0, 2, 1, 3, 7, 6, 4, 5})
	}
}

// True when DWARF type key `ty` names a tagged heap struct/ADT pointer (`struct:*` or `data:*`).
func xaDwlPtrTypeP(ty any) any {
	return alAnd(
		stringp(ty),
		func() any {
			return alOr(xaDwPrefixP(ty, "struct:"), func() any { return xaDwPrefixP(ty, "data:") })
		},
	)
}

// Location expression of a value in register `r`: the tagged word, shown untagged (`word >> 3`) when it is a fixnum
// (low three bits clear), as a computed value.
func xaDwlExpr(r any, a64 any) any {
	return xaDwcBytes(reverse([]any{alWrap((112 + xaDwlDwreg(r, a64))), 0, 18, 55, 26, 40, 2, 0, 51, 38, 159}))
}

// Location expression of a tagged heap pointer in register `r`: clears the 3-bit low heap tag (`word & ~7`)
// before `DW_OP_stack_value` so `DW_TAG_pointer_type` dereferences (`p *p`) read the real heap object.
func xaDwlExprPtr(r any, a64 any) any {
	return xaDwcBytes(reverse([]any{alWrap((112 + xaDwlDwreg(r, a64))), 0, 55, 32, 26, 159}))
}

// Location expression for a parameter home (`r` GPR integer or `(mem . fp-off)` frame-pointer slot).
func xaDwlHomeExpr(home any, a64 any, ptrP any) any {
	if (pairp(home) && alEq(alHead(home), alSym("mem"))) {
		base := alCat(xaDwU8(func() any { if alTruthy(a64) { return 141 }; return 118 }()), xaDwSleb(alTail(home)))
		if alTruthy(ptrP) {
			return alCat(base, xaDwcBytes(reverse([]any{6, 55, 32, 26, 159})))
		} else {
			return alCat(base, xaDwcBytes(reverse([]any{6, 18, 55, 26, 40, 2, 0, 51, 38, 159})))
		}
	} else if alTruthy(ptrP) {
		return xaDwlExprPtr(home, a64)
	} else {
		return xaDwlExpr(home, a64)
	}
}

// Location-list bytes of ranges `rs` in a function at address `base`, terminated by the end-of-list entry.
func xaDwlLoclist(rs any, base any, acc any, a64 any, ptrP any) any {
	if (rs == nil) {
		return xaDwJoin(reverse(alCons(xaDwJoin([]any{xaDwU64(0), xaDwU64(0)}), acc)))
	} else {
		r := alHead(rs)
		e := xaDwlHomeExpr(nth(2, r), a64, ptrP)
		return xaDwlLoclist(
			alTail(rs),
			base,
			alCons(xaDwJoin(
				[]any{
					xaDwU64(alWrap((base + nth(0, r)))),
					xaDwU64(alWrap((base + nth(1, r)))),
					xaDwU16(alLen(e)),
					e,
				},
			), acc),
			a64,
			ptrP,
		)
	}
}

// Parameter entries `(name . loclist-offset-or-nil)` of one function, appending its lists to `loc` (reversed byte
// strings, `pos` bytes so far); returns `(entries pos . loc)`.
func xaDwlFnParams(names any, ranges any, base any, pos any, loc any, acc any, a64 any) any {
	if (names == nil) {
		return alCons(reverse(acc), alCons(pos, loc))
	} else {
		rs := func() any { if pairp(ranges) { return alHead(ranges) }; return nil }()
		if (rs == nil) {
			return xaDwlFnParams(
				alTail(names),
				func() any { if pairp(ranges) { return alTail(ranges) }; return nil }(),
				base,
				pos,
				loc,
				alCons(alCons(alHead(names), nil), acc),
				a64,
			)
		} else {
			ll := xaDwlLoclist(rs, base, nil, a64, nil)
			return xaDwlFnParams(
				alTail(names),
				alTail(ranges),
				base,
				alWrap((pos + alLen(ll))),
				alCons(ll, loc),
				alCons(alCons(alHead(names), pos), acc),
				a64,
			)
		}
	}
}

// Parameter information of the user records `fs` over the image `img` (mapped at `vb`), the function table `funs`
// and the type table `ftypes`: `(start->entries . debug-loc-bytes)`.
func xaDwlCuParams(fs any, funs any, ftypes any, img any, vb any, m any, pos any, loc any, a64 any) any {
	if (fs == nil) {
		return alCons(m, xaDwJoin(reverse(loc)))
	} else {
		f := alHead(fs)
		rec := func() any { if (alTruthy(alAt(f, 3)) && (alAt(f, 6) == 0) && (!(alTruthy(xaDwlF64FnP(alAt(f, 2), ftypes))))) { return xaSbGetVal(alAt(f, 2), funs) }; return nil }()
		names := func() any { if (rec == nil) { return nil }; return xaDwlParams(rec) }()
		if (names == nil) {
			return xaDwlCuParams(alTail(fs), funs, ftypes, img, vb, m, pos, loc, a64)
		} else {
			im := xaDwlFnInv(alAt(f, 2), rec, names)
			rngs := xaDwlFnLocsJtInv(
				img,
				alWrap((alAt(f, 0) - vb)),
				alWrap((alAt(f, 1) - alAt(f, 0))),
				alLen(names),
				a64,
				nil,
				alHead(im),
				alTail(im),
			)
			r := xaDwlFnParams(names, rngs, alAt(f, 0), pos, loc, nil, a64)
			return xaDwlCuParams(
				alTail(fs),
				funs,
				ftypes,
				img,
				vb,
				alPut(m, alAt(f, 0), alHead(r)),
				alHead(alTail(r)),
				alTail(alTail(r)),
				a64,
			)
		}
	}
}

// DWARF 4 location expression bytes for local variable type `vty` (`"val"`, `"i64"`, `"f64"`, `"b1"`, or
// `"struct:*"`/`"data:*"`) at resolved location `xloc` (`(gpr . r)`, `(xmm . r)`, `(fpr . r)`, or `(mem . fp-off)`).
func xaDwlLocalExpr(vty any, xloc any, a64 any) any {
	tag := alHead(xloc)
	val := alTail(xloc)
	ptrP := xaDwlPtrTypeP(vty)
	if alEq(tag, alSym("gpr")) {
		if alTruthy(ptrP) {
			return xaDwlExprPtr(val, a64)
		} else if alEqual(vty, "val") {
			return xaDwlExpr(val, a64)
		} else {
			return xaDwU8(alWrap((80 + xaDwlDwreg(val, a64))))
		}
	} else if (alEq(tag, alSym("xmm")) || alEq(tag, alSym("fpr"))) {
		dwr := func() any { if alTruthy(a64) { return alWrap((64 + val)) }; return alWrap((17 + val)) }()
		if (dwr < 32) {
			return xaDwU8(alWrap((80 + dwr)))
		} else {
			return alCat(xaDwU8(144), xaDwUleb(dwr))
		}
	} else if alEq(tag, alSym("mem")) {
		fb := alCat(xaDwU8(145), xaDwSleb(alWrap((val - 16))))
		if alTruthy(ptrP) {
			return alCat(fb, xaDwcBytes(reverse([]any{6, 55, 32, 26, 159})))
		} else if alEqual(vty, "val") {
			return alCat(fb, xaDwcBytes(reverse([]any{6, 18, 55, 26, 40, 2, 0, 51, 38, 159})))
		} else {
			return fb
		}
	} else {
		return ""
	}
}

// Sign-extend an 8-bit unsigned byte `b`.
func xaDwlS8(b any) any {
	if (b >= 128) {
		return alWrap((b - 256))
	} else {
		return b
	}
}

// Read a signed 32-bit little-endian integer at byte offset `i` of `s`.
func xaDwlS32(s any, i any) any {
	u := (alAt(s, i) | (alWrap(alShl(alAt(s, alWrap((i + 1))), 8)) | (alWrap(alShl(alAt(s, alWrap((i + 2))), 16)) | alWrap(alShl(alAt(s, alWrap((i + 3))), 24)))))
	if (u >= 2147483648) {
		return alWrap((u - 4294967296))
	} else {
		return u
	}
}

// Skip x86-64 legacy prefixes and optional REX byte: returns `#(op-idx rex has-f2f3)`.
func xaDwlX64Pfx(s any, i any, end any, f2f3 any) any {
	if (i >= end) {
		return []any{i, 0, f2f3}
	} else {
		b := alAt(s, i)
		if alTruthy(xaDwcLegacyPfxP(b)) {
			return xaDwlX64Pfx(
				s,
				alWrap((i + 1)),
				end,
				alOr(f2f3, func() any { return ((b == 242) || (b == 243)) }),
			)
		} else if ((b >= 64) && (b <= 79)) {
			return []any{alWrap((i + 1)), b, f2f3}
		} else {
			return []any{i, 0, f2f3}
		}
	}
}

// True when x86-64 instruction `[i, end)` of `s` may store to frame slot `[rbp + val, rbp + val + 8)`.
// When `def-p` is nil (clobber check), unknown/VEX/indexed stores fail closed as t; when `def-p` is t
// (defining-store check), only proven overlapping stores to `[rbp + disp]` return t.
func xaDwlX64FpStoreP(s any, i any, end any, val any, defP any) any {
	pf := xaDwlX64Pfx(s, i, end, nil)
	oi := alAt(pf, 0)
	rex := alAt(pf, 1)
	f2f3 := alAt(pf, 2)
	if (oi >= end) {
		return nil
	} else {
		op := alAt(s, oi)
		if ((op == 196) || (op == 197)) {
			return (!alTruthy(defP))
		} else if (op == 15) {
			if (alWrap((oi + 2)) >= end) {
				return nil
			} else {
				op2 := alAt(s, alWrap((oi + 1)))
				mi := alWrap((oi + 2))
				m := alAt(s, mi)
				if ((op2 == 56) || (op2 == 58)) {
					return (!alTruthy(defP))
				} else {
					isW := ((op2 == 17) ||
						(op2 == 19) ||
						(op2 == 23) ||
						(op2 == 41) ||
						(op2 == 43) ||
						(op2 == 126) ||
						(op2 == 127) ||
						(op2 == 214) ||
						(op2 == 231) ||
						(op2 == 171) ||
						(op2 == 179) ||
						(op2 == 187) ||
						(op2 == 186) ||
						(op2 == 164) ||
						(op2 == 165) ||
						(op2 == 172) ||
						(op2 == 173) ||
						(op2 == 176) ||
						(op2 == 177) ||
						(op2 == 192) ||
						(op2 == 193) ||
						(op2 == 199) ||
						((op2 >= 144) && (op2 <= 159)))
					sz := func() any {
						if ((op2 == 41) ||
							(op2 == 43) ||
							(op2 == 127) ||
							(op2 == 231) ||
							((op2 == 17) && (!alTruthy(f2f3)))) {
							return 16
						} else {
							return 8
						}
					}()
					if alTruthy(isW) {
						return xaDwlX64RbpHitP(s, mi, end, m, rex, val, sz, defP)
					} else {
						return nil
					}
				}
			}
		} else {
			if (alWrap((oi + 1)) >= end) {
				return nil
			} else {
				mi := alWrap((oi + 1))
				m := alAt(s, mi)
				g := (alShr(m, 3) & 7)
				isW := (((op < 56) && ((op & 7) < 2)) ||
					((op >= 128) && (op <= 131) && (!(g == 7))) ||
					(op == 134) ||
					(op == 135) ||
					(op == 136) ||
					(op == 137) ||
					((op == 143) && (g == 0)) ||
					(op == 192) ||
					(op == 193) ||
					(op == 198) ||
					(op == 199) ||
					((op >= 208) && (op <= 211)) ||
					(((op == 246) || (op == 247)) && ((g == 2) || (g == 3))) ||
					(((op == 254) || (op == 255)) && (g < 2)))
				if alTruthy(isW) {
					return xaDwlX64RbpHitP(s, mi, end, m, rex, val, 8, defP)
				} else {
					return nil
				}
			}
		}
	}
}

// True when ModRM `m` at `mi` targets `[rbp + disp]` overlapping `[rbp + val, rbp + val + 8)` with store width `sz`.
func xaDwlX64RbpHitP(s any, mi any, end any, m any, rex any, val any, sz any, defP any) any {
	md := alShr(m, 6)
	rm := (m & 7)
	if (!((rex & 1) == 0)) {
		return nil
	} else if (rm == 5) {
		if ((md == 1) && (alWrap((mi + 1)) < end)) {
			d := xaDwlS8(alAt(s, alWrap((mi + 1))))
			return ((d < alWrap((val + 8))) && (alWrap((d + sz)) > val))
		} else if ((md == 2) && (alWrap((mi + 4)) < end)) {
			d := xaDwlS32(s, alWrap((mi + 1)))
			return ((d < alWrap((val + 8))) && (alWrap((d + sz)) > val))
		} else {
			return nil
		}
	} else if ((rm == 4) && ((md == 1) || (md == 2)) && (alWrap((mi + 1)) < end)) {
		sib := alAt(s, alWrap((mi + 1)))
		if (!((sib & 7) == 5)) {
			return nil
		} else if (!(((rex & 2) == 0) && ((alShr(sib, 3) & 7) == 4))) {
			return (!alTruthy(defP))
		} else if ((md == 1) && (alWrap((mi + 2)) < end)) {
			d := xaDwlS8(alAt(s, alWrap((mi + 2))))
			return ((d < alWrap((val + 8))) && (alWrap((d + sz)) > val))
		} else if ((md == 2) && (alWrap((mi + 5)) < end)) {
			d := xaDwlS32(s, alWrap((mi + 2)))
			return ((d < alWrap((val + 8))) && (alWrap((d + sz)) > val))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when 32-bit AArch64 instruction `w` may store to frame slot `[x29 + val, x29 + val + 8)`.
// Tracks `x16`/`x17` relative to `x29` via `x16o`/`x17o`; fails closed as `(not def-p)` on untracked base or writeback.
func xaDwlA64FpStoreP(w any, val any, x16o any, x17o any, defP any) any {
	op0 := (alShr(w, 25) & 15)
	if (!((op0 & 5) == 4)) {
		return nil
	} else {
		rn := (alShr(w, 5) & 31)
		v := (!((w & 67108864) == 0))
		hasB := ((rn == 29) || (rn == 16) || (rn == 17))
		boff := func() any {
			if (rn == 29) {
				return 0
			} else if (rn == 16) {
				return x16o
			} else if (rn == 17) {
				return x17o
			} else {
				return nil
			}
		}()
		if (!alTruthy(hasB)) {
			return nil
		} else if ((w & 973078528) == 671088640) {
			if (!((w & 4194304) == 0)) {
				return nil
			} else if (boff == nil) {
				return (!alTruthy(defP))
			} else {
				imm7 := (alShr(w, 15) & 127)
				si7 := func() any { if (imm7 >= 64) { return alWrap((imm7 - 128)) }; return imm7 }()
				opc := (alShr(w, 30) & 3)
				sc := func() any {
					if alTruthy(v) {
						return alWrap(alShl(4, opc))
					} else if (opc == 2) {
						return 8
					} else {
						return 4
					}
				}()
				d := alWrap((boff + alWrap((si7 * sc))))
				return ((d < alWrap((val + 8))) && (alWrap((d + alWrap((2 * sc)))) > val))
			}
		} else if ((w & 989855744) == 939524096) {
			opc := (alShr(w, 22) & 3)
			if (!((opc == 0) || (alTruthy(v) && (opc == 2)))) {
				return nil
			} else if ((boff == nil) || (!((w & 3072) == 0))) {
				return (!alTruthy(defP))
			} else {
				imm9 := (alShr(w, 12) & 511)
				d := alWrap((boff + func() any { if (imm9 >= 256) { return alWrap((imm9 - 512)) }; return imm9 }()))
				sz := func() any { if (alTruthy(v) && (opc == 2)) { return 16 }; return alWrap(alShl(1, (alShr(w, 30) & 3))) }()
				return ((d < alWrap((val + 8))) && (alWrap((d + sz)) > val))
			}
		} else if ((w & 989855744) == 956301312) {
			opc := (alShr(w, 22) & 3)
			if (!((opc == 0) || (alTruthy(v) && (opc == 2)))) {
				return nil
			} else if (boff == nil) {
				return (!alTruthy(defP))
			} else {
				imm12 := (alShr(w, 10) & 4095)
				sz := func() any { if (alTruthy(v) && (opc == 2)) { return 16 }; return alWrap(alShl(1, (alShr(w, 30) & 3))) }()
				d := alWrap((boff + alWrap((imm12 * sz))))
				return ((d < alWrap((val + 8))) && (alWrap((d + sz)) > val))
			}
		} else {
			return nil
		}
	}
}

// Update tracked `(x16-off . x17-off)` offsets relative to `x29` after 32-bit AArch64 instruction `w` with `eff`.
func xaDwlA64TrackX1617(w any, eff any, x16o any, x17o any) any {
	k := alHead(eff)
	wm := func() any {
		if (k == 1) {
			return alHead(alTail(eff))
		} else if (k == 2) {
			return xaDwlA64Bit(alHead(alTail(eff)))
		} else {
			return -1
		}
	}()
	n16 := func() any { if ((wm < 0) || (!((wm & 65536) == 0))) { return nil }; return x16o }()
	n17 := func() any { if ((wm < 0) || (!((wm & 131072) == 0))) { return nil }; return x17o }()
	hi9 := (w & 4286578688)
	isAdd := (hi9 == 2432696320)
	isSub := (hi9 == 3506438144)
	if (!(alTruthy(isAdd) || alTruthy(isSub))) {
		return alCons(n16, n17)
	} else {
		rd := (w & 31)
		rn := (alShr(w, 5) & 31)
		if (!((rd == 16) || (rd == 17))) {
			return alCons(n16, n17)
		} else {
			base := func() any {
				if (rn == 29) {
					return 0
				} else if (rn == 16) {
					return x16o
				} else if (rn == 17) {
					return x17o
				} else {
					return nil
				}
			}()
			imm12 := (alShr(w, 10) & 4095)
			sh := (alShr(w, 22) & 1)
			mag := func() any { if (sh == 1) { return alWrap(alShl(imm12, 12)) }; return imm12 }()
			nv := func() any {
				if (base == nil) {
					return nil
				} else if alTruthy(isAdd) {
					return alWrap((base + mag))
				} else {
					return alWrap((base - mag))
				}
			}()
			if (rd == 16) {
				return alCons(nv, n17)
			} else {
				return alCons(n16, nv)
			}
		}
	}
}

// Bitmask of XMM registers written by x86-64 instruction `[i, end)` of `s`, or -1 when unknown/VEX.
func xaDwlFpWriteMaskX64(s any, i any, end any) any {
	pf := xaDwlX64Pfx(s, i, end, nil)
	oi := alAt(pf, 0)
	rex := alAt(pf, 1)
	f2f3 := alAt(pf, 2)
	if (oi >= end) {
		return 0
	} else {
		op := alAt(s, oi)
		if ((op == 196) || (op == 197)) {
			return -1
		} else if (!(op == 15)) {
			return 0
		} else if (alWrap((oi + 2)) >= end) {
			return 0
		} else {
			op2 := alAt(s, alWrap((oi + 1)))
			m := alAt(s, alWrap((oi + 2)))
			reg := xaDwlReg(m, rex)
			mod3 := (alShr(m, 6) == 3)
			if ((op2 == 16) ||
				((op2 >= 18) && (op2 <= 22)) ||
				(op2 == 40) ||
				(op2 == 42) ||
				((op2 >= 81) && (op2 <= 95)) ||
				(op2 == 110) ||
				(op2 == 111) ||
				((op2 == 126) && alTruthy(f2f3)) ||
				(op2 == 194) ||
				(op2 == 198) ||
				((op2 >= 208) && (op2 <= 213)) ||
				((op2 >= 216) && (op2 <= 255))) {
				return xaDwlBit(reg)
			} else if ((op2 == 17) || (op2 == 41) || (op2 == 127) || (op2 == 214)) {
				if alTruthy(mod3) {
					return xaDwlBit(xaDwlRm(m, rex))
				} else {
					return 0
				}
			} else if (op2 == 126) {
				return 0
			} else if ((op2 == 46) ||
				(op2 == 47) ||
				(op2 == 44) ||
				(op2 == 45) ||
				(op2 == 80) ||
				(op2 == 197) ||
				(op2 == 215) ||
				(op2 == 5) ||
				(op2 == 11) ||
				(op2 == 31) ||
				(op2 == 49) ||
				(op2 == 162) ||
				(op2 == 163) ||
				((op2 >= 64) && (op2 <= 79)) ||
				((op2 >= 128) && (op2 <= 159)) ||
				(op2 == 164) ||
				(op2 == 165) ||
				(op2 == 171) ||
				(op2 == 172) ||
				(op2 == 173) ||
				(op2 == 175) ||
				(op2 == 179) ||
				(op2 == 182) ||
				(op2 == 183) ||
				(op2 == 184) ||
				(op2 == 186) ||
				(op2 == 187) ||
				(op2 == 188) ||
				(op2 == 189) ||
				(op2 == 190) ||
				(op2 == 191) ||
				((op2 >= 200) && (op2 <= 207))) {
				return 0
			} else {
				return -1
			}
		}
	}
}

// Bitmask of AArch64 FP/SIMD registers `v0..v31` written by 32-bit instruction `w`, or -1 when unknown.
func xaDwlFpWriteMaskA64(w any) any {
	op0 := (alShr(w, 25) & 15)
	if ((op0 & 7) == 7) {
		if (((w & 4280351751) == 505421824) || ((w & 4280290304) == 505414656)) {
			return 0
		} else {
			return alWrap(alShl(1, (w & 31)))
		}
	} else if ((op0 & 5) == 4) {
		if ((w & 67108864) == 0) {
			return 0
		} else {
			rt := (w & 31)
			rt2 := (alShr(w, 10) & 31)
			if ((w & 973078528) == 671088640) {
				if (!((w & 4194304) == 0)) {
					return (alWrap(alShl(1, rt)) | alWrap(alShl(1, rt2)))
				} else {
					return 0
				}
			} else if (((w & 989855744) == 939524096) || ((w & 989855744) == 956301312)) {
				opc := (alShr(w, 22) & 3)
				if ((opc == 0) || (opc == 2)) {
					return 0
				} else {
					return alWrap(alShl(1, rt))
				}
			} else if ((w & 989855744) == 402653184) {
				return alWrap(alShl(1, rt))
			} else {
				return -1
			}
		}
	} else {
		return 0
	}
}

// Map each instruction's end offset `nxt` to its start offset `rel` across `[off, off + fnlen)`.
func xaDwlPrevMap(s any, off any, fnlen any, rel any, m any, a64 any) any {
	if (rel >= fnlen) {
		return m
	} else {
		pk := func() any { if alTruthy(a64) { return xaDwaDecode(s, alWrap((off + rel)), alWrap((off + fnlen))) }; return xaDwcDecode(s, alWrap((off + rel)), alWrap((off + fnlen))) }()
		if (pk == 0) {
			return m
		} else {
			nxt := alWrap((rel + xaDwcPkLen(pk)))
			return xaDwlPrevMap(s, off, fnlen, nxt, alPut(m, nxt, rel), a64)
		}
	}
}

// True when the single machine instruction `[i, end)` of `s` writes the register in `xloc` (`gpr`/`xmm`/`fpr`),
// or unconditionally true for `mem` locations.
func xaDwlInstWritesLocP(s any, i any, end any, xloc any, a64 any) any {
	tag := alHead(xloc)
	if alEq(tag, alSym("mem")) {
		return true
	} else if alEq(tag, alSym("gpr")) {
		r := alTail(xloc)
		bit := func() any { if alTruthy(a64) { return xaDwlA64Bit(r) }; return xaDwlBit(r) }()
		eff := func() any { if alTruthy(a64) { return xaDwlEffectA64(xaDwaWord(s, i)) }; return xaDwlEffect(s, i, end) }()
		k := alHead(eff)
		if (k == 1) {
			return (!((alHead(alTail(eff)) & bit) == 0))
		} else if (k == 2) {
			return (alHead(alTail(eff)) == r)
		} else if (k == 3) {
			return alOr(
				(r == 0),
				func() any {
					return func() any { if alTruthy(a64) { return (r == 1) }; return (r == 2) }()
				},
			)
		} else {
			return nil
		}
	} else {
		r := alTail(xloc)
		w := func() any { if alTruthy(a64) { return xaDwaWord(s, i) }; return 0 }()
		eff := func() any { if alTruthy(a64) { return xaDwlEffectA64(w) }; return xaDwlEffect(s, i, end) }()
		fpm := func() any { if alTruthy(a64) { return xaDwlFpWriteMaskA64(w) }; return xaDwlFpWriteMaskX64(s, i, end) }()
		if (alHead(eff) == 3) {
			return (r == 0)
		} else if (fpm < 0) {
			return nil
		} else {
			return (!((fpm & alWrap(alShl(1, r))) == 0))
		}
	}
}

// Collect sorted addresses of jump-table landing labels (`xjta_`/`xjtd_`/`xjtb_`) in `tbl` within `[lo, hi)`.
func xaDwlJtAddrs(lbls any, tbl any, lo any, hi any, acc any) any {
	if (lbls == nil) {
		return xaDwcIsort(acc)
	} else {
		l := alHead(lbls)
		if (stringp(l) &&
			(alTruthy(xaDwPrefixP(l, "xjta_")) ||
				alTruthy(xaDwPrefixP(l, "xjtd_")) ||
				alTruthy(xaDwPrefixP(l, "xjtb_")))) {
			a := xaDwLblAddr(alGet(tbl, l))
			return xaDwlJtAddrs(
				alTail(lbls),
				tbl,
				lo,
				hi,
				func() any { if (numberp(a) && (a >= lo) && (a < hi)) { return alCons(a, acc) }; return acc }(),
			)
		} else {
			return xaDwlJtAddrs(alTail(lbls), tbl, lo, hi, acc)
		}
	}
}

// Mark any jump-table landing addresses in `jts` falling within `[flo, fhi)` as internal branch targets in `tcnt`.
func xaDwlAddJtTargets(jts any, flo any, fhi any, tcnt any) any {
	if ((jts == nil) || (alHead(jts) >= fhi)) {
		return tcnt
	} else if (alHead(jts) < flo) {
		return xaDwlAddJtTargets(alTail(jts), flo, fhi, tcnt)
	} else {
		rel := alWrap((alHead(jts) - flo))
		return xaDwlAddJtTargets(
			alTail(jts),
			flo,
			fhi,
			alPut(tcnt, rel, alWrap((func() any { if alHas(tcnt, rel) { return alGet(tcnt, rel) }; return 0 }() + 1))),
		)
	}
}

// Collect offsets immediately following no-fall-through instructions in decoded list `decs` of `[off, off+fnlen)`.
func xaDwlNofallSet(s any, off any, decs any, m any, a64 any) any {
	if (decs == nil) {
		return m
	} else {
		d := alHead(decs)
		rel := alHead(d)
		pk := alTail(d)
		nxt := alWrap((rel + xaDwcPkLen(pk)))
		eff := func() any { if alTruthy(a64) { return xaDwlEffectA64(xaDwaWord(s, alWrap((off + rel)))) }; return xaDwlEffect(s, alWrap((off + rel)), alWrap((off + nxt))) }()
		return xaDwlNofallSet(
			s,
			off,
			alTail(decs),
			func() any { if (alHead(eff) == 0) { return alPut(m, nxt, true) }; return m }(),
			a64,
		)
	}
}

// True when decoded instruction `pk` tears down or modifies the frame pointer (`rbp`/`x29`).
func xaDwlFrameTeardownP(pk any, a64 any) any {
	kind := xaDwcPkKind(pk)
	if alTruthy(a64) {
		return ((kind == 5) || (kind == 6) || (kind == 14) || (kind == 15) || (kind == 20))
	} else {
		return ((kind == 5) ||
			(kind == 6) ||
			(kind == 7) ||
			(kind == 14) ||
			(kind == 15) ||
			(kind == 17) ||
			((kind == 2) && (xaDwcPkArg(pk) == 5)))
	}
}

// Walk final machine code `[off + i, off + fnlen)` to find the sound end offset of a local variable at `xloc`,
// stopping at overwrites (GPR/FPR/frame-slot), calls, frame teardown, unknown ops, terminators, and branch targets.
func xaDwlLocalEndOff(s any, off any, fnlen any, i any, startOff any, tcnt any, xloc any, x16o any, x17o any, a64 any) any {
	if ((i >= fnlen) || ((i > startOff) && mapp(tcnt) && alHas(tcnt, i))) {
		return i
	} else {
		pk := func() any { if alTruthy(a64) { return xaDwaDecode(s, alWrap((off + i)), alWrap((off + fnlen))) }; return xaDwcDecode(s, alWrap((off + i)), alWrap((off + fnlen))) }()
		if (pk == 0) {
			return i
		} else {
			nxt := alWrap((i + xaDwcPkLen(pk)))
			tag := alHead(xloc)
			w := func() any { if alTruthy(a64) { return xaDwaWord(s, alWrap((off + i))) }; return 0 }()
			eff := func() any { if alTruthy(a64) { return xaDwlEffectA64(w) }; return xaDwlEffect(s, alWrap((off + i)), alWrap((off + nxt))) }()
			k := alHead(eff)
			if alEq(tag, alSym("mem")) {
				td := xaDwlFrameTeardownP(pk, a64)
				if (alTruthy(td) || (k == 4)) {
					return i
				} else if (k == 0) {
					return nxt
				} else if alTruthy(func() any { if alTruthy(a64) { return xaDwlA64FpStoreP(w, alTail(xloc), x16o, x17o, nil) }; return xaDwlX64FpStoreP(s, alWrap((off + i)), alWrap((off + nxt)), alTail(xloc), nil) }()) {
					return i
				} else {
					nx := func() any { if alTruthy(a64) { return xaDwlA64TrackX1617(w, eff, x16o, x17o) }; return nil }()
					return xaDwlLocalEndOff(
						s,
						off,
						fnlen,
						nxt,
						startOff,
						tcnt,
						xloc,
						func() any { if alTruthy(a64) { return alHead(nx) }; return nil }(),
						func() any { if alTruthy(a64) { return alTail(nx) }; return nil }(),
						a64,
					)
				}
			} else if (k == 4) {
				return i
			} else if (k == 0) {
				return nxt
			} else if alEq(tag, alSym("gpr")) {
				r := alTail(xloc)
				bit := func() any { if alTruthy(a64) { return xaDwlA64Bit(r) }; return xaDwlBit(r) }()
				cs := xaDwsCsGprP(r, a64)
				if ((k == 3) && (!alTruthy(cs))) {
					return i
				} else if ((k == 1) && (!((alHead(alTail(eff)) & bit) == 0))) {
					return i
				} else if ((k == 2) && (alHead(alTail(eff)) == r)) {
					return i
				} else {
					return xaDwlLocalEndOff(s, off, fnlen, nxt, startOff, tcnt, xloc, x16o, x17o, a64)
				}
			} else {
				r := alTail(xloc)
				csFp := alAnd(a64, func() any { return ((r >= 8) && (r <= 15)) })
				fpm := func() any { if alTruthy(a64) { return xaDwlFpWriteMaskA64(w) }; return xaDwlFpWriteMaskX64(s, alWrap((off + i)), alWrap((off + nxt))) }()
				if ((k == 3) && (!alTruthy(csFp))) {
					return i
				} else if ((fpm < 0) || (!((fpm & alWrap(alShl(1, r))) == 0))) {
					return i
				} else {
					return xaDwlLocalEndOff(s, off, fnlen, nxt, startOff, tcnt, xloc, x16o, x17o, a64)
				}
			}
		}
	}
}

// Recover `(x16o . x17o)` offsets relative to `x29` from up to two straight-line AArch64 instructions before `rel`.
func xaDwlA64PrevX1617(s any, off any, rel any, tcnt any, nofall any, pmap any) any {
	p1 := func() any { if (mapp(pmap) && (!(mapp(tcnt) && alHas(tcnt, rel))) && (!(mapp(nofall) && alHas(nofall, rel)))) { return alGet(pmap, rel) }; return nil }()
	if (!numberp(p1)) {
		return alCons(nil, nil)
	} else {
		p2 := func() any { if ((!(mapp(tcnt) && alHas(tcnt, p1))) && (!(mapp(nofall) && alHas(nofall, p1)))) { return alGet(pmap, p1) }; return nil }()
		st0 := func() any {
			if numberp(p2) {
				w2 := xaDwaWord(s, alWrap((off + p2)))
				return xaDwlA64TrackX1617(w2, xaDwlEffectA64(w2), nil, nil)
			} else {
				return alCons(nil, nil)
			}
		}()
		w1 := xaDwaWord(s, alWrap((off + p1)))
		return xaDwlA64TrackX1617(w1, xaDwlEffectA64(w1), alHead(st0), alTail(st0))
	}
}

// True when a proven straight-line store to frame slot `[fp + val, fp + val + 8)` precedes `cur` within `steps`
// instructions without crossing a branch target, call, frame teardown, or unknown instruction.
func xaDwlMemWrittenP(s any, off any, fnlen any, cur any, soff any, val any, tcnt any, nofall any, pmap any, a64 any, steps any) any {
	if ((steps <= 0) ||
		((cur < soff) && ((mapp(tcnt) && alHas(tcnt, cur)) || (mapp(nofall) && alHas(nofall, cur))))) {
		return nil
	} else {
		prel := func() any { if mapp(pmap) { return alGet(pmap, cur) }; return nil }()
		if (!numberp(prel)) {
			return nil
		} else {
			pk := func() any { if alTruthy(a64) { return xaDwaDecode(s, alWrap((off + prel)), alWrap((off + fnlen))) }; return xaDwcDecode(s, alWrap((off + prel)), alWrap((off + fnlen))) }()
			if ((pk == 0) || alTruthy(xaDwlFrameTeardownP(pk, a64))) {
				return nil
			} else {
				w := func() any { if alTruthy(a64) { return xaDwaWord(s, alWrap((off + prel))) }; return 0 }()
				eff := func() any { if alTruthy(a64) { return xaDwlEffectA64(w) }; return xaDwlEffect(s, alWrap((off + prel)), alWrap((off + cur))) }()
				k := alHead(eff)
				if ((k == 0) || (k == 3) || (k == 4)) {
					return nil
				} else if alTruthy(func() any {
					if alTruthy(a64) {
						xo := xaDwlA64PrevX1617(s, off, prel, tcnt, nofall, pmap)
						return xaDwlA64FpStoreP(w, val, alHead(xo), alTail(xo), true)
					} else {
						return xaDwlX64FpStoreP(s, alWrap((off + prel)), alWrap((off + cur)), val, true)
					}
				}()) {
					return true
				} else {
					return xaDwlMemWrittenP(s, off, fnlen, prel, soff, val, tcnt, nofall, pmap, a64, alWrap((steps - 1)))
				}
			}
		}
	}
}

// Find the first label in `lbls` that has an entry in `m`, returning `(lbl . val)` or nil.
func xaDwlFindFnEntry(lbls any, m any) any {
	if ((lbls == nil) || (!mapp(m))) {
		return nil
	} else if alHas(m, alHead(lbls)) {
		return alCons(alHead(lbls), alGet(m, alHead(lbls)))
	} else {
		return xaDwlFindFnEntry(alTail(lbls), m)
	}
}

// Append one `.debug_loc` single-range list `(saddr, eaddr, expr)` at offset `pos`, returning `(bytes . relocs)`.
func xaDwlOneLoclist(saddr any, eaddr any, expr any, pos any, rel1 any) any {
	bytes := xaDwJoin([]any{xaDwU64(saddr), xaDwU64(eaddr), xaDwU16(alLen(expr)), expr, xaDwU64(0), xaDwU64(0)})
	rels := func() any { if (rel1 == nil) { return nil }; return []any{alCons(alWrap((pos + 8)), rel1), alCons(pos, rel1)} }()
	return alCons(bytes, rels)
}

// Validate one local record `rec` at its `xdbg_vs_*` start address, verifying branch-target, no-fall-through, and
// preceding-instruction register/frame-slot write checks; returns `#(nm file line vty saddr eaddr expr nil)` or nil.
func xaDwlTryOneVar(rec any, fstarts any, flo any, fhi any, img any, vb any, tcnt any, nofall any, pmap any, a64 any) any {
	idx := alAt(rec, 0)
	saddr := func() any { if mapp(fstarts) { return alGet(fstarts, idx) }; return nil }()
	if ((!numberp(saddr)) || (saddr < flo) || (saddr >= fhi)) {
		return nil
	} else {
		soff := alWrap((saddr - flo))
		if ((mapp(tcnt) && alHas(tcnt, soff)) || (mapp(nofall) && alHas(nofall, soff))) {
			return nil
		} else {
			xloc := alAt(rec, 5)
			off := alWrap((flo - vb))
			fnlen := alWrap((fhi - flo))
			prel := func() any { if mapp(pmap) { return alGet(pmap, soff) }; return nil }()
			wOk := func() any {
				if alEq(alHead(xloc), alSym("mem")) {
					return xaDwlMemWrittenP(img, off, fnlen, soff, soff, alTail(xloc), tcnt, nofall, pmap, a64, 4)
				} else {
					return alAnd(
						numberp(prel),
						func() any {
							return xaDwlInstWritesLocP(img, alWrap((off + prel)), alWrap((off + soff)), xloc, a64)
						},
					)
				}
			}()
			if (!alTruthy(wOk)) {
				return nil
			} else {
				eoff := xaDwlLocalEndOff(img, off, fnlen, soff, soff, tcnt, xloc, nil, nil, a64)
				eaddr := alWrap((flo + eoff))
				expr := xaDwlLocalExpr(alAt(rec, 4), xloc, a64)
				if ((eaddr <= saddr) || (eaddr > fhi) || (alLen(expr) == 0)) {
					return nil
				} else {
					return []any{alAt(rec, 1), alAt(rec, 2), alAt(rec, 3), alAt(rec, 4), saddr, eaddr, expr, nil}
				}
			}
		}
	}
}

// Collect raw local variable records for one function, falling back to the boxed `val` record (slot 7) if an
// unboxed candidate fails machine-byte verification.
func xaDwlCollectRawVars(recs any, fstarts any, flo any, fhi any, img any, vb any, tcnt any, nofall any, pmap any, a64 any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		rec := alHead(recs)
		hit0 := xaDwlTryOneVar(rec, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64)
		fb := func() any { if ((hit0 == nil) && (alLen(rec) > 7)) { return alAt(rec, 7) }; return nil }()
		hit := func() any {
			if (!(hit0 == nil)) {
				return hit0
			} else if vecp(fb) {
				return xaDwlTryOneVar(fb, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64)
			} else {
				return nil
			}
		}()
		return xaDwlCollectRawVars(
			alTail(recs),
			fstarts,
			flo,
			fhi,
			img,
			vb,
			tcnt,
			nofall,
			pmap,
			a64,
			func() any { if (hit == nil) { return acc }; return alCons(hit, acc) }(),
		)
	}
}

// Clip any earlier local record in `done` with the same name as `nm` that overlaps `[inner-s, inner-e)`.
func xaDwlClipOuter(done any, nm any, innerS any, innerE any, acc any) any {
	if (done == nil) {
		return reverse(acc)
	} else {
		it := alHead(done)
		if (alEqual(alAt(it, 0), nm) && (alAt(it, 4) < innerE) && (alAt(it, 5) > innerS)) {
			return xaDwlClipOuter(
				alTail(done),
				nm,
				innerS,
				innerE,
				func() any {
					if (alAt(it, 4) < innerS) {
						return alCons([]any{
							alAt(it, 0),
							alAt(it, 1),
							alAt(it, 2),
							alAt(it, 3),
							alAt(it, 4),
							innerS,
							alAt(it, 6),
							alAt(it, 7),
						}, acc)
					} else if (alAt(it, 5) > innerE) {
						return alCons([]any{
							alAt(it, 0),
							alAt(it, 1),
							alAt(it, 2),
							alAt(it, 3),
							innerE,
							alAt(it, 5),
							alAt(it, 6),
							alAt(it, 7),
						}, acc)
					} else {
						return acc
					}
				}(),
			)
		} else {
			return xaDwlClipOuter(alTail(done), nm, innerS, innerE, alCons(it, acc))
		}
	}
}

// Resolve shadowed `let` bindings in `raws`: mark each shadowed inner binding for `DW_TAG_lexical_block` and clip
// any overlapping earlier binding of the same name while preserving disjoint sibling-branch bindings.
func xaDwlResolveShadows(raws any, seen any, done any) any {
	if (raws == nil) {
		return done
	} else {
		it := alHead(raws)
		nm := alAt(it, 0)
		if alHas(seen, nm) {
			done1 := xaDwlClipOuter(done, nm, alAt(it, 4), alAt(it, 5), nil)
			nit := []any{
				alAt(it, 0),
				alAt(it, 1),
				alAt(it, 2),
				alAt(it, 3),
				alAt(it, 4),
				alAt(it, 5),
				alAt(it, 6),
				true,
			}
			return xaDwlResolveShadows(alTail(raws), seen, append(done1, []any{nit}))
		} else {
			return xaDwlResolveShadows(alTail(raws), alPut(seen, nm, true), append(done, []any{it}))
		}
	}
}

// Emit `.debug_loc` entries for shadow-resolved local records, producing
// `#(nm file line vty loc-off expr-or-nil block-p saddr eaddr)`: `(entries pos loc rels)`.
func xaDwlEmitVarLocs(items any, pos any, loc any, rels any, rel1 any, acc any) any {
	if (items == nil) {
		return []any{reverse(acc), pos, loc, rels}
	} else {
		it := alHead(items)
		saddr := alAt(it, 4)
		eaddr := alAt(it, 5)
		ll := xaDwlOneLoclist(saddr, eaddr, alAt(it, 6), pos, rel1)
		return xaDwlEmitVarLocs(
			alTail(items),
			alWrap((pos + alLen(alHead(ll)))),
			alCons(alHead(ll), loc),
			append(alTail(ll), rels),
			rel1,
			alCons([]any{alAt(it, 0), alAt(it, 1), alAt(it, 2), alAt(it, 3), pos, nil, alAt(it, 7), saddr, eaddr}, acc),
		)
	}
}

// Build `DW_TAG_variable` entries for one function's resolved locals using branch-target, no-fall-through, and
// preceding-instruction write guards. Fails closed (drops locals) when instruction decoding fails.
func xaDwlFnVars(recs any, fstarts any, flo any, fhi any, img any, vb any, pos any, loc any, rels any, a64 any, rel1 any, jts any, acc any) any {
	off := alWrap((flo - vb))
	fnlen := alWrap((fhi - flo))
	dec := xaDwcFnDecode(img, off, alWrap((off + fnlen)), off, nil, a64)
	if (!alTruthy(alHead(dec))) {
		return []any{nil, pos, loc, rels}
	} else {
		decs := reverse(alTail(dec))
		tcnt0 := xaDwlTargetCounts(xaDwcFnTargets(decs, fnlen, nil, a64), map[any]any{})
		tcnt := xaDwlAddJtTargets(jts, flo, fhi, tcnt0)
		nofall := xaDwlNofallSet(img, off, decs, map[any]any{}, a64)
		pmap := xaDwlPrevMap(img, off, fnlen, 0, map[any]any{}, a64)
		raws := xaDwlCollectRawVars(recs, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64, nil)
		resolved := xaDwlResolveShadows(raws, map[any]any{}, nil)
		return xaDwlEmitVarLocs(resolved, pos, loc, rels, rel1, acc)
	}
}

// Parameter location-list relocations for Mach-O 64 (`rel1` non-nil) across ranges `rs` starting at `pos`.
func xaDwlParamLocRels(rs any, pos any, rel1 any, a64 any, ptrP any, acc any) any {
	if ((rs == nil) || (rel1 == nil)) {
		return acc
	} else {
		r := alHead(rs)
		e := xaDwlHomeExpr(nth(2, r), a64, ptrP)
		esz := alWrap((18 + alLen(e)))
		return xaDwlParamLocRels(
			alTail(rs),
			alWrap((pos + esz)),
			rel1,
			a64,
			ptrP,
			alCons(alCons(alWrap((pos + 8)), rel1), alCons(alCons(pos, rel1), acc)),
		)
	}
}

// Normalize a type-table parameter type into a DWARF type-map key (`"struct:<name>"`, `"data:<name>"`, or `"val"`).
func xaDwlParamTypeKey(ty any) any {
	if stringp(ty) {
		s := stringDowncase(ty)
		if (alTruthy(xaDwPrefixP(s, "struct:")) || alTruthy(xaDwPrefixP(s, "data:"))) {
			return s
		} else {
			return "val"
		}
	} else if symbolp(ty) {
		return xaDwlParamTypeKey(alStr(ty))
	} else if pairp(ty) {
		return xaDwlParamTypeKey(alHead(ty))
	} else {
		return "val"
	}
}

// Parameter type-key list for function `name` from `ftypes` (nil when unavailable).
func xaDwlFnPtypes(name any, ftypes any) any {
	hit := func() any { if (ftypes == nil) { return nil }; return xaSbGet(name, ftypes) }()
	if (pairp(hit) && pairp(alTail(hit)) && pairp(alHead(alTail(hit)))) {
		return alHead(alTail(hit))
	} else {
		return nil
	}
}

// Like `xa-dwl-fn-params`, also collecting Mach-O 64 `rel1` relocations on `.debug_loc` range entries and
// carrying per-parameter type keys `(list name loc-off-or-nil ty-key)`.
func xaDwlFnParamsRel(names any, ptys any, ranges any, base any, pos any, loc any, rels any, acc any, a64 any, rel1 any) any {
	if (names == nil) {
		return []any{reverse(acc), pos, loc, rels}
	} else {
		rs := func() any { if pairp(ranges) { return alHead(ranges) }; return nil }()
		tk := func() any { if pairp(ptys) { return xaDwlParamTypeKey(alHead(ptys)) }; return "val" }()
		pt1 := func() any { if pairp(ptys) { return alTail(ptys) }; return nil }()
		if (rs == nil) {
			return xaDwlFnParamsRel(
				alTail(names),
				pt1,
				func() any { if pairp(ranges) { return alTail(ranges) }; return nil }(),
				base,
				pos,
				loc,
				rels,
				alCons([]any{alHead(names), nil, tk}, acc),
				a64,
				rel1,
			)
		} else {
			ptrP := xaDwlPtrTypeP(tk)
			ll := xaDwlLoclist(rs, base, nil, a64, ptrP)
			pr := xaDwlParamLocRels(rs, pos, rel1, a64, ptrP, rels)
			return xaDwlFnParamsRel(
				alTail(names),
				pt1,
				alTail(ranges),
				base,
				alWrap((pos + alLen(ll))),
				alCons(ll, loc),
				pr,
				alCons([]any{alHead(names), pos, tk}, acc),
				a64,
				rel1,
			)
		}
	}
}

// Compute both formal parameters and local variables for all user records `fs`:
// returns `#(param-map var-map debug-loc-bytes loc-rels)`.
func xaDwlCuAll(fs any, funs any, ftypes any, img any, vb any, fnLocalsMap any, varStarts any, jts any, a64 any, rel1 any, pm any, vm any, pos any, loc any, rels any) any {
	if (fs == nil) {
		return []any{pm, vm, xaDwJoin(reverse(loc)), rels}
	} else {
		f := alHead(fs)
		flo := alAt(f, 0)
		fhi := alAt(f, 1)
		jts1 := xaDwsSkipBelow(jts, flo)
		rec := func() any {
			if ((!(funs == nil)) &&
				alTruthy(alAt(f, 3)) &&
				(alAt(f, 6) == 0) &&
				(!(alTruthy(xaDwlF64FnP(alAt(f, 2), ftypes))))) {
				return xaSbGetVal(alAt(f, 2), funs)
			} else {
				return nil
			}
		}()
		pnames := func() any { if (rec == nil) { return nil }; return xaDwlParams(rec) }()
		ptys := func() any { if (pnames == nil) { return nil }; return xaDwlFnPtypes(alAt(f, 2), ftypes) }()
		im := func() any { if (pnames == nil) { return alCons(0, 0) }; return xaDwlFnInv(alAt(f, 2), rec, pnames) }()
		pr := func() any {
			if (pnames == nil) {
				return []any{nil, pos, loc, rels}
			} else {
				return xaDwlFnParamsRel(
					pnames,
					ptys,
					xaDwlFnLocsJtInv(
						img,
						alWrap((flo - vb)),
						alWrap((fhi - flo)),
						alLen(pnames),
						a64,
						xaDwlJtRelList(jts1, flo, fhi, nil),
						alHead(im),
						alTail(im),
					),
					flo,
					pos,
					loc,
					rels,
					nil,
					a64,
					rel1,
				)
			}
		}()
		pm1 := func() any { if (nth(0, pr) == nil) { return pm }; return alPut(pm, flo, nth(0, pr)) }()
		lhit := func() any { if (alTruthy(alAt(f, 3)) && mapp(fnLocalsMap)) { return xaDwlFindFnEntry(alAt(f, 7), fnLocalsMap) }; return nil }()
		vr := func() any {
			if (lhit == nil) {
				return []any{nil, nth(1, pr), nth(2, pr), nth(3, pr)}
			} else {
				return xaDwlFnVars(
					alTail(lhit),
					func() any { if mapp(varStarts) { return alGet(varStarts, alHead(lhit)) }; return nil }(),
					flo,
					fhi,
					img,
					vb,
					nth(1, pr),
					nth(2, pr),
					nth(3, pr),
					a64,
					rel1,
					jts1,
					nil,
				)
			}
		}()
		vm1 := func() any { if (nth(0, vr) == nil) { return vm }; return alPut(vm, flo, nth(0, vr)) }()
		return xaDwlCuAll(
			alTail(fs),
			funs,
			ftypes,
			img,
			vb,
			fnLocalsMap,
			varStarts,
			jts1,
			a64,
			rel1,
			pm1,
			vm1,
			nth(1, vr),
			nth(2, vr),
			nth(3, vr),
		)
	}
}

