// [Alien pure view (go) | 88 fns, 0 structs | 0 effectful]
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

// Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
// of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
func xaBeLeafUbStep(ref any, step any) any {
	rnd := nth(0, step)
	rule := nth(1, step)
	a := nth(2, step)
	b := nth(3, step)
	ref0 := func() any { if (rnd > alGet(ref, "round")) { return xaBeLeafRwDirty(alPut(ref, "round", rnd)) }; return ref }()
	if (rnd < alGet(ref, "round")) {
		return alSym("fail")
	} else if alEq(rule, alSym("r0")) {
		return xaBeLeafRwR0(ref0, a)
	} else if alEq(rule, alSym("r1")) {
		return xaBeLeafRwR1(ref0, a)
	} else if alEq(rule, alSym("r2")) {
		return xaBeLeafRwR2(ref0, a)
	} else if alEq(rule, alSym("r2z")) {
		return xaBeLeafRwR2z(ref0, a)
	} else if alEq(rule, alSym("r3")) {
		return xaBeLeafRwR3(ref0, a)
	} else if alEq(rule, alSym("r3w")) {
		return xaBeLeafRwR3w(ref0, a)
	} else if alEq(rule, alSym("r5")) {
		return xaBeLeafRwR5(ref0, a)
	} else if alEq(rule, alSym("r5u")) {
		return xaBeLeafRwR5u(ref0, a)
	} else if alEq(rule, alSym("r5f")) {
		return xaBeLeafRwR5f(ref0)
	} else if alEq(rule, alSym("r6")) {
		return xaBeLeafRwR6(ref0, a)
	} else if alEq(rule, alSym("r6final")) {
		return xaBeLeafRwR6Final(ref0)
	} else if alEq(rule, alSym("r7")) {
		return xaBeLeafRwR7(ref0, a)
	} else if alEq(rule, alSym("r7b")) {
		return xaBeLeafRwR7b(ref0)
	} else if alEq(rule, alSym("r8")) {
		return xaBeLeafRwR8(ref0, a)
	} else if alEq(rule, alSym("r9")) {
		return xaBeLeafRwR9(ref0, a)
	} else if alEq(rule, alSym("r10")) {
		return xaBeLeafRwR10(ref0, a)
	} else if alEq(rule, alSym("r10p")) {
		return xaBeLeafRwR10p(ref0, a, b)
	} else if alEq(rule, alSym("r11u")) {
		return xaBeLeafRwR11U64(ref0, a)
	} else if alEq(rule, alSym("r11b")) {
		return xaBeLeafRwR11Bool(ref0, a)
	} else if alEq(rule, alSym("r11bj")) {
		return xaBeLeafRwR11BoolJoint(ref0)
	} else if alEq(rule, alSym("r11f")) {
		return xaBeLeafRwR11F64(ref0)
	} else {
		return alSym("fail")
	}
}

// Search state `(ref script-rev applied-p)`: try step; on success record it.
func xaBeLeafUbTry(s any, step any) any {
	r := xaBeLeafUbStep(nth(0, s), step)
	if alEq(r, alSym("fail")) {
		return s
	} else {
		return []any{r, alCons(step, nth(1, s)), true}
	}
}

// Try `(rnd rule x)` for every x of xs.
func xaBeLeafUbTryEach(s any, rnd any, rule any, xs any) any {
	if (xs == nil) {
		return s
	} else {
		return xaBeLeafUbTryEach(xaBeLeafUbTry(s, []any{rnd, rule, alHead(xs)}), rnd, rule, alTail(xs))
	}
}

// Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates).
func xaBeLeafUbSharedCold(ref any, ns any) any {
	return xaBeLeafUbSharedColdAcc(ref, ns, nil)
}

func xaBeLeafUbSharedColdAcc(ref any, ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if (alTruthy(xaBeLeafRwColdP(xaBeLeafRwBlk(ref, alHead(ns)))) &&
		(xaListLen(xaBeLeafRwRefsTo(ref, alHead(ns))) >= 2)) {
		return xaBeLeafUbSharedColdAcc(ref, alTail(ns), alCons(alHead(ns), acc))
	} else {
		return xaBeLeafUbSharedColdAcc(ref, alTail(ns), acc)
	}
}

// Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks.
func xaBeLeafUbBlksByTop(ref any, ns any, top any) any {
	return xaBeLeafUbBlksByTopAcc(ref, ns, top, nil)
}

func xaBeLeafUbBlksByTopAcc(ref any, ns any, top any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if alEqual(xaBeLeafRwTop(xaBeLeafRwBlk(ref, alHead(ns))), top) {
		return xaBeLeafUbBlksByTopAcc(ref, alTail(ns), top, alCons(alHead(ns), acc))
	} else {
		return xaBeLeafUbBlksByTopAcc(ref, alTail(ns), top, acc)
	}
}

func xaBeLeafUbBailCands(ref any, ns any) any {
	return xaBeLeafUbBailCandsAcc(ref, ns, nil)
}

func xaBeLeafUbBailCandsAcc(ref any, ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if alTruthy(func() any {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		return alAnd(
			(!alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)))),
			func() any {
				return alOr(xaBeLeafRwColdP(b), func() any { return alEqual(xaBeLeafRwTop(b), "trap") })
			},
		)
	}()) {
		return xaBeLeafUbBailCandsAcc(ref, alTail(ns), alCons(alHead(ns), acc))
	} else {
		return xaBeLeafUbBailCandsAcc(ref, alTail(ns), acc)
	}
}

// Destinations of every `val` select (R7 candidates) and every division (R9 candidates).
func xaBeLeafUbInstsWhere(ref any, ns any, ops any, ty any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbInstsWhere(
			ref,
			alTail(ns),
			ops,
			ty,
			xaBeLeafUbIw(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), ops, ty, acc),
		)
	}
}

func xaBeLeafUbIw(is any, ops any, ty any, acc any) any {
	if (is == nil) {
		return acc
	} else if (alTruthy(member(xaBeLeafRwOp(alHead(is)), ops)) &&
		((ty == nil) || alEqual(xaBeLeafRwDty(alHead(is)), ty))) {
		return xaBeLeafUbIw(alTail(is), ops, ty, alCons(xaBeLeafRwD0(alHead(is)), acc))
	} else {
		return xaBeLeafUbIw(alTail(is), ops, ty, acc)
	}
}

