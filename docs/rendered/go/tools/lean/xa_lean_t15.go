// [Alien pure view (go) | 309 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Case-folded name test, the reader's symbol identity.
// local
func xalT15Is(x any, name string) bool {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), name))
}

// Keyword symbol (`:host`, `:where`, `:type`, `:opt`).
func xalT15KwP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 0) && (alAt(s, 0) == 58))
		}()))
}

// Declared names may never start with a space (design 4.3): the checker's record encoding reserves them.
func xalT15SpaceSymP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 0) && (alAt(s, 0) == 32))
		}()))
}

// The reserved-name diagnostic of design 4.3.
// local
func xalT15SpaceErr(x any) any {
	return alCons(nil, alCat("Type error: type name |", alStr(x), "| is reserved: names may not start with a space"))
}

// Prefix of every synthesized record struct; user source may never spell it.
func xalT15RecPfx() any {
	return "__xal_rec_"
}

// Hex digit of a nibble.
// local
func xalT15Hexd(v int64) string {
	return alSub("0123456789abcdef", v, alWrap((v + 1)))
}

// FNV-1a-32 of a string, over its bytes.
// local
func xalT15FnvLoop(s string, i int64, h int64) int64 {
	if (i >= alLen(s)) {
		return h
	} else {
		return xalT15FnvLoop(s, alWrap((i + 1)), (alWrap(((h ^ alAt(s, i)) * 16777619)) & 4294967295))
	}
}

// Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name).
func xalT15Fnv32Hex(s string) string {
	return xalT15Hex8(xalT15FnvLoop(s, 0, 2166136261), 7, "")
}

// Format the low 32 bits of `h` as eight hex digits.
// local
func xalT15Hex8(h int64, i int64, acc string) string {
	if (i < 0) {
		return acc
	} else {
		return xalT15Hex8(alShr(h, 4), alWrap((i - 1)), alCat(xalT15Hexd((h & 15)), acc))
	}
}

// Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped.
// local
func xalT15FindSym(stk any, needle string) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alEq(alHead(alHead(stk)), alSym("quote")) {
			return xalT15FindSym(alTail(stk), needle)
		} else {
			return xalT15FindSym(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), needle)
		}
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(xalStrContainsP(stringDowncase(alStr(alHead(stk))), needle))) {
		return alHead(stk)
	} else {
		return xalT15FindSym(alTail(stk), needle)
	}
}

// Recognize a `(record ...)` / `(!record ...)` type form.
func xalT15RecFormP(x any) bool {
	return (pairp(x) &&
		alTruthy(xalProperListP(x)) &&
		(alTruthy(xalT15Is(alHead(x), "record")) || alTruthy(xalT15Is(alHead(x), "!record"))))
}

// Most record types one annotation may nest (design 4.1).
// local
func xalT15RecDepthCap() any {
	return 16
}

// Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
// `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
// `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
// local
func xalT15Rctx(ralias any, reg any, canon any, refs any, aliases any, defs any) any {
	return []any{ralias, reg, canon, refs, aliases, defs}
}

// Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key.
// local
func xalT15Rinfo(sname any, closed any, fields any) any {
	return []any{sname, closed, fields}
}

// Value-field name of record field `idx`.
// local
func xalT15Kfield(idx int64) string {
	return alCat("k", alStr(idx))
}

// Presence-flag field name of optional record field `idx`.
// local
func xalT15Hfield(idx int64) string {
	return alCat("h", alStr(idx))
}

// Accessor or updater symbol of a synthesized record struct.
func xalT15RecOp(sname string, op string) any {
	return alSym(alCat(stringDowncase(sname), "-", op))
}

// Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`.
// local
func xalT15RefineShape(ty any) any {
	if (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		(xalProperListLen(ty) >= 3) &&
		symbolp(alHead(ty)) &&
		alTruthy(xalT15cNameSymP(alHead(alTail(ty)))) &&
		(!alTruthy(xalT15KwP(alHead(alTail(ty))))) &&
		pairp(nth(2, ty))) {
		return []any{alHead(ty), alHead(alTail(ty)), alTail(alTail(ty))}
	} else {
		return nil
	}
}

// Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
// already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
// local
func xalT15FieldRefine(ty any, refs any, aliases any, depth int64) any {
	if (depth > 32) {
		return nil
	} else if (symbolp(ty) && (!(ty == nil)) && alHas(aliases, stringDowncase(alStr(ty)))) {
		r := xalT15RefineShape(alGet(aliases, stringDowncase(alStr(ty))))
		if (r == nil) {
			return nil
		} else {
			return xalT15RefineMerge(r, refs, aliases, depth)
		}
	} else {
		r := xalT15RefineShape(ty)
		if (r == nil) {
			return nil
		} else {
			return xalT15RefineMerge(r, refs, aliases, depth)
		}
	}
}

// Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours.
// local
func xalT15RefineMerge(r any, refs any, aliases any, depth int64) any {
	inner := xalT15FieldRefine(alHead(r), refs, aliases, alWrap((depth + 1)))
	if (inner == nil) {
		return r
	} else {
		return []any{
			alHead(inner),
			alHead(alTail(r)),
			xalAppendFast(
				xalT15SubstSymList(nth(2, inner), alHead(alTail(inner)), alHead(alTail(r))),
				nth(2, r),
			),
		}
	}
}

// Substitute a symbol by a term in every form of a list (quoted data untouched).
func xalT15SubstSymList(xs any, from any, to_2 any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xalT15SubstSym(alHead(xs), from, to_2), xalT15SubstSymList(alTail(xs), from, to_2))
	}
}

// Substitute a symbol by a term in one form (quoted data untouched).
func xalT15SubstSym(e any, from any, to_2 any) any {
	if (symbolp(e) && alEq(e, from)) {
		return to_2
	} else if (!pairp(e)) {
		return e
	} else if alEq(alHead(e), alSym("quote")) {
		return e
	} else {
		return alCons(xalT15SubstSym(alHead(e), from, to_2), xalT15SubstSymList(alTail(e), from, to_2))
	}
}

// True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
// symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
// local
func xalT15NestedRecP(ty any, rc any, top bool, depth int64) bool {
	if (depth > 64) {
		return true
	} else if alTruthy(xalT15RecFormP(ty)) {
		return (!alTruthy(top))
	} else if (symbolp(ty) && (!(ty == nil))) {
		s := stringDowncase(alStr(ty))
		return (((!alTruthy(top)) && alHas(alAt(rc, 0), s)) ||
			((!alTruthy(top)) && alTruthy(stringEqAt(s, 0, xalT15RecPfx()))))
	} else if (pairp(ty) && alEq(alHead(ty), alSym("quote"))) {
		return nil
	} else if (pairp(ty) && alTruthy(xalProperListP(ty))) {
		return xalT15NestedRecListP(alTail(ty), rc, depth)
	} else {
		return nil
	}
}

// xal-t15-nested-rec-p over the arguments of a container type.
// local
func xalT15NestedRecListP(xs any, rc any, depth int64) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT15NestedRecP(alHead(xs), rc, nil, alWrap((depth + 1)))) {
		return true
	} else {
		return xalT15NestedRecListP(alTail(xs), rc, depth)
	}
}

// Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
// are beyond the direct-field boundary of design 4.7 and fail closed.
// local
func xalT15NestedT12P(ty any, aliases any, top bool, depth int64) bool {
	if (depth > 64) {
		return true
	} else if (symbolp(ty) && (!(ty == nil))) {
		return ((!alTruthy(top)) &&
			alHas(aliases, stringDowncase(alStr(ty))) &&
			(!(xalT15RefineShape(alGet(aliases, stringDowncase(alStr(ty)))) == nil)))
	} else if (!(pairp(ty) && alTruthy(xalProperListP(ty)))) {
		return nil
	} else if alEq(alHead(ty), alSym("quote")) {
		return (!alTruthy(top))
	} else if ((!alTruthy(top)) && (!(xalT15RefineShape(ty) == nil))) {
		return true
	} else if (alTruthy(xalT15Is(alHead(ty), "vec")) && (xalProperListLen(ty) == 3) && symbolp(nth(2, ty))) {
		return true
	} else if alTruthy(xalT15Is(alHead(ty), "or")) {
		return xalT15NestedT12ListP(alTail(ty), aliases, top, depth)
	} else {
		return xalT15NestedT12ListP(alTail(ty), aliases, nil, depth)
	}
}

// xal-t15-nested-t12-p over a list of type arguments.
// local
func xalT15NestedT12ListP(xs any, aliases any, top bool, depth int64) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT15NestedT12P(alHead(xs), aliases, top, alWrap((depth + 1)))) {
		return true
	} else {
		return xalT15NestedT12ListP(alTail(xs), aliases, top, depth)
	}
}

// Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error.
// local
func xalT15ParseFields(fs any, seen map[string]bool, acc any) any {
	if (fs == nil) {
		return alCons(true, alCons(true, reverse(acc)))
	} else if alTruthy(xalT15Is(alHead(fs), "&open")) {
		if (alTail(fs) == nil) {
			return alCons(true, alCons(nil, reverse(acc)))
		} else if (pairp(alTail(fs)) &&
			(alTail(alTail(fs)) == nil) &&
			symbolp(alHead(alTail(fs))) &&
			(!alTruthy(xalT15KwP(alHead(alTail(fs)))))) {
			return alCons(nil, alCat("Unmodelled record operation: row variable ", alStr(alHead(alTail(fs)))))
		} else {
			return alCons(nil, "Type error: &open must end a record type")
		}
	} else {
		f := alHead(fs)
		if (!(pairp(f) && alTruthy(xalProperListP(f)))) {
			return alCons(nil, alCat("Type error: malformed record field ", formatSexp(f), ", expected (:key T) or (:key :opt T)"))
		} else if (!alTruthy(xalT15KwP(alHead(f)))) {
			return alCons(nil, alCat("Type error: record key must be a keyword symbol, got ", formatSexp(alHead(f))))
		} else if (!(((xalProperListLen(f) == 2) && (!alTruthy(xalT15KwP(alHead(alTail(f)))))) ||
			((xalProperListLen(f) == 3) &&
				alTruthy(xalT15Is(alHead(alTail(f)), ":opt")) &&
				(!(alTruthy(xalT15KwP(nth(2, f)))))))) {
			return alCons(nil, alCat("Type error: malformed record field ", formatSexp(f), ", expected (:key T) or (:key :opt T)"))
		} else if alHas(seen, stringDowncase(alStr(alHead(f)))) {
			return alCons(nil, alCat("Type error: duplicate record key ", stringDowncase(alStr(alHead(f)))))
		} else {
			return xalT15ParseFields(
				alTail(fs),
				alPut(seen, stringDowncase(alStr(alHead(f))), true),
				alCons([]any{
					stringDowncase(alStr(alHead(f))),
					(xalProperListLen(f) == 2),
					func() any { if (xalProperListLen(f) == 2) { return alHead(alTail(f)) }; return nth(2, f) }(),
				}, acc),
			)
		}
	}
}

// Insert one parsed field into a key-sorted list.
// local
func xalT15InsField(f any, xs any) any {
	if (xs == nil) {
		return []any{f}
	} else if alTruthy(xalT15StrLt(alAt(f, 0), alAt(alHead(xs), 0), 0)) {
		return alCons(f, xs)
	} else {
		return alCons(alHead(xs), xalT15InsField(f, alTail(xs)))
	}
}

// Bytewise string order (shorter prefix first), the canonical key order.
func xalT15StrLt(a string, b string, i int64) bool {
	if (i >= alLen(b)) {
		return nil
	} else if (i >= alLen(a)) {
		return true
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xalT15StrLt(a, b, alWrap((i + 1)))
	}
}

// Sort parsed fields by key.
// local
func xalT15SortFields(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xalT15SortFields(alTail(xs), xalT15InsField(alHead(xs), acc))
	}
}

// True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil.
// local
func xalT15NullableP(ty any) bool {
	return ((ty == nil) ||
		alTruthy(xalT15Is(ty, "any")) ||
		alTruthy(xalT15Is(ty, "nil")) ||
		(pairp(ty) &&
			(alTruthy(xalT15Is(alHead(ty), "?")) ||
				(alTruthy(xalT15Is(alHead(ty), "or")) && (!(member(nil, alTail(ty)) == nil))))))
}

// Canonicalize a record form, registering it (and every record nested in a field) in the context. Returns
// `(vec ok sname-or-error rc)`.
func xalT15CanonRec(r any, rc any, depth int64) any {
	if (depth > xalT15RecDepthCap()) {
		return []any{nil, "Type error: record type nests deeper than 16 levels", rc}
	} else {
		pf := xalT15ParseFields(alTail(r), map[any]any{}, nil)
		if (alHead(pf) == nil) {
			return []any{nil, alTail(pf), rc}
		} else {
			fr := xalT15CanonFields(xalT15SortFields(alTail(alTail(pf)), nil), rc, depth, 0, nil)
			if (alAt(fr, 0) == nil) {
				return fr
			} else {
				return xalT15Register(alHead(alTail(pf)), alAt(fr, 1), alAt(fr, 2))
			}
		}
	}
}

// True when a canonical field type names a registered record shape any of whose fields (recursively) is refined.
func xalT15RefinedRecP(ty any, rc any) bool {
	ri := func() any { if (symbolp(ty) && (!(ty == nil))) { return alMapGetOr(alAt(rc, 1), stringDowncase(alStr(ty)), nil) }; return nil }()
	return ((!(ri == nil)) && alTruthy(xalT15RefinedFieldsP(alAt(ri, 2), rc)))
}

// True when some field carries refinement predicates or is itself a refined nested record.
// local
func xalT15RefinedFieldsP(fs any, rc any) bool {
	if (fs == nil) {
		return nil
	} else if (!(alAt(alHead(fs), 5) == nil)) {
		return true
	} else if alTruthy(xalT15RefinedRecP(alAt(alHead(fs), 2), rc)) {
		return true
	} else {
		return xalT15RefinedFieldsP(alTail(fs), rc)
	}
}

// Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
// their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
// local
func xalT15CanonFields(fs any, rc any, depth int64, idx int64, acc any) any {
	if (fs == nil) {
		return []any{true, reverse(acc), rc}
	} else {
		f := alHead(fs)
		raw := alAt(f, 2)
		aliases := alAt(rc, 4)
		rr := xalT15CanonFtype(raw, rc, depth)
		if (alAt(rr, 0) == nil) {
			return rr
		} else if alTruthy(xalT15NestedRecP(alAt(rr, 1), alAt(rr, 2), true, 0)) {
			return []any{
				nil,
				alCat("Unmodelled record operation: record nested inside a container in field ", alAt(f, 0)),
				rc,
			}
		} else if alTruthy(xalT15NestedT12P(raw, aliases, true, 0)) {
			return []any{
				nil,
				alCat("Unmodelled record operation: Wave-T12 type nested inside record field ", alAt(f, 0)),
				rc,
			}
		} else if alTruthy(xalT15RefinedRecP(alAt(rr, 1), alAt(rr, 2))) {
			return []any{
				nil,
				alCat("Unmodelled record operation: record with refined fields nested in record field ", alAt(f, 0)),
				rc,
			}
		} else {
			ref := xalT15FieldRefine(raw, alAt(rc, 3), aliases, 0)
			ty := func() any { if (ref == nil) { return alAt(rr, 1) }; return alHead(ref) }()
			preds := func() any { if (ref == nil) { return nil }; return xalT15SubstSymList(nth(2, ref), alHead(alTail(ref)), alSym("__xal_fld")) }()
			return xalT15CanonFields(
				alTail(fs),
				alAt(rr, 2),
				depth,
				alWrap((idx + 1)),
				alCons([]any{alAt(f, 0), alAt(f, 1), ty, idx, xalT15NullableP(ty), preds}, acc),
			)
		}
	}
}

// Canonicalize one field type: a direct record form or record alias becomes its struct name.
// local
func xalT15CanonFtype(raw any, rc any, depth int64) any {
	if alTruthy(xalT15RecFormP(raw)) {
		return xalT15CanonRec(raw, rc, alWrap((depth + 1)))
	} else if (symbolp(raw) && (!(raw == nil)) && alHas(alAt(rc, 0), stringDowncase(alStr(raw)))) {
		return []any{true, alSym(alGet(alAt(rc, 0), stringDowncase(alStr(raw)))), rc}
	} else if (pairp(raw) && alTruthy(xalProperListP(raw)) && alTruthy(xalT15FindRecForm([]any{raw}))) {
		return []any{nil, "Unmodelled record operation: record nested inside a container", rc}
	} else {
		return []any{true, raw, rc}
	}
}

