// [Alien pure view (go) | 91 fns, 0 structs | 43 effectful]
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
func alApply(fn any, args any) any { _ = args; return fn }
func alReturnVal(v any) any { panic(v) }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }

// Alien `int` is an exact integer; this Go view spells it as 64-bit AlInt: int arithmetic is checked and
// panics past the int64 range, and an integer literal beyond it is a compile error.
type AlInt = int64

// The monomorphization chain cap, shared with xa-tr-depth-cap in src/xa_comp_traits.aln.
func xaeXatDepthCap() any {
	return 16
}

// Adds the still unseen constrained generics one instance calls to the next breadth-first frontier.
func xaeXatExpandOne(calls any, seen any, smap any, acc any) (any, any) {
	if (!pairp(calls)) {
		return acc, seen
	} else {
		nm := alHead(calls)
		if (alHas(seen, nm) || (alGet(smap, alSym(alCat("__xat_gcons:", nm))) == nil)) {
			return xaeXatExpandOne(alTail(calls), seen, smap, acc)
		} else {
			return xaeXatExpandOne(alTail(calls), alPut(seen, nm, true), smap, alCons(nm, acc))
		}
	}
}

// Expands a whole frontier into the instances it newly requires.
func xaeXatExpand(frontier any, seen any, smap any, acc any) (any, any) {
	if (!pairp(frontier)) {
		return acc, seen
	} else {
		a2, s2 := xaeXatExpandOne(alGet(smap, alSym(alCat("__xat_gcalls:", alHead(frontier)))), seen, smap, acc)
		return xaeXatExpand(alTail(frontier), s2, smap, a2)
	}
}

// Walks the specialization chain breadth first, failing closed past the depth cap exactly as the compiler's
// instantiation worklist does (an instance already queued is memoized and never deepens the chain).
func xaeXatBfs(frontier any, d int64, seen any, smap any) any {
	if (!pairp(frontier)) {
		return true
	} else if (d > xaeXatDepthCap()) {
		return xaeRaise(alCat("Type error: trait specialization depth exceeded while instantiating ", alHead(frontier)))
	} else {
		nf, ns := xaeXatExpand(frontier, seen, smap, nil)
		return xaeXatBfs(nf, alWrap((d + 1)), ns, smap)
	}
}

// Seeds the chain walk with the instances one def requests directly, each at depth 1.
func xaeXatRoots(calls any, seen any, smap any, acc any) any {
	if (!pairp(calls)) {
		return xaeXatBfs(acc, 1, seen, smap)
	} else {
		nm := alHead(calls)
		if (alHas(seen, nm) || (alGet(smap, alSym(alCat("__xat_gcons:", nm))) == nil)) {
			return xaeXatRoots(alTail(calls), seen, smap, acc)
		} else {
			return xaeXatRoots(alTail(calls), alPut(seen, nm, true), smap, alCons(nm, acc))
		}
	}
}

// Stores one `__xat_` registry entry in the type metadata map.
func xaeXatPut(smap any, k string, v any) any {
	return alPut(smap, alSym(k), v)
}

// Recognizes top-level declaration and progn forms that are audited by their own handlers rather than as bare expressions.
func xaeXatDeclHeadP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		alTruthy(func() any {
			hn := stringDowncase(alStr(alHead(f)))
			return (alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type") ||
				alEqual(hn, "trait") ||
				alEqual(hn, "impl") ||
				alEqual(hn, "export") ||
				alEqual(hn, "extern-c") ||
				alEqual(hn, "export-c") ||
				alEqual(hn, "defmacro") ||
				alEqual(hn, "progn") ||
				alEqual(hn, "__xa_mod_priv_meta") ||
				alEqual(hn, "__xa_type_meta"))
		}()))
}

// Collects optional refinement predicates from a parameter list so load-time trait audits check them too.
func xaeXatParamPreds(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaeXatParamPreds(
			alTail(ps),
			func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return alCons(nth(2, p), acc) }; return acc }(),
		)
	}
}

// Collects type-parameter names from a raw `(name a (b Trait) !e ...)` def header into a lowercase set.
func xaeXatHdrTpsetLoop(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		x := alHead(xs)
		return xaeXatHdrTpsetLoop(
			alTail(xs),
			func() any {
				if (symbolp(x) && (!(x == nil)) && (!alTruthy(xaeSymBangP(x)))) {
					return alPut(acc, stringDowncase(alStr(x)), true)
				} else if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil)) && (!alTruthy(xaeSymBangP(alHead(x))))) {
					return alPut(acc, stringDowncase(alStr(alHead(x))), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Prescans one top-level `def`/`def-`/`defun`/`defun-local` signature into `smap` before evaluation,
// recording every user-defined function under `__xat_fn:<name>` (and `__xat_noret:<name>` when untyped)
// so user defs shadowing builtins (including forward defs) never fall back to builtin return types.
func xaeXatPrescanDef(f any, smap any) any {
	if ((!pairp(alTail(f))) || (!pairp(alTail(alTail(f)))) || (!pairp(alTail(alTail(alTail(f)))))) {
		return smap
	} else {
		hdr := alHead(alTail(f))
		fname := func() any {
			if (symbolp(hdr) && (!(hdr == nil))) {
				return hdr
			} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
				return alHead(hdr)
			} else {
				return nil
			}
		}()
		if (fname == nil) {
			return smap
		} else {
			low := stringDowncase(alStr(fname))
			tpset := func() any { if pairp(hdr) { return xaeXatHdrTpsetLoop(alTail(hdr), map[any]any{}) }; return xaeImplicitTpset(smap) }()
			after := alTail(alTail(alTail(f)))
			hasRet := (pairp(after) &&
				symbolp(alHead(after)) &&
				alEqual(stringDowncase(alStr(alHead(after))), "->") &&
				pairp(alTail(after)) &&
				pairp(alTail(alTail(after))))
			rty := func() any {
				if (alTruthy(hasRet) &&
					(symbolp(alHead(alTail(after))) || alTruthy(xaeProperListP(alHead(alTail(after)))))) {
					rpair := xaeSplitRetRefinement(alHead(alTail(after)), smap, tpset)
					return xaeXatDeclTyname(alHead(rpair), tpset, smap)
				} else {
					return ""
				}
			}()
			s0 := xaeXatPut(smap, alCat("__xat_fn:", low), rty)
			if alTruthy(hasRet) {
				return s0
			} else {
				return xaeXatPut(s0, alCat("__xat_noret:", low), true)
			}
		}
	}
}

// Prescans all top-level user definitions (unwrapping `progn` and `__xa_mod_top`) before evaluation,
// matching the compiler's `xa-tr-collect-sigs` pre-pass.
func xaeXatPrescanDefs(forms any, smap any) any {
	if (!pairp(forms)) {
		return smap
	} else {
		f := alHead(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xaeXatPrescanDefs(alTail(forms), smap)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "def") ||
				alEqual(hn, "def-")) {
				return xaeXatPrescanDefs(alTail(forms), xaeXatPrescanDef(f, smap))
			} else if (alEqual(hn, "extern-c") &&
				pairp(alTail(f)) &&
				symbolp(alHead(alTail(f))) &&
				(!(alHead(alTail(f)) == nil))) {
				return xaeXatPrescanDefs(
					alTail(forms),
					xaeXatPut(smap, alCat("__xat_fn:", stringDowncase(alStr(alHead(alTail(f))))), ""),
				)
			} else if (alEqual(hn, "progn") && alTruthy(xaeProperListP(f))) {
				return xaeXatPrescanDefs(alTail(forms), xaeXatPrescanDefs(alTail(f), smap))
			} else if (alEqual(hn, "__xa_mod_top") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
				return xaeXatPrescanDefs(alTail(forms), xaeXatPrescanDefs([]any{nth(2, f)}, smap))
			} else {
				return xaeXatPrescanDefs(alTail(forms), smap)
			}
		}
	}
}

// Records the metadata both audits read (which defs are untyped, concrete return types, and the constraints,
// parameters and call edges of each constrained generic) and runs static trait/generic audits over the def just added.
func xaeXatRegisterDef(fname AlSym, cns any, params any, tpset any, hasRet bool, rawret any, reqs any, ens any, decs any, body any, genv any) any {
	low := stringDowncase(alStr(fname))
	smap := xaeGenvStructs(genv)
	gen := (!(cns == nil))
	anyGen := (!(alGet(smap, alSym("__xat_any_gen")) == nil))
	anyTr := (!(alGet(smap, alSym("__xat_any_trait")) == nil))
	need := alOr(gen, func() any { return anyGen })
	rty := func() any { if alTruthy(hasRet) { return xaeXatDeclTyname(rawret, tpset, smap) }; return "" }()
	heads := func() any { if alTruthy(need) { return xaeXatHeadsAll(body) }; return nil }()
	_au := func() any {
		if (alTruthy(anyGen) || alTruthy(anyTr)) {
			return xaeXatAuditDefParts(
				body,
				reqs,
				ens,
				decs,
				xaeXatShadowParams(params, map[any]any{}, tpset, smap),
				rty,
				smap,
				nil,
			)
		} else {
			return true
		}
	}()
	_dc := func() any { if alTruthy(need) { return xaeXatRoots(heads, map[any]any{}, smap, nil) }; return true }()
	s0 := xaeXatPut(smap, alCat("__xat_fn:", low), rty)
	s1 := func() any { if alTruthy(hasRet) { return alDel(s0, alSym(alCat("__xat_noret:", low))) }; return xaeXatPut(s0, alCat("__xat_noret:", low), true) }()
	s2 := func() any {
		if (!alTruthy(gen)) {
			return s1
		} else {
			return xaeXatPut(
				xaeXatPut(
					xaeXatPut(alPut(s1, alSym("__xat_any_gen"), true), alCat("__xat_gcons:", low), cns),
					alCat("__xat_gparams:", low),
					params,
				),
				alCat("__xat_gcalls:", low),
				heads,
			)
		}
	}()
	if alEq(s2, smap) {
		return genv
	} else {
		return xaeGenvWithStructs(genv, s2)
	}
}

// Audits one top-level `def`/`defun`/`def-`/`defun-local` form during the post-load whole-program pass.
func xaeXatAuditTopDef(f any, smap any) any {
	if ((!pairp(alTail(f))) || (!pairp(alTail(alTail(f)))) || (!pairp(alTail(alTail(alTail(f)))))) {
		return true
	} else {
		args := alTail(f)
		hinfo := xaeParseFnHdr(alHead(args))
		tpset := func() any { if pairp(alHead(args)) { return alAt(hinfo, 2) }; return xaeImplicitTpset(smap) }()
		effset := alAt(hinfo, 4)
		params := alHead(alTail(args))
		after := alTail(alTail(args))
		hasRet := (pairp(after) &&
			symbolp(alHead(after)) &&
			alEqual(stringDowncase(alStr(alHead(after))), "->") &&
			pairp(alTail(after)) &&
			pairp(alTail(alTail(after))))
		rpair := func() any { if alTruthy(hasRet) { return xaeSplitRetRefinement(alHead(alTail(after)), smap, tpset) }; return alCons(nil, nil) }()
		rty := func() any { if alTruthy(hasRet) { return xaeXatDeclTyname(alHead(rpair), tpset, smap) }; return "" }()
		rpred := alTail(rpair)
		after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
		rem := xaeSplitDefunCap(after1, effset)
		cinfo := xaeSplitContractsLoop(rem, nil, nil, nil)
		reqs := append(xaeXatParamPreds(params, nil), alAt(cinfo, 0))
		ens0 := alAt(cinfo, 1)
		ens := func() any { if (rpred == nil) { return ens0 }; return alCons(rpred, ens0) }()
		decs := alAt(cinfo, 2)
		body := alAt(cinfo, 3)
		sh0 := xaeXatShadowParams(params, map[any]any{}, tpset, smap)
		if (alVecGetOr(hinfo, 6, nil) == nil) {
			xaeTcallChkBody(body, params, tpset, alAt(hinfo, 5), smap)
		} else {
			_ = true
		}
		xaeXatAuditDefParts(body, reqs, ens, decs, sh0, rty, smap, true)
		if (!(alGet(smap, alSym("__xat_any_gen")) == nil)) {
			return xaeXatRoots(xaeXatHeadsAll(body), map[any]any{}, smap, nil)
		} else {
			return true
		}
	}
}