// Unused parameters `(blk . j)` of non-entry blocks (R10 all-edge prune candidates), highest index first.
func xaBeLeafUbDeadParams(ref any, ns any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		return xaBeLeafUbDeadParams(
			ref,
			alTail(ns),
			xaBeLeafUbDp(ref, alHead(ns), xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(ns))), 0, acc),
		)
	}
}

func xaBeLeafUbDp(ref any, bn any, ps any, j any, acc any) any {
	if (ps == nil) {
		return acc
	} else if (xaBeLeafRwNuses(ref, alHead(alHead(ps))) == 0) {
		return xaBeLeafUbDp(ref, bn, alTail(ps), alWrap((j + 1)), alCons(alCons(bn, j), acc))
	} else {
		return xaBeLeafUbDp(ref, bn, alTail(ps), alWrap((j + 1)), acc)
	}
}

func xaBeLeafUbTryDps(s any, rnd any, dps any) any {
	if (dps == nil) {
		return s
	} else {
		return xaBeLeafUbTryDps(
			xaBeLeafUbTry(s, []any{rnd, alSym("r10p"), alHead(alHead(dps)), alTail(alHead(dps))}),
			rnd,
			alTail(dps),
		)
	}
}

// R10 to a fixpoint over every dead pure instruction.
func xaBeLeafUbDce(s any, rnd any, fuel any) any {
	s1 := xaBeLeafUbTryEach(
		[]any{nth(0, s), nth(1, s), nil},
		rnd,
		alSym("r10"),
		reverse(xaBeLeafRwAllDsts(nth(0, s))),
	)
	if ((!(alTruthy(nth(2, s1)))) || (fuel <= 0)) {
		return []any{nth(0, s1), nth(1, s1), alOr(nth(2, s), func() any { return nth(2, s1) })}
	} else {
		return xaBeLeafUbDce([]any{nth(0, s1), nth(1, s1), true}, rnd, alWrap((fuel - 1)))
	}
}

// Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
// and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
func xaBeLeafUbPhase0(s any) any {
	ref := nth(0, s)
	s1 := xaBeLeafUbTryEach(s, 0, alSym("r0"), xaBeLeafUbSharedCold(ref, alGet(ref, "order")))
	s2 := xaBeLeafUbCarriers(s1, alGet(nth(0, s1), "params"))
	s2b := func() any { if pairp(xaBeLeafRwPendingBool(nth(0, s2), alGet(nth(0, s2), "params"))) { return xaBeLeafUbTry(s2, []any{0, alSym("r11bj")}) }; return s2 }()
	s3 := func() any { if pairp(xaBeLeafRwPendingF64(nth(0, s2b), alGet(nth(0, s2b), "params"))) { return xaBeLeafUbTry(s2b, []any{0, alSym("r11f")}) }; return s2b }()
	s4 := xaBeLeafUbTryEach(
		s3,
		0,
		alSym("r2"),
		xaBeLeafUbBlksByTop(nth(0, s3), alGet(nth(0, s3), "order"), "br"),
	)
	s4z := xaBeLeafUbTryEach(
		s4,
		0,
		alSym("r2z"),
		xaBeLeafUbInstsWhere(nth(0, s4), alGet(nth(0, s4), "order"), []any{"l.zext"}, "i64", nil),
	)
	return xaBeLeafUbTry(s4z, []any{0, alSym("r5f")})
}

func xaBeLeafUbCarriers(s any, ps any) any {
	if (ps == nil) {
		return s
	} else {
		pn := alHead(alHead(ps))
		tg := alGet(alGet(nth(0, s), "tags"), pn)
		return xaBeLeafUbCarriers(
			func() any {
				if alEqual(tg, "val-bool-pending") {
					return xaBeLeafUbTry(s, []any{0, alSym("r11b"), pn})
				} else if (alEqual(tg, "tagged-60-unsigned") || alEqual(tg, "tagged-61-signed")) {
					return xaBeLeafUbTry(s, []any{0, alSym("r11u"), pn})
				} else {
					return s
				}
			}(),
			alTail(ps),
		)
	}
}

// One Step 3e round r: fold proven-constant branches (prune), collapse wide reads and wide writes, return boxes and
// fixnum-range u64/i64 boxes, booleans (single select and closed networks), fresh f64 boxes, delete dead code, then
// rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
func xaBeLeafUbRound(s any, r any) any {
	s0 := []any{nth(0, s), nth(1, s), nil}
	s1 := xaBeLeafUbTryEach(
		s0,
		r,
		alSym("r1"),
		xaBeLeafUbBlksByTop(nth(0, s0), alGet(nth(0, s0), "order"), "br"),
	)
	s2 := xaBeLeafUbTryEach(s1, r, alSym("r3"), alGet(nth(0, s1), "order"))
	s2w := xaBeLeafUbTryEach(s2, r, alSym("r3w"), alGet(nth(0, s2), "order"))
	s3 := xaBeLeafUbTryEach(
		s2w,
		r,
		alSym("r5"),
		xaBeLeafUbBlksByTop(nth(0, s2w), alGet(nth(0, s2w), "order"), "ret"),
	)
	s3u := xaBeLeafUbTryEach(
		s3,
		r,
		alSym("r5u"),
		xaBeLeafUbInstsWhere(nth(0, s3), alGet(nth(0, s3), "order"), []any{"call.rt"}, "val", nil),
	)
	s4 := xaBeLeafUbTryEach(
		s3u,
		r,
		alSym("r7"),
		xaBeLeafUbInstsWhere(nth(0, s3u), alGet(nth(0, s3u), "order"), []any{"l.select"}, "val", nil),
	)
	s4b := xaBeLeafUbTry(s4, []any{r, alSym("r7b")})
	s5 := xaBeLeafUbTry(s4b, []any{r, alSym("r5f")})
	s6 := xaBeLeafUbDce(s5, r, 64)
	s7 := xaBeLeafUbTryDps(
		s6,
		r,
		xaBeLeafUbDeadParams(nth(0, s6), alTail(alGet(nth(0, s6), "order")), nil),
	)
	s8 := xaBeLeafUbTryEach(
		s7,
		r,
		alSym("r8"),
		xaBeLeafUbBailCands(nth(0, s7), alGet(nth(0, s7), "order")),
	)
	return s8
}

