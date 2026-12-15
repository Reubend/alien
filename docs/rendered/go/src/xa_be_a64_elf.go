// [Alien pure view (go) | 135 fns, 0 structs | 0 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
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
func alVecRef(v any, i int64) any { return alAt(v, i) }
func alVecFromList(xs any) []any {
	if s, ok := xs.([]any); ok {
		out := make([]any, len(s))
		copy(out, s)
		return out
	}
	var out []any
	for p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {
		out = append(out, p.Head)
		xs = p.Tail
	}
	return out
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

// Read a block's 29-bit live-in mask from either a dense `i64-vec` or sparse map (`0` when unset/oob).
// local
func xaBeA64PeepLinRef(linTbl any, bid any) any {
	if mapp(linTbl) {
		v := alGet(linTbl, bid)
		if (v == nil) {
			return 0
		} else {
			return v
		}
	} else if ((bid >= 0) && (bid < alLen(linTbl))) {
		v := alVecRef(linTbl, bid)
		if (v < 0) {
			return 0
		} else {
			return v
		}
	} else {
		return 0
	}
}

// Compute the 29-bit `live-out` mask of a block from its successor labels, fallthrough, `trap-live`, `call-use-m`, and `live-in` table.
func xaBeA64PeepBlkLiveOut(succLbls any, exitLive any, ftP any, nextBid any, lblM any, linM any, trapLive any, callUseM any) any {
	m0 := func() any { if alTruthy(ftP) { return (exitLive | xaBeA64PeepLinRef(linM, nextBid)) }; return exitLive }()
	if (succLbls == nil) {
		return m0
	} else {
		l := alHead(succLbls)
		tbid := alGet(lblM, l)
		if (!(tbid == nil)) {
			return (m0 | xaBeA64PeepLinRef(linM, tbid))
		} else if alTruthy(xaBeA64PeepNoreturnTrapP(l)) {
			return (m0 | trapLive)
		} else if ((!(callUseM == nil)) && alHas(callUseM, l)) {
			v := alGet(callUseM, l)
			return (m0 | (536346624 | func() any { if pairp(v) { return alHead(v) }; return v }()))
		} else {
			return 536870911
		}
	}
}

// Populate `lin-m` with conservative `ALL29` for every block when fixed-point iteration hits its cap.
func xaBeA64PeepLiveAll29(revBlks any, linM any) any {
	if (revBlks == nil) {
		return linM
	} else {
		return xaBeA64PeepLiveAll29(alTail(revBlks), alPut(linM, nth(0, alHead(revBlks)), 536870911))
	}
}

// Pre-resolve each block's successor bid and constant exit-live mask once before liveness fixpoint sweeps.
// local
func xaBeA64PeepLivePrep(revBlks any, lblM any, trapLive any, callUseM any, acc any) any {
	if (revBlks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		bu := nth(2, blk)
		nkill := (536870911 ^ nth(3, blk))
		succLbls := nth(4, blk)
		exitLive := nth(5, blk)
		ftBid := func() any { if alTruthy(nth(6, blk)) { return alWrap((bid + 1)) }; return -1 }()
		sl := func() any { if (succLbls == nil) { return nil }; return alHead(succLbls) }()
		tbid0 := func() any { if (sl == nil) { return nil }; return alGet(lblM, sl) }()
		tgtBid := func() any { if (tbid0 == nil) { return -1 }; return tbid0 }()
		constOut := func() any {
			if ((sl == nil) || (!(tbid0 == nil))) {
				return exitLive
			} else if alTruthy(xaBeA64PeepNoreturnTrapP(sl)) {
				return (exitLive | trapLive)
			} else if ((!(callUseM == nil)) && alHas(callUseM, sl)) {
				v := alGet(callUseM, sl)
				return (exitLive | (536346624 | func() any { if pairp(v) { return alHead(v) }; return v }()))
			} else {
				return 536870911
			}
		}()
		return xaBeA64PeepLivePrep(
			alTail(revBlks),
			lblM,
			trapLive,
			callUseM,
			alCons([]any{bid, bu, nkill, ftBid, tgtBid, constOut}, acc),
		)
	}
}

// Perform one backward sweep over pre-resolved block summaries `lsums` without re-querying `lbl-m`/`call-use-m`.
// local
func xaBeA64PeepLiveSweepFast(lsums any, linM any, changed any) any {
	if (lsums == nil) {
		return alCons(changed, linM)
	} else {
		s := alHead(lsums)
		bid := nth(0, s)
		fb := nth(3, s)
		tb := nth(4, s)
		m0 := nth(5, s)
		m1 := func() any {
			if (fb >= 0) {
				v := alGet(linM, fb)
				if (v == nil) {
					return m0
				} else {
					return (m0 | v)
				}
			} else {
				return m0
			}
		}()
		lout := func() any {
			if (tb >= 0) {
				v := alGet(linM, tb)
				if (v == nil) {
					return m1
				} else {
					return (m1 | v)
				}
			} else {
				return m1
			}
		}()
		nlin := ((lout & nth(2, s)) | nth(1, s))
		old := alGet(linM, bid)
		if ((!(old == nil)) && (old == nlin)) {
			return xaBeA64PeepLiveSweepFast(alTail(lsums), linM, changed)
		} else {
			return xaBeA64PeepLiveSweepFast(alTail(lsums), alPut(linM, bid, nlin), true)
		}
	}
}

// Iterate pre-resolved 29-bit liveness sweeps up to `iters`, falling back safely to `ALL29`.
// local
func xaBeA64PeepLiveSolveFast(lsums any, revBlks any, linM any, iters any) any {
	if (iters <= 0) {
		return xaBeA64PeepLiveAll29(revBlks, linM)
	} else {
		r := xaBeA64PeepLiveSweepFast(lsums, linM, nil)
		if (!alTruthy(alHead(r))) {
			return alTail(r)
		} else {
			return xaBeA64PeepLiveSolveFast(lsums, revBlks, alTail(r), alWrap((iters - 1)))
		}
	}
}

// Single tail-recursive dense backward liveness solver updating `!i64-vec` `lv` in place with zero per-sweep allocation.
// local
// !unique: lv: !i64-vec
func xaBeA64PeepLiveDense(cur any, lsums any, lv []int64, nb any, iters any, chg any) any {
	if (cur == nil) {
		if (!alTruthy(chg)) {
			return lv
		} else if (iters <= 1) {
			return i64VecMake(nb, 536870911)
		} else {
			return xaBeA64PeepLiveDense(lsums, lsums, lv, nb, alWrap((iters - 1)), nil)
		}
	} else {
		s := alHead(cur)
		bid := nth(0, s)
		fb := nth(3, s)
		tb := nth(4, s)
		m0 := nth(5, s)
		m1 := func() any {
			if ((fb >= 0) && (fb < nb)) {
				v := alVecRef(lv, fb)
				if (v < 0) {
					return m0
				} else {
					return (m0 | v)
				}
			} else {
				return m0
			}
		}()
		lout := func() any {
			if ((tb >= 0) && (tb < nb)) {
				v := alVecRef(lv, tb)
				if (v < 0) {
					return m1
				} else {
					return (m1 | v)
				}
			} else {
				return m1
			}
		}()
		nlin := ((lout & nth(2, s)) | nth(1, s))
		old := alVecRef(lv, bid)
		if (old == nlin) {
			return xaBeA64PeepLiveDense(alTail(cur), lsums, lv, nb, iters, chg)
		} else {
			return xaBeA64PeepLiveDense(alTail(cur), lsums, i64VecSet(lv, bid, nlin), nb, iters, true)
		}
	}
}

// Run bounded backward 29-bit liveness fixed point (dense `!i64-vec` for `<= 256` blocks, sparse map otherwise).
func xaBeA64PeepLiveSolve(revBlks any, lblM any, linM any, trapLive any, callUseM any, iters any) any {
	lsums := xaBeA64PeepLivePrep(revBlks, lblM, trapLive, callUseM, nil)
	nb := func() any { if (revBlks == nil) { return 0 }; return alWrap((alHead(alHead(revBlks)) + 1)) }()
	if ((nb > 0) && (nb <= 256) && (alLen(linM) == 0)) {
		if (iters <= 0) {
			return i64VecMake(nb, 536870911)
		} else {
			return xaBeA64PeepLiveDense(lsums, lsums, i64VecMake(nb, -1), nb, iters, nil)
		}
	} else {
		return xaBeA64PeepLiveSolveFast(lsums, revBlks, linM, iters)
	}
}

// Check whether an instruction is a control-flow or call barrier that cross-insn retargeting must not cross.
func xaBeA64PeepRetgtBarrierP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("svc"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// Adjust prefix live masks when splicing out `(mov-rr rd2 d)` and retargeting producer from `d` to `rd2`.
func xaBeA64PeepFixLout(prefLout any, dbit any, rd2bit any, acc any) any {
	if (prefLout == nil) {
		return acc
	} else {
		m := alHead(prefLout)
		return xaBeA64PeepFixLout(
			alTail(prefLout),
			dbit,
			rd2bit,
			alCons(((m & (536870911 ^ dbit)) | rd2bit), acc),
		)
	}
}

// Zero-alloc read-only check whether a candidate `(mov-rr rd2 d)` exists within `fuel` steps before a barrier.
func xaBeA64PeepHasRetgtMovP(d any, out any, fuel any) any {
	if ((out == nil) || (fuel <= 0)) {
		return nil
	} else {
		cand := alHead(out)
		op := alHead(cand)
		if (alEq(op, alSym("mov-rr")) && alEqual(nth(2, cand), d)) {
			return true
		} else if alTruthy(xaBeA64PeepRetgtBarrierP(op)) {
			return nil
		} else {
			return xaBeA64PeepHasRetgtMovP(d, alTail(out), alWrap((fuel - 1)))
		}
	}
}

// Search up to `fuel` non-interfering instructions in `out` for `(mov-rr rd2 d)` with `d` dead after it.
// Returns `(rd2 new-out new-lout)` or nil.
func xaBeA64PeepFindRetgtMov(d any, dbit any, out any, lout any, blUse any, trapLive any, callUseM any, fuel any, prefOut any, prefLout any) any {
	if ((out == nil) || (fuel <= 0)) {
		return nil
	} else {
		cand := alHead(out)
		op := alHead(cand)
		clive := alHead(lout)
		if (alEq(op, alSym("mov-rr")) && alEqual(nth(2, cand), d)) {
			rd2 := nth(1, cand)
			if ((rd2 >= 0) &&
				(rd2 <= 28) &&
				(!(rd2 == d)) &&
				((clive & dbit) == 0) &&
				alTruthy(xaBeA64PeepPrefNoTouchP(prefOut, xaBeA64PeepGbit(rd2), blUse, trapLive, callUseM))) {
				rd2bit := xaBeA64PeepGbit(rd2)
				nout := xaObjWasmBs(prefOut, alTail(out))
				nlout := xaBeA64PeepFixLout(prefLout, dbit, rd2bit, alTail(lout))
				return []any{rd2, nout, nlout}
			} else {
				return nil
			}
		} else if alTruthy(xaBeA64PeepRetgtBarrierP(op)) {
			return nil
		} else {
			ud := xaBeA64PeepLiveUd(cand, blUse, trapLive, callUseM)
			touch := ((ud & 536870911) | alShr(ud, 29))
			if (!((touch & dbit) == 0)) {
				return nil
			} else {
				return xaBeA64PeepFindRetgtMov(
					d,
					dbit,
					alTail(out),
					alTail(lout),
					blUse,
					trapLive,
					callUseM,
					alWrap((fuel - 1)),
					alCons(cand, prefOut),
					alCons(clive, prefLout),
				)
			}
		}
	}
}

// Verify no instruction in `rev-pref` reads or writes GPR bit `rbit`.
func xaBeA64PeepPrefNoTouchP(revPref any, rbit any, blUse any, trapLive any, callUseM any) any {
	if (revPref == nil) {
		return true
	} else {
		ud := xaBeA64PeepLiveUd(alHead(revPref), blUse, trapLive, callUseM)
		touch := ((ud & 536870911) | alShr(ud, 29))
		if (!((touch & rbit) == 0)) {
			return nil
		} else {
			return xaBeA64PeepPrefNoTouchP(alTail(revPref), rbit, blUse, trapLive, callUseM)
		}
	}
}

// Extract `(sk . sh)` for a pure shift `ubfm`/`sbfm` instruction, or nil.
func xaBeA64PeepShiftKind(ins any) any {
	op := alHead(ins)
	if (alEq(op, alSym("ubfm")) && (nth(4, ins) == 63)) {
		return alCons(alSym("lsr"), nth(3, ins))
	} else if (alEq(op, alSym("sbfm")) && (nth(4, ins) == 63)) {
		return alCons(alSym("asr"), nth(3, ins))
	} else if (alEq(op, alSym("ubfm")) && (nth(3, ins) >= 1) && (nth(4, ins) == alWrap((nth(3, ins) - 1)))) {
		return alCons(alSym("lsl"), alWrap((64 - nth(3, ins))))
	} else {
		return nil
	}
}

// Map `add-i`/`sub-i` + following load/store with dead address temp into a single folded offset load/store.
func xaBeA64PeepBwdFoldAddMem(ins any, ins1 any, dDead1 any) any {
	op := alHead(ins)
	d := nth(1, ins)
	base := nth(2, ins)
	imm := nth(3, ins)
	op1 := alHead(ins1)
	delta := func() any { if alEq(op, alSym("sub-i")) { return alWrap((0 - imm)) }; return imm }()
	if (!((d < 29) && (base < 31) && alEqual(nth(2, ins1), d))) {
		return nil
	} else {
		lwk := xaBeA64PeepLoadWk(op1)
		if ((!(lwk == nil)) && (alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
			sum := alWrap((delta + nth(3, ins1)))
			sc := xaBeA64WkScale(lwk)
			if ((sum >= 0) && (sum <= alWrap((4095 * sc))) && (alMod(sum, sc) == 0)) {
				return []any{xaBeA64LdScaledOp(lwk), nth(1, ins1), base, sum}
			} else if ((sum >= -256) && (sum <= 255)) {
				return []any{xaBeA64LdUnscaledOp(lwk), nth(1, ins1), base, sum}
			} else {
				return nil
			}
		} else {
			swk := func() any {
				__xar_case_k := op1
				switch __xar_case_k {
				case alSym("str-x"), alSym("stur-x"):
					return alSym("x")
				case alSym("str-w"), alSym("stur-w"):
					return alSym("w")
				case alSym("str-h"), alSym("stur-h"):
					return alSym("h")
				case alSym("str-b"), alSym("stur-b"):
					return alSym("b")
				default:
					return nil
				}
			}()
			if ((!(swk == nil)) && alTruthy(dDead1) && (!(alEqual(nth(1, ins1), d)))) {
				sum := alWrap((delta + nth(3, ins1)))
				sc := xaBeA64WkScale(swk)
				if ((sum >= 0) && (sum <= alWrap((4095 * sc))) && (alMod(sum, sc) == 0)) {
					return []any{xaBeA64StScaledOp(swk), nth(1, ins1), base, sum}
				} else if ((sum >= -256) && (sum <= 255)) {
					return []any{xaBeA64StUnscaledOp(swk), nth(1, ins1), base, sum}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// True when condition `cc` ignores the carry flag (every code except cs/cc/hi/ls), so its outcome is the same after
// `cmp x, #0` (C=1, V=0) and after `tst`/`ands` (C=0, V=0) of operands with equal N and Z.
func xaBeA64PeepCFreeCcP(cc any) any {
	code := xaBeA64CcCode(cc)
	return (!((code == 2) || (code == 3) || (code == 8) || (code == 9)))
}

// Scan up to `fuel` instructions after a `cmp x, #0` that would become `tst`, proving every NZCV reader before the
// next flag sink uses a carry-free condition and no control transfer carries the flags to an unknown reader
// (local targets must be in `flag-m`; falling off the block end needs `ft-fdead`). nil when unsure.
func xaBeA64PeepCFreeReadersP(rest any, flagM any, ftFdead any, fuel any) any {
	if (rest == nil) {
		return ftFdead
	} else if (fuel <= 0) {
		return nil
	} else {
		ins := alHead(rest)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepFlagSinkP(op)) {
			return true
		} else if (alEq(op, alSym("bcond")) || alEq(op, alSym("bcond-far"))) {
			if (alTruthy(xaBeA64PeepCFreeCcP(nth(1, ins))) &&
				((!(alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))))) ||
					((!(flagM == nil)) && alHas(flagM, nth(2, ins))))) {
				return xaBeA64PeepCFreeReadersP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if alEq(op, alSym("cset")) {
			if alTruthy(xaBeA64PeepCFreeCcP(nth(2, ins))) {
				return xaBeA64PeepCFreeReadersP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if (alEq(op, alSym("csel")) ||
			alEq(op, alSym("csinc")) ||
			alEq(op, alSym("csinv")) ||
			alEq(op, alSym("csneg"))) {
			if alTruthy(xaBeA64PeepCFreeCcP(nth(4, ins))) {
				return xaBeA64PeepCFreeReadersP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if alEq(op, alSym("ccmp-i")) {
			return xaBeA64PeepCFreeCcP(nth(4, ins))
		} else if alTruthy(xaBeA64PeepFlagReaderP(op)) {
			return nil
		} else if alEq(op, alSym("b")) {
			return ((!(flagM == nil)) && alHas(flagM, nth(1, ins)))
		} else if (alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far"))) {
			if ((!(flagM == nil)) &&
				((!(alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))))) || alHas(flagM, nth(2, ins)))) {
				return xaBeA64PeepCFreeReadersP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if (alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far"))) {
			if ((!(flagM == nil)) &&
				((!(alTruthy(xaBeX64PeepLocalLblP(nth(3, ins))))) || alHas(flagM, nth(3, ins)))) {
				return xaBeA64PeepCFreeReadersP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if (alEq(op, alSym("b-far")) || alEq(op, alSym("br")) || alEq(op, alSym("lbl"))) {
			return nil
		} else {
			return xaBeA64PeepCFreeReadersP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
		}
	}
}

// Attempt 2-instruction backward dead-temp fusion between `ins` and `ins1` (`(car out)`), given `d-dead1`; `rest`
// (the instructions after `ins1`), `flag-m` and `ft-fdead` let flag-changing folds prove the readers unaffected.
func xaBeA64PeepBwdFuse2(ins any, ins1 any, dDead1 any, rest any, flagM any, ftFdead any) any {
	op := alHead(ins)
	op1 := alHead(ins1)
	d := nth(1, ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"):
		imm := nth(2, ins)
		hw := nth(3, ins)
		if ((hw == 0) && alTruthy(dDead1) && (imm == 0)) {
			__xar_case_k_2 := op1
			switch __xar_case_k_2 {
			case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"):
				if ((nth(1, ins1) == d) && (!(nth(2, ins1) == d))) {
					return []any{op1, 31, nth(2, ins1), nth(3, ins1)}
				} else {
					return nil
				}
			case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
				if ((nth(1, ins1) == d) && (!(nth(2, ins1) == d)) && (!(nth(3, ins1) == d))) {
					return []any{op1, 31, nth(2, ins1), nth(3, ins1), nth(4, ins1)}
				} else {
					return nil
				}
			case alSym("stp-off"):
				if ((!(nth(3, ins1) == d)) && ((nth(1, ins1) == d) || (nth(2, ins1) == d))) {
					return []any{
						alSym("stp-off"),
						func() any { if (nth(1, ins1) == d) { return 31 }; return nth(1, ins1) }(),
						func() any { if (nth(2, ins1) == d) { return 31 }; return nth(2, ins1) }(),
						nth(3, ins1),
						nth(4, ins1),
					}
				} else {
					return nil
				}
			case alSym("cmp-r"):
				if ((nth(2, ins1) == d) && (!(nth(1, ins1) == d)) && (nth(1, ins1) < 31)) {
					return []any{alSym("cmp-i"), nth(1, ins1), 0}
				} else {
					return nil
				}
			case alSym("add-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if (!(dst < 31)) {
					return nil
				} else if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
					return []any{alSym("mov-rr"), dst, b}
				} else if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
					return []any{alSym("mov-rr"), dst, a}
				} else {
					return nil
				}
			case alSym("sub-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if ((dst < 31) && (b == d) && (!(a == d)) && (a < 31)) {
					return []any{alSym("mov-rr"), dst, a}
				} else {
					return nil
				}
			default:
				return nil
			}
		} else if ((hw == 0) && (imm <= 4095)) {
			__xar_case_k_2 := op1
			switch __xar_case_k_2 {
			case alSym("cmp-r"):
				if (alTruthy(dDead1) && (nth(2, ins1) == d) && (!(nth(1, ins1) == d)) && (nth(1, ins1) < 31)) {
					return []any{alSym("cmp-i"), nth(1, ins1), imm}
				} else {
					return nil
				}
			case alSym("add-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if ((!(dst < 31)) || (!(alTruthy(dDead1) || alEqual(dst, d)))) {
					return nil
				} else if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
					if (imm == 0) {
						return []any{alSym("mov-rr"), dst, b}
					} else {
						return []any{alSym("add-i"), dst, b, imm}
					}
				} else if ((b == d) && (!(a == d)) && (a < 31)) {
					if (imm == 0) {
						return []any{alSym("mov-rr"), dst, a}
					} else {
						return []any{alSym("add-i"), dst, a, imm}
					}
				} else {
					return nil
				}
			case alSym("sub-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if ((dst < 31) &&
					(alTruthy(dDead1) || alEqual(dst, d)) &&
					alEqual(b, d) &&
					(!(alEqual(a, d))) &&
					(a < 31)) {
					if (imm == 0) {
						return []any{alSym("mov-rr"), dst, a}
					} else {
						return []any{alSym("sub-i"), dst, a, imm}
					}
				} else {
					return nil
				}
			default:
				return nil
			}
		} else if (((hw == 0) && (imm > 4095) && ((imm & 4095) == 0)) ||
			((hw == 1) && (imm >= 1) && (imm <= 255))) {
			sh12 := func() any { if (hw == 0) { return alShr(imm, 12) }; return alWrap(alShl(imm, 4)) }()
			__xar_case_k_2 := op1
			switch __xar_case_k_2 {
			case alSym("cmp-r"):
				if (alTruthy(dDead1) && (nth(2, ins1) == d) && (!(nth(1, ins1) == d)) && (nth(1, ins1) < 31)) {
					return []any{alSym("cmp-i12"), nth(1, ins1), sh12}
				} else {
					return nil
				}
			case alSym("add-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if (!((dst < 31) && (alTruthy(dDead1) || (dst == d)))) {
					return nil
				} else if ((a == d) && (!(b == d)) && (b < 31)) {
					return []any{alSym("add-i12"), dst, b, sh12}
				} else if ((b == d) && (!(a == d)) && (a < 31)) {
					return []any{alSym("add-i12"), dst, a, sh12}
				} else {
					return nil
				}
			case alSym("sub-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if ((dst < 31) && (alTruthy(dDead1) || (dst == d)) && (b == d) && (!(a == d)) && (a < 31)) {
					return []any{alSym("sub-i12"), dst, a, sh12}
				} else {
					return nil
				}
			default:
				return nil
			}
		} else {
			return nil
		}
	case alSym("movn"):
		imm := nth(2, ins)
		hw := nth(3, ins)
		if (!(hw == 0)) {
			return nil
		} else if ((imm == 0) && alEq(op1, alSym("eor-r")) && (alTruthy(dDead1) || (nth(1, ins1) == d))) {
			dst := nth(1, ins1)
			a := nth(2, ins1)
			b := nth(3, ins1)
			if ((a == d) && (!(b == d)) && (b < 31)) {
				return []any{alSym("mvn-r"), dst, b}
			} else if ((b == d) && (!(a == d)) && (a < 31)) {
				return []any{alSym("mvn-r"), dst, a}
			} else {
				return nil
			}
		} else if ((imm >= 0) && (imm <= 4094)) {
			k := alWrap((imm + 1))
			__xar_case_k_2 := op1
			switch __xar_case_k_2 {
			case alSym("cmp-r"):
				if (alTruthy(dDead1) && (nth(2, ins1) == d) && (!(nth(1, ins1) == d)) && (nth(1, ins1) < 31)) {
					return []any{alSym("cmn-i"), nth(1, ins1), k}
				} else {
					return nil
				}
			case alSym("add-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if (!((dst < 31) && (alTruthy(dDead1) || (dst == d)))) {
					return nil
				} else if ((a == d) && (!(b == d)) && (b < 31)) {
					return []any{alSym("sub-i"), dst, b, k}
				} else if ((b == d) && (!(a == d)) && (a < 31)) {
					return []any{alSym("sub-i"), dst, a, k}
				} else {
					return nil
				}
			case alSym("sub-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if ((dst < 31) && (alTruthy(dDead1) || (dst == d)) && (b == d) && (!(a == d)) && (a < 31)) {
					return []any{alSym("add-i"), dst, a, k}
				} else {
					return nil
				}
			default:
				return nil
			}
		} else {
			return nil
		}
	case alSym("cset"):
		cc := nth(2, ins)
		if (xaBeA64CcCode(cc) >= 14) {
			return nil
		} else {
			__xar_case_k_2 := op1
			switch __xar_case_k_2 {
			case alSym("cbz"), alSym("cbnz"):
				if (alTruthy(dDead1) && alEqual(nth(1, ins1), d)) {
					return []any{
						alSym("bcond"),
						func() any { if alEq(op1, alSym("cbz")) { return xaBeA64InvertCc(cc) }; return cc }(),
						nth(2, ins1),
					}
				} else {
					return nil
				}
			case alSym("add-r"):
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if (!(alTruthy(dDead1) || alEqual(dst, d))) {
					return nil
				} else if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
					return []any{alSym("csinc"), dst, b, b, xaBeA64InvertCc(cc)}
				} else if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
					return []any{alSym("csinc"), dst, a, a, xaBeA64InvertCc(cc)}
				} else {
					return nil
				}
			default:
				return nil
			}
		}
	default:
		return xaBeA64PeepBwdFuse2G2(ins, ins1, dDead1, rest, flagM, ftFdead, op, op1, d)
	}
}

// Dispatch group 2 of `xa-be-a64-peep-bwd-fuse2` covering the `neg-r` through `ubfm sbfm` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-bwd-fuse2-g3`.
// local
func xaBeA64PeepBwdFuse2G2(ins any, ins1 any, dDead1 any, rest any, flagM any, ftFdead any, op any, op1 any, d any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("neg-r"):
		if (alEq(op1, alSym("csel")) && (alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
			return xaBeA64PeepFoldCselOp(ins, ins1)
		} else {
			return nil
		}
	case alSym("mvn-r"):
		s := nth(2, ins)
		if (alEq(op1, alSym("and-r")) && (s < 31) && (alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
			dst := nth(1, ins1)
			a := nth(2, ins1)
			b := nth(3, ins1)
			if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
				return []any{alSym("bic-r"), dst, b, s}
			} else if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
				return []any{alSym("bic-r"), dst, a, s}
			} else {
				return nil
			}
		} else if (alEq(op1, alSym("csel")) && (alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
			return xaBeA64PeepFoldCselOp(ins, ins1)
		} else {
			return nil
		}
	case alSym("add-i"), alSym("sub-i"):
		cf := func() any {
			if (alEq(op, alSym("add-i")) &&
				alEq(op1, alSym("csel")) &&
				(alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
				return xaBeA64PeepFoldCselOp(ins, ins1)
			} else {
				return nil
			}
		}()
		if (!(cf == nil)) {
			return cf
		} else {
			return xaBeA64PeepBwdFoldAddMem(ins, ins1, dDead1)
		}
	case alSym("add-r"), alSym("add-r-lsl"):
		rn := nth(2, ins)
		rm := nth(3, ins)
		sh := func() any { if alEq(op, alSym("add-r-lsl")) { return nth(4, ins) }; return 0 }()
		if (!((rn < 31) && (rm < 31) && alEqual(nth(2, ins1), d) && alEqual(nth(3, ins1), 0))) {
			return nil
		} else {
			li := xaBeA64PeepLoadRxInfo(op1)
			if ((!(li == nil)) &&
				alTruthy(func() any { if alTruthy(xaBeA64PeepFpRxOpP(alHead(li))) { return dDead1 }; return alOr(dDead1, func() any { return alEqual(nth(1, ins1), d) }) }())) {
				if (sh == 0) {
					return []any{alHead(li), nth(1, ins1), rn, rm, 0}
				} else if ((alTail(li) > 0) && (sh == alTail(li))) {
					return []any{alHead(li), nth(1, ins1), rn, rm, 1}
				} else {
					return nil
				}
			} else {
				si := xaBeA64PeepStoreRxInfo(op1)
				if ((!(si == nil)) &&
					alTruthy(dDead1) &&
					(alTruthy(xaBeA64PeepFpRxOpP(alHead(si))) || (!(alEqual(nth(1, ins1), d))))) {
					if (sh == 0) {
						return []any{alHead(si), nth(1, ins1), rn, rm, 0}
					} else if ((alTail(si) > 0) && (sh == alTail(si))) {
						return []any{alHead(si), nth(1, ins1), rn, rm, 1}
					} else {
						return nil
					}
				} else {
					return nil
				}
			}
		}
	case alSym("and-bm"), alSym("and-bm0"):
		rn := nth(2, ins)
		immr := nth(3, ins)
		imms := nth(4, ins)
		if (!(rn < 31)) {
			return nil
		} else {
			__xar_case_k_2 := op1
			switch __xar_case_k_2 {
			case alSym("cbz"), alSym("cbnz"):
				if (alEq(op, alSym("and-bm")) && (imms == 0) && alTruthy(dDead1) && alEqual(nth(1, ins1), d)) {
					return []any{
						func() any { if alEq(op1, alSym("cbz")) { return alSym("tbz") }; return alSym("tbnz") }(),
						rn,
						(alWrap((64 - immr)) & 63),
						nth(2, ins1),
					}
				} else {
					return nil
				}
			case alSym("cmp-i"):
				if (alTruthy(dDead1) &&
					alEqual(nth(1, ins1), d) &&
					alEqual(nth(2, ins1), 0) &&
					alTruthy(xaBeA64PeepCFreeReadersP(rest, flagM, ftFdead, 16))) {
					return []any{
						func() any { if alEq(op, alSym("and-bm")) { return alSym("tst-bm") }; return alSym("tst-bm0") }(),
						rn,
						immr,
						imms,
					}
				} else {
					return nil
				}
			case alSym("ubfm"):
				if (alEq(op, alSym("and-bm")) &&
					alEqual(nth(2, ins1), d) &&
					alEqual(nth(4, ins1), 63) &&
					(alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
					r := (alWrap((64 - immr)) & 63)
					w := alWrap((imms + 1))
					sh := nth(3, ins1)
					if ((alWrap((r + w)) <= 64) && (r <= sh) && (sh < alWrap((r + w)))) {
						return []any{alSym("ubfm"), nth(1, ins1), rn, sh, alWrap((alWrap((r + w)) - 1))}
					} else {
						return nil
					}
				} else {
					return nil
				}
			default:
				return nil
			}
		}
	case alSym("ubfm"), alSym("sbfm"):
		sk := xaBeA64PeepShiftKind(ins)
		rn := nth(2, ins)
		if ((sk == nil) || (!(rn < 31))) {
			return nil
		} else if ((alEq(alHead(sk), alSym("lsr")) || alEq(alHead(sk), alSym("asr"))) &&
			alEq(op1, alSym("and-bm")) &&
			alEqual(nth(2, ins1), d) &&
			alEqual(nth(3, ins1), 0) &&
			(alTruthy(dDead1) || alEqual(nth(1, ins1), d)) &&
			(alWrap((alTail(sk) + nth(4, ins1))) <= 63)) {
			return []any{alSym("ubfm"), nth(1, ins1), rn, alTail(sk), alWrap((alTail(sk) + nth(4, ins1)))}
		} else if (alEq(alHead(sk), alSym("lsl")) &&
			(alEq(op1, alSym("sbfm")) || alEq(op1, alSym("ubfm"))) &&
			alEqual(nth(2, ins1), d) &&
			alEqual(nth(4, ins1), 63) &&
			(nth(3, ins1) >= alTail(sk)) &&
			(alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
			return []any{op1, nth(1, ins1), rn, alWrap((nth(3, ins1) - alTail(sk))), alWrap((63 - alTail(sk)))}
		} else if (alEq(alHead(sk), alSym("asr")) &&
			alEq(op1, alSym("sbfm")) &&
			alEqual(nth(2, ins1), d) &&
			alEqual(nth(3, ins1), 0) &&
			(alTruthy(dDead1) || alEqual(nth(1, ins1), d)) &&
			(alWrap((alTail(sk) + nth(4, ins1))) <= 63)) {
			return []any{alSym("sbfm"), nth(1, ins1), rn, alTail(sk), alWrap((alTail(sk) + nth(4, ins1)))}
		} else if (alEq(op1, alSym("cmp-r")) &&
			alTruthy(dDead1) &&
			alEqual(nth(2, ins1), d) &&
			(!(alEqual(nth(1, ins1), d))) &&
			(nth(1, ins1) < 31)) {
			return []any{
				func() any {
					__xar_case_k_2 := alHead(sk)
					switch __xar_case_k_2 {
					case alSym("lsl"):
						return alSym("cmp-r-lsl")
					case alSym("lsr"):
						return alSym("cmp-r-lsr")
					default:
						return alSym("cmp-r-asr")
					}
				}(),
				nth(1, ins1),
				rn,
				alTail(sk),
			}
		} else if (alEq(op1, alSym("tst-r")) && alTruthy(dDead1)) {
			a := nth(1, ins1)
			b := nth(2, ins1)
			top := func() any {
				__xar_case_k_2 := alHead(sk)
				switch __xar_case_k_2 {
				case alSym("lsl"):
					return alSym("tst-r-lsl")
				case alSym("lsr"):
					return alSym("tst-r-lsr")
				default:
					return alSym("tst-r-asr")
				}
			}()
			if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
				return []any{top, a, rn, alTail(sk)}
			} else if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
				return []any{top, b, rn, alTail(sk)}
			} else {
				return nil
			}
		} else {
			mop := xaBeA64PeepShOp(op1, alHead(sk))
			if ((mop == nil) || (!(alTruthy(dDead1) || alEqual(nth(1, ins1), d)))) {
				return nil
			} else {
				dst := nth(1, ins1)
				a := nth(2, ins1)
				b := nth(3, ins1)
				if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
					return []any{mop, dst, a, rn, alTail(sk)}
				} else if ((!(alEq(op1, alSym("sub-r")))) && alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
					return []any{mop, dst, b, rn, alTail(sk)}
				} else {
					return nil
				}
			}
		}
	default:
		return xaBeA64PeepBwdFuse2G3(ins, ins1, dDead1, op, op1, d)
	}
}

// Dispatch group 3 of `xa-be-a64-peep-bwd-fuse2` covering the `mul` through `adr-lbl` arms, split out to
// respect the function size cap; it also holds the original fallback.
// local
func xaBeA64PeepBwdFuse2G3(ins any, ins1 any, dDead1 any, op any, op1 any, d any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("mul"):
		if (!(alTruthy(dDead1) ||
			((alEq(op1, alSym("add-r")) || alEq(op1, alSym("sub-r"))) && alEqual(nth(1, ins1), d)))) {
			return nil
		} else if alEq(op1, alSym("add-r")) {
			dst := nth(1, ins1)
			a := nth(2, ins1)
			b := nth(3, ins1)
			if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
				return []any{alSym("madd"), dst, nth(2, ins), nth(3, ins), b}
			} else if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
				return []any{alSym("madd"), dst, nth(2, ins), nth(3, ins), a}
			} else {
				return nil
			}
		} else if alEq(op1, alSym("sub-r")) {
			dst := nth(1, ins1)
			a := nth(2, ins1)
			b := nth(3, ins1)
			if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
				return []any{alSym("msub"), dst, nth(2, ins), nth(3, ins), a}
			} else {
				return nil
			}
		} else {
			return nil
		}
	case alSym("adr-lbl"):
		lbl := nth(2, ins)
		if (!alTruthy(xaBeA64PeepAligned8LblP(lbl))) {
			return nil
		} else {
			__xar_case_k_2 := op1
			switch __xar_case_k_2 {
			case alSym("ldr-x"), alSym("ldur-x"):
				if (alEqual(nth(2, ins1), d) &&
					alEqual(nth(3, ins1), 0) &&
					(nth(1, ins1) < 31) &&
					(alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
					return []any{alSym("adr-ldr-x"), nth(1, ins1), lbl}
				} else {
					return nil
				}
			case alSym("str-x"), alSym("stur-x"):
				if (alTruthy(dDead1) &&
					alEqual(nth(2, ins1), d) &&
					alEqual(nth(3, ins1), 0) &&
					(!(alEqual(nth(1, ins1), d)))) {
					return []any{alSym("adr-str-x"), nth(1, ins1), d, lbl}
				} else {
					return nil
				}
			case alSym("add-i"):
				if (alEqual(nth(2, ins1), d) &&
					(nth(1, ins1) < 31) &&
					(nth(3, ins1) >= 0) &&
					(nth(3, ins1) <= 7) &&
					(alTruthy(dDead1) || alEqual(nth(1, ins1), d))) {
					return []any{alSym("adr-lbl-add"), nth(1, ins1), lbl, nth(3, ins1)}
				} else {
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

// Like `xa-be-a64-peep-flags-dead-blk-p`, but uses `ft-fdead` on block fallthrough and steps past flag-transparent
// `cbz`/`cbnz`/`tbz`/`tbnz` when the branch target also kills NZCV.
// local
func xaBeA64PeepFlagsDeadBlkFtP(rest any, flagM any, ftFdead any, fuel any) any {
	if (fuel <= 0) {
		return nil
	} else if (rest == nil) {
		return ftFdead
	} else {
		ins := alHead(rest)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepFlagSinkP(op)) {
			return true
		} else if alTruthy(xaBeA64PeepFlagReaderP(op)) {
			return nil
		} else if alEq(op, alSym("b")) {
			return ((!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))))) ||
				((!(flagM == nil)) && alHas(flagM, nth(1, ins))))
		} else if (alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far"))) {
			tgt := nth(2, ins)
			if ((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || ((!(flagM == nil)) && alHas(flagM, tgt))) {
				return xaBeA64PeepFlagsDeadBlkFtP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if (alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far"))) {
			tgt := nth(3, ins)
			if ((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || ((!(flagM == nil)) && alHas(flagM, tgt))) {
				return xaBeA64PeepFlagsDeadBlkFtP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else if (alEq(op, alSym("lbl")) || alEq(op, alSym("b-far")) || alEq(op, alSym("br"))) {
			return nil
		} else {
			return xaBeA64PeepFlagsDeadBlkFtP(alTail(rest), flagM, ftFdead, alWrap((fuel - 1)))
		}
	}
}

// Fold `cset r cc; [neg-r t s;] cmp-i r 0; csel/csinc/csinv/csneg/bcond ... eq/ne` when `r` and NZCV flags are dead.
// Returns `(fused-ins tail-out tail-lout)` or nil.
func xaBeA64PeepBwdFuseCsetCmp(ins any, out any, lout any, flagM any, ftFdead any) any {
	r := nth(1, ins)
	cc := nth(2, ins)
	if ((r < 0) || (r > 25) || (xaBeA64CcCode(cc) >= 14) || (!(pairp(out) && pairp(alTail(out))))) {
		return nil
	} else {
		o0 := alHead(out)
		o1 := alHead(alTail(out))
		rbit := xaBeA64PeepGbit(r)
		if (alEq(alHead(o0), alSym("cmp-i")) &&
			alEqual(nth(1, o0), r) &&
			alEqual(nth(2, o0), 0) &&
			(alEq(alHead(o1), alSym("csel")) ||
				alEq(alHead(o1), alSym("csinc")) ||
				alEq(alHead(o1), alSym("csinv")) ||
				alEq(alHead(o1), alSym("csneg"))) &&
			(alEqual(nth(4, o1), "ne") || alEqual(nth(4, o1), "eq")) &&
			(!(alEqual(nth(2, o1), r))) &&
			(!(alEqual(nth(3, o1), r)))) {
			liveAft := alHead(alTail(lout))
			tailOut := alTail(alTail(out))
			tailLout := alTail(alTail(lout))
			if ((alEqual(nth(1, o1), r) || ((liveAft & rbit) == 0)) &&
				alTruthy(xaBeA64PeepFlagsDeadBlkFtP(tailOut, flagM, ftFdead, 16))) {
				effCc := func() any { if alEqual(nth(4, o1), "ne") { return cc }; return xaBeA64InvertCc(cc) }()
				return []any{[]any{alHead(o1), nth(1, o1), nth(2, o1), nth(3, o1), effCc}, tailOut, tailLout}
			} else {
				return nil
			}
		} else if (alEq(alHead(o0), alSym("cmp-i")) &&
			alEqual(nth(1, o0), r) &&
			alEqual(nth(2, o0), 0) &&
			alEq(alHead(o1), alSym("bcond")) &&
			(alEqual(nth(1, o1), "ne") || alEqual(nth(1, o1), "eq"))) {
			liveAft := alHead(alTail(lout))
			tailOut := alTail(alTail(out))
			tailLout := alTail(alTail(lout))
			tgt := nth(2, o1)
			if (((liveAft & rbit) == 0) &&
				alTruthy(xaBeA64PeepFlagsDeadBlkFtP(tailOut, flagM, ftFdead, 16)) &&
				((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || alHas(flagM, tgt))) {
				effCc := func() any { if alEqual(nth(1, o1), "ne") { return cc }; return xaBeA64InvertCc(cc) }()
				return []any{[]any{alSym("bcond"), effCc, tgt}, tailOut, tailLout}
			} else {
				return nil
			}
		} else if (alEq(alHead(o0), alSym("neg-r")) &&
			pairp(alTail(alTail(out))) &&
			alTruthy(func() any {
				o2 := alHead(alTail(alTail(out)))
				return (alEq(alHead(o1), alSym("cmp-i")) &&
					alEqual(nth(1, o1), r) &&
					alEqual(nth(2, o1), 0) &&
					alEq(alHead(o2), alSym("csel")) &&
					(alEqual(nth(4, o2), "ne") || alEqual(nth(4, o2), "eq")))
			}())) {
			treg := nth(1, o0)
			sreg := nth(2, o0)
			o2 := alHead(alTail(alTail(out)))
			dst := nth(1, o2)
			a := nth(2, o2)
			b := nth(3, o2)
			c2 := nth(4, o2)
			liveAft := alHead(alTail(alTail(lout)))
			tailOut := alTail(alTail(alTail(out)))
			tailLout := alTail(alTail(alTail(lout)))
			if ((treg >= 0) &&
				(treg <= 25) &&
				(!(alEqual(treg, r))) &&
				(!(alEqual(sreg, r))) &&
				(!(alEqual(treg, sreg))) &&
				(sreg < 31) &&
				(alEqual(dst, r) || ((liveAft & rbit) == 0)) &&
				(alEqual(dst, treg) || ((liveAft & xaBeA64PeepGbit(treg)) == 0)) &&
				alTruthy(xaBeA64PeepFlagsDeadBlkP(tailOut, flagM, 16))) {
				effCc := func() any { if alEqual(c2, "ne") { return cc }; return xaBeA64InvertCc(cc) }()
				if (alEqual(a, treg) && alEqual(b, sreg)) {
					return []any{[]any{alSym("csneg"), dst, sreg, sreg, xaBeA64InvertCc(effCc)}, tailOut, tailLout}
				} else if (alEqual(a, sreg) && alEqual(b, treg)) {
					return []any{[]any{alSym("csneg"), dst, sreg, sreg, effCc}, tailOut, tailLout}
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
}

// Check whether `op` is a pure flag-only compare/test opcode safe to delete when immediately overwritten by a flag sink.
func xaBeA64PeepPureCmpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("cmp-r"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-bm"), alSym("tst-bm0"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		return true
	default:
		return nil
	}
}

// Return the highest zero-extended bit index for a narrow zero-extending load opcode (`ldr-b/h/w`), or -1.
func xaBeA64PeepZloadTop(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-rb"):
		return 7
	case alSym("ldr-h"), alSym("ldur-h"), alSym("ldr-rh"):
		return 15
	case alSym("ldr-w"), alSym("ldur-w"), alSym("ldr-rw"):
		return 31
	default:
		return -1
	}
}

// Fold an address add across one independent ordinary load without changing memory order.
// The load must neither consume the address temporary nor overwrite either component of the address.
func xaBeA64PeepBwdFoldAddrMiddle(ins any, mid any, mem any, laft any) any {
	d := nth(1, ins)
	rn := nth(2, ins)
	rm := nth(3, ins)
	op := alHead(mid)
	if ((d >= 0) &&
		(d <= 25) &&
		((!(xaBeA64PeepLoadWk(op) == nil)) ||
			alTruthy(func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
					return true
				default:
					return nil
				}
			}())) &&
		(!(alEqual(nth(1, mid), rn))) &&
		(!(alEqual(nth(1, mid), rm))) &&
		(!(alEqual(nth(1, mid), d))) &&
		(!(alEqual(nth(2, mid), d))) &&
		((!(xaBeA64PeepLoadWk(op) == nil)) || (!(alEqual(nth(3, mid), d)))) &&
		pairp(alTail(alTail(mem))) &&
		alEqual(nth(2, mem), d)) {
		return xaBeA64PeepBwdFuse2(ins, mem, ((laft & xaBeA64PeepGbit(d)) == 0), nil, nil, nil)
	} else {
		return nil
	}
}

// Fold 3-instruction backward patterns, returning `(kind ins-a ins-b tail-out tail-lout laft)` or nil.
// Keep independent loads in place when eliding an address calculation or a shifted comparison temporary.
func xaBeA64PeepBwdFuse3(ins any, out any, lout any, flagM any, ftFdead any) any {
	if (!(pairp(out) && pairp(alTail(out)))) {
		return nil
	} else {
		op := alHead(ins)
		o0 := alHead(out)
		o1 := alHead(alTail(out))
		tailOut := alTail(alTail(out))
		tailLout := alTail(alTail(lout))
		if (alEq(op, alSym("add-r")) || alEq(op, alSym("add-r-lsl"))) {
			laft := alHead(alTail(lout))
			fused := xaBeA64PeepBwdFoldAddrMiddle(ins, o0, o1, laft)
			if (fused == nil) {
				return nil
			} else {
				return []any{alSym("addr"), o0, fused, tailOut, tailLout, laft}
			}
		} else if ((alEq(op, alSym("ubfm")) || alEq(op, alSym("sbfm"))) &&
			alEq(alHead(o0), alSym("cmp-r")) &&
			alEq(alHead(o1), alSym("bcond"))) {
			d := nth(1, ins)
			rn := nth(2, ins)
			sk := xaBeA64PeepShiftKind(ins)
			b := nth(2, o0)
			cc := nth(1, o1)
			tgt := nth(2, o1)
			sw := xaBeA64SwapCc(cc)
			if ((!(sk == nil)) &&
				(!(sw == nil)) &&
				(d >= 0) &&
				(d <= 25) &&
				(rn < 31) &&
				alEqual(nth(1, o0), d) &&
				(!(alEqual(b, d))) &&
				(b < 31) &&
				((alHead(lout) & xaBeA64PeepGbit(d)) == 0) &&
				alTruthy(func() any { if (tailOut == nil) { return ftFdead }; return xaBeA64PeepFlagsDeadBlkP(tailOut, flagM, 16) }()) &&
				((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || alHas(flagM, tgt))) {
				cop := func() any {
					__xar_case_k := alHead(sk)
					switch __xar_case_k {
					case alSym("lsl"):
						return alSym("cmp-r-lsl")
					case alSym("lsr"):
						return alSym("cmp-r-lsr")
					default:
						return alSym("cmp-r-asr")
					}
				}()
				return []any{
					alSym("shcmp"),
					[]any{cop, b, rn, alTail(sk)},
					[]any{alSym("bcond"), sw, tgt},
					tailOut,
					tailLout,
					alHead(alTail(lout)),
				}
			} else {
				return nil
			}
		} else if alEq(op, alSym("mul")) {
			d := nth(1, ins)
			rn := nth(2, ins)
			rm := nth(3, ins)
			op1 := alHead(o1)
			laft := alHead(alTail(lout))
			if ((d >= 0) &&
				(d <= 25) &&
				(rn < 31) &&
				(rm < 31) &&
				(alEq(op1, alSym("add-r")) || alEq(op1, alSym("sub-r"))) &&
				alTruthy(xaBeA64PeepPureRegMidP(o0)) &&
				alTruthy(func() any {
					md := nth(1, o0)
					return ((!(alEqual(md, d))) &&
						(!(alEqual(md, rn))) &&
						(!(alEqual(md, rm))) &&
						(!(alTruthy(xaBeA64PeepMidReadsP(o0, d)))))
				}()) &&
				(alEqual(nth(1, o1), d) || ((laft & xaBeA64PeepGbit(d)) == 0))) {
				fused := xaBeA64PeepBwdFuse2(ins, o1, ((laft & xaBeA64PeepGbit(d)) == 0), nil, nil, nil)
				if (fused == nil) {
					return nil
				} else {
					return []any{alSym("madd"), o0, fused, tailOut, tailLout, laft}
				}
			} else {
				return nil
			}
		} else if ((xaBeA64PeepZloadTop(op) >= 0) &&
			alEq(alHead(o0), alSym("ubfm")) &&
			(alEq(alHead(o1), alSym("cmp-i")) || alEq(alHead(o1), alSym("sub-i")))) {
			ztop := xaBeA64PeepZloadTop(op)
			d := nth(1, ins)
			d2 := nth(1, o0)
			immr := nth(3, o0)
			imms := nth(4, o0)
			isLsl := ((immr >= 1) && (imms == alWrap((immr - 1))))
			k := func() any { if alTruthy(isLsl) { return alWrap((64 - immr)) }; return 0 }()
			laft := alHead(alTail(lout))
			if (alEq(alHead(o1), alSym("cmp-i")) &&
				alTruthy(isLsl) &&
				(d >= 0) &&
				(d <= 25) &&
				(d2 >= 0) &&
				(d2 <= 25) &&
				alEqual(nth(2, o0), d) &&
				alEqual(nth(1, o1), d2) &&
				(alWrap((ztop + k)) <= 62) &&
				((laft & xaBeA64PeepGbit(d2)) == 0) &&
				alTruthy(func() any {
					imm := nth(2, o1)
					if (k >= 12) {
						return (imm == 0)
					} else {
						return ((imm & alWrap((alWrap(alShl(1, k)) - 1))) == 0)
					}
				}())) {
				imm := nth(2, o1)
				return []any{
					alSym("zcmp"),
					ins,
					[]any{alSym("cmp-i"), d, func() any { if (k >= 12) { return 0 }; return alShr(imm, k) }()},
					tailOut,
					tailLout,
					laft,
				}
			} else if (alEq(alHead(o1), alSym("sub-i")) &&
				alTruthy(isLsl) &&
				(k < 12) &&
				(d >= 0) &&
				(d <= 25) &&
				(d2 >= 0) &&
				(d2 <= 25) &&
				alEqual(nth(2, o0), d) &&
				alEqual(nth(2, o1), d2) &&
				(alWrap((ztop + k)) <= 62) &&
				((laft & xaBeA64PeepGbit(d2)) == 0) &&
				pairp(tailOut) &&
				pairp(alTail(tailOut)) &&
				alTruthy(func() any {
					dst := nth(1, o1)
					o2 := alHead(tailOut)
					o3 := alHead(alTail(tailOut))
					lo := nth(3, o1)
					mask := alWrap((alWrap(alShl(1, k)) - 1))
					return alAnd(
						(dst >= 0),
						func() any {
							return alAnd(
								(dst <= 25),
								func() any {
									return alAnd(
										(!(dst == d)),
										func() any {
											return alAnd(
												alEq(alHead(o2), alSym("cmp-i")),
												func() any {
													return alAnd(
														alEqual(nth(1, o2), dst),
														func() any {
															return alAnd(
																((lo & mask) == 0),
																func() any {
																	return alAnd(
																		((nth(2, o2) & mask) == 0),
																		func() any {
																			return alAnd(
																				((alHead(tailLout) & xaBeA64PeepGbit(dst)) == 0),
																				func() any {
																					return alAnd(
																						alEq(alHead(o3), alSym("bcond")),
																						func() any {
																							return alAnd(
																								func() any {
																									cc := nth(1, o3)
																									return (alEqual(cc, "ls") ||
																										alEqual(cc, "hi") ||
																										alEqual(cc, "cc") ||
																										alEqual(cc, "lo") ||
																										alEqual(cc, "cs") ||
																										alEqual(cc, "hs") ||
																										alEqual(cc, "eq") ||
																										alEqual(cc, "ne"))
																								}(),
																								func() any {
																									return func() any {
																										afterO3 := alTail(alTail(tailOut))
																										tgt := nth(2, o3)
																										return alAnd(
																											func() any { if (afterO3 == nil) { return ftFdead }; return xaBeA64PeepFlagsDeadBlkP(afterO3, flagM, 16) }(),
																											func() any {
																												return ((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || alHas(flagM, tgt))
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
										},
									)
								},
							)
						},
					)
				}())) {
				dst := nth(1, o1)
				o2 := alHead(tailOut)
				lo2 := alShr(nth(3, o1), k)
				span2 := alShr(nth(2, o2), k)
				lAfterO2 := alHead(tailLout)
				lBeforeO2 := (lAfterO2 | xaBeA64PeepGbit(dst))
				return []any{
					alSym("zrng"),
					ins,
					[]any{alSym("sub-i"), dst, d, lo2},
					alCons([]any{alSym("cmp-i"), dst, span2}, alTail(tailOut)),
					tailLout,
					lBeforeO2,
				}
			} else {
				return nil
			}
		} else if alEq(op, alSym("cset")) {
			r := nth(1, ins)
			cc := nth(2, ins)
			if ((r < 0) ||
				(r > 25) ||
				(xaBeA64CcCode(cc) >= 14) ||
				(!(alEq(alHead(o0), alSym("cmp-i")) && alEqual(nth(1, o0), r) && alEqual(nth(2, o0), 0)))) {
				return nil
			} else {
				op1 := alHead(o1)
				laft := alHead(alTail(lout))
				if ((alEq(op1, alSym("csel")) ||
						alEq(op1, alSym("csinc")) ||
						alEq(op1, alSym("csinv")) ||
						alEq(op1, alSym("csneg"))) &&
					(alEqual(nth(4, o1), "ne") || alEqual(nth(4, o1), "eq")) &&
					alTruthy(xaBeA64PeepFlagsDeadBlkFtP(tailOut, flagM, ftFdead, 16))) {
					effCc := func() any { if alEqual(nth(4, o1), "ne") { return cc }; return xaBeA64InvertCc(cc) }()
					return []any{
						alSym("cset2"),
						ins,
						[]any{op1, nth(1, o1), nth(2, o1), nth(3, o1), effCc},
						tailOut,
						tailLout,
						laft,
					}
				} else if (alEq(op1, alSym("bcond")) &&
					(alEqual(nth(1, o1), "ne") || alEqual(nth(1, o1), "eq")) &&
					alTruthy(func() any {
						tgt := nth(2, o1)
						return alAnd(
							xaBeA64PeepFlagsDeadBlkFtP(tailOut, flagM, ftFdead, 16),
							func() any {
								return ((!alTruthy(xaBeX64PeepLocalLblP(tgt))) || alHas(flagM, tgt))
							},
						)
					}())) {
					effCc := func() any { if alEqual(nth(1, o1), "ne") { return cc }; return xaBeA64InvertCc(cc) }()
					return []any{alSym("cset2"), ins, []any{alSym("bcond"), effCc, nth(2, o1)}, tailOut, tailLout, laft}
				} else {
					return nil
				}
			}
		} else if (alEq(op, alSym("neg-r")) ||
			alEq(op, alSym("mvn-r")) ||
			alEq(op, alSym("add-i")) ||
			alEq(op, alSym("movz")) ||
			alEq(op, alSym("movn"))) {
			return xaBeA64PeepFoldCselFuse3(ins, out, lout)
		} else {
			return nil
		}
	}
}

// Drop a redundant exact-equal pure compare `ins` appearing after 1..3 non-flag-writing conditional ops
// (`cset`/`csel`/`csinc`/`csinv`/`csneg`) that leave `ins`'s operand GPR(s) untouched. Returns `(out . lout)` or nil.
// local
func xaBeA64PeepDropDupCmpLoop(ins any, r1 any, r2 any, out any, lout any, steps any, accO any, accL any) any {
	if ((out == nil) || (steps <= 0)) {
		return nil
	} else {
		cur := alHead(out)
		cop := alHead(cur)
		if alEqual(cur, ins) {
			return alCons(xaRevPrepend(accO, alTail(out)), xaRevPrepend(accL, alTail(lout)))
		} else if ((alEq(cop, alSym("cset")) ||
				alEq(cop, alSym("csel")) ||
				alEq(cop, alSym("csinc")) ||
				alEq(cop, alSym("csinv")) ||
				alEq(cop, alSym("csneg"))) &&
			(!(alEqual(nth(1, cur), r1))) &&
			(!(alEqual(nth(1, cur), r2)))) {
			return xaBeA64PeepDropDupCmpLoop(
				ins,
				r1,
				r2,
				alTail(out),
				alTail(lout),
				alWrap((steps - 1)),
				alCons(cur, accO),
				alCons(alHead(lout), accL),
			)
		} else {
			return nil
		}
	}
}

// local
func xaBeA64PeepDropDupCmp(ins any, out any, lout any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("cmp-r"), alSym("tst-r"):
		return xaBeA64PeepDropDupCmpLoop(ins, nth(1, ins), nth(2, ins), out, lout, 4, nil, nil)
	case alSym("cmp-i"), alSym("cmn-i"), alSym("tst-bm"), alSym("tst-bm0"):
		return xaBeA64PeepDropDupCmpLoop(ins, nth(1, ins), -1, out, lout, 4, nil, nil)
	default:
		return nil
	}
}

// Compute the distance (`0..4`) to the first `(mov-rr ...)` in `out` before any barrier, or `5` when none exists.
// local
func xaBeA64PeepMovDist(out any, idx any) any {
	if ((out == nil) || (idx >= 5)) {
		return 5
	} else {
		op := alHead(alHead(out))
		if alEq(op, alSym("mov-rr")) {
			return idx
		} else if alTruthy(xaBeA64PeepRetgtBarrierP(op)) {
			return 5
		} else {
			return xaBeA64PeepMovDist(alTail(out), alWrap((idx + 1)))
		}
	}
}

// Advance `dmov` when prepending instruction with opcode `op` onto `out`.
// local
func xaBeA64PeepNextDmov(op any, dmov any) any {
	if alEq(op, alSym("mov-rr")) {
		return 0
	} else if alTruthy(xaBeA64PeepRetgtBarrierP(op)) {
		return 5
	} else if (dmov < 5) {
		return alWrap((dmov + 1))
	} else {
		return 5
	}
}

// Fast 6-arg backward single-block pass with exact `dmov` tracking and packed `bcfg = (vec bl-use trap-live call-use-m flag-m ft-fdead)`.
// local
func xaBeA64PeepBwdBlkFast(revInsns any, live any, out any, lout any, dmov any, bcfg any) any {
	if (revInsns == nil) {
		return out
	} else {
		ins := alHead(revInsns)
		rem := alTail(revInsns)
		op := alHead(ins)
		blUse := alAt(bcfg, 0)
		trapLive := alAt(bcfg, 1)
		callUseM := alAt(bcfg, 2)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("stp-off"), alSym("stp-pre"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("ldp-off"), alSym("ldp-post"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("svc"), alSym("brk"), alSym("nop"):
			ud := xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM)
			nlive := ((live & (536870911 ^ alShr(ud, 29))) | (ud & 536870911))
			return xaBeA64PeepBwdBlkFast(
				rem,
				nlive,
				alCons(ins, out),
				alCons(live, lout),
				xaBeA64PeepNextDmov(op, dmov),
				bcfg,
			)
		default:
			if (alTruthy(xaBeA64PeepPureDceP(ins)) && ((live & xaBeA64PeepGbit(alHead(alTail(ins)))) == 0)) {
				return xaBeA64PeepBwdBlkFast(rem, live, out, lout, dmov, bcfg)
			} else if (pairp(out) &&
				alTruthy(xaBeA64PeepPureCmpP(op)) &&
				alTruthy(xaBeA64PeepFlagSinkP(alHead(alHead(out))))) {
				return xaBeA64PeepBwdBlkFast(rem, live, out, lout, dmov, bcfg)
			} else if (pairp(out) &&
				alTruthy(xaBeA64PeepPureCmpP(op)) &&
				(!(xaBeA64PeepDropDupCmp(ins, out, lout) == nil))) {
				dc := xaBeA64PeepDropDupCmp(ins, out, lout)
				out1 := alHead(dc)
				lout1 := alTail(dc)
				ud := xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM)
				nlive := ((live & (536870911 ^ alShr(ud, 29))) | (ud & 536870911))
				nout := alCons(ins, out1)
				return xaBeA64PeepBwdBlkFast(rem, nlive, nout, alCons(live, lout1), xaBeA64PeepMovDist(nout, 0), bcfg)
			} else if (out == nil) {
				ud := xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM)
				nlive := ((live & (536870911 ^ alShr(ud, 29))) | (ud & 536870911))
				return xaBeA64PeepBwdBlkFast(
					rem,
					nlive,
					alCons(ins, out),
					alCons(live, lout),
					xaBeA64PeepNextDmov(op, 5),
					bcfg,
				)
			} else {
				flagM := alAt(bcfg, 3)
				ftFdead := alAt(bcfg, 4)
				fr := func() any { if alEq(op, alSym("cset")) { return xaBeA64PeepBwdFuseCsetCmp(ins, out, lout, flagM, ftFdead) }; return nil }()
				if (!(fr == nil)) {
					fins := nth(0, fr)
					tout := nth(1, fr)
					tlout := nth(2, fr)
					laft := func() any { if alEq(alHead(alHead(out)), alSym("neg-r")) { return nth(2, lout) }; return nth(1, lout) }()
					ud := xaBeA64PeepLiveUd(fins, blUse, trapLive, callUseM)
					nlive := ((laft & (536870911 ^ alShr(ud, 29))) | (ud & 536870911))
					nout := alCons(fins, tout)
					return xaBeA64PeepBwdBlkFast(rem, nlive, nout, alCons(laft, tlout), xaBeA64PeepMovDist(nout, 0), bcfg)
				} else {
					f3 := func() any {
						if alTruthy(func() any {
							__xar_case_k_2 := op
							switch __xar_case_k_2 {
							case alSym("add-r"), alSym("add-r-lsl"), alSym("mul"), alSym("ubfm"), alSym("sbfm"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-rb"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldr-rh"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldr-rw"), alSym("cset"), alSym("neg-r"), alSym("mvn-r"), alSym("add-i"), alSym("movz"), alSym("movn"):
								return true
							default:
								return nil
							}
						}()) {
							return xaBeA64PeepBwdFuse3(ins, out, lout, flagM, ftFdead)
						} else {
							return nil
						}
					}()
					if (!(f3 == nil)) {
						ia := nth(1, f3)
						ib := nth(2, f3)
						tout := nth(3, f3)
						tlout := nth(4, f3)
						laft := nth(5, f3)
						udb := xaBeA64PeepLiveUd(ib, blUse, trapLive, callUseM)
						lmid := ((laft & (536870911 ^ alShr(udb, 29))) | (udb & 536870911))
						uda := xaBeA64PeepLiveUd(ia, blUse, trapLive, callUseM)
						nlive := ((lmid & (536870911 ^ alShr(uda, 29))) | (uda & 536870911))
						nout := alCons(ia, alCons(ib, tout))
						return xaBeA64PeepBwdBlkFast(
							rem,
							nlive,
							nout,
							alCons(lmid, alCons(laft, tlout)),
							xaBeA64PeepMovDist(nout, 0),
							bcfg,
						)
					} else {
						f2 := func() any {
							if (alTruthy(func() any {
									__xar_case_k_2 := op
									switch __xar_case_k_2 {
									case alSym("movz"), alSym("movn"), alSym("cset"), alSym("neg-r"), alSym("mvn-r"), alSym("add-i"), alSym("sub-i"), alSym("add-r"), alSym("add-r-lsl"), alSym("and-bm"), alSym("and-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("mul"), alSym("adr-lbl"):
										return true
									default:
										return nil
									}
								}()) &&
								(alHead(alTail(ins)) >= 0) &&
								(alHead(alTail(ins)) <= 25)) {
								return xaBeA64PeepBwdFuse2(
									ins,
									alHead(out),
									((alHead(lout) & xaBeA64PeepGbit(alHead(alTail(ins)))) == 0),
									alTail(out),
									flagM,
									ftFdead,
								)
							} else {
								return nil
							}
						}()
						if (!(f2 == nil)) {
							laft := alHead(lout)
							if (alEq(alHead(f2), alSym("mov-rr")) && alEqual(alHead(alTail(f2)), nth(2, f2))) {
								nout := alTail(out)
								return xaBeA64PeepBwdBlkFast(rem, laft, nout, alTail(lout), xaBeA64PeepMovDist(nout, 0), bcfg)
							} else {
								ud := xaBeA64PeepLiveUd(f2, blUse, trapLive, callUseM)
								nlive := ((laft & (536870911 ^ alShr(ud, 29))) | (ud & 536870911))
								nout := alCons(f2, alTail(out))
								return xaBeA64PeepBwdBlkFast(
									rem,
									nlive,
									nout,
									alCons(laft, alTail(lout)),
									xaBeA64PeepMovDist(nout, 0),
									bcfg,
								)
							}
						} else {
							rm := func() any {
								if ((dmov < 5) &&
									alTruthy(xaBeA64PeepRetargetableP(ins)) &&
									alTruthy(xaBeA64PeepHasRetgtMovP(alHead(alTail(ins)), out, 5))) {
									return xaBeA64PeepFindRetgtMov(
										alHead(alTail(ins)),
										xaBeA64PeepGbit(alHead(alTail(ins))),
										out,
										lout,
										blUse,
										trapLive,
										callUseM,
										5,
										nil,
										nil,
									)
								} else {
									return nil
								}
							}()
							if (!(rm == nil)) {
								d := alHead(alTail(ins))
								dbit := xaBeA64PeepGbit(d)
								rd2 := nth(0, rm)
								rd2bit := xaBeA64PeepGbit(rd2)
								nout := nth(1, rm)
								nlout := nth(2, rm)
								rins := alCons(op, alCons(rd2, alTail(alTail(ins))))
								laft := ((live & (536870911 ^ dbit)) | rd2bit)
								if (alEq(op, alSym("mov-rr")) && alEqual(rd2, nth(2, ins))) {
									return xaBeA64PeepBwdBlkFast(rem, laft, nout, nlout, xaBeA64PeepMovDist(nout, 0), bcfg)
								} else {
									ud := xaBeA64PeepLiveUd(rins, blUse, trapLive, callUseM)
									nlive := ((laft & (536870911 ^ alShr(ud, 29))) | (ud & 536870911))
									nout1 := alCons(rins, nout)
									return xaBeA64PeepBwdBlkFast(
										rem,
										nlive,
										nout1,
										alCons(laft, nlout),
										xaBeA64PeepMovDist(nout1, 0),
										bcfg,
									)
								}
							} else {
								ud := xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM)
								nlive := ((live & (536870911 ^ alShr(ud, 29))) | (ud & 536870911))
								return xaBeA64PeepBwdBlkFast(
									rem,
									nlive,
									alCons(ins, out),
									alCons(live, lout),
									xaBeA64PeepNextDmov(op, dmov),
									bcfg,
								)
							}
						}
					}
				}
			}
		}
	}
}

// Backward single-block pass performing dead pure-def/dead-cmp elimination, dead-temp fusion, and 0..4-insn retargeting.
func xaBeA64PeepBwdBlk(revInsns any, live any, out any, lout any, blUse any, trapLive any, callUseM any, flagM any, ftFdead any) any {
	return xaBeA64PeepBwdBlkFast(
		revInsns,
		live,
		out,
		lout,
		func() any { if (out == nil) { return 5 }; return xaBeA64PeepMovDist(out, 0) }(),
		[]any{blUse, trapLive, callUseM, flagM, ftFdead},
	)
}

// Rewrite every basic block in `rev-blks` using solved `lin-m` and concatenate blocks back into forward IR order.
func xaBeA64PeepBwdAll(revBlks any, lblM any, linM any, blUse any, trapLive any, callUseM any, flagM any, acc any) any {
	if (revBlks == nil) {
		return acc
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		rins := nth(1, blk)
		lout := xaBeA64PeepBlkLiveOut(
			nth(4, blk),
			nth(5, blk),
			nth(6, blk),
			alWrap((bid + 1)),
			lblM,
			linM,
			trapLive,
			callUseM,
		)
		ftFdead := func() any { if (alTruthy(nth(6, blk)) && pairp(rins) && alEq(alHead(alHead(rins)), alSym("bcond"))) { return xaBeA64PeepFlagsDeadNextP(acc, flagM, 16) }; return (!(alTruthy(nth(6, blk)))) }()
		bout := xaBeA64PeepBwdBlk(rins, lout, nil, nil, blUse, trapLive, callUseM, flagM, ftFdead)
		return xaBeA64PeepBwdAll(
			alTail(revBlks),
			lblM,
			linM,
			blUse,
			trapLive,
			callUseM,
			flagM,
			xaAppendFast(bout, acc),
		)
	}
}

// Mark entry block 0 plus any block with multiple leading labels or a non-local label as forbidden `sink-movz` targets.
// local
func xaBeA64PeepSinkBadLbls(ks any, lblM any, seen any, bad any) any {
	if (ks == nil) {
		return bad
	} else {
		l := alHead(ks)
		b := alGet(lblM, l)
		bad1 := func() any { if (alHas(seen, b) || (!alTruthy(xaBeX64PeepLocalLblP(l)))) { return alPut(bad, b, true) }; return bad }()
		return xaBeA64PeepSinkBadLbls(alTail(ks), lblM, alPut(seen, b, true), bad1)
	}
}

// Count local branch references, mark fallthrough targets, and detect indirect `br` across `rev-blks` for `sink-movz`.
func xaBeA64PeepSinkScan(revBlks any, refCnt any, fallM any, hasBr any) any {
	if (revBlks == nil) {
		return []any{refCnt, fallM, hasBr}
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		rins := nth(1, blk)
		succs := nth(4, blk)
		ftP := nth(6, blk)
		brP := alOr(hasBr, func() any { return (pairp(rins) && alEq(alHead(alHead(rins)), alSym("br"))) })
		fm1 := func() any { if alTruthy(ftP) { return alPut(fallM, alWrap((bid + 1)), true) }; return fallM }()
		rc1 := func() any {
			if pairp(succs) {
				l := alHead(succs)
				c := alGet(refCnt, l)
				return alPut(refCnt, l, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }())
			} else {
				return refCnt
			}
		}()
		return xaBeA64PeepSinkScan(alTail(revBlks), rc1, fm1, brP)
	}
}

// Search up to `fuel` instructions before a conditional branch in reversed block `rem` for a dead-on-fallthrough
// `(movz/movn d imm hw)` (`0 <= d <= 25`) safe to sink into unique target `tbid`; returns `(cons mov-ins new-rem)` or nil.
func xaBeA64PeepSinkFind(rem any, brRead any, ftLive any, tgtLive any, blUse any, trapLive any, callUseM any, fuel any, midsTouch any, skippedRev any) any {
	if ((rem == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(rem)
		op := alHead(ins)
		if (alEq(op, alSym("movz")) || alEq(op, alSym("movn"))) {
			d := alHead(alTail(ins))
			dbit := xaBeA64PeepGbit(d)
			if ((d >= 0) &&
				(d <= 25) &&
				((brRead & dbit) == 0) &&
				((midsTouch & dbit) == 0) &&
				((ftLive & dbit) == 0) &&
				(!((tgtLive & dbit) == 0))) {
				return alCons(ins, xaRevPrepend(skippedRev, alTail(rem)))
			} else {
				return nil
			}
		} else if (alTruthy(xaBeA64PeepPureCmpP(op)) || alTruthy(xaBeA64PeepPureRegMidP(ins))) {
			ud := xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM)
			mt := (midsTouch | ((ud & 536870911) | alShr(ud, 29)))
			return xaBeA64PeepSinkFind(
				alTail(rem),
				brRead,
				ftLive,
				tgtLive,
				blUse,
				trapLive,
				callUseM,
				alWrap((fuel - 1)),
				mt,
				alCons(ins, skippedRev),
			)
		} else {
			return nil
		}
	}
}

// Splice `mov-ins` right after the single leading `(lbl ...)` of forward list `fwd`, returning reversed block instructions.
func xaBeA64PeepSpliceFwd(fwd any, movIns any, acc any) any {
	if (pairp(fwd) && alEq(alHead(alHead(fwd)), alSym("lbl"))) {
		return xaRevPrepend(alTail(fwd), alCons(movIns, alCons(alHead(fwd), acc)))
	} else {
		return xaRevPrepend(fwd, alCons(movIns, acc))
	}
}

// First pass of `sink-movz`: strip sinkable `movz`/`movn` from source blocks and collect `tbid -> mov-ins` in `splice-m`.
// Refuses entry block 0, fallthrough targets, multi-label/non-local blocks (`fall-m`), and blocks with no fallthrough successor.
func xaBeA64PeepSinkCollect(revBlks any, maxBid any, lblM any, linM any, refCnt any, fallM any, blUse any, trapLive any, callUseM any, spliceM any, acc any) any {
	if (revBlks == nil) {
		return alCons(reverse(acc), spliceM)
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		rins := nth(1, blk)
		succs := nth(4, blk)
		ftP := nth(6, blk)
		tgt := func() any { if (alTruthy(ftP) && (bid < maxBid) && pairp(succs) && (alTail(succs) == nil)) { return alHead(succs) }; return nil }()
		tbid := func() any { if (alTruthy(xaBeX64PeepLocalLblP(tgt)) && alEqual(alGet(refCnt, tgt), 1)) { return alGet(lblM, tgt) }; return nil }()
		if ((!(tbid == nil)) &&
			(!(tbid == bid)) &&
			(!(alHas(fallM, tbid))) &&
			(!(alHas(spliceM, tbid))) &&
			pairp(rins) &&
			pairp(alTail(rins))) {
			br := alHead(rins)
			brRead := (xaBeA64PeepLiveUd(br, blUse, trapLive, callUseM) & 536870911)
			fl0 := xaBeA64PeepLinRef(linM, alWrap((bid + 1)))
			tl0 := xaBeA64PeepLinRef(linM, tbid)
			hit := xaBeA64PeepSinkFind(alTail(rins), brRead, fl0, tl0, blUse, trapLive, callUseM, 3, 0, nil)
			if (hit == nil) {
				return xaBeA64PeepSinkCollect(
					alTail(revBlks),
					maxBid,
					lblM,
					linM,
					refCnt,
					fallM,
					blUse,
					trapLive,
					callUseM,
					spliceM,
					alCons(blk, acc),
				)
			} else {
				nblk := []any{bid, alCons(br, alTail(hit)), nth(2, blk), nth(3, blk), succs, nth(5, blk), ftP}
				return xaBeA64PeepSinkCollect(
					alTail(revBlks),
					maxBid,
					lblM,
					linM,
					refCnt,
					fallM,
					blUse,
					trapLive,
					callUseM,
					alPut(spliceM, tbid, alHead(hit)),
					alCons(nblk, acc),
				)
			}
		} else {
			return xaBeA64PeepSinkCollect(
				alTail(revBlks),
				maxBid,
				lblM,
				linM,
				refCnt,
				fallM,
				blUse,
				trapLive,
				callUseM,
				spliceM,
				alCons(blk, acc),
			)
		}
	}
}

// Second pass of `sink-movz`: insert each sunk `movz`/`movn` at the entry of its unique target block.
func xaBeA64PeepSinkApply(revBlks any, spliceM any, acc any) any {
	if (revBlks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		if alHas(spliceM, bid) {
			nrins := xaBeA64PeepSpliceFwd(reverse(nth(1, blk)), alGet(spliceM, bid), nil)
			nblk := []any{bid, nrins, nth(2, blk), nth(3, blk), nth(4, blk), nth(5, blk), nth(6, blk)}
			return xaBeA64PeepSinkApply(alTail(revBlks), spliceM, alCons(nblk, acc))
		} else {
			return xaBeA64PeepSinkApply(alTail(revBlks), spliceM, alCons(blk, acc))
		}
	}
}

// Sink dead-on-fallthrough `movz`/`movn` across `0..2` pure ops + conditional branch into single-label unique-pred targets.
func xaBeA64PeepSinkMovz(revBlks any, lblM any, linM any, blUse any, trapLive any, callUseM any) any {
	if (revBlks == nil) {
		return revBlks
	} else {
		maxBid := nth(0, alHead(revBlks))
		bad0 := xaBeA64PeepSinkBadLbls(mapKeys(lblM), lblM, map[any]any{}, alPut(map[any]any{}, 0, true))
		sc := xaBeA64PeepSinkScan(revBlks, map[any]any{}, bad0, nil)
		if alTruthy(nth(2, sc)) {
			return revBlks
		} else {
			col := xaBeA64PeepSinkCollect(
				revBlks,
				maxBid,
				lblM,
				linM,
				nth(0, sc),
				nth(1, sc),
				blUse,
				trapLive,
				callUseM,
				map[any]any{},
				nil,
			)
			if (alLen(alTail(col)) == 0) {
				return revBlks
			} else {
				return xaBeA64PeepSinkApply(alHead(col), alTail(col), nil)
			}
		}
	}
}

// Global 29-bit fixnum liveness + backward DCE + cross-insn retargeting + dead-temp fusion + movz sinking pass.
// Non-catch `bl`/`blr`/traps keep GC roots `x19..x22` and `x26..x28` live (`477630463`/`477626369`; `rt_gc_entry` scans them); catch adds `x23..x25`.
// `raw-mv-p` keeps `x1..x7` live at every `(ret)` even when `(str-x 31 28 224)` ran earlier in the same block.
func xaBeA64PeepDceRetargetEx(ir any, flagM any, callUseM any, rawMvP any) any {
	sp0 := xaBeA64PeepSplitBlksEx(
		ir,
		0,
		nil,
		nil,
		nil,
		0,
		0,
		477630463,
		477626369,
		callUseM,
		rawMvP,
		nil,
		map[any]any{},
		nil,
	)
	ladrP := nth(2, sp0)
	blUse := func() any { if alTruthy(ladrP) { return 536350719 }; return 477630463 }()
	trapLive := func() any { if alTruthy(ladrP) { return 536346625 }; return 477626369 }()
	sp := func() any {
		if alTruthy(ladrP) {
			return xaBeA64PeepSplitBlksEx(
				ir,
				0,
				nil,
				nil,
				nil,
				0,
				0,
				536350719,
				536346625,
				callUseM,
				rawMvP,
				nil,
				map[any]any{},
				nil,
			)
		} else {
			return sp0
		}
	}()
	revBlks := nth(0, sp)
	lblM := nth(1, sp)
	if (revBlks == nil) {
		return ir
	} else if ((alTail(revBlks) == nil) && (nth(4, alHead(revBlks)) == nil)) {
		return xaBeA64PeepBwdBlk(
			nth(1, alHead(revBlks)),
			nth(5, alHead(revBlks)),
			nil,
			nil,
			blUse,
			trapLive,
			callUseM,
			flagM,
			true,
		)
	} else {
		linM := xaBeA64PeepLiveSolve(revBlks, lblM, map[any]any{}, trapLive, callUseM, 8)
		rblks1 := func() any { if alTruthy(ladrP) { return revBlks }; return xaBeA64PeepSinkMovz(revBlks, lblM, linM, blUse, trapLive, callUseM) }()
		return xaBeA64PeepBwdAll(rblks1, lblM, linM, blUse, trapLive, callUseM, flagM, nil)
	}
}

// Fast pre-scan for `[x28+224]` MV-marker CFG pass: returns `(cons has-clr-p x28-escaped-p)`.
func xaBeA64MvPrescan(xs any, hasClr any) any {
	if (xs == nil) {
		return alCons(hasClr, nil)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alEq(op, alSym("str-x")) &&
			alEqual(nth(1, ins), 31) &&
			alEqual(nth(2, ins), 28) &&
			alEqual(nth(3, ins), 224)) {
			return xaBeA64MvPrescan(alTail(xs), true)
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"):
				return alEqual(nth(2, ins), 28)
			case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"):
				return (alEqual(nth(2, ins), 28) || alEqual(nth(3, ins), 28))
			case alSym("str-x"), alSym("stur-x"):
				return (alEqual(nth(1, ins), 28) && (!(alEqual(nth(2, ins), 29))))
			default:
				return nil
			}
		}()) {
			return alCons(nil, true)
		} else {
			return xaBeA64MvPrescan(alTail(xs), hasClr)
		}
	}
}

// Split IR into basic blocks `(bid fwd-insns succ-lbls ft-p term-kind)` + `(lbl-m . bad-in-m)` for MV-clear CFG analysis.
// `term-kind`: `'normal`, `'ret`, `'ext-jmp`, `'brk`, `'br`.
func xaBeA64MvSplit(xs any, bid any, curRev any, curNonlbl any, lblM any, badM any, acc any) any {
	if (xs == nil) {
		acc1 := func() any { if (curRev == nil) { return acc }; return alCons([]any{bid, reverse(curRev), nil, nil, alSym("ext-jmp")}, acc) }()
		return []any{reverse(acc1), lblM, badM}
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			l := nth(1, ins)
			bm1 := func() any { if (!alTruthy(xaBeX64PeepLocalLblP(l))) { return alPut(badM, l, true) }; return badM }()
			if alTruthy(curNonlbl) {
				nbid := alWrap((bid + 1))
				return xaBeA64MvSplit(
					r1,
					nbid,
					[]any{ins},
					nil,
					alPut(lblM, l, nbid),
					bm1,
					alCons([]any{bid, reverse(curRev), nil, true, alSym("normal")}, acc),
				)
			} else {
				return xaBeA64MvSplit(r1, bid, alCons(ins, curRev), nil, alPut(lblM, l, bid), bm1, acc)
			}
		case alSym("b"), alSym("b-far"):
			return xaBeA64MvSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, reverse(alCons(ins, curRev)), []any{nth(1, ins)}, nil, alSym("normal")}, acc),
			)
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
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
			return xaBeA64MvSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, reverse(alCons(ins, curRev)), []any{tgt}, true, alSym("normal")}, acc),
			)
		case alSym("ret"):
			return xaBeA64MvSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, reverse(alCons(ins, curRev)), nil, nil, alSym("ret")}, acc),
			)
		case alSym("brk"):
			return xaBeA64MvSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, reverse(alCons(ins, curRev)), nil, nil, alSym("brk")}, acc),
			)
		case alSym("br"):
			return xaBeA64MvSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, reverse(alCons(ins, curRev)), nil, nil, alSym("br")}, acc),
			)
		case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
			return xaBeA64MvSplit(r1, bid, alCons(ins, curRev), true, lblM, alPut(badM, nth(2, ins), true), acc)
		case alSym("adr-str-x"):
			return xaBeA64MvSplit(r1, bid, alCons(ins, curRev), true, lblM, alPut(badM, nth(3, ins), true), acc)
		case alSym("u64-lbl"), alSym("addr"):
			return xaBeA64MvSplit(r1, bid, alCons(ins, curRev), true, lblM, alPut(badM, nth(1, ins), true), acc)
		default:
			return xaBeA64MvSplit(r1, bid, alCons(ins, curRev), true, lblM, badM, acc)
		}
	}
}

// Check whether `ins` is a non-frame store that conservatively clears forward `mvclr`.
func xaBeA64MvNonfpStoreP(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"):
		return (!(alEqual(nth(2, ins), 29)))
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("adr-str-x"):
		return true
	case alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"):
		return (!(alEqual(nth(3, ins), 29)))
	default:
		return nil
	}
}

// Check whether any leading `(lbl ...)` of `fwd` is marked in `bad-m`.
func xaBeA64MvLeadingBadP(fwd any, badM any) any {
	if ((fwd == nil) || (!(alEq(alHead(alHead(fwd)), alSym("lbl"))))) {
		return nil
	} else if alHas(badM, nth(1, alHead(fwd))) {
		return true
	} else {
		return xaBeA64MvLeadingBadP(alTail(fwd), badM)
	}
}

// Check whether all predecessors of `bid` currently have `out[pred] == t`.
func xaBeA64MvAllPredsTP(ps any, outM any) any {
	if (ps == nil) {
		return true
	} else if (!(alTruthy(alGet(outM, alHead(ps))))) {
		return nil
	} else {
		return xaBeA64MvAllPredsTP(alTail(ps), outM)
	}
}

// Initialize forward `mvclr` in/out maps optimistically (`t` for non-entry blocks with >=1 pred, else `nil`).
func xaBeA64MvFwdInit(sums any, predsM any, badBids any, inM any, outM any) any {
	if (sums == nil) {
		return alCons(inM, outM)
	} else {
		s := alHead(sums)
		bid := nth(0, s)
		vIn := ((!(alHas(badBids, bid))) && pairp(alGet(predsM, bid)))
		vOut := func() any { if alTruthy(vIn) { return nth(2, s) }; return nth(1, s) }()
		return xaBeA64MvFwdInit(alTail(sums), predsM, badBids, alPut(inM, bid, vIn), alPut(outM, bid, vOut))
	}
}

// One forward monotone sweep updating `in-m` and `out-m`, returning `(list changed-p in-m out-m)`.
func xaBeA64MvFwdSweep(sums any, predsM any, badBids any, inM any, outM any, chg any) any {
	if (sums == nil) {
		return []any{chg, inM, outM}
	} else {
		s := alHead(sums)
		bid := nth(0, s)
		oldIn := alGet(inM, bid)
		newIn := alAnd(
			(!(alHas(badBids, bid))),
			func() any {
				return alAnd(
					pairp(alGet(predsM, bid)),
					func() any {
						return xaBeA64MvAllPredsTP(alGet(predsM, bid), outM)
					},
				)
			},
		)
		newOut := func() any { if alTruthy(newIn) { return nth(2, s) }; return nth(1, s) }()
		oldOut := alGet(outM, bid)
		if (alEq(oldIn, newIn) && alEq(oldOut, newOut)) {
			return xaBeA64MvFwdSweep(alTail(sums), predsM, badBids, inM, outM, chg)
		} else {
			return xaBeA64MvFwdSweep(
				alTail(sums),
				predsM,
				badBids,
				alPut(inM, bid, newIn),
				alPut(outM, bid, newOut),
				true,
			)
		}
	}
}

// Iterate forward `mvclr` fixpoint up to `iters` sweeps, falling back safely to all-nil on non-convergence.
func xaBeA64MvFwdSolve(sums any, predsM any, badBids any, inM any, outM any, iters any) any {
	if (iters <= 0) {
		return map[any]any{}
	} else {
		r := xaBeA64MvFwdSweep(sums, predsM, badBids, inM, outM, nil)
		if (!(alTruthy(nth(0, r)))) {
			return nth(1, r)
		} else {
			return xaBeA64MvFwdSolve(sums, predsM, badBids, nth(1, r), nth(2, r), alWrap((iters - 1)))
		}
	}
}

// Backward `[x28+224]` liveness transfer across one reversed instruction list; drops dead `(str-x 31 28 224)` when `rewrite-p`.
func xaBeA64MvBwdBlk(revInsns any, live any, svM any, rewriteP any, out any) any {
	if (revInsns == nil) {
		return alCons(live, out)
	} else {
		ins := alHead(revInsns)
		op := alHead(ins)
		if (alEq(op, alSym("str-x")) && alEqual(nth(2, ins), 28) && alEqual(nth(3, ins), 224)) {
			isClr := alEqual(nth(1, ins), 31)
			if (alTruthy(rewriteP) && alTruthy(isClr) && (!alTruthy(live))) {
				return xaBeA64MvBwdBlk(alTail(revInsns), nil, svM, rewriteP, out)
			} else {
				return xaBeA64MvBwdBlk(
					alTail(revInsns),
					nil,
					svM,
					rewriteP,
					func() any { if alTruthy(rewriteP) { return alCons(ins, out) }; return out }(),
				)
			}
		} else if (alEq(op, alSym("stur-x")) && alEqual(nth(2, ins), 28) && alEqual(nth(3, ins), 224)) {
			return xaBeA64MvBwdBlk(
				alTail(revInsns),
				nil,
				svM,
				rewriteP,
				func() any { if alTruthy(rewriteP) { return alCons(ins, out) }; return out }(),
			)
		} else if ((alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x"))) &&
			alEqual(nth(2, ins), 28) &&
			alEqual(nth(3, ins), 224)) {
			return xaBeA64MvBwdBlk(
				alTail(revInsns),
				true,
				svM,
				rewriteP,
				func() any { if alTruthy(rewriteP) { return alCons(ins, out) }; return out }(),
			)
		} else if (alEq(op, alSym("ldp-off")) &&
			alEqual(nth(3, ins), 28) &&
			(alEqual(nth(4, ins), 28) || alEqual(nth(4, ins), 27))) {
			return xaBeA64MvBwdBlk(
				alTail(revInsns),
				true,
				svM,
				rewriteP,
				func() any { if alTruthy(rewriteP) { return alCons(ins, out) }; return out }(),
			)
		} else if alEq(op, alSym("bl")) {
			tgt := nth(1, ins)
			nlive := func() any {
				if alTruthy(xaBeA64PeepNoreturnTrapP(tgt)) {
					return nil
				} else if (alTruthy(xaBeA64PeepRtSvP(tgt)) ||
					((!(svM == nil)) && (!(alEq(svM, true))) && alHas(svM, tgt))) {
					return nil
				} else if (stringp(tgt) && alTruthy(xaBeA64StrPfxP(tgt, "xfn_"))) {
					return live
				} else {
					return true
				}
			}()
			return xaBeA64MvBwdBlk(
				alTail(revInsns),
				nlive,
				svM,
				rewriteP,
				func() any { if alTruthy(rewriteP) { return alCons(ins, out) }; return out }(),
			)
		} else if (alEq(op, alSym("blr")) || alEq(op, alSym("svc"))) {
			return xaBeA64MvBwdBlk(
				alTail(revInsns),
				true,
				svM,
				rewriteP,
				func() any { if alTruthy(rewriteP) { return alCons(ins, out) }; return out }(),
			)
		} else {
			return xaBeA64MvBwdBlk(
				alTail(revInsns),
				live,
				svM,
				rewriteP,
				func() any { if alTruthy(rewriteP) { return alCons(ins, out) }; return out }(),
			)
		}
	}
}

// Read one block's 1-bit `[x28+224]` live-in boolean from either a dense `i64-vec` or sparse map.
// local
func xaBeA64MvLinP(linTbl any, bid any) any {
	if mapp(linTbl) {
		return (!(alGet(linTbl, bid) == nil))
	} else {
		return ((bid >= 0) && (bid < alLen(linTbl)) && (!(alVecRef(linTbl, bid) == 0)))
	}
}

// Compute backward `[x28+224]` `live-out` for one block.
func xaBeA64MvBwdLout(blk any, lblM any, linM any) any {
	tk := nth(4, blk)
	if alEq(tk, alSym("brk")) {
		return nil
	} else if (alEq(tk, alSym("ret")) || alEq(tk, alSym("ext-jmp")) || alEq(tk, alSym("br"))) {
		return true
	} else {
		ftLive := func() any { if alTruthy(nth(3, blk)) { return xaBeA64MvLinP(linM, alWrap((nth(0, blk) + 1))) }; return nil }()
		succs := nth(2, blk)
		if (succs == nil) {
			return ftLive
		} else {
			tbid := alGet(lblM, alHead(succs))
			if (!(tbid == nil)) {
				return alOr(ftLive, func() any { return xaBeA64MvLinP(linM, tbid) })
			} else if alTruthy(xaBeA64PeepNoreturnTrapP(alHead(succs))) {
				return ftLive
			} else {
				return true
			}
		}
	}
}

// Single-pass split for MV-clear CFG analysis storing reversed per-block instructions to avoid repeated `reverse`.
// Each block is `(bid rev-insns succ-lbls ft-p term-kind)`.
// local
func xaBeA64MvSplitRev(xs any, bid any, curRev any, curNonlbl any, lblM any, badM any, acc any) any {
	if (xs == nil) {
		acc1 := func() any { if (curRev == nil) { return acc }; return alCons([]any{bid, curRev, nil, nil, alSym("ext-jmp")}, acc) }()
		return []any{acc1, lblM, badM}
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			l := alHead(alTail(ins))
			bm1 := func() any { if (!alTruthy(xaBeX64PeepLocalLblP(l))) { return alPut(badM, l, true) }; return badM }()
			if alTruthy(curNonlbl) {
				nbid := alWrap((bid + 1))
				return xaBeA64MvSplitRev(
					r1,
					nbid,
					[]any{ins},
					nil,
					alPut(lblM, l, nbid),
					bm1,
					alCons([]any{bid, curRev, nil, true, alSym("normal")}, acc),
				)
			} else {
				return xaBeA64MvSplitRev(r1, bid, alCons(ins, curRev), nil, alPut(lblM, l, bid), bm1, acc)
			}
		case alSym("b"), alSym("b-far"):
			return xaBeA64MvSplitRev(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, alCons(ins, curRev), []any{alHead(alTail(ins))}, nil, alSym("normal")}, acc),
			)
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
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
			return xaBeA64MvSplitRev(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, alCons(ins, curRev), []any{tgt}, true, alSym("normal")}, acc),
			)
		case alSym("ret"):
			return xaBeA64MvSplitRev(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, alCons(ins, curRev), nil, nil, alSym("ret")}, acc),
			)
		case alSym("brk"):
			return xaBeA64MvSplitRev(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, alCons(ins, curRev), nil, nil, alSym("brk")}, acc),
			)
		case alSym("br"):
			return xaBeA64MvSplitRev(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				lblM,
				badM,
				alCons([]any{bid, alCons(ins, curRev), nil, nil, alSym("br")}, acc),
			)
		case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
			return xaBeA64MvSplitRev(r1, bid, alCons(ins, curRev), true, lblM, alPut(badM, nth(2, ins), true), acc)
		case alSym("adr-str-x"):
			return xaBeA64MvSplitRev(r1, bid, alCons(ins, curRev), true, lblM, alPut(badM, nth(3, ins), true), acc)
		case alSym("u64-lbl"), alSym("addr"):
			return xaBeA64MvSplitRev(
				r1,
				bid,
				alCons(ins, curRev),
				true,
				lblM,
				alPut(badM, alHead(alTail(ins)), true),
				acc,
			)
		default:
			return xaBeA64MvSplitRev(r1, bid, alCons(ins, curRev), true, lblM, badM, acc)
		}
	}
}

