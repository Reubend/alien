// [Alien pure view (go) | 250 fns, 0 structs | 0 effectful]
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// True for a reserved record term name (`" rec:<shape>"`).
func xaGtrecNameP(nm any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alAnd((alLen(nm) >= 6), func() any { return stringEqAt(nm, 0, " rec:") })
		},
	)
}

// True for a record term `("g" " rec:<shape>" args)`.
func xaGtrecTermP(t0 any) any {
	return alAnd(
		pairp(t0),
		func() any {
			return alAnd(
				alEqual(alHead(t0), "g"),
				func() any {
					return alAnd(pairp(alTail(t0)), func() any { return xaGtrecNameP(nth(1, t0)) })
				},
			)
		},
	)
}

// Mode leaf of a record built from an annotation (rigid: unknown keys are errors).
func xaGtrecRigid() any {
	return " rec-rigid"
}

// Mode leaf of a record inferred from a literal (growable by `put`).
func xaGtrecLit() any {
	return " rec-lit"
}

// Appends the `:<len>:<key>:<r|o>` segment of every sorted field to the shape string `acc`.
func xaGtrecShapeLoop(fields any, acc any) any {
	if (fields == nil) {
		return acc
	} else {
		k := alHead(alHead(fields))
		return xaGtrecShapeLoop(
			alTail(fields),
			alCat(acc, alCat(":", alCat(alStr(alLen(k)), alCat(":", alCat(k, xaGtrecReqTag(nth(1, alHead(fields)))))))),
		)
	}
}

// Shape tag of a field's requiredness: `:r` required, `:h` required only by `has` narrowing (still deletable),
// `:o` optional.
func xaGtrecReqTag(rq any) any {
	if alEq(rq, alSym("has")) {
		return ":h"
	} else if alTruthy(rq) {
		return ":r"
	} else {
		return ":o"
	}
}

// Injective shape name of a record: open flag, then each sorted key length-prefixed with its requiredness.
func xaGtrecShape(fields any, openP any) any {
	return xaGtrecShapeLoop(
		fields,
		alCat(" rec:", func() any { if alTruthy(openP) { return "o" }; return "c" }()),
	)
}

// Field types of a field list, in order.
func xaGtrecFieldTypes(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		return xaGtrecFieldTypes(alTail(fields), alCons(nth(2, alHead(fields)), acc))
	}
}

// Builds a record term from sorted fields `((key req type) ...)`, the open flag, the row (nil when none) and
// the mode leaf. A row variable makes the record open.
func xaGtrecMk(fields any, openP any, row any, mode any) any {
	return []any{
		"g",
		xaGtrecShape(fields, alOr(openP, func() any { return (!(row == nil)) })),
		xaAppendFast(
			xaGtrecFieldTypes(fields, nil),
			[]any{func() any { if (row == nil) { return " rec-nil" }; return row }(), mode},
		),
	}
}

// Parses the `:<len>:<key>:<r|o>` segments of a shape name from index `i` into `((key req) ...)`.
func xaGtrecShapeFields(nm any, i any, acc any) any {
	if (i >= alLen(nm)) {
		return reverse(acc)
	} else {
		j := stringFind(nm, ":", (i + 1))
		kl := xaParseUintStr(alSub(nm, (i + 1), j), 0, 0)
		k := alSub(nm, (j + 1), (j + (1 + kl)))
		rq := alAt(nm, (j + (2 + kl)))
		return xaGtrecShapeFields(
			nm,
			(j + (3 + kl)),
			alCons([]any{
				k,
				func() any {
					if alEqual(rq, 114) {
						return true
					} else if alEqual(rq, 104) {
						return alSym("has")
					} else {
						return nil
					}
				}(),
			}, acc),
		)
	}
}

// Zips parsed `(key req)` pairs with their argument types into fields; returns `(fields . rest-args)`.
func xaGtrecZip(krs any, args any, acc any) any {
	if (krs == nil) {
		return alCons(reverse(acc), args)
	} else {
		return xaGtrecZip(
			alTail(krs),
			alTail(args),
			alCons([]any{alHead(alHead(krs)), nth(1, alHead(krs)), alHead(args)}, acc),
		)
	}
}

// Unflattened view `(fields open-p row mode)` of a record term (`row` nil when the slot holds `" rec-nil"`).
func xaGtrecView(t0 any) any {
	nm := nth(1, t0)
	z := xaGtrecZip(xaGtrecShapeFields(nm, 6, nil), nth(2, t0), nil)
	rest := alTail(z)
	row := func() any { if pairp(rest) { return alHead(rest) }; return nil }()
	mode := func() any { if (pairp(rest) && pairp(alTail(rest))) { return nth(1, rest) }; return xaGtrecRigid() }()
	return []any{
		alHead(z),
		alEqual(alAt(nm, 5), 111),
		func() any { if alEqual(row, " rec-nil") { return nil }; return row }(),
		mode,
	}
}

// Display name of a row variable term for diagnostics.
func xaGtrecRowName(row any) any {
	if (pairp(row) && alEqual(alHead(row), "tp")) {
		return alStr(nth(1, row))
	} else {
		return "r"
	}
}

// Inserts field `f` into sorted fields `xs`, raising the row-label clash when the key is already present.
func xaGtrecMergeOne(f any, xs any, pre any, row any) any {
	if (xs == nil) {
		return xaRevPrepend(pre, []any{f})
	} else if alEqual(alHead(f), alHead(alHead(xs))) {
		panic(alCat("Type error: row ", alCat(xaGtrecRowName(row), alCat(" already lacks key ", alHead(f)))))
	} else if alTruthy(xaRecStrLt(alHead(f), alHead(alHead(xs)))) {
		return xaRevPrepend(pre, alCons(f, xs))
	} else {
		return xaGtrecMergeOne(f, alTail(xs), alCons(alHead(xs), pre), row)
	}
}

// Merges the fields a bound row contributes into the outer fields (duplicate labels rejected).
func xaGtrecMergeFields(fields any, extra any, row any) any {
	if (extra == nil) {
		return fields
	} else {
		return xaGtrecMergeFields(xaGtrecMergeOne(alHead(extra), fields, nil, row), alTail(extra), row)
	}
}

// Flattening worker: follows bound rows, merging their fields, until an unbound row variable, a rigid row, an
// anonymous open tail (`any`), or the end of a closed record.
func xaGtrecFlatLoop(fields any, openP any, row any, mode any, subst any, n any) any {
	if (row == nil) {
		return []any{fields, openP, nil, mode}
	} else {
		d := xaGtypDeref(row, subst)
		if (n > 64) {
			panic("Type error: record row chain exceeds the type size budget")
		} else if alTruthy(xaGtrecTermP(d)) {
			v := xaGtrecView(d)
			return xaGtrecFlatLoop(
				xaGtrecMergeFields(fields, nth(0, v), row),
				nth(1, v),
				nth(2, v),
				mode,
				subst,
				(n + 1),
			)
		} else if ((d == nil) || stringp(d)) {
			return []any{fields, true, nil, mode}
		} else {
			return []any{fields, true, d, mode}
		}
	}
}

// Flattened view `(fields open-p row mode)` of a record term under `subst`: bound rows are merged in, so `row` is
// nil (closed or anonymous open) or an unbound / rigid row variable.
func xaGtrecFlat(t0 any, subst any) any {
	v := xaGtrecView(t0)
	return xaGtrecFlatLoop(nth(0, v), nth(1, v), nth(2, v), nth(3, v), subst, 0)
}

// Fields of a flattened view.
func xaGtrecFFields(fv any) any {
	return nth(0, fv)
}

// True when a flattened view is open (an anonymous tail or a row variable).
func xaGtrecFOpen(fv any) any {
	return alOr(nth(1, fv), func() any { return (!(nth(2, fv) == nil)) })
}

// Row variable of a flattened view, or nil.
func xaGtrecFRow(fv any) any {
	return nth(2, fv)
}

// True when a flattened view comes from an annotation (rigid mode).
func xaGtrecFRigidP(fv any) any {
	return (!(alEqual(nth(3, fv), " rec-lit")))
}

// Rebuilds a term from a flattened view.
func xaGtrecOfFlat(fv any) any {
	return xaGtrecMk(nth(0, fv), nth(1, fv), nth(2, fv), nth(3, fv))
}

// Normalizes a resolved record term (every row already substituted) into one flat term, so `xa-gtyp-resolve-eval`
// never leaves a record nested in another's row slot; any other term is returned unchanged.
func xaGtrecResolvedFix(t0 any) any {
	if (alTruthy(xaGtrecTermP(t0)) && alTruthy(xaGtrecTermP(nth(2, xaGtrecView(t0))))) {
		return xaGtrecOfFlat(xaGtrecFlat(t0, nil))
	} else {
		return t0
	}
}

// Fields with the entry of key `k` replaced (or inserted) by `(k req tp)`.
func xaGtrecFieldPut(fields any, k any, req any, tp any, pre any) any {
	if (fields == nil) {
		return xaRevPrepend(pre, []any{[]any{k, req, tp}})
	} else if alEqual(alHead(alHead(fields)), k) {
		return xaRevPrepend(pre, alCons([]any{k, req, tp}, alTail(fields)))
	} else if alTruthy(xaRecStrLt(k, alHead(alHead(fields)))) {
		return xaRevPrepend(pre, alCons([]any{k, req, tp}, fields))
	} else {
		return xaGtrecFieldPut(alTail(fields), k, req, tp, alCons(alHead(fields), pre))
	}
}

// Fields without key `k`.
func xaGtrecFieldDel(fields any, k any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else if alEqual(alHead(alHead(fields)), k) {
		return xaRevPrepend(acc, alTail(fields))
	} else {
		return xaGtrecFieldDel(alTail(fields), k, alCons(alHead(fields), acc))
	}
}

// Row term of a raw row variable name: its binding in `tmap` (an instantiated variable at a call site, a skolem in
// its own body, `xa-gtyp-lr-get`), else a rigid `("tp" r)` when it is a declared type parameter, else nil (anonymous).
func xaGtrecRawRow(rv any, tmap any, st0 any) any {
	if (rv == nil) {
		return nil
	} else {
		hit := xaGtypLrGet(rv, tmap)
		if (!(hit == nil)) {
			return alTail(hit)
		} else if alTruthy(xaSbHasP(rv, xaSbGetVal(" ?all_tparams", st0))) {
			return []any{"tp", rv}
		} else {
			return nil
		}
	}
}

// Starts evaluating a raw record annotation: parses it, then evaluates each field type through the raw
// evaluator's frame kind 11 (`xa-gtrec-raw-cont`), building `("g" " rec:<shape>" ...)` in rigid mode.
func xaGtrecRawStart(rawt any, tmap any, st0 any, kstk any) any {
	pr := xaRecParse(rawt)
	fields := xaRecPFields(pr)
	row := xaGtrecRawRow(xaRecPRow(pr), tmap, st0)
	openP := xaRecPOpen(pr)
	if (fields == nil) {
		return xaGtypRawCont(xaGtrecMk(nil, openP, row, xaGtrecRigid()), tmap, st0, kstk)
	} else {
		return xaGtypRawEval(
			nth(2, alHead(fields)),
			tmap,
			st0,
			alCons([]any{11, fields, nil, alTail(fields), openP, row}, kstk),
		)
	}
}

// Frame kind 11 of `xa-gtyp-raw-cont`: records the evaluated type of the current field and either evaluates the
// next field type or assembles the record term.
func xaGtrecRawCont(val any, tmap any, st0 any, fr any, rem any) any {
	done := alCons(val, nth(2, fr))
	todo := nth(3, fr)
	if (todo == nil) {
		return xaGtypRawCont(
			xaGtrecMk(
				xaGtrecZipTypes(nth(1, fr), reverse(done), nil),
				nth(4, fr),
				nth(5, fr),
				xaGtrecRigid(),
			),
			tmap,
			st0,
			rem,
		)
	} else {
		return xaGtypRawEval(
			nth(2, alHead(todo)),
			tmap,
			st0,
			alCons([]any{11, nth(1, fr), done, alTail(todo), nth(4, fr), nth(5, fr)}, rem),
		)
	}
}

// Pairs parsed raw fields `(key req rawT)` with their evaluated types.
func xaGtrecZipTypes(fields any, ts any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		return xaGtrecZipTypes(
			alTail(fields),
			alTail(ts),
			alCons([]any{alHead(alHead(fields)), nth(1, alHead(fields)), alHead(ts)}, acc),
		)
	}
}

// Generic term of a record mono code (`"rec:<canon>"`), for signatures the checker reads from the mono table.
func xaGtrecFromCode(c any) any {
	return xaGtypRawEval(xaRecCodeTree(c), nil, nil, nil)
}

// Walks two sorted field lists (actual `as`, expected `es`) into `(ok pairs extra-actual missing-expected)`;
// `ok` turns nil when an expected required key is only optional in the actual.
func xaGtrecCmp(as any, es any, ok any, pairs any, extra any, missing any) any {
	if ((as == nil) && (es == nil)) {
		return []any{ok, pairs, reverse(extra), reverse(missing)}
	} else if ((es == nil) ||
		((!(as == nil)) && alTruthy(xaRecStrLt(alHead(alHead(as)), alHead(alHead(es)))))) {
		return xaGtrecCmp(alTail(as), es, ok, pairs, alCons(alHead(as), extra), missing)
	} else if ((as == nil) || alTruthy(xaRecStrLt(alHead(alHead(es)), alHead(alHead(as))))) {
		return xaGtrecCmp(as, alTail(es), ok, pairs, extra, alCons(alHead(es), missing))
	} else {
		a := alHead(as)
		e := alHead(es)
		return xaGtrecCmp(
			alTail(as),
			alTail(es),
			alAnd(ok, func() any { return alOr((nth(1, e) == nil), func() any { return nth(1, a) }) }),
			alCons(alCons(nth(2, a), nth(2, e)), pairs),
			extra,
			missing,
		)
	}
}

// True when every field of `fs` is optional.
func xaGtrecAllOptP(fs any) any {
	if (fs == nil) {
		return true
	} else if alTruthy(nth(1, alHead(fs))) {
		return nil
	} else {
		return xaGtrecAllOptP(alTail(fs))
	}
}

// True when unbound row variable `rv` occurs in the actual's field types or row.
func xaGtrecRowOccursP(rv any, fa any, subst any) any {
	return alAnd(
		pairp(rv),
		func() any {
			return alAnd(
				alEqual(alHead(rv), "uv"),
				func() any {
					return xaGtypOccursP(
						nth(1, rv),
						alCons(func() any { if (xaGtrecFRow(fa) == nil) { return " rec-nil" }; return xaGtrecFRow(fa) }(), xaGtrecFieldTypes(xaGtrecFFields(fa), nil)),
						subst,
					)
				},
			)
		},
	)
}

// Record-against-record subtyping (Section 4.3): width rules for closed / open / row-polymorphic expected
// records, optional-key rules, row binding (a rigid row absorbs no label), then covariant field pairs. An extra
// actual field owing a negative effect claim is never forgotten: neither an anonymous `&open` tail nor a row
// variable (whose generic body may widen it to a map) may absorb it, so the tail of every open record owes none.
func xaGtrecUnifyRr(fa any, fe any, rem any, subst any, n any) any {
	c := xaGtrecCmp(xaGtrecFFields(fa), xaGtrecFFields(fe), true, nil, nil, nil)
	extra := nth(2, c)
	missing := nth(3, c)
	aOpen := xaGtrecFOpen(fa)
	erow := xaGtrecFRow(fe)
	arow := xaGtrecFRow(fa)
	if (nth(0, c) == nil) {
		return alCons(nil, subst)
	} else if (xaGtrecAllOptP(missing) == nil) {
		return alCons(nil, subst)
	} else if ((!(missing == nil)) && alTruthy(aOpen)) {
		return alCons(nil, subst)
	} else if ((xaGtrecFOpen(fe) == nil) && (alTruthy(aOpen) || (!(extra == nil)))) {
		return alCons(nil, subst)
	} else if alTruthy(xaGtrecNegClaimP(extra, subst)) {
		return alCons(nil, subst)
	} else if (erow == nil) {
		return xaGtypUnifyLoopN(xaObjWasmBs(nth(1, c), rem), subst, n)
	} else if alEqual(alHead(erow), "uv") {
		if alTruthy(xaGtrecRowOccursP(erow, fa, subst)) {
			return alCons(nil, subst)
		} else {
			return xaGtypUnifyLoopN(
				xaObjWasmBs(nth(1, c), rem),
				xaAvlPut(xaGtypUvKey(nth(1, erow)), xaGtrecMk(extra, nth(1, fa), arow, nth(3, fa)), subst),
				n,
			)
		}
	} else if ((extra == nil) && (!(arow == nil)) && alEqual(xaGtypDeref(arow, subst), erow)) {
		return xaGtypUnifyLoopN(xaObjWasmBs(nth(1, c), rem), subst, n)
	} else {
		return alCons(nil, subst)
	}
}

// True when some field type of a record makes a NEGATIVE effect claim, which widening to a map would erase.
func xaGtrecNegClaimP(fields any, subst any) any {
	if (fields == nil) {
		return nil
	} else if alTruthy(xaGtypEffClaimNegP(nth(2, alHead(fields)), subst)) {
		return true
	} else {
		return xaGtrecNegClaimP(alTail(fields), subst)
	}
}

// Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
// protocols to `(or ...)` so widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
func xaGtrecCommonType(fields any, subst any, acc any) any {
	if (fields == nil) {
		return acc
	} else if alEq(acc, alSym("none")) {
		return xaGtrecCommonTypeClose(fields, subst)
	} else {
		return xaGtrecCommonTypeLoop(fields, subst, acc)
	}
}

// Pushes `(field-type . v)` for every field.
func xaGtrecPushToOne(fields any, v any, rem any) any {
	if (fields == nil) {
		return rem
	} else {
		return xaGtrecPushToOne(alTail(fields), v, alCons(alCons(nth(2, alHead(fields)), v), rem))
	}
}

// True when a type is unknown or an unbound unification variable.
func xaGtrecOpenOrAnyP(d any) any {
	return ((d == nil) || (pairp(d) && alEqual(alHead(d), "uv")))
}

