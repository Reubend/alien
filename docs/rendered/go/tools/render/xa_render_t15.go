// [Alien pure view (go) | 347 fns, 0 structs | 0 effectful]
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
func alSliceHeadOpt[T any](xs []T) *T {
	if len(xs) == 0 { return nil }
	v := xs[0]
	return &v
}

// xa_render_t15.aln: surface grammar, structural record types and static witness selection.
// Identify a reserved keyword without confusing it with a type or declaration name.
// local
func xarT15KeywordP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && alTruthy(stringEqAt(alStr(x), 0, ":")))
}

// Recognize all four definition spellings, including private impl methods.
// local
func xarT15DefHeadP(x any) bool {
	return (symbolp(x) &&
		alTruthy(func() any {
			s := xarKeyBase(stringDowncase(alStr(x)))
			return alOr(xarStrEq2(s, "def", "def-"), func() any { return xarStrEq2(s, "defun", "defun-local") })
		}()))
}

// Normalize bare impl parameters to one-element shorthand groups for unary-era render helpers.
func xarT15ImplParams(f any) any {
	if alTruthy(xarT15ParamImplP(f)) {
		return xarMapList(
			alHead(alTail(f)),
			func(p any) any {
				if pairp(p) {
					return p
				} else {
					return []any{p}
				}
			},
		)
	} else {
		return nil
	}
}

// Distinguish parameterized headers from ordinary definition and associated-type entries.
func xarT15ParamImplP(f any) bool {
	h := nth(2, f)
	return (pairp(h) &&
		alTruthy(xarProperListP(h)) &&
		symbolp(alHead(h)) &&
		(!(alHead(h) == nil)) &&
		(!alTruthy(xarT15KeywordP(alHead(h)))) &&
		(!alTruthy(xarT15DefHeadP(alHead(h)))))
}

// Stop header parameters at the first keyword, returning the separate constraint tail.
// local
func xarT15SplitWhere(xs any, acc any) any {
	if (!pairp(xs)) {
		return alValues(reverse(acc), nil)
	} else if alEq(alHead(xs), alSym(":where")) {
		return alValues(reverse(acc), alTail(xs))
	} else {
		return xarT15SplitWhere(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Return just the old-style type parameter declarations in a function header.
func xarT15HeaderParams(hdr any) any {
	if pairp(hdr) {
		ps, _ := xarT15SplitWhere(alTail(hdr), nil)
		return ps
	} else {
		return nil
	}
}

// Return explicit constraints without treating their heads as type parameters.
func xarT15Where(hdr any) any {
	if pairp(hdr) {
		_, cs := xarT15SplitWhere(alTail(hdr), nil)
		return cs
	} else {
		return nil
	}
}

// Check the whole header, including the optional, nonempty constraint tail.
func xarT15FnHdrTailP(xs any) bool {
	if (!pairp(xs)) {
		return (xs == nil)
	} else if alEq(alHead(xs), alSym(":where")) {
		return (pairp(alTail(xs)) &&
			alTruthy(xarAllP(
				alTail(xs),
				func(c any) any {
					return alAnd(
						pairp(c),
						func() any {
							return alAnd(xarProperListP(c), func() any { return (symbolp(alHead(c)) && pairp(alTail(c))) })
						},
					)
				},
			)))
	} else if alTruthy(xarT15KeywordP(alHead(xs))) {
		return nil
	} else if (symbolp(alHead(xs)) || alTruthy(xarTparamConstrainedP(alHead(xs)))) {
		return xarT15FnHdrTailP(alTail(xs))
	} else {
		return nil
	}
}

// Keep native AST symbols in the declaration order used by the witness tuple.
func xarT15TraitParams(f any) any {
	if pairp(alHead(alTail(f))) {
		return alTail(alHead(alTail(f)))
	} else {
		return nil
	}
}

// Keep all target positions; the legacy unary accessor exposes only the first.
func xarT15ImplTypes(f any) any {
	return alTail(func() any { if alTruthy(xarT15ParamImplP(f)) { return nth(2, f) }; return alHead(alTail(f)) }())
}

// Find the trait name without throwing away the original casing.
func xarT15ImplTrait(f any) any {
	return alHead(func() any { if alTruthy(xarT15ParamImplP(f)) { return nth(2, f) }; return alHead(alTail(f)) }())
}

// Recognize associated declarations and bindings independently of method headers.
func xarT15AssocP(x any) bool {
	return (pairp(x) && alEq(alHead(x), alSym(":type")) && pairp(alTail(x)) && symbolp(alHead(alTail(x))))
}

// Extract associated entries in source order, preserving declaration bounds or impl types.
func xarT15Assocs(f any) any {
	return xarFilter(
		func() any { if (alEq(alHead(f), alSym("impl")) && alTruthy(xarT15ParamImplP(f))) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }(),
		xarT15AssocP,
	)
}

// Select the T15 path while keeping unary traits without associated types on the old path.
func xarT15TraitP(f any) bool {
	return (alTruthy(xarTraitFormP(f)) && (pairp(alTail(xarT15TraitParams(f))) || pairp(xarT15Assocs(f))))
}

// Identify impls which must never use the unary dispatcher or unary mangling.
func xarT15ImplP(f any, env any, stbl any) bool {
	return (pairp(alTail(xarT15ImplTypes(f))) ||
		pairp(xarT15Assocs(f)) ||
		(alTruthy(stbl) &&
			alTruthy(xarT15TraitP(xarTraitFormOf(xarResolveTraitKeyEnv(alStr(xarT15ImplTrait(f)), env, stbl), stbl)))))
}

// Label a constructor pattern by its head, not its local type variable names.
// local
func xarT15PatternLabel(ty any) string {
	return xarLabelIdent(stringDowncase(alStr(func() any { if pairp(ty) { return alHead(ty) }; return ty }())))
}

// Build a stable witness stem from every impl target position.
func xarT15WitnessRaw(trait any, patterns any) string {
	return alCat(xarLabelIdent(alStr(trait)), "_", stringJoin(xarMapList(patterns, xarT15PatternLabel), "_"))
}

// Identify record type syntax before generic application handling or uniqueness erasure.
func xarT15RecordP(ty any) bool {
	return (pairp(ty) &&
		(alEq(alHead(ty), alSym("record")) ||
			alEq(alHead(ty), alSym("!record")) ||
			alEq(alHead(ty), alSym("&record"))))
}

// Distinguish an optional field from a required field whose value can be nil.
func xarT15RecordOptionalP(f any) bool {
	return alEq(alHead(alTail(f)), alSym(":opt"))
}

// Return the field's value type without interpreting an optional marker as a type.
func xarT15RecordFieldType(f any) any {
	if alTruthy(xarT15RecordOptionalP(f)) {
		return nth(2, f)
	} else {
		return alHead(alTail(f))
	}
}

// Compare keyword labels bytewise for a stable field order independent of input order.
// local
func xarT15KeyLessP(a string, b string, i int64) bool {
	if (i >= alLen(a)) {
		return (i < alLen(b))
	} else if (i >= alLen(b)) {
		return nil
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xarT15KeyLessP(a, b, alWrap((i + 1)))
	}
}

// Insert one field into canonical order, rejecting repeated runtime key labels.
// local
func xarT15RecordInsert(f any, fields any, acc any) any {
	if (!pairp(fields)) {
		return xarRevAppend(acc, []any{f})
	} else {
		a := stringDowncase(alStr(alHead(f)))
		b := stringDowncase(alStr(caar(fields)))
		if alEqual(a, b) {
			panic(alCat("render: duplicate record key ", a))
		} else if alTruthy(xarT15KeyLessP(a, b, 0)) {
			return xarRevAppend(acc, alCons(f, fields))
		} else {
			return xarT15RecordInsert(f, alTail(fields), alCons(alHead(fields), acc))
		}
	}
}

// Validate field shapes and split the optional row tail away from canonical field data.
// local
func xarT15RecordParts(xs any, fields any, unique any) any {
	if (xs == nil) {
		return []any{fields, nil, nil, unique}
	} else if (!pairp(xs)) {
		panic("render: improper record type")
	} else if alEq(alHead(xs), alSym("&open")) {
		if ((alTail(xs) == nil) ||
			(pairp(alTail(xs)) && symbolp(alHead(alTail(xs))) && (alTail(alTail(xs)) == nil))) {
			return []any{fields, true, alHead(alTail(xs)), unique}
		} else {
			panic("render: &open must be the last record item, optionally followed by a row variable")
		}
	} else {
		f := alHead(xs)
		n := xarProperListLen(f)
		if (pairp(f) &&
			alTruthy(xarT15KeywordP(alHead(f))) &&
			(alLen(alStr(alHead(f))) > 1) &&
			alTruthy(func() any { if alTruthy(xarT15RecordOptionalP(f)) { return (n == 3) }; return (n == 2) }())) {
			return xarT15RecordParts(alTail(xs), xarT15RecordInsert(f, fields, nil), unique)
		} else {
			panic(alCat("render: malformed record field ", formatSexp(f)))
		}
	}
}

// Resolve record aliases and return (sorted-fields open-p row-symbol unique-p).
func xarT15RecordInfo(ty any, env any, stbl any) any {
	rt := func() any { if (alTruthy(stbl) && symbolp(ty)) { return xarExpandTyAlias(ty, env, stbl, 8) }; return ty }()
	if alTruthy(xarT15RecordP(rt)) {
		return xarT15RecordParts(alTail(rt), nil, alEq(alHead(rt), alSym("!record")))
	} else {
		return nil
	}
}

// Find a canonical field by its literal keyword label, or nil for a missing field.
func xarT15RecordField(info any, key any) any {
	return xarT15RecordFieldLoop(alHead(info), stringDowncase(alStr(key)))
}

// Walk the canonical shape without sending labels through identifier sanitization.
// local
func xarT15RecordFieldLoop(fs any, key string) any {
	if (!pairp(fs)) {
		return nil
	} else if alEqual(stringDowncase(alStr(caar(fs))), key) {
		return alHead(fs)
	} else {
		return xarT15RecordFieldLoop(alTail(fs), key)
	}
}

// Render a field value with the same type printer used for normal parameters on its target.
func xarT15TypeIn(ty any, lang string, kw any, env any, stbl any, tpset any) string {
	if alEqual(lang, "go") {
		return xarGoRenderTypeTp(ty, kw, env, stbl, tpset)
	} else if alEqual(lang, "cpp") {
		return xarCppRenderTypeTp(ty, kw, env, stbl, tpset)
	} else if alEqual(lang, "erl") {
		return xarErlRenderType(ty, env, stbl, tpset)
	} else if alEqual(lang, "swift") {
		return xarSwRenderTypeTp(ty, kw, env, stbl, tpset)
	} else if alEqual(lang, "kotlin") {
		return xarKtRenderTypeTp(ty, kw, env, stbl, tpset)
	} else {
		return xarRenderTypeIn(ty, lang, kw, env, stbl)
	}
}

// Keep embedded comment terminators, newlines and nested comments out of type comments.
// local
func xarT15CommentSafe(s string) string {
	return xarCppSanitizeComment(xarStripBlkCmts(s), true)
}

// Format one field with target-specific required/optional notation.
// local
func xarT15RecordFieldText(f any, lang string, kw any, env any, stbl any, tpset any) string {
	key := alStr(alHead(f))
	ty := xarT15RecordFieldType(f)
	opt := xarT15RecordOptionalP(f)
	rt := xarT15TypeIn(ty, lang, kw, env, stbl, tpset)
	if alEqual(lang, "ts") {
		return alCat(xarEscapeStr(key), func() any { if alTruthy(opt) { return "?: " }; return ": " }(), rt, func() any { if (alTruthy(opt) && (!alTruthy(xarTyOptP(ty)))) { return " | null" }; return "" }())
	} else if alEqual(lang, "py") {
		if alTruthy(opt) {
			return alCat(xarEscapeStr(key), "?: ", rt)
		} else {
			return alCat(key, " ", formatSexp(ty))
		}
	} else if alEqual(lang, "erl") {
		return alCat(xarErlEscapeAtomQ(key), func() any { if alTruthy(opt) { return " => " }; return " := " }(), rt)
	} else {
		return alCat(xarT15CommentSafe(key), func() any {
			if alTruthy(opt) {
				return "?: "
			} else if alEqual(lang, "go") {
				return " "
			} else {
				return ": "
			}
		}(), xarT15CommentSafe(rt))
	}
}

// Project structural information while retaining the target's native heterogeneous map ABI.
func xarT15RenderRecord(ty any, lang string, kw any, env any, stbl any, tpset any) string {
	info := xarT15RecordInfo(ty, env, stbl)
	open := alHead(alTail(info))
	uq := nth(3, info)
	if alEqual(lang, "js") {
		return "Map<symbol, *>"
	} else if alEqual(lang, "compact") {
		return formatSexp(ty)
	} else if (alEqual(lang, "ts") && alTruthy(open)) {
		return alCat(func() any { if alTruthy(uq) { return "/** @unique */ " }; return "" }(), "ReadonlyMap<unknown, unknown>")
	} else {
		base := func() any {
			if alEqual(lang, "go") {
				return "map[any]any"
			} else if alEqual(lang, "rust") {
				return "HashMap<Val, Val>"
			} else if alEqual(lang, "cpp") {
				return "AlMap"
			} else if alEqual(lang, "swift") {
				return "[AnyHashable: Any]"
			} else {
				return "Map<Any, Any?>"
			}
		}()
		fs := xarMapList(
			alHead(info),
			func(f any) any {
				return xarT15RecordFieldText(f, lang, kw, env, stbl, tpset)
			},
		)
		s := stringJoin(
			fs,
			func() any { if alTruthy(xarStrEq2(lang, "ts", "go")) { return "; " }; return ", " }(),
		)
		if alEqual(lang, "ts") {
			return alCat(func() any { if alTruthy(uq) { return "/** @unique */ " }; return "" }(), "AlRecord<{ ", s, " }>")
		} else if alEqual(lang, "erl") {
			return alCat("#{", s, func() any { if alTruthy(open) { return func() any { if alTruthy(fs) { return ", _ => term()" }; return "_ => term()" }() }; return "" }(), "}")
		} else if alEqual(lang, "py") {
			return alCat("Annotated[dict[", func() any { if alTruthy(open) { return "Any" }; return "_AlSym" }(), ", Any], ", xarEscapeStr(alCat("record ", s, func() any { if alTruthy(open) { return " open" }; return "" }(), func() any { if alTruthy(uq) { return " @unique" }; return "" }())), "]")
		} else {
			return alCat(base, " /* record {", s, "}", func() any { if alTruthy(open) { return " open" }; return "" }(), func() any { if (alTruthy(uq) && alEqual(lang, "swift")) { return " inout" }; return "" }(), " */")
		}
	}
}

// Collect row variables only from record row positions, never field labels or field types.
// local
func xarT15RowVars(todo any, acc any) any {
	if (!pairp(todo)) {
		return acc
	} else {
		x := alHead(todo)
		rest := alTail(todo)
		if alTruthy(xarT15RecordP(x)) {
			info := xarT15RecordParts(alTail(x), nil, alEq(alHead(x), alSym("!record")))
			return xarT15RowVars(
				xarRevAppend(xarMapList(alHead(info), xarT15RecordFieldType), rest),
				func() any { if alTruthy(nth(2, info)) { return alPut(acc, alStr(nth(2, info)), true) }; return acc }(),
			)
		} else if pairp(x) {
			return xarT15RowVars(xarPushListRev(x, rest), acc)
		} else {
			return xarT15RowVars(rest, acc)
		}
	}
}

// Detect a row variable used in a value type before erasing its target-side generic.
// local
func xarT15RowValueUse(xs any, rows any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		x := alHead(xs)
		rest := alTail(xs)
		if alTruthy(xarT15RecordP(x)) {
			fs := alHead(xarT15RecordInfo(x, nil, nil))
			return xarT15RowValueUse(xarRevAppend(xarMapList(fs, xarT15RecordFieldType), rest), rows)
		} else if pairp(x) {
			return xarT15RowValueUse(xarPushListRev(x, rest), rows)
		} else if (symbolp(x) && alHas(rows, stringDowncase(alStr(x)))) {
			return x
		} else {
			return xarT15RowValueUse(rest, rows)
		}
	}
}

// Remove runtime-erased row variables without reordering type variables or constraints.
// local
func xarT15EraseRowHeader(hdr any, typedForms any) any {
	if (!pairp(hdr)) {
		return hdr
	} else {
		rows := xarT15RowVars(typedForms, map[any]any{})
		ps := xarFilter(
			xarT15HeaderParams(hdr),
			func(x any) any {
				return (!(alHas(rows, xarTparamEltName(x))))
			},
		)
		cs := xarT15Where(hdr)
		bad := func() any { if pairp(mapKeys(rows)) { return xarT15RowValueUse(typedForms, rows) }; return nil }()
		if alTruthy(bad) {
			panic(alCat("render: row variable ", alStr(bad), " also occurs as a value type"))
		} else if alTruthy(cs) {
			return alCons(alHead(hdr), xarAppendFast(ps, alCons(alSym(":where"), cs)))
		} else if alTruthy(ps) {
			return alCons(alHead(hdr), ps)
		} else {
			return alHead(hdr)
		}
	}
}

// Extract a shallow application head for the inference and registry passes.
// local
func xarT15Head(x any) string {
	if (pairp(x) && symbolp(alHead(x))) {
		return stringDowncase(alStr(alHead(x)))
	} else {
		return ""
	}
}

// Attach the lexical module to a local declaration key without double-qualifying imports.
// local
func xarT15Key(scope string, x any) string {
	raw := stringDowncase(alStr(x))
	if (alEqual(scope, "") || alTruthy(xarKeyMod(raw))) {
		return raw
	} else {
		return alCat(scope, "/", raw)
	}
}

// Resolve the canonical declaration key through a scope's import aliases and unqualified imports.
// local
func xarT15ImportKey(rg any, ns string, x any, scope string, ctx any) string {
	raw := stringDowncase(alStr(x))
	home := xarKeyMod(raw)
	local := xarT15Key(scope, x)
	member := xarKeyBase(raw)
	if alTruthy(home) {
		return alCat(alMapGetOr(ctx, alCat("__al_", home), home), "/", member)
	} else if alHas(rg, alCat(ns, local)) {
		return local
	} else {
		from := alGet(ctx, alCat("__uq_", raw))
		if (alTruthy(from) && alHas(rg, alCat(ns, from, "/", raw))) {
			return alCat(from, "/", raw)
		} else {
			return raw
		}
	}
}

// Look up a declaration in the current scope through one common import-resolution rule.
// local
func xarT15Find(rg any, ns string, x any, scope string, ctx any) any {
	return alGet(rg, alCat(ns, xarT15ImportKey(rg, ns, x, scope, ctx)))
}

// Read annotated parameter types without dropping untyped entries and their argument positions.
// local
func xarT15FormalTypes(ps any) any {
	return xarMapList(
		xarStripRestMarker(ps, nil),
		func(p any) any {
			_, _, ty := xarSplitTypedItem(p)
			return ty
		},
	)
}

// Read return annotations even on bodyless method forms.
// local
func xarT15Return(xs any) any {
	if (pairp(xs) && alEq(alHead(xs), alSym("->")) && pairp(alTail(xs))) {
		return alHead(alTail(xs))
	} else {
		return nil
	}
}

// Find a declaration header by method's unqualified source name.
// local
func xarT15MethodDecl(ds any, method string) any {
	if (!pairp(ds)) {
		return nil
	} else if alEqual(xarT15BindKey(caar(ds)), method) {
		return alHead(ds)
	} else {
		return xarT15MethodDecl(alTail(ds), method)
	}
}

// Instantiate call parameter types for target-specific argument adaptation (pairs, optionals, records).
func xarT15CallFormalTypes(info any, method any, env any, stbl any) any {
	key := xarResolveTraitKeyEnv(alStr(alHead(info)), env, stbl)
	tf := xarTraitFormOf(key, stbl)
	d := xarT15MethodDecl(xarTraitMethods(tf), xarKeyBase(xarT15BindKey(method)))
	vars := xarT15ZipBindings(xarT15TraitParams(tf), nth(2, info), map[any]any{})
	if alTruthy(d) {
		return xarMapList(
			xarT15FormalTypes(alHead(alTail(d))),
			func(ty any) any {
				return xarT15Subst(ty, vars)
			},
		)
	} else {
		return nil
	}
}

// Find a declaration's trait methods and the owner of each associated type for late resolution.
// local
func xarT15IndexTrait(f any, scope string, rg any) any {
	raw, _ := xarTraitHdr(f)
	key := xarT15Key(scope, raw)
	__th_1 := f
	__th_2 := alPut(rg, alCat("trait/", key), __th_1)
	__th_3 := xarT15IndexMethods(xarTraitMethods(f), key, scope, __th_2)
	return xarT15IndexAssocs(xarT15Assocs(f), key, scope, __th_3)
}

// Key trait methods separately from ordinary call sites.
// local
func xarT15IndexMethods(ds any, key string, scope string, rg any) any {
	if (!pairp(ds)) {
		return rg
	} else {
		d := alHead(ds)
		return xarT15IndexMethods(
			alTail(ds),
			key,
			scope,
			alPut(rg, alCat("method/", xarT15Key(scope, alHead(d))), []any{key, d}),
		)
	}
}

// Key associated types in the same lexical scope as their declaring trait.
// local
func xarT15IndexAssocs(ds any, key string, scope string, rg any) any {
	if (!pairp(ds)) {
		return rg
	} else {
		return xarT15IndexAssocs(
			alTail(ds),
			key,
			scope,
			alPut(rg, alCat("assoc/", xarT15Key(scope, alHead(alTail(alHead(ds))))), key),
		)
	}
}

// Index constructor parameter types so nested calls can use the enclosing field's expected type.
// local
func xarT15IndexCtor(hdr any, fs any, scope string, rg any) any {
	nm := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
	sig := []any{hdr, xarT15FormalTypes(fs), hdr}
	key := xarT15Key(scope, nm)
	mk := xarT15Key(scope, alCat("make-", alStr(nm)))
	return alPut(alPut(rg, alCat("sig/", key), sig), alCat("sig/", mk), sig)
}

// Record each ADT constructor with the owner type's annotated result.
// local
func xarT15IndexVariants(xs any, hdr any, scope string, rg any) any {
	if (!pairp(xs)) {
		return rg
	} else {
		v := alHead(xs)
		nm := func() any { if pairp(v) { return alHead(v) }; return v }()
		sig := []any{
			hdr,
			func() any { if pairp(v) { return xarT15FormalTypes(alTail(v)) }; return nil }(),
			hdr,
		}
		return xarT15IndexVariants(alTail(xs), hdr, scope, alPut(rg, alCat("sig/", xarT15Key(scope, nm)), sig))
	}
}

// Index one scope before rewriting expressions, so forward references resolve identically.
// local
func xarT15Index(forms any, scope string, rg any) any {
	if (!pairp(forms)) {
		return rg
	} else {
		f := alHead(forms)
		h := xarT15Head(f)
		rg1 := func() any {
			if (alEqual(h, "module") && symbolp(alHead(alTail(f)))) {
				return xarT15Index(alTail(alTail(f)), xarT15Key(scope, alHead(alTail(f))), rg)
			} else if alTruthy(xarTraitFormP(f)) {
				return xarT15IndexTrait(f, scope, rg)
			} else if alTruthy(xarImplFormP(f)) {
				return rg
			} else if (pairp(f) &&
				alTruthy(xarT15DefHeadP(alHead(f))) &&
				pairp(alTail(alTail(f))) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				hdr := alHead(alTail(f))
				nm := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
				return alPut(rg, alCat("sig/", xarT15Key(scope, nm)), []any{hdr, xarT15FormalTypes(nth(2, f)), xarT15Return(alTail(alTail(alTail(f))))})
			} else if (alEqual(h, "type") && symbolp(alHead(alTail(f))) && pairp(alTail(alTail(f)))) {
				return alPut(rg, alCat("alias/", xarT15Key(scope, alHead(alTail(f)))), nth(2, f))
			} else if (alTruthy(xarStrEq2(h, "struct", "defstruct")) && pairp(alTail(f))) {
				return xarT15IndexCtor(alHead(alTail(f)), alTail(alTail(f)), scope, rg)
			} else if (alTruthy(xarStrEq2(h, "data", "deftype")) && pairp(alTail(f))) {
				return xarT15IndexVariants(alTail(alTail(f)), alHead(alTail(f)), scope, rg)
			} else {
				return rg
			}
		}()
		return xarT15Index(alTail(forms), scope, rg1)
	}
}

// Build the ordinary stbl projection-owner entry during the renderer's trait prescan.
func xarT15RegisterProjections(f any, key string, stbl any) any {
	return xarT15RegisterProjectionsLoop(xarT15Assocs(f), alSym(key), stbl)
}

// Preserve raw owner names in the lookup consumed by target type printers.
// local
func xarT15RegisterProjectionsLoop(as any, owner any, stbl any) any {
	if (!pairp(as)) {
		return stbl
	} else {
		return xarT15RegisterProjectionsLoop(
			alTail(as),
			owner,
			func() any {
				name := xarT15BindKey(alHead(alTail(alHead(as))))
				home := xarKeyMod(alStr(owner))
				table := alPut(stbl, alCat("__t15_assoc_", name), owner)
				if alTruthy(home) {
					return alPut(table, alCat("__t15_assoc_", home, "/", name), owner)
				} else {
					return table
				}
			}(),
		)
	}
}

// Identify a projection in a type, leaving ordinary generic constructors alone.
func xarT15ProjectionTrait(ty any, stbl any) any {
	if (alTruthy(stbl) && pairp(ty) && symbolp(alHead(ty))) {
		return alGet(stbl, alCat("__t15_assoc_", stringDowncase(alStr(alHead(ty)))))
	} else {
		return nil
	}
}

// Spell projected types natively for Rust, as the in-scope trait assoc parameter when bound, else synthetic `ElemC`.
func xarT15RenderProjection(ty any, lang string, kw any, env any, stbl any) string {
	owner := xarT15ProjectionTrait(ty, stbl)
	tpset := xarEffTpset(nil, stbl)
	bound := func() any { if (tpset == nil) { return nil }; return alGet(tpset, stringDowncase(alStr(alHead(ty)))) }()
	if (alEqual(lang, "rust") && pairp(alTail(ty))) {
		params := xarRenderTypeListIn(alTail(ty), lang, kw, env, stbl, nil)
		name := xarTraitPascalIn(alStr(owner), env, stbl, kw, lang)
		suffix := func() any { if pairp(alTail(params)) { return alCat("<", stringJoin(alTail(params), ", "), ">") }; return "" }()
		return alCat("<", alHead(params), " as ", name, suffix, ">::", xarPascalIdent(alStr(alHead(ty)), kw))
	} else if (!(bound == nil)) {
		return bound
	} else {
		return xarT15ProjectionParam(ty)
	}
}

// Name an unresolved abstract projection without confusing it with an application constructor.
func xarT15ProjectionParam(ty any) string {
	return bytesConcat(
		xarMapList(
			ty,
			func(p any) any {
				return xarPascalIdent(xarTyExprLabel(p), map[any]any{})
			},
		),
	)
}

// Infer a declared field after a literal-key read, retaining the distinction between absence and nil.
// local
func xarT15InferField(x any, h string, stbl any) any {
	raw := xarT15Infer(alHead(alTail(x)), stbl)
	info := xarT15RecordInfo(raw, nil, stbl)
	k := xarT15QuotedKey(nth(2, x))
	f := func() any { if (alTruthy(info) && alTruthy(k)) { return xarT15RecordField(info, k) }; return nil }()
	if (!alTruthy(f)) {
		return nil
	} else {
		ty := xarT15RecordFieldType(f)
		if (alTruthy(xarStrEq2(h, "get", "map-get")) &&
			alTruthy(xarT15RecordOptionalP(f)) &&
			(!alTruthy(xarTyOptP(ty)))) {
			return []any{alSym("?"), ty}
		} else {
			return ty
		}
	}
}

// Read a native pair element type while preserving dynamic fallback for proper lists.
func xarT15PairItemType(expr any, i int64, stbl any) any {
	ty := xarInferArgTy(expr, stbl)
	if alEqual(xarT15Head(ty), "pair") {
		return nth(alWrap((i + 1)), ty)
	} else {
		return nil
	}
}

// Read native returns and record field types for backends that need typed map operations.
func xarT15Infer(x any, stbl any) any {
	h := xarT15Head(x)
	if alEqual(h, "__xar_t15_call") {
		return nth(5, alHead(alTail(x)))
	} else if (alTruthy(xarStrEq2(h, "get", "map-get")) || alTruthy(xarStrEq2(h, "get-or", "map-get-or"))) {
		return xarT15InferField(x, h, stbl)
	} else if (alTruthy(xarStrEq2(h, "put", "map-put")) || alTruthy(xarStrEq2(h, "del", "map-del"))) {
		return xarT15Infer(alHead(alTail(x)), stbl)
	} else if (pairp(x) && symbolp(alHead(x))) {
		return alOr(
			xarInferArgTy(x, stbl),
			func() any {
				return func() any { if alTruthy(stbl) { return alGet(stbl, alCat("__t15_ret_", h)) }; return nil }()
			},
		)
	} else {
		return xarInferArgTy(x, stbl)
	}
}

// Keep known record returns available to later nested field reads.
func xarT15RegisterRecordReturn(f any, rt any, stbl any) any {
	if (alTruthy(rt) && alTruthy(xarT15RecordInfo(rt, nil, stbl))) {
		_, raw, _ := xarSplitFnHdr(alHead(alTail(f)))
		return alPut(stbl, alCat("__t15_ret_", stringDowncase(raw)), rt)
	} else {
		return stbl
	}
}

// Extract a declared variable name from either a bare declaration or shorthand bounds.
// local
func xarT15TpSym(x any) any {
	if pairp(x) {
		return alHead(x)
	} else {
		return x
	}
}

// Keep bound lookup case-insensitive while preserving source AST on reconstruction.
// local
func xarT15BindKey(x any) string {
	return stringDowncase(alStr(x))
}

// Treat dynamic and unparameterized container types as evidence-free, not as bindings.
// local
func xarT15ImpreciseP(x any) bool {
	return ((x == nil) ||
		(symbolp(x) &&
			alTruthy(func() any {
				n := xarT15BindKey(x)
				return alOr(
					xarStrEq2(n, "any", "val"),
					func() any {
						return alOr(
							xarStrEq2(n, "map", "vec"),
							func() any {
								return alOr(xarStrEq2(n, "list", "pvec"), func() any { return alEqual(n, "pair") })
							},
						)
					},
				)
			}())))
}

// Canonicalize only interchangeable primitive spellings, never erase their Alien distinctions.
// local
func xarT15PrimKey(x any) string {
	n := xarT15BindKey(x)
	if alEqual(n, "fixnum") {
		return "i64"
	} else if alEqual(n, "string") {
		return "str"
	} else if alEqual(n, "float") {
		return "f64"
	} else if alEqual(n, "boolean") {
		return "bool"
	} else if alEqual(n, "symbol") {
		return "sym"
	} else {
		return n
	}
}

// Transform record fields while preserving the row tail as syntax.
// local
func xarT15MapRecordItems(xs any, f any) any {
	if ((!pairp(xs)) || alEq(alHead(xs), alSym("&open"))) {
		return xs
	} else {
		return alCons(f(alHead(xs)), xarT15MapRecordItems(alTail(xs), f))
	}
}

// Apply an instance substitution through nested type expressions without replacing constructors.
// local
func xarT15Subst(ty any, bs any) any {
	if symbolp(ty) {
		return alMapGetOr(bs, xarT15BindKey(ty), ty)
	} else if alTruthy(xarT15QuotedP(ty)) {
		return ty
	} else if alTruthy(xarT15RecordP(ty)) {
		return alCons(alHead(ty), xarT15MapRecordItems(
			alTail(ty),
			func(x any) any {
				return xarT15Subst(x, bs)
			},
		))
	} else if pairp(ty) {
		return alCons(func() any { if symbolp(alHead(ty)) { return alHead(ty) }; return xarT15Subst(alHead(ty), bs) }(), xarMapList(
			alTail(ty),
			func(x any) any {
				return xarT15Subst(x, bs)
			},
		))
	} else {
		return ty
	}
}

// Associate equal projections with their declared equality target.
// local
func xarT15Equality(ty any, cs any) any {
	if (!pairp(cs)) {
		return nil
	} else if (alEq(caar(cs), alSym("=")) && alEqual(ty, alHead(alTail(alHead(cs))))) {
		return nth(2, alHead(cs))
	} else {
		return xarT15Equality(ty, alTail(cs))
	}
}

// Normalize aliases and explicit projection equalities before matching shapes.
// local
func xarT15ResolveType(ty any, st any, depth int64) any {
	if ((ty == nil) || (depth >= 16)) {
		return ty
	} else {
		rg := alGet(st, "registry")
		sc := alGet(st, "scope")
		ctx := alGet(st, "imports")
		alias := func() any { if symbolp(ty) { return xarT15Find(rg, "alias/", ty, sc, ctx) }; return nil }()
		eqty := func() any { if pairp(ty) { return xarT15Equality(ty, alGet(st, "where")) }; return nil }()
		projection := func() any { if (pairp(ty) && symbolp(alHead(ty))) { return xarT15Find(rg, "assoc/", alHead(ty), sc, ctx) }; return nil }()
		if alTruthy(xarT12RefineP(ty, alGet(st, "renderer-stbl"), ctx)) {
			return xarT15ResolveType(xarT12RefineBase(ty), st, alWrap((depth + 1)))
		} else if alTruthy(eqty) {
			return xarT15ResolveType(eqty, st, alWrap((depth + 1)))
		} else if alTruthy(alias) {
			return xarT15ResolveType(alias, st, alWrap((depth + 1)))
		} else if (alTruthy(projection) && (!(alHas(st, "match-impl")))) {
			fs := xarT15KnownImpls(projection, st)
			hit := xarT15SelectImpl(fs, alTail(ty), st, nil)
			binding := func() any { if pairp(hit) { return xarT15FindBinding(xarT15Assocs(alHead(hit)), alHead(ty)) }; return nil }()
			if alTruthy(binding) {
				return xarT15ResolveType(xarT15Subst(binding, alHead(alTail(hit))), st, alWrap((depth + 1)))
			} else {
				return ty
			}
		} else if alTruthy(xarT15RecordP(ty)) {
			return alCons(alHead(ty), xarT15MapRecordItems(
				alTail(ty),
				func(x any) any {
					return xarT15ResolveType(x, st, alWrap((depth + 1)))
				},
			))
		} else if (pairp(ty) && (!(alEq(alHead(ty), alSym("quote")))) && alTruthy(xarProperListP(ty))) {
			return alCons(func() any { if symbolp(alHead(ty)) { return alHead(ty) }; return xarT15ResolveType(alHead(ty), st, alWrap((depth + 1))) }(), xarMapList(
				alTail(ty),
				func(x any) any {
					return xarT15ResolveType(x, st, alWrap((depth + 1)))
				},
			))
		} else {
			return ty
		}
	}
}

// Read an associated type's binding from a selected impl.
// local
func xarT15FindBinding(xs any, name any) any {
	if (!pairp(xs)) {
		return nil
	} else if alEqual(xarT15BindKey(alHead(alTail(alHead(xs)))), xarKeyBase(xarT15BindKey(name))) {
		return nth(2, alHead(xs))
	} else {
		return xarT15FindBinding(alTail(xs), name)
	}
}

// True for a quoted singleton symbol type `'circle`: a literal that names no alias or type variable, even when it
// case-folds to an alias name (matching it as a reference recursed through `(type Circle (record (:kind 'circle)))`).
// local
func xarT15QuotedP(x any) bool {
	return (pairp(x) && alEq(alHead(x), alSym("quote")))
}

// Match checked constructor trees; nil is mismatch and a map is successful bindings.
// local
func xarT15Match(p any, actual any, vars any, bs any, st any) any {
	a := xarT15ResolveType(actual, st, 0)
	p_2 := func() any { if (symbolp(p) && (!(alHas(vars, xarT15BindKey(p))))) { return xarT15ResolveType(p, st, 0) }; return p }()
	if (bs == nil) {
		return nil
	} else if (alTruthy(xarT15ImpreciseP(a)) || (p_2 == nil)) {
		return bs
	} else if (alTruthy(xarT15QuotedP(p_2)) || alTruthy(xarT15QuotedP(a))) {
		if alEqual(p_2, a) {
			return bs
		} else {
			return nil
		}
	} else if (symbolp(p_2) && alHas(vars, xarT15BindKey(p_2))) {
		k := xarT15BindKey(p_2)
		old := alGet(bs, k)
		if (old == nil) {
			return alPut(bs, k, a)
		} else {
			return xarT15Match(old, a, map[any]any{}, bs, st)
		}
	} else if (symbolp(p_2) && symbolp(a)) {
		if alEqual(xarT15PrimKey(p_2), xarT15PrimKey(a)) {
			return bs
		} else {
			return nil
		}
	} else if (alTruthy(xarT15RecordP(p_2)) && alTruthy(xarT15RecordP(a))) {
		pi := xarT15RecordInfo(p_2, nil, nil)
		ai := xarT15RecordInfo(a, nil, nil)
		if (alEq(alHead(alTail(pi)), alHead(alTail(ai))) && alEq(nth(3, pi), nth(3, ai))) {
			return xarT15MatchRecordFields(alHead(pi), alHead(ai), vars, bs, st)
		} else {
			return nil
		}
	} else if (pairp(p_2) &&
		alTruthy(xarT15Find(
			alGet(st, "registry"),
			"assoc/",
			alHead(p_2),
			alGet(st, "scope"),
			alGet(st, "imports"),
		))) {
		return bs
	} else if (pairp(p_2) && pairp(a) && alEqual(xarT15Head(p_2), xarT15Head(a))) {
		return xarT15MatchList(alTail(p_2), alTail(a), vars, bs, st)
	} else if alEqual(p_2, a) {
		return bs
	} else {
		return nil
	}
}

// Match record fields canonically while ignoring the erased row and ownership metadata.
// local
func xarT15MatchRecordFields(ps any, as any, vars any, bs any, st any) any {
	if (bs == nil) {
		return nil
	} else if ((ps == nil) && (as == nil)) {
		return bs
	} else if (pairp(ps) &&
		pairp(as) &&
		alEqual(xarT15BindKey(caar(ps)), xarT15BindKey(caar(as))) &&
		alEq(xarT15RecordOptionalP(alHead(ps)), xarT15RecordOptionalP(alHead(as)))) {
		return xarT15MatchRecordFields(
			alTail(ps),
			alTail(as),
			vars,
			xarT15Match(xarT15RecordFieldType(alHead(ps)), xarT15RecordFieldType(alHead(as)), vars, bs, st),
			st,
		)
	} else {
		return nil
	}
}

// Check constructor arity and propagate repeated variable bindings across arguments.
// local
func xarT15MatchList(ps any, as any, vars any, bs any, st any) any {
	if (bs == nil) {
		return nil
	} else if ((ps == nil) && (as == nil)) {
		return bs
	} else if (pairp(ps) && pairp(as)) {
		return xarT15MatchList(
			alTail(ps),
			alTail(as),
			vars,
			xarT15Match(alHead(ps), alHead(as), vars, bs, st),
			st,
		)
	} else {
		return nil
	}
}

// Build the type variable set shared by checked matching and expected-type substitution.
// local
func xarT15BindingSet(tps any) any {
	return xarTparamStrsToSet(xarTparamStrs(tps, nil), map[any]any{})
}

// Use the renderer's prescanned impl records so module imports and external impl sites agree.
// local
func xarT15KnownImpls(key string, st any) any {
	return xarMapList(
		xarTraitImplRecs(key, alGet(st, "renderer-stbl")),
		func(r any) any {
			return alAt(r, 0)
		},
	)
}

// Only one checked impl may be selected for a fully determined tuple.
// local
func xarT15SelectImpl(fs any, tuple any, st any, hit any) any {
	if (!pairp(fs)) {
		return hit
	} else {
		f := alHead(fs)
		ps := xarT15ImplTypes(f)
		vars := xarT15BindingSet(xarImplCons(f))
		bs := xarT15MatchList(
			ps,
			tuple,
			vars,
			map[any]any{},
			alPut(alPut(st, "where", nil), "match-impl", true),
		)
		if (!alTruthy(bs)) {
			return xarT15SelectImpl(alTail(fs), tuple, st, hit)
		} else if alTruthy(hit) {
			return nil
		} else {
			return xarT15SelectImpl(alTail(fs), tuple, st, []any{f, bs})
		}
	}
}

// Assign deterministic witness argument names to actual trait constraints, skipping equalities.
// local
func xarT15ScopeConstraints(xs any, i int64, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if alEq(caar(xs), alSym("=")) {
		return xarT15ScopeConstraints(alTail(xs), i, acc)
	} else {
		return xarT15ScopeConstraints(
			alTail(xs),
			alWrap((i + 1)),
			alCons(alCons(alSym(alCat("__xar_w", alStr(i))), alHead(xs)), acc),
		)
	}
}

// Find a unique scope witness by checking every known tuple position against the constraint.
// local
func xarT15ScopeMatch(xs any, key string, tuple any, st any, hit any) any {
	if (!pairp(xs)) {
		return hit
	} else {
		item := alHead(xs)
		c := alTail(item)
		if (alEqual(xarT15TraitKey(alHead(c), st), key) &&
			alTruthy(xarT15MatchList(alTail(c), tuple, map[any]any{}, map[any]any{}, st))) {
			if alTruthy(hit) {
				return nil
			} else {
				return xarT15ScopeMatch(alTail(xs), key, tuple, st, item)
			}
		} else {
			return xarT15ScopeMatch(alTail(xs), key, tuple, st, hit)
		}
	}
}

// Resolve a selected generic impl's own bound witnesses, with a recursion cap on cyclic bounds.
// local
func xarT15ImplBoundInfo(cs any, bs any, st any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		k := xarT15TraitKey(alHead(c), st)
		tuple := xarMapList(
			alTail(c),
			func(x any) any {
				return xarT15Subst(x, bs)
			},
		)
		info := xarT15CallInfo(k, tuple, nil, st)
		if alTruthy(info) {
			return xarT15ImplBoundInfo(alTail(cs), bs, st, alCons(info, acc))
		} else {
			return xarT15WitnessError(alHead(c), st)
		}
	}
}

// Tell target emitters exactly which dictionary or specialization to name.
// local
func xarT15CallInfo(key string, tuple any, ret any, st any) any {
	rg := alGet(st, "registry")
	tf := alGet(rg, alCat("trait/", key))
	depth := alMapGetOr(st, "bound-depth", 0)
	trait := func() any {
		if alEqual(alGet(st, "lang"), "cpp") {
			return alSym(key)
		} else if pairp(alHead(alTail(tf))) {
			return alHead(alHead(alTail(tf)))
		} else {
			return alHead(alTail(tf))
		}
	}()
	scoped := xarT15ScopeMatch(alGet(st, "dictionaries"), key, tuple, st, nil)
	chosen := func() any { if alTruthy(scoped) { return alTail(alTail(scoped)) }; return tuple }()
	if ((tf == nil) || (depth >= 16)) {
		return nil
	} else if (alTruthy(scoped) && alTruthy(alHead(scoped))) {
		return []any{trait, chosen, chosen, nil, alHead(scoped), ret, nil}
	} else if alTruthy(xarAllP(
		chosen,
		func(a any) any {
			return (!alTruthy(xarT15ImpreciseP(a)))
		},
	)) {
		hit := xarT15SelectImpl(xarT15KnownImpls(key, st), chosen, st, nil)
		if alTruthy(hit) {
			f := alHead(hit)
			bs := alHead(alTail(hit))
			ps := xarImplCons(f)
			inst := xarMapList(
				ps,
				func(p any) any {
					return alGet(bs, xarT15BindKey(xarT15TpSym(p)))
				},
			)
			cs := xarT15ShorthandWhere(ps, nil)
			sub := xarT15ImplBoundInfo(cs, bs, alPut(st, "bound-depth", alWrap((depth + 1))), nil)
			return []any{trait, xarT15ImplTypes(f), chosen, inst, nil, ret, sub}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Preserve a literal keyword AST for record element selection.
// local
func xarT15QuotedKey(x any) any {
	if (pairp(x) &&
		alEq(alHead(x), alSym("quote")) &&
		pairp(alTail(x)) &&
		alTruthy(xarT15KeywordP(alHead(alTail(x))))) {
		return alHead(alTail(x))
	} else {
		return nil
	}
}

// Supply every constructor argument's structural expected type where the syntax determines it.
// local
func xarT15CtorWant(h string, args any, want any, i int64) any {
	want_2 := func() any { if (alTruthy(xarTyOptP(want)) && (!(alEqual(h, "?")))) { return alHead(alTail(want)) }; return want }()
	wh := xarT15Head(want_2)
	if (alEqual(h, "cons") && alEqual(wh, "pair")) {
		return nth(alWrap((i + 1)), want_2)
	} else if (alEqual(h, "cons") && alEqual(wh, "list")) {
		if (i == 0) {
			return alHead(alTail(want_2))
		} else {
			return want_2
		}
	} else if ((alEqual(h, "list") || alEqual(h, "vec") || alEqual(h, "pvec")) &&
		(alEqual(wh, "list") || alEqual(wh, "vec") || alEqual(wh, "pvec"))) {
		return alHead(alTail(want_2))
	} else if ((alEqual(h, "vec") || alEqual(h, "values") || alEqual(h, "tuple")) &&
		(alEqual(wh, "tuple") || alEqual(wh, "values"))) {
		return nth(alWrap((i + 1)), want_2)
	} else if (alEqual(h, "map") && (alMod(i, 2) == 1) && alTruthy(xarT15RecordP(want_2))) {
		k := xarT15QuotedKey(nth(alWrap((i - 1)), args))
		f := func() any { if alTruthy(k) { return xarT15RecordField(xarT15RecordInfo(want_2, nil, nil), k) }; return nil }()
		if alTruthy(f) {
			return xarT15RecordFieldType(f)
		} else {
			return nil
		}
	} else if (alEqual(h, "map") && alEqual(wh, "map")) {
		return nth(alWrap((alMod(i, 2) + 1)), want_2)
	} else if (alEqual(h, "?") && alEqual(wh, "?")) {
		return alHead(alTail(want_2))
	} else {
		return nil
	}
}

// Erase a callee's unbound variables before exposing its parameter type to a nested call.
// local
func xarT15WantSubst(ty any, vars any, bs any) any {
	if symbolp(ty) {
		k := xarT15BindKey(ty)
		if alHas(vars, k) {
			if mapp(bs) {
				return alGet(bs, k)
			} else {
				return nil
			}
		} else {
			return ty
		}
	} else if alTruthy(xarT15RecordP(ty)) {
		return alCons(alHead(ty), xarT15MapRecordItems(
			alTail(ty),
			func(x any) any {
				return xarT15WantSubst(x, vars, bs)
			},
		))
	} else if pairp(ty) {
		return alCons(alHead(ty), xarMapList(
			alTail(ty),
			func(x any) any {
				return xarT15WantSubst(x, vars, bs)
			},
		))
	} else {
		return ty
	}
}

// Walk actual parameters once, checking each against the declared shape as information becomes available.
// local
func xarT15WalkArgs(xs any, fs any, vars any, bs any, st any, whole any, want any, i int64, ea any, ta any) (any, any, any) {
	if (!pairp(xs)) {
		return reverse(ea), reverse(ta), bs
	} else {
		formal := func() any { if pairp(fs) { return alHead(fs) }; return nil }()
		rawWant := func() any { if alTruthy(formal) { return xarT15WantSubst(formal, vars, bs) }; return xarT15CtorWant(xarT15Head(whole), alTail(whole), want, i) }()
		e, ty := xarT15Expr(alHead(xs), rawWant, st)
		bs1 := func() any { if alTruthy(formal) { return xarT15Match(formal, ty, vars, bs, st) }; return bs }()
		bs2 := func() any { if mapp(bs1) { return bs1 }; return bs }()
		return xarT15WalkArgs(
			alTail(xs),
			func() any { if pairp(fs) { return alTail(fs) }; return nil }(),
			vars,
			bs2,
			st,
			whole,
			want,
			alWrap((i + 1)),
			alCons(e, ea),
			alCons(ty, ta),
		)
	}
}

// Expose return-only errors at the renderer boundary instead of guessing from implementation count.
// local
func xarT15WitnessError(method any, st any) any {
	panic(alCat("render: return-only call to ", alStr(method), " needs an explicit witness in ", alGet(st, "lang")))
}

// Rewrite bare associated names in trait signatures into full projections before inference.
// local
func xarT15MethodAssocs(xs any, tps any, prefix any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		a := alHead(alTail(alHead(xs)))
		head := func() any { if alTruthy(prefix) { return alSym(alCat(prefix, "/", alStr(a))) }; return a }()
		return xarT15MethodAssocs(alTail(xs), tps, prefix, alPut(acc, xarT15BindKey(a), alCons(head, tps)))
	}
}

// Resolve T15 methods using argument evidence, then return evidence, then scoped constraints.
// local
func xarT15WalkMethod(x any, info any, tf any, want any, st any) (any, any) {
	key := alHead(info)
	d := alHead(alTail(info))
	tps := xarT15TraitParams(tf)
	prefix := func() any { if alEqual(alGet(st, "lang"), "cpp") { return xarKeyMod(alStr(alHead(x))) }; return nil }()
	vars := xarT15BindingSet(tps)
	as := xarT15MethodAssocs(xarT15Assocs(tf), tps, prefix, map[any]any{})
	r := xarT15Subst(xarT15Return(alTail(alTail(d))), as)
	ps := xarMapList(
		xarT15FormalTypes(alHead(alTail(d))),
		func(p any) any {
			return xarT15Subst(p, as)
		},
	)
	resolvedWant := xarT15ResolveType(want, st, 0)
	wantBase := func() any { if alTruthy(xarTyOptP(resolvedWant)) { return alHead(alTail(resolvedWant)) }; return resolvedWant }()
	expected := func() any { if ((!alTruthy(xarTyOptP(r))) && alTruthy(xarTyOptP(resolvedWant))) { return wantBase }; return resolvedWant }()
	es, _, bs0 := xarT15WalkArgs(alTail(x), ps, vars, map[any]any{}, st, x, nil, 0, nil, nil)
	bs := func() any { if (alTruthy(bs0) && alTruthy(expected)) { return xarT15Match(r, expected, vars, bs0, st) }; return bs0 }()
	tuple := func() any {
		if alTruthy(bs) {
			return xarMapList(
				tps,
				func(p any) any {
					return alGet(bs, xarT15BindKey(p))
				},
			)
		} else {
			return nil
		}
	}()
	hit := func() any { if alTruthy(bs) { return xarT15CallInfo(key, tuple, nil, st) }; return nil }()
	if alTruthy(hit) {
		chosen := nth(2, hit)
		sub := xarT15ZipBindings(tps, chosen, map[any]any{})
		rr := xarT15ResolveType(xarT15Subst(r, sub), st, 0)
		meta := []any{alHead(hit), alHead(alTail(hit)), chosen, nth(3, hit), nth(4, hit), rr, nth(6, hit)}
		return alCons(alSym("__xar_t15_call"), alCons(meta, alCons(alHead(x), es))), rr
	} else {
		return xarT15WitnessError(alHead(x), st)
	}
}

// Pair declaration-order parameters with their determined argument or return types.
// local
func xarT15ZipBindings(ps any, ts any, bs any) any {
	if (pairp(ps) && pairp(ts)) {
		return xarT15ZipBindings(alTail(ps), alTail(ts), alPut(bs, xarT15BindKey(alHead(ps)), alHead(ts)))
	} else {
		return bs
	}
}

// Determine every witness passed to a constrained generic without inventing a fallback.
// local
func xarT15GenericWitnesses(cs any, vars any, bs any, st any, fn any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else if alEq(caar(cs), alSym("=")) {
		return xarT15GenericWitnesses(alTail(cs), vars, bs, st, fn, acc)
	} else {
		c := alHead(cs)
		key := xarT15TraitKey(alHead(c), st)
		tuple := xarMapList(
			alTail(c),
			func(v any) any {
				return xarT15WantSubst(v, vars, bs)
			},
		)
		hit := xarT15CallInfo(key, tuple, nil, st)
		if alTruthy(hit) {
			return xarT15GenericWitnesses(alTail(cs), vars, bs, st, fn, alCons(hit, acc))
		} else {
			return xarT15WitnessError(fn, st)
		}
	}
}

// Locate the owning trait key behind a local or qualified constraint head.
// local
func xarT15TraitKey(x any, st any) string {
	return xarT15ImportKey(alGet(st, "registry"), "trait/", x, alGet(st, "scope"), alGet(st, "imports"))
}

// Classify backends which materialize runtime dictionary parameters on generic declarations.
// local
func xarT15DictionaryTargetP(lang string) bool {
	return (!(alTruthy(xarStrEq2(lang, "rust", "cpp"))))
}

// Infer structural values and primitive operations not covered by the old local type inferencer.
// local
func xarT15ApplicationResult(x any, tys any, want any, st any) any {
	h := xarT15Head(x)
	cty := alHead(tys)
	ch := xarT15Head(cty)
	ctype := xarT15ResolveType(cty, st, 0)
	if alEqual(h, "cons") {
		if alEqual(xarT15Head(want), "list") {
			return want
		} else if (alTruthy(alHead(tys)) && alTruthy(alHead(alTail(tys)))) {
			return []any{alSym("pair"), alHead(tys), alHead(alTail(tys))}
		} else {
			return nil
		}
	} else if alEqual(h, "values") {
		return alCons(alSym("values"), tys)
	} else if ((alEqual(h, "list") || alEqual(h, "vec") || alEqual(h, "pvec")) &&
		alTruthy(alHead(tys)) &&
		alTruthy(xarAllP(
			alTail(tys),
			func(ty any) any {
				return alEqual(ty, alHead(tys))
			},
		))) {
		return []any{alSym(h), alHead(tys)}
	} else if (alEqual(h, "car") && alEqual(ch, "pair")) {
		return alHead(alTail(cty))
	} else if (alEqual(h, "cdr") && alEqual(ch, "pair")) {
		return nth(2, cty)
	} else if (alEqual(h, "has") || alEqual(h, "map-has") || alEqual(h, "mapp")) {
		return alSym("bool")
	} else if (alEqual(h, "number-to-string") || alEqual(h, "str")) {
		return alSym("str")
	} else if ((alEqual(h, "get") || alEqual(h, "map-get") || alEqual(h, "get-or") || alEqual(h, "map-get-or")) &&
		alTruthy(xarT15RecordP(ctype))) {
		info := xarT15RecordInfo(ctype, nil, nil)
		k := xarT15QuotedKey(nth(2, x))
		f := func() any { if alTruthy(k) { return xarT15RecordField(info, k) }; return nil }()
		if alTruthy(f) {
			rt := xarT15RecordFieldType(f)
			read := xarStrEq2(h, "get", "map-get")
			fallback := nth(3, x)
			dt := nth(2, tys)
			if (alTruthy(xarT15RecordOptionalP(f)) &&
				(!alTruthy(xarTyOptP(rt))) &&
				(alTruthy(read) || alTruthy(xarTyNilMemberP(fallback)))) {
				return []any{alSym("?"), rt}
			} else if ((!alTruthy(read)) &&
				alTruthy(xarT15RecordOptionalP(f)) &&
				alTruthy(dt) &&
				(!(alEqual(dt, rt)))) {
				return []any{alSym("or"), rt, dt}
			} else {
				return rt
			}
		} else {
			return nil
		}
	} else if (alEqual(h, "map") && alTruthy(xarT15RecordP(want))) {
		return want
	} else {
		return xarT15Infer(x, st)
	}
}

// Materialize owned string literals before native deduction would infer a borrowed string type.
// local
func xarT15OwnedArgs(es any, formals any, vars any, bs any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else {
		e := alHead(es)
		formal := func() any { if pairp(formals) { return alHead(formals) }; return nil }()
		ty := xarT15WantSubst(formal, vars, bs)
		return xarT15OwnedArgs(
			alTail(es),
			func() any { if pairp(formals) { return alTail(formals) }; return nil }(),
			vars,
			bs,
			alCons(func() any { if (stringp(e) && symbolp(ty) && alEqual(xarT15PrimKey(ty), "str")) { return []any{alSym("str"), e} }; return e }(), acc),
		)
	}
}

// Keep an owned Rust value available when a later constructor argument also references it.
// local
func xarT15RustCloneConstructor(x any, args any, st any) any {
	a := alHead(args)
	if (alEqual(alGet(st, "lang"), "rust") &&
		alEqual(xarT15Head(x), "cons") &&
		symbolp(a) &&
		alTruthy(xarT15RustNeedsCloneP(a, alHead(alTail(args)), st))) {
		return alCons(alSym("cons"), alCons([]any{alSym("__xar_t15_clone"), a}, alTail(args)))
	} else {
		return alCons(alHead(x), args)
	}
}

// Clone only a generic receiver whose Rust where clause supplies Clone.
// local
func xarT15RustNeedsCloneP(x any, later any, st any) bool {
	ty := xarInferArgTy(x, st)
	return (alTruthy(ty) &&
		pairp(later) &&
		alEqual(xarT15Head(later), "__xar_t15_call") &&
		alTruthy(member(x, alTail(alTail(alTail(later))))) &&
		alTruthy(xarT15RustTypeBoundedP(ty, alGet(st, "where"))))
}

// Look for the receiver type in an explicit trait constraint rather than in an equality.
// local
func xarT15RustTypeBoundedP(ty any, cs any) bool {
	if (!pairp(cs)) {
		return nil
	} else {
		return (((!(alEq(caar(cs), alSym("=")))) && alEqual(ty, alHead(alTail(alHead(cs))))) ||
			alTruthy(xarT15RustTypeBoundedP(ty, alTail(cs))))
	}
}

// Rewrite ordinary calls with instantiated argument expectations and optional witness arguments.
// local
func xarT15WalkCall(x any, sig any, want any, st any) (any, any) {
	hdr := alHead(sig)
	decl := nth(2, sig)
	vars := xarT15BindingSet(xarT15HeaderParams(hdr))
	needed := xarT15ResolveType(want, st, 0)
	constraints := xarT15Where(hdr)
	bs0 := alOr(
		func() any { if (alTruthy(decl) && alTruthy(needed)) { return xarT15Match(decl, needed, vars, map[any]any{}, st) }; return nil }(),
		func() any {
			return map[any]any{}
		},
	)
	es, tys, bs := xarT15WalkArgs(alTail(x), alHead(alTail(sig)), vars, bs0, st, x, needed, 0, nil, nil)
	native := alAnd(constraints, func() any { return xarStrEq2(alGet(st, "lang"), "rust", "cpp") })
	es1 := func() any { if alTruthy(native) { return xarT15OwnedArgs(es, alHead(alTail(sig)), vars, alOr(bs, func() any { return bs0 }), nil) }; return es }()
	e := xarT15RustCloneConstructor(x, es1, st)
	rt := func() any { if alTruthy(decl) { return xarT15ResolveType(xarT15Subst(decl, alOr(bs, func() any { return bs0 })), st, 0) }; return xarT15ApplicationResult(e, tys, needed, st) }()
	if (alTruthy(constraints) && alTruthy(xarT15DictionaryTargetP(alGet(st, "lang")))) {
		info := xarT15GenericWitnesses(
			constraints,
			vars,
			alOr(bs, func() any { return bs0 }),
			st,
			alHead(x),
			nil,
		)
		return func() any { if alTruthy(info) { return alCons(alSym("__xar_t15_generic"), alCons(alHead(x), alCons(info, es))) }; return e }(), rt
	} else {
		return e, rt
	}
}

// Rewrite a sequence with an expected type only at its tail position.
// local
func xarT15WalkBody(xs any, want any, st any, acc any) any {
	if (!pairp(xs)) {
		return alValues(reverse(acc), nil)
	} else if (alTail(xs) == nil) {
		e, ty := xarT15Expr(alHead(xs), want, st)
		return alValues(reverse(alCons(e, acc)), ty)
	} else {
		e, _ := xarT15Expr(alHead(xs), nil, st)
		return xarT15WalkBody(alTail(xs), want, st, alCons(e, acc))
	}
}

// Record a new binder even when its annotation and inferred type are unknown.
// local
func xarT15Var(st any, name any, ty any) any {
	vt := alMapGetOr(st, "__cur_var_tys", map[any]any{})
	return alPut(st, "__cur_var_tys", alPut(vt, xarT15BindKey(name), ty))
}

// Type a parallel or sequential set of let initializers and preserve their original binder syntax.
// local
func xarT15WalkLet(xs any, outer any, inner any, star any, acc any) (any, any) {
	if (!pairp(xs)) {
		return reverse(acc), inner
	} else {
		b := alHead(xs)
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xarT15WalkLet(alTail(xs), outer, inner, star, alCons(b, acc))
		} else {
			nm, _, ty := xarSplitLetLhs(alHead(b))
			e, inferred := xarT15Expr(
	alHead(alTail(b)),
	ty,
	func() any { if alTruthy(star) { return inner }; return outer }(),
)
			return xarT15WalkLet(
				alTail(xs),
				outer,
				xarT15Var(inner, nm, alOr(ty, func() any { return inferred })),
				star,
				alCons([]any{alHead(b), e}, acc),
			)
		}
	}
}

// Project bind annotations onto the producer's result tuple without mistaking binders for expressions.
// local
func xarT15BindVars(vs any, tys any, st any) any {
	if (!pairp(vs)) {
		return st
	} else {
		nm, _, ty := xarSplitLetLhs(alHead(vs))
		return xarT15BindVars(
			alTail(vs),
			func() any { if pairp(tys) { return alTail(tys) }; return nil }(),
			xarT15Var(st, nm, alOr(ty, func() any { return alHead(tys) })),
		)
	}
}

// Keep branch patterns and case keys data while typing their body results (shadowing match pattern binders).
// local
func xarT15WalkClauses(xs any, want any, st any, mode string, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		c := alHead(xs)
		if (!pairp(c)) {
			return xarT15WalkClauses(alTail(xs), want, st, mode, alCons(c, acc))
		} else {
			hd, _ := func() any { if alEqual(mode, "cond") { return xarT15Expr(alHead(c), nil, st) }; return alValues(alHead(c), nil) }()
			bst := func() any { if alEqual(mode, "match") { return xarT15MatchPatSt(hd, st) }; return st }()
			body, _ := xarT15WalkBody(alTail(c), want, bst, nil)
			return xarT15WalkClauses(alTail(xs), want, st, mode, alCons(alCons(hd, body), acc))
		}
	}
}

// Check lexical binding before using a global function or method with the same name.
// local
func xarT15ShadowedP(x any, st any) bool {
	return alHas(alMapGetOr(st, "__cur_var_tys", map[any]any{}), xarT15BindKey(x))
}

// Walk a typed lambda tail under its own parameters and return annotation.
// local
func xarT15Lambda(x any, st any) (any, any) {
	ps := alHead(alTail(x))
	rest := alTail(alTail(x))
	r := xarT15Return(rest)
	bs := func() any { if alTruthy(r) { return alTail(alTail(rest)) }; return rest }()
	es, rt := xarT15WalkBody(bs, r, xarStblWithParamTys(st, ps), nil)
	return alCons(alHead(x), alCons(ps, func() any { if alTruthy(r) { return alCons(alSym("->"), alCons(r, es)) }; return es }())), []any{alSym("fn"), xarT15FormalTypes(ps), alOr(r, func() any { return rt })}
}

// Carry constructor and lexical expected types without letting them leak to unrelated expressions.
// local
func xarT15Expr(x any, want any, st any) any {
	h := xarT15Head(x)
	if ((!pairp(x)) || alTruthy(xarStrEq2(h, "quote", "quasiquote"))) {
		return alValues(x, xarT15Infer(x, st))
	} else if (!alTruthy(xarProperListP(x))) {
		return alValues(x, nil)
	} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
		bs, inner := xarT15WalkLet(alHead(alTail(x)), st, st, alEqual(h, "let*"), nil)
		es, ty := xarT15WalkBody(alTail(alTail(x)), want, inner, nil)
		return alValues(alCons(alHead(x), alCons(bs, es)), ty)
	} else if (alEqual(h, "bind") || alEqual(h, "mv-let")) {
		vs := alHead(alTail(x))
		ts := xarMapList(
			vs,
			func(v any) any {
				_, _, ty := xarSplitLetLhs(v)
				return ty
			},
		)
		wt := func() any { if (pairp(ts) && (alTail(ts) == nil)) { return alHead(ts) }; return alCons(alSym("values"), ts) }()
		producer, pt := xarT15Expr(nth(2, x), wt, st)
		inner := xarT15BindVars(
			vs,
			func() any { if alEqual(xarT15Head(pt), "values") { return alTail(pt) }; return []any{pt} }(),
			st,
		)
		es, ty := xarT15WalkBody(alTail(alTail(alTail(x))), want, inner, nil)
		return alValues(alCons(alHead(x), alCons(vs, alCons(producer, es))), ty)
	} else if alTruthy(xarStrEq2(h, "lambda", "fn")) {
		return xarT15Lambda(x, st)
	} else if alEqual(h, "progn") {
		es, ty := xarT15WalkBody(alTail(x), want, st, nil)
		return alValues(alCons(alHead(x), es), ty)
	} else if alEqual(h, "if") {
		c, _ := xarT15Expr(alHead(alTail(x)), nil, st)
		es, ty := xarT15WalkBranches(alTail(alTail(x)), want, st, nil, nil)
		return alValues(alCons(alHead(x), alCons(c, es)), ty)
	} else if alEqual(h, "cond") {
		return alValues(alCons(alHead(x), xarT15WalkClauses(alTail(x), want, st, h, nil)), want)
	} else if (alEqual(h, "case") || alEqual(h, "match")) {
		e, _ := xarT15Expr(alHead(alTail(x)), nil, st)
		return alValues(alCons(alHead(x), alCons(e, xarT15WalkClauses(alTail(alTail(x)), want, st, h, nil))), want)
	} else if alTruthy(xarT18bDynFormP(h)) {
		return xarT18bWalkT15Dyn(
			x,
			func(e any) any {
				e2, _ := xarT15Expr(e, nil, st)
				return e2
			},
		)
	} else {
		return xarT15OrdinaryExpr(x, want, st)
	}
}

