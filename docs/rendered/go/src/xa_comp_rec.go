// [Alien pure view (go) | 280 fns, 0 structs | 0 effectful]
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

// Lowercased head name of a record type form (`"record"`, `"!record"` or the Wave-T18 borrow `"&record"`), else nil, so callers can test a raw
// annotation without parsing it.
func xaRecHeadName(typ any) any {
	if (pairp(typ) && symbolp(alHead(typ)) && (!(alHead(typ) == nil))) {
		s := stringDowncase(alStr(alHead(typ)))
		if (alEqual(s, "record") || alEqual(s, "!record") || alEqual(s, "&record")) {
			return s
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when a raw type annotation is a `(record ...)`, `(!record ...)` or `(&record ...)` form.
func xaRecTypeP(typ any) any {
	return (!(xaRecHeadName(typ) == nil))
}

// True when a raw type annotation is the unique (FBIP) record form `(!record ...)`.
func xaRecUniqueP(typ any) any {
	return alEqual(xaRecHeadName(typ), "!record")
}

// True for every byte a record key may carry: printable, and none of the reader's delimiters, so a key always
// survives the canonical `format-sexp` round trip unchanged.
func xaRecKeyByteOkP(c any) any {
	return ((c > 32) &&
		(c < 127) &&
		(!(alEqual(c, 40))) &&
		(!(alEqual(c, 41))) &&
		(!(alEqual(c, 124))) &&
		(!(alEqual(c, 34))) &&
		(!(alEqual(c, 39))) &&
		(!(alEqual(c, 59))) &&
		(!(alEqual(c, 96))) &&
		(!(alEqual(c, 92))))
}

// Scans the bytes of a key name from index `i`, failing on the first byte `xa-rec-key-byte-ok-p` rejects.
func xaRecKeyCharsOkP(s any, i any) any {
	if (i >= alLen(s)) {
		return true
	} else if alTruthy(xaRecKeyByteOkP(alAt(s, i))) {
		return xaRecKeyCharsOkP(s, (i + 1))
	} else {
		return nil
	}
}

// Print name of a keyword symbol usable as a record key (`:host`), else nil. The reader already folded the
// case, so the name is the exact runtime key.
func xaRecKwName(x any) any {
	if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		s := alStr(x)
		if ((alLen(s) >= 2) && alEqual(alAt(s, 0), 58) && alTruthy(xaRecKeyCharsOkP(s, 1))) {
			return s
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when symbol `x` is spelled `nm` (case-insensitively), used for the `&open` and `:opt` markers.
func xaRecSymIsP(x any, nm any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), nm))
}

// Byte-wise lexicographic `<` on strings, the canonical field order (no string comparison builtin exists in
// Stage-0).
func xaRecStrLt(a any, b any) any {
	return xaRecStrLtAt(a, b, 0)
}

// Worker of `xa-rec-str-lt` comparing from byte `i`.
func xaRecStrLtAt(a any, b any, i any) any {
	if (i >= alLen(b)) {
		return nil
	} else if (i >= alLen(a)) {
		return true
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xaRecStrLtAt(a, b, (i + 1))
	}
}

// Inserts field `f` (`(key req rawT)`) into the key-sorted field list `xs`, rebuilding the prefix in `pre`.
func xaRecInsertField(f any, xs any, pre any) any {
	if (xs == nil) {
		return xaRevPrepend(pre, []any{f})
	} else if alTruthy(xaRecStrLt(alHead(f), alHead(alHead(xs)))) {
		return xaRevPrepend(pre, alCons(f, xs))
	} else {
		return xaRecInsertField(f, alTail(xs), alCons(alHead(xs), pre))
	}
}

// Raises the malformed-field diagnostic of Section 4.8 for record field item `it`.
func xaRecMalformed(it any) any {
	panic(alCat("Type error: malformed record field ", alCat(formatSexp(it), ", expected (:key T) or (:key :opt T)")))
}

// Parses one field item into `(key req rawT)`, rejecting malformed shapes and non-keyword keys.
func xaRecParseField(it any) any {
	if ((pairp(it) == nil) || (xaProperListP(it) == nil)) {
		return xaRecMalformed(it)
	} else {
		n := xaListLen(it)
		k := alHead(it)
		if ((!(alEqual(n, 2))) && (!(alEqual(n, 3) && alTruthy(xaRecSymIsP(nth(1, it), ":opt"))))) {
			return xaRecMalformed(it)
		} else if (xaRecKwName(k) == nil) {
			panic(alCat("Type error: record key must be a keyword symbol, got ", formatSexp(k)))
		} else if alEqual(n, 2) {
			return []any{xaRecKwName(k), true, nth(1, it)}
		} else {
			return []any{xaRecKwName(k), nil, nth(2, it)}
		}
	}
}

// Validates the tail after `&open`: nothing, or one plain row-variable symbol, and nothing after it.
func xaRecParseOpenTail(rest any) any {
	if (rest == nil) {
		return nil
	} else if ((alTail(rest) == nil) &&
		symbolp(alHead(rest)) &&
		(!(alHead(rest) == nil)) &&
		(!(alEq(alHead(rest), true))) &&
		(xaRecKwName(alHead(rest)) == nil) &&
		(alLen(alStr(alHead(rest))) > 0) &&
		(!(alEqual(alAt(alStr(alHead(rest)), 0), 38))) &&
		(!(alEqual(alAt(alStr(alHead(rest)), 0), 33)))) {
		return stringDowncase(alStr(alHead(rest)))
	} else {
		panic("Type error: &open must end a record type")
	}
}

// Adds field `f` to the key-descending field list `rfs`: one `cons` when its key follows every key so far (the
// canonical, already sorted order every record code is printed in), else an insertion at its place.
func xaRecPushField(f any, rfs any) any {
	if ((rfs == nil) || alTruthy(xaRecStrLt(alHead(alHead(rfs)), alHead(f)))) {
		return alCons(f, rfs)
	} else {
		return reverse(xaRecInsertField(f, reverse(rfs), nil))
	}
}

// Walks the items of a record form into sorted fields, rejecting duplicate keys and a misplaced `&open`;
// returns `(fields open-p rowvar)`. `rfs` holds the fields in descending key order, so a canonical record code
// parses in one pass instead of an insertion per field.
func xaRecParseItems(items any, rfs any, seen any) any {
	if (items == nil) {
		return []any{reverse(rfs), nil, nil}
	} else if (pairp(items) == nil) {
		panic("Type error: malformed record type")
	} else if alTruthy(xaRecSymIsP(alHead(items), "&open")) {
		return []any{reverse(rfs), true, xaRecParseOpenTail(alTail(items))}
	} else {
		f := xaRecParseField(alHead(items))
		k := alHead(f)
		if (!(xaSbHasP(k, seen) == nil)) {
			panic(alCat("Type error: duplicate record key ", k))
		} else {
			return xaRecParseItems(alTail(items), xaRecPushField(f, rfs), xaAvlPut(k, true, seen))
		}
	}
}

// Parses a record type form into `(fields open-p rowvar unique-p)`; `fields` is sorted by key and each field is
// `(key required-p raw-type)`.
func xaRecParse(typ any) any {
	r := xaRecParseItems(alTail(typ), nil, nil)
	return []any{nth(0, r), nth(1, r), nth(2, r), xaRecUniqueP(typ)}
}

// Field list of a parsed record.
func xaRecPFields(pr any) any {
	return nth(0, pr)
}

// Open flag of a parsed record.
func xaRecPOpen(pr any) any {
	return nth(1, pr)
}

// Row variable name (lowercase) of a parsed record, or nil.
func xaRecPRow(pr any) any {
	return nth(2, pr)
}

// Maximum record nesting depth (Section 4.1).
func xaRecDepthLim() any {
	return 16
}

// Raises the nesting-depth diagnostic once `depth` exceeds the limit.
func xaRecChkDepth(depth any) any {
	if (depth > xaRecDepthLim()) {
		panic("Type error: record type nests deeper than 16 levels")
	} else {
		return true
	}
}

// Key names of a field list, in order.
func xaRecFieldKeys(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		return xaRecFieldKeys(alTail(fields), alCons(alHead(alHead(fields)), acc))
	}
}

// Joins key names with `", "` for diagnostics (`:host, :port`).
func xaRecJoinKeys(ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else if alEqual(acc, "") {
		return xaRecJoinKeys(alTail(ks), alHead(ks))
	} else {
		return xaRecJoinKeys(alTail(ks), alCat(acc, alCat(", ", alHead(ks))))
	}
}

// Lowercased symbol of `x` (nil and `t` kept), the spelling every declaration table is keyed by.
func xaRecLowSym(x any) any {
	if (x == nil) {
		return nil
	} else if alEq(x, true) {
		return true
	} else {
		return alSym(stringDowncase(alStr(x)))
	}
}

// True when a lowercase type name is a type parameter in the normalization context `tpctx`
// (`(stbl isstypes tpset allow_alltp)`), so the canonical form erases it to `any`.
func xaRecTparamP(low any, tpctx any) any {
	return alAnd(
		(!(tpctx == nil)),
		func() any {
			return alOr(
				((!(nth(2, tpctx) == nil)) && (!(xaSbHasP(low, nth(2, tpctx)) == nil))),
				func() any {
					return alAnd(nth(3, tpctx), func() any { return xaAllTparamsTypeP(low, nth(0, tpctx), nth(1, tpctx)) })
				},
			)
		},
	)
}

// Canonical form of a type symbol: lowercased, a type parameter erased to `any`.
func xaRecCanonSym(x any, tpctx any) any {
	if ((x == nil) || alEq(x, true)) {
		return x
	} else {
		low := stringDowncase(alStr(x))
		if alTruthy(xaRecTparamP(low, tpctx)) {
			return alSym("any")
		} else {
			return alSym(low)
		}
	}
}

// Canonical form of any type expression: records canonicalized (sorted fields, row erased to `&open`),
// symbols lowercased, `(struct X)` unwrapped, quoted singletons kept, other applications mapped.
func xaRecCanon(typ any, tpctx any, depth any) any {
	if alTruthy(xaRecTypeP(typ)) {
		return xaRecCanonRec(typ, tpctx, (depth + 1))
	} else if symbolp(typ) {
		return xaRecCanonSym(typ, tpctx)
	} else if (pairp(typ) &&
		symbolp(alHead(typ)) &&
		alTruthy(xaRecSymIsP(alHead(typ), "quote")) &&
		pairp(alTail(typ))) {
		return []any{alSym("quote"), xaRecLowSym(nth(1, typ))}
	} else if (pairp(typ) &&
		alTruthy(xaRecSymIsP(alHead(typ), "struct")) &&
		pairp(alTail(typ)) &&
		symbolp(nth(1, typ))) {
		return xaRecCanonSym(nth(1, typ), tpctx)
	} else if (!(xaVecnParse(typ) == nil)) {
		pr := xaVecnParse(typ)
		if alEqual(nth(0, pr), "vec") {
			return []any{
				xaRecLowSym(alHead(typ)),
				alHead(xaRecCanonList([]any{nth(1, pr)}, tpctx, depth, nil)),
				xaRecLowSymOr(nth(2, pr)),
			}
		} else {
			return []any{xaRecLowSym(alHead(typ)), xaRecLowSymOr(nth(2, pr))}
		}
	} else if (pairp(typ) && alTruthy(xaProperListP(typ))) {
		return xaRecCanonList(typ, tpctx, depth, nil)
	} else {
		return typ
	}
}

// A length argument kept verbatim (lowercased when it is a symbolic length parameter, never erased: the shared
// length guard needs its name).
func xaRecLowSymOr(x any) any {
	if symbolp(x) {
		return xaRecLowSym(x)
	} else {
		return x
	}
}

// Maps `xa-rec-canon` over the elements of a type application.
func xaRecCanonList(xs any, tpctx any, depth any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaRecCanonList(alTail(xs), tpctx, depth, alCons(xaRecCanon(alHead(xs), tpctx, depth), acc))
	}
}

// Canonical field entries `(:k T)` / `(:k :opt T)` of a sorted field list.
func xaRecCanonFields(fields any, tpctx any, depth any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		f := alHead(fields)
		k := alSym(alHead(f))
		ct := xaRecCanon(nth(2, f), tpctx, depth)
		return xaRecCanonFields(
			alTail(fields),
			tpctx,
			depth,
			alCons(func() any { if alTruthy(nth(1, f)) { return []any{k, ct} }; return []any{k, alSym(":opt"), ct} }(), acc),
		)
	}
}

// Canonical form of one record type at nesting `depth`: `(record <sorted fields> [&open])`, uniqueness dropped
// (ownership is tracked separately) and the row variable erased.
func xaRecCanonRec(typ any, tpctx any, depth any) any {
	_d := xaRecChkDepth(depth)
	pr := xaRecParse(typ)
	fs := xaRecCanonFields(xaRecPFields(pr), tpctx, depth, nil)
	return alCons(alSym("record"), func() any { if alTruthy(xaRecPOpen(pr)) { return xaAppendFast(fs, []any{alSym("&open")}) }; return fs }())
}

// Mono code `"rec:<canon>"` of a record type under normalization context `tpctx`.
func xaRecCode(typ any, tpctx any) any {
	return alCat("rec:", formatSexp(xaRecCanonRec(typ, tpctx, 1)))
}

// True for a mono code naming a record (`"rec:<canon>"`).
func xaTypRecCodeP(c any) any {
	return alAnd(
		stringp(c),
		func() any {
			return alAnd((alLen(c) >= 4), func() any { return stringEqAt(c, 0, "rec:") })
		},
	)
}

// True for mono codes every map operation accepts: plain `"map"` and any record code (records are maps).
func xaTypMapLikeP(c any) any {
	return alOr(alEqual(c, "map"), func() any { return xaTypRecCodeP(c) })
}

// Canonical text of a record code (the part after `"rec:"`).
func xaRecCodeCanon(c any) any {
	return alSub(c, 4, alLen(c))
}

// True for a byte that ends a canonical token.
func xaRecRdDelimP(c any) any {
	return (alEqual(c, 32) || alEqual(c, 40) || alEqual(c, 41) || alEqual(c, 10) || alEqual(c, 9))
}

// Index just past the token starting at `i` (a `|...|` token runs to its closing bar).
func xaRecRdTokEnd(s any, i any, n any) any {
	if (i >= n) {
		return n
	} else if alTruthy(xaRecRdDelimP(alAt(s, i))) {
		return i
	} else {
		return xaRecRdTokEnd(s, (i + 1), n)
	}
}

// Index just past the closing `|` of a barred symbol whose opening bar is at `i - 1`.
func xaRecRdBarEnd(s any, i any, n any) any {
	if (i >= n) {
		return n
	} else if alEqual(alAt(s, i), 124) {
		return (i + 1)
	} else {
		return xaRecRdBarEnd(s, (i + 1), n)
	}
}

// True when token text is an optionally signed decimal integer.
func xaRecRdIntP(tk any, i any) any {
	if (i >= alLen(tk)) {
		return (i > func() any { if alEqual(alAt(tk, 0), 45) { return 1 }; return 0 }())
	} else if (alEqual(i, 0) && alEqual(alAt(tk, 0), 45)) {
		return xaRecRdIntP(tk, 1)
	} else if ((alAt(tk, i) >= 48) && (alAt(tk, i) <= 57)) {
		return xaRecRdIntP(tk, (i + 1))
	} else {
		return nil
	}
}

// Datum of one canonical token: an integer, `nil`, `t`, or a symbol.
func xaRecRdAtom(tk any) any {
	if alEqual(tk, "nil") {
		return nil
	} else if alEqual(tk, "t") {
		return true
	} else if alTruthy(xaRecRdIntP(tk, 0)) {
		if alEqual(alAt(tk, 0), 45) {
			return (0 - xaParseUintStr(alSub(tk, 1, alLen(tk)), 0, 0))
		} else {
			return xaParseUintStr(tk, 0, 0)
		}
	} else {
		return alSym(tk)
	}
}

// Reads the token at `i` into `(datum . next-index)`, handling `|...|` symbols.
func xaRecRdToken(s any, i any, n any) any {
	if alEqual(alAt(s, i), 124) {
		e := xaRecRdBarEnd(s, (i + 1), n)
		return alCons(alSym(alSub(s, (i + 1), (e - 1))), e)
	} else {
		e := xaRecRdTokEnd(s, i, n)
		return alCons(xaRecRdAtom(alSub(s, i, e)), e)
	}
}

// Explicit-stack reader of a canonical type string printed by `format-sexp` (lists, symbols, integers and
// `'sym` singletons): `cur` is the reversed current list and `stk` the enclosing ones.
func xaRecRdLoop(s any, i any, n any, cur any, stk any) any {
	if (i >= n) {
		return alHead(cur)
	} else if alTruthy(xaRecRdDelimP(alAt(s, i))) {
		if alEqual(alAt(s, i), 40) {
			return xaRecRdLoop(s, (i + 1), n, nil, alCons(cur, stk))
		} else if alEqual(alAt(s, i), 41) {
			return xaRecRdLoop(s, (i + 1), n, alCons(reverse(cur), alHead(stk)), alTail(stk))
		} else {
			return xaRecRdLoop(s, (i + 1), n, cur, stk)
		}
	} else if alEqual(alAt(s, i), 39) {
		tr := xaRecRdToken(s, (i + 1), n)
		return xaRecRdLoop(s, alTail(tr), n, alCons([]any{alSym("quote"), alHead(tr)}, cur), stk)
	} else {
		tr := xaRecRdToken(s, i, n)
		return xaRecRdLoop(s, alTail(tr), n, alCons(alHead(tr), cur), stk)
	}
}

// Canonical record tree `(record ...)` of a record mono code.
func xaRecCodeTree(c any) any {
	s := xaRecCodeCanon(c)
	return xaRecRdLoop(s, 0, alLen(s), nil, nil)
}

// Mono code of a canonical field type: records become their own `"rec:"` code, everything else normalizes
// through `xa-norm-type-in` without a declaration table (canonical types carry no aliases or parameters).
func xaRecFieldCode(ct any) any {
	return xaNormTypeIn(ct, nil, nil, xaRecLenNames([]any{ct}, nil), nil)
}

// Set of the symbolic length names a canonical type mentions (every length slot of a length-indexed vector),
// declared for `xa-norm-type-in` so a field's `(f64-vec n)` keeps its shared-length descriptor.
func xaRecLenNames(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (pairp(alHead(stk)) == nil) {
		return xaRecLenNames(alTail(stk), acc)
	} else {
		x := alHead(stk)
		pr := xaVecnParse(x)
		nm := func() any { if (pr == nil) { return nil }; return xaVecnLenSymName(nth(2, pr)) }()
		return xaRecLenNames(
			xaRevPrependSafe(x, alTail(stk)),
			func() any { if (nm == nil) { return acc }; return xaAvlPut(nm, true, acc) }(),
		)
	}
}

// FNV-1a 32-bit hash of string `s` from byte `i`, in pure fixnum arithmetic (no runtime hash builtin is
// involved, so cold bootstrap is unaffected).
func xaRecFnv32Loop(s any, i any, h any) any {
	if (i >= alLen(s)) {
		return h
	} else {
		return xaRecFnv32Loop(s, (i + 1), (((h ^ alAt(s, i)) * 16777619) & 4294967295))
	}
}

// FNV-1a 32 of `s`.
func xaRecFnv32(s any) any {
	return xaRecFnv32Loop(s, 0, 2166136261)
}

// Lowercase hex digit of nibble `d`.
func xaRecHexDigit(d any) any {
	if (d < 10) {
		return alStr(d)
	} else {
		return alSub("abcdef", (d - 10), (d - 9))
	}
}

// Eight lowercase hex digits of a 32-bit value.
func xaRecHex8(h any, i any, acc any) any {
	if (i >= 8) {
		return acc
	} else {
		return xaRecHex8(alShr(h, 4), (i + 1), alCat(xaRecHexDigit((h & 15)), acc))
	}
}

// Default unit-local predicate name `__xa_recg_<8 hex FNV-1a of canon>` of a record code.
func xaRecDefaultPredName(c any) any {
	return alCat("__xa_recg_", xaRecHex8(xaRecFnv32(xaRecCodeCanon(c)), 0, ""))
}

// Predicate name of record code `c` in this unit: the collision-resolved name `xa-rec-cmod-add-preds` recorded in
// the struct-type table, else the default name.
func xaRecPredName(c any, cmod any) any {
	tt := func() any { if (cmod == nil) { return nil }; return xaCmodTyptbl(cmod) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	hit := func() any { if (st == nil) { return nil }; return xaSbGetVal(alCat(" ?recg:", c), st) }()
	if stringp(hit) {
		return hit
	} else {
		return xaRecDefaultPredName(c)
	}
}

// Guard of one field value bound to `__air_rv`, or nil when the field type carries no runtime check. Mode
// `'inline` (lambda guards, built before module lowering) expands nested records inline; mode `'cmod` calls the
// unit's predicates for nested records.
func xaRecFieldGuard(fc any, mode any, ctx any) any {
	if (alEqual(fc, 0) || (fc == nil) || alEqual(fc, "bool")) {
		return nil
	} else if alEq(mode, alSym("inline")) {
		return xaInlineTypeGuardCore(alSym("__air_rv"), fc, ctx)
	} else {
		return alOr(
			xaAirLCmodStructGuardExpr(alSym("__air_rv"), fc, ctx),
			func() any {
				return xaAirLCmodMemberGuardExpr(alSym("__air_rv"), fc, ctx)
			},
		)
	}
}

// `(let ((__air_rv (__xa_b_map-get v 'k))) g)`: reads field `k` once for its value guard.
func xaRecFieldRead(v any, qk any, g any) any {
	return []any{alSym("let"), []any{[]any{alSym("__air_rv"), []any{alSym("__xa_b_map-get"), v, qk}}}, g}
}

// Builds the conjuncts of a record guard over `v` for the sorted canonical fields, then the closed-record
// exactness test; `nreq` counts required keys and `opts` collects optional quoted keys.
func xaRecGuardFields(fields any, v any, mode any, ctx any, acc any, nreq any, opts any, openP any) any {
	if (fields == nil) {
		return reverse(func() any { if alTruthy(openP) { return acc }; return alCons(xaRecExactGuard(v, nreq, opts), acc) }())
	} else {
		f := alHead(fields)
		qk := []any{alSym("quote"), alSym(alHead(f))}
		req := nth(1, f)
		fc := xaRecFieldCode(nth(2, f))
		g := xaRecFieldGuard(fc, mode, ctx)
		if alTruthy(req) {
			return xaRecGuardFields(
				alTail(fields),
				v,
				mode,
				ctx,
				func() any {
					if (g == nil) {
						return alCons([]any{alSym("__xa_b_map-has"), v, qk}, acc)
					} else if alTruthy(xaRecNonnilCodeP(fc)) {
						return alCons(xaRecFieldRead(v, qk, g), acc)
					} else {
						return alCons(xaRecFieldRead(v, qk, g), alCons([]any{alSym("__xa_b_map-has"), v, qk}, acc))
					}
				}(),
				(nreq + 1),
				opts,
				openP,
			)
		} else {
			return xaRecGuardFields(
				alTail(fields),
				v,
				mode,
				ctx,
				func() any { if (g == nil) { return acc }; return alCons([]any{alSym("if"), []any{alSym("__xa_b_map-has"), v, qk}, xaRecFieldRead(v, qk, g), true}, acc) }(),
				nreq,
				alCons(qk, opts),
				openP,
			)
		}
	}
}

// True for a field type code whose runtime guard rejects `nil` (so a missing key, which `map-get` reads as `nil`, fails
// it): the non-nullable primitive kinds, records, and the plain-vector shapes (structs, tuples, `pvec`, length-indexed
// vectors), each of whose checks starts with a kind test `nil` never passes. `sym`, `list`, `bool`, `any`, symbol
// literals, `opt:` codes and unions may accept `nil` and keep their separate `map-has` presence test.
func xaRecNonnilCodeP(fc any) any {
	if alEqual(fc, 1) {
		return true
	} else if (!stringp(fc)) {
		return nil
	} else if alTruthy(xaTypRecCodeP(fc)) {
		return true
	} else if (((alLen(fc) >= 7) && alTruthy(stringEqAt(fc, 0, "struct:"))) ||
		((alLen(fc) >= 4) && alTruthy(stringEqAt(fc, 0, "tup:"))) ||
		alEqual(fc, "pvec")) {
		return true
	} else if (!(xaAirLVnSpec(fc) == nil)) {
		return true
	} else {
		return xaAirLCmodInStrListP(
			fc,
			[]any{
				"i64",
				"int",
				"integer",
				"num",
				"number",
				"f64",
				"str",
				"pair",
				"fn",
				"vec",
				"map",
				"slice",
				"strbuf",
				"ext-bytes",
				"mut-bytes",
				"pid",
				"future",
				"i64-vec",
				"f64-vec",
				"f32-vec",
				"i32-vec",
				"u8-vec",
			},
		)
	}
}

// Exactness conjunct of a closed record: the map holds exactly the required keys plus the present optional ones.
func xaRecExactGuard(v any, nreq any, opts any) any {
	return []any{alSym("__xa_b_fx="), []any{alSym("__xa_b_map-len"), v}, xaRecExactCount(v, nreq, opts)}
}

// Expected `map-len` expression: `nreq` plus one for every present optional key.
func xaRecExactCount(v any, acc any, opts any) any {
	if (opts == nil) {
		return acc
	} else {
		return xaRecExactCount(
			v,
			[]any{
				alSym("__xa_b_fx+"),
				acc,
				[]any{alSym("if"), []any{alSym("__xa_b_map-has"), v, alHead(opts)}, 1, 0},
			},
			alTail(opts),
		)
	}
}

// Mono-pass type of `(get r ':k)` on a record-coded `r`: the field's code when it is a required singleton symbol
// or closed symbol union (what Wave-T12 exhaustive `case` reads), else `0`. Other field codes are not trusted
// here, since `-O2` reads mono types and an unguarded binder could hold an unvalidated map under
// `--no-typecheck`; symbol types enable no unchecked operation.
func xaRecMonoGet(c any, k any) any {
	if (xaTypRecCodeP(c) == nil) {
		return 0
	} else {
		f := xaRecFieldOf(xaRecCodeFields(c), k)
		if ((f == nil) || (nth(1, f) == nil)) {
			return 0
		} else {
			fc := xaRecFieldCode(nth(2, f))
			if (xaSymMembersMono(fc) == nil) {
				return 0
			} else {
				return fc
			}
		}
	}
}

// Field of key `k` in a parsed field list, or nil.
func xaRecFieldOf(fields any, k any) any {
	if (fields == nil) {
		return nil
	} else if alEqual(alHead(alHead(fields)), k) {
		return alHead(fields)
	} else {
		return xaRecFieldOf(alTail(fields), k)
	}
}

// Parsed record `(fields open-p rowvar unique-p)` of a record code: one canonical read and one in-order field pass
// (xa-rec-push-field), shared by the field, open-flag and guard readers below.
func xaRecCodeParse(c any) any {
	return xaRecParse(xaRecCodeTree(c))
}

// Parsed field list `((key req canonT) ...)` of a record code (already sorted canonically).
func xaRecCodeFields(c any) any {
	return xaRecPFields(xaRecCodeParse(c))
}

// Open flag of a record code.
func xaRecCodeOpenP(c any) any {
	return xaRecPOpen(xaRecCodeParse(c))
}

// Runtime guard AST of record code `c` over variable `v` (Section 4.6): `mapp`, each required key present with
// a valid value, each present optional key valid, and exactness for closed records. Only shadow-proof
// `__xa_b_*` aliases and the reserved `__air_rv` temporary are referenced.
func xaRecGuardAst(v any, c any, mode any, ctx any) any {
	pr := xaRecCodeParse(c)
	return alCons(alSym("and"), alCons([]any{alSym("__xa_b_mapp"), v}, xaRecGuardFields(xaRecPFields(pr), v, mode, ctx, nil, 0, nil, xaRecPOpen(pr))))
}

// Parameter or field guard of record code `c` in a lowered unit: one call to the unit's predicate.
func xaRecPredCall(v any, c any, cmod any) any {
	return []any{alSym(xaRecPredName(c, cmod)), v}
}

// Pushes every record code reachable inside a mono code (`"rec:"`, `"opt:rec:"`, unions, nullable descriptors)
// onto worklist `stk`.
func xaRecCodesPush(c any, stk any) any {
	if alTruthy(xaTypRecCodeP(c)) {
		return alCons(c, stk)
	} else if (stringp(c) && (alLen(c) >= 8) && alTruthy(stringEqAt(c, 0, "opt:rec:"))) {
		return alCons(alSub(c, 4, alLen(c)), stk)
	} else if (pairp(c) && (alEq(alHead(c), alSym("or")) || alEq(alHead(c), alSym("or-inf")))) {
		if alTruthy(xaProperListP(alTail(c))) {
			return xaRecCodesPushList(alTail(c), stk)
		} else {
			return stk
		}
	} else if (pairp(c) && alEq(alHead(c), alSym("opt"))) {
		d := alTail(c)
		if (pairp(d) && (alTail(d) == nil) && (!symbolp(alHead(d)))) {
			return xaRecCodesPush(alHead(d), stk)
		} else {
			return xaRecCodesPush(d, stk)
		}
	} else {
		return stk
	}
}

// `xa-rec-codes-push` over a list of mono codes.
func xaRecCodesPushList(cs any, stk any) any {
	if (cs == nil) {
		return stk
	} else {
		return xaRecCodesPushList(alTail(cs), xaRecCodesPush(alHead(cs), stk))
	}
}

// Pushes the record codes of every field type of record code `c`.
func xaRecCodesPushFields(fields any, stk any) any {
	if (fields == nil) {
		return stk
	} else {
		return xaRecCodesPushFields(
			alTail(fields),
			xaRecCodesPush(xaRecFieldCode(nth(2, alHead(fields))), stk),
		)
	}
}

// Closes a worklist of record codes under nested field records, returning the distinct codes in a set.
func xaRecCodesClose(stk any, seen any) any {
	if (stk == nil) {
		return seen
	} else if (!(xaSbHasP(alHead(stk), seen) == nil)) {
		return xaRecCodesClose(alTail(stk), seen)
	} else {
		return xaRecCodesClose(
			xaRecCodesPushFields(xaRecCodeFields(alHead(stk)), alTail(stk)),
			xaAvlPut(alHead(stk), true, seen),
		)
	}
}

// Pushes the record codes of every signature `(ptypes . rtype)` of the named functions.
func xaRecSigCodes(names any, ft any, stk any) any {
	if (names == nil) {
		return stk
	} else {
		hit := xaSbGetVal(alHead(names), ft)
		return xaRecSigCodes(
			alTail(names),
			ft,
			func() any {
				if pairp(hit) {
					return xaRecCodesPush(
						alTail(hit),
						func() any { if alTruthy(xaProperListP(alHead(hit))) { return xaRecCodesPushList(alHead(hit), stk) }; return stk }(),
					)
				} else {
					return stk
				}
			}(),
		)
	}
}

// Inserts string `s` into sorted list `xs`.
func xaRecInsertStr(s any, xs any, pre any) any {
	if (xs == nil) {
		return xaRevPrepend(pre, []any{s})
	} else if alTruthy(xaRecStrLt(s, alHead(xs))) {
		return xaRevPrepend(pre, alCons(s, xs))
	} else {
		return xaRecInsertStr(s, alTail(xs), alCons(alHead(xs), pre))
	}
}

// Sorts a list of strings.
func xaRecSortStrs(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaRecSortStrs(alTail(xs), xaRecInsertStr(alHead(xs), acc, nil))
	}
}

