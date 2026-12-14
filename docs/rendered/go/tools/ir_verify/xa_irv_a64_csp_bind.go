// [Alien pure view (go) | 193 fns, 0 structs | 0 effectful]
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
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

// Key of AIR position `(bid, idx)`.
// local
func xavA64CspPk(bid int64, idx int64) int64 {
	return alWrap((alWrap((alWrap((bid + 1)) * 65536)) + alWrap((idx + 1))))
}

// True when `call.clo` instruction `pi` (val-ty `vt`) takes the two-path lowering of xa-be-a64-emit-call-clo-ex: at
// most 8 arguments after the closure, at most one destination and only GPR arguments.
// local
func xavA64CspCloTwoP(pi []any, vt map[any]any) bool {
	args := func() any { if pairp(nth(2, pi)) { return alTail(nth(2, pi)) }; return nil }()
	return ((xavListLen(args) <= 8) &&
		(xavListLen(nth(0, pi)) <= 1) &&
		alTruthy(xavListFold(
			func(ok bool, a any) bool {
				return (alTruthy(ok) &&
					alTruthy(func() any {
						ty := func() any { if symbolp(a) { return alMapGetOr(vt, alStr(a), "val") }; return "val" }()
						return (!(alTruthy(member(ty, []any{"f64", "f32", "vec"}))))
					}()))
			},
			true,
			args,
		)))
}

// Expected hot path of AIR instruction `pi`: "fast" for a two-path `call.clo`, else "main".
// local
func xavA64CspHotPath(pi any, vt map[any]any) string {
	if (pairp(pi) && alEqual(nth(1, pi), "call.clo") && alTruthy(xavA64CspCloTwoP(pi, vt))) {
		return "fast"
	} else {
		return "main"
	}
}

// Total number of AIR positions (instructions and terminators) of `af`.
// local
func xavA64CspNpos(af []any) int64 {
	return xavListFold(
		func(acc int64, b any) int64 {
			return alWrap((acc + alWrap((alLen(alAt(b, 6)) + 1))))
		},
		0,
		alAt(af, 1),
	)
}

// Walk of A-CSP-0 over the imap entries `es` in order: `(values err S0 hot-map cold-map)`. The ranges are contiguous from
// the first start to `n` (hot, cold and duplicate ranges may interleave: a pass can place out-of-line code between hot
// blocks or copy a block's code elsewhere); each AIR position has one hot range on its lowering's hot path, each
// block's hot ranges come in instruction order from 0 to its terminator as one group among the hot ranges, each cold
// range has an owner with a hot range (or the prologue, `(-1 -1)`), at most one per owner, on `slow` exactly for a
// two-path `call.clo`, and any number of duplicate ranges may name a hot position (xav-a64-csp-dup-ent-err; `dg` maps
// `(bid . K)` to the next position of copy `K`). `cur` is
// `(bid . next-idx)` of the open hot block, `seen` the finished blocks; the duplicate ranges are kept in the cold map
// under xav-a64-csp-dup-key.
// local
func xavA64CspImapWalk(es []any, af []any, n int64, cur any, seen map[any]any, s0 int64, pe int64, hm map[any]any, cm map[any]any, k int64, dg map[any]any) (*string, int64, map[any]any, map[any]any) {
	if (es == nil) {
		if (!(pe == n)) {
			return "imap ranges do not reach the end of the function", s0, hm, cm
		} else if (!(k == xavA64CspNpos(af))) {
			return "imap does not hold one hot range per AIR instruction", s0, hm, cm
		} else if (pairp(cur) &&
			(!(alTail(cur) == alWrap((alLen(alAt(alAt(alAt(af, 10), alHead(cur)), 6)) + 1))))) {
			return alCat("imap block ", alStr(alHead(cur)), " ends before its terminator"), s0, hm, cm
		} else {
			return xavA64CspColdOwnersErr(af, hm, cm, s0)
		}
	} else {
		e := alHead(es)
		path := xavA64CspPath(nth(2, e))
		cold := (alEqual(path, "slow") || alEqual(path, "rt-cold"))
		dup := alEqual(path, "dup")
		pro := alEqual(path, "pro")
		err := func() any {
			if (!((nth(3, e) <= nth(4, e)) && (nth(4, e) <= n))) {
				return alCat("imap range out of order: ", alStr(e))
			} else if ((pe >= 0) && (!(nth(3, e) == pe))) {
				return alCat("imap ranges leave a gap or overlap at ", alStr(e))
			} else if alTruthy(cold) {
				return xavA64CspColdEntErr(af, e, cm)
			} else if alTruthy(dup) {
				return xavA64CspDupEntErr(af, e, dg)
			} else if alTruthy(pro) {
				if ((nth(0, e) == -1) && (nth(1, e) == -1) && (nth(3, e) < nth(4, e))) {
					return nil
				} else {
					return alCat("malformed imap prologue range: ", alStr(e))
				}
			} else {
				return xavA64CspHotEntErr(af, e, cur, seen)
			}
		}()
		if (!(err == nil)) {
			return err, s0, hm, cm
		} else if alTruthy(pro) {
			return xavA64CspImapWalk(
				alTail(es),
				af,
				n,
				cur,
				seen,
				func() any { if (s0 < 0) { return nth(3, e) }; return s0 }(),
				nth(4, e),
				hm,
				alPut(cm, alWrap((-1099511627776 - nth(3, e))), []any{nth(3, e), nth(4, e)}),
				k,
				dg,
			)
		} else if alTruthy(cold) {
			return xavA64CspImapWalk(
				alTail(es),
				af,
				n,
				cur,
				seen,
				func() any { if (s0 < 0) { return nth(3, e) }; return s0 }(),
				nth(4, e),
				hm,
				func() any {
					ck := func() any { if ((nth(0, e) == -1) && (nth(1, e) == -1)) { return alWrap((-2199023255552 - nth(3, e))) }; return xavA64CspPk(nth(0, e), nth(1, e)) }()
					return alPut(cm, ck, []any{nth(3, e), nth(4, e), nth(2, e)})
				}(),
				k,
				dg,
			)
		} else if alTruthy(dup) {
			return xavA64CspImapWalk(
				alTail(es),
				af,
				n,
				cur,
				seen,
				func() any { if (s0 < 0) { return nth(3, e) }; return s0 }(),
				nth(4, e),
				hm,
				func() any {
					dk := xavA64CspDupKey(nth(0, e), nth(1, e))
					return alPut(cm, dk, alCons([]any{nth(3, e), nth(4, e), nth(1, nth(2, e))}, alMapGetOr(cm, dk, nil)))
				}(),
				k,
				alPut(dg, alCons(nth(0, e), nth(1, nth(2, e))), alWrap((nth(1, e) + 1))),
			)
		} else {
			newb := ((cur == nil) || (!(alHead(cur) == nth(0, e))))
			return xavA64CspImapWalk(
				alTail(es),
				af,
				n,
				alCons(nth(0, e), alWrap((nth(1, e) + 1))),
				func() any { if (alTruthy(newb) && pairp(cur)) { return alPut(seen, alHead(cur), true) }; return seen }(),
				func() any { if (s0 < 0) { return nth(3, e) }; return s0 }(),
				nth(4, e),
				alPut(hm, xavA64CspPk(nth(0, e), nth(1, e)), []any{nth(3, e), nth(4, e), nth(2, e)}),
				cm,
				alWrap((k + 1)),
				dg,
			)
		}
	}
}

// Cold-map key of the duplicate ranges `((s e K) ...)` of AIR position `(bid, idx)` (negative: no cold range key).
// local
func xavA64CspDupKey(bid int64, idx int64) int64 {
	return alWrap((-1 - xavA64CspPk(bid, idx)))
}

// Diagnostic for the duplicate imap entry `e` = `(bid idx (dup K) s e)`, or nil: an AIR position on the lowering's
// `main` hot path (no two-path `call.clo`). A duplicate carries no call (xav-a64-csp-dup-call-err) and no def anchor
// (its owner path `dup` matches none), so its code only moves and computes words; the edges leaving it rename like its
// position's (xav-a64-csp-edge-ren).
// local
func xavA64CspDupEntErr(af []any, e []any, dg map[any]any) *string {
	pi := xavA64CspAirIns(af, nth(0, e), nth(1, e))
	if (pi == nil) {
		return alCat("imap names no AIR instruction: ", alStr(e))
	} else if (!(alEqual(xavA64CspHotPath(pi, alAt(af, 3)), "main"))) {
		return alCat("imap duplicate of a two-path instruction: ", alStr(e))
	} else {
		return nil
	}
}

// Diagnostic for the hot imap entry `e` under the open block `cur` and the finished blocks `seen`, or nil.
// local
func xavA64CspHotEntErr(af []any, e []any, cur any, seen map[any]any) *string {
	bid := nth(0, e)
	idx := nth(1, e)
	pi := xavA64CspAirIns(af, bid, idx)
	newb := ((cur == nil) || (!(alHead(cur) == bid)))
	if (pi == nil) {
		return alCat("imap names no AIR instruction: ", alStr(e))
	} else if (!(alEqual(xavA64CspPath(nth(2, e)), xavA64CspHotPath(pi, alAt(af, 3))))) {
		return alCat("imap hot path of ", alStr(e), " is not the lowering path of ", nth(1, pi))
	} else if (alTruthy(newb) &&
		pairp(cur) &&
		(!(alTail(cur) == alWrap((alLen(alAt(alAt(alAt(af, 10), alHead(cur)), 6)) + 1))))) {
		return alCat("imap block ", alStr(alHead(cur)), " ends before its terminator")
	} else if (alTruthy(newb) && alHas(seen, bid)) {
		return alCat("imap block ", alStr(bid), " is not contiguous")
	} else if (!(idx == func() any { if alTruthy(newb) { return 0 }; return alTail(cur) }())) {
		return alCat("imap ranges of block ", alStr(bid), " are not in AIR order at ", alStr(e))
	} else {
		return nil
	}
}

// Diagnostic for the cold imap entry `e` (cold ranges so far `cm`), or nil: a non-empty range, at most one per owner, on
// the `slow` path exactly for a two-path `call.clo`.
// local
func xavA64CspColdEntErr(af []any, e []any, cm map[any]any) *string {
	pi := xavA64CspAirIns(af, nth(0, e), nth(1, e))
	two := alAnd(
		pairp(pi),
		func() any {
			return alAnd(alEqual(nth(1, pi), "call.clo"), func() any { return xavA64CspCloTwoP(pi, alAt(af, 3)) })
		},
	)
	if (!(nth(3, e) < nth(4, e))) {
		return alCat("imap cold range is empty: ", alStr(e))
	} else if ((!((nth(0, e) == -1) && (nth(1, e) == -1))) && alHas(cm, xavA64CspPk(nth(0, e), nth(1, e)))) {
		return alCat("imap owner has two cold ranges: ", alStr(e))
	} else if (!(alEq(alEqual(xavA64CspPath(nth(2, e)), "slow"), two))) {
		return alCat("imap cold path of ", alStr(e), " does not match its lowering")
	} else {
		return nil
	}
}

// Final A-CSP-0 walk result: every cold range's owner has a hot range (or is the prologue).
// local
func xavA64CspColdOwnersErr(af []any, hm map[any]any, cm map[any]any, s0 int64) (*string, int64, map[any]any, map[any]any) {
	bad := alMapFold(func(acc any, key int64, r any) any {
		if ((!(acc == nil)) || (key < 0) || alHas(hm, key) || (key == xavA64CspPk(-1, -1))) {
			return acc
		} else {
			return alCat("imap cold range has no owner: ", alStr(r))
		}
	}, nil, cm)
	return bad, s0, hm, cm
}

// Map `label -> defining index` of `v`.
// local
func xavA64CspLblMap(v []any, i int64, n int64, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else if alEq(alHead(alAt(v, i)), alSym("lbl")) {
		return xavA64CspLblMap(v, alWrap((i + 1)), n, alPut(m, xavI1(alAt(v, i)), i))
	} else {
		return xavA64CspLblMap(v, alWrap((i + 1)), n, m)
	}
}

// Diagnostic for a cold range `(s e)` of owner hot range `(hs he)`: its first instruction is a label targeted from the
// owner's hot range and from nowhere outside the two ranges, and it ends in `b` back into the owner's hot range (or a
// direct AIR successor block of its owner when jump-threading folded a trivial jump), or in a noreturn trap (`brk #0`),
// or (`falls-p`) falls through into a duplicate of code after its owner.
// True when v[j, e) contains only straight-line non-branching non-label ops (and calls only to noreturn traps).
// local
func xavA64CspPureTrapP(v []any, j int64, e int64) bool {
	if (j >= e) {
		return true
	} else {
		ins := alAt(v, j)
		if (alEq(alHead(ins), alSym("lbl")) ||
			alEq(alHead(ins), alSym("ret")) ||
			alEq(alHead(ins), alSym("br")) ||
			alEq(alHead(ins), alSym("blr")) ||
			alTruthy(xavA64CspBrP(ins))) {
			return nil
		} else if (alEq(alHead(ins), alSym("bl")) && (!alTruthy(xavA64TrapLblP(xavI1(ins))))) {
			return nil
		} else {
			return xavA64CspPureTrapP(v, alWrap((j + 1)), e)
		}
	}
}

// local
func xavA64CspColdShapeErr(af []any, v []any, s int64, e int64, hs int64, he int64, lm map[any]any, fallsP bool, ok int64, hm map[any]any) *string {
	l0 := alAt(v, s)
	lbl := func() any { if alEq(alHead(l0), alSym("lbl")) { return xavI1(l0) }; return nil }()
	last := alAt(v, alWrap((e - 1)))
	tgt := xavA64CspBrTgt(last)
	ti := func() any { if (tgt == nil) { return -1 }; return alMapGetOr(lm, tgt, -1) }()
	refs := xavA64CspLblRefs(v, 0, alLen(v), lbl, nil)
	if (lbl == nil) {
		return alCat("@", alStr(s), ": cold range does not begin with a label")
	} else if (!(alTruthy(xavListFold(
		func(acc bool, j any) bool {
			return (alTruthy(acc) || ((j >= hs) && (j < he)))
		},
		nil,
		refs,
	)))) {
		return alCat("@", alStr(s), ": cold range is not entered from its owner's hot range")
	} else if ((!(alEq(alHead(last), alSym("brk")) &&
			(alWrap((e - s)) <= 7) &&
			alTruthy(xavA64CspPureTrapP(v, alWrap((s + 1)), alWrap((e - 1)))))) &&
		(!(alTruthy(xavListFold(
			func(ok2 bool, j any) bool {
				return (alTruthy(ok2) && (((j >= hs) && (j < he)) || ((j >= s) && (j < e))))
			},
			true,
			refs,
		))))) {
		return alCat("@", alStr(s), ": cold range is entered from outside its owner")
	} else if alEq(alHead(last), alSym("brk")) {
		return nil
	} else if (alTruthy(member(alHead(last), []any{alSym("b"), alSym("b-far")})) && (ti >= hs) && (ti < he)) {
		return nil
	} else if (alTruthy(member(alHead(last), []any{alSym("b"), alSym("b-far")})) &&
		(ti >= 0) &&
		alTruthy(xavA64CspColdRejoinSuccP(af, v, hm, ti, ok))) {
		return nil
	} else if (alTruthy(fallsP) && (!alTruthy(xavA64CspBrP(last)))) {
		return nil
	} else {
		return alCat("@", alStr(alWrap((e - 1))), ": cold range neither rejoins its owner's hot range nor ends in a noreturn trap")
	}
}

// True when branch target index `ti` is at the start (ignoring leading labels) of a direct AIR successor block of the
// owner block encoded in `ok`.
// local
func xavA64CspColdRejoinSuccP(af []any, v []any, hm map[any]any, ti int64, ok int64) bool {
	ob := alWrap((alShr(ok, 16) - 1))
	if ((ob < 0) || (ob >= alAt(af, 6))) {
		return nil
	} else {
		return xavListFold(
			func(hit bool, e any) bool {
				if alTruthy(hit) {
					return true
				} else {
					h := alMapGetOr(hm, xavA64CspPk(alHead(e), 0), nil)
					return (pairp(h) &&
						(ti >= nth(0, h)) &&
						(ti <= nth(1, h)) &&
						alTruthy(xavA64CspNocodeP(v, nth(0, h), ti)))
				}
			},
			nil,
			alAt(alAt(af, 7), ob),
		)
	}
}

// Diagnostic for a prologue-owned cold range v[s, e) (stack-guard, fuel and shrink-wrap stub code), or nil: it holds
// no call other than a noreturn trap.
// local
func xavA64CspStubErr(v []any, s int64, e int64) *string {
	if (s >= e) {
		return nil
	} else if (alTruthy(member(alHead(alAt(v, s)), []any{alSym("bl"), alSym("blr")})) &&
		(!(alTruthy(xavA64CspNoreturnP(xavI1(alAt(v, s)))) &&
			(alWrap((s + 1)) < e) &&
			alEq(alHead(alAt(v, alWrap((s + 1)))), alSym("brk"))))) {
		return alCat("@", alStr(s), ": call in a prologue-owned cold range")
	} else {
		return xavA64CspStubErr(v, alWrap((s + 1)), e)
	}
}

// Indices of the branches of v[i, n) targeting `lbl`, on `acc`.
// local
func xavA64CspLblRefs(v []any, i int64, n int64, lbl any, acc []any) []any {
	if ((i >= n) || (lbl == nil)) {
		return acc
	} else if alEqual(xavA64CspBrTgt(alAt(v, i)), lbl) {
		return xavA64CspLblRefs(v, alWrap((i + 1)), n, lbl, alCons(i, acc))
	} else {
		return xavA64CspLblRefs(v, alWrap((i + 1)), n, lbl, acc)
	}
}

// Owner vector of `n` instructions: `(vec bid idx path cold-p)` for every index of a hot, cold or duplicate range, nil in
// the prologue region and a `(pro)` range.
// local
func xavA64CspOwners(es []any, n int64) []any {
	return xavA64CspRangeVec(
		reverse(
			xavListFold(
				func(a []any, e any) []any {
					return alCons([]any{
						nth(3, e),
						nth(4, e),
						func() any {
							if alEqual(xavA64CspPath(nth(2, e)), "pro") {
								return nil
							} else {
								return []any{
									nth(0, e),
									nth(1, e),
									xavA64CspPath(nth(2, e)),
									member(xavA64CspPath(nth(2, e)), []any{"slow", "rt-cold"}),
								}
							}
						}(),
					}, a)
				},
				nil,
				es,
			),
		),
		n,
	)
}

// `k` nils on `acc`.
// local
func xavA64CspNils(k int64, acc []any) []any {
	if (k <= 0) {
		return acc
	} else {
		return xavA64CspNils(alWrap((k - 1)), alCons(nil, acc))
	}
}

// Vector of `n` entries holding `o` at every index of each `(s e o)` of the ascending disjoint ranges `rs`, nil
// elsewhere (built as one list, linear in `n`).
// local
func xavA64CspRangeVec(rs []any, n int64) []any {
	return alApply(vec, xavA64CspRangeList(reverse(rs), n, nil))
}

// Entries [0, p) of xav-a64-csp-range-vec for the descending ranges `rs`, onto `acc`.
// local
func xavA64CspRangeList(rs []any, p int64, acc []any) []any {
	if (rs == nil) {
		return xavA64CspReps(alWrap((p - 0)), nil, acc)
	} else {
		r := alHead(rs)
		s := nth(0, r)
		e := func() any { if (nth(1, r) < p) { return nth(1, r) }; return p }()
		return xavA64CspRangeList(
			alTail(rs),
			func() any { if (s < p) { return s }; return p }(),
			xavA64CspReps(
				alWrap((e - func() any { if (s < e) { return s }; return e }())),
				nth(2, r),
				xavA64CspReps(alWrap((p - e)), nil, acc),
			),
		)
	}
}

// `k` copies of `x` on `acc`.
// local
func xavA64CspReps(k int64, x any, acc []any) []any {
	if (k <= 0) {
		return acc
	} else {
		return xavA64CspReps(alWrap((k - 1)), x, alCons(x, acc))
	}
}

// A-CSP-0 imap check of entry ranges `es` against `af`: `(values err bind)` with
// `bind = (vec owners hot-map cold-map S0 H)` (S0 the body start, H the hot end).
// local
func xavA64CspImapCheck(es []any, af []any, v []any) (*string, any) {
	n := alLen(v)
	e1, s0, hm, cm0 := xavA64CspImapWalk(
	es,
	af,
	n,
	nil,
	map[any]any{},
	-1,
	-1,
	map[any]any{},
	map[any]any{},
	0,
	map[any]any{},
)
	if (!(e1 == nil)) {
		return e1, nil
	} else {
		cm := alMapFold(func(m map[any]any, k int64, r any) map[any]any {
			if ((k < 0) && (k > -2199023255552)) {
				return m
			} else {
				return alNarrow[map[any]any](alPut(m, k, r))
			}
		}, map[any]any{}, cm0)
		dm := alMapFold(func(m map[any]any, k int64, r any) map[any]any {
			if ((k < 0) && (k > -1099511627776)) {
				return alNarrow[map[any]any](alPut(m, alWrap((-1 - k)), r))
			} else {
				return m
			}
		}, map[any]any{}, cm0)
		pm := xavA64CspProMap(v, 0, n, nil, -1, -1)
		e5 := alMapFold(func(acc any, k int64, r any) any {
			if ((!(acc == nil)) || (k > -1099511627776) || (k <= -2199023255552)) {
				return acc
			} else {
				return xavA64CspProRngErr(v, pm, nth(0, r), nth(1, r))
			}
		}, nil, cm0)
		ds := alMapFold(func(m map[any]any, k int64, rs any) map[any]any {
			return xavListFold(
				func(m2 map[any]any, r any) map[any]any {
					return alNarrow[map[any]any](alPut(m2, nth(0, r), k))
				},
				m,
				rs,
			)
		}, map[any]any{}, dm)
		lm := xavA64CspLblMap(v, 0, n, map[any]any{})
		e3 := alMapFold(func(acc any, k int64, r any) any {
			if (!(acc == nil)) {
				return acc
			} else if ((k <= -2199023255552) || (k == xavA64CspPk(-1, -1))) {
				return xavA64CspStubErr(v, nth(0, r), nth(1, r))
			} else {
				hr := alMapGetOr(hm, k, []any{0, s0, "main"})
				return xavA64CspColdShapeErr(
					af,
					v,
					nth(0, r),
					nth(1, r),
					nth(0, hr),
					nth(1, hr),
					lm,
					xavA64CspDupFallsP(af, ds, nth(1, r), k),
					k,
					hm,
				)
			}
		}, nil, cm)
		e4 := alMapFold(func(acc any, k int64, rs any) any {
			if (acc == nil) {
				return xavListFold(
					func(a any, r any) any {
						if (!(a == nil)) {
							return a
						} else if alTruthy(xavA64CspDupCallErr(v, nth(0, r), nth(1, r))) {
							return xavA64CspDupCallErr(v, nth(0, r), nth(1, r))
						} else {
							return xavA64CspDupShapeErr(v, nth(0, r), nth(1, r), alMapGetOr(hm, k, nil))
						}
					},
					nil,
					rs,
				)
			} else {
				return acc
			}
		}, nil, dm)
		if (!(e5 == nil)) {
			return e5, nil
		} else if (!(e3 == nil)) {
			return e3, nil
		} else if (!(e4 == nil)) {
			return e4, nil
		} else if alTruthy(alMapFold(func(acc bool, k int64, r any) bool {
			return (alTruthy(acc) || (alEqual(xavA64CspPath(nth(2, r)), "fast") && (!(alHas(cm, k)))))
		}, nil, hm)) {
			return "imap: a two-path call.clo has no slow cold range", nil
		} else {
			return nil, []any{xavA64CspOwners(es, n), hm, cm, s0, n, dm}
		}
	}
}

// Diagnostic for a `(pro)` range v[s, e), or nil: code of no AIR owner (the frame push of a shrink-wrapped path into
// the body, glue a pass placed in a shrink-wrapped prefix) holding no call. It binds no def anchor and renames on no
// edge (its values are fresh words), while every token rule (stores, clobbers, frame words) still checks it.
// local
func xavA64CspProRngErr(v []any, pm []any, s int64, e int64) *string {
	if alTruthy(xavA64CspProRngOkP(v, s, e)) {
		return nil
	} else {
		return alCat("@", alStr(s), ": imap prologue range holds a call")
	}
}

// True when v[j, e) holds no call.
// local
func xavA64CspProRngOkP(v []any, j int64, e int64) bool {
	if (j >= e) {
		return true
	} else if alTruthy(member(alHead(alAt(v, j)), []any{alSym("bl"), alSym("blr")})) {
		return nil
	} else {
		return xavA64CspProRngOkP(v, alWrap((j + 1)), e)
	}
}

// True when index `e` (the end of a cold range of owner key `ok`) starts a duplicate range (`ds`: start -> position key)
// of a later position of the owner's block or of a direct AIR successor block of the owner's block.
// local
func xavA64CspDupFallsP(af []any, ds map[any]any, e int64, ok int64) bool {
	dk := alMapGetOr(ds, e, -1)
	if (dk < 0) {
		return nil
	} else {
		ob := alWrap((alShr(ok, 16) - 1))
		db := alWrap((alShr(dk, 16) - 1))
		return (((db == ob) && ((dk & 65535) > (ok & 65535))) ||
			((ob >= 0) && (ob < alAt(af, 6)) && pairp(xavA64CspAlist(db, alAt(alAt(af, 7), ob)))))
	}
}

// Diagnostic for the duplicate range v[s, e) of a position with hot range `h` = `(hs he path)`, or nil: its
// instructions but labels, branches and register moves have, in order, the opcodes of the first ones of the hot range
// (a copy of the start of the position's code: registers may be renamed and moved, branches retargeted, inverted or
// added), and a duplicate holding a branch copies some computation (its edges are its position's).
// local
func xavA64CspDupShapeErr(v []any, s int64, e int64, h any) *string {
	d := reverse(xavA64CspOpsOf(v, s, e, nil))
	m := func() any { if pairp(h) { return reverse(xavA64CspOpsOf(v, nth(0, h), nth(1, h), nil)) }; return nil }()
	if (pairp(h) &&
		alTruthy(xavA64CspPrefixP(d, m)) &&
		(pairp(d) || (!(alTruthy(xavA64CspHasBrP(v, s, e)))))) {
		return nil
	} else {
		return alCat("@", alStr(s), ": duplicate range is no copy of its instruction's hot range")
	}
}

// True when list `a` is a prefix of list `b` (`equal` elements).
// local
func xavA64CspPrefixP(a []any, b []any) bool {
	if (a == nil) {
		return true
	} else if (b == nil) {
		return nil
	} else if alEqual(alHead(a), alHead(b)) {
		return xavA64CspPrefixP(alTail(a), alTail(b))
	} else {
		return nil
	}
}

// True when v[s, e) holds a branch.
// local
func xavA64CspHasBrP(v []any, s int64, e int64) bool {
	if (s >= e) {
		return nil
	} else if alTruthy(xavA64CspBrP(alAt(v, s))) {
		return true
	} else {
		return xavA64CspHasBrP(v, alWrap((s + 1)), e)
	}
}

// Opcodes of v[s, e) but labels, branches and register moves, in order (reversed on `acc`).
// local
func xavA64CspOpsOf(v []any, s int64, e int64, acc []any) []any {
	if (s >= e) {
		return acc
	} else if (alTruthy(member(
			alHead(alAt(v, s)),
			[]any{alSym("lbl"), alSym("mov-rr"), alSym("fmov-dd"), alSym("v-mov")},
		)) ||
		alTruthy(xavA64CspBrP(alAt(v, s)))) {
		return xavA64CspOpsOf(v, alWrap((s + 1)), e, acc)
	} else {
		return xavA64CspOpsOf(v, alWrap((s + 1)), e, alCons(alHead(alAt(v, s)), acc))
	}
}

// Diagnostic for a call in the duplicate range v[s, e), or nil (a copy of a call would break the call bijection).
// local
func xavA64CspDupCallErr(v []any, s int64, e int64) *string {
	if (s >= e) {
		return nil
	} else if alTruthy(member(alHead(alAt(v, s)), []any{alSym("bl"), alSym("blr")})) {
		return alCat("@", alStr(s), ": call in a duplicate range")
	} else {
		return xavA64CspDupCallErr(v, alWrap((s + 1)), e)
	}
}

// Index after the stage-slot scrub that follows `bl rt_b_error` at `k - 1`: `movz x16, #7`, X stores of x16 to frame
// words (single, pair, or the far-offset `sub x17, x29, #k` address and its store).
// local
func xavA64CspScrubEnd(v []any, k int64, n int64) int64 {
	if (k >= n) {
		return k
	} else {
		ins := alAt(v, k)
		if alEqual(ins, []any{alSym("movz"), 16, 7, 0}) {
			return xavA64CspScrubEnd(v, alWrap((k + 1)), n)
		} else if (alTruthy(member(alHead(ins), []any{alSym("stur-x"), alSym("str-x")})) &&
			alEqual(xavI1(ins), 16) &&
			alEqual(xavI2(ins), 29)) {
			return xavA64CspScrubEnd(v, alWrap((k + 1)), n)
		} else if (alEq(alHead(ins), alSym("stp-off")) &&
			alEqual(xavI1(ins), 16) &&
			alEqual(xavI2(ins), 16) &&
			alEqual(xavI3(ins), 29)) {
			return xavA64CspScrubEnd(v, alWrap((k + 1)), n)
		} else if (alTruthy(member(alHead(ins), []any{alSym("sub-i"), alSym("sub-i12")})) &&
			alEqual(xavI1(ins), 17) &&
			alEqual(xavI2(ins), 29) &&
			(alWrap((k + 1)) < n) &&
			alTruthy(func() any {
				nx := alAt(v, alWrap((k + 1)))
				return alAnd(
					member(alHead(nx), []any{alSym("stur-x"), alSym("str-x")}),
					func() any {
						return (alEqual(xavI1(nx), 16) && alEqual(xavI2(nx), 17))
					},
				)
			}())) {
			return xavA64CspScrubEnd(v, alWrap((k + 2)), n)
		} else {
			return k
		}
	}
}

// True when the instructions after a `bl rt_b_error` at `k - 1` are the stage scrub and the exact forwarding epilogue
// of xa-be-a64-emit-mv-fwd-epilogue: `ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker forward
// `ldr x16, [x29]` / `str x16, [x28, #224]`, `L:` and straight-line code to `ret` (no call, trap, branch or label).
// local
func xavA64CspFwdP(v []any, k int64, n int64) bool {
	j := xavA64CspScrubEnd(v, k, n)
	return ((alWrap((j + 5)) < n) &&
		alEqual(alAt(v, j), []any{alSym("ldr-x"), 16, 28, 224}) &&
		alEqual(alAt(v, alWrap((j + 1))), []any{alSym("cmp-r"), 16, 29}) &&
		alEq(alHead(alAt(v, alWrap((j + 2)))), alSym("bcond")) &&
		alEqual(xavI1(alAt(v, alWrap((j + 2)))), "ne") &&
		alEqual(alAt(v, alWrap((j + 3))), []any{alSym("ldr-x"), 16, 29, 0}) &&
		alEqual(alAt(v, alWrap((j + 4))), []any{alSym("str-x"), 16, 28, 224}) &&
		alEqual(alAt(v, alWrap((j + 5))), []any{alSym("lbl"), xavI2(alAt(v, alWrap((j + 2))))}) &&
		alTruthy(xavA64CspRetAheadP(v, alWrap((j + 6)), n)))
}

// True when v[i, ...) reaches `ret` through straight-line code with no call, trap, branch or label.
// local
func xavA64CspRetAheadP(v []any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alEq(alHead(alAt(v, i)), alSym("ret")) {
		return true
	} else if alTruthy(xavA64CspCutP(alAt(v, i))) {
		return nil
	} else {
		return xavA64CspRetAheadP(v, alWrap((i + 1)), n)
	}
}

// Expected `(origin-text . sp)` of the call at `k`, re-derived from its machine shape.
func xavA64CspOrigin(v []any, k int64, n int64) any {
	ins := alAt(v, k)
	tgt := xavI1(ins)
	if alEq(alHead(ins), alSym("blr")) {
		return alCons("(icall)", 1)
	} else if (alTruthy(xavA64CspNoreturnP(tgt)) &&
		(alWrap((k + 1)) < n) &&
		alEq(alHead(alAt(v, alWrap((k + 1)))), alSym("brk"))) {
		return alCons("(rt trap)", 0)
	} else if (alEqual(tgt, "rt_b_error") && alTruthy(xavA64CspFwdP(v, alWrap((k + 1)), n))) {
		return alCons("(rt trap-user)", 0)
	} else if alEqual(tgt, "rt_alloc") {
		return alCons("(rt alloc)", 1)
	} else if stringp(tgt) {
		return alCons(alCat("(call \"", tgt, "\")"), 1)
	} else {
		return alCons("(icall)", 1)
	}
}

// Canonical text of a parsed origin form.
// local
func xavA64CspOriginText(o any) string {
	h := xavA64CspHead(o)
	if (alEqual(h, "call") && (xavListLen(o) == 2) && stringp(nth(1, o))) {
		return alCat("(call \"", nth(1, o), "\")")
	} else if (alEqual(h, "rt") && (xavListLen(o) == 2)) {
		return alCat("(rt ", xavA64CspAtom(nth(1, o)), ")")
	} else if (alEqual(h, "icall") && (xavListLen(o) == 1)) {
		return "(icall)"
	} else {
		return alCat("?", alStr(o))
	}
}