// True when a record form occurs anywhere inside a type.
// local
func xalT15FindRecForm(stk any) bool {
	if (stk == nil) {
		return nil
	} else if alTruthy(xalT15RecFormP(alHead(stk))) {
		return true
	} else if pairp(alHead(stk)) {
		return xalT15FindRecForm(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else {
		return xalT15FindRecForm(alTail(stk))
	}
}

// Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included).
// local
func xalT15CanonText(closed bool, fs any) string {
	return formatSexp(
		alCons(alSym("record"), xalT15CanonTextFields(
			fs,
			func() any { if alTruthy(closed) { return nil }; return []any{alSym("&open")} }(),
		)),
	)
}

// Field part of xal-t15-canon-text.
// local
func xalT15CanonTextFields(fs any, tail any) any {
	if (fs == nil) {
		return tail
	} else {
		f := alHead(fs)
		return alCons([]any{
			alSym(alAt(f, 0)),
			func() any { if alTruthy(alAt(f, 1)) { return alSym(":req") }; return alSym(":opt") }(),
			alAt(f, 2),
			alAt(f, 5),
		}, xalT15CanonTextFields(alTail(fs), tail))
	}
}

// Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions).
// local
func xalT15Register(closed bool, fs any, rc any) any {
	txt := xalT15CanonText(closed, fs)
	if alHas(alAt(rc, 2), txt) {
		return []any{true, alGet(alAt(rc, 2), txt), rc}
	} else {
		nm := xalT15FreshName(alCat(xalT15RecPfx(), xalT15Fnv32Hex(txt)), alAt(rc, 1), 1)
		return []any{
			true,
			nm,
			xalT15Rctx(
				alAt(rc, 0),
				alPut(alAt(rc, 1), nm, xalT15Rinfo(nm, closed, fs)),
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
func xalT15FreshName(base string, reg any, n int64) string {
	nm := func() any { if (n == 1) { return base }; return alCat(base, "_", alStr(n)) }()
	if alHas(reg, nm) {
		return xalT15FreshName(base, reg, alWrap((n + 1)))
	} else {
		return nm
	}
}

// Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases).
// local
func xalT15CollectAliases(forms any, aliases any) any {
	if (forms == nil) {
		return aliases
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("type")) &&
		alTruthy(xalProperListP(alHead(forms))) &&
		(xalProperListLen(alHead(forms)) == 3) &&
		symbolp(alHead(alTail(alHead(forms))))) {
		return xalT15CollectAliases(
			alTail(forms),
			alPut(aliases, stringDowncase(alStr(alHead(alTail(alHead(forms))))), nth(2, alHead(forms))),
		)
	} else {
		return xalT15CollectAliases(alTail(forms), aliases)
	}
}

// Register every record alias, following alias-of-alias chains; generic record aliases fail closed.
// local
func xalT15RegAliases(ks any, rc any) any {
	if (ks == nil) {
		return []any{true, nil, rc}
	} else {
		r := xalT15AliasRec(alHead(ks), rc, 0)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15RegAliases(alTail(ks), alAt(r, 2))
		}
	}
}

// Resolve one alias: when it reaches a record, register the shape and map the alias to the struct.
// local
func xalT15AliasRec(k string, rc any, depth int64) any {
	body := alGet(alAt(rc, 4), k)
	if (depth > 32) {
		return []any{true, nil, rc}
	} else if alHas(alAt(rc, 0), k) {
		return []any{true, alGet(alAt(rc, 0), k), rc}
	} else if alTruthy(xalT15RecFormP(body)) {
		r := xalT15CanonRec(body, rc, 0)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			rc2 := alAt(r, 2)
			return []any{
				true,
				alAt(r, 1),
				xalT15Rctx(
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
		r := xalT15AliasRec(stringDowncase(alStr(body)), rc, alWrap((depth + 1)))
		if ((alAt(r, 0) == nil) || (alAt(r, 1) == nil)) {
			return r
		} else {
			rc2 := alAt(r, 2)
			return []any{
				true,
				alAt(r, 1),
				xalT15Rctx(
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
func xalT15GenericRecAlias(forms any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("type")) &&
		pairp(alTail(alHead(forms))) &&
		pairp(alHead(alTail(alHead(forms)))) &&
		alTruthy(xalT15FindRecForm(alTail(alTail(alHead(forms)))))) {
		return alHead(alHead(alTail(alHead(forms))))
	} else {
		return xalT15GenericRecAlias(alTail(forms))
	}
}

// Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
// `(vec ok form-or-err rc)`.
func xalT15RwTypes(e any, rc any) any {
	if alTruthy(xalT15RecFormP(e)) {
		r := xalT15CanonRec(e, rc, 0)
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
		a := xalT15RwTypes(alHead(e), rc)
		if (alAt(a, 0) == nil) {
			return a
		} else {
			d := xalT15RwTypes(alTail(e), alAt(a, 2))
			if (alAt(d, 0) == nil) {
				return d
			} else {
				return []any{true, alCons(alAt(a, 1), alAt(d, 1)), alAt(d, 2)}
			}
		}
	}
}

// Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing.
func xalT15PatSyms(p any, acc any) any {
	if (symbolp(p) && (!(p == nil)) && (!(alEq(p, true))) && (!alTruthy(xalT15KwP(p)))) {
		return alCons(p, acc)
	} else if (!pairp(p)) {
		return acc
	} else if alEq(alHead(p), alSym("quote")) {
		return acc
	} else {
		return xalT15PatSyms(alTail(p), xalT15PatSyms(alHead(p), acc))
	}
}

// Shadow every listed name (bound to a non-record local).
func xalT15EnvNone(syms any, env any) any {
	if (syms == nil) {
		return env
	} else {
		return xalT15EnvNone(alTail(syms), alPut(env, alHead(syms), alSym("none")))
	}
}

// Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix.
// local
func xalT15SplitTail(tail any) any {
	hasRet := alAnd(
		pairp(tail),
		func() any {
			return alAnd(xalArrowSymP(alHead(tail)), func() any { return pairp(alTail(tail)) })
		},
	)
	r1 := func() any { if alTruthy(hasRet) { return alTail(alTail(tail)) }; return tail }()
	hasCap := alAnd(
		pairp(r1),
		func() any {
			return alAnd(xalT15cCapFormP(alHead(r1)), func() any { return pairp(alTail(r1)) })
		},
	)
	return alCons(xalAppendFast(
		func() any { if alTruthy(hasRet) { return []any{alHead(tail), alHead(alTail(tail))} }; return nil }(),
		func() any { if alTruthy(hasCap) { return []any{alHead(r1)} }; return nil }(),
	), func() any { if alTruthy(hasCap) { return alTail(r1) }; return r1 }())
}

// Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil.
// local
func xalT15ParamTy(p any) any {
	if (pairp(p) && pairp(alTail(p))) {
		return alHead(alTail(p))
	} else {
		return nil
	}
}

// Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures).
// local
func xalT15ParamTys(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else if alTruthy(xalT15Is(alHead(ps), "&rest")) {
		return reverse(alCons(alSym("&rest"), acc))
	} else {
		return xalT15ParamTys(alTail(ps), alCons(xalT15ParamTy(alHead(ps)), acc))
	}
}

// The list after its first `n` elements.
func xalT15Dropn(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return xs
	} else {
		return xalT15Dropn(alTail(xs), alWrap((n - 1)))
	}
}

// First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names).
// local
func xalT15SpaceIn(stk any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		return xalT15SpaceIn(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else if alTruthy(xalT15SpaceSymP(alHead(stk))) {
		return alHead(stk)
	} else {
		return xalT15SpaceIn(alTail(stk))
	}
}

// Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
// associated type names included.
// local
func xalT15SpaceDecls(forms any) any {
	if (forms == nil) {
		return nil
	} else if (!(pairp(alHead(forms)) && pairp(alTail(alHead(forms))))) {
		return xalT15SpaceDecls(alTail(forms))
	} else {
		f := alHead(forms)
		hit := func() any {
			if alTruthy(member(
				alHead(f),
				[]any{alSym("struct"), alSym("defstruct"), alSym("data"), alSym("type"), alSym("newtype")},
			)) {
				return xalT15SpaceIn([]any{alHead(alTail(f))})
			} else if alEq(alHead(f), alSym("trait")) {
				return xalT15SpaceIn([]any{alHead(alTail(f)), xalT15AssocNames(alTail(alTail(f)))})
			} else if alEq(alHead(f), alSym("impl")) {
				return xalT15SpaceIn(
					[]any{
						alHead(alTail(f)),
						func() any { if pairp(alTail(alTail(f))) { return nth(2, f) }; return nil }(),
					},
				)
			} else if alTruthy(xalT15cDefHeadP(alHead(f))) {
				if pairp(alHead(alTail(f))) {
					return xalT15SpaceIn([]any{alTail(alHead(alTail(f)))})
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if (hit == nil) {
			return xalT15SpaceDecls(alTail(forms))
		} else {
			return hit
		}
	}
}

// Associated type names declared in a trait body.
// local
func xalT15AssocNames(ms any) any {
	if (!pairp(ms)) {
		return nil
	} else if (pairp(alHead(ms)) &&
		alTruthy(xalT15Is(alHead(alHead(ms)), ":type")) &&
		pairp(alTail(alHead(ms)))) {
		return alCons(alHead(alTail(alHead(ms))), xalT15AssocNames(alTail(ms)))
	} else {
		return xalT15AssocNames(alTail(ms))
	}
}

// Canonical key of a type expression (the reader already case-folds symbols).
// local
func xalT15Tkey(ty any) string {
	return formatSexp(ty)
}

// Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
// `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
// `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
// to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
// `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
// local
func xalT15Gt(traits any, mmap any, insts any, pimpls any, gens any, legacy any, assocs any, sigs any) any {
	return []any{traits, mmap, insts, pimpls, gens, legacy, assocs, sigs}
}

// Header type parameters of a trait form, or nil.
// local
func xalT15TraitTps(f any) any {
	if (pairp(alTail(f)) && pairp(alHead(alTail(f))) && alTruthy(xalProperListP(alHead(alTail(f))))) {
		return alTail(alHead(alTail(f)))
	} else {
		return nil
	}
}

// True when a trait body declares an associated type.
// local
func xalT15HasAssocP(ms any) bool {
	if (!pairp(ms)) {
		return nil
	} else if (pairp(alHead(ms)) && alTruthy(xalT15Is(alHead(alHead(ms)), ":type"))) {
		return true
	} else {
		return xalT15HasAssocP(alTail(ms))
	}
}

// A Wave-T15 trait: two or more parameters, or associated types.
func xalT15TraitP(f any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("trait")) &&
		alTruthy(xalProperListP(f)) &&
		((xalProperListLen(xalT15TraitTps(f)) >= 2) || alTruthy(xalT15HasAssocP(alTail(alTail(f))))))
}

// A generic header with a `:where` tail.
// local
func xalT15WhereHdrP(hdr any) bool {
	return (pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		(!(member(alSym(":where"), alTail(hdr)) == nil)))
}

// Program-level presence test for the trait pass.
// local
func xalT15TraitsPresentP(forms any) bool {
	if (forms == nil) {
		return nil
	} else if alTruthy(xalT15TraitP(alHead(forms))) {
		return true
	} else if (pairp(alHead(forms)) &&
		alTruthy(xalT15cDefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		alTruthy(xalT15WhereHdrP(alHead(alTail(alHead(forms)))))) {
		return true
	} else {
		return xalT15TraitsPresentP(alTail(forms))
	}
}

// Shared parameterized-impl rule (design 2.2).
func xalT15PimplP(f any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("impl")) &&
		alTruthy(xalProperListP(f)) &&
		(xalProperListLen(f) >= 3) &&
		alTruthy(func() any {
			y := nth(2, f)
			return alAnd(
				pairp(y),
				func() any {
					return alAnd(
						xalProperListP(y),
						func() any {
							return (symbolp(alHead(y)) &&
								(!(alHead(y) == nil)) &&
								(!alTruthy(xalT15cDefHeadP(alHead(y)))) &&
								(!alTruthy(xalT15KwP(alHead(y)))))
						},
					)
				},
			)
		}()))
}

// Validate a distinct, non-keyword, non-space type-variable list.
// local
func xalT15ChkTvars(xs any, seen map[string]bool, what string) any {
	if (xs == nil) {
		return alCons(true, nil)
	} else if (!(symbolp(alHead(xs)) && (!(alHead(xs) == nil)))) {
		return alCons(nil, alCat("Type error: malformed type parameter in ", what))
	} else if alTruthy(xalT15SpaceSymP(alHead(xs))) {
		return xalT15SpaceErr(alHead(xs))
	} else if alTruthy(xalT15KwP(alHead(xs))) {
		return alCons(nil, alCat("Type error: keyword ", alStr(alHead(xs)), " is not a type parameter"))
	} else if alHas(seen, alStr(alHead(xs))) {
		return alCons(nil, alCat("Trait error: ", what, " declares type parameter ", alStr(alHead(xs)), " twice"))
	} else {
		return xalT15ChkTvars(alTail(xs), alPut(seen, alStr(alHead(xs)), true), what)
	}
}

// True when a symbol occurs in a type outside every projection argument.
// local
func xalT15MentionsP(ty any, v string, assocs any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alEqual(alStr(ty), v)
	} else if (!pairp(ty)) {
		return nil
	} else if (symbolp(alHead(ty)) && alHas(assocs, alStr(alHead(ty)))) {
		return nil
	} else {
		return xalT15MentionsListP(alTail(ty), v, assocs)
	}
}

// xal-t15-mentions-p over a list of types.
// local
func xalT15MentionsListP(xs any, v string, assocs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT15MentionsP(alHead(xs), v, assocs)) {
		return true
	} else {
		return xalT15MentionsListP(alTail(xs), v, assocs)
	}
}

// Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
// `#(name params ret tail default)`.
// local
func xalT15ParseMethod(m any) any {
	isDef := xalT15cDefHeadP(alHead(m))
	nm := func() any { if alTruthy(isDef) { return alHead(alTail(m)) }; return alHead(m) }()
	ps := func() any { if alTruthy(isDef) { return nth(2, m) }; return alHead(alTail(m)) }()
	rest := func() any { if alTruthy(isDef) { return alTail(alTail(alTail(m))) }; return alTail(alTail(m)) }()
	rt := func() any { if (pairp(rest) && alTruthy(xalArrowSymP(alHead(rest))) && pairp(alTail(rest))) { return alHead(alTail(rest)) }; return nil }()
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
func xalT15AddTrait(f any, gt any) any {
	nm := stringDowncase(alStr(alHead(alHead(alTail(f)))))
	tps := xalT15TraitTps(f)
	return xalLetOk(
		(_n(func() any { if alTruthy(xalT15SpaceSymP(alHead(alHead(alTail(f))))) { return xalT15SpaceErr(alHead(alHead(alTail(f)))) }; return alCons(true, nil) }()))(
			_p(xalT15ChkTvars(tps, map[any]any{}, alCat("trait ", nm))),
			body(xalT15TraitBody(alTail(alTail(f)), map[any]any{}, nil, nil, nil)),
		),
		func() any {
			assocs := alAt(body, 0)
			methods := alAt(body, 1)
			supers := alAt(body, 2)
			return xalLetOk(
				(_m(xalT15ChkMethods(methods, tps, assocs, nm)))(
					_s(xalT15ChkSupers(supers, tps, nm)),
					_c(
						func() any {
							mc := xalT15NameClash(xalT15Mnames(methods, nil), alAt(gt, 1))
							ac := xalT15NameClash(mapKeys(assocs), alAt(gt, 6))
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
				alCons(true, xalT15Gt(
					alPut(alAt(gt, 0), nm, []any{nm, xalT15Strs(tps), assocs, methods, supers}),
					xalT15RegMethods(methods, nm, alAt(gt, 1)),
					alAt(gt, 2),
					alAt(gt, 3),
					alAt(gt, 4),
					alAt(gt, 5),
					xalT15RegAssocs(mapKeys(assocs), nm, alAt(gt, 6)),
					alAt(gt, 7),
				)),
			)
		}(),
	)
}

// Names of a symbol list as strings.
// local
func xalT15Strs(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alStr(alHead(xs)), xalT15Strs(alTail(xs)))
	}
}

// Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds).
// local
func xalT15TraitBody(ms any, assocs any, methods any, supers any, err any) any {
	if (!pairp(ms)) {
		return alCons(true, []any{assocs, reverse(methods), supers})
	} else if alTruthy(xalT15Is(alHead(ms), ":super")) {
		if (!pairp(alTail(ms))) {
			return alCons(nil, "Trait error: :super needs a supertrait")
		} else {
			return xalT15TraitBody(alTail(alTail(ms)), assocs, methods, xalT15SuperList(alHead(alTail(ms))), err)
		}
	} else if (pairp(alHead(ms)) && alTruthy(xalT15Is(alHead(alHead(ms)), ":type"))) {
		d := alHead(ms)
		if (!(pairp(alTail(d)) && symbolp(alHead(alTail(d))) && (!(alHead(alTail(d)) == nil)))) {
			return alCons(nil, "Trait error: malformed associated type")
		} else if alTruthy(xalT15SpaceSymP(alHead(alTail(d)))) {
			return xalT15SpaceErr(alHead(alTail(d)))
		} else if alHas(assocs, alStr(alHead(alTail(d)))) {
			return alCons(nil, alCat("Trait error: associated type ", alStr(alHead(alTail(d))), " declared twice"))
		} else {
			return xalT15TraitBody(
				alTail(ms),
				alPut(assocs, alStr(alHead(alTail(d))), xalT15Strs(alTail(alTail(d)))),
				methods,
				supers,
				err,
			)
		}
	} else if (pairp(alHead(ms)) && symbolp(alHead(alHead(ms))) && alTruthy(xalProperListP(alHead(ms)))) {
		return xalT15TraitBody(alTail(ms), assocs, alCons(xalT15ParseMethod(alHead(ms)), methods), supers, err)
	} else {
		return alCons(nil, "Trait error: malformed trait entry")
	}
}

// Normalize a `:super` spec to a list of `(Super tp ...)` forms.
// local
func xalT15SuperList(sv any) any {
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
func xalT15ChkMethods(ms any, tps any, assocs any, tn string) any {
	if (ms == nil) {
		return alCons(true, nil)
	} else if alTruthy(xalT15cReservedP(alSym(alAt(alHead(ms), 0)))) {
		return alCons(nil, alCat("Trait error: method name ", alAt(alHead(ms), 0), " is reserved"))
	} else {
		miss := xalT15FirstUnmentioned(tps, alHead(ms), assocs)
		if (miss == nil) {
			return xalT15ChkMethods(alTail(ms), tps, assocs, tn)
		} else {
			return alCons(nil, alCat("Trait error: method ", alAt(alHead(ms), 0), " of trait ", tn, " does not mention type parameter ", miss))
		}
	}
}

// First trait parameter a method's signature never mentions.
// local
func xalT15FirstUnmentioned(tps any, m any, assocs any) any {
	if (tps == nil) {
		return nil
	} else if (alTruthy(xalT15MentionsListP(xalT15ParamTys(alAt(m, 1), nil), alStr(alHead(tps)), assocs)) ||
		alTruthy(xalT15MentionsP(alAt(m, 2), alStr(alHead(tps)), assocs))) {
		return xalT15FirstUnmentioned(alTail(tps), m, assocs)
	} else {
		return alStr(alHead(tps))
	}
}

// Every supertrait argument is one of the declaring trait's parameters.
// local
func xalT15ChkSupers(ss any, tps any, tn string) any {
	if (ss == nil) {
		return alCons(true, nil)
	} else if (!(pairp(alHead(ss)) &&
		symbolp(alHead(alHead(ss))) &&
		alTruthy(xalT15AllIn(alTail(alHead(ss)), tps)))) {
		return alCons(nil, alCat("Trait error: malformed supertrait of ", tn))
	} else {
		return xalT15ChkSupers(alTail(ss), tps, tn)
	}
}

// True when every element of `xs` is a member of `ys`.
// local
func xalT15AllIn(xs any, ys any) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(member(alHead(xs), ys)) {
		return xalT15AllIn(alTail(xs), ys)
	} else {
		return nil
	}
}

// Register a trait's method names.
// local
func xalT15RegMethods(ms any, tn string, mmap any) any {
	if (ms == nil) {
		return mmap
	} else {
		return xalT15RegMethods(alTail(ms), tn, alPut(mmap, alAt(alHead(ms), 0), tn))
	}
}

// First name already registered by another trait (methods and associated types share one namespace per kind).
// local
func xalT15NameClash(names any, m map[string]string) any {
	if (names == nil) {
		return nil
	} else if alHas(m, alHead(names)) {
		return alHead(names)
	} else {
		return xalT15NameClash(alTail(names), m)
	}
}

// Method names of a method record list.
// local
func xalT15Mnames(ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xalT15Mnames(alTail(ms), alCons(alAt(alHead(ms), 0), acc))
	}
}

// Register a trait's associated type names.
// local
func xalT15RegAssocs(ks any, tn string, amap any) any {
	if (ks == nil) {
		return amap
	} else {
		return xalT15RegAssocs(alTail(ks), tn, alPut(amap, alHead(ks), tn))
	}
}

// Substitute type variables (a string-keyed map to types) in a type.
func xalT15Tsubst(ty any, bm any) any {
	if (symbolp(ty) && (!(ty == nil)) && alHas(bm, alStr(ty))) {
		return alGet(bm, alStr(ty))
	} else if (!pairp(ty)) {
		return ty
	} else if alEq(alHead(ty), alSym("quote")) {
		return ty
	} else {
		return alCons(xalT15Tsubst(alHead(ty), bm), xalT15TsubstList(alTail(ty), bm))
	}
}

// xal-t15-tsubst over a list.
// local
func xalT15TsubstList(xs any, bm any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xalT15Tsubst(alHead(xs), bm), xalT15TsubstList(alTail(xs), bm))
	}
}

// An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1).
// local
func xalT15WildP(aty any) bool {
	return ((aty == nil) || alTruthy(xalT15Is(aty, "any")) || alEq(aty, 0))
}

// Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
// constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
func xalT15Match(pty any, aty any, vars any, bm any, assocs any) any {
	if alTruthy(xalT15WildP(aty)) {
		return alCons(true, bm)
	} else if (symbolp(pty) && (!(pty == nil)) && alTruthy(member(alStr(pty), vars))) {
		if (!(alHas(bm, alStr(pty)))) {
			return alCons(true, alPut(bm, alStr(pty), aty))
		} else if alEqual(xalT15Tkey(alGet(bm, alStr(pty))), xalT15Tkey(aty)) {
			return alCons(true, bm)
		} else {
			return alCons(nil, bm)
		}
	} else if (pairp(pty) && symbolp(alHead(pty)) && alHas(assocs, alStr(alHead(pty)))) {
		return alCons(true, bm)
	} else if (symbolp(pty) && (!(pty == nil)) && alHas(assocs, alStr(pty))) {
		return alCons(true, bm)
	} else if (!pairp(pty)) {
		return alCons(alEqual(xalT15Tkey(pty), xalT15Tkey(aty)), bm)
	} else if (symbolp(aty) && alTruthy(xalT15Is(aty, stringDowncase(alStr(alHead(pty)))))) {
		return alCons(true, bm)
	} else if (!(pairp(aty) &&
		alTruthy(xalProperListP(aty)) &&
		alEq(alHead(aty), alHead(pty)) &&
		(xalProperListLen(aty) == xalProperListLen(pty)))) {
		return alCons(nil, bm)
	} else {
		return xalT15MatchList(alTail(pty), alTail(aty), vars, bm, assocs)
	}
}

// xal-t15-match over two equal-length lists.
// local
func xalT15MatchList(ps any, as any, vars any, bm any, assocs any) any {
	if (!pairp(ps)) {
		return alCons(true, bm)
	} else {
		r := xalT15Match(alHead(ps), alHead(as), vars, bm, assocs)
		if (alHead(r) == nil) {
			return r
		} else {
			return xalT15MatchList(alTail(ps), alTail(as), vars, alTail(r), assocs)
		}
	}
}

// Most normalization steps one top-level form may spend (design 2.6 step 7).
// local
func xalT15Budget() any {
	return 4096
}

// Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
// Unresolvable projections fail closed; the step budget bounds cyclic bindings.
func xalT15Norm(ty any, gt any, fuel int64) any {
	if (fuel <= 0) {
		return alCons(nil, "Type error: trait resolution exceeded its work budget")
	} else if (!pairp(ty)) {
		return alCons(true, ty)
	} else if alEq(alHead(ty), alSym("quote")) {
		return alCons(true, ty)
	} else {
		args := xalT15NormList(alTail(ty), gt, alWrap((fuel - 1)), nil)
		if (alHead(args) == nil) {
			return args
		} else if (symbolp(alHead(ty)) && alHas(alAt(gt, 6), alStr(alHead(ty)))) {
			b := xalT15ProjBinding(alStr(alHead(ty)), alTail(args), gt)
			if (alHead(b) == nil) {
				return b
			} else {
				return xalT15Norm(alTail(b), gt, alWrap((fuel - 8)))
			}
		} else {
			return alCons(true, alCons(alHead(ty), alTail(args)))
		}
	}
}

// xal-t15-norm over a list of types.
// local
func xalT15NormList(xs any, gt any, fuel int64, acc any) any {
	if (!pairp(xs)) {
		return alCons(true, reverse(acc))
	} else {
		r := xalT15Norm(alHead(xs), gt, fuel)
		if (alHead(r) == nil) {
			return r
		} else {
			return xalT15NormList(alTail(xs), gt, fuel, alCons(alTail(r), acc))
		}
	}
}

// The binding of associated type `a` at a concrete tuple, through the instance table.
// local
func xalT15ProjBinding(a string, tuple any, gt any) any {
	tn := alGet(alAt(gt, 6), a)
	inst := xalT15FindInst(tn, tuple, gt)
	if (inst == nil) {
		return alCons(nil, alCat("Type error: projection (", a, " ", xalT15TupleText(tuple), ") has no impl"))
	} else {
		return alCons(true, alMapGetOr(alAt(inst, 3), a, nil))
	}
}

// Space-separated type keys of a tuple.
// local
func xalT15TupleText(tuple any) string {
	if (tuple == nil) {
		return ""
	} else if (alTail(tuple) == nil) {
		return xalT15Tkey(alHead(tuple))
	} else {
		return alCat(xalT15Tkey(alHead(tuple)), " ", xalT15TupleText(alTail(tuple)))
	}
}

// Instance of trait `tn` at an exact tuple, or nil.
func xalT15FindInst(tn string, tuple any, gt any) any {
	return xalT15FindInstLoop(alMapGetOr(alAt(gt, 2), tn, nil), xalT15Tkey(tuple))
}

// Loop of xal-t15-find-inst.
// local
func xalT15FindInstLoop(is any, k string) any {
	if (is == nil) {
		return nil
	} else if alEqual(xalT15Tkey(alAt(alHead(is), 1)), k) {
		return alHead(is)
	} else {
		return xalT15FindInstLoop(alTail(is), k)
	}
}

// Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type).
// local
func xalT15ImplMembers(ms any, defs any, binds any, tn string) any {
	if (!pairp(ms)) {
		return alCons(true, []any{defs, binds})
	} else if (pairp(alHead(ms)) &&
		alTruthy(xalT15cDefHeadP(alHead(alHead(ms)))) &&
		pairp(alTail(alHead(ms))) &&
		symbolp(alHead(alTail(alHead(ms))))) {
		mn := stringDowncase(alStr(alHead(alTail(alHead(ms)))))
		if alHas(defs, mn) {
			return alCons(nil, alCat("Impl error: method ", mn, " defined twice in an impl of ", tn))
		} else {
			return xalT15ImplMembers(alTail(ms), alPut(defs, mn, alHead(ms)), binds, tn)
		}
	} else if (pairp(alHead(ms)) &&
		alTruthy(xalT15Is(alHead(alHead(ms)), ":type")) &&
		(xalProperListLen(alHead(ms)) == 3) &&
		symbolp(alHead(alTail(alHead(ms))))) {
		an := alStr(alHead(alTail(alHead(ms))))
		if alHas(binds, an) {
			return alCons(nil, alCat("Impl error: associated type ", an, " bound twice in an impl of ", tn))
		} else {
			return xalT15ImplMembers(alTail(ms), defs, alPut(binds, an, nth(2, alHead(ms))), tn)
		}
	} else {
		return alCons(nil, alCat("Impl error: malformed impl member in an impl of ", tn))
	}
}

// Every method is defined or defaulted, every defined name is a method, and every associated type is bound once.
// local
func xalT15ChkImpl(tr any, defs any, binds any, what string) any {
	missing := xalT15MissingMethod(alAt(tr, 3), defs)
	unknown := xalT15UnknownKey(mapKeys(defs), xalT15MethodNames(alAt(tr, 3), map[any]any{}))
	unbound := xalT15UnknownKey(mapKeys(alAt(tr, 2)), binds)
	stray := xalT15UnknownKey(mapKeys(binds), alAt(tr, 2))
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
func xalT15MissingMethod(ms any, defs any) any {
	if (ms == nil) {
		return nil
	} else if (alHas(defs, alAt(alHead(ms), 0)) || (!(alAt(alHead(ms), 4) == nil))) {
		return xalT15MissingMethod(alTail(ms), defs)
	} else {
		return alAt(alHead(ms), 0)
	}
}

// Method names as a set.
// local
func xalT15MethodNames(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xalT15MethodNames(alTail(ms), alPut(acc, alAt(alHead(ms), 0), true))
	}
}

// First key absent from a map.
// local
func xalT15UnknownKey(ks any, m any) any {
	if (ks == nil) {
		return nil
	} else if alHas(m, alHead(ks)) {
		return xalT15UnknownKey(alTail(ks), m)
	} else {
		return alHead(ks)
	}
}

// An impl target: a non-space type name or a symbol-headed type, never a structural record.
// local
func xalT15TargetBad(ts any) any {
	if (!pairp(ts)) {
		return nil
	} else if alTruthy(xalT15SpaceSymP(alHead(ts))) {
		return alCat("Type error: type name |", alStr(alHead(ts)), "| is reserved: names may not start with a space")
	} else if alTruthy(xalT15RecFormP(alHead(ts))) {
		return "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
	} else if (!((symbolp(alHead(ts)) && (!(alHead(ts) == nil)) && (!alTruthy(xalT15KwP(alHead(ts))))) ||
		(pairp(alHead(ts)) && alTruthy(xalProperListP(alHead(ts))) && symbolp(alHead(alHead(ts)))))) {
		return "Impl error: malformed impl target"
	} else {
		return xalT15TargetBad(alTail(ts))
	}
}

// Collect one concrete impl of a Wave-T15 trait as an instance.
// local
func xalT15AddCimpl(f any, gt any) any {
	tn := stringDowncase(alStr(alHead(alHead(alTail(f)))))
	tr := alGet(alAt(gt, 0), tn)
	tuple := alTail(alHead(alTail(f)))
	if (!(xalProperListLen(tuple) == xalProperListLen(alAt(tr, 1)))) {
		return alCons(nil, alCat("Type error: trait ", tn, " expects ", alStr(xalProperListLen(alAt(tr, 1))), " type arguments, got ", alStr(xalProperListLen(tuple))))
	} else if (!(xalT15TargetBad(tuple) == nil)) {
		return alCons(nil, xalT15TargetBad(tuple))
	} else {
		return xalLetOk(
			(mb(xalT15ImplMembers(alTail(alTail(f)), map[any]any{}, map[any]any{}, tn)))(_c(xalT15ChkImpl(tr, alAt(mb, 0), alAt(mb, 1), xalT15TupleText(tuple)))),
			alCons(true, xalT15Gt(
				alAt(gt, 0),
				alAt(gt, 1),
				alPut(alAt(gt, 2), tn, xalAppendFast(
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
func xalT15Pdecls(ds any, acc any) any {
	if (!pairp(ds)) {
		return reverse(acc)
	} else if pairp(alHead(ds)) {
		return xalT15Pdecls(alTail(ds), alCons(xalT15Strs(alHead(ds)), acc))
	} else {
		return xalT15Pdecls(alTail(ds), alCons([]any{alStr(alHead(ds))}, acc))
	}
}

// Every impl variable occurring in a pattern list, in order (so repeats are visible).
// local
func xalT15PatVars(ps any, vars any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil)) && alTruthy(member(alStr(alHead(ps)), vars))) {
		return xalT15PatVars(alTail(ps), vars, alCons(alStr(alHead(ps)), acc))
	} else if pairp(alHead(ps)) {
		return xalT15PatVars(alTail(ps), vars, xalT15PatVars(alTail(alHead(ps)), vars, acc))
	} else {
		return xalT15PatVars(alTail(ps), vars, acc)
	}
}

// First repeated element of a list.
// local
func xalT15FirstDup(xs any, seen map[string]bool) any {
	if (xs == nil) {
		return nil
	} else if alHas(seen, alHead(xs)) {
		return alHead(xs)
	} else {
		return xalT15FirstDup(alTail(xs), alPut(seen, alHead(xs), true))
	}
}

// True when some pattern position is not a bare impl variable.
// local
func xalT15AnchoredP(ps any, vars any) bool {
	if (!pairp(ps)) {
		return nil
	} else if (symbolp(alHead(ps)) && alTruthy(member(alStr(alHead(ps)), vars))) {
		return xalT15AnchoredP(alTail(ps), vars)
	} else {
		return true
	}
}

// Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables.
// local
func xalT15AddPimpl(f any, gt any) any {
	head := nth(2, f)
	tn := stringDowncase(alStr(alHead(head)))
	tr := alGet(alAt(gt, 0), tn)
	decls := xalT15Pdecls(alHead(alTail(f)), nil)
	vars := xalT15MapCar(decls)
	pats := alTail(head)
	return xalLetOk(
		(_v(xalT15ChkTvars(xalT15Syms(vars), map[any]any{}, alCat("an impl of ", tn))))(mb(xalT15ImplMembers(xalT15Dropn(f, 3), map[any]any{}, map[any]any{}, tn))),
		func() any {
			if (!(xalProperListLen(pats) == xalProperListLen(alAt(tr, 1)))) {
				return alCons(nil, alCat("Type error: trait ", tn, " expects ", alStr(xalProperListLen(alAt(tr, 1))), " type arguments, got ", alStr(xalProperListLen(pats))))
			} else if (!(xalT15TargetBad(pats) == nil)) {
				return alCons(nil, xalT15TargetBad(pats))
			} else if (!(xalT15FirstDup(xalT15PatVars(pats, vars, nil), map[any]any{}) == nil)) {
				return alCons(nil, alCat("Impl error: impl variable ", xalT15FirstDup(xalT15PatVars(pats, vars, nil), map[any]any{}), " occurs twice in the target of trait ", tn))
			} else if (!(alTruthy(xalT15AnchoredP(pats, vars)))) {
				return alCons(nil, alCat("Impl error: impl of ", tn, " must anchor at least one position"))
			} else {
				return xalLetOk(
					(_c(xalT15ChkImpl(tr, alAt(mb, 0), alAt(mb, 1), xalT15TupleText(pats))))(),
					alCons(true, xalT15Gt(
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
func xalT15MapCar(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alHead(alHead(xs)), xalT15MapCar(alTail(xs)))
	}
}

// Strings as symbols.
// local
func xalT15Syms(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alSym(alHead(xs)), xalT15Syms(alTail(xs)))
	}
}

// Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold.
// local
func xalT15PimplTry(pi any, tuple any, gt any) any {
	vars := xalT15MapCar(alAt(pi, 1))
	m := xalT15MatchList(alAt(pi, 2), tuple, vars, map[any]any{}, map[any]any{})
	if ((alHead(m) == nil) ||
		(!(alTruthy(xalT15AllBound(vars, alTail(m))))) ||
		(!(alTruthy(xalT15BoundsOk(alAt(pi, 1), alTail(m), gt))))) {
		return nil
	} else {
		return []any{
			alAt(pi, 0),
			tuple,
			xalT15SubstDefs(mapKeys(alAt(pi, 3)), alAt(pi, 3), alTail(m), map[any]any{}),
			xalT15SubstBinds(mapKeys(alAt(pi, 4)), alAt(pi, 4), alTail(m), map[any]any{}),
			alSym("param"),
		}
	}
}

// True when every variable is bound.
// local
func xalT15AllBound(vars any, bm any) bool {
	if (vars == nil) {
		return true
	} else if alHas(bm, alHead(vars)) {
		return xalT15AllBound(alTail(vars), bm)
	} else {
		return nil
	}
}

// Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances.
// local
func xalT15BoundsOk(decls any, bm any, gt any) bool {
	if (decls == nil) {
		return true
	} else if alTruthy(xalT15HasAll(alTail(alHead(decls)), alGet(bm, alHead(alHead(decls))), gt)) {
		return xalT15BoundsOk(alTail(decls), bm, gt)
	} else {
		return nil
	}
}

// True when a type implements every listed single-parameter trait.
// local
func xalT15HasAll(trs any, ty any, gt any) bool {
	if (trs == nil) {
		return true
	} else if alTruthy(xalT15HasImpl1(alHead(trs), ty, gt)) {
		return xalT15HasAll(alTail(trs), ty, gt)
	} else {
		return nil
	}
}

// True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
// parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
func xalT15HasImpl1(tn string, ty any, gt any) bool {
	return ((!(member(xalT15Tkey(ty), alMapGetOr(alAt(gt, 5), tn, nil)) == nil)) ||
		(!(xalT15FindInst(tn, []any{ty}, gt) == nil)))
}

// Substitute impl variables in the parameter and return annotations of every member def.
// local
func xalT15SubstDefs(ks any, defs any, bm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xalT15SubstDefs(
			alTail(ks),
			defs,
			bm,
			alPut(acc, alHead(ks), xalT15SubstDef(alGet(defs, alHead(ks)), bm)),
		)
	}
}

// Substitute impl variables in the bound types of associated types.
// local
func xalT15SubstBinds(ks any, binds any, bm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xalT15SubstBinds(
			alTail(ks),
			binds,
			bm,
			alPut(acc, alHead(ks), xalT15Tsubst(alGet(binds, alHead(ks)), bm)),
		)
	}
}

// Substitute type variables in a def's annotations (value symbols of the same spelling are untouched).
func xalT15SubstDef(d any, bm any) any {
	return xalT15MapAnnots(
		d,
		func(ty any) any {
			return xalT15Tsubst(ty, bm)
		},
	)
}

// Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
// lambda parameters and returns in the body.
func xalT15MapAnnots(d any, fn any) any {
	sp := xalT15SplitTail(alTail(alTail(alTail(d))))
	return xalAppendFast(
		[]any{alHead(d), alHead(alTail(d)), xalT15MaParams(nth(2, d), fn)},
		xalAppendFast(xalT15MaPrefix(alHead(sp), fn), xalT15MaBodyList(alTail(sp), fn)),
	)
}

// Map the `-> R` part of a def prefix.
// local
func xalT15MaPrefix(pre any, fn any) any {
	if (pairp(pre) && alTruthy(xalArrowSymP(alHead(pre))) && pairp(alTail(pre))) {
		return alCons(alHead(pre), alCons(fn(alHead(alTail(pre))), alTail(alTail(pre))))
	} else {
		return pre
	}
}

// Map the types of a parameter list.
// local
func xalT15MaParams(ps any, fn any) any {
	if (!pairp(ps)) {
		return ps
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		return alCons(alCons(alHead(alHead(ps)), alCons(fn(alHead(alTail(alHead(ps)))), alTail(alTail(alHead(ps))))), xalT15MaParams(alTail(ps), fn))
	} else {
		return alCons(alHead(ps), xalT15MaParams(alTail(ps), fn))
	}
}

// Map the annotations of a list of body forms.
// local
func xalT15MaBodyList(xs any, fn any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xalT15MaBody(alHead(xs), fn), xalT15MaBodyList(alTail(xs), fn))
	}
}

// Map the annotations of one body form.
// local
func xalT15MaBody(e any, fn any) any {
	if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return e
	} else if alEq(alHead(e), alSym("quote")) {
		return e
	} else if (alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*")})) &&
		pairp(alTail(e)) &&
		alTruthy(xalProperListP(alHead(alTail(e))))) {
		return alCons(alHead(e), alCons(xalT15MaBinders(alHead(alTail(e)), fn), xalT15MaBodyList(alTail(alTail(e)), fn)))
	} else if (alEq(alHead(e), alSym("lambda")) &&
		pairp(alTail(e)) &&
		alTruthy(xalProperListP(alHead(alTail(e))))) {
		return alCons(alSym("lambda"), alCons(xalT15MaParams(alHead(alTail(e)), fn), func() any {
			if (pairp(alTail(alTail(e))) &&
				alTruthy(xalArrowSymP(nth(2, e))) &&
				pairp(alTail(alTail(alTail(e))))) {
				return alCons(nth(2, e), alCons(fn(nth(3, e)), xalT15MaBodyList(alTail(alTail(alTail(alTail(e)))), fn)))
			} else {
				return xalT15MaBodyList(alTail(alTail(e)), fn)
			}
		}()))
	} else {
		return alCons(alHead(e), xalT15MaBodyList(alTail(e), fn))
	}
}

// Map typed let binders.
// local
func xalT15MaBinders(bs any, fn any) any {
	if (!pairp(bs)) {
		return bs
	} else if (pairp(alHead(bs)) && pairp(alHead(alHead(bs))) && pairp(alTail(alHead(alHead(bs))))) {
		return alCons(alCons([]any{alHead(alHead(alHead(bs))), fn(alHead(alTail(alHead(alHead(bs)))))}, xalT15MaBodyList(alTail(alHead(bs)), fn)), xalT15MaBinders(alTail(bs), fn))
	} else {
		return alCons(xalT15MaBodyList(alHead(bs), fn), xalT15MaBinders(alTail(bs), fn))
	}
}

// Two impl target positions unify (a bare impl variable unifies with anything).
// local
func xalT15UnifyPos(p any, q any, vp any, vq any) bool {
	if (symbolp(p) && (!(p == nil)) && alTruthy(member(alStr(p), vp))) {
		return true
	} else if (symbolp(q) && (!(q == nil)) && alTruthy(member(alStr(q), vq))) {
		return true
	} else if (pairp(p) &&
		pairp(q) &&
		alEq(alHead(p), alHead(q)) &&
		(xalProperListLen(p) == xalProperListLen(q))) {
		return xalT15UnifyList(alTail(p), alTail(q), vp, vq)
	} else {
		return alEqual(xalT15Tkey(p), xalT15Tkey(q))
	}
}

// xal-t15-unify-pos over two equal-length position lists.
// local
func xalT15UnifyList(ps any, qs any, vp any, vq any) bool {
	if (!pairp(ps)) {
		return true
	} else if alTruthy(xalT15UnifyPos(alHead(ps), alHead(qs), vp, vq)) {
		return xalT15UnifyList(alTail(ps), alTail(qs), vp, vq)
	} else {
		return nil
	}
}

// Coherence (design 2.5): no two impls of one trait may have unifying target tuples.
// local
func xalT15ChkOverlap(tns any, gt any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		tn := alHead(tns)
		pats := xalAppendFast(
			xalT15InstPats(alMapGetOr(alAt(gt, 2), tn, nil), nil),
			xalT15PimplPats(alMapGetOr(alAt(gt, 3), tn, nil), nil),
		)
		bad := xalT15FirstOverlap(pats)
		if (bad == nil) {
			return xalT15ChkOverlap(alTail(tns), gt)
		} else {
			return alCons(nil, alCat("Impl error: overlapping impls of trait ", tn, " for ", bad))
		}
	}
}

// Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern).
// local
func xalT15InstPats(is any, acc any) any {
	if (is == nil) {
		return acc
	} else if alEq(alAt(alHead(is), 4), alSym("concrete")) {
		return xalT15InstPats(alTail(is), alCons(alCons(alAt(alHead(is), 1), nil), acc))
	} else {
		return xalT15InstPats(alTail(is), acc)
	}
}

// Parameterized impl targets as `(patterns . vars)`.
// local
func xalT15PimplPats(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xalT15PimplPats(
			alTail(ps),
			alCons(alCons(alAt(alHead(ps), 2), xalT15MapCar(alAt(alHead(ps), 1))), acc),
		)
	}
}

// First overlapping pair, described as `<t1> and <t2>`.
// local
func xalT15FirstOverlap(pats any) any {
	if (pats == nil) {
		return nil
	} else {
		hit := xalT15OverlapWith(alHead(pats), alTail(pats))
		if (hit == nil) {
			return xalT15FirstOverlap(alTail(pats))
		} else {
			return hit
		}
	}
}

// Overlap of one target with any later one.
// local
func xalT15OverlapWith(p any, qs any) any {
	if (qs == nil) {
		return nil
	} else if alTruthy(xalT15UnifyList(alHead(p), alHead(alHead(qs)), alTail(p), alTail(alHead(qs)))) {
		return alCat("(", xalT15TupleText(alHead(p)), ") and (", xalT15TupleText(alHead(alHead(qs))), ")")
	} else {
		return xalT15OverlapWith(p, alTail(qs))
	}
}

// A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection.
// local
func xalT15ModelledTyP(ty any) bool {
	if symbolp(ty) {
		return (!(alTruthy(xalSymBangP(ty)) || alTruthy(xalT15Is(ty, "fn"))))
	} else if (!(pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)))) {
		return nil
	} else if (alTruthy(xalT15Is(alHead(ty), "fn")) ||
		alTruthy(xalSymBangP(alHead(ty))) ||
		alEq(alHead(ty), alSym("quote"))) {
		return nil
	} else {
		return xalT15ModelledListP(alTail(ty))
	}
}

// xal-t15-modelled-ty-p over type arguments.
// local
func xalT15ModelledListP(xs any) bool {
	if (!pairp(xs)) {
		return true
	} else if alTruthy(xalT15ModelledTyP(alHead(xs))) {
		return xalT15ModelledListP(alTail(xs))
	} else {
		return nil
	}
}

// Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
// modelled and meeting their declared bounds).
// local
func xalT15ChkInsts(is any, gt any) any {
	if (is == nil) {
		return alCons(true, nil)
	} else {
		inst := alHead(is)
		tr := alGet(alAt(gt, 0), alAt(inst, 0))
		return xalLetOk(
			(_s(xalT15ChkInstSupers(alAt(tr, 4), tr, inst, gt)))(_b(xalT15ChkInstBinds(mapKeys(alAt(tr, 2)), tr, inst, gt))),
			xalT15ChkInsts(alTail(is), gt),
		)
	}
}

// Supertrait obligations of one instance.
// local
func xalT15ChkInstSupers(ss any, tr any, inst any, gt any) any {
	if (ss == nil) {
		return alCons(true, nil)
	} else {
		sup := stringDowncase(alStr(alHead(alHead(ss))))
		bm := xalT15ZipMap(alAt(tr, 1), alAt(inst, 1), map[any]any{})
		tup := xalT15TsubstList(alTail(alHead(ss)), bm)
		ok := func() any { if alHas(alAt(gt, 0), sup) { return (!(xalT15FindInst(sup, tup, gt) == nil)) }; return alAnd((xalProperListLen(tup) == 1), func() any { return xalT15HasImpl1(sup, alHead(tup), gt) }) }()
		if alTruthy(ok) {
			return xalT15ChkInstSupers(alTail(ss), tr, inst, gt)
		} else {
			return alCons(nil, alCat("Type error: types (", xalT15TupleText(tup), ") do not implement trait ", sup, " required by the impl of ", alAt(tr, 0), " for (", xalT15TupleText(alAt(inst, 1)), ")"))
		}
	}
}

// Map from names to values, pairwise.
func xalT15ZipMap(ks any, vs any, acc any) any {
	if ((!pairp(ks)) || (!pairp(vs))) {
		return acc
	} else {
		return xalT15ZipMap(alTail(ks), alTail(vs), alPut(acc, alHead(ks), alHead(vs)))
	}
}

// Associated type bindings of one instance.
// local
func xalT15ChkInstBinds(as any, tr any, inst any, gt any) any {
	if (as == nil) {
		return alCons(true, nil)
	} else {
		a := alHead(as)
		n := xalT15Norm(alMapGetOr(alAt(inst, 3), a, nil), gt, xalT15Budget())
		if (alHead(n) == nil) {
			return n
		} else if (!alTruthy(xalT15ModelledTyP(alTail(n)))) {
			return alCons(nil, alCat("Unmodelled associated type binding: ", a, " = ", xalT15Tkey(alTail(n)), " in the impl of ", alAt(tr, 0), " for (", xalT15TupleText(alAt(inst, 1)), ")"))
		} else if (!(alTruthy(xalT15HasAll(alGet(alAt(tr, 2), a), alTail(n), gt)))) {
			return alCons(nil, alCat("Type error: associated type ", a, " = ", xalT15Tkey(alTail(n)), " does not meet its bounds"))
		} else {
			return xalT15ChkInstBinds(alTail(as), tr, inst, gt)
		}
	}
}

// Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`.
// local
func xalT15SplitWhere(xs any, acc any) any {
	if (!pairp(xs)) {
		return alCons(reverse(acc), alSym("none"))
	} else if alEq(alHead(xs), alSym(":where")) {
		return alCons(reverse(acc), alTail(xs))
	} else {
		return xalT15SplitWhere(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`.
// local
func xalT15PreVars(ps any, vars any, cs any) any {
	if (!pairp(ps)) {
		return alCons(reverse(vars), reverse(cs))
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps)))) {
		return xalT15PreVars(
			alTail(ps),
			alCons(alStr(alHead(alHead(ps))), vars),
			xalT15Shorthand(alTail(alHead(ps)), alHead(alHead(ps)), cs),
		)
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		(!alTruthy(xalSymBangP(alHead(ps)))) &&
		(!numberp(alHead(ps)))) {
		return xalT15PreVars(alTail(ps), alCons(alStr(alHead(ps)), vars), cs)
	} else {
		return xalT15PreVars(alTail(ps), vars, cs)
	}
}

// `(a Ord Eq)` means `(Ord a) (Eq a)`.
// local
func xalT15Shorthand(trs any, v any, cs any) any {
	if (!pairp(trs)) {
		return cs
	} else {
		return xalT15Shorthand(alTail(trs), v, alCons([]any{alHead(trs), v}, cs))
	}
}

// True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here.
// local
func xalT15GenP(hdr any, gt any) bool {
	return (pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		alTruthy(func() any {
			sw := xalT15SplitWhere(alTail(hdr), nil)
			return alOr(
				(!(alEq(alTail(sw), alSym("none")))),
				func() any {
					return xalT15CsT15P(alTail(xalT15PreVars(alHead(sw), nil, nil)), gt)
				},
			)
		}()))
}

// True when some constraint names a Wave-T15 trait.
// local
func xalT15CsT15P(cs any, gt any) bool {
	if (!pairp(cs)) {
		return nil
	} else if (pairp(alHead(cs)) &&
		symbolp(alHead(alHead(cs))) &&
		alHas(alAt(gt, 0), stringDowncase(alStr(alHead(alHead(cs)))))) {
		return true
	} else {
		return xalT15CsT15P(alTail(cs), gt)
	}
}

// True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C).
// local
func xalT15LegacyOnlyP(cs any, vars any, gt any) bool {
	if (!pairp(cs)) {
		return true
	} else if (pairp(alHead(cs)) &&
		(xalProperListLen(alHead(cs)) == 2) &&
		symbolp(alHead(alHead(cs))) &&
		(!(alEq(alHead(alHead(cs)), alSym("=")))) &&
		(!(alHas(alAt(gt, 0), stringDowncase(alStr(alHead(alHead(cs))))))) &&
		symbolp(alHead(alTail(alHead(cs)))) &&
		alTruthy(member(alStr(alHead(alTail(alHead(cs)))), vars))) {
		return xalT15LegacyOnlyP(alTail(cs), vars, gt)
	} else {
		return nil
	}
}

// Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`.
// local
func xalT15ToShorthand(hdr any, cs any) any {
	return alCons(alHead(hdr), xalT15ShorthandParams(alHead(xalT15SplitWhere(alTail(hdr), nil)), cs))
}

// Attach every constraint on a variable to its header entry.
// local
func xalT15ShorthandParams(ps any, cs any) any {
	if (!pairp(ps)) {
		return nil
	} else {
		p := alHead(ps)
		v := func() any { if pairp(p) { return alHead(p) }; return p }()
		old := func() any { if pairp(p) { return alTail(p) }; return nil }()
		more := xalT15TraitsOn(v, cs)
		return alCons(func() any { if ((old == nil) && (more == nil)) { return p }; return alCons(v, xalAppendFast(old, more)) }(), xalT15ShorthandParams(alTail(ps), cs))
	}
}

// Trait names constraining one variable.
// local
func xalT15TraitsOn(v any, cs any) any {
	if (!pairp(cs)) {
		return nil
	} else if (pairp(alHead(cs)) && alEq(alHead(alTail(alHead(cs))), v)) {
		return alCons(alHead(alHead(cs)), xalT15TraitsOn(v, alTail(cs)))
	} else {
		return xalT15TraitsOn(v, alTail(cs))
	}
}

// Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
// malformed entries are rejected.
// local
func xalT15ChkCs(cs any, gt any, g string) any {
	if (cs == nil) {
		return alCons(true, nil)
	} else if (!(pairp(alHead(cs)) && alTruthy(xalProperListP(alHead(cs))) && symbolp(alHead(alHead(cs))))) {
		return alCons(nil, alCat("Type error: malformed constraint in ", g))
	} else if alEq(alHead(alHead(cs)), alSym("=")) {
		if ((xalProperListLen(alHead(cs)) == 3) &&
			pairp(alHead(alTail(alHead(cs)))) &&
			symbolp(alHead(alHead(alTail(alHead(cs))))) &&
			alHas(alAt(gt, 6), alStr(alHead(alHead(alTail(alHead(cs))))))) {
			return xalT15ChkCs(alTail(cs), gt, g)
		} else {
			return alCons(nil, alCat("Type error: malformed equality constraint in ", g))
		}
	} else if alHas(alAt(gt, 0), stringDowncase(alStr(alHead(alHead(cs))))) {
		n := xalProperListLen(alAt(alGet(alAt(gt, 0), stringDowncase(alStr(alHead(alHead(cs))))), 1))
		if (n == xalProperListLen(alTail(alHead(cs)))) {
			return xalT15ChkCs(alTail(cs), gt, g)
		} else {
			return alCons(nil, alCat("Type error: trait ", stringDowncase(alStr(alHead(alHead(cs)))), " expects ", alStr(n), " type arguments, got ", alStr(xalProperListLen(alTail(alHead(cs))))))
		}
	} else if (xalProperListLen(alHead(cs)) == 2) {
		return xalT15ChkCs(alTail(cs), gt, g)
	} else {
		return alCons(nil, alCat("Type error: constraint ", formatSexp(alHead(cs)), " names no known trait"))
	}
}

// First header variable that occurs in no parameter type and no return type outside projections (design A10).
// local
func xalT15Undetermined(vars any, ptys any, rt any, assocs any) any {
	if (vars == nil) {
		return nil
	} else if (alTruthy(xalT15MentionsListP(ptys, alHead(vars), assocs)) ||
		alTruthy(xalT15MentionsP(rt, alHead(vars), assocs))) {
		return xalT15Undetermined(alTail(vars), ptys, rt, assocs)
	} else {
		return alHead(vars)
	}
}

// Projections in a list of types: `((assoc . args) ...)`.
// local
func xalT15Projs(stk any, assocs any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!pairp(alHead(stk))) {
		return xalT15Projs(alTail(stk), assocs, acc)
	} else if (symbolp(alHead(alHead(stk))) && alHas(assocs, alStr(alHead(alHead(stk))))) {
		return xalT15Projs(alTail(stk), assocs, alCons(alHead(stk), acc))
	} else {
		return xalT15Projs(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), assocs, acc)
	}
}

// Every projection in a signature is entailed by a constraint naming its trait (design 3.4).
// local
func xalT15ChkEntail(prs any, cs any, gt any) any {
	if (prs == nil) {
		return alCons(true, nil)
	} else if alTruthy(xalT15EntailedP(alGet(alAt(gt, 6), alStr(alHead(alHead(prs)))), alTail(alHead(prs)), cs)) {
		return xalT15ChkEntail(alTail(prs), cs, gt)
	} else {
		return alCons(nil, alCat("Type error: projection ", formatSexp(alHead(prs)), " requires a (", alGet(alAt(gt, 6), alStr(alHead(alHead(prs)))), " ", xalT15TupleText(alTail(alHead(prs))), ") constraint"))
	}
}

// True when some constraint is exactly `(Trait args...)`.
// local
func xalT15EntailedP(tn string, args any, cs any) bool {
	if (cs == nil) {
		return nil
	} else if (pairp(alHead(cs)) &&
		symbolp(alHead(alHead(cs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(cs)))), tn) &&
		alEqual(xalT15Tkey(alTail(alHead(cs))), xalT15Tkey(args))) {
		return true
	} else {
		return xalT15EntailedP(tn, args, alTail(cs))
	}
}

// Most instances one generic may have (closed-world enumeration cap, as Wave-T9C).
// local
func xalT15InstCap() any {
	return 64
}

// Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
// constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
// local
func xalT15Solve(cs any, vars any, sols any, gt any) any {
	if (sols == nil) {
		return nil
	} else if (cs == nil) {
		return sols
	} else if (xalProperListLen(sols) > xalT15InstCap()) {
		return sols
	} else {
		return xalT15Solve(alTail(cs), vars, xalT15SolveOne(alHead(cs), vars, sols, gt, nil), gt)
	}
}

// Extend or filter every solution by one constraint.
// local
func xalT15SolveOne(c any, vars any, sols any, gt any, acc any) any {
	if (sols == nil) {
		return acc
	} else {
		return xalT15SolveOne(
			c,
			vars,
			alTail(sols),
			gt,
			xalAppendFast(xalT15Extend(c, vars, alHead(sols), gt), acc),
		)
	}
}

// All extensions of one solution by one constraint.
// local
func xalT15Extend(c any, vars any, s any, gt any) any {
	tn := stringDowncase(alStr(alHead(c)))
	if alEq(alHead(c), alSym("=")) {
		if alTruthy(xalT15EqHolds(alHead(alTail(c)), nth(2, c), s, gt)) {
			return []any{s}
		} else {
			return nil
		}
	} else if alHas(alAt(gt, 0), tn) {
		return xalT15ExtInsts(alTail(c), vars, s, alMapGetOr(alAt(gt, 2), tn, nil), nil)
	} else if (symbolp(alHead(alTail(c))) && alHas(s, alStr(alHead(alTail(c))))) {
		if alTruthy(xalT15HasImpl1(tn, alGet(s, alStr(alHead(alTail(c)))), gt)) {
			return []any{s}
		} else {
			return nil
		}
	} else if symbolp(alHead(alTail(c))) {
		return xalT15ExtLegacy(alStr(alHead(alTail(c))), s, alMapGetOr(alAt(gt, 5), tn, nil), nil)
	} else {
		return nil
	}
}

// Extensions of a solution through every instance of a Wave-T15 trait.
// local
func xalT15ExtInsts(args any, vars any, s any, is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		m := xalT15MatchList(args, alAt(alHead(is), 1), vars, s, map[any]any{})
		return xalT15ExtInsts(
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
func xalT15ExtLegacy(v string, s any, keys any, acc any) any {
	if (keys == nil) {
		return acc
	} else if alTruthy(stringEqAt(alHead(keys), 0, "ctor:")) {
		return xalT15ExtLegacy(v, s, alTail(keys), acc)
	} else {
		pr := tryParseLisp(alHead(keys))
		return xalT15ExtLegacy(
			v,
			s,
			alTail(keys),
			func() any { if alEq(alAt(pr, 0), alSym("ok")) { return alCons(alPut(s, v, alAt(pr, 1)), acc) }; return acc }(),
		)
	}
}

// An equality constraint holds under a solution when both sides normalize to one type.
// local
func xalT15EqHolds(lhs any, rhs any, s any, gt any) bool {
	a := xalT15Norm(xalT15Tsubst(lhs, s), gt, xalT15Budget())
	b := xalT15Norm(xalT15Tsubst(rhs, s), gt, xalT15Budget())
	return (alTruthy(alHead(a)) &&
		alTruthy(alHead(b)) &&
		alEqual(xalT15Tkey(alTail(a)), xalT15Tkey(alTail(b))))
}

// Variables a constraint list mentions (they must all be bound by every solution).
// local
func xalT15CsVars(cs any, vars any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xalT15CsVars(alTail(cs), vars, xalT15VarsIn([]any{alHead(cs)}, vars, acc))
	}
}

// Header variables occurring in a form list.
// local
func xalT15VarsIn(stk any, vars any, acc any) any {
	if (stk == nil) {
		return acc
	} else if pairp(alHead(stk)) {
		return xalT15VarsIn(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), vars, acc)
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(member(alStr(alHead(stk)), vars)) &&
		(!(alTruthy(member(alStr(alHead(stk)), acc))))) {
		return xalT15VarsIn(alTail(stk), vars, alCons(alStr(alHead(stk)), acc))
	} else {
		return xalT15VarsIn(alTail(stk), vars, acc)
	}
}

// Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
// variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
// target must check at least one instance).
// local
func xalT15ParseGen(f any, gt any) any {
	hdr := alHead(alTail(f))
	g := stringDowncase(alStr(alHead(hdr)))
	sw := xalT15SplitWhere(alTail(hdr), nil)
	pv := xalT15PreVars(alHead(sw), nil, nil)
	vars := alHead(pv)
	cs := xalAppendFast(
		alTail(pv),
		func() any { if alEq(alTail(sw), alSym("none")) { return nil }; return alTail(sw) }(),
	)
	sp := xalT15SplitTail(alTail(alTail(alTail(f))))
	rt := func() any { if (pairp(alHead(sp)) && alTruthy(xalArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
	ptys := xalT15ParamTys(nth(2, f), nil)
	return xalLetOk(
		(_v(xalT15ChkTvars(xalT15Syms(vars), map[any]any{}, alCat("generic ", g))))(
			_e(func() any { if ((!(alEq(alTail(sw), alSym("none")))) && (alTail(sw) == nil)) { return alCons(nil, "Type error: :where needs at least one constraint") }; return alCons(true, nil) }()),
			_c(xalT15ChkCs(cs, gt, g)),
			_d(
				func() any {
					u := xalT15Undetermined(vars, ptys, rt, alAt(gt, 6))
					if (u == nil) {
						return alCons(true, nil)
					} else {
						return alCons(nil, alCat("Type error: type parameter ", u, " of ", g, " is not determined by its parameters or result", " (it appears only in :where or inside projections)"))
					}
				}(),
			),
			_n(xalT15ChkEntail(xalT15Projs(alCons(rt, ptys), alAt(gt, 6), nil), cs, gt)),
		),
		func() any {
			cvars := xalT15CsVars(cs, vars, nil)
			sols := xalT15FullSols(xalT15Solve(cs, vars, []any{map[any]any{}}, gt), cvars, nil)
			if (xalProperListLen(sols) > xalT15InstCap()) {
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
func xalT15FullSols(sols any, cvars any, acc any) any {
	if (sols == nil) {
		return reverse(acc)
	} else if (!(alTruthy(xalT15AllBound(cvars, alHead(sols))))) {
		return xalT15FullSols(alTail(sols), cvars, acc)
	} else if alTruthy(xalT15SolMember(xalT15SolKey(alHead(sols), cvars), acc, cvars)) {
		return xalT15FullSols(alTail(sols), cvars, acc)
	} else {
		return xalT15FullSols(alTail(sols), cvars, alCons(alHead(sols), acc))
	}
}

// Binding key of a solution over the constrained variables.
// local
func xalT15SolKey(s any, cvars any) string {
	return xalT15Tkey(xalT15SolTuple(s, cvars))
}

// Bound types of the constrained variables, in order.
// local
func xalT15SolTuple(s any, cvars any) any {
	if (cvars == nil) {
		return nil
	} else {
		return alCons(alGet(s, alHead(cvars)), xalT15SolTuple(s, alTail(cvars)))
	}
}

// True when a solution with this key is already present.
// local
func xalT15SolMember(k string, sols any, cvars any) bool {
	if (sols == nil) {
		return nil
	} else if alEqual(xalT15SolKey(alHead(sols), cvars), k) {
		return true
	} else {
		return xalT15SolMember(k, alTail(sols), cvars)
	}
}

// Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys).
func xalT15ImplName(tn string, tuple any, m string) any {
	return alSym(alCat("__xt15_impl_", xalT15cZenc(tn), "_", xalT15Comps(tuple), "_", xalT15cZenc(m)))
}

// Tuple components joined by `__`.
// local
func xalT15Comps(tuple any) string {
	if (alTail(tuple) == nil) {
		return xalT15cZenc(xalT15Tkey(alHead(tuple)))
	} else {
		return alCat(xalT15cZenc(xalT15Tkey(alHead(tuple))), "__", xalT15Comps(alTail(tuple)))
	}
}

// Name of a generic's instance at a solution tuple.
func xalT15GenInstName(g string, tuple any) any {
	return alSym(alCat(g, "__xt15_", func() any { if (tuple == nil) { return "unit" }; return xalT15Comps(tuple) }()))
}

// Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
// `(trait . tuple)` a parameterized impl may still supply.
// local
func xalT15Wok(e any, ty any) any {
	return []any{true, e, ty, nil}
}

// Failure result of the trait walker.
// local
func xalT15Wbad(msg string, need any) any {
	return []any{nil, msg, nil, need}
}

// Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection.
// local
func xalT15TraitBm(tr any, tuple any) any {
	return xalT15AssocBm(mapKeys(alAt(tr, 2)), tuple, xalT15ZipMap(alAt(tr, 1), tuple, map[any]any{}))
}

// Add `a -> (a t1 ... tn)` for every associated type name.
// local
func xalT15AssocBm(as any, tuple any, bm any) any {
	if (as == nil) {
		return bm
	} else {
		return xalT15AssocBm(alTail(as), tuple, alPut(bm, alHead(as), alCons(alSym(alHead(as)), tuple)))
	}
}

// Normalized type or nil (resolution failures read as unknown, which only weakens inference).
// local
func xalT15NormOrNil(ty any, gt any) any {
	r := xalT15Norm(ty, gt, xalT15Budget())
	if alTruthy(alHead(r)) {
		return alTail(r)
	} else {
		return nil
	}
}

// Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
// expected result type, projection arguments checked last, no unique-impl fallback.
// local
func xalT15ResMethod(tr any, mrec any, atys any, want any, gt any) any {
	tps := alAt(tr, 1)
	ptys := xalT15ParamTys(alAt(mrec, 1), nil)
	m1 := xalT15MatchList(ptys, atys, tps, map[any]any{}, alAt(gt, 6))
	m2 := func() any { if (alTruthy(alHead(m1)) && (!(want == nil)) && (!(alAt(mrec, 2) == nil))) { return xalT15Match(alAt(mrec, 2), want, tps, alTail(m1), alAt(gt, 6)) }; return m1 }()
	if (alHead(m1) == nil) {
		return xalT15Wbad(
			alCat("Type error: arguments of trait method ", alAt(mrec, 0), " do not match its declared types"),
			nil,
		)
	} else if (alHead(m2) == nil) {
		return xalT15Wbad(
			alCat("Type error: result of trait method ", alAt(mrec, 0), " does not match the expected type"),
			nil,
		)
	} else if (!(alTruthy(xalT15AllBound(tps, alTail(m2))))) {
		return xalT15Wbad(
			alCat("Type error: cannot determine type parameter ", xalT15FirstUnbound(tps, alTail(m2)), " of trait ", alAt(tr, 0), " at call to ", alAt(mrec, 0), "; annotate the expected result type"),
			nil,
		)
	} else {
		tuple := xalT15SolTuple(alTail(m2), tps)
		inst := xalT15FindInst(alAt(tr, 0), tuple, gt)
		bm := xalT15TraitBm(tr, tuple)
		if (inst == nil) {
			return xalT15Wbad(
				alCat("Type error: types (", xalT15TupleText(tuple), ") do not implement trait ", alAt(tr, 0)),
				alCons(alAt(tr, 0), tuple),
			)
		} else if (!(alTruthy(xalT15ProjArgsOk(ptys, atys, bm, gt)))) {
			return xalT15Wbad(
				alCat("Type error: an argument of trait method ", alAt(mrec, 0), " does not match its associated type"),
				nil,
			)
		} else {
			return xalT15Wok(
				xalT15ImplName(alAt(tr, 0), tuple, alAt(mrec, 0)),
				xalT15NormOrNil(xalT15Tsubst(alAt(mrec, 2), bm), gt),
			)
		}
	}
}

// First unbound variable.
// local
func xalT15FirstUnbound(vars any, bm any) any {
	if (vars == nil) {
		return "?"
	} else if alHas(bm, alHead(vars)) {
		return xalT15FirstUnbound(alTail(vars), bm)
	} else {
		return alHead(vars)
	}
}

// Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known.
// local
func xalT15ProjArgsOk(ptys any, atys any, bm any, gt any) bool {
	if (!pairp(ptys)) {
		return true
	} else if (alTruthy(xalT15WildP(alHead(atys))) ||
		(xalT15Projs([]any{alHead(ptys)}, alAt(gt, 6), nil) == nil) ||
		(symbolp(alHead(ptys)) && (!(alHas(alAt(gt, 6), alStr(alHead(ptys))))))) {
		return xalT15ProjArgsOk(alTail(ptys), alTail(atys), bm, gt)
	} else {
		n := xalT15NormOrNil(xalT15Tsubst(alHead(ptys), bm), gt)
		return ((!(n == nil)) &&
			alEqual(xalT15Tkey(n), xalT15Tkey(alHead(atys))) &&
			alTruthy(xalT15ProjArgsOk(alTail(ptys), alTail(atys), bm, gt)))
	}
}

// Resolve a call to a constrained generic to one of its instances.
// local
func xalT15ResGen(gr any, atys any, want any, gt any) any {
	f := alAt(gr, 4)
	ptys := xalT15ParamTys(nth(2, f), nil)
	sp := xalT15SplitTail(alTail(alTail(alTail(f))))
	rt := func() any { if (pairp(alHead(sp)) && alTruthy(xalArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
	m1 := xalT15MatchList(ptys, atys, alAt(gr, 1), map[any]any{}, alAt(gt, 6))
	m2 := func() any { if (alTruthy(alHead(m1)) && (!(want == nil)) && (!(rt == nil))) { return xalT15Match(rt, want, alAt(gr, 1), alTail(m1), alAt(gt, 6)) }; return m1 }()
	if (!(alTruthy(alHead(m1)) && alTruthy(alHead(m2)))) {
		return xalT15Wbad(
			alCat("Type error: arguments of ", alAt(gr, 0), " do not match its declared types"),
			nil,
		)
	} else if (!(alTruthy(xalT15AllBound(alAt(gr, 2), alTail(m2))))) {
		return xalT15Wbad(
			alCat("Type error: cannot determine type parameter ", xalT15FirstUnbound(alAt(gr, 2), alTail(m2)), " of ", alAt(gr, 0), " at this call; annotate the expected result type"),
			nil,
		)
	} else {
		tuple := xalT15SolTuple(alTail(m2), alAt(gr, 2))
		sol := xalT15FindSol(alAt(gr, 5), xalT15Tkey(tuple), alAt(gr, 2))
		if (sol == nil) {
			return xalT15Wbad(xalT15GenMiss(gr, alTail(m2), gt), nil)
		} else {
			return xalT15Wok(
				xalT15GenInstName(alAt(gr, 0), tuple),
				xalT15NormOrNil(xalT15Tsubst(rt, alTail(m2)), gt),
			)
		}
	}
}

// Solution with a given binding key.
// local
func xalT15FindSol(sols any, k string, cvars any) any {
	if (sols == nil) {
		return nil
	} else if alEqual(xalT15SolKey(alHead(sols), cvars), k) {
		return alHead(sols)
	} else {
		return xalT15FindSol(alTail(sols), k, cvars)
	}
}

// Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one.
// local
func xalT15GenMiss(gr any, bm any, gt any) string {
	eqc := xalT15FailingEq(alAt(gr, 3), bm, gt)
	if (eqc == nil) {
		return alCat("Type error: types (", xalT15TupleText(xalT15SolTuple(bm, alAt(gr, 2))), ") do not satisfy the constraints of ", alAt(gr, 0))
	} else {
		return alCat("Type error: ", formatSexp(xalT15Tsubst(alHead(alTail(eqc)), bm)), " is ", func() any {
			n := xalT15NormOrNil(xalT15Tsubst(alHead(alTail(eqc)), bm), gt)
			if (n == nil) {
				return "unresolved"
			} else {
				return xalT15Tkey(n)
			}
		}(), ", but ", alAt(gr, 0), " requires ", xalT15Tkey(nth(2, eqc)))
	}
}

// First equality constraint that fails under a binding.
// local
func xalT15FailingEq(cs any, bm any, gt any) any {
	if (cs == nil) {
		return nil
	} else if (alEq(alHead(alHead(cs)), alSym("=")) &&
		(!(alTruthy(xalT15EqHolds(alHead(alTail(alHead(cs))), nth(2, alHead(cs)), bm, gt))))) {
		return alHead(cs)
	} else {
		return xalT15FailingEq(alTail(cs), bm, gt)
	}
}

// Type of a builtin call from the verifier's own operator tables (nil when unknown).
// local
func xalT15BuiltinTy(hd any, atys any) any {
	s := stringDowncase(alStr(hd))
	if alTruthy(xalT15cBoolOpP(s)) {
		return alSym("bool")
	} else if alTruthy(xalT15cIntOpP(s)) {
		return alSym("i64")
	} else if alTruthy(xalT15cStrOpP(s)) {
		return alSym("str")
	} else if (alTruthy(xalT15cRingOpP(s)) && pairp(atys) && alTruthy(xalT15AllTy(atys, alSym("i64")))) {
		return alSym("i64")
	} else if (alEqual(s, "car") && pairp(atys)) {
		return xalT15cCarTy(alHead(atys))
	} else if (alEqual(s, "cdr") && pairp(atys)) {
		return xalT15cCdrTy(alHead(atys))
	} else if (alEqual(s, "cons") &&
		(xalProperListLen(atys) == 2) &&
		(!(alHead(atys) == nil)) &&
		(!(alHead(alTail(atys)) == nil))) {
		if (pairp(alHead(alTail(atys))) &&
			alEq(alHead(alHead(alTail(atys))), alSym("list")) &&
			alEqual(xalT15Tkey(alHead(alTail(alHead(alTail(atys))))), xalT15Tkey(alHead(atys)))) {
			return alHead(alTail(atys))
		} else {
			return []any{alSym("pair"), alHead(atys), alHead(alTail(atys))}
		}
	} else if (alEqual(s, "list") &&
		pairp(atys) &&
		(!(alHead(atys) == nil)) &&
		alTruthy(xalT15AllTy(atys, alHead(atys)))) {
		return []any{alSym("list"), alHead(atys)}
	} else {
		return nil
	}
}

// True when every type of a list has the key of `ty`.
// local
func xalT15AllTy(tys any, ty any) bool {
	if (tys == nil) {
		return true
	} else if ((!(alHead(tys) == nil)) && alEqual(xalT15Tkey(alHead(tys)), xalT15Tkey(ty))) {
		return xalT15AllTy(alTail(tys), ty)
	} else {
		return nil
	}
}

// Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`.
// local
func xalT15TwArgs(xs any, wants any, env any, gt any, acc any, tacc any) any {
	if (!pairp(xs)) {
		return []any{true, reverse(acc), reverse(tacc), nil}
	} else {
		r := xalT15Tw(
			alHead(xs),
			env,
			func() any { if pairp(wants) { return alHead(wants) }; return nil }(),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15TwArgs(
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
func xalT15ClosedWants(ptys any, vars any, assocs any) any {
	if (!pairp(ptys)) {
		return nil
	} else if ((alHead(ptys) == nil) ||
		(!(xalT15VarsIn([]any{alHead(ptys)}, vars, nil) == nil)) ||
		(!(xalT15Projs([]any{alHead(ptys)}, assocs, nil) == nil))) {
		return alCons(nil, xalT15ClosedWants(alTail(ptys), vars, assocs))
	} else {
		return alCons(alHead(ptys), xalT15ClosedWants(alTail(ptys), vars, assocs))
	}
}

// Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
// and the expected type `want`) into its monomorphic instance, threading local types through binders.
func xalT15Tw(e any, env any, want any, gt any) any {
	if numberp(e) {
		return xalT15Wok(
			e,
			func() any { if alTruthy(xalT15cBigintP(e)) { return alSym("int") }; return alSym("i64") }(),
		)
	} else if stringp(e) {
		return xalT15Wok(e, alSym("str"))
	} else if alEq(e, true) {
		return xalT15Wok(e, alSym("bool"))
	} else if symbolp(e) {
		return xalT15Wok(
			e,
			func() any { if ((!(e == nil)) && alHas(env, e) && (!(alEq(alGet(env, e), alSym("none"))))) { return alGet(env, e) }; return nil }(),
		)
	} else if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return xalT15Wok(e, nil)
	} else if alEq(alHead(e), alSym("quote")) {
		return xalT15Wok(
			e,
			func() any { if (pairp(alTail(e)) && symbolp(alHead(alTail(e)))) { return alSym("sym") }; return nil }(),
		)
	} else if (!symbolp(alHead(e))) {
		r := xalT15TwArgs(e, nil, env, gt, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15Wok(alAt(r, 1), nil)
		}
	} else if alHas(env, alHead(e)) {
		return xalT15TwPlain(e, env, gt)
	} else if alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*"), alSym("par-let")})) {
		return xalT15TwLet(e, env, want, gt)
	} else if alTruthy(member(alHead(e), []any{alSym("bind"), alSym("mv-let"), alSym("match"), alSym("case")})) {
		return xalT15TwScoped(e, env, gt)
	} else if alEq(alHead(e), alSym("lambda")) {
		return xalT15TwLambda(e, env, gt)
	} else if alTruthy(member(alHead(e), []any{alSym("if"), alSym("progn"), alSym("when"), alSym("unless")})) {
		return xalT15TwCtl(e, env, want, gt)
	} else if alEq(alHead(e), alSym("cond")) {
		return xalT15TwCond(e, env, want, gt)
	} else {
		return xalT15TwCall(e, env, want, gt)
	}
}

// `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
// binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
// local
func xalT15TwScoped(e any, env any, gt any) any {
	if (!(pairp(alTail(e)) && pairp(alTail(alTail(e))))) {
		return xalT15TwPlain(e, env, gt)
	} else {
		bindP := member(alHead(e), []any{alSym("bind"), alSym("mv-let")})
		pr := xalT15Tw(
			func() any { if alTruthy(bindP) { return nth(2, e) }; return alHead(alTail(e)) }(),
			env,
			nil,
			gt,
		)
		if (alAt(pr, 0) == nil) {
			return pr
		} else if alTruthy(bindP) {
			r := xalT15TwTails(
				alTail(alTail(alTail(e))),
				xalT15EnvNone(xalT15PatSyms(alHead(alTail(e)), nil), env),
				nil,
				gt,
				nil,
				nil,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xalT15Wok(alCons(alHead(e), alCons(alHead(alTail(e)), alCons(alAt(pr, 1), alAt(r, 1)))), nil)
			}
		} else {
			r := xalT15TwArms(alTail(alTail(e)), env, alEq(alHead(e), alSym("match")), gt, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xalT15Wok(alCons(alHead(e), alCons(alAt(pr, 1), alAt(r, 1))), nil)
			}
		}
	}
}

// Clauses of `match` / `case` for the trait walker.
// local
func xalT15TwArms(cls any, env any, pat bool, gt any, acc any) any {
	if (!pairp(cls)) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)))) {
			return []any{nil, "Trait error: malformed match or case clause"}
		} else {
			r := xalT15TwTails(
				alTail(cl),
				func() any { if alTruthy(pat) { return xalT15EnvNone(xalT15PatSyms(alHead(cl), nil), env) }; return env }(),
				nil,
				gt,
				nil,
				nil,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xalT15TwArms(alTail(cls), env, pat, gt, alCons(alCons(alHead(cl), alAt(r, 1)), acc))
			}
		}
	}
}

// A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables.
// local
func xalT15TwPlain(e any, env any, gt any) any {
	r := xalT15TwArgs(alTail(e), nil, env, gt, nil, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xalT15Wok(
			alCons(alHead(e), alAt(r, 1)),
			func() any { if alHas(env, alHead(e)) { return nil }; return xalT15BuiltinTy(alHead(e), alAt(r, 2)) }(),
		)
	}
}

// Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else.
// local
func xalT15TwCall(e any, env any, want any, gt any) any {
	h := stringDowncase(alStr(alHead(e)))
	if alHas(alAt(gt, 1), h) {
		tr := alGet(alAt(gt, 0), alGet(alAt(gt, 1), h))
		mrec := xalT15FindMrec(alAt(tr, 3), h)
		r := xalT15TwArgs(
			alTail(e),
			xalT15ClosedWants(xalT15ParamTys(alAt(mrec, 1), nil), alAt(tr, 1), alAt(gt, 6)),
			env,
			gt,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			rr := xalT15ResMethod(tr, mrec, alAt(r, 2), want, gt)
			if (alAt(rr, 0) == nil) {
				return rr
			} else {
				return xalT15Wok(alCons(alAt(rr, 1), alAt(r, 1)), alAt(rr, 2))
			}
		}
	} else if alHas(alAt(gt, 4), h) {
		gr := alGet(alAt(gt, 4), h)
		r := xalT15TwArgs(
			alTail(e),
			xalT15ClosedWants(xalT15ParamTys(nth(2, alAt(gr, 4)), nil), alAt(gr, 1), alAt(gt, 6)),
			env,
			gt,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			rr := xalT15ResGen(gr, alAt(r, 2), want, gt)
			if (alAt(rr, 0) == nil) {
				return rr
			} else {
				return xalT15Wok(alCons(alAt(rr, 1), alAt(r, 1)), alAt(rr, 2))
			}
		}
	} else if alHas(alAt(gt, 7), h) {
		sig := alGet(alAt(gt, 7), h)
		r := xalT15TwArgs(
			alTail(e),
			xalT15ClosedWants(alHead(alTail(sig)), alHead(sig), alAt(gt, 6)),
			env,
			gt,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15Wok(
				alCons(alHead(e), alAt(r, 1)),
				func() any { if ((!(nth(2, sig) == nil)) && (xalT15VarsIn([]any{nth(2, sig)}, alHead(sig), nil) == nil)) { return nth(2, sig) }; return nil }(),
			)
		}
	} else {
		return xalT15TwPlain(e, env, gt)
	}
}

// Method record by name.
// local
func xalT15FindMrec(ms any, h string) any {
	if (ms == nil) {
		return nil
	} else if alEqual(alAt(alHead(ms), 0), h) {
		return alHead(ms)
	} else {
		return xalT15FindMrec(alTail(ms), h)
	}
}

// let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one.
// local
func xalT15TwLet(e any, env any, want any, gt any) any {
	if (!(pairp(alTail(e)) && alTruthy(xalProperListP(alHead(alTail(e)))))) {
		return xalT15TwPlain(e, env, gt)
	} else {
		br := xalT15TwBinds(alHead(alTail(e)), env, alEq(alHead(e), alSym("let*")), env, gt, nil)
		if (alAt(br, 0) == nil) {
			return br
		} else {
			r := xalT15TwTails(alTail(alTail(e)), alAt(br, 2), want, gt, nil, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xalT15Wok(alCons(alHead(e), alCons(alAt(br, 1), alAt(r, 1))), alAt(r, 2))
			}
		}
	}
}

// Rewrite bindings; returns `(vec ok binds env need)`.
// local
func xalT15TwBinds(bs any, env any, seq bool, outer any, gt any, acc any) any {
	if (!pairp(bs)) {
		return []any{true, reverse(acc), env, nil}
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil))) {
			return xalT15TwBinds(alTail(bs), env, seq, outer, gt, alCons(b, acc))
		} else {
			typed := pairp(alHead(b))
			nm := func() any { if alTruthy(typed) { return alHead(alHead(b)) }; return alHead(b) }()
			ty := func() any { if alTruthy(typed) { return alHead(alTail(alHead(b))) }; return nil }()
			r := xalT15Tw(
				alHead(alTail(b)),
				func() any { if alTruthy(seq) { return env }; return outer }(),
				ty,
				gt,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xalT15TwBinds(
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
func xalT15TwTails(xs any, env any, want any, gt any, acc any, ty any) any {
	if (!pairp(xs)) {
		return []any{true, reverse(acc), ty, nil}
	} else {
		r := xalT15Tw(
			alHead(xs),
			env,
			func() any { if (alTail(xs) == nil) { return want }; return nil }(),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15TwTails(alTail(xs), env, want, gt, alCons(alAt(r, 1), acc), alAt(r, 2))
		}
	}
}

// if / progn / when / unless.
// local
func xalT15TwCtl(e any, env any, want any, gt any) any {
	if alEq(alHead(e), alSym("progn")) {
		r := xalT15TwTails(alTail(e), env, want, gt, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15Wok(alCons(alSym("progn"), alAt(r, 1)), alAt(r, 2))
		}
	} else if (!pairp(alTail(e))) {
		return xalT15Wok(e, nil)
	} else {
		c := xalT15Tw(alHead(alTail(e)), env, nil, gt)
		if (alAt(c, 0) == nil) {
			return c
		} else {
			r := xalT15TwBranches(alTail(alTail(e)), env, want, gt, nil, nil, alEq(alHead(e), alSym("if")))
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xalT15Wok(alCons(alHead(e), alCons(alAt(c, 1), alAt(r, 1))), alAt(r, 2))
			}
		}
	}
}

// Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`.
// local
func xalT15TwBranches(xs any, env any, want any, gt any, acc any, tys any, all bool) any {
	if (!pairp(xs)) {
		return []any{
			true,
			reverse(acc),
			func() any {
				if (alTruthy(all) && pairp(tys) && alTruthy(xalT15AllTy(tys, alHead(tys)))) {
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
		r := xalT15Tw(
			alHead(xs),
			env,
			func() any { if (alTruthy(all) || (alTail(xs) == nil)) { return want }; return nil }(),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15TwBranches(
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
func xalT15TwCond(e any, env any, want any, gt any) any {
	r := xalT15TwCls(alTail(e), env, want, gt, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xalT15Wok(alCons(alSym("cond"), alAt(r, 1)), nil)
	}
}

// Loop of xal-t15-tw-cond.
// local
func xalT15TwCls(cls any, env any, want any, gt any, acc any) any {
	if (!pairp(cls)) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)))) {
			return xalT15TwCls(alTail(cls), env, want, gt, alCons(cl, acc))
		} else {
			r := xalT15TwArgs(cl, alCons(nil, xalT15LastWant(alTail(cl), want)), env, gt, nil, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xalT15TwCls(alTail(cls), env, want, gt, alCons(alAt(r, 1), acc))
			}
		}
	}
}

// Expected types for a clause body: only its last form inherits.
// local
func xalT15LastWant(xs any, want any) any {
	if (!pairp(xs)) {
		return nil
	} else if (alTail(xs) == nil) {
		return []any{want}
	} else {
		return alCons(nil, xalT15LastWant(alTail(xs), want))
	}
}

// Bind typed parameters to their types and shadow untyped ones.
// local
func xalT15ParamEnv(ps any, env any) any {
	if (!pairp(ps)) {
		return env
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		return xalT15ParamEnv(alTail(ps), alPut(env, alHead(ps), alSym("none")))
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && pairp(alTail(alHead(ps)))) {
		return xalT15ParamEnv(alTail(ps), alPut(env, alHead(alHead(ps)), alHead(alTail(alHead(ps)))))
	} else {
		return xalT15ParamEnv(alTail(ps), env)
	}
}

// lambda.
// local
func xalT15TwLambda(e any, env any, gt any) any {
	if (!(pairp(alTail(e)) && alTruthy(xalProperListP(alHead(alTail(e)))))) {
		return xalT15TwPlain(e, env, gt)
	} else {
		hasRet := alAnd(
			pairp(alTail(alTail(e))),
			func() any {
				return alAnd(xalArrowSymP(nth(2, e)), func() any { return pairp(alTail(alTail(alTail(e)))) })
			},
		)
		head := func() any { if alTruthy(hasRet) { return []any{alSym("lambda"), alHead(alTail(e)), nth(2, e), nth(3, e)} }; return []any{alSym("lambda"), alHead(alTail(e))} }()
		body := func() any { if alTruthy(hasRet) { return alTail(alTail(alTail(alTail(e)))) }; return alTail(alTail(e)) }()
		r := xalT15TwTails(
			body,
			xalT15ParamEnv(alHead(alTail(e)), env),
			func() any { if alTruthy(hasRet) { return nth(3, e) }; return nil }(),
			gt,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15Wok(xalAppendFast(head, alAt(r, 1)), nil)
		}
	}
}

// Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation.
func xalT15TwDef(d any, gt any) any {
	if (!(alTruthy(xalProperListP(d)) &&
		(xalProperListLen(d) >= 4) &&
		alTruthy(xalProperListP(nth(2, d))))) {
		return xalT15Wok(d, nil)
	} else {
		sp := xalT15SplitTail(alTail(alTail(alTail(d))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xalArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
		env := xalT15ParamEnv(nth(2, d), map[any]any{})
		r := xalT15TwTails(alTail(sp), env, rt, gt, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15Wok(
				xalAppendFast(
					[]any{alHead(d), alHead(alTail(d)), nth(2, d)},
					xalAppendFast(alHead(sp), alAt(r, 1)),
				),
				nil,
			)
		}
	}
}

// Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects.
// local
func xalT15NormDef(d any, gt any) any {
	return xalT15MapAnnots(
		d,
		func(ty any) any {
			r := xalT15Norm(ty, gt, xalT15Budget())
			if alTruthy(alHead(r)) {
				return alTail(r)
			} else {
				return alSym("__xal_unresolved")
			}
		},
	)
}

// Finish an emitted def: normalize, reject unresolved projections, rewrite its calls.
// local
func xalT15FinishDef(d any, gt any) any {
	nd := xalT15NormDef(d, gt)
	if (!(xalT15FindSym([]any{nd}, "__xal_unresolved") == nil)) {
		return xalT15Wbad(
			alCat("Unmodelled associated type binding: unresolved projection in ", formatSexp(alHead(alTail(d)))),
			nil,
		)
	} else {
		return xalT15TwDef(nd, gt)
	}
}

// Emit every method of one instance as a monomorphic def.
// local
func xalT15EmitInst(inst any, gt any, acc any) any {
	tr := alGet(alAt(gt, 0), alAt(inst, 0))
	return xalT15EmitMethods(alAt(tr, 3), tr, inst, gt, acc)
}

// Loop of xal-t15-emit-inst over the trait's methods (impl definitions first, then defaults).
// local
func xalT15EmitMethods(ms any, tr any, inst any, gt any, acc any) any {
	if (ms == nil) {
		return []any{true, acc, nil, nil}
	} else {
		m := alHead(ms)
		own := alMapGetOr(alAt(inst, 2), alAt(m, 0), nil)
		bm := xalT15BindAssocs(
			mapKeys(alAt(tr, 2)),
			inst,
			func() any { if (own == nil) { return xalT15ZipMap(alAt(tr, 1), alAt(inst, 1), map[any]any{}) }; return map[any]any{} }(),
		)
		d := xalT15SubstDef(func() any { if (own == nil) { return alAt(m, 4) }; return own }(), bm)
		r := xalT15FinishDef(
			alCons(alHead(d), alCons(xalT15ImplName(alAt(tr, 0), alAt(inst, 1), alAt(m, 0)), alTail(alTail(d)))),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15EmitMethods(alTail(ms), tr, inst, gt, alCons(alAt(r, 1), acc))
		}
	}
}

// Map each bare associated type name to the instance's binding.
// local
func xalT15BindAssocs(as any, inst any, bm any) any {
	if (as == nil) {
		return bm
	} else {
		return xalT15BindAssocs(
			alTail(as),
			inst,
			alPut(bm, alHead(as), alMapGetOr(alAt(inst, 3), alHead(as), nil)),
		)
	}
}

// Emit every instance of one constrained generic.
// local
func xalT15EmitGen(gr any, sols any, gt any, acc any) any {
	if (sols == nil) {
		return []any{true, acc, nil, nil}
	} else {
		f := alAt(gr, 4)
		tuple := xalT15SolTuple(alHead(sols), alAt(gr, 2))
		free := xalT15FreeVars(alAt(gr, 1), alAt(gr, 2))
		nm := xalT15GenInstName(alAt(gr, 0), tuple)
		d := xalT15SubstDef(f, alHead(sols))
		r := xalT15FinishDef(
			alCons(alHead(d), alCons(func() any { if (free == nil) { return nm }; return alCons(nm, xalT15Syms(free)) }(), alTail(alTail(d)))),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15EmitGen(gr, alTail(sols), gt, alCons(alAt(r, 1), acc))
		}
	}
}

// Header variables no constraint binds (they stay ordinary type parameters of every instance).
// local
func xalT15FreeVars(vars any, cvars any) any {
	if (vars == nil) {
		return nil
	} else if alTruthy(member(alHead(vars), cvars)) {
		return xalT15FreeVars(alTail(vars), cvars)
	} else {
		return alCons(alHead(vars), xalT15FreeVars(alTail(vars), cvars))
	}
}

// True for an impl form of a Wave-T15 trait (either shape).
// local
func xalT15T15ImplP(f any, gt any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("impl")) &&
		alTruthy(xalProperListP(f)) &&
		(xalProperListLen(f) >= 2) &&
		alTruthy(func() any {
			h := func() any { if alTruthy(xalT15PimplP(f)) { return nth(2, f) }; return alHead(alTail(f)) }()
			return (pairp(h) && symbolp(alHead(h)) && alHas(alAt(gt, 0), stringDowncase(alStr(alHead(h)))))
		}()))
}

// Rewrite one program form for emission: Wave-T15 declarations vanish (their instances are emitted separately),
// legacy `:where` headers become Wave-T9C shorthand, and every def body is rewritten.
// local
func xalT15EmitForm(f any, gt any) any {
	if (!pairp(f)) {
		return xalT15Wok([]any{f}, nil)
	} else if alTruthy(xalT15TraitP(f)) {
		return xalT15Wok(nil, nil)
	} else if alTruthy(xalT15T15ImplP(f, gt)) {
		return xalT15Wok(nil, nil)
	} else if (alTruthy(xalT15cDefHeadP(alHead(f))) &&
		pairp(alTail(f)) &&
		pairp(alHead(alTail(f))) &&
		alHas(alAt(gt, 4), stringDowncase(alStr(alHead(alHead(alTail(f))))))) {
		return xalT15Wok(nil, nil)
	} else if (alTruthy(xalT15cDefHeadP(alHead(f))) &&
		pairp(alTail(f)) &&
		alTruthy(xalT15WhereHdrP(alHead(alTail(f))))) {
		sw := xalT15SplitWhere(alTail(alHead(alTail(f))), nil)
		r := xalT15TwDef(
			alCons(alHead(f), alCons(xalT15ToShorthand(alHead(alTail(f)), alTail(sw)), alTail(alTail(f)))),
			gt,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15Wok([]any{alAt(r, 1)}, nil)
		}
	} else if alTruthy(xalT15cDefHeadP(alHead(f))) {
		r := xalT15TwDef(f, gt)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15Wok([]any{alAt(r, 1)}, nil)
		}
	} else if (alTruthy(member(alHead(f), []any{alSym("impl"), alSym("trait")})) &&
		alTruthy(xalProperListP(f))) {
		r := xalT15TwMembers(alTail(f), gt, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15Wok([]any{alCons(alHead(f), alAt(r, 1))}, nil)
		}
	} else {
		return xalT15Wok([]any{f}, nil)
	}
}

// Rewrite the defs among legacy impl and trait members.
// local
func xalT15TwMembers(ms any, gt any, acc any) any {
	if (!pairp(ms)) {
		return []any{true, reverse(acc), nil, nil}
	} else if (pairp(alHead(ms)) && alTruthy(xalT15cDefHeadP(alHead(alHead(ms))))) {
		r := xalT15TwDef(alHead(ms), gt)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15TwMembers(alTail(ms), gt, alCons(alAt(r, 1), acc))
		}
	} else {
		return xalT15TwMembers(alTail(ms), gt, alCons(alHead(ms), acc))
	}
}

// Emit a whole program for one instance universe.
// local
func xalT15EmitAll(forms any, gt any, acc any) any {
	if (forms == nil) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		r := xalT15EmitForm(alHead(forms), gt)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15EmitAll(alTail(forms), gt, xalRevAppend(alAt(r, 1), acc))
		}
	}
}

// Emit every Wave-T15 instance method and generic instance.
// local
func xalT15EmitGenerated(gt any) any {
	r := xalT15EmitInstsOf(mapKeys(alAt(gt, 2)), gt, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xalT15EmitGensOf(mapKeys(alAt(gt, 4)), gt, alAt(r, 1))
	}
}

// Instances of every trait.
// local
func xalT15EmitInstsOf(tns any, gt any, acc any) any {
	if (tns == nil) {
		return []any{true, acc, nil, nil}
	} else {
		r := xalT15EmitInstList(alGet(alAt(gt, 2), alHead(tns)), gt, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15EmitInstsOf(alTail(tns), gt, alAt(r, 1))
		}
	}
}

// Instances of one trait.
// local
func xalT15EmitInstList(is any, gt any, acc any) any {
	if (is == nil) {
		return []any{true, acc, nil, nil}
	} else {
		r := xalT15EmitInst(alHead(is), gt, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15EmitInstList(alTail(is), gt, alAt(r, 1))
		}
	}
}

// Instances of every generic.
// local
func xalT15EmitGensOf(gns any, gt any, acc any) any {
	if (gns == nil) {
		return []any{true, acc, nil, nil}
	} else {
		gr := alGet(alAt(gt, 4), alHead(gns))
		r := xalT15EmitGen(gr, alAt(gr, 5), gt, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xalT15EmitGensOf(alTail(gns), gt, alAt(r, 1))
		}
	}
}

// Collect every Wave-T15 trait.
// local
func xalT15CollectTraits(forms any, gt any) any {
	if (forms == nil) {
		return alCons(true, gt)
	} else if alTruthy(xalT15TraitP(alHead(forms))) {
		return xalLetOk((g2(xalT15AddTrait(alHead(forms), gt)))(), xalT15CollectTraits(alTail(forms), g2))
	} else {
		return xalT15CollectTraits(alTail(forms), gt)
	}
}

// Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls.
// local
func xalT15CollectLegacy(forms any, gt any) any {
	if (forms == nil) {
		return gt
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("impl")) &&
		alTruthy(xalProperListP(alHead(forms))) &&
		(xalProperListLen(alHead(forms)) >= 2) &&
		(!(alTruthy(xalT15T15ImplP(alHead(forms), gt))))) {
		f := alHead(forms)
		pi := xalT15PimplP(f)
		h := func() any { if alTruthy(pi) { return nth(2, f) }; return alHead(alTail(f)) }()
		if (pairp(h) && symbolp(alHead(h)) && pairp(alTail(h))) {
			tn := stringDowncase(alStr(alHead(h)))
			k := func() any { if (alTruthy(pi) && pairp(alHead(alTail(h)))) { return alCat("ctor:", stringDowncase(alStr(alHead(alHead(alTail(h)))))) }; return xalT15Tkey(alHead(alTail(h))) }()
			return xalT15CollectLegacy(
				alTail(forms),
				xalT15Gt(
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
			return xalT15CollectLegacy(alTail(forms), gt)
		}
	} else {
		return xalT15CollectLegacy(alTail(forms), gt)
	}
}

// Collect every impl of a Wave-T15 trait.
// local
func xalT15CollectImpls(forms any, gt any) any {
	if (forms == nil) {
		return alCons(true, gt)
	} else if alTruthy(xalT15T15ImplP(alHead(forms), gt)) {
		return xalLetOk(
			(g2(func() any { if alTruthy(xalT15PimplP(alHead(forms))) { return xalT15AddPimpl(alHead(forms), gt) }; return xalT15AddCimpl(alHead(forms), gt) }()))(),
			xalT15CollectImpls(alTail(forms), g2),
		)
	} else {
		return xalT15CollectImpls(alTail(forms), gt)
	}
}

// Signatures of plain (unconstrained) defs: `(tvars param-types ret)`.
// local
func xalT15CollectPsigs(forms any, gt any, sigs any) any {
	if (forms == nil) {
		return sigs
	} else if (pairp(alHead(forms)) &&
		alTruthy(xalT15cDefHeadP(alHead(alHead(forms)))) &&
		(xalProperListLen(alHead(forms)) >= 4) &&
		alTruthy(xalProperListP(nth(2, alHead(forms)))) &&
		(!(alTruthy(xalT15GenP(alHead(alTail(alHead(forms))), gt))))) {
		f := alHead(forms)
		hdr := alHead(alTail(f))
		nm := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
		sp := xalT15SplitTail(alTail(alTail(alTail(f))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xalArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
		return xalT15CollectPsigs(
			alTail(forms),
			gt,
			func() any {
				if symbolp(nm) {
					return alPut(sigs, stringDowncase(alStr(nm)), []any{
						func() any { if pairp(hdr) { return alHead(xalT15PreVars(alTail(hdr), nil, nil)) }; return nil }(),
						xalT15ParamTys(nth(2, f), nil),
						rt,
					})
				} else {
					return sigs
				}
			}(),
		)
	} else {
		return xalT15CollectPsigs(alTail(forms), gt, sigs)
	}
}

// Parse every Wave-T15 constrained generic (solutions over the current instance universe).
// local
func xalT15CollectGens(forms any, gt any, gens any) any {
	if (forms == nil) {
		return alCons(true, gens)
	} else if (pairp(alHead(forms)) &&
		alTruthy(xalT15cDefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		pairp(alHead(alTail(alHead(forms)))) &&
		alTruthy(xalT15GenP(alHead(alTail(alHead(forms))), gt)) &&
		alTruthy(func() any {
			sw := xalT15SplitWhere(alTail(alHead(alTail(alHead(forms)))), nil)
			return (!(pairp(alTail(sw)) &&
				alTruthy(xalT15LegacyOnlyP(alTail(sw), alHead(xalT15PreVars(alHead(sw), nil, nil)), gt)) &&
				alTruthy(xalT15LegacyOnlyP(
					alTail(xalT15PreVars(alHead(sw), nil, nil)),
					alHead(xalT15PreVars(alHead(sw), nil, nil)),
					gt,
				)) &&
				(xalT15Projs(alTail(alHead(forms)), alAt(gt, 6), nil) == nil)))
		}())) {
		return xalLetOk(
			(gr(xalT15ParseGen(alHead(forms), gt)))(),
			xalT15CollectGens(alTail(forms), gt, alPut(gens, alAt(gr, 0), gr)),
		)
	} else {
		return xalT15CollectGens(alTail(forms), gt, gens)
	}
}

// Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls.
// local
func xalT15Demand(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		alTruthy(xalT15cDefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		symbolp(alHead(alTail(alHead(forms)))) &&
		(xalProperListLen(alHead(forms)) >= 4)) {
		d := alHead(forms)
		sp := xalT15SplitTail(alTail(alTail(alTail(d))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xalArrowSymP(alHead(alHead(sp))))) { return []any{alHead(alTail(alHead(sp)))} }; return nil }()
		return xalT15Demand(
			alTail(forms),
			xalT15Subterms(
				xalAppendFast(
					xalT15ParamTys(nth(2, d), nil),
					xalAppendFast(rt, xalT15BodyAnnots(alTail(sp), nil)),
				),
				acc,
			),
		)
	} else {
		return xalT15Demand(alTail(forms), acc)
	}
}

// Types annotated on let binders and lambda parameters inside body forms.
// local
func xalT15BodyAnnots(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!(pairp(alHead(stk)) && alTruthy(xalProperListP(alHead(stk))))) {
		return xalT15BodyAnnots(alTail(stk), acc)
	} else if alEq(alHead(alHead(stk)), alSym("quote")) {
		return xalT15BodyAnnots(alTail(stk), acc)
	} else if (alTruthy(member(alHead(alHead(stk)), []any{alSym("let"), alSym("let*")})) &&
		pairp(alTail(alHead(stk)))) {
		return xalT15BodyAnnots(
			xalAppendFast(alTail(alTail(alHead(stk))), alTail(stk)),
			xalT15BinderTys(alHead(alTail(alHead(stk))), acc),
		)
	} else if (alEq(alHead(alHead(stk)), alSym("lambda")) && pairp(alTail(alHead(stk)))) {
		return xalT15BodyAnnots(
			xalAppendFast(alTail(alTail(alHead(stk))), alTail(stk)),
			xalAppendFast(xalT15ParamTys(alHead(alTail(alHead(stk))), nil), acc),
		)
	} else {
		return xalT15BodyAnnots(xalAppendFast(alTail(alHead(stk)), alTail(stk)), acc)
	}
}

// Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting).
// local
func xalT15BinderTys(bs any, acc any) any {
	if (!pairp(bs)) {
		return acc
	} else if (pairp(alHead(bs)) && pairp(alHead(alHead(bs))) && pairp(alTail(alHead(alHead(bs))))) {
		return xalT15BinderTys(alTail(bs), alCons(alHead(alTail(alHead(alHead(bs)))), acc))
	} else {
		return xalT15BinderTys(alTail(bs), acc)
	}
}

// Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key.
// local
func xalT15Subterms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (pairp(alHead(stk)) && alTruthy(xalProperListP(alHead(stk))) && symbolp(alHead(alHead(stk)))) {
		return xalT15Subterms(xalAppendFast(alTail(alHead(stk)), alTail(stk)), xalT15AddTy(alHead(stk), acc))
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil)) && (!alTruthy(xalT15KwP(alHead(stk))))) {
		return xalT15Subterms(alTail(stk), xalT15AddTy(alHead(stk), acc))
	} else {
		return xalT15Subterms(alTail(stk), acc)
	}
}

// Add a type to a key-deduplicated list.
// local
func xalT15AddTy(ty any, acc any) any {
	if alTruthy(xalT15TyMember(xalT15Tkey(ty), acc)) {
		return acc
	} else {
		return alCons(ty, acc)
	}
}

// True when a type with this key is present.
// local
func xalT15TyMember(k string, tys any) bool {
	if (tys == nil) {
		return nil
	} else if alEqual(xalT15Tkey(alHead(tys)), k) {
		return true
	} else {
		return xalT15TyMember(k, alTail(tys))
	}
}

// Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types.
// local
func xalT15PimplCands(pats any, vars any, dem any) any {
	if (pats == nil) {
		return []any{nil}
	} else {
		rest := xalT15PimplCands(alTail(pats), vars, dem)
		here := xalT15PosCands(alHead(pats), vars, dem, nil)
		return xalT15Cross(here, rest, nil)
	}
}

// Demanded types matching one pattern position.
// local
func xalT15PosCands(p any, vars any, dem any, acc any) any {
	if (dem == nil) {
		return acc
	} else if alTruthy(alHead(xalT15Match(p, alHead(dem), vars, map[any]any{}, map[any]any{}))) {
		return xalT15PosCands(p, vars, alTail(dem), alCons(alHead(dem), acc))
	} else {
		return xalT15PosCands(p, vars, alTail(dem), acc)
	}
}

// Cartesian product step, capped.
// local
func xalT15Cross(xs any, rest any, acc any) any {
	if ((xs == nil) || (xalProperListLen(acc) > 256)) {
		return acc
	} else {
		return xalT15Cross(alTail(xs), rest, xalAppendFast(xalT15ConsEach(alHead(xs), rest, nil), acc))
	}
}

// Prefix one element onto each tuple.
// local
func xalT15ConsEach(x any, ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xalT15ConsEach(x, alTail(ts), alCons(alCons(x, alHead(ts)), acc))
	}
}

// Add an instance unless its tuple is already present.
// local
func xalT15AddInst(inst any, gt any) any {
	if ((inst == nil) || (!(xalT15FindInst(alAt(inst, 0), alAt(inst, 1), gt) == nil))) {
		return gt
	} else {
		return xalT15Gt(
			alAt(gt, 0),
			alAt(gt, 1),
			alPut(alAt(gt, 2), alAt(inst, 0), xalAppendFast(alMapGetOr(alAt(gt, 2), alAt(inst, 0), nil), []any{inst})),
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
func xalT15Instantiate(tns any, dem any, gt any) any {
	if (tns == nil) {
		return gt
	} else {
		return xalT15Instantiate(alTail(tns), dem, xalT15InstPimpls(alGet(alAt(gt, 3), alHead(tns)), dem, gt))
	}
}

// Loop of xal-t15-instantiate over one trait's parameterized impls.
// local
func xalT15InstPimpls(pis any, dem any, gt any) any {
	if (pis == nil) {
		return gt
	} else {
		return xalT15InstPimpls(
			alTail(pis),
			dem,
			xalT15InstTuples(
				alAt(alHead(pis), 0),
				alHead(pis),
				xalT15PimplCands(alAt(alHead(pis), 2), xalT15MapCar(alAt(alHead(pis), 1)), dem),
				gt,
			),
		)
	}
}

// Add the instances of one parameterized impl at candidate tuples.
// local
func xalT15InstTuples(tn string, pi any, tuples any, gt any) any {
	if (tuples == nil) {
		return gt
	} else {
		return xalT15InstTuples(
			tn,
			pi,
			alTail(tuples),
			xalT15AddInst(xalT15PimplTry(pi, alHead(tuples), gt), gt),
		)
	}
}

// A missing instance request served by a parameterized impl, or nil.
// local
func xalT15ServeNeed(need any, gt any) any {
	return xalT15ServeLoop(alMapGetOr(alAt(gt, 3), alHead(need), nil), alTail(need), gt)
}

// Loop of xal-t15-serve-need.
// local
func xalT15ServeLoop(pis any, tuple any, gt any) any {
	if (pis == nil) {
		return nil
	} else {
		i := xalT15PimplTry(alHead(pis), tuple, gt)
		if (i == nil) {
			return xalT15ServeLoop(alTail(pis), tuple, gt)
		} else {
			return i
		}
	}
}

// Every parameterized impl has at least one checked instance (design 6.1 per-target rule).
// local
func xalT15ChkPimplUsed(tns any, gt any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		bad := xalT15UnusedPimpl(alGet(alAt(gt, 3), alHead(tns)), alMapGetOr(alAt(gt, 2), alHead(tns), nil))
		if (bad == nil) {
			return xalT15ChkPimplUsed(alTail(tns), gt)
		} else {
			return alCons(nil, alCat("Verification target impl of ", alHead(tns), " for (", xalT15TupleText(alAt(bad, 2)), ") has zero checked instances"))
		}
	}
}

// A trait whose default methods no instance ever instantiates is a target with zero checked instances.
// local
func xalT15ChkDefaultUsed(tns any, gt any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else if (!(xalT15UnusedDefault(
		alAt(alGet(alAt(gt, 0), alHead(tns)), 3),
		alMapGetOr(alAt(gt, 2), alHead(tns), nil),
	) == nil)) {
		return alCons(nil, alCat("Verification target default method ", xalT15UnusedDefault(
			alAt(alGet(alAt(gt, 0), alHead(tns)), 3),
			alMapGetOr(alAt(gt, 2), alHead(tns), nil),
		), " of trait ", alHead(tns), " has zero checked instances (every instance overrides it)"))
	} else {
		return xalT15ChkDefaultUsed(alTail(tns), gt)
	}
}

// True when some method carries a default body.
// local
func xalT15HasDefault(ms any) bool {
	if (ms == nil) {
		return nil
	} else if (!(alAt(alHead(ms), 4) == nil)) {
		return true
	} else {
		return xalT15HasDefault(alTail(ms))
	}
}

// First default method that no instance inherits (each instance overrides it, or there is none), or nil.
// local
func xalT15UnusedDefault(ms any, is any) any {
	if (ms == nil) {
		return nil
	} else if ((!(alAt(alHead(ms), 4) == nil)) && (!(alTruthy(xalT15InheritsP(alAt(alHead(ms), 0), is))))) {
		return alAt(alHead(ms), 0)
	} else {
		return xalT15UnusedDefault(alTail(ms), is)
	}
}

// True when some instance does not override method `m`.
// local
func xalT15InheritsP(m string, is any) bool {
	if (is == nil) {
		return nil
	} else if (!(alHas(alAt(alHead(is), 2), m))) {
		return true
	} else {
		return xalT15InheritsP(m, alTail(is))
	}
}

// First parameterized impl no instance came from.
// local
func xalT15UnusedPimpl(pis any, is any) any {
	if (pis == nil) {
		return nil
	} else if alTruthy(xalT15SomeInstOf(alHead(pis), is)) {
		return xalT15UnusedPimpl(alTail(pis), is)
	} else {
		return alHead(pis)
	}
}

// True when some parameterized-impl instance matches this impl's patterns.
// local
func xalT15SomeInstOf(pi any, is any) bool {
	if (is == nil) {
		return nil
	} else if (alEq(alAt(alHead(is), 4), alSym("param")) &&
		alTruthy(alHead(xalT15MatchList(
			alAt(pi, 2),
			alAt(alHead(is), 1),
			xalT15MapCar(alAt(pi, 1)),
			map[any]any{},
			map[any]any{},
		)))) {
		return true
	} else {
		return xalT15SomeInstOf(pi, alTail(is))
	}
}

// One emission round over the current universe; a missing instance a parameterized impl can supply triggers
// another round (bounded).
// local
func xalT15Rounds(forms any, gt any, n int64) any {
	return xalLetOk(
		(_o(xalT15ChkOverlap(mapKeys(alAt(gt, 0)), gt)))(
			_i(xalT15ChkAllInsts(mapKeys(alAt(gt, 2)), gt)),
			gens(xalT15CollectGens(forms, gt, map[any]any{})),
			_a(func() any { if (n == 0) { return xat9AuditT15Gens(forms, gens) }; return alCons(true, nil) }()),
		),
		func() any {
			gt2 := xalT15Gt(
				alAt(gt, 0),
				alAt(gt, 1),
				alAt(gt, 2),
				alAt(gt, 3),
				gens,
				alAt(gt, 5),
				alAt(gt, 6),
				alAt(gt, 7),
			)
			r := xalT15EmitAll(forms, gt2, nil)
			g := func() any { if alTruthy(alAt(r, 0)) { return xalT15EmitGenerated(gt2) }; return r }()
			if (alTruthy(alAt(r, 0)) && alTruthy(alAt(g, 0))) {
				return xalLetOk(
					(_u(xalT15ChkPimplUsed(mapKeys(alAt(gt, 3)), gt2)))(_d(xalT15ChkDefaultUsed(mapKeys(alAt(gt, 0)), gt2))),
					alCons(true, xalAppendFast(alAt(r, 1), reverse(alAt(g, 1)))),
				)
			} else if ((!(alAt(g, 3) == nil)) && (n < 8) && (!(xalT15ServeNeed(alAt(g, 3), gt) == nil))) {
				return xalT15Rounds(forms, xalT15AddInst(xalT15ServeNeed(alAt(g, 3), gt), gt), alWrap((n + 1)))
			} else {
				return alCons(nil, alAt(g, 1))
			}
		}(),
	)
}

// Per-instance checks over every trait.
// local
func xalT15ChkAllInsts(tns any, gt any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		return xalLetOk(
			(_c(xalT15ChkInsts(alGet(alAt(gt, 2), alHead(tns)), gt)))(),
			xalT15ChkAllInsts(alTail(tns), gt),
		)
	}
}

// Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`).
func xalT15AliasNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("type")) &&
		pairp(alTail(alHead(forms)))) {
		h := func() any { if pairp(alHead(alTail(alHead(forms)))) { return alHead(alHead(alTail(alHead(forms)))) }; return alHead(alTail(alHead(forms))) }()
		return xalT15AliasNames(
			alTail(forms),
			func() any { if (symbolp(h) && (!(h == nil))) { return alPut(acc, stringDowncase(alStr(h)), true) }; return acc }(),
		)
	} else {
		return xalT15AliasNames(alTail(forms), acc)
	}
}

// Lowercased names of every declared trait (Wave-T15 and legacy).
func xalT15TraitNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("trait")) &&
		pairp(alTail(alHead(forms)))) {
		h := func() any { if pairp(alHead(alTail(alHead(forms)))) { return alHead(alHead(alTail(alHead(forms)))) }; return alHead(alTail(alHead(forms))) }()
		return xalT15TraitNames(
			alTail(forms),
			func() any { if (symbolp(h) && (!(h == nil))) { return alPut(acc, stringDowncase(alStr(h)), true) }; return acc }(),
		)
	} else {
		return xalT15TraitNames(alTail(forms), acc)
	}
}

// True when a type expression mentions a type alias name.
func xalT15MentionsAliasP(ty any, aliases any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alHas(aliases, stringDowncase(alStr(ty)))
	} else if pairp(ty) {
		return (alTruthy(xalT15MentionsAliasP(alHead(ty), aliases)) ||
			alTruthy(xalT15MentionsAliasP(alTail(ty), aliases)))
	} else {
		return nil
	}
}

// Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
// alias could hide an overlap.
func xalT15AliasTargets(forms any, aliases any, tnames any) any {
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
		if (pairp(app) && alTruthy(xalT15MentionsAliasP(alTail(app), aliases))) {
			return alCons(nil, alCat("Unmodelled trait: impl target ", formatSexp(app), " names a type alias; write the aliased type (coherence is checked on spelled types)"))
		} else {
			return xalT15AliasTargets(alTail(forms), aliases, tnames)
		}
	} else {
		return xalT15AliasTargets(alTail(forms), aliases, tnames)
	}
}

// Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
// constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
func xalT15Traits(forms any) any {
	if (!alTruthy(xalT15TraitsPresentP(forms))) {
		return alCons(true, forms)
	} else {
		return xalLetOk(
			(_a(
				xalT15AliasTargets(
					forms,
					xalT15AliasNames(forms, map[any]any{}),
					xalT15TraitNames(forms, map[any]any{}),
				),
			))(
				g1(
					xalT15CollectTraits(
						forms,
						xalT15Gt(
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
				g2 := xalT15CollectLegacy(forms, g1)
				return xalLetOk(
					(g3(xalT15CollectImpls(forms, g2)))(),
					func() any {
						g4 := xalT15Gt(
							alAt(g3, 0),
							alAt(g3, 1),
							alAt(g3, 2),
							alAt(g3, 3),
							alAt(g3, 4),
							alAt(g3, 5),
							alAt(g3, 6),
							xalT15CollectPsigs(forms, g3, map[any]any{}),
						)
						g5 := xalT15Instantiate(mapKeys(alAt(g4, 3)), xalT15Demand(forms, nil), g4)
						return xalT15Rounds(forms, g5, 0)
					}(),
				)
			}(),
		)
	}
}

// True for a generated record shape type name: `__xal_rec_` followed only by lowercase hex digits and `_`, so the
// Lean predicate name spliced from it can never carry other Lean text.
func xalT15RecSymOkP(s string) bool {
	return ((alLen(s) > 10) && alTruthy(stringEqAt(s, 0, "__xal_rec_")) && alTruthy(xalT15HexishP(s, 10)))
}

// Loop of xal-t15-rec-sym-ok-p over the suffix bytes.
// local
func xalT15HexishP(s string, i int64) bool {
	if (i >= alLen(s)) {
		return true
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102)) || (c == 95))
	}()) {
		return xalT15HexishP(s, alWrap((i + 1)))
	} else {
		return nil
	}
}