// Record actual against a non-record expected type: widening to bare `map` (and `any`), to `(map K V)` for closed
// records (`sym <: K`, fields `<: V`), to `(map any any)` only for open ones, never when a field makes a negative
// effect claim.
func xaGtrecUnifyRm(t1 any, t2 any, rem any, subst any, n any) any {
	fa := xaGtrecFlat(t1, subst)
	fs := xaGtrecFFields(fa)
	if alTruthy(xaGtrecNegClaimP(fs, subst)) {
		return alCons(nil, subst)
	} else if alEqual(t2, "map") {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if (pairp(t2) &&
		(alEqual(alHead(t2), "g") || alEqual(alHead(t2), "m")) &&
		alEqual(nth(1, t2), "map") &&
		alEqual(xaListLen(nth(2, t2)), 2)) {
		dk := xaGtypDeref(nth(0, nth(2, t2)), subst)
		dv := xaGtypDeref(nth(1, nth(2, t2)), subst)
		if alTruthy(xaGtrecFOpen(fa)) {
			if (alTruthy(xaGtrecOpenOrAnyP(dk)) && alTruthy(xaGtrecOpenOrAnyP(dv))) {
				return xaGtypUnifyLoopN(alCons(alCons(nil, dk), alCons(alCons(nil, dv), rem)), subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if (pairp(dv) && alEqual(alHead(dv), "uv")) {
			ct := xaGtrecCommonType(fs, subst, alSym("none"))
			return xaGtypUnifyLoopN(
				alCons(alCons("sym", dk), rem),
				xaAvlPut(
					xaGtypUvKey(nth(1, dv)),
					func() any { if alEq(ct, alSym("none")) { return nil }; return ct }(),
					subst,
				),
				n,
			)
		} else {
			return xaGtypUnifyLoopN(alCons(alCons("sym", dk), xaGtrecPushToOne(fs, dv, rem)), subst, n)
		}
	} else {
		return alCons(nil, subst)
	}
}

// True for an empty inferred map builder `("m" "map" (uv uv))` (a fresh `(make-map)`), which is exactly the
// closed empty record.
func xaGtrecEmptyBuilderP(t1 any, subst any) any {
	return alAnd(
		pairp(t1),
		func() any {
			return alAnd(
				alEqual(alHead(t1), "m"),
				func() any {
					return alAnd(
						alEqual(nth(1, t1), "map"),
						func() any {
							return alAnd(
								alEqual(xaListLen(nth(2, t1)), 2),
								func() any {
									return alAnd(
										xaGtrecOpenOrAnyP(xaGtypDeref(nth(0, nth(2, t1)), subst)),
										func() any {
											return xaGtrecOpenOrAnyP(xaGtypDeref(nth(1, nth(2, t1)), subst))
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

// Non-record actual against an expected record nested inside a type: an empty builder is the closed empty record;
// anything else (a bare or typed map) proves no key and is rejected. A bare `map` is accepted only at a top-level
// guarded boundary (`xa-gtrec-map-boundary-p`, from `xa-gtyp-unify-one`).
func xaGtrecUnifyMr(t1 any, t2 any, rem any, subst any, n any) any {
	if alTruthy(xaGtrecEmptyBuilderP(t1, subst)) {
		return xaGtrecUnifyRr([]any{nil, nil, nil, " rec-lit"}, xaGtrecFlat(t2, subst), rem, subst, n)
	} else {
		return alCons(nil, subst)
	}
}

// Entry of `xa-gtyp-unify-loop-n` when either side is a record (`t1` actual, `t2` expected, both dereferenced).
func xaGtrecUnify(t1 any, t2 any, rem any, subst any, n any) any {
	if (alTruthy(xaGtrecTermP(t1)) && alTruthy(xaGtrecTermP(t2))) {
		return xaGtrecUnifyRr(xaGtrecFlat(t1, subst), xaGtrecFlat(t2, subst), rem, subst, n)
	} else if alTruthy(xaGtrecTermP(t1)) {
		return xaGtrecUnifyRm(t1, t2, rem, subst, n)
	} else {
		return xaGtrecUnifyMr(t1, t2, rem, subst, n)
	}
}

// Key-paired children of two record terms for the any-against-claim walk (`xa-gtyp-any-claim-push`): records of
// different shapes pair field types by key, never by position, and share their row slots.
func xaGtrecClaimPairs(a any, b any, rem any) any {
	va := xaGtrecView(a)
	vb := xaGtrecView(b)
	c := xaGtrecCmp(nth(0, va), nth(0, vb), true, nil, nil, nil)
	rows := func() any { if ((!(nth(2, va) == nil)) && (!(nth(2, vb) == nil))) { return alCons(alCons(nth(2, va), nth(2, vb)), rem) }; return rem }()
	return xaObjWasmBs(nth(1, c), rows)
}

// Invariant (`(pid ...)`) equality of two records: same keys, requiredness and openness, identical row, field
// types compared pairwise; returns the extended worklist or `'fail`. The mode leaf is ignored, so a literal record
// meets the same declared record.
func xaGtrecInvEqPush(a any, b any, subst any, rem any) any {
	fa := xaGtrecFlat(a, subst)
	fb := xaGtrecFlat(b, subst)
	c := xaGtrecCmp(xaGtrecFFields(fa), xaGtrecFFields(fb), true, nil, nil, nil)
	ra := xaGtrecFRow(fa)
	rb := xaGtrecFRow(fb)
	if (alTruthy(nth(0, c)) &&
		(nth(2, c) == nil) &&
		(nth(3, c) == nil) &&
		alEqual(xaGtrecFOpen(fa), xaGtrecFOpen(fb)) &&
		alTruthy(xaGtrecReqEqP(xaGtrecFFields(fa), xaGtrecFFields(fb))) &&
		(alEqual(ra, rb) ||
			(pairp(ra) && alEqual(alHead(ra), "uv")) ||
			(pairp(rb) && alEqual(alHead(rb), "uv")))) {
		return xaObjWasmBs(nth(1, c), rem)
	} else {
		return alSym("fail")
	}
}

// True when two key-equal sorted field lists agree on requiredness.
func xaGtrecReqEqP(as any, bs any) any {
	if ((as == nil) || (bs == nil)) {
		return true
	} else if (!(alEqual((nth(1, alHead(as)) == nil), (nth(1, alHead(bs)) == nil)))) {
		return nil
	} else {
		return xaGtrecReqEqP(alTail(as), alTail(bs))
	}
}

// Explicit-stack test that a type holds a record somewhere an unchecked value would forge it: a record with a
// named row (at any depth, even directly at a guarded boundary), or any record nested inside a container (whose
// shallow guard never checks elements, length-indexed vectors included) or returned by a function type (a `functionp`
// guard never checks results). `(? record)` at the top keeps the boundary guard and is allowed, and a `(pid M)` holds
// no message value (its senders are checked), so it is not a container here.
func xaGtrecCastBadLoop(stk any, subst any, n any) any {
	if ((stk == nil) || (n > 4096)) {
		return nil
	} else {
		t0 := xaGtypDeref(alHead(alHead(stk)), subst)
		inside := alTail(alHead(stk))
		rem := alTail(stk)
		if alTruthy(xaGtrecTermP(t0)) {
			fv := xaGtrecFlat(t0, subst)
			if (alTruthy(inside) ||
				alTruthy(xaGtrecRowVarP(nth(2, xaGtrecView(t0)))) ||
				(!(xaGtrecFRow(fv) == nil))) {
				return true
			} else {
				return xaGtrecCastBadLoop(
					xaNtGrefPushPol(xaGtrecFieldTypes(xaGtrecFFields(fv), nil), nil, rem),
					subst,
					(n + 1),
				)
			}
		} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
			return xaGtrecCastBadLoop(alCons(alCons(nth(1, t0), inside), rem), subst, (n + 1))
		} else if (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "pid")) {
			return xaGtrecCastBadLoop(rem, subst, (n + 1))
		} else if (pairp(t0) && alEqual(alHead(t0), "vn")) {
			return xaGtrecCastBadLoop(alCons(alCons(nth(2, t0), true), rem), subst, (n + 1))
		} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
			return xaGtrecCastBadLoop(alCons(alCons(nth(2, t0), true), rem), subst, (n + 1))
		} else if (pairp(t0) &&
			(alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m") || alEqual(alHead(t0), "h"))) {
			return xaGtrecCastBadLoop(
				xaNtGrefPushPol(
					func() any { if alEqual(alHead(t0), "h") { return xaGtypHetElems(t0) }; return nth(2, t0) }(),
					true,
					rem,
				),
				subst,
				(n + 1),
			)
		} else if (pairp(t0) && (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values"))) {
			return xaGtrecCastBadLoop(xaNtGrefPushPol(nth(1, t0), inside, rem), subst, (n + 1))
		} else {
			return xaGtrecCastBadLoop(rem, subst, (n + 1))
		}
	}
}

// True when a record's row slot holds a row variable term (instantiated or rigid), whatever it is bound to: the
// cast checks run after an unknown actual already bound open variables to `any`.
func xaGtrecRowVarP(row any) any {
	return (pairp(row) && (alEqual(alHead(row), "uv") || alEqual(alHead(row), "tp")))
}

// True when no unknown value may be cast to `t2` even at a guarded boundary (a named row, or a record nested in
// a container); joined into `xa-gtyp-eff-cast-bad-p`.
func xaGtrecCastBadP(t2 any, subst any) any {
	return xaGtrecCastBadLoop([]any{alCons(t2, nil)}, subst, 0)
}

// True when a declared type holds a record at the top (directly, nullable, or as a union member), the binder
// positions that reject an implicit cast.
func xaGtrecTopRecP(declt any, subst any) any {
	return xaGtrecTopAnyP([]any{declt}, subst, alSym("rec"), 0)
}

// Explicit-stack test that some member of the types in `stk`, looking through `?` and `or`, is a record (`what`
// `'rec`) or an unchecked map-like actual (`'unchecked`: unknown, bare `map`, or a typed/inferred map).
func xaGtrecTopAnyP(stk any, subst any, what any, n any) any {
	if ((stk == nil) || (n > 256)) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		if (alEq(what, alSym("rec")) && alTruthy(xaGtrecTermP(d))) {
			return true
		} else if (alEq(what, alSym("unchecked")) &&
			((d == nil) ||
				alEqual(d, "map") ||
				(pairp(d) && (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) && alEqual(nth(1, d), "map")))) {
			return true
		} else if (pairp(d) && alEqual(alHead(d), "?")) {
			return xaGtrecTopAnyP(alCons(nth(1, d), alTail(stk)), subst, what, (n + 1))
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtrecTopAnyP(xaAppendFast(nth(1, d), alTail(stk)), subst, what, (n + 1))
		} else {
			return xaGtrecTopAnyP(alTail(stk), subst, what, (n + 1))
		}
	}
}

// True when a bare `map` (or `(? map)`) actual meets a record (or `(? record)`) at a top-level guarded boundary
// (parameter, return or struct field): the runtime predicate checks it, so the gradual cast is allowed there.
func xaGtrecMapBoundaryP(t1 any, t2 any, subst any) any {
	d1 := xaGtypDeref(t1, subst)
	d2 := xaGtypDeref(t2, subst)
	return alAnd(
		(alEqual(d1, "map") ||
			(pairp(d1) && alEqual(alHead(d1), "?") && alEqual(xaGtypDeref(nth(1, d1), subst), "map"))),
		func() any {
			return alAnd(
				alOr(
					xaGtrecTermP(d2),
					func() any {
						return alAnd(
							pairp(d2),
							func() any {
								return alAnd(
									alEqual(alHead(d2), "?"),
									func() any {
										return xaGtrecTermP(xaGtypDeref(nth(1, d2), subst))
									},
								)
							},
						)
					},
				),
				func() any {
					return (xaGtypEffCastBadP(d2, subst) == nil)
				},
			)
		},
	)
}

// True for an actual a record binder cannot accept without a runtime guard: unknown, a bare `map`, or a typed or
// inferred non-record map, also as a nullable or union member.
func xaGtrecUncheckActualP(cval any, subst any) any {
	return alOr(
		(xaGtypDeref(cval, subst) == nil),
		func() any {
			return xaGtrecTopAnyP([]any{cval}, subst, alSym("unchecked"), 0)
		},
	)
}

// Rejects an implicit cast of an unchecked value into a record at an unguarded binder (`let`, `bind`, `setq`):
// only parameters, returns and struct fields carry the runtime guard a cast needs.
func xaGtrecChkBinderCast(cval any, declt any, subst any, what any) any {
	if (alTruthy(xaGtrecTopRecP(declt, subst)) && alTruthy(xaGtrecUncheckActualP(cval, subst))) {
		panic(alCat("Type error: cannot cast an untyped value into (record ...) at a ", alCat(what, "; pass it through a typed function parameter")))
	} else {
		return true
	}
}

// Joins the fields of two closed records: union of keys, a key on one side only (or optional on either) optional,
// field types joined. Returns `(fields . dyn)`.
func xaGtrecJoinClosed(as any, bs any, dyn any, strictP any, acc any) any {
	if ((as == nil) && (bs == nil)) {
		return alCons(reverse(acc), dyn)
	} else if ((bs == nil) ||
		((!(as == nil)) && alTruthy(xaRecStrLt(alHead(alHead(as)), alHead(alHead(bs)))))) {
		return xaGtrecJoinClosed(
			alTail(as),
			bs,
			dyn,
			strictP,
			alCons([]any{alHead(alHead(as)), nil, nth(2, alHead(as))}, acc),
		)
	} else if ((as == nil) || alTruthy(xaRecStrLt(alHead(alHead(bs)), alHead(alHead(as))))) {
		return xaGtrecJoinClosed(
			as,
			alTail(bs),
			dyn,
			strictP,
			alCons([]any{alHead(alHead(bs)), nil, nth(2, alHead(bs))}, acc),
		)
	} else {
		jr := xaGtypJoin2Strict(nth(2, alHead(as)), nth(2, alHead(bs)), dyn, strictP)
		return xaGtrecJoinClosed(
			alTail(as),
			alTail(bs),
			alTail(jr),
			strictP,
			alCons([]any{
				alHead(alHead(as)),
				func() any { if (alTruthy(nth(1, alHead(as))) && alTruthy(nth(1, alHead(bs)))) { return true }; return nil }(),
				alHead(jr),
			}, acc),
		)
	}
}

// Joins the common explicit keys of two records with an open side (keys on one side only drop into the open tail).
func xaGtrecJoinCommon(as any, bs any, dyn any, strictP any, acc any) any {
	if ((as == nil) || (bs == nil)) {
		return alCons(reverse(acc), dyn)
	} else if alTruthy(xaRecStrLt(alHead(alHead(as)), alHead(alHead(bs)))) {
		return xaGtrecJoinCommon(alTail(as), bs, dyn, strictP, acc)
	} else if alTruthy(xaRecStrLt(alHead(alHead(bs)), alHead(alHead(as)))) {
		return xaGtrecJoinCommon(as, alTail(bs), dyn, strictP, acc)
	} else {
		jr := xaGtypJoin2Strict(nth(2, alHead(as)), nth(2, alHead(bs)), dyn, strictP)
		return xaGtrecJoinCommon(
			alTail(as),
			alTail(bs),
			alTail(jr),
			strictP,
			alCons([]any{
				alHead(alHead(as)),
				func() any { if (alTruthy(nth(1, alHead(as))) && alTruthy(nth(1, alHead(bs)))) { return true }; return nil }(),
				alHead(jr),
			}, acc),
		)
	}
}

// Join of two records (Section 4.3): closed with closed over the union of keys; with an open side over the common
// keys, keeping a row only when both rows are the same variable and no key was dropped (a dropped key would let the
// shared row later claim it at another type). Mode is rigid iff both are rigid. Never fails.
func xaGtrecJoinRr(d1 any, d2 any, dyn any, strictP any) any {
	f1 := xaGtrecFlat(d1, alHead(dyn))
	f2 := xaGtrecFlat(d2, alHead(dyn))
	mode := func() any { if (alTruthy(xaGtrecFRigidP(f1)) && alTruthy(xaGtrecFRigidP(f2))) { return xaGtrecRigid() }; return xaGtrecLit() }()
	if ((xaGtrecFOpen(f1) == nil) && (xaGtrecFOpen(f2) == nil)) {
		jr := xaGtrecJoinClosed(xaGtrecFFields(f1), xaGtrecFFields(f2), dyn, strictP, nil)
		return alCons(xaGtrecMk(alHead(jr), nil, nil, mode), alTail(jr))
	} else {
		jr := xaGtrecJoinCommon(xaGtrecFFields(f1), xaGtrecFFields(f2), dyn, strictP, nil)
		r1 := xaGtrecFRow(f1)
		nj := xaListLen(alHead(jr))
		row := func() any {
			if ((!(r1 == nil)) &&
				alEqual(r1, xaGtrecFRow(f2)) &&
				alEqual(nj, xaListLen(xaGtrecFFields(f1))) &&
				alEqual(nj, xaListLen(xaGtrecFFields(f2)))) {
				return r1
			} else {
				return nil
			}
		}()
		return alCons(xaGtrecMk(alHead(jr), true, row, mode), alTail(jr))
	}
}

// Join of a record with any other type: two records join structurally; a record with a map widens to bare `map`;
// with a closed union it joins into the union (as does a record whose fields make a negative effect claim, which
// widening would erase); anything else is gradual `any`, exactly as the map literal a record
// literal replaces joined before Wave-T15 (so `(if c 'streamed (map ':streamed t))` keeps compiling).
func xaGtrecJoin(d1 any, d2 any, dyn any, strictP any) any {
	if (alTruthy(xaGtrecTermP(d1)) && alTruthy(xaGtrecTermP(d2))) {
		return xaGtrecJoinRr(d1, d2, dyn, strictP)
	} else if alTruthy(xaGtrecNegClaimP(
		xaGtrecFFields(
			xaGtrecFlat(
				func() any { if alTruthy(xaGtrecTermP(d1)) { return d1 }; return d2 }(),
				alHead(dyn),
			),
		),
		alHead(dyn),
	)) {
		return alCons(xaGtypMkOrIn([]any{d1, d2}, alHead(dyn)), dyn)
	} else if (alEqual(d1, "map") || alEqual(d2, "map")) {
		return alCons("map", dyn)
	} else if ((pairp(d1) &&
			(alEqual(alHead(d1), "g") || alEqual(alHead(d1), "m")) &&
			alEqual(nth(1, d1), "map")) ||
		(pairp(d2) &&
			(alEqual(alHead(d2), "g") || alEqual(alHead(d2), "m")) &&
			alEqual(nth(1, d2), "map"))) {
		return alCons("map", dyn)
	} else if (alTruthy(xaGtypOrP(d1)) || alTruthy(xaGtypOrP(d2))) {
		return alCons(xaGtypMkOrIn([]any{d1, d2}, alHead(dyn)), dyn)
	} else {
		return alCons(nil, dyn)
	}
}

// Record operation a (builtin-resolved) call name denotes, or nil.
func xaGtrecOpName(hn any) any {
	if alTruthy(xaStrIn(hn, "get", "map-get")) {
		return "get"
	} else if alTruthy(xaStrIn(hn, "get-or", "map-get-or")) {
		return "get-or"
	} else if alTruthy(xaStrIn(hn, "has", "map-has")) {
		return "has"
	} else if alTruthy(xaStrIn(hn, "put", "map-put")) {
		return "put"
	} else if alTruthy(xaStrIn(hn, "del", "map-del")) {
		return "del"
	} else if alTruthy(xaStrIn(hn, "len", "map-len")) {
		return "len"
	} else if alEqual(hn, "map-keys") {
		return "keys"
	} else if alEqual(hn, "map-merge") {
		return "merge"
	} else {
		return nil
	}
}

// Arity each record operation takes.
func xaGtrecOpArity(op any) any {
	if alTruthy(xaStrIn(op, "get", "has", "del", "merge")) {
		return 2
	} else if alTruthy(xaStrIn(op, "get-or", "put")) {
		return 3
	} else {
		return 1
	}
}

// Keyword name a key's type pins (`"sym::host"` -> `":host"`), else nil.
func xaGtrecKeyLit(kt any, subst any) any {
	d := xaGtypDeref(kt, subst)
	if (alTruthy(xaSymLitP(d)) &&
		(alLen(xaSymLitName(d)) > 1) &&
		alEqual(alAt(xaSymLitName(d), 0), 58)) {
		return xaSymLitName(d)
	} else {
		return nil
	}
}

// True for an empty map literal `(make-map)` / `(map)` (unshadowed spelling), the start of a literal chain.
func xaGtrecEmptyMapExprP(e any) any {
	return alAnd(
		pairp(e),
		func() any {
			return alAnd(
				(alTail(e) == nil),
				func() any {
					return alAnd(
						symbolp(alHead(e)),
						func() any {
							return xaStrIn(xaBiName(alStr(alHead(e))), "make-map", "map")
						},
					)
				},
			)
		},
	)
}

// True when a call is a record operation site: a record operation of the right arity whose map argument is a
// record, or the first `put` of a keyword-key literal chain. `user-p` marks a user definition of the name.
func xaGtrecOpSiteP(hn any, argc any, args_orig any, arg_vals any, userP any, subst any) any {
	op := xaGtrecOpName(xaBiName(hn))
	return alAnd(
		(!(op == nil)),
		func() any {
			return alAnd(
				(userP == nil),
				func() any {
					return alAnd(
						alEqual(argc, xaGtrecOpArity(op)),
						func() any {
							return alOr(
								xaGtrecTermP(xaGtypDeref(alHead(arg_vals), subst)),
								func() any {
									return alOr(
										alAnd(
											alEqual(op, "merge"),
											func() any {
												return xaGtrecTermP(xaGtypDeref(nth(1, arg_vals), subst))
											},
										),
										func() any {
											return alAnd(
												alEqual(op, "put"),
												func() any {
													return alAnd(
														pairp(args_orig),
														func() any {
															return alAnd(
																xaGtrecEmptyMapExprP(alHead(args_orig)),
																func() any {
																	return (!(xaGtrecKeyLit(nth(1, arg_vals), subst) == nil))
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
}

// Raises a record diagnostic inside function `fn`.
func xaGtrecErr(state any, msg any) any {
	panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": ", msg))))
}

// `record has no key :k (declared keys: ...)`.
func xaGtrecNoKey(state any, k any, fields any) any {
	return xaGtrecErr(
		state,
		alCat("record has no key ", alCat(k, alCat(" (declared keys: ", alCat(xaRecJoinKeys(xaAirWproofTermIdxs(fields, nil), ""), ")")))),
	)
}

// Value type of a field read: the field type, nullable when the key is optional.
func xaGtrecReadType(f any) any {
	if alTruthy(nth(1, f)) {
		return nth(2, f)
	} else {
		return xaGtypMkOpt(nth(2, f))
	}
}

// Join of every field's read type plus `acc` (`'none` when nothing joined yet); returns `(type . dyn)`.
func xaGtrecJoinAll(fields any, acc any, dyn any, strictP any) any {
	if (fields == nil) {
		return alCons(func() any { if alEq(acc, alSym("none")) { return "nil" }; return acc }(), dyn)
	} else if alEq(acc, alSym("none")) {
		return xaGtrecJoinAll(alTail(fields), nth(2, alHead(fields)), dyn, strictP)
	} else {
		jr := xaGtypJoin2Strict(acc, nth(2, alHead(fields)), dyn, strictP)
		return xaGtrecJoinAll(alTail(fields), alHead(jr), alTail(jr), strictP)
	}
}

// Keyword names of a closed union of keyword singletons (`(or ':a ':b)`), else nil.
func xaGtrecKeyUnion(kt any, subst any) any {
	d := xaGtypDeref(kt, subst)
	ms := xaSymMembersGen(d)
	if (alTruthy(xaGtypOrP(d)) && pairp(ms)) {
		return xaGtrecLitNames(ms, nil)
	} else {
		return nil
	}
}

// Names of singleton members.
func xaGtrecLitNames(ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaGtrecLitNames(alTail(ms), alCons(xaSymLitName(alHead(ms)), acc))
	}
}

// `get` over a union of keys: the join of the named fields' read types; an undeclared member is an error on a
// rigid record and contributes `nil` on a literal one.
func xaGtrecGetUnion(ks any, fv any, acc any, state any, dyn any) any {
	if (ks == nil) {
		return alCons(func() any { if alEq(acc, alSym("none")) { return "nil" }; return acc }(), dyn)
	} else {
		f := xaAirOptBwHeadGroup(xaGtrecFFields(fv), alHead(ks))
		tp := func() any {
			if (!(f == nil)) {
				return xaGtrecReadType(f)
			} else if alTruthy(xaGtrecFRigidP(fv)) {
				return xaGtrecNoKey(state, alHead(ks), xaGtrecFFields(fv))
			} else {
				return "nil"
			}
		}()
		jr := func() any { if alEq(acc, alSym("none")) { return alCons(tp, dyn) }; return xaGtypJoin2Strict(acc, tp, dyn, true) }()
		return xaGtrecGetUnion(alTail(ks), fv, alHead(jr), state, alTail(jr))
	}
}

// Types `(get r k)` (Section 4.4).
func xaGtrecOpGet(fv any, kt any, state any, dyn any) any {
	k := xaGtrecKeyLit(kt, alHead(dyn))
	ks := func() any { if (k == nil) { return xaGtrecKeyUnion(kt, alHead(dyn)) }; return nil }()
	fs := xaGtrecFFields(fv)
	if (!(k == nil)) {
		f := xaAirOptBwHeadGroup(fs, k)
		if (!(f == nil)) {
			return alCons(xaGtrecReadType(f), dyn)
		} else if alTruthy(xaGtrecFRigidP(fv)) {
			return xaGtrecNoKey(state, k, fs)
		} else {
			return alCons("nil", dyn)
		}
	} else if (!(ks == nil)) {
		return xaGtrecGetUnion(ks, fv, alSym("none"), state, dyn)
	} else if (alTruthy(xaGtrecFOpen(fv)) && alTruthy(alVecRef(state, 10))) {
		return xaGtrecErr(state, "dynamic-key read of an open record is any, rejected under --strict-types")
	} else if alTruthy(xaGtrecFOpen(fv)) {
		return alCons(nil, dyn)
	} else {
		jr := xaGtrecJoinAll(fs, alSym("none"), dyn, alVecRef(state, 10))
		return alCons(xaGtypMkOpt(alHead(jr)), alTail(jr))
	}
}

// Checks that a value of type `vt` fits field type `ft`, returning the updated dyn or nil. `put` and `get-or` carry
// no runtime guard, so an unchecked value never fits a record-typed field, and an unknown one never fits a type
// making an effect claim, a named row or a record inside a container (`xa-gtyp-eff-cast-bad-p`).
func xaGtrecFits(vt any, ft any, dyn any) any {
	d := xaGtypDeref(vt, alHead(dyn))
	if alEqual(d, "__err__") {
		return dyn
	} else if (alTruthy(xaGtrecTopRecP(ft, alHead(dyn))) && alTruthy(xaGtrecUncheckActualP(vt, alHead(dyn)))) {
		return nil
	} else if (d == nil) {
		if alTruthy(xaGtypEffCastBadP(ft, alHead(dyn))) {
			return nil
		} else {
			return dyn
		}
	} else {
		ur := xaGtypCompatOne(vt, ft, dyn)
		if alTruthy(alHead(ur)) {
			return alTail(ur)
		} else {
			return nil
		}
	}
}

// Types `(get-or r k d)` (Section 4.4): presence-based, the default must fit the field's type on a declared record;
// on an inferred literal record (pre-Wave-T15 map code such as a `'not-found` sentinel) the two types join.
func xaGtrecOpGetOr(fv any, kt any, dt any, state any, dyn any) any {
	k := xaGtrecKeyLit(kt, alHead(dyn))
	fs := xaGtrecFFields(fv)
	dd := xaGtypDeref(dt, alHead(dyn))
	sp := alVecRef(state, 10)
	if ((k == nil) && alTruthy(xaGtrecFOpen(fv)) && alTruthy(sp)) {
		return xaGtrecErr(state, "dynamic-key read of an open record is any, rejected under --strict-types")
	} else if (k == nil) {
		if alTruthy(xaGtrecFOpen(fv)) {
			return alCons(nil, dyn)
		} else {
			return xaGtrecJoinAll(fs, dt, dyn, sp)
		}
	} else if (xaAirOptBwHeadGroup(fs, k) == nil) {
		if alTruthy(xaGtrecFRigidP(fv)) {
			return xaGtrecNoKey(state, k, fs)
		} else {
			return alCons(dt, dyn)
		}
	} else {
		f := xaAirOptBwHeadGroup(fs, k)
		ft := nth(2, f)
		fit := func() any { if alEqual(dd, "nil") { return dyn }; return xaGtrecFits(dt, ft, dyn) }()
		if ((nth(1, f) == nil) && alTruthy(xaGtypJaWashP(dt, ft, alHead(dyn)))) {
			return xaGtypJoin2Strict(xaGtrecReadType(f), dt, dyn, sp)
		} else if ((fit == nil) && (xaGtrecFRigidP(fv) == nil) && (xaGtypEffCastBadP(ft, alHead(dyn)) == nil)) {
			return xaGtypJoin2Strict(xaGtrecReadType(f), dt, dyn, sp)
		} else if (fit == nil) {
			return xaGtrecErr(
				state,
				alCat("default for record key ", alCat(k, alCat(" expects ", alCat(xaGtypFmtEval(ft, alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(dt, alHead(dyn), nil)))))),
			)
		} else if (alEqual(dd, "nil") && (nth(1, f) == nil)) {
			return alCons(xaGtypMkOpt(ft), fit)
		} else {
			return alCons(ft, fit)
		}
	}
}

// `record key :k expects T, got V`.
func xaGtrecBadVal(state any, k any, ft any, vt any, subst any) any {
	return xaGtrecErr(
		state,
		alCat("record key ", alCat(k, alCat(" expects ", alCat(xaGtypFmtEval(ft, subst, nil), alCat(", got ", xaGtypFmtEval(vt, subst, nil)))))),
	)
}

// Checks `put` of value type `vt` into every named key of a rigid record (a literal or a union key).
func xaGtrecPutRigidKeys(ks any, fv any, vt any, state any, dyn any) any {
	if (ks == nil) {
		return dyn
	} else {
		f := xaAirOptBwHeadGroup(xaGtrecFFields(fv), alHead(ks))
		if (f == nil) {
			return xaGtrecNoKey(state, alHead(ks), xaGtrecFFields(fv))
		} else {
			d1 := xaGtrecFits(vt, nth(2, f), dyn)
			if (d1 == nil) {
				return xaGtrecBadVal(state, alHead(ks), nth(2, f), vt, alHead(dyn))
			} else {
				return xaGtrecPutRigidKeys(alTail(ks), fv, vt, state, d1)
			}
		}
	}
}

// Map type a literal record widens to once a non-literal key is written: `(map (K join sym) (V join fields))`.
func xaGtrecWidenMap(fs any, kt any, vt any, dyn any, strictP any) any {
	if alTruthy(xaGtrecNegClaimP(fs, alHead(dyn))) {
		panic("Type error: a record whose fields make a negative effect claim cannot widen to a map")
	} else {
		jk := xaGtypJoin2Strict(kt, "sym", dyn, strictP)
		jv := func() any { if alEq(vt, alSym("none")) { return xaGtrecJoinAll(fs, alSym("none"), alTail(jk), strictP) }; return xaGtrecJoinAll(fs, vt, alTail(jk), strictP) }()
		return alCons([]any{"g", "map", []any{alHead(jk), alHead(jv)}}, alTail(jv))
	}
}

// Types `(put r k v)` (Section 4.4): rigid records keep their type and check the value; literal records grow or
// replace the field; a non-literal key widens a literal record to a map.
func xaGtrecOpPut(t0 any, fv any, kt any, vt any, state any, dyn any) any {
	k := xaGtrecKeyLit(kt, alHead(dyn))
	ks := func() any { if (k == nil) { return xaGtrecKeyUnion(kt, alHead(dyn)) }; return []any{k} }()
	pv := xaGtypPrimaryType(vt, alHead(dyn))
	if alTruthy(xaGtrecFRigidP(fv)) {
		if (ks == nil) {
			return xaGtrecErr(
				state,
				alCat("put on a record needs a declared key, got ", xaGtypFmtEval(kt, alHead(dyn), nil)),
			)
		} else {
			return alCons(xaGtypResolveEval(t0, alHead(dyn), nil), xaGtrecPutRigidKeys(ks, fv, pv, state, dyn))
		}
	} else if (!(k == nil)) {
		return alCons(xaGtrecMk(
			xaGtrecFieldPut(xaGtrecFFields(fv), k, true, pv, nil),
			nth(1, fv),
			nth(2, fv),
			nth(3, fv),
		), dyn)
	} else {
		return xaGtrecWidenMap(xaGtrecFFields(fv), kt, pv, dyn, alVecRef(state, 10))
	}
}

// Types `(del r k)` (Section 4.4): a rigid record may drop only an optional declared key; a literal record removes
// the field functionally.
func xaGtrecOpDel(t0 any, fv any, kt any, state any, dyn any) any {
	k := xaGtrecKeyLit(kt, alHead(dyn))
	fs := xaGtrecFFields(fv)
	f := func() any { if (k == nil) { return nil }; return xaAirOptBwHeadGroup(fs, k) }()
	if ((k == nil) && alTruthy(xaGtrecFRigidP(fv))) {
		return xaGtrecErr(
			state,
			alCat("del on a record needs a declared key, got ", xaGtypFmtEval(kt, alHead(dyn), nil)),
		)
	} else if (k == nil) {
		return xaGtrecWidenMap(fs, kt, alSym("none"), dyn, alVecRef(state, 10))
	} else if ((f == nil) && alTruthy(xaGtrecFRigidP(fv))) {
		return xaGtrecNoKey(state, k, fs)
	} else if (f == nil) {
		return alCons(t0, dyn)
	} else if (alTruthy(xaGtrecFRigidP(fv)) && alEq(nth(1, f), alSym("has"))) {
		return alCons(xaGtrecMk(xaGtrecFieldPut(fs, k, nil, nth(2, f), nil), nth(1, fv), nth(2, fv), nth(3, fv)), dyn)
	} else if alTruthy(xaGtrecFRigidP(fv)) {
		if alTruthy(nth(1, f)) {
			return xaGtrecErr(state, alCat("cannot delete required record key ", k))
		} else {
			return alCons(xaGtypResolveEval(t0, alHead(dyn), nil), dyn)
		}
	} else {
		return alCons(xaGtrecMk(xaGtrecFieldDel(fs, k, nil), nth(1, fv), nth(2, fv), nth(3, fv)), dyn)
	}
}

// Singleton key types of a field list.
func xaGtrecKeyTypes(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		return xaGtrecKeyTypes(alTail(fields), alCons(xaSymMk(alHead(alHead(fields))), acc))
	}
}

// Types `(map-keys r)`: a closed record lists the closed union of its keys (marked inferred for a literal record,
// so the Wave-T12 open-dispatch rule applies under a catch-all); an open record lists `any`.
func xaGtrecOpKeys(fv any, dyn any) any {
	if alTruthy(xaGtrecFOpen(fv)) {
		return alCons([]any{"g", "list", []any{nil}}, dyn)
	} else if (xaGtrecFFields(fv) == nil) {
		return alCons("nil", dyn)
	} else {
		return alCons([]any{
			"g",
			"list",
			[]any{
				xaGtypMkOrK(
					xaGtrecKeyTypes(xaGtrecFFields(fv), nil),
					func() any { if alTruthy(xaGtrecFRigidP(fv)) { return nil }; return alSym("inf") }(),
				),
			},
		}, dyn)
	}
}

// Merges two closed records' fields (Section 4.4): a key in one side keeps that side's field; in both with a
// required right field takes the right field; with an optional right field joins both value types and is
// required iff it is required in either input.
func xaGtrecMergeClosed(as any, bs any, dyn any, acc any) any {
	if ((as == nil) && (bs == nil)) {
		return alCons(reverse(acc), dyn)
	} else if ((bs == nil) ||
		((!(as == nil)) && alTruthy(xaRecStrLt(alHead(alHead(as)), alHead(alHead(bs)))))) {
		return xaGtrecMergeClosed(alTail(as), bs, dyn, alCons(alHead(as), acc))
	} else if ((as == nil) || alTruthy(xaRecStrLt(alHead(alHead(bs)), alHead(alHead(as))))) {
		return xaGtrecMergeClosed(as, alTail(bs), dyn, alCons(alHead(bs), acc))
	} else if alTruthy(nth(1, alHead(bs))) {
		return xaGtrecMergeClosed(alTail(as), alTail(bs), dyn, alCons(alHead(bs), acc))
	} else {
		jr := xaGtypJoin2Strict(nth(2, alHead(as)), nth(2, alHead(bs)), dyn, true)
		return xaGtrecMergeClosed(
			alTail(as),
			alTail(bs),
			alTail(jr),
			alCons([]any{alHead(alHead(as)), nth(1, alHead(as)), alHead(jr)}, acc),
		)
	}
}

// True when every optional key of `bs` is already declared in `as` (so merging closed `bs` onto open `as`
// cannot expose an untyped extra key from `as` under an optional field of `bs`).
func xaGtrecOptInFieldsP(bs any, as any) any {
	if (bs == nil) {
		return true
	} else if (alTruthy(nth(1, alHead(bs))) || (!(xaAirOptBwHeadGroup(as, alHead(alHead(bs))) == nil))) {
		return xaGtrecOptInFieldsP(alTail(bs), as)
	} else {
		return nil
	}
}

// Types `(map-merge r1 r2)`: two closed records merge per key; an open left record merged with a closed right
// record (whose optional keys are all declared on the left) stays an open record; otherwise delegates to
// `xa-gtrec-merge-widen`.
func xaGtrecOpMerge(t1 any, t2 any, state any, dyn any) any {
	d1 := xaGtypDeref(t1, alHead(dyn))
	d2 := xaGtypDeref(t2, alHead(dyn))
	if (alTruthy(xaGtrecTermP(d1)) && alTruthy(xaGtrecTermP(d2))) {
		f1 := xaGtrecFlat(d1, alHead(dyn))
		f2 := xaGtrecFlat(d2, alHead(dyn))
		o1 := xaGtrecFOpen(f1)
		o2 := xaGtrecFOpen(f2)
		if ((o1 == nil) && (o2 == nil)) {
			mr := xaGtrecMergeClosed(xaGtrecFFields(f1), xaGtrecFFields(f2), dyn, nil)
			return alCons(xaGtrecMk(
				alHead(mr),
				nil,
				nil,
				func() any { if (alTruthy(xaGtrecFRigidP(f1)) && alTruthy(xaGtrecFRigidP(f2))) { return xaGtrecRigid() }; return xaGtrecLit() }(),
			), alTail(mr))
		} else if ((o2 == nil) && alTruthy(xaGtrecOptInFieldsP(xaGtrecFFields(f2), xaGtrecFFields(f1)))) {
			mr := xaGtrecMergeClosed(xaGtrecFFields(f1), xaGtrecFFields(f2), dyn, nil)
			return alCons(xaGtrecMk(alHead(mr), true, nil, xaGtrecRigid()), alTail(mr))
		} else {
			return xaGtrecMergeWiden(d1, d2, state, dyn)
		}
	} else {
		return xaGtrecMergeWiden(d1, d2, state, dyn)
	}
}

// `map-merge` fallback when operands are not a closed-record merge: merges a closed record with a typed/inferred
// map cleanly, preserves negative-claim checks, and forbids widening records to untyped `map` under `--strict-types`.
func xaGtrecMergeWiden(d1 any, d2 any, state any, dyn any) any {
	strictP := alVecRef(state, 10)
	if ((alTruthy(xaGtrecTermP(d1)) &&
			alTruthy(xaGtrecNegClaimP(xaGtrecFFields(xaGtrecFlat(d1, alHead(dyn))), alHead(dyn)))) ||
		(alTruthy(xaGtrecTermP(d2)) &&
			alTruthy(xaGtrecNegClaimP(xaGtrecFFields(xaGtrecFlat(d2, alHead(dyn))), alHead(dyn))))) {
		panic("Type error: a record whose fields make a negative effect claim cannot widen to a map")
	} else if (alTruthy(xaGtrecTermP(d1)) &&
		pairp(d2) &&
		alTruthy(xaStrIn(alHead(d2), "g", "m")) &&
		alEqual(nth(1, d2), "map") &&
		alEqual(xaListLen(nth(2, d2)), 2)) {
		rm := xaGtypRecMergeMap(d1, d2, dyn, strictP)
		if (!(rm == nil)) {
			return rm
		} else if alTruthy(strictP) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": map-merge cannot widen open record to untyped map under --strict-types")))
		} else {
			return alCons("map", dyn)
		}
	} else if (alTruthy(xaGtrecTermP(d2)) &&
		pairp(d1) &&
		alTruthy(xaStrIn(alHead(d1), "g", "m")) &&
		alEqual(nth(1, d1), "map") &&
		alEqual(xaListLen(nth(2, d1)), 2)) {
		rm := xaGtypRecMergeMap(d2, d1, dyn, strictP)
		if (!(rm == nil)) {
			return rm
		} else if alTruthy(strictP) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": map-merge cannot widen open record to untyped map under --strict-types")))
		} else {
			return alCons("map", dyn)
		}
	} else if alTruthy(strictP) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": map-merge cannot widen open record to untyped map under --strict-types")))
	} else {
		return alCons("map", dyn)
	}
}

// Type a unification variable binds to for actual `t1`: a closed literal record (inferred from `(map ':k v ...)`)
// widens to `(map sym V)` like the map literal it replaces, so generic code over keyword maps (`(pick (map ':a 1)
// (map ':b 2))`, a fold accumulator) keeps typing as before Wave-T15; declared records and negative claims stay.
func xaGtrecBindWiden(t1 any, subst any) any {
	if (xaGtrecTermP(t1) == nil) {
		return t1
	} else {
		fv := xaGtrecFlat(t1, subst)
		if (alTruthy(xaGtrecFRigidP(fv)) ||
			alTruthy(xaGtrecFOpen(fv)) ||
			alTruthy(xaGtrecNegClaimP(xaGtrecFFields(fv), subst))) {
			return t1
		} else {
			ct := xaGtrecCommonType(xaGtrecFFields(fv), subst, alSym("none"))
			return []any{
				"g",
				"map",
				[]any{"sym", func() any { if alEq(ct, alSym("none")) { return nil }; return ct }()},
			}
		}
	}
}

// Types a record operation site (`xa-gtrec-op-site-p`); returns `(type . dyn)`. The first `put` of a literal
// chain `(map ':k v ...)` starts a closed literal record.
func xaGtrecOp(hn any, args_orig any, arg_vals any, state any, dyn any) any {
	op := xaGtrecOpName(xaBiName(hn))
	t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
	if alEqual(op, "merge") {
		return xaGtrecOpMerge(nth(0, arg_vals), nth(1, arg_vals), state, dyn)
	} else if (alEqual(op, "put") && (xaGtrecTermP(t0) == nil)) {
		return alCons(xaGtrecMk(
			[]any{
				[]any{
					xaGtrecKeyLit(nth(1, arg_vals), alHead(dyn)),
					true,
					xaGtypPrimaryType(nth(2, arg_vals), alHead(dyn)),
				},
			},
			nil,
			nil,
			xaGtrecLit(),
		), dyn)
	} else {
		fv := xaGtrecFlat(t0, alHead(dyn))
		if alEqual(op, "get") {
			return xaGtrecOpGet(fv, nth(1, arg_vals), state, dyn)
		} else if alEqual(op, "get-or") {
			return xaGtrecOpGetOr(fv, nth(1, arg_vals), nth(2, arg_vals), state, dyn)
		} else if alEqual(op, "has") {
			return alCons("bool", dyn)
		} else if alEqual(op, "put") {
			return xaGtrecOpPut(t0, fv, nth(1, arg_vals), nth(2, arg_vals), state, dyn)
		} else if alEqual(op, "del") {
			return xaGtrecOpDel(t0, fv, nth(1, arg_vals), state, dyn)
		} else if alEqual(op, "len") {
			return alCons("i64", dyn)
		} else {
			return xaGtrecOpKeys(fv, dyn)
		}
	}
}

// `has` narrowing (Section 4.4.1): in the true branch of `(has r ':k)` on a local record `r`, an optional `:k`
// becomes required (tagged `'has`, so `del` may still drop it). Returns the narrowed type, or nil when nothing narrows.
func xaGtrecNarrowHas(cur any, k any, subst any) any {
	d := xaGtypDeref(cur, subst)
	if (xaGtrecTermP(d) == nil) {
		return nil
	} else {
		fv := xaGtrecFlat(d, subst)
		f := xaAirOptBwHeadGroup(xaGtrecFFields(fv), k)
		if ((f == nil) || alTruthy(nth(1, f))) {
			return nil
		} else {
			return xaGtrecMk(
				xaGtrecFieldPut(xaGtrecFFields(fv), k, alSym("has"), nth(2, f), nil),
				nth(1, fv),
				nth(2, fv),
				nth(3, fv),
			)
		}
	}
}

// Formats the fields of a record for diagnostics (`(:host str) (:timeout :opt i64)`).
func xaGtrecFmtFields(fields any, subst any, acc any) any {
	if (fields == nil) {
		return acc
	} else {
		f := alHead(fields)
		s := alCat("(", alCat(alHead(f), alCat(func() any { if alTruthy(nth(1, f)) { return " " }; return " :opt " }(), alCat(xaGtypFmtEval(nth(2, f), subst, nil), ")"))))
		return xaGtrecFmtFields(
			alTail(fields),
			subst,
			func() any { if alEqual(acc, "") { return s }; return alCat(acc, alCat(" ", s)) }(),
		)
	}
}

// Surface spelling of a record term (`(record (:host str) (:port i64) &open)`).
func xaGtrecFmt(t0 any, subst any) any {
	fv := xaGtrecFlat(t0, subst)
	body := xaGtrecFmtFields(xaGtrecFFields(fv), subst, "")
	tail := func() any {
		if (!(xaGtrecFRow(fv) == nil)) {
			return alCat("&open ", xaGtrecRowName(xaGtrecFRow(fv)))
		} else if alTruthy(xaGtrecFOpen(fv)) {
			return "&open"
		} else {
			return ""
		}
	}()
	return alCat("(record", alCat(func() any { if alEqual(body, "") { return "" }; return alCat(" ", body) }(), alCat(func() any { if alEqual(tail, "") { return "" }; return alCat(" ", tail) }(), ")")))
}

// First field type mismatch between paired actual/expected field types, as a `record key :k expects ...` message.
func xaGtrecWhyPairs(as any, es any, subst any) any {
	if ((as == nil) || (es == nil)) {
		return nil
	} else if alTruthy(xaRecStrLt(alHead(alHead(as)), alHead(alHead(es)))) {
		return xaGtrecWhyPairs(alTail(as), es, subst)
	} else if alTruthy(xaRecStrLt(alHead(alHead(es)), alHead(alHead(as)))) {
		return xaGtrecWhyPairs(as, alTail(es), subst)
	} else if (alHead(xaGtypUnifyLoop([]any{alCons(nth(2, alHead(as)), nth(2, alHead(es)))}, subst)) == nil) {
		return alOr(
			xaGtrecWhy(nth(2, alHead(as)), nth(2, alHead(es)), subst),
			func() any {
				return alCat("record key ", alCat(alHead(alHead(es)), alCat(" expects ", alCat(xaGtypFmtEval(nth(2, alHead(es)), subst, nil), alCat(", got ", xaGtypFmtEval(nth(2, alHead(as)), subst, nil))))))
			},
		)
	} else {
		return xaGtrecWhyPairs(alTail(as), alTail(es), subst)
	}
}

// First required expected field missing from the actual, or an optional one an open actual cannot rule out.
func xaGtrecWhyMissing(missing any, aOpen any) any {
	if (missing == nil) {
		return nil
	} else if alTruthy(nth(1, alHead(missing))) {
		return alCat("record is missing required key ", alHead(alHead(missing)))
	} else if alTruthy(aOpen) {
		return alCat("open record may hold key ", alCat(alHead(alHead(missing)), " at another type"))
	} else {
		return xaGtrecWhyMissing(alTail(missing), aOpen)
	}
}

// First expected required key that is only optional in the actual.
func xaGtrecWhyOptreq(as any, es any) any {
	if ((as == nil) || (es == nil)) {
		return nil
	} else if alTruthy(xaRecStrLt(alHead(alHead(as)), alHead(alHead(es)))) {
		return xaGtrecWhyOptreq(alTail(as), es)
	} else if alTruthy(xaRecStrLt(alHead(alHead(es)), alHead(alHead(as)))) {
		return xaGtrecWhyOptreq(as, alTail(es))
	} else if (alTruthy(nth(1, alHead(es))) && (nth(1, alHead(as)) == nil)) {
		return alCat("optional record key ", alCat(alHead(alHead(as)), alCat(" cannot satisfy required key ", alHead(alHead(es)))))
	} else {
		return xaGtrecWhyOptreq(alTail(as), alTail(es))
	}
}

// Explanation of why actual record `fa` does not fit expected record `fe`, or nil.
func xaGtrecWhyRr(fa any, fe any, subst any) any {
	c := xaGtrecCmp(xaGtrecFFields(fa), xaGtrecFFields(fe), true, nil, nil, nil)
	aOpen := xaGtrecFOpen(fa)
	return alOr(
		xaGtrecWhyOptreq(xaGtrecFFields(fa), xaGtrecFFields(fe)),
		func() any {
			return alOr(
				xaGtrecWhyMissing(nth(3, c), aOpen),
				func() any {
					return alOr(
						func() any { if ((xaGtrecFOpen(fe) == nil) && pairp(nth(2, c))) { return alCat("closed record does not accept key ", alHead(alHead(nth(2, c)))) }; return nil }(),
						func() any {
							return alOr(
								func() any { if ((xaGtrecFOpen(fe) == nil) && alTruthy(aOpen)) { return alCat("open record ", alCat(xaGtrecFmt(xaGtrecOfFlat(fa), subst), " does not fit a closed record")) }; return nil }(),
								func() any {
									return alOr(
										func() any { if (pairp(xaGtrecFRow(fe)) && alEqual(alHead(xaGtrecFRow(fe)), "tp") && pairp(nth(2, c))) { return alCat("row ", alCat(xaGtrecRowName(xaGtrecFRow(fe)), alCat(" is rigid and absorbs no key; got ", alHead(alHead(nth(2, c)))))) }; return nil }(),
										func() any {
											return alOr(
												xaGtrecWhyNegExtra(nth(2, c), subst),
												func() any {
													return xaGtrecWhyPairs(xaGtrecFFields(fa), xaGtrecFFields(fe), subst)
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
}

// First extra actual field owing a negative effect claim, which an open expected record or row would forget.
func xaGtrecWhyNegExtra(extra any, subst any) any {
	if (extra == nil) {
		return nil
	} else if alTruthy(xaGtypEffClaimNegP(nth(2, alHead(extra)), subst)) {
		return alCat("record key ", alCat(alHead(alHead(extra)), " carries a negative effect claim and cannot be forgotten by an open record or row"))
	} else {
		return xaGtrecWhyNegExtra(alTail(extra), subst)
	}
}

// Explanation of a record-related mismatch between an actual and an expected type (or nil when neither side is a
// record): missing / extra / optional keys, wrong field types, and maps that prove no record key.
func xaGtrecWhy(ta any, te any, subst any) any {
	a := xaGtypDeref(ta, subst)
	e := xaGtypDeref(te, subst)
	if (pairp(e) && alEqual(alHead(e), "?") && alTruthy(xaGtrecTermP(xaGtypDeref(nth(1, e), subst)))) {
		return xaGtrecWhy(a, nth(1, e), subst)
	} else if (alTruthy(xaGtrecTermP(a)) && alTruthy(xaGtrecTermP(e))) {
		return xaGtrecWhyRr(xaGtrecFlat(a, subst), xaGtrecFlat(e, subst), subst)
	} else if (alTruthy(xaGtrecTermP(e)) &&
		pairp(a) &&
		(alEqual(alHead(a), "g") || alEqual(alHead(a), "m")) &&
		alEqual(nth(1, a), "map")) {
		return alCat(xaGtypFmtEval(a, subst, nil), alCat(" does not prove the keys of ", xaGtrecFmt(e, subst)))
	} else if (alTruthy(xaGtrecTermP(a)) &&
		alTruthy(xaGtrecNegClaimP(xaGtrecFFields(xaGtrecFlat(a, subst)), subst))) {
		return alCat("record ", alCat(xaGtrecFmt(a, subst), " carries a negative effect claim and cannot widen to a map"))
	} else {
		return nil
	}
}

// Raises the precise record mismatch message for an actual/expected pair when one applies (prefixed by the
// checker's usual `Type error in <fn>:`), else returns nil so the caller raises its generic mismatch.
func xaGtrecRaiseWhy(state any, ta any, te any, subst any) any {
	w := xaGtrecWhy(ta, te, subst)
	if (w == nil) {
		return nil
	} else {
		return xaGtrecErr(state, w)
	}
}

// Rebinds local `vnm` to its `has`-narrowed record type in `env` (unchanged when nothing narrows).
func xaGtrecNarrowHasEnv(vnm any, k any, env any, dyn any) any {
	hit := xaAvlGet(vnm, alHead(env))
	if (hit == nil) {
		return env
	} else {
		nt := xaGtrecNarrowHas(alTail(hit), k, alHead(dyn))
		if (nt == nil) {
			return env
		} else {
			return xaGtypEnvPut(vnm, nt, env)
		}
	}
}

// True when `fs` does not statically rule out a tag-5 PTW packed-vector / strbuf container.
// local
func xaAirPtwParamFactsOkP(fs any) any {
	if (fs == nil) {
		return true
	} else {
		f := alHead(fs)
		if (alEqual(alStr(f), "fix") || alEqual(alStr(f), "non-ptr")) {
			return nil
		} else if (pairp(f) && alEqual(alStr(alHead(f)), "tag") && pairp(alTail(f)) && (!(nth(1, f) == 5))) {
			return nil
		} else if (pairp(f) && alEqual(alStr(alHead(f)), "kind") && pairp(alTail(f))) {
			k := alStr(nth(1, f))
			if (alEqual(k, "f64-vec") ||
				alEqual(k, "f32-vec") ||
				alEqual(k, "i64-vec") ||
				alEqual(k, "i32-vec") ||
				alEqual(k, "u8-vec") ||
				alEqual(k, "strbuf")) {
				return xaAirPtwParamFactsOkP(alTail(fs))
			} else {
				return nil
			}
		} else {
			return xaAirPtwParamFactsOkP(alTail(fs))
		}
	}
}

// True when fact list `fs` carries an explicit packed-vector `(kind ...)` fact.
// local
func xaAirPtwParamHasPvecKindP(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) && alEqual(alStr(alHead(alHead(fs))), "kind") && pairp(alTail(alHead(fs)))) {
		k := alStr(nth(1, alHead(fs)))
		return (alEqual(k, "f64-vec") ||
			alEqual(k, "f32-vec") ||
			alEqual(k, "i64-vec") ||
			alEqual(k, "i32-vec") ||
			alEqual(k, "u8-vec") ||
			alEqual(k, "strbuf"))
	} else {
		return xaAirPtwParamHasPvecKindP(alTail(fs))
	}
}

// Partition eligible `val` params into `(kind-annotated-rev . unannotated-rev)` in parameter order.
// local
func xaAirPtwPickPart(params any, idx int64, kacc any, uacc any) any {
	if (params == nil) {
		return alCons(reverse(kacc), reverse(uacc))
	} else {
		p := alHead(params)
		fs := xaAirVParamFacts(p)
		ok := alAnd(
			alEqual(alStr(xaAirVParamType(p)), "val"),
			func() any {
				return xaAirPtwParamFactsOkP(fs)
			},
		)
		if (!alTruthy(ok)) {
			return xaAirPtwPickPart(alTail(params), alWrap((idx + 1)), kacc, uacc)
		} else {
			ent := alCons(idx, xaAirVParamName(p))
			if alTruthy(xaAirPtwParamHasPvecKindP(fs)) {
				return xaAirPtwPickPart(alTail(params), alWrap((idx + 1)), alCons(ent, kacc), uacc)
			} else {
				return xaAirPtwPickPart(alTail(params), alWrap((idx + 1)), kacc, alCons(ent, uacc))
			}
		}
	}
}

// Merge two ascending-by-index param lists `a` and `b` in ascending parameter-index order.
// local
func xaAirPtwPickMerge(a any, b any, acc any) any {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else if (alHead(alHead(a)) < alHead(alHead(b))) {
		return xaAirPtwPickMerge(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaAirPtwPickMerge(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Multi-param PTW param picker: prioritizes explicit packed-vector `(kind ...)` params over unannotated `val` params
// (such as `bool`) before applying `limit`, keeping the selected list in ascending parameter-index order.
func xaAirPtwPickParams(params any, idx any, limit any, acc any) any {
	_ = acc
	pr := xaAirPtwPickPart(params, idx, nil, nil)
	ks := xaAirPtwTakeN(alHead(pr), limit, nil)
	rem := alWrap((limit - xaListLen(ks)))
	us := func() any { if (rem > 0) { return xaAirPtwTakeN(alTail(pr), rem, nil) }; return nil }()
	return xaAirPtwPickMerge(ks, us, nil)
}

// Extract kind symbol and object-provenance root from a PTW state entry `(kind . root)` (or nil).
func xaAirPtwVk(v any) any {
	if pairp(v) {
		return alHead(v)
	} else {
		return v
	}
}

func xaAirPtwVroot(v any) any {
	if pairp(v) {
		return alTail(v)
	} else {
		return nil
	}
}

// Lattice meet of two PTW entries `(kind . root)`: keeps kind when equal, and keeps root only when equal & non-nil.
func xaAirPtwMeetVal(v1 any, v2 any) any {
	k1 := xaAirPtwVk(v1)
	k2 := xaAirPtwVk(v2)
	if ((k1 == nil) || (!(alEq(k1, k2)))) {
		return nil
	} else {
		r1 := xaAirPtwVroot(v1)
		r2 := xaAirPtwVroot(v2)
		return alCons(k1, func() any { if ((!(r1 == nil)) && alEqual(r1, r2)) { return r1 }; return nil }())
	}
}

// Resolve the required PTW kind symbol for param index `pidx` from either a single kind symbol or a `pidx -> kind` map.
func xaAirPtwParamKind(sk any, pidx any) any {
	if (sk == nil) {
		return nil
	} else if (symbolp(sk) && alTruthy(xaAirPtwKindOkP(sk))) {
		return sk
	} else if mapp(sk) {
		return alGet(sk, pidx)
	} else {
		return nil
	}
}

// Seed entry PTW state `pnm -> (kind . pnm)` for each `(pidx . pnm)` in `plist` using per-param kind `sk`.
func xaAirPtwSeedEst(plist any, sk any, acc any) any {
	if (plist == nil) {
		return acc
	} else {
		p := alHead(plist)
		pk := xaAirPtwParamKind(sk, alHead(p))
		return xaAirPtwSeedEst(
			alTail(plist),
			sk,
			func() any { if (pk == nil) { return acc }; return alPut(acc, alTail(p), alCons(pk, alTail(p))) }(),
		)
	}
}

// local
func xaAirPtwLocalXfer(insts any, i any, n any, st any) any {
	if (i >= n) {
		return st
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		dst := xaAirPwfDst(ins)
		if (alEqual(op, "l.copy") || alEqual(op, "h.refine")) {
			v := func() any { if pairp(args) { return xaAirPwfVar(alHead(args)) }; return nil }()
			vk := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			st1 := func() any {
				if (dst == nil) {
					return st
				} else if (vk == nil) {
					return xaAirPwfKill(st, dst)
				} else {
					return alPut(st, dst, vk)
				}
			}()
			return xaAirPtwLocalXfer(insts, alWrap((i + 1)), n, st1)
		} else if (alEqual(op, "l.select") && (xaListLen(args) == 3) && (!(dst == nil))) {
			va := xaAirPwfVar(nth(1, args))
			vb := xaAirPwfVar(nth(2, args))
			mv := func() any { if ((va == nil) || (vb == nil)) { return nil }; return xaAirPtwMeetVal(alGet(st, va), alGet(st, vb)) }()
			st1 := func() any { if (mv == nil) { return xaAirPwfKill(st, dst) }; return alPut(st, dst, mv) }()
			return xaAirPtwLocalXfer(insts, alWrap((i + 1)), n, st1)
		} else if (alEqual(op, "call.rt") && alTruthy(xaAirPtwFbipRtP(xaAirVCalleeName(args)))) {
			fk := xaAirPwfRtKind(xaAirVCalleeName(args))
			v := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirPwfVar(nth(1, args)) }; return nil }()
			ve := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			st1 := func() any { if ((!(v == nil)) && alEq(xaAirPtwVk(ve), fk) && (!(dst == nil))) { return alPut(st, dst, ve) }; return xaAirPtwKillDsts(xaAirInstDsts(ins), st) }()
			return xaAirPtwLocalXfer(insts, alWrap((i + 1)), n, st1)
		} else {
			return xaAirPtwLocalXfer(insts, alWrap((i + 1)), n, xaAirPtwKillDsts(xaAirInstDsts(ins), st))
		}
	}
}

// local
func xaAirPtwLocalPass(rpo any, blocks any, preds any, deadf any, exits any, entrySt any, strictP any) any {
	if (rpo == nil) {
		return exits
	} else {
		b := alHead(rpo)
		if alHas(deadf, b) {
			return xaAirPtwLocalPass(alTail(rpo), blocks, preds, deadf, exits, entrySt, strictP)
		} else {
			blk := alVecRef(blocks, b)
			es := alGet(preds, b)
			bps := xaAirBlkParams(blk)
			st0 := func() any {
				if ((b == 0) && (es == nil)) {
					return entrySt
				} else if (b == 0) {
					return alTail(xaAirPtwJoinEdges(es, exits, bps, entrySt, map[any]any{}, nil, strictP, deadf))
				} else {
					jr := xaAirPtwJoinEdges(es, exits, bps, map[any]any{}, map[any]any{}, true, strictP, deadf)
					return xaAirR2mMergeMap(mapKeys(alTail(jr)), alTail(jr), xaAirPtwKillParams(bps, alHead(jr)))
				}
			}()
			insts := xaAirBlkInsts(blk)
			st1 := xaAirPtwLocalXfer(insts, 0, xaAirVNinsts(insts), st0)
			return xaAirPtwLocalPass(alTail(rpo), blocks, preds, deadf, alPut(exits, b, st1), entrySt, strictP)
		}
	}
}

// local
func xaAirPtwLocalFp(rpo any, blocks any, preds any, deadf any, est any, exits any, prev any, rounds any) any {
	if (rounds <= 0) {
		return nil
	} else {
		nex := xaAirPtwLocalPass(rpo, blocks, preds, deadf, exits, est, (!(prev == nil)))
		if ((!(prev == nil)) && alEqual(nex, prev)) {
			return nex
		} else {
			return xaAirPtwLocalFp(rpo, blocks, preds, deadf, est, nex, nex, alWrap((rounds - 1)))
		}
	}
}

func xaAirPtwLocalSitesOkP(rpo any, blocks any, preds any, deadf any, sites any, plist any, sk any) any {
	est := xaAirPtwSeedEst(plist, sk, map[any]any{})
	ex := xaAirPtwLocalFp(rpo, blocks, preds, deadf, est, map[any]any{}, nil, 8)
	return alAnd((!(ex == nil)), func() any { return xaAirPtwSitesOkP(sites, ex) })
}

// Append pairwise pointer-disjointness checks `v-vb != ptw_vb[_j]` for all `0 <= j < k`; returns `(final-cond . rev-insts)`.
// local
func xaAirPtwWrapDisjIns(vVb any, curC any, ks any, k int64, j int64, acc any) any {
	if (j >= k) {
		return alCons(curC, reverse(acc))
	} else {
		js := func() any { if (j == 0) { return "" }; return alCat("_", alStr(j)) }()
		vj := alCat("ptw_vb", js)
		vDx := alCat("ptw_dx", alCat(ks, js))
		vDs := alCat("ptw_ds", alCat(ks, js))
		vTd := alCat("ptw_td", alCat(ks, js))
		i0 := xaAirMkInst(
			[]any{[]any{vDx, "i64"}},
			"l.xor",
			[]any{[]any{alSym("var"), vVb}, []any{alSym("var"), vj}},
			nil,
			nil,
			nil,
		)
		i1 := xaAirMkInst(
			[]any{[]any{vDs, "i64"}},
			"l.select",
			[]any{[]any{alSym("var"), curC}, []any{alSym("var"), vDx}, []any{alSym("imm-i"), 0}},
			nil,
			nil,
			nil,
		)
		i2 := xaAirMkInst(
			[]any{[]any{vTd, "b1"}},
			"l.ne",
			[]any{[]any{alSym("var"), vDs}, []any{alSym("imm-i"), 0}},
			nil,
			nil,
			nil,
		)
		return xaAirPtwWrapDisjIns(vVb, vTd, ks, k, alWrap((j + 1)), alCons(i2, alCons(i1, alCons(i0, acc))))
	}
}

// Emit chained `(tag==5, pairwise disjoint, subtag==sub_k, rt_w1d_vec_writable)` guard blocks for each `(pidx . _)` in `plist`.
func xaAirPtwWrapChecks(plist any, k any, bid any, wvs any, sk any, fbref any, acc any) any {
	if (plist == nil) {
		return reverse(acc)
	} else {
		pidx := alHead(alHead(plist))
		sub := xaAirPwfSubtag(xaAirPtwParamKind(sk, pidx))
		vp := nth(pidx, wvs)
		ks := func() any { if (k == 0) { return "" }; return alCat("_", alStr(k)) }()
		nxt := func() any { if (alTail(plist) == nil) { return "ptw_go" }; return alCat("ptw_tg_", alStr(alWrap((k + 1)))) }()
		vVb := alCat("ptw_vb", ks)
		vT := alCat("ptw_t", ks)
		vTc := alCat("ptw_tc", ks)
		vH := alCat("ptw_h", ks)
		vSt := alCat("ptw_st", ks)
		vHc := alCat("ptw_hc", ks)
		vOb := alCat("ptw_ob", ks)
		vOw := alCat("ptw_ow", ks)
		vOc := alCat("ptw_oc", ks)
		tgBase := []any{
			xaAirMkInst([]any{[]any{vVb, "i64"}}, "l.val.bits", []any{vp}, nil, nil, nil),
			xaAirMkInst(
				[]any{[]any{vT, "i64"}},
				"l.and",
				[]any{[]any{alSym("var"), vVb}, []any{alSym("imm-i"), 7}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{vTc, "b1"}},
				"l.eq",
				[]any{[]any{alSym("var"), vT}, []any{alSym("imm-i"), 5}},
				nil,
				nil,
				nil,
			),
		}
		dj := func() any { if (k == 0) { return alCons(vTc, nil) }; return xaAirPtwWrapDisjIns(vVb, vTc, ks, k, 0, nil) }()
		tgIns := func() any { if (k == 0) { return tgBase }; return xaAppendFast(tgBase, alTail(dj)) }()
		tgC := alHead(dj)
		bTg := xaAirMkBlk(
			bid,
			alCat("ptw_tg", ks),
			nil,
			xaAirListToVec(tgIns),
			xaAirMkTerm(
				"br",
				[]any{[]any{alSym("var"), tgC}, []any{alSym("blk-ref"), alCat("ptw_hd", ks), nil}, fbref},
				nil,
				nil,
			),
			nil,
		)
		bHd := xaAirMkBlk(
			alWrap((bid + 1)),
			alCat("ptw_hd", ks),
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{vH, "i64"}},
						"l.load",
						[]any{[]any{alSym("imm-type"), "i64"}, vp, []any{alSym("imm-i"), -5}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vSt, "i64"}},
						"l.and",
						[]any{[]any{alSym("var"), vH}, []any{alSym("imm-i"), 248}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vHc, "b1"}},
						"l.eq",
						[]any{[]any{alSym("var"), vSt}, []any{alSym("imm-i"), sub}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{[]any{alSym("var"), vHc}, []any{alSym("blk-ref"), alCat("ptw_ow", ks), nil}, fbref},
				nil,
				nil,
			),
			nil,
		)
		bOw := xaAirMkBlk(
			alWrap((bid + 2)),
			alCat("ptw_ow", ks),
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{vOb, "i64"}},
						"l.sub",
						[]any{[]any{alSym("var"), vVb}, []any{alSym("imm-i"), 5}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vOw, "i64"}},
						"call.rt",
						[]any{[]any{alSym("imm-sym"), "rt_w1d_vec_writable"}, []any{alSym("var"), vOb}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vOc, "b1"}},
						"l.ne",
						[]any{[]any{alSym("var"), vOw}, []any{alSym("imm-i"), 0}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{[]any{alSym("var"), vOc}, []any{alSym("blk-ref"), nxt, nil}, fbref},
				nil,
				nil,
			),
			nil,
		)
		return xaAirPtwWrapChecks(
			alTail(plist),
			alWrap((k + 1)),
			alWrap((bid + 3)),
			wvs,
			sk,
			fbref,
			alCons(bOw, alCons(bHd, alCons(bTg, acc))),
		)
	}
}

// True when any callee in `cs` is an external tailcall or reaches a candidate already in `ext-tc`.
// local
func xaAirPtwHasExtTcP(cs any, cands any, roFns any, extTc any) any {
	if (cs == nil) {
		return nil
	} else {
		c := alHead(cs)
		tag := alHead(c)
		cn := alHead(alTail(c))
		if (alHas(extTc, cn) || (alEq(tag, alSym("tc")) && (!(alHas(cands, cn))) && (!(alHas(roFns, cn))))) {
			return true
		} else {
			return xaAirPtwHasExtTcP(alTail(cs), cands, roFns, extTc)
		}
	}
}

// One fixpoint pass marking candidates in `ks` that can exit via an external `tailcall`.
// local
func xaAirPtwExtTcStep(ks any, cands any, roFns any, extTc any, chg any) any {
	if (ks == nil) {
		return alCons(extTc, chg)
	} else {
		nm := alHead(ks)
		if alHas(extTc, nm) {
			return xaAirPtwExtTcStep(alTail(ks), cands, roFns, extTc, chg)
		} else {
			r := alGet(cands, nm)
			if alTruthy(xaAirPtwHasExtTcP(alVecRef(r, 5), cands, roFns, extTc)) {
				return xaAirPtwExtTcStep(alTail(ks), cands, roFns, alPut(extTc, nm, true), true)
			} else {
				return xaAirPtwExtTcStep(alTail(ks), cands, roFns, extTc, chg)
			}
		}
	}
}

// Compute the closed set of candidates in `cands` that may transitively exit via an external `tailcall` (fails closed).
func xaAirPtwExtTcSet(cands any, roFns any, extTc any, rounds any) any {
	if (rounds <= 0) {
		return cands
	} else {
		pr := xaAirPtwExtTcStep(mapKeys(cands), cands, roFns, extTc, nil)
		if alTruthy(alTail(pr)) {
			return xaAirPtwExtTcSet(cands, roFns, alHead(pr), alWrap((rounds - 1)))
		} else {
			return alHead(pr)
		}
	}
}

// Collect all parameter and instruction destination names in `blocks` into map `taken` for fresh SSA naming.
// local
func xaAirBrsTakenInsts(insts any, i int64, n int64, taken any) any {
	if (i >= n) {
		return taken
	} else {
		ds := xaAirInstDsts(xaAirVInstAt(insts, i))
		return xaAirBrsTakenInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if pairp(ds) { return xaAirPwfGcDefDsts(ds, taken) }; return taken }(),
		)
	}
}

// Collect all block parameter and instruction destination names across `blocks[i..nb-1]`.
// local
func xaAirBrsTakenBlks(blocks any, i int64, nb int64, taken any) any {
	if (i >= nb) {
		return taken
	} else {
		blk := alVecRef(blocks, i)
		t1 := xaAirPwfGcDefDsts(xaAirBlkParams(blk), taken)
		insts := xaAirBlkInsts(blk)
		return xaAirBrsTakenBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			xaAirBrsTakenInsts(insts, 0, xaAirVNinsts(insts), t1),
		)
	}
}

// Build a map from block name to block vector for `blocks[i..nb-1]`.
// local
func xaAirBrsBlkMap(blocks any, i int64, nb int64, m any) any {
	if (i >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, i)
		return xaAirBrsBlkMap(blocks, alWrap((i + 1)), nb, alPut(m, xaAirBlkName(blk), blk))
	}
}

// Pick a fresh SSA name `brc_<k>` not in `taken`: returns `(name k1 taken1)`.
// local
func xaAirBrsFresh(k int64, taken any) any {
	nm := alCat("brc_", alStr(k))
	if alHas(taken, nm) {
		return xaAirBrsFresh(alWrap((k + 1)), taken)
	} else {
		return []any{nm, alWrap((k + 1)), alPut(taken, nm, true)}
	}
}

// True when `op` is a valid typed operand for an `l.select` arm of type `ty` (`val` or `i64`).
// local
func xaAirBrsArmOkP(op any, ty any) any {
	tag := xaAirVOpTag(op)
	if alEq(tag, alSym("var")) {
		return true
	} else if alEqual(ty, "i64") {
		return alEq(tag, alSym("imm-i"))
	} else if alEqual(ty, "val") {
		return (alEq(tag, alSym("imm-nil")) || alEq(tag, alSym("imm-t")))
	} else {
		return nil
	}
}

// True when `ins` is a pure zero-effect scalar `h.const` (`(i N)`, `nil`, or `t`) safe to hoist into a dominating `br`.
// local
func xaAirBrsSimpleConstP(ins any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	dsts := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	return alAnd(
		alEqual(op, "h.const"),
		func() any {
			return alAnd(
				(xaAirInstAttrs(ins) == nil),
				func() any {
					return alAnd(
						pairp(dsts),
						func() any {
							return alAnd(
								(alTail(dsts) == nil),
								func() any {
									return alAnd(
										pairp(args),
										func() any {
											return alAnd(
												(alTail(args) == nil),
												func() any {
													return func() any {
														tag := xaAirVOpTag(alHead(args))
														return (alEq(tag, alSym("imm-i")) || alEq(tag, alSym("imm-nil")) || alEq(tag, alSym("imm-t")))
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
}

// Replace occurrences of `(var old-nm)` with `(var new-nm)` across jump argument list `args`.
// local
func xaAirBrsSubstArgs(args any, oldNm any, newNm any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		return xaAirBrsSubstArgs(
			alTail(args),
			oldNm,
			newNm,
			alCons(func() any { if (alTruthy(xaAirOptLicmVarP(a)) && alEqual(xaAirVOpArg1(a), oldNm)) { return []any{alSym("var"), newNm} }; return a }(), acc),
		)
	}
}

// Count occurrences of `(var nm)` inside operand list `ops` (Stage-0 tail-only worklist).
// local
func xaAirBrsCountInOps(ops any, nm any, acc int64) int64 {
	if (ops == nil) {
		return acc
	} else {
		a := alHead(ops)
		t0 := xaAirVOpTag(a)
		if (alEq(t0, alSym("var")) && alEqual(xaAirVOpArg1(a), nm)) {
			return xaAirBrsCountInOps(alTail(ops), nm, alWrap((acc + 1)))
		} else if alEq(t0, alSym("blk-ref")) {
			return xaAirBrsCountInOps(xaAppendFast(nth(2, a), alTail(ops)), nm, acc)
		} else if alEq(t0, alSym("sw-arm")) {
			return xaAirBrsCountInOps(alCons(nth(2, a), alTail(ops)), nm, acc)
		} else {
			return xaAirBrsCountInOps(alTail(ops), nm, acc)
		}
	}
}

// Accumulate SSA variable uses across instructions `insts[i..n-1]`.
// local
func xaAirBrsAddUsesInsts(insts any, i int64, n int64, usesM any) any {
	if (i >= n) {
		return usesM
	} else {
		return xaAirBrsAddUsesInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaAirR2u64UcntOps(xaAirInstArgs(xaAirVInstAt(insts, i)), usesM),
		)
	}
}

// Build a function-wide map from SSA variable name to total use count across `blocks[i..nb-1]`.
// local
func xaAirBrsCountUsesBlks(blocks any, i int64, nb int64, usesM any) any {
	if (i >= nb) {
		return usesM
	} else {
		blk := alVecRef(blocks, i)
		insts := xaAirBlkInsts(blk)
		u1 := xaAirBrsAddUsesInsts(insts, 0, xaAirVNinsts(insts), usesM)
		tm := xaAirBlkTerm(blk)
		return xaAirBrsCountUsesBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			func() any { if (tm == nil) { return u1 }; return xaAirR2u64UcntOps(xaAirTermArgs(tm), u1) }(),
		)
	}
}

// Resolve branch target `bref` through at most one 0-param non-handler empty or 1-const `(jump J ...)` block,
// refusing to bypass any 1-const block whose defined SSA value is referenced outside its own jump args.
// Returns `(target-name hoisted-insts jump-args k1 taken1)`.
// local
func xaAirBrsResolveArm(bref any, blkName any, bmap any, usesM any, k int64, taken any) any {
	tgt := nth(1, bref)
	args := nth(2, bref)
	b := func() any { if ((args == nil) && (!(alEqual(tgt, blkName)))) { return alGet(bmap, tgt) }; return nil }()
	tm := func() any { if (b == nil) { return nil }; return xaAirBlkTerm(b) }()
	tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if ((!(b == nil)) &&
		(xaAirBlkParams(b) == nil) &&
		(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(b), "handler")))) &&
		(!(tm == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "jump") &&
		pairp(tas) &&
		(alTail(tas) == nil) &&
		pairp(alHead(tas)) &&
		alEq(alHead(alHead(tas)), alSym("blk-ref")) &&
		(!(alEqual(nth(1, alHead(tas)), tgt))) &&
		(!(alEqual(nth(1, alHead(tas)), blkName)))) {
		jref := alHead(tas)
		jnm := nth(1, jref)
		jargs := nth(2, jref)
		insts := xaAirBlkInsts(b)
		ni := xaAirVNinsts(insts)
		if (ni == 0) {
			return []any{jnm, nil, jargs, k, taken}
		} else if ((ni == 1) && alTruthy(xaAirBrsSimpleConstP(xaAirVInstAt(insts, 0)))) {
			ins0 := xaAirVInstAt(insts, 0)
			d0 := alHead(xaAirInstDsts(ins0))
			oldNm := xaAirVDstName(d0)
			totU := func() any {
				u := alGet(usesM, oldNm)
				if (u == nil) {
					return 0
				} else {
					return u
				}
			}()
			jU := xaAirBrsCountInOps(jargs, oldNm, 0)
			if (!(totU == jU)) {
				return []any{tgt, nil, args, k, taken}
			} else {
				fr := xaAirBrsFresh(k, taken)
				nm := nth(0, fr)
				cins := xaAirMkInst(
					[]any{alCons(nm, alTail(d0))},
					"h.const",
					xaAirInstArgs(ins0),
					xaAirInstFacts(ins0),
					xaAirInstSrc(ins0),
					nil,
				)
				nargs := xaAirBrsSubstArgs(jargs, oldNm, nm, nil)
				return []any{jnm, []any{cins}, nargs, nth(1, fr), nth(2, fr)}
			}
		} else {
			return []any{tgt, nil, args, k, taken}
		}
	} else {
		return []any{tgt, nil, args, k, taken}
	}
}

// True when `fs` is a single `fix` fact list (`'(fix)` or `'("fix")`).
// local
func xaAirBrsFixOnlyP(fs any) any {
	return (pairp(fs) && (alTail(fs) == nil) && alEqual(alStr(alHead(fs)), "fix"))
}

// True when `op` is a `var` in `fix-m` (freshly hoisted `h.const (i N)` with `fix` fact).
// local
func xaAirBrsIsFixOpP(op any, fixM any) any {
	return alAnd(xaAirOptLicmVarP(op), func() any { return alHas(fixM, xaAirVOpArg1(op)) })
}

// Record hoisted `(h.const (i N))` var names into `fix-m` so `l.select` safely preserves `(facts fix)`.
// local
func xaAirBrsMarkFix(cinsts any, fixM any) any {
	if (cinsts == nil) {
		return fixM
	} else {
		ins := alHead(cinsts)
		a0 := alHead(xaAirInstArgs(ins))
		nm := xaAirVDstName(alHead(xaAirInstDsts(ins)))
		return xaAirBrsMarkFix(
			alTail(cinsts),
			func() any { if (alEq(xaAirVOpTag(a0), alSym("imm-i")) && alTruthy(xaAirVHasFactP(xaAirInstFacts(ins), "fix"))) { return alPut(fixM, nm, true) }; return fixM }(),
		)
	}
}

// Match `(tps, targs, fargs)` of a same-target `br cond (T targs) (T fargs)` into `(sels rargs k taken)` or nil.
// local
func xaAirBrsMatch(condOp any, tps any, targs any, fargs any, ndiff int64, k int64, taken any, fixM any, sels any, rargs any) any {
	if ((tps == nil) && (targs == nil) && (fargs == nil)) {
		return []any{reverse(sels), reverse(rargs), k, taken}
	} else if ((tps == nil) || (targs == nil) || (fargs == nil)) {
		return nil
	} else if alEqual(alHead(targs), alHead(fargs)) {
		return xaAirBrsMatch(
			condOp,
			alTail(tps),
			alTail(targs),
			alTail(fargs),
			ndiff,
			k,
			taken,
			fixM,
			sels,
			alCons(alHead(targs), rargs),
		)
	} else if (ndiff >= 2) {
		return nil
	} else {
		p := alHead(tps)
		ty := xaAirOptLicmOpstr(nth(1, p))
		pfs := func() any { if (xaListLen(p) >= 3) { return nth(2, p) }; return nil }()
		ta := alHead(targs)
		fa := alHead(fargs)
		bothFix := alAnd(
			alEqual(ty, "val"),
			func() any {
				return alAnd(xaAirBrsIsFixOpP(ta, fixM), func() any { return xaAirBrsIsFixOpP(fa, fixM) })
			},
		)
		factsOk := alOr(
			(pfs == nil),
			func() any {
				return alAnd(bothFix, func() any { return xaAirBrsFixOnlyP(pfs) })
			},
		)
		if (alTruthy(factsOk) &&
			(alEqual(ty, "val") || alEqual(ty, "i64")) &&
			alTruthy(xaAirBrsArmOkP(ta, ty)) &&
			alTruthy(xaAirBrsArmOkP(fa, ty))) {
			fr := xaAirBrsFresh(k, taken)
			nm := nth(0, fr)
			sfs := func() any { if alTruthy(bothFix) { return []any{"fix"} }; return nil }()
			ins := xaAirMkInst([]any{[]any{nm, ty}}, "l.select", []any{condOp, ta, fa}, sfs, nil, nil)
			return xaAirBrsMatch(
				condOp,
				alTail(tps),
				alTail(targs),
				alTail(fargs),
				alWrap((ndiff + 1)),
				nth(1, fr),
				nth(2, fr),
				fixM,
				alCons(ins, sels),
				alCons([]any{alSym("var"), nm}, rargs),
			)
		} else {
			return nil
		}
	}
}

// Append a small list of `h.const`/`l.select` instructions onto `insts` (vector).
// local
func xaAirBrsAppendInsts(insts any, extra any) any {
	if (extra == nil) {
		return insts
	} else {
		n := xaAirVNinsts(insts)
		lst := xaAirBrsInstsToList(insts, 0, n, nil)
		return xaAirListToVec(xaAppendFast(lst, extra))
	}
}

// Convert instruction vector `insts[i..n-1]` into a list.
// local
func xaAirBrsInstsToList(insts any, i int64, n int64, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirBrsInstsToList(insts, alWrap((i + 1)), n, alCons(xaAirVInstAt(insts, i), acc))
	}
}

// Rewrite same-target and 1-const-diamond `(br c T E)` blocks in `blocks[i..nb-1]` to `l.select` + `(jump (J r...))`.
// Same-target `(br c T T)` folds directly to `T` without bypassing `T` (preserving SSA defs inside `T`).
// local
func xaAirBrsRewriteBlks(blocks any, i int64, nb int64, bmap any, usesM any, k int64, taken any, acc any, changed any) any {
	if (i >= nb) {
		return alCons(changed, xaAirListToVec(reverse(acc)))
	} else {
		blk := alVecRef(blocks, i)
		bnm := xaAirBlkName(blk)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		isBr := alAnd(
			(!(term == nil)),
			func() any {
				return alAnd(
					alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br"),
					func() any {
						return alAnd(
							(xaListLen(targs) == 3),
							func() any {
								return alAnd(
									xaAirOptLicmVarP(nth(0, targs)),
									func() any {
										return (pairp(nth(1, targs)) &&
											alEq(alHead(nth(1, targs)), alSym("blk-ref")) &&
											pairp(nth(2, targs)) &&
											alEq(alHead(nth(2, targs)), alSym("blk-ref")))
									},
								)
							},
						)
					},
				)
			},
		)
		rawSame := alAnd(isBr, func() any { return alEqual(nth(1, nth(1, targs)), nth(1, nth(2, targs))) })
		r1 := func() any {
			if (!alTruthy(isBr)) {
				return nil
			} else if alTruthy(rawSame) {
				return []any{nth(1, nth(1, targs)), nil, nth(2, nth(1, targs)), k, taken}
			} else {
				return xaAirBrsResolveArm(nth(1, targs), bnm, bmap, usesM, k, taken)
			}
		}()
		r2 := func() any {
			if (!alTruthy(isBr)) {
				return nil
			} else if alTruthy(rawSame) {
				return []any{nth(1, nth(2, targs)), nil, nth(2, nth(2, targs)), k, taken}
			} else {
				return xaAirBrsResolveArm(nth(2, targs), bnm, bmap, usesM, nth(3, r1), nth(4, r1))
			}
		}()
		sameJ := alAnd(
			isBr,
			func() any {
				return (alEqual(nth(0, r1), nth(0, r2)) && (!(alEqual(nth(0, r1), bnm))))
			},
		)
		tblk := func() any { if alTruthy(sameJ) { return alGet(bmap, nth(0, r1)) }; return nil }()
		tblkOk := ((!(tblk == nil)) && (!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(tblk), "handler")))))
		fixM := func() any { if (!alTruthy(tblkOk)) { return map[any]any{} }; return xaAirBrsMarkFix(nth(1, r2), xaAirBrsMarkFix(nth(1, r1), map[any]any{})) }()
		m := func() any {
			if (!alTruthy(tblkOk)) {
				return nil
			} else {
				return xaAirBrsMatch(
					nth(0, targs),
					xaAirBlkParams(tblk),
					nth(2, r1),
					nth(2, r2),
					0,
					nth(3, r2),
					nth(4, r2),
					fixM,
					nil,
					nil,
				)
			}
		}()
		if (m == nil) {
			return xaAirBrsRewriteBlks(
				blocks,
				alWrap((i + 1)),
				nb,
				bmap,
				usesM,
				k,
				taken,
				alCons(blk, acc),
				changed,
			)
		} else {
			extra := xaAppendFast(nth(1, r1), xaAppendFast(nth(1, r2), nth(0, m)))
			ninsts := xaAirBrsAppendInsts(xaAirBlkInsts(blk), extra)
			nterm := xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), nth(0, r1), nth(1, m)}},
				xaAirTermSrc(term),
				nil,
			)
			nblk := xaAirMkBlk(xaAirBlkId(blk), bnm, xaAirBlkParams(blk), ninsts, nterm, xaAirBlkAttrs(blk))
			return xaAirBrsRewriteBlks(
				blocks,
				alWrap((i + 1)),
				nb,
				bmap,
				usesM,
				nth(2, m),
				nth(3, m),
				alCons(nblk, acc),
				true,
			)
		}
	}
}

// Fast O(nb) zero-allocation pre-check: true iff `blocks[i..nb-1]` contains at least one `br` terminator.
// local
func xaAirBrsHasBrP(blocks any, i int64, nb int64) bool {
	if (i >= nb) {
		return nil
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, i))
		if ((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")) {
			return true
		} else {
			return xaAirBrsHasBrP(blocks, alWrap((i + 1)), nb)
		}
	}
}

// Bounded fixpoint driver collapsing cascading same-target and 1-const-diamond branches to `l.select` + `jump`.
// local
func xaAirOptBrSelectLoop(fn any, rem int64, anyChg any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((rem <= 0) || (nb < 2) || (!(alTruthy(xaAirBrsHasBrP(blocks, 0, nb))))) {
		return alCons(anyChg, fn)
	} else {
		bmap := xaAirBrsBlkMap(blocks, 0, nb, map[any]any{})
		usesM := xaAirBrsCountUsesBlks(blocks, 0, nb, map[any]any{})
		taken := xaAirBrsTakenBlks(blocks, 0, nb, xaAirPwfGcDefDsts(xaAirFnParams(fn), map[any]any{}))
		res := xaAirBrsRewriteBlks(blocks, 0, nb, bmap, usesM, 0, taken, nil, nil)
		if alTruthy(alHead(res)) {
			return xaAirOptBrSelectLoop(
				xaAirOptLCfgDce(xaAirOptRebuildFn(fn, alTail(res))),
				alWrap((rem - 1)),
				true,
			)
		} else {
			return alCons(anyChg, fn)
		}
	}
}

// Same-target and 1-const-diamond `br` -> `l.select` + `jump` if-conversion so `cmp + l.select` fuses to `cmovcc`/`csel`/`select`.
func xaAirOptBrSelectFn(fn any) any {
	r1 := xaAirOptBrSelectLoop(fn, 6, nil)
	if (!alTruthy(alHead(r1))) {
		return alTail(r1)
	} else {
		return alTail(xaAirOptBrSelectLoop(xaAirOptLFnCore(alTail(r1)), 2, nil))
	}
}

// Stage-0 predicate: true when `x` is a 61-bit signed fixnum safe for `fx*` operations.
func xaAirS3FixnumP(x any) any {
	return (numberp(x) && (!f64p(x)) && (x >= -1152921504606846976) && (x <= 1152921504606846975))
}

// True when `nm` is a parameter of the function entry block (guaranteed to dominate every block including `eb`).
// local
func xaAirUsvInParamsP(ps any, nm any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(xaAirVDstName(alHead(ps)), nm) {
		return true
	} else {
		return xaAirUsvInParamsP(alTail(ps), nm)
	}
}

// Scan all cloned blocks `cblks` to verify raw-IV unboxing of `(ivp val (fix))` -> `(sar0 i64)` is 100% closed.
// local
func xaAirUsvCheck(cblks any, fh any, pidx int64, ivp any, ivx any, sar0 any, c int64, valtbl any, eps any) any {
	fblk := xaAirOptLoopFindNamed(cblks, fh)
	fi := func() any { if (fblk == nil) { return nil }; return xaAirBlkInsts(fblk) }()
	cmpR := func() any { if (fi == nil) { return nil }; return xaAirUsvFindHdrCmp(fi, 0, alLen(fi), ivx, valtbl, eps) }()
	m0 := func() any {
		if (cmpR == nil) {
			return nil
		} else {
			return xaAirUsvCollectRoles(
				cblks,
				ivp,
				c,
				alPut(map[any]any{}, ivx, true),
				map[any]any{},
				map[any]any{},
			)
		}
	}()
	if ((cmpR == nil) || (m0 == nil)) {
		return nil
	} else {
		bm := nth(0, m0)
		am := nth(1, m0)
		fm := nth(2, m0)
		cid := nth(0, cmpR)
		if alTruthy(xaAirUsvAllUsesOkP(cblks, fh, pidx, ivp, ivx, sar0, cid, bm, am, fm)) {
			return []any{bm, am, fm, cid, nth(1, cmpR), nth(2, cmpR), nth(3, cmpR)}
		} else {
			return nil
		}
	}
}

// Find `(l.ge|gt|lt|le ivx lim)` in header `fi` where `lim` is `(i 8*K)` or `(l.val.bits lim_src)` with `lim_src` entry fix param.
// local
func xaAirUsvFindHdrCmp(fi []any, i int64, n int64, ivx any, valtbl any, eps any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(fi, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if ((alEqual(op, "l.ge") || alEqual(op, "l.gt") || alEqual(op, "l.lt") || alEqual(op, "l.le")) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			sw := func() any {
				if (alEq(xaAirVOpTag(a0), alSym("var")) && alEqual(xaAirVOpArg1(a0), ivx)) {
					return nil
				} else if (alEq(xaAirVOpTag(a1), alSym("var")) && alEqual(xaAirVOpArg1(a1), ivx)) {
					return true
				} else {
					return alSym("no")
				}
			}()
			lo := func() any {
				if alEq(sw, alSym("no")) {
					return nil
				} else if alTruthy(sw) {
					return a0
				} else {
					return a1
				}
			}()
			if alEq(sw, alSym("no")) {
				return xaAirUsvFindHdrCmp(fi, alWrap((i + 1)), n, ivx, valtbl, eps)
			} else if (alEq(xaAirVOpTag(lo), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(lo))) &&
				((xaAirVOpArg1(lo) & 7) == 0)) {
				return []any{xaAirVDstName(alHead(ds)), []any{alSym("imm"), alShr(xaAirVOpArg1(lo), 3)}, sw, op}
			} else if alEq(xaAirVOpTag(lo), alSym("var")) {
				ls := xaAirUsvFindVbits(fi, 0, i, xaAirVOpArg1(lo), valtbl, eps)
				if (ls == nil) {
					return xaAirUsvFindHdrCmp(fi, alWrap((i + 1)), n, ivx, valtbl, eps)
				} else {
					return []any{xaAirVDstName(alHead(ds)), []any{alSym("val"), ls}, sw, op}
				}
			} else {
				return xaAirUsvFindHdrCmp(fi, alWrap((i + 1)), n, ivx, valtbl, eps)
			}
		} else {
			return xaAirUsvFindHdrCmp(fi, alWrap((i + 1)), n, ivx, valtbl, eps)
		}
	}
}

// Find `(= (ln i64) (l.val.bits src))` in `fi[0..lim)` where `src` is a function-entry `fix` param.
// local
func xaAirUsvFindVbits(fi []any, i int64, lim int64, ln any, valtbl any, eps any) any {
	if (i >= lim) {
		return nil
	} else {
		ins := alVecRef(fi, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
			pairp(ds) &&
			alEqual(xaAirVDstName(alHead(ds)), ln) &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alTruthy(xaAirUsvInParamsP(eps, xaAirVOpArg1(alHead(as)))) &&
			alTruthy(xaAirOptLicmTagP(xaAirVValFacts(xaAirVOpArg1(alHead(as)), valtbl), "fix"))) {
			return xaAirVOpArg1(alHead(as))
		} else {
			return xaAirUsvFindVbits(fi, alWrap((i + 1)), lim, ln, valtbl, eps)
		}
	}
}

// Collect `bits-m` (`l.val.bits ivp`), `add-m` (`l.add b (i c)`), `fix-m` (`l.fix.word n` -> `n`) across `cblks`.
// local
func xaAirUsvCollectRoles(cblks any, ivp any, c int64, bm any, am any, fm any) any {
	if (cblks == nil) {
		return []any{bm, am, fm}
	} else {
		insts := xaAirBlkInsts(alHead(cblks))
		r := xaAirUsvColInsts(insts, 0, alLen(insts), ivp, c, bm, am, fm)
		return xaAirUsvCollectRoles(alTail(cblks), ivp, c, nth(0, r), nth(1, r), nth(2, r))
	}
}

// local
func xaAirUsvColInsts(insts []any, i int64, n int64, ivp any, c int64, bm any, am any, fm any) any {
	if (i >= n) {
		return []any{bm, am, fm}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(d0 == nil)) &&
			alEqual(op, "l.val.bits") &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(as)), ivp)) {
			return xaAirUsvColInsts(insts, alWrap((i + 1)), n, ivp, c, alPut(bm, d0, true), am, fm)
		} else if ((!(d0 == nil)) &&
			alEqual(op, "l.add") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alHas(bm, xaAirVOpArg1(nth(0, as))) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), c)) {
			return xaAirUsvColInsts(insts, alWrap((i + 1)), n, ivp, c, bm, alPut(am, d0, true), fm)
		} else if ((!(d0 == nil)) &&
			alEqual(op, "l.fix.word") &&
			pairp(as) &&
			(alTail(as) == nil) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
			alHas(am, xaAirVOpArg1(alHead(as)))) {
			return xaAirUsvColInsts(
				insts,
				alWrap((i + 1)),
				n,
				ivp,
				c,
				bm,
				am,
				alPut(fm, d0, xaAirVOpArg1(alHead(as))),
			)
		} else {
			return xaAirUsvColInsts(insts, alWrap((i + 1)), n, ivp, c, bm, am, fm)
		}
	}
}

// Verify every use of `ivp`, `bm`, `am`, `fm` in `cblks` is strictly inside allowed IV-unboxing roles.
// local
func xaAirUsvAllUsesOkP(cblks any, fh any, pidx int64, ivp any, ivx any, sar0 any, cid any, bm any, am any, fm any) any {
	if (cblks == nil) {
		return true
	} else {
		blk := alHead(cblks)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (alTruthy(xaAirUsvInstsOkP(insts, 0, alLen(insts), ivp, sar0, cid, bm, am, fm)) &&
			alTruthy(xaAirUsvTermOkP(tm, fh, pidx, ivp, bm, am, fm))) {
			return xaAirUsvAllUsesOkP(alTail(cblks), fh, pidx, ivp, ivx, sar0, cid, bm, am, fm)
		} else {
			return nil
		}
	}
}

// local
func xaAirUsvInstsOkP(insts []any, i int64, n int64, ivp any, sar0 any, cid any, bm any, am any, fm any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		ok := func() any {
			if ((!(d0 == nil)) &&
				(alHas(bm, d0) || alHas(am, d0) || alHas(fm, d0) || alEqual(d0, sar0) || alEqual(d0, cid))) {
				return true
			} else {
				return xaAirUsvOpsFreeP(xaAirInstArgs(ins), ivp, bm, am, fm)
			}
		}()
		if alTruthy(ok) {
			return xaAirUsvInstsOkP(insts, alWrap((i + 1)), n, ivp, sar0, cid, bm, am, fm)
		} else {
			return nil
		}
	}
}

// local
func xaAirUsvBrefFreeP(as any, ivp any, bm any, am any, fm any) any {
	if (as == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
		alTruthy(func() any {
			v := xaAirVOpArg1(alHead(as))
			return (alEqual(v, ivp) || alHas(bm, v) || alHas(am, v) || alHas(fm, v))
		}())) {
		return nil
	} else {
		return xaAirUsvBrefFreeP(alTail(as), ivp, bm, am, fm)
	}
}

// local
func xaAirUsvOpsFreeP(as any, ivp any, bm any, am any, fm any) any {
	if (as == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
		alTruthy(func() any {
			v := xaAirVOpArg1(alHead(as))
			return (alEqual(v, ivp) || alHas(bm, v) || alHas(am, v) || alHas(fm, v))
		}())) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("blk-ref")) &&
		(!(alTruthy(xaAirUsvBrefFreeP(xaAirVOpArg2(alHead(as)), ivp, bm, am, fm))))) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("sw-arm")) &&
		alTruthy(func() any {
			bref := xaAirVOpArg2(alHead(as))
			return (!(alEq(xaAirVOpTag(bref), alSym("blk-ref")) &&
				alTruthy(xaAirUsvBrefFreeP(xaAirVOpArg2(bref), ivp, bm, am, fm))))
		}())) {
		return nil
	} else {
		return xaAirUsvOpsFreeP(alTail(as), ivp, bm, am, fm)
	}
}

