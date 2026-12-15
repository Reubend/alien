// [Alien pure view (go) | 111 fns, 0 structs | 3 effectful]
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
func alList(xs ...any) []any { return xs }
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
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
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

// Inline fast-path macro for `xav-amir-step-fpm-fast`: uses precomputed `bare` (`xav-fpm-bare-p fpm`) to avoid
// redundant `fpm` probes and 10-arg calls on ~85% of instructions.
// macro
func xavAmirStepFpmInline(ins any, prevIns any, op any, rsp any, framed any, fpm any, bare any, l2b any, rmask any, wmask any, codeLbls any, nhrCs3 any) any {
	return alQuasiquote(alList(alSym("if"), alList(alSym("and"), alUnquote(bare), alList(alSym("fx="), alUnquote(nhrCs3), 0), alList(alSym("not"), alList(alSym("or"), alList(alSym("fx="), alUnquote(op), 15), alList(alSym("fx="), alUnquote(op), 16), alList(alSym("fx="), alUnquote(op), 53), alList(alSym("fx="), alUnquote(op), 70), alList(alSym("fx="), alUnquote(op), 76), alList(alSym("fx="), alUnquote(op), 148), alList(alSym("and"), alList(alSym("fx="), alUnquote(op), 1), alList(alSym("let"), alList(alList(alSym("_s"), alList(alSym("xav-i2"), alUnquote(ins)))), alList(alSym("or"), alList(alSym("fx="), alSym("_s"), 4), alList(alSym("fx="), alSym("_s"), 5)))), alList(alSym("and"), alList(alSym("fx="), alUnquote(op), 14), alList(alSym("let"), alList(alList(alSym("_b"), alList(alSym("xav-i2"), alUnquote(ins)))), alList(alSym("or"), alList(alSym("fx="), alSym("_b"), 4), alList(alSym("fx="), alSym("_b"), 5)))), alList(alSym("and"), alList(alSym("not"), alList(alSym("fx="), alUnquote(wmask), 0)), alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alUnquote(rmask), 48), 0)))))), alUnquote(fpm), alList(alSym("xav-amir-step-fpm-fast"), alUnquote(ins), alUnquote(prevIns), alUnquote(rsp), alUnquote(framed), alUnquote(fpm), alUnquote(l2b), alUnquote(rmask), alUnquote(wmask), alUnquote(codeLbls), alUnquote(nhrCs3))))
}

// Final post-state of `ins` stepped from `st` with the stage fields given, built in ONE allocation with three folds:
// every GPR holding a local code label or exact label address (fpm keys 36, 37) turns raw (kind 2, no non-fixnum,
// header, fixnum, untag or `cd.ptr60` proof: a code address is never an Alien value), the unsigned bound step when `sw` bit 32
// asks for it (xav-ubnd-step-inst), and the closure CFI words when bit 33 does (xav-amir-cfi-words, computed from the
// demoted kinds; otherwise the CFI slots of `st` carry over); `sw` packs the GPR read (bits 0..15) and write (bits
// 16..31) masks of `ins`; when its bit 34 is clear, `st` itself if every slot is unchanged.
func xavAmirMkStf(ins []any, prevIns any, st XaiAmirSt, sw int64, l2b XaiStrIntMap, codeLbls XaiStrSet, rsp int64, nslots int64, flags int64, amask int64, r12b int64, vk int64, rslots XaiRslotsMap, soffs any, aux int64, nfx int64, fpm XaiFpMap, ubnds XaiIntIntMap, um int64, cd int64) XaiAmirSt {
	opF := alHead(ins)
	cd_2 := func() any {
		if (opF == 263) {
			return (cd | 144115188075855872)
		} else if (((opF >= 10) && (opF <= 13)) ||
			((opF >= 22) && (opF <= 33)) ||
			(opF == 9) ||
			(opF == 59) ||
			(opF == 61) ||
			(opF == 69) ||
			(opF == 91) ||
			(opF == 163) ||
			(opF == 266)) {
			return (cd & (144115188075855872 ^ -1))
		} else {
			return cd
		}
	}()
	m := func() any { if alTruthy(xavFpmBareP(fpm)) { return 0 }; return (alMapGetOr(fpm, 36, 0) | alMapGetOr(fpm, 37, 0)) }()
	if ((m == 0) && ((sw & 12884901888) == 0)) {
		if (((sw & 17179869184) == 0) &&
			(aux == alAt(st, 8)) &&
			(vk == alAt(st, 5)) &&
			(rsp == alAt(st, 0)) &&
			(flags == alAt(st, 2)) &&
			alEq(fpm, alAt(st, 10)) &&
			alEq(rslots, alAt(st, 6)) &&
			(cd_2 == alAt(st, 13)) &&
			(amask == alAt(st, 3)) &&
			(r12b == alAt(st, 4)) &&
			(nfx == alAt(st, 9)) &&
			(nslots == alAt(st, 1)) &&
			alEq(soffs, alAt(st, 7)) &&
			alEq(ubnds, alAt(st, 11)) &&
			(um == alAt(st, 12))) {
			return st
		} else {
			return []any{
				rsp,
				nslots,
				flags,
				amask,
				r12b,
				vk,
				rslots,
				soffs,
				aux,
				nfx,
				fpm,
				ubnds,
				um,
				cd_2,
				alAt(st, 14),
				alAt(st, 15),
				alAt(st, 16),
				alAt(st, 17),
			}
		}
	} else {
		keep := ((m ^ 65535) & 65535)
		vk1 := func() any { if (m == 0) { return vk }; return xavVkClobberMaskLoop(vk, m, 0) }()
		aux1 := func() any { if (m == 0) { return aux }; return xavAmirPackAux((aux & keep), (alShr(aux, 16) & keep), (alShr(aux, 32) & keep)) }()
		nfx1 := func() any { if (m == 0) { return nfx }; return xavNfxClrMask(nfx, m) }()
		cd1 := func() any { if (m == 0) { return cd_2 }; return xavCdClrPtr60(cd_2, m) }()
		ub1, um1 := func() any { if ((sw & 4294967296) == 0) { return alValues(ubnds, um) }; return xavUbndStepInst(ins, ubnds, um) }()
		a, b, cm, ce := func() any { if ((sw & 8589934592) == 0) { return alValues(alAt(st, 14), alAt(st, 15), alAt(st, 16), alAt(st, 17)) }; return xavAmirCfiWords(ins, prevIns, st, sw, (alShr(aux1, 16) & 65535), vk1, l2b, codeLbls) }()
		if (((sw & 17179869184) == 0) &&
			(aux1 == alAt(st, 8)) &&
			(vk1 == alAt(st, 5)) &&
			(a == alAt(st, 14)) &&
			(b == alAt(st, 15)) &&
			(rsp == alAt(st, 0)) &&
			(flags == alAt(st, 2)) &&
			alEq(fpm, alAt(st, 10)) &&
			alEq(rslots, alAt(st, 6)) &&
			alEq(cm, alAt(st, 16)) &&
			(cd1 == alAt(st, 13)) &&
			(amask == alAt(st, 3)) &&
			(r12b == alAt(st, 4)) &&
			(nfx1 == alAt(st, 9)) &&
			(nslots == alAt(st, 1)) &&
			alEq(soffs, alAt(st, 7)) &&
			alEq(ub1, alAt(st, 11)) &&
			(um1 == alAt(st, 12)) &&
			(ce == alAt(st, 17))) {
			return st
		} else {
			return []any{
				rsp,
				nslots,
				flags,
				amask,
				r12b,
				vk1,
				rslots,
				soffs,
				aux1,
				nfx1,
				fpm,
				ub1,
				um1,
				cd1,
				a,
				b,
				cm,
				ce,
			}
		}
	}
}

// xav-amir-mk-stf over the stage fields of a state `nst` (a stage that kept `st` or built `nst` with xav-amir-mk-st),
// reusing `st` when nothing changed.
func xavAmirStFin(ins []any, prevIns any, st XaiAmirSt, sw int64, l2b XaiStrIntMap, codeLbls XaiStrSet, nst XaiAmirSt) XaiAmirSt {
	return xavAmirMkStf(
		ins,
		prevIns,
		st,
		(sw & -17179869185),
		l2b,
		codeLbls,
		alAt(nst, 0),
		alAt(nst, 1),
		alAt(nst, 2),
		alAt(nst, 3),
		alAt(nst, 4),
		alAt(nst, 5),
		alAt(nst, 6),
		alAt(nst, 7),
		alAt(nst, 8),
		alAt(nst, 9),
		alAt(nst, 10),
		alAt(nst, 11),
		alAt(nst, 12),
		alAt(nst, 13),
	)
}

// Compute updated `fpm` across one instruction, bypassing all 5 provenance/label helpers in O(1) when `fpm` is empty
// but for key 40 and `ins` cannot introduce a frame, TC, code-label, or no-heap-regs entry.
// local
func xavAmirStepFpmFast(ins []any, prevIns any, rsp int64, framed bool, fpm XaiFpMap, l2b XaiStrIntMap, rmask int64, wmask int64, codeLbls XaiStrSet, nhrCs3 int64) XaiFpMap {
	op := alHead(ins)
	if (alTruthy(xavFpmBareP(fpm)) &&
		(nhrCs3 == 0) &&
		(!((op == 15) ||
			(op == 16) ||
			(op == 53) ||
			(op == 70) ||
			(op == 76) ||
			(op == 148) ||
			((op == 1) &&
				alTruthy(func() any {
					s := xavI2(ins)
					return ((s == 4) || (s == 5))
				}())) ||
			((op == 14) &&
				alTruthy(func() any {
					b := xavI2(ins)
					return ((b == 4) || (b == 5))
				}())) ||
			((!(wmask == 0)) && (!((rmask & 48) == 0)))))) {
		return fpm
	} else {
		fpm0 := xavAmirLlblStep(
			ins,
			prevIns,
			fpm,
			xavAmirCstackStep(
				ins,
				fpm,
				xavAmirCslotFillStep(
					ins,
					prevIns,
					rsp,
					fpm,
					xavStepFpm(ins, rsp, framed, xavAmirPairFpm(ins, prevIns, fpm), rmask, wmask),
				),
			),
			l2b,
			rmask,
			wmask,
			codeLbls,
		)
		if (!(nhrCs3 == 0)) {
			return alNarrow[XaiFpMap](alPut(fpm0, 39, nhrCs3))
		} else if ((alLen(fpm0) > 0) && alHas(fpm0, 39)) {
			return alNarrow[XaiFpMap](alDel(fpm0, 39))
		} else {
			return fpm0
		}
	}
}

// True when a register of an XMM SIB load (196 / 197 / 210; base `b`, index `i`) carries a frame, thread-context or local
// code label mark: the load, at an offset no pass can bound, could move a protected word into an XMM register, which
// no mark follows (op 95's XMM escape checks, for an unknown offset).
func xavAmirXidxTaintP(fpm XaiFpMap, rsp int64, framed bool, b int64, i int64) bool {
	return ((!(xavFpBaseEa(b, rsp, framed, fpm) == nil)) ||
		(!(xavFpBaseEa(i, rsp, framed, fpm) == nil)) ||
		(!(xavFpmTcProv(fpm, b) == nil)) ||
		(!(xavFpmTcProv(fpm, i) == nil)) ||
		alTruthy(xavAmirLlblRegP(fpm, b)) ||
		alTruthy(xavAmirLlblRegP(fpm, i)))
}

// Return incoming Tier-2 stack-argument byte count for `fn-name` from `rt-tbls` slot 15 (0 when absent).
// local
func xavAmirFnT2InB(rtTbls any, fnName string) int64 {
	if (vecp(rtTbls) && (alLen(rtTbls) >= 22)) {
		return alAt(rtTbls, 20)
	} else {
		m := xavRtTbl(rtTbls, 15, nil)
		if ((!(m == nil)) && alHas(m, fnName)) {
			return alNarrow[int64](alGet(m, fnName))
		} else {
			return 0
		}
	}
}

// True when load `ins` (GPR, XMM or SIB; `mkind`, `base`, `disp`, `width` from xav-amir-mem-info) may read a saved
// frame link, a stack address that no frame map follows: the own saved rbp `[entry-8, entry)` while rbp is saved, any
// word of the caller's frame above the return address outside the verified `[8, 8 + t2-in-b)` Tier-2 incoming
// stack-argument window (it holds the caller's saved rbp, and a runtime caller's frame may hold any stack address), or
// either through a frame address of unknown offset or a SIB frame base or index.
// local
func xavAmirLinkLoadP(ins []any, mkind int64, base int64, disp int64, width int64, rsp int64, framed bool, rbpSaved bool, fpm XaiFpMap, t2InB int64) bool {
	if (mkind == 6) {
		return ((!(xavFpBaseEa(base, rsp, framed, fpm) == nil)) ||
			(!(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) == nil)))
	} else if (!((mkind == 1) || (mkind == 2))) {
		return nil
	} else {
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if (be == nil) {
			return nil
		} else if (!numberp(be)) {
			return true
		} else {
			lo := alWrap((be + disp))
			hi := alWrap((lo + width))
			return (((hi > 8) && ((lo < 8) || (hi > alWrap((8 + t2InB))))) ||
				(alTruthy(rbpSaved) && (lo < 0) && (hi > -8)))
		}
	}
}

// Frame map after `ins` (`f`, from xav-amir-step-fpm-inline) with the frame-link taint: a GPR load or GPR SIB load that
// may read a saved frame link (xav-amir-link-load-p) makes its destination a frame address of unknown offset, so the
// loaded word can be neither written through, stored, pushed, passed, returned nor moved into an XMM register.
// local
func xavAmirLinkTaintFpm(f XaiFpMap, ins []any, op int64, mkind int64, base int64, disp int64, width int64, rsp int64, framed bool, rbpSaved bool, fpm XaiFpMap, t2InB int64) XaiFpMap {
	if (((mkind == 1) || ((mkind == 6) && (!((op == 196) || (op == 197) || (op == 210))))) &&
		(!(xavI1(ins) == 4)) &&
		(!(xavI1(ins) == 5)) &&
		alTruthy(xavAmirLinkLoadP(ins, mkind, base, disp, width, rsp, framed, rbpSaved, fpm, t2InB))) {
		return alNarrow[XaiFpMap](alPut(f, xavI1(ins), alSym("raw")))
	} else {
		return f
	}
}

// Step one AIR MIR instruction, enforcing CFG, stack balance and R1-R4 invariants: (values ok post-state err), the
// post-state complete (local code label demotion, and the unsigned bounds and closure CFI words when `need` bits 0
// and 1 ask for them, all folded into one allocation by xav-amir-mk-stf).
func xavAmirStepInst(ins []any, prevIns any, prevVk int64, prevAux int64, prevNfx int64, st XaiAmirSt, fnName string, idx int64, metaNgc any, isJtblLast bool, l2b XaiStrIntMap, rtTbls any, codeLbls XaiStrSet, need int64) (any, any, any) {
	if ((!((alAt(st, 13) & 144115188075855872) == 0)) &&
		alTruthy(func() any {
			op0 := alHead(ins)
			return ((op0 == 5) || (op0 == 6) || (op0 == 76) || (op0 == 140))
		}()) &&
		alTruthy(func() any {
			cc0 := xavI1(ins)
			return (!(alEqual(cc0, "b") || alEqual(cc0, "ae")))
		}())) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": condition code '", alStr(xavI1(ins)), "' reads non-CF flag after bt-rr (op 263)")
	} else {
		op := alHead(ins)
		rsp := alAt(st, 0)
		nslots := alAt(st, 1)
		flags := alAt(st, 2)
		rslots := alAt(st, 6)
		soffs := alAt(st, 7)
		fpm := alAt(st, 10)
		framed := xavFlagPm(flags, 1)
		hasPushi := xavFlagPm(flags, 2)
		rbpSaved := xavFlagPm(flags, 4)
		rmask, wmask, _, _ := xavAmirRwMasks(ins)
		mkind, base, disp, width := xavAmirMemInfo(ins)
		sw := (((rmask & 65535) | alWrap(alShl((wmask & 65535), 16))) | (alWrap(alShl((need & 3), 32)) | 17179869184))
		isWr := ((mkind == 3) || (mkind == 4) || (mkind == 5))
		isFlt := (mkind == 5)
		isSibWr := (mkind == 7)
		isBd := ((mkind >= 1) && (mkind <= 5))
		be := func() any { if (alTruthy(isBd) || alTruthy(isSibWr)) { return xavFpBaseEa(base, rsp, framed, fpm) }; return nil }()
		fb := numberp(be)
		fea := func() any { if alTruthy(fb) { return alWrap((be + disp)) }; return 0 }()
		rbpOff := alWrap((fea + 8))
		rbpEnd := alWrap((rbpOff + width))
		gcLo := alWrap((-8 * alWrap((nslots + 1))))
		nhi := func() any { if (xavHi(flags) > nslots) { return xavHi(flags) }; return nslots }()
		gcHi := alWrap((-8 * alWrap((nhi + 1))))
		isUncountedCsSave := alAnd(
			framed,
			func() any {
				return alAnd(
					hasPushi,
					func() any {
						return alAnd(
							(nslots == 0),
							func() any {
								return alAnd(
									(op == 3),
									func() any {
										return alAnd(
											(base == 5),
											func() any {
												return alAnd(
													(disp < 0),
													func() any {
														return func() any {
															sreg := xavI3(ins)
															return (((!(xavAmirCsSavedBit(sreg) == 0)) &&
																	(!(alTruthy(xavFlagPm(flags, xavAmirCsSavedBit(sreg))))) &&
																	(!(alTruthy(xavFlagPm(flags, xavAmirCsDirtyBit(sreg)))))) ||
																(((sreg == 12) || (sreg == 13)) &&
																	(disp == xavAmirNhrExpOff(fpm, sreg)) &&
																	(!(disp == 0)) &&
																	(!(alTruthy(xavAmirNhrSavedP(fpm, sreg)))) &&
																	(!(alTruthy(xavAmirNhrRegDirtyP(fpm, sreg))))))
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
		if ((op == 46) || (op == 47) || (op == 48) || (op == 49) || (op == 50)) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": data pseudo-op ", alStr(op), " reached by control flow")
		} else if ((op == 142) && alEq(xavI1(ins), 5) && alEq(xavI2(ins), -8)) {
			cok, cst, cerr := xavAmirCountStore(ins, st, fnName, idx)
			if alTruthy(cok) {
				return true, xavAmirStFin(ins, prevIns, st, sw, l2b, codeLbls, cst), nil
			} else {
				return nil, cst, cerr
			}
		} else if (alTruthy(xavFlagPm(flags, 1024)) &&
			alTruthy(framed) &&
			((mkind == 1) || (mkind == 2) || (op == 72) || (op == 73) || (op == 74)) &&
			alTruthy(fb) &&
			(metaNgc > 0) &&
			alTruthy(xavAmirUninitGcReadP(rslots, rbpOff, width, metaNgc))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": read of a GC slot never written or left unscanned across a GC call")
		} else if (alTruthy(xavFlagPm(flags, 1024)) &&
			alTruthy(framed) &&
			(op == 19) &&
			(metaNgc > 0) &&
			alTruthy(xavAmirUninitGcReadP(rslots, alWrap((rsp + 8)), 8, metaNgc))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": read of a GC slot never written or left unscanned across a GC call")
		} else if (alTruthy(xavFlagPm(flags, 1024)) &&
			alTruthy(framed) &&
			(metaNgc > 0) &&
			(!(xavAmirUncountedGcAddrOff(ins, rsp, framed, fpm, metaNgc, gcLo) == nil))) {
			loff := xavAmirUncountedGcAddrOff(ins, rsp, framed, fpm, metaNgc, gcLo)
			return nil, st, alCat(fnName, "@", alStr(idx), ": address of GC slot [rbp", alStr(loff), "] escapes outside the counted window (nslots=", alStr(nslots), ")")
		} else if ((mkind == 2) && (alLen(fpm) > 0) && alTruthy(xavFpmTcStackLoadP(fpm, base, disp, width))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": frame-derived address escapes into an XMM register")
		} else if ((mkind == 2) && (alLen(fpm) > 0) && alTruthy(xavFpmTcPtrLoadP(fpm, base, disp, width))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": thread-context address escapes into an XMM register")
		} else if ((mkind == 2) &&
			(alLen(fpm) > 0) &&
			(alTruthy(xavAmirLlblRegP(fpm, base)) ||
				alTruthy(xavTcHandlerLoadP(xavFpmTcProv(fpm, base), disp, width)))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": local code label escapes into an XMM register")
		} else if (((op == 196) || (op == 197) || (op == 210)) &&
			alTruthy(xavAmirXidxTaintP(fpm, rsp, framed, xavI2(ins), xavI3(ins)))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": frame, thread-context or code-label word escapes into an XMM register")
		} else if (alTruthy(isSibWr) && (!(be == nil))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": forbidden SIB store via ", xavRegName(base))
		} else if (alTruthy(isSibWr) && (!(xavFpBaseEa(xavI2(ins), rsp, framed, fpm) == nil))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": forbidden SIB store with frame-derived index")
		} else if (alTruthy(isBd) && (!alTruthy(framed)) && alTruthy(fb) && (fea < rsp)) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": unframed access [", xavRegName(base), "+", alStr(disp), "] below rsp")
		} else if (alTruthy(isBd) &&
			(!alTruthy(framed)) &&
			alTruthy(isWr) &&
			alTruthy(fb) &&
			alTruthy(func() any { if alTruthy(rbpSaved) { return (alWrap((fea + width)) > -8) }; return (alWrap((fea + width)) > 0) }())) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": unframed write overlaps saved rbp/caller frame")
		} else if (alTruthy(isBd) && (!alTruthy(framed)) && alTruthy(isWr) && (base == 5)) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": unframed write through caller [rbp+", alStr(disp), "]")
		} else if (alTruthy(isBd) &&
			(!alTruthy(framed)) &&
			alTruthy(isWr) &&
			alTruthy(fb) &&
			(!(soffs == nil)) &&
			alTruthy(xavAmirSoffsOverlapP(soffs, fea, alWrap((fea + width))))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 write overwrites saved callee-saved register slot")
		} else if (alTruthy(isBd) &&
			(!alTruthy(framed)) &&
			((mkind == 1) || (mkind == 2)) &&
			alTruthy(fb) &&
			(!(soffs == nil)) &&
			alTruthy(xavAmirSoffsR1213OverlapP(soffs, fea, alWrap((fea + width))))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: unframed read of saved heap-register slot")
		} else if (((mkind == 1) || (mkind == 2) || (mkind == 6)) &&
			(!(alEqual(xavAmirNhrStackReadErr(
				ins,
				mkind,
				base,
				disp,
				width,
				be,
				rsp,
				framed,
				rbpSaved,
				soffs,
				fpm,
				rtTbls,
				fnName,
			), "")))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": ", xavAmirNhrStackReadErr(
				ins,
				mkind,
				base,
				disp,
				width,
				be,
				rsp,
				framed,
				rbpSaved,
				soffs,
				fpm,
				rtTbls,
				fnName,
			))
		} else if (alTruthy(isWr) && alEq(be, alSym("raw"))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": store through frame-derived address of unknown offset")
		} else if (alTruthy(isBd) && alTruthy(framed) && alTruthy(fb) && (fea < rsp)) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": frame access below current rsp")
		} else if (alTruthy(isBd) && alTruthy(framed) && alTruthy(isWr) && alTruthy(fb) && (rbpEnd > -8)) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 write overlaps protected frame header/retaddr [rbp-8..+inf)")
		} else if (alTruthy(isBd) &&
			alTruthy(framed) &&
			alTruthy(isWr) &&
			alTruthy(fb) &&
			(!alTruthy(isUncountedCsSave)) &&
			alTruthy(xavAmirSoffsOverlapP(soffs, rbpOff, rbpEnd))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 write overwrites saved callee-saved register slot")
		} else if (alTruthy(isBd) &&
			alTruthy(framed) &&
			alTruthy(hasPushi) &&
			alTruthy(isFlt) &&
			alTruthy(fb) &&
			(nhi > 0) &&
			(rbpOff < -8) &&
			(rbpEnd > gcHi)) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": R2 violation: unboxed float/SIMD write overlaps GC-root slots")
		} else if ((mkind == 2) &&
			alTruthy(xavAmirLinkLoadP(
				ins,
				mkind,
				base,
				disp,
				width,
				rsp,
				framed,
				rbpSaved,
				fpm,
				xavAmirFnT2InB(rtTbls, fnName),
			))) {
			return nil, st, alCat(fnName, "@", alStr(idx), ": saved frame link escapes into an XMM register")
		} else {
			return xavAmirStepRegs(
				ins,
				prevIns,
				prevVk,
				prevAux,
				prevNfx,
				st,
				fnName,
				idx,
				metaNgc,
				isJtblLast,
				l2b,
				rtTbls,
				codeLbls,
				rmask,
				wmask,
				(mkind | (alWrap(alShl(base, 4)) | (alWrap(alShl(width, 10)) | func() any { if alTruthy(isUncountedCsSave) { return 65536 }; return 0 }()))),
				disp,
				be,
				sw,
			)
		}
	}
}

// Lazy escape/TC/label/root-word check stage returning `""` on pass or the exact diagnostic suffix.
// local
func xavAmirStepRegsErr(ins []any, prevIns any, st XaiAmirSt, l2b XaiStrIntMap, mkind int64, base int64, disp int64, width int64, be any, rawMvP bool) string {
	op := alHead(ins)
	rsp := alAt(st, 0)
	framed := xavFlagPm(alAt(st, 2), 1)
	vk := alAt(st, 5)
	fpm := alAt(st, 10)
	fpmNe := (!alTruthy(xavFpmBareP(fpm)))
	isBd := ((mkind >= 1) && (mkind <= 5))
	isWr := ((mkind == 3) || (mkind == 4) || (mkind == 5))
	isSibWr := (mkind == 7)
	escErr := xavAmirEscapeErr(ins, rsp, framed, fpm)
	if (!(alEqual(escErr, ""))) {
		return escErr
	} else if (alTruthy(fpmNe) && (!(alEqual(xavAmirTcEscapeErr(ins, fpm), "")))) {
		return xavAmirTcEscapeErr(ins, fpm)
	} else if (alTruthy(fpmNe) &&
		alTruthy(isBd) &&
		alTruthy(isWr) &&
		(!(alEqual(xavAmirTcWriteErr(ins, base, disp, width, fpm, xavAmirHlblP(ins, prevIns, l2b)), "")))) {
		return xavAmirTcWriteErr(ins, base, disp, width, fpm, xavAmirHlblP(ins, prevIns, l2b))
	} else if (alTruthy(rawMvP) &&
		alTruthy(fpmNe) &&
		alTruthy(isBd) &&
		alTruthy(isWr) &&
		alTruthy(func() any {
			tcbp := xavFpmTcProv(fpm, base)
			return (pairp(tcbp) &&
				alEq(alHead(tcbp), alSym("tcb")) &&
				numberp(alTail(tcbp)) &&
				numberp(disp) &&
				(disp >= -1000000000) &&
				(disp <= 1000000000) &&
				(alWrap((alTail(tcbp) + disp)) < 264) &&
				(alWrap((alWrap((alTail(tcbp) + disp)) + width)) > 216))
		}())) {
		return "raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
	} else if (alTruthy(fpmNe) &&
		alTruthy(isSibWr) &&
		((!(xavFpmTcProv(fpm, base) == nil)) || (!(xavFpmTcProv(fpm, xavI2(ins)) == nil)))) {
		return "forbidden SIB store into the thread context"
	} else if (!(alEqual(xavAmirImplicitMemErr(ins, fpm), ""))) {
		return xavAmirImplicitMemErr(ins, fpm)
	} else if ((alTruthy(fpmNe) && alTruthy(isWr) && alTruthy(xavAmirLlblRegP(fpm, base))) ||
		(alTruthy(fpmNe) &&
			alTruthy(isSibWr) &&
			(alTruthy(xavAmirLlblRegP(fpm, base)) || alTruthy(xavAmirLlblRegP(fpm, xavI2(ins))))) ||
		((op == 17) && alTruthy(xavAmirCodeRefP(xavI1(ins), l2b)))) {
		return "store through a local code label or jump-table address"
	} else if (alTruthy(fpmNe) &&
		((alTruthy(isWr) && alTruthy(xavAmirElblRegP(fpm, base))) ||
			(alTruthy(isSibWr) &&
				(alTruthy(xavAmirElblRegP(fpm, base)) || alTruthy(xavAmirElblRegP(fpm, xavI2(ins))))))) {
		return "store through a rip-relative label address"
	} else if (alTruthy(fpmNe) &&
		((((mkind == 1) || (mkind == 2)) && alTruthy(xavAmirElblRegP(fpm, base))) ||
			((mkind == 6) &&
				(alTruthy(xavAmirElblRegP(fpm, base)) || alTruthy(xavAmirElblRegP(fpm, xavI3(ins))))))) {
		return "load through a rip-relative label address"
	} else if (alTruthy(fpmNe) && (!(alEqual(xavAmirLlblEscapeErr(ins, prevIns, fpm, l2b), "")))) {
		return xavAmirLlblEscapeErr(ins, prevIns, fpm, l2b)
	} else if (alTruthy(fpmNe) &&
		alTruthy(func() any {
			tcbp := func() any { if (alTruthy(isBd) && alTruthy(isWr)) { return xavFpmTcProv(fpm, base) }; return nil }()
			return (!(alEqual(xavAmirElblEscapeErr(ins, be, tcbp, fpm), "")))
		}())) {
		return xavAmirElblEscapeErr(
			ins,
			be,
			func() any { if (alTruthy(isBd) && alTruthy(isWr)) { return xavFpmTcProv(fpm, base) }; return nil }(),
			fpm,
		)
	} else if ((op == 71) || (op == 150)) {
		return xavAmirRootWordStoreErr(ins, xavI1(ins), 8, vk)
	} else if (alTruthy(fpmNe) &&
		alTruthy(isBd) &&
		alTruthy(isWr) &&
		alTruthy(func() any {
			tcbp := xavFpmTcProv(fpm, base)
			return (pairp(tcbp) &&
				alEq(alHead(tcbp), alSym("tcb")) &&
				numberp(alTail(tcbp)) &&
				numberp(disp) &&
				(disp >= -1000000000) &&
				(disp <= 1000000000))
		}())) {
		return xavAmirRootWordStoreErr(ins, alWrap((alTail(xavFpmTcProv(fpm, base)) + disp)), width, vk)
	} else {
		return ""
	}
}

// Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
// in its own save instruction (framed `[rbp-k]` store or compact `push`) or after it has been both saved and
// written (`dirty == 1`), blocking dead-block push/pop and unsaved/pre-init `r12`/`r13` observation.
// local
func xavAmirNhrReadOkP(ins []any, prevIns any, op int64, r int64, framed bool, rbpSaved bool, metaNgc int64, flags int64, fpm XaiFpMap, soffs any, isUncountedCsSave bool) bool {
	return ((alTruthy(isUncountedCsSave) && (xavI3(ins) == r)) ||
		((op == 18) &&
			(xavI1(ins) == r) &&
			alTruthy(xavAmirCompactPushCsP(r, framed, rbpSaved, metaNgc, flags, fpm, soffs, true))) ||
		((op == 140) && (xavI2(ins) == r) && alTruthy(xavAmirNhrSavedP(fpm, r))) ||
		(alTruthy(xavAmirSetccZextP(ins, prevIns)) &&
			(xavI1(ins) == r) &&
			alTruthy(xavAmirNhrSavedP(fpm, r))) ||
		(((op == 78) || (op == 139)) &&
			(xavI1(ins) == r) &&
			(!(xavI2(ins) == r)) &&
			alTruthy(xavAmirNhrSavedP(fpm, r))) ||
		(alTruthy(xavAmirBsxCmoveP(ins, prevIns)) &&
			(xavI2(ins) == r) &&
			alTruthy(xavAmirNhrSavedP(fpm, r))) ||
		(alTruthy(xavAmirNhrSavedP(fpm, r)) &&
			alTruthy(xavAmirNhrRegDirtyP(fpm, r)) &&
			(!(alTruthy(xavAmirNhrRegPartialP(fpm, r))))))
}

// Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
// in its own save instruction, a saved `setcc` (`op 140`, writes bits 0..7 from flags) or its immediately following
// same-block `movzx-rb` (`op 141`), or after it has been both saved and fully 64-bit written on EVERY path since the
// save or the last reload from its slot (`dirty == 1, partial == 0`; the caller-bits flag unions at joins).
// local
func xavAmirNhrReadErr(ins []any, prevIns any, st XaiAmirSt, fnName string, idx int64, metaNgc any, rtTbls any, rmask int64, isUncountedCsSave bool) string {
	if (((rmask & 12288) == 0) || (!(alTruthy(xavRtInNhrP(rtTbls, fnName))))) {
		return ""
	} else {
		op := alHead(ins)
		flags := alAt(st, 2)
		framed := xavFlagPm(flags, 1)
		rbpSaved := xavFlagPm(flags, 4)
		fpm := alAt(st, 10)
		soffs := alAt(st, 7)
		bad12 := ((!((rmask & 4096) == 0)) &&
			(!alTruthy(xavAmirNhrReadOkP(
				ins,
				prevIns,
				op,
				12,
				framed,
				rbpSaved,
				metaNgc,
				flags,
				fpm,
				soffs,
				isUncountedCsSave,
			))))
		bad13 := ((!((rmask & 8192) == 0)) &&
			(!alTruthy(xavAmirNhrReadOkP(
				ins,
				prevIns,
				op,
				13,
				framed,
				rbpSaved,
				metaNgc,
				flags,
				fpm,
				soffs,
				isUncountedCsSave,
			))))
		if alTruthy(bad12) {
			return alCat(fnName, "@", alStr(idx), ": R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function")
		} else if alTruthy(bad13) {
			return alCat(fnName, "@", alStr(idx), ": R4 violation: read of unsaved/uninitialized heap reg r13 in no-heap-regs function")
		} else {
			return ""
		}
	}
}

// R4 stack-read guard of a no-heap-regs (mir-nhr) function: its live r12/r13 save slots hold the caller's heap
// registers and the frame above its return address may hold a borrowing caller's slots, so a load of any width (GPR
// or XMM) that may read either is refused: at a known frame offset (through rbp, rsp or a frame copy) that touches
// the caller's frame outside the verified Tier-2 incoming stack-argument window `[8, 8 + t2-in-b)` (the arguments
// the caller stored, xav-amir-fn-t2-in-b), its saved rbp (the caller's frame address, which no frame map follows) or
// a live slot, through a frame address of unknown offset, or at a SIB address with a frame base or index. Only the
// exact restore `(2 12|13 5 <own slot>)` may load a slot (it sets the caller-bits flag, xav-amir-nhr-step-cs). "" or
// why.
// local
func xavAmirNhrStackReadErr(ins []any, mkind int64, base int64, disp int64, width int64, be any, rsp int64, framed bool, rbpSaved bool, soffs any, fpm XaiFpMap, rtTbls any, fnName string) string {
	sib := (mkind == 6)
	if (alTruthy(func() any {
			if alTruthy(sib) {
				return ((xavFpBaseEa(base, rsp, framed, fpm) == nil) &&
					(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) == nil))
			} else {
				return (be == nil)
			}
		}()) ||
		(!(alTruthy(xavRtInNhrP(rtTbls, fnName))))) {
		return ""
	} else if alTruthy(sib) {
		return "R4 violation: SIB load through a frame register in no-heap-regs function"
	} else if (!numberp(be)) {
		return "R4 violation: load through a frame address of unknown offset in no-heap-regs function"
	} else {
		fea := alWrap((be + disp))
		lo := func() any { if alTruthy(framed) { return alWrap((fea + 8)) }; return fea }()
		if ((alWrap((fea + width)) > 8) &&
			((fea < 8) || (alWrap((fea + width)) > alWrap((8 + xavAmirFnT2InB(rtTbls, fnName)))))) {
			return "R4 violation: no-heap-regs function reads its caller's frame"
		} else if (alTruthy(xavAmirSoffsR1213OverlapP(soffs, lo, alWrap((lo + width)))) &&
			(!((alHead(ins) == 2) &&
				(base == 5) &&
				alTruthy(func() any {
					d := xavI1(ins)
					return (((d == 12) && (disp == alAt(soffs, 1))) || ((d == 13) && (disp == alAt(soffs, 2))))
				}()))) &&
			(!(alTruthy(xavAmirNhrLaneLoadP(ins, soffs, lo))))) {
			return "R4 violation: read of saved heap-register slot in no-heap-regs function"
		} else if (alTruthy(rbpSaved) && (fea < 0) && (alWrap((fea + width)) > -8)) {
			return "R4 violation: no-heap-regs function reads its saved rbp"
		} else {
			return ""
		}
	}
}

// True when GPR qword load `ins` at slot-relative `lo` reaches a live r12/r13 save slot (`soffs`) only past its first
// byte, the shape of the x64 v.extract-mem lane over-read: xav-amir-stack-read-err then admits it only when the next
// `shl` discards every slot byte (xav-amir-nhr-slot-lane-err).
// local
func xavAmirNhrLaneLoadP(ins []any, soffs any, lo int64) bool {
	return ((alHead(ins) == 2) && (!(alTruthy(xavAmirSoffsR1213OverlapP(soffs, lo, alWrap((lo + 1)))))))
}

// "" or why GPR qword load `ins` (entry-relative `a`, index `idx` of `imap`) of no-heap-regs function `fn-name` may
// keep a byte of a live r12/r13 save slot (state `st`, xav-amir-nhr-lane-load-p): the slot bytes must all be shifted
// out at once by the lane idiom of xav-amir-us-shift-out-p, as the unwritten bytes of the same over-read are.
// local
func xavAmirNhrSlotLaneErr(ins []any, st XaiAmirSt, a int64, imap XaiInstVec, idx int64, rtTbls any, fnName string) string {
	soffs := alAt(st, 7)
	k := func() any { if alTruthy(xavFlagPm(alAt(st, 2), 1)) { return 8 }; return 0 }()
	inNhr := xavRtInNhrP(rtTbls, fnName)
	if ((soffs == nil) ||
		(!alTruthy(inNhr)) ||
		(!(alTruthy(xavAmirNhrLaneLoadP(ins, soffs, alWrap((a + k)))))) ||
		(!(alTruthy(xavAmirSoffsR1213OverlapP(soffs, alWrap((a + k)), alWrap((a + alWrap((k + 8))))))))) {
		return ""
	} else {
		o12 := alAt(soffs, 1)
		o13 := alAt(soffs, 2)
		r12 := func() any { if (o12 == 0) { return nil }; return alCons(alWrap((o12 - k)), alWrap((alWrap((o12 - k)) + 8))) }()
		r13 := func() any { if (o13 == 0) { return nil }; return alCons(alWrap((o13 - k)), alWrap((alWrap((o13 - k)) + 8))) }()
		u := func() any {
			if (r12 == nil) {
				return []any{r13}
			} else if (r13 == nil) {
				return []any{r12}
			} else if (alHead(r12) < alHead(r13)) {
				return []any{r12, r13}
			} else {
				return []any{r13, r12}
			}
		}()
		if alTruthy(xavAmirUsShiftOutP(u, a, xavI1(ins), imap, idx)) {
			return ""
		} else {
			return "R4 violation: read of saved heap-register slot in no-heap-regs function"
		}
	}
}

// R4 stack read guard of every function, run on `ins` (state `st` before it) once all its other checks passed
// (xav-amir-exec-blk): "" or why it may load a stack byte that holds no value this frame stored there, such as a
// caller's r12, r13 or rbp left in a popped save slot, a torn-down frame or a dead callee's frame. Refused: a GPR SIB
// load through a frame register and a load through a frame address of unknown offset (either may reach below rsp), a
// load reaching the caller's frame above the return address outside the function's verified Tier-2 incoming
// stack-argument window `[8, 8 + t2-in-b)` (xav-amir-fn-t2-in-b of `rt-tbls`, which the caller's outgoing stores fill),
// and a GPR or XMM load, `pop` or lock xadd / xchg / cmpxchg of a byte that `sub rsp` allocated and this frame has not
// written since (fpm key 40). The one exemption is the lane idiom of xav-amir-us-shift-out-p, whose unwritten bytes
// never reach anything but bits shifted out at once.
// local
func xavAmirStackReadErr(ins []any, op int64, st XaiAmirSt, imap XaiInstVec, idx int64, rtTbls any, fnName string) string {
	mkind, base, disp, width := xavAmirMemInfo(ins)
	rsp := alAt(st, 0)
	framed := xavFlagPm(alAt(st, 2), 1)
	fpm := alAt(st, 10)
	be := func() any { if ((mkind == 1) || (mkind == 2) || (op == 72) || (op == 73) || (op == 74)) { return xavFpBaseEa(base, rsp, framed, fpm) }; return nil }()
	a := func() any {
		if (op == 19) {
			return rsp
		} else if numberp(be) {
			return alWrap((be + disp))
		} else {
			return nil
		}
	}()
	w := func() any { if (op == 19) { return 8 }; return width }()
	u := func() any { if (a == nil) { return nil }; return xavFpmUs(fpm) }()
	if ((mkind == 6) &&
		((!(xavFpBaseEa(base, rsp, framed, fpm) == nil)) ||
			(!(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) == nil)))) {
		return "R4 violation: SIB load through a frame register"
	} else if alEq(be, alSym("raw")) {
		return "R4 violation: load through a frame address of unknown offset"
	} else if (a == nil) {
		return ""
	} else if (!(alEqual(xavAmirNhrSlotLaneErr(ins, st, a, imap, idx, rtTbls, fnName), ""))) {
		return xavAmirNhrSlotLaneErr(ins, st, a, imap, idx, rtTbls, fnName)
	} else if ((alWrap((a + w)) > 8) &&
		((a < 8) || (alWrap((a + w)) > alWrap((8 + xavAmirFnT2InB(rtTbls, fnName)))))) {
		return "R4 violation: load from the caller's frame above the return address"
	} else if (alWrap((a + w)) > 8) {
		return ""
	} else if ((u == nil) || (!(alTruthy(xavUsHitP(u, a, alWrap((a + w))))))) {
		return ""
	} else if ((op == 2) && alTruthy(xavAmirUsShiftOutP(u, a, xavI1(ins), imap, idx))) {
		return ""
	} else {
		return "R4 violation: read of stack bytes this frame has not written since allocating them"
	}
}

// True when the qword load into GPR `d` at entry_rsp-relative `a` finds unwritten bytes (set `u`) only in the bits the
// next instruction, `shl d, s`, shifts out, and xav-amir-flags-dead-p holds after it: the x64 v.extract-mem
// integer-lane idiom, whose 8-byte load of a high lane runs past the staged 16-byte vector.
// local
func xavAmirUsShiftOutP(u any, a int64, d int64, imap XaiInstVec, idx int64) bool {
	return ((alWrap((idx + 1)) < alLen(imap)) &&
		alTruthy(func() any {
			i1 := alAt(imap, alWrap((idx + 1)))
			return alAnd(
				(alHead(i1) == 34),
				func() any {
					return alAnd(
						alEqual(xavI1(i1), d),
						func() any {
							return alAnd(
								fixnump(xavI2(i1)),
								func() any {
									return alAnd(
										(xavI2(i1) <= 63),
										func() any {
											return alAnd(
												(xavI2(i1) >= alWrap((64 - alWrap((8 * xavUsFirstHit(u, a, alWrap((a + 8)))))))),
												func() any {
													return xavAmirFlagsDeadP(imap, alWrap((idx + 2)), 16)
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

// True when an instruction from index `i` on (at most `n` of them) rewrites every flag (cmp, test, add, sub, and, or or
// xor) before one reads a flag (jcc, adc, sbb, cmov, setcc) or control may leave the straight-line run (a label, jump,
// call, ret or syscall), so neither the CF a shift took from an unwritten byte nor the OF and AF a multi-bit shift
// leaves undefined reaches any observer.
// local
func xavAmirFlagsDeadP(imap XaiInstVec, i int64, n int64) bool {
	if ((i >= alLen(imap)) || (n <= 0)) {
		return nil
	} else {
		op := alHead(alAt(imap, i))
		if (((op >= 10) && (op <= 13)) || ((op >= 22) && (op <= 28)) || ((op >= 31) && (op <= 33))) {
			return true
		} else if ((op == 0) ||
			((op >= 5) && (op <= 9)) ||
			(op == 21) ||
			(op == 29) ||
			(op == 30) ||
			(op == 53) ||
			(op == 59) ||
			(op == 60) ||
			(op == 76) ||
			(op == 140)) {
			return nil
		} else {
			return xavAmirFlagsDeadP(imap, alWrap((i + 1)), alWrap((n - 1)))
		}
	}
}

// fpm key 40 of any function after `ins` (xav-fpm-us; `fpm` and `rsp` before it, `fpm1` its other keys): `sub rsp`
// adds the bytes it allocates, a push or a store at a known frame offset (any width, partial and vector stores
// included) removes the bytes it writes, and `pop`, `add rsp` and `mov rsp, rbp` drop the bytes they free, so a byte is
// readable only once this frame has written it since it was last allocated (xav-amir-stack-read-err).
// local
func xavAmirUsStep(ins []any, op int64, mkind int64, base int64, disp int64, width int64, rsp int64, framed bool, fpm XaiFpMap, fpm1 XaiFpMap) XaiFpMap {
	u0 := xavFpmUs(fpm)
	if ((u0 == nil) && (!(op == 12))) {
		return fpm1
	} else {
		k := func() any {
			if (((op == 11) || (op == 12)) &&
				(xavI1(ins) == 4) &&
				alTruthy(fixnump(xavI2(ins))) &&
				(xavI2(ins) > 0)) {
				return xavI2(ins)
			} else {
				return 0
			}
		}()
		u1 := func() any {
			if ((op == 12) && (k > 0)) {
				return xavUsAdd(u0, alWrap((rsp - k)), rsp, nil)
			} else if (u0 == nil) {
				return nil
			} else if ((op == 18) || (op == 20)) {
				return xavUsCut(u0, alWrap((rsp - 8)), rsp)
			} else if (op == 19) {
				return xavUsDropBelow(u0, alWrap((rsp + 8)))
			} else if ((op == 11) && (k > 0)) {
				return xavUsDropBelow(u0, alWrap((rsp + k)))
			} else if ((op == 1) && (xavI1(ins) == 4) && (xavI2(ins) == 5)) {
				return xavUsDropBelow(u0, -8)
			} else if ((mkind == 3) || (mkind == 4) || (mkind == 5)) {
				be := xavFpBaseEa(base, rsp, framed, fpm)
				if numberp(be) {
					return xavUsCut(u0, alWrap((be + disp)), alWrap((alWrap((be + disp)) + width)))
				} else {
					return u0
				}
			} else {
				return u0
			}
		}()
		if (alEq(u1, u0) && alEq(fpm1, fpm)) {
			return fpm1
		} else {
			uf := xavFpmUs(fpm1)
			if (alEq(u1, uf) || alEqual(u1, uf)) {
				return fpm1
			} else {
				return xavFpmUsPut(fpm1, u1)
			}
		}
	}
}

// Second check stage of xav-amir-step-inst: escape, TC-write, code-label and rip-label store/load, root-word and
// r13/r12/rbp write checks, in their original order; `mi-bits`/`disp`/`be` carry stage 1's facts with zero heap alloc.
// local
func xavAmirStepRegs(ins []any, prevIns any, prevVk int64, prevAux int64, prevNfx int64, st XaiAmirSt, fnName string, idx int64, metaNgc any, isJtblLast bool, l2b XaiStrIntMap, rtTbls any, codeLbls XaiStrSet, rmask int64, wmask int64, miBits int64, disp int64, be any, sw int64) any {
	op := alHead(ins)
	rsp := alAt(st, 0)
	flags := alAt(st, 2)
	amask := alAt(st, 3)
	r12b := alAt(st, 4)
	fpm := alAt(st, 10)
	framed := xavFlagPm(flags, 1)
	rbpSaved := xavFlagPm(flags, 4)
	mkind := (miBits & 15)
	base := (alShr(miBits, 4) & 15)
	width := (alShr(miBits, 10) & 63)
	isUncountedCsSave := (!((miBits & 65536) == 0))
	rerr := func() any {
		if (alTruthy(xavFpmBareP(fpm)) &&
			(!((mkind == 3) ||
				(mkind == 4) ||
				(mkind == 5) ||
				(mkind == 7) ||
				(op == 17) ||
				(op == 18) ||
				(op == 53) ||
				(op == 54) ||
				(op == 55) ||
				(op == 243) ||
				(op == 244) ||
				(op == 71) ||
				(op == 79) ||
				(op == 92) ||
				(op == 150) ||
				(op == 259)))) {
			return ""
		} else {
			return xavAmirStepRegsErr(
				ins,
				prevIns,
				st,
				l2b,
				mkind,
				base,
				disp,
				width,
				be,
				xavRtInRawMvP(rtTbls, fnName),
			)
		}
	}()
	nhrRerr := func() any { if alEqual(rerr, "") { return xavAmirNhrReadErr(ins, prevIns, st, fnName, idx, metaNgc, rtTbls, rmask, isUncountedCsSave) }; return "" }()
	if (!(alEqual(rerr, ""))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": ", rerr))
	} else if ((!(xavCdDead(alAt(st, 13)) == 0)) &&
		(!(alEqual(xavAmirClobDeadErr(ins, mkind, base, rsp, framed, fpm, xavCdDead(alAt(st, 13))), "")))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": ", xavAmirClobDeadErr(ins, mkind, base, rsp, framed, fpm, xavCdDead(alAt(st, 13)))))
	} else if ((!((alAt(st, 13) & 1048576) == 0)) &&
		(!(alEqual(xavAmirClobSlotErr(ins, mkind, base, disp, width, rsp, framed, fpm, alAt(st, 6)), "")))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": ", xavAmirClobSlotErr(ins, mkind, base, disp, width, rsp, framed, fpm, alAt(st, 6))))
	} else if ((!((wmask & 8192) == 0)) && (!(alTruthy(xavAmirNhrSavedP(fpm, 13))))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": forbidden write to nursery limit reg r13"))
	} else if ((!((wmask & 4096) == 0)) &&
		(!(alTruthy(xavAmirNhrSavedP(fpm, 12)))) &&
		(alTruthy(xavRtInNhrP(rtTbls, fnName)) || (!(alTruthy(xavAmirHpR12OkP(ins, fpm, r12b)))))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": unauthorized write to nursery pointer r12"))
	} else if (!(alEqual(nhrRerr, ""))) {
		return alValues(nil, st, nhrRerr)
	} else if ((!((wmask & 32) == 0)) &&
		(!(((op == 1) &&
				(xavI1(ins) == 5) &&
				(xavI2(ins) == 4) &&
				(!alTruthy(framed)) &&
				(rsp == -8) &&
				alTruthy(rbpSaved)) ||
			((op == 19) && (xavI1(ins) == 5) && alTruthy(rbpSaved) && (rsp == -8))))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": unauthorized write to frame pointer rbp"))
	} else {
		return xavAmirStepCs(
			ins,
			prevIns,
			prevVk,
			prevAux,
			prevNfx,
			st,
			fnName,
			idx,
			metaNgc,
			isJtblLast,
			l2b,
			rtTbls,
			codeLbls,
			rmask,
			wmask,
			miBits,
			disp,
			sw,
		)
	}
}

// True when `(18 r)` in an unframed `meta-ngc == 0` function saves an unsaved, clean callee-saved register `r`
// (`rbx/r12/r13/r14/r15`) into a compact push/pop frame slot at `entry_rsp + nrsp`. Compact `r12`/`r13` pushes
// are restricted strictly to functions proven in `mir-nhr` (`in-mir-nhr`).
// local
func xavAmirCompactPushCsP(r int64, framed bool, rbpSaved bool, metaNgc int64, flags int64, fpm XaiFpMap, soffs any, inMirNhr bool) bool {
	return ((!alTruthy(framed)) &&
		(!alTruthy(rbpSaved)) &&
		(metaNgc == 0) &&
		(xavAmirSoffsGet(soffs, r) == 0) &&
		alTruthy(func() any {
			csb := xavAmirCsSavedBit(r)
			if (!(csb == 0)) {
				return ((!(alTruthy(xavFlagPm(flags, csb)))) && (!(alTruthy(xavFlagPm(flags, xavAmirCsDirtyBit(r))))))
			} else if ((r == 12) || (r == 13)) {
				return alAnd(
					inMirNhr,
					func() any {
						return ((!(alTruthy(xavAmirNhrSavedP(fpm, r)))) && (!(alTruthy(xavAmirNhrRegDirtyP(fpm, r)))))
					},
				)
			} else {
				return nil
			}
		}()))
}

// True when `(19 r)` restores callee-saved register `r` (`rbx/r12/r13/r14/r15`) from its exact compact push/pop
// save slot at `entry_rsp + rsp` in an unframed function.
// local
func xavAmirCompactPopCsP(op int64, r int64, framed bool, rbpSaved bool, rsp int64, soffs any) bool {
	return ((op == 19) &&
		(!alTruthy(framed)) &&
		(!alTruthy(rbpSaved)) &&
		(!(soffs == nil)) &&
		alTruthy(func() any {
			o := xavAmirSoffsGet(soffs, r)
			return ((!(o == 0)) && (o == rsp))
		}()))
}

// Advance `fpm[39]` (no-heap-regs saved/dirty bits for `r12`/`r13`) across framed NHR saves/restores and compact
// unframed `push/pop r12/r13`. A save or a reload from the save slot also sets the register's caller-bits flag (16 for
// `r12`, 32 for `r13`, xav-amir-nhr-reg-partial-p): the register then holds the caller's heap register until a full
// write clears the flag, and joins union the flags, so a path that never overwrote it keeps every read rejected.
// local
func xavAmirNhrStepCs(nhrCs0 int64, op int64, ins []any, prevIns any, nzBsxP bool, isUncountedCsSave bool, isCpPush bool, isCpPop bool, rmDst int64, rmOff int64, soffs any, w12 bool, w13 bool) int64 {
	sreg := func() any {
		if alTruthy(isUncountedCsSave) {
			return xavI3(ins)
		} else if alTruthy(isCpPush) {
			return xavI1(ins)
		} else {
			return -1
		}
	}()
	c1 := func() any {
		if (sreg == 12) {
			return (nhrCs0 | 17)
		} else if (sreg == 13) {
			return (nhrCs0 | 34)
		} else {
			return nhrCs0
		}
	}()
	r12Pop := alAnd(isCpPop, func() any { return (xavI1(ins) == 12) })
	r13Pop := alAnd(isCpPop, func() any { return (xavI1(ins) == 13) })
	r12Rm := alAnd(
		(rmDst == 12),
		func() any {
			return func() any {
				o := alAt(soffs, 1)
				return ((!(o == 0)) && (rmOff == o))
			}()
		},
	)
	r13Rm := alAnd(
		(rmDst == 13),
		func() any {
			return func() any {
				o := alAt(soffs, 2)
				return ((!(o == 0)) && (rmOff == o))
			}()
		},
	)
	partialW := ((op == 140) ||
		(((op == 78) || (op == 139)) && (!alTruthy(nzBsxP))) ||
		((op == 76) && (!(alTruthy(xavAmirBsxCmoveP(ins, prevIns))))))
	c2 := func() any {
		if alTruthy(r12Pop) {
			return (c1 & (21 ^ -1))
		} else if alTruthy(r12Rm) {
			return ((c1 & (20 ^ -1)) | 16)
		} else if (alTruthy(w12) && (!((c1 & 1) == 0))) {
			if (alTruthy(partialW) && (((c1 & 4) == 0) || (!((c1 & 16) == 0)))) {
				return (c1 | 20)
			} else {
				return ((c1 | 4) & (16 ^ -1))
			}
		} else {
			return c1
		}
	}()
	if alTruthy(r13Pop) {
		return (c2 & (42 ^ -1))
	} else if alTruthy(r13Rm) {
		return ((c2 & (40 ^ -1)) | 32)
	} else if (alTruthy(w13) && (!((c2 & 2) == 0))) {
		if (alTruthy(partialW) && (((c2 & 8) == 0) || (!((c2 & 32) == 0)))) {
			return (c2 | 40)
		} else {
			return ((c2 | 8) & (32 ^ -1))
		}
	} else {
		return c2
	}
}

// Third stage of xav-amir-step-inst: rejects writes to unsaved callee-saved registers, then computes the dirty bits,
// saved offsets, alloc/r12 masks, aux word and frame map and dispatches the opcode transfer with zero heap vecs.
// local
func xavAmirStepCs(ins []any, prevIns any, prevVk int64, prevAux int64, prevNfx int64, st XaiAmirSt, fnName string, idx int64, metaNgc any, isJtblLast bool, l2b XaiStrIntMap, rtTbls any, codeLbls XaiStrSet, rmask int64, wmask int64, miBits int64, disp int64, sw int64) (any, any, any) {
	op := alHead(ins)
	rsp := alAt(st, 0)
	flags := alAt(st, 2)
	amask := alAt(st, 3)
	r12b := alAt(st, 4)
	vk := alAt(st, 5)
	rslots := alAt(st, 6)
	soffs := alAt(st, 7)
	aux := alAt(st, 8)
	nfx := alAt(st, 9)
	fpm := alAt(st, 10)
	framed := xavFlagPm(flags, 1)
	rbpSaved := xavFlagPm(flags, 4)
	mkind := (miBits & 15)
	base := (alShr(miBits, 4) & 15)
	width := (alShr(miBits, 10) & 63)
	isBd := ((mkind >= 1) && (mkind <= 5))
	isWr := ((mkind == 3) || (mkind == 4) || (mkind == 5))
	isUncountedCsSave := (!((miBits & 65536) == 0))
	wCs := (wmask & 49160)
	savedCsRegs := (func() any { if alTruthy(xavFlagPm(flags, 8)) { return 8 }; return 0 }() | (func() any { if alTruthy(xavFlagPm(flags, 16)) { return 16384 }; return 0 }() | func() any { if alTruthy(xavFlagPm(flags, 32)) { return 32768 }; return 0 }()))
	unsavedW := (wCs & (savedCsRegs ^ 65535))
	if (!(unsavedW == 0)) {
		return nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: write to unsaved callee-saved reg ", xavRegName(xavFirstBitLoop(unsavedW, 0)))
	} else {
		isRm5 := ((op == 2) && (!(soffs == nil)) && (xavI2(ins) == 5))
		rmDst := func() any { if alTruthy(isRm5) { return xavI1(ins) }; return -1 }()
		rmOff := func() any { if alTruthy(isRm5) { return xavI3(ins) }; return 0 }()
		soffs0 := func() any { if alTruthy(isUncountedCsSave) { return xavAmirSoffsPut(soffs, xavI3(ins), disp) }; return soffs }()
		isRmRest3 := alAnd(
			(alAt(st, 1) == 0),
			func() any {
				return alAnd(
					(rmDst == 3),
					func() any {
						return func() any {
							o := alAt(soffs0, 0)
							return ((!(o == 0)) && (rmOff == o))
						}()
					},
				)
			},
		)
		soffs1 := func() any { if alTruthy(isRmRest3) { return xavAmirSoffsDel(soffs0, 3) }; return soffs0 }()
		inMirNhr := xavRtInNhrP(rtTbls, fnName)
		fpmBare := xavFpmBareP(fpm)
		isCpPush := alAnd(
			(op == 18),
			func() any {
				return xavAmirCompactPushCsP(xavI1(ins), framed, rbpSaved, metaNgc, flags, fpm, soffs1, inMirNhr)
			},
		)
		isCpPop := alAnd(
			(op == 19),
			func() any {
				return xavAmirCompactPopCsP(op, xavI1(ins), framed, rbpSaved, rsp, soffs1)
			},
		)
		isRest3 := alOr(
			alAnd(isCpPop, func() any { return (xavI1(ins) == 3) }),
			func() any {
				return alAnd(
					(rmDst == 3),
					func() any {
						return func() any {
							o := alAt(soffs0, 0)
							return ((!(o == 0)) && (rmOff == o))
						}()
					},
				)
			},
		)
		isRest14 := alOr(
			alAnd(isCpPop, func() any { return (xavI1(ins) == 14) }),
			func() any {
				return alAnd(
					(rmDst == 14),
					func() any {
						return func() any {
							o := alAt(soffs1, 3)
							return ((!(o == 0)) && (rmOff == o))
						}()
					},
				)
			},
		)
		isRest15 := alOr(
			alAnd(isCpPop, func() any { return (xavI1(ins) == 15) }),
			func() any {
				return alAnd(
					(rmDst == 15),
					func() any {
						return func() any {
							o := alAt(soffs1, 4)
							return ((!(o == 0)) && (rmOff == o))
						}()
					},
				)
			},
		)
		f1 := func() any {
			if alTruthy(isRest3) {
				return xavFlagClr(flags, 64)
			} else if (!((wmask & 8) == 0)) {
				return xavFlagSet(flags, 64)
			} else {
				return flags
			}
		}()
		f2 := func() any {
			if alTruthy(isRest14) {
				return xavFlagClr(f1, 128)
			} else if (!((wmask & 16384) == 0)) {
				return xavFlagSet(f1, 128)
			} else {
				return f1
			}
		}()
		f3 := func() any {
			if alTruthy(isRest15) {
				return xavFlagClr(f2, 256)
			} else if (!((wmask & 32768) == 0)) {
				return xavFlagSet(f2, 256)
			} else {
				return f2
			}
		}()
		tcbMv := alAnd(
			isBd,
			func() any {
				return alAnd(
					isWr,
					func() any {
						return alAnd((!alTruthy(fpmBare)), func() any { return xavAmirTcbMvWriteP(fpm, base, disp, width) })
					},
				)
			},
		)
		f3b := func() any {
			if ((!((wmask & 512) == 0)) ||
				(op == 53) ||
				(((op == 71) || (op == 150)) &&
					alTruthy(func() any {
						off := xavI1(ins)
						return ((!numberp(off)) || ((off > 200) && (off < 216)))
					}())) ||
				alTruthy(tcbMv)) {
				return xavFlagClr(f3, 2048)
			} else {
				return f3
			}
		}()
		mvCmovP := alAnd(
			(op == 76),
			func() any {
				return xavAmirMvCmovOkP(
					prevIns,
					ins,
					alAnd(
						xavFlagPm(f3b, 4096),
						func() any {
							return alAnd(xavFlagPm(f3b, 8192), func() any { return xavFlagPm(f3b, 16384) })
						},
					),
					vk,
				)
			},
		)
		f3c := func() any {
			if ((op == 18) ||
				(op == 19) ||
				(op == 20) ||
				(!((wmask & 16) == 0)) ||
				(((op == 71) || (op == 150)) &&
					alTruthy(func() any {
						off := xavI1(ins)
						return (numberp(off) && (off > 208) && (off < 232))
					}())) ||
				alTruthy(tcbMv)) {
				return xavFlagClr(f3b, 28672)
			} else if ((op == 70) && (xavI1(ins) == 11) && (xavI2(ins) == 216) && alTruthy(xavFlagPm(f3b, 4096))) {
				return xavFlagSet(f3b, 8192)
			} else {
				fc0 := func() any { if (!((wmask & 2048) == 0)) { return xavFlagClr(f3b, 8192) }; return f3b }()
				if ((!alTruthy(mvCmovP)) && (!((wmask & 262) == 0))) {
					return xavFlagClr(fc0, 16384)
				} else {
					return fc0
				}
			}
		}()
		f4 := func() any {
			if (alTruthy(isUncountedCsSave) && (!(xavAmirCsSavedBit(xavI3(ins)) == 0))) {
				return xavFlagSet(f3c, xavAmirCsSavedBit(xavI3(ins)))
			} else if alTruthy(isRmRest3) {
				return xavFlagClr(f3c, 8)
			} else {
				return f3c
			}
		}()
		w12 := (!((wmask & 4096) == 0))
		w13 := (!((wmask & 8192) == 0))
		nhrCs0 := func() any { if alTruthy(fpmBare) { return 0 }; return alMapGetOr(fpm, 39, 0) }()
		nhrCs3 := xavAmirNhrStepCs(
			nhrCs0,
			op,
			ins,
			prevIns,
			xavAmirBsxNzP(ins, fpm),
			isUncountedCsSave,
			isCpPush,
			isCpPop,
			rmDst,
			rmOff,
			soffs1,
			w12,
			w13,
		)
		r12BorrowedP := alOr(inMirNhr, func() any { return (!((nhrCs3 & 5) == 0)) })
		notw := ((wmask ^ 65535) & 65535)
		am1 := func() any {
			a0 := func() any { if alTruthy(r12BorrowedP) { return (amask & (notw & (4096 ^ 65535))) }; return ((amask & notw) | 4096) }()
			if ((op == 1) && (!((amask & xavBitm(xavI2(ins))) == 0))) {
				return (a0 | xavBitm(xavI1(ins)))
			} else if ((op == 14) &&
				(!((amask & xavBitm(xavI2(ins))) == 0)) &&
				(xavI3(ins) >= 0) &&
				((xavI3(ins) & 7) == 0)) {
				return (a0 | xavBitm(xavI1(ins)))
			} else {
				return a0
			}
		}()
		b1 := func() any {
			if (alTruthy(w12) || alTruthy(r12BorrowedP)) {
				return 0
			} else {
				b0 := (r12b & notw)
				if ((op == 14) &&
					(!((amask & xavBitm(xavI2(ins))) == 0)) &&
					(xavI3(ins) > 0) &&
					((xavI3(ins) & 7) == 0)) {
					return (b0 | xavBitm(xavI1(ins)))
				} else if ((op == 11) &&
					(xavI2(ins) > 0) &&
					((xavI2(ins) & 7) == 0) &&
					((!((amask & xavBitm(xavI1(ins))) == 0)) || (!((r12b & xavBitm(xavI1(ins))) == 0)))) {
					return (b0 | xavBitm(xavI1(ins)))
				} else {
					return b0
				}
			}
		}()
		aux0 := func() any { if (wmask == 0) { return aux }; return xavAmirStepAux(ins, prevIns, prevAux, st, wmask) }()
		aux1 := func() any { if ((op == 2) && alTruthy(framed) && (!(alEq(rslots, 0)))) { return xavAmirFxSlotLoad(aux0, ins, rsp, framed, rslots, fpm) }; return aux0 }()
		fpm1 := xavAmirLinkTaintFpm(
			xavAmirStepFpmInline(
				ins,
				prevIns,
				op,
				rsp,
				framed,
				fpm,
				fpmBare,
				l2b,
				rmask,
				wmask,
				codeLbls,
				nhrCs3,
			),
			ins,
			op,
			mkind,
			base,
			disp,
			width,
			rsp,
			framed,
			rbpSaved,
			fpm,
			xavAmirFnT2InB(rtTbls, fnName),
		)
		fpm1u := xavAmirUsStep(ins, op, mkind, base, disp, width, rsp, framed, fpm, fpm1)
		fpm1h := xavAmirNzStep(
			ins,
			prevIns,
			op,
			wmask,
			fpm,
			xavAmirHpStep(ins, op, wmask, r12BorrowedP, fpm, fpm1u),
		)
		nhrSeed := func() any { if (nhrCs0 == nhrCs3) { return 0 }; return (func() any { if (((nhrCs0 & 1) == 0) && (!((nhrCs3 & 1) == 0))) { return 4096 }; return 0 }() | func() any { if (((nhrCs0 & 2) == 0) && (!((nhrCs3 & 2) == 0))) { return 8192 }; return 0 }()) }()
		cdIn := alAt(st, 13)
		cd0 := func() any {
			if (((cdIn & 2097151) == 0) && (!((op == 71) || (op == 150)))) {
				return cdIn
			} else {
				return xavAmirClobDeadStep(
					ins,
					prevIns,
					rsp,
					framed,
					rslots,
					fpm,
					cdIn,
					alAt(st, 11),
					alAt(st, 12),
					rmask,
					wmask,
				)
			}
		}()
		cd0b := func() any { if (nhrSeed == 0) { return cd0 }; return (cd0 | alWrap(alShl(nhrSeed, 21))) }()
		cd1 := xavAmirAdrCdFast(
			ins,
			prevIns,
			op,
			mkind,
			base,
			st,
			cd0b,
			fpm,
			amask,
			aux,
			rmask,
			wmask,
			codeLbls,
		)
		if ((op == 18) || (op == 20) || (op == 19)) {
			return xavAmirStepPushPop(
				ins,
				prevIns,
				st,
				fnName,
				idx,
				metaNgc,
				l2b,
				codeLbls,
				sw,
				f4,
				soffs1,
				am1,
				b1,
				aux1,
				fpm1h,
				cd1,
				inMirNhr,
			)
		} else if (((op == 1) && (xavI1(ins) == 5) && (xavI2(ins) == 4)) ||
			((op == 1) && (xavI1(ins) == 4) && (xavI2(ins) == 5)) ||
			((op == 12) && (xavI1(ins) == 4)) ||
			((op == 11) && (xavI1(ins) == 4))) {
			return xavAmirStepRsp(
				ins,
				prevIns,
				st,
				fnName,
				idx,
				l2b,
				codeLbls,
				sw,
				f4,
				soffs1,
				am1,
				b1,
				aux1,
				fpm1h,
				cd1,
			)
		} else if ((op == 9) || (op == 59)) {
			return xavAmirStepCall(
				ins,
				prevIns,
				st,
				fnName,
				idx,
				metaNgc,
				rtTbls,
				l2b,
				codeLbls,
				sw,
				f4,
				soffs1,
				am1,
				b1,
				aux1,
			)
		} else {
			return xavAmirStepCtl(
				ins,
				prevIns,
				prevVk,
				prevAux,
				prevNfx,
				st,
				fnName,
				idx,
				l2b,
				codeLbls,
				rtTbls,
				(wmask | (func() any { if alTruthy(isJtblLast) { return 65536 }; return 0 }() | func() any { if alTruthy(mvCmovP) { return 131072 }; return 0 }())),
				f4,
				soffs1,
				am1,
				b1,
				aux1,
				fpm1h,
				cd1,
				sw,
			)
		}
	}
}

// Prologue push-i `imm` of a framed function (rsp -8, no push-i yet). A valid `0x5A5A5A__` header starts an uncounted
// no-heap-regs frame (fpm key 38) only in a mir-nhr function (`in-mir-nhr`, meta-ngc 0); any other `0x5A5A5A__`
// sentinel (rt_restore_heap_regs reloads r12/r13 from what it names) and any count of 65536 or more (which the GC
// skips) is refused, never taken as a slot count; else `imm >= 0` is the GC slot count.
// local
func xavAmirStepPushiPro(ins []any, prevIns any, st XaiAmirSt, fnName string, idx int64, metaNgc any, l2b XaiStrIntMap, codeLbls XaiStrSet, sw int64, f4 int64, soffs1 any, am1 int64, b1 int64, aux1 int64, fpm1 XaiFpMap, cd1 int64, inMirNhr bool) any {
	imm := xavI1(ins)
	nrsp := alWrap((alAt(st, 0) - 8))
	hm := xavAmirNhrHdrMeta(imm)
	pfl := xavHiSet(
		xavFlagSet(xavFlagSet(f4, 2), 512),
		func() any { if (hm > 0) { return 0 }; return imm }(),
	)
	if ((hm > 0) && alTruthy(inMirNhr) && (metaNgc == 0)) {
		return alValues(true, xavAmirMkStf(
			ins,
			prevIns,
			st,
			sw,
			l2b,
			codeLbls,
			nrsp,
			0,
			pfl,
			am1,
			b1,
			alAt(st, 5),
			alAt(st, 6),
			soffs1,
			aux1,
			alAt(st, 9),
			alPut(fpm1, 38, hm),
			alAt(st, 11),
			alAt(st, 12),
			cd1,
		), nil)
	} else if (alShr(imm, 8) == 5921370) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: ", func() any { if (hm > 0) { return "" }; return "malformed " }(), "no-heap-regs frame header push-i ", alStr(imm), func() any { if (hm > 0) { return " outside no-heap-regs function" }; return "" }()))
	} else if (imm < 0) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": negative prologue nslots ", alStr(imm)))
	} else if (imm >= 65536) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": prologue push-i ", alStr(imm), " is no GC slot count (the GC scans only counts below 65536)"))
	} else {
		return alValues(true, xavAmirMkStf(
			ins,
			prevIns,
			st,
			sw,
			l2b,
			codeLbls,
			nrsp,
			imm,
			func() any { if ((metaNgc > 0) && (imm < metaNgc)) { return xavFlagSet(pfl, 1024) }; return pfl }(),
			am1,
			b1,
			alAt(st, 5),
			alAt(st, 6),
			soffs1,
			aux1,
			alAt(st, 9),
			fpm1,
			alAt(st, 11),
			alAt(st, 12),
			cd1,
		), nil)
	}
}

