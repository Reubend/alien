// [Alien pure view (go) | 67 fns, 0 structs | 0 effectful]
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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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
func alValues(xs ...any) []any { return xs }

// Search byte strings with the native scanner rather than walking candidate offsets in Alien.
func xaoStrContainsP(hay string, needle string) bool {
	return ((alLen(needle) == 0) || (stringFind(hay, needle, 0) >= 0))
}

// Test a literal prefix without slicing or walking its bytes in Alien.
func xaoStrStartsWithP(s string, pfx string) bool {
	return stringEqAt(s, 0, pfx)
}

// Concatenate certificate fragments with the native separator-aware builder.
func xaoJoin(items XaoStrList, sep string) string {
	return stringJoin(items, sep)
}

// Identify Lean 4 reserved keywords and forbidden proof tokens (sorry, axiom, native_decide) for identifier escaping.
func xaoLeanKeywordP(s any) any {
	return (alEqual(s, "def") ||
		alEqual(s, "end") ||
		alEqual(s, "if") ||
		alEqual(s, "then") ||
		alEqual(s, "else") ||
		alEqual(s, "match") ||
		alEqual(s, "with") ||
		alEqual(s, "let") ||
		alEqual(s, "in") ||
		alEqual(s, "do") ||
		alEqual(s, "fun") ||
		alEqual(s, "by") ||
		alEqual(s, "where") ||
		alEqual(s, "import") ||
		alEqual(s, "namespace") ||
		alEqual(s, "theorem") ||
		alEqual(s, "lemma") ||
		alEqual(s, "inductive") ||
		alEqual(s, "structure") ||
		alEqual(s, "class") ||
		alEqual(s, "instance") ||
		alEqual(s, "return") ||
		alEqual(s, "for") ||
		alEqual(s, "partial") ||
		alEqual(s, "mutual") ||
		alEqual(s, "open") ||
		alEqual(s, "variable") ||
		alEqual(s, "section") ||
		alEqual(s, "private") ||
		alEqual(s, "protected") ||
		alEqual(s, "abbrev") ||
		alEqual(s, "axiom") ||
		alEqual(s, "opaque") ||
		alEqual(s, "example") ||
		alEqual(s, "have") ||
		alEqual(s, "show") ||
		alEqual(s, "from") ||
		alEqual(s, "calc") ||
		alEqual(s, "try") ||
		alEqual(s, "deriving") ||
		alEqual(s, "extends") ||
		alEqual(s, "true") ||
		alEqual(s, "false") ||
		alEqual(s, "type") ||
		alEqual(s, "prop") ||
		alEqual(s, "at") ||
		alEqual(s, "of") ||
		alEqual(s, "to") ||
		alEqual(s, "is") ||
		alEqual(s, "as") ||
		alEqual(s, "noncomputable") ||
		alEqual(s, "forall") ||
		alEqual(s, "exists") ||
		alEqual(s, "sorry") ||
		alEqual(s, "admit") ||
		alEqual(s, "sorryAx") ||
		alEqual(s, "unsafe") ||
		alEqual(s, "extern") ||
		alEqual(s, "implemented_by") ||
		alEqual(s, "native_decide"))
}

// Check whether a byte is valid in an ASCII Lean 4 identifier (letter, digit, or underscore).
func xaoLeanIdentCharP(c any) any {
	return (((c >= 97) && (c <= 122)) || ((c >= 65) && (c <= 90)) || ((c >= 48) && (c <= 57)) || (c == 95))
}

// Map non-identifier Alien symbol punctuation to readable, injective Lean 4 identifier suffixes.
func xaoLeanSanChar(c any) any {
	if (c == 45) {
		return "_"
	} else if (c == 63) {
		return "_p"
	} else if (c == 33) {
		return "_bang"
	} else if (c == 43) {
		return "_plus"
	} else if (c == 42) {
		return "_star"
	} else if (c == 47) {
		return "_slash"
	} else if (c == 61) {
		return "_eq"
	} else if (c == 60) {
		return "_lt"
	} else if (c == 62) {
		return "_gt"
	} else {
		return alCat("_c", alStr(c), "_")
	}
}

// Sanitize every character of an Alien symbol into valid Lean 4 identifier syntax.
func xaoLeanSanLoop(s any, i any, n any, start any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (start == 0)) {
			return s
		} else {
			acc1 := func() any { if (start < n) { return alCons(alSub(s, start, n), acc) }; return acc }()
			return bytesConcat(reverse(acc1))
		}
	} else {
		c := alAt(s, i)
		if alTruthy(xaoLeanIdentCharP(c)) {
			return xaoLeanSanLoop(s, alWrap((i + 1)), n, start, acc)
		} else {
			acc1 := func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }()
			return xaoLeanSanLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(xaoLeanSanChar(c), acc1))
		}
	}
}

// Convert an Alien symbol into a hygienic Lean 4 identifier avoiding keywords and internal _lv_/_xa_ prefixes.
func xaoLeanIdent(sym any) any {
	raw := func() any { if symbolp(sym) { return alStr(sym) }; return sym }()
	san := xaoLeanSanLoop(raw, 0, alLen(raw), 0, nil)
	san1 := func() any { if (alLen(san) == 0) { return "v_empty" }; return san }()
	c0 := alAt(san1, 0)
	san2 := func() any { if ((c0 >= 48) && (c0 <= 57)) { return alCat("v_", san1) }; return san1 }()
	san3 := func() any {
		if (alTruthy(xaoStrStartsWithP(san2, "_lv_")) ||
			alTruthy(xaoStrStartsWithP(san2, "_hlv_")) ||
			alTruthy(xaoStrStartsWithP(san2, "_xa_"))) {
			return alCat("u", san2)
		} else {
			return san2
		}
	}()
	if alTruthy(xaoLeanKeywordP(san3)) {
		return alCat(san3, "_v")
	} else {
		return san3
	}
}

// Sanitize a built-in law name to match its theorem name (law_<name>_sound) in alien_opt_rules.lean.
func xaoLeanLawIdent(sym any) any {
	s := alStr(sym)
	return xaoLeanSanLoop(s, 0, alLen(s), 0, nil)
}

// Format an integer literal for Lean 4, parenthesizing negative values.
func xaoLeanInt(n any) any {
	if (n < 0) {
		return alCat("(", alStr(n), ")")
	} else {
		return alStr(n)
	}
}

// Escape quotes, backslashes, and control characters for Lean 4 string literals.
func xaoLeanEscLoop(s any, i any, n any, start any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (start == 0)) {
			return s
		} else {
			acc1 := func() any { if (start < n) { return alCons(alSub(s, start, n), acc) }; return acc }()
			return bytesConcat(reverse(acc1))
		}
	} else {
		c := alAt(s, i)
		esc := func() any {
			__xar_case_k := c
			switch __xar_case_k {
			case 34:
				return "\\\""
			case 92:
				return "\\\\"
			case 10:
				return "\\n"
			case 13:
				return "\\r"
			case 9:
				return "\\t"
			default:
				return nil
			}
		}()
		if (esc == nil) {
			return xaoLeanEscLoop(s, alWrap((i + 1)), n, start, acc)
		} else {
			acc1 := func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }()
			return xaoLeanEscLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(esc, acc1))
		}
	}
}

// Format a string as a double-quoted Lean 4 literal.
func xaoLeanStr(s any) any {
	return alCat("\"", xaoLeanEscLoop(s, 0, alLen(s), 0, nil), "\"")
}

// Prepend a string to a list only if not already present (preserving manifest uniqueness).
func xaoAddUniqStr(s string, xs XaoStrList) XaoStrList {
	return xaoAddUniqElem(s, xs)
}

// Collect distinct law names and step rule names referenced in a rewrite step chain.
func xaoCollectStepsRules(steps any, lawsAcc any, stepsAcc any) (any, any) {
	if (steps == nil) {
		return lawsAcc, stepsAcc
	} else {
		st := alHead(steps)
		rname := nth(2, st)
		rs := alStr(rname)
		sacc1 := xaoAddUniqStr(rs, stepsAcc)
		lacc1 := func() any { if alEq(rname, alSym("const-fold")) { return lawsAcc }; return xaoAddUniqStr(rs, lawsAcc) }()
		return xaoCollectStepsRules(alTail(steps), lacc1, sacc1)
	}
}