// local
func xaAirUsvTermOkP(tm any, fh any, pidx int64, ivp any, bm any, am any, fm any) any {
	if (tm == nil) {
		return true
	} else {
		top := alStr(xaAirTermOp(tm))
		tas := xaAirTermArgs(tm)
		if (alEqual(top, "jump") &&
			pairp(tas) &&
			(alTail(tas) == nil) &&
			alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref")) &&
			alEqual(xaAirVOpArg1(alHead(tas)), fh)) {
			jargs := xaAirVOpArg2(alHead(tas))
			return alAnd(
				(pidx < xaListLen(jargs)),
				func() any {
					return alAnd(
						alEq(xaAirVOpTag(nth(pidx, jargs)), alSym("var")),
						func() any {
							return alAnd(
								alHas(fm, xaAirVOpArg1(nth(pidx, jargs))),
								func() any {
									return xaAirUsvOpsFreeP(xaWordZivListSet(jargs, pidx, []any{alSym("imm-i"), 0}, nil), ivp, bm, am, fm)
								},
							)
						},
					)
				},
			)
		} else {
			return xaAirUsvOpsFreeP(tas, ivp, bm, am, fm)
		}
	}
}

// Rewrite cloned loop blocks `cblks` to carry raw `(sar0 i64)` instead of tagged `(ivp val (fix))`.
// local
func xaAirUsvRwBlks(cblks any, fh any, pidx int64, sar0 any, cu int64, cid any, lmOp any, sw any, cmpOp any, bm any, am any, fm any, acc any) any {
	if (cblks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(cblks)
		bn := xaAirBlkName(blk)
		isH := alEqual(bn, fh)
		ps := func() any { if alTruthy(isH) { return xaWordZivListSet(xaAirBlkParams(blk), pidx, []any{sar0, "i64"}, nil) }; return xaAirBlkParams(blk) }()
		insts := xaAirBlkInsts(blk)
		ni := xaAirUsvRwInsts(insts, 0, alLen(insts), sar0, cu, cid, lmOp, sw, cmpOp, bm, am, fm, nil)
		tm := xaAirBlkTerm(blk)
		ntm := func() any {
			if ((!(tm == nil)) &&
				alEqual(alStr(xaAirTermOp(tm)), "jump") &&
				alTruthy(func() any {
					tas := xaAirTermArgs(tm)
					return (pairp(tas) &&
						(alTail(tas) == nil) &&
						alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref")) &&
						alEqual(xaAirVOpArg1(alHead(tas)), fh))
				}())) {
				jref := alHead(xaAirTermArgs(tm))
				jargs := xaAirVOpArg2(jref)
				fv := xaAirVOpArg1(nth(pidx, jargs))
				return xaAirMkTerm(
					"jump",
					[]any{
						[]any{
							alSym("blk-ref"),
							fh,
							xaWordZivListSet(jargs, pidx, []any{alSym("var"), alGet(fm, fv)}, nil),
						},
					},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
			} else {
				return tm
			}
		}()
		return xaAirUsvRwBlks(
			alTail(cblks),
			fh,
			pidx,
			sar0,
			cu,
			cid,
			lmOp,
			sw,
			cmpOp,
			bm,
			am,
			fm,
			alCons(xaAirMkBlk(xaAirBlkId(blk), bn, ps, ni, ntm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirUsvRwInsts(insts []any, i int64, n int64, sar0 any, cu int64, cid any, lmOp any, sw any, cmpOp any, bm any, am any, fm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(d0 == nil)) && (alHas(bm, d0) || alHas(fm, d0) || alEqual(d0, sar0))) {
			return xaAirUsvRwInsts(insts, alWrap((i + 1)), n, sar0, cu, cid, lmOp, sw, cmpOp, bm, am, fm, acc)
		} else if ((!(d0 == nil)) && alHas(am, d0)) {
			return xaAirUsvRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sar0,
				cu,
				cid,
				lmOp,
				sw,
				cmpOp,
				bm,
				am,
				fm,
				alCons(xaAirMkInst(
					ds,
					"l.add",
					[]any{[]any{alSym("var"), sar0}, []any{alSym("imm-i"), cu}},
					nil,
					xaAirInstSrc(ins),
					nil,
				), acc),
			)
		} else if ((!(d0 == nil)) && alEqual(d0, cid)) {
			na := func() any { if alTruthy(sw) { return []any{lmOp, []any{alSym("var"), sar0}} }; return []any{[]any{alSym("var"), sar0}, lmOp} }()
			return xaAirUsvRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sar0,
				cu,
				cid,
				lmOp,
				sw,
				cmpOp,
				bm,
				am,
				fm,
				alCons(xaAirMkInst(ds, cmpOp, na, xaAirInstFacts(ins), xaAirInstSrc(ins), nil), acc),
			)
		} else {
			return xaAirUsvRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				sar0,
				cu,
				cid,
				lmOp,
				sw,
				cmpOp,
				bm,
				am,
				fm,
				alCons(ins, acc),
			)
		}
	}
}

