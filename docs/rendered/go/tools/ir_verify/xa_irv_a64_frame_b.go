// [Alien pure view (go) | 151 fns, 0 structs | 0 effectful]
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
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alApply(fn any, args any) any { _ = args; return fn }
func alValues(xs ...any) []any { return xs }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Post-step hook of the AArch64 step (xav-a64-step-inst) on its post-state `nst`: a dead scratch spill
// (xav-a64-dead-spill-p) marks its stack word (eslots bit 4), a call-clobbered-dead own-stack spill marks
// its stack word (eslots bit 8), and handler/call MV delivery facts advance (xav-a64-hdlv-post). A call leaves x16/x17
// as dead scratch and, when `mv-en` holds and `[x28 + 224]` was clean before the call (`flags` bit 4), seeds `hdlv`
// `DLV` + `FRESH` for any dead `x1..x7` lanes so a verified multi-value receive cascade can revive them.
func xavA64StepPost(ins []any, st []any, nst []any, mvEn bool) []any {
	op := alHead(ins)
	if ((alAt(st, 31) == 0) &&
		(!(alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("bl"), alSym("blr"), alSym("str-x"), alSym("stur-x"), alSym("stp-off"), alSym("stp-pre"), alSym("ldr-x"), alSym("ldur-x"):
				return true
			default:
				return nil
			}
		}())))) {
		return nst
	} else {
		n0 := func() any {
			if (alAt(st, 33) == 0) {
				return nst
			} else if alTruthy(xavA64CdStpPreP(ins)) {
				return xavA64MarkCdStp(ins, st, nst)
			} else if alTruthy(xavA64CdOwnSpillP(ins, st)) {
				return xavA64MarkCdOwn(ins, st, nst)
			} else {
				return nst
			}
		}()
		n1 := func() any {
			if alTruthy(xavA64DeadSpillP(ins, st)) {
				_, boff := xavA64StkBaseOff(xavI2(ins), st)
				w := alWrap((boff + xavI3(ins)))
				return alPut(n0, 23, alPut(alAt(n0, 23), w, (alMapGetOr(alAt(n0, 23), w, 0) | 4)))
			} else {
				return n0
			}
		}()
		n2 := xavA64HdlvPost(ins, st, n1)
		if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
			cd7 := func() any { if (alTruthy(mvEn) && (!((alAt(st, 20) & 16) == 0))) { return (alAt(n2, 33) & 254) }; return 0 }()
			h0 := (alAt(n2, 31) | xavA64DeadBits(196608))
			h1 := func() any { if (cd7 == 0) { return h0 }; return ((cd7 | 256) | (h0 & (2251799813685247 ^ -1))) }()
			return alNarrow[[]any](alPut(alPut(n2, 16, (alAt(n2, 16) | 196608)), 31, h1))
		} else {
			return n2
		}
	}
}

// Handler delivery facts (state slot 31, `hdlv`), set at a catch-handler entry (xav-a64-hdl-hdlv) or after a cleared
// multi-value call (xav-a64-step-post) and only weakened afterwards: bits 1..7 (DLV) the dead lanes x1..x7 still as
// left; 256 (FRESH) the multi-value count [x28 + 216] and marker [x28 + 224] unchanged; 512 (MKOK) the entry marker
// proven equal to x29 on this path; 1024 (EQM) the flags hold `entry marker == x29`; 2048 (GTV) the flags satisfy
// `gt` only when the entry marker equals x29 and the entry count exceeds J (bits 12..14); bits 15..32 x0..x17 holding
// the entry marker; bits 33..50 x0..x17 holding the entry count; bits 51..58 the dead scratch registers
// (xav-a64-dead-m, xav-a64-hdlv-dead).
func xavA64HdlvPost(ins []any, st []any, nst []any) []any {
	h := alAt(st, 31)
	if ((h == 0) && (!(alEq(alHead(ins), alSym("ldr-x")))) && (!(alEq(alHead(ins), alSym("ldur-x"))))) {
		return nst
	} else {
		hl := func() any { if (alTruthy(alAt(nst, 1)) && alTruthy(alAt(nst, 2)) && (alAt(st, 3) == alAt(nst, 3))) { return (h & 2251799813685247) }; return 0 }()
		n2 := alPut(nst, 31, (func() any { if (hl == 0) { return 0 }; return xavA64HdlvNext(ins, st, hl) }() | xavA64HdlvDead(ins, st, h)))
		if ((!(hl == 0)) && alTruthy(xavA64HdlvReviveP(ins, st, hl))) {
			d := xavI1(ins)
			clr := (xavBit(xavI1(ins)) ^ 2147483647)
			return alNarrow[[]any](alPut(alPut(alPut(n2, 16, (alAt(n2, 16) & clr)), 33, (alAt(n2, 33) & clr)), 22, func() any { if alTruthy(xavA64EligRegP(xavI3(ins), alAt(st, 22))) { return (alAt(n2, 22) | xavBit(d)) }; return alAt(n2, 22) }()))
		} else {
			return n2
		}
	}
}