// Audits the method bodies of one top-level `impl` form during the post-load whole-program pass.
func xaeXatAuditTopImpl(dfs any, smap any) any {
	if (!pairp(dfs)) {
		return true
	} else {
		{
			d := alHead(dfs)
			if (pairp(d) && alTruthy(xaeImplDefHeadP(alHead(d)))) {
				xaeXatAuditTopDef(d, smap)
			} else {
				_ = true
			}
		}
		return xaeXatAuditTopImpl(alTail(dfs), smap)
	}
}

// Audits one top-level expanded form after all traits, impls, and constrained generics are registered.
func xaeXatAuditTopForm(f any, smap any) any {
	if (!(pairp(f) && symbolp(alHead(f)))) {
		xaeXatAuditForm(f, map[any]any{}, smap, true)
		return true
	} else {
		hn := stringDowncase(alStr(alHead(f)))
		if (alEqual(hn, "defun") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "def") ||
			alEqual(hn, "def-")) {
			return xaeXatAuditTopDef(f, smap)
		} else if alEqual(hn, "impl") {
			return xaeT18bAuditTopImpl(alTail(f), smap)
		} else if alEqual(hn, "progn") {
			return xaeXatAuditProgram(alTail(f), smap)
		} else if alEqual(hn, "__xa_mod_top") {
			if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
				return xaeXatAuditTopForm(nth(2, f), smap)
			} else {
				return true
			}
		} else if (alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type") ||
			alEqual(hn, "trait") ||
			alEqual(hn, "export") ||
			alEqual(hn, "extern-c") ||
			alEqual(hn, "export-c") ||
			alEqual(hn, "defmacro") ||
			alEqual(hn, "__xa_mod_priv_meta") ||
			alEqual(hn, "__xa_type_meta")) {
			return true
		} else {
			xaeXatAuditForm(f, map[any]any{}, smap, true)
			return true
		}
	}
}

// Post-load static trait/generic audit over all top-level forms once every trait, impl, and generic is registered.
func xaeXatAuditProgram(forms any, smap any) any {
	if (!pairp(forms)) {
		return true
	} else {
		xaeXatAuditTopForm(alHead(forms), smap)
		return xaeXatAuditProgram(alTail(forms), smap)
	}
}

// Prepends the constraint check to a constrained generic's body so every call verifies its traits first.
func xaeTconWrapBody(body any, tspec any) any {
	if (tspec == nil) {
		return body
	} else {
		return alCons([]any{alSym("__xae_b_tcon_chk"), []any{alSym("quote"), tspec}}, body)
	}
}

// Parses recv-match clauses and optional trailing ((:after ms) body...) timeout arm.
func xaeParseRecvClausesLoop(clauses any, seenAfter any, pcls any, afterSpec any) any {
	if (clauses == nil) {
		if ((pcls == nil) && (seenAfter == nil)) {
			return xaeRaise("recv-match: expected at least one clause")
		} else {
			return []any{reverse(pcls), seenAfter, afterSpec}
		}
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xaeRaise("recv-match: invalid clause")
		} else if alTruthy(seenAfter) {
			return xaeRaise("recv-match: :after clause must be last")
		} else {
			c0 := alHead(cl)
			if (symbolp(c0) && alEqual(stringDowncase(alStr(c0)), ":after")) {
				return xaeRaise("recv-match: :after clause must be ((:after timeout-ms) body...)")
			} else if (pairp(c0) && symbolp(alHead(c0)) && alEqual(stringDowncase(alStr(alHead(c0))), ":after")) {
				if ((!pairp(alTail(c0))) || (!(alTail(alTail(c0)) == nil))) {
					return xaeRaise("recv-match: :after expects 1 timeout expression")
				} else {
					return xaeParseRecvClausesLoop(alTail(clauses), true, pcls, alCons(alHead(alTail(c0)), alTail(cl)))
				}
			} else {
				sc := xaeSplitMatchClause(cl)
				return xaeParseRecvClausesLoop(alTail(clauses), nil, alCons(sc, pcls), afterSpec)
			}
		}
	}
}

// Detects whether any recv-match arm mentions an ADT variant to apply ADT pattern rules.
func xaeRecvMatchAdtP(pcls any, smap any) any {
	if (pcls == nil) {
		return nil
	} else {
		pat := alAt(alHead(pcls), 0)
		if alTruthy(xaeIsAdtMatchP([]any{[]any{pat}}, smap)) {
			return true
		} else {
			return xaeRecvMatchAdtP(alTail(pcls), smap)
		}
	}
}

// Checks all parsed recv-match clauses up front for duplicate pattern binders and asymmetric or-patterns.
func xaeRecvCheckPcls(pcls any, genv any, isAdt any) any {
	if (pcls == nil) {
		return true
	} else {
		npat := xaeNormTopPat(alAt(alHead(pcls), 0), isAdt)
		xaePatCheckDups(npat, genv, map[any]any{})
		xaePatCheckOrs(npat, genv)
		return xaeRecvCheckPcls(alTail(pcls), genv, isAdt)
	}
}

// Walks the post-guard stash `cur` against the pre-guard FIFO envelopes `sf` (which end at the peeked envelope
// `menv`) by envelope identity, returning `(sk-rev tail stolen)`: survivors of the skipped prefix stay tested.
func xaeRecvReconcilePrefix(sf any, cur any, menv any, nsk any) any {
	if (pairp(cur) && (!(alEq(alHead(sf), menv)))) {
		if alEq(alHead(cur), alHead(sf)) {
			return xaeRecvReconcilePrefix(alTail(sf), alTail(cur), menv, alCons(alHead(cur), nsk))
		} else {
			return xaeRecvReconcilePrefix(alTail(sf), cur, menv, nsk)
		}
	} else if (pairp(cur) && alEq(alHead(cur), menv)) {
		return alValues(nsk, alTail(cur), nil)
	} else {
		return alValues(nsk, cur, true)
	}
}

// Reconciles the post-guard host stash against the installed `saved` envelope list (O(1) when untouched), so
// duplicate `eq`/`equal` messages are never confused across nested receives, rebuilds or unwinds.
func xaeRecvReconcile(post any, saved any, menv any, skRev any, q any) (any, any, any) {
	if alEq(post, saved) {
		return skRev, q, nil
	} else {
		return xaeRecvReconcilePrefix(saved, post, menv, nil)
	}
}

// Tries recv-match arms and their :when guards against one message (envelope `menv`) using unboxed depth `d`,
// preserving the host TLS[65480] FIFO envelope stash across guard unwinds and threading genv updates.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeRecvMatchFirstArmD(pcls any, msg any, menv any, lenv any, genv any, isAdt any, skRev any, q any, q0ok any, d int64) (any, any, any, any, any, any) {
	if (pcls == nil) {
		return nil, genv, skRev, q, nil, q0ok
	} else {
		sc := alHead(pcls)
		pat := alAt(sc, 0)
		hasg := alAt(sc, 1)
		guard := alAt(sc, 2)
		body := alAt(sc, 3)
		res := xaeMatchPat(xaeNormTopPat(pat, isAdt), msg, lenv, genv)
		if (res == nil) {
			return xaeRecvMatchFirstArmD(alTail(pcls), msg, menv, lenv, genv, isAdt, skRev, q, q0ok, d)
		} else {
			alenv, ng0 := xaeT18FinishArmD(alTail(res), lenv, genv, d)
			mg := func() any { if ((xaeGenvHotRedef(ng0) == 0) && alTruthy(xaeLenvHasHotBiP(alenv, lenv))) { return alPut(ng0, 16, 1) }; return ng0 }()
			if (!alTruthy(hasg)) {
				return alCons(alenv, body), mg, skRev, q, nil, q0ok
			} else {
				saved := xaeRevAppend(skRev, alCons(menv, q))
				__xa_recv_stash_put(saved)
				gv, ng := xaeEvalNtD(guard, alenv, mg, d)
				post := __xa_recv_stash_take()
				nq0ok := func() any { if alEq(post, saved) { return q0ok }; return nil }()
				nsk, nq, stolen := xaeRecvReconcile(post, saved, menv, skRev, q)
				if alTruthy(gv) {
					return alCons(alenv, body), ng, nsk, nq, stolen, nq0ok
				} else if alTruthy(stolen) {
					return nil, ng, nsk, nq, true, nq0ok
				} else {
					return xaeRecvMatchFirstArmD(alTail(pcls), msg, menv, lenv, ng, isAdt, nsk, nq, nq0ok, d)
				}
			}
		}
	}
}

// Scans host TLS[65480] stashed envelopes, then newly arriving mailbox messages (enveloped on arrival), with depth
// `d`, reusing the untouched incoming stash list on MPSC matches and keeping FIFO order across guard unwinds.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeRecvMatchLoopD(pcls any, isAdt any, deadline any, q any, skRev any, q0st any, hasAfter any, abody any, lenv any, genv any, d int64) (any, any) {
	q0 := alHead(q0st)
	q0ok := alTail(q0st)
	if pairp(q) {
		menv := alHead(q)
		msg := alHead(menv)
		nq := alTail(q)
		hit, ng, nsk, nq2, stolen, nq0ok := xaeRecvMatchFirstArmD(pcls, msg, menv, lenv, genv, isAdt, skRev, nq, q0ok, d)
		if alTruthy(hit) {
			__xa_recv_stash_put(xaeRevAppend(nsk, nq2))
			if (alTail(hit) == nil) {
				return nil, ng
			} else {
				return xaeEvalSeqD(alTail(hit), alHead(hit), ng, d)
			}
		} else {
			nq0st := func() any { if alEq(nq0ok, q0ok) { return q0st }; return alCons(q0, nq0ok) }()
			return xaeRecvMatchLoopD(
				pcls,
				isAdt,
				deadline,
				nq2,
				func() any { if alTruthy(stolen) { return nsk }; return alCons(menv, nsk) }(),
				nq0st,
				hasAfter,
				abody,
				lenv,
				ng,
				d,
			)
		}
	} else {
		got, ng1 := xaeRecvMboxUntil(deadline, genv)
		if (got == nil) {
			__xa_recv_stash_put(
				func() any {
					if alTruthy(q0ok) {
						return q0
					} else if (skRev == nil) {
						return nil
					} else {
						return reverse(skRev)
					}
				}(),
			)
			if (abody == nil) {
				return nil, ng1
			} else {
				return xaeEvalSeqD(abody, lenv, ng1, d)
			}
		} else {
			msg := alTail(got)
			menv := alCons(msg, nil)
			hit, ng2, nsk, nq2, stolen, nq0ok := xaeRecvMatchFirstArmD(pcls, msg, menv, lenv, ng1, isAdt, skRev, nil, q0ok, d)
			if alTruthy(hit) {
				__xa_recv_stash_put(func() any { if alTruthy(nq0ok) { return q0 }; return xaeRevAppend(nsk, nq2) }())
				if (alTail(hit) == nil) {
					return nil, ng2
				} else {
					return xaeEvalSeqD(alTail(hit), alHead(hit), ng2, d)
				}
			} else {
				nq0st := func() any { if (q0ok == nil) { return q0st }; return alCons(q0, nil) }()
				return xaeRecvMatchLoopD(
					pcls,
					isAdt,
					deadline,
					nq2,
					func() any { if alTruthy(stolen) { return nsk }; return alCons(menv, nsk) }(),
					nq0st,
					hasAfter,
					abody,
					lenv,
					ng2,
					d,
				)
			}
		}
	}
}

