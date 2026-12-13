// [Alien pure view (go) | 94 fns, 0 structs | 0 effectful]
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

// Private bailout label of export c-sym (a dot label: never a symbol).
func xaBeLeafBailLbl(cSym any) any {
	return alCat(".Lleaf_bail_", cSym)
}

// Local non-dot fast-body symbol of export c-sym.
func xaBeLeafFastLbl(cSym any) any {
	return alCat("xa_lf_fast_", cSym)
}

// Local non-dot general-trampoline symbol of export c-sym.
func xaBeLeafSlowLbl(cSym any) any {
	return alCat("xa_lf_slow_", cSym)
}

// The data map handed to the backend by the clone compilers only: a symbol key no user data label can spell, so the
// `no-tc` attribute alone (privileged runtime routines carry it too) never enables `leaf_bail` lowering.
func xaBeLeafCtxDataMap(cSym any, plan any) any {
	return alPut(map[any]any{}, alSym("xa-leaf-clone-ctx"), []any{alSym("leaf-ctx"), cSym, xaBeLeafBailLbl(cSym), plan})
}

// The clone context `#(leaf-ctx c-sym bail-lbl plan)` carried by data-map, or nil outside a clone compile.
func xaBeLeafCtxOf(dataMap any) any {
	if (mapp(dataMap) && alHas(dataMap, alSym("xa-leaf-clone-ctx"))) {
		c := alGet(dataMap, alSym("xa-leaf-clone-ctx"))
		if (vecp(c) &&
			(alLen(c) == 4) &&
			alEq(alVecRef(c, 0), alSym("leaf-ctx")) &&
			stringp(alVecRef(c, 2))) {
			return c
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Lower `(trap "leaf_bail")` on x86-64: an unconditional `jmp .Lleaf_bail_<c-sym>` inside a clone context, else the
// hard compiler error.
func xaBeX64LeafBailLower(dataMap any, st any) any {
	c := xaBeLeafCtxOf(dataMap)
	if (c == nil) {
		panic("x86-64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context")
	} else {
		return xaBeX64Emit([]any{7, alVecRef(c, 2)}, st)
	}
}

// Lower `(trap "leaf_bail")` on AArch64: `b .Lleaf_bail_<c-sym>` inside a clone context, else the hard error.
func xaBeA64LeafBailLower(dataMap any, st any) any {
	c := xaBeLeafCtxOf(dataMap)
	if (c == nil) {
		panic("aarch64: (trap \"leaf_bail\") lowered outside an explicit internal leaf clone context")
	} else {
		return xaBeA64Emit([]any{alSym("b"), alVecRef(c, 2)}, st)
	}
}

// Per-division identity tags (Section 3.4 (a)-(d); Sol R2-H1). Inside an explicit clone context ONLY, the selector tags
// the division it just emitted (the newest `div-r`/`idiv-r`, resp. `sdiv`/`udiv`, between the code accumulator of st1
// and the shared tail of st0) with `(xa-div name aloc bloc)`: the AIR division's SSA destination name, which keys the
// validator's per-division witness record, and the resolved locations of its dividend and divisor operands
// (`(gpr . r)`, `(mem . off)`, `(imm . word)`, or `(unk)`). The MIR verifier matches each MIR division to its own record
// and binds the divisor and dividend registers to those locations; the clone drivers strip every tag before encoding,
// and outside a clone context st1 is returned unchanged (ordinary codegen is byte-identical).
func xaBeLeafTagDiv(dataMap any, ops any, d0 any, aloc any, bloc any, st0 any, st1 any) any {
	if ((xaBeLeafCtxOf(dataMap) == nil) || (d0 == nil)) {
		return st1
	} else {
		return alCons(xaBeLeafTagSeg(
			alHead(st1),
			alHead(st0),
			ops,
			[]any{alSym("xa-div"), xaAirVDstName(d0), aloc, bloc},
		), alTail(st1))
	}
}

// Copy of the newest-first accumulator segment xs down to the shared tail old, the newest instruction whose opcode is
// in ops gaining the trailing tag.
func xaBeLeafTagSeg(xs any, old any, ops any, tag any) any {
	return xaBeLeafTagSegAcc(xs, old, ops, tag, nil)
}

func xaBeLeafTagSegAcc(xs any, old any, ops any, tag any, acc any) any {
	if ((xs == nil) || alEq(xs, old)) {
		return xaRevPrepend(acc, xs)
	} else if (pairp(alHead(xs)) && alTruthy(xaBeX64LeafInP(alHead(alHead(xs)), ops))) {
		return xaRevPrepend(acc, alCons(xaAppendFast(alHead(xs), []any{tag}), alTail(xs)))
	} else {
		return xaBeLeafTagSegAcc(alTail(xs), old, ops, tag, alCons(alHead(xs), acc))
	}
}

// Tag location of AIR operand op whose register / slot resolution is xloc (nil for an immediate).
func xaBeLeafOpTagLoc(op any, xloc any) any {
	if (alEq(xaAirVOpTag(op), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(op)) &&
		(!f64p(xaAirVOpArg1(op)))) {
		return alCons(alSym("imm"), alTail(xaBeLeafIvWord(xaAirVOpArg1(op))))
	} else if (pairp(xloc) &&
		alTruthy(xaBeX64LeafInP(alHead(xloc), []any{alSym("gpr"), alSym("mem")})) &&
		numberp(alTail(xloc))) {
		return alCons(alHead(xloc), alTail(xloc))
	} else {
		return []any{alSym("unk")}
	}
}

// x86-64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor).
func xaBeX64LeafTagDiv(dataMap any, d0 any, opA any, opB any, locMap any, vmap any, fr any, st0 any, st1 any) any {
	if (xaBeLeafCtxOf(dataMap) == nil) {
		return st1
	} else {
		return xaBeLeafTagDiv(
			dataMap,
			[]any{65, 66, 238},
			d0,
			xaBeLeafOpTagLoc(
				opA,
				func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }(),
			),
			xaBeLeafOpTagLoc(
				opB,
				func() any { if alEq(xaAirVOpTag(opB), alSym("var")) { return xaBeX64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) }; return nil }(),
			),
			st0,
			st1,
		)
	}
}

// AArch64 selector hook: tag the division just emitted for AIR operands op-a (dividend) and op-b (divisor).
func xaBeA64LeafTagDiv(dataMap any, d0 any, opA any, opB any, locMap any, vmap any, fr any, st0 any, st1 any) any {
	if (xaBeLeafCtxOf(dataMap) == nil) {
		return st1
	} else {
		return xaBeLeafTagDiv(
			dataMap,
			[]any{alSym("sdiv"), alSym("udiv"), alSym("udiv32")},
			d0,
			xaBeLeafOpTagLoc(
				opA,
				func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }(),
			),
			xaBeLeafOpTagLoc(
				opB,
				func() any { if alEq(xaAirVOpTag(opB), alSym("var")) { return xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) }; return nil }(),
			),
			st0,
			st1,
		)
	}
}

// True when x is a division identity tag `(xa-div name aloc bloc)`.
func xaBeLeafDivTagP(x any) any {
	return (pairp(x) &&
		alEq(alHead(x), alSym("xa-div")) &&
		(xaListLen(x) == 4) &&
		stringp(nth(1, x)) &&
		pairp(nth(2, x)) &&
		pairp(nth(3, x)))
}

// Rebuilt AArch64 3-register instruction new keeping the division identity tag of the instruction old it replaces, so a
// copy-propagation or move fold carries the identity to the MIR verifier (which re-proves the operand binding).
func xaBeLeafKeepDivTag(old any, new_2 any) any {
	if ((xaListLen(old) == 5) && alTruthy(xaBeLeafDivTagP(nth(4, old)))) {
		return xaAppendFast(new_2, []any{nth(4, old)})
	} else {
		return new_2
	}
}

// MIR list xs with every division identity tag removed (the instruction's last element), for final encoding.
func xaBeLeafStripDivTags(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) && alTruthy(xaBeLeafDivTagP(xaBeLeafLast(alHead(xs))))) {
		return xaBeLeafStripDivTags(alTail(xs), alCons(xaBeLeafButlast(alHead(xs)), acc))
	} else {
		return xaBeLeafStripDivTags(alTail(xs), alCons(alHead(xs), acc))
	}
}

func xaBeLeafLast(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaBeLeafLast(alTail(xs))
	}
}

func xaBeLeafButlast(xs any) any {
	return reverse(alTail(reverse(xs)))
}

// Build a descriptor (see the file header).
func xaBeLeafMkDesc(isa any, abi any, framedP any, rawP any, cs any, n any, saves any) any {
	return []any{alSym("leaf-frame"), isa, abi, framedP, rawP, cs, n, saves}
}

// Descriptor accessors.
func xaBeLeafDescIsa(d any) any {
	return alVecRef(d, 1)
}

func xaBeLeafDescAbi(d any) any {
	return alVecRef(d, 2)
}

func xaBeLeafDescFramedP(d any) any {
	return alVecRef(d, 3)
}

func xaBeLeafDescRawP(d any) any {
	return alVecRef(d, 4)
}

func xaBeLeafDescCs(d any) any {
	return alVecRef(d, 5)
}