// Carry the same expected result into both branch values.
// local
func xarT15WalkBranches(xs any, want any, st any, acc any, ty any) (any, any) {
	if (!pairp(xs)) {
		return reverse(acc), alOr(want, func() any { return ty })
	} else {
		e, it := xarT15Expr(alHead(xs), want, st)
		return xarT15WalkBranches(
			alTail(xs),
			want,
			st,
			alCons(e, acc),
			func() any { if ((acc == nil) || alEqual(ty, it)) { return it }; return nil }(),
		)
	}
}

// Apply trait resolution only to a known unshadowed method of a Wave-T15 declaration.
// local
func xarT15OrdinaryExpr(x any, want any, st any) any {
	rg := alGet(st, "registry")
	scope := alGet(st, "scope")
	fn := alHead(x)
	free := (symbolp(fn) && (!(alTruthy(xarT15ShadowedP(fn, st)))))
	mi := func() any { if alTruthy(free) { return xarT15Find(rg, "method/", fn, scope, alGet(st, "imports")) }; return nil }()
	tf := func() any { if alTruthy(mi) { return alGet(rg, alCat("trait/", alHead(mi))) }; return nil }()
	fs := func() any { if alTruthy(free) { return xarT15Find(rg, "sig/", fn, scope, alGet(st, "imports")) }; return nil }()
	if (alTruthy(mi) && alTruthy(xarT15TraitP(tf))) {
		return xarT15WalkMethod(x, mi, tf, want, st)
	} else {
		return xarT15WalkCall(x, fs, want, st)
	}
}

// Keep the legacy path unchanged unless this file actually contains T15 syntax.
// local
func xarT15ActiveP(todo any) bool {
	if (!pairp(todo)) {
		return nil
	} else {
		x := alHead(todo)
		h := xarT15Head(x)
		if (alEqual(h, "quote") || alEqual(h, "quasiquote")) {
			return xarT15ActiveP(alTail(todo))
		} else if (alTruthy(xarT15RecordP(x)) ||
			alTruthy(xarT15TraitP(x)) ||
			(pairp(x) && alTruthy(xarT15DefHeadP(alHead(x))) && alTruthy(xarT15Where(alHead(alTail(x)))))) {
			return true
		} else if pairp(x) {
			return xarT15ActiveP(xarPushListRev(x, alTail(todo)))
		} else {
			return xarT15ActiveP(alTail(todo))
		}
	}
}

// Apply a trait impl's bare associated-type aliases to annotated parameter types.
// local
func xarT15AnnotateParams(ps any, aliases any) any {
	return xarMapList(
		ps,
		func(p any) any {
			if (pairp(p) && pairp(alTail(p))) {
				return alCons(alHead(p), alCons(xarT15Subst(alHead(alTail(p)), aliases), alTail(alTail(p))))
			} else {
				return p
			}
		},
	)
}

// Index bare associated members within one impl without changing the declaration's bindings.
// local
func xarT15AssocAliases(ds any, out any) any {
	if (!pairp(ds)) {
		return out
	} else {
		d := alHead(ds)
		return xarT15AssocAliases(alTail(ds), alPut(out, xarT15BindKey(alHead(alTail(d))), nth(2, d)))
	}
}