// Definition heads.
func xalT15cDefHeadP(hd any) bool {
	return (alEq(hd, alSym("def")) ||
		alEq(hd, alSym("defun")) ||
		alEq(hd, alSym("def-")) ||
		alEq(hd, alSym("defun-local")))
}

// A name symbol (non-nil, non-t).
// local
func xalT15cNameSymP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && (!(alEq(x, true))))
}

// A capability annotation in a def header (`!cap` or `(!cap ...)`).
// local
func xalT15cCapFormP(c0 any) bool {
	return (alTruthy(xalSymBangP(c0)) || (pairp(c0) && alTruthy(xalSymBangP(alHead(c0)))))
}

// An integer literal outside the signed 64-bit range (an exact BigInt).
// local
func xalT15cBigintP(v any) bool {
	return (numberp(v) && ((v > 9223372036854775807) || (v < (0 - alBigInt("9223372036854775808")))))
}

// Hex digit of a nibble.
// local
func xalT15cHex(v any) any {
	return alSub("0123456789abcdef", v, alWrap((v + 1)))
}

// Z-encode a lowercased name component exactly as the compiler's `xa-tr-zenc` (injective, never contains `_`).
func xalT15cZenc(s any) any {
	return xalT15cZencLoop(s, 0, alLen(s), 0, nil)
}