// Assigns unit-local predicate names to sorted codes: the default FNV name, with a `_2`, `_3` ... suffix when an
// earlier code (in sorted order) already took it. Returns `(name-table . names-in-order)`.
func xaRecAssignNames(codes any, used any, st any, acc any) any {
	if (codes == nil) {
		return alCons(st, reverse(acc))
	} else {
		base := xaRecDefaultPredName(alHead(codes))
		nm := xaRecUniqueName(base, used, 2)
		return xaRecAssignNames(
			alTail(codes),
			xaAvlPut(nm, true, used),
			xaSbPut(alCat(" ?recg:", alHead(codes)), nm, st),
			alCons(nm, acc),
		)
	}
}

// First of `base`, `base_2`, `base_3` ... not yet in `used`.
func xaRecUniqueName(base any, used any, i any) any {
	nm := func() any { if alEqual(i, 2) { return base }; return alCat(base, alCat("_", alStr((i - 1)))) }()
	if (xaSbHasP(nm, used) == nil) {
		return nm
	} else {
		return xaRecUniqueName(base, used, (i + 1))
	}
}

// Builds the predicate function records `(id arity (v) (guard))` of the codes, keyed by name into `funs`.
func xaRecPredFrecs(codes any, names any, cmod any, funs any, locs any) any {
	if (codes == nil) {
		return alCons(funs, locs)
	} else {
		frec := []any{
			0,
			1,
			[]any{alSym("v")},
			[]any{xaRecGuardAst(alSym("v"), alHead(codes), alSym("cmod"), cmod)},
		}
		return xaRecPredFrecs(
			alTail(codes),
			alTail(names),
			cmod,
			xaSbPut(alHead(names), frec, funs),
			xaSbPut(alHead(names), true, locs),
		)
	}
}

// Adds one pure, unit-local predicate definition `__xa_recg_<h>` per distinct record code reachable from the
// unit's function signatures (struct constructors included), so record parameter, return and nested field
// guards are single calls. Predicates take one untyped parameter, carry no capability and are never exported.
func xaRecCmodAddPreds(cmod any) any {
	tt := xaCmodTyptbl(cmod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	names := xaCmodXcmfunord(cmod)
	stk := func() any { if (ft == nil) { return nil }; return xaRecSigCodes(names, ft, nil) }()
	if (stk == nil) {
		return cmod
	} else {
		set := xaRecCodesClose(stk, nil)
		codes := xaRecSortStrs(mapKeys(set), nil)
		st0 := func() any { if (tt == nil) { return map[any]any{} }; return alHead(alTail(tt)) }()
		an := xaRecAssignNames(
			codes,
			nil,
			func() any { if (st0 == nil) { return map[any]any{} }; return st0 }(),
			nil,
		)
		cmod1 := xaCmodSetTyptbl(cmod, []any{ft, alHead(an)})
		fr := xaRecPredFrecs(codes, alTail(an), cmod1, xaCmodXcmfuns(cmod1), xaCmodXcmlocals(cmod1))
		v := alTail(alTail(alTail(cmod1)))
		return xaCmodWithV(
			cmod1,
			alPut(alPut(alPut(v, 0, alHead(fr)), 1, xaAppendFast(names, alTail(an))), 15, alTail(fr)),
		)
	}
}

// Symbolic-length occurrences `(expr name nullable)` of the fields of record code `pt` read from `base` (Wave-T12
// shared lengths across parameters and record fields). Nested records are walked with an explicit worklist; a
// field below an optional key or a nullable record is read nil-tolerantly and is itself nullable.
func xaRecLenOccs(base any, pt any) any {
	if alTruthy(xaTypRecCodeP(pt)) {
		return xaRecLenOccsLoop([]any{[]any{xaRecCodeFields(pt), base, nil}}, nil)
	} else if (stringp(pt) && (alLen(pt) >= 8) && alTruthy(stringEqAt(pt, 0, "opt:rec:"))) {
		return xaRecLenOccsLoop([]any{[]any{xaRecCodeFields(alSub(pt, 4, alLen(pt))), base, true}}, nil)
	} else {
		return nil
	}
}

// Worker of `xa-rec-len-occs` over `(fields base ancestor-optional)` items.
func xaRecLenOccsLoop(stk any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else if (nth(0, alHead(stk)) == nil) {
		return xaRecLenOccsLoop(alTail(stk), acc)
	} else {
		it := alHead(stk)
		f := alHead(nth(0, it))
		base := nth(1, it)
		anc := nth(2, it)
		qk := []any{alSym("quote"), alSym(alHead(f))}
		rd := func() any {
			if alTruthy(anc) {
				return []any{
					alSym("if"),
					[]any{alSym("__xa_b_null"), base},
					nil,
					[]any{alSym("__xa_b_map-get"), base, qk},
				}
			} else {
				return []any{alSym("__xa_b_map-get"), base, qk}
			}
		}()
		fc := xaRecFieldCode(nth(2, f))
		opt := alOr(
			anc,
			func() any {
				return alOr(
					(nth(1, f) == nil),
					func() any {
						return alAnd(
							stringp(fc),
							func() any {
								return alAnd((alLen(fc) >= 4), func() any { return stringEqAt(fc, 0, "opt:") })
							},
						)
					},
				)
			},
		)
		rest := alCons([]any{alTail(nth(0, it)), base, anc}, alTail(stk))
		nm := xaVecnPtypeSym(fc)
		if (!(nm == nil)) {
			return xaRecLenOccsLoop(rest, alCons([]any{rd, nm, opt}, acc))
		} else if alTruthy(xaTypRecCodeP(fc)) {
			return xaRecLenOccsLoop(alCons([]any{xaRecCodeFields(fc), rd, opt}, rest), acc)
		} else if (stringp(fc) && (alLen(fc) >= 8) && alTruthy(stringEqAt(fc, 0, "opt:rec:"))) {
			return xaRecLenOccsLoop(alCons([]any{xaRecCodeFields(alSub(fc, 4, alLen(fc))), rd, true}, rest), acc)
		} else {
			return xaRecLenOccsLoop(rest, acc)
		}
	}
}

// Pushes a record form's items onto the vecn role-scan worklist: field types as value types, the row variable after
// `&open` tagged `'row`, so one signature cannot use a header name both as a row variable and as a type.
func xaRecRolesPush(items any, rem any) any {
	if (pairp(items) == nil) {
		return rem
	} else if (symbolp(alHead(items)) &&
		(!(alHead(items) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(items))), "&open")) {
		if (pairp(alTail(items)) && symbolp(alHead(alTail(items)))) {
			return alCons(alCons(alHead(alTail(items)), alSym("row")), rem)
		} else {
			return rem
		}
	} else if (pairp(alHead(items)) && alTruthy(xaProperListP(alHead(items))) && pairp(alTail(alHead(items)))) {
		return xaRecRolesPush(alTail(items), alCons(alCons(xaRecListLast(alHead(items)), nil), rem))
	} else {
		return xaRecRolesPush(alTail(items), rem)
	}
}

// Last element of a non-empty proper list.
func xaRecListLast(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaRecListLast(alTail(xs))
	}
}

// Raises when a header name is used both as a row variable (`" row:<n>"` entries of the role scan) and as a value
// type or a vector length in one signature.
func xaRecChkRowRoles(keys any, lens any, vals any, fname any) any {
	if (keys == nil) {
		return true
	} else if ((alLen(alHead(keys)) >= 5) && alTruthy(stringEqAt(alHead(keys), 0, " row:"))) {
		nm := alSub(alHead(keys), 5, alLen(alHead(keys)))
		if (alTruthy(xaSbHasP(nm, vals)) || alTruthy(xaSbHasP(nm, lens))) {
			panic(alCat("Type error in ", alCat(alStr(fname), alCat(": ", alCat(nm, " cannot be both a row variable and a type")))))
		} else {
			return xaRecChkRowRoles(alTail(keys), lens, vals, fname)
		}
	} else {
		return xaRecChkRowRoles(alTail(keys), lens, vals, fname)
	}
}

// Bounded scan for a `record` / `!record` head anywhere in the forms, the fast-path gate of the record hooks
// (like `xa-ta-has-alias-p` for aliases); past the node budget it answers t, which only costs speed.
func xaRecFormsUseP(forms any) any {
	return xaRecFormsUseLoop([]any{forms}, 0)
}

// Worker of `xa-rec-forms-use-p`.
func xaRecFormsUseLoop(stk any, n any) any {
	if (stk == nil) {
		return nil
	} else if (n > 2000000) {
		return true
	} else {
		x := alHead(stk)
		if (symbolp(x) && (!(x == nil))) {
			if alTruthy(xaStrIn(stringDowncase(alStr(x)), "record", "!record", "&record")) {
				return true
			} else {
				return xaRecFormsUseLoop(alTail(stk), (n + 1))
			}
		} else if pairp(x) {
			return xaRecFormsUseLoop(alCons(alHead(x), alCons(alTail(x), alTail(stk))), (n + 1))
		} else {
			return xaRecFormsUseLoop(alTail(stk), (n + 1))
		}
	}
}

// True for a quoted keyword literal `':k`, the only key spelling record literal inference accepts.
func xaRecKwLitP(x any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				xaRecSymIsP(alHead(x), "quote"),
				func() any {
					return (pairp(alTail(x)) && (alTail(alTail(x)) == nil) && (!(xaRecKwName(nth(1, x)) == nil)))
				},
			)
		},
	)
}

// True for an expanded keyword-key map literal step `(map-put m ':k v)` (the reader expands `(map ':k v ...)` into
// a `map-put` chain), so the pre-scans route the unit through the generic checker that infers literal records.
func xaRecKwPutP(hn any, args any) any {
	return alAnd(
		alEqual(hn, "map-put"),
		func() any {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd(pairp(alTail(args)), func() any { return xaRecKwLitP(nth(1, args)) })
				},
			)
		},
	)
}

// Rejects a declared type name that starts with a space: `|...|` symbols can spell one, and names starting with
// `" rec"` are reserved for the checker's record encoding.
func xaRecChkDeclName(nm any) any {
	if (stringp(nm) && (alLen(nm) > 0) && alEqual(alAt(nm, 0), 32)) {
		panic(alCat("Type error: type name |", alCat(nm, "| is reserved: names may not start with a space")))
	} else {
		return true
	}
}

// Raw field types of a record form, in canonical order (used by the surface walkers).
func xaRecRawFieldTypes(typ any) any {
	return xaRecRawFieldTypesLoop(xaRecPFields(xaRecParse(typ)), nil)
}

// Worker of `xa-rec-raw-field-types`.
func xaRecRawFieldTypesLoop(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		return xaRecRawFieldTypesLoop(alTail(fields), alCons(nth(2, alHead(fields)), acc))
	}
}

// Interface spelling of a raw type: every record form inside it gets its fields sorted by key (row variable and
// field spellings kept), so reordering a record's fields in the source leaves the export interface text unchanged.
func xaRecSortRaw(typ any) any {
	if alTruthy(xaRecTypeP(typ)) {
		pr := xaRecParse(typ)
		return alCons(alHead(typ), xaAppendFast(
			xaRecSortRawFields(xaRecPFields(pr), nil),
			func() any {
				if (!(xaRecPRow(pr) == nil)) {
					return []any{alSym("&open"), alSym(xaRecPRow(pr))}
				} else if alTruthy(xaRecPOpen(pr)) {
					return []any{alSym("&open")}
				} else {
					return nil
				}
			}(),
		))
	} else if (pairp(typ) && alTruthy(xaProperListP(typ)) && (!(alTruthy(xaRecSymIsP(alHead(typ), "quote"))))) {
		return xaRecSortRawList(typ, nil)
	} else {
		return typ
	}
}

// Maps `xa-rec-sort-raw` over a type application.
func xaRecSortRawList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaRecSortRawList(alTail(xs), alCons(xaRecSortRaw(alHead(xs)), acc))
	}
}

// Sorted raw field entries of a parsed record.
func xaRecSortRawFields(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		f := alHead(fields)
		k := alSym(alHead(f))
		rt := xaRecSortRaw(nth(2, f))
		return xaRecSortRawFields(
			alTail(fields),
			alCons(func() any { if alTruthy(nth(1, f)) { return []any{k, rt} }; return []any{k, alSym(":opt"), rt} }(), acc),
		)
	}
}

// Interface parameter list with record types in sorted spelling (`xa-rec-sort-raw`); markers kept verbatim.
func xaRecSortRawParams(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) == nil) {
		return xaRevPrepend(acc, ps)
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		return xaRecSortRawParams(
			alTail(ps),
			alCons(alCons(alHead(alHead(ps)), alCons(xaRecSortRaw(nth(1, alHead(ps))), alTail(alTail(alHead(ps))))), acc),
		)
	} else {
		return xaRecSortRawParams(alTail(ps), alCons(alHead(ps), acc))
	}
}

// Collects the unit's record-valued aliases `(type Name (record ...))` (and plain aliases of them) into a table
// name -> record form, so the refinement desugar can read a parameter typed `Config` as its record. A
// parameterized alias `(type (Cfg a) T)` records `(" ?palias" params T)`, instantiated at each `(Cfg X)` use.
func xaRecCollectAliases(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "type") &&
			alTruthy(xaProperListP(f)) &&
			alEqual(xaListLen(f), 3)) {
			return xaRecCollectAliases(alTail(forms), xaRecAliasEntry(nth(1, f), nth(2, f), acc))
		} else {
			return xaRecCollectAliases(alTail(forms), acc)
		}
	}
}

// Adds one `type` declaration (header `hdr`, target `tgt`) to the record alias table when it can denote a
// record: a plain alias of a record form or a name, or a parameterized alias of a record form, name or application.
func xaRecAliasEntry(hdr any, tgt any, acc any) any {
	if (symbolp(hdr) &&
		(!(hdr == nil)) &&
		(alTruthy(xaRecTypeP(tgt)) || (symbolp(tgt) && (!(tgt == nil))))) {
		return xaAvlPut(stringDowncase(alStr(hdr)), tgt, acc)
	} else if (pairp(hdr) &&
		alTruthy(xaProperListP(hdr)) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		pairp(alTail(hdr)) &&
		(alTruthy(xaRecTypeP(tgt)) ||
			(symbolp(tgt) && (!(tgt == nil))) ||
			(pairp(tgt) && alTruthy(xaProperListP(tgt))))) {
		return xaAvlPut(
			stringDowncase(alStr(alHead(hdr))),
			[]any{" ?palias", xaRecHdrParams(alTail(hdr), nil), tgt},
			acc,
		)
	} else {
		return acc
	}
}

// Lowercased parameter names of a parameterized alias header (a constrained `(a Trait)` parameter by its name).
func xaRecHdrParams(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps)))) {
		return xaRecHdrParams(alTail(ps), alCons(stringDowncase(alStr(alHead(alHead(ps)))), acc))
	} else if symbolp(alHead(ps)) {
		return xaRecHdrParams(alTail(ps), alCons(stringDowncase(alStr(alHead(ps))), acc))
	} else {
		return xaRecHdrParams(alTail(ps), alCons("", acc))
	}
}

// Record form a raw annotation denotes for refinement purposes: the form itself, or the target of a
// record-valued alias; nil otherwise.
func xaRecRefineTarget(rawt any, ratab any) any {
	return xaRecRefineTargetLoop(rawt, ratab, 0)
}

// Follows plain alias chains (`(type Cfg2 Cfg1)`) and parameterized alias applications (`(Cfg str)`, its
// parameters substituted) up to 16 hops to the record form they name, else nil.
func xaRecRefineTargetLoop(x any, ratab any, n any) any {
	if alTruthy(xaRecTypeP(x)) {
		return x
	} else if ((ratab == nil) || (n >= 16)) {
		return nil
	} else if (symbolp(x) && (!(x == nil))) {
		e := xaSbGetVal(stringDowncase(alStr(x)), ratab)
		if alTruthy(xaRecPaliasP(e)) {
			return nil
		} else {
			return xaRecRefineTargetLoop(e, ratab, (n + 1))
		}
	} else if (pairp(x) && alTruthy(xaProperListP(x)) && symbolp(alHead(x)) && (!(alHead(x) == nil))) {
		return xaRecRefineTargetLoop(
			xaRecPaliasApp(xaSbGetVal(stringDowncase(alStr(alHead(x))), ratab), alTail(x)),
			ratab,
			(n + 1),
		)
	} else {
		return nil
	}
}

// True for a parameterized alias entry of the record alias table.
func xaRecPaliasP(e any) any {
	return (pairp(e) && alEqual(alHead(e), " ?palias"))
}

// Body of parameterized alias entry `e` instantiated with type arguments `args`, or nil when `e` is no such
// entry or the arity differs.
func xaRecPaliasApp(e any, args any) any {
	if (alTruthy(xaRecPaliasP(e)) && alEqual(xaListLen(nth(1, e)), xaListLen(args))) {
		return xaRecPsubst(nth(2, e), xaRecZipEnv(nth(1, e), args, nil))
	} else {
		return nil
	}
}

// Lookup table parameter name -> type argument.
func xaRecZipEnv(ps any, args any, acc any) any {
	if ((ps == nil) || (args == nil)) {
		return acc
	} else {
		return xaRecZipEnv(alTail(ps), alTail(args), xaAvlPut(alHead(ps), alHead(args), acc))
	}
}

// Raw type `x` with every parameter symbol bound in `env` replaced by its argument (a row name after `&open`
// stays verbatim, so the record form always parses).
func xaRecPsubst(x any, env any) any {
	if (symbolp(x) &&
		(!(x == nil)) &&
		(!(alEq(x, true))) &&
		(!(xaSbHasP(stringDowncase(alStr(x)), env) == nil))) {
		return xaSbGetVal(stringDowncase(alStr(x)), env)
	} else if (pairp(x) && alTruthy(xaProperListP(x))) {
		return xaRecPsubstList(x, env, nil)
	} else {
		return x
	}
}

// Maps `xa-rec-psubst` over the elements of a raw type application.
func xaRecPsubstList(xs any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alTruthy(xaRecSymIsP(alHead(xs), "&open")) {
		return xaRevPrepend(acc, xs)
	} else {
		return xaRecPsubstList(alTail(xs), env, alCons(xaRecPsubst(alHead(xs), env), acc))
	}
}

// Base spelling of a raw type for the record refinement lowering: an inline refinement `(i64 p (> p 0))` on a
// record field (at any record depth, also under `(? ...)`) is replaced by its base, its predicate going to the
// synthesized contract; every other type is kept verbatim.
func xaRecStripRef(typ any, tnames any, tpset any) any {
	uw := xaRefUnwrapOpt(typ, 0)
	if alEqual(alTail(uw), 0) {
		return xaRecStripRefCore(typ, tnames, tpset)
	} else {
		return xaRefRewrapOpt(xaRecStripRefCore(alHead(uw), tnames, tpset), alTail(uw))
	}
}

// `xa-rec-strip-ref` of a type with its `(? ...)` wrappers already peeled.
func xaRecStripRefCore(typ any, tnames any, tpset any) any {
	if alTruthy(xaRecTypeP(typ)) {
		return alCons(alHead(typ), xaRecStripRefItems(alTail(typ), tnames, tpset, nil))
	} else if (!(xaRefCtrParts(typ, tnames) == nil)) {
		return xaRefCtrStrip(typ, tnames, tpset)
	} else if alEqual(xaRefSpecKind(typ, tnames, tpset), 2) {
		return alHead(typ)
	} else {
		return typ
	}
}

// Strips the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
func xaRecStripRefItems(items any, tnames any, tpset any, acc any) any {
	if (pairp(items) == nil) {
		return xaRevPrepend(acc, items)
	} else if alTruthy(xaRecSymIsP(alHead(items), "&open")) {
		return xaRevPrepend(acc, items)
	} else if (pairp(alHead(items)) &&
		alTruthy(xaProperListP(alHead(items))) &&
		alEqual(xaListLen(alHead(items)), 2)) {
		return xaRecStripRefItems(
			alTail(items),
			tnames,
			tpset,
			alCons([]any{alHead(alHead(items)), xaRecStripRef(nth(1, alHead(items)), tnames, tpset)}, acc),
		)
	} else if (pairp(alHead(items)) &&
		alTruthy(xaProperListP(alHead(items))) &&
		alEqual(xaListLen(alHead(items)), 3)) {
		return xaRecStripRefItems(
			alTail(items),
			tnames,
			tpset,
			alCons([]any{
				alHead(alHead(items)),
				nth(1, alHead(items)),
				xaRecStripRef(nth(2, alHead(items)), tnames, tpset),
			}, acc),
		)
	} else {
		return xaRecStripRefItems(alTail(items), tnames, tpset, alCons(alHead(items), acc))
	}
}

// Fresh local naming a field read below value `to`: distinct from every enclosing one (it extends `to`'s own
// name), so a nested `null` / `has` test narrows a variable, never a `map-get` expression.
func xaRecRfVar(to any) any {
	if (symbolp(to) && (!(to == nil)) && alTruthy(xaRefPrefixP(alStr(to), "__xa_rf"))) {
		return alSym(alCat(alStr(to), "_"))
	} else {
		return alSym("__xa_rf")
	}
}