// Map `idx -> record` of call records, or a diagnostic for a duplicate index.
// local
func xavA64CspCallsMap(recs any, m map[any]any) any {
	if (recs == nil) {
		return m
	} else if alHas(m, nth(0, alHead(recs))) {
		return alCat("duplicate call record at ", alStr(nth(0, alHead(recs))))
	} else {
		return xavA64CspCallsMap(alTail(recs), alPut(m, nth(0, alHead(recs)), alHead(recs)))
	}
}

// Diagnostic for the machine call `m` at `j` claimed as path `path` of AIR call `pi`, or nil: `call` / `call.u` is a
// `bl` to the callee's entry label, `call.rt` a `bl` to its runtime routine, `call.clo` `bl rt_call_clo` on its slow
// path and a `blr` or `bl rt_call_clo` on its hot path, `call.ext*` any `bl` / `blr`.
// local
func xavA64CspAirTgtErr(prep []any, pi []any, m []any, path string, j int64) *string {
	op := nth(1, pi)
	c := xavA64CspCallee(nth(2, pi))
	lbl := alMapGetOr(alAt(prep, 5), c, nil)
	ok := func() any {
		if alTruthy(member(op, []any{"call", "call.u"})) {
			return (alEq(alHead(m), alSym("bl")) &&
				stringp(xavI1(m)) &&
				((lbl == nil) || alEqual(xavI1(m), lbl)) &&
				(!(alTruthy(xavStrStartsWithP(xavI1(m), "rt_")))))
		} else if alEqual(op, "call.rt") {
			return (alEq(alHead(m), alSym("bl")) && alEqual(xavI1(m), c))
		} else if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
			if alEqual(path, "slow") {
				return (alEq(alHead(m), alSym("bl")) && alEqual(xavI1(m), "rt_call_clo"))
			} else {
				return (alEq(alHead(m), alSym("blr")) ||
					(alEq(alHead(m), alSym("bl")) && alEqual(xavI1(m), "rt_call_clo")))
			}
		} else if alTruthy(member(op, []any{"call.ext", "call.ext.raw"})) {
			return true
		} else {
			return nil
		}
	}()
	if alTruthy(ok) {
		return nil
	} else {
		return alCat("@", alStr(j), ": ", alStr(alHead(m)), " ", alStr(xavI1(m)), " is not the ", path, " call of AIR ", op, " ", c)
	}
}

// Diagnostic for an `(air BLK IDX PATH)` record `rec` of the call at `j` (owner vector `ov`), or nil.
// local
func xavA64CspAirRecErr(prep []any, af any, v []any, j int64, rec []any, ov []any) *string {
	o := nth(1, rec)
	okShape := alAnd(
		(xavListLen(o) == 4),
		func() any {
			return alAnd(
				fixnump(nth(1, o)),
				func() any {
					return alAnd(fixnump(nth(2, o)), func() any { return (!(alEqual(xavA64CspPath(nth(3, o)), ""))) })
				},
			)
		},
	)
	path := func() any { if alTruthy(okShape) { return xavA64CspPath(nth(3, o)) }; return "" }()
	pi := func() any { if (alTruthy(okShape) && vecp(af)) { return xavA64CspAirIns(af, nth(1, o), nth(2, o)) }; return nil }()
	ow := alAt(ov, j)
	if (!vecp(af)) {
		return alCat("@", alStr(j), ": (air ...) call origin in a dump without AIR-L")
	} else if (!alTruthy(okShape)) {
		return alCat("@", alStr(j), ": malformed (air BLK IDX PATH) origin")
	} else if (pi == nil) {
		return alCat("@", alStr(j), ": call origin names no AIR instruction")
	} else if (!(alTruthy(xavA64CspCallOpP(nth(1, pi))))) {
		return alCat("@", alStr(j), ": call origin names AIR ", nth(1, pi), ", which is no call")
	} else if ((!(alEq(ow, alSym("any")))) &&
		(!(vecp(ow) &&
			(alAt(ow, 0) == nth(1, o)) &&
			(alAt(ow, 1) == nth(2, o)) &&
			alEqual(alAt(ow, 2), path)))) {
		return alCat("@", alStr(j), ": call lies outside the ", path, " range of its AIR call")
	} else if (!(xavA64CspAirTgtErr(prep, pi, alAt(v, j), path, j) == nil)) {
		return xavA64CspAirTgtErr(prep, pi, alAt(v, j), path, j)
	} else if (!(nth(2, rec) == xavA64CspAirSp(prep, pi))) {
		return alCat("@", alStr(j), ": recorded safepoint bit ", alStr(nth(2, rec)), " differs from the recomputed ", alStr(xavA64CspAirSp(prep, pi)))
	} else {
		return nil
	}
}

// True when `v[j+1, min(j+8, n))` holds `(bl "rt_tail_guard_chk")` (the slow path of a guarded `tailcall.clo`).
// local
func xavA64CspTailGuardChkP(v []any, j int64, n int64, k int64) bool {
	if ((j >= n) || (k <= 0)) {
		return nil
	} else if (alEq(alHead(alAt(v, j)), alSym("bl")) && alEqual(xavI1(alAt(v, j)), "rt_tail_guard_chk")) {
		return true
	} else {
		return xavA64CspTailGuardChkP(v, alWrap((j + 1)), n, alWrap((k - 1)))
	}
}

// Diagnostic for a backend-origin record `rec` of the call at `j`, or nil: its origin and safepoint bit are the ones
// its machine shape re-derives; with AIR-L, `(rt trap-user)` belongs to the hot range of a `trap user` terminator and
// the machine call of an AIR call may not carry a backend origin.
// local
func xavA64CspRtRecErr(prep []any, af any, v []any, j int64, n int64, rec []any, ov []any) *string {
	exp := xavA64CspOrigin(v, j, n)
	txt := xavA64CspOriginText(nth(1, rec))
	ow := func() any { if vecp(af) { return alAt(ov, j) }; return nil }()
	pi := func() any { if vecp(ow) { return xavA64CspAirIns(af, alAt(ow, 0), alAt(ow, 1)) }; return nil }()
	op := func() any { if pairp(pi) { return nth(1, pi) }; return "" }()
	if (!(alEqual(txt, alHead(exp)))) {
		return alCat("@", alStr(j), ": call origin ", txt, " does not match its machine shape ", alHead(exp))
	} else if (!(nth(2, rec) == alTail(exp))) {
		return alCat("@", alStr(j), ": recorded safepoint bit ", alStr(nth(2, rec)), " differs from the recomputed ", alStr(alTail(exp)))
	} else if (!vecp(af)) {
		return nil
	} else if (alEqual(txt, "(rt trap-user)") &&
		vecp(ow) &&
		(!(alEqual(op, "trap") &&
			alEqual(xavA64CspCallee(nth(2, pi)), "user") &&
			(!(alTruthy(alAt(ow, 3))))))) {
		return alCat("@", alStr(j), ": (rt trap-user) call outside the hot range of a trap user terminator")
	} else if (pairp(pi) &&
		alTruthy(xavA64CspCallOpP(op)) &&
		(xavA64CspAirTgtErr(prep, pi, alAt(v, j), alAt(ow, 2), j) == nil) &&
		(!(alEqual(txt, "(call \"rt_call_clo\")") &&
			alTruthy(xavA64CspTailGuardChkP(v, alWrap((j + 1)), n, 8))))) {
		return alCat("@", alStr(j), ": the machine call of AIR ", op, " carries the backend origin ", txt)
	} else if (alTruthy(xavStrStartsWithP(txt, "(call ")) &&
		(!(alTruthy(xavStrStartsWithP(txt, "(call \"rt_")))) &&
		vecp(ow)) {
		return alCat("@", alStr(j), ": direct call ", txt, " has no AIR origin")
	} else {
		return nil
	}
}

// A-CSP-1 over v[i, n): every `bl`/`blr` has its record (AIR or backend origin checked) and no record names any other
// instruction; returns `(values err bound)` with `bound` mapping an AIR position key to its `(j . path)` calls.
// local
func xavA64CspCallsLoop(prep []any, af any, v []any, i int64, n int64, cm map[any]any, ov []any, k int64, bound map[any]any) (*string, map[any]any) {
	if (i >= n) {
		return func() any { if (k == alLen(cm)) { return nil }; return "call record names an instruction that is no bl or blr" }(), bound
	} else {
		op := alHead(alAt(v, i))
		if (!(alEq(op, alSym("bl")) || alEq(op, alSym("blr")))) {
			return xavA64CspCallsLoop(prep, af, v, alWrap((i + 1)), n, cm, ov, k, bound)
		} else {
			rec := alMapGetOr(cm, i, nil)
			airP := (pairp(rec) && alEqual(xavA64CspHead(nth(1, rec)), "air"))
			err := func() any {
				if (rec == nil) {
					return alCat("@", alStr(i), ": ", alStr(op), " has no call record (expected ", alHead(xavA64CspOrigin(v, i, n)), ")")
				} else if alTruthy(airP) {
					return xavA64CspAirRecErr(prep, af, v, i, rec, ov)
				} else {
					return xavA64CspRtRecErr(prep, af, v, i, n, rec, ov)
				}
			}()
			key := func() any { if alTruthy(airP) { return xavA64CspPk(nth(1, nth(1, rec)), nth(2, nth(1, rec))) }; return 0 }()
			path := func() any { if alTruthy(airP) { return xavA64CspPath(nth(3, nth(1, rec))) }; return "" }()
			prev := alMapGetOr(bound, key, nil)
			if (!(err == nil)) {
				return err, bound
			} else if (alTruthy(airP) && pairp(xavA64CspAlistV(path, prev))) {
				return alCat("@", alStr(i), ": second ", path, " call record of one AIR call"), bound
			} else {
				return xavA64CspCallsLoop(
					prep,
					af,
					v,
					alWrap((i + 1)),
					n,
					cm,
					ov,
					alWrap((k + 1)),
					func() any { if alTruthy(airP) { return alPut(bound, key, alCons(alCons(i, path), prev)) }; return bound }(),
				)
			}
		}
	}
}

// Entry of `(j . path)` list `xs` whose path is `p`, or nil.
// local
func xavA64CspAlistV(p string, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alTail(alHead(xs)), p) {
		return alHead(xs)
	} else {
		return xavA64CspAlistV(p, alTail(xs))
	}
}

// End of block `bi`'s terminator hot range (its last position `ni`), or `dflt`.
// local
func xavA64CspBlkEnd(hm map[any]any, bi int64, ni int64, dflt int64) int64 {
	h := alMapGetOr(hm, xavA64CspPk(bi, ni), nil)
	if pairp(h) {
		return nth(1, h)
	} else {
		return dflt
	}
}

// True when the hot range `(s e)` holds a sibling tail call (`b` / `b-far` to a function label).
// local
func xavA64CspTailInP(v []any, s int64, e int64) bool {
	if (s >= e) {
		return nil
	} else if (alTruthy(member(alHead(alAt(v, s)), []any{alSym("b"), alSym("b-far")})) &&
		stringp(xavI1(alAt(v, s))) &&
		(!(alTruthy(xavStrStartsWithP(xavI1(alAt(v, s)), ".L"))))) {
		return true
	} else {
		return xavA64CspTailInP(v, alWrap((s + 1)), e)
	}
}

// Bijection rest of A-CSP-1: every eligible AIR call with a non-empty hot range has its machine call on every path its
// lowering requires (a sibling tail call excused), from block `bi`.
// local
func xavA64CspMissingCalls(prep []any, af []any, v []any, hm map[any]any, cmCold map[any]any, bound map[any]any, bi int64) *string {
	if (bi >= alAt(af, 6)) {
		return nil
	} else {
		b := alAt(alAt(af, 10), bi)
		err := xavA64CspMissingBlk(prep, af, v, hm, cmCold, bound, bi, alAt(b, 6), 0)
		if (!(err == nil)) {
			return err
		} else {
			return xavA64CspMissingCalls(prep, af, v, hm, cmCold, bound, alWrap((bi + 1)))
		}
	}
}

// xav-a64-csp-missing-calls over the instructions iv[i, ...) of block `bi`.
// local
func xavA64CspMissingBlk(prep []any, af []any, v []any, hm map[any]any, cmCold map[any]any, bound map[any]any, bi int64, iv []any, i int64) *string {
	if (i >= alLen(iv)) {
		return nil
	} else {
		pi := alAt(iv, i)
		key := xavA64CspPk(bi, i)
		hr := alMapGetOr(hm, key, nil)
		bs := alMapGetOr(bound, key, nil)
		hp := xavA64CspHotPath(pi, alAt(af, 3))
		miss := func() any {
			if (!(alTruthy(xavA64CspEligibleP(prep, af, bi, i)))) {
				return nil
			} else if ((hr == nil) || (nth(0, hr) >= nth(1, hr))) {
				return nil
			} else if ((xavA64CspAlistV(hp, bs) == nil) &&
				(!(alTruthy(xavA64CspTailInP(v, nth(0, hr), xavA64CspBlkEnd(hm, bi, alLen(iv), nth(1, hr))))))) {
				return hp
			} else if (alEqual(hp, "fast") && (xavA64CspAlistV("slow", bs) == nil)) {
				return "slow"
			} else {
				return nil
			}
		}()
		if (miss == nil) {
			return xavA64CspMissingBlk(prep, af, v, hm, cmCold, bound, bi, iv, alWrap((i + 1)))
		} else {
			return alCat("AIR ", nth(1, pi), " at (", alStr(bi), " ", alStr(i), ") has no ", miss, " call record")
		}
	}
}

// True when `x` is a proven tag-000 word (`tag0`, `(f0 . ns)`, fixnum constant with low 3 bits clear, `csel` of two
// tag-000 words, or a value token whose names all map to `tag0` in `gcs`).
// local
func xavA64CspTag0P(x any, gcs map[any]any) bool {
	if alEq(x, alSym("tag0")) {
		return true
	} else if (!pairp(x)) {
		return nil
	} else if alEq(alHead(x), alSym("f0")) {
		return true
	} else if alEq(alHead(x), alSym("k")) {
		return ((alTail(x) & 7) == 0)
	} else if alEq(alHead(x), alSym("csel")) {
		return (alTruthy(xavA64CspTag0P(nth(1, x), gcs)) && alTruthy(xavA64CspTag0P(nth(2, x), gcs)))
	} else if alTruthy(member(alHead(x), []any{alSym("v"), alSym("w")})) {
		ns := xavA64CspTnames(x)
		return (pairp(ns) &&
			alTruthy(xavListFold(
				func(acc bool, nm any) bool {
					return (alTruthy(acc) || alEq(alMapGetOr(gcs, nm, nil), alSym("tag0")))
				},
				nil,
				ns,
			)) &&
			alTruthy(xavListFold(
				func(acc bool, nm any) bool {
					return (alTruthy(acc) && (!(alTruthy(member(alMapGetOr(gcs, nm, nil), []any{true, alSym("b1")})))))
				},
				true,
				ns,
			)))
	} else {
		return nil
	}
}

