// [Alien pure view (go) | 93 fns, 0 structs | 45 effectful]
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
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
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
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

// Tests whether a dereferenced scrutinee matches a parsed `switch` / `h.case` key descriptor.
func xaireMatchSwKeyP(v any, kdesc XaaeAnyList) bool {
	ktag := alHead(kdesc)
	if alEq(ktag, alSym("k-int")) {
		nv := xaireUnwrapStrictInt(v)
		return (numberp(nv) && (nv == nth(1, kdesc)))
	} else if alEq(ktag, alSym("k-sym")) {
		return ((!(v == nil)) && (!(alEq(v, true))) && symbolp(v) && alEqual(alStr(v), nth(1, kdesc)))
	} else if alEq(ktag, alSym("k-str")) {
		return (stringp(v) && alEqual(v, nth(1, kdesc)))
	} else if alEq(ktag, alSym("k-nil")) {
		return (v == nil)
	} else if alEq(ktag, alSym("k-t")) {
		return alEq(v, true)
	} else {
		return nil
	}
}

// Scans `switch` / `h.case` arms in order, returning the first matching target block or trailing default `blk-ref`.
func xaireMatchCaseArms(v any, arms XaaeAnyList, deadGens XaaeGenSet) any {
	if (arms == nil) {
		return nil
	} else {
		arm := alHead(arms)
		if alEq(alHead(arm), alSym("sw-arm")) {
			if alTruthy(xaireMatchSwKeyP(v, nth(1, arm))) {
				return nth(2, arm)
			} else {
				return xaireMatchCaseArms(v, alTail(arms), deadGens)
			}
		} else if alEq(alHead(arm), alSym("blk-ref")) {
			return arm
		} else {
			return xaireMatchCaseArms(v, alTail(arms), deadGens)
		}
	}
}

// Checks a function's attribute list for `var-results`, indicating variable-arity multi-value return padding.
func xaireVarResultsP(attrs XaaeAnyList) bool {
	if (attrs == nil) {
		return nil
	} else if alEqual(xaireIdentStr(alHead(attrs)), "var-results") {
		return true
	} else {
		return xaireVarResultsP(alTail(attrs))
	}
}

// Determines whether a call site should pad/truncate multi-value returns (indirect/MV/builtin calls or `var-results` callees).
func xaireCallFillsResultsP(calleeFn []any, st XaaeState) bool {
	ins := alVecRef(alAt(xaireStBlk(st), 3), xaireStPc(st))
	op := nth(2, ins)
	args := nth(3, ins)
	rname := func() any { if (alEqual(op, "call.rt") && pairp(args)) { return nth(1, alHead(args)) }; return nil }()
	return (alEqual(op, "call.clo") ||
		alEqual(op, "h.mv.call") ||
		alEqual(rname, "rt_b_funcall") ||
		alEqual(rname, "rt_b_apply") ||
		alTruthy(xaireVarResultsP(alAt(calleeFn, 7))) ||
		(xaireListLen(alAt(calleeFn, 3)) >= 1))
}

// Removes any existing occurrence of guard kind `k` from a pending ret-guard list before move-to-front insertion.
func xaireRgRemove(k any, rgs any, acc any) any {
	if (rgs == nil) {
		return reverse(acc)
	} else if alEqual(k, alHead(rgs)) {
		return xaireRgRemove(k, alTail(rgs), acc)
	} else {
		return xaireRgRemove(k, alTail(rgs), alCons(alHead(rgs), acc))
	}
}

// Inserts guard kind `k` at the front of the active frame's pending ret-guard list (preserving inner-to-outer order).
func xaireRgAdd(k any, rgs any) any {
	if (k == nil) {
		return rgs
	} else {
		return alCons(k, xaireRgRemove(k, rgs, nil))
	}
}

// Extracts the string kind from a terminator's `(attr ret-guard <kind>)` attribute, or nil when absent.
func xaireTermRetguard(attrs any) any {
	if (attrs == nil) {
		return nil
	} else if (pairp(alHead(attrs)) &&
		alEqual(xaireIdentStr(alHead(alHead(attrs))), "ret-guard") &&
		pairp(alTail(alHead(attrs)))) {
		v := nth(1, alHead(attrs))
		if stringp(v) {
			return v
		} else if symbolp(v) {
			return alStr(v)
		} else {
			return nil
		}
	} else {
		return xaireTermRetguard(alTail(attrs))
	}
}

// Records a tailcall's ret-guard kind in O(1) space on the top call-stack frame (or a single `'root-rg` frame).
func xairePushTailRg(rg any, st any) any {
	if (rg == nil) {
		return st
	} else {
		cstk := xaireStCstk(st)
		ncstk := func() any {
			if (cstk == nil) {
				return []any{[]any{alSym("root-rg"), nil, nil, nil, nil, -1, nil, nil, []any{rg}}}
			} else if alEq(alHead(alHead(cstk)), alSym("root-rg")) {
				fr := alHead(cstk)
				return alCons([]any{alSym("root-rg"), nil, nil, nil, nil, -1, nil, nil, xaireRgAdd(rg, nth(8, fr))}, alTail(cstk))
			} else if alEq(alHead(alHead(cstk)), alSym("try-frame")) {
				fr := alHead(cstk)
				return alCons([]any{
					alSym("try-frame"),
					nth(1, fr),
					nth(2, fr),
					nth(3, fr),
					nth(4, fr),
					nth(5, fr),
					nth(6, fr),
					nth(7, fr),
					xaireRgAdd(rg, nth(8, fr)),
					nth(9, fr),
					nth(10, fr),
					nth(11, fr),
				}, alTail(cstk))
			} else if alEq(alHead(alHead(cstk)), alSym("fold-frame")) {
				fr := alHead(cstk)
				return alCons([]any{
					alSym("fold-frame"),
					nth(1, fr),
					nth(2, fr),
					nth(3, fr),
					nth(4, fr),
					nth(5, fr),
					nth(6, fr),
					nth(7, fr),
					xaireRgAdd(rg, nth(8, fr)),
					nth(9, fr),
					nth(10, fr),
					nth(11, fr),
					nth(12, fr),
					nth(13, fr),
				}, alTail(cstk))
			} else {
				fr := alHead(cstk)
				return alCons([]any{
					nth(0, fr),
					nth(1, fr),
					nth(2, fr),
					nth(3, fr),
					nth(4, fr),
					nth(5, fr),
					nth(6, fr),
					nth(7, fr),
					xaireRgAdd(rg, nth(8, fr)),
				}, alTail(cstk))
			}
		}()
		return []any{
			alVecRef(st, 0),
			alVecRef(st, 1),
			alVecRef(st, 2),
			alVecRef(st, 3),
			ncstk,
			alVecRef(st, 5),
			alVecRef(st, 6),
			alVecRef(st, 7),
			alVecRef(st, 8),
			alVecRef(st, 9),
			alVecRef(st, 10),
			alVecRef(st, 11),
			alVecRef(st, 12),
			alVecRef(st, 13),
			alVecRef(st, 14),
			alVecRef(st, 15),
			alVecRef(st, 16),
			alVecRef(st, 17),
			alVecRef(st, 18),
			alVecRef(st, 19),
			alVecRef(st, 20),
			alVecRef(st, 21),
		}
	}
}

// Checks a single return value against a pending list of ret-guard kinds in inner-to-outer order, trapping on mismatch.
func xaireCheckRgsLoop(rgs any, v any, dgen any, mem any) any {
	if (rgs == nil) {
		return alValues(true, true)
	} else if alEqual(alHead(rgs), "any") {
		return xaireCheckRgsLoop(alTail(rgs), v, dgen, mem)
	} else {
		okm, hit := xaireValIsKindP(v, alHead(rgs), dgen, mem)
		if (okm == nil) {
			return alValues(nil, hit)
		} else if (hit == nil) {
			return alValues(nil, []any{alSym("trap"), "type", alCat("ret-guard failed: expected ", alHead(rgs))})
		} else {
			return xaireCheckRgsLoop(alTail(rgs), v, dgen, mem)
		}
	}
}

// Truncates multi-value results to one value and runs any pending frame ret-guards before resuming the caller.
func xaireApplyFrameRgs(rgs any, rvals any, dgen any, mem any) (any, any) {
	if (rgs == nil) {
		return true, rvals
	} else {
		v0 := func() any { if pairp(rvals) { return alHead(rvals) }; return nil }()
		ok, err := xaireCheckRgsLoop(rgs, v0, dgen, mem)
		if (ok == nil) {
			return nil, err
		} else {
			return true, []any{v0}
		}
	}
}

// Invokes an AIR function (with optional active closure), performing O(1) TCO frame replacement
// on tail calls and trapping if a tail call occurs inside an active catch or arena region.
func xaireExecCallClo(calleeFn []any, argVals XaaeAnyList, cloV any, dsts XaaeAnyList, isTail bool, st XaaeState) (any, any) {
	cfid := xaireStCfid(st)
	kstk := xaireStKstk(st)
	astk := xaireStAstk(st)
	if (alTruthy(isTail) &&
		((pairp(kstk) && (nth(0, alHead(kstk)) == cfid)) ||
			(pairp(astk) && (alTail(alHead(astk)) == cfid)))) {
		return nil, []any{alSym("trap"), "user", "tailcall illegal inside active catch or arena region"}
	} else {
		cfn, fmap1 := xaireEnsureFn(calleeFn, xaireStFmap(st))
		fparams := alAt(cfn, 2)
		eblk := alAt(cfn, 8)
		ok, env1 := xaireBindParamsLoop(
	fparams,
	argVals,
	xaireNewRegs(alAt(cfn, 9), alAt(cfn, 10)),
	xaireStChkf(st),
	xaireStDgen(st),
	xaireStMem(st),
	alAt(cfn, 1),
)
		if (ok == nil) {
			return nil, env1
		} else {
			ok2, env2 := xaireBindParamsLoop(
	alAt(eblk, 2),
	argVals,
	env1,
	xaireStChkf(st),
	xaireStDgen(st),
	xaireStMem(st),
	alCat(alAt(cfn, 1), ":entry"),
)
			if (ok2 == nil) {
				return nil, env2
			} else if alTruthy(isTail) {
				return true, []any{
					cfn,
					eblk,
					0,
					env2,
					alVecRef(st, 4),
					kstk,
					astk,
					alVecRef(st, 7),
					alVecRef(st, 8),
					alVecRef(st, 9),
					alVecRef(st, 10),
					alVecRef(st, 11),
					alVecRef(st, 12),
					(alVecRef(st, 13) - 1),
					(alVecRef(st, 14) + 1),
					alVecRef(st, 15),
					fmap1,
					alVecRef(st, 17),
					alVecRef(st, 18),
					cfid,
					alVecRef(st, 20),
					cloV,
				}
			} else {
				nfid := alVecRef(st, 18)
				retFrame := []any{
					xaireStFn(st),
					xaireStBlk(st),
					alWrap((xaireStPc(st) + 1)),
					xaireStEnv(st),
					dsts,
					cfid,
					xaireStCurClo(st),
					xaireCallFillsResultsP(cfn, st),
					nil,
				}
				return true, []any{
					cfn,
					eblk,
					0,
					env2,
					alCons(retFrame, alVecRef(st, 4)),
					kstk,
					astk,
					alVecRef(st, 7),
					alVecRef(st, 8),
					alVecRef(st, 9),
					alVecRef(st, 10),
					alVecRef(st, 11),
					alVecRef(st, 12),
					(alVecRef(st, 13) - 1),
					(alVecRef(st, 14) + 1),
					alVecRef(st, 15),
					fmap1,
					alVecRef(st, 17),
					(nfid + 1),
					nfid,
					alVecRef(st, 20),
					cloV,
				}
			}
		}
	}
}

// Direct non-closure wrapper around `xaire-exec-call-clo` for `call`, `call.u`, `tailcall`, and `tailcall.u`.
func xaireExecCall(calleeFn []any, argVals XaaeAnyList, dsts XaaeAnyList, isTail bool, st XaaeState) any {
	return xaireExecCallClo(calleeFn, argVals, nil, dsts, isTail, st)
}

// Left-folds variadic builtin arithmetic (`+`, `-`, `*`) through two-argument runtime routines.
// !caps: !try
func xaireFoldRtBinop(rname string, acc any, rest XaaeAnyList, st XaaeState) (any, any) {
	if (rest == nil) {
		return true, []any{acc}
	} else {
		ok, r := xaireCallRt(rname, []any{acc, alHead(rest)}, st)
		if (ok == nil) {
			return nil, r
		} else {
			return xaireFoldRtBinop(rname, alHead(r), alTail(rest), st)
		}
	}
}

// Puts flat alternating key/value closure arguments into acc for the first-class `map` builtin (rt_b_map_new).
// !caps: !try
func xaireMapNewLoop(acc any, kvs XaaeAnyList, st XaaeState) (any, any) {
	if (kvs == nil) {
		return true, []any{acc}
	} else {
		ok, r := xaireCallRt("rt_b_map_put", []any{acc, alHead(kvs), alHead(alTail(kvs))}, st)
		if (ok == nil) {
			return nil, r
		} else {
			return xaireMapNewLoop(alHead(r), alTail(alTail(kvs)), st)
		}
	}
}

// Translate the spelling of a first-class builtin to a packed runtime label, if it is supported.
func xairePackedBuiltinLabel(name string, i int64, acc XaaeStrList) string {
	if (i >= alLen(name)) {
		return alCat("rt_b_", bytesConcat(reverse(acc)))
	} else {
		ch := alAt(name, i)
		return xairePackedBuiltinLabel(
			name,
			alWrap((i + 1)),
			alCons(bytesByte(func() any { if (ch == 45) { return 95 }; return ch }()), acc),
		)
	}
}

// Maps a first-class Alien builtin name to its direct `rt_b_*` / `rt_*` runtime routine target, or `nil`.
// local
func xaireBuiltinRtAlias(bname string) *string {
	__xar_case_k := bname
	switch __xar_case_k {
	case "vec":
		return "rt_b_vec"
	case "/":
		return "rt_div2"
	case "mod":
		return "rt_mod2"
	case "<":
		return "rt_b_lt"
	case "<=":
		return "rt_b_le"
	case ">":
		return "rt_b_gt"
	case ">=":
		return "rt_b_ge"
	case "=":
		return "rt_b_num_eq"
	case "equal":
		return "rt_b_equal"
	case "cons":
		return "rt_b_cons"
	case "numberp", "integerp":
		return "rt_b_numberp"
	case "strbufp":
		return "rt_b_strbufp"
	case "strbuf-push-byte!":
		return "rt_b_strbuf_push_byte"
	case "strbuf-push-str!":
		return "rt_b_strbuf_push_str"
	case "strbuf-push-slice!":
		return "rt_b_strbuf_push_slice"
	case "strbuf-push-i64!":
		return "rt_b_strbuf_push_i64"
	case "strbuf-push-backref!":
		return "rt_b_strbuf_push_backref"
	case "strbuf-push-u16!":
		return "rt_b_strbuf_push_u16"
	case "strbuf-push-u32!":
		return "rt_b_strbuf_push_u32"
	case "strbuf-push-u56!":
		return "rt_b_strbuf_push_u56"
	case "strbuf-push-u64!":
		return "rt_b_strbuf_push_u64"
	case "strbuf-push-f64!":
		return "rt_b_strbuf_push_f64"
	case "strbuf-push-f32!":
		return "rt_b_strbuf_push_f32"
	case "f64-vec-make":
		return "rt_b_f64_vec_make"
	case "vec-make":
		return "rt_b_vec_make"
	case "bytes-ascii-upcase":
		return "rt_b_bytes_ascii_upcase"
	case "bytes-ascii-downcase":
		return "rt_b_bytes_ascii_downcase"
	case "f64->bits":
		return "rt_b_f64_to_bits"
	case "bits->f64":
		return "rt_b_bits_to_f64"
	case "i64-popcnt":
		return "rt_b_i64_popcnt"
	case "i64-ctz":
		return "rt_b_i64_ctz"
	case "i64-clz":
		return "rt_b_i64_clz"
	case "strbuf-clear!":
		return "rt_b_strbuf_clear"
	case "vec-len":
		return "rt_b_vec_len"
	case "length":
		return "rt_b_length"
	case "vec-ref":
		return "rt_b_vec_ref"
	case "vec-set":
		return "rt_b_vec_set"
	case "vec-append":
		return "rt_b_vecx_append"
	case "vec-push":
		return "rt_b_vecx_push"
	case "vec-sub":
		return "rt_b_vecx_sub"
	case "vec-take":
		return "rt_b_vecx_take"
	case "vec-drop":
		return "rt_b_vecx_drop"
	case "vec-tail":
		return "rt_b_vecx_tail"
	case "string-eq-at", "bytes-span-eq":
		return "rt_b_string_eq_at"
	case "string-join":
		return "rt_b_string_join"
	case "string-length":
		return "rt_b_string_length"
	case "string-find":
		return "rt_b_string_find"
	case "string-ref":
		return "rt_b_string_ref"
	case "char-code":
		return "rt_b_char_code"
	case "sub", "substring":
		return "rt_b_substring"
	case "string-downcase":
		return "rt_b_string_downcase"
	case "string-to-number":
		return "rt_b_string_to_number"
	case "string-to-symbol":
		return "rt_b_string_to_symbol"
	case "sym":
		return "rt_b_sym"
	case "int":
		return "rt_b_int"
	case "f64":
		return "rt_b_f64"
	case "f64->int":
		return "rt_b_f64_to_int"
	case "f64->str":
		return "rt_b_f64_to_str"
	case "nth":
		return "rt_b_nth"
	case "char-code-at", "byte":
		return "rt_b_char_code_at"
	case "cat", "string-append":
		return "rt_b_string_append"
	case "make-map":
		return "rt_b_make_map"
	case "map-len":
		return "rt_b_map_len"
	case "get", "map-get":
		return "rt_b_map_get"
	case "has", "map-has":
		return "rt_b_map_has"
	case "map-put":
		return "rt_b_map_put"
	case "put":
		return "rt_b_put"
	case "len":
		return "rt_b_len"
	case "at":
		return "rt_b_at"
	case "elt":
		return "rt_b_elt"
	case "append":
		return "rt_b_append"
	case "assoc":
		return "rt_b_assoc"
	case "member":
		return "rt_b_member"
	case "map-keys":
		return "rt_b_map_keys"
	case "del", "map-del":
		return "rt_b_map_del"
	case "map-from-pairs":
		return "rt_b_map_from_pairs"
	case "map-merge":
		return "rt_b_map_merge"
	case "map-fold":
		return "rt_b_map_fold"
	case "str":
		return "rt_b_str"
	case "format-sexp":
		return "rt_b_format_sexp"
	case "format-program":
		return "rt_b_format_program"
	case "parse-lisp":
		return "rt_b_parse_lisp"
	case "number-to-string":
		return "rt_b_number_to_string"
	case "symbol-to-string":
		return "rt_b_symbol_to_string"
	case "sha256":
		return "rt_b_sha256"
	case "hmac-sha256":
		return "rt_b_hmac_sha256"
	case "f64+":
		return "rt_b_f64_add"
	case "f64-":
		return "rt_b_f64_sub"
	case "f64*":
		return "rt_b_f64_mul"
	case "f64/":
		return "rt_b_f64_div"
	case "f64<":
		return "rt_b_f64_lt"
	case "f64>":
		return "rt_b_f64_gt"
	case "f64=":
		return "rt_b_f64_eq"
	case "f64sqrt":
		return "rt_b_f64_sqrt"
	case "f64-floor":
		return "rt_b_f64_floor"
	case "f64-ceil":
		return "rt_b_f64_ceil"
	case "f64-trunc":
		return "rt_b_f64_trunc"
	case "f64-fma":
		return "rt_b_f64_fma"
	case "f32-fma":
		return "rt_b_f32_fma"
	case "f16-bits->f32":
		return "rt_b_f16_bits_to_f32"
	case "f32->f16-bits":
		return "rt_b_f32_to_f16_bits"
	case "u64->i64":
		return "rt_b_u64_to_i64"
	case "u64+":
		return "rt_b_u64_add"
	case "u64-":
		return "rt_b_u64_sub"
	case "u64*":
		return "rt_b_u64_mul"
	case "u64=":
		return "rt_b_u64_eq"
	case "u64<":
		return "rt_b_u64_lt"
	case "u64<=":
		return "rt_b_u64_le"
	case "u64>":
		return "rt_b_u64_gt"
	case "u64>=":
		return "rt_b_u64_ge"
	case "reverse":
		return "rt_b_reverse"
	default:
		return nil
	}
}

// Dispatches `__xa_b_*` first-class builtin closures inside `call.clo`.
// !caps: !try
func xaireCallBuiltinVals(bname string, vals XaaeAnyList, st XaaeState) any {
	dgen := xaireStDgen(st)
	astk := xaireStAstk(st)
	mem := xaireStMem(st)
	rtAlias := xaireBuiltinRtAlias(bname)
	if (!(rtAlias == nil)) {
		return xaireCallRt(rtAlias, vals, st)
	} else {
		__xar_case_k := bname
		switch __xar_case_k {
		case "map":
			if ((xaireListLen(vals) & 1) == 1) {
				return xaireTrap("user", "map expects even number of key/value arguments\n")
			} else {
				return xaireOkStar(
					(r0(xaireCallRt("rt_b_make_map", nil, st)))(),
					xaireMapNewLoop(alHead(r0), vals, st),
				)
			}
		case "error":
			if (vals == nil) {
				return xaireTrap("user", "error")
			} else {
				return xaireOkStar(
					(parts(xaireFmtTrapVals(vals, dgen, mem, nil)))(),
					xaireTrap("user", xaireJoinSp(parts)),
				)
			}
		case "+":
			if (vals == nil) {
				return alValues(true, []any{0})
			} else if (alTail(vals) == nil) {
				return xaireCallRt("rt_add2", []any{alHead(vals), 0}, st)
			} else {
				return xaireFoldRtBinop("rt_add2", alHead(vals), alTail(vals), st)
			}
		case "-":
			if (vals == nil) {
				return xaireTrap("arity", "- expects at least 1 arg")
			} else if (alTail(vals) == nil) {
				return xaireCallRt("rt_sub2", []any{0, alHead(vals)}, st)
			} else {
				return xaireFoldRtBinop("rt_sub2", alHead(vals), alTail(vals), st)
			}
		case "*":
			if (vals == nil) {
				return alValues(true, []any{1})
			} else if (alTail(vals) == nil) {
				return xaireCallRt("rt_mul2", []any{alHead(vals), 1}, st)
			} else {
				return xaireFoldRtBinop("rt_mul2", alHead(vals), alTail(vals), st)
			}
		case "eq":
			return xaireReqArity(
				2,
				"eq",
				vals,
				xaireOkStar(
					(da(xaireDerefMem(nth(0, vals), dgen, mem)))(db(xaireDerefMem(nth(1, vals), dgen, mem))),
					alValues(true, []any{
						func() any {
							if (alTruthy(xaireTagHeadP(da, alSym("xaire-href"))) &&
								alTruthy(xaireTagHeadP(db, alSym("xaire-href")))) {
								if ((nth(1, da) == nth(1, db)) && (nth(2, da) == nth(2, db))) {
									return true
								} else {
									return nil
								}
							} else if alEq(da, db) {
								return true
							} else {
								return nil
							}
						}(),
					}),
				),
			)
		case "car", "cdr", "caar", "cadr", "cdar", "cddr":
			return xaireRtAccessor(alCat("rt_b_", bname), vals, dgen, mem)
		case "list":
			return alValues(true, []any{xaireWrapArena(vals, astk)})
		case "not", "null":
			return xaireReqArity(
				1,
				bname,
				vals,
				xaireOkStar(
					(dv(xaireDerefMem(nth(0, vals), dgen, mem)))(),
					alValues(true, []any{func() any { if (dv == nil) { return true }; return nil }()}),
				),
			)
		case "pairp", "stringp", "symbolp", "vecp", "mapp", "f64p", "slicep", "functionp", "pidp", "futurep", "fixnump":
			return xaireReqArity(
				1,
				bname,
				vals,
				func() any {
					k := func() any {
						__xar_case_k_2 := bname
						switch __xar_case_k_2 {
						case "functionp":
							return "closure"
						case "stringp":
							return "string"
						case "mapp":
							return "map"
						case "fixnump":
							return "fix"
						default:
							return alSub(bname, 0, alWrap((alLen(bname) - 1)))
						}
					}()
					return xaireOkStar(
						(res(xaireValIsKindP(nth(0, vals), k, dgen, mem)))(),
						alValues(true, []any{func() any { if alTruthy(res) { return true }; return nil }()}),
					)
				}(),
			)
		case "fx+", "fx-", "fx*", "fx/", "fxmod", "fx<", "fx>", "fx<=", "fx>=", "fx=", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "fxmulhi":
			return xaireRtFx(bname, vals, dgen)
		default:
			rname := xairePackedBuiltinLabel(bname, 0, nil)
			pspec := xairePackedRtSpec(rname)
			if (!(pspec == nil)) {
				return xaireCallPackedRt(rname, pspec, vals, st)
			} else {
				bspec := xaireByteOp(bname)
				if (bspec == nil) {
					return alValues(alSym("unknown"), nil)
				} else {
					return xaireCallByteOp(bspec, vals, st)
				}
			}
		}
	}
}

