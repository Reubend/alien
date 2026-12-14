// [Alien pure view (go) | 228 fns, 0 structs | 1 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alValues(xs ...any) []any { return xs }

// True when `s` is a keyword symbol name (`:foo`, length >= 2).
func xaeT15KwSymP(s string) bool {
	return ((alLen(s) > 1) && (alAt(s, 0) == 58))
}

// True when `s` is a structural record type head (`record` or `!record`).
func xaeT15RecordHeadP(s string) bool {
	return (alEqual(s, "record") || alEqual(s, "!record"))
}

// True when `texpr` is a `(record ...)` or `(!record ...)` list form.
func xaeT15RecordFormP(texpr any) bool {
	return (pairp(texpr) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alTruthy(xaeT15RecordHeadP(stringDowncase(alStr(alHead(texpr))))))
}

// True when `x` is a `(:type ...)` associated-type declaration or binding entry.
func xaeT15AssocFormP(x any) bool {
	return (pairp(x) &&
		symbolp(alHead(x)) &&
		(!(alHead(x) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(x))), ":type"))
}

// Rejects a declared type, trait, or associated-type name whose raw spelling (or module base name) starts with a space.
func xaeT15ChkNoLeadSpace(raw string) bool {
	base := alTail(xaeSplitModPrefix(raw))
	if (((alLen(raw) > 0) && (alAt(raw, 0) == 32)) || ((alLen(base) > 0) && (alAt(base, 0) == 32))) {
		return xaeRaise(alCat("Type error: type name |", raw, "| is reserved: names may not start with a space"))
	} else {
		return true
	}
}

// Validates a struct/data declared type name against leading spaces, keywords, and the reserved `record` builtin.
func xaeT15ChkDeclTypeName(raw string, errpfx string) bool {
	_sp := xaeT15ChkNoLeadSpace(raw)
	low := stringDowncase(raw)
	base := alTail(xaeSplitModPrefix(low))
	if (alEqual(base, "record") || alEqual(base, "dyn") || alTruthy(xaeT15KwSymP(base))) {
		return xaeRaise(alCat(errpfx, ": invalid type name ", raw))
	} else {
		return true
	}
}

// Shared Section 2.2 parameterized-impl predicate: parameterized iff the second element is a proper list
// whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
func xaeT15ImplParFormP(args any) bool {
	return (pairp(args) &&
		pairp(alTail(args)) &&
		alTruthy(xaeProperListP(args)) &&
		alTruthy(xaeProperListP(alHead(args))) &&
		alTruthy(func() any {
			y := alHead(alTail(args))
			return alAnd(
				pairp(y),
				func() any {
					return alAnd(
						xaeProperListP(y),
						func() any {
							return alAnd(
								pairp(alTail(y)),
								func() any {
									return alAnd(
										symbolp(alHead(y)),
										func() any {
											return alAnd(
												(!(alHead(y) == nil)),
												func() any {
													return func() any {
														bn := xaeBaseName(stringDowncase(alStr(alHead(y))))
														return ((!alTruthy(xaeImplDefHeadP(alSym(bn)))) && (!alTruthy(xaeT15KwSymP(bn))))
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
		}()))
}

// Parses one constraint inside a `:where` tail: `(Trait T1 ... Tn)` or `(= (Assoc T1 ... Tn) T)`.
// local
func xaeT15ParseWhereOne(c any, nstr string) any {
	if (!(pairp(c) && alTruthy(xaeProperListP(c)) && symbolp(alHead(c)) && (!(alHead(c) == nil)))) {
		return xaeRaise(alCat("Type error: malformed :where constraint ", xaeFormatSexp(c), " in ", nstr))
	} else {
		hd := stringDowncase(alStr(alHead(c)))
		n := xaeProperListLenLoop(c, 0)
		if alEqual(hd, "=") {
			if ((n == 3) &&
				pairp(alHead(alTail(c))) &&
				alTruthy(xaeProperListP(alHead(alTail(c)))) &&
				symbolp(alHead(alHead(alTail(c)))) &&
				(!(alHead(alHead(alTail(c))) == nil)) &&
				pairp(alTail(alHead(alTail(c))))) {
				return []any{
					alSym("eq"),
					stringDowncase(alStr(alHead(alHead(alTail(c))))),
					alTail(alHead(alTail(c))),
					nth(2, c),
				}
			} else {
				return xaeRaise(alCat("Type error: malformed equality constraint ", xaeFormatSexp(c), " in ", nstr))
			}
		} else if ((n < 2) || alTruthy(xaeSymBangP(alHead(c))) || alTruthy(xaeT15KwSymP(hd))) {
			return xaeRaise(alCat("Type error: malformed :where constraint ", xaeFormatSexp(c), " in ", nstr))
		} else {
			return []any{alSym("trait"), hd, alTail(c)}
		}
	}
}

// Parses a non-empty `:where` tail inside a generic function header.
func xaeT15ParseWhereTail(ps any, nstr string, seen any) any {
	if (!pairp(ps)) {
		return xaeRaise("Type error: :where needs at least one constraint")
	} else {
		return xaeT15ParseWhereLoop(ps, nstr, nil)
	}
}

// Merges single-parameter `:where (Trait a)` constraints on header type variables into the shorthand constraint alist `cns`.
func xaeT15MergeUnaryWcons(wcons any, tpset any, cns any) any {
	if (!pairp(wcons)) {
		return cns
	} else {
		w := alHead(wcons)
		tp := xaeT18bUnaryWconTp(w, tpset)
		return xaeT15MergeUnaryWcons(
			alTail(wcons),
			tpset,
			func() any { if (tp == nil) { return cns }; return xaeT15AddCnsTrait(tp, alAt(w, 1), cns) }(),
		)
	}
}

// Adds trait `tr` to `tp`'s constraint list inside `cns`.
// local
func xaeT15AddCnsTrait(tp string, tr string, cns any) any {
	if (!pairp(cns)) {
		return []any{[]any{tp, tr}}
	} else if alEqual(alHead(alHead(cns)), tp) {
		if alTruthy(xaeEffMemberP(tr, alTail(alHead(cns)))) {
			return cns
		} else {
			return alCons(alCons(tp, alCons(tr, alTail(alHead(cns)))), alTail(cns))
		}
	} else {
		return alCons(alHead(cns), xaeT15AddCnsTrait(tp, tr, alTail(cns)))
	}
}

// Accumulates parsed `:where` constraints in declaration order.
// local
func xaeT15ParseWhereLoop(ps any, nstr string, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		return xaeT15ParseWhereLoop(alTail(ps), nstr, alCons(xaeT15ParseWhereOne(alHead(ps), nstr), acc))
	}
}

// Lexicographic byte comparison `a < b` on strings.
// local
func xaeT15StrLtLoop(a string, b string, i int64, na int64, nb int64) bool {
	if (i >= na) {
		return (i < nb)
	} else if (i >= nb) {
		return nil
	} else if (alAt(a, i) == alAt(b, i)) {
		return xaeT15StrLtLoop(a, b, alWrap((i + 1)), na, nb)
	} else {
		return (alAt(a, i) < alAt(b, i))
	}
}

// True when string `a` sorts lexicographically before string `b`.
// local
func xaeT15StrLtP(a string, b string) bool {
	return xaeT15StrLtLoop(a, b, 0, alLen(a), alLen(b))
}

// Inserts one parsed field `#(key opt-p ftype)` into an ascending-by-key sorted list.
// local
func xaeT15InsertField(fld any, sorted any) any {
	if (sorted == nil) {
		return []any{fld}
	} else if alTruthy(xaeT15StrLtP(alAt(fld, 0), alAt(alHead(sorted), 0))) {
		return alCons(fld, sorted)
	} else {
		return alCons(alHead(sorted), xaeT15InsertField(fld, alTail(sorted)))
	}
}

// Parses one field spec `(:key T)` or `(:key :opt T)` into `#(key-str opt-p ftype)`.
// local
func xaeT15ParseRecField(f any) any {
	n := func() any { if pairp(f) { return xaeProperListLenLoop(f, 0) }; return -1 }()
	if ((n == 2) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
		ks := stringDowncase(alStr(alHead(f)))
		if (!alTruthy(xaeT15KwSymP(ks))) {
			return xaeRaise(alCat("Type error: record key must be a keyword symbol, got ", alStr(alHead(f))))
		} else {
			return []any{ks, nil, alHead(alTail(f))}
		}
	} else if ((n == 3) &&
		symbolp(alHead(f)) &&
		(!(alHead(f) == nil)) &&
		symbolp(alHead(alTail(f))) &&
		(!(alHead(alTail(f)) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(alTail(f)))), ":opt")) {
		ks := stringDowncase(alStr(alHead(f)))
		if (!alTruthy(xaeT15KwSymP(ks))) {
			return xaeRaise(alCat("Type error: record key must be a keyword symbol, got ", alStr(alHead(f))))
		} else {
			return []any{ks, true, nth(2, f)}
		}
	} else {
		return xaeRaise(alCat("Type error: malformed record field ", xaeFormatSexp(f), ", expected (:key T) or (:key :opt T)"))
	}
}

// Walks record arguments after `record`/`!record`, collecting sorted fields, openness, and optional row variable.
// local
func xaeT15ParseRecArgs(args any, seen any, sorted any) any {
	if (args == nil) {
		return alValues(true, sorted, nil)
	} else if (!pairp(args)) {
		return xaeRaise(alCat("Type error: malformed record type tail ", xaeFormatSexp(args)))
	} else {
		a := alHead(args)
		rest := alTail(args)
		if (symbolp(a) && (!(a == nil)) && alEqual(stringDowncase(alStr(a)), "&open")) {
			if (rest == nil) {
				return alValues(nil, sorted, nil)
			} else if (pairp(rest) && (alTail(rest) == nil) && symbolp(alHead(rest)) && (!(alHead(rest) == nil))) {
				return alValues(nil, sorted, stringDowncase(alStr(alHead(rest))))
			} else {
				return xaeRaise("Type error: &open must end a record type")
			}
		} else if pairp(a) {
			fld := xaeT15ParseRecField(a)
			ks := alAt(fld, 0)
			if alHas(seen, ks) {
				return xaeRaise(alCat("Type error: duplicate record key ", ks))
			} else {
				return xaeT15ParseRecArgs(rest, alPut(seen, ks, true), xaeT15InsertField(fld, sorted))
			}
		} else {
			return xaeRaise(alCat("Type error: malformed record field ", xaeFormatSexp(a), ", expected (:key T) or (:key :opt T)"))
		}
	}
}

// Parses a `(record ...)` or `(!record ...)` form into `#(closed fields rowvar is-bang)`.
func xaeT15ParseRecord(texpr any) any {
	hd := alHead(texpr)
	isb := xaeSymBangP(hd)
	closed, fields, rvar := xaeT15ParseRecArgs(alTail(texpr), map[any]any{}, nil)
	return []any{closed, fields, rvar, isb}
}

// Checks record nesting depth (including through expanded aliases) against the 16-level cap.
// local
func xaeT15ChkRecDepth(texpr any, smap any, tpset any, depth int64) bool {
	if (depth > 16) {
		return xaeRaise("Type error: record type nests deeper than 16 levels")
	} else {
		et := xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{})
		if alTruthy(xaeT15RecordFormP(et)) {
			if (depth >= 16) {
				return xaeRaise("Type error: record type nests deeper than 16 levels")
			} else {
				rec := xaeT15ParseRecord(et)
				return xaeT15ChkRecFieldsDepth(alAt(rec, 1), smap, tpset, alWrap((depth + 1)))
			}
		} else if alTruthy(xaeT12RefineP(et, smap, tpset)) {
			return xaeT15ChkRecDepth(alHead(et), smap, tpset, depth)
		} else if alTruthy(xaeT12QuoteTypeP(et)) {
			return true
		} else if (pairp(et) &&
			alTruthy(xaeProperListP(et)) &&
			symbolp(alHead(et)) &&
			(!(alHead(et) == nil)) &&
			alTruthy(func() any {
				hs := stringDowncase(alStr(alHead(et)))
				return (alEqual(hs, "fn") || alEqual(hs, "function"))
			}())) {
			if (pairp(alTail(et)) && pairp(alTail(alTail(et)))) {
				if (pairp(alHead(alTail(et))) && alTruthy(xaeProperListP(alHead(alTail(et))))) {
					xaeT15ChkListDepth(alHead(alTail(et)), smap, tpset, depth)
				} else {
					_ = true
				}
				return xaeT15ChkRecDepth(nth(2, et), smap, tpset, depth)
			} else {
				return true
			}
		} else if (pairp(et) && alTruthy(xaeProperListP(et))) {
			return xaeT15ChkListDepth(alTail(et), smap, tpset, depth)
		} else {
			return true
		}
	}
}

// Checks nesting depth across all parsed field types of a record.
// local
func xaeT15ChkRecFieldsDepth(fields any, smap any, tpset any, depth int64) bool {
	if (fields == nil) {
		return true
	} else {
		xaeT15ChkRecDepth(alAt(alHead(fields), 2), smap, tpset, depth)
		return xaeT15ChkRecFieldsDepth(alTail(fields), smap, tpset, depth)
	}
}

// Checks nesting depth across elements of a compound non-record type expression.
// local
func xaeT15ChkListDepth(xs any, smap any, tpset any, depth int64) bool {
	if (xs == nil) {
		return true
	} else {
		xaeT15ChkRecDepth(alHead(xs), smap, tpset, depth)
		return xaeT15ChkListDepth(alTail(xs), smap, tpset, depth)
	}
}

// Validates every field type inside a parsed record field list.
// local
func xaeT15ValidateRecFields(fields any, smap any, tpset any, effset any, depth int64) bool {
	if (fields == nil) {
		return true
	} else {
		ft := alAt(alHead(fields), 2)
		xaeT21ChkRecFieldNoLin(ft)
		xaeValidateTypeExpr(ft, smap, tpset, effset, true, nil)
		xaeT15ChkRecDepth(ft, smap, tpset, alWrap((depth + 1)))
		return xaeT15ValidateRecFields(alTail(fields), smap, tpset, effset, depth)
	}
}

// Validates `(record ...)` and `(!record ...)` syntax, uniqueness placement, row variable scope, field types, and depth.
func xaeT15ValidateRecord(texpr any, smap any, tpset any, effset any, intarg any, isb any, depth int64) bool {
	if (alTruthy(isb) && alTruthy(intarg)) {
		return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level")
	} else {
		rec := xaeT15ParseRecord(texpr)
		fields := alAt(rec, 1)
		rvar := alAt(rec, 2)
		if ((!(rvar == nil)) && (!(alTruthy(xaeLrTpP(tpset, rvar))))) {
			return xaeRaise(alCat("Type error: row variable ", rvar, " is not declared in the header"))
		} else {
			return xaeT15ValidateRecFields(fields, smap, tpset, effset, depth)
		}
	}
}

// Shape predicate for `xae-type-expr-p` recognizing `(record ...)` and `(!record ...)` without raising.
func xaeT15RecordTypeExprP(expr any, smap any, tpset any) bool {
	return xaeT15RecArgsShapeP(alTail(expr))
}

// Checks whether record argument items have the syntactic shape of field specs plus optional trailing `&open [r]`.
// local
func xaeT15RecArgsShapeP(args any) bool {
	if (args == nil) {
		return true
	} else if (symbolp(alHead(args)) &&
		(!(alHead(args) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(args))), "&open")) {
		return ((alTail(args) == nil) ||
			((alTail(alTail(args)) == nil) &&
				symbolp(alHead(alTail(args))) &&
				(!(alHead(alTail(args)) == nil))))
	} else if (pairp(alHead(args)) &&
		alTruthy(xaeProperListP(alHead(args))) &&
		symbolp(alHead(alHead(args))) &&
		(!(alHead(alHead(args)) == nil)) &&
		alTruthy(xaeT15KwSymP(stringDowncase(alStr(alHead(alHead(args))))))) {
		n := xaeProperListLenLoop(alHead(args), 0)
		return (((n == 2) ||
				((n == 3) &&
					symbolp(alHead(alTail(alHead(args)))) &&
					alEqual(stringDowncase(alStr(alHead(alTail(alHead(args))))), ":opt"))) &&
			alTruthy(xaeT15RecArgsShapeP(alTail(args))))
	} else {
		return nil
	}
}

// Collects alias references inside a `(record ...)` / `(!record ...)` type expression for cycle checks.
func xaeT15AliasRefsRecord(texpr any, tpset any, smap any, acc any) any {
	return xaeT15AliasRefsRecArgs(alTail(texpr), tpset, smap, acc)
}

// Walks record field specs collecting alias names from field value types.
// local
func xaeT15AliasRefsRecArgs(args any, tpset any, smap any, acc any) any {
	if (!pairp(args)) {
		return acc
	} else {
		a := alHead(args)
		if (pairp(a) && alTruthy(xaeProperListP(a))) {
			n := xaeProperListLenLoop(a, 0)
			if (n == 2) {
				return xaeT15AliasRefsRecArgs(
					alTail(args),
					tpset,
					smap,
					xaeAliasRefsLoop(alHead(alTail(a)), tpset, smap, acc),
				)
			} else if (n == 3) {
				return xaeT15AliasRefsRecArgs(alTail(args), tpset, smap, xaeAliasRefsLoop(nth(2, a), tpset, smap, acc))
			} else {
				return xaeT15AliasRefsRecArgs(alTail(args), tpset, smap, acc)
			}
		} else {
			return xaeT15AliasRefsRecArgs(alTail(args), tpset, smap, acc)
		}
	}
}

// Expands type aliases inside the field types of `(record ...)` / `(!record ...)` while keeping keys and `&open` intact.
func xaeT15ExpandRecordIn(texpr any, smap any, tpset any, submap any, visiting any, budget any) (any, any, any) {
	eargs, asz, b1 := xaeT15ExpandRecArgs(alTail(texpr), smap, tpset, submap, visiting, budget, nil, 0)
	return alCons(alHead(texpr), eargs), alWrap((1 + asz)), b1
}

// Expands field types across the argument list of a record type expression.
// local
func xaeT15ExpandRecArgs(args any, smap any, tpset any, submap any, visiting any, budget any, acc any, sz any) (any, any, any) {
	if (!pairp(args)) {
		return reverse(acc), sz, budget
	} else {
		a := alHead(args)
		if (pairp(a) &&
			alTruthy(xaeProperListP(a)) &&
			symbolp(alHead(a)) &&
			(!(alHead(a) == nil)) &&
			alTruthy(xaeT15KwSymP(stringDowncase(alStr(alHead(a)))))) {
			n := xaeProperListLenLoop(a, 0)
			if (n == 2) {
				et, esz, b1 := xaeExpandTypeIn(alHead(alTail(a)), smap, tpset, submap, visiting, budget)
				return xaeT15ExpandRecArgs(
					alTail(args),
					smap,
					tpset,
					submap,
					visiting,
					b1,
					alCons([]any{alHead(a), et}, acc),
					alWrap((sz + alWrap((1 + esz)))),
				)
			} else if ((n == 3) &&
				symbolp(alHead(alTail(a))) &&
				alEqual(stringDowncase(alStr(alHead(alTail(a)))), ":opt")) {
				et, esz, b1 := xaeExpandTypeIn(nth(2, a), smap, tpset, submap, visiting, budget)
				return xaeT15ExpandRecArgs(
					alTail(args),
					smap,
					tpset,
					submap,
					visiting,
					b1,
					alCons([]any{alHead(a), alHead(alTail(a)), et}, acc),
					alWrap((sz + alWrap((2 + esz)))),
				)
			} else {
				return xaeT15ExpandRecArgs(
					alTail(args),
					smap,
					tpset,
					submap,
					visiting,
					budget,
					alCons(a, acc),
					alWrap((sz + 1)),
				)
			}
		} else {
			return xaeT15ExpandRecArgs(
				alTail(args),
				smap,
				tpset,
				submap,
				visiting,
				budget,
				alCons(a, acc),
				alWrap((sz + 1)),
			)
		}
	}
}

// Converts a normalized field descriptor into a canonical printable type token for `"rec:..."` encoding.
// local
func xaeT15PtToSexp(pt any) any {
	if alEqual(pt, 0) {
		return alSym("any")
	} else if alEqual(pt, 1) {
		return alSym("i64")
	} else if alTruthy(xaeOrPtP(pt)) {
		return alCons(alSym("or"), xaeT15PtsToSexp(alTail(pt), nil))
	} else if alTruthy(xaeOptPtP(pt)) {
		return []any{alSym("?"), xaeT15PtToSexp(alTail(pt))}
	} else if pairp(pt) {
		return []any{alSym("struct"), alHead(pt)}
	} else if alTruthy(xaeStrPfxP(pt, "rec:")) {
		return alHead(parseLisp(alSub(pt, 4, alLen(pt))))
	} else if alTruthy(xaeStrPfxP(pt, "sym:")) {
		return []any{alSym("quote"), alSym(alSub(pt, 4, alLen(pt)))}
	} else if alTruthy(xaeStrPfxP(pt, "tup:")) {
		return alCons(alSym("tuple"), xaeT15RepeatAny(xaeParseUintLoop(pt, 4, alLen(pt), 0), nil))
	} else if alTruthy(xaeStrPfxP(pt, "vecn:")) {
		return []any{alSym("vec"), alSym("any"), xaeParseUintLoop(pt, 5, alLen(pt), 0)}
	} else if alTruthy(xaeStrPfxP(pt, "f64vn:")) {
		return []any{alSym("f64-vec"), xaeParseUintLoop(pt, 6, alLen(pt), 0)}
	} else if alTruthy(xaeStrPfxP(pt, "i64vn:")) {
		return []any{alSym("i64-vec"), xaeParseUintLoop(pt, 6, alLen(pt), 0)}
	} else if alTruthy(xaeStrPfxP(pt, "f32vn:")) {
		return []any{alSym("f32-vec"), xaeParseUintLoop(pt, 6, alLen(pt), 0)}
	} else if alTruthy(xaeStrPfxP(pt, "i32vn:")) {
		return []any{alSym("i32-vec"), xaeParseUintLoop(pt, 6, alLen(pt), 0)}
	} else if alTruthy(xaeStrPfxP(pt, "u8vn:")) {
		return []any{alSym("u8-vec"), xaeParseUintLoop(pt, 5, alLen(pt), 0)}
	} else if alTruthy(xaeT12LenvarPtP(pt)) {
		return xaeT21LenvarToSexp(pt)
	} else if alTruthy(xaeStrPfxP(pt, "opt:")) {
		inn := xaeOptInnerPt(pt)
		return []any{alSym("?"), xaeT15PtToSexp(inn)}
	} else if stringp(pt) {
		return alSym(pt)
	} else {
		return alSym("any")
	}
}

// Builds a list of `n` `'any` symbols for canonical `(tuple any ...)` field guard reconstruction.
// local
func xaeT15RepeatAny(n int64, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaeT15RepeatAny(alWrap((n - 1)), alCons(alSym("any"), acc))
	}
}

// Maps `xae-t15-pt-to-sexp` over a list of union member descriptors.
// local
func xaeT15PtsToSexp(pts any, acc any) any {
	if (pts == nil) {
		return reverse(acc)
	} else {
		return xaeT15PtsToSexp(alTail(pts), alCons(xaeT15PtToSexp(alHead(pts)), acc))
	}
}

// Builds canonical sorted field sexps from parsed record fields for `"rec:<canon>"` runtime guard descriptors.
// local
func xaeT15NormRecFields(fields any, tpset any, smap any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		f := alHead(fields)
		ksym := alSym(alAt(f, 0))
		optp := alAt(f, 1)
		fpt := xaeNormType(alAt(f, 2), tpset, smap)
		fsexp := xaeT15PtToSexp(fpt)
		entry := func() any { if alTruthy(optp) { return []any{ksym, alSym(":opt"), fsexp} }; return []any{ksym, fsexp} }()
		return xaeT15NormRecFields(alTail(fields), tpset, smap, alCons(entry, acc))
	}
}

// Normalizes `(record ...)` / `(!record ...)` to its canonical runtime guard descriptor `"rec:(record ...)"`.
func xaeT15NormRecord(typ any, tpset any, smap any) string {
	rec := xaeT15ParseRecord(typ)
	closed := alAt(rec, 0)
	fsexps := xaeT15NormRecFields(alAt(rec, 1), tpset, smap, nil)
	body := func() any { if alTruthy(closed) { return fsexps }; return append(fsexps, []any{alSym("&open")}) }()
	return alCat("rec:", xaeFormatSexp(alCons(alSym("record"), body)))
}

// Checks all fields of a canonical record guard against map value `v`, counting required and present optional keys.
// local
func xaeT15RecFieldsOkP(fields any, v any, smap any, nreq int64, nopt int64) (any, any, any) {
	if (fields == nil) {
		return true, nreq, nopt
	} else {
		f := alHead(fields)
		ksym := alSym(alAt(f, 0))
		optp := alAt(f, 1)
		fpt := xaeNormType(alAt(f, 2), map[any]any{}, smap)
		present := alHas(v, ksym)
		if ((!alTruthy(optp)) && (!alTruthy(present))) {
			return nil, 0, 0
		} else if (!alTruthy(present)) {
			return xaeT15RecFieldsOkP(alTail(fields), v, smap, nreq, nopt)
		} else if (!(alTruthy(xaeTypeOkP(fpt, alGet(v, ksym), smap)))) {
			return nil, 0, 0
		} else if alTruthy(optp) {
			return xaeT15RecFieldsOkP(alTail(fields), v, smap, nreq, alWrap((nopt + 1)))
		} else {
			return xaeT15RecFieldsOkP(alTail(fields), v, smap, alWrap((nreq + 1)), nopt)
		}
	}
}

// Evaluates a `"rec:(record ...)"` runtime guard against `v`: checks `mapp`, required keys, present optional keys,
// and exact key count for closed records (handling both host maps and wrapped nan-maps).
func xaeT15RecOkP(pt string, v any, smap any) bool {
	if (!alTruthy(xaeMapp(v))) {
		return nil
	} else {
		parsed := parseLisp(alSub(pt, 4, alLen(pt)))
		rec := func() any { if (pairp(parsed) && alTruthy(xaeT15RecordFormP(alHead(parsed)))) { return xaeT15ParseRecord(alHead(parsed)) }; return nil }()
		if (rec == nil) {
			return nil
		} else {
			bv := func() any { if alTruthy(xaeNanMapP(v)) { return xaeNanMapBase(v) }; return v }()
			ok, nreq, nopt := xaeT15RecFieldsOkP(alAt(rec, 1), bv, smap, 0, 0)
			return (alTruthy(ok) && ((!(alTruthy(alAt(rec, 0)))) || (xaeMapLenVal(v) == alWrap((nreq + nopt)))))
		}
	}
}

// Collects refinement predicates for every required and optional field of a record type bound to expression `to`.
// local
func xaeT15RecFieldPreds(fields any, smap any, tpset any, to_2 any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		f := alHead(fields)
		ksym := alSym(alAt(f, 0))
		optp := alAt(f, 1)
		ft := alAt(f, 2)
		getE := []any{alSym("map-get"), to_2, []any{alSym("quote"), ksym}}
		fps := xaeT12PredsFor(ft, smap, tpset, getE)
		if (fps == nil) {
			return xaeT15RecFieldPreds(alTail(fields), smap, tpset, to_2, acc)
		} else if alTruthy(optp) {
			guarded := []any{
				alSym("or"),
				[]any{alSym("not"), []any{alSym("map-has"), to_2, []any{alSym("quote"), ksym}}},
				xaeT12Conj(fps),
			}
			return xaeT15RecFieldPreds(alTail(fields), smap, tpset, to_2, alCons(guarded, acc))
		} else {
			return xaeT15RecFieldPreds(alTail(fields), smap, tpset, to_2, xaeRevAppend(fps, acc))
		}
	}
}

// True when `texpr` can expand to a record type without raising on an under-applied generic alias.
// local
func xaeT15MaybeRecP(texpr any, smap any, tpset any) bool {
	if alTruthy(xaeT15RecordFormP(texpr)) {
		return true
	} else if (symbolp(texpr) && (!(texpr == nil))) {
		low := stringDowncase(alStr(texpr))
		arec := func() any { if alHas(tpset, low) { return nil }; return xaeLookupAlias(low, smap) }()
		return ((!(arec == nil)) && (alAt(arec, 0) == nil))
	} else if (pairp(texpr) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alTruthy(xaeProperListP(texpr))) {
		low := stringDowncase(alStr(alHead(texpr)))
		arec := xaeLookupAlias(low, smap)
		return ((!(arec == nil)) &&
			(xaeProperListLenLoop(alAt(arec, 0), 0) == xaeProperListLenLoop(alTail(texpr), 0)))
	} else {
		return nil
	}
}

// Extracts `--check-contracts` refinement predicates from a record type (including plain and nullable record aliases).
func xaeT15RecRefinePreds(texpr any, smap any, tpset any, to_2 any) any {
	if (!(alTruthy(xaeT15MaybeRecP(texpr, smap, tpset)))) {
		return nil
	} else {
		et := xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{})
		if alTruthy(xaeT15RecordFormP(et)) {
			rec := xaeT15ParseRecord(et)
			return xaeT15RecFieldPreds(alAt(rec, 1), smap, tpset, to_2, nil)
		} else if (alTruthy(xaeT12OptTypeP(et)) && alTruthy(xaeT15RecordFormP(xaeT12UnwrapOpt(et)))) {
			rec := xaeT15ParseRecord(xaeT12UnwrapOpt(et))
			fps := xaeT15RecFieldPreds(alAt(rec, 1), smap, tpset, to_2, nil)
			if (fps == nil) {
				return nil
			} else {
				return []any{[]any{alSym("if"), []any{alSym("null"), to_2}, true, xaeT12Conj(fps)}}
			}
		} else {
			return nil
		}
	}
}

// Registers a module trait's associated type names in `typmap` (with the trait's arity) so module type rewriting
// qualifies both bare `Elem` and `(Elem c)` projections to `m/Elem` inside and outside the module.
func xaeT15ModAddTraitAssocs(f any, typmap any) any {
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	ar := func() any { if (pairp(hdr) && alTruthy(xaeProperListP(hdr))) { return xaeT18bHdrTpCount(alTail(hdr)) }; return 1 }()
	items := func() any { if pairp(alTail(f)) { return xaeTraitBodyItems(alTail(alTail(f))) }; return nil }()
	return xaeT15ModAddAssocsLoop(items, ar, typmap)
}

// Spine loop registering each `(:type Name ...)` entry into `typmap`.
// local
func xaeT15ModAddAssocsLoop(items any, ar int64, typmap any) any {
	if (!pairp(items)) {
		return typmap
	} else {
		it := alHead(items)
		if (alTruthy(xaeT15AssocFormP(it)) &&
			pairp(alTail(it)) &&
			symbolp(alHead(alTail(it))) &&
			(!(alHead(alTail(it)) == nil))) {
			return xaeT15ModAddAssocsLoop(
				alTail(items),
				ar,
				alPut(typmap, stringDowncase(alStr(alHead(alTail(it)))), ar),
			)
		} else {
			return xaeT15ModAddAssocsLoop(alTail(items), ar, typmap)
		}
	}
}

// Rewrites field types inside `(record ...)` / `(!record ...)` during module flattening, each through
// `xae-mod-rw-type-lex` under the lexical scope `lex` the record's own check sees (a parameter `lim` stays the local).
func xaeT15ModRwRecord(texpr any, tpset any, env any, lex any) any {
	return alCons(alHead(texpr), xaeT15ModRwRecArgs(alTail(texpr), tpset, env, lex, nil))
}

// Rewrites each record field entry while leaving keyword names, `:opt`, `&open`, and row variables unqualified.
// local
func xaeT15ModRwRecArgs(args any, tpset any, env any, lex any, acc any) any {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		a := alHead(args)
		if (pairp(a) && alTruthy(xaeProperListP(a))) {
			n := xaeProperListLenLoop(a, 0)
			if (n == 2) {
				return xaeT15ModRwRecArgs(
					alTail(args),
					tpset,
					env,
					lex,
					alCons([]any{alHead(a), xaeModRwTypeLex(alHead(alTail(a)), tpset, env, lex)}, acc),
				)
			} else if ((n == 3) &&
				symbolp(alHead(alTail(a))) &&
				alEqual(stringDowncase(alStr(alHead(alTail(a)))), ":opt")) {
				return xaeT15ModRwRecArgs(
					alTail(args),
					tpset,
					env,
					lex,
					alCons([]any{alHead(a), alHead(alTail(a)), xaeModRwTypeLex(nth(2, a), tpset, env, lex)}, acc),
				)
			} else {
				return xaeT15ModRwRecArgs(alTail(args), tpset, env, lex, alCons(a, acc))
			}
		} else {
			return xaeT15ModRwRecArgs(alTail(args), tpset, env, lex, alCons(a, acc))
		}
	}
}

// Rewrites a trait associated-type declaration `(:type Name Bound ...)` in module scope.
func xaeT15ModRwAssocDecl(m any, curmod any, env any, tdisp string) any {
	if (!(alTruthy(xaeProperListP(m)) &&
		pairp(alTail(m)) &&
		symbolp(alHead(alTail(m))) &&
		(!(alHead(alTail(m)) == nil)))) {
		return m
	} else {
		nm := xaeModQualifyTraitBinder(alHead(alTail(m)), curmod, tdisp)
		bnds := xaeModRwHdrTnames(alTail(alTail(m)), env, nil)
		return alCons(alHead(m), alCons(nm, bnds))
	}
}

// Rewrites an impl associated-type binding `(:type Name T)` in module scope.
func xaeT15ModRwAssocBind(d any, env any) any {
	if (!(alTruthy(xaeProperListP(d)) &&
		(xaeProperListLenLoop(d, 0) == 3) &&
		symbolp(alHead(alTail(d))) &&
		(!(alHead(alTail(d)) == nil)))) {
		return d
	} else {
		nm := xaeModRwSym(alHead(alTail(d)), map[any]any{}, nil, env)
		ty := xaeModRwType(nth(2, d), xaeModEnvTpset(env), env)
		return []any{alHead(d), nm, ty}
	}
}

// Rewrites constraints after `:where` in a generic `def` header during module flattening.
func xaeT15ModRwWhereList(cs any, env any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		return xaeT15ModRwWhereList(
			alTail(cs),
			env,
			alCons(func() any {
				if (pairp(c) && alTruthy(xaeProperListP(c)) && symbolp(alHead(c)) && (!(alHead(c) == nil))) {
					h := stringDowncase(alStr(alHead(c)))
					if (alEqual(h, "=") &&
						(xaeProperListLenLoop(c, 0) == 3) &&
						pairp(alHead(alTail(c))) &&
						symbolp(alHead(alHead(alTail(c))))) {
						return []any{
							alHead(c),
							alCons(xaeModRwSym(alHead(alHead(alTail(c))), map[any]any{}, nil, env), xaeModRwTypeList(alTail(alHead(alTail(c))), xaeModEnvTpset(env), env, nil)),
							xaeModRwType(nth(2, c), xaeModEnvTpset(env), env),
						}
					} else {
						return alCons(xaeModRwSym(alHead(c), map[any]any{}, nil, env), xaeModRwTypeList(alTail(c), xaeModEnvTpset(env), env, nil))
					}
				} else {
					return c
				}
			}(), acc),
		)
	}
}

// True when a trait record has >= 2 type parameters (multi-parameter trait).
func xaeT15MpTraitP(trec any) bool {
	return ((alLen(trec) >= 5) && pairp(alAt(trec, 4)) && pairp(alTail(alAt(trec, 4))))
}

// Returns the full type parameter list of a trait record (compatible with Wave-T11 4-slot records).
func xaeT15TrecTps(trec any) any {
	if (alLen(trec) >= 5) {
		return alAt(trec, 4)
	} else {
		return []any{alAt(trec, 1)}
	}
}

// Returns the associated type declarations list of a trait record, or nil.
func xaeT15TrecAssocs(trec any) any {
	if (alLen(trec) >= 6) {
		return alAt(trec, 5)
	} else {
		return nil
	}
}

// Returns true when a trait body list contains any `(:type ...)` entry.
// local
func xaeT15HasAssocEntryP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeT15AssocFormP(alHead(xs))) {
		return true
	} else {
		return xaeT15HasAssocEntryP(alTail(xs))
	}
}