// Step pure tag-000-preserving bitwise/multiply-add ops (`orr-r`, `eor-r`, `and-r`, `madd`, `msub`, `neg-r`, `lslv`)
// into `tag0` when operands mathematically guarantee low 3 bits == 000 and none holds a pointer-bearing token, else nil.
// local
func xavA64CspStepTag0(st []any, ins []any, d any, vt any, gcs map[any]any) any {
	op := alHead(ins)
	a := xavA64CspGtok(st, xavI2(ins), nil)
	b := func() any { if alEq(op, alSym("neg-r")) { return alCons(alSym("k"), 0) }; return xavA64CspGtok(st, xavI3(ins), nil) }()
	if (alTruthy(xavA64CspFrameTokP(a)) ||
		alTruthy(xavA64CspFrameTokP(b)) ||
		alTruthy(xavA64CspTcTokP(a)) ||
		alTruthy(xavA64CspTcTokP(b)) ||
		alTruthy(xavA64CspPtrSrcP(a, vt, gcs)) ||
		alTruthy(xavA64CspPtrSrcP(b, vt, gcs))) {
		return nil
	} else if alTruthy(member(op, []any{alSym("orr-r"), alSym("eor-r")})) {
		if (alTruthy(xavA64CspTag0P(a, gcs)) && alTruthy(xavA64CspTag0P(b, gcs))) {
			return xavA64CspGset(st, d, alSym("tag0"))
		} else {
			return nil
		}
	} else if alEq(op, alSym("and-r")) {
		if (alTruthy(xavA64CspTag0P(a, gcs)) || alTruthy(xavA64CspTag0P(b, gcs))) {
			return xavA64CspGset(st, d, alSym("tag0"))
		} else {
			return nil
		}
	} else if alTruthy(member(op, []any{alSym("neg-r"), alSym("lslv")})) {
		if alTruthy(xavA64CspTag0P(a, gcs)) {
			return xavA64CspGset(st, d, alSym("tag0"))
		} else {
			return nil
		}
	} else if alTruthy(member(op, []any{alSym("madd"), alSym("msub")})) {
		c := xavA64CspGtok(st, xavI4(ins), nil)
		if ((!alTruthy(xavA64CspFrameTokP(c))) &&
			(!alTruthy(xavA64CspTcTokP(c))) &&
			(!(alTruthy(xavA64CspPtrSrcP(c, vt, gcs)))) &&
			alTruthy(xavA64CspTag0P(c, gcs)) &&
			(alTruthy(xavA64CspTag0P(a, gcs)) || alTruthy(xavA64CspTag0P(b, gcs)))) {
			return xavA64CspGset(st, d, alSym("tag0"))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Propagate edge-renamed SSA names from `dst` back to `src` when predecessor block `p` ends with `(mov-rr dst src)`
// (right before fallthrough or branch): both registers hold the exact same machine word on exit from `p`.
// local
func xavA64CspEdgeMovSync(st []any, v []any, cfg []any, p int64) []any {
	ps := alAt(alAt(cfg, 0), p)
	pe := alAt(alAt(cfg, 1), p)
	k := func() any { if ((pe > ps) && alTruthy(xavA64CspBrP(alAt(v, alWrap((pe - 1)))))) { return alWrap((pe - 2)) }; return alWrap((pe - 1)) }()
	ins := func() any { if (k >= ps) { return alAt(v, k) }; return nil }()
	if (pairp(ins) &&
		alEq(alHead(ins), alSym("mov-rr")) &&
		alTruthy(fixnump(xavI1(ins))) &&
		alTruthy(fixnump(xavI2(ins)))) {
		dst := xavI1(ins)
		src := xavI2(ins)
		if ((dst >= 0) && (dst < 31) && (src >= 0) && (src < 31) && (!(dst == src))) {
			dt := alAt(st, dst)
			srct := alAt(st, src)
			if (pairp(xavA64CspTnames(dt)) &&
				(!(alTruthy(xavA64CspFrameTokP(srct)) || alEq(srct, alSym("clob")) || alEq(srct, alSym("stale"))))) {
				return alNarrow[[]any](alPut(st, src, xavListFold(
					func(t1 any, nm any) any {
						return xavA64CspTokAdd(t1, nm)
					},
					srct,
					xavA64CspTnames(dt),
				)))
			} else {
				return st
			}
		} else {
			return st
		}
	} else {
		return st
	}
}

// Refine GPR `r` in `st` to a proven tag-000 word: named tokens upgrade losslessly to `(f0 . ns)` across every GPR
// and stack slot holding the exact same token, unnamed non-frame non-clob/stale tokens become `tag0`.
// local
func xavA64CspRefineTag0(st []any, r int64, gcs map[any]any) []any {
	if ((r < 0) || (r >= 31)) {
		return st
	} else {
		cur := alAt(st, r)
		if (alTruthy(xavA64CspFrameTokP(cur)) || alEq(cur, alSym("clob")) || alEq(cur, alSym("stale"))) {
			return st
		} else if pairp(xavA64CspTnames(cur)) {
			nw := alCons(alSym("f0"), alTail(cur))
			s1 := xavA64CspStMapRegs(
				st,
				0,
				func(x any) any {
					if alEqual(x, cur) {
						return nw
					} else {
						return x
					}
				},
			)
			sm := alAt(s1, 64)
			sm1 := alMapFold(func(m map[any]any, k int64, v any) map[any]any {
				if alEqual(v, cur) {
					return alNarrow[map[any]any](alPut(m, k, nw))
				} else {
					return m
				}
			}, sm, sm)
			return alNarrow[[]any](alPut(s1, 64, sm1))
		} else if alTruthy(xavA64CspTag0P(cur, gcs)) {
			return st
		} else {
			return alNarrow[[]any](alPut(st, r, alSym("tag0")))
		}
	}
}

// True when none of the SSA names in `cur` are live-in to AIR block `bid` (checked via `ax` slot 10 `li` and slot 3 `eqv`).
// local
func xavA64CspTokDeadAtP(cur any, ax []any, bid int64) bool {
	li := alAt(ax, 10)
	eqv := alAt(ax, 3)
	ns := xavA64CspTnames(cur)
	if (ns == nil) {
		return true
	} else if ((li == nil) || (bid < 0) || (bid >= alLen(li))) {
		return nil
	} else {
		lv := alAt(li, bid)
		return (!(alTruthy(alMapFold(func(hit bool, nm string, _v any) bool {
			return (alTruthy(hit) || (!(member(xavA64CspRoot(eqv, nm, 16), ns) == nil)))
		}, nil, lv))))
	}
}

// Add in-block post-call availability watches for block `bid` instructions `iv[p, ni)` after call at `(j, idx)`:
// for every operand whose canonical root `rt` is in `want`, watch `rt` at `xav-a64-csp-use-point`.
// local
func xavA64CspBlkWatches(iv []any, p int64, ni int64, hm map[any]any, bid int64, idx int64, j int64, al map[any]any, want map[any]any, m map[any]any) map[any]any {
	if (p >= ni) {
		return m
	} else {
		hr := alMapGetOr(hm, xavA64CspPk(bid, p), nil)
		wp := func() any { if pairp(hr) { return xavA64CspUsePoint(hm, bid, p, idx, j, nth(0, hr)) }; return -1 }()
		m1 := func() any {
			if (pairp(hr) && (wp > j)) {
				return xavListFold(
					func(m2 map[any]any, nm any) map[any]any {
						rt := xavA64CspRoot(al, nm, 16)
						if alHas(want, rt) {
							return alNarrow[map[any]any](alPut(m2, wp, alCons([]any{alSym("avail"), rt}, alMapGetOr(m2, wp, nil))))
						} else {
							return m2
						}
					},
					m,
					xavA64CspUses(alAt(iv, p), nil),
				)
			} else {
				return m
			}
		}()
		return xavA64CspBlkWatches(iv, alWrap((p + 1)), ni, hm, bid, idx, j, al, want, m1)
	}
}

// Slot of a parameter location name: register `0..63` via xav-a64-csp-loc-slot, or GC frame slot `"g-OFF"` (`OFF >= 16`,
// 8-byte aligned) returning `-OFF`, else `-1`.
// local
func xavA64CspParamLocSlot(s string) int64 {
	r := xavA64CspLocSlot(s)
	if (r >= 0) {
		return r
	} else if ((alLen(s) >= 4) && alEqual(alSub(s, 0, 2), "g-")) {
		ds := alSub(s, 2, alLen(s))
		if alTruthy(xavA64CspDigitsP(ds, 0)) {
			off := alInt(ds)
			if ((off >= 16) && ((off & 7) == 0)) {
				return alWrap((0 - off))
			} else {
				return -1
			}
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// True when `ins` is a closure-env capture load `(ldur-x 16 base off)` from the entry closure pointer `(e . 9)` at a
// valid GC-traced closure-env slot offset (`off >= 36` and `(off - 36) % 8 == 0`).
// local
func xavA64CspCloEnvLoadP(st []any, ins []any) bool {
	return (alEq(alHead(ins), alSym("ldur-x")) &&
		alEqual(xavI1(ins), 16) &&
		alTruthy(fixnump(xavI2(ins))) &&
		alTruthy(fixnump(xavI3(ins))) &&
		(xavI3(ins) >= 36) &&
		((alWrap((xavI3(ins) - 36)) & 7) == 0) &&
		alEqual(xavA64CspGtok(st, xavI2(ins), nil), alCons(alSym("e"), 9)))
}

// True when runtime helper `sym` is in the exact allowlist of routines whose declared return type in `src/xa_air_rt*.aln`
// is `(val)` in `x0` (excludes raw `i64`/`f64`/`ptr`/`void` helpers such as `rt_b_i64_bit_raw`, `rt_b_f64_vec_sum_u`,
// `rt_b_f64_vec_dot_u`, `rt_b_error`, and `rt_alloc`).
// local
func xavA64CspRtValRetP(sym any) bool {
	return (stringp(sym) &&
		(!(member(
			sym,
			[]any{
				"rt_add2",
				"rt_alloc_clo",
				"rt_b_add",
				"rt_b_adler32_combine",
				"rt_b_adler32_update",
				"rt_b_append",
				"rt_b_append_file",
				"rt_b_apply",
				"rt_b_assoc",
				"rt_b_at",
				"rt_b_bits_to_f64",
				"rt_b_bytes_aes128_cbc_mac",
				"rt_b_bytes_aes128_ctr32be",
				"rt_b_bytes_aes128_ecb_block",
				"rt_b_bytes_aes128_ecb_decrypt_block",
				"rt_b_bytes_aes128_gcm_open",
				"rt_b_bytes_aes128_gcm_seal",
				"rt_b_bytes_aes256_ecb_block",
				"rt_b_bytes_aes256_ecb_decrypt_block",
				"rt_b_bytes_aes256_gcm_open",
				"rt_b_bytes_aes256_gcm_seal",
				"rt_b_bytes_ascii_downcase",
				"rt_b_bytes_ascii_upcase",
				"rt_b_bytes_byte",
				"rt_b_bytes_chacha20_poly1305_open",
				"rt_b_bytes_chacha20_poly1305_seal",
				"rt_b_bytes_concat",
				"rt_b_bytes_crc32c",
				"rt_b_bytes_f32_at",
				"rt_b_bytes_f64_at",
				"rt_b_bytes_f64be_at",
				"rt_b_bytes_find_byte",
				"rt_b_bytes_find_byte_in",
				"rt_b_bytes_find_html_special",
				"rt_b_bytes_find_json_special",
				"rt_b_bytes_find_non_ascii",
				"rt_b_bytes_from_tvec",
				"rt_b_bytes_i64_at",
				"rt_b_bytes_keccak_absorb",
				"rt_b_bytes_keccak_f1600",
				"rt_b_bytes_keccak_f1600_4x",
				"rt_b_bytes_keccak_sponge",
				"rt_b_bytes_keccak_xof4x",
				"rt_b_bytes_patch_u32",
				"rt_b_bytes_scan_atom",
				"rt_b_bytes_sha256_from_midstate",
				"rt_b_bytes_sha256_midstate",
				"rt_b_bytes_sha256_slice",
				"rt_b_bytes_sha384",
				"rt_b_bytes_sha512",
				"rt_b_bytes_skip_json_ws",
				"rt_b_bytes_skip_ws",
				"rt_b_bytes_to_f32_vec",
				"rt_b_bytes_to_f64_vec",
				"rt_b_bytes_to_i32_vec",
				"rt_b_bytes_to_i64_vec",
				"rt_b_bytes_u16_at",
				"rt_b_bytes_u16be_at",
				"rt_b_bytes_u32",
				"rt_b_bytes_u32_at",
				"rt_b_bytes_u32be_at",
				"rt_b_bytes_u56_at",
				"rt_b_bytes_u64",
				"rt_b_bytes_u64_at",
				"rt_b_bytes_write_file",
				"rt_b_bytes_xxh32",
				"rt_b_bytes_xxh64",
				"rt_b_bytes_xxh64_low",
				"rt_b_caar",
				"rt_b_cadr",
				"rt_b_car",
				"rt_b_cdar",
				"rt_b_cddr",
				"rt_b_cdr",
				"rt_b_char_code",
				"rt_b_char_code_at",
				"rt_b_cli_args",
				"rt_b_cons",
				"rt_b_crc32_ieee_str",
				"rt_b_crc32_ieee_u8_vec",
				"rt_b_crc32c_str",
				"rt_b_crc32c_u8_vec",
				"rt_b_elt",
				"rt_b_eq",
				"rt_b_equal",
				"rt_b_f32_beam_search",
				"rt_b_f32_beam_step",
				"rt_b_f32_vec_add",
				"rt_b_f32_vec_dot",
				"rt_b_f32_vec_dot_at",
				"rt_b_f32_vec_dot_batch",
				"rt_b_f32_vec_dot_rows",
				"rt_b_f32_vec_from_list",
				"rt_b_f32_vec_len",
				"rt_b_f32_vec_make",
				"rt_b_f32_vec_ref",
				"rt_b_f32_vec_rng_select",
				"rt_b_f32_vec_scale",
				"rt_b_f32_vec_set",
				"rt_b_f32_vec_sum",
				"rt_b_f32_vecp",
				"rt_b_f64",
				"rt_b_f64_i64",
				"rt_b_f64_add",
				"rt_b_f64_beam_merge",
				"rt_b_f64_beam_pop",
				"rt_b_f64_beam_reset",
				"rt_b_f64_beam_sort",
				"rt_b_f64_div",
				"rt_b_f64_eq",
				"rt_b_f64_gt",
				"rt_b_f64_lt",
				"rt_b_f64_mul",
				"rt_b_f64_sqrt",
				"rt_b_f64_floor",
				"rt_b_f64_ceil",
				"rt_b_f64_trunc",
				"rt_b_f64_sub",
				"rt_b_f64_to_bits",
				"rt_b_f64_to_int",
				"rt_b_f64_to_str",
				"rt_b_f64_vec_add",
				"rt_b_f64_vec_axpy",
				"rt_b_f64_vec_axpy_u",
				"rt_b_f64_vec_dot",
				"rt_b_f64_vec_dot_sel",
				"rt_b_f64_vec_filter_sel",
				"rt_b_f64_vec_from_list",
				"rt_b_f64_vec_len",
				"rt_b_f64_vec_make",
				"rt_b_f64_vec_mask_dot",
				"rt_b_f64_vec_mask_filter",
				"rt_b_f64_vec_mul",
				"rt_b_f64_vec_mul_add1",
				"rt_b_f64_vec_ref",
				"rt_b_f64_vec_scale",
				"rt_b_f64_vec_scale_u",
				"rt_b_f64_vec_scatter_add",
				"rt_b_f64_vec_scatter_add2",
				"rt_b_f64_vec_set",
				"rt_b_f64_vec_sum",
				"rt_b_f64_vecp",
				"rt_b_f64p",
				"rt_b_fd_close",
				"rt_b_fd_fallocate",
				"rt_b_fd_fallocate_keep_size",
				"rt_b_fd_fdatasync",
				"rt_b_fd_flock",
				"rt_b_fd_fsync_dir",
				"rt_b_fd_ftruncate",
				"rt_b_fd_mmap_len",
				"rt_b_fd_mmap_read_f32_vec",
				"rt_b_fd_mmap_read_f64_vec",
				"rt_b_fd_mmap_read_i32_vec",
				"rt_b_fd_mmap_read_i64",
				"rt_b_fd_mmap_read_i64_vec",
				"rt_b_fd_mmap_read_u8",
				"rt_b_fd_mmap_ro",
				"rt_b_fd_munmap",
				"rt_b_fd_open",
				"rt_b_fd_pread",
				"rt_b_fd_pread_u8",
				"rt_b_fd_pwrite",
				"rt_b_fd_pwrite_u8",
				"rt_b_fd_size",
				"rt_b_fd_write_append",
				"rt_b_force",
				"rt_b_format_program",
				"rt_b_format_sexp",
				"rt_b_funcall",
				"rt_b_functionp",
				"rt_b_future",
				"rt_b_futurep",
				"rt_b_fx_add",
				"rt_b_fx_div",
				"rt_b_fx_eq",
				"rt_b_fx_ge",
				"rt_b_fx_gt",
				"rt_b_fx_le",
				"rt_b_fx_lt",
				"rt_b_fx_mod",
				"rt_b_fx_mul",
				"rt_b_fx_sub",
				"rt_b_fx_sub_v",
				"rt_b_fxand",
				"rt_b_fxmulhi",
				"rt_b_fxor",
				"rt_b_fxshl",
				"rt_b_fxshr",
				"rt_b_fxxor",
				"rt_b_ge",
				"rt_b_gt",
				"rt_b_hmac_sha256",
				"rt_b_i32_vec_add",
				"rt_b_i32_vec_dot",
				"rt_b_i32_vec_filter_range",
				"rt_b_i32_vec_filter_sel",
				"rt_b_i32_vec_from_list",
				"rt_b_i32_vec_hist",
				"rt_b_i32_vec_len",
				"rt_b_i32_vec_make",
				"rt_b_i32_vec_mask_range",
				"rt_b_i32_vec_pack_cond",
				"rt_b_i32_vec_ref",
				"rt_b_i32_vec_set",
				"rt_b_i32_vec_sum",
				"rt_b_i32_vecp",
				"rt_b_i64_clz",
				"rt_b_i64_ctz",
				"rt_b_i64_popcnt",
				"rt_b_i64_vec_count_distinct_sel",
				"rt_b_i64_vec_ecc",
				"rt_b_i64_vec_from_list",
				"rt_b_i64_vec_hash_sum",
				"rt_b_i64_vec_len",
				"rt_b_i64_vec_make",
				"rt_b_i64_vec_ntt",
				"rt_b_i64_vec_pqmul",
				"rt_b_i64_vec_radix_part8",
				"rt_b_i64_vec_ref",
				"rt_b_i64_vec_set",
				"rt_b_i64_vec_sum",
				"rt_b_i64_vecp",
				"rt_b_int",
				"rt_b_le",
				"rt_b_len",
				"rt_b_length",
				"rt_b_list",
				"rt_b_list_to_vec",
				"rt_b_lt",
				"rt_b_make_map",
				"rt_b_make_pid",
				"rt_b_map_del",
				"rt_b_map_fold",
				"rt_b_map_from_pairs",
				"rt_b_map_get",
				"rt_b_map_get_id_sub",
				"rt_b_map_get_raw",
				"rt_b_map_get_str_sub",
				"rt_b_map_get_sym_raw",
				"rt_b_map_has",
				"rt_b_map_has_raw",
				"rt_b_map_has_sym_raw",
				"rt_b_map_keys",
				"rt_b_map_len",
				"rt_b_map_merge",
				"rt_b_map_new",
				"rt_b_map_put",
				"rt_b_mapp",
				"rt_b_member",
				"rt_b_mmap_file",
				"rt_b_monitor",
				"rt_b_mul",
				"rt_b_node_connect",
				"rt_b_node_listen",
				"rt_b_not",
				"rt_b_nth",
				"rt_b_null",
				"rt_b_num_eq",
				"rt_b_number_to_string",
				"rt_b_numberp",
				"rt_b_pairp",
				"rt_b_par_run",
				"rt_b_parse_lisp",
				"rt_b_pfold",
				"rt_b_pidp",
				"rt_b_pmap",
				"rt_b_pmap_vec",
				"rt_b_print",
				"rt_b_print_err",
				"rt_b_print_str",
				"rt_b_print_err_str",
				"rt_b_proc_read_line",
				"rt_b_proc_spawn",
				"rt_b_proc_wait",
				"rt_b_proc_write",
				"rt_b_put",
				"rt_b_read_file",
				"rt_b_read_line",
				"rt_b_recv",
				"rt_b_recv_deadline",
				"rt_b_recv_mbox_raw",
				"rt_b_recv_stash_put",
				"rt_b_recv_stash_take",
				"rt_b_recv_timeout",
				"rt_b_reverse",
				"rt_b_secret_slot_tls13_open",
				"rt_b_secret_slot_tls13_seal",
				"rt_b_self",
				"rt_b_send",
				"rt_b_sha256",
				"rt_b_shm_ring_attach",
				"rt_b_shm_ring_call",
				"rt_b_shm_ring_close",
				"rt_b_slice",
				"rt_b_slice_eq",
				"rt_b_slice_len",
				"rt_b_slice_ref",
				"rt_b_slice_to_string",
				"rt_b_slice_to_symbol",
				"rt_b_slicep",
				"rt_b_spawn",
				"rt_b_str",
				"rt_b_strbuf_clear",
				"rt_b_strbuf_len",
				"rt_b_strbuf_new",
				"rt_b_strbuf_push_backref",
				"rt_b_strbuf_push_byte",
				"rt_b_strbuf_push_f32",
				"rt_b_strbuf_push_f64",
				"rt_b_strbuf_push_i64",
				"rt_b_strbuf_push_slice",
				"rt_b_strbuf_push_str",
				"rt_b_strbuf_push_u16",
				"rt_b_strbuf_push_u32",
				"rt_b_strbuf_push_u56",
				"rt_b_strbuf_push_u64",
				"rt_b_strbuf_to_str",
				"rt_b_strbufp",
				"rt_b_string_append",
				"rt_b_string_downcase",
				"rt_b_string_eq_at",
				"rt_b_string_find",
				"rt_b_string_join",
				"rt_b_string_length",
				"rt_b_string_ref",
				"rt_b_string_to_number",
				"rt_b_string_to_symbol",
				"rt_b_stringp",
				"rt_b_sub",
				"rt_b_substring",
				"rt_b_sym",
				"rt_b_symbol_to_string",
				"rt_b_symbolp",
				"rt_b_sys_argv",
				"rt_b_sys_exec",
				"rt_b_sys_fd_read_bytes",
				"rt_b_sys_fd_read_exact_ptr",
				"rt_b_sys_fd_read_ptr",
				"rt_b_sys_fd_write_bytes",
				"rt_b_sys_fd_write_ptr",
				"rt_b_sys_getcwd",
				"rt_b_sys_lstat",
				"rt_b_sys_mkdir",
				"rt_b_sys_random_bytes",
				"rt_b_sys_readdir",
				"rt_b_sys_readlink",
				"rt_b_sys_rename",
				"rt_b_sys_stat",
				"rt_b_sys_time_ns",
				"rt_b_sys_unlink",
				"rt_b_sys_wall_seconds",
				"rt_b_u64",
				"rt_b_u64_to_i64",
				"rt_b_u64_not",
				"rt_b_u64_bswap",
				"rt_b_u64_add",
				"rt_b_u64_sub",
				"rt_b_u64_mul",
				"rt_b_u64_mulhi",
				"rt_b_u64_div",
				"rt_b_u64_rem",
				"rt_b_u64_add_carry",
				"rt_b_u64_sub_borrow",
				"rt_b_u64_and",
				"rt_b_u64_or",
				"rt_b_u64_xor",
				"rt_b_u64_shl",
				"rt_b_u64_shr",
				"rt_b_u64_sar",
				"rt_b_u64_rotl",
				"rt_b_u64_rotr",
				"rt_b_u64_eq",
				"rt_b_u64_lt",
				"rt_b_u64_le",
				"rt_b_u64_gt",
				"rt_b_u64_ge",
				"rt_w1d_u64_to_val",
				"rt_w1d_i64_to_val",
				"rt_b_u8_vec_adc_rows",
				"rt_b_u8_vec_copy_str",
				"rt_b_u8_vec_find",
				"rt_b_u8_vec_from_list",
				"rt_b_u8_vec_hamming_rows",
				"rt_b_u8_vec_len",
				"rt_b_u8_vec_make",
				"rt_b_u8_vec_ref",
				"rt_b_u8_vec_set",
				"rt_b_u8_vec_sum",
				"rt_b_u8_vec_u16_at",
				"rt_b_u8_vec_u32_at",
				"rt_b_u8_vec_u56_at",
				"rt_b_u8_vecp",
				"rt_b_unix_accept",
				"rt_b_unix_close",
				"rt_b_unix_connect",
				"rt_b_unix_listen",
				"rt_b_unix_read_line",
				"rt_b_unix_read_line_bounded",
				"rt_b_unix_write",
				"rt_b_unix_write_bounded",
				"rt_b_uring_batch_pread_u8",
				"rt_b_uring_batch_pwrite_sync",
				"rt_b_uring_close",
				"rt_b_uring_open",
				"rt_b_uring_probe",
				"rt_b_uring_ring_pread_u8",
				"rt_b_uring_ring_pwrite_sync",
				"rt_b_vec",
				"rt_b_vec_len",
				"rt_b_vec_make",
				"rt_b_vec_ref",
				"rt_b_vec_set",
				"rt_b_vecp",
				"rt_b_vecx_append",
				"rt_b_vecx_drop",
				"rt_b_vecx_push",
				"rt_b_vecx_sub",
				"rt_b_vecx_tail",
				"rt_b_vecx_take",
				"rt_b_write_elf_raw",
				"rt_b_write_file",
				"rt_b_write_stdout",
				"rt_b_xa_jit_call",
				"rt_b_xa_jit_sandbox",
				"rt_b_xa_jit_sandbox_isolated",
				"rt_b_xa_jit_sandbox_stats",
				"rt_b_xa_try",
				"rt_call_clo",
				"rt_div2",
				"rt_ext_bytes_cmp_str_range",
				"rt_ext_bytes_crc32c",
				"rt_ext_bytes_eq",
				"rt_ext_bytes_eq_str_at",
				"rt_ext_bytes_len",
				"rt_ext_bytes_u16_at",
				"rt_ext_bytes_u32_at",
				"rt_ext_bytes_u8_at",
				"rt_i64_to_val",
				"rt_mod2",
				"rt_mul2",
				"rt_mut_bytes_color_conv",
				"rt_mut_bytes_copy_from",
				"rt_mut_bytes_fill",
				"rt_mut_bytes_len",
				"rt_mut_bytes_png_unfilter",
				"rt_mut_bytes_set_i64",
				"rt_mut_bytes_set_u16",
				"rt_mut_bytes_set_u32",
				"rt_mut_bytes_set_u8",
				"rt_mut_bytes_swizzle4",
				"rt_mut_bytes_u16_at",
				"rt_mut_bytes_u32_at",
				"rt_mut_bytes_u8_at",
				"rt_mut_bytes_yuv420_to_rgba",
				"rt_neg",
				"rt_sub2",
			},
		) == nil)))
}

// True when `r` is caller-saved (`< 19`) and every SSA name in `ns` is also held in a root register (`x19..x22`) of `st`
// (so refining `r` to constant nil/t cannot lose any live root).
// local
func xavA64CspHeldElsewhereP(st []any, r int64, ns []any) bool {
	return ((r < 19) &&
		alTruthy(xavListFold(
			func(ok bool, nm any) bool {
				return (alTruthy(ok) && alTruthy(xavA64CspRegHasOtherP(st, 19, 23, -1, nm)))
			},
			true,
			ns,
		)))
}

// True when any GPR in `[i, e)` other than `skip` holds SSA name `nm`.
// local
func xavA64CspRegHasOtherP(st []any, i int64, e int64, skip int64, nm any) bool {
	if (i >= e) {
		return nil
	} else if ((!(i == skip)) && alTruthy(xavA64CspTokHasP(alAt(st, i), nm))) {
		return true
	} else {
		return xavA64CspRegHasOtherP(st, alWrap((i + 1)), e, skip, nm)
	}
}

// True when machine block `b` is a short edge-store/trampoline block (`<= 3` instructions ending in unconditional `b`).
// local
func xavA64CspEdgeBlkP(v []any, cfg []any, b int64) bool {
	bs := alAt(alAt(cfg, 0), b)
	be := alAt(alAt(cfg, 1), b)
	return ((be > bs) && (alWrap((be - bs)) <= 3) && alEq(alHead(alAt(v, alWrap((be - 1)))), alSym("b")))
}

// Refine GPR `r` in `st` to constant `(k . k)` along a proven equality edge when `r` is not a frame address or
// clobbered/stale, and either `r` is unnamed/non-GC-safe or (`edge-p` and `r < 19`) `k` is nil/t (`7`/`15`) and
// `r`'s SSA names are dead at `bid` or still held in a root register.
// local
func xavA64CspRefineConst(st []any, r int64, k int64, ax []any, bid int64, edgeP bool) []any {
	if ((r < 0) || (r >= 31)) {
		return st
	} else {
		cur := alAt(st, r)
		gcs := alAt(ax, 8)
		if (alTruthy(xavA64CspFrameTokP(cur)) || alEq(cur, alSym("clob")) || alEq(cur, alSym("stale"))) {
			return st
		} else if (!(alTruthy(xavA64CspGcSafeP(cur, gcs)))) {
			return alNarrow[[]any](alPut(st, r, alCons(alSym("k"), k)))
		} else if (alTruthy(edgeP) &&
			(r < 19) &&
			((k == 7) || (k == 15)) &&
			(alTruthy(xavA64CspTokDeadAtP(cur, ax, bid)) ||
				alTruthy(xavA64CspHeldElsewhereP(st, r, xavA64CspTnames(cur))))) {
			return alNarrow[[]any](alPut(st, r, alCons(alSym("k"), k)))
		} else {
			return st
		}
	}
}

// Refine a register (and both inputs of a preceding `orr-r`, skipping pure stores) on a proven zero-tag (`(r & 7) == 0`) edge.
// local
func xavA64CspRefineTag0Pair(st []any, v []any, ps int64, idx int64, r int64, gcs map[any]any) []any {
	s1 := xavA64CspRefineTag0(st, r, gcs)
	j0 := func() any {
		if ((idx > alWrap((ps + 1))) &&
			alTruthy(member(
				alHead(alAt(v, alWrap((idx - 1)))),
				[]any{alSym("stur-x"), alSym("str-x"), alSym("stp-off")},
			))) {
			return alWrap((idx - 2))
		} else {
			return alWrap((idx - 1))
		}
	}()
	if (j0 >= ps) {
		p2 := alAt(v, j0)
		if (alEq(alHead(p2), alSym("orr-r")) &&
			alEqual(xavI1(p2), r) &&
			alTruthy(fixnump(xavI2(p2))) &&
			alTruthy(fixnump(xavI3(p2)))) {
			return xavA64CspRefineTag0(xavA64CspRefineTag0(s1, xavI2(p2), gcs), xavI3(p2), gcs)
		} else {
			return s1
		}
	} else {
		return s1
	}
}

// Target AIR block id of `b` (or of its single unconditional `(b L)` target when `b` is a 1-instruction trampoline).
// local
func xavA64CspTrampBid(v []any, cfg []any, ax []any, b int64, bid int64) int64 {
	bs := alAt(alAt(cfg, 0), b)
	be := alAt(alAt(cfg, 1), b)
	su := alAt(alAt(cfg, 3), b)
	if ((alWrap((be - bs)) == 1) &&
		alEq(alHead(alAt(v, bs)), alSym("b")) &&
		pairp(su) &&
		(alTail(su) == nil)) {
		s2 := alAt(alAt(cfg, 0), alHead(su))
		tw := alAt(alAt(ax, 2), s2)
		if vecp(tw) {
			return alAt(tw, 0)
		} else {
			return bid
		}
	} else {
		return bid
	}
}

// Path-sensitive constant and tag-000 refinement on CFG edge `p -> b` from predecessor `p`'s terminating branch:
// `cbz`/`cbnz` proves `r == 0` on the zero edge (and `(src & 7) == 0` after `and-bm r src 0 2`); `cmp-i r K` +
// `bcond eq/ne` proves `r == K` on the equal edge; `tst-bm r 0 2` + `bcond eq/ne` proves `(r & 7) == 0` on the
// zero-tag edge (and both inputs of a preceding `orr-r`).
// local
func xavA64CspEdgeRefine(st []any, v []any, cfg []any, p int64, b int64, ax []any, bid int64) []any {
	ps := alAt(alAt(cfg, 0), p)
	pe := alAt(alAt(cfg, 1), p)
	bs := alAt(alAt(cfg, 0), b)
	li := func() any { if (pe > ps) { return alAt(v, alWrap((pe - 1))) }; return nil }()
	op := func() any { if pairp(li) { return alHead(li) }; return nil }()
	tgt := func() any { if pairp(li) { return xavA64CspBrTgt(li) }; return nil }()
	blbl := func() any { if alEq(alHead(alAt(v, bs)), alSym("lbl")) { return xavI1(alAt(v, bs)) }; return nil }()
	taken := ((!(tgt == nil)) && (!(blbl == nil)) && alEqual(tgt, blbl))
	fall := (b == alWrap((p + 1)))
	bid2 := xavA64CspTrampBid(v, cfg, ax, b, bid)
	gcs := alAt(ax, 8)
	if ((li == nil) || (alTruthy(taken) && alTruthy(fall))) {
		return st
	} else if (((alEq(op, alSym("cbz")) && alTruthy(taken)) || (alEq(op, alSym("cbnz")) && alTruthy(fall))) &&
		alTruthy(fixnump(xavI1(li)))) {
		r := xavI1(li)
		s1 := xavA64CspRefineConst(st, r, 0, ax, bid2, xavA64CspEdgeBlkP(v, cfg, b))
		if (alWrap((pe - 1)) > ps) {
			prev := alAt(v, alWrap((pe - 2)))
			if (alEq(alHead(prev), alSym("and-bm")) &&
				alEqual(xavI1(prev), r) &&
				alTruthy(fixnump(xavI2(prev))) &&
				alEqual(xavI3(prev), 0) &&
				alEqual(xavI4(prev), 2)) {
				return xavA64CspRefineTag0Pair(s1, v, ps, alWrap((pe - 2)), xavI2(prev), gcs)
			} else {
				return s1
			}
		} else {
			return s1
		}
	} else if (alEq(op, alSym("bcond")) && (alWrap((pe - 1)) > ps)) {
		prev := alAt(v, alWrap((pe - 2)))
		cc := xavI1(li)
		if (alEq(alHead(prev), alSym("cmp-i")) &&
			alTruthy(fixnump(xavI1(prev))) &&
			alTruthy(fixnump(xavI2(prev))) &&
			((alTruthy(taken) && alEqual(cc, "eq")) || (alTruthy(fall) && alEqual(cc, "ne")))) {
			r := xavI1(prev)
			k := xavI2(prev)
			s1 := xavA64CspRefineConst(st, r, k, ax, bid2, xavA64CspEdgeBlkP(v, cfg, b))
			if ((k == 0) && (alWrap((pe - 2)) > ps)) {
				p2 := alAt(v, alWrap((pe - 3)))
				if (alEq(alHead(p2), alSym("and-bm")) &&
					alEqual(xavI1(p2), r) &&
					alTruthy(fixnump(xavI2(p2))) &&
					alEqual(xavI3(p2), 0) &&
					alEqual(xavI4(p2), 2)) {
					return xavA64CspRefineTag0Pair(s1, v, ps, alWrap((pe - 3)), xavI2(p2), gcs)
				} else {
					return s1
				}
			} else {
				return s1
			}
		} else if (alEq(alHead(prev), alSym("tst-bm")) &&
			alTruthy(fixnump(xavI1(prev))) &&
			alEqual(xavI2(prev), 0) &&
			alEqual(xavI3(prev), 2) &&
			((alTruthy(taken) && alEqual(cc, "eq")) || (alTruthy(fall) && alEqual(cc, "ne")))) {
			return xavA64CspRefineTag0Pair(st, v, ps, alWrap((pe - 2)), xavI1(prev), gcs)
		} else {
			return st
		}
	} else {
		return st
	}
}

// True when AIR block `bid` is a pure trap block (terminator is `trap`).
// local
func xavA64CspTrapBlkP(af []any, bid int64) bool {
	b := alAt(alAt(af, 10), bid)
	term := alAt(b, 4)
	return (pairp(term) && alEqual(nth(1, term), "trap"))
}

// Find the single source variable of `(l.eq (l.and (l.val.bits X) (i 7)) (i 0))` defining `cond-nm` in block `b`, or nil.
// local
func xavA64CspFixGuardVar(b []any, condNm string, wantOp string) any {
	defs := xavListFold(
		func(m map[any]any, pi []any) map[any]any {
			if (pairp(nth(0, pi)) && pairp(alHead(nth(0, pi)))) {
				return alNarrow[map[any]any](alPut(m, alHead(alHead(nth(0, pi))), pi))
			} else {
				return m
			}
		},
		map[any]any{},
		alAt(b, 3),
	)
	p1 := alMapGetOr(defs, condNm, nil)
	if (pairp(p1) &&
		alEqual(nth(1, p1), wantOp) &&
		(xavListLen(nth(2, p1)) == 2) &&
		symbolp(nth(0, nth(2, p1))) &&
		alEqual(nth(1, nth(2, p1)), []any{alSym("i"), 0})) {
		p2 := alMapGetOr(defs, alStr(nth(0, nth(2, p1))), nil)
		if (pairp(p2) &&
			alEqual(nth(1, p2), "l.and") &&
			(xavListLen(nth(2, p2)) == 2) &&
			symbolp(nth(0, nth(2, p2))) &&
			alEqual(nth(1, nth(2, p2)), []any{alSym("i"), 7})) {
			p3 := alMapGetOr(defs, alStr(nth(0, nth(2, p2))), nil)
			if (pairp(p3) &&
				alEqual(nth(1, p3), "l.val.bits") &&
				(xavListLen(nth(2, p3)) == 1) &&
				symbolp(nth(0, nth(2, p3)))) {
				return alStr(nth(0, nth(2, p3)))
			} else {
				return alStr(nth(0, nth(2, p2)))
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Walk the straight-line dominator guard chain from block `bid` (at most `fuel` steps) and mark every value proven
// `(X & 7) == 0` by a trap guard as `b1` (pointer-free fixnum) in `m`.
// local
func xavA64CspEntryFixNames(af []any, eqv map[any]any, bid int64, fuel int64, m map[any]any) map[any]any {
	if ((fuel <= 0) || (bid < 0) || (bid >= alAt(af, 6))) {
		return m
	} else {
		b := alAt(alAt(af, 10), bid)
		term := alAt(b, 4)
		es := alAt(alAt(af, 7), bid)
		if (pairp(term) &&
			alEqual(nth(1, term), "br") &&
			(xavListLen(es) == 2) &&
			pairp(nth(2, term)) &&
			symbolp(nth(0, nth(2, term)))) {
			t0 := alHead(nth(0, es))
			t1 := alHead(nth(1, es))
			cn := alStr(nth(0, nth(2, term)))
			if (alTruthy(xavA64CspTrapBlkP(af, t1)) && (!(alTruthy(xavA64CspTrapBlkP(af, t0))))) {
				v := xavA64CspFixGuardVar(b, cn, "l.eq")
				return xavA64CspEntryFixNames(
					af,
					eqv,
					t0,
					alWrap((fuel - 1)),
					func() any { if stringp(v) { return alPut(m, xavA64CspRoot(eqv, v, 16), alSym("tag0")) }; return m }(),
				)
			} else if (alTruthy(xavA64CspTrapBlkP(af, t0)) && (!(alTruthy(xavA64CspTrapBlkP(af, t1))))) {
				v := xavA64CspFixGuardVar(b, cn, "l.ne")
				return xavA64CspEntryFixNames(
					af,
					eqv,
					t1,
					alWrap((fuel - 1)),
					func() any { if stringp(v) { return alPut(m, xavA64CspRoot(eqv, v, 16), alSym("tag0")) }; return m }(),
				)
			} else {
				return m
			}
		} else {
			return m
		}
	}
}

// Token of `(csel rd rn rm cc)` from operand tokens `a` and `b` (depth-1 `csel` token only when at least one operand
// carries a value name, else `tjoin` so loop fixpoints cannot oscillate).
// local
func xavA64CspCselTok(a any, b any, gcs map[any]any) any {
	if (alTruthy(xavA64CspFrameTokP(a)) || alTruthy(xavA64CspFrameTokP(b))) {
		return alSym("fpu")
	} else if (alTruthy(xavA64CspTcTokP(a)) || alTruthy(xavA64CspTcTokP(b))) {
		return alSym("tcu")
	} else if (alEq(a, alSym("clob")) || alEq(b, alSym("clob"))) {
		return alSym("clob")
	} else if (alEq(a, alSym("stale")) || alEq(b, alSym("stale"))) {
		return alSym("stale")
	} else if alEqual(a, b) {
		return a
	} else if ((pairp(a) && alEq(alHead(a), alSym("csel"))) || (pairp(b) && alEq(alHead(b), alSym("csel")))) {
		return xavA64CspTjoin(a, b, gcs)
	} else if (pairp(xavA64CspTnames(a)) || pairp(xavA64CspTnames(b))) {
		return []any{alSym("csel"), a, b}
	} else {
		return xavA64CspTjoin(a, b, gcs)
	}
}

// Def-map entries for `dup` ranges (and shrink-wrapped loop-header copies of `[4, pp)`) that copy a single-result
// `l.load (type val)` instruction: the copied `ldur-x`/`ldr-x` defines a weak token of the AIR load's destination so
// joins with the hot path preserve GC-safety.
// local
func xavA64CspDupValDefs(af []any, v []any, ov []any, eqv map[any]any, dm map[any]any, j int64, n int64) map[any]any {
	dm1 := xavA64CspDupValDefsLoop(af, v, ov, eqv, dm, j, n)
	return xavA64CspSwValDefs(af, v, dm1, n)
}

// Loop of xav-a64-csp-dup-val-defs over `dup` ranges in v[j, n).
// local
func xavA64CspDupValDefsLoop(af []any, v []any, ov []any, eqv map[any]any, dm map[any]any, j int64, n int64) map[any]any {
	if (j >= n) {
		return dm
	} else {
		ow := alAt(ov, j)
		ins := alAt(v, j)
		pi := func() any {
			if (vecp(ow) &&
				alEqual(alAt(ow, 2), "dup") &&
				alTruthy(member(alHead(ins), []any{alSym("ldur-x"), alSym("ldr-x")}))) {
				return xavA64CspAirIns(af, alAt(ow, 0), alAt(ow, 1))
			} else {
				return nil
			}
		}()
		return xavA64CspDupValDefsLoop(
			af,
			v,
			ov,
			eqv,
			func() any {
				if (pairp(pi) &&
					alEqual(nth(1, pi), "l.load") &&
					pairp(nth(0, pi)) &&
					(alTail(nth(0, pi)) == nil) &&
					alEqual(alTail(alHead(nth(0, pi))), "val") &&
					alTruthy(fixnump(xavI1(ins))) &&
					(xavI1(ins) >= 0) &&
					(xavI1(ins) < 31) &&
					(!(alHas(dm, j)))) {
					rt := xavA64CspRoot(eqv, alHead(alHead(nth(0, pi))), 16)
					return alPut(dm, j, []any{alCons(alCons(alSym("w"), rt), alCons(xavI1(ins), nil))})
				} else {
					return dm
				}
			}(),
			alWrap((j + 1)),
			n,
		)
	}
}

// Index of the first `(stp-pre 29 30 31 -2)` in v[i, n), or -1.
// local
func xavA64CspFindPush(v []any, i int64, n int64) int64 {
	if (i >= n) {
		return -1
	} else if alEqual(alAt(v, i), []any{alSym("stp-pre"), 29, 30, 31, -2}) {
		return i
	} else {
		return xavA64CspFindPush(v, alWrap((i + 1)), n)
	}
}

// Index of the first unconditional `(b L)` in v[i, hi), or -1.
// local
func xavA64CspFindB(v []any, i int64, hi int64) int64 {
	if (i >= hi) {
		return -1
	} else if alEq(alHead(alAt(v, i)), alSym("b")) {
		return i
	} else {
		return xavA64CspFindB(v, alWrap((i + 1)), hi)
	}
}

// Index of `(lbl L)` in v[i, n), or -1.
// local
func xavA64CspFindLbl(v []any, i int64, n int64, lbl any) int64 {
	if (i >= n) {
		return -1
	} else if (alEq(alHead(alAt(v, i)), alSym("lbl")) && alEqual(xavI1(alAt(v, i)), lbl)) {
		return i
	} else {
		return xavA64CspFindLbl(v, alWrap((i + 1)), n, lbl)
	}
}

// Map `offset -> val-root-name` for every `val`-anchored `(ldur-x r base off)` in the shrink-wrap prefix v[i, pp).
// local
func xavA64CspSwPrefixLoads(af []any, v []any, dm map[any]any, i int64, pp int64, m map[any]any) map[any]any {
	if (i >= pp) {
		return m
	} else {
		ins := alAt(v, i)
		ws := alMapGetOr(dm, i, nil)
		vt := alAt(af, 3)
		return xavA64CspSwPrefixLoads(
			af,
			v,
			dm,
			alWrap((i + 1)),
			pp,
			func() any {
				if (alEq(alHead(ins), alSym("ldur-x")) &&
					alTruthy(fixnump(xavI3(ins))) &&
					pairp(ws) &&
					pairp(alHead(alHead(ws))) &&
					alEqual(alMapGetOr(vt, alTail(alHead(alHead(ws))), ""), "val")) {
					return alPut(m, xavI3(ins), alTail(alHead(alHead(ws))))
				} else {
					return m
				}
			}(),
		)
	}
}

// Bind unanchored `(ldur-x r base off)` instructions in a shrink-wrapped loop header v[i, ji) whose offset matches a
// `val`-anchored load in `[4, pp)` (the loop header is a shrink-wrap copy of `[4, pp)` jumping into `join_lbl`).
// local
func xavA64CspSwHdrLoads(v []any, om map[any]any, dm map[any]any, i int64, ji int64) map[any]any {
	if (i >= ji) {
		return dm
	} else {
		ins := alAt(v, i)
		rt := func() any {
			if (alEq(alHead(ins), alSym("ldur-x")) &&
				alTruthy(fixnump(xavI3(ins))) &&
				(!(alHas(dm, i))) &&
				alTruthy(fixnump(xavI1(ins))) &&
				(xavI1(ins) >= 0) &&
				(xavI1(ins) < 31)) {
				return alMapGetOr(om, xavI3(ins), nil)
			} else {
				return nil
			}
		}()
		return xavA64CspSwHdrLoads(
			v,
			om,
			func() any { if stringp(rt) { return alPut(dm, i, []any{alCons(alCons(alSym("w"), rt), alCons(xavI1(ins), nil))}) }; return dm }(),
			alWrap((i + 1)),
			ji,
		)
	}
}

// Add weak `val` defs symmetrically between the shrink-wrap prefix `[4, pp)` and loop-header copy `[bi+1, ji)`.
// local
func xavA64CspSwValDefs(af []any, v []any, dm map[any]any, n int64) map[any]any {
	pp := xavA64CspFindPush(v, 0, n)
	if (pp <= 4) {
		return dm
	} else {
		bi := xavA64CspFindB(
			v,
			pp,
			func() any { if (alWrap((pp + 100)) < n) { return alWrap((pp + 100)) }; return n }(),
		)
		ji := func() any { if (bi >= 0) { return xavA64CspFindLbl(v, alWrap((bi + 1)), n, xavI1(alAt(v, bi))) }; return -1 }()
		if ((bi >= 0) && (ji > alWrap((bi + 1))) && (alWrap((ji - bi)) < 256)) {
			om1 := xavA64CspSwPrefixLoads(af, v, dm, 4, pp, map[any]any{})
			om2 := xavA64CspSwPrefixLoads(af, v, dm, alWrap((bi + 1)), ji, map[any]any{})
			dm1 := func() any { if (alLen(om1) > 0) { return xavA64CspSwHdrLoads(v, om1, dm, alWrap((bi + 1)), ji) }; return dm }()
			if (alLen(om2) > 0) {
				return xavA64CspSwHdrLoads(v, om2, dm1, 4, pp)
			} else {
				return dm1
			}
		} else {
			return dm
		}
	}
}

// Collect all rename chains from block `x` to `bid` (both direct edges and paths through codeless/0-inst blocks):
// fast path when `x` has a direct edge to `bid` (instant `nil` when `bid` has no params; 1-hop codeless check else),
// else BFS up to 16 visits.
// local
func xavA64CspEdgePaths(ax []any, x int64, bid int64) any {
	af := alAt(ax, 0)
	es := alAt(alAt(af, 7), x)
	hit := xavA64CspAlist(bid, es)
	bps := alAt(alAt(alAt(af, 10), bid), 2)
	if (pairp(hit) && (bps == nil)) {
		return []any{nil}
	} else if pairp(hit) {
		d1 := []any{xavA64CspEdgesRen(ax, es, bid)}
		found := xavListFold(
			func(acc []any, e2 any) []any {
				u := alHead(e2)
				if ((u == bid) ||
					(!(alTruthy(xavA64CspCodelessP(ax, u, 0)) || (alLen(alAt(alAt(alAt(af, 10), u), 6)) == 0)))) {
					return acc
				} else {
					es2 := alAt(alAt(af, 7), u)
					if pairp(xavA64CspAlist(bid, es2)) {
						return alCons([]any{xavA64CspEdgesRen(ax, es, u), xavA64CspEdgesRen(ax, es2, bid)}, acc)
					} else {
						return acc
					}
				}
			},
			[]any{d1},
			es,
		)
		if (alTail(found) == nil) {
			return d1
		} else {
			return []any{xavA64CspMergeRenChains(found, nil)}
		}
	} else {
		found0 := xavA64CspEdgeBfsAll(
			ax,
			bid,
			[]any{x},
			nil,
			alPut(map[any]any{}, x, alCons(-1, nil)),
			0,
			nil,
			nil,
		)
		found := func() any {
			if (found0 == nil) {
				return xavA64CspEdgeBfsAll(
					ax,
					bid,
					[]any{x},
					nil,
					alPut(map[any]any{}, x, alCons(-1, nil)),
					0,
					nil,
					true,
				)
			} else {
				return found0
			}
		}()
		if (found == nil) {
			return alSym("none")
		} else if (alTail(found) == nil) {
			return alHead(found)
		} else {
			return []any{xavA64CspMergeRenChains(found, nil)}
		}
	}
}

// True when AIR block `u` is a pure branch-only block (only pure comparison/bit-test/const ops and `br`/`jump`
// terminator) that jump-threading can legally skip on an edge.
// local
func xavA64CspPureBrBlkP(af []any, u int64) bool {
	b := alAt(alAt(af, 10), u)
	term := alAt(b, 4)
	return (pairp(term) &&
		alTruthy(member(nth(1, term), []any{"br", "jump"})) &&
		alTruthy(xavListFold(
			func(ok bool, pi []any) bool {
				return (alTruthy(ok) &&
					alTruthy(member(
						nth(1, pi),
						[]any{
							"l.val.bits",
							"l.fix.word",
							"l.and",
							"l.or",
							"l.xor",
							"l.eq",
							"l.ne",
							"l.lt",
							"l.le",
							"l.gt",
							"l.ge",
							"l.ult",
							"l.ule",
							"l.ugt",
							"l.uge",
							"h.is",
							"h.const",
						},
					)))
			},
			true,
			alAt(b, 3),
		)))
}

// BFS collecting all paths from `cur` to `bid` through codeless (or when `br-ok`, pure branch-only) blocks onto `acc`.
// local
func xavA64CspEdgeBfsAll(ax []any, bid int64, cur []any, nxt []any, par map[any]any, k int64, acc []any, brOk bool) []any {
	if ((cur == nil) && (nxt == nil)) {
		return acc
	} else if (cur == nil) {
		return xavA64CspEdgeBfsAll(ax, bid, reverse(nxt), nil, par, k, acc, brOk)
	} else if (k > func() any { if alTruthy(brOk) { return 8 }; return 16 }()) {
		return acc
	} else {
		af := alAt(ax, 0)
		u := alHead(cur)
		es := alAt(alAt(af, 7), u)
		hit := xavA64CspAlist(bid, es)
		acc1 := func() any { if pairp(hit) { return alCons(xavA64CspEdgeChain(ax, par, u, []any{xavA64CspEdgesRen(ax, es, bid)}), acc) }; return acc }()
		r := xavListFold(
			func(a any, e2 any) any {
				v2 := alHead(e2)
				if ((v2 == bid) ||
					alHas(alHead(a), v2) ||
					(!(alTruthy(xavA64CspCodelessP(ax, v2, 0)) ||
						(alLen(alAt(alAt(alAt(af, 10), v2), 6)) == 0) ||
						(alTruthy(brOk) &&
							pairp(alAt(alAt(alAt(af, 10), v2), 2)) &&
							alTruthy(xavA64CspPureBrBlkP(af, v2)))))) {
					return a
				} else {
					return alCons(alPut(alHead(a), v2, alCons(u, alTail(e2))), alCons(v2, alTail(a)))
				}
			},
			alCons(par, nxt),
			es,
		)
		return xavA64CspEdgeBfsAll(ax, bid, alTail(cur), alTail(r), alHead(r), alWrap((k + 1)), acc1, brOk)
	}
}

// Merge multiple rename chains into one rename alist (keeping both slot-specific and spilled-param pairs, plus
// `(slot (sel . specs) . to)` carrying the exact edge-argument specs for each slot-bound parameter).
// local
func xavA64CspMergeRenChains(chains []any, acc []any) []any {
	if (chains == nil) {
		return xavA64CspAddSelPairs(acc)
	} else {
		lastAl := alHead(reverse(alHead(chains)))
		return xavA64CspMergeRenChains(alTail(chains), append(lastAl, acc))
	}
}

// Attach `(slot (sel . specs) . (w . tp))` to rename alist `al` for each `(slot . tp)` with slot-bound incoming edge
// arguments, where `specs` lists only the exact `(v . fa)` names and `(k . kw)` constants passed to `tp` across `al`.
// local
func xavA64CspAddSelPairs(al []any) []any {
	km := xavListFold(
		func(m map[any]any, pr any) map[any]any {
			if ((!alTruthy(fixnump(alHead(pr)))) &&
				pairp(alHead(pr)) &&
				alEq(alHead(alHead(pr)), alSym("k")) &&
				pairp(alTail(pr))) {
				tp := alTail(alTail(pr))
				return alNarrow[map[any]any](alPut(m, tp, alCons(alHead(pr), alMapGetOr(m, tp, nil))))
			} else {
				return m
			}
		},
		map[any]any{},
		al,
	)
	sm := xavListFold(
		func(m map[any]any, pr any) map[any]any {
			if (alTruthy(fixnump(alHead(pr))) &&
				pairp(alHead(alTail(pr))) &&
				alEq(alHead(alHead(alTail(pr))), alSym("v")) &&
				pairp(alTail(alTail(pr)))) {
				k := alCat(alStr(alHead(pr)), ":", alTail(alTail(alTail(pr))))
				cur := alMapGetOr(m, k, []any{alHead(pr), alTail(alTail(alTail(pr))), nil})
				return alNarrow[map[any]any](alPut(m, k, []any{nth(0, cur), nth(1, cur), alCons(alHead(alTail(pr)), nth(2, cur))}))
			} else {
				return m
			}
		},
		map[any]any{},
		al,
	)
	return alMapFold(func(acc []any, _k string, ent any) []any {
		specs := append(nth(2, ent), alMapGetOr(km, nth(1, ent), nil))
		if pairp(specs) {
			return alCons(alCons(nth(0, ent), alCons(alCons(alSym("sel"), specs), alCons(alSym("w"), nth(1, ent)))), acc)
		} else {
			return acc
		}
	}, al, sm)
}

// True when `x` is a `(csel op1 op2)` whose two operands each match an edge argument spec in `specs`
// (`(v . nm)` by token name or `(k . kw)` by exact constant).
// local
func xavA64CspSelMatchP(x any, specs []any, gcs map[any]any) bool {
	return (pairp(x) &&
		alEq(alHead(x), alSym("csel")) &&
		alTruthy(xavA64CspSelOpOkP(nth(1, x), specs, gcs)) &&
		alTruthy(xavA64CspSelOpOkP(nth(2, x), specs, gcs)))
}

// True when operand token `op` matches some `(v . nm)` or `(k . kw)` spec in `specs` (`tag0` matches only `tag0` specs).
// local
func xavA64CspSelOpOkP(op any, specs []any, gcs map[any]any) bool {
	if (specs == nil) {
		return nil
	} else if (alEq(alHead(alHead(specs)), alSym("v")) &&
		(alTruthy(xavA64CspTokHasP(op, alTail(alHead(specs)))) ||
			(alEq(op, alSym("tag0")) && alEq(alMapGetOr(gcs, alTail(alHead(specs)), nil), alSym("tag0"))))) {
		return true
	} else if (alEq(alHead(alHead(specs)), alSym("k")) && alEqual(op, alHead(specs))) {
		return true
	} else {
		return xavA64CspSelOpOkP(op, alTail(specs), gcs)
	}
}

// True when token `x` is a derived-pointer token (`dp` or `(dp . N)`).
// local
func xavA64CspDpTokP(x any) bool {
	return (alEq(x, alSym("dp")) || (pairp(x) && alEq(alHead(x), alSym("dp"))))
}

// True when token `x` can hold a GC-managed heap pointer (or a pointer derived from one).
// local
func xavA64CspPtrSrcP(x any, vt any, gcs map[any]any) bool {
	if (alEq(x, alSym("gcok")) || alEq(x, alSym("eroot")) || alTruthy(xavA64CspDpTokP(x))) {
		return true
	} else if (pairp(x) && alEq(alHead(x), alSym("e")) && (alTail(x) >= 19) && (alTail(x) <= 22)) {
		return true
	} else if (pairp(x) && alEq(alHead(x), alSym("csel"))) {
		return (alTruthy(xavA64CspPtrSrcP(nth(1, x), vt, gcs)) ||
			alTruthy(xavA64CspPtrSrcP(nth(2, x), vt, gcs)))
	} else if (pairp(xavA64CspTnames(x)) && (!(alEq(alHead(x), alSym("f0"))))) {
		if mapp(vt) {
			return xavListFold(
				func(acc bool, nm any) bool {
					g := alMapGetOr(gcs, nm, nil)
					return (alTruthy(acc) ||
						alEq(g, true) ||
						(alEqual(alMapGetOr(vt, nm, "val"), "val") &&
							(!(alTruthy(member(g, []any{alSym("b1"), alSym("tag0")}))))))
				},
				nil,
				xavA64CspTnames(x),
			)
		} else {
			return (!(alTruthy(xavA64CspFxkP(x, gcs))))
		}
	} else {
		return nil
	}
}

// True when joining `x` with an unknown/non-GC-safe token must preserve pointer staleness as `dp`.
// local
func xavA64CspDpJoinP(x any, gcs map[any]any) bool {
	if (alEq(x, alSym("gcok")) || alEq(x, alSym("eroot")) || alTruthy(xavA64CspDpTokP(x))) {
		return true
	} else if (pairp(x) && alEq(alHead(x), alSym("e")) && (alTail(x) >= 19) && (alTail(x) <= 22)) {
		return true
	} else if (pairp(x) && alEq(alHead(x), alSym("csel"))) {
		return (alTruthy(xavA64CspDpJoinP(nth(1, x), gcs)) || alTruthy(xavA64CspDpJoinP(nth(2, x), gcs)))
	} else if pairp(xavA64CspTnames(x)) {
		return ((!(alEq(alHead(x), alSym("f0")))) &&
			alTruthy(xavListFold(
				func(acc bool, nm any) bool {
					return (alTruthy(acc) || alEq(alMapGetOr(gcs, nm, nil), true))
				},
				nil,
				xavA64CspTnames(x),
			)))
	} else {
		return nil
	}
}

// True when any GPR in bitmask `m` (from `r`) holds a pointer-bearing token in `st`.
// local
func xavA64CspMaskPtrP(st []any, m int64, r int64, vt any, gcs map[any]any) bool {
	if ((r >= 31) || (m == 0)) {
		return nil
	} else if ((!((m & xavBit(r)) == 0)) && alTruthy(xavA64CspPtrSrcP(alAt(st, r), vt, gcs))) {
		return true
	} else {
		return xavA64CspMaskPtrP(st, m, alWrap((r + 1)), vt, gcs)
	}
}

// True when any FP/SIMD register in bitmask `m` (from `r`) holds a pointer-bearing or stale token in `st`.
// local
func xavA64CspFpMaskPtrP(st []any, m int64, r int64, vt any, gcs map[any]any) bool {
	if ((r >= 32) || (m == 0)) {
		return nil
	} else if ((!((m & xavBit(r)) == 0)) &&
		alTruthy(func() any {
			t1 := alAt(st, alWrap((32 + r)))
			return alOr(alEq(t1, alSym("stale")), func() any { return xavA64CspPtrSrcP(t1, vt, gcs) })
		}())) {
		return true
	} else {
		return xavA64CspFpMaskPtrP(st, m, alWrap((r + 1)), vt, gcs)
	}
}

// Token a Q store writes into each word: a vector constant keeps it, stale stays stale, pointer-bearing words become
// derived pointers `(dp . N)`, else fresh.
// local
func xavA64CspQtok(q any, fr any, vt any, gcs map[any]any) any {
	if (pairp(q) && alEq(alHead(q), alSym("k"))) {
		return q
	} else if alEq(q, alSym("stale")) {
		return alSym("stale")
	} else if alTruthy(xavA64CspPtrSrcP(q, vt, gcs)) {
		return alCons(alSym("dp"), alTail(fr))
	} else {
		return fr
	}
}

// Token kind (`stale`, `dp`, or nil) for a non-8B frame load of bytes [lo, hi) overlapping tracked 8B words in `fm`.
// local
func xavA64CspLoadOvTok(fm map[any]any, lo int64, hi int64, vt any, gcs map[any]any) any {
	return alMapFold(func(acc any, k int64, t1 any) any {
		if alEq(acc, alSym("stale")) {
			return alSym("stale")
		} else if ((k < hi) && (alWrap((k + 8)) > lo)) {
			if alEq(t1, alSym("stale")) {
				return alSym("stale")
			} else if alTruthy(xavA64CspPtrSrcP(t1, vt, gcs)) {
				return alSym("dp")
			} else {
				return acc
			}
		} else {
			return acc
		}
	}, nil, fm)
}

// State after load `ins` at `j` through a frame base of offset `o`: 8-byte X and D loads copy their word's token;
// non-8B frame loads overlapping a stale or pointer-bearing tracked frame word propagate `stale` or `(dp . j)`, else fresh.
// local
func xavA64CspStepLoad(st []any, ins []any, j int64, o int64, cx []any) []any {
	op := alHead(ins)
	ls := xavA64CspLoadSpan(ins)
	w := alWrap((o + alHead(alTail(ls))))
	wt := func(k int64) any {
		return alMapGetOr(alAt(st, 64), k, func() any { if (k >= 16) { return []any{alSym("f"), j, 0} }; return alAt(st, 65) }())
	}
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldur-x"), alSym("ldr-x"):
		return xavA64CspGset(st, xavI1(ins), wt(w))
	case alSym("ldur-d"), alSym("ldr-d"):
		return alNarrow[[]any](alPut(st, alWrap((32 + xavI1(ins))), wt(w)))
	case alSym("ldp-off"):
		return xavA64CspGset(xavA64CspGset(st, xavI1(ins), wt(w)), xavI2(ins), wt(alWrap((w + 8))))
	case alSym("ldp-d-off"):
		return alNarrow[[]any](alPut(alPut(st, alWrap((32 + xavI1(ins))), wt(w)), alWrap((32 + xavI2(ins))), wt(alWrap((w + 8)))))
	default:
		wm := xavA64GprWriteMask(ins)
		fm := xavA64FpDestMask(ins)
		ov := xavA64CspLoadOvTok(alAt(st, 64), w, alWrap((w + alTail(alTail(ls)))), alAt(cx, 2), alAt(cx, 6))
		if alEq(ov, alSym("stale")) {
			return xavA64CspFreshLoop(
				xavA64CspFreshLoop(st, wm, 0, 31, 0, alSym("stale")),
				fm,
				0,
				32,
				32,
				alSym("stale"),
			)
		} else {
			return xavA64CspWriteFresh(st, wm, fm, j, 0, alEq(ov, alSym("dp")))
		}
	}
}

// True when `ins` provably extracts only small non-pointer scalar bits (low <=8-bit mask/bitfield, `clz`, or `crc32c*`).
// local
func xavA64CspNonPtrOpP(ins []any) bool {
	op := alHead(ins)
	if alTruthy(member(
		op,
		[]any{alSym("clz"), alSym("crc32cb"), alSym("crc32ch"), alSym("crc32cw"), alSym("crc32cx")},
	)) {
		return true
	} else if alTruthy(member(op, []any{alSym("and-bm"), alSym("and-bm0")})) {
		return (alEqual(xavI3(ins), 0) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI4(ins) >= 0) &&
			(xavI4(ins) <= 7))
	} else if alTruthy(member(op, []any{alSym("ubfm"), alSym("sbfm")})) {
		return (alTruthy(fixnump(xavI3(ins))) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI3(ins) <= xavI4(ins)) &&
			(alWrap((xavI4(ins) - xavI3(ins))) <= 7))
	} else {
		return nil
	}
}

// Stale any explicit ALU-derived pointer `(dp . N)` in root registers `[r, e)` at a safepoint.
// local
func xavA64CspStaleDpRegs(st []any, r int64, e int64) []any {
	if (r >= e) {
		return st
	} else if (pairp(alAt(st, r)) && alEq(alHead(alAt(st, r)), alSym("dp"))) {
		return xavA64CspStaleDpRegs(alPut(st, r, alSym("stale")), alWrap((r + 1)), e)
	} else {
		return xavA64CspStaleDpRegs(st, alWrap((r + 1)), e)
	}
}

// True when token `x` can hold a GC-managed heap pointer that becomes stale if kept outside roots/GC slots across a
// safepoint (`gcok`, entry root `(e . 19..22)`, a derived pointer `dp`/`(dp . N)`, a `val` token, or a `csel` with any
// such operand).
// local
func xavA64CspStaleTokP(x any, vt map[any]any, raw map[any]any) bool {
	if (alEq(x, alSym("gcok")) || alEq(x, alSym("eroot")) || alTruthy(xavA64CspDpTokP(x))) {
		return true
	} else if (pairp(x) && alEq(alHead(x), alSym("e")) && (alTail(x) >= 19) && (alTail(x) <= 22)) {
		return true
	} else if (pairp(x) && alEq(alHead(x), alSym("csel"))) {
		return (alTruthy(xavA64CspStaleTokP(nth(1, x), vt, raw)) ||
			alTruthy(xavA64CspStaleTokP(nth(2, x), vt, raw)))
	} else {
		return xavA64CspValTokP(x, vt, raw)
	}
}

// Map of label ids defined inside `v[k, ce)` to their instruction index, so cold-tail exit reachability resolves
// internal forward and backward branches.
// local
func xavA64CspColdLbls(v []any, k int64, ce int64, m map[any]any) map[any]any {
	if (k >= ce) {
		return m
	} else if alEq(alHead(alAt(v, k)), alSym("lbl")) {
		return xavA64CspColdLbls(v, alWrap((k + 1)), ce, alPut(m, xavI1(alAt(v, k)), k))
	} else {
		return xavA64CspColdLbls(v, alWrap((k + 1)), ce, m)
	}
}

// Worklist reachability over cold tail `v[j+1, ce)` after a cold safepoint: attaches an `avail` watch for `res-live`
// at every reachable exiting branch (`b`/`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` outside `[j+1, ce)`), `ret`, `br`, and on
// fallthrough past `ce - 1`, following internal branches in `il` in either direction.
// local
func xavA64CspColdExits(v []any, ce int64, il map[any]any, wl []any, vis map[any]any, resLive []any, w map[any]any) map[any]any {
	if (wl == nil) {
		return w
	} else {
		k := alHead(wl)
		rest := alTail(wl)
		if (k >= ce) {
			wk := alWrap((-2 - alWrap((ce - 1))))
			return xavA64CspColdExits(
				v,
				ce,
				il,
				rest,
				alPut(vis, ce, true),
				resLive,
				func() any { if alHas(vis, ce) { return w }; return alPut(w, wk, alCons(alCons(alSym("avail"), resLive), alMapGetOr(w, wk, nil))) }(),
			)
		} else if alHas(vis, k) {
			return xavA64CspColdExits(v, ce, il, rest, vis, resLive, w)
		} else {
			ins := alAt(v, k)
			op := alHead(ins)
			vis1 := alPut(vis, k, true)
			if alEq(op, alSym("brk")) {
				return xavA64CspColdExits(v, ce, il, rest, vis1, resLive, w)
			} else if alTruthy(member(op, []any{alSym("ret"), alSym("br")})) {
				return xavA64CspColdExits(
					v,
					ce,
					il,
					rest,
					vis1,
					resLive,
					alPut(w, k, alCons(alCons(alSym("avail"), resLive), alMapGetOr(w, k, nil))),
				)
			} else if alTruthy(xavA64CspBrP(ins)) {
				tgt := xavA64CspBrTgt(ins)
				intP := ((!(tgt == nil)) && alHas(il, tgt))
				wl1 := func() any { if alTruthy(intP) { return alCons(alGet(il, tgt), rest) }; return rest }()
				wl2 := func() any { if alTruthy(xavA64CspUncondP(ins)) { return wl1 }; return alCons(alWrap((k + 1)), wl1) }()
				w1 := func() any { if alTruthy(intP) { return w }; return alPut(w, k, alCons(alCons(alSym("avail"), resLive), alMapGetOr(w, k, nil))) }()
				return xavA64CspColdExits(v, ce, il, wl2, vis1, resLive, w1)
			} else {
				return xavA64CspColdExits(v, ce, il, alCons(alWrap((k + 1)), rest), vis1, resLive, w)
			}
		}
	}
}

// Add cold-tail rejoin `avail` watches when safepoint `j` lies inside cold range `(cs ce)` of `(bid, idx)`: every live
// value in `lc` (plus any live result of `res`) must still be held at every exit/rejoin reachable from `j` in `(j, ce)`.
// local
func xavA64CspColdWatch(v []any, cmCold map[any]any, bid int64, idx int64, j int64, lc []any, res []any, lco []any, iv []any, ni int64, al map[any]any, w map[any]any) map[any]any {
	cr := alMapGetOr(cmCold, xavA64CspPk(bid, idx), nil)
	if (!(pairp(cr) && (j >= nth(0, cr)) && (j < nth(1, cr)))) {
		return w
	} else {
		ce := nth(1, cr)
		resLive := xavListFold(
			func(acc []any, r any) []any {
				if (alTruthy(member(r, lco)) || alTruthy(xavA64CspUsedInBlkP(iv, alWrap((idx + 1)), ni, al, r))) {
					return alCons(r, acc)
				} else {
					return acc
				}
			},
			lc,
			res,
		)
		if (resLive == nil) {
			return w
		} else {
			return xavA64CspColdExits(
				v,
				ce,
				xavA64CspColdLbls(v, alWrap((j + 1)), ce, map[any]any{}),
				[]any{alWrap((j + 1))},
				map[any]any{},
				resLive,
				w,
			)
		}
	}
}

// True when canonical root `rt` is read by some AIR instruction in `iv[p, ni)`.
// local
func xavA64CspUsedInBlkP(iv []any, p int64, ni int64, al map[any]any, rt string) bool {
	if (p >= ni) {
		return nil
	} else if alTruthy(xavListFold(
		func(hit bool, nm any) bool {
			return (alTruthy(hit) || alEqual(xavA64CspRoot(al, nm, 16), rt))
		},
		nil,
		xavA64CspUses(alAt(iv, p), nil),
	)) {
		return true
	} else {
		return xavA64CspUsedInBlkP(iv, alWrap((p + 1)), ni, al, rt)
	}
}

// True when `specs` contains any `(k . _)` constant edge-argument spec.
// local
func xavA64CspSpecsHasKP(specs []any) bool {
	if (specs == nil) {
		return nil
	} else if (pairp(alHead(specs)) && alEq(alHead(alHead(specs)), alSym("k"))) {
		return true
	} else {
		return xavA64CspSpecsHasKP(alTail(specs))
	}
}

// True when `csel` operand `op` is a definite wrong operand for `specs`: a constant `(k . _)` or a non-`tag0` GC `val`
// token that does not match any spec in `specs` (ignores imprecise join tokens and `i64`/`tag0` shrink-wrap aliases).
// local
func xavA64CspDefWrongSelOpP(op any, specs []any, gcs map[any]any) bool {
	return (((pairp(op) && alEq(alHead(op), alSym("k"))) ||
			(pairp(xavA64CspTnames(op)) &&
				alTruthy(xavA64CspGcSafeP(op, gcs)) &&
				(!(alTruthy(xavA64CspTag0P(op, gcs)))))) &&
		(!(alTruthy(xavA64CspSelOpOkP(op, specs, gcs)))))
}

// True when some pure-variable `(sl (sel . specs) . _)` entry in `ch` proves `tok` = `(csel op1 op2)` has a definite
// wrong operand (constant or non-`tag0` `val` not in `specs`).
// local
func xavA64CspChainWrongSelP(sl int64, tok any, ch []any, gcs map[any]any) bool {
	if (ch == nil) {
		return nil
	} else if alTruthy(xavA64CspPairsWrongSelP(sl, tok, alHead(ch), gcs)) {
		return true
	} else {
		return xavA64CspChainWrongSelP(sl, tok, alTail(ch), gcs)
	}
}

// True when `pairs` has a pure-variable `(sl (sel . specs) . (w . tp))` entry (where `tp` is a heap-pointer `val` in
// `gcs`, not `tag0`/`b1`, and `specs` has no `(k . _)`) that proves `tok` = `(csel op1 op2)` has a definite wrong operand.
// local
func xavA64CspPairsWrongSelP(sl int64, tok any, pairs []any, gcs map[any]any) bool {
	if (pairs == nil) {
		return nil
	} else if (alTruthy(fixnump(alHead(alHead(pairs)))) &&
		(alHead(alHead(pairs)) == sl) &&
		pairp(alHead(alTail(alHead(pairs)))) &&
		alEq(alHead(alHead(alTail(alHead(pairs)))), alSym("sel")) &&
		pairp(alTail(alTail(alHead(pairs)))) &&
		alEq(alMapGetOr(gcs, alTail(alTail(alTail(alHead(pairs)))), nil), true) &&
		alTruthy(func() any {
			specs := alTail(alHead(alTail(alHead(pairs))))
			return alAnd(
				(!alTruthy(xavA64CspSpecsHasKP(specs))),
				func() any {
					return alAnd(
						(!(alTruthy(xavA64CspSelMatchP(tok, specs, gcs)))),
						func() any {
							return alOr(
								xavA64CspDefWrongSelOpP(nth(1, tok), specs, gcs),
								func() any {
									return xavA64CspDefWrongSelOpP(nth(2, tok), specs, gcs)
								},
							)
						},
					)
				},
			)
		}())) {
		return true
	} else {
		return xavA64CspPairsWrongSelP(sl, tok, alTail(pairs), gcs)
	}
}

// Clobber register `sl` in `r0` when `ins` is `(csel sl ...)` for a pure-variable heap-`val` `(sl (sel . specs) . (w . tp))`
// merge edge in `ch` and pre-rename `o1[sl]` holds a `(csel ...)` with a definite wrong operand.
// local
func xavA64CspBadSelClobIns(o1 []any, r0 []any, ins any, ch []any, gcs map[any]any) []any {
	if (pairp(ins) &&
		alEq(alHead(ins), alSym("csel")) &&
		alTruthy(fixnump(xavI1(ins))) &&
		(xavI1(ins) >= 0) &&
		(xavI1(ins) < 31)) {
		sl := xavI1(ins)
		tok := alAt(o1, sl)
		if (pairp(tok) &&
			alEq(alHead(tok), alSym("csel")) &&
			alTruthy(xavA64CspChainWrongSelP(sl, tok, ch, gcs))) {
			return alNarrow[[]any](alPut(r0, sl, alSym("clob")))
		} else {
			return r0
		}
	} else {
		return r0
	}
}

// Clobber register `sl` in `r0` if predecessor `p`'s last non-branch instruction is a wrong-operand `(csel sl ...)` for
// a pure-variable heap-`val` merge edge in `ch`.
// local
func xavA64CspBadSelClob(o1 []any, r0 []any, v []any, cfg []any, p int64, ch []any, gcs map[any]any) []any {
	ps := alAt(alAt(cfg, 0), p)
	pe := alAt(alAt(cfg, 1), p)
	k := func() any { if ((pe > ps) && alTruthy(xavA64CspBrP(alAt(v, alWrap((pe - 1)))))) { return alWrap((pe - 2)) }; return alWrap((pe - 1)) }()
	if (k >= ps) {
		return xavA64CspBadSelClobIns(o1, r0, alAt(v, k), ch, gcs)
	} else {
		return r0
	}
}

// Propagate known constant machine words from `cm` to block parameters whose incoming edge arguments all resolve to the
// exact same fixnum constant `K` (2 sweeps via prebuilt incoming-edge map).
// local
func xavA64CspConstPhis(af []any, cm map[any]any) map[any]any {
	pm := xavA64CspInEdgesMap(alAt(af, 7), 0, alAt(af, 6), map[any]any{})
	return xavA64CspConstPhisSweep(
		af,
		pm,
		xavA64CspConstPhisSweep(af, pm, cm, 0, alAt(af, 6)),
		0,
		alAt(af, 6),
	)
}

// One sweep of xav-a64-csp-const-phis over blocks `[bi, nb)`.
// local
func xavA64CspConstPhisSweep(af []any, pm map[any]any, cm map[any]any, bi int64, nb int64) map[any]any {
	if (bi >= nb) {
		return cm
	} else {
		ps := alAt(alAt(alAt(af, 10), bi), 2)
		ies := alMapGetOr(pm, bi, nil)
		return xavA64CspConstPhisSweep(
			af,
			pm,
			func() any { if ((ps == nil) || (ies == nil)) { return cm }; return xavA64CspConstBlkPhis(ies, cm, ps, 0) }(),
			alWrap((bi + 1)),
			nb,
		)
	}
}

// Check each block parameter of `ps` at index `pi` against incoming edge-arg lists `ies`: if all non-self incoming args
// map to the same fixnum constant `K` in `cm`, bind the parameter to `K` in `cm`.
// local
func xavA64CspConstBlkPhis(ies []any, cm map[any]any, ps []any, pi int64) map[any]any {
	if (ps == nil) {
		return cm
	} else {
		pnm := alHead(alHead(ps))
		cm1 := func() any {
			if alHas(cm, pnm) {
				return cm
			} else {
				kw := xavListFold(
					func(acc any, as any) any {
						if alEq(acc, alSym("bad")) {
							return alSym("bad")
						} else {
							a := func() any { if (pairp(as) && (pi < xavListLen(as))) { return nth(pi, as) }; return nil }()
							an := func() any { if symbolp(a) { return alStr(a) }; return "" }()
							v := func() any { if symbolp(a) { return alMapGetOr(cm, an, nil) }; return nil }()
							if alEqual(an, pnm) {
								return acc
							} else if (!alTruthy(fixnump(v))) {
								return alSym("bad")
							} else if alEq(acc, alSym("none")) {
								return v
							} else if (acc == v) {
								return acc
							} else {
								return alSym("bad")
							}
						}
					},
					alSym("none"),
					ies,
				)
				if alTruthy(fixnump(kw)) {
					return alPut(cm, pnm, kw)
				} else {
					return cm
				}
			}
		}()
		return xavA64CspConstBlkPhis(ies, cm1, alTail(ps), alWrap((pi + 1)))
	}
}

// Exact tagged machine word of a constant AIR instruction `pi` (`(h.const (i N))` -> `N << 3`, `nil` -> `7`, `t` ->
// `15`), or `t` for any other constant.
// local
func xavA64CspConstWord(pi []any) any {
	if (alEqual(nth(1, pi), "h.const") && pairp(nth(2, pi))) {
		arg := nth(0, nth(2, pi))
		if (pairp(arg) && alEqual(xavA64CspHead(arg), "i") && alTruthy(fixnump(nth(1, arg)))) {
			return alWrap(alShl(nth(1, arg), 3))
		} else if (arg == nil) {
			return 7
		} else if alEq(arg, true) {
			return 15
		} else {
			return true
		}
	} else {
		return true
	}
}

// True when AIR instruction `pi` produces a tag-000 word (`(l.shl _ (i k))` with `k >= 3`, or `(l.and _ (i -8))`).
// local
func xavA64CspAirTag0P(pi []any) bool {
	op := nth(1, pi)
	args := nth(2, pi)
	return (pairp(args) &&
		(xavListLen(args) == 2) &&
		pairp(nth(1, args)) &&
		alEqual(xavA64CspHead(nth(1, args)), "i") &&
		alTruthy(fixnump(nth(1, nth(1, args)))) &&
		((alEqual(op, "l.shl") && (nth(1, nth(1, args)) >= 3)) ||
			(alEqual(op, "l.and") && ((nth(1, nth(1, args)) & 7) == 0))))
}

// Propagate tag-000 (`b1`) through pure integer arithmetic and block parameters (phis whose non-self incoming args are
// all tag-000) in `af`, `rounds` sweeps.
// local
func xavA64CspTag0Prop(af []any, eqv map[any]any, m map[any]any, rounds int64) map[any]any {
	pm := xavA64CspInEdgesMap(alAt(af, 7), 0, alAt(af, 6), map[any]any{})
	return xavA64CspTag0PropLoop(af, eqv, pm, m, rounds)
}

// Build map `target-bid -> list of incoming edge-arg lists` in O(nb + E).
// local
func xavA64CspInEdgesMap(succs []any, u int64, nb int64, pm map[any]any) map[any]any {
	if (u >= nb) {
		return pm
	} else {
		return xavA64CspInEdgesMap(
			succs,
			alWrap((u + 1)),
			nb,
			xavListFold(
				func(m map[any]any, e any) map[any]any {
					return alNarrow[map[any]any](alPut(m, alHead(e), alCons(alTail(e), alMapGetOr(m, alHead(e), nil))))
				},
				pm,
				alAt(succs, u),
			),
		)
	}
}

// Sweep loop of xav-a64-csp-tag0-prop with prebuilt incoming-edge map `pm`.
// local
func xavA64CspTag0PropLoop(af []any, eqv map[any]any, pm map[any]any, m map[any]any, rounds int64) map[any]any {
	if (rounds <= 0) {
		return m
	} else {
		m1 := xavListFold(
			func(acc map[any]any, b any) map[any]any {
				return xavListFold(
					func(m2 map[any]any, pi []any) map[any]any {
						if (pairp(nth(0, pi)) && pairp(alHead(nth(0, pi))) && alTruthy(xavA64CspAirTag0OpP(pi, eqv, m2))) {
							return alNarrow[map[any]any](alPut(m2, xavA64CspRoot(eqv, alHead(alHead(nth(0, pi))), 16), alSym("tag0")))
						} else {
							return m2
						}
					},
					acc,
					alAt(b, 3),
				)
			},
			m,
			alAt(af, 1),
		)
		m2 := xavA64CspTag0Phis(af, eqv, pm, m1, 0, alAt(af, 6))
		return xavA64CspTag0PropLoop(af, eqv, pm, m2, alWrap((rounds - 1)))
	}
}

// Mark every block parameter of blocks `[bi, nb)` in `af` whose incoming edge arguments (ignoring self-edges) are all
// proven tag-000 under `eqv` and `m` as `b1`.
// local
func xavA64CspTag0Phis(af []any, eqv map[any]any, pm map[any]any, m map[any]any, bi int64, nb int64) map[any]any {
	if (bi >= nb) {
		return m
	} else {
		ps := alAt(alAt(alAt(af, 10), bi), 2)
		ies := alMapGetOr(pm, bi, nil)
		return xavA64CspTag0Phis(
			af,
			eqv,
			pm,
			func() any { if ((ps == nil) || (ies == nil)) { return m }; return xavA64CspTag0BlkPhis(eqv, ies, m, ps, 0) }(),
			alWrap((bi + 1)),
			nb,
		)
	}
}

// Check each block parameter at index `pi` against incoming edge-arg lists `ies` and mark its canonical root as `b1`
// when all non-self incoming args are tag-000.
// local
func xavA64CspTag0BlkPhis(eqv map[any]any, ies []any, m map[any]any, ps []any, pi int64) map[any]any {
	if (ps == nil) {
		return m
	} else {
		pnm := xavA64CspRoot(eqv, alHead(alHead(ps)), 16)
		m1 := func() any {
			if alEq(alMapGetOr(m, pnm, nil), alSym("tag0")) {
				return m
			} else {
				ok := xavListFold(
					func(acc bool, as any) bool {
						if (!alTruthy(acc)) {
							return nil
						} else {
							a := func() any { if (pairp(as) && (pi < xavListLen(as))) { return nth(pi, as) }; return nil }()
							ar := func() any { if symbolp(a) { return xavA64CspRoot(eqv, alStr(a), 16) }; return "" }()
							return ((symbolp(a) && alEqual(ar, pnm)) || alTruthy(xavA64CspArgTag0P(a, eqv, m)))
						}
					},
					true,
					ies,
				)
				if alTruthy(ok) {
					return alPut(m, pnm, alSym("tag0"))
				} else {
					return m
				}
			}
		}()
		return xavA64CspTag0BlkPhis(eqv, ies, m1, alTail(ps), alWrap((pi + 1)))
	}
}

// True when AIR operand `a` is proven tag-000 under `eqv` and `m` (an `(i k)` multiple of 8, or a `tag0`-marked var).
// local
func xavA64CspArgTag0P(a any, eqv map[any]any, m map[any]any) bool {
	if (pairp(a) && alEqual(xavA64CspHead(a), "i") && alTruthy(fixnump(nth(1, a)))) {
		return ((nth(1, a) & 7) == 0)
	} else if symbolp(a) {
		return alEq(alMapGetOr(m, xavA64CspRoot(eqv, alStr(a), 16), nil), alSym("tag0"))
	} else {
		return nil
	}
}

// True when AIR instruction `pi` produces a tag-000 word given known tag-000 map `m`.
// local
func xavA64CspAirTag0OpP(pi []any, eqv map[any]any, m map[any]any) bool {
	op := nth(1, pi)
	args := nth(2, pi)
	if alTruthy(xavA64CspAirTag0P(pi)) {
		return true
	} else if (!(pairp(args) && (xavListLen(args) == 2))) {
		return nil
	} else if alTruthy(member(op, []any{"l.add", "l.sub", "l.add.ovf", "l.sub.ovf", "l.or", "l.xor"})) {
		return (alTruthy(xavA64CspArgTag0P(nth(0, args), eqv, m)) &&
			alTruthy(xavA64CspArgTag0P(nth(1, args), eqv, m)))
	} else if alEqual(op, "l.mul") {
		return (alTruthy(xavA64CspArgTag0P(nth(0, args), eqv, m)) ||
			alTruthy(xavA64CspArgTag0P(nth(1, args), eqv, m)))
	} else {
		return nil
	}
}

// If block `b` has a single AIR predecessor `p` (from `af[7]`) that has a direct edge to `bid`, return `p -> bid`'s
// rename chain, else nil (handles a peephole hoisting an instruction from `b` ahead of `p`'s branch to `bid`).
// local
func xavA64CspPredEdgeRen(ax []any, b int64, bid int64) []any {
	if (b == bid) {
		return nil
	} else {
		af := alAt(ax, 0)
		nb := alAt(af, 6)
		ps := xavA64CspAirPreds(alAt(af, 7), b, 0, nb, nil)
		if (pairp(ps) && (alTail(ps) == nil)) {
			es := alAt(alAt(af, 7), alHead(ps))
			if pairp(xavA64CspAlist(bid, es)) {
				return []any{xavA64CspEdgesRen(ax, es, bid)}
			} else {
				panic("non-exhaustive")
			}
		} else {
			panic("non-exhaustive")
		}
	}
}

// AIR predecessor block ids of `target` in `succs[i, nb)`, onto `acc`.
// local
func xavA64CspAirPreds(succs []any, target int64, i int64, nb int64, acc []any) []any {
	if (i >= nb) {
		return acc
	} else if pairp(xavA64CspAlist(target, alAt(succs, i))) {
		return xavA64CspAirPreds(succs, target, alWrap((i + 1)), nb, alCons(i, acc))
	} else {
		return xavA64CspAirPreds(succs, target, alWrap((i + 1)), nb, acc)
	}
}

// True when `(str-x 16 31 0)` at `j` is the backend's 6-instruction far-offset scratch-save sequence
// `(sub-i 31 31 16); (str-x 16 31 0); (sub-i/sub-i12 16 29 ...); (str-x _ 16 0); (ldr-x 16 31 0); (add-i 31 31 16)`.
// local
func xavA64CspFarX16SaveP(v []any, j int64) bool {
	n := alLen(v)
	return ((j > 0) &&
		(alWrap((j + 4)) < n) &&
		alEqual(alAt(v, alWrap((j - 1))), []any{alSym("sub-i"), 31, 31, 16}) &&
		alEqual(alAt(v, j), []any{alSym("str-x"), 16, 31, 0}) &&
		alTruthy(member(alHead(alAt(v, alWrap((j + 1)))), []any{alSym("sub-i"), alSym("sub-i12")})) &&
		alEqual(xavI1(alAt(v, alWrap((j + 1)))), 16) &&
		alEqual(xavI2(alAt(v, alWrap((j + 1)))), 29) &&
		alTruthy(member(
			alHead(alAt(v, alWrap((j + 2)))),
			[]any{
				alSym("str-x"),
				alSym("stur-x"),
				alSym("str-d"),
				alSym("stur-d"),
				alSym("str-w"),
				alSym("stur-w"),
				alSym("str-b"),
				alSym("stur-b"),
				alSym("str-h"),
				alSym("stur-h"),
			},
		)) &&
		alEqual(xavI2(alAt(v, alWrap((j + 2)))), 16) &&
		alEqual(alAt(v, alWrap((j + 3))), []any{alSym("ldr-x"), 16, 31, 0}) &&
		alEqual(alAt(v, alWrap((j + 4))), []any{alSym("add-i"), 31, 31, 16}))
}

// True when `(ldr-x 16 31 0)` at `j` is the matching scratch reload of xav-a64-csp-far-x16-save-p.
// local
func xavA64CspFarX16ReloadP(v []any, j int64) bool {
	return ((j >= 3) && alTruthy(xavA64CspFarX16SaveP(v, alWrap((j - 3)))))
}

// State after a load `ins` at `j` through an unknown-offset frame base `fpu`: never propagates `fpu` to the loaded
// word; propagates `stale` if any tracked frame slot (< 1000000) is stale, `(dp . j)` if any is pointer-bearing, else fresh.
// local
func xavA64CspStepFpuLoad(st []any, ins []any, j int64, cx []any) []any {
	wm := xavA64GprWriteMask(ins)
	fmD := xavA64FpDestMask(ins)
	ov := alMapFold(func(acc any, k int64, t1 any) any {
		if (alEq(acc, alSym("stale")) || (k >= 1000000)) {
			return acc
		} else if alEq(t1, alSym("stale")) {
			return alSym("stale")
		} else if alTruthy(xavA64CspPtrSrcP(t1, alAt(cx, 2), alAt(cx, 6))) {
			return alSym("dp")
		} else {
			return acc
		}
	}, nil, alAt(st, 64))
	if alEq(ov, alSym("stale")) {
		return xavA64CspFreshLoop(
			xavA64CspFreshLoop(st, wm, 0, 31, 0, alSym("stale")),
			fmD,
			0,
			32,
			32,
			alSym("stale"),
		)
	} else {
		return xavA64CspWriteFresh(st, wm, fmD, j, 0, alEq(ov, alSym("dp")))
	}
}

// `'clob` or `'stale` if any 8-byte TC extra-argument word overlapping `[lo, hi)` holds it, else nil.
// local
func xavA64CspTcOvTok(fm map[any]any, lo int64, hi int64, def_2 any) any {
	if (lo >= hi) {
		return nil
	} else {
		k := xavA64CspTcKey((lo & -8))
		t1 := func() any { if (k >= 0) { return alMapGetOr(fm, k, def_2) }; return nil }()
		rest := xavA64CspTcOvTok(fm, alWrap(((lo & -8) + 8)), hi, def_2)
		if (alEq(t1, alSym("clob")) || alEq(rest, alSym("clob"))) {
			return alSym("clob")
		} else if (alEq(t1, alSym("stale")) || alEq(rest, alSym("stale"))) {
			return alSym("stale")
		} else {
			return nil
		}
	}
}

// State after a load `ins` at `j` from the thread-context extra-argument area `[x28 + 512 .. 8704)`: reads tracked TC
// words or the post-call TC default at key 1000000 (`stale` / `clob` after a call, `unk` before).
// local
func xavA64CspStepTcLoad(st []any, ins []any, j int64, lo int64, hi int64) []any {
	op := alHead(ins)
	fm := alAt(st, 64)
	def_2 := alMapGetOr(fm, 1000000, alSym("unk"))
	k := xavA64CspTcKey(lo)
	if (alTruthy(member(op, []any{alSym("ldr-x"), alSym("ldur-x"), alSym("ldar-x"), alSym("ldaxr-x")})) &&
		(k >= 0)) {
		return xavA64CspGset(st, xavI1(ins), alMapGetOr(fm, k, def_2))
	} else if (alTruthy(member(op, []any{alSym("ldr-d"), alSym("ldur-d")})) && (k >= 0)) {
		return alNarrow[[]any](alPut(st, alWrap((32 + xavI1(ins))), alMapGetOr(fm, k, def_2)))
	} else if (alEq(op, alSym("ldp-off")) && (k >= 0)) {
		return xavA64CspGset(
			xavA64CspGset(st, xavI1(ins), alMapGetOr(fm, k, def_2)),
			xavI2(ins),
			alMapGetOr(fm, alWrap((k + 8)), def_2),
		)
	} else if (alEq(op, alSym("ldp-d-off")) && (k >= 0)) {
		return alNarrow[[]any](alPut(alPut(st, alWrap((32 + xavI1(ins))), alMapGetOr(fm, k, def_2)), alWrap((32 + xavI2(ins))), alMapGetOr(fm, alWrap((k + 8)), def_2)))
	} else {
		wm := xavA64GprWriteMask(ins)
		fmD := xavA64FpDestMask(ins)
		ov := xavA64CspTcOvTok(fm, lo, hi, def_2)
		if alTruthy(member(ov, []any{alSym("clob"), alSym("stale")})) {
			return xavA64CspFreshLoop(xavA64CspFreshLoop(st, wm, 0, 31, 0, ov), fmD, 0, 32, 32, ov)
		} else {
			return xavA64CspWriteFresh(st, wm, fmD, j, 0, nil)
		}
	}
}

// True for a thread-context address token `(tc . OFF)` or `tcu`.
// local
func xavA64CspTcTokP(x any) bool {
	return (alEq(x, alSym("tcu")) || (pairp(x) && alEq(alHead(x), alSym("tc"))))
}

// True when a GPR of mask `m` (from `r`) holds a thread-context address token.
// local
func xavA64CspMaskTcP(st []any, m int64, r int64) bool {
	if (r >= 31) {
		return nil
	} else if ((!((m & xavBit(r)) == 0)) && alTruthy(xavA64CspTcTokP(alAt(st, r)))) {
		return true
	} else {
		return xavA64CspMaskTcP(st, m, alWrap((r + 1)))
	}
}

// True when register `r` (`sp-p`: 31 is sp, else xzr) or its token in `st` is a frame, stack, or TC address.
// local
func xavA64CspAddrRegP(st []any, r any, spP bool) bool {
	return (alTruthy(fixnump(r)) &&
		((r == 29) ||
			(r == 28) ||
			(alTruthy(spP) && (r == 31)) ||
			alTruthy(func() any {
				t1 := xavA64CspGtok(st, r, spP)
				return alOr(xavA64CspFrameTokP(t1), func() any { return xavA64CspTcTokP(t1) })
			}())))
}

// Diagnostic when a register-offset (`ldr-r*`/`str-r*`) or atomic store (`stlr-*`/`stlxr-*`/LSE) instruction uses a
// frame, stack, or thread-context address register, or nil.
// local
func xavA64CspDynAddrErr(st []any, ins []any, j int64) *string {
	di := xavA64DynIndex(ins)
	dsb := xavA64DynStoreBase(ins)
	if ((di >= 0) &&
		(alTruthy(xavA64CspAddrRegP(st, xavI2(ins), true)) || alTruthy(xavA64CspAddrRegP(st, di, nil)))) {
		return alCat("@", alStr(j), ": register-offset memory access through frame/stack/TC")
	} else if ((dsb >= 0) && (di < 0) && alTruthy(xavA64CspAddrRegP(st, dsb, true))) {
		return alCat("@", alStr(j), ": atomic store through frame/stack/TC")
	} else {
		return nil
	}
}

// Drop tracked TC extra-argument keys in `[512, 8704)` whose 8-byte word overlaps `[lo, hi)`.
// local
func xavA64CspTcDropOv(fm map[any]any, lo int64, hi int64) map[any]any {
	if (lo >= hi) {
		return fm
	} else {
		k := xavA64CspTcKey((lo & -8))
		return xavA64CspTcDropOv(
			func() any { if ((k >= 0) && alHas(fm, k)) { return alDel(fm, k) }; return fm }(),
			alWrap(((lo & -8) + 8)),
			hi,
		)
	}
}

// State after a store `ins` to the thread-context extra-argument area `[x28 + lo .. hi)` overlapping `[512, 8704)`:
// tracks 8-byte X/D words (single and pair) and drops overlapped TC keys on partial or other stores.
// local
func xavA64CspStepTcStore(st []any, ins []any, lo int64, hi int64) []any {
	op := alHead(ins)
	fm := alAt(st, 64)
	k := xavA64CspTcKey(lo)
	k2 := xavA64CspTcKey(alWrap((lo + 8)))
	return alNarrow[[]any](alPut(st, 64, func() any {
		if (alTruthy(member(op, []any{alSym("str-x"), alSym("stur-x")})) && (k >= 0)) {
			return alPut(fm, k, xavA64CspGtok(st, xavI1(ins), nil))
		} else if (alTruthy(member(op, []any{alSym("str-d"), alSym("stur-d")})) && (k >= 0)) {
			return alPut(fm, k, alAt(st, alWrap((32 + xavI1(ins)))))
		} else if (alEq(op, alSym("stp-off")) && (k >= 0)) {
			m1 := alPut(fm, k, xavA64CspGtok(st, xavI1(ins), nil))
			if (k2 >= 0) {
				return alPut(m1, k2, xavA64CspGtok(st, xavI2(ins), nil))
			} else {
				return m1
			}
		} else if (alEq(op, alSym("stp-d-off")) && (k >= 0)) {
			m1 := alPut(fm, k, alAt(st, alWrap((32 + xavI1(ins)))))
			if (k2 >= 0) {
				return alPut(m1, k2, alAt(st, alWrap((32 + xavI2(ins)))))
			} else {
				return m1
			}
		} else {
			return xavA64CspTcDropOv(fm, lo, hi)
		}
	}()))
}

// State after a load `ins` at `j` through an unknown-offset TC base `tcu`: propagates `clob`/`stale` if the post-call
// TC default or any tracked TC word (`>= 1000000`) holds it, else fresh.
// local
func xavA64CspStepTcuLoad(st []any, ins []any, j int64) []any {
	wm := xavA64GprWriteMask(ins)
	fmD := xavA64FpDestMask(ins)
	ov := alMapFold(func(acc any, k int64, t1 any) any {
		if (alEq(acc, alSym("clob")) || (k < 1000000)) {
			return acc
		} else if alEq(t1, alSym("clob")) {
			return alSym("clob")
		} else if alEq(t1, alSym("stale")) {
			return alSym("stale")
		} else {
			return acc
		}
	}, nil, alAt(st, 64))
	if alTruthy(member(ov, []any{alSym("clob"), alSym("stale")})) {
		return xavA64CspFreshLoop(xavA64CspFreshLoop(st, wm, 0, 31, 0, ov), fmD, 0, 32, 32, ov)
	} else {
		return xavA64CspWriteFresh(st, wm, fmD, j, 0, nil)
	}
}

// Memory and generic instructions of xav-a64-csp-step-raw: frame stores and loads through a frame address base, the
// 8-byte words of the thread-context extra-argument area (`[x28 + 512 ..]`, kept in the frame map under
// xav-a64-csp-tc-key until a call), register-offset and unknown-base frame/TC accesses, any other write fresh.
// local
func xavA64CspStepMem(st []any, ins []any, j int64, cx []any) []any {
	ss := xavA64CspStoreSpan(ins)
	ls := func() any { if pairp(ss) { return nil }; return xavA64CspLoadSpan(ins) }()
	bt := func() any {
		if pairp(ss) {
			return xavA64CspGtok(st, alHead(ss), true)
		} else if pairp(ls) {
			return xavA64CspGtok(st, alHead(ls), true)
		} else {
			return nil
		}
	}()
	fo := func() any { if (pairp(bt) && alEq(alHead(bt), alSym("f"))) { return alTail(bt) }; return nil }()
	tco := func() any {
		if (pairp(bt) && alEq(alHead(bt), alSym("tc"))) {
			return alTail(bt)
		} else if ((pairp(ss) && alEqual(alHead(ss), 28)) || (pairp(ls) && alEqual(alHead(ls), 28))) {
			return 0
		} else {
			return nil
		}
	}()
	di := xavA64DynIndex(ins)
	if ((di >= 0) &&
		(alTruthy(xavA64CspAddrRegP(st, xavI2(ins), true)) || alTruthy(xavA64CspAddrRegP(st, di, nil)))) {
		return xavA64CspFreshLoop(
			xavA64CspFreshLoop(st, xavA64GprWriteMask(ins), 0, 31, 0, alSym("stale")),
			xavA64FpDestMask(ins),
			0,
			32,
			32,
			alSym("stale"),
		)
	} else if (pairp(ss) && alTruthy(fixnump(fo))) {
		return xavA64CspStepStore(st, ins, j, fo, cx)
	} else if (pairp(ss) &&
		alTruthy(fixnump(tco)) &&
		(alWrap((tco + alHead(alTail(ss)))) < 8704) &&
		(alWrap((tco + alTail(alTail(ss)))) > 512)) {
		return xavA64CspStepTcStore(
			st,
			ins,
			alWrap((tco + alHead(alTail(ss)))),
			alWrap((tco + alTail(alTail(ss)))),
		)
	} else if (pairp(ls) &&
		alTruthy(fixnump(tco)) &&
		(alWrap((tco + alHead(alTail(ls)))) < 8704) &&
		(alWrap((tco + alWrap((alHead(alTail(ls)) + alTail(alTail(ls)))))) > 512)) {
		return xavA64CspStepTcLoad(
			st,
			ins,
			j,
			alWrap((tco + alHead(alTail(ls)))),
			alWrap((tco + alWrap((alHead(alTail(ls)) + alTail(alTail(ls)))))),
		)
	} else if pairp(ss) {
		if (alEq(bt, alSym("fpu")) && (!(alEqual(ins, []any{alSym("str-x"), 16, 31, 0})))) {
			return alNarrow[[]any](alPut(st, 64, map[any]any{}))
		} else {
			return st
		}
	} else if (pairp(ls) && alTruthy(fixnump(fo))) {
		return xavA64CspStepLoad(st, ins, j, fo, cx)
	} else if (pairp(ls) && alEq(bt, alSym("fpu"))) {
		return xavA64CspStepFpuLoad(st, ins, j, cx)
	} else if (pairp(ls) && alEq(bt, alSym("tcu"))) {
		return xavA64CspStepTcuLoad(st, ins, j)
	} else if alTruthy(xavA64CspCloEnvLoadP(st, ins)) {
		return xavA64CspGset(st, xavI1(ins), alSym("gcok"))
	} else {
		src := xavA64GprValReadMask(ins)
		fsrc := xavA64FpSrcMask(ins)
		return xavA64CspWriteFresh(
			st,
			xavA64GprWriteMask(ins),
			xavA64FpDestMask(ins),
			j,
			func() any { if pairp(ls) { return 0 }; return src }(),
			alAnd(
				(!alTruthy(xavA64CspNonPtrOpP(ins))),
				func() any {
					return alOr(
						xavA64CspMaskPtrP(st, src, 0, alAt(cx, 2), alAt(cx, 6)),
						func() any {
							return xavA64CspFpMaskPtrP(st, fsrc, 0, alAt(cx, 2), alAt(cx, 6))
						},
					)
				},
			),
		)
	}
}

// State after `stp-pre rt1 rt2 base imm`: canonical frame prologue `(stp-pre 29 30 31 -2)` resets the frame map,
// keeping TC words; any other `stp-pre` computes `new-base = tadd(base, imm*8)`, records the stored pair into the
// frame map (for `(f . o)`), drops the frame map on `fpu`, or tracks TC extra-arg words for `(tc . o)` / `x28`, then
// writes `new-base` back into `base`.
// local
func xavA64CspStepStpPre(st []any, ins []any) []any {
	if alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) {
		return alNarrow[[]any](alPut(alPut(alPut(st, 31, alSym("unk")), 64, xavA64CspTcWords(alAt(st, 64))), 65, alSym("undef")))
	} else {
		base := xavI3(ins)
		off := alWrap((8 * xavI4(ins)))
		nb := xavA64CspTadd(xavA64CspGtok(st, base, true), off, alSym("unk"))
		t1 := xavA64CspGtok(st, xavI1(ins), nil)
		t2 := xavA64CspGtok(st, xavI2(ins), nil)
		tco := func() any {
			if (pairp(nb) && alEq(alHead(nb), alSym("tc"))) {
				return alTail(nb)
			} else if alEqual(base, 28) {
				return off
			} else {
				return nil
			}
		}()
		s1 := func() any {
			if (pairp(nb) && alEq(alHead(nb), alSym("f"))) {
				lo := alTail(nb)
				return alPut(st, 64, xavA64CspFmStore(
					alAt(st, 64),
					lo,
					alWrap((lo + 16)),
					[]any{alCons(lo, t1), alCons(alWrap((lo + 8)), t2)},
				))
			} else if alEq(nb, alSym("fpu")) {
				return alPut(st, 64, map[any]any{})
			} else if (alTruthy(fixnump(tco)) && (tco < 8704) && (alWrap((tco + 16)) > 512)) {
				fm := alAt(st, 64)
				k1 := xavA64CspTcKey(tco)
				k2 := xavA64CspTcKey(alWrap((tco + 8)))
				m1 := func() any { if (k1 >= 0) { return alPut(fm, k1, t1) }; return fm }()
				return alPut(st, 64, func() any { if (k2 >= 0) { return alPut(m1, k2, t2) }; return m1 }())
			} else {
				return st
			}
		}()
		if alEqual(base, 31) {
			return alNarrow[[]any](alPut(s1, 31, nb))
		} else if (alTruthy(fixnump(base)) && (base >= 0) && (base < 31)) {
			return xavA64CspGset(s1, base, nb)
		} else {
			return s1
		}
	}
}

// State after `ldp-post rt1 rt2 base imm`: canonical epilogue `(ldp-post 29 30 31 2)` resets the frame map, keeping TC
// words; any other `ldp-post` reads `base` before writeback, loads `rt1`/`rt2` from the tracked frame/TC words (or via
// `fpu`/`tcu` load semantics so post-safepoint pops propagate `stale`/`clob`), and writes `tadd(base, imm*8)` to `base`.
// local
func xavA64CspStepLdpPost(st []any, ins []any, j int64, cx []any) []any {
	if alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2}) {
		return alNarrow[[]any](alPut(alPut(alPut(alPut(alPut(st, 29, alCons(alSym("f"), 0)), 30, alCons(alSym("i"), j)), 31, alSym("unk")), 64, xavA64CspTcWords(alAt(st, 64))), 65, alSym("unk")))
	} else {
		base := xavI3(ins)
		off := alWrap((8 * xavI4(ins)))
		b := xavA64CspGtok(st, base, true)
		nb := xavA64CspTadd(b, off, alSym("unk"))
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		tco := func() any {
			if (pairp(b) && alEq(alHead(b), alSym("tc"))) {
				return alTail(b)
			} else if alEqual(base, 28) {
				return 0
			} else {
				return nil
			}
		}()
		s1 := func() any {
			if (pairp(b) && alEq(alHead(b), alSym("f"))) {
				w := alTail(b)
				fm := alAt(st, 64)
				def_2 := alAt(st, 65)
				return xavA64CspGset(
					xavA64CspGset(st, r1, alMapGetOr(fm, w, def_2)),
					r2,
					alMapGetOr(fm, alWrap((w + 8)), def_2),
				)
			} else if alEq(b, alSym("fpu")) {
				return xavA64CspStepFpuLoad(st, ins, j, cx)
			} else if (alTruthy(fixnump(tco)) && (tco < 8704) && (alWrap((tco + 16)) > 512)) {
				fm := alAt(st, 64)
				def_2 := alMapGetOr(fm, 1000000, alSym("unk"))
				k1 := xavA64CspTcKey(tco)
				k2 := xavA64CspTcKey(alWrap((tco + 8)))
				return xavA64CspGset(
					xavA64CspGset(
						st,
						r1,
						func() any { if (k1 >= 0) { return alMapGetOr(fm, k1, def_2) }; return alCons(alSym("i"), j) }(),
					),
					r2,
					func() any { if (k2 >= 0) { return alMapGetOr(fm, k2, def_2) }; return alCons(alSym("i"), j) }(),
				)
			} else if alEq(b, alSym("tcu")) {
				return xavA64CspStepTcuLoad(st, ins, j)
			} else if alEqual(base, 31) {
				return xavA64CspStepFpuLoad(st, ins, j, cx)
			} else {
				return xavA64CspWriteFresh(st, xavA64GprWriteMask(ins), 0, j, 0, nil)
			}
		}()
		if alEqual(base, 31) {
			return alNarrow[[]any](alPut(s1, 31, nb))
		} else if (alTruthy(fixnump(base)) && (base >= 0) && (base < 31)) {
			return xavA64CspGset(s1, base, nb)
		} else {
			return s1
		}
	}
}

// Diagnostic for non-canonical `stp-pre` / `ldp-post` through an unknown-offset frame (`fpu`) or TC (`tcu`) base, or
// a non-canonical `ldp-post` reading an uninitialized frame slot below `x29`, or nil.
// local
func xavA64CspPpErr(st []any, ins []any, j int64, nn int64) *string {
	op := alHead(ins)
	if (alEq(op, alSym("stp-pre")) && (!(alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2})))) {
		nb := xavA64CspTadd(xavA64CspGtok(st, xavI3(ins), true), alWrap((8 * xavI4(ins))), alSym("unk"))
		if alEq(nb, alSym("fpu")) {
			return alCat("@", alStr(j), ": store through an x29-derived register of unknown offset")
		} else if alEq(nb, alSym("tcu")) {
			return alCat("@", alStr(j), ": store through a thread-context register of unknown offset")
		} else {
			return nil
		}
	} else if (alEq(op, alSym("ldp-post")) && (!(alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2})))) {
		b := xavA64CspGtok(st, xavI3(ins), true)
		if (alEq(b, alSym("fpu")) && (!(alEqual(ins, []any{alSym("ldp-post"), 9, 30, 31, 2})))) {
			return alCat("@", alStr(j), ": load through an x29-derived register of unknown offset")
		} else if alEq(b, alSym("tcu")) {
			return alCat("@", alStr(j), ": load through a thread-context register of unknown offset")
		} else if (pairp(b) &&
			alEq(alHead(b), alSym("f")) &&
			(alTail(b) < 0) &&
			(alEq(alMapGetOr(alAt(st, 64), alTail(b), alAt(st, 65)), alSym("undef")) ||
				((alWrap((alTail(b) + 8)) < 0) &&
					alEq(alMapGetOr(alAt(st, 64), alWrap((alTail(b) + 8)), alAt(st, 65)), alSym("undef"))))) {
			return alCat("@", alStr(j), ": load of ", func() any { if alTruthy(xavA64CspInFpP(alTail(b), nn)) { return "a GC" }; return "a raw" }(), " frame slot [x29 - ", alStr(alWrap((0 - alTail(b)))), "] that no store on some path to it writes")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Scan `imap[i+1..min(n,i+6))` for `(movz 1 K 0) ... (bl "rt_alloc_clo")` with no intervening write to `x0`/`x1`;
// returns exact closure arity `K >= 0`, or `-1` (wildcard) if the allocation arity is not statically known.
func xavA64SaAllocCloArity(imap []any, i int64, n int64, ar int64) int64 {
	if (i >= n) {
		return -1
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (alEq(op, alSym("bl")) && alEqual(xavI1(ins), "rt_alloc_clo")) {
			return ar
		} else if (alEq(op, alSym("movz")) &&
			alEqual(xavI1(ins), 1) &&
			alEqual(xavI3(ins), 0) &&
			alTruthy(fixnump(xavI2(ins)))) {
			return xavA64SaAllocCloArity(imap, alWrap((i + 1)), n, xavI2(ins))
		} else if (alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("ret")) ||
			(!((xavA64GprWriteMask(ins) & 3) == 0))) {
			return -1
		} else {
			return xavA64SaAllocCloArity(imap, alWrap((i + 1)), n, ar)
		}
	}
}

// Scan backward up to 16 instructions before an indirect call (`blr`, closure tail `br`, or closure `rt_tail_guard`)
// for the compiler's arity guard `(ldur-x 17 _ 12) (cmp-i 17 K) (bcond "ne" _)` (stopping on any label or call);
// returns exact arity `K >= 0`, or `-1` (unknown -> full `clo-stin` union).
func xavA64SaIndCallArity(imap []any, j int64, lim int64) int64 {
	if (j < alWrap((lim + 2))) {
		return -1
	} else {
		ins := alAt(imap, j)
		if (alEq(alHead(ins), alSym("bcond")) && alEqual(xavI1(ins), "ne")) {
			p1 := alAt(imap, alWrap((j - 1)))
			p2 := alAt(imap, alWrap((j - 2)))
			if (alEq(alHead(p1), alSym("cmp-i")) &&
				alEqual(xavI1(p1), 17) &&
				alTruthy(fixnump(xavI2(p1))) &&
				(xavI2(p1) >= 0) &&
				alEq(alHead(p2), alSym("ldur-x")) &&
				alEqual(xavI1(p2), 17) &&
				alEqual(xavI3(p2), 12)) {
				return xavI2(p1)
			} else {
				return xavA64SaIndCallArity(imap, alWrap((j - 1)), lim)
			}
		} else if (alEq(alHead(ins), alSym("lbl")) ||
			alEq(alHead(ins), alSym("bl")) ||
			alEq(alHead(ins), alSym("blr"))) {
			return -1
		} else {
			return xavA64SaIndCallArity(imap, alWrap((j - 1)), lim)
		}
	}
}

// Return the effective `clo-stin` mask for an indirect call of proven arity `ar` (`>= 0`: exact arity `ar` plus wildcard
// `-1` closures; `< 0`: fail-closed union `clo-stin` across all arities).
func xavA64SaCstinFor(cloStin int64, cloAstin XaiIntIntMap, ar int64) int64 {
	if (ar < 0) {
		return cloStin
	} else {
		return (alMapGetOr(cloAstin, ar, 0) | alMapGetOr(cloAstin, -1, 0))
	}
}

// Merge closure arity `ar` into `ataken[fn]` (`-1` on conflict / wildcard).
func xavA64SaAtakenPut(ataken map[any]any, fn string, ar int64) map[any]any {
	if (!(alHas(ataken, fn))) {
		return alNarrow[map[any]any](alPut(ataken, fn, ar))
	} else if (alGet(ataken, fn) == ar) {
		return ataken
	} else {
		return alNarrow[map[any]any](alPut(ataken, fn, -1))
	}
}

// Return 2 if block `b` traps (`brk` / `rt_err_*` / `rt_b_error`), 1 if it returns constant `7` (`nil`), else 0.
// local
func xavA64SaBlkRet7Kind(imap []any, i int64, e int64, has7 bool) int64 {
	if (i >= e) {
		return 0
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if alEq(op, alSym("ret")) {
			if alTruthy(has7) {
				return 1
			} else {
				return 0
			}
		} else if (alEq(op, alSym("brk")) ||
			(alEq(op, alSym("bl")) && stringp(xavI1(ins)) && alTruthy(xavA64TrapLblP(xavI1(ins))))) {
			return 2
		} else if (alEq(op, alSym("movz")) &&
			alEqual(xavI1(ins), 0) &&
			alEqual(xavI2(ins), 7) &&
			alEqual(xavI3(ins), 0)) {
			return xavA64SaBlkRet7Kind(imap, alWrap((i + 1)), e, true)
		} else if (alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz"))) {
			return 0
		} else {
			return xavA64SaBlkRet7Kind(
				imap,
				alWrap((i + 1)),
				e,
				func() any { if ((xavA64GprWriteMask(ins) & 1) == 0) { return has7 }; return nil }(),
			)
		}
	}
}

// Scan `imap[j..lim]` backward for `(movz sr lo 0)` / `(movz sr lo 0) + (movk sr hi 1)` defining register `sr` with no
// intervening write to `sr` or call; returns the exact 48-bit constant or `-281474976710657`.
func xavA64SaFindK48(imap []any, j int64, lim int64, sr int64) int64 {
	if (j < lim) {
		return -281474976710657
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if (alEq(op, alSym("movz")) && alEqual(xavI1(ins), sr) && (xavI3(ins) <= 2)) {
			return alWrap(alShl(xavI2(ins), alWrap((xavI3(ins) * 16))))
		} else if (alEq(op, alSym("movk")) && alEqual(xavI1(ins), sr) && (xavI3(ins) <= 2) && (j > lim)) {
			p := alAt(imap, alWrap((j - 1)))
			if (alEq(alHead(p), alSym("movz")) && alEqual(xavI1(p), sr) && (xavI3(p) <= 2)) {
				lo := alWrap(alShl(xavI2(p), alWrap((xavI3(p) * 16))))
				hw := xavI3(ins)
				return ((lo & (alWrap(alShl(65535, alWrap((hw * 16)))) ^ 281474976710655)) | alWrap(alShl(xavI2(ins), alWrap((hw * 16)))))
			} else {
				return -281474976710657
			}
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			(!((xavA64GprWriteMask(ins) & xavA64RegBit(sr, nil)) == 0))) {
			return -281474976710657
		} else {
			return xavA64SaFindK48(imap, alWrap((j - 1)), lim, sr)
		}
	}
}

// Return 2 if block `b` traps on `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0.
// local
func xavA64SaT5PredBlkKind(imap []any, bmap []any, l2b map[any]any, b int64) int64 {
	br := alAt(bmap, b)
	s := alHead(br)
	e := alTail(br)
	i0 := alWrap((e - 1))
	if (i0 < alWrap((s + 2))) {
		return 0
	} else {
		b0 := alAt(imap, i0)
		p1 := alAt(imap, alWrap((i0 - 1)))
		p2 := alAt(imap, alWrap((i0 - 2)))
		if (alEq(alHead(b0), alSym("bcond")) &&
			alEqual(xavI1(b0), "ne") &&
			alEq(alHead(p1), alSym("cmp-i")) &&
			alEqual(xavI2(p1), 5) &&
			alEq(alHead(p2), alSym("and-bm")) &&
			alEqual(xavI1(p2), xavI1(p1)) &&
			alEqual(xavI2(p2), 0) &&
			alEqual(xavI3(p2), 0) &&
			alEqual(xavI4(p2), 2) &&
			alTruthy(xavA64SaNoX0WrP(imap, s, alWrap((i0 - 2))))) {
			k := xavLblKey(xavI2(b0))
			if alHas(l2b, k) {
				nbr := alAt(bmap, alGet(l2b, k))
				return xavA64SaBlkRet7Kind(imap, alHead(nbr), alTail(nbr), nil)
			} else {
				return 0
			}
		} else {
			return 0
		}
	}
}

// Return 2 if `cfg` unconditionally traps when `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0.
func xavA64SaT5PredKind(cfg []any) int64 {
	if ((!pairp(cfg)) || (nth(2, cfg) < 2)) {
		return 0
	} else {
		imap := nth(0, cfg)
		bmap := nth(1, cfg)
		l2b := nth(3, cfg)
		k0 := xavA64SaT5PredBlkKind(imap, bmap, l2b, 0)
		if (!(k0 == 0)) {
			return k0
		} else {
			br0 := alAt(bmap, 0)
			e0 := alTail(br0)
			l0 := alAt(imap, alWrap((e0 - 1)))
			if ((nth(2, cfg) >= 3) &&
				alEq(alHead(l0), alSym("bcond")) &&
				alEqual(xavI2(l0), "rt_sb_stack_err") &&
				alTruthy(xavA64SaNoX0WrP(imap, alHead(br0), e0))) {
				return xavA64SaT5PredBlkKind(imap, bmap, l2b, 1)
			} else {
				return 0
			}
		}
	}
}

// True when `imap[i..e)` contains no write to `x0` and no call.
// local
func xavA64SaNoX0WrP(imap []any, i int64, e int64) bool {
	if (i >= e) {
		return true
	} else {
		ins := alAt(imap, i)
		if (alEq(alHead(ins), alSym("bl")) ||
			alEq(alHead(ins), alSym("blr")) ||
			(!((xavA64GprWriteMask(ins) & 1) == 0))) {
			return nil
		} else {
			return xavA64SaNoX0WrP(imap, alWrap((i + 1)), e)
		}
	}
}

// Scan `imap[j..lim]` backward before `(bl pred)` to find the register `r` copied into `x0` (`mov-rr 0 r`) or from
// `x0` (`mov-rr r 0`) with no intervening write to `x0` or `r`, or `-1`.
func xavA64T5PredArgReg(imap []any, j int64, lim int64, wrM int64) int64 {
	if (j < lim) {
		return -1
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if (alEq(op, alSym("mov-rr")) &&
			alEqual(xavI1(ins), 0) &&
			alTruthy(fixnump(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) < 30) &&
			((wrM & xavBit(xavI2(ins))) == 0)) {
			return xavI2(ins)
		} else if (alEq(op, alSym("mov-rr")) &&
			alEqual(xavI2(ins), 0) &&
			alTruthy(fixnump(xavI1(ins))) &&
			(xavI1(ins) >= 0) &&
			(xavI1(ins) < 30) &&
			((wrM & xavBit(xavI1(ins))) == 0)) {
			return xavI1(ins)
		} else if (alEq(op, alSym("bl")) || alEq(op, alSym("blr")) || (!((xavA64GprWriteMask(ins) & 1) == 0))) {
			return -1
		} else {
			return xavA64T5PredArgReg(imap, alWrap((j - 1)), lim, (wrM | (xavA64GprWriteMask(ins) & 1073741823)))
		}
	}
}

// True when a stack load `ins` overlaps a stack word carrying `hi`-only static taint (`eslots` bit 16).
func xavA64LoadReadsHiP(ins []any, st []any) bool {
	op := alHead(ins)
	w := xavA64LoadWidth(op)
	if ((w == 0) || (alLen(alAt(st, 23)) == 0) || (xavA64DynIndex(ins) >= 0)) {
		return nil
	} else {
		b := func() any {
			if (alEq(op, alSym("ldp-off")) ||
				alEq(op, alSym("ldp-post")) ||
				alEq(op, alSym("ldp-d-off")) ||
				alEq(op, alSym("ldp-q-off"))) {
				return xavI3(ins)
			} else {
				return xavI2(ins)
			}
		}()
		isStk, boff := xavA64StkBaseOff(b, st)
		return (alTruthy(isStk) &&
			alTruthy(func() any {
				lo := alWrap((boff + xavA64LoadOff(ins)))
				return xavA64WordBitOverlapP(alAt(st, 23), lo, alWrap((lo + w)), 16)
			}()))
	}
}

// Fold the keys of word map `src` (one of `a`/`b`) into `acc` at a CFG join: a bit in `and-m` holds only when it holds
// on both edges (a missing key reads 0), every other bit when it holds on either edge; zero values are dropped. Each
// key's result depends on that key alone, so the unordered zero-allocation map-fold replaces a sorted key list.
func xavA64WordMerge(src XaiIntIntMap, a XaiIntIntMap, b XaiIntIntMap, andM int64, acc XaiIntIntMap) XaiIntIntMap {
	return alMapFold(func(m XaiIntIntMap, k int64, _v any) XaiIntIntMap {
		va := alMapGetOr(a, k, 0)
		vb := alMapGetOr(b, k, 0)
		v := (((va & vb) & andM) | ((va | vb) & (andM ^ 31)))
		if (v == 0) {
			if alHas(m, k) {
				return alNarrow[XaiIntIntMap](alDel(m, k))
			} else {
				return m
			}
		} else if (alMapGetOr(m, k, -1) == v) {
			return m
		} else {
			return alNarrow[XaiIntIntMap](alPut(m, k, v))
		}
	}, acc, src)
}

// Merge closure provenance at a CFG join: eligible registers and eligible stack words must hold on both edges, while a
// forged or static-address-tainted word on either edge stays so.
func xavA64EligMerge(a []any, b []any) (int64, XaiIntIntMap, XaiIntIntMap) {
	ea := alAt(a, 23)
	eb := alAt(b, 23)
	ta := alAt(a, 24)
	tb := alAt(b, 24)
	return (alAt(a, 22) & alAt(b, 22)), func() any { if alEq(ea, eb) { return ea }; return xavA64WordMerge(eb, ea, eb, 1, xavA64WordMerge(ea, ea, eb, 1, ea)) }(), func() any { if alEq(ta, tb) { return ta }; return xavA64WordMerge(tb, ta, tb, 16, xavA64WordMerge(ta, ta, tb, 16, ta)) }()
}

// Re-mark each 8-byte word in `[w, ehi)` overwritten by a store spanning `[elo, ehi)` (`m` has the overlapped keys
// removed, `old` is the map before the store, `dsa` whether the stored data is tainted): a whole word written by GPR
// `src` takes its eligibility and taint (preserving `hi`-only taint in bit 16 on `es-p` stack words), a whole FP/SIMD
// word only `dsa`, and a partial write keeps old taint + `dsa` + old stack-word bits 4,8,16.
func xavA64WordMarkLoop(ins []any, m XaiIntIntMap, old XaiIntIntMap, w int64, elo int64, ehi int64, em int64, saRaw int64, dsa bool, esP bool) XaiIntIntMap {
	if (w >= ehi) {
		return m
	} else {
		whole := ((elo <= w) && (ehi >= alWrap((w + 8))))
		src := func() any { if alTruthy(whole) { return xavA64WordSrc(ins, w, elo) }; return -1 }()
		fpw := alAnd(whole, func() any { return xavA64FpStoreOpP(alHead(ins)) })
		e := xavA64EligRegP(src, em)
		saLo := (saRaw & 1073741823)
		saHi := alShr(saRaw, 30)
		saAll := (saLo | saHi)
		sLo := func() any {
			if (src >= 0) {
				return ((src < 30) &&
					(!((func() any { if alTruthy(esP) { return saLo }; return saAll }() & xavBit(src)) == 0)))
			} else if alTruthy(fpw) {
				return dsa
			} else {
				return alOr(((alMapGetOr(old, w, 0) & 2) == 2), func() any { return dsa })
			}
		}()
		sHi := alAnd(
			esP,
			func() any {
				return func() any {
					if (src >= 0) {
						return ((src < 30) && (!((saHi & xavBit(src)) == 0)))
					} else if alTruthy(fpw) {
						return nil
					} else {
						return (!((alMapGetOr(old, w, 0) & 16) == 0))
					}
				}()
			},
		)
		v := ((func() any { if alEq(e, esP) { return 1 }; return 0 }() | (func() any { if alTruthy(sLo) { return 2 }; return 0 }() | func() any { if alTruthy(sHi) { return 16 }; return 0 }())) | func() any { if alTruthy(whole) { return 0 }; return (alMapGetOr(old, w, 0) & 12) }())
		return xavA64WordMarkLoop(
			ins,
			func() any { if (v == 0) { return m }; return alPut(m, w, v) }(),
			old,
			alWrap((w + 8)),
			elo,
			ehi,
			em,
			saRaw,
			dsa,
			esP,
		)
	}
}

// True when `op` stores an FP/SIMD register (its words are never eligible; their taint comes from `fsa-m`).
func xavA64FpStoreOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("stp-d-off"), alSym("stp-q-off"):
		return true
	default:
		return nil
	}
}