// AIR SSA identifiers are strings. Symbol keys keep the result-count
// tables separate from every identifier the parser can introduce.
func xaireSaveResultCount(env XaaeEnvMap, kind AlSym, name string, count any) XaaeEnvMap {
	if vecp(env) {
		rc0 := alAt(env, 0)
		rc := func() any { if (rc0 == nil) { return map[any]any{} }; return rc0 }()
		counts := alMapGetOr(rc, kind, map[any]any{})
		return vecSet(env, 0, alPut(rc, kind, alPut(counts, name, count)))
	} else {
		counts := alMapGetOr(env, kind, map[any]any{})
		return alNarrow[XaaeEnvMap](alPut(env, kind, alPut(counts, name, count)))
	}
}

// Looks up a recorded dynamic multi-value result count from slot 0 (`vec` env) or symbol key `kind` (`map` env).
func xaireReadResultCount(env XaaeEnvMap, kind AlSym, name string) any {
	counts := func() any {
		if vecp(env) {
			rc := alAt(env, 0)
			if (rc == nil) {
				return nil
			} else {
				return alGet(rc, kind)
			}
		} else {
			return alGet(env, kind)
		}
	}()
	if (counts == nil) {
		return nil
	} else {
		return alGet(counts, name)
	}
}

// Records the actual returned MV count for multi-destination calls so downstream `catch-result-count` attrs preserve arity.
func xaireSaveCallResultCount(dsts XaaeAnyList, rvals XaaeAnyList, env XaaeEnvMap) XaaeEnvMap {
	if ((dsts == nil) || (alTail(dsts) == nil)) {
		return env
	} else {
		return xaireSaveResultCount(
			env,
			alSym("xaire-call-results"),
			nth(0, alHead(dsts)),
			xaireListLen(rvals),
		)
	}
}

// Returns engine state with its Thread Context slot map replaced, preserving all other fields.
// local
func xaireStWithTc(st XaaeState, ntc XaaeMemMap) XaaeState {
	return []any{
		alVecRef(st, 0),
		alVecRef(st, 1),
		alVecRef(st, 2),
		alVecRef(st, 3),
		alVecRef(st, 4),
		alVecRef(st, 5),
		alVecRef(st, 6),
		alVecRef(st, 7),
		alVecRef(st, 8),
		alVecRef(st, 9),
		alVecRef(st, 10),
		alVecRef(st, 11),
		ntc,
		alVecRef(st, 13),
		alVecRef(st, 14),
		alVecRef(st, 15),
		alVecRef(st, 16),
		alVecRef(st, 17),
		alVecRef(st, 18),
		alVecRef(st, 19),
		alVecRef(st, 20),
		alVecRef(st, 21),
	}
}

// Scans a block's instruction vector for `l.clo.self` so `call.clo` distinguishes capture-loading lambdas from legacy arg-prepended ones.
func xaireInstsHasCloSelfP(insts XaaeAnyVec, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alEqual(nth(2, alVecRef(insts, i)), "l.clo.self") {
		return true
	} else {
		return xaireInstsHasCloSelfP(insts, alWrap((i + 1)), n)
	}
}

// Checks whether a parsed AIR function's entry block accesses its closure via `l.clo.self`.
func xaireFnUsesCloSelfP(fn []any) bool {
	eblk := alAt(fn, 8)
	if (eblk == nil) {
		return nil
	} else {
		insts := alAt(eblk, 3)
		return xaireInstsHasCloSelfP(insts, 0, alLen(insts))
	}
}

// Extracts the string error payload from a `(trap kind msg)` tuple for `xa-try`'s `#(err msg)` result.
func xaireTrapErrMsg(trapRes XaaeAnyList) string {
	m := nth(2, trapRes)
	if stringp(m) {
		return m
	} else {
		return xaireFormatVal(m)
	}
}

// Walks the call stack to locate the nearest enclosing `'try-frame` and its outer remainder.
func xaireFindTryFrame(cstk XaaeAnyList) any {
	if (cstk == nil) {
		return alValues(nil, nil)
	} else if alEq(alHead(alHead(cstk)), alSym("try-frame")) {
		return alValues(alHead(cstk), alTail(cstk))
	} else {
		return xaireFindTryFrame(alTail(cstk))
	}
}

// Restores saved caller state from a `'try-frame` while preserving live heap, TC, fuel, and cycle updates.
func xaireRestoreTrySt(tf XaaeAnyList, outerCstk XaaeAnyList, nastk XaaeArenaStack, ndgen XaaeGenSet, st XaaeState) XaaeState {
	return []any{
		nth(1, tf),
		nth(2, tf),
		nth(3, tf),
		nth(4, tf),
		outerCstk,
		nth(10, tf),
		nastk,
		xaireStNgen(st),
		ndgen,
		xaireStAgen(st),
		xaireStMem(st),
		xaireStHp(st),
		xaireStTc(st),
		xaireStFuel(st),
		xaireStCyc(st),
		xaireStData(st),
		xaireStFmap(st),
		xaireStChkf(st),
		xaireStNfid(st),
		nth(5, tf),
		xaireStAsize(st),
		nth(6, tf),
	}
}

// Unwinds arenas to a specific `'try-frame`'s saved depth and delivers `#(err msg)` to its continuation.
// !caps: (!io !try)
func xaireUnwindTrapFrame(trapRes XaaeAnyList, tf XaaeAnyList, outerCstk XaaeAnyList, st XaaeState) any {
	ua := xaireUnwindArenasTo(xaireStAstk(st), nth(11, tf), xaireStDgen(st))
	nastk := alHead(ua)
	ndgen := alTail(ua)
	stOut := xaireRestoreTrySt(tf, outerCstk, nastk, ndgen, st)
	errVec := xaireWrapArena([]any{alSym("err"), xaireTrapErrMsg(trapRes)}, nastk)
	return xaireReturnRvals([]any{errVec}, nth(7, tf), nth(9, tf), stOut)
}

// Catches non-fuel `'trap` outcomes into the nearest enclosing `'try-frame`; passes through `'done`, `'fact-fail`, `"fuel"`, and uncaught traps.
// !caps: (!io !try)
func xaireUnwindTrap(res XaaeAnyList, st XaaeState) (any, any) {
	if (pairp(res) && alEq(alHead(res), alSym("trap")) && (!(alEqual(nth(1, res), "fuel")))) {
		tf, outerCstk := xaireFindTryFrame(xaireStCstk(st))
		if (tf == nil) {
			return nil, res
		} else {
			return xaireUnwindTrapFrame(res, tf, outerCstk, st)
		}
	} else {
		return nil, res
	}
}

// Delivers runtime/builtin return values to the current call's destinations, or directly
// to the caller frame (popping stale catches and unwinding `'try-frame` boundaries) on tail calls.
// !caps: (!io !try)
func xaireReturnRvals(rvals XaaeAnyList, dsts XaaeAnyList, isTail bool, st XaaeState) (any, any) {
	fn := xaireStFn(st)
	blk := xaireStBlk(st)
	pc := xaireStPc(st)
	env := xaireStEnv(st)
	dgen := xaireStDgen(st)
	mem := xaireStMem(st)
	chkf := xaireStChkf(st)
	if (!alTruthy(isTail)) {
		ins := alVecRef(alAt(blk, 3), pc)
		facts := nth(4, ins)
		ok2, nenv := xaireBindDstsLoop(
	dsts,
	xaireFitMvVals(rvals, xaireListLen(dsts), nil),
	xaireSaveCallResultCount(dsts, rvals, env),
	facts,
	chkf,
	dgen,
	mem,
	alAt(fn, 1),
)
		if (ok2 == nil) {
			return xaireUnwindTrap(nenv, st)
		} else {
			return true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv)
		}
	} else {
		cstk := xaireStCstk(st)
		if (cstk == nil) {
			return nil, alCons(alSym("done"), xaireReifyMemList(rvals, mem, dgen, nil))
		} else {
			fr := alHead(cstk)
			rgs := nth(8, fr)
			okrg, rvals1 := xaireApplyFrameRgs(rgs, rvals, dgen, mem)
			if alEq(alHead(fr), alSym("try-frame")) {
				if (okrg == nil) {
					return xaireUnwindTrapFrame(rvals1, fr, alTail(cstk), st)
				} else {
					ua := xaireUnwindArenasTo(xaireStAstk(st), nth(11, fr), dgen)
					nastk := alHead(ua)
					ndgen := alTail(ua)
					stOut := xaireRestoreTrySt(fr, alTail(cstk), nastk, ndgen, st)
					v0 := func() any { if pairp(rvals1) { return alHead(rvals1) }; return nil }()
					okVec := xaireWrapArena([]any{alSym("ok"), v0}, nastk)
					return xaireReturnRvals([]any{okVec}, nth(7, fr), nth(9, fr), stOut)
				}
			} else if alEq(alHead(fr), alSym("fold-frame")) {
				if (okrg == nil) {
					return xaireUnwindTrap(rvals1, st)
				} else {
					ua := xaireUnwindArenasTo(xaireStAstk(st), nth(11, fr), dgen)
					stOut := xaireRestoreTrySt(fr, alTail(cstk), alHead(ua), alTail(ua), st)
					accV := func() any { if pairp(rvals1) { return alHead(rvals1) }; return nil }()
					remEs := nth(13, fr)
					if (remEs == nil) {
						return xaireReturnRvals([]any{accV}, nth(7, fr), nth(9, fr), stOut)
					} else {
						return xaireStepMapFold(nth(12, fr), accV, remEs, nth(7, fr), nth(9, fr), stOut)
					}
				}
			} else if (okrg == nil) {
				return xaireUnwindTrap(rvals1, st)
			} else if alEq(alHead(fr), alSym("root-rg")) {
				return nil, alCons(alSym("done"), xaireReifyMemList(rvals1, mem, dgen, nil))
			} else {
				rfn := nth(0, fr)
				rblk := nth(1, fr)
				rpc := nth(2, fr)
				renv := nth(3, fr)
				rdsts := nth(4, fr)
				rfid := nth(5, fr)
				rclo := nth(6, fr)
				nkstk := xaireDropCatchesForFrame(xaireStKstk(st), rfid)
				rins := alVecRef(alAt(rblk, 3), alWrap((rpc - 1)))
				rfacts := nth(4, rins)
				ok2, nenv := func() any {
	if (rdsts == nil) {
		return alValues(true, renv)
	} else {
		return xaireBindDstsLoop(
			rdsts,
			func() any { if alTruthy(nth(7, fr)) { return xaireFitMvVals(rvals1, xaireListLen(rdsts), nil) }; return rvals1 }(),
			xaireSaveCallResultCount(rdsts, rvals1, renv),
			rfacts,
			chkf,
			dgen,
			mem,
			alAt(rfn, 1),
		)
	}
}()
				if (ok2 == nil) {
					return xaireUnwindTrap(nenv, st)
				} else {
					return true, []any{
						rfn,
						rblk,
						rpc,
						nenv,
						alTail(cstk),
						nkstk,
						xaireStAstk(st),
						xaireStNgen(st),
						dgen,
						xaireStAgen(st),
						mem,
						xaireStHp(st),
						xaireStTc(st),
						(xaireStFuel(st) - 1),
						(xaireStCyc(st) + 1),
						xaireStData(st),
						xaireStFmap(st),
						chkf,
						alVecRef(st, 18),
						rfid,
						xaireStAsize(st),
						rclo,
					}
				}
			}
		}
	}
}

// Updates a raw-f64-struct (hk=120) or raw-i64-struct (hk=152) heap href per rt_vec_set_raw: preserves raw storage
// in a fresh virtual-heap copy for representable field writes (idx > 0), or materializes a boxed vector otherwise.
func xaireRawStructSet(addr any, hk int64, idxV any, repV any, opname string, st XaaeState) (any, any, any) {
	mem := xaireStMem(st)
	dgen := xaireStDgen(st)
	astk := xaireStAstk(st)
	totb := xaireHrefTotb(addr, mem)
	nfields := alDiv((totb - 8), 8)
	if (totb < 16) {
		return nil, []any{alSym("trap"), "type", alCat(opname, " expects vec or struct")}, st
	} else {
		oki, idx := xaireResolveIdx(idxV, nfields, opname)
		if (oki == nil) {
			return nil, idx, st
		} else {
			okv, drep := xaireDerefMem(repV, dgen, mem)
			if (okv == nil) {
				return nil, drep, st
			} else {
				isF64 := (hk == 120)
				rawOk := alAnd(
					(idx > 0),
					func() any {
						return func() any { if alTruthy(isF64) { return f64p(drep) }; return (numberp(drep) && (!f64p(drep)) && (drep >= xaireI64Min()) && (drep <= xaireI64Max())) }()
					},
				)
				if alTruthy(rawOk) {
					base := xaireStHp(st)
					nhp := (base + totb)
					m1 := xaireMemcpyWordsLoop(mem, base, addr, 0, totb)
					m2 := xaireMemStore(
						m1,
						(base + 8 + (idx * 8)),
						func() any { if alTruthy(isF64) { return "f64" }; return "i64" }(),
						func() any { if alTruthy(isF64) { return xaireMkF64(drep) }; return xaireMkI64(drep) }(),
					)
					agen0 := xaireStAgen(st)
					agen1 := func() any { if (astk == nil) { return agen0 }; return xaireRecordAllocGen(agen0, base, 0, totb, alHead(alHead(astk))) }()
					asize1 := alPut(xaireStAsize(st), base, totb)
					st1 := xaireStWithMem(st, xaireStPc(st), xaireStEnv(st), agen1, m2, nhp, xaireStTc(st), 0, asize1)
					return true, xaireMkHref(base, 5), st1
				} else {
					tagV := xaireMemLoad(mem, (addr + 8), "val")
					fs := alCons(tagV, xaireHrefRawStructFields(mem, addr, 16, totb, isF64, nil))
					nv := xaireListToVec(xaireListSet(fs, idx, repV))
					return true, xaireWrapArena(nv, astk), st
				}
			}
		}
	}
}

// Executes rt_b_vec_set / rt_fbip_vec_set / rt_b_put with virtual-heap state updates for raw-struct hrefs,
// delegating all other receivers to xaire-call-rt.
// !caps: (!io !try)
func xaireExecVecSetOrPut(rname string, vals XaaeAnyList, dsts XaaeAnyList, isTail bool, st XaaeState) (any, any) {
	if (xaireListLen(vals) == 3) {
		okd, dv := xaireDerefLiveHref(nth(0, vals), xaireStDgen(st), xaireStAgen(st))
		if (okd == nil) {
			return nil, dv
		} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) &&
			(nth(2, dv) == 5) &&
			(!(xaireStMem(st) == nil))) {
			addr := nth(1, dv)
			hk := xaireHrefHdrKind(addr, xaireStMem(st))
			if (alEqual(hk, 120) || alEqual(hk, 152)) {
				oks, res, st1 := xaireRawStructSet(addr, hk, nth(1, vals), nth(2, vals), rname, st)
				if (oks == nil) {
					return nil, res
				} else {
					return xaireReturnRvals([]any{res}, dsts, isTail, st1)
				}
			} else {
				okr, rvals := xaireCallRt(rname, vals, st)
				if (okr == nil) {
					return nil, rvals
				} else {
					return xaireReturnRvals(rvals, dsts, isTail, st)
				}
			}
		} else {
			okr, rvals := xaireCallRt(rname, vals, st)
			if (okr == nil) {
				return nil, rvals
			} else {
				return xaireReturnRvals(rvals, dsts, isTail, st)
			}
		}
	} else {
		okr, rvals := xaireCallRt(rname, vals, st)
		if (okr == nil) {
			return nil, rvals
		} else {
			return xaireReturnRvals(rvals, dsts, isTail, st)
		}
	}
}

// Executes `rt_b_write_stdout` / `__xa_b_write-stdout`, emitting raw bytes to stdout (or capturing into TC slot -3 in self-tests) and returning `t`.
// !caps: (!io !try)
func xaireExecWriteStdout(vals XaaeAnyList, dsts XaaeAnyList, isTail bool, st XaaeState) (any, any) {
	if (!(xaireListLen(vals) == 1)) {
		return nil, []any{alSym("trap"), "arity", "rt_b_write_stdout expects 1 arg"}
	} else {
		okd, dv := xaireDeref(nth(0, vals), xaireStDgen(st))
		if (okd == nil) {
			return nil, dv
		} else if (!stringp(dv)) {
			return nil, []any{alSym("trap"), "type", "rt_b_write_stdout expects string"}
		} else {
			tc := xaireStTc(st)
			cap_2 := alGet(tc, -3)
			st1 := func() any {
				if (pairp(cap_2) && alEq(alHead(cap_2), alSym("capture"))) {
					return xaireStWithTc(st, alPut(tc, -3, alCons(alSym("capture"), alCons(dv, alTail(cap_2)))))
				} else {
					writeStdout(dv)
					return st
				}
			}()
			okr, res := xaireReturnRvals([]any{true}, dsts, isTail, st1)
			if (!(okr == nil)) {
				return true, res
			} else {
				return nil, []any{alSym("xaire-halt"), res, xaireStTc(st1)}
			}
		}
	}
}

// Executes `rt_b_xa_try` / `__xa_b_xa-try`: validates closure before installing a `'try-frame` catch barrier and invokes the 0-arg thunk.
// !caps: (!io !try)
func xaireExecXaTry(vals XaaeAnyList, dsts XaaeAnyList, isTail bool, st XaaeState) (any, any) {
	if (!(xaireListLen(vals) == 1)) {
		return nil, []any{alSym("trap"), "arity", "rt_b_xa_try expects 1 arg"}
	} else {
		cloV := nth(0, vals)
		ok, dc := xaireDeref(cloV, xaireStDgen(st))
		if (ok == nil) {
			return nil, dc
		} else if (!(alTruthy(xaireTagHeadP(dc, alSym("xaire-clo"))))) {
			return nil, []any{alSym("trap"), "type", "xa-try expects a 0-arg function"}
		} else {
			nfid := xaireStNfid(st)
			tryFid := nfid
			astk := xaireStAstk(st)
			tf := []any{
				alSym("try-frame"),
				xaireStFn(st),
				xaireStBlk(st),
				xaireStPc(st),
				xaireStEnv(st),
				xaireStCfid(st),
				xaireStCurClo(st),
				dsts,
				nil,
				isTail,
				xaireStKstk(st),
				xaireListLen(astk),
			}
			stTry := []any{
				xaireStFn(st),
				xaireStBlk(st),
				xaireStPc(st),
				xaireStEnv(st),
				alCons(tf, xaireStCstk(st)),
				nil,
				astk,
				xaireStNgen(st),
				xaireStDgen(st),
				xaireStAgen(st),
				xaireStMem(st),
				xaireStHp(st),
				xaireStTc(st),
				xaireStFuel(st),
				xaireStCyc(st),
				xaireStData(st),
				xaireStFmap(st),
				xaireStChkf(st),
				(nfid + 1),
				tryFid,
				xaireStAsize(st),
				xaireStCurClo(st),
			}
			okc, res := xaireExecCloCall(cloV, nil, nil, true, stTry)
			if (!(okc == nil)) {
				return true, res
			} else {
				return xaireUnwindTrap(res, stTry)
			}
		}
	}
}

// Unboxes `(orig-key . val)` entry pairs from a host map for `rt_b_map_fold`.
// local
func xaireMapFoldOrigPairs(es XaaePairList[any, any], acc XaaePairList[any, any]) XaaePairList[any, any] {
	if (es == nil) {
		return reverse(acc)
	} else {
		e := alHead(es)
		return xaireMapFoldOrigPairs(
			alTail(es),
			alCons(alCons(xaireMkvKey(alHead(e), alTail(e)), xaireMkvVal(alTail(e))), acc),
		)
	}
}

// Pushes a `'fold-frame` continuation for remaining entries and invokes `(fn acc k v)` on the head entry.
// local
// !caps: (!io !try)
func xaireStepMapFold(cloV any, accV any, entries XaaePairList[any, any], dsts XaaeAnyList, isTail bool, st XaaeState) any {
	e := alHead(entries)
	nfid := xaireStNfid(st)
	astk := xaireStAstk(st)
	ff := []any{
		alSym("fold-frame"),
		xaireStFn(st),
		xaireStBlk(st),
		xaireStPc(st),
		xaireStEnv(st),
		xaireStCfid(st),
		xaireStCurClo(st),
		dsts,
		nil,
		isTail,
		xaireStKstk(st),
		xaireListLen(astk),
		cloV,
		alTail(entries),
	}
	stFold := []any{
		xaireStFn(st),
		xaireStBlk(st),
		xaireStPc(st),
		xaireStEnv(st),
		alCons(ff, xaireStCstk(st)),
		xaireStKstk(st),
		astk,
		xaireStNgen(st),
		xaireStDgen(st),
		xaireStAgen(st),
		xaireStMem(st),
		xaireStHp(st),
		xaireStTc(st),
		xaireStFuel(st),
		xaireStCyc(st),
		xaireStData(st),
		xaireStFmap(st),
		xaireStChkf(st),
		(nfid + 1),
		nfid,
		xaireStAsize(st),
		xaireStCurClo(st),
	}
	return xaireExecCloCall(cloV, []any{accV, alHead(e), alTail(e)}, nil, true, stFold)
}