// True when a `(trait ...)` declaration uses Wave-T15 features (N >= 2 params, `(:type ...)`, or N-ary supertraits).
func xaeT15TraitNeedsMpP(args any) bool {
	hdr := func() any { if pairp(args) { return alHead(args) }; return nil }()
	body := func() any { if pairp(args) { return alTail(args) }; return nil }()
	hasSup := alAnd(
		pairp(body),
		func() any {
			return alAnd(xaeSuperKwP(alHead(body)), func() any { return pairp(alTail(body)) })
		},
	)
	items := func() any { if alTruthy(hasSup) { return alTail(alTail(body)) }; return body }()
	return ((pairp(hdr) && alTruthy(xaeProperListP(hdr)) && (xaeProperListLenLoop(hdr, 0) >= 3)) ||
		alTruthy(xaeT15HasAssocEntryP(items)))
}

// True when an `(impl ...)` declaration must be handled by the Wave-T15 N-ary / associated-type impl evaluator.
func xaeT15ImplNeedsMpP(args any, smap any) bool {
	if (!(pairp(args) && alTruthy(xaeProperListP(args)))) {
		return nil
	} else {
		isp := alAnd(
			xaeT15ImplParFormP(args),
			func() any {
				return (!(alTruthy(xaeImplPlainHdrP(alHead(args), smap))))
			},
		)
		hdr := func() any { if alTruthy(isp) { return alHead(alTail(args)) }; return alHead(args) }()
		body := func() any { if alTruthy(isp) { return alTail(alTail(args)) }; return alTail(args) }()
		tname := func() any { if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) { return stringDowncase(alStr(alHead(hdr))) }; return "" }()
		trec := func() any { if alEqual(tname, "") { return nil }; return xaeLookupTrait(tname, smap) }()
		return ((pairp(hdr) && alTruthy(xaeProperListP(hdr)) && (xaeProperListLenLoop(hdr, 0) >= 3)) ||
			alTruthy(xaeT15HasAssocEntryP(body)) ||
			((!(trec == nil)) && (alTruthy(xaeT15MpTraitP(trec)) || (!(xaeT15TrecAssocs(trec) == nil)))) ||
			((!alTruthy(isp)) &&
				pairp(hdr) &&
				pairp(alTail(hdr)) &&
				alTruthy(func() any {
					et := xaeExpandType(alHead(alTail(hdr)), smap, map[any]any{}, map[any]any{}, map[any]any{})
					return xaeT15RecordFormP(et)
				}())))
	}
}

// Prescans all `(:type Name ...)` declarations inside top-level traits so type validation knows projection heads.
func xaeT15PrescanAssocs(forms any, smap any) any {
	if (!pairp(forms)) {
		return smap
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "trait") &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			symbolp(alHead(alHead(alTail(f))))) {
			tname := stringDowncase(alStr(alHead(alHead(alTail(f)))))
			ar := xaeT18bHdrTpCount(alTail(alHead(alTail(f))))
			items := xaeTraitBodyItems(alTail(alTail(f)))
			return xaeT15PrescanAssocs(alTail(forms), xaeT15PrescanTraitAssocs(items, tname, ar, smap))
		} else {
			return xaeT15PrescanAssocs(alTail(forms), smap)
		}
	}
}

// Registers prescanned associated-type projection arities in `smap` under `__trait_at_pre:<name>`.
// local
func xaeT15PrescanTraitAssocs(items any, tname string, ar int64, smap any) any {
	if (!pairp(items)) {
		return smap
	} else {
		it := alHead(items)
		if (alTruthy(xaeT15AssocFormP(it)) &&
			pairp(alTail(it)) &&
			symbolp(alHead(alTail(it))) &&
			(!(alHead(alTail(it)) == nil))) {
			anm := stringDowncase(alStr(alHead(alTail(it))))
			return xaeT15PrescanTraitAssocs(
				alTail(items),
				tname,
				ar,
				alPut(smap, alSym(alCat("__trait_at_pre:", anm)), []any{tname, ar}),
			)
		} else {
			return xaeT15PrescanTraitAssocs(alTail(items), tname, ar, smap)
		}
	}
}

// Looks up an associated-type projection record from live or prescanned metadata.
func xaeT15LookupAssoc(nm string, smap any) any {
	r := alGet(smap, alSym(alCat("__trait_at:", nm)))
	if (!(r == nil)) {
		return r
	} else {
		return alGet(smap, alSym(alCat("__trait_at_pre:", nm)))
	}
}

// Validates an associated-type projection `(Assoc T1 ... Tn)` in `xae-validate-type-expr`.
func xaeT15AssocProjValidP(s string, args any, smap any, tpset any, effset any) bool {
	arec := xaeT15LookupAssoc(s, smap)
	if (arec == nil) {
		return nil
	} else {
		ar := alAt(arec, 1)
		n := xaeProperListLenLoop(args, 0)
		if (!(n == ar)) {
			return xaeRaise(alCat("Type error: associated type ", s, " expects ", alStr(ar), " arguments, got ", alStr(n)))
		} else if (alLen(tpset) == 0) {
			return xaeRaise(alCat("Type error: projection ", xaeFormatSexp(alCons(alSym(s), args)), " used outside a trait-constrained scope"))
		} else {
			xaeValidateTypeList(args, smap, tpset, effset, true)
			return true
		}
	}
}

// Shape check for associated-type projections inside `xae-type-expr-p`.
func xaeT15AssocProjShapeP(s string, args any, smap any, tpset any) bool {
	arec := xaeT15LookupAssoc(s, smap)
	return ((!(arec == nil)) &&
		(xaeProperListLenLoop(args, 0) == alAt(arec, 1)) &&
		alTruthy(xaeTypeExprListP(args, smap, tpset)))
}

// Parses N >= 1 trait type parameters, rejecting duplicates, keywords, `!`-effects, builtins, and slashes.
// local
func xaeT15ParseTraitTparams(ps any, tname string, seen any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		if (!(symbolp(p) && (!(p == nil)))) {
			return xaeRaise(alCat("Trait error: invalid type parameter in trait ", tname))
		} else {
			raw := alStr(p)
			low := stringDowncase(raw)
			if alTruthy(xaeSymBangP(p)) {
				return xaeRaise(alCat("Trait error: effect parameters are not supported in the header of trait ", tname))
			} else if alTruthy(xaeT15KwSymP(low)) {
				return xaeRaise(alCat("Type error: keyword ", low, " is not a type parameter"))
			} else if (alTruthy(xaeKnownTypeSymP(p)) || (stringFind(raw, "/", 0) >= 0)) {
				return xaeRaise(alCat("Trait error: invalid type parameter ", low, " in trait ", tname))
			} else if alHas(seen, low) {
				return xaeRaise(alCat("Trait error: trait ", tname, " declares type parameter ", low, " twice"))
			} else {
				return xaeT15ParseTraitTparams(alTail(ps), tname, alPut(seen, low, true), alCons(low, acc))
			}
		}
	}
}

// Parses a multi-parameter trait header `(Name tp1 tp2 ...)` into `(values tname tps)`.
// local
func xaeT15ParseTraitHdr(hdr any, smap any) any {
	if ((!pairp(hdr)) ||
		(!alTruthy(xaeProperListP(hdr))) ||
		(!symbolp(alHead(hdr))) ||
		(alHead(hdr) == nil) ||
		(!pairp(alTail(hdr)))) {
		return xaeRaise("Trait error: expected (trait (Name a ...) ...)")
	} else {
		raw := alStr(alHead(hdr))
		_sp := xaeT15ChkNoLeadSpace(raw)
		low := stringDowncase(raw)
		if (alTruthy(xaeSymBangP(alHead(hdr))) ||
			alTruthy(xaeUserTypeNameClashP(alSym(xaeBaseName(low)))) ||
			alTruthy(xaeT15KwSymP(xaeBaseName(low))) ||
			(!alTruthy(xaeQualNameOkP(low)))) {
			return xaeRaise(alCat("Trait error: invalid trait name ", low))
		} else if (!(xaeLookupTrait(low, smap) == nil)) {
			return xaeRaise(alCat("Trait error: duplicate trait ", low))
		} else if ((!(alGet(smap, alSym(alCat("__stype:", low))) == nil)) ||
			(!(alGet(smap, alSym(alCat("__dtype:", low))) == nil)) ||
			(!(xaeLookupAlias(low, smap) == nil))) {
			return xaeRaise(alCat("Trait error: trait ", low, " conflicts with an existing type"))
		} else {
			return alValues(low, xaeT15ParseTraitTparams(alTail(hdr), low, map[any]any{}, nil))
		}
	}
}

// Maps each argument symbol of a supertrait entry `(Super tp1 ...)` to its 0-based index in `tps`.
// local
func xaeT15SuperArgIdxs(args any, tps any, sn string, tname string, acc any) any {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		a := alHead(args)
		alow := func() any { if (symbolp(a) && (!(a == nil))) { return stringDowncase(alStr(a)) }; return "" }()
		idx := xaeStrIndex(alow, tps, 0)
		if (idx < 0) {
			return xaeRaise(alCat("Trait error: supertrait ", sn, " of trait ", tname, " must be applied to type parameters of ", tname))
		} else {
			return xaeT15SuperArgIdxs(alTail(args), tps, sn, tname, alCons(idx, acc))
		}
	}
}

// Parses multi-parameter `:super` entries into `(values super-names super-maps)` where each map is `(super . idx-list)`.
// local
func xaeT15ParseSupers(es any, tname string, tps any, smap any, seen any, nacc any, macc any) (any, any) {
	if (!pairp(es)) {
		return reverse(nacc), reverse(macc)
	} else {
		e := alHead(es)
		if (!(pairp(e) &&
			alTruthy(xaeProperListP(e)) &&
			symbolp(alHead(e)) &&
			(!(alHead(e) == nil)) &&
			pairp(alTail(e)))) {
			return xaeRaise(alCat("Trait error: malformed supertrait ", xaeFormatSexp(e), " in trait ", tname))
		} else {
			sn := stringDowncase(alStr(alHead(e)))
			strec := xaeLookupTrait(sn, smap)
			want := func() any { if (strec == nil) { return 0 }; return xaeProperListLenLoop(xaeT15TrecTps(strec), 0) }()
			got := xaeProperListLenLoop(alTail(e), 0)
			if alEqual(sn, tname) {
				return xaeRaise(alCat("Trait error: supertrait cycle: ", tname, " -> ", tname))
			} else if (strec == nil) {
				return xaeRaise(alCat("Trait error: unknown supertrait ", sn, " of trait ", tname))
			} else if (!(want == got)) {
				return xaeRaise(alCat("Type error: trait ", sn, " expects ", alStr(want), " type arguments, got ", alStr(got)))
			} else {
				idxs := xaeT15SuperArgIdxs(alTail(e), tps, sn, tname, nil)
				skey := alCat(sn, ":", xaeFormatSexp(idxs))
				if alHas(seen, skey) {
					return xaeRaise(alCat("Trait error: duplicate supertrait ", sn, " in trait ", tname))
				} else {
					return xaeT15ParseSupers(
						alTail(es),
						tname,
						tps,
						smap,
						alPut(seen, skey, true),
						func() any { if alTruthy(xaeEffMemberP(sn, nacc)) { return nacc }; return alCons(sn, nacc) }(),
						alCons(alCons(sn, idxs), macc),
					)
				}
			}
		}
	}
}

// Splits a trait's body items into `(values assoc-entries method-entries)`.
// local
func xaeT15SplitTraitItems(items any, aacc any, macc any) any {
	if (!pairp(items)) {
		return alValues(reverse(aacc), reverse(macc))
	} else if alTruthy(xaeT15AssocFormP(alHead(items))) {
		return xaeT15SplitTraitItems(alTail(items), alCons(alHead(items), aacc), macc)
	} else {
		return xaeT15SplitTraitItems(alTail(items), aacc, alCons(alHead(items), macc))
	}
}

// Parses and validates `(:type Name Bound ...)` entries against the program-wide trait member namespace.
// local
func xaeT15ParseAssocs(aes any, tname string, tps any, tpset any, smap any, seen any, acc any) any {
	if (!pairp(aes)) {
		return reverse(acc)
	} else {
		a := alHead(aes)
		if (!(alTruthy(xaeProperListP(a)) &&
			pairp(alTail(a)) &&
			symbolp(alHead(alTail(a))) &&
			(!(alHead(alTail(a)) == nil)))) {
			return xaeRaise(alCat("Trait error: malformed associated type ", xaeFormatSexp(a), " in trait ", tname))
		} else {
			raw := alStr(alHead(alTail(a)))
			_sp := xaeT15ChkNoLeadSpace(raw)
			anm := stringDowncase(raw)
			base := xaeBaseName(anm)
			bnds := xaeT15ParseAssocBounds(alTail(alTail(a)), anm, tname, smap, nil)
			if (alTruthy(xaeSymBangP(alHead(alTail(a)))) ||
				alTruthy(xaeT15KwSymP(base)) ||
				(!alTruthy(xaeQualNameOkP(anm)))) {
				return xaeRaise(alCat("Trait error: invalid associated type name ", anm, " in trait ", tname))
			} else if (!(alTruthy(xaeT15rAssocClash(anm, tname, tpset, smap, seen)))) {
				return nil
			} else {
				return xaeT15ParseAssocs(
					alTail(aes),
					tname,
					tps,
					tpset,
					smap,
					alPut(seen, anm, true),
					alCons([]any{anm, bnds}, acc),
				)
			}
		}
	}
}

// Validates single-parameter trait bounds listed on `(:type Name Bound ...)`.
// local
func xaeT15ParseAssocBounds(bs any, anm string, tname string, smap any, acc any) any {
	if (!pairp(bs)) {
		return reverse(acc)
	} else {
		b := alHead(bs)
		if (!(symbolp(b) && (!(b == nil)))) {
			return xaeRaise(alCat("Trait error: invalid bound on associated type ", anm, " in trait ", tname))
		} else {
			bn := stringDowncase(alStr(b))
			btrec := xaeLookupTrait(bn, smap)
			if ((btrec == nil) || alTruthy(xaeT15MpTraitP(btrec))) {
				return xaeRaise(alCat("Trait error: associated type bound ", bn, " on ", anm, " must be a 1-parameter trait"))
			} else {
				return xaeT15ParseAssocBounds(alTail(bs), anm, tname, smap, alCons(bn, acc))
			}
		}
	}
}

// Rewrites bare associated type names `Elem` inside a trait into explicit projections `(Elem tp1 ... tpN)`.
// local
func xaeT15ExpandBareAssoc(texpr any, amap any, tps any) any {
	if (symbolp(texpr) && (!(texpr == nil)) && alHas(amap, stringDowncase(alStr(texpr)))) {
		return alCons(texpr, xaeT15SymsOfStrs(tps, nil))
	} else if (pairp(texpr) && alTruthy(xaeProperListP(texpr))) {
		h := alHead(texpr)
		if (symbolp(h) && (!(h == nil)) && alHas(amap, stringDowncase(alStr(h)))) {
			return alCons(h, xaeT15ExpandBareAssocList(alTail(texpr), amap, tps, nil))
		} else {
			return alCons(xaeT15ExpandBareAssoc(h, amap, tps), xaeT15ExpandBareAssocList(alTail(texpr), amap, tps, nil))
		}
	} else {
		return texpr
	}
}