// local
func xaAirUsvFindSar0(fi []any, i int64, n int64, ivx any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(fi, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), ivx) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirVDstName(alHead(ds))
		} else {
			return xaAirUsvFindSar0(fi, alWrap((i + 1)), n, ivx)
		}
	}
}

// Replace `xa-air-opt-loop-unbox-iv-sar` with post-DCE whole-function `xa-air-opt-unbox-sar-fn` that scans every
// `loop-header` block carrying `(ivp val (fix))` with a hoisted `sar0 = (l.sar (l.val.bits ivp) 3)` and single
// dominating entry edge (e.g. BCE fast clone `entry_lf0`), unboxing `(ivp val)` -> `(sar0 i64)` with zero dead-block interference.
// local
func xaAirUsvCollectPreds(blocks []any, b int64, nb int64, hnm any, entAcc any, backAcc any) any {
	if (b >= nb) {
		return alCons(entAcc, backAcc)
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		hits := xaAirUsvBrefsTo(tas, hnm, 0, nil)
		if (hits == nil) {
			return xaAirUsvCollectPreds(blocks, alWrap((b + 1)), nb, hnm, entAcc, backAcc)
		} else if (alEqual(alStr(xaAirTermOp(tm)), "jump") && (xaListLen(hits) == 1)) {
			return xaAirUsvCollectPreds(
				blocks,
				alWrap((b + 1)),
				nb,
				hnm,
				entAcc,
				alCons(alCons(b, alHead(hits)), backAcc),
			)
		} else {
			return xaAirUsvCollectPreds(blocks, alWrap((b + 1)), nb, hnm, alCons(alCons(b, hits), entAcc), backAcc)
		}
	}
}

