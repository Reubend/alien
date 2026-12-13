// [Alien pure view (go) | 164 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// True when leading byte `c0` can begin a special form dispatched by `xa-air-l-eval-call`.
func xaAirLSpecialC0P(c0 any) any {
	return ((c0 == 45) || ((c0 >= 95) && (c0 <= 119) && ((alShr(26174493, alWrap((c0 - 95))) & 1) == 1)))
}

// Rewrite a closure call with more than 1030 arguments (past the register + 1024-qword call ABI) into
// `(apply f (list a...))`, spelled with the shadow-proof `__xa_b_` builtin aliases.
func xaAirLWideCallForm(fexpr any, args any) any {
	return []any{alSym("__xa_b_apply"), fexpr, alCons(alSym("__xa_b_list"), args)}
}

// Lower list expressions, sending special forms and ordinary calls through separate dispatchers.
func xaAirLEvalCall(expr any, env any, inTail any, wantMv any, kstk any, st any) any {
	hd := alHead(expr)
	args := alTail(expr)
	argc := xaAirLCwPlen(args, 0)
	if (argc < 0) {
		return xaAirLCont([]any{alSym("err"), "air-lower: improper list in call"}, kstk, st)
	} else if (!symbolp(hd)) {
		if (argc > 1030) {
			return xaAirLEval(xaAirLWideCallForm(hd, args), env, inTail, wantMv, kstk, st)
		} else {
			return xaAirLEvalArgs(alCons(hd, args), env, alSym("call-clo"), []any{inTail, wantMv}, kstk, st)
		}
	} else {
		fnSigs := xaAirLStFnsigs(st)
		return xaAirLEvalCallControl(expr, hd, argc, args, env, fnSigs, inTail, wantMv, kstk, st)
	}
}

// Lower literals, lambdas and internal forms before falling through to region/planned calls.
// Preserves the original `expr` cons identity for `__xa_vec_lit` data-label deduplication.
func xaAirLEvalCallLiteral(expr any, hd any, argc any, args any, env any, fnSigs any, inTail any, wantMv any, kstk any, st any) any {
	if alEq(hd, alSym("quote")) {
		if (!(argc == 1)) {
			return xaAirLCont([]any{alSym("err"), "air-lower: quote expects 1 arg"}, kstk, st)
		} else {
			qr := xaAirLQuoteEval(alHead(args), st)
			return xaAirLReturn([]any{alSym("ok"), alHead(qr)}, inTail, wantMv, kstk, alTail(qr))
		}
	} else if (alEq(hd, alSym("__xa_vec_lit")) &&
		alTruthy(func() any {
			hn := "__xa_vec_lit"
			return alEqual(hn, "__xa_vec_lit")
		}())) {
		r := xaAirLEmitVecDataSrc(expr, xaAirListToVec(args), st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if alEq(hd, alSym("__xa_ffi_cb")) {
		return xaAirLLowerFfiCb(expr, inTail, wantMv, kstk, st)
	} else if alEq(hd, alSym("__xa_uniq")) {
		if (argc < 2) {
			return xaAirLCont([]any{alSym("err"), "air-lower: malformed __xa_uniq"}, kstk, st)
		} else if (alTruthy(inTail) ||
			(!(alEqual(wantMv, 1))) ||
			(!stringp(alHead(args))) ||
			alTruthy(xaCcBorrowReadP(nth(1, args)))) {
			return xaAirLEval(nth(1, args), env, inTail, wantMv, kstk, st)
		} else {
			return xaAirLEval(nth(1, args), env, nil, 1, alCons([]any{alSym("uniq-mark"), alHead(args)}, kstk), st)
		}
	} else if alEq(hd, alSym("lambda")) {
		if (argc < 2) {
			return xaAirLCont([]any{alSym("err"), "air-lower: lambda requires params and body"}, kstk, st)
		} else {
			lr := xaAirLLowerLambda(alHead(args), alTail(args), env, st)
			if alTruthy(xaAirErrP(alHead(lr))) {
				return xaAirLCont([]any{alSym("err"), alTail(alHead(lr))}, kstk, alTail(lr))
			} else {
				return xaAirLReturn([]any{alSym("ok"), alTail(alHead(lr))}, inTail, wantMv, kstk, alTail(lr))
			}
		}
	} else if alEq(hd, alSym("__xa_while")) {
		if (argc < 1) {
			return xaAirLCont([]any{alSym("err"), "air-lower: __xa_while requires condition"}, kstk, st)
		} else {
			brh := xaAirLFreshBlk("wh_", st)
			hdrB := alHead(brh)
			brb := xaAirLFreshBlk("wb_", alTail(brh))
			bodyB := alHead(brb)
			brx := xaAirLFreshBlk("wx_", alTail(brb))
			exitB := alHead(brx)
			st1 := alTail(brx)
			__th_1 := st1
			__th_2 := xaAirLCloseBlk(xaAirLJumpTerm(hdrB, nil, st1), __th_1)
			__th_3 := xaAirLOpenBlkMut(hdrB, nil, []any{"loop-header"}, __th_2)
			return xaAirLEvalCond(
				alHead(args),
				env,
				bodyB,
				exitB,
				true,
				true,
				alCons([]any{alSym("while-after-cond"), bodyB, exitB, alTail(args), env, inTail, wantMv, hdrB}, kstk),
				__th_3,
			)
		}
	} else if alEq(hd, alSym("__xa_setq")) {
		if (!((argc == 2) && symbolp(alHead(args)))) {
			return xaAirLCont([]any{alSym("err"), "air-lower: __xa_setq requires var and expr"}, kstk, st)
		} else {
			nm := alStr(alHead(args))
			vh := xaSbGetVal(nm, env)
			if (!(pairp(vh) && alEq(alHead(vh), alSym("mut")))) {
				return xaAirLCont(
					[]any{alSym("err"), alCat("air-lower: __xa_setq on non-mutable or unbound var ", nm)},
					kstk,
					st,
				)
			} else {
				return xaAirLEval(
					nth(1, args),
					env,
					nil,
					1,
					alCons([]any{alSym("setq-val"), nth(1, vh), inTail, wantMv}, kstk),
					st,
				)
			}
		}
	} else if alEq(hd, alSym("__xa_raw_f64_struct")) {
		if (argc < 1) {
			return xaAirLCont([]any{alSym("err"), "air-lower: __xa_raw_f64_struct expects tag"}, kstk, st)
		} else {
			return xaAirLEvalArgs(
				alTail(args),
				env,
				alSym("raw-f64-struct"),
				[]any{alHead(args), inTail, wantMv},
				kstk,
				st,
			)
		}
	} else if alEq(hd, alSym("__xa_raw_i64_struct")) {
		if (argc < 1) {
			return xaAirLCont([]any{alSym("err"), "air-lower: __xa_raw_i64_struct expects tag"}, kstk, st)
		} else {
			return xaAirLEvalArgs(
				alTail(args),
				env,
				alSym("raw-i64-struct"),
				[]any{alHead(args), inTail, wantMv},
				kstk,
				st,
			)
		}
	} else if alEq(hd, alSym("__xa_raw_f64_ref")) {
		if (!(argc == 2)) {
			return xaAirLCont([]any{alSym("err"), "air-lower: __xa_raw_f64_ref expects 2 args"}, kstk, st)
		} else {
			idxE := nth(1, args)
			ci := func() any { if (numberp(idxE) && (idxE >= 1) && (idxE <= 6)) { return idxE }; return nil }()
			knf := func() any { if (ci == nil) { return nil }; return xaAirLKnownRawStructNf(120, alHead(args), env, st) }()
			evalList := func() any { if (ci == nil) { return args }; return []any{alHead(args)} }()
			return xaAirLEvalArgs(
				evalList,
				env,
				alSym("raw-f64-ref"),
				[]any{ci, inTail, wantMv, (numberp(knf) && (ci <= knf))},
				kstk,
				st,
			)
		}
	} else if alEq(hd, alSym("__xa_raw_i64_ref")) {
		if (!(argc == 2)) {
			return xaAirLCont([]any{alSym("err"), "air-lower: __xa_raw_i64_ref expects 2 args"}, kstk, st)
		} else {
			idxE := nth(1, args)
			ci := func() any { if (numberp(idxE) && (idxE >= 1) && (idxE <= 6)) { return idxE }; return nil }()
			knf := func() any { if (ci == nil) { return nil }; return xaAirLKnownRawStructNf(152, alHead(args), env, st) }()
			evalList := func() any { if (ci == nil) { return args }; return []any{alHead(args)} }()
			return xaAirLEvalArgs(
				evalList,
				env,
				alSym("raw-i64-ref"),
				[]any{ci, inTail, wantMv, (numberp(knf) && (ci <= knf))},
				kstk,
				st,
			)
		}
	} else if (alEq(hd, alSym("__xa_self_hdr")) && (argc == 1)) {
		return xaAirLS1Open(alHead(args), env, inTail, wantMv, kstk, st)
	} else if alEq(hd, alSym("__xa_lam_ret")) {
		nr := xaAirLEmitNil(st)
		return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, kstk, alTail(nr))
	} else if alEq(hd, alSym("__xa_plain_vec_p")) {
		if (!(argc == 1)) {
			return xaAirLCont([]any{alSym("err"), "air-lower: __xa_plain_vec_p expects 1 arg"}, kstk, st)
		} else {
			return xaAirLEval(
				nth(0, args),
				env,
				nil,
				1,
				alCons([]any{alSym("plain-vec-p"), inTail, wantMv}, kstk),
				st,
			)
		}
	} else if (alEq(hd, alSym("__xa_raw_f64_struct_p")) || alEq(hd, alSym("__xa_raw_i64_struct_p"))) {
		sub := func() any { if alEq(hd, alSym("__xa_raw_f64_struct_p")) { return 120 }; return 152 }()
		hn := alStr(hd)
		if (!(argc == 3)) {
			return xaAirLCont([]any{alSym("err"), alCat("air-lower: ", alCat(hn, " expects 3 args"))}, kstk, st)
		} else {
			nf := nth(1, args)
			tagSym := xaAirLUnwrapTagSym(nth(2, args))
			if ((!numberp(nf)) || f64p(nf) || (nf < 0) || (!(alTruthy(xaAirLFixnumFits((nf + 1)))))) {
				return xaAirLCont(
					[]any{alSym("err"), alCat("air-lower: ", alCat(hn, " expects valid field count"))},
					kstk,
					st,
				)
			} else if (!symbolp(tagSym)) {
				return xaAirLCont(
					[]any{alSym("err"), alCat("air-lower: ", alCat(hn, " expects quoted symbol tag"))},
					kstk,
					st,
				)
			} else {
				return xaAirLEval(
					nth(0, args),
					env,
					nil,
					1,
					alCons([]any{alSym("raw-struct-p"), sub, nf, tagSym, inTail, wantMv}, kstk),
					st,
				)
			}
		}
	} else {
		return xaAirLEvalCallRegion(hd, argc, args, env, fnSigs, inTail, wantMv, kstk, st)
	}
}

// Lower lexical bindings, branches, sequencing and multiple-value forms via pointer-`eq` symbol dispatch.
func xaAirLEvalCallControl(expr any, hd any, argc any, args any, env any, fnSigs any, inTail any, wantMv any, kstk any, st any) any {
	if alEq(hd, alSym("if")) {
		if ((argc < 2) || (argc > 3)) {
			return xaAirLCont([]any{alSym("err"), "air-lower: if expects 2 or 3 arguments"}, kstk, st)
		} else {
			tst := nth(0, args)
			thn := nth(1, args)
			els := func() any { if (argc == 3) { return nth(2, args) }; return nil }()
			brt := xaAirLFreshBlk("thn_", st)
			thnB := alHead(brt)
			bre := xaAirLFreshBlk("els_", alTail(brt))
			elsB := alHead(bre)
			st1 := xaAirOptKbSpGuard(tst, env, thnB, alTail(bre))
			vg := xaVlinSvIfGuard(tst, env, fnSigs, st1)
			return xaAirLEvalCond(
				tst,
				env,
				thnB,
				elsB,
				true,
				true,
				alCons([]any{alSym("if-after-test"), thnB, elsB, thn, els, env, inTail, wantMv, vg}, kstk),
				st1,
			)
		}
	} else if alEq(hd, alSym("let")) {
		if (argc < 1) {
			return xaAirLCont([]any{alSym("err"), "air-lower: let requires bindings"}, kstk, st)
		} else if (!alTruthy(xaAirProperListP(alHead(args)))) {
			return xaAirLCont([]any{alSym("err"), "air-lower: let bindings must be proper list"}, kstk, st)
		} else {
			cr := xaAirLCheckLetBinds(alHead(args), map[any]any{})
			if alTruthy(xaAirErrP(cr)) {
				return xaAirLCont([]any{alSym("err"), alTail(cr)}, kstk, st)
			} else if (alHead(args) == nil) {
				return xaAirLEvalSeq(alTail(args), env, inTail, wantMv, kstk, st)
			} else {
				b0 := xaAirLLetBindName(alHead(alHead(args)))
				return xaAirLEval(
					nth(1, b0),
					env,
					nil,
					1,
					alCons([]any{
						alSym("let-rhs"),
						alHead(b0),
						alTail(alHead(args)),
						nil,
						alTail(args),
						env,
						inTail,
						wantMv,
					}, kstk),
					st,
				)
			}
		}
	} else if alEq(hd, alSym("let*")) {
		if (argc < 1) {
			return xaAirLCont([]any{alSym("err"), "air-lower: let* requires bindings"}, kstk, st)
		} else if (!alTruthy(xaAirProperListP(alHead(args)))) {
			return xaAirLCont([]any{alSym("err"), "air-lower: let* bindings must be proper list"}, kstk, st)
		} else if (alHead(args) == nil) {
			return xaAirLEvalSeq(alTail(args), env, inTail, wantMv, kstk, st)
		} else {
			b0 := xaAirLLetBindName(alHead(alHead(args)))
			if (b0 == nil) {
				return xaAirLCont([]any{alSym("err"), "air-lower: malformed let* binding"}, kstk, st)
			} else {
				k1 := func() any { if (xaAirLStSetqnames(st) == nil) { return kstk }; return alCons([]any{alSym("restore-mkeys"), xaAirLStMutkeys(st)}, kstk) }()
				return xaAirLEval(
					nth(1, b0),
					env,
					nil,
					1,
					alCons([]any{alSym("letstar-rhs"), alHead(b0), alTail(alHead(args)), alTail(args), env, inTail, wantMv}, k1),
					st,
				)
			}
		}
	} else if alEq(hd, alSym("cond")) {
		if (args == nil) {
			nr := xaAirLEmitNil(st)
			return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, kstk, alTail(nr))
		} else {
			brj := xaAirLFreshBlk("cdj_", st)
			jblk := alHead(brj)
			st1 := alTail(brj)
			return xaAirLStepCondClause(args, env, inTail, wantMv, jblk, 0, kstk, st1)
		}
	} else if alEq(hd, alSym("and")) {
		if (args == nil) {
			tr := xaAirLEmitT(st)
			return xaAirLReturn([]any{alSym("ok"), alHead(tr)}, inTail, wantMv, kstk, alTail(tr))
		} else if (alTail(args) == nil) {
			return xaAirLEval(alHead(args), env, inTail, wantMv, kstk, st)
		} else {
			brj := xaAirLFreshBlk("anj_", st)
			jblk := alHead(brj)
			st1 := alTail(brj)
			return xaAirLEval(
				alHead(args),
				env,
				nil,
				1,
				alCons([]any{alSym("and-next"), alTail(args), env, inTail, wantMv, jblk, 0}, kstk),
				st1,
			)
		}
	} else if alEq(hd, alSym("or")) {
		if (args == nil) {
			nr := xaAirLEmitNil(st)
			return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, kstk, alTail(nr))
		} else if (alTail(args) == nil) {
			return xaAirLEval(alHead(args), env, inTail, wantMv, kstk, st)
		} else {
			brj := xaAirLFreshBlk("orj_", st)
			jblk := alHead(brj)
			st1 := alTail(brj)
			return xaAirLEval(
				alHead(args),
				env,
				nil,
				1,
				alCons([]any{alSym("or-next"), alTail(args), env, inTail, wantMv, jblk, 0}, kstk),
				st1,
			)
		}
	} else if alEq(hd, alSym("progn")) {
		return xaAirLEvalSeq(args, env, inTail, wantMv, kstk, st)
	} else if alEq(hd, alSym("case")) {
		if (argc < 1) {
			return xaAirLCont([]any{alSym("err"), "air-lower: case expects subject"}, kstk, st)
		} else {
			return xaAirLEval(
				alHead(args),
				env,
				nil,
				1,
				alCons([]any{alSym("case-subj"), alTail(args), env, inTail, wantMv}, kstk),
				st,
			)
		}
	} else if alEq(hd, alSym("->>")) {
		if (argc < 1) {
			return xaAirLCont([]any{alSym("err"), "air-lower: ->> requires at least 1 argument"}, kstk, st)
		} else {
			vr := xaAirLValidateThreadSteps(alTail(args))
			if alTruthy(xaAirErrP(vr)) {
				return xaAirLCont([]any{alSym("err"), alTail(vr)}, kstk, st)
			} else if (alTail(args) == nil) {
				return xaAirLEval(alHead(args), env, inTail, wantMv, kstk, st)
			} else {
				return xaAirLEval(
					alHead(args),
					env,
					nil,
					1,
					alCons([]any{alSym("thread-step"), alTail(args), env, inTail, wantMv}, kstk),
					st,
				)
			}
		}
	} else if alEq(hd, alSym("values")) {
		if (argc > 8) {
			return xaAirLCont([]any{alSym("err"), "values: more than 8 return values not supported"}, kstk, st)
		} else {
			return xaAirLEvalArgs(args, env, alSym("values"), []any{inTail, wantMv}, kstk, st)
		}
	} else if (alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) {
		if ((argc < 2) || (!alTruthy(xaAirProperListP(alHead(args))))) {
			return xaAirLCont([]any{alSym("err"), "air-lower: mv-let requires var list and producer"}, kstk, st)
		} else {
			vars := alHead(args)
			vr := xaAirLCheckMvVars(vars, map[any]any{})
			if alTruthy(xaAirErrP(vr)) {
				return xaAirLCont([]any{alSym("err"), alTail(vr)}, kstk, st)
			} else {
				nv := xaListLen(vars)
				prod := nth(1, args)
				body := alTail(alTail(args))
				return xaAirLEval(
					prod,
					env,
					nil,
					func() any {
						if (nv > 8) {
							return 8
						} else if (nv > 0) {
							return nv
						} else {
							return 1
						}
					}(),
					alCons([]any{alSym("mvlet-prod"), vars, nv, body, env, inTail, wantMv}, kstk),
					st,
				)
			}
		}
	} else {
		return xaAirLEvalCallLiteral(expr, hd, argc, args, env, fnSigs, inTail, wantMv, kstk, st)
	}
}

// Lower regions and nonlocal returns, preserving ordinary call precedence when no special form matches.
func xaAirLEvalCallRegion(hd any, argc any, args any, env any, fnSigs any, inTail any, wantMv any, kstk any, st any) any {
	if alEq(hd, alSym("with-arena")) {
		if (args == nil) {
			nr := xaAirLEmitNil(st)
			return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, kstk, alTail(nr))
		} else {
			oldAd := xaAirLStAdepth(st)
			st1 := xaAirLEmit0("h.arena.enter", nil, st)
			st2 := xaAirLStSetAdepth(st1, alWrap((oldAd + 1)))
			bmv := func() any { if alTruthy(inTail) { return xaAirLRetcntCapacity(xaAirLStRetcnt(st2)) }; return wantMv }()
			return xaAirLEvalSeq(
				args,
				env,
				nil,
				bmv,
				alCons([]any{alSym("arena-end"), oldAd, inTail, wantMv}, kstk),
				st2,
			)
		}
	} else if alEq(hd, alSym("catch-return")) {
		if (args == nil) {
			nr := xaAirLEmitNil(st)
			return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, kstk, alTail(nr))
		} else {
			bmv := func() any { if alTruthy(inTail) { return xaAirLRetcntCapacity(xaAirLStRetcnt(st)) }; return wantMv }()
			if (bmv > 8) {
				return xaAirLCont([]any{alSym("err"), "air-lower: catch-return exceeds max 8 values"}, kstk, st)
			} else {
				brh := xaAirLFreshBlk("ch_", st)
				hblk := alHead(brh)
				brj := xaAirLFreshBlk("cj_", alTail(brh))
				jblk := alHead(brj)
				st1 := alTail(brj)
				oldCs := xaAirLStCstack(st1)
				curAd := xaAirLStAdepth(st1)
				catchMkeys := xaAirLStMutkeys(st1)
				preMvals := xaAirLStMutvals(st1)
				st2 := xaAirLEmit0("h.catch.enter", []any{[]any{alSym("blk-ref"), hblk, nil}}, st1)
				handler := func() any { if (bmv > 1) { return hblk }; return nil }()
				st3 := xaAirLStSetCstack(st2, alCons([]any{jblk, curAd, bmv, catchMkeys, handler}, oldCs))
				return xaAirLEvalSeq(
					args,
					env,
					nil,
					bmv,
					alCons([]any{alSym("catch-end"), hblk, jblk, bmv, oldCs, inTail, wantMv, catchMkeys, preMvals}, kstk),
					st3,
				)
			}
		}
	} else if alEq(hd, alSym("return-val")) {
		cs := xaAirLStCstack(st)
		if (argc > 1) {
			return xaAirLCont([]any{alSym("err"), "air-lower: return-val expects at most 1 arg"}, kstk, st)
		} else if (args == nil) {
			nr := xaAirLEmitNil(st)
			return xaAirLCont(
				[]any{alSym("ok"), alHead(nr)},
				alCons([]any{alSym("ret-val-done")}, kstk),
				alTail(nr),
			)
		} else if (!(cs == nil)) {
			cmv := nth(2, alHead(cs))
			return xaAirLEval(alHead(args), env, nil, cmv, alCons([]any{alSym("ret-val-done")}, kstk), st)
		} else {
			rmv := xaAirLRetcntCapacity(xaAirLInferExprRetcnt(alHead(args), env, alCons(fnSigs, true)))
			if (rmv > 8) {
				return xaAirLCont([]any{alSym("err"), "air-lower: return-val exceeds max 8 return values"}, kstk, st)
			} else {
				return xaAirLEval(alHead(args), env, nil, rmv, alCons([]any{alSym("ret-val-done")}, kstk), st)
			}
		}
	} else {
		return xaAirLEvalCallPlanned(hd, alStr(hd), argc, args, env, fnSigs, inTail, wantMv, kstk, st)
	}
}