// Read explicit or shorthand constraints on a parameterized impl's own variables.
// local
func xarT15ShorthandWhere(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xarT15ShorthandWhere(
			alTail(ps),
			func() any {
				if pairp(p) {
					return xarRevAppend(
						xarMapList(
							alTail(p),
							func(tr any) any {
								return []any{tr, alHead(p)}
							},
						),
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collect concrete self and supertrait tuples available inside an impl/default copy.
// local
func xarT15ImplScope(f any, tf any) any {
	if (!alTruthy(xarT15TraitP(tf))) {
		return nil
	} else {
		ps := xarT15TraitParams(tf)
		ts := xarT15ImplTypes(f)
		bs := xarT15ZipBindings(ps, ts, map[any]any{})
		sup := xarTraitSupers(tf)
		return alCons(alCons(nil, alCons(xarT15ImplTrait(f), ts)), xarMapList(
			sup,
			func(s any) any {
				return alCons(nil, xarT15Subst(s, bs))
			},
		))
	}
}

// Rewrite definition tails with typed parameters, declared constraints and the annotated result.
// local
func xarT15WalkDef(f any, st any, aliases any, extra any) any {
	hdr := alHead(alTail(f))
	ps := xarT15AnnotateParams(nth(2, f), aliases)
	rest := alTail(alTail(alTail(f)))
	rt := xarT15Return(rest)
	r := xarT15Subst(rt, aliases)
	rawCs := xarT15Where(hdr)
	cs := xarAppendFast(rawCs, extra)
	local := xarStblWithParamTys(
		alPut(alPut(st, "where", cs), "dictionaries", xarAppendFast(xarT15ScopeConstraints(rawCs, 0, nil), alGet(st, "impl-scope"))),
		ps,
	)
	r2 := xarT15ResolveType(r, local, 0)
	xs := func() any { if alTruthy(rt) { return alTail(alTail(rest)) }; return rest }()
	hd := xarT15EraseRowHeader(hdr, alCons(r, xarT15FormalTypes(ps)))
	es, _ := xarT15WalkBody(xs, r2, local, nil)
	return alCons(alHead(f), alCons(hd, alCons(ps, func() any { if alTruthy(rt) { return alCons(alSym("->"), alCons(r, es)) }; return es }())))
}

// Specialize omitted default definitions against the concrete impl tuple before resolving their calls.
// local
func xarT15FillDefaults(f any, tf any) any {
	ms := xarMapList(
		xarImplMembers(f),
		func(d any) any {
			return stringDowncase(xarImplMemberName(d))
		},
	)
	sub := xarT15ZipBindings(xarT15TraitParams(tf), xarT15ImplTypes(f), map[any]any{})
	ds := xarFilter(
		xarTraitDefaults(tf),
		func(d any) any {
			return (!(alTruthy(xarStrInListP(xarT15BindKey(alHead(alTail(d))), ms))))
		},
	)
	return xarAppendFast(
		f,
		xarMapList(
			ds,
			func(d any) any {
				return xarT15SubstDefault(d, sub)
			},
		),
	)
}

// Bind type positions in a copied default without replacing unrelated variable references.
// local
func xarT15SubstDefault(d any, sub any) any {
	ps := xarT15AnnotateParams(nth(2, d), sub)
	rest := alTail(alTail(alTail(d)))
	r := xarT15Return(rest)
	return alCons(alHead(d), alCons(alHead(alTail(d)), alCons(ps, func() any { if alTruthy(r) { return alCons(alSym("->"), alCons(xarT15Subst(r, sub), alTail(alTail(rest)))) }; return rest }())))
}

// Keep T15 impl grammar intact, while making method bodies and missing defaults concrete enough to render.
// local
func xarT15WalkImpl(f any, st any) any {
	key := xarT15TraitKey(xarT15ImplTrait(f), st)
	tf := alGet(alGet(st, "registry"), alCat("trait/", key))
	full := func() any { if alTruthy(xarT15TraitP(tf)) { return xarT15FillDefaults(f, tf) }; return f }()
	aliases := xarT15AssocAliases(xarT15Assocs(f), map[any]any{})
	extra := xarT15ShorthandWhere(xarImplCons(f), nil)
	inner := alPut(st, "impl-scope", xarT15ImplScope(f, tf))
	return alCons(alHead(full), alCons(alHead(alTail(full)), xarMapList(
		alTail(alTail(full)),
		func(d any) any {
			if (pairp(d) && alTruthy(xarT15DefHeadP(alHead(d))) && pairp(alTail(alTail(d)))) {
				return xarT15WalkDef(d, inner, aliases, extra)
			} else {
				return d
			}
		},
	)))
}

// Erase row binders on data/type declaration headers while keeping full record shape annotations.
// local
func xarT15WalkTypeDecl(f any) any {
	return alCons(alHead(f), alCons(xarT15EraseRowHeader(alHead(alTail(f)), alTail(alTail(f))), alTail(alTail(f))))
}

// Rewrite one top-level form without mixing a module's imports into its parent scope.
// local
func xarT15WalkForm(f any, st any) any {
	h := xarT15Head(f)
	if (alEqual(h, "module") && symbolp(alHead(alTail(f)))) {
		scope := xarT15Key(alGet(st, "scope"), alHead(alTail(f)))
		inner := alPut(alPut(st, "scope", scope), "imports", xarModCtxEmpty(scope))
		return alCons(alHead(f), alCons(alHead(alTail(f)), xarT15WalkForms(alTail(alTail(f)), inner, nil)))
	} else if (pairp(f) &&
		alTruthy(xarT15DefHeadP(alHead(f))) &&
		pairp(alTail(alTail(f))) &&
		alTruthy(xarFnHdrP(alHead(alTail(f))))) {
		return xarT15WalkDef(f, st, map[any]any{}, nil)
	} else if alTruthy(xarImplFormP(f)) {
		return xarT15WalkImpl(f, st)
	} else if (alTruthy(xarStrEq2(h, "struct", "defstruct")) ||
		alTruthy(xarStrEq2(h, "data", "deftype")) ||
		alEqual(h, "type")) {
		return xarT15WalkTypeDecl(f)
	} else if (alTruthy(xarTraitFormP(f)) ||
		alEqual(h, "export") ||
		alEqual(h, "newtype") ||
		alEqual(h, "defmacro") ||
		alTruthy(xarStrEq2(h, "defextern", "defvar"))) {
		return f
	} else {
		e, _ := xarT15Expr(f, nil, st)
		return e
	}
}

// Thread source-order imports while retaining declaration and docblock positions.
// local
func xarT15WalkForms(forms any, st any, acc any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if alEqual(xarT15Head(f), "import") {
			return xarT15WalkForms(
				alTail(forms),
				alPut(st, "imports", xarModCtxApplyImport(alGet(st, "imports"), f, alGet(st, "renderer-stbl"))),
				alCons(f, acc),
			)
		} else {
			return xarT15WalkForms(alTail(forms), st, alCons(xarT15WalkForm(f, st), acc))
		}
	}
}

// Compute language-sensitive signatures for native impls that lack explicit witness namespaces.
// local
func xarT15ErasedType(ty any, vars any, st any) string {
	resolved := xarT15ResolveType(ty, st, 0)
	lang := alGet(st, "lang")
	r := xarT15TypeIn(resolved, lang, map[any]any{}, nil, xarStblWithTpset(map[any]any{}, vars), vars)
	return xarStripBlkCmts(r)
}

// Detect erasure in the namespace the backend actually emits; named witnesses keep tuple distinctions.
// local
func xarT15ErasedImplKey(rec any, owner string, st any) string {
	f := xarImplRecForm(rec)
	lang := alGet(st, "lang")
	ts := xarT15ImplTypes(f)
	stem := xarT15WitnessRaw(owner, ts)
	if alEqual(lang, "cpp") {
		return xarCppErasedT15ImplKey(rec, owner, st)
	} else if alEqual(lang, "rust") {
		vars := xarT15BindingSet(xarImplCons(f))
		return alCat(owner, "/", stringJoin(
			xarMapList(
				ts,
				func(ty any) any {
					return xarT15ErasedType(ty, vars, st)
				},
			),
			",",
		))
	} else if (alEqual(lang, "go") || alEqual(lang, "kotlin")) {
		return xarNameNorm(stem)
	} else {
		return stringDowncase(stem)
	}
}

// Describe both source tuples when a target declaration would overwrite or duplicate another.
// local
func xarT15ErasureError(f any, other any, owner string, st any) any {
	panic(alCat("render: impls ", alStr(xarT15ImplTrait(other)), " ", formatSexp(xarT15ImplTypes(other)), " and ", alStr(xarT15ImplTrait(f)), " ", formatSexp(xarT15ImplTypes(f)), " collide after erasure in ", alGet(st, "lang")))
}

// Reject helper-name collisions before Python or Erlang can bind two methods to the same body.
// local
func xarT15CheckMethodNames(ds any, f any, owner string, st any, seen any) any {
	lang := alGet(st, "lang")
	if (pairp(ds) && alEqual(lang, "py")) {
		raw := xarImplMemberName(alHead(ds))
		n := xarSanitizeIdentBase(raw, "py", map[any]any{})
		previous := alGet(seen, n)
		if alTruthy(previous) {
			panic(alCat("render: impls ", owner, " ", formatSexp(xarT15ImplTypes(f)), ": helpers ", previous, " and ", raw, " collide after erasure in ", lang))
		} else {
			return xarT15CheckMethodNames(alTail(ds), f, owner, st, alPut(seen, n, raw))
		}
	} else {
		return seen
	}
}

// Reject duplicate erased declarations before emitting code that cannot be compiled.
// local
func xarT15CheckImpls(fs any, owner string, st any, seen any) any {
	if (!pairp(fs)) {
		return seen
	} else {
		f := xarImplRecForm(alHead(fs))
		k := xarT15ErasedImplKey(alHead(fs), owner, st)
		old := alGet(seen, k)
		if alTruthy(old) {
			return xarT15ErasureError(f, old, owner, st)
		} else {
			checked := xarT15CheckMethodNames(xarImplMembers(f), f, owner, st, map[any]any{})
			next := func() any { if alTruthy(checked) { return alPut(seen, k, f) }; return seen }()
			return xarT15CheckImpls(
				alTail(fs),
				owner,
				st,
				func() any { if alEqual(alGet(st, "lang"), "cpp") { return xarCppCheckT15Labels(f, owner, st, next) }; return next }(),
			)
		}
	}
}

// Check T15 impl declarations by canonical owner while preserving legacy unary behavior.
// local
func xarT15CheckErasure(ks any, st any, seen any) any {
	if (!pairp(ks)) {
		return seen
	} else {
		k := alHead(ks)
		rg := alGet(st, "registry")
		if alTruthy(stringEqAt(k, 0, "trait/")) {
			owner := alSub(k, 6, alLen(k))
			tf := alGet(rg, k)
			fs := xarTraitImplRecs(owner, alGet(st, "renderer-stbl"))
			ownerSt := alPut(st, "scope", alOr(xarKeyMod(owner), func() any { return "" }))
			return xarT15CheckErasure(
				alTail(ks),
				st,
				func() any { if alTruthy(xarT15TraitP(tf)) { return xarT15CheckImpls(fs, owner, ownerSt, seen) }; return seen }(),
			)
		} else {
			return xarT15CheckErasure(alTail(ks), st, seen)
		}
	}
}

// Resolve T15-only calls before language output; compact is intentionally not lowered.
func xarT15Prepare(forms any, lang string) any {
	if (alEqual(lang, "compact") || (!alTruthy(xarT15ActiveP(forms)))) {
		return forms
	} else {
		rg := xarT15Index(forms, "", map[any]any{})
		stbl := alAt(xarPrescanWithCases(forms, map[any]any{}), 7)
		st := alPut(alPut(alPut(alPut(alPut(map[any]any{}, "scope", ""), "registry", rg), "lang", lang), "renderer-stbl", stbl), "imports", xarModCtxEmpty(nil))
		checked := xarT15CheckErasure(mapKeys(rg), st, map[any]any{})
		if alTruthy(checked) {
			return xarT15WalkForms(forms, st, nil)
		} else {
			return forms
		}
	}
}

// Collect `(= proj rhs)` equality constraints from a `:where` list into a `projection-param -> rhs` map.
func xarT15NatEqMap(cs any, acc any) any {
	if (!pairp(cs)) {
		return acc
	} else if (pairp(alHead(cs)) &&
		alEq(alHead(alHead(cs)), alSym("=")) &&
		pairp(alTail(alHead(cs))) &&
		pairp(alTail(alTail(alHead(cs)))) &&
		pairp(alHead(alTail(alHead(cs))))) {
		return xarT15NatEqMap(
			alTail(cs),
			alPut(acc, xarT15ProjectionParam(alHead(alTail(alHead(cs)))), nth(2, alHead(cs))),
		)
	} else {
		return xarT15NatEqMap(alTail(cs), acc)
	}
}

// Keep only trait constraints from a `:where` list, dropping `(= ...)` equality constraints.
func xarT15NatNonEqWhere(cs any) any {
	return xarFilter(
		cs,
		func(c any) any {
			return (pairp(c) && (!(alEq(alHead(c), alSym("=")))))
		},
	)
}

// Resolve a trait symbol in `env`/`stbl` and return its raw trait form, or `nil` when absent.
func xarT15NatTraitForm(traitSym any, env any, stbl any) any {
	if ((stbl == nil) || (traitSym == nil)) {
		return nil
	} else {
		tkey := xarResolveTraitKeyEnv(alStr(traitSym), env, stbl)
		return xarTraitFormOf(tkey, stbl)
	}
}

// Return the raw associated-type name symbols declared in a trait or impl form in source order.
func xarT15NatTraitAssocNames(tf any) any {
	if (tf == nil) {
		return nil
	} else {
		return xarMapList(
			xarT15Assocs(tf),
			func(a any) any {
				return alHead(alTail(a))
			},
		)
	}
}

// Look up the RHS type bound to associated type `assoc-raw` in `impl-form`, or `nil` if unbound.
func xarT15NatImplAssocBinding(implForm any, assocRaw any) any {
	want := stringDowncase(alStr(assocRaw))
	return xarT15NatFindAssocLoop(xarT15Assocs(implForm), want)
}

// Tail-recursive search over raw `(:type Name T)` impl entries.
// local
func xarT15NatFindAssocLoop(as any, want string) any {
	if (!pairp(as)) {
		return nil
	} else if (pairp(alHead(as)) &&
		pairp(alTail(alHead(as))) &&
		pairp(alTail(alTail(alHead(as)))) &&
		alEqual(stringDowncase(alStr(alHead(alTail(alHead(as))))), want)) {
		return nth(2, alHead(as))
	} else {
		return xarT15NatFindAssocLoop(alTail(as), want)
	}
}

// Extract lowercased generic variable names declared on a parameterized impl in declaration order.
func xarT15NatImplConsVars(f any) any {
	return xarMapList(
		xarImplCons(f),
		func(c any) any {
			return stringDowncase(alStr(func() any { if pairp(c) { return alHead(c) }; return c }()))
		},
	)
}

// Extract shorthand trait constraints `((Show a) ...)` from a parameterized impl's variable header.
func xarT15NatImplConsWhere(f any) any {
	return xarT15NatConsWhereLoop(xarImplCons(f), nil)
}

// Tail-recursive collector expanding `(a Show Eq)` impl headers into `((Show a) (Eq a))`.
// local
func xarT15NatConsWhereLoop(cs any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		return xarT15NatConsWhereLoop(
			alTail(cs),
			func() any {
				if (pairp(c) && pairp(alTail(c))) {
					return xarRevAppend(
						xarMapList(
							alTail(c),
							func(tr any) any {
								return []any{tr, alHead(c)}
							},
						),
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Label one impl target position by its head identifier for witness and Erlang helper naming.
func xarT15NatPatternLabel(ty any) string {
	return xarLabelIdent(stringDowncase(alStr(func() any { if pairp(ty) { return alHead(ty) }; return ty }())))
}

// Pair lowercased variable names with replacement type ASTs into a substitution map.
func xarT15NatZipSubst(vars any, vals any, acc any) any {
	if (pairp(vars) && pairp(vals)) {
		return xarT15NatZipSubst(
			alTail(vars),
			alTail(vals),
			alPut(acc, stringDowncase(alStr(alHead(vars))), alHead(vals)),
		)
	} else {
		return acc
	}
}

// Substitute lowercased type variable symbols throughout a raw Alien type expression.
func xarT15NatSubstTy(ty any, bs any) any {
	if (bs == nil) {
		return ty
	} else if symbolp(ty) {
		return alMapGetOr(bs, stringDowncase(alStr(ty)), ty)
	} else if pairp(ty) {
		return alCons(func() any { if symbolp(alHead(ty)) { return alHead(ty) }; return xarT15NatSubstTy(alHead(ty), bs) }(), xarMapList(
			alTail(ty),
			func(x any) any {
				return xarT15NatSubstTy(x, bs)
			},
		))
	} else {
		return ty
	}
}

// Locate the impl form matching `(trait, patterns)` in `stbl`, or `nil` when not declared locally.
func xarT15NatFindImplFor(trait any, patterns any, env any, stbl any) any {
	if ((stbl == nil) || (trait == nil)) {
		return nil
	} else {
		tkey := xarResolveTraitKeyEnv(alStr(trait), env, stbl)
		want := stringDowncase(xarT15WitnessRaw(trait, patterns))
		return xarT15NatFindImplLoop(xarTraitImpls(tkey, stbl), trait, want)
	}
}

// Tail-recursive search over a trait's impl forms by canonical witness stem.
// local
func xarT15NatFindImplLoop(impls any, trait any, want string) any {
	if (!pairp(impls)) {
		return nil
	} else if alEqual(stringDowncase(xarT15WitnessRaw(trait, xarT15ImplTypes(alHead(impls)))), want) {
		return alHead(impls)
	} else {
		return xarT15NatFindImplLoop(alTail(impls), trait, want)
	}
}

// Check whether an AST expression is a quoted keyword literal `':k` and return its symbol, else `nil`.
func xarT15NatQuotedKw(x any) any {
	if (pairp(x) &&
		alEq(alHead(x), alSym("quote")) &&
		pairp(alTail(x)) &&
		symbolp(alHead(alTail(x))) &&
		(alLen(alStr(alHead(alTail(x)))) > 1) &&
		(alAt(alStr(alHead(alTail(x))), 0) == 58)) {
		return alHead(alTail(x))
	} else {
		return nil
	}
}

// Render a T15 trait method name in exported Go PascalCase (`convert` -> `Convert`, `seq-head` -> `SeqHead`).
func xarT15GoMethodName(mraw string, kw any) string {
	return xarGoFieldName(mraw, kw)
}

// Convert an underscore-separated witness stem (`Convert_i64_str`) into lowerCamelCase Go identifier (`convertI64Str`).
// local
func xarT15GoCamelLoop(s string, i int64, n int64, capNext bool, acc any) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		cc := alAt(s, i)
		if ((cc == 95) || (cc == 45)) {
			return xarT15GoCamelLoop(s, alWrap((i + 1)), n, (!(acc == nil)), acc)
		} else if (acc == nil) {
			ch := func() any { if ((cc >= 65) && (cc <= 90)) { return bytesByte(alWrap((cc + 32))) }; return bytesByte(cc) }()
			return xarT15GoCamelLoop(s, alWrap((i + 1)), n, nil, alCons(ch, acc))
		} else if (alTruthy(capNext) && (cc >= 97) && (cc <= 122)) {
			return xarT15GoCamelLoop(s, alWrap((i + 1)), n, nil, alCons(xarCapCc(cc), acc))
		} else {
			return xarT15GoCamelLoop(s, alWrap((i + 1)), n, nil, alCons(bytesByte(cc), acc))
		}
	}
}

// Build a collision-free Go witness struct identifier for a T15 impl (`Convert_i64_str` -> `convertI64Str`).
func xarT15GoWitnessName(trait any, patterns any, kw any, stbl any) string {
	raw := xarT15WitnessRaw(trait, patterns)
	cam := xarT15GoCamelLoop(raw, 0, alLen(raw), nil, nil)
	return xarT11Fresh(xarGoFixHead(cam, kw), stbl)
}

// Render a Go projection type `(Elem c)`, using in-scope trait assoc param or `:where` equality target before `ElemC`.
func xarT15GoProjType(ty any, kw any, env any, stbl any, tpset any) string {
	bound := func() any { if (tpset == nil) { return nil }; return alGet(tpset, stringDowncase(alStr(alHead(ty)))) }()
	pname := xarT15ProjectionParam(ty)
	eqm := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__t15_go_eqs") }()
	rhs := func() any { if (eqm == nil) { return nil }; return alGet(eqm, pname) }()
	if (!(bound == nil)) {
		return bound
	} else if (!(rhs == nil)) {
		return xarGoRenderTypeTp(rhs, kw, env, stbl, tpset)
	} else {
		return pname
	}
}

// Render a Go interface constraint type `Trait[Arg1, ..., Assoc1, ...]` for a `:where` or impl bound.
func xarT15GoConstraintType(c any, kw any, env any, stbl any, tpset any) string {
	tr := alHead(c)
	cargs := alTail(c)
	tname := xarGoTraitNameIn(alStr(tr), env, stbl, kw)
	rargs := xarStripBlkCmtsList(xarGoRenderTypeList(cargs, kw, env, stbl, tpset, nil), nil)
	tf := xarT15NatTraitForm(tr, env, stbl)
	assocs := xarT15NatTraitAssocNames(tf)
	aparms := xarMapList(
		assocs,
		func(a any) any {
			return xarT15GoProjType(alCons(a, cargs), kw, env, stbl, tpset)
		},
	)
	all := xarAppendFast(rargs, aparms)
	if (all == nil) {
		return tname
	} else {
		return alCat(tname, "[", stringJoin(all, ", "), "]")
	}
}

// Collect synthetic Go projection type parameters (`ElemC`, ...) introduced by `:where` constraints not fixed by `=`.
func xarT15GoExtraProjParams(cs any, env any, stbl any, eqm any, seen any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		tf := func() any { if (pairp(c) && (!(alEq(alHead(c), alSym("="))))) { return xarT15NatTraitForm(alHead(c), env, stbl) }; return nil }()
		assocs := xarT15NatTraitAssocNames(tf)
		seen2, acc2 := xarT15GoAddProjParams(assocs, alTail(c), eqm, seen, acc)
		return xarT15GoExtraProjParams(alTail(cs), env, stbl, eqm, seen2, acc2)
	}
}

// Append unseen, non-equated projection parameter names for one trait constraint.
// local
func xarT15GoAddProjParams(assocs any, cargs any, eqm any, seen any, acc any) (any, any) {
	if (!pairp(assocs)) {
		return seen, acc
	} else {
		pn := xarT15ProjectionParam(alCons(alHead(assocs), cargs))
		if (alHas(eqm, pn) || alHas(seen, pn)) {
			return xarT15GoAddProjParams(alTail(assocs), cargs, eqm, seen, acc)
		} else {
			return xarT15GoAddProjParams(alTail(assocs), cargs, eqm, alPut(seen, pn, true), alCons(pn, acc))
		}
	}
}

// Build Go witness parameter names (`__xar_w0`, ...) and interface types for non-equality `:where` constraints.
func xarT15GoDictParams(cs any, kw any, env any, stbl any, tpset any, idx int64, accN any, accT any) (any, any) {
	if (!pairp(cs)) {
		return reverse(accN), reverse(accT)
	} else {
		c := alHead(cs)
		nm := alCat("__xar_w", alStr(idx))
		ty := xarT15GoConstraintType(c, kw, env, stbl, tpset)
		return xarT15GoDictParams(
			alTail(cs),
			kw,
			env,
			stbl,
			tpset,
			alWrap((idx + 1)),
			alCons(nm, accN),
			alCons(ty, accT),
		)
	}
}

// Compute extra Go projection type params, witness parameter names/types, and equality-annotated `stbl` for a `:where` header.
func xarT15GoDefunWhere(hdr any, tvars any, tpset any, env any, stbl any) (any, any, any, any) {
	cs := xarT15Where(hdr)
	if (cs == nil) {
		return tvars, nil, nil, stbl
	} else {
		kw := xarEnvKw(env)
		eqm := xarT15NatEqMap(cs, map[any]any{})
		stbl1 := alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__t15_go_eqs", eqm)
		extras := xarT15GoExtraProjParams(cs, env, stbl1, eqm, map[any]any{}, nil)
		allTvars := xarAppendFast(tvars, extras)
		tcs := xarT15NatNonEqWhere(cs)
		dnames, dtypes := xarT15GoDictParams(tcs, kw, env, stbl1, tpset, 0, nil, nil)
		return allTvars, dnames, dtypes, stbl1
	}
}

// Bind Go dictionary parameter names into an environment's local `rmap` and `used` sets.
func xarT15GoBindDictsEnv(dnames any, env any) any {
	if (!pairp(dnames)) {
		return env
	} else {
		dn := alHead(dnames)
		nrm := alPut(xarEnvRmap(env), dn, dn)
		nused := alPut(xarEnvUsed(env), dn, true)
		env2 := []any{nrm, nused, xarEnvKw(env), xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)}
		return xarT15GoBindDictsEnv(alTail(dnames), env2)
	}
}

// Bind Go witness struct fields (`__xar_w0` -> `__xar_self.__xar_w0`) into `env` for parameterized impl methods.
// local
func xarT15GoBindSelfDicts(dnames any, env any) any {
	if (!pairp(dnames)) {
		return env
	} else {
		dn := alHead(dnames)
		nrm := alPut(xarEnvRmap(env), dn, alCat("__xar_self.", dn))
		env2 := []any{
			nrm,
			xarEnvUsed(env),
			xarEnvKw(env),
			xarEnvCurmod(env),
			xarEnvAliases(env),
			xarEnvUnqual(env),
		}
		return xarT15GoBindSelfDicts(alTail(dnames), env2)
	}
}

// Emit PascalCase method signatures for a Go Wave-T15 trait interface.
// local
func xarT15GoTraitMethods(ms any, env any, stbl any, kw any, tpset any, acc any) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		return xarT15GoTraitMethods(
			alTail(ms),
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat("\t", xarT15GoMethodName(mraw, kw), "(", xarGoSigParams(params, env, stbl, kw, tpset, nil), ") ", func() any { if alTruthy(hasRet) { return xarGoRenderRetTypeTp(ret, kw, env, stbl, tpset) }; return "any" }(), "\n"), acc),
		)
	}
}

// Format supertrait interface embeddings for a Go T15 trait, commenting out duplicate-method embeds that Go rejects.
// local
func xarT15GoTraitSupers(supers any, env any, stbl any, kw any, tpset any, seenMs any, acc any) string {
	if (!pairp(supers)) {
		return bytesConcat(reverse(acc))
	} else {
		sup := alHead(supers)
		stype := xarT15GoConstraintType(sup, kw, env, stbl, tpset)
		stf := xarT15NatTraitForm(alHead(sup), env, stbl)
		mlows := func() any {
			if (stf == nil) {
				return nil
			} else {
				return xarMapList(
					xarTraitMethods(stf),
					func(m any) any {
						return stringDowncase(alStr(alHead(m)))
					},
				)
			}
		}()
		clash := xarT15GoAnySeenP(mlows, seenMs)
		seen2 := func() any { if alTruthy(clash) { return seenMs }; return xarT15GoAddSeen(mlows, seenMs) }()
		line := func() any { if alTruthy(clash) { return alCat("\t// super: ", stype, "\n") }; return alCat("\t", stype, "\n") }()
		return xarT15GoTraitSupers(alTail(supers), env, stbl, kw, tpset, seen2, alCons(line, acc))
	}
}

// Check whether any method name in `ms` is already present in `seen`.
// local
func xarT15GoAnySeenP(ms any, seen any) bool {
	if (!pairp(ms)) {
		return nil
	} else if alHas(seen, alHead(ms)) {
		return true
	} else {
		return xarT15GoAnySeenP(alTail(ms), seen)
	}
}

// Record a list of lowercased method names into `seen`.
// local
func xarT15GoAddSeen(ms any, seen any) any {
	if (!pairp(ms)) {
		return seen
	} else {
		return xarT15GoAddSeen(alTail(ms), alPut(seen, alHead(ms), true))
	}
}

// Render a Wave-T15 trait (multi-param or associated-type) as a parameterized Go interface.
func xarT15GoRenderTrait(f any, env any, stbl any) string {
	traw, _ := xarTraitHdr(f)
	kw := xarEnvKw(env)
	tname := xarGoTraitNameIn(traw, env, stbl, kw)
	tps := xarMapList(
		xarT15TraitParams(f),
		func(p any) any {
			return stringDowncase(alStr(p))
		},
	)
	as := xarMapList(
		xarT15NatTraitAssocNames(f),
		func(a any) any {
			return stringDowncase(alStr(a))
		},
	)
	allRaw := xarAppendFast(tps, as)
	tvars, tpset := xarDisambigTparams(allRaw, kw, true)
	stblTp := xarStblWithTpset(stbl, tpset)
	tdecl := xarGoFmtTparamsDecl(tvars, nil)
	sups := xarT15GoTraitSupers(xarTraitSupers(f), env, stblTp, kw, tpset, map[any]any{}, nil)
	body := xarT15GoTraitMethods(xarTraitMethods(f), env, stblTp, kw, tpset, nil)
	return alCat("// Alien trait ", tname, xarGoFmtTparamsUse(tvars), "\n", "type ", tname, tdecl, " interface {\n", sups, body, "}\n\n")
}

// Render one T15 impl member directly as a Go method on the witness struct receiver.
// local
func xarT15GoRenderImplMethod(d any, recv string, dnames any, env0 any, stbl any) string {
	kw := xarEnvKw(env0)
	mname := xarT15GoMethodName(xarImplMemberName(d), kw)
	params := alHead(alTail(alTail(d)))
	rest := alTail(alTail(alTail(d)))
	modCtx := xarEnvToModCtx(env0)
	tpset := xarEffTpset(nil, stbl)
	hasRet, rawRet, _, _, reqs0, ens0, decs, body := xarSplitDefunPartsEv(rest, nil)
	retTyExpr, hasRpred, rpred := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stbl, tpset, modCtx) }; return alValues(nil, nil, nil) }()
	pnames, ptypes, hasRest, paramReqs, _, env1Raw := xarGoBindParams(params, nil, env0, stbl)
	env1 := xarT15GoBindSelfDicts(dnames, env1Raw)
	stblFn0 := xarGoRecordParamTypes(pnames, ptypes, stbl)
	stblFn := xarT15GoRecordParamAtys(pnames, params, stblFn0)
	reqs := xarAppendFast(paramReqs, reqs0)
	ens := func() any { if alTruthy(hasRpred) { return alCons(rpred, ens0) }; return ens0 }()
	inferredMv := func() any { if alTruthy(hasRet) { return 0 }; return xarGoBodyValuesArity(body) }()
	multiRet := alOr(
		alAnd(hasRet, func() any { return xarGoMultiRetTyP(retTyExpr) }),
		func() any {
			return (inferredMv >= 2)
		},
	)
	retAnn := func() any {
		if alTruthy(hasRet) {
			return xarGoRenderRetTypeTp(retTyExpr, kw, env1, stblFn, tpset)
		} else if (inferredMv >= 2) {
			return xarGoAnyTuple(inferredMv, nil)
		} else {
			return "any"
		}
	}()
	retMode := func() any { if (alEqual(retAnn, "any") || (alLen(retAnn) == 0)) { return "ret" }; return "ret-typed" }()
	stblBody := func() any { if (alEqual(retMode, "ret-typed") && (!alTruthy(multiRet))) { return alPut(stblFn, "__go_cur_ret_ty", retAnn) }; return alPut(stblFn, "__go_cur_ret_ty", nil) }()
	retSp := func() any { if (alLen(retAnn) == 0) { return "" }; return alCat(" ", retAnn) }()
	decS := xarGoRenderContractComments(decs, "decreases", env1, stblFn, nil)
	reqS := xarGoRenderContractAsserts(reqs, "requires", env1, stblFn, nil)
	pstr := xarGoFmtParams(pnames, ptypes, hasRest, nil)
	bstr := xarGoRenderStmts(body, retMode, 1, env1, stblBody, multiRet, nil)
	return alCat("func (", recv, ") ", mname, "(", pstr, ")", retSp, " {\n", decS, reqS, func() any { if (ens == nil) { return "" }; return xarGoRenderContractComments(ens, "ensures", env1, stblFn, nil) }(), bstr, "}\n\n")
}

// Render all methods of a Go T15 witness struct in declaration order.
// local
func xarT15GoRenderImplMethods(ds any, recv string, dnames any, env any, stbl any, acc any) string {
	if (!pairp(ds)) {
		return bytesConcat(reverse(acc))
	} else {
		return xarT15GoRenderImplMethods(
			alTail(ds),
			recv,
			dnames,
			env,
			stbl,
			alCons(xarT15GoRenderImplMethod(alHead(ds), recv, dnames, env, stbl), acc),
		)
	}
}

// Render `// type Elem = int64` comments for an impl's associated type bindings in Go.
// local
func xarT15GoAssocComments(as any, kw any, env any, stbl any, tpset any, acc any) string {
	if (!pairp(as)) {
		return bytesConcat(reverse(acc))
	} else {
		a := alHead(as)
		anm := xarGoPascalIdent(alStr(alHead(alTail(a))), kw)
		aty := xarGoRenderTypeTp(nth(2, a), kw, env, stbl, tpset)
		return xarT15GoAssocComments(
			alTail(as),
			kw,
			env,
			stbl,
			tpset,
			alCons(alCat("// type ", anm, " = ", xarSanitizeComment(aty, nil), "\n"), acc),
		)
	}
}

// Format dictionary fields inside a parameterized Go witness struct.
// local
func xarT15GoDictFields(dnames any, dtypes any, acc any) string {
	if (!pairp(dnames)) {
		return bytesConcat(reverse(acc))
	} else {
		return xarT15GoDictFields(
			alTail(dnames),
			alTail(dtypes),
			alCons(alCat("\t", alHead(dnames), " ", alHead(dtypes), "\n"), acc),
		)
	}
}

// Render a Wave-T15 impl in Go as a witness struct with methods and a compile-time interface check.
func xarT15GoRenderImpl(f any, env any, stbl any) string {
	kw := xarEnvKw(env)
	trait := xarT15ImplTrait(f)
	patterns := xarT15ImplTypes(f)
	tname := xarGoTraitNameIn(alStr(trait), env, stbl, kw)
	wname := xarT15GoWitnessName(trait, patterns, kw, stbl)
	ivars := xarT15NatImplConsVars(f)
	icons := xarT15NatImplConsWhere(f)
	tf := xarT15NatTraitForm(trait, env, stbl)
	tvars0, tpset := xarDisambigTparams(ivars, kw, true)
	stblIp := xarStblWithTpset(stbl, tpset)
	extras := xarT15GoExtraProjParams(icons, env, stblIp, map[any]any{}, map[any]any{}, nil)
	tvars := xarAppendFast(tvars0, extras)
	dnames, dtypes := xarT15GoDictParams(icons, kw, env, stblIp, tpset, 0, nil, nil)
	tdecl := xarGoFmtTparamsDecl(tvars, nil)
	tuse := xarGoFmtTparamsUse(tvars)
	recv := func() any { if (dnames == nil) { return alCat(wname, tuse) }; return alCat("__xar_self ", wname, tuse) }()
	sdef := func() any { if (dnames == nil) { return alCat("type ", wname, tdecl, " struct{}\n\n") }; return alCat("type ", wname, tdecl, " struct {\n", xarT15GoDictFields(dnames, dtypes, nil), "}\n\n") }()
	acmt := xarT15GoAssocComments(xarT15Assocs(f), kw, env, stblIp, tpset, nil)
	mcode := xarT15GoRenderImplMethods(xarImplMembers(f), recv, dnames, env, stblIp, nil)
	conf := func() any {
		if ((tf == nil) || (!(tvars == nil))) {
			return ""
		} else {
			ptys := xarStripBlkCmtsList(xarGoRenderTypeList(patterns, kw, env, stblIp, tpset, nil), nil)
			atys := xarMapList(
				xarT15NatTraitAssocNames(tf),
				func(a any) any {
					b := xarT15NatImplAssocBinding(f, a)
					if (b == nil) {
						return "any"
					} else {
						return xarStripBlkCmts(xarGoRenderTypeTp(b, kw, env, stblIp, tpset))
					}
				},
			)
			all := xarAppendFast(ptys, atys)
			return alCat("var _ ", tname, "[", stringJoin(all, ", "), "] = ", wname, "{}\n\n")
		}
	}()
	return alCat("// Alien impl (", tname, " ", xarSanitizeComment(stringJoin(xarMapList(patterns, xarTyExprLabel), " "), nil), ")\n", acmt, sdef, mcode, conf)
}

// Compute the concrete Go interface type `Trait[Tuple..., Assocs...]` for wrapping a witness argument.
// local
func xarT15GoIfaceForMeta(meta any, env any, stbl any) string {
	kw := xarEnvKw(env)
	trait := alHead(meta)
	patterns := alHead(alTail(meta))
	tuple := nth(2, meta)
	implTypes := nth(3, meta)
	tname := xarGoTraitNameIn(alStr(trait), env, stbl, kw)
	ttys := xarStripBlkCmtsList(xarGoRenderTypeList(tuple, kw, env, stbl, nil, nil), nil)
	tf := xarT15NatTraitForm(trait, env, stbl)
	assocs := xarT15NatTraitAssocNames(tf)
	implF := func() any { if (assocs == nil) { return nil }; return xarT15NatFindImplFor(trait, patterns, env, stbl) }()
	bs := func() any { if ((!(implF == nil)) && (!(implTypes == nil))) { return xarT15NatZipSubst(xarT15NatImplConsVars(implF), implTypes, map[any]any{}) }; return nil }()
	atys := xarMapList(
		assocs,
		func(a any) any {
			b := func() any { if (implF == nil) { return nil }; return xarT15NatImplAssocBinding(implF, a) }()
			if (b == nil) {
				return xarT15GoProjType(alCons(a, tuple), kw, env, stbl, nil)
			} else {
				return xarStripBlkCmts(xarGoRenderTypeTp(xarT15NatSubstTy(b, bs), kw, env, stbl, nil))
			}
		},
	)
	all := xarAppendFast(ttys, atys)
	if (all == nil) {
		return tname
	} else {
		return alCat(tname, "[", stringJoin(all, ", "), "]")
	}
}