// Evaluates selective actor receive (recv-match ...) with explicit depth `d`, host TLS[65480] stash
// preservation across unwinds, fixnum :after timeout parity, and TCO for arm bodies.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalRecvMatchD(clauses any, lenv any, genv any, d int64) any {
	parsed := xaeParseRecvClausesLoop(clauses, nil, nil, nil)
	pcls := alAt(parsed, 0)
	hasAfter := alAt(parsed, 1)
	aspec := alAt(parsed, 2)
	isAdt := xaeRecvMatchAdtP(pcls, xaeGenvStructs(genv))
	xaeRecvCheckPcls(pcls, genv, isAdt)
	ams, ng1 := func() any {
	if alTruthy(hasAfter) {
		av, ng0 := xaeEvalNtD(alHead(aspec), lenv, genv, d)
		iv := xaeExpectInt(av, "recv-match :after")
		if alTruthy(xaeFix61p(iv)) {
			return alValues(iv, ng0)
		} else {
			return xaeRaise("Expected integer")
		}
	} else {
		return alValues(-1, genv)
	}
}()
	deadline := func() any {
		if (!alTruthy(hasAfter)) {
			return -1
		} else if (ams <= 0) {
			return 0
		} else {
			cms := func() any { if (ams > 1000000000) { return 1000000000 }; return ams }()
			return (sysTimeNs() + (cms * 1000000))
		}
	}()
	abody := func() any { if alTruthy(hasAfter) { return alTail(aspec) }; return nil }()
	q := __xa_recv_stash_take()
	return xaeRecvMatchLoopD(pcls, isAdt, deadline, q, nil, alCons(q, true), hasAfter, abody, lenv, ng1, d)
}

// Recognizes unshadowable control/effectful builtins that module macro templates shield via __xa_b_* aliases.
func xaeMtpShieldedBiP(nm string) bool {
	return ((stringFind(nm, "|", 0) < 0) &&
		(stringFind(
			"|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|",
			alCat("|", alCat(nm, "|")),
			0,
		) >= 0))
}

// Extracts the canonical builtin name from a shielded __xa_b_* alias string, or nil when not a shielded alias.
func xaeShieldedBiAliasName(s string) any {
	if ((alLen(s) > 7) && (alAt(s, 0) == 95) && (alAt(s, 1) == 95)) {
		low := stringDowncase(s)
		if alEqual(alSub(low, 0, 7), "__xa_b_") {
			bn := alSub(low, 7, alLen(low))
			if alTruthy(xaeMtpShieldedBiP(bn)) {
				return bn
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

// Standard symbol-head function call path (used when a hot builtin is shadowed, redefined, or called with non-fast arity).
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalCallSlow(hd any, args any, lenv any, genv any, d int64) any {
	s := alStr(hd)
	bn := func() any { if ((alLen(s) > 7) && (alAt(s, 0) == 95) && (alAt(s, 1) == 95)) { return xaeShieldedBiAliasName(s) }; return nil }()
	if alTruthy(bn) {
		if ((!(alEqual(bn, "error"))) && alTruthy(xaeGenvPureP(genv))) {
			return xaeRaise(alCat("Undefined variable: ", s))
		} else {
			argVals, ng1 := xaeEvalArgsD(args, lenv, genv, d)
			return xaeDispatchBuiltinD(alSym(bn), argVals, ng1, d)
		}
	} else {
		return xaeCallFnDirectD(xaeEnvLookup(hd, lenv, genv), args, lenv, genv, d)
	}
}

// Inline check that no hot builtin has been globally redefined or lexically shadowed (slot 16 == 0).
// macro
func xaeHotUnshadowedP(genv any) any {
	return alQuasiquote(alList(alSym("fx="), alList(alSym("at"), alUnquote(genv), 16), 0))
}

// Evaluates a single hot operand once, using the caller's binder only inside the fast expression.
// macro
func xaeHotUnary(ctx any, arg any, expr any) any {
	args := nth(1, ctx)
	lenv := nth(2, ctx)
	genv := nth(3, ctx)
	depth := nth(4, ctx)
	return alQuasiquote(alList(alSym("if"), alList(alSym("and"), alList(alSym("pairp"), alUnquote(args)), alList(alSym("null"), alList(alSym("cdr"), alUnquote(args))), alList(alSym("fx="), alList(alSym("at"), alUnquote(genv), 16), 0)), alList(alSym("bind"), alList(alUnquote(arg), alSym("ng#")), alList(alSym("xae-eval-nt-d"), alList(alSym("car"), alUnquote(args)), alUnquote(lenv), alUnquote(genv), alUnquote(depth)), alList(alSym("values"), alUnquote(expr), alSym("ng#"))), alList(alSym("xae-eval-call-slow"), alUnquoteSplice(ctx))))
}

// Binds two operands after shape validation, preserving operand order and the resulting environment.
// macro
func xaeBindEvaluatedPair(ctx any, names any, body any) any {
	args := nth(1, ctx)
	lenv := nth(2, ctx)
	genv := nth(3, ctx)
	depth := nth(4, ctx)
	return alQuasiquote(alList(alSym("bind"), alList(alUnquote(alHead(names)), alSym("ng#")), alList(alSym("xae-eval-nt-d"), alList(alSym("car"), alUnquote(args)), alUnquote(lenv), alUnquote(genv), alUnquote(depth)), alList(alSym("bind"), alList(alUnquote(alHead(alTail(names))), alUnquote(nth(2, names))), alList(alSym("xae-eval-nt-d"), alList(alSym("cadr"), alUnquote(args)), alUnquote(lenv), alSym("ng#"), alUnquote(depth)), alUnquote(body))))
}

// Chooses direct evaluation only for an unshadowed builtin with exactly two operands.
// macro
func xaeHotBinary(ctx any, names any, body any) any {
	args := nth(1, ctx)
	genv := nth(3, ctx)
	return alQuasiquote(alList(alSym("if"), alList(alSym("and"), alList(alSym("pairp"), alUnquote(args)), alList(alSym("pairp"), alList(alSym("cdr"), alUnquote(args))), alList(alSym("null"), alList(alSym("cddr"), alUnquote(args))), alList(alSym("fx="), alList(alSym("at"), alUnquote(genv), 16), 0)), alList(alSym("xae-bind-evaluated-pair"), alUnquote(ctx), alUnquote(names), alUnquote(body)), alList(alSym("xae-eval-call-slow"), alUnquoteSplice(ctx))))
}

// Keeps native numeric fast paths specialized and falls back to the original handler for type errors.
// macro
func xaeHotBinop(ctx any, op any, kind any, fallback any) any {
	a := alQuasiquote(alSym("lhs#"))
	b := alQuasiquote(alSym("rhs#"))
	g := alQuasiquote(alSym("ng#"))
	guard := func() any {
		__xar_case_k := kind
		switch __xar_case_k {
		case alSym("int"):
			return alQuasiquote(alList(alSym("and"), alList(alSym("numberp"), alUnquote(a)), alList(alSym("numberp"), alUnquote(b))))
		case alSym("float"):
			return alQuasiquote(alList(alSym("and"), alList(alSym("f64p"), alUnquote(a)), alList(alSym("f64p"), alUnquote(b))))
		case alSym("fix"):
			return alQuasiquote(alList(alSym("and"), alList(alSym("fixnump"), alUnquote(a)), alList(alSym("fixnump"), alUnquote(b))))
		default:
			panic("xae-hot-binop: unknown operand kind")
		}
	}()
	return alQuasiquote(alList(alSym("xae-hot-binary"), alUnquote(ctx), alList(alUnquote(a), alUnquote(b), alUnquote(g)), alList(alSym("if"), alUnquote(guard), alList(alSym("values"), alList(alUnquote(op), alUnquote(a), alUnquote(b)), alUnquote(g)), alList(alSym("values"), alList(alUnquote(fallback), alList(alSym("list"), alUnquote(a), alUnquote(b)), alUnquote(g)), alUnquote(g)))))
}

// Recognizes an explicit return annotation without consuming or normalizing its syntax.
// local
func xaeReturnArrowP(forms any) bool {
	return (pairp(forms) && symbolp(alHead(forms)) && alEqual(stringDowncase(alStr(alHead(forms))), "->"))
}

// Reads the type after an arrow while preserving the caller's missing-body diagnostic.
// local
func xaeReturnTypeWithBody(forms any, who string) any {
	if (pairp(alTail(forms)) && pairp(alTail(alTail(forms)))) {
		return alHead(alTail(forms))
	} else {
		return xaeRaise(alCat(who, " -> requires return type and body"))
	}
}

// Builds a closure from a lambda, validating its parameter and return annotations in the lexical type scope.
// local
func xaeEvalLambdaForm(args any, lenv any, genv any) (any, any) {
	if ((!pairp(args)) || (!pairp(alTail(args)))) {
		return xaeRaise("lambda requires params and body")
	} else {
		smap := xaeGenvStructs(genv)
		tsent := xaeLenvFind(alSym("__xa_tscope"), lenv)
		tpset := func() any { if (tsent == nil) { return map[any]any{} }; return alHead(alTail(tsent)) }()
		effset := func() any { if (tsent == nil) { return map[any]any{} }; return alTail(alTail(tsent)) }()
		pinfo := xaeParseLambdaParamsRest(alHead(args), "lambda", smap, tpset, effset)
		params := alHead(pinfo)
		restIdx := alTail(pinfo)
		after := alTail(args)
		hasRet := xaeReturnArrowP(after)
		rawret := func() any { if alTruthy(hasRet) { return xaeReturnTypeWithBody(after, "lambda") }; return nil }()
		rr := func() any { if alTruthy(hasRet) { return xaeT12eSplitLamRet(rawret, smap, tpset) }; return alCons(nil, nil) }()
		_rchk := func() any { if alTruthy(hasRet) { return xaeValidateRetTypeNobang(alHead(rr), smap, tpset, effset) }; return true }()
		_mvchk := func() any { if alTruthy(hasRet) { return xaeCheckRetValuesArity(alHead(rr), smap, tpset) }; return true }()
		body0 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
		body := xaeT12eWrapLamBody(alHead(args), alTail(rr), body0, smap, tpset)
		ptypes := xaeOptPts(xaeParamsPtypes(alHead(args), tpset, smap))
		rt := func() any { if alTruthy(hasRet) { return xaeLamRetMarker(alHead(rr), tpset, smap) }; return nil }()
		return xaeMakeLamClo(params, body, lenv, genv, ptypes, rt, restIdx), genv
	}
}

// Defines a global function with its validated signature, contracts, and trait constraints.
// local
func xaeEvalDefForm(args any, lenv any, genv any) (any, any) {
	if ((!pairp(args)) || (!pairp(alTail(args))) || (!pairp(alTail(alTail(args))))) {
		return xaeRaise("defun requires name, params, and body")
	} else {
		hinfo := xaeParseFnHdr(alHead(args))
		fname := alAt(hinfo, 0)
		_reserved := xaeChkReservedName(fname)
		smap := xaeGenvStructs(genv)
		_trm := xaeChkNotTraitMethod(fname, smap)
		cns := alAt(hinfo, 5)
		wcons := alVecGetOr(hinfo, 6, nil)
		_sh := xaeT18bChkHdrShorthand(alHead(args), alStr(fname), smap)
		_cns := xaeValidateConstraints(cns, alStr(fname), smap)
		_wcns := xaeT18bValidateWhereCons(wcons, alStr(fname), alAt(hinfo, 2), alAt(hinfo, 4), smap)
		tpset := func() any { if pairp(alHead(args)) { return alAt(hinfo, 2) }; return xaeImplicitTpset(smap) }()
		effset := alAt(hinfo, 4)
		pinfo := xaeParseParamsWithReqs(alHead(alTail(args)), "defun", smap, tpset, effset)
		params := alAt(pinfo, 0)
		preqs := alAt(pinfo, 1)
		restIdx := alAt(pinfo, 2)
		after := alTail(alTail(args))
		hasRet := xaeReturnArrowP(after)
		rawret := func() any { if alTruthy(hasRet) { return xaeReturnTypeWithBody(after, "defun") }; return nil }()
		rpair := func() any { if alTruthy(hasRet) { return xaeSplitRetRefinement(rawret, smap, tpset) }; return alCons(nil, nil) }()
		_retchk := func() any { if alTruthy(hasRet) { return xaeValidateAndExpandRetType(alHead(rpair), smap, tpset, effset) }; return true }()
		rpred := alTail(rpair)
		after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
		rem := xaeSplitDefunCap(after1, effset)
		cinfo := xaeSplitContractsLoop(rem, nil, nil, nil)
		reqs := append(preqs, alAt(cinfo, 0))
		ens0 := alAt(cinfo, 1)
		ens := func() any { if (rpred == nil) { return ens0 }; return alCons(rpred, ens0) }()
		decs := alAt(cinfo, 2)
		body := alAt(cinfo, 3)
		_bchk := xaeValidateExprsTypes(body, smap, tpset, effset)
		_qchk := xaeValidateExprsTypes(reqs, smap, tpset, effset)
		_echk := xaeValidateExprsTypes(ens, smap, tpset, effset)
		_dchk := xaeValidateExprsTypes(decs, smap, tpset, effset)
		_tcall := func() any {
			if (wcons == nil) {
				return xaeTcallChkBody(body, alHead(alTail(args)), tpset, cns, smap)
			} else {
				return xaeT15ChkDefHdrAndBody(
					alStr(fname),
					alAt(hinfo, 1),
					cns,
					wcons,
					alHead(alTail(args)),
					hasRet,
					alHead(rpair),
					body,
					smap,
				)
			}
		}()
		cbody := xaeTconWrapBody(body, xaeTconSpec(cns, alHead(alTail(args)), nil))
		clenv := func() any { if ((!(alLen(tpset) == 0)) || (!(alLen(effset) == 0))) { return alCons(alCons(alSym("__xa_tscope"), alCons(tpset, effset)), lenv) }; return lenv }()
		ptypes := xaeOptPts(xaeParamsPtypes(alHead(alTail(args)), tpset, smap))
		rt := func() any { if alTruthy(hasRet) { return xaeRetMarker(alHead(rpair), tpset, smap) }; return nil }()
		_vlinchk := xaeT21ChkSigAnchors(ptypes, rt)
		clo := xaeMakeCloTrc(
			params,
			cbody,
			clenv,
			genv,
			alStr(fname),
			reqs,
			ens,
			decs,
			ptypes,
			rt,
			restIdx,
			xaeCapsOfDef(
				after1,
				effset,
				alAt(hinfo, 3),
				alOr(hasRet, func() any { return xaeCapsTypedParamsP(alHead(alTail(args))) }),
				alHead(alTail(args)),
				wcons,
			),
		)
		ng0 := xaeEnvDefineGlobal(fname, clo, genv)
		ng := xaeXatRegisterDef(
			fname,
			cns,
			alHead(alTail(args)),
			tpset,
			hasRet,
			alHead(rpair),
			reqs,
			ens,
			decs,
			body,
			ng0,
		)
		return fname, ng
	}
}

// Recognizes a plain untyped let binding with exactly one initializer.
// macro
func xaeSimpleLetBindingP(binding any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("b#"), alUnquote(binding))), alList(alSym("and"), alList(alSym("pairp"), alSym("b#")), alList(alSym("symbolp"), alList(alSym("car"), alSym("b#"))), alList(alSym("pairp"), alList(alSym("cdr"), alSym("b#"))), alList(alSym("null"), alList(alSym("cddr"), alSym("b#"))))))
}