// Dead scratch bits (hdlv 51..58) after `ins` from facts `h`: a write retires its registers, while a copy of a dead
// register or a whole-word reload of a marked dead stack word (eslots bit 4) at or above sp into x8 or x11..x17 makes
// the destination dead (a stale word below sp keeps its mark but grants no spill permission).
// local
func xavA64HdlvDead(ins []any, st []any, h int64) int64 {
	op := alHead(ins)
	dm := xavA64DeadM(h)
	d := (dm & (xavA64GprWriteMask(ins) ^ -1))
	rd := func() any {
		if ((alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x")) || alEq(op, alSym("mov-rr"))) &&
			alTruthy(fixnump(xavI1(ins)))) {
			return xavI1(ins)
		} else {
			return -1
		}
	}()
	return xavA64DeadBits(
		func() any {
			if (!((rd >= 0) && (rd < 18) && alTruthy(fixnump(xavI2(ins))))) {
				return d
			} else if alEq(op, alSym("mov-rr")) {
				if ((xavI2(ins) < 18) && (!((dm & xavBit(xavI2(ins))) == 0))) {
					return (d | xavBit(rd))
				} else {
					return d
				}
			} else if (!alTruthy(fixnump(xavI3(ins)))) {
				return d
			} else {
				isStk, boff := xavA64StkBaseOff(xavI2(ins), st)
				w := alWrap((boff + xavI3(ins)))
				if (alTruthy(isStk) && (w >= alAt(st, 0)) && ((alMapGetOr(alAt(st, 23), w, 0) & 4) == 4)) {
					return (d | xavBit(rd))
				} else {
					return d
				}
			}
		}(),
	)
}

// Handler delivery facts of a CFG join of states `a` and `b` (xav-a64-st-merge): the lane, count and flag facts hold
// only when they hold on both edges (AND), and a register stays dead scratch when it is an unknown-offset pointer on an
// edge and, on each edge, either dead scratch or no frame, stack, TC or catch pointer at all.
func xavA64HdlvMerge(a []any, b []any) int64 {
	ha := alAt(a, 31)
	hb := alAt(b, 31)
	return (((ha & hb) & 2251799813685247) | xavA64DeadBits(((alAt(a, 16) | alAt(b, 16)) & ((xavA64DeadM(ha) | (xavA64AllPtrMask(a) ^ -1)) & (xavA64DeadM(hb) | (xavA64AllPtrMask(b) ^ -1))))))
}

// True when `ins` is the receive's `csel d k s "gt"` reviving dead lane k (1..7, still in DLV of `h`) into d: the flags
// satisfy `gt` only when the entry marker equals x29 and the entry count exceeds J >= k (GTV), so a selected x_k holds
// a delivered value, and s (the tagged nil selected otherwise) holds no pointer, static address or dead lane.
// local
func xavA64HdlvReviveP(ins []any, st []any, h int64) bool {
	return (alEq(alHead(ins), alSym("csel")) &&
		alEqual(xavI4(ins), "gt") &&
		(!((h & 2048) == 0)) &&
		alTruthy(func() any {
			d := xavI1(ins)
			k := xavI2(ins)
			s := xavI3(ins)
			return alAnd(
				fixnump(d),
				func() any {
					return alAnd(
						(d >= 0),
						func() any {
							return alAnd(
								(d < 31),
								func() any {
									return alAnd(
										fixnump(k),
										func() any {
											return alAnd(
												(k >= 1),
												func() any {
													return alAnd(
														(k <= (alShr(h, 12) & 7)),
														func() any {
															return alAnd(
																(!((h & xavBit(k)) == 0)),
																func() any {
																	return alAnd(
																		fixnump(s),
																		func() any {
																			return ((s >= 0) &&
																				(s < 31) &&
																				(((xavA64AllPtrMask(st) | (alAt(st, 25) | alAt(st, 33))) & xavBit(s)) == 0))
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
		}()))
}

// Handler delivery facts after `ins` from state `st` with facts `h` (xav-a64-hdlv-post): a call ends them; a write
// retires the lanes and the marker/count registers it overwrites; a store overlapping TC [216, 232) ends FRESH; a load of
// the marker or count while FRESH records its register (xav-a64-hdlv-loads); the flag facts follow xav-a64-hdlv-flags.
// local
func xavA64HdlvNext(ins []any, st []any, h int64) int64 {
	wm := xavA64GprWriteMask(ins)
	dlv := (h & (254 & (wm ^ 2147483647)))
	keep := ((wm ^ 2147483647) & 262143)
	fresh := (!((h & 256) == 0))
	if ((dlv == 0) || alEq(alHead(ins), alSym("bl")) || alEq(alHead(ins), alSym("blr"))) {
		return 0
	} else {
		mr, cr := xavA64HdlvLoads(ins, st, fresh, (alShr(h, 15) & keep), (alShr(h, 33) & keep))
		return (dlv | (func() any { if (alTruthy(fresh) && (!(alTruthy(xavA64HdlvMvStoreP(ins, st))))) { return 256 }; return 0 }() | ((h & 512) | (xavA64HdlvFlags(ins, st, h) | (alWrap(alShl(mr, 15)) | alWrap(alShl(cr, 33)))))))
	}
}

// True when store `ins` may write the multi-value count or marker (TC bytes [216, 232) through x28 or a TC pointer).
// local
func xavA64HdlvMvStoreP(ins []any, st []any) bool {
	isSt, base, lo, hi := xavA64StoreSpan(ins)
	return (alTruthy(isSt) &&
		alTruthy(func() any {
			isTc, toff := xavA64TcBaseOff(base, alAt(st, 14))
			return alAnd(isTc, func() any { return ((alWrap((toff + lo)) < 232) && (alWrap((toff + hi)) > 216)) })
		}()))
}

// Entry marker / count registers `(mr cr)` (x0..x17 masks, written registers already retired) after `ins`: while FRESH
// a qword load of the marker [x28 + 224] or the count [x28 + 216] (ldr-x, ldur-x, or either half of an ldp-off with two
// distinct destinations, through x28 or an exact TC pointer) records its destination.
// local
func xavA64HdlvLoads(ins []any, st []any, fresh any, mr int64, cr int64) (int64, int64) {
	op := alHead(ins)
	if (!(alTruthy(fresh) &&
		(alEq(op, alSym("ldr-x")) ||
			alEq(op, alSym("ldur-x")) ||
			(alEq(op, alSym("ldp-off")) && (!(alEqual(xavI1(ins), xavI2(ins)))))))) {
		return mr, cr
	} else {
		isTc, toff := xavA64TcBaseOff(
	func() any { if alEq(op, alSym("ldp-off")) { return xavI3(ins) }; return xavI2(ins) }(),
	alAt(st, 14),
)
		if (!alTruthy(isTc)) {
			return mr, cr
		} else {
			t0 := alWrap((toff + func() any { if alEq(op, alSym("ldp-off")) { return alWrap((8 * xavI4(ins))) }; return xavI3(ins) }()))
			b1 := func() any { if (xavI1(ins) < 18) { return xavBit(xavI1(ins)) }; return 0 }()
			b2 := func() any { if (alEq(op, alSym("ldp-off")) && (xavI2(ins) < 18)) { return xavBit(xavI2(ins)) }; return 0 }()
			return (mr | (func() any { if (t0 == 224) { return b1 }; return 0 }() | func() any { if (t0 == 216) { return b2 }; return 0 }())), (cr | (func() any { if (t0 == 216) { return b1 }; return 0 }() | func() any { if (t0 == 208) { return b2 }; return 0 }()))
		}
	}
}

// Flag facts (EQM, GTV and J of xav-a64-hdlv-post, at their bit positions) after `ins`: `cmp-r m 29` (either order)
// with an entry-marker m in the active frame gives EQM; `ccmp-i c j 4 cc` with an entry-count c gives GTV with J =
// min(j, 7) when `cc` is "eq" under EQM or "gt" under GTV (a failed condition sets NZCV 4, so `gt` fails); `cmp-i c j`
// does under MKOK; movz, mov-rr and csel set no flags and keep them; every other instruction clears them.
// local
func xavA64HdlvFlags(ins []any, st []any, h int64) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("mov-rr"), alSym("csel"):
		return (h & 31744)
	case alSym("cmp-r"):
		a := xavI1(ins)
		b := xavI2(ins)
		mr := alShr(h, 15)
		if (alTruthy(alAt(st, 1)) &&
			alTruthy(alAt(st, 2)) &&
			(((b == 29) && (a < 18) && (!((mr & xavBit(a)) == 0))) ||
				((a == 29) && (b < 18) && (!((mr & xavBit(b)) == 0))))) {
			return 1024
		} else {
			return 0
		}
	case alSym("ccmp-i"), alSym("cmp-i"):
		c := xavI1(ins)
		j := xavI2(ins)
		if (alTruthy(fixnump(c)) &&
			(c < 18) &&
			(!((alShr(h, 33) & xavBit(c)) == 0)) &&
			alTruthy(fixnump(j)) &&
			(j >= 0) &&
			alTruthy(func() any {
				if alEq(op, alSym("cmp-i")) {
					return (!((h & 512) == 0))
				} else {
					return (alEqual(xavI3(ins), 4) &&
						((alEqual(xavI4(ins), "eq") && (!((h & 1024) == 0))) ||
							(alEqual(xavI4(ins), "gt") && (!((h & 2048) == 0)))))
				}
			}())) {
			return (2048 | alWrap(alShl(func() any { if (j < 7) { return j }; return 7 }(), 12)))
		} else {
			return 0
		}
	default:
		return 0
	}
}

// Return the unique `eslots` key `w < 0` with `sa` bit 2 set in `ea` and clear in `eb`, or `0` if none / multiple.
// local
func xavA64DiscUniqSlot(ea XaiIntIntMap, eb XaiIntIntMap) int64 {
	return alMapFold(func(acc int64, k int64, v int64) int64 {
		if ((acc == 1) || (k >= 0) || ((v & 2) == 0) || (!((alMapGetOr(eb, k, 0) & 2) == 0))) {
			return acc
		} else if (acc == 0) {
			return k
		} else {
			return 1
		}
	}, 0, ea)
}

// xav-a64-refine-branch plus the receive's marker check (EQM/MKOK), sound multi-value `x0`-discriminant clearing, and
// tag-5 high-half (`clo-gen`) clearing when every address-taken closure's static `x0` return is proven `(x0 & 7) != 5`.
func xavA64RefineBranchMv(imap []any, s int64, e int64, st []any, saInfo []any) ([]any, []any) {
	stT0, stF0 := xavA64RefineBranch(imap, s, e, st)
	i0 := alWrap((e - 1))
	ins0 := alAt(imap, i0)
	isBc := alEq(alHead(ins0), alSym("bcond"))
	cc := func() any { if alTruthy(isBc) { return xavI1(ins0) }; return "" }()
	dm, sw := func() any { if (alTruthy(isBc) && (alEqual(cc, "eq") || alEqual(cc, "ne"))) { return xavA64SaDiscClear(imap, s, i0, st, alAt(saInfo, 0)) }; return alValues(0, 0) }()
	stT1 := func() any { if (((!(dm == 0)) || (sw < 0)) && alEqual(cc, "eq")) { return xavA64StDropSaMask(stT0, dm, sw) }; return stT0 }()
	stF1 := func() any { if (((!(dm == 0)) || (sw < 0)) && alEqual(cc, "ne")) { return xavA64StDropSaMask(stF0, dm, sw) }; return stF0 }()
	tr, tk := func() any {
	if (alTruthy(isBc) &&
		(alEqual(cc, "eq") || alEqual(cc, "ne")) &&
		((!(alShr(alAt(st, 25), 30) == 0)) || (alLen(alAt(st, 23)) > 0))) {
		return xavA64TagTestInfo(imap, s, i0)
	} else {
		return alValues(-1, -1)
	}
}()
	pr := func() any {
		if (alTruthy(isBc) &&
			(alEqual(cc, "eq") || alEqual(cc, "ne")) &&
			(tk < 0) &&
			(i0 >= alWrap((s + 2))) &&
			(!(alShr(alAt(st, 25), 30) == 0)) &&
			alTruthy(func() any {
				p1 := alAt(imap, alWrap((i0 - 1)))
				p2 := alAt(imap, alWrap((i0 - 2)))
				return (alEq(alHead(p1), alSym("cmp-i")) &&
					alEqual(xavI1(p1), 0) &&
					alEqual(xavI2(p1), 7) &&
					alEq(alHead(p2), alSym("bl")) &&
					stringp(xavI1(p2)) &&
					alHas(alAt(saInfo, 6), xavI1(p2)))
			}())) {
			return xavA64T5PredArgReg(
				imap,
				alWrap((i0 - 3)),
				func() any { if (alWrap((i0 - 10)) > s) { return alWrap((i0 - 10)) }; return s }(),
				0,
			)
		} else {
			return -1
		}
	}()
	stT := func() any {
		if (((tk == 5) || (tk == 1)) && alEqual(cc, "eq")) {
			return xavA64StDropSlotFromLd(xavA64StDropHi(stT1, tr), imap, alWrap((i0 - 3)), tr, nil)
		} else if ((pr >= 0) && alEqual(cc, "ne")) {
			return xavA64StDropHi(stT1, pr)
		} else {
			return stT1
		}
	}()
	stF := func() any {
		if (((tk == 5) || (tk == 1)) && alEqual(cc, "ne")) {
			return xavA64StDropSlotFromLd(xavA64StDropHi(stF1, tr), imap, alWrap((i0 - 3)), tr, nil)
		} else if ((pr >= 0) && alEqual(cc, "eq")) {
			return xavA64StDropHi(stF1, pr)
		} else {
			return stF1
		}
	}()
	if ((!alTruthy(isBc)) || ((alAt(st, 31) & 1024) == 0)) {
		return stT, stF
	} else if alEqual(cc, "ne") {
		return func() any { if ((alAt(st, 31) & 256) == 0) { return stT }; return xavA64StSetBit(stT, 20, 16) }(), xavA64StSetBit(stF, 31, 512)
	} else if alEqual(cc, "eq") {
		return xavA64StSetBit(stT, 31, 512), func() any { if ((alAt(st, 31) & 256) == 0) { return stF }; return xavA64StSetBit(stF, 20, 16) }()
	} else {
		return stT, stF
	}
}

// Return the GPR return-lane mask (`x0..x7`) of function `nm` (`255` for MV publishers, `rmv-m[nm]` for raw-mv, else 1).
// local
func xavA64SaFnRetM(nm string, mvSets []any, rmvM XaiStrIntMap) int64 {
	if alHas(alAt(mvSets, 0), nm) {
		return 255
	} else {
		return alNarrow[int64](alMapGetOr(rmvM, nm, 1))
	}
}

// Return the input GPR bitmask (`x0..x7`) whose static-label taint passes to `x0` for runtime field/element readers.
// local
func xavA64RtSaPassMask(lbl any) int64 {
	if (!(stringp(lbl) &&
		(alLen(lbl) >= 6) &&
		(alAt(lbl, 0) == 114) &&
		(alAt(lbl, 1) == 116) &&
		(alAt(lbl, 2) == 95))) {
		return 0
	} else {
		__xar_case_k := alAt(lbl, 3)
		switch __xar_case_k {
		case 98:
			if (alEqual(lbl, "rt_b_car") ||
				alEqual(lbl, "rt_b_cdr") ||
				alEqual(lbl, "rt_b_caar") ||
				alEqual(lbl, "rt_b_cadr") ||
				alEqual(lbl, "rt_b_cdar") ||
				alEqual(lbl, "rt_b_cddr") ||
				alEqual(lbl, "rt_b_vec_ref") ||
				alEqual(lbl, "rt_b_at") ||
				alEqual(lbl, "rt_b_elt") ||
				alEqual(lbl, "rt_b_reverse") ||
				alEqual(lbl, "rt_b_vecx_tail") ||
				alEqual(lbl, "rt_b_vecx_take") ||
				alEqual(lbl, "rt_b_vecx_drop") ||
				alEqual(lbl, "rt_b_vecx_sub") ||
				alEqual(lbl, "rt_b_map_get") ||
				alEqual(lbl, "rt_b_map_get_raw") ||
				alEqual(lbl, "rt_b_map_get_sym_raw") ||
				alEqual(lbl, "rt_b_map_get_id_sub") ||
				alEqual(lbl, "rt_b_map_get_str_sub") ||
				alEqual(lbl, "rt_b_get") ||
				alEqual(lbl, "rt_b_str") ||
				alEqual(lbl, "rt_b_force")) {
				return 1
			} else if (alEqual(lbl, "rt_b_nth") || alEqual(lbl, "rt_b_assoc") || alEqual(lbl, "rt_b_member")) {
				return 2
			} else if (alEqual(lbl, "rt_b_append") ||
				alEqual(lbl, "rt_b_vecx_append") ||
				alEqual(lbl, "rt_b_vecx_push")) {
				return 3
			} else {
				return 0
			}
		case 102:
			if alEqual(lbl, "rt_fbip_reverse") {
				return 1
			} else {
				return 0
			}
		case 109:
			if alEqual(lbl, "rt_map_get_str_range") {
				return 1
			} else {
				return 0
			}
		default:
			return 0
		}
	}
}

// Record address-taken closure targets (`xfn_*` with exact `rt_alloc_clo` arity or `-1`, or `xclo_*` with `-1`) from
// `lbl` into `(ataken, ext-clo)`.
// local
func xavA64SaAddAtaken(lbl any, ar int64, cfgm map[any]any, ataken map[any]any, extClo bool) (map[any]any, bool) {
	if (!stringp(lbl)) {
		return ataken, extClo
	} else if alHas(cfgm, lbl) {
		return xavA64SaAtakenPut(ataken, lbl, ar), extClo
	} else if alTruthy(xavScloLblP(lbl)) {
		ls := xavScloCodeLbls(lbl)
		res := xavListFold(
			func(acc any, fn string) any {
				if alHas(cfgm, fn) {
					return alCons(xavA64SaAtakenPut(alHead(acc), fn, -1), true)
				} else {
					return acc
				}
			},
			alCons(ataken, nil),
			ls,
		)
		return alHead(res), alOr(
			extClo,
			func() any {
				return ((!alTruthy(alTail(res))) && (!alTruthy(xavScloSameUnitP(lbl))))
			},
		)
	} else {
		return ataken, extClo
	}
}

// Single linear scan of `imap[i..n)` returning `(values flags ataken ext-clo)`: bit 0 (`1`) = has `adr-lbl`/`adr-lbl-add`,
// bit 1 (`2`) = has indirect call, bit 2 (`4`) = touches FP/SIMD, bit 3 (`8`) = RO-literal load op, bit 4 (`16`) =
// direct self-recursion to `nm`, bit 5 (`32`) = calls `rt_w1d_vec_writable`.
// local
func xavA64SaScanFn(imap []any, i int64, n int64, m int64, nm string, cfgm map[any]any, ataken map[any]any, extClo bool) (int64, map[any]any, bool) {
	if (i >= n) {
		return m, ataken, extClo
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (alEq(op, alSym("adr-lbl")) || alEq(op, alSym("adr-lbl-add"))) {
			lbl := xavI2(ins)
			ar := func() any {
				if (alEq(op, alSym("adr-lbl")) && alEqual(xavI1(ins), 0)) {
					return xavA64SaAllocCloArity(
						imap,
						alWrap((i + 1)),
						func() any { if (alWrap((i + 7)) < n) { return alWrap((i + 7)) }; return n }(),
						-1,
					)
				} else {
					return -1
				}
			}()
			roAdr := func() any {
				if (stringp(lbl) &&
					((alEq(op, alSym("adr-lbl")) && alTruthy(xavAmirUserNsP(lbl, "xba_dfk_"))) ||
						(alEq(op, alSym("adr-lbl-add")) &&
							alEqual(xavI3(ins), 2) &&
							alTruthy(xavAmirUserNsP(lbl, "xstr_"))))) {
					return 64
				} else {
					return 0
				}
			}()
			at1, ex1 := xavA64SaAddAtaken(lbl, ar, cfgm, ataken, extClo)
			return xavA64SaScanFn(imap, alWrap((i + 1)), n, (m | (1 | roAdr)), nm, cfgm, at1, ex1)
		} else {
			m1 := func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("lbl"), alSym("mov-rr"), alSym("movz"), alSym("movn"), alSym("movk"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("cmp-i"), alSym("cmp-r"), alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"), alSym("ldur-x"), alSym("ldr-x"), alSym("stur-x"), alSym("str-x"), alSym("stp-off"), alSym("ldp-off"), alSym("stp-pre"), alSym("ldp-post"), alSym("ret"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("ubfm"), alSym("sbfm"), alSym("add-r"), alSym("sub-r"), alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("bic-r"), alSym("mul"), alSym("sdiv"), alSym("udiv"), alSym("cset"), alSym("csel"), alSym("tst-bm"), alSym("brk"), alSym("nop"):
					return m
				case alSym("blr"), alSym("br"):
					return (m | 2)
				case alSym("ldr-rb"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldr-rh"):
					return (m | 8)
				case alSym("ldr-rd"), alSym("ldur-d"), alSym("ldr-d"):
					return (m | 12)
				case alSym("bl"), alSym("b"):
					tgt := xavI1(ins)
					m0 := func() any {
						if (alEqual(tgt, "rt_call_clo") ||
							alEqual(tgt, "rt_b_funcall") ||
							alEqual(tgt, "rt_b_apply") ||
							alEqual(tgt, "rt_tail_guard")) {
							return (m | 2)
						} else {
							return m
						}
					}()
					m2 := func() any { if alEqual(tgt, nm) { return (m0 | 16) }; return m0 }()
					if (alEq(op, alSym("bl")) && alEqual(tgt, "rt_w1d_vec_writable")) {
						return (m2 | 32)
					} else {
						return m2
					}
				default:
					if (((m & 4) == 0) &&
						(alTruthy(xavA64FpToGprOpP(op)) ||
							alTruthy(xavA64FpStoreOpP(op)) ||
							(!(xavA64FpDestMask(ins) == 0)))) {
						return (m | 4)
					} else {
						return m
					}
				}
			}()
			return xavA64SaScanFn(imap, alWrap((i + 1)), n, m1, nm, cfgm, ataken, extClo)
		}
	}
}

// Reject a direct call or tail transfer to user callee `tgt` when a static-label-tainted argument (GPR `x0..x7` in
// either `sa-m` half, FP, or TC word read by `tgt`) enters a parameter lane that `tgt` (or a transitive callee) stores through.
// local
func xavA64SaParamStoreErr(tgt string, st []any, ctx []any, fnName string, idx int64) string {
	saRaw := alAt(st, 25)
	sa8 := (((saRaw & 1073741823) | alShr(saRaw, 30)) & 255)
	fsa := (alAt(st, 28) & 4294902015)
	tcf := alAt(st, 24)
	if ((sa8 == 0) && (fsa == 0) && (alLen(tcf) == 0)) {
		return ""
	} else {
		sv := alMapGetOr(alAt(alAt(ctx, 9), 0), tgt, nil)
		stin := func() any { if (sv == nil) { return 0 }; return (alAt(sv, 5) & 1023) }()
		if (stin == 0) {
			return ""
		} else {
			tr := func() any { if (alLen(sv) >= 8) { return alAt(sv, 7) }; return 8589934591 }()
			tsink := xavA64SaTsinkMask(tr)
			tcin := func() any { if ((!((stin & 512) == 0)) && alTruthy(xavA64TcfHitsRdP(tcf, tsink))) { return 512 }; return 0 }()
			hit := ((sa8 | (func() any { if (fsa == 0) { return 0 }; return 256 }() | tcin)) & stin)
			if (hit == 0) {
				return ""
			} else {
				return xavA64SaSinkMsg(hit, tgt, fnName, idx)
			}
		}
	}
}

// Reject an indirect closure call (`blr`, closure tail `br`, or closure `rt_tail_guard`) when any active static-tainted
// argument (`arg-mask` of `x0..x7`, FP, or TC) hits the closure store-through-parameter mask (exact target mask when `x9`
// carries a local static closure `consts` marker `<= -281474976711000`, else arity-scoped `clo-astin` / `clo-stin`).
func xavA64SaIndStoreErr(st []any, ctx []any, argMask int64, fnName string, idx int64, who string) string {
	saInfo := alAt(ctx, 9)
	cstin0 := alAt(saInfo, 4)
	if (cstin0 == 0) {
		return ""
	} else {
		imap := alAt(ctx, 3)
		c9 := alMapGetOr(alAt(st, 13), 9, 0)
		scOk := xavA64ScloMarkP(c9)
		ar := func() any {
			if ((!alTruthy(scOk)) && vecp(imap)) {
				return xavA64SaIndCallArity(
					imap,
					alWrap((idx - 1)),
					func() any { if (alWrap((idx - 16)) > 0) { return alWrap((idx - 16)) }; return 0 }(),
				)
			} else {
				return -1
			}
		}()
		cstin := func() any { if alTruthy(scOk) { return alWrap((-281474976711000 - c9)) }; return xavA64SaCstinFor(cstin0, alAt(saInfo, 5), ar) }()
		if (cstin == 0) {
			return ""
		} else {
			saRaw := alAt(st, 25)
			sa8 := ((((saRaw & 1073741823) | alShr(saRaw, 30)) & 255) & argMask)
			fsa := func() any { if ((alAt(st, 28) & 4294902015) == 0) { return 0 }; return 256 }()
			tcin := func() any { if alTruthy(xavA64TcfHasSaP(alAt(st, 24))) { return 512 }; return 0 }()
			hit := ((sa8 | (fsa | tcin)) & cstin)
			if (hit == 0) {
				return ""
			} else {
				return xavA64SaSinkMsg(hit, who, fnName, idx)
			}
		}
	}
}

// Check whether any staged argument `j` in `0..narg-1` at `[boff + (skip + j)*8]` carries static-label taint (`eslots`
// bit 2) into `cstin` (arg `j < 8` checked against bit `j`, extra arg `j >= 8` against TC bit 9).
// local
func xavA64SaStagedHitP(es XaiIntIntMap, boff int64, skip int64, j int64, narg int64, cstin int64) bool {
	if (j >= narg) {
		return nil
	} else if (alTruthy(func() any { if (j < 8) { return (!((cstin & xavBit(j)) == 0)) }; return (!((cstin & 512) == 0)) }()) &&
		alTruthy(xavA64WordBitOverlapP(
			es,
			alWrap((boff + alWrap((alWrap((skip + j)) * 8)))),
			alWrap((boff + alWrap((alWrap((alWrap((skip + j)) + 1)) * 8)))),
			18,
		))) {
		return true
	} else {
		return xavA64SaStagedHitP(es, boff, skip, alWrap((j + 1)), narg, cstin)
	}
}

// Reject a closure dispatcher call (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`) when arity-scoped `clo-stin != 0` and
// any staged argument word matching `clo-stin` (or FP/TC) carries static-label taint.
// local
func xavA64SaIndDispErr(tgt string, st []any, ctx []any, creg int64, areg int64, skip int64, fnName string, idx int64) string {
	saInfo := alAt(ctx, 9)
	cstin0 := alAt(saInfo, 4)
	if (cstin0 == 0) {
		return ""
	} else {
		hasK := (alHas(alAt(st, 13), creg) && (alGet(alAt(st, 13), creg) >= 0))
		k := func() any { if alTruthy(hasK) { return alGet(alAt(st, 13), creg) }; return 8 }()
		narg := alWrap((k - skip))
		c0 := func() any {
			if alEqual(tgt, "rt_call_clo") {
				return alMapGetOr(alAt(st, 13), 0, 0)
			} else if (alHas(alAt(st, 15), areg) && alTruthy(alAt(st, 1))) {
				xo := alWrap((alGet(alAt(st, 15), areg) - alAt(st, 3)))
				if ((xo < 0) && (xo >= -1000)) {
					return alMapGetOr(alAt(st, 13), alWrap((4000 + xo)), 0)
				} else {
					return 0
				}
			} else {
				return 0
			}
		}()
		scOk := xavA64ScloMarkP(c0)
		ar := func() any { if ((!alTruthy(scOk)) && (!(alEqual(tgt, "rt_b_apply"))) && alTruthy(hasK) && (narg >= 0)) { return narg }; return -1 }()
		cstin := func() any { if alTruthy(scOk) { return alWrap((-281474976711000 - c0)) }; return xavA64SaCstinFor(cstin0, alAt(saInfo, 5), ar) }()
		if (cstin == 0) {
			return ""
		} else {
			fsa := func() any { if ((alAt(st, 28) & 4294902015) == 0) { return 0 }; return 256 }()
			tcin := func() any { if alTruthy(xavA64TcfHasSaP(alAt(st, 24))) { return 512 }; return 0 }()
			hit0 := ((fsa | tcin) & cstin)
			if (!(hit0 == 0)) {
				return xavA64SaSinkMsg(hit0, tgt, fnName, idx)
			} else if (((cstin & 767) == 0) || (!(alHas(alAt(st, 15), areg)))) {
				return ""
			} else {
				boff := alGet(alAt(st, 15), areg)
				hit := func() any {
					if ((!(alEqual(tgt, "rt_b_apply"))) && alTruthy(hasK) && (narg >= 0) && (narg <= 32)) {
						return xavA64SaStagedHitP(alAt(st, 23), boff, skip, 0, narg, cstin)
					} else {
						return alAnd(
							(narg > 0),
							func() any {
								return alAnd(
									(!((cstin & 255) == 0)),
									func() any {
										return xavA64WordBitOverlapP(
											alAt(st, 23),
											alWrap((boff + alWrap((skip * 8)))),
											alWrap((boff + alWrap((func() any { if (k < 8) { return k }; return 8 }() * 8)))),
											18,
										)
									},
								)
							},
						)
					}
				}()
				if (!alTruthy(hit)) {
					return ""
				} else {
					return alCat(fnName, "@", alStr(idx), ": forbidden static code/data label address in staged arguments to ", tgt, " (stores through parameter)")
				}
			}
		}
	}
}

// Scan `imap[s..i)` backward up to 8 instructions for a constant `(movz r imm 0)` setting register `r`, or -1.
func xavA64SaFindMovz(imap []any, j int64, lim int64, r int64) int64 {
	if (j < lim) {
		return -1
	} else {
		ins := alAt(imap, j)
		if (alEq(alHead(ins), alSym("movz")) && alEqual(xavI1(ins), r) && alEqual(xavI3(ins), 0)) {
			return xavI2(ins)
		} else if (!((xavA64GprWriteMask(ins) & xavBit(r)) == 0)) {
			return -1
		} else {
			return xavA64SaFindMovz(imap, alWrap((j - 1)), lim, r)
		}
	}
}

// Union provenances of staged arguments `[boff + (skip + j)*8]` for `j < narg` matching sink mask `m10`.
// local
func xavA64SaStagedLoop(spSa any, spUnk int64, boff int64, skip int64, j int64, narg int64, m10 int64, acc int64) int64 {
	if (j >= narg) {
		return acc
	} else {
		hit := func() any { if (j < 8) { return (!((m10 & xavBit(j)) == 0)) }; return (!((m10 & 512) == 0)) }()
		return xavA64SaStagedLoop(
			spSa,
			spUnk,
			boff,
			skip,
			alWrap((j + 1)),
			narg,
			m10,
			func() any { if alTruthy(hit) { return (acc | xavA64SaStkRead(spSa, spUnk, alWrap((boff + alWrap((alWrap((skip + j)) * 8)))), 8)) }; return acc }(),
		)
	}
}

// Compute exact staged-argument provenance hitting `m10` at a `rt_call_clo` / `rt_b_funcall` / `rt_b_apply` call,
// falling back to `sp-all` when the staged count or base offset is unknown (or for `rt_b_apply`).
// local
func xavA64SaStagedProv(tgt any, imap []any, s int64, i int64, m10 int64, spSa any, spUnk int64, spOff any) int64 {
	if ((m10 & 767) == 0) {
		return 0
	} else {
		isCc := alEqual(tgt, "rt_call_clo")
		isFc := alEqual(tgt, "rt_b_funcall")
		creg := func() any { if alTruthy(isCc) { return 1 }; return 0 }()
		areg := func() any { if alTruthy(isCc) { return 2 }; return 1 }()
		skip := func() any { if alTruthy(isCc) { return 0 }; return 1 }()
		lim := func() any { if (alWrap((i - 8)) > s) { return alWrap((i - 8)) }; return s }()
		k := func() any { if (alTruthy(isCc) || alTruthy(isFc)) { return xavA64SaFindMovz(imap, alWrap((i - 1)), lim, creg) }; return -1 }()
		if ((alTruthy(isCc) || alTruthy(isFc)) &&
			(k >= skip) &&
			(k <= 32) &&
			(!(spOff == nil)) &&
			alHas(spOff, areg)) {
			return xavA64SaStagedLoop(spSa, spUnk, alGet(spOff, areg), skip, 0, alWrap((k - skip)), m10, 0)
		} else if ((m10 & 255) == 0) {
			return 0
		} else {
			return xavA64SaStkAll(spSa, spUnk)
		}
	}
}

// Update `(sp-sa sp-unk tc stin)` across one store instruction `ins` with per-word pair precision (LOW-3) and downward
// parameter-store sink tracking (`stin`). `sp-rel` is unboxed `sp - x29` (`<= 0` when known, `1` when unknown).
// local
func xavA64SaStepStore(ins []any, imap any, idx int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, fp0 int64, fp1 int64, fph int64, spm int64, tcm int64, tc any, spSa any, spUnk int64, spRel int64, spOff any) (any, int64, any, int64) {
	op := alHead(ins)
	dbase := xavA64DynStoreBase(ins)
	if (dbase >= 0) {
		didx := xavA64DynIndex(ins)
		stB := func() any {
			if ((dbase == 31) ||
				(dbase == 29) ||
				(dbase == 28) ||
				(!(((spm | tcm) & xavA64RegBit(dbase, nil)) == 0))) {
				return 0
			} else {
				return xavA64PGet(dbase, p0, p1, p2, p3, p4, p5)
			}
		}()
		stI := func() any { if ((didx >= 0) && (didx < 30)) { return xavA64PGet(didx, p0, p1, p2, p3, p4, p5) }; return 0 }()
		stM := (stB | stI)
		dp := func() any { if alTruthy(xavA64FpStoreOpP(op)) { return xavA64FpGet(xavI1(ins), fp0, fp1, fph) }; return xavA64PGet(xavI1(ins), p0, p1, p2, p3, p4, p5) }()
		isSp := ((dbase == 31) || (dbase == 29) || (!((spm & xavA64RegBit(dbase, nil)) == 0)))
		isTc := ((dbase == 28) || (!((tcm & xavA64RegBit(dbase, nil)) == 0)))
		return spSa, func() any { if alTruthy(isSp) { return (spUnk | dp) }; return spUnk }(), func() any { if alTruthy(isTc) { return xavA64SaTcOrUnk(tc, dp) }; return tc }(), (stM & 3071)
	} else {
		isSt, base, lo, _ := xavA64StoreSpan(ins)
		if (!alTruthy(isSt)) {
			return spSa, spUnk, tc, 0
		} else {
			isFp := xavA64FpStoreOpP(op)
			v1 := func() any { if alTruthy(isFp) { return xavA64FpGet(xavI1(ins), fp0, fp1, fph) }; return xavA64PGet(xavI1(ins), p0, p1, p2, p3, p4, p5) }()
			isPr := (alEq(op, alSym("stp-off")) ||
				alEq(op, alSym("stp-pre")) ||
				alEq(op, alSym("stp-d-off")) ||
				alEq(op, alSym("stp-q-off")))
			v2 := func() any { if alTruthy(isPr) { return func() any { if alTruthy(isFp) { return xavA64FpGet(xavI2(ins), fp0, fp1, fph) }; return xavA64PGet(xavI2(ins), p0, p1, p2, p3, p4, p5) }() }; return 0 }()
			vall := (v1 | v2)
			isSpExact := ((base == 31) && (spRel <= 0))
			isX29 := alOr(
				(base == 29),
				func() any {
					return alOr(isSpExact, func() any { return ((!(spOff == nil)) && alHas(spOff, base)) })
				},
			)
			xlo := func() any {
				if (base == 29) {
					return lo
				} else if alTruthy(isSpExact) {
					return alWrap((spRel + lo))
				} else if alTruthy(isX29) {
					return alWrap((alGet(spOff, base) + lo))
				} else {
					return lo
				}
			}()
			if (alTruthy(isX29) &&
				(alEq(op, alSym("str-x")) ||
					alEq(op, alSym("stur-x")) ||
					alEq(op, alSym("str-d")) ||
					alEq(op, alSym("stur-d")))) {
				return xavA64SaStkPut(spSa, xlo, v1), spUnk, tc, 0
			} else if (alTruthy(isX29) &&
				(alEq(op, alSym("stp-off")) || alEq(op, alSym("stp-pre")) || alEq(op, alSym("stp-d-off")))) {
				return xavA64SaStkPut(xavA64SaStkPut(spSa, xlo, v1), alWrap((xlo + 8)), v2), spUnk, tc, 0
			} else if (alTruthy(isX29) && (alEq(op, alSym("str-q")) || alEq(op, alSym("stur-q")))) {
				return xavA64SaStkPut(xavA64SaStkPut(spSa, xlo, v1), alWrap((xlo + 8)), v1), spUnk, tc, 0
			} else if (alTruthy(isX29) && alEq(op, alSym("stp-q-off"))) {
				s1 := xavA64SaStkPut(xavA64SaStkPut(spSa, xlo, v1), alWrap((xlo + 8)), v1)
				s2 := xavA64SaStkPut(xavA64SaStkPut(s1, alWrap((xlo + 16)), v2), alWrap((xlo + 24)), v2)
				return s2, spUnk, tc, 0
			} else if ((base == 31) ||
				alTruthy(isX29) ||
				((base >= 0) && (base < 31) && (!((spm & xavBit(base)) == 0)))) {
				return spSa, (spUnk | vall), tc, 0
			} else if ((base == 28) &&
				(lo >= 512) &&
				(lo < 8704) &&
				(alEq(op, alSym("str-x")) ||
					alEq(op, alSym("stur-x")) ||
					alEq(op, alSym("str-d")) ||
					alEq(op, alSym("stur-d")))) {
				return spSa, spUnk, xavA64SaTcPut(tc, lo, v1), 0
			} else if ((base == 28) &&
				(lo >= 512) &&
				(lo < 8696) &&
				(alEq(op, alSym("stp-off")) || alEq(op, alSym("stp-d-off")))) {
				return spSa, spUnk, xavA64SaTcPut(xavA64SaTcPut(tc, lo, v1), alWrap((lo + 8)), v2), 0
			} else if ((base == 28) || ((base >= 0) && (base < 31) && (!((tcm & xavBit(base)) == 0)))) {
				return spSa, spUnk, xavA64SaTcOrUnk(tc, vall), 0
			} else {
				return spSa, spUnk, tc, (xavA64PGet(base, p0, p1, p2, p3, p4, p5) & 3071)
			}
		}
	}
}

// Advance state `(p0..p5, fp0, fp1, fph, spm, tcm, tc, sp-sa, sp-unk, sp-rel, sp-off)` across one generic non-control
// instruction `ins`, returning `(values next-st-vec stin tcrd)`.
// local
func xavA64SaStepGeneric(ins []any, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, fp0 int64, fp1 int64, fph int64, spm int64, tcm int64, tc any, spSa any, spUnk int64, spRel int64, spOff any, tcProbe int64, xstrB bool) ([]any, int64, int64) {
	op := alHead(ins)
	w30 := (xavA64GprWriteMask(ins) & 1073741823)
	dm := xavA64FpDestMask(ins)
	vrm := xavA64GprValReadMask(ins)
	spm1 := func() any {
		if (w30 == 0) {
			return spm
		} else {
			s0 := ((spm & (w30 ^ 2147483647)) | 536870912)
			s1 := func() any { if (!((vrm & (spm & 2147483647)) == 0)) { return (s0 | w30) }; return s0 }()
			z0 := func() any { if (((w30 & 1) == 0) && (!((spm & 2147483648) == 0))) { return 1 }; return 0 }()
			wr0 := (alShr(spm, 32) & 31)
			wr := func() any { if ((wr0 >= 31) || (!((w30 & (1 | xavBit(wr0))) == 0))) { return 31 }; return wr0 }()
			z11 := func() any { if (((w30 & 2048) == 0) && (!((spm & 137438953472) == 0))) { return 1 }; return 0 }()
			okw0 := (alShr(spm, 38) & 31)
			okw := func() any { if ((okw0 >= 31) || (!((w30 & xavBit(okw0)) == 0))) { return 31 }; return okw0 }()
			return (xavA64SpmPack(s1, z0, wr, z11, okw) | (func() any { if ((w30 & 1) == 0) { return (spm & 8796093022208) }; return 0 }() | func() any { if ((w30 & 2) == 0) { return (spm & 17592186044416) }; return 0 }()))
		}
	}()
	tcm1 := func() any {
		if (w30 == 0) {
			return tcm
		} else {
			tlo0 := (((tcm & 1073741823) & (w30 ^ 1073741823)) | 268435456)
			tlo := func() any { if (!(((vrm & 1073741823) & (tcm & 1073741823)) == 0)) { return (tlo0 | w30) }; return tlo0 }()
			nhi := (alShr(tcm, 30) & ((w30 & 536870911) ^ 536870911))
			return (tlo | alWrap(alShl(nhi, 30)))
		}
	}()
	sr1 := func() any { if (alEq(op, alSym("stp-pre")) && alEqual(xavI3(ins), 31)) { return func() any { if (spRel <= 0) { return alWrap((spRel + alWrap((8 * xavI4(ins))))) }; return 1 }() }; return spRel }()
	so1 := func() any { if (spOff == nil) { return nil }; return xavA64SpoffDelMask(spOff, w30) }()
	w := xavA64LoadWidth(op)
	gv, tr1 := func() any {
	if (w30 == 0) {
		return alValues(0, 0)
	} else if alTruthy(xavA64FpToGprOpP(op)) {
		return alValues(xavA64FpReadMask(xavA64FpSrcMask(ins), fp0, fp1, fph, 0), 0)
	} else if (w > 0) {
		di := xavA64DynIndex(ins)
		b := func() any { if (alEq(op, alSym("ldp-off")) || alEq(op, alSym("ldp-post"))) { return xavI3(ins) }; return xavI2(ins) }()
		if (di >= 0) {
			tcP := ((b == 28) || (!((tcm & xavA64RegBit(b, nil)) == 0)) || (!((tcm & xavA64RegBit(di, nil)) == 0)))
			return alValues((func() any { if ((b == 31) || (!((spm & xavA64RegBit(b, nil)) == 0)) || (!((spm & xavA64RegBit(di, nil)) == 0))) { return xavA64SaStkAll(spSa, spUnk) }; return 0 }() | (func() any { if alTruthy(tcP) { return (512 | xavA64SaTcOut(tc)) }; return 0 }() | (func() any { if alTruthy(xstrB) { return 0 }; return xavA64PGet(b, p0, p1, p2, p3, p4, p5) }() | xavA64PGet(di, p0, p1, p2, p3, p4, p5)))), func() any { if alTruthy(tcP) { return 4294967296 }; return 0 }())
		} else {
			return xavA64SaLoadw(
				b,
				xavA64LoadOff(ins),
				w,
				p0,
				p1,
				p2,
				p3,
				p4,
				p5,
				spm,
				tcm,
				tc,
				spSa,
				spUnk,
				spRel,
				spOff,
				tcProbe,
			)
		}
	} else {
		return alValues(xavA64PReadMask((vrm & 1073741823), p0, p1, p2, p3, p4, p5, 0), 0)
	}
}()
	sp1, su1, tc1, st1 := func() any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("add-r"), alSym("sub-r"), alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("csel"), alSym("movk"), alSym("mul"), alSym("sdiv"), alSym("udiv"), alSym("madd"), alSym("msub"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("orr-r-lsl"), alSym("add-ext"), alSym("sub-ext"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldr-rx"), alSym("ldr-rb"), alSym("ldr-rd"), alSym("ldur-d"), alSym("ldr-d"), alSym("fcmp-d"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fmov-dd"), alSym("fmov-di"), alSym("v-movi0"), alSym("fmov-dx"), alSym("fmov-xd"), alSym("scvtf-dx"), alSym("fcvtzs-xd"), alSym("v-dup-gpr"):
		return alValues(spSa, spUnk, tc, 0)
	default:
		return xavA64SaStepStore(
			ins,
			nil,
			-1,
			p0,
			p1,
			p2,
			p3,
			p4,
			p5,
			fp0,
			fp1,
			fph,
			spm,
			tcm,
			tc,
			spSa,
			spUnk,
			spRel,
			spOff,
		)
	}
}()
	q0, q1, q2, q3, q4, q5 := xavA64PSetMask(w30, gv, p0, p1, p2, p3, p4, p5)
	if (dm == 0) {
		return []any{q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc1, sp1, su1, sr1, so1}, st1, tr1
	} else if (alEq(op, alSym("ldp-d-off")) &&
		(alEqual(xavI3(ins), 29) ||
			(alEqual(xavI3(ins), 31) && (spRel <= 0)) ||
			((!(spOff == nil)) && alHas(spOff, xavI3(ins))))) {
		b := xavI3(ins)
		bo := func() any {
			if alEqual(b, 29) {
				return 0
			} else if alEqual(b, 31) {
				return spRel
			} else {
				return alGet(spOff, b)
			}
		}()
		lo := alWrap((bo + alWrap((8 * xavI4(ins)))))
		v1 := xavA64SaStkRead(spSa, spUnk, lo, 8)
		v2 := xavA64SaStkRead(spSa, spUnk, alWrap((lo + 8)), 8)
		a0, a1, ah := xavA64FpSet(xavI1(ins), v1, fp0, fp1, fph)
		n0, n1, nh := xavA64FpSet(xavI2(ins), v2, a0, a1, ah)
		return []any{q0, q1, q2, q3, q4, q5, n0, n1, nh, spm1, tcm1, tc1, sp1, su1, sr1, so1}, st1, tr1
	} else {
		fv, tr2 := func() any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
		return alValues(xavA64PGet(xavI2(ins), p0, p1, p2, p3, p4, p5), 0)
	case alSym("v-dup-gpr"):
		return alValues(xavA64PGet(xavI3(ins), p0, p1, p2, p3, p4, p5), 0)
	case alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("ldp-d-off"), alSym("ldp-q-off"):
		b := nth(
			func() any { if (alEq(op, alSym("ldp-d-off")) || alEq(op, alSym("ldp-q-off"))) { return 3 }; return 2 }(),
			ins,
		)
		di := xavA64DynIndex(ins)
		roF64 := xavA64RoSaLoadOkP(ins, spOff)
		if (alTruthy(roF64) && (di < 0)) {
			return alValues(0, 0)
		} else if (di >= 0) {
			tcP := ((b == 28) || (!((tcm & xavA64RegBit(b, nil)) == 0)) || (!((tcm & xavA64RegBit(di, nil)) == 0)))
			return alValues((func() any { if ((b == 31) || (!((spm & xavA64RegBit(b, nil)) == 0)) || (!((spm & xavA64RegBit(di, nil)) == 0))) { return xavA64SaStkAll(spSa, spUnk) }; return 0 }() | (func() any { if alTruthy(tcP) { return (512 | xavA64SaTcOut(tc)) }; return 0 }() | (func() any { if alTruthy(roF64) { return 0 }; return xavA64PGet(b, p0, p1, p2, p3, p4, p5) }() | xavA64PGet(di, p0, p1, p2, p3, p4, p5)))), func() any { if alTruthy(tcP) { return 4294967296 }; return 0 }())
		} else {
			return xavA64SaLoadw(
				b,
				xavA64LoadOff(ins),
				w,
				p0,
				p1,
				p2,
				p3,
				p4,
				p5,
				spm,
				tcm,
				tc,
				spSa,
				spUnk,
				spRel,
				spOff,
				tcProbe,
			)
		}
	default:
		return alValues(xavA64FpReadMask(xavA64FpSrcMask(ins), fp0, fp1, fph, 0), 0)
	}
}()
		n0, n1, nh := xavA64FpSetMask(dm, fv, fp0, fp1, fph)
		return []any{q0, q1, q2, q3, q4, q5, n0, n1, nh, spm1, tcm1, tc1, sp1, su1, sr1, so1}, st1, (tr1 | tr2)
	}
}

// Read `(values prov tcrd)` of a `w`-byte load from `[b + off]`: preserves full 12-bit provenance and records any
// unwritten TC slot read bit into `tcrd`.
// local
func xavA64SaLoadw(b int64, off int64, w int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, spm int64, tcm int64, tc any, spSa any, spUnk int64, spRel int64, spOff any, tcProbe int64) (int64, int64) {
	if (b == 29) {
		return xavA64SaStkRead(spSa, spUnk, off, w), 0
	} else if ((b == 31) && (spRel <= 0)) {
		return xavA64SaStkRead(spSa, spUnk, alWrap((spRel + off)), w), 0
	} else if ((!(spOff == nil)) && alHas(spOff, b)) {
		return xavA64SaStkRead(spSa, spUnk, alWrap((alGet(spOff, b) + off)), w), 0
	} else if ((b == 31) || ((b >= 0) && (b < 31) && (!((spm & xavBit(b)) == 0)))) {
		return xavA64SaStkAll(spSa, spUnk), 0
	} else if (b == 28) {
		return xavA64SaTcReadInfo(tc, off, w, tcProbe)
	} else if ((b >= 0) && (b < 31) && (!((tcm & xavBit(b)) == 0))) {
		return (512 | xavA64SaTcOut(tc)), 4294967296
	} else {
		return xavA64PGet(b, p0, p1, p2, p3, p4, p5), 0
	}
}

// Update unboxed `sp-rel` (`sp - x29`, `<= 0` known or `1` unknown) and `sp-off` across a 1-source GPR/SP arithmetic op.
// local
func xavA64SaStepSpAlu(op AlSym, ins []any, d int64, sr int64, spRel int64, spOff any, fnFl int64) (int64, any) {
	if ((d == 29) && alEq(op, alSym("mov-rr")) && alEqual(sr, 31)) {
		return 0, spOff
	} else if ((d == 31) && alEq(op, alSym("mov-rr")) && alEqual(sr, 29)) {
		return 0, spOff
	} else if ((d == 31) &&
		(alEq(op, alSym("add-i")) ||
			alEq(op, alSym("sub-i")) ||
			alEq(op, alSym("add-i12")) ||
			alEq(op, alSym("sub-i12"))) &&
		alEqual(sr, 31) &&
		(spRel <= 0)) {
		return alWrap((spRel + func() any {
			if alEq(op, alSym("add-i")) {
				return xavI3(ins)
			} else if alEq(op, alSym("sub-i")) {
				return alWrap((0 - xavI3(ins)))
			} else if alEq(op, alSym("add-i12")) {
				return alWrap((4096 * xavI3(ins)))
			} else {
				return alWrap((-4096 * xavI3(ins)))
			}
		}())), spOff
	} else if (d == 31) {
		return 1, spOff
	} else if ((alEq(op, alSym("mov-rr")) ||
			alEq(op, alSym("add-i")) ||
			alEq(op, alSym("sub-i")) ||
			alEq(op, alSym("add-i12")) ||
			alEq(op, alSym("sub-i12"))) &&
		(alEqual(sr, 29) ||
			(alEqual(sr, 31) && (spRel <= 0)) ||
			((!(spOff == nil)) && alHas(spOff, sr)))) {
		bo := func() any {
			if alEqual(sr, 29) {
				return 0
			} else if alEqual(sr, 31) {
				return spRel
			} else {
				return alGet(spOff, sr)
			}
		}()
		dl := func() any {
			if alEq(op, alSym("mov-rr")) {
				return 0
			} else if alEq(op, alSym("add-i")) {
				return xavI3(ins)
			} else if alEq(op, alSym("sub-i")) {
				return alWrap((0 - xavI3(ins)))
			} else if alEq(op, alSym("add-i12")) {
				return alWrap((4096 * xavI3(ins)))
			} else {
				return alWrap((-4096 * xavI3(ins)))
			}
		}()
		s0 := func() any { if (spOff == nil) { return nil }; return xavA64SpoffDel(spOff, d) }()
		return spRel, alPut(func() any { if (s0 == nil) { return map[any]any{} }; return s0 }(), d, alWrap((bo + dl)))
	} else if (alEq(op, alSym("sub-i")) &&
		(d == 0) &&
		alEqual(xavI3(ins), 5) &&
		alTruthy(fixnump(sr)) &&
		(sr >= 0) &&
		(sr < 19) &&
		(!(spOff == nil)) &&
		alHas(spOff, alWrap((100 + sr)))) {
		v := alGet(spOff, alWrap((100 + sr)))
		s0 := xavA64SpoffDel(spOff, 0)
		return spRel, alPut(func() any { if (s0 == nil) { return map[any]any{} }; return s0 }(), 201, v)
	} else if ((alEq(op, alSym("add-i")) || alEq(op, alSym("add-i12"))) &&
		alTruthy(fixnump(d)) &&
		(d >= 0) &&
		(d < 30) &&
		alTruthy(fixnump(sr)) &&
		(!(spOff == nil)) &&
		(!(xavA64XstrStepAdd(op, ins, alMapGetOr(spOff, alWrap((300 + sr)), 0)) == 0))) {
		nm := xavA64XstrStepAdd(op, ins, alMapGetOr(spOff, alWrap((300 + sr)), 0))
		s0 := xavA64SpoffDel(spOff, d)
		return spRel, alPut(func() any { if (s0 == nil) { return map[any]any{} }; return s0 }(), alWrap((300 + d)), nm)
	} else if (alEq(op, alSym("mov-rr")) &&
		alTruthy(fixnump(d)) &&
		(d >= 0) &&
		(d < 30) &&
		alTruthy(fixnump(sr)) &&
		(!(spOff == nil)) &&
		alHas(spOff, alWrap((300 + sr)))) {
		s0 := xavA64SpoffDel(spOff, d)
		return spRel, alPut(func() any { if (s0 == nil) { return map[any]any{} }; return s0 }(), alWrap((300 + d)), alGet(spOff, alWrap((300 + sr))))
	} else if ((!((fnFl & 2) == 0)) &&
		alEq(op, alSym("mov-rr")) &&
		(d >= 19) &&
		(d <= 25) &&
		alTruthy(fixnump(sr)) &&
		(sr >= 0) &&
		(sr < 19)) {
		s0 := xavA64SpoffDel(spOff, d)
		return spRel, alPut(func() any { if (s0 == nil) { return map[any]any{} }; return s0 }(), alWrap((100 + sr)), d)
	} else if (spOff == nil) {
		return spRel, nil
	} else {
		return spRel, xavA64SpoffDel(spOff, d)
	}
}

// Pack `(z0, wr-reg, z11, ok-wr)` into high bits of `spm` (bit 31 = `x0 == 0`; bits 32..36 = callee-saved reg `19..25`
// proven writable when `x0 != 0`; bit 37 = `x11 == 0`; bits 38..42 = callee-saved reg already proven writable on all
// paths reaching here), keeping low 31 bits `spm[0..30]` unchanged.
// local
func xavA64SpmPack(spm31 int64, z0 int64, wr int64, z11 int64, okw int64) int64 {
	return ((spm31 & 2147483647) | (func() any { if (z0 == 0) { return 0 }; return 2147483648 }() | (alWrap(alShl((wr & 31), 32)) | (func() any { if (z11 == 0) { return 0 }; return 137438953472 }() | alWrap(alShl((okw & 31), 38))))))
}

// Update `spm`'s high `(z0, wr, z11, okw)` metadata across a GPR write to register `d`: `(movz 0 0 0)` or `(mov-rr 0 11)`
// with `z11=1` sets `z0=1`; `(movz 0 1 0)` sets `wr=okw`; `(movz 11 0 0)` sets `z11=1`; `(cset 0 "ne")` after
// `(cmp-i 0 0)` and `(and-r 0 0 _)` preserve `wr`.
// local
func xavA64SpmMetaStep(op AlSym, ins []any, imap []any, s int64, i int64, spm int64, d int64) int64 {
	z0 := func() any { if ((spm & 2147483648) == 0) { return 0 }; return 1 }()
	wr := (alShr(spm, 32) & 31)
	z11 := func() any { if ((spm & 137438953472) == 0) { return 0 }; return 1 }()
	okw := (alShr(spm, 38) & 31)
	okw1 := func() any { if (d == okw) { return 31 }; return okw }()
	nt5 := (spm & 8796093022208)
	nt51 := (spm & 17592186044416)
	if (d == 0) {
		nt5b := func() any {
			if (alEq(op, alSym("movz")) &&
				alEqual(xavI3(ins), 0) &&
				alTruthy(fixnump(xavI2(ins))) &&
				(!((xavI2(ins) & 7) == 5)) &&
				(!((xavI2(ins) & 7) == 1))) {
				return 8796093022208
			} else {
				return 0
			}
		}()
		return ((nt5b | nt51) | func() any {
			if (alEq(op, alSym("movz")) && alEqual(xavI2(ins), 0) && alEqual(xavI3(ins), 0)) {
				return xavA64SpmPack(spm, 1, 31, z11, okw1)
			} else if (alEq(op, alSym("movz")) && alEqual(xavI2(ins), 1) && alEqual(xavI3(ins), 0)) {
				return xavA64SpmPack(spm, 0, okw1, z11, okw1)
			} else if (alEq(op, alSym("mov-rr")) && alEqual(xavI2(ins), 11) && (z11 == 1)) {
				return xavA64SpmPack(spm, 1, 31, z11, okw1)
			} else if (alEq(op, alSym("mov-rr")) &&
				alTruthy(fixnump(xavI2(ins))) &&
				(xavI2(ins) >= 0) &&
				(xavI2(ins) < 30) &&
				(xavA64SaFindK48(
					imap,
					alWrap((i - 1)),
					func() any { if (alWrap((i - 20)) > 0) { return alWrap((i - 20)) }; return 0 }(),
					xavI2(ins),
				) == 0)) {
				return xavA64SpmPack(spm, 1, 31, z11, okw1)
			} else if (alEq(op, alSym("cset")) &&
				alEqual(xavI2(ins), "ne") &&
				(wr < 31) &&
				(i > s) &&
				alTruthy(func() any {
					pv := alAt(imap, alWrap((i - 1)))
					return (alEq(alHead(pv), alSym("cmp-i")) && alEqual(xavI1(pv), 0) && alEqual(xavI2(pv), 0))
				}())) {
				return xavA64SpmPack(spm, 0, wr, z11, okw1)
			} else if (alEq(op, alSym("and-r")) && (wr < 31) && (alEqual(xavI2(ins), 0) || alEqual(xavI3(ins), 0))) {
				return xavA64SpmPack(spm, 0, wr, z11, okw1)
			} else {
				return xavA64SpmPack(spm, 0, 31, z11, okw1)
			}
		}())
	} else if (d == 1) {
		return (spm & 17592186044415)
	} else if (d == 11) {
		return ((nt5 | nt51) | xavA64SpmPack(
			spm,
			z0,
			func() any { if (d == wr) { return 31 }; return wr }(),
			func() any { if (alEq(op, alSym("movz")) && alEqual(xavI2(ins), 0) && alEqual(xavI3(ins), 0)) { return 1 }; return 0 }(),
			okw1,
		))
	} else if ((d == wr) || (d == okw)) {
		return ((nt5 | nt51) | xavA64SpmPack(spm, z0, func() any { if (d == wr) { return 31 }; return wr }(), z11, okw1))
	} else {
		return spm
	}
}

// Resolve `(values wr-reg wr-slot)` for `(bl "rt_w1d_vec_writable")` at `imap[i]` following `(sub-i 0 r 5)`:
// returns `wr-reg` in `19..25` directly or via `sp-off[100+r]` alias, and `wr-slot < 0` when `sp-off[100+r]` names a
// spilled `x29` frame slot.
// local
func xavA64SaBlWrInfo(tgt any, imap []any, s int64, i int64, spOff any) (int64, int64) {
	if (alEqual(tgt, "rt_w1d_vec_writable") && (i > s)) {
		pv := alAt(imap, alWrap((i - 1)))
		if (alEq(alHead(pv), alSym("sub-i")) &&
			alEqual(xavI1(pv), 0) &&
			alEqual(xavI3(pv), 5) &&
			alTruthy(fixnump(xavI2(pv)))) {
			r := xavI2(pv)
			if ((r >= 19) && (r <= 25)) {
				return r, 0
			} else if ((!(spOff == nil)) && alHas(spOff, 201)) {
				v := alGet(spOff, 201)
				if (v < 0) {
					return 31, v
				} else {
					return v, 0
				}
			} else if ((r >= 0) && (r < 19) && (!(spOff == nil)) && alHas(spOff, alWrap((100 + r)))) {
				v := alGet(spOff, alWrap((100 + r)))
				if (v < 0) {
					return 31, v
				} else {
					return v, 0
				}
			} else {
				return 31, 0
			}
		} else {
			return 31, 0
		}
	} else {
		return 31, 0
	}
}

// Return callee-saved register `v` (19..25) when `bl "rt_w1d_vec_writable"` at `imap[i]` directly follows `(sub-i 0 v 5)`;
// else `31` (none).
func xavA64SaBlWrReg(tgt any, imap []any, s int64, i int64) int64 {
	wr, _ := xavA64SaBlWrInfo(tgt, imap, s, i, nil)
	return wr
}

// Step a non-tail `bl` or `blr` call in `xav-a64-sa-blk-step`, returning `(values call-vec acc1)`.
// local
func xavA64SaStepCall(fctx []any, op AlSym, ins []any, s int64, i int64, p0 int64, p1 int64, fp0 int64, fp1 int64, fph int64, spm int64, tcm int64, tc any, spSa any, spUnk int64, spOff any, acc []any) ([]any, []any) {
	imap := alAt(fctx, 0)
	isBl := alEq(op, alSym("bl"))
	tgt := func() any { if alTruthy(isBl) { return xavI1(ins) }; return nil }()
	_, sv, rtPm := func() any {
	if alTruthy(isBl) {
		return xavA64SaResolveTgt(tgt, alAt(fctx, 2), alAt(fctx, 3), alAt(fctx, 5), alAt(fctx, 7), imap, i)
	} else {
		ar := xavA64SaIndCallArity(
			imap,
			alWrap((i - 1)),
			func() any { if (alWrap((i - 16)) > s) { return alWrap((i - 16)) }; return s }(),
		)
		cs := xavA64SaCstinFor(alAt(fctx, 5), alAt(fctx, 7), ar)
		return alValues(nil, []any{
			alAt(fctx, 3),
			0,
			0,
			0,
			0,
			cs,
			-281474976710657,
			func() any { if ((cs & 512) == 0) { return 0 }; return 8589934591 }(),
		}, 0)
	}
}()
	stP := alAnd(
		isBl,
		func() any {
			return (alEqual(tgt, "rt_call_clo") || alEqual(tgt, "rt_b_funcall") || alEqual(tgt, "rt_b_apply"))
		},
	)
	np0a, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr := xavA64SaCallEffect(
	sv,
	rtPm,
	p0,
	p1,
	fp0,
	fp1,
	fph,
	tc,
	stP,
	func() any {
		if alTruthy(stP) {
			return xavA64SaStagedProv(
				tgt,
				imap,
				s,
				i,
				func() any { if (sv == nil) { return 0 }; return (alAt(sv, 5) & 1023) }(),
				spSa,
				spUnk,
				spOff,
			)
		} else {
			return 0
		}
	}(),
	alAt(fctx, 6),
)
	np0 := func() any {
		if (alTruthy(isBl) &&
			(alEqual(tgt, "rt_b_at") || alEqual(tgt, "rt_b_vec_ref")) &&
			((p0 & 1023) == 0) &&
			((!((spm & 8796093022208) == 0)) || alTruthy(xavA64TcmNt5P(tcm, 0)))) {
			return 0
		} else {
			return np0a
		}
	}()
	wr, wsl := func() any { if alTruthy(isBl) { return xavA64SaBlWrInfo(tgt, imap, s, i, spOff) }; return alValues(31, 0) }()
	acc0 := func() any { if (nstin == 0) { return acc }; return alPut(acc, 5, (alAt(acc, 5) | nstin)) }()
	acc1 := func() any { if (ptcr == 0) { return acc0 }; return alPut(acc0, 7, xavA64SaTrOr(alAt(acc0, 7), ptcr)) }()
	nt5 := func() any {
		if (vecp(sv) &&
			((alAt(sv, 0) & 2199023255552) == 0) &&
			alTruthy(xavA64SaInNt5P((alAt(sv, 1) & 1023), p0, p1, fp0, fp1, fph, tc, tcm))) {
			return 8796093022208
		} else {
			return 0
		}
	}()
	nt51 := func() any {
		if (vecp(sv) &&
			((alAt(sv, 0) & 4398046511104) == 0) &&
			alTruthy(xavA64SaInNt5P((alShr(alAt(sv, 1), 10) & 1023), p0, p1, fp0, fp1, fph, tc, tcm))) {
			return 17592186044416
		} else {
			return 0
		}
	}()
	spm1 := (xavA64SpmPack(((spm & 1073217536) | 536870912), 0, wr, 0, (alShr(spm, 38) & 31)) | (nt5 | nt51))
	nhi := ((alShr(tcm, 30) & 536346624) | (func() any { if ((!(nt5 == 0)) || ((np0 & 2047) == 0)) { return 1 }; return 0 }() | func() any { if ((!(nt51 == 0)) || ((alShr(np0, 12) & 2047) == 0)) { return 2 }; return 0 }()))
	tcm1 := ((((tcm & 1073741823) & 1073217536) | 268435456) | alWrap(alShl(nhi, 30)))
	so0 := func() any { if (spOff == nil) { return nil }; return xavA64SpoffDelMask(spOff, 524287) }()
	so1 := func() any { if (wsl < 0) { return alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), 200, wsl) }; return so0 }()
	return []any{np0, np1, nfp0, nfp1, nfph, spm1, tcm1, ntc, so1}, acc1
}

// Step a terminator branch (`b`, `bcond`, `cbz`, `cbnz`, `tbz`, `tbnz`, `br`) in `xav-a64-sa-blk-step`, folding
// direct or indirect tail transfers into `acc` and returning `(values st-out acc1 dead-p)`.
// local
func xavA64SaStepBranch(fctx []any, op AlSym, ins []any, s int64, i int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, fp0 int64, fp1 int64, fph int64, spm int64, tcm int64, tc any, spSa any, spUnk int64, spRel int64, spOff any, x0k int64, acc []any) ([]any, []any, bool) {
	imap := alAt(fctx, 0)
	stOut := []any{p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k}
	if alEq(op, alSym("br")) {
		if (alTruthy(xavA64MatchJtblBrP(imap, i, xavI1(ins))) ||
			(xavA64CatchUnwindLen(imap, s, alWrap((i + 1))) > 0)) {
			return stOut, acc, true
		} else {
			ar := xavA64SaIndCallArity(
				imap,
				alWrap((i - 1)),
				func() any { if (alWrap((i - 16)) > s) { return alWrap((i - 16)) }; return s }(),
			)
			cs := xavA64SaCstinFor(alAt(fctx, 5), alAt(fctx, 7), ar)
			np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr := xavA64SaCallEffect(
	[]any{
		alAt(fctx, 3),
		0,
		0,
		0,
		0,
		cs,
		-281474976710657,
		func() any { if ((cs & 512) == 0) { return 0 }; return 8589934591 }(),
	},
	0,
	p0,
	p1,
	fp0,
	fp1,
	fph,
	tc,
	nil,
	0,
	alAt(fctx, 6),
)
			acc0 := func() any { if (nstin == 0) { return acc }; return alPut(acc, 5, (alAt(acc, 5) | nstin)) }()
			acc0b := func() any { if (ptcr == 0) { return acc0 }; return alPut(acc0, 7, xavA64SaTrOr(alAt(acc0, 7), ptcr)) }()
			nt5 := (((alAt(fctx, 3) & 2199023255552) == 0) && ((np0 & 1023) == 0))
			nt51 := (((alAt(fctx, 3) & 4398046511104) == 0) && ((alShr(np0, 12) & 1023) == 0))
			acc1 := xavA64SaAccRet(
				np0,
				np1,
				nfp0,
				nfp1,
				nfph,
				ntc,
				-281474976710657,
				nt5,
				nt51,
				alAt(fctx, 4),
				acc0b,
			)
			return stOut, acc1, true
		}
	} else {
		tgt := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("b"):
				return xavI1(ins)
			case alSym("tbz"), alSym("tbnz"):
				return xavI3(ins)
			default:
				return xavI2(ins)
			}
		}()
		if (stringp(tgt) && (!(alHas(alAt(fctx, 1), xavLblKey(tgt)))) && (!alTruthy(xavA64TrapLblP(tgt)))) {
			_, sv, rtPm := xavA64SaResolveTgt(tgt, alAt(fctx, 2), alAt(fctx, 3), alAt(fctx, 5), alAt(fctx, 7), imap, i)
			stP := (alEqual(tgt, "rt_call_clo") || alEqual(tgt, "rt_b_funcall") || alEqual(tgt, "rt_b_apply"))
			np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr := xavA64SaCallEffect(
	sv,
	rtPm,
	p0,
	p1,
	fp0,
	fp1,
	fph,
	tc,
	stP,
	func() any {
		if alTruthy(stP) {
			return xavA64SaStagedProv(
				tgt,
				imap,
				s,
				i,
				func() any { if (sv == nil) { return 0 }; return (alAt(sv, 5) & 1023) }(),
				spSa,
				spUnk,
				spOff,
			)
		} else {
			return 0
		}
	}(),
	alAt(fctx, 6),
)
			acc0 := func() any { if (nstin == 0) { return acc }; return alPut(acc, 5, (alAt(acc, 5) | nstin)) }()
			acc0b := func() any { if (ptcr == 0) { return acc0 }; return alPut(acc0, 7, xavA64SaTrOr(alAt(acc0, 7), ptcr)) }()
			tk := func() any { if (vecp(sv) && (alLen(sv) >= 7)) { return alAt(sv, 6) }; return -281474976710657 }()
			nt5 := alAnd(
				vecp(sv),
				func() any {
					return alAnd(
						((alAt(sv, 0) & 2199023255552) == 0),
						func() any {
							return xavA64SaInNt5P((alAt(sv, 1) & 1023), p0, p1, fp0, fp1, fph, tc, tcm)
						},
					)
				},
			)
			nt51 := alAnd(
				vecp(sv),
				func() any {
					return alAnd(
						((alAt(sv, 0) & 4398046511104) == 0),
						func() any {
							return xavA64SaInNt5P((alShr(alAt(sv, 1), 10) & 1023), p0, p1, fp0, fp1, fph, tc, tcm)
						},
					)
				},
			)
			acc1 := xavA64SaAccRet(np0, np1, nfp0, nfp1, nfph, ntc, tk, nt5, nt51, alAt(fctx, 4), acc0b)
			return stOut, acc1, alEq(op, alSym("b"))
		} else {
			return stOut, acc, alAnd(
				alEq(op, alSym("b")),
				func() any {
					return alAnd(stringp(tgt), func() any { return xavA64TrapLblP(tgt) })
				},
			)
		}
	}
}

// Step `(spm, sp-off, tcm)` across `(adr-lbl d lbl)` or `(adr-lbl-add d lbl add)` in `xav-a64-sa-blk-step`.
// local
func xavA64SaStepAdr(op AlSym, ins []any, imap []any, s int64, i int64, spm int64, spOff any, tcm int64, xlens XaiStrIntMap, fnFl int64) (int64, any, int64) {
	d := xavI1(ins)
	spm0 := func() any { if ((!((fnFl & 2) == 0)) || alEqual(d, 0) || alEqual(d, 1) || alEqual(d, 11)) { return xavA64SpmMetaStep(op, ins, imap, s, i, spm, d) }; return spm }()
	ntOk := (alEq(op, alSym("adr-lbl")) || ((!((xavI3(ins) & 7) == 5)) && (!((xavI3(ins) & 7) == 1))))
	spm1 := func() any {
		if alEqual(d, 0) {
			if alTruthy(ntOk) {
				return (spm0 | 8796093022208)
			} else {
				return (spm0 & 26388279066623)
			}
		} else if alEqual(d, 1) {
			if alTruthy(ntOk) {
				return (spm0 | 17592186044416)
			} else {
				return (spm0 & 17592186044415)
			}
		} else {
			return spm0
		}
	}()
	so0 := func() any { if (spOff == nil) { return nil }; return xavA64SpoffDel(spOff, d) }()
	so1 := func() any {
		if (alEq(op, alSym("adr-lbl-add")) &&
			alTruthy(fixnump(d)) &&
			(d >= 0) &&
			(d < 30) &&
			alEqual(xavI3(ins), 2) &&
			stringp(xavI2(ins)) &&
			alTruthy(xavAmirUserNsP(xavI2(ins), "xstr_"))) {
			bl := alMapGetOr(xlens, xavI2(ins), -1)
			if ((bl > 0) && (bl <= 16777215)) {
				return alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), alWrap((300 + d)), alWrap((-281474976720000 - bl)))
			} else {
				return so0
			}
		} else if (alEq(op, alSym("adr-lbl")) &&
			alTruthy(fixnump(d)) &&
			(d >= 0) &&
			(d < 30) &&
			stringp(xavI2(ins)) &&
			alTruthy(xavAmirUserNsP(xavI2(ins), "xba_dfk_"))) {
			return alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), alWrap((300 + d)), -281474976710667)
		} else {
			return so0
		}
	}()
	tcm1 := func() any { if alTruthy(fixnump(d)) { return xavA64TcmSetNt5(tcm, d, ntOk) }; return tcm }()
	return spm1, so1, tcm1
}

// Build merged `(100..104)` discriminant correlation preserving `ca`'s correlation against `cb`/`eb`/`sa-b`, or nil.
func xavA64MergeDiscKeep(c1 XaiIntIntMap, ca XaiIntIntMap, cb XaiIntIntMap, eb XaiIntIntMap, saB int64) any {
	if (!(alHas(ca, 100) && alHas(ca, 101))) {
		return nil
	} else {
		k := alGet(ca, 100)
		w := alGet(ca, 101)
		dr0 := alMapGetOr(ca, 102, 0)
		dm := alMapGetOr(ca, 104, xavBit(dr0))
		cleanB := func() any { if (w < 0) { return ((alMapGetOr(eb, w, 0) & 18) == 0) }; return ((saB & w) == 0) }()
		sameB := (alHas(cb, 100) && alHas(cb, 101) && (alGet(cb, 100) == k) && (alGet(cb, 101) == w))
		dmb := func() any { if alTruthy(sameB) { return (dm & alMapGetOr(cb, 104, xavBit(alMapGetOr(cb, 102, 0)))) }; return 0 }()
		mr := xavA64DiscMatchDr(dm, cb, k)
		ndm := func() any {
			if alTruthy(cleanB) {
				return dm
			} else if (dmb > 0) {
				return dmb
			} else if (mr >= 0) {
				return xavBit(mr)
			} else {
				return 0
			}
		}()
		if (ndm == 0) {
			return nil
		} else {
			dr := func() any { if (!((ndm & xavBit(dr0)) == 0)) { return dr0 }; return xavA64FirstBit(ndm, 0) }()
			m0 := alPut(alPut(alPut(c1, 100, k), 101, w), 102, dr)
			m := func() any { if (!(ndm == xavBit(dr))) { return alPut(m0, 104, ndm) }; return m0 }()
			if (alHas(ca, 103) &&
				alTruthy(func() any {
					sw := alGet(ca, 103)
					return alOr(
						((alMapGetOr(eb, sw, 0) & 18) == 0),
						func() any {
							return alOr(
								alAnd(
									sameB,
									func() any {
										return ((dmb > 0) && ((ndm & (dmb ^ 1073741823)) == 0) && alHas(cb, 103) && (alGet(cb, 103) == sw))
									},
								),
								func() any {
									return alAnd(
										(ndm == xavBit(dr)),
										func() any {
											return alAnd(
												alHas(cb, dr),
												func() any {
													return alAnd(xavA64K48P(alGet(cb, dr)), func() any { return (alGet(cb, dr) == k) })
												},
											)
										},
									)
								},
							)
						},
					)
				}())) {
				return alPut(m, 103, alGet(ca, 103))
			} else {
				return m
			}
		}
	}
}

// Find a register `r` in 30-bit mask `dm` whose exact 48-bit constant in `cb` equals `k`, or `-1`.
func xavA64DiscMatchDr(dm int64, cb XaiIntIntMap, k int64) int64 {
	if (dm == 0) {
		return -1
	} else {
		r := xavA64FirstBit(dm, 0)
		if (alHas(cb, r) && alTruthy(xavA64K48P(alGet(cb, r))) && (alGet(cb, r) == k)) {
			return r
		} else {
			return xavA64DiscMatchDr((dm & alWrap((dm - 1))), cb, k)
		}
	}
}

// Record `(100 -> k-err, 101 -> 1<<d, 102 -> d1)` in `nc` when `imap[idx-1..idx]` is a paired same-condition `csel`
// (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
// static-tainted vs one clean arm in `d`.
func xavA64CselDiscConsts(ins []any, st []any, ctx []any, nc XaiIntIntMap, idx int64) XaiIntIntMap {
	imap := alAt(ctx, 3)
	d := xavI1(ins)
	s1 := xavI2(ins)
	s2 := xavI3(ins)
	cc := xavI4(ins)
	if (!((idx > 0) && vecp(imap) && stringp(cc) && alTruthy(fixnump(d)) && (d >= 0) && (d < 30))) {
		return nc
	} else {
		pv := alAt(imap, alWrap((idx - 1)))
		if (!(alEq(alHead(pv), alSym("csel")) && alEqual(xavI4(pv), cc))) {
			return nc
		} else {
			d1 := xavI1(pv)
			t1 := xavI2(pv)
			f1 := xavI3(pv)
			if (!(alTruthy(fixnump(d1)) &&
				(d1 >= 0) &&
				(d1 < 30) &&
				(!(d1 == d)) &&
				(!(alEqual(d1, s1))) &&
				(!(alEqual(d1, s2))) &&
				alTruthy(fixnump(t1)) &&
				(t1 >= 0) &&
				(t1 < 30) &&
				alTruthy(fixnump(f1)) &&
				(f1 >= 0) &&
				(f1 < 30))) {
				return nc
			} else {
				lim := func() any { if (alWrap((idx - 16)) > 0) { return alWrap((idx - 16)) }; return 0 }()
				kt := xavA64SaFindK48(imap, alWrap((idx - 2)), lim, t1)
				kf := xavA64SaFindK48(imap, alWrap((idx - 2)), lim, f1)
				sa := ((alAt(st, 25) & 1073741823) | alShr(alAt(st, 25), 30))
				tSa := alAnd(
					fixnump(s1),
					func() any {
						return ((s1 >= 0) && (s1 < 30) && (!((sa & xavBit(s1)) == 0)))
					},
				)
				fSa := alAnd(
					fixnump(s2),
					func() any {
						return ((s2 >= 0) && (s2 < 30) && (!((sa & xavBit(s2)) == 0)))
					},
				)
				if (!(alTruthy(xavA64K48P(kt)) && alTruthy(xavA64K48P(kf)) && (!(kt == kf)))) {
					return nc
				} else if ((!alTruthy(tSa)) && alTruthy(fSa)) {
					return alNarrow[XaiIntIntMap](alPut(alPut(alPut(xavA64DelDiscConsts(nc), 100, kf), 101, xavBit(d)), 102, d1))
				} else if (alTruthy(tSa) && (!alTruthy(fSa))) {
					return alNarrow[XaiIntIntMap](alPut(alPut(alPut(xavA64DelDiscConsts(nc), 100, kt), 101, xavBit(d)), 102, d1))
				} else {
					return nc
				}
			}
		}
	}
}

// Record `(391 -> k-err, 392 -> 1<<d, 393 -> d1)` in `so0` when `imap[i-1..i]` is a paired same-condition `csel`
// (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
// static-generated (`gen` bit 10) vs one non-`gen` arm in `d`.
// local
func xavA64SaCselPairSo(imap []any, s int64, i int64, d int64, s1 any, s2 any, cc any, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, so0 any) any {
	if ((i <= s) || (!stringp(cc))) {
		return so0
	} else {
		pv := alAt(imap, alWrap((i - 1)))
		if (!(alEq(alHead(pv), alSym("csel")) && alEqual(xavI4(pv), cc))) {
			return so0
		} else {
			d1 := xavI1(pv)
			t1 := xavI2(pv)
			f1 := xavI3(pv)
			if (!(alTruthy(fixnump(d1)) &&
				(d1 >= 0) &&
				(d1 < 30) &&
				(!(d1 == d)) &&
				(!(alEqual(d1, s1))) &&
				(!(alEqual(d1, s2))) &&
				alTruthy(fixnump(t1)) &&
				(t1 >= 0) &&
				(t1 < 30) &&
				alTruthy(fixnump(f1)) &&
				(f1 >= 0) &&
				(f1 < 30))) {
				return so0
			} else {
				lim := func() any { if (alWrap((i - 16)) > s) { return alWrap((i - 16)) }; return s }()
				kt := xavA64SaFindK48(imap, alWrap((i - 2)), lim, t1)
				kf := xavA64SaFindK48(imap, alWrap((i - 2)), lim, f1)
				g1 := (xavA64PGet(s1, p0, p1, p2, p3, p4, p5) & 1024)
				g2 := (xavA64PGet(s2, p0, p1, p2, p3, p4, p5) & 1024)
				if (!(alTruthy(xavA64K48P(kt)) && alTruthy(xavA64K48P(kf)) && (!(kt == kf)))) {
					return so0
				} else if ((g1 == 0) && (!(g2 == 0))) {
					return alPut(alPut(alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), 391, kf), 392, xavBit(d)), 393, d1)
				} else if ((!(g1 == 0)) && (g2 == 0)) {
					return alPut(alPut(alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), 391, kt), 392, xavBit(d)), 393, d1)
				} else {
					return so0
				}
			}
		}
	}
}