// Render a Go witness expression from a `__xar_t15_call` / `__xar_t15_generic` metadata tuple.
func xarT15GoWitnessExpr(meta any, env any, stbl any, wrapIface bool) string {
	kw := xarEnvKw(env)
	trait := alHead(meta)
	patterns := alHead(alTail(meta))
	implTypes := nth(3, meta)
	dict := nth(4, meta)
	if (!(dict == nil)) {
		return xarGoEnvLookup(alStr(dict), env, stbl)
	} else {
		tf := xarT15NatTraitForm(trait, env, stbl)
		isT15 := alOr(xarT15TraitP(tf), func() any { return pairp(alTail(patterns)) })
		wname := func() any {
			if alTruthy(isT15) {
				return xarT15GoWitnessName(trait, patterns, kw, stbl)
			} else {
				return xarT11Fresh(
					xarGoFixHead(
						alCat(xarGoTraitNameIn(alStr(trait), env, stbl, kw), xarGoPascalIdent(xarGoImplTyLabel(alHead(patterns), env, stbl), kw)),
						kw,
					),
					stbl,
				)
			}
		}()
		targs := func() any {
			if (implTypes == nil) {
				return ""
			} else {
				return alCat("[", stringJoin(
					xarStripBlkCmtsList(xarGoRenderTypeList(implTypes, kw, env, stbl, nil, nil), nil),
					", ",
				), "]")
			}
		}()
		wits := func() any { if (xarProperListLen(meta) >= 7) { return nth(6, meta) }; return nil }()
		wstrs := func() any {
			if (wits == nil) {
				return nil
			} else {
				return xarMapList(
					wits,
					func(w any) any {
						return xarT15GoWitnessExpr(w, env, stbl, nil)
					},
				)
			}
		}()
		lit := alCat(wname, targs, "{", stringJoin(wstrs, ", "), "}")
		if alTruthy(wrapIface) {
			return alCat(xarT15GoIfaceForMeta(meta, env, stbl), "(", lit, ")")
		} else {
			return lit
		}
	}
}

// Render a Go expression adapted to an expected Go type string (`struct{ Head ... }` for `cons`, `[]T{...}` for `list`/`vec`).
func xarT15GoRenderTypedArg(arg any, gty string, env any, stbl any) string {
	gc := xarStripBlkCmts(gty)
	if (alTruthy(stringEqAt(gc, 0, "struct{ Head ")) &&
		pairp(arg) &&
		symbolp(alHead(arg)) &&
		alEqual(alStr(alHead(arg)), "cons") &&
		(xarProperListLen(alTail(arg)) == 2)) {
		return alCat(gc, "{Head: ", xarGoRenderExpr(alHead(alTail(arg)), env, stbl), ", Tail: ", xarGoRenderExpr(alHead(alTail(alTail(arg))), env, stbl), "}")
	} else if (alTruthy(stringEqAt(gc, 0, "[]")) &&
		(!(alEqual(gc, "[]any"))) &&
		pairp(arg) &&
		symbolp(alHead(arg)) &&
		(alEqual(alStr(alHead(arg)), "list") ||
			alEqual(alStr(alHead(arg)), "vec") ||
			alEqual(alStr(alHead(arg)), "__xa_vec_lit"))) {
		vals := xarGoRenderExprList(alTail(arg), env, stbl, nil)
		return xarFmtDelim(alCat(gc, "{"), "}", vals, "\t", true, 96)
	} else {
		return xarGoRenderExpr(arg, env, stbl)
	}
}

// Render a list of Go call arguments against optional expected Go type strings.
// local
func xarT15GoRenderTypedArgs(args any, gtys any, env any, stbl any, acc any) any {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		gt := func() any { if pairp(gtys) { return alHead(gtys) }; return nil }()
		s := func() any { if (stringp(gt) && (alLen(gt) > 0)) { return xarT15GoRenderTypedArg(alHead(args), gt, env, stbl) }; return xarGoRenderExpr(alHead(args), env, stbl) }()
		return xarT15GoRenderTypedArgs(
			alTail(args),
			func() any { if pairp(gtys) { return alTail(gtys) }; return nil }(),
			env,
			stbl,
			alCons(s, acc),
		)
	}
}

// Look up the declaring trait method's formal parameter types substituted with the call's `tuple`.
func xarT15NatMethodFormalTys(trait any, tuple any, method any, env any, stbl any) any {
	tf := xarT15NatTraitForm(trait, env, stbl)
	mlow := stringDowncase(alStr(method))
	decls := func() any {
		if (tf == nil) {
			return nil
		} else {
			return xarFilter(
				xarTraitMethods(tf),
				func(d any) any {
					return alEqual(stringDowncase(alStr(alHead(d))), mlow)
				},
			)
		}
	}()
	if (decls == nil) {
		return nil
	} else {
		_, params, _, _ := xarTraitMethodParts(alHead(decls))
		bs := xarT15NatZipSubst(xarT15TraitParams(tf), tuple, map[any]any{})
		return xarMapList(
			params,
			func(p any) any {
				_, hasTy, ty := xarSplitTypedItem(p)
				if alTruthy(hasTy) {
					return xarT15NatSubstTy(ty, bs)
				} else {
					return nil
				}
			},
		)
	}
}

// Render a `(__xar_t15_call meta method arg...)` expression in Go via the resolved witness receiver.
func xarT15GoRenderCall(args any, env any, stbl any) string {
	meta := alHead(args)
	method := alHead(alTail(args))
	cargs := alTail(alTail(args))
	kw := xarEnvKw(env)
	trait := alHead(meta)
	patterns := alHead(alTail(meta))
	tuple := nth(2, meta)
	tf := xarT15NatTraitForm(trait, env, stbl)
	isT15 := alOr(xarT15TraitP(tf), func() any { return pairp(alTail(patterns)) })
	wexpr := xarT15GoWitnessExpr(meta, env, stbl, nil)
	mname := func() any { if alTruthy(isT15) { return xarT15GoMethodName(alStr(method), kw) }; return xarGoSanitizeIdent(alStr(method), kw) }()
	ftys := xarT15NatMethodFormalTys(trait, tuple, method, env, stbl)
	gtys := xarMapList(
		ftys,
		func(ty any) any {
			if (ty == nil) {
				return ""
			} else {
				return xarGoRenderTypeTp(ty, kw, env, stbl, nil)
			}
		},
	)
	vals := xarT15GoRenderTypedArgs(cargs, gtys, env, stbl, nil)
	return alCat(wexpr, ".", mname, "(", stringJoin(vals, ", "), ")")
}

// Build a type-variable substitution map for a `:where`-constrained callee from its witness `dinfos`.
// local
func xarT15NatGenericSubst(whereCs any, dinfos any, bs any) any {
	if ((!pairp(whereCs)) || (!pairp(dinfos))) {
		return bs
	} else {
		c := alHead(whereCs)
		di := alHead(dinfos)
		tuple := nth(2, di)
		return xarT15NatGenericSubst(alTail(whereCs), alTail(dinfos), xarT15NatZipSubst(alTail(c), tuple, bs))
	}
}

// Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Go, injecting interface-typed witnesses first.
func xarT15GoRenderGeneric(args any, env any, stbl any) string {
	fn := alHead(args)
	dinfos := alHead(alTail(args))
	oargs := alTail(alTail(args))
	kw := xarEnvKw(env)
	wexprs := xarMapList(
		dinfos,
		func(di any) any {
			return xarT15GoWitnessExpr(di, env, stbl, true)
		},
	)
	cm := xarEnvCurmod(env)
	low := stringDowncase(alStr(fn))
	ptys := func() any {
		if (stbl == nil) {
			return nil
		} else {
			return alOr(
				func() any { if (cm == nil) { return nil }; return alGet(stbl, alCat("__go_fn_ptys_", cm, "/", low)) }(),
				func() any {
					return alGet(stbl, alCat("__go_fn_ptys_", low))
				},
			)
		}
	}()
	wcs := func() any {
		if (stbl == nil) {
			return nil
		} else {
			return alOr(
				func() any { if (cm == nil) { return nil }; return alGet(stbl, alCat("__go_fn_where_", cm, "/", low)) }(),
				func() any {
					return alGet(stbl, alCat("__go_fn_where_", low))
				},
			)
		}
	}()
	bs := xarT15NatGenericSubst(xarT15NatNonEqWhere(wcs), dinfos, map[any]any{})
	gtys := xarMapList(
		ptys,
		func(ty any) any {
			if (ty == nil) {
				return ""
			} else {
				return xarGoRenderTypeTp(xarT15NatSubstTy(ty, bs), kw, env, stbl, nil)
			}
		},
	)
	vals := xarT15GoRenderTypedArgs(oargs, gtys, env, stbl, nil)
	fnStr := xarGoEnvLookup(alStr(fn), env, stbl)
	return xarFmtDelim(alCat(fnStr, "("), ")", xarAppendFast(wexprs, vals), "\t", true, 96)
}

// Record raw Alien parameter types in `stbl` so Go record `get` / `get-or` calls know their field types.
func xarT15GoRecordParamAtys(pnames any, rawParams any, stbl any) any {
	if ((!pairp(pnames)) || (!pairp(rawParams)) || (stbl == nil)) {
		return stbl
	} else if (symbolp(alHead(rawParams)) && alEqual(stringDowncase(alStr(alHead(rawParams))), "&rest")) {
		return xarT15GoRecordParamAtys(pnames, alTail(rawParams), stbl)
	} else {
		_, hasTy, ty, _, _ := xarSplitTypedParam(alHead(rawParams))
		nm := alHead(pnames)
		return xarT15GoRecordParamAtys(
			alTail(pnames),
			alTail(rawParams),
			func() any { if (alTruthy(hasTy) && (!(alEqual(nm, "_")))) { return alPut(stbl, alCat("__go_aty_", nm), ty) }; return stbl }(),
		)
	}
}

// Infer the concrete Go type of a record `get` / `get-or` call when the receiver is a known record binding.
func xarT15GoRecordOpTy(hn string, args any, env any, stbl any) any {
	if ((stbl == nil) || (!pairp(args)) || (!pairp(alTail(args))) || (!symbolp(alHead(args)))) {
		return nil
	} else {
		vnm := xarGoEnvLookup(alStr(alHead(args)), env, stbl)
		aty := alGet(stbl, alCat("__go_aty_", vnm))
		info := func() any { if (aty == nil) { return nil }; return xarT15RecordInfo(aty, env, stbl) }()
		kwSym := func() any { if (info == nil) { return nil }; return xarT15NatQuotedKw(alHead(alTail(args))) }()
		fld := func() any { if (kwSym == nil) { return nil }; return xarT15RecordField(info, kwSym) }()
		if (fld == nil) {
			return nil
		} else {
			ft := xarT15RecordFieldType(fld)
			opt := xarT15RecordOptionalP(fld)
			isGet := xarStrEq2(hn, "get", "map-get")
			defNil := ((!alTruthy(isGet)) && pairp(alTail(alTail(args))) && (alHead(alTail(alTail(args))) == nil))
			resTy := func() any { if (alTruthy(opt) && (alTruthy(isGet) || alTruthy(defNil)) && (!alTruthy(xarTyOptP(ft)))) { return []any{alSym("?"), ft} }; return ft }()
			gty := xarStripBlkCmts(xarGoRenderTypeTp(resTy, xarEnvKw(env), env, stbl, nil))
			if (alEqual(gty, "any") || (alLen(gty) == 0)) {
				return nil
			} else {
				return gty
			}
		}
	}
}

// Render a Go `get` / `map-get` / `get-or` / `map-get-or` call, supporting typed `map[K]V` reads and `alNarrow[T]` for records.
func xarT15GoRenderMapRead(hn string, args any, env any, stbl any) string {
	isGet := xarStrEq2(hn, "get", "map-get")
	vals := xarGoRenderExprList(args, env, stbl, nil)
	lt := func() any { if (alTruthy(isGet) && pairp(args) && symbolp(alHead(args)) && (!(stbl == nil))) { return alGet(stbl, alCat("__go_ltype_", xarGoEnvLookup(alStr(alHead(args)), env, stbl))) }; return nil }()
	ltC := func() any { if stringp(lt) { return xarStripBlkCmts(lt) }; return "" }()
	if (alTruthy(stringEqAt(ltC, 0, "map[")) && (!(alEqual(ltC, "map[any]any")))) {
		return alCat(alHead(vals), "[", alHead(alTail(vals)), "]")
	} else {
		helper := func() any { if alTruthy(isGet) { return "alGet" }; return "alMapGetOr" }()
		base := alCat(helper, "(", stringJoin(vals, ", "), ")")
		gty := xarT15GoRecordOpTy(hn, args, env, stbl)
		if (gty == nil) {
			return base
		} else {
			return alCat("alNarrow[", gty, "](", base, ")")
		}
	}
}