// Collect all incoming edges targeting `hnm`, including nested `sw-arm` targets (which mark `'sw` so the pass rejects).
// local
func xaAirUsvBrefsTo(tas any, hnm any, idx int64, acc any) any {
	if (tas == nil) {
		return reverse(acc)
	} else {
		a := alHead(tas)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("blk-ref")) && alEqual(xaAirVOpArg1(a), hnm)) {
			return xaAirUsvBrefsTo(alTail(tas), hnm, alWrap((idx + 1)), alCons(alCons(idx, xaAirVOpArg2(a)), acc))
		} else if alEq(tg, alSym("sw-arm")) {
			bref := xaAirVOpArg2(a)
			return xaAirUsvBrefsTo(
				alTail(tas),
				hnm,
				alWrap((idx + 1)),
				func() any { if ((!(alEq(xaAirVOpTag(bref), alSym("blk-ref")))) || alEqual(xaAirVOpArg1(bref), hnm)) { return alCons(alCons(-1, nil), acc) }; return acc }(),
			)
		} else {
			return xaAirUsvBrefsTo(alTail(tas), hnm, alWrap((idx + 1)), acc)
		}
	}
}

// Infer constant positive multiple-of-8 stride `c` across all back-edge jump args at `pidx`, else -1.
// local
func xaAirUsvInferStride(backs any, blocks []any, pidx int64, ivp any, c int64) int64 {
	if (backs == nil) {
		return c
	} else {
		b := alHead(alHead(backs))
		jargs := alTail(alTail(alHead(backs)))
		arg := func() any { if (pidx < xaListLen(jargs)) { return nth(pidx, jargs) }; return nil }()
		if ((arg == nil) || (!(alEq(xaAirVOpTag(arg), alSym("var"))))) {
			return -1
		} else {
			st := xaAirUsvBackStep(xaAirBlkInsts(alVecRef(blocks, b)), xaAirVOpArg1(arg), ivp)
			if ((st <= 8) || (!((st & 7) == 0))) {
				return -1
			} else if ((c > 0) && (!(st == c))) {
				return -1
			} else {
				return xaAirUsvInferStride(alTail(backs), blocks, pidx, ivp, st)
			}
		}
	}
}

// local
func xaAirUsvBackStep(insts []any, fv any, ivp any) int64 {
	n := alLen(insts)
	fi := xaWordLFindDef(insts, 0, n, fv)
	fop := func() any { if (fi == nil) { return "" }; return alStr(xaAirInstOp(fi)) }()
	fas := func() any { if (fi == nil) { return nil }; return xaAirInstArgs(fi) }()
	if (!(alEqual(fop, "l.fix.word") &&
		pairp(fas) &&
		(alTail(fas) == nil) &&
		alEq(xaAirVOpTag(alHead(fas)), alSym("var")))) {
		return -1
	} else {
		ai := xaWordLFindDef(insts, 0, n, xaAirVOpArg1(alHead(fas)))
		aop := func() any { if (ai == nil) { return "" }; return alStr(xaAirInstOp(ai)) }()
		aas := func() any { if (ai == nil) { return nil }; return xaAirInstArgs(ai) }()
		if (!(alEqual(aop, "l.add") &&
			(xaListLen(aas) == 2) &&
			alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas)))))) {
			return -1
		} else {
			bi := xaWordLFindDef(insts, 0, n, xaAirVOpArg1(nth(0, aas)))
			bop := func() any { if (bi == nil) { return "" }; return alStr(xaAirInstOp(bi)) }()
			bas := func() any { if (bi == nil) { return nil }; return xaAirInstArgs(bi) }()
			if (alEqual(bop, "l.val.bits") &&
				pairp(bas) &&
				(alTail(bas) == nil) &&
				alEq(xaAirVOpTag(alHead(bas)), alSym("var")) &&
				alEqual(xaAirVOpArg1(alHead(bas)), ivp)) {
				return xaAirVOpArg1(nth(1, aas))
			} else {
				return -1
			}
		}
	}
}

// Scan all `loop-header` blocks post-DCE and unbox `(ivp val (fix))` -> `(sar0 i64)` when safe.
// local
func xaAirUsvTryHdr(blocks []any, h int64, nb int64, blkidx any, valtbl any) any {
	hblk := alVecRef(blocks, h)
	hnm := xaAirBlkName(hblk)
	hps := xaAirBlkParams(hblk)
	hi := xaAirBlkInsts(hblk)
	return xaAirUsvTryParams(blocks, h, nb, hnm, hps, 0, hi, blkidx, valtbl)
}

// True when block `enm` terminates immediately (`ret` / `tailcall*`) and cannot reach `hnm`.
// local
func xaAirUsvExitBlkP(blocks []any, blkidx any, enm any) any {
	bid := alGet(blkidx, enm)
	tm := func() any { if (bid == nil) { return nil }; return xaAirBlkTerm(alVecRef(blocks, bid)) }()
	op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	return (alEqual(op, "ret") ||
		alEqual(op, "tailcall") ||
		alEqual(op, "tailcall.u") ||
		alEqual(op, "tailcall.rt"))
}

// True when `lv` is defined in `blocks` as `(l.val.bits ls)` (matching `lspec = ('val ls)`).
// local
func xaAirUsvLvMatchesP(blocks []any, b int64, nb int64, lv any, lspec any) any {
	if alEq(alHead(lspec), alSym("imm")) {
		return nil
	} else if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		di := xaWordLFindDef(insts, 0, alLen(insts), lv)
		if (di == nil) {
			return xaAirUsvLvMatchesP(blocks, alWrap((b + 1)), nb, lv, lspec)
		} else {
			as := xaAirInstArgs(di)
			return (alEqual(alStr(xaAirInstOp(di)), "l.val.bits") &&
				pairp(as) &&
				(alTail(as) == nil) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(alHead(as)), nth(1, lspec)))
		}
	}
}

// Compute the set of `i64`/`b1` vars in `einsts` whose non-zero/true value is required by `ok` being true
// (unwraps `ok = (l.ne a 0)`, `a = (l.and x y)`, `z = (l.zext i64 b)` in a bounded tail-recursive worklist).
// local
func xaAirUsvReqSet(einsts []any, n int64, wl any, seen any, fuel int64) any {
	if ((wl == nil) || (fuel <= 0)) {
		return seen
	} else {
		v := alHead(wl)
		if alHas(seen, v) {
			return xaAirUsvReqSet(einsts, n, alTail(wl), seen, fuel)
		} else {
			seen1 := alPut(seen, v, true)
			ins := xaWordLFindDef(einsts, 0, n, v)
			op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
			as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
			wl1 := func() any {
				if (alEqual(op, "l.ne") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, as)), 0)) {
					return alCons(xaAirVOpArg1(nth(0, as)), alTail(wl))
				} else if (alEqual(op, "l.zext") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
					return alCons(xaAirVOpArg1(nth(1, as)), alTail(wl))
				} else if (alEqual(op, "l.and") && (xaListLen(as) == 2)) {
					w0 := func() any { if alEq(xaAirVOpTag(nth(0, as)), alSym("var")) { return alCons(xaAirVOpArg1(nth(0, as)), alTail(wl)) }; return alTail(wl) }()
					w1 := func() any { if alEq(xaAirVOpTag(nth(1, as)), alSym("var")) { return alCons(xaAirVOpArg1(nth(1, as)), w0) }; return w0 }()
					return w1
				} else {
					return alTail(wl)
				}
			}()
			return xaAirUsvReqSet(einsts, n, wl1, seen1, alWrap((fuel - 1)))
		}
	}
}

// Verify `hblk` carries `"lv-bce-fh"`, its header branch exits immediately on `iv >= lim` (`ret`/`tailcall*`),
// and `eblk`'s true-arm `br` condition strictly requires `lc = (l.add lv (i c)); cg = (l.gt lc lv)` on the exact
// same `lspec` limit — proving `iv < lim <= INT64_MAX - c`, so tagged `iv + c` can NEVER wrap signed `i64`.
// local
func xaAirUsvNoOvfP(blocks []any, blkidx any, hblk any, eblk any, eargIdx int64, cid any, lspec any, cmpOp any, sw any, c int64) any {
	htm := xaAirBlkTerm(hblk)
	etm := xaAirBlkTerm(eblk)
	htas := func() any { if (htm == nil) { return nil }; return xaAirTermArgs(htm) }()
	etas := func() any { if (etm == nil) { return nil }; return xaAirTermArgs(etm) }()
	exArm := func() any {
		if ((!alTruthy(sw)) && alEqual(cmpOp, "l.ge")) {
			return 1
		} else if ((!alTruthy(sw)) && alEqual(cmpOp, "l.lt")) {
			return 2
		} else if (alTruthy(sw) && alEqual(cmpOp, "l.le")) {
			return 1
		} else if (alTruthy(sw) && alEqual(cmpOp, "l.gt")) {
			return 2
		} else {
			return -1
		}
	}()
	cmpOk := alAnd(
		(exArm > 0),
		func() any {
			return alAnd(
				(!(htm == nil)),
				func() any {
					return alAnd(
						alEqual(alStr(xaAirTermOp(htm)), "br"),
						func() any {
							return alAnd(
								(xaListLen(htas) == 3),
								func() any {
									return alAnd(
										alEq(xaAirVOpTag(nth(0, htas)), alSym("var")),
										func() any {
											return alAnd(
												alEqual(xaAirVOpArg1(nth(0, htas)), cid),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(exArm, htas)), alSym("blk-ref")),
														func() any {
															return xaAirUsvExitBlkP(blocks, blkidx, xaAirVOpArg1(nth(exArm, htas)))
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
	einsts := xaAirBlkInsts(eblk)
	en := alLen(einsts)
	okV := func() any {
		if ((!(etm == nil)) &&
			alEqual(alStr(xaAirTermOp(etm)), "br") &&
			(eargIdx == 1) &&
			(xaListLen(etas) == 3) &&
			alEq(xaAirVOpTag(nth(0, etas)), alSym("var"))) {
			return xaAirVOpArg1(nth(0, etas))
		} else {
			return nil
		}
	}()
	req := func() any { if (okV == nil) { return nil }; return xaAirUsvReqSet(einsts, en, []any{okV}, map[any]any{}, 64) }()
	ebOk := alAnd(
		(!(req == nil)),
		func() any {
			return xaAirUsvEbHasOvfChkP(blocks, einsts, 0, en, c, lspec, req)
		},
	)
	return alAnd(
		xaAirOptLicmTagP(xaAirBlkAttrs(hblk), "lv-bce-fh"),
		func() any {
			return alAnd(cmpOk, func() any { return ebOk })
		},
	)
}

// True when `einsts` contains `lc = (l.add lv (i c))` followed by `cg = (l.gt lc lv)` with `cg` in `req` and `lv` == `lspec`.
// local
func xaAirUsvEbHasOvfChkP(blocks []any, einsts []any, i int64, n int64, c int64, lspec any, req any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(einsts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.add") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), c) &&
			alTruthy(xaAirUsvLvMatchesP(blocks, 0, alLen(blocks), xaAirVOpArg1(nth(0, as)), lspec)) &&
			alTruthy(xaAirUsvEbHasGtP(
				einsts,
				alWrap((i + 1)),
				n,
				xaAirVDstName(alHead(ds)),
				xaAirVOpArg1(nth(0, as)),
				req,
			))) {
			return true
		} else {
			return xaAirUsvEbHasOvfChkP(blocks, einsts, alWrap((i + 1)), n, c, lspec, req)
		}
	}
}

// local
func xaAirUsvEbHasGtP(einsts []any, i int64, n int64, lc any, lv any, req any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(einsts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.gt") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alHas(req, xaAirVDstName(alHead(ds))) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), lc) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), lv)) {
			return true
		} else {
			return xaAirUsvEbHasGtP(einsts, alWrap((i + 1)), n, lc, lv, req)
		}
	}
}

// local
func xaAirUsvTryParams(blocks []any, h int64, nb int64, hnm any, ps any, pidx int64, hi []any, blkidx any, valtbl any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		ivp := xaAirVDstName(p)
		isFix := alAnd(
			alEqual(alStr(xaAirVParamType(p)), "val"),
			func() any {
				return xaAirOptLicmTagP(xaAirVParamFacts(p), "fix")
			},
		)
		ivx := func() any { if alTruthy(isFix) { return xaAirOptLoopFindIvx(hi, 0, alLen(hi), ivp) }; return nil }()
		sar0 := func() any { if (ivx == nil) { return nil }; return xaAirUsvFindSar0(hi, 0, alLen(hi), ivx) }()
		if ((sar0 == nil) ||
			(!(alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, h)), "lv-bce-fh"))))) {
			return xaAirUsvTryParams(blocks, h, nb, hnm, alTail(ps), alWrap((pidx + 1)), hi, blkidx, valtbl)
		} else {
			pr := xaAirUsvCollectPreds(blocks, 0, nb, hnm, nil, nil)
			ents := alHead(pr)
			backs := alTail(pr)
			c := func() any {
				if ((xaListLen(ents) == 1) &&
					(xaListLen(alTail(alHead(ents))) == 1) &&
					(alHead(alHead(alTail(alHead(ents)))) >= 0) &&
					pairp(backs)) {
					return xaAirUsvInferStride(backs, blocks, pidx, ivp, 0)
				} else {
					return -1
				}
			}()
			if (c <= 8) {
				return xaAirUsvTryParams(blocks, h, nb, hnm, alTail(ps), alWrap((pidx + 1)), hi, blkidx, valtbl)
			} else {
				eb := alHead(alHead(ents))
				ehit := alHead(alTail(alHead(ents)))
				eargIdx := alHead(ehit)
				edps := alTail(ehit)
				eblk := alVecRef(blocks, eb)
				blist := xaAirUsvVecToList(blocks, 0, nb, eb, nil)
				ck := xaAirUsvCheck(blist, hnm, pidx, ivp, ivx, sar0, c, valtbl, xaAirBlkParams(alVecRef(blocks, 0)))
				if ((ck == nil) ||
					(!(alTruthy(xaAirUsvNoOvfP(
						blocks,
						blkidx,
						alVecRef(blocks, h),
						eblk,
						eargIdx,
						nth(3, ck),
						nth(4, ck),
						nth(6, ck),
						nth(5, ck),
						c,
					)))) ||
					(!(alTruthy(xaAirUsvOpsFreeP(xaAirBlkInstsArgsAll(eblk), ivp, nth(0, ck), nth(1, ck), nth(2, ck)))))) {
					return xaAirUsvTryParams(blocks, h, nb, hnm, alTail(ps), alWrap((pidx + 1)), hi, blkidx, valtbl)
				} else {
					b0B := xaAirOptLoopFreshBlk("lv_ub", "", 0, valtbl, map[any]any{})
					b0U := xaAirOptLoopFreshBlk("lv_u0", "", 0, valtbl, alPut(map[any]any{}, b0B, true))
					tk1 := alPut(alPut(map[any]any{}, b0B, true), b0U, true)
					initOp := nth(pidx, edps)
					i0 := xaAirMkInst([]any{[]any{b0B, "i64"}}, "l.val.bits", []any{initOp}, nil, nil, nil)
					i1 := xaAirMkInst(
						[]any{[]any{b0U, "i64"}},
						"l.sar",
						[]any{[]any{alSym("var"), b0B}, []any{alSym("imm-i"), 3}},
						nil,
						nil,
						nil,
					)
					lspec := nth(4, ck)
					lmR := func() any {
						if alEq(alHead(lspec), alSym("imm")) {
							return []any{[]any{alSym("imm-i"), nth(1, lspec)}, []any{i0, i1}}
						} else {
							lb := xaAirOptLoopFreshBlk("lv_lb", "", 0, valtbl, tk1)
							lu := xaAirOptLoopFreshBlk("lv_lu", "", 0, valtbl, alPut(tk1, lb, true))
							return []any{
								[]any{alSym("var"), lu},
								[]any{
									i0,
									i1,
									xaAirMkInst(
										[]any{[]any{lb, "i64"}},
										"l.val.bits",
										[]any{[]any{alSym("var"), nth(1, lspec)}},
										nil,
										nil,
										nil,
									),
									xaAirMkInst(
										[]any{[]any{lu, "i64"}},
										"l.sar",
										[]any{[]any{alSym("var"), lb}, []any{alSym("imm-i"), 3}},
										nil,
										nil,
										nil,
									),
								},
							}
						}
					}()
					etm := xaAirBlkTerm(eblk)
					etas := xaWordZivListSet(
						xaAirTermArgs(etm),
						eargIdx,
						[]any{alSym("blk-ref"), hnm, xaWordZivListSet(edps, pidx, []any{alSym("var"), b0U}, nil)},
						nil,
					)
					neblk := xaAirMkBlk(
						eb,
						xaAirBlkName(eblk),
						xaAirBlkParams(eblk),
						xaAirListToVec(
							append(
								reverse(xaAirOptGvnPrefix(xaAirBlkInsts(eblk), 0, alLen(xaAirBlkInsts(eblk)), nil)),
								nth(1, lmR),
							),
						),
						xaAirMkTerm(xaAirTermOp(etm), etas, xaAirTermSrc(etm), xaAirTermAttrs(etm)),
						xaAirBlkAttrs(eblk),
					)
					rblks := xaAirUsvRwBlks(
						blist,
						hnm,
						pidx,
						sar0,
						alShr(c, 3),
						nth(3, ck),
						nth(0, lmR),
						nth(5, ck),
						nth(6, ck),
						nth(0, ck),
						nth(1, ck),
						nth(2, ck),
						nil,
					)
					return xaAirUsvRepackBlks(rblks, eb, neblk, 0, nb, nil)
				}
			}
		}
	}
}

// local
func xaAirUsvVecToList(blocks []any, i int64, nb int64, skip int64, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		return xaAirUsvVecToList(
			blocks,
			alWrap((i + 1)),
			nb,
			skip,
			func() any { if (i == skip) { return acc }; return alCons(alVecRef(blocks, i), acc) }(),
		)
	}
}

// local
func xaAirUsvRepackBlks(rblks any, eb int64, neblk any, i int64, nb int64, acc any) any {
	if (i >= nb) {
		return xaAirListToVec(reverse(acc))
	} else if (i == eb) {
		return xaAirUsvRepackBlks(rblks, eb, neblk, alWrap((i + 1)), nb, alCons(neblk, acc))
	} else {
		return xaAirUsvRepackBlks(alTail(rblks), eb, neblk, alWrap((i + 1)), nb, alCons(alHead(rblks), acc))
	}
}

// local
func xaAirBlkInstsArgsAll(blk any) any {
	return xaAirUsvInstsArgsLoop(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), nil)
}

// local
func xaAirUsvInstsArgsLoop(insts []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirUsvInstsArgsLoop(
			insts,
			alWrap((i + 1)),
			n,
			xaRevPrepend(xaAirInstArgs(alVecRef(insts, i)), acc),
		)
	}
}

// Public entry: Post-DCE raw-IV unboxing for BCE fast-clone loop headers with hoisted `lv_s* = (l.sar iv 3)`.
func xaAirOptUnboxSarFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		blkidx := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		nb2 := xaAirUsvScanHdrs(blocks, 0, nb, blkidx, vt)
		if (nb2 == nil) {
			return fn
		} else {
			return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, nb2))
		}
	}
}

// local
func xaAirUsvScanHdrs(blocks []any, b int64, nb int64, blkidx any, vt any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		hit := func() any { if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "loop-header")) { return xaAirUsvTryHdr(blocks, b, nb, blkidx, vt) }; return nil }()
		if (!(hit == nil)) {
			return hit
		} else {
			return xaAirUsvScanHdrs(blocks, alWrap((b + 1)), nb, blkidx, vt)
		}
	}
}

// True when no block outside `bset` uses any variable in `dset` (traverses `var`, `blk-ref`, and `sw-arm`).
func xaAirSbbNoEscapeP(blocks []any, b int64, nb int64, bset any, dset any) any {
	if (b >= nb) {
		return true
	} else if alHas(bset, b) {
		return xaAirSbbNoEscapeP(blocks, alWrap((b + 1)), nb, bset, dset)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (alTruthy(xaAirSbbInstsUsesAnyP(insts, 0, alLen(insts), dset)) ||
			((!(tm == nil)) && alTruthy(xaAirSbbOpsUsesAnyP(xaAirTermArgs(tm), dset)))) {
			return nil
		} else {
			return xaAirSbbNoEscapeP(blocks, alWrap((b + 1)), nb, bset, dset)
		}
	}
}

// local
func xaAirSbbOpsUsesAnyP(as any, dset any) any {
	if (as == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) && alHas(dset, xaAirVOpArg1(alHead(as)))) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("blk-ref")) &&
		alTruthy(xaAirOptShl3AnyWatchedFlatP(xaAirVOpArg2(alHead(as)), dset))) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("sw-arm")) &&
		alTruthy(func() any {
			bref := xaAirVOpArg2(alHead(as))
			return alOr(
				(!(alEq(xaAirVOpTag(bref), alSym("blk-ref")))),
				func() any {
					return xaAirOptShl3AnyWatchedFlatP(xaAirVOpArg2(bref), dset)
				},
			)
		}())) {
		return true
	} else {
		return xaAirSbbOpsUsesAnyP(alTail(as), dset)
	}
}

func xaAirSbbInstsUsesAnyP(insts []any, i int64, n int64, dset any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirSbbOpsUsesAnyP(xaAirInstArgs(alVecRef(insts, i)), dset)) {
		return true
	} else {
		return xaAirSbbInstsUsesAnyP(insts, alWrap((i + 1)), n, dset)
	}
}

// Count distinct `(data sym)` LUTs among optional `dconst` moves in `us`.
func xaAirOptLicmCntOptDconst(us any, opt any, seen any) int64 {
	if (us == nil) {
		return alLen(seen)
	} else {
		ins := alHead(us)
		ds := xaAirInstDsts(ins)
		dn := func() any { if pairp(ds) { return nth(0, alHead(ds)) }; return nil }()
		return xaAirOptLicmCntOptDconst(
			alTail(us),
			opt,
			func() any { if ((!(dn == nil)) && alHas(opt, dn) && alTruthy(xaAirOptLicmDconstP(ins))) { return alPut(seen, xaAirVOpArg1(alHead(xaAirInstArgs(ins))), true) }; return seen }(),
		)
	}
}