// Check whether any leading `(lbl ...)` of reversed block `rev-insns` (at the tail of `rev-insns`) is in `bad-m`.
// Walk `rev-insns` once from end to start, recording the last-seen label badness and the first non-id forward effect:
// returns `(list has-bad-lbl fwd-eff has-clr-p)` where `fwd-eff` is `'t`, `'nil`, or `'id`.
// local
func xaBeA64MvRevSummary(rins any, badM any, svM any, eff any, hasClr any) any {
	if (rins == nil) {
		return []any{nil, eff, hasClr}
	} else {
		ins := alHead(rins)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			if alHas(badM, alHead(alTail(ins))) {
				return []any{true, eff, hasClr}
			} else {
				return xaBeA64MvRevSummary(alTail(rins), badM, svM, eff, hasClr)
			}
		} else if (alEq(op, alSym("str-x")) &&
			alEqual(alHead(alTail(ins)), 31) &&
			alEqual(nth(2, ins), 28) &&
			alEqual(nth(3, ins), 224)) {
			return xaBeA64MvRevSummary(
				alTail(rins),
				badM,
				svM,
				func() any { if alEq(eff, alSym("id")) { return true }; return eff }(),
				true,
			)
		} else if (!(alEq(eff, alSym("id")))) {
			return xaBeA64MvRevSummary(alTail(rins), badM, svM, eff, hasClr)
		} else if alEq(op, alSym("bl")) {
			tgt := alHead(alTail(ins))
			ne := func() any {
				if (alTruthy(xaBeA64PeepRtSvP(tgt)) ||
					((!(svM == nil)) && (!(alEq(svM, true))) && alHas(svM, tgt))) {
					return true
				} else {
					return nil
				}
			}()
			return xaBeA64MvRevSummary(alTail(rins), badM, svM, ne, hasClr)
		} else if (alEq(op, alSym("blr")) || alEq(op, alSym("svc")) || alTruthy(xaBeA64MvNonfpStoreP(ins))) {
			return xaBeA64MvRevSummary(alTail(rins), badM, svM, nil, hasClr)
		} else {
			return xaBeA64MvRevSummary(alTail(rins), badM, svM, eff, hasClr)
		}
	}
}