// Loop of xal-t15c-zenc using O(N) chunk accumulation and `bytes-concat`.
// local
func xalT15cZencLoop(s any, i any, n any, seg any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(func() any { if (seg < n) { return alCons(alSub(s, seg, n), acc) }; return acc }()))
		}
	} else {
		c := alAt(s, i)
		if ((!(c == 122)) && (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)))) {
			return xalT15cZencLoop(s, alWrap((i + 1)), n, seg, acc)
		} else {
			acc1 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
			esc := func() any { if (c == 122) { return "zz" }; return alCat("z", xalT15cHex(alShr(c, 4)), xalT15cHex((c & 15))) }()
			return xalT15cZencLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(esc, acc1))
		}
	}
}

// Head name of a type application, or "".
// local
func xalT15cTyHead(ty any) any {
	if (pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return stringDowncase(alStr(alHead(ty)))
	} else {
		return ""
	}
}

// Element type `car` reads from a list, pvec or pair type.
// local
func xalT15cCarTy(ty any) any {
	h := xalT15cTyHead(ty)
	n := xalProperListLen(ty)
	if ((n == 2) && (alEqual(h, "list") || alEqual(h, "pvec"))) {
		return nth(1, ty)
	} else if ((n == 3) && alEqual(h, "pair")) {
		return nth(1, ty)
	} else {
		return nil
	}
}