// Plan and lower a non-special-form symbol-headed call (direct function, builtin, FBIP, or closure).
func xaAirLEvalCallPlanned(hd any, hn any, argc any, args any, env any, fnSigs any, inTail any, wantMv any, kstk any, st any) any {
	if ((argc > 1030) && (!alTruthy(xaBiAliasP(hn))) && alTruthy(xaSbHasP(hn, env))) {
		return xaAirLEval(xaAirLWideCallForm(hd, args), env, inTail, wantMv, kstk, st)
	} else if ((argc > 1031) &&
		(alEqual(hn, "__xa_b_funcall") ||
			(alEqual(hn, "funcall") && (xaSbHasP(hn, env) == nil) && (xaSbHasP(hn, fnSigs) == nil)))) {
		return xaAirLEval(xaAirLWideCallForm(alHead(args), alTail(args)), env, inTail, wantMv, kstk, st)
	} else {
		pr := xaAirLPlanCallOpts(hn, argc, args, env, fnSigs, inTail, wantMv, xaAirLPureCloOkP(st))
		if alTruthy(xaAirErrP(pr)) {
			return xaAirLCont([]any{alSym("err"), alTail(pr)}, kstk, st)
		} else {
			plan := alTail(pr)
			tag := nth(0, plan)
			data := nth(1, plan)
			if alEq(tag, alSym("call-clo-sym")) {
				return xaAirLEvalArgs(alCons(hd, args), env, alSym("call-clo"), data, kstk, st)
			} else if (alEq(tag, alSym("prim-call-rt")) &&
				alEqual(nth(0, data), "rt_b_funcall") &&
				pairp(args) &&
				symbolp(alHead(args)) &&
				(!(alHead(args) == nil)) &&
				(!(alEq(alHead(args), true))) &&
				alTruthy(func() any {
					fnm := alStr(alHead(args))
					sig := func() any { if (alTruthy(xaBiAliasP(fnm)) || alTruthy(xaSbHasP(fnm, env))) { return nil }; return xaSbGetVal(fnm, fnSigs) }()
					return ((!(sig == nil)) && (xaListLen(alTail(args)) == nth(0, sig)))
				}())) {
				fnm := alStr(alHead(args))
				sig := xaSbGetVal(fnm, fnSigs)
				return xaAirLEvalArgs(
					alTail(args),
					env,
					alSym("call-fn"),
					[]any{fnm, nth(1, sig), nth(2, sig), inTail, wantMv, nth(3, sig), nth(4, sig)},
					kstk,
					st,
				)
			} else if (alEq(tag, alSym("prim-call-rt")) &&
				alEqual(nth(0, data), "rt_b_apply") &&
				alTruthy(inTail) &&
				alTruthy(xaAirLApplySpreadP(args, env, fnSigs))) {
				return xaAirLEval(
					alCons(alSym("__xa_b_funcall"), xaAirLApplySpreadArgs(args, nil)),
					env,
					inTail,
					wantMv,
					kstk,
					st,
				)
			} else if (alEq(tag, alSym("prim-call-rt")) &&
				alEqual(nth(0, data), "rt_b_apply") &&
				(argc == 2) &&
				alTruthy(xaAirLApplyVecP("apply", args, env, st))) {
				return xaAirLEvalArgs(
					alTail(args),
					env,
					alSym("prim-call-rt"),
					[]any{"rt_b_list_to_vec", nil, inTail, wantMv},
					kstk,
					st,
				)
			} else if (alEq(tag, alSym("prim-call-rt")) &&
				alEqual(hn, "apply") &&
				alTruthy(inTail) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alTruthy(xaAirProperListP(args)) &&
				(xaListLen(args) <= 7) &&
				(xaAirLStAdepth(st) == 0) &&
				(xaAirLStCstack(st) == nil) &&
				(alTruthy(xaAirLPureCloOkP(st)) ||
					(!(nth(1, data) == nil)) ||
					alTruthy(xaAirLDirectCalleeSymP(alHead(args), env, fnSigs))) &&
				alTruthy(func() any {
					tg := xaAirLTailRetguardKind(st)
					return ((tg == nil) || stringp(tg))
				}())) {
				return xaAirLEval(xaAirLApplyDispatch(args, env, fnSigs), env, inTail, wantMv, kstk, st)
			} else if (alEq(tag, alSym("prim-call-rt")) &&
				alEqual(nth(0, data), "rt_b_f64") &&
				(argc == 1) &&
				alTruthy(func() any {
					a0 := alHead(args)
					return alOr(
						f64p(a0),
						func() any {
							return alAnd(numberp(a0), func() any { return xaAirLFixnumFits(a0) })
						},
					)
				}())) {
				a0 := alHead(args)
				r := xaAirLEmitF64(func() any { if f64p(a0) { return a0 }; return f64(a0) }(), st)
				return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
			} else if (alEq(tag, alSym("prim-h")) &&
				(alEqual(nth(0, data), "h.fx.shl") || alEqual(nth(0, data), "h.fx.shr")) &&
				(argc == 2) &&
				numberp(nth(1, args)) &&
				(!(f64p(nth(1, args)))) &&
				(!(alEqual(nth(1, args), alMod(nth(1, args), 64))))) {
				return xaAirLEvalArgs([]any{alHead(args), alMod(nth(1, args), 64)}, env, tag, data, kstk, st)
			} else if (alEq(tag, alSym("prim-call-rt")) &&
				alEqual(nth(0, data), "rt_b_reverse") &&
				(argc == 1) &&
				alTruthy(xaAirLFbipVarP(0, alHead(args), env, st))) {
				return xaAirLEvalArgs(
					args,
					env,
					alSym("prim-call-rt"),
					[]any{"rt_fbip_reverse", nil, inTail, wantMv},
					kstk,
					st,
				)
			} else if (alEq(tag, alSym("prim-h")) &&
				alEqual(nth(0, data), "h.map.put") &&
				(argc == 3) &&
				alTruthy(xaAirLFbipVarP(1, alHead(args), env, st))) {
				return xaAirLEvalArgs(
					args,
					env,
					alSym("prim-call-rt"),
					[]any{"rt_fbip_map_put", nil, inTail, wantMv},
					kstk,
					st,
				)
			} else if ((argc == 1) &&
				((alEq(tag, alSym("prim-h")) && alEqual(nth(0, data), "h.vec.len")) ||
					(alEq(tag, alSym("prim-call-rt")) && alEqual(nth(0, data), "rt_b_len"))) &&
				numberp(xaAirLKnownRawStructNf(104, alHead(args), env, st))) {
				r := xaAirLEmitInt(xaAirLKnownRawStructNf(104, alHead(args), env, st), st)
				return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
			} else if ((argc == 2) &&
				((alEq(tag, alSym("prim-h")) && alEqual(nth(0, data), "h.vec.ref")) ||
					(alEq(tag, alSym("prim-call-rt")) && alEqual(nth(0, data), "rt_b_at"))) &&
				numberp(nth(1, args)) &&
				(!(f64p(nth(1, args)))) &&
				alTruthy(func() any {
					kn := xaAirLKnownRawStructNf(104, alHead(args), env, st)
					idx := nth(1, args)
					isAt := alEq(tag, alSym("prim-call-rt"))
					return alAnd(
						numberp(kn),
						func() any {
							return alOr(
								((idx >= 0) && (idx < kn)),
								func() any {
									return alAnd(isAt, func() any { return ((idx < 0) && ((kn + idx) >= 0)) })
								},
							)
						},
					)
				}())) {
				kn := xaAirLKnownRawStructNf(104, alHead(args), env, st)
				idx := nth(1, args)
				slot := func() any { if (idx < 0) { return alWrap((kn + idx)) }; return idx }()
				vn := xaSbGetVal(alStr(alHead(args)), env)
				r := xaAirLEmit1(
					"tv",
					"val",
					"l.load",
					[]any{
						[]any{alSym("imm-type"), "val"},
						[]any{alSym("var"), vn},
						[]any{alSym("imm-i"), alWrap((11 + alWrap((8 * slot))))},
					},
					st,
				)
				return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
			} else if ((alEq(tag, alSym("prim-h")) || alEq(tag, alSym("prim-call-rt"))) &&
				((argc == 3) ||
					alTruthy(stringEqAt(xaBiName(hn), 0, "strbuf-")) ||
					(xaAirLRoUpdIdx(xaBiName(hn), argc) >= 0) ||
					((argc == 4) && alEqual(xaBiName(hn), "u8-vec-fill")) ||
					((argc == 5) && alEqual(xaBiName(hn), "u8-vec-copy-str-2d"))) &&
				(!(xaAirLFbipUpdLbl(hn, args, env, st) == nil))) {
				return xaAirLEvalArgs(
					args,
					env,
					alSym("prim-call-rt"),
					[]any{
						xaAirLFbipUpdLbl(hn, args, env, st),
						func() any { if alEq(tag, alSym("prim-call-rt")) { return nth(1, data) }; return nil }(),
						inTail,
						wantMv,
					},
					kstk,
					st,
				)
			} else if (alEq(tag, alSym("prim-call-rt")) &&
				alEqual(nth(0, data), "rt_b_send") &&
				(argc == 2) &&
				(!(xaAirLSendMoveKind(nth(1, args), env, st) == nil))) {
				return xaAirLEvalArgs(
					args,
					env,
					alSym("prim-call-rt"),
					[]any{
						"rt_b_send",
						nth(1, data),
						inTail,
						wantMv,
						[]any{[]any{"send-move", xaAirLSendMoveKind(nth(1, args), env, st)}},
					},
					kstk,
					st,
				)
			} else {
				return xaAirLEvalArgs(args, env, tag, data, kstk, st)
			}
		}
	}
}

// Packed vector kind ("i64-vec" or "f64-vec") of a uniquely owned `send` message, else nil. Only stock-inert
// metadata: the `send-move` attr it yields is read solely by the opt-in ACR pass (`rt_acr_send_move`).
func xaAirLSendMoveKind(e any, env any, st any) any {
	ub := xaAirLUniqExprBase(e, env, st)
	if (alEqual(ub, "i64-vec") || alEqual(ub, "f64-vec")) {
		return ub
	} else {
		return nil
	}
}

// Test whether symbol expression `arg-expr` resolves in `env` to an unshadowed FBIP linear-ownership parameter
// in slot `kind-idx` (0=rlin, 1=mlin) of the current function's FBIP table.
func xaAirLFbipVarP(kindIdx any, argExpr any, env any, st any) any {
	fb := xaAirLStFbip(st)
	if ((fb == nil) || (!symbolp(argExpr))) {
		return nil
	} else {
		fm := nth(kindIdx, fb)
		if (fm == nil) {
			return nil
		} else {
			vh := xaSbGetVal(alStr(argExpr), env)
			return alAnd(stringp(vh), func() any { return xaSbHasP(vh, fm) })
		}
	}
}

// Element `i` of a list, or nil past its end.
func xaAirLNthOrNil(xs any, i any) any {
	if (!pairp(xs)) {
		return nil
	} else if (i <= 0) {
		return alHead(xs)
	} else {
		return xaAirLNthOrNil(alTail(xs), alWrap((i - 1)))
	}
}

// The function's FBIP slot `(rlin-map mlin-map known-struct-map uniq-map uniq-pending uret-tbl)` with element `i`
// replaced.
func xaAirLStSetFbipAt(st any, i any, v any) any {
	fb := xaAirLStFbip(st)
	return xaAirLStSetFbip(
		st,
		[]any{
			func() any { if (i == 0) { return v }; return xaAirLNthOrNil(fb, 0) }(),
			func() any { if (i == 1) { return v }; return xaAirLNthOrNil(fb, 1) }(),
			func() any { if (i == 2) { return v }; return xaAirLNthOrNil(fb, 2) }(),
			func() any { if (i == 3) { return v }; return xaAirLNthOrNil(fb, 3) }(),
			func() any { if (i == 4) { return v }; return xaAirLNthOrNil(fb, 4) }(),
			func() any { if (i == 5) { return v }; return xaAirLNthOrNil(fb, 5) }(),
		},
	)
}

// Key of a uniquely owned binding: the variable name and the SSA value it is bound to (so an alias under another
// name, or a rebinding, never inherits the ownership).
func xaAirLUniqKey(nm any, v any) any {
	return alCat(nm, alCat(" ", v))
}

// Record that the `__xa_uniq` (`!T` let initializer) result `v` owns a container of `base` at the current arena
// depth; the binding that receives it (`xa-air-l-uniq-bind`) claims the ownership.
func xaAirLUniqPend(st any, v any, base any) any {
	pm := xaAirLNthOrNil(xaAirLStFbip(st), 4)
	return xaAirLStSetFbipAt(
		st,
		4,
		xaSbPut(
			v,
			alCons(base, xaAirLStAdepth(st)),
			func() any { if (pm == nil) { return map[any]any{} }; return pm }(),
		),
	)
}

// Track unique ownership through a lexical binding of `nm` to `v`, mirroring the `__u:` entries: binding a
// pending `__xa_uniq` result makes `nm` its owner; any other binding of `nm` to `v` drops a stale ownership.
func xaAirLUniqBind(st any, nm any, v any) any {
	fb := xaAirLStFbip(st)
	um := xaAirLNthOrNil(fb, 3)
	pm := xaAirLNthOrNil(fb, 4)
	if (!stringp(v)) {
		return st
	} else if ((!(pm == nil)) && alTruthy(xaSbHasP(v, pm))) {
		return xaAirLStSetFbipAt(
			xaAirLStSetFbipAt(st, 4, alDel(pm, v)),
			3,
			xaSbPut(
				xaAirLUniqKey(nm, v),
				xaSbGetVal(v, pm),
				func() any { if (um == nil) { return map[any]any{} }; return um }(),
			),
		)
	} else if ((!(um == nil)) && alTruthy(xaSbHasP(xaAirLUniqKey(nm, v), um))) {
		return xaAirLStSetFbipAt(st, 3, alDel(um, xaAirLUniqKey(nm, v)))
	} else {
		return st
	}
}

// Carry the ownership facts of SSA value `v` bound to `sym` onto its flow refinement `nv` (the same object, which the
// branch now binds to `sym` instead): `-O2` linear-ownership membership (slots 0 and 1) and a `!T` owner entry (slot 3),
// so a guarded record parameter refined to kind `map` still updates in place.
func xaAirLRefineOwnCopy(sym any, v any, nv any, st any) any {
	fb := xaAirLStFbip(st)
	rm := xaAirLNthOrNil(fb, 0)
	mm := xaAirLNthOrNil(fb, 1)
	um := xaAirLNthOrNil(fb, 3)
	uk := xaAirLUniqKey(sym, v)
	st1 := func() any { if ((!(rm == nil)) && alTruthy(xaSbHasP(v, rm))) { return xaAirLStSetFbipAt(st, 0, xaSbPut(nv, true, rm)) }; return st }()
	st2 := func() any { if ((!(mm == nil)) && alTruthy(xaSbHasP(v, mm))) { return xaAirLStSetFbipAt(st1, 1, xaSbPut(nv, true, mm)) }; return st1 }()
	if ((!(um == nil)) && alTruthy(xaSbHasP(uk, um))) {
		return xaAirLStSetFbipAt(st2, 3, xaSbPut(xaAirLUniqKey(sym, nv), xaSbGetVal(uk, um), um))
	} else {
		return st2
	}
}

// Container kind owned by the immutable variable `e` names in `env`, when it was created at the current arena depth.
func xaAirLUniqSymBase(e any, env any, st any) any {
	um := xaAirLNthOrNil(xaAirLStFbip(st), 3)
	if ((um == nil) || (!symbolp(e)) || (e == nil) || alEq(e, true)) {
		return nil
	} else {
		nm := alStr(e)
		vh := xaSbGetVal(nm, env)
		ent := func() any { if stringp(vh) { return xaSbGetVal(xaAirLUniqKey(nm, vh), um) }; return nil }()
		if (pairp(ent) && alEqual(alTail(ent), xaAirLStAdepth(st))) {
			return alHead(ent)
		} else {
			return nil
		}
	}
}

// Builtins always allocating a fresh container (any even-arity `map` literal, as xa-uq-fresh-prod-type), mapped to its
// kind, else nil.
func xaAirLUniqFreshBase(bn any, argc any) any {
	if ((argc == 1) && alEqual(bn, "strbuf-new")) {
		return "strbuf"
	} else if (alEqual(bn, "vec") || ((argc == 2) && alEqual(bn, "vec-make"))) {
		return "vec"
	} else if ((alEqual(bn, "make-map") && (argc == 0)) || (alEqual(bn, "map") && (alMod(argc, 2) == 0))) {
		return "map"
	} else if (((argc == 2) && (alEqual(bn, "i64-vec-make") || alEqual(bn, "ffi-read-i64-vec"))) ||
		((argc == 1) && alEqual(bn, "i64-vec-from-list"))) {
		return "i64-vec"
	} else if (((argc == 1) && alEqual(bn, "f64-vec-from-list")) ||
		((argc == 2) &&
			(alEqual(bn, "f64-vec-make") ||
				alEqual(bn, "f64-vec-add") ||
				alEqual(bn, "f64-vec-mul") ||
				alEqual(bn, "f64-vec-scale") ||
				alEqual(bn, "ffi-read-f64-vec")))) {
		return "f64-vec"
	} else if (((argc == 1) && alEqual(bn, "f32-vec-from-list")) ||
		((argc == 2) &&
			(alEqual(bn, "f32-vec-make") || alEqual(bn, "f32-vec-add") || alEqual(bn, "f32-vec-scale")))) {
		return "f32-vec"
	} else if (((argc == 1) && alEqual(bn, "i32-vec-from-list")) ||
		((argc == 2) && (alEqual(bn, "i32-vec-make") || alEqual(bn, "i32-vec-add")))) {
		return "i32-vec"
	} else if (((argc == 1) && alEqual(bn, "u8-vec-from-list")) ||
		((argc == 2) &&
			(alEqual(bn, "u8-vec-make") ||
				alEqual(bn, "ffi-read-bytes") ||
				alEqual(bn, "sys-fd-read-bytes")))) {
		return "u8-vec"
	} else {
		return nil
	}
}

// Index of the packed vector an in-place SIMD builtin updates and returns (the trailing out f64-vec of the f32
// gather-dot builtins, the leading f64-vec of the f64 beam builtins and beam step, the leading i32-vec of the
// diversity selection, the destination u8-vec of `u8-vec-blit-2d`), else -1.
func xaAirLRoUpdIdx(bn any, argc any) any {
	if ((argc == 8) && alEqual(bn, "f32-vec-dot-batch")) {
		return 7
	} else if ((argc == 9) && alEqual(bn, "ext-bytes-f32-dot-batch")) {
		return 8
	} else if ((argc == 4) && alEqual(bn, "ext-bytes-f32-beam-search")) {
		return 3
	} else if ((argc == 9) && alEqual(bn, "u8-vec-png-unfilter-row")) {
		return 2
	} else if (((argc == 8) && alEqual(bn, "u8-vec-byte-op")) ||
		((argc == 6) && (alEqual(bn, "i32-vec-vp8l-xform") || alEqual(bn, "u8-vec-vp8-lpf")))) {
		return 1
	} else if (((argc == 8) &&
			(alEqual(bn, "u8-vec-blit-2d") ||
				alEqual(bn, "u8-vec-macc-u8") ||
				alEqual(bn, "u8-vec-resample-h") ||
				alEqual(bn, "u8-vec-resample-v16"))) ||
		((argc == 7) &&
			(alEqual(bn, "u8-vec-deinterleave") ||
				alEqual(bn, "u8-vec-interleave") ||
				alEqual(bn, "secret-slot-aead-seal-into") ||
				alEqual(bn, "secret-slot-aead-open-into") ||
				alEqual(bn, "i32-vec-argon2-fill-block") ||
				alEqual(bn, "i64-vec-jpeg-fdct8x8"))) ||
		((argc == 6) && (alEqual(bn, "u8-vec-lut256") || alEqual(bn, "u8-vec-swizzle4"))) ||
		((argc == 5) && (alEqual(bn, "u8-vec-copy") || alEqual(bn, "i32-vec-jpeg-idct8x8")))) {
		return 0
	} else if ((argc == 7) && alEqual(bn, "f32-vec-dot-rows")) {
		return 6
	} else if ((argc == 6) && (alEqual(bn, "u8-vec-hamming-rows") || alEqual(bn, "u8-vec-adc-rows"))) {
		return 5
	} else if (((argc == 4) && alEqual(bn, "f64-beam-reset")) ||
		((argc == 7) && alEqual(bn, "f64-beam-merge")) ||
		((argc == 2) && alEqual(bn, "f64-beam-pop")) ||
		((argc == 3) && alEqual(bn, "f64-beam-sort")) ||
		((argc == 10) && alEqual(bn, "f32-vec-rng-select")) ||
		((argc == 10) && alEqual(bn, "f32-beam-step")) ||
		((argc == 10) && alEqual(bn, "f32-beam-search")) ||
		((argc == 4) &&
			(alEqual(bn, "i64-vec-ntt") || alEqual(bn, "i64-vec-pqmul") || alEqual(bn, "i64-vec-ecc")))) {
		return 0
	} else {
		return -1
	}
}

// Packed vector kind an xa-air-l-ro-upd-idx builtin updates: i32-vec for the diversity selection, i64-vec for
// `i64-vec-ntt`, `i64-vec-pqmul` and `i64-vec-ecc`, u8-vec for `u8-vec-blit-2d` and `u8-vec-copy`, else f64-vec.
func xaAirLRoUpdBase(bn any) any {
	if (alEqual(bn, "f32-vec-rng-select") ||
		alEqual(bn, "u8-vec-resample-h") ||
		alEqual(bn, "i32-vec-argon2-fill-block") ||
		alEqual(bn, "i32-vec-vp8l-xform") ||
		alEqual(bn, "i32-vec-jpeg-idct8x8")) {
		return "i32-vec"
	} else if (alEqual(bn, "u8-vec-blit-2d") ||
		alEqual(bn, "u8-vec-copy") ||
		alEqual(bn, "u8-vec-byte-op") ||
		alEqual(bn, "u8-vec-lut256") ||
		alEqual(bn, "u8-vec-swizzle4") ||
		alEqual(bn, "u8-vec-deinterleave") ||
		alEqual(bn, "u8-vec-interleave") ||
		alEqual(bn, "u8-vec-macc-u8") ||
		alEqual(bn, "u8-vec-resample-v16") ||
		alEqual(bn, "u8-vec-png-unfilter-row") ||
		alEqual(bn, "u8-vec-vp8-lpf") ||
		alEqual(bn, "secret-slot-aead-seal-into") ||
		alEqual(bn, "secret-slot-aead-open-into")) {
		return "u8-vec"
	} else if (alEqual(bn, "i64-vec-ntt") ||
		alEqual(bn, "i64-vec-pqmul") ||
		alEqual(bn, "i64-vec-ecc") ||
		alEqual(bn, "i64-vec-jpeg-fdct8x8")) {
		return "i64-vec"
	} else {
		return "f64-vec"
	}
}

// Argument index of the container an ownership-preserving update builtin returns, else -1.
func xaAirLUniqUpdIdx(bn any, argc any) any {
	if (alTruthy(xaStrbufUpdateP(bn, argc)) || ((argc == 1) && alEqual(bn, "strbuf-clear!"))) {
		return 0
	} else if ((argc == 3) && alEqual(bn, "f64-vec-axpy")) {
		return 2
	} else if (xaAirLRoUpdIdx(bn, argc) >= 0) {
		return xaAirLRoUpdIdx(bn, argc)
	} else if ((argc == 3) &&
		(alEqual(bn, "put") ||
			alEqual(bn, "vec-set") ||
			alEqual(bn, "i64-vec-set") ||
			alEqual(bn, "f64-vec-set") ||
			alEqual(bn, "f32-vec-set") ||
			alEqual(bn, "i32-vec-set") ||
			alEqual(bn, "u8-vec-set") ||
			alEqual(bn, "u8-vec-set-u16") ||
			alEqual(bn, "u8-vec-set-u32") ||
			alEqual(bn, "u8-vec-set-u56") ||
			alEqual(bn, "u8-vec-copy-str") ||
			alEqual(bn, "map-put") ||
			alEqual(bn, "ffi-read-f64-vec-into!"))) {
		return 0
	} else if ((argc == 4) && alEqual(bn, "u8-vec-fill")) {
		return 0
	} else if ((argc == 5) && alEqual(bn, "u8-vec-copy-str-2d")) {
		return 0
	} else {
		return -1
	}
}

// Container kind of a uniquely owned value an expression yields: an owning variable, a `__xa_uniq` initializer, a
// fresh-container builtin, a direct call of a `!T`-returning module function, an update chain on one, or an
// `if`/`cond`/`case`/`progn`/`let`/`let*`/`mv-let` join (an ADT `match` expansion included) whose every value arm
// yields that kind (the uniqueness checker's `ufresh` join, where each arm consumes its owner); else nil.
func xaAirLUniqExprBase(e any, env any, st any) any {
	return xaAirLUniqWalk([]any{alCons(e, nil)}, nil, env, st)
}