// Read a string byte directly when eligible; otherwise keep the builtin diagnostics.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotByteD(hd any, args any, lenv any, genv any, d int64) any {
	return xaeHotBinary(
		hd(args, lenv, genv, d),
		a(b, ng),
		func() any { if (stringp(a) && numberp(b) && (b >= 0) && (b < alLen(a))) { return alValues(alAt(a, b), ng) }; return alValues(xaeBByte([]any{a, b}, ng), ng) }(),
	)
}

// Evaluate only the selected if branch, preserving its tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalIfD(args any, lenv any, genv any, d int64) (any, any) {
	if ((!pairp(args)) ||
		(!pairp(alTail(args))) ||
		(pairp(alTail(alTail(args))) && (!(alTail(alTail(alTail(args))) == nil)))) {
		return xaeRaise("Malformed if")
	} else {
		cv, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
		if alTruthy(cv) {
			return xaeEvalRawD(alHead(alTail(args)), lenv, ng1, d)
		} else {
			rest2 := alTail(alTail(args))
			if pairp(rest2) {
				return xaeEvalRawD(alHead(rest2), lenv, ng1, d)
			} else {
				return nil, ng1
			}
		}
	}
}

// Fast-path unshadowed two- and three-argument addition in evaluation order.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotAddD(hd any, args any, lenv any, genv any, d int64) any {
	if (pairp(args) && pairp(alTail(args)) && alTruthy(xaeHotUnshadowedP(genv))) {
		r2 := alTail(alTail(args))
		if (r2 == nil) {
			return xaeBindEvaluatedPair(
				hd(args, lenv, genv, d),
				a(b, ng),
				func() any { if (numberp(a) && numberp(b)) { return alValues((a + b), ng) }; return alValues(xaeBAdd([]any{a, b}, ng), ng) }(),
			)
		} else if (pairp(r2) && (alTail(r2) == nil)) {
			return xaeBindEvaluatedPair(
				hd(args, lenv, genv, d),
				a(b, ng),
				func() any {
					c, ng3 := xaeEvalNtD(alHead(r2), lenv, ng, d)
					if (numberp(a) && numberp(b) && numberp(c)) {
						return alValues(((a + b) + c), ng3)
					} else {
						return alValues(xaeBAdd([]any{a, b, c}, ng3), ng3)
					}
				}(),
			)
		} else {
			return xaeEvalCallSlow(hd, args, lenv, genv, d)
		}
	} else {
		return xaeEvalCallSlow(hd, args, lenv, genv, d)
	}
}

// Fast-path numeric modulo without bypassing type or zero-divisor errors.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotModD(hd any, args any, lenv any, genv any, d int64) any {
	return xaeHotBinary(
		hd(args, lenv, genv, d),
		a(b, ng),
		func() any { if (numberp(a) && numberp(b) && (!(b == 0))) { return alValues(alMod(a, b), ng) }; return alValues(xaeBMod([]any{a, b}, ng), ng) }(),
	)
}

// Walk a list directly for eligible fixnum indices, retaining the general fallback.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotNthD(hd any, args any, lenv any, genv any, d int64) any {
	return xaeHotBinary(
		hd(args, lenv, genv, d),
		idx(lst, ng),
		func() any { if (numberp(idx) && alTruthy(xaeFix61p(idx))) { return alValues(func() any { if (idx < 0) { return nil }; return xaeNthWalk(idx, lst) }(), ng) }; return alValues(xaeBNth([]any{idx, lst}, ng), ng) }(),
	)
}

// Compare common scalar values directly and respect the current map representation.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotEqualD(hd any, args any, lenv any, genv any, d int64) any {
	return xaeHotBinary(
		hd(args, lenv, genv, d),
		a(b, ng),
		func() any {
			if (numberp(a) && numberp(b)) {
				return alValues((a == b), ng)
			} else if (alEq(a, b) && ((a == nil) || symbolp(a) || stringp(a))) {
				return alValues(true, ng)
			} else {
				return alValues(xaeEqualMode(a, b, xaeGenvPlainMapsP(ng)), ng)
			}
		}(),
	)
}

// Use the plain-map lookup fast path only for eligible maps and environments.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotMapGetD(hd any, args any, lenv any, genv any, d int64) any {
	return xaeHotBinary(
		hd(args, lenv, genv, d),
		m(k, ng),
		func() any { if (mapp(m) && (!alTruthy(xaeNanMapP(m))) && alTruthy(xaeGenvPlainMapsP(ng))) { return alValues(alMapGetOr(m, k, nil), ng) }; return alValues(xaeMapGetMode(m, k, ng), ng) }(),
	)
}

// Use the plain-map update fast path without changing operand order or fallback.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotMapPutD(hd any, args any, lenv any, genv any, d int64) (any, any) {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		(alTail(alTail(alTail(args))) == nil) &&
		alTruthy(xaeHotUnshadowedP(genv))) {
		m, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
		k, ng2 := xaeEvalNtD(alHead(alTail(args)), lenv, ng1, d)
		v, ng3 := xaeEvalNtD(alHead(alTail(alTail(args))), lenv, ng2, d)
		if (mapp(m) &&
			(!alTruthy(xaeNanMapP(m))) &&
			alTruthy(xaeGenvPlainMapsP(ng3)) &&
			(stringp(k) || symbolp(k) || numberp(k)) &&
			(numberp(v) || stringp(v) || symbolp(v) || (v == nil))) {
			return alPut(m, k, v), ng3
		} else {
			return xaeBMapPut([]any{m, k, v}, ng3), ng3
		}
	} else {
		return xaeEvalCallSlow(hd, args, lenv, genv, d)
	}
}

// Tail-call an evaluated callable directly when funcall is unshadowed.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotFuncallD(hd any, args any, lenv any, genv any, d int64) any {
	if (pairp(args) && alTruthy(xaeHotUnshadowedP(genv))) {
		fn, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
		return xaeCallFnDirectD(fn, alTail(args), lenv, ng1, d)
	} else {
		return xaeEvalCallSlow(hd, args, lenv, genv, d)
	}
}