func xaBeLeafDescN(d any) any {
	return alVecRef(d, 6)
}

func xaBeLeafDescSaves(d any) any {
	return alVecRef(d, 7)
}

// The frameless Tier-1 descriptor (no frame, packed entry).
func xaBeLeafFramelessDesc(isa any, abi any) any {
	return xaBeLeafMkDesc(isa, abi, nil, nil, nil, 0, nil)
}

// Round n up to a multiple of 16.
func xaBeLeafAlign16(n any) any {
	return (alWrap((n + 15)) & -16)
}

// Raw-argument save slots `(kind reg off)` for the argument registers `args` (`(kind . reg)` in ABI order), the
// first at offset `top - 8` and each next 8 bytes lower.
func xaBeLeafSaveSlots(args any, top any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafSaveSlots(
			alTail(args),
			alWrap((top - 8)),
			alCons([]any{alHead(alHead(args)), alTail(alHead(args)), alWrap((top - 8))}, acc),
		)
	}
}

// x86-64 descriptor: pushes `cs` after `push rbp`, then `sub rsp, n` holding the raw-argument slots right below the
// pushed registers and the `spill` bytes of private RA spill slots below them, with `(8 + 8k + n) % 16 == 8` so the body runs with `rsp % 16 == 0`.
func xaBeX64LeafMkDesc(abi any, cs any, rawP any, args any, spill any) any {
	k := xaListLen(cs)
	saves := func() any { if alTruthy(rawP) { return xaBeLeafSaveSlots(args, alWrap((0 - alWrap((8 * k)))), nil) }; return nil }()
	base := alWrap((spill + alWrap((8 * xaListLen(saves)))))
	pad := (alWrap((16 - (alWrap((alWrap((8 * k)) + base)) & 15))) & 15)
	return xaBeLeafMkDesc(
		"x86-64",
		abi,
		alOr(rawP, func() any { return (pairp(cs) || (spill > 0)) }),
		rawP,
		cs,
		alWrap((base + pad)),
		saves,
	)
}

// AArch64 descriptor: `n` (16-aligned) holds the `<cs>` pair slots at `[x29, #-16]`, `[x29, #-32]`, ... (an odd
// count pairs its trailing register with xzr) and the raw-argument slots right below them.
func xaBeA64LeafMkDesc(cs any, rawP any, args any) any {
	csBytes := alWrap((16 * alShr(alWrap((xaListLen(cs) + 1)), 1)))
	saves := func() any { if alTruthy(rawP) { return xaBeLeafSaveSlots(args, alWrap((0 - csBytes)), nil) }; return nil }()
	n := xaBeLeafAlign16(alWrap((csBytes + alWrap((8 * xaListLen(saves))))))
	return xaBeLeafMkDesc(
		"aarch64",
		"aapcs64",
		alOr(rawP, func() any { return pairp(cs) }),
		rawP,
		cs,
		n,
		saves,
	)
}

// True when register r appears at most once in xs.
func xaBeLeafUniqP(xs any, seen any) any {
	if (xs == nil) {
		return true
	} else if alHas(seen, alHead(xs)) {
		return nil
	} else {
		return xaBeLeafUniqP(alTail(xs), alPut(seen, alHead(xs), true))
	}
}