// Type `cdr` returns from a list or pair type.
// local
func xalT15cCdrTy(ty any) any {
	h := xalT15cTyHead(ty)
	n := xalProperListLen(ty)
	if ((n == 2) && alEqual(h, "list")) {
		return ty
	} else if ((n == 3) && alEqual(h, "pair")) {
		return nth(2, ty)
	} else {
		return nil
	}
}

// Builtins whose result is a boolean.
// local
func xalT15cBoolOpP(s any) bool {
	return (!(member(
		s,
		[]any{
			"not",
			"null",
			"=",
			"<",
			">",
			"<=",
			">=",
			"fx=",
			"fx<",
			"fx>",
			"fx<=",
			"fx>=",
			"equal",
			"eq",
		},
	) == nil))
}

// Total builtins whose result is an exact integer.
// local
func xalT15cIntOpP(s any) bool {
	return (!(member(
		s,
		[]any{
			"fx+",
			"fx-",
			"fx*",
			"fxand",
			"fxor",
			"fxxor",
			"fxshl",
			"fxshr",
			"len",
			"string-length",
			"char-code",
		},
	) == nil))
}

// Builtins whose result is a string.
// local
func xalT15cStrOpP(s any) bool {
	return (!(member(s, []any{"cat", "str", "string-append"}) == nil))
}