// Conjoins the field predicates of a record over local `to`. Each field is read with the shadow-proof
// `__xa_b_map-get` into a fresh `let` local the field predicate tests; an optional field only checks when its
// key is present (`(or (not (__xa_b_map-has to ...)) pred)`, which narrows `to`), so an absent field never traps.
func xaRecRefineFields(fields any, to any, rtab any, tnames any, tpset any, ctx any, ratab any, depth any, acc any) any {
	if (fields == nil) {
		return acc
	} else {
		f := alHead(fields)
		qk := []any{alSym("quote"), alSym(alHead(f))}
		v := xaRecRfVar(to)
		p0 := xaRecRefineOne(nth(2, f), v, rtab, tnames, tpset, ctx, ratab, depth)
		p := func() any { if (p0 == nil) { return nil }; return []any{alSym("let"), []any{[]any{v, []any{alSym("__xa_b_map-get"), to, qk}}}, p0} }()
		gp := func() any {
			if (p == nil) {
				return nil
			} else if alTruthy(nth(1, f)) {
				return p
			} else {
				return []any{alSym("or"), []any{alSym("__xa_b_not"), []any{alSym("__xa_b_map-has"), to, qk}}, p}
			}
		}()
		return xaRecRefineFields(
			alTail(fields),
			to,
			rtab,
			tnames,
			tpset,
			ctx,
			ratab,
			depth,
			xaRefConj(acc, gp),
		)
	}
}

// Predicate a field type contributes over `to`: a nested record recurses (bounded by the depth limit), any
// other type goes through the ordinary refinement split `xa-ref-type-pred`.
func xaRecRefineOne(ftype any, to any, rtab any, tnames any, tpset any, ctx any, ratab any, depth any) any {
	rt := xaRecRefineTarget(ftype, ratab)
	if (!(rt == nil)) {
		_d := xaRecChkDepth((depth + 1))
		return xaRecRefineFields(
			xaRecPFields(xaRecParse(rt)),
			to,
			rtab,
			tnames,
			tpset,
			ctx,
			ratab,
			(depth + 1),
			nil,
		)
	} else {
		r := xaRefTypePred(ftype, to, rtab, tnames, tpset, ctx)
		if (r == nil) {
			return nil
		} else {
			return alTail(r)
		}
	}
}

// Binder contract of a record-typed parameter or return (`(base . pred)`), or nil when no field is refined (or the
// name is a generic type parameter of `tpset`, which shadows a record alias of the same spelling);
// the base type keeps its spelling with inline field refinements stripped (`xa-rec-strip-ref`), and alias
// expansion reduces refined field aliases to their base later.
func xaRecRefinePred(rawt any, to any, rtab any, tnames any, tpset any, ctx any, ratab any) any {
	rt := xaRefRecalTgt(rawt, ratab, tpset)
	if (rt == nil) {
		return nil
	} else {
		p := xaRecRefineFields(xaRecPFields(xaRecParse(rt)), to, rtab, tnames, tpset, ctx, ratab, 1, nil)
		if (p == nil) {
			return nil
		} else {
			return alCons(xaRecStripRef(rawt, tnames, tpset), p)
		}
	}
}

// True when a record type (directly, under `(? ...)`, or nested in a field) has a field type that may be an
// inline refinement spec (a list of 3+ items), so the refinement desugar's shallow scan runs on its unit.
func xaRecRefScanP(typ any) any {
	return xaRecRefScanLoop([]any{typ}, 0)
}

// Worklist worker of `xa-rec-ref-scan-p`, bounded by a node budget.
func xaRecRefScanLoop(stk any, n any) any {
	if ((stk == nil) || (n > 4096)) {
		return nil
	} else {
		x := alHead(stk)
		if alTruthy(xaRecTypeP(x)) {
			return xaRecRefScanLoop(xaRecRefScanItems(alTail(x), alTail(stk)), (n + 1))
		} else if (pairp(x) &&
			alTruthy(xaProperListP(x)) &&
			alEqual(xaListLen(x), 2) &&
			alTruthy(xaRecSymIsP(alHead(x), "?"))) {
			return xaRecRefScanLoop(alCons(nth(1, x), alTail(stk)), (n + 1))
		} else if ((n > 0) && alTruthy(xaRefSpecMaybeP(x))) {
			return true
		} else {
			return xaRecRefScanLoop(alTail(stk), (n + 1))
		}
	}
}

// Pushes the field type of every `(:k T)` / `(:k :opt T)` item of a record form onto `stk`.
func xaRecRefScanItems(items any, stk any) any {
	if (pairp(items) == nil) {
		return stk
	} else if (pairp(alHead(items)) &&
		alTruthy(xaProperListP(alHead(items))) &&
		(xaListLen(alHead(items)) >= 2)) {
		return xaRecRefScanItems(alTail(items), alCons(alHead(reverse(alHead(items))), stk))
	} else {
		return xaRecRefScanItems(alTail(items), stk)
	}
}

// Body-wrapping guard `g` of record-typed parameter `p` prefixed by an inline `mapp` test: the predicate call proves
// nothing to AIR lowering, while the `mapp` conjunct refines `p` to kind `map` for the whole guarded body, so every
// `get`/`put` on the parameter takes the inline HAMT path. Any other guard is returned unchanged.
func xaRecParamGuardRefine(p any, pt any, g any) any {
	if ((!(g == nil)) && alTruthy(xaTypRecCodeP(pt))) {
		return []any{alSym("and"), []any{alSym("__xa_b_mapp"), p}, g}
	} else {
		return g
	}
}

// True for a closed-world record kind (see `xa-air-l-cw-*`): `(M "<canon>")` for a value that passed, or provably
// satisfies, the record predicate of canonical text `canon`, or `(L (key . kind) ...)` for a map built by a literal
// `(map)` / keyword `map-put` chain holding exactly those distinct keys. Both are maps; a guard is never `L`.
func xaRecCwKP(k any) any {
	return (pairp(k) && (alEq(alHead(k), alSym("m")) || alEq(alHead(k), alSym("l"))))
}

// Closed-world kind every value passing the record field guard of field type code `fc` has (mirroring
// `xa-rec-field-guard`): `'any` when the field has no guard, the AIR kind of a primitive guard, `(M canon)` for a
// nested record, `(O . k)` for a nullable one, and `'none` (never provable) for every other code. `num`/`number` stay
// `'none`: a user `Num`/`Number` struct, ADT or alias may shadow them, and the field guard then checks that type.
func xaRecCwFkind(fc any) any {
	if (stringp(fc) && (alLen(fc) >= 5) && alTruthy(stringEqAt(fc, 0, "opt:"))) {
		ik := xaRecCwFkindNonopt(xaAirLStripOptPfx(fc))
		if (alEq(ik, alSym("any")) || alEq(ik, alSym("none")) || alEqual(ik, "list")) {
			return ik
		} else {
			return alCons(alSym("o"), ik)
		}
	} else {
		return xaRecCwFkindNonopt(fc)
	}
}

// `xa-rec-cw-fkind` of a code without an `opt:` prefix.
func xaRecCwFkindNonopt(fc any) any {
	if (alEqual(fc, 0) || (fc == nil) || alEqual(fc, "bool")) {
		return alSym("any")
	} else if alEqual(fc, 1) {
		return "fix"
	} else if alTruthy(xaTypRecCodeP(fc)) {
		return []any{alSym("m"), xaRecCodeCanon(fc)}
	} else if (!stringp(fc)) {
		return alSym("none")
	} else if alTruthy(xaAirLCmodInStrListP(
		fc,
		[]any{
			"i64",
			"int",
			"integer",
			"f64",
			"str",
			"sym",
			"pair",
			"list",
			"map",
			"fn",
			"i64-vec",
			"f64-vec",
			"f32-vec",
			"i32-vec",
			"u8-vec",
		},
	)) {
		return xaAirLGuardKindSym(fc)
	} else {
		return alSym("none")
	}
}

// Closed-world field table `(open-p (key required-p fkind) ...)` of a record's canonical text.
func xaRecCwFields(canon any) any {
	pr := xaRecCodeParse(alCat("rec:", canon))
	return alCons(xaRecPOpen(pr), xaRecCwFieldsLoop(xaRecPFields(pr), nil))
}

// Worker of `xa-rec-cw-fields` over parsed `(key req canonT)` fields.
func xaRecCwFieldsLoop(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		return xaRecCwFieldsLoop(
			alTail(fs),
			alCons([]any{alHead(f), nth(1, f), xaRecCwFkind(xaRecFieldCode(nth(2, f)))}, acc),
		)
	}
}

// True when a value of kind `vk` passes a field guard of closed-world kind `fk`.
func xaRecCwValOkP(vk any, fk any) any {
	if alEq(fk, alSym("any")) {
		return true
	} else if alEq(fk, alSym("none")) {
		return nil
	} else {
		return xaAirLCwSatP(vk, fk)
	}
}

// Entry `(key . kind)` of key `k` in a literal kind's entry list, else nil.
func xaRecCwEnt(k any, ents any) any {
	if (ents == nil) {
		return nil
	} else if alEqual(alHead(alHead(ents)), k) {
		return alHead(ents)
	} else {
		return xaRecCwEnt(k, alTail(ents))
	}
}

// Field `(key req fkind)` of key `k` in a closed-world field list, else nil.
func xaRecCwField(k any, fs any) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alHead(alHead(fs)), k) {
		return alHead(fs)
	} else {
		return xaRecCwField(k, alTail(fs))
	}
}

// True when the literal entries `ents` satisfy every field of `fs`: a required field present, and each present field's
// value kind passing its guard.
func xaRecCwLitFieldsOkP(fs any, ents any) any {
	if (fs == nil) {
		return true
	} else {
		f := alHead(fs)
		hit := xaRecCwEnt(alHead(f), ents)
		if (hit == nil) {
			if alTruthy(nth(1, f)) {
				return nil
			} else {
				return xaRecCwLitFieldsOkP(alTail(fs), ents)
			}
		} else if alTruthy(xaRecCwValOkP(alTail(hit), nth(2, f))) {
			return xaRecCwLitFieldsOkP(alTail(fs), ents)
		} else {
			return nil
		}
	}
}

// True when every literal key is a declared field (the exactness a closed record's predicate checks).
func xaRecCwLitKeysInP(ents any, fs any) any {
	if (ents == nil) {
		return true
	} else if (xaRecCwField(alHead(alHead(ents)), fs) == nil) {
		return nil
	} else {
		return xaRecCwLitKeysInP(alTail(ents), fs)
	}
}

// True when every map of literal kind `lk` passes the record predicate of `canon`.
func xaRecCwLitSatP(lk any, canon any) any {
	tb := xaRecCwFields(canon)
	return alAnd(
		xaRecCwLitFieldsOkP(alTail(tb), alTail(lk)),
		func() any {
			return alOr(alHead(tb), func() any { return xaRecCwLitKeysInP(alTail(lk), alTail(tb)) })
		},
	)
}

// True when every value of kind `k` passes record guard kind `g` (`(M canon)`): the same canonical record, or a literal
// satisfying it. Distinct canonical texts are never related, so any other shape keeps its guard.
func xaRecCwSatP(k any, g any) any {
	if alEqual(k, g) {
		return true
	} else if (!(alEq(alHead(g), alSym("m")))) {
		return nil
	} else if (pairp(k) && alEq(alHead(k), alSym("l"))) {
		return xaRecCwLitSatP(k, nth(1, g))
	} else {
		return nil
	}
}

// Upper bound of two closed-world kinds at least one of which is a record kind: a literal joins the record it
// satisfies, and every other mix widens to plain `map` (joined on with the other side).
func xaRecCwJoinAny(a any, b any) any {
	if (!alTruthy(xaRecCwKP(b))) {
		return xaAirLCwJoinNonopt("map", b)
	} else if (!alTruthy(xaRecCwKP(a))) {
		return xaAirLCwJoinNonopt(a, "map")
	} else if alEqual(a, b) {
		return a
	} else if (alEq(alHead(a), alSym("m")) &&
		alEq(alHead(b), alSym("l")) &&
		alTruthy(xaRecCwLitSatP(b, nth(1, a)))) {
		return a
	} else if (alEq(alHead(b), alSym("m")) &&
		alEq(alHead(a), alSym("l")) &&
		alTruthy(xaRecCwLitSatP(a, nth(1, b)))) {
		return b
	} else {
		return "map"
	}
}

// Keyword name of a quoted keyword literal argument AST (`':k` -> `":k"`), else nil.
func xaRecCwQkey(x any) any {
	if alTruthy(xaRecKwLitP(x)) {
		return xaRecKwName(nth(1, x))
	} else {
		return nil
	}
}

// Closed-world frame of a builtin call: `(rput key bn)` for `put`/`map-put` with a quoted keyword key, `(rget key bn)`
// for a 2-argument `get`/`map-get` with one, `(rlit keys)` for a keyword-keyed `map` literal (or the empty
// `(make-map)` its sugar expands from), else `(bi bn argc)`.
func xaRecCwBiFrame(bn any, args any, argc any) any {
	if (alEqual(argc, 3) &&
		(alEqual(bn, "put") || alEqual(bn, "map-put")) &&
		(!(xaRecCwQkey(nth(1, args)) == nil))) {
		return []any{alSym("rput"), xaRecCwQkey(nth(1, args)), bn}
	} else if (alEqual(argc, 2) &&
		(alEqual(bn, "get") || alEqual(bn, "map-get")) &&
		(!(xaRecCwQkey(nth(1, args)) == nil))) {
		return []any{alSym("rget"), xaRecCwQkey(nth(1, args)), bn}
	} else if (alEqual(argc, 0) && alEqual(bn, "make-map")) {
		return []any{alSym("rlit"), nil}
	} else if (alEqual(bn, "map") && (!(alEq(xaRecCwLitKeys(args, nil), alSym("bad"))))) {
		return []any{alSym("rlit"), xaRecCwLitKeys(args, nil)}
	} else {
		vf := xaVlinSvCwFrame(bn, args, argc)
		if (vf == nil) {
			return []any{alSym("bi"), bn, argc}
		} else {
			return vf
		}
	}
}

// Keys of a `(map ':k1 v1 ...)` literal's argument ASTs in order, or `'bad` unless every key is a quoted keyword and
// the arguments pair up.
func xaRecCwLitKeys(args any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else if ((!pairp(args)) || (!pairp(alTail(args))) || (xaRecCwQkey(alHead(args)) == nil)) {
		return alSym("bad")
	} else {
		return xaRecCwLitKeys(alTail(alTail(args)), alCons(xaRecCwQkey(alHead(args)), acc))
	}
}

// Literal kind of the entries `keys` with value kinds at the odd positions of `kinds` (push order), inserted in order
// like the `map-put` chain the literal lowers to, so a repeated key keeps its last value.
func xaRecCwLitKind(keys any, kinds any, ents any) any {
	if ((keys == nil) || (!pairp(kinds)) || (!pairp(alTail(kinds)))) {
		return alCons(alSym("l"), ents)
	} else {
		return xaRecCwLitKind(
			alTail(keys),
			alTail(alTail(kinds)),
			xaAppendFast(
				xaRecCwDropEnt(alHead(keys), ents, nil),
				[]any{alCons(alHead(keys), xaAirLCwK1(nth(1, kinds)))},
			),
		)
	}
}

// Kind of a keyword `put` of a value of kind `kv` under key `k` into a map of kind `k0`: a record stays itself when the
// value passes the field's guard (or the key is an extra key of an open record), a literal records the entry, and
// anything else takes the builtin's own result kind.
func xaRecCwPutKind(k any, bn any, ks any, ctx any) any {
	k0 := alHead(ks)
	kv := nth(2, ks)
	if alEq(k0, alSym("bot")) {
		return alSym("bot")
	} else if (pairp(k0) && alEq(alHead(k0), alSym("m"))) {
		tb := xaRecCwFieldsMemo(nth(1, k0), ctx)
		f := xaRecCwField(k, alTail(tb))
		if (f == nil) {
			if alTruthy(alHead(tb)) {
				return k0
			} else {
				return "map"
			}
		} else if alTruthy(xaRecCwValOkP(kv, nth(2, f))) {
			return k0
		} else {
			return "map"
		}
	} else if (pairp(k0) && alEq(alHead(k0), alSym("l"))) {
		return alCons(alSym("l"), xaAppendFast(xaRecCwDropEnt(k, alTail(k0), nil), []any{alCons(k, kv)}))
	} else {
		return xaAirLCwBiKind(bn, 3, ks)
	}
}

// Literal entries without key `k`.
func xaRecCwDropEnt(k any, ents any, acc any) any {
	if (ents == nil) {
		return reverse(acc)
	} else if alEqual(alHead(alHead(ents)), k) {
		return xaRecCwDropEnt(k, alTail(ents), acc)
	} else {
		return xaRecCwDropEnt(k, alTail(ents), alCons(alHead(ents), acc))
	}
}

// Kind of a keyword `get` of key `k` from a map of kind `k0`: a required record field's guard kind (nullable for an
// optional field), a literal entry's kind (`nil` when absent), else the builtin's own result kind.
func xaRecCwGetKind(k any, bn any, ks any, ctx any) any {
	k0 := alHead(ks)
	if alEq(k0, alSym("bot")) {
		return alSym("bot")
	} else if (pairp(k0) && alEq(alHead(k0), alSym("m"))) {
		f := xaRecCwField(k, alTail(xaRecCwFieldsMemo(nth(1, k0), ctx)))
		if ((f == nil) || alEq(nth(2, f), alSym("any")) || alEq(nth(2, f), alSym("none"))) {
			return alSym("none")
		} else if alTruthy(nth(1, f)) {
			return nth(2, f)
		} else {
			return xaAirLCwJoin("nil", nth(2, f))
		}
	} else if (pairp(k0) && alEq(alHead(k0), alSym("l"))) {
		e := xaRecCwEnt(k, alTail(k0))
		if (e == nil) {
			return "nil"
		} else {
			return alTail(e)
		}
	} else {
		return xaAirLCwBiKind(bn, 2, ks)
	}
}

// Run one closed-world record frame (`rput`, `rget`, `rlit`) over kind stack `vs`, returning `(new-stack . ctx)` (the
// context's field-table memo slot 9 is filled for the record a `put`/`get` reads).
func xaRecCwStep(fr any, vs any, ctx any) any {
	if alEq(alHead(fr), alSym("vop")) {
		return xaVlinSvCwStep(fr, vs, ctx)
	} else if alEq(alHead(fr), alSym("rlit")) {
		pr := xaAirLCwTake(vs, alWrap((2 * xaListLen(nth(1, fr)))), nil)
		return alCons(alCons(xaRecCwLitKind(nth(1, fr), alHead(pr), nil), alTail(pr)), ctx)
	} else {
		putP := alEq(alHead(fr), alSym("rput"))
		pr := xaAirLCwTake(vs, func() any { if alTruthy(putP) { return 3 }; return 2 }(), nil)
		ks := xaAirLCwK1All(alHead(pr), nil)
		k0 := alHead(ks)
		ctx1 := func() any { if (pairp(k0) && alEq(alHead(k0), alSym("m"))) { return xaRecCwMemoFill(nth(1, k0), ctx) }; return ctx }()
		return alCons(alCons(func() any { if alTruthy(putP) { return xaRecCwPutKind(nth(1, fr), nth(2, fr), ks, ctx1) }; return xaRecCwGetKind(nth(1, fr), nth(2, fr), ks, ctx1) }(), alTail(pr)), ctx1)
	}
}

// Closed-world field table of `canon` from the context memo (slot 9), parsing it when absent.
func xaRecCwFieldsMemo(canon any, ctx any) any {
	hit := xaSbGetVal(canon, alVecRef(ctx, 9))
	if (hit == nil) {
		return xaRecCwFields(canon)
	} else {
		return hit
	}
}

// Context with `canon`'s closed-world field table memoized in slot 9 (field tables are never nil).
func xaRecCwMemoFill(canon any, ctx any) any {
	if alTruthy(xaSbHasP(canon, alVecRef(ctx, 9))) {
		return ctx
	} else {
		return xaAirLCwCtxSet(ctx, 9, xaSbPut(canon, xaRecCwFields(canon), alVecRef(ctx, 9)))
	}
}

// Struct kind of a raw struct constructor `(__xa_raw_{f64,i64}_struct 'tag f1 ... fn)`: its `n` fields and tag are
// exactly what the struct guard checks (the plain raw kind when the tag is not a symbol).
func xaAirLCwRawCtorKind(f64P any, args any, argc any) any {
	tg := func() any { if pairp(args) { return xaAirLUnwrapTagSym(alHead(args)) }; return nil }()
	if (symbolp(tg) && (!(tg == nil)) && (argc >= 2)) {
		return []any{
			alSym("s"),
			func() any { if alTruthy(f64P) { return alSym("raw-f64-struct") }; return alSym("raw-i64-struct") }(),
			alWrap((argc - 1)),
			alStr(tg),
		}
	} else if alTruthy(f64P) {
		return "raw-f64-struct"
	} else {
		return "raw-i64-struct"
	}
}

// Struct/tuple kind of a builtin `(vec x0 ...)` call: boxed struct when `x0` is a quoted non-nil symbol, ADT tag range
// with exact length when `x0` is a fixnum literal, else plain tuple `(S tup argc)`.
func xaAirLCwVecLitKind(args any, argc any) any {
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	if (argc < 1) {
		return []any{alSym("s"), alSym("tup"), 0}
	} else if (pairp(a0) &&
		alTruthy(xaAirProperListP(a0)) &&
		(xaListLen(a0) == 2) &&
		alTruthy(xaAirLSymEq(alHead(a0), "quote")) &&
		symbolp(nth(1, a0)) &&
		(!(nth(1, a0) == nil))) {
		return []any{alSym("s"), alSym("struct"), alWrap((argc - 1)), alStr(nth(1, a0))}
	} else if (numberp(a0) && (!f64p(a0)) && alTruthy(xaAirLFixnumFits(a0))) {
		return []any{alSym("r"), a0, a0, argc}
	} else {
		return []any{alSym("s"), alSym("tup"), argc}
	}
}

// The kind a verified plain-vector hypothesis assumes: a plain boxed vector of unknown length.
func xaCwhPlainKind() any {
	return []any{alSym("s"), alSym("tup"), nil}
}

// True when every value of closed-world kind `k` is a plain tag-5 boxed vector (subtag 104): a plain vector or tuple,
// a boxed struct, a `pvec` root, or an ADT value (`(R lo hi ...)`, which also types a vector literal whose first
// element is a fixnum).
func xaCwhPlainKP(k any) any {
	return (pairp(k) &&
		pairp(alTail(k)) &&
		(alEq(alHead(k), alSym("r")) ||
			(alEq(alHead(k), alSym("s")) &&
				(alEq(nth(1, k), alSym("tup")) ||
					alEq(nth(1, k), alSym("struct")) ||
					alEq(nth(1, k), alSym("pvec"))))))
}

// True when an argument of kind `k` satisfies hypothesis `h` (`'bot`, a value that never arrives, satisfies all).
func xaCwhSatP(k any, h any) any {
	if alEq(k, alSym("bot")) {
		return true
	} else if alTruthy(xaCwhPlainKP(h)) {
		return xaCwhPlainKP(k)
	} else {
		return xaAirLCwSatP(k, h)
	}
}

// Hypothesis-eligible helpers: non-entry `def-` definitions that are neither hook names nor explicitly exported,
// mapped to their def records (a name defined twice maps to `'dup` and is never eligible). A unit record predicate
// `__xa_recg_*` never is: synthesized guards call it before their parameter's guard kind holds, which the walk (binding
// each parameter to its guard kind throughout the body) would otherwise count as a proof.
func xaCwhElig(defs any, locals any, exports any, tfn any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		return xaCwhElig(
			alTail(defs),
			locals,
			exports,
			tfn,
			func() any {
				if (!(stringp(nm) && alTruthy(xaSbGetVal(nm, locals)))) {
					return acc
				} else if alTruthy(xaSbHasP(nm, acc)) {
					return xaSbPut(nm, alSym("dup"), acc)
				} else if ((!(nth(5, d) == nil)) ||
					alEqual(nm, tfn) ||
					alTruthy(xaAirLCwHookNameP(nm)) ||
					alTruthy(xaSbHasP(nm, exports)) ||
					alTruthy(stringEqAt(nm, 0, "__xa_recg_"))) {
					return acc
				} else {
					return xaSbPut(nm, d, acc)
				}
			}(),
		)
	}
}

// True when `nm` is a hypothesis-eligible helper of the closed-world context `ctx`.
func xaCwhEligP(nm any, ctx any) any {
	eh := alVecRef(ctx, 10)
	return (pairp(eh) && pairp(xaSbGetVal(nm, alHead(eh))))
}

// Guard kinds of `nm`'s parameters with each hypothesis of `nm` in force taking its slot's place.
func xaCwhGuards(nm any, gs any, ctx any) any {
	eh := alVecRef(ctx, 10)
	hs := func() any { if pairp(eh) { return xaSbGetVal(nm, alTail(eh)) }; return nil }()
	if (hs == nil) {
		return gs
	} else {
		return xaCwhZipGuards(hs, gs, nil)
	}
}

// Worker of `xa-cwh-guards`: a hypothesis wins over the guard kind of its slot.
func xaCwhZipGuards(hs any, gs any, acc any) any {
	if ((!pairp(hs)) && (!pairp(gs))) {
		return reverse(acc)
	} else {
		return xaCwhZipGuards(
			func() any { if pairp(hs) { return alTail(hs) }; return nil }(),
			func() any { if pairp(gs) { return alTail(gs) }; return nil }(),
			alCons(func() any {
				if (pairp(hs) && (!(alHead(hs) == nil))) {
					return alHead(hs)
				} else if pairp(gs) {
					return alHead(gs)
				} else {
					return nil
				}
			}(), acc),
		)
	}
}

// Track one direct call of eligible helper `nm` with argument kinds `kinds` in context slot 11.
func xaCwhNote(nm any, kinds any, ctx any) any {
	eh := alVecRef(ctx, 10)
	if ((!pairp(eh)) || (!(pairp(xaSbGetVal(nm, alHead(eh)))))) {
		return ctx
	} else {
		tr := alVecRef(ctx, 11)
		old := xaSbGetVal(nm, tr)
		n := xaListLen(nth(1, xaSbGetVal(nm, alHead(eh))))
		return xaAirLCwCtxSet(
			ctx,
			11,
			xaSbPut(
				nm,
				xaCwhMerge(
					xaAirLNthOrNil(old, 0),
					xaAirLNthOrNil(old, 1),
					xaAirLNthOrNil(old, 2),
					(old == nil),
					kinds,
					xaSbGetVal(nm, alTail(eh)),
					n,
					nil,
					nil,
					nil,
				),
				tr,
			),
		)
	}
}