// True when every save slot of `saves` is 8-byte aligned, inside `[lo, hi)`, and pairwise disjoint (distinct
// offsets of 8-byte slots), and names each `(kind . reg)` once.
func xaBeLeafSavesOkP(saves any, lo any, hi any, offs any, regs any) any {
	if (saves == nil) {
		return true
	} else {
		s := alHead(saves)
		off := nth(2, s)
		key := alCat(alStr(nth(0, s)), ":", alStr(nth(1, s)))
		return alAnd(
			numberp(off),
			func() any {
				return alAnd(
					((off & 7) == 0),
					func() any {
						return alAnd(
							(off >= lo),
							func() any {
								return alAnd(
									(alWrap((off + 8)) <= hi),
									func() any {
										return alAnd(
											(!(alHas(offs, off))),
											func() any {
												return alAnd(
													(!(alHas(regs, key))),
													func() any {
														return alAnd(
															(alEq(nth(0, s), alSym("g")) || alEq(nth(0, s), alSym("f"))),
															func() any {
																return xaBeLeafSavesOkP(alTail(saves), lo, hi, alPut(offs, off, true), alPut(regs, key, true))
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

// Allowed callee-saved GPRs of a framed leaf: SysV rbx/r12..r15, Win64 also rdi/rsi, AArch64 x19..x27 ONLY.
func xaBeLeafCsAllowed(isa any, abi any) any {
	if alEqual(isa, "aarch64") {
		return []any{19, 20, 21, 22, 23, 24, 25, 26, 27}
	} else if alEqual(abi, "win64") {
		return []any{3, 6, 7, 12, 13, 14, 15}
	} else {
		return []any{3, 12, 13, 14, 15}
	}
}

// True when every element of xs is in ys.
func xaBeLeafSubsetP(xs any, ys any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaBeX64LeafInP(alHead(xs), ys)) {
		return xaBeLeafSubsetP(alTail(xs), ys)
	} else {
		return nil
	}
}

// Check a descriptor (Section 3.6): allowed unique callee-saved set, `n` within 4096 B (Win64 Tier 2 within
// 3968 B), ISA alignment (x86-64 `(8k + n) % 16 == 0`; AArch64 `n % 16 == 0`), save slots disjoint and inside the
// private allocation below the callee-saved area, a frameless descriptor carrying nothing.
func xaBeLeafDescOkP(d any, tier any) any {
	isa := xaBeLeafDescIsa(d)
	abi := xaBeLeafDescAbi(d)
	cs := xaBeLeafDescCs(d)
	n := xaBeLeafDescN(d)
	k := xaListLen(cs)
	csBytes := func() any { if alEqual(isa, "aarch64") { return alWrap((16 * alShr(alWrap((k + 1)), 1))) }; return alWrap((8 * k)) }()
	if (!(vecp(d) && alEq(alVecRef(d, 0), alSym("leaf-frame")) && numberp(n) && (n >= 0))) {
		return nil
	} else if (!alTruthy(xaBeLeafDescFramedP(d))) {
		return ((cs == nil) && (n == 0) && (xaBeLeafDescSaves(d) == nil) && (!alTruthy(xaBeLeafDescRawP(d))))
	} else {
		return alAnd(
			xaBeLeafSubsetP(cs, xaBeLeafCsAllowed(isa, abi)),
			func() any {
				return alAnd(
					xaBeLeafUniqP(cs, map[any]any{}),
					func() any {
						return alAnd(
							(n <= func() any { if (alEqual(abi, "win64") && (tier == 2)) { return 3968 }; return 4096 }()),
							func() any {
								return alAnd(
									func() any { if alEqual(isa, "aarch64") { return ((n & 15) == 0) }; return ((alWrap((alWrap((8 * k)) + n)) & 15) == 0) }(),
									func() any {
										return alAnd(
											func() any { if alEqual(isa, "aarch64") { return (n >= csBytes) }; return true }(),
											func() any {
												return alAnd(
													alOr(xaBeLeafDescRawP(d), func() any { return (xaBeLeafDescSaves(d) == nil) }),
													func() any {
														return xaBeLeafSavesOkP(
															xaBeLeafDescSaves(d),
															func() any { if alEqual(isa, "aarch64") { return alWrap((0 - n)) }; return alWrap((0 - alWrap((csBytes + n)))) }(),
															alWrap((0 - csBytes)),
															map[any]any{},
															map[any]any{},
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

// Raw-argument registers `(kind . reg)` of params on x86-64 in ABI order: SysV GPRs rdi..r9 and xmm0..7; Win64
// positional slots rcx/rdx/r8/r9 or xmm<pos>.
func xaBeX64LeafArgRegs(params any, win64P any, pos any, gi any, fi any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		f64P := alEqual(xaBeX64ParamFty(alHead(params)), "f64")
		return xaBeX64LeafArgRegs(
			alTail(params),
			win64P,
			alWrap((pos + 1)),
			func() any { if alTruthy(f64P) { return gi }; return alWrap((gi + 1)) }(),
			func() any { if alTruthy(f64P) { return alWrap((fi + 1)) }; return fi }(),
			alCons(func() any {
				if (alTruthy(f64P) && alTruthy(win64P)) {
					return alCons(alSym("f"), pos)
				} else if alTruthy(f64P) {
					return alCons(alSym("f"), fi)
				} else if alTruthy(win64P) {
					return alCons(alSym("g"), nth(pos, []any{1, 2, 8, 9}))
				} else {
					return alCons(alSym("g"), nth(gi, []any{7, 6, 2, 1, 8, 9}))
				}
			}(), acc),
		)
	}
}

// Store (`store-p`) or reload every raw-argument slot of saves (base rbp): `mov [rbp+off], r` / `movsd [rbp+off], x`.
func xaBeX64LeafSlotMoves(saves any, storeP any, acc any) any {
	if (saves == nil) {
		return reverse(acc)
	} else {
		s := alHead(saves)
		gP := alEq(nth(0, s), alSym("g"))
		r := nth(1, s)
		off := nth(2, s)
		return xaBeX64LeafSlotMoves(
			alTail(saves),
			storeP,
			alCons(func() any {
				if (alTruthy(storeP) && alTruthy(gP)) {
					return []any{3, 5, off, r}
				} else if alTruthy(storeP) {
					return []any{96, 5, off, r}
				} else if alTruthy(gP) {
					return []any{2, r, 5, off}
				} else {
					return []any{95, r, 5, off}
				}
			}(), acc),
		)
	}
}

// Framed prologue: `push rbp; mov rbp, rsp; push <cs_1..k>; [sub rsp, n]` then the Tier-2 raw-argument saves.
func xaBeX64LeafPrologue(d any) any {
	return xaAppendFast(
		xaAppendFast([]any{[]any{18, 5}, []any{1, 5, 4}}, xaBeX64LeafPushList(xaBeLeafDescCs(d), nil)),
		xaAppendFast(
			func() any { if (xaBeLeafDescN(d) > 0) { return []any{[]any{12, 4, xaBeLeafDescN(d)}} }; return nil }(),
			func() any { if alTruthy(xaBeLeafDescRawP(d)) { return xaBeX64LeafSlotMoves(xaBeLeafDescSaves(d), true, nil) }; return nil }(),
		),
	)
}

// `push r` for each register of cs, in order.
func xaBeX64LeafPushList(cs any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else {
		return xaBeX64LeafPushList(alTail(cs), alCons([]any{18, alHead(cs)}, acc))
	}
}

// Framed epilogue ending in `tail`: `[add rsp, n;] pop <cs_k..1>; pop rbp; tail`, with nothing after the last pop.
func xaBeX64LeafEpilogue(d any, tail any) any {
	return xaAppendFast(
		func() any { if (xaBeLeafDescN(d) > 0) { return []any{[]any{11, 4, xaBeLeafDescN(d)}} }; return nil }(),
		xaAppendFast(xaBeX64LeafPopRev(xaBeLeafDescCs(d), nil), []any{[]any{19, 5}, tail}),
	)
}

// `pop r` for each register of cs, in reverse push order (the last pushed register is popped first).
func xaBeX64LeafPopRev(cs any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xaBeX64LeafPopRev(alTail(cs), alCons([]any{19, alHead(cs)}, acc))
	}
}

// The Tier-2 bailout stub: restore every raw argument, tear the frame down, and `jmp xa_lf_slow_<c-sym>`.
func xaBeX64LeafBailStub(d any, cSym any) any {
	return alCons([]any{0, xaBeLeafBailLbl(cSym)}, xaAppendFast(
		xaBeX64LeafSlotMoves(xaBeLeafDescSaves(d), nil, nil),
		xaBeX64LeafEpilogue(d, []any{7, xaBeLeafSlowLbl(cSym)}),
	))
}

// Replace every `ret` of the swept clone body with the framed epilogue (frameless bodies are returned unchanged).
func xaBeX64LeafFrameRets(body any, d any, acc any) any {
	if (body == nil) {
		return reverse(acc)
	} else if (alTruthy(xaBeLeafDescFramedP(d)) && alEqual(alHead(body), []any{21})) {
		return xaBeX64LeafFrameRets(alTail(body), d, xaRevPrepend(xaBeX64LeafEpilogue(d, []any{21}), acc))
	} else {
		return xaBeX64LeafFrameRets(alTail(body), d, alCons(alHead(body), acc))
	}
}

// The complete `xa_lf_fast_<c-sym>` body: label, prologue (framed), the raw-entry packing `pack` (Tier-2 raw
// convention), the clone with framed returns, and the bailout stub for Tier 2 only.
func xaBeX64LeafFastBody(cSym any, body any, d any, tier any, pack any) any {
	return alCons([]any{0, xaBeLeafFastLbl(cSym)}, xaAppendFast(
		func() any { if alTruthy(xaBeLeafDescFramedP(d)) { return xaBeX64LeafPrologue(d) }; return nil }(),
		xaAppendFast(
			pack,
			xaAppendFast(
				xaBeX64LeafFrameRets(body, d, nil),
				func() any { if (tier == 2) { return xaBeX64LeafBailStub(d, cSym) }; return nil }(),
			),
		),
	))
}

// GPR mask a leaf may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, Win64 rax/rcx/rdx/r8..r11, plus the allowed
// callee-saved set when cs-p (a framed leaf saves exactly the ones it uses).
func xaBeX64LeafRmask(win64P any, csP any) any {
	return (func() any { if alTruthy(win64P) { return 3847 }; return 4039 }() | func() any { if alTruthy(csP) { return func() any { if alTruthy(win64P) { return 61640 }; return 61448 }() }; return 0 }())
}

// Bit of GPR r when allowed by rmask, else -1.
func xaBeX64LeafRbit(r any, rmask any) any {
	if (numberp(r) && (r >= 0) && (r <= 15) && (!((rmask & alWrap(alShl(1, r))) == 0))) {
		return alWrap(alShl(1, r))
	} else {
		return -1
	}
}

// OR of the bits of the GPR operands of ins at positions ps (all allowed), or -1.
func xaBeX64LeafRbits(ins any, ps any, rmask any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		b := xaBeX64LeafRbit(nth(alHead(ps), ins), rmask)
		if (b < 0) {
			return -1
		} else {
			return xaBeX64LeafRbits(ins, alTail(ps), rmask, (acc | b))
		}
	}
}

// True when every XMM operand of ins at positions ps passes `xa-be-x64-leaf-xmm-ok-p` (xmm0..5 only on Win64).
func xaBeX64LeafXmmsOkP(ins any, ps any, win64P any) any {
	return alOr(
		(ps == nil),
		func() any {
			return alAnd(
				xaBeX64LeafXmmOkP(nth(alHead(ps), ins), win64P),
				func() any {
					return xaBeX64LeafXmmsOkP(ins, alTail(ps), win64P)
				},
			)
		},
	)
}

// True when x is an int32 displacement or immediate.
func xaBeX64LeafI32P(x any) any {
	return (numberp(x) && (!f64p(x)) && (x >= -2147483648) && (x <= 2147483647))
}

// Displacement of an indexed SIB form (optional 5th field, default 0).
func xaBeX64LeafIdxDisp(ins any) any {
	if (xaListLen(ins) > 4) {
		return nth(4, ins)
	} else {
		return 0
	}
}

// True when r may be a SIB index (never rsp = 4; r12 = 12 is valid with REX.X = 1 per Intel SDM Vol 2 Table 2-3).
func xaBeX64LeafIdxOkP(r any) any {
	return (numberp(r) && (!(alEqual(r, 4))))
}

// Audited x86-64 leaf MIR allowlist (Section 3.3): return the mask of GPRs ins names, or -1 to fail closed.
// Register-only integer and scalar SSE2 forms over the allowed GPRs and XMMs; with mem-p the base+disp, indexed SIB
// and scalar SSE foreign loads/stores of the catalogue (int32 displacements, index never rsp (r12 allowed via
// REX.X=1), no gs:/fs:, no RIP-relative write); multiply / divide forms (`cqo`, `mul`, `imul`, `div`, `idiv`; never
// `div r32` 238); branches only to clone labels (keys of lm, the bailout label included).
func xaBeX64LeafMirRegs(ins any, lm any, rmask any, win64P any, mo any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	memP := func() any { if vecp(mo) { return alVecRef(mo, 0) }; return mo }()
	if (!numberp(op)) {
		return -1
	} else if alTruthy(xaBeX64LeafSpillP(ins, mo)) {
		if alTruthy(xaBeX64LeafInP(op, []any{2, 3})) {
			return xaBeX64LeafRbits(
				ins,
				func() any { if (op == 2) { return []any{1} }; return []any{3} }(),
				rmask,
				0,
			)
		} else if alTruthy(xaBeX64LeafXmmsOkP(
			ins,
			func() any { if (op == 95) { return []any{1} }; return []any{3} }(),
			win64P,
		)) {
			return 0
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{0, 21, 51, 191, 52})) {
		return 0
	} else if ((op == 5) || (op == 6)) {
		if (stringp(nth(1, ins)) && alHas(lm, nth(2, ins))) {
			return 0
		} else {
			return -1
		}
	} else if ((op == 7) || (op == 8)) {
		if alHas(lm, nth(1, ins)) {
			return 0
		} else {
			return -1
		}
	} else if (op == 14) {
		if alTruthy(xaBeX64LeafI32P(nth(3, ins))) {
			return xaBeX64LeafRbits(ins, []any{1, 2}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{1, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163},
	)) {
		return xaBeX64LeafRbits(ins, []any{1, 2}, rmask, 0)
	} else if alTruthy(xaBeX64LeafInP(
		op,
		[]any{
			4,
			10,
			11,
			12,
			13,
			31,
			32,
			33,
			34,
			35,
			36,
			57,
			58,
			61,
			62,
			67,
			137,
			183,
			138,
			207,
			141,
			63,
			64,
			65,
			66,
		},
	)) {
		return xaBeX64LeafRbits(
			ins,
			[]any{1},
			rmask,
			func() any { if alTruthy(xaBeX64LeafInP(op, []any{57, 58, 67, 63, 64, 65, 66})) { return 7 }; return 0 }(),
		)
	} else if (op == 148) {
		return xaBeX64LeafRbits(ins, []any{1, 2, 3}, rmask, 0)
	} else if (op == 76) {
		return xaBeX64LeafRbits(ins, []any{2, 3}, rmask, 0)
	} else if (op == 140) {
		return xaBeX64LeafRbits(ins, []any{2}, rmask, 0)
	} else if (op == 145) {
		if alTruthy(xaBeX64LeafInP(nth(1, ins), []any{8, 16, 32})) {
			return xaBeX64LeafRbits(ins, []any{2, 3}, rmask, 0)
		} else {
			return -1
		}
	} else if (op == 16) {
		if alEqual(nth(2, ins), "rt_val_t") {
			return xaBeX64LeafRbits(ins, []any{1}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{79, 92})) {
		if alTruthy(xaBeX64LeafXmmsOkP(ins, []any{1}, win64P)) {
			return xaBeX64LeafRbits(ins, []any{2}, rmask, 0)
		} else {
			return -1
		}
	} else if (op == 80) {
		if alTruthy(xaBeX64LeafXmmsOkP(ins, []any{2}, win64P)) {
			return xaBeX64LeafRbits(ins, []any{1}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195, 116, 117})) {
		if alTruthy(xaBeX64LeafXmmsOkP(ins, []any{1, 2}, win64P)) {
			return 0
		} else {
			return -1
		}
	} else if (!alTruthy(memP)) {
		return -1
	} else {
		return xaBeX64LeafMirMemRegs(ins, op, rmask, win64P)
	}
}

// True when ins is a private RA spill or reload in the clone's own frame: `mov r, [rbp+off]` (2), `mov [rbp+off], r`
// (3), `movsd x, [rbp+off]` (95) or `movsd [rbp+off], x` (96) with off an 8-aligned slot of the RA spill range
// `[lo, hi)` carried by mode mo `#(mem-p lo hi)` (remapped into the descriptor's private area at assembly).
func xaBeX64LeafSpillP(ins any, mo any) any {
	return alAnd(
		vecp(mo),
		func() any {
			return alAnd(
				pairp(ins),
				func() any {
					return func() any {
						op := alHead(ins)
						base := func() any {
							if alTruthy(xaBeX64LeafInP(op, []any{2, 95})) {
								return nth(2, ins)
							} else if alTruthy(xaBeX64LeafInP(op, []any{3, 96})) {
								return nth(1, ins)
							} else {
								return -1
							}
						}()
						off := func() any {
							if alTruthy(xaBeX64LeafInP(op, []any{2, 95})) {
								return nth(3, ins)
							} else if alTruthy(xaBeX64LeafInP(op, []any{3, 96})) {
								return nth(2, ins)
							} else {
								return nil
							}
						}()
						return (alEqual(base, 5) &&
							numberp(off) &&
							((off & 7) == 0) &&
							(off >= alVecRef(mo, 1)) &&
							(alWrap((off + 8)) <= alVecRef(mo, 2)))
					}()
				},
			)
		},
	)
}

// Foreign-memory half of `xa-be-x64-leaf-mir-regs` (Section 3.3 MIR catalogue).
func xaBeX64LeafMirMemRegs(ins any, op any, rmask any, win64P any) any {
	if alTruthy(xaBeX64LeafInP(op, []any{2, 38, 135, 143, 245})) {
		if alTruthy(xaBeX64LeafI32P(nth(3, ins))) {
			return xaBeX64LeafRbits(ins, []any{1, 2}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{3, 39, 136, 144})) {
		if alTruthy(xaBeX64LeafI32P(nth(2, ins))) {
			return xaBeX64LeafRbits(ins, []any{1, 3}, rmask, 0)
		} else {
			return -1
		}
	} else if (op == 142) {
		if (alTruthy(xaBeX64LeafI32P(nth(2, ins))) && alTruthy(xaBeX64LeafI32P(nth(3, ins)))) {
			return xaBeX64LeafRbits(ins, []any{1}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{40, 42, 44, 120, 187, 246, 247})) {
		if (alTruthy(xaBeX64LeafIdxOkP(nth(3, ins))) && alTruthy(xaBeX64LeafI32P(xaBeX64LeafIdxDisp(ins)))) {
			return xaBeX64LeafRbits(ins, []any{1, 2, 3}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{41, 43, 45, 188, 248})) {
		if (alTruthy(xaBeX64LeafIdxOkP(nth(2, ins))) && alTruthy(xaBeX64LeafI32P(xaBeX64LeafIdxDisp(ins)))) {
			return xaBeX64LeafRbits(ins, []any{1, 2, 3}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{95, 114})) {
		if (alTruthy(xaBeX64LeafI32P(nth(3, ins))) && alTruthy(xaBeX64LeafXmmsOkP(ins, []any{1}, win64P))) {
			return xaBeX64LeafRbits(ins, []any{2}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{96, 115})) {
		if (alTruthy(xaBeX64LeafI32P(nth(2, ins))) && alTruthy(xaBeX64LeafXmmsOkP(ins, []any{3}, win64P))) {
			return xaBeX64LeafRbits(ins, []any{1}, rmask, 0)
		} else {
			return -1
		}
	} else if alTruthy(xaBeX64LeafInP(op, []any{196, 197})) {
		if (alTruthy(xaBeX64LeafIdxOkP(nth(3, ins))) &&
			alTruthy(xaBeX64LeafI32P(nth(4, ins))) &&
			alTruthy(xaBeX64LeafInP(nth(5, ins), []any{0, 1, 2, 3})) &&
			alTruthy(xaBeX64LeafXmmsOkP(ins, []any{1}, win64P))) {
			return xaBeX64LeafRbits(ins, []any{2, 3}, rmask, 0)
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Scan one block up to its first ret/jmp: `(successors . falls-through-p)`, 'fail on a branch outside lm. A branch
// to the bailout label `bail` is an exit (the stub is appended later, only for Tier 2).
func xaBeX64LeafUSuccs(xs any, lm any, bail any, acc any) any {
	if (xs == nil) {
		return alCons(acc, true)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEqual(op, 21) {
			return alCons(acc, nil)
		} else if (alEqual(op, 7) || alEqual(op, 8)) {
			if alEqual(nth(1, ins), bail) {
				return alCons(acc, nil)
			} else if alHas(lm, nth(1, ins)) {
				return alCons(alCons(nth(1, ins), acc), nil)
			} else {
				return alSym("fail")
			}
		} else if (alEqual(op, 5) || alEqual(op, 6)) {
			if alEqual(nth(2, ins), bail) {
				return xaBeX64LeafUSuccs(alTail(xs), lm, bail, acc)
			} else if alHas(lm, nth(2, ins)) {
				return xaBeX64LeafUSuccs(alTail(xs), lm, bail, alCons(nth(2, ins), acc))
			} else {
				return alSym("fail")
			}
		} else {
			return xaBeX64LeafUSuccs(alTail(xs), lm, bail, acc)
		}
	}
}

// Unreachable-MIR sweep: mark every block reachable from wl (branches and fallthrough; bailout jumps are exits);
// 'fail when a reachable block falls off the end or branches outside the clone.
func xaBeX64LeafUReach(wl any, bm any, nxt any, lm any, bail any, seen any) any {
	if (wl == nil) {
		return seen
	} else if alTruthy(alGet(seen, alHead(wl))) {
		return xaBeX64LeafUReach(alTail(wl), bm, nxt, lm, bail, seen)
	} else if (!(alHas(bm, alHead(wl)))) {
		return alSym("fail")
	} else {
		sr := xaBeX64LeafUSuccs(alGet(bm, alHead(wl)), lm, bail, nil)
		if alEq(sr, alSym("fail")) {
			return alSym("fail")
		} else if (alTruthy(alTail(sr)) && (!(alHas(nxt, alHead(wl))))) {
			return alSym("fail")
		} else {
			return xaBeX64LeafUReach(
				xaRevPrepend(
					alHead(sr),
					func() any { if alTruthy(alTail(sr)) { return alCons(alGet(nxt, alHead(wl)), alTail(wl)) }; return alTail(wl) }(),
				),
				bm,
				nxt,
				lm,
				bail,
				alPut(seen, alHead(wl), true),
			)
		}
	}
}

// Copy one reachable block up to its first ret/jmp (align16 padding kept after it), renaming branch targets through
// lm (short branches widened), each instruction checked by `xa-be-x64-leaf-mir-regs`. Returns
// `(rev-acc . used-mask)` or 'fail.
func xaBeX64LeafUEmitInsts(xs any, lm any, rmask any, win64P any, memP any, dead any, acc any, used any) any {
	if (xs == nil) {
		return alCons(acc, used)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alTruthy(dead) {
			return xaBeX64LeafUEmitInsts(
				alTail(xs),
				lm,
				rmask,
				win64P,
				memP,
				true,
				func() any { if (alEqual(ins, []any{51}) || alEqual(ins, []any{191})) { return alCons(ins, acc) }; return acc }(),
				used,
			)
		} else {
			m := xaBeX64LeafMirRegs(ins, lm, rmask, win64P, memP)
			if (m < 0) {
				return alSym("fail")
			} else if alEqual(op, 21) {
				return xaBeX64LeafUEmitInsts(alTail(xs), lm, rmask, win64P, memP, true, alCons(ins, acc), (used | m))
			} else if (alEqual(op, 7) || alEqual(op, 8)) {
				return xaBeX64LeafUEmitInsts(
					alTail(xs),
					lm,
					rmask,
					win64P,
					memP,
					true,
					alCons([]any{7, alGet(lm, nth(1, ins))}, acc),
					used,
				)
			} else if (alEqual(op, 5) || alEqual(op, 6)) {
				return xaBeX64LeafUEmitInsts(
					alTail(xs),
					lm,
					rmask,
					win64P,
					memP,
					nil,
					alCons([]any{5, nth(1, ins), alGet(lm, nth(2, ins))}, acc),
					used,
				)
			} else {
				return xaBeX64LeafUEmitInsts(alTail(xs), lm, rmask, win64P, memP, nil, alCons(ins, acc), (used | m))
			}
		}
	}
}

// Emit the swept blocks in layout order under their clone labels: `(rev-acc . used-mask)` or 'fail.
func xaBeX64LeafUEmitBlks(blks any, seen any, lm any, rmask any, win64P any, memP any, acc any, used any) any {
	if (blks == nil) {
		return alCons(acc, used)
	} else if (alGet(seen, alHead(alHead(blks))) == nil) {
		return xaBeX64LeafUEmitBlks(alTail(blks), seen, lm, rmask, win64P, memP, acc, used)
	} else {
		r := xaBeX64LeafUEmitInsts(
			alTail(alHead(blks)),
			lm,
			rmask,
			win64P,
			memP,
			nil,
			alCons([]any{0, alGet(lm, alHead(alHead(blks)))}, acc),
			used,
		)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeX64LeafUEmitBlks(alTail(blks), seen, lm, rmask, win64P, memP, alHead(r), alTail(r))
		}
	}
}

// Number of branches to the bailout label left in the swept stream (Tier 2 iff positive).
func xaBeLeafBailRefs(xs any, bail any, n any) any {
	if (xs == nil) {
		return n
	} else if (pairp(alHead(xs)) &&
		((alTruthy(xaBeX64LeafInP(alHead(alHead(xs)), []any{5, 6})) && alEqual(nth(2, alHead(xs)), bail)) ||
			(alTruthy(xaBeX64LeafInP(alHead(alHead(xs)), []any{7, 8})) && alEqual(nth(1, alHead(xs)), bail)))) {
		return xaBeLeafBailRefs(alTail(xs), bail, alWrap((n + 1)))
	} else {
		return xaBeLeafBailRefs(alTail(xs), bail, n)
	}
}

// Callee-saved registers (in cs-order) whose bit is set in used.
func xaBeLeafUsedCs(order any, used any, acc any) any {
	if (order == nil) {
		return reverse(acc)
	} else if (!((used & alWrap(alShl(1, alHead(order)))) == 0)) {
		return xaBeLeafUsedCs(alTail(order), used, alCons(alHead(order), acc))
	} else {
		return xaBeLeafUsedCs(alTail(order), used, acc)
	}
}

// Strip the RA-emitted frame of a spilling clone body: `push rbp; mov rbp, rsp; [push imm;] [sub rsp, S]` at entry and
// `mov rsp, rbp; pop rbp; ret` at every exit (the canonical leaf template replaces both). Returns `#(body h s)` with
// the RA spill slots in `[-(h + s), -h)` (h = 8 with the header push), `#(xs 0 0)` for a frameless body, or 'fail.
func xaBeX64LeafRaUnframe(xs any) any {
	if (!(pairp(xs) && alEqual(alHead(xs), []any{18, 5}))) {
		return []any{xs, 0, 0}
	} else if (!(pairp(alTail(xs)) && alEqual(nth(1, xs), []any{1, 5, 4}))) {
		return alSym("fail")
	} else {
		r1 := alTail(alTail(xs))
		h := func() any { if (pairp(r1) && pairp(alHead(r1)) && alEqual(alHead(alHead(r1)), 20)) { return 8 }; return 0 }()
		r2 := func() any { if (h == 8) { return alTail(r1) }; return r1 }()
		s := func() any {
			if (pairp(r2) &&
				pairp(alHead(r2)) &&
				alEqual(alHead(alHead(r2)), 12) &&
				alEqual(nth(1, alHead(r2)), 4) &&
				numberp(nth(2, alHead(r2)))) {
				return nth(2, alHead(r2))
			} else {
				return 0
			}
		}()
		r3 := func() any { if (s > 0) { return alTail(r2) }; return r2 }()
		if ((!((s & 7) == 0)) || (s > 2048)) {
			return alSym("fail")
		} else {
			return []any{xaBeX64LeafUnframeExits(r3, nil), h, s}
		}
	}
}

// Replace every `mov rsp, rbp; pop rbp; ret` exit with a plain `ret`.
func xaBeX64LeafUnframeExits(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(xs), []any{1, 4, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(nth(1, xs), []any{19, 5}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(nth(2, xs), []any{21})) {
		return xaBeX64LeafUnframeExits(alTail(alTail(alTail(xs))), alCons([]any{21}, acc))
	} else {
		return xaBeX64LeafUnframeExits(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Remap the RA spill slot offsets of a clone body into the descriptor's private spill area: a slot `off` of the RA
// frame (header h) moves to `off + h - 8k - 8 * nsaves` below the callee-saved pushes and the raw-argument slots.
func xaBeX64LeafRemapSpills(xs any, delta any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		return xaBeX64LeafRemapSpills(
			alTail(xs),
			delta,
			alCons(func() any {
				if (alTruthy(xaBeX64LeafInP(op, []any{2, 95})) && alEqual(nth(2, ins), 5)) {
					return []any{op, nth(1, ins), 5, alWrap((nth(3, ins) + delta))}
				} else if (alTruthy(xaBeX64LeafInP(op, []any{3, 96})) && alEqual(nth(1, ins), 5)) {
					return []any{op, 5, alWrap((nth(2, ins) + delta)), nth(3, ins)}
				} else {
					return ins
				}
			}(), acc),
		)
	}
}

// x86-64 MIR clone of a unified leaf body (Sections 3.4-3.5): strip the provably dead entry checks, map labels, run
// the unreachable-MIR sweep (bailout jumps are exits), check every reachable instruction against the allowlist, and
// take the tier from the swept stream. Returns `#(body tier used-cs)` (body: clone instructions with plain `ret`s and
// jumps to the bailout label) or nil.
func xaBeX64LeafCloneU(uIr any, flbl any, cSym any, fixr any, win64P any, csP any, memP any, spillP any) any {
	ir := xaNormInsts(uIr)
	bail := xaBeLeafBailLbl(cSym)
	uf := func() any { if (pairp(ir) && alEqual(alHead(ir), []any{0, flbl})) { return xaBeX64LeafRaUnframe(xaBeX64LeafStripGs224(xaBeX64LeafStripDbg(alTail(ir), nil), nil)) }; return alSym("fail") }()
	body0 := func() any { if (alEq(uf, alSym("fail")) || ((!alTruthy(spillP)) && (alVecRef(uf, 2) > 0))) { return alSym("fail") }; return alVecRef(uf, 0) }()
	mo := func() any {
		if ((!(alEq(uf, alSym("fail")))) && (alVecRef(uf, 2) > 0)) {
			return []any{
				memP,
				alWrap((0 - alWrap((alVecRef(uf, 1) + alVecRef(uf, 2))))),
				alWrap((0 - alVecRef(uf, 1))),
			}
		} else {
			return memP
		}
	}()
	lm0 := func() any { if alEq(body0, alSym("fail")) { return alSym("fail") }; return xaBeX64LeafLabelMap(body0, flbl, alCat(".Llf_", alCat(cSym, "_")), map[any]any{}, map[any]any{}) }()
	lm := func() any { if (alEq(lm0, alSym("fail")) || alHas(lm0, bail)) { return alSym("fail") }; return alPut(lm0, bail, bail) }()
	tails := func() any { if alEq(lm, alSym("fail")) { return nil }; return alPut(xaBeX64LeafLabelTails(body0, map[any]any{}), bail, []any{[]any{21}}) }()
	sh := func() any { if (alEq(lm, alSym("fail")) || alTruthy(xaBeX64LeafRefsP(body0, flbl))) { return alSym("fail") }; return xaBeX64LeafStripHead(body0, fixr, nil, nil, tails) }()
	body := func() any { if alEq(sh, alSym("fail")) { return alSym("fail") }; return alTail(sh) }()
	blks := func() any { if alEq(body, alSym("fail")) { return nil }; return xaBeX64LeafSplit(body, flbl, nil, nil) }()
	seen := func() any {
		if alEq(body, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeX64LeafUReach(
				[]any{flbl},
				xaBeX64LeafBlkMap(blks, map[any]any{}),
				xaBeX64LeafNextMap(blks, map[any]any{}),
				lm,
				bail,
				map[any]any{},
			)
		}
	}()
	rmask := xaBeX64LeafRmask(win64P, csP)
	r := func() any {
		if alEq(seen, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeX64LeafUEmitBlks(
				blks,
				seen,
				alPut(lm, flbl, alCat(".Lleaf_", cSym)),
				rmask,
				win64P,
				mo,
				nil,
				0,
			)
		}
	}()
	fwd := func() any { if alEq(r, alSym("fail")) { return nil }; return reverse(alHead(r)) }()
	if ((!(alEq(r, alSym("fail")))) &&
		alTruthy(xaBeX64LeafEndsP(alHead(r))) &&
		((!alTruthy(alHead(sh))) ||
			alTruthy(xaBeX64LeafR11DeadP(
				fwd,
				11,
				alPut(xaBeX64LeafLabelTails(fwd, map[any]any{}), bail, []any{[]any{21}}),
				map[any]any{},
			)))) {
		return []any{
			fwd,
			func() any { if (xaBeLeafBailRefs(fwd, bail, 0) > 0) { return 2 }; return 1 }(),
			xaBeLeafUsedCs(
				func() any { if alTruthy(win64P) { return []any{3, 6, 7, 12, 13, 14, 15} }; return []any{3, 12, 13, 14, 15} }(),
				alTail(r),
				nil,
			),
			alVecRef(uf, 2),
			alVecRef(uf, 1),
		}
	} else {
		return nil
	}
}

// Unified x86-64 signature gate (Section 3.1): SysV <= 6 GPR + <= 8 XMM, Win64 <= 4 positional slots; C parameters
// i64/int/u64/c-ptr/i32/u32/bool/f64; C returns i64/int/u64/i32/u32/bool/void/f64.
func xaBeX64LeafUSigP(params any, retTy any, win64P any) any {
	return alAnd(
		xaBeX64LeafInP(retTy, []any{"i64", "int", "u64", "i32", "u32", "bool", "void", "f64"}),
		func() any {
			return xaBeX64LeafSigOkTdP(params, "i64", win64P, 0, 0)
		},
	)
}

// Framed-leaf RA target: the volatile set first, then the allowed callee-saved GPRs as allocatable scratch (the leaf
// template saves exactly the ones the body uses), rbp/rsp pinned; Win64 keeps xmm0..5 only.
func xaBeX64LeafRaTgtCs(win64P any) any {
	if alTruthy(win64P) {
		return xaAirRaMkTarget(
			"x86-64",
			nil,
			nil,
			[]any{"rax", "rcx", "rdx", "r8", "r9", "r10", "rbx", "rsi", "rdi", "r12", "r13", "r14", "r15"},
			[]any{"xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"},
			nil,
			[]any{"rbp", "rsp"},
			[]any{"r11"},
			8,
			[]any{"rcx", "rdx", "r8", "r9"},
			[]any{"rax", "rdx", "rcx", "r8"},
		)
	} else {
		return xaAirRaMkTarget(
			"x86-64",
			nil,
			nil,
			[]any{"rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "rbx", "r12", "r13", "r14", "r15"},
			[]any{
				"xmm0",
				"xmm1",
				"xmm2",
				"xmm3",
				"xmm4",
				"xmm5",
				"xmm6",
				"xmm7",
				"xmm8",
				"xmm9",
				"xmm10",
				"xmm11",
				"xmm12",
				"xmm13",
				"xmm14",
			},
			nil,
			[]any{"rbp", "rsp"},
			[]any{"r11", "xmm15"},
			8,
			[]any{"rdi", "rsi", "rdx", "rcx", "r8", "r9"},
			[]any{"rax", "rdx", "rcx", "r8"},
		)
	}
}

// Compile lfn under the explicit clone context of c-sym (Section 3.5) with RA target ra-tgt; the MIR list or nil
// (any compile error or `.rodata` cmod data declines).
func xaBeX64LeafUCompile(lfn any, flbl any, cSym any, raTgt any, td any) any {
	fm := alPut(map[any]any{}, xaAirFnName(lfn), []any{flbl, ""})
	cr := xaBeX64CompileFnRaSvTdNhr(
		lfn,
		fm,
		xaBeLeafCtxDataMap(cSym, nil),
		xaCmodNew(),
		nil,
		true,
		raTgt,
		map[any]any{},
		td,
		nil,
		nil,
	)
	if (alTruthy(xaAirErrP(cr)) || (!(xaCmodXcmdata(nth(1, alTail(cr))) == nil))) {
		return nil
	} else {
		return nth(0, alTail(cr))
	}
}

// XMM operand positions of a leaf MIR instruction: exactly the positions `xa-be-x64-leaf-mir-regs` checks with
// `xa-be-x64-leaf-xmms-ok-p` ('() for every other form, which that allowlist checks as GPR-only or rejects), or
// 'unknown for a non-instruction.
func xaBeX64LeafXmmPos(ins any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (!numberp(op)) {
		return alSym("unknown")
	} else if alTruthy(xaBeX64LeafInP(op, []any{95, 114, 79, 92, 196, 197})) {
		return []any{1}
	} else if alTruthy(xaBeX64LeafInP(op, []any{96, 115})) {
		return []any{3}
	} else if (op == 80) {
		return []any{2}
	} else if alTruthy(xaBeX64LeafInP(op, []any{83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195, 116, 117})) {
		return []any{1, 2}
	} else {
		return nil
	}
}

// Every XMM register the MIR names (a list), or 'unknown.
func xaBeX64LeafXmmUsed(mir any, acc any) any {
	if (mir == nil) {
		return acc
	} else {
		ps := xaBeX64LeafXmmPos(alHead(mir))
		if alEq(ps, alSym("unknown")) {
			return alSym("unknown")
		} else {
			return xaBeX64LeafXmmUsed(alTail(mir), xaBeX64LeafXmmAdd(alHead(mir), ps, acc))
		}
	}
}

func xaBeX64LeafXmmAdd(ins any, ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		x := nth(alHead(ps), ins)
		return xaBeX64LeafXmmAdd(
			ins,
			alTail(ps),
			func() any { if (numberp(x) && (!(alTruthy(xaBeX64LeafInP(x, acc))))) { return alCons(x, acc) }; return acc }(),
		)
	}
}

// True when some AIR instruction of f has an opcode in ops.
func xaBeLeafFnHasOpP(f any, ops any) any {
	return xaBeLeafHasOpBlks(xaAirFnBlocks(f), 0, ops)
}

func xaBeLeafHasOpBlks(bs any, i any, ops any) any {
	if (i >= xaAirVNblks(bs)) {
		return nil
	} else if alTruthy(xaBeLeafHasOpInsts(xaAirBlkInsts(xaAirVBlkAt(bs, i)), 0, ops)) {
		return true
	} else {
		return xaBeLeafHasOpBlks(bs, alWrap((i + 1)), ops)
	}
}

func xaBeLeafHasOpInsts(xs any, i any, ops any) any {
	if (i >= xaAirVNinsts(xs)) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(alStr(xaAirInstOp(xaAirVInstAt(xs, i))), ops)) {
		return true
	} else {
		return xaBeLeafHasOpInsts(xs, alWrap((i + 1)), ops)
	}
}

// Foreign-memory admission for the MIR allowlist (Section 3.3): the clone performs `l.load*`/`l.store*`/`l.memcpy`
// only through `l.i64.to.ptr` under the `ffi` capability, and some C parameter carries an address-capable
// representation tag (`tagged-56-ptr`, `tagged-61-signed`, `tagged-60-unsigned`, `raw-u64-mod`). Otherwise every
// memory instruction in the clone MIR fails closed.
func xaBeLeafMemOkP(lfn any, tags any) any {
	return alAnd(
		xaBeLeafFnHasOpP(lfn, []any{"l.i64.to.ptr"}),
		func() any {
			return alAnd(
				xaAirCapAllowedP(xaAirCapBit("ffi"), xaAirFnCaps(lfn)),
				func() any {
					return xaBeLeafAddrTagP(tags)
				},
			)
		},
	)
}

func xaBeLeafAddrTagP(tags any) any {
	if (tags == nil) {
		return nil
	} else if alTruthy(member(
		alHead(tags),
		[]any{"tagged-56-ptr", "tagged-61-signed", "tagged-60-unsigned", "raw-u64-mod"},
	)) {
		return true
	} else {
		return xaBeLeafAddrTagP(alTail(tags))
	}
}

// Clone the compiled body and run the independent MIR checks (prefix classification for Tier 2, division
// reaching-definition / reaching-flag proof with each division matched by its identity tag to the validator's
// per-division witness record in wits, the tagged entry registers fixr seeding the low3-zero proof): the clone result
// with every division identity tag stripped for encoding, or nil.
func xaBeX64LeafUCloneChecked(ir any, flbl any, cSym any, fixr any, win64P any, csP any, memP any, spillP any, wits any) any {
	r := func() any { if (ir == nil) { return nil }; return xaBeX64LeafCloneU(ir, flbl, cSym, fixr, win64P, csP, memP, spillP) }()
	if ((!(r == nil)) &&
		((alVecRef(r, 1) == 1) ||
			alTruthy(xaBeLeafPrefixOkP(xaAirListToVec(alVecRef(r, 0)), "x86-64", xaBeLeafBailLbl(cSym)))) &&
		alTruthy(xaBeX64LeafDivOkP(alVecRef(r, 0), wits, fixr))) {
		return []any{
			xaBeLeafStripDivTags(alVecRef(r, 0), nil),
			alVecRef(r, 1),
			alVecRef(r, 2),
			alVecRef(r, 3),
			alVecRef(r, 4),
		}
	} else {
		return nil
	}
}

// Unified x86-64 leaf of export d (target label flbl) for target td: `#(leaf-clone fast desc tier tags)` where fast
// is the complete `xa_lf_fast_<c-sym>` instruction list, or nil to keep the general trampoline. Register-only
// volatile allocation first; on a decline the framed callee-saved target with private RA spill slots, then the
// volatile target with spill slots; on Win64 then the same two with xmm4/xmm5 kept for XMM temporaries (Section 3.6).
// Win64 Tier 2 declines until the live RtlVirtualUnwind gate.
func xaBeX64LeafUTry(d any, flbl any, idx any, td any) any {
	params := xaFfiExpParams(d)
	retTy := alStr(xaFfiExpRet(d))
	cSym := xaFfiExpCSym(d)
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	hit := func() any { if (idx == nil) { return nil }; return alGet(idx, flbl) }()
	ok := alAnd(
		pairp(hit),
		func() any {
			return alAnd(
				xaBeX64LeafUSigP(params, retTy, win64P),
				func() any {
					return alEqual(stringDowncase(alStr(xaAirFnName(alHead(hit)))), stringDowncase(alStr(xaFfiExpAlienFn(d))))
				},
			)
		},
	)
	u := func() any {
		if alTruthy(ok) {
			return xaBeLeafUnboxAirWitsMod(
				alHead(hit),
				func() any { if alTruthy(xaBeLeafFnHasCallsP(alHead(hit))) { return xaBeLeafIdxFnMap(idx) }; return nil }(),
				params,
				retTy,
			)
		} else {
			return nil
		}
	}()
	if (u == nil) {
		return nil
	} else {
		lfn := nth(0, u)
		tags := nth(1, u)
		wits := nth(2, u)
		eps := xaBeLeafEntryParams(params, tags)
		fixr := xaBeX64LeafFixRegsTags(
			eps,
			func() any { if alTruthy(win64P) { return []any{1, 2, 8, 9} }; return []any{7, 6, 2, 1, 8, 9} }(),
			0,
			nil,
		)
		memP := xaBeLeafMemOkP(lfn, tags)
		r0 := xaBeX64LeafUCloneChecked(
			xaBeX64LeafUCompile(
				lfn,
				flbl,
				cSym,
				func() any { if alTruthy(win64P) { return xaBeX64LeafRaTgtWin64() }; return xaBeX64LeafRaTgtSysv() }(),
				td,
			),
			flbl,
			cSym,
			fixr,
			win64P,
			nil,
			memP,
			nil,
			wits,
		)
		r1 := func() any {
			if (r0 == nil) {
				return xaBeX64LeafUCloneChecked(
					xaBeX64LeafUCompile(lfn, flbl, cSym, xaBeX64LeafRaTgtCs(win64P), td),
					flbl,
					cSym,
					fixr,
					win64P,
					true,
					memP,
					true,
					wits,
				)
			} else {
				return r0
			}
		}()
		r2 := func() any {
			if (r1 == nil) {
				return xaBeX64LeafUCloneChecked(
					xaBeX64LeafUCompile(
						lfn,
						flbl,
						cSym,
						func() any { if alTruthy(win64P) { return xaBeX64LeafRaTgtWin64() }; return xaBeX64LeafRaTgtSysv() }(),
						td,
					),
					flbl,
					cSym,
					fixr,
					win64P,
					nil,
					memP,
					true,
					wits,
				)
			} else {
				return r1
			}
		}()
		r := r2
		if ((r == nil) || (alTruthy(win64P) && (alVecRef(r, 1) == 2))) {
			return nil
		} else {
			return xaBeX64LeafUAssemble(cSym, params, r, td, tags)
		}
	}
}

// Build the descriptor and the `xa_lf_fast_<c-sym>` body from a checked clone result r, then run the final-stream
// structural check; `#(leaf-clone fast desc tier tags)` or nil.
func xaBeX64LeafUAssemble(cSym any, params any, r any, td any, tags any) any {
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	abi := func() any { if alTruthy(win64P) { return "win64" }; return "sysv" }()
	tier := alVecRef(r, 1)
	rawP := (tier == 2)
	eps := xaBeLeafEntryParams(params, tags)
	args := xaBeX64LeafArgRegs(params, win64P, 0, 0, 0, nil)
	desc := xaBeX64LeafMkDesc(abi, alVecRef(r, 2), rawP, args, alVecRef(r, 3))
	delta := alWrap((alVecRef(r, 4) - alWrap((8 * alWrap((xaListLen(alVecRef(r, 2)) + xaListLen(xaBeLeafDescSaves(desc))))))))
	pack := func() any { if alTruthy(rawP) { return reverse(xaBeX64LeafTagArgsTd(eps, 0, 0, 0, win64P, nil)) }; return nil }()
	fast := xaBeX64LeafFastBody(cSym, xaBeX64LeafRemapSpills(alVecRef(r, 0), delta, nil), desc, tier, pack)
	if (alTruthy(xaBeLeafDescOkP(desc, tier)) && alTruthy(xaBeX64LeafFinalOkP(fast, desc, tier, cSym))) {
		return []any{alSym("leaf-clone"), fast, desc, tier, tags}
	} else {
		return nil
	}
}

// Final-stream structural check of `xa_lf_fast_<c-sym>` (Section 3.6): the exact prologue for a framed body, every
// `ret` and the bailout `jmp xa_lf_slow_<c-sym>` IMMEDIATELY preceded by the exact epilogue (zero instructions in
// between), the bailout label defined exactly once iff Tier 2 and named only by in-clone branches, no stack probe
// (op 182), no branch to an undefined label, and nothing but the frame code touching rsp/rbp (the allowlist already
// excluded both from the clone body).
func xaBeX64LeafFinalOkP(fast any, d any, tier any, cSym any) any {
	code := xaAirListToVec(fast)
	lbls := xaBeLeafMirLabels(code, 0, 0, map[any]any{})
	bail := xaBeLeafBailLbl(cSym)
	slow := xaBeLeafSlowLbl(cSym)
	pro := func() any { if alTruthy(xaBeLeafDescFramedP(d)) { return xaBeX64LeafPrologue(d) }; return nil }()
	epiN := alWrap((xaListLen(xaBeLeafDescCs(d)) + func() any { if (xaBeLeafDescN(d) > 0) { return 2 }; return 1 }()))
	return alAnd(
		alEqual(alVecRef(code, 0), []any{0, xaBeLeafFastLbl(cSym)}),
		func() any {
			return alAnd(
				xaBeLeafMirCapOkP(fast, 0),
				func() any {
					return alAnd(
						xaBeLeafPrefixEqP(code, 1, pro),
						func() any {
							return alAnd(
								func() any { if (tier == 2) { return alHas(lbls, bail) }; return (!(alHas(lbls, bail))) }(),
								func() any {
									return xaBeX64LeafFinalScan(code, 0, lbls, d, epiN, bail, slow)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Section 6.3 per-export MIR cap (Sol R1 C4): the complete `xa_lf_fast_<c-sym>` body AFTER frame expansion (prologue,
// Tier-2 raw saves and packing, clone, epilogues, bailout stub) holds at most 2048 MIR instructions, labels excluded
// (alignment padding counts). Separate from the 2048-byte RA spill bound.
func xaBeLeafMirMax() any {
	return 2048
}

func xaBeLeafMirCapOkP(fast any, n any) any {
	if (n > xaBeLeafMirMax()) {
		return nil
	} else if (fast == nil) {
		return true
	} else if (pairp(alHead(fast)) &&
		(alEqual(alHead(alHead(fast)), 0) || alEq(alHead(alHead(fast)), alSym("lbl")))) {
		return xaBeLeafMirCapOkP(alTail(fast), n)
	} else {
		return xaBeLeafMirCapOkP(alTail(fast), alWrap((n + 1)))
	}
}

// True when the instructions of code from index i begin with the list xs.
func xaBeLeafPrefixEqP(code any, i any, xs any) any {
	if (xs == nil) {
		return true
	} else if (i >= alLen(code)) {
		return nil
	} else if alEqual(alVecRef(code, i), alHead(xs)) {
		return xaBeLeafPrefixEqP(code, alWrap((i + 1)), alTail(xs))
	} else {
		return nil
	}
}

// Walk the fast body: branches resolve to defined labels (or the slow symbol from the stub), no op 182, and each
// `ret` / `jmp slow` of a framed body sits right after the exact epilogue of length epi-n.
func xaBeX64LeafFinalScan(code any, i any, lbls any, d any, epiN any, bail any, slow any) any {
	if (i >= alLen(code)) {
		return true
	} else {
		ins := alVecRef(code, i)
		op := alHead(ins)
		l := xaBeLeafMirBrLbl(ins, "x86-64")
		return alAnd(
			(!(alEqual(op, 182))),
			func() any {
				return alAnd(
					((l == nil) || alHas(lbls, l) || (alEqual(l, slow) && alEqual(op, 7))),
					func() any {
						return alAnd(
							func() any {
								if (alTruthy(xaBeLeafDescFramedP(d)) && (alEqual(op, 21) || (alEqual(op, 7) && alEqual(l, slow)))) {
									return alAnd(
										(i >= epiN),
										func() any {
											return alAnd(
												xaBeLeafPrefixEqP(code, alWrap((i - epiN)), xaBeX64LeafEpilogue(d, ins)),
												func() any {
													return xaBeX64LeafEpiIndepP(
														code,
														alWrap((i - 1)),
														xaBeX64LeafCodePushes(code, 3, nil),
														xaBeX64LeafCodeAlloc(code),
													)
												},
											)
										},
									)
								} else {
									return (!(alEqual(op, 7) && alEqual(l, slow)))
								}
							}(),
							func() any {
								return xaBeX64LeafFinalScan(code, alWrap((i + 1)), lbls, d, epiN, bail, slow)
							},
						)
					},
				)
			},
		)
	}
}

// Assemble the three-symbol x86-64 leaf of export c-sym (Section 3.6): `c-sym` (frameless guard: the RIP-relative
// `rt_lib_init_state` load first, then each per-tag entry check ending in its own flag-setting op and `jne
// xa_lf_slow_<c-sym>`, so an argument that fails its entry check leaves after that check alone (the Section 6.3
// forced-slow no-regression rule), then `init_state ^ 1`, `rt_lib_err_active`, and the `rt_lib_init_errbuf` byte OR-ed
// into r11 with the final `jne`; the checks use r11/r10/rax/r9 (r9 only on SysV) and never touch an argument register;
// Tier 1 then packs the arguments), `xa_lf_fast_<c-sym>` (the clone record's fast body), and `xa_lf_slow_<c-sym>` (the
// general trampoline), contiguous and in that order.
func xaBeX64LeafEmitTramp3(cSym any, alienFn any, params any, retTy any, onErr any, cl any, td any, tags any) any {
	eps := xaBeLeafEntryParams(params, tags)
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	tcR15P := alAnd((!(td == nil)), func() any { return xaTgtTcR15P(td) })
	lSlow := xaBeLeafSlowLbl(cSym)
	rawP := xaBeLeafDescRawP(alVecRef(cl, 2))
	slow0 := func() any { if alTruthy(win64P) { return xaBeX64EmitExportCTrampWin64Err(cSym, alienFn, params, retTy, onErr) }; return xaBeX64EmitExportCTrampSysvV2Err(cSym, alienFn, params, retTy, tcR15P, onErr) }()
	g0 := func() any {
		__th_1 := []any{[]any{0, cSym}}
		return alCons([]any{16, 11, "rt_lib_init_state"}, __th_1)
	}()
	ga := xaAppendFast(xaBeX64LeafGEarly(xaBeX64LeafChkArgsTd(eps, win64P, nil), lSlow, nil), g0)
	g1 := func() any {
		__th_1 := ga
		__th_2 := alCons([]any{33, 11, 1}, __th_1)
		__th_3 := alCons([]any{16, 0, "rt_lib_err_active"}, __th_2)
		__th_4 := alCons([]any{25, 11, 0}, __th_3)
		__th_5 := alCons([]any{16, 10, "rt_lib_init_errbuf"}, __th_4)
		__th_6 := alCons([]any{31, 10, 255}, __th_5)
		__th_7 := alCons([]any{25, 11, 10}, __th_6)
		return alCons([]any{5, "ne", lSlow}, __th_7)
	}()
	g2 := func() any { if alTruthy(rawP) { return g1 }; return xaBeX64LeafTagArgsTd(eps, 0, 0, 0, win64P, g1) }()
	if alEqual(alHead(slow0), []any{0, cSym}) {
		return xaRevPrepend(
			g2,
			xaAppendFast(alVecRef(cl, 1), alCons([]any{51}, alCons([]any{0, lSlow}, alTail(slow0)))),
		)
	} else {
		panic(alCat("xa-be-x64-leaf-emit-tramp3: general trampoline must start at its C symbol: ", cSym))
	}
}

// The reversed entry-check stream rcode with every check's final `or r11, rax` / `or r11, r9` (each check's result is
// zero iff its argument passes, and the op before it sets ZF from that result: `shr`, or the `xor` of the 61-bit
// round trip) replaced by `jne slow`, in the same reversed order.
func xaBeX64LeafGEarly(rcode any, slow any, acc any) any {
	if (rcode == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(rcode), []any{25, 11, 0}) || alEqual(alHead(rcode), []any{25, 11, 9})) {
		return xaBeX64LeafGEarly(alTail(rcode), slow, alCons([]any{5, "ne", slow}, acc))
	} else {
		return xaBeX64LeafGEarly(alTail(rcode), slow, alCons(alHead(rcode), acc))
	}
}

// True when fn names a framed leaf fast body (`xa_lf_fast_*`).
func xaObjX64LeafFastP(fn any) any {
	return alAnd(
		stringp(fn),
		func() any {
			return alAnd((alLen(fn) > 11), func() any { return stringEqAt(fn, 0, "xa_lf_fast_") })
		},
	)
}

// True when the reversed unwind op list holds an 8-byte alloc (a `push imm`, op 20, in the prologue).
func xaObjX64UnwHasAllocP(ops any) any {
	if (ops == nil) {
		return nil
	} else if alEq(alHead(alHead(ops)), alSym("alloc")) {
		return true
	} else {
		return xaObjX64UnwHasAllocP(alTail(ops))
	}
}

// Close an rbp frame at its first non-push instruction ins (ending at prolog offset rel): for an `xa_lf_fast_*`
// leaf whose prologue holds no `push imm` and whose first non-push is `sub rsp, N` (N > 0), the record is exactly
// `PUSH_NONVOL rbp`, `PUSH_NONVOL <cs_1..k>`, `ALLOC N` with the prolog ending after `sub rsp, N`, a fixed
// RSP-relative frame (FrameRegister = 0) and NO `SET_FPREG` (rsp never moves between prolog and epilogue); every other
// frame (and a leaf with N = 0) keeps `xa-obj-x64-unw-fp-close`. Returns `(prolog-end . reversed-ops)`.
func xaObjX64LeafUnwClose(fn any, ins any, ops any, pro any, rel any, nk any) any {
	if (alTruthy(xaObjX64LeafFastP(fn)) &&
		alEqual(alHead(ins), 12) &&
		alEqual(nth(1, ins), 4) &&
		numberp(nth(2, ins)) &&
		(nth(2, ins) > 0) &&
		((nth(2, ins) & 7) == 0) &&
		(!alTruthy(xaObjX64UnwHasAllocP(ops)))) {
		return alCons(rel, alCons([]any{alSym("alloc"), rel, nth(2, ins)}, ops))
	} else {
		return alCons(pro, xaObjX64UnwFpClose(fn, ops, pro, nk))
	}
}

// Pushes `(r ...)` of a framed fast body read back from its code (after `push rbp; mov rbp, rsp`, from index i).
func xaBeX64LeafCodePushes(code any, i any, acc any) any {
	if ((i < alLen(code)) && alEqual(alHead(alVecRef(code, i)), 18)) {
		return xaBeX64LeafCodePushes(code, alWrap((i + 1)), alCons(nth(1, alVecRef(code, i)), acc))
	} else {
		return acc
	}
}

// The `sub rsp, N` allocation of a framed fast body read back from its code (0 when absent).
func xaBeX64LeafCodeAlloc(code any) any {
	return xaBeX64LeafCodeAllocAt(code, alWrap((3 + xaListLen(xaBeX64LeafCodePushes(code, 3, nil)))))
}

func xaBeX64LeafCodeAllocAt(code any, i any) any {
	ins := func() any { if (i < alLen(code)) { return alVecRef(code, i) }; return nil }()
	if (pairp(ins) && alEqual(alHead(ins), 12) && alEqual(nth(1, ins), 4)) {
		return nth(2, ins)
	} else {
		return 0
	}
}

// Independent epilogue check ending at index p (the instruction right before `ret` / `jmp slow`): `pop rbp`, then the
// pops of rpushes (the pushes in reverse push order, last pushed first, as read from the prologue), then
// `add rsp, alloc` when the prologue allocated.
func xaBeX64LeafEpiIndepP(code any, p any, rpushes any, alloc any) any {
	return alAnd(
		(p >= 0),
		func() any {
			return alAnd(
				alEqual(alVecRef(code, p), []any{19, 5}),
				func() any {
					return xaBeX64LeafEpiPopsP(code, alWrap((p - 1)), reverse(rpushes), alloc)
				},
			)
		},
	)
}

func xaBeX64LeafEpiPopsP(code any, p any, pushes any, alloc any) any {
	if (pushes == nil) {
		return ((alloc == 0) || ((p >= 0) && alEqual(alVecRef(code, p), []any{11, 4, alloc})))
	} else if ((p >= 0) && alEqual(alVecRef(code, p), []any{19, alHead(pushes)})) {
		return xaBeX64LeafEpiPopsP(code, alWrap((p - 1)), alTail(pushes), alloc)
	} else {
		return nil
	}
}