// Step one 2-source GPR ALU / `csel` instruction in `xav-a64-sa-blk-step`, returning `(values v spm1 tcm1 so1 xk1)`.
// local
func xavA64SaStepAlu2(op any, ins []any, imap []any, s int64, i int64, d int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, spm int64, tcm int64, spOff any, x0k int64, hasWr bool) (int64, int64, int64, any, int64) {
	s1 := xavI2(ins)
	s2 := xavI3(ins)
	db := xavBit(d)
	k := (db ^ 2147483647)
	bm := (func() any { if (alTruthy(fixnump(s1)) && (s1 >= 0) && (s1 < 31)) { return xavBit(s1) }; return 0 }() | func() any { if (alTruthy(fixnump(s2)) && (s2 >= 0) && (s2 < 31)) { return xavBit(s2) }; return 0 }())
	v := (xavA64PGet(s1, p0, p1, p2, p3, p4, p5) | xavA64PGet(s2, p0, p1, p2, p3, p4, p5))
	ns0 := ((spm & (k | 35182224605184)) | 536870912)
	ns1 := func() any { if ((!((spm & bm) == 0)) || alEqual(s1, 31) || alEqual(s2, 31)) { return (ns0 | db) }; return ns0 }()
	ns := func() any { if (alTruthy(hasWr) || (d == 0) || (d == 1) || (d == 11)) { return xavA64SpmMetaStep(op, ins, imap, s, i, ns1, d) }; return ns1 }()
	nt0 := (((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664)))
	tcm1 := xavA64SaCselTcm(
		op,
		d,
		s1,
		s2,
		p0,
		p1,
		p2,
		p3,
		p4,
		p5,
		func() any { if (!(((tcm & 1073741823) & bm) == 0)) { return (nt0 | db) }; return nt0 }(),
	)
	so0 := func() any { if (spOff == nil) { return nil }; return xavA64SpoffDel(spOff, d) }()
	so1 := func() any { if alEq(op, alSym("csel")) { return xavA64SaCselPairSo(imap, s, i, d, s1, s2, xavI4(ins), p0, p1, p2, p3, p4, p5, so0) }; return so0 }()
	return v, ns, tcm1, so1, func() any { if (d == 0) { return -281474976710657 }; return x0k }()
}

// Compute `x0k` after a 1-source ALU op writing `d` from `sr` (propagating `sp-off[390]` on `mov-rr 0 1` across blocks).
// local
func xavA64SaAlu1X0k(op AlSym, d int64, sr any, imap []any, i int64, spOff any, x0k int64) int64 {
	if (!(d == 0)) {
		return x0k
	} else if (alEq(op, alSym("mov-rr")) && alEqual(sr, 1) && (!(spOff == nil)) && alHas(spOff, 390)) {
		return alNarrow[int64](alGet(spOff, 390))
	} else if (alEq(op, alSym("mov-rr")) && alTruthy(fixnump(sr)) && (sr >= 0) && (sr < 30)) {
		return xavA64SaFindK48(
			imap,
			alWrap((i - 1)),
			func() any { if (alWrap((i - 12)) > 0) { return alWrap((i - 12)) }; return 0 }(),
			sr,
		)
	} else {
		return -281474976710657
	}
}

// Resolve `x1` error-discriminant `x0` constant at `ret`: direct `x0k`, else `sp-off[391]` when `(391, 392, 393=0)` covers `x1`.
// local
func xavA64SaRetErrk(x0k int64, spOff any) int64 {
	if alTruthy(xavA64K48P(x0k)) {
		return x0k
	} else if ((!(spOff == nil)) &&
		alHas(spOff, 391) &&
		alHas(spOff, 392) &&
		(alMapGetOr(spOff, 393, 1) == 0) &&
		(!((alGet(spOff, 392) & 2) == 0))) {
		return alNarrow[int64](alGet(spOff, 391))
	} else {
		return x0k
	}
}

