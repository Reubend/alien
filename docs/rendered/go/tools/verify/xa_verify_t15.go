// [Alien pure view (go) | 332 fns, 0 structs | 0 effectful]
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

// Case-folded name test, the reader's symbol identity.
// local
func xanT15Is(x any, name string) bool {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), name))
}

// Keyword symbol (`:host`, `:where`, `:type`, `:opt`).
func xanT15KwP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 0) && (alAt(s, 0) == 58))
		}()))
}

// Declared names may never start with a space (design 4.3): the checker's record encoding reserves them.
func xanT15SpaceSymP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 0) && (alAt(s, 0) == 32))
		}()))
}

// The reserved-name diagnostic of design 4.3.
// local
func xanT15SpaceErr(x any) any {
	return alCons(nil, alCat("Type error: type name |", alStr(x), "| is reserved: names may not start with a space"))
}

// Prefix of every synthesized record struct; user source may never spell it.
func xanT15RecPfx() any {
	return "__xan_rec_"
}

// Hex digit of a nibble.
// local
func xanT15Hexd(v int64) string {
	return alSub("0123456789abcdef", v, alWrap((v + 1)))
}

// FNV-1a-32 of a string, over its bytes.
// local
func xanT15FnvLoop(s string, i int64, h int64) int64 {
	if (i >= alLen(s)) {
		return h
	} else {
		return xanT15FnvLoop(s, alWrap((i + 1)), (alWrap(((h ^ alAt(s, i)) * 16777619)) & 4294967295))
	}
}

// Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name).
func xanT15Fnv32Hex(s string) string {
	return xanT15Hex8(xanT15FnvLoop(s, 0, 2166136261), 7, "")
}

// Format the low 32 bits of `h` as eight hex digits.
// local
func xanT15Hex8(h int64, i int64, acc string) string {
	if (i < 0) {
		return acc
	} else {
		return xanT15Hex8(alShr(h, 4), alWrap((i - 1)), alCat(xanT15Hexd((h & 15)), acc))
	}
}

// Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped.
// local
func xanT15FindSym(stk any, needle string) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alEq(alHead(alHead(stk)), alSym("quote")) {
			return xanT15FindSym(alTail(stk), needle)
		} else {
			return xanT15FindSym(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), needle)
		}
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(xanStrContainsP(stringDowncase(alStr(alHead(stk))), needle))) {
		return alHead(stk)
	} else {
		return xanT15FindSym(alTail(stk), needle)
	}
}

// Recognize a `(record ...)` / `(!record ...)` type form.
func xanT15RecFormP(x any) bool {
	return (pairp(x) &&
		alTruthy(xanProperListP(x)) &&
		(alTruthy(xanT15Is(alHead(x), "record")) || alTruthy(xanT15Is(alHead(x), "!record"))))
}

// Most record types one annotation may nest (design 4.1).
// local
func xanT15RecDepthCap() any {
	return 16
}

// Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
// `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
// `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
// local
func xanT15Rctx(ralias any, reg any, canon any, refs any, aliases any, defs any) any {
	return []any{ralias, reg, canon, refs, aliases, defs}
}

// Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key.
// local
func xanT15Rinfo(sname any, closed any, fields any) any {
	return []any{sname, closed, fields}
}

// Value-field name of record field `idx`.
// local
func xanT15Kfield(idx int64) string {
	return alCat("k", alStr(idx))
}

// Presence-flag field name of optional record field `idx`.
// local
func xanT15Hfield(idx int64) string {
	return alCat("h", alStr(idx))
}

// Accessor or updater symbol of a synthesized record struct.
func xanT15RecOp(sname string, op string) any {
	return alSym(alCat(stringDowncase(sname), "-", op))
}

// Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`.
// local
func xanT15RefineShape(ty any) any {
	if (pairp(ty) &&
		alTruthy(xanProperListP(ty)) &&
		(xanProperListLen(ty) >= 3) &&
		symbolp(alHead(ty)) &&
		alTruthy(xanNameSymP(alHead(alTail(ty)))) &&
		(!alTruthy(xanT15KwP(alHead(alTail(ty))))) &&
		pairp(nth(2, ty))) {
		return []any{alHead(ty), alHead(alTail(ty)), alTail(alTail(ty))}
	} else {
		return nil
	}
}

// Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
// already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
// local
func xanT15FieldRefine(ty any, refs any, aliases any, depth int64) any {
	if (depth > 32) {
		return nil
	} else if (symbolp(ty) && (!(ty == nil)) && alHas(aliases, stringDowncase(alStr(ty)))) {
		r := xanT18RecFollowRefine(ty, aliases, 0)
		if (r == nil) {
			return nil
		} else {
			return xanT15RefineMerge(r, refs, aliases, depth)
		}
	} else {
		r := xanT15RefineShape(ty)
		if (r == nil) {
			return nil
		} else {
			return xanT15RefineMerge(r, refs, aliases, depth)
		}
	}
}

// Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours.
// local
func xanT15RefineMerge(r any, refs any, aliases any, depth int64) any {
	inner := xanT15FieldRefine(alHead(r), refs, aliases, alWrap((depth + 1)))
	if (inner == nil) {
		return r
	} else {
		return []any{
			alHead(inner),
			alHead(alTail(r)),
			xanAppendFast(
				xanT15SubstSymList(nth(2, inner), alHead(alTail(inner)), alHead(alTail(r))),
				nth(2, r),
			),
		}
	}
}

// Substitute a symbol by a term in every form of a list (quoted data untouched).
func xanT15SubstSymList(xs any, from any, to_2 any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xanT15SubstSym(alHead(xs), from, to_2), xanT15SubstSymList(alTail(xs), from, to_2))
	}
}

// Substitute a symbol by a term in one form, leaving quoted data and shadowed `let`/`let*` scopes untouched.
func xanT15SubstSym(e any, from any, to_2 any) any {
	return xanT12SubstPred(e, from, to_2)
}

// True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
// symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
// local
func xanT15NestedRecP(ty any, rc any, top bool, depth int64) bool {
	if (depth > 64) {
		return true
	} else if alTruthy(xanT15RecFormP(ty)) {
		return (!alTruthy(top))
	} else if (symbolp(ty) && (!(ty == nil))) {
		s := stringDowncase(alStr(ty))
		return (((!alTruthy(top)) && alHas(alAt(rc, 0), s)) ||
			((!alTruthy(top)) && alTruthy(stringEqAt(s, 0, xanT15RecPfx()))))
	} else if (pairp(ty) && alEq(alHead(ty), alSym("quote"))) {
		return nil
	} else if (pairp(ty) && alTruthy(xanProperListP(ty))) {
		return xanT15NestedRecListP(alTail(ty), rc, depth)
	} else {
		return nil
	}
}

// xan-t15-nested-rec-p over the arguments of a container type.
// local
func xanT15NestedRecListP(xs any, rc any, depth int64) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xanT15NestedRecP(alHead(xs), rc, nil, alWrap((depth + 1)))) {
		return true
	} else {
		return xanT15NestedRecListP(alTail(xs), rc, depth)
	}
}

// Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
// are beyond the direct-field boundary of design 4.7 and fail closed.
// local
func xanT15NestedT12P(ty any, aliases any, top bool, depth int64) bool {
	if (depth > 64) {
		return true
	} else if (symbolp(ty) && (!(ty == nil))) {
		return ((!alTruthy(top)) && (!(xanT18RecFollowRefine(ty, aliases, 0) == nil)))
	} else if (!(pairp(ty) && alTruthy(xanProperListP(ty)))) {
		return nil
	} else if alEq(alHead(ty), alSym("quote")) {
		return (!alTruthy(top))
	} else if ((!alTruthy(top)) && (!(xanT15RefineShape(ty) == nil))) {
		return true
	} else if (alTruthy(xanT15Is(alHead(ty), "vec")) && (xanProperListLen(ty) == 3) && symbolp(nth(2, ty))) {
		return true
	} else if alTruthy(xanT15Is(alHead(ty), "or")) {
		return xanT15NestedT12ListP(alTail(ty), aliases, top, depth)
	} else {
		return xanT15NestedT12ListP(alTail(ty), aliases, nil, depth)
	}
}

// xan-t15-nested-t12-p over a list of type arguments.
// local
func xanT15NestedT12ListP(xs any, aliases any, top bool, depth int64) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xanT15NestedT12P(alHead(xs), aliases, top, alWrap((depth + 1)))) {
		return true
	} else {
		return xanT15NestedT12ListP(alTail(xs), aliases, top, depth)
	}
}

// Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error.
// local
func xanT15ParseFields(fs any, seen map[string]bool, acc any) any {
	if (fs == nil) {
		return alCons(true, alCons(true, reverse(acc)))
	} else if alTruthy(xanT15Is(alHead(fs), "&open")) {
		if (alTail(fs) == nil) {
			return alCons(true, alCons(nil, reverse(acc)))
		} else if (pairp(alTail(fs)) &&
			(alTail(alTail(fs)) == nil) &&
			symbolp(alHead(alTail(fs))) &&
			(!alTruthy(xanT15KwP(alHead(alTail(fs)))))) {
			return alCons(nil, alCat("Unmodelled record operation: row variable ", alStr(alHead(alTail(fs)))))
		} else {
			return alCons(nil, "Type error: &open must end a record type")
		}
	} else {
		f := alHead(fs)
		if (!(pairp(f) && alTruthy(xanProperListP(f)))) {
			return alCons(nil, alCat("Type error: malformed record field ", formatSexp(f), ", expected (:key T) or (:key :opt T)"))
		} else if (!alTruthy(xanT15KwP(alHead(f)))) {
			return alCons(nil, alCat("Type error: record key must be a keyword symbol, got ", formatSexp(alHead(f))))
		} else if (!(((xanProperListLen(f) == 2) && (!alTruthy(xanT15KwP(alHead(alTail(f)))))) ||
			((xanProperListLen(f) == 3) &&
				alTruthy(xanT15Is(alHead(alTail(f)), ":opt")) &&
				(!(alTruthy(xanT15KwP(nth(2, f)))))))) {
			return alCons(nil, alCat("Type error: malformed record field ", formatSexp(f), ", expected (:key T) or (:key :opt T)"))
		} else if alHas(seen, stringDowncase(alStr(alHead(f)))) {
			return alCons(nil, alCat("Type error: duplicate record key ", stringDowncase(alStr(alHead(f)))))
		} else {
			return xanT15ParseFields(
				alTail(fs),
				alPut(seen, stringDowncase(alStr(alHead(f))), true),
				alCons([]any{
					stringDowncase(alStr(alHead(f))),
					(xanProperListLen(f) == 2),
					func() any { if (xanProperListLen(f) == 2) { return alHead(alTail(f)) }; return nth(2, f) }(),
				}, acc),
			)
		}
	}
}

// Insert one parsed field into a key-sorted list.
// local
func xanT15InsField(f any, xs any) any {
	if (xs == nil) {
		return []any{f}
	} else if alTruthy(xanT15StrLt(alAt(f, 0), alAt(alHead(xs), 0), 0)) {
		return alCons(f, xs)
	} else {
		return alCons(alHead(xs), xanT15InsField(f, alTail(xs)))
	}
}

// Bytewise string order (shorter prefix first), the canonical key order.
func xanT15StrLt(a string, b string, i int64) bool {
	if (i >= alLen(b)) {
		return nil
	} else if (i >= alLen(a)) {
		return true
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xanT15StrLt(a, b, alWrap((i + 1)))
	}
}

// Sort parsed fields by key.
// local
func xanT15SortFields(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xanT15SortFields(alTail(xs), xanT15InsField(alHead(xs), acc))
	}
}

// True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil.
// local
func xanT15NullableP(ty any) bool {
	return ((ty == nil) ||
		alTruthy(xanT15Is(ty, "any")) ||
		alTruthy(xanT15Is(ty, "nil")) ||
		(pairp(ty) &&
			(alTruthy(xanT15Is(alHead(ty), "?")) ||
				(alTruthy(xanT15Is(alHead(ty), "or")) && (!(member(nil, alTail(ty)) == nil))))))
}

// Canonicalize a record form, registering it (and every record nested in a field) in the context. Returns
// `(vec ok sname-or-error rc)`.
func xanT15CanonRec(r any, rc any, depth int64) any {
	if (depth > xanT15RecDepthCap()) {
		return []any{nil, "Type error: record type nests deeper than 16 levels", rc}
	} else {
		pf := xanT15ParseFields(alTail(r), map[any]any{}, nil)
		if (alHead(pf) == nil) {
			return []any{nil, alTail(pf), rc}
		} else {
			fr := xanT15CanonFields(xanT15SortFields(alTail(alTail(pf)), nil), rc, depth, 0, nil)
			if (alAt(fr, 0) == nil) {
				return fr
			} else {
				return xanT15Register(alHead(alTail(pf)), alAt(fr, 1), alAt(fr, 2))
			}
		}
	}
}

// True when a canonical field type names a registered record shape any of whose fields (recursively) is refined.
func xanT15RefinedRecP(ty any, rc any) bool {
	ri := func() any { if (symbolp(ty) && (!(ty == nil))) { return alMapGetOr(alAt(rc, 1), stringDowncase(alStr(ty)), nil) }; return nil }()
	return ((!(ri == nil)) && alTruthy(xanT15RefinedFieldsP(alAt(ri, 2), rc)))
}

// True when some field carries refinement predicates or is itself a refined nested record.
// local
func xanT15RefinedFieldsP(fs any, rc any) bool {
	if (fs == nil) {
		return nil
	} else if (!(alAt(alHead(fs), 5) == nil)) {
		return true
	} else if alTruthy(xanT15RefinedRecP(alAt(alHead(fs), 2), rc)) {
		return true
	} else {
		return xanT15RefinedFieldsP(alTail(fs), rc)
	}
}

// Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
// their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
// local
func xanT15CanonFields(fs any, rc any, depth int64, idx int64, acc any) any {
	if (fs == nil) {
		return []any{true, reverse(acc), rc}
	} else {
		f := alHead(fs)
		raw := alAt(f, 2)
		aliases := alAt(rc, 4)
		rr := xanT15CanonFtype(raw, rc, depth)
		if (alAt(rr, 0) == nil) {
			return rr
		} else if alTruthy(xanT15NestedRecP(alAt(rr, 1), alAt(rr, 2), true, 0)) {
			return []any{
				nil,
				alCat("Unmodelled record operation: record nested inside a container in field ", alAt(f, 0)),
				rc,
			}
		} else if alTruthy(xanT15NestedT12P(raw, aliases, true, 0)) {
			return []any{
				nil,
				alCat("Unmodelled record operation: Wave-T12 type nested inside record field ", alAt(f, 0)),
				rc,
			}
		} else if alTruthy(xanT15RefinedRecP(alAt(rr, 1), alAt(rr, 2))) {
			return []any{
				nil,
				alCat("Unmodelled record operation: record with refined fields nested in record field ", alAt(f, 0)),
				rc,
			}
		} else {
			ref := xanT15FieldRefine(raw, alAt(rc, 3), aliases, 0)
			ty := func() any { if (ref == nil) { return alAt(rr, 1) }; return alHead(ref) }()
			preds := func() any { if (ref == nil) { return nil }; return xanT15SubstSymList(nth(2, ref), alHead(alTail(ref)), alSym("__xan_fld")) }()
			return xanT15CanonFields(
				alTail(fs),
				alAt(rr, 2),
				depth,
				alWrap((idx + 1)),
				alCons([]any{alAt(f, 0), alAt(f, 1), ty, idx, xanT15NullableP(ty), preds}, acc),
			)
		}
	}
}

// Canonicalize one field type: a direct record form or record alias becomes its struct name.
// local
func xanT15CanonFtype(raw any, rc any, depth int64) any {
	if alTruthy(xanT15RecFormP(raw)) {
		return xanT15CanonRec(raw, rc, alWrap((depth + 1)))
	} else if (symbolp(raw) && (!(raw == nil)) && alHas(alAt(rc, 0), stringDowncase(alStr(raw)))) {
		return []any{true, alSym(alGet(alAt(rc, 0), stringDowncase(alStr(raw)))), rc}
	} else if (pairp(raw) && alTruthy(xanProperListP(raw)) && alTruthy(xanT15FindRecForm([]any{raw}))) {
		return []any{nil, "Unmodelled record operation: record nested inside a container", rc}
	} else {
		return []any{true, raw, rc}
	}
}

// True when a record form occurs anywhere inside a type.
// local
func xanT15FindRecForm(stk any) bool {
	if (stk == nil) {
		return nil
	} else if alTruthy(xanT15RecFormP(alHead(stk))) {
		return true
	} else if pairp(alHead(stk)) {
		return xanT15FindRecForm(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else {
		return xanT15FindRecForm(alTail(stk))
	}
}

// Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included).
// local
func xanT15CanonText(closed bool, fs any) string {
	return formatSexp(
		alCons(alSym("record"), xanT15CanonTextFields(
			fs,
			func() any { if alTruthy(closed) { return nil }; return []any{alSym("&open")} }(),
		)),
	)
}

// Field part of xan-t15-canon-text.
// local
func xanT15CanonTextFields(fs any, tail any) any {
	if (fs == nil) {
		return tail
	} else {
		f := alHead(fs)
		return alCons([]any{
			alSym(alAt(f, 0)),
			func() any { if alTruthy(alAt(f, 1)) { return alSym(":req") }; return alSym(":opt") }(),
			alAt(f, 2),
			alAt(f, 5),
		}, xanT15CanonTextFields(alTail(fs), tail))
	}
}

// Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions).
// local
func xanT15Register(closed bool, fs any, rc any) any {
	txt := xanT15CanonText(closed, fs)
	if alHas(alAt(rc, 2), txt) {
		return []any{true, alGet(alAt(rc, 2), txt), rc}
	} else {
		nm := xanT15FreshName(alCat(xanT15RecPfx(), xanT15Fnv32Hex(txt)), alAt(rc, 1), 1)
		return []any{
			true,
			nm,
			xanT15Rctx(
				alAt(rc, 0),
				alPut(alAt(rc, 1), nm, xanT15Rinfo(nm, closed, fs)),
				alPut(alAt(rc, 2), txt, nm),
				alAt(rc, 3),
				alAt(rc, 4),
				alAt(rc, 5),
			),
		}
	}
}

// First free struct name for a hash (the base, then `_2`, `_3`, ...).
// local
func xanT15FreshName(base string, reg any, n int64) string {
	nm := func() any { if (n == 1) { return base }; return alCat(base, "_", alStr(n)) }()
	if alHas(reg, nm) {
		return xanT15FreshName(base, reg, alWrap((n + 1)))
	} else {
		return nm
	}
}

// Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases).
// local
func xanT15CollectAliases(forms any, aliases any) any {
	if (forms == nil) {
		return aliases
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("type")) &&
		alTruthy(xanProperListP(alHead(forms))) &&
		(xanProperListLen(alHead(forms)) == 3) &&
		symbolp(alHead(alTail(alHead(forms))))) {
		return xanT15CollectAliases(
			alTail(forms),
			alPut(aliases, stringDowncase(alStr(alHead(alTail(alHead(forms))))), nth(2, alHead(forms))),
		)
	} else {
		return xanT15CollectAliases(alTail(forms), aliases)
	}
}

// Register every record alias, following alias-of-alias chains; generic record aliases fail closed.
// local
func xanT15RegAliases(ks any, rc any) any {
	if (ks == nil) {
		return []any{true, nil, rc}
	} else {
		r := xanT15AliasRec(alHead(ks), rc, 0)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15RegAliases(alTail(ks), alAt(r, 2))
		}
	}
}

// Resolve one alias: when it reaches a record, register the shape and map the alias to the struct.
// local
func xanT15AliasRec(k string, rc any, depth int64) any {
	body := alGet(alAt(rc, 4), k)
	if (depth > 32) {
		return []any{true, nil, rc}
	} else if alHas(alAt(rc, 0), k) {
		return []any{true, alGet(alAt(rc, 0), k), rc}
	} else if alTruthy(xanT15RecFormP(body)) {
		r := xanT15CanonRec(body, rc, 0)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			rc2 := alAt(r, 2)
			return []any{
				true,
				alAt(r, 1),
				xanT15Rctx(
					alPut(alAt(rc2, 0), k, alAt(r, 1)),
					alAt(rc2, 1),
					alAt(rc2, 2),
					alAt(rc2, 3),
					alAt(rc2, 4),
					alAt(rc2, 5),
				),
			}
		}
	} else if (symbolp(body) && (!(body == nil)) && alHas(alAt(rc, 4), stringDowncase(alStr(body)))) {
		r := xanT15AliasRec(stringDowncase(alStr(body)), rc, alWrap((depth + 1)))
		if ((alAt(r, 0) == nil) || (alAt(r, 1) == nil)) {
			return r
		} else {
			rc2 := alAt(r, 2)
			return []any{
				true,
				alAt(r, 1),
				xanT15Rctx(
					alPut(alAt(rc2, 0), k, alAt(r, 1)),
					alAt(rc2, 1),
					alAt(rc2, 2),
					alAt(rc2, 3),
					alAt(rc2, 4),
					alAt(rc2, 5),
				),
			}
		}
	} else {
		return []any{true, nil, rc}
	}
}

// Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset.
// local
func xanT15GenericRecAlias(forms any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("type")) &&
		pairp(alTail(alHead(forms))) &&
		pairp(alHead(alTail(alHead(forms)))) &&
		alTruthy(xanT15FindRecForm(alTail(alTail(alHead(forms)))))) {
		return alHead(alHead(alTail(alHead(forms))))
	} else {
		return xanT15GenericRecAlias(alTail(forms))
	}
}

// Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
// `(vec ok form-or-err rc)`.
func xanT15RwTypes(e any, rc any) any {
	if alTruthy(xanT15RecFormP(e)) {
		r := xanT15CanonRec(e, rc, 0)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return []any{true, alSym(alAt(r, 1)), alAt(r, 2)}
		}
	} else if (!pairp(e)) {
		return []any{true, e, rc}
	} else if alEq(alHead(e), alSym("quote")) {
		return []any{true, e, rc}
	} else {
		a := xanT15RwTypes(alHead(e), rc)
		if (alAt(a, 0) == nil) {
			return a
		} else {
			d := xanT15RwTypes(alTail(e), alAt(a, 2))
			if (alAt(d, 0) == nil) {
				return d
			} else {
				return []any{true, alCons(alAt(a, 1), alAt(d, 1)), alAt(d, 2)}
			}
		}
	}
}

// Struct declaration of one record shape: a value field per key and a presence flag per optional key.
// local
func xanT15StructDecl(ri any) any {
	return alCons(alSym("struct"), alCons(alSym(alAt(ri, 0)), xanT18RecOpenStructFields(ri, xanT15StructFields(alAt(ri, 2), nil))))
}

// Field list of xan-t15-struct-decl.
// local
func xanT15StructFields(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		ty := func() any { if (alTruthy(alAt(f, 1)) || alTruthy(alAt(f, 4))) { return alAt(f, 2) }; return []any{alSym("?"), alAt(f, 2)} }()
		a1 := alCons([]any{alSym(xanT15Kfield(alAt(f, 3))), ty}, acc)
		return xanT15StructFields(
			alTail(fs),
			func() any { if alTruthy(alAt(f, 1)) { return a1 }; return alCons([]any{alSym(xanT15Hfield(alAt(f, 3))), alSym("bool")}, a1) }(),
		)
	}
}

// Struct declarations of every registered shape, dependencies (nested shapes) first.
// local
func xanT15StructDecls(rc any) any {
	return xanT15StructDeclsLoop(mapKeys(alAt(rc, 1)), rc, map[any]any{}, nil)
}

// Depth-first emission of shapes so a nested shape is declared before its container.
// local
func xanT15StructDeclsLoop(ks any, rc any, done any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		r := xanT15EmitShape(alHead(ks), rc, done, acc)
		return xanT15StructDeclsLoop(alTail(ks), rc, alHead(r), alTail(r))
	}
}

// Emit one shape after the shapes its fields name.
// local
func xanT15EmitShape(nm string, rc any, done any, acc any) any {
	if alHas(done, nm) {
		return alCons(done, acc)
	} else {
		ri := alGet(alAt(rc, 1), nm)
		r := xanT15EmitDeps(alAt(ri, 2), rc, alPut(done, nm, true), acc)
		return alCons(alHead(r), alCons(xanT15StructDecl(ri), alTail(r)))
	}
}

// Emit the shapes named by a field list.
// local
func xanT15EmitDeps(fs any, rc any, done any, acc any) any {
	if (fs == nil) {
		return alCons(done, acc)
	} else {
		ty := alAt(alHead(fs), 2)
		if (symbolp(ty) && (!(ty == nil)) && alHas(alAt(rc, 1), alStr(ty))) {
			r := xanT15EmitShape(alStr(ty), rc, done, acc)
			return xanT15EmitDeps(alTail(fs), rc, alHead(r), alTail(r))
		} else {
			return xanT15EmitDeps(alTail(fs), rc, done, acc)
		}
	}
}

// Struct name a (rewritten) type denotes when it is exactly a record, following record aliases.
func xanT15TyRec(ty any, rc any) any {
	if (!(symbolp(ty) && (!(ty == nil)))) {
		return nil
	} else if alHas(alAt(rc, 1), alStr(ty)) {
		return alStr(ty)
	} else if alHas(alAt(rc, 0), stringDowncase(alStr(ty))) {
		return alGet(alAt(rc, 0), stringDowncase(alStr(ty)))
	} else {
		return nil
	}
}

// Walker environment: #(vars rc sigs) where `vars` maps a bound name to its record kind (`'none` when bound but
// not a record, `'clo` when bound to a closure result) and `sigs` maps a def or constructor name to
// `(param-types ret-type)`.
// local
func xanT15Wenv(vars any, rc any, sigs any) any {
	return []any{vars, rc, sigs}
}

// Look up a field of a record by key.
// local
func xanT15FieldOf(ri any, k string) any {
	return xanT15FieldOfLoop(alAt(ri, 2), k)
}