// Narrow a Go tail return expression for typed pairs, typed maps, optional pointers (`*T`), slice heads, and map ops.
func xarT15GoRenderRetHook(expr any, rty string, env any, stbl any) any {
	rtyC := xarStripBlkCmts(rty)
	if (alTruthy(stringEqAt(rtyC, 0, "struct{ Head ")) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEqual(alStr(alHead(expr)), "cons") &&
		(xarProperListLen(alTail(expr)) == 2)) {
		return alCat(rtyC, "{Head: ", xarGoRenderExpr(alHead(alTail(expr)), env, stbl), ", Tail: ", xarGoRenderExpr(alHead(alTail(alTail(expr))), env, stbl), "}")
	} else if (alTruthy(stringEqAt(rtyC, 0, "map[")) &&
		(!(alEqual(rtyC, "map[any]any"))) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEqual(alStr(alHead(expr)), "map")) {
		if (alTail(expr) == nil) {
			return alCat(rtyC, "{}")
		} else {
			vals := xarGoRenderExprList(alTail(expr), env, stbl, nil)
			pairs := xarGoRenderMapPairs(vals, nil)
			return xarFmtDelim(alCat(rtyC, "{"), "}", pairs, "\t", true, 96)
		}
	} else if (symbolp(expr) && (!(stbl == nil))) {
		vnm := xarGoEnvLookup(alStr(expr), env, stbl)
		lt := alGet(stbl, alCat("__go_ltype_", vnm))
		if (stringp(lt) && alEqual(lt, alCat("*", rtyC))) {
			return alCat("*", vnm)
		} else {
			return nil
		}
	} else if (alTruthy(stringEqAt(rtyC, 0, "*")) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEqual(alStr(alHead(expr)), "car") &&
		(xarProperListLen(alTail(expr)) == 1) &&
		symbolp(alHead(alTail(expr))) &&
		(!(stbl == nil)) &&
		alTruthy(func() any {
			lt := alGet(stbl, alCat("__go_ltype_", xarGoEnvLookup(alStr(alHead(alTail(expr))), env, stbl)))
			return alAnd(stringp(lt), func() any { return stringEqAt(lt, 0, "[]") })
		}())) {
		return alCat("alSliceHeadOpt(", xarGoRenderExpr(alHead(alTail(expr)), env, stbl), ")")
	} else if ((alLen(rtyC) > 0) &&
		(!(alEqual(rtyC, "any"))) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alTruthy(func() any {
			hn := alStr(alHead(expr))
			return alOr(
				xarStrEq2(hn, "get", "map-get"),
				func() any {
					return alOr(
						xarStrEq2(hn, "get-or", "map-get-or"),
						func() any {
							return alOr(
								xarStrEq2(hn, "put", "map-put"),
								func() any {
									return alOr(
										xarStrEq2(hn, "del", "map-del"),
										func() any {
											return alAnd(
												stringEqAt(rtyC, 0, "*"),
												func() any {
													return (alEqual(hn, "at") || alEqual(hn, "byte") || alEqual(hn, "char-code-at"))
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
		s := xarGoRenderExpr(expr, env, stbl)
		if (alTruthy(stringEqAt(s, 0, "alNarrow[")) ||
			alTruthy(stringEqAt(s, 0, "alTypedGetOr(")) ||
			((!(alTruthy(stringEqAt(s, 0, "alGet(")))) &&
				(!(alTruthy(stringEqAt(s, 0, "alMapGetOr(")))) &&
				(!(alTruthy(stringEqAt(s, 0, "alPut(")))) &&
				(!(alTruthy(stringEqAt(s, 0, "alDel(")))) &&
				(!(alTruthy(stringEqAt(s, 0, "alAt(")))))) {
			return s
		} else {
			return alCat("alNarrow[", rtyC, "](", s, ")")
		}
	} else {
		return nil
	}
}

// Infer the Go type string of a `let` RHS when it is a `__xar_t15_call` returning an optional type `(? T)`.
func xarT15GoLetInferredTy(rhs any, env any, stbl any) any {
	if (pairp(rhs) &&
		symbolp(alHead(rhs)) &&
		alEqual(alStr(alHead(rhs)), "__xar_t15_call") &&
		pairp(alTail(rhs)) &&
		pairp(alHead(alTail(rhs)))) {
		rt := nth(5, alHead(alTail(rhs)))
		if (rt == nil) {
			return nil
		} else {
			return xarStripBlkCmts(xarGoRenderTypeTp(rt, xarEnvKw(env), env, stbl, nil))
		}
	} else {
		return nil
	}
}

// Render `car`/`cdr` directly as `.Head`/`.Tail` on Go typed `struct{ Head A; Tail B }` pair variables.
func xarT15GoPairFieldAccess(hn string, arg any, env any, stbl any) any {
	if (symbolp(arg) && (!(stbl == nil))) {
		vnm := xarGoEnvLookup(alStr(arg), env, stbl)
		lt := alGet(stbl, alCat("__go_ltype_", vnm))
		if (stringp(lt) && alTruthy(stringEqAt(lt, 0, "struct{ Head "))) {
			return alCat(vnm, func() any { if alEqual(hn, "car") { return ".Head" }; return ".Tail" }())
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Build a collision-free injective Erlang function name `<mangled-method>_<tuple-labels>` for a T15 impl method.
func xarT15ErlImplFnRaw(method any, patterns any, kw any, stbl any) string {
	return xarT11Fresh(
		alCat(xarErlAtomIdent(alStr(method), kw), "_", stringJoin(xarMapList(patterns, xarT15NatPatternLabel), "_")),
		stbl,
	)
}

// Format `% where Convert(A, B), Elem(C) = integer()` comments for Erlang generic functions.
func xarT15ErlWhereComment(hdr any, env any, stbl any) string {
	cs := xarT15Where(hdr)
	if (cs == nil) {
		return ""
	} else {
		return alCat("% where ", xarSanitizeComment(
			stringJoin(
				xarMapList(
					cs,
					func(c any) any {
						return xarT15ErlFmtConstraint(c, env, stbl, nil)
					},
				),
				", ",
			),
			nil,
		), "\n")
	}
}

// Format one `:where` constraint for an Erlang `% where` or `% requires` comment.
// local
func xarT15ErlFmtConstraint(c any, env any, stbl any, tpset any) string {
	if (pairp(c) && alEq(alHead(c), alSym("=")) && pairp(alTail(c)) && pairp(alTail(alTail(c)))) {
		lhs := alHead(alTail(c))
		rhs := nth(2, c)
		return alCat(func() any {
			if pairp(lhs) {
				return alCat(xarPascalIdent(alStr(alHead(lhs)), map[any]any{}), "(", stringJoin(
					xarMapList(
						alTail(lhs),
						func(x any) any {
							return xarErlRenderType(x, env, stbl, tpset)
						},
					),
					", ",
				), ")")
			} else {
				return xarErlRenderType(lhs, env, stbl, tpset)
			}
		}(), " = ", xarErlRenderType(rhs, env, stbl, tpset))
	} else {
		return alCat(xarPascalIdent(alStr(alHead(c)), map[any]any{}), "(", stringJoin(
			xarMapList(
				alTail(c),
				func(x any) any {
					return xarErlRenderType(x, env, stbl, tpset)
				},
			),
			", ",
		), ")")
	}
}

// Render a Wave-T15 trait in Erlang as `% trait Name(A, B)`, `% type Elem`, and `% -callback` comments.
func xarT15ErlRenderTrait(f any, env any, stbl any, doc any, annotate any) string {
	traw, _ := xarTraitHdr(f)
	kw := xarErlEnvKw(env)
	cm := xarErlEnvCurmod(env)
	tkey := xarResolveTraitKeyRaw(traw, cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl)
	tbase := alMapGetOr(stbl, alCat("__trait_pascal_", tkey), xarTraitKeyBase(tkey, stbl))
	tname := func() any { if ((!(cm == nil)) && (!(alTruthy(xarErlIsSingleModP(cm, stbl))))) { return alCat(xarErlModAtom(cm, kw), "__", tbase) }; return tbase }()
	tps := xarMapList(
		xarT15TraitParams(f),
		func(p any) any {
			return stringDowncase(alStr(p))
		},
	)
	as := xarMapList(
		xarT15NatTraitAssocNames(f),
		func(a any) any {
			return stringDowncase(alStr(a))
		},
	)
	tvs := xarMapList(tps, xarErlTvarName)
	tpset := xarTparamStrsToSet(xarAppendFast(tps, as), map[any]any{})
	stblTp := xarStblWithTpset(stbl, tpset)
	ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(f) }; return "" }()
	acmt := bytesConcat(
		xarMapList(
			xarT15NatTraitAssocNames(f),
			func(a any) any {
				return alCat("% type ", xarErlTvarName(stringDowncase(alStr(a))), "\n")
			},
		),
	)
	return alCat(doc, ann, "% trait ", tname, "(", stringJoin(tvs, ", "), ")\n", xarErlTraitSupersNote(f, tname, stbl), acmt, xarErlTraitCallbacks(xarTraitMethods(f), env, stblTp, kw, tpset, nil), "\n")
}

// Rename every member of a T15 impl to `<mangled-method>_<tuple-labels>`, preserving impl generic vars for `-spec` formatting.
func xarT15ErlImplRenamedMembers(f any, kw any, stbl any) any {
	patterns := xarT15ImplTypes(f)
	ivars := xarMapList(xarT15NatImplConsVars(f), sym)
	return xarMapList(
		xarImplMembers(f),
		func(d any) any {
			nsym := alSym(xarT15ErlImplFnRaw(xarImplMemberName(d), patterns, kw, stbl))
			nhdr := func() any { if (ivars == nil) { return nsym }; return alCons(nsym, ivars) }()
			return alCons(alHead(d), alCons(nhdr, alTail(alTail(d))))
		},
	)
}

// Count non-equality `:where` constraints on a function header for Erlang witness parameter arity.
func xarT15ErlWhereArity(hdr any) int64 {
	return xarProperListLen(xarT15NatNonEqWhere(xarT15Where(hdr)))
}

// Build typed `((__xar_w0 map) ...)` Erlang witness parameters for every non-equality `:where` constraint.
func xarT15ErlWhereParams(hdr any) any {
	return xarT15ErlWhereParamsLoop(xarT15NatNonEqWhere(xarT15Where(hdr)), 0, nil)
}

// Tail-recursive constructor for Erlang `__xar_wN` witness map parameter entries.
// local
func xarT15ErlWhereParamsLoop(cs any, i int64, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		return xarT15ErlWhereParamsLoop(
			alTail(cs),
			alWrap((i + 1)),
			alCons([]any{alSym(alCat("__xar_w", alStr(i))), alSym("map")}, acc),
		)
	}
}

// Collect T15 impl member defs for `xar-erl-collect-funs-loop` without synthesizing ambiguous bare dispatchers.
func xarT15ErlCollectImplFuns(f any, _tkey any, _curmod any, kw any, stbl any) (any, any) {
	return xarT15ErlImplRenamedMembers(f, kw, stbl), nil
}

// Render a Wave-T15 impl in Erlang with assoc/constraint comments and `<method>_<tuple>` functions.
func xarT15ErlRenderImpl(f any, env any, stbl any, doc any, annotate any) string {
	cm := xarErlEnvCurmod(env)
	kw := xarErlEnvKw(env)
	trait := xarT15ImplTrait(f)
	patterns := xarT15ImplTypes(f)
	tkey := xarResolveTraitKeyRaw(alStr(trait), cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl)
	tmod := xarTraitKeyMod(tkey, stbl)
	tbase := alMapGetOr(stbl, alCat("__trait_pascal_", tkey), xarTraitKeyBase(tkey, stbl))
	tname := func() any { if ((!(tmod == nil)) && (!(alTruthy(xarErlIsSingleModP(tmod, stbl))))) { return alCat(xarErlModAtom(tmod, kw), "__", tbase) }; return tbase }()
	ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(f) }; return "" }()
	mems := xarT15ErlImplRenamedMembers(f, kw, stbl)
	ivars := xarT15NatImplConsVars(f)
	tpset := func() any { if (ivars == nil) { return nil }; return xarTparamStrsToSet(ivars, map[any]any{}) }()
	icons := xarT15NatImplConsWhere(f)
	reqCmt := func() any {
		if (icons == nil) {
			return ""
		} else {
			return alCat("% requires: ", xarSanitizeComment(
				stringJoin(
					xarMapList(
						icons,
						func(c any) any {
							return xarT15ErlFmtConstraint(c, env, stbl, tpset)
						},
					),
					", ",
				),
				nil,
			), "\n")
		}
	}()
	acmt := bytesConcat(
		xarMapList(
			xarT15Assocs(f),
			func(a any) any {
				return alCat("% type ", xarErlTvarName(stringDowncase(alStr(alHead(alTail(a))))), " = ", xarSanitizeComment(xarErlRenderType(nth(2, a), env, stbl, tpset), nil), "\n")
			},
		),
	)
	return alCat(doc, ann, "% Alien impl (", tname, " ", xarSanitizeComment(stringJoin(xarMapList(patterns, xarTyExprLabel), " "), nil), ") [", stringDowncase(xarT15WitnessRaw(trait, patterns)), "]\n", reqCmt, acmt, xarErlRenderImplDefs(mems, env, stbl, annotate, nil))
}

// Locate the impl record `(vec form mod al uq)` matching `(trait, patterns)` in `stbl`.
// local
func xarT15ErlFindImplRec(recs any, trait any, want string) any {
	if (!pairp(recs)) {
		return nil
	} else if alEqual(stringDowncase(xarT15WitnessRaw(trait, xarT15ImplTypes(xarImplRecForm(alHead(recs))))), want) {
		return alHead(recs)
	} else {
		return xarT15ErlFindImplRec(alTail(recs), trait, want)
	}
}

// Format `method => fun impl_fn/arity` map entries for an Erlang runtime witness dictionary.
// local
func xarT15ErlWitnessEntries(ds any, tkey string, imod any, patterns any, isT15 bool, kw any, stbl any, acc any) any {
	if (!pairp(ds)) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		mraw := xarImplMemberName(d)
		matom := xarErlAtomIdent(mraw, kw)
		arity := xarErlCountParamsLoop(alHead(alTail(alTail(d))), nil, 0)
		fnRaw := func() any { if alTruthy(isT15) { return xarT15ErlImplFnRaw(mraw, patterns, kw, stbl) }; return alCat(xarImplBaseRawIn(tkey, imod, alHead(patterns)), "-", stringDowncase(mraw)) }()
		fnName := xarErlFlatFnName(fnRaw, imod, kw, stbl)
		return xarT15ErlWitnessEntries(
			alTail(ds),
			tkey,
			imod,
			patterns,
			isT15,
			kw,
			stbl,
			alCons(alCat(matom, " => fun ", fnName, "/", alStr(arity)), acc),
		)
	}
}

// Render an Erlang runtime witness expression: scoped dict variable when forwarded, else `#{m => fun impl/N}`.
func xarT15ErlWitnessExpr(meta any, env any, stbl any) string {
	kw := xarErlEnvKw(env)
	cm := xarErlEnvCurmod(env)
	trait := alHead(meta)
	patterns := alHead(alTail(meta))
	dict := nth(4, meta)
	if (!(dict == nil)) {
		lhit := alGet(xarErlEnvRmap(env), alStr(dict))
		if (!(lhit == nil)) {
			return lhit
		} else {
			return xarErlVarBase(alStr(dict))
		}
	} else {
		tkey := xarResolveTraitKeyRaw(alStr(trait), cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl)
		tf := xarTraitFormOf(tkey, stbl)
		isT15 := alOr(xarT15TraitP(tf), func() any { return pairp(alTail(patterns)) })
		want := stringDowncase(xarT15WitnessRaw(trait, patterns))
		rec := xarT15ErlFindImplRec(xarTraitImplRecs(tkey, stbl), trait, want)
		implF := func() any { if (rec == nil) { return nil }; return xarImplRecForm(rec) }()
		imod := func() any { if (rec == nil) { return cm }; return xarImplRecMod(rec) }()
		entries := func() any { if (!(implF == nil)) { return xarT15ErlWitnessEntries(xarImplMembers(implF), tkey, imod, patterns, isT15, kw, stbl, nil) }; return nil }()
		return alCat("#{", stringJoin(entries, ", "), "}")
	}
}

// Render a `(__xar_t15_call meta method arg...)` call in Erlang via concrete impl or runtime witness map dispatch.
func xarT15ErlRenderCall(args any, env any, stbl any, lvl any) (any, any) {
	meta := alHead(args)
	method := alHead(alTail(args))
	cargs := alTail(alTail(args))
	kw := xarErlEnvKw(env)
	patterns := alHead(alTail(meta))
	dict := nth(4, meta)
	avals, u1 := xarErlExprList(cargs, env, stbl, nil)
	if (dict == nil) {
		target := xarErlResolveCallTarget(xarT15ErlImplFnRaw(method, patterns, kw, stbl), env, stbl)
		return xarErlFmtDelim(alCat(target, "("), ")", avals, lvl, 100), u1
	} else {
		lhit := alGet(xarErlEnvRmap(env), alStr(dict))
		dvar := func() any { if (!(lhit == nil)) { return lhit }; return xarErlVarBase(alStr(dict)) }()
		matom := xarErlAtomIdent(alStr(method), kw)
		return xarErlFmtDelim(alCat("(maps:get(", matom, ", ", dvar, "))("), ")", avals, lvl, 100), u1
	}
}

// Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Erlang, prepending runtime witness maps.
func xarT15ErlRenderGeneric(args any, env any, stbl any, lvl any) (any, any) {
	fn := alHead(args)
	dinfos := alHead(alTail(args))
	oargs := alTail(alTail(args))
	wvals := xarMapList(
		dinfos,
		func(di any) any {
			return xarT15ErlWitnessExpr(di, env, stbl)
		},
	)
	target := xarErlResolveCallTarget(alStr(fn), env, stbl)
	avals, u1 := xarErlExprList(oargs, env, stbl, nil)
	return xarErlFmtDelim(alCat(target, "("), ")", xarAppendFast(wvals, avals), lvl, 100), u1
}

// Validate that every field value type of an Alien record is `erlc`-safe inside a real Erlang `-type` attribute.
func xarT15ErlRecordSafeP(ty any, env any, stbl any, tpset any, safeSet any) bool {
	info := xarT15RecordInfo(ty, env, stbl)
	if (info == nil) {
		return nil
	} else {
		return xarAllP(
			alHead(info),
			func(f any) any {
				return xarErlTypeSafeP(xarT15RecordFieldType(f), env, stbl, tpset, safeSet)
			},
		)
	}
}

// Check whether a generic type parameter appears inside any field value type of an Alien record type.
func xarT15ErlRecordTvarUsedP(tp any, ty any) bool {
	info := xarT15RecordInfo(ty, nil, nil)
	if (info == nil) {
		return nil
	} else {
		return xarT15ErlAnyFieldUsesP(tp, alHead(info))
	}
}

// Tail-recursive check over record fields for type variable usage.
// local
func xarT15ErlAnyFieldUsesP(tp any, fs any) bool {
	if (!pairp(fs)) {
		return nil
	} else if alTruthy(xarErlTvarUsedP(tp, xarT15RecordFieldType(alHead(fs)))) {
		return true
	} else {
		return xarT15ErlAnyFieldUsesP(tp, alTail(fs))
	}
}

// Render a Wave-T15 trait in C++20 as a primary class template declaration `template <typename ...> struct Trait;`.
func xarT15CppRenderTrait(f any, env any, stbl any) string {
	traw, _ := xarTraitHdr(f)
	kw := xarEnvKw(env)
	cname := xarCppTraitNameIn(traw, env, stbl, kw)
	tps := xarMapList(
		xarT15TraitParams(f),
		func(p any) any {
			return stringDowncase(alStr(p))
		},
	)
	as := xarT15NatTraitAssocNames(f)
	tvars, _ := xarCppDisambigTparams(tps, kw, env, stbl, []any{cname})
	acmt := func() any {
		if (as == nil) {
			return ""
		} else {
			return alCat(" (associated types: ", stringJoin(
				xarMapList(
					as,
					func(a any) any {
						return xarCppPascalIdent(alStr(a), kw)
					},
				),
				", ",
			), ")")
		}
	}()
	return alCat("// Alien trait ", cname, xarCppFmtTparamsUse(tvars), acmt, "\n", xarCppFmtTparamsDecl(tvars, nil), "struct ", cname, ";\n\n")
}

// Build C++20 `requires` terms for a single T15 trait constraint `(Trait arg1 ... argN)` using `std::declval`.
// local
func xarT15CppT15ConstraintReq(c any, tf any, kw any, env any, stbl any, tpset any) string {
	tname := xarCppTraitNameIn(alStr(alHead(c)), env, stbl, kw)
	cargs := alTail(c)
	rargs := xarStripBlkCmtsList(xarCppRenderTypeList(cargs, kw, env, stbl, tpset, nil), nil)
	spec := alCat(tname, "<", stringJoin(rargs, ", "), ">")
	tps := func() any { if (tf == nil) { return nil }; return xarT15TraitParams(tf) }()
	as := xarT15NatTraitAssocNames(tf)
	bs0 := xarT15NatZipSubst(tps, cargs, map[any]any{})
	bs := xarT15CppAddAssocSubst(as, cargs, bs0)
	areqs := xarMapList(
		as,
		func(a any) any {
			return alCat("typename ", spec, "::", xarCppPascalIdent(alStr(a), kw), ";")
		},
	)
	mreqs := func() any {
		if (tf == nil) {
			return nil
		} else {
			return xarMapList(
				xarTraitMethods(tf),
				func(m any) any {
					return xarT15CppMethodReq(spec, m, bs, kw, env, stbl, tpset)
				},
			)
		}
	}()
	all := xarAppendFast(areqs, mreqs)
	if (all == nil) {
		return alCat("requires { sizeof(", spec, ") > 0; }")
	} else {
		return alCat("requires { ", stringJoin(all, " "), " }")
	}
}

// Map bare assoc names `elem` -> `(Elem cargs...)` so trait method signatures inside `requires` resolve cleanly.
// local
func xarT15CppAddAssocSubst(as any, cargs any, bs any) any {
	if (!pairp(as)) {
		return bs
	} else {
		return xarT15CppAddAssocSubst(
			alTail(as),
			cargs,
			alPut(bs, stringDowncase(alStr(alHead(as))), alCons(alHead(as), cargs)),
		)
	}
}

// Format one static method call check `Spec::m(std::declval<T1>(), ...);` for a C++20 `requires` expression.
// local
func xarT15CppMethodReq(spec string, m any, bs any, kw any, env any, stbl any, tpset any) string {
	mraw, params, _, _ := xarTraitMethodParts(m)
	mnm := xarCppSanitizeIdent(mraw, kw)
	dargs := xarMapList(
		params,
		func(p any) any {
			_, hasTy, ty := xarSplitTypedItem(p)
			ct := func() any { if alTruthy(hasTy) { return xarStripBlkCmts(xarCppRenderTypeTp(xarT15NatSubstTy(ty, bs), kw, env, stbl, tpset)) }; return "AlVal" }()
			return alCat("std::declval<", ct, ">()")
		},
	)
	return alCat(spec, "::", mnm, "(", stringJoin(dargs, ", "), ");")
}

// Render one `:where` constraint (equality or trait) into a C++20 boolean requirement term.
// local
func xarT15CppWhereTerm(c any, kw any, env any, stbl any, tpset any) string {
	if (pairp(c) && alEq(alHead(c), alSym("=")) && pairp(alTail(c)) && pairp(alTail(alTail(c)))) {
		return alCat("std::same_as<", xarStripBlkCmts(xarCppRenderTypeTp(alHead(alTail(c)), kw, env, stbl, tpset)), ", ", xarStripBlkCmts(xarCppRenderTypeTp(nth(2, c), kw, env, stbl, tpset)), ">")
	} else if pairp(c) {
		tf := xarT15NatTraitForm(alHead(c), env, stbl)
		if (alTruthy(xarT15TraitP(tf)) || pairp(alTail(alTail(c)))) {
			return xarT15CppT15ConstraintReq(c, tf, kw, env, stbl, tpset)
		} else {
			return alCat(xarCppTraitNameIn(alStr(alHead(c)), env, stbl, kw), "<", xarStripBlkCmts(xarCppRenderTypeTp(alHead(alTail(c)), kw, env, stbl, tpset)), ">")
		}
	} else {
		return "true"
	}
}

// Format a C++20 template header with `:where` and shorthand constraints, identical for both prototype and definition.
func xarT15CppTparamsDecl(hdr any, tvars any, bounds any, env any, stbl any, kw any, tpset any) string {
	cs := xarT15Where(hdr)
	bterms := func() any { if alTruthy(xarAnyBoundsP(bounds)) { return xarCppRequiresTerms(tvars, bounds, env, stbl, kw, nil) }; return nil }()
	wterms := xarMapList(
		cs,
		func(c any) any {
			return xarT15CppWhereTerm(c, kw, env, stbl, tpset)
		},
	)
	allTerms := xarAppendFast(bterms, wterms)
	tdecl := xarCppFmtTparamsDecl(tvars, nil)
	if (allTerms == nil) {
		return tdecl
	} else {
		return alCat(tdecl, "requires (", stringJoin(allTerms, " && "), ")\n")
	}
}

// Compute shared C++20 specialization header pieces for a T15 impl declaration and its out-of-line method definitions.
// local
func xarT15CppImplParts(f any, env any, stbl any) (any, any, any, any, any, any) {
	kw := xarEnvKw(env)
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	trait := xarT15ImplTrait(f)
	patterns := xarT15ImplTypes(f)
	tkey := xarResolveTraitKeyEnv(alStr(trait), env, stbl)
	tmod := xarTraitKeyMod(tkey, stbl)
	nsWrap := func() any { if ((cm == nil) && (!(tmod == nil))) { return xarCppFmtModPath(tmod, kw) }; return nil }()
	tname := func() any {
		if (!(nsWrap == nil)) {
			return xarPascalIdent(
				alMapGetOr(stbl, alCat("__trait_pascal_", tkey), xarTraitKeyBase(tkey, stbl)),
				kw,
			)
		} else {
			return xarCppTraitNameIn(alStr(trait), env, stbl, kw)
		}
	}()
	ivars := xarT15NatImplConsVars(f)
	icons := xarT15NatImplConsWhere(f)
	tvars, tpset := xarCppDisambigTparams(ivars, kw, env, stbl, []any{tname})
	stblIp := xarStblWithTpset(stbl, tpset)
	rterms := func() any {
		if (icons == nil) {
			return nil
		} else {
			return xarMapList(
				icons,
				func(c any) any {
					return xarT15CppWhereTerm(c, kw, env, stblIp, tpset)
				},
			)
		}
	}()
	tplHdr := func() any {
		if (tvars == nil) {
			return "template <>\n"
		} else if (rterms == nil) {
			return xarCppFmtTparamsDecl(tvars, nil)
		} else {
			return alCat(xarCppFmtTparamsDecl(tvars, nil), "requires (", stringJoin(rterms, " && "), ")\n")
		}
	}()
	ptys := xarStripBlkCmtsList(xarCppRenderTypeList(patterns, kw, env, stblIp, tpset, nil), nil)
	specTy := alCat(tname, "<", stringJoin(ptys, ", "), ">")
	return tplHdr, specTy, tvars, tpset, stblIp, nsWrap
}

// Format one `[[nodiscard]] static Ret method(Params...);` prototype inside a C++20 T15 specialization struct.
// local
func xarT15CppImplMemberProto(d any, env any, stbl any, tpset any) string {
	kw := xarEnvKw(env)
	mnm := xarCppSanitizeIdent(xarImplMemberName(d), kw)
	params := alHead(alTail(alTail(d)))
	rest := alTail(alTail(alTail(d)))
	modCtx := xarEnvToModCtx(env)
	hasRet, rawRet, _, _, _, _, _, body := xarSplitDefunPartsEv(rest, nil)
	retTyExpr, _, _ := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stbl, tpset, modCtx) }; return alValues(nil, nil, nil) }()
	pnames, ptypes, hasRest, _, _, env1 := xarCppBindParams(params, nil, env, stbl)
	inferredMv := func() any { if alTruthy(hasRet) { return 0 }; return xarCppBodyValuesArity(body) }()
	retAnn := func() any {
		if alTruthy(hasRet) {
			return xarCppRenderRetTypeTp(retTyExpr, kw, env1, stbl, tpset)
		} else if (inferredMv >= 2) {
			return xarCppTupleAlvalLoop(inferredMv, nil)
		} else {
			return "AlVal"
		}
	}()
	pstr := xarCppFmtParams(pnames, ptypes, hasRest, nil)
	return alCat("  [[nodiscard]] static ", retAnn, " ", mnm, "(", pstr, ");\n")
}

// Emit the C++20 specialization struct declaration (with `using Assoc = ...;` and static method prototypes) before `fn-fwds`.
func xarT15CppImplDecl(f any, env any, stbl any) string {
	kw := xarEnvKw(env)
	tplHdr, specTy, _, tpset, stblIp, nsWrap := xarT15CppImplParts(f, env, stbl)
	usings := bytesConcat(
		xarMapList(
			xarT15Assocs(f),
			func(a any) any {
				return alCat("  using ", xarCppPascalIdent(alStr(alHead(alTail(a))), kw), " = ", xarCppRenderTypeTp(nth(2, a), kw, env, stblIp, tpset), ";\n")
			},
		),
	)
	protos := bytesConcat(
		xarMapList(
			xarImplMembers(f),
			func(d any) any {
				return xarT15CppImplMemberProto(d, env, stblIp, tpset)
			},
		),
	)
	blk := alCat(tplHdr, "struct ", specTy, " {\n", usings, protos, "};\n\n")
	if (nsWrap == nil) {
		return blk
	} else {
		return alCat("namespace ", nsWrap, " {\n\n", blk, "}  // namespace ", nsWrap, "\n\n")
	}
}

// Emit C++20 T15 specialization struct declarations for every T15 impl in a scope before function forward decls.
func xarT15CppCollectImplDecls(forms any, env any, stbl any, acc any) string {
	if (!pairp(forms)) {
		return bytesConcat(reverse(acc))
	} else {
		f := alHead(forms)
		return xarT15CppCollectImplDecls(
			alTail(forms),
			env,
			stbl,
			func() any { if (alTruthy(xarImplFormP(f)) && alTruthy(xarT15ImplP(f, env, stbl))) { return alCons(xarT15CppImplDecl(f, env, stbl), acc) }; return acc }(),
		)
	}
}

// Render one out-of-line static member definition `Spec::method(...) { ... }` for a C++20 T15 impl.
// local
func xarT15CppImplMemberDef(d any, tplHdr string, specTy string, isParam bool, env0 any, stbl any, tpset any) string {
	kw := xarEnvKw(env0)
	mnm := xarCppSanitizeIdent(xarImplMemberName(d), kw)
	params := alHead(alTail(alTail(d)))
	rest := alTail(alTail(alTail(d)))
	modCtx := xarEnvToModCtx(env0)
	hasRet, rawRet, _, _, reqs0, ens0, decs, body := xarSplitDefunPartsEv(rest, nil)
	retTyExpr, hasRpred, rpred := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stbl, tpset, modCtx) }; return alValues(nil, nil, nil) }()
	pnames, ptypes, hasRest, paramReqs, _, env1 := xarCppBindParams(params, nil, env0, stbl)
	reqs := xarAppendFast(paramReqs, reqs0)
	ens := func() any { if alTruthy(hasRpred) { return alCons(rpred, ens0) }; return ens0 }()
	wantPs := func() any { if (params == nil) { return nil }; return xarCppParamRawSet(params, nil, map[any]any{}) }()
	muts0, used0 := xarCppCollectMutsAndUsed(body, wantPs, map[any]any{}, map[any]any{})
	muts := func() any { if (alLen(mapKeys(muts0)) == 0) { return nil }; return muts0 }()
	stblIn := alPut(alPut(xarCppStblInFn(stbl), "__cpp_muts", muts), "__cpp_cur_ret_ty", nil)
	stblFn0 := xarCppRecordParamTypes(pnames, ptypes, stblIn)
	stblFn := xarCppRecordParamLists(pnames, params, nil, env1, stblFn0)
	inferredMv := func() any { if alTruthy(hasRet) { return 0 }; return xarCppBodyValuesArity(body) }()
	multiRet := alOr(
		alAnd(hasRet, func() any { return xarCppMultiRetTyP(retTyExpr) }),
		func() any {
			return (inferredMv >= 2)
		},
	)
	retAnn := func() any {
		if alTruthy(hasRet) {
			return xarCppRenderRetTypeTp(retTyExpr, kw, env1, stblFn, tpset)
		} else if (inferredMv >= 2) {
			return xarCppTupleAlvalLoop(inferredMv, nil)
		} else {
			return "AlVal"
		}
	}()
	retMode := func() any { if (alEqual(retAnn, "AlVal") || (alLen(retAnn) == 0)) { return "ret" }; return "ret-typed" }()
	stblBody := func() any { if alEqual(retMode, "ret-typed") { return alPut(stblFn, "__cpp_cur_ret_ty", retAnn) }; return alPut(stblFn, "__cpp_cur_ret_ty", nil) }()
	used1 := func() any { if ((wantPs == nil) || (reqs == nil)) { return used0 }; return xarCppCollectFormRefsIn(reqs, wantPs, used0) }()
	used2 := func() any { if ((wantPs == nil) || (ens == nil)) { return used1 }; return xarCppCollectFormRefsIn(ens, wantPs, used1) }()
	usedSyms := func() any { if ((wantPs == nil) || (decs == nil)) { return used2 }; return xarCppCollectFormRefsIn(decs, wantPs, used2) }()
	decS := xarCppRenderContractComments(decs, "decreases", env1, stblFn, nil)
	reqS := xarCppRenderContractAsserts(reqs, "requires", env1, stblFn, nil)
	pstr := xarCppFmtParamsDef(pnames, ptypes, params, hasRest, usedSyms, nil)
	bstr := xarCppRenderStmts(body, retMode, 1, env1, stblBody, multiRet, nil)
	hdrPfx := func() any { if alTruthy(isParam) { return tplHdr }; return "" }()
	return alCat(hdrPfx, "[[nodiscard]] inline ", retAnn, " ", specTy, "::", mnm, "(", pstr, ") {\n", decS, reqS, func() any { if (ens == nil) { return "" }; return xarCppRenderContractComments(ens, "ensures", env1, stblFn, nil) }(), bstr, "}\n\n")
}

// Render the Pass-2 out-of-line static method definitions for a C++20 Wave-T15 impl specialization.
func xarT15CppRenderImpl(f any, env any, stbl any) string {
	tplHdr, specTy, tvars, tpset, stblIp, nsWrap := xarT15CppImplParts(f, env, stbl)
	isParam := (!(tvars == nil))
	defs := bytesConcat(
		xarMapList(
			xarImplMembers(f),
			func(d any) any {
				return xarT15CppImplMemberDef(d, tplHdr, specTy, isParam, env, stblIp, tpset)
			},
		),
	)
	if (nsWrap == nil) {
		return defs
	} else {
		return alCat("namespace ", nsWrap, " {\n\n", defs, "}  // namespace ", nsWrap, "\n\n")
	}
}

// Render a C++20 call argument list against expected raw Alien types when known.
// local
func xarT15CppRenderTypedArgs(args any, ftys any, env any, stbl any, acc any) any {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		ft := func() any { if pairp(ftys) { return alHead(ftys) }; return nil }()
		rty := func() any { if (ft == nil) { return nil }; return xarCppRenderType(ft, xarEnvKw(env), env, stbl) }()
		s := func() any { if (stringp(rty) && (alLen(rty) > 0)) { return xarCppRenderTypedExpr(alHead(args), rty, env, stbl) }; return xarCppRenderExpr(alHead(args), env, stbl) }()
		return xarT15CppRenderTypedArgs(
			alTail(args),
			func() any { if pairp(ftys) { return alTail(ftys) }; return nil }(),
			env,
			stbl,
			alCons(s, acc),
		)
	}
}

// Render a `(__xar_t15_call meta method arg...)` call in C++20 as `Trait<T1, ...>::method(args...)`.
func xarT15CppRenderCall(args any, env any, stbl any) string {
	meta := alHead(args)
	method := alHead(alTail(args))
	cargs := alTail(alTail(args))
	kw := xarEnvKw(env)
	trait := alHead(meta)
	tuple := nth(2, meta)
	tname := xarCppTraitNameIn(alStr(trait), env, stbl, kw)
	ttys := xarStripBlkCmtsList(xarCppRenderTypeList(tuple, kw, env, stbl, nil, nil), nil)
	raw := xarKeyBase(alStr(method))
	mname := xarCppSanitizeIdent(raw, kw)
	ftys := xarT15NatMethodFormalTys(trait, tuple, raw, env, stbl)
	vals := xarT15CppRenderTypedArgs(cargs, ftys, env, stbl, nil)
	return alCat(tname, "<", stringJoin(ttys, ", "), ">::", mname, "(", stringJoin(vals, ", "), ")")
}

// Match a declared return type AST against a rendered C++20 type string to bind template type variables.
// local
func xarT15CppMatchRetTy(pat any, actual string, vset any, bs any) any {
	ac := xarStripBlkCmts(actual)
	if (symbolp(pat) && alHas(vset, stringDowncase(alStr(pat)))) {
		return alPut(bs, stringDowncase(alStr(pat)), ac)
	} else if (pairp(pat) && symbolp(alHead(pat))) {
		hn := stringDowncase(alStr(alHead(pat)))
		lb := stringFind(ac, "<", 0)
		if ((lb > 0) && (alAt(ac, alWrap((alLen(ac) - 1))) == 62)) {
			return xarT15CppMatchRetList(alTail(pat), xarCppSplitTargs(alSub(ac, lb, alLen(ac))), vset, bs)
		} else {
			return bs
		}
	} else {
		return bs
	}
}

// Pairwise match of return-type AST arguments against split C++20 template argument strings.
// local
func xarT15CppMatchRetList(ps any, as any, vset any, bs any) any {
	if (pairp(ps) && pairp(as)) {
		return xarT15CppMatchRetList(
			alTail(ps),
			alTail(as),
			vset,
			xarT15CppMatchRetTy(alHead(ps), alHead(as), vset, bs),
		)
	} else {
		return bs
	}
}

// Deduce explicit `<T1, T2>` template arguments for a C++20 call to a `:where` generic with return-only type params.
func xarT15CppGenericTargs(hn string, rtyRes string, env any, stbl any) any {
	if ((stbl == nil) || (!stringp(rtyRes)) || (alLen(rtyRes) == 0)) {
		return nil
	} else {
		rmap := alGet(stbl, "__cpp_fn_t15_ret")
		cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
		low := stringDowncase(hn)
		entry := func() any {
			if (rmap == nil) {
				return nil
			} else {
				return alOr(
					func() any { if (cm == nil) { return nil }; return alGet(rmap, alCat(cm, "/", low)) }(),
					func() any {
						return alGet(rmap, low)
					},
				)
			}
		}()
		if (entry == nil) {
			return nil
		} else {
			vtps := alAt(entry, 0)
			retAst := alAt(entry, 1)
			vset := xarTparamStrsToSet(vtps, map[any]any{})
			bs := xarT15CppMatchRetTy(retAst, rtyRes, vset, map[any]any{})
			resolved := xarMapList(
				vtps,
				func(v any) any {
					return alGet(bs, v)
				},
			)
			if alTruthy(xarAllP(
				resolved,
				func(x any) any {
					return (stringp(x) && (alLen(x) > 0))
				},
			)) {
				return alCat("<", stringJoin(resolved, ", "), ">")
			} else {
				return nil
			}
		}
	}
}

// ---- Shared Swift/Kotlin Wave-T15 Helpers ----
// Locate the last `.` byte in a qualified target type name, or `-1` when unqualified.
// local
func xarT15SkLastDot(s string, i int64, n int64, best int64) int64 {
	if (i >= n) {
		return best
	} else {
		return xarT15SkLastDot(
			s,
			alWrap((i + 1)),
			n,
			func() any { if (alAt(s, i) == 46) { return i }; return best }(),
		)
	}
}

// Split a possibly module-qualified target type name into `(values "Mod." "Bare")` or `(values "" "Bare")`.
// local
func xarT15SkSplitQual(s string) (any, any) {
	n := alLen(s)
	d := xarT15SkLastDot(s, 0, n, -1)
	if (d < 0) {
		return "", s
	} else {
		return alSub(s, 0, alWrap((d + 1))), alSub(s, alWrap((d + 1)), n)
	}
}

// Join leading witness parameter declarations with an optional rendered user parameter string.
func xarT15SkJoinParams(wparams any, ustr string) string {
	if (wparams == nil) {
		return ustr
	} else if (alLen(ustr) == 0) {
		return stringJoin(wparams, ", ")
	} else {
		return alCat(stringJoin(wparams, ", "), ", ", ustr)
	}
}

// Trim one trailing blank line from a rendered method block inside a witness `enum`/`struct`/`object`/`class`.
// local
func xarT15SkTrimTrailNl(s string) string {
	n := alLen(s)
	if ((n >= 2) && (alAt(s, alWrap((n - 1))) == 10) && (alAt(s, alWrap((n - 2))) == 10)) {
		return alSub(s, 0, alWrap((n - 1)))
	} else {
		return s
	}
}

// Count non-equality trait constraints in a `:where` tail to size witness names cleanly.
// local
func xarT15SkCountWhereTraits(cs any, acc int64) int64 {
	if (!pairp(cs)) {
		return acc
	} else if alEq(caar(cs), alSym("=")) {
		return xarT15SkCountWhereTraits(alTail(cs), acc)
	} else {
		return xarT15SkCountWhereTraits(alTail(cs), alWrap((acc + 1)))
	}
}

// Collect lowercased raw parameter names of a function so witness value params never shadow them.
// local
func xarT15SkRawParamSet(params any, acc any) map[any]any {
	if (!pairp(params)) {
		return acc
	} else if (symbolp(alHead(params)) && alEqual(stringDowncase(alStr(alHead(params))), "&rest")) {
		return xarT15SkRawParamSet(alTail(params), acc)
	} else {
		psym, _, _, _, _ := xarSplitTypedParam(alHead(params))
		return xarT15SkRawParamSet(
			alTail(params),
			func() any { if symbolp(psym) { return alPut(acc, stringDowncase(alStr(psym)), true) }; return acc }(),
		)
	}
}

// Pick the first numbered candidate `<base><k>` absent from `taken`.
// local
func xarT15SkFreshNum(base string, k int64, taken any) string {
	cand := alCat(base, alStr(k))
	if alHas(taken, cand) {
		return xarT15SkFreshNum(base, alWrap((k + 1)), taken)
	} else {
		return cand
	}
}

// Allocate a fresh witness type or value identifier (`base` when sole constraint, else `<base><wi>`).
// local
func xarT15SkFreshW(base string, wi int64, nw int64, taken any) string {
	if ((nw == 1) && (!(alHas(taken, base)))) {
		return base
	} else {
		return xarT15SkFreshNum(base, wi, taken)
	}
}

// Compare two raw Alien type ASTs structurally with case-insensitive symbol matching.
// local
func xarT15SkTyEqP(a any, b any) bool {
	if (symbolp(a) && symbolp(b)) {
		return alEqual(stringDowncase(alStr(a)), stringDowncase(alStr(b)))
	} else if (pairp(a) && pairp(b)) {
		return (alTruthy(xarT15SkTyEqP(alHead(a), alHead(b))) && alTruthy(xarT15SkTyEqP(alTail(a), alTail(b))))
	} else {
		return alEqual(a, b)
	}
}

// Collect `(= proj target)` equality pairs from a `:where` constraint list.
// local
func xarT15SkCollectEqs(cs any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else if (pairp(alHead(cs)) &&
		alEq(caar(cs), alSym("=")) &&
		pairp(cdar(cs)) &&
		pairp(alTail(alTail(alHead(cs))))) {
		return xarT15SkCollectEqs(
			alTail(cs),
			alCons(alCons(alHead(alTail(alHead(cs))), nth(2, alHead(cs))), acc),
		)
	} else {
		return xarT15SkCollectEqs(alTail(cs), acc)
	}
}

// Look up an equality constraint binding for projection AST `ty`, or return `nil`.
// local
func xarT15SkFindEq(ty any, eqs any) any {
	if (!pairp(eqs)) {
		return nil
	} else if alTruthy(xarT15SkTyEqP(ty, caar(eqs))) {
		return cdar(eqs)
	} else {
		return xarT15SkFindEq(ty, alTail(eqs))
	}
}

// Merge an enclosing `stbl` type-parameter map with a declaration's own map (inner wins).
func xarT15SkMergeTpset(outer any, inner any) any {
	if (outer == nil) {
		return inner
	} else if (inner == nil) {
		return outer
	} else {
		return xarMergeMap(outer, inner)
	}
}

// Record a `let`/`let*` binding's declared or inferred raw Alien type in `stbl["__cur_var_tys"]`.
func xarT15SkBindVarTy(stbl any, sym any, hasTy any, ty any, rhs any) any {
	if ((stbl == nil) || (!symbolp(sym)) || alEqual(alStr(sym), "_")) {
		return stbl
	} else {
		ity := func() any { if alTruthy(hasTy) { return ty }; return xarT15Infer(rhs, stbl) }()
		vt := alMapGetOr(stbl, "__cur_var_tys", map[any]any{})
		return alPut(stbl, "__cur_var_tys", alPut(vt, stringDowncase(alStr(sym)), ity))
	}
}

// Resolve the canonical record field entry for `(get m ':k)` / `(get-or m ':k d)`, expanding aliases.
func xarT15SkRecordFieldFor(mExpr any, kExpr any, env any, stbl any) any {
	if (!(pairp(kExpr) &&
		alEq(alHead(kExpr), alSym("quote")) &&
		pairp(alTail(kExpr)) &&
		symbolp(alHead(alTail(kExpr))) &&
		alTruthy(stringEqAt(alStr(alHead(alTail(kExpr))), 0, ":")))) {
		return nil
	} else {
		mty0 := xarT15Infer(mExpr, stbl)
		mty := func() any { if (alTruthy(stbl) && symbolp(mty0)) { return xarExpandTyAlias(mty0, env, stbl, 8) }; return mty0 }()
		rinfo := func() any { if (mty == nil) { return nil }; return xarT15RecordInfo(mty, env, stbl) }()
		if (rinfo == nil) {
			return nil
		} else {
			return xarT15RecordField(rinfo, alHead(alTail(kExpr)))
		}
	}
}

// Format a single-line comment describing a T15 trait's `:super` constraints, or `""` when none exist.
// local
func xarT15SkSupersCmt(supers any, pad string) string {
	if (supers == nil) {
		return ""
	} else {
		items := xarMapList(
			supers,
			func(s any) any {
				return alCat(alStr(alHead(s)), "(", stringJoin(
					xarMapList(
						alTail(s),
						func(x any) any {
							return alStr(x)
						},
					),
					", ",
				), ")")
			},
		)
		return alCat(pad, "// supertraits: ", xarSanitizeComment(stringJoin(items, ", "), nil), "\n")
	}
}

// Find an impl's `(:type Name T)` entry matching lowercased associated type name `alow`.
// local
func xarT15SkFindAssocEntry(alow string, entries any) any {
	if (!pairp(entries)) {
		return nil
	} else if alEqual(stringDowncase(alStr(alHead(alTail(alHead(entries))))), alow) {
		return alHead(entries)
	} else {
		return xarT15SkFindAssocEntry(alow, alTail(entries))
	}
}

// Order an impl's associated type bindings to match its trait's declaration order.
// local
func xarT15SkOrderedAssocs(tf any, implAssocs any) any {
	decls := func() any { if (tf == nil) { return nil }; return xarT15Assocs(tf) }()
	if (decls == nil) {
		return implAssocs
	} else {
		return xarT15SkOrderAssocsLoop(decls, implAssocs, nil)
	}
}

// Tail-recursive alignment loop for `xar-t15-sk-ordered-assocs`.
// local
func xarT15SkOrderAssocsLoop(decls any, implAssocs any, acc any) any {
	if (!pairp(decls)) {
		return reverse(acc)
	} else {
		hit := xarT15SkFindAssocEntry(stringDowncase(alStr(alHead(alTail(alHead(decls))))), implAssocs)
		return xarT15SkOrderAssocsLoop(
			alTail(decls),
			implAssocs,
			func() any { if (hit == nil) { return acc }; return alCons(hit, acc) }(),
		)
	}
}

// Seed a set map from a list of string keys.
// local
func xarT15SkStrSet(xs any, acc any) map[any]any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xarT15SkStrSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// Extract a module qualifier prefix from a method symbol like `m/convert` when the trait name lacked one.
// local
func xarT15SkMethodModPfx(method any, lang string, env any, kw any) string {
	if (!symbolp(method)) {
		return ""
	} else {
		ms := alStr(method)
		sl := xarLastSlashLoop(ms, 0, alLen(ms), -1)
		if (sl <= 0) {
			return ""
		} else {
			mlow := stringDowncase(alSub(ms, 0, sl))
			cm := xarEnvCurmod(env)
			if ((!(cm == nil)) && alEqual(cm, mlow)) {
				return ""
			} else {
				return alCat(func() any { if alEqual(lang, "swift") { return xarSwModNs(mlow, kw) }; return xarKtModNs(mlow, kw) }(), ".")
			}
		}
	}
}

// Extract the base symbol name from a raw `impl` constraint entry (`a` or `(a Show ...)`).
// local
func xarT15SkConsSym(c any) any {
	if pairp(c) {
		return alHead(c)
	} else {
		return c
	}
}

// Format a `// requires: ...` note for parameterized impl shorthand bounds, or `""` when unconstrained.
// local
func xarT15SkRequiresCmt(consList any, tpset any, pad string) string {
	parts := xarT15SkReqParts(consList, tpset, nil)
	if (parts == nil) {
		return ""
	} else {
		return alCat(pad, "// requires: ", xarSanitizeComment(stringJoin(parts, ", "), nil), "\n")
	}
}

// Collect `A: Show` constraint strings from a parameterized impl's constraint list.
// local
func xarT15SkReqParts(cs any, tpset any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		if (pairp(c) && pairp(alTail(c))) {
			tv := alMapGetOr(tpset, stringDowncase(alStr(alHead(c))), alStr(alHead(c)))
			bs := stringJoin(
				xarMapList(
					alTail(c),
					func(b any) any {
						return alStr(b)
					},
				),
				" & ",
			)
			return xarT15SkReqParts(alTail(cs), tpset, alCons(alCat(tv, ": ", bs), acc))
		} else {
			return xarT15SkReqParts(alTail(cs), tpset, acc)
		}
	}
}

// ---- Swift Wave-T15 Support ----
// Render a typed Swift record field read (`(c[":host"] as! String)` or `(c[":timeout"] as? Int64)`), or `nil`.
func xarT15SwRecordGet(mExpr any, kExpr any, env any, stbl any) any {
	fld := xarT15SkRecordFieldFor(mExpr, kExpr, env, stbl)
	if (fld == nil) {
		return nil
	} else {
		opt := xarT15RecordOptionalP(fld)
		fty := xarT15RecordFieldType(fld)
		isOptTy := xarTyOptP(fty)
		bty := func() any { if alTruthy(isOptTy) { return alHead(alTail(fty)) }; return fty }()
		rty := xarStripBlkCmts(xarSwRenderTypeTp(bty, xarEnvKw(env), env, stbl, nil))
		recv := xarSwWrapRecv(xarSwRenderExpr(mExpr, env, stbl))
		ks := xarSwRenderExpr(kExpr, env, stbl)
		base := alCat(recv, "[", ks, "]")
		if (alEqual(rty, "Any") || alEqual(rty, "Any?")) {
			return base
		} else if (alTruthy(opt) || alTruthy(isOptTy)) {
			return alCat("(", base, " as? ", rty, ")")
		} else {
			return alCat("(", base, " as! ", rty, ")")
		}
	}
}

// Render a typed Swift record `get-or` read preserving presence semantics for optional nullable fields, or `nil`.
func xarT15SwRecordGetOr(mExpr any, kExpr any, dExpr any, env any, stbl any) any {
	fld := xarT15SkRecordFieldFor(mExpr, kExpr, env, stbl)
	if (fld == nil) {
		return nil
	} else {
		fty := xarT15RecordFieldType(fld)
		isOptTy := xarTyOptP(fty)
		bty := func() any { if alTruthy(isOptTy) { return alHead(alTail(fty)) }; return fty }()
		rty := xarStripBlkCmts(xarSwRenderTypeTp(bty, xarEnvKw(env), env, stbl, nil))
		recv := xarSwWrapRecv(xarSwRenderExpr(mExpr, env, stbl))
		ks := xarSwRenderExpr(kExpr, env, stbl)
		ds := xarSwRenderExpr(dExpr, env, stbl)
		if (alEqual(rty, "Any") || alEqual(rty, "Any?")) {
			return nil
		} else if alTruthy(isOptTy) {
			return alCat("(", recv, ".index(forKey: ", ks, ") != nil ? (", recv, "[", ks, "] as? ", rty, ") : ", ds, ")")
		} else {
			return alCat("(", recv, "[", ks, "] as? ", rty, " ?? ", ds, ")")
		}
	}
}

// Build the Swift witness type name (`Convert_i64_str` concrete, `ConvertPairStr` parameterized) with optional module prefix.
// local
func xarT15SwWitnessName(trait any, patterns any, isParam bool, declP bool, method any, env any, stbl any) string {
	kw := xarEnvKw(env)
	bareTr := alSym(xarKeyBase(alStr(trait)))
	tqual := xarSwLookupPascal(alStr(trait), env, stbl, kw)
	raw := xarT15WitnessRaw(bareTr, patterns)
	mpfx0, bare := xarT15SkSplitQual(tqual)
	mpfx := func() any {
		if alTruthy(declP) {
			return ""
		} else if (alLen(mpfx0) > 0) {
			return mpfx0
		} else {
			return xarT15SkMethodModPfx(method, "swift", env, kw)
		}
	}()
	if alTruthy(isParam) {
		return alCat(mpfx, xarSwPascalIdent(raw, kw))
	} else {
		plen := alLen(xarLabelIdent(alStr(bareTr)))
		suf := func() any { if (plen < alLen(raw)) { return alSub(raw, plen, alLen(raw)) }; return "" }()
		return alCat(mpfx, bare, suf)
	}
}

// Render a Swift concrete or generic witness type expression (`Convert_i64_str` or `ConvertPairStr<Int64, String>`).
// local
func xarT15SwWitnessType(trait any, patterns any, implTypes any, method any, env any, stbl any) string {
	base := xarT15SwWitnessName(trait, patterns, pairp(implTypes), nil, method, env, stbl)
	if pairp(implTypes) {
		targs := xarSwRenderTypeList(implTypes, xarEnvKw(env), env, stbl, nil, nil)
		return alCat(base, "<", stringJoin(targs, ", "), ">")
	} else {
		return base
	}
}

// Match a projection's owning trait and arguments against active Swift witness constraints in `stbl`.
// local
func xarT15SwMatchWitness(wlist any, owner string, projArgs any, exactOnly any) any {
	if (!pairp(wlist)) {
		return nil
	} else {
		w := alHead(wlist)
		wkey := alAt(w, 1)
		sameTr := (alEqual(wkey, owner) || alEqual(xarKeyBase(wkey), xarKeyBase(owner)))
		if (alTruthy(sameTr) && ((!alTruthy(exactOnly)) || alTruthy(xarT15SkTyEqP(alAt(w, 2), projArgs)))) {
			return alAt(w, 0)
		} else {
			return xarT15SwMatchWitness(alTail(wlist), owner, projArgs, exactOnly)
		}
	}
}

// Render a Wave-T15 associated type projection in Swift (`Elem` inside its protocol, `W.Elem` in generic scope).
func xarT15SwRenderProjection(ty any, kw any, env any, stbl any, effTp any) string {
	alow := xarKeyBase(stringDowncase(alStr(alHead(ty))))
	apas := xarSwPascalIdent(xarKeyBase(alStr(alHead(ty))), kw)
	if ((!(effTp == nil)) && alHas(effTp, alow)) {
		return alNarrow[string](alGet(effTp, alow))
	} else {
		owner := xarT15ProjectionTrait(ty, stbl)
		okey := func() any { if (owner == nil) { return "" }; return stringDowncase(alStr(owner)) }()
		wlist := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__sw_t15_wlist") }()
		hit := alOr(
			xarT15SwMatchWitness(wlist, okey, alTail(ty), true),
			func() any {
				return xarT15SwMatchWitness(wlist, okey, alTail(ty), nil)
			},
		)
		if (!(hit == nil)) {
			return alCat(hit, ".", apas)
		} else {
			return xarT15ProjectionParam(ty)
		}
	}
}

// Emit `associatedtype` lines for a Swift T15 protocol's own type parameters.
// local
func xarT15SwTpAssocLines(tvars any, lvl int64, acc any) string {
	if (!pairp(tvars)) {
		return bytesConcat(reverse(acc))
	} else {
		return xarT15SwTpAssocLines(
			alTail(tvars),
			lvl,
			alCons(alCat(xarSwIndent(lvl), "associatedtype ", alHead(tvars), "\n"), acc),
		)
	}
}

// Emit `associatedtype` lines (with optional protocol bounds) for a trait's `(:type ...)` entries.
// local
func xarT15SwAssocLines(assocs any, lvl int64, env any, stbl any, kw any, acc any) string {
	if (!pairp(assocs)) {
		return bytesConcat(reverse(acc))
	} else {
		a := alHead(assocs)
		aname := xarSwPascalIdent(alStr(alHead(alTail(a))), kw)
		bs := xarMapList(
			alTail(alTail(a)),
			func(b any) any {
				return xarSwLookupPascal(alStr(b), env, stbl, kw)
			},
		)
		bsuf := func() any { if (bs == nil) { return "" }; return alCat(": ", stringJoin(bs, " & ")) }()
		return xarT15SwAssocLines(
			alTail(assocs),
			lvl,
			env,
			stbl,
			kw,
			alCons(alCat(xarSwIndent(lvl), "associatedtype ", aname, bsuf, "\n"), acc),
		)
	}
}

// Register a trait's associated type names in `tpset` so bare `Elem` resolves inside protocol method signatures.
// local
func xarT15SwBindAssocsTp(assocs any, kw any, tpset any) map[any]any {
	if (!pairp(assocs)) {
		return tpset
	} else {
		nm := alStr(alHead(alTail(alHead(assocs))))
		apas := xarSwPascalIdent(nm, kw)
		return xarT15SwBindAssocsTp(alTail(assocs), kw, alPut(tpset, stringDowncase(nm), apas))
	}
}

// Render `static func` requirement lines for a Swift T15 witness protocol.
// local
func xarT15SwTraitMethods(ms any, lvl int64, env any, stbl any, kw any, tpset any, acc any) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		pn, pt, _, _, _, _ := xarSwBindParams(params, nil, env, stbl)
		rty := func() any { if alTruthy(hasRet) { return xarSwRenderTypeTp(ret, kw, env, stbl, tpset) }; return "Any" }()
		return xarT15SwTraitMethods(
			alTail(ms),
			lvl,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(xarSwIndent(lvl), "static func ", xarSwSanitizeIdent(mraw, kw), "(", xarSwFmtFnParams(pn, pt, nil, nil), ") -> ", rty, "\n"), acc),
		)
	}
}