// Advance the eligible stack-slot set `eslots` and the forged TC-word set `tcf` across one store, call or sp change:
// stores re-mark every word they overlap (xav-a64-word-mark-loop), while a call (the callee's frame) and raising sp
// release the stack words below sp (xav-a64-del-below: no longer eligible, still tainted); a call with `csa` bit 40
// (`tc-out`) marks sentinel `-16` in `tcf` so subsequent reloads from TC extra-arg words stay static-address tainted.
func xavA64StepWords(ins []any, st []any, nsp int64, csa int64, tcoP bool) (XaiIntIntMap, XaiIntIntMap) {
	op := alHead(ins)
	es := alAt(st, 23)
	tcf := alAt(st, 24)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("cmp-i"), alSym("cmp-r"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldp-off"), alSym("lbl"), alSym("tst-bm"), alSym("and-bm"), alSym("cset"), alSym("movk"), alSym("ubfm"), alSym("sbfm"):
		if ((nsp > alAt(st, 0)) && (alLen(es) > 0)) {
			return xavA64DelBelow(es, nsp), tcf
		} else {
			return es, tcf
		}
	default:
		em := alAt(st, 22)
		isSt, base, lo, hi := xavA64StoreSpan(ins)
		isStk, boff := func() any { if alTruthy(isSt) { return xavA64StkBaseOff(base, st) }; return alValues(nil, 0) }()
		isTc, toff := func() any { if (alTruthy(isSt) && (!alTruthy(isStk))) { return xavA64TcBaseOff(base, alAt(st, 14)) }; return alValues(nil, 0) }()
		saRaw := alAt(st, 25)
		sa := ((saRaw & 1073741823) | alShr(saRaw, 30))
		dsa := func() any { if alTruthy(xavA64FpStoreOpP(op)) { return (!((alAt(st, 28) & (xavA64Vbit(xavI1(ins)) | func() any { if (alEq(op, alSym("stp-d-off")) || alEq(op, alSym("stp-q-off"))) { return xavA64Vbit(xavI2(ins)) }; return 0 }())) == 0)) }; return xavA64StoreDataSaP(ins, sa) }()
		es1 := func() any {
			if alTruthy(isStk) {
				elo := alWrap((boff + lo))
				ehi := alWrap((boff + hi))
				return xavA64WordMarkLoop(
					ins,
					xavA64DelOverlap(es, elo, ehi),
					es,
					(elo & -8),
					elo,
					ehi,
					em,
					saRaw,
					dsa,
					true,
				)
			} else {
				return es
			}
		}()
		tcf0 := func() any {
			if alTruthy(isTc) {
				elo := alWrap((toff + lo))
				ehi := alWrap((toff + hi))
				m0 := xavA64WordMarkLoop(
					ins,
					xavA64DelOverlap(tcf, elo, ehi),
					tcf,
					(elo & -8),
					elo,
					ehi,
					em,
					saRaw,
					dsa,
					nil,
				)
				if (alTruthy(tcoP) &&
					(!alTruthy(dsa)) &&
					(elo >= 512) &&
					(elo < 768) &&
					((elo & 7) == 0) &&
					(ehi == alWrap((elo + 8)))) {
					return alPut(m0, elo, (alMapGetOr(m0, elo, 0) | 16))
				} else {
					return m0
				}
			} else {
				return tcf
			}
		}()
		tcf1 := func() any { if ((alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) && (!((csa & 1099511627776) == 0))) { return alPut(xavA64TcfClrOvr(tcf0), -16, 2) }; return tcf0 }()
		lim := func() any {
			if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
				return alAt(st, 0)
			} else if (nsp > alAt(st, 0)) {
				return nsp
			} else {
				return 1
			}
		}()
		return func() any { if ((lim > 0) || (alLen(es1) == 0)) { return es1 }; return xavA64DelBelow(es1, lim) }(), tcf1
	}
}