// Step provenance state across block `imap[i..e)` (where `fctx` is `(vec imap l2b sums clo-gen ret-m clo-stin tc-probe clo-astin)`),
// accumulating return, downward-store, TC-read, and `x0`-discriminant summary into 8-vec `acc`.
// local
func xavA64SaBlkStep(fctx []any, s int64, i int64, e int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, fp0 int64, fp1 int64, fph int64, spm int64, tcm int64, tc any, spSa any, spUnk int64, spRel int64, spOff any, x0k int64, acc []any) ([]any, []any, bool) {
	if (i >= e) {
		return []any{p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k}, acc, nil
	} else {
		imap := alAt(fctx, 0)
		ins := alAt(imap, i)
		op := alHead(ins)
		fnFl := alAt(fctx, 9)
		isRo := (!((fnFl & 1) == 0))
		hasWr := (!((fnFl & 2) == 0))
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("cmp-i"), alSym("cmp-r"), alSym("tst-bm"), alSym("cmp-sp"), alSym("ccmp-i"), alSym("nop"), alSym("align32"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("cmn-i"), alSym("cmn-r"), alSym("tst-r"), alSym("cmp-r-lsl"):
			return xavA64SaBlkStep(
				fctx,
				s,
				alWrap((i + 1)),
				e,
				p0,
				p1,
				p2,
				p3,
				p4,
				p5,
				fp0,
				fp1,
				fph,
				spm,
				tcm,
				tc,
				spSa,
				spUnk,
				spRel,
				spOff,
				x0k,
				acc,
			)
		case alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("and-bm"), alSym("ubfm"), alSym("sbfm"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("orr-bm"), alSym("eor-bm"), alSym("neg-r"), alSym("mvn-r"):
			d := xavI1(ins)
			sr := xavI2(ins)
			sr1, so1a := xavA64SaStepSpAlu(op, ins, d, sr, spRel, spOff, fnFl)
			so1r := func() any {
				if (alEq(op, alSym("mov-rr")) &&
					(!(so1a == nil)) &&
					alHas(so1a, 391) &&
					alHas(so1a, 392) &&
					alHas(so1a, 393) &&
					alTruthy(fixnump(d)) &&
					(d >= 0) &&
					(d < 30) &&
					alEqual(sr, alGet(so1a, 393)) &&
					(!(d == sr))) {
					return alPut(so1a, 393, d)
				} else {
					return so1a
				}
			}()
			so1b := func() any { if (alEq(op, alSym("mov-rr")) && alEqual(d, 1)) { return xavA64SaAlu1Spoff(op, imap, i, d, sr, so1r) }; return so1r }()
			so1 := func() any { if alTruthy(isRo) { return xavA64SaStepRoUbnd(op, ins, imap, i, spOff, so1b) }; return so1b }()
			if (alTruthy(fixnump(d)) && (d >= 0) && (d < 30)) {
				db := xavBit(d)
				k := (db ^ 2147483647)
				sb := func() any { if (alTruthy(fixnump(sr)) && (sr >= 0) && (sr < 31)) { return xavBit(sr) }; return 0 }()
				v := func() any {
					if (alEq(op, alSym("and-bm")) &&
						(xavI4(ins) <= 15) &&
						((alWrap((xavI4(ins) + (alWrap((64 - xavI3(ins))) & 63))) < 16) || (xavI3(ins) == 61))) {
						return 0
					} else {
						return xavA64PGet(sr, p0, p1, p2, p3, p4, p5)
					}
				}()
				isBm := (alEq(op, alSym("and-bm")) || alEq(op, alSym("ubfm")) || alEq(op, alSym("sbfm")))
				ns0 := ((spm & (k | 35182224605184)) | 536870912)
				ns1 := func() any { if ((!((spm & sb) == 0)) || (alEqual(sr, 31) && (!alTruthy(isBm)))) { return (ns0 | db) }; return ns0 }()
				ns := func() any { if (alTruthy(hasWr) || (d == 0) || (d == 1) || (d == 11)) { return xavA64SpmMetaStep(op, ins, imap, s, i, ns1, d) }; return ns1 }()
				nt := func() any {
					if ((v == 0) &&
						(((tcm & 1073741823) & (db | sb)) == 0) &&
						((d >= 29) || (!((alShr(tcm, 30) & db) == 0)))) {
						return tcm
					} else {
						return xavA64SaAlu1Tcm(op, ins, d, sr, v, isBm, tcm)
					}
				}()
				xk1 := xavA64SaAlu1X0k(op, d, sr, imap, i, spOff, x0k)
				if (v == xavA64PGet(d, p0, p1, p2, p3, p4, p5)) {
					return xavA64SaBlkStep(
						fctx,
						s,
						alWrap((i + 1)),
						e,
						p0,
						p1,
						p2,
						p3,
						p4,
						p5,
						fp0,
						fp1,
						fph,
						ns,
						nt,
						tc,
						spSa,
						spUnk,
						sr1,
						so1,
						xk1,
						acc,
					)
				} else {
					q0, q1, q2, q3, q4, q5 := xavA64PSet(d, v, p0, p1, p2, p3, p4, p5)
					return xavA64SaBlkStep(
						fctx,
						s,
						alWrap((i + 1)),
						e,
						q0,
						q1,
						q2,
						q3,
						q4,
						q5,
						fp0,
						fp1,
						fph,
						ns,
						nt,
						tc,
						spSa,
						spUnk,
						sr1,
						so1,
						xk1,
						acc,
					)
				}
			} else {
				return xavA64SaBlkStep(
					fctx,
					s,
					alWrap((i + 1)),
					e,
					p0,
					p1,
					p2,
					p3,
					p4,
					p5,
					fp0,
					fp1,
					fph,
					spm,
					tcm,
					tc,
					spSa,
					spUnk,
					sr1,
					so1,
					x0k,
					acc,
				)
			}
		case alSym("ldur-x"), alSym("ldr-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsw-x"), alSym("ldursw-x"):
			d := xavI1(ins)
			if (alTruthy(fixnump(d)) && (d >= 0) && (d < 30)) {
				k := (xavBit(d) ^ 2147483647)
				w := func() any { if (alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) { return 8 }; return xavA64LoadWidth(op) }()
				off := func() any { if (alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) { return xavI3(ins) }; return xavA64LoadOff(ins) }()
				ns0 := ((spm & (k | 35182224605184)) | 536870912)
				spm1a := func() any { if (alTruthy(hasWr) || (d == 0) || (d == 1) || (d == 11)) { return xavA64SpmMetaStep(op, ins, imap, s, i, ns0, d) }; return ns0 }()
				tcm1a := (((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664)))
				xk1 := func() any { if (d == 0) { return -281474976710657 }; return x0k }()
				so1a, spm1, tcm1 := xavA64SaLdSpoff(op, ins, d, off, spOff, spm1a, tcm1a, hasWr)
				so1 := func() any { if alTruthy(isRo) { return xavA64SaStepRoUbnd(op, ins, imap, i, spOff, so1a) }; return so1a }()
				v0, tr := xavA64SaLoadw(
	xavI2(ins),
	off,
	w,
	p0,
	p1,
	p2,
	p3,
	p4,
	p5,
	spm,
	tcm,
	tc,
	spSa,
	spUnk,
	spRel,
	spOff,
	alAt(fctx, 6),
)
				v := func() any { if alTruthy(xavA64SaStrLenLdP(op, off, xavI2(ins), alAt(fctx, 8), spm, tcm, spOff, imap, i)) { return 0 }; return v0 }()
				acc1 := func() any { if (tr == 0) { return acc }; return alPut(acc, 7, xavA64SaTrOr(alAt(acc, 7), tr)) }()
				if (v == xavA64PGet(d, p0, p1, p2, p3, p4, p5)) {
					return xavA64SaBlkStep(
						fctx,
						s,
						alWrap((i + 1)),
						e,
						p0,
						p1,
						p2,
						p3,
						p4,
						p5,
						fp0,
						fp1,
						fph,
						spm1,
						tcm1,
						tc,
						spSa,
						spUnk,
						spRel,
						so1,
						xk1,
						acc1,
					)
				} else {
					q0, q1, q2, q3, q4, q5 := xavA64PSet(d, v, p0, p1, p2, p3, p4, p5)
					return xavA64SaBlkStep(
						fctx,
						s,
						alWrap((i + 1)),
						e,
						q0,
						q1,
						q2,
						q3,
						q4,
						q5,
						fp0,
						fp1,
						fph,
						spm1,
						tcm1,
						tc,
						spSa,
						spUnk,
						spRel,
						so1,
						xk1,
						acc1,
					)
				}
			} else {
				return xavA64SaBlkStep(
					fctx,
					s,
					alWrap((i + 1)),
					e,
					p0,
					p1,
					p2,
					p3,
					p4,
					p5,
					fp0,
					fp1,
					fph,
					spm,
					tcm,
					tc,
					spSa,
					spUnk,
					spRel,
					spOff,
					x0k,
					acc,
				)
			}
		case alSym("stur-x"), alSym("str-x"), alSym("stp-off"), alSym("str-d"), alSym("stur-d"), alSym("stp-d-off"), alSym("str-w"), alSym("stur-w"), alSym("str-b"), alSym("stur-b"), alSym("str-h"), alSym("stur-h"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("stp-q-off"), alSym("str-rx"), alSym("str-rb"), alSym("str-rw"), alSym("str-rd"), alSym("str-rh"):
			sp1, su1, tc1, st1 := xavA64SaStepStore(
	ins,
	imap,
	i,
	p0,
	p1,
	p2,
	p3,
	p4,
	p5,
	fp0,
	fp1,
	fph,
	spm,
	tcm,
	tc,
	spSa,
	spUnk,
	spRel,
	spOff,
)
			stM := ((st1 & 1023) | func() any { if ((st1 & 2048) == 0) { return 0 }; return 512 }())
			acc0 := func() any { if (stM == 0) { return acc }; return alPut(acc, 5, (alAt(acc, 5) | stM)) }()
			acc1 := func() any { if ((st1 & 2048) == 0) { return acc0 }; return alPut(acc0, 7, (alAt(acc0, 7) | 4294967296)) }()
			so1 := xavA64SaSpoffStore(op, ins, spRel, spOff, spm, tcm, p0, p1, p2, p3, p4, p5)
			return xavA64SaBlkStep(
				fctx,
				s,
				alWrap((i + 1)),
				e,
				p0,
				p1,
				p2,
				p3,
				p4,
				p5,
				fp0,
				fp1,
				fph,
				spm,
				tcm,
				tc1,
				sp1,
				su1,
				spRel,
				so1,
				x0k,
				acc1,
			)
		case alSym("bcond"), alSym("b"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"), alSym("br"):
			return xavA64SaStepBranch(
				fctx,
				op,
				ins,
				s,
				i,
				p0,
				p1,
				p2,
				p3,
				p4,
				p5,
				fp0,
				fp1,
				fph,
				spm,
				tcm,
				tc,
				spSa,
				spUnk,
				spRel,
				spOff,
				x0k,
				acc,
			)
		case alSym("movz"), alSym("movn"), alSym("cset"):
			d := xavI1(ins)
			if (alTruthy(fixnump(d)) && (d >= 0) && (d < 30)) {
				k := (xavBit(d) ^ 2147483647)
				so0 := func() any { if (spOff == nil) { return nil }; return xavA64SpoffDel(spOff, d) }()
				so1a := func() any { if ((d == 1) && alEq(op, alSym("movz")) && (xavI3(ins) <= 2) && (xavI2(ins) >= 256)) { return alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), 390, alWrap(alShl(xavI2(ins), alWrap((xavI3(ins) * 16))))) }; return so0 }()
				so1 := func() any { if alTruthy(isRo) { return xavA64SaStepRoUbnd(op, ins, imap, i, spOff, so1a) }; return so1a }()
				ns0 := ((spm & (k | 35182224605184)) | 536870912)
				spm1 := func() any { if (alTruthy(hasWr) || (d == 0) || (d == 1) || (d == 11)) { return xavA64SpmMetaStep(op, ins, imap, s, i, ns0, d) }; return ns0 }()
				tcm1 := func() any {
					if ((((tcm & 1073741823) & xavBit(d)) == 0) &&
						((d >= 29) || (!((alShr(tcm, 30) & xavBit(d)) == 0)))) {
						return tcm
					} else {
						return xavA64TcmSetNt5((((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664))), d, true)
					}
				}()
				xk1 := func() any { if (d == 0) { return xavA64SaStepX0k(op, ins, x0k) }; return x0k }()
				if (xavA64PGet(d, p0, p1, p2, p3, p4, p5) == 0) {
					return xavA64SaBlkStep(
						fctx,
						s,
						alWrap((i + 1)),
						e,
						p0,
						p1,
						p2,
						p3,
						p4,
						p5,
						fp0,
						fp1,
						fph,
						spm1,
						tcm1,
						tc,
						spSa,
						spUnk,
						spRel,
						so1,
						xk1,
						acc,
					)
				} else {
					q0, q1, q2, q3, q4, q5 := xavA64PSet(d, 0, p0, p1, p2, p3, p4, p5)
					return xavA64SaBlkStep(
						fctx,
						s,
						alWrap((i + 1)),
						e,
						q0,
						q1,
						q2,
						q3,
						q4,
						q5,
						fp0,
						fp1,
						fph,
						spm1,
						tcm1,
						tc,
						spSa,
						spUnk,
						spRel,
						so1,
						xk1,
						acc,
					)
				}
			} else {
				return xavA64SaBlkStep(
					fctx,
					s,
					alWrap((i + 1)),
					e,
					p0,
					p1,
					p2,
					p3,
					p4,
					p5,
					fp0,
					fp1,
					fph,
					spm,
					tcm,
					tc,
					spSa,
					spUnk,
					spRel,
					spOff,
					x0k,
					acc,
				)
			}
		case alSym("bl"), alSym("blr"):
			if (alEq(op, alSym("bl")) && stringp(xavI1(ins)) && alTruthy(xavA64TrapLblP(xavI1(ins)))) {
				return []any{p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k}, acc, true
			} else {
				cv, acc1 := xavA64SaStepCall(
	fctx,
	op,
	ins,
	s,
	i,
	p0,
	p1,
	fp0,
	fp1,
	fph,
	spm,
	tcm,
	tc,
	spSa,
	spUnk,
	spOff,
	acc,
)
				return xavA64SaBlkStep(
					fctx,
					s,
					alWrap((i + 1)),
					e,
					alAt(cv, 0),
					alAt(cv, 1),
					0,
					(p3 & 1152640029630136320),
					p4,
					p5,
					alAt(cv, 2),
					alAt(cv, 3),
					alAt(cv, 4),
					alAt(cv, 5),
					alAt(cv, 6),
					alAt(cv, 7),
					spSa,
					spUnk,
					spRel,
					alAt(cv, 8),
					-281474976710657,
					acc1,
				)
			}
		case alSym("ldp-off"), alSym("ldp-post"):
			r1 := xavI1(ins)
			r2 := xavI2(ins)
			b := xavI3(ins)
			off := func() any { if alEq(op, alSym("ldp-off")) { return alWrap((8 * xavI4(ins))) }; return 0 }()
			k := ((xavA64RegBit(r1, nil) | xavA64RegBit(r2, nil)) ^ 2147483647)
			sr1 := func() any { if (alEq(op, alSym("ldp-post")) && alEqual(b, 31) && (spRel <= 0)) { return alWrap((spRel + alWrap((8 * xavI4(ins))))) }; return spRel }()
			so1 := xavA64SaLdpSpoff(
				op,
				ins,
				func() any { if (spOff == nil) { return nil }; return xavA64SpoffDel(xavA64SpoffDel(spOff, r1), r2) }(),
				spOff,
			)
			tcm1 := xavA64SaLdpTcm(
				op,
				r1,
				r2,
				b,
				off,
				spOff,
				(((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664))),
			)
			ns0 := ((spm & (k | 35182224605184)) | 536870912)
			spm1 := func() any {
				if (alTruthy(hasWr) ||
					alEqual(r1, 0) ||
					alEqual(r2, 0) ||
					alEqual(r1, 1) ||
					alEqual(r2, 1) ||
					alEqual(r1, 11) ||
					alEqual(r2, 11)) {
					return xavA64SpmMetaStep(op, ins, imap, s, i, xavA64SpmMetaStep(op, ins, imap, s, i, ns0, r1), r2)
				} else {
					return ns0
				}
			}()
			xk1 := func() any { if (alEqual(r1, 0) || alEqual(r2, 0)) { return -281474976710657 }; return x0k }()
			v1, tr1 := xavA64SaLoadw(
	b,
	off,
	8,
	p0,
	p1,
	p2,
	p3,
	p4,
	p5,
	spm,
	tcm,
	tc,
	spSa,
	spUnk,
	spRel,
	spOff,
	alAt(fctx, 6),
)
			v2, tr2 := xavA64SaLoadw(
	b,
	alWrap((off + 8)),
	8,
	p0,
	p1,
	p2,
	p3,
	p4,
	p5,
	spm,
	tcm,
	tc,
	spSa,
	spUnk,
	spRel,
	spOff,
	alAt(fctx, 6),
)
			acc1 := func() any { if ((tr1 | tr2) == 0) { return acc }; return alPut(acc, 7, xavA64SaTrOr(alAt(acc, 7), xavA64SaTrOr(tr1, tr2))) }()
			a0, a1, a2, a3, a4, a5 := xavA64PSet(r1, v1, p0, p1, p2, p3, p4, p5)
			q0, q1, q2, q3, q4, q5 := xavA64PSet(r2, v2, a0, a1, a2, a3, a4, a5)
			return xavA64SaBlkStep(
				fctx,
				s,
				alWrap((i + 1)),
				e,
				q0,
				q1,
				q2,
				q3,
				q4,
				q5,
				fp0,
				fp1,
				fph,
				spm1,
				tcm1,
				tc,
				spSa,
				spUnk,
				sr1,
				so1,
				xk1,
				acc1,
			)
		case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("bic-r"), alSym("mul"), alSym("sdiv"), alSym("udiv"), alSym("lsl-r"), alSym("lsr-r"), alSym("asr-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("orr-r-lsl"), alSym("add-ext"), alSym("sub-ext"), alSym("csel"):
			d := xavI1(ins)
			if (alTruthy(fixnump(d)) && (d >= 0) && (d < 30)) {
				v, ns, tcm1, so1, xk1 := xavA64SaStepAlu2(op, ins, imap, s, i, d, p0, p1, p2, p3, p4, p5, spm, tcm, spOff, x0k, hasWr)
				if (v == xavA64PGet(d, p0, p1, p2, p3, p4, p5)) {
					return xavA64SaBlkStep(
						fctx,
						s,
						alWrap((i + 1)),
						e,
						p0,
						p1,
						p2,
						p3,
						p4,
						p5,
						fp0,
						fp1,
						fph,
						ns,
						tcm1,
						tc,
						spSa,
						spUnk,
						spRel,
						so1,
						xk1,
						acc,
					)
				} else {
					q0, q1, q2, q3, q4, q5 := xavA64PSet(d, v, p0, p1, p2, p3, p4, p5)
					return xavA64SaBlkStep(
						fctx,
						s,
						alWrap((i + 1)),
						e,
						q0,
						q1,
						q2,
						q3,
						q4,
						q5,
						fp0,
						fp1,
						fph,
						ns,
						tcm1,
						tc,
						spSa,
						spUnk,
						spRel,
						so1,
						xk1,
						acc,
					)
				}
			} else {
				return xavA64SaBlkStep(
					fctx,
					s,
					alWrap((i + 1)),
					e,
					p0,
					p1,
					p2,
					p3,
					p4,
					p5,
					fp0,
					fp1,
					fph,
					spm,
					tcm,
					tc,
					spSa,
					spUnk,
					spRel,
					spOff,
					x0k,
					acc,
				)
			}
		case alSym("ret"):
			return []any{p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k}, xavA64SaAccRet(
				p0,
				p1,
				fp0,
				fp1,
				fph,
				tc,
				xavA64SaRetErrk(x0k, spOff),
				alOr((!((spm & 8796093022208) == 0)), func() any { return xavA64TcmNt5P(tcm, 0) }),
				alOr((!((spm & 17592186044416) == 0)), func() any { return xavA64TcmNt5P(tcm, 1) }),
				alAt(fctx, 4),
				acc,
			), true
		case alSym("brk"):
			return []any{p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k}, acc, true
		case alSym("adr-lbl"), alSym("adr-lbl-add"):
			d := xavI1(ins)
			spm1, so1, tcm1 := xavA64SaStepAdr(op, ins, imap, s, i, spm, spOff, tcm, alAt(fctx, 8), fnFl)
			q0, q1, q2, q3, q4, q5 := xavA64PSet(d, 1024, p0, p1, p2, p3, p4, p5)
			return xavA64SaBlkStep(
				fctx,
				s,
				alWrap((i + 1)),
				e,
				q0,
				q1,
				q2,
				q3,
				q4,
				q5,
				fp0,
				fp1,
				fph,
				spm1,
				tcm1,
				tc,
				spSa,
				spUnk,
				spRel,
				so1,
				func() any { if alEqual(d, 0) { return -281474976710657 }; return x0k }(),
				acc,
			)
		case alSym("movk"):
			d := xavI1(ins)
			return xavA64SaBlkStep(
				fctx,
				s,
				alWrap((i + 1)),
				e,
				p0,
				p1,
				p2,
				p3,
				p4,
				p5,
				fp0,
				fp1,
				fph,
				func() any { if (alTruthy(fixnump(d)) && (alTruthy(hasWr) || (d == 0) || (d == 1) || (d == 11))) { return xavA64SpmMetaStep(op, ins, imap, s, i, spm, d) }; return spm }(),
				func() any { if (alTruthy(fixnump(d)) && alEqual(xavI3(ins), 0)) { return xavA64TcmSetNt5(tcm, d, nil) }; return tcm }(),
				tc,
				spSa,
				spUnk,
				spRel,
				xavA64SaMovkSpoff(ins, d, spOff),
				xavA64SaStepX0k(op, ins, x0k),
				acc,
			)
		default:
			nv, st1, tr1 := xavA64SaStepGeneric(
	ins,
	p0,
	p1,
	p2,
	p3,
	p4,
	p5,
	fp0,
	fp1,
	fph,
	spm,
	tcm,
	tc,
	spSa,
	spUnk,
	spRel,
	spOff,
	alAt(fctx, 6),
	xavA64SaStrPayLdP(op, ins, imap, i, spOff, alAt(fctx, 8)),
)
			stM := ((st1 & 1023) | func() any { if ((st1 & 2048) == 0) { return 0 }; return 512 }())
			trM := func() any { if ((st1 & 2048) == 0) { return tr1 }; return (tr1 | 4294967296) }()
			acc0 := func() any { if (stM == 0) { return acc }; return alPut(acc, 5, (alAt(acc, 5) | stM)) }()
			acc1 := func() any { if (trM == 0) { return acc0 }; return alPut(acc0, 7, xavA64SaTrOr(alAt(acc0, 7), trM)) }()
			so1 := func() any { if alTruthy(isRo) { return xavA64SaStepRoUbnd(op, ins, imap, i, spOff, alAt(nv, 15)) }; return alAt(nv, 15) }()
			xk1 := func() any { if ((xavA64GprWriteMask(ins) & 1) == 0) { return x0k }; return -281474976710657 }()
			return xavA64SaBlkStep(
				fctx,
				s,
				alWrap((i + 1)),
				e,
				alAt(nv, 0),
				alAt(nv, 1),
				alAt(nv, 2),
				alAt(nv, 3),
				alAt(nv, 4),
				alAt(nv, 5),
				alAt(nv, 6),
				alAt(nv, 7),
				alAt(nv, 8),
				alAt(nv, 9),
				alAt(nv, 10),
				alAt(nv, 11),
				alAt(nv, 12),
				alAt(nv, 13),
				alAt(nv, 14),
				so1,
				xk1,
				acc1,
			)
		}
	}
}

// Join successor states `sv` into `in-m`, inserting changed blocks into ascending ready list `inq`.
// local
func xavA64SaPushQ(succs []any, sv []any, inM map[any]any, inq []any) (map[any]any, []any) {
	if (succs == nil) {
		return inM, inq
	} else {
		sb := alHead(succs)
		if (!(alHas(inM, sb))) {
			return xavA64SaPushQ(alTail(succs), sv, alPut(inM, sb, sv), xavA64SaInsBlk(sb, inq))
		} else {
			ov := alGet(inM, sb)
			if alEq(ov, sv) {
				return xavA64SaPushQ(alTail(succs), sv, inM, inq)
			} else {
				n0 := (alAt(ov, 0) | alAt(sv, 0))
				n1 := (alAt(ov, 1) | alAt(sv, 1))
				n2 := (alAt(ov, 2) | alAt(sv, 2))
				n3 := (alAt(ov, 3) | alAt(sv, 3))
				n4 := (alAt(ov, 4) | alAt(sv, 4))
				n5 := (alAt(ov, 5) | alAt(sv, 5))
				nf0 := (alAt(ov, 6) | alAt(sv, 6))
				nf1 := (alAt(ov, 7) | alAt(sv, 7))
				nfh := (alAt(ov, 8) | alAt(sv, 8))
				nsp0 := ((alAt(ov, 9) & 2147483647) | (alAt(sv, 9) & 2147483647))
				z0A := (!((alAt(ov, 9) & 2147483648) == 0))
				z0B := (!((alAt(sv, 9) & 2147483648) == 0))
				nz0 := func() any { if (alTruthy(z0A) && alTruthy(z0B)) { return 1 }; return 0 }()
				wr1 := (alShr(alAt(ov, 9), 32) & 31)
				wr2 := (alShr(alAt(sv, 9), 32) & 31)
				nwr := func() any {
					if (wr1 == wr2) {
						return wr1
					} else if alTruthy(z0A) {
						return wr2
					} else if alTruthy(z0B) {
						return wr1
					} else {
						return 31
					}
				}()
				nz11 := func() any { if ((!((alAt(ov, 9) & 137438953472) == 0)) && (!((alAt(sv, 9) & 137438953472) == 0))) { return 1 }; return 0 }()
				okw1 := (alShr(alAt(ov, 9), 38) & 31)
				okw2 := (alShr(alAt(sv, 9), 38) & 31)
				nsp := (xavA64SpmPack(
					nsp0,
					nz0,
					nwr,
					nz11,
					func() any { if (okw1 == okw2) { return okw1 }; return 31 }(),
				) | ((alAt(ov, 9) & alAt(sv, 9)) & 26388279066624))
				ntc0 := xavA64TcmJoin(ov, sv)
				ntc := xavA64SaTcJoin(alAt(ov, 11), alAt(sv, 11))
				nsps := xavA64SaStkJoin(alAt(ov, 12), alAt(sv, 12))
				nsu := (alAt(ov, 13) | alAt(sv, 13))
				nsr := func() any { if (alAt(ov, 14) == alAt(sv, 14)) { return alAt(ov, 14) }; return 1 }()
				nso := func() any {
					if ((alAt(ov, 15) == nil) &&
						(alAt(sv, 15) == nil) &&
						(alAt(ov, 16) == -281474976710657) &&
						(alAt(sv, 16) == -281474976710657)) {
						return nil
					} else {
						return xavA64SaMergeX1d(
							xavA64SpoffJoin(alAt(ov, 15), alAt(sv, 15)),
							alAt(ov, 15),
							alAt(sv, 15),
							ov,
							sv,
						)
					}
				}()
				nxk := func() any { if (alAt(ov, 16) == alAt(sv, 16)) { return alAt(ov, 16) }; return -281474976710657 }()
				if ((n0 == alAt(ov, 0)) &&
					(n1 == alAt(ov, 1)) &&
					(n2 == alAt(ov, 2)) &&
					(n3 == alAt(ov, 3)) &&
					(n4 == alAt(ov, 4)) &&
					(n5 == alAt(ov, 5)) &&
					(nf0 == alAt(ov, 6)) &&
					(nf1 == alAt(ov, 7)) &&
					(nfh == alAt(ov, 8)) &&
					(nsp == alAt(ov, 9)) &&
					(ntc0 == alAt(ov, 10)) &&
					(nsu == alAt(ov, 13)) &&
					(nsr == alAt(ov, 14)) &&
					(nxk == alAt(ov, 16)) &&
					alTruthy(xavA64SaTcEqP(ntc, alAt(ov, 11))) &&
					alTruthy(xavA64SaStkEqP(nsps, alAt(ov, 12))) &&
					alTruthy(xavA64SaStkEqP(nso, alAt(ov, 15)))) {
					return xavA64SaPushQ(alTail(succs), sv, inM, inq)
				} else {
					return xavA64SaPushQ(
						alTail(succs),
						sv,
						alPut(inM, sb, []any{n0, n1, n2, n3, n4, n5, nf0, nf1, nfh, nsp, ntc0, ntc, nsps, nsu, nsr, nso, nxk}),
						xavA64SaInsBlk(sb, inq),
					)
				}
			}
		}
	}
}

// Clear provenance of register `r` (and optional frame slot `off` when `< 0`; record `okw = r` in `sv[9]` when `rec-ok`).
// local
func xavA64SaStClearReg(sv []any, r int64, off int64, recOk bool) []any {
	q0, q1, q2, q3, q4, q5 := xavA64PSet(r, 0, alAt(sv, 0), alAt(sv, 1), alAt(sv, 2), alAt(sv, 3), alAt(sv, 4), alAt(sv, 5))
	s9 := alAt(sv, 9)
	s9b := func() any {
		if alTruthy(recOk) {
			return (xavA64SpmPack(
				s9,
				func() any { if ((s9 & 2147483648) == 0) { return 0 }; return 1 }(),
				(alShr(s9, 32) & 31),
				func() any { if ((s9 & 137438953472) == 0) { return 0 }; return 1 }(),
				r,
			) | (s9 & 8796093022208))
		} else {
			return s9
		}
	}()
	return []any{
		q0,
		q1,
		q2,
		q3,
		q4,
		q5,
		alAt(sv, 6),
		alAt(sv, 7),
		alAt(sv, 8),
		s9b,
		alAt(sv, 10),
		alAt(sv, 11),
		func() any { if (off < 0) { return xavA64SaStkPut(alAt(sv, 12), off, 0) }; return alAt(sv, 12) }(),
		alAt(sv, 13),
		alAt(sv, 14),
		alAt(sv, 15),
		alAt(sv, 16),
	}
}

// On the fallthrough edge of a block `[s, e)` ending in `cbz 0 _` when `wr-reg` in `sv[9]` or `sp-off[200]` proves
// a register or spilled `x29` slot passed `rt_w1d_vec_writable`, clear its provenance.
// local
func xavA64SaFtRefine(imap []any, s int64, e int64, stOut []any) []any {
	ins := alAt(imap, alWrap((e - 1)))
	wr := (alShr(alAt(stOut, 9), 32) & 31)
	so := alAt(stOut, 15)
	wsl := func() any { if ((!(so == nil)) && alHas(so, 200)) { return alGet(so, 200) }; return 0 }()
	if (alEq(alHead(ins), alSym("cbz")) && alEqual(xavI1(ins), 0) && (wr < 29)) {
		return xavA64SaStClearReg(stOut, wr, 0, true)
	} else if (alEq(alHead(ins), alSym("cbz")) && alEqual(xavI1(ins), 0) && (wsl < 0)) {
		return xavA64SaStClearReg(stOut, 31, wsl, nil)
	} else {
		return stOut
	}
}

// Clear generated static-label bit 10 (`1024`) on every register in `rm` (preserving parameter/FP/TC dependency bits
// 0..9) on summary state vector `sv`.
// local
func xavA64PClrGenMask(rm int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64) (int64, int64, int64, int64, int64, int64) {
	if (rm == 0) {
		return p0, p1, p2, p3, p4, p5
	} else {
		r := xavA64FirstBit(rm, 0)
		v := (xavA64PGet(r, p0, p1, p2, p3, p4, p5) & 1023)
		q0, q1, q2, q3, q4, q5 := xavA64PSet(r, v, p0, p1, p2, p3, p4, p5)
		return xavA64PClrGenMask((rm & alWrap((rm - 1))), q0, q1, q2, q3, q4, q5)
	}
}

// Clear bit 10 (`gen`) for every register in 30-bit mask `rm` and optional spilled `x29` slot `soff < 0` on `sv`.
// local
func xavA64SaStClearMask(sv []any, rm int64, soff int64) []any {
	m := (rm & 1073741823)
	sp0 := alAt(sv, 12)
	sp1 := func() any { if ((soff < 0) && (!(sp0 == nil)) && alHas(sp0, soff)) { return alPut(sp0, soff, (alGet(sp0, soff) & 1023)) }; return sp0 }()
	if ((m == 0) && alEq(sp1, sp0)) {
		return sv
	} else {
		q0, q1, q2, q3, q4, q5 := xavA64PClrGenMask(
	m,
	alAt(sv, 0),
	alAt(sv, 1),
	alAt(sv, 2),
	alAt(sv, 3),
	alAt(sv, 4),
	alAt(sv, 5),
)
		return []any{
			q0,
			q1,
			q2,
			q3,
			q4,
			q5,
			alAt(sv, 6),
			alAt(sv, 7),
			alAt(sv, 8),
			alAt(sv, 9),
			alAt(sv, 10),
			alAt(sv, 11),
			sp1,
			alAt(sv, 13),
			alAt(sv, 14),
			alAt(sv, 15),
			alAt(sv, 16),
		}
	}
}

// Summary-pass analog of `xav-a64-sa-disc-clear`: returns the register mask to clear on the `x0 == k-test` edge of
// `(cmp-r 0 rc) (bcond "eq"/"ne" _)` when the preceding `(bl tgt)` returns tainted `x1` only at `x0 == k-err != k-test`.
// local
func xavA64SaDiscClearSum(imap []any, s int64, i0 int64, sums map[any]any) int64 {
	if (i0 < alWrap((s + 2))) {
		return 0
	} else {
		ins1 := alAt(imap, alWrap((i0 - 1)))
		if (!(alEq(alHead(ins1), alSym("cmp-r")))) {
			return 0
		} else {
			a := xavI1(ins1)
			b := xavI2(ins1)
			rc := func() any {
				if alEqual(a, 0) {
					return b
				} else if alEqual(b, 0) {
					return a
				} else {
					return -1
				}
			}()
			kTest := func() any { if (rc >= 0) { return xavA64SaImmBefore(imap, s, alWrap((i0 - 1)), rc) }; return -281474976710657 }()
			if (!alTruthy(xavA64K48P(kTest))) {
				return 0
			} else {
				lim := func() any { if (alWrap((i0 - 18)) > s) { return alWrap((i0 - 18)) }; return s }()
				bi := xavA64SaDiscFindBl(imap, alWrap((i0 - 2)), lim)
				if (bi < 0) {
					return 0
				} else {
					tgt := xavI1(alAt(imap, bi))
					sv := func() any { if stringp(tgt) { return alMapGetOr(sums, tgt, nil) }; return nil }()
					if (vecp(sv) && (alLen(sv) >= 7) && alTruthy(xavA64K48P(alAt(sv, 6))) && (!(alAt(sv, 6) == kTest))) {
						rm, _ := xavA64SaDiscFwd(imap, alWrap((bi + 1)), alWrap((i0 - 1)), 2, 0, 0)
						return rm
					} else {
						return 0
					}
				}
			}
		}
	}
}

// Record `(tr & 7) != 1 && != 5` in `tcm[30..58]` on `sv` when `(and-bm t tr 0 2) (cmp-i t tk) (bcond "eq"/"ne" _)` proves
// `(tr & 7) == tk != 1 && != 5` on this edge.
// local
func xavA64SaMarkNt5(sv []any, imap []any, s int64, i0 int64, eqEdge bool) []any {
	if (!alTruthy(eqEdge)) {
		return sv
	} else {
		tr, tk := xavA64TagTestInfo(imap, s, i0)
		if ((tr >= 0) && (tr < 29) && (tk >= 0) && (!((tk & 7) == 5)) && (!((tk & 7) == 1))) {
			nt := xavA64TcmSetNt5(alAt(sv, 10), tr, true)
			if (nt == alAt(sv, 10)) {
				return sv
			} else {
				return alNarrow[[]any](alPut(sv, 10, nt))
			}
		} else {
			return sv
		}
	}
}

// Return 1 if the edge `eq-edge` of `(bcond "eq"/"ne" _)` at `imap[i0]` proves `(x0 & 7) != 1` and `!= 5` via `(cmp-i 0 k)`
// or `(and-bm t 0 0 2) (cmp-i t k)`, else 0.
// local
func xavA64SaEdgeNt5P(imap []any, s int64, i0 int64, eqEdge bool) bool {
	return (alTruthy(eqEdge) &&
		(i0 >= alWrap((s + 1))) &&
		alTruthy(func() any {
			p1 := alAt(imap, alWrap((i0 - 1)))
			return alOr(
				alAnd(
					alEq(alHead(p1), alSym("cmp-i")),
					func() any {
						return alAnd(
							alEqual(xavI1(p1), 0),
							func() any {
								return alAnd(
									fixnump(xavI2(p1)),
									func() any {
										return ((!((xavI2(p1) & 7) == 5)) && (!((xavI2(p1) & 7) == 1)))
									},
								)
							},
						)
					},
				),
				func() any {
					return func() any {
						tr, tk := xavA64TagTestInfo(imap, s, i0)
						return ((tr == 0) && (tk >= 0) && (!((tk & 7) == 5)) && (!((tk & 7) == 1)))
					}()
				},
			)
		}()))
}

// Full fail-closed 8-element top summary for GPR return mask `rm` (taints every return lane, FP, TC, may-t5, sinks & TC reads).
// local
func xavA64SaTopSum(rm int64) []any {
	return []any{
		(rm | (alWrap(alShl(4294902015, 8)) | (1099511627776 | 6597069766656))),
		1099511627775,
		1099511627775,
		1099511627775,
		1099511627775,
		(1048575 | (alWrap(alShl(1023, 20)) | alWrap(alShl(65535, 30)))),
		-281474976710657,
		8589934591,
	}
}

// Min-block-id worklist solver for `xav-a64-sa-eval-fn`: visits sequential diamond CFGs in 1 pass (never O(D^2) waves)
// and cold-path loops without sweep exhaustion, failing closed to full return + store-sink summary on fuel exhaustion.
// local
func xavA64SaSolve(inq []any, inM map[any]any, cfg []any, fctx []any, acc []any, fuel int64) []any {
	if (inq == nil) {
		return acc
	} else if (fuel <= 0) {
		return xavA64SaTopSum(alAt(fctx, 4))
	} else {
		b := alHead(inq)
		inq1 := alTail(inq)
		imap := nth(0, cfg)
		bmap := nth(1, cfg)
		br := alAt(bmap, b)
		sv := alGet(inM, b)
		stOut, acc1, dead := xavA64SaBlkStep(
	fctx,
	alHead(br),
	alHead(br),
	alTail(br),
	alAt(sv, 0),
	alAt(sv, 1),
	alAt(sv, 2),
	alAt(sv, 3),
	alAt(sv, 4),
	alAt(sv, 5),
	alAt(sv, 6),
	alAt(sv, 7),
	alAt(sv, 8),
	alAt(sv, 9),
	alAt(sv, 10),
	alAt(sv, 11),
	alAt(sv, 12),
	alAt(sv, 13),
	alAt(sv, 14),
	alAt(sv, 15),
	alAt(sv, 16),
	acc,
)
		if alTruthy(dead) {
			return xavA64SaSolve(inq1, inM, cfg, fctx, acc1, alWrap((fuel - 1)))
		} else {
			lastIns := alAt(imap, alWrap((alTail(br) - 1)))
			lop := alHead(lastIns)
			isBc := alEq(lop, alSym("bcond"))
			ft := alWrap((b + 1))
			if (!(alTruthy(isBc) || alEq(lop, alSym("cbz")) || alEq(lop, alSym("cbnz")))) {
				m1, inq2 := xavA64SaPushQ(
	xavA64X9Succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)),
	stOut,
	inM,
	inq1,
)
				return xavA64SaSolve(inq2, m1, cfg, fctx, acc1, alWrap((fuel - 1)))
			} else {
				z0Dead := (alEq(lop, alSym("cbnz")) &&
					alEqual(xavI1(lastIns), 0) &&
					(!((alAt(stOut, 9) & 2147483648) == 0)))
				succs := func() any { if (alTruthy(z0Dead) && (ft < nth(2, cfg))) { return []any{ft} }; return xavA64X9Succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)) }()
				bcc := func() any { if alTruthy(isBc) { return xavI1(lastIns) }; return "" }()
				isEqNe := alAnd(isBc, func() any { return (alEqual(bcc, "eq") || alEqual(bcc, "ne")) })
				hasGen := (!(((alAt(stOut, 0) | (alAt(stOut, 1) | (alAt(stOut, 2) | (alAt(stOut, 3) | (alAt(stOut, 4) | alAt(stOut, 5)))))) & 1126174883218432) == 0))
				dm0a := func() any { if (alTruthy(isEqNe) && (!((alAt(stOut, 0) & 4194304) == 0))) { return xavA64SaDiscClearSum(imap, alHead(br), alWrap((alTail(br) - 1)), alAt(fctx, 2)) }; return 0 }()
				soOut := alAt(stOut, 15)
				dm0 := func() any {
					if (alTruthy(isEqNe) &&
						alTruthy(hasGen) &&
						(!(soOut == nil)) &&
						alHas(soOut, 391) &&
						alHas(soOut, 392) &&
						(alWrap((alTail(br) - 1)) >= alWrap((alHead(br) + 2)))) {
						p1 := alAt(imap, alWrap((alTail(br) - 2)))
						dr := alMapGetOr(soOut, 393, 1)
						if (alEq(alHead(p1), alSym("cmp-r")) && (alEqual(xavI1(p1), dr) || alEqual(xavI2(p1), dr))) {
							rc := func() any { if alEqual(xavI1(p1), dr) { return xavI2(p1) }; return xavI1(p1) }()
							kt := func() any { if alTruthy(fixnump(rc)) { return xavA64SaImmBefore(imap, alHead(br), alWrap((alTail(br) - 2)), rc) }; return -281474976710657 }()
							if (alTruthy(xavA64K48P(kt)) && (!(kt == alGet(soOut, 391)))) {
								return (dm0a | alGet(soOut, 392))
							} else {
								return dm0a
							}
						} else {
							return dm0a
						}
					} else {
						return dm0a
					}
				}()
				dOff := func() any {
					if (alTruthy(isEqNe) && (!((dm0a & 2) == 0))) {
						return xavA64SaFindX1Spill(imap, alHead(br), alWrap((alTail(br) - 2)))
					} else if (alTruthy(isEqNe) && alTruthy(hasGen) && (!(soOut == nil)) && alHas(soOut, 380)) {
						tr, tk := xavA64TagTestInfo(imap, alHead(br), alWrap((alTail(br) - 1)))
						if (((tk == 5) || (tk == 1)) &&
							(alWrap((alTail(br) - 4)) >= alHead(br)) &&
							alTruthy(func() any {
								p3 := alAt(imap, alWrap((alTail(br) - 4)))
								return ((alEq(alHead(p3), alSym("stur-x")) || alEq(alHead(p3), alSym("str-x"))) &&
									alEqual(xavI1(p3), tr) &&
									alEqual(xavI2(p3), 29) &&
									alEqual(xavI3(p3), alGet(soOut, 380)))
							}())) {
							return alGet(soOut, 380)
						} else {
							return 0
						}
					} else {
						return 0
					}
				}()
				tcmOut := alAt(stOut, 10)
				dm := func() any {
					if (alTruthy(isEqNe) && alTruthy(hasGen) && (!(alShr(tcmOut, 30) == 0))) {
						tr, tk := xavA64TagTestInfo(imap, alHead(br), alWrap((alTail(br) - 1)))
						if (((tk == 5) || (tk == 1)) && (tr >= 0) && (tr < 29)) {
							m1 := func() any { if alTruthy(xavA64TcmNt5P(tcmOut, tr)) { return (dm0 | xavBit(tr)) }; return dm0 }()
							m2 := func() any {
								if (alWrap((alTail(br) - 4)) >= alHead(br)) {
									p3 := alAt(imap, alWrap((alTail(br) - 4)))
									if (alEq(alHead(p3), alSym("mov-rr")) &&
										alEqual(xavI2(p3), tr) &&
										alTruthy(fixnump(xavI1(p3))) &&
										alTruthy(xavA64TcmNt5P(tcmOut, xavI1(p3)))) {
										return (m1 | xavBit(xavI1(p3)))
									} else {
										return m1
									}
								} else {
									return m1
								}
							}()
							return m2
						} else {
							return dm0
						}
					} else {
						return dm0
					}
				}()
				isRo := (!((alAt(fctx, 9) & 1) == 0))
				stFt0 := func() any {
					f0 := func() any { if alEq(lop, alSym("cbz")) { return xavA64SaFtRefine(imap, alHead(br), alTail(br), stOut) }; return stOut }()
					f1 := func() any { if (((!(dm == 0)) || (dOff < 0)) && alEqual(bcc, "ne")) { return xavA64SaStClearMask(f0, dm, dOff) }; return f0 }()
					f2a := func() any {
						if (alTruthy(isBc) &&
							alEqual(bcc, "ne") &&
							(!((alAt(f1, 0) & 1024) == 0)) &&
							alTruthy(xavA64SaEdgeNt5P(imap, alHead(br), alWrap((alTail(br) - 1)), true))) {
							return alPut(f1, 9, (alAt(f1, 9) | 8796093022208))
						} else {
							return f1
						}
					}()
					f2b := func() any { if (alTruthy(isBc) && alTruthy(hasGen) && alEqual(bcc, "ne")) { return xavA64SaEqSmallClear(f2a, imap, alHead(br), alWrap((alTail(br) - 1)), true) }; return f2a }()
					f2 := func() any { if (alTruthy(isBc) && alTruthy(hasGen) && alEqual(bcc, "ne")) { return xavA64SaMarkNt5(f2b, imap, alHead(br), alWrap((alTail(br) - 1)), true) }; return f2b }()
					if (alEq(lop, alSym("cbnz")) && alEqual(xavI1(lastIns), 0) && ((alAt(f2, 9) & 2147483648) == 0)) {
						return alPut(f2, 9, (alAt(f2, 9) | 2147483648))
					} else {
						return f2
					}
				}()
				stFt := func() any { if alTruthy(isRo) { return xavA64SaRefineRoUbnd(stFt0, imap, alHead(br), alWrap((alTail(br) - 1)), nil) }; return stFt0 }()
				stTk0 := func() any {
					if (((!(dm == 0)) || (dOff < 0)) && alEqual(bcc, "eq")) {
						return xavA64SaStClearMask(stOut, dm, dOff)
					} else if (alEq(lop, alSym("cbz")) && alEqual(xavI1(lastIns), 0) && ((alAt(stOut, 9) & 2147483648) == 0)) {
						return alPut(stOut, 9, (alAt(stOut, 9) | 2147483648))
					} else if (alEq(lop, alSym("cbnz")) &&
						alEqual(xavI1(lastIns), 0) &&
						((alShr(alAt(stOut, 9), 32) & 31) < 29)) {
						return xavA64SaStClearReg(stOut, (alShr(alAt(stOut, 9), 32) & 31), 0, true)
					} else if (alEq(lop, alSym("cbnz")) &&
						alEqual(xavI1(lastIns), 0) &&
						(!(soOut == nil)) &&
						alHas(soOut, 200) &&
						(alGet(soOut, 200) < 0)) {
						return xavA64SaStClearReg(stOut, 31, alGet(soOut, 200), nil)
					} else {
						return stOut
					}
				}()
				stTk1 := func() any {
					if (alTruthy(isBc) &&
						alEqual(bcc, "eq") &&
						(!((alAt(stTk0, 0) & 1024) == 0)) &&
						alTruthy(xavA64SaEdgeNt5P(imap, alHead(br), alWrap((alTail(br) - 1)), true))) {
						return alPut(stTk0, 9, (alAt(stTk0, 9) | 8796093022208))
					} else {
						return stTk0
					}
				}()
				stTk2 := func() any { if (alTruthy(isBc) && alTruthy(hasGen) && alEqual(bcc, "eq")) { return xavA64SaEqSmallClear(stTk1, imap, alHead(br), alWrap((alTail(br) - 1)), true) }; return stTk1 }()
				stTk3 := func() any { if (alTruthy(isBc) && alTruthy(hasGen) && alEqual(bcc, "eq")) { return xavA64SaMarkNt5(stTk2, imap, alHead(br), alWrap((alTail(br) - 1)), true) }; return stTk2 }()
				stTk := func() any { if alTruthy(isRo) { return xavA64SaRefineRoUbnd(stTk3, imap, alHead(br), alWrap((alTail(br) - 1)), true) }; return stTk3 }()
				if (((!(alEq(stFt, stOut))) || (!(alEq(stTk, stOut)))) && (ft < nth(2, cfg))) {
					m0, inq0 := xavA64SaPushQ([]any{ft}, stFt, inM, inq1)
					other := func() any {
						if (pairp(succs) && (alHead(succs) == ft)) {
							return alTail(succs)
						} else if (pairp(succs) && pairp(alTail(succs)) && (alHead(alTail(succs)) == ft)) {
							return []any{alHead(succs)}
						} else {
							return succs
						}
					}()
					m1, inq2 := xavA64SaPushQ(other, stTk, m0, inq0)
					return xavA64SaSolve(inq2, m1, cfg, fctx, acc1, alWrap((fuel - 1)))
				} else {
					m1, inq2 := xavA64SaPushQ(succs, stTk, inM, inq1)
					return xavA64SaSolve(inq2, m1, cfg, fctx, acc1, alWrap((fuel - 1)))
				}
			}
		}
	}
}

// Evaluate 8-element summary `(vec gen gout0 gout1 fout0 fout1 meta err-k tc-rd)` of `cfg` in linear time; when multiple
// exact TC slots `512..568` are read without wildcard bit 32, prune slots proven never to reach any return/store/TC-out.
// local
func xavA64SaEvalFn(cfg []any, sums map[any]any, cloGen int64, cloStin int64, cloAstin XaiIntIntMap, retM int64, hasFp bool, xlens XaiStrIntMap, fnFl int64) []any {
	if ((!pairp(cfg)) || (nth(2, cfg) <= 0)) {
		return []any{0, 0, 0, 0, 0, 0, -281474976710658, 0}
	} else {
		p0 := 4504149450301441
		p1 := 2147745824
		fp0 := func() any { if alTruthy(hasFp) { return 72075190519988480 }; return 0 }()
		fp1 := func() any { if alTruthy(hasFp) { return 17596482060544 }; return 0 }()
		fph := func() any { if alTruthy(hasFp) { return 4294901760 }; return 0 }()
		spm0 := xavA64SpmPack(536870912, 0, 31, 0, 31)
		fctx := []any{nth(0, cfg), nth(3, cfg), sums, cloGen, retM, cloStin, 0, cloAstin, xlens, fnFl}
		acc0 := []any{0, 0, 0, 0, 0, 0, -281474976710658, 0}
		tcm0 := 576460751498117120
		res := func() any {
			if (nth(2, cfg) == 1) {
				br := alAt(nth(1, cfg), 0)
				_, acc1, _ := xavA64SaBlkStep(
			fctx,
			alHead(br),
			alHead(br),
			alTail(br),
			p0,
			p1,
			0,
			0,
			0,
			0,
			fp0,
			fp1,
			fph,
			spm0,
			tcm0,
			nil,
			nil,
			0,
			1,
			nil,
			-281474976710657,
			acc0,
		)
				return acc1
			} else {
				st0 := []any{p0, p1, 0, 0, 0, 0, fp0, fp1, fph, spm0, tcm0, nil, nil, 0, 1, nil, -281474976710657}
				return xavA64SaSolve(
					[]any{0},
					alPut(map[any]any{}, 0, st0),
					cfg,
					fctx,
					acc0,
					alWrap((256 + alWrap((nth(2, cfg) * 48)))),
				)
			}
		}()
		tr0 := alAt(res, 7)
		tr8 := (tr0 & 255)
		thi := alWrap(alShl((alShr(tr0, 51) & 255), 51))
		tr1 := func() any {
			if (((tr0 & 4294967296) == 0) && (!(tr8 == 0)) && (!((tr8 & alWrap((tr8 - 1))) == 0))) {
				if (((alAt(res, 5) & 537395712) == 0) &&
					(((alAt(res, 1) | (alAt(res, 2) | (alAt(res, 3) | alAt(res, 4)))) & 550293209600) == 0)) {
					return (thi | ((tr0 & 8589934336) | 2199023255552))
				} else {
					fctx2 := []any{nth(0, cfg), nth(3, cfg), sums, cloGen, retM, cloStin, 1, cloAstin, xlens, fnFl}
					acc2 := []any{0, 0, 0, 0, 0, 0, -281474976710658, 0}
					pr := func() any {
						if (nth(2, cfg) == 1) {
							br := alAt(nth(1, cfg), 0)
							_, a1, _ := xavA64SaBlkStep(
						fctx2,
						alHead(br),
						alHead(br),
						alTail(br),
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						spm0,
						268435456,
						nil,
						nil,
						0,
						1,
						nil,
						-281474976710657,
						acc2,
					)
							return a1
						} else {
							st2 := []any{0, 0, 0, 0, 0, 0, 0, 0, 0, spm0, 268435456, nil, nil, 0, 1, nil, -281474976710657}
							return xavA64SaSolve(
								[]any{0},
								alPut(map[any]any{}, 0, st2),
								cfg,
								fctx2,
								acc2,
								alWrap((256 + alWrap((nth(2, cfg) * 48)))),
							)
						}
					}()
					u8 := xavA64SaSumUsed8(pr)
					s8 := (alAt(pr, 5) & 255)
					return (thi | (((tr0 & 8589934336) | (tr8 & u8)) | (2199023255552 | alWrap(alShl((tr8 & s8), 33)))))
				}
			} else {
				return tr0
			}
		}()
		trh := (alShr(tr0, 8) & 255)
		tr2 := func() any {
			if (((tr0 & 4294967296) == 0) && (!(trh == 0))) {
				if ((alAt(res, 5) & 512) == 0) {
					return (tr1 | 1125899906842624)
				} else {
					fctx3 := []any{nth(0, cfg), nth(3, cfg), sums, cloGen, retM, cloStin, 2, cloAstin, xlens, fnFl}
					acc3 := []any{0, 0, 0, 0, 0, 0, -281474976710658, 0}
					prh := func() any {
						if (nth(2, cfg) == 1) {
							br := alAt(nth(1, cfg), 0)
							_, a1, _ := xavA64SaBlkStep(
						fctx3,
						alHead(br),
						alHead(br),
						alTail(br),
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						0,
						spm0,
						268435456,
						nil,
						nil,
						0,
						1,
						nil,
						-281474976710657,
						acc3,
					)
							return a1
						} else {
							st3 := []any{0, 0, 0, 0, 0, 0, 0, 0, 0, spm0, 268435456, nil, nil, 0, 1, nil, -281474976710657}
							return xavA64SaSolve(
								[]any{0},
								alPut(map[any]any{}, 0, st3),
								cfg,
								fctx3,
								acc3,
								alWrap((256 + alWrap((nth(2, cfg) * 48)))),
							)
						}
					}()
					sh := (alAt(prh, 5) & 255)
					return (tr1 | (1125899906842624 | alWrap(alShl((trh & sh), 42))))
				}
			} else {
				return tr1
			}
		}()
		if (tr2 == tr0) {
			return res
		} else {
			return alNarrow[[]any](alPut(res, 7, tr2))
		}
	}
}

// Pointwise union of two 8-element function summaries (preserves exact TC-sink bits 33..50 only when both sides agree).
// local
func xavA64SaSumOr(a []any, b []any) []any {
	ta := alAt(a, 7)
	tb := alAt(b, 7)
	ha := (alShr(ta, 51) & 255)
	hb := (alShr(tb, 51) & 255)
	tlo := (((ta & 8589934591) | (tb & 8589934591)) | alWrap(alShl(func() any { if (ha > hb) { return ha }; return hb }(), 51)))
	pa := (!((ta & 2199023255552) == 0))
	pb := (!((tb & 2199023255552) == 0))
	qa := (!((ta & 1125899906842624) == 0))
	qb := (!((tb & 1125899906842624) == 0))
	t7a := func() any { if (alTruthy(pa) && alTruthy(pb) && ((tlo & 4294967296) == 0)) { return (tlo | (2199023255552 | alWrap(alShl(((alShr(ta, 33) & 255) | (alShr(tb, 33) & 255)), 33)))) }; return tlo }()
	t7 := func() any { if (alTruthy(qa) && alTruthy(qb) && ((tlo & 4294967296) == 0)) { return (t7a | (1125899906842624 | alWrap(alShl(((alShr(ta, 42) & 255) | (alShr(tb, 42) & 255)), 42)))) }; return t7a }()
	return []any{
		(alAt(a, 0) | alAt(b, 0)),
		(alAt(a, 1) | alAt(b, 1)),
		(alAt(a, 2) | alAt(b, 2)),
		(alAt(a, 3) | alAt(b, 3)),
		(alAt(a, 4) | alAt(b, 4)),
		(alAt(a, 5) | alAt(b, 5)),
		xavA64SaErrkJoin(alAt(a, 6), alAt(b, 6)),
		t7,
	}
}

// Fail-closed top-summary fill for every function in `order` when the module fixpoint exhausts its step fuel.
// local
func xavA64SaFailClosed(order []any, sums map[any]any) (map[any]any, int64, int64, XaiIntIntMap) {
	top := xavA64SaTopSum(255)
	return xavListFold(
		func(acc map[any]any, nm any) map[any]any {
			return alNarrow[map[any]any](alPut(acc, nm, top))
		},
		sums,
		order,
	), alAt(top, 0), 1023, alPut(map[any]any{}, -1, 1023)
}