// Per-parameter call tracking `(recs plains oks)`: the record kind every call passing one passed (`'mix` for two
// different ones), whether some call passed a plain vector, and whether every call satisfied the slot's hypothesis.
func xaCwhMerge(rs any, ps any, oks any, fresh any, ks any, hs any, n any, racc any, pacc any, oacc any) any {
	if (n <= 0) {
		return []any{reverse(racc), reverse(pacc), reverse(oacc)}
	} else {
		k := func() any { if pairp(ks) { return xaAirLCwK1(alHead(ks)) }; return alSym("none") }()
		r0 := func() any { if pairp(rs) { return alHead(rs) }; return nil }()
		h := func() any { if pairp(hs) { return alHead(hs) }; return nil }()
		r1 := func() any {
			if (!alTruthy(xaRecCwKP(k))) {
				return r0
			} else if ((r0 == nil) || alEqual(r0, k)) {
				return k
			} else {
				return alSym("mix")
			}
		}()
		p1 := func() any { if ((pairp(ps) && alTruthy(alHead(ps))) || alTruthy(xaCwhPlainKP(k))) { return true }; return nil }()
		o1 := func() any {
			if ((alTruthy(fresh) || (pairp(oks) && alTruthy(alHead(oks)))) &&
				((h == nil) || alTruthy(xaCwhSatP(k, h)))) {
				return true
			} else {
				return nil
			}
		}()
		return xaCwhMerge(
			func() any { if pairp(rs) { return alTail(rs) }; return nil }(),
			func() any { if pairp(ps) { return alTail(ps) }; return nil }(),
			func() any { if pairp(oks) { return alTail(oks) }; return nil }(),
			fresh,
			func() any { if pairp(ks) { return alTail(ks) }; return nil }(),
			func() any { if pairp(hs) { return alTail(hs) }; return nil }(),
			alWrap((n - 1)),
			alCons(r1, racc),
			alCons(p1, pacc),
			alCons(o1, oacc),
		)
	}
}

// One closed-world walk under hypotheses `hyps`, returning `(list sr ctx1 logs)` so `xa-cwh-solve` can reuse the base
// pass's converged return kinds, caller graph, and logs for incremental hypothesis iterations.
// local
func xaCwhPassRaw(defs any, sqs any, ir any, cands any, fnSigs any, elig any, hyps any) any {
	names := alTail(ir)
	bottoms := xaAirLCwBotKinds(names, map[any]any{})
	eh := alCons(elig, hyps)
	ctx0 := []any{
		cands,
		fnSigs,
		map[any]any{},
		map[any]any{},
		bottoms,
		map[any]any{},
		nil,
		nil,
		map[any]any{},
		map[any]any{},
		eh,
		map[any]any{},
		map[any]any{},
	}
	fx_2 := xaAirLCwFix(
		names,
		bottoms,
		alHead(ir),
		ctx0,
		alWrap((alWrap((8 * xaListLen(names))) + 64)),
		map[any]any{},
	)
	ctx1 := alHead(fx_2)
	sctx := []any{
		cands,
		fnSigs,
		xaAirLCwInitProofs(mapKeys(cands), cands, map[any]any{}),
		map[any]any{},
		alVecRef(ctx1, 4),
		map[any]any{},
		nil,
		nil,
		alVecRef(ctx1, 8),
		alVecRef(ctx1, 9),
		eh,
		map[any]any{},
		map[any]any{},
	}
	sr := func() any { if (alTail(fx_2) == nil) { return xaAirLCwScanDefs(defs, sqs, sctx, map[any]any{}) }; return xaAirLCwScanLogged(defs, sqs, alHead(ir), alTail(fx_2), sctx, map[any]any{}) }()
	return []any{sr, ctx1, alTail(fx_2)}
}

// One closed-world walk under hypotheses `hyps` (the return-kind fixpoint, then the final scan), returning its
// `(ctx . body-kinds)`; `ir` is xa-air-l-cw-infer-defs of `defs`.
func xaCwhPass(defs any, sqs any, ir any, cands any, fnSigs any, elig any, hyps any) any {
	return nth(0, xaCwhPassRaw(defs, sqs, ir, cands, fnSigs, elig, hyps))
}

// Seeds the backward BFS queue and seen set with every hypothesis target in `dm`, then runs `xa-cwh-aff-bfs`.
// local
// !unique: seen: !map
func xaCwhAffSeed(ks any, callers any, dm any, wl any, seen map[any]any) any {
	if (ks == nil) {
		return xaCwhAffBfs(wl, nil, callers, dm, seen, wl)
	} else {
		nm := alHead(ks)
		if (alTruthy(xaSbHasP(nm, dm)) && (!(alHas(seen, nm)))) {
			return xaCwhAffSeed(alTail(ks), callers, dm, alCons(nm, wl), alPut(seen, nm, true))
		} else {
			return xaCwhAffSeed(alTail(ks), callers, dm, wl, seen)
		}
	}
}

// Backward BFS over caller graph `callers`: collects every inferred def in `dm` that is in `hyps` or transitively calls
// one, returning `(aff-list . aff-set)`.
// local
// !unique: seen: !map
func xaCwhAffBfs(wl any, csRem any, callers any, dm any, seen map[any]any, acc any) any {
	if pairp(csRem) {
		c := alHead(csRem)
		if (alTruthy(xaSbHasP(c, dm)) && (!(alHas(seen, c)))) {
			return xaCwhAffBfs(alCons(c, wl), alTail(csRem), callers, dm, alPut(seen, c, true), alCons(c, acc))
		} else {
			return xaCwhAffBfs(wl, alTail(csRem), callers, dm, seen, acc)
		}
	} else if (wl == nil) {
		return alCons(acc, seen)
	} else {
		nm := alHead(wl)
		cs := xaSbGetVal(nm, callers)
		return xaCwhAffBfs(
			alTail(wl),
			func() any { if (cs == nil) { return nil }; return mapKeys(cs) }(),
			callers,
			dm,
			seen,
			acc,
		)
	}
}

// Resets return kinds of affected defs `xs` to `'bot` while leaving all unaffected entries of `rk` intact.
// local
func xaCwhResetRk(xs any, rk any) any {
	if (xs == nil) {
		return rk
	} else {
		return xaCwhResetRk(alTail(xs), xaSbPut(alHead(xs), alSym("bot"), rk))
	}
}

// Incremental closed-world walk under `hyps`: re-runs `xa-air-l-cw-fix` only on the backward-reachable affected subset
// from `hyps` (reusing `base`'s converged return kinds, caller graph, memo caches, and logs for all unaffected defs).
// local
func xaCwhPassInc(defs any, sqs any, ir any, cands any, fnSigs any, elig any, hyps any, base any) any {
	logs0 := nth(2, base)
	if (logs0 == nil) {
		return xaCwhPass(defs, sqs, ir, cands, fnSigs, elig, hyps)
	} else {
		dm := alHead(ir)
		names := alTail(ir)
		ctxB := nth(1, base)
		rk0 := alVecRef(ctxB, 4)
		callers0 := alVecRef(ctxB, 5)
		bcache0 := alVecRef(ctxB, 8)
		rcache0 := alVecRef(ctxB, 9)
		aff := xaCwhAffSeed(mapKeys(hyps), callers0, dm, nil, map[any]any{})
		affList := alHead(aff)
		affSet := alTail(aff)
		eh := alCons(elig, hyps)
		if (affList == nil) {
			sctx := []any{
				cands,
				fnSigs,
				xaAirLCwInitProofs(mapKeys(cands), cands, map[any]any{}),
				map[any]any{},
				rk0,
				map[any]any{},
				nil,
				nil,
				bcache0,
				rcache0,
				eh,
				map[any]any{},
				map[any]any{},
			}
			return xaAirLCwScanLogged(defs, sqs, dm, logs0, sctx, map[any]any{})
		} else {
			rkSeed := xaCwhResetRk(affList, rk0)
			ctx0 := []any{
				cands,
				fnSigs,
				map[any]any{},
				map[any]any{},
				rkSeed,
				callers0,
				nil,
				nil,
				bcache0,
				rcache0,
				eh,
				map[any]any{},
				map[any]any{},
			}
			fx_2 := xaAirLCwFix(affList, affSet, dm, ctx0, alWrap((alWrap((8 * xaListLen(names))) + 64)), logs0)
			ctx1 := alHead(fx_2)
			sctx := []any{
				cands,
				fnSigs,
				xaAirLCwInitProofs(mapKeys(cands), cands, map[any]any{}),
				map[any]any{},
				alVecRef(ctx1, 4),
				map[any]any{},
				nil,
				nil,
				alVecRef(ctx1, 8),
				alVecRef(ctx1, 9),
				eh,
				map[any]any{},
				map[any]any{},
			}
			if (alTail(fx_2) == nil) {
				return xaAirLCwScanDefs(defs, sqs, sctx, map[any]any{})
			} else {
				return xaAirLCwScanLogged(defs, sqs, dm, alTail(fx_2), sctx, map[any]any{})
			}
		}
	}
}

// Closed-world analysis with verified parameter kind hypotheses: the walk without hypotheses when no helper seeds one,
// else the first walk under which every remaining hypothesis holds (at most 5 rounds, then none).
func xaCwhSolve(defs any, sqs any, cands any, fnSigs any, elig any) any {
	ir := xaAirLCwInferDefs(defs, sqs, map[any]any{}, nil)
	b0 := xaCwhPassRaw(defs, sqs, ir, cands, fnSigs, elig, map[any]any{})
	sr0 := nth(0, b0)
	seeds := xaCwhSeeds(defs, sqs, elig, alHead(sr0), map[any]any{})
	if (alLen(seeds) == 0) {
		return sr0
	} else {
		return xaCwhIterInc(defs, sqs, ir, cands, fnSigs, elig, seeds, sr0, b0, 0)
	}
}

// Incremental re-walk under `hyps` until no hypothesis fails; `sr0`/`b0` hold the base walk without hypotheses.
// local
func xaCwhIterInc(defs any, sqs any, ir any, cands any, fnSigs any, elig any, hyps any, sr0 any, b0 any, round any) any {
	sr := xaCwhPassInc(defs, sqs, ir, cands, fnSigs, elig, hyps, b0)
	pr := xaCwhPrune(mapKeys(hyps), hyps, alVecRef(alHead(sr), 11), alVecRef(alHead(sr), 3), nil)
	if (!alTruthy(alTail(pr))) {
		return sr
	} else if ((round >= 4) || (alLen(alHead(pr)) == 0)) {
		return sr0
	} else {
		return xaCwhIterInc(defs, sqs, ir, cands, fnSigs, elig, alHead(pr), sr0, b0, alWrap((round + 1)))
	}
}

// Hypotheses without the ones a call failed (all of a helper that escaped or was never called); `(hyps . changed)`.
func xaCwhPrune(names any, hyps any, tr any, esc any, changed any) any {
	if (names == nil) {
		return alCons(hyps, changed)
	} else {
		nm := alHead(names)
		te := xaSbGetVal(nm, tr)
		hs := xaSbGetVal(nm, hyps)
		nhs := func() any { if ((te == nil) || alTruthy(xaSbHasP(nm, esc))) { return nil }; return xaCwhKeep(hs, nth(2, te), nil) }()
		if alEqual(nhs, hs) {
			return xaCwhPrune(alTail(names), hyps, tr, esc, changed)
		} else if alTruthy(xaAirLHasNonnilP(nhs)) {
			return xaCwhPrune(alTail(names), xaSbPut(nm, nhs, hyps), tr, esc, true)
		} else {
			return xaCwhPrune(alTail(names), alDel(hyps, nm), tr, esc, true)
		}
	}
}

// Hypotheses `hs` with each slot every call did not satisfy (`oks`) cleared.
func xaCwhKeep(hs any, oks any, acc any) any {
	if (!pairp(hs)) {
		return reverse(acc)
	} else {
		return xaCwhKeep(
			alTail(hs),
			func() any { if pairp(oks) { return alTail(oks) }; return nil }(),
			alCons(func() any { if ((!(alHead(hs) == nil)) && pairp(oks) && alTruthy(alHead(oks))) { return alHead(hs) }; return nil }(), acc),
		)
	}
}

// Seed hypotheses from the tracking of a walk without them: per eligible, non-escaped helper, its parameters' seeds. A
// plain-vector seed needs a single-form, setq-free, self-tail loop body: the shape whose entry guards the self-tail
// bypass (xa-air-l-s1-plan) skips on every iteration.
func xaCwhSeeds(defs any, sqs any, elig any, ctx any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		te := func() any { if (stringp(nm) && alEq(xaSbGetVal(nm, elig), d) && (!(alTruthy(xaSbHasP(nm, alVecRef(ctx, 3)))))) { return xaSbGetVal(nm, alVecRef(ctx, 11)) }; return nil }()
		body := nth(4, d)
		sq := alHead(sqs)
		loopP := alAnd(
			pairp(te),
			func() any {
				return alAnd(
					pairp(body),
					func() any {
						return alAnd(
							(alTail(body) == nil),
							func() any {
								return alAnd(
									((sq == nil) || (alLen(sq) == 0)),
									func() any {
										return alAnd(
											xaAirLCwTailSelfP(nm, body),
											func() any {
												return xaAirLS1MentionsP([]any{alHead(body)}, alSym(nm))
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
		hs := func() any { if (te == nil) { return nil }; return xaCwhSeedParams(nth(9, d), xaAirLCwGuards(d), nth(0, te), nth(1, te), sq, loopP, nil) }()
		return xaCwhSeeds(
			alTail(defs),
			alTail(sqs),
			elig,
			ctx,
			func() any { if alTruthy(xaAirLHasNonnilP(hs)) { return xaSbPut(nm, hs, acc) }; return acc }(),
		)
	}
}

// Per-parameter seeds: the record kind every record-passing call agreed on, for an unguarded or `map`-guarded
// parameter, or the plain-vector kind for an unguarded or `vec`-guarded loop parameter some call passes one; never a
// parameter the body reassigns (`sq`).
func xaCwhSeedParams(rnames any, gs any, rs any, ps any, sq any, loopP any, acc any) any {
	if (!pairp(rnames)) {
		return reverse(acc)
	} else {
		pn := alHead(rnames)
		g := func() any { if pairp(gs) { return alHead(gs) }; return nil }()
		r := func() any { if pairp(rs) { return alHead(rs) }; return nil }()
		h := func() any {
			if ((!stringp(pn)) || ((!(sq == nil)) && alTruthy(xaSbHasP(pn, sq)))) {
				return nil
			} else if (((g == nil) || alEqual(g, "map")) && alTruthy(xaRecCwKP(r))) {
				return r
			} else if alEqual(g, "list") {
				return "plist"
			} else if (alTruthy(loopP) && pairp(ps) && alTruthy(alHead(ps)) && ((g == nil) || alEqual(g, "vec"))) {
				return xaCwhPlainKind()
			} else {
				return nil
			}
		}()
		return xaCwhSeedParams(
			alTail(rnames),
			func() any { if pairp(gs) { return alTail(gs) }; return nil }(),
			func() any { if pairp(rs) { return alTail(rs) }; return nil }(),
			func() any { if pairp(ps) { return alTail(ps) }; return nil }(),
			sq,
			loopP,
			alCons(h, acc),
		)
	}
}

// Apply verified hypotheses (`eh`, context slot 10) to the rewritten definitions: a `(kind map)` fact on each record
// parameter, and a never-failing `__xa_plain_vec_p` guard around the body for each plain-vector one.
func xaCwhApplyDefs(defs any, sqs any, eh any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		hs := func() any { if (pairp(eh) && stringp(nth(0, d))) { return xaSbGetVal(nth(0, d), alTail(eh)) }; return nil }()
		return xaCwhApplyDefs(
			alTail(defs),
			alTail(sqs),
			eh,
			alCons(func() any {
				if (hs == nil) {
					return d
				} else {
					return xaDwsDefKeep(
						d,
						alCons(nth(0, d), alCons(xaCwhMapFacts(nth(1, d), hs, nil), alCons(nth(2, d), alCons(nth(3, d), alCons(xaCwhWrapPlain(nth(4, d), nth(9, d), hs), xaAirLDefTail(d, 5)))))),
					)
				}
			}(), acc),
		)
	}
}

// Parameter specs with `(kind map)` / `(kind list)` added for verified record / proper-list hypotheses.
func xaCwhMapFacts(ps any, hs any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		f0 := func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return nth(2, p) }; return nil }()
		h := func() any { if pairp(hs) { return alHead(hs) }; return nil }()
		nf := func() any {
			if alTruthy(xaRecCwKP(h)) {
				return []any{"kind", "map"}
			} else if alEqual(h, "plist") {
				return []any{"kind", "list"}
			} else {
				return nil
			}
		}()
		addP := ((!(nf == nil)) && pairp(p) && pairp(alTail(p)) && (!(alTruthy(xaAirH2lBceMemFactP(nf, f0)))))
		return xaCwhMapFacts(
			alTail(ps),
			func() any { if pairp(hs) { return alTail(hs) }; return nil }(),
			alCons(func() any { if alTruthy(addP) { return []any{nth(0, p), nth(1, p), alCons(nf, f0)} }; return p }(), acc),
		)
	}
}

// Single-form body wrapped in one `(if (__xa_plain_vec_p p) ... (__xa_b_error ...))` guard per plain-vector parameter,
// the synthesized guard shape xa-air-l-s1-plan peels.
func xaCwhWrapPlain(body any, rnames any, hs any) any {
	if ((!pairp(body)) || (!(alTail(body) == nil))) {
		return body
	} else {
		return []any{xaCwhWrapPlainLoop(alHead(body), rnames, hs)}
	}
}

// Worker of `xa-cwh-wrap-plain`.
func xaCwhWrapPlainLoop(core any, rnames any, hs any) any {
	if ((!pairp(rnames)) || (!pairp(hs))) {
		return core
	} else {
		return xaCwhWrapPlainLoop(
			func() any {
				if (alTruthy(xaCwhPlainKP(alHead(hs))) && stringp(alHead(rnames))) {
					return []any{
						alSym("if"),
						[]any{alSym("__xa_plain_vec_p"), alSym(alHead(rnames))},
						core,
						[]any{alSym("__xa_b_error"), "Runtime type error\n"},
					}
				} else {
					return core
				}
			}(),
			alTail(rnames),
			alTail(hs),
		)
	}
}

// local
func xaAirOptGvnValElStoreP(op any, args any, valtbl any) any {
	if (alEqual(op, "l.storex") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		pairp(alTail(alTail(alTail(args)))) &&
		pairp(alTail(alTail(alTail(alTail(args)))))) {
		base := nth(1, args)
		idx := nth(2, args)
		off := nth(4, args)
		return alAnd(
			alEq(xaAirVOpTag(base), alSym("var")),
			func() any {
				return alAnd(
					xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(base), valtbl), "val"),
					func() any {
						return (alEq(xaAirVOpTag(off), alSym("imm-i")) &&
							numberp(xaAirVOpArg1(off)) &&
							(xaAirVOpArg1(off) >= 11) &&
							(!(alEq(xaAirVOpTag(idx), alSym("imm-i")) &&
								numberp(xaAirVOpArg1(idx)) &&
								(xaAirVOpArg1(idx) < 0))))
					},
				)
			},
		)
	} else if (alEqual(op, "l.store") && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
		base := nth(1, args)
		off := nth(2, args)
		return alAnd(
			alEq(xaAirVOpTag(base), alSym("var")),
			func() any {
				return alAnd(
					xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(base), valtbl), "val"),
					func() any {
						return (alEq(xaAirVOpTag(off), alSym("imm-i")) &&
							numberp(xaAirVOpArg1(off)) &&
							(xaAirVOpArg1(off) >= 11))
					},
				)
			},
		)
	} else {
		return nil
	}
}

// local
func xaAirOptGvnStoreKeepKeyP(k any, valElP any, valtbl any) any {
	if (!alTruthy(xaAirOptGvnKeyMemP(k))) {
		return true
	} else if (!alTruthy(valElP)) {
		return nil
	} else if alEqual(k, "l.tc.load:sandbox") {
		return true
	} else if alTruthy(stringEqAt(k, 0, "l.load.imm:")) {
		return true
	} else if alTruthy(stringEqAt(k, 0, "l.load:var:-5:i64:")) {
		return true
	} else if (alTruthy(stringEqAt(k, 0, "l.load:var:3:i64:")) && (alLen(k) > 17)) {
		return xaAirOptLicmPvecKindP(xaAirVValFacts(alSub(k, 17, alLen(k)), valtbl))
	} else {
		return nil
	}
}

// Filter GVN state across a plain store via O(1) safe-pm check + unordered `map-fold` (zero `map-keys` sort).
func xaAirOptGvnFilterStore(av any, op any, args any, valtbl any) any {
	m := alVecRef(av, 0)
	spm := xaAirOptGvnAvSafe(av)
	if ((alLen(m) == 0) || alEq(alVecRef(spm, 0), m)) {
		return av
	} else {
		valElP := xaAirOptGvnValElStoreP(op, args, valtbl)
		pm := alMapFold(func(acc any, k any, ent any) any {
			if ((!(ent == nil)) && alTruthy(xaAirOptGvnStoreKeepKeyP(k, valElP, valtbl))) {
				return xaAirOptPmapAdd(acc, k, ent)
			} else {
				return acc
			}
		}, xaAirOptPmapEmpty(), m)
		if (alVecRef(pm, 2) == alLen(m)) {
			return av
		} else {
			return []any{alVecRef(pm, 0), alVecRef(pm, 1), alVecRef(pm, 2), spm}
		}
	}
}

// local
func xaAirPtwKindOkP(k any) any {
	return (alEq(k, alSym("i64")) ||
		alEq(k, alSym("f64")) ||
		alEq(k, alSym("i32")) ||
		alEq(k, alSym("f32")) ||
		alEq(k, alSym("u8")))
}

// local
func xaAirPtwKindStr(k any) any {
	if alEq(k, alSym("i64")) {
		return "i64-vec"
	} else if alEq(k, alSym("f64")) {
		return "f64-vec"
	} else if alEq(k, alSym("i32")) {
		return "i32-vec"
	} else if alEq(k, alSym("f32")) {
		return "f32-vec"
	} else if alEq(k, alSym("u8")) {
		return "u8-vec"
	} else {
		return nil
	}
}

// local
func xaAirPtwTrapRtP(rtn any) any {
	return alAnd(
		stringp(rtn),
		func() any {
			return alAnd(
				(!(alEqual(rtn, "rt_err_i64_msg"))),
				func() any {
					return alOr(
						stringEqAt(rtn, 0, "rt_err_"),
						func() any {
							return alOr(
								stringEqAt(rtn, 0, "rt_prim_oob"),
								func() any {
									return alOr(stringEqAt(rtn, 0, "rt_w1d_err_"), func() any { return alEqual(rtn, "rt_sb_stack_err") })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Pure read-only zero-alloc-on-return runtime callees safe inside `<fn>__pwf` twins (cannot allocate or trigger GC on
// any returning path, so the entry `rt_w1d_vec_writable` proof holds; `rt_b_vec_ref` is excluded because raw-f64
// structs box via `rt_f64_box`; `rt_b_u8_vec_eq_range` never charges sandbox fuel since twin entry proves `sandbox != 2`).
// local
func xaAirPtwRoRtP(rtn any) any {
	return (stringp(rtn) &&
		(alEqual(rtn, "rt_b_u8_vec_ref") ||
			alEqual(rtn, "rt_b_i32_vec_ref") ||
			alEqual(rtn, "rt_b_u8_vec_u16_at") ||
			alEqual(rtn, "rt_b_u8_vec_u32_at") ||
			alEqual(rtn, "rt_b_u8_vec_u56_at") ||
			alEqual(rtn, "rt_b_char_code_at") ||
			alEqual(rtn, "rt_b_u8_vec_eq_range") ||
			alEqual(rtn, "rt_b_car") ||
			alEqual(rtn, "rt_b_cdr")))
}

// local
func xaAirPtwFbipRtP(rtn any) any {
	k := xaAirPwfRtKind(rtn)
	return alAnd((!(k == nil)), func() any { return xaAirPtwKindOkP(k) })
}

// local
func xaAirPtwSitesKindOkP(sites any) any {
	if (sites == nil) {
		return true
	} else if (!(alTruthy(xaAirPtwKindOkP(nth(5, alHead(sites)))))) {
		return nil
	} else {
		return xaAirPtwSitesKindOkP(alTail(sites))
	}
}

// local
func xaAirPtwHasPfxP(ks any) any {
	if (ks == nil) {
		return nil
	} else if (stringp(alHead(ks)) && alTruthy(stringEqAt(alHead(ks), 0, "ptw_"))) {
		return true
	} else {
		return xaAirPtwHasPfxP(alTail(ks))
	}
}

// local
func xaAirPtwInIntsP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if (x == alHead(xs)) {
		return true
	} else {
		return xaAirPtwInIntsP(x, alTail(xs))
	}
}

// True when every predecessor edge of block `f` originates inside `guards` (making `f` 100% dead in `<fn>__pwf`).
// local
func xaAirPtwFpredsAllGuardsP(es any, guards any) any {
	if (es == nil) {
		return true
	} else if (!(alTruthy(xaAirPtwInIntsP(nth(0, alHead(es)), guards)))) {
		return nil
	} else {
		return xaAirPtwFpredsAllGuardsP(alTail(es), guards)
	}
}

// Collect fail blocks of `sites` whose every predecessor is in `guards` (dead after PTW skips `guards`).
// local
func xaAirPtwCollectDeadf(sites any, preds any, acc any) any {
	if (sites == nil) {
		return acc
	} else {
		s := alHead(sites)
		f := nth(3, s)
		es := alGet(preds, f)
		return xaAirPtwCollectDeadf(
			alTail(sites),
			preds,
			func() any { if (pairp(es) && alTruthy(xaAirPtwFpredsAllGuardsP(es, nth(6, s)))) { return alPut(acc, f, true) }; return acc }(),
		)
	}
}

// Collect cold 4-inst fbox fail blocks belonging strictly to recognized sites whose vector & kind match.
// local
func xaAirPtwCollectFbox(sites any, blocks any, acc any) any {
	if (sites == nil) {
		return acc
	} else {
		s := alHead(sites)
		f := nth(3, s)
		m := xaAirPtwMatchFboxCold(alVecRef(blocks, f))
		return xaAirPtwCollectFbox(
			alTail(sites),
			blocks,
			func() any { if ((!(m == nil)) && alEq(nth(0, m), nth(5, s)) && alEqual(xaAirPwfVar(nth(1, m)), nth(4, s))) { return alPut(acc, f, true) }; return acc }(),
		)
	}
}

// local
func xaAirPtwOvfAluP(op any) any {
	return (alEqual(op, "l.add.ovf") || alEqual(op, "l.sub.ovf") || alEqual(op, "l.mul.ovf"))
}

// local
func xaAirPtwMatchFboxCold(blk any) any {
	insts := xaAirBlkInsts(blk)
	term := xaAirBlkTerm(blk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
		(xaAirBlkParams(blk) == nil) &&
		(xaAirVNinsts(insts) == 4) &&
		(!(term == nil)) &&
		alEqual(alStr(xaAirTermOp(term)), "jump") &&
		pairp(targs) &&
		(alTail(targs) == nil) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")))) {
		return nil
	} else {
		i0 := xaAirVInstAt(insts, 0)
		i1 := xaAirVInstAt(insts, 1)
		i2 := xaAirVInstAt(insts, 2)
		i3 := xaAirVInstAt(insts, 3)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		a3 := xaAirInstArgs(i3)
		p0 := xaAirPwfDst(i0)
		bx := xaAirPwfDst(i2)
		dst := xaAirPwfDst(i3)
		rtn := func() any { if (alEqual(xaAirPwfOp(i3), "call.rt") && (xaListLen(a3) == 4) && (!(dst == nil))) { return xaAirVCalleeName(a3) }; return nil }()
		kind := func() any {
			if alEqual(rtn, "rt_fbip_f64_vec_set") {
				return alSym("f64")
			} else if alEqual(rtn, "rt_fbip_f32_vec_set") {
				return alSym("f32")
			} else {
				return nil
			}
		}()
		if ((!(kind == nil)) &&
			(!(p0 == nil)) &&
			(!(bx == nil)) &&
			(xaAirInstAttrs(i0) == nil) &&
			(xaAirInstAttrs(i1) == nil) &&
			(xaAirInstAttrs(i2) == nil) &&
			(xaAirInstAttrs(i3) == nil) &&
			alEqual(xaAirPwfOp(i0), "l.alloc") &&
			alEqual(a0, []any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}}) &&
			alEqual(xaAirPwfOp(i1), "l.store") &&
			(xaListLen(a1) == 4) &&
			alEqual(nth(0, a1), []any{alSym("imm-type"), "f64"}) &&
			alEqual(xaAirPwfVar(nth(1, a1)), p0) &&
			alEqual(nth(2, a1), []any{alSym("imm-i"), 8}) &&
			alEqual(xaAirPwfOp(i2), "l.tag") &&
			(xaListLen(a2) == 2) &&
			alEqual(xaAirPwfVar(nth(0, a2)), p0) &&
			alEqual(nth(1, a2), []any{alSym("imm-i"), 5}) &&
			alEqual(xaAirPwfVar(nth(3, a3)), bx)) {
			return []any{
				kind,
				nth(1, a3),
				nth(2, a3),
				nth(3, a1),
				dst,
				xaAirVOpArg1(alHead(targs)),
				xaAirVOpArg2(alHead(targs)),
				p0,
				bx,
			}
		} else {
			return nil
		}
	}
}

// Scan instructions of one block for strict no-alloc/no-GC/no-sandbox eligibility; returns (ok . callees).
// Direct calls are tagged `'call`; tailcalls are tagged `'tc` in `xa-air-ptw-scan-blks`.
// local
func xaAirPtwScanInsts(insts any, i any, n any, callees any) any {
	if (i >= n) {
		return alCons(true, callees)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		if (alTruthy(xaAirPwfSafeInstP(ins)) || alTruthy(xaAirPtwOvfAluP(op))) {
			return xaAirPtwScanInsts(insts, alWrap((i + 1)), n, callees)
		} else if alEqual(op, "call.rt") {
			rtn := xaAirVCalleeName(args)
			if (alTruthy(xaAirPtwTrapRtP(rtn)) ||
				alTruthy(xaAirPtwFbipRtP(rtn)) ||
				alTruthy(xaAirPtwRoRtP(rtn))) {
				return xaAirPtwScanInsts(insts, alWrap((i + 1)), n, callees)
			} else {
				return alCons(nil, nil)
			}
		} else if (alEqual(op, "call") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "wproof"))))) {
			return xaAirPtwScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				alCons(alCons(alSym("call"), alCons(alStr(xaAirVOpArg1(alHead(args))), alTail(args))), callees),
			)
		} else {
			return alCons(nil, nil)
		}
	}
}

// Scan all blocks of fn for no-alloc/no-GC eligibility (`deadf` & cold fbox blocks are replaced in `<fn>__pwf`).
// local
func xaAirPtwScanBlks(blocks any, b any, nb any, deadf any, fboxm any, callees any) any {
	if (b >= nb) {
		return alCons(true, callees)
	} else if (alHas(deadf, b) || alHas(fboxm, b)) {
		return xaAirPtwScanBlks(blocks, alWrap((b + 1)), nb, deadf, fboxm, callees)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) {
			return alCons(nil, nil)
		} else {
			ir := xaAirPtwScanInsts(insts, 0, xaAirVNinsts(insts), callees)
			if (!alTruthy(alHead(ir))) {
				return alCons(nil, nil)
			} else if (alEqual(top, "jump") ||
				alEqual(top, "br") ||
				alEqual(top, "switch") ||
				alEqual(top, "ret") ||
				alEqual(top, "trap") ||
				alEqual(top, "unreachable")) {
				return xaAirPtwScanBlks(blocks, alWrap((b + 1)), nb, deadf, fboxm, alTail(ir))
			} else if (alEqual(top, "tailcall") &&
				pairp(targs) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirTermAttrs(term), "wproof"))))) {
				return xaAirPtwScanBlks(
					blocks,
					alWrap((b + 1)),
					nb,
					deadf,
					fboxm,
					alCons(alCons(alSym("tc"), alCons(alStr(xaAirVOpArg1(alHead(targs))), alTail(targs))), alTail(ir)),
				)
			} else {
				return alCons(nil, nil)
			}
		}
	}
}