// Loop of xan-t15-field-of.
// local
func xanT15FieldOfLoop(fs any, k string) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alAt(alHead(fs), 0), k) {
		return alHead(fs)
	} else {
		return xanT15FieldOfLoop(alTail(fs), k)
	}
}

// Literal record key `(quote :k)`, case-folded, or nil.
// local
func xanT15LitKey(k any) any {
	if (pairp(k) &&
		alEq(alHead(k), alSym("quote")) &&
		pairp(alTail(k)) &&
		(alTail(alTail(k)) == nil) &&
		alTruthy(xanT15KwP(alHead(alTail(k))))) {
		return stringDowncase(alStr(alHead(alTail(k))))
	} else {
		return nil
	}
}

// Walk result constructors: success `(vec t expr kind)` or failure `(vec nil msg nil)`.
// local
func xanT15Ok(e any, k any) any {
	return []any{true, e, k}
}

// Failure result of the record walker.
// local
func xanT15Bad(msg string) any {
	return []any{nil, msg, nil}
}

// Rewrite a list of argument forms, each with no record context, returning `(vec ok exprs kinds)`.
// local
func xanT15RwArgs(xs any, wenv any, acc any, kacc any) any {
	if (!pairp(xs)) {
		return []any{true, reverse(acc), reverse(kacc)}
	} else {
		r := xanT15RwExpr(alHead(xs), wenv, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15RwArgs(alTail(xs), wenv, alCons(alAt(r, 1), acc), alCons(alAt(r, 2), kacc))
		}
	}
}

// True when any kind in a list is a record (a record value escaping into an unmodelled position).
// local
func xanT15AnyRecK(ks any) bool {
	if (ks == nil) {
		return nil
	} else if stringp(alHead(ks)) {
		return true
	} else {
		return xanT15AnyRecK(alTail(ks))
	}
}

// A map literal `(map ':k v ...)` with literal keyword keys.
// local
func xanT15MapLitP(e any) bool {
	return (pairp(e) &&
		alTruthy(xanProperListP(e)) &&
		alEq(alHead(e), alSym("map")) &&
		alTruthy(xanT15LitPairsP(alTail(e))))
}

// Even list whose keys are literal keywords.
// local
func xanT15LitPairsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && pairp(alTail(xs)) && (!(xanT15LitKey(alHead(xs)) == nil))) {
		return xanT15LitPairsP(alTail(alTail(xs)))
	} else {
		return nil
	}
}

// Rewrite an expression expected to produce record `want` (a struct name or nil): a literal map becomes a checked
// struct construction, anything else is rewritten normally.
func xanT15RwExpr(e any, wenv any, want any) any {
	if (stringp(want) && alTruthy(xanT15MapLitP(e))) {
		return xanT15RwLit(e, wenv, want)
	} else if symbolp(e) {
		k := func() any { if ((!(e == nil)) && alHas(alAt(wenv, 0), e)) { return alGet(alAt(wenv, 0), e) }; return nil }()
		return xanT15Ok(e, func() any { if (stringp(k) || alEq(k, alSym("clo"))) { return k }; return nil }())
	} else if (!(pairp(e) && alTruthy(xanProperListP(e)))) {
		return xanT15Ok(e, nil)
	} else if (!symbolp(alHead(e))) {
		r := xanT15RwArgs(e, wenv, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else if alTruthy(xanT15AnyRecK(alAt(r, 2))) {
			return xanT15Bad("Unmodelled record operation: record value in a dynamic call")
		} else {
			return xanT15Ok(alAt(r, 1), nil)
		}
	} else if alEq(alHead(e), alSym("quote")) {
		return xanT15Ok(e, nil)
	} else {
		return xanT15RwForm(e, wenv, want)
	}
}

// Dispatch a symbol-headed form: binders, control flow, record operations, known calls and everything else.
// local
func xanT15RwForm(e any, wenv any, want any) any {
	hd := alHead(e)
	if alHas(alAt(wenv, 0), hd) {
		return xanT15RwGeneric(e, wenv)
	} else if alTruthy(member(hd, []any{alSym("let"), alSym("let*"), alSym("par-let")})) {
		return xanT15RwLet(e, wenv, want)
	} else if alTruthy(member(hd, []any{alSym("bind"), alSym("mv-let"), alSym("match"), alSym("case")})) {
		return xanT15RwScoped(e, wenv, want)
	} else if alEq(hd, alSym("lambda")) {
		return xanT15RwLambda(e, wenv)
	} else if alTruthy(member(hd, []any{alSym("if"), alSym("progn"), alSym("when"), alSym("unless")})) {
		return xanT15RwCtl(e, wenv, want)
	} else if alEq(hd, alSym("cond")) {
		return xanT15RwCond(e, wenv, want)
	} else if alTruthy(member(hd, []any{alSym("funcall"), alSym("apply")})) {
		r := xanT15RwGeneric(e, wenv)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Ok(alAt(r, 1), alSym("clo"))
		}
	} else if (alTruthy(xanT15RecOpNameP(hd)) && (!(alHas(alAt(wenv, 2), stringDowncase(alStr(hd)))))) {
		return xanT15RwRecop(e, wenv)
	} else if alHas(alAt(wenv, 2), stringDowncase(alStr(hd))) {
		return xanT15RwCall(e, wenv)
	} else {
		return xanT15RwGeneric(e, wenv)
	}
}

// Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing.
func xanT15PatSyms(p any, acc any) any {
	if (symbolp(p) && (!(p == nil)) && (!(alEq(p, true))) && (!alTruthy(xanT15KwP(p)))) {
		return alCons(p, acc)
	} else if (!pairp(p)) {
		return acc
	} else if alEq(alHead(p), alSym("quote")) {
		return acc
	} else {
		return xanT15PatSyms(alTail(p), xanT15PatSyms(alHead(p), acc))
	}
}

// Shadow every listed name (bound to a non-record local).
func xanT15EnvNone(syms any, env any) any {
	if (syms == nil) {
		return env
	} else {
		return xanT15EnvNone(alTail(syms), alPut(env, alHead(syms), alSym("none")))
	}
}

// `bind` / `mv-let` / `match` / `case`: the producer or scrutinee keeps the outer scope, the names a binder or
// pattern introduces shadow outer bindings in the bodies, and `case` datums are never rewritten.
// local
func xanT15RwScoped(e any, wenv any, want any) any {
	if (!(pairp(alTail(e)) && pairp(alTail(alTail(e))))) {
		return xanT15RwGeneric(e, wenv)
	} else if alTruthy(member(alHead(e), []any{alSym("bind"), alSym("mv-let")})) {
		pr := xanT15RwExpr(nth(2, e), wenv, nil)
		if (alAt(pr, 0) == nil) {
			return pr
		} else if alTruthy(xanT15ReckP(alAt(pr, 2))) {
			return xanT15Bad("Unmodelled record operation: record value in a bind producer")
		} else {
			w2 := xanT15Wenv(
				xanT15EnvNone(xanT15PatSyms(alHead(alTail(e)), nil), alAt(wenv, 0)),
				alAt(wenv, 1),
				alAt(wenv, 2),
			)
			r := xanT15RwTails(alTail(alTail(alTail(e))), w2, want, nil, nil, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15Ok(
					alCons(alHead(e), alCons(alHead(alTail(e)), alCons(alAt(pr, 1), alAt(r, 1)))),
					alAt(r, 2),
				)
			}
		}
	} else {
		sr := xanT15RwExpr(alHead(alTail(e)), wenv, nil)
		if (alAt(sr, 0) == nil) {
			return sr
		} else if (alEq(alHead(e), alSym("match")) &&
			stringp(alAt(sr, 2)) &&
			alTruthy(xanT18aT15ArmsP(alTail(alTail(e))))) {
			return xanT18aT15Match(e, sr, wenv, want)
		} else if alTruthy(xanT15ReckP(alAt(sr, 2))) {
			return xanT15Bad("Unmodelled record operation: record value as a match or case scrutinee")
		} else {
			r := xanT15RwArms(alTail(alTail(e)), wenv, want, alEq(alHead(e), alSym("match")), nil, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15Ok(alCons(alHead(e), alCons(alAt(sr, 1), alAt(r, 1))), xanT15JoinKinds(alAt(r, 2)))
			}
		}
	}
}

// Clauses of `match` (pattern names shadow) or `case` (datums kept verbatim); every body is a tail.
// local
func xanT15RwArms(cls any, wenv any, want any, pat bool, acc any, ks any) any {
	if (!pairp(cls)) {
		return []any{true, reverse(acc), ks}
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)))) {
			return xanT15Bad("Unmodelled record operation: malformed match or case clause")
		} else {
			w2 := func() any {
				if alTruthy(pat) {
					return xanT15Wenv(
						xanT15EnvNone(xanT15PatSyms(alHead(cl), nil), alAt(wenv, 0)),
						alAt(wenv, 1),
						alAt(wenv, 2),
					)
				} else {
					return wenv
				}
			}()
			br := xanT15RwTails(alTail(cl), w2, want, nil, nil, nil)
			if (alAt(br, 0) == nil) {
				return br
			} else {
				return xanT15RwArms(
					alTail(cls),
					wenv,
					want,
					pat,
					alCons(alCons(alHead(cl), alAt(br, 1)), acc),
					alCons(alAt(br, 2), ks),
				)
			}
		}
	}
}

// Builtins that read or update maps: the record operations of design 4.4.
// local
func xanT15RecOpNameP(hd any) bool {
	return (!(member(
		hd,
		[]any{
			alSym("get"),
			alSym("map-get"),
			alSym("get-or"),
			alSym("map-get-or"),
			alSym("has"),
			alSym("map-has"),
			alSym("put"),
			alSym("map-put"),
			alSym("del"),
			alSym("map-del"),
			alSym("len"),
			alSym("map-len"),
			alSym("map-merge"),
			alSym("map-keys"),
			alSym("map-vals"),
		},
	) == nil))
}

// An ordinary form: rewrite the arguments; a record argument here would escape the model, so it fails closed.
// local
func xanT15RwGeneric(e any, wenv any) any {
	r := xanT15RwArgs(alTail(e), wenv, nil, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else if alTruthy(xanT15AnyRecK(alAt(r, 2))) {
		return xanT15Bad(alCat("Unmodelled record operation: record value passed to ", alStr(alHead(e))))
	} else {
		return xanT15Ok(alCons(alHead(e), alAt(r, 1)), nil)
	}
}

// `if` / `progn` / `when` / `unless`: tails inherit the expected record and must agree on their record kind.
// local
func xanT15RwCtl(e any, wenv any, want any) any {
	n := xanProperListLen(e)
	if (n < 2) {
		return xanT15Ok(e, nil)
	} else {
		c := func() any { if alEq(alHead(e), alSym("progn")) { return nil }; return xanT15RwExpr(alHead(alTail(e)), wenv, nil) }()
		if ((!(c == nil)) && (alAt(c, 0) == nil)) {
			return c
		} else {
			head := func() any { if alEq(alHead(e), alSym("progn")) { return []any{alSym("progn")} }; return []any{alHead(e), alAt(c, 1)} }()
			rest := func() any { if alEq(alHead(e), alSym("progn")) { return alTail(e) }; return alTail(alTail(e)) }()
			r := xanT15RwTails(rest, wenv, want, alEq(alHead(e), alSym("if")), nil, nil)
			implicitNil := alOr(
				member(alHead(e), []any{alSym("when"), alSym("unless")}),
				func() any {
					return (alEq(alHead(e), alSym("if")) && (n == 3))
				},
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15Ok(
					xanAppendFast(head, alAt(r, 1)),
					func() any { if alTruthy(implicitNil) { return xanT15JoinKinds([]any{alAt(r, 2), nil}) }; return alAt(r, 2) }(),
				)
			}
		}
	}
}

// Rewrite body forms: non-final forms of a sequence carry no record context; for `if` every branch is a tail.
// Returns `(vec ok exprs kind)`; tails that disagree on their record kind yield no kind.
// local
func xanT15RwTails(xs any, wenv any, want any, allTails bool, acc any, ks any) any {
	if (!pairp(xs)) {
		return []any{true, reverse(acc), xanT15JoinKinds(ks)}
	} else {
		tailP := alOr(allTails, func() any { return (alTail(xs) == nil) })
		r0 := xanT15RwExpr(alHead(xs), wenv, func() any { if alTruthy(tailP) { return want }; return nil }())
		co := func() any {
			if (alTruthy(tailP) &&
				alTruthy(alAt(r0, 0)) &&
				stringp(want) &&
				stringp(alAt(r0, 2)) &&
				(!(alEqual(alAt(r0, 2), want)))) {
				return xanT18RecCoerceOpen(alAt(r0, 1), alAt(r0, 2), want, alAt(wenv, 1))
			} else {
				return nil
			}
		}()
		r := func() any { if (co == nil) { return r0 }; return co }()
		if (alAt(r, 0) == nil) {
			return r
		} else if ((!alTruthy(tailP)) && stringp(alAt(r, 2))) {
			return xanT15Bad("Unmodelled record operation: discarded record value")
		} else {
			return xanT15RwTails(
				alTail(xs),
				wenv,
				want,
				allTails,
				alCons(alAt(r, 1), acc),
				func() any { if alTruthy(tailP) { return alCons(alAt(r, 2), ks) }; return ks }(),
			)
		}
	}
}

// One record kind when every tail agrees on it, else nil (the caller then treats the value as unmodelled).
// local
func xanT15JoinKinds(ks any) any {
	if (ks == nil) {
		return nil
	} else if (!stringp(alHead(ks))) {
		if alTruthy(xanT15AnyRecK(ks)) {
			return alSym("mixed")
		} else {
			return nil
		}
	} else if (alTail(ks) == nil) {
		return alHead(ks)
	} else if alEqual(alHead(ks), xanT15JoinKinds(alTail(ks))) {
		return alHead(ks)
	} else {
		return alSym("mixed")
	}
}

// `cond` clauses: tests carry no record context, bodies are tails.
// local
func xanT15RwCond(e any, wenv any, want any) any {
	r := xanT15RwClauses(alTail(e), wenv, want, nil, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xanT15Ok(alCons(alSym("cond"), alAt(r, 1)), xanT15JoinKinds(alAt(r, 2)))
	}
}

// Loop of xan-t15-rw-cond.
// local
func xanT15RwClauses(cls any, wenv any, want any, acc any, ks any) any {
	if (!pairp(cls)) {
		return []any{true, reverse(acc), ks}
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)))) {
			return xanT15RwClauses(alTail(cls), wenv, want, alCons(cl, acc), ks)
		} else {
			tr := func() any { if (alEq(alHead(cl), true) || alTruthy(xanT15Is(alHead(cl), "else"))) { return xanT15Ok(alHead(cl), nil) }; return xanT15RwExpr(alHead(cl), wenv, nil) }()
			if (alAt(tr, 0) == nil) {
				return tr
			} else {
				br := xanT15RwTails(alTail(cl), wenv, want, nil, nil, nil)
				if (alAt(br, 0) == nil) {
					return br
				} else {
					return xanT15RwClauses(
						alTail(cls),
						wenv,
						want,
						alCons(alCons(alAt(tr, 1), alAt(br, 1)), acc),
						alCons(alAt(br, 2), ks),
					)
				}
			}
		}
	}
}

// True for a kind that carries a record (a struct name, or tails disagreeing on one).
// local
func xanT15ReckP(k any) bool {
	return (stringp(k) || alEq(k, alSym("mixed")))
}

// Bind one let binder (`x` or `(x T)`) given its rewritten initializer's kind, enforcing the no-cast rule.
// local
func xanT15BindOne(b any, wenv any, initR any) any {
	typed := pairp(alHead(b))
	nm := func() any { if alTruthy(typed) { return alHead(alHead(b)) }; return alHead(b) }()
	want := func() any { if alTruthy(typed) { return xanT15TyRec(alHead(alTail(alHead(b))), alAt(wenv, 1)) }; return nil }()
	co := func() any { if (stringp(want) && stringp(alAt(initR, 2)) && (!(alEqual(want, alAt(initR, 2))))) { return xanT18RecCoerceOpen(alAt(initR, 1), alAt(initR, 2), want, alAt(wenv, 1)) }; return nil }()
	ir := func() any { if (co == nil) { return initR }; return co }()
	k := alAt(ir, 2)
	if (alAt(ir, 0) == nil) {
		return ir
	} else if alEq(k, alSym("mixed")) {
		return xanT15Bad("Unmodelled record operation: record value with an ambiguous shape")
	} else if (stringp(want) && (!(alEqual(want, k)))) {
		return xanT15Bad(alCat("Type error: cannot cast an untyped value into (record ...) at a let binder; pass it", " through a typed function parameter"))
	} else if (alTruthy(typed) && stringp(k) && (!(alEqual(want, k)))) {
		return xanT15Bad(alCat("Unmodelled record operation: record bound to ", alStr(nm), " at another type"))
	} else {
		return xanT15Ok(
			[]any{alHead(b), alAt(ir, 1)},
			func() any {
				if stringp(k) {
					return k
				} else if alEq(k, alSym("clo")) {
					return alSym("clo")
				} else {
					return alSym("none")
				}
			}(),
		)
	}
}

// Rewrite let/let* bindings: `seq` threads the environment through the initializers (let*), otherwise every
// initializer sees the outer environment. Returns `(vec ok binds vars)`.
// local
func xanT15RwBinds(bs any, wenv any, seq bool, vars any, acc any) any {
	if (!pairp(bs)) {
		return []any{true, reverse(acc), vars}
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil))) {
			return xanT15RwBinds(alTail(bs), wenv, seq, vars, alCons(b, acc))
		} else {
			ienv := func() any { if alTruthy(seq) { return xanT15Wenv(vars, alAt(wenv, 1), alAt(wenv, 2)) }; return wenv }()
			want := func() any { if pairp(alHead(b)) { return xanT15TyRec(alHead(alTail(alHead(b))), alAt(wenv, 1)) }; return nil }()
			ir := xanT15RwExpr(alHead(alTail(b)), ienv, want)
			if (alAt(ir, 0) == nil) {
				return ir
			} else {
				br := xanT15BindOne(b, wenv, ir)
				if (alAt(br, 0) == nil) {
					return br
				} else {
					nm := func() any { if pairp(alHead(b)) { return alHead(alHead(b)) }; return alHead(b) }()
					return xanT15RwBinds(
						alTail(bs),
						wenv,
						seq,
						func() any { if symbolp(nm) { return alPut(vars, nm, alAt(br, 2)) }; return vars }(),
						alCons(alAt(br, 1), acc),
					)
				}
			}
		}
	}
}

// `let` / `let*`: bind, then rewrite the body with the record expectation on its tail.
// local
func xanT15RwLet(e any, wenv any, want any) any {
	if (!(pairp(alTail(e)) && alTruthy(xanProperListP(alHead(alTail(e)))))) {
		return xanT15RwGeneric(e, wenv)
	} else {
		br := xanT15RwBinds(alHead(alTail(e)), wenv, alEq(alHead(e), alSym("let*")), alAt(wenv, 0), nil)
		if (alAt(br, 0) == nil) {
			return br
		} else {
			r := xanT15RwTails(
				alTail(alTail(e)),
				xanT15Wenv(alAt(br, 2), alAt(wenv, 1), alAt(wenv, 2)),
				want,
				nil,
				nil,
				nil,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15Ok(alCons(alHead(e), alCons(alAt(br, 1), alAt(r, 1))), alAt(r, 2))
			}
		}
	}
}

// Bind a parameter list: a parameter of record type carries its record kind (guarded at the boundary), every other
// parameter shadows outer bindings of its name.
// local
func xanT15BindParams(ps any, rc any, vars any) any {
	if (!pairp(ps)) {
		return vars
	} else if symbolp(alHead(ps)) {
		return xanT15BindParams(
			alTail(ps),
			rc,
			func() any { if (alHead(ps) == nil) { return vars }; return alPut(vars, alHead(ps), alSym("none")) }(),
		)
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && pairp(alTail(alHead(ps)))) {
		k := xanT15TyRec(alHead(alTail(alHead(ps))), rc)
		return xanT15BindParams(
			alTail(ps),
			rc,
			alPut(vars, alHead(alHead(ps)), func() any { if stringp(k) { return k }; return alSym("none") }()),
		)
	} else {
		return xanT15BindParams(alTail(ps), rc, vars)
	}
}

// `lambda`: parameters bind, an annotated record return is the body's expectation; the closure itself is no record.
// local
func xanT15RwLambda(e any, wenv any) any {
	if (!(pairp(alTail(e)) && alTruthy(xanProperListP(alHead(alTail(e)))))) {
		return xanT15RwGeneric(e, wenv)
	} else {
		hasRet := alAnd(
			pairp(alTail(alTail(e))),
			func() any {
				return alAnd(xanArrowSymP(nth(2, e)), func() any { return pairp(alTail(alTail(alTail(e)))) })
			},
		)
		want := func() any { if alTruthy(hasRet) { return xanT15TyRec(nth(3, e), alAt(wenv, 1)) }; return nil }()
		head := func() any { if alTruthy(hasRet) { return []any{alSym("lambda"), alHead(alTail(e)), nth(2, e), nth(3, e)} }; return []any{alSym("lambda"), alHead(alTail(e))} }()
		body := func() any { if alTruthy(hasRet) { return alTail(alTail(alTail(alTail(e)))) }; return alTail(alTail(e)) }()
		r := xanT15RwTails(
			body,
			xanT15Wenv(
				xanT15BindParams(alHead(alTail(e)), alAt(wenv, 1), alAt(wenv, 0)),
				alAt(wenv, 1),
				alAt(wenv, 2),
			),
			want,
			nil,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Ok(xanAppendFast(head, alAt(r, 1)), nil)
		}
	}
}

// A call to a known def, constructor, accessor or updater: each argument meets its parameter's record type, a
// record never flows into a non-record parameter, and the result carries the declared return's record kind.
// local
func xanT15RwCall(e any, wenv any) any {
	sig := alGet(alAt(wenv, 2), stringDowncase(alStr(alHead(e))))
	pts := alHead(sig)
	if ((!(xanProperListLen(pts) == xanProperListLen(alTail(e)))) ||
		(!(member(alSym("&rest"), pts) == nil))) {
		return xanT15RwGeneric(e, wenv)
	} else {
		r := xanT15RwCallArgs(alTail(e), pts, wenv, alHead(e), 1, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Ok(alCons(alHead(e), alAt(r, 1)), xanT15TyRec(alHead(alTail(sig)), alAt(wenv, 1)))
		}
	}
}

// Loop of xan-t15-rw-call over arguments and parameter types.
// local
func xanT15RwCallArgs(as any, pts any, wenv any, f any, i int64, acc any) any {
	if (!pairp(as)) {
		return []any{true, reverse(acc), nil}
	} else {
		want := xanT15TyRec(alHead(pts), alAt(wenv, 1))
		r0 := xanT15RwExpr(alHead(as), wenv, want)
		co := func() any {
			if (alTruthy(alAt(r0, 0)) &&
				stringp(want) &&
				stringp(alAt(r0, 2)) &&
				(!(alEqual(alAt(r0, 2), want)))) {
				return xanT18RecCoerceOpen(alAt(r0, 1), alAt(r0, 2), want, alAt(wenv, 1))
			} else {
				return nil
			}
		}()
		r := func() any { if (co == nil) { return r0 }; return co }()
		k := alAt(r, 2)
		if (alAt(r, 0) == nil) {
			return r
		} else if (alTruthy(xanT15ReckP(k)) && (!(alEqual(k, want)))) {
			return xanT15Bad(alCat("Unmodelled record operation: record value passed as argument ", alStr(i), " of ", alStr(f), func() any { if stringp(want) { return " at another record shape" }; return "" }()))
		} else if (stringp(want) && alEq(k, alSym("clo"))) {
			return xanT15Bad(alCat("Unmodelled record operation: record obtained from a closure result (argument ", alStr(i), " of ", alStr(f), ")"))
		} else {
			return xanT15RwCallArgs(alTail(as), alTail(pts), wenv, f, alWrap((i + 1)), alCons(alAt(r, 1), acc))
		}
	}
}

// Check a literal record construction against its declared shape and build it in source evaluation order.
// local
func xanT15RwLit(e any, wenv any, want string) any {
	ri := alGet(alAt(alAt(wenv, 1), 1), want)
	return xanT15LitLoop(alTail(e), ri, wenv, 0, nil, nil, map[any]any{})
}

// Bind every literal value to a temporary in source order, then construct the struct from the bound fields.
// local
func xanT15LitLoop(xs any, ri any, wenv any, i int64, binds any, got any, seen map[string]bool) any {
	if (xs == nil) {
		return xanT15LitFinish(ri, reverse(binds), got)
	} else {
		k := xanT15LitKey(alHead(xs))
		f := xanT15FieldOf(ri, k)
		if alHas(seen, k) {
			return xanT15Bad(alCat("Type error: duplicate record key ", k))
		} else if ((f == nil) && alTruthy(alAt(ri, 1))) {
			return xanT15Bad(alCat("Type error: closed record does not accept key ", k))
		} else if (f == nil) {
			r := xanT15RwExpr(alHead(alTail(xs)), wenv, nil)
			tmp := alSym(alCat("__xan_m", alStr(i)))
			if (alAt(r, 0) == nil) {
				return r
			} else if alTruthy(xanT15ReckP(alAt(r, 2))) {
				return xanT15Bad(alCat("Unmodelled record operation: record value in extra key ", k))
			} else {
				return xanT15LitLoop(
					alTail(alTail(xs)),
					ri,
					wenv,
					alWrap((i + 1)),
					alCons([]any{tmp, alAt(r, 1)}, binds),
					got,
					alPut(seen, k, true),
				)
			}
		} else {
			want := xanT15TyRec(alAt(f, 2), alAt(wenv, 1))
			r := xanT15RwExpr(alHead(alTail(xs)), wenv, want)
			tmp := alSym(alCat("__xan_m", alStr(i)))
			if (alAt(r, 0) == nil) {
				return r
			} else if (alTruthy(xanT15ReckP(alAt(r, 2))) && (!(alEqual(alAt(r, 2), want)))) {
				return xanT15Bad(alCat("Unmodelled record operation: record value in field ", k))
			} else {
				return xanT15LitLoop(
					alTail(alTail(xs)),
					ri,
					wenv,
					alWrap((i + 1)),
					alCons([]any{
						tmp,
						func() any { if alTruthy(alAt(f, 1)) { return alAt(r, 1) }; return xanT15OptVal(f, alAt(r, 1)) }(),
					}, binds),
					alPut(func() any { if (got == nil) { return map[any]any{} }; return got }(), k, tmp),
					alPut(seen, k, true),
				)
			}
		}
	}
}