// Amortized-O(1) callee-first FIFO worklist for module static-label summaries: runs in linear time on arbitrary DAG call
// chains (e.g. 2,000+ deep), converges cyclic and self-recursive call graphs, and fails closed on fuel exhaustion.
// local
func xavA64SaWl(qf []any, qb []any, inq XaiStrSet, cfgm map[any]any, callers map[any]any, sums map[any]any, cloGen int64, cloStin int64, cloAstin XaiIntIntMap, mvSets []any, rmvM XaiStrIntMap, icallLs []any, fpfns XaiStrSet, ataken map[any]any, order []any, wmeta []any, fuel int64) (map[any]any, int64, int64, XaiIntIntMap) {
	if ((qf == nil) && (qb == nil)) {
		return sums, cloGen, cloStin, cloAstin
	} else if (fuel <= 0) {
		return xavA64SaFailClosed(order, sums)
	} else if (qf == nil) {
		return xavA64SaWl(
			reverse(qb),
			nil,
			inq,
			cfgm,
			callers,
			sums,
			cloGen,
			cloStin,
			cloAstin,
			mvSets,
			rmvM,
			icallLs,
			fpfns,
			ataken,
			order,
			wmeta,
			fuel,
		)
	} else {
		nm := alHead(qf)
		qf1 := alTail(qf)
		inq1 := alDel(inq, nm)
		cfg := alMapGetOr(cfgm, nm, nil)
		if ((!pairp(cfg)) || (nth(2, cfg) <= 0)) {
			return xavA64SaWl(
				qf1,
				qb,
				inq1,
				cfgm,
				callers,
				sums,
				cloGen,
				cloStin,
				cloAstin,
				mvSets,
				rmvM,
				icallLs,
				fpfns,
				ataken,
				order,
				wmeta,
				alWrap((fuel - 1)),
			)
		} else {
			old := alMapGetOr(sums, nm, nil)
			fnFl := (func() any { if alHas(alAt(wmeta, 1), nm) { return 1 }; return 0 }() | func() any { if alHas(alAt(wmeta, 2), nm) { return 2 }; return 0 }())
			raw := xavA64SaEvalFn(
				cfg,
				sums,
				cloGen,
				cloStin,
				cloAstin,
				xavA64SaFnRetM(nm, mvSets, rmvM),
				alHas(fpfns, nm),
				alAt(wmeta, 0),
				fnFl,
			)
			nv := func() any { if (old == nil) { return raw }; return xavA64SaSumOr(old, raw) }()
			if (((old == nil) && alTruthy(xavA64SaSumZeroP(nv))) ||
				((!(old == nil)) && alTruthy(xavA64SaSumEqP(nv, old)))) {
				return xavA64SaWl(
					qf1,
					qb,
					inq1,
					cfgm,
					callers,
					sums,
					cloGen,
					cloStin,
					cloAstin,
					mvSets,
					rmvM,
					icallLs,
					fpfns,
					ataken,
					order,
					wmeta,
					alWrap((fuel - 1)),
				)
			} else {
				hasAt := (alLen(ataken) > 0)
				cg1 := func() any { if ((!alTruthy(hasAt)) || alHas(ataken, nm)) { return (cloGen | alAt(nv, 0)) }; return cloGen }()
				stM := (alAt(nv, 5) & 1023)
				cs1 := func() any { if alHas(ataken, nm) { return (cloStin | stM) }; return cloStin }()
				ca1 := func() any {
					if (alHas(ataken, nm) && (!(stM == 0))) {
						ar := alGet(ataken, nm)
						ov := alMapGetOr(cloAstin, ar, 0)
						nv2 := (ov | stM)
						if (nv2 == ov) {
							return cloAstin
						} else {
							return alPut(cloAstin, ar, nv2)
						}
					} else {
						return cloAstin
					}
				}()
				csWl := func() any { if alHas(alAt(wmeta, 3), nm) { return alCons(nm, alMapGetOr(callers, nm, nil)) }; return alMapGetOr(callers, nm, nil) }()
				qb1, inq2 := xavA64SaWlEnq(csWl, alAt(wmeta, 4), qb, inq1)
				qb2, inq3 := func() any { if (((!(cg1 == cloGen)) || (!(cs1 == cloStin)) || (!(alEq(ca1, cloAstin)))) && pairp(icallLs)) { return xavA64SaWlEnq(icallLs, alAt(wmeta, 4), qb1, inq2) }; return alValues(qb1, inq2) }()
				return xavA64SaWl(
					qf1,
					qb2,
					inq3,
					cfgm,
					callers,
					alPut(sums, nm, nv),
					cg1,
					cs1,
					ca1,
					mvSets,
					rmvM,
					icallLs,
					fpfns,
					ataken,
					order,
					wmeta,
					alWrap((fuel - 1)),
				)
			}
		}
	}
}

// Collect `(values adr-fns icall-set fp-set ataken ext-clo t5-preds (vec ro-set selfrec wr-set))` across `cfgs`.
// local
func xavA64SaCollect(cfgs []any, cfgm map[any]any, adrFns []any, icalls XaiStrSet, fpfns XaiStrSet, ataken map[any]any, extClo bool, t5p XaiStrIntMap, roSet XaiStrSet, selfrec XaiStrSet, wrSet XaiStrSet) ([]any, XaiStrSet, XaiStrSet, map[any]any, bool, XaiStrIntMap, []any) {
	if (cfgs == nil) {
		return adrFns, icalls, fpfns, ataken, extClo, t5p, []any{roSet, selfrec, wrSet}
	} else {
		c := alHead(cfgs)
		cfg := alTail(c)
		if (!pairp(cfg)) {
			return xavA64SaCollect(
				alTail(cfgs),
				cfgm,
				adrFns,
				icalls,
				fpfns,
				ataken,
				extClo,
				t5p,
				roSet,
				selfrec,
				wrSet,
			)
		} else {
			nm := alHead(c)
			tk := xavA64SaT5PredKind(cfg)
			fl, at1, ex1 := xavA64SaScanFn(nth(0, cfg), 0, alLen(nth(0, cfg)), 0, nm, cfgm, ataken, extClo)
			return xavA64SaCollect(
				alTail(cfgs),
				cfgm,
				func() any { if ((fl & 1) == 0) { return adrFns }; return alCons(nm, adrFns) }(),
				func() any { if ((fl & 2) == 0) { return icalls }; return alPut(icalls, nm, true) }(),
				func() any { if ((fl & 4) == 0) { return fpfns }; return alPut(fpfns, nm, true) }(),
				at1,
				ex1,
				func() any { if (tk == 0) { return t5p }; return alPut(t5p, nm, tk) }(),
				func() any { if ((fl & 72) == 72) { return alPut(roSet, nm, true) }; return roSet }(),
				func() any { if ((fl & 16) == 0) { return selfrec }; return alPut(selfrec, nm, true) }(),
				func() any { if ((fl & 32) == 0) { return wrSet }; return alPut(wrSet, nm, true) }(),
			)
		}
	}
}

// Precompute once per module `(vec sums clo-gen icalls fpfns clo-stin clo-astin t5-preds ro-set has-tcout xstr-lens)`:
// per-function static-label generation, pass-through transfer, arity-scoped closure sinks, bounded literal lengths, and flags.
func xavA64BuildSaRet(cfgs []any, cfgm map[any]any, mvSets []any, rmvM XaiStrIntMap, mirFns []any, lmod any) []any {
	adrFns, icalls, fpfns0, ataken, extClo, t5p, sets3 := xavA64SaCollect(
	cfgs,
	cfgm,
	nil,
	map[any]any{},
	map[any]any{},
	map[any]any{},
	nil,
	map[any]any{},
	map[any]any{},
	map[any]any{},
	map[any]any{},
)
	roSet := alAt(sets3, 0)
	selfrec := alAt(sets3, 1)
	wrSet := alAt(sets3, 2)
	if ((adrFns == nil) && (!alTruthy(extClo))) {
		return []any{map[any]any{}, 0, icalls, fpfns0, 0, map[any]any{}, t5p, roSet, nil, map[any]any{}}
	} else {
		order0, callers := xavA64CgOrderCallers(cfgs, cfgm)
		xlens := xavA64BuildXstrLens(mirFns, lmod, roSet)
		icallLs := mapKeys(icalls)
		order, need := xavA64SaPruneOrder(order0, adrFns, callers, cfgm, icalls, icallLs, ataken, extClo)
		wmeta := []any{xlens, roSet, wrSet, selfrec, need}
		fpSeeds := func() any { if (alLen(fpfns0) == 0) { return nil }; return append(mapKeys(fpfns0), icallLs) }()
		fpfns1 := xavListFold(
			func(acc XaiStrSet, nm any) XaiStrSet {
				return alNarrow[XaiStrSet](alPut(acc, nm, true))
			},
			fpfns0,
			fpSeeds,
		)
		fpfns := func() any { if (fpSeeds == nil) { return fpfns1 }; return xavA64SaFpBfs(fpSeeds, nil, callers, fpfns1) }()
		inq0 := xavListFold(
			func(acc XaiStrSet, nm any) XaiStrSet {
				return alNarrow[XaiStrSet](alPut(acc, nm, true))
			},
			map[any]any{},
			order,
		)
		cg0 := func() any { if alTruthy(extClo) { return alAt(xavA64SaTopSum(255), 0) }; return 0 }()
		cs0 := func() any { if alTruthy(extClo) { return 1023 }; return 0 }()
		ca0 := func() any { if alTruthy(extClo) { return alPut(map[any]any{}, -1, 1023) }; return map[any]any{} }()
		sums, cloGen, cloStin, cloAstin := xavA64SaWl(
	order,
	nil,
	inq0,
	cfgm,
	callers,
	map[any]any{},
	cg0,
	cs0,
	ca0,
	mvSets,
	rmvM,
	icallLs,
	fpfns,
	ataken,
	order,
	wmeta,
	alWrap((256 + alWrap((32 * xavListLen(order))))),
)
		hasTco := alOr(
			(!((cloGen & 1099511627776) == 0)),
			func() any {
				return alMapFold(func(b bool, _k any, v []any) bool {
					return (alTruthy(b) || (!((alAt(v, 0) & 1099511627776) == 0)))
				}, nil, sums)
			},
		)
		return []any{sums, cloGen, icalls, fpfns, cloStin, cloAstin, t5p, roSet, hasTco, xlens}
	}
}

// Packed 41-bit static-label taint returned by call `ins` (`bl` or `blr`) from state `st` and `ctx` in O(1): applies
// the precomputed module summary (`sums`/`clo-gen`) and runtime field-reader pass-through (`xav-a64-rt-sa-pass-mask`)
// to caller's tainted GPR, FP, and TC extra-argument inputs with zero per-call callee re-walks.
func xavA64CallSaPack(ins []any, st []any, ctx []any) int64 {
	op := alHead(ins)
	saInfo := alAt(ctx, 9)
	sums := alAt(saInfo, 0)
	cloGen := alAt(saInfo, 1)
	if alEq(op, alSym("blr")) {
		return cloGen
	} else {
		tgt := xavI1(ins)
		if (!stringp(tgt)) {
			return cloGen
		} else if (alEqual(tgt, "rt_call_clo") || alEqual(tgt, "rt_b_funcall") || alEqual(tgt, "rt_b_apply")) {
			return cloGen
		} else if alTruthy(xavStrStartsWithP(tgt, "rt_")) {
			pm := xavA64RtSaPassMask(tgt)
			saAll := ((alAt(st, 25) & 1073741823) | alShr(alAt(st, 25), 30))
			if ((!(pm == 0)) && (!((saAll & pm) == 0))) {
				return 1
			} else {
				return 0
			}
		} else {
			sv := alMapGetOr(sums, tgt, nil)
			fsaCs := (alAt(st, 28) & 4294902015)
			fpKeep := func() any { if ((!(fsaCs == 0)) && (!(alHas(alAt(saInfo, 3), tgt)))) { return alWrap(alShl(fsaCs, 8)) }; return 0 }()
			if (sv == nil) {
				return fpKeep
			} else {
				saRaw := alAt(st, 25)
				t5Trap := (alMapGetOr(alAt(saInfo, 6), tgt, 0) == 2)
				saHi := func() any { if alTruthy(t5Trap) { return (alShr(saRaw, 30) & 1073741822) }; return alShr(saRaw, 30) }()
				sa8 := (((saRaw & 1073741823) | saHi) & 255)
				fin := func() any { if (fsaCs == 0) { return 0 }; return 256 }()
				trSv := func() any {
					if (alLen(sv) >= 8) {
						tr7 := alAt(sv, 7)
						return ((tr7 & 8589934591) | alWrap(alShl((alShr(tr7, 51) & 255), 51)))
					} else {
						return 8589934591
					}
				}()
				tcin := func() any { if alTruthy(xavA64TcfHitsRdP(alAt(st, 24), trSv)) { return 512 }; return 0 }()
				in10 := (sa8 | (fin | tcin))
				x1GenOnly := func() any { if ((!((alAt(sv, 0) & 2) == 0)) && (((alShr(alAt(sv, 1), 10) & 1023) & in10) == 0)) { return 2199023255552 }; return 0 }()
				x0Hi := func() any {
					if ((!((alAt(sv, 0) & 1) == 0)) &&
						(((alAt(sv, 1) & 1023) & in10) == 0) &&
						((alAt(sv, 0) & 2199023255552) == 0)) {
						return 8796093022208
					} else {
						return 0
					}
				}()
				x1Hi := func() any { if ((!(x1GenOnly == 0)) && ((alAt(sv, 0) & 4398046511104) == 0)) { return 4398046511104 }; return 0 }()
				return (x0Hi | (x1Hi | (x1GenOnly | (fpKeep | (xavA64SaEvalSum(sv, in10) & 1152914907537080319)))))
			}
		}
	}
}

// Build an AArch64 R1-R4 GC-root abstract state vector (16 slots):
//   5: nfx (non-fixnum tagged mask), 12: cmp-fx-m (bitmask of GPRs proven fixnum on eq/cbz),
//   14: pfix (proven-fixnum mask: (w & 7) == 0), 15: orr-m (map rd -> bitmask of orr-r inputs for combined tag checks).
// local
func xavA64GcMk(sp int64, fr bool, fp int64, hn int64, rr int64, nfx int64, am int64, vn int64, sl XaiIntIntMap, cs XaiIntIntMap, cd int64, csl XaiIntIntMap, cfxm int64, cinv int64, pfix int64, orrm XaiIntIntMap) []any {
	return []any{sp, fr, fp, hn, rr, nfx, am, vn, sl, cs, cd, csl, cfxm, cinv, pfix, orrm}
}

// True when AIR parameter fact list `fs` carries the verified `fix` fact.
// local
func xavA64GcFactsFixP(fs any) bool {
	if (!pairp(fs)) {
		return nil
	} else if alEqual(xavAirId(alHead(fs)), "fix") {
		return true
	} else {
		return xavA64GcFactsFixP(alTail(fs))
	}
}

// Compute `(values gpr-pfix extra-pfix)` bitmasks from verified AIR-L parameter list `ps` (`(name ty [facts])`):
// `gpr-pfix` bits `0..7` cover `x0..x7`, `extra-pfix` bit `k` covers TC extra-arg `k` at `[x28 + 512 + 8*k]`.
// local
func xavA64GcAirPfixLoop(ps any, g int64, gm int64, em int64) (int64, int64) {
	if (!pairp(ps)) {
		return gm, em
	} else {
		p := alHead(ps)
		ty := func() any { if (pairp(p) && pairp(alTail(p))) { return nth(1, p) }; return nil }()
		isFp := alOr(xavT2RepFpP(ty), func() any { return xavT2RepSimdP(ty) })
		fs := func() any { if (pairp(p) && (xavListLen(p) >= 3)) { return nth(2, p) }; return nil }()
		isVal := alEqual(xavAirId(ty), "val")
		isFx := alAnd(isVal, func() any { return xavA64GcFactsFixP(fs) })
		if alTruthy(isFp) {
			return xavA64GcAirPfixLoop(alTail(ps), g, gm, em)
		} else {
			ngm := func() any { if (alTruthy(isFx) && (g < 8)) { return (gm | xavBit(g)) }; return gm }()
			nem := func() any { if (alTruthy(isFx) && (g >= 8) && (g < 60)) { return (em | xavBit(alWrap((g - 8)))) }; return em }()
			return xavA64GcAirPfixLoop(alTail(ps), alWrap((g + 1)), ngm, nem)
		}
	}
}

// Collect MIR labels of sibling functions whose verified AIR-L calls carry `(facts fix)` (already checked by AIR verifier).
// local
func xavA64GcScanFixcallsInsts(insts any, acc XaiStrSet) XaiStrSet {
	if (!pairp(insts)) {
		return acc
	} else {
		it := alHead(insts)
		acc1 := func() any {
			if (pairp(it) && alEqual(xavAirId(alHead(it)), "=") && (xavListLen(it) >= 4)) {
				rhs := nth(2, it)
				rop := func() any { if pairp(rhs) { return xavAirId(alHead(rhs)) }; return "" }()
				callee := func() any {
					if ((alEqual(rop, "call") || alEqual(rop, "call.u")) &&
						pairp(alTail(rhs)) &&
						pairp(nth(1, rhs)) &&
						alEqual(xavAirId(alHead(nth(1, rhs))), "sym")) {
						return xavAirId(nth(1, nth(1, rhs)))
					} else {
						return nil
					}
				}()
				if (stringp(callee) && alTruthy(xavA64GcInstHasFixFactP(alTail(alTail(alTail(it)))))) {
					return alPut(acc, callee, true)
				} else {
					return acc
				}
			} else {
				return acc
			}
		}()
		return xavA64GcScanFixcallsInsts(alTail(insts), acc1)
	}
}

// True when trailing clauses of an AIR `(= ...)` form include `(facts ... fix ...)`.
// local
func xavA64GcInstHasFixFactP(clauses any) bool {
	if (!pairp(clauses)) {
		return nil
	} else if (pairp(alHead(clauses)) &&
		alEqual(xavAirId(alHead(alHead(clauses))), "facts") &&
		alTruthy(xavA64GcFactsFixP(alTail(alHead(clauses))))) {
		return true
	} else {
		return xavA64GcInstHasFixFactP(alTail(clauses))
	}
}

// Scan all blocks of AIR-L functions `afns` for verified `(facts fix)` direct call targets.
// local
func xavA64GcScanFixcallsBlks(blks any, acc XaiStrSet) XaiStrSet {
	if (!pairp(blks)) {
		return acc
	} else {
		b := alHead(blks)
		return xavA64GcScanFixcallsBlks(
			alTail(blks),
			func() any { if (pairp(b) && alEqual(xavAirId(alHead(b)), "block") && (xavListLen(b) >= 4)) { return xavA64GcScanFixcallsInsts(alTail(alTail(alTail(b))), acc) }; return acc }(),
		)
	}
}

// Collect local SSA names in `afn` proven to be tagged fixnums (`(fix)` params, `h.const (i ...)`, `l.fix.word`, `(facts ... fix)`).
// local
func xavA64GcFnFixVarsParams(ps any, acc XaiStrSet) XaiStrSet {
	if (!pairp(ps)) {
		return acc
	} else {
		p := alHead(ps)
		nm := func() any { if pairp(p) { return xavAirId(alHead(p)) }; return nil }()
		fs := func() any { if (pairp(p) && (xavListLen(p) >= 3)) { return nth(2, p) }; return nil }()
		return xavA64GcFnFixVarsParams(
			alTail(ps),
			func() any { if (stringp(nm) && alTruthy(xavA64GcFactsFixP(fs))) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// Scan instructions of one block to add proven-fixnum SSA destinations into `acc` (consulting GFP `cand` for calls).
// local
func xavA64GcFnFixVarsInsts(insts any, cand XaiStrIntMap, acc XaiStrSet) XaiStrSet {
	if (!pairp(insts)) {
		return acc
	} else {
		it := alHead(insts)
		acc1 := func() any {
			if (pairp(it) && alEqual(xavAirId(alHead(it)), "=") && (xavListLen(it) >= 3)) {
				dst := nth(1, it)
				rhs := nth(2, it)
				rop := func() any { if pairp(rhs) { return xavAirId(alHead(rhs)) }; return "" }()
				cm := func() any {
					if ((alEqual(rop, "call") || alEqual(rop, "call.u")) &&
						pairp(alTail(rhs)) &&
						pairp(nth(1, rhs)) &&
						alEqual(xavAirId(alHead(nth(1, rhs))), "sym")) {
						return alMapGetOr(cand, xavAirId(nth(1, nth(1, rhs))), 0)
					} else {
						return 0
					}
				}()
				if (pairp(dst) && pairp(alHead(dst))) {
					if (cm > 0) {
						return xavA64GcMvCallFix(dst, 0, cm, acc)
					} else {
						return acc
					}
				} else {
					dnm := func() any { if pairp(dst) { return xavAirId(alHead(dst)) }; return nil }()
					isFx := alOr(
						(!((cm & 1) == 0)),
						func() any {
							return alOr(
								alEqual(rop, "l.fix.word"),
								func() any {
									return alOr(
										(alEqual(rop, "h.const") &&
											pairp(alTail(rhs)) &&
											pairp(nth(1, rhs)) &&
											alEqual(xavAirId(alHead(nth(1, rhs))), "i")),
										func() any {
											return alOr(
												alAnd(
													(alEqual(rop, "h.refine") || alEqual(rop, "l.copy") || alEqual(rop, "h.copy")),
													func() any {
														return alAnd(
															pairp(alTail(rhs)),
															func() any {
																return func() any {
																	sn := xavAirId(nth(1, rhs))
																	return (stringp(sn) && alHas(acc, sn))
																}()
															},
														)
													},
												),
												func() any {
													return xavA64GcInstHasFixFactP(alTail(alTail(alTail(it))))
												},
											)
										},
									)
								},
							)
						},
					)
					if (stringp(dnm) && alTruthy(isFx)) {
						return alPut(acc, dnm, true)
					} else {
						return acc
					}
				}
			} else {
				return acc
			}
		}()
		return xavA64GcFnFixVarsInsts(alTail(insts), cand, acc1)
	}
}

// Scan all blocks of `afn` for proven-fixnum SSA names (entry/block params and instructions, one pass).
// local
func xavA64GcFnFixVarsBlksRaw(blks any, cand XaiStrIntMap, acc XaiStrSet) XaiStrSet {
	if (!pairp(blks)) {
		return acc
	} else {
		b := alHead(blks)
		if (pairp(b) && alEqual(xavAirId(alHead(b)), "block") && (xavListLen(b) >= 4)) {
			a1 := xavA64GcFnFixVarsParams(nth(2, b), acc)
			return xavA64GcFnFixVarsBlksRaw(
				alTail(blks),
				cand,
				xavA64GcFnFixVarsInsts(alTail(alTail(alTail(b))), cand, a1),
			)
		} else {
			return xavA64GcFnFixVarsBlksRaw(alTail(blks), cand, acc)
		}
	}
}

// Iterate instruction + non-entry non-handler block-parameter fixnum closure to fixpoint (bounded by `rem` rounds).
// local
func xavA64GcFnFixVarsFp(blks any, cand XaiStrIntMap, jmap map[any]any, bad XaiStrSet, acc XaiStrSet, rem int64) XaiStrSet {
	if (rem <= 0) {
		return acc
	} else {
		a1 := xavA64GcFnFixVarsBlksRaw(blks, cand, acc)
		a2, _ := xavA64GcBparamFixSweep(blks, jmap, bad, a1, nil)
		if (alLen(a2) == alLen(acc)) {
			return a2
		} else {
			return xavA64GcFnFixVarsFp(blks, cand, jmap, bad, a2, alWrap((rem - 1)))
		}
	}
}

// Scan all blocks of `afn` for proven-fixnum SSA names, closing over copies, direct calls, and non-entry non-handler phis.
// local
func xavA64GcFnFixVarsBlks(blks any, cand XaiStrIntMap, acc XaiStrSet) XaiStrSet {
	a1 := xavA64GcFnFixVarsBlksRaw(blks, cand, acc)
	if (!(alTruthy(xavA64GcAnyNonentryBparamsP(blks, nil)))) {
		a2 := xavA64GcFnFixVarsBlksRaw(blks, cand, a1)
		if (alLen(a2) == alLen(a1)) {
			return a2
		} else {
			return xavA64GcFnFixVarsFp(blks, cand, map[any]any{}, map[any]any{}, a2, 6)
		}
	} else {
		jmap, bad := xavA64GcCollectBparamCfg(blks, nil, map[any]any{}, map[any]any{})
		return xavA64GcFnFixVarsFp(blks, cand, jmap, bad, a1, 8)
	}
}

// Return the last element of non-empty list `xs`, or nil.
// local
func xavA64GcLastElem(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xavA64GcLastElem(alTail(xs))
	}
}

// Return `t` when every parameter/return type in AIR-L return-type list `rtys` is `"val"` (so return index == GPR `x0..x7`).
// local
func xavA64GcAllValRtysP(rtys any) bool {
	if (!pairp(rtys)) {
		return true
	} else if alEqual(xavAirId(alHead(rtys)), "val") {
		return xavA64GcAllValRtysP(alTail(rtys))
	} else {
		return nil
	}
}

// Compute 8-bit proven-fixnum bitmask (`x0..x7`) of `ret`/`ret.u` operands `args` given proven-fixnum SSA set `fvars`.
// local
func xavA64GcRetArgsFixMask(args any, i int64, fvars XaiStrSet, acc int64) int64 {
	if ((!pairp(args)) || (i >= 8)) {
		return acc
	} else {
		arg := alHead(args)
		isFx := alOr(
			(pairp(arg) && alEqual(xavAirId(alHead(arg)), "i")),
			func() any {
				return func() any {
					vn := xavAirId(arg)
					return (stringp(vn) && alHas(fvars, vn))
				}()
			},
		)
		return xavA64GcRetArgsFixMask(
			alTail(args),
			alWrap((i + 1)),
			fvars,
			func() any { if alTruthy(isFx) { return (acc | xavBit(i)) }; return acc }(),
		)
	}
}

// Intersect 8-bit proven-fixnum return bitmask (`x0..x7`) across every `ret`/`tailcall` terminator in `blks`.
// local
func xavA64GcFnRetsFixMask(blks any, fvars XaiStrSet, cand XaiStrIntMap, acc int64) int64 {
	if ((!pairp(blks)) || (acc == 0)) {
		return acc
	} else {
		b := alHead(blks)
		if (!(pairp(b) && alEqual(xavAirId(alHead(b)), "block") && (xavListLen(b) >= 4))) {
			return xavA64GcFnRetsFixMask(alTail(blks), fvars, cand, acc)
		} else {
			tm := xavA64GcLastElem(alTail(alTail(alTail(b))))
			top := func() any { if pairp(tm) { return xavAirId(alHead(tm)) }; return "" }()
			if (alEqual(top, "ret") || alEqual(top, "ret.u")) {
				return xavA64GcFnRetsFixMask(
					alTail(blks),
					fvars,
					cand,
					(acc & xavA64GcRetArgsFixMask(alTail(tm), 0, fvars, 0)),
				)
			} else if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) {
				tc := func() any { if (pairp(alTail(tm)) && pairp(nth(1, tm)) && alEqual(xavAirId(alHead(nth(1, tm))), "sym")) { return xavAirId(nth(1, nth(1, tm))) }; return "" }()
				return xavA64GcFnRetsFixMask(alTail(blks), fvars, cand, (acc & alMapGetOr(cand, tc, 0)))
			} else if (alEqual(top, "tailcall.rt") || alEqual(top, "tailcall.clo")) {
				return 0
			} else {
				return xavA64GcFnRetsFixMask(alTail(blks), fvars, cand, acc)
			}
		}
	}
}

// True when block list `blks` contains at least one `(block ...)` form (excluding body-less `extern` declarations).
// local
func xavA64GcHasBlkP(blks any) bool {
	if (!pairp(blks)) {
		return nil
	} else if (pairp(alHead(blks)) &&
		alEqual(xavAirId(alHead(alHead(blks))), "block") &&
		(xavListLen(alHead(blks)) >= 4)) {
		return true
	} else {
		return xavA64GcHasBlkP(alTail(blks))
	}
}

// Collect all defined AIR-L functions (with >= 1 block) having `val` or all-`val` MV return signature mapped to `255` for GFP.
// local
func xavA64GcAirFnMasks(afns any, acc XaiStrIntMap) XaiStrIntMap {
	if (!pairp(afns)) {
		return acc
	} else {
		f := alHead(afns)
		fnm := func() any { if (pairp(f) && (xavListLen(f) >= 6)) { return xavAirId(nth(1, f)) }; return nil }()
		rtys := func() any { if (pairp(f) && (xavListLen(f) >= 6)) { return nth(4, f) }; return nil }()
		ok := alAnd(
			alOr(
				alEqual(xavAirId(rtys), "val"),
				func() any {
					return alAnd(pairp(rtys), func() any { return xavA64GcAllValRtysP(rtys) })
				},
			),
			func() any {
				return xavA64GcHasBlkP(alTail(alTail(alTail(alTail(f)))))
			},
		)
		return xavA64GcAirFnMasks(
			alTail(afns),
			func() any { if (stringp(fnm) && alTruthy(ok)) { return alPut(acc, fnm, 255) }; return acc }(),
		)
	}
}

// Insert target block names from `(bname . args)` pairs `refs` into `hset`.
// local
func xavA64GcAddRefNames(refs []any, hset XaiStrSet) XaiStrSet {
	if (refs == nil) {
		return hset
	} else {
		return xavA64GcAddRefNames(alTail(refs), alPut(hset, alHead(alHead(refs)), true))
	}
}

// Record `(blk bname ...)` instruction operands in `insts` into `hset` so unwind/handler targets stay excluded.
// local
func xavA64GcBlkOpndsSet(insts any, hset XaiStrSet) XaiStrSet {
	if (!pairp(insts)) {
		return hset
	} else {
		it := alHead(insts)
		rhs := func() any { if (pairp(it) && alEqual(xavAirId(alHead(it)), "=") && (xavListLen(it) >= 3)) { return nth(2, it) }; return it }()
		refs := func() any { if pairp(rhs) { return xavAirCollectBlkOpndsLoop(alTail(rhs), nil) }; return nil }()
		return xavA64GcBlkOpndsSet(alTail(insts), xavA64GcAddRefNames(refs, hset))
	}
}

// Append `(bname . args)` terminator edges `refs` into `jmap` (`bname -> list of arg-lists`).
// local
func xavA64GcAddEdges(refs []any, jmap map[any]any) map[any]any {
	if (refs == nil) {
		return jmap
	} else {
		r := alHead(refs)
		bn := alHead(r)
		return xavA64GcAddEdges(alTail(refs), alPut(jmap, bn, alCons(alTail(r), alMapGetOr(jmap, bn, nil))))
	}
}

// Extract outgoing `(bname . args)` edges from raw AIR-L terminator `tm` (`jump`, `br`, `switch`).
// local
func xavA64GcBparamTermEdges(tm any) []any {
	if (!pairp(tm)) {
		return nil
	} else {
		op := xavAirId(alHead(tm))
		args := alTail(tm)
		if (alEqual(op, "jump") && pairp(args)) {
			if pairp(alHead(args)) {
				ok, r, _ := xavAirParseBlkRef(alHead(args))
				if alTruthy(ok) {
					return []any{r}
				} else {
					panic("non-exhaustive")
				}
			} else {
				bn := xavAirId(alHead(args))
				if stringp(bn) {
					return []any{alCons(bn, alTail(args))}
				} else {
					panic("non-exhaustive")
				}
			}
		} else if (alEqual(op, "br") && (xavListLen(args) == 3)) {
			ok1, r1, _ := xavAirParseBlkRef(nth(1, args))
			ok2, r2, _ := xavAirParseBlkRef(nth(2, args))
			return append(
				func() any { if alTruthy(ok1) { return []any{r1} }; return nil }(),
				func() any { if alTruthy(ok2) { return []any{r2} }; return nil }(),
			)
		} else if (alEqual(op, "switch") &&
			(xavListLen(args) >= 3) &&
			pairp(nth(2, args)) &&
			alEqual(xavAirId(alHead(nth(2, args))), "default") &&
			pairp(alTail(nth(2, args)))) {
			okA, arefs, _ := func() any { if (nth(1, args) == nil) { return alValues(true, nil, nil) }; return xavAirParseSwArms(nth(1, args), nil) }()
			okD, dref, _ := xavAirParseBlkRef(nth(1, nth(2, args)))
			return append(
				func() any { if alTruthy(okD) { return []any{dref} }; return nil }(),
				func() any { if alTruthy(okA) { return arefs }; return nil }(),
			)
		} else {
			return nil
		}
	}
}

// Collect `(values jmap bad-blks)` across `blks`: incoming `jump`/`br`/`switch` edge-arg lists plus entry/handler set.
// local
func xavA64GcCollectBparamCfg(blks any, seenEntry bool, jmap map[any]any, bad XaiStrSet) (map[any]any, XaiStrSet) {
	if (!pairp(blks)) {
		return jmap, bad
	} else {
		b := alHead(blks)
		if (!(pairp(b) && alEqual(xavAirId(alHead(b)), "block") && (xavListLen(b) >= 4))) {
			return xavA64GcCollectBparamCfg(alTail(blks), seenEntry, jmap, bad)
		} else {
			bn := xavAirId(nth(1, b))
			body := alTail(alTail(alTail(b)))
			tm := xavA64GcLastElem(body)
			j1 := xavA64GcAddEdges(xavA64GcBparamTermEdges(tm), jmap)
			__th_1 := func() any { if (stringp(bn) && ((!alTruthy(seenEntry)) || alTruthy(xavA64GcBlkHandlerP(b)))) { return alPut(bad, bn, true) }; return bad }()
			__th_2 := xavA64GcBlkOpndsSet(body, __th_1)
			return xavA64GcCollectBparamCfg(alTail(blks), true, j1, __th_2)
		}
	}
}

// True when every incoming edge in `edges` supplies a proven-fixnum operand (`(i ...)` or in `fvars`) at slot `idx`.
// local
func xavA64GcEdgesAllFixP(edges any, idx int64, fvars XaiStrSet) bool {
	if (!pairp(edges)) {
		return true
	} else {
		args := alHead(edges)
		if (pairp(args) && (xavListLen(args) > idx)) {
			arg := nth(idx, args)
			ok := alOr(
				(pairp(arg) && alEqual(xavAirId(alHead(arg)), "i")),
				func() any {
					return func() any {
						vn := xavAirId(arg)
						return (stringp(vn) && alHas(fvars, vn))
					}()
				},
			)
			if alTruthy(ok) {
				return xavA64GcEdgesAllFixP(alTail(edges), idx, fvars)
			} else {
				panic("non-exhaustive")
			}
		} else {
			panic("non-exhaustive")
		}
	}
}

// Add `val` block parameters of `ps` whose incoming edges in `edges` all pass proven-fixnum values into `fvars`.
// local
func xavA64GcBparamFixPs(ps any, idx int64, edges any, fvars XaiStrSet, chg bool) (XaiStrSet, bool) {
	if (!pairp(ps)) {
		return fvars, chg
	} else {
		p := alHead(ps)
		nm := func() any { if pairp(p) { return xavAirId(alHead(p)) }; return nil }()
		ty := func() any { if (pairp(p) && pairp(alTail(p))) { return xavAirId(nth(1, p)) }; return nil }()
		add := alAnd(
			stringp(nm),
			func() any {
				return alAnd(
					alEqual(ty, "val"),
					func() any {
						return alAnd((!(alHas(fvars, nm))), func() any { return xavA64GcEdgesAllFixP(edges, idx, fvars) })
					},
				)
			},
		)
		return xavA64GcBparamFixPs(
			alTail(ps),
			alWrap((idx + 1)),
			edges,
			func() any { if alTruthy(add) { return alPut(fvars, nm, true) }; return fvars }(),
			alOr(chg, func() any { return add }),
		)
	}
}

// True when AIR-L block `b` carries a `(attrs ... handler ...)` or `(attrs ... (handler ...) ...)` clause.
// local
func xavA64GcBlkHandlerP(b any) bool {
	body := func() any { if (pairp(b) && (xavListLen(b) >= 4)) { return alTail(alTail(alTail(b))) }; return nil }()
	return (pairp(body) &&
		pairp(alHead(body)) &&
		alEqual(xavAirId(alHead(alHead(body))), "attrs") &&
		alTruthy(xavA64GcAttrsHasP(alTail(alHead(body)), "handler")))
}

// True when attribute list `xs` contains `want` as an atom or headed clause `(want ...)`.
// local
func xavA64GcAttrsHasP(xs any, want string) bool {
	if (!pairp(xs)) {
		return nil
	} else if (alEqual(xavAirId(alHead(xs)), want) ||
		(pairp(alHead(xs)) && alEqual(xavAirId(alHead(alHead(xs))), want))) {
		return true
	} else {
		return xavA64GcAttrsHasP(alTail(xs), want)
	}
}

// One monotone sweep promoting parameterized non-entry non-handler block params in `blks` whose edges are all fixnum.
// local
func xavA64GcBparamFixSweep(blks any, jmap map[any]any, bad XaiStrSet, fvars XaiStrSet, chg bool) (XaiStrSet, bool) {
	if (!pairp(blks)) {
		return fvars, chg
	} else {
		b := alHead(blks)
		if (pairp(b) && alEqual(xavAirId(alHead(b)), "block") && (xavListLen(b) >= 4) && pairp(nth(2, b))) {
			bn := xavAirId(nth(1, b))
			edges := func() any { if (stringp(bn) && (!(alHas(bad, bn)))) { return alMapGetOr(jmap, bn, nil) }; return nil }()
			if pairp(edges) {
				fv1, c1 := xavA64GcBparamFixPs(nth(2, b), 0, edges, fvars, chg)
				return xavA64GcBparamFixSweep(alTail(blks), jmap, bad, fv1, c1)
			} else {
				return xavA64GcBparamFixSweep(alTail(blks), jmap, bad, fvars, chg)
			}
		} else {
			return xavA64GcBparamFixSweep(alTail(blks), jmap, bad, fvars, chg)
		}
	}
}

// True when any non-entry block in `blks` declares at least one block parameter.
// local
func xavA64GcAnyNonentryBparamsP(blks any, seenEntry bool) bool {
	if (!pairp(blks)) {
		return nil
	} else if (pairp(alHead(blks)) &&
		alEqual(xavAirId(alHead(alHead(blks))), "block") &&
		(xavListLen(alHead(blks)) >= 4)) {
		if (alTruthy(seenEntry) && pairp(nth(2, alHead(blks)))) {
			return true
		} else {
			return xavA64GcAnyNonentryBparamsP(alTail(blks), true)
		}
	} else {
		return xavA64GcAnyNonentryBparamsP(alTail(blks), seenEntry)
	}
}

// One greatest-fixpoint pruning pass over `afns`, narrowing each function's 8-bit `x0..x7` fixnum return mask.
// local
func xavA64GcGfpFixretPass(afns any, cand XaiStrIntMap, acc XaiStrIntMap, chg bool) (XaiStrIntMap, bool) {
	if (!pairp(afns)) {
		return acc, chg
	} else {
		f := alHead(afns)
		if (pairp(f) && (xavListLen(f) >= 5)) {
			fnm := xavAirId(nth(1, f))
			old := func() any { if stringp(fnm) { return alMapGetOr(cand, fnm, 0) }; return 0 }()
			if (old > 0) {
				blks := alTail(alTail(alTail(alTail(f))))
				fvars := xavA64GcFnFixVarsBlks(blks, cand, xavA64GcFnFixVarsParams(nth(2, f), map[any]any{}))
				nm := (old & xavA64GcFnRetsFixMask(blks, fvars, cand, old))
				return xavA64GcGfpFixretPass(
					alTail(afns),
					cand,
					func() any { if (nm > 0) { return alPut(acc, fnm, nm) }; return acc }(),
					alOr(chg, func() any { return (!(nm == old)) }),
				)
			} else {
				return xavA64GcGfpFixretPass(alTail(afns), cand, acc, chg)
			}
		} else {
			return xavA64GcGfpFixretPass(alTail(afns), cand, acc, chg)
		}
	}
}

// Iterate greatest-fixpoint pruning to convergence (closing mutual tailcall cycles across single & multi-value returns).
// local
func xavA64GcGfpFixretLoop(afns any, cand XaiStrIntMap, rem int64) XaiStrIntMap {
	if ((rem <= 0) || (alLen(cand) == 0)) {
		if (rem <= 0) {
			return map[any]any{}
		} else {
			return cand
		}
	} else {
		nxt, chg := xavA64GcGfpFixretPass(afns, cand, map[any]any{}, nil)
		if (!alTruthy(chg)) {
			return nxt
		} else {
			return xavA64GcGfpFixretLoop(afns, nxt, alWrap((rem - 1)))
		}
	}
}

// Merge verified `(facts fix)` direct call targets (bit 0 = `x0`) into 8-bit fixnum return mask map `acc`.
// local
func xavA64GcMergeFixcalls(ks []any, acc XaiStrIntMap) XaiStrIntMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xavA64GcMergeFixcalls(alTail(ks), alPut(acc, k, (alMapGetOr(acc, k, 0) | 1)))
	}
}