// Executes `rt_b_map_fold` / `__xa_b_map-fold`: validates closure and map before folding entries via `'fold-frame`.
// !caps: (!io !try)
func xaireExecMapFold(vals XaaeAnyList, dsts XaaeAnyList, isTail bool, st XaaeState) (any, any) {
	if (!(xaireListLen(vals) == 3)) {
		return nil, []any{alSym("trap"), "arity", "rt_b_map_fold expects 3 args"}
	} else {
		cloV := nth(0, vals)
		initV := nth(1, vals)
		mapV := nth(2, vals)
		okc, dc := xaireDeref(cloV, xaireStDgen(st))
		if (okc == nil) {
			return nil, dc
		} else if (!(alTruthy(xaireTagHeadP(dc, alSym("xaire-clo"))))) {
			return nil, []any{alSym("trap"), "type", "Expected function"}
		} else {
			okm, dm := xaireDerefMem(mapV, xaireStDgen(st), xaireStMem(st))
			if (okm == nil) {
				return nil, dm
			} else if (!mapp(dm)) {
				return nil, []any{alSym("trap"), "type", "Expected map\n"}
			} else {
				entries := xaireMapFoldOrigPairs(xaireMapEntries(dm), nil)
				if (entries == nil) {
					return xaireReturnRvals([]any{initV}, dsts, isTail, st)
				} else {
					return xaireStepMapFold(cloV, initV, entries, dsts, isTail, st)
				}
			}
		}
	}
}

// Evaluates `rt_b_force` by invoking the future's wrapped closure thunk in either tail or non-tail position.
// !caps: (!io !try)
func xaireExecForce(vals XaaeAnyList, dsts XaaeAnyList, isTail bool, st XaaeState) (any, any) {
	if (!(xaireListLen(vals) == 1)) {
		return nil, []any{alSym("trap"), "arity", "rt_b_force expects 1 arg"}
	} else {
		okd, dv := xaireDeref(nth(0, vals), xaireStDgen(st))
		if (okd == nil) {
			return nil, dv
		} else if (!(alTruthy(xaireTagHeadP(dv, alSym("xaire-fut"))))) {
			return nil, []any{
				alSym("trap"),
				"type",
				alCat("rt_b_force: expected future, got ", xaireFormatVal(nth(0, vals))),
			}
		} else {
			cstk0 := xaireStCstk(st)
			fid0 := func() any { if alTruthy(isTail) { return xaireStCfid(st) }; return xaireStNfid(st) }()
			okc, nst := xaireExecCloCall(nth(1, dv), nil, dsts, isTail, st)
			if (okc == nil) {
				return okc, nst
			} else if alTruthy(isTail) {
				return true, xairePushTaskRec(
					nst,
					func() any { if pairp(cstk0) { return alHead(cstk0) }; return nil }(),
					fid0,
				)
			} else if (pairp(xaireStCstk(nst)) &&
				(!(alEq(xaireStCstk(nst), cstk0))) &&
				alEq(alTail(xaireStCstk(nst)), cstk0)) {
				return true, xairePushTaskRec(nst, alHead(xaireStCstk(nst)), fid0)
			} else {
				return true, nst
			}
		}
	}
}

// True when frame record fr is still on the call stack (compared by identity), i.e. the task returning through it
// has not returned or unwound yet; a nil record (a tail-forced task of the entry frame) stays live.
func xaireFrameLiveP(fr any, cstk XaaeAnyList) bool {
	if (fr == nil) {
		return true
	} else if (cstk == nil) {
		return nil
	} else if alEq(alHead(cstk), fr) {
		return true
	} else {
		return xaireFrameLiveP(fr, alTail(cstk))
	}
}

// Drops task records (innermost first) whose task already returned or unwound.
func xaireLiveTaskRecs(recs XaaeAnyList, cstk XaaeAnyList) XaaeAnyList {
	if (recs == nil) {
		return nil
	} else if alTruthy(xaireFrameLiveP(alHead(alHead(recs)), cstk)) {
		return recs
	} else {
		return xaireLiveTaskRecs(alTail(recs), cstk)
	}
}

// Records a forced future body as a task in TC slot -4: (return-frame . first-frame-id), so arenas it opens get the
// compiled runtime's fresh per-task with-arena budget (xaire-task-arena-depth).
func xairePushTaskRec(st XaaeState, fr any, fid int64) XaaeState {
	tc := xaireStTc(st)
	live := xaireLiveTaskRecs(alMapGetOr(tc, -4, nil), xaireStCstk(st))
	return xaireStWithTc(st, alPut(tc, -4, alCons(alCons(fr, fid), live)))
}

// Counts arena entries opened by frames with id >= fid (the frames of the innermost live task).
func xaireCountArenasFrom(astk XaaeArenaStack, fid int64, acc int64) int64 {
	if (astk == nil) {
		return acc
	} else if (alTail(alHead(astk)) >= fid) {
		return xaireCountArenasFrom(alTail(astk), fid, alWrap((acc + 1)))
	} else {
		return xaireCountArenasFrom(alTail(astk), fid, acc)
	}
}

// Depth that counts toward the 64-level with-arena limit: all open arenas, or inside a forced future body only the
// ones opened since that task began (the compiled runtime gives every task a fresh budget).
func xaireTaskArenaDepth(astk XaaeArenaStack, cstk XaaeAnyList, tc XaaeMemMap) int64 {
	n := xaireListLen(astk)
	if (n < 64) {
		return n
	} else {
		recs := xaireLiveTaskRecs(alMapGetOr(tc, -4, nil), cstk)
		if (recs == nil) {
			return n
		} else {
			return xaireCountArenasFrom(astk, alTail(alHead(recs)), 0)
		}
	}
}

// Dispatches closure calls to AIR module functions (matching explicit, captured, or self-passing
// arity) or to `__xa_b_*` builtin routines.
// !caps: (!io !try)
func xaireExecCloCall(cloV any, callArgs XaaeAnyList, dsts XaaeAnyList, isTail bool, st XaaeState) any {
	ok, dc := xaireDeref(cloV, xaireStDgen(st))
	if (ok == nil) {
		return alValues(nil, dc)
	} else if (!(alTruthy(xaireTagHeadP(dc, alSym("xaire-clo"))))) {
		return alValues(nil, []any{alSym("trap"), "type", alCat("call.clo: expected closure, got ", xaireFormatVal(cloV))})
	} else {
		cname := nth(1, dc)
		caps := nth(2, dc)
		isBclo := (pairp(alTail(alTail(alTail(dc)))) && alEq(nth(3, dc), alSym("builtin")))
		callee := func() any { if alTruthy(isBclo) { return nil }; return alGet(xaireStFmap(st), cname) }()
		if (!(callee == nil)) {
			callee1, fmap1 := xaireEnsureFn(callee, xaireStFmap(st))
			st1 := func() any { if alEq(fmap1, xaireStFmap(st)) { return st }; return alPut(st, 16, fmap1) }()
			nparams := xaireListLen(alAt(callee1, 2))
			ncaps := xaireListLen(caps)
			nargs := xaireListLen(callArgs)
			if (nparams == nargs) {
				return xaireExecCallClo(callee1, callArgs, cloV, dsts, isTail, st1)
			} else if ((ncaps > 0) && (!alTruthy(xaireFnUsesCloSelfP(callee1))) && (nparams == (ncaps + nargs))) {
				return xaireExecCallClo(callee1, xaireAppend(caps, callArgs), cloV, dsts, isTail, st1)
			} else if ((ncaps > 0) && (!alTruthy(xaireFnUsesCloSelfP(callee1))) && (nparams == (1 + nargs))) {
				return xaireExecCallClo(callee1, alCons(dc, callArgs), cloV, dsts, isTail, st1)
			} else {
				return alValues(nil, []any{alSym("trap"), "arity", alCat("call.clo arity mismatch to ", cname)})
			}
		} else {
			bargs := xaireAppend(caps, callArgs)
			if alEqual(cname, "write-stdout") {
				return xaireExecWriteStdout(bargs, dsts, isTail, st)
			} else if alEqual(cname, "xa-try") {
				return xaireExecXaTry(bargs, dsts, isTail, st)
			} else if alEqual(cname, "map-fold") {
				return xaireExecMapFold(bargs, dsts, isTail, st)
			} else if alEqual(cname, "force") {
				return xaireExecForce(bargs, dsts, isTail, st)
			} else if alEqual(cname, "vec-set") {
				return xaireExecVecSetOrPut("rt_b_vec_set", bargs, dsts, isTail, st)
			} else if alEqual(cname, "put") {
				return xaireExecVecSetOrPut("rt_b_put", bargs, dsts, isTail, st)
			} else if alEqual(cname, "funcall") {
				if (bargs == nil) {
					return alValues(nil, []any{alSym("trap"), "arity", "rt_b_funcall expects closure"})
				} else {
					return xaireExecCloCall(alHead(bargs), alTail(bargs), dsts, isTail, st)
				}
			} else if alEqual(cname, "apply") {
				if ((bargs == nil) || (alTail(bargs) == nil)) {
					return alValues(nil, []any{alSym("trap"), "arity", "rt_b_apply expects closure and args"})
				} else {
					oka, args := xaireFlattenApplyArgs(alTail(bargs), xaireStDgen(st), xaireStMem(st), nil)
					if alTruthy(oka) {
						return xaireExecCloCall(alHead(bargs), args, dsts, isTail, st)
					} else {
						return alValues(nil, args)
					}
				}
			} else {
				okb, rvals := xaireCallBuiltinVals(cname, bargs, st)
				if alEq(okb, alSym("unknown")) {
					return alValues(nil, []any{alSym("trap"), "user", alCat("call.clo: unknown closure target ", cname)})
				} else if (okb == nil) {
					return alValues(nil, rvals)
				} else {
					return xaireReturnRvals(rvals, dsts, isTail, st)
				}
			}
		}
	}
}

// Dereferences and flattens the trailing proper-list argument of `rt_b_apply` into individual call arguments.
func xaireFlattenApplyTail(xs any, dgen XaaeGenSet, mem XaaeMemMap, acc XaaeAnyList) any {
	ok, dv := xaireDerefMem(xs, dgen, mem)
	if (ok == nil) {
		return alValues(nil, dv)
	} else if (dv == nil) {
		return alValues(true, reverse(acc))
	} else if (pairp(dv) && (!alTruthy(xaireRawP(dv))) && (!alTruthy(xaireSpecialValP(dv)))) {
		ok1, el := xaireDeref(alHead(dv), dgen)
		if (ok1 == nil) {
			return alValues(nil, el)
		} else {
			return xaireFlattenApplyTail(alTail(dv), dgen, mem, alCons(el, acc))
		}
	} else {
		return alValues(nil, []any{alSym("trap"), "type", "rt_b_apply expects proper list"})
	}
}

// Collects leading positional arguments and appends the flattened final list argument for `rt_b_apply`.
func xaireFlattenApplyArgs(args XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap, acc XaaeAnyList) any {
	if (args == nil) {
		return alValues(nil, []any{alSym("trap"), "arity", "rt_b_apply expects closure and list"})
	} else if (alTail(args) == nil) {
		return xaireFlattenApplyTail(alHead(args), dgen, mem, acc)
	} else {
		return xaireFlattenApplyArgs(alTail(args), dgen, mem, alCons(alHead(args), acc))
	}
}

// Binds the instruction operands and interpreter state fields shared by the `xaire-exec-*`
// opcode-group handlers (expects `inst` and `st` in scope).
// macro
func xaireWithInstCtx(body ...any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("dsts"), alList(alSym("nth"), 1, alSym("inst"))), alList(alSym("op"), alList(alSym("nth"), 2, alSym("inst"))), alList(alSym("args"), alList(alSym("nth"), 3, alSym("inst"))), alList(alSym("facts"), alList(alSym("nth"), 4, alSym("inst"))), alList(alSym("fn"), alList(alSym("xaire-st-fn"), alSym("st"))), alList(alSym("blk"), alList(alSym("xaire-st-blk"), alSym("st"))), alList(alSym("pc"), alList(alSym("xaire-st-pc"), alSym("st"))), alList(alSym("env"), alList(alSym("xaire-st-env"), alSym("st"))), alList(alSym("vt"), alList(alSym("at"), alSym("fn"), 6)), alList(alSym("astk"), alList(alSym("xaire-st-astk"), alSym("st"))), alList(alSym("ngen"), alList(alSym("xaire-st-ngen"), alSym("st"))), alList(alSym("dgen"), alList(alSym("xaire-st-dgen"), alSym("st"))), alList(alSym("mem"), alList(alSym("xaire-st-mem"), alSym("st"))), alList(alSym("chkf"), alList(alSym("xaire-st-chkf"), alSym("st"))), alList(alSym("mdata"), alList(alSym("xaire-st-data"), alSym("st"))), alList(alSym("fmap"), alList(alSym("xaire-st-fmap"), alSym("st")))), alUnquoteSplice(body)))
}