// `(apply vec ...)` calling the builtin `vec` (its `__xa_b_vec` alias, or a bare `vec` no binding or module function
// shadows): rt_b_apply then always returns a freshly allocated vector, matching xa-uq-apply-vec-p.
func xaAirLApplyVecP(bn any, args any, env any, st any) any {
	return alAnd(
		alEqual(bn, "apply"),
		func() any {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd(
						pairp(alTail(args)),
						func() any {
							return alAnd(
								symbolp(alHead(args)),
								func() any {
									return alAnd(
										(!(alHead(args) == nil)),
										func() any {
											return func() any {
												fnm := alStr(alHead(args))
												return (alEqual(fnm, "__xa_b_vec") ||
													(alEqual(fnm, "vec") &&
														(!(alTruthy(xaSbHasP(fnm, env)))) &&
														(!(alTruthy(xaSbHasP(fnm, xaAirLStFnsigs(st)))))))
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
}

// Container kind a direct call of module function `hn` returns uniquely: its declared `!T` return base in the
// uniqueness table (FBIP slot 5), whose checker proved every result of that body an unaliased unique value, else nil.
func xaAirLUniqCallBase(hn any, st any) any {
	ut := xaAirLNthOrNil(xaAirLStFbip(st), 5)
	if (ut == nil) {
		return nil
	} else {
		uhit := xaUqUtblGet(hn, ut)
		ru := func() any { if (pairp(uhit) && pairp(alTail(uhit))) { return alTail(alTail(uhit)) }; return nil }()
		if (stringp(ru) && alTruthy(xaTypeFbipBaseP(ru))) {
			return ru
		} else {
			return nil
		}
	}
}

// Lambda lowering state `st-lam` given the enclosing function's uniqueness table, so a `!T`-returning call result
// inside the closure body also updates in place (the closure's own ownership maps start empty).
func xaAirLStInheritUret(st any, stLam any) any {
	ut := xaAirLNthOrNil(xaAirLStFbip(st), 5)
	km := func() any { if alTruthy(xaVlinSvNotcP(st)) { return xaSbPut(" ?notc", true, map[any]any{}) }; return nil }()
	if ((ut == nil) && (km == nil)) {
		return stLam
	} else {
		return xaAirLStSetFbip(stLam, []any{nil, nil, km, nil, nil, ut})
	}
}

// In-place `rt_fbip_*` routine for an update on a uniquely owned container, else nil. A uniquely owned builder's
// `strbuf-to-str` gets the consuming `rt_fbip_strbuf_to_str`, which xa-air-sbf-fn keeps only where the builder is
// dead after the call.
func xaAirLFbipUpdLbl(hn any, args any, env any, st any) any {
	bn := xaBiName(hn)
	if (alTruthy(stringEqAt(bn, 0, "strbuf-")) &&
		(alTruthy(xaStrbufUpdateP(bn, xaListLen(args))) ||
			((alEqual(bn, "strbuf-clear!") || alEqual(bn, "strbuf-to-str")) && (xaListLen(args) == 1)))) {
		if alEqual(xaAirLUniqExprBase(alHead(args), env, st), "strbuf") {
			return alCat("rt_fbip", alSub(nth(1, xaBuiltinInfo(bn)), 4, alLen(nth(1, xaBuiltinInfo(bn)))))
		} else {
			return nil
		}
	} else if alEqual(bn, "put") {
		ub := xaAirLUniqExprBase(alHead(args), env, st)
		if alEqual(ub, "map") {
			return "rt_fbip_map_put"
		} else if alEqual(ub, "i64-vec") {
			return "rt_fbip_i64_vec_set"
		} else if alEqual(ub, "f64-vec") {
			return "rt_fbip_f64_vec_set"
		} else if alEqual(ub, "f32-vec") {
			return "rt_fbip_f32_vec_set"
		} else if alEqual(ub, "i32-vec") {
			return "rt_fbip_i32_vec_set"
		} else if alEqual(ub, "u8-vec") {
			return "rt_fbip_u8_vec_set"
		} else if alEqual(ub, "vec") {
			return "rt_fbip_vec_set"
		} else {
			return nil
		}
	} else if alEqual(bn, "f64-vec-axpy") {
		if (xaAirLUniqExprBase(nth(2, args), env, st) == nil) {
			return nil
		} else {
			return "rt_fbip_f64_vec_axpy"
		}
	} else if (xaAirLRoUpdIdx(bn, xaListLen(args)) >= 0) {
		if alEqual(xaAirLUniqExprBase(nth(xaAirLRoUpdIdx(bn, xaListLen(args)), args), env, st), xaAirLRoUpdBase(bn)) {
			return alCat("rt_fbip_", alSub(nth(1, xaBuiltinInfo(bn)), 5, alLen(nth(1, xaBuiltinInfo(bn)))))
		} else {
			return nil
		}
	} else if alEqual(bn, "u8-vec-copy-str") {
		if alEqual(xaAirLUniqExprBase(alHead(args), env, st), "u8-vec") {
			return "rt_fbip_u8_vec_copy_str"
		} else {
			return nil
		}
	} else if alEqual(bn, "u8-vec-copy-str-2d") {
		if alEqual(xaAirLUniqExprBase(alHead(args), env, st), "u8-vec") {
			return "rt_fbip_u8_vec_copy_str_2d"
		} else {
			return nil
		}
	} else if alEqual(bn, "u8-vec-fill") {
		if alEqual(xaAirLUniqExprBase(alHead(args), env, st), "u8-vec") {
			return "rt_fbip_u8_vec_fill"
		} else {
			return nil
		}
	} else if (alEqual(bn, "u8-vec-set-u16") ||
		alEqual(bn, "u8-vec-set-u32") ||
		alEqual(bn, "u8-vec-set-u56")) {
		if alEqual(xaAirLUniqExprBase(alHead(args), env, st), "u8-vec") {
			return alCat("rt_fbip_", alSub(nth(1, xaBuiltinInfo(bn)), 5, alLen(nth(1, xaBuiltinInfo(bn)))))
		} else {
			return nil
		}
	} else if alEqual(bn, "ffi-read-f64-vec-into!") {
		if alEqual(xaAirLUniqExprBase(alHead(args), env, st), "f64-vec") {
			return "rt_fbip_ffi_read_f64_vec_into"
		} else {
			return nil
		}
	} else if (!(alEqual(bn, "vec-set") ||
		alEqual(bn, "i64-vec-set") ||
		alEqual(bn, "f64-vec-set") ||
		alEqual(bn, "f32-vec-set") ||
		alEqual(bn, "i32-vec-set") ||
		alEqual(bn, "u8-vec-set") ||
		alEqual(bn, "map-put"))) {
		return nil
	} else if (xaAirLUniqExprBase(alHead(args), env, st) == nil) {
		return nil
	} else if alEqual(bn, "vec-set") {
		return "rt_fbip_vec_set"
	} else if alEqual(bn, "map-put") {
		return "rt_fbip_map_put"
	} else {
		return alCat("rt_fbip_", alCat(alSub(bn, 0, alWrap((alLen(bn) - 8))), "_vec_set"))
	}
}

// Map a list of certified FBIP parameter names through the function's entry environment into SSA-name lookup maps.
func xaAirLFbipBindMap(pnames any, env any, acc any) any {
	if (pnames == nil) {
		return acc
	} else {
		vh := xaSbGetVal(alHead(pnames), env)
		return xaAirLFbipBindMap(
			alTail(pnames),
			env,
			func() any { if stringp(vh) { return xaSbPut(vh, true, acc) }; return acc }(),
		)
	}
}

// Collect certified FBIP linear-ownership parameter names `(rlin-names mlin-names)` for `fname` from `-O2` `lintbl`.
func xaAirLCmodFbipPnamesLoop(fname any, pnames any, cmod any, rAcc any, mAcc any) any {
	if (pnames == nil) {
		if ((rAcc == nil) && (mAcc == nil)) {
			return nil
		} else {
			return []any{rAcc, mAcc}
		}
	} else {
		pn := alHead(pnames)
		return xaAirLCmodFbipPnamesLoop(
			fname,
			alTail(pnames),
			cmod,
			func() any { if alTruthy(xaO2ParamRlinP(fname, pn, cmod)) { return alCons(pn, rAcc) }; return rAcc }(),
			func() any { if alTruthy(xaO2ParamMlinP(fname, pn, cmod)) { return alCons(pn, mAcc) }; return mAcc }(),
		)
	}
}

// Desugar of a tail (apply f p1..pk L) with runtime list L. f/p/L are evaluated once, in order.
// Synthesize a numbered temporary symbol (`pfx + i`) used in tail `apply` desugaring.
func xaAirLApSym(pfx any, i any) any {
	return alSym(alCat(pfx, alStr(i)))
}

// Generate a list of `n` numbered temporary parameter symbols for tail `apply` prefix arguments.
func xaAirLApNames(pfx any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirLApNames(pfx, alWrap((i + 1)), n, alCons(xaAirLApSym(pfx, i), acc))
	}
}

// Pair temporary symbols with prefix argument expressions into `let*` binding forms.
func xaAirLApBinds(names any, exprs any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaAirLApBinds(alTail(names), alTail(exprs), alCons([]any{alHead(names), alHead(exprs)}, acc))
	}
}

// (cdr^i lv)
// Build nested `__xa_b_cdr` calls indexing the i-th tail of a runtime `apply` argument list.
func xaAirLApTailExpr(lv any, i any) any {
	if (i == 0) {
		return lv
	} else {
		return xaAirLApTailExpr([]any{alSym("__xa_b_cdr"), lv}, alWrap((i - 1)))
	}
}

// Build `(__xa_b_car (cdr^i lv))` extraction forms for elements `0..n-1` of a runtime `apply` list.
func xaAirLApElems(lv any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirLApElems(
			lv,
			alWrap((i + 1)),
			n,
			alCons([]any{alSym("__xa_b_car"), xaAirLApTailExpr(lv, i)}, acc),
		)
	}
}

// Build `(__xa_b_pairp (cdr^i lv))` guards verifying a runtime `apply` list has at least `n` cons cells.
func xaAirLApPairs(lv any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirLApPairs(
			lv,
			alWrap((i + 1)),
			n,
			alCons([]any{alSym("__xa_b_pairp"), xaAirLApTailExpr(lv, i)}, acc),
		)
	}
}

// Construct one `cond` branch matching an exact `n`-element runtime list and tail-calling via `__xa_b_funcall`.
func xaAirLApClause(fv any, pnames any, lv any, n any) any {
	return []any{
		alCons(alSym("and"), append(
			xaAirLApPairs(lv, 0, n, nil),
			[]any{[]any{alSym("__xa_b_null"), xaAirLApTailExpr(lv, n)}},
		)),
		alCons(alSym("__xa_b_funcall"), alCons(fv, append(pnames, xaAirLApElems(lv, 0, n, nil)))),
	}
}

// Generate `cond` dispatch clauses for runtime `apply` list lengths from `n` up to `max`.
func xaAirLApClauses(fv any, pnames any, lv any, n any, max_2 any, acc any) any {
	if (n > max_2) {
		return reverse(acc)
	} else {
		return xaAirLApClauses(
			fv,
			pnames,
			lv,
			alWrap((n + 1)),
			max_2,
			alCons(xaAirLApClause(fv, pnames, lv, n), acc),
		)
	}
}

// Desugar a tail `(apply f p1..pk L)` into a `let*` + `cond` dispatching list lengths up to 6 total args
// to guaranteed tail `__xa_b_funcall` calls.
func xaAirLApplyDispatch(args any, env any, fnSigs any) any {
	f := alHead(args)
	k := alWrap((xaListLen(args) - 2))
	ps := alTail(reverse(alTail(reverse(args))))
	lexpr := alHead(reverse(args))
	direct := xaAirLDirectCalleeSymP(f, env, fnSigs)
	fsym := alSym("__xa_ap_f")
	fv := func() any { if alTruthy(direct) { return f }; return fsym }()
	pnames := xaAirLApNames("__xa_ap_a", 0, k, nil)
	lv := alSym("__xa_ap_l")
	binds := append(
		func() any { if alTruthy(direct) { return nil }; return []any{[]any{fsym, f}} }(),
		append(xaAirLApBinds(pnames, ps, nil), []any{[]any{lv, lexpr}}),
	)
	clauses := xaAirLApClauses(fv, pnames, lv, 0, alWrap((6 - k)), nil)
	fallback := []any{1, alCons(alSym("__xa_b_apply"), alCons(fv, append(pnames, []any{lv})))}
	return []any{alSym("let*"), binds, alCons(alSym("cond"), append(clauses, []any{fallback}))}
}

// (apply f p... (list e...)) whose last argument is a literal (list ...) call of the builtin list
func xaAirLApplySpreadP(args any, env any, fnSigs any) any {
	return alAnd(
		pairp(args),
		func() any {
			return alAnd(
				pairp(alTail(args)),
				func() any {
					return alAnd(
						xaAirProperListP(args),
						func() any {
							return func() any {
								l := alHead(reverse(args))
								return alAnd(
									pairp(l),
									func() any {
										return alAnd(
											xaAirProperListP(l),
											func() any {
												return (symbolp(alHead(l)) &&
													alEqual(alStr(alHead(l)), "list") &&
													(xaSbHasP("list", env) == nil) &&
													(xaSbHasP("list", fnSigs) == nil) &&
													(alWrap((xaListLen(args) + xaListLen(alTail(l)))) <= 1031))
											},
										)
									},
								)
							}()
						},
					)
				},
			)
		},
	)
}

// Splice the trailing literal `(list ...)` elements directly into the preceding `apply` argument list.
func xaAirLApplySpreadArgs(args any, acc any) any {
	if (alTail(args) == nil) {
		return append(reverse(acc), alTail(alHead(args)))
	} else {
		return xaAirLApplySpreadArgs(alTail(args), alCons(alHead(args), acc))
	}
}

// Populate a `name -> retcnt` map by iterating over all keys of the module function signature table.
func xaAirLFnsigsRetmapKeys(ks any, fnSigs any, m any) any {
	if (ks == nil) {
		return m
	} else {
		k := alHead(ks)
		sig := xaSbGetVal(k, fnSigs)
		return xaAirLFnsigsRetmapKeys(
			alTail(ks),
			fnSigs,
			func() any { if pairp(sig) { return xaSbPut(k, nth(1, sig), m) }; return m }(),
		)
	}
}

// Project the module `fn-sigs` table down to a `name -> retcnt` map for return-arity inference.
func xaAirLFnsigsToRetmap(fnSigs any) any {
	return xaAirLFnsigsRetmapKeys(mapKeys(fnSigs), fnSigs, map[any]any{})
}

// Check whether a symbol name denotes any recognized builtin or primitive (used for first-class builtin
// closure references and purity checks).
func xaAirLBuiltinSymP(hn any) any {
	return ((!(xaAirLPredKind(hn) == nil)) ||
		(!(xaAirLCmpOp(hn) == nil)) ||
		(!(xaAirLUnaryHOp(hn) == nil)) ||
		(!(xaAirLCompoundPairOps(hn) == nil)) ||
		(!(xaAirLBinaryHOp(hn) == nil)) ||
		(!(xaAirLTernaryHOp(hn) == nil)) ||
		(!(xaAirLRtBuiltin(hn) == nil)) ||
		alEqual(hn, "+") ||
		alEqual(hn, "-") ||
		alEqual(hn, "*") ||
		alEqual(hn, "/") ||
		alEqual(hn, "fx-") ||
		alEqual(hn, "list") ||
		alEqual(hn, "vec") ||
		alEqual(hn, "map") ||
		alEqual(hn, "cat") ||
		alEqual(hn, "string-append") ||
		alEqual(hn, "not") ||
		alEqual(hn, "null") ||
		alEqual(hn, "error") ||
		alEqual(hn, "__xa_contract_fail"))
}

// Main AST expression lowering entry: emit constants, resolve variables/functions/builtins as values, or
// dispatch list forms to `xa-air-l-eval-call`.
func xaAirLEval(expr any, env any, inTail any, wantMv any, kstk any, st any) any {
	if (expr == nil) {
		r := xaAirLEmitNil(st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if (alEq(expr, true) && (xaSbHasP("t", env) == nil)) {
		r := xaAirLEmitT(st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if numberp(expr) {
		r := xaAirLEmitInt(expr, st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if f64p(expr) {
		r := xaAirLEmitF64(expr, st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if stringp(expr) {
		r := xaAirLEmitStrConst(expr, st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if vecp(expr) {
		r := xaAirLEmitVecData(expr, st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if symbolp(expr) {
		nm := alStr(expr)
		isAlias := alAnd(
			(alLen(nm) > 0),
			func() any {
				return alAnd((alAt(nm, 0) == 95), func() any { return xaBiAliasP(nm) })
			},
		)
		vh := func() any { if alTruthy(isAlias) { return nil }; return xaSbGetVal(nm, env) }()
		if (!(vh == nil)) {
			return xaAirLReturn([]any{alSym("ok"), xaAirLLookupVar(vh, st)}, inTail, wantMv, kstk, st)
		} else {
			bnm := func() any { if alTruthy(isAlias) { return xaBiName(nm) }; return nm }()
			fh := func() any { if alTruthy(isAlias) { return nil }; return xaSbGetVal(nm, xaAirLStFnsigs(st)) }()
			if (!(fh == nil)) {
				fcaps := func() any { if alTruthy(xaAirVDynThunkP(nm)) { return 0 }; return nth(2, fh) }()
				attrs := xaAirLCapsAttrs(fcaps)
				st0 := xaAirLStAddCap(st, fcaps)
				r := xaAirLEmit1Attrs("clo", "val", "h.clo.new", []any{[]any{alSym("imm-sym"), nm}}, attrs, st0)
				return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
			} else if (alTruthy(xaAirLBuiltinSymP(bnm)) && alTruthy(xaAirLInlineOnlyBuiltinP(bnm))) {
				lr := xaAirLLowerLambda(
					[]any{alSym("__xa_fp_x")},
					[]any{[]any{alSym(alCat("__xa_b_", bnm)), alSym("__xa_fp_x")}},
					nil,
					st,
				)
				if alTruthy(xaAirErrP(alHead(lr))) {
					return xaAirLCont([]any{alSym("err"), alTail(alHead(lr))}, kstk, alTail(lr))
				} else {
					return xaAirLReturn([]any{alSym("ok"), alTail(alHead(lr))}, inTail, wantMv, kstk, alTail(lr))
				}
			} else if (alTruthy(xaAirLBuiltinSymP(bnm)) &&
				alEqual(bnm, "ffi-ext-bytes-wrap") &&
				alTruthy(xaSbHasP(" ?wasm", xaAirLStFnsigs(st)))) {
				return xaAirLCont([]any{alSym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"}, kstk, st)
			} else if alTruthy(xaAirLBuiltinSymP(bnm)) {
				bi := xaAirLRtBuiltin(bnm)
				cap0 := func() any { if (bi == nil) { return xaOpRequiredCap(bnm) }; return nth(3, bi) }()
				cap_2 := func() any { if (alEqual(cap0, "dyn") && alTruthy(xaAirLPureCloOkP(st))) { return nil }; return cap0 }()
				attrs := func() any { if (cap_2 == nil) { return nil }; return []any{[]any{"cap", cap_2}} }()
				st0 := func() any { if (cap_2 == nil) { return st }; return xaAirLStAddCap(st, xaAirCapBit(cap_2)) }()
				r := xaAirLEmit1Attrs("clo", "val", "h.clo.new", []any{[]any{alSym("imm-sym"), nm}}, attrs, st0)
				return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
			} else if alEqual(nm, "t") {
				r := xaAirLEmitT(st)
				return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
			} else if alEqual(nm, "nil") {
				r := xaAirLEmitNil(st)
				return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
			} else {
				return xaAirLCont([]any{alSym("err"), alCat("Unbound variable: ", nm)}, kstk, st)
			}
		}
	} else if pairp(expr) {
		if (xaAirLStDbg(st) == nil) {
			return xaAirLEvalCall(expr, env, inTail, wantMv, kstk, st)
		} else {
			return xaDwsLEvalCall(expr, env, inTail, wantMv, kstk, st)
		}
	} else {
		return xaAirLCont([]any{alSym("err"), "air-lower: unsupported expression form"}, kstk, st)
	}
}

// Identify continuation frame tags that simply propagate an already-terminated (`term`) control-flow
// result upward without emitting dead code.
func xaAirLContTermPassP(tag any) any {
	return (alEq(tag, alSym("seq")) ||
		alEq(tag, alSym("args-next")) ||
		alEq(tag, alSym("thread-step")) ||
		alEq(tag, alSym("let-rhs")) ||
		alEq(tag, alSym("letstar-rhs")) ||
		alEq(tag, alSym("mvlet-prod")) ||
		alEq(tag, alSym("setq-val")) ||
		alEq(tag, alSym("cond-val")) ||
		alEq(tag, alSym("cond-null")) ||
		alEq(tag, alSym("cond-cmp-l")) ||
		alEq(tag, alSym("cond-cmp-r")) ||
		alEq(tag, alSym("cond-is")) ||
		alEq(tag, alSym("cond-plain-vec-p")) ||
		alEq(tag, alSym("cond-raw-struct-p")) ||
		alEq(tag, alSym("cond-seq")) ||
		alEq(tag, alSym("cond-env-exit")) ||
		alEq(tag, alSym("cond-let-rhs")) ||
		alEq(tag, alSym("cond-letstar-rhs")) ||
		alEq(tag, alSym("case-subj")) ||
		alEq(tag, alSym("ret-val-done")) ||
		alEq(tag, alSym("val-null")) ||
		alEq(tag, alSym("val-is")) ||
		alEq(tag, alSym("val-cmp")) ||
		alEq(tag, alSym("bin-with-val")) ||
		alEq(tag, alSym("pair2")) ||
		alEq(tag, alSym("plain-vec-p")) ||
		alEq(tag, alSym("raw-struct-p")))
}

// Lower `__xa_plain_vec_p`: return `t` iff `v` is a tag-5 boxed vector with subtag 104 (excluding raw structs
// 120/152). The vec-family test uses `h.is` and the subtag read goes through an `h.refine (kind vec)` justified
// by it, so the `-5` header offset stays inside a verified AIR-H kind window.
func xaAirLEmitPlainVecP(v any, inTail any, wantMv any, rem any, st any) any {
	kr := xaAirLEmit1(
		"pvk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "vec"}, []any{alSym("var"), v}},
		st,
	)
	bh := xaAirLFreshBlk("pvh_", alTail(kr))
	bok := xaAirLFreshBlk("pvo_", alTail(bh))
	bf := xaAirLFreshBlk("pvf_", alTail(bok))
	bj := xaAirLFreshBlk("pvj_", alTail(bf))
	st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(kr), alHead(bh), alHead(bf), alTail(bj)), alTail(bj))
	st2 := xaAirLOpenBlkMut(alHead(bh), nil, nil, st1)
	vvr := xaAirLEmit1(
		"pvv",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), []any{"kind", "vec"}}},
		st2,
	)
	hdr := xaAirLEmit1(
		"pvhd",
		"i64",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			[]any{alSym("var"), alHead(vvr)},
			[]any{alSym("imm-i"), -5},
		},
		alTail(vvr),
	)
	subr := xaAirLEmit1(
		"pvsb",
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(hdr)}, []any{alSym("imm-i"), 248}},
		alTail(hdr),
	)
	i104 := xaAirLEmit1(
		"pv104",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 104}},
		alTail(subr),
	)
	st3 := xaAirLCloseBlk(xaAirLBrTerm(alHead(i104), alHead(bok), alHead(bf), alTail(i104)), alTail(i104))
	st4 := xaAirLOpenBlkMut(alHead(bok), nil, nil, st3)
	tvr := xaAirLEmitT(st4)
	st5 := xaAirLCloseBlk(xaAirLJumpTerm(alHead(bj), []any{alHead(tvr)}, alTail(tvr)), alTail(tvr))
	st6 := xaAirLOpenBlkMut(alHead(bf), nil, nil, st5)
	nvr := xaAirLEmitNil(st6)
	st7 := xaAirLCloseBlk(xaAirLJumpTerm(alHead(bj), []any{alHead(nvr)}, alTail(nvr)), alTail(nvr))
	vr := xaAirLFreshValsLoop("mr_", 1, st7, nil)
	pnames := alHead(vr)
	jparams := xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(pnames, nil), nil)
	st8 := xaAirLOpenBlkMut(alHead(bj), jparams, nil, alTail(vr))
	return xaAirLReturn([]any{alSym("ok"), alHead(pnames)}, inTail, wantMv, rem, st8)
}

// Lower `__xa_raw_{f64,i64}_struct_p`: emit short-circuiting kind (`h.is`, foldable by facts), exact header size
// (`8 * (nf + 2)` bytes, i.e. `nf + 1` slots) and slot-0 tag checks, reading the object directly; returns `t` or `nil`.
// The header and slot reads go through an `h.refine` justified by the kind test just branched on, so their negative
// and positive offsets stay in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint static kind.
func xaAirLEmitRawStructP(v any, sub any, nf any, tagSym any, inTail any, wantMv any, rem any, st any) any {
	kindStr := func() any { if (sub == 120) { return "raw-f64-struct" }; return "raw-i64-struct" }()
	kr := xaAirLEmit1(
		"rk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), kindStr}, []any{alSym("var"), v}},
		st,
	)
	bl := xaAirLFreshBlk("rsl_", alTail(kr))
	bt := xaAirLFreshBlk("rst_", alTail(bl))
	bok := xaAirLFreshBlk("rso_", alTail(bt))
	bf := xaAirLFreshBlk("rsf_", alTail(bok))
	bj := xaAirLFreshBlk("rsj_", alTail(bf))
	st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(kr), alHead(bl), alHead(bf), alTail(bj)), alTail(bj))
	st2 := xaAirLOpenBlkMut(alHead(bl), nil, nil, st1)
	vvr := xaAirLEmit1(
		"rsv",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), []any{"kind", kindStr}}},
		st2,
	)
	sv := alHead(vvr)
	hdr := xaAirLEmit1(
		"rhd",
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), sv}, []any{alSym("imm-i"), -5}},
		alTail(vvr),
	)
	szr := xaAirLEmit1(
		"rsz",
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(hdr)}, []any{alSym("imm-i"), 8}},
		alTail(hdr),
	)
	lck := xaAirLEmit1(
		"rlk",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(szr)}, []any{alSym("imm-i"), alWrap((8 * alWrap((nf + 2))))}},
		alTail(szr),
	)
	st3 := xaAirLCloseBlk(xaAirLBrTerm(alHead(lck), alHead(bt), alHead(bf), alTail(lck)), alTail(lck))
	st4 := xaAirLOpenBlkMut(alHead(bt), nil, nil, st3)
	t0r := xaAirLEmit1(
		"rt0_",
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, []any{alSym("var"), sv}, []any{alSym("imm-i"), 3}},
		st4,
	)
	tgr := xaAirLQuoteEval(tagSym, alTail(t0r))
	tck := xaAirLEmit1(
		"rtk",
		"b1",
		"h.eq",
		[]any{[]any{alSym("var"), alHead(t0r)}, []any{alSym("var"), alHead(tgr)}},
		alTail(tgr),
	)
	st5 := xaAirLCloseBlk(xaAirLBrTerm(alHead(tck), alHead(bok), alHead(bf), alTail(tck)), alTail(tck))
	st6 := xaAirLOpenBlkMut(alHead(bok), nil, nil, st5)
	tvr := xaAirLEmitT(st6)
	st7 := xaAirLCloseBlk(xaAirLJumpTerm(alHead(bj), []any{alHead(tvr)}, alTail(tvr)), alTail(tvr))
	st8 := xaAirLOpenBlkMut(alHead(bf), nil, nil, st7)
	nvr := xaAirLEmitNil(st8)
	st9 := xaAirLCloseBlk(xaAirLJumpTerm(alHead(bj), []any{alHead(nvr)}, alTail(nvr)), alTail(nvr))
	vr := xaAirLFreshValsLoop("mr_", 1, st9, nil)
	pnames := alHead(vr)
	jparams := xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(pnames, nil), nil)
	st10 := xaAirLOpenBlkMut(alHead(bj), jparams, nil, alTail(vr))
	return xaAirLReturn([]any{alSym("ok"), alHead(pnames)}, inTail, wantMv, rem, st10)
}

// Resume left-to-right argument evaluation, or emit the planned call once all values are available.
// local
func xaAirLContArgsNext(vres any, fr any, rem any, st any) any {
	todo := nth(1, fr)
	env := nth(2, fr)
	done := alCons(nth(1, vres), nth(3, fr))
	ctag := nth(4, fr)
	cdata := nth(5, fr)
	lastVs := nth(6, fr)
	if (todo == nil) {
		return xaAirOptKbSpCall(ctag, cdata, xaAppendFast(reverse(done), lastVs), env, rem, st)
	} else {
		return xaAirLEval(
			alHead(todo),
			env,
			nil,
			1,
			alCons([]any{alSym("args-next"), alTail(todo), env, done, ctag, cdata, lastVs}, rem),
			st,
		)
	}
}

// Pass the previous result to the next pipeline step, preserving tail context only for the final step.
// local
func xaAirLContThreadStep(vres any, fr any, rem any, st any) any {
	steps := nth(1, fr)
	env := nth(2, fr)
	inTail := nth(3, fr)
	wantMv := nth(4, fr)
	step := alHead(steps)
	rsteps := alTail(steps)
	if (rsteps == nil) {
		return xaAirLEvalThreadStep(step, nth(1, vres), env, inTail, wantMv, rem, st)
	} else {
		return xaAirLEvalThreadStep(
			step,
			nth(1, vres),
			env,
			nil,
			1,
			alCons([]any{alSym("thread-step"), rsteps, env, inTail, wantMv}, rem),
			st,
		)
	}
}