// Collect used law and step names across a list of structured proof certificates.
func xaoPcertListCollectRules(pcs any, lawsAcc any, stepsAcc any) (any, any) {
	if (pcs == nil) {
		return lawsAcc, stepsAcc
	} else {
		l1, s1 := xaoPcertCollectRules(alHead(pcs), lawsAcc, stepsAcc)
		return xaoPcertListCollectRules(alTail(pcs), l1, s1)
	}
}

// Collect used law and step names from per-binding proof certificates.
func xaoBcertsCollectRules(bcerts any, lawsAcc any, stepsAcc any) (any, any) {
	if (bcerts == nil) {
		return lawsAcc, stepsAcc
	} else {
		bc := alHead(bcerts)
		if (bc == nil) {
			return xaoBcertsCollectRules(alTail(bcerts), lawsAcc, stepsAcc)
		} else {
			l1, s1 := xaoPcertCollectRules(alAt(bc, 3), lawsAcc, stepsAcc)
			return xaoBcertsCollectRules(alTail(bcerts), l1, s1)
		}
	}
}

// Recursively traverse a structured proof certificate (steps, let, let*, app, opaque) to list used rules.
func xaoPcertCollectRules(pc any, lawsAcc any, stepsAcc any) (any, any) {
	if (pc == nil) {
		return lawsAcc, stepsAcc
	} else {
		tag := alAt(pc, 0)
		if alEq(tag, alSym("steps")) {
			return xaoCollectStepsRules(alAt(pc, 1), lawsAcc, stepsAcc)
		} else if (alEq(tag, alSym("let*")) || alEq(tag, alSym("let"))) {
			l1, s1 := xaoBcertsCollectRules(alAt(pc, 1), lawsAcc, stepsAcc)
			return xaoPcertCollectRules(alAt(pc, 2), l1, s1)
		} else if alEq(tag, alSym("app")) {
			l1, s1 := xaoPcertListCollectRules(alAt(pc, 4), lawsAcc, stepsAcc)
			return xaoCollectStepsRules(alAt(pc, 5), l1, s1)
		} else if alEq(tag, alSym("opaque")) {
			return xaoPcertListCollectRules(alAt(pc, 1), lawsAcc, stepsAcc)
		} else {
			return lawsAcc, stepsAcc
		}
	}
}

// Aggregate all law and step names used across every certified defun record for the Lean 4 manifest.
func xaoCollectCrecsRules(crecs any, lawsAcc any, stepsAcc any) (any, any) {
	if (crecs == nil) {
		return reverse(lawsAcc), reverse(stepsAcc)
	} else {
		rec := alHead(crecs)
		l1, s1 := xaoPcertListCollectRules(alAt(rec, 5), lawsAcc, stepsAcc)
		return xaoCollectCrecsRules(alTail(crecs), l1, s1)
	}
}

// Insert the declared built-in law names into a linear lookup map.
func xaoBuiltinLawNamesMapLoop(names XaoSymList, m XaoUniqSymSet) XaoUniqSymSet {
	if (names == nil) {
		return m
	} else {
		return xaoBuiltinLawNamesMapLoop(alTail(names), alPut(m, alHead(names), true))
	}
}

// Build the membership map of kernel-certified built-in law names without recompiling the law suite.
func xaoBuiltinLawNamesMap() XaoSymSet {
	return xaoBuiltinLawNamesMapLoop(xaoBuiltinLawNames(), map[any]any{})
}

// Map each Alien operator supported by AlienOptRules to its arity and Lean 4 evaluator function name.
func xaoCertOpInfo(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("+"):
		return alCons(2, "evalAdd")
	case alSym("-"):
		return alCons(2, "evalSub")
	case alSym("*"):
		return alCons(2, "evalMul")
	case alSym("fx+"):
		return alCons(2, "evalFxAdd")
	case alSym("fx-"):
		return alCons(2, "evalFxSub")
	case alSym("fx*"):
		return alCons(2, "evalFxMul")
	case alSym("fxand"):
		return alCons(2, "evalFxAnd")
	case alSym("fxor"):
		return alCons(2, "evalFxOr")
	case alSym("fxxor"):
		return alCons(2, "evalFxXor")
	case alSym("fxshl"):
		return alCons(2, "evalFxShl")
	case alSym("fxshr"):
		return alCons(2, "evalFxShr")
	case alSym("fx<"):
		return alCons(2, "evalFxLt")
	case alSym("fx>"):
		return alCons(2, "evalFxGt")
	case alSym("fx<="):
		return alCons(2, "evalFxLe")
	case alSym("fx>="):
		return alCons(2, "evalFxGe")
	case alSym("fx="):
		return alCons(2, "evalFxEq")
	case alSym("<"):
		return alCons(2, "evalLt")
	case alSym(">"):
		return alCons(2, "evalGt")
	case alSym("<="):
		return alCons(2, "evalLe")
	case alSym(">="):
		return alCons(2, "evalGe")
	case alSym("="):
		return alCons(2, "evalNumEq")
	case alSym("equal"):
		return alCons(2, "evalEqual")
	case alSym("not"):
		return alCons(1, "evalNot")
	case alSym("null"):
		return alCons(1, "evalNull")
	case alSym("pairp"):
		return alCons(1, "evalPairp")
	case alSym("numberp"):
		return alCons(1, "evalNumberp")
	case alSym("car"):
		return alCons(1, "evalCar")
	case alSym("cdr"):
		return alCons(1, "evalCdr")
	case alSym("reverse"):
		return alCons(1, "evalReverse")
	case alSym("cons"):
		return alCons(2, "evalCons")
	case alSym("append"):
		return alCons(2, "evalAppend")
	case alSym("and"):
		return alCons(2, "evalAnd")
	case alSym("or"):
		return alCons(2, "evalOr")
	case alSym("if"):
		return alCons(3, "evalIf")
	default:
		return nil
	}
}

// Verify that every argument expression lies within the Lean 4 certificateable fragment.
func xaoCertExprListOkP(args any, vmap any, shadow any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xaoCertExprOkP(alHead(args), vmap, shadow)) {
		return xaoCertExprListOkP(alTail(args), vmap, shadow)
	} else {
		return nil
	}
}

// Validate let/let* bindings for Lean 4 certificate emission while updating bound-variable and shadow maps.
func xaoCertLetBindsOkP(binds any, vmap any, shadow any, seqP any, vmapOut any, shadowOut any) (any, any, any) {
	if (binds == nil) {
		return true, vmapOut, shadowOut
	} else {
		b := alHead(binds)
		if (!(pairp(b) && alTruthy(xaoListLenEq(b, 2)))) {
			return nil, vmapOut, shadowOut
		} else {
			vs := xaoBindVarSym(b)
			if ((vs == nil) ||
				alEq(vs, alSym("__xa_nil_sym")) ||
				(!(alTruthy(xaoCertExprOkP(alHead(alTail(b)), vmap, shadow))))) {
				return nil, vmapOut, shadowOut
			} else {
				vm1 := alPut(vmapOut, vs, true)
				sh1 := alPut(shadowOut, vs, true)
				if alTruthy(seqP) {
					return xaoCertLetBindsOkP(alTail(binds), vm1, sh1, true, vm1, sh1)
				} else {
					return xaoCertLetBindsOkP(alTail(binds), vmap, shadow, nil, vm1, sh1)
				}
			}
		}
	}
}

// Check whether an expression can be faithfully translated into AlienOptRules Lean 4 terms.
func xaoCertExprOkP(expr any, vmap any, shadow any) any {
	if (expr == nil) {
		return (!(alHas(shadow, alSym("__xa_nil_sym"))))
	} else if alEq(expr, true) {
		return (!(alHas(shadow, true)))
	} else if alTruthy(xaoIntLitP(expr)) {
		return true
	} else if symbolp(expr) {
		return alHas(vmap, expr)
	} else if (!(pairp(expr) && alTruthy(xaoProperListP(expr)) && symbolp(alHead(expr)))) {
		return nil
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*"))) &&
			alTruthy(xaoListLenEq(expr, 3)) &&
			alTruthy(xaoProperListP(alHead(alTail(expr))))) {
			ok, vm2, sh2 := xaoCertLetBindsOkP(alHead(alTail(expr)), vmap, shadow, alEq(hd, alSym("let*")), vmap, shadow)
			return alAnd(ok, func() any { return xaoCertExprOkP(nth(2, expr), vm2, sh2) })
		} else if alHas(shadow, hd) {
			return nil
		} else if alEq(hd, alSym("list")) {
			return xaoCertExprListOkP(args, vmap, shadow)
		} else {
			info := xaoCertOpInfo(hd)
			return alAnd(
				(!(info == nil)),
				func() any {
					return alAnd(
						xaoListLenEq(args, alHead(info)),
						func() any {
							return xaoCertExprListOkP(args, vmap, shadow)
						},
					)
				},
			)
		}
	}
}