// AIR-H constants, `h.null?`/`h.is` kind predicates, `h.check` and `h.refine` fact checks.
// local
// !caps: (!io !try)
func xaireExecHPred(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("h.const"):
				if (args == nil) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.const expects 1 arg"})
				} else {
					op0 := nth(0, args)
					t0 := alHead(op0)
					if alEq(t0, alSym("imm-i")) {
						ok2, nenv := xaireBindDstsLoop(dsts, []any{nth(1, op0)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
						if (ok2 == nil) {
							return alValues(nil, nenv)
						} else {
							return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
						}
					} else if alEq(t0, alSym("imm-f")) {
						ok2, nenv := xaireBindDstsLoop(dsts, []any{nth(1, op0)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
						if (ok2 == nil) {
							return alValues(nil, nenv)
						} else {
							return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
						}
					} else {
						ok, vals := xaireEvalOps(args, env, mdata, vt)
						if (ok == nil) {
							return alValues(nil, vals)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, vals, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("h.null?"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.null? expects 1 arg"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDerefMem(nth(0, vals), dgen, mem)
						if (okd == nil) {
							return alValues(nil, dv)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkB1((dv == nil))}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("h.is"):
				if ((xaireListLen(args) < 2) || (!(alEq(alHead(nth(0, args)), alSym("imm-kind"))))) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.is expects kind and val"})
				} else {
					kname := nth(1, nth(0, args))
					ok, vals := xaireEvalOps(alTail(args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okk, res := xaireValIsKindP(nth(0, vals), kname, dgen, mem)
						if (okk == nil) {
							return alValues(nil, res)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkB1(res)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("h.check"):
				if ((xaireListLen(args) < 2) || (!(alEq(alHead(nth(0, args)), alSym("imm-kind"))))) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.check expects kind and val"})
				} else {
					kname := nth(1, nth(0, args))
					ok, vals := xaireEvalOps(alTail(args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okk, res := xaireValIsKindP(nth(0, vals), kname, dgen, mem)
						if (okk == nil) {
							return alValues(nil, res)
						} else if (res == nil) {
							return alValues(nil, []any{alSym("trap"), "type", alCat("h.check failed: expected ", kname)})
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, vals, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("h.refine"):
				if ((xaireListLen(args) < 2) || (!(alEq(alHead(nth(1, args)), alSym("imm-fact"))))) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.refine expects val and fact"})
				} else {
					rfact := nth(1, nth(1, args))
					ok, val0 := xaireEvalOp(nth(0, args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, val0)
					} else {
						okc, err := func() any { if alTruthy(chkf) { return xaireCheckFact(val0, rfact, env, dgen, mem, alCat(alAt(fn, 1), " h.refine")) }; return alValues(true, nil) }()
						if (okc == nil) {
							return alValues(nil, err)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{val0}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-H generic/fixnum arithmetic, comparisons, f64 boxing and `h.cons`/`h.car`/`h.cdr`.
// local
// !caps: (!io !try)
func xaireExecHArith(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("h.add"), alSym("h.sub"), alSym("h.mul"), alSym("h.div"), alSym("h.mod"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 2 args")})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok1, dv0 := xaireDerefMem(nth(0, vals), dgen, mem)
						if (ok1 == nil) {
							return alValues(nil, dv0)
						} else {
							ok2, dv1 := xaireDerefMem(nth(1, vals), dgen, mem)
							if (ok2 == nil) {
								return alValues(nil, dv1)
							} else {
								ok3, res := xaireEvalHNumOp(op, dv0, dv1, astk)
								if (ok3 == nil) {
									return alValues(nil, res)
								} else {
									ok4, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
									if (ok4 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							}
						}
					}
				}
			case alSym("h.fx.add"), alSym("h.fx.sub"), alSym("h.fx.mul"), alSym("h.fx.div"), alSym("h.fx.mod"), alSym("h.fx.and"), alSym("h.fx.or"), alSym("h.fx.xor"), alSym("h.fx.shl"), alSym("h.fx.shr"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 2 args")})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dvals := xaireDerefList(vals, dgen, nil)
						if (okd == nil) {
							return alValues(nil, dvals)
						} else {
							ok3, res := xaireEvalHFxOp(op, nth(0, dvals), nth(1, dvals))
							if (ok3 == nil) {
								return alValues(nil, res)
							} else {
								ok4, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok4 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						}
					}
				}
			case alSym("h.lt"), alSym("h.le"), alSym("h.gt"), alSym("h.ge"), alSym("h.num.eq"), alSym("h.fx.eq"), alSym("h.fx.lt"), alSym("h.fx.le"), alSym("h.fx.gt"), alSym("h.fx.ge"), alSym("h.eq"), alSym("h.ne"), alSym("h.equal"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 2 args")})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dvals := xaireDerefList(vals, dgen, nil)
						if (okd == nil) {
							return alValues(nil, dvals)
						} else {
							ok3, res := xaireEvalHCmp(op, nth(0, dvals), nth(1, dvals), dgen, mem)
							if (ok3 == nil) {
								return alValues(nil, res)
							} else {
								ok4, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok4 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						}
					}
				}
			case alSym("h.f64.box"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.f64.box expects 1 arg"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						fv := xaireUnwrapF64(nth(0, vals))
						if (!f64p(fv)) {
							return alValues(nil, []any{alSym("trap"), "type", "h.f64.box expects f64"})
						} else {
							res := xaireWrapArena(fv, astk)
							ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("h.f64.unbox"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.f64.unbox expects 1 arg"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDerefMem(nth(0, vals), dgen, mem)
						if (okd == nil) {
							return alValues(nil, dv)
						} else {
							fv := func() any {
								if f64p(dv) {
									return dv
								} else if numberp(dv) {
									return f64(dv)
								} else {
									return nil
								}
							}()
							if (!f64p(fv)) {
								return alValues(nil, []any{alSym("trap"), "type", "h.f64.unbox expects boxed f64 or int"})
							} else {
								ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkF64(fv)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok2 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						}
					}
				}
			case alSym("h.cons"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.cons expects 2 args"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						res := xaireWrapArena(alCons(nth(0, vals), nth(1, vals)), astk)
						ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
						if (ok2 == nil) {
							return alValues(nil, nenv)
						} else {
							return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
						}
					}
				}
			case alSym("h.car"), alSym("h.cdr"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 1 arg")})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDerefMem(nth(0, vals), dgen, mem)
						if (okd == nil) {
							return alValues(nil, dv)
						} else if (dv == nil) {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{nil}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						} else if ((!pairp(dv)) || alTruthy(xaireRawP(dv)) || alTruthy(xaireSpecialValP(dv))) {
							return alValues(nil, []any{alSym("trap"), "type", alCat(op, ": expected pair")})
						} else {
							res := func() any { if alEqual(op, "h.car") { return alHead(dv) }; return alTail(dv) }()
							ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-H vector construction, `h.vec.len` and bounds-checked `h.vec.ref` (host and AIR-L heap vectors).
// local
// !caps: (!io !try)
func xaireExecHVec(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("h.vec.new"):
				ok, vals := xaireEvalOps(args, env, mdata, vt)
				if (ok == nil) {
					return alValues(nil, vals)
				} else {
					res := xaireWrapArena(xaireListToVec(vals), astk)
					ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
					if (ok2 == nil) {
						return alValues(nil, nenv)
					} else {
						return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
					}
				}
			case alSym("h.vec.len"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.vec.len expects 1 arg"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDeref(nth(0, vals), dgen)
						if (okd == nil) {
							return alValues(nil, dv)
						} else if vecp(dv) {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{alLen(dv)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
							ok2, nenv := xaireBindDstsLoop(
			dsts,
			[]any{xaireListLen(nth(2, dv))},
			env,
			facts,
			chkf,
			dgen,
			mem,
			alAt(fn, 1),
		)
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 5)) {
							addr := nth(1, dv)
							hk := xaireHrefHdrKind(addr, mem)
							vlen := func() any {
								if (numberp(hk) && (hk == 104)) {
									return xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
								} else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
									return alDiv((xaireHrefTotb(addr, mem) - 8), 8)
								} else {
									return nil
								}
							}()
							if (vlen == nil) {
								return alValues(nil, []any{alSym("trap"), "type", "h.vec.len expects vec or struct"})
							} else {
								ok2, nenv := xaireBindDstsLoop(dsts, []any{vlen}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok2 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						} else {
							return alValues(nil, []any{alSym("trap"), "type", "h.vec.len expects vec or struct"})
						}
					}
				}
			case alSym("h.vec.ref"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.vec.ref expects 2 args"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDeref(nth(0, vals), dgen)
						if (okd == nil) {
							return alValues(nil, dv)
						} else if vecp(dv) {
							oki, idx := xaireResolveIdx(nth(1, vals), alLen(dv), "h.vec.ref")
							if (oki == nil) {
								return alValues(nil, idx)
							} else {
								ok2, nenv := xaireBindDstsLoop(dsts, []any{alVecRef(dv, idx)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok2 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
							fs := nth(2, dv)
							oki, idx := xaireResolveIdx(nth(1, vals), xaireListLen(fs), "h.vec.ref")
							if (oki == nil) {
								return alValues(nil, idx)
							} else {
								ok2, nenv := xaireBindDstsLoop(dsts, []any{nth(idx, fs)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok2 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 5)) {
							addr := nth(1, dv)
							hk := xaireHrefHdrKind(addr, mem)
							if (numberp(hk) && (hk == 104)) {
								vlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
								oki, idx := xaireResolveIdx(nth(1, vals), vlen, "h.vec.ref")
								if (oki == nil) {
									return alValues(nil, idx)
								} else {
									ok2, nenv := xaireBindDstsLoop(
			dsts,
			[]any{xaireMemLoad(mem, (addr + 16 + (idx * 8)), "val")},
			env,
			facts,
			chkf,
			dgen,
			mem,
			alAt(fn, 1),
		)
									if (ok2 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							} else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
								nfields := alDiv((xaireHrefTotb(addr, mem) - 8), 8)
								oki, idx := xaireResolveIdx(nth(1, vals), nfields, "h.vec.ref")
								if (oki == nil) {
									return alValues(nil, idx)
								} else {
									rv := func() any {
										if (idx == 0) {
											return xaireMemLoad(mem, (addr + 8), "val")
										} else if (hk == 120) {
											return xaireWrapArena(xaireUnwrapF64(xaireMemLoad(mem, (addr + 16 + ((idx - 1) * 8)), "f64")), astk)
										} else {
											iv := xaireUnwrapInt(xaireMemLoad(mem, (addr + 16 + ((idx - 1) * 8)), "i64"))
											if alTruthy(xaireFixnumP(iv)) {
												return iv
											} else {
												return xaireWrapArena(iv, astk)
											}
										}
									}()
									ok2, nenv := xaireBindDstsLoop(dsts, []any{rv}, env, facts, chkf, dgen, mem, alAt(fn, 1))
									if (ok2 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							} else {
								return alValues(nil, []any{alSym("trap"), "type", "h.vec.ref expects vec or struct"})
							}
						} else {
							return alValues(nil, []any{alSym("trap"), "type", "h.vec.ref expects vec or struct"})
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-H `h.vec.set[.reuse]` across host, struct and heap vectors, plus `h.str.len`/`h.str.byte`/`h.str.cat`.
// local
// !caps: (!io !try)
func xaireExecHVecSetStr(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("h.vec.set"), alSym("h.vec.set.reuse"):
				if (xaireListLen(args) < 3) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 3 args")})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDerefLiveHref(nth(0, vals), dgen, xaireStAgen(st))
						if (okd == nil) {
							return alValues(nil, dv)
						} else if vecp(dv) {
							oki, idx := xaireResolveIdx(nth(1, vals), alLen(dv), op)
							if (oki == nil) {
								return alValues(nil, idx)
							} else {
								res := xaireWrapArena(vecSet(dv, idx, nth(2, vals)), astk)
								ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok2 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
							fs := nth(2, dv)
							sk := nth(1, dv)
							oki, idx := xaireResolveIdx(nth(1, vals), xaireListLen(fs), op)
							if (oki == nil) {
								return alValues(nil, idx)
							} else {
								okv, drep := xaireDerefMem(nth(2, vals), dgen, mem)
								if (okv == nil) {
									return alValues(nil, drep)
								} else {
									keepRaw := func() any {
										if alEqual(sk, "raw-f64-struct") {
											return ((idx > 0) && f64p(drep))
										} else if alEqual(sk, "raw-i64-struct") {
											return ((idx > 0) &&
												numberp(drep) &&
												(!f64p(drep)) &&
												(drep >= xaireI64Min()) &&
												(drep <= xaireI64Max()))
										} else {
											return true
										}
									}()
									nfs := xaireListSet(fs, idx, nth(2, vals))
									res := xaireWrapArena(
										func() any { if alTruthy(keepRaw) { return xaireMkStruct(sk, nfs) }; return xaireListToVec(nfs) }(),
										astk,
									)
									ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
									if (ok2 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							}
						} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 5) && (!(mem == nil))) {
							addr := nth(1, dv)
							hk := xaireHrefHdrKind(addr, mem)
							if (numberp(hk) && (hk == 104)) {
								vlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
								oki, idx := xaireResolveIdx(nth(1, vals), vlen, op)
								if (oki == nil) {
									return alValues(nil, idx)
								} else {
									nv := xaireListToVec(xaireHrefVecToList(mem, addr, 0, vlen, nil))
									res := xaireWrapArena(vecSet(nv, idx, nth(2, vals)), astk)
									ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
									if (ok2 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							} else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
								oks, res, st1 := xaireRawStructSet(addr, hk, nth(1, vals), nth(2, vals), op, st)
								if (oks == nil) {
									return alValues(nil, res)
								} else {
									ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, xaireStMem(st1), alAt(fn, 1))
									if (ok2 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st1, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							} else {
								return alValues(nil, []any{alSym("trap"), "type", alCat(op, " expects vec or struct")})
							}
						} else {
							return alValues(nil, []any{alSym("trap"), "type", alCat(op, " expects vec or struct")})
						}
					}
				}
			case alSym("h.str.len"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.str.len expects 1 arg"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDeref(nth(0, vals), dgen)
						if (okd == nil) {
							return alValues(nil, dv)
						} else if (!stringp(dv)) {
							return alValues(nil, []any{alSym("trap"), "type", "h.str.len expects string"})
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{alLen(dv)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("h.str.byte"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.str.byte expects 2 args"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDeref(nth(0, vals), dgen)
						if (okd == nil) {
							return alValues(nil, dv)
						} else if (!stringp(dv)) {
							return alValues(nil, []any{alSym("trap"), "type", "h.str.byte expects string"})
						} else {
							oki, idx := xaireResolveIdx(nth(1, vals), alLen(dv), "h.str.byte")
							if (oki == nil) {
								return alValues(nil, idx)
							} else {
								ok2, nenv := xaireBindDstsLoop(dsts, []any{alAt(dv, idx)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok2 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						}
					}
				}
			case alSym("h.str.cat"):
				ok, vals := xaireEvalOps(args, env, mdata, vt)
				if (ok == nil) {
					return alValues(nil, vals)
				} else {
					okd, dvals := xaireDerefList(vals, dgen, nil)
					if (okd == nil) {
						return alValues(nil, dvals)
					} else if (!alTruthy(xaireAllStrsP(dvals))) {
						return alValues(nil, []any{alSym("trap"), "type", "h.str.cat expects strings"})
					} else {
						res := xaireWrapArena(bytesConcat(dvals), astk)
						ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
						if (ok2 == nil) {
							return alValues(nil, nenv)
						} else {
							return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-H map get/put, `h.rev.reuse`, struct construction/access and closure creation.
// local
// !caps: (!io !try)
func xaireExecHMapStruct(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("h.map.get"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.map.get expects 2 args"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dm := xaireDeref(nth(0, vals), dgen)
						if (okd == nil) {
							return alValues(nil, dm)
						} else {
							okc, err := xaireCheckNoDeadWl([]any{nth(1, vals)}, dgen, xaireStAgen(st))
							if (okc == nil) {
								return alValues(nil, err)
							} else {
								okd2, dk := xaireDeref(nth(1, vals), dgen)
								if (okd2 == nil) {
									return alValues(nil, dk)
								} else if (!mapp(dm)) {
									return alValues(nil, []any{alSym("trap"), "type", "h.map.get expects map"})
								} else {
									ok2, nenv := xaireBindDstsLoop(
			dsts,
			[]any{xaireMapGetKey(dm, dk, mem)},
			env,
			facts,
			chkf,
			dgen,
			mem,
			alAt(fn, 1),
		)
									if (ok2 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							}
						}
					}
				}
			case alSym("h.map.put"), alSym("h.map.put.reuse"):
				if (xaireListLen(args) < 3) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 3 args")})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dm := xaireDeref(nth(0, vals), dgen)
						if (okd == nil) {
							return alValues(nil, dm)
						} else {
							okc, err := xaireCheckNoDeadWl([]any{nth(1, vals)}, dgen, xaireStAgen(st))
							if (okc == nil) {
								return alValues(nil, err)
							} else {
								okd2, dk := xaireDeref(nth(1, vals), dgen)
								if (okd2 == nil) {
									return alValues(nil, dk)
								} else if (!mapp(dm)) {
									return alValues(nil, []any{alSym("trap"), "type", alCat(op, " expects map")})
								} else {
									res := xaireWrapArena(xaireMapPutKey(dm, dk, nth(2, vals), mem), astk)
									ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
									if (ok2 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							}
						}
					}
				}
			case alSym("h.rev.reuse"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.rev.reuse expects 1 or 2 args"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						tail := func() any { if (xaireListLen(vals) >= 2) { return nth(1, vals) }; return nil }()
						okr, revl := xaireRevAppendDeref(nth(0, vals), tail, dgen, mem)
						if (okr == nil) {
							return alValues(nil, revl)
						} else {
							res := xaireWrapArena(revl, astk)
							ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("h.struct.new"):
				hasK := (pairp(args) && alEq(alHead(nth(0, args)), alSym("imm-kind")))
				kname := func() any { if alTruthy(hasK) { return nth(1, nth(0, args)) }; return "vec" }()
				fargs := func() any { if alTruthy(hasK) { return alTail(args) }; return args }()
				ok, vals := xaireEvalOps(fargs, env, mdata, vt)
				if (ok == nil) {
					return alValues(nil, vals)
				} else {
					res := xaireWrapArena(xaireMkStruct(kname, vals), astk)
					ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
					if (ok2 == nil) {
						return alValues(nil, nenv)
					} else {
						return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
					}
				}
			case alSym("h.struct.get"):
				hasK := (pairp(args) && alEq(alHead(nth(0, args)), alSym("imm-kind")))
				kname := func() any { if alTruthy(hasK) { return nth(1, nth(0, args)) }; return nil }()
				rem := func() any { if alTruthy(hasK) { return alTail(args) }; return args }()
				if (xaireListLen(rem) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.struct.get expects struct and index"})
				} else {
					ok, vals := xaireEvalOps(rem, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, ds := xaireDeref(nth(0, vals), dgen)
						if (okd == nil) {
							return alValues(nil, ds)
						} else {
							idx := xaireUnwrapStrictInt(nth(1, vals))
							if (idx == nil) {
								return alValues(nil, []any{alSym("trap"), "type", "h.struct.get expects int index"})
							} else if alTruthy(xaireTagHeadP(ds, alSym("xaire-struct"))) {
								if ((!(kname == nil)) && (!(alEqual(kname, nth(1, ds))))) {
									return alValues(nil, []any{alSym("trap"), "type", alCat("h.struct.get kind mismatch: expected ", kname)})
								} else {
									fs := nth(2, ds)
									if ((idx < 0) || (idx >= xaireListLen(fs))) {
										return alValues(nil, []any{alSym("trap"), "bounds", "h.struct.get index out of bounds"})
									} else {
										ok2, nenv := xaireBindDstsLoop(dsts, []any{nth(idx, fs)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
										if (ok2 == nil) {
											return alValues(nil, nenv)
										} else {
											return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
										}
									}
								}
							} else if vecp(ds) {
								if ((idx < 0) || (idx >= alLen(ds))) {
									return alValues(nil, []any{alSym("trap"), "bounds", "h.struct.get index out of bounds"})
								} else {
									ok2, nenv := xaireBindDstsLoop(dsts, []any{alVecRef(ds, idx)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
									if (ok2 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							} else {
								return alValues(nil, []any{alSym("trap"), "type", "h.struct.get expects struct or vec"})
							}
						}
					}
				}
			case alSym("h.clo.new"):
				if ((xaireListLen(args) < 1) || (nth(1, nth(0, args)) == nil)) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.clo.new expects closure fn name"})
				} else {
					cname := nth(1, nth(0, args))
					ok, caps := xaireEvalOps(alTail(args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, caps)
					} else {
						clo := func() any { if (stringp(cname) && (alLen(cname) > 7) && alEqual(alSub(cname, 0, 7), "__xa_b_")) { return []any{alSym("xaire-clo"), alSub(cname, 7, alLen(cname)), caps, alSym("builtin")} }; return xaireMkClo(cname, caps) }()
						res := xaireWrapArena(clo, astk)
						ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
						if (ok2 == nil) {
							return alValues(nil, nenv)
						} else {
							return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-H catch frames, generational arena enter/exit with evacuation, and `h.fuel` accounting.
// local
// !caps: (!io !try)
func xaireExecHRegion(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("h.catch.enter"):
				if ((xaireListLen(args) < 1) || (!(alEq(alHead(nth(0, args)), alSym("blk-ref"))))) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.catch.enter expects handler block"})
				} else {
					bref := nth(0, args)
					hname := nth(1, bref)
					hargOps := nth(2, bref)
					ok, hargs := xaireEvalOps(hargOps, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, hargs)
					} else {
						nenv := xaireSaveResultCount(env, alSym("xaire-catch-results"), hname, nil)
						cf := []any{xaireStCfid(st), fn, hname, nenv, xaireListLen(astk), hargs, xaireStCurClo(st)}
						nkstk := alCons(cf, xaireStKstk(st))
						return alValues(true, []any{
							fn,
							blk,
							alWrap((pc + 1)),
							nenv,
							alVecRef(st, 4),
							nkstk,
							astk,
							ngen,
							dgen,
							alVecRef(st, 9),
							mem,
							alVecRef(st, 11),
							alVecRef(st, 12),
							(alVecRef(st, 13) - 1),
							(alVecRef(st, 14) + 1),
							mdata,
							fmap,
							chkf,
							alVecRef(st, 18),
							alVecRef(st, 19),
							alVecRef(st, 20),
							alVecRef(st, 21),
						})
					}
				}
			case alSym("h.catch.exit"):
				kstk := xaireStKstk(st)
				if ((kstk == nil) || (!(nth(0, alHead(kstk)) == xaireStCfid(st)))) {
					return alValues(nil, []any{alSym("trap"), "user", "h.catch.exit without active catch frame in current call"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok2, nenv := func() any { if (dsts == nil) { return alValues(true, env) }; return xaireBindDstsLoop(dsts, vals, env, facts, chkf, dgen, mem, alAt(fn, 1)) }()
						if (ok2 == nil) {
							return alValues(nil, nenv)
						} else {
							return alValues(true, []any{
								fn,
								blk,
								alWrap((pc + 1)),
								xaireSaveResultCount(
									nenv,
									alSym("xaire-catch-results"),
									nth(2, alHead(kstk)),
									xaireResultCountAttr(nth(6, inst), args, env),
								),
								alVecRef(st, 4),
								alTail(kstk),
								astk,
								ngen,
								dgen,
								alVecRef(st, 9),
								mem,
								alVecRef(st, 11),
								alVecRef(st, 12),
								(alVecRef(st, 13) - 1),
								(alVecRef(st, 14) + 1),
								mdata,
								fmap,
								chkf,
								alVecRef(st, 18),
								alVecRef(st, 19),
								alVecRef(st, 20),
								alVecRef(st, 21),
							})
						}
					}
				}
			case alSym("h.arena.enter"):
				if (xaireTaskArenaDepth(astk, alVecRef(st, 4), alVecRef(st, 12)) >= 64) {
					return alValues(nil, []any{alSym("trap"), "user", "with-arena nesting depth exceeded"})
				} else {
					nastk := alCons(alCons(ngen, xaireStCfid(st)), astk)
					return alValues(true, []any{
						fn,
						blk,
						alWrap((pc + 1)),
						env,
						alVecRef(st, 4),
						alVecRef(st, 5),
						nastk,
						(ngen + 1),
						dgen,
						alVecRef(st, 9),
						mem,
						alVecRef(st, 11),
						alVecRef(st, 12),
						(alVecRef(st, 13) - 1),
						(alVecRef(st, 14) + 1),
						mdata,
						fmap,
						chkf,
						alVecRef(st, 18),
						alVecRef(st, 19),
						alVecRef(st, 20),
						alVecRef(st, 21),
					})
				}
			case alSym("h.arena.exit"):
				if ((astk == nil) || (!(alTail(alHead(astk)) == xaireStCfid(st)))) {
					return alValues(nil, []any{alSym("trap"), "user", "h.arena.exit without active arena in current frame"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						curGen := alHead(alHead(astk))
						restAstk := alTail(astk)
						outerGen := func() any { if (restAstk == nil) { return 0 }; return alHead(alHead(restAstk)) }()
						evst := []any{mem, xaireStHp(st), xaireStAgen(st), xaireStAsize(st)}
						oke, eres := xaireEvacuateList(vals, dgen, outerGen, evst, nil)
						if (oke == nil) {
							return alValues(nil, eres)
						} else {
							evacVals := alHead(eres)
							nev := alTail(eres)
							nmem := nth(0, nev)
							nhp := nth(1, nev)
							nagen := nth(2, nev)
							nasize := nth(3, nev)
							ndgen := alPut(dgen, curGen, true)
							count := xaireResultCountAttr(nth(6, inst), args, env)
							renv := func() any { if (pairp(dsts) && pairp(alTail(dsts))) { return xaireSaveResultCount(env, alSym("xaire-call-results"), nth(0, alHead(dsts)), count) }; return env }()
							ok2, nenv := xaireBindDstsLoop(dsts, evacVals, renv, facts, chkf, ndgen, nmem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, []any{
									fn,
									blk,
									alWrap((pc + 1)),
									nenv,
									alVecRef(st, 4),
									alVecRef(st, 5),
									restAstk,
									ngen,
									ndgen,
									nagen,
									nmem,
									nhp,
									alVecRef(st, 12),
									(alVecRef(st, 13) - 1),
									(alVecRef(st, 14) + 1),
									mdata,
									fmap,
									chkf,
									alVecRef(st, 18),
									alVecRef(st, 19),
									nasize,
									alVecRef(st, 21),
								})
							}
						}
					}
				}
			case alSym("h.fuel"):
				ok1, amt := func() any {
			if (args == nil) {
				return alValues(true, 1)
			} else {
				okv, fv := xaireEvalOp(nth(0, args), env, mdata, vt)
				if (okv == nil) {
					return alValues(nil, fv)
				} else {
					iv := xaireUnwrapStrictInt(fv)
					if numberp(iv) {
						return alValues(true, iv)
					} else {
						return alValues(nil, []any{alSym("trap"), "type", "h.fuel expects integer amount"})
					}
				}
			}
		}()
				if (ok1 == nil) {
					return alValues(nil, amt)
				} else if (amt < 0) {
					return alValues(nil, []any{alSym("trap"), "bounds", "h.fuel negative amount"})
				} else {
					cost := func() any { if (amt > 0) { return amt }; return 1 }()
					nf := (xaireStFuel(st) - cost)
					if (nf < 0) {
						return alValues(nil, []any{alSym("trap"), "fuel", "h.fuel exhausted"})
					} else {
						return alValues(true, []any{
							fn,
							blk,
							alWrap((pc + 1)),
							env,
							alVecRef(st, 4),
							alVecRef(st, 5),
							astk,
							ngen,
							dgen,
							alVecRef(st, 9),
							mem,
							alVecRef(st, 11),
							alVecRef(st, 12),
							nf,
							(alVecRef(st, 14) + cost),
							mdata,
							fmap,
							chkf,
							alVecRef(st, 18),
							alVecRef(st, 19),
							alVecRef(st, 20),
							alVecRef(st, 21),
						})
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-H `h.case` dispatch and the `call`/`call.clo`/`call.ext`/`call.rt`/`h.mv.call` call family.
// local
// !caps: (!io !try)
func xaireExecHCalls(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("h.case"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.case expects scrutinee"})
				} else {
					ok, v0 := xaireEvalOp(nth(0, args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, v0)
					} else {
						okd, dv := xaireDeref(v0, dgen)
						if (okd == nil) {
							return alValues(nil, dv)
						} else {
							bref := xaireMatchCaseArms(dv, alTail(args), dgen)
							if (bref == nil) {
								return alValues(nil, []any{alSym("trap"), "bounds", "h.case: no matching arm and no default"})
							} else {
								return xaireJumpToBlk(st, fn, nth(1, bref), nth(2, bref))
							}
						}
					}
				}
			case alSym("call"), alSym("call.u"):
				if ((xaireListLen(args) < 1) || (nth(1, nth(0, args)) == nil)) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects callee")})
				} else {
					cname := nth(1, nth(0, args))
					callee := alGet(fmap, cname)
					if (callee == nil) {
						return alValues(nil, []any{alSym("trap"), "user", alCat("unknown function: ", cname)})
					} else {
						ok, vals := xaireEvalOps(alTail(args), env, mdata, vt)
						if (ok == nil) {
							return alValues(nil, vals)
						} else {
							return xaireExecCall(callee, vals, dsts, nil, st)
						}
					}
				}
			case alSym("call.clo"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "call.clo expects closure"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						return xaireExecCloCall(alHead(vals), alTail(vals), dsts, nil, st)
					}
				}
			case alSym("call.ext"), alSym("call.ext.raw"):
				if ((xaireListLen(args) < 2) ||
					(!(alEq(alHead(nth(0, args)), alSym("imm-sym")))) ||
					(!(alEq(alHead(nth(1, args)), alSym("imm-i")))) ||
					(nth(1, nth(1, args)) < 0)) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects (sym C_NAME) (i nfixed) metadata operands")})
				} else {
					cname := nth(1, nth(0, args))
					return alValues(nil, []any{alSym("trap"), "cap", alCat(op, " not supported in alien-air-eval interpreter: ", cname)})
				}
			case alSym("call.rt"):
				if ((xaireListLen(args) < 1) || (nth(1, nth(0, args)) == nil)) {
					return alValues(nil, []any{alSym("trap"), "arity", "call.rt expects runtime fn"})
				} else {
					rname := nth(1, nth(0, args))
					cfn := alGet(fmap, nth(1, nth(0, args)))
					ok, vals := xaireEvalOps(alTail(args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else if (!(cfn == nil)) {
						return xaireExecCall(cfn, vals, dsts, nil, st)
					} else if alEqual(rname, "rt_b_funcall") {
						if (xaireListLen(vals) < 1) {
							return alValues(nil, []any{alSym("trap"), "arity", "rt_b_funcall expects closure"})
						} else {
							return xaireExecCloCall(alHead(vals), alTail(vals), dsts, nil, st)
						}
					} else if alEqual(rname, "rt_b_apply") {
						if (xaireListLen(vals) < 2) {
							return alValues(nil, []any{alSym("trap"), "arity", "rt_b_apply expects closure and args"})
						} else {
							oka, fargs := xaireFlattenApplyArgs(alTail(vals), dgen, mem, nil)
							if (oka == nil) {
								return alValues(nil, fargs)
							} else {
								return xaireExecCloCall(alHead(vals), fargs, dsts, nil, st)
							}
						}
					} else if alEqual(rname, "rt_b_write_stdout") {
						return xaireExecWriteStdout(vals, dsts, nil, st)
					} else if alEqual(rname, "rt_b_xa_try") {
						return xaireExecXaTry(vals, dsts, nil, st)
					} else if alEqual(rname, "rt_b_map_fold") {
						return xaireExecMapFold(vals, dsts, nil, st)
					} else if alEqual(rname, "rt_b_force") {
						return xaireExecForce(vals, dsts, nil, st)
					} else if (alEqual(rname, "rt_b_vec_set") ||
						alEqual(rname, "rt_fbip_vec_set") ||
						alEqual(rname, "rt_b_put")) {
						return xaireExecVecSetOrPut(rname, vals, dsts, nil, st)
					} else {
						okr, rvals := xaireCallRt(rname, vals, st)
						if (okr == nil) {
							return alValues(nil, rvals)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, rvals, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("h.mv.call"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.mv.call expects target"})
				} else {
					a0 := nth(0, args)
					if (alEq(alHead(a0), alSym("imm-sym")) || alEq(alHead(a0), alSym("imm-str"))) {
						cname := nth(1, a0)
						callee := alGet(fmap, cname)
						if (callee == nil) {
							return alValues(nil, []any{alSym("trap"), "user", alCat("h.mv.call unknown fn: ", cname)})
						} else {
							ok, vals := xaireEvalOps(alTail(args), env, mdata, vt)
							if (ok == nil) {
								return alValues(nil, vals)
							} else {
								return xaireExecCall(callee, vals, dsts, nil, st)
							}
						}
					} else {
						ok, vals := xaireEvalOps(args, env, mdata, vt)
						if (ok == nil) {
							return alValues(nil, vals)
						} else {
							return xaireExecCloCall(alHead(vals), alTail(vals), dsts, nil, st)
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-L integer binary/overflow/unary ops, integer comparisons, `l.select` and width conversions.
// local
// !caps: (!io !try)
func xaireExecLInt(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("l.add"), alSym("l.sub"), alSym("l.mul"), alSym("l.and"), alSym("l.or"), alSym("l.xor"), alSym("l.shl"), alSym("l.shr"), alSym("l.sar"), alSym("l.sdiv"), alSym("l.udiv"), alSym("l.srem"), alSym("l.urem"), alSym("l.mulh"), alSym("l.umulh"), alSym("l.rotr32"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 2 args")})
				} else {
					w := func() any { if pairp(dsts) { return xaireTypeBits(nth(1, alHead(dsts))) }; return 64 }()
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok1, ia := xaireReqInt(nth(0, vals), op)
						if (ok1 == nil) {
							return alValues(nil, ia)
						} else {
							ok2, ib := xaireReqInt(nth(1, vals), op)
							if (ok2 == nil) {
								return alValues(nil, ib)
							} else {
								ok3, res := xaireEvalLInt2(op, ia, ib, w)
								if (ok3 == nil) {
									return alValues(nil, res)
								} else {
									ok4, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
									if (ok4 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							}
						}
					}
				}
			case alSym("l.add.ovf"), alSym("l.sub.ovf"), alSym("l.mul.ovf"), alSym("l.add.c"), alSym("l.sub.c"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 2 args")})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok1, ia := xaireReqInt(nth(0, vals), op)
						if (ok1 == nil) {
							return alValues(nil, ia)
						} else {
							ok2, ib := xaireReqInt(nth(1, vals), op)
							if (ok2 == nil) {
								return alValues(nil, ib)
							} else {
								ok3, res := xaireEvalLOvf(op, ia, ib)
								if (ok3 == nil) {
									return alValues(nil, res)
								} else {
									ok4, nenv := xaireBindDstsLoop(dsts, res, env, facts, chkf, dgen, mem, alAt(fn, 1))
									if (ok4 == nil) {
										return alValues(nil, nenv)
									} else {
										return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
									}
								}
							}
						}
					}
				}
			case alSym("l.not"), alSym("l.neg"), alSym("l.popcnt"), alSym("l.clz"), alSym("l.ctz"), alSym("l.bswap"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 1 arg")})
				} else {
					w := func() any { if pairp(dsts) { return xaireTypeBits(nth(1, alHead(dsts))) }; return 64 }()
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok1, a := xaireReqInt(nth(0, vals), op)
						if (ok1 == nil) {
							return alValues(nil, a)
						} else {
							rv := func() any {
								if alEqual(op, "l.not") {
									return xaireIntWrap(xaireU64Not(a, w), w)
								} else if alEqual(op, "l.neg") {
									return xaireIntWrap((0 - a), w)
								} else if alEqual(op, "l.popcnt") {
									return xairePopcnt(a, w)
								} else if alEqual(op, "l.clz") {
									return xaireClz64(a)
								} else if alEqual(op, "l.ctz") {
									return xaireCtz64(a)
								} else {
									return xaireBswap(a, w)
								}
							}()
							res := xaireMkIntTyped(
								rv,
								func() any { if pairp(dsts) { return nth(1, alHead(dsts)) }; return "i64" }(),
							)
							ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("l.eq"), alSym("l.ne"), alSym("l.lt"), alSym("l.le"), alSym("l.gt"), alSym("l.ge"), alSym("l.ult"), alSym("l.ule"), alSym("l.ugt"), alSym("l.uge"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 2 args")})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok1, ia := xaireReqInt(nth(0, vals), op)
						if (ok1 == nil) {
							return alValues(nil, ia)
						} else {
							ok2, ib := xaireReqInt(nth(1, vals), op)
							if (ok2 == nil) {
								return alValues(nil, ib)
							} else {
								res := xaireEvalLCmp(op, ia, ib)
								ok3, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok3 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						}
					}
				}
			case alSym("l.select"):
				if (xaireListLen(args) < 3) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.select expects 3 args"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						res := func() any { if alTruthy(xaireB1TrueP(nth(0, vals))) { return nth(1, vals) }; return nth(2, vals) }()
						ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
						if (ok2 == nil) {
							return alValues(nil, nenv)
						} else {
							return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
						}
					}
				}
			case alSym("l.zext"), alSym("l.sext"), alSym("l.trunc"):
				dty := func() any { if pairp(dsts) { return nth(1, alHead(dsts)) }; return "i64" }()
				mr := xaireExtractMtyAndRest(args, dty)
				mty := alHead(mr)
				rem := alTail(mr)
				if (xaireListLen(rem) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects 1 operand")})
				} else {
					sty := xaireOpValType(alHead(rem), vt)
					ok, vals := xaireEvalOps(rem, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok1, raw := xaireReqInt(nth(0, vals), op)
						if (ok1 == nil) {
							return alValues(nil, raw)
						} else {
							sw := xaireTypeBits(sty)
							dw := xaireTypeBits(mty)
							rv := func() any {
								if alEqual(op, "l.zext") {
									return xaireIntWrap(xaireUwrap(raw, sw), dw)
								} else if alEqual(op, "l.sext") {
									return xaireIntWrap(xaireIntWrap(raw, sw), dw)
								} else {
									return xaireIntWrap(xaireUwrap(raw, dw), dw)
								}
							}()
							res := xaireMkIntTyped(rv, mty)
							ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-L `l.bitcast`, `l.val.bits` tagged-word hashing, `l.fix.word` and the float arithmetic/conversion ops.
// local
// !caps: (!io !try)
func xaireExecLConv(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("l.bitcast"):
				dty := func() any { if pairp(dsts) { return nth(1, alHead(dsts)) }; return "i64" }()
				mr := xaireExtractMtyAndRest(args, dty)
				mty := alHead(mr)
				rem := alTail(mr)
				if (xaireListLen(rem) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.bitcast expects 1 operand"})
				} else {
					sty := xaireOpValType(alHead(rem), vt)
					ok, vals := xaireEvalOps(rem, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						v0 := nth(0, vals)
						okr, res := func() any {
			if (alEqual(mty, "f64") &&
				(alEqual(sty, "i64") || alTruthy(xaireTagHeadP(v0, alSym("xaire-i64"))))) {
				oki, iv := xaireReqInt(v0, op)
				if (oki == nil) {
					return alValues(nil, iv)
				} else {
					return alValues(true, xaireMkF64(xaireBitsToF64(iv)))
				}
			} else if (alEqual(mty, "i64") &&
				(alEqual(sty, "f64") || alTruthy(xaireTagHeadP(v0, alSym("xaire-f64"))))) {
				okf, fv := xaireReqF64(v0, op)
				if (okf == nil) {
					return alValues(nil, fv)
				} else {
					return alValues(true, xaireMkI64(xaireF64ToBits(fv)))
				}
			} else if (alEqual(mty, "f32") &&
				(alEqual(sty, "i32") || alTruthy(xaireTagHeadP(v0, alSym("xaire-i64"))))) {
				oki, iv := xaireReqInt(v0, op)
				if (oki == nil) {
					return alValues(nil, iv)
				} else {
					return alValues(true, xaireMkF64(xaireBits32ToF64(iv)))
				}
			} else if (alEqual(mty, "i32") &&
				(alEqual(sty, "f32") || alTruthy(xaireTagHeadP(v0, alSym("xaire-f64"))))) {
				okf, fv := xaireReqF64(v0, op)
				if (okf == nil) {
					return alValues(nil, fv)
				} else {
					return alValues(true, xaireMkIntTyped(xaireF64ToBits32(fv), "i32"))
				}
			} else if (alEqual(mty, "ptr") &&
				(alEqual(sty, "i64") || alTruthy(xaireTagHeadP(v0, alSym("xaire-i64"))))) {
				oki, iv := xaireReqInt(v0, op)
				if (oki == nil) {
					return alValues(nil, iv)
				} else {
					return alValues(true, xaireMkPtr(iv))
				}
			} else if (alEqual(mty, "i64") &&
				(alEqual(sty, "ptr") || alTruthy(xaireTagHeadP(v0, alSym("xaire-ptr"))))) {
				oki, iv := xaireReqInt(v0, op)
				if (oki == nil) {
					return alValues(nil, iv)
				} else {
					return alValues(true, xaireMkI64(iv))
				}
			} else if (alEqual(mty, "i64") && (alEqual(sty, "val") || (!alTruthy(xaireRawP(v0))))) {
				okd, dv := xaireDeref(v0, dgen)
				if (okd == nil) {
					return alValues(nil, dv)
				} else {
					return alValues(true, xaireMkI64(xaireValToWord64(dv)))
				}
			} else if (alEqual(mty, "val") &&
				(alEqual(sty, "i64") ||
					alTruthy(xaireTagHeadP(v0, alSym("xaire-i64"))) ||
					alTruthy(xaireTagHeadP(v0, alSym("xaire-ptr"))))) {
				oki, iv := xaireReqInt(v0, op)
				if (oki == nil) {
					return alValues(nil, iv)
				} else {
					return alValues(true, xaireWord64ToVal(xaireUwrap(iv, 64)))
				}
			} else {
				return alValues(true, v0)
			}
		}()
						if (okr == nil) {
							return alValues(nil, res)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("l.val.bits"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.val.bits expects 1 operand"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okd, dv := xaireDeref(nth(0, vals), dgen)
						if (okd == nil) {
							return alValues(nil, dv)
						} else {
							w64 := func() any {
								if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) ||
									alTruthy(xaireTagHeadP(dv, alSym("xaire-ptr"))) ||
									alTruthy(xaireTagHeadP(dv, alSym("xaire-i64"))) ||
									alTruthy(xaireTagHeadP(dv, alSym("xaire-f64"))) ||
									alTruthy(xaireTagHeadP(dv, alSym("xaire-b1"))) ||
									(dv == nil) ||
									alEq(dv, true) ||
									alTruthy(xaireFixnumP(dv))) {
									return xaireValToWord64(dv)
								} else if numberp(dv) {
									return ((xaireStrHash56(alCat("B:", alStr(dv))) * 8) + 6)
								} else if symbolp(dv) {
									return ((xaireStrHash56(alCat("S:", alStr(dv))) * 8) + 3)
								} else if stringp(dv) {
									return ((xaireStrHash56(alCat("T:", dv)) * 8) + 2)
								} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-clo"))) {
									return ((xaireStrHash56(alCat("C:", formatSexp(dv))) * 8) + 4)
								} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-hamt-fallback"))) {
									return 341
								} else if f64p(dv) {
									return ((xaireStrHash56(alCat("F:", alStr(xaireF64ToBits(dv)))) * 8) + 5)
								} else if (pairp(dv) && (!alTruthy(xaireRawP(dv))) && (!alTruthy(xaireSpecialValP(dv)))) {
									return ((xaireStrHash56(alCat("P:", xaireFormatVal(dv))) * 8) + 1)
								} else {
									okt, tg := xaireValTag(dv, dgen, mem)
									if (alTruthy(okt) && numberp(tg) && (tg >= 1) && (tg <= 6)) {
										return ((xaireStrHash56(alCat("V:", xaireFormatVal(dv))) * 8) + tg)
									} else {
										return 0
									}
								}
							}()
							ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkI64(w64)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("l.fix.word"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.fix.word expects 1 operand"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						oki, w := xaireReqInt(nth(0, vals), op)
						if (oki == nil) {
							return alValues(nil, w)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireFixWordToVal(w)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("l.fadd"), alSym("l.fsub"), alSym("l.fmul"), alSym("l.fdiv"), alSym("l.fsqrt"), alSym("l.ffloor"), alSym("l.fceil"), alSym("l.ftrunc"), alSym("l.fma"), alSym("l.fmsub"), alSym("l.fmin"), alSym("l.fmax"), alSym("l.cvt.i64.f64"), alSym("l.cvt.f64.i64"), alSym("l.cvt.f32.f64"), alSym("l.cvt.f64.f32"), alSym("l.f16.widen"), alSym("l.f16.narrow"):
				d0ty := func() any { if pairp(dsts) { return nth(1, alHead(dsts)) }; return "f64" }()
				ok, vals := xaireEvalOps(args, env, mdata, vt)
				if (ok == nil) {
					return alValues(nil, vals)
				} else {
					ok3, res := xaireEvalLFloat(op, vals, d0ty)
					if (ok3 == nil) {
						return alValues(nil, res)
					} else {
						ok4, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
						if (ok4 == nil) {
							return alValues(nil, nenv)
						} else {
							return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-L float compare, cycle counter, closure self, CPU feature probe and raw pointer/word conversions.
// local
// !caps: (!io !try)
func xaireExecLWord(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("l.fcmp"):
				hasP := (pairp(args) && alEq(alHead(alHead(args)), alSym("imm-sym")))
				pred := func() any { if alTruthy(hasP) { return nth(1, alHead(args)) }; return "eq" }()
				rem := func() any { if alTruthy(hasP) { return alTail(args) }; return args }()
				if (xaireListLen(rem) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.fcmp expects 2 float args"})
				} else {
					ok, vals := xaireEvalOps(rem, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok1, fa := xaireReqF64(nth(0, vals), op)
						if (ok1 == nil) {
							return alValues(nil, fa)
						} else {
							ok2, fb := xaireReqF64(nth(1, vals), op)
							if (ok2 == nil) {
								return alValues(nil, fb)
							} else {
								res := xaireMkB1(xaireFcmp(pred, fa, fb))
								ok3, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok3 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						}
					}
				}
			case alSym("l.cycles"):
				ok2, nenv := xaireBindDstsLoop(
			dsts,
			[]any{xaireMkI64(xaireStCyc(st))},
			env,
			facts,
			chkf,
			dgen,
			mem,
			alAt(fn, 1),
		)
				if (ok2 == nil) {
					return alValues(nil, nenv)
				} else {
					return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
				}
			case alSym("l.clo.self"):
				cclo := xaireStCurClo(st)
				if (cclo == nil) {
					return alValues(nil, []any{alSym("trap"), "type", "l.clo.self called outside closure invocation"})
				} else {
					ok2, nenv := xaireBindDstsLoop(dsts, []any{cclo}, env, facts, chkf, dgen, mem, alAt(fn, 1))
					if (ok2 == nil) {
						return alValues(nil, nenv)
					} else {
						return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
					}
				}
			case alSym("l.cpu.has"):
				if ((xaireListLen(args) < 1) || (nth(1, nth(0, args)) == nil)) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.cpu.has expects feature name"})
				} else {
					feat := nth(1, nth(0, args))
					ok2, nenv := xaireBindDstsLoop(
			dsts,
			[]any{xaireMkB1(xaireCpuHasP(feat))},
			env,
			facts,
			chkf,
			dgen,
			mem,
			alAt(fn, 1),
		)
					if (ok2 == nil) {
						return alValues(nil, nenv)
					} else {
						return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
					}
				}
			case alSym("l.ptr.to.i64"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.ptr.to.i64 expects 1 operand"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						oki, iv := xaireReqInt(nth(0, vals), op)
						if (oki == nil) {
							return alValues(nil, iv)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkI64(iv)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("l.i64.to.ptr"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.i64.to.ptr expects 1 operand"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						oki, iv := xaireReqInt(nth(0, vals), op)
						if (oki == nil) {
							return alValues(nil, iv)
						} else {
							ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkPtr(iv)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			case alSym("l.ptr.add"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.ptr.add expects 2 operands"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						okb, b := xaireReqInt(nth(0, vals), op)
						if (okb == nil) {
							return alValues(nil, b)
						} else {
							oko, off := xaireReqInt(nth(1, vals), op)
							if (oko == nil) {
								return alValues(nil, off)
							} else {
								ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkPtr((b + off))}, env, facts, chkf, dgen, mem, alAt(fn, 1))
								if (ok2 == nil) {
									return alValues(nil, nenv)
								} else {
									return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
								}
							}
						}
					}
				}
			case alSym("l.val.from.i64"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.val.from.i64 expects 1 operand"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						oki, w := xaireReqInt(nth(0, vals), op)
						if (oki == nil) {
							return alValues(nil, w)
						} else {
							ok2, nenv := xaireBindDstsLoop(
			dsts,
			[]any{xaireWord64ToVal(xaireUwrap(w, 64))},
			env,
			facts,
			chkf,
			dgen,
			mem,
			alAt(fn, 1),
		)
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
							}
						}
					}
				}
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// AIR-L heap pointer/limit and frame pointer access, symbol addresses, `l.alloca`, icache flush,
// fences and the trapping `l.sys`.
// local
// !caps: (!io !try)
func xaireExecLRt(inst XaaeAnyList, st XaaeState) any {
	return xaireWithInstCtx(
		func() any {
			__xar_case_k := alHead(inst)
			switch __xar_case_k {
			case alSym("l.hp.get"):
				ok2, nenv := xaireBindDstsLoop(
			dsts,
			[]any{xaireMkI64(xaireStHp(st))},
			env,
			facts,
			chkf,
			dgen,
			mem,
			alAt(fn, 1),
		)
				if (ok2 == nil) {
					return alValues(nil, nenv)
				} else {
					return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
				}
			case alSym("l.hp.set"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.hp.set expects 1 operand"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						oki, nhp := xaireReqInt(nth(0, vals), op)
						if (oki == nil) {
							return alValues(nil, nhp)
						} else {
							return alValues(true, xaireStWithMem(
								st,
								alWrap((pc + 1)),
								env,
								xaireStAgen(st),
								mem,
								xaireUwrap(nhp, 64),
								xaireStTc(st),
								1,
								xaireStAsize(st),
							))
						}
					}
				}
			case alSym("l.hl.get"):
				tc := xaireStTc(st)
				hl0 := alGet(tc, -1)
				hl := func() any {
					if numberp(hl0) {
						return hl0
					} else {
						ne := alGet(tc, 24)
						if numberp(ne) {
							return ne
						} else {
							return 268500992
						}
					}
				}()
				ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkI64(hl)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
				if (ok2 == nil) {
					return alValues(nil, nenv)
				} else {
					return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
				}
			case alSym("l.hl.set"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.hl.set expects 1 operand"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						oki, nhl := xaireReqInt(nth(0, vals), op)
						if (oki == nil) {
							return alValues(nil, nhl)
						} else {
							ntc := alPut(xaireStTc(st), -1, xaireUwrap(nhl, 64))
							return alValues(true, xaireStWithMem(
								st,
								alWrap((pc + 1)),
								env,
								xaireStAgen(st),
								mem,
								xaireStHp(st),
								ntc,
								1,
								xaireStAsize(st),
							))
						}
					}
				}
			case alSym("l.fp.get"):
				fp := (140737488355328 - ((1 + xaireStCfid(st)) * 64))
				ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkI64(fp)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
				if (ok2 == nil) {
					return alValues(nil, nenv)
				} else {
					return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
				}
			case alSym("l.sym.addr"):
				if ((xaireListLen(args) < 1) ||
					(!(alEq(alHead(nth(0, args)), alSym("imm-sym")))) ||
					(!(stringp(nth(1, nth(0, args)))))) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.sym.addr expects (sym LABEL)"})
				} else {
					sname := nth(1, nth(0, args))
					addr := (4194304 + (xaireStrHash56(alCat("SYM:", sname)) * 8))
					ok2, nenv := xaireBindDstsLoop(dsts, []any{xaireMkI64(addr)}, env, facts, chkf, dgen, mem, alAt(fn, 1))
					if (ok2 == nil) {
						return alValues(nil, nenv)
					} else {
						return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), nenv))
					}
				}
			case alSym("l.alloca"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.alloca expects 1 operand"})
				} else {
					a0 := nth(0, args)
					if (!(alEq(alHead(a0), alSym("imm-i")))) {
						return alValues(nil, []any{alSym("trap"), "type", "l.alloca expects immediate integer size"})
					} else {
						sz := nth(1, a0)
						if ((!numberp(sz)) || f64p(sz) || (sz < 1) || (sz > 65536)) {
							return alValues(nil, []any{alSym("trap"), "bounds", "l.alloca size must be in 1..65536"})
						} else if ((xaireStFuel(st) - 1) < 0) {
							return alValues(nil, []any{alSym("trap"), "fuel", "l.alloca fuel limit exhausted"})
						} else {
							asz := (alDiv((sz + 15), 16) * 16)
							tc := xaireStTc(st)
							base := alMapGetOr(tc, -2, 536870912)
							nsp := (base + asz)
							m1 := xaireZeroMemLoop(mem, base, 0, asz)
							ntc := alPut(tc, -2, nsp)
							res := xaireMkPtr(base)
							ok2, nenv := xaireBindDstsLoop(dsts, []any{res}, env, facts, chkf, dgen, m1, alAt(fn, 1))
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, xaireStWithMem(
									st,
									alWrap((pc + 1)),
									nenv,
									xaireStAgen(st),
									m1,
									xaireStHp(st),
									ntc,
									1,
									xaireStAsize(st),
								))
							}
						}
					}
				}
			case alSym("l.icache.flush"):
				if (xaireListLen(args) < 2) {
					return alValues(nil, []any{alSym("trap"), "arity", "l.icache.flush expects 2 operands"})
				} else {
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						ok0, _b := xaireReqInt(nth(0, vals), op)
						if (ok0 == nil) {
							return alValues(nil, _b)
						} else {
							ok1, _l := xaireReqInt(nth(1, vals), op)
							if (ok1 == nil) {
								return alValues(nil, _l)
							} else {
								return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), env))
							}
						}
					}
				}
			case alSym("l.fence"), alSym("l.spin-hint"):
				return alValues(true, xaireStWithPc(st, fn, blk, alWrap((pc + 1)), env))
			case alSym("l.sys"):
				sname := func() any { if (pairp(args) && stringp(nth(1, nth(0, args)))) { return nth(1, nth(0, args)) }; return "" }()
				return alValues(nil, []any{alSym("trap"), "cap", alCat("l.sys syscall not permitted in interpreter: ", sname)})
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", op)})
			}
		}(),
	)
}

// Main instruction dispatcher: routes one AIR-H or AIR-L non-terminator instruction to its opcode-group
// handler, returning updated state or a trap (unknown opcodes trap as `user`).
// local
// !caps: (!io !try)
func xaireExecInst(inst XaaeAnyList, st XaaeState) any {
	__xar_case_k := alHead(inst)
	switch __xar_case_k {
	case alSym("h.const"), alSym("h.null?"), alSym("h.is"), alSym("h.check"), alSym("h.refine"):
		return xaireExecHPred(inst, st)
	case alSym("h.add"), alSym("h.sub"), alSym("h.mul"), alSym("h.div"), alSym("h.mod"), alSym("h.fx.add"), alSym("h.fx.sub"), alSym("h.fx.mul"), alSym("h.fx.div"), alSym("h.fx.mod"), alSym("h.fx.and"), alSym("h.fx.or"), alSym("h.fx.xor"), alSym("h.fx.shl"), alSym("h.fx.shr"), alSym("h.lt"), alSym("h.le"), alSym("h.gt"), alSym("h.ge"), alSym("h.num.eq"), alSym("h.fx.eq"), alSym("h.fx.lt"), alSym("h.fx.le"), alSym("h.fx.gt"), alSym("h.fx.ge"), alSym("h.eq"), alSym("h.ne"), alSym("h.equal"), alSym("h.f64.box"), alSym("h.f64.unbox"), alSym("h.cons"), alSym("h.car"), alSym("h.cdr"):
		return xaireExecHArith(inst, st)
	case alSym("h.vec.new"), alSym("h.vec.len"), alSym("h.vec.ref"):
		return xaireExecHVec(inst, st)
	case alSym("h.vec.set"), alSym("h.vec.set.reuse"), alSym("h.str.len"), alSym("h.str.byte"), alSym("h.str.cat"):
		return xaireExecHVecSetStr(inst, st)
	case alSym("h.map.get"), alSym("h.map.put"), alSym("h.map.put.reuse"), alSym("h.rev.reuse"), alSym("h.struct.new"), alSym("h.struct.get"), alSym("h.clo.new"):
		return xaireExecHMapStruct(inst, st)
	case alSym("h.catch.enter"), alSym("h.catch.exit"), alSym("h.arena.enter"), alSym("h.arena.exit"), alSym("h.fuel"):
		return xaireExecHRegion(inst, st)
	case alSym("h.case"), alSym("call"), alSym("call.u"), alSym("call.clo"), alSym("call.ext"), alSym("call.ext.raw"), alSym("call.rt"), alSym("h.mv.call"):
		return xaireExecHCalls(inst, st)
	case alSym("l.add"), alSym("l.sub"), alSym("l.mul"), alSym("l.and"), alSym("l.or"), alSym("l.xor"), alSym("l.shl"), alSym("l.shr"), alSym("l.sar"), alSym("l.sdiv"), alSym("l.udiv"), alSym("l.srem"), alSym("l.urem"), alSym("l.mulh"), alSym("l.umulh"), alSym("l.rotr32"), alSym("l.add.ovf"), alSym("l.sub.ovf"), alSym("l.mul.ovf"), alSym("l.add.c"), alSym("l.sub.c"), alSym("l.not"), alSym("l.neg"), alSym("l.popcnt"), alSym("l.clz"), alSym("l.ctz"), alSym("l.bswap"), alSym("l.eq"), alSym("l.ne"), alSym("l.lt"), alSym("l.le"), alSym("l.gt"), alSym("l.ge"), alSym("l.ult"), alSym("l.ule"), alSym("l.ugt"), alSym("l.uge"), alSym("l.select"), alSym("l.zext"), alSym("l.sext"), alSym("l.trunc"):
		return xaireExecLInt(inst, st)
	case alSym("l.bitcast"), alSym("l.val.bits"), alSym("l.fix.word"), alSym("l.fadd"), alSym("l.fsub"), alSym("l.fmul"), alSym("l.fdiv"), alSym("l.fsqrt"), alSym("l.ffloor"), alSym("l.fceil"), alSym("l.ftrunc"), alSym("l.fma"), alSym("l.fmsub"), alSym("l.fmin"), alSym("l.fmax"), alSym("l.cvt.i64.f64"), alSym("l.cvt.f64.i64"), alSym("l.cvt.f32.f64"), alSym("l.cvt.f64.f32"), alSym("l.f16.widen"), alSym("l.f16.narrow"):
		return xaireExecLConv(inst, st)
	case alSym("l.fcmp"), alSym("l.cycles"), alSym("l.clo.self"), alSym("l.cpu.has"), alSym("l.ptr.to.i64"), alSym("l.i64.to.ptr"), alSym("l.ptr.add"), alSym("l.val.from.i64"):
		return xaireExecLWord(inst, st)
	case alSym("l.hp.get"), alSym("l.hp.set"), alSym("l.hl.get"), alSym("l.hl.set"), alSym("l.fp.get"), alSym("l.sym.addr"), alSym("l.alloca"), alSym("l.icache.flush"), alSym("l.fence"), alSym("l.spin-hint"), alSym("l.sys"):
		return xaireExecLRt(inst, st)
	case alSym("l.alloc"), alSym("l.alloc.fill"), alSym("l.tag"), alSym("l.addr"), alSym("l.load"), alSym("l.load.imm"), alSym("l.load.vol"), alSym("l.store"), alSym("l.store.vol"), alSym("l.loadx"), alSym("l.storex"), alSym("l.store.wb"), alSym("l.memcpy"), alSym("l.memset"), alSym("l.tc.load"), alSym("l.tc.store"), alSym("l.load.acq"), alSym("l.load.sc"), alSym("l.store.rel"), alSym("l.store.sc"), alSym("l.cas"), alSym("l.xchg"), alSym("l.xadd"):
		return xaireEvalLMem(inst, st)
	case alSym("v.load"), alSym("v.store"), alSym("v.add"), alSym("v.sub"), alSym("v.mul"), alSym("v.div"), alSym("v.sqrt"), alSym("v.min"), alSym("v.max"), alSym("v.fma"), alSym("v.sdot"), alSym("v.f16.widen"), alSym("v.f16.narrow"), alSym("v.broadcast"), alSym("v.cmpeq"), alSym("v.cmpgt"), alSym("v.movemask"), alSym("v.reduce"), alSym("v.or"), alSym("v.and"), alSym("v.xor"), alSym("v.widen"), alSym("v.extract"), alSym("v.zeroupper"):
		return xaireEvalSimd(inst, st)
	default:
		return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported instruction: ", nth(2, inst))})
	}
}

// Truncates excess multi-value results or pads missing slots with `nil` to match an exact target arity.
func xaireFitMvVals(xs XaaeAnyList, n int64, acc XaaeAnyList) XaaeAnyList {
	if (n <= 0) {
		return reverse(acc)
	} else if (xs == nil) {
		return xaireFitMvVals(nil, (n - 1), alCons(nil, acc))
	} else {
		return xaireFitMvVals(alTail(xs), (n - 1), alCons(alHead(xs), acc))
	}
}

// Pops any arenas owned by a returning call frame and marks their generations dead in `dead-gens`.
func xaireDropArenasForFrame(astk XaaeArenaStack, dgen XaaeGenSet, cfid int64) struct{ Head XaaeArenaStack; Tail XaaeGenSet } {
	if (pairp(astk) && (alTail(alHead(astk)) == cfid)) {
		return xaireDropArenasForFrame(alTail(astk), alPut(dgen, alHead(alHead(astk)), true), cfid)
	} else {
		return struct{ Head XaaeArenaStack; Tail XaaeGenSet }{Head: astk, Tail: dgen}
	}
}

// Resolves a `catch-result-count` attribute (literal count, prior `call`, `handler`, or `join`) for exact MV propagation.
func xaireResultCountAttr(attrs XaaeAnyList, args XaaeAnyList, env XaaeEnvMap) any {
	if (attrs == nil) {
		return nil
	} else {
		a := alHead(attrs)
		if alEqual(alHead(a), "catch-result-count") {
			v := nth(1, a)
			if (numberp(v) && (!f64p(v)) && (v >= 0) && (v <= 8)) {
				return v
			} else if (alEqual(v, "call") && pairp(args) && alEq(alHead(alHead(args)), alSym("var"))) {
				return xaireReadResultCount(env, alSym("xaire-call-results"), nth(1, alHead(args)))
			} else if (pairp(v) && pairp(alTail(v)) && stringp(nth(1, v))) {
				if alEqual(alHead(v), "handler") {
					return xaireReadResultCount(env, alSym("xaire-catch-results"), nth(1, v))
				} else if alEqual(alHead(v), "join") {
					return xaireReadResultCount(env, alSym("xaire-join-results"), nth(1, v))
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return xaireResultCountAttr(alTail(attrs), args, env)
		}
	}
}

// Slices a returned value list down to the dynamic result count when fewer values were produced than static slots.
func xaireTakeResultCount(vals XaaeAnyList, count any) XaaeAnyList {
	n := xaireListLen(vals)
	if ((count == nil) || (count >= n)) {
		return vals
	} else {
		return xaireFitMvVals(vals, count, nil)
	}
}

// Reads a `catch-result-handler` attribute on `ret` to forward the dynamic MV count delivered to that catch handler.
func xaireRetResultCount(attrs XaaeAnyList, env XaaeEnvMap) any {
	if (attrs == nil) {
		return nil
	} else {
		a := alHead(attrs)
		if alEqual(alHead(a), "catch-result-handler") {
			handler := nth(1, a)
			if stringp(handler) {
				return xaireReadResultCount(env, alSym("xaire-catch-results"), handler)
			} else {
				return nil
			}
		} else {
			return xaireRetResultCount(alTail(attrs), env)
		}
	}
}

// Binds the terminator operands and interpreter state fields shared by `xaire-exec-term` and
// its extracted terminator handlers (expects `term` and `st` in scope).
// macro
func xaireWithTermCtx(body ...any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("op"), alList(alSym("nth"), 1, alSym("term"))), alList(alSym("args"), alList(alSym("nth"), 2, alSym("term"))), alList(alSym("fn"), alList(alSym("xaire-st-fn"), alSym("st"))), alList(alSym("env"), alList(alSym("xaire-st-env"), alSym("st"))), alList(alSym("vt"), alList(alSym("at"), alSym("fn"), 6)), alList(alSym("dgen"), alList(alSym("xaire-st-dgen"), alSym("st"))), alList(alSym("mem"), alList(alSym("xaire-st-mem"), alSym("st"))), alList(alSym("chkf"), alList(alSym("xaire-st-chkf"), alSym("st"))), alList(alSym("mdata"), alList(alSym("xaire-st-data"), alSym("st"))), alList(alSym("fmap"), alList(alSym("xaire-st-fmap"), alSym("st")))), alUnquoteSplice(body)))
}

// `ret` terminator: forwards dynamic MV counts, applies frame return guards and resumes the
// caller frame (dropping its catches and arenas) or finishes the program.
// local
// !caps: (!io !try)
func xaireTermRet(term XaaeAnyList, st XaaeState) any {
	return xaireWithTermCtx(
		func() any {
			ok, vals := xaireEvalOps(args, env, mdata, vt)
			if (ok == nil) {
				return alValues(nil, vals)
			} else {
				attrs := nth(3, term)
				count := alOr(
					xaireResultCountAttr(attrs, args, env),
					func() any {
						return xaireRetResultCount(attrs, env)
					},
				)
				rvals := xaireTakeResultCount(vals, count)
				cstk := xaireStCstk(st)
				if (cstk == nil) {
					return alValues(nil, alCons(alSym("done"), xaireReifyMemList(rvals, mem, dgen, nil)))
				} else {
					fr := alHead(cstk)
					rgs := nth(8, fr)
					if (alEq(alHead(fr), alSym("try-frame")) || alEq(alHead(fr), alSym("fold-frame"))) {
						return xaireReturnRvals(rvals, nil, true, st)
					} else {
						okrg, rvals1 := xaireApplyFrameRgs(rgs, rvals, dgen, mem)
						if (okrg == nil) {
							return alValues(nil, rvals1)
						} else if alEq(alHead(fr), alSym("root-rg")) {
							return alValues(nil, alCons(alSym("done"), xaireReifyMemList(rvals1, mem, dgen, nil)))
						} else {
							rfn := nth(0, fr)
							rblk := nth(1, fr)
							rpc := nth(2, fr)
							renv := nth(3, fr)
							rdsts := nth(4, fr)
							rfid := nth(5, fr)
							rclo := nth(6, fr)
							nkstk := xaireDropCatchesForFrame(xaireStKstk(st), rfid)
							ad := xaireDropArenasForFrame(xaireStAstk(st), dgen, xaireStCfid(st))
							nastk := alHead(ad)
							ndgen := alTail(ad)
							rins := alVecRef(alAt(rblk, 3), alWrap((rpc - 1)))
							rfacts := nth(4, rins)
							ok2, nenv := func() any {
			if (rdsts == nil) {
				return alValues(true, renv)
			} else {
				return xaireBindDstsLoop(
					rdsts,
					func() any { if alTruthy(nth(7, fr)) { return xaireFitMvVals(rvals1, xaireListLen(rdsts), nil) }; return rvals1 }(),
					xaireSaveCallResultCount(rdsts, rvals1, renv),
					rfacts,
					chkf,
					ndgen,
					mem,
					alAt(rfn, 1),
				)
			}
		}()
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, []any{
									rfn,
									rblk,
									rpc,
									nenv,
									alTail(cstk),
									nkstk,
									nastk,
									alVecRef(st, 7),
									ndgen,
									alVecRef(st, 9),
									mem,
									alVecRef(st, 11),
									alVecRef(st, 12),
									(alVecRef(st, 13) - 1),
									(alVecRef(st, 14) + 1),
									mdata,
									fmap,
									chkf,
									alVecRef(st, 18),
									rfid,
									alVecRef(st, 20),
									rclo,
								})
							}
						}
					}
				}
			}
		}(),
	)
}

// `tailcall.rt` terminator: rejects tail calls inside active catch/arena regions, then
// dispatches to a defined fn, closure helper or runtime routine in tail position.
// local
// !caps: (!io !try)
func xaireTermTailcallRt(term XaaeAnyList, st XaaeState) any {
	return xaireWithTermCtx(
		func() any {
			if ((xaireListLen(args) < 1) || (nth(1, nth(0, args)) == nil)) {
				return alValues(nil, []any{alSym("trap"), "arity", "tailcall.rt expects runtime fn"})
			} else {
				cfid := xaireStCfid(st)
				kstk := xaireStKstk(st)
				astk := xaireStAstk(st)
				rg := xaireTermRetguard(nth(3, term))
				if ((pairp(kstk) && (nth(0, alHead(kstk)) == cfid)) ||
					(pairp(astk) && (alTail(alHead(astk)) == cfid))) {
					return alValues(nil, []any{alSym("trap"), "user", "tailcall.rt illegal inside active catch or arena region"})
				} else {
					rname := nth(1, nth(0, args))
					cfn := alGet(fmap, nth(1, nth(0, args)))
					st1 := xairePushTailRg(rg, st)
					ok, vals := xaireEvalOps(alTail(args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else if (!(cfn == nil)) {
						return xaireExecCall(cfn, vals, nil, true, st1)
					} else if alEqual(rname, "rt_b_funcall") {
						if (xaireListLen(vals) < 1) {
							return alValues(nil, []any{alSym("trap"), "arity", "rt_b_funcall expects closure"})
						} else {
							return xaireExecCloCall(alHead(vals), alTail(vals), nil, true, st1)
						}
					} else if alEqual(rname, "rt_b_apply") {
						if (xaireListLen(vals) < 2) {
							return alValues(nil, []any{alSym("trap"), "arity", "rt_b_apply expects closure and args"})
						} else {
							oka, fargs := xaireFlattenApplyArgs(alTail(vals), dgen, mem, nil)
							if (oka == nil) {
								return alValues(nil, fargs)
							} else {
								return xaireExecCloCall(alHead(vals), fargs, nil, true, st1)
							}
						}
					} else if alEqual(rname, "rt_b_write_stdout") {
						return xaireExecWriteStdout(vals, nil, true, st1)
					} else if alEqual(rname, "rt_b_xa_try") {
						return xaireExecXaTry(vals, nil, true, st1)
					} else if alEqual(rname, "rt_b_map_fold") {
						return xaireExecMapFold(vals, nil, true, st1)
					} else if alEqual(rname, "rt_b_force") {
						return xaireExecForce(vals, nil, true, st1)
					} else if (alEqual(rname, "rt_b_vec_set") ||
						alEqual(rname, "rt_fbip_vec_set") ||
						alEqual(rname, "rt_b_put")) {
						return xaireExecVecSetOrPut(rname, vals, nil, true, st1)
					} else {
						okr, rvals := xaireCallRt(rname, vals, st1)
						if (okr == nil) {
							return alValues(nil, rvals)
						} else {
							return xaireReturnRvals(rvals, nil, true, st1)
						}
					}
				}
			}
		}(),
	)
}

// `h.catch-ret` terminator: unwinds calls and arenas to the innermost catch frame, evacuates
// the values and enters its handler block with exact MV binding.
// local
// !caps: (!io !try)
func xaireTermCatchRet(term XaaeAnyList, st XaaeState) any {
	return xaireWithTermCtx(
		func() any {
			if (xaireStKstk(st) == nil) {
				return alValues(nil, []any{alSym("trap"), "user", "h.catch-ret with no active catch frame"})
			} else {
				ok, vals := xaireEvalOps(args, env, mdata, vt)
				if (ok == nil) {
					return alValues(nil, vals)
				} else {
					rvals := xaireTakeResultCount(vals, xaireResultCountAttr(nth(3, term), args, env))
					cf := alHead(xaireStKstk(st))
					nkstk := alTail(xaireStKstk(st))
					targetFid := nth(0, cf)
					targetFn := nth(1, cf)
					hname := nth(2, cf)
					senv := nth(3, cf)
					sadepth := nth(4, cf)
					extra := nth(5, cf)
					sclo := nth(6, cf)
					ncstk := xaireUnwindCstkTo(xaireStCstk(st), targetFid)
					outerAstk := xaireUnwindArenasTo(xaireStAstk(st), sadepth, dgen)
					nastk := alHead(outerAstk)
					ndgen := alTail(outerAstk)
					outerGen := func() any { if (nastk == nil) { return 0 }; return alHead(alHead(nastk)) }()
					evst := []any{mem, xaireStHp(st), xaireStAgen(st), xaireStAsize(st)}
					oke, eres := xaireEvacuateList(rvals, dgen, outerGen, evst, nil)
					if (oke == nil) {
						return alValues(nil, eres)
					} else {
						evacVals := alHead(eres)
						nev := alTail(eres)
						nmem := nth(0, nev)
						nhp := nth(1, nev)
						nagen := nth(2, nev)
						nasize := nth(3, nev)
						hblk := alGet(alAt(targetFn, 4), hname)
						if (hblk == nil) {
							return alValues(nil, []any{alSym("trap"), "user", alCat("catch handler block not found: ", hname)})
						} else {
							hparams := alAt(hblk, 2)
							np := xaireListLen(hparams)
							nv := xaireListLen(evacVals)
							ne := xaireListLen(extra)
							cand := func() any {
								if (np == 0) {
									return nil
								} else if ((ne > 0) && (np == nv)) {
									return evacVals
								} else if (ne > 0) {
									return xaireAppend(extra, evacVals)
								} else {
									return evacVals
								}
							}()
							bindVals := func() any { if (np == 0) { return nil }; return xaireFitMvVals(cand, np, nil) }()
							henv := xaireSaveResultCount(senv, alSym("xaire-catch-results"), hname, nv)
							ok2, nenv := xaireBindParamsLoop(
			hparams,
			bindVals,
			henv,
			chkf,
			ndgen,
			nmem,
			alCat(alAt(targetFn, 1), ":", hname),
		)
							if (ok2 == nil) {
								return alValues(nil, nenv)
							} else {
								return alValues(true, []any{
									targetFn,
									hblk,
									0,
									nenv,
									ncstk,
									nkstk,
									nastk,
									alVecRef(st, 7),
									ndgen,
									nagen,
									nmem,
									nhp,
									alVecRef(st, 12),
									(alVecRef(st, 13) - 1),
									(alVecRef(st, 14) + 1),
									mdata,
									fmap,
									chkf,
									alVecRef(st, 18),
									targetFid,
									nasize,
									sclo,
								})
							}
						}
					}
				}
			}
		}(),
	)
}

// Main terminator dispatcher for `jump`, `br`, `switch`, `tailcall`/`tailcall.clo`, `trap`, `h.case` and
// `unreachable`, routing `ret`, `tailcall.rt` and `h.catch-ret` to their `xaire-term-*` handlers.
// local
// !caps: (!io !try)
func xaireExecTerm(term XaaeAnyList, st XaaeState) any {
	return xaireWithTermCtx(
		func() any {
			__xar_case_k := alHead(term)
			switch __xar_case_k {
			case alSym("jump"):
				if ((xaireListLen(args) < 1) || (!(alEq(alHead(nth(0, args)), alSym("blk-ref"))))) {
					return alValues(nil, []any{alSym("trap"), "arity", "jump expects block ref"})
				} else {
					bref := nth(0, args)
					bname := nth(1, bref)
					bargs := nth(2, bref)
					attrs := nth(3, term)
					count := func() any { if (attrs == nil) { return nil }; return xaireResultCountAttr(attrs, bargs, env) }()
					nst := func() any {
						if ((count == nil) && (xaireReadResultCount(env, alSym("xaire-join-results"), bname) == nil)) {
							return st
						} else {
							return xaireStWithPc(
								st,
								fn,
								xaireStBlk(st),
								xaireStPc(st),
								xaireSaveResultCount(env, alSym("xaire-join-results"), bname, count),
							)
						}
					}()
					return xaireJumpToBlk(nst, fn, bname, bargs)
				}
			case alSym("br"):
				if (xaireListLen(args) < 3) {
					return alValues(nil, []any{alSym("trap"), "arity", "br expects cond and 2 targets"})
				} else {
					ok, cnd := xaireEvalOp(nth(0, args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, cnd)
					} else {
						bref := func() any { if alTruthy(xaireB1TrueP(cnd)) { return nth(1, args) }; return nth(2, args) }()
						return xaireJumpToBlk(st, fn, nth(1, bref), nth(2, bref))
					}
				}
			case alSym("switch"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "switch expects scrutinee"})
				} else {
					ok, v0 := xaireEvalOp(nth(0, args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, v0)
					} else {
						okd, dv := xaireDeref(v0, dgen)
						if (okd == nil) {
							return alValues(nil, dv)
						} else {
							bref := xaireMatchCaseArms(dv, alTail(args), dgen)
							if (bref == nil) {
								return alValues(nil, []any{alSym("trap"), "bounds", "switch: no default block"})
							} else {
								return xaireJumpToBlk(st, fn, nth(1, bref), nth(2, bref))
							}
						}
					}
				}
			case alSym("ret"):
				return xaireTermRet(term, st)
			case alSym("tailcall"), alSym("tailcall.u"):
				if ((xaireListLen(args) < 1) || (nth(1, nth(0, args)) == nil)) {
					return alValues(nil, []any{alSym("trap"), "arity", alCat(op, " expects callee")})
				} else {
					cname := nth(1, nth(0, args))
					callee := alGet(fmap, cname)
					rg := xaireTermRetguard(nth(3, term))
					if (callee == nil) {
						return alValues(nil, []any{alSym("trap"), "user", alCat("tailcall unknown fn: ", cname)})
					} else {
						ok, vals := xaireEvalOps(alTail(args), env, mdata, vt)
						if (ok == nil) {
							return alValues(nil, vals)
						} else {
							return xaireExecCall(callee, vals, nil, true, xairePushTailRg(rg, st))
						}
					}
				}
			case alSym("tailcall.clo"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "tailcall.clo expects closure"})
				} else {
					rg := xaireTermRetguard(nth(3, term))
					ok, vals := xaireEvalOps(args, env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, vals)
					} else {
						return xaireExecCloCall(alHead(vals), alTail(vals), nil, true, xairePushTailRg(rg, st))
					}
				}
			case alSym("tailcall.rt"):
				return xaireTermTailcallRt(term, st)
			case alSym("h.catch-ret"):
				return xaireTermCatchRet(term, st)
			case alSym("trap"):
				kind := func() any { if (pairp(args) && stringp(nth(1, nth(0, args)))) { return nth(1, nth(0, args)) }; return "user" }()
				ok, rvals := func() any { if pairp(args) { return xaireEvalOps(alTail(args), env, mdata, vt) }; return alValues(true, nil) }()
				if (ok == nil) {
					return alValues(nil, rvals)
				} else if (rvals == nil) {
					return alValues(nil, []any{alSym("trap"), kind, kind})
				} else {
					okf, parts := xaireFmtTrapVals(rvals, dgen, mem, nil)
					if (okf == nil) {
						return alValues(nil, parts)
					} else {
						return alValues(nil, []any{alSym("trap"), kind, xaireJoinSp(parts)})
					}
				}
			case alSym("h.case"):
				if (xaireListLen(args) < 1) {
					return alValues(nil, []any{alSym("trap"), "arity", "h.case expects scrutinee"})
				} else {
					ok, v0 := xaireEvalOp(nth(0, args), env, mdata, vt)
					if (ok == nil) {
						return alValues(nil, v0)
					} else {
						okd, dv := xaireDeref(v0, dgen)
						if (okd == nil) {
							return alValues(nil, dv)
						} else {
							bref := xaireMatchCaseArms(dv, alTail(args), dgen)
							if (bref == nil) {
								return alValues(nil, []any{alSym("trap"), "bounds", "h.case: no matching arm and no default"})
							} else {
								return xaireJumpToBlk(st, fn, nth(1, bref), nth(2, bref))
							}
						}
					}
				}
			case alSym("unreachable"):
				return alValues(nil, []any{alSym("trap"), "user", "reached unreachable"})
			default:
				return alValues(nil, []any{alSym("trap"), "user", alCat("unsupported terminator: ", op)})
			}
		}(),
	)
}

// Unwinds the call stack down to the frame owning a `h.catch-ret` target handler, never crossing a `'try-frame`.
func xaireUnwindCstkTo(cstk XaaeAnyList, targetFid int64) XaaeAnyList {
	if (cstk == nil) {
		return nil
	} else {
		fr := alHead(cstk)
		if (alEq(alHead(fr), alSym("root-rg")) ||
			alEq(alHead(fr), alSym("try-frame")) ||
			(nth(5, fr) < targetFid)) {
			return cstk
		} else {
			return xaireUnwindCstkTo(alTail(cstk), targetFid)
		}
	}
}

// Formats a list of runtime values via `xaire-format-val` for multi-value output and trap messages.
func xaireFmtValsList(vals XaaeAnyList, acc XaaeStrList) XaaeStrList {
	return xaireListMapLoop(xaireFormatVal, vals, acc)
}

// Formats `(trap kind arg...)` operands with strings unquoted (matching `error` / `xa-try`) and arena/href deref.
func xaireFmtTrapVals(vals XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap, acc XaaeStrList) (any, any) {
	if (vals == nil) {
		return true, reverse(acc)
	} else {
		ok, dv := xaireDeref(alHead(vals), dgen)
		if (ok == nil) {
			return nil, dv
		} else {
			s := func() any { if stringp(dv) { return dv }; return xaireFormatVal(xaireReifyMemVal(dv, mem)) }()
			return xaireFmtTrapVals(alTail(vals), dgen, mem, alCons(s, acc))
		}
	}
}

// Syncs unpacked hot-loop registers `(fn, blk, pc, env, fuel, cyc)` back into the 22-slot engine state vector.
// local
func xaireSyncSt(st XaaeState, fn []any, blk []any, pc int64, env XaaeEnvMap, fuel int64, cyc int64) XaaeState {
	return []any{
		fn,
		blk,
		pc,
		env,
		alVecRef(st, 4),
		alVecRef(st, 5),
		alVecRef(st, 6),
		alVecRef(st, 7),
		alVecRef(st, 8),
		alVecRef(st, 9),
		alVecRef(st, 10),
		alVecRef(st, 11),
		alVecRef(st, 12),
		fuel,
		cyc,
		alVecRef(st, 15),
		alVecRef(st, 16),
		alVecRef(st, 17),
		alVecRef(st, 18),
		alVecRef(st, 19),
		alVecRef(st, 20),
		alVecRef(st, 21),
	}
}

// Fast-path lookup macro for an SSA variable operand in string-keyed map `env`.
// macro
func xaireMapVar(op any, env any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("_xmv_op"), alUnquote(op))), alList(alSym("if"), alList(alSym("eq"), alList(alSym("car"), alSym("_xmv_op")), alList(alSym("quote"), alSym("var"))), alList(alSym("get-or"), alUnquote(env), alList(alSym("cadr"), alSym("_xmv_op")), alSym("xaire-missing-operand")), alSym("xaire-missing-operand"))))
}

// Fast-path 0..3 edge parameter binder for string-keyed map `env` (`nregs > 48`), reading all operands before writes.
// local
func xaireBindEdgeMap(bps XaaeAnyList, eops XaaeAnyList, env map[any]any, mdata XaaeStrMap, vt XaaeStrMap) any {
	if ((bps == nil) && (eops == nil)) {
		return alValues(true, env)
	} else if ((bps == nil) || (eops == nil)) {
		return alValues(nil, nil)
	} else if ((alTail(bps) == nil) && (alTail(eops) == nil)) {
		ok0, rv0 := xaireEvalOp(alHead(eops), env, mdata, vt)
		if (ok0 == nil) {
			return alValues(nil, nil)
		} else {
			return alValues(true, alPut(env, alHead(alHead(bps)), rv0))
		}
	} else if (pairp(alTail(bps)) &&
		(alTail(alTail(bps)) == nil) &&
		pairp(alTail(eops)) &&
		(alTail(alTail(eops)) == nil)) {
		ok0, rv0 := xaireEvalOp(alHead(eops), env, mdata, vt)
		if (ok0 == nil) {
			return alValues(nil, nil)
		} else {
			ok1, rv1 := xaireEvalOp(alHead(alTail(eops)), env, mdata, vt)
			if (ok1 == nil) {
				return alValues(nil, nil)
			} else {
				return alValues(true, alPut(alPut(env, alHead(alHead(bps)), rv0), alHead(alHead(alTail(bps))), rv1))
			}
		}
	} else {
		return alValues(nil, nil)
	}
}

// Fast-path pure AIR-H binary arithmetic and comparison step on string-keyed map `env` (`nregs > 48`).
// local
// !caps: (!io !try)
func xaireStepMapBinop(tag AlSym, dnm string, args XaaeAnyList, inst XaaeAnyList, fn []any, blk []any, insts []any, ninsts int64, pc int64, env map[any]any, fuel int64, cyc int64, st XaaeState) any {
	if (!(pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil))) {
		return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
	} else {
		v0 := xaireMapVar(alHead(args), env)
		v1 := xaireMapVar(alHead(alTail(args)), env)
		__xar_case_k := tag
		switch __xar_case_k {
		case alSym("h.add"), alSym("h.sub"), alSym("h.mul"), alSym("h.div"), alSym("h.mod"):
			if (numberp(v0) &&
				numberp(v1) &&
				(((!(alEq(tag, alSym("h.div")))) && (!(alEq(tag, alSym("h.mod"))))) || (!(v1 == 0)))) {
				r := func() any {
					__xar_case_k_2 := tag
					switch __xar_case_k_2 {
					case alSym("h.add"):
						return (v0 + v1)
					case alSym("h.sub"):
						return (v0 - v1)
					case alSym("h.mul"):
						return (v0 * v1)
					case alSym("h.div"):
						return alDiv(v0, v1)
					default:
						return alMod(v0, v1)
					}
				}()
				if ((xaireStAstk(st) == nil) || alTruthy(xaireFixnumP(r))) {
					return xaireStepMapInst(
						fn,
						blk,
						insts,
						ninsts,
						alWrap((pc + 1)),
						alPut(env, dnm, r),
						alWrap((fuel - 1)),
						alWrap((cyc + 1)),
						st,
					)
				} else {
					return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
				}
			} else {
				return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
			}
		case alSym("h.lt"), alSym("h.le"), alSym("h.gt"), alSym("h.ge"), alSym("h.num.eq"):
			if (numberp(v0) && numberp(v1)) {
				b := func() any {
					__xar_case_k_2 := tag
					switch __xar_case_k_2 {
					case alSym("h.lt"):
						return (v0 < v1)
					case alSym("h.le"):
						return (v0 <= v1)
					case alSym("h.gt"):
						return (v0 > v1)
					case alSym("h.ge"):
						return (v0 >= v1)
					default:
						return (v0 == v1)
					}
				}()
				return xaireStepMapInst(
					fn,
					blk,
					insts,
					ninsts,
					alWrap((pc + 1)),
					alPut(env, dnm, func() any { if alTruthy(b) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
					alWrap((fuel - 1)),
					alWrap((cyc + 1)),
					st,
				)
			} else {
				return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
			}
		case alSym("h.fx.add"), alSym("h.fx.sub"), alSym("h.fx.mul"), alSym("h.fx.and"), alSym("h.fx.or"), alSym("h.fx.xor"), alSym("h.fx.shl"), alSym("h.fx.shr"):
			if (alTruthy(xaireFixnumP(v0)) && alTruthy(xaireFixnumP(v1))) {
				r := func() any {
					__xar_case_k_2 := tag
					switch __xar_case_k_2 {
					case alSym("h.fx.add"):
						return alWrap((v0 + v1))
					case alSym("h.fx.sub"):
						return alWrap((v0 - v1))
					case alSym("h.fx.mul"):
						return alWrap((v0 * v1))
					case alSym("h.fx.and"):
						return (v0 & v1)
					case alSym("h.fx.or"):
						return (v0 | v1)
					case alSym("h.fx.xor"):
						return (v0 ^ v1)
					case alSym("h.fx.shl"):
						return alWrap(alShl(v0, (v1 & 63)))
					default:
						return alShr(v0, (v1 & 63))
					}
				}()
				return xaireStepMapInst(
					fn,
					blk,
					insts,
					ninsts,
					alWrap((pc + 1)),
					alPut(env, dnm, r),
					alWrap((fuel - 1)),
					alWrap((cyc + 1)),
					st,
				)
			} else {
				return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
			}
		case alSym("h.fx.eq"), alSym("h.fx.lt"), alSym("h.fx.le"), alSym("h.fx.gt"), alSym("h.fx.ge"):
			if (alTruthy(xaireFixnumP(v0)) && alTruthy(xaireFixnumP(v1))) {
				b := func() any {
					__xar_case_k_2 := tag
					switch __xar_case_k_2 {
					case alSym("h.fx.eq"):
						return (v0 == v1)
					case alSym("h.fx.lt"):
						return (v0 < v1)
					case alSym("h.fx.le"):
						return (v0 <= v1)
					case alSym("h.fx.gt"):
						return (v0 > v1)
					default:
						return (v0 >= v1)
					}
				}()
				return xaireStepMapInst(
					fn,
					blk,
					insts,
					ninsts,
					alWrap((pc + 1)),
					alPut(env, dnm, func() any { if alTruthy(b) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
					alWrap((fuel - 1)),
					alWrap((cyc + 1)),
					st,
				)
			} else {
				return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
			}
		case alSym("h.eq"), alSym("h.ne"):
			if ((!(alEq(v0, xaireMissingOperand))) &&
				(!(alEq(v1, xaireMissingOperand))) &&
				(!pairp(v0)) &&
				(!pairp(v1))) {
				b := func() any { if alEq(tag, alSym("h.eq")) { return alEq(v0, v1) }; return (!(alEq(v0, v1))) }()
				return xaireStepMapInst(
					fn,
					blk,
					insts,
					ninsts,
					alWrap((pc + 1)),
					alPut(env, dnm, func() any { if alTruthy(b) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
					alWrap((fuel - 1)),
					alWrap((cyc + 1)),
					st,
				)
			} else {
				return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
			}
		default:
			return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
		}
	}
}

// Fast-path terminator step on string-keyed map `env` (`nregs > 48`) for `br` and `jump` with zero `st` copies.
// local
// !caps: (!io !try)
func xaireStepMapTerm(fn []any, blk []any, pc int64, env map[any]any, fuel int64, cyc int64, st XaaeState) any {
	term := alAt(blk, 4)
	ttag := alHead(term)
	targs := alHead(alTail(alTail(term)))
	if (!(xaireStChkf(st) == nil)) {
		return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
	} else {
		__xar_case_k := ttag
		switch __xar_case_k {
		case alSym("br"):
			if (pairp(targs) && pairp(alTail(targs)) && pairp(alTail(alTail(targs)))) {
				cnd := xaireMapVar(alHead(targs), env)
				if alEq(cnd, xaireMissingOperand) {
					return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
				} else {
					bref := func() any { if alTruthy(xaireB1TrueP(cnd)) { return alHead(alTail(targs)) }; return alHead(alTail(alTail(targs))) }()
					tblk := alGet(alAt(fn, 4), alHead(alTail(bref)))
					if (tblk == nil) {
						return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
					} else {
						ok, nenv := xaireBindEdgeMap(alAt(tblk, 2), alHead(alTail(alTail(bref))), env, xaireStData(st), alAt(fn, 6))
						if (ok == nil) {
							return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
						} else {
							ni := alAt(tblk, 3)
							return xaireStepMapInst(fn, tblk, ni, alLen(ni), 0, nenv, alWrap((fuel - 1)), alWrap((cyc + 1)), st)
						}
					}
				}
			} else {
				return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
			}
		case alSym("jump"):
			if ((alHead(alTail(alTail(alTail(term)))) == nil) &&
				pairp(targs) &&
				alEq(alHead(alHead(targs)), alSym("blk-ref")) &&
				(alMapGetOr(env, alSym("xaire-join-results"), nil) == nil)) {
				bref := alHead(targs)
				tblk := alGet(alAt(fn, 4), alHead(alTail(bref)))
				if (tblk == nil) {
					return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
				} else {
					ok, nenv := xaireBindEdgeMap(alAt(tblk, 2), alHead(alTail(alTail(bref))), env, xaireStData(st), alAt(fn, 6))
					if (ok == nil) {
						return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
					} else {
						ni := alAt(tblk, 3)
						return xaireStepMapInst(fn, tblk, ni, alLen(ni), 0, nenv, alWrap((fuel - 1)), alWrap((cyc + 1)), st)
					}
				}
			} else {
				return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
			}
		default:
			return xaireStepSlowTerm(term, fn, blk, pc, env, fuel, cyc, st)
		}
	}
}

// Unpacked tail-recursive hot step loop for large functions (`nregs > 48`) on string-keyed map `env`
// with zero `st` copies on fast ops and zero vector copies on slow ops.
// local
// !caps: (!io !try)
func xaireStepMapInst(fn []any, blk []any, insts []any, ninsts int64, pc int64, env map[any]any, fuel int64, cyc int64, st XaaeState) any {
	if (fuel <= 0) {
		return alValues([]any{alSym("trap"), "fuel", "fuel limit exhausted"}, xaireStTc(st))
	} else if (pc >= ninsts) {
		return xaireStepMapTerm(fn, blk, pc, env, fuel, cyc, st)
	} else {
		inst := alAt(insts, pc)
		tag := alHead(inst)
		dsts := alHead(alTail(inst))
		args := alHead(alTail(alTail(alTail(inst))))
		facts := alHead(alTail(alTail(alTail(alTail(inst)))))
		if (pairp(dsts) && (alTail(dsts) == nil) && ((xaireStChkf(st) == nil) || (facts == nil))) {
			dnm := alHead(alHead(dsts))
			if alEq(tag, alSym("h.const")) {
				if (pairp(args) && (alTail(args) == nil)) {
					op0 := alHead(args)
					t0 := alHead(op0)
					if (alEq(t0, alSym("imm-i")) || alEq(t0, alSym("imm-f"))) {
						return xaireStepMapInst(
							fn,
							blk,
							insts,
							ninsts,
							alWrap((pc + 1)),
							alPut(env, dnm, alHead(alTail(op0))),
							alWrap((fuel - 1)),
							alWrap((cyc + 1)),
							st,
						)
					} else {
						return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
					}
				} else {
					return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
				}
			} else if alEq(tag, alSym("h.null?")) {
				if (pairp(args) && (alTail(args) == nil)) {
					v0 := xaireMapVar(alHead(args), env)
					if ((!(alEq(v0, xaireMissingOperand))) && (!pairp(v0))) {
						return xaireStepMapInst(
							fn,
							blk,
							insts,
							ninsts,
							alWrap((pc + 1)),
							alPut(env, dnm, func() any { if (v0 == nil) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
							alWrap((fuel - 1)),
							alWrap((cyc + 1)),
							st,
						)
					} else {
						return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
					}
				} else {
					return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
				}
			} else {
				return xaireStepMapBinop(tag, dnm, args, inst, fn, blk, insts, ninsts, pc, env, fuel, cyc, st)
			}
		} else {
			return xaireStepSlowInst(inst, fn, blk, pc, env, fuel, cyc, st)
		}
	}
}

// Re-enters the `!vec` (`nregs <= 48`) or map (`nregs > 48`) fast step loop from an updated state vector `res`.
// local
// !caps: (!io !try)
func xaireResumeFast(res XaaeState) any {
	nfn := alVecRef(res, 0)
	nblk := alVecRef(res, 1)
	env := alVecRef(res, 3)
	if vecp(env) {
		nfinsts := alAt(nblk, 5)
		return xaireStepFastInst(
			nfn,
			nblk,
			nfinsts,
			alLen(nfinsts),
			alVecRef(res, 2),
			xaireThawRegs(env),
			alAt(nfn, 12),
			alVecRef(res, 13),
			alVecRef(res, 14),
			res,
		)
	} else {
		ni := alAt(nblk, 3)
		return xaireStepMapInst(
			nfn,
			nblk,
			ni,
			alLen(ni),
			alVecRef(res, 2),
			env,
			alVecRef(res, 13),
			alVecRef(res, 14),
			res,
		)
	}
}

// Cold fallback for instructions that mutate memory, stack, check facts, or take slow/trapping paths.
// local
// !caps: (!io !try)
func xaireStepSlowInst(inst XaaeAnyList, fn []any, blk []any, pc int64, env XaaeEnvMap, fuel int64, cyc int64, st XaaeState) any {
	st1 := xaireSyncSt(st, fn, blk, pc, env, fuel, cyc)
	ok, res := xaireExecInst(inst, st1)
	if (!(ok == nil)) {
		return xaireResumeFast(res)
	} else {
		ok2, res2 := xaireUnwindTrap(res, st1)
		if (!(ok2 == nil)) {
			return xaireResumeFast(res2)
		} else if (pairp(res2) && alEq(alHead(res2), alSym("xaire-halt"))) {
			return alValues(nth(1, res2), nth(2, res2))
		} else {
			return alValues(res2, xaireStTc(st1))
		}
	}
}

// Cold fallback for terminators not handled inline by `xaire-step-fast-term`.
// local
// !caps: (!io !try)
func xaireStepSlowTerm(term XaaeAnyList, fn []any, blk []any, pc int64, env XaaeEnvMap, fuel int64, cyc int64, st XaaeState) any {
	st1 := xaireSyncSt(st, fn, blk, pc, env, fuel, cyc)
	ok, res := xaireExecTerm(term, st1)
	if (!(ok == nil)) {
		return xaireResumeFast(res)
	} else {
		ok2, res2 := xaireUnwindTrap(res, st1)
		if (!(ok2 == nil)) {
			return xaireResumeFast(res2)
		} else if (pairp(res2) && alEq(alHead(res2), alSym("xaire-halt"))) {
			return alValues(nth(1, res2), nth(2, res2))
		} else {
			return alValues(res2, xaireStTc(st1))
		}
	}
}

// Fast-path 64-bit AIR-L integer ALU and comparison step writing in place into `!vec` `regs`.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
func xaireStepFastLInst(fi []any, fn []any, blk []any, finsts []any, ninsts int64, pc int64, regs []any, blks []any, fuel int64, cyc int64, st XaaeState) any {
	fop := alAt(fi, 0)
	dsl := alAt(fi, 1)
	o0 := alAt(fi, 2)
	o1 := alAt(fi, 3)
	v0 := func() any { if alTruthy(fixnump(o0)) { return alAt(regs, o0) }; return o0 }()
	v1 := func() any { if alTruthy(fixnump(o1)) { return alAt(regs, o1) }; return o1 }()
	if (pairp(v0) &&
		alEq(alHead(v0), alSym("xaire-i64")) &&
		pairp(v1) &&
		alEq(alHead(v1), alSym("xaire-i64"))) {
		ia := alHead(alTail(v0))
		ib := alHead(alTail(v1))
		if (fop <= 30) {
			r := func() any {
				__xar_case_k := fop
				switch __xar_case_k {
				case 28:
					return xaireMkI64((ia + ib))
				case 29:
					return xaireMkI64((ia - ib))
				default:
					return xaireMkI64((ia * ib))
				}
			}()
			return xaireStepFastInst(
				fn,
				blk,
				finsts,
				ninsts,
				alWrap((pc + 1)),
				alPut(regs, dsl, r),
				blks,
				alWrap((fuel - 1)),
				alWrap((cyc + 1)),
				st,
			)
		} else {
			b := func() any {
				__xar_case_k := fop
				switch __xar_case_k {
				case 31:
					return (ia == ib)
				case 32:
					return (!(ia == ib))
				case 33:
					return (ia < ib)
				case 34:
					return (ia <= ib)
				case 35:
					return (ia > ib)
				default:
					return (ia >= ib)
				}
			}()
			return xaireStepFastInst(
				fn,
				blk,
				finsts,
				ninsts,
				alWrap((pc + 1)),
				alPut(regs, dsl, func() any { if alTruthy(b) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
				blks,
				alWrap((fuel - 1)),
				alWrap((cyc + 1)),
				st,
			)
		}
	} else {
		return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
	}
}

// Self-tail-recursive hot instruction loop: charges fuel and executes pre-compiled dense opcodes in place on `!vec` `regs`.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
func xaireStepFastInst(fn []any, blk []any, finsts []any, ninsts int64, pc int64, regs []any, blks []any, fuel int64, cyc int64, st XaaeState) any {
	if (fuel <= 0) {
		return alValues([]any{alSym("trap"), "fuel", "fuel limit exhausted"}, xaireStTc(st))
	} else if (pc >= ninsts) {
		return xaireStepFastTerm(fn, blk, pc, regs, blks, fuel, cyc, st)
	} else {
		fi := alAt(finsts, pc)
		if (fi == nil) {
			return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
		} else {
			fop := alAt(fi, 0)
			if (fop >= 28) {
				return xaireStepFastLInst(fi, fn, blk, finsts, ninsts, pc, regs, blks, fuel, cyc, st)
			} else {
				dsl := alAt(fi, 1)
				a0 := alAt(fi, 2)
				a1 := alAt(fi, 3)
				__xar_case_k := fop
				switch __xar_case_k {
				case 1:
					return xaireStepFastInst(
						fn,
						blk,
						finsts,
						ninsts,
						alWrap((pc + 1)),
						alPut(regs, dsl, a0),
						blks,
						alWrap((fuel - 1)),
						alWrap((cyc + 1)),
						st,
					)
				case 2, 3, 4, 5, 6:
					v0 := alAt(regs, a0)
					v1 := alAt(regs, a1)
					if (numberp(v0) && numberp(v1) && ((fop < 5) || (!(v1 == 0)))) {
						r := func() any {
							__xar_case_k_2 := fop
							switch __xar_case_k_2 {
							case 2:
								return (v0 + v1)
							case 3:
								return (v0 - v1)
							case 4:
								return (v0 * v1)
							case 5:
								return alDiv(v0, v1)
							default:
								return alMod(v0, v1)
							}
						}()
						if ((xaireStAstk(st) == nil) || alTruthy(xaireFixnumP(r))) {
							return xaireStepFastInst(
								fn,
								blk,
								finsts,
								ninsts,
								alWrap((pc + 1)),
								alPut(regs, dsl, r),
								blks,
								alWrap((fuel - 1)),
								alWrap((cyc + 1)),
								st,
							)
						} else {
							return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
						}
					} else {
						return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
					}
				case 7, 8, 9, 10, 11:
					v0 := alAt(regs, a0)
					v1 := alAt(regs, a1)
					if (numberp(v0) && numberp(v1)) {
						b := func() any {
							__xar_case_k_2 := fop
							switch __xar_case_k_2 {
							case 7:
								return (v0 < v1)
							case 8:
								return (v0 <= v1)
							case 9:
								return (v0 > v1)
							case 10:
								return (v0 >= v1)
							default:
								return (v0 == v1)
							}
						}()
						return xaireStepFastInst(
							fn,
							blk,
							finsts,
							ninsts,
							alWrap((pc + 1)),
							alPut(regs, dsl, func() any { if alTruthy(b) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
							blks,
							alWrap((fuel - 1)),
							alWrap((cyc + 1)),
							st,
						)
					} else {
						return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
					}
				case 12, 13, 14, 15, 16, 17, 18, 19:
					v0 := alAt(regs, a0)
					v1 := alAt(regs, a1)
					if (alTruthy(xaireFixnumP(v0)) && alTruthy(xaireFixnumP(v1))) {
						r := func() any {
							__xar_case_k_2 := fop
							switch __xar_case_k_2 {
							case 12:
								return alWrap((v0 + v1))
							case 13:
								return alWrap((v0 - v1))
							case 14:
								return alWrap((v0 * v1))
							case 15:
								return (v0 & v1)
							case 16:
								return (v0 | v1)
							case 17:
								return (v0 ^ v1)
							case 18:
								return alWrap(alShl(v0, (v1 & 63)))
							default:
								return alShr(v0, (v1 & 63))
							}
						}()
						return xaireStepFastInst(
							fn,
							blk,
							finsts,
							ninsts,
							alWrap((pc + 1)),
							alPut(regs, dsl, r),
							blks,
							alWrap((fuel - 1)),
							alWrap((cyc + 1)),
							st,
						)
					} else {
						return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
					}
				case 20, 21, 22, 23, 24:
					v0 := alAt(regs, a0)
					v1 := alAt(regs, a1)
					if (alTruthy(xaireFixnumP(v0)) && alTruthy(xaireFixnumP(v1))) {
						b := func() any {
							__xar_case_k_2 := fop
							switch __xar_case_k_2 {
							case 20:
								return (v0 == v1)
							case 21:
								return (v0 < v1)
							case 22:
								return (v0 <= v1)
							case 23:
								return (v0 > v1)
							default:
								return (v0 >= v1)
							}
						}()
						return xaireStepFastInst(
							fn,
							blk,
							finsts,
							ninsts,
							alWrap((pc + 1)),
							alPut(regs, dsl, func() any { if alTruthy(b) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
							blks,
							alWrap((fuel - 1)),
							alWrap((cyc + 1)),
							st,
						)
					} else {
						return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
					}
				case 25, 26:
					v0 := alAt(regs, a0)
					v1 := alAt(regs, a1)
					if ((!(alEq(v0, xaireMissingOperand))) &&
						(!(alEq(v1, xaireMissingOperand))) &&
						(!pairp(v0)) &&
						(!pairp(v1))) {
						b := func() any { if (fop == 25) { return alEq(v0, v1) }; return (!(alEq(v0, v1))) }()
						return xaireStepFastInst(
							fn,
							blk,
							finsts,
							ninsts,
							alWrap((pc + 1)),
							alPut(regs, dsl, func() any { if alTruthy(b) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
							blks,
							alWrap((fuel - 1)),
							alWrap((cyc + 1)),
							st,
						)
					} else {
						return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
					}
				default:
					v0 := alAt(regs, a0)
					if ((!(alEq(v0, xaireMissingOperand))) && (!pairp(v0))) {
						return xaireStepFastInst(
							fn,
							blk,
							finsts,
							ninsts,
							alWrap((pc + 1)),
							alPut(regs, dsl, func() any { if (v0 == nil) { return []any{alSym("xaire-b1"), true} }; return []any{alSym("xaire-b1"), nil} }()),
							blks,
							alWrap((fuel - 1)),
							alWrap((cyc + 1)),
							st,
						)
					} else {
						return xaireStepSlowInst(alAt(alAt(blk, 3), pc), fn, blk, pc, regs, fuel, cyc, st)
					}
				}
			}
		}
	}
}

// Transfers control along a pre-resolved `br`/`jump` edge, binding 0..3 edge parameters in parallel on `!vec` `regs`.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
func xaireStepFastEdge(fn []any, blk []any, pc int64, regs []any, blks []any, fuel int64, cyc int64, st XaaeState, bid int64, ps []any, as []any) any {
	np := alLen(ps)
	tblk := alAt(blks, bid)
	__xar_case_k := np
	switch __xar_case_k {
	case 0:
		nf := alAt(tblk, 5)
		return xaireStepFastInst(
			fn,
			tblk,
			nf,
			alLen(nf),
			0,
			regs,
			blks,
			alWrap((fuel - 1)),
			alWrap((cyc + 1)),
			st,
		)
	case 1:
		v0 := alAt(regs, alAt(as, 0))
		if alEq(v0, xaireMissingOperand) {
			return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
		} else {
			nf := alAt(tblk, 5)
			return xaireStepFastInst(
				fn,
				tblk,
				nf,
				alLen(nf),
				0,
				alPut(regs, alAt(ps, 0), v0),
				blks,
				alWrap((fuel - 1)),
				alWrap((cyc + 1)),
				st,
			)
		}
	case 2:
		v0 := alAt(regs, alAt(as, 0))
		v1 := alAt(regs, alAt(as, 1))
		if (alEq(v0, xaireMissingOperand) || alEq(v1, xaireMissingOperand)) {
			return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
		} else {
			nf := alAt(tblk, 5)
			return xaireStepFastInst(
				fn,
				tblk,
				nf,
				alLen(nf),
				0,
				alPut(alPut(regs, alAt(ps, 0), v0), alAt(ps, 1), v1),
				blks,
				alWrap((fuel - 1)),
				alWrap((cyc + 1)),
				st,
			)
		}
	default:
		v0 := alAt(regs, alAt(as, 0))
		v1 := alAt(regs, alAt(as, 1))
		v2 := alAt(regs, alAt(as, 2))
		if (alEq(v0, xaireMissingOperand) ||
			alEq(v1, xaireMissingOperand) ||
			alEq(v2, xaireMissingOperand)) {
			return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
		} else {
			nf := alAt(tblk, 5)
			return xaireStepFastInst(
				fn,
				tblk,
				nf,
				alLen(nf),
				0,
				alPut(alPut(alPut(regs, alAt(ps, 0), v0), alAt(ps, 1), v1), alAt(ps, 2), v2),
				blks,
				alWrap((fuel - 1)),
				alWrap((cyc + 1)),
				st,
			)
		}
	}
}

// Binds 0..3 tail-call arguments into callee's fresh or reused register file `!vec` for both func and entry params.
// local
// !unique: r0: (!vec any), -> (!vec any)
func xaireWriteTcallRegs(r0 []any, fps []any, eps []any, na int64, v0 any, v1 any, v2 any) []any {
	__xar_case_k := na
	switch __xar_case_k {
	case 0:
		return r0
	case 1:
		f0 := alAt(fps, 0)
		e0 := alAt(eps, 0)
		if (f0 == e0) {
			return alNarrow[[]any](alPut(r0, f0, v0))
		} else {
			return alNarrow[[]any](alPut(alPut(r0, f0, v0), e0, v0))
		}
	case 2:
		f0 := alAt(fps, 0)
		f1 := alAt(fps, 1)
		e0 := alAt(eps, 0)
		e1 := alAt(eps, 1)
		var r1 []any = alPut(alPut(r0, f0, v0), f1, v1) // !unique
		var r2 []any = func() any { if (f0 == e0) { return r1 }; return alPut(r1, e0, v0) }() // !unique
		if (f1 == e1) {
			return r2
		} else {
			return alNarrow[[]any](alPut(r2, e1, v1))
		}
	default:
		f0 := alAt(fps, 0)
		f1 := alAt(fps, 1)
		f2 := alAt(fps, 2)
		e0 := alAt(eps, 0)
		e1 := alAt(eps, 1)
		e2 := alAt(eps, 2)
		var r1 []any = alPut(alPut(alPut(r0, f0, v0), f1, v1), f2, v2) // !unique
		var r2 []any = func() any { if (f0 == e0) { return r1 }; return alPut(r1, e0, v0) }() // !unique
		var r3 []any = func() any { if (f1 == e1) { return r2 }; return alPut(r2, e1, v1) }() // !unique
		if (f2 == e2) {
			return r3
		} else {
			return alNarrow[[]any](alPut(r3, e2, v2))
		}
	}
}

// Executes a pre-compiled `tailcall`/`tailcall.u` with zero-allocation `!vec` reuse on self-tailcalls.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
func xaireStepFastTcall(fn []any, blk []any, pc int64, regs []any, fuel int64, cyc int64, st XaaeState, selfP bool, cname string, as []any) any {
	if ((!(xaireStKstk(st) == nil)) || (!(xaireStAstk(st) == nil))) {
		return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
	} else {
		callee0 := func() any { if alTruthy(selfP) { return fn }; return alGet(xaireStFmap(st), cname) }()
		if (callee0 == nil) {
			return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
		} else {
			callee, fmap1 := func() any { if alTruthy(selfP) { return alValues(fn, xaireStFmap(st)) }; return xaireEnsureFn(callee0, xaireStFmap(st)) }()
			stM := func() any { if alEq(fmap1, xaireStFmap(st)) { return st }; return alPut(st, 16, fmap1) }()
			if ((!alTruthy(selfP)) && (alAt(callee, 9) == 0)) {
				return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, stM)
			} else {
				eblk := alAt(callee, 8)
				fps := alAt(callee, 11)
				eps := alAt(eblk, 7)
				na := alLen(as)
				if ((!(na == alLen(fps))) || (!(na == alLen(eps)))) {
					return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, stM)
				} else {
					v0 := func() any { if (na >= 1) { return alAt(regs, alAt(as, 0)) }; return nil }()
					v1 := func() any { if (na >= 2) { return alAt(regs, alAt(as, 1)) }; return nil }()
					v2 := func() any { if (na >= 3) { return alAt(regs, alAt(as, 2)) }; return nil }()
					miss := (((na >= 1) && alEq(v0, xaireMissingOperand)) ||
						((na >= 2) && alEq(v1, xaireMissingOperand)) ||
						((na >= 3) && alEq(v2, xaireMissingOperand)))
					if alTruthy(miss) {
						return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, stM)
					} else {
						nf := alAt(eblk, 5)
						st2 := func() any { if (xaireStCurClo(stM) == nil) { return stM }; return alPut(stM, 21, nil) }()
						var r2 []any = xaireWriteTcallRegs(
							func() any { if alTruthy(selfP) { return xaireClearRegs(regs, alAt(callee, 9)) }; return xaireNewRegsMut(alAt(callee, 9), alAt(callee, 10)) }(),
							fps,
							eps,
							na,
							v0,
							v1,
							v2,
						) // !unique
						return xaireStepFastInst(
							callee,
							eblk,
							nf,
							alLen(nf),
							0,
							r2,
							alAt(callee, 12),
							alWrap((fuel - 1)),
							alWrap((cyc + 1)),
							st2,
						)
					}
				}
			}
		}
	}
}

// Fast-path terminator step: follows pre-compiled `br`, `jump` and `tailcall*` edges directly via block IDs.
// local
// !caps: (!io !try)
// !unique: regs: (!vec any)
func xaireStepFastTerm(fn []any, blk []any, pc int64, regs []any, blks []any, fuel int64, cyc int64, st XaaeState) any {
	ft := alAt(blk, 6)
	if ((ft == nil) || (!(xaireStChkf(st) == nil))) {
		return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
	} else {
		__xar_case_k := alAt(ft, 0)
		switch __xar_case_k {
		case 1:
			cnd := alAt(regs, alAt(ft, 1))
			if alEq(cnd, xaireMissingOperand) {
				return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
			} else if alTruthy(xaireB1TrueP(cnd)) {
				return xaireStepFastEdge(fn, blk, pc, regs, blks, fuel, cyc, st, alAt(ft, 2), alAt(ft, 3), alAt(ft, 4))
			} else {
				return xaireStepFastEdge(fn, blk, pc, regs, blks, fuel, cyc, st, alAt(ft, 5), alAt(ft, 6), alAt(ft, 7))
			}
		case 2:
			if (alAt(regs, 0) == nil) {
				return xaireStepFastEdge(fn, blk, pc, regs, blks, fuel, cyc, st, alAt(ft, 1), alAt(ft, 2), alAt(ft, 3))
			} else {
				return xaireStepSlowTerm(alAt(blk, 4), fn, blk, pc, regs, fuel, cyc, st)
			}
		case 4:
			return xaireStepFastTcall(fn, blk, pc, regs, fuel, cyc, st, true, alAt(ft, 1), alAt(ft, 2))
		default:
			return xaireStepFastTcall(fn, blk, pc, regs, fuel, cyc, st, nil, alAt(ft, 1), alAt(ft, 2))
		}
	}
}

// Main trampoline step loop (100% tail-recursive), returning (values outcome final-tc) with `xa-try` trap unwinding.
// local
// !caps: (!io !try)
func xaireStepLoop(st XaaeState) any {
	return xaireResumeFast(st)
}

// Coerces a parsed CLI literal argument into the raw AIR-L wrapper expected by an entry parameter's declared type.
func xaireCoerceCliArg(arg any, pty any) any {
	if alEqual(pty, "i64") {
		return xaireMkI64(func() any { if numberp(arg) { return arg }; return 0 }())
	} else if alEqual(pty, "i32") {
		return xaireMkIntTyped(func() any { if numberp(arg) { return arg }; return 0 }(), "i32")
	} else if alEqual(pty, "i16") {
		return xaireMkIntTyped(func() any { if numberp(arg) { return arg }; return 0 }(), "i16")
	} else if alEqual(pty, "i8") {
		return xaireMkIntTyped(func() any { if numberp(arg) { return arg }; return 0 }(), "i8")
	} else if alEqual(pty, "f64") {
		return xaireMkF64(
			func() any {
				if f64p(arg) {
					return arg
				} else if numberp(arg) {
					return f64(arg)
				} else {
					return f64(0)
				}
			}(),
		)
	} else if alEqual(pty, "f32") {
		return xaireMkF64(
			xaireRoundF32(
				func() any {
					if f64p(arg) {
						return arg
					} else if numberp(arg) {
						return f64(arg)
					} else {
						return f64(0)
					}
				}(),
			),
		)
	} else if alEqual(pty, "b1") {
		return xaireMkB1((!(arg == nil)))
	} else if alEqual(pty, "ptr") {
		return xaireMkPtr(func() any { if numberp(arg) { return arg }; return 0 }())
	} else {
		return arg
	}
}

// Coerces CLI arguments pairwise against the entry function's parameter list.
func xaireCoerceCliArgs(args XaaeAnyList, params XaaeAnyList, acc XaaeAnyList) XaaeAnyList {
	if (args == nil) {
		return reverse(acc)
	} else if (params == nil) {
		return xaireAppend(reverse(acc), args)
	} else {
		return xaireCoerceCliArgs(
			alTail(args),
			alTail(params),
			alCons(xaireCoerceCliArg(alHead(args), nth(1, alHead(params))), acc),
		)
	}
}

// Writes a `raw` data section's byte sequence into virtual memory and yields the updated memory and byte length.
func xaireWriteRawBytesLoop(mem XaaeMemMap, addr any, bs XaaeIntList, i int64) (any, any) {
	if (bs == nil) {
		return mem, i
	} else {
		return xaireWriteRawBytesLoop(
			xaireWriteByte(mem, (addr + i), alHead(bs)),
			addr,
			alTail(bs),
			alWrap((i + 1)),
		)
	}
}

// Allocates all `xaire-raw-bytes` module data buffers into virtual memory (8-byte aligned from
// 0x08000000) and rebinds their data labels to raw pointers.
func xaireMaterializeRawDataLoop(keys XaaeStrList, mdata XaaeStrMap, mem XaaeMemMap, dptr any) (any, any) {
	if (keys == nil) {
		return mdata, mem
	} else {
		k := alHead(keys)
		v := alGet(mdata, k)
		if alTruthy(xaireTagHeadP(v, alSym("xaire-raw-bytes"))) {
			nmem, nbytes := xaireWriteRawBytesLoop(mem, dptr, nth(1, v), 0)
			step := func() any { if (nbytes <= 0) { return 8 }; return (alDiv((nbytes + 7), 8) * 8) }()
			nmdata := alPut(mdata, k, xaireMkPtr(dptr))
			return xaireMaterializeRawDataLoop(alTail(keys), nmdata, nmem, (dptr + step))
		} else {
			return xaireMaterializeRawDataLoop(alTail(keys), mdata, mem, dptr)
		}
	}
}

// Extracts the concatenated stdout string recorded in TC slot -3 when running with I/O capture enabled.
func xaireTcCapturedStdout(tc XaaeMemMap) string {
	cap_2 := alGet(tc, -3)
	if (pairp(cap_2) && alEq(alHead(cap_2), alSym("capture"))) {
		return bytesConcat(reverse(alTail(cap_2)))
	} else {
		return ""
	}
}

// Materializes raw data, selects the entry function, binds coerced CLI args, and runs the step loop
// with optional stdout capture into TC slot -3 (returning `(values outcome captured-stdout)`).
// !caps: (!io !try)
func xaireEvalModuleOpts(mod XaaeAnyList, fnNameOpt *string, cliArgs XaaeAnyList, fuel any, checkFacts bool, captureIo bool) (XaaeAnyList, string) {
	mdata0 := nth(2, mod)
	fmap := nth(3, mod)
	forder := nth(4, mod)
	fname := func() any {
		if (!(fnNameOpt == nil)) {
			return fnNameOpt
		} else if alHas(fmap, "xa_main") {
			return "xa_main"
		} else if alHas(fmap, "main") {
			return "main"
		} else {
			return alListHeadOr(forder, "xa_main")
		}
	}()
	entryFn0 := alGet(fmap, fname)
	if (entryFn0 == nil) {
		return []any{alSym("trap"), "user", alCat("function not found: ", fname)}, ""
	} else {
		entryFn, fmap1 := xaireEnsureFn(entryFn0, fmap)
		mdata, mem := xaireMaterializeRawDataLoop(mapKeys(mdata0), mdata0, map[any]any{}, 134217728)
		fparams := alAt(entryFn, 2)
		cargs := xaireCoerceCliArgs(cliArgs, fparams, nil)
		eblk := alAt(entryFn, 8)
		tc0 := xaireTcInit()
		tc := func() any { if alTruthy(captureIo) { return alPut(tc0, -3, alCons(alSym("capture"), nil)) }; return tc0 }()
		ok, env1 := xaireBindParamsLoop(
	fparams,
	cargs,
	xaireNewRegs(alAt(entryFn, 9), alAt(entryFn, 10)),
	checkFacts,
	map[any]any{},
	mem,
	fname,
)
		if (ok == nil) {
			return env1, ""
		} else {
			ok2, env2 := xaireBindParamsLoop(
	alAt(eblk, 2),
	cargs,
	env1,
	checkFacts,
	map[any]any{},
	mem,
	alCat(fname, ":entry"),
)
			if (ok2 == nil) {
				return env2, ""
			} else {
				res, finalTc := xaireStepLoop(
	[]any{
		entryFn,
		eblk,
		0,
		env2,
		nil,
		nil,
		nil,
		1,
		map[any]any{},
		map[any]any{},
		mem,
		xaireHpInit(),
		tc,
		fuel,
		0,
		mdata,
		fmap1,
		checkFacts,
		1,
		0,
		map[any]any{},
		nil,
	},
)
				erets := alAt(entryFn, 3)
				en := xaireListLen(erets)
				fres := func() any {
					if (pairp(res) &&
						alEq(alHead(res), alSym("done")) &&
						(!(alTruthy(xaireVarResultsP(alAt(entryFn, 7))))) &&
						(en >= 1) &&
						(xaireListLen(alTail(res)) < en)) {
						return alCons(alSym("done"), xaireFitMvVals(alTail(res), en, nil))
					} else {
						return res
					}
				}()
				return fres, xaireTcCapturedStdout(finalTc)
			}
		}
	}
}

// Materializes raw data, selects the entry function (`--call`, `xa_main`, `main`, or first func),
// binds coerced CLI args, and starts the trampoline step loop.
// !caps: (!io !try)
func xaireEvalModule(mod XaaeAnyList, fnNameOpt *string, cliArgs XaaeAnyList, fuel any, checkFacts bool) XaaeAnyList {
	res, _ := xaireEvalModuleOpts(mod, fnNameOpt, cliArgs, fuel, checkFacts, nil)
	return res
}

// Parses an AIR module source string and executes it, turning parse failures into `(trap "parse" ...)` results.
// !caps: (!io !try)
func xaireRunSrc(src any, fnName *string, args XaaeAnyList, fuel any, checkFacts bool) XaaeAnyList {
	mr := xaireParseModule(src)
	if alTruthy(xaireErrP(mr)) {
		return []any{alSym("trap"), "parse", alTail(mr)}
	} else {
		return xaireEvalModule(alTail(mr), fnName, args, fuel, checkFacts)
	}
}

// Parses and runs an AIR module with stdout capture enabled, returning `(values outcome captured-stdout)`.
// !caps: (!io !try)
func xaireRunSrcIo(src any, fnName *string, args XaaeAnyList, fuel any, checkFacts bool) (XaaeAnyList, string) {
	mr := xaireParseModule(src)
	if alTruthy(xaireErrP(mr)) {
		return []any{alSym("trap"), "parse", alTail(mr)}, ""
	} else {
		return xaireEvalModuleOpts(alTail(mr), fnName, args, fuel, checkFacts, true)
	}
}