// Forward MV-marker rewrite returning reversed block instructions directly (avoids double `reverse`).
// local
func xaBeA64MvFwdBlkRev(insns any, mv any, svM any, acc any) any {
	if (insns == nil) {
		return acc
	} else {
		ins := alHead(insns)
		op := alHead(ins)
		if (alEq(op, alSym("str-x")) &&
			alEqual(alHead(alTail(ins)), 31) &&
			alEqual(nth(2, ins), 28) &&
			alEqual(nth(3, ins), 224)) {
			if alTruthy(mv) {
				return xaBeA64MvFwdBlkRev(alTail(insns), true, svM, acc)
			} else {
				return xaBeA64MvFwdBlkRev(alTail(insns), true, svM, alCons(ins, acc))
			}
		} else if alEq(op, alSym("bl")) {
			tgt := alHead(alTail(ins))
			mv1 := alOr(
				xaBeA64PeepRtSvP(tgt),
				func() any {
					return ((!(svM == nil)) && (!(alEq(svM, true))) && alHas(svM, tgt))
				},
			)
			return xaBeA64MvFwdBlkRev(alTail(insns), mv1, svM, alCons(ins, acc))
		} else if (alEq(op, alSym("blr")) || alEq(op, alSym("svc")) || alTruthy(xaBeA64MvNonfpStoreP(ins))) {
			return xaBeA64MvFwdBlkRev(alTail(insns), nil, svM, alCons(ins, acc))
		} else {
			return xaBeA64MvFwdBlkRev(alTail(insns), mv, svM, alCons(ins, acc))
		}
	}
}