// Helper mapping `xae-t15-expand-bare-assoc` over a list.
// local
func xaeT15ExpandBareAssocList(xs any, amap any, tps any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT15ExpandBareAssocList(
			alTail(xs),
			amap,
			tps,
			alCons(xaeT15ExpandBareAssoc(alHead(xs), amap, tps), acc),
		)
	}
}

// Converts a list of lowercase strings into symbols.
// local
func xaeT15SymsOfStrs(ss any, acc any) any {
	if (ss == nil) {
		return reverse(acc)
	} else {
		return xaeT15SymsOfStrs(alTail(ss), alCons(alSym(alHead(ss)), acc))
	}
}

// Builds a lowercase-name map of associated types declared by a trait (plus its supertraits).
// local
func xaeT15AssocMap(assocs any, acc any) any {
	if (!pairp(assocs)) {
		return acc
	} else {
		return xaeT15AssocMap(alTail(assocs), alPut(acc, alAt(alHead(assocs), 0), true))
	}
}

// True when `tp` appears in `texpr` outside associated-type projection arguments.
// local
func xaeT15MentionsTpOutsideProjP(texpr any, tp string, smap any) bool {
	if (symbolp(texpr) && (!(texpr == nil))) {
		return alEqual(stringDowncase(alStr(texpr)), tp)
	} else if alTruthy(xaeT15QuoteOrEffP(texpr)) {
		return nil
	} else if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		hs := stringDowncase(alStr(alHead(texpr)))
		if (!(xaeT15LookupAssoc(hs, smap) == nil)) {
			return nil
		} else if alTruthy(xaeT15RecordHeadP(hs)) {
			return xaeT15RecFieldsMentionTpP(alAt(xaeT15ParseRecord(texpr), 1), tp, smap)
		} else {
			return xaeT15ListMentionsTpP(alTail(texpr), tp, smap)
		}
	} else if pairp(texpr) {
		return (alTruthy(xaeT15MentionsTpOutsideProjP(alHead(texpr), tp, smap)) ||
			alTruthy(xaeT15MentionsTpOutsideProjP(alTail(texpr), tp, smap)))
	} else {
		return nil
	}
}

// True for a quoted singleton or capability list that carries no type variables.
// local
func xaeT15QuoteOrEffP(x any) bool {
	return (alTruthy(xaeT12QuoteTypeP(x)) || alTruthy(xaeSymBangP(x)))
}

// Checks whether any field type of a parsed record mentions `tp` outside projections.
// local
func xaeT15RecFieldsMentionTpP(fields any, tp string, smap any) bool {
	if (fields == nil) {
		return nil
	} else if alTruthy(xaeT15MentionsTpOutsideProjP(alAt(alHead(fields), 2), tp, smap)) {
		return true
	} else {
		return xaeT15RecFieldsMentionTpP(alTail(fields), tp, smap)
	}
}

// Checks whether any element of `xs` mentions `tp` outside projections.
// local
func xaeT15ListMentionsTpP(xs any, tp string, smap any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeT15MentionsTpOutsideProjP(alHead(xs), tp, smap)) {
		return true
	} else {
		return xaeT15ListMentionsTpP(alTail(xs), tp, smap)
	}
}

// Checks that a trait method mentions every trait type parameter outside projection arguments.
// local
func xaeT15ChkMethodMentionsAll(tps any, params any, ret any, mlow string, tname string, smap any) bool {
	if (!pairp(tps)) {
		return true
	} else {
		tp := alHead(tps)
		ptys := xaeT15ParamTys(params, nil)
		ok := alOr(
			xaeT15ListMentionsTpP(ptys, tp, smap),
			func() any {
				return xaeT15MentionsTpOutsideProjP(ret, tp, smap)
			},
		)
		if (!alTruthy(ok)) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " does not mention type parameter ", tp))
		} else {
			return xaeT15ChkMethodMentionsAll(alTail(tps), params, ret, mlow, tname, smap)
		}
	}
}

// Extracts raw parameter type expressions from `((x T) ...)`.
// local
func xaeT15ParamTys(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		return xaeT15ParamTys(
			alTail(ps),
			alCons(func() any { if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) { return alHead(alTail(alHead(ps))) }; return alSym("any") }(), acc),
		)
	}
}

// Rewrites bare associated type names across a `((x T) ...)` parameter list.
// local
func xaeT15ExpandParamsAssoc(ps any, amap any, tps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaeT15ExpandParamsAssoc(
			alTail(ps),
			amap,
			tps,
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return []any{alHead(p), xaeT15ExpandBareAssoc(alHead(alTail(p)), amap, tps)} }; return p }(), acc),
		)
	}
}

// Parses one Wave-T15 trait method (signature or default body) under N >= 1 type parameters and associated types.
// local
func xaeT15ParseTraitMethod(item any, tname string, tps any, tpset any, amap any, seen any, smap any) any {
	isDef := alAnd(pairp(item), func() any { return xaeImplDefHeadP(alHead(item)) })
	msig := func() any { if alTruthy(isDef) { return alTail(item) }; return item }()
	n := func() any { if pairp(msig) { return xaeProperListLenLoop(msig, 0) }; return -1 }()
	if ((!pairp(msig)) || (!symbolp(alHead(msig))) || (alHead(msig) == nil)) {
		return xaeRaise(alCat("Trait error: malformed method signature in trait ", tname))
	} else {
		mraw := alStr(alHead(msig))
		mlow := stringDowncase(mraw)
		params0 := func() any { if (n >= 2) { return alHead(alTail(msig)) }; return nil }()
		arrow := func() any { if (n >= 3) { return nth(2, msig) }; return nil }()
		ret0 := func() any { if (n >= 4) { return nth(3, msig) }; return nil }()
		tail := func() any { if (n >= 4) { return alTail(alTail(alTail(alTail(msig)))) }; return nil }()
		hasEff := alAnd(pairp(tail), func() any { return xaeTraitCapFormP(alHead(tail)) })
		eff := func() any { if alTruthy(hasEff) { return alHead(tail) }; return nil }()
		rest := func() any { if alTruthy(hasEff) { return alTail(tail) }; return tail }()
		owner := xaeTraitOfMethod(mlow, smap)
		if ((alLen(mraw) == 0) || (!alTruthy(xaeQualNameOkP(mlow))) || alTruthy(xaeSymBangP(alHead(msig)))) {
			return xaeRaise(alCat("Trait error: invalid method name ", mlow, " in trait ", tname))
		} else if (alHas(seen, mlow) ||
			(!(owner == nil)) ||
			(!(alGet(smap, alSym(alCat("__trait_at:", mlow))) == nil))) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " collides with an existing trait member"))
		} else if ((n < 4) || (!symbolp(arrow)) || (!(alEqual(stringDowncase(alStr(arrow)), "->")))) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"))
		} else if (xaeProperListLenLoop(params0, 0) < 1) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"))
		} else if alTruthy(xaeParamsBindResultP(params0)) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result"))
		} else {
			_rn := xaeChkReservedName(alSym(mlow))
			_ef := xaeT18bChkMethodEff(eff, map[any]any{}, mlow, tname)
			params := xaeT15ExpandParamsAssoc(params0, amap, tps, nil)
			ret := xaeT15ExpandBareAssoc(ret0, amap, tps)
			_pc := xaeTraitChkParams(params, mlow, tname, smap, tpset)
			_rc := xaeValidateAndExpandRetType(ret, smap, tpset, map[any]any{})
			_uq := xaeTraitChkUnique(params, ret, mlow, tname)
			_mn := xaeT15ChkMethodMentionsAll(tps, params, ret, mlow, tname, smap)
			self := func() any {
				si := xaeTraitSelfIdx(params, alHead(tps), 0)
				if (si < 0) {
					return 0
				} else {
					return si
				}
			}()
			ar := xaeProperListLenLoop(params, 0)
			if alTruthy(isDef) {
				ctrs, body := xaeTraitSplitCtrs(rest, nil)
				if (!pairp(body)) {
					return xaeRaise(alCat("Trait error: default method ", mlow, " of trait ", tname, " has an empty body"))
				} else {
					return []any{mlow, params, ret, eff, self, ar, ctrs, []any{alHead(item), body}}
				}
			} else {
				xaeTraitChkContracts(rest, mlow, tname)
				return []any{mlow, params, ret, eff, self, ar, rest}
			}
		}
	}
}

// Parses all method entries of a Wave-T15 trait.
// local
func xaeT15ParseTraitMethods(ms any, tname string, tps any, tpset any, amap any, seen any, smap any, acc any) any {
	if (!pairp(ms)) {
		return reverse(acc)
	} else {
		rec := xaeT15ParseTraitMethod(alHead(ms), tname, tps, tpset, amap, seen, smap)
		return xaeT15ParseTraitMethods(
			alTail(ms),
			tname,
			tps,
			tpset,
			amap,
			alPut(seen, alAt(rec, 0), true),
			smap,
			alCons(rec, acc),
		)
	}
}

// Registers each associated type of a trait in `smap` under `__trait_at:<name>`.
// local
func xaeT15RegAssocs(assocs any, tname string, ar int64, smap any) any {
	if (!pairp(assocs)) {
		return smap
	} else {
		a := alHead(assocs)
		return xaeT15RegAssocs(
			alTail(assocs),
			tname,
			ar,
			alPut(smap, alSym(alCat("__trait_at:", alAt(a, 0))), []any{tname, ar, alAt(a, 1)}),
		)
	}
}

// Evaluates a Wave-T15 multi-parameter or associated-type `(trait (Name tp1 ...) [:super ...] ...)` declaration.
func xaeT15EvalTrait(args any, genv any) (any, any) {
	smap := xaeGenvStructs(genv)
	tname, tps := xaeT15ParseTraitHdr(alHead(args), smap)
	tpset := xaeTparamSet(tps, map[any]any{})
	body := alTail(args)
	hasSup := alAnd(pairp(body), func() any { return xaeSuperKwP(alHead(body)) })
	supEs := func() any {
		if alTruthy(hasSup) {
			if (!pairp(alTail(body))) {
				return xaeRaise(alCat("Trait error: :super of trait ", tname, " names no supertrait"))
			} else {
				es := xaeSuperSpecEntries(alHead(alTail(body)))
				if (es == nil) {
					return xaeRaise(alCat("Trait error: malformed :super clause in trait ", tname))
				} else {
					return es
				}
			}
		} else {
			return nil
		}
	}()
	rawItems := func() any { if alTruthy(hasSup) { return alTail(alTail(body)) }; return body }()
	sups, smaps := xaeT15ParseSupers(supEs, tname, tps, smap, map[any]any{}, nil, nil)
	aes, mitems := xaeT15SplitTraitItems(rawItems, nil, nil)
	if ((mitems == nil) && (sups == nil) && (aes == nil)) {
		return xaeRaise(alCat("Trait error: trait ", tname, " declares no methods"))
	} else {
		assocs := xaeT15ParseAssocs(aes, tname, tps, tpset, smap, map[any]any{}, nil)
		smap1 := xaeT15RegAssocs(assocs, tname, xaeProperListLenLoop(tps, 0), smap)
		amap := xaeT15AssocMap(assocs, map[any]any{})
		ms := xaeT15ParseTraitMethods(mitems, tname, tps, tpset, amap, map[any]any{}, smap1, nil)
		_mm := xaeTraitChkMethodMods(ms, tname)
		_fr := xaeTraitChkFree(ms, tname, genv)
		trec := []any{tname, alHead(tps), ms, sups, tps, assocs, smaps}
		g1 := xaeGenvWithStructs(
			genv,
			alPut(alPut(smap1, alSym("__xat_any_trait"), true), xaeTraitKey(tname), trec),
		)
		g2 := xaeTraitRegisterMethods(ms, tname, g1)
		return alSym(tname), g2
	}
}

// Canonical tuple key string for an N-ary concrete impl target tuple (`(i64 str)` -> `"(i64 str)"`).
func xaeT15TupleKey(tys any) string {
	if (pairp(tys) && (alTail(tys) == nil)) {
		return alHead(tys)
	} else {
		return alCat("(", stringJoin(tys, " "), ")")
	}
}

// Splits an impl's member forms into `(values assoc-bindings def-forms)`.
// local
func xaeT15SplitImplItems(items any, bacc any, dacc any) any {
	if (!pairp(items)) {
		return alValues(reverse(bacc), reverse(dacc))
	} else if alTruthy(xaeT15AssocFormP(alHead(items))) {
		return xaeT15SplitImplItems(alTail(items), alCons(alHead(items), bacc), dacc)
	} else {
		return xaeT15SplitImplItems(alTail(items), bacc, alCons(alHead(items), dacc))
	}
}

// True when `texpr` contains any `!`-prefixed uniqueness annotation (ignoring concrete effects in `(fn ... eff)`).
// local
func xaeT15HasUniqBangP(texpr any) bool {
	if symbolp(texpr) {
		return (alTruthy(xaeSymBangP(texpr)) &&
			(!(alTruthy(xaeCapNameValidP(alSub(stringDowncase(alStr(texpr)), 1, alLen(alStr(texpr))))))) &&
			(!(alEqual(stringDowncase(alStr(texpr)), "!pure"))))
	} else if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		hs := stringDowncase(alStr(alHead(texpr)))
		if alTruthy(xaeSymBangP(alHead(texpr))) {
			return true
		} else if (alEqual(hs, "fn") || alEqual(hs, "function")) {
			return (pairp(alTail(texpr)) &&
				pairp(alTail(alTail(texpr))) &&
				(alTruthy(xaeT15ListHasUniqP(alHead(alTail(texpr)))) ||
					alTruthy(xaeT15HasUniqBangP(nth(2, texpr)))))
		} else if alEqual(hs, "quote") {
			return nil
		} else {
			return xaeT15ListHasUniqP(alTail(texpr))
		}
	} else if pairp(texpr) {
		return (alTruthy(xaeT15HasUniqBangP(alHead(texpr))) || alTruthy(xaeT15HasUniqBangP(alTail(texpr))))
	} else {
		return nil
	}
}

// Checks `xae-t15-has-uniq-bang-p` over a list of type expressions.
// local
func xaeT15ListHasUniqP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeT15HasUniqBangP(alHead(xs))) {
		return true
	} else {
		return xaeT15ListHasUniqP(alTail(xs))
	}
}

// Rejects any refined alias or inline refinement inside an associated type binding.
// local
func xaeT15ChkAssocNoRefine(texpr any, anm string, smap any, tpset any) bool {
	if symbolp(texpr) {
		low := stringDowncase(alStr(texpr))
		if ((!(alHas(tpset, low))) && (!(xaeT12RefineOf(texpr, smap, tpset) == nil))) {
			return xaeRaise(alCat("Type error: associated type ", anm, " cannot be bound to the refined alias ", alStr(texpr), "; bind its base type"))
		} else {
			return true
		}
	} else if alTruthy(xaeT12RefineP(texpr, smap, tpset)) {
		return xaeRaise(alCat("Type error: associated type ", anm, " cannot be bound to a refined type; bind its base type"))
	} else if pairp(texpr) {
		xaeT15ChkAssocNoRefine(alHead(texpr), anm, smap, tpset)
		return xaeT15ChkAssocNoRefine(alTail(texpr), anm, smap, tpset)
	} else {
		return true
	}
}

// Validates and collects `(:type Name T)` bindings for an impl, checking completeness, no `!`, no undeclared vars, no refinements.
// local
func xaeT15ParseImplAssocs(bs any, trec any, tname string, key string, tpset any, smap any, acc any) any {
	if (!pairp(bs)) {
		return xaeT15ChkAllAssocsBound(xaeT15TrecAssocs(trec), acc, tname, key)
	} else {
		b := alHead(bs)
		if (!(alTruthy(xaeProperListP(b)) &&
			(xaeProperListLenLoop(b, 0) == 3) &&
			symbolp(alHead(alTail(b))) &&
			(!(alHead(alTail(b)) == nil)))) {
			return xaeRaise(alCat("Impl error: malformed associated type binding ", xaeFormatSexp(b), " in impl ", tname))
		} else {
			anm := stringDowncase(alStr(alHead(alTail(b))))
			ty := nth(2, b)
			decl := xaeT15FindAssoc(xaeT15TrecAssocs(trec), anm)
			if (decl == nil) {
				return xaeRaise(alCat("Impl error: trait ", tname, " has no associated type ", anm))
			} else if alHas(acc, anm) {
				return xaeRaise(alCat("Impl error: duplicate binding for associated type ", anm, " in impl ", tname))
			} else if (alTruthy(xaeT15rChkBinding(ty, ty, smap)) && alTruthy(xaeT15HasUniqBangP(ty))) {
				return xaeRaise(alCat("Type error: associated type ", anm, " cannot be bound to a unique type"))
			} else {
				xaeValidateTypeExpr(ty, smap, tpset, map[any]any{}, nil, nil)
				xaeT15ChkAssocNoRefine(ty, anm, smap, tpset)
				return xaeT15ParseImplAssocs(alTail(bs), trec, tname, key, tpset, smap, alPut(acc, anm, ty))
			}
		}
	}
}

// Finds an associated type record `#(name bounds)` in a trait's assoc list, or nil.
// local
func xaeT15FindAssoc(assocs any, nm string) any {
	if (!pairp(assocs)) {
		return nil
	} else if (alEqual(alAt(alHead(assocs), 0), nm) ||
		alEqual(xaeBaseName(alAt(alHead(assocs), 0)), xaeBaseName(nm))) {
		return alHead(assocs)
	} else {
		return xaeT15FindAssoc(alTail(assocs), nm)
	}
}

// Verifies every associated type declared by `tname` is bound in `bmap`.
// local
func xaeT15ChkAllAssocsBound(assocs any, bmap any, tname string, key string) any {
	if (!pairp(assocs)) {
		return bmap
	} else {
		anm := alAt(alHead(assocs), 0)
		if (alHas(bmap, anm) || alHas(bmap, xaeBaseName(anm))) {
			return xaeT15ChkAllAssocsBound(alTail(assocs), bmap, tname, key)
		} else {
			return xaeRaise(alCat("Impl error: impl of trait ", tname, " for ", key, " does not bind associated type ", anm))
		}
	}
}

// Validates concrete impl target types `T1 ... Tn`, rejecting structural records and unknown types.
// local
func xaeT15ChkConcTargets(ts any, tname string, smap any, acc any) any {
	if (!pairp(ts)) {
		return reverse(acc)
	} else {
		t0 := alHead(ts)
		et := xaeExpandType(t0, smap, map[any]any{}, map[any]any{}, map[any]any{})
		if alTruthy(xaeT15RecordFormP(et)) {
			return xaeRaise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
		} else if (!(symbolp(t0) && (!(t0 == nil)))) {
			return xaeRaise(alCat("Impl error: invalid target type ", xaeFormatSexp(t0), " for trait ", tname))
		} else {
			ty := stringDowncase(alStr(t0))
			if (!(alTruthy(xaeImplTargetOkP(ty, smap)))) {
				return xaeRaise(alCat("Impl error: invalid target type ", ty, " for trait ", tname))
			} else {
				return xaeT15ChkConcTargets(alTail(ts), tname, smap, alCons(ty, acc))
			}
		}
	}
}

// Parses one position of a parameterized impl target tuple into `(conc ty)`, `(ctor head vars)`, or `(var v)`.
// local
func xaeT15ParsePatPos(p any, tpset any, tname string, smap any, seen any) any {
	if (symbolp(p) && (!(p == nil))) {
		low := stringDowncase(alStr(p))
		if alHas(tpset, low) {
			if alHas(seen, low) {
				return xaeRaise(alCat("Impl error: impl variable ", low, " occurs twice in the target of trait ", tname))
			} else {
				return alValues([]any{alSym("var"), low}, alPut(seen, low, true), nil)
			}
		} else if alTruthy(xaeT15RecordFormP(xaeExpandType(p, smap, map[any]any{}, map[any]any{}, map[any]any{}))) {
			return xaeRaise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
		} else if alTruthy(xaeImplTargetOkP(low, smap)) {
			return alValues([]any{alSym("conc"), low}, seen, true)
		} else {
			return xaeRaise(alCat("Impl error: invalid target type ", low, " for trait ", tname))
		}
	} else if (pairp(p) && alTruthy(xaeProperListP(p)) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
		ctor := stringDowncase(alStr(alHead(p)))
		if alTruthy(xaeT15RecordHeadP(ctor)) {
			return xaeRaise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
		} else {
			kind, arity := xaeImplParCtor(ctor, smap)
			if alEqual(kind, "") {
				return xaeRaise(alCat("Impl error: invalid target type ", xaeFormatSexp(p), " for trait ", tname))
			} else if (!(xaeProperListLenLoop(alTail(p), 0) == arity)) {
				return xaeRaise(alCat("Impl error: target type ", xaeFormatSexp(p), " of impl ", tname, " expects ", alStr(arity), " type arguments"))
			} else {
				vars, seen2 := xaeT15ParseCtorVars(alTail(p), tpset, tname, seen, nil)
				return alValues([]any{alSym("ctor"), ctor, vars}, seen2, true)
			}
		}
	} else {
		return xaeRaise(alCat("Impl error: invalid target type ", xaeFormatSexp(p), " for trait ", tname))
	}
}

// Validates constructor pattern arguments are distinct impl type variables.
// local
func xaeT15ParseCtorVars(args any, tpset any, tname string, seen any, acc any) (any, any) {
	if (!pairp(args)) {
		return reverse(acc), seen
	} else {
		a := alHead(args)
		if (!(symbolp(a) && (!(a == nil)))) {
			return xaeRaise(alCat("Impl error: invalid pattern argument ", xaeFormatSexp(a), " in impl ", tname))
		} else {
			low := stringDowncase(alStr(a))
			if (!(alHas(tpset, low))) {
				return xaeRaise(alCat("Impl error: undeclared impl variable ", low, " in target of trait ", tname))
			} else if alHas(seen, low) {
				return xaeRaise(alCat("Impl error: impl variable ", low, " occurs twice in the target of trait ", tname))
			} else {
				return xaeT15ParseCtorVars(alTail(args), tpset, tname, alPut(seen, low, true), alCons(low, acc))
			}
		}
	}
}

// Parses all target positions of a parameterized impl, verifying linearity and at least one anchored position.
// local
func xaeT15ParsePatTuple(ps any, tpset any, tname string, smap any, seen any, anchored any, acc any) (any, any) {
	if (!pairp(ps)) {
		if (!alTruthy(anchored)) {
			return xaeRaise(alCat("Impl error: impl of ", tname, " must anchor at least one position"))
		} else {
			return reverse(acc), seen
		}
	} else {
		pat, seen2, anch2 := xaeT15ParsePatPos(alHead(ps), tpset, tname, smap, seen)
		return xaeT15ParsePatTuple(
			alTail(ps),
			tpset,
			tname,
			smap,
			seen2,
			alOr(anchored, func() any { return anch2 }),
			alCons(pat, acc),
		)
	}
}

// True when two target pattern positions unify (var with anything, conc with equal conc, ctor with equal head).
// local
func xaeT15PatPosOverlapP(p1 any, p2 any) bool {
	k1 := alAt(p1, 0)
	k2 := alAt(p2, 0)
	if (alEq(k1, alSym("var")) || alEq(k2, alSym("var"))) {
		return true
	} else if (alEq(k1, alSym("conc")) && alEq(k2, alSym("conc"))) {
		return alEqual(alAt(p1, 1), alAt(p2, 1))
	} else if (alEq(k1, alSym("ctor")) && alEq(k2, alSym("ctor"))) {
		return alEqual(alAt(p1, 1), alAt(p2, 1))
	} else {
		return nil
	}
}

// True when two target pattern tuples of equal arity overlap position-wise.
// local
func xaeT15PatTupleOverlapP(ts1 any, ts2 any) bool {
	if ((ts1 == nil) && (ts2 == nil)) {
		return true
	} else if ((ts1 == nil) || (ts2 == nil)) {
		return nil
	} else if alTruthy(xaeT15PatPosOverlapP(alHead(ts1), alHead(ts2))) {
		return xaeT15PatTupleOverlapP(alTail(ts1), alTail(ts2))
	} else {
		return nil
	}
}

// Checks that a new impl's pattern tuple does not overlap any previously registered impl of `tname` (`key` is the
// new impl's target display, used only in the diagnostic).
// local
func xaeT15ChkOverlap(pats any, key string, tname string, smap any) bool {
	return xaeT15ChkOverlapLoop(
		alMapGetOr(smap, alSym(alCat("__impl_pats:", tname)), nil),
		pats,
		key,
		tname,
	)
}

// Walks existing registered impl entries `#(key pats ...)` checking for position-wise overlap.
// local
func xaeT15ChkOverlapLoop(entries any, pats any, key string, tname string) bool {
	if (!pairp(entries)) {
		return true
	} else {
		e := alHead(entries)
		if alTruthy(xaeT15PatTupleOverlapP(pats, alAt(e, 1))) {
			return xaeRaise(alCat("Impl error: overlapping impls of trait ", tname, " for ", xaeT15rTgtDisp(alAt(e, 4)), " and ", key))
		} else {
			return xaeT15ChkOverlapLoop(alTail(entries), pats, key, tname)
		}
	}
}