// Collect parallel binding values before extending the environment and entering the body.
// local
func xaAirLContLetRhs(vres any, fr any, rem any, st any) any {
	nm := nth(1, fr)
	todo := nth(2, fr)
	done := alCons(alCons(nm, nth(1, vres)), nth(3, fr))
	body := nth(4, fr)
	env := nth(5, fr)
	inTail := nth(6, fr)
	wantMv := nth(7, fr)
	if (todo == nil) {
		oldMkeys := xaAirLStMutkeys(st)
		br := xaAirLBindParallelEnvSt(reverse(done), env, st)
		nenv := alHead(br)
		st1 := alTail(br)
		rem1 := func() any { if (xaListLen(xaAirLStMutkeys(st1)) == xaListLen(oldMkeys)) { return rem }; return alCons([]any{alSym("restore-mkeys"), oldMkeys}, rem) }()
		return xaAirLEvalSeq(body, nenv, inTail, wantMv, rem1, st1)
	} else {
		bn := xaAirLLetBindName(alHead(todo))
		return xaAirLEval(
			nth(1, bn),
			env,
			nil,
			1,
			alCons([]any{alSym("let-rhs"), alHead(bn), alTail(todo), done, body, env, inTail, wantMv}, rem),
			st,
		)
	}
}

// Bind the latest value before evaluating the next sequential initializer or the body.
// local
func xaAirLContLetstarRhs(vres any, fr any, rem any, st any) any {
	nm := nth(1, fr)
	todo := nth(2, fr)
	body := nth(3, fr)
	br := xaAirLBindLex(nm, nth(1, vres), nth(4, fr), st)
	nenv := alHead(br)
	st1 := alTail(br)
	inTail := nth(5, fr)
	wantMv := nth(6, fr)
	if (todo == nil) {
		return xaAirLEvalSeq(body, nenv, inTail, wantMv, rem, st1)
	} else {
		bn := xaAirLLetBindName(alHead(todo))
		if (bn == nil) {
			return xaAirLCont([]any{alSym("err"), "air-lower: malformed let* binding"}, rem, st1)
		} else {
			return xaAirLEval(
				nth(1, bn),
				nenv,
				nil,
				1,
				alCons([]any{alSym("letstar-rhs"), alHead(bn), alTail(todo), body, nenv, inTail, wantMv}, rem),
				st1,
			)
		}
	}
}

// Bind the requested results of a multiple-value producer before lowering the body.
// local
func xaAirLContMvletProd(vres any, fr any, rem any, st any) any {
	vars := nth(1, fr)
	nv := nth(2, fr)
	body := nth(3, fr)
	env := nth(4, fr)
	inTail := nth(5, fr)
	wantMv := nth(6, fr)
	pr := xaAirLResToVars(vres, nv, st)
	oldMkeys := xaAirLStMutkeys(alTail(pr))
	br := xaAirLBindMvEnvSt(vars, alHead(pr), env, alTail(pr))
	nenv := alHead(br)
	st1 := alTail(br)
	rem1 := func() any { if (xaListLen(xaAirLStMutkeys(st1)) == xaListLen(oldMkeys)) { return rem }; return alCons([]any{alSym("restore-mkeys"), oldMkeys}, rem) }()
	return xaAirLEvalSeq(body, nenv, inTail, wantMv, rem1, st1)
}

// Record the assigned SSA value in the mutable environment and return it.
// local
func xaAirLContSetqVal(vres any, fr any, rem any, st any) any {
	mkey := nth(1, fr)
	inTail := nth(2, fr)
	wantMv := nth(3, fr)
	v := nth(1, vres)
	st1 := xaAirLStSetMut(
		st,
		xaAirLStMutkeys(st),
		xaSbPut(mkey, v, xaAirLStMutvals(st)),
		xaAirLStMutid(st),
	)
	return xaAirLReturn([]any{alSym("ok"), v}, inTail, wantMv, rem, st1)
}

// Lower the reachable loop body or exit after the condition has emitted its branches.
// local
func xaAirLContWhileAfterCond(vres any, fr any, rem any, st any) any {
	if alEq(alHead(vres), alSym("term")) {
		return xaAirLCont(vres, rem, st)
	} else {
		bodyB := nth(1, fr)
		exitB := nth(2, fr)
		body := nth(3, fr)
		inTail := nth(5, fr)
		wantMv := nth(6, fr)
		hdrB := nth(7, fr)
		rinfo := nth(1, vres)
		ht := nth(2, vres)
		hf := nth(3, vres)
		tenv := nth(4, vres)
		fenv := nth(5, vres)
		if alTruthy(ht) {
			st1 := xaAirLOpenBlkMut(bodyB, nil, nil, st)
			ar := xaAirLApplyRefine(bodyB, rinfo, tenv, st1)
			return xaAirLEvalSeq(
				body,
				alHead(ar),
				nil,
				1,
				alCons([]any{alSym("while-after-body"), hdrB, exitB, hf, inTail, wantMv, fenv, rinfo}, rem),
				alTail(ar),
			)
		} else if alTruthy(hf) {
			st1 := xaAirLOpenBlkMut(exitB, nil, nil, st)
			ar := xaAirLApplyRefine(exitB, rinfo, fenv, st1)
			nr := xaAirLEmitNil(alTail(ar))
			return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, rem, alTail(nr))
		} else {
			return xaAirLCont([]any{alSym("term")}, rem, st)
		}
	}
}

// Close the loop back edge unless the body terminated, then open any reachable exit.
// local
func xaAirLContWhileAfterBody(vres any, fr any, rem any, st any) any {
	hdrB := nth(1, fr)
	exitB := nth(2, fr)
	hf := nth(3, fr)
	inTail := nth(4, fr)
	wantMv := nth(5, fr)
	st1 := func() any { if alEq(alHead(vres), alSym("term")) { return st }; return xaAirLCloseBlk(xaAirLJumpTerm(hdrB, nil, st), st) }()
	if (hf == nil) {
		return xaAirLCont([]any{alSym("term")}, rem, st1)
	} else {
		st2 := xaAirLOpenBlkMut(exitB, nil, nil, st1)
		nr := xaAirLEmitNil(st2)
		return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, rem, alTail(nr))
	}
}

// Test a value for truthiness and refine its kind on the true edge when justified.
// local
func xaAirLContCondVal(vres any, fr any, rem any, st any) any {
	tv := nth(1, vres)
	tb := nth(1, fr)
	fb := nth(2, fr)
	env := nth(3, fr)
	rsym := func() any { if (xaListLen(fr) > 4) { return nth(4, fr) }; return nil }()
	okind := func() any { if (xaListLen(fr) > 5) { return nth(5, fr) }; return nil }()
	rc := xaAirLEmit1(
		"c",
		"b1",
		"h.null?",
		[]any{[]any{alSym("var"), tv}},
		xaAirOptKbSpNarrow(tv, tb, fb, st),
	)
	st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(rc), fb, tb, alTail(rc)), alTail(rc))
	rinfo := func() any { if ((!(rsym == nil)) && (!(okind == nil))) { return []any{tb, rsym, tv, okind} }; return nil }()
	return xaAirLCont([]any{alSym("cond-done"), rinfo, true, true, env, env}, rem, st1)
}

// Branch on nil and refine the non-nil value on the false edge when justified.
// local
func xaAirLContCondNull(vres any, fr any, rem any, st any) any {
	tv := nth(1, vres)
	tb := nth(1, fr)
	fb := nth(2, fr)
	env := nth(3, fr)
	rsym := func() any { if (xaListLen(fr) > 4) { return nth(4, fr) }; return nil }()
	okind := func() any { if (xaListLen(fr) > 5) { return nth(5, fr) }; return nil }()
	rc := xaAirLEmit1(
		"c",
		"b1",
		"h.null?",
		[]any{[]any{alSym("var"), tv}},
		xaAirOptKbSpNarrow(tv, fb, tb, st),
	)
	st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(rc), tb, fb, alTail(rc)), alTail(rc))
	rinfo := func() any { if ((!(rsym == nil)) && (!(okind == nil))) { return []any{fb, rsym, tv, okind} }; return nil }()
	return xaAirLCont([]any{alSym("cond-done"), rinfo, true, true, env, env}, rem, st1)
}

// Branch on a verified vector header subtag and propagate the kind on the true edge.
// local
func xaAirLContCondPlainVecP(vres any, fr any, rem any, st any) any {
	refSym := nth(1, fr)
	tb := nth(2, fr)
	fb := nth(3, fr)
	env := nth(4, fr)
	va := nth(1, vres)
	kr := xaAirLEmit1(
		"pvk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), "vec"}, []any{alSym("var"), va}},
		st,
	)
	bh := xaAirLFreshBlk("pvh_", alTail(kr))
	st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(kr), alHead(bh), fb, alTail(bh)), alTail(bh))
	st2 := xaAirLOpenBlkMut(alHead(bh), nil, nil, st1)
	vvr := xaAirLEmit1(
		"pvv",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), va}, []any{alSym("imm-fact"), []any{"kind", "vec"}}},
		st2,
	)
	hdr := xaAirLEmit1(
		"pvhd",
		"i64",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			[]any{alSym("var"), alHead(vvr)},
			[]any{alSym("imm-i"), -5},
		},
		alTail(vvr),
	)
	subr := xaAirLEmit1(
		"pvsb",
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(hdr)}, []any{alSym("imm-i"), 248}},
		alTail(hdr),
	)
	i104 := xaAirLEmit1(
		"pv104",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(subr)}, []any{alSym("imm-i"), 104}},
		alTail(subr),
	)
	st3 := xaAirLCloseBlk(xaAirLBrTerm(alHead(i104), tb, fb, alTail(i104)), alTail(i104))
	rinfo := func() any { if (refSym == nil) { return nil }; return []any{tb, refSym, va, "vec"} }()
	return xaAirLCont([]any{alSym("cond-done"), rinfo, true, true, env, env}, rem, st3)
}

// Branch on the raw struct kind, size, and tag before publishing its true-edge refinement.
// local
func xaAirLContCondRawStructP(vres any, fr any, rem any, st any) any {
	sub := nth(1, fr)
	nf := nth(2, fr)
	tagSym := nth(3, fr)
	refSym := nth(4, fr)
	tb := nth(5, fr)
	fb := nth(6, fr)
	env := nth(7, fr)
	va := nth(1, vres)
	kindStr := func() any { if (sub == 120) { return "raw-f64-struct" }; return "raw-i64-struct" }()
	kr := xaAirLEmit1(
		"rk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), kindStr}, []any{alSym("var"), va}},
		st,
	)
	bl := xaAirLFreshBlk("rsl_", alTail(kr))
	bt := xaAirLFreshBlk("rst_", alTail(bl))
	st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(kr), alHead(bl), fb, alTail(bt)), alTail(bt))
	st2 := xaAirLOpenBlkMut(alHead(bl), nil, nil, st1)
	vvr := xaAirLEmit1(
		"rsv",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), va}, []any{alSym("imm-fact"), []any{"kind", kindStr}}},
		st2,
	)
	sv := alHead(vvr)
	hdr := xaAirLEmit1(
		"rhd",
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), sv}, []any{alSym("imm-i"), -5}},
		alTail(vvr),
	)
	szr := xaAirLEmit1(
		"rsz",
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(hdr)}, []any{alSym("imm-i"), 8}},
		alTail(hdr),
	)
	lck := xaAirLEmit1(
		"rlk",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(szr)}, []any{alSym("imm-i"), alWrap((8 * alWrap((nf + 2))))}},
		alTail(szr),
	)
	st3 := xaAirLCloseBlk(xaAirLBrTerm(alHead(lck), alHead(bt), fb, alTail(lck)), alTail(lck))
	st4 := xaAirLOpenBlkMut(alHead(bt), nil, nil, st3)
	t0r := xaAirLEmit1(
		"rt0_",
		"val",
		"l.load",
		[]any{[]any{alSym("imm-type"), "val"}, []any{alSym("var"), sv}, []any{alSym("imm-i"), 3}},
		st4,
	)
	tgr := xaAirLQuoteEval(tagSym, alTail(t0r))
	tck := xaAirLEmit1(
		"rtk",
		"b1",
		"h.eq",
		[]any{[]any{alSym("var"), alHead(t0r)}, []any{alSym("var"), alHead(tgr)}},
		alTail(tgr),
	)
	st5 := xaAirLCloseBlk(xaAirLBrTerm(alHead(tck), tb, fb, alTail(tck)), alTail(tck))
	rinfo := func() any { if (refSym == nil) { return nil }; return []any{tb, refSym, va, kindStr} }()
	return xaAirLCont([]any{alSym("cond-done"), rinfo, true, true, env, env}, rem, st5)
}

// Evaluate the right operand of a condition comparison with the left result saved in its frame.
// local
func xaAirLContCondCmpL(vres any, fr any, rem any, st any) any {
	cop := nth(1, fr)
	e2 := nth(2, fr)
	env := nth(3, fr)
	tb := nth(4, fr)
	fb := nth(5, fr)
	return xaAirLEval(
		e2,
		env,
		nil,
		1,
		alCons([]any{alSym("cond-cmp-r"), cop, nth(1, vres), tb, fb, env}, rem),
		st,
	)
}

// Emit the comparison and close its conditional branch once both operands are available.
// local
func xaAirLContCondCmpR(vres any, fr any, rem any, st any) any {
	cop := nth(1, fr)
	v1 := nth(2, fr)
	v2 := nth(1, vres)
	tb := nth(3, fr)
	fb := nth(4, fr)
	env := nth(5, fr)
	rc := xaAirLEmit1("c", "b1", cop, []any{[]any{alSym("var"), v1}, []any{alSym("var"), v2}}, st)
	st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(rc), tb, fb, alTail(rc)), alTail(rc))
	return xaAirLCont([]any{alSym("cond-done"), nil, true, true, env, env}, rem, st1)
}

// Emit a kind-test branch and propagate its true-edge refinement.
// local
func xaAirLContCondIs(vres any, fr any, rem any, st any) any {
	pk := nth(1, fr)
	refSym := nth(2, fr)
	tb := nth(3, fr)
	fb := nth(4, fr)
	env := nth(5, fr)
	va := nth(1, vres)
	rc := xaAirLEmit1("c", "b1", "h.is", []any{[]any{alSym("imm-kind"), pk}, []any{alSym("var"), va}}, st)
	st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(rc), tb, fb, alTail(rc)), alTail(rc))
	rinfo := func() any { if (refSym == nil) { return nil }; return []any{tb, refSym, va, pk} }()
	return xaAirLCont([]any{alSym("cond-done"), rinfo, true, true, env, env}, rem, st1)
}

// Lower the next test on the true edge while retaining previously reachable false edges.
// local
func xaAirLContCondAndNext(vres any, fr any, rem any, st any) any {
	if alEq(alHead(vres), alSym("term")) {
		return xaAirLCont(vres, rem, st)
	} else if (nth(2, vres) == nil) {
		return xaAirLCont([]any{alSym("cond-done"), nil, nil, nth(3, vres), nth(3, fr), nth(3, fr)}, rem, st)
	} else {
		nxt := nth(1, fr)
		args := nth(2, fr)
		env := nth(3, fr)
		tb := nth(4, fr)
		fb := nth(5, fr)
		at := nth(6, fr)
		af := nth(7, fr)
		rinfo := nth(1, vres)
		hadF := nth(3, vres)
		st1 := xaAirLOpenBlkMut(nxt, nil, nil, st)
		ar := xaAirLApplyRefine(nxt, rinfo, nth(4, vres), st1)
		env1 := alHead(ar)
		st2 := alTail(ar)
		if (alTail(args) == nil) {
			return xaAirLEvalCond(
				alHead(args),
				env1,
				tb,
				fb,
				at,
				nil,
				alCons([]any{alSym("cond-join-hf"), hadF, env}, rem),
				st2,
			)
		} else {
			br := xaAirLFreshBlk("and_", st2)
			nxt2 := alHead(br)
			return xaAirLEvalCond(
				alHead(args),
				env1,
				nxt2,
				fb,
				true,
				nil,
				alCons([]any{alSym("cond-and-next"), nxt2, alTail(args), env1, tb, fb, at, af}, alCons([]any{alSym("cond-join-hf"), hadF, env}, rem)),
				alTail(br),
			)
		}
	}
}

// Lower the next test on the false edge while retaining previously reachable true edges.
// local
func xaAirLContCondOrNext(vres any, fr any, rem any, st any) any {
	if alEq(alHead(vres), alSym("term")) {
		return xaAirLCont(vres, rem, st)
	} else if (nth(3, vres) == nil) {
		return xaAirLCont([]any{alSym("cond-done"), nil, nth(2, vres), nil, nth(3, fr), nth(3, fr)}, rem, st)
	} else {
		nxt := nth(1, fr)
		args := nth(2, fr)
		env := nth(3, fr)
		tb := nth(4, fr)
		fb := nth(5, fr)
		at := nth(6, fr)
		af := nth(7, fr)
		rinfo := nth(1, vres)
		hadT := nth(2, vres)
		st1 := xaAirLOpenBlkMut(nxt, nil, nil, st)
		ar := xaAirLApplyRefine(nxt, rinfo, nth(5, vres), st1)
		env1 := alHead(ar)
		st2 := alTail(ar)
		if (alTail(args) == nil) {
			return xaAirLEvalCond(
				alHead(args),
				env1,
				tb,
				fb,
				nil,
				af,
				alCons([]any{alSym("cond-join-ht"), hadT, env}, rem),
				st2,
			)
		} else {
			br := xaAirLFreshBlk("or_", st2)
			nxt2 := alHead(br)
			return xaAirLEvalCond(
				alHead(args),
				env1,
				tb,
				nxt2,
				nil,
				true,
				alCons([]any{alSym("cond-or-next"), nxt2, alTail(args), env1, tb, fb, at, af}, alCons([]any{alSym("cond-join-ht"), hadT, env}, rem)),
				alTail(br),
			)
		}
	}
}

// Merge the false-edge reachability from the preceding test, discarding branch-local bindings.
// local
func xaAirLContCondJoinHf(vres any, fr any, rem any, st any) any {
	hadF := nth(1, fr)
	origEnv := nth(2, fr)
	if alEq(alHead(vres), alSym("term")) {
		if alTruthy(hadF) {
			return xaAirLCont([]any{alSym("cond-done"), nil, nil, true, origEnv, origEnv}, rem, st)
		} else {
			return xaAirLCont(vres, rem, st)
		}
	} else {
		return xaAirLCont(
			[]any{
				alSym("cond-done"),
				nth(1, vres),
				nth(2, vres),
				alOr(hadF, func() any { return nth(3, vres) }),
				nth(4, vres),
				origEnv,
			},
			rem,
			st,
		)
	}
}

// Merge the true-edge reachability from the preceding test, discarding branch-local bindings.
// local
func xaAirLContCondJoinHt(vres any, fr any, rem any, st any) any {
	hadT := nth(1, fr)
	origEnv := nth(2, fr)
	if alEq(alHead(vres), alSym("term")) {
		if alTruthy(hadT) {
			return xaAirLCont([]any{alSym("cond-done"), nil, true, nil, origEnv, origEnv}, rem, st)
		} else {
			return xaAirLCont(vres, rem, st)
		}
	} else {
		return xaAirLCont(
			[]any{
				alSym("cond-done"),
				nth(1, vres),
				alOr(hadT, func() any { return nth(2, vres) }),
				nth(3, vres),
				origEnv,
				nth(5, vres),
			},
			rem,
			st,
		)
	}
}

// Collect parallel initializers before evaluating a binding body in condition position.
// local
func xaAirLContCondLetRhs(vres any, fr any, rem any, st any) any {
	todo := nth(2, fr)
	done := alCons(alCons(nth(1, fr), nth(1, vres)), nth(3, fr))
	env := nth(5, fr)
	if (todo == nil) {
		br := xaAirLBindParallelEnvSt(reverse(done), env, st)
		return xaAirLEvalCondBody(
			nth(4, fr),
			alHead(br),
			nth(6, fr),
			nth(7, fr),
			nth(8, fr),
			nth(9, fr),
			env,
			rem,
			alTail(br),
		)
	} else {
		bn := xaAirLLetBindName(alHead(todo))
		return xaAirLEval(
			nth(1, bn),
			env,
			nil,
			1,
			alCons([]any{
				alSym("cond-let-rhs"),
				alHead(bn),
				alTail(todo),
				done,
				nth(4, fr),
				env,
				nth(6, fr),
				nth(7, fr),
				nth(8, fr),
				nth(9, fr),
			}, rem),
			st,
		)
	}
}

// Extend the condition environment before the next sequential initializer or body test.
// local
func xaAirLContCondLetstarRhs(vres any, fr any, rem any, st any) any {
	todo := nth(2, fr)
	br := xaAirLBindLex(nth(1, fr), nth(1, vres), nth(4, fr), st)
	nenv := alHead(br)
	st1 := alTail(br)
	if (todo == nil) {
		return xaAirLEvalCondBody(
			nth(3, fr),
			nenv,
			nth(5, fr),
			nth(6, fr),
			nth(7, fr),
			nth(8, fr),
			nth(9, fr),
			rem,
			st1,
		)
	} else {
		bn := xaAirLLetBindName(alHead(todo))
		return xaAirLEval(
			nth(1, bn),
			nenv,
			nil,
			1,
			alCons([]any{
				alSym("cond-letstar-rhs"),
				alHead(bn),
				alTail(todo),
				nth(3, fr),
				nenv,
				nth(5, fr),
				nth(6, fr),
				nth(7, fr),
				nth(8, fr),
				nth(9, fr),
			}, rem),
			st1,
		)
	}
}

// Enter the reachable if arms with their condition-edge refinements.
// local
func xaAirLContIfAfterTest(vres any, fr any, rem any, st any) any {
	if alEq(alHead(vres), alSym("term")) {
		return xaAirLCont(vres, rem, st)
	} else {
		thnB := nth(1, fr)
		elsB := nth(2, fr)
		thn := nth(3, fr)
		els := nth(4, fr)
		inTail := nth(6, fr)
		wantMv := nth(7, fr)
		rinfo := nth(1, vres)
		ht := nth(2, vres)
		hf := nth(3, vres)
		tenv := nth(4, vres)
		fenv := nth(5, vres)
		if (alTruthy(ht) && alTruthy(hf)) {
			st1 := xaAirLOpenBlkMut(thnB, nil, nil, st)
			ar0 := xaAirLApplyRefine(thnB, rinfo, tenv, st1)
			ar := xaVlinSvApplyIfGuard(xaAirLNthOrNil(fr, 8), alHead(ar0), alTail(ar0))
			return xaAirLEval(
				thn,
				alHead(ar),
				inTail,
				wantMv,
				alCons([]any{alSym("if-after-then"), elsB, els, fenv, rinfo, inTail, wantMv}, rem),
				alTail(ar),
			)
		} else if alTruthy(ht) {
			st1 := xaAirLOpenBlkMut(thnB, nil, nil, st)
			ar0 := xaAirLApplyRefine(thnB, rinfo, tenv, st1)
			ar := xaVlinSvApplyIfGuard(xaAirLNthOrNil(fr, 8), alHead(ar0), alTail(ar0))
			return xaAirLEval(thn, alHead(ar), inTail, wantMv, rem, alTail(ar))
		} else if alTruthy(hf) {
			st1 := xaAirLOpenBlkMut(elsB, nil, nil, st)
			ar := xaAirLApplyRefine(elsB, rinfo, fenv, st1)
			return xaAirLEval(els, alHead(ar), inTail, wantMv, rem, alTail(ar))
		} else {
			return xaAirLCont([]any{alSym("term")}, rem, st)
		}
	}
}

// Save the then result if it needs a join, and lower the else arm.
// local
func xaAirLContIfAfterThen(vres any, fr any, rem any, st any) any {
	elsB := nth(1, fr)
	els := nth(2, fr)
	env := nth(3, fr)
	rinfo := nth(4, fr)
	inTail := nth(5, fr)
	wantMv := nth(6, fr)
	if (alTruthy(inTail) || alEq(alHead(vres), alSym("term"))) {
		st1 := xaAirLOpenBlkMut(elsB, nil, nil, st)
		ar := xaAirLApplyRefine(elsB, rinfo, env, st1)
		return xaAirLEval(
			els,
			alHead(ar),
			inTail,
			wantMv,
			alCons([]any{alSym("if-after-else"), nil, nil, wantMv}, rem),
			alTail(ar),
		)
	} else {
		brj := xaAirLFreshBlk("ifj_", st)
		jblk := alHead(brj)
		pr := xaAirLResToVars(vres, wantMv, alTail(brj))
		tvs := alHead(pr)
		st1 := xaAirLCloseBlk(xaAirLJumpResult(jblk, tvs, vres, wantMv, alTail(pr)), alTail(pr))
		st2 := xaAirLOpenBlkMut(elsB, nil, nil, st1)
		ar := xaAirLApplyRefine(elsB, rinfo, env, st2)
		return xaAirLEval(
			els,
			alHead(ar),
			nil,
			wantMv,
			alCons([]any{alSym("if-after-else"), jblk, true, wantMv}, rem),
			alTail(ar),
		)
	}
}