// Accumulate return summary at `ret` from `(p0, p1, fp0, fp1, fph, tc, x0k, x0-nt5, x1-nt5)` for GPR lanes in `ret-m`
// into 8-vec `acc`; sets `gen` bit 41 (`may-t5`) / bit 42 (`x1-may-t5`) when `x0`/`x1` carries generated static taint
// not proven `(x & 7) != 5`.
func xavA64SaAccRet(p0 int64, p1 int64, fp0 int64, fp1 int64, fph int64, tc any, x0k int64, x0Nt5 bool, x1Nt5 bool, retM int64, acc []any) []any {
	gen0a := alAt(acc, 0)
	gen0b := func() any { if ((!((retM & 1) == 0)) && (!((p0 & 1024) == 0)) && (!alTruthy(x0Nt5))) { return (gen0a | 2199023255552) }; return gen0a }()
	gen0 := func() any { if ((!((retM & 2) == 0)) && (!((alShr(p0, 12) & 1024) == 0)) && (!alTruthy(x1Nt5))) { return (gen0b | 4398046511104) }; return gen0b }()
	g00 := alAt(acc, 1)
	g10 := alAt(acc, 2)
	f00 := alAt(acc, 3)
	f10 := alAt(acc, 4)
	meta0 := alAt(acc, 5)
	ek0 := alAt(acc, 6)
	tco := xavA64SaTcOut(tc)
	mvUsed := ((!((tco & 2048) == 0)) ||
		(!((p0 & 576601524159907840) == 0)) ||
		(!((p1 & 34368129024) == 0)) ||
		(!((fp0 & 576601524159907840) == 0)) ||
		(!((fp1 & 140771856484352) == 0)))
	tcr0 := func() any { if alTruthy(mvUsed) { return (alAt(acc, 7) | 4294967296) }; return alAt(acc, 7) }()
	ek1 := func() any { if ((!((retM & 2) == 0)) && (!((alShr(p0, 12) & 1024) == 0))) { return xavA64SaErrkJoin(ek0, x0k) }; return ek0 }()
	gn1, g01, g11 := func() any { if ((retM & 1) == 0) { return alValues(gen0, g00, g10) }; return xavA64SaAccGpr(0, (p0 & 4095), gen0, g00, g10) }()
	gn2, g02, g12 := func() any { if ((retM & 2) == 0) { return alValues(gn1, g01, g11) }; return xavA64SaAccGpr(1, (alShr(p0, 12) & 4095), gn1, g01, g11) }()
	gn3, g03, g13 := func() any { if ((retM & 4) == 0) { return alValues(gn2, g02, g12) }; return xavA64SaAccGpr(2, (alShr(p0, 24) & 4095), gn2, g02, g12) }()
	gn4, g04, g14 := func() any { if ((retM & 8) == 0) { return alValues(gn3, g03, g13) }; return xavA64SaAccGpr(3, (alShr(p0, 36) & 4095), gn3, g03, g13) }()
	gn5, g05, g15 := func() any { if ((retM & 16) == 0) { return alValues(gn4, g04, g14) }; return xavA64SaAccGpr(4, (alShr(p0, 48) & 4095), gn4, g04, g14) }()
	gn6, g06, g16 := func() any { if ((retM & 32) == 0) { return alValues(gn5, g05, g15) }; return xavA64SaAccGpr(5, (p1 & 4095), gn5, g05, g15) }()
	gn7, g07, g17 := func() any { if ((retM & 64) == 0) { return alValues(gn6, g06, g16) }; return xavA64SaAccGpr(6, (alShr(p1, 12) & 4095), gn6, g06, g16) }()
	gn8, g08, g18 := func() any { if ((retM & 128) == 0) { return alValues(gn7, g07, g17) }; return xavA64SaAccGpr(7, (alShr(p1, 24) & 4095), gn7, g07, g17) }()
	if ((fp0 == 0) && (fp1 == 0) && (fph == 0)) {
		gn18 := func() any { if ((tco & 1024) == 0) { return gn8 }; return (gn8 | 1099511627776) }()
		meta1 := func() any { if ((tco & 1023) == 0) { return meta0 }; return (meta0 | alWrap(alShl((tco & 1023), 10))) }()
		return []any{gn18, g08, g18, f00, f10, meta1, ek1, tcr0}
	} else {
		gn9, f01, f11 := xavA64SaAccFp(0, (fp0 & 4095), gn8, f00, f10)
		gn10, f02, f12 := xavA64SaAccFp(1, (alShr(fp0, 12) & 4095), gn9, f01, f11)
		gn11, f03, f13 := xavA64SaAccFp(2, (alShr(fp0, 24) & 4095), gn10, f02, f12)
		gn12, f04, f14 := xavA64SaAccFp(3, (alShr(fp0, 36) & 4095), gn11, f03, f13)
		gn13, f05, f15 := xavA64SaAccFp(4, (alShr(fp0, 48) & 4095), gn12, f04, f14)
		gn14, f06, f16 := xavA64SaAccFp(5, (fp1 & 4095), gn13, f05, f15)
		gn15, f07, f17 := xavA64SaAccFp(6, (alShr(fp1, 12) & 4095), gn14, f06, f16)
		gn16, f08, f18 := xavA64SaAccFp(7, (alShr(fp1, 24) & 4095), gn15, f07, f17)
		fg := (fph & 65535)
		fi := alShr(fph, 16)
		up := (alShr(fp1, 36) & 4095)
		gn17 := func() any { if ((!(fg == 0)) && (!((up & 1024) == 0))) { return (gn16 | alWrap(alShl(fg, 24))) }; return gn16 }()
		gn18 := func() any { if ((tco & 1024) == 0) { return gn17 }; return (gn17 | 1099511627776) }()
		fhiPt := (func() any { if (fg == 0) { return 0 }; return (up & 1023) }() | func() any { if (fi == 0) { return 0 }; return 256 }())
		fhiM := (func() any { if ((up & 1023) == 0) { return 0 }; return fg }() | fi)
		meta1 := (meta0 | (alWrap(alShl((tco & 1023), 10)) | (alWrap(alShl(fhiPt, 20)) | alWrap(alShl(fhiM, 30)))))
		return []any{gn18, g08, g18, f08, f18, meta1, ek1, tcr0}
	}
}