// Formats a pattern tuple into a unique canonical key string (N = 1 constructor uses bare head for Wave-T11 parity).
// local
func xaeT15PatKey(pats any, acc any) string {
	if ((acc == nil) &&
		pairp(pats) &&
		(alTail(pats) == nil) &&
		alEq(alAt(alHead(pats), 0), alSym("ctor"))) {
		return alAt(alHead(pats), 1)
	} else if (!pairp(pats)) {
		return xaeT15TupleKey(reverse(acc))
	} else {
		p := alHead(pats)
		return xaeT15PatKey(
			alTail(pats),
			alCons(func() any {
				if alEq(alAt(p, 0), alSym("conc")) {
					return alAt(p, 1)
				} else if alEq(alAt(p, 0), alSym("var")) {
					return "_"
				} else {
					return alCat("(", alAt(p, 1), ")")
				}
			}(), acc),
		)
	}
}

// Substitutes multiple trait type parameters and associated type bindings inside a surface type expression.
// local
func xaeT15SubstMany(texpr any, submap any) any {
	if (symbolp(texpr) && (!(texpr == nil))) {
		low := stringDowncase(alStr(texpr))
		if alHas(submap, low) {
			return alGet(submap, low)
		} else {
			return texpr
		}
	} else if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		h := stringDowncase(alStr(alHead(texpr)))
		if alHas(submap, alCat("at:", h)) {
			return alGet(submap, alCat("at:", h))
		} else {
			return alCons(alHead(texpr), xaeT15SubstManyList(alTail(texpr), submap, nil))
		}
	} else if pairp(texpr) {
		return alCons(xaeT15SubstMany(alHead(texpr), submap), xaeT15SubstMany(alTail(texpr), submap))
	} else {
		return texpr
	}
}

// Helper mapping `xae-t15-subst-many` over a list.
// local
func xaeT15SubstManyList(xs any, submap any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT15SubstManyList(alTail(xs), submap, alCons(xaeT15SubstMany(alHead(xs), submap), acc))
	}
}

// Builds a substitution map from trait parameter names + associated type bindings to target types.
// local
func xaeT15BuildSubmap(tps any, targets any, abinds any, acc any) any {
	if ((!pairp(tps)) || (!pairp(targets))) {
		return xaeT15AddAssocSubs(mapKeys(abinds), abinds, acc)
	} else {
		return xaeT15BuildSubmap(
			alTail(tps),
			alTail(targets),
			abinds,
			alPut(acc, alHead(tps), alHead(targets)),
		)
	}
}

// Adds `at:<assoc>` and bare `<assoc>` entries from an impl's associated type binding map.
// local
func xaeT15AddAssocSubs(ks any, abinds any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		v := alGet(abinds, k)
		b := xaeBaseName(k)
		return xaeT15AddAssocSubs(
			alTail(ks),
			abinds,
			alPut(alPut(alPut(alPut(acc, k, v), alCat("at:", k), v), b, v), alCat("at:", b), v),
		)
	}
}

// Compiles and installs each `(def m ...)` method of a Wave-T15 impl into `genv`, returning `(values tbl genv)`.
// local
func xaeT15InstallImplDefs(dfs any, trec any, tname string, key string, btp any, abinds any, genv any, tbl any) (any, any) {
	if (!pairp(dfs)) {
		return tbl, genv
	} else {
		d := alHead(dfs)
		if (!(pairp(d) &&
			alTruthy(xaeProperListP(d)) &&
			alTruthy(xaeImplDefHeadP(alHead(d))) &&
			pairp(alTail(d)) &&
			symbolp(alHead(alTail(d))) &&
			(!(alHead(alTail(d)) == nil)))) {
			return xaeRaise(alCat("Impl error: malformed method definition in impl of trait ", tname))
		} else {
			mlow := stringDowncase(alStr(alHead(alTail(d))))
			rec := xaeTraitMethodRec(alAt(trec, 2), mlow)
			if (rec == nil) {
				return xaeRaise(alCat("Impl error: trait ", tname, " has no method ", mlow))
			} else {
				mnm := alAt(rec, 0)
				paramsRaw := nth(2, d)
				after := alTail(alTail(alTail(d)))
				hasRet := xaeReturnArrowP(after)
				rawret := func() any { if alTruthy(hasRet) { return xaeReturnTypeWithBody(after, "impl") }; return nil }()
				after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
				rem := xaeSplitDefunCap(after1, map[any]any{})
				cinfo := xaeSplitContractsLoop(rem, nil, nil, nil)
				body := alAt(cinfo, 3)
				smap := xaeGenvStructs(genv)
				pinfo := xaeParseParamsWithReqs(paramsRaw, "impl", smap, btp, map[any]any{})
				params := alAt(pinfo, 0)
				preqs := append(alAt(pinfo, 1), alAt(cinfo, 0))
				clo := xaeMakeCloTrc(
					params,
					body,
					nil,
					genv,
					alCat(tname, ":", key, ":", mnm),
					preqs,
					alAt(cinfo, 1),
					alAt(cinfo, 2),
					xaeOptPts(xaeParamsPtypes(paramsRaw, btp, smap)),
					func() any { if alTruthy(hasRet) { return xaeRetMarker(rawret, btp, smap) }; return nil }(),
					alAt(pinfo, 2),
					xaeCapsOfDef(
						after1,
						map[any]any{},
						nil,
						alOr(hasRet, func() any { return xaeCapsTypedParamsP(paramsRaw) }),
						paramsRaw,
						nil,
					),
				)
				ng := xaeEnvDefineGlobal(xaeImplFnSym(tname, key, mnm), clo, genv)
				return xaeT15InstallImplDefs(
					alTail(dfs),
					trec,
					tname,
					key,
					btp,
					abinds,
					ng,
					alPut(tbl, alSym(mnm), true),
				)
			}
		}
	}
}

// Installs trait default methods omitted by a Wave-T15 impl after substituting target types and associated bindings.
// local
func xaeT15FillDefaults(ms any, tname string, key string, submap any, btp any, genv any, tbl any) (any, any) {
	if (!pairp(ms)) {
		return tbl, genv
	} else {
		rec := alHead(ms)
		mnm := alAt(rec, 0)
		if ((!(alGet(tbl, alSym(mnm)) == nil)) || (alLen(rec) < 8) || (!(vecp(alAt(rec, 7))))) {
			return xaeT15FillDefaults(alTail(ms), tname, key, submap, btp, genv, tbl)
		} else {
			dvec := alAt(rec, 7)
			paramsRaw := xaeT15SubstMany(alAt(rec, 1), submap)
			retRaw := xaeT15SubstMany(alAt(rec, 2), submap)
			smap := xaeGenvStructs(genv)
			pinfo := xaeParseParamsWithReqs(paramsRaw, "impl", smap, btp, map[any]any{})
			clo := xaeMakeCloTrc(
				alAt(pinfo, 0),
				alAt(dvec, 1),
				nil,
				genv,
				alCat(tname, ":", key, ":", mnm),
				alAt(pinfo, 1),
				nil,
				nil,
				xaeOptPts(xaeParamsPtypes(paramsRaw, btp, smap)),
				xaeRetMarker(retRaw, btp, smap),
				alAt(pinfo, 2),
				xaeCapsSpecMask(
					func() any { if pairp(alAt(dvec, 0)) { return alHead(alAt(dvec, 0)) }; return nil }(),
					map[any]any{},
					true,
				),
			)
			ng := xaeEnvDefineGlobal(xaeImplFnSym(tname, key, mnm), clo, genv)
			return xaeT15FillDefaults(alTail(ms), tname, key, submap, btp, ng, alPut(tbl, alSym(mnm), true))
		}
	}
}

// Evaluates a Wave-T15 concrete or parameterized N-ary / associated-type `(impl ...)` declaration.
func xaeT15EvalImpl(args any, genv any) any {
	smap := xaeGenvStructs(genv)
	isp := alAnd(
		xaeT15ImplParFormP(args),
		func() any {
			return (!(alTruthy(xaeImplPlainHdrP(alHead(args), smap))))
		},
	)
	hdr := func() any { if alTruthy(isp) { return alHead(alTail(args)) }; return alHead(args) }()
	items := func() any { if alTruthy(isp) { return alTail(alTail(args)) }; return alTail(args) }()
	if (!(pairp(hdr) && alTruthy(xaeProperListP(hdr)) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil)))) {
		return xaeRaise("Impl error: expected (impl (Trait Type ...) ...)")
	} else {
		tname := stringDowncase(alStr(alHead(hdr)))
		trec := xaeLookupTrait(tname, smap)
		if (trec == nil) {
			return xaeRaise(alCat("Impl error: unknown trait ", tname))
		} else {
			tps := xaeT15TrecTps(trec)
			want := xaeProperListLenLoop(tps, 0)
			got := xaeProperListLenLoop(alTail(hdr), 0)
			if (!(want == got)) {
				return xaeRaise(alCat("Type error: trait ", tname, " expects ", alStr(want), " type arguments, got ", alStr(got)))
			} else if alTruthy(isp) {
				return xaeT15EvalImplPar(alHead(args), alTail(hdr), items, trec, tname, smap, genv)
			} else {
				return xaeT15EvalImplConc(alTail(hdr), items, trec, tname, smap, genv)
			}
		}
	}
}

// Evaluates a concrete Wave-T15 impl `(impl (Trait T1 ... Tn) [:type ...] (def ...) ...)`.
// local
func xaeT15EvalImplConc(targets any, items any, trec any, tname string, smap any, genv any) (any, any) {
	tys := xaeT15ChkConcTargets(targets, tname, smap, nil)
	key := xaeT15TupleKey(tys)
	pats := xaeT15ConcPats(tys, nil)
	_ov := xaeT15ChkOverlap(pats, xaeT15rTgtDisp(targets), tname, smap)
	abs, dfs := xaeT15SplitImplItems(items, nil, nil)
	abinds := xaeT15ParseImplAssocs(abs, trec, tname, key, map[any]any{}, smap, map[any]any{})
	submap := xaeT15BuildSubmap(xaeT15TrecTps(trec), targets, abinds, map[any]any{})
	_sg := xaeT15rChkMpSigs(dfs, trec, tname, xaeT15rTgtDisp(targets), submap, map[any]any{}, smap)
	tbl1, g1 := xaeT15InstallImplDefs(dfs, trec, tname, key, map[any]any{}, abinds, genv, map[any]any{})
	tbl2, g2 := xaeT15FillDefaults(alAt(trec, 2), tname, key, submap, map[any]any{}, g1, tbl1)
	_cm := xaeImplChkComplete(alAt(trec, 2), tbl2, tname, key)
	sm0 := xaeGenvStructs(g2)
	oldPs := alMapGetOr(sm0, alSym(alCat("__impl_pats:", tname)), nil)
	ent := []any{key, pats, nil, abinds, targets}
	pend := []any{tname, key, targets, map[any]any{}, nil, abinds, trec}
	sm1 := alPut(alPut(alPut(alPut(sm0, xaeImplKey(tname, key), tbl2), alSym(alCat("__impl_pats:", tname)), alCons(ent, oldPs)), alSym(alCat("__impl_at:", tname, ":", key)), abinds), alSym("__xat_t15_pending"), alCons(pend, alMapGetOr(sm0, alSym("__xat_t15_pending"), nil)))
	return alSym(alCat(tname, ":", key)), xaeGenvWithStructs(g2, sm1)
}

// Wraps each concrete type name as a `(conc ty)` pattern entry for overlap checking.
// local
func xaeT15ConcPats(tys any, acc any) any {
	if (!pairp(tys)) {
		return reverse(acc)
	} else {
		return xaeT15ConcPats(alTail(tys), alCons([]any{alSym("conc"), alHead(tys)}, acc))
	}
}

// Evaluates a parameterized Wave-T15 impl `(impl (tpdecl ...) (Trait P1 ... Pn) [:type ...] (def ...) ...)`.
// local
func xaeT15EvalImplPar(tpdecls any, targets any, items any, trec any, tname string, smap any, genv any) any {
	tps, eps, cns, _ := xaeParseFnTparamsLoop(tpdecls, alCat("impl ", tname), map[any]any{}, nil, nil, nil)
	if pairp(eps) {
		return xaeRaise(alCat("Impl error: effect parameters are not supported in impl ", tname))
	} else if (tps == nil) {
		return xaeRaise(alCat("Impl error: parameterized impl of trait ", tname, " declares no type parameters"))
	} else {
		tpset := xaeTparamSet(tps, map[any]any{})
		pats, _ := xaeT15ParsePatTuple(targets, tpset, tname, smap, map[any]any{}, nil, nil)
		key := xaeT15PatKey(pats, nil)
		_ov := xaeT15ChkOverlap(pats, xaeT15rTgtDisp(targets), tname, smap)
		_cv := xaeImplParChkCons(cns, tname, key, smap)
		abs, dfs := xaeT15SplitImplItems(items, nil, nil)
		abinds := xaeT15ParseImplAssocs(abs, trec, tname, xaeT15rTgtDisp(targets), tpset, smap, map[any]any{})
		submap := xaeT15BuildSubmap(xaeT15TrecTps(trec), targets, abinds, map[any]any{})
		_sg := xaeT15rChkMpSigs(dfs, trec, tname, xaeT15rTgtDisp(targets), submap, tpset, smap)
		tbl1, g1 := xaeT15InstallImplDefs(dfs, trec, tname, key, tpset, abinds, genv, map[any]any{})
		tbl2, g2 := xaeT15FillDefaults(alAt(trec, 2), tname, key, submap, tpset, g1, tbl1)
		_cm := xaeImplChkComplete(alAt(trec, 2), tbl2, tname, key)
		sm0 := xaeGenvStructs(g2)
		oldPs := alMapGetOr(sm0, alSym(alCat("__impl_pats:", tname)), nil)
		ent := []any{key, pats, cns, abinds, targets}
		pend := []any{tname, key, targets, tpset, cns, abinds, trec}
		sm1 := alPut(alPut(alPut(alPut(sm0, xaeImplKey(tname, key), tbl2), alSym(alCat("__impl_pats:", tname)), alCons(ent, oldPs)), alSym(alCat("__impl_at:", tname, ":", key)), abinds), alSym("__xat_t15_pending"), alCons(pend, alMapGetOr(sm0, alSym("__xat_t15_pending"), nil)))
		return alValues(alSym(alCat(tname, ":", key)), xaeGenvWithStructs(g2, sm1))
	}
}

// Runtime dispatch for multi-parameter trait methods whose trait parameters are determined by argument values.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT15DispMp(trec any, tr string, m string, argVals any, smap any, genv any, d int64) any {
	tps := xaeT15TrecTps(trec)
	mrec := xaeTraitMethodRec(alAt(trec, 2), m)
	ps := func() any { if (mrec == nil) { return nil }; return alAt(mrec, 1) }()
	vmap := xaeT15RtBindArgs(ps, argVals, tps, smap, map[any]any{})
	entries := alMapGetOr(smap, alSym(alCat("__impl_pats:", tr)), nil)
	hit := xaeT15RtFindImpl(entries, tps, vmap, smap)
	if (hit == nil) {
		return xaeRaise(alCat("Type error: types ", xaeT15RtTupleStr(tps, vmap, smap, nil), " do not implement trait ", tr))
	} else {
		key := alAt(hit, 0)
		fn := alGet(xaeGenvBindings(genv), xaeImplFnSym(tr, key, m))
		if (!alTruthy(functionp(fn))) {
			return xaeRaise(alCat("Type error: impl of trait ", tr, " for ", key, " defines no method ", m))
		} else {
			return xaeApplyTailD(fn, argVals, genv, d)
		}
	}
}

// Maps each trait type parameter that directly types a parameter to its runtime argument value.
// local
func xaeT15RtBindArgs(ps any, args any, tps any, smap any, acc any) any {
	if ((!pairp(ps)) || (!pairp(args))) {
		return acc
	} else {
		pty := alHead(alTail(alHead(ps)))
		v := alHead(args)
		if (symbolp(pty) && (!(pty == nil)) && alTruthy(xaeEffMemberP(stringDowncase(alStr(pty)), tps))) {
			return xaeT15RtBindArgs(alTail(ps), alTail(args), tps, smap, alPut(acc, stringDowncase(alStr(pty)), v))
		} else {
			return xaeT15RtBindArgs(alTail(ps), alTail(args), tps, smap, acc)
		}
	}
}

// Formats runtime argument type names for a multi-parameter missing-impl diagnostic.
// local
func xaeT15RtTupleStr(tps any, vmap any, smap any, acc any) string {
	if (!pairp(tps)) {
		return alCat("(", stringJoin(reverse(acc), " "), ")")
	} else {
		tp := alHead(tps)
		return xaeT15RtTupleStr(
			alTail(tps),
			vmap,
			smap,
			alCons(func() any { if alHas(vmap, tp) { return xaeTraitValTyname(alGet(vmap, tp), smap) }; return "?" }(), acc),
		)
	}
}

// Scores how specifically runtime value `v` matches pattern position `pat` (-1 = no match, higher = more specific:
// exact concrete 4 > proper list/vec/pvec/struct 3 > pair 2 > nullable `?` 1 > blanket var 0).
// local
func xaeT15RtPosScore(pat any, v any, smap any) int64 {
	k := alAt(pat, 0)
	if alEq(k, alSym("var")) {
		return 0
	} else if alEq(k, alSym("conc")) {
		if alEqual(xaeTraitValTyname(v, smap), alAt(pat, 1)) {
			return 4
		} else {
			return -1
		}
	} else if alEq(k, alSym("ctor")) {
		c := alAt(pat, 1)
		if alEqual(c, "list") {
			if ((v == nil) || (pairp(v) && alTruthy(xaeProperListP(v)))) {
				return 3
			} else {
				return -1
			}
		} else if alEqual(c, "pair") {
			if pairp(v) {
				return 2
			} else {
				return -1
			}
		} else if alEqual(c, "vec") {
			if alTruthy(xaeVecp(v)) {
				return 3
			} else {
				return -1
			}
		} else if alEqual(c, "pvec") {
			if (alTruthy(xaePlainVecP(v)) && alTruthy(pvecp(v))) {
				return 3
			} else {
				return -1
			}
		} else if alEqual(c, "?") {
			return 1
		} else {
			if alEqual(xaeTraitValTyname(v, smap), c) {
				return 3
			} else {
				return -1
			}
		}
	} else {
		return -1
	}
}

// Sums per-position specificity scores for an impl entry, returning -1 if any position fails to match.
// local
func xaeT15RtEntryScore(pats any, tps any, vmap any, smap any, acc int64) int64 {
	if ((!pairp(pats)) || (!pairp(tps))) {
		return acc
	} else if (!(alHas(vmap, alHead(tps)))) {
		return -1
	} else {
		sc := xaeT15RtPosScore(alHead(pats), alGet(vmap, alHead(tps)), smap)
		if (sc < 0) {
			return -1
		} else {
			return xaeT15RtEntryScore(alTail(pats), alTail(tps), vmap, smap, alWrap((acc + sc)))
		}
	}
}

// Finds the most-specific registered impl entry matching all bound argument positions of a multi-parameter call.
// local
func xaeT15RtFindImpl(entries any, tps any, vmap any, smap any) any {
	return xaeT15RtFindBest(entries, tps, vmap, smap, nil, -1)
}

// Tracks the highest-scoring matching impl entry across `entries`.
// local
func xaeT15RtFindBest(entries any, tps any, vmap any, smap any, best any, bestSc int64) any {
	if (!pairp(entries)) {
		return best
	} else {
		sc := xaeT15RtEntryScore(alAt(alHead(entries), 1), tps, vmap, smap, 0)
		if (sc > bestSc) {
			return xaeT15RtFindBest(alTail(entries), tps, vmap, smap, alHead(entries), sc)
		} else {
			return xaeT15RtFindBest(alTail(entries), tps, vmap, smap, best, bestSc)
		}
	}
}

// Validates `:where` constraints of a `def` header against declared traits and associated types in `smap`.
func xaeT15ValidateWhereCons(wcons any, fname string, tpset any, smap any) bool {
	if (!pairp(wcons)) {
		return true
	} else {
		c := alHead(wcons)
		if alEq(alAt(c, 0), alSym("trait")) {
			tr := alAt(c, 1)
			args := alAt(c, 2)
			trec := xaeLookupTrait(tr, smap)
			if (trec == nil) {
				return xaeRaise(alCat("Type error: unknown trait ", tr, " in :where of ", fname))
			} else if (!(xaeProperListLenLoop(args, 0) == xaeProperListLenLoop(xaeT15TrecTps(trec), 0))) {
				return xaeRaise(alCat("Type error: trait ", tr, " expects ", alStr(xaeProperListLenLoop(xaeT15TrecTps(trec), 0)), " type arguments, got ", alStr(xaeProperListLenLoop(args, 0))))
			} else {
				return xaeT15ValidateWhereCons(alTail(wcons), fname, tpset, smap)
			}
		} else {
			anm := alAt(c, 1)
			arec := xaeT15LookupAssoc(anm, smap)
			if (arec == nil) {
				return xaeRaise(alCat("Type error: unknown associated type ", anm, " in :where of ", fname))
			} else {
				return xaeT15ValidateWhereCons(alTail(wcons), fname, tpset, smap)
			}
		}
	}
}

// Rejects any constrained generic header variable that appears only in `:where` or inside projection arguments.
func xaeT15ChkDefHdrAndBody(fname string, tps any, cns any, wcons any, params any, hasRet any, rawret any, body any, smap any) bool {
	ptys := xaeT15ParamTys(params, nil)
	return xaeT15ChkHdrDetLoop(
		tps,
		fname,
		ptys,
		func() any { if alTruthy(hasRet) { return rawret }; return nil }(),
		smap,
	)
}

// Checks each header type variable is determined by parameter types or return type outside projections.
// local
func xaeT15ChkHdrDetLoop(tps any, fname string, ptys any, rawret any, smap any) bool {
	if (!pairp(tps)) {
		return true
	} else {
		tp := alHead(tps)
		if (alTruthy(xaeT15ListMentionsTpP(ptys, tp, smap)) ||
			((!(rawret == nil)) && alTruthy(xaeT15MentionsTpOutsideProjP(rawret, tp, smap)))) {
			return xaeT15ChkHdrDetLoop(alTail(tps), fname, ptys, rawret, smap)
		} else {
			return xaeRaise(alCat("Type error: type parameter ", tp, " of ", fname, " is not determined by its parameters or result (it appears only in :where or inside projections)"))
		}
	}
}

// Fast-path gate: true only when the program contains Wave-T15 traits, `:where`, `:type`, or `record`/`!record`.
// local
func xaeT15FormsNeedP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else if alTruthy(xaeT15FormUsesP(alHead(forms))) {
		return true
	} else {
		return xaeT15FormsNeedP(alTail(forms))
	}
}

// Bounded recursive scan for any Wave-T15 construct in one top-level form.
// local
func xaeT15FormUsesP(x any) bool {
	if symbolp(x) {
		low := stringDowncase(alStr(x))
		return (alEqual(low, "record") ||
			alEqual(low, "!record") ||
			alEqual(low, ":where") ||
			alEqual(low, ":type"))
	} else if pairp(x) {
		h := func() any { if (symbolp(alHead(x)) && (!(alHead(x) == nil))) { return stringDowncase(alStr(alHead(x))) }; return "" }()
		if (alEqual(h, "trait") &&
			pairp(alTail(x)) &&
			pairp(alHead(alTail(x))) &&
			(xaeProperListLenLoop(alHead(alTail(x)), 0) >= 3)) {
			return true
		} else if (alEqual(h, "quote") || alEqual(h, "quasiquote")) {
			return nil
		} else {
			return (alTruthy(xaeT15FormUsesP(alHead(x))) || alTruthy(xaeT15FormUsesP(alTail(x))))
		}
	} else {
		return nil
	}
}

// Runs the Wave-T15 static record audit and return-only trait call resolution / stamping pass.
// Programs using no Wave-T15 features bypass this pass immediately with zero overhead.
func xaeT15StaticAndRewrite(forms any, smap any) any {
	if (!alTruthy(xaeT15FormsNeedP(forms))) {
		return forms
	} else {
		ctx := xaeT15CollectProgCtx(forms, smap)
		_ra := xaeT15RecAuditForms(forms, ctx)
		rw := xaeT15StampForms(forms, ctx, nil)
		return rw
	}
}