// Transfer for push r (18), push-i (20) and pop r (19): frame-slot, saved-register and prologue checks plus the
// pushed or popped slot's value kind.
// local
func xavAmirStepPushPop(ins []any, prevIns any, st XaiAmirSt, fnName string, idx int64, metaNgc any, l2b XaiStrIntMap, codeLbls XaiStrSet, sw int64, f4 int64, soffs1 any, am1 int64, b1 int64, aux1 int64, fpm1 XaiFpMap, cd1 int64, inMirNhr bool) any {
	op := alHead(ins)
	rsp := alAt(st, 0)
	nslots := alAt(st, 1)
	flags := alAt(st, 2)
	amask := alAt(st, 3)
	vk := alAt(st, 5)
	rslots := alAt(st, 6)
	aux := alAt(st, 8)
	nfx := alAt(st, 9)
	fpm := alAt(st, 10)
	ubnds := alAt(st, 11)
	um := alAt(st, 12)
	framed := xavFlagPm(flags, 1)
	hasPushi := xavFlagPm(flags, 2)
	rbpSaved := xavFlagPm(flags, 4)
	inGcPro := xavFlagPm(flags, 512)
	nhi := func() any { if (xavHi(flags) > nslots) { return xavHi(flags) }; return nslots }()
	if (op == 18) {
		r := xavI1(ins)
		nrsp := alWrap((rsp - 8))
		poff := alWrap((nrsp + 8))
		if ((r == 5) && (alTruthy(framed) || (!(rsp == 0)) || alTruthy(rbpSaved))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": non-canonical push rbp"))
		} else if ((!alTruthy(framed)) && ((r == 12) || (r == 13)) && (!alTruthy(inMirNhr))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: unframed push of heap register ", xavRegName(r), " outside no-heap-regs function"))
		} else if (alTruthy(framed) && (!alTruthy(hasPushi)) && (rsp == -8)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: framed prologue must start with push-i nslots"))
		} else if (alTruthy(framed) &&
			alTruthy(hasPushi) &&
			((poff > -16) || alTruthy(xavAmirSoffsOverlapP(soffs1, poff, alWrap((poff + 8)))))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: push overwrites protected frame slot"))
		} else if ((!alTruthy(framed)) &&
			(!(soffs1 == nil)) &&
			alTruthy(xavAmirSoffsOverlapP(soffs1, nrsp, alWrap((nrsp + 8))))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: push overwrites protected frame slot"))
		} else {
			csb := xavAmirCsSavedBit(r)
			isProSave := alAnd(
				framed,
				func() any {
					return alAnd(
						hasPushi,
						func() any {
							return alAnd(
								inGcPro,
								func() any {
									return alAnd(
										(nslots > 0),
										func() any {
											return alAnd(
												(!(csb == 0)),
												func() any {
													return alAnd(
														(!(alTruthy(xavFlagPm(f4, csb)))),
														func() any {
															return xavAmirIsGcSlotP(framed, hasPushi, nslots, poff)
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
			isCpSave := xavAmirCompactPushCsP(r, framed, rbpSaved, metaNgc, flags, fpm, soffs1, inMirNhr)
			nfl := func() any {
				if ((r == 5) && (!alTruthy(framed)) && (rsp == 0) && (!alTruthy(rbpSaved))) {
					return xavFlagSet(f4, 4)
				} else if (alTruthy(isProSave) || (alTruthy(isCpSave) && (!(csb == 0)))) {
					return xavFlagSet(f4, csb)
				} else {
					return xavFlagClr(f4, 512)
				}
			}()
			soffs2 := func() any {
				if alTruthy(isProSave) {
					return xavAmirSoffsPut(soffs1, r, poff)
				} else if alTruthy(isCpSave) {
					return xavAmirSoffsPut(soffs1, r, nrsp)
				} else {
					return soffs1
				}
			}()
			nrslots := func() any {
				if (alTruthy(framed) && (!alTruthy(isProSave)) && (poff <= -16)) {
					rk := xavVkGet(vk, r)
					if alTruthy(xavAmirAdrRegP(r, amask, aux, fpm, alAt(st, 13))) {
						return xavRsPut(rslots, poff, alSym("adr"))
					} else if ((rk == 2) || (rk == 0)) {
						return xavRsPut(rslots, poff, true)
					} else if alTruthy(xavNfxP(nfx, r)) {
						return xavRsPut(
							rslots,
							poff,
							func() any { if ((!(alTruthy(xavCdNp60P(alAt(st, 13))))) || alTruthy(xavAmirNfxPtrP(nfx, alAt(st, 13), r))) { return alSym("nfx") }; return alSym("nfx-nil") }(),
						)
					} else {
						return xavRsDel(rslots, poff)
					}
				} else {
					return rslots
				}
			}()
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				nrsp,
				nslots,
				nfl,
				am1,
				b1,
				vk,
				nrslots,
				soffs2,
				aux1,
				func() any { if (alTruthy(framed) && (poff <= -16)) { return xavNilsmPut(nfx, poff, alAnd((!alTruthy(isProSave)), func() any { return xavNilmP(nfx, r) })) }; return nfx }(),
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else if (op == 20) {
		imm := xavI1(ins)
		nrsp := alWrap((rsp - 8))
		poff := alWrap((nrsp + 8))
		if (alTruthy(framed) && (!alTruthy(hasPushi)) && (rsp == -8)) {
			return xavAmirStepPushiPro(
				ins,
				prevIns,
				st,
				fnName,
				idx,
				metaNgc,
				l2b,
				codeLbls,
				sw,
				f4,
				soffs1,
				am1,
				b1,
				aux1,
				fpm1,
				cd1,
				inMirNhr,
			)
		} else if ((alTruthy(framed) &&
				alTruthy(hasPushi) &&
				((poff > -16) || alTruthy(xavAmirSoffsOverlapP(soffs1, poff, alWrap((poff + 8)))))) ||
			((!alTruthy(framed)) &&
				(!(soffs1 == nil)) &&
				alTruthy(xavAmirSoffsOverlapP(soffs1, nrsp, alWrap((nrsp + 8)))))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: push-i overwrites protected frame slot"))
		} else {
			nfl := xavFlagClr(f4, 512)
			nrslots := func() any {
				if (alTruthy(framed) && (poff <= -16)) {
					if alEqual(imm, 7) {
						return xavRsPut(
							rslots,
							poff,
							func() any { if alTruthy(xavCdNp60P(alAt(st, 13))) { return alSym("nfx-nil") }; return alSym("nfx") }(),
						)
					} else if alEqual(alMod(imm, 8), 0) {
						return xavRsDel(rslots, poff)
					} else {
						return xavRsPut(rslots, poff, true)
					}
				} else {
					return rslots
				}
			}()
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				nrsp,
				nslots,
				nfl,
				am1,
				b1,
				vk,
				nrslots,
				soffs1,
				aux1,
				func() any { if (alTruthy(framed) && (poff <= -16)) { return xavNilsmPut(nfx, poff, nil) }; return nfx }(),
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else if (op == 19) {
		r := xavI1(ins)
		nrsp := alWrap((rsp + 8))
		isCpPop := xavAmirCompactPopCsP(19, r, framed, rbpSaved, rsp, soffs1)
		if (r == 4) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": forbidden pop rsp"))
		} else if (nrsp > 0) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": pop underflow (rsp > 0)"))
		} else if ((r == 5) && ((!alTruthy(rbpSaved)) || (!(rsp == -8)))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": non-canonical pop rbp"))
		} else if (alTruthy(framed) &&
			alTruthy(func() any {
				if alTruthy(hasPushi) {
					return alOr(
						(nrsp > -16),
						func() any {
							return alOr(
								((nhi > 0) && (nrsp > alWrap((-8 * alWrap((nhi + 2)))))),
								func() any {
									return xavAmirSoffsPoppedP(soffs1, alWrap((nrsp + 8)))
								},
							)
						},
					)
				} else {
					return (nrsp > -8)
				}
			}())) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: pop rises into protected frame slot"))
		} else if ((!alTruthy(framed)) &&
			(!alTruthy(isCpPop)) &&
			(!(soffs1 == nil)) &&
			alTruthy(xavAmirSoffsPoppedP(soffs1, nrsp))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"))
		} else if (alTruthy(rbpSaved) && (!(r == 5)) && (nrsp > -8)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3/R4 violation: pop rises above saved rbp slot"))
		} else {
			poff := alWrap((rsp + 8))
			rtag := func() any { if (alTruthy(framed) && (poff <= -16)) { return xavRsGet(rslots, poff) }; return nil }()
			nfl := func() any {
				if (r == 5) {
					return xavFlagClr(f4, 35391)
				} else if (alTruthy(isCpPop) && (!(xavAmirCsSavedBit(r) == 0))) {
					return xavFlagClr(xavFlagClr(f4, xavAmirCsSavedBit(r)), 512)
				} else {
					return xavFlagClr(f4, 512)
				}
			}()
			nsoffs := func() any {
				if (r == 5) {
					return nil
				} else if alTruthy(isCpPop) {
					return xavAmirSoffsDel(soffs1, r)
				} else {
					return soffs1
				}
			}()
			nrslots := func() any { if (alTruthy(framed) && (!(alEq(rtag, alSym("adr"))))) { return xavRsDel(rslots, poff) }; return rslots }()
			popVk := func() any {
				if ((r == 5) || (!alTruthy(framed))) {
					return 2
				} else if (poff > -16) {
					return 2
				} else if (alEq(rtag, alSym("nfx")) || alEq(rtag, alSym("nfx-nil")) || alEq(rtag, alSym("fx"))) {
					return 1
				} else if alEq(rtag, alSym("uninit")) {
					if ((!(alTruthy(xavFlagPm(f4, 1024)))) ||
						alTruthy(xavCdK57P(alAt(st, 13))) ||
						alTruthy(xavAmirIsGcSlotP(framed, hasPushi, nhi, poff))) {
						return 2
					} else {
						return 3
					}
				} else if (!(rtag == nil)) {
					return 2
				} else {
					return 3
				}
			}()
			nnfx := xavNilmStepPop(nfx, r, framed, poff, rtag)
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				nrsp,
				nslots,
				nfl,
				am1,
				b1,
				xavVkSet(vk, r, popVk),
				nrslots,
				nsoffs,
				aux1,
				nnfx,
				func() any { if (r == 5) { return xavAmirNhrTeardownFpm(fpm1) }; return fpm1 }(),
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else {
		return nil
	}
}

// Transfer for the rsp/rbp frame moves (mov rbp,rsp / mov rsp,rbp) and rsp arithmetic (sub/add rsp, k).
// local
func xavAmirStepRsp(ins []any, prevIns any, st XaiAmirSt, fnName string, idx int64, l2b XaiStrIntMap, codeLbls XaiStrSet, sw int64, f4 int64, soffs1 any, am1 int64, b1 int64, aux1 int64, fpm1 XaiFpMap, cd1 int64) any {
	op := alHead(ins)
	rsp := alAt(st, 0)
	nslots := alAt(st, 1)
	flags := alAt(st, 2)
	vk := alAt(st, 5)
	rslots := alAt(st, 6)
	nfx := alAt(st, 9)
	ubnds := alAt(st, 11)
	um := alAt(st, 12)
	framed := xavFlagPm(flags, 1)
	hasPushi := xavFlagPm(flags, 2)
	rbpSaved := xavFlagPm(flags, 4)
	gcLo := alWrap((-8 * alWrap((nslots + 1))))
	nhi := func() any { if (xavHi(flags) > nslots) { return xavHi(flags) }; return nslots }()
	if ((op == 1) && (xavI1(ins) == 5) && (xavI2(ins) == 4)) {
		return alValues(true, xavAmirMkStf(
			ins,
			prevIns,
			st,
			sw,
			l2b,
			codeLbls,
			rsp,
			nslots,
			xavFlagClr(xavFlagSet(f4, 1), 32768),
			am1,
			b1,
			vk,
			rslots,
			soffs1,
			aux1,
			nfx,
			fpm1,
			ubnds,
			um,
			cd1,
		), nil)
	} else if ((op == 1) && (xavI1(ins) == 4) && (xavI2(ins) == 5)) {
		if (!(alTruthy(framed) && alTruthy(rbpSaved))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": illegal mov rsp, rbp"))
		} else {
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				-8,
				nslots,
				xavFlagSet(xavFlagClr(f4, 2619), 32768),
				am1,
				b1,
				vk,
				0,
				nil,
				aux1,
				(nfx & 4294967295),
				xavAmirNhrTeardownFpm(fpm1),
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else if ((op == 12) && (xavI1(ins) == 4)) {
		k := xavI2(ins)
		if (alTruthy(framed) && (!alTruthy(hasPushi)) && (rsp == -8)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: framed prologue missing push-i nslots"))
		} else if ((k < 0) || (!((k & 7) == 0))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": invalid sub rsp, ", alStr(k)))
		} else {
			nrsp := alWrap((rsp - k))
			nrslots0 := func() any { if (alTruthy(framed) && alTruthy(hasPushi) && (nslots > 0)) { return xavAmirTaintGcRange(alWrap((nrsp + 8)), alWrap((rsp + 8)), gcLo, rslots) }; return rslots }()
			nrslots := func() any { if alTruthy(framed) { return xavAmirUninitBelowWindow(alWrap((nrsp + 8)), alWrap((rsp + 8)), nslots, nrslots0, nil) }; return nrslots0 }()
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				nrsp,
				nslots,
				xavFlagClr(f4, 512),
				am1,
				b1,
				vk,
				nrslots,
				soffs1,
				aux1,
				func() any { if alTruthy(framed) { return xavNilsmClrRange(nfx, alWrap((nrsp + 8)), alWrap((rsp + 8))) }; return nfx }(),
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else if ((op == 11) && (xavI1(ins) == 4)) {
		k := xavI2(ins)
		nrsp := alWrap((rsp + k))
		if ((k < 0) ||
			(!((k & 7) == 0)) ||
			(nrsp > 0) ||
			(alTruthy(rbpSaved) && (nrsp > -8)) ||
			((!alTruthy(framed)) && (!(soffs1 == nil)) && alTruthy(xavAmirSoffsPoppedP(soffs1, nrsp))) ||
			(alTruthy(framed) &&
				alTruthy(func() any {
					if alTruthy(hasPushi) {
						return alOr(
							(nrsp > -16),
							func() any {
								return alOr(
									((nhi > 0) && (nrsp > alWrap((-8 * alWrap((nhi + 2)))))),
									func() any {
										return xavAmirSoffsPoppedP(soffs1, alWrap((nrsp + 8)))
									},
								)
							},
						)
					} else {
						return (nrsp > -8)
					}
				}()))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": invalid add rsp, ", alStr(k)))
		} else {
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				nrsp,
				nslots,
				xavFlagClr(f4, 512),
				am1,
				b1,
				vk,
				rslots,
				soffs1,
				aux1,
				func() any { if alTruthy(framed) { return xavNilsmClrRange(nfx, alWrap((rsp + 8)), alWrap((nrsp + 8))) }; return nfx }(),
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else {
		return nil
	}
}

// Build the post-call MIR state for a verified returning call (`is-gc-call` / optional verifier IPRA summary).
// local
func xavAmirCallPostSt(ins []any, prevIns any, st XaiAmirSt, fnName string, tgt any, isGcCall bool, rtTbls any, l2b XaiStrIntMap, codeLbls XaiStrSet, sw int64, f4 int64, soffs1 any, am1 int64, b1 int64, aux1 int64) XaiAmirSt {
	rsp := alAt(st, 0)
	nslots := alAt(st, 1)
	vk := alAt(st, 5)
	rslots := alAt(st, 6)
	nfx := alAt(st, 9)
	fpm := alAt(st, 10)
	ubnds := alAt(st, 11)
	um := alAt(st, 12)
	framed := xavFlagPm(alAt(st, 2), 1)
	mirIpra := xavRtTbl(rtTbls, 13, nil)
	isWrs := alEqual(tgt, "rt_x64_wr_slow")
	ipraCallP := alAnd(
		(!alTruthy(isWrs)),
		func() any {
			return alAnd(
				(alHead(ins) == 9),
				func() any {
					return alAnd(
						stringp(tgt),
						func() any {
							return alAnd(
								xavRtInIpraP(rtTbls, fnName),
								func() any {
									return ((!(mirIpra == nil)) && alHas(mirIpra, tgt))
								},
							)
						},
					)
				},
			)
		},
	)
	wIpra := func() any { if alTruthy(ipraCallP) { return alGet(mirIpra, tgt) }; return 0 }()
	writesRax := ((!alTruthy(isWrs)) && ((!alTruthy(ipraCallP)) || (!((wIpra & 1) == 0))))
	gset, gclr, _, _ := func() any { if alTruthy(ipraCallP) { return alValues((wIpra & 4038), func() any { if alTruthy(writesRax) { return 1 }; return 0 }(), 0, 0) }; return xavCallClobberMasks(tgt, rtTbls, xavRtTbl(rtTbls, 8, map[any]any{})) }()
	isAllocCall := (alEqual(tgt, "rt_alloc") || alEqual(tgt, "rt_alloc_slow"))
	isF64abiTgt := alAnd(stringp(tgt), func() any { return xavStrEndsWithP(tgt, "$f64") })
	isUserCall := alAnd((!alTruthy(isF64abiTgt)), func() any { return xavMvUserCallP(tgt) })
	retVk := func() any { if (alTruthy(isF64abiTgt) || alTruthy(isAllocCall) || alTruthy(xavRtI64UnboxP(tgt))) { return 2 }; return 1 }()
	vk0 := xavVkClobberMaskLoop(vk, gset, 0)
	vk1a := func() any {
		if alTruthy(isWrs) {
			return xavVkSet(vk0, 10, 2)
		} else if alTruthy(writesRax) {
			return xavVkSet(vk0, 0, retVk)
		} else {
			return vk0
		}
	}()
	vk1 := func() any { if (alTruthy(isUserCall) && (!alTruthy(ipraCallP)) && (!(alEqual(tgt, "rt_b_funcall")))) { return xavVkSet(xavVkSet(xavVkSet(vk1a, 2, 1), 1, 1), 8, 1) }; return vk1a }()
	inMirNhr := xavRtInNhrP(rtTbls, fnName)
	r12NhrP := alOr(
		inMirNhr,
		func() any {
			return ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 39, 0) & 5) == 0)))
		},
	)
	wcall := (gset | gclr)
	keep := ((wcall ^ 65535) & 65535)
	nam := func() any {
		if alTruthy(isGcCall) {
			if alTruthy(isAllocCall) {
				return 4097
			} else {
				return 4096
			}
		} else if alTruthy(isWrs) {
			return (am1 & keep)
		} else if alTruthy(r12NhrP) {
			return (am1 & 49160)
		} else {
			return ((am1 & 53256) | 4096)
		}
	}()
	nb1 := func() any {
		if alTruthy(isGcCall) {
			return 0
		} else if alTruthy(isWrs) {
			return (b1 & keep)
		} else {
			return (b1 & 53256)
		}
	}()
	nauxFx := func() any {
		fxKeep := func() any {
			if alTruthy(isWrs) {
				return keep
			} else if ((!alTruthy(ipraCallP)) &&
				stringp(tgt) &&
				(alHas(xavRtTbl(rtTbls, 1, map[any]any{}), tgt) ||
					alHas(xavRtTbl(rtTbls, 2, map[any]any{}), tgt))) {
				return (keep & 53199)
			} else {
				return 49160
			}
		}()
		csFx := (alShr(aux1, 16) & fxKeep)
		if (alTruthy(xavRtFxRetP(tgt)) ||
			(alTruthy(writesRax) &&
				(!alTruthy(isF64abiTgt)) &&
				stringp(tgt) &&
				alTruthy(func() any {
					fxm := xavRtTbl(rtTbls, 22, nil)
					return ((!(fxm == nil)) && alHas(fxm, xavNormCalleeFn(tgt)))
				}()))) {
			return (csFx | 1)
		} else {
			return csFx
		}
	}()
	naux := xavAmirPackAux(0, nauxFx, 0)
	nnfx0 := xavNfxClrMask(nfx, (wcall | func() any { if alTruthy(writesRax) { return 1 }; return 0 }()))
	nnfx := func() any { if alTruthy(writesRax) { return xavNfxPut(nnfx0, 0, xavRtNonfxRetP(tgt)) }; return nnfx0 }()
	nfpm0 := func() any {
		if alTruthy(xavFpmBareP(fpm)) {
			return fpm
		} else {
			return xavAmirLlblClr(
				func() any { if alTruthy(isWrs) { return xavFpmDelMask(fpm, wcall) }; return xavFpmCatchChanged(xavFpmDelMask(fpm, wcall)) }(),
				func() any {
					if alTruthy(isWrs) {
						return wcall
					} else if alEqual(tgt, "rt_tail_guard_chk") {
						return 0
					} else {
						return gclr
					}
				}(),
			)
		}
	}()
	nfpm := xavAmirNzStepCall(
		func() any { if alTruthy(isWrs) { return keep }; return 49160 }(),
		fpm,
		xavAmirHpStepCall(tgt, fpm, nfpm0),
	)
	ncd := xavAmirCallDeadCd(alAt(st, 13), tgt, gset, gclr)
	nflCall := func() any {
		fc := xavFlagClr(f4, 31232)
		if (alTruthy(isUserCall) && (!alTruthy(ipraCallP))) {
			return xavFlagSet(fc, 16384)
		} else {
			return fc
		}
	}()
	nub, num := func() any {
	if alTruthy(ipraCallP) {
		return alValues(map[any]any{}, 0)
	} else if (um == 0) {
		return alValues(ubnds, 0)
	} else {
		return xavUbndDelMask(ubnds, um, wcall)
	}
}()
	nst := xavAmirMkStf(
		ins,
		prevIns,
		st,
		sw,
		l2b,
		codeLbls,
		rsp,
		nslots,
		nflCall,
		nam,
		nb1,
		vk1,
		func() any { if (alTruthy(isGcCall) && alTruthy(framed) && alTruthy(xavFlagPm(f4, 1024))) { return xavAmirUninitBelowWindow(alWrap((rsp + 8)), -8, nslots, rslots, true) }; return rslots }(),
		soffs1,
		naux,
		nnfx,
		nfpm,
		nub,
		num,
		ncd,
	)
	if (alTruthy(ipraCallP) && (!((alShr(sw, 32) & 2) == 0))) {
		fkeep := ((alAt(st, 14) | gset) & func() any { if alTruthy(writesRax) { return 4038 }; return 4039 }())
		return xavAmirStCfi(nst, (alAt(nst, 14) | fkeep), alAt(nst, 15), alAt(nst, 16))
	} else {
		return nst
	}
}

// "" or why call or trap transfer `op` to `tgt` (state `st` before it) may reach rt_restore_heap_regs, which reloads r12
// and r13 as the `[rbp-8]` word of every frame on the rbp chain names, while rbp names this frame but `[rbp-8]` is not
// its verified prologue word, so a word earlier code left there (a forged `0x5A5A5A__`) would hijack r12/r13. After
// `mov rbp, rsp` (rsp -8) until the prologue push-i, only a `call` of a trap may run: its own return address fills
// `[rbp-8]` (the compiler's trap frame `push rbp; mov rbp, rsp; call trap`). After `mov rsp, rbp` frees the word,
// nothing may until `pop rbp` (flag 32768).
// local
func xavAmirFpHdrErr(st XaiAmirSt, op int64, tgt any, fnName string, idx int64) string {
	fl := alAt(st, 2)
	if (alTruthy(xavFlagPm(fl, 1)) &&
		(!(alTruthy(xavFlagPm(fl, 2)))) &&
		(!((op == 9) && (alAt(st, 0) == -8) && alTruthy(xavTrapLabelP(tgt))))) {
		return alCat(fnName, "@", alStr(idx), ": R4 violation: call/trap ", func() any { if (tgt == nil) { return "<indirect>" }; return alStr(tgt) }(), " before the prologue push-i writes the frame header [rbp-8]")
	} else if alTruthy(xavFlagPm(fl, 32768)) {
		return alCat(fnName, "@", alStr(idx), ": R4 violation: call/trap ", func() any { if (tgt == nil) { return "<indirect>" }; return alStr(tgt) }(), " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names")
	} else {
		return ""
	}
}

// Check whether a call or trap transfer to `tgt` is permitted while `r12`/`r13` is borrowed (`fpm[38]` or
// `fpm[39] != 0`): framed `0x5A5A5A__` callers allow `rt_restore_heap_regs`-backed noreturn traps and `mir-nhr`
// callees; unframed compact `push r12`/`r13` callers allow only trap-free `mir-nhr` callees (`tk == 0`), or
// `ipra-noreturn` fatal traps (`tk <= 1`) inside closed-world `--strict-unpriv` no-TC dumps. Returns `""` or why.
// local
func xavAmirNhrCallErr(op int64, tgt any, framed bool, fpm XaiFpMap, isTrap bool, isLocalNogc bool, rtTbls any, fnName string, idx int64) string {
	if ((alLen(fpm) == 0) || ((!(alHas(fpm, 38))) && (alMapGetOr(fpm, 39, 0) == 0))) {
		return ""
	} else {
		strictNoalloc := xavRtTbl(rtTbls, 0, map[any]any{})
		mirNhr := xavRtTbl(rtTbls, 5, nil)
		strictP := xavRtStrictUnprivP(rtTbls)
		dumpNoTc := xavRtTbl(rtTbls, 14, nil)
		framedNhr := alAnd(framed, func() any { return alHas(fpm, 38) })
		closedFatalOk := alAnd((!alTruthy(framed)), func() any { return alAnd(strictP, func() any { return dumpNoTc }) })
		tnm := func() any { if (tgt == nil) { return "<indirect>" }; return alStr(tgt) }()
		if alTruthy(isTrap) {
			if alTruthy(framedNhr) {
				return ""
			} else if (alTruthy(closedFatalOk) && stringp(tgt) && alTruthy(xavAmirIpraNoreturnP(tgt))) {
				return ""
			} else {
				return alCat(fnName, "@", alStr(idx), ": R4 violation: unwinding/non-restorable trap ", tnm, " while r12/r13 borrowed")
			}
		} else if (op == 59) {
			return alCat(fnName, "@", alStr(idx), ": R4 violation: heap-register-clobbering call <indirect> while r12/r13 borrowed")
		} else if (alTruthy(framedNhr) && stringp(tgt) && alTruthy(xavAmirRtNhrSafeP(tgt, strictNoalloc))) {
			return ""
		} else if (alTruthy(isLocalNogc) && stringp(tgt)) {
			ctk := alMapGetOr(mirNhr, tgt, 2)
			if alTruthy(framedNhr) {
				return ""
			} else if (ctk == 0) {
				return ""
			} else if (alTruthy(closedFatalOk) && (ctk <= 1)) {
				return ""
			} else {
				return alCat(fnName, "@", alStr(idx), ": R4 violation: trap-reaching call ", tnm, " while r12/r13 compact-saved")
			}
		} else {
			return alCat(fnName, "@", alStr(idx), ": R4 violation: heap-register-clobbering call ", tnm, " while r12/r13 borrowed")
		}
	}
}

// Transfer for call (9) / call-r (59): R1 and R4 checks at the safepoint, then the post-call clobbered state.
// local
func xavAmirStepCall(ins []any, prevIns any, st XaiAmirSt, fnName string, idx int64, metaNgc any, rtTbls any, l2b XaiStrIntMap, codeLbls XaiStrSet, sw int64, f4 int64, soffs1 any, am1 int64, b1 int64, aux1 int64) any {
	op := alHead(ins)
	rsp := alAt(st, 0)
	nslots := alAt(st, 1)
	flags := alAt(st, 2)
	vk := alAt(st, 5)
	rslots := alAt(st, 6)
	fpm := alAt(st, 10)
	framed := xavFlagPm(flags, 1)
	hasPushi := xavFlagPm(flags, 2)
	strictNoalloc := xavRtTbl(rtTbls, 0, map[any]any{})
	mirNhr := xavRtTbl(rtTbls, 5, nil)
	gcLo := alWrap((-8 * alWrap((nslots + 1))))
	nhi := func() any { if (xavHi(flags) > nslots) { return xavHi(flags) }; return nslots }()
	tgt := func() any { if (op == 9) { return xavI1(ins) }; return nil }()
	isTrap := alAnd((!(tgt == nil)), func() any { return xavTrapLabelP(tgt) })
	isLocalNogc := ((op == 9) && stringp(tgt) && (!(mirNhr == nil)) && alHas(mirNhr, tgt))
	isGcCall := ((!alTruthy(isTrap)) &&
		((tgt == nil) || ((!(alHas(strictNoalloc, tgt))) && (!alTruthy(isLocalNogc)))))
	perr := xavAmirCallProvErr(
		op,
		func() any { if (op == 59) { return xavI1(ins) }; return tgt }(),
		st,
		rtTbls,
		fnName,
		idx,
	)
	nhrCerr := xavAmirNhrCallErr(op, tgt, framed, fpm, isTrap, isLocalNogc, rtTbls, fnName, idx)
	if ((rsp > 0) || (!((rsp & 7) == 0))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": unaligned/positive rsp=", alStr(rsp), " at call"))
	} else if ((!alTruthy(framed)) && (!alTruthy(isTrap)) && alTruthy(isLocalNogc) && (!((rsp & 15) == 8))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": unaligned rsp=", alStr(rsp), " at unframed call (need rsp == -8 mod 16)"))
	} else if ((op == 59) && (alLen(fpm) > 0) && (!((alMapGetOr(fpm, 36, 0) & xavBitm(xavI1(ins))) == 0))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": forbidden indirect call-r to local code label"))
	} else if ((op == 9) && (alLen(fpm) > 0) && alTruthy(xavAmirLlblRegP(fpm, xavAmirTrampTargetReg(tgt)))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": forbidden indirect transfer through ", tgt, " to local code label in ", xavRegName(xavAmirTrampTargetReg(tgt))))
	} else if (alTruthy(isTrap) &&
		alEqual(tgt, "rt_unwind_return") &&
		(!(alEqual(xavAmirDeliverErr(st, 1), "")))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": ", xavAmirDeliverErr(st, 1)))
	} else if alTruthy(xavAmirNhrUnsavedDeclP(fpm)) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: call/trap ", func() any { if (tgt == nil) { return "<indirect>" }; return tgt }(), " before declared r12/r13 save"))
	} else if (!(alEqual(nhrCerr, ""))) {
		return alValues(nil, st, nhrCerr)
	} else if ((!alTruthy(isGcCall)) && (!(alEqual(xavAmirFpHdrErr(st, op, tgt, fnName, idx), "")))) {
		return alValues(nil, st, xavAmirFpHdrErr(st, op, tgt, fnName, idx))
	} else if (alTruthy(isTrap) && (!(alEqual(perr, "")))) {
		return alValues(nil, st, perr)
	} else if alTruthy(isTrap) {
		return alValues(true, xavAmirStFin(ins, prevIns, st, sw, l2b, codeLbls, st), nil)
	} else if (alTruthy(isGcCall) && (!(alTruthy(framed) && alTruthy(hasPushi)))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: GC-capable call ", func() any { if (tgt == nil) { return "<indirect>" }; return tgt }(), " without counted frame header"))
	} else if (alTruthy(isGcCall) &&
		(metaNgc > 0) &&
		(nslots < metaNgc) &&
		(!(alTruthy(xavFlagPm(f4, 1024))))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: push-i nslots=", alStr(nslots), " smaller than required GC slots ", alStr(metaNgc)))
	} else if (alTruthy(isGcCall) && (nhi > 0) && (rsp > alWrap((-8 * alWrap((nhi + 2)))))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R4 violation: nslots=", alStr(nhi), " exceeds allocated stack rsp=", alStr(rsp)))
	} else if (alTruthy(isGcCall) &&
		(nhi > 0) &&
		alTruthy(xavAmirRslotsBadP(rslots, framed, hasPushi, nslots, nhi))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R1 violation: raw/uninit value live in GC-root slot at call ", func() any { if (tgt == nil) { return "<indirect>" }; return tgt }()))
	} else if (alTruthy(isGcCall) &&
		(nhi > 0) &&
		((alTruthy(xavFlagPm(f4, 8)) && (xavVkGet(vk, 3) == 2)) ||
			(alTruthy(xavFlagPm(f4, 16)) && (xavVkGet(vk, 14) == 2)) ||
			(alTruthy(xavFlagPm(f4, 32)) && (xavVkGet(vk, 15) == 2)))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R1 violation: raw unboxed value in callee-saved GC root reg at call ", func() any { if (tgt == nil) { return "<indirect>" }; return tgt }()))
	} else if (alTruthy(isGcCall) &&
		alTruthy(xavFlagPm(f4, 1024)) &&
		alTruthy(framed) &&
		(metaNgc > 0) &&
		(!(alEqual(xavAmirFpmUncountedGcErr(fpm, 0, nslots, metaNgc, gcLo), "")))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": ", xavAmirFpmUncountedGcErr(fpm, 0, nslots, metaNgc, gcLo)))
	} else if (!(alEqual(perr, ""))) {
		return alValues(nil, st, perr)
	} else {
		return alValues(true, xavAmirCallPostSt(
			ins,
			prevIns,
			st,
			fnName,
			tgt,
			isGcCall,
			rtTbls,
			l2b,
			codeLbls,
			sw,
			f4,
			soffs1,
			am1,
			b1,
			aux1,
		), nil)
	}
}