// Build forward summaries, predecessor map, conservative `bad-bids`, and `has-clr` block set in one pass over `rev-blks`.
// local
func xaBeA64MvFwdPrep(revBlks any, lblM any, badM any, svM any, predsM any, badBids any, clrM any, sums any) any {
	if (revBlks == nil) {
		return []any{predsM, badBids, sums, clrM}
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		rins := nth(1, blk)
		succs := nth(2, blk)
		ftP := nth(3, blk)
		sum := xaBeA64MvRevSummary(rins, badM, svM, alSym("id"), nil)
		badLblP := nth(0, sum)
		eff := nth(1, sum)
		hasClr := nth(2, sum)
		r0 := alEq(eff, true)
		r1 := (!(alEq(eff, nil)))
		bb1 := func() any { if ((bid == 0) || alTruthy(badLblP)) { return alPut(badBids, bid, true) }; return badBids }()
		cm1 := func() any { if alTruthy(hasClr) { return alPut(clrM, bid, true) }; return clrM }()
		pm1 := func() any {
			if alTruthy(ftP) {
				nb := alWrap((bid + 1))
				return alPut(predsM, nb, alCons(bid, alGet(predsM, nb)))
			} else {
				return predsM
			}
		}()
		pm2 := func() any {
			if pairp(succs) {
				tbid := alGet(lblM, alHead(succs))
				if (tbid == nil) {
					return pm1
				} else {
					return alPut(pm1, tbid, alCons(bid, alGet(pm1, tbid)))
				}
			} else {
				return pm1
			}
		}()
		return xaBeA64MvFwdPrep(
			alTail(revBlks),
			lblM,
			badM,
			svM,
			pm2,
			bb1,
			cm1,
			alCons([]any{bid, r0, r1}, sums),
		)
	}
}

// Rewrite `rev-blks` forward only on blocks present in `clr-m` (containing `(str-x 31 28 224)`), keeping reversed insns.
// local
func xaBeA64MvFwdRewriteRev(revBlks any, inM any, clrM any, svM any, acc any) any {
	if (revBlks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		if (!(alHas(clrM, bid))) {
			return xaBeA64MvFwdRewriteRev(alTail(revBlks), inM, clrM, svM, alCons(blk, acc))
		} else {
			nrins := xaBeA64MvFwdBlkRev(reverse(nth(1, blk)), (!(alGet(inM, bid) == nil)), svM, nil)
			nblk := []any{bid, nrins, nth(2, blk), nth(3, blk), nth(4, blk)}
			return xaBeA64MvFwdRewriteRev(alTail(revBlks), inM, clrM, svM, alCons(nblk, acc))
		}
	}
}