// Iterate Step 3e rounds until no block changes (the CFG only shrinks, so at most one round per edge plus slack).
func xaBeLeafUbRounds(s any, r any, cap_2 any) any {
	s1 := xaBeLeafUbRound(s, r)
	if ((!(alTruthy(nth(2, s1)))) || (r >= cap_2)) {
		return alCons(s1, r)
	} else {
		return xaBeLeafUbRounds(s1, alWrap((r + 1)), cap_2)
	}
}

// Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type,
// `u32` stripping / witnessed `nz`, and dead-code removal.
func xaBeLeafUbFinish(s any, f any) any {
	s1 := xaBeLeafUbTryEach(
		[]any{nth(0, s), nth(1, s), nil},
		f,
		alSym("r6"),
		xaBeLeafUbBlksByTop(nth(0, s), alGet(nth(0, s), "order"), "ret"),
	)
	s2 := xaBeLeafUbTry(s1, []any{f, alSym("r6final")})
	s3 := xaBeLeafUbTryEach(
		s2,
		f,
		alSym("r9"),
		xaBeLeafUbInstsWhere(
			nth(0, s2),
			alGet(nth(0, s2), "order"),
			[]any{"l.sdiv", "l.srem", "l.udiv", "l.urem"},
			nil,
			nil,
		),
	)
	s4 := xaBeLeafUbDce(s3, f, 64)
	return xaBeLeafUbTryDps(
		s4,
		f,
		xaBeLeafUbDeadParams(nth(0, s4), alTail(alGet(nth(0, s4), "order")), nil),
	)
}

// Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
// memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
func xaBeLeafUbOpOkP(op any) any {
	return alOr(
		xaBeX64LeafAirOpOkP(op),
		func() any {
			return xaBeX64LeafInP(
				op,
				[]any{
					"l.fadd",
					"l.fsub",
					"l.fmul",
					"l.fdiv",
					"l.fsqrt",
					"l.fmin",
					"l.fmax",
					"l.fcmp",
					"l.cvt.f64.i64",
					"l.bitcast",
					"l.i64.to.ptr",
					"l.load",
					"l.loadx",
					"l.store",
					"l.storex",
					"l.memcpy",
					"l.cvt.f64.f32",
					"l.cvt.f32.f64",
					"l.umulh",
					"l.mulh",
					"l.add.c",
					"l.sub.c",
					"l.add.ovf",
					"l.sub.ovf",
					"l.mul.ovf",
					"l.sdiv",
					"l.srem",
					"l.udiv",
					"l.urem",
				},
			)
		},
	)
}

// True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`).
func xaBeLeafUbPtrP(ref any, o any) any {
	return (!(xaBeLeafRwDop(ref, xaBeLeafRwVname(o), "l.i64.to.ptr") == nil))
}

// Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
// bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
// `"u32"` on a division; overflow/division destinations `i64`.
func xaBeLeafUbInstOkP(ref any, i any) any {
	op := xaBeLeafRwOp(i)
	a0 := xaBeLeafRwArg(i, 0)
	as := xaAirInstArgs(i)
	return alAnd(
		xaBeLeafUbOpOkP(op),
		func() any {
			return func() any {
				if alEqual(op, "h.const") {
					return alAnd(
						alEqual(xaBeLeafRwDty(i), "val"),
						func() any {
							return alAnd(
								pairp(a0),
								func() any {
									return alAnd(alEq(alHead(a0), alSym("imm-i")), func() any { return xaBeLeafIvFixP(nth(1, a0)) })
								},
							)
						},
					)
				} else if (alEqual(op, "l.load") ||
					alEqual(op, "l.loadx") ||
					alEqual(op, "l.store") ||
					alEqual(op, "l.storex")) {
					return alAnd(
						pairp(a0),
						func() any {
							return alAnd(
								alEq(alHead(a0), alSym("imm-type")),
								func() any {
									return alAnd(
										member(alStr(nth(1, a0)), []any{"i8", "i16", "i32", "i64", "f32", "f64"}),
										func() any {
											return xaBeLeafUbPtrP(ref, xaBeLeafRwArg(i, 1))
										},
									)
								},
							)
						},
					)
				} else if alEqual(op, "l.memcpy") {
					return alAnd(
						(xaListLen(as) == 3),
						func() any {
							return alAnd(
								xaBeLeafUbPtrP(ref, nth(0, as)),
								func() any {
									return alAnd(
										xaBeLeafUbPtrP(ref, nth(1, as)),
										func() any {
											return (pairp(nth(2, as)) &&
												alEq(alHead(nth(2, as)), alSym("imm-i")) &&
												(nth(1, nth(2, as)) >= 0) &&
												(nth(1, nth(2, as)) <= 64))
										},
									)
								},
							)
						},
					)
				} else if alEqual(op, "l.i64.to.ptr") {
					c := xaAirVGetAttr(xaAirInstAttrs(i), "cap")
					return alAnd(c, func() any { return alEqual(alStr(alTail(c)), "ffi") })
				} else if alTruthy(xaBeX64LeafInP(op, []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})) {
					return (alEqual(xaBeLeafRwDty(i), "i64") && (xaAirVGetAttr(xaAirInstAttrs(i), "u32") == nil))
				} else {
					return true
				}
			}()
		},
	)
}

// Every instruction of every block satisfies its obligation.
func xaBeLeafUbInstsOkP(ref any, ns any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaBeLeafUbIsOkP(ref, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return xaBeLeafUbInstsOkP(ref, alTail(ns))
	} else {
		return nil
	}
}

func xaBeLeafUbIsOkP(ref any, is any) any {
	if (is == nil) {
		return true
	} else if alTruthy(xaBeLeafUbInstOkP(ref, alHead(is))) {
		return xaBeLeafUbIsOkP(ref, alTail(is))
	} else {
		return nil
	}
}

// Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
// `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
func xaBeLeafUbTermsOkP(ref any, ns any, tch any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(func() any {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		op := xaBeLeafRwTop(b)
		return alOr(
			member(op, []any{"jump", "br", "switch", "ret"}),
			func() any {
				return alAnd(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)), func() any { return (!(alHas(tch, alHead(ns)))) })
			},
		)
	}()) {
		return xaBeLeafUbTermsOkP(ref, alTail(ns), tch)
	} else {
		return nil
	}
}

// Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
// `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
func xaBeLeafUbValsFxP(ref any, an any, ns any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaBeLeafUbBlkValsFxP(ref, an, alHead(ns))) {
		return xaBeLeafUbValsFxP(ref, an, alTail(ns))
	} else {
		return nil
	}
}