// Collect verified `(facts fix)` direct call targets across `afns`.
// local
func xavA64GcScanFixcallsFns(afns any, acc XaiStrSet) XaiStrSet {
	if (!pairp(afns)) {
		return acc
	} else {
		f := alHead(afns)
		return xavA64GcScanFixcallsFns(
			alTail(afns),
			func() any { if (pairp(f) && (xavListLen(f) >= 5)) { return xavA64GcScanFixcallsBlks(alTail(alTail(alTail(alTail(f)))), acc) }; return acc }(),
		)
	}
}

// Map verified AIR-L 8-bit fixnum-return masks in `air-fix` onto MIR labels of `fents`.
// local
func xavA64GcMapFixretMir(fents []any, airFix XaiStrIntMap, acc XaiStrIntMap) XaiStrIntMap {
	if (fents == nil) {
		return acc
	} else {
		fe := alHead(fents)
		mnm := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return nil }()
		ev := func() any { if (pairp(fe) && (xavListLen(fe) >= 7)) { return nth(6, fe) }; return nil }()
		anm := func() any { if (pairp(ev) && alEq(alHead(ev), alSym("ev"))) { return xavT2FindAirFnTag(ev) }; return nil }()
		m := func() any {
			if (stringp(anm) && alHas(airFix, anm)) {
				return alGet(airFix, anm)
			} else if (stringp(mnm) && alHas(airFix, mnm)) {
				return alGet(airFix, mnm)
			} else {
				return 0
			}
		}()
		return xavA64GcMapFixretMir(
			alTail(fents),
			airFix,
			func() any { if ((m > 0) && stringp(mnm)) { return alPut(acc, mnm, m) }; return acc }(),
		)
	}
}

// Compute pure GFP `air-fn-name -> 8-bit x0..x7 fixnum return mask` over all return paths of verified AIR-L `lmod`.
func xavA64GcAirGfpFixret(lmod any) XaiStrIntMap {
	if (!pairp(lmod)) {
		return map[any]any{}
	} else {
		afns := xavT2LmodFuncs(lmod)
		c0 := xavA64GcAirFnMasks(afns, map[any]any{})
		return xavA64GcGfpFixretLoop(afns, c0, alWrap((alWrap((alLen(c0) * 8)) + 4)))
	}
}

// Build map `mir-name -> 8-bit x0..x7 fixnum return mask` over `mir-fns` from verified AIR-L module `lmod`.
// local
func xavA64GcLocalFixret(mirFns []any, lmod any) XaiStrIntMap {
	if (!pairp(lmod)) {
		return map[any]any{}
	} else {
		afns := xavT2LmodFuncs(lmod)
		gfp := xavA64GcAirGfpFixret(lmod)
		af := xavA64GcMergeFixcalls(mapKeys(xavA64GcScanFixcallsFns(afns, map[any]any{})), gfp)
		if (alLen(af) == 0) {
			return map[any]any{}
		} else {
			return xavA64GcMapFixretMir(mirFns, af, map[any]any{})
		}
	}
}

// Compute `(values gpr-pfix extra-pfix)` for `fent` from verified AIR-L module `lmod` (`0, 0` without AIR-L).
// local
func xavA64GcEntryPfix(fent []any, lmod any) (int64, int64) {
	if (!pairp(lmod)) {
		return 0, 0
	} else {
		ev := func() any { if (xavListLen(fent) >= 7) { return nth(6, fent) }; return nil }()
		anm := func() any { if (pairp(ev) && alEq(alHead(ev), alSym("ev"))) { return xavT2FindAirFnTag(ev) }; return nil }()
		afn := func() any {
			if stringp(anm) {
				return xavT2FindAirFn(lmod, anm)
			} else if stringp(nth(0, fent)) {
				return xavT2FindAirFn(lmod, nth(0, fent))
			} else {
				return nil
			}
		}()
		if (pairp(afn) && (xavListLen(afn) >= 3)) {
			return xavA64GcAirPfixLoop(nth(2, afn), 0, 0, 0)
		} else {
			return 0, 0
		}
	}
}

// Initial entry state: x0..x7 (params), x9 (env, nfx), x19..x22 (caller GC roots) are tagged; all other GPRs raw.
// `cinv` encodes tag-test provenance: `-2` none, `-1` NZCV flags (`tst-bm`/`cmp-i 0`), `0..30` GPR holding `(rn & 7)`.
// `epfix` carries verified AIR-L `(fix)` parameter facts for `x0..x7`; `expfix` is stored in `orrm` key `128`.
// local
func xavA64GcEntrySt(epfix int64, expfix int64) []any {
	return xavA64GcMk(
		0,
		nil,
		0,
		-1,
		2139618560,
		xavBit(9),
		xavBit(27),
		0,
		map[any]any{},
		map[any]any{},
		0,
		map[any]any{},
		0,
		-2,
		epfix,
		func() any { if (expfix == 0) { return map[any]any{} }; return alPut(map[any]any{}, 128, expfix) }(),
	)
}

// True when GPR `r` (0..31) is proven fixnum (`(w & 7) == 0`) in `pfix` (`xzr` 31 is 0 = fixnum).
// local
func xavA64GcRegPfixP(r int64, pfix int64) bool {
	return ((r == 31) || ((r >= 0) && (r < 31) && (!((pfix & xavBit(r)) == 0))))
}

// True when GPR `r` (0..31) is tagged (GC-safe) in `r-raw` (`xzr` 31 is 0 = fixnum).
// local
func xavA64GcRegTagP(r int64, rr int64) bool {
	return ((r == 31) || ((r >= 0) && (r < 31) && ((rr & xavBit(r)) == 0)))
}

// True when GPR `r` (0..31) is marked non-fixnum (`nil`/pointer) in `nfx`.
// local
func xavA64GcRegNfxP(r int64, nfx int64) bool {
	return ((r >= 0) && (r < 31) && (!((nfx & xavBit(r)) == 0)))
}

// Set or clear bit `r` (0..30) in bitmask `m`.
// local
func xavA64GcBset(m int64, r int64, on bool) int64 {
	if ((r < 0) || (r >= 31)) {
		return m
	} else if alTruthy(on) {
		return (m | xavBit(r))
	} else {
		return (m & (xavBit(r) ^ -1))
	}
}

// True when 64-bit constant `v` is GC-safe (fixnum `(v & 7) == 0`, `t` 3, or `nil` 7).
// local
func xavA64GcConstTagP(v int64) bool {
	tg := (v & 7)
	return ((tg == 0) || (v == 3) || (v == 7))
}

// True when `(and-bm rd rn immr imms)` clears low 3 bits (`1 <= immr <= 61` and `imms < immr`, e.g. `-8` = 61/60).
// local
func xavA64GcAndbmFixP(immr int64, imms int64) bool {
	return ((immr >= 1) && (immr <= 61) && (imms >= 0) && (imms < immr))
}

// True when `(ubfm rd rn immr imms)` is a `ubfiz`/`lsl` left-inserting by `64 - immr >= 3` bits (`1 <= immr <= 61`, `0 <= imms < immr`).
// local
func xavA64GcUbfmFixP(immr int64, imms int64) bool {
	return ((immr >= 1) && (immr <= 61) && (imms >= 0) && (imms < immr))
}

// True when `ins` is any AArch64 store instruction recognized by `xav-a64-store-span`.
// local
func xavA64GcStoreP(ins []any) bool {
	isSt, _, _, _ := xavA64StoreSpan(ins)
	return isSt
}

// True when `tgt` is a local user function proven non-allocating or a strict-noalloc/trap runtime label.
// local
func xavA64GcNogcCallP(tgt any, strictNoalloc XaiStrSet, localNogc XaiStrSet) bool {
	return (stringp(tgt) &&
		(alTruthy(xavA64TrapLblP(tgt)) || alHas(strictNoalloc, tgt) || alHas(localNogc, tgt)))
}

// Scan instructions `i..n-1` of one AArch64 function for GC-capable call targets: returns `(values gc-p callees)`.
// local
func xavA64GcScanNogc(imap []any, i int64, n int64, known XaiStrSet, sn XaiStrSet, gc bool, cs []any) (bool, []any) {
	if (alTruthy(gc) || (i >= n)) {
		return gc, cs
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if alEq(op, alSym("blr")) {
			return true, cs
		} else if alEq(op, alSym("bl")) {
			tgt := xavI1(ins)
			if (!stringp(tgt)) {
				return true, cs
			} else if (alTruthy(xavA64TrapLblP(tgt)) || alHas(sn, tgt)) {
				return xavA64GcScanNogc(imap, alWrap((i + 1)), n, known, sn, gc, cs)
			} else if alHas(known, tgt) {
				return xavA64GcScanNogc(imap, alWrap((i + 1)), n, known, sn, gc, alCons(tgt, cs))
			} else {
				return true, cs
			}
		} else if (alEq(op, alSym("b")) && stringp(xavI1(ins)) && alHas(known, xavI1(ins))) {
			return xavA64GcScanNogc(imap, alWrap((i + 1)), n, known, sn, gc, alCons(xavI1(ins), cs))
		} else {
			return xavA64GcScanNogc(imap, alWrap((i + 1)), n, known, sn, gc, cs)
		}
	}
}

// Collect known function name set from AArch64 `mir-fns`.
// local
func xavA64GcKnownSet(fents []any, acc XaiStrSet) XaiStrSet {
	if (fents == nil) {
		return acc
	} else {
		fe := alHead(fents)
		return xavA64GcKnownSet(
			alTail(fents),
			func() any { if (pairp(fe) && stringp(nth(0, fe))) { return alPut(acc, nth(0, fe), true) }; return acc }(),
		)
	}
}

// Record reverse call edge `callee -> caller` for each callee in `cs`.
// local
func xavA64GcRevAdd(cs []any, caller string, rev map[any]any) map[any]any {
	if (cs == nil) {
		return rev
	} else {
		return xavA64GcRevAdd(
			alTail(cs),
			caller,
			alPut(rev, alHead(cs), alCons(caller, alMapGetOr(rev, alHead(cs), nil))),
		)
	}
}

// Seed GC-capable function worklist and reverse call graph over `mir-fns`.
// local
func xavA64GcSeedNogc(fents []any, cfgm map[any]any, known XaiStrSet, sn XaiStrSet, wl []any, rev map[any]any) ([]any, map[any]any) {
	if (fents == nil) {
		return wl, rev
	} else {
		fe := alHead(fents)
		nm := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return "" }()
		if alEqual(nm, "") {
			return xavA64GcSeedNogc(alTail(fents), cfgm, known, sn, wl, rev)
		} else {
			c := alMapGetOr(cfgm, nm, nil)
			imap := func() any { if pairp(c) { return nth(0, c) }; return alApply(vec, nth(4, fe)) }()
			gc, cs := xavA64GcScanNogc(imap, 0, alLen(imap), known, sn, nil, nil)
			return xavA64GcSeedNogc(
				alTail(fents),
				cfgm,
				known,
				sn,
				func() any { if alTruthy(gc) { return alCons(nm, wl) }; return wl }(),
				xavA64GcRevAdd(cs, nm, rev),
			)
		}
	}
}

// Backward BFS closing GC-capable functions over `rev`.
// local
func xavA64GcClose(wl []any, rev map[any]any, gcs XaiStrSet) XaiStrSet {
	if (wl == nil) {
		return gcs
	} else if alHas(gcs, alHead(wl)) {
		return xavA64GcClose(alTail(wl), rev, gcs)
	} else {
		return xavA64GcClose(
			append(alMapGetOr(rev, alHead(wl), nil), alTail(wl)),
			rev,
			alPut(gcs, alHead(wl), true),
		)
	}
}

// Compute complement of `gcs` over `known` (all proven local `nogc` sibling functions).
// local
func xavA64GcComp(ks []any, gcs XaiStrSet, acc XaiStrSet) XaiStrSet {
	if (ks == nil) {
		return acc
	} else {
		return xavA64GcComp(
			alTail(ks),
			gcs,
			func() any { if alHas(gcs, alHead(ks)) { return acc }; return alPut(acc, alHead(ks), true) }(),
		)
	}
}

// Inter-procedural local `nogc` function set over `mir-fns`.
// local
func xavA64GcLocalNogc(fents []any, cfgm map[any]any, sn XaiStrSet) XaiStrSet {
	known := xavA64GcKnownSet(fents, map[any]any{})
	wl, rev := xavA64GcSeedNogc(fents, cfgm, known, sn, nil, map[any]any{})
	return xavA64GcComp(mapKeys(known), xavA64GcClose(wl, rev, map[any]any{}), map[any]any{})
}

// Initialize uninitialized counted GC slots `[-8*(hn+1), -16]` to `0` (`uninit`) where not yet present in `sl`.
// local
func xavA64GcInitSlots(w int64, lo int64, sl XaiIntIntMap) XaiIntIntMap {
	if (w < lo) {
		return sl
	} else {
		return xavA64GcInitSlots(
			alWrap((w - 8)),
			lo,
			func() any { if alHas(sl, w) { return sl }; return alPut(sl, w, 0) }(),
		)
	}
}

// Set 8-byte slots covering `[lo, hi)` to kind `k` in `sl`.
// local
func xavA64GcSetSpan(w int64, hi int64, k int64, sl XaiIntIntMap) XaiIntIntMap {
	if (w >= hi) {
		return sl
	} else {
		return xavA64GcSetSpan(alWrap((w + 8)), hi, k, alPut(sl, w, k))
	}
}

// Check whether every counted GC slot in `[-8*(hn+1), -16]` holds `1` (`tagged`), `3` (`pfix`), or `4` (`fixvec`), returning bad offset or `0`.
// local
func xavA64GcBadSlot(w int64, lo int64, sl XaiIntIntMap) int64 {
	if (w < lo) {
		return 0
	} else if alTruthy(func() any {
		k := alMapGetOr(sl, w, 0)
		return ((!(k == 1)) && (!(k == 3)) && (!(k == 4)))
	}()) {
		return w
	} else {
		return xavA64GcBadSlot(alWrap((w - 8)), lo, sl)
	}
}

// Check R4 callee-saved root save rule for `x19..x22`: returns bad reg `19..22` or `-1`.
// local
func xavA64GcBadCsroot(r int64, cd int64, csl XaiIntIntMap, lo int64) int64 {
	if (r > 22) {
		return -1
	} else if ((cd & xavBit(alWrap((r - 19)))) == 0) {
		return xavA64GcBadCsroot(alWrap((r + 1)), cd, csl, lo)
	} else {
		w := alMapGetOr(csl, r, 0)
		if ((w <= -16) && (w >= lo) && ((w & 7) == 0)) {
			return xavA64GcBadCsroot(alWrap((r + 1)), cd, csl, lo)
		} else {
			return r
		}
	}
}

// Check R1 callee-saved GC root regs `x19..x22` are tagged (not raw): returns bad reg `19..22` or `-1`.
// local
func xavA64GcBadRootreg(r int64, rr int64) int64 {
	if (r > 22) {
		return -1
	} else if (!((rr & xavBit(r)) == 0)) {
		return r
	} else {
		return xavA64GcBadRootreg(alWrap((r + 1)), rr)
	}
}

// Merge two `slot-st` entries (`0`=uninit, `1`=tagged, `2`=raw, `3`=pfix, `4`=fixvec): raw > uninit > tagged > pfix/fixvec.
// local
func xavA64GcSlotJoin(a int64, b int64) int64 {
	if ((a == 2) || (b == 2)) {
		return 2
	} else if ((a == 0) || (b == 0)) {
		return 0
	} else if ((a == 3) && (b == 3)) {
		return 3
	} else if ((a == 4) && (b == 4)) {
		return 4
	} else {
		return 1
	}
}

// Merge two `slot-st` maps across all keys in `ks`.
// local
func xavA64GcSmapJoin(ks []any, a XaiIntIntMap, b XaiIntIntMap, acc XaiIntIntMap) XaiIntIntMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xavA64GcSmapJoin(
			alTail(ks),
			a,
			b,
			alPut(acc, k, xavA64GcSlotJoin(alMapGetOr(a, k, 0), alMapGetOr(b, k, 0))),
		)
	}
}

// Intersect two exact-constant or `cs-slot` maps (keep only keys equal on both paths).
// local
func xavA64GcImapInter(ks []any, a XaiIntIntMap, b XaiIntIntMap, acc XaiIntIntMap) XaiIntIntMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xavA64GcImapInter(
			alTail(ks),
			a,
			b,
			func() any { if (alHas(b, k) && (alGet(a, k) == alGet(b, k))) { return alPut(acc, k, alGet(a, k)) }; return acc }(),
		)
	}
}

// Merge two AArch64 GC-root states at a CFG join.
// local
func xavA64GcMerge(a []any, b []any) []any {
	ha := alAt(a, 3)
	hb := alAt(b, 3)
	hn := func() any {
		if (ha == hb) {
			return ha
		} else if ((ha >= 0) && (hb >= 0)) {
			if (ha < hb) {
				return ha
			} else {
				return hb
			}
		} else {
			return -1
		}
	}()
	sa := alAt(a, 8)
	sb := alAt(b, 8)
	s0 := xavA64GcSmapJoin(mapKeys(sa), sa, sb, map[any]any{})
	sl := xavA64GcSmapJoin(mapKeys(sb), sa, sb, s0)
	return xavA64GcMk(
		alAt(a, 0),
		alAnd(alAt(a, 1), func() any { return alAt(b, 1) }),
		alAt(a, 2),
		hn,
		(alAt(a, 4) | alAt(b, 4)),
		(alAt(a, 5) | alAt(b, 5)),
		(alAt(a, 6) & alAt(b, 6)),
		(alAt(a, 7) & alAt(b, 7)),
		sl,
		xavA64GcImapInter(mapKeys(alAt(a, 9)), alAt(a, 9), alAt(b, 9), map[any]any{}),
		(alAt(a, 10) | alAt(b, 10)),
		xavA64GcImapInter(mapKeys(alAt(a, 11)), alAt(a, 11), alAt(b, 11), map[any]any{}),
		func() any { if ((alAt(a, 12) == alAt(b, 12)) && (alAt(a, 13) == alAt(b, 13))) { return alAt(a, 12) }; return 0 }(),
		func() any { if ((alAt(a, 12) == alAt(b, 12)) && (alAt(a, 13) == alAt(b, 13))) { return alAt(a, 13) }; return -2 }(),
		(alAt(a, 14) & alAt(b, 14)),
		xavA64GcOmInter(mapKeys(alAt(a, 15)), alAt(a, 15), alAt(b, 15), map[any]any{}),
	)
}

// Equality test for two `xai-int-int-map` maps on `ks`.
// local
func xavA64GcImapEqP(ks []any, a XaiIntIntMap, b XaiIntIntMap) bool {
	if (ks == nil) {
		return true
	} else if (alHas(b, alHead(ks)) && (alGet(a, alHead(ks)) == alGet(b, alHead(ks)))) {
		return xavA64GcImapEqP(alTail(ks), a, b)
	} else {
		return nil
	}
}

// Exact equality of two AArch64 GC-root abstract states.
// local
func xavA64GcStEqP(a []any, b []any) bool {
	return ((alAt(a, 0) == alAt(b, 0)) &&
		alEq(alAt(a, 1), alAt(b, 1)) &&
		(alAt(a, 2) == alAt(b, 2)) &&
		(alAt(a, 3) == alAt(b, 3)) &&
		(alAt(a, 4) == alAt(b, 4)) &&
		(alAt(a, 5) == alAt(b, 5)) &&
		(alAt(a, 6) == alAt(b, 6)) &&
		(alAt(a, 7) == alAt(b, 7)) &&
		(alAt(a, 10) == alAt(b, 10)) &&
		(alAt(a, 12) == alAt(b, 12)) &&
		(alAt(a, 13) == alAt(b, 13)) &&
		(alAt(a, 14) == alAt(b, 14)) &&
		(alLen(alAt(a, 8)) == alLen(alAt(b, 8))) &&
		alTruthy(xavA64GcImapEqP(mapKeys(alAt(a, 8)), alAt(a, 8), alAt(b, 8))) &&
		(alLen(alAt(a, 9)) == alLen(alAt(b, 9))) &&
		alTruthy(xavA64GcImapEqP(mapKeys(alAt(a, 9)), alAt(a, 9), alAt(b, 9))) &&
		(alLen(alAt(a, 11)) == alLen(alAt(b, 11))) &&
		alTruthy(xavA64GcImapEqP(mapKeys(alAt(a, 11)), alAt(a, 11), alAt(b, 11))) &&
		(alLen(alAt(a, 15)) == alLen(alAt(b, 15))) &&
		alTruthy(xavA64GcImapEqP(mapKeys(alAt(a, 15)), alAt(a, 15), alAt(b, 15))))
}

// Resolve stack base GPR `base` to `(values is-fp-rel x29-rel-off)` when `framed`, tracking `x29`, `sp`, and
// far-offset scratch `x17`/`x16` materialized by `sub-i`/`add-i` from `x29` (recorded in `orrm` key `base + 64`).
// local
func xavA64GcFpBase(base int64, st []any) (bool, int64) {
	if (!(alTruthy(alAt(st, 1)))) {
		return nil, 0
	} else if (base == 29) {
		return true, 0
	} else if (base == 31) {
		return true, alWrap((alAt(st, 0) - alAt(st, 2)))
	} else if ((base >= 0) && (base < 31) && alHas(alAt(st, 15), alWrap((base + 64)))) {
		return true, alGet(alAt(st, 15), alWrap((base + 64)))
	} else {
		return nil, 0
	}
}

// Update `cs-slot` if an unmodified callee-saved root `rs` (`19..22`) is stored at `x29`-relative offset `w`.
// local
func xavA64GcRecCsroot(rs int64, w int64, cd int64, csl XaiIntIntMap) XaiIntIntMap {
	if ((rs >= 19) && (rs <= 22) && ((cd & xavBit(alWrap((rs - 19)))) == 0) && (!(alHas(csl, rs)))) {
		return alNarrow[XaiIntIntMap](alPut(csl, rs, w))
	} else {
		return csl
	}
}

// Invalidate any `cs-slot` entry whose saved offset overlaps `[lo, hi)`.
// local
func xavA64GcInvalCs(ks []any, csl XaiIntIntMap, lo int64, hi int64) XaiIntIntMap {
	if (ks == nil) {
		return csl
	} else {
		r := alHead(ks)
		w := alGet(csl, r)
		return xavA64GcInvalCs(
			alTail(ks),
			func() any { if ((w < hi) && (alWrap((w + 8)) > lo)) { return alDel(csl, r) }; return csl }(),
			lo,
			hi,
		)
	}
}

// Compute post-call `xav-a64-gc-mk` state after checking R1/R4 at a `bl`/`blr` instruction `ins`.
// local
func xavA64GcStepCall(ins []any, st []any, metaNgc int64, sn XaiStrSet, ln XaiStrSet, lf XaiStrIntMap, fnName string, idx int64) (bool, []any, string) {
	op := alHead(ins)
	tgt := func() any { if alEq(op, alSym("bl")) { return xavI1(ins) }; return nil }()
	isGc := (!(alEq(op, alSym("bl")) && alTruthy(xavA64GcNogcCallP(tgt, sn, ln))))
	fr := alAt(st, 1)
	hn := alAt(st, 3)
	rr := alAt(st, 4)
	sl := alAt(st, 8)
	cd := alAt(st, 10)
	csl := alAt(st, 11)
	needHdr := ((metaNgc > 0) || (hn >= 0))
	gcLo := func() any { if (hn > 0) { return alWrap((-8 * alWrap((hn + 1)))) }; return 0 }()
	spRel := alWrap((alAt(st, 0) - alAt(st, 2)))
	badSl := func() any { if (alTruthy(isGc) && (hn > 0)) { return xavA64GcBadSlot(-16, gcLo, sl) }; return 0 }()
	badRr := func() any { if alTruthy(isGc) { return xavA64GcBadRootreg(19, rr) }; return -1 }()
	badCs := func() any { if alTruthy(isGc) { return xavA64GcBadCsroot(19, cd, csl, gcLo) }; return -1 }()
	tname := func() any { if stringp(tgt) { return tgt }; return "<indirect>" }()
	if (alTruthy(isGc) && alTruthy(needHdr) && ((!alTruthy(fr)) || (hn < 0))) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: GC-capable call ", tname, " without counted frame header [x29-8]")
	} else if (alTruthy(isGc) && (metaNgc > 0) && (hn < metaNgc)) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: GC frame header count N=", alStr(hn), " < required ", alStr(metaNgc))
	} else if (alTruthy(isGc) && (hn > 0) && (spRel > gcLo)) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: GC slot count N=", alStr(hn), " exceeds allocated stack sp-fp=", alStr(spRel))
	} else if (!(badSl == 0)) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R1 violation: raw/uninit value live in GC-root slot [x29", alStr(badSl), "] at call ", tname)
	} else if (badRr >= 0) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R1 violation: raw unboxed value in callee-saved GC root reg x", alStr(badRr), " at call ", tname)
	} else if (badCs >= 0) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: modified callee-saved GC root reg x", alStr(badCs), " not saved in counted GC slot at call ", tname)
	} else {
		isAlloc := (stringp(tgt) && (alEqual(tgt, "rt_alloc") || alEqual(tgt, "rt_alloc_slow")))
		isF64 := alAnd(stringp(tgt), func() any { return xavStrEndsWithP(tgt, "$f64") })
		isUnbox := alAnd(stringp(tgt), func() any { return xavRtI64UnboxP(tgt) })
		isMv := ((!alTruthy(isF64)) &&
			(alEq(op, alSym("blr")) ||
				(!stringp(tgt)) ||
				(!(alTruthy(xavStrStartsWithP(tgt, "rt_")))) ||
				alEqual(tgt, "rt_call_clo") ||
				alEqual(tgt, "rt_call_clo_vec") ||
				alEqual(tgt, "rt_b_funcall") ||
				alEqual(tgt, "rt_b_apply")))
		rr0 := func() any { if alTruthy(isMv) { return ((rr & (254 ^ -1)) | 261888) }; return (rr | 262142) }()
		rr1 := xavA64GcBset(
			rr0,
			0,
			alOr(isAlloc, func() any { return alOr(isF64, func() any { return isUnbox }) }),
		)
		nfx1 := (alAt(st, 5) & (262143 ^ -1))
		pfix0 := (alAt(st, 14) & (262143 ^ -1))
		fxvRet := (alEqual(tgt, "rt_b_vec_ref") && (alMapGetOr(alAt(st, 15), 600, 0) == 1))
		fmask := func() any { if stringp(tgt) { return (func() any { if (alTruthy(fxvRet) || alTruthy(xavA64GcRtFixRetP(tgt))) { return 1 }; return 0 }() | (alMapGetOr(lf, tgt, 0) & 255)) }; return 0 }()
		pfix1 := (pfix0 | fmask)
		am1 := func() any { if alTruthy(isGc) { return func() any { if alTruthy(isAlloc) { return (xavBit(27) | 1) }; return xavBit(27) }() }; return (alAt(st, 6) & (262143 ^ -1)) }()
		mvp := (fmask & 254)
		om0 := xavA64GcOmCallKeep(mapKeys(alAt(st, 15)), alAt(st, 15), map[any]any{})
		om1 := func() any { if (mvp > 0) { return alPut(om0, 129, mvp) }; return om0 }()
		return true, xavA64GcMk(
			alAt(st, 0),
			fr,
			alAt(st, 2),
			hn,
			rr1,
			nfx1,
			am1,
			0,
			sl,
			map[any]any{},
			cd,
			csl,
			0,
			-2,
			pfix1,
			om1,
		), ""
	}
}

// Step a stack store instruction `ins` (via register `base`) on `x29`-relative span `[lo, hi)`, checking R2/R3/R4 and updating `hdr-n`/`slot-st`/`cs-slot`.
// local
func xavA64GcStepStkStore(ins []any, st []any, base int64, lo int64, hi int64, fnName string, idx int64) (bool, []any, string) {
	op := alHead(ins)
	hn := alAt(st, 3)
	rr := alAt(st, 4)
	sl := alAt(st, 8)
	cs := alAt(st, 9)
	cd := alAt(st, 10)
	csl := alAt(st, 11)
	gcLo := func() any { if (hn > 0) { return alWrap((-8 * alWrap((hn + 1)))) }; return 0 }()
	hitsGc := ((hn > 0) && (lo < -8) && (hi > gcLo))
	hitsHdr := ((hn >= 0) && (lo < 0) && (hi > -8))
	unaligned := (!((lo & 7) == 0))
	isFp := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("stp-d-off"):
			return true
		default:
			return nil
		}
	}()
	isQ := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("str-q"), alSym("stur-q"), alSym("stp-q-off"):
			return true
		default:
			return nil
		}
	}()
	isNarrow := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("str-b"), alSym("str-h"), alSym("str-w"), alSym("stur-b"), alSym("stur-h"), alSym("stur-w"):
			return true
		default:
			return nil
		}
	}()
	vnOk := alAnd(
		isQ,
		func() any {
			return func() any {
				if alEq(op, alSym("stp-q-off")) {
					return ((!((alAt(st, 7) & xavA64Vbit(xavI1(ins))) == 0)) &&
						(!((alAt(st, 7) & xavA64Vbit(xavI2(ins))) == 0)))
				} else {
					return (!((alAt(st, 7) & xavA64Vbit(xavI1(ins))) == 0))
				}
			}()
		},
	)
	if (alTruthy(unaligned) && (alTruthy(hitsGc) || alTruthy(hitsHdr))) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R2/R3 violation: unaligned store (", alStr(op), ") overlaps GC-root or header slots")
	} else if (alTruthy(hitsGc) && (alTruthy(isFp) || alTruthy(isNarrow))) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R2 violation: unboxed float/narrow write (", alStr(op), ") overlaps GC-root slots")
	} else if (alTruthy(hitsGc) && alTruthy(isQ) && (!alTruthy(vnOk))) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R2 violation: unboxed SIMD write (", alStr(op), ") overlaps GC-root slots")
	} else if (alTruthy(hitsHdr) && (alTruthy(isFp) || alTruthy(isQ) || alTruthy(isNarrow))) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: non-64-bit/FP write corrupts GC frame header [x29-8]")
	} else if (alTruthy(isQ) || alTruthy(isFp) || alTruthy(isNarrow) || alTruthy(unaligned)) {
		sl1 := xavA64GcSetSpan(
			xavAlignDown8(lo),
			hi,
			func() any { if ((!alTruthy(unaligned)) && alTruthy(vnOk)) { return 1 }; return 2 }(),
			sl,
		)
		csl1 := xavA64GcInvalCs(mapKeys(csl), csl, lo, hi)
		om1 := xavA64GcOrrmKillStk(mapKeys(alAt(st, 15)), alAt(st, 15), lo, hi)
		return true, xavA64GcMk(
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			hn,
			rr,
			alAt(st, 5),
			alAt(st, 6),
			alAt(st, 7),
			sl1,
			cs,
			cd,
			csl1,
			alAt(st, 12),
			alAt(st, 13),
			alAt(st, 14),
			om1,
		), ""
	} else if alEq(op, alSym("stp-off")) {
		r0 := xavI1(ins)
		r1 := xavI2(ins)
		pf := alAt(st, 14)
		omIn := alAt(st, 15)
		k0 := func() any {
			if alTruthy(xavA64GcRegPfixP(r0, pf)) {
				return 3
			} else if ((r0 >= 0) && (r0 < 31) && (alMapGetOr(omIn, alWrap((600 + r0)), 0) == 1)) {
				return 4
			} else if alTruthy(xavA64GcRegTagP(r0, rr)) {
				return 1
			} else {
				return 2
			}
		}()
		k1 := func() any {
			if alTruthy(xavA64GcRegPfixP(r1, pf)) {
				return 3
			} else if ((r1 >= 0) && (r1 < 31) && (alMapGetOr(omIn, alWrap((600 + r1)), 0) == 1)) {
				return 4
			} else if alTruthy(xavA64GcRegTagP(r1, rr)) {
				return 1
			} else {
				return 2
			}
		}()
		hdrAt1 := ((alWrap((lo + 8)) == -8) && ((base == 29) || (hn >= 0)))
		hconst := func() any {
			if alTruthy(hdrAt1) {
				if (r1 == 31) {
					return 0
				} else if alHas(cs, r1) {
					return alGet(cs, r1)
				} else {
					return -2
				}
			} else {
				return -1
			}
		}()
		badHdr := alAnd(
			hdrAt1,
			func() any {
				return (((hn >= 0) || ((hconst >= 0) && (hconst > 65535))) && ((hconst < 0) || (hconst > 65535)))
			},
		)
		nhn := func() any { if (alTruthy(hdrAt1) && (hconst >= 0) && (hconst <= 65535)) { return hconst }; return hn }()
		if alTruthy(badHdr) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]")
		} else {
			csl0 := xavA64GcInvalCs(mapKeys(csl), csl, lo, hi)
			csl1 := xavA64GcRecCsroot(r0, lo, cd, csl0)
			csl2 := func() any { if (alTruthy(hdrAt1) && (nhn >= 0)) { return csl1 }; return xavA64GcRecCsroot(r1, alWrap((lo + 8)), cd, csl1) }()
			sl0 := func() any { if (alTruthy(hdrAt1) && (nhn > 0)) { return xavA64GcInitSlots(-16, alWrap((-8 * alWrap((nhn + 1)))), sl) }; return sl }()
			sl1 := alPut(sl0, lo, k0)
			sl2 := func() any { if (alTruthy(hdrAt1) && (nhn >= 0)) { return sl1 }; return alPut(sl1, alWrap((lo + 8)), k1) }()
			om0 := xavA64GcOrrmKillStk(mapKeys(alAt(st, 15)), alAt(st, 15), lo, hi)
			om1 := func() any { if ((r0 >= 0) && (r0 < 31) && (lo <= -16) && (!(r0 == r1))) { return alPut(om0, alWrap((r0 + 512)), lo) }; return om0 }()
			om2 := func() any { if ((!(alTruthy(hdrAt1) && (nhn >= 0))) && (r1 >= 0) && (r1 < 31) && (alWrap((lo + 8)) <= -16)) { return alPut(om1, alWrap((r1 + 512)), alWrap((lo + 8))) }; return om1 }()
			return true, xavA64GcMk(
				alAt(st, 0),
				alAt(st, 1),
				alAt(st, 2),
				nhn,
				rr,
				alAt(st, 5),
				alAt(st, 6),
				alAt(st, 7),
				sl2,
				cs,
				cd,
				csl2,
				alAt(st, 12),
				alAt(st, 13),
				alAt(st, 14),
				om2,
			), ""
		}
	} else {
		rs := xavI1(ins)
		pf := alAt(st, 14)
		omIn := alAt(st, 15)
		ks := func() any {
			if alTruthy(xavA64GcRegPfixP(rs, pf)) {
				return 3
			} else if ((rs >= 0) && (rs < 31) && (alMapGetOr(omIn, alWrap((600 + rs)), 0) == 1)) {
				return 4
			} else if alTruthy(xavA64GcRegTagP(rs, rr)) {
				return 1
			} else {
				return 2
			}
		}()
		isHdr := ((lo == -8) && ((base == 29) || (hn >= 0)))
		hconst := func() any {
			if alTruthy(isHdr) {
				if (rs == 31) {
					return 0
				} else if alHas(cs, rs) {
					return alGet(cs, rs)
				} else {
					return -2
				}
			} else {
				return -1
			}
		}()
		badHdr := alAnd(
			isHdr,
			func() any {
				return (((hn >= 0) || ((hconst >= 0) && (hconst > 65535))) && ((hconst < 0) || (hconst > 65535)))
			},
		)
		nhn := func() any { if (alTruthy(isHdr) && (hconst >= 0) && (hconst <= 65535)) { return hconst }; return hn }()
		if alTruthy(badHdr) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]")
		} else {
			csl0 := xavA64GcInvalCs(mapKeys(csl), csl, lo, hi)
			csl1 := func() any { if (alTruthy(isHdr) && (nhn >= 0)) { return csl0 }; return xavA64GcRecCsroot(rs, lo, cd, csl0) }()
			sl0 := func() any { if (alTruthy(isHdr) && (nhn > 0)) { return xavA64GcInitSlots(-16, alWrap((-8 * alWrap((nhn + 1)))), sl) }; return sl }()
			sl1 := func() any { if (alTruthy(isHdr) && (nhn >= 0)) { return sl0 }; return alPut(sl0, lo, ks) }()
			om0 := xavA64GcOrrmKillStk(mapKeys(alAt(st, 15)), alAt(st, 15), lo, hi)
			om1 := func() any { if ((!(alTruthy(isHdr) && (nhn >= 0))) && (rs >= 0) && (rs < 31) && (lo <= -16)) { return alPut(om0, alWrap((rs + 512)), lo) }; return om0 }()
			return true, xavA64GcMk(
				alAt(st, 0),
				alAt(st, 1),
				alAt(st, 2),
				nhn,
				rr,
				alAt(st, 5),
				alAt(st, 6),
				alAt(st, 7),
				sl1,
				cs,
				cd,
				csl1,
				alAt(st, 12),
				alAt(st, 13),
				alAt(st, 14),
				om1,
			), ""
		}
	}
}