// Summarize one reversed block's backward `[x28+224]` liveness transfer as `'live`, `'dead`, or `'pass`.
// local
func xaBeA64MvBwdBlkEff(revInsns any, st any, svM any) any {
	if (revInsns == nil) {
		return st
	} else {
		ins := alHead(revInsns)
		op := alHead(ins)
		if (alEq(op, alSym("str-x")) && alEqual(nth(2, ins), 28) && alEqual(nth(3, ins), 224)) {
			return xaBeA64MvBwdBlkEff(alTail(revInsns), alSym("dead"), svM)
		} else if (alEq(op, alSym("stur-x")) && alEqual(nth(2, ins), 28) && alEqual(nth(3, ins), 224)) {
			return xaBeA64MvBwdBlkEff(alTail(revInsns), alSym("dead"), svM)
		} else if ((alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x"))) &&
			alEqual(nth(2, ins), 28) &&
			alEqual(nth(3, ins), 224)) {
			return xaBeA64MvBwdBlkEff(alTail(revInsns), alSym("live"), svM)
		} else if (alEq(op, alSym("ldp-off")) &&
			alEqual(nth(3, ins), 28) &&
			(alEqual(nth(4, ins), 28) || alEqual(nth(4, ins), 27))) {
			return xaBeA64MvBwdBlkEff(alTail(revInsns), alSym("live"), svM)
		} else if alEq(op, alSym("bl")) {
			tgt := alHead(alTail(ins))
			nst := func() any {
				if alTruthy(xaBeA64PeepNoreturnTrapP(tgt)) {
					return alSym("dead")
				} else if (alTruthy(xaBeA64PeepRtSvP(tgt)) ||
					((!(svM == nil)) && (!(alEq(svM, true))) && alHas(svM, tgt))) {
					return alSym("dead")
				} else if (stringp(tgt) && alTruthy(xaBeA64StrPfxP(tgt, "xfn_"))) {
					return st
				} else {
					return alSym("live")
				}
			}()
			return xaBeA64MvBwdBlkEff(alTail(revInsns), nst, svM)
		} else if (alEq(op, alSym("blr")) || alEq(op, alSym("svc"))) {
			return xaBeA64MvBwdBlkEff(alTail(revInsns), alSym("live"), svM)
		} else {
			return xaBeA64MvBwdBlkEff(alTail(revInsns), st, svM)
		}
	}
}

// Precompute backward liveness summaries `(bid eff ft-bid tgt-bid const-lout)` once per block before fixpoint sweeps.
// local
func xaBeA64MvBwdPrep(revBlks any, lblM any, svM any, acc any) any {
	if (revBlks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		eff := xaBeA64MvBwdBlkEff(nth(1, blk), alSym("pass"), svM)
		tk := nth(4, blk)
		ftBid := func() any { if (alEq(tk, alSym("normal")) && alTruthy(nth(3, blk))) { return alWrap((bid + 1)) }; return -1 }()
		succs := nth(2, blk)
		tbid0 := func() any { if (alEq(tk, alSym("normal")) && pairp(succs)) { return alGet(lblM, alHead(succs)) }; return nil }()
		tgtBid := func() any { if (tbid0 == nil) { return -1 }; return tbid0 }()
		constLout := func() any {
			if alEq(tk, alSym("brk")) {
				return nil
			} else if (alEq(tk, alSym("ret")) || alEq(tk, alSym("ext-jmp")) || alEq(tk, alSym("br"))) {
				return true
			} else if (pairp(succs) && (tbid0 == nil) && (!alTruthy(xaBeA64PeepNoreturnTrapP(alHead(succs))))) {
				return true
			} else {
				return nil
			}
		}()
		return xaBeA64MvBwdPrep(
			alTail(revBlks),
			lblM,
			svM,
			alCons([]any{bid, eff, ftBid, tgtBid, constLout}, acc),
		)
	}
}

// One backward sweep over precomputed block summaries without rescanning or reversing block instructions.
// local
func xaBeA64MvBwdSweepSum(bsums any, linM any, chg any) any {
	if (bsums == nil) {
		return alCons(chg, linM)
	} else {
		bs := alHead(bsums)
		bid := nth(0, bs)
		eff := nth(1, bs)
		nlin := func() any {
			if alEq(eff, alSym("live")) {
				return true
			} else if alEq(eff, alSym("dead")) {
				return nil
			} else if alTruthy(nth(4, bs)) {
				return true
			} else {
				fb := nth(2, bs)
				tb := nth(3, bs)
				return (((fb >= 0) && (!(alGet(linM, fb) == nil))) || ((tb >= 0) && (!(alGet(linM, tb) == nil))))
			}
		}()
		old := (!(alGet(linM, bid) == nil))
		if alEq(old, nlin) {
			return xaBeA64MvBwdSweepSum(alTail(bsums), linM, chg)
		} else {
			return xaBeA64MvBwdSweepSum(alTail(bsums), alPut(linM, bid, nlin), true)
		}
	}
}

// Single tail-recursive dense backward `[x28+224]` liveness solver updating `!i64-vec` `lv` in place.
// local
// !unique: lv: !i64-vec
func xaBeA64MvBwdDense(cur any, bsums any, lv []int64, nb any, iters any, chg any) any {
	if (cur == nil) {
		if (!alTruthy(chg)) {
			return lv
		} else if (iters <= 1) {
			return nil
		} else {
			return xaBeA64MvBwdDense(bsums, bsums, lv, nb, alWrap((iters - 1)), nil)
		}
	} else {
		bs := alHead(cur)
		bid := nth(0, bs)
		eff := nth(1, bs)
		nval := func() any {
			if alEq(eff, alSym("live")) {
				return 1
			} else if alEq(eff, alSym("dead")) {
				return 0
			} else if alTruthy(nth(4, bs)) {
				return 1
			} else {
				fb := nth(2, bs)
				tb := nth(3, bs)
				if (((fb >= 0) && (fb < nb) && (!(alVecRef(lv, fb) == 0))) ||
					((tb >= 0) && (tb < nb) && (!(alVecRef(lv, tb) == 0)))) {
					return 1
				} else {
					return 0
				}
			}
		}()
		old := alVecRef(lv, bid)
		if (old == nval) {
			return xaBeA64MvBwdDense(alTail(cur), bsums, lv, nb, iters, chg)
		} else {
			return xaBeA64MvBwdDense(alTail(cur), bsums, i64VecSet(lv, bid, nval), nb, iters, true)
		}
	}
}

// Solve backward `[x28+224]` liveness fixpoint over precomputed summaries (dense `!i64-vec` for `<= 256` blocks).
// local
func xaBeA64MvBwdSolveSum(bsums any, linM any, iters any) any {
	nb := func() any { if (bsums == nil) { return 0 }; return alWrap((alHead(alHead(bsums)) + 1)) }()
	if (iters <= 0) {
		return nil
	} else if ((nb > 0) && (nb <= 256) && (alLen(linM) == 0)) {
		return xaBeA64MvBwdDense(bsums, bsums, i64VecMake(nb, 0), nb, iters, nil)
	} else {
		r := xaBeA64MvBwdSweepSum(bsums, linM, nil)
		if (!alTruthy(alHead(r))) {
			return alTail(r)
		} else {
			return xaBeA64MvBwdSolveSum(bsums, alTail(r), alWrap((iters - 1)))
		}
	}
}

// Rewrite all reversed blocks backward dropping dead `(str-x 31 28 224)` directly onto forward accumulator `acc`.
// local
func xaBeA64MvBwdEmitRev(revBlks any, lblM any, linM any, svM any, acc any) any {
	if (revBlks == nil) {
		return acc
	} else {
		blk := alHead(revBlks)
		lout := xaBeA64MvBwdLout(blk, lblM, linM)
		res := xaBeA64MvBwdBlk(nth(1, blk), lout, svM, true, acc)
		return xaBeA64MvBwdEmitRev(alTail(revBlks), lblM, linM, svM, alTail(res))
	}
}

// Flatten reversed blocks (each holding reversed instructions) directly onto forward accumulator `acc`.
// local
func xaBeA64MvFlattenRev(revBlks any, acc any) any {
	if (revBlks == nil) {
		return acc
	} else {
		return xaBeA64MvFlattenRev(alTail(revBlks), xaRevPrepend(nth(1, alHead(revBlks)), acc))
	}
}

// Forward + backward CFG elimination of redundant and dead `[x28+224]` MV-marker clears (`str xzr, [x28, #224]`).
func xaBeA64PeepMvclrOpt(ir any, svM any) any {
	ps := xaBeA64MvPrescan(ir, nil)
	if ((!alTruthy(alHead(ps))) || alTruthy(alTail(ps))) {
		return ir
	} else {
		sp := xaBeA64MvSplitRev(ir, 0, nil, nil, map[any]any{}, map[any]any{}, nil)
		revBlks := nth(0, sp)
		lblM := nth(1, sp)
		badM := nth(2, sp)
		if (revBlks == nil) {
			return ir
		} else {
			fp := xaBeA64MvFwdPrep(revBlks, lblM, badM, svM, map[any]any{}, map[any]any{}, map[any]any{}, nil)
			predsM := nth(0, fp)
			badBids := nth(1, fp)
			sums := nth(2, fp)
			clrM := nth(3, fp)
			fi := xaBeA64MvFwdInit(sums, predsM, badBids, map[any]any{}, map[any]any{})
			finM := xaBeA64MvFwdSolve(sums, predsM, badBids, alHead(fi), alTail(fi), 10)
			revBlks1 := xaBeA64MvFwdRewriteRev(revBlks, finM, clrM, svM, nil)
			bsums := xaBeA64MvBwdPrep(revBlks1, lblM, svM, nil)
			linM := xaBeA64MvBwdSolveSum(bsums, map[any]any{}, 10)
			if (linM == nil) {
				return xaBeA64MvFlattenRev(revBlks1, nil)
			} else {
				return xaBeA64MvBwdEmitRev(revBlks1, lblM, linM, svM, nil)
			}
		}
	}
}

// Recognize a short, side-effect-free loop test followed by the fallthrough body label.
func xaBeA64PeepLoopTest(xs any, fuel any, revTest any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		exitLbl := xaBeA64PeepBrTgt(ins)
		if (alTruthy(xaBeX64PeepLocalLblP(exitLbl)) &&
			pairp(rest) &&
			alEq(alHead(alHead(rest)), alSym("lbl")) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(rest)))) &&
			(!(alTruthy(xaBeA64PeepLeadingLblP(rest, exitLbl))))) {
			back := xaBeA64PeepInvertBr(ins, nth(1, alHead(rest)))
			if (back == nil) {
				return nil
			} else {
				return []any{revTest, back, exitLbl, rest}
			}
		} else if ((fuel > 0) && alTruthy(xaBeA64PeepPureCmpP(alHead(ins)))) {
			return xaBeA64PeepLoopTest(rest, alWrap((fuel - 1)), alCons(ins, revTest))
		} else {
			return nil
		}
	}
}

// Find a nearby backedge to the test whose new fallthrough is the original exit.
func xaBeA64PeepLoopLatch(xs any, hdr any, exitLbl any, fuel any, revBody any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rest := alTail(xs)
		if (alEq(op, alSym("b")) &&
			alEqual(nth(1, ins), hdr) &&
			alTruthy(xaBeA64PeepLeadingLblP(rest, exitLbl))) {
			return alCons(revBody, rest)
		} else if (alEq(op, alSym("align8")) ||
			alEq(op, alSym("align16")) ||
			alEq(op, alSym("align32")) ||
			alEq(op, alSym("zeros")) ||
			alEq(op, alSym("u64-lbl")) ||
			alEq(op, alSym("addr")) ||
			alEq(op, alSym("u32")) ||
			alEq(op, alSym("u64")) ||
			(alEq(op, alSym("lbl")) && (!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))))))) {
			return nil
		} else {
			return xaBeA64PeepLoopLatch(rest, hdr, exitLbl, alWrap((fuel - 1)), alCons(ins, revBody))
		}
	}
}

// Zero-alloc prescan checking whether `xs` contains any rotatable loop header before copying.
// local
func xaBeA64PeepHasRotLoopP(xs any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		if (alEq(alHead(ins), alSym("lbl")) &&
			alTruthy(func() any {
				hdr := alHead(alTail(ins))
				return alAnd(
					xaBeX64PeepLocalLblP(hdr),
					func() any {
						return func() any {
							test := xaBeA64PeepLoopTest(rest, 2, nil)
							return ((!(test == nil)) &&
								(!(alEqual(hdr, nth(2, test)))) &&
								(!(xaBeA64PeepLoopLatch(nth(3, test), hdr, nth(2, test), 96, nil) == nil)))
						}()
					},
				)
			}())) {
			return true
		} else {
			return xaBeA64PeepHasRotLoopP(rest)
		}
	}
}

// Rewrite loop headers to their latches after confirming at least one loop qualifies.
// local
func xaBeA64PeepRotateLoopsGo(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		hdr := func() any { if alEq(alHead(ins), alSym("lbl")) { return alHead(alTail(ins)) }; return nil }()
		test := func() any { if alTruthy(xaBeX64PeepLocalLblP(hdr)) { return xaBeA64PeepLoopTest(rest, 2, nil) }; return nil }()
		exitLbl := func() any { if (test == nil) { return nil }; return nth(2, test) }()
		latch := func() any { if ((test == nil) || alEqual(hdr, exitLbl)) { return nil }; return xaBeA64PeepLoopLatch(nth(3, test), hdr, exitLbl, 96, nil) }()
		if (latch == nil) {
			return xaBeA64PeepRotateLoopsGo(rest, alCons(ins, acc))
		} else {
			prev := func() any { if (acc == nil) { return nil }; return alHead(alHead(acc)) }()
			entry := func() any {
				if alTruthy(func() any {
					__xar_case_k := prev
					switch __xar_case_k {
					case alSym("b"), alSym("b-far"), alSym("br"), alSym("ret"), alSym("brk"):
						return true
					default:
						return nil
					}
				}()) {
					return acc
				} else {
					return alCons([]any{alSym("b"), hdr}, acc)
				}
			}()
			body := xaAppendFast(alHead(latch), entry)
			end := alCons(nth(1, test), xaAppendFast(nth(0, test), alCons(ins, body)))
			return xaBeA64PeepRotateLoopsGo(alTail(latch), end)
		}
	}
}

// Move the header to its latch: initial entry jumps to the same test, while a body iteration falls into it.
// The loop's taken edge still tests the same values; no instruction, frame transition or safepoint is duplicated.
func xaBeA64PeepRotateLoops(xs any, acc any) any {
	if ((acc == nil) && (!alTruthy(xaBeA64PeepHasRotLoopP(xs)))) {
		return xs
	} else {
		return xaBeA64PeepRotateLoopsGo(xs, acc)
	}
}

// Traverse dense blocks with a visited bitmap; the unknown destination of an indirect branch is handled by the caller.
// local
// !unique: bits: !i64-vec
func xaBeA64PeepReachBits(wl any, blkV any, nb any, lblM any, bits []int64, nseen any) any {
	if (wl == nil) {
		return alCons(nseen, bits)
	} else {
		bid := alHead(wl)
		rem := alTail(wl)
		word := alShr(bid, 5)
		mask := alWrap(alShl(1, (bid & 31)))
		if ((bid >= nb) || (!((alVecRef(bits, word) & mask) == 0))) {
			return xaBeA64PeepReachBits(rem, blkV, nb, lblM, bits, nseen)
		} else {
			blk := alVecRef(blkV, bid)
			succs := nth(2, blk)
			w1 := func() any { if alTruthy(nth(3, blk)) { return alCons(alWrap((bid + 1)), rem) }; return rem }()
			tbid := func() any { if (succs == nil) { return nil }; return alGet(lblM, alHead(succs)) }()
			w2 := func() any { if (tbid == nil) { return w1 }; return alCons(tbid, w1) }()
			return xaBeA64PeepReachBits(
				w2,
				blkV,
				nb,
				lblM,
				i64VecSet(bits, word, (alVecRef(bits, word) | mask)),
				alWrap((nseen + 1)),
			)
		}
	}
}

// Collect roots (entry, public labels, address-taken labels) or bail out on an indirect branch.
// local
func xaBeA64PeepDeadRoots(blks any, badM any, roots any) any {
	if (blks == nil) {
		return roots
	} else if alEq(nth(4, alHead(blks)), alSym("br")) {
		return nil
	} else {
		blk := alHead(blks)
		bid := nth(0, blk)
		rootP := alOr((bid == 0), func() any { return xaBeA64MvLeadingBadP(nth(1, blk), badM) })
		return xaBeA64PeepDeadRoots(
			alTail(blks),
			badM,
			func() any { if alTruthy(rootP) { return alCons(bid, roots) }; return roots }(),
		)
	}
}

// Reassemble only marked blocks, preserving their original instruction order.
// local
func xaBeA64PeepEmitReach(blks any, bits any, acc any) any {
	if (blks == nil) {
		return acc
	} else {
		blk := alHead(blks)
		bid := alHead(blk)
		live := (alVecRef(bits, alShr(bid, 5)) & alWrap(alShl(1, (bid & 31))))
		return xaBeA64PeepEmitReach(
			alTail(blks),
			bits,
			func() any { if (live == 0) { return acc }; return xaAppendFast(nth(1, blk), acc) }(),
		)
	}
}

// Single-pass inductive reachability proof: if every block after an unconditional terminator starts with a
// non-local label or a label already targeted by an earlier (hence reachable) block, all blocks are reachable.
// `after-st`: `nil` (normal), `'term` (after unconditional terminator), `'lbl-bad` (unreferenced local lbl after term), `'lbl-ok`.
// local
func xaBeA64DdbAllReachP(xs any, afterSt any, fwdRefs any) any {
	if (xs == nil) {
		return (!(alEq(afterSt, alSym("lbl-bad"))))
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			l := alHead(alTail(ins))
			nst := func() any {
				if (afterSt == nil) {
					return nil
				} else if alEq(afterSt, alSym("lbl-ok")) {
					return alSym("lbl-ok")
				} else if ((!alTruthy(xaBeX64PeepLocalLblP(l))) || alHas(fwdRefs, l)) {
					return alSym("lbl-ok")
				} else {
					return alSym("lbl-bad")
				}
			}()
			return xaBeA64DdbAllReachP(rest, nst, fwdRefs)
		case alSym("br"):
			return true
		case alSym("b"), alSym("b-far"):
			if (alEq(afterSt, alSym("term")) || alEq(afterSt, alSym("lbl-bad"))) {
				return nil
			} else {
				l := alHead(alTail(ins))
				return xaBeA64DdbAllReachP(
					rest,
					alSym("term"),
					func() any { if alHas(fwdRefs, l) { return fwdRefs }; return alPut(fwdRefs, l, true) }(),
				)
			}
		case alSym("ret"), alSym("brk"):
			if (alEq(afterSt, alSym("term")) || alEq(afterSt, alSym("lbl-bad"))) {
				return nil
			} else {
				return xaBeA64DdbAllReachP(rest, alSym("term"), fwdRefs)
			}
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
			if (alEq(afterSt, alSym("term")) || alEq(afterSt, alSym("lbl-bad"))) {
				return nil
			} else {
				l := nth(2, ins)
				return xaBeA64DdbAllReachP(
					rest,
					nil,
					func() any { if alHas(fwdRefs, l) { return fwdRefs }; return alPut(fwdRefs, l, true) }(),
				)
			}
		case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("adr-str-x"):
			if (alEq(afterSt, alSym("term")) || alEq(afterSt, alSym("lbl-bad"))) {
				return nil
			} else {
				l := nth(3, ins)
				return xaBeA64DdbAllReachP(
					rest,
					nil,
					func() any { if alHas(fwdRefs, l) { return fwdRefs }; return alPut(fwdRefs, l, true) }(),
				)
			}
		case alSym("u64-lbl"), alSym("addr"):
			if (alEq(afterSt, alSym("term")) || alEq(afterSt, alSym("lbl-bad"))) {
				return nil
			} else {
				l := alHead(alTail(ins))
				return xaBeA64DdbAllReachP(
					rest,
					nil,
					func() any { if alHas(fwdRefs, l) { return fwdRefs }; return alPut(fwdRefs, l, true) }(),
				)
			}
		default:
			if (alEq(afterSt, alSym("term")) || alEq(afterSt, alSym("lbl-bad"))) {
				return nil
			} else {
				return xaBeA64DdbAllReachP(rest, nil, fwdRefs)
			}
		}
	}
}

// Strip blocks made unreachable by static branch folding (preserving entry, non-local/address-taken targets, and `br` functions).
func xaBeA64PeepStripDeadBlks(ir any) any {
	if ((ir == nil) || alTruthy(xaBeA64DdbAllReachP(ir, nil, map[any]any{}))) {
		return ir
	} else {
		sp := xaBeA64MvSplit(ir, 0, nil, nil, map[any]any{}, map[any]any{}, nil)
		blks := nth(0, sp)
		lblM := nth(1, sp)
		badM := nth(2, sp)
		if ((blks == nil) || (alTail(blks) == nil)) {
			return ir
		} else {
			roots := xaBeA64PeepDeadRoots(blks, badM, nil)
			if (roots == nil) {
				return ir
			} else {
				blkV := xaAirListToVec(blks)
				nb := alLen(blkV)
				live := xaBeA64PeepReachBits(roots, blkV, nb, lblM, i64VecMake(alShr(alWrap((nb + 31)), 5), 0), 0)
				if (alHead(live) == nb) {
					return ir
				} else {
					return xaBeA64PeepEmitReach(reverse(blks), alTail(live), nil)
				}
			}
		}
	}
}

// Collect block labels whose AIR block carries block parameters (so jump-threading never bypasses `csp-v1` renames).
func xaBeA64BpLblMap(blks any, i any, n any, blkLblMap any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		blk := xaAirVBlkAt(blks, i)
		return xaBeA64BpLblMap(
			blks,
			alWrap((i + 1)),
			n,
			blkLblMap,
			func() any { if pairp(xaAirBlkParams(blk)) { return alPut(acc, xaBeX64BlockLabel(blkLblMap, i), true) }; return acc }(),
		)
	}
}

// True when `r1` (tail after a local `(lbl L)`) begins with a threadable label/branch hitting a label in `bp-lbls`.
// local
func xaBeA64BpNextHitsP(r1 any, bpLbls any) any {
	if (r1 == nil) {
		return nil
	} else {
		nxt := alHead(r1)
		nop := alHead(nxt)
		aft := alTail(r1)
		fl := func() any { if (pairp(aft) && alEq(alHead(alHead(aft)), alSym("lbl"))) { return nth(1, alHead(aft)) }; return nil }()
		__xar_case_k := nop
		switch __xar_case_k {
		case alSym("lbl"), alSym("b"):
			return alHas(bpLbls, nth(1, nxt))
		case alSym("cbz"), alSym("cbnz"):
			return (alHas(bpLbls, nth(2, nxt)) || ((!(fl == nil)) && alHas(bpLbls, fl)))
		case alSym("tbz"), alSym("tbnz"):
			return (alHas(bpLbls, nth(3, nxt)) || ((!(fl == nil)) && alHas(bpLbls, fl)))
		default:
			return nil
		}
	}
}

// True when `(lbl L)` followed by `r1` must be guarded against jump-threading across a block-parameter edge.
// local
func xaBeA64BpLblGuardP(ins any, r1 any, bpLbls any) any {
	return alAnd(
		alEq(alHead(ins), alSym("lbl")),
		func() any {
			return alAnd(
				pairp(r1),
				func() any {
					return func() any {
						nop := alHead(alHead(r1))
						return alAnd(
							(alEq(nop, alSym("lbl")) ||
								alEq(nop, alSym("b")) ||
								alEq(nop, alSym("cbz")) ||
								alEq(nop, alSym("cbnz")) ||
								alEq(nop, alSym("tbz")) ||
								alEq(nop, alSym("tbnz"))),
							func() any {
								return alOr(alHas(bpLbls, nth(1, ins)), func() any { return xaBeA64BpNextHitsP(r1, bpLbls) })
							},
						)
					}()
				},
			)
		},
	)
}

// True when any local `(lbl L)` in `xs` needs a temporary guard against jump-threading across a block-param edge.
// local
func xaBeA64BpGuardNeededP(xs any, bpLbls any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else if alTruthy(xaBeA64BpLblGuardP(alHead(xs), alTail(xs), bpLbls)) {
		return true
	} else {
		return xaBeA64BpGuardNeededP(alTail(xs), bpLbls)
	}
}

// Insert sentinel `tok` (`(nop)`) right after every threadable label that enters or leaves a `bp-lbls` edge.
// local
func xaBeA64BpGuardInsert(xs any, bpLbls any, tok any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if alTruthy(xaBeA64BpLblGuardP(ins, r1, bpLbls)) {
			return xaBeA64BpGuardInsert(r1, bpLbls, tok, alCons(tok, alCons(ins, acc)))
		} else {
			return xaBeA64BpGuardInsert(r1, bpLbls, tok, alCons(ins, acc))
		}
	}
}