// Return the standalone else result or open the join for the reachable if results.
// local
func xaAirLContIfAfterElse(vres any, fr any, rem any, st any) any {
	jblk := nth(1, fr)
	thnJoined := nth(2, fr)
	wantMv := nth(3, fr)
	if (thnJoined == nil) {
		return xaAirLCont(vres, rem, st)
	} else if alEq(alHead(vres), alSym("term")) {
		return xaAirLOpenJoinReturn(jblk, wantMv, nil, rem, st)
	} else {
		pr := xaAirLResToVars(vres, wantMv, st)
		evs := alHead(pr)
		st1 := xaAirLCloseBlk(xaAirLJumpResult(jblk, evs, vres, wantMv, alTail(pr)), alTail(pr))
		return xaAirLOpenJoinReturn(jblk, wantMv, nil, rem, st1)
	}
}

// Lower a reachable cond body or proceed to the next clause using the false-edge refinement.
// local
func xaAirLContCondAfterTest(vres any, fr any, rem any, st any) any {
	if alEq(alHead(vres), alSym("term")) {
		inTail := nth(6, fr)
		wantMv := nth(7, fr)
		jblk := nth(8, fr)
		jcnt := nth(9, fr)
		if ((inTail == nil) && (jcnt > 0)) {
			return xaAirLOpenJoinReturn(jblk, wantMv, nil, rem, st)
		} else {
			return xaAirLCont(vres, rem, st)
		}
	} else {
		thnB := nth(1, fr)
		elsB := nth(2, fr)
		body := nth(3, fr)
		remcls := nth(4, fr)
		inTail := nth(6, fr)
		wantMv := nth(7, fr)
		jblk := nth(8, fr)
		jcnt := nth(9, fr)
		rinfo := nth(1, vres)
		ht := nth(2, vres)
		hf := nth(3, vres)
		tenv := nth(4, vres)
		fenv := nth(5, vres)
		if (alTruthy(ht) && alTruthy(hf)) {
			st1 := xaAirLOpenBlkMut(thnB, nil, nil, st)
			ar := xaAirLApplyRefine(thnB, rinfo, tenv, st1)
			return xaAirLEvalSeq(
				body,
				alHead(ar),
				inTail,
				wantMv,
				alCons([]any{alSym("cond-after-body"), elsB, remcls, fenv, rinfo, inTail, wantMv, jblk, jcnt}, rem),
				alTail(ar),
			)
		} else if alTruthy(ht) {
			st1 := xaAirLOpenBlkMut(thnB, nil, nil, st)
			ar := xaAirLApplyRefine(thnB, rinfo, tenv, st1)
			return xaAirLEvalSeq(
				body,
				alHead(ar),
				inTail,
				wantMv,
				alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, rem),
				alTail(ar),
			)
		} else if alTruthy(hf) {
			st1 := xaAirLOpenBlkMut(elsB, nil, nil, st)
			ar := xaAirLApplyRefine(elsB, rinfo, fenv, st1)
			return xaAirLStepCondClause(remcls, alHead(ar), inTail, wantMv, jblk, jcnt, rem, alTail(ar))
		} else {
			return xaAirLCont([]any{alSym("term")}, rem, st)
		}
	}
}

// Send a non-tail clause result to the join, then lower the remaining cond clauses.
// local
func xaAirLContCondAfterBody(vres any, fr any, rem any, st any) any {
	elsB := nth(1, fr)
	remcls := nth(2, fr)
	env := nth(3, fr)
	rinfo := nth(4, fr)
	inTail := nth(5, fr)
	wantMv := nth(6, fr)
	jblk := nth(7, fr)
	jcnt := nth(8, fr)
	if (alTruthy(inTail) || alEq(alHead(vres), alSym("term"))) {
		st1 := xaAirLOpenBlkMut(elsB, nil, nil, st)
		ar := xaAirLApplyRefine(elsB, rinfo, env, st1)
		return xaAirLStepCondClause(remcls, alHead(ar), inTail, wantMv, jblk, jcnt, rem, alTail(ar))
	} else {
		pr := xaAirLResToVars(vres, wantMv, st)
		st1 := xaAirLCloseBlk(xaAirLJumpResult(jblk, alHead(pr), vres, wantMv, alTail(pr)), alTail(pr))
		st2 := xaAirLOpenBlkMut(elsB, nil, nil, st1)
		ar := xaAirLApplyRefine(elsB, rinfo, env, st2)
		return xaAirLStepCondClause(remcls, alHead(ar), nil, wantMv, jblk, alWrap((jcnt + 1)), rem, alTail(ar))
	}
}

// Return a successful single-test clause value or continue with the remaining clauses.
// local
func xaAirLContCond1test(vres any, fr any, rem any, st any) any {
	remcls := nth(1, fr)
	env := nth(2, fr)
	inTail := nth(3, fr)
	wantMv := nth(4, fr)
	jblk := nth(5, fr)
	jcnt := nth(6, fr)
	if alEq(alHead(vres), alSym("term")) {
		if ((inTail == nil) && (jcnt > 0)) {
			return xaAirLOpenJoinReturn(jblk, wantMv, nil, rem, st)
		} else {
			return xaAirLCont(vres, rem, st)
		}
	} else {
		tv := nth(1, vres)
		brh := xaAirLFreshBlk("ch1_", st)
		hblk := alHead(brh)
		brn := xaAirLFreshBlk("cn1_", alTail(brh))
		nblk := alHead(brn)
		rc := xaAirLEmit1("c", "b1", "h.null?", []any{[]any{alSym("var"), tv}}, alTail(brn))
		st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(rc), nblk, hblk, alTail(rc)), alTail(rc))
		st2 := xaAirLOpenBlkMut(hblk, nil, nil, st1)
		if alTruthy(inTail) {
			__th_1 := st2
			__th_2 := xaAirLFinishVal([]any{alSym("ok"), tv}, true, wantMv, __th_1)
			__th_3 := alTail(__th_2)
			__th_4 := xaAirLOpenBlkMut(nblk, nil, nil, __th_3)
			return xaAirLStepCondClause(remcls, env, true, wantMv, jblk, jcnt, rem, __th_4)
		} else {
			pr := xaAirLResToVars([]any{alSym("ok"), tv}, wantMv, st2)
			__th_1 := xaAirLCloseBlk(
				xaAirLJumpResult(jblk, alHead(pr), []any{alSym("ok"), tv}, wantMv, alTail(pr)),
				alTail(pr),
			)
			__th_2 := xaAirLOpenBlkMut(nblk, nil, nil, __th_1)
			return xaAirLStepCondClause(remcls, env, nil, wantMv, jblk, alWrap((jcnt + 1)), rem, __th_2)
		}
	}
}

// Finish the last cond or case arm, opening the result join only when earlier arms reach it.
// local
func xaAirLContArmEnd(tag any, vres any, fr any, rem any, st any) any {
	inTail := func() any { if alEq(tag, alSym("cond-arm-end")) { return nth(3, fr) }; return nth(1, fr) }()
	wantMv := func() any { if alEq(tag, alSym("cond-arm-end")) { return nth(4, fr) }; return nth(2, fr) }()
	jblk := func() any { if alEq(tag, alSym("cond-arm-end")) { return nth(5, fr) }; return nth(3, fr) }()
	jcnt := func() any { if alEq(tag, alSym("cond-arm-end")) { return nth(6, fr) }; return nth(4, fr) }()
	res := func() any { if alEq(tag, alSym("cond-arm-end")) { return nth(1, fr) }; return vres }()
	if alEq(alHead(res), alSym("term")) {
		if (jcnt == 0) {
			return xaAirLCont(res, rem, st)
		} else {
			return xaAirLOpenJoinReturn(jblk, wantMv, inTail, rem, st)
		}
	} else if (jcnt == 0) {
		return xaAirLReturn(res, inTail, wantMv, rem, st)
	} else {
		pr := xaAirLResToVars(res, wantMv, st)
		st1 := xaAirLCloseBlk(xaAirLJumpResult(jblk, alHead(pr), res, wantMv, alTail(pr)), alTail(pr))
		return xaAirLOpenJoinReturn(jblk, wantMv, inTail, rem, st1)
	}
}

// Choose a case dispatch plan after the scrutinee is available, falling back to the linear chain.
// local
func xaAirLContCaseSubj(vres any, fr any, rem any, st any) any {
	cls := nth(1, fr)
	env := nth(2, fr)
	inTail := nth(3, fr)
	wantMv := nth(4, fr)
	subj := nth(1, vres)
	if (cls == nil) {
		nr := xaAirLEmitNil(st)
		return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, rem, alTail(nr))
	} else {
		plan := xaAirLCasePlan(cls)
		if (!(plan == nil)) {
			return xaAirLEmitCasePlan(subj, plan, env, inTail, wantMv, rem, st)
		} else {
			brj := xaAirLFreshBlk("csj_", st)
			return xaAirLStepCaseClause(cls, subj, env, inTail, wantMv, alHead(brj), 0, rem, alTail(brj))
		}
	}
}

// Join a non-tail switch arm result and advance to the remaining arms.
// local
func xaAirLContSwitchAfterArm(vres any, fr any, rem any, st any) any {
	remArms := nth(1, fr)
	defB := nth(2, fr)
	defBody := nth(3, fr)
	env := nth(4, fr)
	inTail := nth(5, fr)
	wantMv := nth(6, fr)
	jblk := nth(7, fr)
	jcnt := nth(8, fr)
	if (alTruthy(inTail) || alEq(alHead(vres), alSym("term"))) {
		return xaAirLStepSwArm(remArms, defB, defBody, env, inTail, wantMv, jblk, jcnt, rem, st)
	} else {
		pr := xaAirLResToVars(vres, wantMv, st)
		st1 := xaAirLCloseBlk(xaAirLJumpResult(jblk, alHead(pr), vres, wantMv, alTail(pr)), alTail(pr))
		return xaAirLStepSwArm(remArms, defB, defBody, env, nil, wantMv, jblk, alWrap((jcnt + 1)), rem, st1)
	}
}

// Open the matching case body, supplying nil for a clause with no body.
// local
func xaAirLContCaseAfterKeys(fr any, rem any, st any) any {
	hitB := nth(1, fr)
	nxtB := nth(2, fr)
	body := nth(3, fr)
	remcls := nth(4, fr)
	subj := nth(5, fr)
	env := nth(6, fr)
	inTail := nth(7, fr)
	wantMv := nth(8, fr)
	jblk := nth(9, fr)
	jcnt := nth(10, fr)
	st1 := xaAirLOpenBlkMut(hitB, nil, nil, st)
	if (body == nil) {
		nr := xaAirLEmitNil(st1)
		return xaAirLReturn(
			[]any{alSym("ok"), alHead(nr)},
			inTail,
			wantMv,
			alCons([]any{alSym("case-after-body"), nxtB, remcls, subj, env, inTail, wantMv, jblk, jcnt}, rem),
			alTail(nr),
		)
	} else {
		return xaAirLEvalSeq(
			body,
			env,
			inTail,
			wantMv,
			alCons([]any{alSym("case-after-body"), nxtB, remcls, subj, env, inTail, wantMv, jblk, jcnt}, rem),
			st1,
		)
	}
}

// Join the completed case result if needed and lower the next clause.
// local
func xaAirLContCaseAfterBody(vres any, fr any, rem any, st any) any {
	nxtB := nth(1, fr)
	remcls := nth(2, fr)
	subj := nth(3, fr)
	env := nth(4, fr)
	inTail := nth(5, fr)
	wantMv := nth(6, fr)
	jblk := nth(7, fr)
	jcnt := nth(8, fr)
	if (alTruthy(inTail) || alEq(alHead(vres), alSym("term"))) {
		st1 := xaAirLOpenBlkMut(nxtB, nil, nil, st)
		return xaAirLStepCaseClause(remcls, subj, env, inTail, wantMv, jblk, jcnt, rem, st1)
	} else {
		pr := xaAirLResToVars(vres, wantMv, st)
		__th_1 := xaAirLCloseBlk(xaAirLJumpResult(jblk, alHead(pr), vres, wantMv, alTail(pr)), alTail(pr))
		__th_2 := xaAirLOpenBlkMut(nxtB, nil, nil, __th_1)
		return xaAirLStepCaseClause(remcls, subj, env, nil, wantMv, jblk, alWrap((jcnt + 1)), rem, __th_2)
	}
}

// Short-circuit on nil or continue lowering the remaining conjunction operands.
// local
func xaAirLContAndNext(vres any, fr any, rem any, st any) any {
	todo := nth(1, fr)
	env := nth(2, fr)
	inTail := nth(3, fr)
	wantMv := nth(4, fr)
	jblk := nth(5, fr)
	jcnt := nth(6, fr)
	if alEq(alHead(vres), alSym("term")) {
		if (alTruthy(inTail) || (jcnt == 0)) {
			return xaAirLCont(vres, rem, st)
		} else {
			return xaAirLOpenJoinReturn(jblk, wantMv, nil, rem, st)
		}
	} else {
		v := nth(1, vres)
		rc := xaAirLEmit1("c", "b1", "h.null?", []any{[]any{alSym("var"), v}}, st)
		brf := xaAirLFreshBlk("af_", alTail(rc))
		fblk := alHead(brf)
		brn := xaAirLFreshBlk("an_", alTail(brf))
		nblk := alHead(brn)
		st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(rc), fblk, nblk, alTail(brn)), alTail(brn))
		st2 := xaAirLOpenBlkMut(fblk, nil, nil, st1)
		if alTruthy(inTail) {
			fr1 := xaAirLFinishVal([]any{alSym("ok"), v}, true, wantMv, st2)
			st3 := xaAirLOpenBlkMut(nblk, nil, nil, alTail(fr1))
			if (alTail(todo) == nil) {
				return xaAirLEval(alHead(todo), env, true, wantMv, rem, st3)
			} else {
				return xaAirLEval(
					alHead(todo),
					env,
					nil,
					1,
					alCons([]any{alSym("and-next"), alTail(todo), env, true, wantMv, jblk, jcnt}, rem),
					st3,
				)
			}
		} else {
			pr := xaAirLResToVars([]any{alSym("ok"), v}, wantMv, st2)
			st3 := xaAirLCloseBlk(
				xaAirLJumpResult(jblk, alHead(pr), []any{alSym("ok"), v}, wantMv, alTail(pr)),
				alTail(pr),
			)
			st4 := xaAirLOpenBlkMut(nblk, nil, nil, st3)
			if (alTail(todo) == nil) {
				return xaAirLEval(
					alHead(todo),
					env,
					nil,
					wantMv,
					alCons([]any{alSym("cond-def-end"), nil, wantMv, jblk, alWrap((jcnt + 1))}, rem),
					st4,
				)
			} else {
				return xaAirLEval(
					alHead(todo),
					env,
					nil,
					1,
					alCons([]any{alSym("and-next"), alTail(todo), env, nil, wantMv, jblk, alWrap((jcnt + 1))}, rem),
					st4,
				)
			}
		}
	}
}

// Short-circuit on a non-nil value or continue lowering the remaining disjunction operands.
// local
func xaAirLContOrNext(vres any, fr any, rem any, st any) any {
	todo := nth(1, fr)
	env := nth(2, fr)
	inTail := nth(3, fr)
	wantMv := nth(4, fr)
	jblk := nth(5, fr)
	jcnt := nth(6, fr)
	if alEq(alHead(vres), alSym("term")) {
		if (alTruthy(inTail) || (jcnt == 0)) {
			return xaAirLCont(vres, rem, st)
		} else {
			return xaAirLOpenJoinReturn(jblk, wantMv, nil, rem, st)
		}
	} else {
		v := nth(1, vres)
		rc := xaAirLEmit1("c", "b1", "h.null?", []any{[]any{alSym("var"), v}}, st)
		brh := xaAirLFreshBlk("oh_", alTail(rc))
		hblk := alHead(brh)
		brn := xaAirLFreshBlk("on_", alTail(brh))
		nblk := alHead(brn)
		st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(rc), nblk, hblk, alTail(brn)), alTail(brn))
		st2 := xaAirLOpenBlkMut(hblk, nil, nil, st1)
		if alTruthy(inTail) {
			fr1 := xaAirLFinishVal([]any{alSym("ok"), v}, true, wantMv, st2)
			st3 := xaAirLOpenBlkMut(nblk, nil, nil, alTail(fr1))
			if (alTail(todo) == nil) {
				return xaAirLEval(alHead(todo), env, true, wantMv, rem, st3)
			} else {
				return xaAirLEval(
					alHead(todo),
					env,
					nil,
					1,
					alCons([]any{alSym("or-next"), alTail(todo), env, true, wantMv, jblk, jcnt}, rem),
					st3,
				)
			}
		} else {
			pr := xaAirLResToVars([]any{alSym("ok"), v}, wantMv, st2)
			st3 := xaAirLCloseBlk(
				xaAirLJumpResult(jblk, alHead(pr), []any{alSym("ok"), v}, wantMv, alTail(pr)),
				alTail(pr),
			)
			st4 := xaAirLOpenBlkMut(nblk, nil, nil, st3)
			if (alTail(todo) == nil) {
				return xaAirLEval(
					alHead(todo),
					env,
					nil,
					wantMv,
					alCons([]any{alSym("cond-def-end"), nil, wantMv, jblk, alWrap((jcnt + 1))}, rem),
					st4,
				)
			} else {
				return xaAirLEval(
					alHead(todo),
					env,
					nil,
					1,
					alCons([]any{alSym("or-next"), alTail(todo), env, nil, wantMv, jblk, alWrap((jcnt + 1))}, rem),
					st4,
				)
			}
		}
	}
}

// Restore the enclosing arena depth and preserve results across the arena exit.
// local
func xaAirLContArenaEnd(vres any, fr any, rem any, st any) any {
	oldAd := nth(1, fr)
	inTail := nth(2, fr)
	wantMv := nth(3, fr)
	st1 := xaAirLStSetAdepth(st, oldAd)
	if alEq(alHead(vres), alSym("term")) {
		return xaAirLCont(vres, rem, st1)
	} else {
		vs := func() any { if alEq(alHead(vres), alSym("ok")) { return []any{nth(1, vres)} }; return nth(1, vres) }()
		nvs := xaListLen(vs)
		if (nvs == 0) {
			nr := xaAirLEmitNil(st1)
			er := xaAirLEmit1("ev", "val", "h.arena.exit", []any{[]any{alSym("var"), alHead(nr)}}, alTail(nr))
			return xaAirLReturn([]any{alSym("mv"), nil}, inTail, wantMv, rem, alTail(er))
		} else {
			attrs := func() any { if (nvs > 1) { return []any{[]any{"catch-result-count", xaAirLResultCount(vres)}} }; return nil }()
			er := xaAirLEmitMv("ev", nvs, "h.arena.exit", xaAirLMapVars(vs, nil), attrs, st1)
			return xaAirLReturn(
				func() any { if (nvs == 1) { return []any{alSym("ok"), alHead(alHead(er))} }; return []any{alSym("mv"), alHead(er), nil, "call"} }(),
				inTail,
				wantMv,
				rem,
				alTail(er),
			)
		}
	}
}

// Restore the enclosing handler stack and join normal completion with the catch handler results.
// local
func xaAirLContCatchEnd(vres any, fr any, rem any, st any) any {
	hblk := nth(1, fr)
	jblk := nth(2, fr)
	bmv := nth(3, fr)
	oldCs := nth(4, fr)
	inTail := nth(5, fr)
	wantMv := nth(6, fr)
	catchMkeys := nth(7, fr)
	preMvals := nth(8, fr)
	st1 := xaAirLStSetCstack(st, oldCs)
	st2 := func() any {
		if alEq(alHead(vres), alSym("term")) {
			return st1
		} else {
			pr := xaAirLResToVars(vres, bmv, st1)
			handler := func() any { if (bmv > 1) { return hblk }; return nil }()
			stEx := xaAirLEmitCatchExit(handler, vres, alTail(pr))
			vargs := xaAirLMapVars(alHead(pr), nil)
			margs := func() any { if (catchMkeys == nil) { return nil }; return xaAirLMutBlkArgsKeys(catchMkeys, xaAirLStMutvals(stEx), nil) }()
			jargs := func() any { if (margs == nil) { return vargs }; return xaAppendFast(vargs, margs) }()
			return xaAirLCloseBlk(xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jblk, jargs}}, nil, nil), stEx)
		}
	}()
	hvr := xaAirLFreshValsLoop("ch_", bmv, st2, nil)
	hpnames := alHead(hvr)
	hparams := xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(hpnames, nil), nil)
	st3 := xaAirLOpenBlk(hblk, hparams, []any{"handler"}, alTail(hvr))
	hvargs := xaAirLMapVars(hpnames, nil)
	hmargs := func() any { if (catchMkeys == nil) { return nil }; return xaAirLMutBlkArgsKeys(catchMkeys, preMvals, nil) }()
	hjargs := func() any { if (hmargs == nil) { return hvargs }; return xaAppendFast(hvargs, hmargs) }()
	st4 := xaAirLCloseBlk(xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jblk, hjargs}}, nil, nil), st3)
	st4m := xaAirLStSetMut(st4, catchMkeys, xaAirLStMutvals(st4), xaAirLStMutid(st4))
	vr := xaAirLFreshValsLoop("cr_", bmv, st4m, nil)
	pnames := alHead(vr)
	jparams := xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(pnames, nil), nil)
	st5 := xaAirLOpenBlkMut(jblk, jparams, nil, alTail(vr))
	return xaAirLReturn(
		func() any { if (bmv == 1) { return []any{alSym("ok"), alHead(pnames)} }; return []any{alSym("mv"), pnames, []any{[]any{"catch-result-handler", hblk}}, []any{"handler", hblk}} }(),
		inTail,
		wantMv,
		rem,
		st5,
	)
}

// Unwind to a lexical catch join or emit a dynamic return to a caller's handler.
// local
func xaAirLContRetValDone(vres any, rem any, st any) any {
	cs := xaAirLStCstack(st)
	if (cs == nil) {
		vs := func() any { if alEq(alHead(vres), alSym("ok")) { return []any{nth(1, vres)} }; return nth(1, vres) }()
		if (xaListLen(vs) > 8) {
			return xaAirLCont([]any{alSym("err"), "air-lower: h.catch-ret exceeds max 8 return values"}, rem, st)
		} else {
			st1 := xaAirLCloseBlk(
				xaAirMkTerm(
					"h.catch-ret",
					xaAirLMapVars(vs, nil),
					nil,
					func() any { if (nth(3, vres) == nil) { return nil }; return []any{[]any{"catch-result-count", nth(3, vres)}} }(),
				),
				st,
			)
			return xaAirLCont([]any{alSym("term")}, rem, st1)
		}
	} else {
		cf := alHead(cs)
		jblk := nth(0, cf)
		catchAd := nth(1, cf)
		catchMv := nth(2, cf)
		catchMkeys := nth(3, cf)
		curAd := xaAirLStAdepth(st)
		unwindCnt := alWrap((curAd - catchAd))
		pr := xaAirLResToVars(vres, catchMv, st)
		ur := xaAirLUnwindArenasLoop(unwindCnt, alHead(pr), alTail(pr))
		st1 := xaAirLEmitCatchExit(nth(4, cf), vres, alTail(ur))
		vargs := xaAirLMapVars(alHead(ur), nil)
		margs := func() any { if (catchMkeys == nil) { return nil }; return xaAirLMutBlkArgsKeys(catchMkeys, xaAirLStMutvals(st1), nil) }()
		jargs := func() any { if (margs == nil) { return vargs }; return xaAppendFast(vargs, margs) }()
		st2 := xaAirLCloseBlk(xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jblk, jargs}}, nil, nil), st1)
		return xaAirLCont([]any{alSym("term")}, rem, st2)
	}
}