// Post-call slot-13 word: a user call marks every caller-saved GPR it may leave behind (`gset`) dead and any other
// call keeps the dead marks of registers it does not return (`gclr`); a multi-value count set or published before
// the call turns bad; `cd.adr` clears clobbered GPRs, `cd.ptr60` clears clobbered GPRs (and `rax` when overwritten)
// and sets bit 0 when `tgt` returns a non-fixnum pointer, and sticky bit 20 / bits 53..55 (`k57..59`) are preserved.
// local
func xavAmirCallDeadCd(cd int64, tgt any, gset int64, gclr int64) int64 {
	wrs := alEqual(tgt, "rt_x64_wr_slow")
	wcall := (gset | gclr)
	c0 := xavCdDead(cd)
	cprev := (c0 & ((gclr ^ 65535) & 65535))
	c1 := func() any { if (alTruthy(xavMvUserCallP(tgt)) || alTruthy(wrs)) { return (cprev | gset) }; return cprev }()
	mv0 := xavCdMv(cd)
	mv1 := func() any {
		if alTruthy(wrs) {
			return mv0
		} else if ((mv0 & 7) >= 2) {
			return (mv0 | 8)
		} else {
			return 0
		}
	}()
	a0 := xavCdAdr(cd)
	a1 := (a0 & ((wcall ^ 65535) & 65535))
	p0 := xavCdPtr60(cd)
	pCl := (p0 & (((wcall | func() any { if alTruthy(xavRtNonfxRetP(tgt)) { return 1 }; return 0 }()) ^ 65535) & 65535))
	p1 := func() any { if (alTruthy(xavCdNp60P(cd)) && alTruthy(xavRtNonfxRetP(tgt))) { return (pCl | 1) }; return pCl }()
	if ((c1 == c0) && (mv1 == mv0) && (a1 == a0) && (p1 == p0)) {
		return cd
	} else {
		return (c1 | (alWrap(alShl(mv1, 16)) | ((cd & 135107988822163456) | (alWrap(alShl(a1, 21)) | alWrap(alShl(p1, 37))))))
	}
}

// True when any callee-saved register remains dirty or still has an unpopped compact save slot at function exit.
// local
func xavAmirCsUnrestoredP(f4 int64, fpm1 XaiFpMap, soffs1 any) bool {
	return ((!((f4 & 448) == 0)) ||
		alTruthy(xavAmirNhrDirtyP(fpm1)) ||
		(!(soffs1 == nil)) ||
		((alLen(fpm1) > 0) && (!(alMapGetOr(fpm1, 39, 0) == 0))))
}

// Shared trap-jump check for `jcc` (`op 5/6`) and `jmp` (`op 7/8`): verifies `rt_unwind_return` delivery,
// declared `r12`/`r13` saves, the frame header word (xav-amir-fp-hdr-err) and `xav-amir-nhr-call-err` in a single
// evaluation. Returns `""` on pass or why.
// local
func xavAmirTrapJmpErr(op int64, tgt any, st XaiAmirSt, framed bool, fpm XaiFpMap, rtTbls any, fnName string, idx int64) string {
	if (alEqual(tgt, "rt_unwind_return") && (!(alEqual(xavAmirDeliverErr(st, 1), "")))) {
		return alCat(fnName, "@", alStr(idx), ": ", xavAmirDeliverErr(st, 1))
	} else if (alTruthy(xavTrapLabelP(tgt)) && alTruthy(xavAmirNhrUnsavedDeclP(fpm))) {
		return alCat(fnName, "@", alStr(idx), ": R4 violation: trap jump ", alStr(tgt), " before declared r12/r13 save")
	} else if (alTruthy(xavTrapLabelP(tgt)) && (!(alEqual(xavAmirFpHdrErr(st, op, tgt, fnName, idx), "")))) {
		return xavAmirFpHdrErr(st, op, tgt, fnName, idx)
	} else if alTruthy(xavTrapLabelP(tgt)) {
		return xavAmirNhrCallErr(op, tgt, framed, fpm, true, nil, rtTbls, fnName, idx)
	} else {
		return ""
	}
}

// Transfer for conditional tail jcc, ret (21), jmp (7/8) and jmp-r (60) R3 checks; every other instruction updates
// the value kinds and raw slots (xav-amir-update-vkind). `wm-fl` packs wmask (0..15), is-jtbl-last (bit 16), mv-cmov-p (bit 17).
// local
func xavAmirStepCtl(ins []any, prevIns any, prevVk int64, prevAux int64, prevNfx int64, st XaiAmirSt, fnName string, idx int64, l2b XaiStrIntMap, codeLbls XaiStrSet, rtTbls any, wmFl int64, f4 int64, soffs1 any, am1 int64, b1 int64, aux1 int64, fpm1 XaiFpMap, cd1 int64, sw int64) any {
	op := alHead(ins)
	rsp := alAt(st, 0)
	nslots := alAt(st, 1)
	flags := alAt(st, 2)
	amask := alAt(st, 3)
	vk := alAt(st, 5)
	rslots := alAt(st, 6)
	aux := alAt(st, 8)
	nfx := alAt(st, 9)
	fpm := alAt(st, 10)
	ubnds := alAt(st, 11)
	um := alAt(st, 12)
	framed := xavFlagPm(flags, 1)
	hasPushi := xavFlagPm(flags, 2)
	rbpSaved := xavFlagPm(flags, 4)
	nhi := func() any { if (xavHi(flags) > nslots) { return xavHi(flags) }; return nslots }()
	wmask := (wmFl & 65535)
	isJtblLast := (!((wmFl & 65536) == 0))
	mvCmovP := (!((wmFl & 131072) == 0))
	jccTerr := func() any { if ((op == 5) || (op == 6)) { return xavAmirTrapJmpErr(op, xavI2(ins), st, framed, fpm, rtTbls, fnName, idx) }; return "" }()
	if (!(alEqual(jccTerr, ""))) {
		return alValues(nil, st, jccTerr)
	} else if (((op == 5) || (op == 6)) &&
		(!(alHas(l2b, xavLblKey(xavI2(ins))))) &&
		(!alTruthy(xavTrapLabelP(xavI2(ins)))) &&
		((!(rsp == 0)) ||
			alTruthy(framed) ||
			alTruthy(rbpSaved) ||
			alTruthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1)) ||
			((alLen(fpm) > 0) && pairp(alMapGetOr(fpm, 35, nil))))) {
		return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: conditional tail jcc to ", alStr(xavI2(ins)), func() any {
			if (!(rsp == 0)) {
				return alCat(" with rsp=", alStr(rsp))
			} else if (alTruthy(framed) || alTruthy(rbpSaved)) {
				return " with unpopped frame"
			} else if alTruthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1)) {
				return " with dirty callee-saved reg"
			} else {
				return " with a catch record still installed"
			}
		}()))
	} else if (((op == 5) || (op == 6)) &&
		(!(alHas(l2b, xavLblKey(xavI2(ins))))) &&
		(!(alEqual(xavAmirCallProvErr(op, xavI2(ins), st, rtTbls, fnName, idx), "")))) {
		return alValues(nil, st, xavAmirCallProvErr(op, xavI2(ins), st, rtTbls, fnName, idx))
	} else if (op == 21) {
		if (!(rsp == 0)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: ret with non-zero rsp=", alStr(rsp)))
		} else if (alTruthy(framed) || alTruthy(rbpSaved)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: ret with unpopped frame"))
		} else if alTruthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: ret with unrestored callee-saved reg"))
		} else if ((alLen(fpm) > 0) && pairp(alMapGetOr(fpm, 35, nil))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: ret with a catch record still installed"))
		} else if (!(alEqual(xavAmirRetProvErr(st, fnName, idx), ""))) {
			return alValues(nil, st, xavAmirRetProvErr(st, fnName, idx))
		} else {
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				rsp,
				nslots,
				f4,
				am1,
				b1,
				vk,
				rslots,
				soffs1,
				aux1,
				nfx,
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else if ((op == 7) || (op == 8)) {
		tgt := xavI1(ins)
		jmpTerr := xavAmirTrapJmpErr(op, tgt, st, framed, fpm, rtTbls, fnName, idx)
		if (!(alEqual(jmpTerr, ""))) {
			return alValues(nil, st, jmpTerr)
		} else if alEqual(tgt, "rt_x64_wr_slow") {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"))
		} else if ((alLen(fpm) > 0) && alTruthy(xavAmirLlblRegP(fpm, xavAmirTrampTargetReg(tgt)))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": forbidden indirect transfer through ", tgt, " to local code label in ", xavRegName(xavAmirTrampTargetReg(tgt))))
		} else if alHas(l2b, xavLblKey(tgt)) {
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				rsp,
				nslots,
				xavFlagClr(f4, 512),
				am1,
				b1,
				vk,
				rslots,
				soffs1,
				aux1,
				nfx,
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		} else if alTruthy(xavTrapLabelP(tgt)) {
			if (!(alEqual(xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx), ""))) {
				return alValues(nil, st, xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx))
			} else {
				return alValues(true, xavAmirMkStf(
					ins,
					prevIns,
					st,
					sw,
					l2b,
					codeLbls,
					rsp,
					nslots,
					xavFlagClr(f4, 512),
					am1,
					b1,
					vk,
					rslots,
					soffs1,
					aux1,
					nfx,
					fpm1,
					ubnds,
					um,
					cd1,
				), nil)
			}
		} else if (!(rsp == 0)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: tail jmp to ", alStr(tgt), " with rsp=", alStr(rsp)))
		} else if (alTruthy(framed) || alTruthy(rbpSaved)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: tail jmp to ", alStr(tgt), " with unpopped frame"))
		} else if alTruthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: tail jmp to ", alStr(tgt), " with dirty callee-saved reg"))
		} else if ((alLen(fpm) > 0) && pairp(alMapGetOr(fpm, 35, nil))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: tail jmp to ", alStr(tgt), " with a catch record still installed"))
		} else if (!(alEqual(xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx), ""))) {
			return alValues(nil, st, xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx))
		} else {
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				rsp,
				nslots,
				f4,
				am1,
				b1,
				vk,
				rslots,
				soffs1,
				aux1,
				nfx,
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else if (op == 60) {
		if alTruthy(isJtblLast) {
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				rsp,
				nslots,
				xavFlagClr(f4, 512),
				am1,
				b1,
				vk,
				rslots,
				soffs1,
				aux1,
				nfx,
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		} else if ((alLen(fpm) > 0) && (!((alMapGetOr(fpm, 36, 0) & xavBitm(xavI1(ins))) == 0))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": forbidden indirect jmp-r to local code label"))
		} else if (!(rsp == 0)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: indirect tail jmp-r with rsp=", alStr(rsp)))
		} else if (alTruthy(framed) || alTruthy(rbpSaved)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: indirect tail jmp-r with unpopped frame"))
		} else if alTruthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: indirect tail jmp-r with dirty callee-saved reg"))
		} else if ((alLen(fpm) > 0) && pairp(alMapGetOr(fpm, 35, nil))) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": R3 violation: indirect tail jmp-r with a catch record still installed"))
		} else if (!(alEqual(xavAmirCallProvErr(op, xavI1(ins), st, rtTbls, fnName, idx), ""))) {
			return alValues(nil, st, xavAmirCallProvErr(op, xavI1(ins), st, rtTbls, fnName, idx))
		} else {
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				rsp,
				nslots,
				f4,
				am1,
				b1,
				vk,
				rslots,
				soffs1,
				aux1,
				nfx,
				fpm1,
				ubnds,
				um,
				cd1,
			), nil)
		}
	} else {
		if (!((wmask & 16) == 0)) {
			return alValues(nil, st, alCat(fnName, "@", alStr(idx), ": unauthorized write to rsp"))
		} else if alTruthy(mvCmovP) {
			d := xavI2(ins)
			s := xavI3(ins)
			nvk := xavVkSet(vk, d, 1)
			nnfx := xavNilmPut(
				xavNfxPut(nfx, d, alOr(xavNfxP(nfx, d), func() any { return xavNfxP(nfx, s) })),
				d,
				alAnd(xavNilmP(nfx, d), func() any { return xavNilmP(nfx, s) }),
			)
			cf0 := xavFpmDelReg(fpm1, d)
			cf1 := func() any { if ((alLen(fpm) > 0) && alHas(fpm, s)) { return alPut(cf0, d, alSym("raw")) }; return cf0 }()
			cf2 := func() any { if ((alLen(fpm) > 0) && alHas(fpm, alWrap((s + 16)))) { return alPut(cf1, alWrap((d + 16)), alSym("raw")) }; return cf1 }()
			cm0 := xavCdDead(cd1)
			cm1 := (cm0 & ((xavBitm(d) ^ 65535) & 65535))
			cm2 := func() any { if ((xavCdDead(alAt(st, 13)) & xavBitm(s)) == 0) { return cm1 }; return (cm1 | xavBitm(d)) }()
			ncd0 := func() any { if (cm2 == cm0) { return cd1 }; return xavCdPack(cm2, xavCdMv(cd1), cd1) }()
			ncd := func() any { if alTruthy(xavAmirAdrRegP(s, amask, aux, fpm, alAt(st, 13))) { return ncd0 }; return xavCdClrAdr(ncd0, xavBitm(d)) }()
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				sw,
				l2b,
				codeLbls,
				rsp,
				nslots,
				xavFlagClr(f4, 512),
				am1,
				b1,
				nvk,
				rslots,
				soffs1,
				aux1,
				nnfx,
				cf2,
				ubnds,
				um,
				ncd,
			), nil)
		} else {
			nvk0, nrslots, nnfx0 := xavAmirUpdateVkind(
	ins,
	prevIns,
	prevVk,
	prevAux,
	prevNfx,
	rsp,
	framed,
	hasPushi,
	nhi,
	amask,
	aux,
	vk,
	rslots,
	nfx,
	codeLbls,
	fpm,
	alAt(st, 13),
)
			nfl := xavFlagClr(f4, 512)
			rawLd := alAnd(
				((op == 2) || (op == 70) || (op == 44) || (op == 187) || (op == 72) || (op == 73) || (op == 74)),
				func() any {
					return xavAmirRawLoadP(ins, st, xavFlagPm(f4, 1024), aux1)
				},
			)
			ldst := func() any { if alTruthy(rawLd) { return xavAmirLoadDst(ins) }; return -1 }()
			nvk := func() any { if alTruthy(rawLd) { return xavVkSet(nvk0, ldst, 2) }; return nvk0 }()
			nnfx1 := xavAmirStepNilm(ins, st, wmask, nnfx0)
			nnfx := func() any { if alTruthy(rawLd) { return xavNilmPut(xavNfxClr(nnfx1, ldst), ldst, nil) }; return nnfx1 }()
			ncd := func() any { if alTruthy(rawLd) { return xavCdClrPtr60(cd1, xavBitm(ldst)) }; return cd1 }()
			return alValues(true, xavAmirMkStf(
				ins,
				prevIns,
				st,
				(sw & -17179869185),
				l2b,
				codeLbls,
				rsp,
				nslots,
				nfl,
				am1,
				b1,
				nvk,
				nrslots,
				soffs1,
				aux1,
				nnfx,
				fpm1,
				ubnds,
				um,
				ncd,
			), nil)
		}
	}
}

// Mark every GPR whose bit is set in `mask` tagged (`1`): on a fixnum-guard edge those registers are proven to hold a
// value with its low 3 bits clear, i.e. a valid fixnum, whatever raw producer (imul by an odd constant, add of a raw
// operand) last wrote them, so R1 may root them and arithmetic on two of them stays tagged.
func xavVkFxMaskLoop(vk int64, mask int64, r int64) int64 {
	if (r >= 16) {
		return vk
	} else {
		return xavVkFxMaskLoop(
			func() any { if ((mask & xavBit(r)) == 0) { return vk }; return xavVkSet(vk, r, 1) }(),
			mask,
			alWrap((r + 1)),
		)
	}
}