// Strip sentinel `tok` (by `eq` identity) from `xs`, preserving object identity on every real instruction.
// local
func xaBeA64BpGuardStrip(xs any, tok any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		return xaBeA64BpGuardStrip(
			alTail(xs),
			tok,
			func() any { if alEq(ins, tok) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// Run `xa-be-a64-peep-pair-ldst-ex-bp` while preventing `merge-epilogues` from threading or deduping across any `bp-lbls` edge.
func xaBeA64PeepPairLdstBp(xs any, fpOnly any, bpLbls any) any {
	if (alTruthy(fpOnly) || (bpLbls == nil) || (alLen(bpLbls) == 0)) {
		return xaBeA64PeepPairLdstExBp(xs, nil, fpOnly, bpLbls)
	} else if (!(alTruthy(xaBeA64BpGuardNeededP(xs, bpLbls)))) {
		return xaBeA64PeepPairLdstExBp(xs, nil, fpOnly, bpLbls)
	} else {
		tok := []any{alSym("nop")}
		return xaBeA64BpGuardStrip(
			xaBeA64PeepPairLdstExBp(xaBeA64BpGuardInsert(xs, bpLbls, tok, nil), nil, fpOnly, bpLbls),
			tok,
			nil,
		)
	}
}

// Keep only entries of `m` whose key and target label(s) are not in `drop-m` (tail-recursive helper over `ks`).
// local
func xaBeA64PeepDropKeysLoop(ks any, m any, dropM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		v := alGet(m, k)
		hit := alOr(
			alHas(dropM, k),
			func() any {
				return func() any { if pairp(v) { return (alHas(dropM, nth(3, v)) || ((!(nth(4, v) == nil)) && alHas(dropM, nth(4, v)))) }; return alHas(dropM, v) }()
			},
		)
		return xaBeA64PeepDropKeysLoop(
			alTail(ks),
			m,
			dropM,
			func() any { if alTruthy(hit) { return acc }; return alPut(acc, k, v) }(),
		)
	}
}

// Return `m` with every key in `drop-m` (or targeting a label in `drop-m`) removed.
func xaBeA64PeepDropKeys(m any, dropM any) any {
	if ((m == nil) || (dropM == nil) || (alLen(m) == 0) || (alLen(dropM) == 0)) {
		return m
	} else {
		return xaBeA64PeepDropKeysLoop(mapKeys(m), m, dropM, map[any]any{})
	}
}

// Thread local `L: b M` chains and known-condition branches without bypassing any block-parameter label in `bp-lbls`.
func xaBeA64PeepThreadJmpsBp(irList any, bpLbls any) any {
	r := xaBeA64PeepBuildJmpMapEx(irList, map[any]any{}, map[any]any{}, nil)
	jm := xaBeA64PeepDropKeys(nth(0, r), bpLbls)
	cm := xaBeA64PeepDropKeys(nth(1, r), bpLbls)
	hasJm := (alLen(jm) > 0)
	hasCm := (alLen(cm) > 0)
	if (alTruthy(hasJm) || alTruthy(hasCm) || alTruthy(nth(2, r))) {
		return xaBeA64PeepRewriteJmpsEx(
			irList,
			func() any { if alTruthy(hasJm) { return jm }; return nil }(),
			func() any { if alTruthy(hasCm) { return cm }; return nil }(),
			nil,
		)
	} else {
		return irList
	}
}

// Run loop layout, jump-threading (preserving `bp-lbls`), label stripping, forward edge/const/tag/range peephole,
// unreachable-block stripping, global 29-bit liveness DCE/retarget/fusion/movz-sinking, and CFG `[x28+224]` MV-clear DSE.
// When `raw-mv-p` is true, suppresses single-GPR `ret1-m` folds and preserves `x1..x7` at every `(ret)`.
func xaBeA64PeepholeCoreSvBp(irList any, safeSlotMin any, hasJtblP any, callUseM any, svM any, rawMvP any, bpLbls any) any {
	if (irList == nil) {
		return irList
	} else {
		ir0 := func() any { if alTruthy(hasJtblP) { return irList }; return xaBeA64PeepRotateLoops(irList, nil) }()
		ir1 := xaBeA64PeepThreadJmpsBp(ir0, bpLbls)
		info := xaBeA64PeepLabelInfoEx(
			ir1,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		ir1s := xaBeA64PeepStripUnrefLbls(ir1, nth(0, info))
		x16Ok := (!(alTruthy(xaBeA64PeepX16UeP(ir1s, nil))))
		cfg := []any{
			nth(0, info),
			nth(1, info),
			func() any { if alTruthy(rawMvP) { return map[any]any{} }; return nth(2, info) }(),
			nth(3, info),
			svM,
			x16Ok,
		}
		ir2 := xaBeA64PeepRunR6(
			ir1s,
			cfg,
			safeSlotMin,
			xaBeA64PeepFpdEnv(ir1s, safeSlotMin),
			0,
			nil,
			nil,
			nil,
			nil,
			nil,
			alCons(nil, nil),
			nil,
			nil,
			map[any]any{},
			nil,
		)
		ir2d := xaBeA64PeepStripDeadBlks(ir2)
		flagM2 := nth(
			1,
			xaBeA64PeepLabelInfoEx(
				ir2d,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
			),
		)
		ir3 := xaBeA64PeepDceRetargetEx(ir2d, flagM2, callUseM, rawMvP)
		return xaBeA64PeepMvclrOpt(ir3, svM)
	}
}

// Streaming & packed AArch64 assembler (fn-local ltbl, *-far external widening, NOP=0xd503201f)
// Initialize a streaming per-function packed AArch64 assembler state `(pos gtbl acc rels widx sdefs)`.
func xaBeA64StreamNew(startPos any, seedGtbl any) any {
	return []any{
		startPos,
		func() any { if (seedGtbl == nil) { return map[any]any{} }; return seedGtbl }(),
		nil,
		nil,
		0,
		nil,
	}
}

// Collect string labels defined inside a single function so inter-function branches can be identified.
func xaBeA64FnCollectStrLbls(forms any, tbl any) any {
	if (forms == nil) {
		return tbl
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("lbl")) && stringp(nth(1, f))) {
			return xaBeA64FnCollectStrLbls(alTail(forms), alPut(tbl, nth(1, f), true))
		} else {
			return xaBeA64FnCollectStrLbls(alTail(forms), tbl)
		}
	}
}

// Check whether any conditional branch targets an external string label outside `fn-str-lbls`.
func xaBeA64FnHasExtBrP(forms any, fnStrLbls any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		op := alHead(f)
		if ((alEq(op, alSym("bcond")) || alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) &&
			stringp(nth(2, f)) &&
			(!(alHas(fnStrLbls, nth(2, f))))) {
			return true
		} else if ((alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) &&
			stringp(nth(3, f)) &&
			(!(alHas(fnStrLbls, nth(3, f))))) {
			return true
		} else {
			return xaBeA64FnHasExtBrP(alTail(forms), fnStrLbls)
		}
	}
}

// Pre-widen conditional branches targeting external string labels to `*-far` so chunk linking only needs 26-bit relocs.
func xaBeA64FnWidenExtBrLoop(forms any, fnStrLbls any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		op := alHead(f)
		nf := func() any {
			if ((alEq(op, alSym("bcond")) || alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) &&
				stringp(nth(2, f)) &&
				(!(alHas(fnStrLbls, nth(2, f))))) {
				return []any{
					func() any {
						__xar_case_k := op
						switch __xar_case_k {
						case alSym("bcond"):
							return alSym("bcond-far")
						case alSym("cbz"):
							return alSym("cbz-far")
						default:
							return alSym("cbnz-far")
						}
					}(),
					nth(1, f),
					nth(2, f),
				}
			} else if ((alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) &&
				stringp(nth(3, f)) &&
				(!(alHas(fnStrLbls, nth(3, f))))) {
				return []any{
					func() any { if alEq(op, alSym("tbz")) { return alSym("tbz-far") }; return alSym("tbnz-far") }(),
					nth(1, f),
					nth(2, f),
					nth(3, f),
				}
			} else {
				return f
			}
		}()
		return xaBeA64FnWidenExtBrLoop(alTail(forms), fnStrLbls, alCons(nf, acc))
	}
}

// Pre-widen external conditional branches only when present, avoiding list copying on leaf/noguard functions.
func xaBeA64FnWidenExtBr(forms any, fnStrLbls any, acc any) any {
	if ((acc == nil) && (!(alTruthy(xaBeA64FnHasExtBrP(forms, fnStrLbls))))) {
		return forms
	} else {
		return xaBeA64FnWidenExtBrLoop(forms, fnStrLbls, acc)
	}
}

// Bind numeric labels into function-local `ltbl` and string labels into chunk `fn-gtbl` + export `sdefs`.
func xaBeA64FnBindPending(pending any, pos any, vbase any, ltbl any, fnGtbl any, sdefs any) any {
	if (pending == nil) {
		return []any{ltbl, fnGtbl, sdefs}
	} else {
		nm := alHead(pending)
		vaddr := (vbase + pos)
		if numberp(nm) {
			if alHas(ltbl, nm) {
				panic(alCat("Duplicate AArch64 local label: ", alStr(nm)))
			} else {
				return xaBeA64FnBindPending(
					alTail(pending),
					pos,
					vbase,
					alPut(ltbl, nm, alCons(vaddr, true)),
					fnGtbl,
					sdefs,
				)
			}
		} else if alHas(fnGtbl, nm) {
			panic(alCat("Duplicate AArch64 label: ", alStr(nm)))
		} else {
			return xaBeA64FnBindPending(
				alTail(pending),
				pos,
				vbase,
				ltbl,
				alPut(fnGtbl, nm, alCons(vaddr, true)),
				alCons(alCons(nm, pos), sdefs),
			)
		}
	}
}

// Return a reachable in-chunk target label (`lbl` itself or chunk-private veneer `".L_a64ven_<lbl>"`) in `gtbl`
// within 900 KiB behind `fn-vaddr` for a `< 32 KiB` function so `bcond`/`cbz`/`cbnz` stays 4 bytes (`±1 MiB`).
// local
func xaBeA64ExtBrShortTgt(lbl any, fnVaddr any, gtbl any) any {
	if (gtbl == nil) {
		return nil
	} else {
		e0 := func() any { if alHas(gtbl, lbl) { return alGet(gtbl, lbl) }; return nil }()
		if ((!(e0 == nil)) &&
			alTruthy(alTail(e0)) &&
			(fnVaddr >= alHead(e0)) &&
			((fnVaddr - alHead(e0)) <= 900000)) {
			return lbl
		} else {
			vk := alCat(".L_a64ven_", lbl)
			e1 := func() any { if alHas(gtbl, vk) { return alGet(gtbl, vk) }; return nil }()
			if ((!(e1 == nil)) &&
				alTruthy(alTail(e1)) &&
				(fnVaddr >= alHead(e1)) &&
				((fnVaddr - alHead(e1)) <= 900000)) {
				return vk
			} else {
				return nil
			}
		}
	}
}

// Compute per-function instruction offsets and bind local/string labels in streaming packed assembly,
// sizing external `bcond`/`cbz`/`cbnz` to 4 bytes when an in-chunk target/veneer is within 900 KiB in `gtbl-in`, else 8.
// local
func xaBeA64FnLayoutLoopExt(forms any, pos any, vbase any, pending any, ltbl any, fnGtbl any, sdefs any, fnStrLbls any, fnVaddr any, gtblIn any) any {
	if (forms == nil) {
		if (pending == nil) {
			return []any{pos, ltbl, fnGtbl, sdefs}
		} else {
			bs := xaBeA64FnBindPending(pending, pos, vbase, ltbl, fnGtbl, sdefs)
			return []any{pos, nth(0, bs), nth(1, bs), nth(2, bs)}
		}
	} else {
		form := alHead(forms)
		op := alHead(form)
		if alEq(op, alSym("lbl")) {
			return xaBeA64FnLayoutLoopExt(
				alTail(forms),
				pos,
				vbase,
				alCons(alHead(alTail(form)), pending),
				ltbl,
				fnGtbl,
				sdefs,
				fnStrLbls,
				fnVaddr,
				gtblIn,
			)
		} else if (alEq(op, alSym("align8")) || alEq(op, alSym("align16")) || alEq(op, alSym("align32"))) {
			pad := xaBeA64AlignPad(
				pos,
				func() any {
					if alEq(op, alSym("align32")) {
						return 32
					} else if alEq(op, alSym("align16")) {
						return 16
					} else {
						return 8
					}
				}(),
			)
			return xaBeA64FnLayoutLoopExt(
				alTail(forms),
				alWrap((pos + pad)),
				vbase,
				pending,
				ltbl,
				fnGtbl,
				sdefs,
				fnStrLbls,
				fnVaddr,
				gtblIn,
			)
		} else if alEq(op, alSym("zeros")) {
			cnt := alHead(alTail(form))
			sz := func() any { if (cnt > 0) { return xaBeA64AlignUp(cnt, 4) }; return 0 }()
			return xaBeA64FnLayoutLoopExt(
				alTail(forms),
				alWrap((pos + sz)),
				vbase,
				pending,
				ltbl,
				fnGtbl,
				sdefs,
				fnStrLbls,
				fnVaddr,
				gtblIn,
			)
		} else {
			if (!((pos & 3) == 0)) {
				panic(alCat("Unaligned AArch64 instruction at ", alStr(pos)))
			} else {
				sz := func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-str-x"), alSym("bcond-far"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz-far"), alSym("tbnz-far"):
						return 8
					case alSym("qs-chk"):
						return 12
					case alSym("bcond"):
						lbl := nth(2, form)
						if (stringp(lbl) && (!(alHas(fnStrLbls, lbl)))) {
							if ((xaBeA64CcCode(nth(1, form)) < 14) && (!(xaBeA64ExtBrShortTgt(lbl, fnVaddr, gtblIn) == nil))) {
								return 4
							} else {
								return 8
							}
						} else {
							return 4
						}
					case alSym("cbz"), alSym("cbnz"):
						lbl := nth(2, form)
						if (stringp(lbl) && (!(alHas(fnStrLbls, lbl)))) {
							if (!(xaBeA64ExtBrShortTgt(lbl, fnVaddr, gtblIn) == nil)) {
								return 4
							} else {
								return 8
							}
						} else {
							return 4
						}
					case alSym("tbz"), alSym("tbnz"):
						lbl := nth(3, form)
						if (stringp(lbl) && (!(alHas(fnStrLbls, lbl)))) {
							return 8
						} else {
							return 4
						}
					default:
						return 4
					}
				}()
				if (pending == nil) {
					return xaBeA64FnLayoutLoopExt(
						alTail(forms),
						alWrap((pos + sz)),
						vbase,
						nil,
						ltbl,
						fnGtbl,
						sdefs,
						fnStrLbls,
						fnVaddr,
						gtblIn,
					)
				} else {
					bs := xaBeA64FnBindPending(pending, pos, vbase, ltbl, fnGtbl, sdefs)
					return xaBeA64FnLayoutLoopExt(
						alTail(forms),
						alWrap((pos + sz)),
						vbase,
						nil,
						nth(0, bs),
						nth(1, bs),
						nth(2, bs),
						fnStrLbls,
						fnVaddr,
						gtblIn,
					)
				}
			}
		}
	}
}

// Compute per-function instruction offsets and bind local/string labels in streaming packed assembly.
func xaBeA64FnLayoutLoop(forms any, pos any, vbase any, pending any, ltbl any, fnGtbl any, sdefs any) any {
	if (forms == nil) {
		if (pending == nil) {
			return []any{pos, ltbl, fnGtbl, sdefs}
		} else {
			bs := xaBeA64FnBindPending(pending, pos, vbase, ltbl, fnGtbl, sdefs)
			return []any{pos, nth(0, bs), nth(1, bs), nth(2, bs)}
		}
	} else {
		form := alHead(forms)
		op := alHead(form)
		if alEq(op, alSym("lbl")) {
			return xaBeA64FnLayoutLoop(
				alTail(forms),
				pos,
				vbase,
				alCons(nth(1, form), pending),
				ltbl,
				fnGtbl,
				sdefs,
			)
		} else if (alEq(op, alSym("align8")) || alEq(op, alSym("align16")) || alEq(op, alSym("align32"))) {
			pad := xaBeA64AlignPad(
				pos,
				func() any {
					if alEq(op, alSym("align32")) {
						return 32
					} else if alEq(op, alSym("align16")) {
						return 16
					} else {
						return 8
					}
				}(),
			)
			return xaBeA64FnLayoutLoop(alTail(forms), alWrap((pos + pad)), vbase, pending, ltbl, fnGtbl, sdefs)
		} else if alEq(op, alSym("zeros")) {
			cnt := nth(1, form)
			sz := func() any { if (cnt > 0) { return xaBeA64AlignUp(cnt, 4) }; return 0 }()
			return xaBeA64FnLayoutLoop(alTail(forms), alWrap((pos + sz)), vbase, pending, ltbl, fnGtbl, sdefs)
		} else {
			if (!((pos & 3) == 0)) {
				panic(alCat("Unaligned AArch64 instruction at ", alStr(pos)))
			} else {
				sz := func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-str-x"), alSym("bcond-far"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz-far"), alSym("tbnz-far"):
						return 8
					case alSym("qs-chk"):
						return 12
					default:
						return 4
					}
				}()
				if (pending == nil) {
					return xaBeA64FnLayoutLoop(alTail(forms), alWrap((pos + sz)), vbase, nil, ltbl, fnGtbl, sdefs)
				} else {
					bs := xaBeA64FnBindPending(pending, pos, vbase, ltbl, fnGtbl, sdefs)
					return xaBeA64FnLayoutLoop(
						alTail(forms),
						alWrap((pos + sz)),
						vbase,
						nil,
						nth(0, bs),
						nth(1, bs),
						nth(2, bs),
					)
				}
			}
		}
	}
}

// Check whether any function-local `tbz`/`tbnz` exceeds ±32 KiB during streaming function layout.
func xaBeA64FnHasOobTbzP(forms any, pos any, vbase any, ltbl any, fnGtbl any) any {
	if (forms == nil) {
		return nil
	} else {
		form := alHead(forms)
		op := alHead(form)
		sz := func() any {
			if alEq(op, alSym("zeros")) {
				if (nth(1, form) > 0) {
					return xaBeA64AlignUp(nth(1, form), 4)
				} else {
					return 0
				}
			} else {
				return xaBeA64FormSize(form, pos)
			}
		}()
		if ((alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) &&
			alTruthy(func() any {
				lbl := nth(3, form)
				tbl := func() any { if numberp(lbl) { return ltbl }; return fnGtbl }()
				delta := (xaBeA64LookupLbl(lbl, tbl, true) - (vbase + pos))
				return ((delta < -32768) || (delta >= 32768))
			}())) {
			return true
		} else {
			return xaBeA64FnHasOobTbzP(alTail(forms), (pos + sz), vbase, ltbl, fnGtbl)
		}
	}
}

// Widen out-of-range function-local `bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` to `*-far` in streaming assembly.
func xaBeA64FnWidenBcondLoop(forms any, pos any, vbase any, ltbl any, fnGtbl any, changed any, acc any) any {
	if (forms == nil) {
		return alCons(changed, reverse(acc))
	} else {
		form := alHead(forms)
		op := alHead(form)
		sz := func() any {
			if alEq(op, alSym("zeros")) {
				if (nth(1, form) > 0) {
					return xaBeA64AlignUp(nth(1, form), 4)
				} else {
					return 0
				}
			} else {
				return xaBeA64FormSize(form, pos)
			}
		}()
		if (alEq(op, alSym("bcond")) || alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) {
			lbl := nth(2, form)
			tbl := func() any { if numberp(lbl) { return ltbl }; return fnGtbl }()
			tgt := xaBeA64LookupLbl(lbl, tbl, true)
			delta := (tgt - (vbase + pos))
			if ((delta < -1048576) || (delta >= 1048576)) {
				farOp := func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("bcond"):
						return alSym("bcond-far")
					case alSym("cbz"):
						return alSym("cbz-far")
					default:
						return alSym("cbnz-far")
					}
				}()
				return xaBeA64FnWidenBcondLoop(
					alTail(forms),
					(pos + sz),
					vbase,
					ltbl,
					fnGtbl,
					true,
					alCons([]any{farOp, nth(1, form), lbl}, acc),
				)
			} else {
				return xaBeA64FnWidenBcondLoop(
					alTail(forms),
					(pos + sz),
					vbase,
					ltbl,
					fnGtbl,
					changed,
					alCons(form, acc),
				)
			}
		} else if (alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) {
			lbl := nth(3, form)
			tbl := func() any { if numberp(lbl) { return ltbl }; return fnGtbl }()
			tgt := xaBeA64LookupLbl(lbl, tbl, true)
			delta := (tgt - (vbase + pos))
			if ((delta < -32768) || (delta >= 32768)) {
				farOp := func() any { if alEq(op, alSym("tbz")) { return alSym("tbz-far") }; return alSym("tbnz-far") }()
				return xaBeA64FnWidenBcondLoop(
					alTail(forms),
					(pos + sz),
					vbase,
					ltbl,
					fnGtbl,
					true,
					alCons([]any{farOp, nth(1, form), nth(2, form), lbl}, acc),
				)
			} else {
				return xaBeA64FnWidenBcondLoop(
					alTail(forms),
					(pos + sz),
					vbase,
					ltbl,
					fnGtbl,
					changed,
					alCons(form, acc),
				)
			}
		} else {
			return xaBeA64FnWidenBcondLoop(
				alTail(forms),
				(pos + sz),
				vbase,
				ltbl,
				fnGtbl,
				changed,
				alCons(form, acc),
			)
		}
	}
}

// Run per-function layout + branch-widening fixpoint using split local/global label tables.
func xaBeA64FnLayoutFixpoint(forms any, startPos any, vbase any, gtbl any, sdefs any) any {
	lay := xaBeA64FnLayoutLoop(forms, startPos, vbase, nil, map[any]any{}, gtbl, sdefs)
	endPos := nth(0, lay)
	ltbl := nth(1, lay)
	fnGtbl := nth(2, lay)
	sdefs1 := nth(3, lay)
	span := (endPos - startPos)
	if (span < 32768) {
		return []any{endPos, ltbl, fnGtbl, sdefs1, forms}
	} else if ((span < 1048576) && (!(alTruthy(xaBeA64FnHasOobTbzP(forms, startPos, vbase, ltbl, fnGtbl))))) {
		return []any{endPos, ltbl, fnGtbl, sdefs1, forms}
	} else {
		wr := xaBeA64FnWidenBcondLoop(forms, startPos, vbase, ltbl, fnGtbl, nil, nil)
		if alTruthy(alHead(wr)) {
			return xaBeA64FnLayoutFixpoint(alTail(wr), startPos, vbase, gtbl, sdefs)
		} else {
			return []any{endPos, ltbl, fnGtbl, sdefs1, forms}
		}
	}
}

// Encode a `B`/`BL` immediately when its target is already known, else emit a placeholder + `'b26` relocation.
func xaBeA64FnEncRelBr(base any, lbl any, pcVaddr any, ltbl any, gtbl any, widx any, acc any, rels any) any {
	isNum := numberp(lbl)
	tbl := func() any { if alTruthy(isNum) { return ltbl }; return gtbl }()
	if (alTruthy(isNum) || alHas(tbl, lbl)) {
		w := xaBeA64BranchWord(base, lbl, pcVaddr, tbl)
		return alCons(alCons(xaPkU32(w), acc), rels)
	} else {
		return alCons(alCons(xaPkU32(0), acc), alCons([]any{alSym("b26"), widx, lbl, base}, rels))
	}
}

// Encode a 2-word far conditional branch (`b.!cc +8; b lbl` or `b lbl; nop`) into `(acc . rels)`.
// local
func xaBeA64FnEncBcondFar(cc any, lbl any, pos any, fenv any, widx any, acc any, rels any) any {
	if (xaBeA64CcCode(cc) >= 14) {
		pr := xaBeA64FnEncRelBr(
			335544320,
			lbl,
			alWrap((alVecRef(fenv, 0) + pos)),
			alVecRef(fenv, 1),
			alVecRef(fenv, 2),
			widx,
			acc,
			rels,
		)
		return alCons(alCons(xaPkU32(3573751839), alHead(pr)), alTail(pr))
	} else {
		inv := xaBeA64CcCode(xaBeA64InvertCc(cc))
		w0 := xaBeA64U32((1409286144 | (alWrap(alShl(2, 5)) | inv)))
		return xaBeA64FnEncRelBr(
			335544320,
			lbl,
			alWrap((alWrap((alVecRef(fenv, 0) + pos)) + 4)),
			alVecRef(fenv, 1),
			alVecRef(fenv, 2),
			alWrap((widx + 1)),
			alCons(xaPkU32(w0), acc),
			rels,
		)
	}
}

// Encode `bcond` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
// Returns `(list next-pos acc rels next-widx ven-gtbl)`.
// local
func xaBeA64FnEncBcondExt(form any, pos any, fenv any, acc any, rels any, widx any, venGtbl any) any {
	cc := alHead(alTail(form))
	lbl := nth(2, form)
	vbase := alVecRef(fenv, 0)
	fnStr := alVecRef(fenv, 3)
	if ((!(fnStr == nil)) && stringp(lbl) && (!(alHas(fnStr, lbl)))) {
		gtblIn := alVecRef(fenv, 5)
		stgt := func() any { if (xaBeA64CcCode(cc) < 14) { return xaBeA64ExtBrShortTgt(lbl, alVecRef(fenv, 4), gtblIn) }; return nil }()
		if (!(stgt == nil)) {
			w := xaBeA64InstWord([]any{alSym("bcond"), cc, stgt}, alWrap((vbase + pos)), gtblIn)
			return []any{alWrap((pos + 4)), alCons(xaPkU32(w), acc), rels, alWrap((widx + 1)), venGtbl}
		} else {
			pr := xaBeA64FnEncBcondFar(cc, lbl, pos, fenv, widx, acc, rels)
			vg1 := func() any { if (xaBeA64CcCode(cc) < 14) { return alPut(venGtbl, alCat(".L_a64ven_", lbl), alCons(alWrap((vbase + alWrap((pos + 4)))), true)) }; return venGtbl }()
			return []any{alWrap((pos + 8)), alHead(pr), alTail(pr), alWrap((widx + 2)), vg1}
		}
	} else {
		tbl := func() any { if numberp(lbl) { return alVecRef(fenv, 1) }; return alVecRef(fenv, 2) }()
		w := xaBeA64InstWord(form, alWrap((vbase + pos)), tbl)
		return []any{alWrap((pos + 4)), alCons(xaPkU32(w), acc), rels, alWrap((widx + 1)), venGtbl}
	}
}