// Resume the top continuation frame without growing the host stack.
func xaAirLCont(vres any, kstk any, st any) any {
	if (kstk == nil) {
		return alCons(vres, st)
	} else if alEq(alHead(vres), alSym("err")) {
		return alCons(vres, st)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		tag := alHead(fr)
		if alEq(tag, alSym("dbg-src")) {
			return xaAirLCont(vres, rem, xaDwsLRestore(st, nth(1, fr)))
		} else if (alEq(alHead(vres), alSym("term")) && alTruthy(xaAirLContTermPassP(tag))) {
			return xaAirLCont(vres, rem, st)
		} else if alEq(tag, alSym("restore-mkeys")) {
			st1 := xaAirLStSetMut(st, nth(1, fr), xaAirLStMutvals(st), xaAirLStMutid(st))
			return xaAirLCont(vres, rem, st1)
		} else if alEq(tag, alSym("uniq-mark")) {
			return xaAirLCont(
				vres,
				rem,
				func() any { if (alEq(alHead(vres), alSym("ok")) && stringp(nth(1, vres))) { return xaAirLUniqPend(st, nth(1, vres), nth(1, fr)) }; return st }(),
			)
		} else if alEq(tag, alSym("seq")) {
			return xaAirLEvalSeq(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), rem, st)
		} else if alEq(tag, alSym("args-next")) {
			return xaAirLContArgsNext(vres, fr, rem, st)
		} else if alEq(tag, alSym("thread-step")) {
			return xaAirLContThreadStep(vres, fr, rem, st)
		} else if alEq(tag, alSym("let-rhs")) {
			return xaAirLContLetRhs(vres, fr, rem, st)
		} else if alEq(tag, alSym("letstar-rhs")) {
			return xaAirLContLetstarRhs(vres, fr, rem, st)
		} else if alEq(tag, alSym("mvlet-prod")) {
			return xaAirLContMvletProd(vres, fr, rem, st)
		} else if alEq(tag, alSym("setq-val")) {
			return xaAirLContSetqVal(vres, fr, rem, st)
		} else if alEq(tag, alSym("while-after-cond")) {
			return xaAirLContWhileAfterCond(vres, fr, rem, st)
		} else if alEq(tag, alSym("while-after-body")) {
			return xaAirLContWhileAfterBody(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-swap")) {
			if alEq(alHead(vres), alSym("term")) {
				return xaAirLCont(vres, rem, st)
			} else {
				return xaAirLCont(
					[]any{alSym("cond-done"), nth(1, vres), nth(3, vres), nth(2, vres), nth(5, vres), nth(4, vres)},
					rem,
					st,
				)
			}
		} else if alEq(tag, alSym("cond-val")) {
			return xaAirLContCondVal(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-null")) {
			return xaAirLContCondNull(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-plain-vec-p")) {
			return xaAirLContCondPlainVecP(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-raw-struct-p")) {
			return xaAirLContCondRawStructP(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-cmp-l")) {
			return xaAirLContCondCmpL(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-cmp-r")) {
			return xaAirLContCondCmpR(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-is")) {
			return xaAirLContCondIs(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-and-next")) {
			return xaAirLContCondAndNext(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-or-next")) {
			return xaAirLContCondOrNext(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-join-hf")) {
			return xaAirLContCondJoinHf(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-join-ht")) {
			return xaAirLContCondJoinHt(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-seq")) {
			return xaAirLEvalCondBody(
				nth(1, fr),
				nth(2, fr),
				nth(3, fr),
				nth(4, fr),
				nth(5, fr),
				nth(6, fr),
				nth(7, fr),
				rem,
				st,
			)
		} else if alEq(tag, alSym("cond-env-exit")) {
			return xaAirLCont(
				[]any{alSym("cond-done"), nil, nth(2, vres), nth(3, vres), nth(1, fr), nth(1, fr)},
				rem,
				st,
			)
		} else if alEq(tag, alSym("cond-let-rhs")) {
			return xaAirLContCondLetRhs(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-letstar-rhs")) {
			return xaAirLContCondLetstarRhs(vres, fr, rem, st)
		} else if alEq(tag, alSym("if-after-test")) {
			return xaAirLContIfAfterTest(vres, fr, rem, st)
		} else if alEq(tag, alSym("if-after-then")) {
			return xaAirLContIfAfterThen(vres, fr, rem, st)
		} else if alEq(tag, alSym("if-after-else")) {
			return xaAirLContIfAfterElse(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-after-test")) {
			return xaAirLContCondAfterTest(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-after-body")) {
			return xaAirLContCondAfterBody(vres, fr, rem, st)
		} else if alEq(tag, alSym("cond-1test")) {
			return xaAirLContCond1test(vres, fr, rem, st)
		} else if (alEq(tag, alSym("cond-arm-end")) ||
			alEq(tag, alSym("cond-def-end")) ||
			alEq(tag, alSym("case-arm-end"))) {
			return xaAirLContArmEnd(tag, vres, fr, rem, st)
		} else if alEq(tag, alSym("case-subj")) {
			return xaAirLContCaseSubj(vres, fr, rem, st)
		} else if alEq(tag, alSym("switch-after-arm")) {
			return xaAirLContSwitchAfterArm(vres, fr, rem, st)
		} else if alEq(tag, alSym("case-after-keys")) {
			return xaAirLContCaseAfterKeys(fr, rem, st)
		} else if alEq(tag, alSym("case-after-body")) {
			return xaAirLContCaseAfterBody(vres, fr, rem, st)
		} else if alEq(tag, alSym("and-next")) {
			return xaAirLContAndNext(vres, fr, rem, st)
		} else if alEq(tag, alSym("or-next")) {
			return xaAirLContOrNext(vres, fr, rem, st)
		} else if alEq(tag, alSym("arena-end")) {
			return xaAirLContArenaEnd(vres, fr, rem, st)
		} else if alEq(tag, alSym("catch-end")) {
			return xaAirLContCatchEnd(vres, fr, rem, st)
		} else if alEq(tag, alSym("ret-val-done")) {
			return xaAirLContRetValDone(vres, rem, st)
		} else if alEq(tag, alSym("sp-call")) {
			return xaAirOptKbSpCallDone(vres, fr, rem, st)
		} else if alEq(tag, alSym("plain-vec-p")) {
			return xaAirLEmitPlainVecP(nth(1, vres), nth(1, fr), nth(2, fr), rem, st)
		} else if alEq(tag, alSym("raw-struct-p")) {
			return xaAirLEmitRawStructP(
				nth(1, vres),
				nth(1, fr),
				nth(2, fr),
				nth(3, fr),
				nth(4, fr),
				nth(5, fr),
				rem,
				st,
			)
		} else {
			return xaAirLCont([]any{alSym("err"), "air-lower: unknown continuation frame"}, rem, st)
		}
	}
}

// Upgrade `(name type)` destination specs into `(name type nil)` block-parameter triples with empty fact lists.
func xaAirLParamsAddNilFacts(dsts any, acc any) any {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		d := alHead(dsts)
		return xaAirLParamsAddNilFacts(alTail(dsts), alCons([]any{nth(0, d), nth(1, d), nil}, acc))
	}
}

// Register a basic block's SSA parameters into the function value table (`valtbl`) and definition-order
// list (`valord`).
func xaAirLRegParamsVt(params any, blkId any, valtbl any, valordRev any, vid any) any {
	if (params == nil) {
		return []any{valtbl, valordRev, vid}
	} else {
		p := alHead(params)
		pname := nth(0, p)
		pty := nth(1, p)
		pfacts := nth(2, p)
		return xaAirLRegParamsVt(
			alTail(params),
			blkId,
			alPut(valtbl, pname, []any{vid, pty, pfacts, blkId, -1, "param"}),
			alCons(pname, valordRev),
			alWrap((vid + 1)),
		)
	}
}

// Register an instruction's SSA destinations into the function value table and definition-order list.
func xaAirLRegDstsVt(dsts any, op any, facts any, blkId any, idx any, valtbl any, valordRev any, vid any) any {
	if (dsts == nil) {
		return []any{valtbl, valordRev, vid}
	} else {
		d := alHead(dsts)
		dname := nth(0, d)
		dty := nth(1, d)
		return xaAirLRegDstsVt(
			alTail(dsts),
			op,
			facts,
			blkId,
			idx,
			alPut(valtbl, dname, []any{vid, dty, facts, blkId, idx, op}),
			alCons(dname, valordRev),
			alWrap((vid + 1)),
		)
	}
}

// Iterate over a block's instruction vector to populate `valtbl` and `valord`, inlining the common 0-dst and
// 1-dst cases directly without tuple allocation and walking the air-inst spine once for dsts, op and facts.
func xaAirLRegInstsVt(insts any, i any, n any, blkId any, valtbl any, valordRev any, vid any) any {
	if (i >= n) {
		return []any{valtbl, valordRev, vid}
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		if (dsts == nil) {
			return xaAirLRegInstsVt(insts, alWrap((i + 1)), n, blkId, valtbl, valordRev, vid)
		} else {
			op := xaAirInstOp(ins)
			facts := xaAirInstFacts(ins)
			if (alTail(dsts) == nil) {
				d := alHead(dsts)
				dname := alHead(d)
				return xaAirLRegInstsVt(
					insts,
					alWrap((i + 1)),
					n,
					blkId,
					alPut(valtbl, dname, []any{vid, alHead(alTail(d)), facts, blkId, i, op}),
					alCons(dname, valordRev),
					alWrap((vid + 1)),
				)
			} else {
				st := xaAirLRegDstsVt(dsts, op, facts, blkId, i, valtbl, valordRev, vid)
				return xaAirLRegInstsVt(insts, alWrap((i + 1)), n, blkId, nth(0, st), nth(1, st), nth(2, st))
			}
		}
	}
}

// Drain multi-destination instruction `dsts` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
// local
// !unique: valtbl: !map, blkidx: !map
func xaAirLBuildBlksMd(rawBlks any, blkId int64, lhTgt any, blkAcc any, curB int64, insts any, i int64, ni int64, dsts any, iop any, ifacts any, valtbl map[any]any, valordRev any, vid int64, blkidx map[any]any) any {
	if pairp(dsts) {
		d := alHead(dsts)
		return xaAirLBuildBlksMd(
			rawBlks,
			blkId,
			lhTgt,
			blkAcc,
			curB,
			insts,
			i,
			ni,
			alTail(dsts),
			iop,
			ifacts,
			alPut(valtbl, alHead(d), []any{vid, alHead(alTail(d)), ifacts, curB, alWrap((i - 1)), iop}),
			alCons(alHead(d), valordRev),
			alWrap((vid + 1)),
			blkidx,
		)
	} else {
		return xaAirLBuildBlksU(
			rawBlks,
			blkId,
			lhTgt,
			blkAcc,
			curB,
			insts,
			i,
			ni,
			valtbl,
			valordRev,
			vid,
			blkidx,
		)
	}
}

// Drain block parameters `bparams` into `!map` `valtbl` and `valord-rev`, then resume `xa-air-l-build-blks-u`.
// local
// !unique: valtbl: !map, blkidx: !map
func xaAirLBuildBlksBp(rawBlks any, blkId int64, lhTgt any, blkAcc any, bparams any, curB int64, insts any, ni int64, valtbl map[any]any, valordRev any, vid int64, blkidx map[any]any) any {
	if pairp(bparams) {
		p := alHead(bparams)
		return xaAirLBuildBlksBp(
			rawBlks,
			blkId,
			lhTgt,
			blkAcc,
			alTail(bparams),
			curB,
			insts,
			ni,
			alPut(valtbl, alHead(p), []any{vid, alHead(alTail(p)), nth(2, p), curB, -1, "param"}),
			alCons(alHead(p), valordRev),
			alWrap((vid + 1)),
			blkidx,
		)
	} else {
		return xaAirLBuildBlksU(
			rawBlks,
			blkId,
			lhTgt,
			blkAcc,
			curB,
			insts,
			0,
			ni,
			valtbl,
			valordRev,
			vid,
			blkidx,
		)
	}
}

// Unified in-place `!map` builder for `xa-air-l-build-blks-loop`: 12-arg hot per-instruction loop (`(fx< i ni)` first)
// with `bparams` and rare multi-dst split to sibling tail-recursive helpers to cut stack spills and branches.
// local
// !unique: valtbl: !map, blkidx: !map
func xaAirLBuildBlksU(rawBlks any, blkId int64, lhTgt any, blkAcc any, curB int64, insts any, i int64, ni int64, valtbl map[any]any, valordRev any, vid int64, blkidx map[any]any) any {
	if (i < ni) {
		ins := alVecRef(insts, i)
		isv := vecp(ins)
		ds := func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }()
		if (ds == nil) {
			return xaAirLBuildBlksU(
				rawBlks,
				blkId,
				lhTgt,
				blkAcc,
				curB,
				insts,
				alWrap((i + 1)),
				ni,
				valtbl,
				valordRev,
				vid,
				blkidx,
			)
		} else {
			op := func() any { if alTruthy(isv) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
			facts := func() any { if alTruthy(isv) { return alVecRef(ins, 4) }; return xaAirInstFacts(ins) }()
			d0 := alHead(ds)
			if (alTail(ds) == nil) {
				return xaAirLBuildBlksU(
					rawBlks,
					blkId,
					lhTgt,
					blkAcc,
					curB,
					insts,
					alWrap((i + 1)),
					ni,
					alPut(valtbl, alHead(d0), []any{vid, alHead(alTail(d0)), facts, curB, i, op}),
					alCons(alHead(d0), valordRev),
					alWrap((vid + 1)),
					blkidx,
				)
			} else {
				return xaAirLBuildBlksMd(
					rawBlks,
					blkId,
					lhTgt,
					blkAcc,
					curB,
					insts,
					alWrap((i + 1)),
					ni,
					ds,
					op,
					facts,
					valtbl,
					valordRev,
					vid,
					blkidx,
				)
			}
		}
	} else if (rawBlks == nil) {
		return []any{reverse(blkAcc), valtbl, reverse(valordRev), blkidx}
	} else {
		rb := alHead(rawBlks)
		r1 := func() any { if pairp(rb) { return alTail(rb) }; return nil }()
		r2 := func() any { if pairp(r1) { return alTail(r1) }; return nil }()
		r3 := func() any { if pairp(r2) { return alTail(r2) }; return nil }()
		r4 := func() any { if pairp(r3) { return alTail(r3) }; return nil }()
		bname := func() any { if pairp(rb) { return alHead(rb) }; return nil }()
		bps := func() any { if pairp(r1) { return alHead(r1) }; return nil }()
		instsVec := xaAirListToVec(func() any { if pairp(r2) { return alHead(r2) }; return nil }())
		term := func() any { if pairp(r3) { return alHead(r3) }; return nil }()
		battrs0 := alHead(r4)
		battrs := func() any { if ((!(lhTgt == nil)) && alEqual(bname, lhTgt)) { return alCons("loop-header", battrs0) }; return battrs0 }()
		blk := xaAirMkBlk(blkId, bname, bps, instsVec, term, battrs)
		nv := alLen(instsVec)
		var bidx1 map[any]any = alPut(blkidx, bname, blkId) // !unique
		if pairp(bps) {
			return xaAirLBuildBlksBp(
				alTail(rawBlks),
				alWrap((blkId + 1)),
				lhTgt,
				alCons(blk, blkAcc),
				bps,
				blkId,
				instsVec,
				nv,
				valtbl,
				valordRev,
				vid,
				bidx1,
			)
		} else {
			return xaAirLBuildBlksU(
				alTail(rawBlks),
				alWrap((blkId + 1)),
				lhTgt,
				alCons(blk, blkAcc),
				blkId,
				instsVec,
				0,
				nv,
				valtbl,
				valordRev,
				vid,
				bidx1,
			)
		}
	}
}

// Finalize raw lowered blocks into indexed AIR block records, attaching `loop-header` where needed and
// building `valtbl`, `valord`, and `blkidx`.
func xaAirLBuildBlksLoop(rawBlks any, blkId any, loophdr any, selfTgt any, blkAcc any, valtbl any, valordRev any, vid any, blkidx any) any {
	return xaAirLBuildBlksU(
		rawBlks,
		blkId,
		func() any { if alTruthy(loophdr) { return selfTgt }; return nil }(),
		blkAcc,
		blkId,
		nil,
		0,
		0,
		func() any { if (alLen(valtbl) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(valtbl), valtbl, map[any]any{}) }(),
		valordRev,
		vid,
		func() any { if (alLen(blkidx) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(blkidx), blkidx, map[any]any{}) }(),
	)
}

// Populate an identity lexical environment and reserved-name set from a function's SSA parameter specs.
func xaAirLSeedParamEnv(params any, env any, used any) any {
	if (params == nil) {
		return alCons(env, used)
	} else {
		nm := nth(0, alHead(params))
		return xaAirLSeedParamEnv(alTail(params), alPut(env, nm, nm), alPut(used, nm, true))
	}
}

// Check whether a guard-kind list contains at least one non-nil runtime check.
func xaAirLHasNonnilP(xs any) any {
	if (xs == nil) {
		return nil
	} else if (!(alHead(xs) == nil)) {
		return true
	} else {
		return xaAirLHasNonnilP(alTail(xs))
	}
}

// Emit `h.check` instructions in the entry block for each typed parameter guard, passing checked SSA
// values into `body_0`. A descriptor with no single AIR kind (the `int` union) lowers to the same
// short-circuiting member chain a return guard uses, trapping `type` when no member accepts the value.
func xaAirLEmitParamGuardsLoop(params any, pguards any, st any, argAcc any) any {
	if (params == nil) {
		return alCons(reverse(argAcc), st)
	} else {
		pnm := nth(0, alHead(params))
		gk := xaAirLGkExpand(alHead(pguards))
		if (gk == nil) {
			return xaAirLEmitParamGuardsLoop(alTail(params), alTail(pguards), st, alCons(pnm, argAcc))
		} else if stringp(gk) {
			r := xaAirLEmit1(
				alCat(pnm, "_g"),
				"val",
				"h.check",
				[]any{[]any{alSym("imm-kind"), gk}, []any{alSym("var"), pnm}},
				st,
			)
			return xaAirLEmitParamGuardsLoop(alTail(params), alTail(pguards), alTail(r), alCons(alHead(r), argAcc))
		} else {
			r := xaAirLEmitOneRetguardNonopt(pnm, gk, st)
			return xaAirLEmitParamGuardsLoop(alTail(params), alTail(pguards), alTail(r), alCons(alHead(r), argAcc))
		}
	}
}

// Map original parameter names to post-guard `body_0` SSA parameter names and construct `body_0`'s
// block-parameter specs.
func xaAirLBindBodyParamsLoop(params any, bnames any, env any, bparamsAcc any) any {
	if (params == nil) {
		return alCons(env, reverse(bparamsAcc))
	} else {
		pnm := nth(0, alHead(params))
		bnm := alHead(bnames)
		return xaAirLBindBodyParamsLoop(
			alTail(params),
			alTail(bnames),
			xaSbPut(pnm, bnm, env),
			alCons([]any{bnm, "val", nil}, bparamsAcc),
		)
	}
}

// True when some parameter carries an imported `f64` fact (a closed-world elided guard); such a function keeps a
// separate `body_0` self-tail-call header so the loop-carried f64 stays an unboxable block parameter.
func xaAirLParamsHaveFactsP(params any) any {
	if (params == nil) {
		return nil
	} else if alTruthy(xaAirVInListP([]any{"kind", "f64"}, nth(2, alHead(params)))) {
		return true
	} else {
		return xaAirLParamsHaveFactsP(alTail(params))
	}
}

// Copy each function parameter's imported facts (closed-world elided guards) onto the matching `body_0` parameter.
func xaAirLCopyParamFacts(bparams any, params any, acc any) any {
	if (bparams == nil) {
		return reverse(acc)
	} else {
		bp := alHead(bparams)
		pf := func() any { if pairp(params) { return nth(2, alHead(params)) }; return nil }()
		return xaAirLCopyParamFacts(
			alTail(bparams),
			func() any { if pairp(params) { return alTail(params) }; return nil }(),
			alCons(func() any { if (pf == nil) { return bp }; return []any{nth(0, bp), nth(1, bp), pf} }(), acc),
		)
	}
}

// Parameter specs with each raw-`f64` position (per `ptys`) retyped `f64` (facts dropped: the value is raw).
func xaAirLRccParamSpecs(params any, ptys any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		p := alHead(params)
		return xaAirLRccParamSpecs(
			alTail(params),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			alCons(func() any { if (pairp(ptys) && alEqual(alHead(ptys), "f64")) { return []any{nth(0, p), "f64", nil} }; return p }(), acc),
		)
	}
}

// `body_0` parameter specs under the original `bp_*` names (the bound names differ for raw positions).
func xaAirLRccBpSpecs(bpnames any, bspecs any, acc any) any {
	if (bpnames == nil) {
		return reverse(acc)
	} else {
		return xaAirLRccBpSpecs(
			alTail(bpnames),
			func() any { if pairp(bspecs) { return alTail(bspecs) }; return nil }(),
			alCons([]any{
				alHead(bpnames),
				"val",
				func() any { if pairp(bspecs) { return nth(2, alHead(bspecs)) }; return nil }(),
			}, acc),
		)
	}
}

// Names the body binds to `body_0` parameters: a fresh `pb_*` box name for each raw-`f64` position, else the
// parameter itself. Returns `(names . st)`.
func xaAirLRccBoxNames(bpnames any, ptys any, st any, acc any) any {
	if (bpnames == nil) {
		return alCons(reverse(acc), st)
	} else if (pairp(ptys) && alEqual(alHead(ptys), "f64")) {
		r := xaAirLFreshVal("pb_", st)
		return xaAirLRccBoxNames(alTail(bpnames), alTail(ptys), alTail(r), alCons(alHead(r), acc))
	} else {
		return xaAirLRccBoxNames(
			alTail(bpnames),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			st,
			alCons(alHead(bpnames), acc),
		)
	}
}

// Box each raw-`f64` `body_0` parameter into its bound name at the top of `body_0` (a known boxed f64).
func xaAirLRccEmitBoxes(bpnames any, bxnames any, ptys any, st any) any {
	if (bpnames == nil) {
		return st
	} else if (pairp(ptys) && alEqual(alHead(ptys), "f64")) {
		return xaAirLRccEmitBoxes(
			alTail(bpnames),
			alTail(bxnames),
			alTail(ptys),
			xaAirLEmitInst(
				xaAirMkInst(
					[]any{[]any{alHead(bxnames), "val"}},
					"h.f64.box",
					[]any{[]any{alSym("var"), alHead(bpnames)}},
					[]any{[]any{"kind", "f64"}},
					nil,
					nil,
				),
				st,
			),
		)
	} else {
		return xaAirLRccEmitBoxes(
			alTail(bpnames),
			alTail(bxnames),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			st,
		)
	}
}

// Convert call arguments to a callee's representations: `h.f64.unbox` each raw-`f64` position. Returns
// `(arg-operands . st)`.
func xaAirLRccConvArgs(vnames any, ptys any, st any, acc any) any {
	if (vnames == nil) {
		return alCons(reverse(acc), st)
	} else if (pairp(ptys) && alEqual(alHead(ptys), "f64")) {
		r := xaAirLEmit1("ua", "f64", "h.f64.unbox", []any{[]any{alSym("var"), alHead(vnames)}}, st)
		return xaAirLRccConvArgs(
			alTail(vnames),
			alTail(ptys),
			alTail(r),
			alCons([]any{alSym("var"), alHead(r)}, acc),
		)
	} else {
		return xaAirLRccConvArgs(
			alTail(vnames),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			st,
			alCons([]any{alSym("var"), alHead(vnames)}, acc),
		)
	}
}

// Return representation of the function being lowered ("f64" for a raw `f64` return, else "val").
func xaAirLRccCurRty(st any) any {
	rcc := xaAirLRccOf(xaAirLStFn(st), xaAirLStFnsigs(st))
	if (rcc == nil) {
		return "val"
	} else {
		return alTail(rcc)
	}
}

// Populate reserved SSA parameter-name set using in-place `!map` without allocating an unused identity env map.
// local
// !unique: used: !map, -> !map
func xaAirLSeedParamUsed(params any, used map[any]any) map[any]any {
	if (params == nil) {
		return used
	} else {
		return xaAirLSeedParamUsed(alTail(params), alPut(used, alHead(alHead(params)), true))
	}
}

// Lower one top-level function definition into a complete AIR-H function record, including parameter
// guards, body lowering, and block finalization.
func xaAirLLowerDef(defItem any, st any) any {
	fname := nth(0, defItem)
	params := nth(1, defItem)
	retcnt := nth(2, defItem)
	caps := nth(3, defItem)
	body := nth(4, defItem)
	isMain := nth(5, defItem)
	pguards := nth(6, defItem)
	rguards := nth(7, defItem)
	rawPnames := nth(9, defItem)
	dlen := xaListLen(defItem)
	plen := xaListLen(params)
	fbipPnames := func() any { if (dlen > 10) { return nth(10, defItem) }; return nil }()
	kst := func() any { if (dlen > 11) { return nth(11, defItem) }; return nil }()
	if (plen > 1030) {
		return alCons(xaAirErr(alCat("air-lower: Too many function parameters (max 1030) in ", fname)), st)
	} else if (retcnt > 8) {
		return alCons(xaAirErr("values: more than 8 return values not supported"), st)
	} else {
		rcc := xaAirLRccOf(fname, xaAirLStFnsigs(st))
		ptys := func() any { if (rcc == nil) { return nil }; return alHead(rcc) }()
		rawP := xaAirLRccAnyF64P(ptys)
		eparams := func() any { if alTruthy(rawP) { return xaAirLRccParamSpecs(params, ptys, nil) }; return params }()
		hasPguards := xaAirLHasNonnilP(pguards)
		useBody0 := alOr(
			hasPguards,
			func() any {
				return alOr(rawP, func() any { return xaAirLParamsHaveFactsP(params) })
			},
		)
		selfTgt := func() any { if alTruthy(useBody0) { return "body_0" }; return "entry" }()
		sqm := alGet(xaAirLStFnsigs(st), 0)
		sqh := func() any { if mapp(sqm) { return xaSbGetVal(fname, sqm) }; return nil }()
		sq := func() any {
			if alEq(sqh, true) {
				return nil
			} else if (!(sqh == nil)) {
				return sqh
			} else {
				return xaAirLScanSetqNames(body)
			}
		}()
		root := xaAirLDualRoot(fname, xaAirLStFnsigs(st))
		s1 := xaAirLS1Plan(root, body, params, rawPnames, ptys, sq, isMain)
		used0 := xaAirLSeedParamUsed(params, map[any]any{})
		st0 := xaAirLStResetFn(
			st,
			fname,
			plen,
			retcnt,
			used0,
			caps,
			rguards,
			selfTgt,
			func() any { if alTruthy(hasPguards) { return pguards }; return nil }(),
		)
		st0b := xaAirLStSetOpts(st0, xaAirLStPureclop(st0), isMain, sq, root)
		st0a := func() any { if (dlen > 13) { return xaAirLStSetDbg(st0b, nth(13, defItem)) }; return st0b }()
		stEnt := xaAirLOpenBlk("entry", eparams, nil, st0a)
		prep := func() any {
			if (!alTruthy(useBody0)) {
				eu := xaAirLSeedParamEnvMut(params, rawPnames, map[any]any{}, used0, stEnt)
				return alCons(nth(0, eu), nth(2, eu))
			} else {
				gr := xaAirLEmitParamGuardsLoop(params, pguards, stEnt, nil)
				gvars := alHead(gr)
				st1 := xaAirLCloseBlk(
					xaAirMkTerm(
						"jump",
						[]any{[]any{alSym("blk-ref"), "body_0", xaAirLMapVars(gvars, nil)}},
						nil,
						nil,
					),
					alTail(gr),
				)
				bvr := xaAirLFreshValsLoop("bp_", plen, st1, nil)
				bpnames := alHead(bvr)
				bxr := func() any { if alTruthy(rawP) { return xaAirLRccBoxNames(bpnames, ptys, alTail(bvr), nil) }; return alCons(bpnames, alTail(bvr)) }()
				st2 := alTail(bxr)
				bb := xaAirLBindBodyParamsMut(rawPnames, alHead(bxr), map[any]any{}, nil, st2)
				bspecs := xaAirLCopyParamFacts(nth(1, bb), params, nil)
				st3 := xaAirLOpenBlk(
					"body_0",
					func() any { if alTruthy(rawP) { return xaAirLRccParamSpecs(xaAirLRccBpSpecs(bpnames, bspecs, nil), ptys, nil) }; return bspecs }(),
					nil,
					nth(2, bb),
				)
				st4 := func() any { if alTruthy(rawP) { return xaAirLRccEmitBoxes(bpnames, alHead(bxr), ptys, st3) }; return st3 }()
				return alCons(nth(0, bb), st4)
			}
		}()
		stBody := func() any {
			if ((fbipPnames == nil) && (kst == nil)) {
				return alTail(prep)
			} else {
				env0 := alHead(prep)
				rm := func() any { if (nth(0, fbipPnames) == nil) { return nil }; return xaAirLFbipBindMap(nth(0, fbipPnames), env0, map[any]any{}) }()
				mm := func() any { if (nth(1, fbipPnames) == nil) { return nil }; return xaAirLFbipBindMap(nth(1, fbipPnames), env0, map[any]any{}) }()
				km := func() any { if (kst == nil) { return nil }; return xaAirLKnownStructMap(kst, env0, map[any]any{}) }()
				um := func() any { if (kst == nil) { return nil }; return xaAirLUniqParamMap(kst, env0, map[any]any{}) }()
				return xaAirLStSetFbip(alTail(prep), []any{rm, mm, km, um, nil, xaAirLNthOrNil(fbipPnames, 2)})
			}
		}()
		res := xaAirLEvalSeq(
			func() any { if (s1 == nil) { return body }; return alHead(s1) }(),
			alHead(prep),
			true,
			xaAirLRetcntCapacity(retcnt),
			nil,
			func() any { if (s1 == nil) { return stBody }; return xaAirLStSetSelf1(stBody, alTail(s1)) }(),
		)
		vres := alHead(res)
		st2 := alTail(res)
		if alEq(alHead(vres), alSym("err")) {
			return alCons(xaAirErr(nth(1, vres)), st2)
		} else {
			rawBlks := xaAirLS1MarkHdr(reverse(xaAirLStFblks(st2)), xaAirLStSelf1(st2))
			bi := xaAirLBuildBlksLoop(
				rawBlks,
				0,
				xaAirLStLoophdr(st2),
				selfTgt,
				nil,
				map[any]any{},
				nil,
				0,
				map[any]any{},
			)
			rets := func() any { if ((!(rcc == nil)) && alEqual(alTail(rcc), "f64")) { return []any{"f64"} }; return xaAirLNVals(xaAirLRetcntCapacity(retcnt), nil) }()
			finalCaps := func() any { if alTruthy(isMain) { return xaAirLStRcaps(st2) }; return caps }()
			fn := xaAirMkFn(
				fname,
				eparams,
				rets,
				0,
				finalCaps,
				xaAirListToVec(nth(0, bi)),
				nth(1, bi),
				nth(2, bi),
				nth(3, bi),
				xaDwsLAttachLocals(
					st2,
					xaAirW13bDefAttrs(fname, xaAirLStFnsigs(st), xaAirLDefFnAttrs(defItem, retcnt)),
				),
			)
			return alCons(xaAirOk(fn), st2)
		}
	}
}

// Function attributes of a lowered definition: `var-results` for a callee-forwarded return arity, and `loop-opt`
// (plus `no-loop-vec` for a `'no-vec` mark, `acr-preempt` under preemptive ACR) when `-O2` marked field 14.
func xaAirLDefFnAttrs(defItem any, retcnt any) any {
	tag := func() any { if (xaListLen(defItem) > 14) { return nth(14, defItem) }; return nil }()
	fast := (pairp(tag) && alEq(alHead(tag), alSym("fp-contract-fast")))
	lo1 := func() any { if alTruthy(fast) { return alTail(tag) }; return tag }()
	sz := (pairp(lo1) && alEq(alHead(lo1), alSym("size")))
	lo := func() any { if alTruthy(sz) { return alTail(lo1) }; return lo1 }()
	a0 := func() any {
		if alEq(lo, alSym("no-vec")) {
			return []any{"loop-opt", "no-loop-vec"}
		} else if alEq(lo, alSym("acr-preempt")) {
			return []any{"loop-opt", "acr-preempt"}
		} else if (!(lo == nil)) {
			return []any{"loop-opt"}
		} else {
			return nil
		}
	}()
	a1 := func() any { if alTruthy(sz) { return alCons("opt-size", a0) }; return a0 }()
	a := func() any { if alTruthy(fast) { return alCons("fp-contract-fast", a1) }; return a1 }()
	if (retcnt < 0) {
		return alCons("var-results", a)
	} else {
		return a
	}
}

// Lower all top-level module definitions in order, appending any lifted lambda functions and finalized
// module data entries.
func xaAirLLowerDefsLoop(defs any, st any, acc any) any {
	if (defs == nil) {
		lifted := reverse(xaAirLStLifted(st))
		allFns := xaAppendFast(reverse(acc), lifted)
		return xaAirOk(alCons(allFns, reverse(xaAirLStDatarev(st))))
	} else {
		r := xaAirLLowerDef(alHead(defs), st)
		fres := alHead(r)
		st1 := alTail(r)
		if alTruthy(xaAirErrP(fres)) {
			return fres
		} else {
			return xaAirLLowerDefsLoop(alTail(defs), st1, alCons(alTail(fres), acc))
		}
	}
}

// True for the failure arm every synthesized parameter guard ends in.
func xaAirLS1ErrP(e any) any {
	return alEqual(e, []any{alSym("__xa_b_error"), "Runtime type error\n"})
}

// Push the initializer of each `(name init)` binding of a synthesized guard `let` onto worklist `stk`.
func xaAirLS1PushBinds(bs any, stk any) any {
	if (!pairp(bs)) {
		return stk
	} else if (pairp(alHead(bs)) && pairp(alTail(alHead(bs)))) {
		return xaAirLS1PushBinds(alTail(bs), alCons(nth(1, alHead(bs)), stk))
	} else {
		return xaAirLS1PushBinds(alTail(bs), stk)
	}
}

// True when every call head in the guard expressions of worklist `stk` is a synthesized guard operator (a
// `xa-air-l-cmod-guard-reserved-names` entry other than `__xa_b_error`, or a unit record predicate `__xa_recg_*`), so the
// guards are pure tests of their operands that may be skipped for unchanged operands.
func xaAirLS1PureP(stk any) any {
	if (stk == nil) {
		return true
	} else if (!pairp(alHead(stk))) {
		return xaAirLS1PureP(alTail(stk))
	} else {
		e := alHead(stk)
		hd := alHead(e)
		hn := func() any { if (symbolp(hd) && (!(hd == nil))) { return alStr(hd) }; return "" }()
		if (!alTruthy(xaAirProperListP(e))) {
			return nil
		} else if alEqual(hn, "quote") {
			return xaAirLS1PureP(alTail(stk))
		} else if alEqual(hn, "let") {
			if pairp(alTail(e)) {
				return xaAirLS1PureP(xaAirLS1PushBinds(nth(1, e), xaAppendFast(alTail(alTail(e)), alTail(stk))))
			} else {
				return nil
			}
		} else if (alEqual(hn, "") || alEqual(hn, "__xa_b_error")) {
			return nil
		} else if (alTruthy(xaAirLCmodInStrListP(hn, xaAirLCmodGuardReservedNames())) ||
			((alLen(hn) > 10) && alEqual(alSub(hn, 0, 10), "__xa_recg_"))) {
			return xaAirLS1PureP(xaAppendFast(alTail(e), alTail(stk)))
		} else {
			return nil
		}
	}
}

// True when symbol `sym` occurs anywhere in the trees of worklist `stk`.
func xaAirLS1MentionsP(stk any, sym any) any {
	if (stk == nil) {
		return nil
	} else if alEq(alHead(stk), sym) {
		return true
	} else if pairp(alHead(stk)) {
		return xaAirLS1MentionsP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), sym)
	} else {
		return xaAirLS1MentionsP(alTail(stk), sym)
	}
}

// Peel the synthesized guard chain off a body form: `(guards-outermost-first . core)`.
func xaAirLS1Peel(e any, acc any) any {
	if (pairp(e) &&
		alTruthy(xaAirProperListP(e)) &&
		(xaListLen(e) == 4) &&
		alEq(alHead(e), alSym("if")) &&
		alTruthy(xaAirLS1ErrP(nth(3, e)))) {
		return xaAirLS1Peel(nth(2, e), alCons(nth(1, e), acc))
	} else {
		return alCons(reverse(acc), e)
	}
}

// Rewrap guards (innermost first) around `core` exactly as the parameter guard synthesis nests them.
func xaAirLS1Wrap(rgs any, core any) any {
	if (rgs == nil) {
		return core
	} else {
		return xaAirLS1Wrap(
			alTail(rgs),
			[]any{alSym("if"), alHead(rgs), core, []any{alSym("__xa_b_error"), "Runtime type error\n"}},
		)
	}
}

// Per-parameter flags: the parameter's name occurs in some guard.
func xaAirLS1Mask(names any, gs any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaAirLS1Mask(alTail(names), gs, alCons(xaAirLS1MentionsP(gs, alSym(alHead(names))), acc))
	}
}

// Elements of `xs` at the positions `mask` leaves unset (`xs` may be shorter: missing elements read as nil).
func xaAirLS1Pick(xs any, mask any, acc any) any {
	if (mask == nil) {
		return reverse(acc)
	} else if alTruthy(alHead(mask)) {
		return xaAirLS1Pick(func() any { if pairp(xs) { return alTail(xs) }; return nil }(), alTail(mask), acc)
	} else {
		return xaAirLS1Pick(
			func() any { if pairp(xs) { return alTail(xs) }; return nil }(),
			alTail(mask),
			alCons(func() any { if pairp(xs) { return alHead(xs) }; return nil }(), acc),
		)
	}
}

// Source names of a definition's parameters (the environment keys): the raw names when complete, else the SSA names.
func xaAirLS1Names(params any, rawPnames any) any {
	if (pairp(rawPnames) && (xaListLen(rawPnames) == xaListLen(params))) {
		return rawPnames
	} else {
		return xaAirLS1Col(params, 0, nil)
	}
}

// Column `i` of a list of parameter specs `(name type facts)` (nil where absent).
func xaAirLS1Col(ps any, i any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaAirLS1Col(alTail(ps), i, alCons(xaAirLNthOrNil(alHead(ps), i), acc))
	}
}

// Self-tail guard-bypass plan of a definition, or nil: `(new-body . plan)`, where the new body is the guard chain around
// `(__xa_self_hdr core)` and the plan is `(self1 gmask names ptys pfacts label gvals used)` with the header label, the
// guarded SSA values and the use flag filled in during lowering. Needs a single-form guarded body that mentions the
// definition's name, pure guards, and no `__xa_setq` (no threaded mutable variables).
func xaAirLS1Plan(fname any, body any, params any, rawPnames any, ptys any, sq any, isMain any) any {
	if (alTruthy(isMain) ||
		(!((sq == nil) || (alLen(sq) == 0))) ||
		(!pairp(body)) ||
		(!(alTail(body) == nil))) {
		return nil
	} else {
		pc := xaAirLS1Peel(alHead(body), nil)
		gs := alHead(pc)
		names := xaAirLS1Names(params, rawPnames)
		gmask := func() any { if (gs == nil) { return nil }; return xaAirLS1Mask(names, gs, nil) }()
		if ((gs == nil) ||
			(!alTruthy(xaAirLHasNonnilP(gmask))) ||
			(!alTruthy(xaAirLS1PureP(gs))) ||
			(!(alTruthy(xaAirLS1MentionsP([]any{alTail(pc)}, alSym(fname)))))) {
			return nil
		} else {
			return alCons([]any{xaAirLS1Wrap(reverse(gs), []any{alSym("__xa_self_hdr"), alTail(pc)})}, []any{alSym("self1"), gmask, names, ptys, xaAirLS1Col(params, 2, nil), nil, nil, nil})
		}
	}
}

// SSA values the environment binds to `names`, or `'bad` when one is unbound or a mutable cell.
func xaAirLS1EnvVals(names any, env any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		v := xaSbGetVal(alHead(names), env)
		if stringp(v) {
			return xaAirLS1EnvVals(alTail(names), env, alCons(v, acc))
		} else {
			return alSym("bad")
		}
	}
}

// `s1_*` block parameter specs: raw `f64` positions typed `f64`, the others `val` with the parameter's imported facts.
func xaAirLS1Specs(names any, ptys any, facts any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaAirLS1Specs(
			alTail(names),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			func() any { if pairp(facts) { return alTail(facts) }; return nil }(),
			alCons(func() any {
				if (pairp(ptys) && alEqual(alHead(ptys), "f64")) {
					return []any{alHead(names), "f64", nil}
				} else {
					return []any{
						alHead(names),
						"val",
						func() any { if pairp(facts) { return alHead(facts) }; return nil }(),
					}
				}
			}(), acc),
		)
	}
}

// Carry the known-struct entries of SSA value `v` (`xa-air-l-known-struct-map`) onto `nv`.
func xaAirLS1KmCopy(v any, nv any, st any) any {
	km := xaAirLNthOrNil(xaAirLStFbip(st), 2)
	hit := func() any { if (km == nil) { return nil }; return xaSbGetVal(v, km) }()
	return xaVlinSvCopyVs(
		v,
		nv,
		xaAirLSaccCopy(
			v,
			nv,
			func() any { if (hit == nil) { return st }; return xaAirLStSetFbipAt(st, 2, xaSbPut(nv, hit, km)) }(),
		),
	)
}

// Carry every ownership and known-struct fact of the unguarded parameters' incoming values onto the header's values:
// the header receives exactly the values `body_0` receives (the same calls feed both), so the facts hold there too.
func xaAirLS1OwnCopy(names any, olds any, news any, st any) any {
	if ((names == nil) || (olds == nil) || (news == nil)) {
		return st
	} else {
		return xaAirLS1OwnCopy(
			alTail(names),
			alTail(olds),
			alTail(news),
			xaAirLS1KmCopy(
				alHead(olds),
				alHead(news),
				xaAirLRefineOwnCopy(alHead(names), alHead(olds), alHead(news), st),
			),
		)
	}
}

// Environment with each name rebound to its new SSA value.
func xaAirLS1Rebind(names any, news any, env any) any {
	if ((names == nil) || (news == nil)) {
		return env
	} else {
		return xaAirLS1Rebind(alTail(names), alTail(news), xaSbPut(alHead(names), alHead(news), env))
	}
}

// Lower the `(__xa_self_hdr core)` marker: jump to a fresh `s1_*` header taking the unguarded parameters (raw `f64` ones
// unboxed, as `body_0` takes them), rebind those, record the guarded parameters' SSA values in the plan, and lower `core`
// in tail position there. Without an installed plan, outside a constant-stack tail position, or for a second marker,
// `core` lowers in place.
func xaAirLS1Open(x any, env any, inTail any, wantMv any, kstk any, st any) any {
	plan := xaAirLStSelf1(st)
	vals := func() any { if (plan == nil) { return alSym("bad") }; return xaAirLS1EnvVals(nth(2, plan), env, nil) }()
	if (alEq(vals, alSym("bad")) ||
		(!alTruthy(inTail)) ||
		(xaAirLStAdepth(st) > 0) ||
		(!(xaAirLStCstack(st) == nil)) ||
		(!(nth(5, plan) == nil))) {
		return xaAirLEval(x, env, inTail, wantMv, kstk, st)
	} else {
		gm := nth(1, plan)
		ngv := xaAirLS1Pick(vals, gm, nil)
		ngt := xaAirLS1Pick(nth(3, plan), gm, nil)
		ngn := xaAirLS1Pick(nth(2, plan), gm, nil)
		cr := xaAirLRccConvArgs(ngv, ngt, st, nil)
		br := xaAirLFreshBlk("s1_", alTail(cr))
		st1 := xaAirLCloseBlk(
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), alHead(br), alHead(cr)}}, nil, nil),
			alTail(br),
		)
		pr := xaAirLFreshValsLoop("s1p_", xaListLen(ngv), st1, nil)
		bxr := xaAirLRccBoxNames(alHead(pr), ngt, alTail(pr), nil)
		st2 := xaAirLOpenBlk(
			alHead(br),
			xaAirLS1Specs(alHead(pr), ngt, xaAirLS1Pick(nth(4, plan), gm, nil), nil),
			nil,
			alTail(bxr),
		)
		st3 := xaAirLS1OwnCopy(ngn, ngv, alHead(bxr), xaAirLRccEmitBoxes(alHead(pr), alHead(bxr), ngt, st2))
		gvals := xaAirLS1PickSet(vals, gm, nil)
		return xaAirLEval(
			x,
			xaAirLS1Rebind(ngn, alHead(bxr), env),
			inTail,
			wantMv,
			kstk,
			xaAirLStSetSelf1(
				st3,
				[]any{alSym("self1"), gm, nth(2, plan), nth(3, plan), nth(4, plan), alHead(br), gvals, nil},
			),
		)
	}
}

// Elements of `xs` at the positions `mask` sets, nil at the others.
func xaAirLS1PickSet(xs any, mask any, acc any) any {
	if (mask == nil) {
		return reverse(acc)
	} else {
		return xaAirLS1PickSet(
			func() any { if pairp(xs) { return alTail(xs) }; return nil }(),
			alTail(mask),
			alCons(func() any { if (alTruthy(alHead(mask)) && pairp(xs)) { return alHead(xs) }; return nil }(), acc),
		)
	}
}

// True when the argument SSA names `vnames` repeat the recorded guarded values at every guarded position.
func xaAirLS1VerbatimP(vnames any, gvals any, mask any) any {
	if (mask == nil) {
		return true
	} else if (!pairp(vnames)) {
		return nil
	} else if (alTruthy(alHead(mask)) &&
		(!(stringp(alHead(vnames)) && alEqual(alHead(vnames), alHead(gvals))))) {
		return nil
	} else {
		return xaAirLS1VerbatimP(
			alTail(vnames),
			func() any { if pairp(gvals) { return alTail(gvals) }; return nil }(),
			alTail(mask),
		)
	}
}

// Close a self tail call: a jump to the plan's `s1_*` header with only the unguarded (converted) arguments when every
// guarded argument is the value that passed the guards, else the ordinary back edge to `self-tgt` with all arguments.
func xaAirLS1SelfJump(vnames any, cvargs any, selfTgt any, st any) any {
	plan := xaAirLStSelf1(st)
	if ((!(plan == nil)) &&
		stringp(nth(5, plan)) &&
		alTruthy(xaAirLS1VerbatimP(vnames, nth(6, plan), nth(1, plan)))) {
		return xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), nth(5, plan), xaAirLS1Pick(cvargs, nth(1, plan), nil)}},
				nil,
				nil,
			),
			xaAirLStSetSelf1(st, xaAppendFast(xaAirLCwFirstN(plan, 7, nil), []any{true})),
		)
	} else {
		return xaAirLCloseBlk(
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), selfTgt, cvargs}}, nil, nil),
			xaAirLStSetLoophdr(st),
		)
	}
}