// Render a multi-parameter or associated-type `(trait ...)` as a Swift witness `protocol`.
func xarT15SwRenderTrait(f any, lvl int64, env any, stbl any) string {
	traw, _ := xarTraitHdr(f)
	kw := xarEnvKw(env)
	pad := xarSwIndent(lvl)
	tname := xarSwLookupPascal(traw, env, stbl, kw)
	tps := xarTparamStrs(xarT15TraitParams(f), nil)
	assocs := xarT15Assocs(f)
	scmt := xarT15SkSupersCmt(xarTraitSupers(f), pad)
	tvars, tpset0 := xarDisambigTparams(tps, kw, true)
	tpset := xarT15SwBindAssocsTp(
		assocs,
		kw,
		func() any { if (tpset0 == nil) { return map[any]any{} }; return tpset0 }(),
	)
	stblTp := xarStblWithTpset(stbl, tpset)
	blvl := alWrap((lvl + 1))
	return alCat(scmt, pad, "protocol ", tname, " {\n", xarT15SwTpAssocLines(tvars, blvl, nil), xarT15SwAssocLines(assocs, blvl, env, stbl, kw, nil), xarT15SwTraitMethods(xarTraitMethods(f), blvl, env, stblTp, kw, tpset, nil), pad, "}\n\n")
}

// Keep only non-T15 protocol bounds for Swift generic witness struct constraints (`A: Show`).
// local
func xarT15SwFilterProtoBounds(bs any, env any, stbl any, kw any, acc any) any {
	if (!pairp(bs)) {
		return reverse(acc)
	} else {
		braw := alStr(alHead(bs))
		tf := xarTraitFormOf(xarResolveTraitKeyEnv(braw, env, stbl), stbl)
		return xarT15SwFilterProtoBounds(
			alTail(bs),
			env,
			stbl,
			kw,
			func() any { if ((!(tf == nil)) && alTruthy(xarT15TraitP(tf))) { return acc }; return alCons(xarSwLookupPascal(braw, env, stbl, kw), acc) }(),
		)
	}
}

// Build disambiguated Swift generic parameter declarations for a parameterized witness `struct`.
// local
func xarT15SwImplTparamsLoop(cs any, taken any, kw any, env any, stbl any, accD any, accTp any) (any, any) {
	if (!pairp(cs)) {
		return reverse(accD), accTp
	} else {
		c := alHead(cs)
		low := stringDowncase(alStr(xarT15SkConsSym(c)))
		base := xarSwPascalIdent(low, kw)
		tv := func() any { if alHas(taken, base) { return xarTparamFresh(base, 2, taken) }; return base }()
		bs := func() any { if (pairp(c) && pairp(alTail(c))) { return xarT15SwFilterProtoBounds(alTail(c), env, stbl, kw, nil) }; return nil }()
		decl := func() any { if (bs == nil) { return tv }; return alCat(tv, ": ", stringJoin(bs, " & ")) }()
		return xarT15SwImplTparamsLoop(
			alTail(cs),
			alPut(taken, tv, true),
			kw,
			env,
			stbl,
			alCons(decl, accD),
			alPut(accTp, low, tv),
		)
	}
}

// Emit `typealias Name = Type` lines pairing protocol associatedtype names with impl types.
// local
func xarT15SwTypealiasLines(anames any, tys any, lvl int64, kw any, env any, stbl any, tpset any, acc any) string {
	if ((!pairp(anames)) || (!pairp(tys))) {
		return bytesConcat(reverse(acc))
	} else {
		rhs := xarSwRenderTypeTp(alHead(tys), kw, env, stbl, tpset)
		return xarT15SwTypealiasLines(
			alTail(anames),
			alTail(tys),
			lvl,
			kw,
			env,
			stbl,
			tpset,
			alCons(alCat(xarSwIndent(lvl), "typealias ", alHead(anames), " = ", rhs, "\n"), acc),
		)
	}
}

// Emit `typealias Elem = Type` lines for an impl's `(:type Name T)` bindings.
// local
func xarT15SwAssocBindings(assocs any, lvl int64, kw any, env any, stbl any, tpset any, acc any) string {
	if (!pairp(assocs)) {
		return bytesConcat(reverse(acc))
	} else {
		a := alHead(assocs)
		aname := xarSwPascalIdent(alStr(alHead(alTail(a))), kw)
		rhs := xarSwRenderTypeTp(nth(2, a), kw, env, stbl, tpset)
		return xarT15SwAssocBindings(
			alTail(assocs),
			lvl,
			kw,
			env,
			stbl,
			tpset,
			alCons(alCat(xarSwIndent(lvl), "typealias ", aname, " = ", rhs, "\n"), acc),
		)
	}
}

// Render each method of a Swift T15 witness `enum`/`struct` as a `static func`.
// local
func xarT15SwImplMethods(ds any, lvl int64, env any, stbl any, acc any) string {
	if (!pairp(ds)) {
		return xarT15SkTrimTrailNl(bytesConcat(reverse(acc)))
	} else {
		return xarT15SwImplMethods(
			alTail(ds),
			lvl,
			env,
			stbl,
			alCons(xarSwRenderDefunEnv(alHead(ds), "pub", lvl, true, env, stbl), acc),
		)
	}
}

// Render a Wave-T15 `(impl ...)` as a Swift witness `enum` (concrete) or generic `struct` (parameterized).
func xarT15SwRenderImpl(f any, lvl int64, env any, stbl any) string {
	kw := xarEnvKw(env)
	pad := xarSwIndent(lvl)
	traitSym := xarT15ImplTrait(f)
	tname := xarSwLookupPascal(alStr(traitSym), env, stbl, kw)
	tf := xarTraitFormOf(xarResolveTraitKeyEnv(alStr(traitSym), env, stbl), stbl)
	implTys := xarT15ImplTypes(f)
	consList := xarImplCons(f)
	isParam := pairp(consList)
	wname := xarT15SwWitnessName(traitSym, implTys, isParam, true, nil, env, stbl)
	tfTps := func() any { if (tf == nil) { return nil }; return xarTparamStrs(xarT15TraitParams(tf), nil) }()
	assocs := xarT15SkOrderedAssocs(tf, xarT15Assocs(f))
	blvl := alWrap((lvl + 1))
	protoTvs, _ := xarDisambigTparams(tfTps, kw, true)
	taken0 := xarT15SkStrSet(
		xarAppendFast(
			protoTvs,
			xarMapList(
				assocs,
				func(a any) any {
					return xarSwPascalIdent(alStr(alHead(alTail(a))), kw)
				},
			),
		),
		map[any]any{},
	)
	idecls, implTp := func() any { if alTruthy(isParam) { return xarT15SwImplTparamsLoop(consList, taken0, kw, env, stbl, nil, map[any]any{}) }; return alValues(nil, nil) }()
	tdecl := func() any { if (idecls == nil) { return "" }; return alCat("<", stringJoin(idecls, ", "), ">") }()
	kwDecl := func() any { if alTruthy(isParam) { return "struct " }; return "enum " }()
	stblIm := xarStblWithTpset(stbl, implTp)
	return alCat(pad, kwDecl, wname, tdecl, ": ", tname, " {\n", xarT15SwTypealiasLines(protoTvs, implTys, blvl, kw, env, stblIm, implTp, nil), xarT15SwAssocBindings(assocs, blvl, kw, env, stblIm, implTp, nil), xarT15SwImplMethods(xarImplMembers(f), blvl, env, stblIm, nil), pad, "}\n\n")
}

// Build `W.A == A`, `W.B == B` Swift `where` equalities pairing a protocol's associatedtypes with constraint args.
// local
func xarT15SwWhereTraitEqs(wname string, protoTvs any, cargs any, kw any, env any, stbl any, tpset any, acc any) any {
	if ((!pairp(protoTvs)) || (!pairp(cargs))) {
		return reverse(acc)
	} else {
		rhs := xarSwRenderTypeTp(alHead(cargs), kw, env, stbl, tpset)
		return xarT15SwWhereTraitEqs(
			wname,
			alTail(protoTvs),
			alTail(cargs),
			kw,
			env,
			stbl,
			tpset,
			alCons(alCat(wname, ".", alHead(protoTvs), " == ", rhs), acc),
		)
	}
}

// Walk `:where` trait constraints to synthesize Swift witness type/value parameters, `where` clauses, and lookup tables.
// local
func xarT15SwPrepWhereLoop(cs any, wi int64, nw int64, takenT any, takenV any, tpset any, env any, stbl any, wtps any, wps any, wcls any, dmap any, wlist any) (any, any, any, any, any) {
	if (!pairp(cs)) {
		return reverse(wtps), reverse(wps), reverse(wcls), dmap, reverse(wlist)
	} else {
		c := alHead(cs)
		if alEq(alHead(c), alSym("=")) {
			return xarT15SwPrepWhereLoop(
				alTail(cs),
				wi,
				nw,
				takenT,
				takenV,
				tpset,
				env,
				stbl,
				wtps,
				wps,
				wcls,
				dmap,
				wlist,
			)
		} else {
			kw := xarEnvKw(env)
			traw := alStr(alHead(c))
			pname := xarSwLookupPascal(traw, env, stbl, kw)
			tkey := xarResolveTraitKeyEnv(traw, env, stbl)
			tf := xarTraitFormOf(tkey, stbl)
			wty := xarT15SkFreshW("W", wi, nw, takenT)
			wval := xarT15SkFreshW("w", wi, nw, takenV)
			tfTps := func() any { if (tf == nil) { return nil }; return xarTparamStrs(xarT15TraitParams(tf), nil) }()
			protoTvs, _ := xarDisambigTparams(tfTps, kw, true)
			eqs := xarT15SwWhereTraitEqs(wty, protoTvs, alTail(c), kw, env, stbl, tpset, nil)
			wcls2 := xarRevAppend(eqs, wcls)
			dmap2 := alPut(dmap, alCat("__xar_w", alStr(wi)), []any{wty, wval})
			wlist2 := alCons([]any{wty, tkey, alTail(c)}, wlist)
			return xarT15SwPrepWhereLoop(
				alTail(cs),
				alWrap((wi + 1)),
				nw,
				alPut(takenT, wty, true),
				alPut(takenV, wval, true),
				tpset,
				env,
				stbl,
				alCons(alCat(wty, ": ", pname), wtps),
				alCons(alCat("_ ", wval, ": ", wty, ".Type"), wps),
				wcls2,
				dmap2,
				wlist2,
			)
		}
	}
}

// Append rendered `(= proj target)` equalities (`W.Elem == Int64`) to a Swift `where` clause list.
// local
func xarT15SwEqClauses(eqs any, kw any, env any, stbl any, tpset any, acc any) any {
	if (!pairp(eqs)) {
		return reverse(acc)
	} else {
		p := alHead(eqs)
		ls := xarSwRenderTypeTp(alHead(p), kw, env, stbl, tpset)
		rs := xarSwRenderTypeTp(alTail(p), kw, env, stbl, tpset)
		return xarT15SwEqClauses(alTail(eqs), kw, env, stbl, tpset, alCons(alCat(ls, " == ", rs), acc))
	}
}

// Prepare Swift `:where` witness generics, leading witness parameters, `where` clause suffix, and scoped `stbl`.
func xarT15SwPrepWhere(whereCs any, tvars any, rawParams any, tpset any, env any, stbl any) (any, any, any, any) {
	if (whereCs == nil) {
		return tvars, nil, "", stbl
	} else {
		nw := xarT15SkCountWhereTraits(whereCs, 0)
		takenT := xarT15SkStrSet(tvars, map[any]any{})
		takenV := xarT15SkRawParamSet(rawParams, map[any]any{})
		wtps, wps, wcls0, dmap, wlist := xarT15SwPrepWhereLoop(
	whereCs,
	0,
	nw,
	takenT,
	takenV,
	tpset,
	env,
	stbl,
	nil,
	nil,
	nil,
	map[any]any{},
	nil,
)
		stblW := alPut(alPut(stbl, "__sw_t15_dict_map", dmap), "__sw_t15_wlist", wlist)
		eqs := xarT15SkCollectEqs(whereCs, nil)
		eqCls := xarT15SwEqClauses(eqs, xarEnvKw(env), env, stblW, tpset, nil)
		allCls := xarAppendFast(wcls0, eqCls)
		wstr := func() any { if (allCls == nil) { return "" }; return alCat(" where ", stringJoin(allCls, ", ")) }()
		return xarAppendFast(tvars, wtps), wps, wstr, stblW
	}
}

// Render a Wave-T15 static or scoped witness method call in Swift (`Convert_i64_str.convert(x)` or `W.convert(x)`).
func xarT15SwRenderCall(args any, env any, stbl any) string {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return "nil"
	} else {
		info := alHead(args)
		method := alHead(alTail(args))
		cargs := xarSwRenderExprList(alTail(alTail(args)), env, stbl, nil)
		kw := xarEnvKw(env)
		mname := xarSwSanitizeIdent(xarKeyBase(alStr(method)), kw)
		dict := nth(4, info)
		dmap := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__sw_t15_dict_map") }()
		recv := func() any {
			if (!(dict == nil)) {
				hit := func() any { if (dmap == nil) { return nil }; return alGet(dmap, alStr(dict)) }()
				if (!(hit == nil)) {
					return alAt(hit, 0)
				} else {
					return xarSwPascalIdent(alStr(dict), kw)
				}
			} else {
				return xarT15SwWitnessType(nth(0, info), nth(1, info), nth(3, info), method, env, stbl)
			}
		}()
		return xarFmtDelim(alCat(recv, ".", mname, "("), ")", cargs, "    ", nil, 96)
	}
}

// Render one Swift witness metatype argument (`Convert_i64_str.self`, `SeqList<Int64>.self`, or scoped `w`).
// local
func xarT15SwWitnessArg(wi any, fn any, env any, stbl any) string {
	dict := nth(4, wi)
	dmap := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__sw_t15_dict_map") }()
	if (!(dict == nil)) {
		hit := func() any { if (dmap == nil) { return nil }; return alGet(dmap, alStr(dict)) }()
		if (!(hit == nil)) {
			return alAt(hit, 1)
		} else {
			return xarSwSanitizeIdent(alStr(dict), xarEnvKw(env))
		}
	} else {
		return alCat(xarT15SwWitnessType(nth(0, wi), nth(1, wi), nth(3, wi), fn, env, stbl), ".self")
	}
}

// Render a call to a Swift constrained generic injecting witness metatype arguments before user arguments.
func xarT15SwRenderGenericCall(args any, env any, stbl any) string {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return "nil"
	} else {
		fn := alHead(args)
		infos := alHead(alTail(args))
		wargs := xarMapList(
			infos,
			func(wi any) any {
				return xarT15SwWitnessArg(wi, fn, env, stbl)
			},
		)
		uargs := xarSwRenderExprList(alTail(alTail(args)), env, stbl, nil)
		fname := xarSwEnvLookup(alStr(fn), env, stbl)
		return xarFmtDelim(alCat(fname, "("), ")", xarAppendFast(wargs, uargs), "    ", nil, 96)
	}
}

// ---- Kotlin Wave-T15 Support ----
// Check whether an expression is a Kotlin `Int`-returning length call needing `.toLong()` in `Long` return position.
func xarT15KtLenCallP(expr any) bool {
	return (pairp(expr) &&
		symbolp(alHead(expr)) &&
		(xarProperListLen(alTail(expr)) == 1) &&
		alTruthy(func() any {
			hn := alStr(alHead(expr))
			return (alEqual(hn, "len") ||
				alEqual(hn, "string-length") ||
				alEqual(hn, "vec-len") ||
				alEqual(hn, "map-len") ||
				alEqual(hn, "length") ||
				alEqual(hn, "i64-vec-len") ||
				alEqual(hn, "f64-vec-len") ||
				alEqual(hn, "i32-vec-len") ||
				alEqual(hn, "f32-vec-len") ||
				alEqual(hn, "u8-vec-len"))
		}()))
}

// Render a typed Kotlin record field read (`(c[":host"] as String)` or `(c[":timeout"] as? Long)`), or `nil`.
func xarT15KtRecordGet(mExpr any, kExpr any, env any, stbl any) any {
	fld := xarT15SkRecordFieldFor(mExpr, kExpr, env, stbl)
	if (fld == nil) {
		return nil
	} else {
		opt := xarT15RecordOptionalP(fld)
		fty := xarT15RecordFieldType(fld)
		isOptTy := xarTyOptP(fty)
		bty := func() any { if alTruthy(isOptTy) { return alHead(alTail(fty)) }; return fty }()
		rty := xarStripBlkCmts(xarKtRenderTypeTp(bty, xarEnvKw(env), env, stbl, nil))
		recv := xarKtWrapRecv(xarKtRenderExpr(mExpr, env, stbl))
		ks := xarKtRenderExpr(kExpr, env, stbl)
		base := alCat(recv, "[", ks, "]")
		if (alEqual(rty, "Any") || alEqual(rty, "Any?")) {
			return base
		} else if (alTruthy(opt) || alTruthy(isOptTy)) {
			return alCat("(", base, " as? ", rty, ")")
		} else {
			return alCat("(", base, " as ", rty, ")")
		}
	}
}

// Render a typed Kotlin record `get-or` read preserving presence semantics for optional fields, or `nil`.
func xarT15KtRecordGetOr(mExpr any, kExpr any, dExpr any, env any, stbl any) any {
	fld := xarT15SkRecordFieldFor(mExpr, kExpr, env, stbl)
	if (fld == nil) {
		return nil
	} else {
		fty := xarT15RecordFieldType(fld)
		isOptTy := xarTyOptP(fty)
		bty := func() any { if alTruthy(isOptTy) { return alHead(alTail(fty)) }; return fty }()
		rty := xarStripBlkCmts(xarKtRenderTypeTp(bty, xarEnvKw(env), env, stbl, nil))
		recv := xarKtWrapRecv(xarKtRenderExpr(mExpr, env, stbl))
		ks := xarKtRenderExpr(kExpr, env, stbl)
		ds := xarKtRenderExpr(dExpr, env, stbl)
		if (alEqual(rty, "Any") || alEqual(rty, "Any?")) {
			return nil
		} else if alTruthy(isOptTy) {
			return alCat("(if (", recv, ".containsKey(", ks, ")) (", recv, "[", ks, "] as? ", rty, ") else ", ds, ")")
		} else {
			return alCat("(if (", recv, ".containsKey(", ks, ")) (", recv, "[", ks, "] as ", rty, ") else ", ds, ")")
		}
	}
}

// Build the Kotlin witness type name (`ConvertI64Str`, `ConvertPairStr`, `SeqList`) with optional module prefix.
// local
func xarT15KtWitnessName(trait any, patterns any, declP bool, method any, env any, stbl any) string {
	kw := xarEnvKw(env)
	bareTr := alSym(xarKeyBase(alStr(trait)))
	tqual := xarKtLookupPascal(alStr(trait), env, stbl, kw)
	raw := xarT15WitnessRaw(bareTr, patterns)
	mpfx0, _ := xarT15SkSplitQual(tqual)
	mpfx := func() any {
		if alTruthy(declP) {
			return ""
		} else if (alLen(mpfx0) > 0) {
			return mpfx0
		} else {
			return xarT15SkMethodModPfx(method, "kotlin", env, kw)
		}
	}()
	return alCat(mpfx, xarKtPascalIdent(raw, kw))
}

// Render a Kotlin witness expression (`ConvertI64Str`, `SeqList<Long>()`, or scoped `w`).
// local
func xarT15KtWitnessExpr(wi any, method any, env any, stbl any) string {
	dict := nth(4, wi)
	kw := xarEnvKw(env)
	dmap := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__kt_t15_dict_map") }()
	if (!(dict == nil)) {
		hit := func() any { if (dmap == nil) { return nil }; return alGet(dmap, alStr(dict)) }()
		if (!(hit == nil)) {
			return hit
		} else {
			return xarKtSanitizeIdent(alStr(dict), kw)
		}
	} else {
		base := xarT15KtWitnessName(nth(0, wi), nth(1, wi), nil, method, env, stbl)
		ity := nth(3, wi)
		if pairp(ity) {
			targs := xarKtRenderTypeList(ity, kw, env, stbl, nil, nil)
			return alCat(base, "<", stringJoin(targs, ", "), ">()")
		} else {
			return base
		}
	}
}

// Render a Wave-T15 associated type projection in Kotlin (`Elem` inside interface, target on `=`, else `ElemC`).
func xarT15KtRenderProjection(ty any, kw any, env any, stbl any, effTp any) string {
	alow := xarKeyBase(stringDowncase(alStr(alHead(ty))))
	if ((!(effTp == nil)) && alHas(effTp, alow)) {
		return alNarrow[string](alGet(effTp, alow))
	} else {
		eqs := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__kt_t15_eqs") }()
		hit := func() any { if (eqs == nil) { return nil }; return xarT15SkFindEq(ty, eqs) }()
		if (!(hit == nil)) {
			return xarKtRenderTypeTp(hit, kw, env, stbl, effTp)
		} else {
			return xarT15ProjectionParam(ty)
		}
	}
}

// Format a comment noting any bounds declared on a trait's `(:type ...)` entries for Kotlin.
// local
func xarT15KtAssocBoundsCmt(assocs any, pad string, acc any) string {
	if (!pairp(assocs)) {
		return bytesConcat(reverse(acc))
	} else {
		a := alHead(assocs)
		bs := alTail(alTail(a))
		return xarT15KtAssocBoundsCmt(
			alTail(assocs),
			pad,
			func() any {
				if (bs == nil) {
					return acc
				} else {
					return alCons(alCat(pad, "// assoc ", xarSanitizeComment(alStr(alHead(alTail(a))), nil), ": ", xarSanitizeComment(
						stringJoin(
							xarMapList(
								bs,
								func(b any) any {
									return alStr(b)
								},
							),
							", ",
						),
						nil,
					), "\n"), acc)
				}
			}(),
		)
	}
}

// Render a multi-parameter or associated-type `(trait ...)` as a Kotlin `interface<A, B, Elem>`.
func xarT15KtRenderTrait(f any, lvl int64, env any, stbl any) string {
	traw, _ := xarTraitHdr(f)
	kw := xarEnvKw(env)
	pad := xarKtIndent(lvl)
	tname := xarKtLookupPascal(traw, env, stbl, kw)
	tps := xarTparamStrs(xarT15TraitParams(f), nil)
	assocs := xarT15Assocs(f)
	atps := xarMapList(
		assocs,
		func(a any) any {
			return stringDowncase(alStr(alHead(alTail(a))))
		},
	)
	scmt := xarT15SkSupersCmt(xarTraitSupers(f), pad)
	acmt := xarT15KtAssocBoundsCmt(assocs, pad, nil)
	tvars, tpset := xarDisambigTparams(xarAppendFast(tps, atps), kw, true)
	stblTp := xarStblWithTpset(stbl, tpset)
	tdecl := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	return alCat(scmt, acmt, pad, "interface ", tname, tdecl, " {\n", xarKtTraitMethods(xarTraitMethods(f), alWrap((lvl + 1)), env, stblTp, kw, tpset, nil), pad, "}\n\n")
}

// Render each method of a Kotlin T15 witness `object`/`class` as an `override fun`.
// local
func xarT15KtImplMethods(ds any, lvl int64, env any, stbl any, acc any) string {
	if (!pairp(ds)) {
		return xarT15SkTrimTrailNl(bytesConcat(reverse(acc)))
	} else {
		return xarT15KtImplMethods(
			alTail(ds),
			lvl,
			env,
			stbl,
			alCons(xarKtRenderDefunEnv(alHead(ds), "override", lvl, env, stbl), acc),
		)
	}
}

// Render a Wave-T15 `(impl ...)` as a Kotlin `object` (concrete) or generic `class` (parameterized).
func xarT15KtRenderImpl(f any, lvl int64, env any, stbl any) string {
	kw := xarEnvKw(env)
	pad := xarKtIndent(lvl)
	traitSym := xarT15ImplTrait(f)
	tname := xarKtLookupPascal(alStr(traitSym), env, stbl, kw)
	tf := xarTraitFormOf(xarResolveTraitKeyEnv(alStr(traitSym), env, stbl), stbl)
	implTys := xarT15ImplTypes(f)
	consList := xarImplCons(f)
	isParam := pairp(consList)
	wname := xarT15KtWitnessName(traitSym, implTys, true, nil, env, stbl)
	assocs := xarT15SkOrderedAssocs(tf, xarT15Assocs(f))
	atys := xarMapList(
		assocs,
		func(a any) any {
			return nth(2, a)
		},
	)
	rawTps := func() any { if alTruthy(isParam) { return xarTparamStrs(xarMapList(consList, xarT15SkConsSym), nil) }; return nil }()
	tvars, implTp := xarDisambigTparams(rawTps, kw, true)
	stblIm := xarStblWithTpset(stbl, implTp)
	iargs := xarKtRenderTypeList(xarAppendFast(implTys, atys), kw, env, stblIm, implTp, nil)
	tdecl := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	rcmt := func() any {
		if alTruthy(isParam) {
			return xarT15SkRequiresCmt(
				consList,
				func() any { if (implTp == nil) { return map[any]any{} }; return implTp }(),
				pad,
			)
		} else {
			return ""
		}
	}()
	kwDecl := func() any { if alTruthy(isParam) { return "class " }; return "object " }()
	return alCat(rcmt, pad, kwDecl, wname, tdecl, " : ", tname, "<", stringJoin(iargs, ", "), "> {\n", xarT15KtImplMethods(xarImplMembers(f), alWrap((lvl + 1)), env, stblIm, nil), pad, "}\n\n")
}

// Render a constraint's associated type arguments for Kotlin, adding unresolved projections as synthetic type params.
// local
func xarT15KtConstraintAssocs(assocs any, cargs any, eqs any, takenT any, kw any, env any, stbl any, tpset any, accArgs any, accExtra any) (any, any, any) {
	if (!pairp(assocs)) {
		return reverse(accArgs), reverse(accExtra), takenT
	} else {
		asym := alHead(alTail(alHead(assocs)))
		proj := alCons(asym, cargs)
		eqHit := xarT15SkFindEq(proj, eqs)
		if (!(eqHit == nil)) {
			ts := xarKtRenderTypeTp(eqHit, kw, env, stbl, tpset)
			return xarT15KtConstraintAssocs(
				alTail(assocs),
				cargs,
				eqs,
				takenT,
				kw,
				env,
				stbl,
				tpset,
				alCons(ts, accArgs),
				accExtra,
			)
		} else {
			sp := xarT15ProjectionParam(proj)
			addP := (!(alHas(takenT, sp)))
			return xarT15KtConstraintAssocs(
				alTail(assocs),
				cargs,
				eqs,
				alPut(takenT, sp, true),
				kw,
				env,
				stbl,
				tpset,
				alCons(sp, accArgs),
				func() any { if alTruthy(addP) { return alCons(sp, accExtra) }; return accExtra }(),
			)
		}
	}
}

// Walk `:where` trait constraints to synthesize Kotlin dictionary parameters, synthetic projection type params, and dict map.
// local
func xarT15KtPrepWhereLoop(cs any, wi int64, nw int64, eqs any, takenT any, takenV any, tpset any, env any, stbl any, extraT any, wps any, dmap any) (any, any, any) {
	if (!pairp(cs)) {
		return reverse(extraT), reverse(wps), dmap
	} else {
		c := alHead(cs)
		if alEq(alHead(c), alSym("=")) {
			return xarT15KtPrepWhereLoop(
				alTail(cs),
				wi,
				nw,
				eqs,
				takenT,
				takenV,
				tpset,
				env,
				stbl,
				extraT,
				wps,
				dmap,
			)
		} else {
			kw := xarEnvKw(env)
			traw := alStr(alHead(c))
			tname := xarKtLookupPascal(traw, env, stbl, kw)
			tf := xarTraitFormOf(xarResolveTraitKeyEnv(traw, env, stbl), stbl)
			assocs := func() any { if (tf == nil) { return nil }; return xarT15Assocs(tf) }()
			wval := xarT15SkFreshW("w", wi, nw, takenV)
			rargs := xarKtRenderTypeList(alTail(c), kw, env, stbl, tpset, nil)
			aargs, ex2, takenT2 := xarT15KtConstraintAssocs(assocs, alTail(c), eqs, takenT, kw, env, stbl, tpset, nil, nil)
			allArgs := xarAppendFast(rargs, aargs)
			wdecl := alCat(wval, ": ", tname, "<", stringJoin(allArgs, ", "), ">")
			dmap2 := alPut(dmap, alCat("__xar_w", alStr(wi)), wval)
			return xarT15KtPrepWhereLoop(
				alTail(cs),
				alWrap((wi + 1)),
				nw,
				eqs,
				takenT2,
				alPut(takenV, wval, true),
				tpset,
				env,
				stbl,
				xarRevAppend(ex2, extraT),
				alCons(wdecl, wps),
				dmap2,
			)
		}
	}
}

// Prepare Kotlin `:where` synthetic projection type params, leading dictionary params, and scoped `stbl`.
func xarT15KtPrepWhere(whereCs any, tvars any, rawParams any, tpset any, env any, stbl any) (any, any, any) {
	if (whereCs == nil) {
		return tvars, nil, stbl
	} else {
		nw := xarT15SkCountWhereTraits(whereCs, 0)
		eqs := xarT15SkCollectEqs(whereCs, nil)
		takenT := xarT15SkStrSet(tvars, map[any]any{})
		takenV := xarT15SkRawParamSet(rawParams, map[any]any{})
		extraT, wps, dmap := xarT15KtPrepWhereLoop(
	whereCs,
	0,
	nw,
	eqs,
	takenT,
	takenV,
	tpset,
	env,
	stbl,
	nil,
	nil,
	map[any]any{},
)
		stblW := alPut(alPut(stbl, "__kt_t15_dict_map", dmap), "__kt_t15_eqs", eqs)
		return xarAppendFast(tvars, extraT), wps, stblW
	}
}

// Render a Wave-T15 static or scoped witness method call in Kotlin (`ConvertI64Str.convert(x)` or `w.convert(x)`).
func xarT15KtRenderCall(args any, env any, stbl any) string {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return "null"
	} else {
		info := alHead(args)
		method := alHead(alTail(args))
		cargs := xarKtRenderExprList(alTail(alTail(args)), env, stbl, nil)
		mname := xarKtSanitizeIdent(xarKeyBase(alStr(method)), xarEnvKw(env))
		recv := xarT15KtWitnessExpr(info, method, env, stbl)
		return xarFmtDelim(alCat(recv, ".", mname, "("), ")", cargs, "    ", nil, 96)
	}
}

// Render a call to a Kotlin constrained generic injecting witness arguments before user arguments.
func xarT15KtRenderGenericCall(args any, env any, stbl any) string {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return "null"
	} else {
		fn := alHead(args)
		infos := alHead(alTail(args))
		wargs := xarMapList(
			infos,
			func(wi any) any {
				return xarT15KtWitnessExpr(wi, fn, env, stbl)
			},
		)
		uargs := xarKtRenderExprList(alTail(alTail(args)), env, stbl, nil)
		fname := xarKtEnvLookup(alStr(fn), env, stbl)
		return xarFmtDelim(alCat(fname, "("), ")", xarAppendFast(wargs, uargs), "    ", nil, 96)
	}
}

// Extract the lowercase identifier stem of one impl pattern position (constructor head or type).
// local
func xarT15PjtrPatLabel(ty any) string {
	return xarLabelIdent(stringDowncase(alStr(func() any { if pairp(ty) { return alHead(ty) }; return ty }())))
}

// Build a target-cased witness name (`Convert_i64_str`, `Convert_pair_str`, `Seq_list`) preserving
// module scoping and PascalCase trait spelling across Python, JS, and TypeScript.
func xarT15PjtrWitnessName(traw string, patterns any, env any, stbl any, kw any, lang string) string {
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tmod := xarTraitKeyMod(tkey, stbl)
	tbase := xarTraitKeyBase(tkey, stbl)
	tname := xarTraitPascalIn(traw, env, stbl, kw, lang)
	stem := func() any {
		if (alEqual(lang, "ts") && (!(tmod == nil)) && (!(alEqual(xarEnvCurmod(env), tmod)))) {
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__trait_pascal_", tkey)) }()
			pbase := xarFixIdentHead(
				func() any { if (hit == nil) { return xarPascalLoop(tbase, 0, alLen(tbase), true, nil) }; return hit }(),
				kw,
			)
			return xarFixIdentHead(alCat(xarModPascalPfx(tmod, kw), "__", pbase), kw)
		} else {
			return tname
		}
	}()
	psfx := stringJoin(xarMapList(patterns, xarT15PjtrPatLabel), "_")
	return xarT11Fresh(alCat(stem, "_", psfx), stbl)
}

// Build the lowercase dashed function-name stem for a T15 impl's hoisted member helpers.
// local
func xarT15PjtrImplFnBase(tkey string, imod any, patterns any) string {
	tmod := xarKeyMod(tkey)
	tbase := xarKeyBase(tkey)
	tstem := func() any { if ((tmod == nil) || alEqual(tmod, imod)) { return tbase }; return xarSlashToDash(tkey) }()
	psfx := stringJoin(xarMapList(patterns, xarT15PjtrPatLabel), "-")
	return alCat(tstem, "-", psfx)
}

// Extract raw `:super` applications `(Super tp1 ...)` from a trait form, supporting both single
// `(Super a b)` and list `((Super1 a b) (Super2 b a))` forms.
// local
func xarT15PjtrTraitSupersLoop(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (symbolp(alHead(xs)) &&
		alEqual(stringDowncase(alStr(alHead(xs))), ":super") &&
		pairp(alTail(xs))) {
		s := alHead(alTail(xs))
		if (pairp(s) && pairp(alHead(s))) {
			return s
		} else if pairp(s) {
			return []any{s}
		} else {
			return nil
		}
	} else {
		return xarT15PjtrTraitSupersLoop(alTail(xs))
	}
}

// Return the list of `:super` trait applications declared on trait form `f`.
// local
func xarT15PjtrTraitSupers(f any) any {
	if pairp(alTail(alTail(f))) {
		return xarT15PjtrTraitSupersLoop(alTail(alTail(f)))
	} else {
		return nil
	}
}

// Extract the lowercased name of one impl parameter declaration (`a` or `(a Show ...)`).
// local
func xarT15PjtrImplTpLow(c any) string {
	return stringDowncase(alStr(func() any { if pairp(c) { return alHead(c) }; return c }()))
}

// Extract the lowercased constraint list of one impl parameter declaration (`nil` for bare `a`).
// local
func xarT15PjtrImplTpBounds(c any) any {
	if pairp(c) {
		return xarMapList(
			alTail(c),
			func(b any) any {
				return stringDowncase(alStr(b))
			},
		)
	} else {
		return nil
	}
}

// Build `(values tvars bounds stbl-ip tpset)` for a T15 parameterized impl, handling bare and
// constrained type variables uniformly.
// local
func xarT15PjtrImplTparams(f any, stbl any, kw any) (any, any, any, any) {
	cs := xarImplCons(f)
	tvars := xarMapList(
		cs,
		func(c any) any {
			return xarPascalIdent(xarT15PjtrImplTpLow(c), kw)
		},
	)
	bounds := xarMapList(cs, xarT15PjtrImplTpBounds)
	tpset := xarT15PjtrTpsetFromZip(xarMapList(cs, xarT15PjtrImplTpLow), tvars, map[any]any{})
	return tvars, bounds, func() any { if (cs == nil) { return stbl }; return xarStblWithTpset(stbl, tpset) }(), tpset
}

// Insert paired lowercase keys and rendered type names into a `tpset` map.
// local
func xarT15PjtrTpsetFromZip(ks any, vs any, m any) any {
	if ((!pairp(ks)) || (!pairp(vs))) {
		return m
	} else {
		return xarT15PjtrTpsetFromZip(alTail(ks), alTail(vs), alPut(m, alHead(ks), alHead(vs)))
	}
}