// Tail-apply a callable after validating and flattening the evaluated arguments.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalHotApplyD(hd any, args any, lenv any, genv any, d int64) any {
	if (pairp(args) && pairp(alTail(args)) && alTruthy(xaeHotUnshadowedP(genv))) {
		fn, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
		if (alTail(alTail(args)) == nil) {
			lastL, ng2 := xaeEvalNtD(alHead(alTail(args)), lenv, ng1, d)
			_tot := xaeWalkApplyTail(lastL, 0, fn)
			return xaeApplyTailD(fn, lastL, ng2, d)
		} else {
			restVals, ng2 := xaeEvalArgsD(alTail(args), lenv, ng1, d)
			return xaeApplyTailD(fn, xaeFlattenApplyArgs(fn, restVals, nil, 0), ng2, d)
		}
	} else {
		return xaeEvalCallSlow(hd, args, lenv, genv, d)
	}
}

// Reject execution of opaque static C callbacks in the interpreter.
// local
func xaeEvalFfiCallback(args any) any {
	return xaeRaise(alCat("FFI error: cannot execute ffi-callback '", func() any { if (pairp(args) && symbolp(alHead(args))) { return alStr(alHead(args)) }; return "?" }(), "' in alien-eval interpreter (static C callbacks are an opaque !ffi effect; compile with --out-obj)"))
}

// Fast-path one or two simple parallel bindings, keeping the body in tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalLetD(args any, lenv any, genv any, d int64) any {
	if ((!pairp(args)) || (!pairp(alTail(args)))) {
		return xaeRaise("Malformed let")
	} else {
		bnds := alHead(args)
		if (pairp(bnds) && (alTail(bnds) == nil) && alTruthy(xaeSimpleLetBindingP(alHead(bnds)))) {
			b := alHead(bnds)
			v1 := alHead(b)
			val1, ng1 := xaeEvalNtD(alHead(alTail(b)), lenv, genv, d)
			return xaeEvalSeqD(alTail(args), alCons(alCons(v1, val1), lenv), xaeGenvMarkHotIf(v1, ng1), d)
		} else if (pairp(bnds) &&
			pairp(alTail(bnds)) &&
			(alTail(alTail(bnds)) == nil) &&
			alTruthy(xaeSimpleLetBindingP(alHead(bnds))) &&
			alTruthy(xaeSimpleLetBindingP(alHead(alTail(bnds)))) &&
			(!(alEq(alHead(alHead(bnds)), alHead(alHead(alTail(bnds)))))) &&
			(!(alEqual(stringDowncase(alStr(alHead(alHead(bnds)))), stringDowncase(alStr(alHead(alHead(alTail(bnds))))))))) {
			b1 := alHead(bnds)
			v1 := alHead(b1)
			b2 := alHead(alTail(bnds))
			v2 := alHead(b2)
			val1, ng1 := xaeEvalNtD(alHead(alTail(b1)), lenv, genv, d)
			val2, ng2 := xaeEvalNtD(alHead(alTail(b2)), lenv, ng1, d)
			ng3 := xaeGenvMarkHotIf(v2, xaeGenvMarkHotIf(v1, ng2))
			return xaeEvalSeqD(alTail(args), alCons(alCons(v2, val2), alCons(alCons(v1, val1), lenv)), ng3, d)
		} else {
			bodyEnv, ng1 := xaeEvalLetBndsD(bnds, lenv, genv, d, lenv, nil, "let")
			return xaeEvalSeqD(alTail(args), bodyEnv, ng1, d)
		}
	}
}

// Evaluate the parallel bindings before running their body in tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalParLetD(args any, lenv any, genv any, d int64) any {
	if ((!pairp(args)) || (!pairp(alTail(args)))) {
		return xaeRaise("Malformed par-let")
	} else {
		bodyEnv, ng1 := xaeEvalParLetBndsD(alHead(args), lenv, genv, d)
		return xaeEvalSeqD(alTail(args), bodyEnv, ng1, d)
	}
}

// Package evaluated arguments as zero, one, or multiple values.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalValuesD(args any, lenv any, genv any, d int64) any {
	vals, ng1 := xaeEvalArgsD(args, lenv, genv, d)
	if (vals == nil) {
		return alValues(nil, ng1)
	} else if (alTail(vals) == nil) {
		return alValues(alHead(vals), ng1)
	} else {
		return alValues(alCons(xaeMvSentinel, vals), ng1)
	}
}

// Unpack the producer values and tail-evaluate the body with typed bindings in scope.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalBindD(hd any, args any, lenv any, genv any, d int64) any {
	if ((!pairp(args)) || (!pairp(alTail(args))) || (!pairp(alTail(alTail(args))))) {
		return xaeRaise("mv-let requires vars, producer, and body")
	} else {
		smap := xaeGenvStructs(genv)
		tsent := xaeLenvFind(alSym("__xa_tscope"), lenv)
		tpset := func() any { if (tsent == nil) { return map[any]any{} }; return alHead(alTail(tsent)) }()
		effset := func() any { if (tsent == nil) { return map[any]any{} }; return alTail(alTail(tsent)) }()
		vars := xaeParseLambdaBindParams(alHead(args), stringDowncase(alStr(hd)), smap, tpset, effset)
		prodE := alHead(alTail(args))
		body := alTail(alTail(args))
		prod, ng1 := xaeEvalNtRawD(prodE, lenv, genv, d)
		mvals := func() any { if alTruthy(xaeMvp(prod)) { return alTail(prod) }; return []any{prod} }()
		nlenv := xaeBindMvVars(vars, mvals, lenv)
		ng2 := func() any { if ((xaeGenvHotRedef(ng1) == 0) && alTruthy(xaeAnyHotBiP(vars))) { return alPut(ng1, 16, 1) }; return ng1 }()
		_, ng3 := xaeT12CheckBindList(alHead(args), nlenv, ng2, stringDowncase(alStr(hd)))
		return xaeEvalSeqD(body, nlenv, ng3, d)
	}
}

// Evaluate the key once, then dispatch to a matching clause in tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalCaseD(args any, lenv any, genv any, d int64) any {
	if (!pairp(args)) {
		return xaeRaise("case requires a key expression")
	} else {
		kv, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
		return xaeEvalCaseClausesD(kv, alTail(args), lenv, ng1, d)
	}
}

// Extend the environment sequentially before tail-evaluating the body.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalLetstarD(args any, lenv any, genv any, d int64) any {
	if ((!pairp(args)) || (!pairp(alTail(args)))) {
		return xaeRaise("let* requires bindings and body")
	} else {
		nlenv, ng1 := xaeEvalLetstarBndsD(alHead(args), lenv, genv, d)
		return xaeEvalSeqD(alTail(args), nlenv, ng1, d)
	}
}

// Allocate an evaluator cache identity and capture the deferred expression.
// local
func xaeEvalFutureForm(args any, lenv any, genv any) (any, any) {
	if (pairp(args) && (alTail(args) == nil)) {
		fc := xaeGenvFcache(genv)
		fid := alHead(fc)
		ng := xaeGenvWithFcache(genv, alCons(alWrap((fid + 1)), alTail(fc)))
		return xaeMakeFutureId(fid, xaeMakeClo(nil, []any{alHead(args)}, lenv, genv, "<future>")), ng
	} else {
		return xaeRaise("future expects 1 arg")
	}
}

// Expand quasiquote with synchronized depth and restore the threaded depth afterwards.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalQuasiquoteD(args any, lenv any, genv any, d int64) (any, any) {
	if (pairp(args) && (alTail(args) == nil)) {
		gSync := xaeSyncDepth(genv, d)
		v, ng1 := xaeEvalQq(alHead(args), 0, lenv, gSync)
		return v, xaeUnsyncDepth(genv, gSync, ng1)
	} else {
		return xaeRaise("quasiquote expects 1 arg")
	}
}

// Validate pipeline steps before evaluation and keep the final step in tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalThreadD(args any, lenv any, genv any, d int64) any {
	if ((!pairp(args)) || (!alTruthy(xaeProperListP(args)))) {
		return xaeRaise("Syntax error: ->> requires at least 1 argument")
	} else if (alTail(args) == nil) {
		return xaeEvalRawD(alHead(args), lenv, genv, d)
	} else {
		_chk := xaeThreadValidateSteps(alTail(args))
		v0, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
		return xaeEvalThreadStepsD(alTail(args), v0, lenv, ng1, d)
	}
}

// Run the evaluator catch boundary with synchronized depth and restore it on return, together with the capability
// context (a `return-val` may unwind out of a callee that narrowed it).
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalCatchReturnD(args any, lenv any, genv any, d int64) (any, any) {
	gSync := xaeSyncDepth(genv, d)
	v, ng1 := xaeEvalCatch(args, lenv, gSync)
	return v, xaeGenvWithCaps(xaeUnsyncDepth(genv, gSync, ng1), xaeGenvCaps(genv))
}

// Declare an extern-c binding whose body reports unsupported foreign execution. Every declaration of one binding must
// name the same C symbol and parameter and return types (the compiler's `xa-ffi-validate-externs-loop` rule), recorded
// under `__xae_ffi:<name>`, and may not take a generated newtype helper's name.
// local
func xaeEvalExternC(args any, genv any) (any, any) {
	if (!(pairp(args) && symbolp(alHead(args)) && pairp(alTail(args)) && stringp(alHead(alTail(args))))) {
		return xaeRaise("FFI error: malformed extern-c form; expected (extern-c alien-name \"c_sym\" ((p ty) ...) -> ret)")
	} else {
		aname := alHead(args)
		csym := alHead(alTail(args))
		_rsv := xaeChkReservedName(aname)
		_trm := xaeChkNotTraitMethod(aname, xaeGenvStructs(genv))
		key := alCat("__xae_ffi:", stringDowncase(alStr(aname)))
		tl := alTail(alTail(args))
		sig := []any{
			csym,
			func() any { if (pairp(tl) && pairp(alTail(tl)) && pairp(alTail(alTail(tl)))) { return nth(2, tl) }; return nil }(),
			xaeFfiParamTypes(func() any { if pairp(tl) { return alHead(tl) }; return nil }(), nil),
		}
		prev := alMapGetOr(xaeGenvStructs(genv), alSym(key), nil)
		_dup := func() any { if ((prev == nil) || alEqual(prev, sig)) { return true }; return xaeRaise(alCat("FFI error: duplicate extern-c binding ", alStr(aname), " with a different C symbol or signature")) }()
		_nth := xaeT21aChkExternName(aname, xaeGenvStructs(genv))
		msg := alCat("FFI error: cannot execute extern-c function '", alStr(aname), "' (\"", csym, "\") in alien-eval interpreter (compile with --out-obj)")
		clo := xaeMakeCloTr(
			[]any{alSym("_ffi_args")},
			[]any{[]any{alSym("error"), msg}},
			nil,
			genv,
			alStr(aname),
			nil,
			nil,
			nil,
			nil,
			nil,
			0,
		)
		ng := xaeEnvDefineGlobal(aname, clo, genv)
		return aname, xaeGenvWithStructs(ng, xaeXatPut(xaeGenvStructs(ng), key, sig))
	}
}

// The types of an extern-c parameter list `((p ty) ...)`, in order (names do not take part in a signature).
func xaeFfiParamTypes(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		return xaeFfiParamTypes(
			alTail(ps),
			alCons(func() any { if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) { return alHead(alTail(alHead(ps))) }; return alHead(ps) }(), acc),
		)
	}
}