// Constructor call over the bound temporaries; a missing required key is the design's checked-literal error.
// local
func xanT15LitFinish(ri any, binds any, got any) any {
	args := xanT15LitArgs(
		alAt(ri, 2),
		func() any { if (got == nil) { return map[any]any{} }; return got }(),
		nil,
	)
	if stringp(args) {
		return xanT15Bad(alCat("Type error: record is missing required key ", args))
	} else {
		return xanT15Ok(
			[]any{
				alSym("let*"),
				binds,
				alCons(alSym(alCat("make-", stringDowncase(alAt(ri, 0)))), xanT18RecOpenLitArgs(ri, args)),
			},
			alAt(ri, 0),
		)
	}
}

// Constructor arguments in struct field order: a required key's temporary, an optional key's temporary and `t`
// when present or `nil nil` when absent; the first missing required key is returned as a string instead.
// local
func xanT15LitArgs(fs any, got any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if alHas(got, alAt(alHead(fs), 0)) {
		v := alGet(got, alAt(alHead(fs), 0))
		return xanT15LitArgs(
			alTail(fs),
			got,
			func() any { if alTruthy(alAt(alHead(fs), 1)) { return alCons(v, acc) }; return alCons(true, alCons(v, acc)) }(),
		)
	} else if alTruthy(alAt(alHead(fs), 1)) {
		return alAt(alHead(fs), 0)
	} else {
		return xanT15LitArgs(alTail(fs), got, alCons(nil, alCons(nil, acc)))
	}
}

// Rewrite a record operation whose receiver is a validated record; any other receiver keeps the plain map
// operation (which the kernel does not model, so it still fails closed downstream).
// local
func xanT15RwRecop(e any, wenv any) any {
	r0 := func() any { if pairp(alTail(e)) { return xanT15RwExpr(alHead(alTail(e)), wenv, nil) }; return xanT15Ok(nil, nil) }()
	if (alAt(r0, 0) == nil) {
		return r0
	} else if alEq(alAt(r0, 2), alSym("clo")) {
		return xanT15Bad(alCat("Unmodelled record operation: record obtained from a closure result in ", alStr(alHead(e))))
	} else if alEq(alAt(r0, 2), alSym("mixed")) {
		return xanT15Bad("Unmodelled record operation: record value with an ambiguous shape")
	} else if (!(stringp(alAt(r0, 2)))) {
		return xanT15RwGeneric(e, wenv)
	} else {
		return xanT15RecopOn(
			alHead(e),
			alAt(r0, 1),
			alGet(alAt(alAt(wenv, 1), 1), alAt(r0, 2)),
			alTail(alTail(e)),
			wenv,
		)
	}
}

// Dispatch one record operation by its (case-folded) builtin name.
// local
func xanT15RecopOn(op any, rx any, ri any, rest any, wenv any) any {
	s := stringDowncase(alStr(op))
	if alTruthy(member(op, []any{alSym("map-merge")})) {
		return xanT15OpMerge(rx, ri, rest, wenv)
	} else if alTruthy(member(op, []any{alSym("len"), alSym("map-len")})) {
		return xanT15OpLen(rx, ri, rest)
	} else if alTruthy(member(op, []any{alSym("map-keys"), alSym("map-vals")})) {
		return xanT15Bad(alCat("Unmodelled record operation: ", s, " of a record"))
	} else if (!(pairp(rest) && (!(xanT15LitKey(alHead(rest)) == nil)))) {
		return xanT15Bad(alCat("Unmodelled record operation: dynamic key in ", s))
	} else {
		k := xanT15LitKey(alHead(rest))
		f := xanT15FieldOf(ri, k)
		if ((f == nil) &&
			(!(alTruthy(alAt(ri, 1)))) &&
			(!(alTruthy(member(op, []any{alSym("put"), alSym("map-put")}))))) {
			return xanT15Bad(alCat("Unmodelled record operation: undeclared key ", k, " of an open record in ", s))
		} else if alTruthy(member(op, []any{alSym("get"), alSym("map-get")})) {
			return xanT15OpGet(rx, ri, f, k, alTail(rest))
		} else if alTruthy(member(op, []any{alSym("get-or"), alSym("map-get-or")})) {
			return xanT15OpGetOr(rx, ri, f, k, alTail(rest), wenv)
		} else if alTruthy(member(op, []any{alSym("has"), alSym("map-has")})) {
			return xanT15OpHas(rx, ri, f, alTail(rest))
		} else if alTruthy(member(op, []any{alSym("put"), alSym("map-put")})) {
			return xanT15OpPut(rx, ri, f, k, alTail(rest), wenv)
		} else {
			return xanT15OpDel(rx, ri, f, k, alTail(rest))
		}
	}
}

// The declared keys of a record, for the unknown-key diagnostic.
// local
func xanT15KeysText(fs any, acc string) string {
	if (fs == nil) {
		return acc
	} else {
		return xanT15KeysText(
			alTail(fs),
			func() any { if alEqual(acc, "") { return alAt(alHead(fs), 0) }; return alCat(acc, ", ", alAt(alHead(fs), 0)) }(),
		)
	}
}

// Unknown-key diagnostic of design 4.8.
// local
func xanT15NoKey(ri any, k string) any {
	return xanT15Bad(alCat("Type error: record has no key ", k, " (declared keys: ", xanT15KeysText(alAt(ri, 2), ""), ")"))
}

// Struct name of a canonicalized field type that is itself a record, else nil.
// local
func xanT15SnameOf(ty any) any {
	if (symbolp(ty) && (!(ty == nil)) && alTruthy(stringEqAt(alStr(ty), 0, xanT15RecPfx()))) {
		return alStr(ty)
	} else {
		return nil
	}
}

// Value accessor of a field.
// local
func xanT15Kacc(ri any, f any) any {
	return xanT15RecOp(alAt(ri, 0), xanT15Kfield(alAt(f, 3)))
}

// Presence accessor of an optional field.
// local
func xanT15Hacc(ri any, f any) any {
	return xanT15RecOp(alAt(ri, 0), xanT15Hfield(alAt(f, 3)))
}

// `(get r 'k)`: the field (nil when absent, which the struct holds for an absent optional key). A required nested
// record field stays a validated record.
// local
func xanT15OpGet(rx any, ri any, f any, k string, more any) any {
	if (!(more == nil)) {
		return xanT15Bad("Unmodelled record operation: get with extra arguments")
	} else if (f == nil) {
		return xanT15NoKey(ri, k)
	} else {
		return xanT15Ok(
			[]any{xanT15Kacc(ri, f), rx},
			func() any { if alTruthy(alAt(f, 1)) { return xanT15SnameOf(alAt(f, 2)) }; return nil }(),
		)
	}
}

// `(get-or r 'k d)`: every argument is evaluated once, left to right; presence decides the result.
// local
func xanT15OpGetOr(rx any, ri any, f any, k string, more any, wenv any) any {
	if (!(pairp(more) && (alTail(more) == nil))) {
		return xanT15Bad("Unmodelled record operation: get-or needs exactly one default")
	} else {
		dr := xanT15RwExpr(alHead(more), wenv, nil)
		if (alAt(dr, 0) == nil) {
			return dr
		} else if alTruthy(xanT15ReckP(alAt(dr, 2))) {
			return xanT15Bad("Unmodelled record operation: record value as a get-or default")
		} else if (f == nil) {
			return xanT15NoKey(ri, k)
		} else if alTruthy(alAt(f, 1)) {
			return xanT15Ok(
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__xan_r"), rx}, []any{alSym("__xan_d"), alAt(dr, 1)}},
					[]any{xanT15Kacc(ri, f), alSym("__xan_r")},
				},
				xanT15SnameOf(alAt(f, 2)),
			)
		} else if alTruthy(xanT15NonnilTyP(alAt(f, 2))) {
			return xanT15Ok(
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__xan_r"), rx}, []any{alSym("__xan_d"), alAt(dr, 1)}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("__xan_v"), []any{xanT15Kacc(ri, f), alSym("__xan_r")}}},
						[]any{alSym("if"), []any{alSym("null"), alSym("__xan_v")}, alSym("__xan_d"), alSym("__xan_v")},
					},
				},
				nil,
			)
		} else {
			return xanT15Ok(
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__xan_r"), rx}, []any{alSym("__xan_d"), alAt(dr, 1)}},
					[]any{
						alSym("if"),
						[]any{xanT15Hacc(ri, f), alSym("__xan_r")},
						[]any{xanT15Kacc(ri, f), alSym("__xan_r")},
						alSym("__xan_d"),
					},
				},
				nil,
			)
		}
	}
}

// Field types whose values are never nil (`false`, `'()` and nullable types all are, or may be, nil).
// local
func xanT15NonnilTyP(ty any) bool {
	return (symbolp(ty) &&
		(!(ty == nil)) &&
		(!(member(
			stringDowncase(alStr(ty)),
			[]any{
				"i64",
				"fixnum",
				"int",
				"integer",
				"num",
				"number",
				"f64",
				"str",
				"string",
				"sym",
				"symbol",
			},
		) == nil)))
}

// `(has r 'k)`: a required key is always present, an optional key reads its flag, an undeclared key of a closed
// record is never present.
// local
func xanT15OpHas(rx any, ri any, f any, more any) any {
	if (!(more == nil)) {
		return xanT15Bad("Unmodelled record operation: has with extra arguments")
	} else if (f == nil) {
		return xanT15Ok([]any{alSym("progn"), rx, nil}, nil)
	} else if alTruthy(alAt(f, 1)) {
		return xanT15Ok([]any{alSym("progn"), rx, true}, nil)
	} else {
		return xanT15Ok([]any{alSym("if"), []any{xanT15Hacc(ri, f), rx}, true, nil}, nil)
	}
}

// `(put r 'k v)`: a declared key only; the value meets the field type through the struct updater (whose kind
// check is the verifier's), and an optional key becomes present. Refinement facts of the field are not carried.
// local
func xanT15OpPut(rx any, ri any, f any, k string, more any, wenv any) any {
	if (!(pairp(more) && (alTail(more) == nil))) {
		return xanT15Bad("Unmodelled record operation: put needs exactly one value")
	} else if (f == nil) {
		if alTruthy(alAt(ri, 1)) {
			return xanT15NoKey(ri, k)
		} else {
			return xanT15Bad(alCat("Type error: record has no key ", k, " (an open record's row may hold it at another type)"))
		}
	} else {
		want := xanT15TyRec(alAt(f, 2), alAt(wenv, 1))
		vr := xanT15RwExpr(alHead(more), wenv, want)
		updK := xanT15RecOp(alAt(ri, 0), alCat("with-", xanT15Kfield(alAt(f, 3))))
		if (alAt(vr, 0) == nil) {
			return vr
		} else if (alTruthy(xanT15ReckP(alAt(vr, 2))) && (!(alEqual(alAt(vr, 2), want)))) {
			return xanT15Bad(alCat("Type error: record key ", k, " expects ", formatSexp(alAt(f, 2)), ", got a record"))
		} else if (stringp(want) && (!(alEqual(alAt(vr, 2), want)))) {
			return xanT15Bad(alCat("Unmodelled record operation: unvalidated value stored in record field ", k))
		} else if alTruthy(alAt(f, 1)) {
			return xanT15Ok([]any{updK, rx, alAt(vr, 1)}, alAt(ri, 0))
		} else {
			return xanT15Ok(
				[]any{
					xanT15RecOp(alAt(ri, 0), alCat("with-", xanT15Hfield(alAt(f, 3)))),
					[]any{updK, rx, xanT15OptVal(f, alAt(vr, 1))},
					true,
				},
				alAt(ri, 0),
			)
		}
	}
}

// A value stored under a present optional key meets the declared field type itself (the struct slot is widened
// to `(? T)` only so an absent key can hold nil), so `nil` is rejected for a non-nullable optional field.
// local
func xanT15OptVal(f any, v any) any {
	if alTruthy(alAt(f, 4)) {
		return v
	} else {
		return []any{alSym("let"), []any{[]any{[]any{alSym("__xan_ov"), alAt(f, 2)}, v}}, alSym("__xan_ov")}
	}
}

// `(del r 'k)`: deleting a required or undeclared key is rejected (design 4.4); an optional key becomes absent.
// local
func xanT15OpDel(rx any, ri any, f any, k string, more any) any {
	if (!(more == nil)) {
		return xanT15Bad("Unmodelled record operation: del with extra arguments")
	} else if (f == nil) {
		return xanT15Bad(alCat("Type error: record has no key ", k, " to delete"))
	} else if alTruthy(alAt(f, 1)) {
		return xanT15Bad(alCat("Type error: cannot delete required record key ", k))
	} else {
		return xanT15Ok(
			[]any{
				xanT15RecOp(alAt(ri, 0), alCat("with-", xanT15Hfield(alAt(f, 3)))),
				[]any{xanT15RecOp(alAt(ri, 0), alCat("with-", xanT15Kfield(alAt(f, 3)))), rx, nil},
				nil,
			},
			alAt(ri, 0),
		)
	}
}

// `(len r)` of a closed record: its required key count plus one per present optional key.
// local
func xanT15OpLen(rx any, ri any, rest any) any {
	if (!(rest == nil)) {
		return xanT15Bad("Unmodelled record operation: len with extra arguments")
	} else if (!(alTruthy(alAt(ri, 1)))) {
		return xanT15Bad("Unmodelled record operation: len of an open record")
	} else {
		return xanT15Ok(
			[]any{
				alSym("let"),
				[]any{[]any{alSym("__xan_r"), rx}},
				xanT15LenSum(alAt(ri, 2), ri, xanT15CountReq(alAt(ri, 2), 0)),
			},
			nil,
		)
	}
}

// Number of required fields.
// local
func xanT15CountReq(fs any, n int64) int64 {
	if (fs == nil) {
		return n
	} else if alTruthy(alAt(alHead(fs), 1)) {
		return xanT15CountReq(alTail(fs), alWrap((n + 1)))
	} else {
		return xanT15CountReq(alTail(fs), n)
	}
}

// Sum term adding one per present optional field to the required count.
// local
func xanT15LenSum(fs any, ri any, acc any) any {
	if (fs == nil) {
		return acc
	} else if alTruthy(alAt(alHead(fs), 1)) {
		return xanT15LenSum(alTail(fs), ri, acc)
	} else {
		return xanT15LenSum(
			alTail(fs),
			ri,
			[]any{
				alSym("+"),
				acc,
				[]any{alSym("if"), []any{xanT15Hacc(ri, alHead(fs)), alSym("__xan_r")}, 1, 0},
			},
		)
	}
}

// `(map-merge r1 r2)` of two closed records: per key, a right required field wins, a right optional field falls
// back to the left one (both must have one type), and the result shape must be a declared record shape.
// local
func xanT15OpMerge(rx any, ri any, rest any, wenv any) any {
	if (!(pairp(rest) && (alTail(rest) == nil))) {
		return xanT15Bad("Unmodelled record operation: map-merge needs two records")
	} else {
		r2 := xanT15RwExpr(alHead(rest), wenv, nil)
		if (alAt(r2, 0) == nil) {
			return r2
		} else if (!(stringp(alAt(r2, 2)))) {
			return xanT15Bad("Unmodelled record operation: map-merge of a record and an unvalidated map")
		} else {
			rj := alGet(alAt(alAt(wenv, 1), 1), alAt(r2, 2))
			if (!(alTruthy(alAt(ri, 1)) && alTruthy(alAt(rj, 1)))) {
				return xanT15Bad("Unmodelled record operation: map-merge of an open record")
			} else {
				return xanT15MergeBuild(rx, alAt(r2, 1), ri, rj, alAt(wenv, 1))
			}
		}
	}
}

// Compute the merged shape, look it up among the declared shapes and emit its construction.
// local
func xanT15MergeBuild(ra any, rb any, ri any, rj any, rc any) any {
	mf := xanT15MergeFields(alAt(ri, 2), alAt(rj, 2), nil)
	if stringp(mf) {
		return xanT15Bad(mf)
	} else {
		fs := xanT15Renumber(xanT15SortFields(mf, nil), 0, nil)
		txt := xanT15CanonText(true, fs)
		if (!(alHas(alAt(rc, 2), txt))) {
			return xanT15Bad(alCat("Unmodelled record operation: map-merge result shape ", txt, " is not a declared record type"))
		} else {
			nm := alGet(alAt(rc, 2), txt)
			return xanT15Ok(
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__xan_a"), ra}, []any{alSym("__xan_b"), rb}},
					alCons(alSym(alCat("make-", stringDowncase(nm))), xanT15MergeArgs(fs, ri, rj, nil)),
				},
				nm,
			)
		}
	}
}

// Merged field records `#(key req type idx nullable preds)` (indices assigned later), or an error string.
// local
func xanT15MergeFields(fa any, fb any, acc any) any {
	if (fa == nil) {
		return xanAppendFast(reverse(acc), xanT15OnlyFields(fb, nil))
	} else {
		f := alHead(fa)
		g := xanT15FieldOfLoop(fb, alAt(f, 0))
		if (g == nil) {
			return xanT15MergeFields(alTail(fa), fb, alCons(f, acc))
		} else if alTruthy(alAt(g, 1)) {
			return xanT15MergeFields(alTail(fa), xanT15DropKey(fb, alAt(f, 0)), alCons(g, acc))
		} else if (!(alEqual(alAt(f, 2), alAt(g, 2)) && alEqual(alAt(f, 5), alAt(g, 5)))) {
			return alCat("Unmodelled record operation: map-merge joins key ", alAt(f, 0), " at two types")
		} else {
			return xanT15MergeFields(
				alTail(fa),
				xanT15DropKey(fb, alAt(f, 0)),
				alCons([]any{alAt(f, 0), alAt(f, 1), alAt(f, 2), 0, alAt(f, 4), alAt(f, 5)}, acc),
			)
		}
	}
}

// Copy of a field list.
// local
func xanT15OnlyFields(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return xanT15OnlyFields(alTail(fs), alCons(alHead(fs), acc))
	}
}

// A field list without one key.
// local
func xanT15DropKey(fs any, k string) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alAt(alHead(fs), 0), k) {
		return alTail(fs)
	} else {
		return alCons(alHead(fs), xanT15DropKey(alTail(fs), k))
	}
}

// Reassign field indices in key order.
// local
func xanT15Renumber(fs any, i int64, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		return xanT15Renumber(
			alTail(fs),
			alWrap((i + 1)),
			alCons([]any{alAt(f, 0), alAt(f, 1), alAt(f, 2), i, alAt(f, 4), alAt(f, 5)}, acc),
		)
	}
}

// Constructor arguments of a merge, in the merged struct's field order.
// local
func xanT15MergeArgs(fs any, ri any, rj any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		k := alAt(alHead(fs), 0)
		fa := xanT15FieldOf(ri, k)
		fb := xanT15FieldOf(rj, k)
		va := func() any { if (fa == nil) { return nil }; return []any{xanT15Kacc(ri, fa), alSym("__xan_a")} }()
		vb := func() any { if (fb == nil) { return nil }; return []any{xanT15Kacc(rj, fb), alSym("__xan_b")} }()
		ha := func() any { if ((fa == nil) || alTruthy(alAt(fa, 1))) { return (!(fa == nil)) }; return []any{xanT15Hacc(ri, fa), alSym("__xan_a")} }()
		hb := func() any { if ((fb == nil) || alTruthy(alAt(fb, 1))) { return (!(fb == nil)) }; return []any{xanT15Hacc(rj, fb), alSym("__xan_b")} }()
		v := func() any {
			if (fb == nil) {
				return va
			} else if (fa == nil) {
				return vb
			} else if alTruthy(alAt(fb, 1)) {
				return vb
			} else {
				return []any{alSym("if"), hb, vb, va}
			}
		}()
		h := func() any {
			if (fb == nil) {
				return ha
			} else if (fa == nil) {
				return hb
			} else if alTruthy(alAt(fb, 1)) {
				return true
			} else {
				return []any{alSym("if"), []any{alSym("or"), hb, ha}, true, nil}
			}
		}()
		return xanT15MergeArgs(
			alTail(fs),
			ri,
			rj,
			func() any { if alTruthy(alAt(alHead(fs), 1)) { return alCons(v, acc) }; return alCons(h, alCons(v, acc)) }(),
		)
	}
}

// Contract clauses binding a refined record field at a boundary (design 4.7): for each refined field of `subj`'s
// record, its predicates over the field read, guarded by the presence flag for an optional key.
// local
func xanT15RefClauses(head any, ri any, subj any, acc any) any {
	return xanT18RecRefClauses(head, ri, subj, acc)
}

// `requires` clauses for every record parameter with refined fields.
// local
func xanT15ParamRefReqs(ps any, rc any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else if (pairp(alHead(ps)) &&
		symbolp(alHead(alHead(ps))) &&
		pairp(alTail(alHead(ps))) &&
		stringp(xanT15TyRec(alHead(alTail(alHead(ps))), rc))) {
		return xanT15ParamRefReqs(
			alTail(ps),
			rc,
			xanT15RefClauses(
				alSym("requires"),
				alGet(alAt(rc, 1), xanT15TyRec(alHead(alTail(alHead(ps))), rc)),
				alHead(alHead(ps)),
				acc,
			),
		)
	} else {
		return xanT15ParamRefReqs(alTail(ps), rc, acc)
	}
}

// Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix.
// local
func xanT15SplitTail(tail any) any {
	hasRet := alAnd(
		pairp(tail),
		func() any {
			return alAnd(xanArrowSymP(alHead(tail)), func() any { return pairp(alTail(tail)) })
		},
	)
	r1 := func() any { if alTruthy(hasRet) { return alTail(alTail(tail)) }; return tail }()
	hasCap := alAnd(
		pairp(r1),
		func() any {
			return alAnd(xanCapFormP(alHead(r1)), func() any { return pairp(alTail(r1)) })
		},
	)
	return alCons(xanAppendFast(
		func() any { if alTruthy(hasRet) { return []any{alHead(tail), alHead(alTail(tail))} }; return nil }(),
		func() any { if alTruthy(hasCap) { return []any{alHead(r1)} }; return nil }(),
	), func() any { if alTruthy(hasCap) { return alTail(r1) }; return r1 }())
}

// True for a contract clause head.
// local
func xanT15ContractP(x any) bool {
	return (pairp(x) &&
		(!(member(alHead(x), []any{alSym("requires"), alSym("ensures"), alSym("decreases")}) == nil)))
}