// Invalidate ALL stack-slot copy aliases (`om[512..542]`) on any non-FP-tracked memory store (defense-in-depth).
// Invalidate all stack-slot copy aliases (`om[512+r]`) and slot tag-tests (`om[800+r]`, `om[850]`).
// local
func xavA64GcOrrmKillAllStk(ks []any, om XaiIntIntMap) XaiIntIntMap {
	if (ks == nil) {
		return om
	} else {
		k := alHead(ks)
		return xavA64GcOrrmKillAllStk(
			alTail(ks),
			func() any { if (((k >= 512) && (k < 543)) || ((k >= 800) && (k < 831)) || (k == 850)) { return alDel(om, k) }; return om }(),
		)
	}
}

// Invalidate any stack-slot copy alias (`om[512+r]`) or slot tag-test (`om[800+r]`, `om[850]`) overlapping `[lo, hi)`.
// local
func xavA64GcOrrmKillStk(ks []any, om XaiIntIntMap, lo int64, hi int64) XaiIntIntMap {
	if (ks == nil) {
		return om
	} else {
		k := alHead(ks)
		w := alGet(om, k)
		hit := ((((k >= 512) && (k < 543)) || ((k >= 800) && (k < 831)) || (k == 850)) &&
			(w < hi) &&
			(alWrap((w + 8)) > lo))
		return xavA64GcOrrmKillStk(
			alTail(ks),
			func() any { if alTruthy(hit) { return alDel(om, k) }; return om }(),
			lo,
			hi,
		)
	}
}

// Apply a GPR write of destination `rd` with `(is-tag is-nfx is-pfix is-alloc cval cfxm cinv)` to `st`.
// When `cfxm == 0` and `cinv == -2` (no new tag-test produced), preserve an existing GPR-held tag-test (`st[13] >= 0`)
// if `rd` overwrites neither the tested tag register `st[13]` nor any source register in `st[12]`; clears stale NZCV
// flags (`st[13] < 0`) even when `rd == 31` (`xzr`, e.g. flag-setting `adds`/`subs` targeting `xzr`).
// local
func xavA64GcUpdGpr(st []any, rd int64, isTag bool, isNfx bool, isPfix bool, isAlloc bool, cval any, cfxm int64, cinv int64) []any {
	if ((rd < 0) || (rd >= 31)) {
		if ((cinv == -2) && (alAt(st, 13) < 0) && (!(alAt(st, 12) == 0))) {
			return xavA64GcMk(
				alAt(st, 0),
				alAt(st, 1),
				alAt(st, 2),
				alAt(st, 3),
				alAt(st, 4),
				alAt(st, 5),
				alAt(st, 6),
				alAt(st, 7),
				alAt(st, 8),
				alAt(st, 9),
				alAt(st, 10),
				alAt(st, 11),
				0,
				-2,
				alAt(st, 14),
				alAt(st, 15),
			)
		} else {
			return st
		}
	} else {
		rr := xavA64GcBset(alAt(st, 4), rd, (!alTruthy(isTag)))
		nfx := xavA64GcBset(alAt(st, 5), rd, alAnd(isTag, func() any { return isNfx }))
		pfix := xavA64GcBset(alAt(st, 14), rd, alAnd(isTag, func() any { return isPfix }))
		am := xavA64GcBset(alAt(st, 6), rd, isAlloc)
		cs := func() any { if alTruthy(fixnump(cval)) { return alPut(alAt(st, 9), rd, cval) }; return alDel(alAt(st, 9), rd) }()
		cd := func() any { if ((rd >= 19) && (rd <= 22)) { return (alAt(st, 10) | xavBit(alWrap((rd - 19)))) }; return alAt(st, 10) }()
		om := xavA64GcOrrmKill(mapKeys(alAt(st, 15)), alAt(st, 15), xavBit(rd))
		keepGprCi := ((cfxm == 0) &&
			(cinv == -2) &&
			(alAt(st, 13) >= 0) &&
			(!(rd == alAt(st, 13))) &&
			((alAt(st, 12) & xavBit(rd)) == 0))
		ncfxm := func() any { if alTruthy(keepGprCi) { return alAt(st, 12) }; return cfxm }()
		ncinv := func() any { if alTruthy(keepGprCi) { return alAt(st, 13) }; return cinv }()
		return xavA64GcMk(
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			alAt(st, 3),
			rr,
			nfx,
			am,
			alAt(st, 7),
			alAt(st, 8),
			cs,
			cd,
			alAt(st, 11),
			ncfxm,
			ncinv,
			pfix,
			om,
		)
	}
}

// Step `ldr-x`/`ldur-x` GPR load updates for AArch64 R1-R4 verification (FP slot, TCB extra-arg, and quote-fixvec tracking).
// local
func xavA64GcStepLdx(ins []any, st0 []any) []any {
	rd := xavI1(ins)
	base := xavI2(ins)
	off := xavA64LoadOff(ins)
	om := alAt(st0, 15)
	if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(base)))) {
		return st0
	} else {
		isFp, boff := xavA64GcFpBase(base, st0)
		w := alWrap((boff + off))
		sk := func() any { if (alTruthy(isFp) && (w < 16)) { return alMapGetOr(alAt(st0, 8), w, 2) }; return 1 }()
		tagP := func() any {
			if alTruthy(isFp) {
				if (w >= 16) {
					return true
				} else {
					return ((sk == 1) || (sk == 3) || (sk == 4))
				}
			} else if (base == 28) {
				return (((off >= 232) && (off < 264)) || ((off >= 512) && (off < 8704)))
			} else {
				return true
			}
		}()
		pfP := alOr(
			alAnd(isFp, func() any { return ((w < 16) && (sk == 3)) }),
			func() any {
				return alOr(
					((!alTruthy(isFp)) &&
						(!(base == 28)) &&
						(off == 11) &&
						(base >= 0) &&
						(base < 31) &&
						(alMapGetOr(om, alWrap((600 + base)), 0) == 3)),
					func() any {
						return alAnd(
							(base == 28),
							func() any {
								return alAnd(
									(off >= 512),
									func() any {
										return alAnd(
											(off < 928),
											func() any {
												return alAnd(
													((off & 7) == 0),
													func() any {
														return func() any {
															ek := alShr(alWrap((off - 512)), 3)
															em := alMapGetOr(om, 128, 0)
															return ((ek < 52) && (!((em & xavBit(ek)) == 0)))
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
		s1 := xavA64GcUpdGpr(st0, rd, tagP, nil, pfP, nil, nil, 0, -2)
		s2 := func() any {
			if (alTruthy(isFp) && (w < 16) && (sk == 4) && (rd >= 0) && (rd < 31)) {
				return alPut(s1, 15, alPut(alAt(s1, 15), alWrap((600 + rd)), 1))
			} else if ((!alTruthy(isFp)) &&
				(!(base == 28)) &&
				(off == 3) &&
				(base >= 0) &&
				(base < 31) &&
				(alMapGetOr(om, alWrap((600 + base)), 0) == 1) &&
				(rd >= 0) &&
				(rd < 31) &&
				(!(rd == base))) {
				return alPut(s1, 15, alPut(alAt(s1, 15), alWrap((600 + rd)), alWrap((10 + base))))
			} else {
				return s1
			}
		}()
		if (alTruthy(isFp) && (w <= -16) && ((w & 7) == 0) && (rd >= 0) && (rd < 31)) {
			return alNarrow[[]any](alPut(s2, 15, alPut(alAt(s2, 15), alWrap((rd + 512)), w)))
		} else {
			return s2
		}
	}
}

// Step arithmetic/bitwise/load GPR updates for AArch64 R1-R4 verification (companion of `xav-a64-gc-step-gpr`).
// local
func xavA64GcStepGprAlu(ins []any, st0 []any) []any {
	op := alHead(ins)
	rr := alAt(st0, 4)
	nfx := alAt(st0, 5)
	am := alAt(st0, 6)
	cs := alAt(st0, 9)
	pfix := alAt(st0, 14)
	om := alAt(st0, 15)
	if (alEq(op, alSym("and-r-lsl")) || alEq(op, alSym("and-r-lsr")) || alEq(op, alSym("and-r-asr"))) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		rm := xavI3(ins)
		sh := xavI4(ins)
		if (!(alTruthy(fixnump(rd)) &&
			alTruthy(fixnump(rn)) &&
			alTruthy(fixnump(rm)) &&
			alTruthy(fixnump(sh)))) {
			return st0
		} else {
			isPf := alOr(
				xavA64GcRegPfixP(rn, pfix),
				func() any {
					return alAnd(
						alEq(op, alSym("and-r-lsl")),
						func() any {
							return alOr((sh >= 3), func() any { return xavA64GcRegPfixP(rm, pfix) })
						},
					)
				},
			)
			return xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
		}
	} else if (alEq(op, alSym("orr-r-lsl")) ||
		alEq(op, alSym("eor-r-lsl")) ||
		alEq(op, alSym("add-r-lsl")) ||
		alEq(op, alSym("sub-r-lsl"))) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		rm := xavI3(ins)
		sh := xavI4(ins)
		if (!(alTruthy(fixnump(rd)) &&
			alTruthy(fixnump(rn)) &&
			alTruthy(fixnump(rm)) &&
			alTruthy(fixnump(sh)))) {
			return st0
		} else {
			isPf := alAnd(
				xavA64GcRegPfixP(rn, pfix),
				func() any {
					return alOr((sh >= 3), func() any { return xavA64GcRegPfixP(rm, pfix) })
				},
			)
			return xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
		}
	} else if (alEq(op, alSym("bic-r")) ||
		alEq(op, alSym("bic-r-lsl")) ||
		alEq(op, alSym("bic-r-lsr")) ||
		alEq(op, alSym("bic-r-asr"))) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(rn)))) {
			return st0
		} else {
			isPf := xavA64GcRegPfixP(rn, pfix)
			return xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
		}
	} else if (alEq(op, alSym("madd")) || alEq(op, alSym("msub"))) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		rm := xavI3(ins)
		ra := xavI4(ins)
		if (!(alTruthy(fixnump(rd)) &&
			alTruthy(fixnump(rn)) &&
			alTruthy(fixnump(rm)) &&
			alTruthy(fixnump(ra)))) {
			return st0
		} else {
			isPf := alAnd(
				xavA64GcRegPfixP(ra, pfix),
				func() any {
					return alOr(xavA64GcRegPfixP(rn, pfix), func() any { return xavA64GcRegPfixP(rm, pfix) })
				},
			)
			return xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
		}
	} else if alEq(op, alSym("lslv")) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(rn)))) {
			return st0
		} else {
			isPf := xavA64GcRegPfixP(rn, pfix)
			return xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
		}
	} else if alEq(op, alSym("neg-r")) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(rn)))) {
			return st0
		} else {
			isPf := xavA64GcRegPfixP(rn, pfix)
			return xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
		}
	} else if alEq(op, alSym("orr-r")) {
		rd := xavI1(ins)
		r1 := xavI2(ins)
		r2 := xavI3(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(r1)) && alTruthy(fixnump(r2)))) {
			return st0
		} else {
			isPf := alAnd(xavA64GcRegPfixP(r1, pfix), func() any { return xavA64GcRegPfixP(r2, pfix) })
			inm0 := (func() any { if ((r1 >= 0) && (r1 < 31)) { return (xavBit(r1) | alMapGetOr(om, r1, 0)) }; return 0 }() | func() any { if ((r2 >= 0) && (r2 < 31)) { return (xavBit(r2) | alMapGetOr(om, r2, 0)) }; return 0 }())
			inm1 := func() any { if (inm0 == 0) { return 0 }; return xavA64GcExpandCopies(mapKeys(om), om, inm0, inm0) }()
			inm := func() any { if ((rd >= 0) && (rd < 31)) { return (inm1 & (xavBit(rd) ^ -1)) }; return inm1 }()
			s1 := xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
			if ((rd >= 0) && (rd < 31) && (!(inm == 0))) {
				return alNarrow[[]any](alPut(s1, 15, alPut(alAt(s1, 15), rd, inm)))
			} else {
				return s1
			}
		}
	} else if (alEq(op, alSym("orr-bm")) ||
		alEq(op, alSym("eor-bm")) ||
		alEq(op, alSym("orr-bm0")) ||
		alEq(op, alSym("eor-bm0"))) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		ir := xavI3(ins)
		is := xavI4(ins)
		if (!(alTruthy(fixnump(rd)) &&
			alTruthy(fixnump(rn)) &&
			alTruthy(fixnump(ir)) &&
			alTruthy(fixnump(is)))) {
			return st0
		} else {
			m8 := func() any { if (alEq(op, alSym("orr-bm0")) || alEq(op, alSym("eor-bm0"))) { return xavA64GcBm0FixP(ir, is) }; return xavA64GcAndbmFixP(ir, is) }()
			isPf := alAnd(m8, func() any { return xavA64GcRegPfixP(rn, pfix) })
			return xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
		}
	} else if (alEq(op, alSym("add-r")) ||
		alEq(op, alSym("sub-r")) ||
		alEq(op, alSym("adds-r")) ||
		alEq(op, alSym("subs-r")) ||
		alEq(op, alSym("eor-r")) ||
		alEq(op, alSym("and-r")) ||
		alEq(op, alSym("mul"))) {
		rd := xavI1(ins)
		r1 := xavI2(ins)
		r2 := xavI3(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(r1)) && alTruthy(fixnump(r2)))) {
			return st0
		} else {
			zeroId := ((alEq(op, alSym("sub-r")) || alEq(op, alSym("eor-r"))) && (r1 == r2))
			onePf := alOr(xavA64GcRegPfixP(r1, pfix), func() any { return xavA64GcRegPfixP(r2, pfix) })
			bothPf := alAnd(xavA64GcRegPfixP(r1, pfix), func() any { return xavA64GcRegPfixP(r2, pfix) })
			isPf := alOr(
				zeroId,
				func() any {
					return alOr(
						bothPf,
						func() any {
							return alAnd((alEq(op, alSym("and-r")) || alEq(op, alSym("mul"))), func() any { return onePf })
						},
					)
				},
			)
			fxvAddr := alAnd(alEq(op, alSym("add-r")), func() any { return xavA64GcFxvAddrP(om, r1, r2) })
			s1 := xavA64GcUpdGpr(
				st0,
				rd,
				isPf,
				nil,
				isPf,
				nil,
				func() any { if alTruthy(zeroId) { return 0 }; return nil }(),
				0,
				-2,
			)
			s2 := func() any { if (alTruthy(fxvAddr) && (rd >= 0) && (rd < 31)) { return alPut(s1, 15, alPut(alAt(s1, 15), alWrap((600 + rd)), 3)) }; return s1 }()
			if (alEq(op, alSym("adds-r")) || alEq(op, alSym("subs-r"))) {
				return alNarrow[[]any](alPut(s2, 15, alDel(alDel(alDel(alAt(s2, 15), 131), 640), 850)))
			} else {
				return s2
			}
		}
	} else if alEq(op, alSym("ldr-rx")) {
		rd := xavI1(ins)
		rb := xavI2(ins)
		if alTruthy(fixnump(rd)) {
			fxvP := alAnd(
				fixnump(rb),
				func() any {
					return ((rb >= 0) && (rb < 31) && (alMapGetOr(om, alWrap((600 + rb)), 0) == 2))
				},
			)
			return xavA64GcUpdGpr(st0, rd, true, nil, fxvP, nil, nil, 0, -2)
		} else {
			return st0
		}
	} else if (alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x"))) {
		return xavA64GcStepLdx(ins, st0)
	} else if alEq(op, alSym("ldp-off")) {
		r0 := xavI1(ins)
		r1 := xavI2(ins)
		base := xavI3(ins)
		imm := xavI4(ins)
		if (!(alTruthy(fixnump(r0)) &&
			alTruthy(fixnump(r1)) &&
			alTruthy(fixnump(base)) &&
			alTruthy(fixnump(imm)))) {
			return st0
		} else {
			isFp, boff := xavA64GcFpBase(base, st0)
			w0 := alWrap((boff + alWrap((8 * imm))))
			w1 := alWrap((w0 + 8))
			sk0 := func() any { if (alTruthy(isFp) && (w0 < 16)) { return alMapGetOr(alAt(st0, 8), w0, 2) }; return 1 }()
			sk1 := func() any { if (alTruthy(isFp) && (w1 < 16)) { return alMapGetOr(alAt(st0, 8), w1, 2) }; return 1 }()
			t0 := func() any { if alTruthy(isFp) { return func() any { if (w0 >= 16) { return true }; return ((sk0 == 1) || (sk0 == 3) || (sk0 == 4)) }() }; return true }()
			t1 := func() any { if alTruthy(isFp) { return func() any { if (w1 >= 16) { return true }; return ((sk1 == 1) || (sk1 == 3) || (sk1 == 4)) }() }; return true }()
			p0 := alAnd(isFp, func() any { return ((w0 < 16) && (sk0 == 3)) })
			p1 := alAnd(isFp, func() any { return ((w1 < 16) && (sk1 == 3)) })
			s1 := xavA64GcUpdGpr(
				xavA64GcUpdGpr(st0, r0, t0, nil, p0, nil, nil, 0, -2),
				r1,
				t1,
				nil,
				p1,
				nil,
				nil,
				0,
				-2,
			)
			om0 := alAt(s1, 15)
			om0a := func() any { if (alTruthy(isFp) && (w0 < 16) && (sk0 == 4) && (r0 >= 0) && (r0 < 31) && (!(r0 == r1))) { return alPut(om0, alWrap((600 + r0)), 1) }; return om0 }()
			om0b := func() any { if (alTruthy(isFp) && (w1 < 16) && (sk1 == 4) && (r1 >= 0) && (r1 < 31)) { return alPut(om0a, alWrap((600 + r1)), 1) }; return om0a }()
			om1 := func() any { if (alTruthy(isFp) && (w0 <= -16) && ((w0 & 7) == 0) && (r0 >= 0) && (r0 < 31) && (!(r0 == r1))) { return alPut(om0b, alWrap((r0 + 512)), w0) }; return om0b }()
			om2 := func() any { if (alTruthy(isFp) && (w1 <= -16) && ((w1 & 7) == 0) && (r1 >= 0) && (r1 < 31)) { return alPut(om1, alWrap((r1 + 512)), w1) }; return om1 }()
			om3 := func() any {
				if ((base == 28) &&
					(imm == 27) &&
					(alMapGetOr(om2, 129, 0) > 0) &&
					(r0 >= 0) &&
					(r0 < 31) &&
					(r1 >= 0) &&
					(r1 < 31) &&
					(!(r0 == r1))) {
					return alPut(alPut(om2, 130, r0), 132, r1)
				} else {
					return om2
				}
			}()
			return alNarrow[[]any](alPut(s1, 15, om3))
		}
	} else {
		wm := (xavA64GprWriteMask(ins) & 1073741823)
		if (wm == 0) {
			if ((alAt(st0, 13) < 0) && (!(alAt(st0, 12) == 0))) {
				return xavA64GcMk(
					alAt(st0, 0),
					alAt(st0, 1),
					alAt(st0, 2),
					alAt(st0, 3),
					rr,
					nfx,
					am,
					alAt(st0, 7),
					alAt(st0, 8),
					cs,
					alAt(st0, 10),
					alAt(st0, 11),
					0,
					-2,
					pfix,
					om,
				)
			} else {
				return st0
			}
		} else {
			cinv0 := alAt(st0, 13)
			cfxm0 := alAt(st0, 12)
			keepGprCi := ((cinv0 >= 0) && ((wm & (xavBit(cinv0) | cfxm0)) == 0))
			ncfxm := func() any { if alTruthy(keepGprCi) { return cfxm0 }; return 0 }()
			ncinv := func() any { if alTruthy(keepGprCi) { return cinv0 }; return -2 }()
			return xavA64GcMk(
				alAt(st0, 0),
				alAt(st0, 1),
				alAt(st0, 2),
				alAt(st0, 3),
				(rr | wm),
				(nfx & (wm ^ -1)),
				(am & (wm ^ -1)),
				alAt(st0, 7),
				alAt(st0, 8),
				xavA64GcDelMask(mapKeys(cs), cs, wm),
				(alAt(st0, 10) | (alShr(wm, 19) & 15)),
				alAt(st0, 11),
				ncfxm,
				ncinv,
				(pfix & (wm ^ -1)),
				alDel(xavA64GcOrrmKill(mapKeys(om), om, wm), 850),
			)
		}
	}
}

// Step `csinc`/`csinv` for AArch64 R1-R4 GC-root verification: proves a GC-safe tagged result only when `r2` holds an
// exact tracked 48-bit constant whose transformed value (`v2 + 1` or `~v2`) passes `xav-a64-gc-const-tag-p` alongside tagged `r1`.
// local
func xavA64GcStepCsop(op AlSym, ins []any, st0 []any) []any {
	rd := xavI1(ins)
	r1 := xavI2(ins)
	r2 := xavI3(ins)
	if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(r1)) && alTruthy(fixnump(r2)))) {
		return st0
	} else {
		cs := alAt(st0, 9)
		v2 := func() any {
			if (r2 == 31) {
				return 0
			} else if alHas(cs, r2) {
				return alGet(cs, r2)
			} else {
				return nil
			}
		}()
		v2p := func() any { if (alTruthy(fixnump(v2)) && (v2 >= -140737488355328) && (v2 < 140737488355327)) { return func() any { if alEq(op, alSym("csinc")) { return alWrap((v2 + 1)) }; return (v2 ^ -1) }() }; return nil }()
		r2Tag := alAnd(fixnump(v2p), func() any { return xavA64GcConstTagP(v2p) })
		r2Fx := alAnd(fixnump(v2p), func() any { return ((v2p & 7) == 0) })
		isTag := alAnd(xavA64GcRegTagP(r1, alAt(st0, 4)), func() any { return r2Tag })
		isPf := alAnd(xavA64GcRegPfixP(r1, alAt(st0, 14)), func() any { return r2Fx })
		isNfx := alAnd(
			isTag,
			func() any {
				return alOr(xavA64GcRegNfxP(r1, alAt(st0, 5)), func() any { return (!alTruthy(r2Fx)) })
			},
		)
		return xavA64GcUpdGpr(st0, rd, isTag, isNfx, isPf, nil, nil, 0, -2)
	}
}