// Resolve summary `(values is-user sv rt-pm)` for direct target `tgt` (handling `rt_tail_guard`, `rt_*`, and arity-scoped
// `clo-gen`/`clo-stin`).
func xavA64SaResolveTgt(tgt any, sums map[any]any, cloGen int64, cloStin int64, cloAstin XaiIntIntMap, imap any, idx int64) (bool, any, int64) {
	ar := func() any {
		if (vecp(imap) && alEqual(tgt, "rt_call_clo")) {
			k := xavA64SaFindMovz(
				imap,
				alWrap((idx - 1)),
				func() any { if (alWrap((idx - 8)) > 0) { return alWrap((idx - 8)) }; return 0 }(),
				1,
			)
			if (k >= 0) {
				return k
			} else {
				return -1
			}
		} else if (vecp(imap) && alEqual(tgt, "rt_b_funcall")) {
			k := xavA64SaFindMovz(
				imap,
				alWrap((idx - 1)),
				func() any { if (alWrap((idx - 8)) > 0) { return alWrap((idx - 8)) }; return 0 }(),
				0,
			)
			if (k >= 1) {
				return alWrap((k - 1))
			} else {
				return -1
			}
		} else if (vecp(imap) && alEqual(tgt, "rt_tail_guard")) {
			return xavA64SaIndCallArity(
				imap,
				alWrap((idx - 1)),
				func() any { if (alWrap((idx - 16)) > 0) { return alWrap((idx - 16)) }; return 0 }(),
			)
		} else {
			return -1
		}
	}()
	cs := xavA64SaCstinFor(cloStin, cloAstin, ar)
	indSv := []any{
		cloGen,
		0,
		0,
		0,
		0,
		cs,
		-281474976710657,
		func() any { if ((cs & 512) == 0) { return 0 }; return 8589934591 }(),
	}
	if (!stringp(tgt)) {
		return nil, indSv, 0
	} else if (alEqual(tgt, "rt_call_clo") || alEqual(tgt, "rt_b_funcall") || alEqual(tgt, "rt_b_apply")) {
		return nil, indSv, 0
	} else if alEqual(tgt, "rt_tail_guard") {
		tg := func() any { if (vecp(imap) && (idx > 0)) { return xavA64BlkRegSrc(imap, alWrap((idx - 1)), 10, 256, true) }; return nil }()
		if stringp(tg) {
			if alTruthy(xavStrStartsWithP(tg, "rt_")) {
				if (alEqual(tg, "rt_call_clo") || alEqual(tg, "rt_b_funcall") || alEqual(tg, "rt_b_apply")) {
					return nil, indSv, 0
				} else {
					return nil, nil, xavA64RtSaPassMask(tg)
				}
			} else {
				return true, alMapGetOr(sums, tg, nil), 0
			}
		} else {
			return nil, indSv, 0
		}
	} else if alTruthy(xavStrStartsWithP(tgt, "rt_")) {
		return nil, nil, xavA64RtSaPassMask(tgt)
	} else {
		return true, alMapGetOr(sums, tgt, nil), 0
	}
}

// Pick the first register in `(0..7)` that carries a 48-bit constant on the side(s) required by `want-a`/`want-b` and
// differs from the other edge (when `both-p`, require both edges to hold distinct 48-bit constants).
// local
func xavA64DiscPickReg(ca XaiIntIntMap, cb XaiIntIntMap, r int64, wantA bool, wantB bool, bothP bool) (int64, bool, bool) {
	if (r > 7) {
		return -1, nil, nil
	} else {
		ha := alAnd(alHas(ca, r), func() any { return xavA64K48P(alGet(ca, r)) })
		hb := alAnd(alHas(cb, r), func() any { return xavA64K48P(alGet(cb, r)) })
		if (alTruthy(func() any {
				if alTruthy(bothP) {
					return alAnd(ha, func() any { return hb })
				} else {
					return alOr(
						alAnd(wantA, func() any { return ha }),
						func() any {
							return alAnd(wantB, func() any { return hb })
						},
					)
				}
			}()) &&
			(!(alTruthy(ha) && alTruthy(hb) && (alGet(ca, r) == alGet(cb, r))))) {
			return r, ha, hb
		} else {
			return xavA64DiscPickReg(ca, cb, alWrap((r + 1)), wantA, wantB, bothP)
		}
	}
}

// Remove all discriminant-correlation keys (`100..104`) from `consts` map `c`.
func xavA64DelDiscConsts(c XaiIntIntMap) XaiIntIntMap {
	c0 := func() any { if alHas(c, 100) { return alDel(c, 100) }; return c }()
	c1 := func() any { if alHas(c0, 101) { return alDel(c0, 101) }; return c0 }()
	c2 := func() any { if alHas(c1, 102) { return alDel(c1, 102) }; return c1 }()
	c3 := func() any { if alHas(c2, 103) { return alDel(c2, 103) }; return c2 }()
	if alHas(c3, 104) {
		return alNarrow[XaiIntIntMap](alDel(c3, 104))
	} else {
		return c3
	}
}

// Record or preserve diamond discriminant correlation `(100 -> k-err, 101 -> tgt, 102 -> dreg, optional 103 -> sw)` in
// `consts`: `tgt < 0` or `sw < 0` names a unique `eslots` word and `tgt > 0` names a 30-bit GPR `sa-m` mask whose taint
// holds only when `dreg == k-err`.
func xavA64MergeDiscConsts(c0 XaiIntIntMap, ca XaiIntIntMap, cb XaiIntIntMap, ea XaiIntIntMap, eb XaiIntIntMap, saa int64, sab int64) XaiIntIntMap {
	if ((alLen(ca) == 0) && (alLen(cb) == 0)) {
		return c0
	} else {
		c1 := xavA64DelDiscConsts(c0)
		saA := ((saa & 1073741823) | alShr(saa, 30))
		saB := ((sab & 1073741823) | alShr(sab, 30))
		ka := xavA64MergeDiscKeep(c1, ca, cb, eb, saB)
		kb := func() any { if (ka == nil) { return xavA64MergeDiscKeep(c1, cb, ca, ea, saA) }; return nil }()
		if (!(ka == nil)) {
			return ka
		} else if (!(kb == nil)) {
			return kb
		} else {
			wa := xavA64DiscUniqSlot(ea, eb)
			wb := xavA64DiscUniqSlot(eb, ea)
			ra := (saA & (saB ^ 1073741823))
			rb := (saB & (saA ^ 1073741823))
			needA := (((wa < 0) && (wb == 0)) || ((ra > 0) && (rb == 0)))
			needB := (((wb < 0) && (wa == 0)) || ((rb > 0) && (ra == 0)))
			if ((!alTruthy(needA)) && (!alTruthy(needB))) {
				return c1
			} else {
				dr0, ha0, hb0 := xavA64DiscPickReg(ca, cb, 0, needA, needB, true)
				dr, ha, hb := func() any { if (dr0 >= 0) { return alValues(dr0, ha0, hb0) }; return xavA64DiscPickReg(ca, cb, 0, needA, needB, nil) }()
				if (dr < 0) {
					return c1
				} else if (alTruthy(ha) && (wa < 0) && (wb == 0)) {
					return alNarrow[XaiIntIntMap](alPut(alPut(alPut(c1, 100, alGet(ca, dr)), 101, wa), 102, dr))
				} else if (alTruthy(hb) && (wb < 0) && (wa == 0)) {
					return alNarrow[XaiIntIntMap](alPut(alPut(alPut(c1, 100, alGet(cb, dr)), 101, wb), 102, dr))
				} else if (alTruthy(ha) && (ra > 0) && (rb == 0)) {
					return alNarrow[XaiIntIntMap](alPut(alPut(alPut(c1, 100, alGet(ca, dr)), 101, ra), 102, dr))
				} else if (alTruthy(hb) && (rb > 0) && (ra == 0)) {
					return alNarrow[XaiIntIntMap](alPut(alPut(alPut(c1, 100, alGet(cb, dr)), 101, rb), 102, dr))
				} else {
					return c1
				}
			}
		}
	}
}

// Invalidate `(100 -> k-err, 101 -> tgt, 102 -> dreg, 103 -> sw, 104 -> dmask)` in `consts` when all discriminant copies
// are written (tracking `mov-rr` copies of `dreg` in `104`), a tracked GPR in `tgt > 0` is written (preserving `mov-rr`/
// `csel` aliases and recording frame spills into `103`), or `sp`/a store invalidates `tgt < 0` or `103`.
func xavA64InvalDiscConsts(c XaiIntIntMap, ins []any, st []any, wmask int64, nsp int64) XaiIntIntMap {
	w := alGet(c, 101)
	dr := alMapGetOr(c, 102, 0)
	dm0 := alMapGetOr(c, 104, xavBit(dr))
	op := alHead(ins)
	mvOk := alAnd(
		alEq(op, alSym("mov-rr")),
		func() any {
			return alAnd(
				fixnump(xavI1(ins)),
				func() any {
					return alAnd(
						fixnump(xavI2(ins)),
						func() any {
							return ((xavI1(ins) >= 0) && (xavI1(ins) < 30) && (xavI2(ins) >= 0) && (xavI2(ins) < 30))
						},
					)
				},
			)
		},
	)
	dm := func() any { if (alTruthy(mvOk) && (!((dm0 & xavBit(xavI2(ins))) == 0))) { return (dm0 | xavBit(xavI1(ins))) }; return (dm0 & (wmask ^ 1073741823)) }()
	if (dm == 0) {
		return xavA64DelDiscConsts(c)
	} else {
		dr1 := func() any { if (!((dm & xavBit(dr)) == 0)) { return dr }; return xavA64FirstBit(dm, 0) }()
		c0a := func() any { if (dr1 == dr) { return c }; return alPut(c, 102, dr1) }()
		c0 := func() any {
			if (!(dm == xavBit(dr1))) {
				return alPut(c0a, 104, dm)
			} else if alHas(c0a, 104) {
				return alDel(c0a, 104)
			} else {
				return c0a
			}
		}()
		c1 := func() any {
			if (alHas(c0, 103) &&
				alTruthy(func() any {
					sw := alGet(c0, 103)
					return alOr(
						(nsp > sw),
						func() any {
							return func() any {
								isSt, base, lo, hi := xavA64StoreSpan(ins)
								return alAnd(
									isSt,
									func() any {
										return func() any {
											isStk, boff := xavA64StkBaseOff(base, st)
											return alAnd(
												isStk,
												func() any {
													return ((alWrap((boff + lo)) < alWrap((sw + 8))) && (alWrap((boff + hi)) > sw))
												},
											)
										}()
									},
								)
							}()
						},
					)
				}())) {
				return alDel(c0, 103)
			} else {
				return c0
			}
		}()
		c2 := func() any {
			if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) &&
				(w > 0) &&
				alTruthy(alAt(st, 1)) &&
				alEqual(xavI2(ins), 29) &&
				alTruthy(fixnump(xavI3(ins))) &&
				(xavI3(ins) < 0) &&
				alTruthy(fixnump(xavI1(ins))) &&
				(xavI1(ins) >= 0) &&
				(xavI1(ins) < 30) &&
				(!((w & xavBit(xavI1(ins))) == 0))) {
				return alPut(c1, 103, alWrap((alAt(st, 3) + xavI3(ins))))
			} else {
				return c1
			}
		}()
		if (alTruthy(mvOk) && (w > 0) && (!((w & xavBit(xavI2(ins))) == 0))) {
			return alNarrow[XaiIntIntMap](alPut(c2, 101, (w | xavBit(xavI1(ins)))))
		} else if (alEq(op, alSym("csel")) &&
			(w > 0) &&
			alTruthy(fixnump(xavI1(ins))) &&
			alTruthy(fixnump(xavI2(ins))) &&
			alTruthy(fixnump(xavI3(ins))) &&
			(xavI1(ins) >= 0) &&
			(xavI1(ins) < 30) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) < 30) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) < 30) &&
			alTruthy(func() any {
				sa := ((alAt(st, 25) & 1073741823) | alShr(alAt(st, 25), 30))
				return (((!((w & xavBit(xavI2(ins))) == 0)) && ((sa & xavBit(xavI3(ins))) == 0)) ||
					((!((w & xavBit(xavI3(ins))) == 0)) && ((sa & xavBit(xavI2(ins))) == 0)))
			}())) {
			return alNarrow[XaiIntIntMap](alPut(c2, 101, (w | xavBit(xavI1(ins)))))
		} else if (w > 0) {
			if ((wmask & w) == 0) {
				return c2
			} else {
				nw := (w & (wmask ^ 1073741823))
				if (nw > 0) {
					return alNarrow[XaiIntIntMap](alPut(c2, 101, nw))
				} else if alHas(c2, 103) {
					return alNarrow[XaiIntIntMap](alPut(alDel(c2, 103), 101, alGet(c2, 103)))
				} else {
					return xavA64DelDiscConsts(c2)
				}
			}
		} else if ((nsp > w) ||
			alTruthy(func() any {
				isSt, base, lo, hi := xavA64StoreSpan(ins)
				return alAnd(
					isSt,
					func() any {
						return func() any {
							isStk, boff := xavA64StkBaseOff(base, st)
							return alAnd(
								isStk,
								func() any {
									return ((alWrap((boff + lo)) < alWrap((w + 8))) && (alWrap((boff + hi)) > w))
								},
							)
						}()
					},
				)
			}())) {
			return xavA64DelDiscConsts(c2)
		} else {
			return c2
		}
	}
}