// Validate the export-c shape without executing any foreign code.
// local
func xaeEvalExportC(args any, genv any) (any, any) {
	if (!(pairp(args) && stringp(alHead(args)) && pairp(alTail(args)) && symbolp(alHead(alTail(args))))) {
		return xaeRaise("FFI error: malformed export-c form; expected (export-c \"c_sym\" alien-fn ((p ty) ...) -> ret)")
	} else {
		return nil, genv
	}
}

// Validate the constrained-generic check against the current environment.
// local
func xaeEvalTraitCheckForm(args any, lenv any, genv any) (any, any) {
	xaeTconCheck(
		func() any { if (pairp(args) && pairp(alHead(args)) && pairp(alTail(alHead(args)))) { return alHead(alTail(alHead(args))) }; return nil }(),
		lenv,
		genv,
	)
	return true, genv
}

// Validate match clauses after evaluating the scrutinee and tail-dispatch to the selected arm.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalMatchD(args any, lenv any, genv any, d int64) any {
	if (!pairp(args)) {
		return xaeRaise("match requires a scrutinee expression")
	} else {
		scrut, ng1 := xaeEvalNtD(alHead(args), lenv, genv, d)
		cls := alTail(args)
		smap := xaeGenvStructs(ng1)
		mode := func() any { if alTruthy(xaeT18TypedMatchP(cls, smap)) { return alSym("typed") }; return xaeIsAdtMatchP(cls, smap) }()
		xaeValidateMatchClauses(cls, ng1, mode, xaeT18LenvTpset(lenv))
		return xaeEvalMatchClausesD(scrut, cls, lenv, ng1, mode, d)
	}
}

// Dispatch internal builtin names after evaluating operands in order.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalInternalBuiltinD(hd any, args any, lenv any, genv any, d int64) any {
	argVals, ng1 := xaeEvalArgsD(args, lenv, genv, d)
	s := alStr(hd)
	return xaeDispatchBuiltinD(alSym(alSub(s, 8, alLen(s))), argVals, ng1, d)
}

// True iff `hd` is neither lexically shadowed in `lenv` nor globally redefined away from its builtin descriptor.
// local
func xaeUnshadowedBuiltinP(hd AlSym, lenv any, genv any) bool {
	return ((xaeLenvFind(hd, lenv) == nil) &&
		alTruthy(func() any {
			g := alMapGetOr(xaeGenvBindings(genv), hd, nil)
			return alAnd(
				functionp(g),
				func() any {
					return func() any {
						desc := g()
						return (vecp(desc) &&
							(alLen(desc) >= 2) &&
							alEq(alAt(desc, 0), alSym("xae-builtin")) &&
							alEq(alAt(desc, 1), hd))
					}()
				},
			)
		}()))
}

// Mask a literal BigInt shift count only when `hd` still resolves to the unshadowed builtin.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalLiteralShiftD(hd any, args any, lenv any, genv any, d int64) any {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		(alTail(alTail(args)) == nil) &&
		numberp(alHead(alTail(args))) &&
		(!alTruthy(xaeFix61p(alHead(alTail(args))))) &&
		alTruthy(xaeUnshadowedBuiltinP(hd, lenv, genv))) {
		return xaeEvalRawD([]any{hd, alHead(args), alMod(alHead(alTail(args)), 64)}, lenv, genv, d)
	} else {
		return xaeEvalCallSlow(hd, args, lenv, genv, d)
	}
}

// Dense integer jump-table dispatch (codes 1..65 from `genv` slot 19) for all secondary hot builtins and special forms.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalSpecialCodeD(code int64, hd any, args any, lenv any, genv any, d int64) any {
	__xar_case_k := code
	switch __xar_case_k {
	case 1:
		return xaeEvalHotByteD(hd, args, lenv, genv, d)
	case 2:
		return xaeEvalHotModD(hd, args, lenv, genv, d)
	case 3:
		return xaeHotBinop(hd(args, lenv, genv, d), Star, int, xaeBMul)
	case 4:
		return xaeHotBinop(hd(args, lenv, genv, d), Lt, int, xaeBLt)
	case 5:
		return xaeHotBinop(hd(args, lenv, genv, d), Gt, int, xaeBGt)
	case 6:
		return xaeHotBinop(hd(args, lenv, genv, d), LtEq, int, xaeBLe)
	case 7:
		return xaeHotBinop(hd(args, lenv, genv, d), GtEq, int, xaeBGe)
	case 8:
		return xaeHotUnary(hd(args, lenv, genv, d), a, xaeSafeCar(xaeSafeCdr(a, "cadr"), "cadr"))
	case 9:
		return xaeHotUnary(hd(args, lenv, genv, d), a, xaeSafeCdr(xaeSafeCdr(a, "cddr"), "cddr"))
	case 10:
		return xaeEvalHotNthD(hd, args, lenv, genv, d)
	case 11:
		return xaeHotUnary(hd(args, lenv, genv, d), a, numberp(a))
	case 12:
		return xaeHotUnary(hd(args, lenv, genv, d), a, symbolp(a))
	case 13:
		return xaeHotUnary(hd(args, lenv, genv, d), a, pairp(a))
	case 14:
		return xaeHotUnary(hd(args, lenv, genv, d), a, stringp(a))
	case 15:
		return xaeEvalHotEqualD(hd, args, lenv, genv, d)
	case 16:
		return xaeEvalHotMapGetD(hd, args, lenv, genv, d)
	case 17:
		return xaeEvalHotMapPutD(hd, args, lenv, genv, d)
	case 18:
		return xaeHotBinop(hd(args, lenv, genv, d), fxStar, fix, xaeBFxMul)
	case 19:
		if alTruthy(xaeHotUnshadowedP(genv)) {
			return xaeEvalArgsD(args, lenv, genv, d)
		} else {
			return xaeEvalCallSlow(hd, args, lenv, genv, d)
		}
	case 20:
		return xaeHotUnary(hd(args, lenv, genv, d), a, (a == nil))
	case 21:
		return xaeHotBinary(hd(args, lenv, genv, d), a(b, ng2), alValues(alEq(a, b), ng2))
	case 22:
		return xaeEvalHotFuncallD(hd, args, lenv, genv, d)
	case 23:
		return xaeEvalHotApplyD(hd, args, lenv, genv, d)
	case 24:
		return xaeHotBinop(hd(args, lenv, genv, d), f64Plus, float, xaeBF64Add)
	case 25:
		return xaeHotBinop(hd(args, lenv, genv, d), f64, float, xaeBF64Sub)
	case 26:
		return xaeHotBinop(hd(args, lenv, genv, d), fxGt, fix, xaeBFxGt)
	case 27:
		return xaeHotBinop(hd(args, lenv, genv, d), fxLtEq, fix, xaeBFxLe)
	case 28:
		return xaeHotBinop(hd(args, lenv, genv, d), fxGtEq, fix, xaeBFxGe)
	case 29:
		if (pairp(args) && (alTail(args) == nil)) {
			return alValues(alHead(args), genv)
		} else {
			return xaeRaise("quote expects 1 arg")
		}
	case 30:
		return xaeEvalFfiCallback(args)
	case 31:
		return xaeEvalParLetD(args, lenv, genv, d)
	case 32:
		return xaeEvalValuesD(args, lenv, genv, d)
	case 33:
		return xaeEvalBindD(hd, args, lenv, genv, d)
	case 34:
		return xaeEvalSeqD(args, lenv, genv, d)
	case 35:
		return xaeEvalWithArenaD(args, lenv, genv, d)
	case 36:
		return xaeEvalAndD(args, lenv, genv, d)
	case 37:
		return xaeEvalOrD(args, lenv, genv, d)
	case 38:
		return xaeEvalCondClausesD(args, lenv, genv, d)
	case 39:
		return xaeEvalCaseD(args, lenv, genv, d)
	case 40:
		return xaeEvalLambdaForm(args, lenv, genv)
	case 41:
		return xaeEvalLetstarD(args, lenv, genv, d)
	case 42:
		return xaeEvalFutureForm(args, lenv, genv)
	case 43:
		return xaeEvalQuasiquoteD(args, lenv, genv, d)
	case 44:
		return xaeRaise("unquote (,) outside quasiquote")
	case 45:
		return xaeRaise("unquote-splicing (,@) outside quasiquote")
	case 46:
		return xaeEvalThreadD(args, lenv, genv, d)
	case 47:
		return xaeRaise(alCat("Pure error: Alien is strictly pure; ", alStr(hd), " is not supported"))
	case 48:
		return xaeEvalCatchReturnD(args, lenv, genv, d)
	case 49:
		gSync := xaeSyncDepth(genv, d)
		v, ng1 := func() any { if pairp(args) { return xaeEvalRaw(alHead(args), lenv, gSync) }; return alValues(nil, gSync) }()
		if alTruthy(xaeGenvBarrier(ng1)) {
			return xaeRaise("return-val outside catch-return")
		} else {
			alReturnVal([]any{xaeRetSentinel, v, ng1})
		}
	case 50:
		xaeCheckSymList(args, "export")
		return alValues(nil, genv)
	case 51:
		return xaeEvalNontopDeclD(hd, args, lenv, genv, d)
	case 52:
		return xaeT18bEvalPackDynD(args, lenv, genv, d)
	case 53:
		return xaeEvalTraitCheckForm(args, lenv, genv)
	case 54:
		return xaeT12eEvalRefAllD(args, lenv, genv, d)
	case 55:
		return xaeT21aEvalNtOkP(args, lenv, genv, d)
	case 56:
		if (alTruthy(xaeLenvFind(hd, lenv)) || alHas(alAt(genv, 0), hd)) {
			return xaeEvalCallSlow(hd, args, lenv, genv, d)
		} else if (pairp(args) && pairp(alTail(args))) {
			return xaeRaise("newtype: a newtype declaration is only allowed at top level or directly inside a module")
		} else {
			return xaeEvalNontopDeclD(hd, args, lenv, genv, d)
		}
	case 57:
		return xaeEvalMatchD(args, lenv, genv, d)
	case 58:
		return xaeEvalRecvMatchD(
			args,
			lenv,
			func() any { if alEq(alAt(genv, 17), alSym("plain-maps")) { return alPut(genv, 17, nil) }; return genv }(),
			d,
		)
	case 59:
		return xaeT18EvalSomeD(stringDowncase(alStr(hd)), args, lenv, genv, d)
	case 60:
		return xaeT18EvalIfmatchD(stringDowncase(alStr(hd)), args, lenv, genv, d)
	case 61:
		return xaeRaise("Module error: module must be at top level")
	case 62:
		return xaeRaise("Module error: (import ...) is only allowed at top level or inside (module ...)")
	case 63:
		return alValues(alApply(vec, args), genv)
	case 64:
		return xaeEvalInternalBuiltinD(hd, args, lenv, genv, d)
	case 65:
		return xaeEvalLiteralShiftD(hd, args, lenv, genv, d)
	default:
		return xaeEvalCallSlow(hd, args, lenv, genv, d)
	}
}