// Check that a single Lean certificate rewrite step replays cleanly at root or via valid single-argument congruence under `tctx`.
// local
func xaoCertOneStepReplaysP(sfrom any, sto any, srule any, sdir any, vmap any, shadow any, intVars any, lawMap any, tctx any) bool {
	vshadow := xaoShadowAddSyms(mapKeys(vmap), shadow)
	if alEqual(sfrom, sto) {
		return true
	} else if ((!(lawMap == nil)) &&
		alTruthy(xaoVerifyRootStepKCtx(
			sfrom,
			sto,
			srule,
			sdir,
			lawMap,
			nil,
			vshadow,
			intVars,
			alSym("untyped"),
			tctx,
		))) {
		return true
	} else if (!(pairp(sfrom) &&
		pairp(sto) &&
		symbolp(alHead(sfrom)) &&
		alEq(alHead(sfrom), alHead(sto)) &&
		alTruthy(xaoProperListP(alTail(sfrom))) &&
		alTruthy(xaoProperListP(alTail(sto))) &&
		(xaoProperListLen(alTail(sfrom)) == xaoProperListLen(alTail(sto))))) {
		return nil
	} else {
		a1 := alTail(sfrom)
		a2 := alTail(sto)
		sdiff := xaoFindSingleDiffLoop(a1, a2, nil)
		if (sdiff == nil) {
			return nil
		} else {
			didx := xaoFindDiffIdxLoop(a1, a2, 0)
			if (didx < 0) {
				return nil
			} else {
				return xaoCertOneStepReplaysP(
					nth(didx, a1),
					nth(didx, a2),
					srule,
					sdir,
					vmap,
					vshadow,
					intVars,
					lawMap,
					tctx,
				)
			}
		}
	}
}

// Verify that every step in a proof chain uses only built-in/const-fold rules, certificateable terms, and replays under `tctx`.
// local
func xaoCertStepsOkPCtx(steps any, vmap any, shadow any, intVars any, lawMap any, bmap any, tctx any) any {
	if (steps == nil) {
		return true
	} else {
		st := alHead(steps)
		sfrom := nth(0, st)
		sto := nth(1, st)
		srule := nth(2, st)
		sdir := nth(3, st)
		if ((alEq(srule, alSym("const-fold")) || alHas(bmap, srule)) &&
			alTruthy(xaoCertExprOkP(sfrom, vmap, shadow)) &&
			alTruthy(xaoCertExprOkP(sto, vmap, shadow)) &&
			((lawMap == nil) ||
				alTruthy(xaoCertOneStepReplaysP(sfrom, sto, srule, sdir, vmap, shadow, intVars, lawMap, tctx)))) {
			return xaoCertStepsOkPCtx(alTail(steps), vmap, shadow, intVars, lawMap, bmap, tctx)
		} else {
			return nil
		}
	}
}

// Verify per-argument proof certificates for a bottom-up optimized operator application under `tctx`.
// local
func xaoCertArgPcertsOkPCtx(origs any, opts any, pcs any, vmap any, shadow any, intVars any, lawMap any, bmap any, tctx any) any {
	if ((origs == nil) && (opts == nil) && (pcs == nil)) {
		return true
	} else if ((origs == nil) || (opts == nil) || (pcs == nil)) {
		return nil
	} else {
		if alTruthy(xaoCertPcertOkPCtx(
			alHead(origs),
			alHead(opts),
			alHead(pcs),
			vmap,
			shadow,
			intVars,
			lawMap,
			bmap,
			tctx,
		)) {
			return xaoCertArgPcertsOkPCtx(
				alTail(origs),
				alTail(opts),
				alTail(pcs),
				vmap,
				shadow,
				intVars,
				lawMap,
				bmap,
				tctx,
			)
		} else {
			return nil
		}
	}
}

// Verify binding RHS proof certificates for a let or let* form under `tctx`, tracking `int-vars` for step replay.
// local
func xaoCertBcertsOkPCtx(bcerts any, vmap any, shadow any, evalIv any, seqP any, vmapOut any, shadowOut any, ivOut any, lawMap any, bmap any, tctx any) (any, any, any, any) {
	if (bcerts == nil) {
		return true, vmapOut, shadowOut, ivOut
	} else {
		bc := alHead(bcerts)
		if (bc == nil) {
			return nil, vmapOut, shadowOut, ivOut
		} else {
			vs := alAt(bc, 0)
			ro := alAt(bc, 1)
			rn := alAt(bc, 2)
			rp := alAt(bc, 3)
			if ((vs == nil) ||
				alEq(vs, alSym("__xa_nil_sym")) ||
				(!(alTruthy(xaoCertPcertOkPCtx(ro, rn, rp, vmap, shadow, evalIv, lawMap, bmap, tctx))))) {
				return nil, vmapOut, shadowOut, ivOut
			} else {
				vm1 := alPut(vmapOut, vs, true)
				sh1 := alPut(shadowOut, vs, true)
				blhs := alVecGetOr(bc, 4, vs)
				iv1 := func() any {
					if (evalIv == nil) {
						return ivOut
					} else if alTruthy(seqP) {
						return xaoBindUpdateIntvarsCtx([]any{blhs, rn}, shadow, evalIv, tctx)
					} else {
						return xaoBindUpdateIntvarsIntoCtx([]any{blhs, rn}, shadow, evalIv, ivOut, tctx)
					}
				}()
				if alTruthy(seqP) {
					return xaoCertBcertsOkPCtx(alTail(bcerts), vm1, sh1, iv1, true, vm1, sh1, iv1, lawMap, bmap, tctx)
				} else {
					return xaoCertBcertsOkPCtx(
						alTail(bcerts),
						vmap,
						shadow,
						evalIv,
						nil,
						vm1,
						sh1,
						iv1,
						lawMap,
						bmap,
						tctx,
					)
				}
			}
		}
	}
}