// Rewrite leading contract clauses (with `result` bound to the return's record kind in `ensures`).
// local
func xanT15RwContracts(xs any, wenv any, rk any, acc any) any {
	if (!(pairp(xs) && alTruthy(xanT15ContractP(alHead(xs))) && pairp(alTail(xs)))) {
		return []any{true, reverse(acc), xs}
	} else {
		cl := alHead(xs)
		env2 := func() any {
			if alEq(alHead(cl), alSym("ensures")) {
				return xanT15Wenv(
					alPut(alAt(wenv, 0), alSym("result"), func() any { if stringp(rk) { return rk }; return alSym("none") }()),
					alAt(wenv, 1),
					alAt(wenv, 2),
				)
			} else {
				return wenv
			}
		}()
		r := xanT15RwArgs(alTail(cl), env2, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else if alTruthy(xanT15AnyRecK(alAt(r, 2))) {
			return xanT15Bad("Unmodelled record operation: record value as a contract")
		} else {
			return xanT15RwContracts(alTail(xs), wenv, rk, alCons(alCons(alHead(cl), alAt(r, 1)), acc))
		}
	}
}

// Rewrite one def: bind its parameters, rewrite contracts and body, add the refinement contracts of record
// parameters and of a record return, and keep every record value inside record-typed positions.
func xanT15RecDef(f any, rc any, sigs any) any {
	if (!(alTruthy(xanProperListP(f)) &&
		(xanProperListLen(f) >= 4) &&
		alTruthy(xanProperListP(nth(2, f))))) {
		return xanT15Ok(f, nil)
	} else {
		ps := nth(2, f)
		sp := xanT15SplitTail(alTail(alTail(alTail(f))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xanArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
		rk := xanT15TyRec(rt, rc)
		wenv := xanT15Wenv(xanT15BindParams(ps, rc, map[any]any{}), rc, sigs)
		cr := xanT15RwContracts(alTail(sp), wenv, rk, nil)
		if (alAt(cr, 0) == nil) {
			return cr
		} else {
			br := xanT15RwTails(alAt(cr, 2), wenv, rk, nil, nil, nil)
			if (alAt(br, 0) == nil) {
				return br
			} else if (alTruthy(xanT15ReckP(alAt(br, 2))) && (!(alEqual(alAt(br, 2), rk)))) {
				return xanT15Bad(alCat("Unmodelled record operation: record value returned by ", formatSexp(alHead(alTail(f)))))
			} else if (stringp(rk) && alEq(alAt(br, 2), alSym("clo"))) {
				return xanT15Bad(alCat("Unmodelled record operation: record obtained from a closure result returned by ", formatSexp(alHead(alTail(f)))))
			} else {
				extra := xanT15ParamRefReqs(
					ps,
					rc,
					func() any { if stringp(rk) { return xanT15RefClauses(alSym("ensures"), alGet(alAt(rc, 1), rk), alSym("result"), nil) }; return nil }(),
				)
				return xanT15Ok(
					xanAppendFast(
						[]any{alHead(f), alHead(alTail(f)), ps},
						xanAppendFast(
							alHead(sp),
							xanAppendFast(reverse(extra), xanAppendFast(alAt(cr, 1), alAt(br, 1))),
						),
					),
					nil,
				)
			}
		}
	}
}

// Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil.
// local
func xanT15ParamTy(p any) any {
	if (pairp(p) && pairp(alTail(p))) {
		return alHead(alTail(p))
	} else {
		return nil
	}
}

// Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures).
// local
func xanT15ParamTys(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else if alTruthy(xanT15Is(alHead(ps), "&rest")) {
		return reverse(alCons(alSym("&rest"), acc))
	} else {
		return xanT15ParamTys(alTail(ps), alCons(xanT15ParamTy(alHead(ps)), acc))
	}
}

// Signatures of a struct declaration's constructor, accessors and functional updaters.
// local
func xanT15StructSigs(nm any, fields any, sigs any) any {
	ns := stringDowncase(alStr(nm))
	ftys := xanT15FieldTys(fields, nil)
	return xanT15StructAccSigs(ns, nm, fields, alPut(sigs, alCat("make-", ns), []any{ftys, nm}))
}

// Field types of struct field specs.
// local
func xanT15FieldTys(fs any, acc any) any {
	if (!pairp(fs)) {
		return reverse(acc)
	} else if (pairp(alHead(fs)) && pairp(alTail(alHead(fs)))) {
		return xanT15FieldTys(alTail(fs), alCons(alHead(alTail(alHead(fs))), acc))
	} else {
		return xanT15FieldTys(alTail(fs), alCons(nil, acc))
	}
}

// Accessor and updater signatures of each struct field.
// local
func xanT15StructAccSigs(ns string, nm any, fields any, sigs any) any {
	if (!pairp(fields)) {
		return sigs
	} else if (pairp(alHead(fields)) && symbolp(alHead(alHead(fields))) && pairp(alTail(alHead(fields)))) {
		fnm := stringDowncase(alStr(alHead(alHead(fields))))
		fty := alHead(alTail(alHead(fields)))
		return xanT15StructAccSigs(
			ns,
			nm,
			alTail(fields),
			alPut(alPut(sigs, alCat(ns, "-", fnm), []any{[]any{nm}, fty}), alCat(ns, "-with-", fnm), []any{[]any{nm, fty}, nm}),
		)
	} else {
		return xanT15StructAccSigs(ns, nm, alTail(fields), sigs)
	}
}

// Signatures of every top-level def and struct (records already rewritten to their structs).
// local
func xanT15CollectSigs(forms any, sigs any) any {
	if (forms == nil) {
		return sigs
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alTruthy(xanDefHeadP(alHead(f))) &&
			(xanProperListLen(f) >= 4) &&
			alTruthy(xanProperListP(nth(2, f)))) {
			hdr := alHead(alTail(f))
			nm := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
			sp := xanT15SplitTail(alTail(alTail(alTail(f))))
			rt := func() any { if (pairp(alHead(sp)) && alTruthy(xanArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
			return xanT15CollectSigs(
				alTail(forms),
				func() any { if symbolp(nm) { return alPut(sigs, stringDowncase(alStr(nm)), []any{xanT15ParamTys(nth(2, f), nil), rt}) }; return sigs }(),
			)
		} else if (pairp(f) &&
			alTruthy(member(alHead(f), []any{alSym("struct"), alSym("defstruct")})) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			return xanT15CollectSigs(alTail(forms), xanT15StructSigs(alHead(alTail(f)), alTail(alTail(f)), sigs))
		} else {
			return xanT15CollectSigs(alTail(forms), sigs)
		}
	}
}

// Rewrite the defs of a member list (impl bodies, trait default methods), leaving other entries alone.
// local
func xanT15RecMembers(ms any, rc any, sigs any, acc any) any {
	if (!pairp(ms)) {
		return []any{true, reverse(acc), nil}
	} else {
		m := alHead(ms)
		if (pairp(m) && alTruthy(xanDefHeadP(alHead(m)))) {
			r := xanT15RecDef(m, rc, sigs)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15RecMembers(alTail(ms), rc, sigs, alCons(alAt(r, 1), acc))
			}
		} else {
			return xanT15RecMembers(alTail(ms), rc, sigs, alCons(m, acc))
		}
	}
}

// Rewrite every def of a program, impl members and trait default methods included.
// local
func xanT15RecForms(forms any, rc any, sigs any, acc any) any {
	if (forms == nil) {
		return []any{true, reverse(acc), nil}
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xanDefHeadP(alHead(f)))) {
			r := xanT15RecDef(f, rc, sigs)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15RecForms(alTail(forms), rc, sigs, alCons(alAt(r, 1), acc))
			}
		} else if (pairp(f) &&
			alTruthy(member(alHead(f), []any{alSym("impl"), alSym("trait")})) &&
			pairp(alTail(f))) {
			skip := func() any {
				if (alEq(alHead(f), alSym("impl")) &&
					pairp(alTail(alTail(f))) &&
					pairp(nth(2, f)) &&
					(!(alTruthy(xanDefHeadP(alHead(nth(2, f)))))) &&
					(!(alTruthy(xanT15KwP(alHead(nth(2, f))))))) {
					return 3
				} else {
					return 2
				}
			}()
			r := xanT15RecMembers(xanT15Dropn(f, skip), rc, sigs, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15RecForms(
					alTail(forms),
					rc,
					sigs,
					alCons(xanAppendFast(xanT15Taken(f, skip), alAt(r, 1)), acc),
				)
			}
		} else {
			return xanT15RecForms(alTail(forms), rc, sigs, alCons(f, acc))
		}
	}
}

// First `n` elements of a list.
func xanT15Taken(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return nil
	} else {
		return alCons(alHead(xs), xanT15Taken(alTail(xs), alWrap((n - 1))))
	}
}

// The list after its first `n` elements.
func xanT15Dropn(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return xs
	} else {
		return xanT15Dropn(alTail(xs), alWrap((n - 1)))
	}
}

// A struct field whose record carries refinement predicates is beyond the direct-field boundary (design 4.7).
// local
func xanT15StructRefRec(forms any, rc any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alTruthy(member(alHead(alHead(forms)), []any{alSym("struct"), alSym("defstruct"), alSym("data")}))) {
		bad := xanT15RefRecIn(alTail(alTail(alHead(forms))), rc)
		if (bad == nil) {
			return xanT15StructRefRec(alTail(forms), rc)
		} else {
			return bad
		}
	} else {
		return xanT15StructRefRec(alTail(forms), rc)
	}
}

// First record struct name with refined fields mentioned in a declaration body.
// local
func xanT15RefRecIn(stk any, rc any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		return xanT15RefRecIn(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), rc)
	} else if (stringp(xanT15TyRec(alHead(stk), rc)) &&
		alTruthy(xanT15HasPreds(alAt(alGet(alAt(rc, 1), xanT15TyRec(alHead(stk), rc)), 2)))) {
		return alStr(alHead(stk))
	} else {
		return xanT15RefRecIn(alTail(stk), rc)
	}
}

// True when a field list carries any refinement predicate.
// local
func xanT15HasPreds(fs any) bool {
	if (fs == nil) {
		return nil
	} else if (!(alAt(alHead(fs), 5) == nil)) {
		return true
	} else {
		return xanT15HasPreds(alTail(fs))
	}
}

// True when a program mentions a record type at all (a record form or a record alias), so other programs take the
// untouched fast path.
// local
func xanT15RecordsPresentP(forms any) bool {
	return xanT15FindRecForm(xanT15StripQuotes(forms))
}

// A program with quoted data removed (quoted lists are values, never types).
// local
func xanT15StripQuotes(e any) any {
	if (!pairp(e)) {
		return e
	} else if alEq(alHead(e), alSym("quote")) {
		return nil
	} else {
		return alCons(xanT15StripQuotes(alHead(e)), xanT15StripQuotes(alTail(e)))
	}
}

// True when the program defines a function named `record`, whose calls a type rewrite could not tell apart.
// local
func xanT15DefinesRecordP(forms any) bool {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alTruthy(xanDefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		alTruthy(xanT15Is(
			func() any { if pairp(alHead(alTail(alHead(forms)))) { return alHead(alHead(alTail(alHead(forms)))) }; return alHead(alTail(alHead(forms))) }(),
			"record",
		))) {
		return true
	} else {
		return xanT15DefinesRecordP(alTail(forms))
	}
}

// Wave-T15 record pass: canonicalize every record type into a synthesized struct, rewrite record operations onto
// it with the presence and refinement facts of design 4.7, and fail closed outside the modelled subset.
func xanT15Records(forms any) any {
	if (!alTruthy(xanT15RecordsPresentP(forms))) {
		return alCons(true, forms)
	} else if (!(xanT15FindSym([]any{forms}, "__xan_") == nil)) {
		return alCons(nil, alCat("Reserved verifier name is not allowed in source: ", alStr(xanT15FindSym([]any{forms}, "__xan_"))))
	} else if alTruthy(xanT15DefinesRecordP(forms)) {
		return alCons(nil, "Unmodelled record operation: a function named record shadows the record type head")
	} else if (!(xanT15GenericRecAlias(forms) == nil)) {
		return alCons(nil, alCat("Unmodelled record operation: generic record alias ", alStr(xanT15GenericRecAlias(forms))))
	} else {
		aliases := xanT15CollectAliases(forms, map[any]any{})
		ra := xanT15RegAliases(
			mapKeys(aliases),
			xanT15Rctx(map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, aliases, nil),
		)
		if (alAt(ra, 0) == nil) {
			return alCons(nil, alAt(ra, 1))
		} else {
			tr := xanT15RwTypes(forms, alAt(ra, 2))
			if (alAt(tr, 0) == nil) {
				return alCons(nil, alAt(tr, 1))
			} else {
				rc := alAt(tr, 2)
				bad := xanT15StructRefRec(alAt(tr, 1), rc)
				if (!(bad == nil)) {
					return alCons(nil, alCat("Unmodelled record operation: refined record fields inside struct field type ", bad))
				} else {
					wr := xanT15RecForms(alAt(tr, 1), rc, xanT15CollectSigs(alAt(tr, 1), map[any]any{}), nil)
					if (alAt(wr, 0) == nil) {
						return alCons(nil, alAt(wr, 1))
					} else {
						return alCons(true, xanAppendFast(xanT15StructDecls(rc), alAt(wr, 1)))
					}
				}
			}
		}
	}
}

// First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names).
// local
func xanT15SpaceIn(stk any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		return xanT15SpaceIn(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else if alTruthy(xanT15SpaceSymP(alHead(stk))) {
		return alHead(stk)
	} else {
		return xanT15SpaceIn(alTail(stk))
	}
}

// Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
// associated type names included.
// local
func xanT15SpaceDecls(forms any) any {
	if (forms == nil) {
		return nil
	} else if (!(pairp(alHead(forms)) && pairp(alTail(alHead(forms))))) {
		return xanT15SpaceDecls(alTail(forms))
	} else {
		f := alHead(forms)
		hit := func() any {
			if alTruthy(member(
				alHead(f),
				[]any{alSym("struct"), alSym("defstruct"), alSym("data"), alSym("type"), alSym("newtype")},
			)) {
				return xanT15SpaceIn([]any{alHead(alTail(f))})
			} else if alEq(alHead(f), alSym("trait")) {
				return xanT15SpaceIn([]any{alHead(alTail(f)), xanT15AssocNames(alTail(alTail(f)))})
			} else if alEq(alHead(f), alSym("impl")) {
				return xanT15SpaceIn(
					[]any{
						alHead(alTail(f)),
						func() any { if pairp(alTail(alTail(f))) { return nth(2, f) }; return nil }(),
					},
				)
			} else if alTruthy(xanDefHeadP(alHead(f))) {
				if pairp(alHead(alTail(f))) {
					return xanT15SpaceIn([]any{alTail(alHead(alTail(f)))})
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if (hit == nil) {
			return xanT15SpaceDecls(alTail(forms))
		} else {
			return hit
		}
	}
}

// Associated type names declared in a trait body.
// local
func xanT15AssocNames(ms any) any {
	if (!pairp(ms)) {
		return nil
	} else if (pairp(alHead(ms)) &&
		alTruthy(xanT15Is(alHead(alHead(ms)), ":type")) &&
		pairp(alTail(alHead(ms)))) {
		return alCons(alHead(alTail(alHead(ms))), xanT15AssocNames(alTail(ms)))
	} else {
		return xanT15AssocNames(alTail(ms))
	}
}

// Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
// for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
func xanT15RecImplErr(forms any) any {
	if (!pairp(forms)) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("impl")) &&
		pairp(alTail(alHead(forms)))) {
		f := alHead(forms)
		hdr := func() any { if alTruthy(xanT15PimplP(f)) { return nth(2, f) }; return alHead(alTail(f)) }()
		if (pairp(hdr) && alTruthy(xanT15RecTargetP(alTail(hdr)))) {
			return "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
		} else {
			return xanT15RecImplErr(alTail(forms))
		}
	} else {
		return xanT15RecImplErr(alTail(forms))
	}
}

// True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form.
// local
func xanT15RecTargetP(ts any) bool {
	if (!pairp(ts)) {
		return nil
	} else if alTruthy(xanT15RecFormP(alHead(ts))) {
		return true
	} else {
		return xanT15RecTargetP(alTail(ts))
	}
}

// Wave-T15 desugar run before the Wave-T9C one: reserved-name checks, then traits (so record arguments reach plain
// monomorphic defs), then records.
func xanT15Desugar(forms any) any {
	sp := xanT15SpaceDecls(forms)
	rs := xanT15FindSym([]any{forms}, "__xt15_")
	if (!(sp == nil)) {
		return xanT15SpaceErr(sp)
	} else if (!(rs == nil)) {
		return alCons(nil, alCat("Trait error: symbol ", alStr(rs), " uses the reserved __xt15_ namespace"))
	} else if (!(xanT15RecImplErr(forms) == nil)) {
		return alCons(nil, xanT15RecImplErr(forms))
	} else {
		return xanLetOk(tf(xanT15Traits(forms))(), xanT15Records(tf))
	}
}

// Canonical key of a type expression (the reader already case-folds symbols).
// local
func xanT15Tkey(ty any) string {
	return formatSexp(ty)
}

// Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
// `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
// `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
// to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
// `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
// local
func xanT15Gt(traits any, mmap any, insts any, pimpls any, gens any, legacy any, assocs any, sigs any) any {
	return []any{traits, mmap, insts, pimpls, gens, legacy, assocs, sigs}
}

// Header type parameters of a trait form, or nil.
// local
func xanT15TraitTps(f any) any {
	if (pairp(alTail(f)) && pairp(alHead(alTail(f))) && alTruthy(xanProperListP(alHead(alTail(f))))) {
		return alTail(alHead(alTail(f)))
	} else {
		return nil
	}
}

// True when a trait body declares an associated type.
// local
func xanT15HasAssocP(ms any) bool {
	if (!pairp(ms)) {
		return nil
	} else if (pairp(alHead(ms)) && alTruthy(xanT15Is(alHead(alHead(ms)), ":type"))) {
		return true
	} else {
		return xanT15HasAssocP(alTail(ms))
	}
}

// A Wave-T15 trait: two or more parameters, or associated types.
func xanT15TraitP(f any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("trait")) &&
		alTruthy(xanProperListP(f)) &&
		((xanProperListLen(xanT15TraitTps(f)) >= 2) || alTruthy(xanT15HasAssocP(alTail(alTail(f))))))
}

// A generic header with a `:where` tail.
// local
func xanT15WhereHdrP(hdr any) bool {
	return (pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(!(member(alSym(":where"), alTail(hdr)) == nil)))
}

// Program-level presence test for the trait pass.
// local
func xanT15TraitsPresentP(forms any) bool {
	if (forms == nil) {
		return nil
	} else if alTruthy(xanT15TraitP(alHead(forms))) {
		return true
	} else if (pairp(alHead(forms)) &&
		alTruthy(xanDefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		alTruthy(xanT15WhereHdrP(alHead(alTail(alHead(forms)))))) {
		return true
	} else {
		return xanT15TraitsPresentP(alTail(forms))
	}
}

// Shared parameterized-impl rule (design 2.2).
func xanT15PimplP(f any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("impl")) &&
		alTruthy(xanProperListP(f)) &&
		(xanProperListLen(f) >= 3) &&
		alTruthy(func() any {
			y := nth(2, f)
			return alAnd(
				pairp(y),
				func() any {
					return alAnd(
						xanProperListP(y),
						func() any {
							return (symbolp(alHead(y)) &&
								(!(alHead(y) == nil)) &&
								(!alTruthy(xanDefHeadP(alHead(y)))) &&
								(!alTruthy(xanT15KwP(alHead(y)))))
						},
					)
				},
			)
		}()))
}

// Validate a distinct, non-keyword, non-space type-variable list.
// local
func xanT15ChkTvars(xs any, seen map[string]bool, what string) any {
	if (xs == nil) {
		return alCons(true, nil)
	} else if (!(symbolp(alHead(xs)) && (!(alHead(xs) == nil)))) {
		return alCons(nil, alCat("Type error: malformed type parameter in ", what))
	} else if alTruthy(xanT15SpaceSymP(alHead(xs))) {
		return xanT15SpaceErr(alHead(xs))
	} else if alTruthy(xanT15KwP(alHead(xs))) {
		return alCons(nil, alCat("Type error: keyword ", alStr(alHead(xs)), " is not a type parameter"))
	} else if alHas(seen, alStr(alHead(xs))) {
		return alCons(nil, alCat("Trait error: ", what, " declares type parameter ", alStr(alHead(xs)), " twice"))
	} else {
		return xanT15ChkTvars(alTail(xs), alPut(seen, alStr(alHead(xs)), true), what)
	}
}

// True when a symbol occurs in a type outside every projection argument.
// local
func xanT15MentionsP(ty any, v string, assocs any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alEqual(alStr(ty), v)
	} else if (!pairp(ty)) {
		return nil
	} else if (symbolp(alHead(ty)) && alHas(assocs, alStr(alHead(ty)))) {
		return nil
	} else {
		return xanT15MentionsListP(alTail(ty), v, assocs)
	}
}

// xan-t15-mentions-p over a list of types.
// local
func xanT15MentionsListP(xs any, v string, assocs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xanT15MentionsP(alHead(xs), v, assocs)) {
		return true
	} else {
		return xanT15MentionsListP(alTail(xs), v, assocs)
	}
}

// Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
// `#(name params ret tail default)`.
// local
func xanT15ParseMethod(m any) any {
	isDef := xanDefHeadP(alHead(m))
	nm := func() any { if alTruthy(isDef) { return alHead(alTail(m)) }; return alHead(m) }()
	ps := func() any { if alTruthy(isDef) { return nth(2, m) }; return alHead(alTail(m)) }()
	rest := func() any { if alTruthy(isDef) { return alTail(alTail(alTail(m))) }; return alTail(alTail(m)) }()
	rt := func() any { if (pairp(rest) && alTruthy(xanArrowSymP(alHead(rest))) && pairp(alTail(rest))) { return alHead(alTail(rest)) }; return nil }()
	return []any{
		stringDowncase(alStr(nm)),
		ps,
		rt,
		rest,
		func() any { if alTruthy(isDef) { return m }; return nil }(),
	}
}

// Collect one Wave-T15 trait: parameters, associated types, methods (each mentioning every parameter) and
// supertrait index maps.
// local
func xanT15AddTrait(f any, gt any) any {
	nm := stringDowncase(alStr(alHead(alHead(alTail(f)))))
	tps := xanT15TraitTps(f)
	return xanLetOk(
		(_n(func() any { if alTruthy(xanT15SpaceSymP(alHead(alHead(alTail(f))))) { return xanT15SpaceErr(alHead(alHead(alTail(f)))) }; return alCons(true, nil) }()))(
			_p(xanT15ChkTvars(tps, map[any]any{}, alCat("trait ", nm))),
			body(xanT15TraitBody(alTail(alTail(f)), map[any]any{}, nil, nil, nil)),
		),
		func() any {
			assocs := alAt(body, 0)
			methods := alAt(body, 1)
			supers := alAt(body, 2)
			return xanLetOk(
				(_m(xanT15ChkMethods(methods, tps, assocs, nm)))(
					_s(xanT15ChkSupers(supers, tps, nm)),
					_c(
						func() any {
							mc := xanT15NameClash(xanT15Mnames(methods, nil), alAt(gt, 1))
							ac := xanT15NameClash(mapKeys(assocs), alAt(gt, 6))
							if (!(mc == nil)) {
								return alCons(nil, alCat("Trait error: method ", mc, " is declared by traits ", alGet(alAt(gt, 1), mc), " and ", nm))
							} else if (!(ac == nil)) {
								return alCons(nil, alCat("Trait error: associated type ", ac, " is declared by traits ", alGet(alAt(gt, 6), ac), " and ", nm))
							} else if alHas(alAt(gt, 0), nm) {
								return alCons(nil, alCat("Trait error: duplicate trait ", nm))
							} else {
								return alCons(true, nil)
							}
						}(),
					),
				),
				alCons(true, xanT15Gt(
					alPut(alAt(gt, 0), nm, []any{nm, xanT15Strs(tps), assocs, methods, supers}),
					xanT15RegMethods(methods, nm, alAt(gt, 1)),
					alAt(gt, 2),
					alAt(gt, 3),
					alAt(gt, 4),
					alAt(gt, 5),
					xanT15RegAssocs(mapKeys(assocs), nm, alAt(gt, 6)),
					alAt(gt, 7),
				)),
			)
		}(),
	)
}

// Names of a symbol list as strings.
// local
func xanT15Strs(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alStr(alHead(xs)), xanT15Strs(alTail(xs)))
	}
}

// Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds).
// local
func xanT15TraitBody(ms any, assocs any, methods any, supers any, err any) any {
	if (!pairp(ms)) {
		return alCons(true, []any{assocs, reverse(methods), supers})
	} else if alTruthy(xanT15Is(alHead(ms), ":super")) {
		if (!pairp(alTail(ms))) {
			return alCons(nil, "Trait error: :super needs a supertrait")
		} else {
			return xanT15TraitBody(alTail(alTail(ms)), assocs, methods, xanT15SuperList(alHead(alTail(ms))), err)
		}
	} else if (pairp(alHead(ms)) && alTruthy(xanT15Is(alHead(alHead(ms)), ":type"))) {
		d := alHead(ms)
		if (!(pairp(alTail(d)) && symbolp(alHead(alTail(d))) && (!(alHead(alTail(d)) == nil)))) {
			return alCons(nil, "Trait error: malformed associated type")
		} else if alTruthy(xanT15SpaceSymP(alHead(alTail(d)))) {
			return xanT15SpaceErr(alHead(alTail(d)))
		} else if alHas(assocs, alStr(alHead(alTail(d)))) {
			return alCons(nil, alCat("Trait error: associated type ", alStr(alHead(alTail(d))), " declared twice"))
		} else {
			return xanT15TraitBody(
				alTail(ms),
				alPut(assocs, alStr(alHead(alTail(d))), xanT15Strs(alTail(alTail(d)))),
				methods,
				supers,
				err,
			)
		}
	} else if (pairp(alHead(ms)) && symbolp(alHead(alHead(ms))) && alTruthy(xanProperListP(alHead(ms)))) {
		return xanT15TraitBody(alTail(ms), assocs, alCons(xanT15ParseMethod(alHead(ms)), methods), supers, err)
	} else {
		return alCons(nil, "Trait error: malformed trait entry")
	}
}

// Normalize a `:super` spec to a list of `(Super tp ...)` forms.
// local
func xanT15SuperList(sv any) any {
	if (pairp(sv) && pairp(alHead(sv))) {
		return sv
	} else if pairp(sv) {
		return []any{sv}
	} else {
		return []any{[]any{sv}}
	}
}

// Every method mentions every trait parameter outside projections and carries a non-reserved name.
// local
func xanT15ChkMethods(ms any, tps any, assocs any, tn string) any {
	if (ms == nil) {
		return alCons(true, nil)
	} else if alTruthy(xanT9cReservedNameP(alSym(alAt(alHead(ms), 0)))) {
		return alCons(nil, alCat("Trait error: method name ", alAt(alHead(ms), 0), " is reserved"))
	} else {
		miss := xanT15FirstUnmentioned(tps, alHead(ms), assocs)
		if (miss == nil) {
			return xanT15ChkMethods(alTail(ms), tps, assocs, tn)
		} else {
			return alCons(nil, alCat("Trait error: method ", alAt(alHead(ms), 0), " of trait ", tn, " does not mention type parameter ", miss))
		}
	}
}

// First trait parameter a method's signature never mentions.
// local
func xanT15FirstUnmentioned(tps any, m any, assocs any) any {
	if (tps == nil) {
		return nil
	} else if (alTruthy(xanT15MentionsListP(xanT15ParamTys(alAt(m, 1), nil), alStr(alHead(tps)), assocs)) ||
		alTruthy(xanT15MentionsP(alAt(m, 2), alStr(alHead(tps)), assocs))) {
		return xanT15FirstUnmentioned(alTail(tps), m, assocs)
	} else {
		return alStr(alHead(tps))
	}
}

// Every supertrait argument is one of the declaring trait's parameters.
// local
func xanT15ChkSupers(ss any, tps any, tn string) any {
	if (ss == nil) {
		return alCons(true, nil)
	} else if (!(pairp(alHead(ss)) &&
		symbolp(alHead(alHead(ss))) &&
		alTruthy(xanT15AllIn(alTail(alHead(ss)), tps)))) {
		return alCons(nil, alCat("Trait error: malformed supertrait of ", tn))
	} else {
		return xanT15ChkSupers(alTail(ss), tps, tn)
	}
}

// True when every element of `xs` is a member of `ys`.
// local
func xanT15AllIn(xs any, ys any) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(member(alHead(xs), ys)) {
		return xanT15AllIn(alTail(xs), ys)
	} else {
		return nil
	}
}

// Register a trait's method names.
// local
func xanT15RegMethods(ms any, tn string, mmap any) any {
	if (ms == nil) {
		return mmap
	} else {
		return xanT15RegMethods(alTail(ms), tn, alPut(mmap, alAt(alHead(ms), 0), tn))
	}
}