// Indexes traits, impls, associated-type bindings, and function signatures for the Wave-T15 static pass.
// local
func xaeT15CollectProgCtx(forms any, smap any) any {
	return xaeT15CollectLoop(forms, smap, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
}

// Spine walk collecting top-level traits, impls, and typed function signatures into `#(smap traits impls methods fsigs)`.
// local
func xaeT15CollectLoop(forms any, smap any, traits any, impls any, methods any, fsigs any) any {
	if (!pairp(forms)) {
		return []any{smap, traits, impls, methods, fsigs}
	} else {
		f := alHead(forms)
		h := func() any { if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		if (alEqual(h, "trait") &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			symbolp(alHead(alHead(alTail(f))))) {
			tnm := stringDowncase(alStr(alHead(alHead(alTail(f)))))
			tps := xaeT18bStripEffSyms(alTail(alHead(alTail(f))))
			body := alTail(alTail(f))
			hasSup := alAnd(
				pairp(body),
				func() any {
					return alAnd(xaeSuperKwP(alHead(body)), func() any { return pairp(alTail(body)) })
				},
			)
			supEs := func() any { if alTruthy(hasSup) { return xaeSuperSpecEntries(alHead(alTail(body))) }; return nil }()
			items := func() any { if alTruthy(hasSup) { return alTail(alTail(body)) }; return body }()
			amap := xaeT15ScanTraitAssocs(items, map[any]any{})
			ms := xaeT15ScanTraitMs(items, tnm, tps, amap, nil)
			dflts := xaeT15ScanTraitDflts(items, nil)
			mm2 := xaeT15RegMethodSigs(ms, tnm, methods)
			return xaeT15CollectLoop(
				alTail(forms),
				smap,
				alPut(traits, tnm, []any{tnm, tps, ms, supEs, dflts}),
				impls,
				mm2,
				fsigs,
			)
		} else if (alEqual(h, "impl") && pairp(alTail(f))) {
			ni := xaeT15ScanImplRec(xaeT15rChkRecTargets(alTail(f), smap), smap, impls)
			return xaeT15CollectLoop(alTail(forms), smap, traits, ni, methods, fsigs)
		} else if ((alEqual(h, "struct") || alEqual(h, "defstruct")) && pairp(alTail(f))) {
			return xaeT15CollectLoop(
				alTail(forms),
				xaeT15rRegStruct(f, xaeT18bRegStructCtor(f, smap)),
				traits,
				impls,
				methods,
				fsigs,
			)
		} else if (alEqual(h, "data") && pairp(alTail(f))) {
			return xaeT15CollectLoop(alTail(forms), xaeT15RegDataForm(f, smap), traits, impls, methods, fsigs)
		} else if (alTruthy(xaeImplDefHeadP(func() any { if pairp(f) { return alHead(f) }; return nil }())) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f)))) {
			hinfo := xaeParseFnHdr(alHead(alTail(f)))
			fnm := stringDowncase(alStr(alAt(hinfo, 0)))
			ptys := xaeT15ParamTys(nth(2, f), nil)
			after := alTail(alTail(alTail(f)))
			rty := func() any { if alTruthy(xaeReturnArrowP(after)) { return alHead(alTail(after)) }; return nil }()
			return xaeT15CollectLoop(
				alTail(forms),
				smap,
				traits,
				impls,
				methods,
				alPut(fsigs, fnm, []any{fnm, alAt(hinfo, 1), ptys, rty, alVecGetOr(hinfo, 6, nil), f, alAt(hinfo, 5)}),
			)
		} else {
			return xaeT15CollectLoop(alTail(forms), smap, traits, impls, methods, fsigs)
		}
	}
}

// Collects lowercase associated-type names declared by `(:type Name ...)` in a raw trait body.
// local
func xaeT15ScanTraitAssocs(items any, acc any) any {
	if (!pairp(items)) {
		return acc
	} else {
		it := alHead(items)
		return xaeT15ScanTraitAssocs(
			alTail(items),
			func() any {
				if (alTruthy(xaeT15AssocFormP(it)) &&
					pairp(alTail(it)) &&
					symbolp(alHead(alTail(it))) &&
					(!(alHead(alTail(it)) == nil))) {
					return alPut(acc, stringDowncase(alStr(alHead(alTail(it)))), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Lowercases a list of symbols into strings.
// local
func xaeT15SymsLow(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT15SymsLow(
			alTail(xs),
			func() any { if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) { return alCons(stringDowncase(alStr(alHead(xs))), acc) }; return acc }(),
		)
	}
}

// Extracts lightweight `#(mname ptys ret)` method descriptors from raw trait body items, expanding bare assocs.
// local
func xaeT15ScanTraitMs(items any, tnm string, tps any, amap any, acc any) any {
	if (!pairp(items)) {
		return reverse(acc)
	} else {
		it := alHead(items)
		if alTruthy(xaeT15AssocFormP(it)) {
			return xaeT15ScanTraitMs(alTail(items), tnm, tps, amap, acc)
		} else if (pairp(it) &&
			alTruthy(xaeImplDefHeadP(alHead(it))) &&
			pairp(alTail(it)) &&
			pairp(alTail(alTail(it)))) {
			mlow := stringDowncase(alStr(alHead(alTail(it))))
			ptys := xaeT15ExpandBareAssocList(xaeT15ParamTys(nth(2, it), nil), amap, tps, nil)
			after := alTail(alTail(alTail(it)))
			rty := func() any { if alTruthy(xaeReturnArrowP(after)) { return xaeT15ExpandBareAssoc(alHead(alTail(after)), amap, tps) }; return nil }()
			return xaeT15ScanTraitMs(alTail(items), tnm, tps, amap, alCons([]any{mlow, ptys, rty}, acc))
		} else if (pairp(it) && symbolp(alHead(it)) && (!(alHead(it) == nil)) && pairp(alTail(it))) {
			mlow := stringDowncase(alStr(alHead(it)))
			ptys := xaeT15ExpandBareAssocList(xaeT15ParamTys(alHead(alTail(it)), nil), amap, tps, nil)
			after := alTail(alTail(it))
			rty := func() any { if alTruthy(xaeReturnArrowP(after)) { return xaeT15ExpandBareAssoc(alHead(alTail(after)), amap, tps) }; return nil }()
			return xaeT15ScanTraitMs(alTail(items), tnm, tps, amap, alCons([]any{mlow, ptys, rty}, acc))
		} else {
			return xaeT15ScanTraitMs(alTail(items), tnm, tps, amap, acc)
		}
	}
}

// Collects raw default `(def ...)` method forms from a trait's body items for impl-time stamping.
// local
func xaeT15ScanTraitDflts(items any, acc any) any {
	if (!pairp(items)) {
		return reverse(acc)
	} else {
		it := alHead(items)
		return xaeT15ScanTraitDflts(
			alTail(items),
			func() any { if (pairp(it) && alTruthy(xaeImplDefHeadP(alHead(it)))) { return alCons(it, acc) }; return acc }(),
		)
	}
}

// Registers each method descriptor under its lowercase method name in `methods`.
// local
func xaeT15RegMethodSigs(ms any, tnm string, methods any) any {
	if (!pairp(ms)) {
		return methods
	} else {
		m := alHead(ms)
		return xaeT15RegMethodSigs(
			alTail(ms),
			tnm,
			alPut(methods, alAt(m, 0), []any{tnm, alAt(m, 0), alAt(m, 1), alAt(m, 2)}),
		)
	}
}

// Indexes one raw `(impl ...)` form into `impls` under its lowercase trait name, recording its exact impl tyvar set.
// local
func xaeT15ScanImplRec(args any, smap any, impls any) any {
	isp := xaeT15ImplParFormP(args)
	hdr := func() any { if alTruthy(isp) { return alHead(alTail(args)) }; return alHead(args) }()
	items := func() any { if alTruthy(isp) { return alTail(alTail(args)) }; return alTail(args) }()
	itpset := func() any { if alTruthy(isp) { return xaeModCsTpSet(alHead(args), map[any]any{}) }; return map[any]any{} }()
	if (!(pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil)))) {
		return impls
	} else {
		tnm := stringDowncase(alStr(alHead(hdr)))
		targs := xaeT18bStripEffArgs(alTail(hdr))
		abinds := xaeT15ScanAssocBinds(items, map[any]any{})
		key := xaeT15RawImplKey(targs, itpset, nil)
		old := alMapGetOr(impls, tnm, nil)
		return alPut(impls, tnm, alCons([]any{key, targs, isp, abinds, itpset}, old))
	}
}

// Computes the canonical key string for a scanned impl target tuple (matching `xae-t15-eval-impl` exactly).
// local
func xaeT15RawImplKey(targs any, itpset any, acc any) string {
	if ((acc == nil) &&
		pairp(targs) &&
		(alTail(targs) == nil) &&
		pairp(alHead(targs)) &&
		symbolp(alHead(alHead(targs)))) {
		return stringDowncase(alStr(alHead(alHead(targs))))
	} else if (!pairp(targs)) {
		return xaeT15TupleKey(reverse(acc))
	} else {
		a := alHead(targs)
		return xaeT15RawImplKey(
			alTail(targs),
			itpset,
			alCons(func() any {
				if (pairp(a) && symbolp(alHead(a))) {
					return alCat("(", stringDowncase(alStr(alHead(a))), ")")
				} else if (symbolp(a) && (!(a == nil))) {
					low := stringDowncase(alStr(a))
					if alHas(itpset, low) {
						return "_"
					} else {
						return low
					}
				} else {
					return "_"
				}
			}(), acc),
		)
	}
}

// Extracts `(:type Name T)` bindings from raw impl items into a lowercase map.
// local
func xaeT15ScanAssocBinds(items any, acc any) any {
	if (!pairp(items)) {
		return acc
	} else {
		it := alHead(items)
		if (alTruthy(xaeT15AssocFormP(it)) &&
			(xaeProperListLenLoop(it, 0) == 3) &&
			symbolp(alHead(alTail(it)))) {
			return xaeT15ScanAssocBinds(
				alTail(items),
				alPut(acc, stringDowncase(alStr(alHead(alTail(it)))), nth(2, it)),
			)
		} else {
			return xaeT15ScanAssocBinds(alTail(items), acc)
		}
	}
}

// Audits top-level forms for Feature B structural record typing rules (R-list and Section 4.8 diagnostics).
// local
func xaeT15RecAuditForms(forms any, ctx any) bool {
	if (!pairp(forms)) {
		return true
	} else {
		xaeT15RecAuditTop(alHead(forms), ctx)
		return xaeT15RecAuditForms(alTail(forms), ctx)
	}
}

// Audits one top-level form under an empty local type environment.
// local
func xaeT15RecAuditTop(f any, ctx any) bool {
	if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
		xaeT15RecExprTy(f, map[any]any{}, nil, ctx)
		return true
	} else {
		h := stringDowncase(alStr(alHead(f)))
		if (alEqual(h, "type") ||
			alEqual(h, "struct") ||
			alEqual(h, "defstruct") ||
			alEqual(h, "data") ||
			alEqual(h, "trait")) {
			return true
		} else if alEqual(h, "impl") {
			isp := xaeT15ImplParFormP(alTail(f))
			items := func() any { if alTruthy(isp) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }()
			return xaeT15RecAuditImplItems(
				items,
				xaeT15rCtxIvs(ctx, func() any { if alTruthy(isp) { return alHead(alTail(f)) }; return nil }()),
			)
		} else if alTruthy(xaeImplDefHeadP(alHead(f))) {
			return xaeT15RecAuditDef(f, ctx)
		} else {
			xaeT15RecExprTy(f, map[any]any{}, nil, ctx)
			return true
		}
	}
}

// Audits method bodies inside an `impl` form.
// local
func xaeT15RecAuditImplItems(items any, ctx any) bool {
	if (!pairp(items)) {
		return true
	} else {
		if (pairp(alHead(items)) && alTruthy(xaeImplDefHeadP(alHead(alHead(items))))) {
			xaeT15RecAuditDef(alHead(items), ctx)
		} else {
			_ = true
		}
		return xaeT15RecAuditImplItems(alTail(items), ctx)
	}
}

// Converts a surface type expression into a lightweight static record/map/scalar descriptor.
// Records become `#(rec closed fields-map rowvar rigidp)`; maps become `#(map k v)`; unknown/any is `'any`.
// local
func xaeT15StaticTy(texpr any, smap any, tpset any) any {
	if (texpr == nil) {
		return alSym("any")
	} else {
		et := xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{})
		if alTruthy(xaeT15RecordFormP(et)) {
			r := xaeT15ParseRecord(et)
			fmap := xaeT15FieldsToMap(alAt(r, 1), smap, tpset, map[any]any{})
			return []any{alSym("rec"), alAt(r, 0), fmap, alAt(r, 2), true}
		} else if (pairp(et) && symbolp(alHead(et)) && (!(alHead(et) == nil))) {
			hs := xaeUnbangTypeStr(alHead(et))
			if alTruthy(xaeT12RefineP(et, smap, tpset)) {
				return xaeT15StaticTy(alHead(et), smap, tpset)
			} else if (alEqual(hs, "map") && (xaeProperListLenLoop(alTail(et), 0) == 2)) {
				return []any{
					alSym("map"),
					xaeT15StaticTy(alHead(alTail(et)), smap, tpset),
					xaeT15StaticTy(nth(2, et), smap, tpset),
				}
			} else if (alEqual(hs, "list") || alEqual(hs, "vec") || alEqual(hs, "pvec")) {
				return []any{
					alSym("cont"),
					hs,
					func() any { if pairp(alTail(et)) { return xaeT15StaticTy(alHead(alTail(et)), smap, tpset) }; return alSym("any") }(),
				}
			} else if alEqual(hs, "?") {
				return []any{
					alSym("opt"),
					func() any { if pairp(alTail(et)) { return xaeT15StaticTy(alHead(alTail(et)), smap, tpset) }; return alSym("any") }(),
				}
			} else if (alEqual(hs, "fn") || alEqual(hs, "function")) {
				return []any{alSym("fn"), ((xaeProperListLenLoop(alTail(et), 0) == 3) && (!(nth(3, et) == nil)))}
			} else {
				return alSym("any")
			}
		} else if symbolp(et) {
			s := stringDowncase(alStr(et))
			if alEqual(s, "map") {
				return alSym("bare-map")
			} else if alEqual(s, "any") {
				return alSym("any")
			} else if (alEqual(s, "i64") ||
				alEqual(s, "int") ||
				alEqual(s, "f64") ||
				alEqual(s, "num") ||
				alEqual(s, "str") ||
				alEqual(s, "bool") ||
				alEqual(s, "sym")) {
				return s
			} else {
				return alSym("any")
			}
		} else {
			return alSym("any")
		}
	}
}

// Builds a key -> `#(optp fty)` map from parsed record field records.
// local
func xaeT15FieldsToMap(fields any, smap any, tpset any, acc any) any {
	if (fields == nil) {
		return acc
	} else {
		f := alHead(fields)
		return xaeT15FieldsToMap(
			alTail(fields),
			smap,
			tpset,
			alPut(acc, alAt(f, 0), []any{alAt(f, 1), xaeT15StaticTy(alAt(f, 2), smap, tpset)}),
		)
	}
}

// True when `st` is a static record type `#(rec ...)`.
// local
func xaeT15RecTyP(st any) bool {
	return (vecp(st) && (alLen(st) >= 5) && alEq(alAt(st, 0), alSym("rec")))
}

// True when `st` (or any field of `st`) carries a definite function effect claim (`!pure`, `!io`, ...).
// local
func xaeT15TyHasEffClaimP(st any) bool {
	if (vecp(st) && alEq(alAt(st, 0), alSym("fn"))) {
		return alAt(st, 1)
	} else if alTruthy(xaeT15RecTyP(st)) {
		return xaeT15RecFieldsHaveEffP(mapKeys(alAt(st, 2)), alAt(st, 2))
	} else {
		return nil
	}
}

// Checks whether any field in a record's field map has an effect claim.
// local
func xaeT15RecFieldsHaveEffP(ks any, fmap any) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaeT15TyHasEffClaimP(alAt(alGet(fmap, alHead(ks)), 1))) {
		return true
	} else {
		return xaeT15RecFieldsHaveEffP(alTail(ks), fmap)
	}
}

// True when `st` is a container `(list ...)` / `(vec ...)` / `(pvec ...)` / `(map K V)` containing a record type.
// local
func xaeT15NestedRecContP(st any) bool {
	if (vecp(st) && alEq(alAt(st, 0), alSym("cont"))) {
		return (alTruthy(xaeT15RecTyP(alAt(st, 2))) || alTruthy(xaeT15NestedRecContP(alAt(st, 2))))
	} else if (vecp(st) && alEq(alAt(st, 0), alSym("map"))) {
		return (alTruthy(xaeT15RecTyP(alAt(st, 2))) || alTruthy(xaeT15NestedRecContP(alAt(st, 2))))
	} else {
		return nil
	}
}

// Formats declared keys of a record field map as `:a, :b, :c`.
// local
func xaeT15DeclaredKeysStr(fmap any) string {
	return stringJoin(mapKeys(fmap), ", ")
}

// Checks whether static type `act` flows into expected type `exp` (`ctx-kind` is `'let`, `'setq`, or `'boundary`).
// local
func xaeT15ChkFlow(act any, exp any, ctxKind AlSym) bool {
	if ((exp == nil) || alEq(exp, alSym("any"))) {
		return true
	} else if alTruthy(xaeT15NestedRecContP(exp)) {
		if (alEq(act, alSym("any")) || alEq(act, alSym("bare-map"))) {
			return xaeRaise("Type error: cannot cast an untyped value into a container holding a record")
		} else {
			return true
		}
	} else if alTruthy(xaeT15RecTyP(exp)) {
		if alTruthy(xaeT15RecTyP(act)) {
			return xaeT15ChkRecSub(act, exp)
		} else if (vecp(act) && alEq(alAt(act, 0), alSym("map"))) {
			return xaeRaise("Type error: (map ...) does not prove the keys of (record ...)")
		} else if (alEq(act, alSym("any")) || alEq(act, alSym("bare-map"))) {
			if (alEq(ctxKind, alSym("let")) || alEq(ctxKind, alSym("setq")) || alEq(ctxKind, alSym("bind"))) {
				return xaeRaise(alCat("Type error: cannot cast an untyped value into (record ...) at a ", xaeT15rBinderWord(ctxKind), "; pass it through a typed function parameter"))
			} else if (!(alAt(exp, 3) == nil)) {
				return xaeRaise("Type error: cannot cast an untyped value into a record with a named row variable")
			} else if alTruthy(xaeT15TyHasEffClaimP(exp)) {
				return xaeRaise("Type error: cannot cast an untyped value into (record ...), whose fields make an effect claim")
			} else {
				return true
			}
		} else {
			return xaeRaise("Type error: expected (record ...)")
		}
	} else if (stringp(act) && stringp(exp)) {
		if (alEqual(act, exp) ||
			(alEqual(act, "i64") && (alEqual(exp, "int") || alEqual(exp, "num"))) ||
			(alEqual(act, "int") && alEqual(exp, "num")) ||
			(alEqual(act, "f64") && alEqual(exp, "num"))) {
			return true
		} else {
			return xaeRaise(alCat("Type error: expected ", exp, ", got ", act))
		}
	} else {
		return true
	}
}

// Checks record subtyping `act <: exp` per Section 4.3 (closed/open, required/optional, field covariance), raising
// the first failure in the compiler's order (`xa-gtrec-why-rr`): optional-for-required, missing or open-ambiguous keys,
// extra keys of a closed expectation, an open actual into a closed expectation, then field types.
// local
func xaeT15ChkRecSub(act any, exp any) bool {
	aCl := alAt(act, 1)
	aFm := alAt(act, 2)
	eCl := alAt(exp, 1)
	eFm := alAt(exp, 2)
	xaeT15rChkOptreq(mapKeys(eFm), aFm, eFm)
	xaeT15rChkMissing(mapKeys(eFm), aCl, aFm, eFm)
	if alTruthy(eCl) {
		xaeT15ChkRecNoExtra(mapKeys(aFm), eFm)
	} else {
		_ = true
	}
	if (alTruthy(eCl) && (!alTruthy(aCl))) {
		xaeRaise("Type error: open record does not fit a closed record")
	} else {
		_ = true
	}
	return xaeT15ChkRecExpKeys(mapKeys(eFm), aCl, aFm, eFm)
}

// Checks every expected key against actual record `a-fm` (requiredness, optional absent-on-open, field types).
// local
func xaeT15ChkRecExpKeys(ks any, aCl any, aFm any, eFm any) bool {
	if (ks == nil) {
		return true
	} else {
		k := alHead(ks)
		ef := alGet(eFm, k)
		eOpt := alAt(ef, 0)
		eTy := alAt(ef, 1)
		af := alGet(aFm, k)
		if (af == nil) {
			if (!alTruthy(eOpt)) {
				return xaeRaise(alCat("Type error: record is missing required key ", k))
			} else if (!alTruthy(aCl)) {
				return xaeRaise(alCat("Type error: open record may hold key ", k, " at another type"))
			} else {
				return xaeT15ChkRecExpKeys(alTail(ks), aCl, aFm, eFm)
			}
		} else if (alTruthy(alAt(af, 0)) && (!alTruthy(eOpt))) {
			return xaeRaise(alCat("Type error: optional record key ", k, " cannot satisfy required key ", k))
		} else {
			{
				aty := alAt(af, 1)
				if (stringp(aty) &&
					stringp(eTy) &&
					(!(alEqual(aty, eTy) ||
						(alEqual(aty, "i64") && (alEqual(eTy, "int") || alEqual(eTy, "num"))) ||
						(alEqual(aty, "int") && alEqual(eTy, "num")) ||
						(alEqual(aty, "f64") && alEqual(eTy, "num"))))) {
					xaeRaise(alCat("Type error: record key ", k, " expects ", eTy, ", got ", aty))
				} else {
					xaeT15ChkFlow(aty, eTy, alSym("boundary"))
				}
			}
			return xaeT15ChkRecExpKeys(alTail(ks), aCl, aFm, eFm)
		}
	}
}

// Rejects any extra key present in `a-fm` that is not declared in closed expected record `e-fm`.
// local
func xaeT15ChkRecNoExtra(ks any, eFm any) bool {
	if (ks == nil) {
		return true
	} else if (!(alHas(eFm, alHead(ks)))) {
		return xaeRaise(alCat("Type error: closed record does not accept key ", alHead(ks)))
	} else {
		return xaeT15ChkRecNoExtra(alTail(ks), eFm)
	}
}