// Drop both `sa-m` halves for every register in `rm` and clear `eslots` bit 2 on `slot-w` (when `< 0`) on `st`.
func xavA64StDropSaMask(st []any, rm int64, slotW int64) []any {
	sa := alAt(st, 25)
	m := (rm & 1073741823)
	k := (m ^ 1073741823)
	ns := func() any { if ((sa == 0) || (m == 0)) { return sa }; return ((sa & k) | alWrap(alShl((alShr(sa, 30) & k), 30))) }()
	es := alAt(st, 23)
	ov := func() any { if (slotW < 0) { return alMapGetOr(es, slotW, 0) }; return 0 }()
	clrEs := (!((ov & 18) == 0))
	if ((ns == sa) && (!alTruthy(clrEs))) {
		return st
	} else {
		st1 := alPut(xavA64StClone(st), 25, ns)
		nv := (ov & 13)
		es1 := func() any { if alTruthy(clrEs) { return func() any { if (nv == 0) { return alDel(es, slotW) }; return alPut(es, slotW, nv) }() }; return es }()
		return alNarrow[[]any](alPut(st1, 23, es1))
	}
}

// Scan backwards from `j` down to `lim` for the last `(bl tgt)` before a `cmp-r 0 rc` branch without any intervening
// write to `x0` or `blr`; returns the `bl` index or -1.
// local
func xavA64SaDiscFindBl(imap []any, j int64, lim int64) int64 {
	if (j < lim) {
		return -1
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if alEq(op, alSym("bl")) {
			return j
		} else if (alEq(op, alSym("blr")) || (!((xavA64GprWriteMask(ins) & 1) == 0))) {
			return -1
		} else {
			return xavA64SaDiscFindBl(imap, alWrap((j - 1)), lim)
		}
	}
}

// Walk forward `imap[p..end)` after a discriminant-checked `(bl tgt)`, tracking `smask` (registers holding only `tgt`'s
// `x1` return lane or clean constants), `cmask` (clean constants), and optional `x29` spill offset `soff < 0`.
func xavA64SaDiscFwd(imap []any, p int64, end int64, smask int64, cmask int64, soff int64) (int64, int64) {
	if ((p >= end) || ((smask == 0) && (soff == 0))) {
		return smask, soff
	} else {
		ins := alAt(imap, p)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("movz"), alSym("movn"):
			d := xavI1(ins)
			b := func() any { if (alTruthy(fixnump(d)) && (d >= 0) && (d < 30)) { return xavBit(d) }; return 0 }()
			return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, (smask & (b ^ 1073741823)), (cmask | b), soff)
		case alSym("mov-rr"):
			d := xavI1(ins)
			sr := xavI2(ins)
			b := func() any { if (alTruthy(fixnump(d)) && (d >= 0) && (d < 30)) { return xavBit(d) }; return 0 }()
			sb := func() any { if (alTruthy(fixnump(sr)) && (sr >= 0) && (sr < 30)) { return xavBit(sr) }; return 0 }()
			k := (b ^ 1073741823)
			if (!((smask & sb) == 0)) {
				return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, (smask | b), (cmask & k), soff)
			} else if (!((cmask & sb) == 0)) {
				return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, (smask & k), (cmask | b), soff)
			} else {
				return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, (smask & k), (cmask & k), soff)
			}
		case alSym("csel"):
			d := xavI1(ins)
			a := xavI2(ins)
			c := xavI3(ins)
			b := func() any { if (alTruthy(fixnump(d)) && (d >= 0) && (d < 30)) { return xavBit(d) }; return 0 }()
			ab := func() any { if (alTruthy(fixnump(a)) && (a >= 0) && (a < 30)) { return xavBit(a) }; return 0 }()
			cb := func() any { if (alTruthy(fixnump(c)) && (c >= 0) && (c < 30)) { return xavBit(c) }; return 0 }()
			k := (b ^ 1073741823)
			as := (!((smask & ab) == 0))
			ac := (!((cmask & ab) == 0))
			cs := (!((smask & cb) == 0))
			cc := (!((cmask & cb) == 0))
			if ((alTruthy(as) && alTruthy(cs)) ||
				(alTruthy(as) && alTruthy(cc)) ||
				(alTruthy(cs) && alTruthy(ac))) {
				return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, (smask | b), (cmask & k), soff)
			} else if (alTruthy(ac) && alTruthy(cc)) {
				return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, (smask & k), (cmask | b), soff)
			} else {
				return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, (smask & k), (cmask & k), soff)
			}
		case alSym("stur-x"), alSym("str-x"):
			r := xavI1(ins)
			b := xavI2(ins)
			o := xavI3(ins)
			rb := func() any { if (alTruthy(fixnump(r)) && (r >= 0) && (r < 30)) { return xavBit(r) }; return 0 }()
			ns := func() any {
				if (alEqual(b, 29) && (o < 0) && (!((smask & rb) == 0))) {
					return o
				} else if (alEqual(b, 29) && (o == soff)) {
					return 0
				} else {
					return soff
				}
			}()
			return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, smask, cmask, ns)
		default:
			k := ((xavA64GprWriteMask(ins) & 1073741823) ^ 1073741823)
			return xavA64SaDiscFwd(imap, alWrap((p + 1)), end, (smask & k), (cmask & k), soff)
		}
	}
}

// When `imap[s..e)` ends in `(cmp-r 0 rc) (bcond "eq"/"ne" _)` testing `x0 == k-test` against either a diamond
// discriminant `(100 -> k-err, 101 -> w)` or a same-block `(bl tgt)` whose summary proves `x1` has generated static
// taint only at `x0 == k-err != k-test` (with bit 25 `x1-gen-only` set), return `(values reg-mask slot-w)` to clear.
func xavA64SaDiscClear(imap []any, s int64, i0 int64, st []any, sums map[any]any) (int64, int64) {
	if (i0 < alWrap((s + 2))) {
		return 0, 0
	} else {
		ins1 := alAt(imap, alWrap((i0 - 1)))
		if (!(alEq(alHead(ins1), alSym("cmp-r")))) {
			return 0, 0
		} else {
			a := xavI1(ins1)
			b := xavI2(ins1)
			consts := alAt(st, 13)
			dmDr := func() any { if (alHas(consts, 100) && alHas(consts, 101)) { return alMapGetOr(consts, 104, xavBit(alMapGetOr(consts, 102, 0))) }; return 0 }()
			aDr := alAnd(fixnump(a), func() any { return ((a >= 0) && (a < 30) && (!((dmDr & xavBit(a)) == 0))) })
			bDr := alAnd(fixnump(b), func() any { return ((b >= 0) && (b < 30) && (!((dmDr & xavBit(b)) == 0))) })
			rc := func() any {
				if alTruthy(aDr) {
					return b
				} else if alTruthy(bDr) {
					return a
				} else if alEqual(a, 0) {
					return b
				} else if alEqual(b, 0) {
					return a
				} else {
					return -1
				}
			}()
			if ((rc < 0) || (!(alHas(consts, rc))) || (!(alTruthy(xavA64K48P(alGet(consts, rc)))))) {
				return 0, 0
			} else {
				kTest := alGet(consts, rc)
				fromC := alAnd(
					alHas(consts, 100),
					func() any {
						return alAnd(
							alHas(consts, 101),
							func() any {
								return alAnd(
									alOr(aDr, func() any { return bDr }),
									func() any {
										return (!(alGet(consts, 100) == kTest))
									},
								)
							},
						)
					},
				)
				t1 := func() any { if alTruthy(fromC) { return alGet(consts, 101) }; return 0 }()
				rm0 := func() any { if (alTruthy(fromC) && (t1 > 0)) { return t1 }; return 0 }()
				so0 := func() any {
					if (alTruthy(fromC) && (t1 < 0)) {
						return t1
					} else if (alTruthy(fromC) && alHas(consts, 103)) {
						return alGet(consts, 103)
					} else {
						return 0
					}
				}()
				if ((alAt(st, 25) == 0) && (alLen(alAt(st, 23)) == 0)) {
					return 0, 0
				} else {
					lim := func() any { if (alWrap((i0 - 18)) > s) { return alWrap((i0 - 18)) }; return s }()
					bi := xavA64SaDiscFindBl(imap, alWrap((i0 - 2)), lim)
					tgt := func() any { if (bi >= 0) { return xavI1(alAt(imap, bi)) }; return nil }()
					sv := func() any { if stringp(tgt) { return alMapGetOr(sums, tgt, nil) }; return nil }()
					if (vecp(sv) &&
						(alLen(sv) >= 7) &&
						alTruthy(xavA64K48P(alAt(sv, 6))) &&
						(!(alAt(sv, 6) == kTest)) &&
						(!((alAt(st, 20) & 33554432) == 0))) {
						rm, soff := xavA64SaDiscFwd(imap, alWrap((bi + 1)), alWrap((i0 - 1)), 2, 0, 0)
						return (rm0 | rm), func() any { if (alTruthy(alAt(st, 1)) && (soff < 0)) { return alWrap((alAt(st, 3) + soff)) }; return so0 }()
					} else {
						return rm0, so0
					}
				}
			}
		}
	}
}

// If `imap[j]` (or `imap[j-2]` across a single `cmp-i`/`bcond` guard with no intervening write to `r` or `[x29+off]`)
// is `(ldur-x r 29 off)` / `(ldr-x r 29 off)` with `off < 0` and `st` is framed, drop `hi`-only taint (bit 16) -- or
// both bits (`18`) when `both-p` -- from the corresponding `eslots` word `fpo + off`.
func xavA64StDropSlotFromLd(st []any, imap []any, j int64, r int64, bothP bool) []any {
	if ((!(alTruthy(alAt(st, 1)))) || (j < 0) || (r < 0) || (r >= 30)) {
		return st
	} else {
		ins0 := alAt(imap, j)
		ins := func() any {
			if ((alEq(alHead(ins0), alSym("ldur-x")) || alEq(alHead(ins0), alSym("ldr-x"))) &&
				alEqual(xavI1(ins0), r) &&
				alEqual(xavI2(ins0), 29)) {
				return ins0
			} else if ((j >= 2) &&
				alEq(alHead(ins0), alSym("bcond")) &&
				alEq(alHead(alAt(imap, alWrap((j - 1)))), alSym("cmp-i"))) {
				return alAt(imap, alWrap((j - 2)))
			} else {
				return ins0
			}
		}()
		if ((alEq(alHead(ins), alSym("ldur-x")) || alEq(alHead(ins), alSym("ldr-x"))) &&
			alEqual(xavI1(ins), r) &&
			alEqual(xavI2(ins), 29) &&
			alTruthy(fixnump(xavI3(ins))) &&
			(xavI3(ins) < 0)) {
			w := alWrap((alAt(st, 3) + xavI3(ins)))
			es := alAt(st, 23)
			ov := alMapGetOr(es, w, 0)
			clr := func() any { if alTruthy(bothP) { return 18 }; return 16 }()
			if ((ov & clr) == 0) {
				return st
			} else {
				nv := (ov & (clr ^ 31))
				return alNarrow[[]any](alPut(xavA64StClone(st), 23, func() any { if (nv == 0) { return alDel(es, w) }; return alPut(es, w, nv) }()))
			}
		} else {
			return st
		}
	}
}

// Drop each spilled `4000+off` consts marker whose `x29` word `[off, off + 8)` store `ins` may overwrite (any span on a
// stack base, every key on a frame pointer of unknown offset), skipping in O(1) when no `4000` spill sentinel is present.
func xavA64ConstsSlotInval(c XaiIntIntMap, ins []any, st []any) XaiIntIntMap {
	if (!(alHas(c, 4000))) {
		return c
	} else {
		isSt, base, lo, hi := xavA64StoreSpan(ins)
		if (!alTruthy(isSt)) {
			return c
		} else {
			isStk, boff := xavA64StkBaseOff(base, st)
			fpo := alAt(st, 3)
			alo := alWrap((boff + lo))
			ahi := alWrap((boff + hi))
			all := alAnd(
				(!alTruthy(isStk)),
				func() any {
					return alAnd((base < 31), func() any { return xavA64FramePtrRegP(base, st) })
				},
			)
			if ((!alTruthy(isStk)) && (!alTruthy(all))) {
				return c
			} else {
				return alMapFold(func(m XaiIntIntMap, k int64, _v any) XaiIntIntMap {
					if ((k >= 3000) &&
						(k < 4000) &&
						(alTruthy(all) ||
							((alWrap((fpo + alWrap((k - 4000)))) < ahi) && (alWrap((fpo + alWrap((k - 3992)))) > alo)))) {
						return alNarrow[XaiIntIntMap](alDel(m, k))
					} else {
						return m
					}
				}, c, c)
			}
		}
	}
}

// Track MV `:ok`/`:err` discriminant keys (`100..101`) and `rt_alloc_clo` exact target markers after `bl`, `cset`
// unsigned-bound flags (`5000`), static-closure markers on `adr-lbl-add`, and `4000+off` frame spills/reloads.
func xavA64StepConstsExtra(op AlSym, ins []any, st []any, ctx []any, csa int64, nconsts1 XaiIntIntMap, idx int64) XaiIntIntMap {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("bl"):
		if (alEqual(xavI1(ins), "rt_alloc_clo") && (idx > 0) && vecp(alAt(ctx, 3))) {
			cl := xavA64BlkRegSrc(alAt(ctx, 3), alWrap((idx - 1)), 0, 256, true)
			if (stringp(cl) && alHas(alAt(ctx, 2), cl)) {
				sv := alMapGetOr(alAt(alAt(ctx, 9), 0), cl, nil)
				sm := func() any { if (sv == nil) { return 0 }; return (alAt(sv, 5) & 1023) }()
				return alNarrow[XaiIntIntMap](alPut(nconsts1, 0, alWrap((-281474976711000 - sm))))
			} else {
				return nconsts1
			}
		} else if (stringp(xavI1(ins)) && (!((csa & 2199023255552) == 0))) {
			sv := alMapGetOr(alAt(alAt(ctx, 9), 0), xavI1(ins), nil)
			if (vecp(sv) && (alLen(sv) >= 7) && alTruthy(xavA64K48P(alAt(sv, 6)))) {
				return alNarrow[XaiIntIntMap](alPut(alPut(xavA64DelDiscConsts(nconsts1), 100, alAt(sv, 6)), 101, 2))
			} else {
				return nconsts1
			}
		} else {
			return nconsts1
		}
	case alSym("csel"):
		return xavA64CselDiscConsts(ins, st, ctx, nconsts1, idx)
	case alSym("cset"):
		d := xavI1(ins)
		cc := xavI2(ins)
		if (alTruthy(fixnump(d)) &&
			(d >= 0) &&
			(d < 30) &&
			(alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) &&
			(idx > 0) &&
			vecp(alAt(ctx, 3))) {
			p1 := alAt(alAt(ctx, 3), alWrap((idx - 1)))
			if (alEq(alHead(p1), alSym("cmp-i")) &&
				alTruthy(fixnump(xavI1(p1))) &&
				(xavI1(p1) >= 0) &&
				(xavI1(p1) < 30) &&
				(!(xavI1(p1) == d)) &&
				alTruthy(fixnump(xavI2(p1))) &&
				(xavI2(p1) >= 1) &&
				(xavI2(p1) < 4096)) {
				return alNarrow[XaiIntIntMap](alPut(alPut(nconsts1, alWrap((5000 + d)), (alWrap(alShl(xavI1(p1), 12)) | xavI2(p1))), 5030, 1))
			} else {
				return nconsts1
			}
		} else {
			return nconsts1
		}
	case alSym("stur-x"), alSym("str-x"):
		if ((alLen(alAt(st, 13)) > 0) &&
			alEqual(xavI2(ins), 29) &&
			alTruthy(fixnump(xavI3(ins))) &&
			(xavI3(ins) < 0) &&
			(xavI3(ins) >= -1000) &&
			alTruthy(fixnump(xavI1(ins))) &&
			(xavI1(ins) >= 0) &&
			(xavI1(ins) < 30)) {
			k := alWrap((4000 + xavI3(ins)))
			v := alMapGetOr(alAt(st, 13), xavI1(ins), 0)
			if alTruthy(xavA64RoMarkP(v)) {
				return alNarrow[XaiIntIntMap](alPut(alPut(nconsts1, k, v), 4000, 1))
			} else if alHas(nconsts1, k) {
				return alNarrow[XaiIntIntMap](alDel(nconsts1, k))
			} else {
				return nconsts1
			}
		} else {
			return nconsts1
		}
	case alSym("ldur-x"), alSym("ldr-x"):
		if (alHas(nconsts1, 4000) &&
			alEqual(xavI2(ins), 29) &&
			alTruthy(fixnump(xavI3(ins))) &&
			(xavI3(ins) < 0) &&
			(xavI3(ins) >= -1000) &&
			alTruthy(fixnump(xavI1(ins))) &&
			(xavI1(ins) >= 0) &&
			(xavI1(ins) < 30) &&
			alHas(nconsts1, alWrap((4000 + xavI3(ins))))) {
			return alNarrow[XaiIntIntMap](alPut(nconsts1, xavI1(ins), alGet(nconsts1, alWrap((4000 + xavI3(ins))))))
		} else {
			return nconsts1
		}
	case alSym("stp-off"):
		if ((alLen(alAt(st, 13)) > 0) &&
			alEqual(xavI3(ins), 29) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI4(ins) < 0) &&
			(xavI4(ins) >= -125)) {
			o1 := alWrap((8 * xavI4(ins)))
			o2 := alWrap((o1 + 8))
			k1 := alWrap((4000 + o1))
			k2 := alWrap((4000 + o2))
			r1 := xavI1(ins)
			r2 := xavI2(ins)
			v1 := func() any { if (alTruthy(fixnump(r1)) && (r1 >= 0) && (r1 < 30)) { return alMapGetOr(alAt(st, 13), r1, 0) }; return 0 }()
			v2 := func() any { if (alTruthy(fixnump(r2)) && (r2 >= 0) && (r2 < 30)) { return alMapGetOr(alAt(st, 13), r2, 0) }; return 0 }()
			m1 := func() any {
				if alTruthy(xavA64RoMarkP(v1)) {
					return alPut(alPut(nconsts1, k1, v1), 4000, 1)
				} else if alHas(nconsts1, k1) {
					return alDel(nconsts1, k1)
				} else {
					return nconsts1
				}
			}()
			if alTruthy(xavA64RoMarkP(v2)) {
				return alNarrow[XaiIntIntMap](alPut(alPut(m1, k2, v2), 4000, 1))
			} else if alHas(m1, k2) {
				return alNarrow[XaiIntIntMap](alDel(m1, k2))
			} else {
				return m1
			}
		} else {
			return nconsts1
		}
	case alSym("ldp-off"):
		if ((alLen(nconsts1) > 0) &&
			alEqual(xavI3(ins), 29) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI4(ins) < 0) &&
			(xavI4(ins) >= -125)) {
			o1 := alWrap((8 * xavI4(ins)))
			o2 := alWrap((o1 + 8))
			k1 := alWrap((4000 + o1))
			k2 := alWrap((4000 + o2))
			r1 := xavI1(ins)
			r2 := xavI2(ins)
			m1 := func() any { if (alTruthy(fixnump(r1)) && (r1 >= 0) && (r1 < 30) && alHas(nconsts1, k1)) { return alPut(nconsts1, r1, alGet(nconsts1, k1)) }; return nconsts1 }()
			if (alTruthy(fixnump(r2)) && (r2 >= 0) && (r2 < 30) && alHas(m1, k2)) {
				return alNarrow[XaiIntIntMap](alPut(m1, r2, alGet(m1, k2)))
			} else {
				return m1
			}
		} else {
			return nconsts1
		}
	case alSym("adr-lbl-add"):
		if (alEqual(xavI3(ins), 4) &&
			alTruthy(fixnump(xavI1(ins))) &&
			(xavI1(ins) >= 0) &&
			(xavI1(ins) < 30) &&
			stringp(xavI2(ins)) &&
			alTruthy(xavScloLblP(xavI2(ins)))) {
			ls := xavScloCodeLbls(xavI2(ins))
			fe := alAt(ctx, 5)
			sums := alAt(alAt(ctx, 9), 0)
			ok := alAnd(
				pairp(ls),
				func() any {
					return xavListFold(
						func(a bool, f string) bool {
							return (alTruthy(a) || alHas(fe, f))
						},
						nil,
						ls,
					)
				},
			)
			if (!alTruthy(ok)) {
				return nconsts1
			} else {
				sm := xavListFold(
					func(m int64, f string) int64 {
						sv := alMapGetOr(sums, f, nil)
						if (sv == nil) {
							return m
						} else {
							return (m | (alAt(sv, 5) & 1023))
						}
					},
					0,
					ls,
				)
				return alNarrow[XaiIntIntMap](alPut(nconsts1, xavI1(ins), alWrap((-281474976711000 - sm))))
			}
		} else {
			return nconsts1
		}
	default:
		return nconsts1
	}
}

// Insert block id `b` into ascending deduplicated list `q` (O(1) on 1-2 element diamond frontiers, zero HAMT overhead).
func xavA64SaInsBlk(b int64, q []any) []any {
	if (q == nil) {
		return []any{b}
	} else if (b == alHead(q)) {
		return q
	} else if (b < alHead(q)) {
		return alCons(b, q)
	} else {
		return alCons(alHead(q), xavA64SaInsBlk(b, alTail(q)))
	}
}

// Test whether GPR `r` (`0..28`) has its unboxed `nt5` bit (bits `30..58` of `tcm`) set.
func xavA64TcmNt5P(tcm int64, r int64) bool {
	return ((r >= 0) && (r < 29) && (!((alShr(tcm, 30) & xavBit(r)) == 0)))
}

// Set or clear GPR `r`'s `nt5` bit (`30+r`) in packed `tcm` without altering low 30 TC-derived bits.
func xavA64TcmSetNt5(tcm int64, r int64, on bool) int64 {
	if ((r < 0) || (r >= 29)) {
		return tcm
	} else {
		b := alWrap(alShl(1, alWrap((30 + r))))
		if alTruthy(on) {
			return (tcm | b)
		} else {
			return (tcm & (b ^ 576460752303423487))
		}
	}
}

// Compute 5-bit non-zero lane mask of a 60-bit packed 5x12-bit provenance word `w` in O(1) without loops.
// local
func xavA64P5Nz(w int64) int64 {
	if (w == 0) {
		return 0
	} else {
		return (func() any { if ((w & 4095) == 0) { return 0 }; return 1 }() | (func() any { if ((w & 16773120) == 0) { return 0 }; return 2 }() | (func() any { if ((w & 68702699520) == 0) { return 0 }; return 4 }() | (func() any { if ((w & 281406257233920) == 0) { return 0 }; return 8 }() | func() any { if ((w & 1152640029630136320) == 0) { return 0 }; return 16 }()))))
	}
}

// Compute 29-bit mask of GPRs `0..28` with non-zero provenance in packed summary state `sv` in O(1).
// local
func xavA64SaNz29(sv []any, _r int64, _acc int64) int64 {
	return (xavA64P5Nz(alAt(sv, 0)) | (alWrap(alShl(xavA64P5Nz(alAt(sv, 1)), 5)) | (alWrap(alShl(xavA64P5Nz(alAt(sv, 2)), 10)) | (alWrap(alShl(xavA64P5Nz(alAt(sv, 3)), 15)) | (alWrap(alShl(xavA64P5Nz(alAt(sv, 4)), 20)) | alWrap(alShl((xavA64P5Nz(alAt(sv, 5)) & 15), 25)))))))
}

// Join packed `tcm` (`bits 0..29` = OR of TC-derived GPRs; `bits 30..58` = `nt5` intersection with clean-reg vacuity).
func xavA64TcmJoin(ov []any, sv []any) int64 {
	ta := alAt(ov, 10)
	tb := alAt(sv, 10)
	tlo := ((ta & 1073741823) | (tb & 1073741823))
	na := alShr(ta, 30)
	nb := alShr(tb, 30)
	if (na == nb) {
		return (tlo | alWrap(alShl(na, 30)))
	} else {
		nza := xavA64SaNz29(ov, 0, 0)
		nzb := xavA64SaNz29(sv, 0, 0)
		nj := ((na | (nza ^ 536870911)) & (nb | (nzb ^ 536870911)))
		return (tlo | alWrap(alShl(nj, 30)))
	}
}

// Update `sp-off` across `movk d imm hw` (maintaining 48-bit `x1` constant in key `390`).
func xavA64SaMovkSpoff(ins []any, d any, spOff any) any {
	so0 := func() any { if (spOff == nil) { return nil }; return xavA64SpoffDel(spOff, d) }()
	if (alEqual(d, 1) && (!(spOff == nil)) && alHas(spOff, 390) && (xavI3(ins) <= 2)) {
		ok := alGet(spOff, 390)
		hw := xavI3(ins)
		lo := (ok & 281474976710655)
		nk := ((lo & (alWrap(alShl(65535, alWrap((hw * 16)))) ^ 281474976710655)) | alWrap(alShl(xavI2(ins), alWrap((hw * 16)))))
		return alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), 390, nk)
	} else {
		return so0
	}
}

// Compute updated `nt5` bit for `d` on a 2-source ALU/csel op (preserving `nt5` on `csel` when both operands are clean
// or `nt5`), returning updated packed `tcm`.
func xavA64SaCselTcm(op AlSym, d int64, s1 any, s2 any, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64, nt int64) int64 {
	on := alAnd(
		alEq(op, alSym("csel")),
		func() any {
			return alAnd(
				alOr(
					(xavA64PGet(s1, p0, p1, p2, p3, p4, p5) == 0),
					func() any {
						return alAnd(fixnump(s1), func() any { return xavA64TcmNt5P(nt, s1) })
					},
				),
				func() any {
					return alOr(
						(xavA64PGet(s2, p0, p1, p2, p3, p4, p5) == 0),
						func() any {
							return alAnd(fixnump(s2), func() any { return xavA64TcmNt5P(nt, s2) })
						},
					)
				},
			)
		},
	)
	return xavA64TcmSetNt5(nt, d, on)
}

// Update `tcm` across a 1-source ALU op (`mov-rr`, `and-bm`, `add-i`, etc.), preserving low TC bits and high `nt5` bits.
func xavA64SaAlu1Tcm(op AlSym, ins []any, d int64, sr any, v int64, isBm bool, tcm int64) int64 {
	db := xavBit(d)
	k := (db ^ 2147483647)
	sb := func() any { if (alTruthy(fixnump(sr)) && (sr >= 0) && (sr < 31)) { return xavBit(sr) }; return 0 }()
	nt0 := (((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664)))
	nt1 := func() any { if ((!(((tcm & 1073741823) & sb) == 0)) && (!alTruthy(isBm))) { return (nt0 | db) }; return nt0 }()
	return xavA64TcmSetNt5(
		nt1,
		d,
		alOr(
			alAnd(
				alEq(op, alSym("mov-rr")),
				func() any {
					return alAnd(fixnump(sr), func() any { return xavA64TcmNt5P(tcm, sr) })
				},
			),
			func() any {
				return ((alEq(op, alSym("and-bm")) && alEqual(xavI3(ins), 61) && alEqual(xavI4(ins), 60)) || (v == 0))
			},
		),
	)
}

// Refine `sp-off` after a 1-source ALU op: record 48-bit `x1` constant on `mov-rr 1 sr`.
func xavA64SaAlu1Spoff(op AlSym, imap []any, i int64, d any, sr any, so1a any) any {
	if (alEq(op, alSym("mov-rr")) && alEqual(d, 1) && alTruthy(fixnump(sr)) && (sr >= 0) && (sr < 30)) {
		k1 := xavA64SaFindK48(
			imap,
			alWrap((i - 1)),
			func() any { if (alWrap((i - 12)) > 0) { return alWrap((i - 12)) }; return 0 }(),
			sr,
		)
		if alTruthy(xavA64K48P(k1)) {
			return alPut(func() any { if (so1a == nil) { return map[any]any{} }; return so1a }(), 390, k1)
		} else {
			return so1a
		}
	} else {
		return so1a
	}
}

// Advance the AArch64 unwritten stack byte set (state slot 32, entry-SP-relative ascending disjoint ranges via `xav-us-*`):
// lowering sp adds newly allocated bytes as unwritten, raising sp drops freed bytes, `stp-pre` writes `[nsp, nsp+16)`
// (except the frame-record and catch-top spills, which stay protected separately) and any own-frame store cuts its span.
func xavA64StepUs(ins []any, st []any, nsp int64) any {
	op := alHead(ins)
	oldSp := alAt(st, 0)
	u0 := alAt(st, 32)
	if (alEq(op, alSym("stp-pre")) && (xavI3(ins) == 31)) {
		u1 := func() any { if (alWrap((nsp + 16)) < oldSp) { return xavUsAdd(u0, alWrap((nsp + 16)), oldSp, nil) }; return u0 }()
		if (alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) ||
			alEqual(ins, []any{alSym("stp-pre"), 9, 30, 31, -2})) {
			return u1
		} else {
			return xavUsCut(u1, nsp, alWrap((nsp + 16)))
		}
	} else if (nsp < oldSp) {
		return xavUsAdd(u0, nsp, oldSp, nil)
	} else if (nsp > oldSp) {
		return xavUsDropBelow(u0, nsp)
	} else if (u0 == nil) {
		return nil
	} else {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("stur-x"), alSym("str-x"), alSym("stur-d"), alSym("str-d"), alSym("stur-w"), alSym("str-w"), alSym("stur-s"), alSym("str-s"), alSym("stur-h"), alSym("str-h"), alSym("stur-b"), alSym("str-b"), alSym("stur-q"), alSym("str-q"), alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"):
			_, base, lo, hi := xavA64StoreSpan(ins)
			isStk, boff := xavA64StkBaseOff(base, st)
			if alTruthy(isStk) {
				return xavUsCut(u0, alWrap((boff + lo)), alWrap((boff + hi)))
			} else {
				return u0
			}
		default:
			return u0
		}
	}
}

// Update `sp-off` across `ldp-off r1 r2 29 off` for spilled `4000+off` (`xstr_*` / `xba_dfk_*`) markers.
func xavA64SaLdpSpoff(op AlSym, ins []any, so0 any, spOff any) any {
	if (alEq(op, alSym("ldp-off")) &&
		(!(spOff == nil)) &&
		alEqual(xavI3(ins), 29) &&
		alTruthy(fixnump(xavI4(ins))) &&
		(xavI4(ins) < 0) &&
		(xavI4(ins) >= -125)) {
		o1 := alWrap((8 * xavI4(ins)))
		o2 := alWrap((o1 + 8))
		k1 := alWrap((4000 + o1))
		k2 := alWrap((4000 + o2))
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		s1 := func() any { if (alTruthy(fixnump(r1)) && (r1 >= 0) && (r1 < 30) && alHas(spOff, k1)) { return alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), alWrap((300 + r1)), alGet(spOff, k1)) }; return so0 }()
		if (alTruthy(fixnump(r2)) && (r2 >= 0) && (r2 < 30) && alHas(spOff, k2)) {
			return alPut(func() any { if (s1 == nil) { return map[any]any{} }; return s1 }(), alWrap((300 + r2)), alGet(spOff, k2))
		} else {
			return s1
		}
	} else {
		return so0
	}
}

// Update `(values sp-off spm tcm)` across a single-register load `(ldur-x/ldr-x/...)` into `d` from `(b, off)`,
// preserving `100+d` alias slots (only when `has-wr`), `4000+off` `xstr_*` spills, and `380` `may-t5 == 0` spills.
func xavA64SaLdSpoff(op AlSym, ins []any, d int64, off int64, spOff any, spm1a int64, tcm1a int64, hasWr bool) (any, int64, int64) {
	isX := ((alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) && alEqual(xavI2(ins), 29))
	so0 := func() any { if (spOff == nil) { return nil }; return xavA64SpoffDel(spOff, d) }()
	so1a := func() any { if (alTruthy(hasWr) && alTruthy(isX) && (d < 19) && (off < 0)) { return alPut(func() any { if (so0 == nil) { return map[any]any{} }; return so0 }(), alWrap((100 + d)), off) }; return so0 }()
	so1 := func() any {
		if (alTruthy(isX) &&
			(off < 0) &&
			(off >= -1000) &&
			(!(spOff == nil)) &&
			alHas(spOff, alWrap((4000 + off)))) {
			return alPut(func() any { if (so1a == nil) { return map[any]any{} }; return so1a }(), alWrap((300 + d)), alGet(spOff, alWrap((4000 + off))))
		} else {
			return so1a
		}
	}()
	hit380 := alAnd(
		isX,
		func() any {
			return ((!(spOff == nil)) && alHas(spOff, 380) && (off == alGet(spOff, 380)))
		},
	)
	tcm1 := xavA64TcmSetNt5(tcm1a, d, hit380)
	spm1 := func() any {
		if (alTruthy(hit380) && (d == 0)) {
			return (spm1a | 8796093022208)
		} else if (alTruthy(hit380) && (d == 1)) {
			return (spm1a | 17592186044416)
		} else {
			return spm1a
		}
	}()
	return so1, spm1, tcm1
}