// Drop from a fixnum-guard mask the registers R2-03 keeps raw even when their low bits are clear: rsp, rbp, unborrowed
// r12/r13 (`xav-amir-fixed-adr-mask`), frame- and TC-derived copies (`fpm`, field 10), allocation-pointer copies
// (`amask`, field 3), untagged heap-object pointers (`aux >> 32`, field 8), local code labels or exact label addresses
// (fpm keys 36, 37), and extra address-provenance registers (`cd.adr`, slot 13 bits 21..36) of state `st`.
func xavFxVkMask(mask int64, st XaiAmirSt) int64 {
	fpm := alAt(st, 10)
	deny := (xavAmirFixedAdrMask(fpm) | ((alAt(st, 3) & 65535) | ((alShr(alAt(st, 8), 32) & 65535) | (xavCdAdr(alAt(st, 13)) | func() any { if alTruthy(xavFpmBareP(fpm)) { return 0 }; return (alMapGetOr(fpm, 36, 0) | alMapGetOr(fpm, 37, 0)) }()))))
	return xavFxVkMaskLoop((mask & (deny ^ 65535)), fpm, 0)
}

// Clear the bits of `mask` whose register has a frame-pointer or thread-context provenance entry in `fpm`.
func xavFxVkMaskLoop(mask int64, fpm XaiFpMap, r int64) int64 {
	if ((r >= 16) || alTruthy(xavFpmBareP(fpm))) {
		return mask
	} else if ((!((mask & xavBitm(r)) == 0)) && (alHas(fpm, r) || alHas(fpm, alWrap((r + 16))))) {
		return xavFxVkMaskLoop((mask ^ xavBitm(r)), fpm, alWrap((r + 1)))
	} else {
		return xavFxVkMaskLoop(mask, fpm, alWrap((r + 1)))
	}
}

// Set the value-kind of every GPR whose bit is set in `mask` to raw (`2`) after a call or exception clobber.
func xavVkClobberMaskLoop(vk int64, mask int64, r int64) int64 {
	if ((mask == 0) || (r >= 16)) {
		return vk
	} else if ((mask & 1) == 0) {
		return xavVkClobberMaskLoop(vk, alShr(mask, 1), alWrap((r + 1)))
	} else {
		return xavVkClobberMaskLoop(xavVkSet(vk, r, 2), alShr(mask, 1), alWrap((r + 1)))
	}
}

// Return true when `ins` is a multi-value nil-clamping `cmovle` right after `cmp r11, k`
// with proven `gs:[224] == rsp`, `r11 == gs:[216]`, and a tagged fallback operand `src`.
func xavAmirMvCmovOkP(prevIns any, ins []any, mvCntOk bool, vk int64) bool {
	return (alTruthy(mvCntOk) &&
		(!(prevIns == nil)) &&
		(alHead(prevIns) == 10) &&
		(nth(1, prevIns) == 11) &&
		(alHead(ins) == 76) &&
		alEqual(nth(1, ins), "le") &&
		(xavVkGet(vk, nth(3, ins)) == 1) &&
		alTruthy(func() any {
			k := nth(2, prevIns)
			d := nth(2, ins)
			return (((k == 1) && (d == 2)) || ((k == 2) && (d == 1)) || ((k == 3) && (d == 8)))
		}()))
}