// Ring operators (integer-typed only when every operand is).
// local
func xalT15cRingOpP(s any) bool {
	return (!(member(s, []any{"+", "-", "*"}) == nil))
}

// A trait method name may never take a builtin, special form or reserved-prefix name.
// local
func xalT15cReservedP(nm any) bool {
	return (alTruthy(xalPureBuiltinP(nm)) ||
		alTruthy(xalPureSpecialP(nm)) ||
		alTruthy(stringEqAt(stringDowncase(alStr(nm)), 0, "__")) ||
		(!(member(
			stringDowncase(alStr(nm)),
			[]any{"type", "trait", "impl", "result", "t", "nil", "_", "record"},
		) == nil)))
}

// Literal record key `(quote :k)`, case-folded, or nil.
// local
func xalT15LitKey(k any) any {
	if (pairp(k) &&
		alEq(alHead(k), alSym("quote")) &&
		pairp(alTail(k)) &&
		(alTail(alTail(k)) == nil) &&
		alTruthy(xalT15KwP(alHead(alTail(k))))) {
		return stringDowncase(alStr(alHead(alTail(k))))
	} else {
		return nil
	}
}

// Lean guard predicate (an `AVal -> Bool` expression) of a canonicalized field type, or nil when the field type
// has no runtime guard; `'bad` for a field type the record model does not cover (fail closed).
func xalT15FieldGuard(ty any) any {
	s := func() any { if symbolp(ty) { return stringDowncase(alStr(ty)) }; return "" }()
	if (ty == nil) {
		return nil
	} else if (symbolp(ty) && alTruthy(stringEqAt(s, 0, xalT15RecPfx()))) {
		return alCat("aIsRec_", alSub(s, alLen(xalT15RecPfx()), alLen(s)))
	} else if alTruthy(member(s, []any{"bool", "boolean", "any", "val"})) {
		return nil
	} else if alTruthy(member(s, []any{"i64", "fixnum"})) {
		return "aIn61"
	} else if alTruthy(member(s, []any{"int", "integer"})) {
		return "aIsInt"
	} else if alTruthy(member(s, []any{"num", "number"})) {
		return "aIsNum"
	} else if alTruthy(member(s, []any{"str", "string"})) {
		return "aIsStr"
	} else if alTruthy(member(s, []any{"sym", "symbol"})) {
		return "aIsSym"
	} else if alEqual(s, "map") {
		return "aIsMap"
	} else if alEqual(s, "list") {
		return "aIsList"
	} else if alEqual(s, "pair") {
		return "aIsPair"
	} else if alTruthy(member(s, []any{"vec", "vector"})) {
		return "aIsVec"
	} else if (pairp(ty) && alTruthy(xalT15Is(alHead(ty), "?")) && pairp(alTail(ty))) {
		g := xalT15FieldGuard(alHead(alTail(ty)))
		if alEq(g, alSym("bad")) {
			return alSym("bad")
		} else if (g == nil) {
			return nil
		} else {
			return alCat("(aIsOpt ", g, ")")
		}
	} else if (pairp(ty) && alTruthy(xalT15Is(alHead(ty), "list"))) {
		return "aIsList"
	} else if (pairp(ty) && alTruthy(xalT15Is(alHead(ty), "map"))) {
		return "aIsMap"
	} else if (pairp(ty) && alTruthy(xalT15Is(alHead(ty), "pair"))) {
		return "aIsPair"
	} else if (pairp(ty) && alTruthy(xalT15Is(alHead(ty), "vec"))) {
		return "aIsVec"
	} else {
		return alSym("bad")
	}
}