// local
func xaAirPtwHasLoopP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "loop-header")) {
		return true
	} else {
		return xaAirPtwHasLoopP(blocks, alWrap((b + 1)), nb)
	}
}

// local
func xaAirPtwSitesKind(sites any, k any) any {
	if (sites == nil) {
		return k
	} else {
		sk := nth(5, alHead(sites))
		if (k == nil) {
			return xaAirPtwSitesKind(alTail(sites), sk)
		} else if alEq(k, sk) {
			return xaAirPtwSitesKind(alTail(sites), k)
		} else {
			return alSym("mix")
		}
	}
}

// local
func xaAirPtwAllNames(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaAirPtwAllNames(alTail(fns), alPut(acc, xaAirFnName(alHead(fns)), true))
	}
}

// Analyze one function into `#(fn plist avail-ps kind sites callees blkidx rr preds deadf)` or nil.
// local
func xaAirPtwAnalyzeFn(fn any, allNames any) any {
	fname := xaAirFnName(fn)
	flen := alLen(fname)
	attrs := xaAirFnAttrs(fn)
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	elig := alAnd(
		(nb >= 2),
		func() any {
			return alAnd(
				xaAirVHasAttrP(attrs, "loop-opt"),
				func() any {
					return ((!(alTruthy(xaAirVHasAttrP(attrs, "entry")))) &&
						(!(alTruthy(xaAirVHasAttrP(attrs, "acr-preempt")))) &&
						(!(alTruthy(xaAirVHasAttrP(attrs, "wproof-calls")))) &&
						(!(alTruthy(xaAirVHasAttrP(attrs, "ffi-export")))) &&
						(!((flen >= 5) && alTruthy(stringEqAt(fname, alWrap((flen - 5)), "__pwf")))) &&
						(!(alHas(allNames, alCat(fname, "__pwf")))) &&
						(!alTruthy(xaAirPtwHasPfxP(mapKeys(xaAirFnBlkidx(fn))))) &&
						(!alTruthy(xaAirPtwHasPfxP(mapKeys(xaAirFnValtbl(fn))))))
				},
			)
		},
	)
	if (!alTruthy(elig)) {
		return nil
	} else {
		vps := xaAirPtwPickParams(xaAirBlkParams(alVecRef(blocks, 0)), 0, 2, nil)
		if (vps == nil) {
			return nil
		} else {
			blkidx := xaAirFnBlkidx(fn)
			cfg := xaAirPwfCfg(blocks, 0, nb, blkidx, map[any]any{}, map[any]any{})
			preds := alHead(cfg)
			defs := xaAirPwfDefs(blocks, 0, nb, nil, 0, map[any]any{})
			uses := xaAirPwfUses(blocks, 0, nb, map[any]any{})
			sites := xaAirPwfSites(blocks, 0, nb, preds, defs, uses, blkidx, nil)
			if (!alTruthy(xaAirPtwSitesKindOkP(sites))) {
				return nil
			} else {
				sk := xaAirPtwSitesKind(sites, nil)
				if alEq(sk, alSym("mix")) {
					return nil
				} else {
					deadf := xaAirPtwCollectDeadf(sites, preds, map[any]any{})
					fboxm := xaAirPtwCollectFbox(sites, blocks, map[any]any{})
					sr := xaAirPtwScanBlks(blocks, 0, nb, deadf, fboxm, nil)
					if (!alTruthy(alHead(sr))) {
						return nil
					} else {
						rr := xaAirOptBlksRpo(blocks, blkidx)
						p1 := []any{alHead(vps)}
						p2 := func() any { if pairp(alTail(vps)) { return []any{alHead(alTail(vps))} }; return nil }()
						plist := func() any {
							if ((sites == nil) || (p2 == nil)) {
								return p1
							} else if alTruthy(xaAirPtwLocalSitesOkP(alHead(rr), blocks, preds, deadf, sites, p1, sk)) {
								return p1
							} else if alTruthy(xaAirPtwLocalSitesOkP(alHead(rr), blocks, preds, deadf, sites, p2, sk)) {
								return p2
							} else {
								return vps
							}
						}()
						return []any{fn, plist, vps, sk, sites, alTail(sr), blkidx, rr, preds, deadf}
					}
				}
			}
		}
	}
}

// local
func xaAirPtwCollect(fns any, allNames any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		r := xaAirPtwAnalyzeFn(alHead(fns), allNames)
		return xaAirPtwCollect(
			alTail(fns),
			allNames,
			func() any { if (r == nil) { return acc }; return alPut(acc, xaAirFnName(alHead(fns)), r) }(),
		)
	}
}

// local
func xaAirPtwPropKindCallees(cs any, cands any, k any, maxnp any) any {
	if (cs == nil) {
		return alCons(k, maxnp)
	} else {
		cn := alHead(alTail(alHead(cs)))
		cr := alGet(cands, cn)
		ck := func() any { if (cr == nil) { return nil }; return alVecRef(cr, 3) }()
		cnp := func() any { if (cr == nil) { return 1 }; return xaListLen(alVecRef(cr, 1)) }()
		nnp := func() any { if (cnp > maxnp) { return cnp }; return maxnp }()
		if (ck == nil) {
			return xaAirPtwPropKindCallees(alTail(cs), cands, k, nnp)
		} else if (k == nil) {
			return xaAirPtwPropKindCallees(alTail(cs), cands, ck, nnp)
		} else if alEq(k, ck) {
			return xaAirPtwPropKindCallees(alTail(cs), cands, k, nnp)
		} else {
			return alCons(alSym("mix"), nnp)
		}
	}
}

// local
func xaAirPtwPropKindsStep(ks any, cands any, chg any) any {
	if (ks == nil) {
		return alCons(cands, chg)
	} else {
		nm := alHead(ks)
		r := alGet(cands, nm)
		k0 := alVecRef(r, 3)
		pl0 := alVecRef(r, 1)
		vps := alVecRef(r, 2)
		pr := xaAirPtwPropKindCallees(alVecRef(r, 5), cands, k0, xaListLen(pl0))
		nk := alHead(pr)
		nnp := alTail(pr)
		newK := func() any { if ((k0 == nil) && (!(nk == nil)) && (!(alEq(nk, alSym("mix"))))) { return nk }; return k0 }()
		newPl := xaAirPtwInferCallerPl(alVecRef(r, 5), cands, vps, pl0, alVecRef(r, 4), nnp)
		if ((!(alEq(newK, k0))) || (!(alEqual(newPl, pl0)))) {
			return xaAirPtwPropKindsStep(
				alTail(ks),
				alPut(cands, nm, []any{
					alVecRef(r, 0),
					newPl,
					vps,
					newK,
					alVecRef(r, 4),
					alVecRef(r, 5),
					alVecRef(r, 6),
					alVecRef(r, 7),
					alVecRef(r, 8),
					alVecRef(r, 9),
				}),
				true,
			)
		} else {
			return xaAirPtwPropKindsStep(alTail(ks), cands, chg)
		}
	}
}

// local
func xaAirPtwPropKinds(cands any, rounds any) any {
	if (rounds <= 0) {
		return cands
	} else {
		pr := xaAirPtwPropKindsStep(mapKeys(cands), cands, nil)
		if alTruthy(alTail(pr)) {
			return xaAirPtwPropKinds(alHead(pr), alWrap((rounds - 1)))
		} else {
			return alHead(pr)
		}
	}
}

// Direct `call` callees must be in `cands` without external tailcall exits, or in `ro-fns`; `tailcall` may exit anywhere.
// local
func xaAirPtwCalleesInP(cs any, cands any, roFns any, extTc any) any {
	if (cs == nil) {
		return true
	} else {
		c := alHead(cs)
		tag := alHead(c)
		cn := alHead(alTail(c))
		if alEq(tag, alSym("tc")) {
			return xaAirPtwCalleesInP(alTail(cs), cands, roFns, extTc)
		} else if ((alHas(cands, cn) && (!(alHas(extTc, cn)))) || alHas(roFns, cn)) {
			return xaAirPtwCalleesInP(alTail(cs), cands, roFns, extTc)
		} else {
			return nil
		}
	}
}

// local
func xaAirPtwPruneCallees(ks any, cands any, roFns any, extTc any, chg any) any {
	if (ks == nil) {
		return alCons(cands, chg)
	} else {
		nm := alHead(ks)
		r := alGet(cands, nm)
		if ((!(alVecRef(r, 3) == nil)) &&
			alTruthy(xaAirPtwCalleesInP(alVecRef(r, 5), cands, roFns, extTc))) {
			return xaAirPtwPruneCallees(alTail(ks), cands, roFns, extTc, chg)
		} else {
			return xaAirPtwPruneCallees(alTail(ks), alDel(cands, nm), roFns, extTc, true)
		}
	}
}

// True when every required writable param `(idx . _)` in `plist` has its call-site arg proven of kind `sk` in `st`.
// For multi-param twins (`multi-p`), requires every writable arg to carry a non-nil, pairwise-distinct object provenance
// root (so `v` and `v2 = l.copy v`, or unknown-origin call returns, cannot bypass disjointness on twin-to-twin calls).
// local
func xaAirPtwCallArgsOkLoop(plist any, cargs any, st any, sk any, multiP any, seen any) any {
	if (plist == nil) {
		return true
	} else {
		ca := nth(alHead(alHead(plist)), cargs)
		cv := func() any { if (ca == nil) { return nil }; return xaAirPwfVar(ca) }()
		ve := func() any { if (cv == nil) { return nil }; return alGet(st, cv) }()
		vr := xaAirPtwVroot(ve)
		if ((!(cv == nil)) &&
			alEq(xaAirPtwVk(ve), sk) &&
			((!alTruthy(multiP)) || ((!(vr == nil)) && (!(alHas(seen, vr)))))) {
			return xaAirPtwCallArgsOkLoop(
				alTail(plist),
				cargs,
				st,
				sk,
				multiP,
				func() any { if alTruthy(multiP) { return alPut(seen, vr, true) }; return seen }(),
			)
		} else {
			return nil
		}
	}
}

func xaAirPtwCallArgsOkP(plist any, cargs any, st any, sk any) any {
	return xaAirPtwCallArgsOkLoop(
		plist,
		cargs,
		st,
		sk,
		(pairp(plist) && pairp(alTail(plist))),
		map[any]any{},
	)
}

// local
func xaAirPtwXferInsts(insts any, i any, n any, st any, cands any, roFns any, retp any) any {
	if (i >= n) {
		return alCons(true, st)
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
			return xaAirPtwXferInsts(insts, alWrap((i + 1)), n, st1, cands, roFns, retp)
		} else if alEqual(op, "call") {
			cn := alStr(xaAirVOpArg1(alHead(args)))
			cr := alGet(cands, cn)
			if (!(cr == nil)) {
				if (!(alTruthy(xaAirPtwCallArgsOkP(alVecRef(cr, 1), alTail(args), st, alVecRef(cr, 3))))) {
					return alCons(nil, st)
				} else {
					rk := alGet(retp, cn)
					st1 := func() any {
						if (dst == nil) {
							return st
						} else if (rk == nil) {
							return xaAirPwfKill(st, dst)
						} else {
							return alPut(st, dst, alCons(rk, nil))
						}
					}()
					return xaAirPtwXferInsts(insts, alWrap((i + 1)), n, st1, cands, roFns, retp)
				}
			} else if alHas(roFns, cn) {
				return xaAirPtwXferInsts(
					insts,
					alWrap((i + 1)),
					n,
					xaAirPtwKillDsts(xaAirInstDsts(ins), st),
					cands,
					roFns,
					retp,
				)
			} else {
				return alCons(nil, st)
			}
		} else if (alEqual(op, "call.rt") && alTruthy(xaAirPtwFbipRtP(xaAirVCalleeName(args)))) {
			fk := xaAirPwfRtKind(xaAirVCalleeName(args))
			v := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirPwfVar(nth(1, args)) }; return nil }()
			ve := func() any { if (v == nil) { return nil }; return alGet(st, v) }()
			ok := ((!(v == nil)) && alEq(xaAirPtwVk(ve), fk))
			if (!alTruthy(ok)) {
				return alCons(nil, st)
			} else {
				st1 := func() any { if (dst == nil) { return st }; return alPut(st, dst, ve) }()
				return xaAirPtwXferInsts(insts, alWrap((i + 1)), n, st1, cands, roFns, retp)
			}
		} else {
			return xaAirPtwXferInsts(
				insts,
				alWrap((i + 1)),
				n,
				xaAirPtwKillDsts(xaAirInstDsts(ins), st),
				cands,
				roFns,
				retp,
			)
		}
	}
}

// local
func xaAirPtwKillDsts(ds any, st any) any {
	if (ds == nil) {
		return st
	} else {
		return xaAirPtwKillDsts(alTail(ds), xaAirPwfKill(st, xaAirVDstName(alHead(ds))))
	}
}

// local
func xaAirPtwMeetTwo(ks any, m1 any, m2 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		mv := xaAirPtwMeetVal(alGet(m1, k), alGet(m2, k))
		return xaAirPtwMeetTwo(
			alTail(ks),
			m1,
			m2,
			func() any { if (mv == nil) { return acc }; return alPut(acc, k, mv) }(),
		)
	}
}

// local
func xaAirPtwJoinEdges(es any, exits any, params any, pacc any, stAcc any, firstP any, strictP any, deadf any) any {
	if (es == nil) {
		return alCons(stAcc, pacc)
	} else {
		e := alHead(es)
		pr := nth(0, e)
		if alHas(deadf, pr) {
			return xaAirPtwJoinEdges(alTail(es), exits, params, pacc, stAcc, firstP, strictP, deadf)
		} else {
			pst0 := alGet(exits, pr)
			if ((pst0 == nil) && (!alTruthy(strictP))) {
				return xaAirPtwJoinEdges(alTail(es), exits, params, pacc, stAcc, firstP, strictP, deadf)
			} else {
				pst := func() any { if (pst0 == nil) { return map[any]any{} }; return pst0 }()
				nst := func() any { if alTruthy(firstP) { return pst }; return xaAirPtwMeetTwo(mapKeys(stAcc), stAcc, pst, map[any]any{}) }()
				eargs := nth(2, e)
				np := xaAirPtwJoinPargs(params, eargs, pst, pacc, firstP, 0)
				return xaAirPtwJoinEdges(alTail(es), exits, params, np, nst, nil, strictP, deadf)
			}
		}
	}
}

// local
func xaAirPtwJoinPargs(params any, eargs any, pst any, pacc any, firstP any, idx any) any {
	if ((params == nil) || (eargs == nil)) {
		return pacc
	} else {
		pn := xaAirVParamName(alHead(params))
		av := xaAirPwfVar(alHead(eargs))
		ak := func() any { if (av == nil) { return nil }; return alGet(pst, av) }()
		mv := func() any { if alTruthy(firstP) { return ak }; return xaAirPtwMeetVal(alGet(pacc, pn), ak) }()
		np := func() any { if (mv == nil) { return xaAirPwfKill(pacc, pn) }; return alPut(pacc, pn, mv) }()
		return xaAirPtwJoinPargs(alTail(params), alTail(eargs), pst, np, firstP, alWrap((idx + 1)))
	}
}

// Remove every block parameter name from `st` before merging incoming edge-argument provenance.
// local
func xaAirPtwKillParams(params any, st any) any {
	if (params == nil) {
		return st
	} else {
		return xaAirPtwKillParams(alTail(params), xaAirPwfKill(st, xaAirVParamName(alHead(params))))
	}
}

// local
func xaAirPtwMergeParams(ks any, pm any, st any) any {
	if (ks == nil) {
		return st
	} else {
		return xaAirPtwMergeParams(alTail(ks), pm, alPut(st, alHead(ks), alGet(pm, alHead(ks))))
	}
}

// local
func xaAirPtwWalkPass(rpo any, blocks any, preds any, deadf any, cands any, roFns any, retp any, exits any, entrySt any, strictP any, okP any, retK any, retSeen any) any {
	if ((rpo == nil) || (!alTruthy(okP))) {
		return []any{okP, exits, retK, retSeen}
	} else {
		b := alHead(rpo)
		if alHas(deadf, b) {
			return xaAirPtwWalkPass(
				alTail(rpo),
				blocks,
				preds,
				deadf,
				cands,
				roFns,
				retp,
				exits,
				entrySt,
				strictP,
				okP,
				retK,
				retSeen,
			)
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
					return xaAirPtwMergeParams(mapKeys(alTail(jr)), alTail(jr), xaAirPtwKillParams(bps, alHead(jr)))
				}
			}()
			insts := xaAirBlkInsts(blk)
			xr := xaAirPtwXferInsts(insts, 0, xaAirVNinsts(insts), st0, cands, roFns, retp)
			if (!alTruthy(alHead(xr))) {
				return []any{nil, exits, nil, nil}
			} else {
				st1 := alTail(xr)
				term := xaAirBlkTerm(blk)
				top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
				targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
				if alEqual(top, "tailcall") {
					cn := alStr(xaAirVOpArg1(alHead(targs)))
					cr := alGet(cands, cn)
					tok := func() any { if (cr == nil) { return true }; return xaAirPtwCallArgsOkP(alVecRef(cr, 1), alTail(targs), st1, alVecRef(cr, 3)) }()
					rk := func() any { if ((!(cr == nil)) && alTruthy(tok)) { return alGet(retp, cn) }; return nil }()
					nrk := func() any {
						if (!alTruthy(retSeen)) {
							return rk
						} else if alEq(retK, rk) {
							return retK
						} else {
							return nil
						}
					}()
					return xaAirPtwWalkPass(
						alTail(rpo),
						blocks,
						preds,
						deadf,
						cands,
						roFns,
						retp,
						alPut(exits, b, st1),
						entrySt,
						strictP,
						tok,
						nrk,
						true,
					)
				} else if alEqual(top, "ret") {
					rv := func() any { if (pairp(targs) && (alTail(targs) == nil)) { return xaAirPwfVar(alHead(targs)) }; return nil }()
					rk := func() any { if (rv == nil) { return nil }; return xaAirPtwVk(alGet(st1, rv)) }()
					nrk := func() any {
						if (!alTruthy(retSeen)) {
							return rk
						} else if alEq(retK, rk) {
							return retK
						} else {
							return nil
						}
					}()
					return xaAirPtwWalkPass(
						alTail(rpo),
						blocks,
						preds,
						deadf,
						cands,
						roFns,
						retp,
						alPut(exits, b, st1),
						entrySt,
						strictP,
						true,
						nrk,
						true,
					)
				} else {
					return xaAirPtwWalkPass(
						alTail(rpo),
						blocks,
						preds,
						deadf,
						cands,
						roFns,
						retp,
						alPut(exits, b, st1),
						entrySt,
						strictP,
						true,
						retK,
						retSeen,
					)
				}
			}
		}
	}
}

// local
func xaAirPtwSitesOkP(sites any, exits any) any {
	if (sites == nil) {
		return true
	} else {
		s := alHead(sites)
		st := alGet(exits, nth(0, s))
		if ((!(st == nil)) && alEq(xaAirPtwVk(alGet(st, nth(4, s))), nth(5, s))) {
			return xaAirPtwSitesOkP(alTail(sites), exits)
		} else {
			return nil
		}
	}
}

// local
func xaAirPtwVerifyFp(rpo any, blocks any, preds any, deadf any, sites any, cands any, roFns any, retp any, est any, exits any, prevExits any, rounds any) any {
	if (rounds <= 0) {
		return alCons(nil, nil)
	} else {
		pr := xaAirPtwWalkPass(
			rpo,
			blocks,
			preds,
			deadf,
			cands,
			roFns,
			retp,
			exits,
			est,
			(!(prevExits == nil)),
			true,
			nil,
			nil,
		)
		if (!(alTruthy(nth(0, pr)))) {
			return alCons(nil, nil)
		} else {
			nex := nth(1, pr)
			if ((!(prevExits == nil)) && alEqual(nex, prevExits)) {
				if alTruthy(xaAirPtwSitesOkP(sites, nex)) {
					return []any{true, nth(2, pr), nex}
				} else {
					return alCons(nil, nil)
				}
			} else {
				return xaAirPtwVerifyFp(
					rpo,
					blocks,
					preds,
					deadf,
					sites,
					cands,
					roFns,
					retp,
					est,
					nex,
					nex,
					alWrap((rounds - 1)),
				)
			}
		}
	}
}

// local
func xaAirPtwVerifyRec(rec any, cands any, roFns any, retp any) any {
	fn := alVecRef(rec, 0)
	blocks := xaAirFnBlocks(fn)
	rpo := alHead(alVecRef(rec, 7))
	preds := alVecRef(rec, 8)
	deadf := alVecRef(rec, 9)
	sites := alVecRef(rec, 4)
	est := xaAirPtwSeedEst(alVecRef(rec, 1), alVecRef(rec, 3), map[any]any{})
	return xaAirPtwVerifyFp(
		rpo,
		blocks,
		preds,
		deadf,
		sites,
		cands,
		roFns,
		retp,
		est,
		map[any]any{},
		nil,
		16,
	)
}