// Step constant/move/select/immediate GPR updates for AArch64 R1-R4 value-kind verification.
// local
func xavA64GcStepGpr(ins []any, st0 []any) []any {
	op := alHead(ins)
	rr := alAt(st0, 4)
	nfx := alAt(st0, 5)
	am := alAt(st0, 6)
	cs := alAt(st0, 9)
	pfix := alAt(st0, 14)
	om := alAt(st0, 15)
	if alEq(op, alSym("movz")) {
		rd := xavI1(ins)
		imm := xavI2(ins)
		sh := xavI3(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(imm)) && alTruthy(fixnump(sh)))) {
			return st0
		} else {
			v := alWrap(alShl(imm, alWrap((sh * 16))))
			fx0 := ((v & 7) == 0)
			keepCi := ((!(rd == alAt(st0, 13))) && ((alAt(st0, 12) & xavBit(rd)) == 0))
			return xavA64GcUpdGpr(
				st0,
				rd,
				xavA64GcConstTagP(v),
				(!alTruthy(fx0)),
				fx0,
				nil,
				v,
				func() any { if alTruthy(keepCi) { return alAt(st0, 12) }; return 0 }(),
				func() any { if alTruthy(keepCi) { return alAt(st0, 13) }; return -2 }(),
			)
		}
	} else if alEq(op, alSym("movn")) {
		rd := xavI1(ins)
		imm := xavI2(ins)
		sh := xavI3(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(imm)) && alTruthy(fixnump(sh)))) {
			return st0
		} else {
			v := (alWrap(alShl(imm, alWrap((sh * 16)))) ^ -1)
			fx0 := ((v & 7) == 0)
			keepCi := ((!(rd == alAt(st0, 13))) && ((alAt(st0, 12) & xavBit(rd)) == 0))
			return xavA64GcUpdGpr(
				st0,
				rd,
				xavA64GcConstTagP(v),
				(!alTruthy(fx0)),
				fx0,
				nil,
				v,
				func() any { if alTruthy(keepCi) { return alAt(st0, 12) }; return 0 }(),
				func() any { if alTruthy(keepCi) { return alAt(st0, 13) }; return -2 }(),
			)
		}
	} else if alEq(op, alSym("movk")) {
		rd := xavI1(ins)
		imm := xavI2(ins)
		sh0 := xavI3(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(imm)) && alTruthy(fixnump(sh0)))) {
			return st0
		} else {
			sh := alWrap((sh0 * 16))
			v := func() any { if alHas(cs, rd) { return ((alGet(cs, rd) & (alWrap(alShl(65535, sh)) ^ -1)) | alWrap(alShl(imm, sh))) }; return nil }()
			fx0 := alAnd(fixnump(v), func() any { return ((v & 7) == 0) })
			keepCi := ((!(rd == alAt(st0, 13))) && ((alAt(st0, 12) & xavBit(rd)) == 0))
			return xavA64GcUpdGpr(
				st0,
				rd,
				alAnd(fixnump(v), func() any { return xavA64GcConstTagP(v) }),
				alAnd(fixnump(v), func() any { return (!alTruthy(fx0)) }),
				fx0,
				nil,
				v,
				func() any { if alTruthy(keepCi) { return alAt(st0, 12) }; return 0 }(),
				func() any { if alTruthy(keepCi) { return alAt(st0, 13) }; return -2 }(),
			)
		}
	} else if alEq(op, alSym("mov-rr")) {
		rd := xavI1(ins)
		rs := xavI2(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(rs)))) {
			return st0
		} else {
			keepCi := ((!(rd == alAt(st0, 13))) && ((alAt(st0, 12) & xavBit(rd)) == 0))
			ncfxm := func() any { if alTruthy(keepCi) { return alAt(st0, 12) }; return 0 }()
			ncinv := func() any { if alTruthy(keepCi) { return alAt(st0, 13) }; return -2 }()
			orig0 := func() any { if ((rs >= 0) && (rs < 31) && alHas(om, alWrap((rs + 256)))) { return alGet(om, alWrap((rs + 256))) }; return rs }()
			orig := func() any { if (orig0 == rd) { return rs }; return orig0 }()
			s1 := xavA64GcUpdGpr(
				st0,
				rd,
				xavA64GcRegTagP(rs, rr),
				xavA64GcRegNfxP(rs, nfx),
				xavA64GcRegPfixP(rs, pfix),
				((rs >= 0) && (rs < 31) && (!((am & xavBit(rs)) == 0))),
				func() any {
					if (rs == 31) {
						return 0
					} else if alHas(cs, rs) {
						return alGet(cs, rs)
					} else {
						return nil
					}
				}(),
				ncfxm,
				ncinv,
			)
			s2 := func() any { if ((rd >= 0) && (rd < 31) && (rs >= 0) && (rs < 31) && alHas(alAt(s1, 15), alWrap((600 + rs)))) { return alPut(s1, 15, alPut(alAt(s1, 15), alWrap((600 + rd)), alGet(alAt(s1, 15), alWrap((600 + rs))))) }; return s1 }()
			isFp, boff := func() any { if (alTruthy(alAt(st0, 1)) && (rd >= 0) && (rd < 31)) { return xavA64GcFpBase(rs, st0) }; return alValues(nil, 0) }()
			if alTruthy(isFp) {
				return alNarrow[[]any](alPut(s2, 15, alPut(alAt(s2, 15), alWrap((rd + 64)), boff)))
			} else if ((rd >= 0) && (rd < 31) && (orig >= 0) && (orig < 31) && (!(rd == orig))) {
				return alNarrow[[]any](alPut(s2, 15, alPut(alAt(s2, 15), alWrap((rd + 256)), orig)))
			} else {
				return s2
			}
		}
	} else if alEq(op, alSym("csel")) {
		rd := xavI1(ins)
		r1 := xavI2(ins)
		r2 := xavI3(ins)
		cc := xavI4(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(r1)) && alTruthy(fixnump(r2)))) {
			return st0
		} else {
			mvKeep := alAnd(
				alEqual(cc, "gt"),
				func() any {
					return alAnd(
						(r1 >= 1),
						func() any {
							return alAnd(
								(r1 <= 7),
								func() any {
									return alAnd(
										(alMapGetOr(om, 131, -1) == r1),
										func() any {
											return alAnd(
												(!((alMapGetOr(om, 129, 0) & xavBit(r1)) == 0)),
												func() any {
													return alAnd(xavA64GcRegPfixP(r1, pfix), func() any { return xavA64GcRegTagP(r2, rr) })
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
			fxm := func() any { if ((alAt(st0, 13) == -1) && (!(alAt(st0, 12) == 0))) { return (xavA64GcExpandCopies(mapKeys(om), om, alAt(st0, 12), alAt(st0, 12)) & ((am | 2080374784) ^ -1)) }; return 0 }()
			r1Fx := ((alEqual(cc, "eq") || alEqual(cc, "e")) &&
				(r1 >= 0) &&
				(r1 < 26) &&
				(!((fxm & xavBit(r1)) == 0)))
			r2Fx := (alEqual(cc, "ne") && (r2 >= 0) && (r2 < 26) && (!((fxm & xavBit(r2)) == 0)))
			isPf := alOr(
				mvKeep,
				func() any {
					return alAnd(
						alOr(r1Fx, func() any { return xavA64GcRegPfixP(r1, pfix) }),
						func() any {
							return alOr(r2Fx, func() any { return xavA64GcRegPfixP(r2, pfix) })
						},
					)
				},
			)
			isTag := alOr(
				mvKeep,
				func() any {
					return alAnd(
						alOr(r1Fx, func() any { return xavA64GcRegTagP(r1, rr) }),
						func() any {
							return alOr(r2Fx, func() any { return xavA64GcRegTagP(r2, rr) })
						},
					)
				},
			)
			isNfx := alAnd(
				(!alTruthy(mvKeep)),
				func() any {
					return alAnd(
						(!alTruthy(isPf)),
						func() any {
							return alOr(xavA64GcRegNfxP(r1, nfx), func() any { return xavA64GcRegNfxP(r2, nfx) })
						},
					)
				},
			)
			return xavA64GcUpdGpr(st0, rd, isTag, isNfx, isPf, nil, nil, 0, -2)
		}
	} else if alEq(op, alSym("csneg")) {
		rd := xavI1(ins)
		r1 := xavI2(ins)
		r2 := xavI3(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(r1)) && alTruthy(fixnump(r2)))) {
			return st0
		} else {
			isPf := alAnd(xavA64GcRegPfixP(r1, pfix), func() any { return xavA64GcRegPfixP(r2, pfix) })
			return xavA64GcUpdGpr(st0, rd, isPf, nil, isPf, nil, nil, 0, -2)
		}
	} else if alEq(op, alSym("cset")) {
		rd := xavI1(ins)
		if (!alTruthy(fixnump(rd))) {
			return st0
		} else {
			return xavA64GcCsetOm(st0, xavA64GcUpdGpr(st0, rd, nil, nil, nil, nil, nil, 0, -2), rd, xavI2(ins))
		}
	} else if (alEq(op, alSym("csinc")) || alEq(op, alSym("csinv"))) {
		return xavA64GcStepCsop(op, ins, st0)
	} else if alEq(op, alSym("adr-ldr-x")) {
		if alTruthy(fixnump(xavI1(ins))) {
			return xavA64GcUpdGpr(st0, xavI1(ins), true, nil, nil, nil, nil, 0, -2)
		} else {
			return st0
		}
	} else if alEq(op, alSym("adr-lbl-add")) {
		rd := xavI1(ins)
		off := xavI3(ins)
		if (!alTruthy(fixnump(rd))) {
			return st0
		} else {
			ok := alAnd(fixnump(off), func() any { return ((off >= 1) && (off <= 6)) })
			return xavA64GcUpdGpr(st0, rd, ok, ok, nil, nil, nil, 0, -2)
		}
	} else if (alEq(op, alSym("and-bm")) || alEq(op, alSym("and-bm0"))) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		ir := xavI3(ins)
		is := xavI4(ins)
		if (!(alTruthy(fixnump(rd)) &&
			alTruthy(fixnump(rn)) &&
			alTruthy(fixnump(ir)) &&
			alTruthy(fixnump(is)))) {
			return st0
		} else {
			isT7 := (alEq(op, alSym("and-bm")) && (ir == 0) && (is == 2))
			isFx := alOr(
				func() any { if alEq(op, alSym("and-bm0")) { return xavA64GcBm0FixP(ir, is) }; return xavA64GcAndbmFixP(ir, is) }(),
				func() any {
					return alAnd(alEq(op, alSym("and-bm0")), func() any { return xavA64GcRegPfixP(rn, pfix) })
				},
			)
			fm := func() any {
				if (alTruthy(isT7) && (rn >= 0) && (rn < 31)) {
					return xavA64GcAndbmT7Mask(
						rd,
						rn,
						om,
						func() any { if (rd == rn) { return xavA64GcExpandCopies(mapKeys(om), om, xavBit(rn), xavBit(rn)) }; return 0 }(),
					)
				} else {
					return 0
				}
			}()
			s1 := xavA64GcUpdGpr(
				st0,
				rd,
				isFx,
				nil,
				isFx,
				nil,
				nil,
				fm,
				func() any { if (!(fm == 0)) { return rd }; return -2 }(),
			)
			return xavA64GcAndbmSlotOm(s1, om, isT7, rd, rn, fm)
		}
	} else if alEq(op, alSym("ubfm")) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		ir := xavI3(ins)
		is := xavI4(ins)
		if (!(alTruthy(fixnump(rd)) &&
			alTruthy(fixnump(rn)) &&
			alTruthy(fixnump(ir)) &&
			alTruthy(fixnump(is)))) {
			return st0
		} else {
			fxp := alOr(
				xavA64GcUbfmFixP(ir, is),
				func() any {
					return alAnd(
						(ir >= 1),
						func() any {
							return alAnd(
								(ir <= 63),
								func() any {
									return alAnd(
										(is >= 0),
										func() any {
											return alAnd((is < ir), func() any { return xavA64GcRegPfixP(rn, pfix) })
										},
									)
								},
							)
						},
					)
				},
			)
			return xavA64GcUpdGpr(st0, rd, fxp, nil, fxp, nil, nil, 0, -2)
		}
	} else if (alEq(op, alSym("add-i")) ||
		alEq(op, alSym("sub-i")) ||
		alEq(op, alSym("adds-i")) ||
		alEq(op, alSym("subs-i")) ||
		alEq(op, alSym("add-i12")) ||
		alEq(op, alSym("sub-i12")) ||
		alEq(op, alSym("adds-i12")) ||
		alEq(op, alSym("subs-i12"))) {
		rd := xavI1(ins)
		rn := xavI2(ins)
		imm0 := xavI3(ins)
		if (!(alTruthy(fixnump(rd)) && alTruthy(fixnump(rn)) && alTruthy(fixnump(imm0)))) {
			return st0
		} else {
			sh12 := (alEq(op, alSym("add-i12")) ||
				alEq(op, alSym("sub-i12")) ||
				alEq(op, alSym("adds-i12")) ||
				alEq(op, alSym("subs-i12")))
			imm := func() any { if alTruthy(sh12) { return alWrap(alShl(imm0, 12)) }; return imm0 }()
			rnAm := ((rn >= 0) && (rn < 31) && (!((am & xavBit(rn)) == 0)))
			isTagAlloc := alAnd(
				alEq(op, alSym("add-i")),
				func() any {
					return alAnd(rnAm, func() any { return ((imm >= 1) && (imm <= 6)) })
				},
			)
			isAllocBump := alAnd(rnAm, func() any { return ((imm & 7) == 0) })
			imm8 := ((imm & 7) == 0)
			isPf := alAnd(imm8, func() any { return xavA64GcRegPfixP(rn, pfix) })
			isFx := alOr(
				isPf,
				func() any {
					return alAnd((imm == 0), func() any { return xavA64GcRegTagP(rn, rr) })
				},
			)
			s1 := func() any {
				s0 := xavA64GcUpdGpr(
					st0,
					rd,
					alOr(isTagAlloc, func() any { return isFx }),
					alOr(
						isTagAlloc,
						func() any {
							return alAnd((imm == 0), func() any { return xavA64GcRegNfxP(rn, nfx) })
						},
					),
					isPf,
					isAllocBump,
					nil,
					0,
					-2,
				)
				if (alEq(op, alSym("adds-i")) ||
					alEq(op, alSym("subs-i")) ||
					alEq(op, alSym("adds-i12")) ||
					alEq(op, alSym("subs-i12"))) {
					return alPut(s0, 15, alDel(alDel(alDel(alAt(s0, 15), 131), 640), 850))
				} else {
					return s0
				}
			}()
			isFpOp := alAnd(
				alAt(st0, 1),
				func() any {
					return ((rd >= 0) &&
						(rd < 31) &&
						(alEq(op, alSym("add-i")) ||
							alEq(op, alSym("sub-i")) ||
							alEq(op, alSym("add-i12")) ||
							alEq(op, alSym("sub-i12"))))
				},
			)
			isFp, boff := func() any { if alTruthy(isFpOp) { return xavA64GcFpBase(rn, st0) }; return alValues(nil, 0) }()
			if alTruthy(isFp) {
				return alNarrow[[]any](alPut(s1, 15, alPut(alAt(s1, 15), alWrap((rd + 64)), func() any { if (alEq(op, alSym("sub-i")) || alEq(op, alSym("sub-i12"))) { return alWrap((boff - imm)) }; return alWrap((boff + imm)) }())))
			} else if (alEq(op, alSym("add-i")) &&
				(imm >= 11) &&
				((alWrap((imm - 11)) & 7) == 0) &&
				(rd >= 0) &&
				(rd < 31) &&
				(rn >= 0) &&
				(rn < 31) &&
				(alMapGetOr(om, alWrap((600 + rn)), 0) == 1)) {
				return alNarrow[[]any](alPut(s1, 15, alPut(alAt(s1, 15), alWrap((600 + rd)), 2)))
			} else if (alTruthy(imm8) &&
				(!alTruthy(rnAm)) &&
				(rd >= 0) &&
				(rd < 26) &&
				(rn >= 0) &&
				(rn < 26) &&
				(!(alHas(om, alWrap((rn + 64)))))) {
				orig := func() any { if alHas(om, alWrap((rn + 256))) { return alGet(om, alWrap((rn + 256))) }; return rn }()
				if ((orig >= 0) && (orig < 26) && (!(rd == orig))) {
					return alNarrow[[]any](alPut(s1, 15, alPut(alAt(s1, 15), alWrap((rd + 256)), orig)))
				} else {
					return s1
				}
			} else {
				return s1
			}
		}
	} else {
		return xavA64GcStepGprAlu(ins, st0)
	}
}

// Update MV-receive cascade NZCV proof (`om[131]`: `0` after `cmp-r rmk 29`, `k` after `ccmp-i rcnt k 4 eq/gt`) on a flag-setting op.
// local
func xavA64GcMvFlagOm(ins []any, om XaiIntIntMap) XaiIntIntMap {
	op := alHead(ins)
	mvp := alMapGetOr(om, 129, 0)
	if (mvp == 0) {
		if alHas(om, 131) {
			return alNarrow[XaiIntIntMap](alDel(om, 131))
		} else {
			return om
		}
	} else if (alEq(op, alSym("cmp-r")) &&
		alHas(om, 132) &&
		alTruthy(func() any {
			rmk := alGet(om, 132)
			a := xavI1(ins)
			b := xavI2(ins)
			return ((alEqual(a, rmk) && alEqual(b, 29)) || (alEqual(a, 29) && alEqual(b, rmk)))
		}())) {
		return alNarrow[XaiIntIntMap](alPut(om, 131, 0))
	} else if (alEq(op, alSym("ccmp-i")) &&
		alHas(om, 130) &&
		alHas(om, 131) &&
		alEqual(xavI1(ins), alGet(om, 130)) &&
		alEqual(xavI3(ins), 4) &&
		alTruthy(fixnump(xavI2(ins))) &&
		(xavI2(ins) >= 1) &&
		(xavI2(ins) <= 7) &&
		(alShr(mvp, xavI2(ins)) > 0) &&
		alTruthy(func() any {
			prev := alGet(om, 131)
			cc := xavI4(ins)
			return (((prev == 0) && alEqual(cc, "eq")) ||
				((prev >= 1) && (xavI2(ins) > prev) && alEqual(cc, "gt")))
		}())) {
		return alNarrow[XaiIntIntMap](alPut(om, 131, xavI2(ins)))
	} else if alHas(om, 131) {
		return alNarrow[XaiIntIntMap](alDel(om, 131))
	} else {
		return om
	}
}

// Step one non-branch AArch64 instruction for R1-R4 GC-root value-kind tracking.
// local
func xavA64GcStepInst(ins []any, st []any, metaNgc int64, sn XaiStrSet, ln XaiStrSet, lf XaiStrIntMap, fnName string, idx int64) (bool, []any, string) {
	op := alHead(ins)
	rr := alAt(st, 4)
	nfx := alAt(st, 5)
	am := alAt(st, 6)
	cs := alAt(st, 9)
	pf := alAt(st, 14)
	om := alAt(st, 15)
	vn := (alAt(st, 7) & (xavA64FpDestMask(ins) ^ -1))
	st0 := func() any {
		if (vn == alAt(st, 7)) {
			return st
		} else {
			return xavA64GcMk(
				alAt(st, 0),
				alAt(st, 1),
				alAt(st, 2),
				alAt(st, 3),
				rr,
				nfx,
				am,
				vn,
				alAt(st, 8),
				cs,
				alAt(st, 10),
				alAt(st, 11),
				alAt(st, 12),
				alAt(st, 13),
				pf,
				om,
			)
		}
	}()
	if (alEq(op, alSym("lbl")) ||
		alEq(op, alSym("nop")) ||
		alEq(op, alSym("align32")) ||
		alEq(op, alSym("dmb-ish")) ||
		alEq(op, alSym("dmb-ishst")) ||
		alEq(op, alSym("yield"))) {
		return true, st0, ""
	} else if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
		return xavA64GcStepCall(ins, st0, metaNgc, sn, ln, lf, fnName, idx)
	} else if (alEq(op, alSym("stp-pre")) &&
		alEqual(xavI1(ins), 29) &&
		alEqual(xavI2(ins), 30) &&
		alEqual(xavI3(ins), 31)) {
		return true, xavA64GcMk(
			alWrap((alAt(st0, 0) + alWrap((8 * xavI4(ins))))),
			nil,
			alAt(st0, 2),
			-1,
			rr,
			nfx,
			am,
			vn,
			map[any]any{},
			cs,
			0,
			map[any]any{},
			0,
			-2,
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("ldp-post")) &&
		alEqual(xavI1(ins), 29) &&
		alEqual(xavI2(ins), 30) &&
		alEqual(xavI3(ins), 31)) {
		return true, xavA64GcMk(
			alWrap((alAt(st0, 0) + alWrap((8 * xavI4(ins))))),
			nil,
			0,
			-1,
			rr,
			nfx,
			am,
			vn,
			map[any]any{},
			cs,
			0,
			map[any]any{},
			0,
			-2,
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("mov-rr")) && alEqual(xavI1(ins), 29) && alEqual(xavI2(ins), 31)) {
		return true, xavA64GcMk(
			alAt(st0, 0),
			true,
			alAt(st0, 0),
			-1,
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			0,
			-2,
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("mov-rr")) && alEqual(xavI1(ins), 31) && alEqual(xavI2(ins), 29)) {
		return true, xavA64GcMk(
			alAt(st0, 2),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			0,
			-2,
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("sub-i")) && alEqual(xavI1(ins), 31) && alEqual(xavI2(ins), 31)) {
		return true, xavA64GcMk(
			alWrap((alAt(st0, 0) - xavI3(ins))),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			alAt(st0, 12),
			alAt(st0, 13),
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("add-i")) && alEqual(xavI1(ins), 31) && alEqual(xavI2(ins), 31)) {
		return true, xavA64GcMk(
			alWrap((alAt(st0, 0) + xavI3(ins))),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			alAt(st0, 12),
			alAt(st0, 13),
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("sub-i12")) && alEqual(xavI1(ins), 31) && alEqual(xavI2(ins), 31)) {
		return true, xavA64GcMk(
			alWrap((alAt(st0, 0) - alWrap(alShl(xavI3(ins), 12)))),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			alAt(st0, 12),
			alAt(st0, 13),
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("add-i12")) && alEqual(xavI1(ins), 31) && alEqual(xavI2(ins), 31)) {
		return true, xavA64GcMk(
			alWrap((alAt(st0, 0) + alWrap(alShl(xavI3(ins), 12)))),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			alAt(st0, 12),
			alAt(st0, 13),
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("v-dup-gpr")) &&
		alEq(xavI1(ins), alSym("d2")) &&
		alTruthy(fixnump(xavI2(ins))) &&
		alTruthy(fixnump(xavI3(ins))) &&
		(alMapGetOr(cs, xavI3(ins), -1) == 7)) {
		return true, xavA64GcMk(
			alAt(st0, 0),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			(vn | xavA64Vbit(xavI2(ins))),
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			alAt(st0, 12),
			alAt(st0, 13),
			pf,
			om,
		), ""
	} else if (alEq(op, alSym("tst-bm")) &&
		alTruthy(fixnump(xavI1(ins))) &&
		alEqual(xavI2(ins), 0) &&
		alEqual(xavI3(ins), 2)) {
		rn := xavI1(ins)
		fm := func() any { if ((rn >= 0) && (rn < 31)) { return (xavBit(rn) | alMapGetOr(om, rn, 0)) }; return 0 }()
		om1 := alDel(alDel(alDel(om, 131), 640), 850)
		return true, xavA64GcMk(
			alAt(st0, 0),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			fm,
			-1,
			pf,
			om1,
		), ""
	} else if (alEq(op, alSym("cmp-i")) &&
		alTruthy(fixnump(xavI1(ins))) &&
		alEqual(xavI2(ins), 0) &&
		alTruthy(func() any {
			r := xavI1(ins)
			return (((!(alAt(st0, 12) == 0)) && (r == alAt(st0, 13))) ||
				((r >= 0) && (r < 31) && alHas(om, alWrap((700 + r)))))
		}())) {
		r := xavI1(ins)
		fm := func() any { if ((!(alAt(st0, 12) == 0)) && (r == alAt(st0, 13))) { return alAt(st0, 12) }; return alGet(om, alWrap((700 + r))) }()
		om1 := xavA64GcCmpSlotOm(alDel(alDel(om, 131), 640), op, r, 0)
		return true, xavA64GcMk(
			alAt(st0, 0),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			fm,
			-1,
			pf,
			om1,
		), ""
	} else if ((alEq(op, alSym("cmp-i")) || alEq(op, alSym("cmn-i"))) &&
		alTruthy(fixnump(xavI1(ins))) &&
		alTruthy(fixnump(xavI2(ins))) &&
		(xavI1(ins) >= 0) &&
		(xavI1(ins) < 26) &&
		((xavI2(ins) & 7) == 0)) {
		om1 := xavA64GcCmpSlotOm(
			xavA64GcFxvFlagOm(ins, xavA64GcMvFlagOm(ins, om), pf),
			op,
			xavI1(ins),
			xavI2(ins),
		)
		return true, xavA64GcMk(
			alAt(st0, 0),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			xavBit(xavI1(ins)),
			-1,
			pf,
			om1,
		), ""
	} else if (alEq(op, alSym("ccmp-i")) &&
		(!(alAt(st0, 12) == 0)) &&
		alTruthy(fixnump(xavI3(ins))) &&
		(xavI3(ins) >= 0) &&
		(xavI3(ins) <= 15) &&
		stringp(xavI4(ins)) &&
		alTruthy(func() any {
			ci := alAt(st0, 13)
			cc := xavI4(ins)
			return (((ci == -1) && (alEqual(cc, "eq") || alEqual(cc, "e"))) ||
				((ci <= -4) && (ci >= -19) && (xavA64NzcvCcEval(cc, alWrap((-4 - ci))) == 0)))
		}())) {
		om1 := alDel(alDel(xavA64GcMvFlagOm(ins, om), 640), 850)
		return true, xavA64GcMk(
			alAt(st0, 0),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			alAt(st0, 12),
			alWrap((-4 - xavI3(ins))),
			pf,
			om1,
		), ""
	} else if (alEq(op, alSym("ccmp-i")) &&
		alTruthy(fixnump(xavI1(ins))) &&
		alEqual(xavI2(ins), 0) &&
		alTruthy(fixnump(xavI3(ins))) &&
		((xavI3(ins) & 4) == 0) &&
		(xavI1(ins) >= 0) &&
		(xavI1(ins) < 31) &&
		alHas(om, alWrap((700 + xavI1(ins))))) {
		om1 := alDel(alDel(xavA64GcMvFlagOm(ins, om), 640), 850)
		return true, xavA64GcMk(
			alAt(st0, 0),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			alGet(om, alWrap((700 + xavI1(ins)))),
			-1,
			pf,
			om1,
		), ""
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("cmp-i"), alSym("cmp-i12"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("cmn-i"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("fcmp-dd"):
			return true
		default:
			return nil
		}
	}()) {
		om1 := xavA64GcCmpSlotOm(
			xavA64GcFxvFlagOm(ins, xavA64GcMvFlagOm(ins, om), pf),
			op,
			xavI1(ins),
			xavI2(ins),
		)
		return true, xavA64GcMk(
			alAt(st0, 0),
			alAt(st0, 1),
			alAt(st0, 2),
			alAt(st0, 3),
			rr,
			nfx,
			am,
			vn,
			alAt(st0, 8),
			cs,
			alAt(st0, 10),
			alAt(st0, 11),
			func() any { if (alAt(st0, 13) >= 0) { return alAt(st0, 12) }; return 0 }(),
			func() any { if (alAt(st0, 13) >= 0) { return alAt(st0, 13) }; return -2 }(),
			pf,
			om1,
		), ""
	} else if alTruthy(xavA64GcStoreP(ins)) {
		_, base, lo, hi := xavA64StoreSpan(ins)
		isFp, boff := xavA64GcFpBase(base, st0)
		if alTruthy(isFp) {
			return xavA64GcStepStkStore(ins, st0, base, alWrap((boff + lo)), alWrap((boff + hi)), fnName, idx)
		} else {
			om1 := func() any { if (base == 28) { return om }; return xavA64GcOrrmKillAllStk(mapKeys(om), om) }()
			om2 := func() any { if ((base == 28) && (lo < 928) && (hi > 512) && alHas(om1, 128)) { return alDel(om1, 128) }; return om1 }()
			om3 := func() any { if ((base == 28) && (lo < 232) && (hi > 216) && alHas(om2, 129)) { return alDel(om2, 129) }; return om2 }()
			return true, alPut(st0, 15, om3), ""
		}
	} else if (alEq(op, alSym("adr-ldr-x")) &&
		alTruthy(fixnump(xavI1(ins))) &&
		stringp(xavI2(ins)) &&
		(!((alMapGetOr(lf, xavI2(ins), 0) & 256) == 0))) {
		rd := xavI1(ins)
		s1 := xavA64GcUpdGpr(st0, rd, true, nil, nil, nil, nil, 0, -2)
		return true, func() any { if ((rd >= 0) && (rd < 31)) { return alPut(s1, 15, alPut(alAt(s1, 15), alWrap((600 + rd)), 1)) }; return s1 }(), ""
	} else {
		return true, xavA64GcStepGpr(ins, st0), ""
	}
}

// Delete all keys in `ks` whose bit is set in `wm` from constant map `cs`.
// local
func xavA64GcDelMask(ks []any, cs XaiIntIntMap, wm int64) XaiIntIntMap {
	if (ks == nil) {
		return cs
	} else {
		k := alHead(ks)
		return xavA64GcDelMask(
			alTail(ks),
			func() any { if ((k >= 0) && (k < 31) && (!((wm & xavBit(k)) == 0))) { return alDel(cs, k) }; return cs }(),
			wm,
		)
	}
}

// Step instructions `[i, lim)` of one basic block for R1-R4 GC-root verification.
// local
func xavA64GcStepBlk(imap []any, i int64, lim int64, st []any, metaNgc int64, sn XaiStrSet, ln XaiStrSet, lf XaiStrIntMap, fnName string) (bool, []any, string, bool) {
	if (i >= lim) {
		return true, st, "", nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		nextBrk := ((alWrap((i + 1)) < lim) && alEq(alHead(alAt(imap, alWrap((i + 1)))), alSym("brk")))
		if alEq(op, alSym("brk")) {
			return true, st, "", true
		} else if (alEq(op, alSym("bl")) &&
			stringp(xavI1(ins)) &&
			alTruthy(xavA64TrapLblP(xavI1(ins))) &&
			alTruthy(nextBrk)) {
			return true, st, "", true
		} else {
			ok, nst, msg := xavA64GcStepInst(ins, st, metaNgc, sn, ln, lf, fnName, i)
			if (!alTruthy(ok)) {
				return nil, nst, msg, nil
			} else {
				return xavA64GcStepBlk(imap, alWrap((i + 1)), lim, nst, metaNgc, sn, ln, lf, fnName)
			}
		}
	}
}

// Refine `st` on a `cbz`-taken / `cbnz`-fallthrough edge: GPR `r` is proven equal to `0` (fixnum 0 = tagged + pfix).
// local
func xavA64GcRefineZero(st []any, r int64) []any {
	if ((r < 0) || (r >= 31)) {
		return st
	} else {
		return xavA64GcMk(
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			alAt(st, 3),
			xavA64GcBset(alAt(st, 4), r, nil),
			xavA64GcBset(alAt(st, 5), r, nil),
			xavA64GcBset(alAt(st, 6), r, nil),
			alAt(st, 7),
			alAt(st, 8),
			alPut(alAt(st, 9), r, 0),
			alAt(st, 10),
			alAt(st, 11),
			alAt(st, 12),
			alAt(st, 13),
			xavA64GcBset(alAt(st, 14), r, true),
			alAt(st, 15),
		)
	}
}

// Expand fixnum-proven bitmask `rm` across live exact register copies (`om[256+rd] == rs` implies `reg[rd] == reg[rs]`).
// local
func xavA64GcExpandCopies(ks []any, om XaiIntIntMap, rm int64, acc int64) int64 {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if ((k >= 256) && (k < 287)) {
			rd := alWrap((k - 256))
			rs := alGet(om, k)
			bd := xavBit(rd)
			bs := xavBit(rs)
			hit := ((!((rm & bd) == 0)) || (!((rm & bs) == 0)))
			return xavA64GcExpandCopies(
				alTail(ks),
				om,
				rm,
				func() any { if alTruthy(hit) { return (acc | (bd | bs)) }; return acc }(),
			)
		} else {
			return xavA64GcExpandCopies(alTail(ks), om, rm, acc)
		}
	}
}

// Upgrade tagged stack slots aliased to a newly proven-fixnum register (`om[512+r] == off`) to slot kind `3` (`pfix`).
// local
func xavA64GcRefineFxSlots(ks []any, om XaiIntIntMap, okm int64, sl XaiIntIntMap) XaiIntIntMap {
	if (ks == nil) {
		return sl
	} else {
		k := alHead(ks)
		if ((k >= 512) && (k < 543) && (!((okm & xavBit(alWrap((k - 512)))) == 0))) {
			w := alGet(om, k)
			sk := alMapGetOr(sl, w, 2)
			return xavA64GcRefineFxSlots(
				alTail(ks),
				om,
				okm,
				func() any { if (sk == 1) { return alPut(sl, w, 3) }; return sl }(),
			)
		} else {
			return xavA64GcRefineFxSlots(alTail(ks), om, okm, sl)
		}
	}
}

// Refine `st` on a fixnum-guard edge (every GPR in bitmask `rm`, its live reg copies, and aliased tagged stack slots).
// local
func xavA64GcRefineFx(st []any, rm int64) []any {
	om := alAt(st, 15)
	ks := mapKeys(om)
	rm1 := xavA64GcExpandCopies(ks, om, rm, rm)
	rm2 := xavA64GcExpandCopies(ks, om, rm1, rm1)
	okm := (rm2 & ((alAt(st, 6) | 2080374784) ^ -1))
	if (okm == 0) {
		return st
	} else {
		return xavA64GcMk(
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			alAt(st, 3),
			(alAt(st, 4) & (okm ^ -1)),
			(alAt(st, 5) & (okm ^ -1)),
			alAt(st, 6),
			alAt(st, 7),
			xavA64GcRefineFxSlots(ks, om, okm, alAt(st, 8)),
			alAt(st, 9),
			alAt(st, 10),
			alAt(st, 11),
			func() any { if (alAt(st, 13) >= 0) { return alAt(st, 12) }; return 0 }(),
			func() any { if (alAt(st, 13) >= 0) { return alAt(st, 13) }; return -2 }(),
			(alAt(st, 14) | okm),
			om,
		)
	}
}

// Enqueue successor edge `(tgt-blk . edge-st)` into worklist `(wl . in-map)`.
// local
func xavA64GcPush(bi int64, st []any, wl []any, inM map[any]any) ([]any, map[any]any) {
	if (!(alHas(inM, bi))) {
		return alCons(bi, wl), alPut(inM, bi, st)
	} else {
		old := alGet(inM, bi)
		mrg := xavA64GcMerge(old, st)
		if alTruthy(xavA64GcStEqP(old, mrg)) {
			return wl, inM
		} else {
			return alCons(bi, wl), alPut(inM, bi, mrg)
		}
	}
}

// Look up jump table `tlbl` in `jtbls` (`((jtbl-lbl . targets) ...)`), returning its target list or nil.
// local
func xavA64GcFindJtbl(jtbls []any, tlbl string) []any {
	if (jtbls == nil) {
		return nil
	} else if (pairp(alHead(jtbls)) && alEqual(alHead(alHead(jtbls)), tlbl)) {
		return alTail(alHead(jtbls))
	} else {
		return xavA64GcFindJtbl(alTail(jtbls), tlbl)
	}
}

// Enqueue all local jump-table target blocks of `jtbls` (`((jtbl-lbl . targets) ...)`) from `st`.
// local
func xavA64GcPushJtbls(jtbls []any, st []any, l2b XaiStrIntMap, wl []any, inM map[any]any) ([]any, map[any]any) {
	if (jtbls == nil) {
		return wl, inM
	} else {
		ent := alHead(jtbls)
		if (pairp(ent) && pairp(alTail(ent))) {
			w1, m1 := xavA64GcPushLbls(alTail(ent), st, l2b, wl, inM)
			return xavA64GcPushJtbls(alTail(jtbls), st, l2b, w1, m1)
		} else {
			return xavA64GcPushJtbls(alTail(jtbls), st, l2b, wl, inM)
		}
	}
}

// Enqueue each label in `lbls` present in `l2b`.
// local
func xavA64GcPushLbls(lbls []any, st []any, l2b XaiStrIntMap, wl []any, inM map[any]any) ([]any, map[any]any) {
	if (lbls == nil) {
		return wl, inM
	} else {
		bi := alMapGetOr(l2b, xavLblKey(alHead(lbls)), -1)
		if (bi >= 0) {
			w1, m1 := xavA64GcPush(bi, st, wl, inM)
			return xavA64GcPushLbls(alTail(lbls), st, l2b, w1, m1)
		} else {
			return xavA64GcPushLbls(alTail(lbls), st, l2b, wl, inM)
		}
	}
}

// Refine `st1` on a `cbz`-taken / `cbnz`-fallthrough edge for register `br` (zero + GPR/stack-slot tag-test).
// local
func xavA64GcRefineCbz(st1 []any, br any, cfxm int64, cinv int64) []any {
	if (!alTruthy(fixnump(br))) {
		return st1
	} else {
		s0 := xavA64GcRefineZero(st1, br)
		tfm := func() any {
			if ((cinv >= 0) && (br == cinv) && (!(cfxm == 0))) {
				return cfxm
			} else if ((br >= 0) && (br < 31)) {
				return alMapGetOr(alAt(st1, 15), alWrap((700 + br)), 0)
			} else {
				return 0
			}
		}()
		s1 := func() any { if (!(tfm == 0)) { return xavA64GcRefineFx(s0, tfm) }; return s0 }()
		if ((br >= 0) && (br < 31) && alHas(alAt(s1, 15), alWrap((800 + br)))) {
			return xavA64GcRefineSlotPfix(s1, alGet(alAt(s1, 15), alWrap((800 + br))))
		} else {
			return s1
		}
	}
}

// Worklist CFG fixpoint for AArch64 GC-root value-kind R1-R4 verification on one function.
// local
func xavA64GcWl(wl []any, inM map[any]any, bmap []any, imap []any, l2b XaiStrIntMap, jtbls []any, metaNgc int64, sn XaiStrSet, ln XaiStrSet, lf XaiStrIntMap, fnName string, steps int64, lim int64) (bool, string) {
	if (wl == nil) {
		return true, "OK"
	} else if (steps >= lim) {
		return nil, alCat(fnName, ": AArch64 R1-R4 GC-root verifier worklist limit exceeded")
	} else {
		bi := alHead(wl)
		rest := alTail(wl)
		st := alGet(inM, bi)
		br := alAt(bmap, bi)
		s := alHead(br)
		e := alTail(br)
		lastI := alWrap((e - 1))
		lastIns := func() any { if (lastI >= s) { return alAt(imap, lastI) }; return nil }()
		top := func() any { if pairp(lastIns) { return alHead(lastIns) }; return nil }()
		isTerm := func() any {
			__xar_case_k := top
			switch __xar_case_k {
			case alSym("b"), alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"), alSym("ret"), alSym("br"), alSym("brk"):
				return true
			default:
				return nil
			}
		}()
		bodyEnd := func() any { if alTruthy(isTerm) { return lastI }; return e }()
		ok, st1, msg, dead := xavA64GcStepBlk(imap, s, bodyEnd, st, metaNgc, sn, ln, lf, fnName)
		if (!alTruthy(ok)) {
			return nil, msg
		} else if alTruthy(dead) {
			return xavA64GcWl(
				rest,
				inM,
				bmap,
				imap,
				l2b,
				jtbls,
				metaNgc,
				sn,
				ln,
				lf,
				fnName,
				alWrap((steps + 1)),
				lim,
			)
		} else if (!alTruthy(isTerm)) {
			if (alWrap((bi + 1)) < alLen(bmap)) {
				w1, m1 := xavA64GcPush(alWrap((bi + 1)), st1, rest, inM)
				return xavA64GcWl(
					w1,
					m1,
					bmap,
					imap,
					l2b,
					jtbls,
					metaNgc,
					sn,
					ln,
					lf,
					fnName,
					alWrap((steps + 1)),
					lim,
				)
			} else {
				return xavA64GcWl(
					rest,
					inM,
					bmap,
					imap,
					l2b,
					jtbls,
					metaNgc,
					sn,
					ln,
					lf,
					fnName,
					alWrap((steps + 1)),
					lim,
				)
			}
		} else if (alEq(top, alSym("ret")) || alEq(top, alSym("brk"))) {
			return xavA64GcWl(
				rest,
				inM,
				bmap,
				imap,
				l2b,
				jtbls,
				metaNgc,
				sn,
				ln,
				lf,
				fnName,
				alWrap((steps + 1)),
				lim,
			)
		} else if alEq(top, alSym("br")) {
			isJt, tlbl, _ := xavA64MatchJtblBr(imap, s, lastI, xavI1(lastIns))
			tgts := func() any { if (alTruthy(isJt) && stringp(tlbl)) { return xavA64GcFindJtbl(jtbls, tlbl) }; return nil }()
			w1, m1 := func() any { if pairp(tgts) { return xavA64GcPushLbls(tgts, st1, l2b, rest, inM) }; return xavA64GcPushJtbls(jtbls, st1, l2b, rest, inM) }()
			return xavA64GcWl(
				w1,
				m1,
				bmap,
				imap,
				l2b,
				jtbls,
				metaNgc,
				sn,
				ln,
				lf,
				fnName,
				alWrap((steps + 1)),
				lim,
			)
		} else if alEq(top, alSym("b")) {
			ti := alMapGetOr(l2b, xavLblKey(xavI1(lastIns)), -1)
			if (ti >= 0) {
				w1, m1 := xavA64GcPush(ti, st1, rest, inM)
				return xavA64GcWl(
					w1,
					m1,
					bmap,
					imap,
					l2b,
					jtbls,
					metaNgc,
					sn,
					ln,
					lf,
					fnName,
					alWrap((steps + 1)),
					lim,
				)
			} else {
				return xavA64GcWl(
					rest,
					inM,
					bmap,
					imap,
					l2b,
					jtbls,
					metaNgc,
					sn,
					ln,
					lf,
					fnName,
					alWrap((steps + 1)),
					lim,
				)
			}
		} else {
			tgt := func() any { if (alEq(top, alSym("tbz")) || alEq(top, alSym("tbnz"))) { return xavI3(lastIns) }; return xavI2(lastIns) }()
			ti := alMapGetOr(l2b, xavLblKey(tgt), -1)
			cfxm := alAt(st1, 12)
			cinv := alAt(st1, 13)
			cc := func() any { if alEq(top, alSym("bcond")) { return xavI1(lastIns) }; return "" }()
			eqP := (alEqual(cc, "eq") || alEqual(cc, "e"))
			neP := alEqual(cc, "ne")
			ccEv := func() any { if (alEq(top, alSym("bcond")) && (cinv <= -4) && (cinv >= -19) && (!(cfxm == 0))) { return xavA64NzcvCcEval(cc, alWrap((-4 - cinv))) }; return -1 }()
			stT := xavA64GcBcondSlotPfix(
				xavA64GcFxvBcond(
					func() any {
						if (alEq(top, alSym("bcond")) && alTruthy(eqP) && (cinv == -1) && (!(cfxm == 0))) {
							return xavA64GcRefineFx(st1, cfxm)
						} else if (ccEv == 0) {
							return xavA64GcRefineFx(st1, cfxm)
						} else if alEq(top, alSym("cbz")) {
							return xavA64GcRefineCbz(st1, xavI1(lastIns), cfxm, cinv)
						} else if (alEq(top, alSym("cbnz")) &&
							alTruthy(fixnump(xavI1(lastIns))) &&
							(xavI1(lastIns) >= 0) &&
							(xavI1(lastIns) < 31) &&
							alHas(alAt(st1, 15), alWrap((750 + xavI1(lastIns))))) {
							return xavA64GcRefineFx(st1, alGet(alAt(st1, 15), alWrap((750 + xavI1(lastIns)))))
						} else {
							return st1
						}
					}(),
					cc,
					true,
				),
				top,
				eqP,
			)
			stF := xavA64GcBcondSlotPfix(
				xavA64GcFxvBcond(
					func() any {
						if (alEq(top, alSym("bcond")) && alTruthy(neP) && (cinv == -1) && (!(cfxm == 0))) {
							return xavA64GcRefineFx(st1, cfxm)
						} else if (ccEv == 1) {
							return xavA64GcRefineFx(st1, cfxm)
						} else if alEq(top, alSym("cbnz")) {
							return xavA64GcRefineCbz(st1, xavI1(lastIns), cfxm, cinv)
						} else if (alEq(top, alSym("cbz")) &&
							alTruthy(fixnump(xavI1(lastIns))) &&
							(xavI1(lastIns) >= 0) &&
							(xavI1(lastIns) < 31) &&
							alHas(alAt(st1, 15), alWrap((750 + xavI1(lastIns))))) {
							return xavA64GcRefineFx(st1, alGet(alAt(st1, 15), alWrap((750 + xavI1(lastIns)))))
						} else {
							return st1
						}
					}(),
					cc,
					nil,
				),
				top,
				neP,
			)
			w1, m1 := func() any { if (ti >= 0) { return xavA64GcPush(ti, stT, rest, inM) }; return alValues(rest, inM) }()
			w2, m2 := func() any { if (alWrap((bi + 1)) < alLen(bmap)) { return xavA64GcPush(alWrap((bi + 1)), stF, w1, m1) }; return alValues(w1, m1) }()
			return xavA64GcWl(
				w2,
				m2,
				bmap,
				imap,
				l2b,
				jtbls,
				metaNgc,
				sn,
				ln,
				lf,
				fnName,
				alWrap((steps + 1)),
				lim,
			)
		}
	}
}

// Verify R1-R4 GC-root value-kind invariants on one AArch64 MIR function entry `fent`.
// local
func xavA64GcVerifyFn(fent []any, lmod any, cfg any, sn XaiStrSet, ln XaiStrSet, lf XaiStrIntMap) (bool, string) {
	fnName := nth(0, fent)
	metaNgc := nth(1, fent)
	insts := nth(4, fent)
	jtbls := func() any { if (xavListLen(fent) >= 6) { return nth(5, fent) }; return nil }()
	imap := func() any { if pairp(cfg) { return nth(0, cfg) }; return alApply(vec, insts) }()
	ix := func() any { if pairp(cfg) { return nil }; return xavA64IndexLoop(insts, 0, 0, 0, nil, nil, map[any]any{}, map[any]any{}) }()
	bmap := func() any { if pairp(cfg) { return nth(1, cfg) }; return alApply(vec, nth(0, ix)) }()
	l2b := func() any { if pairp(cfg) { return nth(3, cfg) }; return nth(1, ix) }()
	nb := alLen(bmap)
	epfix, expfix := xavA64GcEntryPfix(fent, lmod)
	return xavA64GcWl(
		[]any{0},
		alPut(map[any]any{}, 0, xavA64GcEntrySt(epfix, expfix)),
		bmap,
		imap,
		l2b,
		jtbls,
		metaNgc,
		sn,
		ln,
		lf,
		fnName,
		0,
		alWrap((256 + alWrap((nb * 32)))),
	)
}

// Verify R1-R4 GC-root value-kind invariants across all AArch64 MIR functions in `mir-fns`.
func xavA64GcR14VerifyMod(mirFns []any, lmod any, cfgm map[any]any, strictNoalloc XaiStrSet) (bool, string) {
	ln := xavA64GcLocalNogc(mirFns, cfgm, strictNoalloc)
	lf := xavA64GcAddFixvecs(mirFns, lmod, xavA64GcLocalFixret(mirFns, lmod))
	return xavA64GcVerifyModLoop(mirFns, lmod, cfgm, strictNoalloc, ln, lf)
}

// Loop verifying every function in `fents` under `xav-a64-gc-verify-fn`.
// local
func xavA64GcVerifyModLoop(fents []any, lmod any, cfgm map[any]any, sn XaiStrSet, ln XaiStrSet, lf XaiStrIntMap) (bool, string) {
	if (fents == nil) {
		return true, "OK"
	} else {
		fe := alHead(fents)
		nm := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return "" }()
		ok, msg := xavA64GcVerifyFn(fe, lmod, alMapGetOr(cfgm, nm, nil), sn, ln, lf)
		if (!alTruthy(ok)) {
			return nil, msg
		} else {
			return xavA64GcVerifyModLoop(alTail(fents), lmod, cfgm, sn, ln, lf)
		}
	}
}