func xaBeLeafUbBlkValsFxP(ref any, an any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	return alAnd(
		xaBeLeafUbNamesFxP(an, bn, xaBeLeafUbValNames(xaBeLeafRbParams(b), nil)),
		func() any {
			return xaBeLeafUbNamesFxP(an, bn, xaBeLeafUbValDsts(xaBeLeafRbInsts(b), nil))
		},
	)
}

func xaBeLeafUbValNames(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else if alEqual(alStr(xaAirVParamType(alHead(ps))), "val") {
		return xaBeLeafUbValNames(alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaBeLeafUbValNames(alTail(ps), acc)
	}
}

func xaBeLeafUbValDsts(is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		return xaBeLeafUbValDsts(alTail(is), xaBeLeafUbValNames(xaAirInstDsts(alHead(is)), acc))
	}
}

func xaBeLeafUbNamesFxP(an any, bn any, ns any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaBeLeafIvZ(xaBeLeafRwAv(an, bn, []any{alSym("var"), alHead(ns)}))) {
		return xaBeLeafUbNamesFxP(an, bn, alTail(ns))
	} else {
		return nil
	}
}

// Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
// `i64` for `raw-u64-mod`/`raw-bool`, `f64` for `raw-f64`.
func xaBeLeafUbTagsOkP(ref any, ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(func() any {
		tg := alGet(alGet(ref, "tags"), alHead(alHead(ps)))
		ty := alStr(xaAirVParamType(alHead(ps)))
		if alTruthy(member(
			tg,
			[]any{"tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"},
		)) {
			return alEqual(ty, "val")
		} else if alTruthy(member(tg, []any{"raw-u64-mod", "raw-bool"})) {
			return alEqual(ty, "i64")
		} else if alEqual(tg, "raw-f64") {
			return alEqual(ty, "f64")
		} else {
			return nil
		}
	}()) {
		return xaBeLeafUbTagsOkP(ref, alTail(ps))
	} else {
		return nil
	}
}

// True when ref contains a `(trap "leaf_bail")`.
func xaBeLeafUbHasBailP(ref any, ns any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return true
	} else {
		return xaBeLeafUbHasBailP(ref, alTail(ns))
	}
}

// True when some instruction of ref is `l.i64.to.ptr`.
func xaBeLeafUbHasI2pP(ref any) any {
	return pairp(xaBeLeafUbInstsWhere(ref, alGet(ref, "order"), []any{"l.i64.to.ptr"}, nil, nil))
}

// Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
// tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
// return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
func xaBeLeafUbFinalOkP(ref any) any {
	ra := xaBeLeafRwAn(ref)
	ref1 := alHead(ra)
	an := alTail(ra)
	ns := alGet(ref1, "order")
	return alAnd(
		(!(alEq(an, alSym("fail")))),
		func() any {
			return alAnd(
				xaBeLeafUbTagsOkP(ref1, alGet(ref1, "params")),
				func() any {
					return alAnd(
						alEqual(alGet(ref1, "rets"), []any{xaBeLeafRwUniformRet(alGet(ref1, "cret"))}),
						func() any {
							return alAnd(
								xaBeLeafUbInstsOkP(ref1, ns),
								func() any {
									return alAnd(
										xaBeLeafUbTermsOkP(ref1, ns, xaBeLeafRwTouched(ref1)),
										func() any {
											return alAnd(
												xaBeLeafUbValsFxP(ref1, an, ns),
												func() any {
													return alOr(
														(!alTruthy(xaBeLeafUbHasI2pP(ref1))),
														func() any {
															return xaAirCapAllowedP(
																xaAirCapBit("ffi"),
																func() any {
																	c := alGet(ref1, "caps")
																	if (c == nil) {
																		return 0
																	} else {
																		return c
																	}
																}(),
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

// Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`).
func xaBeLeafUbUsedEff(f any) any {
	blks := xaAirFnBlocks(f)
	res := xaAirVCapsEffBlks(
		blks,
		0,
		xaAirVNblks(blks),
		nil,
		xaAirFnCaps(f),
		map[any]any{},
		xaAirFnName(f),
		0,
		nil,
	)
	cfg := xaBeLeafIvCfg(f)
	rpo := func() any { if alEq(cfg, alSym("fail")) { return nil }; return xaBeLeafIvRpo(cfg) }()
	pos := xaBeLeafIvRpoPos(rpo, 0, map[any]any{})
	loopP := alAnd((!(alEq(cfg, alSym("fail")))), func() any { return xaBeLeafUbRetreatP(cfg, rpo, pos) })
	return (alHead(res) | func() any { if (alTruthy(loopP) && (xaAirVHasAttrP(xaAirFnAttrs(f), "total") == nil)) { return 64 }; return 0 }())
}

func xaBeLeafUbRetreatP(cfg any, rpo any, pos any) any {
	if (rpo == nil) {
		return nil
	} else if alTruthy(xaBeLeafUbRetreatRs(xaBeLeafIvSuccs(cfg, alHead(rpo)), alHead(rpo), pos)) {
		return true
	} else {
		return xaBeLeafUbRetreatP(cfg, alTail(rpo), pos)
	}
}

func xaBeLeafUbRetreatRs(rs any, b any, pos any) any {
	if (rs == nil) {
		return nil
	} else if (alGet(pos, nth(1, alHead(rs))) <= alGet(pos, b)) {
		return true
	} else {
		return xaBeLeafUbRetreatRs(alTail(rs), b, pos)
	}
}

// Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
// `"no-tc"` / `"noguard"`.
func xaBeLeafUbMkUnpriv(ref any) any {
	f0 := xaBeLeafRwToFn(ref)
	ue := xaBeLeafUbUsedEff(f0)
	return xaAirMkFn(
		xaAirFnName(f0),
		xaAirFnParams(f0),
		xaAirFnRets(f0),
		ue,
		xaAirFnCaps(f0),
		xaAirFnBlocks(f0),
		xaAirFnValtbl(f0),
		xaAirFnValord(f0),
		xaAirFnBlkidx(f0),
		xaAirFnAttrs(f0),
	)
}

// Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded).
func xaBeLeafUbInstKey(i any) any {
	return []any{xaAirInstDsts(i), alStr(xaAirInstOp(i)), xaAirInstArgs(i), xaAirInstAttrs(i)}
}

func xaBeLeafUbTermKey(tm any) any {
	return []any{alStr(xaAirTermOp(tm)), xaAirTermArgs(tm)}
}

func xaBeLeafUbInstsKey(is any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeLeafUbInstsKey(is, alWrap((i + 1)), n, alCons(xaBeLeafUbInstKey(xaAirVInstAt(is, i)), acc))
	}
}

func xaBeLeafUbBlkKey(b any) any {
	return []any{
		xaAirBlkName(b),
		xaAirBlkParams(b),
		xaBeLeafUbInstsKey(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b)), nil),
		xaBeLeafUbTermKey(xaAirBlkTerm(b)),
		xaAirBlkAttrs(b),
	}
}

func xaBeLeafUbBlksKey(bs any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeLeafUbBlksKey(bs, alWrap((i + 1)), n, alCons(xaBeLeafUbBlkKey(xaAirVBlkAt(bs, i)), acc))
	}
}

// Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
// every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
func xaBeLeafUbFnEqualP(a any, b any) any {
	return alAnd(
		alEqual(alStr(xaAirFnName(a)), alStr(xaAirFnName(b))),
		func() any {
			return alAnd(
				alEqual(xaAirFnParams(a), xaAirFnParams(b)),
				func() any {
					return alAnd(
						alEqual(xaAirFnRets(a), xaAirFnRets(b)),
						func() any {
							return alAnd(
								alEqual(xaAirFnAttrs(a), xaAirFnAttrs(b)),
								func() any {
									return alAnd(
										alEqual(xaAirFnEffects(a), xaAirFnEffects(b)),
										func() any {
											return alAnd(
												alEqual(xaAirFnCaps(a), xaAirFnCaps(b)),
												func() any {
													return func() any {
														ba := xaAirFnBlocks(a)
														bb := xaAirFnBlocks(b)
														return ((xaAirVNblks(ba) == xaAirVNblks(bb)) &&
															alEqual(xaBeLeafUbBlksKey(ba, 0, xaAirVNblks(ba), nil), xaBeLeafUbBlksKey(bb, 0, xaAirVNblks(bb), nil)))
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
		},
	)
}

// Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions.
func xaBeLeafUbEffects(is any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := xaAirVInstAt(is, i)
		return xaBeLeafUbEffects(
			is,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(xaBeLeafRwEffectOpP(xaBeLeafRwOp(ins))) { return alCons(alCons(xaBeLeafRwOp(ins), xaBeLeafRwD0(ins)), acc) }; return acc }(),
		)
	}
}

// Origin of clone block name bn in fn-pre through the replay log: itself, or the shared cold block it was split from
// (with the copy suffix); nil for a fresh R6 block.
func xaBeLeafUbOrigin(log any, bn any) any {
	if (log == nil) {
		return alCons(bn, "")
	} else if (alEq(nth(0, alHead(log)), alSym("r0")) &&
		pairp(nth(2, alHead(log))) &&
		alTruthy(member(bn, nth(2, alHead(log))))) {
		return alCons(nth(1, alHead(log)), alSub(bn, alLen(nth(1, alHead(log))), alLen(bn)))
	} else if (alEq(nth(0, alHead(log)), alSym("r0")) &&
		alEqual(nth(1, alHead(log)), bn) &&
		alEq(nth(2, alHead(log)), alSym("bail"))) {
		return nil
	} else if (alEq(nth(0, alHead(log)), alSym("r6ok")) && alEqual(nth(1, alHead(log)), bn)) {
		return nil
	} else {
		return xaBeLeafUbOrigin(alTail(log), bn)
	}
}

// Deleted `(op . dst)` effects of block bn recorded in the log (by any footprint), and whether R8 replaced its body.
func xaBeLeafUbDeleted(log any, bn any, acc any) any {
	if (log == nil) {
		return acc
	} else if (pairp(alHead(log)) && (xaListLen(alHead(log)) == 4) && alEqual(nth(1, alHead(log)), bn)) {
		return xaBeLeafUbDeleted(
			alTail(log),
			bn,
			alCons(alCons(nth(3, alHead(log)), nth(2, alHead(log))), acc),
		)
	} else {
		return xaBeLeafUbDeleted(alTail(log), bn, acc)
	}
}

func xaBeLeafUbR8P(log any, bn any) any {
	if (log == nil) {
		return nil
	} else if (alEq(nth(0, alHead(log)), alSym("r8")) && alEqual(nth(1, alHead(log)), bn)) {
		return true
	} else {
		return xaBeLeafUbR8P(alTail(log), bn)
	}
}

// Remove from effect list es every `(op . dst)` whose dst (suffixed) was deleted; a destination-less effect (a store)
// consumes one logged `(op . nil)` deletion of the same block, in order (a multiset, never a wildcard).
func xaBeLeafUbMinusDels(es any, dels any, sfx any) any {
	return xaBeLeafUbMinusDelsAcc(es, dels, sfx, nil)
}

func xaBeLeafUbMinusDelsAcc(es any, dels any, sfx any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else if (alTruthy(alTail(alHead(es))) &&
		alTruthy(member(alCons(alHead(alHead(es)), alCat(alTail(alHead(es)), sfx)), dels))) {
		return xaBeLeafUbMinusDelsAcc(alTail(es), dels, sfx, acc)
	} else if ((alTail(alHead(es)) == nil) && alTruthy(member(alCons(alHead(alHead(es)), nil), dels))) {
		return xaBeLeafUbMinusDelsAcc(
			alTail(es),
			xaBeLeafRwListRm(dels, alCons(alHead(alHead(es)), nil)),
			sfx,
			acc,
		)
	} else {
		return xaBeLeafUbMinusDelsAcc(
			alTail(es),
			dels,
			sfx,
			alCons(alCons(alHead(alHead(es)), func() any { if alTruthy(alTail(alHead(es))) { return alCat(alTail(alHead(es)), sfx) }; return nil }()), acc),
		)
	}
}

// Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: for every surviving
// clone block, the fn-pre effects of its origin block minus exactly the logged footprint deletions equal the clone
// block's effects in the same order (an R8 bailout block keeps none); a deleted, duplicated, or reordered effect
// rejects.
func xaBeLeafUbEffectsOkP(fnPre any, lfn any, log any) any {
	pb := xaBeLeafUbBlkIndex(xaAirFnBlocks(fnPre), 0, map[any]any{})
	lb := xaAirFnBlocks(lfn)
	return xaBeLeafUbEffectsBlks(pb, lb, 0, xaAirVNblks(lb), log)
}

func xaBeLeafUbBlkIndex(bs any, i any, m any) any {
	if (i >= xaAirVNblks(bs)) {
		return m
	} else {
		return xaBeLeafUbBlkIndex(
			bs,
			alWrap((i + 1)),
			alPut(m, xaAirBlkName(xaAirVBlkAt(bs, i)), xaAirVBlkAt(bs, i)),
		)
	}
}

func xaBeLeafUbEffectsBlks(pb any, lb any, i any, n any, log any) any {
	if (i >= n) {
		return true
	} else {
		b := xaAirVBlkAt(lb, i)
		bn := xaAirBlkName(b)
		o := xaBeLeafUbOrigin(log, bn)
		le := xaBeLeafUbEffects(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b)), nil)
		return alAnd(
			func() any {
				if (o == nil) {
					return (le == nil)
				} else if (!(alHas(pb, alHead(o)))) {
					return nil
				} else if alTruthy(xaBeLeafUbR8P(log, bn)) {
					return alAnd((le == nil), func() any { return xaBeLeafRwBailTermP(xaAirBlkTerm(b)) })
				} else {
					p := alGet(pb, alHead(o))
					pe := xaBeLeafUbEffects(xaAirBlkInsts(p), 0, xaAirVNinsts(xaAirBlkInsts(p)), nil)
					return alEqual(xaBeLeafUbMinusDels(pe, xaBeLeafUbDeleted(log, bn, nil), alTail(o)), le)
				}
			}(),
			func() any {
				return xaBeLeafUbEffectsBlks(pb, lb, alWrap((i + 1)), n, log)
			},
		)
	}
}

// True when the log records the removal of fn-pre block bn (pruned unreachable, or deleted by an R3/R4 footprint).
func xaBeLeafUbRemovedP(log any, bn any) any {
	if (log == nil) {
		return nil
	} else if (alEq(nth(0, alHead(log)), alSym("prune")) && alEqual(nth(1, alHead(log)), bn)) {
		return true
	} else if (alEq(nth(0, alHead(log)), alSym("r0")) &&
		alEqual(nth(1, alHead(log)), bn) &&
		pairp(nth(2, alHead(log)))) {
		return true
	} else {
		return xaBeLeafUbRemovedP(alTail(log), bn)
	}
}

// Exit accounting (Section 3.4 (b)): every `ret` / `trap` exit block of fn-pre appears in the clone in the same block
// (a `ret` stays a `ret`, or becomes the `br` of its R6 range check; a `trap` becomes an R8 `(trap "leaf_bail")`), or
// the log proves its block removed; the clone never gains an exit the replay does not explain.
func xaBeLeafUbExitsOkP(fnPre any, lfn any, log any) any {
	return xaBeLeafUbExitsBlks(
		xaAirFnBlocks(fnPre),
		0,
		xaBeLeafUbBlkIndex(xaAirFnBlocks(lfn), 0, map[any]any{}),
		log,
	)
}

func xaBeLeafUbExitsBlks(bs any, i any, lm any, log any) any {
	if (i >= xaAirVNblks(bs)) {
		return true
	} else {
		b := xaAirVBlkAt(bs, i)
		bn := xaAirBlkName(b)
		op := alStr(xaAirTermOp(xaAirBlkTerm(b)))
		c := func() any { if alHas(lm, bn) { return alGet(lm, bn) }; return nil }()
		cop := func() any { if alTruthy(c) { return alStr(xaAirTermOp(xaAirBlkTerm(c))) }; return "" }()
		return alAnd(
			func() any {
				if (!(alEqual(op, "ret") || alEqual(op, "trap"))) {
					return true
				} else if (c == nil) {
					return alOr(xaBeLeafUbRemovedP(log, bn), func() any { return xaBeLeafUbR0SplitP(log, bn) })
				} else if alEqual(op, "ret") {
					return (alEqual(cop, "ret") || alEqual(cop, "br"))
				} else {
					return alAnd(
						xaBeLeafRwBailTermP(xaAirBlkTerm(c)),
						func() any {
							return alOr(xaBeLeafUbR8P(log, bn), func() any { return xaBeLeafRwBailTermP(xaAirBlkTerm(b)) })
						},
					)
				}
			}(),
			func() any {
				return xaBeLeafUbExitsBlks(bs, alWrap((i + 1)), lm, log)
			},
		)
	}
}

// True when bn was split by R0 (its exits live on in the copies, each checked through its own origin).
func xaBeLeafUbR0SplitP(log any, bn any) any {
	if (log == nil) {
		return nil
	} else if (alEq(nth(0, alHead(log)), alSym("r0")) &&
		alEqual(nth(1, alHead(log)), bn) &&
		pairp(nth(2, alHead(log)))) {
		return true
	} else {
		return xaBeLeafUbR0SplitP(alTail(log), bn)
	}
}

// Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove.
func xaBeLeafUbReplay(ref any, steps any) any {
	if (steps == nil) {
		return ref
	} else {
		r := xaBeLeafUbStep(ref, alHead(steps))
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbReplay(r, alTail(steps))
		}
	}
}

// The translation validator: both functions within the Section 6.3 size caps, then replay the untrusted ordered script
// from `ref := fn-pre` through the checked appliers, re-derive every final obligation on `ref`, require
// `ref == lfn-unpriv` EXACTLY (lfn-unpriv carrying neither `"no-tc"` nor `"noguard"`), the recomputed `used-eff` within
// `fn-pre`'s effects (plus `trap | noreturn` with a bailout), and the independent ordered effect accounting. Returns t
// or nil.
func xaBeLeafUbVerifyFn(fnPre any, lfnUnpriv any, cps any, cret any, script any) any {
	return (!(xaBeLeafUbVerifyFnRef(fnPre, lfnUnpriv, cps, cret, script) == nil))
}

// The translation validator returning its final replay state `ref` (whose re-derived division witnesses the MIR
// verifiers consume), or nil.
func xaBeLeafUbVerifyFnRef(fnPre any, lfnUnpriv any, cps any, cret any, script any) any {
	ref := func() any { if (alTruthy(xaBeLeafUbSizeOkP(fnPre)) && alTruthy(xaBeLeafUbSizeOkP(lfnUnpriv))) { return xaBeLeafUbReplay(xaBeLeafRwOfFn(fnPre, cps, cret), script) }; return alSym("fail") }()
	if ((!(alEq(ref, alSym("fail")))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(lfnUnpriv), "no-tc")))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(lfnUnpriv), "noguard")))) &&
		alTruthy(xaBeLeafUbFinalOkP(ref)) &&
		alTruthy(func() any {
			rf := xaBeLeafUbMkUnpriv(ref)
			de := func() any {
				e := xaAirFnEffects(fnPre)
				if (e == nil) {
					return 0
				} else {
					return e
				}
			}()
			allow := (de | func() any { if alTruthy(xaBeLeafUbHasBailP(ref, alGet(ref, "order"))) { return 288 }; return 0 }())
			ue := xaAirFnEffects(rf)
			return alAnd(
				((ue & allow) == ue),
				func() any {
					return alAnd(
						xaBeLeafUbFnEqualP(rf, lfnUnpriv),
						func() any {
							return alAnd(
								xaBeLeafUbEffectsOkP(fnPre, lfnUnpriv, alGet(ref, "log")),
								func() any {
									return xaBeLeafUbExitsOkP(fnPre, lfnUnpriv, alGet(ref, "log"))
								},
							)
						},
					)
				},
			)
		}())) {
		return ref
	} else {
		return nil
	}
}

// Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
// division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
// with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
// division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
// expected copy-chain shape).
func xaBeLeafUbWits(f any, nz any) any {
	return xaBeLeafUbWitsB(
		xaAirFnBlocks(f),
		0,
		func() any { if (nz == nil) { return map[any]any{} }; return nz }(),
		nil,
	)
}

func xaBeLeafUbWitsB(bs any, i any, nz any, acc any) any {
	if (i >= xaAirVNblks(bs)) {
		return reverse(acc)
	} else {
		return xaBeLeafUbWitsB(
			bs,
			alWrap((i + 1)),
			nz,
			xaBeLeafUbWitsIs(xaAirBlkInsts(xaAirVBlkAt(bs, i)), 0, nz, acc),
		)
	}
}

func xaBeLeafUbWitsIs(is any, k any, nz any, acc any) any {
	if (k >= xaAirVNinsts(is)) {
		return acc
	} else {
		ins := xaAirVInstAt(is, k)
		d := xaBeLeafRwD0(ins)
		return xaBeLeafUbWitsIs(
			is,
			alWrap((k + 1)),
			nz,
			func() any { if alTruthy(xaBeX64LeafInP(xaBeLeafRwOp(ins), []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})) { return alCons(alCons(d, func() any { if (alTruthy(d) && alHas(nz, d) && pairp(alGet(nz, d))) { return alGet(nz, d) }; return alCons(alSym("none"), nil) }()), acc) }; return acc }(),
		)
	}
}

// Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with the given `allow-leaf-bail-p`.
func xaBeLeafUbVerifyAirP(f any, allowLeafBailP any) any {
	return alHead(xaAirVVerifyFnOpts2(
		f,
		nil,
		alPut(map[any]any{}, xaAirFnName(f), f),
		map[any]any{},
		nil,
		allowLeafBailP,
	))
}

// Section 6.3 per-export clone caps (Sol R1 C4): at most 96 blocks and 640 AIR-L instructions (terminators excluded),
// enforced on `fn-pre` at admission and on both `fn-pre` and `lfn-unpriv` by the replay validator.
func xaBeLeafUbMaxBlks() any {
	return 96
}

func xaBeLeafUbMaxInsts() any {
	return 640
}

func xaBeLeafUbNinsts(bs any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeLeafUbNinsts(
			bs,
			alWrap((i + 1)),
			n,
			alWrap((acc + xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(bs, i))))),
		)
	}
}

func xaBeLeafUbSizeOkP(f any) any {
	bs := xaAirFnBlocks(f)
	nb := xaAirVNblks(bs)
	return ((nb <= xaBeLeafUbMaxBlks()) && (xaBeLeafUbNinsts(bs, 0, nb, 0) <= xaBeLeafUbMaxInsts()))
}

// True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1).
func xaBeLeafUbSigP(cps any, cret any) any {
	return alAnd(
		xaBeX64LeafInP(cret, []any{"i64", "int", "u64", "i32", "u32", "bool", "void", "f64"}),
		func() any {
			return xaBeLeafUbCpsOkP(cps)
		},
	)
}

func xaBeLeafUbCpsOkP(cps any) any {
	if (cps == nil) {
		return true
	} else if alTruthy(xaBeX64LeafInP(
		xaBeX64ParamFty(alHead(cps)),
		[]any{"i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64"},
	)) {
		return xaBeLeafUbCpsOkP(alTail(cps))
	} else {
		return nil
	}
}

// Run the unboxer search on fn-pre: `(lfn-unpriv script ref)` or nil.
func xaBeLeafUbSearch(fnPre any, cps any, cret any) any {
	ref0 := xaBeLeafRwOfFn(fnPre, cps, cret)
	s0 := xaBeLeafUbPhase0([]any{ref0, nil, nil})
	rr := xaBeLeafUbRounds(s0, 1, alWrap((xaListLen(alGet(nth(0, s0), "order")) + 8)))
	s1 := xaBeLeafUbFinish(alHead(rr), alWrap((alTail(rr) + 1)))
	ref := nth(0, s1)
	if alTruthy(xaBeLeafUbFinalOkP(ref)) {
		return []any{xaBeLeafUbMkUnpriv(ref), reverse(nth(1, s1)), ref}
	} else {
		return nil
	}
}

// Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) for export fn with C parameters cps and C return cret:
// returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
// witnesses re-derived by the validator's replay, or nil to decline cleanly.
func xaBeLeafUnify(fn any, cps any, cret any) any {
	if ((!(alTruthy(xaBeLeafUbSigP(cps, cret)))) ||
		(!(xaListLen(xaAirFnParams(fn)) == xaListLen(cps))) ||
		(!alTruthy(xaBeLeafUbSizeOkP(fn))) ||
		(!(alTruthy(xaBeLeafUbVerifyAirP(fn, nil))))) {
		return nil
	} else {
		sr := xaBeLeafUbSearch(fn, cps, cret)
		vref := func() any { if (alTruthy(sr) && alTruthy(xaBeLeafUbVerifyAirP(nth(0, sr), true))) { return xaBeLeafUbVerifyFnRef(fn, nth(0, sr), cps, cret, nth(1, sr)) }; return nil }()
		if (vref == nil) {
			return nil
		} else {
			u := nth(0, sr)
			lfn := xaAirMkFn(
				xaAirFnName(u),
				xaAirFnParams(u),
				xaAirFnRets(u),
				xaAirFnEffects(u),
				xaAirFnCaps(u),
				xaAirFnBlocks(u),
				xaAirFnValtbl(u),
				xaAirFnValord(u),
				xaAirFnBlkidx(u),
				xaAppendFast(xaAirFnAttrs(u), []any{"no-tc", "noguard"}),
			)
			if alTruthy(xaBeLeafUbAttrsDeltaP(lfn, u)) {
				return []any{lfn, u, nth(1, sr), alGet(vref, "tags"), xaBeLeafUbWits(u, alGet(vref, "nz"))}
			} else {
				return nil
			}
		}
	}
}

// `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else.
func xaBeLeafUbAttrsDeltaP(lfn any, u any) any {
	return (alEqual(xaAirFnAttrs(lfn), xaAppendFast(xaAirFnAttrs(u), []any{"no-tc", "noguard"})) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(u), "no-tc")))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(u), "noguard")))) &&
		alEqual(xaAirFnParams(lfn), xaAirFnParams(u)) &&
		alEqual(xaAirFnRets(lfn), xaAirFnRets(u)) &&
		alEq(xaAirFnBlocks(lfn), xaAirFnBlocks(u)) &&
		alEqual(xaAirFnEffects(lfn), xaAirFnEffects(u)) &&
		alEqual(xaAirFnCaps(lfn), xaAirFnCaps(u)))
}

// True when AIR function f contains a `(trap "leaf_bail")` terminator.
func xaBeLeafFnHasBailP(f any) any {
	return xaBeLeafFnBailBlks(xaAirFnBlocks(f), 0)
}

func xaBeLeafFnBailBlks(bs any, i any) any {
	if (i >= xaAirVNblks(bs)) {
		return nil
	} else if alTruthy(xaBeLeafRwBailTermP(xaAirBlkTerm(xaAirVBlkAt(bs, i)))) {
		return true
	} else {
		return xaBeLeafFnBailBlks(bs, alWrap((i + 1)))
	}
}

// Representation tags of the C parameters in order, from the unified result's tag map.
func xaBeLeafUbTagList(fps any, m any) any {
	return xaBeLeafUbTagListAcc(fps, m, nil)
}

func xaBeLeafUbTagListAcc(fps any, m any, acc any) any {
	if (fps == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbTagListAcc(alTail(fps), m, alCons(alGet(m, xaAirVParamName(alHead(fps))), acc))
	}
}

// Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil.
func xaBeLeafUnboxAirTags(fn any, params any, retTy any) any {
	r := xaBeLeafUnify(fn, params, retTy)
	if (r == nil) {
		return nil
	} else {
		return alCons(nth(0, r), xaBeLeafUbTagList(xaAirFnParams(fn), nth(3, r)))
	}
}

// Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2): when fn contains direct
// module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre` first, then runs Step 3-4.
func xaBeLeafUnifyMod(fn any, fnMap any, cps any, cret any) any {
	fnPre := xaBeLeafSpliceHelpers(fn, fnMap)
	if (fnPre == nil) {
		return nil
	} else {
		return xaBeLeafUnify(fnPre, cps, cret)
	}
}

// Backend entry of the unified clone drivers with optional helper splicing: `(lfn tags wits)` or nil.
func xaBeLeafUnboxAirWitsMod(fn any, fnMap any, params any, retTy any) any {
	r := xaBeLeafUnifyMod(fn, fnMap, params, retTy)
	if (r == nil) {
		return nil
	} else {
		return []any{nth(0, r), xaBeLeafUbTagList(xaAirFnParams(fn), nth(3, r)), nth(4, r)}
	}
}

// Backend entry of the unified clone drivers: `(lfn tags wits)` (tags in C parameter order, wits the validator's
// per-division witnesses in AIR order for the MIR division check), or nil.
func xaBeLeafUnboxAirWits(fn any, params any, retTy any) any {
	return xaBeLeafUnboxAirWitsMod(fn, nil, params, retTy)
}

// Backend entry: the verified unified clone `lfn` of export fn (with exactly `("no-tc" "noguard")`), or nil.
func xaBeLeafUnboxAir(fn any, params any, retTy any) any {
	r := xaBeLeafUnboxAirTags(fn, params, retTy)
	if (r == nil) {
		return nil
	} else {
		return alHead(r)
	}
}

// True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
func xaBeLeafLegacyTagsP(tags any) any {
	if (tags == nil) {
		return true
	} else if alTruthy(member(
		alHead(tags),
		[]any{"tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64"},
	)) {
		return xaBeLeafLegacyTagsP(alTail(tags))
	} else {
		return nil
	}
}

// Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
// register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`);
// every other parameter keeps its C type.
func xaBeLeafEntryParams(params any, tags any) any {
	return xaBeLeafEntryParamsAcc(params, tags, nil)
}

func xaBeLeafEntryParamsAcc(params any, tags any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		tg := func() any { if pairp(tags) { return alHead(tags) }; return nil }()
		nm := func() any { if pairp(alHead(params)) { return alHead(alHead(params)) }; return "p" }()
		return xaBeLeafEntryParamsAcc(
			alTail(params),
			func() any { if pairp(tags) { return alTail(tags) }; return nil }(),
			alCons(func() any {
				if alEqual(tg, "raw-u64-mod") {
					return alCons(nm, "leaf-raw64")
				} else if alEqual(tg, "raw-bool") {
					return alCons(nm, "leaf-rawbool")
				} else if alEqual(tg, "tagged-56-ptr") {
					return alCons(nm, "leaf-ptr56")
				} else {
					return alHead(params)
				}
			}(), acc),
		)
	}
}

// True when entry-packed parameter type fty holds a tagged fixnum after packing.
func xaBeLeafTaggedFtyP(fty any) any {
	return alOr(xaBeX64LeafIntFtyP(fty), func() any { return alEqual(fty, "leaf-ptr56") })
}

// MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`.
func xaBeLeafCloneRetTy(lfn any) any {
	if alEqual(xaAirFnRets(lfn), []any{"f64"}) {
		return "f64"
	} else {
		return "raw"
	}
}