// Raw blocks with `loop-header` added to the plan's `s1_*` header once some self tail call jumped to it.
func xaAirLS1MarkHdr(rawBlks any, plan any) any {
	if ((plan == nil) || (!(alTruthy(nth(7, plan))))) {
		return rawBlks
	} else {
		return xaAirLS1MarkLoop(rawBlks, nth(5, plan), nil)
	}
}

// Worker of `xa-air-l-s1-mark-hdr` over raw `(name params insts term attrs)` blocks.
func xaAirLS1MarkLoop(bs any, nm any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		b := alHead(bs)
		return xaAirLS1MarkLoop(
			alTail(bs),
			nm,
			alCons(func() any { if alEqual(nth(0, b), nm) { return []any{nth(0, b), nth(1, b), nth(2, b), nth(3, b), alCons("loop-header", nth(4, b))} }; return b }(), acc),
		)
	}
}

// Accumulate the local effect bitmask of one AIR op/terminator (including non-tail call trap bit 32 and
// self-recursion divergence bit 64) and record intra-module callees.
// Read the effect attribute once: `call.rt`/`tailcall.rt` honor an explicit override only when
// `priv-p` is true, matching `xa-air-v-check-op-caps-eff`.
func xaAirLOpLocalEff(op any, args any, attrs any, fnName any, fnMap any, privP any, accEff any, callees any) any {
	opstr := alStr(op)
	info := xaAirOpInfo(op)
	opEff := xaAirVOpEff(info)
	ae := func() any { if (attrs == nil) { return alCons(nil, 0) }; return xaAirVAttrEffMask(attrs, 0, nil) }()
	attrEff := alTail(ae)
	rgAttr := func() any { if (attrs == nil) { return nil }; return xaAirVGetAttr(attrs, "ret-guard") }()
	rgTrap := func() any { if ((!(rgAttr == nil)) && (!(alEqual(alTail(rgAttr), "any")))) { return 32 }; return 0 }()
	if alTruthy(xaAirVCallOpP(opstr)) {
		cname := xaAirVCalleeName(args)
		isNontail := (alEqual(opstr, "call") || alEqual(opstr, "call.u"))
		callTrap := (func() any { if alTruthy(isNontail) { return 32 }; return 0 }() | rgTrap)
		recDiv := func() any { if alEqual(cname, fnName) { return 64 }; return 0 }()
		ch := func() any { if (cname == nil) { return nil }; return xaSbHasP(cname, fnMap) }()
		if (ch == nil) {
			return alCons((((accEff | opEff) | attrEff) | callTrap), callees)
		} else {
			return alCons((((accEff | attrEff) | callTrap) | recDiv), alCons(cname, callees))
		}
	} else if (alEqual(opstr, "call.rt") || alEqual(opstr, "tailcall.rt")) {
		callTrap := (func() any { if alEqual(opstr, "call.rt") { return 32 }; return 0 }() | rgTrap)
		useEff := func() any { if (alTruthy(privP) && alTruthy(alHead(ae))) { return attrEff }; return (opEff | attrEff) }()
		return alCons(((accEff | useEff) | callTrap), callees)
	} else if (alEqual(opstr, "call.clo") || alEqual(opstr, "h.mv.call")) {
		return alCons((((accEff | opEff) | attrEff) | 32), callees)
	} else {
		return alCons((((accEff | opEff) | attrEff) | rgTrap), callees)
	}
}

// Scan a block's instruction vector to aggregate local effects and intra-module call targets.
func xaAirLScanInstsEff(insts any, i any, n any, fnName any, fnMap any, privP any, eff any, callees any) any {
	if (i >= n) {
		return alCons(eff, callees)
	} else {
		ins := alVecRef(insts, i)
		r := xaAirLOpLocalEff(
			xaAirInstOp(ins),
			xaAirInstArgs(ins),
			xaAirInstAttrs(ins),
			fnName,
			fnMap,
			privP,
			eff,
			callees,
		)
		return xaAirLScanInstsEff(insts, alWrap((i + 1)), n, fnName, fnMap, privP, alHead(r), alTail(r))
	}
}

// Scan all blocks and terminators of a function to collect its local effect bitmask and intra-module callee list.
func xaAirLScanBlksEff(blocks any, b any, nb any, fnName any, fnMap any, privP any, eff any, callees any) any {
	if (b >= nb) {
		return alCons(eff, callees)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r1 := xaAirLScanInstsEff(insts, 0, alLen(insts), fnName, fnMap, privP, eff, callees)
		term := xaAirBlkTerm(blk)
		r2 := func() any {
			if (term == nil) {
				return r1
			} else {
				return xaAirLOpLocalEff(
					xaAirTermOp(term),
					xaAirTermArgs(term),
					xaAirTermAttrs(term),
					fnName,
					fnMap,
					privP,
					alHead(r1),
					alTail(r1),
				)
			}
		}()
		return xaAirLScanBlksEff(blocks, alWrap((b + 1)), nb, fnName, fnMap, privP, alHead(r2), alTail(r2))
	}
}

// Extract successor block indices referenced by `blk-ref` and `sw-arm` operands of a block terminator.
func xaAirLTermSuccs(args any, blkidx any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		if alEq(tag, alSym("blk-ref")) {
			b := xaSbGetVal(xaAirVOpArg1(a), blkidx)
			return xaAirLTermSuccs(
				alTail(args),
				blkidx,
				func() any { if (b == nil) { return acc }; return alCons(b, acc) }(),
			)
		} else if alEq(tag, alSym("sw-arm")) {
			bref := xaAirVOpArg2(a)
			if alEq(xaAirVOpTag(bref), alSym("blk-ref")) {
				b := xaSbGetVal(xaAirVOpArg1(bref), blkidx)
				return xaAirLTermSuccs(
					alTail(args),
					blkidx,
					func() any { if (b == nil) { return acc }; return alCons(b, acc) }(),
				)
			} else {
				return xaAirLTermSuccs(alTail(args), blkidx, acc)
			}
		} else {
			return xaAirLTermSuccs(alTail(args), blkidx, acc)
		}
	}
}

// Extract exceptional CFG successors from `h.catch.enter` instructions in a block.
// It is the only instruction that carries the catch-entry flag used by the opcode table.
func xaAirLCatchSuccs(insts any, i any, n any, blkidx any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		inst := alVecRef(insts, i)
		op := xaAirInstOp(inst)
		if alEqual(func() any { if stringp(op) { return op }; return alStr(op) }(), "h.catch.enter") {
			args := xaAirInstArgs(inst)
			a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
			b := func() any { if ((!(a0 == nil)) && alEq(xaAirVOpTag(a0), alSym("blk-ref"))) { return xaSbGetVal(xaAirVOpArg1(a0), blkidx) }; return nil }()
			return xaAirLCatchSuccs(
				insts,
				alWrap((i + 1)),
				n,
				blkidx,
				func() any { if (b == nil) { return acc }; return alCons(b, acc) }(),
			)
		} else {
			return xaAirLCatchSuccs(insts, alWrap((i + 1)), n, blkidx, acc)
		}
	}
}