// Extracts a lowercase keyword string from a quoted literal key `':kw`, or nil if not a literal keyword.
// local
func xaeT15LitKw(e any) any {
	if (pairp(e) &&
		symbolp(alHead(e)) &&
		alEqual(stringDowncase(alStr(alHead(e))), "quote") &&
		pairp(alTail(e)) &&
		(alTail(alTail(e)) == nil) &&
		symbolp(alHead(alTail(e))) &&
		(!(alHead(alTail(e)) == nil))) {
		ks := stringDowncase(alStr(alHead(alTail(e))))
		if alTruthy(xaeT15KwSymP(ks)) {
			return ks
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Infers a closed literal-mode record type for `(map ':k1 v1 ... ':kn vn)` when all keys are distinct quoted keywords.
// local
func xaeT15InferMapLit(args any, env any, want any, ctx any) any {
	if (!pairp(args)) {
		return alSym("bare-map")
	} else {
		return xaeT15InferMapLitLoop(
			args,
			env,
			func() any { if alTruthy(xaeT15RecTyP(want)) { return alAt(want, 2) }; return nil }(),
			ctx,
			map[any]any{},
		)
	}
}

// Walks key/value pairs of a `map` literal, building a literal-mode record field map or falling back to `'bare-map`.
// local
func xaeT15InferMapLitLoop(args any, env any, wfmap any, ctx any, acc any) any {
	if (args == nil) {
		return []any{alSym("rec"), true, acc, nil, nil}
	} else if (!pairp(alTail(args))) {
		return alSym("bare-map")
	} else {
		k := xaeT15LitKw(alHead(args))
		if ((k == nil) || alHas(acc, k)) {
			return alSym("bare-map")
		} else {
			fwant := func() any { if ((!(wfmap == nil)) && alHas(wfmap, k)) { return alAt(alGet(wfmap, k), 1) }; return nil }()
			vty := xaeT15RecExprTy(alHead(alTail(args)), env, fwant, ctx)
			return xaeT15InferMapLitLoop(alTail(alTail(args)), env, wfmap, ctx, alPut(acc, k, []any{nil, vty}))
		}
	}
}

// Audits one `def` form's body with its declared parameter types and expected return type.
// local
func xaeT15RecAuditDef(f any, ctx any) bool {
	smap := alAt(ctx, 0)
	hinfo := xaeParseFnHdr(alHead(alTail(f)))
	tpset := xaeT15rDefTpset(alAt(hinfo, 2), ctx)
	ps := nth(2, f)
	env0 := xaeT15BindRecParams(ps, smap, tpset, map[any]any{})
	after := alTail(alTail(alTail(f)))
	hasRet := xaeReturnArrowP(after)
	want := func() any { if alTruthy(hasRet) { return xaeT15StaticTy(alHead(alTail(after)), smap, tpset) }; return nil }()
	after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
	rem := func() any { if (pairp(after1) && pairp(alTail(after1)) && alTruthy(xaeTraitCapFormP(alHead(after1)))) { return alTail(after1) }; return after1 }()
	cinfo := xaeSplitContractsLoop(rem, nil, nil, nil)
	body := alAt(cinfo, 3)
	{
		bty := xaeT15RecSeqTy(body, env0, want, ctx)
		if (alTruthy(xaeT15RecTyP(want)) && alTruthy(xaeT15RecTyP(bty))) {
			xaeT15ChkFlow(bty, want, alSym("boundary"))
		} else {
			xaeT15rChkRigidRet(want, body, env0, tpset, ctx)
		}
	}
	return true
}

// Records `vn -> rty` (or deletes `vn` when `rty` is nil) in the shadow-safe raw-type map stored inside `env`.
// local
func xaeT15EnvPutRaw(env any, vn string, rty any) any {
	re := alMapGetOr(env, alSym("__raw_env"), map[any]any{})
	return alPut(env, alSym("__raw_env"), func() any { if (rty == nil) { return alDel(re, vn) }; return alPut(re, vn, rty) }())
}

// Binds parameter static types and declared raw surface types from `((x T) ...)` into `env`.
// local
func xaeT15BindRecParams(ps any, smap any, tpset any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && pairp(alTail(p))) {
			vn := stringDowncase(alStr(alHead(p)))
			return xaeT15BindRecParams(
				alTail(ps),
				smap,
				tpset,
				xaeT15EnvPutRaw(
					alPut(env, vn, xaeT15StaticTy(alHead(alTail(p)), smap, tpset)),
					vn,
					alHead(alTail(p)),
				),
			)
		} else {
			return xaeT15BindRecParams(
				alTail(ps),
				smap,
				tpset,
				func() any {
					if (symbolp(p) && (!(p == nil))) {
						vn := stringDowncase(alStr(p))
						return xaeT15EnvPutRaw(alPut(env, vn, alSym("any")), vn, nil)
					} else {
						return env
					}
				}(),
			)
		}
	}
}

// Audits a sequence of expressions, threading expected type `want` only to the final expression.
// local
func xaeT15RecSeqTy(es any, env any, want any, ctx any) any {
	if (!pairp(es)) {
		return alSym("any")
	} else if (alTail(es) == nil) {
		return xaeT15RecExprTy(alHead(es), env, want, ctx)
	} else {
		xaeT15RecExprTy(alHead(es), env, nil, ctx)
		return xaeT15RecSeqTy(alTail(es), env, want, ctx)
	}
}

// Detects `(has r ':k)` / `(map-has r ':k)` on a local record binder `r`, returning `(r-name . key-str)` or nil.
// local
func xaeT15HasCondPair(c any, env any) any {
	if (pairp(c) &&
		(xaeProperListLenLoop(c, 0) == 3) &&
		symbolp(alHead(c)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(c)))
			return (alEqual(h, "has") || alEqual(h, "map-has"))
		}()) &&
		symbolp(alHead(alTail(c))) &&
		(!(alHead(alTail(c)) == nil))) {
		rn := stringDowncase(alStr(alHead(alTail(c))))
		rt := alMapGetOr(env, rn, alSym("any"))
		ks := xaeT15LitKw(nth(2, c))
		if (alTruthy(xaeT15RecTyP(rt)) && (!(ks == nil)) && alHas(alAt(rt, 2), ks)) {
			return alCons(rn, ks)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Narrows optional key `ks` on local record binder `rn` to required inside the true branch of `(if (has r ':k) ...)`.
// local
func xaeT15NarrowHasEnv(pair any, env any) any {
	if (pair == nil) {
		return env
	} else {
		rn := alHead(pair)
		ks := alTail(pair)
		rt := alGet(env, rn)
		fmap := alAt(rt, 2)
		fld := alGet(fmap, ks)
		return alPut(env, rn, []any{
			alSym("rec"),
			alAt(rt, 1),
			alPut(fmap, ks, []any{nil, alAt(fld, 1)}),
			alAt(rt, 3),
			alAt(rt, 4),
		})
	}
}

// Audits one expression for structural record rules, returning its lightweight static type.
// local
func xaeT15RecExprTy(e any, env any, want any, ctx any) any {
	if (e == nil) {
		return "bool"
	} else if alEq(e, true) {
		return "bool"
	} else if stringp(e) {
		return "str"
	} else if f64p(e) {
		return "f64"
	} else if numberp(e) {
		if alTruthy(xaeFix61p(e)) {
			return "i64"
		} else {
			return "int"
		}
	} else if symbolp(e) {
		return alMapGetOr(env, stringDowncase(alStr(e)), alSym("any"))
	} else if (!(pairp(e) && alTruthy(xaeProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		return alSym("any")
	} else {
		h := stringDowncase(alStr(alHead(e)))
		args := alTail(e)
		if alEqual(h, "quote") {
			return "sym"
		} else if alEqual(h, "pack-dyn") {
			if (pairp(args) && pairp(alTail(args))) {
				xaeT15RecExprTy(alHead(alTail(args)), env, nil, ctx)
			} else {
				alSym("any")
			}
			return alSym("any")
		} else if (alEqual(h, "quasiquote") || alEqual(h, "__xa_vec_lit")) {
			return alSym("any")
		} else if alEqual(h, "map") {
			lt := xaeT15InferMapLit(args, env, want, ctx)
			if (alTruthy(xaeT15RecTyP(want)) && alTruthy(xaeT15RecTyP(lt))) {
				xaeT15ChkFlow(lt, want, alSym("boundary"))
				return lt
			} else {
				return lt
			}
		} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
			if pairp(args) {
				env2 := xaeT15RecLetBnds(alHead(args), env, env, alEqual(h, "let*"), ctx)
				return xaeT15RecSeqTy(alTail(args), env2, want, ctx)
			} else {
				return alSym("any")
			}
		} else if (alEqual(h, "bind") || alEqual(h, "mv-let")) {
			if (pairp(args) && pairp(alTail(args))) {
				vs := alHead(args)
				prod := alHead(alTail(args))
				ptys := xaeT15RecMvProdTys(prod, env, ctx)
				env2 := xaeT15RecBindVars(vs, ptys, env, ctx)
				return xaeT15RecSeqTy(alTail(alTail(args)), env2, want, ctx)
			} else {
				return alSym("any")
			}
		} else if alEqual(h, "setq") {
			if (xaeProperListLenLoop(args, 0) == 2) {
				vn := func() any { if symbolp(alHead(args)) { return stringDowncase(alStr(alHead(args))) }; return "" }()
				vt := alMapGetOr(env, vn, alSym("any"))
				rt := xaeT15RecExprTy(alHead(alTail(args)), env, vt, ctx)
				if alTruthy(xaeT15RecTyP(vt)) {
					xaeT15ChkFlow(rt, vt, alSym("setq"))
				} else {
					_ = true
				}
				return rt
			} else {
				return alSym("any")
			}
		} else if alEqual(h, "if") {
			if (xaeProperListLenLoop(args, 0) >= 2) {
				_c := xaeT15RecExprTy(alHead(args), env, nil, ctx)
				hp := xaeT15HasCondPair(alHead(args), env)
				tTy := xaeT15RecExprTy(alHead(alTail(args)), xaeT15NarrowHasEnv(hp, env), want, ctx)
				eTy := func() any { if pairp(alTail(alTail(args))) { return xaeT15RecExprTy(nth(2, args), env, want, ctx) }; return "bool" }()
				if alEqual(tTy, eTy) {
					return tTy
				} else {
					return alSym("any")
				}
			} else {
				return alSym("any")
			}
		} else if alEqual(h, "progn") {
			return xaeT15RecSeqTy(args, env, want, ctx)
		} else if (alEqual(h, "get") || alEqual(h, "map-get")) {
			return xaeT15RecOpGet(args, env, ctx)
		} else if (alEqual(h, "get-or") || alEqual(h, "map-get-or")) {
			return xaeT15RecOpGetOr(args, env, ctx)
		} else if (alEqual(h, "put") || alEqual(h, "map-put")) {
			return xaeT15RecOpPut(args, env, ctx)
		} else if (alEqual(h, "del") || alEqual(h, "map-del")) {
			return xaeT15RecOpDel(args, env, ctx)
		} else if alEqual(h, "map-merge") {
			return xaeT15RecOpMerge(args, env, ctx)
		} else if (alEqual(h, "has") || alEqual(h, "map-has")) {
			xaeT15RecWalkArgs(args, env, ctx)
			return "bool"
		} else if (alEqual(h, "len") || alEqual(h, "map-len")) {
			xaeT15RecWalkArgs(args, env, ctx)
			return "i64"
		} else if ((alEqual(h, "list") || alEqual(h, "vec") || alEqual(h, "pvec")) &&
			vecp(want) &&
			alEq(alAt(want, 0), alSym("cont")) &&
			alEqual(alAt(want, 1), h) &&
			alTruthy(xaeT15RecTyP(alAt(want, 2))) &&
			alTruthy(xaeT15BuiltinHeadP(h, env, ctx))) {
			return xaeT15RecContLit(args, env, want, ctx)
		} else if alTruthy(xaeT15rStaticHookP(h, env, ctx)) {
			return xaeT15rStaticHook(h, args, env, ctx)
		} else {
			return xaeT15RecAuditCall(h, args, env, ctx)
		}
	}
}

// True when a call head names the builtin itself: neither a local binding nor a user definition shadows it.
// local
func xaeT15BuiltinHeadP(h string, env any, ctx any) bool {
	return ((!(alHas(env, h))) && (!(alHas(alAt(ctx, 4), h))))
}

// A `(list e ...)` / `(vec ...)` / `(pvec ...)` literal checked against an expected container of records: every
// element must itself be a record that flows into the element type (as the compiler's bidirectional check reads
// it), giving the expected container type; any untyped element leaves the literal untyped (`'any`), which the
// caller's container flow check then rejects.
// local
func xaeT15RecContLit(args any, env any, want any, ctx any) any {
	if (!pairp(args)) {
		return want
	} else {
		aty := xaeT15RecExprTy(alHead(args), env, alAt(want, 2), ctx)
		if alTruthy(xaeT15RecTyP(aty)) {
			xaeT15ChkFlow(aty, alAt(want, 2), alSym("boundary"))
			return xaeT15RecContLit(alTail(args), env, want, ctx)
		} else {
			xaeT15RecWalkArgs(alTail(args), env, ctx)
			return alSym("any")
		}
	}
}

// Infers per-slot static types for a `bind`/`mv-let` producer (`(values e1 e2 ...)` or single expression).
// local
func xaeT15RecMvProdTys(prod any, env any, ctx any) any {
	if (pairp(prod) && symbolp(alHead(prod)) && alEqual(stringDowncase(alStr(alHead(prod))), "values")) {
		return xaeT15RecExprListTys(alTail(prod), env, ctx, nil)
	} else {
		return []any{xaeT15RecExprTy(prod, env, nil, ctx)}
	}
}

// Audits a list of expressions returning their static types in order.
// local
func xaeT15RecExprListTys(es any, env any, ctx any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else {
		return xaeT15RecExprListTys(
			alTail(es),
			env,
			ctx,
			alCons(xaeT15RecExprTy(alHead(es), env, nil, ctx), acc),
		)
	}
}

// Checks each `bind`/`mv-let` binder against its producer slot type using `'let` (no-unguarded-cast) context.
// local
func xaeT15RecBindVars(vs any, ptys any, env any, ctx any) any {
	if (!pairp(vs)) {
		return env
	} else {
		v := alHead(vs)
		pty := func() any { if pairp(ptys) { return alHead(ptys) }; return alSym("any") }()
		restPtys := func() any { if pairp(ptys) { return alTail(ptys) }; return nil }()
		if (pairp(v) && symbolp(alHead(v)) && pairp(alTail(v))) {
			vn := stringDowncase(alStr(alHead(v)))
			want := xaeT15StaticTy(alHead(alTail(v)), alAt(ctx, 0), map[any]any{})
			xaeT15ChkFlow(pty, want, alSym("bind"))
			return xaeT15RecBindVars(
				alTail(vs),
				restPtys,
				xaeT15EnvPutRaw(alPut(env, vn, want), vn, alHead(alTail(v))),
				ctx,
			)
		} else {
			vn := func() any { if (symbolp(v) && (!(v == nil))) { return stringDowncase(alStr(v)) }; return "" }()
			return xaeT15RecBindVars(
				alTail(vs),
				restPtys,
				func() any { if alEqual(vn, "") { return env }; return xaeT15EnvPutRaw(alPut(env, vn, pty), vn, nil) }(),
				ctx,
			)
		}
	}
}

// Audits `let`/`let*`/`par-let` binders, enforcing the Section 4.3 no-unguarded-cast rule on typed record binders.
// local
func xaeT15RecLetBnds(bnds any, outer any, cur any, isStar bool, ctx any) any {
	if (!pairp(bnds)) {
		return cur
	} else {
		b := alHead(bnds)
		rhsEnv := func() any { if alTruthy(isStar) { return cur }; return outer }()
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xaeT15RecLetBnds(alTail(bnds), outer, cur, isStar, ctx)
		} else {
			lhs := alHead(b)
			rhs := alHead(alTail(b))
			if (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs))) {
				vn := stringDowncase(alStr(alHead(lhs)))
				want := xaeT15StaticTy(alHead(alTail(lhs)), alAt(ctx, 0), map[any]any{})
				rty := xaeT15RecExprTy(rhs, rhsEnv, want, ctx)
				xaeT15ChkFlow(rty, want, alSym("let"))
				return xaeT15RecLetBnds(
					alTail(bnds),
					outer,
					xaeT15EnvPutRaw(alPut(cur, vn, want), vn, alHead(alTail(lhs))),
					isStar,
					ctx,
				)
			} else {
				vn := func() any { if symbolp(lhs) { return stringDowncase(alStr(lhs)) }; return "" }()
				rty := xaeT15RecExprTy(rhs, rhsEnv, nil, ctx)
				rawTy := func() any { if alEqual(vn, "") { return nil }; return xaeT15InferRawTy(rhs, alMapGetOr(rhsEnv, alSym("__raw_env"), map[any]any{}), ctx) }()
				return xaeT15RecLetBnds(
					alTail(bnds),
					outer,
					func() any { if alEqual(vn, "") { return cur }; return xaeT15EnvPutRaw(alPut(cur, vn, rty), vn, rawTy) }(),
					isStar,
					ctx,
				)
			}
		}
	}
}

// Audits `(get r k)` / `(map-get r k)` on rigid and literal record types.
// local
func xaeT15RecOpGet(args any, env any, ctx any) any {
	if (!(xaeProperListLenLoop(args, 0) == 2)) {
		return alSym("any")
	} else {
		rt := xaeT15RecExprTy(alHead(args), env, nil, ctx)
		k := xaeT15LitKw(alHead(alTail(args)))
		if (alTruthy(xaeT15RecTyP(rt)) && (!(k == nil))) {
			fmap := alAt(rt, 2)
			if alHas(fmap, k) {
				fld := alGet(fmap, k)
				if alTruthy(alAt(fld, 0)) {
					return []any{alSym("opt"), alAt(fld, 1)}
				} else {
					return alAt(fld, 1)
				}
			} else if alTruthy(alAt(rt, 4)) {
				return xaeRaise(alCat("Type error: record has no key ", k, " (declared keys: ", xaeT15DeclaredKeysStr(fmap), ")"))
			} else {
				return "bool"
			}
		} else {
			return alSym("any")
		}
	}
}

// Audits `(get-or r k d)` / `(map-get-or r k d)` on rigid and literal record types.
// local
func xaeT15RecOpGetOr(args any, env any, ctx any) any {
	if (!(xaeProperListLenLoop(args, 0) == 3)) {
		return alSym("any")
	} else {
		rt := xaeT15RecExprTy(alHead(args), env, nil, ctx)
		k := xaeT15LitKw(alHead(alTail(args)))
		dty := xaeT15RecExprTy(nth(2, args), env, nil, ctx)
		if (alTruthy(xaeT15RecTyP(rt)) && (!(k == nil))) {
			fmap := alAt(rt, 2)
			if alHas(fmap, k) {
				fty := alAt(alGet(fmap, k), 1)
				if ((!(nth(2, args) == nil)) && stringp(fty) && stringp(dty) && (!(alEqual(fty, dty)))) {
					return xaeRaise(alCat("Type error: default for record key ", k, " expects ", fty, ", got ", dty))
				} else {
					return fty
				}
			} else if alTruthy(alAt(rt, 4)) {
				return xaeRaise(alCat("Type error: record has no key ", k, " (declared keys: ", xaeT15DeclaredKeysStr(fmap), ")"))
			} else {
				return dty
			}
		} else {
			return alSym("any")
		}
	}
}

// Audits `(put r k v)` / `(map-put r k v)` on rigid and literal record types.
// local
func xaeT15RecOpPut(args any, env any, ctx any) any {
	if (!(xaeProperListLenLoop(args, 0) == 3)) {
		return alSym("any")
	} else {
		rt := xaeT15RecExprTy(alHead(args), env, nil, ctx)
		k := xaeT15LitKw(alHead(alTail(args)))
		vty := xaeT15RecExprTy(nth(2, args), env, nil, ctx)
		if (alTruthy(xaeT15RecTyP(rt)) && (!(k == nil))) {
			fmap := alAt(rt, 2)
			if alHas(fmap, k) {
				fty := alAt(alGet(fmap, k), 1)
				if alTruthy(alAt(rt, 4)) {
					if (stringp(fty) && stringp(vty) && (!(alEqual(fty, vty)))) {
						xaeRaise(alCat("Type error: record key ", k, " expects ", fty, ", got ", vty))
					} else {
						xaeT15ChkFlow(vty, fty, alSym("boundary"))
					}
					return rt
				} else {
					return []any{alSym("rec"), alAt(rt, 1), alPut(fmap, k, []any{nil, vty}), alAt(rt, 3), nil}
				}
			} else if alTruthy(alAt(rt, 4)) {
				return xaeRaise(alCat("Type error: record has no key ", k, " (declared keys: ", xaeT15DeclaredKeysStr(fmap), ")"))
			} else {
				return []any{alSym("rec"), alAt(rt, 1), alPut(fmap, k, []any{nil, vty}), alAt(rt, 3), nil}
			}
		} else {
			return alSym("any")
		}
	}
}

// Audits `(del r k)` / `(map-del r k)` on rigid and literal record types, rejecting deletion of required rigid keys.
// local
func xaeT15RecOpDel(args any, env any, ctx any) any {
	if (!(xaeProperListLenLoop(args, 0) == 2)) {
		return alSym("any")
	} else {
		rt := xaeT15RecExprTy(alHead(args), env, nil, ctx)
		k := xaeT15LitKw(alHead(alTail(args)))
		if (alTruthy(xaeT15RecTyP(rt)) && (!(k == nil))) {
			fmap := alAt(rt, 2)
			if (!(alHas(fmap, k))) {
				if alTruthy(alAt(rt, 4)) {
					return xaeRaise(alCat("Type error: record has no key ", k, " (declared keys: ", xaeT15DeclaredKeysStr(fmap), ")"))
				} else {
					return rt
				}
			} else if (alTruthy(alAt(rt, 4)) && (!(alTruthy(alAt(alGet(fmap, k), 0))))) {
				return xaeRaise(alCat("Type error: cannot delete required record key ", k))
			} else if alTruthy(alAt(rt, 4)) {
				return rt
			} else {
				return []any{alSym("rec"), alAt(rt, 1), alDel(fmap, k), alAt(rt, 3), nil}
			}
		} else {
			return alSym("any")
		}
	}
}

// Audits `(map-merge r1 r2)` on two closed records per Section 4.4.
// local
func xaeT15RecOpMerge(args any, env any, ctx any) any {
	if (!(xaeProperListLenLoop(args, 0) == 2)) {
		return alSym("any")
	} else {
		r1 := xaeT15RecExprTy(alHead(args), env, nil, ctx)
		r2 := xaeT15RecExprTy(alHead(alTail(args)), env, nil, ctx)
		if (alTruthy(xaeT15RecTyP(r1)) &&
			alTruthy(xaeT15RecTyP(r2)) &&
			alTruthy(alAt(r1, 1)) &&
			alTruthy(alAt(r2, 1))) {
			return []any{
				alSym("rec"),
				true,
				xaeT15MergeFmaps(mapKeys(alAt(r2, 2)), alAt(r1, 2), alAt(r2, 2)),
				nil,
				alAnd(alAt(r1, 4), func() any { return alAt(r2, 4) }),
			}
		} else {
			return alSym("bare-map")
		}
	}
}

// Merges two closed record field maps with right-hand precedence for required keys and join for optional right keys.
// local
func xaeT15MergeFmaps(ks any, f1 any, f2 any) any {
	if (ks == nil) {
		return f1
	} else {
		k := alHead(ks)
		fld2 := alGet(f2, k)
		if ((!(alHas(f1, k))) || (!(alTruthy(alAt(fld2, 0))))) {
			return xaeT15MergeFmaps(alTail(ks), alPut(f1, k, fld2), f2)
		} else {
			fld1 := alGet(f1, k)
			opt := alAnd(alAt(fld1, 0), func() any { return alAt(fld2, 0) })
			ty := func() any { if alEqual(alAt(fld1, 1), alAt(fld2, 1)) { return alAt(fld1, 1) }; return alSym("any") }()
			return xaeT15MergeFmaps(alTail(ks), alPut(f1, k, []any{opt, ty}), f2)
		}
	}
}

// Walks argument expressions without expecting a specific record type.
// local
func xaeT15RecWalkArgs(args any, env any, ctx any) any {
	if (!pairp(args)) {
		return true
	} else {
		xaeT15RecExprTy(alHead(args), env, nil, ctx)
		return xaeT15RecWalkArgs(alTail(args), env, ctx)
	}
}

// Removes bound keys of `binds` from `tpset`, leaving only still-open variables (such as row variables).
// local
func xaeT15RemTpset(tpset any, binds any) any {
	return xaeT15RemKeys(mapKeys(binds), tpset)
}

// Deletes each key of `ks` from map `m`.
// local
func xaeT15RemKeys(ks any, m any) any {
	if (!pairp(ks)) {
		return m
	} else {
		return xaeT15RemKeys(alTail(ks), alDel(m, alHead(ks)))
	}
}

// Audits a call to a known top-level function or trait method, substituting type vars and associated-type
// projections in formal parameter and return types before checking record flows and instantiating row variables.
// local
func xaeT15RecAuditCall(h string, args any, env any, ctx any) any {
	if alHas(env, h) {
		xaeT15RecWalkArgs(args, env, ctx)
		return alSym("any")
	} else {
		smap := alAt(ctx, 0)
		renv := alMapGetOr(env, alSym("__raw_env"), map[any]any{})
		sig := alGet(alAt(ctx, 4), h)
		msig := func() any { if (sig == nil) { return alGet(alAt(ctx, 3), h) }; return nil }()
		if (!(sig == nil)) {
			tps := alAt(sig, 1)
			tpset := xaeTparamSet(tps, map[any]any{})
			ptys := alAt(sig, 2)
			rtyRaw := alAt(sig, 3)
			if (!pairp(tps)) {
				rmap := xaeT15RecAuditCallArgs(args, ptys, env, smap, tpset, ctx, map[any]any{})
				rty := xaeT15StaticTy(rtyRaw, smap, tpset)
				return xaeT15SubstRowRet(rty, rmap)
			} else {
				atys := xaeT15InferArgTys(args, renv, ctx, nil)
				_, b1 := xaeT15MatchTyList(ptys, atys, tpset, smap, map[any]any{})
				ptys2 := func() any { if (alLen(b1) > 0) { return xaeT15SubstProjList(ptys, b1, ctx, 0, nil) }; return ptys }()
				rty2 := func() any { if ((!(rtyRaw == nil)) && (alLen(b1) > 0)) { return xaeT15SubstAndProj(rtyRaw, b1, ctx, 0) }; return rtyRaw }()
				tpset2 := xaeT15RemTpset(tpset, b1)
				rmap := xaeT15RecAuditCallArgs(args, ptys2, env, smap, tpset2, ctx, map[any]any{})
				rty := xaeT15StaticTy(rty2, smap, tpset2)
				return xaeT15SubstRowRet(rty, rmap)
			}
		} else if (!(msig == nil)) {
			trec := alGet(alAt(ctx, 1), alAt(msig, 0))
			tps := func() any { if (trec == nil) { return nil }; return alAt(trec, 1) }()
			tpset := xaeTparamSet(tps, map[any]any{})
			ptys := alAt(msig, 2)
			rtyRaw := alAt(msig, 3)
			atys := xaeT15InferArgTys(args, renv, ctx, nil)
			_, b1 := xaeT15MatchTyList(ptys, atys, tpset, smap, map[any]any{})
			ptys2 := func() any { if (alLen(b1) > 0) { return xaeT15SubstProjList(ptys, b1, ctx, 0, nil) }; return ptys }()
			rty2 := func() any { if ((!(rtyRaw == nil)) && (alLen(b1) > 0)) { return xaeT15SubstAndProj(rtyRaw, b1, ctx, 0) }; return rtyRaw }()
			tpset2 := xaeT15RemTpset(tpset, b1)
			xaeT15RecAuditCallArgs(args, ptys2, env, smap, tpset2, ctx, map[any]any{})
			return xaeT15StaticTy(rty2, smap, tpset2)
		} else {
			xaeT15RecWalkArgs(args, env, ctx)
			return alSym("any")
		}
	}
}

// Collects fields of `a-fm` not declared in `e-fm` into a row binding `#(closed rem-fmap)` for row variable `rvar`.
// local
func xaeT15RowRemFields(ks any, aFm any, eFm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaeT15RowRemFields(
			alTail(ks),
			aFm,
			eFm,
			func() any { if alHas(eFm, k) { return acc }; return alPut(acc, k, alGet(aFm, k)) }(),
		)
	}
}

// Instantiates a row variable on a record return type from `rmap`, reconstructing the caller's exact record shape.
// local
func xaeT15SubstRowRet(rty any, rmap any) any {
	if (alTruthy(xaeT15RecTyP(rty)) && (!(alAt(rty, 3) == nil)) && alHas(rmap, alAt(rty, 3))) {
		rb := alGet(rmap, alAt(rty, 3))
		rCl := alAt(rb, 0)
		rFm := alAt(rb, 1)
		merged := xaeT15AddRowFields(mapKeys(rFm), rFm, alAt(rty, 2))
		return []any{alSym("rec"), rCl, merged, nil, alAt(rty, 4)}
	} else {
		return rty
	}
}

// Copies disjoint row fields `r-fm` into declared output record field map `out-fm`.
// local
func xaeT15AddRowFields(ks any, rFm any, outFm any) any {
	if (ks == nil) {
		return outFm
	} else {
		k := alHead(ks)
		return xaeT15AddRowFields(
			alTail(ks),
			rFm,
			func() any { if alHas(outFm, k) { return outFm }; return alPut(outFm, k, alGet(rFm, k)) }(),
		)
	}
}

// Checks each actual argument against its formal parameter static type and records row variable bindings in `rmap`.
// local
func xaeT15RecAuditCallArgs(args any, ptys any, env any, smap any, tpset any, ctx any, rmap any) any {
	if (!pairp(args)) {
		return rmap
	} else {
		want := func() any { if pairp(ptys) { return xaeT15StaticTy(alHead(ptys), smap, tpset) }; return nil }()
		aty := xaeT15RecExprTy(alHead(args), env, want, ctx)
		_ok := func() any { if (!(want == nil)) { return xaeT15ChkFlow(aty, want, alSym("boundary")) }; return true }()
		rmap2 := func() any {
			if (alTruthy(xaeT15RecTyP(want)) && (!(alAt(want, 3) == nil)) && alTruthy(xaeT15RecTyP(aty))) {
				return alPut(rmap, alAt(want, 3), []any{
					alAt(aty, 1),
					xaeT15RowRemFields(mapKeys(alAt(aty, 2)), alAt(aty, 2), alAt(want, 2), map[any]any{}),
				})
			} else {
				return rmap
			}
		}()
		return xaeT15RecAuditCallArgs(
			alTail(args),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			env,
			smap,
			tpset,
			ctx,
			rmap2,
		)
	}
}