// local
func xaAirPtwGfpStep(ks any, cands any, roFns any, retp any, ncands any, nretp any, chg any) any {
	if (ks == nil) {
		return []any{ncands, nretp, chg}
	} else {
		nm := alHead(ks)
		r := alGet(cands, nm)
		vr := xaAirPtwVerifyRec(r, cands, roFns, retp)
		if (!alTruthy(alHead(vr))) {
			return xaAirPtwGfpStep(
				alTail(ks),
				cands,
				roFns,
				retp,
				alDel(ncands, nm),
				xaAirPwfKill(nretp, nm),
				true,
			)
		} else {
			oldRk := alGet(retp, nm)
			newRk := nth(1, vr)
			rkChg := (!(alEq(oldRk, newRk)))
			nr2 := func() any { if (newRk == nil) { return xaAirPwfKill(nretp, nm) }; return alPut(nretp, nm, newRk) }()
			return xaAirPtwGfpStep(
				alTail(ks),
				cands,
				roFns,
				retp,
				ncands,
				nr2,
				alOr(chg, func() any { return rkChg }),
			)
		}
	}
}

// local
func xaAirPtwInitRetp(ks any, cands any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		nm := alHead(ks)
		r := alGet(cands, nm)
		rets := xaAirFnRets(alVecRef(r, 0))
		return xaAirPtwInitRetp(
			alTail(ks),
			cands,
			func() any { if (pairp(rets) && (alTail(rets) == nil) && alEqual(alStr(alHead(rets)), "val")) { return alPut(acc, nm, alVecRef(r, 3)) }; return acc }(),
		)
	}
}

// local
func xaAirPtwGfpPair(cands any, roFns any, retp any, rounds any) any {
	if (alLen(cands) == 0) {
		return alCons(cands, retp)
	} else if (rounds <= 0) {
		return alCons(map[any]any{}, map[any]any{})
	} else {
		extTc := xaAirPtwExtTcSet(cands, roFns, map[any]any{}, 16)
		p0 := xaAirPtwPruneCallees(mapKeys(cands), cands, roFns, extTc, nil)
		c1 := alHead(p0)
		st := xaAirPtwGfpStep(mapKeys(c1), c1, roFns, retp, c1, retp, alTail(p0))
		if alTruthy(nth(2, st)) {
			return xaAirPtwGfpPair(nth(0, st), roFns, nth(1, st), alWrap((rounds - 1)))
		} else {
			return alCons(nth(0, st), nth(1, st))
		}
	}
}

// local
func xaAirPtwCalledSet(ks any, cands any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirPtwCalledSet(alTail(ks), cands, xaAirPtwAddCs(alVecRef(alGet(cands, alHead(ks)), 5), acc))
	}
}

// local
func xaAirPtwAddCs(cs any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xaAirPtwAddCs(alTail(cs), alPut(acc, alHead(alTail(alHead(cs))), true))
	}
}

// local
func xaAirPtwSelectTwins(ks any, cands any, called any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		nm := alHead(ks)
		r := alGet(cands, nm)
		fn := alVecRef(r, 0)
		blks := xaAirFnBlocks(fn)
		worth := alOr(
			alHas(called, nm),
			func() any {
				return alOr(pairp(alVecRef(r, 5)), func() any { return xaAirPtwHasLoopP(blks, 0, alLen(blks)) })
			},
		)
		return xaAirPtwSelectTwins(
			alTail(ks),
			cands,
			called,
			func() any { if alTruthy(worth) { return alPut(acc, nm, r) }; return acc }(),
		)
	}
}

// Inline a cold 1-inst `rt_fbip_{i32,u8}_vec_set` fallback block inside `<fn>__pwf` into zero-alloc `nogc` AIR-L
// matching `rt_fbip_i32_vec_set` (lines 1640-1658) and `rt_fbip_u8_vec_set` (lines 2021-2038) bit-for-bit.
// local
func xaAirPtwNm(s any, fs any) any {
	return alCat("ptw_", alCat(s, alCat("_", fs)))
}

// Count occurrences of `(var vnm)` inside flat operand list `ops`.
// local
func xaAirPtwCountVarOps(ops any, vnm any, n any) any {
	if (ops == nil) {
		return n
	} else {
		return xaAirPtwCountVarOps(
			alTail(ops),
			vnm,
			func() any { if alEqual(xaAirPwfVar(alHead(ops)), vnm) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Return the integer use count of SSA name `vnm` in `uses`, or 0 when absent.
// local
func xaAirPtwUseCnt(uses any, vnm any) any {
	c := alGet(uses, vnm)
	if (c == nil) {
		return 0
	} else {
		return c
	}
}

// local
func xaAirPtwExpandColdFbip(blk any, b any, sk any, bSt any, uses any) any {
	insts := xaAirBlkInsts(blk)
	term := xaAirBlkTerm(blk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
		(xaAirBlkParams(blk) == nil) &&
		(xaAirVNinsts(insts) == 1) &&
		(!(term == nil)) &&
		alEqual(alStr(xaAirTermOp(term)), "jump") &&
		pairp(targs) &&
		(alTail(targs) == nil) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")))) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, 0)
		args := xaAirInstArgs(ins)
		dst := xaAirPwfDst(ins)
		rtn := func() any {
			if (alEqual(xaAirPwfOp(ins), "call.rt") &&
				(xaAirInstAttrs(ins) == nil) &&
				(xaListLen(args) == 4) &&
				(!(dst == nil))) {
				return xaAirVCalleeName(args)
			} else {
				return nil
			}
		}()
		isI32 := (alEq(sk, alSym("i32")) && alEqual(rtn, "rt_fbip_i32_vec_set"))
		isU8 := (alEq(sk, alSym("u8")) && alEqual(rtn, "rt_fbip_u8_vec_set"))
		vnm := func() any { if (alTruthy(isI32) || alTruthy(isU8)) { return xaAirPwfVar(nth(1, args)) }; return nil }()
		jops := xaAirVOpArg2(alHead(targs))
		if (!((alTruthy(isI32) || alTruthy(isU8)) &&
			(!(vnm == nil)) &&
			(!(bSt == nil)) &&
			alEq(xaAirPtwVk(alGet(bSt, vnm)), sk) &&
			(xaAirPtwUseCnt(uses, dst) == xaAirPtwCountVarOps(jops, dst, 0)))) {
			return nil
		} else {
			vOp := nth(1, args)
			idxOp := nth(2, args)
			valOp := nth(3, args)
			jbn := xaAirVOpArg1(alHead(targs))
			jargs := xaAirOptSubstOps(jops, alPut(map[any]any{}, dst, vOp), nil)
			fs := alStr(b)
			bIdx := xaAirPtwNm("idx", fs)
			bNeg := xaAirPtwNm("neg", fs)
			bCv := xaAirPtwNm("cv", fs)
			bNv := xaAirPtwNm("nv", fs)
			bRg := xaAirPtwNm("rg", fs)
			bSt_2 := xaAirPtwNm("st", fs)
			bOob := xaAirPtwNm("oob", fs)
			bTi := xaAirPtwNm("ti", fs)
			bRng := xaAirPtwNm("rng", fs)
			vWi := xaAirPtwNm("wi", fs)
			vItg := xaAirPtwNm("itg", fs)
			vIok := xaAirPtwNm("iok", fs)
			vI := xaAirPtwNm("i", fs)
			vN := xaAirPtwNm("n", fs)
			vIc := xaAirPtwNm("ic", fs)
			vI2 := xaAirPtwNm("i2", fs)
			vLt0 := xaAirPtwNm("lt0", fs)
			vU2 := xaAirPtwNm("u2", fs)
			vOk2 := xaAirPtwNm("ok2", fs)
			vBi := xaAirPtwNm("bi", fs)
			vWv := xaAirPtwNm("wv", fs)
			vVtg := xaAirPtwNm("vtg", fs)
			vVok := xaAirPtwNm("vok", fs)
			vBig := xaAirPtwNm("big", fs)
			vIv := xaAirPtwNm("iv", fs)
			vTr := xaAirPtwNm("tr", fs)
			vSx := xaAirPtwNm("sx", fs)
			vRok := xaAirPtwNm("rok", fs)
			b0 := xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst([]any{[]any{vWi, "i64"}}, "l.val.bits", []any{idxOp}, nil, nil, nil),
						xaAirMkInst(
							[]any{[]any{vItg, "i64"}},
							"l.and",
							[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 7}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vIok, "b1"}},
							"l.eq",
							[]any{[]any{alSym("var"), vItg}, []any{alSym("imm-i"), 0}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vIok},
						[]any{alSym("blk-ref"), bIdx, nil},
						[]any{alSym("blk-ref"), bOob, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b1 := xaAirMkBlk(
				0,
				bIdx,
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst(
							[]any{[]any{vI, "i64"}},
							"l.sar",
							[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 3}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vN, "i64"}},
							"l.load",
							[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vIc, "b1"}},
							"l.ult",
							[]any{[]any{alSym("var"), vI}, []any{alSym("var"), vN}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vIc},
						[]any{alSym("blk-ref"), bCv, []any{[]any{alSym("var"), vI}}},
						[]any{alSym("blk-ref"), bNeg, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b2 := xaAirMkBlk(
				0,
				bNeg,
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst(
							[]any{[]any{vLt0, "b1"}},
							"l.lt",
							[]any{[]any{alSym("var"), vI}, []any{alSym("imm-i"), 0}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vLt0},
						[]any{alSym("blk-ref"), xaAirPtwNm("ng2", fs), nil},
						[]any{alSym("blk-ref"), bOob, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b2b := xaAirMkBlk(
				0,
				xaAirPtwNm("ng2", fs),
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst(
							[]any{[]any{vI2, "i64"}},
							"l.add",
							[]any{[]any{alSym("var"), vI}, []any{alSym("var"), vN}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vU2, "b1"}},
							"l.ult",
							[]any{[]any{alSym("var"), vI2}, []any{alSym("var"), vN}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vU2},
						[]any{alSym("blk-ref"), bCv, []any{[]any{alSym("var"), vI2}}},
						[]any{alSym("blk-ref"), bOob, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b3 := xaAirMkBlk(
				0,
				bCv,
				[]any{[]any{vBi, "i64", nil}},
				xaAirListToVec(
					[]any{
						xaAirMkInst([]any{[]any{vWv, "i64"}}, "l.val.bits", []any{valOp}, nil, nil, nil),
						xaAirMkInst(
							[]any{[]any{vVtg, "i64"}},
							"l.and",
							[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 7}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vVok, "b1"}},
							"l.eq",
							[]any{[]any{alSym("var"), vVtg}, []any{alSym("imm-i"), 0}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vVok},
						[]any{alSym("blk-ref"), bRg, nil},
						[]any{alSym("blk-ref"), bNv, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b4 := xaAirMkBlk(
				0,
				bNv,
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst(
							[]any{[]any{vBig, "b1"}},
							"l.eq",
							[]any{[]any{alSym("var"), vVtg}, []any{alSym("imm-i"), 6}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vBig},
						[]any{alSym("blk-ref"), bRng, nil},
						[]any{alSym("blk-ref"), bTi, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b5 := xaAirMkBlk(
				0,
				bRg,
				nil,
				xaAirListToVec(
					func() any {
						if alTruthy(isI32) {
							return []any{
								xaAirMkInst(
									[]any{[]any{vIv, "i64"}},
									"l.sar",
									[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 3}},
									nil,
									nil,
									nil,
								),
								xaAirMkInst(
									[]any{[]any{vTr, "i32"}},
									"l.trunc",
									[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), vIv}},
									nil,
									nil,
									nil,
								),
								xaAirMkInst(
									[]any{[]any{vSx, "i64"}},
									"l.sext",
									[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), vTr}},
									nil,
									nil,
									nil,
								),
								xaAirMkInst(
									[]any{[]any{vRok, "b1"}},
									"l.eq",
									[]any{[]any{alSym("var"), vSx}, []any{alSym("var"), vIv}},
									nil,
									nil,
									nil,
								),
							}
						} else {
							return []any{
								xaAirMkInst(
									[]any{[]any{vIv, "i64"}},
									"l.sar",
									[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 3}},
									nil,
									nil,
									nil,
								),
								xaAirMkInst(
									[]any{[]any{vRok, "b1"}},
									"l.ule",
									[]any{[]any{alSym("var"), vIv}, []any{alSym("imm-i"), 255}},
									nil,
									nil,
									nil,
								),
							}
						}
					}(),
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vRok},
						[]any{alSym("blk-ref"), bSt_2, nil},
						[]any{alSym("blk-ref"), bRng, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b6 := xaAirMkBlk(
				0,
				bSt_2,
				nil,
				xaAirListToVec(
					func() any {
						if alTruthy(isI32) {
							return []any{
								xaAirMkInst(
									nil,
									"l.storex",
									[]any{
										[]any{alSym("imm-type"), "i32"},
										vOp,
										[]any{alSym("var"), vBi},
										[]any{alSym("imm-i"), 4},
										[]any{alSym("imm-i"), 11},
										[]any{alSym("var"), vTr},
									},
									nil,
									nil,
									nil,
								),
							}
						} else {
							return []any{
								xaAirMkInst(
									[]any{[]any{vTr, "i8"}},
									"l.trunc",
									[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), vIv}},
									nil,
									nil,
									nil,
								),
								xaAirMkInst(
									nil,
									"l.storex",
									[]any{
										[]any{alSym("imm-type"), "i8"},
										vOp,
										[]any{alSym("var"), vBi},
										[]any{alSym("imm-i"), 1},
										[]any{alSym("imm-i"), 11},
										[]any{alSym("var"), vTr},
									},
									nil,
									nil,
									nil,
								),
							}
						}
					}(),
				),
				xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jbn, jargs}}, nil, nil),
				[]any{"cold"},
			)
			b7 := xaAirMkBlk(
				0,
				bOob,
				nil,
				xaAirListToVec(nil),
				xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "bounds"}}, nil, nil),
				[]any{"cold"},
			)
			b8 := xaAirMkBlk(
				0,
				bTi,
				nil,
				xaAirListToVec(nil),
				xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "int"}}, nil, nil),
				[]any{"cold"},
			)
			b9 := xaAirMkBlk(
				0,
				bRng,
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst(
							nil,
							"call.rt",
							[]any{
								[]any{
									alSym("imm-sym"),
									func() any { if alTruthy(isI32) { return "rt_err_i32_rng" }; return "rt_err_u8_rng" }(),
								},
							},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm("unreachable", nil, nil, nil),
				[]any{"cold"},
			)
			return alCons(b0, []any{b1, b2, b2b, b3, b4, b5, b6, b7, b8, b9})
		}
	}
}

// local
func xaAirPtwExpandColdFbox(blk any, b any, sk any, bSt any, uses any) any {
	m := xaAirPtwMatchFboxCold(blk)
	vnm := func() any { if (m == nil) { return nil }; return xaAirPwfVar(nth(1, m)) }()
	if ((m == nil) ||
		(!(alEq(nth(0, m), sk))) ||
		(vnm == nil) ||
		(bSt == nil) ||
		(!(alEq(xaAirPtwVk(alGet(bSt, vnm)), sk))) ||
		(!(xaAirPtwUseCnt(uses, nth(7, m)) == 2)) ||
		(!(xaAirPtwUseCnt(uses, nth(8, m)) == 1)) ||
		(!(xaAirPtwUseCnt(uses, nth(4, m)) == xaAirPtwCountVarOps(nth(6, m), nth(4, m), 0)))) {
		return nil
	} else {
		isF64 := alEq(nth(0, m), alSym("f64"))
		vOp := nth(1, m)
		idxOp := nth(2, m)
		fvOp := nth(3, m)
		dst := nth(4, m)
		jbn := nth(5, m)
		jargs := xaAirOptSubstOps(nth(6, m), alPut(map[any]any{}, dst, vOp), nil)
		fs := alStr(b)
		bIdx := xaAirPtwNm("fidx", fs)
		bNeg := xaAirPtwNm("fneg", fs)
		bNg2 := xaAirPtwNm("fng2", fs)
		bSt_2 := xaAirPtwNm("fst", fs)
		bOob := xaAirPtwNm("foob", fs)
		vWi := xaAirPtwNm("fwi", fs)
		vItg := xaAirPtwNm("fitg", fs)
		vIok := xaAirPtwNm("fiok", fs)
		vI := xaAirPtwNm("fi", fs)
		vN := xaAirPtwNm("fn", fs)
		vIc := xaAirPtwNm("fic", fs)
		vLt0 := xaAirPtwNm("flt0", fs)
		vI2 := xaAirPtwNm("fi2", fs)
		vU2 := xaAirPtwNm("fu2", fs)
		vBi := xaAirPtwNm("fbi", fs)
		vF32 := xaAirPtwNm("ff32", fs)
		b0 := xaAirMkBlk(
			b,
			xaAirBlkName(blk),
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst([]any{[]any{vWi, "i64"}}, "l.val.bits", []any{idxOp}, nil, nil, nil),
					xaAirMkInst(
						[]any{[]any{vItg, "i64"}},
						"l.and",
						[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 7}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vIok, "b1"}},
						"l.eq",
						[]any{[]any{alSym("var"), vItg}, []any{alSym("imm-i"), 0}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vIok},
					[]any{alSym("blk-ref"), bIdx, nil},
					[]any{alSym("blk-ref"), bOob, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b1 := xaAirMkBlk(
			0,
			bIdx,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{vI, "i64"}},
						"l.sar",
						[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 3}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vN, "i64"}},
						"l.load",
						[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vIc, "b1"}},
						"l.ult",
						[]any{[]any{alSym("var"), vI}, []any{alSym("var"), vN}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vIc},
					[]any{alSym("blk-ref"), bSt_2, []any{[]any{alSym("var"), vI}}},
					[]any{alSym("blk-ref"), bNeg, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b2 := xaAirMkBlk(
			0,
			bNeg,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{vLt0, "b1"}},
						"l.lt",
						[]any{[]any{alSym("var"), vI}, []any{alSym("imm-i"), 0}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vLt0},
					[]any{alSym("blk-ref"), bNg2, nil},
					[]any{alSym("blk-ref"), bOob, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b2b := xaAirMkBlk(
			0,
			bNg2,
			nil,
			xaAirListToVec(
				[]any{
					xaAirMkInst(
						[]any{[]any{vI2, "i64"}},
						"l.add",
						[]any{[]any{alSym("var"), vI}, []any{alSym("var"), vN}},
						nil,
						nil,
						nil,
					),
					xaAirMkInst(
						[]any{[]any{vU2, "b1"}},
						"l.ult",
						[]any{[]any{alSym("var"), vI2}, []any{alSym("var"), vN}},
						nil,
						nil,
						nil,
					),
				},
			),
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), vU2},
					[]any{alSym("blk-ref"), bSt_2, []any{[]any{alSym("var"), vI2}}},
					[]any{alSym("blk-ref"), bOob, nil},
				},
				nil,
				nil,
			),
			[]any{"cold"},
		)
		b3 := xaAirMkBlk(
			0,
			bSt_2,
			[]any{[]any{vBi, "i64", nil}},
			xaAirListToVec(
				func() any {
					if alTruthy(isF64) {
						return []any{
							xaAirMkInst(
								nil,
								"l.storex",
								[]any{
									[]any{alSym("imm-type"), "f64"},
									vOp,
									[]any{alSym("var"), vBi},
									[]any{alSym("imm-i"), 8},
									[]any{alSym("imm-i"), 11},
									fvOp,
								},
								nil,
								nil,
								nil,
							),
						}
					} else {
						return []any{
							xaAirMkInst([]any{[]any{vF32, "f32"}}, "l.cvt.f32.f64", []any{fvOp}, nil, nil, nil),
							xaAirMkInst(
								nil,
								"l.storex",
								[]any{
									[]any{alSym("imm-type"), "f32"},
									vOp,
									[]any{alSym("var"), vBi},
									[]any{alSym("imm-i"), 4},
									[]any{alSym("imm-i"), 11},
									[]any{alSym("var"), vF32},
								},
								nil,
								nil,
								nil,
							),
						}
					}
				}(),
			),
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jbn, jargs}}, nil, nil),
			[]any{"cold"},
		)
		b4 := xaAirMkBlk(
			0,
			bOob,
			nil,
			xaAirListToVec(nil),
			xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "bounds"}}, nil, nil),
			[]any{"cold"},
		)
		return alCons(b0, []any{b1, b2, b2b, b3, b4})
	}
}

// Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
// AIR-L matching `rt_w1f_u8_set_word` bit-for-bit (unsigned bounds -> `bounds` trap, non-fixnum val -> `int` trap).
// local
func xaAirPtwU8wStoreInsts(width any, vOp any, vBi any, vIv any, fs any) any {
	vT1 := xaAirPtwNm("wt1", fs)
	vS1 := xaAirPtwNm("ws1", fs)
	vT2 := xaAirPtwNm("wt2", fs)
	vS2 := xaAirPtwNm("ws2", fs)
	vT3 := xaAirPtwNm("wt3", fs)
	if (width == 2) {
		return []any{
			xaAirMkInst(
				[]any{[]any{vT1, "i16"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i16"}, []any{alSym("var"), vIv}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i16"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 11},
					[]any{alSym("var"), vT1},
				},
				nil,
				nil,
				nil,
			),
		}
	} else if (width == 4) {
		return []any{
			xaAirMkInst(
				[]any{[]any{vT1, "i32"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), vIv}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i32"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 11},
					[]any{alSym("var"), vT1},
				},
				nil,
				nil,
				nil,
			),
		}
	} else {
		return []any{
			xaAirMkInst(
				[]any{[]any{vT1, "i32"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), vIv}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i32"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 11},
					[]any{alSym("var"), vT1},
				},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{vS1, "i64"}},
				"l.shr",
				[]any{[]any{alSym("var"), vIv}, []any{alSym("imm-i"), 32}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{vT2, "i16"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i16"}, []any{alSym("var"), vS1}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i16"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 15},
					[]any{alSym("var"), vT2},
				},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{vS2, "i64"}},
				"l.shr",
				[]any{[]any{alSym("var"), vIv}, []any{alSym("imm-i"), 48}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				[]any{[]any{vT3, "i8"}},
				"l.trunc",
				[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), vS2}},
				nil,
				nil,
				nil,
			),
			xaAirMkInst(
				nil,
				"l.storex",
				[]any{
					[]any{alSym("imm-type"), "i8"},
					vOp,
					[]any{alSym("var"), vBi},
					[]any{alSym("imm-i"), 1},
					[]any{alSym("imm-i"), 17},
					[]any{alSym("var"), vT3},
				},
				nil,
				nil,
				nil,
			),
		}
	}
}

// Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
// AIR-L matching `rt_w1f_u8_set_word` error kinds/order (`bounds` on non-fix/OOB `off`, `int` on non-fix `val`).
// local
func xaAirPtwExpandColdU8w(blk any, b any, sk any, bSt any, uses any) any {
	insts := xaAirBlkInsts(blk)
	term := xaAirBlkTerm(blk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if (!(alEq(sk, alSym("u8")) &&
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) &&
		(xaAirBlkParams(blk) == nil) &&
		(xaAirVNinsts(insts) == 1) &&
		(!(term == nil)) &&
		alEqual(alStr(xaAirTermOp(term)), "jump") &&
		pairp(targs) &&
		(alTail(targs) == nil) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")))) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, 0)
		args := xaAirInstArgs(ins)
		dst := xaAirPwfDst(ins)
		rtn := func() any {
			if (alEqual(xaAirPwfOp(ins), "call.rt") &&
				(xaAirInstAttrs(ins) == nil) &&
				(xaListLen(args) == 4) &&
				(!(dst == nil))) {
				return xaAirVCalleeName(args)
			} else {
				return nil
			}
		}()
		w := func() any {
			if alEqual(rtn, "rt_fbip_u8_vec_set_u16") {
				return 2
			} else if alEqual(rtn, "rt_fbip_u8_vec_set_u32") {
				return 4
			} else if alEqual(rtn, "rt_fbip_u8_vec_set_u56") {
				return 7
			} else {
				return 0
			}
		}()
		vnm := func() any { if (w > 0) { return xaAirPwfVar(nth(1, args)) }; return nil }()
		jops := xaAirVOpArg2(alHead(targs))
		if (!((w > 0) &&
			(!(vnm == nil)) &&
			(!(bSt == nil)) &&
			alEq(xaAirPtwVk(alGet(bSt, vnm)), alSym("u8")) &&
			(xaAirPtwUseCnt(uses, dst) == xaAirPtwCountVarOps(jops, dst, 0)))) {
			return nil
		} else {
			vOp := nth(1, args)
			idxOp := nth(2, args)
			valOp := nth(3, args)
			jbn := xaAirVOpArg1(alHead(targs))
			jargs := xaAirOptSubstOps(jops, alPut(map[any]any{}, dst, vOp), nil)
			fs := alStr(b)
			bI1 := xaAirPtwNm("wi1", fs)
			bI2 := xaAirPtwNm("wi2", fs)
			bCv := xaAirPtwNm("wcv", fs)
			bStN := xaAirPtwNm("wst", fs)
			bOob := xaAirPtwNm("woob", fs)
			bTi := xaAirPtwNm("wti", fs)
			vWi := xaAirPtwNm("wwi", fs)
			vItg := xaAirPtwNm("wit", fs)
			vIok := xaAirPtwNm("wik", fs)
			vI := xaAirPtwNm("wi", fs)
			vN := xaAirPtwNm("wn", fs)
			vOkn := xaAirPtwNm("won", fs)
			vLim := xaAirPtwNm("wlm", fs)
			vIc := xaAirPtwNm("wic", fs)
			vWv := xaAirPtwNm("wwv", fs)
			vVtg := xaAirPtwNm("wvt", fs)
			vVok := xaAirPtwNm("wvk", fs)
			vIv := xaAirPtwNm("wiv", fs)
			b0 := xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst([]any{[]any{vWi, "i64"}}, "l.val.bits", []any{idxOp}, nil, nil, nil),
						xaAirMkInst(
							[]any{[]any{vItg, "i64"}},
							"l.and",
							[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 7}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vIok, "b1"}},
							"l.eq",
							[]any{[]any{alSym("var"), vItg}, []any{alSym("imm-i"), 0}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vIok},
						[]any{alSym("blk-ref"), bI1, nil},
						[]any{alSym("blk-ref"), bOob, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b1 := xaAirMkBlk(
				0,
				bI1,
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst(
							[]any{[]any{vI, "i64"}},
							"l.sar",
							[]any{[]any{alSym("var"), vWi}, []any{alSym("imm-i"), 3}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vN, "i64"}},
							"l.load",
							[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), 3}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vOkn, "b1"}},
							"l.ule",
							[]any{[]any{alSym("imm-i"), alWrap((w - 1))}, []any{alSym("var"), vN}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vOkn},
						[]any{alSym("blk-ref"), bI2, nil},
						[]any{alSym("blk-ref"), bOob, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b2 := xaAirMkBlk(
				0,
				bI2,
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst(
							[]any{[]any{vLim, "i64"}},
							"l.sub",
							[]any{[]any{alSym("var"), vN}, []any{alSym("imm-i"), alWrap((w - 1))}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vIc, "b1"}},
							"l.ult",
							[]any{[]any{alSym("var"), vI}, []any{alSym("var"), vLim}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vIc},
						[]any{alSym("blk-ref"), bCv, nil},
						[]any{alSym("blk-ref"), bOob, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b3 := xaAirMkBlk(
				0,
				bCv,
				nil,
				xaAirListToVec(
					[]any{
						xaAirMkInst([]any{[]any{vWv, "i64"}}, "l.val.bits", []any{valOp}, nil, nil, nil),
						xaAirMkInst(
							[]any{[]any{vVtg, "i64"}},
							"l.and",
							[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 7}},
							nil,
							nil,
							nil,
						),
						xaAirMkInst(
							[]any{[]any{vVok, "b1"}},
							"l.eq",
							[]any{[]any{alSym("var"), vVtg}, []any{alSym("imm-i"), 0}},
							nil,
							nil,
							nil,
						),
					},
				),
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), vVok},
						[]any{alSym("blk-ref"), bStN, nil},
						[]any{alSym("blk-ref"), bTi, nil},
					},
					nil,
					nil,
				),
				[]any{"cold"},
			)
			b4 := xaAirMkBlk(
				0,
				bStN,
				nil,
				xaAirListToVec(
					alCons(xaAirMkInst(
						[]any{[]any{vIv, "i64"}},
						"l.sar",
						[]any{[]any{alSym("var"), vWv}, []any{alSym("imm-i"), 3}},
						nil,
						nil,
						nil,
					), xaAirPtwU8wStoreInsts(w, vOp, vI, vIv, fs)),
				),
				xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), jbn, jargs}}, nil, nil),
				[]any{"cold"},
			)
			b5 := xaAirMkBlk(
				0,
				bOob,
				nil,
				xaAirListToVec(nil),
				xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "bounds"}}, nil, nil),
				[]any{"cold"},
			)
			b6 := xaAirMkBlk(
				0,
				bTi,
				nil,
				xaAirListToVec(nil),
				xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "int"}}, nil, nil),
				[]any{"cold"},
			)
			return alCons(b0, []any{b1, b2, b3, b4, b5, b6})
		}
	}
}