// Lean text of one key literal.
// local
func xalT15LeanKey(k string) string {
	return alCat("(AVal.sym \"", k, "\")")
}

// Conjuncts of a record predicate: presence and field guard per required key, guarded field per optional key.
// local
func xalT15RecConjs(fs any, acc any) any {
	if (fs == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(fs)
		k := xalT15LeanKey(alAt(f, 0))
		g := xalT15FieldGuard(alAt(f, 2))
		read := alCat("(aMapGet v ", k, ")")
		if alEq(g, alSym("bad")) {
			return alCons(nil, alCat("Unmodelled record operation: field ", alAt(f, 0), " of type ", formatSexp(alAt(f, 2))))
		} else if alTruthy(alAt(f, 1)) {
			return xalT15RecConjs(
				alTail(fs),
				alCons(func() any { if (g == nil) { return alCat("aMapHasB v ", k) }; return alCat("aMapHasB v ", k, " && ", g, " ", read) }(), acc),
			)
		} else {
			return xalT15RecConjs(
				alTail(fs),
				func() any { if (g == nil) { return acc }; return alCons(alCat("(!aMapHasB v ", k, " || ", g, " ", read, ")"), acc) }(),
			)
		}
	}
}

// Exactness conjunct of a closed record: the entry count equals the required count plus the present optional keys.
// local
func xalT15RecLen(fs any, nreq int64, opts string) string {
	if (fs == nil) {
		return alCat("decide (aMapLenN v = ", alStr(nreq), opts, ")")
	} else if alTruthy(alAt(alHead(fs), 1)) {
		return xalT15RecLen(alTail(fs), alWrap((nreq + 1)), opts)
	} else {
		return xalT15RecLen(
			alTail(fs),
			nreq,
			alCat(opts, " + (if aMapHasB v ", xalT15LeanKey(alAt(alHead(fs), 0)), " then 1 else 0)"),
		)
	}
}

// Lean definition of one record shape's predicate (design 6.1): map, no duplicate keys, the key conjuncts, and for
// a closed record the exact entry count.
func xalT15RecPredDef(ri any) any {
	cj := xalT15RecConjs(alAt(ri, 2), nil)
	if (alHead(cj) == nil) {
		return cj
	} else {
		return alCons(true, alCat("@[simp] def aIsRec_", alSub(alAt(ri, 0), alLen(xalT15RecPfx()), alLen(alAt(ri, 0))), " (v : AVal) : Bool :=\n  ", xalJoin(
			xalAppendFast(
				[]any{"aIsMap v", "aMapNoDup v"},
				xalAppendFast(
					alTail(cj),
					func() any { if alTruthy(alAt(ri, 1)) { return []any{xalT15RecLen(alAt(ri, 2), 0, "")} }; return nil }(),
				),
			),
			" && ",
		), "\n"))
	}
}

// Lean Bool of one refinement predicate over the field read `rd`: comparisons of the binder with integer
// literals combined by and/or/not; anything else is `'bad` (fail closed).
func xalT15RefLean(p any, rd string) any {
	if (pairp(p) && alTruthy(member(alHead(p), []any{alSym("and"), alSym("or")})) && pairp(alTail(p))) {
		return xalT15RefLeanJoin(
			alTail(p),
			rd,
			func() any { if alEq(alHead(p), alSym("and")) { return " && " }; return " || " }(),
			nil,
		)
	} else if (pairp(p) && alEq(alHead(p), alSym("not")) && pairp(alTail(p)) && (alTail(alTail(p)) == nil)) {
		r := xalT15RefLean(alHead(alTail(p)), rd)
		if alEq(r, alSym("bad")) {
			return alSym("bad")
		} else {
			return alCat("(!", r, ")")
		}
	} else if (pairp(p) &&
		alTruthy(member(alHead(p), []any{alSym("<"), alSym("<="), alSym(">"), alSym(">="), alSym("=")})) &&
		(xalProperListLen(p) == 3) &&
		alEq(alHead(alTail(p)), alSym("__xal_fld")) &&
		numberp(nth(2, p)) &&
		(!(f64p(nth(2, p))))) {
		return alCat("(match ", rd, " with | AVal.int x => decide (x ", func() any { if alEq(alHead(p), alSym("=")) { return "=" }; return alStr(alHead(p)) }(), " ", alStr(nth(2, p)), ") | _ => false)")
	} else {
		return alSym("bad")
	}
}

// Join translated predicates with a Lean connective.
// local
func xalT15RefLeanJoin(ps any, rd string, op string, acc any) any {
	if (ps == nil) {
		return alCat("(", xalJoin(reverse(acc), op), ")")
	} else {
		r := xalT15RefLean(alHead(ps), rd)
		if alEq(r, alSym("bad")) {
			return alSym("bad")
		} else {
			return xalT15RefLeanJoin(alTail(ps), rd, op, alCons(r, acc))
		}
	}
}

// Refinement conjuncts of a shape's fields (optional keys guarded by presence), or a diagnostic string list head.
// local
func xalT15RefConjs(fs any, acc any) any {
	if (fs == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(fs)
		k := xalT15LeanKey(alAt(f, 0))
		preds := alAt(f, 5)
		rd := alCat("(aMapGet v ", k, ")")
		r := func() any { if (preds == nil) { return nil }; return xalT18RecFieldRefLean(alAt(f, 2), preds, rd) }()
		if alEq(r, alSym("bad")) {
			return alCons(nil, alCat("Unmodelled record operation: refinement of record field ", alAt(f, 0), " is outside the modelled subset"))
		} else if (r == nil) {
			return xalT15RefConjs(alTail(fs), acc)
		} else if alTruthy(alAt(f, 1)) {
			return xalT15RefConjs(alTail(fs), alCons(r, acc))
		} else {
			return xalT15RefConjs(alTail(fs), alCons(alCat("(!aMapHasB v ", k, " || ", r, ")"), acc))
		}
	}
}

// Translate every predicate of one field.
// local
func xalT15RefList(ps any, rd string, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		r := xalT15RefLean(alHead(ps), rd)
		if alEq(r, alSym("bad")) {
			return alSym("bad")
		} else {
			return xalT15RefList(alTail(ps), rd, alCons(r, acc))
		}
	}
}

// Refinement predicate of a shape with refined fields: the shape predicate plus its field refinements (the design
// 4.7 binder contract as a Lean Bool, for proofs about record values; never used as a runtime guard). Nil text
// when no field is refined.
func xalT15RecRefDef(ri any) any {
	rc := xalT15RefConjs(alAt(ri, 2), nil)
	h := alSub(alAt(ri, 0), alLen(xalT15RecPfx()), alLen(alAt(ri, 0)))
	if (alHead(rc) == nil) {
		return rc
	} else if (alTail(rc) == nil) {
		return alCons(true, "")
	} else {
		return alCons(true, alCat("@[simp] def aIsRecRef_", h, " (v : AVal) : Bool :=\n  aIsRec_", h, " v && ", xalJoin(alTail(rc), " && "), "\n"))
	}
}

// Predicates of every registered shape, nested shapes first.
// local
func xalT15RecPreds(rc any) any {
	return xalT15RecPredsLoop(mapKeys(alAt(rc, 1)), rc, map[any]any{}, "")
}

// Depth-first emission of shape predicates.
// local
func xalT15RecPredsLoop(ks any, rc any, done any, acc string) any {
	if (ks == nil) {
		return alCons(true, acc)
	} else {
		r := xalT15RecPredOne(alHead(ks), rc, done, acc)
		if (alHead(r) == nil) {
			return r
		} else {
			return xalT15RecPredsLoop(alTail(ks), rc, alHead(alTail(r)), alTail(alTail(r)))
		}
	}
}

// Emit one shape's predicate after the shapes its fields name; returns `(cons ok (cons done text))`.
// local
func xalT15RecPredOne(nm string, rc any, done any, acc string) any {
	if alHas(done, nm) {
		return alCons(true, alCons(done, acc))
	} else {
		ri := alGet(alAt(rc, 1), nm)
		dr := xalT15RecPredDeps(alAt(ri, 2), rc, alPut(done, nm, true), acc)
		if (alHead(dr) == nil) {
			return dr
		} else {
			pd := xalT15RecPredDef(ri)
			rd := xalT15RecRefDef(ri)
			if (alHead(pd) == nil) {
				return pd
			} else if (alHead(rd) == nil) {
				return rd
			} else {
				return alCons(true, alCons(alHead(alTail(dr)), alCat(alTail(alTail(dr)), alTail(pd), alTail(rd))))
			}
		}
	}
}

// Emit the shapes a field list names.
// local
func xalT15RecPredDeps(fs any, rc any, done any, acc string) any {
	if (fs == nil) {
		return alCons(true, alCons(done, acc))
	} else {
		ty := alAt(alHead(fs), 2)
		if (symbolp(ty) && (!(ty == nil)) && alHas(alAt(rc, 1), alStr(ty))) {
			r := xalT15RecPredOne(alStr(ty), rc, done, acc)
			if (alHead(r) == nil) {
				return r
			} else {
				return xalT15RecPredDeps(alTail(fs), rc, alHead(alTail(r)), alTail(alTail(r)))
			}
		} else {
			return xalT15RecPredDeps(alTail(fs), rc, done, acc)
		}
	}
}

// Shape name a (rewritten) type denotes when it is exactly a record, following record aliases.
func xalT15TyRec(ty any, rc any) any {
	if (!(symbolp(ty) && (!(ty == nil)))) {
		return nil
	} else if alHas(alAt(rc, 1), stringDowncase(alStr(ty))) {
		return stringDowncase(alStr(ty))
	} else if alHas(alAt(rc, 0), stringDowncase(alStr(ty))) {
		return alGet(alAt(rc, 0), stringDowncase(alStr(ty)))
	} else {
		return nil
	}
}

// Field record of a shape by key.
// local
func xalT15Lfield(ri any, k string) any {
	return xalT15LfieldLoop(alAt(ri, 2), k)
}

// Loop of xal-t15-lfield.
// local
func xalT15LfieldLoop(fs any, k string) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alAt(alHead(fs), 0), k) {
		return alHead(fs)
	} else {
		return xalT15LfieldLoop(alTail(fs), k)
	}
}

// Collect declared record field key names for O(N) comma joining.
// local
func xalT15LkeysList(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return xalT15LkeysList(alTail(fs), alCons(alAt(alHead(fs), 0), acc))
	}
}

// Declared keys, comma separated.
// local
func xalT15Lkeys(fs any, acc string) string {
	joined := stringJoin(xalT15LkeysList(fs, nil), ", ")
	if alEqual(acc, "") {
		return joined
	} else if alEqual(joined, "") {
		return acc
	} else {
		return alCat(acc, ", ", joined)
	}
}