// Walks top-level forms stamping resolved multi-parameter / return-only trait calls with their `__xae_b_impl:` helper.
// local
func xaeT15StampForms(forms any, ctx any, acc any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		return xaeT15StampForms(alTail(forms), ctx, alCons(xaeT15StampTop(alHead(forms), ctx), acc))
	}
}

// Stamps calls inside one top-level form (skipping type/trait declarations and rewriting def/impl bodies).
// local
func xaeT15StampTop(f any, ctx any) any {
	if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
		return xaeT15StampExpr(f, map[any]any{}, nil, nil, ctx)
	} else {
		h := stringDowncase(alStr(alHead(f)))
		if (alEqual(h, "type") ||
			alEqual(h, "struct") ||
			alEqual(h, "defstruct") ||
			alEqual(h, "data") ||
			alEqual(h, "trait")) {
			return f
		} else if alEqual(h, "impl") {
			isp := xaeT15ImplParFormP(alTail(f))
			hdrPart := func() any { if alTruthy(isp) { return []any{alHead(f), alHead(alTail(f)), nth(2, f)} }; return []any{alHead(f), alHead(alTail(f))} }()
			ihdr := func() any { if alTruthy(isp) { return nth(2, f) }; return alHead(alTail(f)) }()
			items := func() any { if alTruthy(isp) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }()
			dflts := func() any { if (!alTruthy(isp)) { return xaeT15ImplSynthDflts(ihdr, items, ctx) }; return nil }()
			if alTruthy(isp) {
				return f
			} else {
				return append(hdrPart, xaeT15StampImplItems(append(items, dflts), ctx, nil))
			}
		} else if alTruthy(xaeImplDefHeadP(alHead(f))) {
			return xaeT15StampDef(f, ctx)
		} else {
			return xaeT15StampExpr(f, map[any]any{}, nil, nil, ctx)
		}
	}
}

// Synthesizes stamped concrete default methods omitted by a concrete multi-parameter impl (e.g. Bijection).
// local
func xaeT15ImplSynthDflts(ihdr any, items any, ctx any) any {
	if (!(pairp(ihdr) && symbolp(alHead(ihdr)) && (!(alHead(ihdr) == nil)))) {
		return nil
	} else {
		tnm := stringDowncase(alStr(alHead(ihdr)))
		trec := alGet(alAt(ctx, 1), tnm)
		if ((trec == nil) || (!(pairp(alTail(alAt(trec, 1))))) || (alAt(trec, 4) == nil)) {
			return nil
		} else {
			tps := alAt(trec, 1)
			submap := xaeT15BuildSubmap(tps, alTail(ihdr), xaeT15ScanAssocBinds(items, map[any]any{}), map[any]any{})
			scope := xaeT15SubstSupers(alAt(trec, 3), submap, nil)
			defined := xaeT15ImplDefNames(items, map[any]any{})
			return xaeT15SynthDfltsLoop(alAt(trec, 4), defined, submap, scope, ctx, nil)
		}
	}
}

// Collects lowercase names of `def` members already present in an impl body.
// local
func xaeT15ImplDefNames(items any, acc any) any {
	if (!pairp(items)) {
		return acc
	} else {
		it := alHead(items)
		return xaeT15ImplDefNames(
			alTail(items),
			func() any {
				if (pairp(it) &&
					alTruthy(xaeImplDefHeadP(alHead(it))) &&
					pairp(alTail(it)) &&
					symbolp(alHead(alTail(it)))) {
					return alPut(acc, stringDowncase(alStr(alHead(alTail(it)))), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Substitutes target types into a trait's `:super` specs to build concrete in-scope `(trait name args)` entries.
// local
func xaeT15SubstSupers(sups any, submap any, acc any) any {
	if (!pairp(sups)) {
		return reverse(acc)
	} else {
		s := alHead(sups)
		if (pairp(s) && symbolp(alHead(s))) {
			return xaeT15SubstSupers(
				alTail(sups),
				submap,
				alCons([]any{
					alSym("trait"),
					stringDowncase(alStr(alHead(s))),
					xaeT15SubstManyList(alTail(s), submap, nil),
				}, acc),
			)
		} else {
			return xaeT15SubstSupers(alTail(sups), submap, acc)
		}
	}
}

// Instantiates each omitted default method with concrete parameter/return types and stamped body.
// local
func xaeT15SynthDfltsLoop(dflts any, defined any, submap any, scope any, ctx any, acc any) any {
	if (!pairp(dflts)) {
		return reverse(acc)
	} else {
		d := alHead(dflts)
		mnm := stringDowncase(alStr(alHead(alTail(d))))
		if alHas(defined, mnm) {
			return xaeT15SynthDfltsLoop(alTail(dflts), defined, submap, scope, ctx, acc)
		} else {
			ps := xaeT15SubstParamSpecs(nth(2, d), submap, nil)
			after := alTail(alTail(alTail(d)))
			hasRet := xaeReturnArrowP(after)
			ret := func() any { if alTruthy(hasRet) { return xaeT15SubstMany(alHead(alTail(after)), submap) }; return nil }()
			body := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
			env0 := xaeT15StampBindParams(ps, map[any]any{})
			sbody := xaeT15StampSeq(body, env0, ret, scope, ctx, nil)
			nd := alCons(alHead(d), alCons(alHead(alTail(d)), alCons(ps, func() any { if alTruthy(hasRet) { return alCons(alSym("->"), alCons(ret, sbody)) }; return sbody }())))
			return xaeT15SynthDfltsLoop(alTail(dflts), defined, submap, scope, ctx, alCons(nd, acc))
		}
	}
}

// Substitutes type variables inside a `((x T) ...)` parameter list without renaming parameter identifiers.
// local
func xaeT15SubstParamSpecs(ps any, submap any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaeT15SubstParamSpecs(
			alTail(ps),
			submap,
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return []any{alHead(p), xaeT15SubstMany(alHead(alTail(p)), submap)} }; return p }(), acc),
		)
	}
}

// Splits raw `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract forms without stripping their heads.
// local
func xaeT15SplitRawContracts(forms any, cacc any) (any, any) {
	if (pairp(forms) &&
		pairp(alTail(forms)) &&
		pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(forms))))
			return (alEqual(h, "requires") || alEqual(h, "ensures") || alEqual(h, "decreases"))
		}())) {
		return xaeT15SplitRawContracts(alTail(forms), alCons(alHead(forms), cacc))
	} else {
		return reverse(cacc), forms
	}
}

// Stamps calls inside each `def` member of an `impl` form.
// local
func xaeT15StampImplItems(items any, ctx any, acc any) any {
	if (!pairp(items)) {
		return reverse(acc)
	} else {
		it := alHead(items)
		return xaeT15StampImplItems(
			alTail(items),
			ctx,
			alCons(func() any { if (pairp(it) && alTruthy(xaeImplDefHeadP(alHead(it)))) { return xaeT15StampDef(it, ctx) }; return it }(), acc),
		)
	}
}

// Stamps calls inside a `def` body using its parameter types and declared return type as `" ?want"`,
// preserving all `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract wrappers intact.
// local
func xaeT15StampDef(f any, ctx any) any {
	hinfo := xaeParseFnHdr(alHead(alTail(f)))
	tps := alAt(hinfo, 1)
	wcons := alVecGetOr(hinfo, 6, nil)
	ps := nth(2, f)
	env0 := xaeT15StampBindParams(ps, map[any]any{})
	after := alTail(alTail(alTail(f)))
	hasRet := xaeReturnArrowP(after)
	want := func() any { if alTruthy(hasRet) { return alHead(alTail(after)) }; return nil }()
	after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
	hasCap := alAnd(
		pairp(after1),
		func() any {
			return alAnd(pairp(alTail(after1)), func() any { return xaeTraitCapFormP(alHead(after1)) })
		},
	)
	rem := func() any { if alTruthy(hasCap) { return alTail(after1) }; return after1 }()
	if pairp(tps) {
		return f
	} else {
		rawCtrs, body := xaeT15SplitRawContracts(rem, nil)
		nbody := xaeT15StampSeq(body, env0, want, wcons, ctx, nil)
		tail := append(rawCtrs, nbody)
		tail2 := func() any { if alTruthy(hasCap) { return alCons(alHead(after1), tail) }; return tail }()
		tail3 := func() any { if alTruthy(hasRet) { return alCons(alHead(after), alCons(want, tail2)) }; return tail2 }()
		return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(ps, tail3)))
	}
}

// Binds parameter raw surface type expressions into `env` (mapping untyped params to nil so they still shadow globals).
// local
func xaeT15StampBindParams(ps any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		if alTruthy(xaeRestMarkerP(p)) {
			return xaeT15StampBindParams(alTail(ps), env)
		} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && pairp(alTail(p))) {
			return xaeT15StampBindParams(
				alTail(ps),
				alPut(env, stringDowncase(alStr(alHead(p))), alHead(alTail(p))),
			)
		} else if (symbolp(p) && (!(p == nil))) {
			return xaeT15StampBindParams(alTail(ps), alPut(env, stringDowncase(alStr(p)), nil))
		} else {
			return xaeT15StampBindParams(alTail(ps), env)
		}
	}
}

// Threads expected type `want` through a sequence of expressions.
// local
func xaeT15StampSeq(es any, env any, want any, scope any, ctx any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else if (alTail(es) == nil) {
		return reverse(alCons(xaeT15StampExpr(alHead(es), env, want, scope, ctx), acc))
	} else {
		return xaeT15StampSeq(
			alTail(es),
			env,
			want,
			scope,
			ctx,
			alCons(xaeT15StampExpr(alHead(es), env, nil, scope, ctx), acc),
		)
	}
}

// Lowercase normalized string key for comparing two surface type expressions.
func xaeT15TyNormStr(t0 any) string {
	return stringDowncase(xaeFormatSexp(xaeT15CanonTy(t0)))
}

// Canonical spelling of a type for comparison: every `(record ...)` / `(!record ...)` inside it lists its fields
// sorted by key (records are field-order insensitive, as in the compiler), keeping `&open` and its row variable last.
// local
func xaeT15CanonTy(t0 any) any {
	if alTruthy(xaeT15RecordFormP(t0)) {
		r := xaeT15ParseRecord(t0)
		return alCons(alHead(t0), append(
			xaeT15CanonFields(alAt(r, 1), nil),
			func() any {
				if alTruthy(alAt(r, 0)) {
					return nil
				} else if (alAt(r, 2) == nil) {
					return []any{alSym("&open")}
				} else {
					return []any{alSym("&open"), alSym(alAt(r, 2))}
				}
			}(),
		))
	} else if (pairp(t0) && alTruthy(xaeProperListP(t0))) {
		return xaeT15CanonList(t0, nil)
	} else {
		return t0
	}
}

// Canonicalizes each element of a proper list type form.
// local
func xaeT15CanonList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaeT15CanonList(alTail(xs), alCons(xaeT15CanonTy(alHead(xs)), acc))
	}
}

// Rebuilds sorted parsed record fields `#(key opt-p ftype)` as `(:key [:opt] T)` forms with canonical field types.
// local
func xaeT15CanonFields(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		f := alHead(fields)
		ft := xaeT15CanonTy(alAt(f, 2))
		form := func() any { if alTruthy(alAt(f, 1)) { return []any{alSym(alAt(f, 0)), alSym(":opt"), ft} }; return []any{alSym(alAt(f, 0)), ft} }()
		return xaeT15CanonFields(alTail(fields), alCons(form, acc))
	}
}

// Finds the unique registered impl matching concrete type tuple `targets` for `tnm` (with 1-arg numeric widening).
// local
func xaeT15SelectImpl(tnm any, targets any, ctx any) any {
	entries := alMapGetOr(alAt(ctx, 2), tnm, nil)
	hit := xaeT15SelectImplLoop(entries, targets)
	if ((!(hit == nil)) ||
		(!pairp(targets)) ||
		(!(alTail(targets) == nil)) ||
		(!symbolp(alHead(targets)))) {
		return hit
	} else {
		s := stringDowncase(alStr(alHead(targets)))
		if alEqual(s, "i64") {
			h1 := xaeT15SelectImplLoop(entries, []any{alSym("int")})
			if (!(h1 == nil)) {
				return h1
			} else {
				return xaeT15SelectImplLoop(entries, []any{alSym("num")})
			}
		} else if (alEqual(s, "int") || alEqual(s, "f64")) {
			return xaeT15SelectImplLoop(entries, []any{alSym("num")})
		} else {
			return nil
		}
	}
}

// Searches scanned impl entries for an exact concrete or parameterized pattern match using each impl's exact `itpset`.
// local
func xaeT15SelectImplLoop(entries any, targets any) any {
	if (!pairp(entries)) {
		return nil
	} else {
		e := alHead(entries)
		itargs := alAt(e, 1)
		itpset := alAt(e, 4)
		if alTruthy(xaeT15ImplTupleMatchP(itargs, targets, itpset)) {
			return e
		} else {
			return xaeT15SelectImplLoop(alTail(entries), targets)
		}
	}
}

// True when impl target tuple `itargs` matches concrete tuple `targets` (only declared impl tyvars act as wildcards).
// local
func xaeT15ImplTupleMatchP(itargs any, targets any, itpset any) bool {
	if ((itargs == nil) && (targets == nil)) {
		return true
	} else if ((itargs == nil) || (targets == nil)) {
		return nil
	} else {
		p := alHead(itargs)
		a := alHead(targets)
		if (pairp(p) &&
			pairp(a) &&
			symbolp(alHead(p)) &&
			symbolp(alHead(a)) &&
			alEqual(stringDowncase(alStr(alHead(p))), stringDowncase(alStr(alHead(a))))) {
			return xaeT15ImplTupleMatchP(alTail(itargs), alTail(targets), itpset)
		} else if (symbolp(p) && symbolp(a) && alEqual(stringDowncase(alStr(p)), stringDowncase(alStr(a)))) {
			return xaeT15ImplTupleMatchP(alTail(itargs), alTail(targets), itpset)
		} else if (symbolp(p) && (!(p == nil)) && alHas(itpset, stringDowncase(alStr(p)))) {
			return xaeT15ImplTupleMatchP(alTail(itargs), alTail(targets), itpset)
		} else {
			return nil
		}
	}
}

// Resolves still-unbound trait parameters from a unique matching in-scope constraint (Section 2.6 step 3).
// local
func xaeT15ScopeFillBinds(scope any, tnm string, tps any, binds any) any {
	hits := xaeT15ScopeMatches(scope, tnm, tps, binds, nil)
	if (pairp(hits) && (alTail(hits) == nil)) {
		return xaeT15BindTuple(tps, alHead(hits), binds)
	} else {
		return binds
	}
}

// Collects all in-scope constraint tuples for `tnm` whose already-bound positions agree with `binds`.
// local
func xaeT15ScopeMatches(scope any, tnm string, tps any, binds any, acc any) any {
	if (!pairp(scope)) {
		return acc
	} else {
		c := alHead(scope)
		if (alEq(alAt(c, 0), alSym("trait")) &&
			alEqual(alAt(c, 1), tnm) &&
			alTruthy(xaeT15TupleAgreesP(tps, alAt(c, 2), binds))) {
			return xaeT15ScopeMatches(alTail(scope), tnm, tps, binds, alCons(alAt(c, 2), acc))
		} else {
			return xaeT15ScopeMatches(alTail(scope), tnm, tps, binds, acc)
		}
	}
}

// True when every already-bound parameter in `tps` matches the corresponding position of `cargs`.
// local
func xaeT15TupleAgreesP(tps any, cargs any, binds any) bool {
	if ((tps == nil) && (cargs == nil)) {
		return true
	} else if ((tps == nil) || (cargs == nil)) {
		return nil
	} else if (alHas(binds, alHead(tps)) &&
		(!(alEqual(xaeT15TyNormStr(alGet(binds, alHead(tps))), xaeT15TyNormStr(alHead(cargs)))))) {
		return nil
	} else {
		return xaeT15TupleAgreesP(alTail(tps), alTail(cargs), binds)
	}
}

// Copies all positions of `cargs` into `binds` for each parameter in `tps`.
// local
func xaeT15BindTuple(tps any, cargs any, binds any) any {
	if ((!pairp(tps)) || (!pairp(cargs))) {
		return binds
	} else {
		return xaeT15BindTuple(alTail(tps), alTail(cargs), alPut(binds, alHead(tps), alHead(cargs)))
	}
}

// Collects bound types for each trait parameter in `tps`, reporting the Section 2.9 determinacy error if any is unbound.
// local
func xaeT15ExtractBoundTuple(tps any, binds any, tnm string, m string, acc any) any {
	if (!pairp(tps)) {
		return reverse(acc)
	} else {
		tp := alHead(tps)
		if (!(alHas(binds, tp))) {
			return xaeRaise(alCat("Type error: cannot determine type parameter ", tp, " of trait ", tnm, " at call to ", m, "; annotate the expected result type"))
		} else {
			return xaeT15ExtractBoundTuple(alTail(tps), binds, tnm, m, alCons(alGet(binds, tp), acc))
		}
	}
}

// Resolves a multi-parameter trait call using argument types, expected type `want`, and in-scope constraints,
// stamping the selected impl helper.
// local
func xaeT15StampTraitCall(h string, args any, env any, want any, scope any, ctx any) any {
	smap := alAt(ctx, 0)
	msig := alGet(alAt(ctx, 3), h)
	tnm := alAt(msig, 0)
	trec := alGet(alAt(ctx, 1), tnm)
	tps := alAt(trec, 1)
	tpset := xaeTparamSet(tps, map[any]any{})
	ptys := alAt(msig, 2)
	rty := alAt(msig, 3)
	sargs := xaeT15StampCallArgs(args, nil, env, scope, ctx, nil)
	atys := xaeT15InferArgTys(sargs, env, ctx, nil)
	ok1, b1 := xaeT15MatchTyList(ptys, atys, tpset, smap, map[any]any{})
	if (!alTruthy(ok1)) {
		return xaeRaise(alCat("Type error: argument mismatch in call to trait method ", h))
	} else {
		ok2, b2 := func() any { if ((!(want == nil)) && (!(rty == nil))) { return xaeT15MatchTy(rty, want, tpset, smap, b1) }; return alValues(true, b1) }()
		if (!alTruthy(ok2)) {
			return xaeRaise(alCat("Type error: expected result type ", xaeFormatSexp(want), " does not match trait method ", h))
		} else {
			b3 := xaeT15ScopeFillBinds(scope, tnm, tps, b2)
			targets := xaeT15ExtractBoundTuple(tps, b3, tnm, h, nil)
			hit := xaeT15SelectImpl(tnm, targets, ctx)
			if (hit == nil) {
				return xaeRaise(alCat("Type error: types ", xaeFormatSexp(targets), " do not implement trait ", tnm))
			} else {
				return alCons(xaeImplFnSym(tnm, alAt(hit, 0), h), sargs)
			}
		}
	}
}

// Infers surface types for a list of stamped call argument expressions.
func xaeT15InferArgTys(args any, env any, ctx any, acc any) any {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		return xaeT15InferArgTys(alTail(args), env, ctx, alCons(xaeT15InferRawTy(alHead(args), env, ctx), acc))
	}
}

// Stamps call arguments, threading declared callee parameter types as expected types.
// local
func xaeT15StampCallArgs(args any, ptys any, env any, scope any, ctx any, acc any) any {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		w := func() any { if pairp(ptys) { return alHead(ptys) }; return nil }()
		return xaeT15StampCallArgs(
			alTail(args),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			env,
			scope,
			ctx,
			alCons(xaeT15StampExpr(alHead(args), env, w, scope, ctx), acc),
		)
	}
}

// Extracts element expected type from `(? T)` or `(list T)` or `(vec T)`.
// local
func xaeT15UnwrapOptWant(want any) any {
	if (pairp(want) &&
		symbolp(alHead(want)) &&
		alEqual(stringDowncase(alStr(alHead(want))), "?") &&
		pairp(alTail(want))) {
		return alHead(alTail(want))
	} else {
		return want
	}
}

// Stamps `cond` clauses, threading expected type `want` into each clause's tail expression.
// local
func xaeT15StampCondCls(cls any, env any, want any, scope any, ctx any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		return xaeT15StampCondCls(
			alTail(cls),
			env,
			want,
			scope,
			ctx,
			alCons(func() any { if (pairp(cl) && pairp(alTail(cl))) { return alCons(xaeT15StampExpr(alHead(cl), env, nil, scope, ctx), xaeT15StampSeq(alTail(cl), env, want, scope, ctx, nil)) }; return cl }(), acc),
		)
	}
}

// Stamps `case` arms, threading expected type `want` into each arm's body while leaving key heads untouched.
// local
func xaeT15StampCaseCls(cls any, env any, want any, scope any, ctx any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		return xaeT15StampCaseCls(
			alTail(cls),
			env,
			want,
			scope,
			ctx,
			alCons(func() any { if (pairp(cl) && pairp(alTail(cl))) { return alCons(alHead(cl), xaeT15StampSeq(alTail(cl), env, want, scope, ctx, nil)) }; return cl }(), acc),
		)
	}
}

// Stamps `match`/`recv-match` arms, binding pattern variables against `scr-ty` and threading `want` into each arm body.
// local
func xaeT15StampMatchCls(scrTy any, cls any, env any, want any, scope any, ctx any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		return xaeT15StampMatchCls(
			scrTy,
			alTail(cls),
			env,
			want,
			scope,
			ctx,
			alCons(func() any {
				if (pairp(cl) && pairp(alTail(cl))) {
					env2 := xaeT15BindPatEnv(alHead(cl), scrTy, env, ctx)
					return alCons(alHead(cl), xaeT15StampSeq(alTail(cl), env2, want, scope, ctx, nil))
				} else {
					return cl
				}
			}(), acc),
		)
	}
}

// Shadows pattern-bound variable names in `env` as untyped so outer types or globals do not leak inside match arms.
// local
func xaeT15ShadowPatVars(pat any, env any) any {
	if (symbolp(pat) && (!(pat == nil))) {
		return alPut(env, stringDowncase(alStr(pat)), nil)
	} else if pairp(pat) {
		return xaeT15ShadowPatVars(alTail(pat), xaeT15ShadowPatVars(alHead(pat), env))
	} else {
		return env
	}
}

// Extracts `(values T1 ...)` expected producer type and extended `env` from `bind`/`mv-let` binders.
// local
func xaeT15StampBindVars(vs any, env any, tacc any) (any, any) {
	if (!pairp(vs)) {
		return alCons(alSym("values"), reverse(tacc)), env
	} else {
		v := alHead(vs)
		if (pairp(v) && symbolp(alHead(v)) && pairp(alTail(v))) {
			return xaeT15StampBindVars(
				alTail(vs),
				alPut(env, stringDowncase(alStr(alHead(v))), alHead(alTail(v))),
				alCons(alHead(alTail(v)), tacc),
			)
		} else {
			vn := func() any { if (symbolp(v) && (!(v == nil))) { return stringDowncase(alStr(v)) }; return "" }()
			return xaeT15StampBindVars(
				alTail(vs),
				func() any { if alEqual(vn, "") { return env }; return alPut(env, vn, nil) }(),
				alCons(alSym("any"), tacc),
			)
		}
	}
}

// Evaluates a projection `(Assoc T1 ... Tn)` at concrete argument tuple `cargs`, returning the bound type or nil.
func xaeT15EvalAssocProj(anm string, cargs any, ctx any) any {
	smap := alAt(ctx, 0)
	arec := xaeT15LookupAssoc(anm, smap)
	if (arec == nil) {
		return nil
	} else {
		tnm := alAt(arec, 0)
		hit := xaeT15SelectImpl(tnm, cargs, ctx)
		if (hit == nil) {
			return nil
		} else {
			abinds := alAt(hit, 3)
			rawB := func() any { if alHas(abinds, anm) { return alGet(abinds, anm) }; return alGet(abinds, xaeBaseName(anm)) }()
			itpset := alAt(hit, 4)
			if (rawB == nil) {
				return nil
			} else if (alLen(itpset) == 0) {
				return rawB
			} else {
				_, sub := xaeT15MatchTyList(alAt(hit, 1), cargs, itpset, smap, map[any]any{})
				return xaeT15SubstMany(rawB, sub)
			}
		}
	}
}

// Checks all `:where` equality constraints `(= (Assoc ...) T)` and trait constraints for a concrete generic call.
// local
func xaeT15ChkWhereCall(wcons any, binds any, fnm string, ctx any) bool {
	if (!pairp(wcons)) {
		return true
	} else {
		c := alHead(wcons)
		if alEq(alAt(c, 0), alSym("eq")) {
			anm := alAt(c, 1)
			cargs := xaeT15SubstProjList(alAt(c, 2), binds, ctx, 0, nil)
			wantTy := xaeT15SubstAndProj(alAt(c, 3), binds, ctx, 0)
			gotTy := xaeT15EvalAssocProj(anm, cargs, ctx)
			if ((!(gotTy == nil)) && (!(alEqual(xaeT15TyNormStr(gotTy), xaeT15TyNormStr(wantTy))))) {
				return xaeRaise(alCat("Type error: (", anm, " ", xaeFormatSexp(alHead(cargs)), ") is ", xaeFormatSexp(gotTy), ", but ", fnm, " requires ", xaeFormatSexp(wantTy)))
			} else {
				return xaeT15ChkWhereCall(alTail(wcons), binds, fnm, ctx)
			}
		} else {
			tnm := alAt(c, 1)
			cargs := xaeT15SubstProjList(xaeT18bStripEffArgs(alAt(c, 2)), binds, ctx, 0, nil)
			hit := xaeT15SelectImpl(tnm, cargs, ctx)
			if (hit == nil) {
				return xaeRaise(alCat("Type error: types ", xaeFormatSexp(cargs), " do not implement trait ", tnm))
			} else {
				return xaeT15ChkWhereCall(alTail(wcons), binds, fnm, ctx)
			}
		}
	}
}