// First name already registered by another trait (methods and associated types share one namespace per kind).
// local
func xanT15NameClash(names any, m map[string]string) any {
	if (names == nil) {
		return nil
	} else if alHas(m, alHead(names)) {
		return alHead(names)
	} else {
		return xanT15NameClash(alTail(names), m)
	}
}

// Method names of a method record list.
// local
func xanT15Mnames(ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xanT15Mnames(alTail(ms), alCons(alAt(alHead(ms), 0), acc))
	}
}

// Register a trait's associated type names.
// local
func xanT15RegAssocs(ks any, tn string, amap any) any {
	if (ks == nil) {
		return amap
	} else {
		return xanT15RegAssocs(alTail(ks), tn, alPut(amap, alHead(ks), tn))
	}
}

// Substitute type variables (a string-keyed map to types) in a type.
func xanT15Tsubst(ty any, bm any) any {
	if (symbolp(ty) && (!(ty == nil)) && alHas(bm, alStr(ty))) {
		return alGet(bm, alStr(ty))
	} else if (!pairp(ty)) {
		return ty
	} else if alEq(alHead(ty), alSym("quote")) {
		return ty
	} else {
		return alCons(xanT15Tsubst(alHead(ty), bm), xanT15TsubstList(alTail(ty), bm))
	}
}

// xan-t15-tsubst over a list.
// local
func xanT15TsubstList(xs any, bm any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xanT15Tsubst(alHead(xs), bm), xanT15TsubstList(alTail(xs), bm))
	}
}

// An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1).
// local
func xanT15WildP(aty any) bool {
	return ((aty == nil) || alTruthy(xanT15Is(aty, "any")) || alEq(aty, 0))
}

// Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
// constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
func xanT15Match(pty any, aty any, vars any, bm any, assocs any) any {
	if alTruthy(xanT15WildP(aty)) {
		return alCons(true, bm)
	} else if (symbolp(pty) && (!(pty == nil)) && alTruthy(member(alStr(pty), vars))) {
		if (!(alHas(bm, alStr(pty)))) {
			return alCons(true, alPut(bm, alStr(pty), aty))
		} else if alEqual(xanT15Tkey(alGet(bm, alStr(pty))), xanT15Tkey(aty)) {
			return alCons(true, bm)
		} else {
			return alCons(nil, bm)
		}
	} else if (pairp(pty) && symbolp(alHead(pty)) && alHas(assocs, alStr(alHead(pty)))) {
		return alCons(true, bm)
	} else if (symbolp(pty) && (!(pty == nil)) && alHas(assocs, alStr(pty))) {
		return alCons(true, bm)
	} else if (!pairp(pty)) {
		return alCons(alEqual(xanT15Tkey(pty), xanT15Tkey(aty)), bm)
	} else if (symbolp(aty) && alTruthy(xanT15Is(aty, stringDowncase(alStr(alHead(pty)))))) {
		return alCons(true, bm)
	} else if (!(pairp(aty) &&
		alTruthy(xanProperListP(aty)) &&
		alEq(alHead(aty), alHead(pty)) &&
		(xanProperListLen(aty) == xanProperListLen(pty)))) {
		return alCons(nil, bm)
	} else {
		return xanT15MatchList(alTail(pty), alTail(aty), vars, bm, assocs)
	}
}

// xan-t15-match over two equal-length lists.
// local
func xanT15MatchList(ps any, as any, vars any, bm any, assocs any) any {
	if (!pairp(ps)) {
		return alCons(true, bm)
	} else {
		r := xanT15Match(alHead(ps), alHead(as), vars, bm, assocs)
		if (alHead(r) == nil) {
			return r
		} else {
			return xanT15MatchList(alTail(ps), alTail(as), vars, alTail(r), assocs)
		}
	}
}

// Most normalization steps one top-level form may spend (design 2.6 step 7).
// local
func xanT15Budget() any {
	return 4096
}

// Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
// Unresolvable projections fail closed; the step budget bounds cyclic bindings.
func xanT15Norm(ty any, gt any, fuel int64) any {
	if (fuel <= 0) {
		return alCons(nil, "Type error: trait resolution exceeded its work budget")
	} else if (!pairp(ty)) {
		return alCons(true, ty)
	} else if alEq(alHead(ty), alSym("quote")) {
		return alCons(true, ty)
	} else {
		args := xanT15NormList(alTail(ty), gt, alWrap((fuel - 1)), nil)
		if (alHead(args) == nil) {
			return args
		} else if (symbolp(alHead(ty)) && alHas(alAt(gt, 6), alStr(alHead(ty)))) {
			b := xanT15ProjBinding(alStr(alHead(ty)), alTail(args), gt)
			if (alHead(b) == nil) {
				return b
			} else {
				return xanT15Norm(alTail(b), gt, alWrap((fuel - 8)))
			}
		} else {
			return alCons(true, alCons(alHead(ty), alTail(args)))
		}
	}
}

// xan-t15-norm over a list of types.
// local
func xanT15NormList(xs any, gt any, fuel int64, acc any) any {
	if (!pairp(xs)) {
		return alCons(true, reverse(acc))
	} else {
		r := xanT15Norm(alHead(xs), gt, fuel)
		if (alHead(r) == nil) {
			return r
		} else {
			return xanT15NormList(alTail(xs), gt, fuel, alCons(alTail(r), acc))
		}
	}
}

// The binding of associated type `a` at a concrete tuple, through the instance table.
// local
func xanT15ProjBinding(a string, tuple any, gt any) any {
	tn := alGet(alAt(gt, 6), a)
	inst := xanT15FindInst(tn, tuple, gt)
	if (inst == nil) {
		return alCons(nil, alCat("Type error: projection (", a, " ", xanT15TupleText(tuple), ") has no impl"))
	} else {
		return alCons(true, alMapGetOr(alAt(inst, 3), a, nil))
	}
}

// Space-separated type keys of a tuple.
// local
func xanT15TupleText(tuple any) string {
	if (tuple == nil) {
		return ""
	} else if (alTail(tuple) == nil) {
		return xanT15Tkey(alHead(tuple))
	} else {
		return alCat(xanT15Tkey(alHead(tuple)), " ", xanT15TupleText(alTail(tuple)))
	}
}

// Instance of trait `tn` at an exact tuple, or nil.
func xanT15FindInst(tn string, tuple any, gt any) any {
	return xanT15FindInstLoop(alMapGetOr(alAt(gt, 2), tn, nil), xanT15Tkey(tuple))
}

// Loop of xan-t15-find-inst.
// local
func xanT15FindInstLoop(is any, k string) any {
	if (is == nil) {
		return nil
	} else if alEqual(xanT15Tkey(alAt(alHead(is), 1)), k) {
		return alHead(is)
	} else {
		return xanT15FindInstLoop(alTail(is), k)
	}
}

// Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type).
// local
func xanT15ImplMembers(ms any, defs any, binds any, tn string) any {
	if (!pairp(ms)) {
		return alCons(true, []any{defs, binds})
	} else if (pairp(alHead(ms)) &&
		alTruthy(xanDefHeadP(alHead(alHead(ms)))) &&
		pairp(alTail(alHead(ms))) &&
		symbolp(alHead(alTail(alHead(ms))))) {
		mn := stringDowncase(alStr(alHead(alTail(alHead(ms)))))
		if alHas(defs, mn) {
			return alCons(nil, alCat("Impl error: method ", mn, " defined twice in an impl of ", tn))
		} else {
			return xanT15ImplMembers(alTail(ms), alPut(defs, mn, alHead(ms)), binds, tn)
		}
	} else if (pairp(alHead(ms)) &&
		alTruthy(xanT15Is(alHead(alHead(ms)), ":type")) &&
		(xanProperListLen(alHead(ms)) == 3) &&
		symbolp(alHead(alTail(alHead(ms))))) {
		an := alStr(alHead(alTail(alHead(ms))))
		if alHas(binds, an) {
			return alCons(nil, alCat("Impl error: associated type ", an, " bound twice in an impl of ", tn))
		} else {
			return xanT15ImplMembers(alTail(ms), defs, alPut(binds, an, nth(2, alHead(ms))), tn)
		}
	} else {
		return alCons(nil, alCat("Impl error: malformed impl member in an impl of ", tn))
	}
}

// Every method is defined or defaulted, every defined name is a method, and every associated type is bound once.
// local
func xanT15ChkImpl(tr any, defs any, binds any, what string) any {
	missing := xanT15MissingMethod(alAt(tr, 3), defs)
	unknown := xanT15UnknownKey(mapKeys(defs), xanT15MethodNames(alAt(tr, 3), map[any]any{}))
	unbound := xanT15UnknownKey(mapKeys(alAt(tr, 2)), binds)
	stray := xanT15UnknownKey(mapKeys(binds), alAt(tr, 2))
	if (!(missing == nil)) {
		return alCons(nil, alCat("Impl error: impl of trait ", alAt(tr, 0), " for ", what, " does not define method ", missing))
	} else if (!(unknown == nil)) {
		return alCons(nil, alCat("Impl error: ", unknown, " is not a method of trait ", alAt(tr, 0)))
	} else if (!(unbound == nil)) {
		return alCons(nil, alCat("Impl error: impl of trait ", alAt(tr, 0), " for ", what, " does not bind associated type ", unbound))
	} else if (!(stray == nil)) {
		return alCons(nil, alCat("Impl error: ", stray, " is not an associated type of trait ", alAt(tr, 0)))
	} else {
		return alCons(true, nil)
	}
}

// First method with neither an impl definition nor a default.
// local
func xanT15MissingMethod(ms any, defs any) any {
	if (ms == nil) {
		return nil
	} else if (alHas(defs, alAt(alHead(ms), 0)) || (!(alAt(alHead(ms), 4) == nil))) {
		return xanT15MissingMethod(alTail(ms), defs)
	} else {
		return alAt(alHead(ms), 0)
	}
}

// Method names as a set.
// local
func xanT15MethodNames(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xanT15MethodNames(alTail(ms), alPut(acc, alAt(alHead(ms), 0), true))
	}
}

// First key absent from a map.
// local
func xanT15UnknownKey(ks any, m any) any {
	if (ks == nil) {
		return nil
	} else if alHas(m, alHead(ks)) {
		return xanT15UnknownKey(alTail(ks), m)
	} else {
		return alHead(ks)
	}
}

// An impl target: a non-space type name or a symbol-headed type, never a structural record.
// local
func xanT15TargetBad(ts any) any {
	if (!pairp(ts)) {
		return nil
	} else if alTruthy(xanT15SpaceSymP(alHead(ts))) {
		return alCat("Type error: type name |", alStr(alHead(ts)), "| is reserved: names may not start with a space")
	} else if alTruthy(xanT15RecFormP(alHead(ts))) {
		return "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
	} else if (!((symbolp(alHead(ts)) && (!(alHead(ts) == nil)) && (!alTruthy(xanT15KwP(alHead(ts))))) ||
		(pairp(alHead(ts)) && alTruthy(xanProperListP(alHead(ts))) && symbolp(alHead(alHead(ts)))))) {
		return "Impl error: malformed impl target"
	} else {
		return xanT15TargetBad(alTail(ts))
	}
}

// Collect one concrete impl of a Wave-T15 trait as an instance.
// local
func xanT15AddCimpl(f any, gt any) any {
	tn := stringDowncase(alStr(alHead(alHead(alTail(f)))))
	tr := alGet(alAt(gt, 0), tn)
	tuple := alTail(alHead(alTail(f)))
	if (!(xanProperListLen(tuple) == xanProperListLen(alAt(tr, 1)))) {
		return alCons(nil, alCat("Type error: trait ", tn, " expects ", alStr(xanProperListLen(alAt(tr, 1))), " type arguments, got ", alStr(xanProperListLen(tuple))))
	} else if (!(xanT15TargetBad(tuple) == nil)) {
		return alCons(nil, xanT15TargetBad(tuple))
	} else {
		return xanLetOk(
			(mb(xanT15ImplMembers(alTail(alTail(f)), map[any]any{}, map[any]any{}, tn)))(_c(xanT15ChkImpl(tr, alAt(mb, 0), alAt(mb, 1), xanT15TupleText(tuple)))),
			alCons(true, xanT15Gt(
				alAt(gt, 0),
				alAt(gt, 1),
				alPut(alAt(gt, 2), tn, xanAppendFast(
					alMapGetOr(alAt(gt, 2), tn, nil),
					[]any{[]any{tn, tuple, alAt(mb, 0), alAt(mb, 1), alSym("concrete")}},
				)),
				alAt(gt, 3),
				alAt(gt, 4),
				alAt(gt, 5),
				alAt(gt, 6),
				alAt(gt, 7),
			)),
		)
	}
}

// Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`.
// local
func xanT15Pdecls(ds any, acc any) any {
	if (!pairp(ds)) {
		return reverse(acc)
	} else if pairp(alHead(ds)) {
		return xanT15Pdecls(alTail(ds), alCons(xanT15Strs(alHead(ds)), acc))
	} else {
		return xanT15Pdecls(alTail(ds), alCons([]any{alStr(alHead(ds))}, acc))
	}
}

// Every impl variable occurring in a pattern list, in order (so repeats are visible).
// local
func xanT15PatVars(ps any, vars any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil)) && alTruthy(member(alStr(alHead(ps)), vars))) {
		return xanT15PatVars(alTail(ps), vars, alCons(alStr(alHead(ps)), acc))
	} else if pairp(alHead(ps)) {
		return xanT15PatVars(alTail(ps), vars, xanT15PatVars(alTail(alHead(ps)), vars, acc))
	} else {
		return xanT15PatVars(alTail(ps), vars, acc)
	}
}

// First repeated element of a list.
// local
func xanT15FirstDup(xs any, seen map[string]bool) any {
	if (xs == nil) {
		return nil
	} else if alHas(seen, alHead(xs)) {
		return alHead(xs)
	} else {
		return xanT15FirstDup(alTail(xs), alPut(seen, alHead(xs), true))
	}
}

// True when some pattern position is not a bare impl variable.
// local
func xanT15AnchoredP(ps any, vars any) bool {
	if (!pairp(ps)) {
		return nil
	} else if (symbolp(alHead(ps)) && alTruthy(member(alStr(alHead(ps)), vars))) {
		return xanT15AnchoredP(alTail(ps), vars)
	} else {
		return true
	}
}

// Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables.
// local
func xanT15AddPimpl(f any, gt any) any {
	head := nth(2, f)
	tn := stringDowncase(alStr(alHead(head)))
	tr := alGet(alAt(gt, 0), tn)
	decls := xanT15Pdecls(alHead(alTail(f)), nil)
	vars := xanT15MapCar(decls)
	pats := alTail(head)
	return xanLetOk(
		(_v(xanT15ChkTvars(xanT15Syms(vars), map[any]any{}, alCat("an impl of ", tn))))(mb(xanT15ImplMembers(xanT15Dropn(f, 3), map[any]any{}, map[any]any{}, tn))),
		func() any {
			if (!(xanProperListLen(pats) == xanProperListLen(alAt(tr, 1)))) {
				return alCons(nil, alCat("Type error: trait ", tn, " expects ", alStr(xanProperListLen(alAt(tr, 1))), " type arguments, got ", alStr(xanProperListLen(pats))))
			} else if (!(xanT15TargetBad(pats) == nil)) {
				return alCons(nil, xanT15TargetBad(pats))
			} else if (!(xanT15FirstDup(xanT15PatVars(pats, vars, nil), map[any]any{}) == nil)) {
				return alCons(nil, alCat("Impl error: impl variable ", xanT15FirstDup(xanT15PatVars(pats, vars, nil), map[any]any{}), " occurs twice in the target of trait ", tn))
			} else if (!(alTruthy(xanT15AnchoredP(pats, vars)))) {
				return alCons(nil, alCat("Impl error: impl of ", tn, " must anchor at least one position"))
			} else {
				return xanLetOk(
					(_c(xanT15ChkImpl(tr, alAt(mb, 0), alAt(mb, 1), xanT15TupleText(pats))))(),
					alCons(true, xanT15Gt(
						alAt(gt, 0),
						alAt(gt, 1),
						alAt(gt, 2),
						alPut(alAt(gt, 3), tn, alCons([]any{tn, decls, pats, alAt(mb, 0), alAt(mb, 1)}, alMapGetOr(alAt(gt, 3), tn, nil))),
						alAt(gt, 4),
						alAt(gt, 5),
						alAt(gt, 6),
						alAt(gt, 7),
					)),
				)
			}
		}(),
	)
}

// First elements of a list of lists.
// local
func xanT15MapCar(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alHead(alHead(xs)), xanT15MapCar(alTail(xs)))
	}
}

// Strings as symbols.
// local
func xanT15Syms(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alSym(alHead(xs)), xanT15Syms(alTail(xs)))
	}
}

// Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold.
// local
func xanT15PimplTry(pi any, tuple any, gt any) any {
	vars := xanT15MapCar(alAt(pi, 1))
	m := xanT15MatchList(alAt(pi, 2), tuple, vars, map[any]any{}, map[any]any{})
	if ((alHead(m) == nil) ||
		(!(alTruthy(xanT15AllBound(vars, alTail(m))))) ||
		(!(alTruthy(xanT15BoundsOk(alAt(pi, 1), alTail(m), gt))))) {
		return nil
	} else {
		return []any{
			alAt(pi, 0),
			tuple,
			xanT15SubstDefs(mapKeys(alAt(pi, 3)), alAt(pi, 3), alTail(m), map[any]any{}),
			xanT15SubstBinds(mapKeys(alAt(pi, 4)), alAt(pi, 4), alTail(m), map[any]any{}),
			alSym("param"),
		}
	}
}

// True when every variable is bound.
// local
func xanT15AllBound(vars any, bm any) bool {
	if (vars == nil) {
		return true
	} else if alHas(bm, alHead(vars)) {
		return xanT15AllBound(alTail(vars), bm)
	} else {
		return nil
	}
}

// Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances.
// local
func xanT15BoundsOk(decls any, bm any, gt any) bool {
	if (decls == nil) {
		return true
	} else if alTruthy(xanT15HasAll(alTail(alHead(decls)), alGet(bm, alHead(alHead(decls))), gt)) {
		return xanT15BoundsOk(alTail(decls), bm, gt)
	} else {
		return nil
	}
}

// True when a type implements every listed single-parameter trait.
// local
func xanT15HasAll(trs any, ty any, gt any) bool {
	if (trs == nil) {
		return true
	} else if alTruthy(xanT15HasImpl1(alHead(trs), ty, gt)) {
		return xanT15HasAll(alTail(trs), ty, gt)
	} else {
		return nil
	}
}

// True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
// parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
func xanT15HasImpl1(tn string, ty any, gt any) bool {
	return ((!(member(xanT15Tkey(ty), alMapGetOr(alAt(gt, 5), tn, nil)) == nil)) ||
		(!(xanT15FindInst(tn, []any{ty}, gt) == nil)))
}

// Substitute impl variables in the parameter and return annotations of every member def.
// local
func xanT15SubstDefs(ks any, defs any, bm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xanT15SubstDefs(
			alTail(ks),
			defs,
			bm,
			alPut(acc, alHead(ks), xanT15SubstDef(alGet(defs, alHead(ks)), bm)),
		)
	}
}

// Substitute impl variables in the bound types of associated types.
// local
func xanT15SubstBinds(ks any, binds any, bm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xanT15SubstBinds(
			alTail(ks),
			binds,
			bm,
			alPut(acc, alHead(ks), xanT15Tsubst(alGet(binds, alHead(ks)), bm)),
		)
	}
}

// Substitute type variables in a def's annotations (value symbols of the same spelling are untouched).
func xanT15SubstDef(d any, bm any) any {
	return xanT15MapAnnots(
		d,
		func(ty any) any {
			return xanT15Tsubst(ty, bm)
		},
	)
}

// Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
// lambda parameters and returns in the body.
func xanT15MapAnnots(d any, fn any) any {
	sp := xanT15SplitTail(alTail(alTail(alTail(d))))
	return xanAppendFast(
		[]any{alHead(d), alHead(alTail(d)), xanT15MaParams(nth(2, d), fn)},
		xanAppendFast(xanT15MaPrefix(alHead(sp), fn), xanT15MaBodyList(alTail(sp), fn)),
	)
}

// Map the `-> R` part of a def prefix.
// local
func xanT15MaPrefix(pre any, fn any) any {
	if (pairp(pre) && alTruthy(xanArrowSymP(alHead(pre))) && pairp(alTail(pre))) {
		return alCons(alHead(pre), alCons(fn(alHead(alTail(pre))), alTail(alTail(pre))))
	} else {
		return pre
	}
}

// Map the types of a parameter list.
// local
func xanT15MaParams(ps any, fn any) any {
	if (!pairp(ps)) {
		return ps
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		return alCons(alCons(alHead(alHead(ps)), alCons(fn(alHead(alTail(alHead(ps)))), alTail(alTail(alHead(ps))))), xanT15MaParams(alTail(ps), fn))
	} else {
		return alCons(alHead(ps), xanT15MaParams(alTail(ps), fn))
	}
}

// Map the annotations of a list of body forms.
// local
func xanT15MaBodyList(xs any, fn any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xanT15MaBody(alHead(xs), fn), xanT15MaBodyList(alTail(xs), fn))
	}
}

// Map the annotations of one body form.
// local
func xanT15MaBody(e any, fn any) any {
	if (!(pairp(e) && alTruthy(xanProperListP(e)))) {
		return e
	} else if alEq(alHead(e), alSym("quote")) {
		return e
	} else if (alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*")})) &&
		pairp(alTail(e)) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return alCons(alHead(e), alCons(xanT15MaBinders(alHead(alTail(e)), fn), xanT15MaBodyList(alTail(alTail(e)), fn)))
	} else if (alEq(alHead(e), alSym("lambda")) &&
		pairp(alTail(e)) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return alCons(alSym("lambda"), alCons(xanT15MaParams(alHead(alTail(e)), fn), func() any {
			if (pairp(alTail(alTail(e))) &&
				alTruthy(xanArrowSymP(nth(2, e))) &&
				pairp(alTail(alTail(alTail(e))))) {
				return alCons(nth(2, e), alCons(fn(nth(3, e)), xanT15MaBodyList(alTail(alTail(alTail(alTail(e)))), fn)))
			} else {
				return xanT15MaBodyList(alTail(alTail(e)), fn)
			}
		}()))
	} else {
		return alCons(alHead(e), xanT15MaBodyList(alTail(e), fn))
	}
}

// Map typed let binders.
// local
func xanT15MaBinders(bs any, fn any) any {
	if (!pairp(bs)) {
		return bs
	} else if (pairp(alHead(bs)) && pairp(alHead(alHead(bs))) && pairp(alTail(alHead(alHead(bs))))) {
		return alCons(alCons([]any{alHead(alHead(alHead(bs))), fn(alHead(alTail(alHead(alHead(bs)))))}, xanT15MaBodyList(alTail(alHead(bs)), fn)), xanT15MaBinders(alTail(bs), fn))
	} else {
		return alCons(xanT15MaBodyList(alHead(bs), fn), xanT15MaBinders(alTail(bs), fn))
	}
}

// Two impl target positions unify (a bare impl variable unifies with anything).
// local
func xanT15UnifyPos(p any, q any, vp any, vq any) bool {
	if (symbolp(p) && (!(p == nil)) && alTruthy(member(alStr(p), vp))) {
		return true
	} else if (symbolp(q) && (!(q == nil)) && alTruthy(member(alStr(q), vq))) {
		return true
	} else if (pairp(p) &&
		pairp(q) &&
		alEq(alHead(p), alHead(q)) &&
		(xanProperListLen(p) == xanProperListLen(q))) {
		return xanT15UnifyList(alTail(p), alTail(q), vp, vq)
	} else {
		return alEqual(xanT15Tkey(p), xanT15Tkey(q))
	}
}

// xan-t15-unify-pos over two equal-length position lists.
// local
func xanT15UnifyList(ps any, qs any, vp any, vq any) bool {
	if (!pairp(ps)) {
		return true
	} else if alTruthy(xanT15UnifyPos(alHead(ps), alHead(qs), vp, vq)) {
		return xanT15UnifyList(alTail(ps), alTail(qs), vp, vq)
	} else {
		return nil
	}
}

// Coherence (design 2.5): no two impls of one trait may have unifying target tuples.
// local
func xanT15ChkOverlap(tns any, gt any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		tn := alHead(tns)
		pats := xanAppendFast(
			xanT15InstPats(alMapGetOr(alAt(gt, 2), tn, nil), nil),
			xanT15PimplPats(alMapGetOr(alAt(gt, 3), tn, nil), nil),
		)
		bad := xanT15FirstOverlap(pats)
		if (bad == nil) {
			return xanT15ChkOverlap(alTail(tns), gt)
		} else {
			return alCons(nil, alCat("Impl error: overlapping impls of trait ", tn, " for ", bad))
		}
	}
}

// Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern).
// local
func xanT15InstPats(is any, acc any) any {
	if (is == nil) {
		return acc
	} else if alEq(alAt(alHead(is), 4), alSym("concrete")) {
		return xanT15InstPats(alTail(is), alCons(alCons(alAt(alHead(is), 1), nil), acc))
	} else {
		return xanT15InstPats(alTail(is), acc)
	}
}

// Parameterized impl targets as `(patterns . vars)`.
// local
func xanT15PimplPats(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xanT15PimplPats(
			alTail(ps),
			alCons(alCons(alAt(alHead(ps), 2), xanT15MapCar(alAt(alHead(ps), 1))), acc),
		)
	}
}

// First overlapping pair, described as `<t1> and <t2>`.
// local
func xanT15FirstOverlap(pats any) any {
	if (pats == nil) {
		return nil
	} else {
		hit := xanT15OverlapWith(alHead(pats), alTail(pats))
		if (hit == nil) {
			return xanT15FirstOverlap(alTail(pats))
		} else {
			return hit
		}
	}
}