// Encode `cbz`/`cbnz` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
// Returns `(list next-pos acc rels next-widx ven-gtbl)`.
// local
func xaBeA64FnEncCbzExt(form any, pos any, fenv any, acc any, rels any, widx any, venGtbl any) any {
	op := alHead(form)
	lbl := nth(2, form)
	vbase := alVecRef(fenv, 0)
	fnStr := alVecRef(fenv, 3)
	if ((!(fnStr == nil)) && stringp(lbl) && (!(alHas(fnStr, lbl)))) {
		gtblIn := alVecRef(fenv, 5)
		stgt := xaBeA64ExtBrShortTgt(lbl, alVecRef(fenv, 4), gtblIn)
		if (!(stgt == nil)) {
			w := xaBeA64InstWord([]any{op, alHead(alTail(form)), stgt}, alWrap((vbase + pos)), gtblIn)
			return []any{alWrap((pos + 4)), alCons(xaPkU32(w), acc), rels, alWrap((widx + 1)), venGtbl}
		} else {
			invBase := func() any { if alEq(op, alSym("cbnz")) { return 3019898880 }; return 3036676096 }()
			r := xaBeA64ChkReg31(alHead(alTail(form)), "cbz rt")
			w0 := xaBeA64U32((invBase | (alWrap(alShl(2, 5)) | r)))
			pr := xaBeA64FnEncRelBr(
				335544320,
				lbl,
				alWrap((alWrap((vbase + pos)) + 4)),
				alVecRef(fenv, 1),
				alVecRef(fenv, 2),
				alWrap((widx + 1)),
				alCons(xaPkU32(w0), acc),
				rels,
			)
			vg1 := alPut(venGtbl, alCat(".L_a64ven_", lbl), alCons(alWrap((vbase + alWrap((pos + 4)))), true))
			return []any{alWrap((pos + 8)), alHead(pr), alTail(pr), alWrap((widx + 2)), vg1}
		}
	} else {
		tbl := func() any { if numberp(lbl) { return alVecRef(fenv, 1) }; return alVecRef(fenv, 2) }()
		w := xaBeA64InstWord(form, alWrap((vbase + pos)), tbl)
		return []any{alWrap((pos + 4)), alCons(xaPkU32(w), acc), rels, alWrap((widx + 1)), venGtbl}
	}
}

// Compact inner loop encoding one laid-out function into packed 32-bit instruction words plus deferred relocations and updated veneers.
// local
func xaBeA64FnEncodeLoopEnv(forms any, pos any, fenv any, acc any, rels any, widx any, venGtbl any) any {
	if (forms == nil) {
		return []any{acc, rels, widx, venGtbl}
	} else {
		form := alHead(forms)
		op := alHead(form)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			return xaBeA64FnEncodeLoopEnv(alTail(forms), pos, fenv, acc, rels, widx, venGtbl)
		case alSym("align8"), alSym("align16"), alSym("align32"):
			pad := xaBeA64AlignPad(
				pos,
				func() any {
					if alEq(op, alSym("align32")) {
						return 32
					} else if alEq(op, alSym("align16")) {
						return 16
					} else {
						return 8
					}
				}(),
			)
			nw := alShr(pad, 2)
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + pad)),
				fenv,
				xaBeA64PushNopsEnc(nw, acc),
				rels,
				alWrap((widx + nw)),
				venGtbl,
			)
		case alSym("zeros"):
			cnt := alHead(alTail(form))
			nw := func() any { if (cnt > 0) { return alShr(xaBeA64AlignUp(cnt, 4), 2) }; return 0 }()
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + alWrap(alShl(nw, 2)))),
				fenv,
				xaBeA64PushNopsEnc(nw, acc),
				rels,
				alWrap((widx + nw)),
				venGtbl,
			)
		case alSym("adr-lbl"):
			albl := nth(2, form)
			arel := func() any {
				if numberp(albl) {
					return []any{
						alSym("adrp2-off"),
						widx,
						(xaBeA64LookupLbl(albl, alVecRef(fenv, 1), nil) - alVecRef(fenv, 0)),
						alHead(alTail(form)),
					}
				} else {
					return []any{alSym("adrp2"), widx, albl, alHead(alTail(form))}
				}
			}()
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 8)),
				fenv,
				alCons(xaPkU32(0), alCons(xaPkU32(0), acc)),
				alCons(arel, rels),
				alWrap((widx + 2)),
				venGtbl,
			)
		case alSym("adr-lbl-add"):
			albl := nth(2, form)
			extra := alCons(alHead(alTail(form)), nth(3, form))
			arel := func() any {
				if numberp(albl) {
					return []any{
						alSym("adrp2-add-off"),
						widx,
						(xaBeA64LookupLbl(albl, alVecRef(fenv, 1), nil) - alVecRef(fenv, 0)),
						extra,
					}
				} else {
					return []any{alSym("adrp2-add"), widx, albl, extra}
				}
			}()
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 8)),
				fenv,
				alCons(xaPkU32(0), alCons(xaPkU32(0), acc)),
				alCons(arel, rels),
				alWrap((widx + 2)),
				venGtbl,
			)
		case alSym("adr-ldr-x"):
			albl := nth(2, form)
			arel := func() any {
				if numberp(albl) {
					return []any{
						alSym("adrp2-ldr-off"),
						widx,
						(xaBeA64LookupLbl(albl, alVecRef(fenv, 1), nil) - alVecRef(fenv, 0)),
						alHead(alTail(form)),
					}
				} else {
					return []any{alSym("adrp2-ldr"), widx, albl, alHead(alTail(form))}
				}
			}()
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 8)),
				fenv,
				alCons(xaPkU32(0), alCons(xaPkU32(0), acc)),
				alCons(arel, rels),
				alWrap((widx + 2)),
				venGtbl,
			)
		case alSym("adr-str-x"):
			albl := nth(3, form)
			extra := alCons(alHead(alTail(form)), nth(2, form))
			arel := func() any {
				if numberp(albl) {
					return []any{
						alSym("adrp2-str-off"),
						widx,
						(xaBeA64LookupLbl(albl, alVecRef(fenv, 1), nil) - alVecRef(fenv, 0)),
						extra,
					}
				} else {
					return []any{alSym("adrp2-str"), widx, albl, extra}
				}
			}()
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 8)),
				fenv,
				alCons(xaPkU32(0), alCons(xaPkU32(0), acc)),
				alCons(arel, rels),
				alWrap((widx + 2)),
				venGtbl,
			)
		case alSym("qs-chk"):
			wStp := xaPkU32(xaBeA64InstWord([]any{alSym("stp-pre"), 29, 30, 31, -2}, 0, nil))
			wLdp := xaPkU32(xaBeA64InstWord([]any{alSym("ldp-post"), 29, 30, 31, 2}, 0, nil))
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 12)),
				fenv,
				alCons(wLdp, alCons(xaPkU32(0), alCons(wStp, acc))),
				alCons([]any{alSym("qs-chk"), widx, alHead(alTail(form)), nil}, rels),
				alWrap((widx + 3)),
				venGtbl,
			)
		case alSym("bcond-far"):
			pr := xaBeA64FnEncBcondFar(alHead(alTail(form)), nth(2, form), pos, fenv, widx, acc, rels)
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 8)),
				fenv,
				alHead(pr),
				alTail(pr),
				alWrap((widx + 2)),
				venGtbl,
			)
		case alSym("cbz-far"), alSym("cbnz-far"):
			invBase := func() any { if alEq(op, alSym("cbnz-far")) { return 3019898880 }; return 3036676096 }()
			r := xaBeA64ChkReg31(alHead(alTail(form)), "cbz rt")
			w0 := xaBeA64U32((invBase | (alWrap(alShl(2, 5)) | r)))
			pr := xaBeA64FnEncRelBr(
				335544320,
				nth(2, form),
				alWrap((alWrap((alVecRef(fenv, 0) + pos)) + 4)),
				alVecRef(fenv, 1),
				alVecRef(fenv, 2),
				alWrap((widx + 1)),
				alCons(xaPkU32(w0), acc),
				rels,
			)
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 8)),
				fenv,
				alHead(pr),
				alTail(pr),
				alWrap((widx + 2)),
				venGtbl,
			)
		case alSym("tbz-far"), alSym("tbnz-far"):
			invBase := func() any { if alEq(op, alSym("tbnz-far")) { return 905969664 }; return 922746880 }()
			b := xaBeA64ChkU(nth(2, form), 63, "tbz bit")
			b5 := alShr(b, 5)
			b40 := (b & 31)
			r := xaBeA64ChkReg31(alHead(alTail(form)), "tbz rt")
			w0 := xaBeA64U32((invBase | (alWrap(alShl(b5, 31)) | (alWrap(alShl(b40, 19)) | (alWrap(alShl(2, 5)) | r)))))
			pr := xaBeA64FnEncRelBr(
				335544320,
				nth(3, form),
				alWrap((alWrap((alVecRef(fenv, 0) + pos)) + 4)),
				alVecRef(fenv, 1),
				alVecRef(fenv, 2),
				alWrap((widx + 1)),
				alCons(xaPkU32(w0), acc),
				rels,
			)
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 8)),
				fenv,
				alHead(pr),
				alTail(pr),
				alWrap((widx + 2)),
				venGtbl,
			)
		case alSym("b"), alSym("bl"):
			base := func() any { if alEq(op, alSym("b")) { return 335544320 }; return 2483027968 }()
			pr := xaBeA64FnEncRelBr(
				base,
				alHead(alTail(form)),
				alWrap((alVecRef(fenv, 0) + pos)),
				alVecRef(fenv, 1),
				alVecRef(fenv, 2),
				widx,
				acc,
				rels,
			)
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 4)),
				fenv,
				alHead(pr),
				alTail(pr),
				alWrap((widx + 1)),
				venGtbl,
			)
		case alSym("bcond"):
			er := xaBeA64FnEncBcondExt(form, pos, fenv, acc, rels, widx, venGtbl)
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				nth(0, er),
				fenv,
				nth(1, er),
				nth(2, er),
				nth(3, er),
				nth(4, er),
			)
		case alSym("cbz"), alSym("cbnz"):
			er := xaBeA64FnEncCbzExt(form, pos, fenv, acc, rels, widx, venGtbl)
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				nth(0, er),
				fenv,
				nth(1, er),
				nth(2, er),
				nth(3, er),
				nth(4, er),
			)
		case alSym("tbz"), alSym("tbnz"):
			lbl := nth(3, form)
			if ((!(alVecRef(fenv, 3) == nil)) && stringp(lbl) && (!(alHas(alVecRef(fenv, 3), lbl)))) {
				invBase := func() any { if alEq(op, alSym("tbnz")) { return 905969664 }; return 922746880 }()
				b := xaBeA64ChkU(nth(2, form), 63, "tbz bit")
				b5 := alShr(b, 5)
				b40 := (b & 31)
				r := xaBeA64ChkReg31(alHead(alTail(form)), "tbz rt")
				w0 := xaBeA64U32((invBase | (alWrap(alShl(b5, 31)) | (alWrap(alShl(b40, 19)) | (alWrap(alShl(2, 5)) | r)))))
				pr := xaBeA64FnEncRelBr(
					335544320,
					lbl,
					alWrap((alWrap((alVecRef(fenv, 0) + pos)) + 4)),
					alVecRef(fenv, 1),
					alVecRef(fenv, 2),
					alWrap((widx + 1)),
					alCons(xaPkU32(w0), acc),
					rels,
				)
				return xaBeA64FnEncodeLoopEnv(
					alTail(forms),
					alWrap((pos + 8)),
					fenv,
					alHead(pr),
					alTail(pr),
					alWrap((widx + 2)),
					venGtbl,
				)
			} else {
				tbl := func() any { if numberp(lbl) { return alVecRef(fenv, 1) }; return alVecRef(fenv, 2) }()
				w := xaBeA64InstWord(form, alWrap((alVecRef(fenv, 0) + pos)), tbl)
				return xaBeA64FnEncodeLoopEnv(
					alTail(forms),
					alWrap((pos + 4)),
					fenv,
					alCons(xaPkU32(w), acc),
					rels,
					alWrap((widx + 1)),
					venGtbl,
				)
			}
		default:
			w := xaBeA64InstWord(form, alWrap((alVecRef(fenv, 0) + pos)), nil)
			return xaBeA64FnEncodeLoopEnv(
				alTail(forms),
				alWrap((pos + 4)),
				fenv,
				alCons(xaPkU32(w), acc),
				rels,
				alWrap((widx + 1)),
				venGtbl,
			)
		}
	}
}

// Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations,
// reusing in-chunk veneers for external `bcond`/`cbz`/`cbnz` when `fn-str-lbls` is non-nil.
// local
func xaBeA64FnEncodeLoopExt(forms any, pos any, vbase any, ltbl any, gtbl any, fnStrLbls any, fnVaddr any, gtblIn any, acc any, rels any, widx any) any {
	return xaBeA64FnEncodeLoopEnv(
		forms,
		pos,
		[]any{vbase, ltbl, gtbl, fnStrLbls, fnVaddr, gtblIn},
		acc,
		rels,
		widx,
		gtbl,
	)
}

// Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations.
func xaBeA64FnEncodeLoop(forms any, pos any, vbase any, ltbl any, gtbl any, acc any, rels any, widx any) any {
	r := xaBeA64FnEncodeLoopExt(forms, pos, vbase, ltbl, gtbl, nil, 0, nil, acc, rels, widx)
	return []any{nth(0, r), nth(1, r), nth(2, r)}
}

// Insert `(qs-chk lbl)` before every `(adr-ldr-x reg lbl)` targeting an exact static quote label in `qsl`;
// fail closed if any other non-label instruction references a label in `qsl`.
// local
func xaBeA64QsGuardLblsLoop(forms any, qsl any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("adr-ldr-x")) && alTruthy(xaAirDualStrMemP(nth(2, f), qsl))) {
			return xaBeA64QsGuardLblsLoop(
				alTail(forms),
				qsl,
				alCons(f, alCons([]any{alSym("qs-chk"), nth(2, f)}, acc)),
			)
		} else if (pairp(f) && (!(alEq(alHead(f), alSym("lbl")))) && alTruthy(xaQsInsHasP(alTail(f), qsl))) {
			panic(alCat("xa-be-a64-qs-guard-fn-ir: unguarded static quote op: ", alStr(alHead(f))))
		} else {
			return xaBeA64QsGuardLblsLoop(alTail(forms), qsl, alCons(f, acc))
		}
	}
}

// Guard static quote loads in one compiled function's IR using the exact static quote labels added between
// `old-mod` and `new-mod` (`xa-qs-new-lbls`); returns `forms` unchanged when sandboxed or no static quotes exist.
func xaBeA64QsGuardFnIr(forms any, newMod any, oldMod any) any {
	if alTruthy(xaCmodSandboxP(newMod)) {
		return forms
	} else {
		qsl := xaQsNewLbls(xaCmodXcmquos(newMod), xaCmodXcmquos(oldMod), newMod, nil)
		if (qsl == nil) {
			return forms
		} else {
			return xaBeA64QsGuardLblsLoop(forms, qsl, nil)
		}
	}
}

// Assemble one function's IR into a streaming chunk (in-chunk veneer reuse for <32 KiB spans, fixpoint fallback above).
func xaBeA64StreamAddFnIr(forms any, vbase any, sst any) any {
	pos := nth(0, sst)
	gtbl := nth(1, sst)
	acc := nth(2, sst)
	rels := nth(3, sst)
	widx := nth(4, sst)
	sdefs := nth(5, sst)
	fnVaddr := (vbase + pos)
	fnStrLbls := xaBeA64FnCollectStrLbls(forms, map[any]any{})
	lay0 := xaBeA64FnLayoutLoopExt(
		forms,
		pos,
		vbase,
		nil,
		map[any]any{},
		gtbl,
		sdefs,
		fnStrLbls,
		fnVaddr,
		gtbl,
	)
	endPos0 := nth(0, lay0)
	if ((endPos0 - pos) < 32768) {
		enc := xaBeA64FnEncodeLoopExt(
			forms,
			pos,
			vbase,
			nth(1, lay0),
			nth(2, lay0),
			fnStrLbls,
			fnVaddr,
			gtbl,
			acc,
			rels,
			widx,
		)
		return []any{endPos0, nth(3, enc), nth(0, enc), nth(1, enc), nth(2, enc), nth(3, lay0)}
	} else {
		pforms := xaBeA64FnWidenExtBr(forms, fnStrLbls, nil)
		lay := xaBeA64FnLayoutFixpoint(pforms, pos, vbase, gtbl, sdefs)
		endPos := nth(0, lay)
		ltbl := nth(1, lay)
		gtbl1 := nth(2, lay)
		sdefs1 := nth(3, lay)
		wforms := nth(4, lay)
		enc := xaBeA64FnEncodeLoop(wforms, pos, vbase, ltbl, gtbl1, acc, rels, widx)
		return []any{endPos, gtbl1, nth(0, enc), nth(1, enc), nth(2, enc), sdefs1}
	}
}

// Pad a streaming code chunk to 32-byte alignment with NOPs and pack its words into an `i64-vec`.
func xaBeA64StreamFinishChunk(sst any) any {
	cpos0 := nth(0, sst)
	acc0 := nth(2, sst)
	cpad := xaBeA64AlignPad(cpos0, 32)
	nw := alDiv(cpad, 4)
	cpos := (cpos0 + cpad)
	acc1 := xaBeA64PushNopsEnc(nw, acc0)
	pvec := alVecFromList(reverse(acc1))
	rels := reverse(nth(3, sst))
	sdefs := reverse(nth(5, sst))
	return []any{cpos, pvec, rels, sdefs}
}

// Shift a chunk's relative string label offsets by its final virtual base address into the global symbol table.
func xaBeA64ShiftSdefs(sdefs any, cvbase any, gtbl any) any {
	if (sdefs == nil) {
		return gtbl
	} else {
		ent := alHead(sdefs)
		nm := alHead(ent)
		vaddr := (cvbase + alTail(ent))
		if alHas(gtbl, nm) {
			panic(alCat("Duplicate AArch64 label: ", alStr(nm)))
		} else {
			return xaBeA64ShiftSdefs(alTail(sdefs), cvbase, alPut(gtbl, nm, alCons(vaddr, true)))
		}
	}
}

// Place all parallel-compiled packed code chunks contiguously starting at `code-off` and build the global symbol table.
func xaBeA64ShiftChunksLoop(chunks any, pos any, vbase any, gtbl any, revPlaced any) any {
	if (chunks == nil) {
		return []any{pos, gtbl, reverse(revPlaced)}
	} else {
		ch := alHead(chunks)
		cpos := nth(0, ch)
		pvec := nth(1, ch)
		rels := nth(2, ch)
		sdefs := nth(3, ch)
		cvbase := (vbase + pos)
		gtbl1 := xaBeA64ShiftSdefs(sdefs, cvbase, gtbl)
		return xaBeA64ShiftChunksLoop(
			alTail(chunks),
			(pos + cpos),
			vbase,
			gtbl1,
			alCons([]any{pvec, rels, cvbase}, revPlaced),
		)
	}
}

// Fail closed when a `'qs-chk` guard relocation was not immediately paired with its static quote load.
// local
func xaBeA64QsChkUnpaired(prevQs any) any {
	if (!(prevQs == nil)) {
		panic(alCat("xa-be-a64-resolve-rels: unpaired qs-chk guard for: ", alStr(alTail(prevQs))))
	} else {
		return nil
	}
}

// Resolve a chunk's `'b26`, `'qs-chk`, `'adrp2`, and `'adrp2-off` relocations into `(word-idx, patched-u32)` pairs.
// Fails closed if a `'qs-chk` targets a non-static quote or is unpaired, or if any static quote ref is unguarded.
func xaBeA64ResolveRelsLoop(rels any, cvbase any, tbl3 any, qsSet any, prevQs any, racc any) any {
	if (rels == nil) {
		_u := xaBeA64QsChkUnpaired(prevQs)
		return alVecFromList(reverse(racc))
	} else {
		rel := alHead(rels)
		kind := nth(0, rel)
		widx := nth(1, rel)
		lbl := nth(2, rel)
		extra := nth(3, rel)
		pc := (cvbase + alWrap((widx * 4)))
		if alEq(kind, alSym("qs-chk")) {
			_u := xaBeA64QsChkUnpaired(prevQs)
			_q := func() any { if alHas(qsSet, lbl) { return nil }; return func() any { panic(alCat("xa-be-a64-resolve-rels: unexpected qs-chk for non-static quote: ", alStr(lbl))) }() }()
			tgt := xaBeA64LookupLbl("xa_qs_chk", tbl3, true)
			w := xaBeA64BranchDeltaWord(2483027968, (tgt - (pc + 4)), "xa_qs_chk")
			return xaBeA64ResolveRelsLoop(
				alTail(rels),
				cvbase,
				tbl3,
				qsSet,
				alCons(widx, lbl),
				alCons(xaPkU32(w), alCons(alWrap((widx + 1)), racc)),
			)
		} else if alEq(kind, alSym("adrp2-ldr")) {
			_g := func() any { if alHas(qsSet, lbl) { return func() any { if ((!(prevQs == nil)) && (alWrap((alHead(prevQs) + 3)) == widx) && alEqual(alTail(prevQs), lbl)) { return nil }; return func() any { panic(alCat("xa-be-a64-resolve-rels: unguarded static quote load: ", alStr(lbl))) }() }() }; return xaBeA64QsChkUnpaired(prevQs) }()
			ws := xaBeA64AdrpLdrWords(extra, lbl, pc, tbl3)
			return xaBeA64ResolveRelsLoop(
				alTail(rels),
				cvbase,
				tbl3,
				qsSet,
				nil,
				alCons(xaPkU32(alTail(ws)), alCons(alWrap((widx + 1)), alCons(xaPkU32(alHead(ws)), alCons(widx, racc)))),
			)
		} else {
			_u := xaBeA64QsChkUnpaired(prevQs)
			if alEq(kind, alSym("b26")) {
				tgt := xaBeA64LookupLbl(lbl, tbl3, true)
				w := xaBeA64BranchDeltaWord(extra, (tgt - pc), lbl)
				return xaBeA64ResolveRelsLoop(
					alTail(rels),
					cvbase,
					tbl3,
					qsSet,
					nil,
					alCons(xaPkU32(w), alCons(widx, racc)),
				)
			} else if alEq(kind, alSym("adrp2-off")) {
				ws := xaBeA64AdrpWordsAddr(extra, (cvbase + lbl), pc)
				return xaBeA64ResolveRelsLoop(
					alTail(rels),
					cvbase,
					tbl3,
					qsSet,
					nil,
					alCons(xaPkU32(alTail(ws)), alCons(alWrap((widx + 1)), alCons(xaPkU32(alHead(ws)), alCons(widx, racc)))),
				)
			} else if alEq(kind, alSym("adrp2-add")) {
				_q := func() any { if alHas(qsSet, lbl) { return func() any { panic(alCat("xa-be-a64-resolve-rels: unguarded static quote ref: ", alStr(lbl))) }() }; return nil }()
				ws := xaBeA64AdrpAddWords(alHead(extra), lbl, alTail(extra), pc, tbl3)
				return xaBeA64ResolveRelsLoop(
					alTail(rels),
					cvbase,
					tbl3,
					qsSet,
					nil,
					alCons(xaPkU32(alTail(ws)), alCons(alWrap((widx + 1)), alCons(xaPkU32(alHead(ws)), alCons(widx, racc)))),
				)
			} else if alEq(kind, alSym("adrp2-add-off")) {
				ws := xaBeA64AdrpAddWordsAddr(alHead(extra), (cvbase + lbl), alTail(extra), pc)
				return xaBeA64ResolveRelsLoop(
					alTail(rels),
					cvbase,
					tbl3,
					qsSet,
					nil,
					alCons(xaPkU32(alTail(ws)), alCons(alWrap((widx + 1)), alCons(xaPkU32(alHead(ws)), alCons(widx, racc)))),
				)
			} else if alEq(kind, alSym("adrp2-ldr-off")) {
				ws := xaBeA64AdrpLdrWordsAddr(extra, (cvbase + lbl), pc)
				return xaBeA64ResolveRelsLoop(
					alTail(rels),
					cvbase,
					tbl3,
					qsSet,
					nil,
					alCons(xaPkU32(alTail(ws)), alCons(alWrap((widx + 1)), alCons(xaPkU32(alHead(ws)), alCons(widx, racc)))),
				)
			} else if alEq(kind, alSym("adrp2-str")) {
				_q := func() any { if alHas(qsSet, lbl) { return func() any { panic(alCat("xa-be-a64-resolve-rels: unguarded static quote ref: ", alStr(lbl))) }() }; return nil }()
				ws := xaBeA64AdrpStrWords(alHead(extra), alTail(extra), lbl, pc, tbl3)
				return xaBeA64ResolveRelsLoop(
					alTail(rels),
					cvbase,
					tbl3,
					qsSet,
					nil,
					alCons(xaPkU32(alTail(ws)), alCons(alWrap((widx + 1)), alCons(xaPkU32(alHead(ws)), alCons(widx, racc)))),
				)
			} else if alEq(kind, alSym("adrp2-str-off")) {
				ws := xaBeA64AdrpStrWordsAddr(alHead(extra), alTail(extra), (cvbase + lbl), pc)
				return xaBeA64ResolveRelsLoop(
					alTail(rels),
					cvbase,
					tbl3,
					qsSet,
					nil,
					alCons(xaPkU32(alTail(ws)), alCons(alWrap((widx + 1)), alCons(xaPkU32(alHead(ws)), alCons(widx, racc)))),
				)
			} else {
				_q := func() any { if alHas(qsSet, lbl) { return func() any { panic(alCat("xa-be-a64-resolve-rels: unguarded static quote ref: ", alStr(lbl))) }() }; return nil }()
				ws := xaBeA64AdrpWords(extra, lbl, pc, tbl3)
				return xaBeA64ResolveRelsLoop(
					alTail(rels),
					cvbase,
					tbl3,
					qsSet,
					nil,
					alCons(xaPkU32(alTail(ws)), alCons(alWrap((widx + 1)), alCons(xaPkU32(alHead(ws)), alCons(widx, racc)))),
				)
			}
		}
	}
}