// Collect all CFG successor block indices of a block from both `h.catch.enter` handlers and its terminator.
func xaAirLBlkSuccs(blk any, blkidx any) any {
	insts := xaAirBlkInsts(blk)
	term := xaAirBlkTerm(blk)
	acc0 := xaAirLCatchSuccs(insts, 0, alLen(insts), blkidx, nil)
	if (term == nil) {
		return acc0
	} else {
		return xaAirLTermSuccs(xaAirTermArgs(term), blkidx, acc0)
	}
}

// Iterative DFS over a function's CFG detecting any cycle/back-edge (which implies potential divergence).
func xaAirLHasBackEdgeDfs(stk any, vis any, onStk any, blocks any, blkidx any) any {
	if (stk == nil) {
		return nil
	} else {
		top := alHead(stk)
		b := alHead(top)
		rem := alTail(top)
		if (rem == nil) {
			return xaAirLHasBackEdgeDfs(alTail(stk), vis, alDel(onStk, b), blocks, blkidx)
		} else {
			s := alHead(rem)
			nstk := alCons(alCons(b, alTail(rem)), alTail(stk))
			if alTruthy(xaSbHasP(s, onStk)) {
				return true
			} else if (xaSbHasP(s, vis) == nil) {
				return xaAirLHasBackEdgeDfs(
					alCons(alCons(s, xaAirLBlkSuccs(alVecRef(blocks, s), blkidx)), nstk),
					xaSbPut(s, true, vis),
					xaSbPut(s, true, onStk),
					blocks,
					blkidx,
				)
			} else {
				return xaAirLHasBackEdgeDfs(nstk, vis, onStk, blocks, blkidx)
			}
		}
	}
}

// Test whether a function's CFG reachable from block 0 contains a loop back-edge.
func xaAirLHasBackEdgeFastP(blocks any, blkidx any) any {
	s0 := xaAirLBlkSuccs(alVecRef(blocks, 0), blkidx)
	if (s0 == nil) {
		return nil
	} else {
		return xaAirLHasBackEdgeDfs(
			[]any{alCons(0, s0)},
			xaSbPut(0, true, map[any]any{}),
			xaSbPut(0, true, map[any]any{}),
			blocks,
			blkidx,
		)
	}
}

// Compute `(fn-name local-eff callees)` for one AIR function, adding divergence bit 64 when its CFG has
// a back-edge.
func xaAirLFnLocalInfo(fn any, fnMap any, privP any) any {
	fname := xaAirFnName(fn)
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	r := xaAirLScanBlksEff(blocks, 0, nb, fname, fnMap, privP, 0, nil)
	leff0 := alHead(r)
	loopDiv := func() any {
		if ((nb <= 0) || (!((leff0 & 64) == 0))) {
			return 0
		} else if alTruthy(xaAirLHasBackEdgeFastP(blocks, blkidx)) {
			return 64
		} else {
			return 0
		}
	}()
	return []any{fname, (leff0 | loopDiv), alTail(r)}
}

// Index all AIR functions in a module by name for intra-module call lookup during effect analysis.
func xaAirLBuildFnMap(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		fn := alHead(fns)
		return xaAirLBuildFnMap(alTail(fns), xaSbPut(xaAirFnName(fn), fn, m))
	}
}

// Compute local effect masks and callee lists for every function in the module.
func xaAirLCollectLocalInfos(fns any, fnMap any, privP any, infoAcc any) any {
	if (fns == nil) {
		return reverse(infoAcc)
	} else {
		return xaAirLCollectLocalInfos(
			alTail(fns),
			fnMap,
			privP,
			alCons(xaAirLFnLocalInfo(alHead(fns), fnMap, privP), infoAcc),
		)
	}
}

// Split per-function local info records into separate `name -> local-eff` and call-graph adjacency maps.
func xaAirLBuildLeffAdj(infos any, leffM any, adjM any) any {
	if (infos == nil) {
		return alCons(leffM, adjM)
	} else {
		info := alHead(infos)
		return xaAirLBuildLeffAdj(
			alTail(infos),
			xaSbPut(nth(0, info), nth(1, info), leffM),
			xaSbPut(nth(0, info), nth(2, info), adjM),
		)
	}
}

// Linear membership test for a string in a callee list (used to detect direct self-recursion cycles).
func xaAirLHasStrP(xs XaAirLStrList, target string) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), target) {
		return true
	} else {
		return xaAirLHasStrP(alTail(xs), target)
	}
}

// Pop nodes off Tarjan's SCC stack down to the component root and remove them from the on-stack set.
func xaAirLTarjanPopScc(sccStk XaAirLStrList, onScc XaAirLStrSet, root string, sccAcc XaAirLStrList) []any {
	if (sccStk == nil) {
		return []any{sccAcc, nil, onScc}
	} else {
		x := alHead(sccStk)
		remStk := alTail(sccStk)
		on1 := alDel(onScc, x)
		acc1 := alCons(x, sccAcc)
		if alEqual(x, root) {
			return []any{acc1, remStk, on1}
		} else {
			return xaAirLTarjanPopScc(remStk, on1, root, acc1)
		}
	}
}

// Bitwise-OR the already-solved effect summaries of all outgoing callees from a node in an SCC.
func xaAirLSccCalleesEff(callees XaAirLStrList, effM XaAirLEffMap, acc int64) int64 {
	if (callees == nil) {
		return acc
	} else {
		e := xaSbGetVal(alHead(callees), effM)
		return xaAirLSccCalleesEff(
			alTail(callees),
			effM,
			func() any { if (e == nil) { return acc }; return (acc | e) }(),
		)
	}
}

// Compute the combined effect bitmask for an entire strongly connected component from its local effects
// and outgoing callee summaries.
func xaAirLSccComputeEff(nodes any, leffM any, adjM any, effM any, acc any) any {
	if (nodes == nil) {
		return acc
	} else {
		u := alHead(nodes)
		le := xaSbGetVal(u, leffM)
		ah := xaSbGet(u, adjM)
		acc1 := func() any { if (le == nil) { return acc }; return (acc | le) }()
		acc2 := func() any { if (ah == nil) { return acc1 }; return xaAirLSccCalleesEff(alTail(ah), effM, acc1) }()
		return xaAirLSccComputeEff(alTail(nodes), leffM, adjM, effM, acc2)
	}
}

// Record the solved SCC effect summary for every function belonging to the component.
func xaAirLSccStoreEff(nodes any, sccEff any, effM any) any {
	if (nodes == nil) {
		return effM
	} else {
		return xaAirLSccStoreEff(alTail(nodes), sccEff, xaSbPut(alHead(nodes), sccEff, effM))
	}
}

// Iterative Tarjan's SCC traversal over the call graph, solving effect summaries bottom-up and marking
// cyclic SCCs with divergence bit 64.
func xaAirLTarjanDfs(dfsStk any, leffM any, adjM any, idxM any, lowM any, nextIdx any, sccStk any, onScc any, effM any) any {
	if (dfsStk == nil) {
		return []any{idxM, lowM, nextIdx, sccStk, onScc, effM}
	} else {
		top := alHead(dfsStk)
		u := nth(0, top)
		rem := nth(1, top)
		if pairp(rem) {
			v := alHead(rem)
			dfs1 := alCons([]any{u, alTail(rem)}, alTail(dfsStk))
			vIdx := xaSbGetVal(v, idxM)
			if (vIdx == nil) {
				ah := xaSbGet(v, adjM)
				vc := func() any { if (ah == nil) { return nil }; return alTail(ah) }()
				return xaAirLTarjanDfs(
					alCons([]any{v, vc}, dfs1),
					leffM,
					adjM,
					xaSbPut(v, nextIdx, idxM),
					xaSbPut(v, nextIdx, lowM),
					alWrap((nextIdx + 1)),
					alCons(v, sccStk),
					xaSbPut(v, true, onScc),
					effM,
				)
			} else if alTruthy(xaSbHasP(v, onScc)) {
				uLow := xaSbGetVal(u, lowM)
				low1 := func() any { if (vIdx < uLow) { return xaSbPut(u, vIdx, lowM) }; return lowM }()
				return xaAirLTarjanDfs(dfs1, leffM, adjM, idxM, low1, nextIdx, sccStk, onScc, effM)
			} else {
				return xaAirLTarjanDfs(dfs1, leffM, adjM, idxM, lowM, nextIdx, sccStk, onScc, effM)
			}
		} else {
			remDfs := alTail(dfsStk)
			uIdx := xaSbGetVal(u, idxM)
			uLow := xaSbGetVal(u, lowM)
			low1 := func() any {
				if pairp(remDfs) {
					p := nth(0, alHead(remDfs))
					pLow := xaSbGetVal(p, lowM)
					if (uLow < pLow) {
						return xaSbPut(p, uLow, lowM)
					} else {
						return lowM
					}
				} else {
					return lowM
				}
			}()
			if (!(uLow == uIdx)) {
				return xaAirLTarjanDfs(remDfs, leffM, adjM, idxM, low1, nextIdx, sccStk, onScc, effM)
			} else {
				pr := xaAirLTarjanPopScc(sccStk, onScc, u, nil)
				nodes := nth(0, pr)
				sccStk1 := nth(1, pr)
				onScc1 := nth(2, pr)
				cycP := alOr(
					pairp(alTail(nodes)),
					func() any {
						return func() any {
							ah := xaSbGet(u, adjM)
							return alAnd((!(ah == nil)), func() any { return xaAirLHasStrP(alTail(ah), u) })
						}()
					},
				)
				baseEff := func() any { if alTruthy(cycP) { return 64 }; return 0 }()
				sccEff := xaAirLSccComputeEff(nodes, leffM, adjM, effM, baseEff)
				effM1 := xaAirLSccStoreEff(nodes, sccEff, effM)
				return xaAirLTarjanDfs(remDfs, leffM, adjM, idxM, low1, nextIdx, sccStk1, onScc1, effM1)
			}
		}
	}
}

// Drive Tarjan's SCC effect propagation across all unvisited functions in the module.
func xaAirLTarjanOuter(infos any, leffM any, adjM any, idxM any, lowM any, nextIdx any, sccStk any, onScc any, effM any) any {
	if (infos == nil) {
		return effM
	} else {
		u := nth(0, alHead(infos))
		if alTruthy(xaSbHasP(u, idxM)) {
			return xaAirLTarjanOuter(alTail(infos), leffM, adjM, idxM, lowM, nextIdx, sccStk, onScc, effM)
		} else {
			ah := xaSbGet(u, adjM)
			uc := func() any { if (ah == nil) { return nil }; return alTail(ah) }()
			st := xaAirLTarjanDfs(
				[]any{[]any{u, uc}},
				leffM,
				adjM,
				xaSbPut(u, nextIdx, idxM),
				xaSbPut(u, nextIdx, lowM),
				alWrap((nextIdx + 1)),
				alCons(u, sccStk),
				xaSbPut(u, true, onScc),
				effM,
			)
			return xaAirLTarjanOuter(
				alTail(infos),
				leffM,
				adjM,
				nth(0, st),
				nth(1, st),
				nth(2, st),
				nth(3, st),
				nth(4, st),
				nth(5, st),
			)
		}
	}
}

// Rebuild each AIR function record with its converged interprocedural effect summary bitmask.
func xaAirLApplyEffs(fns any, effM any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		fname := xaAirFnName(fn)
		eff := xaSbGetVal(fname, effM)
		nfn := xaAirMkFn(
			fname,
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			eff,
			xaAirFnCaps(fn),
			xaAirFnBlocks(fn),
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			xaAirFnAttrs(fn),
		)
		return xaAirLApplyEffs(alTail(fns), effM, alCons(nfn, acc))
	}
}

// Run the call-graph SCC effect summary fixpoint pass with explicit privilege flag (`priv-p`).
func xaAirLFixEffectsOpts(fns any, privP any) any {
	fns0 := func() any { if alTruthy(privP) { return fns }; return xaAirRtR5SplitFns(fns) }()
	fnMap := xaAirLBuildFnMap(fns0, map[any]any{})
	infos := xaAirLCollectLocalInfos(fns0, fnMap, privP, nil)
	maps := xaAirLBuildLeffAdj(infos, map[any]any{}, map[any]any{})
	effM := xaAirLTarjanOuter(
		infos,
		alHead(maps),
		alTail(maps),
		map[any]any{},
		map[any]any{},
		0,
		nil,
		map[any]any{},
		map[any]any{},
	)
	return xaAirLApplyEffs(fns0, effM, nil)
}

// Run the call-graph SCC effect summary fixpoint pass (unprivileged default) and attach effect masks to all functions.
func xaAirLFixEffects(fns any) any {
	return xaAirLFixEffectsOpts(fns, nil)
}

// Marshal one evaluated Alien `val` argument into its raw C-ABI AIR scalar for `call.ext`.
func xaAirLExtMarshalOne(v any, ty any, st any) any {
	if alEqual(ty, "i64") {
		return xaAirLEmit1(
			"fa",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_i64"}, []any{alSym("var"), v}},
			st,
		)
	} else if (alEqual(ty, "u64") || alEqual(ty, "c-ptr")) {
		return xaAirLEmit1(
			"fa",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_u64"}, []any{alSym("var"), v}},
			st,
		)
	} else if alEqual(ty, "i32") {
		return xaAirLEmit1(
			"fa",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_i32"}, []any{alSym("var"), v}},
			st,
		)
	} else if alEqual(ty, "u32") {
		return xaAirLEmit1(
			"fa",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_u32"}, []any{alSym("var"), v}},
			st,
		)
	} else if alEqual(ty, "f64") {
		return xaAirLEmit1(
			"fa",
			"f64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_f64"}, []any{alSym("var"), v}},
			st,
		)
	} else if alEqual(ty, "f32") {
		return xaAirLEmit1(
			"fa",
			"f32",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_f32"}, []any{alSym("var"), v}},
			st,
		)
	} else if alEqual(ty, "bool") {
		return xaAirLEmit1(
			"fa",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_bool"}, []any{alSym("var"), v}},
			st,
		)
	} else if alEqual(ty, "c-str") {
		return xaAirLEmit1(
			"fa",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_cstr_buf"}, []any{alSym("var"), v}},
			st,
		)
	} else if alTruthy(xaFfiCFnTyP(ty)) {
		return xaAirLEmit1(
			"fa",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_u64"}, []any{alSym("var"), v}},
			st,
		)
	} else {
		return xaAirLEmit1(
			"fa",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_val_to_i64"}, []any{alSym("var"), v}},
			st,
		)
	}
}

// Lower a canonical `(__xa_ffi_cb "afn" "names" "sig")` form, behind the Tier-1 gate, to the address of its static C-ABI
// trampoline label (`l.sym.addr`, privileged) boxed as a `c-ptr` value; the label comes from the module callback table.
func xaAirLLowerFfiCb(expr any, inTail any, wantMv any, kstk any, st any) any {
	if (!alTruthy(xaFfiCbCanonP(expr))) {
		return xaAirLCont([]any{alSym("err"), "air-lower: malformed internal ffi-callback form"}, kstk, st)
	} else {
		cb := xaFfiCbDecode(expr)
		lbl := alGet(xaAirLStDatatbl(st), alCat("CB:", xaFfiCbSigKey(nth(1, cb), nth(2, cb), nth(3, cb))))
		if (!stringp(lbl)) {
			return xaAirLCont(
				[]any{
					alSym("err"),
					alCat("air-lower: ffi-callback trampoline label not registered for ", nth(1, cb)),
				},
				kstk,
				st,
			)
		} else {
			st0 := xaAirLEmitFfiSbGate(xaAirLStAddCap(st, 512))
			ra := xaAirLEmit1Attrs(
				"cba",
				"i64",
				"l.sym.addr",
				[]any{[]any{alSym("imm-sym"), lbl}},
				[]any{[]any{"cap", "ffi"}},
				st0,
			)
			rv := xaAirLEmit1(
				"cbv",
				"val",
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_ffi_u64_to_val"}, []any{alSym("var"), alHead(ra)}},
				alTail(ra),
			)
			return xaAirLReturn([]any{alSym("ok"), alHead(rv)}, inTail, wantMv, kstk, alTail(rv))
		}
	}
}

// Seed a lowering data table with `"CB:<sig-key>" -> "__alien_cb_<N>_<fn>"` entries from a callback key map.
func xaAirLSeedCbTbl(ks any, cbMap any, tbl any) any {
	if (ks == nil) {
		return tbl
	} else {
		return xaAirLSeedCbTbl(
			alTail(ks),
			cbMap,
			alPut(tbl, alCat("CB:", alHead(ks)), alGet(cbMap, alHead(ks))),
		)
	}
}

// Build the initial lowering data table holding the module's callback labels (empty map when there are none).
func xaAirLCbDataTbl(cbMap any) any {
	if ((cbMap == nil) || (alLen(cbMap) == 0)) {
		return map[any]any{}
	} else {
		return xaAirLSeedCbTbl(mapKeys(cbMap), cbMap, map[any]any{})
	}
}

// Tail-recursively marshal all evaluated Alien arguments of an `extern-c` call into raw AIR operands, counting `c-str` args.
func xaAirLExtMarshalArgs(vnames any, params any, acc any, cstrCnt any, st any) any {
	if ((vnames == nil) || (params == nil)) {
		return []any{reverse(acc), cstrCnt, st}
	} else {
		ty := alTail(alHead(params))
		r := xaAirLExtMarshalOne(alHead(vnames), ty, st)
		nc := func() any { if alEqual(ty, "c-str") { return alWrap((cstrCnt + 1)) }; return cstrCnt }()
		return xaAirLExtMarshalArgs(
			alTail(vnames),
			alTail(params),
			alCons([]any{alSym("var"), alHead(r)}, acc),
			nc,
			alTail(r),
		)
	}
}

// Emit the `call.ext` instruction with raw return type matching `rty` (or 0 dsts for `"void"`).
func xaAirLExtEmitCall(rty any, cargs any, attrs any, st any) any {
	if alEqual(rty, "void") {
		return alCons(nil, xaAirLEmitInst(xaAirMkInst(nil, "call.ext", cargs, nil, nil, attrs), st))
	} else if alEqual(rty, "f64") {
		return xaAirLEmit1Attrs("er", "f64", "call.ext", cargs, attrs, st)
	} else if alEqual(rty, "f32") {
		return xaAirLEmit1Attrs("er", "f32", "call.ext", cargs, attrs, st)
	} else {
		return xaAirLEmit1Attrs("er", "i64", "call.ext", cargs, attrs, st)
	}
}

// Emit `cnt` calls to `rt_ffi_cleanup_pop_one` to unwind temporary `c-str` argument buffers after `call.ext`.
func xaAirLExtEmitCleanups(cnt any, st any) any {
	if (cnt <= 0) {
		return st
	} else {
		return xaAirLExtEmitCleanups(
			alWrap((cnt - 1)),
			xaAirLEmit0("call.rt", []any{[]any{alSym("imm-sym"), "rt_ffi_cleanup_pop_one"}}, st),
		)
	}
}

// Unmarshal the raw C-ABI return value of `call.ext` back into a tagged Alien `val` (a C `bool` keeps only its
// ABI-defined low byte, so garbage above bit 7 in x0/rax never reads as true).
func xaAirLExtUnmarshalRet(rty any, rawV any, st any) any {
	if alEqual(rty, "void") {
		return xaAirLEmitNil(st)
	} else if alEqual(rty, "i64") {
		return xaAirLEmit1(
			"rv",
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_i64_to_val"}, []any{alSym("var"), rawV}},
			st,
		)
	} else if (alEqual(rty, "u64") || alEqual(rty, "c-ptr")) {
		return xaAirLEmit1(
			"rv",
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_u64_to_val"}, []any{alSym("var"), rawV}},
			st,
		)
	} else if alEqual(rty, "i32") {
		r1 := xaAirLEmit1(
			"s1",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), rawV}, []any{alSym("imm-i"), 32}},
			st,
		)
		r2 := xaAirLEmit1(
			"s2",
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(r1)}, []any{alSym("imm-i"), 32}},
			alTail(r1),
		)
		return xaAirLEmit1(
			"rv",
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_i64_to_val"}, []any{alSym("var"), alHead(r2)}},
			alTail(r2),
		)
	} else if alEqual(rty, "u32") {
		r1 := xaAirLEmit1(
			"u1",
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), rawV}, []any{alSym("imm-i"), 4294967295}},
			st,
		)
		return xaAirLEmit1(
			"rv",
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_u64_to_val"}, []any{alSym("var"), alHead(r1)}},
			alTail(r1),
		)
	} else if alEqual(rty, "f64") {
		return xaAirLEmit1(
			"rv",
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_box_f64"}, []any{alSym("var"), rawV}},
			st,
		)
	} else if alEqual(rty, "f32") {
		r1 := xaAirLEmit1("fd", "f64", "l.cvt.f64.f32", []any{[]any{alSym("var"), rawV}}, st)
		return xaAirLEmit1(
			"rv",
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_box_f64"}, []any{alSym("var"), alHead(r1)}},
			alTail(r1),
		)
	} else if alEqual(rty, "bool") {
		r1 := xaAirLEmit1(
			"b8",
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), rawV}, []any{alSym("imm-i"), 255}},
			st,
		)
		return xaAirLEmit1(
			"rv",
			"val",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_ffi_bool_to_val"}, []any{alSym("var"), alHead(r1)}},
			alTail(r1),
		)
	} else {
		return xaAirLEmitNil(st)
	}
}

// Test whether any signature entry in `fn-sigs` represents an `(extern-c ...)` declaration.
func xaAirLHasExternCSigsLoop(ks any, fnSigs any) any {
	if (ks == nil) {
		return nil
	} else {
		sig := xaSbGetVal(alHead(ks), fnSigs)
		if (pairp(sig) && (xaListLen(sig) > 6) && alEq(nth(6, sig), alSym("extern-c"))) {
			return true
		} else {
			return xaAirLHasExternCSigsLoop(alTail(ks), fnSigs)
		}
	}
}

// Return true when `fn-sigs` contains at least one `(extern-c ...)` declaration.
func xaAirLHasExternCSigsP(fnSigs any) any {
	if (fnSigs == nil) {
		return nil
	} else {
		return xaAirLHasExternCSigsLoop(mapKeys(fnSigs), fnSigs)
	}
}

// Seed `fn-sigs` with `(extern-c ...)` declarations collected on `cmod`.
func xaAirLCmodAddExterns(exts any, fnSigs any) any {
	if (exts == nil) {
		return fnSigs
	} else {
		d := alHead(exts)
		anm := xaFfiExtAlienName(d)
		csym := xaFfiExtCSym(d)
		ps := xaFfiExtParams(d)
		rty := xaFfiExtRet(d)
		return xaAirLCmodAddExterns(
			alTail(exts),
			xaSbPut(
				anm,
				[]any{xaFfiListLen(ps), 1, 512, nil, nil, nil, alSym("extern-c"), csym, ps, rty},
				fnSigs,
			),
		)
	}
}

// Lower a module's top-level S-expression forms into an AIR-H module, supporting custom entry name,
// pure-closure flag, and external function signatures.
func xaAirLowerModFormsExt(modName any, forms0 any, topFnName any, pureCloVerified any, extSigs any) any {
	mn := func() any {
		s := xaAirIdentStr(modName)
		if stringp(s) {
			return s
		} else {
			return "module"
		}
	}()
	tfn := func() any {
		if (topFnName == nil) {
			return "xa_main"
		} else if (stringp(topFnName) && (alLen(topFnName) > 0)) {
			return topFnName
		} else {
			ts := xaAirIdentStr(topFnName)
			if stringp(ts) {
				return ts
			} else {
				return "xa_main"
			}
		}
	}()
	if (!alTruthy(xaAirProperListP(forms0))) {
		return xaAirErr("air-lower: forms must be a proper list")
	} else {
		forms := alHead(xaFfiCbRewriteBody(forms0))
		cbMap := alTail(xaFfiCollectCallbacksForms(forms))
		sr := xaAirLScanTopLoop(
			forms,
			func() any { if (extSigs == nil) { return map[any]any{} }; return extSigs }(),
			nil,
			nil,
			tfn,
		)
		if alTruthy(xaAirErrP(sr)) {
			return sr
		} else {
			fnSigs := nth(0, alTail(sr))
			defs := nth(1, alTail(sr))
			hasExt := alOr(xaAirLHasExternCSigsP(fnSigs), func() any { return (alLen(cbMap) > 0) })
			st0 := xaAirLMkSt(fnSigs, xaAirLCbDataTbl(cbMap), nil, 0)
			st0a := xaAirLStSetOpts(st0, pureCloVerified, nil, nil, tfn)
			lr := xaAirLLowerDefsLoop(defs, st0a, nil)
			if alTruthy(xaAirErrP(lr)) {
				return lr
			} else {
				fns0 := alHead(alTail(lr))
				data := alTail(alTail(lr))
				fns := xaAirLFixEffectsOpts(fns0, nil)
				mattrs := []any{"target-independent"}
				return xaAirOk(xaAirMkMod(mn, data, fns, mattrs))
			}
		}
	}
}

// Internal wrapper forwarding module-form lowering with no external signatures.
func xaAirLLowerModFormsOpts(modName any, forms any, topFnName any, pureCloVerified any) any {
	return xaAirLowerModFormsExt(modName, forms, topFnName, pureCloVerified, nil)
}