// Drop optional `dconst` instructions when a safepoint-bearing loop has > 2 distinct LUTs.
func xaAirOptLicmDropOptDconst(us any, opt any, dropped any, acc any) any {
	if (us == nil) {
		return reverse(acc)
	} else {
		ins := alHead(us)
		dn := nth(0, alHead(xaAirInstDsts(ins)))
		drop := alOr(
			alAnd(alHas(opt, dn), func() any { return xaAirOptLicmDconstP(ins) }),
			func() any {
				return xaAirOptLicmUsesDroppedP(ins, dropped)
			},
		)
		return xaAirOptLicmDropOptDconst(
			alTail(us),
			opt,
			func() any { if alTruthy(drop) { return alPut(dropped, dn, true) }; return dropped }(),
			func() any { if alTruthy(drop) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// Depth-0 leaf `(l.sar opnd (i 3))` rewrite: `(i K)`, `(l.shl x 3)` when `fits60(x)`, `(l.shl x K)` when `uw+K <= 63`,
// or safe constant `l.add`/`l.sub` of `(l.shl x 3)` (`uw <= 55`, `|K| <= 2^20`, `(K & 7) == 0`).
// local
func xaAirS3TryOp0(opnd any, defM any, uwM any, valtbl any) any {
	if alEq(xaAirVOpTag(opnd), alSym("imm-i")) {
		k := xaAirVOpArg1(opnd)
		if alTruthy(xaAirS3FixnumP(k)) {
			return []any{alSym("imm"), alShr(k, 3)}
		} else {
			return nil
		}
	} else if alEq(xaAirVOpTag(opnd), alSym("var")) {
		v := xaAirVOpArg1(opnd)
		r0 := xaAirS3TryRw(v, defM, uwM, valtbl)
		if (!(r0 == nil)) {
			return r0
		} else {
			ins := alGet(defM, v)
			if (ins == nil) {
				return nil
			} else {
				op := alStr(xaAirInstOp(ins))
				as := xaAirInstArgs(ins)
				if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
					pairp(as) &&
					pairp(alTail(as)) &&
					(alTail(alTail(as)) == nil) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
					((xaAirVOpArg1(nth(1, as)) & 7) == 0) &&
					(xaAirVOpArg1(nth(1, as)) >= -1048576) &&
					(xaAirVOpArg1(nth(1, as)) <= 1048576)) {
					x := xaAirS3Shl3Fit(xaAirVOpArg1(nth(0, as)), defM, uwM, valtbl)
					ux := func() any { if (x == nil) { return nil }; return alGet(uwM, x) }()
					if ((!(ux == nil)) && (ux <= 55)) {
						return []any{
							alSym("bw"),
							op,
							[]any{alSym("copy"), x},
							[]any{alSym("imm"), alShr(xaAirVOpArg1(nth(1, as)), 3)},
						}
					} else {
						return nil
					}
				} else {
					return nil
				}
			}
		}
	} else {
		return nil
	}
}

// local
func xaAirS3TryOp1(opnd any, defM any, uwM any, valtbl any) any {
	r0 := xaAirS3TryOp0(opnd, defM, uwM, valtbl)
	if (!(r0 == nil)) {
		return r0
	} else if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		ins := alGet(defM, xaAirVOpArg1(opnd))
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if ((alEqual(op, "l.or") || alEqual(op, "l.and") || alEqual(op, "l.xor")) &&
				pairp(as) &&
				pairp(alTail(as)) &&
				(alTail(alTail(as)) == nil)) {
				ra := xaAirS3TryOp0(nth(0, as), defM, uwM, valtbl)
				if (ra == nil) {
					return nil
				} else {
					rb := xaAirS3TryOp0(nth(1, as), defM, uwM, valtbl)
					if (rb == nil) {
						return nil
					} else {
						return []any{alSym("bw"), op, ra, rb}
					}
				}
			} else {
				return nil
			}
		}
	}
}

// Depth-2 non-recursive `(l.sar opnd (i 3))` rewriter.
func xaAirS3TryOp(opnd any, defM any, uwM any, valtbl any, depth int64) any {
	r0 := func() any { if (depth <= 1) { return xaAirS3TryOp1(opnd, defM, uwM, valtbl) }; return xaAirS3TryOp0(opnd, defM, uwM, valtbl) }()
	if ((!(r0 == nil)) || (depth <= 1) || (!(alEq(xaAirVOpTag(opnd), alSym("var"))))) {
		return r0
	} else {
		ins := alGet(defM, xaAirVOpArg1(opnd))
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if ((alEqual(op, "l.or") || alEqual(op, "l.and") || alEqual(op, "l.xor")) &&
				pairp(as) &&
				pairp(alTail(as)) &&
				(alTail(alTail(as)) == nil)) {
				ra := xaAirS3TryOp1(nth(0, as), defM, uwM, valtbl)
				if (ra == nil) {
					return nil
				} else {
					rb := xaAirS3TryOp1(nth(1, as), defM, uwM, valtbl)
					if (rb == nil) {
						return nil
					} else {
						return []any{alSym("bw"), op, ra, rb}
					}
				}
			} else {
				return nil
			}
		}
	}
}

// Non-recursive depth-2 emitter for rewritten `(l.sar _ 3)` operand `r`.
// local
func xaAirS3EmitR0(r any, pfx any, valtbl any, taken any, acc any) any {
	if alEq(alHead(r), alSym("copy")) {
		return []any{[]any{alSym("var"), nth(1, r)}, acc, taken}
	} else if alEq(alHead(r), alSym("imm")) {
		return []any{[]any{alSym("imm-i"), nth(1, r)}, acc, taken}
	} else if alEq(alHead(r), alSym("shl")) {
		t0 := xaAirOptLoopFreshBlk(pfx, "_s", 0, valtbl, taken)
		i0 := xaAirMkInst(
			[]any{[]any{t0, "i64"}},
			"l.shl",
			[]any{[]any{alSym("var"), nth(1, r)}, []any{alSym("imm-i"), nth(2, r)}},
			nil,
			nil,
			nil,
		)
		return []any{[]any{alSym("var"), t0}, alCons(i0, acc), alPut(taken, t0, true)}
	} else {
		return nil
	}
}

// local
func xaAirS3EmitR1(r any, pfx any, valtbl any, taken any, acc any) any {
	if (!(alEq(alHead(r), alSym("bw")))) {
		return xaAirS3EmitR0(r, pfx, valtbl, taken, acc)
	} else {
		ea := xaAirS3EmitR0(nth(2, r), alCat(pfx, "l"), valtbl, taken, acc)
		eb := xaAirS3EmitR0(nth(3, r), alCat(pfx, "r"), valtbl, nth(2, ea), nth(1, ea))
		t0 := xaAirOptLoopFreshBlk(pfx, "_b", 0, valtbl, nth(2, eb))
		i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, nth(1, r), []any{nth(0, ea), nth(0, eb)}, nil, nil, nil)
		return []any{[]any{alSym("var"), t0}, alCons(i0, nth(1, eb)), alPut(nth(2, eb), t0, true)}
	}
}

func xaAirS3EmitR(r any, pfx any, valtbl any, taken any, acc any) any {
	if (!(alEq(alHead(r), alSym("bw")))) {
		return xaAirS3EmitR0(r, pfx, valtbl, taken, acc)
	} else {
		ea := xaAirS3EmitR1(nth(2, r), alCat(pfx, "l"), valtbl, taken, acc)
		eb := xaAirS3EmitR1(nth(3, r), alCat(pfx, "r"), valtbl, nth(2, ea), nth(1, ea))
		t0 := xaAirOptLoopFreshBlk(pfx, "_b", 0, valtbl, nth(2, eb))
		i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, nth(1, r), []any{nth(0, ea), nth(0, eb)}, nil, nil, nil)
		return []any{[]any{alSym("var"), t0}, alCons(i0, nth(1, eb)), alPut(nth(2, eb), t0, true)}
	}
}

// Non-recursive depth-2 `shl 3`-cancelled operand tree builder & emitter for `xa-air-s3-try-cmp`.
// local
func xaAirS3CmpTree0(v any, defM any, uwM any, valtbl any) any {
	s0 := xaAirS3Shl3Fit(v, defM, uwM, valtbl)
	if (!(s0 == nil)) {
		return []any{alSym("var"), s0}
	} else {
		return nil
	}
}

// local
func xaAirS3CmpTree1(v any, defM any, uwM any, valtbl any) any {
	s0 := xaAirS3CmpTree0(v, defM, uwM, valtbl)
	if (!(s0 == nil)) {
		return s0
	} else {
		ins := alGet(defM, v)
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if ((alEqual(op, "l.or") || alEqual(op, "l.and") || alEqual(op, "l.xor")) &&
				pairp(as) &&
				pairp(alTail(as)) &&
				(alTail(alTail(as)) == nil) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				ra := xaAirS3CmpTree0(xaAirVOpArg1(nth(0, as)), defM, uwM, valtbl)
				if (ra == nil) {
					return nil
				} else {
					rb := xaAirS3CmpTree0(xaAirVOpArg1(nth(1, as)), defM, uwM, valtbl)
					if (rb == nil) {
						return nil
					} else {
						return []any{alSym("bw"), op, ra, rb}
					}
				}
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirS3CmpTree(v any, defM any, uwM any, valtbl any, depth int64) any {
	s0 := func() any { if (depth <= 1) { return xaAirS3CmpTree1(v, defM, uwM, valtbl) }; return xaAirS3CmpTree0(v, defM, uwM, valtbl) }()
	if ((!(s0 == nil)) || (depth <= 1)) {
		return s0
	} else {
		ins := alGet(defM, v)
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if ((alEqual(op, "l.or") || alEqual(op, "l.and") || alEqual(op, "l.xor")) &&
				pairp(as) &&
				pairp(alTail(as)) &&
				(alTail(alTail(as)) == nil) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				ra := xaAirS3CmpTree1(xaAirVOpArg1(nth(0, as)), defM, uwM, valtbl)
				if (ra == nil) {
					return nil
				} else {
					rb := xaAirS3CmpTree1(xaAirVOpArg1(nth(1, as)), defM, uwM, valtbl)
					if (rb == nil) {
						return nil
					} else {
						return []any{alSym("bw"), op, ra, rb}
					}
				}
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirS3EmitCt1(ct any, pfx any, valtbl any, taken any, acc any) any {
	if alEq(alHead(ct), alSym("var")) {
		return []any{ct, acc, taken}
	} else {
		t0 := xaAirOptLoopFreshBlk(pfx, "_c", 0, valtbl, taken)
		i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, nth(1, ct), []any{nth(2, ct), nth(3, ct)}, nil, nil, nil)
		return []any{[]any{alSym("var"), t0}, alCons(i0, acc), alPut(taken, t0, true)}
	}
}

// local
func xaAirS3EmitCt(ct any, pfx any, valtbl any, taken any, acc any) any {
	if alEq(alHead(ct), alSym("var")) {
		return []any{ct, acc, taken}
	} else {
		ea := xaAirS3EmitCt1(nth(2, ct), alCat(pfx, "l"), valtbl, taken, acc)
		eb := xaAirS3EmitCt1(nth(3, ct), alCat(pfx, "r"), valtbl, nth(2, ea), nth(1, ea))
		t0 := xaAirOptLoopFreshBlk(pfx, "_c", 0, valtbl, nth(2, eb))
		i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, nth(1, ct), []any{nth(0, ea), nth(0, eb)}, nil, nil, nil)
		return []any{[]any{alSym("var"), t0}, alCons(i0, nth(1, eb)), alPut(nth(2, eb), t0, true)}
	}
}

// Try bit-exact `shl 3` cancellation on a `b1` comparison `(l.eq/ne/lt/le/gt/ge a b)`.
func xaAirS3TryCmp(ins any, op any, ds any, as any, defM any, uwM any, valtbl any, pfx any, taken any, acc any) any {
	if (!(alTruthy(xaAirS3CmpOpP(op)) &&
		pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(alStr(xaAirVParamType(alHead(ds))), "b1") &&
		pairp(as) &&
		pairp(alTail(as)) &&
		(alTail(alTail(as)) == nil))) {
		return nil
	} else {
		a0 := nth(0, as)
		a1 := nth(1, as)
		t0 := xaAirVOpTag(a0)
		t1 := xaAirVOpTag(a1)
		s0 := func() any { if alEq(t0, alSym("var")) { return xaAirS3Shl3Fit(xaAirVOpArg1(a0), defM, uwM, valtbl) }; return nil }()
		s1 := func() any { if alEq(t1, alSym("var")) { return xaAirS3Shl3Fit(xaAirVOpArg1(a1), defM, uwM, valtbl) }; return nil }()
		if ((!(s0 == nil)) && (!(s1 == nil))) {
			return []any{
				alCons(xaAirMkInst(
					ds,
					op,
					[]any{[]any{alSym("var"), s0}, []any{alSym("var"), s1}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					nil,
				), acc),
				taken,
			}
		} else if ((!(s0 == nil)) &&
			alEq(t1, alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
			((xaAirVOpArg1(a1) & 7) == 0)) {
			return []any{
				alCons(xaAirMkInst(
					ds,
					op,
					[]any{[]any{alSym("var"), s0}, []any{alSym("imm-i"), alShr(xaAirVOpArg1(a1), 3)}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					nil,
				), acc),
				taken,
			}
		} else if ((!(s1 == nil)) &&
			alEq(t0, alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
			((xaAirVOpArg1(a0) & 7) == 0)) {
			return []any{
				alCons(xaAirMkInst(
					ds,
					op,
					[]any{[]any{alSym("imm-i"), alShr(xaAirVOpArg1(a0), 3)}, []any{alSym("var"), s1}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					nil,
				), acc),
				taken,
			}
		} else if (alEq(t0, alSym("var")) &&
			alEq(t1, alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
			(xaAirVOpArg1(a1) >= 0) &&
			((xaAirVOpArg1(a1) & 7) == 0)) {
			ap := xaAirS3AndShl3(xaAirVOpArg1(a0), defM)
			if (!(ap == nil)) {
				ta := xaAirOptLoopFreshBlk(pfx, "_m", 0, valtbl, taken)
				ia := xaAirMkInst(
					[]any{[]any{ta, "i64"}},
					"l.and",
					[]any{[]any{alSym("var"), alHead(ap)}, []any{alSym("imm-i"), alTail(ap)}},
					nil,
					nil,
					nil,
				)
				ic := xaAirMkInst(
					ds,
					op,
					[]any{[]any{alSym("var"), ta}, []any{alSym("imm-i"), alShr(xaAirVOpArg1(a1), 3)}},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					nil,
				)
				return []any{alCons(ic, alCons(ia, acc)), alPut(taken, ta, true)}
			} else {
				ct := xaAirS3CmpTree(xaAirVOpArg1(a0), defM, uwM, valtbl, 2)
				if (ct == nil) {
					return nil
				} else {
					ec := xaAirS3EmitCt(ct, pfx, valtbl, taken, acc)
					ic := xaAirMkInst(
						ds,
						op,
						[]any{nth(0, ec), []any{alSym("imm-i"), alShr(xaAirVOpArg1(a1), 3)}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						nil,
					)
					return []any{alCons(ic, nth(1, ec)), nth(2, ec)}
				}
			}
		} else {
			return nil
		}
	}
}

// Map every proven immutable object-length load `(l.load i64 base 3/6)` (guaranteed `0 <= len < 2^56`) to its defining block index `b`.
func xaAirBpObjlenDefBlk(blocks []any, b int64, nb int64, valtbl any, m any) any {
	if (b >= nb) {
		return m
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirBpObjlenDefBlk(
			blocks,
			alWrap((b + 1)),
			nb,
			valtbl,
			xaAirBpObjlenInsts(insts, 0, alLen(insts), b, valtbl, m),
		)
	}
}

// local
func xaAirBpObjlenInsts(insts []any, i int64, n int64, b int64, valtbl any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		ok := alAnd(
			alEqual(alStr(xaAirInstOp(ins)), "l.load"),
			func() any {
				return alAnd(
					pairp(ds),
					func() any {
						return alAnd(
							(alTail(ds) == nil),
							func() any {
								return alAnd(
									alEqual(alStr(xaAirVParamType(alHead(ds))), "i64"),
									func() any {
										return xaAirOptLicmVecLenArgsP(as, valtbl)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirBpObjlenInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			valtbl,
			func() any { if alTruthy(ok) { return alPut(m, xaAirVDstName(alHead(ds)), b) }; return m }(),
		)
	}
}

// Match single-pred `B2` with no params and exactly `(x2 = l.add x K; c2 = l.ult x2 ln; br c2 B3 Trap)` (`1 <= K <= 16`).
// local
func xaAirBpMatchB2(blk any, x any, ln any, trap any) any {
	ps := xaAirBlkParams(blk)
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	if (pairp(ps) ||
		(!(alLen(insts) == 2)) ||
		(tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		i0 := alVecRef(insts, 0)
		i1 := alVecRef(insts, 1)
		d0 := xaAirInstDsts(i0)
		d1 := xaAirInstDsts(i1)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		tas := xaAirTermArgs(tm)
		if (alEqual(alStr(xaAirInstOp(i0)), "l.add") &&
			pairp(d0) &&
			(alTail(d0) == nil) &&
			(xaListLen(a0) == 2) &&
			alEq(xaAirVOpTag(nth(0, a0)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a0)), x) &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, a0)))) &&
			(xaAirVOpArg1(nth(1, a0)) >= 1) &&
			(xaAirVOpArg1(nth(1, a0)) <= 16) &&
			alEqual(alStr(xaAirInstOp(i1)), "l.ult") &&
			pairp(d1) &&
			(alTail(d1) == nil) &&
			(xaListLen(a1) == 2) &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a1)), xaAirVDstName(alHead(d0))) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a1)), ln) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(d1))) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, tas)) == nil) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil) &&
			alEqual(xaAirVOpArg1(nth(2, tas)), trap)) {
			return []any{
				xaAirVOpArg1(nth(1, a0)),
				xaAirVDstName(alHead(d0)),
				xaAirVDstName(alHead(d1)),
				xaAirVOpArg1(nth(1, tas)),
			}
		} else {
			return nil
		}
	}
}

// Insert forward-ordered `extras` (`(list ge dm lm)`) right after `ln`'s definition inside `insts`.
// local
func xaAirBpInsAfter(insts []any, i int64, n int64, ln any, extras any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		hit := (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), ln))
		return xaAirBpInsAfter(
			insts,
			alWrap((i + 1)),
			n,
			ln,
			extras,
			func() any { if alTruthy(hit) { return xaRevPrepend(extras, alCons(ins, acc)) }; return alCons(ins, acc) }(),
		)
	}
}

// Merge `(x <u len) && (x+K <u len)` same-trap checks (`len` from proven object-length load) into `(x <u max(len-K,0))`.
// local
func xaAirBpScan(blocks []any, b int64, nb int64, blkidx any, predCnt any, lenM any, valtbl any, taken any, limM any, insM any, edits any, chg any) any {
	if (b >= nb) {
		return []any{edits, insM, chg}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		tm := xaAirBlkTerm(blk)
		if ((n < 1) || (tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
			return xaAirBpScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				predCnt,
				lenM,
				valtbl,
				taken,
				limM,
				insM,
				edits,
				chg,
			)
		} else {
			last := alVecRef(insts, alWrap((n - 1)))
			ld := xaAirInstDsts(last)
			la := xaAirInstArgs(last)
			tas := xaAirTermArgs(tm)
			ok1 := (alEqual(alStr(xaAirInstOp(last)), "l.ult") &&
				pairp(ld) &&
				(alTail(ld) == nil) &&
				(xaListLen(la) == 2) &&
				alEq(xaAirVOpTag(nth(0, la)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, la)), alSym("var")) &&
				alHas(lenM, xaAirVOpArg1(nth(1, la))) &&
				(xaListLen(tas) == 3) &&
				alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(ld))) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(1, tas)) == nil) &&
				alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(2, tas)) == nil))
			b2id := func() any { if alTruthy(ok1) { return alGet(blkidx, xaAirVOpArg1(nth(1, tas))) }; return nil }()
			x := func() any { if alTruthy(ok1) { return xaAirVOpArg1(nth(0, la)) }; return nil }()
			ln := func() any { if alTruthy(ok1) { return xaAirVOpArg1(nth(1, la)) }; return nil }()
			trap := func() any { if alTruthy(ok1) { return xaAirVOpArg1(nth(2, tas)) }; return nil }()
			m2 := func() any { if ((!(b2id == nil)) && (!(b2id == b)) && alEqual(alGet(predCnt, b2id), 1)) { return xaAirBpMatchB2(alVecRef(blocks, b2id), x, ln, trap) }; return nil }()
			if ((m2 == nil) ||
				(!(alTruthy(xaAirSbbNoEscapeP(
					blocks,
					0,
					nb,
					alPut(map[any]any{}, b2id, true),
					alPut(alPut(map[any]any{}, nth(1, m2), true), nth(2, m2), true),
				))))) {
				return xaAirBpScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					predCnt,
					lenM,
					valtbl,
					taken,
					limM,
					insM,
					edits,
					chg,
				)
			} else {
				k := nth(0, m2)
				b3nm := nth(3, m2)
				lkey := alCat(ln, ":", alStr(k))
				hit := alGet(limM, lkey)
				lmNm := func() any { if (!(hit == nil)) { return hit }; return xaAirOptLoopFreshBlk(alCat("_bpl_", ln, "_"), "", k, valtbl, taken) }()
				geNm := func() any { if (!(hit == nil)) { return nil }; return xaAirOptLoopFreshBlk(alCat("_bpg_", ln, "_"), "", k, valtbl, alPut(taken, lmNm, true)) }()
				dmNm := func() any {
					if (!(hit == nil)) {
						return nil
					} else {
						return xaAirOptLoopFreshBlk(
							alCat("_bpd_", ln, "_"),
							"",
							k,
							valtbl,
							alPut(alPut(taken, lmNm, true), geNm, true),
						)
					}
				}()
				tk0 := func() any { if (!(hit == nil)) { return taken }; return alPut(alPut(alPut(taken, lmNm, true), geNm, true), dmNm, true) }()
				ncNm := xaAirOptLoopFreshBlk(alCat("_bpc_", alStr(b), "_"), "", k, valtbl, tk0)
				tk1 := alPut(tk0, ncNm, true)
				ex := func() any {
					if (!(hit == nil)) {
						return nil
					} else {
						return []any{
							xaAirMkInst(
								[]any{[]any{geNm, "b1"}},
								"l.uge",
								[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), k}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{dmNm, "i64"}},
								"l.sub",
								[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), k}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{lmNm, "i64"}},
								"l.select",
								[]any{[]any{alSym("var"), geNm}, []any{alSym("var"), dmNm}, []any{alSym("imm-i"), 0}},
								nil,
								nil,
								nil,
							),
						}
					}
				}()
				db := alGet(lenM, ln)
				insM1 := func() any { if (ex == nil) { return insM }; return alPut(insM, db, alCons(alCons(ln, ex), alGet(insM, db))) }()
				nlast := xaAirMkInst(
					[]any{[]any{ncNm, "b1"}},
					"l.ult",
					[]any{[]any{alSym("var"), x}, []any{alSym("var"), lmNm}},
					xaAirInstFacts(last),
					xaAirInstSrc(last),
					xaAirInstAttrs(last),
				)
				ninsts := xaAirListToVec(reverse(alCons(nlast, xaAirOptGvnPrefix(insts, 0, alWrap((n - 1)), nil))))
				ntm := xaAirMkTerm(
					"br",
					[]any{[]any{alSym("var"), ncNm}, []any{alSym("blk-ref"), b3nm, nil}, nth(2, tas)},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
				nblk := xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk))
				return xaAirBpScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					predCnt,
					lenM,
					valtbl,
					tk1,
					func() any { if (hit == nil) { return alPut(limM, lkey, lmNm) }; return limM }(),
					insM1,
					alPut(edits, b, nblk),
					true,
				)
			}
		}
	}
}

func xaAirBpApplyIns(insts any, pairs any) any {
	if (pairs == nil) {
		return insts
	} else {
		return xaAirBpApplyIns(
			xaAirBpInsAfter(insts, 0, alLen(insts), alHead(alHead(pairs)), alTail(alHead(pairs)), nil),
			alTail(pairs),
		)
	}
}

// local
func xaAirBpMerge(blocks []any, b int64, nb int64, edits any, insM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b0 := func() any { if alHas(edits, b) { return alGet(edits, b) }; return alVecRef(blocks, b) }()
		ps := alGet(insM, b)
		b1 := func() any {
			if (ps == nil) {
				return b0
			} else {
				return xaAirMkBlk(
					xaAirBlkId(b0),
					xaAirBlkName(b0),
					xaAirBlkParams(b0),
					xaAirBpApplyIns(xaAirBlkInsts(b0), ps),
					xaAirBlkTerm(b0),
					xaAirBlkAttrs(b0),
				)
			}
		}()
		return xaAirBpMerge(blocks, alWrap((b + 1)), nb, edits, insM, alCons(b1, acc))
	}
}

// Public entry: Merge consecutive `(x <u len) && (x+K <u len)` same-trap bounds checks on `-O2` functions.
func xaAirOptBcePairFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 3) {
			return fn
		} else {
			blkidx := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
			if (alLen(lenM) == 0) {
				return fn
			} else {
				predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
				r := xaAirBpScan(
					blocks,
					0,
					nb,
					blkidx,
					predCnt,
					lenM,
					vt,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					nil,
				)
				if (!(alTruthy(nth(2, r)))) {
					return fn
				} else {
					return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirBpMerge(blocks, 0, nb, nth(0, r), nth(1, r), nil)))
				}
			}
		}
	}
}

// Also expose `xa-air-r1-dom-p`, `xa-air-r1-pure-sink-op-p`, `xa-air-r1-no-val-args-p` for `xa_comp_mod_m4b_b.aln`.
func xaAirR1DomP(a int64, b int64, idom any, fuel int64) any {
	if (a == b) {
		return true
	} else if ((fuel <= 0) || (b <= 0)) {
		return nil
	} else {
		p := alGet(idom, b)
		if ((p == nil) || (p == b)) {
			return nil
		} else {
			return xaAirR1DomP(a, p, idom, alWrap((fuel - 1)))
		}
	}
}

// Minimum signed bit-width `w` (`1..61`) such that `k` lies in `[-2^(w-1), 2^(w-1)-1]` (requires fixnum `k`).
// local
func xaAirR1Ubits(u int64, w int64) int64 {
	if ((u <= 0) || (w >= 62)) {
		return w
	} else {
		return xaAirR1Ubits(alShr(u, 1), alWrap((w + 1)))
	}
}

// local
func xaAirR1ImmSw(k int64) int64 {
	if (k == 0) {
		return 1
	} else if (k > 0) {
		return alWrap((xaAirR1Ubits(k, 0) + 1))
	} else if (k == -1) {
		return 1
	} else {
		return alWrap((xaAirR1Ubits(alWrap((-1 - k)), 0) + 1))
	}
}

// Operand signed bit-width (`1..63`, or `64` if unknown/unbounded).
// local
func xaAirR1OpSw(opnd any, swM any) int64 {
	if alEq(xaAirVOpTag(opnd), alSym("imm-i")) {
		k := xaAirVOpArg1(opnd)
		if alTruthy(xaAirS3FixnumP(k)) {
			return xaAirR1ImmSw(k)
		} else {
			return 64
		}
	} else if alEq(xaAirVOpTag(opnd), alSym("var")) {
		w := alGet(swM, xaAirVOpArg1(opnd))
		if (w == nil) {
			return 64
		} else {
			return w
		}
	} else {
		return 64
	}
}

// True when operand is a proven multiple of 8 (`(val & 7) == 0`).
// local
func xaAirR1OpM8P(opnd any, m8M any) any {
	if alEq(xaAirVOpTag(opnd), alSym("imm-i")) {
		k := xaAirVOpArg1(opnd)
		return alAnd(xaAirS3FixnumP(k), func() any { return ((k & 7) == 0) })
	} else if alEq(xaAirVOpTag(opnd), alSym("var")) {
		return alHas(m8M, xaAirVOpArg1(opnd))
	} else {
		return nil
	}
}

// Collect single-dst defs (`def-m`), `(blk . idx)` (`dpos-m`), existing `(l.sar v 3)` lists (`s3e-m`), and shifted
// `(l.sar (l.add b 8*K) 3)` lists (`s3a-m`: `b -> (list (dn K blk idx) ...)`).
// local
func xaAirR1ScanBlk(insts []any, i int64, n int64, b int64, defM any, dposM any, s3eM any, s3aM any) any {
	if (i >= n) {
		return []any{defM, dposM, s3eM, s3aM}
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (!(pairp(ds) && (alTail(ds) == nil))) {
			return xaAirR1ScanBlk(insts, alWrap((i + 1)), n, b, defM, dposM, s3eM, s3aM)
		} else {
			dn := xaAirVDstName(alHead(ds))
			op := alStr(xaAirInstOp(ins))
			isS3 := (alEqual(op, "l.sar") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3))
			v0 := func() any { if alTruthy(isS3) { return xaAirVOpArg1(nth(0, as)) }; return nil }()
			s3e1 := func() any { if alTruthy(isS3) { return alPut(s3eM, v0, alCons([]any{dn, b, i}, alGet(s3eM, v0))) }; return s3eM }()
			ai := func() any { if alTruthy(isS3) { return alGet(defM, v0) }; return nil }()
			aas := func() any { if ((!(ai == nil)) && alEqual(alStr(xaAirInstOp(ai)), "l.add")) { return xaAirInstArgs(ai) }; return nil }()
			s3a1 := func() any {
				if ((xaListLen(aas) == 2) &&
					alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas)))) &&
					((xaAirVOpArg1(nth(1, aas)) & 7) == 0) &&
					(xaAirVOpArg1(nth(1, aas)) >= -1024) &&
					(xaAirVOpArg1(nth(1, aas)) <= 1024)) {
					bv := xaAirVOpArg1(nth(0, aas))
					return alPut(s3aM, bv, alCons([]any{dn, alShr(xaAirVOpArg1(nth(1, aas)), 3), b, i}, alGet(s3aM, bv)))
				} else {
					return s3aM
				}
			}()
			return xaAirR1ScanBlk(
				insts,
				alWrap((i + 1)),
				n,
				b,
				alPut(defM, dn, ins),
				alPut(dposM, dn, alCons(b, i)),
				s3e1,
				s3a1,
			)
		}
	}
}