// Dispatches the top 12 hottest forms inline and routes all other symbols in O(1) via `genv` slot 19 jump table.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalSpecialD(hd any, args any, lenv any, genv any, d int64) any {
	__xar_case_k := hd
	switch __xar_case_k {
	case alSym("if"):
		return xaeEvalIfD(args, lenv, genv, d)
	case alSym("="):
		return xaeHotBinop(hd(args, lenv, genv, d), Eq, int, xaeBNumEq)
	case alSym("-"):
		return xaeHotBinop(hd(args, lenv, genv, d), v_, int, xaeBSub)
	case alSym("+"):
		return xaeEvalHotAddD(hd, args, lenv, genv, d)
	case alSym("let"):
		return xaeEvalLetD(args, lenv, genv, d)
	case alSym("fx+"):
		return xaeHotBinop(hd(args, lenv, genv, d), fxPlus, fix, xaeBFxAdd)
	case alSym("fx-"):
		return xaeHotBinop(hd(args, lenv, genv, d), fx, fix, xaeBFxSub)
	case alSym("fx="):
		return xaeHotBinop(hd(args, lenv, genv, d), fxEq, fix, xaeBFxEq)
	case alSym("fx<"):
		return xaeHotBinop(hd(args, lenv, genv, d), fxLt, fix, xaeBFxLt)
	case alSym("fx<="):
		return xaeHotBinop(hd(args, lenv, genv, d), fxLtEq, fix, xaeBFxLe)
	case alSym("cons"):
		return xaeHotBinary(hd(args, lenv, genv, d), a(b, ng2), alValues(alCons(a, b), ng2))
	case alSym("car"):
		return xaeHotUnary(hd(args, lenv, genv, d), a, xaeSafeCar(a, "car"))
	case alSym("cdr"):
		return xaeHotUnary(hd(args, lenv, genv, d), a, xaeSafeCdr(a, "cdr"))
	default:
		code := alMapGetOr(alAt(genv, 19), hd, 0)
		if (code == 0) {
			return xaeEvalCallSlow(hd, args, lenv, genv, d)
		} else {
			return xaeEvalSpecialCodeD(code, hd, args, lenv, genv, d)
		}
	}
}

// Short-circuiting logical conjunction threading unboxed depth `d` and preserving tail position on the final form.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalAndD(args any, lenv any, genv any, d int64) any {
	if (args == nil) {
		return alValues(true, genv)
	} else if (alTail(args) == nil) {
		return xaeEvalRawD(alHead(args), lenv, genv, d)
	} else {
		v, ng := xaeEvalNtD(alHead(args), lenv, genv, d)
		if (v == nil) {
			return alValues(nil, ng)
		} else {
			return xaeEvalAndD(alTail(args), lenv, ng, d)
		}
	}
}

// Short-circuiting logical disjunction threading unboxed depth `d` and preserving tail position on the final form.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalOrD(args any, lenv any, genv any, d int64) any {
	if (args == nil) {
		return alValues(nil, genv)
	} else if (alTail(args) == nil) {
		return xaeEvalRawD(alHead(args), lenv, genv, d)
	} else {
		v, ng := xaeEvalNtD(alHead(args), lenv, genv, d)
		if alTruthy(v) {
			return alValues(v, ng)
		} else {
			return xaeEvalOrD(alTail(args), lenv, ng, d)
		}
	}
}

// Evaluates cond clauses sequentially with explicit unboxed depth `d` and tail-position body evaluation.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalCondClausesD(cls any, lenv any, genv any, d int64) any {
	if (cls == nil) {
		return alValues(nil, genv)
	} else if pairp(cls) {
		cl := alHead(cls)
		if (!pairp(cl)) {
			return xaeRaise("Empty cond clause")
		} else {
			tst := alHead(cl)
			body := alTail(cl)
			if (symbolp(tst) && alTruthy(xaeCondDefaultP(tst, lenv, genv))) {
				if (body == nil) {
					return alValues(true, genv)
				} else {
					return xaeEvalSeqD(body, lenv, genv, d)
				}
			} else {
				cv, ng := xaeEvalNtD(tst, lenv, genv, d)
				if alTruthy(cv) {
					if (body == nil) {
						return alValues(cv, ng)
					} else {
						return xaeEvalSeqD(body, lenv, ng, d)
					}
				} else {
					return xaeEvalCondClausesD(alTail(cls), lenv, ng, d)
				}
			}
		}
	} else {
		return xaeRaise("Malformed cond clauses")
	}
}

// Converts a parsed vector literal #(e0 ...) into a proper list of elements for AOT-parity case datum lists.
func xaeVecToList(v []any, i int64, n int64, acc []any) []any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaeVecToList(v, alWrap((i + 1)), n, alCons(alAt(v, i), acc))
	}
}

// Dispatches case clauses in order with explicit unboxed depth `d` and tail-position body evaluation.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalCaseClausesD(key any, cls any, lenv any, genv any, d int64) any {
	if (cls == nil) {
		return alValues(nil, genv)
	} else if pairp(cls) {
		cl := alHead(cls)
		if (!pairp(cl)) {
			return xaeRaise("Empty or malformed case clause")
		} else {
			chd0 := alHead(cl)
			chd := func() any { if alTruthy(xaeVecp(chd0)) { return alCons(alSym("__xa_vec_lit"), xaeVecToList(chd0, 0, alLen(chd0), nil)) }; return chd0 }()
			cbody := alTail(cl)
			hit := func() any {
				if (alEq(chd, alSym("else")) || alEq(chd, true)) {
					return true
				} else if alTruthy(xaeCaseFloatKeyP(chd)) {
					return xaeRaise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)")
				} else if pairp(chd) {
					return xaeCaseMatchList(key, xaeCaseCheckDatums(chd))
				} else if (chd == nil) {
					return nil
				} else {
					return xaeEqual(key, chd)
				}
			}()
			if alTruthy(hit) {
				if (cbody == nil) {
					return alValues(nil, genv)
				} else {
					return xaeEvalSeqD(cbody, lenv, genv, d)
				}
			} else {
				return xaeEvalCaseClausesD(key, alTail(cls), lenv, genv, d)
			}
		}
	} else {
		return xaeRaise("Malformed case clauses")
	}
}

// Evaluates quasiquoted vector elements at nesting depth, handling ,@ splicing at depth 0.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalQqVecLoop(v any, i any, n any, depth any, lenv any, genv any, acc any) (any, any) {
	if (i >= n) {
		return alApply(vec, reverse(acc)), genv
	} else {
		el := alAt(v, i)
		if ((depth == 0) && pairp(el) && alEq(alHead(el), alSym("unquote-splicing"))) {
			if (!(pairp(alTail(el)) && (alTail(alTail(el)) == nil))) {
				return xaeRaise("Malformed unquote-splicing: expects 1 argument")
			} else {
				sp, ng1 := xaeEvalNt(alHead(alTail(el)), lenv, genv)
				xaeCheckProperList(sp, "unquote-splicing")
				return xaeEvalQqVecLoop(v, alWrap((i + 1)), n, depth, lenv, ng1, append(reverse(sp), acc))
			}
		} else {
			ev, ng1 := xaeEvalQq(el, depth, lenv, genv)
			return xaeEvalQqVecLoop(v, alWrap((i + 1)), n, depth, lenv, ng1, alCons(ev, acc))
		}
	}
}

// Evaluates quasiquoted __xa_vec_lit element list at nesting depth, handling ,@ splicing at depth 0.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalQqVeclitLoop(xs any, depth any, lenv any, genv any, acc any) any {
	if (xs == nil) {
		return alValues(alApply(vec, reverse(acc)), genv)
	} else if (!pairp(xs)) {
		return xaeRaise("Malformed vector literal")
	} else {
		el := alHead(xs)
		rest := alTail(xs)
		if ((depth == 0) && pairp(el) && alEq(alHead(el), alSym("unquote-splicing"))) {
			if (!(pairp(alTail(el)) && (alTail(alTail(el)) == nil))) {
				return xaeRaise("Malformed unquote-splicing: expects 1 argument")
			} else {
				sp, ng1 := xaeEvalNt(alHead(alTail(el)), lenv, genv)
				xaeCheckProperList(sp, "unquote-splicing")
				return xaeEvalQqVeclitLoop(rest, depth, lenv, ng1, append(reverse(sp), acc))
			}
		} else {
			ev, ng1 := xaeEvalQq(el, depth, lenv, genv)
			return xaeEvalQqVeclitLoop(rest, depth, lenv, ng1, alCons(ev, acc))
		}
	}
}

// Evaluates quasiquote templates tracking nesting depth for nested `, ,, and ,@ forms and vector literals.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalQq(form any, depth any, lenv any, genv any) any {
	if vecp(form) {
		return xaeEvalQqVecLoop(form, 0, alLen(form), depth, lenv, genv, nil)
	} else if (!pairp(form)) {
		return alValues(form, genv)
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if alEq(hd, alSym("__xa_vec_lit")) {
			return xaeEvalQqVeclitLoop(tl, depth, lenv, genv, nil)
		} else if alEq(hd, alSym("unquote")) {
			if (!(pairp(tl) && (alTail(tl) == nil))) {
				return xaeRaise("Malformed unquote: expects 1 argument")
			} else if (depth == 0) {
				return xaeEvalNt(alHead(tl), lenv, genv)
			} else {
				v, ng := xaeEvalQq(alHead(tl), alWrap((depth - 1)), lenv, genv)
				return alValues([]any{alSym("unquote"), v}, ng)
			}
		} else if alEq(hd, alSym("unquote-splicing")) {
			if (!(pairp(tl) && (alTail(tl) == nil))) {
				return xaeRaise("Malformed unquote-splicing: expects 1 argument")
			} else if (depth == 0) {
				return xaeRaise("unquote-splicing (,@) only valid inside list quasiquote")
			} else {
				v, ng := xaeEvalQq(alHead(tl), alWrap((depth - 1)), lenv, genv)
				return alValues([]any{alSym("unquote-splicing"), v}, ng)
			}
		} else if alEq(hd, alSym("quasiquote")) {
			if (!(pairp(tl) && (alTail(tl) == nil))) {
				return xaeRaise("Malformed quasiquote: expects 1 argument")
			} else {
				v, ng := xaeEvalQq(alHead(tl), alWrap((depth + 1)), lenv, genv)
				return alValues([]any{alSym("quasiquote"), v}, ng)
			}
		} else if ((depth == 0) && pairp(hd) && alEq(alHead(hd), alSym("unquote-splicing"))) {
			if (!(pairp(alTail(hd)) && (alTail(alTail(hd)) == nil))) {
				return xaeRaise("Malformed unquote-splicing: expects 1 argument")
			} else {
				sp, ng1 := xaeEvalNt(alHead(alTail(hd)), lenv, genv)
				xaeCheckProperList(sp, "unquote-splicing")
				rest, ng2 := xaeEvalQq(tl, 0, lenv, ng1)
				return alValues(append(sp, rest), ng2)
			}
		} else {
			a, ng1 := xaeEvalQq(hd, depth, lenv, genv)
			d, ng2 := xaeEvalQq(tl, depth, lenv, ng1)
			return alValues(alCons(a, d), ng2)
		}
	}
}