// local
func xaAirPtwInlineColdBlks(blocks any, b any, nb any, sk any, nameSt any, uses any, acc any, extra any) any {
	if (b >= nb) {
		return xaAirListToVec(xaAppendFast(reverse(acc), extra))
	} else {
		blk := alVecRef(blocks, b)
		bSt := alGet(nameSt, xaAirBlkName(blk))
		er0 := xaAirPtwExpandColdFbip(blk, b, sk, bSt, uses)
		er1 := func() any { if (er0 == nil) { return xaAirPtwExpandColdU8w(blk, b, sk, bSt, uses) }; return er0 }()
		er := func() any { if (er1 == nil) { return xaAirPtwExpandColdFbox(blk, b, sk, bSt, uses) }; return er1 }()
		if (er == nil) {
			return xaAirPtwInlineColdBlks(blocks, alWrap((b + 1)), nb, sk, nameSt, uses, alCons(blk, acc), extra)
		} else {
			return xaAirPtwInlineColdBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				sk,
				nameSt,
				uses,
				alCons(alHead(er), acc),
				xaAppendFast(extra, alTail(er)),
			)
		}
	}
}

// Compute converged block-name -> proven-writable-vars map for `rec` on final `twins` (strictly fail-closed).
// local
func xaAirPtwNameExits(blocks any, i any, nb any, exits any, acc any) any {
	if (i >= nb) {
		return acc
	} else {
		st := alGet(exits, i)
		return xaAirPtwNameExits(
			blocks,
			alWrap((i + 1)),
			nb,
			exits,
			func() any { if (st == nil) { return acc }; return alPut(acc, xaAirBlkName(alVecRef(blocks, i)), st) }(),
		)
	}
}

// local
func xaAirPtwRetargetInsts(insts any, i any, n any, twins any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		nins := func() any {
			if (alEqual(op, "call") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				alHas(twins, alStr(xaAirVOpArg1(alHead(args))))) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"call",
					alCons([]any{alSym("imm-sym"), alCat(alStr(xaAirVOpArg1(alHead(args))), "__pwf")}, alTail(args)),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			} else {
				return ins
			}
		}()
		return xaAirPtwRetargetInsts(insts, alWrap((i + 1)), n, twins, alCons(nins, acc))
	}
}

// local
func xaAirPtwRetargetBlks(blocks any, b any, nb any, twins any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ninsts := xaAirPtwRetargetInsts(insts, 0, xaAirVNinsts(insts), twins, nil)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		nterm := func() any {
			if (alEqual(top, "tailcall") &&
				pairp(targs) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")) &&
				alHas(twins, alStr(xaAirVOpArg1(alHead(targs))))) {
				return xaAirMkTerm(
					"tailcall",
					alCons([]any{alSym("imm-sym"), alCat(alStr(xaAirVOpArg1(alHead(targs))), "__pwf")}, alTail(targs)),
					xaAirTermSrc(term),
					xaAirTermAttrs(term),
				)
			} else {
				return term
			}
		}()
		return xaAirPtwRetargetBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			twins,
			alCons(xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, nterm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// local
func xaAirPtwAllDecs(sites any, acc any) any {
	if (sites == nil) {
		return acc
	} else {
		return xaAirPtwAllDecs(alTail(sites), alCons(alCons(alHead(sites), true), acc))
	}
}

// local
func xaAirPtwHasKindFactP(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) && alEqual(alStr(alHead(alHead(fs))), "kind")) {
		return true
	} else {
		return xaAirPtwHasKindFactP(alTail(fs))
	}
}

// local
func xaAirPtwTagParam(ps any, idx any, pidx any, kstr any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaAirPtwTagParam(
			alTail(ps),
			alWrap((idx + 1)),
			pidx,
			kstr,
			alCons(func() any { if ((idx == pidx) && (!(kstr == nil)) && (!alTruthy(xaAirPtwHasKindFactP(xaAirVParamFacts(p))))) { return []any{xaAirVParamName(p), xaAirVParamType(p), alCons([]any{"kind", kstr}, xaAirVParamFacts(p))} }; return p }(), acc),
		)
	}
}

// local
func xaAirPtwTagB0(blocks any, pidx any, kstr any) any {
	b0 := alVecRef(blocks, 0)
	nb0 := xaAirMkBlk(
		0,
		xaAirBlkName(b0),
		xaAirPtwTagParam(xaAirBlkParams(b0), 0, pidx, kstr, nil),
		xaAirBlkInsts(b0),
		xaAirBlkTerm(b0),
		xaAirBlkAttrs(b0),
	)
	return xaAirPtwReplaceB0(blocks, 0, alLen(blocks), nb0, nil)
}

// local
func xaAirPtwReplaceB0(blocks any, i any, nb any, nb0 any, acc any) any {
	if (i >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirPtwReplaceB0(
			blocks,
			alWrap((i + 1)),
			nb,
			nb0,
			alCons(func() any { if (i == 0) { return nb0 }; return alVecRef(blocks, i) }(), acc),
		)
	}
}

// local
func xaAirPtwTwinAttrs(attrs any, acc any) any {
	if (attrs == nil) {
		res := reverse(acc)
		if alTruthy(xaAirVHasAttrP(res, "mod-local")) {
			return res
		} else {
			return alCons("mod-local", res)
		}
	} else {
		a := alHead(attrs)
		if (alEqual(a, "entry") || alEqual(a, "ffi-export")) {
			return xaAirPtwTwinAttrs(alTail(attrs), acc)
		} else {
			return xaAirPtwTwinAttrs(alTail(attrs), alCons(a, acc))
		}
	}
}

// True when twin entry parameter `pname` holds proven kind `sk` on entry and every non-dead back-edge into `b0`.
// local
func xaAirPtwB0KindOkP(rec any, pname any, exits any) any {
	es := alGet(alVecRef(rec, 8), 0)
	sk := alVecRef(rec, 3)
	if (es == nil) {
		return true
	} else {
		b0 := alVecRef(xaAirFnBlocks(alVecRef(rec, 0)), 0)
		est := xaAirPtwSeedEst(alVecRef(rec, 1), sk, map[any]any{})
		pm := alTail(xaAirPtwJoinEdges(
			es,
			exits,
			xaAirBlkParams(b0),
			est,
			map[any]any{},
			nil,
			true,
			alVecRef(rec, 9),
		))
		return alEq(xaAirPtwVk(alGet(pm, pname)), sk)
	}
}

// Inside a `<fn>__pwf` twin's `lv-wdisp` loop-versioning dispatch block, fold `l.tc.load sandbox` to `0` and
// `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits V) 5))` to `1` when `V` is proven writable at block entry (`b-st`).
// local
func xaAirPtwElideWdispInsts(insts any, i any, n any, bSt any, bitsM any, obM any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		dst := xaAirPwfDst(ins)
		bitsM1 := func() any {
			if (alEqual(op, "l.val.bits") &&
				pairp(args) &&
				(!(dst == nil)) &&
				(!(xaAirPwfVar(alHead(args)) == nil))) {
				return alPut(bitsM, dst, xaAirPwfVar(alHead(args)))
			} else {
				return bitsM
			}
		}()
		obM1 := func() any {
			if (alEqual(op, "l.sub") &&
				(xaListLen(args) == 2) &&
				(!(dst == nil)) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 5}) &&
				(!(xaAirPwfVar(alHead(args)) == nil)) &&
				alHas(bitsM1, xaAirPwfVar(alHead(args)))) {
				return alPut(obM, dst, alGet(bitsM1, xaAirPwfVar(alHead(args))))
			} else {
				return obM
			}
		}()
		nins := func() any {
			if (alEqual(op, "l.tc.load") &&
				(xaListLen(args) == 2) &&
				alEqual(nth(1, args), []any{alSym("imm-sym"), "sandbox"}) &&
				(!(dst == nil))) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"l.add",
					[]any{[]any{alSym("imm-i"), 0}, []any{alSym("imm-i"), 0}},
					nil,
					nil,
					nil,
				)
			} else if (alEqual(op, "call.rt") &&
				(xaListLen(args) == 2) &&
				alEqual(xaAirVCalleeName(args), "rt_w1d_vec_writable") &&
				(!(dst == nil)) &&
				(!(xaAirPwfVar(nth(1, args)) == nil)) &&
				alTruthy(func() any {
					vn := alGet(obM1, xaAirPwfVar(nth(1, args)))
					return ((!(vn == nil)) && alHas(bSt, vn))
				}())) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"l.add",
					[]any{[]any{alSym("imm-i"), 1}, []any{alSym("imm-i"), 0}},
					nil,
					nil,
					nil,
				)
			} else {
				return ins
			}
		}()
		return xaAirPtwElideWdispInsts(insts, alWrap((i + 1)), n, bSt, bitsM1, obM1, alCons(nins, acc))
	}
}

// Apply `xa-air-ptw-elide-wdisp-insts` to every `lv-wdisp` block of a `<fn>__pwf` twin.
// local
func xaAirPtwElideLvWdisp(blocks any, i any, nb any, nst any, acc any) any {
	if (i >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, i)
		bSt := func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "lv-wdisp")) { return alGet(nst, xaAirBlkName(blk)) }; return nil }()
		nblk := func() any {
			if (bSt == nil) {
				return blk
			} else {
				insts := xaAirBlkInsts(blk)
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirPtwElideWdispInsts(insts, 0, xaAirVNinsts(insts), bSt, map[any]any{}, map[any]any{}, nil),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			}
		}()
		return xaAirPtwElideLvWdisp(blocks, alWrap((i + 1)), nb, nst, alCons(nblk, acc))
	}
}

// local
func xaAirPtwTagPlist(plist any, rec any, exits any, kstr any, bv any, nparams any) any {
	if ((plist == nil) || (kstr == nil)) {
		return alCons(bv, nparams)
	} else {
		p := alHead(plist)
		pidx := alHead(p)
		pnm := alTail(p)
		if alTruthy(xaAirPtwB0KindOkP(rec, pnm, exits)) {
			return xaAirPtwTagPlist(
				alTail(plist),
				rec,
				exits,
				kstr,
				xaAirPtwTagB0(bv, pidx, kstr),
				xaAirPtwTagParam(nparams, 0, pidx, kstr, nil),
			)
		} else {
			return xaAirPtwTagPlist(alTail(plist), rec, exits, kstr, bv, nparams)
		}
	}
}

// local
func xaAirPtwBuildTwin(rec any, twins any, conv any, roFns any, retp any) any {
	fn := alVecRef(rec, 0)
	vr := xaAirPtwVerifyRec(rec, conv, roFns, retp)
	kstr := func() any { if alTruthy(alHead(vr)) { return xaAirPtwKindStr(alVecRef(rec, 3)) }; return nil }()
	blocks0 := xaAirFnBlocks(fn)
	nb := alLen(blocks0)
	sites := alVecRef(rec, 4)
	uses := xaAirPwfUses(blocks0, 0, nb, map[any]any{})
	bv1 := func() any {
		if (sites == nil) {
			return blocks0
		} else {
			decs := xaAirPtwAllDecs(sites, nil)
			sr := xaAirPwfRwSites(
				decs,
				blocks0,
				uses,
				[]any{0, nil, xaAirFnValtbl(fn), xaAirFnBlkidx(fn), map[any]any{}},
				map[any]any{},
				nil,
				nb,
			)
			return xaAirPwfAssemble(blocks0, 0, nb, nth(1, sr), nth(2, sr), nil)
		}
	}()
	bv2 := xaAirPtwRetargetBlks(bv1, 0, alLen(bv1), twins, nil)
	tr := func() any { if (kstr == nil) { return alCons(bv2, xaAirFnParams(fn)) }; return xaAirPtwTagPlist(alVecRef(rec, 1), rec, nth(2, vr), kstr, bv2, xaAirFnParams(fn)) }()
	bv3 := alHead(tr)
	nparams := alTail(tr)
	tfn0 := xaAirMkFn(
		alCat(xaAirFnName(fn), "__pwf"),
		nparams,
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		bv3,
		map[any]any{},
		nil,
		map[any]any{},
		xaAirPtwTwinAttrs(xaAirFnAttrs(fn), nil),
	)
	tfn1 := xaAirOptLCfgDce(xaAirOptRebuildFn(tfn0, bv3))
	nst := func() any { if alTruthy(alHead(vr)) { return xaAirPtwNameExits(blocks0, 0, nb, nth(2, vr), map[any]any{}) }; return map[any]any{} }()
	b1 := xaAirFnBlocks(tfn1)
	b1b := xaAirPtwElideLvWdisp(b1, 0, alLen(b1), nst, nil)
	uses1 := xaAirPwfUses(b1b, 0, alLen(b1b), map[any]any{})
	b2 := xaAirPtwInlineColdBlks(b1b, 0, alLen(b1b), alVecRef(rec, 3), nst, uses1, nil, nil)
	tfn2 := xaAirOptLFnCore(xaAirOptRebuildFn(tfn1, b2))
	return xaAirOptLCfgDce(xaAirOptBwFn(xaAirOptLicmFn(xaAirOptLFnCore(xaAirOptLCfgDce(tfn2)))))
}

// local
func xaAirPtwFreshParams(ps any, idx any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaAirPtwFreshParams(
			alTail(ps),
			alWrap((idx + 1)),
			alCons([]any{alCat("ptw_p", alStr(idx)), xaAirVParamType(p), xaAirVParamFacts(p)}, acc),
		)
	}
}

// local
func xaAirPtwParamVars(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaAirPtwParamVars(alTail(ps), alCons([]any{alSym("var"), xaAirVParamName(alHead(ps))}, acc))
	}
}

// local
func xaAirPtwShiftBlks(blocks any, i any, nb any, off any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		b := alVecRef(blocks, i)
		return xaAirPtwShiftBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			off,
			alCons(xaAirMkBlk(
				alWrap((i + off)),
				xaAirBlkName(b),
				xaAirBlkParams(b),
				xaAirBlkInsts(b),
				xaAirBlkTerm(b),
				xaAirBlkAttrs(b),
			), acc),
		)
	}
}

// local
func xaAirPtwWrapOrig(rec any) any {
	fn := alVecRef(rec, 0)
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	b0 := alVecRef(blocks, 0)
	b0n := xaAirBlkName(b0)
	wps := xaAirPtwFreshParams(xaAirBlkParams(b0), 0, nil)
	wvs := xaAirPtwParamVars(wps, nil)
	plist := alVecRef(rec, 1)
	sub := xaAirPwfSubtag(alVecRef(rec, 3))
	fbref := []any{alSym("blk-ref"), b0n, wvs}
	bSb := xaAirMkBlk(
		0,
		"ptw_sb",
		wps,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{"ptw_sbv", "i64"}},
					"l.tc.load",
					[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{"ptw_sbc", "b1"}},
					"l.ne",
					[]any{[]any{alSym("var"), "ptw_sbv"}, []any{alSym("imm-i"), 2}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{[]any{alSym("var"), "ptw_sbc"}, []any{alSym("blk-ref"), "ptw_tg", nil}, fbref},
			nil,
			nil,
		),
		nil,
	)
	chks := xaAirPtwWrapChecks(plist, 0, 1, wvs, sub, fbref, nil)
	goId := alWrap((1 + alWrap((3 * xaListLen(plist)))))
	bGo := xaAirMkBlk(
		goId,
		"ptw_go",
		nil,
		xaAirListToVec(nil),
		xaAirMkTerm(
			"tailcall",
			alCons([]any{alSym("imm-sym"), alCat(xaAirFnName(fn), "__pwf")}, wvs),
			nil,
			nil,
		),
		nil,
	)
	hdr := alCons(bSb, xaAppendFast(chks, []any{bGo}))
	nblks := xaAirListToVec(xaAppendFast(hdr, xaAirPtwShiftBlks(blocks, 0, nb, alWrap((goId + 1)), nil)))
	fn1 := xaAirMkFn(
		xaAirFnName(fn),
		wps,
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		nblks,
		map[any]any{},
		nil,
		map[any]any{},
		alCons("ptw-wrap", xaAirFnAttrs(fn)),
	)
	return xaAirOptRebuildFn(fn1, nblks)
}

// Parallel-safe per-function PTW rewrite returning `(orig . twin-or-nil)`.
// local
func xaAirPtwApplyOne(t0 any) any {
	fn := nth(0, t0)
	twins := nth(1, t0)
	r := alGet(twins, xaAirFnName(fn))
	if (r == nil) {
		return alCons(fn, nil)
	} else {
		return alCons(xaAirPtwWrapOrig(r), xaAirPtwBuildTwin(r, twins, nth(2, t0), nth(3, t0), nth(4, t0)))
	}
}

// local
func xaAirPtwMkTasks(fns any, twins any, conv any, roFns any, retp any, acc any) any {
	if (fns == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirPtwMkTasks(
			alTail(fns),
			twins,
			conv,
			roFns,
			retp,
			alCons([]any{alHead(fns), twins, conv, roFns, retp}, acc),
		)
	}
}

// local
func xaAirPtwUnp(v []any, i int64, n int64, acc any, extra any) any {
	if (i >= n) {
		return xaAppendFast(reverse(acc), reverse(extra))
	} else {
		p := alVecRef(v, i)
		return xaAirPtwUnp(
			v,
			alWrap((i + 1)),
			n,
			alCons(alHead(p), acc),
			func() any { if (alTail(p) == nil) { return extra }; return alCons(alTail(p), extra) }(),
		)
	}
}

// local
func xaAirPtwApplyFns(fns any, twins any, conv any, roFns any, retp any, acc any, extra any) any {
	if ((acc == nil) && (alLen(twins) >= 2)) {
		rv := pmapVec(xaAirPtwApplyOne, xaAirPtwMkTasks(fns, twins, conv, roFns, retp, nil))
		return xaAirPtwUnp(rv, 0, alLen(rv), nil, nil)
	} else if (fns == nil) {
		return xaAppendFast(reverse(acc), reverse(extra))
	} else {
		fn := alHead(fns)
		r := alGet(twins, xaAirFnName(fn))
		if (r == nil) {
			return xaAirPtwApplyFns(alTail(fns), twins, conv, roFns, retp, alCons(fn, acc), extra)
		} else {
			return xaAirPtwApplyFns(
				alTail(fns),
				twins,
				conv,
				roFns,
				retp,
				alCons(xaAirPtwWrapOrig(r), acc),
				alCons(xaAirPtwBuildTwin(r, twins, conv, roFns, retp), extra),
			)
		}
	}
}

// True when `fn` is a large (>= 120 blks) PTW fallback wrapper whose `ptw_go` block still tail-calls `<fn>__pwf`.
func xaAirPtwColdWrapP(fn any) bool {
	return (alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "ptw-wrap")) &&
		alTruthy(func() any {
			blks := xaAirFnBlocks(fn)
			return alAnd(
				vecp(blks),
				func() any {
					return alAnd(
						(alLen(blks) >= 120),
						func() any {
							return func() any {
								gid := alGet(xaAirFnBlkidx(fn), "ptw_go")
								return alAnd(
									numberp(gid),
									func() any {
										return alAnd(
											(gid >= 0),
											func() any {
												return alAnd(
													(gid < alLen(blks)),
													func() any {
														return func() any {
															tm := xaAirBlkTerm(alVecRef(blks, gid))
															as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
															return ((!(tm == nil)) &&
																alEqual(alStr(xaAirTermOp(tm)), "tailcall") &&
																pairp(as) &&
																alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
																alEqual(alStr(xaAirVOpArg1(alHead(as))), alCat(alStr(xaAirFnName(fn)), "__pwf")))
														}()
													},
												)
											},
										)
									},
								)
							}()
						},
					)
				},
			)
		}()))
}

// Stamp `"pwf-reopt-done"` so repeated `xa-air-opt-l-fn-post-ro` calls skip re-running heavy `l-pwf-reopt` on >= 120-blk fns.
// local
func xaAirMarkPwfReoptDone(fn any) any {
	at := xaAirFnAttrs(fn)
	if alTruthy(xaAirVHasAttrP(at, "pwf-reopt-done")) {
		return fn
	} else {
		return xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			xaAirFnBlocks(fn),
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			alCons("pwf-reopt-done", at),
		)
	}
}

// local
func xaAirOptLPwfReopt(fn any) any {
	at := xaAirFnAttrs(fn)
	nm := xaAirFnName(fn)
	nl := alLen(nm)
	blks := xaAirFnBlocks(fn)
	if (alTruthy(xaAirPtwColdWrapP(fn)) ||
		(alTruthy(xaAirVHasAttrP(at, "pwf-reopt-done")) && vecp(blks) && (alLen(blks) >= 120))) {
		return fn
	} else if ((nl > 5) &&
		alEqual(alSub(nm, alWrap((nl - 5)), nl), "__pwf") &&
		alTruthy(xaAirOptLoopEnabledP(fn))) {
		f0 := xaAirOptLFnCore(xaAirOptBrSelectFn(fn))
		f1 := xaAirOptLicmFn(f0)
		f1b := func() any { if alEq(f1, f0) { return f1 }; return xaAirOptLicmFn(xaAirOptLFnCore(f1)) }()
		f2 := xaAirOptBwFn(xaAirOptLoopFn(f1b))
		f3 := xaAirOptBrSelectFn(f2)
		f4a := func() any { if (alEq(f2, f1b) && alEq(f3, f2)) { return f3 }; return xaAirOptLFnCore(f3) }()
		f4 := func() any { if alEq(f4a, f3) { return f3 }; return xaAirOptLicmFn(xaAirOptLFnCore(f4a)) }()
		return xaAirMarkPwfReoptDone(xaAirOptLO2Post(f4))
	} else if alTruthy(xaAirOptLoopEnabledP(fn)) {
		r := xaAirOptLShlFactorFn(fn)
		return xaAirMarkPwfReoptDone(func() any { if alEq(r, fn) { return fn }; return xaAirOptLDemandedMaskFn(xaAirOptLIdxDispFn(xaAirOptLOvfCseFn(r))) }())
	} else {
		return fn
	}
}

// True when a dominator of block `b` (up to `n` steps) proves `k <=u len(vr)` via `(br (l.ule (i k2) N) ...)` with `k2 >= k`.
func xaAirOptBwUleDomP(vr any, k int64, b int64, cx any, n int64) any {
	p := alGet(alVecRef(cx, 5), b)
	tm := func() any { if ((p == nil) || (p == b)) { return nil }; return xaAirBlkTerm(xaAirOptBwBlk(p, cx)) }()
	as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if ((tm == nil) || (n <= 0)) {
		return nil
	} else if (alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
		(xaListLen(as) == 3) &&
		alEqual(xaAirOptBwRid(nth(1, as), cx), b) &&
		(!(alEqual(xaAirOptBwRid(nth(2, as), cx), b))) &&
		alEqual(alGet(alVecRef(cx, 3), b), []any{p}) &&
		alEqual(xaAirOptLoopDefOp(nth(0, as), cx), "l.ule") &&
		alTruthy(func() any {
			ca := xaAirOptLoopDefArgs(nth(0, as), cx)
			k2 := func() any { if (xaListLen(ca) == 2) { return xaAirOptLoopImm(nth(0, ca)) }; return nil }()
			return alAnd(
				numberp(k2),
				func() any {
					return alAnd(
						(k2 >= k),
						func() any {
							return alAnd(
								xaAirOptLicmVarP(nth(1, ca)),
								func() any {
									return alEqual(xaAirOptBwCount(nth(1, ca), p, cx), vr)
								},
							)
						},
					)
				},
			)
		}())) {
		return true
	} else {
		return xaAirOptBwUleDomP(vr, k, p, cx, alWrap((n - 1)))
	}
}