// Overlap of one target with any later one.
// local
func xanT15OverlapWith(p any, qs any) any {
	if (qs == nil) {
		return nil
	} else if alTruthy(xanT15UnifyList(alHead(p), alHead(alHead(qs)), alTail(p), alTail(alHead(qs)))) {
		return alCat("(", xanT15TupleText(alHead(p)), ") and (", xanT15TupleText(alHead(alHead(qs))), ")")
	} else {
		return xanT15OverlapWith(p, alTail(qs))
	}
}

// A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection.
// local
func xanT15ModelledTyP(ty any) bool {
	if symbolp(ty) {
		return (!(alTruthy(xanSymBangP(ty)) || alTruthy(xanT15Is(ty, "fn"))))
	} else if (!(pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty)))) {
		return nil
	} else if (alTruthy(xanT15Is(alHead(ty), "fn")) ||
		alTruthy(xanSymBangP(alHead(ty))) ||
		alEq(alHead(ty), alSym("quote"))) {
		return nil
	} else {
		return xanT15ModelledListP(alTail(ty))
	}
}

// xan-t15-modelled-ty-p over type arguments.
// local
func xanT15ModelledListP(xs any) bool {
	if (!pairp(xs)) {
		return true
	} else if alTruthy(xanT15ModelledTyP(alHead(xs))) {
		return xanT15ModelledListP(alTail(xs))
	} else {
		return nil
	}
}

// Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
// modelled and meeting their declared bounds).
// local
func xanT15ChkInsts(is any, gt any) any {
	if (is == nil) {
		return alCons(true, nil)
	} else {
		inst := alHead(is)
		tr := alGet(alAt(gt, 0), alAt(inst, 0))
		return xanLetOk(
			(_s(xanT15ChkInstSupers(alAt(tr, 4), tr, inst, gt)))(_b(xanT15ChkInstBinds(mapKeys(alAt(tr, 2)), tr, inst, gt))),
			xanT15ChkInsts(alTail(is), gt),
		)
	}
}

// Supertrait obligations of one instance.
// local
func xanT15ChkInstSupers(ss any, tr any, inst any, gt any) any {
	if (ss == nil) {
		return alCons(true, nil)
	} else {
		sup := stringDowncase(alStr(alHead(alHead(ss))))
		bm := xanT15ZipMap(alAt(tr, 1), alAt(inst, 1), map[any]any{})
		tup := xanT15TsubstList(alTail(alHead(ss)), bm)
		ok := func() any { if alHas(alAt(gt, 0), sup) { return (!(xanT15FindInst(sup, tup, gt) == nil)) }; return alAnd((xanProperListLen(tup) == 1), func() any { return xanT15HasImpl1(sup, alHead(tup), gt) }) }()
		if alTruthy(ok) {
			return xanT15ChkInstSupers(alTail(ss), tr, inst, gt)
		} else {
			return alCons(nil, alCat("Type error: types (", xanT15TupleText(tup), ") do not implement trait ", sup, " required by the impl of ", alAt(tr, 0), " for (", xanT15TupleText(alAt(inst, 1)), ")"))
		}
	}
}

// Map from names to values, pairwise.
func xanT15ZipMap(ks any, vs any, acc any) any {
	if ((!pairp(ks)) || (!pairp(vs))) {
		return acc
	} else {
		return xanT15ZipMap(alTail(ks), alTail(vs), alPut(acc, alHead(ks), alHead(vs)))
	}
}

// Associated type bindings of one instance.
// local
func xanT15ChkInstBinds(as any, tr any, inst any, gt any) any {
	if (as == nil) {
		return alCons(true, nil)
	} else {
		a := alHead(as)
		n := xanT15Norm(alMapGetOr(alAt(inst, 3), a, nil), gt, xanT15Budget())
		if (alHead(n) == nil) {
			return n
		} else if (!alTruthy(xanT15ModelledTyP(alTail(n)))) {
			return alCons(nil, alCat("Unmodelled associated type binding: ", a, " = ", xanT15Tkey(alTail(n)), " in the impl of ", alAt(tr, 0), " for (", xanT15TupleText(alAt(inst, 1)), ")"))
		} else if (!(alTruthy(xanT15HasAll(alGet(alAt(tr, 2), a), alTail(n), gt)))) {
			return alCons(nil, alCat("Type error: associated type ", a, " = ", xanT15Tkey(alTail(n)), " does not meet its bounds"))
		} else {
			return xanT15ChkInstBinds(alTail(as), tr, inst, gt)
		}
	}
}

// Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`.
// local
func xanT15SplitWhere(xs any, acc any) any {
	if (!pairp(xs)) {
		return alCons(reverse(acc), alSym("none"))
	} else if alEq(alHead(xs), alSym(":where")) {
		return alCons(reverse(acc), alTail(xs))
	} else {
		return xanT15SplitWhere(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`.
// local
func xanT15PreVars(ps any, vars any, cs any) any {
	if (!pairp(ps)) {
		return alCons(reverse(vars), reverse(cs))
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps)))) {
		return xanT15PreVars(
			alTail(ps),
			alCons(alStr(alHead(alHead(ps))), vars),
			xanT15Shorthand(alTail(alHead(ps)), alHead(alHead(ps)), cs),
		)
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		(!alTruthy(xanSymBangP(alHead(ps)))) &&
		(!numberp(alHead(ps)))) {
		return xanT15PreVars(alTail(ps), alCons(alStr(alHead(ps)), vars), cs)
	} else {
		return xanT15PreVars(alTail(ps), vars, cs)
	}
}

// `(a Ord Eq)` means `(Ord a) (Eq a)`.
// local
func xanT15Shorthand(trs any, v any, cs any) any {
	if (!pairp(trs)) {
		return cs
	} else {
		return xanT15Shorthand(alTail(trs), v, alCons([]any{alHead(trs), v}, cs))
	}
}

// True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here.
// local
func xanT15GenP(hdr any, gt any) bool {
	return (pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		alTruthy(func() any {
			sw := xanT15SplitWhere(alTail(hdr), nil)
			return alOr(
				(!(alEq(alTail(sw), alSym("none")))),
				func() any {
					return xanT15CsT15P(alTail(xanT15PreVars(alHead(sw), nil, nil)), gt)
				},
			)
		}()))
}

// True when some constraint names a Wave-T15 trait.
// local
func xanT15CsT15P(cs any, gt any) bool {
	if (!pairp(cs)) {
		return nil
	} else if (pairp(alHead(cs)) &&
		symbolp(alHead(alHead(cs))) &&
		alHas(alAt(gt, 0), stringDowncase(alStr(alHead(alHead(cs)))))) {
		return true
	} else {
		return xanT15CsT15P(alTail(cs), gt)
	}
}

// True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C).
// local
func xanT15LegacyOnlyP(cs any, vars any, gt any) bool {
	if (!pairp(cs)) {
		return true
	} else if (pairp(alHead(cs)) &&
		(xanProperListLen(alHead(cs)) == 2) &&
		symbolp(alHead(alHead(cs))) &&
		(!(alEq(alHead(alHead(cs)), alSym("=")))) &&
		(!(alHas(alAt(gt, 0), stringDowncase(alStr(alHead(alHead(cs))))))) &&
		symbolp(alHead(alTail(alHead(cs)))) &&
		alTruthy(member(alStr(alHead(alTail(alHead(cs)))), vars))) {
		return xanT15LegacyOnlyP(alTail(cs), vars, gt)
	} else {
		return nil
	}
}

// Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`.
// local
func xanT15ToShorthand(hdr any, cs any) any {
	return alCons(alHead(hdr), xanT15ShorthandParams(alHead(xanT15SplitWhere(alTail(hdr), nil)), cs))
}

// Attach every constraint on a variable to its header entry.
// local
func xanT15ShorthandParams(ps any, cs any) any {
	if (!pairp(ps)) {
		return nil
	} else {
		p := alHead(ps)
		v := func() any { if pairp(p) { return alHead(p) }; return p }()
		old := func() any { if pairp(p) { return alTail(p) }; return nil }()
		more := xanT15TraitsOn(v, cs)
		return alCons(func() any { if ((old == nil) && (more == nil)) { return p }; return alCons(v, xanAppendFast(old, more)) }(), xanT15ShorthandParams(alTail(ps), cs))
	}
}

// Trait names constraining one variable.
// local
func xanT15TraitsOn(v any, cs any) any {
	if (!pairp(cs)) {
		return nil
	} else if (pairp(alHead(cs)) && alEq(alHead(alTail(alHead(cs))), v)) {
		return alCons(alHead(alHead(cs)), xanT15TraitsOn(v, alTail(cs)))
	} else {
		return xanT15TraitsOn(v, alTail(cs))
	}
}

// Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
// malformed entries are rejected.
// local
func xanT15ChkCs(cs any, gt any, g string) any {
	if (cs == nil) {
		return alCons(true, nil)
	} else if (!(pairp(alHead(cs)) && alTruthy(xanProperListP(alHead(cs))) && symbolp(alHead(alHead(cs))))) {
		return alCons(nil, alCat("Type error: malformed constraint in ", g))
	} else if alEq(alHead(alHead(cs)), alSym("=")) {
		if ((xanProperListLen(alHead(cs)) == 3) &&
			pairp(alHead(alTail(alHead(cs)))) &&
			symbolp(alHead(alHead(alTail(alHead(cs))))) &&
			alHas(alAt(gt, 6), alStr(alHead(alHead(alTail(alHead(cs))))))) {
			return xanT15ChkCs(alTail(cs), gt, g)
		} else {
			return alCons(nil, alCat("Type error: malformed equality constraint in ", g))
		}
	} else if alHas(alAt(gt, 0), stringDowncase(alStr(alHead(alHead(cs))))) {
		n := xanProperListLen(alAt(alGet(alAt(gt, 0), stringDowncase(alStr(alHead(alHead(cs))))), 1))
		if (n == xanProperListLen(alTail(alHead(cs)))) {
			return xanT15ChkCs(alTail(cs), gt, g)
		} else {
			return alCons(nil, alCat("Type error: trait ", stringDowncase(alStr(alHead(alHead(cs)))), " expects ", alStr(n), " type arguments, got ", alStr(xanProperListLen(alTail(alHead(cs))))))
		}
	} else if (xanProperListLen(alHead(cs)) == 2) {
		return xanT15ChkCs(alTail(cs), gt, g)
	} else {
		return alCons(nil, alCat("Type error: constraint ", formatSexp(alHead(cs)), " names no known trait"))
	}
}

// First header variable that occurs in no parameter type and no return type outside projections (design A10).
// local
func xanT15Undetermined(vars any, ptys any, rt any, assocs any) any {
	if (vars == nil) {
		return nil
	} else if (alTruthy(xanT15MentionsListP(ptys, alHead(vars), assocs)) ||
		alTruthy(xanT15MentionsP(rt, alHead(vars), assocs))) {
		return xanT15Undetermined(alTail(vars), ptys, rt, assocs)
	} else {
		return alHead(vars)
	}
}

// Projections in a list of types: `((assoc . args) ...)`.
// local
func xanT15Projs(stk any, assocs any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!pairp(alHead(stk))) {
		return xanT15Projs(alTail(stk), assocs, acc)
	} else if (symbolp(alHead(alHead(stk))) && alHas(assocs, alStr(alHead(alHead(stk))))) {
		return xanT15Projs(alTail(stk), assocs, alCons(alHead(stk), acc))
	} else {
		return xanT15Projs(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), assocs, acc)
	}
}

// Every projection in a signature is entailed by a constraint naming its trait (design 3.4).
// local
func xanT15ChkEntail(prs any, cs any, gt any) any {
	if (prs == nil) {
		return alCons(true, nil)
	} else if alTruthy(xanT15EntailedP(alGet(alAt(gt, 6), alStr(alHead(alHead(prs)))), alTail(alHead(prs)), cs)) {
		return xanT15ChkEntail(alTail(prs), cs, gt)
	} else {
		return alCons(nil, alCat("Type error: projection ", formatSexp(alHead(prs)), " requires a (", alGet(alAt(gt, 6), alStr(alHead(alHead(prs)))), " ", xanT15TupleText(alTail(alHead(prs))), ") constraint"))
	}
}

// True when some constraint is exactly `(Trait args...)`.
// local
func xanT15EntailedP(tn string, args any, cs any) bool {
	if (cs == nil) {
		return nil
	} else if (pairp(alHead(cs)) &&
		symbolp(alHead(alHead(cs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(cs)))), tn) &&
		alEqual(xanT15Tkey(alTail(alHead(cs))), xanT15Tkey(args))) {
		return true
	} else {
		return xanT15EntailedP(tn, args, alTail(cs))
	}
}

// Most instances one generic may have (closed-world enumeration cap, as Wave-T9C).
// local
func xanT15InstCap() any {
	return 64
}

// Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
// constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
// local
func xanT15Solve(cs any, vars any, sols any, gt any) any {
	if (sols == nil) {
		return nil
	} else if (cs == nil) {
		return sols
	} else if (xanProperListLen(sols) > xanT15InstCap()) {
		return sols
	} else {
		return xanT15Solve(alTail(cs), vars, xanT15SolveOne(alHead(cs), vars, sols, gt, nil), gt)
	}
}

// Extend or filter every solution by one constraint.
// local
func xanT15SolveOne(c any, vars any, sols any, gt any, acc any) any {
	if (sols == nil) {
		return acc
	} else {
		return xanT15SolveOne(
			c,
			vars,
			alTail(sols),
			gt,
			xanAppendFast(xanT15Extend(c, vars, alHead(sols), gt), acc),
		)
	}
}

// All extensions of one solution by one constraint.
// local
func xanT15Extend(c any, vars any, s any, gt any) any {
	tn := stringDowncase(alStr(alHead(c)))
	if alEq(alHead(c), alSym("=")) {
		if alTruthy(xanT15EqHolds(alHead(alTail(c)), nth(2, c), s, gt)) {
			return []any{s}
		} else {
			return nil
		}
	} else if alHas(alAt(gt, 0), tn) {
		return xanT15ExtInsts(alTail(c), vars, s, alMapGetOr(alAt(gt, 2), tn, nil), nil)
	} else if (symbolp(alHead(alTail(c))) && alHas(s, alStr(alHead(alTail(c))))) {
		if alTruthy(xanT15HasImpl1(tn, alGet(s, alStr(alHead(alTail(c)))), gt)) {
			return []any{s}
		} else {
			return nil
		}
	} else if symbolp(alHead(alTail(c))) {
		return xanT15ExtLegacy(alStr(alHead(alTail(c))), s, alMapGetOr(alAt(gt, 5), tn, nil), nil)
	} else {
		return nil
	}
}

// Extensions of a solution through every instance of a Wave-T15 trait.
// local
func xanT15ExtInsts(args any, vars any, s any, is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		m := xanT15MatchList(args, alAt(alHead(is), 1), vars, s, map[any]any{})
		return xanT15ExtInsts(
			args,
			vars,
			s,
			alTail(is),
			func() any { if alTruthy(alHead(m)) { return alCons(alTail(m), acc) }; return acc }(),
		)
	}
}

// Extensions of a solution through every concrete legacy impl type of a single-parameter trait.
// local
func xanT15ExtLegacy(v string, s any, keys any, acc any) any {
	if (keys == nil) {
		return acc
	} else if alTruthy(stringEqAt(alHead(keys), 0, "ctor:")) {
		return xanT15ExtLegacy(v, s, alTail(keys), acc)
	} else {
		pr := tryParseLisp(alHead(keys))
		return xanT15ExtLegacy(
			v,
			s,
			alTail(keys),
			func() any { if alEq(alAt(pr, 0), alSym("ok")) { return alCons(alPut(s, v, alAt(pr, 1)), acc) }; return acc }(),
		)
	}
}

// An equality constraint holds under a solution when both sides normalize to one type.
// local
func xanT15EqHolds(lhs any, rhs any, s any, gt any) bool {
	a := xanT15Norm(xanT15Tsubst(lhs, s), gt, xanT15Budget())
	b := xanT15Norm(xanT15Tsubst(rhs, s), gt, xanT15Budget())
	return (alTruthy(alHead(a)) &&
		alTruthy(alHead(b)) &&
		alEqual(xanT15Tkey(alTail(a)), xanT15Tkey(alTail(b))))
}

// Variables a constraint list mentions (they must all be bound by every solution).
// local
func xanT15CsVars(cs any, vars any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xanT15CsVars(alTail(cs), vars, xanT15VarsIn([]any{alHead(cs)}, vars, acc))
	}
}

// Header variables occurring in a form list.
// local
func xanT15VarsIn(stk any, vars any, acc any) any {
	if (stk == nil) {
		return acc
	} else if pairp(alHead(stk)) {
		return xanT15VarsIn(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), vars, acc)
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(member(alStr(alHead(stk)), vars)) &&
		(!(alTruthy(member(alStr(alHead(stk)), acc))))) {
		return xanT15VarsIn(alTail(stk), vars, alCons(alStr(alHead(stk)), acc))
	} else {
		return xanT15VarsIn(alTail(stk), vars, acc)
	}
}

// Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
// variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
// target must check at least one instance).
// local
func xanT15ParseGen(f any, gt any) any {
	hdr := alHead(alTail(f))
	g := stringDowncase(alStr(alHead(hdr)))
	sw := xanT15SplitWhere(alTail(hdr), nil)
	pv := xanT15PreVars(alHead(sw), nil, nil)
	vars := alHead(pv)
	cs := xanAppendFast(
		alTail(pv),
		func() any { if alEq(alTail(sw), alSym("none")) { return nil }; return alTail(sw) }(),
	)
	sp := xanT15SplitTail(alTail(alTail(alTail(f))))
	rt := func() any { if (pairp(alHead(sp)) && alTruthy(xanArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
	ptys := xanT15ParamTys(nth(2, f), nil)
	return xanLetOk(
		(_v(xanT15ChkTvars(xanT15Syms(vars), map[any]any{}, alCat("generic ", g))))(
			_e(func() any { if ((!(alEq(alTail(sw), alSym("none")))) && (alTail(sw) == nil)) { return alCons(nil, "Type error: :where needs at least one constraint") }; return alCons(true, nil) }()),
			_c(xanT15ChkCs(cs, gt, g)),
			_d(
				func() any {
					u := xanT15Undetermined(vars, ptys, rt, alAt(gt, 6))
					if (u == nil) {
						return alCons(true, nil)
					} else {
						return alCons(nil, alCat("Type error: type parameter ", u, " of ", g, " is not determined by its parameters or result", " (it appears only in :where or inside projections)"))
					}
				}(),
			),
			_n(xanT15ChkEntail(xanT15Projs(alCons(rt, ptys), alAt(gt, 6), nil), cs, gt)),
		),
		func() any {
			cvars := xanT15CsVars(cs, vars, nil)
			sols := xanT15FullSols(xanT15Solve(cs, vars, []any{map[any]any{}}, gt), cvars, nil)
			if (xanProperListLen(sols) > xanT15InstCap()) {
				return alCons(nil, alCat("Too many monomorphic instances of constrained generic ", g, " (limit 64)"))
			} else if (sols == nil) {
				return alCons(nil, alCat("Verification target ", g, " has zero checked instances: no impl satisfies its constraints"))
			} else {
				return alCons(true, []any{g, vars, cvars, cs, f, sols})
			}
		}(),
	)
}

// Keep the solutions binding every constrained variable, de-duplicated by their binding key.
// local
func xanT15FullSols(sols any, cvars any, acc any) any {
	if (sols == nil) {
		return reverse(acc)
	} else if (!(alTruthy(xanT15AllBound(cvars, alHead(sols))))) {
		return xanT15FullSols(alTail(sols), cvars, acc)
	} else if alTruthy(xanT15SolMember(xanT15SolKey(alHead(sols), cvars), acc, cvars)) {
		return xanT15FullSols(alTail(sols), cvars, acc)
	} else {
		return xanT15FullSols(alTail(sols), cvars, alCons(alHead(sols), acc))
	}
}

// Binding key of a solution over the constrained variables.
// local
func xanT15SolKey(s any, cvars any) string {
	return xanT15Tkey(xanT15SolTuple(s, cvars))
}

// Bound types of the constrained variables, in order.
// local
func xanT15SolTuple(s any, cvars any) any {
	if (cvars == nil) {
		return nil
	} else {
		return alCons(alGet(s, alHead(cvars)), xanT15SolTuple(s, alTail(cvars)))
	}
}

// True when a solution with this key is already present.
// local
func xanT15SolMember(k string, sols any, cvars any) bool {
	if (sols == nil) {
		return nil
	} else if alEqual(xanT15SolKey(alHead(sols), cvars), k) {
		return true
	} else {
		return xanT15SolMember(k, alTail(sols), cvars)
	}
}

// Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys).
func xanT15ImplName(tn string, tuple any, m string) any {
	return alSym(alCat("__xt15_impl_", xanT9cZenc(tn), "_", xanT15Comps(tuple), "_", xanT9cZenc(m)))
}

// Tuple components joined by `__`.
// local
func xanT15Comps(tuple any) string {
	if (alTail(tuple) == nil) {
		return xanT9cZenc(xanT15Tkey(alHead(tuple)))
	} else {
		return alCat(xanT9cZenc(xanT15Tkey(alHead(tuple))), "__", xanT15Comps(alTail(tuple)))
	}
}

// Name of a generic's instance at a solution tuple.
func xanT15GenInstName(g string, tuple any) any {
	return alSym(alCat(g, "__xt15_", func() any { if (tuple == nil) { return "unit" }; return xanT15Comps(tuple) }()))
}

// Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
// `(trait . tuple)` a parameterized impl may still supply.
// local
func xanT15Wok(e any, ty any) any {
	return []any{true, e, ty, nil}
}

// Failure result of the trait walker.
// local
func xanT15Wbad(msg string, need any) any {
	return []any{nil, msg, nil, need}
}

// Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection.
// local
func xanT15TraitBm(tr any, tuple any) any {
	return xanT15AssocBm(mapKeys(alAt(tr, 2)), tuple, xanT15ZipMap(alAt(tr, 1), tuple, map[any]any{}))
}

// Add `a -> (a t1 ... tn)` for every associated type name.
// local
func xanT15AssocBm(as any, tuple any, bm any) any {
	if (as == nil) {
		return bm
	} else {
		return xanT15AssocBm(alTail(as), tuple, alPut(bm, alHead(as), alCons(alSym(alHead(as)), tuple)))
	}
}

// Normalized type or nil (resolution failures read as unknown, which only weakens inference).
// local
func xanT15NormOrNil(ty any, gt any) any {
	r := xanT15Norm(ty, gt, xanT15Budget())
	if alTruthy(alHead(r)) {
		return alTail(r)
	} else {
		return nil
	}
}

// Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
// expected result type, projection arguments checked last, no unique-impl fallback.
// local
func xanT15ResMethod(tr any, mrec any, atys any, want any, gt any) any {
	tps := alAt(tr, 1)
	ptys := xanT15ParamTys(alAt(mrec, 1), nil)
	m1 := xanT15MatchList(ptys, atys, tps, map[any]any{}, alAt(gt, 6))
	m2 := func() any { if (alTruthy(alHead(m1)) && (!(want == nil)) && (!(alAt(mrec, 2) == nil))) { return xanT15Match(alAt(mrec, 2), want, tps, alTail(m1), alAt(gt, 6)) }; return m1 }()
	if (alHead(m1) == nil) {
		return xanT15Wbad(
			alCat("Type error: arguments of trait method ", alAt(mrec, 0), " do not match its declared types"),
			nil,
		)
	} else if (alHead(m2) == nil) {
		return xanT15Wbad(
			alCat("Type error: result of trait method ", alAt(mrec, 0), " does not match the expected type"),
			nil,
		)
	} else if (!(alTruthy(xanT15AllBound(tps, alTail(m2))))) {
		return xanT15Wbad(
			alCat("Type error: cannot determine type parameter ", xanT15FirstUnbound(tps, alTail(m2)), " of trait ", alAt(tr, 0), " at call to ", alAt(mrec, 0), "; annotate the expected result type"),
			nil,
		)
	} else {
		tuple := xanT15SolTuple(alTail(m2), tps)
		inst := xanT15FindInst(alAt(tr, 0), tuple, gt)
		bm := xanT15TraitBm(tr, tuple)
		if (inst == nil) {
			return xanT15Wbad(
				alCat("Type error: types (", xanT15TupleText(tuple), ") do not implement trait ", alAt(tr, 0)),
				alCons(alAt(tr, 0), tuple),
			)
		} else if (!(alTruthy(xanT15ProjArgsOk(ptys, atys, bm, gt)))) {
			return xanT15Wbad(
				alCat("Type error: an argument of trait method ", alAt(mrec, 0), " does not match its associated type"),
				nil,
			)
		} else {
			return xanT15Wok(
				xanT15ImplName(alAt(tr, 0), tuple, alAt(mrec, 0)),
				xanT15NormOrNil(xanT15Tsubst(alAt(mrec, 2), bm), gt),
			)
		}
	}
}

// First unbound variable.
// local
func xanT15FirstUnbound(vars any, bm any) any {
	if (vars == nil) {
		return "?"
	} else if alHas(bm, alHead(vars)) {
		return xanT15FirstUnbound(alTail(vars), bm)
	} else {
		return alHead(vars)
	}
}

// Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known.
// local
func xanT15ProjArgsOk(ptys any, atys any, bm any, gt any) bool {
	if (!pairp(ptys)) {
		return true
	} else if (alTruthy(xanT15WildP(alHead(atys))) ||
		(xanT15Projs([]any{alHead(ptys)}, alAt(gt, 6), nil) == nil) ||
		(symbolp(alHead(ptys)) && (!(alHas(alAt(gt, 6), alStr(alHead(ptys))))))) {
		return xanT15ProjArgsOk(alTail(ptys), alTail(atys), bm, gt)
	} else {
		n := xanT15NormOrNil(xanT15Tsubst(alHead(ptys), bm), gt)
		return ((!(n == nil)) &&
			alEqual(xanT15Tkey(n), xanT15Tkey(alHead(atys))) &&
			alTruthy(xanT15ProjArgsOk(alTail(ptys), alTail(atys), bm, gt)))
	}
}

// Resolve a call to a constrained generic to one of its instances.
// local
func xanT15ResGen(gr any, atys any, want any, gt any) any {
	f := alAt(gr, 4)
	ptys := xanT15ParamTys(nth(2, f), nil)
	sp := xanT15SplitTail(alTail(alTail(alTail(f))))
	rt := func() any { if (pairp(alHead(sp)) && alTruthy(xanArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
	m1 := xanT15MatchList(ptys, atys, alAt(gr, 1), map[any]any{}, alAt(gt, 6))
	m2 := func() any { if (alTruthy(alHead(m1)) && (!(want == nil)) && (!(rt == nil))) { return xanT15Match(rt, want, alAt(gr, 1), alTail(m1), alAt(gt, 6)) }; return m1 }()
	if (!(alTruthy(alHead(m1)) && alTruthy(alHead(m2)))) {
		return xanT15Wbad(
			alCat("Type error: arguments of ", alAt(gr, 0), " do not match its declared types"),
			nil,
		)
	} else if (!(alTruthy(xanT15AllBound(alAt(gr, 2), alTail(m2))))) {
		return xanT15Wbad(
			alCat("Type error: cannot determine type parameter ", xanT15FirstUnbound(alAt(gr, 2), alTail(m2)), " of ", alAt(gr, 0), " at this call; annotate the expected result type"),
			nil,
		)
	} else {
		tuple := xanT15SolTuple(alTail(m2), alAt(gr, 2))
		sol := xanT15FindSol(alAt(gr, 5), xanT15Tkey(tuple), alAt(gr, 2))
		if (sol == nil) {
			return xanT15Wbad(xanT15GenMiss(gr, alTail(m2), gt), nil)
		} else {
			return xanT15Wok(
				xanT15GenInstName(alAt(gr, 0), tuple),
				xanT15NormOrNil(xanT15Tsubst(rt, alTail(m2)), gt),
			)
		}
	}
}

// Solution with a given binding key.
// local
func xanT15FindSol(sols any, k string, cvars any) any {
	if (sols == nil) {
		return nil
	} else if alEqual(xanT15SolKey(alHead(sols), cvars), k) {
		return alHead(sols)
	} else {
		return xanT15FindSol(alTail(sols), k, cvars)
	}
}

// Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one.
// local
func xanT15GenMiss(gr any, bm any, gt any) string {
	eqc := xanT15FailingEq(alAt(gr, 3), bm, gt)
	if (eqc == nil) {
		return alCat("Type error: types (", xanT15TupleText(xanT15SolTuple(bm, alAt(gr, 2))), ") do not satisfy the constraints of ", alAt(gr, 0))
	} else {
		return alCat("Type error: ", formatSexp(xanT15Tsubst(alHead(alTail(eqc)), bm)), " is ", func() any {
			n := xanT15NormOrNil(xanT15Tsubst(alHead(alTail(eqc)), bm), gt)
			if (n == nil) {
				return "unresolved"
			} else {
				return xanT15Tkey(n)
			}
		}(), ", but ", alAt(gr, 0), " requires ", xanT15Tkey(nth(2, eqc)))
	}
}

// First equality constraint that fails under a binding.
// local
func xanT15FailingEq(cs any, bm any, gt any) any {
	if (cs == nil) {
		return nil
	} else if (alEq(alHead(alHead(cs)), alSym("=")) &&
		(!(alTruthy(xanT15EqHolds(alHead(alTail(alHead(cs))), nth(2, alHead(cs)), bm, gt))))) {
		return alHead(cs)
	} else {
		return xanT15FailingEq(alTail(cs), bm, gt)
	}
}

// Type of a builtin call from the verifier's own operator tables (nil when unknown).
// local
func xanT15BuiltinTy(hd any, atys any) any {
	s := stringDowncase(alStr(hd))
	if alTruthy(xanT9cBoolOpP(s)) {
		return alSym("bool")
	} else if alTruthy(xanT9cIntOpP(s)) {
		return alSym("i64")
	} else if alTruthy(xanT9cStrOpP(s)) {
		return alSym("str")
	} else if (alTruthy(xanT9cRingOpP(s)) && pairp(atys) && alTruthy(xanT15AllTy(atys, alSym("i64")))) {
		return alSym("i64")
	} else if (alEqual(s, "car") && pairp(atys)) {
		return xanT9cCarTy(alHead(atys))
	} else if (alEqual(s, "cdr") && pairp(atys)) {
		return xanT9cCdrTy(alHead(atys))
	} else if (alEqual(s, "cons") &&
		(xanProperListLen(atys) == 2) &&
		(!(alHead(atys) == nil)) &&
		(!(alHead(alTail(atys)) == nil))) {
		if (pairp(alHead(alTail(atys))) &&
			alEq(alHead(alHead(alTail(atys))), alSym("list")) &&
			alEqual(xanT15Tkey(alHead(alTail(alHead(alTail(atys))))), xanT15Tkey(alHead(atys)))) {
			return alHead(alTail(atys))
		} else {
			return []any{alSym("pair"), alHead(atys), alHead(alTail(atys))}
		}
	} else if (alEqual(s, "list") &&
		pairp(atys) &&
		(!(alHead(atys) == nil)) &&
		alTruthy(xanT15AllTy(atys, alHead(atys)))) {
		return []any{alSym("list"), alHead(atys)}
	} else {
		return nil
	}
}

// True when every type of a list has the key of `ty`.
// local
func xanT15AllTy(tys any, ty any) bool {
	if (tys == nil) {
		return true
	} else if ((!(alHead(tys) == nil)) && alEqual(xanT15Tkey(alHead(tys)), xanT15Tkey(ty))) {
		return xanT15AllTy(alTail(tys), ty)
	} else {
		return nil
	}
}

// Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`.
// local
func xanT15TwArgs(xs any, wants any, env any, gt any, acc any, tacc any) any {
	if (!pairp(xs)) {
		return []any{true, reverse(acc), reverse(tacc), nil}
	} else {
		r := xanT15Tw(
			alHead(xs),
			env,
			func() any { if pairp(wants) { return alHead(wants) }; return nil }(),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15TwArgs(
				alTail(xs),
				func() any { if pairp(wants) { return alTail(wants) }; return nil }(),
				env,
				gt,
				alCons(alAt(r, 1), acc),
				alCons(alAt(r, 2), tacc),
			)
		}
	}
}

// Expected types for a call's arguments: the declared parameter types that mention no type variable.
// local
func xanT15ClosedWants(ptys any, vars any, assocs any) any {
	if (!pairp(ptys)) {
		return nil
	} else if ((alHead(ptys) == nil) ||
		(!(xanT15VarsIn([]any{alHead(ptys)}, vars, nil) == nil)) ||
		(!(xanT15Projs([]any{alHead(ptys)}, assocs, nil) == nil))) {
		return alCons(nil, xanT15ClosedWants(alTail(ptys), vars, assocs))
	} else {
		return alCons(alHead(ptys), xanT15ClosedWants(alTail(ptys), vars, assocs))
	}
}

// Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
// and the expected type `want`) into its monomorphic instance, threading local types through binders.
func xanT15Tw(e any, env any, want any, gt any) any {
	if numberp(e) {
		return xanT15Wok(
			e,
			func() any { if alTruthy(xanBigintLitP(e)) { return alSym("int") }; return alSym("i64") }(),
		)
	} else if stringp(e) {
		return xanT15Wok(e, alSym("str"))
	} else if alEq(e, true) {
		return xanT15Wok(e, alSym("bool"))
	} else if symbolp(e) {
		return xanT15Wok(
			e,
			func() any { if ((!(e == nil)) && alHas(env, e) && (!(alEq(alGet(env, e), alSym("none"))))) { return alGet(env, e) }; return nil }(),
		)
	} else if (!(pairp(e) && alTruthy(xanProperListP(e)))) {
		return xanT15Wok(e, nil)
	} else if alEq(alHead(e), alSym("quote")) {
		return xanT15Wok(
			e,
			func() any { if (pairp(alTail(e)) && symbolp(alHead(alTail(e)))) { return alSym("sym") }; return nil }(),
		)
	} else if (!symbolp(alHead(e))) {
		r := xanT15TwArgs(e, nil, env, gt, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Wok(alAt(r, 1), nil)
		}
	} else if alHas(env, alHead(e)) {
		return xanT15TwPlain(e, env, gt)
	} else if alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*"), alSym("par-let")})) {
		return xanT15TwLet(e, env, want, gt)
	} else if alTruthy(member(alHead(e), []any{alSym("bind"), alSym("mv-let"), alSym("match"), alSym("case")})) {
		return xanT15TwScoped(e, env, gt)
	} else if alEq(alHead(e), alSym("lambda")) {
		return xanT15TwLambda(e, env, gt)
	} else if alTruthy(member(alHead(e), []any{alSym("if"), alSym("progn"), alSym("when"), alSym("unless")})) {
		return xanT15TwCtl(e, env, want, gt)
	} else if alEq(alHead(e), alSym("cond")) {
		return xanT15TwCond(e, env, want, gt)
	} else {
		return xanT15TwCall(e, env, want, gt)
	}
}

// `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
// binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
// local
func xanT15TwScoped(e any, env any, gt any) any {
	if (!(pairp(alTail(e)) && pairp(alTail(alTail(e))))) {
		return xanT15TwPlain(e, env, gt)
	} else {
		bindP := member(alHead(e), []any{alSym("bind"), alSym("mv-let")})
		pr := xanT15Tw(
			func() any { if alTruthy(bindP) { return nth(2, e) }; return alHead(alTail(e)) }(),
			env,
			nil,
			gt,
		)
		if (alAt(pr, 0) == nil) {
			return pr
		} else if alTruthy(bindP) {
			r := xanT15TwTails(
				alTail(alTail(alTail(e))),
				xanT15EnvNone(xanT15PatSyms(alHead(alTail(e)), nil), env),
				nil,
				gt,
				nil,
				nil,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15Wok(alCons(alHead(e), alCons(alHead(alTail(e)), alCons(alAt(pr, 1), alAt(r, 1)))), nil)
			}
		} else {
			r := xanT15TwArms(alTail(alTail(e)), env, alEq(alHead(e), alSym("match")), gt, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15Wok(alCons(alHead(e), alCons(alAt(pr, 1), alAt(r, 1))), nil)
			}
		}
	}
}

// Clauses of `match` / `case` for the trait walker.
// local
func xanT15TwArms(cls any, env any, pat bool, gt any, acc any) any {
	if (!pairp(cls)) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)))) {
			return []any{nil, "Trait error: malformed match or case clause"}
		} else {
			r := xanT15TwTails(
				alTail(cl),
				func() any { if alTruthy(pat) { return xanT15EnvNone(xanT15PatSyms(alHead(cl), nil), env) }; return env }(),
				nil,
				gt,
				nil,
				nil,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15TwArms(alTail(cls), env, pat, gt, alCons(alCons(alHead(cl), alAt(r, 1)), acc))
			}
		}
	}
}

// A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables.
// local
func xanT15TwPlain(e any, env any, gt any) any {
	r := xanT15TwArgs(alTail(e), nil, env, gt, nil, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xanT15Wok(
			alCons(alHead(e), alAt(r, 1)),
			func() any { if alHas(env, alHead(e)) { return nil }; return xanT15BuiltinTy(alHead(e), alAt(r, 2)) }(),
		)
	}
}

// Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else.
// local
func xanT15TwCall(e any, env any, want any, gt any) any {
	h := stringDowncase(alStr(alHead(e)))
	if alHas(alAt(gt, 1), h) {
		tr := alGet(alAt(gt, 0), alGet(alAt(gt, 1), h))
		mrec := xanT15FindMrec(alAt(tr, 3), h)
		r := xanT15TwArgs(
			alTail(e),
			xanT15ClosedWants(xanT15ParamTys(alAt(mrec, 1), nil), alAt(tr, 1), alAt(gt, 6)),
			env,
			gt,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			rr := xanT15ResMethod(tr, mrec, alAt(r, 2), want, gt)
			if (alAt(rr, 0) == nil) {
				return rr
			} else {
				return xanT15Wok(alCons(alAt(rr, 1), alAt(r, 1)), alAt(rr, 2))
			}
		}
	} else if alHas(alAt(gt, 4), h) {
		gr := alGet(alAt(gt, 4), h)
		r := xanT15TwArgs(
			alTail(e),
			xanT15ClosedWants(xanT15ParamTys(nth(2, alAt(gr, 4)), nil), alAt(gr, 1), alAt(gt, 6)),
			env,
			gt,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			rr := xanT15ResGen(gr, alAt(r, 2), want, gt)
			if (alAt(rr, 0) == nil) {
				return rr
			} else {
				return xanT15Wok(alCons(alAt(rr, 1), alAt(r, 1)), alAt(rr, 2))
			}
		}
	} else if alHas(alAt(gt, 7), h) {
		sig := alGet(alAt(gt, 7), h)
		r := xanT15TwArgs(
			alTail(e),
			xanT15ClosedWants(alHead(alTail(sig)), alHead(sig), alAt(gt, 6)),
			env,
			gt,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Wok(
				alCons(alHead(e), alAt(r, 1)),
				func() any { if ((!(nth(2, sig) == nil)) && (xanT15VarsIn([]any{nth(2, sig)}, alHead(sig), nil) == nil)) { return nth(2, sig) }; return nil }(),
			)
		}
	} else {
		return xanT15TwPlain(e, env, gt)
	}
}

// Method record by name.
// local
func xanT15FindMrec(ms any, h string) any {
	if (ms == nil) {
		return nil
	} else if alEqual(alAt(alHead(ms), 0), h) {
		return alHead(ms)
	} else {
		return xanT15FindMrec(alTail(ms), h)
	}
}

// let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one.
// local
func xanT15TwLet(e any, env any, want any, gt any) any {
	if (!(pairp(alTail(e)) && alTruthy(xanProperListP(alHead(alTail(e)))))) {
		return xanT15TwPlain(e, env, gt)
	} else {
		br := xanT15TwBinds(alHead(alTail(e)), env, alEq(alHead(e), alSym("let*")), env, gt, nil)
		if (alAt(br, 0) == nil) {
			return br
		} else {
			r := xanT15TwTails(alTail(alTail(e)), alAt(br, 2), want, gt, nil, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15Wok(alCons(alHead(e), alCons(alAt(br, 1), alAt(r, 1))), alAt(r, 2))
			}
		}
	}
}

// Rewrite bindings; returns `(vec ok binds env need)`.
// local
func xanT15TwBinds(bs any, env any, seq bool, outer any, gt any, acc any) any {
	if (!pairp(bs)) {
		return []any{true, reverse(acc), env, nil}
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil))) {
			return xanT15TwBinds(alTail(bs), env, seq, outer, gt, alCons(b, acc))
		} else {
			typed := pairp(alHead(b))
			nm := func() any { if alTruthy(typed) { return alHead(alHead(b)) }; return alHead(b) }()
			ty := func() any { if alTruthy(typed) { return alHead(alTail(alHead(b))) }; return nil }()
			r := xanT15Tw(
				alHead(alTail(b)),
				func() any { if alTruthy(seq) { return env }; return outer }(),
				ty,
				gt,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15TwBinds(
					alTail(bs),
					func() any {
						if symbolp(nm) {
							return alPut(env, nm, func() any {
								if alTruthy(typed) {
									return ty
								} else if (alAt(r, 2) == nil) {
									return alSym("none")
								} else {
									return alAt(r, 2)
								}
							}())
						} else {
							return env
						}
					}(),
					seq,
					outer,
					gt,
					alCons([]any{alHead(b), alAt(r, 1)}, acc),
				)
			}
		}
	}
}

// Body forms; the last (or every branch of an `if`) is a tail that inherits the expected type.
// local
func xanT15TwTails(xs any, env any, want any, gt any, acc any, ty any) any {
	if (!pairp(xs)) {
		return []any{true, reverse(acc), ty, nil}
	} else {
		r := xanT15Tw(
			alHead(xs),
			env,
			func() any { if (alTail(xs) == nil) { return want }; return nil }(),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15TwTails(alTail(xs), env, want, gt, alCons(alAt(r, 1), acc), alAt(r, 2))
		}
	}
}

// if / progn / when / unless.
// local
func xanT15TwCtl(e any, env any, want any, gt any) any {
	if alEq(alHead(e), alSym("progn")) {
		r := xanT15TwTails(alTail(e), env, want, gt, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Wok(alCons(alSym("progn"), alAt(r, 1)), alAt(r, 2))
		}
	} else if (!pairp(alTail(e))) {
		return xanT15Wok(e, nil)
	} else {
		c := xanT15Tw(alHead(alTail(e)), env, nil, gt)
		if (alAt(c, 0) == nil) {
			return c
		} else {
			r := xanT15TwBranches(alTail(alTail(e)), env, want, gt, nil, nil, alEq(alHead(e), alSym("if")))
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15Wok(alCons(alHead(e), alCons(alAt(c, 1), alAt(r, 1))), alAt(r, 2))
			}
		}
	}
}

// Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`.
// local
func xanT15TwBranches(xs any, env any, want any, gt any, acc any, tys any, all bool) any {
	if (!pairp(xs)) {
		return []any{
			true,
			reverse(acc),
			func() any {
				if (alTruthy(all) && pairp(tys) && alTruthy(xanT15AllTy(tys, alHead(tys)))) {
					return alHead(tys)
				} else if alTruthy(all) {
					return nil
				} else if pairp(tys) {
					return alHead(tys)
				} else {
					return nil
				}
			}(),
			nil,
		}
	} else {
		r := xanT15Tw(
			alHead(xs),
			env,
			func() any { if (alTruthy(all) || (alTail(xs) == nil)) { return want }; return nil }(),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15TwBranches(
				alTail(xs),
				env,
				want,
				gt,
				alCons(alAt(r, 1), acc),
				alCons(alAt(r, 2), tys),
				all,
			)
		}
	}
}

// cond.
// local
func xanT15TwCond(e any, env any, want any, gt any) any {
	r := xanT15TwCls(alTail(e), env, want, gt, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xanT15Wok(alCons(alSym("cond"), alAt(r, 1)), nil)
	}
}

// Loop of xan-t15-tw-cond.
// local
func xanT15TwCls(cls any, env any, want any, gt any, acc any) any {
	if (!pairp(cls)) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)))) {
			return xanT15TwCls(alTail(cls), env, want, gt, alCons(cl, acc))
		} else {
			r := xanT15TwArgs(cl, alCons(nil, xanT15LastWant(alTail(cl), want)), env, gt, nil, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT15TwCls(alTail(cls), env, want, gt, alCons(alAt(r, 1), acc))
			}
		}
	}
}

// Expected types for a clause body: only its last form inherits.
// local
func xanT15LastWant(xs any, want any) any {
	if (!pairp(xs)) {
		return nil
	} else if (alTail(xs) == nil) {
		return []any{want}
	} else {
		return alCons(nil, xanT15LastWant(alTail(xs), want))
	}
}

// Bind typed parameters to their types and shadow untyped ones.
// local
func xanT15ParamEnv(ps any, env any) any {
	if (!pairp(ps)) {
		return env
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		return xanT15ParamEnv(alTail(ps), alPut(env, alHead(ps), alSym("none")))
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && pairp(alTail(alHead(ps)))) {
		return xanT15ParamEnv(alTail(ps), alPut(env, alHead(alHead(ps)), alHead(alTail(alHead(ps)))))
	} else {
		return xanT15ParamEnv(alTail(ps), env)
	}
}

// lambda.
// local
func xanT15TwLambda(e any, env any, gt any) any {
	if (!(pairp(alTail(e)) && alTruthy(xanProperListP(alHead(alTail(e)))))) {
		return xanT15TwPlain(e, env, gt)
	} else {
		hasRet := alAnd(
			pairp(alTail(alTail(e))),
			func() any {
				return alAnd(xanArrowSymP(nth(2, e)), func() any { return pairp(alTail(alTail(alTail(e)))) })
			},
		)
		head := func() any { if alTruthy(hasRet) { return []any{alSym("lambda"), alHead(alTail(e)), nth(2, e), nth(3, e)} }; return []any{alSym("lambda"), alHead(alTail(e))} }()
		body := func() any { if alTruthy(hasRet) { return alTail(alTail(alTail(alTail(e)))) }; return alTail(alTail(e)) }()
		r := xanT15TwTails(
			body,
			xanT15ParamEnv(alHead(alTail(e)), env),
			func() any { if alTruthy(hasRet) { return nth(3, e) }; return nil }(),
			gt,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Wok(xanAppendFast(head, alAt(r, 1)), nil)
		}
	}
}

// Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation.
func xanT15TwDef(d any, gt any) any {
	if (!(alTruthy(xanProperListP(d)) &&
		(xanProperListLen(d) >= 4) &&
		alTruthy(xanProperListP(nth(2, d))))) {
		return xanT15Wok(d, nil)
	} else {
		sp := xanT15SplitTail(alTail(alTail(alTail(d))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xanArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
		env := xanT15ParamEnv(nth(2, d), map[any]any{})
		r := xanT15TwTails(alTail(sp), env, rt, gt, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Wok(
				xanAppendFast(
					[]any{alHead(d), alHead(alTail(d)), nth(2, d)},
					xanAppendFast(alHead(sp), alAt(r, 1)),
				),
				nil,
			)
		}
	}
}

// Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects.
// local
func xanT15NormDef(d any, gt any) any {
	return xanT15MapAnnots(
		d,
		func(ty any) any {
			r := xanT15Norm(ty, gt, xanT15Budget())
			if alTruthy(alHead(r)) {
				return alTail(r)
			} else {
				return alSym("__xan_unresolved")
			}
		},
	)
}

// Finish an emitted def: normalize, reject unresolved projections, rewrite its calls.
// local
func xanT15FinishDef(d any, gt any) any {
	nd := xanT15NormDef(d, gt)
	if (!(xanT15FindSym([]any{nd}, "__xan_unresolved") == nil)) {
		return xanT15Wbad(
			alCat("Unmodelled associated type binding: unresolved projection in ", formatSexp(alHead(alTail(d)))),
			nil,
		)
	} else {
		return xanT15TwDef(nd, gt)
	}
}

// Emit every method of one instance as a monomorphic def.
// local
func xanT15EmitInst(inst any, gt any, acc any) any {
	tr := alGet(alAt(gt, 0), alAt(inst, 0))
	return xanT15EmitMethods(alAt(tr, 3), tr, inst, gt, acc)
}

// Loop of xan-t15-emit-inst over the trait's methods (impl definitions first, then defaults).
// local
func xanT15EmitMethods(ms any, tr any, inst any, gt any, acc any) any {
	if (ms == nil) {
		return []any{true, acc, nil, nil}
	} else {
		m := alHead(ms)
		own := alMapGetOr(alAt(inst, 2), alAt(m, 0), nil)
		bm := xanT15BindAssocs(
			mapKeys(alAt(tr, 2)),
			inst,
			func() any { if (own == nil) { return xanT15ZipMap(alAt(tr, 1), alAt(inst, 1), map[any]any{}) }; return map[any]any{} }(),
		)
		d := xanT15SubstDef(func() any { if (own == nil) { return alAt(m, 4) }; return own }(), bm)
		r := xanT15FinishDef(
			alCons(alHead(d), alCons(xanT15ImplName(alAt(tr, 0), alAt(inst, 1), alAt(m, 0)), alTail(alTail(d)))),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15EmitMethods(alTail(ms), tr, inst, gt, alCons(alAt(r, 1), acc))
		}
	}
}

// Map each bare associated type name to the instance's binding.
// local
func xanT15BindAssocs(as any, inst any, bm any) any {
	if (as == nil) {
		return bm
	} else {
		return xanT15BindAssocs(
			alTail(as),
			inst,
			alPut(bm, alHead(as), alMapGetOr(alAt(inst, 3), alHead(as), nil)),
		)
	}
}

// Emit every instance of one constrained generic.
// local
func xanT15EmitGen(gr any, sols any, gt any, acc any) any {
	if (sols == nil) {
		return []any{true, acc, nil, nil}
	} else {
		f := alAt(gr, 4)
		tuple := xanT15SolTuple(alHead(sols), alAt(gr, 2))
		free := xanT15FreeVars(alAt(gr, 1), alAt(gr, 2))
		nm := xanT15GenInstName(alAt(gr, 0), tuple)
		d := xanT15SubstDef(f, alHead(sols))
		r := xanT15FinishDef(
			alCons(alHead(d), alCons(func() any { if (free == nil) { return nm }; return alCons(nm, xanT15Syms(free)) }(), alTail(alTail(d)))),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15EmitGen(gr, alTail(sols), gt, alCons(alAt(r, 1), acc))
		}
	}
}

// Header variables no constraint binds (they stay ordinary type parameters of every instance).
// local
func xanT15FreeVars(vars any, cvars any) any {
	if (vars == nil) {
		return nil
	} else if alTruthy(member(alHead(vars), cvars)) {
		return xanT15FreeVars(alTail(vars), cvars)
	} else {
		return alCons(alHead(vars), xanT15FreeVars(alTail(vars), cvars))
	}
}

// True for an impl form of a Wave-T15 trait (either shape).
// local
func xanT15T15ImplP(f any, gt any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("impl")) &&
		alTruthy(xanProperListP(f)) &&
		(xanProperListLen(f) >= 2) &&
		alTruthy(func() any {
			h := func() any { if alTruthy(xanT15PimplP(f)) { return nth(2, f) }; return alHead(alTail(f)) }()
			return (pairp(h) && symbolp(alHead(h)) && alHas(alAt(gt, 0), stringDowncase(alStr(alHead(h)))))
		}()))
}