func xaAirR1ScanBlks(blocks []any, b int64, nb int64, defM any, dposM any, s3eM any, s3aM any) any {
	if (b >= nb) {
		return []any{defM, dposM, s3eM, s3aM}
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirR1ScanBlk(insts, 0, alLen(insts), b, defM, dposM, s3eM, s3aM)
		return xaAirR1ScanBlks(blocks, alWrap((b + 1)), nb, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
	}
}

// Compute signed bit-width `sw` (`1..63`, else `64`) and `m8` flag for one `i64` instruction.
// local
func xaAirR1InstSwM8(op any, as any, swM any, m8M any, vt any) any {
	na := xaListLen(as)
	if (alEqual(op, "l.sext") && (na == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		ty := alStr(xaAirVValType(xaAirVOpArg1(nth(1, as)), vt))
		return alCons(func() any {
			if alEqual(ty, "i32") {
				return 32
			} else if alEqual(ty, "i16") {
				return 16
			} else if alEqual(ty, "i8") {
				return 8
			} else {
				return 64
			}
		}(), nil)
	} else if (alEqual(op, "l.zext") && (na == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
		ty := alStr(xaAirVValType(xaAirVOpArg1(nth(1, as)), vt))
		return alCons(func() any {
			if alEqual(ty, "i32") {
				return 33
			} else if alEqual(ty, "i16") {
				return 17
			} else if alEqual(ty, "i8") {
				return 9
			} else if alEqual(ty, "b1") {
				return 2
			} else {
				return 64
			}
		}(), nil)
	} else if (alEqual(op, "l.sar") &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		k := xaAirVOpArg1(nth(1, as))
		w0 := xaAirR1OpSw(nth(0, as), swM)
		return alCons(func() any {
			if ((k >= 1) && (k <= 63)) {
				w1 := alWrap((w0 - k))
				if (w1 < 1) {
					return 1
				} else {
					return w1
				}
			} else {
				return 64
			}
		}(), nil)
	} else if (alEqual(op, "l.shr") &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		k := xaAirVOpArg1(nth(1, as))
		return alCons(func() any { if ((k >= 2) && (k <= 63)) { return alWrap((65 - k)) }; return 64 }(), nil)
	} else if (alEqual(op, "l.val.bits") && (na == 1) && alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
		fs := xaAirVValFacts(xaAirVOpArg1(nth(0, as)), vt)
		isFix := xaAirOptTagsHasP(fs, "fix")
		rg := func() any { if alTruthy(isFix) { return xaAirOptBwRangeFact(fs) }; return nil }()
		sw := func() any {
			if ((!(rg == nil)) &&
				alTruthy(xaAirS3FixnumP(alHead(rg))) &&
				alTruthy(xaAirS3FixnumP(alTail(rg))) &&
				(alHead(rg) >= -1000000000000) &&
				(alTail(rg) <= 1000000000000)) {
				wa := xaAirR1ImmSw(alWrap((alHead(rg) * 8)))
				wb := xaAirR1ImmSw(alWrap((alTail(rg) * 8)))
				if (wa >= wb) {
					return wa
				} else {
					return wb
				}
			} else {
				return 64
			}
		}()
		return alCons(sw, isFix)
	} else if (alEqual(op, "l.mul") &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		k := xaAirVOpArg1(nth(1, as))
		wk := xaAirR1ImmSw(k)
		wa := xaAirR1OpSw(nth(0, as), swM)
		return alCons(func() any { if ((wa <= 62) && (alWrap((wa + wk)) <= 63)) { return alWrap((wa + wk)) }; return 64 }(), alOr(((k & 7) == 0), func() any { return xaAirR1OpM8P(nth(0, as), m8M) }))
	} else if ((alEqual(op, "l.rem") || alEqual(op, "l.urem")) &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		d := xaAirVOpArg1(nth(1, as))
		return alCons(func() any { if ((d >= 1) && (d <= 1073741823)) { return xaAirR1ImmSw(d) }; return 64 }(), nil)
	} else if (alEqual(op, "l.select") && (na == 3)) {
		wa := xaAirR1OpSw(nth(1, as), swM)
		wb := xaAirR1OpSw(nth(2, as), swM)
		m8 := alAnd(xaAirR1OpM8P(nth(1, as), m8M), func() any { return xaAirR1OpM8P(nth(2, as), m8M) })
		return alCons(func() any { if ((wa <= 63) && (wb <= 63)) { return func() any { if (wa >= wb) { return wa }; return wb }() }; return 64 }(), m8)
	} else if (alEqual(op, "l.shl") &&
		(na == 2) &&
		alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
		k := xaAirVOpArg1(nth(1, as))
		w0 := xaAirR1OpSw(nth(0, as), swM)
		return alCons(func() any { if ((k >= 1) && (k <= 30) && (alWrap((w0 + k)) <= 63)) { return alWrap((w0 + k)) }; return 64 }(), ((k >= 3) && (k <= 63)))
	} else if (alEqual(op, "l.and") && (na == 2)) {
		m8 := alOr(xaAirR1OpM8P(nth(0, as), m8M), func() any { return xaAirR1OpM8P(nth(1, as), m8M) })
		k1 := func() any {
			if (alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
				return xaAirVOpArg1(nth(1, as))
			} else {
				return -1
			}
		}()
		w := func() any {
			if (k1 >= 0) {
				return xaAirR1ImmSw(k1)
			} else {
				wa := xaAirR1OpSw(nth(0, as), swM)
				wb := xaAirR1OpSw(nth(1, as), swM)
				if ((wa <= 63) && (wb <= 63)) {
					if (wa >= wb) {
						return wa
					} else {
						return wb
					}
				} else {
					return 64
				}
			}
		}()
		return alCons(w, m8)
	} else if ((alEqual(op, "l.or") || alEqual(op, "l.xor")) && (na == 2)) {
		wa := xaAirR1OpSw(nth(0, as), swM)
		wb := xaAirR1OpSw(nth(1, as), swM)
		m8 := alAnd(xaAirR1OpM8P(nth(0, as), m8M), func() any { return xaAirR1OpM8P(nth(1, as), m8M) })
		return alCons(func() any { if ((wa <= 63) && (wb <= 63)) { return func() any { if (wa >= wb) { return wa }; return wb }() }; return 64 }(), m8)
	} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (na == 2)) {
		wa := xaAirR1OpSw(nth(0, as), swM)
		wb := xaAirR1OpSw(nth(1, as), swM)
		m8 := alAnd(xaAirR1OpM8P(nth(0, as), m8M), func() any { return xaAirR1OpM8P(nth(1, as), m8M) })
		return alCons(func() any { if ((wa <= 61) && (wb <= 61)) { return alWrap((func() any { if (wa >= wb) { return wa }; return wb }() + 1)) }; return 64 }(), m8)
	} else {
		return alCons(64, nil)
	}
}

// local
func xaAirR1PropBlk(insts []any, i int64, n int64, swM any, m8M any, vt any) any {
	if (i >= n) {
		return alCons(swM, m8M)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (!(pairp(ds) && (alTail(ds) == nil) && alEqual(alStr(xaAirVParamType(alHead(ds))), "i64"))) {
			return xaAirR1PropBlk(insts, alWrap((i + 1)), n, swM, m8M, vt)
		} else {
			dn := xaAirVDstName(alHead(ds))
			r := xaAirR1InstSwM8(alStr(xaAirInstOp(ins)), xaAirInstArgs(ins), swM, m8M, vt)
			w := alHead(r)
			m8 := alTail(r)
			old := alGet(swM, dn)
			sw1 := func() any { if ((w < 64) && ((old == nil) || (w < old))) { return alPut(swM, dn, w) }; return swM }()
			m81 := func() any { if alTruthy(m8) { return alPut(m8M, dn, true) }; return m8M }()
			return xaAirR1PropBlk(insts, alWrap((i + 1)), n, sw1, m81, vt)
		}
	}
}

func xaAirR1PropBlks(blocks []any, b int64, nb int64, swM any, m8M any, vt any) any {
	if (b >= nb) {
		return alCons(swM, m8M)
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirR1PropBlk(insts, 0, alLen(insts), swM, m8M, vt)
		return xaAirR1PropBlks(blocks, alWrap((b + 1)), nb, alHead(r), alTail(r), vt)
	}
}

// Collect per-block incoming `blk-ref` edge arg lists (`in-m`: `bid -> (list args ...)`), marking `'sw` if `sw-arm`.
// local
func xaAirR1InOps(tas any, blkidx any, inM any) any {
	if (tas == nil) {
		return inM
	} else {
		a := alHead(tas)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("blk-ref")) {
			tid := alGet(blkidx, xaAirVOpArg1(a))
			return xaAirR1InOps(
				alTail(tas),
				blkidx,
				func() any { if ((tid == nil) || alEq(alGet(inM, tid), alSym("sw"))) { return inM }; return alPut(inM, tid, alCons(xaAirVOpArg2(a), alGet(inM, tid))) }(),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			br := xaAirVOpArg2(a)
			tid := func() any { if alEq(xaAirVOpTag(br), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(br)) }; return nil }()
			return xaAirR1InOps(
				alTail(tas),
				blkidx,
				func() any { if (tid == nil) { return inM }; return alPut(inM, tid, alSym("sw")) }(),
			)
		} else {
			return xaAirR1InOps(alTail(tas), blkidx, inM)
		}
	}
}

func xaAirR1CollectIn(blocks []any, b int64, nb int64, blkidx any, inM any) any {
	if (b >= nb) {
		return inM
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirR1CollectIn(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (tm == nil) { return inM }; return xaAirR1InOps(xaAirTermArgs(tm), blkidx, inM) }(),
		)
	}
}

// Compute max signed width across all incoming edge args at param index `pi` (ignoring self-loops `arg == pnm`).
// local
func xaAirR1BparamSw(edges any, pi int64, pnm any, swM any, mx int64) int64 {
	if (edges == nil) {
		return mx
	} else {
		as := alHead(edges)
		a := func() any { if (pi < xaListLen(as)) { return nth(pi, as) }; return nil }()
		if (a == nil) {
			return 64
		} else if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pnm)) {
			return xaAirR1BparamSw(alTail(edges), pi, pnm, swM, mx)
		} else {
			w := xaAirR1OpSw(a, swM)
			if (w >= 64) {
				return 64
			} else {
				return xaAirR1BparamSw(
					alTail(edges),
					pi,
					pnm,
					swM,
					func() any { if (w > mx) { return w }; return mx }(),
				)
			}
		}
	}
}

// local
func xaAirR1PropBpsOne(ps any, pi int64, edges any, swM any) any {
	if (ps == nil) {
		return swM
	} else {
		p := alHead(ps)
		pnm := xaAirVDstName(p)
		pty := alStr(xaAirVParamType(p))
		if (!(alEqual(pty, "i64"))) {
			return xaAirR1PropBpsOne(alTail(ps), alWrap((pi + 1)), edges, swM)
		} else {
			w := xaAirR1BparamSw(edges, pi, pnm, swM, 0)
			return xaAirR1PropBpsOne(
				alTail(ps),
				alWrap((pi + 1)),
				edges,
				func() any { if ((w >= 1) && (w <= 63)) { return alPut(swM, pnm, w) }; return swM }(),
			)
		}
	}
}

func xaAirR1PropBparams(blocks []any, b int64, nb int64, inM any, swM any) any {
	if (b >= nb) {
		return swM
	} else {
		ps := xaAirBlkParams(alVecRef(blocks, b))
		es := alGet(inM, b)
		if ((b == 0) || (ps == nil) || (es == nil) || alEq(es, alSym("sw"))) {
			return xaAirR1PropBparams(blocks, alWrap((b + 1)), nb, inM, swM)
		} else {
			return xaAirR1PropBparams(blocks, alWrap((b + 1)), nb, inM, xaAirR1PropBpsOne(ps, 0, es, swM))
		}
	}
}

// Count total var uses (`1` vs `2` = multi-use) and per-block var use sets (`buse-m`: `bid -> map(var -> t)`).
// local
func xaAirR1UcntBargs(as any, ucnt any, bm any) any {
	if (as == nil) {
		return alCons(ucnt, bm)
	} else {
		a := alHead(as)
		if alEq(xaAirVOpTag(a), alSym("var")) {
			v := xaAirVOpArg1(a)
			c := alGet(ucnt, v)
			return xaAirR1UcntBargs(
				alTail(as),
				alPut(ucnt, v, func() any { if (c == nil) { return 1 }; return 2 }()),
				alPut(bm, v, true),
			)
		} else {
			return xaAirR1UcntBargs(alTail(as), ucnt, bm)
		}
	}
}

// local
func xaAirR1UcntOps(as any, ucnt any, bm any) any {
	if (as == nil) {
		return alCons(ucnt, bm)
	} else {
		a := alHead(as)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			v := xaAirVOpArg1(a)
			c := alGet(ucnt, v)
			return xaAirR1UcntOps(
				alTail(as),
				alPut(ucnt, v, func() any { if (c == nil) { return 1 }; return 2 }()),
				alPut(bm, v, true),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			r := xaAirR1UcntBargs(xaAirVOpArg2(a), ucnt, bm)
			return xaAirR1UcntOps(alTail(as), alHead(r), alTail(r))
		} else if alEq(tg, alSym("sw-arm")) {
			br := xaAirVOpArg2(a)
			r := func() any { if alEq(xaAirVOpTag(br), alSym("blk-ref")) { return xaAirR1UcntBargs(xaAirVOpArg2(br), ucnt, bm) }; return alCons(ucnt, bm) }()
			return xaAirR1UcntOps(alTail(as), alHead(r), alTail(r))
		} else {
			return xaAirR1UcntOps(alTail(as), ucnt, bm)
		}
	}
}

// local
func xaAirR1UcntInsts(insts []any, i int64, n int64, ucnt any, bm any) any {
	if (i >= n) {
		return alCons(ucnt, bm)
	} else {
		r := xaAirR1UcntOps(xaAirInstArgs(alVecRef(insts, i)), ucnt, bm)
		return xaAirR1UcntInsts(insts, alWrap((i + 1)), n, alHead(r), alTail(r))
	}
}

func xaAirR1UcntBlks(blocks []any, b int64, nb int64, ucnt any, buseM any) any {
	if (b >= nb) {
		return alCons(ucnt, buseM)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		r0 := xaAirR1UcntInsts(insts, 0, alLen(insts), ucnt, map[any]any{})
		r1 := func() any { if (tm == nil) { return r0 }; return xaAirR1UcntOps(xaAirTermArgs(tm), alHead(r0), alTail(r0)) }()
		return xaAirR1UcntBlks(blocks, alWrap((b + 1)), nb, alHead(r1), alPut(buseM, b, alTail(r1)))
	}
}