func xaAirAnyO2NonSizeP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(func() any {
		at := xaAirFnAttrs(alHead(fns))
		return alAnd(
			xaAirVHasAttrP(at, "loop-opt"),
			func() any {
				return (!(alTruthy(xaAirVHasAttrP(at, "opt-size"))))
			},
		)
	}()) {
		return true
	} else {
		return xaAirAnyO2NonSizeP(alTail(fns))
	}
}

// local
func xaAirFnsX64TgtP(fns any) any {
	if (fns == nil) {
		return nil
	} else {
		at := xaAirFnAttrs(alHead(fns))
		return ((!(alTruthy(xaAirVHasAttrP(at, "tgt-a64")))) && (!(alTruthy(xaAirVHasAttrP(at, "tgt-wasm")))))
	}
}

func xaAirOptLFnPostRo(fn any, roFns any) any {
	f0 := xaAirOptBrSelectFn(xaAirOptSbBatchFn(xaAirOptLvIdTrampFn(xaAirOptLPwfReopt(xaAirOptPwfFnRo(fn, roFns)))))
	if ((!alTruthy(xaAirOptLoopEnabledP(f0))) || alTruthy(xaAirPtwColdWrapP(f0))) {
		return xaAirWproofLCheck(f0)
	} else {
		f1 := xaAirOptR1Sar3Fn(xaAirOptR1DedupPhiFn(f0))
		f2 := xaAirOptR1UltAddFn(xaAirOptR1UnboxLhFn(f1))
		f2b := func() any { if alEq(f2, f1) { return f2 }; return xaAirOptR1Sar3Fn(f2) }()
		f3 := xaAirOptR1UntagUseFn(xaAirOptR1BceWinFn(f2b))
		f3b := func() any { if alEq(f3, f2b) { return f3 }; return xaAirOptR1Sar3Fn(f3) }()
		f4 := xaAirOptR1SinkBrFn(xaAirOptR2PostDomFn(f3b))
		f5 := xaAirOptR1Load2WinFn(f4)
		f6 := func() any { if alEq(f5, f4) { return f5 }; return xaAirOptR1SinkBrFn(f5) }()
		return xaAirWproofLCheck(xaAirOptR1SinkColdFn(f6))
	}
}

func xaAirOptLFnPost(fn any) any {
	return xaAirOptLFnPostRo(fn, nil)
}

func xaAirOptLFnsPreLoop(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptLFnsPreLoop(alTail(fns), alCons(xaAirOptLFnPre(alHead(fns)), acc))
	}
}

// local
func xaAirWproofLCheckPreIpa(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		return xaAirWproofLCheckPreIpa(
			alTail(fns),
			alCons(func() any { if (xaAirWproofCallsOf(fn) == nil) { return fn }; return xaAirWproofLCheck(fn) }(), acc),
		)
	}
}

func xaAirPtwPostFnsData(fns any, modData any) any {
	fns0 := xaAirWproofLCheckPreIpa(fns, nil)
	o2P := xaAirAnyO2NonSizeP(fns0)
	fns1 := xaAirOptLInlineRoLoopFns(xaAirIpaLenRangeLMod(fns0, modData))
	fns2 := func() any { if (alTruthy(o2P) && alTruthy(xaAirFnsX64TgtP(fns1))) { return xaAirIpaSvnmPromoteX64(fns1) }; return fns1 }()
	p1 := xaAirOptLInlineStraightMod(xaAirPtwPostFnsRo(fns2, xaAirPwfRoFns(fns2, map[any]any{}), nil))
	return xaAirWproofLCheckPreIpa(
		func() any { if alTruthy(o2P) { return xaAirOptR2PostModData(p1, modData) }; return p1 }(),
		nil,
	)
}

// local
func xaAirPtwPostParTask(t0 any) any {
	return xaAirOptLFnPostRo(alHead(t0), alTail(t0))
}

// local
func xaAirPtwPostMkTasks(fns any, roFns any, acc any) any {
	if (fns == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirPtwPostMkTasks(alTail(fns), roFns, alCons(alCons(alHead(fns), roFns), acc))
	}
}

func xaAirPtwPostFnsRo(fns any, roFns any, acc any) any {
	if ((acc == nil) && (xaListLen(fns) >= 8)) {
		return xaBeX64VecToList(pmapVec(xaAirPtwPostParTask, xaAirPtwPostMkTasks(fns, roFns, nil)))
	} else if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirPtwPostFnsRo(alTail(fns), roFns, alCons(xaAirOptLFnPostRo(alHead(fns), roFns), acc))
	}
}

func xaAirPtwPostFns(fns any, acc any) any {
	return xaAirPtwPostFnsRo(fns, nil, acc)
}

// Exact floor arithmetic right shift of signed 64-bit `w` by `k` in `0..63` (safe for negative BigInts).
func xaAirDpSarExact(w any, k int64) any {
	if (k == 0) {
		return w
	} else if (w >= 0) {
		return alDiv(w, xaAirOptKbPow2(k))
	} else {
		p2 := xaAirOptKbPow2(k)
		return (0 - alDiv(((0 - w) + (p2 - 1)), p2))
	}
}

// Extract signed lower bound from a `(range lo hi)` fact list, or nil.
// local
func xaAirOptLoopRangeLo(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		pairp(alTail(alHead(fs))) &&
		numberp(nth(1, alHead(fs))) &&
		(!(f64p(nth(1, alHead(fs)))))) {
		return nth(1, alHead(fs))
	} else {
		return xaAirOptLoopRangeLo(alTail(fs))
	}
}

// True when constant loop limit `lim` minus known IV lower bound is statically `< mt * c` (versioned loop is dead).
func xaAirOptLoopShortTripP(lim any, iv any, fx_2 any, c int64, mt int64) any {
	lv := xaAirOptLoopImm(lim)
	if (lv == nil) {
		return nil
	} else {
		pnm := alVecRef(iv, 1)
		pval := alVecRef(iv, 2)
		lo0 := xaAirOptLoopRangeLo(xaAirVValFacts(pnm, alVecRef(fx_2, 2)))
		lo := func() any {
			if (lo0 == nil) {
				return nil
			} else if alTruthy(pval) {
				return (lo0 * 8)
			} else {
				return lo0
			}
		}()
		return ((!(lo == nil)) && ((lv - lo) < alWrap((mt * c))))
	}
}

// Module-wide Proven-Writable Fast Twin pass on finalized AIR-L functions.
func xaAirPtwModPass(fns any, modData any) any {
	allNames := xaAirPtwAllNames(fns, map[any]any{})
	roFns := xaAirPtwCollectLeafs(fns, xaAirPwfRoFns(fns, map[any]any{}))
	c0 := xaAirPtwCollect(fns, allNames, map[any]any{})
	if (alLen(c0) == 0) {
		return fns
	} else {
		c1 := xaAirPtwPropKinds(c0, 6)
		retp0 := xaAirPtwInitRetp(mapKeys(c1), c1, map[any]any{})
		gp := xaAirPtwGfpPair(c1, roFns, retp0, 12)
		conv := alHead(gp)
		retp := alTail(gp)
		called := xaAirPtwCalledSet(mapKeys(conv), conv, map[any]any{})
		twins := xaAirPtwSelectTwins(mapKeys(conv), conv, called, map[any]any{})
		if (alLen(twins) == 0) {
			return fns
		} else {
			return xaAirPtwApplyFns(fns, twins, conv, roFns, retp, nil, nil)
		}
	}
}

// local
func xaBeX64SwFtProPureP(xs any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alEqual(ins, []any{18, 5}) ||
			alEqual(ins, []any{1, 5, 4}) ||
			((op == 20) && numberp(nth(1, ins))) ||
			((op == 18) && alTruthy(xaBeX64SwCsRegP(nth(1, ins)))) ||
			((op == 12) && (nth(1, ins) == 4)) ||
			((op == 3) &&
				(nth(1, ins) == 5) &&
				(nth(2, ins) < -8) &&
				alTruthy(xaBeX64SwCsRegP(nth(3, ins)))) ||
			((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < -8) && alEqual(nth(3, ins), 7))) {
			return xaBeX64SwFtProPureP(alTail(xs))
		} else {
			return nil
		}
	}
}

// local
func xaBeX64SwFtInstOkP(ins any) any {
	op := alHead(ins)
	if (((op == 3) || (op == 136)) && (xaListLen(ins) == 4)) {
		b := nth(1, ins)
		d := nth(2, ins)
		src := nth(3, ins)
		return (numberp(b) &&
			numberp(d) &&
			numberp(src) &&
			(!(b == 4)) &&
			(!(b == 5)) &&
			(!alTruthy(xaBeX64SwCsRegP(b))) &&
			(!(src == 4)) &&
			(!(src == 5)) &&
			(!alTruthy(xaBeX64SwCsRegP(src))))
	} else {
		pi := xaBeX64SwPureInfo(ins, nil)
		return ((!(pi == nil)) && ((alHead(pi) & 61496) == 0) && ((alTail(pi) & 61496) == 0))
	}
}

// local
func xaBeX64SwFtFlagsDeadP(xs any, tails any, depth any) any {
	if ((xs == nil) || (depth <= 0)) {
		return nil
	} else if alTruthy(xaBeX64PeepFlagsDeadNextP(xs, nil, 16)) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) || (op == 50) || (op == 51) || (op == 191)) {
			return xaBeX64SwFtFlagsDeadP(alTail(xs), tails, depth)
		} else if ((op == 7) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) {
			t2 := alGet(tails, nth(1, ins))
			if (t2 == nil) {
				return nil
			} else {
				return xaBeX64PeepFlagsDeadNextP(t2, nil, 16)
			}
		} else if ((!(xaBeX64SwPureInfo(ins, nil) == nil)) && (!(op == 76)) && (!(op == 140))) {
			return xaBeX64SwFtFlagsDeadP(alTail(xs), tails, alWrap((depth - 1)))
		} else {
			return nil
		}
	}
}

// True when no branch, jump, RIP-relative label reference, or indirect switch jump in `xs` can reach `lbls`.
// local
func xaBeX64SwFtNoRefP(xs any, lbls any) any {
	if ((xs == nil) || (alLen(lbls) == 0)) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 60) {
			return nil
		} else if (((op == 5) || (op == 6) || (op == 15) || (op == 16)) && alHas(lbls, nth(2, ins))) {
			return nil
		} else if (((op == 7) || (op == 8) || (op == 17)) && alHas(lbls, nth(1, ins))) {
			return nil
		} else {
			return xaBeX64SwFtNoRefP(alTail(xs), lbls)
		}
	}
}

// local
func xaBeX64SwFtSkipEpi(xs any, nrest any) any {
	if (xs == nil) {
		return nil
	} else if ((nrest < 5) &&
		(alHead(alHead(xs)) == 2) &&
		(nth(2, alHead(xs)) == 5) &&
		(nth(3, alHead(xs)) < 0) &&
		alTruthy(xaBeX64SwCsRegP(nth(1, alHead(xs))))) {
		return xaBeX64SwFtSkipEpi(alTail(xs), alWrap((nrest + 1)))
	} else if (alEqual(alHead(xs), []any{1, 4, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(nth(1, xs), []any{19, 5}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(nth(2, xs), []any{21})) {
		return alTail(alTail(alTail(xs)))
	} else {
		return nil
	}
}

// True when neither `lslow` nor any `ft-br` target in `xs` points to a label inside `pfx-lbls`.
// local
func xaBeX64SwFtBrsOutsideP(xs any, lslow any, pfxLbls any) any {
	if alHas(pfxLbls, lslow) {
		return nil
	} else if (xs == nil) {
		return true
	} else if (alEq(alHead(alHead(xs)), alSym("ft-br")) && alHas(pfxLbls, nth(2, alHead(xs)))) {
		return nil
	} else {
		return xaBeX64SwFtBrsOutsideP(alTail(xs), lslow, pfxLbls)
	}
}

// local
func xaBeX64SwFtScan(xs any, k any, tails any, pfxAcc any, pfxLbls any) any {
	if ((xs == nil) || (k >= 32)) {
		return nil
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		if ((op == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) {
			return xaBeX64SwFtScan(r1, k, tails, alCons(ins, pfxAcc), alPut(pfxLbls, nth(1, ins), true))
		} else if ((op == 5) && alTruthy(xaBeX64PeepLocalLblP(nth(2, ins)))) {
			tgt := nth(2, ins)
			hasLbl := (pairp(r1) && (alHead(alHead(r1)) == 0))
			e0 := func() any { if alTruthy(hasLbl) { return alTail(r1) }; return r1 }()
			hasMv := (pairp(e0) && alEqual(alHead(e0), []any{150, 224, 0}))
			epiIn := func() any { if alTruthy(hasMv) { return alTail(e0) }; return e0 }()
			remAfterEpi := xaBeX64SwFtSkipEpi(epiIn, 0)
			ttail := alGet(tails, tgt)
			if ((!(remAfterEpi == nil)) &&
				(!(ttail == nil)) &&
				alTruthy(xaBeX64SwFtFlagsDeadP(ttail, tails, 4)) &&
				alTruthy(xaBeX64SwFtNoRefP(
					func() any { if alTruthy(hasLbl) { return r1 }; return remAfterEpi }(),
					pfxLbls,
				)) &&
				alTruthy(xaBeX64SwFtBrsOutsideP(pfxAcc, tgt, pfxLbls))) {
				return []any{
					reverse(pfxAcc),
					nth(1, ins),
					tgt,
					func() any { if alTruthy(hasLbl) { return r1 }; return remAfterEpi }(),
					hasMv,
				}
			} else if ((!(ttail == nil)) && alTruthy(xaBeX64SwFtFlagsDeadP(ttail, tails, 4))) {
				return xaBeX64SwFtScan(
					r1,
					alWrap((k + 1)),
					tails,
					alCons([]any{alSym("ft-br"), nth(1, ins), tgt}, pfxAcc),
					pfxLbls,
				)
			} else {
				return nil
			}
		} else if alTruthy(xaBeX64SwFtInstOkP(ins)) {
			return xaBeX64SwFtScan(r1, alWrap((k + 1)), tails, alCons(ins, pfxAcc), pfxLbls)
		} else {
			return nil
		}
	}
}

// local
func xaBeX64SwFtEmit(xs any, pro any, cmod any, pfxAcc any, stubsAcc any) any {
	if (xs == nil) {
		return []any{reverse(pfxAcc), stubsAcc, cmod}
	} else {
		ins := alHead(xs)
		if alEq(alHead(ins), alSym("ft-br")) {
			lp := xaCmodLabel(".Lswf_", cmod)
			slbl := alHead(lp)
			st1 := alCons([]any{7, nth(2, ins)}, xaRevPrepend(pro, alCons([]any{0, slbl}, stubsAcc)))
			return xaBeX64SwFtEmit(alTail(xs), pro, alTail(lp), alCons([]any{5, nth(1, ins), slbl}, pfxAcc), st1)
		} else {
			return xaBeX64SwFtEmit(alTail(xs), pro, cmod, alCons(ins, pfxAcc), stubsAcc)
		}
	}
}

func xaBeX64SwFallthroughRet(ir any, prePro any, pro any, rest any, fr any, spillM any, cmod any) any {
	if (alTruthy(xaBeX64FrCountedP(fr)) ||
		(!(spillM == 0)) ||
		(xaListLen(pro) > 16) ||
		(!alTruthy(xaBeX64SwFtProPureP(pro)))) {
		return alCons(ir, cmod)
	} else {
		tails := xaBeX64SwLocalTails(rest, map[any]any{})
		sc := xaBeX64SwFtScan(rest, 0, tails, nil, map[any]any{})
		if (sc == nil) {
			return alCons(ir, cmod)
		} else {
			em := xaBeX64SwFtEmit(nth(0, sc), pro, cmod, nil, nil)
			pfx := nth(0, em)
			stubs := reverse(nth(1, em))
			cmod1 := nth(2, em)
			win64P := alAnd((!(cmod == nil)), func() any { return xaTgtWin64AbiP(xaCmodTargetDesc(cmod)) })
			if (alTruthy(win64P) && (!(stubs == nil))) {
				return alCons(ir, cmod)
			} else {
				cc := nth(1, sc)
				lslow := nth(2, sc)
				rem := nth(3, sc)
				hasMv := nth(4, sc)
				lp := xaCmodLabel(".Lswp_", cmod1)
				plbl := alHead(lp)
				cmod2 := alTail(lp)
				fallOk := (pairp(rem) && alEqual(alHead(rem), []any{0, lslow}))
				slowHdr := func() any { if alTruthy(fallOk) { return alCons([]any{0, plbl}, pro) }; return xaAppendFast(alCons([]any{0, plbl}, pro), []any{[]any{7, lslow}}) }()
				retSeq := func() any { if alTruthy(hasMv) { return []any{[]any{5, cc, plbl}, []any{150, 224, 0}, []any{21}} }; return []any{[]any{5, cc, plbl}, []any{21}} }()
				tail1 := func() any { if (stubs == nil) { return rem }; return xaAppendFast(rem, stubs) }()
				ir1 := xaAppendFast(prePro, xaAppendFast(pfx, xaAppendFast(retSeq, xaAppendFast(slowHdr, tail1))))
				return alCons(ir1, cmod2)
			}
		}
	}
}

// Match `(l.add (l.shl x 3) 8*k)` where `x` is a narrow `l.sext`/`l.zext` to `i64` (source width <= 32, so |x| <= 2^32)
// and |8*k| <= 2^40, so `(x << 3) + 8*k` cannot wrap signed 64-bit and `(l.sar ... 3)` folds cleanly to `(l.add x k)`.
func xaAirOptLMatchSar3Add(a0 any, defM any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(a0), alSym("var")))) {
		return nil
	} else {
		da := alGet(defM, xaAirVOpArg1(a0))
		if (!(pairp(da) && alEq(alHead(da), alSym("add-imm")) && alEq(xaAirVOpTag(nth(1, da)), alSym("var")))) {
			return nil
		} else {
			k8 := nth(2, da)
			ds := alGet(defM, xaAirVOpArg1(nth(1, da)))
			if (numberp(k8) &&
				(!f64p(k8)) &&
				(alMod(k8, 8) == 0) &&
				(k8 >= -1099511627776) &&
				(k8 <= 1099511627775) &&
				pairp(ds) &&
				alEq(alHead(ds), alSym("shl")) &&
				(nth(2, ds) == 3) &&
				alEq(xaAirVOpTag(nth(1, ds)), alSym("var"))) {
				xnm := xaAirVOpArg1(nth(1, ds))
				ent := alGet(valtbl, xnm)
				dty := func() any { if (pairp(ent) && (!(nth(1, ent) == nil))) { return alStr(nth(1, ent)) }; return "" }()
				dop := func() any { if (pairp(ent) && (!(nth(5, ent) == nil))) { return alStr(nth(5, ent)) }; return "" }()
				site := func() any { if (alEqual(dty, "i64") && (alEqual(dop, "l.sext") || alEqual(dop, "l.zext"))) { return xaAirOptLicmSite(xnm, valtbl, blocks) }; return nil }()
				sargs := func() any { if ((!(site == nil)) && (!(nth(1, site) == nil))) { return xaAirInstArgs(nth(1, site)) }; return nil }()
				srcOp := func() any {
					if (pairp(sargs) && alEq(xaAirVOpTag(alHead(sargs)), alSym("imm-type")) && pairp(alTail(sargs))) {
						return nth(1, sargs)
					} else if pairp(sargs) {
						return alHead(sargs)
					} else {
						return nil
					}
				}()
				sw := func() any { if (srcOp == nil) { return 0 }; return xaAirOptKbWidth(xaAirVOpType(srcOp, valtbl)) }()
				if ((sw > 0) && (sw <= 32)) {
					return alCons(nth(1, ds), alDiv(k8, 8))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// True when `a` is defined by `(l.add x y)` where one operand equals `b` and `srng` proves both `x, y >= 0`
// with `hi(x) + hi(y) <= 2^63 - 1` (no unsigned 64-bit wrap), so `(l.ult a b)` is statically `'false`.
func xaAirDpUltNonnegAddP(a any, b any, srng any, blocks any, valtbl any) any {
	if (!(alEq(xaAirVOpTag(a), alSym("var")) && alEq(xaAirVOpTag(b), alSym("var")))) {
		return nil
	} else {
		site := xaAirOptLicmSite(xaAirVOpArg1(a), valtbl, blocks)
		if ((site == nil) || (nth(1, site) == nil)) {
			return nil
		} else {
			ins := nth(1, site)
			args := xaAirInstArgs(ins)
			if (!(alEqual(alStr(xaAirInstOp(ins)), "l.add") && pairp(args) && pairp(alTail(args)))) {
				return nil
			} else {
				x := nth(0, args)
				y := nth(1, args)
				other := func() any {
					if alEqual(x, b) {
						return y
					} else if alEqual(y, b) {
						return x
					} else {
						return nil
					}
				}()
				if (other == nil) {
					return nil
				} else {
					ro := xaAirOptLDpOpSrng(other, srng)
					rb := xaAirOptLDpOpSrng(b, srng)
					return (pairp(ro) &&
						pairp(rb) &&
						(!(alHead(ro) == nil)) &&
						(alHead(ro) >= 0) &&
						(!(alTail(ro) == nil)) &&
						(!(alHead(rb) == nil)) &&
						(alHead(rb) >= 0) &&
						(!(alTail(rb) == nil)) &&
						((alTail(ro) + alTail(rb)) <= 9223372036854775807))
				}
			}
		}
	}
}

// Shared R2 fresh suffix allocator and memory-forwarding table helpers (placed here to keep `xa_air_fmt` < 3000 LOC).
func xaAirR2SfxFreeP(keys any, sfx any, tbl any) any {
	if (keys == nil) {
		return true
	} else if alHas(tbl, alCat(alHead(keys), sfx)) {
		return nil
	} else {
		return xaAirR2SfxFreeP(alTail(keys), sfx, tbl)
	}
}

func xaAirR2PickSfx(pfx any, vkeys any, bkeys any, vt any, bi any, k int64) any {
	sfx := alCat(pfx, alCat(alStr(k), "_"))
	if (alTruthy(xaAirR2SfxFreeP(vkeys, sfx, vt)) && alTruthy(xaAirR2SfxFreeP(bkeys, sfx, bi))) {
		return sfx
	} else {
		return xaAirR2PickSfx(pfx, vkeys, bkeys, vt, bi, alWrap((k + 1)))
	}
}

func xaAirR2mTySz(ty any) int64 {
	if (pairp(ty) &&
		alEqual(alHead(ty), alSym("vec")) &&
		alEqual(nth(1, ty), "f64") &&
		alEqual(nth(2, ty), 2)) {
		return 16
	} else if (alEqual(ty, "f64") || alEqual(ty, "i64") || alEqual(ty, "val")) {
		return 8
	} else if (alEqual(ty, "i32") || alEqual(ty, "f32")) {
		return 4
	} else if alEqual(ty, "i16") {
		return 2
	} else if alEqual(ty, "i8") {
		return 1
	} else {
		return 0
	}
}

func xaAirR2mTyKey(ty any) string {
	if pairp(ty) {
		return alCat("v:", alCat(alStr(nth(1, ty)), alCat(":", alStr(nth(2, ty)))))
	} else {
		return alStr(ty)
	}
}

// Keep ONLY entries on the EXACT SAME base SSA name whose byte range `[ed, ed+es)` is strictly disjoint from `[d, d+sz)`.
// Every entry on any different base SSA name (may alias!) and every overlapping entry on the same base is DROPPED.
func xaAirR2mKill(entList any, base any, d int64, sz int64, acc any) any {
	if (entList == nil) {
		return acc
	} else {
		e := alHead(entList)
		eb := nth(0, e)
		ed := nth(2, e)
		es := nth(3, e)
		keep := (alEqual(eb, base) && ((ed >= alWrap((d + sz))) || (d >= alWrap((ed + es)))))
		return xaAirR2mKill(
			alTail(entList),
			base,
			d,
			sz,
			func() any { if alTruthy(keep) { return alCons(e, acc) }; return acc }(),
		)
	}
}

// Transitively chase `sub-m` with cycle detection (fail-closed -> nil).
// local
func xaAirR2mChase(op any, sm any, seen any, fuel int64) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return op
	} else if (fuel <= 0) {
		return nil
	} else {
		vn := xaAirVOpArg1(op)
		if alHas(seen, vn) {
			return nil
		} else {
			nx := alGet(sm, vn)
			if (nx == nil) {
				return op
			} else {
				return xaAirR2mChase(nx, sm, alPut(seen, vn, true), alWrap((fuel - 1)))
			}
		}
	}
}

func xaAirR2mFlatten(ks any, sm any, lim int64, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		v := xaAirR2mChase(alGet(sm, alHead(ks)), sm, alPut(map[any]any{}, alHead(ks), true), lim)
		if (v == nil) {
			return nil
		} else {
			return xaAirR2mFlatten(alTail(ks), sm, lim, alPut(acc, alHead(ks), v))
		}
	}
}

func xaAirR2mFind(entList any, base any, ty any, d int64) any {
	if (entList == nil) {
		return nil
	} else if (alEqual(nth(0, alHead(entList)), base) &&
		alEqual(nth(1, alHead(entList)), ty) &&
		(nth(2, alHead(entList)) == d)) {
		return alHead(entList)
	} else {
		return xaAirR2mFind(alTail(entList), base, ty, d)
	}
}

// True when `attrs` contains only harmless fixnum-kind hints (`k0`/`k1`) or is nil.
func xaAirR2jtAttrsOkP(attrs any) any {
	if (attrs == nil) {
		return true
	} else if (pairp(alHead(attrs)) &&
		(alEqual(alStr(alHead(alHead(attrs))), "k0") || alEqual(alStr(alHead(alHead(attrs))), "k1"))) {
		return xaAirR2jtAttrsOkP(alTail(attrs))
	} else {
		return nil
	}
}

func xaAirR2vDefPos(insts []any, i int64, n int64, defM any, posM any) any {
	if (i >= n) {
		return alCons(defM, posM)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && (alTail(ds) == nil)) {
			dn := xaAirVDstName(alHead(ds))
			return xaAirR2vDefPos(insts, alWrap((i + 1)), n, alPut(defM, dn, ins), alPut(posM, dn, i))
		} else {
			return xaAirR2vDefPos(insts, alWrap((i + 1)), n, defM, posM)
		}
	}
}

func xaAirR2vRoPureP(op any) any {
	return (alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.bitcast") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "h.const") ||
		alEqual(op, "v.add") ||
		alEqual(op, "v.sub") ||
		alEqual(op, "v.mul") ||
		alEqual(op, "v.broadcast") ||
		alEqual(op, "v.pack") ||
		alEqual(op, "v.packh") ||
		alEqual(op, "v.extract"))
}