// Strip shorthand bounds from impl constraint entries so TS impl member functions stay assignable
// to unconstrained generic factory signatures.
// local
func xarT15PjtrBareCons(cs any) any {
	return xarMapList(
		cs,
		func(c any) any {
			if pairp(c) {
				return alHead(c)
			} else {
				return c
			}
		},
	)
}

// Rename a T15 impl's member functions under a collision-free tuple stem so sibling impls and user defs never collide.
// local
func xarT15PjtrRenamedMembers(f any, tkey string, cm any, lang string, kw any, stbl any) any {
	base := xarT15PjtrImplFnBase(tkey, cm, xarT15ImplTypes(f))
	cs0 := xarImplCons(f)
	cs := func() any { if alEqual(lang, "ts") { return xarT15PjtrBareCons(cs0) }; return cs0 }()
	return xarMapList(
		xarImplMembers(f),
		func(d any) any {
			raw := alCat(base, "-", stringDowncase(xarImplMemberName(d)))
			fnm := xarImplFnNameFor(raw, cm, cm, lang, kw)
			safe := xarT11Fresh(fnm, stbl)
			return xarImplMemberRename(
				func() any { if alEqual(safe, fnm) { return base }; return alCat(base, "-xat") }(),
				d,
				cs,
			)
		},
	)
}

// Build the collision-free rendered helper function names corresponding to a T15 impl's members.
// local
func xarT15PjtrMemberNames(f any, tkey string, env any, lang string, kw any, stbl any) XarStrlist {
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	base := xarT15PjtrImplFnBase(tkey, cm, xarT15ImplTypes(f))
	return xarMapList(
		xarImplMembers(f),
		func(d any) any {
			mlow := stringDowncase(xarImplMemberName(d))
			fnm := xarImplFnNameFor(alCat(base, "-", mlow), cm, cm, lang, kw)
			safe := xarT11Fresh(fnm, stbl)
			if alEqual(safe, fnm) {
				return fnm
			} else {
				return xarImplFnNameFor(alCat(base, "-xat-", mlow), cm, cm, lang, kw)
			}
		},
	)
}

// Build the scoped `tpset` and rendered parameter/associated-type lists for a T15 trait body.
// local
func xarT15PjtrTraitScope(rawTps any, assocs any, lang string, kw any) (any, any, any) {
	isRs := alEqual(lang, "rust")
	tpLows := xarMapList(
		rawTps,
		func(s any) any {
			return stringDowncase(alStr(s))
		},
	)
	tvars := func() any {
		if (alTruthy(isRs) && pairp(tpLows)) {
			return alCons("Self", xarMapList(
				alTail(tpLows),
				func(s any) any {
					return xarPascalIdent(s, kw)
				},
			))
		} else {
			return xarMapList(
				tpLows,
				func(s any) any {
					return xarPascalIdent(s, kw)
				},
			)
		}
	}()
	aLows := xarMapList(
		assocs,
		func(a any) any {
			return stringDowncase(alStr(alHead(alTail(a))))
		},
	)
	avars := xarMapList(
		aLows,
		func(s any) any {
			return xarPascalIdent(s, kw)
		},
	)
	aVals := func() any {
		if alTruthy(isRs) {
			return xarMapList(
				avars,
				func(v any) any {
					return alCat("Self::", v)
				},
			)
		} else {
			return avars
		}
	}()
	m0 := xarT15PjtrTpsetFromZip(tpLows, tvars, map[any]any{})
	m1 := xarT15PjtrTpsetFromZip(aLows, aVals, m0)
	return tvars, avars, m1
}

// Render one supertrait application `(Super a b)` for Python (`Super[A, B]`) or JS/TS (`Super<A, B>`).
// local
func xarT15PjtrRenderSuperApp(sup any, env any, stblTp any, kw any, lang string) string {
	sname := xarTraitPascalIn(alStr(alHead(sup)), env, stblTp, kw, lang)
	args := xarRenderTypeListIn(alTail(sup), lang, kw, env, stblTp, nil)
	op := func() any { if alEqual(lang, "py") { return "[" }; return "<" }()
	cl := func() any { if alEqual(lang, "py") { return "]" }; return ">" }()
	if (args == nil) {
		return sname
	} else {
		return alCat(sname, op, stringJoin(args, ", "), cl)
	}
}

// Partition Rust supertrait applications into `Self`-headed trait superbounds and `where` predicates.
// local
func xarT15PjtrRustSupers(sups any, env any, stblTp any, kw any, selfAcc any, whereAcc any) (any, any) {
	if (!pairp(sups)) {
		return reverse(selfAcc), reverse(whereAcc)
	} else {
		sup := alHead(sups)
		sname := xarTraitPascalIn(alStr(alHead(sup)), env, stblTp, kw, "rust")
		args := xarRenderTypeListIn(alTail(sup), "rust", kw, env, stblTp, nil)
		a0 := func() any { if pairp(args) { return alHead(args) }; return "Self" }()
		arest := func() any { if pairp(args) { return alTail(args) }; return nil }()
		tapp := func() any { if (arest == nil) { return sname }; return alCat(sname, "<", stringJoin(arest, ", "), ">") }()
		if alEqual(a0, "Self") {
			return xarT15PjtrRustSupers(alTail(sups), env, stblTp, kw, alCons(tapp, selfAcc), whereAcc)
		} else {
			return xarT15PjtrRustSupers(
				alTail(sups),
				env,
				stblTp,
				kw,
				selfAcc,
				alCons(alCat(a0, ": ", tapp), whereAcc),
			)
		}
	}
}

// Filter TS supertrait applications to distinct base trait names so conflicting same-trait extends
// (like `Bijection` extending both `Convert<A, B>` and `Convert<B, A>`) stay valid under `tsc`.
// local
func xarT15PjtrTsDistinctSupers(sups any, seen any, acc any) any {
	if (!pairp(sups)) {
		return reverse(acc)
	} else {
		k := stringDowncase(alStr(alHead(alHead(sups))))
		if alHas(seen, k) {
			return xarT15PjtrTsDistinctSupers(alTail(sups), seen, acc)
		} else {
			return xarT15PjtrTsDistinctSupers(alTail(sups), alPut(seen, k, true), alCons(alHead(sups), acc))
		}
	}
}

// Render Rust `type Elem;` or `type Elem: Show + Eq;` items for a trait's associated types.
// local
func xarT15PjtrRustAssocDecls(assocs any, env any, stbl any, kw any, acc any) string {
	if (!pairp(assocs)) {
		return bytesConcat(reverse(acc))
	} else {
		a := alHead(assocs)
		aname := xarPascalIdent(stringDowncase(alStr(alHead(alTail(a)))), kw)
		bnds := xarMapList(
			alTail(alTail(a)),
			func(b any) any {
				return xarTraitPascalIn(alStr(b), env, stbl, kw, "rust")
			},
		)
		line := alCat("    type ", aname, func() any { if (bnds == nil) { return "" }; return alCat(": ", stringJoin(bnds, " + ")) }(), ";\n")
		return xarT15PjtrRustAssocDecls(alTail(assocs), env, stbl, kw, alCons(line, acc))
	}
}

// Format TypeScript trait type parameters with `= unknown` defaults on trailing associated types.
// local
func xarT15PjtrTsTraitTparams(tvars any, avars any) string {
	all := xarAppendFast(
		tvars,
		xarMapList(
			avars,
			func(v any) any {
				return alCat(v, " = unknown")
			},
		),
	)
	if (all == nil) {
		return ""
	} else {
		return alCat("<", stringJoin(all, ", "), ">")
	}
}

// Render a Wave-T15 multi-parameter or associated-type trait across Python, JS, TypeScript, and Rust.
func xarT15PjtrTrait(f any, env any, stbl any, lang string) string {
	kw := xarEnvKw(env)
	traw := alStr(alHead(alHead(alTail(f))))
	tname := xarTraitPascalIn(traw, env, stbl, kw, lang)
	rawTps := xarT15TraitParams(f)
	assocs := xarT15Assocs(f)
	ms := xarTraitMethods(f)
	sups := xarT15PjtrTraitSupers(f)
	note := xarSanitizeComment(xarTraitNote(tname), true)
	tvars, avars, tpset := xarT15PjtrTraitScope(rawTps, assocs, lang, kw)
	stblTp := xarStblWithTpset(stbl, tpset)
	tp0Low := func() any { if pairp(rawTps) { return stringDowncase(alStr(alHead(rawTps))) }; return "" }()
	body := xarPjtrMTraitMethods(ms, tp0Low, env, stblTp, lang, kw, nil)
	allTvs := xarAppendFast(tvars, avars)
	if alEqual(lang, "py") {
		supS := xarMapList(
			sups,
			func(s any) any {
				return xarT15PjtrRenderSuperApp(s, env, stblTp, kw, "py")
			},
		)
		proto := alCat("Protocol[", stringJoin(allTvs, ", "), "]")
		bases := stringJoin(xarAppendFast(supS, []any{proto}), ", ")
		return alCat("# ", note, "\nclass ", tname, "(", bases, "):\n", func() any { if (alLen(body) == 0) { return "    pass\n" }; return body }(), "\n")
	} else if alEqual(lang, "js") {
		supLines := bytesConcat(
			xarMapList(
				sups,
				func(s any) any {
					sn := xarTraitPascalIn(alStr(alHead(s)), env, stblTp, kw, "js")
					sa := xarT15PjtrRenderSuperApp(s, env, stblTp, kw, "js")
					return alCat(" * @see ", sn, " supertrait: every ", tname, " impl also implements ", xarSanitizeComment(sa, true), "\n")
				},
			),
		)
		return alCat("/**\n * ", note, "\n", func() any { if (allTvs == nil) { return "" }; return alCat(" * @template ", stringJoin(allTvs, ", "), "\n") }(), " * @typedef {Object} ", tname, "\n", supLines, body, " */\n\n")
	} else if alEqual(lang, "ts") {
		uniqSups := xarT15PjtrTsDistinctSupers(sups, map[any]any{}, nil)
		extS := func() any {
			if (uniqSups == nil) {
				return ""
			} else {
				return alCat(" extends ", stringJoin(
					xarMapList(
						uniqSups,
						func(s any) any {
							return xarT15PjtrRenderSuperApp(s, env, stblTp, kw, "ts")
						},
					),
					", ",
				))
			}
		}()
		return alCat("/** ", note, " */\nexport interface ", tname, xarT15PjtrTsTraitTparams(tvars, avars), extS, " {\n", body, "}\n\n")
	} else {
		rsSups, rsWheres := xarT15PjtrRustSupers(sups, env, stblTp, kw, nil, nil)
		rtps := func() any { if pairp(tvars) { return alTail(tvars) }; return nil }()
		tgen := func() any { if (rtps == nil) { return "" }; return alCat("<", stringJoin(rtps, ", "), ">") }()
		supP := func() any { if (rsSups == nil) { return "" }; return alCat(": ", stringJoin(rsSups, " + ")) }()
		whP := func() any { if (rsWheres == nil) { return "" }; return alCat(" where ", stringJoin(rsWheres, ", ")) }()
		adecls := xarT15PjtrRustAssocDecls(assocs, env, stblTp, kw, nil)
		return alCat("// ", note, "\npub trait ", tname, tgen, supP, whP, " {\n", adecls, body, "}\n\n")
	}
}

// Order an impl's associated-type bindings to match its trait's declaration order when available.
// local
func xarT15PjtrOrderedAssocs(f any, tf any) any {
	iassocs := xarT15Assocs(f)
	if (tf == nil) {
		return iassocs
	} else {
		tassocs := xarT15Assocs(tf)
		return xarFilter(
			xarMapList(
				tassocs,
				func(ta any) any {
					want := stringDowncase(alStr(alHead(alTail(ta))))
					return alHead(xarFilter(
						iassocs,
						func(ia any) any {
							return alEqual(stringDowncase(alStr(alHead(alTail(ia)))), want)
						},
					))
				},
			),
			func(x any) any {
				return (!(x == nil))
			},
		)
	}
}

// Render Rust `type Name = Ty;` associated-type bindings inside an `impl` block.
// local
func xarT15PjtrRustAssocImpls(assocs any, env any, stbl any, kw any, acc any) string {
	if (!pairp(assocs)) {
		return bytesConcat(reverse(acc))
	} else {
		a := alHead(assocs)
		aname := xarPascalIdent(stringDowncase(alStr(alHead(alTail(a)))), kw)
		tyS := xarRenderTypeIn(nth(2, a), "rust", kw, env, xarStblRustDyn(stbl, "rust"))
		return xarT15PjtrRustAssocImpls(
			alTail(assocs),
			env,
			stbl,
			kw,
			alCons(alCat("    type ", aname, " = ", tyS, ";\n"), acc),
		)
	}
}

// Render the type-argument list of a T15 impl's trait annotation (target types plus assoc bindings).
// local
func xarT15PjtrImplTargs(patterns any, assocs any, env any, stblIp any, kw any, lang string) XarStrlist {
	st := xarStblRustDyn(stblIp, lang)
	tlist := xarRenderTypeListIn(patterns, lang, kw, env, st, nil)
	alist := xarMapList(
		assocs,
		func(a any) any {
			return xarRenderTypeIn(nth(2, a), lang, kw, env, st)
		},
	)
	return xarAppendFast(tlist, alist)
}

// Format the human-readable comment header describing a T15 impl's full target tuple.
// local
func xarT15PjtrImplNote(tname string, patterns any) string {
	return xarSanitizeComment(
		alCat("Alien impl (", tname, " ", stringJoin(
			xarMapList(
				patterns,
				func(p any) any {
					return formatSexp(p)
				},
			),
			" ",
		), ")"),
		true,
	)
}

// Render a Wave-T15 impl declaration across Python, JS, TypeScript, and Rust without legacy
// unary forwarders.
func xarT15PjtrImpl(f any, env any, stbl any, lang string) string {
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	traw := alStr(xarT15ImplTrait(f))
	patterns := xarT15ImplTypes(f)
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tf := xarTraitFormOf(tkey, stbl)
	hasTrait := (!(tf == nil))
	tname := xarTraitPascalIn(traw, env, stbl, kw, lang)
	label := xarT15PjtrWitnessName(traw, patterns, env, stbl, kw, lang)
	ds := xarImplMembers(f)
	renamed := xarT15PjtrRenamedMembers(f, tkey, cm, lang, kw, stbl)
	nms := xarT15PjtrMemberNames(f, tkey, env, lang, kw, stbl)
	tbl := xarImplMemberTable(ds, nms, lang, kw, nil)
	assocs := xarT15PjtrOrderedAssocs(f, tf)
	note := xarT15PjtrImplNote(tname, patterns)
	tvars, bounds, stblIp, _ := xarT15PjtrImplTparams(f, stbl, kw)
	targs := xarT15PjtrImplTargs(patterns, assocs, env, stblIp, kw, lang)
	targsS := stringJoin(targs, ", ")
	cnote := func() any { if ((!(tvars == nil)) && alTruthy(xarAnyBoundsP(bounds))) { return alCat(" requires ", xarBoundsNoteIn(tvars, bounds, env, stbl, kw, lang, nil)) }; return "" }()
	if alEqual(lang, "py") {
		bodies := xarRenderImplBodies(renamed, env, stbl, "py", nil)
		hdr := func() any { if (tvars == nil) { return alCat("class ", label, func() any { if alTruthy(hasTrait) { return alCat("(", tname, "[", targsS, "])") }; return "" }(), ":\n") }; return alCat("class ", label, xarPyTgen(tvars, bounds, env, stbl, kw, nil), ":\n") }()
		return alCat(bodies, "# ", note, cnote, "\n", hdr, func() any { if (tbl == nil) { return "    pass\n" }; return xarImplPyBinds(tbl, nil) }(), "\n")
	} else if alEqual(lang, "js") {
		bodies := xarRenderImplBodies(renamed, env, stbl, "js", nil)
		obj := alCat("Object.freeze({", func() any { if (tbl == nil) { return "" }; return alCat(" ", xarImplObjEntries(tbl, nil), " ") }(), "})")
		if (tvars == nil) {
			return alCat(bodies, "/** ", note, " @type {", tname, "<", xarSanitizeComment(targsS, true), ">} */\n", "const ", label, " = ", obj, ";\n\n")
		} else {
			return alCat(bodies, "/** ", note, xarSanitizeComment(cnote, true), " @template ", stringJoin(tvars, ", "), " @returns {", tname, "<", xarSanitizeComment(targsS, true), ">} */\n", "const ", label, " = () => ", obj, ";\n\n")
		}
	} else if alEqual(lang, "ts") {
		bodies := xarRenderImplBodies(renamed, env, stbl, "ts", nil)
		ents := func() any { if (tbl == nil) { return "" }; return alCat(" ", xarImplObjEntries(tbl, nil), " ") }()
		tann := func() any { if alTruthy(hasTrait) { return alCat(": ", tname, "<", targsS, ">") }; return "" }()
		if (tvars == nil) {
			return alCat(bodies, "/** ", note, " */\nexport const ", label, tann, " = {", ents, "};\n\n")
		} else {
			return alCat(bodies, "/** ", note, xarSanitizeComment(cnote, true), " */\nexport const ", label, " = <", stringJoin(tvars, ", "), ">()", tann, " => ({", ents, "});\n\n")
		}
	} else if alTruthy(hasTrait) {
		stD := xarStblRustDyn(stblIp, "rust")
		selfTy := xarRenderTypeIn(alHead(patterns), "rust", kw, env, stD)
		restTys := xarRenderTypeListIn(alTail(patterns), "rust", kw, env, stD, nil)
		tapp := func() any { if (restTys == nil) { return tname }; return alCat(tname, "<", stringJoin(restTys, ", "), ">") }()
		aitems := xarT15PjtrRustAssocImpls(assocs, env, stblIp, kw, nil)
		cs := xarImplCons(f)
		stM := func() any { if (cs == nil) { return stbl }; return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__outer_tparams", cs) }()
		mitems := xarRenderImplRustItems(ds, env, stM, nil)
		return alCat("// ", note, "\nimpl", xarBrTgen(tvars, bounds, env, stbl, kw, "rust", nil), " ", tapp, " for ", selfTy, " {\n", aitems, xarTrimTrailingBlank(mitems), "}\n\n")
	} else {
		return alCat("// ", note, " (trait ", tname, " not declared in this unit)\n", xarRenderImplBodies(renamed, env, stbl, "rust", nil))
	}
}

// Split raw `:where` constraints into trait constraints `(Trait T...)` and equality constraints
// `(= (Assoc T...) Target)`.
// local
func xarT15PjtrSplitWhereCs(cs any, trAcc any, eqAcc any) (any, any) {
	if (!pairp(cs)) {
		return reverse(trAcc), reverse(eqAcc)
	} else {
		c := alHead(cs)
		if (pairp(c) && alEq(alHead(c), alSym("="))) {
			return xarT15PjtrSplitWhereCs(alTail(cs), trAcc, alCons(c, eqAcc))
		} else {
			return xarT15PjtrSplitWhereCs(alTail(cs), alCons(c, trAcc), eqAcc)
		}
	}
}

// Look up an explicit `(= proj Target)` equality constraint matching projection `proj`, or `nil`.
// local
func xarT15PjtrFindEq(proj any, eqCs any) any {
	if (!pairp(eqCs)) {
		return nil
	} else if alEqual(alHead(alTail(alHead(eqCs))), proj) {
		return nth(2, alHead(eqCs))
	} else {
		return xarT15PjtrFindEq(proj, alTail(eqCs))
	}
}

// Compute rendered associated-type arguments and synthetic type parameters for one `:where` trait
// constraint `(Trait T1 ... Tn)` in Py/JS/TS.
// local
func xarT15PjtrDictAssocs(assocs any, cargs any, eqCs any, env any, stbl any, kw any, lang string, argAcc any, synthAcc any) (any, any) {
	if (!pairp(assocs)) {
		return reverse(argAcc), reverse(synthAcc)
	} else {
		aname := alHead(alTail(alHead(assocs)))
		proj := alCons(aname, cargs)
		eqty := xarT15PjtrFindEq(proj, eqCs)
		if alTruthy(eqty) {
			return xarT15PjtrDictAssocs(
				alTail(assocs),
				cargs,
				eqCs,
				env,
				stbl,
				kw,
				lang,
				alCons(xarRenderTypeIn(eqty, lang, kw, env, stbl), argAcc),
				synthAcc,
			)
		} else {
			synth := xarT15ProjectionParam(proj)
			return xarT15PjtrDictAssocs(
				alTail(assocs),
				cargs,
				eqCs,
				env,
				stbl,
				kw,
				lang,
				alCons(synth, argAcc),
				alCons(synth, synthAcc),
			)
		}
	}
}

// Append elements of `xs` into `acc` only when not already present, preserving order.
// local
func xarT15PjtrDedupAdd(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xarT15PjtrDedupAdd(
			alTail(xs),
			func() any { if alTruthy(xarStrInListP(alHead(xs), acc)) { return acc }; return xarAppendFast(acc, []any{alHead(xs)}) }(),
		)
	}
}

// Build dictionary parameters `(__xar_w0 ...)` and synthetic projection type variables for `:where`
// trait constraints on Py, JS, and TS.
// local
func xarT15PjtrWhereDicts(trCs any, eqCs any, idx int64, env any, stbl any, kw any, lang string, pAcc any, docAcc any, synthAcc any) (any, any, any) {
	if (!pairp(trCs)) {
		return reverse(pAcc), reverse(docAcc), synthAcc
	} else {
		c := alHead(trCs)
		traw := alStr(alHead(c))
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tf := xarTraitFormOf(tkey, stbl)
		tname := xarTraitPascalIn(traw, env, stbl, kw, lang)
		cargs := alTail(c)
		targs := xarRenderTypeListIn(cargs, lang, kw, env, stbl, nil)
		assocs := func() any { if (tf == nil) { return nil }; return xarT15Assocs(tf) }()
		wname := alCat("__xar_w", alStr(idx))
		aargs, synths := xarT15PjtrDictAssocs(assocs, cargs, eqCs, env, stbl, kw, lang, nil, nil)
		allArgs := xarAppendFast(targs, aargs)
		op := func() any { if alEqual(lang, "py") { return "[" }; return "<" }()
		cl := func() any { if alEqual(lang, "py") { return "]" }; return ">" }()
		dty := func() any { if (allArgs == nil) { return tname }; return alCat(tname, op, stringJoin(allArgs, ", "), cl) }()
		param := func() any { if alEqual(lang, "js") { return wname }; return alCat(wname, ": ", dty) }()
		doc := alCat("@param {", dty, "} ", wname)
		return xarT15PjtrWhereDicts(
			alTail(trCs),
			eqCs,
			alWrap((idx + 1)),
			env,
			stbl,
			kw,
			lang,
			alCons(param, pAcc),
			alCons(doc, docAcc),
			xarT15PjtrDedupAdd(synths, synthAcc),
		)
	}
}

// Build Rust `Elem = i64` equality bindings belonging to trait constraint `(Tr T1 ... Tn)`.
// local
func xarT15PjtrRustEqBinds(assocs any, cargs any, eqCs any, env any, stbl any, kw any, acc any) any {
	if (!pairp(assocs)) {
		return reverse(acc)
	} else {
		aname := alHead(alTail(alHead(assocs)))
		eqty := xarT15PjtrFindEq(alCons(aname, cargs), eqCs)
		return xarT15PjtrRustEqBinds(
			alTail(assocs),
			cargs,
			eqCs,
			env,
			stbl,
			kw,
			func() any { if alTruthy(eqty) { return alCons(alCat(xarPascalIdent(stringDowncase(alStr(aname)), kw), " = ", xarRenderTypeIn(eqty, "rust", kw, env, xarStblRustDyn(stbl, "rust"))), acc) }; return acc }(),
		)
	}
}

// Build the Rust ` where ...` clause for `:where` trait and associated-type equality constraints.
// local
func xarT15PjtrRustWhere(trCs any, eqCs any, env any, stbl any, kw any, tpset any, acc any) string {
	if (!pairp(trCs)) {
		if (acc == nil) {
			return ""
		} else {
			return alCat(" where ", stringJoin(reverse(acc), ", "))
		}
	} else {
		c := alHead(trCs)
		traw := alStr(alHead(c))
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tf := xarTraitFormOf(tkey, stbl)
		tname := xarTraitPascalIn(traw, env, stbl, kw, "rust")
		cargs := alTail(c)
		stD := xarStblRustDyn(stbl, "rust")
		a0Raw := alHead(cargs)
		a0 := xarRenderTypeIn(a0Raw, "rust", kw, env, stD)
		isTv := (symbolp(a0Raw) && (!(tpset == nil)) && alHas(tpset, stringDowncase(alStr(a0Raw))))
		restTys := xarRenderTypeListIn(alTail(cargs), "rust", kw, env, stD, nil)
		eqBinds := func() any { if (tf == nil) { return nil }; return xarT15PjtrRustEqBinds(xarT15Assocs(tf), cargs, eqCs, env, stbl, kw, nil) }()
		targs := xarAppendFast(restTys, eqBinds)
		tapp := func() any { if (targs == nil) { return tname }; return alCat(tname, "<", stringJoin(targs, ", "), ">") }()
		pred := alCat(a0, ": ", tapp, func() any { if alTruthy(isTv) { return " + Clone" }; return "" }())
		return xarT15PjtrRustWhere(alTail(trCs), eqCs, env, stbl, kw, tpset, alCons(pred, acc))
	}
}

// Append synthetic projection type parameters (`ElemC`) to an existing Python or TS generic header.
// local
func xarT15PjtrAppendTgen(tgen string, synths any, lang string) string {
	if (synths == nil) {
		return tgen
	} else {
		op := func() any { if alEqual(lang, "py") { return "[" }; return "<" }()
		cl := func() any { if alEqual(lang, "py") { return "]" }; return ">" }()
		extra := stringJoin(synths, ", ")
		if (alLen(tgen) == 0) {
			return alCat(op, extra, cl)
		} else {
			return alCat(alSub(tgen, 0, alWrap((alLen(tgen) - 1))), ", ", extra, cl)
		}
	}
}

// Prepend dictionary parameters `w-ps` before an existing rendered parameter list `pstr`.
func xarT15PjtrPrependParams(wPs any, pstr string) string {
	if (wPs == nil) {
		return pstr
	} else {
		ws := stringJoin(wPs, ", ")
		if (alLen(pstr) == 0) {
			return ws
		} else {
			return alCat(ws, ", ", pstr)
		}
	}
}

// Return true when any parameter annotation in `params` uses a `(pair ...)` type.
// local
func xarT15PjtrParamsPairP(params any) bool {
	if (!pairp(params)) {
		return nil
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(params))
		if (alTruthy(hasTy) &&
			pairp(ty) &&
			symbolp(alHead(ty)) &&
			alEqual(stringDowncase(alStr(alHead(ty))), "pair")) {
			return true
		} else {
			return xarT15PjtrParamsPairP(alTail(params))
		}
	}
}

// Compute Wave-T15 `:where` additions for `xar-render-defun-env-ex`: updated generic parameter
// lists, leading dictionary parameters, JS JSDoc tags, Rust `where` clause, and param-typed `stbl`.
func xarT15PjtrDefunWhere(hdr any, params any, env any, stbl any, lang string, kw any, tgenPy string, tgenTs string, tpset any) (any, any, any, any, any, any) {
	wcs := xarT15Where(hdr)
	stbl2 := func() any {
		if (alEqual(lang, "ts") ||
			(!(wcs == nil)) ||
			(alEqual(lang, "rust") && (!(stbl == nil)) && alHas(stbl, "__in_trait_impl")) ||
			alTruthy(xarT15PjtrParamsPairP(params))) {
			return xarStblWithParamTys(stbl, params)
		} else {
			return stbl
		}
	}()
	if (wcs == nil) {
		return tgenPy, tgenTs, nil, nil, "", stbl2
	} else {
		trCs, eqCs := xarT15PjtrSplitWhereCs(wcs, nil, nil)
		if alEqual(lang, "rust") {
			return tgenPy, tgenTs, nil, nil, xarT15PjtrRustWhere(trCs, eqCs, env, stbl2, kw, tpset, nil), stbl2
		} else {
			wPs, wDocs, synths := xarT15PjtrWhereDicts(trCs, eqCs, 0, env, stbl2, kw, lang, nil, nil, nil)
			return xarT15PjtrAppendTgen(tgenPy, synths, "py"), xarT15PjtrAppendTgen(tgenTs, synths, "ts"), wPs, func() any { if (synths == nil) { return wDocs }; return alCons(alCat("@template ", stringJoin(synths, ", ")), wDocs) }(), "", stbl2
		}
	}
}

// Render a witness expression for Python, JS, or TS from a 6/7-slot T15 call metadata list.
func xarT15PjtrWitnessExpr(meta any, env any, stbl any, lang string) string {
	trait := nth(0, meta)
	patterns := nth(1, meta)
	implTypes := nth(3, meta)
	dict := nth(4, meta)
	if (!(dict == nil)) {
		return alStr(dict)
	} else {
		kw := xarEnvKw(env)
		wname := xarT15PjtrWitnessName(alStr(trait), patterns, env, stbl, kw, lang)
		if (implTypes == nil) {
			return wname
		} else if alEqual(lang, "py") {
			return wname
		} else if alEqual(lang, "js") {
			return alCat(wname, "()")
		} else {
			return alCat(wname, "<", stringJoin(xarRenderTypeListIn(implTypes, "ts", kw, env, stbl, nil), ", "), ">()")
		}
	}
}

// Coerce Rust arguments for a T15 trait method call: `.to_string()` on string literals matching
// `String`, and `.clone()` only on bare bounded type-parameter identifiers (not projections).
// local
func xarT15PjtrRustCallArgs(rawArgs any, vals any, isScoped bool, stbl any, acc any) XarStrlist {
	if (!pairp(vals)) {
		return reverse(acc)
	} else {
		v := alHead(vals)
		hasR := pairp(rawArgs)
		r := func() any { if alTruthy(hasR) { return alHead(rawArgs) }; return nil }()
		rty := func() any { if alTruthy(hasR) { return xarInferArgTy(r, stbl) }; return nil }()
		tpset := xarEffTpset(nil, stbl)
		isTp := (symbolp(rty) && (!(tpset == nil)) && alHas(tpset, stringDowncase(alStr(rty))))
		out := func() any {
			if (alTruthy(hasR) && stringp(r)) {
				return alCat(v, ".to_string()")
			} else if (alTruthy(isScoped) && alTruthy(xarIdentLikeP(v)) && alTruthy(xarTyIsFnP(rty))) {
				return alCat("&", v)
			} else if (alTruthy(isScoped) && alTruthy(xarIdentLikeP(v)) && alTruthy(isTp)) {
				return alCat(v, ".clone()")
			} else {
				return v
			}
		}()
		return xarT15PjtrRustCallArgs(
			func() any { if alTruthy(hasR) { return alTail(rawArgs) }; return nil }(),
			alTail(vals),
			isScoped,
			stbl,
			alCons(out, acc),
		)
	}
}

// Render `(__xar_t15_call meta method arg...)` as `<Witness>.<method>(...)` in Py/JS/TS or
// `<SelfTy as Trait<...>>::<method>(...)` in Rust.
func xarT15PjtrCall(args any, env any, stbl any, lang string) string {
	meta := alHead(args)
	method := alHead(alTail(args))
	margs := alTail(alTail(args))
	kw := xarEnvKw(env)
	mnm := xarSanitizeIdent(alStr(method), lang, kw)
	vals0 := xarRenderExprList(margs, env, stbl, lang, nil)
	if alEqual(lang, "rust") {
		trait := nth(0, meta)
		tuple := nth(2, meta)
		isScoped := (!(nth(4, meta) == nil))
		stD := xarStblRustDyn(stbl, "rust")
		t0 := xarRenderTypeIn(alHead(tuple), "rust", kw, env, stD)
		trest := xarRenderTypeListIn(alTail(tuple), "rust", kw, env, stD, nil)
		tname := xarTraitPascalIn(alStr(trait), env, stbl, kw, "rust")
		tapp := func() any { if (trest == nil) { return tname }; return alCat(tname, "<", stringJoin(trest, ", "), ">") }()
		vals := xarT15PjtrRustCallArgs(margs, vals0, isScoped, stbl, nil)
		return xarFmtDelim(
			alCat("<", t0, " as ", tapp, ">::", mnm, "("),
			")",
			vals,
			xarLangUnit("rust"),
			nil,
			100,
		)
	} else {
		wexpr := xarT15PjtrWitnessExpr(meta, env, stbl, lang)
		return xarFmtDelim(alCat(wexpr, ".", mnm, "("), ")", vals0, xarLangUnit(lang), nil, 100)
	}
}

// Render `(__xar_t15_generic fn (meta...) arg...)` by injecting resolved witness expressions before
// the call's original arguments.
func xarT15PjtrGeneric(args any, env any, stbl any, lang string) string {
	fnSym := alHead(args)
	infos := alHead(alTail(args))
	cargs := alTail(alTail(args))
	fnStr := xarEnvLookupInOpt(alStr(fnSym), env, stbl, lang, nil)
	wstrs := xarMapList(
		infos,
		func(m any) any {
			return xarT15PjtrWitnessExpr(m, env, stbl, lang)
		},
	)
	astrs := xarRenderExprList(cargs, env, stbl, lang, nil)
	return xarFmtDelim(alCat(fnStr, "("), ")", xarAppendFast(wstrs, astrs), xarLangUnit(lang), nil, 100)
}

// Resolve a record type or alias to `(sorted-fields open-p row unique)` expanding aliases up to depth 8.
// local
func xarT15PjtrRecInfo(ty any, env any, stbl any) any {
	rt := func() any { if (alTruthy(stbl) && symbolp(ty)) { return xarExpandTyAlias(ty, env, stbl, 8) }; return ty }()
	return xarT15RecordInfo(rt, env, stbl)
}

// Seed `:where`-constrained generic function names into `stbl` for Rust string-literal coercion.
func xarT15PjtrSeedRustStbl(forms any, stbl any) any {
	return xarT15PjtrSeedRustLoop(
		forms,
		"",
		func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(),
	)
}