// Return true when basic block `[s, e)` ends with `(70 r 224) (22 r 4) (5|6 "ne" lbl)` (`lbl != fall-blk`),
// proving `gs:[224] == rsp` (multi-value return active for this frame) on the fallthrough edge.
func xavAmirFallthroughMvMarkerP(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64) bool {
	return ((alWrap((e - s)) >= 3) &&
		alTruthy(func() any {
			i2 := alAt(imap, alWrap((e - 3)))
			i1 := alAt(imap, alWrap((e - 2)))
			i0 := alAt(imap, alWrap((e - 1)))
			return alAnd(
				(alHead(i2) == 70),
				func() any {
					return alAnd(
						(nth(2, i2) == 224),
						func() any {
							return alAnd(
								(alHead(i1) == 22),
								func() any {
									return alAnd(
										(nth(1, i1) == nth(1, i2)),
										func() any {
											return alAnd(
												(nth(2, i1) == 4),
												func() any {
													return alAnd(
														((alHead(i0) == 5) || (alHead(i0) == 6)),
														func() any {
															return alAnd(
																alEqual(nth(1, i0), "ne"),
																func() any {
																	return func() any {
																		tgt := nth(2, i0)
																		return alOr(
																			xavTrapLabelP(tgt),
																			func() any {
																				return func() any {
																					tk := xavLblKey(tgt)
																					return (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk)))
																				}()
																			},
																		)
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
				},
			)
		}()))
}

// Return true when basic block `[s, e)` ends with `(70 9 208) (10 9 0) (5 "e" "rt_unwind_return")`,
// proving `r9` holds a valid non-null catch-frame pointer on the fallthrough edge.
func xavAmirFallthroughCatchPtrP(imap XaiInstVec, s int64, e int64) bool {
	return ((alWrap((e - s)) >= 3) &&
		alEqual(alAt(imap, alWrap((e - 3))), []any{70, 9, 208}) &&
		alEqual(alAt(imap, alWrap((e - 2))), []any{10, 9, 0}) &&
		alEqual(alAt(imap, alWrap((e - 1))), []any{5, "e", "rt_unwind_return"}))
}

// Return true when `imap[idx..end-1]` matches the exact 20-instruction multi-value `h.catch-ret` arena-unwind block
// that saves MV regs, aligns `rsp`, calls no-GC `rt_arena_unwind_to`, and restores `rsp` and the saved MV regs.
func xavAmirCatchArenaUnwindP(imap XaiInstVec, idx int64, end int64) bool {
	return ((alWrap((idx + 20)) == end) &&
		alEqual(alAt(imap, idx), []any{18, 7}) &&
		alEqual(alAt(imap, alWrap((idx + 1))), []any{18, 2}) &&
		alEqual(alAt(imap, alWrap((idx + 2))), []any{18, 1}) &&
		alEqual(alAt(imap, alWrap((idx + 3))), []any{18, 8}) &&
		alEqual(alAt(imap, alWrap((idx + 4))), []any{18, 9}) &&
		alEqual(alAt(imap, alWrap((idx + 5))), []any{1, 10, 4}) &&
		alEqual(alAt(imap, alWrap((idx + 6))), []any{31, 4, -16}) &&
		alEqual(alAt(imap, alWrap((idx + 7))), []any{18, 10}) &&
		alEqual(alAt(imap, alWrap((idx + 8))), []any{12, 4, 8}) &&
		alEqual(alAt(imap, alWrap((idx + 9))), []any{2, 7, 9, 8}) &&
		alEqual(alAt(imap, alWrap((idx + 10))), []any{1, 6, 9}) &&
		alEqual(alAt(imap, alWrap((idx + 11))), []any{9, "rt_arena_unwind_to"}) &&
		alEqual(alAt(imap, alWrap((idx + 12))), []any{11, 4, 8}) &&
		alEqual(alAt(imap, alWrap((idx + 13))), []any{19, 10}) &&
		alEqual(alAt(imap, alWrap((idx + 14))), []any{1, 4, 10}) &&
		alEqual(alAt(imap, alWrap((idx + 15))), []any{19, 9}) &&
		alEqual(alAt(imap, alWrap((idx + 16))), []any{19, 8}) &&
		alEqual(alAt(imap, alWrap((idx + 17))), []any{19, 1}) &&
		alEqual(alAt(imap, alWrap((idx + 18))), []any{19, 2}) &&
		alEqual(alAt(imap, alWrap((idx + 19))), []any{19, 7}))
}

// Return true when `imap[idx..end-1]` is the exact 11-instruction multi-value `h.catch-ret` unwind tail
// publishing MV count/marker, popping the catch frame, restoring handler `rbp`/`rsp` from `[r9+8]`/`[r9+16]`, and jumping to `[r9+24]`.
func xavAmirCatchRetTailP(imap XaiInstVec, idx int64, end int64) bool {
	return ((alWrap((idx + 11)) == end) &&
		alTruthy(func() any {
			i0 := alAt(imap, idx)
			return (pairp(i0) &&
				(xavListLen(i0) == 3) &&
				alEq(alHead(i0), 4) &&
				alEqual(nth(1, i0), 11) &&
				numberp(nth(2, i0)) &&
				(!(f64p(nth(2, i0)))) &&
				(nth(2, i0) >= 2) &&
				(nth(2, i0) <= 8))
		}()) &&
		alEqual(alAt(imap, alWrap((idx + 1))), []any{71, 216, 11}) &&
		alEqual(alAt(imap, alWrap((idx + 2))), []any{2, 10, 9, 16}) &&
		alEqual(alAt(imap, alWrap((idx + 3))), []any{71, 224, 10}) &&
		alEqual(alAt(imap, alWrap((idx + 4))), []any{2, 10, 9, 0}) &&
		alEqual(alAt(imap, alWrap((idx + 5))), []any{71, 208, 10}) &&
		alEqual(alAt(imap, alWrap((idx + 6))), []any{2, 5, 9, 8}) &&
		alEqual(alAt(imap, alWrap((idx + 7))), []any{2, 4, 9, 16}) &&
		alEqual(alAt(imap, alWrap((idx + 8))), []any{2, 11, 9, 24}) &&
		alEqual(alAt(imap, alWrap((idx + 9))), []any{1, 0, 7}) &&
		alEqual(alAt(imap, alWrap((idx + 10))), []any{60, 11}))
}

// Delete the `'fx` entries among keys `ks` of overflow map `ov`.
func xavRslotsDropFxLoop(ks XaiIntList, ov XaiRslotsOv) XaiRslotsOv {
	if (ks == nil) {
		return ov
	} else if alEq(alGet(ov, alHead(ks)), alSym("fx")) {
		return xavRslotsDropFxLoop(alTail(ks), alDel(ov, alHead(ks)))
	} else {
		return xavRslotsDropFxLoop(alTail(ks), ov)
	}
}

// Raw-slot map without its `'fx` proofs (they become clean, i.e. tagged), for the registration edge of a handler.
func xavRslotsDropFx(rslots XaiRslotsMap) XaiRslotsMap {
	if alEq(rslots, 0) {
		return 0
	} else if numberp(rslots) {
		return xavRsWordDropFx(rslots, rslots, 0)
	} else {
		w0 := alHead(rslots)
		w1 := alHead(alTail(rslots))
		ov := alTail(alTail(rslots))
		nw0 := xavRsWordDropFx(w0, w0, 0)
		nw1 := xavRsWordDropFx(w1, w1, 0)
		nov := func() any { if (alLen(ov) == 0) { return ov }; return xavRslotsDropFxLoop(mapKeys(ov), ov) }()
		if ((nw1 == 0) && (alLen(nov) == 0)) {
			return nw0
		} else {
			return alCons(nw0, alCons(nw1, nov))
		}
	}
}

// Lea-rip entry `(r L rsp)` of register `r` in `lrip`: `r` still holds label L's raw address from an earlier same-block
// `lea-rip` executed at entry_rsp-relative `rsp`, or nil.
func xavAmirLripEnt(lrip []any, r int64) any {
	if (lrip == nil) {
		return nil
	} else if (alHead(alHead(lrip)) == r) {
		return alHead(lrip)
	} else {
		return xavAmirLripEnt(alTail(lrip), r)
	}
}

// Keep the lea-rip provenance entries whose register is outside the write mask `wm`.
func xavAmirLripKill(lrip []any, wm int64, acc []any) []any {
	if (lrip == nil) {
		return reverse(acc)
	} else if ((wm & xavBit(alHead(alHead(lrip)))) == 0) {
		return xavAmirLripKill(alTail(lrip), wm, alCons(alHead(lrip), acc))
	} else {
		return xavAmirLripKill(alTail(lrip), wm, acc)
	}
}

// Advance same-block lea-rip provenance across `ins`, executed at entry_rsp-relative `rsp`: drop every register `ins`
// may write (fail-closed superset, all registers on calls and unknown ops), then record `(15 r L)` as `(r L rsp)`: `r`
// holds label L's raw address (a named label or a numbered local code label), materialized where rsp was `rsp`.
func xavAmirLripStep(ins []any, lrip []any, rsp int64) []any {
	wm := xavGprWriteSuperset(ins)
	kept := func() any { if ((lrip == nil) || (wm == 0)) { return lrip }; return xavAmirLripKill(lrip, wm, nil) }()
	if ((alHead(ins) == 15) && numberp(nth(1, ins)) && (stringp(nth(2, ins)) || numberp(nth(2, ins)))) {
		return alCons([]any{nth(1, ins), nth(2, ins), rsp}, kept)
	} else {
		return kept
	}
}

// Previous instruction handed to the static-object tagging rules and the catch-record handler check: when `ins` tags
// (lea-rm 14 / add-ri 11) or stores (mov-mr 3) a register that still holds a lea-rip raw address from earlier in the
// block (a scheduler or the Rule-5d move commute may slot independent instructions in between), the synthetic adjacent
// `(15 r L rsp)`, whose 4th element is the rsp at that lea-rip (the rsp of the catch edge it emitted); otherwise the
// real previous instruction.
func xavAmirLripPrev(ins []any, prevIns any, lrip []any) any {
	if (lrip == nil) {
		return prevIns
	} else {
		op := alHead(ins)
		r := func() any {
			if (op == 14) {
				return nth(2, ins)
			} else if (op == 11) {
				return nth(1, ins)
			} else if (op == 3) {
				return nth(3, ins)
			} else {
				return -1
			}
		}()
		ent := func() any { if (r < 0) { return nil }; return xavAmirLripEnt(lrip, r) }()
		if (ent == nil) {
			return prevIns
		} else {
			return []any{15, r, nth(1, ent), nth(2, ent)}
		}
	}
}

// Advance `idx` past any leading `(0 lbl)` label pseudo-instructions inside `[idx, end)`.
// local
func xavAmirSkipLbls(imap XaiInstVec, idx int64, end int64) int64 {
	if ((idx < end) && (alHead(alAt(imap, idx)) == 0)) {
		return xavAmirSkipLbls(imap, alWrap((idx + 1)), end)
	} else {
		return idx
	}
}

// True when flag-only `cmp`/`test` `ins` (op 10, 13, 22 or 28) reads r12 or r13 in a mir-nhr function. It must then
// step through xav-amir-nhr-read-err: a chain of such compares and branches rebuilds all 64 bits of a caller's unsaved
// heap register in an untainted register.
// local
func xavAmirNhrFlagReadP(ins []any, op int64, rtTbls any, fnName string) bool {
	return (alTruthy(func() any {
			a := xavI1(ins)
			return alOr(
				alEqual(a, 12),
				func() any {
					return alOr(
						alEqual(a, 13),
						func() any {
							return alAnd(
								((op == 22) || (op == 28)),
								func() any {
									return func() any {
										b := xavI2(ins)
										return (alEqual(b, 12) || alEqual(b, 13))
									}()
								},
							)
						},
					)
				},
			)
		}()) &&
		alTruthy(xavRtInNhrP(rtTbls, fnName)))
}

// Abstractly execute all MIR instructions in basic block `[idx, end)`, also emitting the catch edges of its throw points
// into the handler of the innermost catch record this function installed (xav-amir-throw-edge).
// `next-tail-k` is the MV count (`2..8`) of the block's sole fallthrough `xav-amir-catch-ret-tail-p` successor (or `0`
// when the successor is not an immediate catch-ret unwind tail, rejecting non-tail `xav-amir-catch-arena-unwind-p`).
// `lrip` tracks registers still holding a same-block lea-rip address (see xav-amir-lrip-step); it starts empty per block.
// `jinfo` is `nil` or `(list load-idx tlbl span)` for verified jump-table blocks (enforcing `0 <= idx < span` pre-step).
// `need` bit 0 enables separate `(ubnds, um)` tracking only in functions that contain jump-table, staged-array or
// multi-value count sites, bit 1 the closure CFI words only in functions with a CFI sink (xav-amir-verify-fn), bit 2
// (an r10 reader) the guarded-closure check on every edge back into the entry block (xav-amir-entry-edges-ok-p);
// `jspan-map` bounds every other jump-table load (xav-amir-pre-step-err).
func xavAmirExecBlk(idx int64, end int64, imap XaiInstVec, st XaiAmirSt, fnName string, metaNgc any, isJtbl bool, jinfo any, nextTailK int64, l2b XaiStrIntMap, rtTbls any, codeLbls XaiStrSet, catchEdges XaiEdgeList, prevIns any, prevVk int64, prevAux int64, prevNfx int64, lrip []any, need int64, jspanMap XaiStrIntMap) any {
	if (idx >= end) {
		return alValues(true, st, catchEdges, nil)
	} else if (alTruthy(xavFlagPm(alAt(st, 2), 2048)) &&
		(alWrap((idx + 20)) == end) &&
		alTruthy(xavAmirCatchArenaUnwindP(imap, idx, end)) &&
		alTruthy(func() any {
			rsp := alAt(st, 0)
			fl := alAt(st, 2)
			soffs := alAt(st, 7)
			return alAnd(
				xavFlagPm(fl, 1),
				func() any {
					return alAnd(
						xavFlagPm(fl, 2),
						func() any {
							return ((!(alTruthy(xavFlagPm(fl, 512)))) &&
								(rsp <= -16) &&
								((rsp & 7) == 0) &&
								(!(alTruthy(xavAmirSoffsOverlapP(soffs, alWrap((rsp - 32)), alWrap((rsp + 8)))))))
						},
					)
				},
			)
		}())) {
		if ((alLen(alAt(st, 10)) > 0) &&
			(alHas(alAt(st, 10), 38) || (!(alMapGetOr(alAt(st, 10), 39, 0) == 0)))) {
			return alValues(nil, st, catchEdges, alCat(fnName, "@", alStr(idx), ": R4 violation: h.catch-ret arena-unwind while r12/r13 borrowed"))
		} else if (nextTailK <= 0) {
			return alValues(nil, st, catchEdges, alCat(fnName, "@", alStr(idx), ": h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail"))
		} else {
			derr := xavAmirDeliverErr(st, nextTailK)
			fpm := alAt(st, 10)
			f0 := xavFpmCallClobber(fpm, 2049, 0)
			f1 := xavFpmDelMask(f0, 1088)
			f2 := func() any { if alHas(fpm, 9) { return alPut(f1, 6, alGet(fpm, 9)) }; return f1 }()
			f3 := func() any { if alHas(fpm, 25) { return alPut(f2, 22, alGet(fpm, 25)) }; return f2 }()
			f4 := alPut(f3, 10, xavFpmAddOff(alAt(st, 0), -40))
			nub, num := func() any { if (alAt(st, 12) == 0) { return alValues(alAt(st, 11), 0) }; return xavUbndDelMask(alAt(st, 11), alAt(st, 12), 4039) }()
			nst := xavAmirMkSt(
				alAt(st, 0),
				alAt(st, 1),
				xavFlagClr(alAt(st, 2), 29184),
				((alAt(st, 3) & 53256) | 4096),
				(alAt(st, 4) & 53256),
				xavVkClobberMaskLoop(alAt(st, 5), 3137, 0),
				alAt(st, 6),
				alAt(st, 7),
				xavAmirPackAux(0, (alShr(alAt(st, 8), 16) & 49160), 0),
				(alAt(st, 9) & 62398),
				xavFpmCatchChanged(f4),
				nub,
				num,
				xavCdClrPtr60(alAt(st, 13), 3137),
			)
			nstc := xavAmirStCfi(
				nst,
				((alAt(st, 14) & (17347372908544 ^ -1)) | 205589569),
				((alAt(st, 15) & 4294967295) & (264703943 ^ -1)),
				alAt(st, 16),
			)
			if alEqual(derr, "") {
				return alValues(true, nstc, catchEdges, nil)
			} else {
				return alValues(nil, st, catchEdges, alCat(fnName, "@", alStr(idx), ": ", derr))
			}
		}
	} else if (alTruthy(xavFlagPm(alAt(st, 2), 2048)) &&
		(alWrap((idx + 11)) == end) &&
		alTruthy(xavAmirCatchRetTailP(imap, idx, end)) &&
		alTruthy(func() any {
			rsp := alAt(st, 0)
			fl := alAt(st, 2)
			return alAnd(
				xavFlagPm(fl, 1),
				func() any {
					return alAnd(
						xavFlagPm(fl, 2),
						func() any {
							return ((!(alTruthy(xavFlagPm(fl, 512)))) && (rsp <= 0) && ((rsp & 7) == 0))
						},
					)
				},
			)
		}())) {
		derr := xavAmirDeliverErr(st, xavI2(alAt(imap, idx)))
		if ((alLen(alAt(st, 10)) > 0) &&
			(alHas(alAt(st, 10), 38) || (!(alMapGetOr(alAt(st, 10), 39, 0) == 0)))) {
			return alValues(nil, st, catchEdges, alCat(fnName, "@", alStr(idx), ": R4 violation: h.catch-ret unwind tail while r12/r13 borrowed"))
		} else if (!(alEqual(derr, ""))) {
			return alValues(nil, st, catchEdges, alCat(fnName, "@", alStr(idx), ": ", derr))
		} else {
			tok, tedges, terr := xavAmirThrowEdge(alAt(imap, idx), st, st, true, l2b, fnName, idx, catchEdges)
			if (tok == nil) {
				return alValues(nil, st, catchEdges, terr)
			} else {
				return alValues(true, st, tedges, nil)
			}
		}
	} else {
		ins := alAt(imap, idx)
		op := alHead(ins)
		curVk := alAt(st, 5)
		curAux := alAt(st, 8)
		curNfx := alAt(st, 9)
		if ((!(alTruthy(xavFlagPm(alAt(st, 2), 512)))) &&
			((alAt(st, 13) & 144115188075855872) == 0) &&
			((op == 0) ||
				(op == 75) ||
				(op == 191) ||
				(op == 267) ||
				(((op == 10) || (op == 13) || (op == 22) || (op == 28)) &&
					(!(alTruthy(xavAmirNhrFlagReadP(ins, op, rtTbls, fnName))))) ||
				(((op == 5) || (op == 6)) && alHas(l2b, xavLblKey(xavI2(ins)))) ||
				(((op == 7) || (op == 8)) && alHas(l2b, xavLblKey(xavI1(ins)))))) {
			return xavAmirExecBlk(
				alWrap((idx + 1)),
				end,
				imap,
				st,
				fnName,
				metaNgc,
				isJtbl,
				jinfo,
				nextTailK,
				l2b,
				rtTbls,
				codeLbls,
				catchEdges,
				ins,
				curVk,
				curAux,
				curNfx,
				lrip,
				need,
				jspanMap,
			)
		} else {
			isLast := (idx == alWrap((end - 1)))
			pins := func() any { if (lrip == nil) { return prevIns }; return xavAmirLripPrev(ins, prevIns, lrip) }()
			cfiP := (!((need & 2) == 0))
			jberr := func() any { if (pairp(jinfo) && (idx == alHead(jinfo))) { return xavAmirJtblBoundsErr(ins, st, xavI1(jinfo), xavI2(jinfo), fnName, idx) }; return xavAmirPreStepErr(ins, op, st, imap, lrip, jspanMap, rtTbls, fnName, idx, cfiP) }()
			if (!(alEqual(jberr, ""))) {
				return alValues(nil, st, catchEdges, jberr)
			} else {
				ok, nst, err := xavAmirStepInst(
	ins,
	pins,
	prevVk,
	prevAux,
	prevNfx,
	st,
	fnName,
	idx,
	metaNgc,
	alAnd(isLast, func() any { return isJtbl }),
	l2b,
	rtTbls,
	codeLbls,
	need,
)
				if ((ok == nil) ||
					(!(alEqual(xavAmirPostStepErr(
						ins,
						op,
						st,
						imap,
						fnName,
						idx,
						cfiP,
						alAnd(isLast, func() any { return isJtbl }),
						need,
						rtTbls,
					), "")))) {
					return alValues(nil, st, catchEdges, func() any {
						if (ok == nil) {
							return err
						} else {
							return xavAmirPostStepErr(
								ins,
								op,
								st,
								imap,
								fnName,
								idx,
								cfiP,
								alAnd(isLast, func() any { return isJtbl }),
								need,
								rtTbls,
							)
						}
					}())
				} else {
					tok, ce1, terr := func() any { if alTruthy(xavFpmBareP(alAt(st, 10))) { return alValues(true, catchEdges, "") }; return xavAmirThrowEdge(ins, st, nst, nil, l2b, fnName, idx, catchEdges) }()
					if (tok == nil) {
						return alValues(nil, st, catchEdges, terr)
					} else {
						ce2 := func() any {
							if ((op == 15) && alHas(l2b, xavLblKey(xavI2(ins))) && (alGet(l2b, xavLblKey(xavI2(ins))) > 0)) {
								return alCons(alCons(alGet(l2b, xavLblKey(xavI2(ins))), xavAmirHandlerSt(
									xavAmirStCfiOf(
										xavAmirMkSt(
											alAt(nst, 0),
											alAt(nst, 1),
											alAt(nst, 2),
											alAt(nst, 3),
											alAt(nst, 4),
											alAt(nst, 5),
											xavRslotsDropFx(alAt(nst, 6)),
											alAt(nst, 7),
											alAt(nst, 8),
											alAt(nst, 9),
											alAt(nst, 10),
											alAt(nst, 11),
											alAt(nst, 12),
											alAt(nst, 13),
										),
										nst,
									),
									alAt(st, 0),
									func() any { if (alLen(alAt(st, 10)) == 0) { return nil }; return alMapGetOr(alAt(st, 10), 35, nil) }(),
								)), ce1)
							} else {
								return ce1
							}
						}()
						nlrip := func() any { if ((lrip == nil) && (!(op == 15))) { return nil }; return xavAmirLripStep(ins, lrip, alAt(st, 0)) }()
						return xavAmirExecBlk(
							alWrap((idx + 1)),
							end,
							imap,
							nst,
							fnName,
							metaNgc,
							isJtbl,
							jinfo,
							nextTailK,
							l2b,
							rtTbls,
							codeLbls,
							ce2,
							ins,
							curVk,
							curAux,
							curNfx,
							nlrip,
							need,
							jspanMap,
						)
					}
				}
			}
		}
	}
}

// Check of `ins` at `idx` (state `st` before it) once xav-amir-step-inst accepted it: the closure CFI sink check when
// `cfi-p` (`jtl`: the jump-table dispatch of the block), then, unless `need` bit 3 asks for the run without it
// (xav-amir-wl-run), the stack read guard xav-amir-stack-read-err (`rt-tbls` for the Tier-2 window). "" or why.
// local
func xavAmirPostStepErr(ins []any, op int64, st XaiAmirSt, imap XaiInstVec, fnName string, idx int64, cfiP bool, jtl bool, need int64, rtTbls any) string {
	ce := func() any { if alTruthy(cfiP) { return xavAmirCfiSinkErr(ins, st, jtl) }; return "" }()
	if (!(alEqual(ce, ""))) {
		return alCat(fnName, "@", alStr(idx), ": ", ce)
	} else if (!((need & 8) == 0)) {
		return ""
	} else {
		se := xavAmirStackReadErr(ins, op, st, imap, idx, rtTbls, fnName)
		if (!(alEqual(se, ""))) {
			return alCat(fnName, "@", alStr(idx), ": ", se)
		} else {
			return xavAmirTransferAdrErr(ins, op, st, imap, jtl, rtTbls, fnName, idx)
		}
	}
}

// True when register r still holds a same-block `lea-rip` of a jump table (an `xjtbl_` label).
// local
func xavAmirJtblLripP(lrip []any, r int64) bool {
	ent := xavAmirLripEnt(lrip, r)
	return (pairp(ent) && stringp(nth(1, ent)) && alTruthy(xavAmirUserNsP(nth(1, ent), "xjtbl_")))
}

// Pre-step checks of `ins` outside a verified jump-table dispatch load: any other `(44 dst base idx)` load whose base
// still holds a same-block `lea-rip` of a jump table must index inside that table's span, a rt_tail_guard
// transfer may forward no call-clobbered dead register its tail callee reads (xav-amir-tg-clob-err), a closure body
// is entered only through its own closure or a self transfer keeping its entry r10 (xav-amir-cfi-env-err), rt_alloc_clo
// allocates at least the captured slots its closure body reads (xav-amir-alloc-clo-err), and a decremented fuel store
// has the exact fuel tick shape (xav-amir-fuel-tick-err; a forged value is refused by xav-amir-cfi-sink-err). "" or why.
// Without `cfi-p` (a function with no CFI sink, xav-amir-verify-fn) neither closure check can fire: every transfer to
// rt_alloc_clo is a static CFI sink (xav-inst-needs-cfi-p).
// local
func xavAmirPreStepErr(ins []any, op int64, st XaiAmirSt, imap XaiInstVec, lrip []any, jspanMap XaiStrIntMap, rtTbls any, fnName string, idx int64, cfiP bool) string {
	if ((op == 44) && (!(lrip == nil))) {
		ent := xavAmirLripEnt(lrip, xavI2(ins))
		if (pairp(ent) && stringp(nth(1, ent)) && alTruthy(xavAmirUserNsP(nth(1, ent), "xjtbl_"))) {
			tlbl := nth(1, ent)
			if alHas(jspanMap, tlbl) {
				return xavAmirJtblBoundsErr(ins, st, tlbl, alGet(jspanMap, tlbl), fnName, idx)
			} else {
				return alCat(fnName, "@", alStr(idx), ": jump-table load ", tlbl, " missing jump-table metadata")
			}
		} else {
			return ""
		}
	} else if (((op == 187) || (op == 196) || (op == 197) || (op == 210)) &&
		(!(lrip == nil)) &&
		(alTruthy(xavAmirJtblLripP(lrip, xavI2(ins))) || alTruthy(xavAmirJtblLripP(lrip, xavI3(ins))))) {
		return alCat(fnName, "@", alStr(idx), ": unscaled SIB load from a jump table")
	} else if (((op == 7) || (op == 8) || (op == 9)) &&
		alEqual(xavI1(ins), "rt_tail_guard") &&
		(!(xavCdDead(alAt(st, 13)) == 0)) &&
		(!(alEqual(xavAmirTgClobErr(st, imap, rtTbls, fnName, idx), "")))) {
		return xavAmirTgClobErr(st, imap, rtTbls, fnName, idx)
	} else if (alTruthy(cfiP) && (((op >= 5) && (op <= 9)) || (op == 59) || (op == 60))) {
		ce := xavAmirCfiEnvErr(ins, st, imap, rtTbls, idx, fnName)
		if (!(alEqual(ce, ""))) {
			return alCat(fnName, "@", alStr(idx), ": ", ce)
		} else if (!(alEqual(func() any { if ((op == 5) || (op == 6)) { return xavI2(ins) }; return xavI1(ins) }(), "rt_alloc_clo"))) {
			return ""
		} else {
			ae := xavAmirAllocCloErr(st, imap, idx, rtTbls)
			if alEqual(ae, "") {
				return ""
			} else {
				return alCat(fnName, "@", alStr(idx), ": ", ae)
			}
		}
	} else if ((op == 71) &&
		alEqual(xavI1(ins), 328) &&
		alTruthy(xavCfiHasP(alAt(st, 15), 48, xavI2(ins))) &&
		(!(alEqual(xavAmirFuelTickErr(ins, imap, idx), "")))) {
		return alCat(fnName, "@", alStr(idx), ": ", xavAmirFuelTickErr(ins, imap, idx))
	} else {
		return ""
	}
}

// Merge outgoing MIR abstract states into target blocks and push any block whose entry state widened onto the worklist.
// Propagate outgoing edge states into `in-states` (`!vec` of length `nb + 2`: `0..nb-1` = block states, `nb` = worklist,
// `nb+1` = error string or nil) in O(1) per edge with zero map allocations.
// !unique: inStates: (!vec any), -> (!vec any)
func xavAmirPropEdges(edges XaiEdgeList, inStates []any, nb int64, wl XaiIntList, fnName string) []any {
	if (edges == nil) {
		return alNarrow[[]any](alPut(alPut(inStates, nb, wl), alWrap((nb + 1)), nil))
	} else {
		e := alHead(edges)
		tgt := alHead(e)
		st := alTail(e)
		old := alAt(inStates, tgt)
		if (old == nil) {
			return xavAmirPropEdges(alTail(edges), alPut(inStates, tgt, st), nb, alCons(tgt, wl), fnName)
		} else if alEq(old, st) {
			return xavAmirPropEdges(alTail(edges), inStates, nb, wl, fnName)
		} else {
			ok, mrg := xavAmirStMerge(old, st, fnName, tgt)
			if (ok == nil) {
				return alNarrow[[]any](alPut(alPut(inStates, nb, wl), alWrap((nb + 1)), mrg))
			} else if alTruthy(xavAmirStEqP(old, mrg)) {
				return xavAmirPropEdges(alTail(edges), inStates, nb, wl, fnName)
			} else {
				return xavAmirPropEdges(alTail(edges), alPut(inStates, tgt, mrg), nb, alCons(tgt, wl), fnName)
			}
		}
	}
}

// Recognize AIR switch jump-table dispatch:
//   (15 base "xjtbl_<id>") (44 dst base idx) [<=3 non-dst-writing reloads] (60 dst)
// The table may also sit behind an XAO object prefix (`std_xjtbl_1`, xav-amir-user-ns-p), which xav-amir-block-succs
// then rejects as another unit's table.
// Collects local "xjta_*" and "xjtd_*" blocks defined in THIS function (never cross-function!). The table load must
// be the plain 4-operand form (a displacement would read past the table), and no instruction between it and the
// `jmp dst` may write dst: xav-gpr-write-superset fails closed on calls, call-r and unknown ops (whose GPR write mask
// is 0 in the rw tables), and a syscall or `rep movs` aborts the match outright, so the jump goes through the table
// word the load produced.
func xavAmirJtblFindMov(imap XaiInstVec, startIdx int64, curIdx int64, dstReg int64, rem int64) any {
	if ((curIdx < startIdx) || (rem < 0)) {
		return nil
	} else {
		ins := alAt(imap, curIdx)
		op := alHead(ins)
		if ((op == 44) && (nth(1, ins) == dstReg)) {
			if ((curIdx > startIdx) && (xavListLen(ins) == 4)) {
				i2 := alAt(imap, alWrap((curIdx - 1)))
				if ((alHead(i2) == 15) &&
					(nth(1, i2) == nth(2, ins)) &&
					stringp(nth(2, i2)) &&
					alTruthy(xavAmirUserNsP(nth(2, i2), "xjtbl_"))) {
					return nth(2, i2)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if ((op == 9) ||
			(op == 59) ||
			(op == 53) ||
			(op == 54) ||
			(op == 55) ||
			(op == 243) ||
			(op == 244)) {
			return nil
		} else if (!((xavGprWriteSuperset(ins) & xavBit(dstReg)) == 0)) {
			return nil
		} else {
			return xavAmirJtblFindMov(imap, startIdx, alWrap((curIdx - 1)), dstReg, alWrap((rem - 1)))
		}
	}
}

// Resolve one jump table's emitted .data target label strings into deduplicated local block IDs, failing closed
// if any target is not a defined local label in `l2b`, and recording all claimed target label keys.
func xavAmirResolveJtblTgts(tgts any, tlbl string, l2b XaiStrIntMap, fnName string, bseen XaiIntSet, bids XaiIntList, claimed XaiStrSet) (any, any, any, any) {
	if (tgts == nil) {
		return true, nil, reverse(bids), claimed
	} else {
		tgt := alHead(tgts)
		k := xavLblKey(tgt)
		if (!(alHas(l2b, k))) {
			return nil, alCat(fnName, ": jump table ", tlbl, " references unknown local label ", tgt), nil, claimed
		} else {
			bid := alGet(l2b, k)
			claimed1 := alPut(claimed, k, true)
			if alHas(bseen, bid) {
				return xavAmirResolveJtblTgts(alTail(tgts), tlbl, l2b, fnName, bseen, bids, claimed1)
			} else {
				return xavAmirResolveJtblTgts(
					alTail(tgts),
					tlbl,
					l2b,
					fnName,
					alPut(bseen, bid, true),
					alCons(bid, bids),
					claimed1,
				)
			}
		}
	}
}

// Build the verified `xjtbl_* -> target-block-ids` map and the set of all claimed target labels from a function's
// 6th-element jump-table metadata, rejecting duplicate table entries or unknown targets.
func xavAmirBuildJtblMap(jtbls any, l2b XaiStrIntMap, fnName string, jmap XaiJtblMap, claimed XaiStrSet) (any, any, any, any) {
	if (jtbls == nil) {
		return true, nil, jmap, claimed
	} else {
		jt := alHead(jtbls)
		tlbl := alHead(jt)
		if alHas(jmap, tlbl) {
			return nil, alCat(fnName, ": duplicate jump-table metadata for ", tlbl), jmap, claimed
		} else {
			ok, err, bids, claimed1 := xavAmirResolveJtblTgts(alTail(jt), tlbl, l2b, fnName, map[any]any{}, nil, claimed)
			if (ok == nil) {
				return nil, err, jmap, claimed1
			} else {
				return xavAmirBuildJtblMap(alTail(jtbls), l2b, fnName, alPut(jmap, tlbl, bids), claimed1)
			}
		}
	}
}

// Fail closed if any `xjta_*` or `xjtd_*` label defined in the function is omitted from jump-table metadata.
func xavAmirCheckUnclaimedJtblLbls(llist []any, claimed XaiStrSet, fnName string) any {
	if (llist == nil) {
		return nil
	} else {
		lbl := alHead(llist)
		if (stringp(lbl) &&
			(alTruthy(xavStrStartsWithP(lbl, "xjta_")) || alTruthy(xavStrStartsWithP(lbl, "xjtd_"))) &&
			(!(alHas(claimed, xavLblKey(lbl))))) {
			return alCat(fnName, ": jump-table target label ", lbl, " is unaccounted for in jump-table metadata")
		} else {
			return xavAmirCheckUnclaimedJtblLbls(alTail(llist), claimed, fnName)
		}
	}
}

// Fail closed if any table in jump-table metadata was never reached by a verified `op 60` dispatch in the CFG.
func xavAmirCheckUnreachedJtbls(keys XaiStrList, seenJtbls XaiStrSet, fnName string) any {
	if (keys == nil) {
		return nil
	} else if (!(alHas(seenJtbls, alHead(keys)))) {
		return alCat(fnName, ": jump table ", alHead(keys), " in metadata is never reached by any verified dispatch")
	} else {
		return xavAmirCheckUnreachedJtbls(alTail(keys), seenJtbls, fnName)
	}
}

// Compute CFG successors and verified jump-table load site in a single backward scan.
// Returns `(values succs is-jtbl err disp-tlbl jload-idx)`.
// local
func xavAmirBlockSuccsSite(b int64, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, fnName string, hasJtblMeta bool, jtblMap XaiJtblMap) (any, any, any, any, any) {
	br := alAt(bmap, b)
	s := alHead(br)
	e := alTail(br)
	lastIdx := alWrap((e - 1))
	ins := alAt(imap, lastIdx)
	op := alHead(ins)
	if (op == 60) {
		jlidx, tlbl := xavAmirJtblLoadSite(imap, s, alWrap((lastIdx - 1)), xavI1(ins), 3)
		if ((!(tlbl == nil)) && (!(alTruthy(stringEqAt(tlbl, 0, "xjtbl_"))))) {
			return nil, nil, alCat(fnName, "@", alStr(lastIdx), ": jump-table dispatch through another unit's table ", tlbl), nil, -1
		} else if (!(tlbl == nil)) {
			if alTruthy(hasJtblMeta) {
				if (!(alHas(jtblMap, tlbl))) {
					return nil, nil, alCat(fnName, "@", alStr(lastIdx), ": jump-table dispatch ", tlbl, " missing from jump-table metadata"), nil, -1
				} else {
					js := alGet(jtblMap, tlbl)
					if (js == nil) {
						return nil, nil, alCat(fnName, "@", alStr(lastIdx), ": empty jump-table target list for ", tlbl), nil, -1
					} else {
						return js, true, nil, tlbl, jlidx
					}
				}
			} else {
				return nil, nil, alCat(fnName, "@", alStr(lastIdx), ": jump-table dispatch ", tlbl, " missing jump-table metadata"), nil, -1
			}
		} else {
			return nil, nil, nil, nil, -1
		}
	} else {
		succs, isJtbl, fallErr := xavBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName)
		return succs, isJtbl, fallErr, nil, -1
	}
}

// Compute CFG successors for a MIR basic block, resolving validated `xjtbl_*` jump-table indirect jumps (`op 60`).
// Returns (values succs is-jtbl err disp-tlbl).
func xavAmirBlockSuccs(b int64, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, fnName string, hasJtblMeta bool, jtblMap XaiJtblMap) (any, any, any, any) {
	succs, isJtbl, err, disp, _ := xavAmirBlockSuccsSite(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap)
	return succs, isJtbl, err, disp
}

// Refine each rbp slot offset in `slots` to `'fx` when it currently holds a tagged Alien value (`nil`, `'nfx`, `'nfx-nil`, `'fx`).
// local
func xavAmirRefineFxSlots(slots XaiIntList, rs XaiRslotsMap) XaiRslotsMap {
	if (slots == nil) {
		return rs
	} else {
		off := alHead(slots)
		rtag := xavRsGet(rs, off)
		rs1 := func() any {
			if ((rtag == nil) ||
				alEq(rtag, alSym("nfx")) ||
				alEq(rtag, alSym("nfx-nil")) ||
				alEq(rtag, alSym("fx"))) {
				return xavRsPut(rs, off, alSym("fx"))
			} else {
				return rs
			}
		}()
		return xavAmirRefineFxSlots(alTail(slots), rs1)
	}
}

// Pair MIR CFG successors with outgoing state, refining `aux` fixnum provenance, `nfx`, value kinds and the re-tested frame
// slots `fx-slots` along the fixnum-guard edge (`fx-blk`) and zero-equality edge (`z-blk`), and setting `r9-catch-ptr` (2048)
// / `mv-marker-ok` (4096) along `fall-blk`.
func xavAmirMakeEdgesFx(succs XaiIntList, st XaiAmirSt, fallBlk int64, fxBlk int64, fxMask int64, fxSlot any, zBlk int64, zMask int64, catchFallP bool, mvFallP bool, acc XaiEdgeList) XaiEdgeList {
	if (succs == nil) {
		return acc
	} else {
		sb := alHead(succs)
		doFx1 := ((!(fxMask == 0)) && (sb == fxBlk))
		doZ := ((!(zMask == 0)) && (sb == zBlk))
		doFx := alOr(doFx1, func() any { return doZ })
		doSl0 := ((fxMask == 0) && (sb == fxBlk) && (!(fxSlot == nil)))
		em := (func() any { if alTruthy(doFx1) { return fxMask }; return 0 }() | func() any { if alTruthy(doZ) { return zMask }; return 0 }())
		doCp := alAnd(catchFallP, func() any { return (sb == fallBlk) })
		doMv := alAnd(mvFallP, func() any { return (sb == fallBlk) })
		est := func() any {
			if (alTruthy(doFx) || alTruthy(doSl0) || alTruthy(doCp) || alTruthy(doMv)) {
				fl0 := alAt(st, 2)
				fl1 := func() any { if alTruthy(doCp) { return xavFlagSet(fl0, 2048) }; return fl0 }()
				nfl := func() any { if alTruthy(doMv) { return xavFlagSet(fl1, 4096) }; return fl1 }()
				aux := alAt(st, 8)
				fvm := func() any { if alTruthy(doFx) { return xavFxVkMask(em, st) }; return 0 }()
				nfxm := ((fvm ^ 65535) & 65535)
				naux := func() any {
					if alTruthy(doFx) {
						return xavAmirPackAux(
							(aux & 65535),
							((alShr(aux, 16) & 65535) | fvm),
							((alShr(aux, 32) & 65535) & nfxm),
						)
					} else {
						return aux
					}
				}()
				doRsl := alAnd(
					alOr(alAnd(doFx1, func() any { return (!(fvm == 0)) }), func() any { return doSl0 }),
					func() any {
						return alAnd((!(fxSlot == nil)), func() any { return xavFlagPm(fl0, 1) })
					},
				)
				nnfx0 := func() any { if alTruthy(doFx) { return xavNfxClrMask(alAt(st, 9), fvm) }; return alAt(st, 9) }()
				nnfx := func() any {
					if alTruthy(doRsl) {
						return xavNilsmClrSlots(
							func() any { if pairp(fxSlot) { return fxSlot }; return []any{fxSlot} }(),
							nnfx0,
						)
					} else {
						return nnfx0
					}
				}()
				nvk := func() any { if alTruthy(doFx) { return xavVkFxMaskLoop(alAt(st, 5), fvm, 0) }; return alAt(st, 5) }()
				nrs := func() any {
					if alTruthy(doRsl) {
						return xavAmirRefineFxSlots(
							func() any { if pairp(fxSlot) { return fxSlot }; return []any{fxSlot} }(),
							alAt(st, 6),
						)
					} else {
						return alAt(st, 6)
					}
				}()
				ncd0 := func() any {
					cd := alAt(st, 13)
					if (alTruthy(doMv) && (!((cd & 262) == 0))) {
						return (cd & (262 ^ -1))
					} else {
						return cd
					}
				}()
				ncd := func() any { if alTruthy(doFx) { return xavCdClrPtr60(ncd0, fvm) }; return ncd0 }()
				return xavAmirStCfiOf(
					xavAmirMkSt(
						alAt(st, 0),
						alAt(st, 1),
						nfl,
						alAt(st, 3),
						alAt(st, 4),
						nvk,
						nrs,
						alAt(st, 7),
						naux,
						nnfx,
						alAt(st, 10),
						alAt(st, 11),
						alAt(st, 12),
						ncd,
					),
					st,
				)
			} else {
				return st
			}
		}()
		return xavAmirMakeEdgesFx(
			alTail(succs),
			st,
			fallBlk,
			fxBlk,
			fxMask,
			fxSlot,
			zBlk,
			zMask,
			catchFallP,
			mvFallP,
			alCons(alCons(sb, est), acc),
		)
	}
}

// Clear a nil-only `nfx` bit (`cd.np60` set, `nfx(r)` set, `cd.ptr60(r)` clear) on edge `nn-blk` where `r != 7` is proven.
// Sound because every non-nil non-fixnum producer sets `cd.ptr60` under `np60`, except on registers of address
// provenance (an `adr` register stepped by `add/sub/or/xor r, 0` or `lea d, [b+0]` drops ptr60 but keeps nfx, and a
// copy into rsp/rbp leaves cd unchanged); those are raw anyway, and the R2-03 deny filter (xav-fx-vk-mask) keeps the
// refinement off them so the argument holds locally rather than through that invariant.
// local
func xavAmirClearNonnilEdges(edges XaiEdgeList, nnBlk int64, r int64, acc XaiEdgeList) XaiEdgeList {
	if (edges == nil) {
		return reverse(acc)
	} else {
		e := alHead(edges)
		sb := alHead(e)
		st := alTail(e)
		cd := alAt(st, 13)
		nfx := alAt(st, 9)
		if ((sb == nnBlk) &&
			alTruthy(xavCdNp60P(cd)) &&
			alTruthy(xavNfxP(nfx, r)) &&
			((xavCdPtr60(cd) & xavBitm(r)) == 0) &&
			(!(xavFxVkMask(xavBitm(r), st) == 0))) {
			st1 := xavAmirStCfiOf(
				xavAmirMkSt(
					alAt(st, 0),
					alAt(st, 1),
					alAt(st, 2),
					alAt(st, 3),
					alAt(st, 4),
					alAt(st, 5),
					alAt(st, 6),
					alAt(st, 7),
					alAt(st, 8),
					xavNilmPut(xavNfxClr(nfx, r), r, nil),
					alAt(st, 10),
					alAt(st, 11),
					alAt(st, 12),
					cd,
				),
				st,
			)
			return xavAmirClearNonnilEdges(alTail(edges), nnBlk, r, alCons(alCons(sb, st1), acc))
		} else {
			return xavAmirClearNonnilEdges(alTail(edges), nnBlk, r, alCons(e, acc))
		}
	}
}

// Target block of the zero edge of a catch-chain emptiness test ending block `[s, e)` (`cmp r, 0` or `test r, r`,
// then `je`/`jne` between two local blocks) when `r` holds exactly gs:[208] ('ctop) in `st`, else -1.
func xavAmirCemptyBlk(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64, st XaiAmirSt) int64 {
	i0 := alWrap((e - 1))
	fpm := alAt(st, 10)
	if ((alLen(fpm) == 0) || (i0 < alWrap((s + 1)))) {
		return -1
	} else {
		ins0 := alAt(imap, i0)
		ins1 := alAt(imap, alWrap((i0 - 1)))
		op0 := alHead(ins0)
		op1 := alHead(ins1)
		r := func() any {
			if ((op1 == 28) && numberp(xavI1(ins1)) && alEqual(xavI1(ins1), xavI2(ins1))) {
				return xavI1(ins1)
			} else if ((op1 == 10) && numberp(xavI1(ins1)) && alEqual(xavI2(ins1), 0)) {
				return xavI1(ins1)
			} else {
				return -1
			}
		}()
		if ((r < 0) ||
			(r >= 16) ||
			(!((op0 == 5) || (op0 == 6))) ||
			(!(alEq(xavFpmTcKind(fpm, r), alSym("ctop"))))) {
			return -1
		} else {
			cc := xavI1(ins0)
			tgt := xavI2(ins0)
			tk := xavLblKey(tgt)
			if alEqual(cc, "ne") {
				if (alTruthy(xavTrapLabelP(tgt)) || (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk)))) {
					return fallBlk
				} else {
					return -1
				}
			} else if (alEqual(cc, "e") && alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk))) {
				return alNarrow[int64](alGet(l2b, tk))
			} else {
				return -1
			}
		}
	}
}

// Target block of the non-zero edge of the catch-chain emptiness test given already-computed `ce-blk`, else -1.
// local
func xavAmirCnonemptyBlkFrom(imap XaiInstVec, e int64, l2b XaiStrIntMap, fallBlk int64, ceBlk int64) int64 {
	if (ceBlk < 0) {
		return -1
	} else {
		i0 := alAt(imap, alWrap((e - 1)))
		tk := xavLblKey(xavI2(i0))
		if alEqual(xavI1(i0), "e") {
			return fallBlk
		} else if alHas(l2b, tk) {
			return alNarrow[int64](alGet(l2b, tk))
		} else {
			return -1
		}
	}
}

// Target block of the in-bounds edge of the h.catch.enter depth check ending block `[s, e)` (`cmp slot, lim` with
// `slot` exactly the free 'cslot and `lim` exactly `tcb + 63392`), else -1.
func xavAmirCboundBlk(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64, st XaiAmirSt) int64 {
	fpm := alAt(st, 10)
	if ((alLen(fpm) == 0) || (alWrap((e - s)) < 2)) {
		return -1
	} else {
		i1 := alAt(imap, alWrap((e - 2)))
		i0 := alAt(imap, alWrap((e - 1)))
		if (!(alEq(alHead(i1), 22) &&
			(alEq(alHead(i0), 5) || alEq(alHead(i0), 6)) &&
			alEq(xavFpmTcKind(fpm, xavI1(i1)), alSym("cslot")) &&
			alEqual(xavFpmTcProv(fpm, xavI2(i1)), alCons(alSym("tcb"), 63392)))) {
			return -1
		} else {
			cc := xavI1(i0)
			tk := xavLblKey(xavI2(i0))
			tb := func() any { if alHas(l2b, tk) { return alGet(l2b, tk) }; return -1 }()
			if (tb == fallBlk) {
				return -1
			} else if alEqual(cc, "ae") {
				return fallBlk
			} else if (alEqual(cc, "b") && (tb >= 0)) {
				return tb
			} else {
				return -1
			}
		}
	}
}

// `fpm` with each catch-chain fact `(key . value)` of `facts` set (see xav-fpm-drop-catch-facts).
func xavFpmPutFacts(fpm XaiFpMap, facts []any) XaiFpMap {
	if (facts == nil) {
		return fpm
	} else {
		return xavFpmPutFacts(alPut(fpm, alHead(alHead(facts)), alTail(alHead(facts))), alTail(facts))
	}
}

// Mark the edges of `edges` that enter block `cb` with the catch-chain facts `facts`.
func xavAmirMarkFacts(edges XaiEdgeList, cb int64, facts []any, acc XaiEdgeList) XaiEdgeList {
	if (edges == nil) {
		return reverse(acc)
	} else {
		ed := alHead(edges)
		st := alTail(ed)
		ned := func() any {
			if (alHead(ed) == cb) {
				return alCons(alHead(ed), xavAmirStCfiOf(
					xavAmirMkSt(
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
						xavFpmPutFacts(alAt(st, 10), facts),
						alAt(st, 11),
						alAt(st, 12),
						alAt(st, 13),
					),
					st,
				))
			} else {
				return ed
			}
		}()
		return xavAmirMarkFacts(alTail(edges), cb, facts, alCons(ned, acc))
	}
}

// Compute static per-block CFG, jump-table, and branch-guard facts once per block so worklist revisits reuse them in O(1).
// Returns `(values ok desc-or-err)`.
// local
func xavAmirBlkDesc(b int64, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, fnName string, hasJtblMeta bool, jtblMap XaiJtblMap, jspanMap XaiStrIntMap, eqM map[any]any, needUbnd bool) (any, any) {
	br := alAt(bmap, b)
	s := alHead(br)
	e := alTail(br)
	nb1 := alWrap((b + 1))
	succs, isJtbl, fallErr, dispTlbl, jlidx := xavAmirBlockSuccsSite(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap)
	if (!(fallErr == nil)) {
		return nil, fallErr
	} else {
		jinfo := func() any { if alTruthy(isJtbl) { return func() any { if ((dispTlbl == nil) || (!(alHas(jspanMap, dispTlbl))) || (jlidx < 0)) { return alSym("jtbl-err") }; return []any{jlidx, dispTlbl, alGet(jspanMap, dispTlbl)} }() }; return nil }()
		nextTailK := func() any {
			if ((nb1 < nb) && alEqual(succs, []any{nb1})) {
				nbr := alAt(bmap, nb1)
				ns := xavAmirSkipLbls(imap, alHead(nbr), alTail(nbr))
				if alTruthy(xavAmirCatchRetTailP(imap, ns, alTail(nbr))) {
					return xavI2(alAt(imap, ns))
				} else {
					return 0
				}
			} else {
				return 0
			}
		}()
		if alEq(jinfo, alSym("jtbl-err")) {
			return nil, alCat(fnName, ": jump-table dispatch ", alStr(dispTlbl), " failed bounds-site match")
		} else {
			fxBlk, fxMask, zBlk, zMask, fxSlots := func() any {
	pre := func() any { if (alLen(eqM) == 0) { return nil }; return alGet(eqM, b) }()
	gb, gm := xavFxGuardEdge(
	imap,
	s,
	e,
	l2b,
	nb1,
	func() any { if pairp(pre) { return nth(0, pre) }; return nil }(),
)
	zb, zm := xavZeroGuardEdge(
	imap,
	s,
	e,
	l2b,
	nb1,
	func() any { if pairp(pre) { return nth(0, pre) }; return nil }(),
)
	if (gb >= 0) {
		return alValues(gb, gm, zb, zm, xavFxGuardSlot(imap, s, e))
	} else {
		ib, im := xavImplGuardEdge(
	imap,
	s,
	e,
	l2b,
	nb1,
	func() any { if pairp(pre) { return nth(1, pre) }; return nil }(),
)
		if (ib >= 0) {
			return alValues(ib, im, zb, zm, xavFxGuardSlot(imap, s, e))
		} else {
			fb, fsl := xavFxFlagSlotEdge(imap, s, e, l2b, nb1)
			if (fb >= 0) {
				return alValues(fb, 0, zb, zm, fsl)
			} else {
				return alValues(zb, zm, -1, 0, func() any { if (zb < 0) { return nil }; return xavFxGuardSlot(imap, s, e) }())
			}
		}
	}
}()
			ubBlk, ubReg, ubLim, ubCopy := func() any { if alTruthy(needUbnd) { return xavUbndBranchEdge(imap, s, e, l2b, nb1) }; return alValues(-1, -1, 0, -1) }()
			nnBlk, nnReg := xavNonnilGuardEdge(imap, s, e, l2b, nb1)
			return true, []any{
				s,
				e,
				succs,
				isJtbl,
				dispTlbl,
				jinfo,
				nextTailK,
				fxBlk,
				fxMask,
				zBlk,
				zMask,
				fxSlots,
				ubBlk,
				ubReg,
				ubLim,
				xavAmirFallthroughCatchPtrP(imap, s, e),
				xavAmirFallthroughMvMarkerP(imap, s, e, l2b, nb1),
				func() any {
					pre := func() any { if (alLen(eqM) == 0) { return nil }; return alGet(eqM, b) }()
					return xavAmirCloGuardInfo(
						imap,
						s,
						e,
						l2b,
						nb1,
						func() any { if pairp(pre) { return nth(0, pre) }; return nil }(),
						func() any { if pairp(pre) { return nth(2, pre) }; return map[any]any{} }(),
					)
				}(),
				ubCopy,
				nnBlk,
				nnReg,
			}
		}
	}
}

// Worklist fixed-point verifier for one lowered x86-64 AIR MIR function, checking CFG safety, R1-R4 GC/ABI invariants,
// fixnum edges, jump-table bounds, catch-ret unwinds, and catch edges with per-block static fact caching.
// !unique: inStates: (!vec any), bcache: (!vec any)
func xavAmirWlLoop(wl XaiIntList, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, inStates []any, fnName string, metaNgc any, rtTbls any, codeLbls XaiStrSet, hasJtblMeta bool, jtblMap XaiJtblMap, jspanMap XaiStrIntMap, seenJtbls XaiStrSet, steps int64, eqM map[any]any, need int64, bcache []any) any {
	if (wl == nil) {
		if alTruthy(hasJtblMeta) {
			uerr := xavAmirCheckUnreachedJtbls(mapKeys(jtblMap), seenJtbls, fnName)
			if (uerr == nil) {
				return alValues(true, "OK")
			} else {
				return alValues(nil, uerr)
			}
		} else {
			return alValues(true, "OK")
		}
	} else if (steps <= 0) {
		return alValues(nil, alCat(fnName, ": AIR MIR CFG verifier exceeded iteration bound"))
	} else {
		b := alHead(wl)
		rem := alTail(wl)
		cached := alAt(bcache, b)
		okD, desc := func() any {
	if (!(cached == nil)) {
		return alValues(true, cached)
	} else {
		return xavAmirBlkDesc(
			b,
			nb,
			bmap,
			imap,
			llist,
			l2b,
			fnName,
			hasJtblMeta,
			jtblMap,
			jspanMap,
			eqM,
			(!((need & 1) == 0)),
		)
	}
}()
		if (okD == nil) {
			return alValues(nil, desc)
		} else {
			var bcache2 []any = func() any { if (!(cached == nil)) { return bcache }; return alPut(bcache, b, desc) }() // !unique
			s := alAt(desc, 0)
			e := alAt(desc, 1)
			succs := alAt(desc, 2)
			isJtbl := alAt(desc, 3)
			dispTlbl := alAt(desc, 4)
			seen2 := func() any { if (dispTlbl == nil) { return seenJtbls }; return alPut(seenJtbls, dispTlbl, true) }()
			okB, outSt, cedges, errB := xavAmirExecBlk(
	s,
	e,
	imap,
	alAt(inStates, b),
	fnName,
	metaNgc,
	isJtbl,
	alAt(desc, 5),
	alAt(desc, 6),
	l2b,
	rtTbls,
	codeLbls,
	nil,
	nil,
	0,
	0,
	0,
	nil,
	need,
	jspanMap,
)
			if (okB == nil) {
				return alValues(nil, errB)
			} else {
				nb1 := alWrap((b + 1))
				fxEdges0 := xavAmirMakeEdgesFx(
					succs,
					outSt,
					nb1,
					alAt(desc, 7),
					alAt(desc, 8),
					alAt(desc, 11),
					alAt(desc, 9),
					alAt(desc, 10),
					alAt(desc, 15),
					alAt(desc, 16),
					nil,
				)
				fxEdges := func() any { if (alAt(desc, 19) < 0) { return fxEdges0 }; return xavAmirClearNonnilEdges(fxEdges0, alAt(desc, 19), alAt(desc, 20), nil) }()
				ubBlk := alAt(desc, 12)
				ubEdges1 := func() any { if (ubBlk < 0) { return fxEdges }; return xavUbndMarkEdges(fxEdges, ubBlk, alAt(desc, 13), alAt(desc, 14), nil) }()
				ubEdges0 := func() any { if ((ubBlk < 0) || (alAt(desc, 18) < 0)) { return ubEdges1 }; return xavUbndMarkEdges(ubEdges1, ubBlk, alAt(desc, 18), alAt(desc, 14), nil) }()
				ubEdges2 := func() any { if (alAt(desc, 17) == nil) { return ubEdges0 }; return xavAmirMarkCloEdges(ubEdges0, alAt(desc, 17), nil) }()
				ubEdges := func() any {
					hpBlk, hpReg, hpD := xavAmirHpProveEdge(imap, s, e, l2b, nb1, alAt(outSt, 10))
					if (hpBlk < 0) {
						return ubEdges2
					} else {
						return xavAmirMarkHpEdges(ubEdges2, hpBlk, hpReg, hpD, nil)
					}
				}()
				nzEdges := func() any {
					nzBlk, nzM := xavNzGuardEdge(
					imap,
					s,
					e,
					l2b,
					nb1,
					func() any {
						pre := func() any { if (alLen(eqM) == 0) { return nil }; return alGet(eqM, b) }()
						if pairp(pre) {
							return nth(0, pre)
						} else {
							return nil
						}
					}(),
				)
					if (nzBlk < 0) {
						return ubEdges
					} else {
						return xavAmirMarkNzEdges(ubEdges, nzBlk, nzM, nil)
					}
				}()
				allEdges := func() any {
					if alTruthy(xavFpmBareP(alAt(outSt, 10))) {
						if (cedges == nil) {
							return nzEdges
						} else {
							return xavAppendFast(nzEdges, cedges)
						}
					} else {
						ceBlk := xavAmirCemptyBlk(imap, s, e, l2b, nb1, outSt)
						cnBlk := xavAmirCnonemptyBlkFrom(imap, e, l2b, nb1, ceBlk)
						cbBlk := xavAmirCboundBlk(imap, s, e, l2b, nb1, outSt)
						ce0 := func() any {
							if (ceBlk < 0) {
								return nzEdges
							} else {
								return xavAmirMarkFacts(
									nzEdges,
									ceBlk,
									[]any{alCons(32, alSym("cempty")), alCons(34, alSym("cbound"))},
									nil,
								)
							}
						}()
						ce1 := func() any { if (cnBlk < 0) { return ce0 }; return xavAmirMarkFacts(ce0, cnBlk, []any{alCons(32, alSym("cnonempty"))}, nil) }()
						ce2 := func() any { if (cbBlk < 0) { return ce1 }; return xavAmirMarkFacts(ce1, cbBlk, []any{alCons(34, alSym("cbound"))}, nil) }()
						if (cedges == nil) {
							return ce2
						} else {
							return xavAppendFast(ce2, cedges)
						}
					}
				}()
				ee := func() any { if ((need & 4) == 0) { return "" }; return xavAmirEntryEdgesErr(allEdges) }()
				if (!(alEqual(ee, ""))) {
					return alValues(nil, alCat(fnName, "@", alStr(alWrap((e - 1))), ": ", ee))
				} else {
					var is2 []any = xavAmirPropEdges(allEdges, inStates, nb, rem, fnName) // !unique
					errP := alAt(is2, alWrap((nb + 1)))
					if (!(errP == nil)) {
						return alValues(nil, errP)
					} else {
						wl2 := alAt(is2, nb)
						return xavAmirWlLoop(
							wl2,
							nb,
							bmap,
							imap,
							llist,
							l2b,
							is2,
							fnName,
							metaNgc,
							rtTbls,
							codeLbls,
							hasJtblMeta,
							jtblMap,
							jspanMap,
							seen2,
							alWrap((steps - 1)),
							eqM,
							need,
							bcache2,
						)
					}
				}
			}
		}
	}
}

// Check entry stack guard covering `min-frame` bytes: fast 3-instruction `gs:[504]` guard for frames <= 4096 B,
// or the 7-instruction frame-sized guard (or 4-instruction huge-frame trap) with verified size and skip target.
func xavAmirHasGuardP(insts []any, minFrame any) bool {
	if (insts == nil) {
		return nil
	} else if (pairp(alTail(insts)) &&
		pairp(alTail(alTail(insts))) &&
		alEqual(alHead(insts), []any{70, 11, 504}) &&
		(((minFrame <= 4096) &&
				alEqual(nth(1, insts), []any{22, 4, 11}) &&
				alEqual(nth(2, insts), []any{5, "be", "rt_sb_stack_err"})) ||
			(alEqual(nth(1, insts), []any{28, 11, 11}) &&
				pairp(nth(2, insts)) &&
				alEqual(alHead(nth(2, insts)), 5) &&
				alEqual(nth(1, nth(2, insts)), "e") &&
				pairp(alTail(alTail(alTail(insts)))) &&
				alTruthy(func() any {
					lok := nth(2, nth(2, insts))
					r3 := alTail(alTail(alTail(insts)))
					return alOr(
						(alEqual(alHead(r3), []any{7, "rt_sb_stack_err"}) &&
							pairp(alTail(r3)) &&
							alEqual(nth(1, r3), []any{0, lok})),
						func() any {
							return alAnd(
								pairp(alTail(r3)),
								func() any {
									return alAnd(
										pairp(alTail(alTail(r3))),
										func() any {
											return alAnd(
												pairp(alTail(alTail(alTail(r3)))),
												func() any {
													return alAnd(
														pairp(alTail(alTail(alTail(alTail(r3))))),
														func() any {
															return alAnd(
																pairp(alHead(r3)),
																func() any {
																	return alAnd(
																		alEqual(alHead(alHead(r3)), 11),
																		func() any {
																			return alAnd(
																				alEqual(nth(1, alHead(r3)), 11),
																				func() any {
																					return alAnd(
																						func() any {
																							imm := nth(2, alHead(r3))
																							return (numberp(imm) && (!f64p(imm)) && (imm > 4096) && (imm >= minFrame))
																						}(),
																						func() any {
																							return (alEqual(nth(1, r3), []any{5, "b", "rt_sb_stack_err"}) &&
																								alEqual(nth(2, r3), []any{22, 4, 11}) &&
																								alEqual(nth(3, r3), []any{5, "be", "rt_sb_stack_err"}) &&
																								alEqual(nth(4, r3), []any{0, lok}))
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
				}())))) {
		return true
	} else {
		return xavAmirHasGuardP(alTail(insts), minFrame)
	}
}

// Analysis 1 checks of one MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])`: its own entry
// label first, the entry stack guard, and every instruction's structure, operand and label bounds. nil or the error.
// local
func xavAmirFnBoundsErr(fent any, ll any, fnEntries XaiStrSet, codeLbls XaiStrSet, strictP bool, bopts any) any {
	flen := func() any { if pairp(fent) { return xavListLen(fent) }; return -1 }()
	if (!((flen == 5) || (flen == 6))) {
		return "malformed AIR MIR function entry"
	} else {
		fnName := alStr(nth(0, fent))
		totBytes := nth(2, fent)
		insts := nth(4, fent)
		reqFrame := func() any { if (numberp(totBytes) && (!f64p(totBytes)) && (totBytes > 0)) { return (totBytes + 16) }; return 0 }()
		if ((!pairp(insts)) ||
			(!pairp(alHead(insts))) ||
			(!(alEq(alHead(alHead(insts)), 0))) ||
			(!pairp(alTail(alHead(insts)))) ||
			(!(alEqual(xavLblKey(xavI1(alHead(insts))), xavLblKey(fnName))))) {
			return alCat(fnName, ": AIR MIR function must start with (0 fn-lbl)")
		} else if ((nth(3, fent) == nil) && (!(alTruthy(xavAmirHasGuardP(insts, reqFrame))))) {
			return alCat(fnName, ": missing entry stack guard (gs:[504])")
		} else {
			berr := xavAmirCheckBoundsLoop(
				insts,
				0,
				fnName,
				func() any { if (ll == nil) { return map[any]any{} }; return ll }(),
				fnEntries,
				codeLbls,
				strictP,
				bopts,
			)
			if (!(berr == nil)) {
				return berr
			} else if alTruthy(xavBoptsFpxP(bopts)) {
				return nil
			} else {
				return xavAmirFpxGuardErr(
					insts,
					fnName,
					func() any { if (flen == 6) { return nth(5, fent) }; return nil }(),
				)
			}
		}
	}
}

// Worklist verification of one function body from its entry state `in0` (xav-amir-wl-loop; `has-jt` with the jump-table
// maps): (values ok msg). A rejected body runs once more with `need` bit 3, which turns the stack read guard
// (xav-amir-stack-read-err) off, and that run's error is the one reported when it has one: the guard only rejects
// bodies every other rule accepts, so it never changes another rule's diagnostic (rt-tbls slot 17 runs only that
// second pass, xav-amir-mir-fail-msg). The block-visit budget grows with
// the block count `nb` (64 visits per block over a base of 40000), as the unwritten-byte sets (fpm key 40) of a large
// frame can widen a block's entry state many times (a 22,255-instruction -O2 function needs 53,049 visits).
// Allocate fresh `!vec` state table of size `nb + 2` seeded with entry state `st0` at block 0.
// local
// !unique: -> (!vec any)
func xavAmirInitInVec(nb int64, st0 XaiAmirSt) []any {
	var v []any = vecMake(alWrap((nb + 2)), nil) // !unique
	return alNarrow[[]any](alPut(v, 0, st0))
}

// Run the MIR CFG worklist verifier for one function, retrying without the stack-read guard to preserve diagnostic priority.
// local
func xavAmirWlRun(nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, st0 XaiAmirSt, fnName string, metaNgc any, rtTbls any, codeLbls XaiStrSet, hasJt bool, jtblMap XaiJtblMap, jspanMap XaiStrIntMap, eqM map[any]any, need int64) (any, any) {
	fuel := alWrap((40000 + alWrap((64 * nb))))
	ok, msg := xavAmirWlLoop(
	[]any{0},
	nb,
	bmap,
	imap,
	llist,
	l2b,
	xavAmirInitInVec(nb, st0),
	fnName,
	metaNgc,
	rtTbls,
	codeLbls,
	hasJt,
	jtblMap,
	jspanMap,
	map[any]any{},
	fuel,
	eqM,
	func() any { if alTruthy(xavRtTbl(rtTbls, 17, nil)) { return (need | 8) }; return need }(),
	vecMake(nb, nil),
)
	if alTruthy(ok) {
		return true, msg
	} else {
		ok2, msg2 := xavAmirWlLoop(
	[]any{0},
	nb,
	bmap,
	imap,
	llist,
	l2b,
	xavAmirInitInVec(nb, st0),
	fnName,
	metaNgc,
	rtTbls,
	codeLbls,
	hasJt,
	jtblMap,
	jspanMap,
	map[any]any{},
	fuel,
	eqM,
	(need | 8),
	vecMake(nb, nil),
)
		return nil, func() any { if alTruthy(ok2) { return msg }; return msg2 }()
	}
}

// Verify one AIR-lowered x86-64 MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])` that already
// passed the module-wide Analysis 1 pre-pass (xav-amir-fn-bounds-err in xav-amir-compute-interproc). A function
// that reads r10 on entry with no verified producer of its environment (xav-env-ungrounded, rt-tbls slot 11 value t)
// or that materializes a refused static closure record (xav-sclo-roots, slot 11 value its diagnostic) is rejected
// once its body verifies (a body error is reported first). The closure CFI words are tracked only when the function has a CFI sink: a static one
// (xav-inst-needs-cfi-p) or a direct transfer into an r10-reading closure body (rt-tbls slot 10); any other function
// runs with the fail-closed constant CFI slots of xav-amir-mk-st, which no check consults. A tracked function starts
// with r10 a guarded closure, and an r10 reader with the EN mark that it is the very closure it was entered with
// (xav-cfe-en-p; only a reader's self transfers consult it).
// Populate per-function cached slots `18..21` (`in-mir-nhr`, `in-raw-mv`, `t2-in-b`, `in-mir-ipra`) on a 23-slot vec `rt-tbls` (slot 22 = `fn-fxret`).
// local
func xavAmirFnRtTbls(rtTbls any, fnName string) []any {
	mnhr := xavRtTbl(rtTbls, 5, nil)
	inNhr := ((!(mnhr == nil)) && alHas(mnhr, fnName))
	rm := xavRtTbl(rtTbls, 16, nil)
	inRm := ((!(rm == nil)) && alHas(rm, fnName))
	t2m := xavRtTbl(rtTbls, 15, nil)
	t2b := func() any { if ((!(t2m == nil)) && alHas(t2m, fnName)) { return alGet(t2m, fnName) }; return 0 }()
	mip := xavRtTbl(rtTbls, 13, nil)
	inIp := ((!(mip == nil)) && alHas(mip, fnName))
	fxr := xavRtTbl(rtTbls, 22, nil)
	if (vecp(rtTbls) && (alLen(rtTbls) >= 22)) {
		return []any{
			alAt(rtTbls, 0),
			alAt(rtTbls, 1),
			alAt(rtTbls, 2),
			alAt(rtTbls, 3),
			alAt(rtTbls, 4),
			mnhr,
			alAt(rtTbls, 6),
			alAt(rtTbls, 7),
			alAt(rtTbls, 8),
			alAt(rtTbls, 9),
			alAt(rtTbls, 10),
			alAt(rtTbls, 11),
			alAt(rtTbls, 12),
			mip,
			alAt(rtTbls, 14),
			t2m,
			rm,
			alAt(rtTbls, 17),
			inNhr,
			inRm,
			t2b,
			inIp,
			fxr,
		}
	} else {
		return []any{
			xavRtTbl(rtTbls, 0, map[any]any{}),
			xavRtTbl(rtTbls, 1, map[any]any{}),
			xavRtTbl(rtTbls, 2, map[any]any{}),
			xavRtTbl(rtTbls, 3, map[any]any{}),
			xavRtTbl(rtTbls, 4, map[any]any{}),
			mnhr,
			xavRtTbl(rtTbls, 6, nil),
			xavRtTbl(rtTbls, 7, nil),
			xavRtTbl(rtTbls, 8, nil),
			xavRtTbl(rtTbls, 9, nil),
			xavRtTbl(rtTbls, 10, nil),
			xavRtTbl(rtTbls, 11, nil),
			xavRtTbl(rtTbls, 12, nil),
			mip,
			xavRtTbl(rtTbls, 14, nil),
			t2m,
			rm,
			xavRtTbl(rtTbls, 17, nil),
			inNhr,
			inRm,
			t2b,
			inIp,
			fxr,
		}
	}
}

// Verify one x86-64 AIR MIR function entry (stack balance, R1-R4, jump tables, CFI, and closure-environment roots).
func xavAmirVerifyFn(fent any, fnEntries XaiStrSet, rtTbls any, codeLbls XaiStrSet) (any, any, any) {
	flen := func() any { if pairp(fent) { return xavListLen(fent) }; return -1 }()
	if (!((flen == 5) || (flen == 6))) {
		return nil, "malformed AIR MIR function entry", 0
	} else {
		fnName := alStr(nth(0, fent))
		metaNgc := nth(1, fent)
		ftbls := xavAmirFnRtTbls(rtTbls, fnName)
		icache := alAt(ftbls, 9)
		idxRes := func() any { if ((!(icache == nil)) && alHas(icache, fnName)) { return alGet(icache, fnName) }; return xavIndexFn(nth(4, fent)) }()
		n := nth(0, idxRes)
		imap := nth(1, idxRes)
		bmap := nth(2, idxRes)
		nb := nth(3, idxRes)
		l2b := nth(4, idxRes)
		llist := nth(5, idxRes)
		needPtr60 := nth(7, idxRes)
		cd0 := func() any { if alTruthy(needPtr60) { return 72057594037927936 }; return 0 }()
		cfiP := alOr(
			(!(nth(8, idxRes) == nil)),
			func() any {
				return func() any {
					ec := alAt(ftbls, 10)
					return ((!(ec == nil)) && alHas(ec, fnName))
				}()
			},
		)
		rootV := func() any {
			er := alAt(ftbls, 11)
			if (er == nil) {
				return nil
			} else {
				return alMapGetOr(er, fnName, nil)
			}
		}()
		readerP := xavAmirEnvReaderP(fnName, ftbls)
		need := ((func() any { if alTruthy(nth(6, idxRes)) { return 1 }; return 0 }() | func() any { if alTruthy(cfiP) { return 2 }; return 0 }()) | func() any { if alTruthy(readerP) { return 4 }; return 0 }())
		am0 := func() any { if alTruthy(alAt(ftbls, 18)) { return 0 }; return 4096 }()
		in0 := func() any {
			if alTruthy(cfiP) {
				return xavAmirStCfie(
					xavAmirMkSt(0, 0, 0, am0, 0, 1515543125, 0, nil, 0, 0, map[any]any{}, map[any]any{}, 0, cd0),
					2049,
					1024,
					nil,
					func() any { if alTruthy(readerP) { return 4294967296 }; return 0 }(),
				)
			} else {
				return xavAmirMkSt(0, 0, 0, am0, 0, 1515543125, 0, nil, 0, 0, map[any]any{}, map[any]any{}, 0, cd0)
			}
		}()
		vok, vmsg, vn := func() any {
	if (flen == 6) {
		jok, jerr, jtblMap, claimed := xavAmirBuildJtblMap(nth(5, fent), l2b, fnName, map[any]any{}, map[any]any{})
		if (jok == nil) {
			return alValues(nil, jerr, n)
		} else {
			cerr := xavAmirCheckUnclaimedJtblLbls(llist, claimed, fnName)
			jspanMap := xavAmirBuildJspanMap(nth(5, fent), map[any]any{})
			if (!(cerr == nil)) {
				return alValues(nil, cerr, n)
			} else {
				ok, msg := xavAmirWlRun(
	nb,
	bmap,
	imap,
	llist,
	l2b,
	in0,
	fnName,
	metaNgc,
	ftbls,
	codeLbls,
	true,
	jtblMap,
	jspanMap,
	xavAmirCopyEq(n, nb, bmap, imap, llist, l2b, fnName, true, jtblMap),
	need,
)
				if alTruthy(ok) {
					return alValues(true, "OK", n)
				} else {
					return alValues(nil, msg, n)
				}
			}
		}
	} else {
		ok, msg := xavAmirWlRun(
	nb,
	bmap,
	imap,
	llist,
	l2b,
	in0,
	fnName,
	metaNgc,
	ftbls,
	codeLbls,
	nil,
	map[any]any{},
	map[any]any{},
	xavAmirCopyEq(n, nb, bmap, imap, llist, l2b, fnName, nil, map[any]any{}),
	need,
)
		if alTruthy(ok) {
			return alValues(true, "OK", n)
		} else {
			return alValues(nil, msg, n)
		}
	}
}()
		if ((!alTruthy(vok)) || (rootV == nil)) {
			return vok, vmsg, vn
		} else if stringp(rootV) {
			return nil, alCat(fnName, rootV), vn
		} else if alTruthy(xavEnvExtEntryP(fnName)) {
			return nil, alCat(fnName, ": externally callable entry reads r10 as its closure environment on entry;", " another unit can enter it without a verified environment"), vn
		} else if alEq(rootV, alSym("wp-top")) {
			return nil, alCat(fnName, ": top-level function reads r10 as its closure environment on entry;", " the host enters it through its static closure record"), vn
		} else {
			return nil, alCat(fnName, ": root entrypoint reads r10 as its closure environment on entry, but no verified", " caller in this dump passes it one (no function that does not read r10 itself reaches it", " through direct transfers or entry addresses)"), vn
		}
	}
}

// Record the jump-table metadata names of `jtbls` (function `fname`) in `owners`: (values owners err), err the first
// table name already defined by any function.
func xavAmirDupJtblNames(jtbls any, fname string, owners XaiStrStrMap) any {
	if (!pairp(jtbls)) {
		return alValues(owners, nil)
	} else if (!(pairp(alHead(jtbls)) && stringp(alHead(alHead(jtbls))))) {
		return xavAmirDupJtblNames(alTail(jtbls), fname, owners)
	} else {
		k := alHead(alHead(jtbls))
		if alHas(owners, k) {
			return alValues(owners, alCat(fname, ": jump table ", k, " already defined by ", alGet(owners, k)))
		} else {
			return xavAmirDupJtblNames(alTail(jtbls), fname, alPut(owners, k, alCat("table of ", fname)))
		}
	}
}

// Fold xav-amir-dup-jtbl-names over every function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`.
func xavAmirDupJtblFns(fents []any, owners XaiStrStrMap) (any, any) {
	if (!pairp(fents)) {
		return owners, nil
	} else {
		fe := alHead(fents)
		if (pairp(fe) && (xavListLen(fe) == 6)) {
			o1, err := xavAmirDupJtblNames(nth(5, fe), alStr(nth(0, fe)), owners)
			if (err == nil) {
				return xavAmirDupJtblFns(alTail(fents), o1)
			} else {
				return o1, err
			}
		} else {
			return xavAmirDupJtblFns(alTail(fents), owners)
		}
	}
}

// Build the set of all defined function entry labels in a MIR dump so direct call/tailcall targets can be validated.
func xavAmirCollectEntries(fents []any, m XaiStrSet) XaiStrSet {
	if (fents == nil) {
		return m
	} else {
		fe := alHead(fents)
		nm := func() any { if pairp(fe) { return alStr(nth(0, fe)) }; return nil }()
		return xavAmirCollectEntries(
			alTail(fents),
			func() any { if (nm == nil) { return m }; return alPut(m, xavLblKey(nm), true) }(),
		)
	}
}

// Verify every lowered x86-64 MIR function in a module dump, accumulating total function and instruction counts.
func xavAmirVerifyFnsLoop(fents []any, fnEntries XaiStrSet, rtTbls any, codeLbls XaiStrSet, nf int64, ni int64) (any, any, any, any) {
	if (fents == nil) {
		return true, "OK", nf, ni
	} else {
		ok, msg, cnt := xavAmirVerifyFn(alHead(fents), fnEntries, rtTbls, codeLbls)
		if (ok == nil) {
			return nil, msg, nf, ni
		} else {
			return xavAmirVerifyFnsLoop(
				alTail(fents),
				fnEntries,
				rtTbls,
				codeLbls,
				alWrap((nf + 1)),
				alWrap((ni + cnt)),
			)
		}
	}
}

// Analysis 0 (shape) fused with the label pre-passes in ONE traversal of the instruction stream `insts` of function
// `fname` (each pass over the parsed dump is memory-bound, so one walk replaces four): every IR instruction must be a
// proper list headed by a fixnum opcode in 0..242, checked before any later pass reads an operand, so a malformed dump
// (empty instruction, non-numeric or BigInt opcode, vector, dotted stream) is rejected with a diagnostic instead of
// crashing. Each label `(0 lbl)` joins the dump's code labels `code-lbls`, the label owners `owners` (a string or
// numeric label some function already defines, in its stream or as a metadata jump table, is `dup-err`, the first
// one) and, as a well-formed 2-element label, the function's local labels `ll`. Returns
// (values shape-err code-lbls owners dup-err ll).
// local
func xavAmirPreInsts(insts any, idx int64, fname string, codeLbls XaiStrSet, owners XaiStrStrMap, dupErr any, ll XaiStrSet) any {
	if (insts == nil) {
		return alValues(nil, codeLbls, owners, dupErr, ll)
	} else if (!pairp(insts)) {
		return alValues(alCat(fname, ": instruction stream is not a proper list"), codeLbls, owners, dupErr, ll)
	} else {
		ins := alHead(insts)
		alen := func() any { if pairp(ins) { return xavListLen(ins) }; return -1 }()
		if (!((alen > 0) && numberp(alHead(ins)) && (alHead(ins) >= 0) && (alHead(ins) <= 272))) {
			return alValues(alCat(fname, "@", alStr(idx), ": malformed IR instruction (expected a proper list headed by an opcode 0..272): ", alStr(ins)), codeLbls, owners, dupErr, ll)
		} else if ((!(alEq(alHead(ins), 0))) || (alen < 2)) {
			return xavAmirPreInsts(alTail(insts), alWrap((idx + 1)), fname, codeLbls, owners, dupErr, ll)
		} else {
			l := xavI1(ins)
			k := xavLblKey(l)
			named := (stringp(l) || numberp(l))
			dup1 := func() any {
				if (!(dupErr == nil)) {
					return dupErr
				} else if (alTruthy(named) && alHas(owners, k)) {
					return alCat(fname, ": duplicate label definition ", alStr(l), " (already defined by ", alGet(owners, k), ")")
				} else {
					return nil
				}
			}()
			return xavAmirPreInsts(
				alTail(insts),
				alWrap((idx + 1)),
				fname,
				alPut(codeLbls, k, true),
				func() any { if (alTruthy(named) && (dup1 == nil)) { return alPut(owners, k, fname) }; return owners }(),
				dup1,
				func() any { if ((alen == 2) && alTruthy(xavLblOperandOkP(l))) { return alPut(ll, k, true) }; return ll }(),
			)
		}
	}
}

// True when `xs` is a proper list of label strings.
func xavAmirJtblStrsOkP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (!stringp(alHead(xs))) {
		return nil
	} else {
		return xavAmirJtblStrsOkP(alTail(xs))
	}
}

// Structural check of the optional 6th element `(jtbls)` on an AIR MIR function entry: nil or a proper list of
// `(jtbl-lbl tgt1 ...)` entries where `jtbl-lbl` starts with `xjtbl_` and every target is a string.
func xavAmirJtblsShapeErr(jtbls any, fnName string) any {
	if (jtbls == nil) {
		return nil
	} else if (!pairp(jtbls)) {
		return alCat(fnName, ": malformed AIR MIR jump-table metadata (expected proper list)")
	} else {
		jt := alHead(jtbls)
		if (pairp(jt) &&
			(xavListLen(jt) >= 2) &&
			stringp(alHead(jt)) &&
			alTruthy(xavStrStartsWithP(alHead(jt), "xjtbl_")) &&
			alTruthy(xavAmirJtblStrsOkP(alTail(jt)))) {
			return xavAmirJtblsShapeErr(alTail(jtbls), fnName)
		} else {
			return alCat(fnName, ": malformed AIR MIR jump-table entry: ", alStr(jt))
		}
	}
}

// Shape check (meta-ngc in 0..2147483647, then every instruction, then the jump-table metadata) and label pre-passes
// (xav-amir-pre-insts) over every 5- or 6-element function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`, so a
// BigInt/string field can never reach the fixnum-only pre-passes or step pass; every named entry's own label joins
// `code-lbls`. Returns (values shape-err code-lbls dup-err llmaps), `llmaps` the local label maps in entry order (nil
// for a malformed entry); after a shape error the other results are not used.
// local
func xavAmirPreFns(fents any, codeLbls XaiStrSet, owners XaiStrStrMap, dupErr any, lls []any) (any, any, any, any) {
	if (!pairp(fents)) {
		return nil, codeLbls, dupErr, reverse(lls)
	} else {
		fe := alHead(fents)
		flen := func() any { if pairp(fe) { return xavListLen(fe) }; return -1 }()
		cl0 := func() any { if (pairp(fe) && (!(nth(0, fe) == nil))) { return alPut(codeLbls, xavLblKey(alStr(nth(0, fe))), true) }; return codeLbls }()
		if (!((flen == 5) || (flen == 6))) {
			return xavAmirPreFns(alTail(fents), cl0, owners, dupErr, alCons(nil, lls))
		} else {
			ngc := nth(1, fe)
			fname := alStr(nth(0, fe))
			if (!(numberp(ngc) && (ngc >= 0) && (ngc <= 2147483647))) {
				return alCat(fname, ": malformed AIR MIR function entry (meta-ngc must be an integer 0..2147483647): ", alStr(ngc)), cl0, dupErr, nil
			} else {
				ie, cl1, own1, dup1, ll := xavAmirPreInsts(nth(4, fe), 0, fname, cl0, owners, dupErr, map[any]any{})
				je := func() any { if ((ie == nil) && (flen == 6)) { return xavAmirJtblsShapeErr(nth(5, fe), fname) }; return nil }()
				if ((!(ie == nil)) || (!(je == nil))) {
					return func() any { if (ie == nil) { return je }; return ie }(), cl1, dup1, nil
				} else {
					return xavAmirPreFns(alTail(fents), cl1, own1, dup1, alCons(ll, lls))
				}
			}
		}
	}
}

// Structural pre-check of an (xa-air-mir-dump[-v2] mode air-h air-l mir-fns [rt-air]) form before any pass reads it,
// fused with the MIR label pre-passes (xav-amir-pre-fns): (values shape-err code-lbls dup-err llmaps), shape-err nil or
// the diagnostic for a wrong element count (5, or 6 for `-v2`), a `-v2` entry without its evidence element, or a
// malformed MIR function entry / instruction stream, dup-err nil or the first label
// defined twice (xav-amir-dup-jtbl-fns records every metadata jump table first; a dotted function list, which
// xav-verify-air-form-rt rejects before any duplicate is reported, skips it). Every label of a dump must name
// exactly one place: the direct ELF assembler keeps one label table for the whole program and lets a later definition
// silently overwrite an earlier one (xa-lbl-put), so a label defined twice would send direct calls, jumps and table
// words to code this verifier only checked elsewhere or never.
func xavAmirDumpPre(form any) any {
	if (!(alTruthy(xavMirDumpLenOkP(xavMirDumpRootOf(form, "x64"), form)))) {
		return alValues("malformed xa-air-mir-dump (expected 5 elements, or 6 for -v2)", map[any]any{}, nil, nil)
	} else if ((nth(2, form) == nil) && (nth(3, form) == nil) && (nth(4, form) == nil)) {
		return alValues("empty xa-air-mir-dump (no AIR or MIR input)", map[any]any{}, nil, nil)
	} else if (!(xavMirDumpFormEvErr(form, "x64") == nil)) {
		return alValues(alCat("[", alStr(nth(1, form)), " MIR] ", alStr(xavMirDumpFormEvErr(form, "x64"))), map[any]any{}, nil, nil)
	} else {
		owners0, jerr := func() any { if (xavListLen(nth(4, form)) < 0) { return alValues(map[any]any{}, nil) }; return xavAmirDupJtblFns(xavMirDumpStripEvFns(nth(4, form)), map[any]any{}) }()
		e, codeLbls, dupErr, llmaps := xavAmirPreFns(xavMirDumpStripEvFns(nth(4, form)), map[any]any{}, owners0, jerr, nil)
		return alValues(func() any { if (e == nil) { return nil }; return alCat("[", alStr(nth(1, form)), " MIR] ", e) }(), codeLbls, dupErr, llmaps)
	}
}

// Verify either an (air-module ...) OR a full (xa-air-mir-dump[-v2] ...) using pre-built runtime tables.
func xavVerifyAirFormRt(form any, rtTbls any) any {
	if (!pairp(form)) {
		return alValues(nil, "AIR dump root must be a list", 0, 0, 0)
	} else if alEqual(xavAirId(alHead(form)), "air-module") {
		ok, msg, nf := xavAirVerifyMod(form)
		return alValues(ok, msg, nf, 0, 0)
	} else if (pairp(xavMirDumpRootOf(form, "x64")) && (xavListLen(form) == 6)) {
		return alValues(nil, "rt-air-v1 requires linked-image verification with --image", 0, 0, 0)
	} else if pairp(xavMirDumpRootOf(form, "x64")) {
		serr, codeLbls, dupErr, llmaps := xavAmirDumpPre(form)
		if (!(serr == nil)) {
			return alValues(nil, serr, 0, 0, 0)
		} else {
			mode := nth(1, form)
			hmod := nth(2, form)
			lmod := nth(3, form)
			mirFns := xavMirDumpStripEvFns(nth(4, form))
			okH, msgH, nfH := func() any { if (hmod == nil) { return alValues(true, "OK", 0) }; return xavAirVerifyModOpts(hmod, (mirFns == nil)) }()
			if (okH == nil) {
				return alValues(nil, alCat("[", alStr(mode), " AIR-H] ", msgH), 0, 0, 0)
			} else {
				okL, msgL, nfL := func() any { if (lmod == nil) { return alValues(true, "OK", 0) }; return xavAirVerifyModOpts(lmod, (mirFns == nil)) }()
				if (okL == nil) {
					return alValues(nil, alCat("[", alStr(mode), " AIR-L] ", msgL), nfH, 0, 0)
				} else if ((!(mirFns == nil)) && (xavListLen(mirFns) < 0)) {
					return alValues(nil, alCat("[", alStr(mode), " MIR] malformed mir-fns list (dotted tail)"), alWrap((nfH + nfL)), 0, 0)
				} else {
					fnEntries := xavAmirCollectEntries(mirFns, map[any]any{})
					strictP := xavRtStrictUnprivP(rtTbls)
					bopts := (func() any { if alTruthy(xavRtImageFpxP(rtTbls)) { return 1 }; return 0 }() | func() any { if alTruthy(xavRtAllowPrivIsaP(rtTbls)) { return 2 }; return 0 }())
					d4aErr := func() any { if ((!alTruthy(strictP)) && ((!(hmod == nil)) || (!(lmod == nil)))) { return xavAmirCheckUnprivD4aFns(mirFns) }; return nil }()
					if (!(d4aErr == nil)) {
						return alValues(nil, alCat("[", alStr(mode), " MIR] ", d4aErr), alWrap((nfH + nfL)), 0, 0)
					} else {
						bErr, fnAmasks, fnMvmin, icache, envCallers, envRoots, envExt := func() any { if ((mirFns == nil) || (!(dupErr == nil))) { return alValues(nil, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}) }; return xavAmirComputeInterproc(mirFns, llmaps, []any{fnEntries, codeLbls, strictP, bopts}) }()
						fnMvmin1 := func() any { if ((!(mirFns == nil)) && (dupErr == nil) && (bErr == nil)) { return xavT2SeedRawMvMvmin(nth(4, form), lmod, fnMvmin, icache) }; return fnMvmin }()
						mirNhr := func() any { if ((!(mirFns == nil)) && (dupErr == nil) && (bErr == nil)) { return xavAmirComputeNhrSet(mirFns, xavRtTbl(rtTbls, 0, map[any]any{}), icache) }; return map[any]any{} }()
						mirIpra := func() any { if ((!(mirFns == nil)) && (dupErr == nil) && (bErr == nil)) { return xavAmirComputeIpra(mirFns, mirNhr, icache) }; return map[any]any{} }()
						fnFxret := func() any { if ((!(mirFns == nil)) && (dupErr == nil) && (bErr == nil)) { return xavAmirComputeFxret(mirFns, icache) }; return map[any]any{} }()
						dumpNoTc := func() any { if ((!(mirFns == nil)) && (dupErr == nil) && (bErr == nil)) { return xavAmirDumpNoTcP(mirFns) }; return nil }()
						tbls := []any{
							xavRtTbl(rtTbls, 0, map[any]any{}),
							xavRtTbl(rtTbls, 1, map[any]any{}),
							xavRtTbl(rtTbls, 2, map[any]any{}),
							xavRtTbl(rtTbls, 3, map[any]any{}),
							xavRtTbl(rtTbls, 4, map[any]any{}),
							mirNhr,
							strictP,
							fnAmasks,
							fnMvmin1,
							icache,
							envCallers,
							envRoots,
							envExt,
							mirIpra,
							dumpNoTc,
							xavT2InBytesMap(nth(4, form), lmod, map[any]any{}),
							xavT2RawMvSet(nth(4, form), lmod),
							nil,
							nil,
							nil,
							0,
							nil,
							fnFxret,
						}
						okM, msgM, mFns, mInsts := func() any {
	if (mirFns == nil) {
		return alValues(true, "OK", 0, 0)
	} else if (!(dupErr == nil)) {
		return alValues(nil, dupErr, 0, 0)
	} else if (!(bErr == nil)) {
		return alValues(nil, bErr, 0, 0)
	} else {
		return xavAmirVerifyFnsLoop(mirFns, fnEntries, tbls, codeLbls, 0, 0)
	}
}()
						if (okM == nil) {
							return alValues(nil, func() any { if ((!(dupErr == nil)) || (!(bErr == nil))) { return alCat("[", alStr(mode), " MIR] ", msgM) }; return xavAmirMirFailMsg(mirFns, fnEntries, tbls, codeLbls, form, lmod, alStr(mode), msgM) }(), alWrap((nfH + nfL)), mFns, mInsts)
						} else {
							v2P := alEqual(nth(1, xavMirDumpRootOf(form, "x64")), 2)
							okT2, msgT2 := xavX64Tier2VerifyMod(nth(4, form), lmod, v2P)
							if (okT2 == nil) {
								return alValues(nil, alCat("[", alStr(mode), " MIR-T2] ", msgT2), alWrap((nfH + nfL)), mFns, mInsts)
							} else {
								return alValues(true, "OK", alWrap((nfH + nfL)), mFns, mInsts)
							}
						}
					}
				}
			}
		}
	} else {
		return alValues(nil, alCat("unknown AIR dump head: ", alStr(alHead(form))), 0, 0, 0)
	}
}

// The error to report when the x86-64 MIR functions `mir-fns` of dump `form` failed verification with `tbls` and `msg`
// (`mode` tags it): the Tier-2 evidence error (xav-x64-tier2-verify-mod over `lmod`) when the functions verify with the
// stack read guard off (rt-tbls slot 17) and that evidence fails, as the guard only rejects what every other rule
// accepts and so must not hide a Tier-2 diagnostic; else `msg` itself as an MIR error.
// local
func xavAmirMirFailMsg(mirFns any, fnEntries any, tbls any, codeLbls any, form any, lmod any, mode string, msg string) string {
	okG, _, _, _ := xavAmirVerifyFnsLoop(
	mirFns,
	fnEntries,
	func() any { if vecp(tbls) { return alPut(tbls, 17, true) }; return append(tbls, []any{true}) }(),
	codeLbls,
	0,
	0,
)
	if (!alTruthy(okG)) {
		return alCat("[", mode, " MIR] ", msg)
	} else {
		okT2, msgT2 := xavX64Tier2VerifyMod(nth(4, form), lmod, alEqual(nth(1, xavMirDumpRootOf(form, "x64")), 2))
		if alTruthy(okT2) {
			return alCat("[", mode, " MIR] ", msg)
		} else {
			return alCat("[", mode, " MIR-T2] ", msgT2)
		}
	}
}

// Verify the parsed forms of one dump file: exactly one dump form, since a trailing form would never be verified.
func xavVerifyAirFormsRt(forms []any, rtTbls any, what string) (bool, string, int64, int64, int64) {
	if (forms == nil) {
		return nil, alCat("empty AIR file: ", what), 0, 0, 0
	} else if (!(alTail(forms) == nil)) {
		return nil, alCat("unexpected top-level forms after the AIR dump in ", what), 0, 0, 0
	} else {
		return xavVerifyAirFormRt(alHead(forms), rtTbls)
	}
}

// Read, parse (pure `try-parse-lisp`), and verify an `.airdump` S-expression file using pre-built runtime tables.
// !caps: (!fs-ro !try)
func xavVerifyAirFileRt(airPath string, rtTbls any) (bool, string, int64, int64, int64) {
	if (!alTruthy(xavFileExistsP(airPath))) {
		return nil, alCat("AIR file not found: ", airPath), 0, 0, 0
	} else {
		rf := xaTry(
			func() string {
				return readFile(airPath)
			},
		)
		if (!(vecp(rf) && alEq(alAt(rf, 0), alSym("ok")))) {
			return nil, alCat("AIR parse error in ", airPath, ": ", alStr(alAt(rf, 1))), 0, 0, 0
		} else {
			pr := tryParseLisp(alAt(rf, 1))
			if (!(vecp(pr) && alEq(alAt(pr, 0), alSym("ok")))) {
				return nil, alCat("AIR parse error in ", airPath, ": ", alStr(alAt(pr, 1))), 0, 0, 0
			} else {
				return xavVerifyAirFormsRt(alAt(pr, 1), rtTbls, airPath)
			}
		}
	}
}

// Dump `-O2` AIR-H/AIR-L/MIR (running GC slot counts, xa-be-x64-gcd) for one source and verify it with pre-built
// runtime tables, like xav-verify-lisp-air-rt.
// !caps: (!fs-ro !exec !try)
func xavVerifyLispAirO2Rt(comp string, lispPath string, td string, tag string, rtTbls any) (any, any, any, any, any) {
	ap := xavPathJoin(td, alCat(tag, ".airdump"))
	okD, msgD := xavRunCmd(
	[]any{comp, "--call", "xa-dump-air-mir-o2-to", "--aln-file-arg", lispPath, "--arg", ap},
	alCat("dump-air-o2 ", tag),
)
	if (okD == nil) {
		return nil, msgD, 0, 0, 0
	} else {
		return xavVerifyAirFileRt(ap, rtTbls)
	}
}

// Dump and verify a `.aln` source file under AIR or M4b using pre-built runtime tables.
// !caps: (!fs-ro !exec !try)
func xavVerifyLispAirRt(comp string, lispPath string, td string, tag string, m4bP bool, rtTbls any) (any, any, any, any, any) {
	ap := xavPathJoin(td, alCat(tag, ".airdump"))
	fnName := func() any { if alTruthy(m4bP) { return "xa-dump-air-m4b-mir-to" }; return "xa-dump-air-mir-to" }()
	okD, msgD := xavRunCmd(
	[]any{comp, "--call", fnName, "--aln-file-arg", lispPath, "--arg", ap},
	alCat("dump-air ", tag),
)
	if (okD == nil) {
		return nil, msgD, 0, 0, 0
	} else {
		return xavVerifyAirFileRt(ap, rtTbls)
	}
}

// True when `v` is an exact integer (never f64) whose low 3 bits are zero (a tagged fixnum / 8-byte aligned offset).
// local
func xavFxretImm8P(v any) bool {
	return (numberp(v) && (!f64p(v)) && alEqual(alMod(v, 8), 0))
}

// True when GPR `r` (0..15) is marked proven low-3-bits-zero in 16-bit mask `fxm`.
// local
func xavFxretHasP(fxm int64, r any) bool {
	return (alTruthy(fixnump(r)) && (r >= 0) && (r < 16) && (!((fxm & xavBitm(r)) == 0)))
}

// Set GPR `r`'s bit in `fxm`, never marking rsp (4) or rbp (5) as fixnums.
// local
func xavFxretSet(fxm int64, r any) int64 {
	if (alTruthy(fixnump(r)) && (r >= 0) && (r < 16) && (!(r == 4)) && (!(r == 5))) {
		return (fxm | xavBitm(r))
	} else {
		return fxm
	}
}

// Step `fxm` across one non-call MIR instruction (fail closed via xav-gpr-write-superset on every unmodeled opcode).
// local
func xavFxretStepNoncall(ins []any, fxm int64) int64 {
	op := alHead(ins)
	base := (fxm & ((xavGprWriteSuperset(ins) ^ 65535) & 65535))
	__xar_case_k := op
	switch __xar_case_k {
	case 1:
		if alTruthy(xavFxretHasP(fxm, xavI2(ins))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 4:
		if alTruthy(xavFxretImm8P(xavI2(ins))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 163:
		d := xavI1(ins)
		s := xavI2(ins)
		if (alEqual(d, s) || (alTruthy(xavFxretHasP(fxm, d)) && alTruthy(xavFxretHasP(fxm, s)))) {
			return xavFxretSet(base, d)
		} else {
			return base
		}
	case 23, 25:
		if (alTruthy(xavFxretHasP(fxm, xavI1(ins))) && alTruthy(xavFxretHasP(fxm, xavI2(ins)))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 24, 27:
		d := xavI1(ins)
		s := xavI2(ins)
		if (alEqual(d, s) || (alTruthy(xavFxretHasP(fxm, d)) && alTruthy(xavFxretHasP(fxm, s)))) {
			return xavFxretSet(base, d)
		} else {
			return base
		}
	case 26:
		if (alTruthy(xavFxretHasP(fxm, xavI1(ins))) || alTruthy(xavFxretHasP(fxm, xavI2(ins)))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 11, 12, 32, 33:
		if (alTruthy(xavFxretHasP(fxm, xavI1(ins))) && alTruthy(xavFxretImm8P(xavI2(ins)))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 31:
		if (alTruthy(xavFxretHasP(fxm, xavI1(ins))) || alTruthy(xavFxretImm8P(xavI2(ins)))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 34:
		sh := xavI2(ins)
		if (alTruthy(xavFxretHasP(fxm, xavI1(ins))) || (alTruthy(fixnump(sh)) && ((sh & 63) >= 3))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 56:
		if alTruthy(xavFxretHasP(fxm, xavI2(ins))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 57, 61:
		if alTruthy(xavFxretHasP(fxm, xavI1(ins))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 76:
		if (alTruthy(xavFxretHasP(fxm, xavI2(ins))) && alTruthy(xavFxretHasP(fxm, xavI3(ins)))) {
			return xavFxretSet(base, xavI2(ins))
		} else {
			return base
		}
	case 77:
		if (alTruthy(xavFxretHasP(fxm, xavI2(ins))) || alTruthy(xavFxretImm8P(xavI3(ins)))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 14:
		if (alTruthy(xavFxretHasP(fxm, xavI2(ins))) && alTruthy(xavFxretImm8P(xavI3(ins)))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	case 148:
		sc := xavI4(ins)
		if (alTruthy(xavFxretHasP(fxm, xavI2(ins))) &&
			alTruthy(xavFxretImm8P(xavI5(ins))) &&
			alTruthy(fixnump(sc)) &&
			((sc >= 3) || alTruthy(xavFxretHasP(fxm, xavI3(ins))))) {
			return xavFxretSet(base, xavI1(ins))
		} else {
			return base
		}
	default:
		return base
	}
}

// Execute basic block `[i, e)` under candidate fixnum-return set `fxset`: `(values trap-p fxm-out deps)`.
// local
func xavFxretExecBlk(i int64, e int64, imap XaiInstVec, fxm int64, fxset XaiStrSet, deps []any) (bool, int64, []any) {
	if (i >= e) {
		return nil, fxm, deps
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (op == 9) {
			tgt := xavI1(ins)
			if alTruthy(xavTrapLabelP(tgt)) {
				return true, 0, deps
			} else if alEqual(tgt, "rt_x64_wr_slow") {
				return xavFxretExecBlk(alWrap((i + 1)), e, imap, (fxm & 62463), fxset, deps)
			} else if alTruthy(xavRtFxRetP(tgt)) {
				return xavFxretExecBlk(alWrap((i + 1)), e, imap, ((fxm & 49160) | 1), fxset, deps)
			} else if (stringp(tgt) &&
				(!(alTruthy(xavStrEndsWithP(tgt, "$f64")))) &&
				(!(alTruthy(xavStrStartsWithP(tgt, "rt_")))) &&
				alHas(fxset, xavNormCalleeFn(tgt))) {
				nt := xavNormCalleeFn(tgt)
				return xavFxretExecBlk(alWrap((i + 1)), e, imap, ((fxm & 49160) | 1), fxset, alCons(nt, deps))
			} else {
				return xavFxretExecBlk(alWrap((i + 1)), e, imap, (fxm & 49160), fxset, deps)
			}
		} else if (op == 59) {
			return xavFxretExecBlk(alWrap((i + 1)), e, imap, (fxm & 49160), fxset, deps)
		} else {
			return xavFxretExecBlk(alWrap((i + 1)), e, imap, xavFxretStepNoncall(ins, fxm), fxset, deps)
		}
	}
}

// Detect `[(25 r r2)] (13|31 r 7) [(140 cc f) (141 f)] (5|6 "e"|"ne" tgt)` at end of `[s, e)`: `(values zf-blk add-m)`.
// local
func xavFxretGuardEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fall int64, nb int64) (int64, int64) {
	i0 := alWrap((e - 1))
	if (i0 <= s) {
		return -1, 0
	} else {
		last := alAt(imap, i0)
		lop := alHead(last)
		if (!((lop == 5) || (lop == 6))) {
			return -1, 0
		} else {
			cc := xavI1(last)
			tgt := xavI2(last)
			tb := alMapGetOr(l2b, xavLblKey(tgt), -1)
			zfBlk := func() any {
				if (tb == fall) {
					return -1
				} else if alEqual(cc, "e") {
					return tb
				} else if alEqual(cc, "ne") {
					if (fall < nb) {
						return fall
					} else {
						return -1
					}
				} else {
					return -1
				}
			}()
			if (zfBlk < 0) {
				return -1, 0
			} else {
				k, killM := xavFxGuardPreJcc(imap, s, i0)
				if (k < s) {
					return -1, 0
				} else {
					ins1 := alAt(imap, k)
					op1 := alHead(ins1)
					r := func() any { if (((op1 == 13) || (op1 == 31)) && alEqual(xavI2(ins1), 7)) { return xavI1(ins1) }; return -1 }()
					if (r < 0) {
						return -1, 0
					} else {
						m0 := xavFxretSet(0, r)
						m1 := func() any {
							if ((k > s) &&
								alTruthy(func() any {
									p := alAt(imap, alWrap((k - 1)))
									return ((alHead(p) == 25) && alEqual(xavI1(p), r))
								}())) {
								return xavFxretSet(m0, xavI2(alAt(imap, alWrap((k - 1)))))
							} else {
								return m0
							}
						}()
						return zfBlk, (m1 & ((killM ^ 65535) & 65535))
					}
				}
			}
		}
	}
}

// Join outgoing mask `fm` into block `sb` of `inm`, enqueueing `sb` onto `wl` when its MUST-mask changes.
// local
func xavFxretPush(sb int64, fm int64, inm []any, wl XaiIntList) ([]any, XaiIntList) {
	old := alAt(inm, sb)
	if (old == nil) {
		return alPut(inm, sb, fm), alCons(sb, wl)
	} else {
		j := (old & fm)
		if (j == old) {
			return inm, wl
		} else {
			return alPut(inm, sb, j), alCons(sb, wl)
		}
	}
}

// Enqueue all local jump-table successors `succs` with mask `fm`.
// local
func xavFxretPushAll(succs XaiIntList, fm int64, inm []any, wl XaiIntList) ([]any, XaiIntList) {
	if (succs == nil) {
		return inm, wl
	} else {
		inm1, wl1 := xavFxretPush(alHead(succs), fm, inm, wl)
		return xavFxretPushAll(alTail(succs), fm, inm1, wl1)
	}
}

// Check whether a non-local tail transfer target `tgt` is a trap, proven fx runtime helper, or user fn in `fxset`.
// local
func xavFxretTailOk(tgt any, fxset XaiStrSet, deps []any) (bool, []any) {
	if (alTruthy(xavTrapLabelP(tgt)) || alTruthy(xavRtFxRetP(tgt))) {
		return true, deps
	} else if (stringp(tgt) &&
		(!(alTruthy(xavStrEndsWithP(tgt, "$f64")))) &&
		(!(alTruthy(xavStrStartsWithP(tgt, "rt_")))) &&
		alHas(fxset, xavNormCalleeFn(tgt))) {
		return true, alCons(xavNormCalleeFn(tgt), deps)
	} else {
		return nil, deps
	}
}

// Bounded forward MUST-dataflow worklist proving every reachable return/tail-call of one function returns a fixnum.
// local
func xavFxretWl(wl XaiIntList, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, fnName string, hasJt bool, jmap XaiJtblMap, fxset XaiStrSet, inm []any, deps []any, steps int64) (bool, []any) {
	if (wl == nil) {
		return true, deps
	} else if (steps <= 0) {
		return nil, nil
	} else {
		b := alHead(wl)
		rem := alTail(wl)
		rng := alAt(bmap, b)
		s := alHead(rng)
		e := alTail(rng)
		fm0 := alAt(inm, b)
		if (s >= e) {
			if (alWrap((b + 1)) >= nb) {
				return nil, nil
			} else {
				inm1, wl1 := xavFxretPush(alWrap((b + 1)), fm0, inm, rem)
				return xavFxretWl(
					wl1,
					nb,
					bmap,
					imap,
					llist,
					l2b,
					fnName,
					hasJt,
					jmap,
					fxset,
					inm1,
					deps,
					alWrap((steps - 1)),
				)
			}
		} else {
			trapP, fm, deps1 := xavFxretExecBlk(s, e, imap, fm0, fxset, deps)
			if alTruthy(trapP) {
				return xavFxretWl(
					rem,
					nb,
					bmap,
					imap,
					llist,
					l2b,
					fnName,
					hasJt,
					jmap,
					fxset,
					inm,
					deps1,
					alWrap((steps - 1)),
				)
			} else {
				last := alAt(imap, alWrap((e - 1)))
				lop := alHead(last)
				if (lop == 21) {
					if alTruthy(xavFxretHasP(fm, 0)) {
						return xavFxretWl(
							rem,
							nb,
							bmap,
							imap,
							llist,
							l2b,
							fnName,
							hasJt,
							jmap,
							fxset,
							inm,
							deps1,
							alWrap((steps - 1)),
						)
					} else {
						return nil, nil
					}
				} else if ((lop == 7) || (lop == 8)) {
					tgt := xavI1(last)
					tk := xavLblKey(tgt)
					if alHas(l2b, tk) {
						inm1, wl1 := xavFxretPush(alGet(l2b, tk), fm, inm, rem)
						return xavFxretWl(
							wl1,
							nb,
							bmap,
							imap,
							llist,
							l2b,
							fnName,
							hasJt,
							jmap,
							fxset,
							inm1,
							deps1,
							alWrap((steps - 1)),
						)
					} else {
						tok, deps2 := xavFxretTailOk(tgt, fxset, deps1)
						if alTruthy(tok) {
							return xavFxretWl(
								rem,
								nb,
								bmap,
								imap,
								llist,
								l2b,
								fnName,
								hasJt,
								jmap,
								fxset,
								inm,
								deps2,
								alWrap((steps - 1)),
							)
						} else {
							return nil, nil
						}
					}
				} else if ((lop == 5) || (lop == 6)) {
					tgt := xavI2(last)
					tk := xavLblKey(tgt)
					fall := alWrap((b + 1))
					if (fall >= nb) {
						return nil, nil
					} else {
						zfBlk, addM := xavFxretGuardEdge(imap, s, e, l2b, fall, nb)
						fmFall := func() any { if (fall == zfBlk) { return (fm | addM) }; return fm }()
						inm1, wl1 := xavFxretPush(fall, fmFall, inm, rem)
						if alHas(l2b, tk) {
							tb := alGet(l2b, tk)
							fmT := func() any { if (tb == zfBlk) { return (fm | addM) }; return fm }()
							inm2, wl2 := xavFxretPush(tb, fmT, inm1, wl1)
							return xavFxretWl(
								wl2,
								nb,
								bmap,
								imap,
								llist,
								l2b,
								fnName,
								hasJt,
								jmap,
								fxset,
								inm2,
								deps1,
								alWrap((steps - 1)),
							)
						} else {
							tok, deps2 := xavFxretTailOk(tgt, fxset, deps1)
							if alTruthy(tok) {
								return xavFxretWl(
									wl1,
									nb,
									bmap,
									imap,
									llist,
									l2b,
									fnName,
									hasJt,
									jmap,
									fxset,
									inm1,
									deps2,
									alWrap((steps - 1)),
								)
							} else {
								return nil, nil
							}
						}
					}
				} else if (lop == 60) {
					succs, isJt, jerr, _ := xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap)
					if (alTruthy(isJt) && (jerr == nil)) {
						inm1, wl1 := xavFxretPushAll(succs, fm, inm, rem)
						return xavFxretWl(
							wl1,
							nb,
							bmap,
							imap,
							llist,
							l2b,
							fnName,
							hasJt,
							jmap,
							fxset,
							inm1,
							deps1,
							alWrap((steps - 1)),
						)
					} else {
						return nil, nil
					}
				} else {
					if (alWrap((b + 1)) >= nb) {
						return nil, nil
					} else {
						inm1, wl1 := xavFxretPush(alWrap((b + 1)), fm, inm, rem)
						return xavFxretWl(
							wl1,
							nb,
							bmap,
							imap,
							llist,
							l2b,
							fnName,
							hasJt,
							jmap,
							fxset,
							inm1,
							deps1,
							alWrap((steps - 1)),
						)
					}
				}
			}
		}
	}
}

// Seed worklist root blocks `ks` (entry block 0 and all address-taken handler blocks) with conservative mask 0.
// local
func xavFxretSeedRoots(ks XaiIntList, inm []any) []any {
	if (ks == nil) {
		return inm
	} else {
		return xavFxretSeedRoots(alTail(ks), alPut(inm, alHead(ks), 0))
	}
}

// Verify whether one MIR function entry `fe` always returns a fixnum under `fxset`: `(values ok deps)`.
// local
func xavFxretCheckFn(fe any, icache map[any]any, fxset XaiStrSet) (bool, []any) {
	fnName := alStr(nth(0, fe))
	idxRes := func() any { if alHas(icache, fnName) { return alGet(icache, fnName) }; return xavIndexFn(nth(4, fe)) }()
	n := nth(0, idxRes)
	imap := nth(1, idxRes)
	bmap := nth(2, idxRes)
	nb := nth(3, idxRes)
	l2b := nth(4, idxRes)
	llist := nth(5, idxRes)
	if ((nb <= 0) || alTruthy(xavStrEndsWithP(fnName, "$f64"))) {
		return nil, nil
	} else {
		hasJt := (xavListLen(fe) == 6)
		jmap := func() any {
			if alTruthy(hasJt) {
				jok, _, jm, _ := xavAmirBuildJtblMap(nth(5, fe), l2b, fnName, map[any]any{}, map[any]any{})
				if alTruthy(jok) {
					return jm
				} else {
					return map[any]any{}
				}
			} else {
				return map[any]any{}
			}
		}()
		roots := alCons(0, mapKeys(xavEqAddrBlks(imap, 0, n, l2b, map[any]any{})))
		inm := xavFxretSeedRoots(roots, vecMake(nb, nil))
		return xavFxretWl(
			roots,
			nb,
			bmap,
			imap,
			llist,
			l2b,
			fnName,
			hasJt,
			jmap,
			fxset,
			inm,
			nil,
			alWrap((1000 + alWrap((64 * nb)))),
		)
	}
}

// Seed the initial greatest-fixed-point candidate set with every non-$f64 user function entry in `fents`.
// local
func xavFxretInitSet(fents []any, acc XaiStrSet) XaiStrSet {
	if (!pairp(fents)) {
		return acc
	} else if (!pairp(alHead(fents))) {
		return xavFxretInitSet(alTail(fents), acc)
	} else {
		nm := alStr(nth(0, alHead(fents)))
		return xavFxretInitSet(
			alTail(fents),
			func() any { if (alTruthy(xavStrEndsWithP(nm, "$f64")) || alTruthy(xavStrStartsWithP(nm, "rt_"))) { return acc }; return alPut(acc, nm, true) }(),
		)
	}
}

// True when every callee recorded in `deps` remains in `fxset`.
// local
func xavFxretDepsOkP(deps []any, fxset XaiStrSet) bool {
	if (deps == nil) {
		return true
	} else if (!(alHas(fxset, alHead(deps)))) {
		return nil
	} else {
		return xavFxretDepsOkP(alTail(deps), fxset)
	}
}

// One pruning pass of `fn-fx-ret`, re-checking only functions on pass 1 or whose recorded callee deps shrank.
// local
func xavFxretPass(fents []any, icache map[any]any, fxset XaiStrSet, depm map[any]any, firstP bool, chg bool) (XaiStrSet, map[any]any, bool) {
	if (!pairp(fents)) {
		return fxset, depm, chg
	} else {
		fe := alHead(fents)
		nm := func() any { if pairp(fe) { return alStr(nth(0, fe)) }; return "" }()
		if ((!pairp(fe)) ||
			(!(alHas(fxset, nm))) ||
			((!alTruthy(firstP)) && alTruthy(xavFxretDepsOkP(alMapGetOr(depm, nm, nil), fxset)))) {
			return xavFxretPass(alTail(fents), icache, fxset, depm, firstP, chg)
		} else {
			ok, deps := xavFxretCheckFn(fe, icache, fxset)
			if alTruthy(ok) {
				return xavFxretPass(alTail(fents), icache, fxset, alPut(depm, nm, deps), firstP, chg)
			} else {
				return xavFxretPass(alTail(fents), icache, alDel(fxset, nm), alDel(depm, nm), firstP, true)
			}
		}
	}
}

// Iterate greatest-fixed-point `fn-fx-ret` pruning to convergence (fail closed to empty map if unconverged).
// local
func xavFxretFix(fents []any, icache map[any]any, fxset XaiStrSet, depm map[any]any, firstP bool, steps int64) XaiStrSet {
	if (steps <= 0) {
		return map[any]any{}
	} else {
		fx1, dm1, chg := xavFxretPass(fents, icache, fxset, depm, firstP, nil)
		if alTruthy(chg) {
			return xavFxretFix(fents, icache, fx1, dm1, nil, alWrap((steps - 1)))
		} else {
			return fx1
		}
	}
}

// Compute the sound greatest-fixed-point map of user functions in `fents` proven to always return a tagged fixnum.
func xavAmirComputeFxret(fents []any, icache map[any]any) XaiStrSet {
	s0 := xavFxretInitSet(fents, map[any]any{})
	if (alLen(s0) == 0) {
		return s0
	} else {
		return xavFxretFix(fents, icache, s0, map[any]any{}, true, 32)
	}
}