// Map `var -> single-pred true-branch block id` for `(br (l.ult var L) T F)` where `0 < L < 2^56` (`len-m` or imm).
// NOTE: `ult-m` is used strictly to prove `0 <= var < 2^56` (no 64-bit signed overflow on small `+k`), NEVER as an object bound!
// local
func xaAirR1CollectUlt(blocks []any, b int64, nb int64, blkidx any, predCnt any, lenM any, ultM any) any {
	if (b >= nb) {
		return ultM
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		tm := xaAirBlkTerm(blk)
		if ((n < 1) || (tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
			return xaAirR1CollectUlt(blocks, alWrap((b + 1)), nb, blkidx, predCnt, lenM, ultM)
		} else {
			last := alVecRef(insts, alWrap((n - 1)))
			ld := xaAirInstDsts(last)
			la := xaAirInstArgs(last)
			tas := xaAirTermArgs(tm)
			limOk := alAnd(
				(xaListLen(la) == 2),
				func() any {
					return alOr(
						(alEq(xaAirVOpTag(nth(1, la)), alSym("var")) && alHas(lenM, xaAirVOpArg1(nth(1, la)))),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(nth(1, la)), alSym("imm-i")),
								func() any {
									return alAnd(
										xaAirS3FixnumP(xaAirVOpArg1(nth(1, la))),
										func() any {
											return ((xaAirVOpArg1(nth(1, la)) > 0) && (xaAirVOpArg1(nth(1, la)) < 72057594037927936))
										},
									)
								},
							)
						},
					)
				},
			)
			ok := alAnd(
				alEqual(alStr(xaAirInstOp(last)), "l.ult"),
				func() any {
					return alAnd(
						pairp(ld),
						func() any {
							return alAnd(
								(alTail(ld) == nil),
								func() any {
									return alAnd(
										(xaListLen(la) == 2),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(nth(0, la)), alSym("var")),
												func() any {
													return alAnd(
														limOk,
														func() any {
															return ((xaListLen(tas) == 3) &&
																alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
																alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(ld))) &&
																alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))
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
			tid := func() any { if alTruthy(ok) { return alGet(blkidx, xaAirVOpArg1(nth(1, tas))) }; return nil }()
			vx := func() any { if alTruthy(ok) { return xaAirVOpArg1(nth(0, la)) }; return nil }()
			ult1 := func() any { if ((!(tid == nil)) && alEqual(alGet(predCnt, tid), 1) && (!(alHas(ultM, vx)))) { return alPut(ultM, vx, tid) }; return ultM }()
			return xaAirR1CollectUlt(blocks, alWrap((b + 1)), nb, blkidx, predCnt, lenM, ult1)
		}
	}
}

// True when `v` is proven `0 <= v < obj_len < 2^56` at block `b` via a dominating single-pred `l.ult` true branch.
// local
func xaAirR1UltDomP(v any, b int64, ultM any, idom any, nb int64) any {
	tb := alGet(ultM, v)
	return alAnd((!(tb == nil)), func() any { return xaAirR1DomP(tb, b, idom, nb) })
}

// Look up an existing dominating `(l.sar v 3)` result before `(b, idx)` without extending live ranges across unrelated blocks.
// local
func xaAirR1DomS3List(es any, b int64, idx int64, selfDn any, ctx any) any {
	if (es == nil) {
		return nil
	} else {
		e := alHead(es)
		dn := nth(0, e)
		db := nth(1, e)
		di := nth(2, e)
		idom := alVecRef(ctx, 4)
		nb := alVecRef(ctx, 6)
		buseM := alVecRef(ctx, 8)
		predCnt := alVecRef(ctx, 9)
		domOk := alAnd(
			(!(alEqual(dn, selfDn))),
			func() any {
				return func() any { if (db == b) { return (di < idx) }; return xaAirR1DomP(db, b, idom, nb) }()
			},
		)
		nearOk := ((db == b) ||
			(db == 0) ||
			alHas(alGet(buseM, b), dn) ||
			(alEqual(alGet(idom, b), db) && alEqual(alGet(predCnt, b), 1)))
		if (alTruthy(domOk) && alTruthy(nearOk)) {
			return dn
		} else {
			return xaAirR1DomS3List(alTail(es), b, idx, selfDn, ctx)
		}
	}
}

// local
func xaAirR1DomS3(v any, b int64, idx int64, selfDn any, ctx any) any {
	return xaAirR1DomS3List(alGet(alVecRef(ctx, 3), v), b, idx, selfDn, ctx)
}

// local
func xaAirR1DomS3aList(es any, k int64, b int64, idx int64, selfDn any, ctx any) any {
	if (es == nil) {
		return nil
	} else {
		e := alHead(es)
		s1 := nth(0, e)
		k1 := nth(1, e)
		db := nth(2, e)
		di := nth(3, e)
		dk := alWrap((k - k1))
		domOk := alAnd(
			(!(alEqual(s1, selfDn))),
			func() any {
				return func() any { if (db == b) { return (di < idx) }; return xaAirR1DomP(db, b, alVecRef(ctx, 4), alVecRef(ctx, 6)) }()
			},
		)
		if (alTruthy(domOk) &&
			(dk >= 1) &&
			(dk <= 16) &&
			alTruthy(xaAirR1UltDomP(s1, b, alVecRef(ctx, 5), alVecRef(ctx, 4), alVecRef(ctx, 6)))) {
			return []any{alSym("bin"), "l.add", []any{alSym("var"), s1}, []any{alSym("imm"), dk}}
		} else {
			return xaAirR1DomS3aList(alTail(es), k, b, idx, selfDn, ctx)
		}
	}
}

// Non-recursive depth-3 `(l.sar opnd 3)` planner (`ctx = [def-m sw-m m8-m s3e-m idom ult-m nb ucnt buse-m pred-cnt]`).
// local
func xaAirR1Plan0(opnd any, b int64, idx int64, selfDn any, ctx any, allowDom int64) any {
	if alEq(xaAirVOpTag(opnd), alSym("imm-i")) {
		k := xaAirVOpArg1(opnd)
		if alTruthy(xaAirS3FixnumP(k)) {
			return []any{alSym("imm"), alShr(k, 3)}
		} else {
			return nil
		}
	} else if alEq(xaAirVOpTag(opnd), alSym("var")) {
		v := xaAirVOpArg1(opnd)
		defM := alVecRef(ctx, 0)
		swM := alVecRef(ctx, 1)
		ins := alGet(defM, v)
		op := func() any { if (ins == nil) { return "" }; return alStr(xaAirInstOp(ins)) }()
		as := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
		if (alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
			x := xaAirVOpArg1(nth(0, as))
			k := xaAirVOpArg1(nth(1, as))
			wx := xaAirR1OpSw(nth(0, as), swM)
			if ((k == 3) && (wx <= 61)) {
				return []any{alSym("var"), x}
			} else if ((k > 3) && (k <= 60) && (alWrap((wx + k)) <= 64)) {
				return []any{alSym("shl"), x, alWrap((k - 3))}
			} else {
				return nil
			}
		} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			(xaListLen(as) == 2) &&
			alEqual(alGet(alVecRef(ctx, 7), v), 1) &&
			((alEq(xaAirVOpTag(nth(0, as)), alSym("var")) && alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) ||
				(alEqual(op, "l.add") &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var"))))) {
			swp := alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i"))
			vop := func() any { if alTruthy(swp) { return nth(1, as) }; return nth(0, as) }()
			iop := func() any { if alTruthy(swp) { return nth(0, as) }; return nth(1, as) }()
			ik := xaAirVOpArg1(iop)
			if (!(alTruthy(xaAirS3FixnumP(ik)) && ((ik & 7) == 0) && (ik >= -8388608) && (ik <= 8388608))) {
				return nil
			} else {
				bv := xaAirVOpArg1(vop)
				k := alShr(ik, 3)
				s := xaAirR1DomS3(bv, b, idx, selfDn, ctx)
				narrowOk := (alHas(alVecRef(ctx, 2), bv) && (xaAirR1OpSw(vop, alVecRef(ctx, 1)) <= 61))
				if ((!(s == nil)) &&
					(alTruthy(narrowOk) ||
						alTruthy(xaAirR1UltDomP(s, b, alVecRef(ctx, 5), alVecRef(ctx, 4), alVecRef(ctx, 6))))) {
					return []any{alSym("bin"), op, []any{alSym("var"), s}, []any{alSym("imm"), k}}
				} else if alEqual(op, "l.add") {
					return xaAirR1DomS3aList(alGet(alVecRef(ctx, 10), bv), k, b, idx, selfDn, ctx)
				} else {
					return nil
				}
			}
		} else if (allowDom == 1) {
			s := xaAirR1DomS3(v, b, idx, selfDn, ctx)
			if (s == nil) {
				return nil
			} else {
				return []any{alSym("var"), s}
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Allow 1-op bitwise `l.and`/`l.or`/`l.xor` of `(l.shl x 3)` + `(i 8*M)` unconditionally (even multi-use: same cost
// as `l.sar` and kills `l.shl`/`l.and` once all `l.sar`s fold!); multi-op / arithmetic trees require single-use `ucnt == 1`.
// local
func xaAirR1CheapBwP(op any, as any, ctx any) any {
	return alAnd(
		(alEqual(op, "l.and") || alEqual(op, "l.or") || alEqual(op, "l.xor")),
		func() any {
			return alAnd(
				(xaListLen(as) == 2),
				func() any {
					return alAnd(
						alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")),
						func() any {
							return alAnd(
								xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))),
								func() any {
									return (!(xaAirR1Shl3Var(nth(0, as), alVecRef(ctx, 0), alVecRef(ctx, 1)) == nil))
								},
							)
						},
					)
				},
			)
		},
	)
}

// local
func xaAirR1BinOkP(v any, op any, as any, ctx any) any {
	u := alGet(alVecRef(ctx, 7), v)
	return alAnd(
		(xaListLen(as) == 2),
		func() any {
			return alOr(
				xaAirR1CheapBwP(op, as, ctx),
				func() any {
					return alOr(
						alAnd(
							(!(u == nil)),
							func() any {
								return alAnd((u <= 4), func() any { return xaAirR1ShlImmAddP(op, as, ctx) })
							},
						),
						func() any {
							return alOr(
								((!(u == nil)) &&
									(u <= 4) &&
									(alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
									(!(xaAirR1Shl3Var(nth(0, as), alVecRef(ctx, 0), alVecRef(ctx, 1)) == nil)) &&
									(!(xaAirR1Shl3Var(nth(1, as), alVecRef(ctx, 0), alVecRef(ctx, 1)) == nil)) &&
									(xaAirR1OpSw(nth(0, as), alVecRef(ctx, 1)) <= 62) &&
									(xaAirR1OpSw(nth(1, as), alVecRef(ctx, 1)) <= 62)),
								func() any {
									return alAnd(
										alEqual(u, 1),
										func() any {
											return alOr(
												alEqual(op, "l.and"),
												func() any {
													return alOr(
														alEqual(op, "l.or"),
														func() any {
															return alOr(
																alEqual(op, "l.xor"),
																func() any {
																	return alAnd(
																		(alEqual(op, "l.add") || alEqual(op, "l.sub")),
																		func() any {
																			return alAnd(
																				xaAirR1OpM8P(nth(0, as), alVecRef(ctx, 2)),
																				func() any {
																					return alAnd(
																						xaAirR1OpM8P(nth(1, as), alVecRef(ctx, 2)),
																						func() any {
																							return ((xaAirR1OpSw(nth(0, as), alVecRef(ctx, 1)) <= 62) &&
																								(xaAirR1OpSw(nth(1, as), alVecRef(ctx, 1)) <= 62))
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
		},
	)
}

// local
func xaAirR1Plan1(opnd any, b int64, idx int64, selfDn any, ctx any, allowDom int64) any {
	p0 := xaAirR1Plan0(opnd, b, idx, selfDn, ctx, allowDom)
	if ((!(p0 == nil)) || (!(alEq(xaAirVOpTag(opnd), alSym("var"))))) {
		return p0
	} else {
		v := xaAirVOpArg1(opnd)
		ins := alGet(alVecRef(ctx, 0), v)
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (!(alTruthy(xaAirR1BinOkP(v, op, as, ctx)))) {
				return nil
			} else {
				pa := xaAirR1Plan0(nth(0, as), b, idx, selfDn, ctx, 1)
				if (pa == nil) {
					return nil
				} else {
					pb := xaAirR1Plan0(nth(1, as), b, idx, selfDn, ctx, 1)
					if (pb == nil) {
						return nil
					} else {
						return []any{alSym("bin"), op, pa, pb}
					}
				}
			}
		}
	}
}

// local
func xaAirR1Plan2(opnd any, b int64, idx int64, selfDn any, ctx any, allowDom int64) any {
	p0 := xaAirR1Plan1(opnd, b, idx, selfDn, ctx, allowDom)
	if ((!(p0 == nil)) || (!(alEq(xaAirVOpTag(opnd), alSym("var"))))) {
		return p0
	} else {
		v := xaAirVOpArg1(opnd)
		ins := alGet(alVecRef(ctx, 0), v)
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (!(alTruthy(xaAirR1BinOkP(v, op, as, ctx)))) {
				return nil
			} else {
				pa := xaAirR1Plan1(nth(0, as), b, idx, selfDn, ctx, 1)
				if (pa == nil) {
					return nil
				} else {
					pb := xaAirR1Plan1(nth(1, as), b, idx, selfDn, ctx, 1)
					if (pb == nil) {
						return nil
					} else {
						return []any{alSym("bin"), op, pa, pb}
					}
				}
			}
		}
	}
}

// local
func xaAirR1Plan3(opnd any, b int64, idx int64, selfDn any, ctx any) any {
	p0 := xaAirR1Plan2(opnd, b, idx, selfDn, ctx, 0)
	if ((!(p0 == nil)) || (!(alEq(xaAirVOpTag(opnd), alSym("var"))))) {
		return p0
	} else {
		v := xaAirVOpArg1(opnd)
		ins := alGet(alVecRef(ctx, 0), v)
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (!(alTruthy(xaAirR1BinOkP(v, op, as, ctx)))) {
				return nil
			} else {
				pa := xaAirR1Plan2(nth(0, as), b, idx, selfDn, ctx, 1)
				if (pa == nil) {
					return nil
				} else {
					pb := xaAirR1Plan2(nth(1, as), b, idx, selfDn, ctx, 1)
					if (pb == nil) {
						return nil
					} else {
						return []any{alSym("bin"), op, pa, pb}
					}
				}
			}
		}
	}
}

// Non-recursive depth-3 plan emitter.
// local
func xaAirR1Emit0(p any, pfx any, vt any, taken any, acc any) any {
	if alEq(alHead(p), alSym("var")) {
		return []any{[]any{alSym("var"), nth(1, p)}, acc, taken}
	} else if alEq(alHead(p), alSym("imm")) {
		return []any{[]any{alSym("imm-i"), nth(1, p)}, acc, taken}
	} else if alEq(alHead(p), alSym("shl")) {
		t0 := xaAirOptLoopFreshBlk(pfx, "_s", 0, vt, taken)
		i0 := xaAirMkInst(
			[]any{[]any{t0, "i64"}},
			"l.shl",
			[]any{[]any{alSym("var"), nth(1, p)}, []any{alSym("imm-i"), nth(2, p)}},
			nil,
			nil,
			nil,
		)
		return []any{[]any{alSym("var"), t0}, alCons(i0, acc), alPut(taken, t0, true)}
	} else {
		return nil
	}
}

// local
func xaAirR1Emit1(p any, pfx any, vt any, taken any, acc any) any {
	if (!(alEq(alHead(p), alSym("bin")))) {
		return xaAirR1Emit0(p, pfx, vt, taken, acc)
	} else {
		ea := xaAirR1Emit0(nth(2, p), alCat(pfx, "a"), vt, taken, acc)
		eb := xaAirR1Emit0(nth(3, p), alCat(pfx, "b"), vt, nth(2, ea), nth(1, ea))
		t0 := xaAirOptLoopFreshBlk(pfx, "_r", 0, vt, nth(2, eb))
		i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, nth(1, p), []any{nth(0, ea), nth(0, eb)}, nil, nil, nil)
		return []any{[]any{alSym("var"), t0}, alCons(i0, nth(1, eb)), alPut(nth(2, eb), t0, true)}
	}
}

// local
func xaAirR1Emit2(p any, pfx any, vt any, taken any, acc any) any {
	if (!(alEq(alHead(p), alSym("bin")))) {
		return xaAirR1Emit0(p, pfx, vt, taken, acc)
	} else {
		ea := xaAirR1Emit1(nth(2, p), alCat(pfx, "a"), vt, taken, acc)
		eb := xaAirR1Emit1(nth(3, p), alCat(pfx, "b"), vt, nth(2, ea), nth(1, ea))
		t0 := xaAirOptLoopFreshBlk(pfx, "_r", 0, vt, nth(2, eb))
		i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, nth(1, p), []any{nth(0, ea), nth(0, eb)}, nil, nil, nil)
		return []any{[]any{alSym("var"), t0}, alCons(i0, nth(1, eb)), alPut(nth(2, eb), t0, true)}
	}
}

// local
func xaAirR1Emit3(p any, pfx any, vt any, taken any, acc any) any {
	if (!(alEq(alHead(p), alSym("bin")))) {
		return xaAirR1Emit0(p, pfx, vt, taken, acc)
	} else {
		ea := xaAirR1Emit2(nth(2, p), alCat(pfx, "a"), vt, taken, acc)
		eb := xaAirR1Emit2(nth(3, p), alCat(pfx, "b"), vt, nth(2, ea), nth(1, ea))
		t0 := xaAirOptLoopFreshBlk(pfx, "_r", 0, vt, nth(2, eb))
		i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, nth(1, p), []any{nth(0, ea), nth(0, eb)}, nil, nil, nil)
		return []any{[]any{alSym("var"), t0}, alCons(i0, nth(1, eb)), alPut(nth(2, eb), t0, true)}
	}
}

// Emit top-level plan (up to 4 binary levels matching `plan3` wrapping `plan0`'s 1-level `bin`) into `ds`.
// local
func xaAirR1EmitTop(p any, ds any, ins any, pfx any, vt any, taken any, acc any) any {
	if alEq(alHead(p), alSym("var")) {
		return []any{
			alCons(xaAirMkInst(
				ds,
				"l.add",
				[]any{[]any{alSym("var"), nth(1, p)}, []any{alSym("imm-i"), 0}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
			taken,
		}
	} else if alEq(alHead(p), alSym("imm")) {
		return []any{
			alCons(xaAirMkInst(
				ds,
				"l.add",
				[]any{[]any{alSym("imm-i"), nth(1, p)}, []any{alSym("imm-i"), 0}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
			taken,
		}
	} else if alEq(alHead(p), alSym("shl")) {
		return []any{
			alCons(xaAirMkInst(
				ds,
				"l.shl",
				[]any{[]any{alSym("var"), nth(1, p)}, []any{alSym("imm-i"), nth(2, p)}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
			taken,
		}
	} else if alEq(alHead(p), alSym("bin")) {
		ea := xaAirR1Emit3(nth(2, p), alCat(pfx, "a"), vt, taken, acc)
		eb := xaAirR1Emit3(nth(3, p), alCat(pfx, "b"), vt, nth(2, ea), nth(1, ea))
		i0 := xaAirMkInst(
			ds,
			nth(1, p),
			[]any{nth(0, ea), nth(0, eb)},
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
		return []any{alCons(i0, nth(1, eb)), nth(2, eb)}
	} else {
		return nil
	}
}

// Match `v = (l.shl x (i 3))` where `sw(x) <= 61`, returning `x` else nil.
func xaAirR1Shl3Var(opnd any, defM any, swM any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		ins := alGet(defM, xaAirVOpArg1(opnd))
		if (ins == nil) {
			return nil
		} else {
			as := xaAirInstArgs(ins)
			if (alEqual(alStr(xaAirInstOp(ins)), "l.shl") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
				(xaAirR1OpSw(nth(0, as), swM) <= 61)) {
				return xaAirVOpArg1(nth(0, as))
			} else {
				return nil
			}
		}
	}
}

// Try folding constant positive index offset `(l.add x (i K))` into `l.loadx`/`l.storex` `disp` (`0 <= disp+S*K <= 255`).
// local
func xaAirR1TryMemdisp(ins any, op any, as any, b int64, ctx any) any {
	isLd := alEqual(op, "l.loadx")
	isSt := alEqual(op, "l.storex")
	na := xaListLen(as)
	if (!((alTruthy(isLd) && (na == 5)) || (alTruthy(isSt) && (na == 6)))) {
		return nil
	} else {
		idx := nth(2, as)
		sc := nth(3, as)
		dp := nth(4, as)
		if (!(alEq(xaAirVOpTag(idx), alSym("var")) &&
			alEq(xaAirVOpTag(sc), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(sc))) &&
			alEq(xaAirVOpTag(dp), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(dp))))) {
			return nil
		} else {
			s := xaAirVOpArg1(sc)
			d0 := xaAirVOpArg1(dp)
			dins := alGet(alVecRef(ctx, 0), xaAirVOpArg1(idx))
			dop := func() any { if (dins == nil) { return "" }; return alStr(xaAirInstOp(dins)) }()
			if ((dins == nil) ||
				(!(alEqual(dop, "l.add") || alEqual(dop, "l.sub"))) ||
				(!((s == 1) || (s == 2) || (s == 4) || (s == 8))) ||
				(d0 < 0)) {
				return nil
			} else {
				das := xaAirInstArgs(dins)
				if (!((xaListLen(das) == 2) &&
					((alEq(xaAirVOpTag(nth(0, das)), alSym("var")) &&
							alEq(xaAirVOpTag(nth(1, das)), alSym("imm-i")) &&
							alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, das))))) ||
						(alEqual(dop, "l.add") &&
							alEq(xaAirVOpTag(nth(0, das)), alSym("imm-i")) &&
							alEq(xaAirVOpTag(nth(1, das)), alSym("var")) &&
							alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, das)))))))) {
					return nil
				} else {
					swp := alEq(xaAirVOpTag(nth(0, das)), alSym("imm-i"))
					x := xaAirVOpArg1(func() any { if alTruthy(swp) { return nth(1, das) }; return nth(0, das) }())
					kraw := xaAirVOpArg1(func() any { if alTruthy(swp) { return nth(0, das) }; return nth(1, das) }())
					k := func() any { if alEqual(dop, "l.sub") { return alWrap((0 - kraw)) }; return kraw }()
					d1 := alWrap((d0 + alWrap((s * k))))
					if ((k >= -64) &&
						(k <= 128) &&
						(!(k == 0)) &&
						(d1 >= 0) &&
						(d1 <= 255) &&
						((xaAirR1OpSw([]any{alSym("var"), x}, alVecRef(ctx, 1)) <= 61) ||
							alTruthy(xaAirR1UltDomP(x, b, alVecRef(ctx, 5), alVecRef(ctx, 4), alVecRef(ctx, 6))))) {
						return xaAirMkInst(
							xaAirInstDsts(ins),
							op,
							func() any { if alTruthy(isLd) { return []any{nth(0, as), nth(1, as), []any{alSym("var"), x}, sc, []any{alSym("imm-i"), d1}} }; return []any{nth(0, as), nth(1, as), []any{alSym("var"), x}, sc, []any{alSym("imm-i"), d1}, nth(5, as)} }(),
							xaAirInstFacts(ins),
							xaAirInstSrc(ins),
							xaAirInstAttrs(ins),
						)
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Match `(l.shl x (i 3))` for ANY `i64` var `x` (mod-2^64 factor-of-8 extraction; no width guard needed when
// the outer `(l.shl ... 3)` + `(l.sar ... 3)` preserves exact 61-bit signed wrap).
// local
func xaAirR1RawShl3(opnd any, defM any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		ins := alGet(defM, xaAirVOpArg1(opnd))
		if ((ins == nil) || (!(alEqual(alStr(xaAirInstOp(ins)), "l.shl")))) {
			return nil
		} else {
			as := xaAirInstArgs(ins)
			if ((xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
				return nth(0, as)
			} else {
				return nil
			}
		}
	}
}

// Match single-use `(l.mul p (l.shl b 3))` or `(l.mul (l.shl b 3) p)` -> `(cons p b)`, else nil.
// local
func xaAirR1MulShl3(opnd any, defM any, ucnt any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		v := xaAirVOpArg1(opnd)
		ins := func() any { if alEqual(alGet(ucnt, v), 1) { return alGet(defM, v) }; return nil }()
		if ((ins == nil) || (!(alEqual(alStr(xaAirInstOp(ins)), "l.mul")))) {
			return nil
		} else {
			as := xaAirInstArgs(ins)
			if (!(xaListLen(as) == 2)) {
				return nil
			} else {
				s1 := xaAirR1RawShl3(nth(1, as), defM)
				s0 := xaAirR1RawShl3(nth(0, as), defM)
				if (!(s1 == nil)) {
					return alCons(nth(0, as), s1)
				} else if (!(s0 == nil)) {
					return alCons(nth(1, as), s0)
				} else {
					return nil
				}
			}
		}
	}
}

// True when every reference to `v` in `blocks` is `(l.sar (var v) (i 3))` (so rewriting every `(l.sar v 3)` kills `v`).
// local
func xaAirR1OpUsesVP(ops any, v any) bool {
	if (ops == nil) {
		return nil
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if (alEq(tg, alSym("var")) && alEqual(xaAirVOpArg1(o), v)) {
			return true
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR1OpUsesVP(xaAppendFast(xaAirVOpArg2(o), alTail(ops)), v)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirR1OpUsesVP(alCons(xaAirVOpArg2(o), alTail(ops)), v)
		} else {
			return xaAirR1OpUsesVP(alTail(ops), v)
		}
	}
}

// local
func xaAirR1AllSar3Iv(iv []any, i int64, n int64, v any) bool {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(iv, i)
		as := xaAirInstArgs(ins)
		if (!(alTruthy(xaAirR1OpUsesVP(as, v)))) {
			return xaAirR1AllSar3Iv(iv, alWrap((i + 1)), n, v)
		} else if (alEqual(alStr(xaAirInstOp(ins)), "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), v) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR1AllSar3Iv(iv, alWrap((i + 1)), n, v)
		} else {
			return nil
		}
	}
}

// local
func xaAirR1AllSar3Blks(blocks []any, b int64, nb int64, v any, buseM any) bool {
	if (b >= nb) {
		return true
	} else {
		bm := alGet(buseM, b)
		if ((bm == nil) || (!(alHas(bm, v)))) {
			return xaAirR1AllSar3Blks(blocks, alWrap((b + 1)), nb, v, buseM)
		} else {
			blk := alVecRef(blocks, b)
			iv := xaAirBlkInsts(blk)
			tm := xaAirBlkTerm(blk)
			if (alTruthy(xaAirR1AllSar3Iv(iv, 0, alLen(iv), v)) &&
				((tm == nil) || (!(alTruthy(xaAirR1OpUsesVP(xaAirTermArgs(tm), v)))))) {
				return xaAirR1AllSar3Blks(blocks, alWrap((b + 1)), nb, v, buseM)
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Factor `(l.add/l.sub (l.mul p (l.shl b 3)) (l.shl c 3))` IN PLACE into `(l.shl (l.add/l.sub (l.mul p b) c) 3)`
// whenever every use of the destination is `(l.sar v 3)`. Unconditionally bit-exact mod 2^64, keeps `b`/`c` live
// ranges local (zero added register pressure across blocks!), and eliminates both inner `l.shl 3`s.
// local
func xaAirR1TryFmaShl3(op any, as any, ds any, ins any, pfx any, blocks []any, ctx any, vt any, taken any, acc any) any {
	if (!((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
		(xaListLen(as) == 2) &&
		pairp(ds) &&
		(alTail(ds) == nil) &&
		(xaAirInstFacts(ins) == nil))) {
		return nil
	} else {
		defM := alVecRef(ctx, 0)
		ucnt := alVecRef(ctx, 7)
		v := xaAirVDstName(alHead(ds))
		m0 := xaAirR1MulShl3(nth(0, as), defM, ucnt)
		c1 := func() any { if (!(m0 == nil)) { return xaAirR1RawShl3(nth(1, as), defM) }; return nil }()
		m1 := func() any { if ((c1 == nil) && alEqual(op, "l.add")) { return xaAirR1MulShl3(nth(1, as), defM, ucnt) }; return nil }()
		c0 := func() any { if (!(m1 == nil)) { return xaAirR1RawShl3(nth(0, as), defM) }; return nil }()
		m := func() any { if (!(c1 == nil)) { return m0 }; return m1 }()
		c := func() any { if (!(c1 == nil)) { return c1 }; return c0 }()
		if ((c == nil) ||
			(!(alTruthy(xaAirR1AllSar3Blks(blocks, 0, alVecRef(ctx, 6), v, alVecRef(ctx, 8)))))) {
			return nil
		} else {
			tm := xaAirOptLoopFreshBlk(pfx, "_fm", 0, vt, taken)
			t1 := alPut(taken, tm, true)
			ta := xaAirOptLoopFreshBlk(pfx, "_fa", 0, vt, t1)
			t2 := alPut(t1, ta, true)
			im := xaAirMkInst([]any{[]any{tm, "i64"}}, "l.mul", []any{alHead(m), alTail(m)}, nil, nil, nil)
			ia := xaAirMkInst([]any{[]any{ta, "i64"}}, op, []any{[]any{alSym("var"), tm}, c}, nil, nil, nil)
			is := xaAirMkInst(
				ds,
				"l.shl",
				[]any{[]any{alSym("var"), ta}, []any{alSym("imm-i"), 3}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return []any{alCons(is, alCons(ia, alCons(im, acc))), t2}
		}
	}
}

// Rewrite instructions of one block for R1-A (`sar3`, `fma-shl3`, `cmp-shl3`, `loadx/storex` disp fold).
// local
func xaAirR1RwInsts(insts []any, i int64, n int64, b int64, blocks []any, ctx any, vt any, taken any, subM any, acc any, chg any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), taken, subM, chg}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		md := xaAirR1TryMemdisp(ins, op, as, b, ctx)
		if (!(md == nil)) {
			return xaAirR1RwInsts(
				insts,
				alWrap((i + 1)),
				n,
				b,
				blocks,
				ctx,
				vt,
				taken,
				subM,
				alCons(md, acc),
				true,
			)
		} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2)) {
			fma := xaAirR1TryFmaShl3(
				op,
				as,
				ds,
				ins,
				alCat("_r1f_", alStr(b), "_", alStr(i)),
				blocks,
				ctx,
				vt,
				taken,
				acc,
			)
			if (fma == nil) {
				return xaAirR1RwInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					ctx,
					vt,
					taken,
					subM,
					alCons(ins, acc),
					chg,
				)
			} else {
				return xaAirR1RwInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					ctx,
					vt,
					nth(1, fma),
					subM,
					nth(0, fma),
					true,
				)
			}
		} else if (alEqual(op, "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			plan := xaAirR1Plan3(nth(0, as), b, i, xaAirVDstName(alHead(ds)), ctx)
			if (plan == nil) {
				return xaAirR1RwInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					ctx,
					vt,
					taken,
					subM,
					alCons(ins, acc),
					chg,
				)
			} else {
				em := xaAirR1EmitTop(plan, ds, ins, alCat("_r1s_", alStr(b), "_", alStr(i)), vt, taken, acc)
				sm1 := func() any { if alEq(alHead(plan), alSym("var")) { return alPut(subM, xaAirVDstName(alHead(ds)), []any{alSym("var"), nth(1, plan)}) }; return subM }()
				return xaAirR1RwInsts(insts, alWrap((i + 1)), n, b, blocks, ctx, vt, nth(1, em), sm1, nth(0, em), true)
			}
		} else if (alTruthy(xaAirS3CmpOpP(op)) && pairp(ds) && (alTail(ds) == nil) && (xaListLen(as) == 2)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			defM := alVecRef(ctx, 0)
			swM := alVecRef(ctx, 1)
			m8M := alVecRef(ctx, 2)
			s0 := xaAirR1Shl3Var(a0, defM, swM)
			s1 := xaAirR1Shl3Var(a1, defM, swM)
			d1 := func() any {
				if ((!(s0 == nil)) &&
					(s1 == nil) &&
					alEq(xaAirVOpTag(a1), alSym("var")) &&
					alHas(m8M, xaAirVOpArg1(a1))) {
					return xaAirR1DomS3(xaAirVOpArg1(a1), b, i, "", ctx)
				} else {
					return nil
				}
			}()
			d0 := func() any {
				if ((!(s1 == nil)) &&
					(s0 == nil) &&
					alEq(xaAirVOpTag(a0), alSym("var")) &&
					alHas(m8M, xaAirVOpArg1(a0))) {
					return xaAirR1DomS3(xaAirVOpArg1(a0), b, i, "", ctx)
				} else {
					return nil
				}
			}()
			nins := func() any {
				if ((!(s0 == nil)) && (!(s1 == nil))) {
					return xaAirMkInst(
						ds,
						op,
						[]any{[]any{alSym("var"), s0}, []any{alSym("var"), s1}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						nil,
					)
				} else if (!(d1 == nil)) {
					return xaAirMkInst(
						ds,
						op,
						[]any{[]any{alSym("var"), s0}, []any{alSym("var"), d1}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						nil,
					)
				} else if (!(d0 == nil)) {
					return xaAirMkInst(
						ds,
						op,
						[]any{[]any{alSym("var"), d0}, []any{alSym("var"), s1}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						nil,
					)
				} else if ((!(s0 == nil)) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
					((xaAirVOpArg1(a1) & 7) == 0)) {
					return xaAirMkInst(
						ds,
						op,
						[]any{[]any{alSym("var"), s0}, []any{alSym("imm-i"), alShr(xaAirVOpArg1(a1), 3)}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						nil,
					)
				} else if ((!(s1 == nil)) &&
					alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
					((xaAirVOpArg1(a0) & 7) == 0)) {
					return xaAirMkInst(
						ds,
						op,
						[]any{[]any{alSym("imm-i"), alShr(xaAirVOpArg1(a0), 3)}, []any{alSym("var"), s1}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						nil,
					)
				} else {
					return nil
				}
			}()
			if (nins == nil) {
				return xaAirR1RwInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					ctx,
					vt,
					taken,
					subM,
					alCons(ins, acc),
					chg,
				)
			} else {
				return xaAirR1RwInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					blocks,
					ctx,
					vt,
					taken,
					subM,
					alCons(nins, acc),
					true,
				)
			}
		} else {
			return xaAirR1RwInsts(
				insts,
				alWrap((i + 1)),
				n,
				b,
				blocks,
				ctx,
				vt,
				taken,
				subM,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// local
func xaAirR1RwBlks(blocks []any, b int64, nb int64, ctx any, vt any, taken any, subM any, acc any, chg any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), subM, chg}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirR1RwInsts(insts, 0, alLen(insts), b, blocks, ctx, vt, taken, subM, nil, nil)
		nblk := func() any {
			if alTruthy(nth(3, r)) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirR1RwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			ctx,
			vt,
			nth(1, r),
			nth(2, r),
			alCons(nblk, acc),
			alOr(chg, func() any { return nth(3, r) }),
		)
	}
}

// Public entry R1-A: Signed-width-aware depth-3 sar3/shl3/cmp/loadx-disp optimizer (2 rounds to expose disp folds).
// local
func xaAirOptR1Sar3Once(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	pri := func() any { if (nb <= 1) { return []any{map[any]any{}, []any{0}, alPut(map[any]any{}, 0, 0)} }; return xaAirOptBlksPri(blocks, blkidx) }()
	idom := nth(2, pri)
	sc := xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
	inM := xaAirR1CollectIn(blocks, 0, nb, blkidx, map[any]any{})
	p1 := xaAirR1PropBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, vt)
	sw1b := xaAirR1PropBparams(blocks, 0, nb, inM, alHead(p1))
	p2 := xaAirR1PropBlks(blocks, 0, nb, sw1b, alTail(p1), vt)
	sw2b := xaAirR1PropBparams(blocks, 0, nb, inM, alHead(p2))
	lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
	predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
	ultM := xaAirR1CollectUlt(blocks, 0, nb, blkidx, predCnt, lenM, map[any]any{})
	ur := xaAirR1UcntBlks(blocks, 0, nb, map[any]any{}, map[any]any{})
	ctx := []any{
		nth(0, sc),
		sw2b,
		alTail(p2),
		nth(2, sc),
		idom,
		ultM,
		nb,
		alHead(ur),
		alTail(ur),
		predCnt,
		nth(3, sc),
	}
	res := xaAirR1RwBlks(blocks, 0, nb, ctx, vt, map[any]any{}, map[any]any{}, nil, nil)
	if (!(alTruthy(nth(2, res)))) {
		return fn
	} else {
		blks1 := nth(0, res)
		sm := nth(1, res)
		blks2 := func() any { if (alLen(sm) == 0) { return blks1 }; return xaAirOptApplySubstBlks(blks1, 0, nb, sm, nil) }()
		return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, blks2))
	}
}

// Factor `(l.sar (l.add/l.sub v (i 8*K)) 3)` when `sw(v) <= 61` and `m8(v)` and `v` has `>= 2` such shifted uses
// and no dominating `(l.sar v 3)` yet: insert ONE `(= _r2s_v (l.sar v 3))` right after `v`'s definition so R1-A
// immediately collapses every `lea + sar` into constant `l.loadx`/`l.storex` displacements!
// local
func xaAirR2S3fInBlkP(es any, db any) any {
	if ((es == nil) || (db == nil)) {
		return nil
	} else if (nth(1, alHead(es)) == db) {
		return true
	} else {
		return xaAirR2S3fInBlkP(alTail(es), db)
	}
}

// local
func xaAirR2S3fCount(blocks []any, b int64, nb int64, defM any, swM any, m8M any, s3eM any, defbM any, postP any, cntM any) any {
	if (b >= nb) {
		return cntM
	} else {
		return xaAirR2S3fCount(
			blocks,
			alWrap((b + 1)),
			nb,
			defM,
			swM,
			m8M,
			s3eM,
			defbM,
			postP,
			xaAirR2S3fCinsts(
				xaAirBlkInsts(alVecRef(blocks, b)),
				0,
				alLen(xaAirBlkInsts(alVecRef(blocks, b))),
				defM,
				swM,
				m8M,
				s3eM,
				defbM,
				postP,
				cntM,
			),
		)
	}
}

// local
func xaAirR2S3fCmpVar(op any, as any, defM any, swM any, m8M any) any {
	if (!(alTruthy(xaAirS3CmpOpP(op)) && (xaListLen(as) == 2))) {
		return nil
	} else {
		a0 := nth(0, as)
		a1 := nth(1, as)
		if ((!(xaAirR1Shl3Var(a0, defM, swM) == nil)) &&
			alEq(xaAirVOpTag(a1), alSym("var")) &&
			alHas(m8M, xaAirVOpArg1(a1)) &&
			alTruthy(func() any {
				di := alGet(defM, xaAirVOpArg1(a1))
				return ((!(di == nil)) && alEqual(alStr(xaAirInstOp(di)), "l.val.bits"))
			}())) {
			return xaAirVOpArg1(a1)
		} else if ((!(xaAirR1Shl3Var(a1, defM, swM) == nil)) &&
			alEq(xaAirVOpTag(a0), alSym("var")) &&
			alHas(m8M, xaAirVOpArg1(a0)) &&
			alTruthy(func() any {
				di := alGet(defM, xaAirVOpArg1(a0))
				return ((!(di == nil)) && alEqual(alStr(xaAirInstOp(di)), "l.val.bits"))
			}())) {
			return xaAirVOpArg1(a0)
		} else {
			return nil
		}
	}
}

// local
func xaAirR2S3fCinsts(insts []any, i int64, n int64, defM any, swM any, m8M any, s3eM any, defbM any, postP any, cntM any) any {
	if (i >= n) {
		return cntM
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ok := (alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3))
		di := func() any { if alTruthy(ok) { return alGet(defM, xaAirVOpArg1(nth(0, as))) }; return nil }()
		dop := func() any { if (di == nil) { return "" }; return alStr(xaAirInstOp(di)) }()
		das := func() any { if (di == nil) { return nil }; return xaAirInstArgs(di) }()
		bv := func() any {
			if ((alEqual(dop, "l.add") || alEqual(dop, "l.sub")) &&
				(xaListLen(das) == 2) &&
				alEq(xaAirVOpTag(nth(0, das)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, das)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, das)))) &&
				((xaAirVOpArg1(nth(1, das)) & 7) == 0)) {
				return xaAirVOpArg1(nth(0, das))
			} else if (alEqual(dop, "l.add") &&
				(xaListLen(das) == 2) &&
				alEq(xaAirVOpTag(nth(0, das)), alSym("imm-i")) &&
				alEq(xaAirVOpTag(nth(1, das)), alSym("var")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, das)))) &&
				((xaAirVOpArg1(nth(0, das)) & 7) == 0)) {
				return xaAirVOpArg1(nth(1, das))
			} else {
				return nil
			}
		}()
		bv2 := func() any {
			if ((bv == nil) && (alEqual(dop, "l.add") || alEqual(dop, "l.sub")) && (xaListLen(das) == 2)) {
				if (alEq(xaAirVOpTag(nth(0, das)), alSym("var")) &&
					(!(xaAirR1Shl3Var(nth(1, das), defM, swM) == nil)) &&
					alTruthy(func() any {
						bi := alGet(defM, xaAirVOpArg1(nth(0, das)))
						return ((!(bi == nil)) && alEqual(alStr(xaAirInstOp(bi)), "l.val.bits"))
					}())) {
					return xaAirVOpArg1(nth(0, das))
				} else if (alEqual(dop, "l.add") &&
					alEq(xaAirVOpTag(nth(1, das)), alSym("var")) &&
					(!(xaAirR1Shl3Var(nth(0, das), defM, swM) == nil)) &&
					alTruthy(func() any {
						bi := alGet(defM, xaAirVOpArg1(nth(1, das)))
						return ((!(bi == nil)) && alEqual(alStr(xaAirInstOp(bi)), "l.val.bits"))
					}())) {
					return xaAirVOpArg1(nth(1, das))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		cv := func() any { if ((bv == nil) && (bv2 == nil)) { return xaAirR2S3fCmpVar(op, as, defM, swM, m8M) }; return nil }()
		tv := func() any {
			if (!(bv == nil)) {
				return bv
			} else if (!(bv2 == nil)) {
				return bv2
			} else {
				return cv
			}
		}()
		dp := func() any { if (tv == nil) { return nil }; return alGet(defbM, tv) }()
		noS3 := func() any { if alTruthy(postP) { return (pairp(dp) && (!(alTruthy(xaAirR2S3fInBlkP(alGet(s3eM, tv), alHead(dp)))))) }; return (alGet(s3eM, tv) == nil) }()
		good := alAnd(
			(!(tv == nil)),
			func() any {
				return alAnd(
					noS3,
					func() any {
						return (alHas(m8M, tv) && ((!(cv == nil)) || (xaAirR1OpSw([]any{alSym("var"), tv}, swM) <= 61)))
					},
				)
			},
		)
		w := func() any { if (bv == nil) { return 2 }; return 1 }()
		c1 := func() any {
			if alTruthy(good) {
				old := alGet(cntM, tv)
				return alPut(cntM, tv, func() any { if (old == nil) { return w }; return alWrap((old + w)) }())
			} else {
				return cntM
			}
		}()
		return xaAirR2S3fCinsts(insts, alWrap((i + 1)), n, defM, swM, m8M, s3eM, defbM, postP, c1)
	}
}

// local
func xaAirR2S3fInsBlk(insts []any, i int64, n int64, wantM any, vt any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		hit := ((!(dn == nil)) && alHas(wantM, dn))
		if (!alTruthy(hit)) {
			return xaAirR2S3fInsBlk(insts, alWrap((i + 1)), n, wantM, vt, alCons(ins, acc), chg)
		} else {
			snm := alGet(wantM, dn)
			sins := xaAirMkInst(
				[]any{[]any{snm, "i64"}},
				"l.sar",
				[]any{[]any{alSym("var"), dn}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			return xaAirR2S3fInsBlk(insts, alWrap((i + 1)), n, wantM, vt, alCons(sins, alCons(ins, acc)), true)
		}
	}
}

// local
func xaAirR2S3fBlks(blocks []any, b int64, nb int64, wantM any, vt any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		blk := alVecRef(blocks, b)
		r := xaAirR2S3fInsBlk(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), wantM, vt, nil, nil)
		nbk := func() any {
			if alTruthy(alTail(r)) {
				return xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirR2S3fBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			wantM,
			vt,
			alCons(nbk, acc),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// local
func xaAirR2S3fWant(ks any, cntM any, vt any, taken any, m any) any {
	if (ks == nil) {
		return m
	} else {
		k := alHead(ks)
		if (alGet(cntM, k) >= 2) {
			snm := xaAirOptLoopFreshBlk(alCat("_r2s_", k), "", 0, vt, taken)
			return xaAirR2S3fWant(alTail(ks), cntM, vt, alPut(taken, snm, true), alPut(m, k, snm))
		} else {
			return xaAirR2S3fWant(alTail(ks), cntM, vt, taken, m)
		}
	}
}

// local
func xaAirR2S3FactorFn(fn any, postP any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	vt := xaAirFnValtbl(fn)
	sc := xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
	p1 := xaAirR1PropBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, vt)
	cntM := xaAirR2S3fCount(
		blocks,
		0,
		nb,
		nth(0, sc),
		alHead(p1),
		alTail(p1),
		nth(2, sc),
		nth(1, sc),
		postP,
		map[any]any{},
	)
	wantM := xaAirR2S3fWant(mapKeys(cntM), cntM, vt, map[any]any{}, map[any]any{})
	if (alLen(wantM) == 0) {
		return fn
	} else {
		r := xaAirR2S3fBlks(blocks, 0, nb, wantM, vt, nil, nil)
		if alTruthy(alTail(r)) {
			return xaAirOptRebuildFn(fn, alHead(r))
		} else {
			return fn
		}
	}
}

func xaAirOptR1Sar3FnEx(fn any, postP any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f0 := xaAirR2S3FactorFn(fn, postP)
		f1 := xaAirOptR1Sar3Once(f0)
		if (alEq(f1, f0) && alEq(f0, fn)) {
			return fn
		} else {
			return xaAirOptR1Sar3Once(f1)
		}
	}
}

func xaAirOptR1Sar3Fn(fn any) any {
	return xaAirOptR1Sar3FnEx(fn, nil)
}