// Returns true iff a value is nil or a nil-terminated pair chain.
func xaeProperListP(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return xaeProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Rejects special forms and reserved keywords as ->> thread-last step heads for compiler parity.
func xaeThreadBadHeadP(hn any) any {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "if-some") ||
		alEqual(hn, "when-some") ||
		alEqual(hn, "if-match") ||
		alEqual(hn, "when-match") ||
		alEqual(hn, "let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "lambda") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "newtype") ||
		alEqual(hn, "module") ||
		alEqual(hn, "trait") ||
		alEqual(hn, "impl") ||
		alEqual(hn, "pack-dyn") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "defvar") ||
		alEqual(hn, "while") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "values") ||
		alEqual(hn, "future") ||
		alEqual(hn, "map") ||
		alEqual(hn, "->>"))
}

// Validates that a single ->> pipeline step is a callable symbol or proper list with an allowed head.
func xaeThreadValidateStep(step any) any {
	if symbolp(step) {
		if ((step == nil) || alTruthy(xaeThreadBadHeadP(stringDowncase(alStr(step))))) {
			return xaeRaise(alCat("Invalid ->> step: ", xaeFormatSexp(step)))
		} else {
			return true
		}
	} else if (pairp(step) && alTruthy(xaeProperListP(step))) {
		shd := alHead(step)
		if (pairp(shd) ||
			(symbolp(shd) && (!(shd == nil)) && (!alTruthy(xaeThreadBadHeadP(stringDowncase(alStr(shd))))))) {
			return true
		} else {
			return xaeRaise(alCat("Invalid ->> step: ", xaeFormatSexp(step)))
		}
	} else {
		return xaeRaise(alCat("Invalid ->> step: ", xaeFormatSexp(step)))
	}
}

// Validates every step in a ->> pipeline before evaluating its seed expression.
func xaeThreadValidateSteps(steps any) any {
	if (steps == nil) {
		return true
	} else {
		xaeThreadValidateStep(alHead(steps))
		return xaeThreadValidateSteps(alTail(steps))
	}
}

// Rewrites one ->> step by appending the quoted prior result as its final argument.
func xaeThreadBuildStep(step any, val any) any {
	_chk := xaeThreadValidateStep(step)
	qval := []any{alSym("quote"), val}
	if symbolp(step) {
		return []any{step, qval}
	} else {
		return append(step, []any{qval})
	}
}

// Evaluates a ->> pipeline step-by-step with explicit unboxed depth `d`, preserving tail position on the final step.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalThreadStepsD(steps any, val any, lenv any, genv any, d int64) any {
	if (alTail(steps) == nil) {
		return xaeEvalRawD(xaeThreadBuildStep(alHead(steps), val), lenv, genv, d)
	} else {
		nv, ng1 := xaeEvalNtD(xaeThreadBuildStep(alHead(steps), val), lenv, genv, d)
		return xaeEvalThreadStepsD(alTail(steps), nv, lenv, ng1, d)
	}
}

// Core tail-position expression evaluator threading unboxed depth `d` with inline 2-frame lexical hit fast path.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalRawD(expr any, lenv any, genv any, d int64) any {
	if symbolp(expr) {
		if (pairp(lenv) && alEq(alHead(alHead(lenv)), expr)) {
			return alValues(alTail(alHead(lenv)), genv)
		} else if (pairp(lenv) && pairp(alTail(lenv)) && alEq(alHead(alHead(alTail(lenv))), expr)) {
			return alValues(alTail(alHead(alTail(lenv))), genv)
		} else {
			v := xaeEnvLookup(expr, lenv, genv)
			return alValues(func() any { if alTruthy(functionp(v)) { return xaeChkNotTraitValue(expr, v) }; return v }(), genv)
		}
	} else if (!pairp(expr)) {
		return alValues(expr, genv)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if symbolp(hd) {
			return xaeEvalSpecialD(hd, args, lenv, genv, d)
		} else {
			fn, ng1 := xaeEvalNtD(hd, lenv, genv, d)
			argVals, ng2 := xaeEvalArgsD(args, lenv, ng1, d)
			return xaeApplyTailD(fn, argVals, ng2, d)
		}
	}
}

// Core tail-position expression evaluator returning raw values (including multi-value envelopes) and updated genv.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalRaw(expr any, lenv any, genv any) any {
	return xaeEvalRawD(expr, lenv, genv, xaeGenvDepth(genv))
}

// Evaluates a top-level progn body sequentially, dispatching nested top-level type declarations via xae-eval.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalTopProgn(forms any, genv any, last any) (any, any) {
	if (forms == nil) {
		return last, genv
	} else {
		v, ng := xaeEval(alHead(forms), genv)
		return xaeEvalTopProgn(alTail(forms), ng, v)
	}
}

// Whether `hd` heads a definition, struct, data, trait, impl or FFI declaration, which only top level declares.
func xaeTopDeclHeadP(hd any) bool {
	__xar_case_k := hd
	switch __xar_case_k {
	case alSym("defun"), alSym("defun-local"), alSym("def"), alSym("def-"), alSym("extern-c"), alSym("export-c"), alSym("defstruct"), alSym("struct"), alSym("data"), alSym("trait"), alSym("impl"):
		return true
	default:
		return nil
	}
}

// Runs a top-level declaration (`xae-top-decl-head-p`) with its handler.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalTopDecl(hd any, args any, genv any) any {
	__xar_case_k := hd
	switch __xar_case_k {
	case alSym("defun"), alSym("defun-local"), alSym("def"), alSym("def-"):
		return xaeEvalDefForm(args, nil, genv)
	case alSym("extern-c"):
		return xaeEvalExternC(args, genv)
	case alSym("export-c"):
		return xaeEvalExportC(args, genv)
	case alSym("defstruct"), alSym("struct"):
		return xaeEvalDefstruct(args, genv)
	case alSym("data"):
		return xaeEvalData(args, genv)
	case alSym("trait"):
		return xaeEvalTrait(args, genv)
	default:
		return xaeEvalImpl(args, genv)
	}
}

// A declaration head below top level declares nothing: the compiler reads the form as a call, so a local or global
// function of that name is called and an unbound head raises the compiler's own diagnostic.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalNontopDeclD(hd any, args any, lenv any, genv any, d int64) any {
	if (alTruthy(xaeLenvFind(hd, lenv)) || alHas(xaeGenvBindings(genv), hd)) {
		return xaeEvalCallSlow(hd, args, lenv, genv, d)
	} else {
		return xaeRaise(alCat("Unbound variable: ", alStr(hd)))
	}
}

// Top-level single-value expression evaluator in an empty lexical environment, dispatching top-level declarations.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEval(expr any, genv any) any {
	if (pairp(expr) && symbolp(alHead(expr)) && alEq(alHead(expr), alSym("type"))) {
		return xaeEvalType(alTail(expr), genv)
	} else if (pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEq(alHead(expr), alSym("progn")) &&
		alTruthy(xaeProperListP(expr))) {
		return xaeEvalTopProgn(alTail(expr), genv, nil)
	} else if (pairp(expr) && symbolp(alHead(expr)) && alTruthy(xaeTopDeclHeadP(alHead(expr)))) {
		return xaeEvalTopDecl(alHead(expr), alTail(expr), genv)
	} else {
		smap := xaeGenvStructs(genv)
		if ((!alTruthy(xaeXatDeclHeadP(expr))) &&
			((!(alGet(smap, alSym("__xat_any_gen")) == nil)) ||
				(!(alGet(smap, alSym("__xat_any_trait")) == nil)))) {
			xaeXatAuditForm(expr, map[any]any{}, smap, nil)
		} else {
			_ = ""
		}
		return xaeEvalNt(expr, nil, genv)
	}
}

// True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
func xaeT18cBorHeadP(s string) bool {
	return (alEqual(s, "&vec") ||
		alEqual(s, "&map") ||
		alEqual(s, "&record") ||
		alEqual(s, "&strbuf") ||
		alEqual(s, "&i64-vec") ||
		alEqual(s, "&f64-vec") ||
		alEqual(s, "&f32-vec") ||
		alEqual(s, "&i32-vec") ||
		alEqual(s, "&u8-vec"))
}

// The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
func xaeT18cEraseType(ty any) any {
	if (symbolp(ty) && (!(ty == nil)) && alTruthy(xaeT18cBorHeadP(stringDowncase(alStr(ty))))) {
		return alSym(alSub(alStr(ty), 1, alLen(alStr(ty))))
	} else if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alTruthy(xaeT18cBorHeadP(stringDowncase(alStr(alHead(ty)))))) {
		return alCons(alSym(alSub(alStr(alHead(ty)), 1, alLen(alStr(alHead(ty))))), alTail(ty))
	} else {
		return ty
	}
}

// A parameter list with the top-level type of every `(name Type ...)` parameter erased.
func xaeT18cEraseParams(ps any, acc any) any {
	if (!pairp(ps)) {
		return xaeRevAppendTail(acc, ps)
	} else {
		p := alHead(ps)
		return xaeT18cEraseParams(
			alTail(ps),
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xaeT18cEraseType(alHead(alTail(p))), alTail(alTail(p)))) }; return p }(), acc),
		)
	}
}

// Reverses `acc` in front of an (improper) tail.
func xaeRevAppendTail(acc any, tail any) any {
	if (acc == nil) {
		return tail
	} else {
		return xaeRevAppendTail(alTail(acc), alCons(alHead(acc), tail))
	}
}

// One top-level form with borrow parameter types erased: a `def` / `def-` (or long-form alias) has its parameter list
// rewritten, a `(module ...)` has its body rewritten, anything else is unchanged.
func xaeT18cEraseForm(f any) any {
	if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f)))) {
		return f
	} else {
		h := stringDowncase(alStr(alHead(f)))
		if ((alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local")) &&
			pairp(alTail(alTail(f)))) {
			return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(xaeT18cEraseParams(alHead(alTail(alTail(f))), nil), alTail(alTail(alTail(f))))))
		} else if alEqual(h, "module") {
			return alCons(alHead(f), alCons(alHead(alTail(f)), xaeT18cEraseForms(alTail(alTail(f)), nil)))
		} else {
			return f
		}
	}
}

// Every top-level form with borrow parameter types erased (`xae-eval-program` runs it first).
func xaeT18cEraseForms(forms any, acc any) any {
	if (!pairp(forms)) {
		return xaeRevAppendTail(acc, forms)
	} else {
		return xaeT18cEraseForms(alTail(forms), alCons(xaeT18cEraseForm(alHead(forms)), acc))
	}
}

// Wave-T18 evaluator suite ("t18c"): `&` borrow parameters (top level, `def-`, inside a module, `&record`) are
// validated, erased and evaluated with value semantics, including a lent value read after an update of its owner.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTestT18c() any {
	return xaeAssertRun(
		"t18c-borrow-params",
		"(def rd ((v (&vec i64)) (s &strbuf) (m (&map str i64)) (p &i64-vec)) -> i64\n         (+ (len v) (+ (strbuf-len s) (+ (map-get-or m \"k\" 0) (i64-vec-ref p 0)))))\n       (def- two ((a (&vec i64)) (b (&vec i64))) -> i64 (+ (len a) (len b)))\n       (module mb (export run) (def run ((r (&record (:a i64)))) -> i64 (get r ':a)))\n       (import mb :as m)\n       (let* ((v (vec 1 2 3)) (n (rd v (strbuf-push-str! (strbuf-new 4) \"ab\") (map \"k\" 5) (i64-vec-make 2 7)))\n              (w (vec-set v 0 9)))\n         (list n (two v w) (at v 0) (at w 0) (m/run (map ':a 4))))",
		[]any{17, 6, 1, 9, 4},
		xaeMakeEnv(),
	)
}