// Update `tcm[30..58]` across `(ldp-off/ldp-post r1 r2 b imm)`, clearing overwritten `r1`/`r2` bits and restoring `380`.
func xavA64SaLdpTcm(op AlSym, r1 int64, r2 int64, b int64, off int64, spOff any, tcm0 int64) int64 {
	t1 := xavA64TcmSetNt5(xavA64TcmSetNt5(tcm0, r1, nil), r2, nil)
	if (alEq(op, alSym("ldp-off")) && alEqual(b, 29) && (!(spOff == nil)) && alHas(spOff, 380)) {
		if (alGet(spOff, 380) == off) {
			return xavA64TcmSetNt5(t1, r1, true)
		} else if (alGet(spOff, 380) == alWrap((off + 8))) {
			return xavA64TcmSetNt5(t1, r2, true)
		} else {
			return t1
		}
	} else {
		return t1
	}
}

// Scan backward from `j` down to `s` (stopping at any label, call, or write to `x1`) to find a spill `(stur-x 1 29 off)`
// matching `off < 0` so a `:ok`/`:err` MV-discriminant clearing `x1` also clears its spilled frame copy.
func xavA64SaFindX1Spill(imap []any, s int64, j int64) int64 {
	if (j < s) {
		return 0
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) &&
			alEqual(xavI1(ins), 1) &&
			alEqual(xavI2(ins), 29) &&
			alTruthy(fixnump(xavI3(ins))) &&
			(xavI3(ins) < 0)) {
			return xavI3(ins)
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("ret"))) {
			return 0
		} else if (!((xavA64GprWriteMask(ins) & 2) == 0)) {
			return 0
		} else {
			return xavA64SaFindX1Spill(imap, s, alWrap((j - 1)))
		}
	}
}

// Apply callee summary `sv` (returns, FP, TC-out, store sinks) to caller's provenance state, or runtime field-reader mask
// `rt-pm`; when `staged-p` holds (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`), GPR args come from `sp-staged`.
func xavA64SaCallEffect(sv any, rtPm int64, p0 int64, p1 int64, fp0 int64, fp1 int64, fph int64, tc any, stagedP bool, spStaged int64, tcProbe int64) (int64, int64, int64, int64, int64, any, int64, int64) {
	d815 := (fp1 & 1152640029630136320)
	if (!(rtPm == 0)) {
		return xavA64SaApplyDep(rtPm, p0, p1, 0, 0), 0, 0, d815, 0, tc, 0, 0
	} else if (sv == nil) {
		return 0, 0, 0, d815, 0, tc, 0, 0
	} else {
		afp := xavA64FpCallerUnion(fp0, fp1, fph)
		trRaw := func() any { if (alLen(sv) >= 8) { return alAt(sv, 7) }; return 8589934591 }()
		tcrd := ((trRaw & 8589934591) | alWrap(alShl((alShr(trRaw, 51) & 255), 51)))
		tsink := xavA64SaTsinkMask(trRaw)
		atc, ptcr := xavA64SaTcArgFor(tc, tcrd, 0, 0, tcProbe)
		atcSt, _ := func() any { if (tsink == tcrd) { return alValues(atc, ptcr) }; return xavA64SaTcArgFor(tc, tsink, 0, 0, tcProbe) }()
		gen := alAt(sv, 0)
		g0 := alAt(sv, 1)
		g1 := alAt(sv, 2)
		f0 := alAt(sv, 3)
		f1 := alAt(sv, 4)
		meta := alAt(sv, 5)
		r0 := (func() any { if ((gen & 1) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((g0 & 1023), p0, p1, afp, atc))
		r1 := (func() any { if ((gen & 2) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(g0, 10) & 1023), p0, p1, afp, atc))
		r2 := (func() any { if ((gen & 4) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(g0, 20) & 1023), p0, p1, afp, atc))
		r3 := (func() any { if ((gen & 8) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(g0, 30) & 1023), p0, p1, afp, atc))
		r4 := (func() any { if ((gen & 16) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((g1 & 1023), p0, p1, afp, atc))
		r5 := (func() any { if ((gen & 32) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(g1, 10) & 1023), p0, p1, afp, atc))
		r6 := (func() any { if ((gen & 64) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(g1, 20) & 1023), p0, p1, afp, atc))
		r7 := (func() any { if ((gen & 128) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(g1, 30) & 1023), p0, p1, afp, atc))
		np0 := (r0 | (alWrap(alShl(r1, 12)) | (alWrap(alShl(r2, 24)) | (alWrap(alShl(r3, 36)) | alWrap(alShl(r4, 48))))))
		np1 := (r5 | (alWrap(alShl(r6, 12)) | alWrap(alShl(r7, 24))))
		d0 := (func() any { if ((gen & 256) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((f0 & 1023), p0, p1, afp, atc))
		d1 := (func() any { if ((gen & 512) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(f0, 10) & 1023), p0, p1, afp, atc))
		d2 := (func() any { if ((gen & 1024) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(f0, 20) & 1023), p0, p1, afp, atc))
		d3 := (func() any { if ((gen & 2048) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(f0, 30) & 1023), p0, p1, afp, atc))
		d4 := (func() any { if ((gen & 4096) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((f1 & 1023), p0, p1, afp, atc))
		d5 := (func() any { if ((gen & 8192) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(f1, 10) & 1023), p0, p1, afp, atc))
		d6 := (func() any { if ((gen & 16384) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(f1, 20) & 1023), p0, p1, afp, atc))
		d7 := (func() any { if ((gen & 32768) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(f1, 30) & 1023), p0, p1, afp, atc))
		nfp0 := (d0 | (alWrap(alShl(d1, 12)) | (alWrap(alShl(d2, 24)) | (alWrap(alShl(d3, 36)) | alWrap(alShl(d4, 48))))))
		fhiG := (alShr(gen, 24) & 65535)
		fhiM := (alShr(meta, 30) & 65535)
		fhiP := xavA64SaApplyDep((alShr(meta, 20) & 1023), p0, p1, afp, atc)
		fhiV := (func() any { if (fhiG == 0) { return 0 }; return 1024 }() | fhiP)
		nfph := (fhiG | func() any { if (fhiP == 0) { return 0 }; return fhiM }())
		nfp1 := (d5 | (alWrap(alShl(d6, 12)) | (alWrap(alShl(d7, 24)) | (alWrap(alShl(fhiV, 36)) | d815))))
		tcv := (func() any { if ((gen & 1099511627776) == 0) { return 0 }; return 1024 }() | xavA64SaApplyDep((alShr(meta, 10) & 1023), p0, p1, afp, atc))
		ntc := xavA64SaTcOrUnk(tc, tcv)
		m10 := (meta & 1023)
		nstin0 := func() any { if alTruthy(stagedP) { return (spStaged | xavA64SaApplyDep((m10 & 768), 0, 0, afp, atcSt)) }; return xavA64SaApplyDep(m10, p0, p1, afp, atcSt) }()
		nstin := ((nstin0 & 1023) | func() any { if ((nstin0 & 2048) == 0) { return 0 }; return 512 }())
		ptcr1 := func() any { if ((nstin0 & 2048) == 0) { return ptcr }; return (ptcr | 4294967296) }()
		return np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr1
	}
}

// Remove `r` (its literal marker `300+r`, upper bound `500+r`, `cset` flag `5000`, and any `100+r` / `100+k -> r` alias)
// from `sp-off`.
func xavA64SpoffDel(so any, r int64) any {
	if (so == nil) {
		return nil
	} else {
		s0a := func() any { if alHas(so, alWrap((300 + r))) { return alDel(so, alWrap((300 + r))) }; return so }()
		s0b0 := func() any { if alHas(s0a, alWrap((500 + r))) { return alDel(s0a, alWrap((500 + r))) }; return s0a }()
		s0b1 := func() any {
			if (!(alHas(s0b0, 5030))) {
				return s0b0
			} else {
				return alMapFold(func(m map[any]any, k int64, v int64) map[any]any {
					if ((k >= 5000) && (k < 5030) && ((r == alWrap((k - 5000))) || (r == (alShr(v, 12) & 31)))) {
						return alNarrow[map[any]any](alDel(m, k))
					} else {
						return m
					}
				}, s0b0, s0b0)
			}
		}()
		s0b := func() any { if (r == 1) { return func() any { if alHas(s0b1, 390) { return alDel(s0b1, 390) }; return s0b1 }() }; return s0b1 }()
		s0c := func() any {
			if (alHas(s0b, 391) && alHas(s0b, 392)) {
				rm := alGet(s0b, 392)
				rb := xavBit(r)
				if (r == alMapGetOr(s0b, 393, 1)) {
					return alDel(alDel(func() any { if alHas(s0b, 393) { return alDel(s0b, 393) }; return s0b }(), 391), 392)
				} else if (!((rm & rb) == 0)) {
					rm1 := (rm & (rb ^ 1073741823))
					if (rm1 == 0) {
						return alDel(alDel(func() any { if alHas(s0b, 393) { return alDel(s0b, 393) }; return s0b }(), 391), 392)
					} else {
						return alPut(s0b, 392, rm1)
					}
				} else {
					return s0b
				}
			} else {
				return s0b
			}
		}()
		s1 := func() any { if alHas(s0c, r) { return alDel(s0c, r) }; return s0c }()
		s2 := func() any { if ((r < 19) && alHas(s1, alWrap((100 + r)))) { return alDel(s1, alWrap((100 + r))) }; return s1 }()
		s3 := func() any { if (r == 0) { return alDel(func() any { if alHas(s2, 200) { return alDel(s2, 200) }; return s2 }(), 201) }; return s2 }()
		s4 := func() any {
			if ((r >= 19) && (r <= 25)) {
				return alMapFold(func(m map[any]any, k int64, v int64) map[any]any {
					if ((k >= 100) && (k < 119) && (v == r)) {
						return alNarrow[map[any]any](alDel(m, k))
					} else {
						return m
					}
				}, s3, s3)
			} else {
				return s3
			}
		}()
		if (alLen(s4) == 0) {
			return nil
		} else {
			return s4
		}
	}
}

// Drop `sp-off` alias keys (`100..200`) and spilled-marker keys (`3000..3999`, encoding `4000+off`) whose `x29` word
// overlaps `[lo, hi)` (or every such key when `drop-all` is set for an unknown-offset frame alias).
func xavA64SpoffInvalSlot(so any, lo int64, hi int64, dropAll bool) any {
	if (so == nil) {
		return nil
	} else {
		s1 := alMapFold(func(m map[any]any, k int64, v int64) map[any]any {
			if ((k >= 3000) &&
				(k < 4000) &&
				(alTruthy(dropAll) || ((alWrap((k - 4000)) < hi) && (alWrap((k - 3992)) > lo)))) {
				return alNarrow[map[any]any](alDel(m, k))
			} else if ((k >= 100) &&
				(k < 210) &&
				(v < 0) &&
				(alTruthy(dropAll) || ((v < hi) && (alWrap((v + 8)) > lo)))) {
				return alNarrow[map[any]any](alDel(m, k))
			} else {
				return m
			}
		}, so, so)
		if (alLen(s1) == 0) {
			return nil
		} else {
			return s1
		}
	}
}

// Remove all registers in 30-bit mask `wm` (and caller-saved `100..118`/`200` on calls) from `sp-off`.
func xavA64SpoffDelMask(so any, wm int64) any {
	if ((so == nil) || (wm == 0)) {
		return so
	} else {
		r := xavA64FirstBit(wm, 0)
		return xavA64SpoffDelMask(xavA64SpoffDel(so, r), (wm & alWrap((wm - 1))))
	}
}

// Join two `sp-off` maps: exact agreement on offsets/markers and `max` on `500..529` unsigned upper bounds.
func xavA64SpoffJoin(a any, b any) any {
	if alEq(a, b) {
		return a
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else {
		m := alMapFold(func(acc map[any]any, k int64, v int64) map[any]any {
			if (!(alHas(b, k))) {
				return acc
			} else {
				vb := alGet(b, k)
				if (vb == v) {
					return alNarrow[map[any]any](alPut(acc, k, v))
				} else if ((k >= 500) && (k < 530) && (v < 2147483648) && (vb < 2147483648)) {
					return alNarrow[map[any]any](alPut(acc, k, func() any { if (v > vb) { return v }; return vb }()))
				} else {
					return acc
				}
			}
		}, map[any]any{}, a)
		if (alLen(m) == 0) {
			return nil
		} else {
			return m
		}
	}
}

// Extract the effective TC store-sink mask from summary slot `tr` (using probed `tsink[0..7]` when bit 41 is set,
// probed `tsink[8..15]` when bit 50 is set, preserving high slot count `hi-n` in bits 51..58, and falling back otherwise).
func xavA64SaTsinkMask(tr int64) int64 {
	lo := func() any { if (!((tr & 2199023255552) == 0)) { return (alShr(tr, 33) & 255) }; return (tr & 255) }()
	hi := func() any { if (!((tr & 1125899906842624) == 0)) { return alWrap(alShl((alShr(tr, 42) & 255), 8)) }; return (tr & 65280) }()
	hn := alWrap(alShl((alShr(tr, 51) & 255), 51))
	return (lo | (hi | (hn | (tr & 8589869056))))
}

// Update `sp-off` across generic `stp-off` frame-slot spills for `380` (`may-t5 == 0` slot), only recording `380` when
// the spilled register actually carries `gen` (bit 10) AND `nt5` in `tcm`.
func xavA64SaGenericSpoff(op AlSym, ins []any, spOff any, tcm int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64) any {
	if (alEq(op, alSym("stp-off")) &&
		alEqual(xavI3(ins), 29) &&
		alTruthy(fixnump(xavI4(ins))) &&
		(xavI4(ins) < 0)) {
		o1 := alWrap((8 * xavI4(ins)))
		o2 := alWrap((o1 + 8))
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		k2 := alAnd(
			fixnump(r2),
			func() any {
				return alAnd(
					xavA64TcmNt5P(tcm, r2),
					func() any {
						return (!((xavA64PGet(r2, p0, p1, p2, p3, p4, p5) & 1024) == 0))
					},
				)
			},
		)
		k1 := alAnd(
			fixnump(r1),
			func() any {
				return alAnd(
					xavA64TcmNt5P(tcm, r1),
					func() any {
						return (!((xavA64PGet(r1, p0, p1, p2, p3, p4, p5) & 1024) == 0))
					},
				)
			},
		)
		if alTruthy(k2) {
			return alPut(func() any { if (spOff == nil) { return map[any]any{} }; return spOff }(), 380, o2)
		} else if alTruthy(k1) {
			return alPut(func() any { if (spOff == nil) { return map[any]any{} }; return spOff }(), 380, o1)
		} else if ((!(spOff == nil)) &&
			alHas(spOff, 380) &&
			((alGet(spOff, 380) == o1) || (alGet(spOff, 380) == o2))) {
			return alDel(spOff, 380)
		} else {
			return spOff
		}
	} else {
		return spOff
	}
}

// When `eq-p` holds after `(cmp-i r k)` with `0 <= r < 30` and `0 <= k < 4096`, `r` equals small integer `k` and cannot
// hold any static label or pointer: clear `r`'s provenance and set `tcm`'s unboxed `nt5` bit `30+r`.
func xavA64SaEqSmallClear(st []any, imap []any, s int64, i0 int64, eqP bool) []any {
	if ((!alTruthy(eqP)) || (i0 < alWrap((s + 1)))) {
		return st
	} else {
		p1 := alAt(imap, alWrap((i0 - 1)))
		if (alEq(alHead(p1), alSym("cmp-i")) &&
			alTruthy(fixnump(xavI1(p1))) &&
			(xavI1(p1) >= 0) &&
			(xavI1(p1) < 30) &&
			alTruthy(fixnump(xavI2(p1))) &&
			(xavI2(p1) >= 0) &&
			(xavI2(p1) < 4096)) {
			r := xavI1(p1)
			if ((xavA64PGet(r, alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 3), alAt(st, 4), alAt(st, 5)) == 0) &&
				alTruthy(xavA64TcmNt5P(alAt(st, 10), r))) {
				return st
			} else {
				q0, q1, q2, q3, q4, q5 := xavA64PSet(r, 0, alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 3), alAt(st, 4), alAt(st, 5))
				return []any{
					q0,
					q1,
					q2,
					q3,
					q4,
					q5,
					alAt(st, 6),
					alAt(st, 7),
					alAt(st, 8),
					alAt(st, 9),
					xavA64TcmSetNt5(alAt(st, 10), r, true),
					alAt(st, 11),
					alAt(st, 12),
					alAt(st, 13),
					alAt(st, 14),
					alAt(st, 15),
					alAt(st, 16),
				}
			}
		} else {
			return st
		}
	}
}

// Check whether every caller GPR `0..7` carrying `gen` (bit 10) into callee `dep0` (`0..1023`) has `nt5` set in `tcm`
// (and neither FP nor TC `gen` enters `dep0`), so a callee with `may-t15 == 0` preserves `may-t15 == 0` on its result.
func xavA64SaInNt5P(dep0 int64, p0 int64, p1 int64, fp0 int64, fp1 int64, fph int64, tc any, tcm int64) bool {
	if (((!((dep0 & 256) == 0)) && (!((xavA64FpCallerUnion(fp0, fp1, fph) & 1024) == 0))) ||
		((!((dep0 & 512) == 0)) && (!((xavA64SaTcOut(tc) & 1024) == 0)))) {
		return nil
	} else {
		d8 := (dep0 & 255)
		nm := alShr(tcm, 30)
		if (d8 == 0) {
			return true
		} else {
			return ((((d8 & 1) == 0) || ((p0 & 1024) == 0) || (!((nm & 1) == 0))) &&
				(((d8 & 2) == 0) || ((alShr(p0, 12) & 1024) == 0) || (!((nm & 2) == 0))) &&
				(((d8 & 4) == 0) || ((alShr(p0, 24) & 1024) == 0) || (!((nm & 4) == 0))) &&
				(((d8 & 8) == 0) || ((alShr(p0, 36) & 1024) == 0) || (!((nm & 8) == 0))) &&
				(((d8 & 16) == 0) || ((alShr(p0, 48) & 1024) == 0) || (!((nm & 16) == 0))) &&
				(((d8 & 32) == 0) || ((p1 & 1024) == 0) || (!((nm & 32) == 0))) &&
				(((d8 & 64) == 0) || ((alShr(p1, 12) & 1024) == 0) || (!((nm & 64) == 0))) &&
				(((d8 & 128) == 0) || ((alShr(p1, 24) & 1024) == 0) || (!((nm & 128) == 0))))
		}
	}
}

// Compute 30-bit mask of GPRs `0..29` whose bit 10 (`gen`) is set in packed summary state `sv`.
// local
func xavA64SaGen30(sv []any, r int64, acc int64) int64 {
	if (r >= 30) {
		return acc
	} else {
		v := xavA64PGet(r, alAt(sv, 0), alAt(sv, 1), alAt(sv, 2), alAt(sv, 3), alAt(sv, 4), alAt(sv, 5))
		return xavA64SaGen30(
			sv,
			alWrap((r + 1)),
			func() any { if ((v & 1024) == 0) { return acc }; return (acc | xavBit(r)) }(),
		)
	}
}

// Compute preserved `392` mask for `(k, rm, dr)` from one side against the other side's `(g-oth, h0-oth, x0-oth, h1-oth, x1-oth, p1-oth, so-oth)`.
// local
func xavA64SaX1dKeep(k int64, rm int64, dr int64, gOth int64, h0Oth bool, x0Oth int64, h1Oth bool, p1Oth bool, soOth any) int64 {
	if alTruthy(func() any {
		if (dr == 0) {
			return alAnd(h0Oth, func() any { return (x0Oth == k) })
		} else {
			return alAnd(
				(dr == 1),
				func() any {
					return alAnd(h1Oth, func() any { return (alGet(soOth, 390) == k) })
				},
			)
		}
	}()) {
		return rm
	} else if (alTruthy(p1Oth) && (alGet(soOth, 391) == k) && (alMapGetOr(soOth, 393, 1) == dr)) {
		return (rm & (alGet(soOth, 392) | (gOth ^ 1073741823)))
	} else {
		return (rm & (gOth ^ 1073741823))
	}
}

// Preserve or create `x0`/`x1`-discriminant diamond correlation `(391 -> k-err, 392 -> gen-rm, 393 -> dreg)` in
// `sp-off` across a summary CFG join of `ov` and `sv` (`soj` = key-wise join; a triple whose `393` disagreed is dropped).
func xavA64SaMergeX1d(soj any, soa any, sob any, ov []any, sv []any) any {
	so0 := func() any {
		if ((!(soj == nil)) && alHas(soj, 392) && (!(alHas(soj, 393)))) {
			m := alDel(func() any { if alHas(soj, 391) { return alDel(soj, 391) }; return soj }(), 392)
			if (alLen(m) == 0) {
				return nil
			} else {
				return m
			}
		} else {
			return soj
		}
	}()
	h0a := xavA64K48P(alAt(ov, 16))
	h0b := xavA64K48P(alAt(sv, 16))
	h1a := ((!(soa == nil)) && alHas(soa, 390))
	h1b := ((!(sob == nil)) && alHas(sob, 390))
	p1a := ((!(soa == nil)) && alHas(soa, 391) && alHas(soa, 392))
	p1b := ((!(sob == nil)) && alHas(sob, 391) && alHas(sob, 392))
	if ((!(alTruthy(h0a) ||
			alTruthy(h0b) ||
			alTruthy(h1a) ||
			alTruthy(h1b) ||
			alTruthy(p1a) ||
			alTruthy(p1b))) ||
		(alTruthy(h0a) && alTruthy(h0b) && (alAt(ov, 16) == alAt(sv, 16)))) {
		return so0
	} else {
		ga := xavA64SaGen30(ov, 0, 0)
		gb := xavA64SaGen30(sv, 0, 0)
		ra := (ga & (gb ^ 1073741823))
		rb := (gb & (ga ^ 1073741823))
		ka := func() any {
			if alTruthy(p1a) {
				k := alGet(soa, 391)
				dr := alMapGetOr(soa, 393, 1)
				rm := func() any { if ((dr == 0) && alTruthy(h0a) && (alAt(ov, 16) == k)) { return (alGet(soa, 392) | ga) }; return alGet(soa, 392) }()
				return xavA64SaX1dKeep(k, rm, dr, gb, h0b, alAt(sv, 16), h1b, p1b, sob)
			} else {
				return 0
			}
		}()
		kb := func() any {
			if (alTruthy(p1b) && (ka == 0)) {
				k := alGet(sob, 391)
				dr := alMapGetOr(sob, 393, 1)
				rm := func() any { if ((dr == 0) && alTruthy(h0b) && (alAt(sv, 16) == k)) { return (alGet(sob, 392) | gb) }; return alGet(sob, 392) }()
				return xavA64SaX1dKeep(k, rm, dr, ga, h0a, alAt(ov, 16), h1a, p1a, soa)
			} else {
				return 0
			}
		}()
		base := func() any { if (so0 == nil) { return map[any]any{} }; return so0 }()
		if (ka > 0) {
			return alPut(alPut(alPut(base, 391, alGet(soa, 391)), 392, ka), 393, alMapGetOr(soa, 393, 1))
		} else if (kb > 0) {
			return alPut(alPut(alPut(base, 391, alGet(sob, 391)), 392, kb), 393, alMapGetOr(sob, 393, 1))
		} else if (alTruthy(h0a) && (ra > 0) && ((!alTruthy(h0b)) || (rb == 0) || (!((ra & 2) == 0)))) {
			return alPut(alPut(alPut(base, 391, alAt(ov, 16)), 392, ra), 393, 0)
		} else if (alTruthy(h0b) && (rb > 0)) {
			return alPut(alPut(alPut(base, 391, alAt(sv, 16)), 392, rb), 393, 0)
		} else if (alTruthy(h0a) && (ra > 0)) {
			return alPut(alPut(alPut(base, 391, alAt(ov, 16)), 392, ra), 393, 0)
		} else if (alTruthy(h1a) && (ra > 0) && (rb == 0)) {
			return alPut(alPut(alPut(base, 391, alGet(soa, 390)), 392, ra), 393, 1)
		} else if (alTruthy(h1b) && (rb > 0) && (ra == 0)) {
			return alPut(alPut(alPut(base, 391, alGet(sob, 390)), 392, rb), 393, 1)
		} else {
			return so0
		}
	}
}

// Drop ONLY the high half (`clo-gen`, bits 30..59) of `sa-m` for register `r` (0..29) on `st`, keeping low `sa-m` intact.
func xavA64StDropHi(st []any, r int64) []any {
	if ((r < 0) || (r >= 30)) {
		return st
	} else {
		sa := alAt(st, 25)
		b := xavBit(alWrap((r + 30)))
		if ((sa & b) == 0) {
			return st
		} else {
			return alNarrow[[]any](alPut(xavA64StClone(st), 25, (sa & (b ^ 1152921504606846975))))
		}
	}
}

// When `imap[s..i0]` ends in `(and-bm t r 0 2) (cmp-i t k) (bcond "eq"/"ne" _)` testing `(r & 7) == k`, return
// `(values r k)`; else `(values -1 -1)`.
// Scan backward up to 4 instructions from `j` (stopping at any label, call, or write to `tr`/`src`) to find
// `(and-bm tr src 0 2)` feeding `(cmp-i tr k) (bcond ...)`.
// local
func xavA64FindTagAnd(imap []any, s int64, j int64, tr int64, rem int64) int64 {
	if ((j < s) || (rem < 0)) {
		return -1
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if (alEq(op, alSym("and-bm")) &&
			alEqual(xavI1(ins), tr) &&
			alEqual(xavI3(ins), 0) &&
			alEqual(xavI4(ins), 2) &&
			alTruthy(fixnump(xavI2(ins)))) {
			return xavI2(ins)
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("ret"))) {
			return -1
		} else if (!((xavA64GprWriteMask(ins) & xavBit(tr)) == 0)) {
			return -1
		} else {
			sr := xavA64FindTagAnd(imap, s, alWrap((j - 1)), tr, alWrap((rem - 1)))
			if ((sr >= 0) && ((xavA64GprWriteMask(ins) & xavBit(sr)) == 0)) {
				return sr
			} else {
				return -1
			}
		}
	}
}

// If `(at imap i0)` is a `bcond` preceded by `(cmp-i tr k)` whose `tr` comes from `(and-bm tr src 0 2)` within 4
// straight-line instructions (allowing fallthrough `bcond` with no intervening `lbl`, call, or write to `tr`/`src`),
// return `(values src k)`, else `(values -1 -1)`.
func xavA64TagTestInfo(imap []any, s int64, i0 int64) (int64, int64) {
	if (i0 < alWrap((s + 1))) {
		return -1, -1
	} else {
		p1 := alAt(imap, alWrap((i0 - 1)))
		if (alEq(alHead(p1), alSym("cmp-i")) &&
			alTruthy(fixnump(xavI1(p1))) &&
			(xavI1(p1) >= 0) &&
			(xavI1(p1) < 30) &&
			alTruthy(fixnump(xavI2(p1)))) {
			sr := xavA64FindTagAnd(imap, 0, alWrap((i0 - 2)), xavI1(p1), 4)
			if (sr >= 0) {
				return sr, xavI2(p1)
			} else {
				return -1, -1
			}
		} else {
			return -1, -1
		}
	}
}

// Per-register `sa-m` (both halves) reload transfer for `ldp-off` / `ldp-post` so taint on one 8-byte stack/TC word
// never smears onto its pair neighbor and `eslots` bit 16 restores into `hi` half.
func xavA64StepSaLdp(ins []any, st []any, sa0 int64, sa int64, hi0 int64, hi int64, w30 int64) int64 {
	op := alHead(ins)
	b := xavI3(ins)
	bb := func() any { if ((b >= 0) && (b < 30)) { return xavBit(b) }; return 0 }()
	nhiB := func() any { if (!((bb & hi) == 0)) { return (hi0 | w30) }; return hi0 }()
	if (!((bb & sa) == 0)) {
		return ((sa0 | w30) | alWrap(alShl(nhiB, 30)))
	} else {
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		m1 := func() any { if ((r1 >= 0) && (r1 < 30)) { return xavBit(r1) }; return 0 }()
		m2 := func() any { if ((r2 >= 0) && (r2 < 30)) { return xavBit(r2) }; return 0 }()
		off := func() any { if alEq(op, alSym("ldp-off")) { return alWrap((8 * xavI4(ins))) }; return 0 }()
		isStk, boff := xavA64StkBaseOff(b, st)
		if alTruthy(isStk) {
			lo := alWrap((boff + off))
			es := alAt(st, 23)
			s1 := alOr(
				(lo < alAt(st, 0)),
				func() any {
					return xavA64WordBitOverlapP(es, lo, alWrap((lo + 8)), 2)
				},
			)
			s2 := alOr(
				(alWrap((lo + 8)) < alAt(st, 0)),
				func() any {
					return xavA64WordBitOverlapP(es, alWrap((lo + 8)), alWrap((lo + 16)), 2)
				},
			)
			h1 := xavA64WordBitOverlapP(es, lo, alWrap((lo + 8)), 16)
			h2 := xavA64WordBitOverlapP(es, alWrap((lo + 8)), alWrap((lo + 16)), 16)
			return ((sa0 | (func() any { if alTruthy(s1) { return m1 }; return 0 }() | func() any { if alTruthy(s2) { return m2 }; return 0 }())) | alWrap(alShl((nhiB | (func() any { if alTruthy(h1) { return m1 }; return 0 }() | func() any { if alTruthy(h2) { return m2 }; return 0 }())), 30)))
		} else {
			isTc, toff := xavA64TcBaseOff(b, alAt(st, 14))
			if alTruthy(isTc) {
				lo := alWrap((toff + off))
				tcf := alAt(st, 24)
				sent := alHas(tcf, -16)
				s1 := alOr(
					xavA64WordBitOverlapP(tcf, lo, alWrap((lo + 8)), 2),
					func() any {
						return alAnd(sent, func() any { return xavA64TcWrOverlapP(lo, alWrap((lo + 8))) })
					},
				)
				s2 := alOr(
					xavA64WordBitOverlapP(tcf, alWrap((lo + 8)), alWrap((lo + 16)), 2),
					func() any {
						return alAnd(sent, func() any { return xavA64TcWrOverlapP(alWrap((lo + 8)), alWrap((lo + 16))) })
					},
				)
				return ((sa0 | (func() any { if alTruthy(s1) { return m1 }; return 0 }() | func() any { if alTruthy(s2) { return m2 }; return 0 }())) | alWrap(alShl(nhiB, 30)))
			} else {
				return (sa0 | alWrap(alShl(nhiB, 30)))
			}
		}
	}
}

// Evaluate a precomputed 6-element summary `sv` at a call site with caller's 10-bit `sa` input mask `in10` in O(1),
// returning packed 41-bit `(g-ret-8 | (f-ret-32 << 8) | (tc-out << 40))`.
// local
func xavA64SaEvalSum(sv []any, in10 int64) int64 {
	gen := alAt(sv, 0)
	if (in10 == 0) {
		return gen
	} else {
		g0 := alAt(sv, 1)
		g1 := alAt(sv, 2)
		f0 := alAt(sv, 3)
		f1 := alAt(sv, 4)
		meta := alAt(sv, 5)
		gr := (func() any { if (((g0 & 1023) & in10) == 0) { return 0 }; return 1 }() | (func() any { if (((alShr(g0, 10) & 1023) & in10) == 0) { return 0 }; return 2 }() | (func() any { if (((alShr(g0, 20) & 1023) & in10) == 0) { return 0 }; return 4 }() | (func() any { if (((alShr(g0, 30) & 1023) & in10) == 0) { return 0 }; return 8 }() | (func() any { if (((g1 & 1023) & in10) == 0) { return 0 }; return 16 }() | (func() any { if (((alShr(g1, 10) & 1023) & in10) == 0) { return 0 }; return 32 }() | (func() any { if (((alShr(g1, 20) & 1023) & in10) == 0) { return 0 }; return 64 }() | func() any { if (((alShr(g1, 30) & 1023) & in10) == 0) { return 0 }; return 128 }())))))))
		fr0 := (func() any { if (((f0 & 1023) & in10) == 0) { return 0 }; return 1 }() | (func() any { if (((alShr(f0, 10) & 1023) & in10) == 0) { return 0 }; return 2 }() | (func() any { if (((alShr(f0, 20) & 1023) & in10) == 0) { return 0 }; return 4 }() | (func() any { if (((alShr(f0, 30) & 1023) & in10) == 0) { return 0 }; return 8 }() | (func() any { if (((f1 & 1023) & in10) == 0) { return 0 }; return 16 }() | (func() any { if (((alShr(f1, 10) & 1023) & in10) == 0) { return 0 }; return 32 }() | (func() any { if (((alShr(f1, 20) & 1023) & in10) == 0) { return 0 }; return 64 }() | func() any { if (((alShr(f1, 30) & 1023) & in10) == 0) { return 0 }; return 128 }())))))))
		fhi := func() any { if (((alShr(meta, 20) & 1023) & in10) == 0) { return 0 }; return alWrap(alShl((alShr(meta, 30) & 65535), 16)) }()
		tco := func() any { if (((alShr(meta, 10) & 1023) & in10) == 0) { return 0 }; return 1099511627776 }()
		return (gen | (gr | (alWrap(alShl((fr0 | fhi), 8)) | tco)))
	}
}