// Checks shorthand `(tp Trait ...)` constraints against concrete bindings in `binds`.
// local
func xaeT15ChkCnsCall(cns any, binds any, ctx any) bool {
	if (!pairp(cns)) {
		return true
	} else {
		tp := alHead(alHead(cns))
		trs := alTail(alHead(cns))
		ty := alGet(binds, tp)
		if (!(ty == nil)) {
			xaeT15ChkCnsTraits(trs, ty, ctx)
		} else {
			_ = true
		}
		return xaeT15ChkCnsCall(alTail(cns), binds, ctx)
	}
}

// Checks each single-parameter trait in `trs` has an impl for `ty`.
// local
func xaeT15ChkCnsTraits(trs any, ty any, ctx any) bool {
	if (!pairp(trs)) {
		return true
	} else if (xaeT15SelectImpl(alHead(trs), []any{ty}, ctx) == nil) {
		return xaeRaise(alCat("Type error: type ", xaeFormatSexp(ty), " does not implement trait ", alHead(trs)))
	} else {
		return xaeT15ChkCnsTraits(alTail(trs), ty, ctx)
	}
}

// True when `tp` appears in `cns` or in any constraint of `wcons`.
// local
func xaeT15TpConstrainedP(tp string, cns any, wcons any) bool {
	return ((!(xaeTconTraitsOf(cns, tp) == nil)) || alTruthy(xaeT15WconsMentionsTpP(wcons, tp)))
}

// Checks whether any constraint in `wcons` mentions lowercase symbol `tp`.
// local
func xaeT15WconsMentionsTpP(wcons any, tp string) bool {
	if (!pairp(wcons)) {
		return nil
	} else if alTruthy(func() any {
		c := alHead(wcons)
		if alEq(alAt(c, 0), alSym("eq")) {
			return alOr(xaeT15SexpHasSymP(alAt(c, 2), tp), func() any { return xaeT15SexpHasSymP(alAt(c, 3), tp) })
		} else {
			return xaeT15SexpHasSymP(alAt(c, 2), tp)
		}
	}()) {
		return true
	} else {
		return xaeT15WconsMentionsTpP(alTail(wcons), tp)
	}
}

// True when `x` contains a symbol matching lowercase `tp`.
// local
func xaeT15SexpHasSymP(x any, tp string) bool {
	if (symbolp(x) && (!(x == nil))) {
		return alEqual(stringDowncase(alStr(x)), tp)
	} else if pairp(x) {
		return (alTruthy(xaeT15SexpHasSymP(alHead(x), tp)) || alTruthy(xaeT15SexpHasSymP(alTail(x), tp)))
	} else {
		return nil
	}
}

// Returns the first constrained type parameter in `tps` that `binds` leaves unbound, or nil.
// local
func xaeT15FirstUnboundCtps(tps any, cns any, wcons any, binds any) any {
	if (!pairp(tps)) {
		return nil
	} else if (alTruthy(xaeT15TpConstrainedP(alHead(tps), cns, wcons)) && (!(alHas(binds, alHead(tps))))) {
		return alHead(tps)
	} else {
		return xaeT15FirstUnboundCtps(alTail(tps), cns, wcons, binds)
	}
}

// True when `wcons` carries any equality constraint or non-unary trait constraint (allowing full expected-type fixing).
// local
func xaeT15WconsHasMultiOrEqP(wcons any, tpset any) bool {
	if (!pairp(wcons)) {
		return nil
	} else if alTruthy(func() any {
		c := alHead(wcons)
		return (alEq(alAt(c, 0), alSym("eq")) ||
			(!(pairp(alAt(c, 2)) &&
				(alTail(alAt(c, 2)) == nil) &&
				symbolp(alHead(alAt(c, 2))) &&
				(!(alHead(alAt(c, 2)) == nil)) &&
				alHas(tpset, stringDowncase(alStr(alHead(alAt(c, 2))))))))
	}()) {
		return true
	} else {
		return xaeT15WconsHasMultiOrEqP(alTail(wcons), tpset)
	}
}

// Builds the set of return-only type parameters in `tps` (not mentioned in `ptys` outside projections).
// local
func xaeT15RetOnlyTpset(tps any, ptys any, smap any, acc any) any {
	if (!pairp(tps)) {
		return acc
	} else {
		return xaeT15RetOnlyTpset(
			alTail(tps),
			ptys,
			smap,
			func() any { if alTruthy(xaeT15ListMentionsTpP(ptys, alHead(tps), smap)) { return acc }; return alPut(acc, alHead(tps), true) }(),
		)
	}
}

// True when parameter list `ps` includes `&rest`.
// local
func xaeT15HasRestP(ps any) bool {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xaeRestMarkerP(alHead(ps))) {
		return true
	} else {
		return xaeT15HasRestP(alTail(ps))
	}
}

// Substitutes and projects parameter specs `((x T) ...)` using `b2`, optionally renaming to fresh `__xat_p<i>` binders.
// local
func xaeT15GuardParamSpecs(ps any, b2 any, tpset any, ctx any, fresh bool, idx int64, acc any, nacc any) (any, any) {
	if (!pairp(ps)) {
		return reverse(acc), reverse(nacc)
	} else {
		p := alHead(ps)
		nm := func() any {
			if alTruthy(fresh) {
				return alSym(alCat("__xae_g", alStr(idx)))
			} else if pairp(p) {
				return alHead(p)
			} else {
				return p
			}
		}()
		rawT := func() any { if (pairp(p) && pairp(alTail(p))) { return alHead(alTail(p)) }; return nil }()
		subT := func() any { if (rawT == nil) { return nil }; return xaeT15SubstAndProj(rawT, b2, ctx, 0) }()
		smap := alAt(ctx, 0)
		okT := ((!(subT == nil)) && (!(alTruthy(xaeT15HasOpenTyP(subT, tpset, smap)))))
		spec := func() any { if alTruthy(okT) { return []any{nm, xaeT15StripBangTy(subT)} }; return nm }()
		return xaeT15GuardParamSpecs(
			alTail(ps),
			b2,
			tpset,
			ctx,
			fresh,
			alWrap((idx + 1)),
			alCons(spec, acc),
			alCons(nm, nacc),
		)
	}
}

// Builds a typed `(funcall (lambda <gsps> [-> <gret>] <body...>) <sargs...>)` enforcing specialized runtime guards.
// local
func xaeT15MakeGuardCall(gsps any, hasRet any, retSub any, bodyForms any, sargs any, tpset any, smap any) any {
	okR := alAnd(
		hasRet,
		func() any {
			return ((!(retSub == nil)) && (!(alTruthy(xaeT15HasOpenTyP(retSub, tpset, smap)))))
		},
	)
	lamTail := func() any { if alTruthy(okR) { return alCons(alSym("->"), alCons(xaeT15StripBangTy(retSub), bodyForms)) }; return bodyForms }()
	return alCons(alSym("funcall"), alCons(alCons(alSym("lambda"), alCons(gsps, lamTail)), sargs))
}

// Resolves and specializes a call to a constrained generic, rejecting undetermined type arguments, checking `:where`
// constraints, stamping multi-param calls, and enforcing specialized record/projection runtime guards.
// local
func xaeT15StampWhereCall(h string, sig any, args any, env any, want any, scope any, ctx any) any {
	smap := alAt(ctx, 0)
	tps := alAt(sig, 1)
	tpset := xaeTparamSet(tps, map[any]any{})
	ptys := alAt(sig, 2)
	rty := alAt(sig, 3)
	wcons := alAt(sig, 4)
	defF := alAt(sig, 5)
	cns := alAt(sig, 6)
	wantAr := xaeProperListLenLoop(ptys, 0)
	gotAr := xaeProperListLenLoop(args, 0)
	if (!(wantAr == gotAr)) {
		return xaeRaise(alCat("Type error: constrained generic ", h, " expects ", alStr(wantAr), " arguments"))
	} else {
		sargs := xaeT15StampCallArgs(args, nil, env, scope, ctx, nil)
		atys := xaeT15InferArgTys(sargs, env, ctx, nil)
		ok1, b1 := xaeT15MatchTyList(ptys, atys, tpset, smap, map[any]any{})
		if (!alTruthy(ok1)) {
			return xaeRaise(alCat("Type error: argument mismatch in call to constrained generic ", h))
		} else {
			wset := func() any { if alTruthy(xaeT15WconsHasMultiOrEqP(wcons, tpset)) { return tpset }; return xaeT15RetOnlyTpset(tps, ptys, smap, map[any]any{}) }()
			_, b2 := func() any { if ((!(want == nil)) && (!(rty == nil)) && (alLen(wset) > 0)) { return xaeT15MatchTy(rty, want, wset, smap, b1) }; return alValues(true, b1) }()
			miss := xaeT15FirstUnboundCtps(tps, cns, wcons, b2)
			if (!(miss == nil)) {
				return xaeRaise(alCat("Type error: cannot infer type argument ", miss, " of constrained generic ", h))
			} else {
				_wc := xaeT15ChkWhereCall(wcons, b2, h, ctx)
				_cc := xaeT15ChkCnsCall(cns, b2, ctx)
				ps := nth(2, defF)
				after := alTail(alTail(alTail(defF)))
				hasRet := xaeReturnArrowP(after)
				rawRet := func() any { if alTruthy(hasRet) { return alHead(alTail(after)) }; return nil }()
				retSub := func() any { if alTruthy(hasRet) { return xaeT15SubstAndProj(rawRet, b2, ctx, 0) }; return nil }()
				after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
				hasCap := alAnd(
					pairp(after1),
					func() any {
						return alAnd(pairp(alTail(after1)), func() any { return xaeTraitCapFormP(alHead(after1)) })
					},
				)
				rem := func() any { if alTruthy(hasCap) { return alTail(after1) }; return after1 }()
				needG := alAnd(
					(!alTruthy(xaeT15HasRestP(ps))),
					func() any {
						return alOr(
							xaeT15ListNeedsGuardP(ptys, tpset, smap),
							func() any {
								return alAnd(hasRet, func() any { return xaeT15NeedsGuardTyP(rawRet, tpset, smap) })
							},
						)
					},
				)
				rawCtrs, body := xaeT15SplitRawContracts(rem, nil)
				if (alTruthy(xaeT15BodyHasMpCallP(body, ctx)) && (!(alTruthy(xaeT15BodyCallsFnP(body, h))))) {
					sps, _ := xaeT15GuardParamSpecs(ps, b2, tpset, ctx, nil, 0, nil, nil)
					benv := xaeT15StampBindParams(sps, map[any]any{})
					cscope := xaeT15SubstWconsScope(wcons, b2, nil)
					sbody := xaeT15StampSeq(body, benv, retSub, cscope, ctx, nil)
					if (alTruthy(needG) && (rawCtrs == nil)) {
						return xaeT15MakeGuardCall(sps, hasRet, retSub, sbody, sargs, tpset, smap)
					} else {
						return alCons(alSym("let"), alCons(xaeT15ZipLetBnds(ps, sargs, nil), sbody))
					}
				} else if alTruthy(needG) {
					gsps, gpns := xaeT15GuardParamSpecs(ps, b2, tpset, ctx, true, 0, nil, nil)
					return xaeT15MakeGuardCall(gsps, hasRet, retSub, []any{alCons(alSym(h), gpns)}, sargs, tpset, smap)
				} else {
					return alCons(alSym(h), sargs)
				}
			}
		}
	}
}

// True when every type parameter in `tps` has a concrete binding in `binds`.
func xaeT15AllTpsBoundP(tps any, binds any) bool {
	if (!pairp(tps)) {
		return true
	} else if alHas(binds, alHead(tps)) {
		return xaeT15AllTpsBoundP(alTail(tps), binds)
	} else {
		return nil
	}
}

// Substitutes concrete bindings into `:where` trait constraints for in-body scope resolution.
// local
func xaeT15SubstWconsScope(wcons any, binds any, acc any) any {
	if (!pairp(wcons)) {
		return reverse(acc)
	} else {
		c := alHead(wcons)
		return xaeT15SubstWconsScope(
			alTail(wcons),
			binds,
			func() any { if alEq(alAt(c, 0), alSym("trait")) { return alCons([]any{alSym("trait"), alAt(c, 1), xaeT15SubstManyList(alAt(c, 2), binds, nil)}, acc) }; return acc }(),
		)
	}
}

// True when `expr` mentions any multi-parameter trait method in `ctx`.
// local
func xaeT15BodyHasMpCallP(expr any, ctx any) bool {
	if (pairp(expr) && symbolp(alHead(expr)) && (!(alHead(expr) == nil))) {
		h := stringDowncase(alStr(alHead(expr)))
		return ((alHas(alAt(ctx, 3), h) &&
				alTruthy(func() any {
					tr := alGet(alAt(ctx, 1), alAt(alGet(alAt(ctx, 3), h), 0))
					return ((!(tr == nil)) && pairp(alTail(alAt(tr, 1))))
				}())) ||
			alTruthy(xaeT15BodyHasMpCallP(alTail(expr), ctx)))
	} else if pairp(expr) {
		return (alTruthy(xaeT15BodyHasMpCallP(alHead(expr), ctx)) ||
			alTruthy(xaeT15BodyHasMpCallP(alTail(expr), ctx)))
	} else {
		return nil
	}
}

// True when `expr` calls `fnm` recursively.
// local
func xaeT15BodyCallsFnP(expr any, fnm string) bool {
	if (symbolp(expr) && (!(expr == nil))) {
		return alEqual(stringDowncase(alStr(expr)), fnm)
	} else if pairp(expr) {
		return (alTruthy(xaeT15BodyCallsFnP(alHead(expr), fnm)) ||
			alTruthy(xaeT15BodyCallsFnP(alTail(expr), fnm)))
	} else {
		return nil
	}
}

// Pairs parameter binder names from `ps` with evaluated argument expressions `sargs` into `let` bindings.
// local
func xaeT15ZipLetBnds(ps any, sargs any, acc any) any {
	if ((!pairp(ps)) || (!pairp(sargs))) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		nm := func() any { if pairp(p) { return alHead(p) }; return p }()
		return xaeT15ZipLetBnds(alTail(ps), alTail(sargs), alCons([]any{nm, alHead(sargs)}, acc))
	}
}

// Stamps expressions, threading `" ?want"` through `let`/`let*`, `bind`/`mv-let`, `if`, `cond`, `case`, `match`, `when`, `progn`, `cons`, `list`, `vec`, `values`, and calls.
// local
func xaeT15StampExpr(e any, env any, want any, scope any, ctx any) any {
	if (!(pairp(e) && alTruthy(xaeProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		return e
	} else {
		h := stringDowncase(alStr(alHead(e)))
		args := alTail(e)
		w := xaeT15UnwrapOptWant(want)
		if (alEqual(h, "quote") || alEqual(h, "quasiquote") || alEqual(h, "__xa_vec_lit")) {
			return e
		} else if (alEqual(h, "pack-dyn") && pairp(args) && pairp(alTail(args))) {
			return []any{alHead(e), alHead(args), xaeT15StampExpr(alHead(alTail(args)), env, nil, scope, ctx)}
		} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
			if pairp(args) {
				nb, env2 := xaeT15StampLetBnds(alHead(args), env, env, alEqual(h, "let*"), scope, ctx, nil)
				return alCons(alHead(e), alCons(nb, xaeT15StampSeq(alTail(args), env2, want, scope, ctx, nil)))
			} else {
				return e
			}
		} else if (alEqual(h, "bind") || alEqual(h, "mv-let")) {
			if (pairp(args) && pairp(alTail(args))) {
				pwant, env2 := xaeT15StampBindVars(alHead(args), env, nil)
				return alCons(alHead(e), alCons(alHead(args), alCons(xaeT15StampExpr(alHead(alTail(args)), env, pwant, scope, ctx), xaeT15StampSeq(alTail(alTail(args)), env2, want, scope, ctx, nil))))
			} else {
				return e
			}
		} else if alEqual(h, "if") {
			if (xaeProperListLenLoop(args, 0) >= 2) {
				c2 := xaeT15StampExpr(alHead(args), env, nil, scope, ctx)
				t2 := xaeT15StampExpr(alHead(alTail(args)), env, want, scope, ctx)
				if pairp(alTail(alTail(args))) {
					return []any{alHead(e), c2, t2, xaeT15StampExpr(nth(2, args), env, want, scope, ctx)}
				} else {
					return []any{alHead(e), c2, t2}
				}
			} else {
				return e
			}
		} else if alEqual(h, "cond") {
			return alCons(alHead(e), xaeT15StampCondCls(args, env, want, scope, ctx, nil))
		} else if alEqual(h, "case") {
			if pairp(args) {
				return alCons(alHead(e), alCons(xaeT15StampExpr(alHead(args), env, nil, scope, ctx), xaeT15StampCaseCls(alTail(args), env, want, scope, ctx, nil)))
			} else {
				return e
			}
		} else if alEqual(h, "match") {
			if pairp(args) {
				sscr := xaeT15StampExpr(alHead(args), env, nil, scope, ctx)
				scrTy := xaeT15InferRawTy(sscr, env, ctx)
				return alCons(alHead(e), alCons(sscr, xaeT15StampMatchCls(scrTy, alTail(args), env, want, scope, ctx, nil)))
			} else {
				return e
			}
		} else if alEqual(h, "recv-match") {
			return alCons(alHead(e), xaeT15StampMatchCls(nil, args, env, want, scope, ctx, nil))
		} else if (alEqual(h, "if-some") || alEqual(h, "when-some")) {
			if (pairp(args) && pairp(alHead(args))) {
				spec := alHead(args)
				env2 := xaeT15BindSomeEnv(spec, env, ctx)
				if (alEqual(h, "if-some") && pairp(alTail(args))) {
					return alCons(alHead(e), alCons(spec, alCons(xaeT15StampExpr(alHead(alTail(args)), env2, want, scope, ctx), xaeT15StampSeq(alTail(alTail(args)), env, want, scope, ctx, nil))))
				} else {
					return alCons(alHead(e), alCons(spec, xaeT15StampSeq(alTail(args), env2, w, scope, ctx, nil)))
				}
			} else {
				return e
			}
		} else if (alEqual(h, "if-match") || alEqual(h, "when-match")) {
			if (pairp(args) && pairp(alTail(args))) {
				sscr := xaeT15StampExpr(alHead(alTail(args)), env, nil, scope, ctx)
				scrTy := xaeT15InferRawTy(sscr, env, ctx)
				env2 := xaeT15BindPatEnv(alHead(args), scrTy, env, ctx)
				if (alEqual(h, "if-match") && pairp(alTail(alTail(args)))) {
					return alCons(alHead(e), alCons(alHead(args), alCons(sscr, alCons(xaeT15StampExpr(nth(2, args), env2, want, scope, ctx), xaeT15StampSeq(alTail(alTail(alTail(args))), env, want, scope, ctx, nil)))))
				} else {
					return alCons(alHead(e), alCons(alHead(args), alCons(sscr, xaeT15StampSeq(alTail(alTail(args)), env2, w, scope, ctx, nil))))
				}
			} else {
				return e
			}
		} else if (alEqual(h, "when") || alEqual(h, "unless")) {
			if pairp(args) {
				return alCons(alHead(e), alCons(xaeT15StampExpr(alHead(args), env, nil, scope, ctx), xaeT15StampSeq(alTail(args), env, want, scope, ctx, nil)))
			} else {
				return e
			}
		} else if alEqual(h, "progn") {
			return alCons(alHead(e), xaeT15StampSeq(args, env, want, scope, ctx, nil))
		} else if (alEqual(h, "cons") && (xaeProperListLenLoop(args, 0) == 2) && pairp(w) && symbolp(alHead(w))) {
			wh := stringDowncase(alStr(alHead(w)))
			if (alEqual(wh, "pair") && (xaeProperListLenLoop(alTail(w), 0) == 2)) {
				return []any{
					alHead(e),
					xaeT15StampExpr(alHead(args), env, alHead(alTail(w)), scope, ctx),
					xaeT15StampExpr(alHead(alTail(args)), env, nth(2, w), scope, ctx),
				}
			} else if (alEqual(wh, "list") && pairp(alTail(w))) {
				return []any{
					alHead(e),
					xaeT15StampExpr(alHead(args), env, alHead(alTail(w)), scope, ctx),
					xaeT15StampExpr(alHead(alTail(args)), env, w, scope, ctx),
				}
			} else {
				return alCons(alHead(e), xaeT15StampCallArgs(args, nil, env, scope, ctx, nil))
			}
		} else if ((alEqual(h, "list") || alEqual(h, "vec")) &&
			pairp(w) &&
			symbolp(alHead(w)) &&
			(alEqual(stringDowncase(alStr(alHead(w))), "list") ||
				alEqual(stringDowncase(alStr(alHead(w))), "vec")) &&
			pairp(alTail(w))) {
			return alCons(alHead(e), xaeT15StampAllWant(args, alHead(alTail(w)), env, scope, ctx, nil))
		} else if (alEqual(h, "values") &&
			pairp(w) &&
			symbolp(alHead(w)) &&
			alEqual(stringDowncase(alStr(alHead(w))), "values")) {
			return alCons(alHead(e), xaeT15StampCallArgs(args, alTail(w), env, scope, ctx, nil))
		} else if (alEqual(h, "lambda") && pairp(args)) {
			ps := alHead(args)
			after := alTail(args)
			hasRet := xaeReturnArrowP(after)
			lwant := func() any { if alTruthy(hasRet) { return alHead(alTail(after)) }; return nil }()
			body := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
			env2 := xaeT15StampBindParams(ps, env)
			nbody := xaeT15StampSeq(body, env2, lwant, scope, ctx, nil)
			return alCons(alHead(e), alCons(ps, func() any { if alTruthy(hasRet) { return alCons(alHead(after), alCons(lwant, nbody)) }; return nbody }()))
		} else if ((!(alHas(env, h))) &&
			alHas(alAt(ctx, 3), h) &&
			alTruthy(func() any {
				tr := alGet(alAt(ctx, 1), alAt(alGet(alAt(ctx, 3), h), 0))
				return ((!(tr == nil)) && pairp(alTail(alAt(tr, 1))))
			}())) {
			return xaeT15StampTraitCall(h, args, env, w, scope, ctx)
		} else {
			sig := func() any { if alHas(env, h) { return nil }; return alGet(alAt(ctx, 4), h) }()
			if ((!(sig == nil)) && (pairp(alAt(sig, 4)) || pairp(alAt(sig, 6)))) {
				return xaeT15StampWhereCall(h, sig, args, env, w, scope, ctx)
			} else {
				ptys := func() any { if ((!(sig == nil)) && (alAt(sig, 1) == nil)) { return alAt(sig, 2) }; return nil }()
				return alCons(alHead(e), xaeT15StampCallArgs(args, ptys, env, scope, ctx, nil))
			}
		}
	}
}

// Stamps all items in a list with one shared expected element type `ewant`.
// local
func xaeT15StampAllWant(args any, ewant any, env any, scope any, ctx any, acc any) any {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		return xaeT15StampAllWant(
			alTail(args),
			ewant,
			env,
			scope,
			ctx,
			alCons(xaeT15StampExpr(alHead(args), env, ewant, scope, ctx), acc),
		)
	}
}

// Stamps `let`/`let*` bindings, threading annotated binder types as expected types into their initializers.
// local
func xaeT15StampLetBnds(bnds any, outer any, cur any, isStar bool, scope any, ctx any, acc any) (any, any) {
	if (!pairp(bnds)) {
		return reverse(acc), cur
	} else {
		b := alHead(bnds)
		rhsEnv := func() any { if alTruthy(isStar) { return cur }; return outer }()
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xaeT15StampLetBnds(alTail(bnds), outer, cur, isStar, scope, ctx, alCons(b, acc))
		} else {
			lhs := alHead(b)
			rhs := alHead(alTail(b))
			if (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs))) {
				vn := stringDowncase(alStr(alHead(lhs)))
				bty := alHead(alTail(lhs))
				nrhs := xaeT15StampExpr(rhs, rhsEnv, bty, scope, ctx)
				return xaeT15StampLetBnds(
					alTail(bnds),
					outer,
					alPut(cur, vn, bty),
					isStar,
					scope,
					ctx,
					alCons([]any{lhs, nrhs}, acc),
				)
			} else {
				vn := func() any { if (symbolp(lhs) && (!(lhs == nil))) { return stringDowncase(alStr(lhs)) }; return "" }()
				nrhs := xaeT15StampExpr(rhs, rhsEnv, nil, scope, ctx)
				ity := func() any { if alEqual(vn, "") { return nil }; return xaeT15InferRawTy(nrhs, rhsEnv, ctx) }()
				return xaeT15StampLetBnds(
					alTail(bnds),
					outer,
					func() any { if alEqual(vn, "") { return cur }; return alPut(cur, vn, ity) }(),
					isStar,
					scope,
					ctx,
					alCons([]any{lhs, nrhs}, acc),
				)
			}
		}
	}
}