// Rewrite one program form for emission: Wave-T15 declarations vanish (their instances are emitted separately),
// legacy `:where` headers become Wave-T9C shorthand, and every def body is rewritten.
// local
func xanT15EmitForm(f any, gt any) any {
	if (!pairp(f)) {
		return xanT15Wok([]any{f}, nil)
	} else if alTruthy(xanT15TraitP(f)) {
		return xanT15Wok(nil, nil)
	} else if alTruthy(xanT15T15ImplP(f, gt)) {
		return xanT15Wok(nil, nil)
	} else if (alTruthy(xanDefHeadP(alHead(f))) &&
		pairp(alTail(f)) &&
		pairp(alHead(alTail(f))) &&
		alHas(alAt(gt, 4), stringDowncase(alStr(alHead(alHead(alTail(f))))))) {
		return xanT15Wok(nil, nil)
	} else if (alTruthy(xanDefHeadP(alHead(f))) &&
		pairp(alTail(f)) &&
		alTruthy(xanT15WhereHdrP(alHead(alTail(f))))) {
		sw := xanT15SplitWhere(alTail(alHead(alTail(f))), nil)
		r := xanT15TwDef(
			alCons(alHead(f), alCons(xanT15ToShorthand(alHead(alTail(f)), alTail(sw)), alTail(alTail(f)))),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Wok([]any{alAt(r, 1)}, nil)
		}
	} else if alTruthy(xanDefHeadP(alHead(f))) {
		r := xanT15TwDef(f, gt)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Wok([]any{alAt(r, 1)}, nil)
		}
	} else if (alTruthy(member(alHead(f), []any{alSym("impl"), alSym("trait")})) &&
		alTruthy(xanProperListP(f))) {
		r := xanT15TwMembers(alTail(f), gt, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15Wok([]any{alCons(alHead(f), alAt(r, 1))}, nil)
		}
	} else {
		return xanT15Wok([]any{f}, nil)
	}
}

// Rewrite the defs among legacy impl and trait members.
// local
func xanT15TwMembers(ms any, gt any, acc any) any {
	if (!pairp(ms)) {
		return []any{true, reverse(acc), nil, nil}
	} else if (pairp(alHead(ms)) && alTruthy(xanDefHeadP(alHead(alHead(ms))))) {
		r := xanT15TwDef(alHead(ms), gt)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15TwMembers(alTail(ms), gt, alCons(alAt(r, 1), acc))
		}
	} else {
		return xanT15TwMembers(alTail(ms), gt, alCons(alHead(ms), acc))
	}
}

// Emit a whole program for one instance universe.
// local
func xanT15EmitAll(forms any, gt any, acc any) any {
	if (forms == nil) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		r := xanT15EmitForm(alHead(forms), gt)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15EmitAll(alTail(forms), gt, xanRevAppend(alAt(r, 1), acc))
		}
	}
}

// Emit every Wave-T15 instance method and generic instance.
// local
func xanT15EmitGenerated(gt any) any {
	r := xanT15EmitInstsOf(mapKeys(alAt(gt, 2)), gt, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xanT15EmitGensOf(mapKeys(alAt(gt, 4)), gt, alAt(r, 1))
	}
}

// Instances of every trait.
// local
func xanT15EmitInstsOf(tns any, gt any, acc any) any {
	if (tns == nil) {
		return []any{true, acc, nil, nil}
	} else {
		r := xanT15EmitInstList(alGet(alAt(gt, 2), alHead(tns)), gt, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15EmitInstsOf(alTail(tns), gt, alAt(r, 1))
		}
	}
}

// Instances of one trait.
// local
func xanT15EmitInstList(is any, gt any, acc any) any {
	if (is == nil) {
		return []any{true, acc, nil, nil}
	} else {
		r := xanT15EmitInst(alHead(is), gt, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15EmitInstList(alTail(is), gt, alAt(r, 1))
		}
	}
}

// Instances of every generic.
// local
func xanT15EmitGensOf(gns any, gt any, acc any) any {
	if (gns == nil) {
		return []any{true, acc, nil, nil}
	} else {
		gr := alGet(alAt(gt, 4), alHead(gns))
		r := xanT15EmitGen(gr, alAt(gr, 5), gt, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT15EmitGensOf(alTail(gns), gt, alAt(r, 1))
		}
	}
}

// Collect every Wave-T15 trait.
// local
func xanT15CollectTraits(forms any, gt any) any {
	if (forms == nil) {
		return alCons(true, gt)
	} else if alTruthy(xanT15TraitP(alHead(forms))) {
		return xanLetOk((g2(xanT15AddTrait(alHead(forms), gt)))(), xanT15CollectTraits(alTail(forms), g2))
	} else {
		return xanT15CollectTraits(alTail(forms), gt)
	}
}

// Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls.
// local
func xanT15CollectLegacy(forms any, gt any) any {
	if (forms == nil) {
		return gt
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("impl")) &&
		alTruthy(xanProperListP(alHead(forms))) &&
		(xanProperListLen(alHead(forms)) >= 2) &&
		(!(alTruthy(xanT15T15ImplP(alHead(forms), gt))))) {
		f := alHead(forms)
		pi := xanT15PimplP(f)
		h := func() any { if alTruthy(pi) { return nth(2, f) }; return alHead(alTail(f)) }()
		if (pairp(h) && symbolp(alHead(h)) && pairp(alTail(h))) {
			tn := stringDowncase(alStr(alHead(h)))
			k := func() any { if (alTruthy(pi) && pairp(alHead(alTail(h)))) { return alCat("ctor:", stringDowncase(alStr(alHead(alHead(alTail(h)))))) }; return xanT15Tkey(alHead(alTail(h))) }()
			return xanT15CollectLegacy(
				alTail(forms),
				xanT15Gt(
					alAt(gt, 0),
					alAt(gt, 1),
					alAt(gt, 2),
					alAt(gt, 3),
					alAt(gt, 4),
					alPut(alAt(gt, 5), tn, alCons(k, alMapGetOr(alAt(gt, 5), tn, nil))),
					alAt(gt, 6),
					alAt(gt, 7),
				),
			)
		} else {
			return xanT15CollectLegacy(alTail(forms), gt)
		}
	} else {
		return xanT15CollectLegacy(alTail(forms), gt)
	}
}

// Collect every impl of a Wave-T15 trait.
// local
func xanT15CollectImpls(forms any, gt any) any {
	if (forms == nil) {
		return alCons(true, gt)
	} else if alTruthy(xanT15T15ImplP(alHead(forms), gt)) {
		return xanLetOk(
			(g2(func() any { if alTruthy(xanT15PimplP(alHead(forms))) { return xanT15AddPimpl(alHead(forms), gt) }; return xanT15AddCimpl(alHead(forms), gt) }()))(),
			xanT15CollectImpls(alTail(forms), g2),
		)
	} else {
		return xanT15CollectImpls(alTail(forms), gt)
	}
}

// Signatures of plain (unconstrained) defs: `(tvars param-types ret)`.
// local
func xanT15CollectPsigs(forms any, gt any, sigs any) any {
	if (forms == nil) {
		return sigs
	} else if (pairp(alHead(forms)) &&
		alTruthy(xanDefHeadP(alHead(alHead(forms)))) &&
		(xanProperListLen(alHead(forms)) >= 4) &&
		alTruthy(xanProperListP(nth(2, alHead(forms)))) &&
		(!(alTruthy(xanT15GenP(alHead(alTail(alHead(forms))), gt))))) {
		f := alHead(forms)
		hdr := alHead(alTail(f))
		nm := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
		sp := xanT15SplitTail(alTail(alTail(alTail(f))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xanArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
		return xanT15CollectPsigs(
			alTail(forms),
			gt,
			func() any {
				if symbolp(nm) {
					return alPut(sigs, stringDowncase(alStr(nm)), []any{
						func() any { if pairp(hdr) { return alHead(xanT15PreVars(alTail(hdr), nil, nil)) }; return nil }(),
						xanT15ParamTys(nth(2, f), nil),
						rt,
					})
				} else {
					return sigs
				}
			}(),
		)
	} else {
		return xanT15CollectPsigs(alTail(forms), gt, sigs)
	}
}

// Parse every Wave-T15 constrained generic (solutions over the current instance universe).
// local
func xanT15CollectGens(forms any, gt any, gens any) any {
	if (forms == nil) {
		return alCons(true, gens)
	} else if (pairp(alHead(forms)) &&
		alTruthy(xanDefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		pairp(alHead(alTail(alHead(forms)))) &&
		alTruthy(xanT15GenP(alHead(alTail(alHead(forms))), gt)) &&
		alTruthy(func() any {
			sw := xanT15SplitWhere(alTail(alHead(alTail(alHead(forms)))), nil)
			return (!(pairp(alTail(sw)) &&
				alTruthy(xanT15LegacyOnlyP(alTail(sw), alHead(xanT15PreVars(alHead(sw), nil, nil)), gt)) &&
				alTruthy(xanT15LegacyOnlyP(
					alTail(xanT15PreVars(alHead(sw), nil, nil)),
					alHead(xanT15PreVars(alHead(sw), nil, nil)),
					gt,
				)) &&
				(xanT15Projs(alTail(alHead(forms)), alAt(gt, 6), nil) == nil)))
		}())) {
		return xanLetOk(
			(gr(xanT15ParseGen(alHead(forms), gt)))(),
			xanT15CollectGens(alTail(forms), gt, alPut(gens, alAt(gr, 0), gr)),
		)
	} else {
		return xanT15CollectGens(alTail(forms), gt, gens)
	}
}

// Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls.
// local
func xanT15Demand(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		alTruthy(xanDefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		symbolp(alHead(alTail(alHead(forms)))) &&
		(xanProperListLen(alHead(forms)) >= 4)) {
		d := alHead(forms)
		sp := xanT15SplitTail(alTail(alTail(alTail(d))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xanArrowSymP(alHead(alHead(sp))))) { return []any{alHead(alTail(alHead(sp)))} }; return nil }()
		return xanT15Demand(
			alTail(forms),
			xanT15Subterms(
				xanAppendFast(
					xanT15ParamTys(nth(2, d), nil),
					xanAppendFast(rt, xanT15BodyAnnots(alTail(sp), nil)),
				),
				acc,
			),
		)
	} else {
		return xanT15Demand(alTail(forms), acc)
	}
}

// Types annotated on let binders and lambda parameters inside body forms.
// local
func xanT15BodyAnnots(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!(pairp(alHead(stk)) && alTruthy(xanProperListP(alHead(stk))))) {
		return xanT15BodyAnnots(alTail(stk), acc)
	} else if alEq(alHead(alHead(stk)), alSym("quote")) {
		return xanT15BodyAnnots(alTail(stk), acc)
	} else if (alTruthy(member(alHead(alHead(stk)), []any{alSym("let"), alSym("let*")})) &&
		pairp(alTail(alHead(stk)))) {
		return xanT15BodyAnnots(
			xanAppendFast(alTail(alTail(alHead(stk))), alTail(stk)),
			xanT15BinderTys(alHead(alTail(alHead(stk))), acc),
		)
	} else if (alEq(alHead(alHead(stk)), alSym("lambda")) && pairp(alTail(alHead(stk)))) {
		return xanT15BodyAnnots(
			xanAppendFast(alTail(alTail(alHead(stk))), alTail(stk)),
			xanAppendFast(xanT15ParamTys(alHead(alTail(alHead(stk))), nil), acc),
		)
	} else {
		return xanT15BodyAnnots(xanAppendFast(alTail(alHead(stk)), alTail(stk)), acc)
	}
}

// Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting).
// local
func xanT15BinderTys(bs any, acc any) any {
	if (!pairp(bs)) {
		return acc
	} else if (pairp(alHead(bs)) && pairp(alHead(alHead(bs))) && pairp(alTail(alHead(alHead(bs))))) {
		return xanT15BinderTys(alTail(bs), alCons(alHead(alTail(alHead(alHead(bs)))), acc))
	} else {
		return xanT15BinderTys(alTail(bs), acc)
	}
}

// Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key.
// local
func xanT15Subterms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (pairp(alHead(stk)) && alTruthy(xanProperListP(alHead(stk))) && symbolp(alHead(alHead(stk)))) {
		return xanT15Subterms(xanAppendFast(alTail(alHead(stk)), alTail(stk)), xanT15AddTy(alHead(stk), acc))
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil)) && (!alTruthy(xanT15KwP(alHead(stk))))) {
		return xanT15Subterms(alTail(stk), xanT15AddTy(alHead(stk), acc))
	} else {
		return xanT15Subterms(alTail(stk), acc)
	}
}

// Add a type to a key-deduplicated list.
// local
func xanT15AddTy(ty any, acc any) any {
	if alTruthy(xanT15TyMember(xanT15Tkey(ty), acc)) {
		return acc
	} else {
		return alCons(ty, acc)
	}
}

// True when a type with this key is present.
// local
func xanT15TyMember(k string, tys any) bool {
	if (tys == nil) {
		return nil
	} else if alEqual(xanT15Tkey(alHead(tys)), k) {
		return true
	} else {
		return xanT15TyMember(k, alTail(tys))
	}
}

// Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types.
// local
func xanT15PimplCands(pats any, vars any, dem any) any {
	if (pats == nil) {
		return []any{nil}
	} else {
		rest := xanT15PimplCands(alTail(pats), vars, dem)
		here := xanT15PosCands(alHead(pats), vars, dem, nil)
		return xanT15Cross(here, rest, nil)
	}
}

// Demanded types matching one pattern position.
// local
func xanT15PosCands(p any, vars any, dem any, acc any) any {
	if (dem == nil) {
		return acc
	} else if alTruthy(alHead(xanT15Match(p, alHead(dem), vars, map[any]any{}, map[any]any{}))) {
		return xanT15PosCands(p, vars, alTail(dem), alCons(alHead(dem), acc))
	} else {
		return xanT15PosCands(p, vars, alTail(dem), acc)
	}
}

// Cartesian product step, capped.
// local
func xanT15Cross(xs any, rest any, acc any) any {
	if ((xs == nil) || (xanProperListLen(acc) > 256)) {
		return acc
	} else {
		return xanT15Cross(alTail(xs), rest, xanAppendFast(xanT15ConsEach(alHead(xs), rest, nil), acc))
	}
}

// Prefix one element onto each tuple.
// local
func xanT15ConsEach(x any, ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xanT15ConsEach(x, alTail(ts), alCons(alCons(x, alHead(ts)), acc))
	}
}

// Add an instance unless its tuple is already present.
// local
func xanT15AddInst(inst any, gt any) any {
	if ((inst == nil) || (!(xanT15FindInst(alAt(inst, 0), alAt(inst, 1), gt) == nil))) {
		return gt
	} else {
		return xanT15Gt(
			alAt(gt, 0),
			alAt(gt, 1),
			alPut(alAt(gt, 2), alAt(inst, 0), xanAppendFast(alMapGetOr(alAt(gt, 2), alAt(inst, 0), nil), []any{inst})),
			alAt(gt, 3),
			alAt(gt, 4),
			alAt(gt, 5),
			alAt(gt, 6),
			alAt(gt, 7),
		)
	}
}

// Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept.
// local
func xanT15Instantiate(tns any, dem any, gt any) any {
	if (tns == nil) {
		return gt
	} else {
		return xanT15Instantiate(alTail(tns), dem, xanT15InstPimpls(alGet(alAt(gt, 3), alHead(tns)), dem, gt))
	}
}

// Loop of xan-t15-instantiate over one trait's parameterized impls.
// local
func xanT15InstPimpls(pis any, dem any, gt any) any {
	if (pis == nil) {
		return gt
	} else {
		return xanT15InstPimpls(
			alTail(pis),
			dem,
			xanT15InstTuples(
				alAt(alHead(pis), 0),
				alHead(pis),
				xanT15PimplCands(alAt(alHead(pis), 2), xanT15MapCar(alAt(alHead(pis), 1)), dem),
				gt,
			),
		)
	}
}

// Add the instances of one parameterized impl at candidate tuples.
// local
func xanT15InstTuples(tn string, pi any, tuples any, gt any) any {
	if (tuples == nil) {
		return gt
	} else {
		return xanT15InstTuples(
			tn,
			pi,
			alTail(tuples),
			xanT15AddInst(xanT15PimplTry(pi, alHead(tuples), gt), gt),
		)
	}
}

// A missing instance request served by a parameterized impl, or nil.
// local
func xanT15ServeNeed(need any, gt any) any {
	return xanT15ServeLoop(alMapGetOr(alAt(gt, 3), alHead(need), nil), alTail(need), gt)
}

// Loop of xan-t15-serve-need.
// local
func xanT15ServeLoop(pis any, tuple any, gt any) any {
	if (pis == nil) {
		return nil
	} else {
		i := xanT15PimplTry(alHead(pis), tuple, gt)
		if (i == nil) {
			return xanT15ServeLoop(alTail(pis), tuple, gt)
		} else {
			return i
		}
	}
}

// Every parameterized impl has at least one checked instance (design 6.1 per-target rule).
// local
func xanT15ChkPimplUsed(tns any, gt any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		bad := xanT15UnusedPimpl(alGet(alAt(gt, 3), alHead(tns)), alMapGetOr(alAt(gt, 2), alHead(tns), nil))
		if (bad == nil) {
			return xanT15ChkPimplUsed(alTail(tns), gt)
		} else {
			return alCons(nil, alCat("Verification target impl of ", alHead(tns), " for (", xanT15TupleText(alAt(bad, 2)), ") has zero checked instances"))
		}
	}
}

// A trait whose default methods no instance ever instantiates is a target with zero checked instances.
// local
func xanT15ChkDefaultUsed(tns any, gt any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else if (!(xanT15UnusedDefault(
		alAt(alGet(alAt(gt, 0), alHead(tns)), 3),
		alMapGetOr(alAt(gt, 2), alHead(tns), nil),
	) == nil)) {
		return alCons(nil, alCat("Verification target default method ", xanT15UnusedDefault(
			alAt(alGet(alAt(gt, 0), alHead(tns)), 3),
			alMapGetOr(alAt(gt, 2), alHead(tns), nil),
		), " of trait ", alHead(tns), " has zero checked instances (every instance overrides it)"))
	} else {
		return xanT15ChkDefaultUsed(alTail(tns), gt)
	}
}

// True when some method carries a default body.
// local
func xanT15HasDefault(ms any) bool {
	if (ms == nil) {
		return nil
	} else if (!(alAt(alHead(ms), 4) == nil)) {
		return true
	} else {
		return xanT15HasDefault(alTail(ms))
	}
}

// First default method that no instance inherits (each instance overrides it, or there is none), or nil.
// local
func xanT15UnusedDefault(ms any, is any) any {
	if (ms == nil) {
		return nil
	} else if ((!(alAt(alHead(ms), 4) == nil)) && (!(alTruthy(xanT15InheritsP(alAt(alHead(ms), 0), is))))) {
		return alAt(alHead(ms), 0)
	} else {
		return xanT15UnusedDefault(alTail(ms), is)
	}
}

// True when some instance does not override method `m`.
// local
func xanT15InheritsP(m string, is any) bool {
	if (is == nil) {
		return nil
	} else if (!(alHas(alAt(alHead(is), 2), m))) {
		return true
	} else {
		return xanT15InheritsP(m, alTail(is))
	}
}

// First parameterized impl no instance came from.
// local
func xanT15UnusedPimpl(pis any, is any) any {
	if (pis == nil) {
		return nil
	} else if alTruthy(xanT15SomeInstOf(alHead(pis), is)) {
		return xanT15UnusedPimpl(alTail(pis), is)
	} else {
		return alHead(pis)
	}
}

// True when some parameterized-impl instance matches this impl's patterns.
// local
func xanT15SomeInstOf(pi any, is any) bool {
	if (is == nil) {
		return nil
	} else if (alEq(alAt(alHead(is), 4), alSym("param")) &&
		alTruthy(alHead(xanT15MatchList(
			alAt(pi, 2),
			alAt(alHead(is), 1),
			xanT15MapCar(alAt(pi, 1)),
			map[any]any{},
			map[any]any{},
		)))) {
		return true
	} else {
		return xanT15SomeInstOf(pi, alTail(is))
	}
}

// One emission round over the current universe; a missing instance a parameterized impl can supply triggers
// another round (bounded).
// local
func xanT15Rounds(forms any, gt any, n int64) any {
	return xanLetOk(
		(_o(xanT15ChkOverlap(mapKeys(alAt(gt, 0)), gt)))(
			_i(xanT15ChkAllInsts(mapKeys(alAt(gt, 2)), gt)),
			gens(xanT15CollectGens(forms, gt, map[any]any{})),
			_a(func() any { if (n == 0) { return xat9AuditT15Gens(forms, gens) }; return alCons(true, nil) }()),
		),
		func() any {
			gt2 := xanT15Gt(
				alAt(gt, 0),
				alAt(gt, 1),
				alAt(gt, 2),
				alAt(gt, 3),
				gens,
				alAt(gt, 5),
				alAt(gt, 6),
				alAt(gt, 7),
			)
			r := xanT15EmitAll(forms, gt2, nil)
			g := func() any { if alTruthy(alAt(r, 0)) { return xanT15EmitGenerated(gt2) }; return r }()
			if (alTruthy(alAt(r, 0)) && alTruthy(alAt(g, 0))) {
				return xanLetOk(
					(_u(xanT15ChkPimplUsed(mapKeys(alAt(gt, 3)), gt2)))(_d(xanT15ChkDefaultUsed(mapKeys(alAt(gt, 0)), gt2))),
					alCons(true, xanAppendFast(alAt(r, 1), reverse(alAt(g, 1)))),
				)
			} else if ((!(alAt(g, 3) == nil)) && (n < 8) && (!(xanT15ServeNeed(alAt(g, 3), gt) == nil))) {
				return xanT15Rounds(forms, xanT15AddInst(xanT15ServeNeed(alAt(g, 3), gt), gt), alWrap((n + 1)))
			} else {
				return alCons(nil, alAt(g, 1))
			}
		}(),
	)
}

// Per-instance checks over every trait.
// local
func xanT15ChkAllInsts(tns any, gt any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(_c(xanT15ChkInsts(alGet(alAt(gt, 2), alHead(tns)), gt)))(),
			xanT15ChkAllInsts(alTail(tns), gt),
		)
	}
}

// Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`).
func xanT15AliasNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("type")) &&
		pairp(alTail(alHead(forms)))) {
		h := func() any { if pairp(alHead(alTail(alHead(forms)))) { return alHead(alHead(alTail(alHead(forms)))) }; return alHead(alTail(alHead(forms))) }()
		return xanT15AliasNames(
			alTail(forms),
			func() any { if (symbolp(h) && (!(h == nil))) { return alPut(acc, stringDowncase(alStr(h)), true) }; return acc }(),
		)
	} else {
		return xanT15AliasNames(alTail(forms), acc)
	}
}

// Lowercased names of every declared trait (Wave-T15 and legacy).
func xanT15TraitNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("trait")) &&
		pairp(alTail(alHead(forms)))) {
		h := func() any { if pairp(alHead(alTail(alHead(forms)))) { return alHead(alHead(alTail(alHead(forms)))) }; return alHead(alTail(alHead(forms))) }()
		return xanT15TraitNames(
			alTail(forms),
			func() any { if (symbolp(h) && (!(h == nil))) { return alPut(acc, stringDowncase(alStr(h)), true) }; return acc }(),
		)
	} else {
		return xanT15TraitNames(alTail(forms), acc)
	}
}

// True when a type expression mentions a type alias name.
func xanT15MentionsAliasP(ty any, aliases any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alHas(aliases, stringDowncase(alStr(ty)))
	} else if pairp(ty) {
		return (alTruthy(xanT15MentionsAliasP(alHead(ty), aliases)) ||
			alTruthy(xanT15MentionsAliasP(alTail(ty), aliases)))
	} else {
		return nil
	}
}

// Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
// alias could hide an overlap.
func xanT15AliasTargets(forms any, aliases any, tnames any) any {
	if (forms == nil) {
		return alCons(true, nil)
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("impl")) &&
		pairp(alTail(alHead(forms))) &&
		pairp(alHead(alTail(alHead(forms))))) {
		f := alHead(forms)
		concrete := (symbolp(alHead(alHead(alTail(f)))) &&
			alHas(tnames, stringDowncase(alStr(alHead(alHead(alTail(f)))))))
		app := func() any {
			if alTruthy(concrete) {
				return alHead(alTail(f))
			} else if pairp(alTail(alTail(f))) {
				return nth(2, f)
			} else {
				return nil
			}
		}()
		if (pairp(app) && alTruthy(xanT15MentionsAliasP(alTail(app), aliases))) {
			return alCons(nil, alCat("Unmodelled trait: impl target ", formatSexp(app), " names a type alias; write the aliased type (coherence is checked on spelled types)"))
		} else {
			return xanT15AliasTargets(alTail(forms), aliases, tnames)
		}
	} else {
		return xanT15AliasTargets(alTail(forms), aliases, tnames)
	}
}

// Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
// constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
func xanT15Traits(forms any) any {
	if (!alTruthy(xanT15TraitsPresentP(forms))) {
		return alCons(true, forms)
	} else {
		return xanLetOk(
			(_a(
				xanT15AliasTargets(
					forms,
					xanT15AliasNames(forms, map[any]any{}),
					xanT15TraitNames(forms, map[any]any{}),
				),
			))(
				g1(
					xanT15CollectTraits(
						forms,
						xanT15Gt(
							map[any]any{},
							map[any]any{},
							map[any]any{},
							map[any]any{},
							map[any]any{},
							map[any]any{},
							map[any]any{},
							map[any]any{},
						),
					),
				),
			),
			func() any {
				g2 := xanT15CollectLegacy(forms, g1)
				return xanLetOk(
					(g3(xanT15CollectImpls(forms, g2)))(),
					func() any {
						g4 := xanT15Gt(
							alAt(g3, 0),
							alAt(g3, 1),
							alAt(g3, 2),
							alAt(g3, 3),
							alAt(g3, 4),
							alAt(g3, 5),
							alAt(g3, 6),
							xanT15CollectPsigs(forms, g3, map[any]any{}),
						)
						g5 := xanT15Instantiate(mapKeys(alAt(g4, 3)), xanT15Demand(forms, nil), g4)
						return xanT15Rounds(forms, g5, 0)
					}(),
				)
			}(),
		)
	}
}