// Check one record operation on a record-typed variable; nil when it is modelled, else the diagnostic.
// local
func xalT15LchkOp(op any, ri any, rest any) any {
	s := stringDowncase(alStr(op))
	if alTruthy(member(s, []any{"map-keys", "map-vals"})) {
		return alCat("Unmodelled record operation: ", s, " of a record")
	} else if alTruthy(member(s, []any{"len", "map-len"})) {
		if alTruthy(alAt(ri, 1)) {
			return nil
		} else {
			return "Unmodelled record operation: len of an open record"
		}
	} else if alTruthy(member(s, []any{"map-merge"})) {
		return nil
	} else if (!(pairp(rest) && (!(xalT15LitKey(alHead(rest)) == nil)))) {
		return alCat("Unmodelled record operation: dynamic key in ", s)
	} else {
		k := xalT15LitKey(alHead(rest))
		f := xalT15Lfield(ri, k)
		if ((f == nil) && alTruthy(member(s, []any{"put", "map-put"}))) {
			return alCat("Type error: record has no key ", k, " (declared keys: ", xalT15Lkeys(alAt(ri, 2), ""), ")")
		} else if ((f == nil) && (!(alTruthy(alAt(ri, 1))))) {
			return alCat("Unmodelled record operation: undeclared key ", k, " of an open record in ", s)
		} else if ((f == nil) && alTruthy(member(s, []any{"get", "map-get", "get-or", "map-get-or"}))) {
			return alCat("Type error: record has no key ", k, " (declared keys: ", xalT15Lkeys(alAt(ri, 2), ""), ")")
		} else if ((!(f == nil)) && alTruthy(alAt(f, 1)) && alTruthy(member(s, []any{"del", "map-del"}))) {
			return alCat("Type error: cannot delete required record key ", k)
		} else {
			return nil
		}
	}
}

// Check a map literal against a record shape (design 4.3 checked literals).
// local
func xalT15LchkLit(xs any, ri any, seen map[string]bool) any {
	if (xs == nil) {
		return xalT15LchkMissing(alAt(ri, 2), seen)
	} else if (!(pairp(xs) && pairp(alTail(xs)) && (!(xalT15LitKey(alHead(xs)) == nil)))) {
		return "Unmodelled record operation: record literal with a dynamic key"
	} else {
		k := xalT15LitKey(alHead(xs))
		if alHas(seen, k) {
			return alCat("Type error: duplicate record key ", k)
		} else if ((xalT15Lfield(ri, k) == nil) && alTruthy(alAt(ri, 1))) {
			return alCat("Type error: closed record does not accept key ", k)
		} else {
			return xalT15LchkLit(alTail(alTail(xs)), ri, alPut(seen, k, true))
		}
	}
}

// First required key a literal omits, as a diagnostic.
// local
func xalT15LchkMissing(fs any, seen any) any {
	if (fs == nil) {
		return nil
	} else if (alTruthy(alAt(alHead(fs), 1)) && (!(alHas(seen, alAt(alHead(fs), 0))))) {
		return alCat("Type error: record is missing required key ", alAt(alHead(fs), 0))
	} else {
		return xalT15LchkMissing(alTail(fs), seen)
	}
}

// A value bound or returned at record type `nm`: a map literal is checked; a closure result or an untyped value
// at a typed binder is the unguarded cast of design 4.3.
// local
func xalT15LchkInto(e any, nm string, vars any, rc any, binder bool) any {
	if (pairp(e) && alEq(alHead(e), alSym("map"))) {
		return xalT15LchkLit(alTail(e), alGet(alAt(rc, 1), nm), map[any]any{})
	} else if (pairp(e) && alTruthy(member(alHead(e), []any{alSym("funcall"), alSym("apply")}))) {
		return "Unmodelled record operation: record obtained from a closure result"
	} else if (alTruthy(binder) && (!(alEqual(xalT15Lkind(e, vars, rc), nm)))) {
		return "Type error: cannot cast an untyped value into (record ...) at a let binder; pass it through a typed function parameter"
	} else {
		return nil
	}
}

// Record shape an expression statically has, or nil: a record-typed variable, `put` / `del` of a record (the shape
// is kept), a call to a def with a declared record return, or an `if` whose branches agree.
func xalT15Lkind(e any, vars any, rc any) any {
	if (symbolp(e) && (!(e == nil))) {
		k := alMapGetOr(vars, e, nil)
		if stringp(k) {
			return k
		} else {
			return nil
		}
	} else if (!(pairp(e) && alTruthy(xalProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		return nil
	} else if alHas(vars, alHead(e)) {
		return nil
	} else if (alTruthy(member(alHead(e), []any{alSym("put"), alSym("map-put"), alSym("del"), alSym("map-del")})) &&
		pairp(alTail(e))) {
		return xalT15Lkind(alHead(alTail(e)), vars, rc)
	} else if alHas(alMapGetOr(vars, " sigs", map[any]any{}), stringDowncase(alStr(alHead(e)))) {
		return alGet(alGet(vars, " sigs"), stringDowncase(alStr(alHead(e))))
	} else if (alEq(alHead(e), alSym("if")) && (xalProperListLen(e) == 4)) {
		a := xalT15Lkind(nth(2, e), vars, rc)
		if (stringp(a) && alEqual(a, xalT15Lkind(nth(3, e), vars, rc))) {
			return a
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Walk an expression checking every operation on a record-typed value and every typed record binder.
func xalT15Lchk(e any, vars any, rc any) any {
	if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return nil
	} else if alEq(alHead(e), alSym("quote")) {
		return nil
	} else if (alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*")})) &&
		pairp(alTail(e)) &&
		alTruthy(xalProperListP(alHead(alTail(e))))) {
		return xalT15LchkLet(
			alHead(alTail(e)),
			alTail(alTail(e)),
			vars,
			vars,
			rc,
			alEq(alHead(e), alSym("let*")),
		)
	} else if (alEq(alHead(e), alSym("lambda")) &&
		pairp(alTail(e)) &&
		alTruthy(xalProperListP(alHead(alTail(e))))) {
		return xalT15LchkList(alTail(alTail(e)), xalT15LbindParams(alHead(alTail(e)), rc, vars), rc)
	} else if (symbolp(alHead(e)) &&
		(!(alHas(vars, alHead(e)))) &&
		pairp(alTail(e)) &&
		stringp(xalT15Lkind(alHead(alTail(e)), vars, rc)) &&
		alTruthy(member(
			alHead(e),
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
				alSym("map-keys"),
				alSym("map-vals"),
				alSym("map-merge"),
			},
		))) {
		bad := xalT15LchkOp(
			alHead(e),
			alGet(alAt(rc, 1), xalT15Lkind(alHead(alTail(e)), vars, rc)),
			alTail(alTail(e)),
		)
		if (bad == nil) {
			return xalT15LchkList(alTail(e), vars, rc)
		} else {
			return bad
		}
	} else {
		return xalT15LchkList(e, vars, rc)
	}
}

// xal-t15-lchk over a list of forms.
// local
func xalT15LchkList(xs any, vars any, rc any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		r := xalT15Lchk(alHead(xs), vars, rc)
		if (r == nil) {
			return xalT15LchkList(alTail(xs), vars, rc)
		} else {
			return r
		}
	}
}

// let / let*: typed record binders are checked at their initializers, then the body under the new bindings.
// local
func xalT15LchkLet(bs any, body any, vars any, outer any, rc any, seq bool) any {
	if (!pairp(bs)) {
		return xalT15LchkList(body, vars, rc)
	} else {
		b := alHead(bs)
		okShape := (pairp(b) && pairp(alTail(b)))
		nm := func() any {
			if (alTruthy(okShape) && pairp(alHead(b))) {
				return alHead(alHead(b))
			} else if alTruthy(okShape) {
				return alHead(b)
			} else {
				return nil
			}
		}()
		want := func() any { if (alTruthy(okShape) && pairp(alHead(b)) && pairp(alTail(alHead(b)))) { return xalT15TyRec(alHead(alTail(alHead(b))), rc) }; return nil }()
		ienv := func() any { if alTruthy(seq) { return vars }; return outer }()
		r1 := func() any { if alTruthy(okShape) { return xalT15Lchk(alHead(alTail(b)), ienv, rc) }; return nil }()
		r2 := func() any { if ((r1 == nil) && stringp(want)) { return xalT15LchkInto(alHead(alTail(b)), want, ienv, rc, true) }; return nil }()
		if (!(r1 == nil)) {
			return r1
		} else if (!(r2 == nil)) {
			return r2
		} else {
			return xalT15LchkLet(
				alTail(bs),
				body,
				func() any { if symbolp(nm) { return alPut(vars, nm, func() any { if stringp(want) { return want }; return alSym("none") }()) }; return vars }(),
				outer,
				rc,
				seq,
			)
		}
	}
}

// Bind a parameter list: record-typed parameters carry their shape (validated at the boundary).
// local
func xalT15LbindParams(ps any, rc any, vars any) any {
	if (!pairp(ps)) {
		return vars
	} else if symbolp(alHead(ps)) {
		return xalT15LbindParams(
			alTail(ps),
			rc,
			func() any { if (alHead(ps) == nil) { return vars }; return alPut(vars, alHead(ps), alSym("none")) }(),
		)
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && pairp(alTail(alHead(ps)))) {
		k := xalT15TyRec(alHead(alTail(alHead(ps))), rc)
		return xalT15LbindParams(
			alTail(ps),
			rc,
			alPut(vars, alHead(alHead(ps)), func() any { if stringp(k) { return k }; return alSym("none") }()),
		)
	} else {
		return xalT15LbindParams(alTail(ps), rc, vars)
	}
}

// True when a def's header prefix carries no non-pure capability annotation.
// local
func xalT15LrecPureP(pre any) bool {
	rest := func() any { if (pairp(pre) && alTruthy(xalArrowSymP(alHead(pre))) && pairp(alTail(pre))) { return alTail(alTail(pre)) }; return pre }()
	if (rest == nil) {
		return true
	} else {
		cv := xalParseFnCapSpec(alHead(rest))
		return ((!(cv == nil)) && alEq(alAt(cv, 0), alSym("pure")))
	}
}

// Builds implicit `(requires (__xal_t18_rec 'sname p))` clauses for refined-field record parameters.
// local
func xalT15RefRecReqs(ps any, rc any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && pairp(alTail(alHead(ps)))) {
		sn := xalT15TyRec(alHead(alTail(alHead(ps))), rc)
		if (stringp(sn) && alTruthy(xalT15RefinedFieldsP(alAt(alGet(alAt(rc, 1), sn), 2), rc))) {
			return xalT15RefRecReqs(
				alTail(ps),
				rc,
				alCons([]any{
					alSym("requires"),
					[]any{alSym("__xal_t18_rec"), []any{alSym("quote"), alSym(sn)}, alHead(alHead(ps))},
				}, acc),
			)
		} else {
			return xalT15RefRecReqs(alTail(ps), rc, acc)
		}
	} else {
		return xalT15RefRecReqs(alTail(ps), rc, acc)
	}
}

// True when a refined-field record shape appears anywhere inside `ty`.
// local
func xalT15ContainsRefRecP(ty any, rc any) bool {
	if symbolp(ty) {
		sn := xalT15TyRec(ty, rc)
		return (stringp(sn) && alTruthy(xalT15RefinedFieldsP(alAt(alGet(alAt(rc, 1), sn), 2), rc)))
	} else if pairp(ty) {
		return (alTruthy(xalT15ContainsRefRecP(alHead(ty), rc)) ||
			alTruthy(xalT15ContainsRefRecP(alTail(ty), rc)))
	} else {
		return nil
	}
}

// Returns an error if a refined-field record appears nested inside a compound param or return type.
// local
func xalT15NestedRefRecErr(ps any, rt any, rc any) any {
	if (pairp(rt) && alTruthy(xalT15ContainsRefRecP(rt, rc))) {
		return alCat("Unmodelled record operation: refined record nested inside compound type ", formatSexp(rt))
	} else if (!pairp(ps)) {
		return nil
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		pairp(alHead(alTail(alHead(ps)))) &&
		alTruthy(xalT15ContainsRefRecP(alHead(alTail(alHead(ps))), rc))) {
		return alCat("Unmodelled record operation: refined record nested inside compound type ", formatSexp(alHead(alTail(alHead(ps)))))
	} else {
		return xalT15NestedRefRecErr(alTail(ps), nil, rc)
	}
}

// Check one def's record operations and attach refined-record boundary contracts for Wave-T18D.
// local
func xalT15LrecDef(f any, rc any, sigs any) any {
	if (!(alTruthy(xalProperListP(f)) &&
		(xalProperListLen(f) >= 4) &&
		alTruthy(xalProperListP(nth(2, f))))) {
		return alCons(true, f)
	} else {
		ps := nth(2, f)
		sp := xalT15SplitTail(alTail(alTail(alTail(f))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xalArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
		rk := xalT15TyRec(rt, rc)
		nerr := xalT15NestedRefRecErr(ps, rt, rc)
		vars := xalT15LbindParams(ps, rc, alPut(map[any]any{}, " sigs", sigs))
		bad := func() any { if (nerr == nil) { return xalT15LchkList(alTail(sp), vars, rc) }; return nerr }()
		tail := xalT15LastForm(alTail(sp))
		bad2 := func() any { if ((bad == nil) && stringp(rk)) { return xalT15LchkInto(tail, rk, vars, rc, nil) }; return bad }()
		if (!(bad2 == nil)) {
			return alCons(nil, bad2)
		} else {
			reqs := func() any { if alTruthy(xalT15LrecPureP(alHead(sp))) { return xalT15RefRecReqs(ps, rc, nil) }; return nil }()
			ens := func() any {
				if (stringp(rk) && alTruthy(xalT15RefinedFieldsP(alAt(alGet(alAt(rc, 1), rk), 2), rc))) {
					return []any{
						[]any{
							alSym("ensures"),
							[]any{alSym("__xal_t18_rec"), []any{alSym("quote"), alSym(rk)}, alSym("result")},
						},
					}
				} else {
					return nil
				}
			}()
			cforms := xalAppendFast(reqs, ens)
			if (cforms == nil) {
				return alCons(true, f)
			} else {
				return alCons(true, xalAppendFast(
					[]any{alHead(f), alHead(alTail(f)), ps},
					xalAppendFast(alHead(sp), xalAppendFast(cforms, alTail(sp))),
				))
			}
		}
	}
}

// Record return shapes of every def (impl and trait members included), by lowercased name.
// local
func xalT15Lsigs(forms any, rc any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		return xalT15Lsigs(
			alTail(forms),
			rc,
			func() any {
				if (pairp(f) && alTruthy(xalT15cDefHeadP(alHead(f)))) {
					return xalT15LsigOne(f, rc, acc)
				} else if (pairp(f) &&
					alTruthy(member(alHead(f), []any{alSym("impl"), alSym("trait")})) &&
					alTruthy(xalProperListP(f))) {
					return xalT15Lsigs(alTail(f), rc, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Record one def's return shape.
// local
func xalT15LsigOne(f any, rc any, acc any) any {
	if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 4))) {
		return acc
	} else {
		sp := xalT15SplitTail(alTail(alTail(alTail(f))))
		rt := func() any { if (pairp(alHead(sp)) && alTruthy(xalArrowSymP(alHead(alHead(sp))))) { return alHead(alTail(alHead(sp))) }; return nil }()
		rk := xalT15TyRec(rt, rc)
		nm := func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }()
		if (stringp(rk) && symbolp(nm) && (!(nm == nil))) {
			return alPut(acc, stringDowncase(alStr(nm)), rk)
		} else {
			return acc
		}
	}
}

// Last form of a list.
// local
func xalT15LastForm(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xalT15LastForm(alTail(xs))
	}
}

// Check and annotate every def, impl member and trait default method.
// local
func xalT15LrecForms(forms any, rc any, sigs any, acc any) any {
	if (forms == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xalT15cDefHeadP(alHead(f)))) {
			return xalLetOk(
				(nf(xalT15LrecDef(f, rc, sigs)))(),
				xalT15LrecForms(alTail(forms), rc, sigs, alCons(nf, acc)),
			)
		} else if (pairp(f) &&
			alTruthy(member(alHead(f), []any{alSym("impl"), alSym("trait")})) &&
			alTruthy(xalProperListP(f))) {
			return xalLetOk(
				(ms(xalT15LrecMembers(alTail(f), rc, sigs, nil)))(),
				xalT15LrecForms(alTail(forms), rc, sigs, alCons(alCons(alHead(f), ms), acc)),
			)
		} else if (pairp(f) &&
			alTruthy(member(alHead(f), []any{alSym("struct"), alSym("data"), alSym("defstruct")})) &&
			alTruthy(xalProperListP(f)) &&
			alTruthy(xalT15ContainsRefRecP(alTail(alTail(f)), rc))) {
			return alCons(nil, alCat("Unmodelled record operation: refined record inside ", alStr(alHead(f)), " declaration"))
		} else {
			return xalT15LrecForms(alTail(forms), rc, sigs, alCons(f, acc))
		}
	}
}

// Defs among impl or trait members.
// local
func xalT15LrecMembers(ms any, rc any, sigs any, acc any) any {
	if (!pairp(ms)) {
		return alCons(true, reverse(acc))
	} else if (pairp(alHead(ms)) && alTruthy(xalT15cDefHeadP(alHead(alHead(ms))))) {
		return xalLetOk(
			(nf(xalT15LrecDef(alHead(ms), rc, sigs)))(),
			xalT15LrecMembers(alTail(ms), rc, sigs, alCons(nf, acc)),
		)
	} else {
		return xalT15LrecMembers(alTail(ms), rc, sigs, alCons(alHead(ms), acc))
	}
}

// Program-level presence test (quoted data excluded).
// local
func xalT15LrecPresentP(forms any) bool {
	return xalT15FindRecForm(xalT15Lstrip(forms))
}

// A program with quoted data removed.
// local
func xalT15Lstrip(e any) any {
	if (!pairp(e)) {
		return e
	} else if alEq(alHead(e), alSym("quote")) {
		return nil
	} else {
		return alCons(xalT15Lstrip(alHead(e)), xalT15Lstrip(alTail(e)))
	}
}

// True when the program defines a function named `record`.
// local
func xalT15LdefinesRecordP(forms any) bool {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alTruthy(xalT15cDefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		alTruthy(xalT15Is(
			func() any { if pairp(alHead(alTail(alHead(forms)))) { return alHead(alHead(alTail(alHead(forms)))) }; return alHead(alTail(alHead(forms))) }(),
			"record",
		))) {
		return true
	} else {
		return xalT15LdefinesRecordP(alTail(forms))
	}
}

// Wave-T15 record pass for alien-lean: canonical shapes, `__xal_rec_<h>` boundary types guarded by the emitted
// `aIsRec_<h>` predicates, checked record operations and refinement contracts. Returns `(cons t (vec forms
// lean-text rec-reg))`.
func xalT15Records(forms any) any {
	if (!alTruthy(xalT15LrecPresentP(forms))) {
		return alCons(true, []any{forms, "", map[any]any{}})
	} else if alTruthy(xalT15LdefinesRecordP(forms)) {
		return alCons(nil, "Unmodelled record operation: a function named record shadows the record type head")
	} else if (!(xalT15FindSym([]any{forms}, "__xal_rec_") == nil)) {
		return alCons(nil, alCat("Reserved extractor name is not allowed in source: ", alStr(xalT15FindSym([]any{forms}, "__xal_rec_"))))
	} else if (!(xalT15GenericRecAlias(forms) == nil)) {
		return alCons(nil, alCat("Unmodelled record operation: generic record alias ", alStr(xalT15GenericRecAlias(forms))))
	} else {
		aliases := xalT15CollectAliases(forms, map[any]any{})
		ra := xalT15RegAliases(
			mapKeys(aliases),
			xalT15Rctx(map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, aliases, nil),
		)
		if (alAt(ra, 0) == nil) {
			return alCons(nil, alAt(ra, 1))
		} else {
			tr := xalT15RwTypes(forms, alAt(ra, 2))
			if (alAt(tr, 0) == nil) {
				return alCons(nil, alAt(tr, 1))
			} else {
				return xalLetOk(
					(nf(
						xalT15LrecForms(
							alAt(tr, 1),
							alAt(tr, 2),
							xalT15Lsigs(alAt(tr, 1), alAt(tr, 2), map[any]any{}),
							nil,
						),
					))(txt(xalT15RecPreds(alAt(tr, 2)))),
					alCons(true, []any{nf, txt, alAt(alAt(tr, 2), 1)}),
				)
			}
		}
	}
}

// Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
// for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
func xalT15RecImplErr(forms any) any {
	if (!pairp(forms)) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("impl")) &&
		pairp(alTail(alHead(forms)))) {
		f := alHead(forms)
		hdr := func() any { if alTruthy(xalT15PimplP(f)) { return nth(2, f) }; return alHead(alTail(f)) }()
		if (pairp(hdr) && alTruthy(xalT15RecTargetP(alTail(hdr)))) {
			return "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
		} else {
			return xalT15RecImplErr(alTail(forms))
		}
	} else {
		return xalT15RecImplErr(alTail(forms))
	}
}

// True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form.
// local
func xalT15RecTargetP(ts any) bool {
	if (!pairp(ts)) {
		return nil
	} else if alTruthy(xalT15RecFormP(alHead(ts))) {
		return true
	} else {
		return xalT15RecTargetP(alTail(ts))
	}
}

// Wave-T15 desugar for alien-lean, run before the Wave-T9C pass: reserved-name checks, traits, then records.
// Returns `(cons t (cons forms record-predicate-lean-text))`.
func xalT15Desugar(forms any) any {
	sp := xalT15SpaceDecls(forms)
	rs := xalT15FindSym([]any{forms}, "__xt15_")
	rr := xalT15FindSym([]any{forms}, "__xal_rec")
	if (!(sp == nil)) {
		return xalT15SpaceErr(sp)
	} else if (!(rs == nil)) {
		return alCons(nil, alCat("Trait error: symbol ", alStr(rs), " uses the reserved __xt15_ namespace"))
	} else if (!(rr == nil)) {
		return alCons(nil, alCat("Reserved extractor name is not allowed in source: ", alStr(rr)))
	} else if (!(xalT15RecImplErr(forms) == nil)) {
		return alCons(nil, xalT15RecImplErr(forms))
	} else {
		return xalLetOk(tf(xalT15Traits(forms))(), xalT15Records(tf))
	}
}