// Decide whether a structured proof certificate can be emitted as a complete sorry-free Lean 4 proof under `tctx`.
// local
func xaoCertPcertOkPCtx(orig any, opt any, pcert any, vmap any, shadow any, intVars any, lawMap any, bmap any, tctx any) any {
	if (pcert == nil) {
		return alAnd(alEqual(orig, opt), func() any { return xaoCertExprOkP(orig, vmap, shadow) })
	} else {
		tag := alAt(pcert, 0)
		if alEq(tag, alSym("steps")) {
			return alAnd(
				xaoCertExprOkP(orig, vmap, shadow),
				func() any {
					return alAnd(
						xaoCertExprOkP(opt, vmap, shadow),
						func() any {
							return xaoCertStepsOkPCtx(alAt(pcert, 1), vmap, shadow, intVars, lawMap, bmap, tctx)
						},
					)
				},
			)
		} else if (alEq(tag, alSym("let*")) || alEq(tag, alSym("let"))) {
			return alAnd(
				pairp(orig),
				func() any {
					return alAnd(
						pairp(opt),
						func() any {
							return alAnd(
								xaoListLenEq(orig, 3),
								func() any {
									return alAnd(
										xaoListLenEq(opt, 3),
										func() any {
											return func() any {
												ok, vm2, sh2, iv2 := xaoCertBcertsOkPCtx(
												alAt(pcert, 1),
												vmap,
												shadow,
												intVars,
												alEq(tag, alSym("let*")),
												vmap,
												shadow,
												intVars,
												lawMap,
												bmap,
												tctx,
											)
												return alAnd(
													ok,
													func() any {
														return xaoCertPcertOkPCtx(nth(2, orig), nth(2, opt), alAt(pcert, 2), vm2, sh2, iv2, lawMap, bmap, tctx)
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
		} else if alEq(tag, alSym("app")) {
			return alAnd(
				xaoCertExprOkP(orig, vmap, shadow),
				func() any {
					return alAnd(
						xaoCertExprOkP(opt, vmap, shadow),
						func() any {
							return alAnd(
								xaoCertArgPcertsOkPCtx(
									alAt(pcert, 2),
									alAt(pcert, 3),
									alAt(pcert, 4),
									vmap,
									shadow,
									intVars,
									lawMap,
									bmap,
									tctx,
								),
								func() any {
									return xaoCertStepsOkPCtx(alAt(pcert, 5), vmap, shadow, intVars, lawMap, bmap, tctx)
								},
							)
						},
					)
				},
			)
		} else {
			return nil
		}
	}
}

// Return true if an inferred Lean 4 semantic predicate guarantees trap-free totality.
func xaoPredIsTotalP(pk any) any {
	return (alEq(pk, alSym("tfix")) ||
		alEq(pk, alSym("tint")) ||
		alEq(pk, alSym("tlist")) ||
		alEq(pk, alSym("total")))
}

// Return true if an inferred Lean 4 semantic predicate guarantees an integer result when ok.
func xaoPredIsIntP(pk any) any {
	return (alEq(pk, alSym("tfix")) ||
		alEq(pk, alSym("tint")) ||
		alEq(pk, alSym("fix")) ||
		alEq(pk, alSym("int")))
}

// Return true if an inferred Lean 4 semantic predicate guarantees a total integer result.
func xaoPredIsTintP(pk any) any {
	return (alEq(pk, alSym("tfix")) || alEq(pk, alSym("tint")))
}

// Return true if an inferred Lean 4 semantic predicate guarantees a 61-bit fixnum result when ok.
func xaoPredIsFixP(pk any) any {
	return (alEq(pk, alSym("tfix")) || alEq(pk, alSym("fix")))
}

// Return true if an inferred Lean 4 semantic predicate guarantees a list result when ok.
func xaoPredIsListP(pk any) any {
	return (alEq(pk, alSym("tlist")) || alEq(pk, alSym("list")))
}

// Join two branch predicates across an if-expression, preserving totality only when condition and both branches are total.
func xaoPredJoin(p1 any, p2 any, cTotal any) any {
	if (alTruthy(cTotal) && alEq(p1, alSym("tfix")) && alEq(p2, alSym("tfix"))) {
		return alSym("tfix")
	} else if (alTruthy(xaoPredIsFixP(p1)) && alTruthy(xaoPredIsFixP(p2))) {
		return alSym("fix")
	} else if (alTruthy(cTotal) && alTruthy(xaoPredIsTintP(p1)) && alTruthy(xaoPredIsTintP(p2))) {
		return alSym("tint")
	} else if (alTruthy(xaoPredIsIntP(p1)) && alTruthy(xaoPredIsIntP(p2))) {
		return alSym("int")
	} else if (alTruthy(cTotal) && alEq(p1, alSym("tlist")) && alEq(p2, alSym("tlist"))) {
		return alSym("tlist")
	} else if (alTruthy(xaoPredIsListP(p1)) && alTruthy(xaoPredIsListP(p2))) {
		return alSym("list")
	} else if (alTruthy(cTotal) && alTruthy(xaoPredIsTotalP(p1)) && alTruthy(xaoPredIsTotalP(p2))) {
		return alSym("total")
	} else {
		return nil
	}
}

// Check that every argument expression infers a total Lean 4 semantic predicate.
func xaoCertAllTotalP(args any, pmap any, shadow any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xaoPredIsTotalP(xaoCertInferPred(alHead(args), pmap, shadow))) {
		return xaoCertAllTotalP(alTail(args), pmap, shadow)
	} else {
		return nil
	}
}

// Infer the strongest AlienOptRules result predicate (tfix/fix/tint/int/tlist/list/total) for let-binding proof hygiene.
func xaoCertInferPred(expr any, pmap XaoSymAnyMap, shadow XaoShadowSet) any {
	if (expr == nil) {
		if alHas(shadow, alSym("__xa_nil_sym")) {
			return nil
		} else {
			return alSym("tlist")
		}
	} else if alEq(expr, true) {
		if alHas(shadow, true) {
			return nil
		} else {
			return alSym("total")
		}
	} else if alTruthy(xaoIntLitP(expr)) {
		if alTruthy(xaoFixnumFits(expr)) {
			return alSym("tfix")
		} else {
			return alSym("tint")
		}
	} else if symbolp(expr) {
		return alMapGetOr(pmap, expr, nil)
	} else if (!(pairp(expr) && alTruthy(xaoProperListP(expr)) && symbolp(alHead(expr)))) {
		return nil
	} else {
		op := alHead(expr)
		args := alTail(expr)
		if alHas(shadow, op) {
			return nil
		} else if alTruthy(xaoFixOpP(op)) {
			if alTruthy(xaoListLenEq(args, 2)) {
				if (alEq(xaoCertInferPred(nth(0, args), pmap, shadow), alSym("tfix")) &&
					alEq(xaoCertInferPred(nth(1, args), pmap, shadow), alSym("tfix"))) {
					return alSym("tfix")
				} else {
					return alSym("fix")
				}
			} else {
				return nil
			}
		} else if (alEq(op, alSym("+")) || alEq(op, alSym("-")) || alEq(op, alSym("*"))) {
			if alTruthy(xaoListLenEq(args, 2)) {
				p0 := xaoCertInferPred(nth(0, args), pmap, shadow)
				p1 := xaoCertInferPred(nth(1, args), pmap, shadow)
				if (alTruthy(xaoPredIsTintP(p0)) && alTruthy(xaoPredIsTintP(p1))) {
					return alSym("tint")
				} else if (alTruthy(xaoPredIsIntP(p0)) && alTruthy(xaoPredIsIntP(p1))) {
					return alSym("int")
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if alEq(op, alSym("list")) {
			if alTruthy(xaoCertAllTotalP(args, pmap, shadow)) {
				return alSym("tlist")
			} else {
				return alSym("list")
			}
		} else if (alEq(op, alSym("cons")) && alTruthy(xaoListLenEq(args, 2))) {
			pa := xaoCertInferPred(nth(0, args), pmap, shadow)
			pd := xaoCertInferPred(nth(1, args), pmap, shadow)
			if (alTruthy(xaoPredIsTotalP(pa)) && alEq(pd, alSym("tlist"))) {
				return alSym("tlist")
			} else if alTruthy(xaoPredIsListP(pd)) {
				return alSym("list")
			} else if (alTruthy(xaoPredIsTotalP(pa)) && alTruthy(xaoPredIsTotalP(pd))) {
				return alSym("total")
			} else {
				return nil
			}
		} else if (alEq(op, alSym("reverse")) && alTruthy(xaoListLenEq(args, 1))) {
			if alTruthy(xaoPredIsTotalP(xaoCertInferPred(nth(0, args), pmap, shadow))) {
				return alSym("tlist")
			} else {
				return alSym("list")
			}
		} else if (alEq(op, alSym("append")) && alTruthy(xaoListLenEq(args, 2))) {
			pa := xaoCertInferPred(nth(0, args), pmap, shadow)
			pb := xaoCertInferPred(nth(1, args), pmap, shadow)
			if (alTruthy(xaoPredIsTotalP(pa)) && alEq(pb, alSym("tlist"))) {
				return alSym("tlist")
			} else if alTruthy(xaoPredIsListP(pb)) {
				return alSym("list")
			} else if (alTruthy(xaoPredIsTotalP(pa)) && alTruthy(xaoPredIsTotalP(pb))) {
				return alSym("total")
			} else {
				return nil
			}
		} else if (alEq(op, alSym("if")) && alTruthy(xaoListLenEq(args, 3))) {
			return xaoPredJoin(
				xaoCertInferPred(nth(1, args), pmap, shadow),
				xaoCertInferPred(nth(2, args), pmap, shadow),
				xaoPredIsTotalP(xaoCertInferPred(nth(0, args), pmap, shadow)),
			)
		} else if ((alEq(op, alSym("not")) ||
				alEq(op, alSym("null")) ||
				alEq(op, alSym("pairp")) ||
				alEq(op, alSym("numberp"))) &&
			alTruthy(xaoListLenEq(args, 1))) {
			if alTruthy(xaoPredIsTotalP(xaoCertInferPred(nth(0, args), pmap, shadow))) {
				return alSym("total")
			} else {
				return nil
			}
		} else if ((alEq(op, alSym("and")) || alEq(op, alSym("or")) || alEq(op, alSym("equal"))) &&
			alTruthy(xaoListLenEq(args, 2))) {
			if (alTruthy(xaoPredIsTotalP(xaoCertInferPred(nth(0, args), pmap, shadow))) &&
				alTruthy(xaoPredIsTotalP(xaoCertInferPred(nth(1, args), pmap, shadow)))) {
				return alSym("total")
			} else {
				return nil
			}
		} else if (alTruthy(xaoTotalCmpFixOpP(op)) && alTruthy(xaoListLenEq(args, 2))) {
			if (alEq(xaoCertInferPred(nth(0, args), pmap, shadow), alSym("tfix")) &&
				alEq(xaoCertInferPred(nth(1, args), pmap, shadow), alSym("tfix"))) {
				return alSym("total")
			} else {
				return nil
			}
		} else if (alTruthy(xaoTotalCmpIntOpP(op)) && alTruthy(xaoListLenEq(args, 2))) {
			if (alTruthy(xaoPredIsTintP(xaoCertInferPred(nth(0, args), pmap, shadow))) &&
				alTruthy(xaoPredIsTintP(xaoCertInferPred(nth(1, args), pmap, shadow)))) {
				return alSym("total")
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Map an internal semantic predicate tag to its Lean 4 predicate name in AlienOptRules.
func xaoCertPredLeanName(pk any) any {
	__xar_case_k := pk
	switch __xar_case_k {
	case alSym("tfix"):
		return "isTotalFixRes"
	case alSym("fix"):
		return "isFixRes"
	case alSym("tint"):
		return "isTotalIntRes"
	case alSym("int"):
		return "isIntRes"
	case alSym("tlist"):
		return "isTotalListRes"
	case alSym("list"):
		return "isListRes"
	case alSym("total"):
		return "isTotalRes"
	default:
		return nil
	}
}

// Emit Lean 4 AlienOptRules evaluation terms for a list of call arguments.
func xaoEmitCertArgs(args []any, vmap XaoSymStrMap, ctr int64, acc XaoStrList) (XaoStrList, int64) {
	if (args == nil) {
		return reverse(acc), ctr
	} else {
		s, c1 := xaoEmitCertExpr(alHead(args), vmap, ctr)
		return xaoEmitCertArgs(alTail(args), vmap, c1, alCons(s, acc))
	}
}

// Emit nested evalCons / (.ok .nil) Lean 4 terms for a (list ...) expression.
func xaoEmitCertListElems(elems []any, vmap XaoSymStrMap, ctr int64) (string, int64) {
	if (elems == nil) {
		return "(.ok .nil)", ctr
	} else {
		sh, c1 := xaoEmitCertExpr(alHead(elems), vmap, ctr)
		st, c2 := xaoEmitCertListElems(alTail(elems), vmap, c1)
		return alCat("(evalCons ", sh, " ", st, ")"), c2
	}
}

// Emit nested evalLet Lean 4 terms for sequential let* bindings with fresh _lv_ binders.
func xaoEmitCertLetstar(binds []any, body any, vmap XaoSymStrMap, ctr int64) (string, int64) {
	if (binds == nil) {
		return xaoEmitCertExpr(body, vmap, ctr)
	} else {
		b := alHead(binds)
		vs := xaoBindVarSym(b)
		lid := alCat("_lv_", alStr(ctr))
		rs, c1 := xaoEmitCertExpr(alHead(alTail(b)), vmap, alWrap((ctr + 1)))
		bs, c2 := xaoEmitCertLetstar(alTail(binds), body, alPut(vmap, vs, alCat("(.ok ", lid, ")")), c1)
		return alCat("(evalLet ", rs, " (fun ", lid, " => ", bs, "))"), c2
	}
}

// Emit nested evalLet Lean 4 terms for parallel let bindings evaluating all RHSes in the outer env.
func xaoEmitCertLet(binds []any, body any, evalVmap XaoSymStrMap, bodyVmap XaoSymStrMap, ctr int64) (string, int64) {
	if (binds == nil) {
		return xaoEmitCertExpr(body, bodyVmap, ctr)
	} else {
		b := alHead(binds)
		vs := xaoBindVarSym(b)
		lid := alCat("_lv_", alStr(ctr))
		rs, c1 := xaoEmitCertExpr(alHead(alTail(b)), evalVmap, alWrap((ctr + 1)))
		bs, c2 := xaoEmitCertLet(alTail(binds), body, evalVmap, alPut(bodyVmap, vs, alCat("(.ok ", lid, ")")), c1)
		return alCat("(evalLet ", rs, " (fun ", lid, " => ", bs, "))"), c2
	}
}

// Translate a certificateable Alien expression into its AlienOptRules Lean 4 evaluation term.
func xaoEmitCertExpr(expr any, vmap XaoSymStrMap, ctr int64) (string, int64) {
	if (expr == nil) {
		return "(.ok .nil)", ctr
	} else if alEq(expr, true) {
		return "(.ok .tVal)", ctr
	} else if alTruthy(xaoIntLitP(expr)) {
		if alTruthy(xaoFixnumFits(expr)) {
			return alCat("(.ok (ofFix ", xaoLeanInt(expr), "))"), ctr
		} else {
			return alCat("(.ok (ofInt ", xaoLeanInt(expr), "))"), ctr
		}
	} else if symbolp(expr) {
		return alGet(vmap, expr), ctr
	} else if pairp(expr) {
		hd := alHead(expr)
		args := alTail(expr)
		if alEq(hd, alSym("let*")) {
			return xaoEmitCertLetstar(alHead(args), alHead(alTail(args)), vmap, ctr)
		} else if alEq(hd, alSym("let")) {
			return xaoEmitCertLet(alHead(args), alHead(alTail(args)), vmap, vmap, ctr)
		} else if alEq(hd, alSym("list")) {
			return xaoEmitCertListElems(args, vmap, ctr)
		} else {
			info := xaoCertOpInfo(hd)
			astrs, c1 := xaoEmitCertArgs(args, vmap, ctr, nil)
			return alCat("(", alTail(info), " ", xaoJoin(astrs, " "), ")"), c1
		}
	} else {
		return "(.ok .nil)", ctr
	}
}

// Emit the Lean 4 tactic proving one root rewrite step (decide for const-fold, or apply law_*_sound).
func xaoEmitCertRootStep(srule AlSym, sdir AlSym, lawMap XaoLawMap) string {
	if alEq(srule, alSym("const-fold")) {
		return "decide"
	} else {
		law := alGet(lawMap, srule)
		thm := alCat("law_", xaoLeanLawIdent(srule), "_sound")
		reqs := func() any { if alEq(sdir, alSym("bwd")) { return xaoLawBwdReqs(law) }; return xaoLawFwdReqs(law) }()
		pfx := func() any { if alEq(sdir, alSym("bwd")) { return "symm; apply " }; return "apply " }()
		if (reqs == nil) {
			return alCat(pfx, thm)
		} else {
			return alCat(pfx, thm, " <;> opt_guard")
		}
	}
}

// Return the 0-based index of the first differing element between two lists, or -1 if identical.
func xaoFindDiffIdxLoop[A any](xs []A, ys []A, idx int64) int64 {
	if ((xs == nil) || (ys == nil)) {
		return -1
	} else if alEqual(alHead(xs), alHead(ys)) {
		return xaoFindDiffIdxLoop(alTail(xs), alTail(ys), alWrap((idx + 1)))
	} else {
		return idx
	}
}

// Emit Lean 4 call arguments with a single argument slot replaced by a congruence hole variable.
func xaoEmitCertArgsWithHole(args any, idx any, cur any, holeStr any, vmap any, ctr any, acc any) any {
	if (args == nil) {
		return alValues(reverse(acc), ctr)
	} else if (cur == idx) {
		return xaoEmitCertArgsWithHole(
			alTail(args),
			idx,
			alWrap((cur + 1)),
			holeStr,
			vmap,
			ctr,
			alCons(holeStr, acc),
		)
	} else {
		s, c1 := xaoEmitCertExpr(alHead(args), vmap, ctr)
		return xaoEmitCertArgsWithHole(alTail(args), idx, alWrap((cur + 1)), holeStr, vmap, c1, alCons(s, acc))
	}
}

// Emit nested evalCons Lean 4 terms with one list element replaced by a congruence hole variable.
func xaoEmitCertListWithHole(args any, idx any, cur any, holeStr any, vmap any, ctr any) any {
	if (args == nil) {
		return alValues("(.ok .nil)", ctr)
	} else if (cur == idx) {
		st, c1 := xaoEmitCertListWithHole(alTail(args), idx, alWrap((cur + 1)), holeStr, vmap, ctr)
		return alValues(alCat("(evalCons ", holeStr, " ", st, ")"), c1)
	} else {
		sh, c1 := xaoEmitCertExpr(alHead(args), vmap, ctr)
		st, c2 := xaoEmitCertListWithHole(alTail(args), idx, alWrap((cur + 1)), holeStr, vmap, c1)
		return alValues(alCat("(evalCons ", sh, " ", st, ")"), c2)
	}
}

// Emit the single-hole Lean 4 context lambda body for congrArg congruence lifting.
func xaoEmitCertCtxHole(op any, args any, idx any, vmap any, ctr any) (any, any) {
	if alEq(op, alSym("list")) {
		return xaoEmitCertListWithHole(args, idx, 0, "_xa_hole", vmap, ctr)
	} else {
		info := xaoCertOpInfo(op)
		astrs, c1 := xaoEmitCertArgsWithHole(args, idx, 0, "_xa_hole", vmap, ctr, nil)
		return alCat("(", alTail(info), " ", xaoJoin(astrs, " "), ")"), c1
	}
}

// Emit a Lean 4 tactic proof for one equational rewrite step under `tctx`, wrapping single-arg nested edits in congrArg.
// local
func xaoEmitCertOneStepCtx(sfrom any, sto any, srule any, sdir any, vmap any, shadow any, intVars any, lawMap any, tctx any, ctr any) any {
	vshadow := xaoShadowAddSyms(mapKeys(vmap), shadow)
	if alEqual(sfrom, sto) {
		return alValues("rfl", ctr)
	} else if alTruthy(xaoVerifyRootStepKCtx(
		sfrom,
		sto,
		srule,
		sdir,
		lawMap,
		nil,
		vshadow,
		intVars,
		alSym("untyped"),
		tctx,
	)) {
		return alValues(xaoEmitCertRootStep(srule, sdir, lawMap), ctr)
	} else if (!(pairp(sfrom) && pairp(sto) && symbolp(alHead(sfrom)) && alEq(alHead(sfrom), alHead(sto)))) {
		return alValues("rfl", ctr)
	} else {
		op := alHead(sfrom)
		a1 := alTail(sfrom)
		a2 := alTail(sto)
		didx := xaoFindDiffIdxLoop(a1, a2, 0)
		if (didx < 0) {
			return alValues("rfl", ctr)
		} else {
			ctxS, c1 := xaoEmitCertCtxHole(op, a1, didx, vmap, ctr)
			subT, c2 := xaoEmitCertOneStepCtx(
	nth(didx, a1),
	nth(didx, a2),
	srule,
	sdir,
	vmap,
	vshadow,
	intVars,
	lawMap,
	tctx,
	c1,
)
			return alValues(alCat("exact congrArg (fun _xa_hole => ", ctxS, ") (by ", subT, ")"), c2)
		}
	}
}

// Accumulate Eq.trans prefixes in order under `tctx`, sharing one closing parenthesis per preceding step.
// local
func xaoEmitCertStepChainLoopCtx(steps any, vmap any, shadow any, intVars any, lawMap any, tctx any, ctr any, prefix XaoStrList, suffix XaoStrList) (any, any) {
	st := alHead(steps)
	from := alHead(st)
	to_2 := alHead(alTail(st))
	rule := alHead(alTail(alTail(st)))
	dir := alHead(alTail(alTail(alTail(st))))
	if (alTail(steps) == nil) {
		last, c1 := xaoEmitCertOneStepCtx(from, to_2, rule, dir, vmap, shadow, intVars, lawMap, tctx, ctr)
		return func() any { if (prefix == nil) { return last }; return bytesConcat(xaoRevAppend(prefix, alCons(last, suffix))) }(), c1
	} else {
		midS, c1 := xaoEmitCertExpr(to_2, vmap, ctr)
		proof, c2 := xaoEmitCertOneStepCtx(from, to_2, rule, dir, vmap, shadow, intVars, lawMap, tctx, c1)
		return xaoEmitCertStepChainLoopCtx(
			alTail(steps),
			vmap,
			shadow,
			intVars,
			lawMap,
			tctx,
			c2,
			alCons(") (by ", alCons(proof, alCons(") (by ", alCons(midS, alCons("exact Eq.trans (b := ", prefix))))),
			alCons(")", suffix),
		)
	}
}

// Chain Lean rewrite steps in one pass under `tctx` without repeatedly copying the remaining proof string.
// local
func xaoEmitCertStepChainCtx(steps any, vmap any, shadow any, intVars any, lawMap any, tctx any, ctr any) (any, any) {
	if (steps == nil) {
		return "rfl", ctr
	} else {
		return xaoEmitCertStepChainLoopCtx(steps, vmap, shadow, intVars, lawMap, tctx, ctr, nil, nil)
	}
}

// Replace the nth element of a list (used to step arguments one by one during app congruence proof emission).
func xaoReplaceNthLoop[A any](xs []A, idx int64, val A, cur int64, acc []A) []A {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaoReplaceNthLoop(
			alTail(xs),
			idx,
			val,
			alWrap((cur + 1)),
			alCons(func() any { if (cur == idx) { return val }; return alHead(xs) }(), acc),
		)
	}
}

// Emit sequential congrArg + Eq.trans proofs under `tctx` for optimized call arguments followed by outer e-graph steps.
// local
func xaoEmitCertAppArgsCtx(op any, curArgs any, argOpts any, argPcs any, idx any, vmap any, pmap any, shadow any, intVars any, lawMap any, outerSteps any, tctx any, ctr any) (any, any) {
	if (argPcs == nil) {
		if (outerSteps == nil) {
			return "rfl", ctr
		} else {
			return xaoEmitCertStepChainCtx(outerSteps, vmap, shadow, intVars, lawMap, tctx, ctr)
		}
	} else {
		aOld := nth(idx, curArgs)
		aNew := alHead(argOpts)
		apc := alHead(argPcs)
		if alEqual(aOld, aNew) {
			return xaoEmitCertAppArgsCtx(
				op,
				curArgs,
				alTail(argOpts),
				alTail(argPcs),
				alWrap((idx + 1)),
				vmap,
				pmap,
				shadow,
				intVars,
				lawMap,
				outerSteps,
				tctx,
				ctr,
			)
		} else {
			nextArgs := xaoReplaceNthLoop(curArgs, idx, aNew, 0, nil)
			ctxS, c1 := xaoEmitCertCtxHole(op, curArgs, idx, vmap, ctr)
			subT, c2 := xaoEmitCertProofCtx(aOld, aNew, apc, vmap, pmap, shadow, intVars, lawMap, tctx, c1)
			stepT := alCat("exact congrArg (fun _xa_hole => ", ctxS, ") (by ", subT, ")")
			restT, c3 := xaoEmitCertAppArgsCtx(
	op,
	nextArgs,
	alTail(argOpts),
	alTail(argPcs),
	alWrap((idx + 1)),
	vmap,
	pmap,
	shadow,
	intVars,
	lawMap,
	outerSteps,
	tctx,
	c2,
)
			if alEqual(restT, "rfl") {
				return stepT, c3
			} else {
				midS, c4 := xaoEmitCertExpr(alCons(op, nextArgs), vmap, c3)
				return alCat("exact Eq.trans (b := ", midS, ") (by ", stepT, ") (by ", restT, ")"), c4
			}
		}
	}
}

// Unconditional AlienOptRules closure lemma for a partial fix (fx ops) or int (generic + - *) predicate, or nil.
func xaoCertClosureLemma(pk any, op any) any {
	if alEq(pk, alSym("fix")) {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("fx+"):
			return "isFixRes_evalFxAdd"
		case alSym("fx-"):
			return "isFixRes_evalFxSub"
		case alSym("fx*"):
			return "isFixRes_evalFxMul"
		case alSym("fxand"):
			return "isFixRes_evalFxAnd"
		case alSym("fxor"):
			return "isFixRes_evalFxOr"
		case alSym("fxxor"):
			return "isFixRes_evalFxXor"
		case alSym("fxshl"):
			return "isFixRes_evalFxShl"
		case alSym("fxshr"):
			return "isFixRes_evalFxShr"
		default:
			return nil
		}
	} else if alEq(pk, alSym("int")) {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("+"):
			return "isIntRes_evalAdd"
		case alSym("-"):
			return "isIntRes_evalSub"
		case alSym("*"):
			return "isIntRes_evalMul"
		default:
			return nil
		}
	} else {
		return nil
	}
}

// Tactic proving a let binding's predicate on its optimized RHS: a partial fix/int predicate of a binary fx or generic
// op uses its unconditional closure lemma directly (opt_guard's depth-first search can time out there).
func xaoCertLetGuardTactic(pk any, rn any, shadow any) string {
	lem := func() any {
		if (pairp(rn) &&
			symbolp(alHead(rn)) &&
			alTruthy(xaoListLenEq(rn, 3)) &&
			(!(alHas(shadow, alHead(rn))))) {
			return xaoCertClosureLemma(pk, alHead(rn))
		} else {
			return nil
		}
	}()
	if (lem == nil) {
		return "opt_guard"
	} else {
		return alCat("exact ", lem, " _ _")
	}
}

// Promote a binding RHS predicate to its total counterpart inside evalLet_congr_pred once evaluation succeeds.
func xaoCertPromoteLetPred(pk any) any {
	__xar_case_k := pk
	switch __xar_case_k {
	case alSym("tfix"):
		return alSym("tfix")
	case alSym("fix"):
		return alSym("tfix")
	case alSym("tint"):
		return alSym("tint")
	case alSym("int"):
		return alSym("tint")
	case alSym("tlist"):
		return alSym("tlist")
	case alSym("list"):
		return alSym("tlist")
	default:
		return alSym("total")
	}
}

// Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a sequential let* expression under `tctx`.
// local
func xaoEmitCertLetstarProofCtx(bcerts any, origBody any, optBody any, bodyPc any, vmap any, pmap any, shadow any, intVars any, lawMap any, tctx any, ctr any) (any, any) {
	if (bcerts == nil) {
		return xaoEmitCertProofCtx(origBody, optBody, bodyPc, vmap, pmap, shadow, intVars, lawMap, tctx, ctr)
	} else {
		bc := alHead(bcerts)
		vs := alAt(bc, 0)
		ro := alAt(bc, 1)
		rn := alAt(bc, 2)
		rp := alAt(bc, 3)
		lid := alCat("_lv_", alStr(ctr))
		hid := alCat("_hlv_", alStr(ctr))
		rhsT, c1 := xaoEmitCertProofCtx(ro, rn, rp, vmap, pmap, shadow, intVars, lawMap, tctx, alWrap((ctr + 1)))
		pk := xaoCertInferPred(rn, pmap, shadow)
		pname := xaoCertPredLeanName(pk)
		vm1 := alPut(vmap, vs, alCat("(.ok ", lid, ")"))
		pm1 := alPut(pmap, vs, xaoCertPromoteLetPred(pk))
		sh1 := alPut(shadow, vs, true)
		blhs := alVecGetOr(bc, 4, vs)
		iv1 := xaoBindUpdateIntvarsCtx([]any{blhs, rn}, shadow, intVars, tctx)
		restT, c2 := xaoEmitCertLetstarProofCtx(
	alTail(bcerts),
	origBody,
	optBody,
	bodyPc,
	vm1,
	pm1,
	sh1,
	iv1,
	lawMap,
	tctx,
	c1,
)
		if (!(pname == nil)) {
			return alCat("exact evalLet_congr_pred (P := ", pname, ") (by ", rhsT, ") (by ", xaoCertLetGuardTactic(pk, rn, shadow), ") (fun ", lid, " ", hid, " => by ", restT, ")"), c2
		} else {
			return alCat("exact evalLet_congr (by ", rhsT, ") (fun ", lid, " => by ", restT, ")"), c2
		}
	}
}

// Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a parallel let expression under `tctx`.
// local
func xaoEmitCertLetProofCtx(bcerts any, origBody any, optBody any, bodyPc any, evalVm any, evalPm any, evalSh any, evalIv any, bodyVm any, bodyPm any, bodySh any, bodyIv any, lawMap any, tctx any, ctr any) (any, any) {
	if (bcerts == nil) {
		return xaoEmitCertProofCtx(
			origBody,
			optBody,
			bodyPc,
			bodyVm,
			bodyPm,
			bodySh,
			bodyIv,
			lawMap,
			tctx,
			ctr,
		)
	} else {
		bc := alHead(bcerts)
		vs := alAt(bc, 0)
		ro := alAt(bc, 1)
		rn := alAt(bc, 2)
		rp := alAt(bc, 3)
		lid := alCat("_lv_", alStr(ctr))
		hid := alCat("_hlv_", alStr(ctr))
		rhsT, c1 := xaoEmitCertProofCtx(ro, rn, rp, evalVm, evalPm, evalSh, evalIv, lawMap, tctx, alWrap((ctr + 1)))
		pk := xaoCertInferPred(rn, evalPm, evalSh)
		pname := xaoCertPredLeanName(pk)
		bvm1 := alPut(bodyVm, vs, alCat("(.ok ", lid, ")"))
		bpm1 := alPut(bodyPm, vs, xaoCertPromoteLetPred(pk))
		bsh1 := alPut(bodySh, vs, true)
		blhs := alVecGetOr(bc, 4, vs)
		biv1 := xaoBindUpdateIntvarsIntoCtx([]any{blhs, rn}, evalSh, evalIv, bodyIv, tctx)
		restT, c2 := xaoEmitCertLetProofCtx(
	alTail(bcerts),
	origBody,
	optBody,
	bodyPc,
	evalVm,
	evalPm,
	evalSh,
	evalIv,
	bvm1,
	bpm1,
	bsh1,
	biv1,
	lawMap,
	tctx,
	c1,
)
		if (!(pname == nil)) {
			return alCat("exact evalLet_congr_pred (P := ", pname, ") (by ", rhsT, ") (by ", xaoCertLetGuardTactic(pk, rn, evalSh), ") (fun ", lid, " ", hid, " => by ", restT, ")"), c2
		} else {
			return alCat("exact evalLet_congr (by ", rhsT, ") (fun ", lid, " => by ", restT, ")"), c2
		}
	}
}

// Dispatch Lean 4 tactic proof generation over structured proof certificates under `tctx`.
// local
func xaoEmitCertProofCtx(orig any, opt any, pcert any, vmap any, pmap any, shadow any, intVars any, lawMap any, tctx any, ctr any) (any, any) {
	if (alEqual(orig, opt) || (pcert == nil)) {
		return "rfl", ctr
	} else {
		tag := alAt(pcert, 0)
		if alEq(tag, alSym("steps")) {
			return xaoEmitCertStepChainCtx(alAt(pcert, 1), vmap, shadow, intVars, lawMap, tctx, ctr)
		} else if alEq(tag, alSym("let*")) {
			return xaoEmitCertLetstarProofCtx(
				alAt(pcert, 1),
				nth(2, orig),
				nth(2, opt),
				alAt(pcert, 2),
				vmap,
				pmap,
				shadow,
				intVars,
				lawMap,
				tctx,
				ctr,
			)
		} else if alEq(tag, alSym("let")) {
			return xaoEmitCertLetProofCtx(
				alAt(pcert, 1),
				nth(2, orig),
				nth(2, opt),
				alAt(pcert, 2),
				vmap,
				pmap,
				shadow,
				intVars,
				vmap,
				pmap,
				shadow,
				intVars,
				lawMap,
				tctx,
				ctr,
			)
		} else if alEq(tag, alSym("app")) {
			return xaoEmitCertAppArgsCtx(
				alAt(pcert, 1),
				alAt(pcert, 2),
				alAt(pcert, 3),
				alAt(pcert, 4),
				0,
				vmap,
				pmap,
				shadow,
				intVars,
				lawMap,
				alAt(pcert, 5),
				tctx,
				ctr,
			)
		} else {
			return "rfl", ctr
		}
	}
}

// Build Lean 4 theorem parameter binders, value mappings, and initial semantic predicates for a defun (skipping valid `&rest`).
// Only an i64/fixnum parameter outside a BigInt-capable scope gets the `BitVec 61` fix61 binder; an exact `int`
// parameter is modelled as a mathematical `Int`, and a `num` parameter stays an opaque total `OptVal`.
func xaoBuildParamCertEnvs(params []any, allowBig bool, seenLids XaoStrSet, binders XaoStrList, vmap XaoSymStrMap, pmap XaoSymAnyMap) (bool, XaoStrList, XaoSymStrMap, XaoSymAnyMap) {
	if (params == nil) {
		return true, reverse(binders), vmap, pmap
	} else {
		p := alHead(params)
		if alTruthy(xaoRestKwP(p)) {
			if (pairp(alTail(params)) &&
				(alTail(alTail(params)) == nil) &&
				(!alTruthy(xaoRestKwP(alHead(alTail(params)))))) {
				return xaoBuildParamCertEnvs(alTail(params), allowBig, seenLids, binders, vmap, pmap)
			} else {
				return nil, nil, vmap, pmap
			}
		} else {
			ps := xaoParamSym(p)
			pt := xaoParamType(p)
			if ((ps == nil) || alEq(ps, alSym("__xa_nil_sym"))) {
				return nil, nil, vmap, pmap
			} else {
				lid := alCat("p_", xaoLeanIdent(ps))
				if (alHas(seenLids, lid) || alHas(vmap, ps)) {
					return nil, nil, vmap, pmap
				} else {
					isInt := xaoIntTypeP(pt)
					isFix := alAnd(xaoI64TypeP(pt), func() any { return (allowBig == nil) })
					bstr := func() any {
						if alTruthy(isFix) {
							return alCat("(", lid, " : BitVec 61)")
						} else if alTruthy(isInt) {
							return alCat("(", lid, " : Int)")
						} else {
							return alCat("(", lid, " : OptVal)")
						}
					}()
					vexpr := func() any {
						if alTruthy(isFix) {
							return alCat("(.ok (.fix ", lid, "))")
						} else if alTruthy(isInt) {
							return alCat("(.ok (ofInt ", lid, "))")
						} else {
							return alCat("(.ok ", lid, ")")
						}
					}()
					pk := func() any {
						if alTruthy(isFix) {
							return alSym("tfix")
						} else if alTruthy(isInt) {
							return alSym("tint")
						} else {
							return alSym("total")
						}
					}()
					return xaoBuildParamCertEnvs(
						alTail(params),
						allowBig,
						alPut(seenLids, lid, true),
						alCons(bstr, binders),
						alPut(vmap, ps, vexpr),
						alPut(pmap, ps, pk),
					)
				}
			}
		}
	}
}

// Disambiguate colliding Lean 4 theorem names by appending a numeric suffix.
func xaoPickUniqueThmNameLoop(base string, idx int64, seen XaoStrSet) string {
	cand := func() any { if (idx == 0) { return base }; return alCat(base, "_", alStr(idx)) }()
	if alHas(seen, cand) {
		return xaoPickUniqueThmNameLoop(base, alWrap((idx + 1)), seen)
	} else {
		return cand
	}
}

// Emit one Lean 4 equivalence theorem and `#print axioms` check inside a scratch arena under `tctx`.
// local
func xaoEmitDefunCertBodyCtx(tname string, bstr string, eOrig any, eOpt any, pc any, vmap XaoSymStrMap, pmap XaoSymAnyMap, psh XaoShadowSet, piv XaoSymAnyMap, lawMap XaoLawMap, tctx any) string {
	// with-arena
	sOrig, _ := xaoEmitCertExpr(eOrig, vmap, 0)
	sOpt, _ := xaoEmitCertExpr(eOpt, vmap, 0)
	sProof, _ := xaoEmitCertProofCtx(eOrig, eOpt, pc, vmap, pmap, psh, piv, lawMap, tctx, 0)
	return alCat("theorem ", tname, bstr, " :\n", "    ", sOrig, " =\n", "    ", sOpt, " := by\n", "  ", sProof, "\n", "#print axioms ", tname, "\n\n")
}

// Emit one complete Lean 4 soundness theorem and #print axioms check for a rewritten defun.
func xaoEmitDefunCert(rec []any, lawMap XaoLawMap, bmap XaoSymSet, seenThms XaoStrSet) (string, XaoStrSet) {
	fname := alAt(rec, 0)
	params := alAt(rec, 1)
	allowBig := alAt(rec, 2)
	origBody := alAt(rec, 3)
	optBody := alAt(rec, 4)
	bodyCerts := alAt(rec, 5)
	chg := alAt(rec, 6)
	ok := alAt(rec, 7)
	psh := alAt(rec, 8)
	piv := alAt(rec, 9)
	tctx := func() any { if (alLen(rec) > 10) { return alAt(rec, 10) }; return nil }()
	if ((chg == nil) ||
		(ok == nil) ||
		(!(alTruthy(xaoListLenEqFast(origBody, 1)))) ||
		(!(alTruthy(xaoListLenEqFast(optBody, 1)))) ||
		(!(alTruthy(xaoListLenEqFast(bodyCerts, 1))))) {
		return "", seenThms
	} else {
		pok, binders, vmap, pmap := xaoBuildParamCertEnvs(params, allowBig, map[any]any{}, nil, map[any]any{}, map[any]any{})
		if (pok == nil) {
			return "", seenThms
		} else {
			eOrig := alHead(origBody)
			eOpt := alHead(optBody)
			pc := alHead(bodyCerts)
			if (alEqual(eOrig, eOpt) ||
				(!(alTruthy(xaoCertPcertOkPCtx(eOrig, eOpt, pc, vmap, psh, piv, lawMap, bmap, tctx))))) {
				return "", seenThms
			} else {
				baseThm := alCat("opt_", xaoLeanIdent(fname), "_sound")
				tname := xaoPickUniqueThmNameLoop(baseThm, 0, seenThms)
				bstr := func() any { if (binders == nil) { return "" }; return alCat(" ", xaoJoin(binders, " ")) }()
				return xaoEmitDefunCertBodyCtx(tname, bstr, eOrig, eOpt, pc, vmap, pmap, psh, piv, lawMap, tctx), alPut(seenThms, tname, true)
			}
		}
	}
}

// Emit Lean 4 soundness theorems for all certified defun records in a program.
func xaoEmitDefunCertsLoop(crecs [][]any, lawMap XaoLawMap, bmap XaoSymSet, seenThms XaoStrSet, acc XaoStrList) string {
	if (crecs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		txt, seen2 := xaoEmitDefunCert(alHead(crecs), lawMap, bmap, seenThms)
		return xaoEmitDefunCertsLoop(
			alTail(crecs),
			lawMap,
			bmap,
			seen2,
			func() any { if (alLen(txt) == 0) { return acc }; return alCons(txt, acc) }(),
		)
	}
}

// Format a list of strings as a Lean 4 list literal for the usedLaws / usedSteps manifest.
func xaoLeanStrList(xs XaoStrList, acc XaoStrList) string {
	if (xs == nil) {
		return alCat("[", xaoJoin(reverse(acc), ", "), "]")
	} else {
		return xaoLeanStrList(alTail(xs), alCons(xaoLeanStr(alHead(xs)), acc))
	}
}

// Assemble the full AlienOptCert Lean 4 certificate file with manifest decide-theorems and per-defun proofs.
func xaoEmitLeanProofTextCore(crecs any, laws any) any {
	lawMap := xaoBuildLawMap(laws)
	bmap := xaoBuiltinLawNamesMap()
	usedLaws, usedSteps := xaoCollectCrecsRules(crecs, nil, nil)
	initSeen := alPut(alPut(map[any]any{}, "opt_cert_laws_certified", true), "opt_cert_steps_certified", true)
	thmsTxt := xaoEmitDefunCertsLoop(crecs, lawMap, bmap, initSeen, nil)
	return bytesConcat(
		[]any{
			"-- Mechanically generated proof-carrying optimization certificate by alien-opt\n",
			"-- Kernel-checked in Lean 4 against AlienOptRules (complete proof, Init only).\n",
			"import alien_opt_rules\n",
			"open AlienOptRules\n\n",
			"set_option linter.unusedVariables false\n\n",
			"namespace AlienOptCert\n\n",
			"def usedLaws : List String :=\n",
			"  ",
			xaoLeanStrList(usedLaws, nil),
			"\n\n",
			"def usedSteps : List String :=\n",
			"  ",
			xaoLeanStrList(usedSteps, nil),
			"\n\n",
			"theorem opt_cert_laws_certified : allLawsCertified usedLaws = true := by\n",
			"  decide\n",
			"#print axioms opt_cert_laws_certified\n\n",
			"theorem opt_cert_steps_certified : allStepsCertified usedSteps = true := by\n",
			"  decide\n",
			"#print axioms opt_cert_steps_certified\n\n",
			thmsTxt,
			"end AlienOptCert\n",
		},
	)
}

// Generate the complete Lean 4 optimization certificate inside a temporary allocation arena.
func xaoEmitLeanProofText(crecs any, laws any) any {
	return xaoEmitLeanProofTextCore(crecs, laws)
}