// Attach each placed code chunk's resolved relocation patch vector for streaming ELF emission (avoids cloning `tbl3`).
func xaBeA64PushResolvedChunks(placed any, tbl3 any, qsSet any, acc any) any {
	if (placed == nil) {
		return acc
	} else {
		pl := alHead(placed)
		pvec := nth(0, pl)
		rels := nth(1, pl)
		cvbase := nth(2, pl)
		acc1 := func() any { if (alLen(pvec) == 0) { return acc }; return alCons([]any{pvec, xaBeA64ResolveRelsLoop(rels, cvbase, tbl3, qsSet, nil, nil)}, acc) }()
		return xaBeA64PushResolvedChunks(alTail(placed), tbl3, qsSet, acc1)
	}
}

// Bind zero-fill runtime buffer labels before resolving packed code and data relocations.
// local
func xaBeA64BindBssLabels(labels any, base any, tbl any) any {
	if (labels == nil) {
		return tbl
	} else {
		ent := alHead(labels)
		return xaBeA64BindBssLabels(
			alTail(labels),
			base,
			alPut(tbl, alHead(ent), alCons((base + alTail(ent)), nil)),
		)
	}
}

// Link packed code with initialized data and an optional tail of zero-fill runtime buffers.
// Keep `xa_bss_base` at the original caller-owned BSS, before the separately aligned runtime buffers.
// local
func xaBeA64ParMergePackedBss(codeChunks any, dataForms any, bssSize any, jitNoteP any, rtBssSize any, rtBssLabels any) any {
	return alAt(xaBeA64ParMergePackedParts(codeChunks, dataForms, bssSize, jitNoteP, rtBssSize, rtBssLabels), 0)
}

// Linker body of `xa-be-a64-par-merge-packed-bss`: `#(elf labels code-end data-off data-size data-memsize
// jit-note-p data-vaddr)`, elf being the packed `(total-bytes . chunks)` image; `-g` builds read the layout from it.
func xaBeA64ParMergePackedParts(codeChunks any, dataForms any, bssSize any, jitNoteP any, rtBssSize any, rtBssLabels any) any {
	vbase := 4194304
	codeOff := func() any { if alTruthy(jitNoteP) { return xaElfAirJitCodeOff() }; return xaElfCodeOff() }()
	sh := xaBeA64ShiftChunksLoop(codeChunks, codeOff, vbase, map[any]any{}, nil)
	codeEnd := nth(0, sh)
	tbl1 := nth(1, sh)
	placed := nth(2, sh)
	dseg := xaBeA64DataSegLayout(codeEnd, vbase)
	dataOff := alHead(dseg)
	dataVaddr := alTail(dseg)
	dlay := xaBeA64LayoutLoop(dataForms, 0, dataVaddr, nil, tbl1)
	dataSz := alHead(dlay)
	tbl2 := alTail(dlay)
	bssPad := xaBeA64AlignPad(dataSz, 8)
	bssVaddr := ((dataVaddr + dataSz) + bssPad)
	bssEnd := ((dataSz + bssPad) + bssSize)
	rtBssOff := func() any { if (rtBssSize == 0) { return bssEnd }; return xaBeA64AlignUp(bssEnd, 16) }()
	tbl3 := xaBeA64BindBssLabels(
		rtBssLabels,
		(dataVaddr + rtBssOff),
		alPut(tbl2, "xa_bss_base", alCons(bssVaddr, nil)),
	)
	entry := xaBeA64LookupLbl("_start", tbl3, true)
	dmemsz := (rtBssOff + rtBssSize)
	r0 := xaBeA64PushEhdr(entry, func() any { if alTruthy(jitNoteP) { return 3 }; return 2 }(), nil)
	r1 := xaBeA64PushPhdr(5, 0, vbase, codeEnd, codeEnd, 65536, r0)
	r2 := xaBeA64PushPhdr(6, dataOff, dataVaddr, dataSz, dmemsz, 65536, r1)
	r2b := xaPushZerosRaw(
		xaElfHdrPad(codeOff, func() any { if alTruthy(jitNoteP) { return 272 }; return 176 }()),
		func() any { if alTruthy(jitNoteP) { return xaPushAirJitNoteRaw(vbase, alCat("A64_AIR_", "JIT_V01"), r2) }; return r2 }(),
	)
	qsSet := xaBeA64QsRootsSet(dataForms, nil, map[any]any{})
	r3 := xaBeA64PushResolvedChunks(placed, tbl3, qsSet, r2b)
	gap := (dataOff - codeEnd)
	r4 := xaPushZerosRaw(gap, r3)
	r5 := xaBeA64EncodeLoopEx(dataForms, 0, dataVaddr, tbl3, nil, r4)
	totBytes := (dataOff + dataSz)
	return []any{
		alCons(totBytes, reverse(r5)),
		tbl3,
		codeEnd,
		dataOff,
		dataSz,
		dmemsz,
		jitNoteP,
		dataVaddr,
	}
}

// Split allowlisted zero-fill buffers (runtime tables and `xa_qs_cells`) out of both runtime and user data.
// local
func xaBeA64LinkSplitData(rtData any, userData any) any {
	rs := xaRtBssSplit(rtData, alSym("lbl"), alSym("zeros"))
	us := xaRtBssSplit(userData, alSym("lbl"), alSym("zeros"))
	rSz := alHead(alTail(rs))
	uSz := alHead(alTail(us))
	uBase := func() any { if (uSz > 0) { return xaBeA64AlignUp(rSz, 16) }; return rSz }()
	bssLbls := func() any { if (uSz > 0) { return xaBeA64QsShiftBssPairs(alTail(alTail(us)), uBase, alTail(alTail(rs))) }; return alTail(alTail(rs)) }()
	return []any{xaAppendFast(alHead(rs), alHead(us)), alWrap((uBase + uSz)), bssLbls}
}

// Link initialized runtime and user data, moving only allowlisted zero buffers into the RW segment's NOBITS tail.
func xaBeA64LinkRuntimePacked(codeChunks any, rtData any, userData any, jitNoteP any) any {
	sp := xaBeA64LinkSplitData(rtData, userData)
	return xaBeA64ParMergePackedBss(codeChunks, nth(0, sp), 0, jitNoteP, nth(1, sp), nth(2, sp))
}

// `xa-be-a64-link-runtime-packed` returning the linker parts of `xa-be-a64-par-merge-packed-parts` (`-g` builds).
func xaBeA64LinkRuntimeParts(codeChunks any, rtData any, userData any, jitNoteP any) any {
	sp := xaBeA64LinkSplitData(rtData, userData)
	return xaBeA64ParMergePackedParts(codeChunks, nth(0, sp), 0, jitNoteP, nth(1, sp), nth(2, sp))
}

// Count `(cons all-refs uncond-b-refs)` per label across an AArch64 IR list (including inline data label refs).
// local
func xaBeA64RotCountRefs(xs any, allM any, bM any) any {
	if (xs == nil) {
		return alCons(allM, bM)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		tgt := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("b"), alSym("b-far"), alSym("bl"), alSym("u64-lbl"), alSym("addr"):
				return alHead(alTail(ins))
			case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
				return nth(2, ins)
			case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("adr-str-x"):
				return nth(3, ins)
			default:
				return nil
			}
		}()
		return xaBeA64RotCountRefs(
			alTail(xs),
			func() any { if (tgt == nil) { return allM }; return alPut(allM, tgt, alWrap((func() any { if alHas(allM, tgt) { return alGet(allM, tgt) }; return 0 }() + 1))) }(),
			func() any { if (alEq(op, alSym("b")) && (!(tgt == nil))) { return alPut(bM, tgt, alWrap((func() any { if alHas(bM, tgt) { return alGet(bM, tgt) }; return 0 }() + 1))) }; return bM }(),
		)
	}
}

// True when `ins` is a side-effect-free single-instruction flag setter safe to rotate to a loop back-edge.
// local
func xaBeA64RotCmpP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("cmp-r"), alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("tst-r"), alSym("tst-bm"), alSym("tst-bm0"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		return true
	default:
		return nil
	}
}

// True when `ins` is a single-instruction zero/bit conditional branch safe to rotate to a loop back-edge.
// local
func xaBeA64RotBr1P(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"):
		return true
	default:
		return nil
	}
}

// True when `op` is an unconditional terminator so the next `(lbl ...)` is NOT entered by fallthrough.
// local
func xaBeA64RotUncondTermP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("b"), alSym("b-far"), alSym("br"), alSym("ret"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// True when `xs` contains `(b tgt)` later in the IR list (ensures `tgt` is a genuine loop back-edge).
// local
func xaBeA64RotHasBAfterP(xs any, tgt any) any {
	if (xs == nil) {
		return nil
	} else if (alEq(alHead(alHead(xs)), alSym("b")) && alEqual(alHead(alTail(alHead(xs))), tgt)) {
		return true
	} else {
		return xaBeA64RotHasBAfterP(alTail(xs), tgt)
	}
}

// True when `lh` is a single-pred local loop header referenced solely by one unconditional `(b lh)` back-edge.
// local
func xaBeA64RotHdrOkP(lh any, allRefs any, bRefs any) any {
	return alAnd(
		xaBeX64PeepLocalLblP(lh),
		func() any {
			return (alHas(allRefs, lh) && (alGet(allRefs, lh) == 1) && alHas(bRefs, lh) && (alGet(bRefs, lh) == 1))
		},
	)
}

// Rotate single-pred top-tested loops into bottom-tested form: handles both `CMP + bcond` and 1-insn
// `cbz`/`cbnz`/`tbz`/`tbnz` headers in shrink-wrapped `(b Lb) (lbl Lh) ... (lbl Lb)` and fallthrough forms.
// local
func xaBeA64RotCollect(xs any, allRefs any, bRefs any, rotM any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), rotM)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if (alEq(alHead(ins), alSym("b")) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("lbl")) &&
			alTruthy(xaBeA64RotHdrOkP(alHead(alTail(alHead(r1))), allRefs, bRefs)) &&
			pairp(alTail(r1)) &&
			alTruthy(xaBeA64RotCmpP(alHead(alTail(r1)))) &&
			pairp(alTail(alTail(r1))) &&
			alEq(alHead(nth(2, r1)), alSym("bcond")) &&
			pairp(alTail(alTail(alTail(r1)))) &&
			alEq(alHead(nth(3, r1)), alSym("lbl")) &&
			alEqual(alHead(alTail(ins)), alHead(alTail(nth(3, r1)))) &&
			(!(alEqual(alHead(alTail(alHead(r1))), alHead(alTail(ins))))) &&
			(!(alEqual(alHead(alTail(alHead(r1))), nth(2, nth(2, r1))))) &&
			alTruthy(func() any {
				cc := nth(1, nth(2, r1))
				return ((!(alEqual(cc, "al"))) && (!(alEqual(cc, "nv"))))
			}())) {
			lh := alHead(alTail(alHead(r1)))
			cmpIns := alHead(alTail(r1))
			brIns := nth(2, r1)
			lb := alHead(alTail(ins))
			invCc := xaBeA64InvertCc(nth(1, brIns))
			lx := nth(2, brIns)
			return xaBeA64RotCollect(
				alTail(alTail(alTail(r1))),
				allRefs,
				bRefs,
				alPut(rotM, lh, []any{cmpIns, []any{alSym("bcond"), invCc, lb}, []any{alSym("b"), lx}}),
				acc,
			)
		} else if (alEq(alHead(ins), alSym("b")) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("lbl")) &&
			alTruthy(xaBeA64RotHdrOkP(alHead(alTail(alHead(r1))), allRefs, bRefs)) &&
			pairp(alTail(r1)) &&
			alTruthy(xaBeA64RotBr1P(alHead(alTail(r1)))) &&
			pairp(alTail(alTail(r1))) &&
			alEq(alHead(nth(2, r1)), alSym("lbl")) &&
			alEqual(alHead(alTail(ins)), alHead(alTail(nth(2, r1)))) &&
			(!(alEqual(alHead(alTail(alHead(r1))), alHead(alTail(ins))))) &&
			(!(alEqual(alHead(alTail(alHead(r1))), xaBeA64PeepBrTgt(alHead(alTail(r1)))))) &&
			(!(xaBeA64PeepInvertBr(alHead(alTail(r1)), alHead(alTail(ins))) == nil))) {
			lh := alHead(alTail(alHead(r1)))
			brIns := alHead(alTail(r1))
			lb := alHead(alTail(ins))
			inv := xaBeA64PeepInvertBr(brIns, lb)
			lx := xaBeA64PeepBrTgt(brIns)
			return xaBeA64RotCollect(
				alTail(alTail(r1)),
				allRefs,
				bRefs,
				alPut(rotM, lh, []any{inv, []any{alSym("b"), lx}}),
				acc,
			)
		} else if (alEq(alHead(ins), alSym("lbl")) &&
			pairp(acc) &&
			(!alTruthy(xaBeA64RotUncondTermP(alHead(alHead(acc))))) &&
			alTruthy(xaBeA64RotHdrOkP(alHead(alTail(ins)), allRefs, bRefs)) &&
			pairp(r1) &&
			alTruthy(xaBeA64RotCmpP(alHead(r1))) &&
			pairp(alTail(r1)) &&
			alEq(alHead(alHead(alTail(r1))), alSym("bcond")) &&
			alTruthy(func() any {
				cc := nth(1, alHead(alTail(r1)))
				lh := alHead(alTail(ins))
				return alAnd(
					(!(alEqual(cc, "al"))),
					func() any {
						return alAnd(
							(!(alEqual(cc, "nv"))),
							func() any {
								return alAnd(
									(!(alEqual(lh, nth(2, alHead(alTail(r1)))))),
									func() any {
										return xaBeA64RotHasBAfterP(alTail(alTail(r1)), lh)
									},
								)
							},
						)
					},
				)
			}())) {
			lh := alHead(alTail(ins))
			cmpIns := alHead(r1)
			brIns := alHead(alTail(r1))
			invCc := xaBeA64InvertCc(nth(1, brIns))
			lx := nth(2, brIns)
			return xaBeA64RotCollect(
				alTail(alTail(r1)),
				allRefs,
				bRefs,
				alPut(rotM, lh, []any{cmpIns, []any{alSym("bcond"), invCc, lh}, []any{alSym("b"), lx}}),
				alCons(ins, alCons(brIns, alCons(cmpIns, acc))),
			)
		} else if (alEq(alHead(ins), alSym("lbl")) &&
			pairp(acc) &&
			(!alTruthy(xaBeA64RotUncondTermP(alHead(alHead(acc))))) &&
			alTruthy(xaBeA64RotHdrOkP(alHead(alTail(ins)), allRefs, bRefs)) &&
			pairp(r1) &&
			alTruthy(xaBeA64RotBr1P(alHead(r1))) &&
			alTruthy(func() any {
				lh := alHead(alTail(ins))
				brIns := alHead(r1)
				return alAnd(
					(!(alEqual(lh, xaBeA64PeepBrTgt(brIns)))),
					func() any {
						return alAnd(
							(!(xaBeA64PeepInvertBr(brIns, lh) == nil)),
							func() any {
								return xaBeA64RotHasBAfterP(alTail(r1), lh)
							},
						)
					},
				)
			}())) {
			lh := alHead(alTail(ins))
			brIns := alHead(r1)
			inv := xaBeA64PeepInvertBr(brIns, lh)
			lx := xaBeA64PeepBrTgt(brIns)
			return xaBeA64RotCollect(
				alTail(r1),
				allRefs,
				bRefs,
				alPut(rotM, lh, []any{inv, []any{alSym("b"), lx}}),
				alCons(ins, alCons(brIns, acc)),
			)
		} else {
			return xaBeA64RotCollect(r1, allRefs, bRefs, rotM, alCons(ins, acc))
		}
	}
}

// Substitute rotated `(b Lh)` back-edges using `rot-m` from `xa-be-a64-rot-collect`.
// local
func xaBeA64RotApply(xs any, rotM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("b")) && alHas(rotM, alHead(alTail(ins)))) {
			return xaBeA64RotApply(alTail(xs), rotM, xaRevPrepend(alGet(rotM, alHead(alTail(ins))), acc))
		} else {
			return xaBeA64RotApply(alTail(xs), rotM, alCons(ins, acc))
		}
	}
}

// Rotate eligible single-pred top-tested loops in `ir` into bottom-tested form.
func xaBeA64RotRun(ir any) any {
	refs := xaBeA64RotCountRefs(ir, map[any]any{}, map[any]any{})
	rc := xaBeA64RotCollect(ir, alHead(refs), alTail(refs), map[any]any{}, nil)
	if (alLen(alTail(rc)) == 0) {
		return ir
	} else {
		return xaBeA64RotApply(alHead(rc), alTail(rc), nil)
	}
}

// True when ARMv8 condition `cc` depends only on Z and/or N flags (exact for `tst` vs `and + cmp #0`).
func xaBeA64PpZnCcP(cc any) any {
	return (alEqual(cc, "eq") ||
		alEqual(cc, "e") ||
		alEqual(cc, "ne") ||
		alEqual(cc, "mi") ||
		alEqual(cc, "pl"))
}

// Try folding `(and-bm/and-bm0/and-r d ...); (cmp-i d 0); <Z/N consumer>` using exact global liveness and `flag-m`.
func xaBeA64PpFoldAndCmp0(ins any, r1 any, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any) any {
	if ((flagM == nil) ||
		(!pairp(r1)) ||
		(!pairp(alTail(r1))) ||
		(!(alEq(alHead(alHead(r1)), alSym("cmp-i")))) ||
		(!(alEqual(nth(2, alHead(r1)), 0)))) {
		return nil
	} else {
		op := alHead(ins)
		d := nth(1, ins)
		c0 := alHead(r1)
		ins2 := alHead(alTail(r1))
		op2 := alHead(ins2)
		tail := alTail(alTail(r1))
		if ((!numberp(d)) ||
			(d >= 31) ||
			(!(alEqual(nth(1, c0), d))) ||
			(!(alTruthy(xaBeA64PpDeadAfterP(d, alTail(r1), lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))))) {
			return nil
		} else {
			tstIns := func() any {
				if (alEq(op, alSym("and-bm")) && (nth(2, ins) < 31)) {
					return []any{alSym("tst-bm"), nth(2, ins), nth(3, ins), nth(4, ins)}
				} else if (alEq(op, alSym("and-bm0")) && (nth(2, ins) < 31)) {
					return []any{alSym("tst-bm0"), nth(2, ins), nth(3, ins), nth(4, ins)}
				} else if (alEq(op, alSym("and-r")) && (nth(2, ins) < 31) && (nth(3, ins) < 31)) {
					return []any{alSym("tst-r"), nth(2, ins), nth(3, ins)}
				} else {
					return nil
				}
			}()
			if (tstIns == nil) {
				return nil
			} else if (alEq(op2, alSym("bcond")) &&
				alTruthy(xaBeA64PpZnCcP(nth(1, ins2))) &&
				alTruthy(xaBeA64PeepFlagsDeadBothP(tail, nth(2, ins2), flagM))) {
				if (alEq(op, alSym("and-bm")) &&
					alEqual(nth(4, ins), 0) &&
					(alEqual(nth(1, ins2), "eq") || alEqual(nth(1, ins2), "e") || alEqual(nth(1, ins2), "ne"))) {
					return alCons([]any{
						func() any { if alEqual(nth(1, ins2), "ne") { return alSym("tbnz") }; return alSym("tbz") }(),
						nth(2, ins),
						(alWrap((64 - nth(3, ins))) & 63),
						nth(2, ins2),
					}, tail)
				} else {
					return alCons(tstIns, alTail(r1))
				}
			} else if ((alEq(op2, alSym("cset")) ||
					alEq(op2, alSym("csel")) ||
					alEq(op2, alSym("csinc")) ||
					alEq(op2, alSym("csinv")) ||
					alEq(op2, alSym("csneg"))) &&
				alTruthy(xaBeA64PpZnCcP(func() any { if alEq(op2, alSym("cset")) { return nth(2, ins2) }; return nth(4, ins2) }())) &&
				alTruthy(xaBeA64PeepFlagsDeadNextP(tail, flagM, 32))) {
				return alCons(tstIns, alTail(r1))
			} else {
				return nil
			}
		}
	}
}

// True when `ins` is a non-flag-touching op that neither reads nor writes GPR `r` (safe between chained `csel*` consumers).
// local
func xaBeA64PpChainSkipP(ins any, r any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldur-x"), alSym("ldr-x"), alSym("ldur-w"), alSym("ldr-w"), alSym("ldur-h"), alSym("ldr-h"), alSym("ldur-b"), alSym("ldr-b"), alSym("mov-rr"), alSym("add-i"), alSym("sub-i"):
		return ((!(alEqual(nth(1, ins), r))) && (!(alEqual(nth(2, ins), r))))
	case alSym("ldur-d"), alSym("ldr-d"):
		return (!(alEqual(nth(2, ins), r)))
	case alSym("movz"), alSym("movk"):
		return (!(alEqual(nth(1, ins), r)))
	default:
		return nil
	}
}

// Walk a chain of 1..6 `csel`/`csinc`/`csinv`/`csneg` consumers (with optional non-flag loads/movs) of `(cset r cc); (cmp-i r 0)`.
// Returns `(cons rewritten-insns-list rest-tail)` when `r` and NZCV both die cleanly at the end of the chain, else nil.
// local
func xaBeA64PpCsetChainLoop(xs any, r any, cc any, rKilled any, matched any, out any, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any, fuel any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rest := alTail(xs)
		if ((alEq(op, alSym("csel")) ||
				alEq(op, alSym("csinc")) ||
				alEq(op, alSym("csinv")) ||
				alEq(op, alSym("csneg"))) &&
			(!(alEqual(nth(2, ins), r))) &&
			(!(alEqual(nth(3, ins), r))) &&
			(alEqual(nth(4, ins), "ne") || alEqual(nth(4, ins), "eq") || alEqual(nth(4, ins), "e"))) {
			ncc := func() any { if alEqual(nth(4, ins), "ne") { return cc }; return xaBeA64InvertCc(cc) }()
			nins := []any{op, nth(1, ins), nth(2, ins), nth(3, ins), ncc}
			rk1 := alOr(rKilled, func() any { return alEqual(nth(1, ins), r) })
			out1 := alCons(nins, out)
			if ((alTruthy(rk1) ||
					alTruthy(xaBeA64PpDeadAfterP(r, rest, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) &&
				alTruthy(xaBeA64PeepFlagsDeadNextP(rest, flagM, 32))) {
				return alCons(reverse(out1), rest)
			} else {
				return xaBeA64PpCsetChainLoop(
					rest,
					r,
					cc,
					rk1,
					true,
					out1,
					lblM,
					linM,
					flagM,
					callUseM,
					singleRetP,
					rawMvP,
					alWrap((fuel - 1)),
				)
			}
		} else if (alTruthy(matched) && alTruthy(xaBeA64PpChainSkipP(ins, r))) {
			return xaBeA64PpCsetChainLoop(
				rest,
				r,
				cc,
				rKilled,
				true,
				alCons(ins, out),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				alWrap((fuel - 1)),
			)
		} else {
			return nil
		}
	}
}

// Try folding `(cset r cc); (cmp-i r 0); <csel* chain>` into direct `csel*` ops when `r` and NZCV die at chain end.
func xaBeA64PpFoldCsetCsel(ins any, r1 any, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any) any {
	if ((flagM == nil) || (!pairp(r1)) || (!pairp(alTail(r1)))) {
		return nil
	} else {
		r := nth(1, ins)
		cc := nth(2, ins)
		c0 := alHead(r1)
		if ((r < 31) &&
			(xaBeA64CcCode(cc) < 14) &&
			alEq(alHead(c0), alSym("cmp-i")) &&
			alEqual(nth(1, c0), r) &&
			alEqual(nth(2, c0), 0)) {
			return xaBeA64PpCsetChainLoop(
				alTail(r1),
				r,
				cc,
				nil,
				nil,
				nil,
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
				6,
			)
		} else {
			return nil
		}
	}
}

// Fold `(cmp-i x 0)` + `(bcond eff-cc tgt)` into `cbz`/`cbnz`/`tbnz`/`tbz` when `eff-cc` matches, else nil.
func xaBeA64PpCmp0Br(cmpIns any, effCc any, tgt any) any {
	if (alEq(alHead(cmpIns), alSym("cmp-i")) && alEqual(nth(2, cmpIns), 0) && (nth(1, cmpIns) < 31)) {
		x := nth(1, cmpIns)
		if (alEqual(effCc, "eq") || alEqual(effCc, "e")) {
			return []any{alSym("cbz"), x, tgt}
		} else if alEqual(effCc, "ne") {
			return []any{alSym("cbnz"), x, tgt}
		} else if alEqual(effCc, "lt") {
			return []any{alSym("tbnz"), x, 63, tgt}
		} else if alEqual(effCc, "ge") {
			return []any{alSym("tbz"), x, 63, tgt}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