// Walk top-level and module defs recording `__t15_wfn_<k>` for every `:where`-constrained function.
// local
func xarT15PjtrSeedRustLoop(forms any, scope string, stbl any) any {
	if (!pairp(forms)) {
		return stbl
	} else {
		f := alHead(forms)
		hn := func() any { if (pairp(f) && symbolp(alHead(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		st2 := func() any {
			if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				ns := func() any { if alEqual(scope, "") { return stringDowncase(alStr(alHead(alTail(f)))) }; return alCat(scope, "/", stringDowncase(alStr(alHead(alTail(f))))) }()
				return xarT15PjtrSeedRustLoop(alTail(alTail(f)), ns, stbl)
			} else if ((alTruthy(xarStrEq2(hn, "def", "def-")) || alTruthy(xarStrEq2(hn, "defun", "defun-local"))) &&
				pairp(alTail(alTail(f))) &&
				alTruthy(xarFnHdrP(alHead(alTail(f)))) &&
				alTruthy(xarT15Where(alHead(alTail(f))))) {
				nm := stringDowncase(alStr(alHead(alHead(alTail(f)))))
				k := func() any { if alEqual(scope, "") { return nm }; return alCat(scope, "/", nm) }()
				return alPut(stbl, alCat("__t15_wfn_", k), true)
			} else {
				return stbl
			}
		}()
		return xarT15PjtrSeedRustLoop(alTail(forms), scope, st2)
	}
}

// Return true when `raw-hd` resolves to a `:where`-constrained generic function in `stbl`.
func xarT15PjtrRustWhereFnP(rawHd string, env any, stbl any) bool {
	if (stbl == nil) {
		return nil
	} else {
		low := stringDowncase(rawHd)
		cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
		return (((!(cm == nil)) && alHas(stbl, alCat("__t15_wfn_", cm, "/", low))) ||
			alHas(stbl, alCat("__t15_wfn_", low)))
	}
}

// Seed function parameter and return type annotations into `stbl` for TypeScript record-type
// inference across function calls and row-preserving updates.
func xarT15PjtrSeedTsStbl(forms any, stbl any) any {
	return xarT15PjtrSeedTsLoop(
		forms,
		"",
		func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(),
	)
}

// Walk top-level and inline-module definitions to record `__t15_fn_ret_<k>` and `__t15_fn_ps_<k>`.
// local
func xarT15PjtrSeedTsLoop(forms any, scope string, stbl any) any {
	if (!pairp(forms)) {
		return stbl
	} else {
		f := alHead(forms)
		hn := func() any { if (pairp(f) && symbolp(alHead(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		st2 := func() any {
			if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				ns := func() any { if alEqual(scope, "") { return stringDowncase(alStr(alHead(alTail(f)))) }; return alCat(scope, "/", stringDowncase(alStr(alHead(alTail(f))))) }()
				return xarT15PjtrSeedTsLoop(alTail(alTail(f)), ns, stbl)
			} else if ((alTruthy(xarStrEq2(hn, "def", "def-")) || alTruthy(xarStrEq2(hn, "defun", "defun-local"))) &&
				pairp(alTail(alTail(f))) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				hdr := alHead(alTail(f))
				nm := stringDowncase(alStr(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()))
				k := func() any { if alEqual(scope, "") { return nm }; return alCat(scope, "/", nm) }()
				ps := xarMapList(
					xarStripRestMarker(nth(2, f), nil),
					func(p any) any {
						_, _, ty := xarSplitTypedItem(p)
						return ty
					},
				)
				rest := alTail(alTail(alTail(f)))
				rt := func() any { if (pairp(rest) && alEq(alHead(rest), alSym("->")) && pairp(alTail(rest))) { return alHead(alTail(rest)) }; return nil }()
				if alTruthy(rt) {
					return alPut(alPut(stbl, alCat("__t15_fn_ret_", k), rt), alCat("__t15_fn_ps_", k), ps)
				} else {
					return stbl
				}
			} else {
				return stbl
			}
		}()
		return xarT15PjtrSeedTsLoop(alTail(forms), scope, st2)
	}
}

// Track `let`/`let*`/`par-let` binding types in `stbl` for TypeScript (extending the Rust-only
// `xar-stbl-let-tys` helper so record-typed locals propagate to `(get ...)` call sites).
func xarT15PjtrLetTys(stbl any, bnds any, isStar bool, env any, lang string) any {
	if (alEqual(lang, "ts") && (!(stbl == nil))) {
		if alTruthy(isStar) {
			return xarT15PjtrLetstarTysLoop(bnds, env, stbl)
		} else {
			vt := alMapGetOr(stbl, "__cur_var_tys", map[any]any{})
			return alPut(stbl, "__cur_var_tys", xarT15PjtrLetTysLoop(bnds, env, stbl, vt))
		}
	} else {
		return xarStblLetTys(stbl, bnds, isStar, lang)
	}
}

// Update `__cur_var_tys` in parallel for TS `let`/`par-let` bindings using record-aware inference.
// local
func xarT15PjtrLetTysLoop(bnds any, env any, outerStbl any, acc any) any {
	if (!pairp(bnds)) {
		return acc
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		ity := func() any { if alTruthy(hasTy) { return ty }; return xarT15PjtrInferTy(rhs, env, outerStbl) }()
		return xarT15PjtrLetTysLoop(alTail(bnds), env, outerStbl, alPut(acc, stringDowncase(alStr(sym)), ity))
	}
}

// Update `__cur_var_tys` sequentially for TS `let*` bindings using record-aware inference.
// local
func xarT15PjtrLetstarTysLoop(bnds any, env any, stbl any) any {
	if (!pairp(bnds)) {
		return stbl
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		ity := func() any { if alTruthy(hasTy) { return ty }; return xarT15PjtrInferTy(rhs, env, stbl) }()
		vt := alMapGetOr(stbl, "__cur_var_tys", map[any]any{})
		st2 := alPut(stbl, "__cur_var_tys", alPut(vt, stringDowncase(alStr(sym)), ity))
		return xarT15PjtrLetstarTysLoop(alTail(bnds), env, st2)
	}
}

// Track `mv-let`/`bind` binding types in `stbl` for TypeScript alongside Rust.
func xarT15PjtrMvletTys(stbl any, vars any, prod any, lang string) any {
	if (alEqual(lang, "ts") && (!(stbl == nil)) && alTruthy(xarProperListP(vars))) {
		vals := func() any {
			if (pairp(prod) && symbolp(alHead(prod)) && alEqual(stringDowncase(alStr(alHead(prod))), "values")) {
				return alTail(prod)
			} else if (pairp(vars) && (alTail(vars) == nil)) {
				return []any{prod}
			} else {
				return nil
			}
		}()
		vt := alMapGetOr(stbl, "__cur_var_tys", map[any]any{})
		return alPut(stbl, "__cur_var_tys", xarStblMvletTysLoop(vars, vals, stbl, vt))
	} else {
		return xarStblMvletTys(stbl, vars, prod, lang)
	}
}

// Track lambda parameter types in `stbl` for TypeScript alongside Rust.
func xarT15PjtrLambdaTys(stbl any, params any, lang string) any {
	if (alEqual(lang, "ts") && (!(stbl == nil))) {
		return xarStblWithParamTys(stbl, params)
	} else {
		return xarStblLambdaTys(stbl, params, lang)
	}
}

// Match a row-polymorphic function return against an actual argument sharing the same row variable.
// local
func xarT15PjtrRowRet(rty any, formalPs any, actualArgs any, env any, stbl any) any {
	rinfo := xarT15PjtrRecInfo(rty, env, stbl)
	if (alTruthy(rinfo) && alTruthy(nth(2, rinfo))) {
		rv := stringDowncase(alStr(nth(2, rinfo)))
		return xarT15PjtrRowRetLoop(formalPs, actualArgs, rv, rty, env, stbl)
	} else {
		return rty
	}
}

// Scan formal/actual parameter pairs to inherit a concrete record type when row variables match.
// local
func xarT15PjtrRowRetLoop(fps any, args any, rv string, fallback any, env any, stbl any) any {
	if ((!pairp(fps)) || (!pairp(args))) {
		return fallback
	} else {
		pinfo := xarT15PjtrRecInfo(alHead(fps), env, stbl)
		if (alTruthy(pinfo) &&
			alTruthy(nth(2, pinfo)) &&
			alEqual(stringDowncase(alStr(nth(2, pinfo))), rv)) {
			aty := xarT15PjtrInferTy(alHead(args), env, stbl)
			if (alTruthy(aty) && alTruthy(xarT15PjtrRecInfo(aty, env, stbl))) {
				return aty
			} else {
				return fallback
			}
		} else {
			return xarT15PjtrRowRetLoop(alTail(fps), alTail(args), rv, fallback, env, stbl)
		}
	}
}

// Infer the raw Alien type of an expression for TS record accessor dispatch, handling variables,
// seeded function returns, row-preserving calls, `put`/`del`, nested `get`, and `if`/`progn`.
// local
func xarT15PjtrInferTy(e any, env any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else if (pairp(e) && symbolp(alHead(e))) {
		hn := stringDowncase(alStr(alHead(e)))
		args := alTail(e)
		if alEqual(hn, "__xar_t15_call") {
			return nth(5, alHead(alTail(e)))
		} else if ((alTruthy(xarStrEq2(hn, "put", "map-put")) || alTruthy(xarStrEq2(hn, "del", "map-del"))) &&
			pairp(args)) {
			return xarT15PjtrInferTy(alHead(args), env, stbl)
		} else if (alTruthy(xarStrEq2(hn, "get", "map-get")) && pairp(args) && pairp(alTail(args))) {
			mty := xarT15PjtrInferTy(alHead(args), env, stbl)
			info := func() any { if alTruthy(mty) { return xarT15PjtrRecInfo(mty, env, stbl) }; return nil }()
			k := alHead(alTail(args))
			if (alTruthy(info) &&
				pairp(k) &&
				alEq(alHead(k), alSym("quote")) &&
				pairp(alTail(k)) &&
				symbolp(alHead(alTail(k)))) {
				fld := xarT15RecordField(info, alHead(alTail(k)))
				if alTruthy(fld) {
					return xarT15RecordFieldType(fld)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (alEqual(hn, "if") && pairp(args) && pairp(alTail(args))) {
			return alOr(
				xarT15PjtrInferTy(alHead(alTail(args)), env, stbl),
				func() any {
					return func() any { if pairp(alTail(alTail(args))) { return xarT15PjtrInferTy(alHead(alTail(alTail(args))), env, stbl) }; return nil }()
				},
			)
		} else if (alEqual(hn, "progn") && pairp(args)) {
			return xarT15PjtrInferTy(xarListLast(args), env, stbl)
		} else {
			cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
			k1 := func() any { if (cm == nil) { return hn }; return alCat(cm, "/", hn) }()
			rt := alOr(
				alGet(stbl, alCat("__t15_fn_ret_", k1)),
				func() any {
					return alGet(stbl, alCat("__t15_fn_ret_", hn))
				},
			)
			ps := alOr(
				alGet(stbl, alCat("__t15_fn_ps_", k1)),
				func() any {
					return alGet(stbl, alCat("__t15_fn_ps_", hn))
				},
			)
			if alTruthy(rt) {
				return xarT15PjtrRowRet(rt, ps, args, env, stbl)
			} else {
				return xarT15Infer(e, stbl)
			}
		}
	} else {
		return xarT15Infer(e, stbl)
	}
}

// Deterministic 8-hex FNV-1a hash used to name inline TS record accessors without collisions.
// local
func xarT15PjtrFnvLoop(s string, i int64, n int64, h int64) int64 {
	if (i >= n) {
		return h
	} else {
		return xarT15PjtrFnvLoop(s, alWrap((i + 1)), n, (alWrap(((h ^ alAt(s, i)) * 16777619)) & 4294967295))
	}
}

// Format one 4-bit nibble as a lowercase hex digit.
// local
func xarT15PjtrHex1(d int64) string {
	return alSub("0123456789abcdef", d, alWrap((d + 1)))
}

// Convert a 32-bit hash integer into an 8-character lowercase hex string.
// local
func xarT15PjtrHex8(h int64, k int64, acc any) string {
	if (k <= 0) {
		return bytesConcat(acc)
	} else {
		return xarT15PjtrHex8(alShr(h, 4), alWrap((k - 1)), alCons(xarT15PjtrHex1((h & 15)), acc))
	}
}

// Compute an 8-character lowercase hex digest for `s`.
// local
func xarT15PjtrHash8(s string) string {
	return xarT15PjtrHex8(xarT15PjtrFnvLoop(s, 0, alLen(s), 2166136261), 8, nil)
}

// Test whether a raw type expression mentions any active generic type variable in `tpset`.
// local
func xarT15PjtrHasTvarP(ty any, tpset any) bool {
	if (tpset == nil) {
		return nil
	} else if symbolp(ty) {
		return alHas(tpset, stringDowncase(alStr(ty)))
	} else if pairp(ty) {
		return (alTruthy(xarT15PjtrHasTvarP(alHead(ty), tpset)) ||
			alTruthy(xarT15PjtrHasTvarP(alTail(ty), tpset)))
	} else {
		return nil
	}
}

// Build the TS typed record accessor descriptor `#(inline-p name rec-ts key-str ret-ts nullable-p)`
// for a `(get r ':k)` call, or `nil` when `r` is not a statically known record with declared `:k`.
// local
func xarT15PjtrTsGetSpec(args any, env any, stbl any) any {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return nil
	} else {
		karg := alHead(alTail(args))
		if (!(pairp(karg) &&
			alEq(alHead(karg), alSym("quote")) &&
			pairp(alTail(karg)) &&
			symbolp(alHead(alTail(karg))) &&
			alTruthy(stringEqAt(alStr(alHead(alTail(karg))), 0, ":")))) {
			return nil
		} else {
			mty := xarT15PjtrInferTy(alHead(args), env, stbl)
			info := func() any { if alTruthy(mty) { return xarT15PjtrRecInfo(mty, env, stbl) }; return nil }()
			ksym := alHead(alTail(karg))
			fld := func() any { if alTruthy(info) { return xarT15RecordField(info, ksym) }; return nil }()
			if (fld == nil) {
				return nil
			} else {
				kw := xarEnvKw(env)
				kstr := alStr(ksym)
				klow := stringDowncase(kstr)
				kstem0 := xarPascalIdent(alSub(kstr, 1, alLen(kstr)), kw)
				kcoll := xarT15KstemCollP(alHead(info), klow, kstem0, kw)
				kstem := func() any { if alTruthy(kcoll) { return alCat(kstem0, "_", alSub(xarT15PjtrHash8(klow), 0, 4)) }; return kstem0 }()
				fty := xarT15RecordFieldType(fld)
				opt := xarT15RecordOptionalP(fld)
				isNull := alOr(opt, func() any { return xarTyOptP(fty) })
				rt0 := xarRenderTypeIn(fty, "ts", kw, env, stbl)
				retTs := func() any { if (alTruthy(opt) && (!alTruthy(xarTyOptP(fty)))) { return func() any { if (alTruthy(xarStrContainsP(rt0, "=>")) && (!alTruthy(xarParenWrappedP(rt0)))) { return alCat("(", rt0, ") | null") }; return alCat(rt0, " | null") }() }; return rt0 }()
				inMod := (!(xarEnvCurmod(env) == nil))
				recTs := func() any { if (symbolp(mty) && (!alTruthy(inMod))) { return xarRenderTypeIn(mty, "ts", kw, env, stbl) }; return xarT15RenderRecord(mty, "ts", kw, env, stbl, nil) }()
				tpset := xarEffTpset(nil, stbl)
				isGen := alOr(xarT15PjtrHasTvarP(fty, tpset), func() any { return xarT15PjtrHasTvarP(mty, tpset) })
				nm0 := func() any { if (symbolp(mty) && (!alTruthy(inMod))) { return alCat(xarSanitizeIdent(alStr(mty), "ts", kw), "Get", kstem) }; return alCat("alRec", xarT15PjtrHash8(alCat(recTs, "|", klow, "|", retTs)), "Get", kstem) }()
				nm := xarT11Fresh(nm0, stbl)
				return []any{isGen, nm, recTs, kstr, retTs, isNull}
			}
		}
	}
}

// Render `(car x)` or `(cdr x)` using tuple indexing (`.0`/`.1` in Rust, `[0]`/`[1]` in Py/JS/TS)
// when `x` is statically typed as `(pair ...)`, preserving legacy `head(...)`/`tail(...)` otherwise.
func xarT15PjtrRenderCarcdr(hn string, arg any, env any, stbl any, lang string) string {
	e := xarRenderExpr(arg, env, stbl, lang)
	ty := xarInferArgTy(arg, stbl)
	isPair := (pairp(ty) && symbolp(alHead(ty)) && alEqual(stringDowncase(alStr(alHead(ty))), "pair"))
	if (alTruthy(isPair) && alEqual(lang, "rust")) {
		return alCat(xarWrapRecv(e), func() any { if alEqual(hn, "car") { return ".0" }; return ".1" }())
	} else if alTruthy(isPair) {
		return alCat(xarWrapRecv(e), func() any { if alEqual(hn, "car") { return "[0]" }; return "[1]" }())
	} else {
		return alCat(func() any { if alEqual(hn, "car") { return "head(" }; return "tail(" }(), e, ")")
	}
}

// Render `(get m k)` / `(map-get m k)` across Python, JS, TypeScript, and Rust: TypeScript routes
// statically known record reads through typed accessors, and JS/TS normalize missing keys to `null`.
func xarT15PjtrRenderGet(args any, env any, stbl any, lang string) string {
	spec := func() any { if alEqual(lang, "ts") { return xarT15PjtrTsGetSpec(args, env, stbl) }; return nil }()
	if (!(spec == nil)) {
		mstr := xarRenderExpr(alHead(args), env, stbl, "ts")
		if alTruthy(alAt(spec, 0)) {
			accExpr := alCat(xarWrapRecv(mstr), ".get(sym(", xarEscapeStr(alAt(spec, 3)), "))")
			if alTruthy(alAt(spec, 5)) {
				return alCat("((", accExpr, " ?? null) as ", alAt(spec, 4), ")")
			} else {
				return alCat("(", accExpr, " as ", alAt(spec, 4), ")")
			}
		} else {
			return alCat(alAt(spec, 1), "(", mstr, ")")
		}
	} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return alCat("(", xarWrapRecv(xarRenderExpr(alHead(args), env, stbl, lang)), ".get(", xarRenderExpr(alHead(alTail(args)), env, stbl, lang), ") ?? null)")
	} else {
		return alCat(xarWrapRecv(xarRenderExpr(alHead(args), env, stbl, lang)), ".get(", xarRenderExpr(alHead(alTail(args)), env, stbl, lang), ")")
	}
}

// Emit one TypeScript typed record accessor function from its descriptor vector.
// local
func xarT15PjtrFmtTsAccessor(spec []any) string {
	nm := alAt(spec, 1)
	recTs := alAt(spec, 2)
	kstr := alAt(spec, 3)
	retTs := alAt(spec, 4)
	isNull := alAt(spec, 5)
	getE := alCat("r.get(sym(", xarEscapeStr(kstr), "))")
	body := func() any { if alTruthy(isNull) { return alCat("(", getE, " ?? null) as ", retTs) }; return alCat(getE, " as ", retTs) }()
	return alCat("function ", nm, "(r: ", recTs, "): ", retTs, " {\n  return ", body, ";\n}\n\n")
}

// Walk a list of expressions collecting deduplicated TS typed record accessor descriptors.
// local
func xarT15PjtrTsCollectList(xs any, env any, stbl any, seen any, acc any) (any, any) {
	if (!pairp(xs)) {
		return seen, acc
	} else {
		s1, a1 := xarT15PjtrTsCollectExpr(alHead(xs), env, stbl, seen, acc)
		return xarT15PjtrTsCollectList(alTail(xs), env, stbl, s1, a1)
	}
}

// Walk `let` / `let*` / `par-let` binding initializers while updating `stbl` identically to rendering.
// local
func xarT15PjtrTsCollectLet(bnds any, isStar bool, env any, outer any, cur any, seen any, acc any) (any, any, any) {
	if (!pairp(bnds)) {
		return cur, seen, acc
	} else {
		b := alHead(bnds)
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		evalSt := func() any { if alTruthy(isStar) { return cur }; return outer }()
		s1, a1 := xarT15PjtrTsCollectExpr(rhs, env, evalSt, seen, acc)
		cur2 := xarT15PjtrLetTys(cur, []any{b}, true, env, "ts")
		return xarT15PjtrTsCollectLet(alTail(bnds), isStar, env, outer, cur2, s1, a1)
	}
}

// Walk `cond` / `case` / `match` clauses collecting TS record accessors from guards and bodies.
// local
func xarT15PjtrTsCollectClauses(cls any, isCond bool, env any, stbl any, seen any, acc any) (any, any) {
	if (!pairp(cls)) {
		return seen, acc
	} else {
		c := alHead(cls)
		if (!pairp(c)) {
			return xarT15PjtrTsCollectClauses(alTail(cls), isCond, env, stbl, seen, acc)
		} else {
			s1, a1 := func() any { if alTruthy(isCond) { return xarT15PjtrTsCollectExpr(alHead(c), env, stbl, seen, acc) }; return alValues(seen, acc) }()
			s2, a2 := xarT15PjtrTsCollectList(alTail(c), env, stbl, s1, a1)
			return xarT15PjtrTsCollectClauses(alTail(cls), isCond, env, stbl, s2, a2)
		}
	}
}

// Collect TS record accessor descriptors from one expression AST, matching `xar-t15-pjtr-render-get`.
// local
func xarT15PjtrTsCollectExpr(e any, env any, stbl any, seen any, acc any) (any, any) {
	if ((!pairp(e)) || (!symbolp(alHead(e)))) {
		if pairp(e) {
			return xarT15PjtrTsCollectList(e, env, stbl, seen, acc)
		} else {
			return seen, acc
		}
	} else {
		hn := stringDowncase(alStr(alHead(e)))
		args := alTail(e)
		if alTruthy(xarStrEq2(hn, "quote", "quasiquote")) {
			return seen, acc
		} else if (alTruthy(xarStrEq2(hn, "get", "map-get")) && (xarProperListLen(args) == 2)) {
			spec := xarT15PjtrTsGetSpec(args, env, stbl)
			add := alAnd(
				spec,
				func() any {
					return ((!(alTruthy(alAt(spec, 0)))) && (!(alHas(seen, alAt(spec, 1)))))
				},
			)
			s1 := func() any { if alTruthy(add) { return alPut(seen, alAt(spec, 1), true) }; return seen }()
			a1 := func() any { if alTruthy(add) { return alCons(spec, acc) }; return acc }()
			return xarT15PjtrTsCollectList(args, env, stbl, s1, a1)
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(args)) {
			st2, s1, a1 := xarT15PjtrTsCollectLet(alHead(args), alEqual(hn, "let*"), env, stbl, stbl, seen, acc)
			return xarT15PjtrTsCollectList(alTail(args), env, st2, s1, a1)
		} else if (alTruthy(xarStrEq2(hn, "bind", "mv-let")) && pairp(args) && pairp(alTail(args))) {
			s1, a1 := xarT15PjtrTsCollectExpr(alHead(alTail(args)), env, stbl, seen, acc)
			st2 := xarT15PjtrMvletTys(stbl, alHead(args), alHead(alTail(args)), "ts")
			return xarT15PjtrTsCollectList(alTail(alTail(args)), env, st2, s1, a1)
		} else if (alTruthy(xarStrEq2(hn, "lambda", "fn")) && pairp(args)) {
			st2 := xarT15PjtrLambdaTys(stbl, alHead(args), "ts")
			return xarT15PjtrTsCollectList(alTail(args), env, st2, seen, acc)
		} else if alEqual(hn, "cond") {
			return xarT15PjtrTsCollectClauses(args, true, env, stbl, seen, acc)
		} else if (alTruthy(xarStrEq2(hn, "case", "match")) && pairp(args)) {
			s1, a1 := xarT15PjtrTsCollectExpr(alHead(args), env, stbl, seen, acc)
			return xarT15PjtrTsCollectClauses(alTail(args), nil, env, stbl, s1, a1)
		} else if alEqual(hn, "__xar_t15_call") {
			return xarT15PjtrTsCollectList(alTail(alTail(args)), env, stbl, seen, acc)
		} else if alEqual(hn, "__xar_t15_generic") {
			return xarT15PjtrTsCollectList(alTail(alTail(args)), env, stbl, seen, acc)
		} else {
			return xarT15PjtrTsCollectList(args, env, stbl, seen, acc)
		}
	}
}

// Collect TS record accessors from one `def`/`def-`/`defun`/`defun-local` body under its param types.
// local
func xarT15PjtrTsCollectDef(f any, env any, stbl any, seen any, acc any) any {
	_, _, tparams0 := xarSplitFnHdr(alHead(alTail(f)))
	tparams, _ := xarPartitionTparams(tparams0)
	_, tpset := xarDisambigTparams(tparams, xarEnvKw(env), nil)
	st1 := xarStblWithParamTys(xarStblWithTpset(stbl, tpset), nth(2, f))
	rest := alTail(alTail(alTail(f)))
	body := func() any { if (pairp(rest) && alEq(alHead(rest), alSym("->")) && pairp(alTail(rest))) { return alTail(alTail(rest)) }; return rest }()
	return xarT15PjtrTsCollectList(body, env, st1, seen, acc)
}

// Collect TS record accessors across top-level forms, inline modules, and impl member bodies.
// local
func xarT15PjtrTsCollectForms(forms any, env any, stbl any, seen any, acc any) (any, any) {
	if (!pairp(forms)) {
		return seen, acc
	} else {
		f := alHead(forms)
		hn := func() any { if (pairp(f) && symbolp(alHead(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		s1, a1 := func() any {
	if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
		cm := xarEnvCurmod(env)
		nm := stringDowncase(alStr(alHead(alTail(f))))
		nmod := func() any { if (cm == nil) { return nm }; return alCat(cm, "/", nm) }()
		menv := xarEnvWithMod(env, nmod, xarEnvAliases(env), xarEnvUnqual(env))
		return xarT15PjtrTsCollectForms(alTail(alTail(f)), menv, stbl, seen, acc)
	} else if ((alTruthy(xarStrEq2(hn, "def", "def-")) || alTruthy(xarStrEq2(hn, "defun", "defun-local"))) &&
		pairp(alTail(alTail(f))) &&
		alTruthy(xarFnHdrP(alHead(alTail(f))))) {
		return xarT15PjtrTsCollectDef(f, env, stbl, seen, acc)
	} else if alTruthy(xarImplFormP(f)) {
		return xarT15PjtrTsCollectForms(xarImplMembers(f), env, stbl, seen, acc)
	} else if (alTruthy(xarTraitFormP(f)) ||
		alTruthy(xarStrEq2(hn, "struct", "defstruct")) ||
		alTruthy(xarStrEq2(hn, "data", "type")) ||
		alTruthy(xarStrEq2(hn, "import", "export"))) {
		return alValues(seen, acc)
	} else {
		return xarT15PjtrTsCollectExpr(f, env, stbl, seen, acc)
	}
}()
		return xarT15PjtrTsCollectForms(alTail(forms), env, stbl, s1, a1)
	}
}

// Emit all deduplicated TypeScript typed record accessor functions needed by `forms`.
func xarT15PjtrTsAccessors(forms any, env any, stbl any) string {
	_, specs := xarT15PjtrTsCollectForms(forms, env, stbl, map[any]any{}, nil)
	if (specs == nil) {
		return ""
	} else {
		return bytesConcat(xarMapList(reverse(specs), xarT15PjtrFmtTsAccessor))
	}
}

// Scan `body` for `Protocol[...]` clauses and collect the distinct TypeVar names they reference.
// local
func xarT15PjtrPyProtoTvarsLoop(body string, pos int64, acc any) any {
	i := stringFind(body, "Protocol[", pos)
	if (i < 0) {
		return acc
	} else {
		j := stringFind(body, "]", alWrap((i + 9)))
		if (j < 0) {
			return acc
		} else {
			inner := alSub(body, alWrap((i + 9)), j)
			parts := xarT15PjtrSplitCsv(inner, 0, alLen(inner), 0, nil)
			return xarT15PjtrPyProtoTvarsLoop(body, alWrap((j + 1)), xarT15PjtrDedupAdd(parts, acc))
		}
	}
}

// Strip leading ASCII whitespace from `s` so comma-separated Python TypeVar names never start with spaces.
// local
func xarT15PjtrLtrim(s string, i int64, n int64) string {
	if (i >= n) {
		return ""
	} else if (alAt(s, i) <= 32) {
		return xarT15PjtrLtrim(s, alWrap((i + 1)), n)
	} else {
		return alSub(s, i, n)
	}
}

// Split a comma-separated identifier list (`"A, B, Elem"`) trimming spaces around each entry.
// local
func xarT15PjtrSplitCsv(s string, i int64, n int64, st int64, acc any) any {
	if (i >= n) {
		tok := xarTrim(xarT15PjtrLtrim(alSub(s, st, n), 0, alWrap((n - st))))
		return reverse(func() any { if (alLen(tok) > 0) { return alCons(tok, acc) }; return acc }())
	} else if (alAt(s, i) == 44) {
		tok := xarTrim(xarT15PjtrLtrim(alSub(s, st, i), 0, alWrap((i - st))))
		return xarT15PjtrSplitCsv(
			s,
			alWrap((i + 1)),
			n,
			alWrap((i + 1)),
			func() any { if (alLen(tok) > 0) { return alCons(tok, acc) }; return acc }(),
		)
	} else {
		return xarT15PjtrSplitCsv(s, alWrap((i + 1)), n, st, acc)
	}
}

// Emit Python `TypeVar`, `Annotated`, `Any`, and T15 helpers only when referenced in `body`.
// local
func xarT15PjtrPreludePy(body string) string {
	tvs := xarT15PjtrPyProtoTvarsLoop(body, 0, nil)
	hasRec := xarStrContainsP(body, "Annotated[dict[")
	hasT15 := alOr(
		(!(tvs == nil)),
		func() any {
			return alOr(hasRec, func() any { return xarStrContainsP(body, "__xar_w0") })
		},
	)
	tvS := func() any {
		if (tvs == nil) {
			return ""
		} else {
			return alCat("from typing import TypeVar\n", bytesConcat(
				xarMapList(
					tvs,
					func(v any) any {
						return alCat(v, " = TypeVar(\"", v, "\")\n")
					},
				),
			))
		}
	}()
	annS := func() any { if alTruthy(hasRec) { return "from typing import Annotated, Any\n" }; return "" }()
	mput := func() any {
		if (alTruthy(hasRec) &&
			alTruthy(xarStrContainsP(body, "map_put(")) &&
			(!(alTruthy(xarStrContainsP(body, "def map_put("))))) {
			return "def map_put(m, k, v): return {**m, k: v}\n"
		} else {
			return ""
		}
	}()
	mdel := func() any {
		if (alTruthy(hasRec) &&
			alTruthy(xarStrContainsP(body, "map_del(")) &&
			(!(alTruthy(xarStrContainsP(body, "def map_del("))))) {
			return "def map_del(m, k): return {kk: vv for kk, vv in m.items() if kk != k}\n"
		} else {
			return ""
		}
	}()
	consS := func() any {
		if (alTruthy(hasT15) &&
			alTruthy(xarStrContainsP(body, "cons(")) &&
			(!(alTruthy(xarStrContainsP(body, "def cons("))))) {
			return "def cons(a, b): return (a, b)\n"
		} else {
			return ""
		}
	}()
	return alCat(tvS, annS, mput, mdel, consS)
}

// Emit TS `AlRecord<T>` alias and JS/TS T15 record/pair helpers only when referenced.
// local
func xarT15PjtrPreludeJsts(body string, isTs bool) string {
	hasAlrec := alAnd(isTs, func() any { return xarStrContainsP(body, "AlRecord<") })
	hasRec := alOr(
		hasAlrec,
		func() any {
			return alOr(
				alAnd(isTs, func() any { return xarStrContainsP(body, "ReadonlyMap<unknown, unknown>") }),
				func() any {
					return alAnd((!alTruthy(isTs)), func() any { return xarStrContainsP(body, "Map<symbol, *>") })
				},
			)
		},
	)
	hasT15 := alOr(
		hasRec,
		func() any {
			return alOr(
				xarStrContainsP(body, "__xar_w0"),
				func() any {
					return alOr(
						xarStrContainsP(body, "Object.freeze({"),
						func() any {
							return xarStrContainsP(body, "export const ")
						},
					)
				},
			)
		},
	)
	alrecS := func() any { if alTruthy(hasAlrec) { return "type AlRecord<T> = ReadonlyMap<symbol, T[keyof T]>;\n" }; return "" }()
	a := func() any { if alTruthy(isTs) { return ": any" }; return "" }()
	mput := func() any {
		if (alTruthy(hasRec) &&
			alTruthy(xarStrContainsP(body, "mapPut(")) &&
			(!(alTruthy(xarStrContainsP(body, "function mapPut("))))) {
			return alCat("function mapPut(m", a, ", k", a, ", v", a, ")", a, " { const out = new Map(m); out.set(k, v); return out; }\n")
		} else {
			return ""
		}
	}()
	mdel := func() any {
		if (alTruthy(hasRec) &&
			alTruthy(xarStrContainsP(body, "mapDel(")) &&
			(!(alTruthy(xarStrContainsP(body, "function mapDel("))))) {
			return alCat("function mapDel(m", a, ", k", a, ")", a, " { const out = new Map(m); out.delete(k); return out; }\n")
		} else {
			return ""
		}
	}()
	consS := func() any {
		if (alTruthy(hasT15) &&
			alTruthy(xarStrContainsP(body, "cons(")) &&
			(!(alTruthy(xarStrContainsP(body, "function cons"))))) {
			if alTruthy(isTs) {
				return "function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }\n"
			} else {
				return "function cons(a, b) { return [a, b]; }\n"
			}
		} else {
			return ""
		}
	}()
	return alCat(alrecS, mput, mdel, consS)
}

// Emit Rust T15 `cons` and `concat` helpers only when T15 traits/impls reference them.
// local
func xarT15PjtrPreludeRust(body string) string {
	hasT15 := alOr(
		xarStrContainsP(body, " where "),
		func() any {
			return alOr(xarStrContainsP(body, "> for "), func() any { return xarStrContainsP(body, ">::") })
		},
	)
	consS := func() any {
		if (alTruthy(hasT15) &&
			alTruthy(xarStrContainsP(body, "cons(")) &&
			(!(alTruthy(xarStrContainsP(body, "fn cons"))))) {
			return "fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }\n"
		} else {
			return ""
		}
	}()
	catS := func() any {
		if (alTruthy(hasT15) &&
			alTruthy(xarStrContainsP(body, "concat(")) &&
			(!(alTruthy(xarStrContainsP(body, "fn concat"))))) {
			return "fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!(\"{}{}\", a.as_ref(), b.as_ref()) }\n"
		} else {
			return ""
		}
	}()
	return alCat(consS, catS)
}

// Emit Wave-T15 target prelude additions needed by `body` (`AlRecord<T>`, Python `TypeVar`/`Annotated`/`Any`).
func xarT15PjtrPrelude(body string, lang string) string {
	if alEqual(lang, "py") {
		return xarT15PjtrPreludePy(body)
	} else if alEqual(lang, "ts") {
		return xarT15PjtrPreludeJsts(body, true)
	} else if alEqual(lang, "js") {
		return xarT15PjtrPreludeJsts(body, nil)
	} else if alEqual(lang, "rust") {
		return xarT15PjtrPreludeRust(body)
	} else {
		return ""
	}
}

// Format wrapped `(record ...)` / `(!record ...)` items with one field per line, keeping `&open [r]` together at the end.
// local
func xarT15CompactRecordItems(items any, col int64, sep string, acc any) string {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else if (alEq(alHead(items), alSym("&open")) && pairp(alTail(items))) {
		return bytesConcat(reverse(alCons(alCat(sep, "&open ", xarFmtCompactFlat(alHead(alTail(items)))), acc)))
	} else {
		return xarT15CompactRecordItems(
			alTail(items),
			col,
			sep,
			alCons(xarFmtCompactNode(alHead(items), col), alCons(sep, acc)),
		)
	}
}

// Emit the generic Go `alNarrow[T]` helper for typed record field reads and optional pointer wrapping.
// local
func xarT15GoPreludeNarrow(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"alNarrow"(
			"func alNarrow[T any](x any) T {\n",
			"\tvar zero T\n",
			"\tif x == nil { return zero }\n",
			"\tif v, ok := x.(T); ok { return v }\n",
			"\tswitch any(zero).(type) {\n",
			"\tcase int64:\n",
			"\t\tif n, ok := x.(int); ok { return any(int64(n)).(T) }\n",
			"\t\tif p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }\n",
			"\tcase *int64:\n",
			"\t\tswitch n := x.(type) {\n",
			"\t\tcase int64: return any(&n).(T)\n",
			"\t\tcase int: v := int64(n); return any(&v).(T)\n",
			"\t\t}\n",
			"\tcase *string:\n",
			"\t\tif s, ok := x.(string); ok { return any(&s).(T) }\n",
			"\tcase *bool:\n",
			"\t\tif b, ok := x.(bool); ok { return any(&b).(T) }\n",
			"\tcase *float64:\n",
			"\t\tif f, ok := x.(float64); ok { return any(&f).(T) }\n",
			"\t}\n",
			"\treturn x.(T)\n",
			"}\n",
		),
		"alSliceHeadOpt"(
			"func alSliceHeadOpt[T any](xs []T) *T {\n",
			"\tif len(xs) == 0 { return nil }\n",
			"\tv := xs[0]\n",
			"\treturn &v\n",
			"}\n",
		),
	)
}

