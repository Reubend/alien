// [Alien pure view (go) | 173 fns, 0 structs | 21 effectful]
// effects: spawn=2, pmap=2
package alien

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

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
func alIsVec(x any) bool { _, ok := x.([]any); return ok }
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
func alRecv() any { return nil }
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

// Check whether a byte is Lisp whitespace recognized by the signature scanner (matches parse-lisp).
func xalIsLispWs(c int64) bool {
	return ((c == 32) || (c == 10) || (c == 9) || (c == 13))
}

// Check whether a byte delimits a Lisp atom token in the signature scanner.
func xalIsLispDelim(c int64) bool {
	return (alTruthy(xalIsLispWs(c)) ||
		(c == 40) ||
		(c == 41) ||
		(c == 34) ||
		(c == 39) ||
		(c == 59) ||
		(c == 44) ||
		(c == 96))
}

// Skip a double-quoted Lisp string literal while respecting backslash escapes.
func xalSkipLispStr(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else {
		c := alAt(s, i)
		if (c == 34) {
			return alWrap((i + 1))
		} else if (c == 92) {
			return xalSkipLispStr(s, alWrap((i + 2)), n)
		} else {
			return xalSkipLispStr(s, alWrap((i + 1)), n)
		}
	}
}

// |...| symbol token (only at a token start, like the compiler's reader): runs to the matching unescaped `|`
// (backslash escapes the next byte); an unterminated one runs to the end of the text.
func xalSkipBarSym(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else {
		c := alAt(s, i)
		if (c == 124) {
			return alWrap((i + 1))
		} else if (c == 92) {
			return xalSkipBarSym(s, alWrap((i + 2)), n)
		} else {
			return xalSkipBarSym(s, alWrap((i + 1)), n)
		}
	}
}

// Symbol name of a |...| token, decoded by the compiler's own reader (case folding and escapes included).
// An unreadable token (unterminated) keeps its raw text.
func xalBarName(raw string) string {
	r := tryParseLisp(raw)
	if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1)) && symbolp(alHead(alAt(r, 1)))) {
		return alStr(alHead(alAt(r, 1)))
	} else {
		return raw
	}
}

// Scan to the end of a Lisp atom and track whether any uppercase ASCII letter requires downcasing.
func xalScanLispAtom(s string, i int64, n int64, hasUp bool) (any, any) {
	if (i >= n) {
		return i, hasUp
	} else {
		c := alAt(s, i)
		if alTruthy(xalIsLispDelim(c)) {
			return i, hasUp
		} else {
			return xalScanLispAtom(
				s,
				alWrap((i + 1)),
				n,
				alOr(hasUp, func() any { return ((c >= 65) && (c <= 90)) }),
			)
		}
	}
}

// Map a capability name string (io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, dyn, ffi) to its bitmask.
func xalCapNameMask(c string) int64 {
	if alEqual(c, "io") {
		return 1
	} else if alEqual(c, "fs-ro") {
		return 2
	} else if alEqual(c, "fs-rw") {
		return 4
	} else if alEqual(c, "fs") {
		return 6
	} else if alEqual(c, "net") {
		return 8
	} else if alEqual(c, "exec") {
		return 16
	} else if alEqual(c, "actors") {
		return 32
	} else if alEqual(c, "jit") {
		return 64
	} else if alEqual(c, "try") {
		return 128
	} else if alEqual(c, "dyn") {
		return 256
	} else if alEqual(c, "ffi") {
		return 512
	} else {
		return 0
	}
}

// Convert a '!cap' token into its capability bitmask, or 0 if not a capability annotation.
func xalCapTokMask(tok string) int64 {
	n := alLen(tok)
	if ((n >= 2) && (alAt(tok, 0) == 33)) {
		return xalCapNameMask(alSub(tok, 1, n))
	} else {
		return 0
	}
}

// Store a positive uniqueness/capability bitmask for name, deleting any stale zero entry.
func xalPutNonzeroMask(mp XalIntmap, nm string, mask int64) XalIntmap {
	if (mask > 0) {
		return alNarrow[XalIntmap](alPut(mp, nm, mask))
	} else if alHas(mp, nm) {
		return alNarrow[XalIntmap](alDel(mp, nm))
	} else {
		return mp
	}
}

// Record a top-level public or private defun signature and its uniqueness/capability masks.
func xalRecDefun(meta []any, umask int64, cmask int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, mst []any) (any, any, any, any) {
	kind := alAt(meta, 0)
	name := alAt(meta, 1)
	pc := alAt(meta, 2)
	if (kind == 1) {
		uq1 := xalPutNonzeroMask(alAt(mst, 9), name, umask)
		cp1 := xalPutNonzeroMask(alAt(mst, 11), name, cmask)
		return alPut(defuns, name, pc), ldefuns, alCons(alCons(name, pc), topOrd), alPut(alPut(mst, 9, uq1), 11, cp1)
	} else {
		return defuns, alPut(ldefuns, name, pc), topOrd, mst
	}
}

// Qualify module-local definitions as '<mod>/<name>' and promote exported defs to public signatures.
func xalFinalizeModDefsLoop(curMod string, mexp XalStrset, mdefs XalVeclist, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, uniqs XalIntmap, caps XalIntmap) (any, any, any, any, any) {
	if (mdefs == nil) {
		return defuns, ldefuns, topOrd, uniqs, caps
	} else {
		ent := alHead(mdefs)
		kind := alAt(ent, 0)
		raw := alAt(ent, 1)
		ar := alAt(ent, 2)
		umask := alAt(ent, 3)
		cmask := alAt(ent, 4)
		mangled := alCat(curMod, "/", raw)
		isExp := (alHas(mexp, raw) || alHas(mexp, "*") || alHas(mexp, ":all"))
		if ((kind == 1) && alTruthy(isExp)) {
			return xalFinalizeModDefsLoop(
				curMod,
				mexp,
				alTail(mdefs),
				alPut(defuns, mangled, ar),
				ldefuns,
				alCons(alCons(mangled, ar), topOrd),
				xalPutNonzeroMask(uniqs, mangled, umask),
				xalPutNonzeroMask(caps, mangled, cmask),
			)
		} else {
			return xalFinalizeModDefsLoop(
				curMod,
				mexp,
				alTail(mdefs),
				defuns,
				alPut(ldefuns, mangled, ar),
				topOrd,
				uniqs,
				caps,
			)
		}
	}
}

// Build a set of raw unqualified function names defined inside the current (module ...) block.
func xalMdefsRawMap(mdefs XalVeclist, acc XalUniqstrset) XalUniqstrset {
	if (mdefs == nil) {
		return acc
	} else {
		return xalMdefsRawMap(alTail(mdefs), alPut(acc, alAt(alHead(mdefs), 1), true))
	}
}

// Propagate unresolved module-body symbol references to top-level refs after excluding module-local defs.
func xalFlushModRefsLoop(ks XalStrlist, mraw XalStrset, tr XalStrset) XalStrset {
	if (ks == nil) {
		return tr
	} else {
		k := alHead(ks)
		return xalFlushModRefsLoop(
			alTail(ks),
			mraw,
			func() any { if alHas(mraw, k) { return tr }; return alPut(tr, k, true) }(),
		)
	}
}

// Flush deferred symbol references recorded inside a closed (module ...) block into unit-level references.
func xalFlushModRefs(mst []any) XalStrset {
	mrefs := alAt(mst, 13)
	if (alLen(mrefs) == 0) {
		return alAt(mst, 12)
	} else {
		return xalFlushModRefsLoop(mapKeys(mrefs), xalMdefsRawMap(alAt(mst, 2), map[any]any{}), alAt(mst, 12))
	}
}

// Record a parsed defun signature either at file scope or inside the active (module ...) accumulator.
func xalRecFormDef(kind int64, name string, pc int64, umask int64, cmask int64, mst []any, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair) (any, any, any, any) {
	curMod := alAt(mst, 0)
	bmask := alAt(mst, 14)
	mst0 := alPut(alPut(alPut(alPut(mst, 7, 0), 8, 0), 10, 0), 14, 0)
	if (alLen(curMod) == 0) {
		return xalRecDefun(
			[]any{kind, name, pc},
			umask,
			cmask,
			defuns,
			ldefuns,
			topOrd,
			func() any { if (kind == 1) { return alPut(mst0, 15, xalPutNonzeroMask(alAt(mst0, 15), name, bmask)) }; return mst0 }(),
		)
	} else {
		nm2 := alPut(alPut(mst0, 2, alCons([]any{kind, name, pc, umask, cmask, bmask}, alAt(mst0, 2))), 3, alPut(alAt(mst0, 3), name, true))
		return defuns, ldefuns, topOrd, nm2
	}
}

// Append a length-prefixed token to the structural declaration fingerprint stream for cache invalidation.
func xalPushDeclTok(mst []any, tok string) []any {
	acc := alAt(mst, 6)
	return alNarrow[[]any](alPut(mst, 6, alCons(tok, alCons(bytesU32(alLen(tok)), acc))))
}

// Append sorted '<pfx><name>:<mask>' tokens into the declaration hash stream so mask changes invalidate caches.
func xalPushMaskDeclsLoop(pfx string, keys XalStrlist, mp XalIntmap, acc XalStrlist) XalStrlist {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		tok := alCat(pfx, k, ":", alStr(alMapGetOr(mp, k, 0)))
		return xalPushMaskDeclsLoop(pfx, alTail(keys), mp, alCons(tok, alCons(bytesU32(alLen(tok)), acc)))
	}
}

// Mark the start of a structural top-level declaration (macro/struct/data/import/export) in the fingerprint stream.
func xalDeclStart(mst []any, kind string) []any {
	curMod := alAt(mst, 0)
	return xalPushDeclTok(xalPushDeclTok(mst, alCat("@", curMod)), alCat("(", kind))
}

// Append sorted uniqueness and capability mask tokens to the declaration stream and return its SHA-256 hash.
func xalFinishScanDecls(u2 XalIntmap, c2 XalIntmap, mst []any) string {
	ukeys := mapKeys(u2)
	drev1 := func() any { if (ukeys == nil) { return alAt(mst, 6) }; return xalPushMaskDeclsLoop("!u:", xalSortStrList(ukeys), u2, alAt(mst, 6)) }()
	ckeys := mapKeys(c2)
	drev2 := func() any { if (ckeys == nil) { return drev1 }; return xalPushMaskDeclsLoop("!c:", xalSortStrList(ckeys), c2, drev1) }()
	b2 := alAt(mst, 15)
	bkeys := mapKeys(b2)
	drev3 := func() any { if (bkeys == nil) { return drev2 }; return xalPushMaskDeclsLoop("!b:", xalSortStrList(bkeys), b2, drev2) }()
	if (drev3 == nil) {
		return ""
	} else {
		return xalHash16(bytesConcat(reverse(drev3)))
	}
}

// Check whether the signature scanner state is currently inspecting a defun's return-type or capability header.
func xalScanInHdrP(hst int64) bool {
	return ((hst == 9) || (hst == 10) || (hst == 12) || (hst == 13) || (hst == 14) || (hst == 17))
}

// Skip a string while preserving declaration tokens and closing any pending signature.
// local
func xalScanString(s string, i int64, n int64, depth int64, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, refs XalUniqstrset, mst []any, bdepth int64) []any {
	ni := xalSkipLispStr(s, alWrap((i + 1)), n)
	if (depth == bdepth) {
		return xalScanLoop(s, ni, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, refs, mst)
	} else if (hst == 10) {
		return xalScanLoop(s, ni, n, depth, nil, 12, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst)
	} else if alTruthy(xalScanInHdrP(hst)) {
		d2, ld2, to2, nmst := xalRecFormDef(
	hkind,
	hname,
	pc,
	alAt(mst, 7),
	func() any { if ((hst == 14) || (hst == 17)) { return alAt(mst, 10) }; return 0 }(),
	mst,
	defuns,
	ldefuns,
	topOrd,
)
		return xalScanLoop(s, ni, n, depth, nil, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
	} else {
		nmst0 := func() any { if ((hst == 8) || (hst == 7)) { return xalPushDeclTok(mst, alSub(s, i, ni)) }; return mst }()
		nmst := func() any {
			if ((hst == 4) && (depth == alWrap((bdepth + 3)))) {
				ptok := alAt(nmst0, 8)
				k := alWrap((pc - 1))
				isBang := ((ptok == 1) &&
					(alWrap((ni - i)) >= 4) &&
					(alAt(s, alWrap((i + 1))) == 33) &&
					(k >= 0) &&
					(k < 60))
				um0 := alAt(nmst0, 7)
				um1 := func() any { if (alTruthy(isBang) && ((um0 & alWrap(alShl(1, k))) == 0)) { return (um0 | alWrap(alShl(1, k))) }; return um0 }()
				return alPut(alPut(nmst0, 7, um1), 8, alWrap((ptok + 1)))
			} else {
				return nmst0
			}
		}()
		nhst := func() any { if ((hst == 4) || (hst == 7) || (hst == 8) || (hst == 11)) { return hst }; return 0 }()
		return xalScanLoop(s, ni, n, depth, nil, nhst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, nmst)
	}
}

// Advance over quote prefixes and record the implicit proper-list reference for splicing.
// local
func xalScanQuote(s string, i int64, n int64, depth int64, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, refs XalUniqstrset, mst []any, bdepth int64, c int64, inMod bool) []any {
	isSpl := ((c == 44) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 64))
	ni := func() any { if alTruthy(isSpl) { return alWrap((i + 2)) }; return alWrap((i + 1)) }()
	var nrefs XalUniqstrset = func() any { if alTruthy(isSpl) { return alPut(refs, "xa-std-proper-list-p", true) }; return refs }()
	mstS := func() any { if alTruthy(isSpl) { return func() any { if alTruthy(inMod) { return alPut(mst, 13, alPut(alAt(mst, 13), "xa-std-proper-list-p", true)) }; return alPut(mst, 12, alPut(alAt(mst, 12), "xa-std-proper-list-p", true)) }() }; return mst }()
	if (depth == bdepth) {
		return xalScanLoop(
			s,
			ni,
			n,
			depth,
			((c == 39) || (c == 96)),
			0,
			0,
			"",
			0,
			defuns,
			ldefuns,
			topOrd,
			nrefs,
			mstS,
		)
	} else if alTruthy(xalScanInHdrP(hst)) {
		d2, ld2, to2, nmst := xalRecFormDef(
	hkind,
	hname,
	pc,
	alAt(mstS, 7),
	func() any { if ((hst == 14) || (hst == 17)) { return alAt(mstS, 10) }; return 0 }(),
	mstS,
	defuns,
	ldefuns,
	topOrd,
)
		return xalScanLoop(s, ni, n, depth, nil, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
	} else {
		nmst0 := func() any { if ((hst == 8) || (hst == 7)) { return xalPushDeclTok(mstS, alSub(s, i, ni)) }; return mstS }()
		nmst := func() any { if ((hst == 4) && (depth == alWrap((bdepth + 3)))) { return alPut(nmst0, 8, alWrap((alAt(nmst0, 8) + 1))) }; return nmst0 }()
		nhst := func() any { if ((hst == 4) || (hst == 7) || (hst == 8) || (hst == 11)) { return hst }; return 0 }()
		return xalScanLoop(s, ni, n, depth, nil, nhst, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, nmst)
	}
}

// Advance past a vector opener without treating it as an executable form head.
// local
func xalScanVector(s string, i int64, n int64, depth int64, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, refs XalUniqstrset, mst []any, bdepth int64) []any {
	if (depth == bdepth) {
		return xalScanLoop(
			s,
			alWrap((i + 2)),
			n,
			alWrap((depth + 1)),
			nil,
			0,
			0,
			"",
			0,
			defuns,
			ldefuns,
			topOrd,
			refs,
			mst,
		)
	} else if alTruthy(xalScanInHdrP(hst)) {
		d2, ld2, to2, nmst := xalRecFormDef(
	hkind,
	hname,
	pc,
	alAt(mst, 7),
	func() any { if (hst == 17) { return alAt(mst, 10) }; return 0 }(),
	mst,
	defuns,
	ldefuns,
	topOrd,
)
		return xalScanLoop(
			s,
			alWrap((i + 2)),
			n,
			alWrap((depth + 1)),
			nil,
			0,
			0,
			"",
			0,
			d2,
			ld2,
			to2,
			refs,
			nmst,
		)
	} else {
		nmst0 := func() any { if ((hst == 7) || (hst == 8)) { return xalPushDeclTok(mst, "#(") }; return mst }()
		nmst := func() any { if ((hst == 4) && (depth == alWrap((bdepth + 3)))) { return alPut(nmst0, 8, alWrap((alAt(nmst0, 8) + 1))) }; return nmst0 }()
		nhst := func() any { if ((hst == 4) || (hst == 7) || (hst == 8) || (hst == 11)) { return hst }; return 0 }()
		return xalScanLoop(
			s,
			alWrap((i + 2)),
			n,
			alWrap((depth + 1)),
			nil,
			nhst,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			refs,
			nmst,
		)
	}
}

// Enter a list and advance the form-head, parameter or capability scan state.
// local
func xalScanOpen(s string, i int64, n int64, depth int64, tq bool, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, refs XalUniqstrset, mst []any, bdepth int64) []any {
	if (depth == bdepth) {
		if alTruthy(tq) {
			return xalScanLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((depth + 1)),
				nil,
				0,
				0,
				"",
				0,
				defuns,
				ldefuns,
				topOrd,
				refs,
				mst,
			)
		} else {
			return xalScanLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((depth + 1)),
				nil,
				1,
				0,
				"",
				0,
				defuns,
				ldefuns,
				topOrd,
				refs,
				mst,
			)
		}
	} else if ((depth == alWrap((bdepth + 1))) && (hst == 2)) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth + 1)),
			nil,
			15,
			hkind,
			"",
			0,
			defuns,
			ldefuns,
			topOrd,
			refs,
			alPut(alPut(alPut(mst, 7, 0), 8, 0), 10, 0),
		)
	} else if ((depth == alWrap((bdepth + 2))) && (hst == 16)) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth + 1)),
			nil,
			18,
			hkind,
			hname,
			0,
			defuns,
			ldefuns,
			topOrd,
			refs,
			mst,
		)
	} else if ((depth == alWrap((bdepth + 1))) && (hst == 3)) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth + 1)),
			nil,
			4,
			hkind,
			hname,
			0,
			defuns,
			ldefuns,
			topOrd,
			refs,
			alPut(alPut(alPut(mst, 7, 0), 8, 0), 10, 0),
		)
	} else if ((depth == alWrap((bdepth + 2))) && (hst == 4)) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth + 1)),
			nil,
			4,
			hkind,
			hname,
			alWrap((pc + 1)),
			defuns,
			ldefuns,
			topOrd,
			refs,
			alPut(mst, 8, 0),
		)
	} else if ((depth == alWrap((bdepth + 1))) && ((hst == 9) || (hst == 12))) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth + 1)),
			nil,
			13,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			refs,
			alPut(mst, 10, 0),
		)
	} else if ((depth == alWrap((bdepth + 1))) && (hst == 10)) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth + 1)),
			nil,
			11,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			refs,
			mst,
		)
	} else if ((hst == 13) || (hst == 14) || (hst == 17)) {
		d2, ld2, to2, nmst := xalRecFormDef(
	hkind,
	hname,
	pc,
	alAt(mst, 7),
	func() any { if (hst == 17) { return alAt(mst, 10) }; return 0 }(),
	mst,
	defuns,
	ldefuns,
	topOrd,
)
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth + 1)),
			nil,
			0,
			0,
			"",
			0,
			d2,
			ld2,
			to2,
			refs,
			nmst,
		)
	} else {
		nmst0 := func() any { if ((hst == 7) || (hst == 8)) { return xalPushDeclTok(mst, "(") }; return mst }()
		nmst := func() any { if ((hst == 4) && (depth == alWrap((bdepth + 3)))) { return alPut(nmst0, 8, alWrap((alAt(nmst0, 8) + 1))) }; return nmst0 }()
		nhst := func() any { if ((hst == 4) || (hst == 7) || (hst == 8) || (hst == 11)) { return hst }; return 0 }()
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth + 1)),
			nil,
			nhst,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			refs,
			nmst,
		)
	}
}

// Close a list, recording the completed header or flushing a completed module.
// local
func xalScanClose(s string, i int64, n int64, depth int64, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, refs XalUniqstrset, mst []any, bdepth int64, inMod bool, curMod string) []any {
	if (depth == 0) {
		return xalScanLoop(s, alWrap((i + 1)), n, 0, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, refs, mst)
	} else if ((depth == 1) && alTruthy(inMod)) {
		d2, ld2, to2, u2, c2 := xalFinalizeModDefsLoop(
	curMod,
	alAt(mst, 1),
	reverse(alAt(mst, 2)),
	defuns,
	ldefuns,
	topOrd,
	alAt(mst, 9),
	alAt(mst, 11),
)
		tr2 := xalFlushModRefs(mst)
		__th_1 := xalT18cModBor(curMod, alAt(mst, 1), alAt(mst, 2), alAt(mst, 15))
		__th_2 := alPut(alPut(alPut(alPut(alPut(alPut(alPut(alPut(alPut(alPut(alPut(mst, 0, ""), 1, map[any]any{}), 2, nil), 7, 0), 8, 0), 9, u2), 10, 0), 11, c2), 12, tr2), 13, map[any]any{}), 15, __th_1)
		return xalScanLoop(s, alWrap((i + 1)), n, 0, nil, 0, 0, "", 0, d2, ld2, to2, refs, __th_2)
	} else if ((depth == alWrap((bdepth + 2))) && (hst == 16)) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth - 1)),
			nil,
			3,
			hkind,
			hname,
			0,
			defuns,
			ldefuns,
			topOrd,
			refs,
			alPut(alPut(alPut(mst, 7, 0), 8, 0), 10, 0),
		)
	} else if ((depth == alWrap((bdepth + 3))) && (hst == 18)) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth - 1)),
			nil,
			16,
			hkind,
			hname,
			0,
			defuns,
			ldefuns,
			topOrd,
			refs,
			mst,
		)
	} else if ((depth == alWrap((bdepth + 2))) && (hst == 4)) {
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth - 1)),
			nil,
			9,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			refs,
			alPut(mst, 10, 0),
		)
	} else if ((depth == alWrap((bdepth + 1))) && ((hst == 9) || (hst == 10) || (hst == 12) || (hst == 17))) {
		d2, ld2, to2, nmst := xalRecFormDef(hkind, hname, pc, alAt(mst, 7), 0, mst, defuns, ldefuns, topOrd)
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((depth - 1)),
			nil,
			0,
			0,
			"",
			0,
			d2,
			ld2,
			to2,
			refs,
			nmst,
		)
	} else if ((depth == alWrap((bdepth + 2))) && ((hst == 13) || (hst == 14))) {
		cm := func() any { if (hst == 14) { return alAt(mst, 10) }; return 0 }()
		if (cm > 0) {
			return xalScanLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((depth - 1)),
				nil,
				17,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				refs,
				alPut(mst, 10, cm),
			)
		} else {
			d2, ld2, to2, nmst := xalRecFormDef(hkind, hname, pc, alAt(mst, 7), 0, mst, defuns, ldefuns, topOrd)
			return xalScanLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((depth - 1)),
				nil,
				0,
				0,
				"",
				0,
				d2,
				ld2,
				to2,
				refs,
				nmst,
			)
		}
	} else {
		nd := alWrap((depth - 1))
		inDecl := ((hst == 6) || (hst == 7) || (hst == 8))
		nmst := func() any { if alTruthy(inDecl) { return xalPushDeclTok(mst, ")") }; return mst }()
		nhst := func() any {
			if ((hst == 4) && (nd >= alWrap((bdepth + 2)))) {
				return 4
			} else if (hst == 11) {
				if (nd >= alWrap((bdepth + 2))) {
					return 11
				} else {
					return 12
				}
			} else if ((hst == 7) && (nd >= alWrap((bdepth + 1)))) {
				return 7
			} else if ((hst == 8) && (nd >= alWrap((bdepth + 1)))) {
				return 8
			} else {
				return 0
			}
		}()
		return xalScanLoop(
			s,
			alWrap((i + 1)),
			n,
			nd,
			nil,
			nhst,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			refs,
			nmst,
		)
	}
}

// Consume an atom in a return, capability or generic header, or resume scanning the body.
// local
func xalScanAtomTail(s string, e int64, n int64, depth int64, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, nrefs XalUniqstrset, mstTr []any, isSym bool, tok string) []any {
	if (hst == 9) {
		if (alTruthy(isSym) && alEqual(tok, "->")) {
			return xalScanLoop(s, e, n, depth, nil, 10, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else {
			cm := func() any { if alTruthy(isSym) { return xalCapTokMask(tok) }; return 0 }()
			if (cm > 0) {
				return xalScanLoop(
					s,
					e,
					n,
					depth,
					nil,
					17,
					hkind,
					hname,
					pc,
					defuns,
					ldefuns,
					topOrd,
					nrefs,
					alPut(mstTr, 10, cm),
				)
			} else {
				d2, ld2, to2, nmst := xalRecFormDef(hkind, hname, pc, alAt(mstTr, 7), 0, mstTr, defuns, ldefuns, topOrd)
				return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
			}
		}
	} else if (hst == 10) {
		return xalScanLoop(s, e, n, depth, nil, 12, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr)
	} else if (hst == 11) {
		return xalScanLoop(s, e, n, depth, nil, 11, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr)
	} else if (hst == 12) {
		cm := func() any { if alTruthy(isSym) { return xalCapTokMask(tok) }; return 0 }()
		if (cm > 0) {
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				17,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				alPut(mstTr, 10, cm),
			)
		} else {
			d2, ld2, to2, nmst := xalRecFormDef(hkind, hname, pc, alAt(mstTr, 7), 0, mstTr, defuns, ldefuns, topOrd)
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
		}
	} else if (hst == 13) {
		cm := func() any { if (alTruthy(isSym) && (alLen(tok) >= 2) && (alAt(tok, 0) == 33)) { return xalCapTokMask(tok) }; return -1 }()
		if (cm >= 0) {
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				14,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				alPut(mstTr, 10, cm),
			)
		} else {
			d2, ld2, to2, nmst := xalRecFormDef(hkind, hname, pc, alAt(mstTr, 7), 0, mstTr, defuns, ldefuns, topOrd)
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
		}
	} else if (hst == 14) {
		cm := func() any { if alTruthy(isSym) { return (alAt(mstTr, 10) | xalCapTokMask(tok)) }; return alAt(mstTr, 10) }()
		return xalScanLoop(
			s,
			e,
			n,
			depth,
			nil,
			14,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			nrefs,
			alPut(mstTr, 10, cm),
		)
	} else if (hst == 15) {
		if (!alTruthy(isSym)) {
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else {
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				16,
				hkind,
				tok,
				0,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				alPut(alPut(alPut(mstTr, 7, 0), 8, 0), 10, 0),
			)
		}
	} else if (hst == 16) {
		if alTruthy(isSym) {
			return xalScanLoop(s, e, n, depth, nil, 16, hkind, hname, 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else {
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		}
	} else if (hst == 18) {
		if alTruthy(isSym) {
			return xalScanLoop(s, e, n, depth, nil, 18, hkind, hname, 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else {
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		}
	} else if (hst == 17) {
		d2, ld2, to2, nmst := xalRecFormDef(hkind, hname, pc, alAt(mstTr, 7), alAt(mstTr, 10), mstTr, defuns, ldefuns, topOrd)
		return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
	} else {
		return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
	}
}

// Process form heads, parameters and module declarations after collecting atom references.
// local
func xalScanAtomHead(s string, e int64, n int64, depth int64, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, nrefs XalUniqstrset, mstTr []any, isSym bool, tok string, bdepth int64, inMod bool, isInt bool, c int64) []any {
	if (depth == bdepth) {
		return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
	} else if (hst == 1) {
		if (alEqual(tok, "defun") || alEqual(tok, "def")) {
			return xalScanLoop(s, e, n, depth, nil, 2, 1, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else if (alEqual(tok, "defun-local") || alEqual(tok, "def-")) {
			return xalScanLoop(s, e, n, depth, nil, 2, 2, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else if ((!alTruthy(inMod)) && alEqual(tok, "module")) {
			return xalScanLoop(s, e, n, depth, nil, 5, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else if alEqual(tok, "import") {
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				6,
				0,
				"",
				0,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				xalDeclStart(mstTr, "import"),
			)
		} else if (alTruthy(inMod) && alEqual(tok, "export")) {
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				7,
				0,
				"",
				0,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				xalDeclStart(mstTr, "export"),
			)
		} else if (alEqual(tok, "struct") ||
			alEqual(tok, "defstruct") ||
			alEqual(tok, "newtype") ||
			alEqual(tok, "data") ||
			alEqual(tok, "type") ||
			alEqual(tok, "trait") ||
			alEqual(tok, "impl") ||
			alEqual(tok, "defmacro") ||
			alEqual(tok, "extern-c") ||
			alEqual(tok, "export-c")) {
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				8,
				0,
				"",
				0,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				xalDeclStart(mstTr, tok),
			)
		} else {
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		}
	} else if (hst == 2) {
		if alTruthy(isInt) {
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else {
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				3,
				hkind,
				tok,
				0,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				alPut(alPut(alPut(alPut(mstTr, 7, 0), 8, 0), 10, 0), 14, 0),
			)
		}
	} else if (hst == 3) {
		if ((!(c == 124)) && alEqual(tok, "nil")) {
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				9,
				hkind,
				hname,
				0,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				alPut(alPut(alPut(mstTr, 7, 0), 8, 0), 10, 0),
			)
		} else {
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		}
	} else if (hst == 4) {
		if (depth == alWrap((bdepth + 2))) {
			npc := func() any { if (alTruthy(isSym) && (!(alEqual(tok, "&rest")))) { return alWrap((pc + 1)) }; return pc }()
			return xalScanLoop(s, e, n, depth, nil, 4, hkind, hname, npc, defuns, ldefuns, topOrd, nrefs, mstTr)
		} else {
			nmst := func() any {
				if (depth == alWrap((bdepth + 3))) {
					ptok := alAt(mstTr, 8)
					k := alWrap((pc - 1))
					isBang := alAnd(
						(ptok == 1),
						func() any {
							return alAnd(
								isSym,
								func() any {
									return ((alLen(tok) >= 2) && (alAt(tok, 0) == 33) && (k >= 0) && (k < 60))
								},
							)
						},
					)
					um0 := alAt(mstTr, 7)
					um1 := func() any { if (alTruthy(isBang) && ((um0 & alWrap(alShl(1, k))) == 0)) { return (um0 | alWrap(alShl(1, k))) }; return um0 }()
					return alPut(alPut(mstTr, 7, um1), 8, alWrap((ptok + 1)))
				} else if ((depth == alWrap((bdepth + 4))) &&
					alTruthy(isSym) &&
					(alEqual(tok, "!unique") ||
						alEqual(tok, "!vec") ||
						alEqual(tok, "!map") ||
						alEqual(tok, "!record") ||
						alEqual(tok, "!i64-vec") ||
						alEqual(tok, "!f64-vec") ||
						alEqual(tok, "!f32-vec") ||
						alEqual(tok, "!i32-vec") ||
						alEqual(tok, "!u8-vec")) &&
					(alAt(mstTr, 8) == 2)) {
					k := alWrap((pc - 1))
					um0 := alAt(mstTr, 7)
					um1 := func() any { if ((k >= 0) && (k < 60) && ((um0 & alWrap(alShl(1, k))) == 0)) { return (um0 | alWrap(alShl(1, k))) }; return um0 }()
					return alPut(mstTr, 7, um1)
				} else {
					return mstTr
				}
			}()
			return xalScanLoop(
				s,
				e,
				n,
				depth,
				nil,
				4,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				nrefs,
				alPut(nmst, 14, xalT18cScanBorBit(mstTr, alWrap((depth - bdepth)), pc, isSym, tok)),
			)
		}
	} else if (hst == 5) {
		if (alTruthy(isSym) && (!(alEqual(tok, "nil"))) && (!(alEqual(tok, "t")))) {
			nmst := alPut(alPut(alPut(alPut(alPut(mstTr, 0, tok), 1, map[any]any{}), 2, nil), 5, alPut(alAt(mstTr, 5), tok, true)), 13, map[any]any{})
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, nmst)
		} else {
			return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
		}
	} else if (hst == 6) {
		nmst0 := xalPushDeclTok(mstTr, tok)
		nmst := func() any { if (alTruthy(isSym) && (!(alEqual(tok, "nil"))) && (!(alEqual(tok, "t")))) { return alPut(nmst0, 4, alPut(alAt(nmst0, 4), tok, true)) }; return nmst0 }()
		return xalScanLoop(s, e, n, depth, nil, 8, 0, "", 0, defuns, ldefuns, topOrd, nrefs, nmst)
	} else if (hst == 7) {
		nmst0 := xalPushDeclTok(mstTr, tok)
		nmst := func() any {
			if (alTruthy(isSym) &&
				(depth == alWrap((bdepth + 1))) &&
				(!(alEqual(tok, "nil"))) &&
				(!(alEqual(tok, "t")))) {
				return alPut(nmst0, 1, alPut(alAt(nmst0, 1), tok, true))
			} else {
				return nmst0
			}
		}()
		return xalScanLoop(s, e, n, depth, nil, 7, 0, "", 0, defuns, ldefuns, topOrd, nrefs, nmst)
	} else if (hst == 8) {
		return xalScanLoop(
			s,
			e,
			n,
			depth,
			nil,
			8,
			0,
			"",
			0,
			defuns,
			ldefuns,
			topOrd,
			nrefs,
			xalPushDeclTok(mstTr, tok),
		)
	} else {
		return xalScanAtomTail(
			s,
			e,
			n,
			depth,
			hst,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			nrefs,
			mstTr,
			isSym,
			tok,
		)
	}
}

// Classify an atom and collect its global and module-scoped references before dispatching its header state.
// local
func xalScanAtom(s string, i int64, n int64, depth int64, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, refs XalUniqstrset, mst []any, bdepth int64, inMod bool, c int64) []any {
	e, hasUp := func() any { if (c == 124) { return alValues(xalSkipBarSym(s, alWrap((i + 1)), n), nil) }; return xalScanLispAtom(s, alWrap((i + 1)), n, ((c >= 65) && (c <= 90))) }()
	isDot := ((alWrap((e - i)) == 1) && (c == 46))
	isInt := alAnd(
		(!alTruthy(isDot)),
		func() any {
			return alAnd(((c == 45) || ((c >= 48) && (c <= 57))), func() any { return xalIsIntSlice(s, i, e) })
		},
	)
	isSym := ((!alTruthy(isDot)) && (!alTruthy(isInt)))
	rawTok := func() any { if (alTruthy(isSym) || (!(hst == 0))) { return func() any { if (c == 124) { return xalBarName(alSub(s, i, e)) }; return alSub(s, i, e) }() }; return "" }()
	tok := func() any { if alTruthy(hasUp) { return stringDowncase(rawTok) }; return rawTok }()
	isUspl := alAnd(isSym, func() any { return alEqual(tok, "unquote-splicing") })
	var nrefs0 XalUniqstrset = func() any { if alTruthy(isSym) { return alPut(refs, tok, true) }; return refs }()
	var nrefs XalUniqstrset = func() any { if alTruthy(isUspl) { return alPut(nrefs0, "xa-std-proper-list-p", true) }; return nrefs0 }()
	mstTr0 := func() any { if alTruthy(isSym) { return func() any { if alTruthy(inMod) { return alPut(mst, 13, alPut(alAt(mst, 13), tok, true)) }; return alPut(mst, 12, alPut(alAt(mst, 12), tok, true)) }() }; return mst }()
	mstTr := func() any { if alTruthy(isUspl) { return func() any { if alTruthy(inMod) { return alPut(mstTr0, 13, alPut(alAt(mstTr0, 13), "xa-std-proper-list-p", true)) }; return alPut(mstTr0, 12, alPut(alAt(mstTr0, 12), "xa-std-proper-list-p", true)) }() }; return mstTr0 }()
	if (hst == 0) {
		return xalScanLoop(s, e, n, depth, nil, 0, 0, "", 0, defuns, ldefuns, topOrd, nrefs, mstTr)
	} else {
		return xalScanAtomHead(
			s,
			e,
			n,
			depth,
			hst,
			hkind,
			hname,
			pc,
			defuns,
			ldefuns,
			topOrd,
			nrefs,
			mstTr,
			isSym,
			tok,
			bdepth,
			inMod,
			isInt,
			c,
		)
	}
}

// Single-pass tail-recursive Lisp scanner collecting defun arities, module exports, imports, refs, decl hashes, and !unique/cap masks.
func xalScanLoop(s string, i int64, n int64, depth int64, tq bool, hst int64, hkind int64, hname string, pc int64, defuns XalIntmap, ldefuns XalIntmap, topOrd []XalStrintpair, refs XalUniqstrset, mst []any) []any {
	curMod := alAt(mst, 0)
	inMod := (!(alLen(curMod) == 0))
	bdepth := func() any { if alTruthy(inMod) { return 1 }; return 0 }()
	if (i >= n) {
		if alTruthy(inMod) {
			d2, ld2, to2, u2, c2 := xalFinalizeModDefsLoop(
	curMod,
	alAt(mst, 1),
	reverse(alAt(mst, 2)),
	defuns,
	ldefuns,
	topOrd,
	alAt(mst, 9),
	alAt(mst, 11),
)
			mstb := alPut(mst, 15, xalT18cModBor(curMod, alAt(mst, 1), alAt(mst, 2), alAt(mst, 15)))
			dh16 := xalFinishScanDecls(u2, c2, mstb)
			tr2 := xalFlushModRefs(mst)
			return []any{
				d2,
				ld2,
				reverse(to2),
				refs,
				alAt(mst, 4),
				alAt(mst, 5),
				alAt(mst, 3),
				dh16,
				u2,
				c2,
				tr2,
				alAt(mstb, 15),
			}
		} else {
			u2 := alAt(mst, 9)
			c2 := alAt(mst, 11)
			dh16 := xalFinishScanDecls(u2, c2, mst)
			return []any{
				defuns,
				ldefuns,
				reverse(topOrd),
				refs,
				alAt(mst, 4),
				alAt(mst, 5),
				alAt(mst, 3),
				dh16,
				u2,
				c2,
				alAt(mst, 12),
				alAt(mst, 15),
			}
		}
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
			return xalScanLoop(
				s,
				bytesSkipWs(s, alWrap((i + 1))),
				n,
				depth,
				tq,
				hst,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				refs,
				mst,
			)
		} else if (c == 59) {
			nl := bytesFindByte(s, alWrap((i + 1)), 10)
			ni := func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }()
			return xalScanLoop(s, ni, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst)
		} else if (c == 34) {
			return xalScanString(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth)
		} else if ((c == 39) || (c == 96) || (c == 44)) {
			return xalScanQuote(
				s,
				i,
				n,
				depth,
				hst,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				refs,
				mst,
				bdepth,
				c,
				inMod,
			)
		} else if ((c == 35) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 40)) {
			return xalScanVector(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth)
		} else if (c == 40) {
			return xalScanOpen(
				s,
				i,
				n,
				depth,
				tq,
				hst,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				refs,
				mst,
				bdepth,
			)
		} else if (c == 41) {
			return xalScanClose(
				s,
				i,
				n,
				depth,
				hst,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				refs,
				mst,
				bdepth,
				inMod,
				curMod,
			)
		} else {
			return xalScanAtom(
				s,
				i,
				n,
				depth,
				hst,
				hkind,
				hname,
				pc,
				defuns,
				ldefuns,
				topOrd,
				refs,
				mst,
				bdepth,
				inMod,
				c,
			)
		}
	}
}

// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
func xalSkipShebang(s string, n int64) int64 {
	if ((n >= 2) && (alAt(s, 0) == 35) && (alAt(s, 1) == 33)) {
		nl := bytesFindByte(s, 2, 10)
		if (nl < 0) {
			return n
		} else {
			return alWrap((nl + 1))
		}
	} else {
		return 0
	}
}

// Run the single-pass signature scanner over a source string to produce module/signature metadata.
func xalScanSigs(src string) []any {
	n := alLen(src)
	return xalScanLoop(
		src,
		xalSkipShebang(src, n),
		n,
		0,
		nil,
		0,
		0,
		"",
		0,
		map[any]any{},
		map[any]any{},
		nil,
		map[any]any{},
		[]any{
			"",
			map[any]any{},
			nil,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			0,
			0,
			map[any]any{},
			0,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			0,
			map[any]any{},
		},
	)
}

// Pack ordered (name . arity) public definitions into binary [u32 slen, name, u32 arity] records.
func xalPackTopOrdLoop(xs []XalStrintpair, acc XalStrlist) string {
	if (xs == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		p := alHead(xs)
		nm := alHead(p)
		ar := alTail(p)
		return xalPackTopOrdLoop(
			alTail(xs),
			alCons(bytesU32(ar), alCons(nm, alCons(bytesU32(alLen(nm)), acc))),
		)
	}
}

// Pack candidate external symbol references (excluding locally defined functions) for dependency resolution.
func xalPackExtCandsLoop(keys XalStrlist, defuns XalIntmap, ldefuns XalIntmap, modRaw XalStrset, topRefs XalStrset, acc XalStrlist) string {
	if (keys == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		k := alHead(keys)
		if (alHas(defuns, k) || alHas(ldefuns, k) || (alHas(modRaw, k) && (!(alHas(topRefs, k))))) {
			return xalPackExtCandsLoop(alTail(keys), defuns, ldefuns, modRaw, topRefs, acc)
		} else {
			return xalPackExtCandsLoop(
				alTail(keys),
				defuns,
				ldefuns,
				modRaw,
				topRefs,
				alCons(k, alCons(bytesU32(alLen(k)), acc)),
			)
		}
	}
}

// Pack referenced symbols pruned by local defuns/module-locals so XIF meta lookup still sees sibling type names.
func xalPackPrunedRefsLoop(keys XalStrlist, defuns XalIntmap, ldefuns XalIntmap, modRaw XalStrset, topRefs XalStrset, acc XalStrlist) string {
	if (keys == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		k := alHead(keys)
		if (alHas(defuns, k) || alHas(ldefuns, k) || (alHas(modRaw, k) && (!(alHas(topRefs, k))))) {
			return xalPackPrunedRefsLoop(
				alTail(keys),
				defuns,
				ldefuns,
				modRaw,
				topRefs,
				alCons(k, alCons(bytesU32(alLen(k)), acc)),
			)
		} else {
			return xalPackPrunedRefsLoop(alTail(keys), defuns, ldefuns, modRaw, topRefs, acc)
		}
	}
}

// Pack external module import names (excluding inline-defined modules) into binary records.
func xalPackImportsLoop(keys XalStrlist, selfMods XalStrset, acc XalStrlist) string {
	if (keys == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		k := alHead(keys)
		if alHas(selfMods, k) {
			return xalPackImportsLoop(alTail(keys), selfMods, acc)
		} else {
			return xalPackImportsLoop(alTail(keys), selfMods, alCons(k, alCons(bytesU32(alLen(k)), acc)))
		}
	}
}

// Compact cached signature summary vec (12 slots: top-ord, ext-cands, imports, decls-h16, uniq-bin, cap-bin, pruned-refs, bor-bin):
// 0:size 1:mtime 2:sig-entry-hash 3:has-std-parse 4:top-ord-bin 5:ext-cands-bin 6:imports-bin 7:decls-h16 8:uniq-bin 9:cap-bin 10:pruned-refs-bin
// 11:bor-bin (Wave-T18 exported `&` borrow masks)
// Scanner-semantics version mixed into XSG8 entry hashes and XPL2 plan keys; bump whenever xal-scan-sigs changes.
func xalSigScannerVer() string {
	return "xsg8-scan-v10"
}

// Mix the active signature scanner version with a source file's SHA-256 so scanner upgrades invalidate stale _sigs_v8.bin entries.
func xalSigEntryHash(srcHash16 string) string {
	return xalHash16Multi([]any{xalSigScannerVer(), srcHash16})
}

// Scan a source file inside a temporary arena and pack its 12-slot XSG8 cached signature summary vector.
func xalScanSummary(src string, sz any, mt any, hash16 string) []any {
	// with-arena
	sig := xalScanSigs(src)
	defuns := alAt(sig, 0)
	ldefuns := alAt(sig, 1)
	topOrd := alAt(sig, 2)
	refs := alAt(sig, 3)
	imports := alAt(sig, 4)
	selfMods := alAt(sig, 5)
	modRaw := alAt(sig, 6)
	dbin := alAt(sig, 7)
	ubin := xalPackU64Map(alAt(sig, 8))
	cbinCaps := xalPackU64Map(alAt(sig, 9))
	hasStd := (alHas(defuns, "xa-std-parse-lisp") || alHas(ldefuns, "xa-std-parse-lisp"))
	tbin := xalPackTopOrdLoop(topOrd, nil)
	refKeys := xalSortStrList(mapKeys(refs))
	cbin := xalPackExtCandsLoop(refKeys, defuns, ldefuns, modRaw, alAt(sig, 10), nil)
	pbin := xalPackPrunedRefsLoop(refKeys, defuns, ldefuns, modRaw, alAt(sig, 10), nil)
	ibin := xalPackImportsLoop(xalSortStrList(mapKeys(imports)), selfMods, nil)
	return []any{
		sz,
		mt,
		xalSigEntryHash(hash16),
		hasStd,
		tbin,
		cbin,
		ibin,
		dbin,
		ubin,
		cbinCaps,
		pbin,
		xalPackU64Map(alAt(sig, 11)),
	}
}

// Binary Sig Cache (_sigs_v8.bin, magic "XSG8": zero-decode-loop O(1) entry slicing!)
// Serialize sorted signature cache map entries into the XSG8 binary blob.
func xalEncSigEntries(keys XalStrlist, cmap XalVecmap, acc XalStrlist) string {
	if (keys == nil) {
		return bytesConcat(reverse(acc))
	} else {
		p := alHead(keys)
		ent := alGet(cmap, p)
		sz := alAt(ent, 0)
		mt := alAt(ent, 1)
		h16 := alAt(ent, 2)
		hstd := func() any { if alTruthy(alAt(ent, 3)) { return 1 }; return 0 }()
		tbin := alAt(ent, 4)
		cbin := alAt(ent, 5)
		ibin := alAt(ent, 6)
		dbin := alAt(ent, 7)
		ubin := alAt(ent, 8)
		cpbin := alAt(ent, 9)
		pbin := alAt(ent, 10)
		bbin := xalT18cSumBor(ent)
		a1 := alCons(p, alCons(bytesU32(alLen(p)), acc))
		__th_1 := alCons(bytesU32(hstd), alCons(h16, alCons(bytesU64(mt), alCons(bytesU64(sz), a1))))
		__th_2 := alCons(bytesU32(alLen(tbin)), __th_1)
		__th_3 := alCons(tbin, __th_2)
		__th_4 := alCons(bytesU32(alLen(cbin)), __th_3)
		__th_5 := alCons(cbin, __th_4)
		__th_6 := alCons(bytesU32(alLen(ibin)), __th_5)
		__th_7 := alCons(ibin, __th_6)
		__th_8 := alCons(bytesU32(alLen(dbin)), __th_7)
		__th_9 := alCons(dbin, __th_8)
		__th_10 := alCons(bytesU32(alLen(ubin)), __th_9)
		__th_11 := alCons(ubin, __th_10)
		__th_12 := alCons(bytesU32(alLen(cpbin)), __th_11)
		__th_13 := alCons(cpbin, __th_12)
		__th_14 := alCons(bytesU32(alLen(pbin)), __th_13)
		__th_15 := alCons(pbin, __th_14)
		__th_16 := alCons(bytesU32(alLen(bbin)), __th_15)
		__th_17 := alCons(bbin, __th_16)
		return xalEncSigEntries(alTail(keys), cmap, __th_17)
	}
}

// Atomically write and HMAC-sign the _sigs_v8.bin (XSG8) signature cache file.
// !caps: (!io !fs)
func xalSaveSigCache(key string, cachePath string, cmap XalVecmap) bool {
	keys := xalSortStrList(mapKeys(cmap))
	hdr := []any{bytesU32(xalListLen(keys)), "XSG8"}
	blob := xalEncSigEntries(keys, cmap, hdr)
	return xalAtomicWriteAuth(key, blob, cachePath, 420, "sigs")
}

// Decode XSG8 binary signature cache entries into a path->summary-vector map with strict bounds checking.
func xalDecSigEntries(buf string, pos int64, n int64, rem int64, cmap XalUniqvecmap) XalUniqvecmap {
	if (rem <= 0) {
		if (pos == n) {
			return cmap
		} else {
			panic("Trailing bytes in XSG8 sig cache")
		}
	} else if (pos >= n) {
		panic("Truncated XSG8 sig cache")
	} else {
		p, p1 := xalReadStrAt(buf, pos)
		sz := xalReadU64At(buf, p1)
		mt := xalReadU64At(buf, alWrap((p1 + 8)))
		h16 := xalReadSliceAt(buf, alWrap((p1 + 16)), 64, "XSG8 hash16")
		hstd := (!(xalReadU32At(buf, alWrap((p1 + 80))) == 0))
		tl := xalReadU32At(buf, alWrap((p1 + 84)))
		t0 := alWrap((p1 + 88))
		tbin := xalReadSliceAt(buf, t0, tl, "XSG8 top-ord")
		t1 := alWrap((t0 + tl))
		cl := xalReadU32At(buf, t1)
		c0 := alWrap((t1 + 4))
		cbin := xalReadSliceAt(buf, c0, cl, "XSG8 ext-cands")
		c1 := alWrap((c0 + cl))
		il := xalReadU32At(buf, c1)
		i0 := alWrap((c1 + 4))
		ibin := xalReadSliceAt(buf, i0, il, "XSG8 imports")
		i1 := alWrap((i0 + il))
		dl := xalReadU32At(buf, i1)
		d0 := alWrap((i1 + 4))
		dbin := xalReadSliceAt(buf, d0, dl, "XSG8 decls")
		d1 := alWrap((d0 + dl))
		ul := xalReadU32At(buf, d1)
		u0 := alWrap((d1 + 4))
		ubin := xalReadSliceAt(buf, u0, ul, "XSG8 uniqs")
		u1 := alWrap((u0 + ul))
		cpl := xalReadU32At(buf, u1)
		cp0 := alWrap((u1 + 4))
		cpbin := xalReadSliceAt(buf, cp0, cpl, "XSG8 caps")
		cp1 := alWrap((cp0 + cpl))
		pl := xalReadU32At(buf, cp1)
		p0 := alWrap((cp1 + 4))
		pbin := xalReadSliceAt(buf, p0, pl, "XSG8 pruned-refs")
		p2 := alWrap((p0 + pl))
		bl := xalReadU32At(buf, p2)
		b0 := alWrap((p2 + 4))
		bbin := xalReadSliceAt(buf, b0, bl, "XSG8 borrows")
		b1 := alWrap((b0 + bl))
		return xalDecSigEntries(
			buf,
			b1,
			n,
			alWrap((rem - 1)),
			alPut(cmap, p, []any{sz, mt, h16, hstd, tbin, cbin, ibin, dbin, ubin, cpbin, pbin, bbin}),
		)
	}
}

// Authenticate via HMAC-SHA256 and decode the XSG8 signature cache, returning an empty map on miss.
// !caps: (!fs-ro !try)
func xalLoadSigCache(key string, cachePath string) XalVecmap {
	buf := xalReadAuthentic(key, cachePath)
	if (buf == nil) {
		return map[any]any{}
	} else if (alLen(buf) < 8) {
		panic("Truncated XSG8 sig cache header")
	} else if (!(alTruthy(stringEqAt(buf, 0, "XSG8")))) {
		panic("Invalid XSG8 sig cache header")
	} else {
		cnt := xalReadU32At(buf, 4)
		if ((cnt < 0) || (cnt > 1000000)) {
			panic("Invalid XSG8 sig cache entry count")
		} else {
			r := xaTry(
				func() any {
					return xalDecSigEntries(buf, 8, alLen(buf), cnt, map[any]any{})
				},
			)
			if alEq(alAt(r, 0), alSym("ok")) {
				return alAt(r, 1)
			} else {
				return map[any]any{}
			}
		}
	}
}

// Format externs alist
// Format extern signature alist entries (arity plus optional uniqueness and capability masks) as safely quoted S-expression strings.
func xalFmtExternItems(xs []XalStranypair, acc XalStrlist) XalStrlist {
	if (xs == nil) {
		return reverse(acc)
	} else {
		e := alHead(xs)
		nm := formatSexp(alHead(e))
		v := alTail(e)
		item := func() any {
			if pairp(v) {
				ar := alHead(v)
				rest := alTail(v)
				if (pairp(rest) && pairp(alTail(rest))) {
					return bytesConcat(
						[]any{
							"(",
							nm,
							" ",
							alStr(ar),
							" ",
							alStr(alHead(rest)),
							" ",
							alStr(alHead(alTail(rest))),
							" . ",
							alStr(alTail(alTail(rest))),
							")",
						},
					)
				} else if pairp(rest) {
					return bytesConcat([]any{"(", nm, " ", alStr(ar), " ", alStr(alHead(rest)), " . ", alStr(alTail(rest)), ")"})
				} else {
					return bytesConcat([]any{"(", nm, " ", alStr(ar), " . ", alStr(rest), ")"})
				}
			} else {
				return bytesConcat([]any{"(", nm, " . ", alStr(v), ")"})
			}
		}()
		return xalFmtExternItems(alTail(xs), alCons(item, acc))
	}
}

// Render the externs signature list written to temporary compiler externs files.
func xalFormatExterns(externs []XalStranypair) string {
	if (externs == nil) {
		return "()\n"
	} else {
		return bytesConcat([]any{"(", stringJoin(xalFmtExternItems(externs, nil), " "), ")\n"})
	}
}

// Parse non-comment manifest lines, resolving each entry relative to CWD or the manifest directory.
// !caps: (!fs-ro !try)
func xalReadManifestLoop(text string, pos int64, n int64, manDir string, acc XalStrlist) (any, any) {
	if (pos >= n) {
		return reverse(acc), nil
	} else {
		nl := bytesFindByte(text, pos, 10)
		rawEnd := func() any { if (nl < 0) { return n }; return nl }()
		nxt := func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }()
		l0 := xalSkipWsL(text, pos, rawEnd)
		l1 := xalTrimWsR(text, l0, rawEnd)
		if ((l0 >= l1) || (alAt(text, l0) == 35)) {
			return xalReadManifestLoop(text, nxt, n, manDir, acc)
		} else {
			line := alSub(text, l0, l1)
			if alTruthy(xalRegStatP(xalStatQuiet(line))) {
				return xalReadManifestLoop(text, nxt, n, manDir, alCons(line, acc))
			} else {
				rel := xalPathJoin(manDir, line)
				if alTruthy(xalRegStatP(xalStatQuiet(rel))) {
					return xalReadManifestLoop(text, nxt, n, manDir, alCons(rel, acc))
				} else {
					return nil, alCat("Manifest entry not found or not a regular file: ", line)
				}
			}
		}
	}
}

// Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
// `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
// their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
// The linker gives each file its own scope for `def-`/`defun-local` helpers (a private helper may shadow a public name of
// another file inside its own unit), so only two PUBLIC definitions of one name in different files are an error here
// (the whole-program CLI path rejects private collisions too, since it has one flat scope).
// Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil otherwise.
func xalDupDefName(f any) any {
	if (pairp(f) &&
		pairp(alTail(f)) &&
		symbolp(alHead(f)) &&
		(alEqual(alStr(alHead(f)), "def") ||
			alEqual(alStr(alHead(f)), "defun") ||
			alEqual(alStr(alHead(f)), "def-") ||
			alEqual(alStr(alHead(f)), "defun-local"))) {
		hdr := nth(1, f)
		nm := func() any {
			if symbolp(hdr) {
				return hdr
			} else if (pairp(hdr) && symbolp(alHead(hdr))) {
				return alHead(hdr)
			} else {
				return nil
			}
		}()
		if alTruthy(nm) {
			return alCons(alStr(nm), (alEqual(alStr(alHead(f)), "def") || alEqual(alStr(alHead(f)), "defun")))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Parse and check a list of manifest source files for cross-file duplicate definitions.
// !caps: (!fs-ro !try)
func xalDupScanFiles(paths XalStrlist, seen map[string]struct{ Head string; Tail any }, strict bool) any {
	if (paths == nil) {
		return nil
	} else {
		src := xalReadInput(alHead(paths))
		if (src == nil) {
			return alCat("Cannot read source during duplicate check: ", alHead(paths))
		} else {
			pr := xalDupParse(src)
			r := func() any { if alTruthy(alHead(pr)) { return xalDupMergeOne(xalDupExtractDefs(alTail(pr), nil), alHead(paths), seen, strict) }; return seen }()
			if stringp(r) {
				return r
			} else {
				return xalDupScanFiles(alTail(paths), r, strict)
			}
		}
	}
}

// Parse Alien source via pure try-parse-lisp for duplicate-definition checking, returning (nil . nil) on parse error.
func xalDupParse(src string) struct{ Head bool; Tail []any } {
	r := tryParseLisp(src)
	if alEq(alAt(r, 0), alSym("ok")) {
		return struct{ Head bool; Tail []any }{Head: true, Tail: alAt(r, 1)}
	} else {
		return struct{ Head bool; Tail []any }{Head: nil, Tail: nil}
	}
}

// Extract `(name . is-pub)` top-level definition entries from parsed forms in source order.
func xalDupExtractDefs(forms any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		d := xalDupDefName(alHead(forms))
		return xalDupExtractDefs(
			alTail(forms),
			func() any { if alTruthy(d) { return alCons(d, acc) }; return acc }(),
		)
	}
}

// Skip a double-quoted string returning the index after its closing quote, or -1 if unterminated.
func xalDupSkipStr(s any, i any, n any) any {
	if (i >= n) {
		return -1
	} else {
		c := alAt(s, i)
		if (c == 34) {
			return alWrap((i + 1))
		} else if (c == 92) {
			if (alWrap((i + 1)) >= n) {
				return -1
			} else {
				return xalDupSkipStr(s, alWrap((i + 2)), n)
			}
		} else {
			return xalDupSkipStr(s, alWrap((i + 1)), n)
		}
	}
}

// Skip a '|...|' escaped symbol returning the index after its closing bar, or -1 if unterminated.
func xalDupSkipBar(s any, i any, n any) any {
	if (i >= n) {
		return -1
	} else {
		c := alAt(s, i)
		if (c == 124) {
			return alWrap((i + 1))
		} else if (c == 92) {
			if (alWrap((i + 1)) >= n) {
				return -1
			} else {
				return xalDupSkipBar(s, alWrap((i + 2)), n)
			}
		} else {
			return xalDupSkipBar(s, alWrap((i + 1)), n)
		}
	}
}

// Fast zero-AST depth-0 scanner extracting top-level `(def|defun|def-|defun-local name ...)` entries,
// returning `(t . defs)` or `(nil . nil)` when rare escapes, `#(`, dotted pairs, dangling quotes, or syntax require full `parse-lisp` fallback.
func xalDupFastLoop(s any, i any, n any, depth any, st any, isPub any, qp any, acc any) any {
	if (i >= n) {
		if ((depth == 0) && (!alTruthy(qp))) {
			return alCons(true, reverse(acc))
		} else {
			return alCons(nil, nil)
		}
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
			return xalDupFastLoop(s, bytesSkipWs(s, alWrap((i + 1))), n, depth, st, isPub, qp, acc)
		} else if (c < 32) {
			return alCons(nil, nil)
		} else if (c == 59) {
			nl := bytesFindByte(s, alWrap((i + 1)), 10)
			return xalDupFastLoop(
				s,
				func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }(),
				n,
				depth,
				st,
				isPub,
				qp,
				acc,
			)
		} else if (c == 34) {
			ni := xalDupSkipStr(s, alWrap((i + 1)), n)
			if (ni < 0) {
				return alCons(nil, nil)
			} else {
				return xalDupFastLoop(
					s,
					ni,
					n,
					depth,
					func() any { if ((st == 1) || (st == 2)) { return 0 }; return st }(),
					func() any { if ((st == 1) || (st == 2)) { return nil }; return isPub }(),
					nil,
					acc,
				)
			}
		} else if (c == 124) {
			if ((st == 1) || (st == 2)) {
				return alCons(nil, nil)
			} else {
				ni := xalDupSkipBar(s, alWrap((i + 1)), n)
				if (ni < 0) {
					return alCons(nil, nil)
				} else {
					return xalDupFastLoop(s, ni, n, depth, st, isPub, nil, acc)
				}
			}
		} else if ((c == 39) || (c == 96)) {
			if ((st == 1) || (st == 2) || (depth == 0)) {
				return alCons(nil, nil)
			} else {
				return xalDupFastLoop(s, alWrap((i + 1)), n, depth, st, isPub, true, acc)
			}
		} else if (c == 44) {
			if ((st == 1) || (st == 2) || (depth == 0)) {
				return alCons(nil, nil)
			} else {
				ni := func() any { if ((alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 64)) { return alWrap((i + 2)) }; return alWrap((i + 1)) }()
				return xalDupFastLoop(s, ni, n, depth, st, isPub, true, acc)
			}
		} else if ((c == 35) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 40)) {
			return alCons(nil, nil)
		} else if (c == 40) {
			if (depth == 0) {
				return xalDupFastLoop(s, alWrap((i + 1)), n, 1, 1, nil, nil, acc)
			} else if (st == 2) {
				return alCons(nil, nil)
			} else {
				return xalDupFastLoop(s, alWrap((i + 1)), n, alWrap((depth + 1)), 0, nil, nil, acc)
			}
		} else if (c == 41) {
			if ((depth <= 0) || alTruthy(qp)) {
				return alCons(nil, nil)
			} else {
				return xalDupFastLoop(s, alWrap((i + 1)), n, alWrap((depth - 1)), 0, nil, nil, acc)
			}
		} else {
			e := bytesScanAtom(s, alWrap((i + 1)))
			if ((alWrap((e - i)) == 1) && (c == 46)) {
				return alCons(nil, nil)
			} else if (st == 1) {
				tok := stringDowncase(alSub(s, i, e))
				if (alEqual(tok, "def") || alEqual(tok, "defun")) {
					return xalDupFastLoop(s, e, n, depth, 2, true, nil, acc)
				} else if (alEqual(tok, "def-") || alEqual(tok, "defun-local")) {
					return xalDupFastLoop(s, e, n, depth, 2, nil, nil, acc)
				} else {
					return xalDupFastLoop(s, e, n, depth, 0, nil, nil, acc)
				}
			} else if (st == 2) {
				nm := stringDowncase(alSub(s, i, e))
				if ((alLen(nm) == 0) ||
					(c == 35) ||
					alEqual(nm, ".") ||
					alEqual(nm, "nil") ||
					((c >= 48) && (c <= 57)) ||
					(((c == 45) || (c == 43)) &&
						(alLen(nm) > 1) &&
						((alAt(s, alWrap((i + 1))) == 46) ||
							((alAt(s, alWrap((i + 1))) >= 48) && (alAt(s, alWrap((i + 1))) <= 57))))) {
					return alCons(nil, nil)
				} else {
					return xalDupFastLoop(s, e, n, depth, 0, nil, nil, alCons(alCons(nm, isPub), acc))
				}
			} else {
				return xalDupFastLoop(s, e, n, depth, 0, nil, nil, acc)
			}
		}
	}
}

// Extract top-level def entries using the zero-AST fast scanner, falling back to full `parse-lisp` on rare syntax.
// !caps: !try
func xalDupDefsForSrc(src any) any {
	n := alLen(src)
	start := xalSkipShebang(src, n)
	fr := xalDupFastLoop(src, start, n, 0, 0, nil, nil, nil)
	if alTruthy(alHead(fr)) {
		return alTail(fr)
	} else {
		pr := xalDupParse(src)
		if alTruthy(alHead(pr)) {
			return xalDupExtractDefs(alTail(pr), nil)
		} else {
			return nil
		}
	}
}

// Actor worker scanning manifest source files in parallel to extract top-level definition lists (catching I/O errors cleanly).
// !caps: (!fs-ro !actors !try)
func xalDupWorkerLoop(parent any) any {
	cont := func() any {
		__xar_msg := alRecv() // recv-match
		if (__xar_msg == nil) {
			return nil
		}
		job := __xar_msg
		_ = job
		src := xalReadInput(alTail(job))
		if (src == nil) {
			send(parent, []any{alSym("err"), self(), alHead(job), alCat("Cannot read ", alTail(job))})
		} else {
			send(parent, []any{alSym("ok"), self(), alHead(job), xalDupDefsForSrc(src)})
		}
		return true
	}()
	if alTruthy(cont) {
		return xalDupWorkerLoop(parent)
	} else {
		return nil
	}
}

// Spawn n actor workers for parallel duplicate-definition parsing.
// !caps: (!fs-ro !actors !try)
func xalSpawnDupWorkers(parent any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xalSpawnDupWorkers(parent, alWrap((n - 1)), alCons(spawn(xalDupWorkerLoop, []any{parent}), acc))
	}
}

// Coordinator loop feeding indexed file paths to duplicate-scan workers, draining cleanly on worker errors.
// !caps: !actors
func xalDupPoolLoop(remJobs any, pending any, resMap any, firstErr any) (any, any) {
	if (pending <= 0) {
		return resMap, firstErr
	} else {
		msg := func() any {
			__xar_msg := alRecv() // recv-match
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 4) && (alAt(__xar_msg, 0) == alSym("ok")) && true && true && true) {
				wpid := alAt(__xar_msg, 1)
				_ = wpid
				idx := alAt(__xar_msg, 2)
				_ = idx
				defs := alAt(__xar_msg, 3)
				_ = defs
				return []any{alSym("ok"), wpid, idx, defs}
			}
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 4) && (alAt(__xar_msg, 0) == alSym("err")) && true && true && true) {
				wpid := alAt(__xar_msg, 1)
				_ = wpid
				idx := alAt(__xar_msg, 2)
				_ = idx
				err := alAt(__xar_msg, 3)
				_ = err
				return []any{alSym("err"), wpid, idx, err}
			}
			return nil
		}()
		tag := alAt(msg, 0)
		wpid := alAt(msg, 1)
		idx := alAt(msg, 2)
		val := alAt(msg, 3)
		nerr := func() any { if ((firstErr == nil) && alEq(tag, alSym("err"))) { return func() any { if stringp(val) { return val }; return formatSexp(val) }() }; return firstErr }()
		nmap := func() any { if alEq(tag, alSym("ok")) { return alPut(resMap, idx, val) }; return resMap }()
		if ((remJobs == nil) || (!(nerr == nil))) {
			send(wpid, nil)
			return xalDupPoolLoop(nil, alWrap((pending - 1)), nmap, nerr)
		} else {
			send(wpid, alHead(remJobs))
			return xalDupPoolLoop(alTail(remJobs), pending, nmap, nerr)
		}
	}
}

// Merge one file's extracted `(name . is-pub)` list into `seen`, returning an error string on collision. A source
// definition taking the `__xat_` namespace the trait lowering owns is refused outright: it would stand in for an
// impl helper or specialization another unit links against.
func xalDupMergeOne(defs any, path any, seen any, strict any) any {
	if (defs == nil) {
		return seen
	} else {
		d := alHead(defs)
		nm := alHead(d)
		prev := alGet(seen, nm)
		pubPath := func() any { if alTruthy(prev) { return alTail(prev) }; return nil }()
		if (stringFind(stringDowncase(nm), "__xat_", 0) >= 0) {
			return alCat("Link error: forbidden internal compiler name ", stringDowncase(nm), " in ", path, ": the __xat_ prefix is reserved for trait lowering")
		} else if (alTruthy(strict) && alTruthy(prev) && (!(alEqual(alHead(prev), path)))) {
			return alCat("Duplicate definition of ", nm, " (in ", alHead(prev), " and ", path, ")")
		} else if (alTruthy(alTail(d)) && alTruthy(pubPath) && (!(alEqual(pubPath, path)))) {
			return alCat("Duplicate definition of ", nm, " (in ", pubPath, " and ", path, ")")
		} else {
			return xalDupMergeOne(
				alTail(defs),
				path,
				alPut(seen, nm, alCons(func() any { if alTruthy(prev) { return alHead(prev) }; return path }(), func() any { if alTruthy(alTail(d)) { return alOr(pubPath, func() any { return path }) }; return pubPath }())),
				strict,
			)
		}
	}
}

// Merge per-file extracted definition lists in deterministic manifest order to detect cross-file duplicates.
func xalDupMergeAll(paths any, idx any, resMap any, seen any, strict any) any {
	if (paths == nil) {
		return nil
	} else {
		r := xalDupMergeOne(alGet(resMap, idx), alHead(paths), seen, strict)
		if stringp(r) {
			return r
		} else {
			return xalDupMergeAll(alTail(paths), alWrap((idx + 1)), resMap, r, strict)
		}
	}
}

// Check manifest source files for cross-file duplicate public definitions, reusing preloaded src-map and avoiding actor overhead on small manifests.
// !caps: (!fs-ro !try)
func xalDupScanSrcsSeq(paths any, idx any, srcMap any, seen any, strict any) any {
	if (paths == nil) {
		return nil
	} else {
		p := alHead(paths)
		cached := func() any { if alTruthy(srcMap) { return alGet(srcMap, idx) }; return nil }()
		src := alOr(cached, func() any { return xalReadInput(p) })
		if (src == nil) {
			return alCat("Cannot read source during duplicate check: ", p)
		} else {
			r := xalDupMergeOne(xalDupDefsForSrc(src), p, seen, strict)
			if stringp(r) {
				return r
			} else {
				return xalDupScanSrcsSeq(alTail(paths), alWrap((idx + 1)), srcMap, r, strict)
			}
		}
	}
}

// Check manifest source files for cross-file duplicate public definitions, fast-pathing in-memory src-map sequentially.
// !caps: (!fs-ro !actors !try)
func xalManifestDupErrWithSrcs(paths any, workers any, srcMap any) any {
	if ((!(srcMap == nil)) || (workers <= 1) || (paths == nil) || (alTail(paths) == nil)) {
		return xalDupScanSrcsSeq(paths, 0, srcMap, map[any]any{}, nil)
	} else {
		return xalManifestDupErrPar(paths, workers)
	}
}

// Check manifest source files for cross-file duplicate public definitions in parallel when workers > 1.
// !caps: (!fs-ro !actors !try)
func xalManifestDupErrPar(paths any, workers any) any {
	if ((workers <= 1) || (paths == nil) || (alTail(paths) == nil)) {
		return xalDupScanFiles(paths, map[any]any{}, nil)
	} else {
		jobs := xalMkIdxPathJobs(paths, 0, nil)
		nw := xalMin2(workers, xalListLen(jobs))
		pids := xalSpawnDupWorkers(self(), nw, nil)
		rem, pend := xalDispatchInit(pids, jobs, 0)
		resMap, werr := xalDupPoolLoop(rem, pend, map[any]any{}, nil)
		if (!(werr == nil)) {
			return alCat("Cannot read source during duplicate check: ", werr)
		} else {
			return xalDupMergeAll(paths, 0, resMap, map[any]any{}, nil)
		}
	}
}

// Read and resolve all source file paths from a regular Alien manifest file.
// !caps: (!fs-ro !try)
func xalReadManifest(manifestPath string) (any, any) {
	text := xalReadRegular(manifestPath)
	if (text == nil) {
		return nil, alCat("Manifest file not found or unreadable: ", manifestPath)
	} else {
		return xalReadManifestLoop(text, 0, alLen(text), xalPathDirname(manifestPath), nil)
	}
}

// Construct the 64-byte ELF64 ET_EXEC header for x86-64 (EM_X86_64) or AArch64 (EM_AARCH64).
func xalPackEhdrArch(entryVa int64, isA64 bool) string {
	return bytesConcat(
		[]any{
			bytesByte(127),
			"ELF",
			bytesByte(2),
			bytesByte(1),
			bytesByte(1),
			bytesByte(0),
			bytesU64(0),
			bytesU32(func() any { if alTruthy(isA64) { return 11993090 }; return 4063234 }()),
			bytesU32(1),
			bytesU64(entryVa),
			bytesU64(64),
			bytesU64(0),
			bytesU32(0),
			bytesU32(3670080),
			bytesU32(2),
			bytesU32(0),
		},
	)
}

// Construct a 56-byte PT_LOAD ELF64 program header with explicit alignment (4 KiB x86-64, 64 KiB AArch64).
func xalPackPhdrAlign(flags int64, off int64, vaddr int64, filesz int64, memsz int64, palign int64) string {
	return bytesConcat(
		[]any{
			bytesU32(1),
			bytesU32(flags),
			bytesU64(off),
			bytesU64(vaddr),
			bytesU64(vaddr),
			bytesU64(filesz),
			bytesU64(memsz),
			bytesU64(palign),
		},
	)
}

// Register packed definitions into the symbol map, preserving wire order and offset diagnostics; a COMDAT template
// instance keeps its first definition (`xal-check-dup-syms` already verified every duplicate agrees).
func xalRegDefsLoop(defsBin string, pos int64, n int64, baseVa int64, secLen int64, objId string, kind string, symVa XalIntmap) []any {
	if (pos >= n) {
		return []any{symVa, nil}
	} else if (alWrap((pos + 8)) > n) {
		panic("Truncated or malformed binary u32")
	} else {
		defOff := bytesU32At(defsBin, pos)
		slen := bytesU32At(defsBin, alWrap((pos + 4)))
		s0 := alWrap((pos + 8))
		s1 := alWrap((s0 + slen))
		if ((s1 > n) || (slen > 268435456)) {
			panic("Truncated or malformed binary def sym")
		} else {
			sym := alSub(defsBin, s0, s1)
			if (defOff > secLen) {
				return []any{
					nil,
					bytesConcat([]any{"Object ", objId, ": ", kind, " ", sym, " offset ", alStr(defOff), " out of range"}),
				}
			} else {
				return xalRegDefsLoop(
					defsBin,
					s1,
					n,
					baseVa,
					secLen,
					objId,
					kind,
					func() any { if (alTruthy(xalComdatSymP(sym)) && alHas(symVa, sym)) { return symVa }; return alPut(symVa, sym, alWrap((baseVa + defOff))) }(),
				)
			}
		}
	}
}

// Register a section's packed global definitions into the global symbol-to-VA map.
func xalRegDefs(defsBin string, baseVa int64, secLen int64, meta []any, symVa XalIntmap) (any, any) {
	r := xalRegDefsLoop(defsBin, 0, alLen(defsBin), baseVa, secLen, alAt(meta, 0), alAt(meta, 1), symVa)
	return alAt(r, 0), alAt(r, 1)
}

// Index objects as (idx . obj)
func xalIdxList[A any](xs []A, idx int64, acc []struct{ Head int64; Tail A }) []struct{ Head int64; Tail A } {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xalIdxList(alTail(xs), alWrap((idx + 1)), alCons(alCons(idx, alHead(xs)), acc))
	}
}

// Detect and validate homogeneous target architecture across input objects
func xalDetectArchLoop(objs XalVeclist, seenX64 bool, seenA64 bool) (any, any) {
	if (objs == nil) {
		if (alTruthy(seenX64) && alTruthy(seenA64)) {
			return nil, "Cannot link mixed x86-64 and aarch64 objects"
		} else {
			return seenA64, nil
		}
	} else {
		obj := alHead(objs)
		a64 := alVecGetOr(obj, 22, nil)
		nx64 := alOr(seenX64, func() any { return (!alTruthy(a64)) })
		na64 := alOr(seenA64, func() any { return a64 })
		if (alTruthy(nx64) && alTruthy(na64)) {
			return nil, "Cannot link mixed x86-64 and aarch64 objects"
		} else {
			return xalDetectArchLoop(alTail(objs), nx64, na64)
		}
	}
}

// Verify all input XaoObjects share one target architecture (x86-64 or aarch64), rejecting mixed links.
func xalDetectArch(objs XalVeclist) any {
	return xalDetectArchLoop(objs, nil, nil)
}

// Collect matching `xa_top_<suffix>` symbols present in `sym-va` for each `xa_init_<suffix>` entry in object order.
func xalCollectTopSyms(initSyms any, symVa any, acc any) any {
	if (initSyms == nil) {
		return reverse(acc)
	} else {
		isym := alHead(initSyms)
		n := alLen(isym)
		if ((n >= 8) && alTruthy(stringEqAt(isym, 0, "xa_init_"))) {
			tsym := alCat("xa_top_", alSub(isym, 8, n))
			return xalCollectTopSyms(
				alTail(initSyms),
				symVa,
				func() any { if alTruthy(alGet(symVa, tsym)) { return alCons(tsym, acc) }; return acc }(),
			)
		} else {
			return xalCollectTopSyms(alTail(initSyms), symVa, acc)
		}
	}
}

// Pass 1a: Lay out .text & register global text_defs, recording per-idx text-off
func xalP1Text(iobjs []XalIdxobjpair, curOff int64, symVa XalIntmap, toffsMap XalIdxintmap, initSymsRev XalStrlist, rtRev []XalIdxobjpair, nonrtRev []XalIdxobjpair, isA64 bool, venCounts any) []any {
	if (iobjs == nil) {
		pad := xalAlignPad(curOff, func() any { if alTruthy(isA64) { return 32 }; return 64 }())
		initOff := alWrap((curOff + pad))
		baseInitSyms := reverse(initSymsRev)
		topSyms := xalCollectTopSyms(baseInitSyms, symVa, nil)
		initSyms := func() any {
			if (topSyms == nil) {
				return baseInitSyms
			} else if alTruthy(alGet(symVa, "rt_freeze_const_globals")) {
				return append(baseInitSyms, alCons("rt_freeze_const_globals", topSyms))
			} else {
				return append(baseInitSyms, topSyms)
			}
		}()
		nInit := xalListLen(initSyms)
		symVa2 := alPut(symVa, "xa_init_program", alWrap((4194304 + initOff)))
		initEnd := func() any { if alTruthy(isA64) { return alWrap((initOff + alWrap((28 + alWrap((nInit * 4)))))) }; return alWrap((initOff + alWrap((10 + alWrap((nInit * 5)))))) }()
		nInitVen := func() any { if (alTruthy(isA64) && alTruthy(venCounts)) { return alMapGetOr(venCounts, -1, 0) }; return 0 }()
		codeend := alWrap((initEnd + alWrap((nInitVen * 16))))
		if (alTruthy(isA64) && (alWrap((codeend - initOff)) > 134217724)) {
			return []any{
				nil,
				nil,
				0,
				0,
				nil,
				nil,
				nil,
				"xa_init_program: AArch64 .text + veneers exceeds 134217724 bytes",
				0,
			}
		} else {
			return []any{
				toffsMap,
				initSyms,
				initOff,
				initEnd,
				symVa2,
				reverse(rtRev),
				reverse(nonrtRev),
				nil,
				codeend,
			}
		}
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		objId := alAt(obj, 0)
		initSym := alAt(obj, 1)
		isRt := alAt(obj, 2)
		tlen := alLen(alAt(obj, 3))
		tdefs := alAt(obj, 7)
		nVen := func() any { if (alTruthy(isA64) && alTruthy(venCounts)) { return alMapGetOr(venCounts, idx, 0) }; return 0 }()
		vbytes := alWrap((nVen * 16))
		if (alTruthy(isA64) && (!((tlen & 3) == 0))) {
			return []any{
				nil,
				nil,
				0,
				0,
				nil,
				nil,
				nil,
				alCat("Object ", objId, ": malformed AArch64 .text length (not a multiple of 4)"),
				0,
			}
		} else if (alTruthy(isA64) && (alWrap((tlen + vbytes)) > 134217724)) {
			return []any{
				nil,
				nil,
				0,
				0,
				nil,
				nil,
				nil,
				alCat("Object ", objId, ": AArch64 .text + veneers exceeds 134217724 bytes"),
				0,
			}
		} else {
			pad := xalAlignPad(curOff, func() any { if alTruthy(isA64) { return 32 }; return 64 }())
			objOff := alWrap((curOff + pad))
			symVa2, err := xalRegDefs(tdefs, alWrap((4194304 + objOff)), tlen, []any{objId, "TEXT_DEF"}, symVa)
			if alTruthy(err) {
				return []any{nil, nil, 0, 0, nil, nil, nil, err, 0}
			} else {
				nInits := func() any {
					if (alTruthy(initSym) &&
						(!(alEqual(initSym, ""))) &&
						(!(alEqual(initSym, "NONE"))) &&
						(!(alEqual(initSym, "_start")))) {
						return alCons(initSym, initSymsRev)
					} else {
						return initSymsRev
					}
				}()
				nRt := func() any { if alTruthy(isRt) { return alCons(pair, rtRev) }; return rtRev }()
				nNrt := func() any { if alTruthy(isRt) { return nonrtRev }; return alCons(pair, nonrtRev) }()
				return xalP1Text(
					alTail(iobjs),
					alWrap((objOff + alWrap((tlen + vbytes)))),
					symVa2,
					alPut(toffsMap, idx, objOff),
					nInits,
					nRt,
					nNrt,
					isA64,
					venCounts,
				)
			}
		}
	}
}

// Start Pass 1a .text layout after the 176-byte ELF64 header and two program headers (first object aligns up to 192 = 0x4000c0).
func xalP1TextStart(iobjs []XalIdxobjpair, isA64 bool, venCounts any) []any {
	return xalP1Text(iobjs, 176, map[any]any{}, map[any]any{}, nil, nil, nil, isA64, venCounts)
}

// AArch64 per-object x16 veneer island planner (deduplicated by target VA per object)
// Reserve a 16-byte deduplicated x16 branch veneer slot when an AArch64 branch target exceeds threshold distance.
func xalA64AddVeneer(tva int64, vmap XalIdxintmap, vlistRev XalIntlist, nextVoff int64) (any, any, any) {
	if alTruthy(alGet(vmap, tva)) {
		return vmap, vlistRev, nextVoff
	} else {
		vva := alWrap((4194304 + nextVoff))
		return alPut(vmap, tva, vva), alCons(tva, vlistRev), alWrap((nextVoff + 16))
	}
}

// Test the inclusive veneer threshold in either direction without taking an absolute value.
func xalA64OutsideThresh(delta int64, thresh int64) bool {
	return ((delta >= thresh) || (delta <= alWrap((0 - thresh))))
}

// Pack the current text addresses for an object's external symbols. Zero means unresolved at layout time.
func xalA64TextVasLoop(bin string, pos int64, n int64, symVa XalIntmap, chunks XalStrlist) string {
	if (pos >= n) {
		return bytesConcat(reverse(chunks))
	} else {
		sym, next := xalReadStrAt(bin, pos)
		va := alGet(symVa, sym)
		return xalA64TextVasLoop(
			bin,
			next,
			n,
			symVa,
			alCons(bytesU64(alOr(va, func() any { return 0 })), chunks),
		)
	}
}

// Plan out-of-range CALL26/JUMP26 veneer slots using one packed text-address lookup per branch.
func xalA64ScanObjRels(tr string, pos int64, rlen int64, textVa int64, textVas string, thresh int64, vmap XalIdxintmap, vlistRev XalIntlist, nextVoff int64) (any, any, any) {
	if (pos >= rlen) {
		return vmap, vlistRev, nextVoff
	} else {
		rawOff := bytesU32At(tr, pos)
		if (rawOff < 1073741824) {
			tc := bytesU32At(tr, alWrap((pos + 4)))
			tva := func() any {
				if (tc >= 2684354560) {
					return 0
				} else if (tc >= 2147483648) {
					return alWrap((textVa + (tc & 536870911)))
				} else if (tc < alShr(alLen(textVas), 3)) {
					return bytesU64At(textVas, alWrap(alShl(tc, 3)))
				} else {
					panic("Relocation symbol index out of bounds")
				}
			}()
			pc := alWrap((textVa + (rawOff & 536870911)))
			if ((!(tva == 0)) && alTruthy(xalA64OutsideThresh(alWrap((tva - pc)), thresh))) {
				vm2, vl2, nv2 := xalA64AddVeneer(tva, vmap, vlistRev, nextVoff)
				return xalA64ScanObjRels(tr, alWrap((pos + 8)), rlen, textVa, textVas, thresh, vm2, vl2, nv2)
			} else {
				return xalA64ScanObjRels(
					tr,
					alWrap((pos + 8)),
					rlen,
					textVa,
					textVas,
					thresh,
					vmap,
					vlistRev,
					nextVoff,
				)
			}
		} else {
			return xalA64ScanObjRels(
				tr,
				alWrap((pos + 8)),
				rlen,
				textVa,
				textVas,
				thresh,
				vmap,
				vlistRev,
				nextVoff,
			)
		}
	}
}

// Compute per-object AArch64 veneer tables and slot counts across all linked objects.
func xalA64ScanObjs(iobjs []XalIdxobjpair, toffsMap XalIdxintmap, symVa XalIntmap, thresh int64, objVmaps map[int64]XalIdxintmap, objVlists map[int64]XalIntlist, venCounts XalIdxintmap) (any, any, any) {
	if (iobjs == nil) {
		return objVmaps, objVlists, venCounts
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		tr := alAt(obj, 11)
		rlen := alLen(tr)
		if (rlen == 0) {
			return xalA64ScanObjs(alTail(iobjs), toffsMap, symVa, thresh, objVmaps, objVlists, venCounts)
		} else {
			rs := alAt(obj, 13)
			textVas := xalA64TextVasLoop(rs, 0, alLen(rs), symVa, nil)
			objOff := alGet(toffsMap, idx)
			venStart := alWrap((objOff + alLen(alAt(obj, 3))))
			vm2, vlRev, _ := xalA64ScanObjRels(
	tr,
	0,
	rlen,
	alWrap((4194304 + objOff)),
	textVas,
	thresh,
	map[any]any{},
	nil,
	venStart,
)
			if (vlRev == nil) {
				return xalA64ScanObjs(alTail(iobjs), toffsMap, symVa, thresh, objVmaps, objVlists, venCounts)
			} else {
				vl := reverse(vlRev)
				return xalA64ScanObjs(
					alTail(iobjs),
					toffsMap,
					symVa,
					thresh,
					alPut(objVmaps, idx, vm2),
					alPut(objVlists, idx, vl),
					alPut(venCounts, idx, xalListLen(vl)),
				)
			}
		}
	}
}

// Scan synthesized xa_init_program AArch64 BL calls and reserve veneer slots for out-of-range init targets.
func xalA64ScanInits(initSyms XalStrlist, curOff int64, symVa XalIntmap, thresh int64, vmap XalIdxintmap, vlistRev XalIntlist, nextVoff int64) (any, any, any) {
	if (initSyms == nil) {
		return vmap, vlistRev, nextVoff
	} else {
		tva := alGet(symVa, alHead(initSyms))
		pc := alWrap((4194304 + curOff))
		if (alTruthy(tva) && alTruthy(xalA64OutsideThresh(alWrap((tva - pc)), thresh))) {
			vm2, vl2, nv2 := xalA64AddVeneer(tva, vmap, vlistRev, nextVoff)
			return xalA64ScanInits(alTail(initSyms), alWrap((curOff + 4)), symVa, thresh, vm2, vl2, nv2)
		} else {
			return xalA64ScanInits(alTail(initSyms), alWrap((curOff + 4)), symVa, thresh, vmap, vlistRev, nextVoff)
		}
	}
}

// Plan all per-object and xa_init_program AArch64 veneers for the current .text layout iteration.
func xalCollectA64Veneers(iobjs []XalIdxobjpair, toffsMap XalIdxintmap, symVa XalIntmap, initOff int64, initSyms XalStrlist, initEnd int64, thresh int64) []any {
	objVmaps, objVlists, vc1 := xalA64ScanObjs(iobjs, toffsMap, symVa, thresh, map[any]any{}, map[any]any{}, map[any]any{})
	initVmap, initVlRev, codeend := xalA64ScanInits(initSyms, alWrap((initOff + 16)), symVa, thresh, map[any]any{}, nil, initEnd)
	initVl := reverse(initVlRev)
	vc2 := func() any { if (initVl == nil) { return vc1 }; return alPut(vc1, -1, xalListLen(initVl)) }()
	return []any{objVmaps, objVlists, initVmap, initVl, codeend, vc2}
}

// Check whether two fixnum-keyed maps hold equal values for every listed key.
func xalMapFxKeysEq(ks XalIntlist, m1 XalIdxintmap, m2 XalIdxintmap) bool {
	if (ks == nil) {
		return true
	} else {
		k := alHead(ks)
		if alEqual(alGet(m1, k), alGet(m2, k)) {
			return xalMapFxKeysEq(alTail(ks), m1, m2)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Test structural equality of two per-object veneer-count maps for fixed-point convergence.
func xalMapFxEq(m1 XalIdxintmap, m2 XalIdxintmap) bool {
	return ((alLen(m1) == alLen(m2)) && alTruthy(xalMapFxKeysEq(mapKeys(m1), m1, m2)))
}

// Iterate AArch64 .text layout and veneer planning (up to 64 rounds) until veneer counts reach a fixed point.
func xalP1LayoutA64Loop(iobjs []XalIdxobjpair, thresh int64, venCounts XalIdxintmap, iter int64) []any {
	if (iter >= 64) {
		return []any{
			nil,
			nil,
			0,
			0,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			0,
			"AArch64 veneer layout failed to converge",
		}
	} else {
		r := xalP1TextStart(iobjs, true, venCounts)
		err1 := alAt(r, 7)
		if alTruthy(err1) {
			return []any{nil, nil, 0, 0, nil, nil, nil, nil, nil, nil, nil, 0, err1}
		} else {
			toffsMap := alAt(r, 0)
			initSyms := alAt(r, 1)
			initOff := alAt(r, 2)
			initEnd := alAt(r, 3)
			symVa1 := alAt(r, 4)
			rtIobjs := alAt(r, 5)
			nonrtIobjs := alAt(r, 6)
			codeend0 := alAt(r, 8)
			vres := xalCollectA64Veneers(iobjs, toffsMap, symVa1, initOff, initSyms, initEnd, thresh)
			newVc := alAt(vres, 5)
			if alTruthy(xalMapFxEq(venCounts, newVc)) {
				return []any{
					toffsMap,
					initSyms,
					initOff,
					initEnd,
					symVa1,
					rtIobjs,
					nonrtIobjs,
					alAt(vres, 0),
					alAt(vres, 1),
					alAt(vres, 2),
					alAt(vres, 3),
					codeend0,
					nil,
				}
			} else {
				return xalP1LayoutA64Loop(iobjs, thresh, newVc, alWrap((iter + 1)))
			}
		}
	}
}

// Execute Pass 1a .text layout, running iterative veneer convergence on AArch64 or a single pass on x86-64.
func xalP1LayoutText(iobjs []XalIdxobjpair, isA64 bool, veneerThresh int64) []any {
	if alTruthy(isA64) {
		return xalP1LayoutA64Loop(iobjs, veneerThresh, map[any]any{}, 0)
	} else {
		r := xalP1TextStart(iobjs, nil, nil)
		return []any{
			alAt(r, 0),
			alAt(r, 1),
			alAt(r, 2),
			alAt(r, 3),
			alAt(r, 4),
			alAt(r, 5),
			alAt(r, 6),
			nil,
			nil,
			nil,
			nil,
			alAt(r, 8),
			alAt(r, 7),
		}
	}
}

// Pass 1b: Lay out cdata sections (registers ONLY non-xclo cdata defs; xclo defs resolve lazily!)
func xalP1CdataLoop(iobjs []XalIdxobjpair, curDlen int64, datavaddr int64, symVa XalIntmap, cvaMap XalIdxintmap) []any {
	if (iobjs == nil) {
		return []any{curDlen, symVa, cvaMap, nil}
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		objId := alAt(obj, 0)
		clen := alLen(alAt(obj, 6))
		cdefs := alAt(obj, 10)
		crels := alAt(obj, 12)
		xdefs := alAt(obj, 15)
		if ((clen == 0) && (alLen(cdefs) == 0) && (alLen(xdefs) == 0) && (alLen(crels) == 0)) {
			return xalP1CdataLoop(alTail(iobjs), curDlen, datavaddr, symVa, alPut(cvaMap, idx, 0))
		} else {
			base := alWrap((curDlen + xalAlignPad(curDlen, 8)))
			cva := alWrap((datavaddr + base))
			symVa2, err := xalRegDefs(cdefs, cva, clen, []any{objId, "CDATA_DEF"}, symVa)
			if alTruthy(err) {
				return []any{0, nil, nil, err}
			} else {
				return xalP1CdataLoop(alTail(iobjs), alWrap((base + clen)), datavaddr, symVa2, alPut(cvaMap, idx, cva))
			}
		}
	}
}

// Lay out a group of objects' .cdata sections (8-byte aligned) and register non-xclo global symbols.
func xalP1Cdata(iobjs []XalIdxobjpair, curDlen int64, datavaddr int64, symVa XalIntmap, cvaMap XalIdxintmap) (any, any, any, any) {
	r := xalP1CdataLoop(iobjs, curDlen, datavaddr, symVa, cvaMap)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3)
}

// Pass 1c: Lay out GDATA or MDATA sections, recording base VA per idx
func xalP1GmdataLoop(iobjs []XalIdxobjpair, byteSlot int64, defSlot int64, kind string, curDlen int64, datavaddr int64, symVa XalIntmap, vaMap XalIdxintmap) []any {
	if (iobjs == nil) {
		return []any{curDlen, symVa, vaMap, nil}
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		objId := alAt(obj, 0)
		slen := alLen(alAt(obj, byteSlot))
		defs := alAt(obj, defSlot)
		if ((slen == 0) && (alLen(defs) == 0)) {
			return xalP1GmdataLoop(
				alTail(iobjs),
				byteSlot,
				defSlot,
				kind,
				curDlen,
				datavaddr,
				symVa,
				alPut(vaMap, idx, 0),
			)
		} else {
			base := alWrap((curDlen + xalAlignPad(curDlen, 8)))
			bva := alWrap((datavaddr + base))
			symVa2, err := xalRegDefs(defs, bva, slen, []any{objId, kind}, symVa)
			if alTruthy(err) {
				return []any{0, nil, nil, err}
			} else {
				return xalP1GmdataLoop(
					alTail(iobjs),
					byteSlot,
					defSlot,
					kind,
					alWrap((base + slen)),
					datavaddr,
					symVa2,
					alPut(vaMap, idx, bva),
				)
			}
		}
	}
}

// Lay out contiguous .gdata or .mdata sections across all objects and register their global symbol VAs.
func xalP1GmdataStart(iobjs []XalIdxobjpair, spec []any, curDlen int64, datavaddr int64, symVa XalIntmap) (any, any, any, any) {
	r := xalP1GmdataLoop(
		iobjs,
		alAt(spec, 0),
		alAt(spec, 1),
		alAt(spec, 2),
		curDlen,
		datavaddr,
		symVa,
		map[any]any{},
	)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3)
}

// Pass 1d: Single-pass direct exports collector (ZERO exp-map HAMT & ZERO sym-va lookups on local exports!)
// Decode a packed closure/cstring field into a resolved .cdata VA (requiring at least need bytes) or an external
// symbol string; an out-of-range local offset raises "<table> cdata offset out of range".
// local
func xalReadVaOrSym(bin string, pos int64, cdataVa int64, cdataLen int64, need int64, table string) any {
	off := xalReadU32At(bin, pos)
	if (off == 4294967295) {
		return xalReadStrAt(bin, alWrap((pos + 4)))
	} else if ((off < 0) || (alWrap((off + need)) > cdataLen)) {
		panic(alCat(table, " cdata offset out of range"))
	} else {
		return alValues(alWrap((cdataVa + off)), alWrap((pos + 4)))
	}
}

// Decode an EXPORT closure/cstring field into a resolved .cdata VA or an external symbol string.
func xalReadExpVaOrSym(bin string, pos int64, cdataVa int64, cdataLen int64, need int64) any {
	return xalReadVaOrSym(bin, pos, cdataVa, cdataLen, need, "export")
}

// Scan one object's packed EXPORT table, emitting fast-path 24-byte entries unless duplicates or external refs appear.
func xalCollectExpsObj(bin string, pos int64, n int64, cinfo XalIntpair, seen XalStrset, dups XalVecmap, hasExt bool, nExps int64, chunks XalStrlist) []any {
	if (pos >= n) {
		return []any{seen, dups, hasExt, nExps, chunks}
	} else {
		cdataVa := alHead(cinfo)
		cdataLen := alTail(cinfo)
		return xalBinds(
			(fn(p1)(xalReadStrAt(bin, pos)))(
				cloV(p2)(xalReadExpVaOrSym(bin, p1, cdataVa, cdataLen, 16)),
				cstrV(p3)(xalReadExpVaOrSym(bin, p2, cdataVa, cdataLen, 8)),
			),
			func() any {
				ar := xalU32ToI32(xalReadU32At(bin, p3))
				np := alWrap((p3 + 4))
				extNow := alOr(hasExt, func() any { return (stringp(cloV) || stringp(cstrV)) })
				if alTruthy(alGet(seen, fn)) {
					return xalCollectExpsObj(
						bin,
						np,
						n,
						cinfo,
						seen,
						alPut(dups, fn, []any{cloV, cstrV, ar}),
						extNow,
						nExps,
						nil,
					)
				} else {
					nseen := alPut(seen, fn, true)
					nch := func() any { if (alTruthy(extNow) || (alLen(dups) > 0)) { return nil }; return alCons(bytesU64(ar), alCons(bytesU64(cloV), alCons(bytesU64(cstrV), chunks))) }()
					return xalCollectExpsObj(bin, np, n, cinfo, nseen, dups, extNow, alWrap((nExps + 1)), nch)
				}
			}(),
		)
	}
}

// Pair an object's resolved .cdata base VA with its .cdata length for packed-table field decoding.
// local
func xalObjCinfo(cvaMap XalIdxintmap, idx int64, obj []any) XalIntpair {
	return alCons(alGet(cvaMap, idx), alLen(alAt(obj, 6)))
}

// Return an object's packed BTBL section (slot 23), or "" for objects decoded from formats without one.
// local
func xalObjBtbl(obj []any) string {
	if (alLen(obj) > 23) {
		return alAt(obj, 23)
	} else {
		return ""
	}
}

// Build the 24-byte public xa_exports_table terminator (carrying BTBL magic 1112817986 when BTBL follows).
func xalExportsTermBytes(hasBtbl bool) string {
	if alTruthy(hasBtbl) {
		return bytesConcat([]any{bytesU64(0), bytesU64(1112817986), bytesU64(0)})
	} else {
		return xalZeros(24)
	}
}

// Collect all objects' exports in a single pass, producing finished xa_exports_table bytes on the fast path.
func xalCollectExpsAll(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, hasBtbl bool, seen XalStrset, dups XalVecmap, hasExt bool, nExps int64, chunks XalStrlist) []any {
	if (iobjs == nil) {
		fastBytes := func() any { if (alTruthy(hasExt) || (alLen(dups) > 0)) { return nil }; return bytesConcat(reverse(alCons(xalExportsTermBytes(hasBtbl), chunks))) }()
		return []any{nExps, dups, hasExt, fastBytes}
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		ebin := alAt(obj, 14)
		elen := alLen(ebin)
		if (elen == 0) {
			return xalCollectExpsAll(alTail(iobjs), cvaMap, hasBtbl, seen, dups, hasExt, nExps, chunks)
		} else {
			r := xalCollectExpsObj(
				ebin,
				0,
				elen,
				xalObjCinfo(cvaMap, idx, obj),
				seen,
				dups,
				hasExt,
				nExps,
				chunks,
			)
			return xalCollectExpsAll(
				alTail(iobjs),
				cvaMap,
				hasBtbl,
				alAt(r, 0),
				alAt(r, 1),
				alAt(r, 2),
				alAt(r, 3),
				alAt(r, 4),
			)
		}
	}
}

// Run the fast single-pass export collector and report duplicate/external flags for slow-path fallback.
func xalCollectExpsFast(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, hasBtbl bool) (any, any, any, any) {
	r := xalCollectExpsAll(iobjs, cvaMap, hasBtbl, map[any]any{}, map[any]any{}, nil, 0, nil)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3)
}

// Decode a BTBL closure/cstring field into a resolved .cdata VA or an external symbol string.
func xalReadBtblVaOrSym(bin string, pos int64, cdataVa int64, cdataLen int64, need int64) any {
	return xalReadVaOrSym(bin, pos, cdataVa, cdataLen, need, "btbl")
}

// Resolve a decoded field: local VAs pass through, external names map through sym-va (nil when unresolved).
// local
func xalFieldVa(v any, symVa XalIntmap) any {
	if stringp(v) {
		return alGet(symVa, v)
	} else {
		return v
	}
}

// Record v as a missing symbol (once, in first-seen order) when its resolved va is nil.
// local
func xalNoteMissing(v any, va any, mm XalStrset, mr XalStrlist) (any, any) {
	if (alTruthy(va) || alTruthy(alGet(mm, v))) {
		return mm, mr
	} else {
		return alPut(mm, v, true), alCons(v, mr)
	}
}

// Record the two fields of one table row as missing symbols, in the given order, when they did not resolve.
// local
func xalNoteMissing2(v1 any, va1 any, v2 any, va2 any, mm XalStrset, mr XalStrlist) any {
	mm1, mr1 := xalNoteMissing(v1, va1, mm, mr)
	return xalNoteMissing(v2, va2, mm1, mr1)
}

// Slow-path row emitter: append the resolved (tag clo cstr) u64 row, or record the unresolved fields as missing.
// Returns (values mm mr chunks); once any symbol is missing, rows are no longer accumulated.
// local
func xalSlowRow(tag int64, cv any, sv any, symVa XalIntmap, mm XalStrset, mr XalStrlist, chunks XalStrlist) (any, any, any) {
	cloVa := xalFieldVa(cv, symVa)
	cstrVa := xalFieldVa(sv, symVa)
	if (alTruthy(cloVa) && alTruthy(cstrVa)) {
		return mm, mr, func() any { if alTruthy(mr) { return chunks }; return alCons(bytesU64(tag), alCons(bytesU64(cloVa), alCons(bytesU64(cstrVa), chunks))) }()
	} else {
		mm2, mr2 := xalNoteMissing2(sv, cstrVa, cv, cloVa, mm, mr)
		return mm2, mr2, chunks
	}
}

// Compute the non-user code barrier VA for one object (covering runtime, init/top/hooks, and veneers), or nil if none.
func xalObjBarrierVa(obj []any, idx int64, toffsMap XalIdxintmap, isA64 bool, objVlists any) any {
	tlen := alLen(alAt(obj, 3))
	vlist := func() any { if (alTruthy(isA64) && alTruthy(objVlists)) { return alGet(objVlists, idx) }; return nil }()
	vbytes := func() any { if (vlist == nil) { return 0 }; return alWrap((xalListLen(vlist) * 16)) }()
	totTlen := alWrap((tlen + vbytes))
	ute := func() any { if (alLen(obj) > 24) { return alAt(obj, 24) }; return nil }()
	effUte := func() any {
		if (!(ute == nil)) {
			return ute
		} else if alTruthy(alAt(obj, 2)) {
			return 0
		} else if (vbytes > 0) {
			return tlen
		} else {
			return nil
		}
	}()
	if ((!(effUte == nil)) && (effUte < totTlen)) {
		return alWrap((4194304 + alWrap((alGet(toffsMap, idx) + effUte))))
	} else {
		return nil
	}
}

// Emit fixed-width local BTBL rows directly and fall back to the symbolic decoder for external fields.
func xalCollectBtblBin(bin string, pos int64, n int64, cinfo XalIntpair, hasExt bool, nBt int64, chunks XalStrlist, zero string) []any {
	if (pos >= n) {
		return []any{hasExt, nBt, chunks}
	} else if (alWrap((pos + 8)) > n) {
		panic("Truncated or malformed binary u32")
	} else {
		clo := bytesU32At(bin, pos)
		name := bytesU32At(bin, alWrap((pos + 4)))
		cva := alHead(cinfo)
		clen := alTail(cinfo)
		if ((!(clo == 4294967295)) && (!(name == 4294967295))) {
			if ((alWrap((clo + 16)) > clen) || (name >= clen)) {
				panic("btbl cdata offset out of range")
			} else {
				nch := func() any { if alTruthy(hasExt) { return nil }; return alCons(zero, alCons(bytesU64(alWrap((cva + clo))), alCons(bytesU64(alWrap((cva + name))), chunks))) }()
				return xalCollectBtblBin(bin, alWrap((pos + 8)), n, cinfo, hasExt, alWrap((nBt + 1)), nch, zero)
			}
		} else {
			_, p1 := xalReadBtblVaOrSym(bin, pos, cva, clen, 16)
			_, p2 := xalReadBtblVaOrSym(bin, p1, cva, clen, 1)
			return xalCollectBtblBin(bin, p2, n, cinfo, true, alWrap((nBt + 1)), nil, zero)
		}
	}
}

// Scan a legacy non-runtime object's EXPORT table as fallback BTBL entries when the object carries no BTBL section.
func xalCollectBtblExpFallback(bin string, pos int64, n int64, cinfo XalIntpair, hasExt bool, nBt int64, chunks XalStrlist) []any {
	if (pos >= n) {
		return []any{hasExt, nBt, chunks}
	} else {
		cdataVa := alHead(cinfo)
		cdataLen := alTail(cinfo)
		return xalBinds(
			(_fn(p1)(xalReadStrAt(bin, pos)))(
				cloV(p2)(xalReadBtblVaOrSym(bin, p1, cdataVa, cdataLen, 16)),
				cstrV(p3)(xalReadBtblVaOrSym(bin, p2, cdataVa, cdataLen, 1)),
			),
			func() any {
				_chk := xalCheckRange(bin, p3, 4, "btbl fallback arity")
				extNow := alOr(hasExt, func() any { return (stringp(cloV) || stringp(cstrV)) })
				nch := func() any { if alTruthy(extNow) { return nil }; return alCons(bytesU64(0), alCons(bytesU64(cloV), alCons(bytesU64(cstrV), chunks))) }()
				return xalCollectBtblExpFallback(bin, alWrap((p3 + 4)), n, cinfo, extNow, alWrap((nBt + 1)), nch)
			}(),
		)
	}
}

// Collect all objects' BTBL entries and non-user code barriers in a single pass, building finished BTBL bytes on the fast path.
func xalCollectBtblAll(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, toffsMap XalIdxintmap, isA64 bool, objVlists any, hasExt bool, nBt int64, chunks XalStrlist) []any {
	if (iobjs == nil) {
		fastBytes := func() any {
			if (nBt == 0) {
				return ""
			} else if alTruthy(hasExt) {
				return nil
			} else {
				return bytesConcat(reverse(alCons(xalZeros(24), chunks)))
			}
		}()
		return []any{nBt, hasExt, fastBytes}
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		cinfo := xalObjCinfo(cvaMap, idx, obj)
		btbin := xalObjBtbl(obj)
		btlen := alLen(btbin)
		ebin := alAt(obj, 14)
		elen := alLen(ebin)
		r := func() any {
			if (btlen > 0) {
				return xalCollectBtblBin(btbin, 0, btlen, cinfo, hasExt, nBt, chunks, bytesU64(0))
			} else if ((!(alTruthy(alAt(obj, 2)))) && (elen > 0)) {
				return xalCollectBtblExpFallback(ebin, 0, elen, cinfo, hasExt, nBt, chunks)
			} else {
				return []any{hasExt, nBt, chunks}
			}
		}()
		ext1 := alAt(r, 0)
		n1 := alAt(r, 1)
		ch1 := alAt(r, 2)
		barVa := xalObjBarrierVa(obj, idx, toffsMap, isA64, objVlists)
		n2 := func() any { if alTruthy(barVa) { return alWrap((n1 + 1)) }; return n1 }()
		ch2 := func() any { if ((barVa == nil) || alTruthy(ext1)) { return ch1 }; return alCons(bytesU64(barVa), alCons(bytesU64(0), alCons(bytesU64(1), ch1))) }()
		return xalCollectBtblAll(alTail(iobjs), cvaMap, toffsMap, isA64, objVlists, ext1, n2, ch2)
	}
}

// Run the fast single-pass BTBL collector across all objects, returning entry count, external-ref flag, and optional finished bytes.
func xalCollectBtblFast(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, toffsMap XalIdxintmap, isA64 bool, objVlists any) (any, any, any) {
	r := xalCollectBtblAll(iobjs, cvaMap, toffsMap, isA64, objVlists, nil, 0, nil)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2)
}

// Pass 2a: Resolve external rel-syms-bin -> flat u64 VA string, with lazy xclo:* fallback!
// Resolve one object's interned external symbols into a packed u64 VA table, recording any missing symbols.
func xalResolveObjSymsLoop(bin string, pos int64, n int64, symVa XalIntmap, missMap XalStrset, missRev XalStrlist, vasRev XalStrlist, hadMiss bool) []any {
	if (pos >= n) {
		return []any{
			func() any { if (vasRev == nil) { return "" }; return bytesConcat(reverse(vasRev)) }(),
			missMap,
			missRev,
			hadMiss,
		}
	} else {
		sym, npos := xalReadStrAt(bin, pos)
		va := alGet(symVa, sym)
		if alTruthy(va) {
			return xalResolveObjSymsLoop(
				bin,
				npos,
				n,
				symVa,
				missMap,
				missRev,
				alCons(bytesU64(va), vasRev),
				hadMiss,
			)
		} else if alTruthy(alGet(missMap, sym)) {
			return xalResolveObjSymsLoop(bin, npos, n, symVa, missMap, missRev, alCons(bytesU64(0), vasRev), true)
		} else {
			return xalResolveObjSymsLoop(
				bin,
				npos,
				n,
				symVa,
				alPut(missMap, sym, true),
				alCons(sym, missRev),
				alCons(bytesU64(0), vasRev),
				true,
			)
		}
	}
}

// Resolve an object's rel-syms binary against global sym-va and accumulate unresolved symbol names.
func xalResolveObj(rbin string, symVa XalIntmap, missMap XalStrset, missRev XalStrlist) (any, any, any, any) {
	r := xalResolveObjSymsLoop(rbin, 0, alLen(rbin), symVa, missMap, missRev, nil, nil)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3)
}

// Resolve external symbol VA tables for all objects, tracking which objects had unresolved symbols.
func xalResolveAllObjsLoop(iobjs []XalIdxobjpair, symVa XalIntmap, missMap XalStrset, missRev XalStrlist, vasMap XalIdxstrmap, missIobjs []XalIdxobjpair) []any {
	if (iobjs == nil) {
		return []any{vasMap, missMap, missRev, reverse(missIobjs)}
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		rbin := alAt(alTail(pair), 13)
		if (alLen(rbin) == 0) {
			return xalResolveAllObjsLoop(alTail(iobjs), symVa, missMap, missRev, alPut(vasMap, idx, ""), missIobjs)
		} else {
			vbin, mm2, mr2, hmiss := xalResolveObj(rbin, symVa, missMap, missRev)
			return xalResolveAllObjsLoop(
				alTail(iobjs),
				symVa,
				mm2,
				mr2,
				alPut(vasMap, idx, vbin),
				func() any { if alTruthy(hmiss) { return alCons(pair, missIobjs) }; return missIobjs }(),
			)
		}
	}
}

// Run Pass 2a symbol resolution across all objects to produce per-object VA tables and missing-symbol lists.
func xalResolveAllObjs(iobjs []XalIdxobjpair, symVa XalIntmap) (any, any, any, any) {
	r := xalResolveAllObjsLoop(iobjs, symVa, map[any]any{}, nil, map[any]any{}, nil)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3)
}

// Check whether any unresolved symbol starts with 'xclo:', triggering lazy closure symbol registration.
func xalHasXcloSym(syms XalStrlist) bool {
	if (syms == nil) {
		return nil
	} else {
		s := alHead(syms)
		if ((alLen(s) >= 5) && alTruthy(stringEqAt(s, 0, "xclo:"))) {
			return true
		} else {
			return xalHasXcloSym(alTail(syms))
		}
	}
}

// Scan xclo-defs-bin in forward object order (last-defun-wins, except first-wins for a COMDAT template instance),
// inserting ONLY syms needed in need-map!
func xalScanXcloDefsLoop(xbin string, pos int64, n int64, cva int64, cdataLen int64, needMap XalStrset, symVa XalIntmap) XalIntmap {
	if (pos >= n) {
		return symVa
	} else {
		off := xalReadU32At(xbin, pos)
		slen := xalReadU32At(xbin, alWrap((pos + 4)))
		s0 := alWrap((pos + 8))
		sym := xalReadSliceAt(xbin, s0, slen, "xclo def sym")
		s1 := alWrap((s0 + slen))
		if ((off < 0) || (alWrap((off + 16)) > cdataLen)) {
			panic("xclo def offset out of range")
		} else if (alTruthy(alGet(needMap, sym)) && (!(alTruthy(xalComdatSymP(sym)) && alHas(symVa, sym)))) {
			return xalScanXcloDefsLoop(xbin, s1, n, cva, cdataLen, needMap, alPut(symVa, sym, alWrap((cva + off))))
		} else {
			return xalScanXcloDefsLoop(xbin, s1, n, cva, cdataLen, needMap, symVa)
		}
	}
}

// Lazily register only the deferred xclo:* closure VAs actually referenced by relocations or exports.
func xalResolveLazyXclo(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, needMap XalStrset, symVa XalIntmap) XalIntmap {
	if (iobjs == nil) {
		return symVa
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		xbin := alAt(obj, 15)
		xlen := alLen(xbin)
		if (xlen == 0) {
			return xalResolveLazyXclo(alTail(iobjs), cvaMap, needMap, symVa)
		} else {
			return xalResolveLazyXclo(
				alTail(iobjs),
				cvaMap,
				needMap,
				xalScanXcloDefsLoop(xbin, 0, xlen, alGet(cvaMap, idx), alLen(alAt(obj, 6)), needMap, symVa),
			)
		}
	}
}

// Re-resolve only objects that previously missed symbols after lazy xclo:* registration populates sym-va.
func xalReresolveMissedObjs(missIobjs []XalIdxobjpair, symVa XalIntmap, vasMap XalIdxstrmap, mm XalStrset, mr XalStrlist) (any, any, any) {
	if (missIobjs == nil) {
		return vasMap, mm, mr
	} else {
		pair := alHead(missIobjs)
		idx := alHead(pair)
		rbin := alAt(alTail(pair), 13)
		vbin, mm2, mr2, _ := xalResolveObj(rbin, symVa, mm, mr)
		return xalReresolveMissedObjs(alTail(missIobjs), symVa, alPut(vasMap, idx, vbin), mm2, mr2)
	}
}

// Verify every symbol in a list (such as init_syms) is defined in sym-va, recording any missing entries.
func xalCheckSymList(syms XalStrlist, symVa XalIntmap, missMap XalStrset, missRev XalStrlist) (any, any) {
	if (syms == nil) {
		return missMap, missRev
	} else {
		s := alHead(syms)
		if (alTruthy(alGet(symVa, s)) || alTruthy(alGet(missMap, s))) {
			return xalCheckSymList(alTail(syms), symVa, missMap, missRev)
		} else {
			return xalCheckSymList(alTail(syms), symVa, alPut(missMap, s, true), alCons(s, missRev))
		}
	}
}

// Collect any external string symbols referenced by exports (only called when has-ext=t)
func xalCollectExtExpObj(bin string, pos int64, n int64, cinfo XalIntpair, symVa XalIntmap, mm XalStrset, mr XalStrlist) []any {
	if (pos >= n) {
		return []any{mm, mr}
	} else {
		cdataVa := alHead(cinfo)
		cdataLen := alTail(cinfo)
		return xalBinds(
			(_fn(p1)(xalReadStrAt(bin, pos)))(
				cloV(p2)(xalReadExpVaOrSym(bin, p1, cdataVa, cdataLen, 16)),
				cstrV(p3)(xalReadExpVaOrSym(bin, p2, cdataVa, cdataLen, 8)),
			),
			func() any {
				_chk := xalCheckRange(bin, p3, 4, "export arity")
				mm2, mr2 := xalNoteMissing2(cloV, xalFieldVa(cloV, symVa), cstrV, xalFieldVa(cstrV, symVa), mm, mr)
				return xalCollectExtExpObj(bin, alWrap((p3 + 4)), n, cinfo, symVa, mm2, mr2)
			}(),
		)
	}
}

// Collect unresolved external closure/cstring symbols referenced by EXPORT tables across all objects.
func xalCollectExtExpAll(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, symVa XalIntmap, mm XalStrset, mr XalStrlist) (any, any) {
	if (iobjs == nil) {
		return mm, mr
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		ebin := alAt(obj, 14)
		elen := alLen(ebin)
		if (elen == 0) {
			return xalCollectExtExpAll(alTail(iobjs), cvaMap, symVa, mm, mr)
		} else {
			r := xalCollectExtExpObj(ebin, 0, elen, xalObjCinfo(cvaMap, idx, obj), symVa, mm, mr)
			return xalCollectExtExpAll(alTail(iobjs), cvaMap, symVa, alAt(r, 0), alAt(r, 1))
		}
	}
}

// Slow-path export table builder (only used when duplicate exports OR external export syms exist!)
// Preserves EXACT first-seen insertion order with last-defun-wins via tiny dups & dup-done maps!
func xalBuildExpsSlowObj(bin string, pos int64, n int64, cinfo XalIntpair, dups XalVecmap, dupDone XalStrset, symVa XalIntmap, mm XalStrset, mr XalStrlist, chunks XalStrlist) []any {
	if (pos >= n) {
		return []any{dupDone, mm, mr, chunks}
	} else {
		cdataVa := alHead(cinfo)
		cdataLen := alTail(cinfo)
		return xalBinds(
			(fn(p1)(xalReadStrAt(bin, pos)))(
				cloV(p2)(xalReadExpVaOrSym(bin, p1, cdataVa, cdataLen, 16)),
				cstrV(p3)(xalReadExpVaOrSym(bin, p2, cdataVa, cdataLen, 8)),
			),
			func() any {
				ar := xalU32ToI32(xalReadU32At(bin, p3))
				np := alWrap((p3 + 4))
				drec := alGet(dups, fn)
				if (alTruthy(drec) && alTruthy(alGet(dupDone, fn))) {
					return xalBuildExpsSlowObj(bin, np, n, cinfo, dups, dupDone, symVa, mm, mr, chunks)
				} else {
					ndone := func() any { if alTruthy(drec) { return alPut(dupDone, fn, true) }; return dupDone }()
					row := alOr(drec, func() any { return []any{cloV, cstrV, ar} })
					mm2, mr2, ch2 := xalSlowRow(alAt(row, 2), alAt(row, 0), alAt(row, 1), symVa, mm, mr, chunks)
					return xalBuildExpsSlowObj(bin, np, n, cinfo, dups, ndone, symVa, mm2, mr2, ch2)
				}
			}(),
		)
	}
}

// Build the null-terminated xa_exports_table on the slow path when duplicate exports or external refs exist.
func xalBuildExpsSlowAll(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, hasBtbl bool, dups XalVecmap, dupDone XalStrset, symVa XalIntmap, mm XalStrset, mr XalStrlist, chunks XalStrlist) []any {
	if (iobjs == nil) {
		return []any{
			func() any { if alTruthy(mr) { return "" }; return bytesConcat(reverse(alCons(xalExportsTermBytes(hasBtbl), chunks))) }(),
			mm,
			mr,
		}
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		ebin := alAt(obj, 14)
		elen := alLen(ebin)
		if (elen == 0) {
			return xalBuildExpsSlowAll(alTail(iobjs), cvaMap, hasBtbl, dups, dupDone, symVa, mm, mr, chunks)
		} else {
			r := xalBuildExpsSlowObj(
				ebin,
				0,
				elen,
				xalObjCinfo(cvaMap, idx, obj),
				dups,
				dupDone,
				symVa,
				mm,
				mr,
				chunks,
			)
			return xalBuildExpsSlowAll(
				alTail(iobjs),
				cvaMap,
				hasBtbl,
				dups,
				alAt(r, 0),
				symVa,
				alAt(r, 1),
				alAt(r, 2),
				alAt(r, 3),
			)
		}
	}
}

// Entrypoint for slow-path xa_exports_table construction preserving first-seen order with last-definition-wins.
func xalBuildExpsSlow(iobjs []XalIdxobjpair, cfg []any, symVa XalIntmap, mm XalStrset, mr XalStrlist) (any, any, any) {
	r := xalBuildExpsSlowAll(
		iobjs,
		alAt(cfg, 0),
		alAt(cfg, 2),
		alAt(cfg, 1),
		map[any]any{},
		symVa,
		mm,
		mr,
		nil,
	)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2)
}

// Collect unresolved external closure/cstring symbols from one object's packed BTBL section.
func xalCollectExtBtblBin(bin string, pos int64, n int64, cinfo XalIntpair, symVa XalIntmap, mm XalStrset, mr XalStrlist) []any {
	if (pos >= n) {
		return []any{mm, mr}
	} else {
		cdataVa := alHead(cinfo)
		cdataLen := alTail(cinfo)
		return xalBinds(
			(cloV(p1)(xalReadBtblVaOrSym(bin, pos, cdataVa, cdataLen, 16)))(
				cstrV(p2)(xalReadBtblVaOrSym(bin, p1, cdataVa, cdataLen, 1)),
				mm2(mr2)(xalNoteMissing2(cloV, xalFieldVa(cloV, symVa), cstrV, xalFieldVa(cstrV, symVa), mm, mr)),
			),
			xalCollectExtBtblBin(bin, p2, n, cinfo, symVa, mm2, mr2),
		)
	}
}

// Collect unresolved external closure/cstring symbols referenced by BTBL entries across all objects.
func xalCollectExtBtblAll(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, symVa XalIntmap, mm XalStrset, mr XalStrlist) (any, any) {
	if (iobjs == nil) {
		return mm, mr
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		cinfo := xalObjCinfo(cvaMap, idx, obj)
		btbin := xalObjBtbl(obj)
		btlen := alLen(btbin)
		ebin := alAt(obj, 14)
		elen := alLen(ebin)
		if (btlen > 0) {
			r := xalCollectExtBtblBin(btbin, 0, btlen, cinfo, symVa, mm, mr)
			return xalCollectExtBtblAll(alTail(iobjs), cvaMap, symVa, alAt(r, 0), alAt(r, 1))
		} else if ((!(alTruthy(alAt(obj, 2)))) && (elen > 0)) {
			r := xalCollectExtExpObj(ebin, 0, elen, cinfo, symVa, mm, mr)
			return xalCollectExtBtblAll(alTail(iobjs), cvaMap, symVa, alAt(r, 0), alAt(r, 1))
		} else {
			return xalCollectExtBtblAll(alTail(iobjs), cvaMap, symVa, mm, mr)
		}
	}
}

// Resolve and emit one object's packed BTBL records on the slow path (when external symbol refs exist).
func xalBuildBtblSlowBin(bin string, pos int64, n int64, cinfo XalIntpair, symVa XalIntmap, mm XalStrset, mr XalStrlist, chunks XalStrlist) []any {
	if (pos >= n) {
		return []any{mm, mr, chunks}
	} else {
		cdataVa := alHead(cinfo)
		cdataLen := alTail(cinfo)
		return xalBinds(
			(cloV(p1)(xalReadBtblVaOrSym(bin, pos, cdataVa, cdataLen, 16)))(
				cstrV(p2)(xalReadBtblVaOrSym(bin, p1, cdataVa, cdataLen, 1)),
				(mm2(mr2, ch2))(xalSlowRow(0, cloV, cstrV, symVa, mm, mr, chunks)),
			),
			xalBuildBtblSlowBin(bin, p2, n, cinfo, symVa, mm2, mr2, ch2),
		)
	}
}

// Resolve and emit a legacy non-runtime object's EXPORT records as BTBL entries on the slow path.
func xalBuildBtblSlowExp(bin string, pos int64, n int64, cinfo XalIntpair, symVa XalIntmap, mm XalStrset, mr XalStrlist, chunks XalStrlist) []any {
	if (pos >= n) {
		return []any{mm, mr, chunks}
	} else {
		cdataVa := alHead(cinfo)
		cdataLen := alTail(cinfo)
		return xalBinds(
			(_fn(p1)(xalReadStrAt(bin, pos)))(
				cloV(p2)(xalReadBtblVaOrSym(bin, p1, cdataVa, cdataLen, 16)),
				cstrV(p3)(xalReadBtblVaOrSym(bin, p2, cdataVa, cdataLen, 1)),
			),
			func() any {
				_chk := xalCheckRange(bin, p3, 4, "btbl slow fallback arity")
				mm2, mr2, ch2 := xalSlowRow(0, cloV, cstrV, symVa, mm, mr, chunks)
				return xalBuildBtblSlowExp(bin, alWrap((p3 + 4)), n, cinfo, symVa, mm2, mr2, ch2)
			}(),
		)
	}
}

// Build the null-terminated BTBL section across all objects on the slow path when external BTBL symbol refs exist.
func xalBuildBtblSlowAll(iobjs []XalIdxobjpair, cvaMap XalIdxintmap, toffsMap XalIdxintmap, isA64 bool, objVlists any, symVa XalIntmap, mm XalStrset, mr XalStrlist, chunks XalStrlist) []any {
	if (iobjs == nil) {
		return []any{
			func() any { if alTruthy(mr) { return "" }; return bytesConcat(reverse(alCons(xalZeros(24), chunks))) }(),
			mm,
			mr,
		}
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		cinfo := xalObjCinfo(cvaMap, idx, obj)
		btbin := xalObjBtbl(obj)
		btlen := alLen(btbin)
		ebin := alAt(obj, 14)
		elen := alLen(ebin)
		r := func() any {
			if (btlen > 0) {
				return xalBuildBtblSlowBin(btbin, 0, btlen, cinfo, symVa, mm, mr, chunks)
			} else if ((!(alTruthy(alAt(obj, 2)))) && (elen > 0)) {
				return xalBuildBtblSlowExp(ebin, 0, elen, cinfo, symVa, mm, mr, chunks)
			} else {
				return []any{mm, mr, chunks}
			}
		}()
		mm1 := alAt(r, 0)
		mr1 := alAt(r, 1)
		ch1 := alAt(r, 2)
		barVa := xalObjBarrierVa(obj, idx, toffsMap, isA64, objVlists)
		ch2 := func() any { if ((barVa == nil) || alTruthy(mr1)) { return ch1 }; return alCons(bytesU64(barVa), alCons(bytesU64(0), alCons(bytesU64(1), ch1))) }()
		return xalBuildBtblSlowAll(alTail(iobjs), cvaMap, toffsMap, isA64, objVlists, symVa, mm1, mr1, ch2)
	}
}

// Entrypoint for slow-path BTBL construction resolving external symbol references and appending per-object barriers.
func xalBuildBtblSlow(iobjs []XalIdxobjpair, cfg []any, symVa XalIntmap, mm XalStrset, mr XalStrlist) (any, any, any) {
	r := xalBuildBtblSlowAll(
		iobjs,
		alAt(cfg, 0),
		alAt(cfg, 1),
		alAt(cfg, 2),
		alAt(cfg, 3),
		symVa,
		mm,
		mr,
		nil,
	)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2)
}

// Take at most the first k elements from a list (used to bound missing-symbol diagnostics).
func xalTakeN[A any](xs []A, k int64, acc []A) []A {
	if ((xs == nil) || (k <= 0)) {
		return reverse(acc)
	} else {
		return xalTakeN(alTail(xs), alWrap((k - 1)), alCons(alHead(xs), acc))
	}
}

// Format up to 20 unresolved symbol names (plus remaining count) into a link error message.
func xalFormatMissing(missList XalStrlist) string {
	tot := xalListLen(missList)
	prev := stringJoin(xalTakeN(missList, 20, nil), ", ")
	more := func() any { if (tot > 20) { return alCat(" (+", alStr(alWrap((tot - 20))), " more)") }; return "" }()
	return bytesConcat([]any{"Unresolved symbols (", alStr(tot), "): ", prev, more})
}

// Pass 2b: Per-object and split-slice relocation patching (local bit31 or packed external VA index)
// Resolve a local relocation from its section VA, or index the packed external VA table directly.
func xalResolveTarget(tc int64, baseVas []int64, vasBin string) any {
	if (tc >= 2147483648) {
		bva := alAt(baseVas, (alShr(tc, 29) & 3))
		if (bva == 0) {
			return nil
		} else {
			return alWrap((bva + (tc & 536870911)))
		}
	} else if (tc < alShr(alLen(vasBin), 3)) {
		return bytesU64At(vasBin, alWrap(alShl(tc, 3)))
	} else {
		panic("Relocation symbol index out of bounds")
	}
}

// Apply sorted x86-64 PC-relative relocations. The bias translates object offsets into a job's text slice.
func xalPatchTextLoop(tbytes string, tlim int64, pcBase int64, relBin string, pos int64, rend int64, baseVas []int64, vasBin string, bias int64, prev int64, chunks XalStrlist, objId string) []any {
	if (pos >= rend) {
		c2 := func() any { if (prev < tlim) { return alCons(alSub(tbytes, prev, tlim), chunks) }; return chunks }()
		return []any{bytesConcat(reverse(c2)), nil}
	} else {
		relOff := alWrap((bytesU32At(relBin, pos) - bias))
		end := alWrap((relOff + 4))
		if (end > tlim) {
			return []any{nil, alCat("Object ", objId, ": TEXT_REL32 offset out of range")}
		} else if (relOff < prev) {
			return []any{nil, alCat("Object ", objId, ": overlapping or unsorted TEXT_REL32")}
		} else {
			tc := bytesU32At(relBin, alWrap((pos + 4)))
			tva := xalResolveTarget(tc, baseVas, vasBin)
			if (tva == nil) {
				return []any{nil, alCat("Object ", objId, ": local relocation targets unallocated section")}
			} else {
				rel := alWrap((tva - alWrap((pcBase + relOff))))
				if ((rel < -2147483648) || (rel > 2147483647)) {
					return []any{nil, alCat("Object ", objId, ": TEXT_REL32 overflow")}
				} else {
					c1 := func() any { if (relOff > prev) { return alCons(alSub(tbytes, prev, relOff), chunks) }; return chunks }()
					c2 := alCons(bytesU32(rel), c1)
					return xalPatchTextLoop(
						tbytes,
						tlim,
						pcBase,
						relBin,
						alWrap((pos + 8)),
						rend,
						baseVas,
						vasBin,
						bias,
						end,
						c2,
						objId,
					)
				}
			}
		}
	}
}

// Apply sorted AArch64 relocations (CALL26/JUMP26 with veneers, ADRP+ADD ADR21, and ABS64) to a .text slice.
func xalPatchTextA64Loop(tbytes string, tlim int64, textVa int64, relBin string, pos int64, rend int64, baseVas []int64, vasBin string, veneerMap any, thresh int64, bias int64, prev int64, chunks XalStrlist, objId string) []any {
	if (pos >= rend) {
		c2 := func() any { if (prev < tlim) { return alCons(alSub(tbytes, prev, tlim), chunks) }; return chunks }()
		return []any{bytesConcat(reverse(c2)), nil}
	} else {
		rawOff := bytesU32At(relBin, pos)
		kind := alShr(rawOff, 29)
		relOff := alWrap(((rawOff & 536870911) - bias))
		end := alWrap((relOff + func() any { if (kind >= 2) { return 8 }; return 4 }()))
		if (kind > 3) {
			return []any{nil, alCat("Object ", objId, ": unknown AArch64 relocation kind")}
		} else if ((kind < 3) && (!(((rawOff & 536870911) & 3) == 0))) {
			return []any{nil, alCat("Object ", objId, ": unaligned AArch64 text relocation")}
		} else if (end > tlim) {
			return []any{nil, alCat("Object ", objId, ": AArch64 text relocation offset out of range")}
		} else if (relOff < prev) {
			return []any{nil, alCat("Object ", objId, ": overlapping or unsorted AArch64 text relocation")}
		} else {
			tc := bytesU32At(relBin, alWrap((pos + 4)))
			tva := xalResolveTarget(tc, baseVas, vasBin)
			if (tva == nil) {
				return []any{nil, alCat("Object ", objId, ": local relocation targets unallocated section")}
			} else {
				pc := alWrap((textVa + relOff))
				c1 := func() any { if (relOff > prev) { return alCons(alSub(tbytes, prev, relOff), chunks) }; return chunks }()
				if (kind < 2) {
					rawD := alWrap((tva - pc))
					useV := xalA64OutsideThresh(rawD, thresh)
					effTva := func() any { if alTruthy(useV) { return alAnd(veneerMap, func() any { return alGet(veneerMap, tva) }) }; return tva }()
					if (effTva == nil) {
						return []any{nil, alCat("Object ", objId, ": missing AArch64 veneer for target")}
					} else {
						delta := func() any { if alTruthy(useV) { return alWrap((effTva - pc)) }; return rawD }()
						if ((!((delta & 3) == 0)) || (delta < -134217728) || (delta > 134217724)) {
							return []any{nil, alCat("Object ", objId, ": AArch64 CALL26/JUMP26 overflow")}
						} else {
							baseOp := func() any { if (kind == 0) { return 2483027968 }; return 335544320 }()
							word := (baseOp | (alShr(delta, 2) & 67108863))
							c2 := alCons(bytesU32(word), c1)
							return xalPatchTextA64Loop(
								tbytes,
								tlim,
								textVa,
								relBin,
								alWrap((pos + 8)),
								rend,
								baseVas,
								vasBin,
								veneerMap,
								thresh,
								bias,
								end,
								c2,
								objId,
							)
						}
					}
				} else if (kind == 2) {
					w0 := bytesU32At(tbytes, relOff)
					w1 := bytesU32At(tbytes, alWrap((relOff + 4)))
					rd := (w0 & 31)
					if (!(((w0 & 2667577344) == 2415919104) &&
						((w1 & 4290772992) == 2432696320) &&
						((w1 & 31) == rd) &&
						((alShr(w1, 5) & 31) == rd) &&
						(!(rd == 31)))) {
						return []any{nil, alCat("Object ", objId, ": invalid AArch64 ADR21 template or rd=31")}
					} else {
						pdelta := alWrap((alShr(tva, 12) - alShr(pc, 12)))
						if ((pdelta < -1048576) || (pdelta > 1048575)) {
							return []any{nil, alCat("Object ", objId, ": AArch64 ADR21 overflow")}
						} else {
							immlo := (pdelta & 3)
							immhi := (alShr(pdelta, 2) & 524287)
							adrpW := (2415919104 | (alWrap(alShl(immlo, 29)) | (alWrap(alShl(immhi, 5)) | rd)))
							lo12 := (tva & 4095)
							addW := (2432696320 | (alWrap(alShl(lo12, 10)) | (alWrap(alShl(rd, 5)) | rd)))
							c2 := alCons(alCat(bytesU32(adrpW), bytesU32(addW)), c1)
							return xalPatchTextA64Loop(
								tbytes,
								tlim,
								textVa,
								relBin,
								alWrap((pos + 8)),
								rend,
								baseVas,
								vasBin,
								veneerMap,
								thresh,
								bias,
								end,
								c2,
								objId,
							)
						}
					}
				} else {
					c2 := alCons(bytesU64(tva), c1)
					return xalPatchTextA64Loop(
						tbytes,
						tlim,
						textVa,
						relBin,
						alWrap((pos + 8)),
						rend,
						baseVas,
						vasBin,
						veneerMap,
						thresh,
						bias,
						end,
						c2,
						objId,
					)
				}
			}
		}
	}
}

// Apply sorted 64-bit absolute relocations (CDATA_REL64) to a .cdata buffer.
func xalPatchCdataLoop(cbytes string, clen int64, relBin string, pos int64, rlen int64, baseVas []int64, vasBin string, prev int64, chunks XalStrlist, objId string) []any {
	if (pos >= rlen) {
		c2 := func() any { if (prev < clen) { return alCons(alSub(cbytes, prev, clen), chunks) }; return chunks }()
		return []any{bytesConcat(reverse(c2)), nil}
	} else {
		relOff := bytesU32At(relBin, pos)
		tc := bytesU32At(relBin, alWrap((pos + 4)))
		if ((relOff < 0) || (alWrap((relOff + 8)) > clen)) {
			return []any{nil, alCat("Object ", objId, ": CDATA_REL64 offset out of range")}
		} else if (relOff < prev) {
			return []any{nil, alCat("Object ", objId, ": overlapping or unsorted CDATA_REL64")}
		} else {
			tva := xalResolveTarget(tc, baseVas, vasBin)
			if (tva == nil) {
				return []any{nil, alCat("Object ", objId, ": local relocation targets unallocated section")}
			} else {
				c1 := func() any { if (relOff > prev) { return alCons(alSub(cbytes, prev, relOff), chunks) }; return chunks }()
				c2 := alCons(bytesU64(tva), c1)
				return xalPatchCdataLoop(
					cbytes,
					clen,
					relBin,
					alWrap((pos + 8)),
					rlen,
					baseVas,
					vasBin,
					alWrap((relOff + 8)),
					c2,
					objId,
				)
			}
		}
	}
}

// Patch a job's private .text slice using object-relative relocation offsets and the original section bases.
func xalPatchJobText(tb string, tr string, rstart int64, rend int64, bias int64, bvas []int64, vasBin string, a64Cfg any, oid string) []any {
	if (rstart == rend) {
		return []any{tb, nil}
	} else {
		textVa := alWrap((alAt(bvas, 0) + bias))
		tlim := alLen(tb)
		if alTruthy(a64Cfg) {
			return xalPatchTextA64Loop(
				tb,
				tlim,
				textVa,
				tr,
				rstart,
				rend,
				bvas,
				vasBin,
				alAt(a64Cfg, 0),
				alAt(a64Cfg, 1),
				bias,
				0,
				nil,
				oid,
			)
		} else {
			return xalPatchTextLoop(
				tb,
				tlim,
				alWrap((textVa + 4)),
				tr,
				rstart,
				rend,
				bvas,
				vasBin,
				bias,
				0,
				nil,
				oid,
			)
		}
	}
}

// Patch job vec (11 slots):
// kind=0 (whole obj): #(0 idx tb tr cb cr bvas vbin oid work-size a64-cfg)
// kind=1 (text slice): #(1 key tb tr (vec text-bias r0 r1) nil bvas vbin oid work-size a64-cfg)
// kind=2 (cdata only): #(2 key nil nil cb cr bvas vbin oid work-size a64-cfg)
// Execute one relocation-patching job (whole object, split .text slice, or .cdata-only) inside a temporary arena.
func xalExecPatchJob(job []any) []any {
	// with-arena
	kind := alAt(job, 0)
	key := alAt(job, 1)
	bvas := alAt(job, 6)
	vasBin := alAt(job, 7)
	_vasCheck := func() any { if ((alLen(vasBin) & 7) == 0) { return nil }; return func() any { panic("Truncated u64 table") }() }()
	oid := alAt(job, 8)
	a64Cfg := alVecGetOr(job, 10, nil)
	if (kind == 0) {
		tb := alAt(job, 2)
		tr := alAt(job, 3)
		cb := alAt(job, 4)
		cr := alAt(job, 5)
		ptRes := xalPatchJobText(tb, tr, 0, alLen(tr), 0, bvas, vasBin, a64Cfg, oid)
		if alTruthy(alAt(ptRes, 1)) {
			return []any{alSym("err"), key, alAt(ptRes, 1)}
		} else {
			pcRes := func() any { if (alLen(cr) == 0) { return []any{cb, nil} }; return xalPatchCdataLoop(cb, alLen(cb), cr, 0, alLen(cr), bvas, vasBin, 0, nil, oid) }()
			if alTruthy(alAt(pcRes, 1)) {
				return []any{alSym("err"), key, alAt(pcRes, 1)}
			} else {
				return []any{alSym("ok"), key, alCons(alAt(ptRes, 0), alAt(pcRes, 0))}
			}
		}
	} else if (kind == 1) {
		tb := alAt(job, 2)
		tr := alAt(job, 3)
		rng := alAt(job, 4)
		ptRes := xalPatchJobText(tb, tr, alAt(rng, 1), alAt(rng, 2), alAt(rng, 0), bvas, vasBin, a64Cfg, oid)
		if alTruthy(alAt(ptRes, 1)) {
			return []any{alSym("err"), key, alAt(ptRes, 1)}
		} else {
			return []any{alSym("ok"), key, alAt(ptRes, 0)}
		}
	} else {
		cb := alAt(job, 4)
		cr := alAt(job, 5)
		pcRes := xalPatchCdataLoop(cb, alLen(cb), cr, 0, alLen(cr), bvas, vasBin, 0, nil, oid)
		if alTruthy(alAt(pcRes, 1)) {
			return []any{alSym("err"), key, alAt(pcRes, 1)}
		} else {
			return []any{alSym("ok"), key, alAt(pcRes, 0)}
		}
	}
}

// Actor worker loop receiving relocation patch jobs and returning tagged patched byte chunks until nil shutdown.
// !caps: !actors
func xalPatchWorkerLoop(parent AlPid[any]) any {
	cont := func() any {
		__xar_msg := alRecv() // recv-match
		if (__xar_msg == nil) {
			return nil
		}
		job := __xar_msg
		_ = job
		send(parent, alCons(self(), xalExecPatchJob(job)))
		return true
	}()
	if alTruthy(cont) {
		return xalPatchWorkerLoop(parent)
	} else {
		return nil
	}
}

// Coordinator loop collecting parallel relocation patch results and draining workers cleanly on completion or error.
// !caps: !actors
func xalPatchPoolLoop(remJobs XalVeclist, pending int64, pmap map[int64]any, firstErr any) (any, any) {
	if (pending <= 0) {
		return pmap, firstErr
	} else {
		wrap := recv()
		wpid := alHead(wrap)
		res := alTail(wrap)
		tag := alAt(res, 0)
		key := alAt(res, 1)
		npmap := func() any { if alEq(tag, alSym("ok")) { return alPut(pmap, key, alAt(res, 2)) }; return pmap }()
		nerr := func() any { if (alEq(tag, alSym("err")) && (firstErr == nil)) { return alAt(res, 2) }; return firstErr }()
		if ((remJobs == nil) || alTruthy(nerr)) {
			send(wpid, nil)
			return xalPatchPoolLoop(remJobs, alWrap((pending - 1)), npmap, nerr)
		} else {
			send(wpid, alHead(remJobs))
			return xalPatchPoolLoop(alTail(remJobs), pending, npmap, nerr)
		}
	}
}

// Run relocation patch jobs sequentially when workers <= 1 or only one job exists.
func xalPatchSeqLoop(jobs XalVeclist, pmap map[int64]any) (any, any) {
	if (jobs == nil) {
		return pmap, nil
	} else {
		res := xalExecPatchJob(alHead(jobs))
		if alEq(alAt(res, 0), alSym("err")) {
			return nil, alAt(res, 2)
		} else {
			return xalPatchSeqLoop(alTail(jobs), alPut(pmap, alAt(res, 1), alAt(res, 2)))
		}
	}
}

// Spawn n actor workers for parallel relocation patching.
// !caps: !actors
func xalSpawnPatchWorkers(parent AlPid[any], n int64, acc []AlPid[any]) []AlPid[any] {
	if (n <= 0) {
		return acc
	} else {
		return xalSpawnPatchWorkers(
			parent,
			alWrap((n - 1)),
			alCons(spawn(xalPatchWorkerLoop, []any{parent}), acc),
		)
	}
}

// Sum relocation work bytes across patch jobs to avoid actor-spawn overhead on small links.
func xalSumPatchWork(jobs XalVeclist, acc int64) int64 {
	if (jobs == nil) {
		return acc
	} else {
		return xalSumPatchWork(alTail(jobs), alWrap((acc + alAt(alHead(jobs), 9))))
	}
}

// Execute relocation patch jobs sequentially for small links (<256 KiB reloc work) or across a work-stealing LPT actor pool.
// !caps: !actors
func xalRunPatchJobs(jobs XalVeclist, workers int64) any {
	if (jobs == nil) {
		return alValues(map[any]any{}, nil)
	} else if ((workers <= 1) || (alTail(jobs) == nil) || (xalSumPatchWork(jobs, 0) < 262144)) {
		return xalPatchSeqLoop(jobs, map[any]any{})
	} else {
		sorted := xalSortVdesc(jobs, 9)
		nw := xalMin2(workers, xalListLen(sorted))
		pids := xalSpawnPatchWorkers(self(), nw, nil)
		rem, pend := xalDispatchInit(pids, sorted, 0)
		return xalPatchPoolLoop(rem, pend, map[any]any{}, nil)
	}
}

// Split huge .text (>= 32KB rel32 = 4096 relocs) into 4 parallel slices across workers!
func xalBuildPatchJobs(iobjs []XalIdxobjpair, toffsMap XalIdxintmap, gvaMap XalIdxintmap, mvaMap XalIdxintmap, cvaMap XalIdxintmap, vasMap XalIdxstrmap, workers int64, a64Cfg any, acc XalVeclist) XalVeclist {
	if (iobjs == nil) {
		return reverse(acc)
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		tr := alAt(obj, 11)
		cr := alAt(obj, 12)
		trlen := alLen(tr)
		crlen := alLen(cr)
		work := alWrap((trlen + crlen))
		if (work == 0) {
			return xalBuildPatchJobs(alTail(iobjs), toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, acc)
		} else {
			bvas := []any{
				alWrap((4194304 + alGet(toffsMap, idx))),
				alGet(gvaMap, idx),
				alGet(mvaMap, idx),
				alGet(cvaMap, idx),
			}
			tb := alAt(obj, 3)
			cb := alAt(obj, 6)
			vbin := alGet(vasMap, idx)
			oid := alAt(obj, 0)
			basek := alWrap(alShl(idx, 3))
			jobA64 := func() any { if alTruthy(a64Cfg) { return []any{alGet(alAt(a64Cfg, 0), idx), alAt(a64Cfg, 1)} }; return nil }()
			if ((workers > 1) && (trlen >= 32768)) {
				tlen := alLen(tb)
				q1 := (alShr(trlen, 2) & -8)
				q2 := (alShr(trlen, 1) & -8)
				q3 := (alWrap((q2 + q1)) & -8)
				r1 := xalReadU32At(tr, q1)
				r2 := xalReadU32At(tr, q2)
				r3 := xalReadU32At(tr, q3)
				o1 := func() any { if alTruthy(a64Cfg) { return (r1 & 536870911) }; return r1 }()
				o2 := func() any { if alTruthy(a64Cfg) { return (r2 & 536870911) }; return r2 }()
				o3 := func() any { if alTruthy(a64Cfg) { return (r3 & 536870911) }; return r3 }()
				if ((o1 <= o2) && (o2 <= o3) && (o3 <= tlen)) {
					j0 := []any{
						1,
						alWrap((basek + 1)),
						alSub(tb, 0, o1),
						alSub(tr, 0, q1),
						[]any{0, 0, q1},
						nil,
						bvas,
						vbin,
						oid,
						q1,
						jobA64,
					}
					j1 := []any{
						1,
						alWrap((basek + 2)),
						alSub(tb, o1, o2),
						alSub(tr, q1, q2),
						[]any{o1, 0, alWrap((q2 - q1))},
						nil,
						bvas,
						vbin,
						oid,
						alWrap((q2 - q1)),
						jobA64,
					}
					j2 := []any{
						1,
						alWrap((basek + 3)),
						alSub(tb, o2, o3),
						alSub(tr, q2, q3),
						[]any{o2, 0, alWrap((q3 - q2))},
						nil,
						bvas,
						vbin,
						oid,
						alWrap((q3 - q2)),
						jobA64,
					}
					j3 := []any{
						1,
						alWrap((basek + 4)),
						alSub(tb, o3, tlen),
						alSub(tr, q3, trlen),
						[]any{o3, 0, alWrap((trlen - q3))},
						nil,
						bvas,
						vbin,
						oid,
						alWrap((trlen - q3)),
						jobA64,
					}
					a1 := alCons(j3, alCons(j2, alCons(j1, alCons(j0, acc))))
					a2 := func() any { if (crlen > 0) { return alCons([]any{2, alWrap((basek + 5)), nil, nil, cb, cr, bvas, vbin, oid, crlen, jobA64}, a1) }; return a1 }()
					return xalBuildPatchJobs(alTail(iobjs), toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, a2)
				} else {
					job := []any{0, basek, tb, tr, cb, cr, bvas, vbin, oid, work, jobA64}
					return xalBuildPatchJobs(
						alTail(iobjs),
						toffsMap,
						gvaMap,
						mvaMap,
						cvaMap,
						vasMap,
						workers,
						a64Cfg,
						alCons(job, acc),
					)
				}
			} else {
				job := []any{0, basek, tb, tr, cb, cr, bvas, vbin, oid, work, jobA64}
				return xalBuildPatchJobs(
					alTail(iobjs),
					toffsMap,
					gvaMap,
					mvaMap,
					cvaMap,
					vasMap,
					workers,
					a64Cfg,
					alCons(job, acc),
				)
			}
		}
	}
}

// Final chunk assembly helpers (only ~250 whole-section chunks!)
// Assemble aligned patched .text buffers (reassembling 4-way split slices) and AArch64 veneer islands in order.
func xalEmitTextsPatched(iobjs []XalIdxobjpair, toffsMap XalIdxintmap, curOff int64, pmap map[int64]any, isA64 bool, objVlists any, chunks XalStrlist) (any, any) {
	if (iobjs == nil) {
		return curOff, chunks
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		objOff := alGet(toffsMap, idx)
		pad := alWrap((objOff - curOff))
		c0 := func() any { if (pad > 0) { return alCons(func() any { if alTruthy(isA64) { return xalA64Nops(pad) }; return xalNops(pad) }(), chunks) }; return chunks }()
		basek := alWrap(alShl(idx, 3))
		s0 := pmap[alWrap((basek + 1))]
		tlen := alLen(alAt(obj, 3))
		c1 := func() any {
			if alTruthy(s0) {
				s1 := pmap[alWrap((basek + 2))]
				s2 := pmap[alWrap((basek + 3))]
				s3 := pmap[alWrap((basek + 4))]
				return alCons(s3, alCons(s2, alCons(s1, alCons(s0, c0))))
			} else {
				pr := pmap[basek]
				tb := func() any { if alTruthy(pr) { return alHead(pr) }; return alAt(obj, 3) }()
				if (tlen > 0) {
					return alCons(tb, c0)
				} else {
					return c0
				}
			}
		}()
		endOff := alWrap((objOff + tlen))
		vlist := alAnd(
			isA64,
			func() any {
				return alAnd(objVlists, func() any { return alGet(objVlists, idx) })
			},
		)
		if alTruthy(vlist) {
			toffV, c2 := xalEmitA64Veneers(vlist, endOff, c1)
			return xalEmitTextsPatched(alTail(iobjs), toffsMap, toffV, pmap, isA64, objVlists, c2)
		} else {
			return xalEmitTextsPatched(alTail(iobjs), toffsMap, endOff, pmap, isA64, objVlists, c1)
		}
	}
}

// Emit x86-64 relative CALL instructions for each unit init routine followed by leave/ret in xa_init_program.
func xalEmitInitCalls(initSyms XalStrlist, curOff int64, symVa XalIntmap, chunks XalStrlist) (any, any, any) {
	if (initSyms == nil) {
		return alWrap((curOff + 2)), alCons(xalBytesOf([]any{201, 195}), chunks), nil
	} else {
		isym := alHead(initSyms)
		tva := alGet(symVa, isym)
		rel := alWrap((tva - alWrap((4194304 + alWrap((curOff + 5))))))
		if ((rel < -2147483648) || (rel > 2147483647)) {
			return 0, nil, alCat("xa_init_program TEXT_REL32 overflow for ", isym)
		} else {
			return xalEmitInitCalls(
				alTail(initSyms),
				alWrap((curOff + 5)),
				symVa,
				alCons(bytesU32(rel), alCons(bytesByte(232), chunks)),
			)
		}
	}
}

// Emit AArch64 BL calls (via veneers when out of range) for each unit init routine plus epilogue in xa_init_program.
func xalEmitInitCallsA64(initSyms XalStrlist, curOff int64, symVa XalIntmap, veneerMap any, veneerThresh int64, chunks XalStrlist) (any, any, any) {
	if (initSyms == nil) {
		c1 := alCons(bytesU32(3596551104), alCons(bytesU32(2831252477), alCons(bytesU32(2432697279), chunks)))
		return alWrap((curOff + 12)), c1, nil
	} else {
		isym := alHead(initSyms)
		tva := alGet(symVa, isym)
		pc := alWrap((4194304 + curOff))
		rawD := alWrap((tva - pc))
		absD := func() any { if (rawD < 0) { return alWrap((0 - rawD)) }; return rawD }()
		useV := (absD >= veneerThresh)
		effTva := func() any { if alTruthy(useV) { return alAnd(veneerMap, func() any { return alGet(veneerMap, tva) }) }; return tva }()
		if (effTva == nil) {
			return 0, nil, alCat("xa_init_program AArch64 veneer missing for ", isym)
		} else {
			delta := alWrap((effTva - pc))
			if ((!((delta & 3) == 0)) || (delta < -134217728) || (delta > 134217724)) {
				return 0, nil, alCat("xa_init_program AArch64 CALL26 overflow for ", isym)
			} else {
				word := (2483027968 | (alShr(delta, 2) & 67108863))
				return xalEmitInitCallsA64(
					alTail(initSyms),
					alWrap((curOff + 4)),
					symVa,
					veneerMap,
					veneerThresh,
					alCons(bytesU32(word), chunks),
				)
			}
		}
	}
}

// Emit 16-byte AArch64 x16 absolute-branch veneer trampolines (movz/movk/movk/br x16) for each target VA.
func xalEmitA64Veneers(tvas XalIntlist, curOff int64, chunks XalStrlist) (any, any) {
	if (tvas == nil) {
		return curOff, chunks
	} else {
		tva := alHead(tvas)
		w0 := (3531603984 | alWrap(alShl((tva & 65535), 5)))
		w1 := (4070572048 | alWrap(alShl((alShr(tva, 16) & 65535), 5)))
		w2 := (4072669200 | alWrap(alShl((alShr(tva, 32) & 65535), 5)))
		w3 := 3592356352
		c1 := alCons(bytesU32(w3), alCons(bytesU32(w2), alCons(bytesU32(w1), alCons(bytesU32(w0), chunks))))
		return xalEmitA64Veneers(alTail(tvas), alWrap((curOff + 16)), c1)
	}
}

// Assemble 8-byte-aligned patched .cdata sections into the ELF data segment chunk list.
func xalEmitCdatasPatched(iobjs []XalIdxobjpair, curDlen int64, pmap map[int64]any, chunks XalStrlist) (any, any) {
	if (iobjs == nil) {
		return curDlen, chunks
	} else {
		pair := alHead(iobjs)
		idx := alHead(pair)
		obj := alTail(pair)
		basek := alWrap(alShl(idx, 3))
		cOnly := pmap[alWrap((basek + 5))]
		pr := func() any { if alTruthy(cOnly) { return nil }; return pmap[basek] }()
		cb := func() any {
			if alTruthy(cOnly) {
				return cOnly
			} else if alTruthy(pr) {
				return alTail(pr)
			} else {
				return alAt(obj, 6)
			}
		}()
		clen := alLen(cb)
		cdefs := alAt(obj, 10)
		crels := alAt(obj, 12)
		xdefs := alAt(obj, 15)
		if ((clen == 0) && (alLen(cdefs) == 0) && (alLen(xdefs) == 0) && (alLen(crels) == 0)) {
			return xalEmitCdatasPatched(alTail(iobjs), curDlen, pmap, chunks)
		} else {
			pad := xalAlignPad(curDlen, 8)
			c0 := func() any { if (pad > 0) { return alCons(xalZeros(pad), chunks) }; return chunks }()
			c1 := func() any { if (clen > 0) { return alCons(cb, c0) }; return c0 }()
			return xalEmitCdatasPatched(alTail(iobjs), alWrap((curDlen + alWrap((pad + clen)))), pmap, c1)
		}
	}
}

// Assemble 8-byte-aligned .gdata or .mdata sections into the ELF data segment chunk list.
func xalEmitGmdatas(iobjs []XalIdxobjpair, byteSlot int64, defSlot int64, curDlen int64, chunks XalStrlist) (any, any) {
	if (iobjs == nil) {
		return curDlen, chunks
	} else {
		obj := alTail(alHead(iobjs))
		b := alAt(obj, byteSlot)
		blen := alLen(b)
		defs := alAt(obj, defSlot)
		if ((blen == 0) && (alLen(defs) == 0)) {
			return xalEmitGmdatas(alTail(iobjs), byteSlot, defSlot, curDlen, chunks)
		} else {
			pad := xalAlignPad(curDlen, 8)
			c0 := func() any { if (pad > 0) { return alCons(xalZeros(pad), chunks) }; return chunks }()
			c1 := func() any { if (blen > 0) { return alCons(b, c0) }; return c0 }()
			return xalEmitGmdatas(alTail(iobjs), byteSlot, defSlot, alWrap((curDlen + alWrap((pad + blen)))), c1)
		}
	}
}

// Sum total packed 8-byte relocation entries across all objects for link statistics.
func xalCountRelsLoop(objs XalVeclist, slot int64, acc int64) int64 {
	if (objs == nil) {
		return acc
	} else {
		return xalCountRelsLoop(alTail(objs), slot, alWrap((acc + alShr(alLen(alAt(alHead(objs), slot)), 3))))
	}
}

// Unpack one object's UNIQ_EXPORT or CAP_EXPORT binary table into a global fn -> (owner-idx . mask) map.
func xalCollectAllUexpBin(bin string, pos int64, n int64, oi int64, mp XalUniqownermaskmap) XalUniqownermaskmap {
	if (pos >= n) {
		return mp
	} else {
		nm, p1 := xalReadStrAt(bin, pos)
		um := xalReadU64At(bin, p1)
		return xalCollectAllUexpBin(bin, alWrap((p1 + 8)), n, oi, alPut(mp, nm, alCons(oi, um)))
	}
}

// Collect all exported !unique parameter bitmasks across all linked objects.
func xalCollectAllUexp(iobjs []XalIdxobjpair, mp XalUniqownermaskmap) XalUniqownermaskmap {
	if (iobjs == nil) {
		return mp
	} else {
		pair := alHead(iobjs)
		oi := alHead(pair)
		ue := alAt(alTail(pair), 16)
		ulen := alLen(ue)
		return xalCollectAllUexp(
			alTail(iobjs),
			func() any { if (ulen == 0) { return mp }; return xalCollectAllUexpBin(ue, 0, ulen, oi, mp) }(),
		)
	}
}

// Return the base name without a trailing '$u' unchecked-entry suffix, or nil if absent.
func xalOptStripU(s string) any {
	n := alLen(s)
	if ((n >= 3) && alTruthy(stringEqAt(s, alWrap((n - 2)), "$u"))) {
		return alSub(s, 0, alWrap((n - 2)))
	} else {
		return nil
	}
}

// Classify a relocation symbol as #(kind raw stripped-or-nil); closures never strip '$u' so '*$u' names cannot evade checks.
func xalParseRelSym(sym string) any {
	n := alLen(sym)
	if ((n >= 5) && alTruthy(stringEqAt(sym, 0, "xfn:"))) {
		raw := stringDowncase(alSub(sym, 4, n))
		return []any{alSym("fn"), raw, xalOptStripU(raw)}
	} else if ((n >= 7) && alTruthy(stringEqAt(sym, 0, "xa_fn_"))) {
		raw := stringDowncase(alSub(sym, 6, n))
		return []any{alSym("fn"), raw, xalOptStripU(raw)}
	} else if ((n >= 6) && alTruthy(stringEqAt(sym, 0, "xclo:"))) {
		return []any{alSym("clo"), stringDowncase(alSub(sym, 5, n)), nil}
	} else if ((n >= 8) && alTruthy(stringEqAt(sym, 0, "xa_clo_"))) {
		return []any{alSym("clo"), stringDowncase(alSub(sym, 7, n)), nil}
	} else {
		return nil
	}
}

// Verify one candidate function name against global UNIQ_EXPORT masks and the caller's UNIQ_CHECKED set.
func xalCheckOneUniq(kind AlSym, fn string, oi int64, objUchk XalIntmap, allUexp XalOwnermaskmap, ownUexp XalIntmap) any {
	exp := alGet(allUexp, fn)
	if (exp == nil) {
		return nil
	} else if ((stringFind(fn, "__xat_", 0) >= 0) && alHas(ownUexp, fn) && (!(alEq(kind, alSym("clo"))))) {
		return nil
	} else if alEq(kind, alSym("clo")) {
		return alCat("Link error: !unique function ", fn, " cannot escape as closure across .xao2")
	} else if (!(alHead(exp) == oi)) {
		want := alTail(exp)
		got := alGet(objUchk, fn)
		if (alTruthy(got) && (got == want)) {
			return nil
		} else {
			return alCat("Link error: cross-unit !unique contract mismatch for ", fn)
		}
	} else {
		return nil
	}
}

// Enforce that no !unique function escapes as a cross-unit closure and that every cross-unit caller matches UNIQ_EXPORT.
func xalCheckObjUniqRels(rbin string, pos int64, n int64, oi int64, objUchk XalIntmap, allUexp XalOwnermaskmap, ownUexp XalIntmap) any {
	if (pos >= n) {
		return nil
	} else {
		sym, npos := xalReadStrAt(rbin, pos)
		parsed := xalParseRelSym(sym)
		if (parsed == nil) {
			return xalCheckObjUniqRels(rbin, npos, n, oi, objUchk, allUexp, ownUexp)
		} else {
			kind := alAt(parsed, 0)
			raw := alAt(parsed, 1)
			alt := alAt(parsed, 2)
			e1 := xalCheckOneUniq(kind, raw, oi, objUchk, allUexp, ownUexp)
			if alTruthy(e1) {
				return e1
			} else {
				e2 := func() any { if alTruthy(alt) { return xalCheckOneUniq(kind, alt, oi, objUchk, allUexp, ownUexp) }; return nil }()
				if alTruthy(e2) {
					return e2
				} else {
					return xalCheckObjUniqRels(rbin, npos, n, oi, objUchk, allUexp, ownUexp)
				}
			}
		}
	}
}

// Full XIF1 `abi-entry` link check (worker alias owners and the shape of every relocation against one), owned by the
// W13-C shard xa-xao-abi-entry-verify-links; returns the first diagnostic or nil.
func xalVerifyAbiRels(iobjs []XalIdxobjpair, isA64 bool) any {
	return xaXaoAbiEntryVerifyLinks(iobjs, isA64)
}

// Verify !unique contract consistency for every object's external relocations.
func xalVerifyUniqLinksLoop(iobjs []XalIdxobjpair, allUexp XalOwnermaskmap) any {
	if (iobjs == nil) {
		return nil
	} else {
		pair := alHead(iobjs)
		oi := alHead(pair)
		obj := alTail(pair)
		rbin := alAt(obj, 13)
		rlen := alLen(rbin)
		if (rlen == 0) {
			return xalVerifyUniqLinksLoop(alTail(iobjs), allUexp)
		} else {
			objUchk := xalUnpackU64Map(alAt(obj, 17))
			err := xalCheckObjUniqRels(rbin, 0, rlen, oi, objUchk, allUexp, xalUnpackU64Map(alAt(obj, 16)))
			if alTruthy(err) {
				return err
			} else {
				return xalVerifyUniqLinksLoop(alTail(iobjs), allUexp)
			}
		}
	}
}

// Run cross-unit !unique contract and non-escaping closure verification across all linked XaoObjects.
func xalVerifyUniqLinks(iobjs []XalIdxobjpair) any {
	// with-arena
	allUexp := xalCollectAllUexp(iobjs, map[any]any{})
	if (alLen(allUexp) == 0) {
		return nil
	} else {
		return xalVerifyUniqLinksLoop(iobjs, allUexp)
	}
}

// Aggregate all CAP_EXPORT masks plus global EFF_ESCAPE and PURE_IND_CALL flags across all linked objects.
func xalCollectCapInfo(iobjs []XalIdxobjpair, allCexp XalUniqownermaskmap, anyEe bool, anyPic bool) []any {
	if (iobjs == nil) {
		return []any{allCexp, anyEe, anyPic}
	} else {
		pair := alHead(iobjs)
		oi := alHead(pair)
		obj := alTail(pair)
		ce := alAt(obj, 18)
		clen := alLen(ce)
		var nce XalUniqownermaskmap = func() any { if (clen == 0) { return allCexp }; return xalCollectAllUexpBin(ce, 0, clen, oi, allCexp) }()
		nee := alOr(anyEe, func() any { return alAt(obj, 20) })
		npic := alOr(anyPic, func() any { return alAt(obj, 21) })
		return xalCollectCapInfo(alTail(iobjs), nce, nee, npic)
	}
}

// Verify one external call or closure reference against the global CAP_EXPORT masks. A cross-unit reference must
// carry the target's exact mask in CAP_CHECKED (the unit was compiled against it, so the effect was charged), and a
// CAP_CHECKED word built from undefined bits fails closed before any ownership test. Whether a closure escapes is
// the compiler's per-unit decision, exported as EFF_ESCAPE for the global EFF_ESCAPE/PURE_IND_CALL rule: a closure
// passed to a typed-effect `(fn ... eff)` parameter or used as a `spawn` target is charged to its caller like a
// direct call (the callee flags any escape of it), so it needs neither EFF_ESCAPE nor !dyn, exactly as in a
// whole-program build. An effectful closure taken without a CAP_CHECKED entry or EFF_ESCAPE flag is an unaccounted
// escape and fails closed.
func xalCheckOneCap(kind AlSym, fn string, oi int64, objEe bool, objCchk XalIntmap, allCexp XalOwnermaskmap, ownCexp XalIntmap) any {
	exp := alGet(allCexp, fn)
	raw := alGet(objCchk, fn)
	if ((!(raw == nil)) && (!alTruthy(xalCchkMaskValidP(raw)))) {
		return alCat("Link error: invalid CAP_CHECKED mask for ", fn)
	} else if ((exp == nil) || (alHead(exp) == oi)) {
		return nil
	} else if ((stringFind(fn, "__xat_", 0) >= 0) && alHas(ownCexp, fn)) {
		return nil
	} else {
		cmask := alTail(exp)
		got := func() any { if (raw == nil) { return nil }; return (raw & 65535) }()
		if alEqual(got, cmask) {
			return nil
		} else if (alEq(kind, alSym("clo")) && (got == nil) && (!alTruthy(objEe)) && (cmask > 0)) {
			return alCat("Link error: effectful function ", fn, " cannot escape as closure across .xao2 without !dyn")
		} else {
			return alCat("Link error: cross-unit capability mismatch for ", fn)
		}
	}
}

// Verify cross-unit capability masks and reject effectful closure escapes without !dyn.
func xalCheckObjCapRels(rbin string, pos int64, n int64, oi int64, objEe bool, objCchk XalIntmap, allCexp XalOwnermaskmap, ownCexp XalIntmap) any {
	if (pos >= n) {
		return nil
	} else {
		sym, npos := xalReadStrAt(rbin, pos)
		parsed := xalParseRelSym(sym)
		if (parsed == nil) {
			return xalCheckObjCapRels(rbin, npos, n, oi, objEe, objCchk, allCexp, ownCexp)
		} else {
			kind := alAt(parsed, 0)
			raw := alAt(parsed, 1)
			alt := alAt(parsed, 2)
			e1 := xalCheckOneCap(kind, raw, oi, objEe, objCchk, allCexp, ownCexp)
			if alTruthy(e1) {
				return e1
			} else {
				e2 := func() any { if alTruthy(alt) { return xalCheckOneCap(kind, alt, oi, objEe, objCchk, allCexp, ownCexp) }; return nil }()
				if alTruthy(e2) {
					return e2
				} else {
					return xalCheckObjCapRels(rbin, npos, n, oi, objEe, objCchk, allCexp, ownCexp)
				}
			}
		}
	}
}

// Verify capability contract consistency for every object's external relocations.
func xalVerifyCapLinksLoop(iobjs []XalIdxobjpair, allCexp XalOwnermaskmap) any {
	if (iobjs == nil) {
		return nil
	} else {
		pair := alHead(iobjs)
		oi := alHead(pair)
		obj := alTail(pair)
		rbin := alAt(obj, 13)
		rlen := alLen(rbin)
		if (rlen == 0) {
			return xalVerifyCapLinksLoop(alTail(iobjs), allCexp)
		} else {
			objEe := alAt(obj, 20)
			objCchk := xalUnpackU64Map(alAt(obj, 19))
			err := xalCheckObjCapRels(rbin, 0, rlen, oi, objEe, objCchk, allCexp, xalUnpackU64Map(alAt(obj, 18)))
			if alTruthy(err) {
				return err
			} else {
				return xalVerifyCapLinksLoop(alTail(iobjs), allCexp)
			}
		}
	}
}

// Enforce cross-unit static capability safety, rejecting pure dynamic closure calls combined with escaping effectful closures.
func xalVerifyCapLinks(iobjs []XalIdxobjpair) any {
	// with-arena
	info := xalCollectCapInfo(iobjs, map[any]any{}, nil, nil)
	allCexp := alAt(info, 0)
	anyEe := alAt(info, 1)
	anyPic := alAt(info, 2)
	if (alTruthy(anyEe) && alTruthy(anyPic)) {
		return "Link error: cannot link pure dynamic closure call with escaping effectful closure"
	} else if (alLen(allCexp) == 0) {
		return nil
	} else {
		return xalVerifyCapLinksLoop(iobjs, allCexp)
	}
}

// Main Linker Entry: returns (values stats-vec err-or-nil)
// stats-vec: #(out-elf elf-bytes code-bytes data-bytes bss-bytes symbols exports rel32 rel64)
// Link XaoObjects into an ELF64 executable using explicit veneer threshold and optional preflight output staging info.
// !caps: (!fs !exec !actors !try)
func xalLinkXaoObjectsWithThreshStaged(objs XalVeclist, outElf string, bssSize int64, workers int64, veneerThresh int64, stageInfo any) any {
	if (objs == nil) {
		return alValues(nil, "Cannot link empty object list")
	} else if ((bssSize < 0) || (bssSize > 268435456)) {
		return alValues(nil, "Invalid bss-size (must be 0..268435456)")
	} else if ((workers < 0) || (workers > 64)) {
		return alValues(nil, "Invalid workers (must be 0..64)")
	} else {
		return xalLetChain(
			nil,
			(bindOk(isA64(archErr), xalDetectArch(objs)))(
				iobjs(xalIdxList(objs, 0, nil)),
				failIf(
					alOr(
						xalCheckDupSyms(iobjs),
						func() any {
							return alOr(
								xalVerifyUniqLinks(iobjs),
								func() any {
									return alOr(
										xalVerifyAbiRels(iobjs, isA64),
										func() any {
											return alOr(xalVerifyBorrowLinks(iobjs), func() any { return xalVerifyCapLinks(iobjs) })
										},
									)
								},
							)
						},
					),
				),
				tlay(xalP1LayoutText(iobjs, isA64, veneerThresh)),
				failIf(alAt(tlay, 12)),
				toffsMap(alAt(tlay, 0)),
				initSyms(alAt(tlay, 1)),
				initOff(alAt(tlay, 2)),
				symVa1(alAt(tlay, 4)),
				rtIobjs(alAt(tlay, 5)),
				nonrtIobjs(alAt(tlay, 6)),
				objVmaps(alAt(tlay, 7)),
				objVlists(alAt(tlay, 8)),
				initVmap(alAt(tlay, 9)),
				initVlist(alAt(tlay, 10)),
				codeend(alAt(tlay, 11)),
				dataoff(func() any { if alTruthy(isA64) { return (alWrap((codeend + 65535)) & -65536) }; return xalPageAlign4096(codeend) }()),
				datavaddr(alWrap((4194304 + dataoff))),
				a64Cfg(func() any { if alTruthy(isA64) { return []any{objVmaps, veneerThresh} }; return nil }()),
				bindOk(d1(symVa2, cvaMap1, err2), xalP1Cdata(rtIobjs, 0, datavaddr, symVa1, map[any]any{})),
				d1a(alWrap((d1 + xalAlignPad(d1, 8)))),
				constStartVa(alWrap((datavaddr + d1a))),
				sv2b(alPut(alPut(symVa2, "xa_user_globals_start", constStartVa), "xa_const_globals_start", constStartVa)),
				bindOk(
					d2(symVa3, gvaMap, err3),
					xalP1GmdataStart(iobjs, []any{4, 8, "GDATA_DEF"}, d1a, datavaddr, sv2b),
				),
				d2a(alWrap((d2 + xalAlignPad(d2, 8)))),
				constEndVa(alWrap((datavaddr + d2a))),
				sv3b(alPut(alPut(symVa3, "xa_const_globals_end", constEndVa), "xa_mut_globals_start", constEndVa)),
				bindOk(
					d3(symVa4, mvaMap, err4),
					xalP1GmdataStart(iobjs, []any{5, 9, "MDATA_DEF"}, d2a, datavaddr, sv3b),
				),
				d3a(alWrap((d3 + xalAlignPad(d3, 8)))),
				mutEndVa(alWrap((datavaddr + d3a))),
				sv4b(alPut(alPut(symVa4, "xa_mut_globals_end", mutEndVa), "xa_user_globals_end", mutEndVa)),
				bindOk(d4(symVa5, cvaMap, err5), xalP1Cdata(nonrtIobjs, d3a, datavaddr, sv4b, cvaMap1)),
				func() any {
					_, _, _ = xalCollectBtblFast(iobjs, cvaMap, toffsMap, isA64, objVlists)
					return nil
				}(),
				hasBtbl((nBtbl > 0)),
				func() any {
					_, _, _, _ = xalCollectExpsFast(iobjs, cvaMap, hasBtbl)
					return nil
				}(),
				d4a(alWrap((d4 + xalAlignPad(d4, 8)))),
				sv5b(alPut(symVa5, "xa_exports_table", alWrap((datavaddr + d4a)))),
				expTblBytes(alWrap((alWrap((alWrap((nExps + 1)) * 24)) + func() any { if alTruthy(hasBtbl) { return alWrap((alWrap((nBtbl + 1)) * 24)) }; return 0 }()))),
				d5(alWrap((d4a + expTblBytes))),
				d5a(alWrap((d5 + xalAlignPad(d5, 8)))),
				needProf((!(alTruthy(alGet(sv5b, "xa_prof_table"))))),
				sv5c(func() any { if alTruthy(needProf) { return alPut(sv5b, "xa_prof_table", alWrap((datavaddr + d5a))) }; return sv5b }()),
				datasz(func() any { if alTruthy(needProf) { return alWrap((d5a + 8)) }; return d5a }()),
				bsspad(xalAlignPad(datasz, 8)),
				symVa0(alPut(sv5c, "xa_bss_base", alWrap((datavaddr + alWrap((datasz + bsspad)))))),
				dmemsz(alWrap((datasz + alWrap((bsspad + bssSize))))),
				startVa(alGet(symVa0, "_start")),
				failWhen((startVa == nil), "Missing entry symbol '_start'"),
				func() any {
					_, _, _, _ = xalResolveAllObjs(iobjs, symVa0)
					return nil
				}(),
				func() any {
					_, _ = func() any { if alTruthy(hasExt) { return xalCollectExtExpAll(iobjs, cvaMap, symVa0, mm1, mr1) }; return alValues(mm1, mr1) }()
					return nil
				}(),
				func() any {
					_, _ = func() any { if alTruthy(hasBtExt) { return xalCollectExtBtblAll(iobjs, cvaMap, symVa0, mm1e0, mr1e0) }; return alValues(mm1e0, mr1e0) }()
					return nil
				}(),
				needLazy(alAnd((!(mr1e == nil)), func() any { return xalHasXcloSym(mr1e) })),
				symVa(func() any { if alTruthy(needLazy) { return xalResolveLazyXclo(iobjs, cvaMap, mm1e, symVa0) }; return symVa0 }()),
				func() any {
					_, _, _ = func() any { if alTruthy(needLazy) { return xalReresolveMissedObjs(missIobjs, symVa, vasMap0, map[any]any{}, nil) }; return alValues(vasMap0, mm1, mr1) }()
					return nil
				}(),
				func() any {
					_, _ = xalCheckSymList(initSyms, symVa, mm2, mr2)
					return nil
				}(),
				func() any {
					_, _, _ = func() any { if alTruthy(fastExpBytes) { return alValues(fastExpBytes, mm3, mr3) }; return xalBuildExpsSlow(iobjs, []any{cvaMap, dups, hasBtbl}, symVa, mm3, mr3) }()
					return nil
				}(),
				func() any {
					_, _, _ = func() any {
					if (!alTruthy(hasBtbl)) {
						return alValues("", mm4a, mr4a)
					} else if alTruthy(fastBtBytes) {
						return alValues(fastBtBytes, mm4a, mr4a)
					} else {
						return xalBuildBtblSlow(iobjs, []any{cvaMap, toffsMap, isA64, objVlists}, symVa, mm4a, mr4a)
					}
				}()
					return nil
				}(),
				failWhen(mr4, xalFormatMissing(reverse(mr4))),
				elfTables(alCons(pubExpBytes, btBytes)),
				pjobs(xalBuildPatchJobs(iobjs, toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, nil)),
				bindOk(pmap(perr), xalRunPatchJobs(pjobs, workers)),
			),
			xalLinkEmitElf64(
				[]any{
					startVa,
					codeend,
					dataoff,
					datavaddr,
					datasz,
					dmemsz,
					iobjs,
					toffsMap,
					pmap,
					initOff,
					initSyms,
					symVa,
					rtIobjs,
					nonrtIobjs,
					elfTables,
					nExps,
					needProf,
					objs,
					bssSize,
					outElf,
					isA64,
					objVlists,
					initVmap,
					initVlist,
					veneerThresh,
					stageInfo,
				},
			),
		)
	}
}

// Link XaoObjects into an ELF64 executable (verify arch/!unique/caps, Pass 1 layout, lazy xclo, Pass 2 parallel patch, emit).
// !caps: (!fs !exec !actors !try)
func xalLinkXaoObjectsWithThresh(objs any, outElf any, bssSize any, workers any, veneerThresh any) any {
	return xalLinkXaoObjectsWithThreshStaged(objs, outElf, bssSize, workers, veneerThresh, nil)
}

// Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold and optional preflight staging.
// !caps: (!fs !exec !actors !try)
func xalLinkXaoObjectsStaged(objs any, outElf any, bssSize any, workers any, stageInfo any) any {
	return xalLinkXaoObjectsWithThreshStaged(objs, outElf, bssSize, workers, 134217728, stageInfo)
}

// Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold.
// !caps: (!fs !exec !actors !try)
func xalLinkXaoObjects(objs XalVeclist, outElf string, bssSize int64, workers int64) any {
	return xalLinkXaoObjectsWithThreshStaged(objs, outElf, bssSize, workers, 134217728, nil)
}

// Concatenate ELF64 headers, patched .text, synthesized xa_init_program, .data segments, and atomically publish the binary.
// !caps: (!fs !exec !try)
func xalLinkEmitElf64(st []any) any {
	return xalLetChain(
		nil,
		(startVa(alAt(st, 0)))(
			codeend(alAt(st, 1)),
			dataoff(alAt(st, 2)),
			datavaddr(alAt(st, 3)),
			datasz(alAt(st, 4)),
			dmemsz(alAt(st, 5)),
			iobjs(alAt(st, 6)),
			toffsMap(alAt(st, 7)),
			pmap(alAt(st, 8)),
			initOff(alAt(st, 9)),
			initSyms(alAt(st, 10)),
			symVa(alAt(st, 11)),
			rtIobjs(alAt(st, 12)),
			nonrtIobjs(alAt(st, 13)),
			tables(alAt(st, 14)),
			nExps(alAt(st, 15)),
			needProf(alAt(st, 16)),
			objs(alAt(st, 17)),
			bssSize(alAt(st, 18)),
			outElf(alAt(st, 19)),
			isA64(alAt(st, 20)),
			objVlists(alAt(st, 21)),
			initVmap(alAt(st, 22)),
			initVlist(alAt(st, 23)),
			veneerThresh(alAt(st, 24)),
			stageInfo(func() any { if (alLen(st) > 25) { return alAt(st, 25) }; return nil }()),
			palign(func() any { if alTruthy(isA64) { return 65536 }; return 4096 }()),
			ehdr(xalPackEhdrArch(startVa, isA64)),
			pht(xalPackPhdrAlign(5, 0, 4194304, codeend, codeend, palign)),
			phd(xalPackPhdrAlign(6, dataoff, datavaddr, datasz, dmemsz, palign)),
			ch0([]any{phd, pht, ehdr}),
			func() any {
				_, _ = xalEmitTextsPatched(iobjs, toffsMap, 176, pmap, isA64, objVlists, ch0)
				return nil
			}(),
			ipad(alWrap((initOff - toff1))),
			ch2(func() any { if (ipad > 0) { return alCons(func() any { if alTruthy(isA64) { return xalA64Nops(ipad) }; return xalNops(ipad) }(), ch1) }; return ch1 }()),
			ch3(func() any { if alTruthy(isA64) { return alCons(bytesU32(2835382271), alCons(bytesU32(3506455551), alCons(bytesU32(2432697341), alCons(bytesU32(2847898621), ch2)))) }; return alCons(xalBytesOf([]any{85, 72, 137, 229, 106, 0, 106, 0}), ch2) }()),
			bindOk(
				toff2a(ch4a, errI),
				func() any { if alTruthy(isA64) { return xalEmitInitCallsA64(initSyms, alWrap((initOff + 16)), symVa, initVmap, veneerThresh, ch3) }; return xalEmitInitCalls(initSyms, alWrap((initOff + 8)), symVa, ch3) }(),
			),
			func() any {
				_, _ = func() any { if (alTruthy(isA64) && alTruthy(initVlist)) { return xalEmitA64Veneers(initVlist, toff2a, ch4a) }; return alValues(toff2a, ch4a) }()
				return nil
			}(),
			ppad(alWrap((dataoff - toff2))),
			ch5(func() any { if (ppad > 0) { return alCons(xalZeros(ppad), ch4) }; return ch4 }()),
			func() any {
				_, _ = xalEmitCdatasPatched(rtIobjs, 0, pmap, ch5)
				return nil
			}(),
			gp0(xalAlignPad(dl1, 8)),
			ch6a(func() any { if (gp0 > 0) { return alCons(xalZeros(gp0), ch6) }; return ch6 }()),
			func() any {
				_, _ = xalEmitGmdatas(iobjs, 4, 8, alWrap((dl1 + gp0)), ch6a)
				return nil
			}(),
			mp0(xalAlignPad(dl2, 8)),
			ch7a(func() any { if (mp0 > 0) { return alCons(xalZeros(mp0), ch7) }; return ch7 }()),
			func() any {
				_, _ = xalEmitGmdatas(iobjs, 5, 9, alWrap((dl2 + mp0)), ch7a)
				return nil
			}(),
			np0(xalAlignPad(dl3, 8)),
			ch8a(func() any { if (np0 > 0) { return alCons(xalZeros(np0), ch8) }; return ch8 }()),
			func() any {
				_, _ = xalEmitCdatasPatched(nonrtIobjs, alWrap((dl3 + np0)), pmap, ch8a)
				return nil
			}(),
			ep0(xalAlignPad(dl4, 8)),
			ch9a(func() any { if (ep0 > 0) { return alCons(xalZeros(ep0), ch9) }; return ch9 }()),
			ch10(alCons(alTail(tables), alCons(alHead(tables), ch9a))),
			dl5(alWrap((dl4 + alWrap((ep0 + alWrap((alLen(alHead(tables)) + alLen(alTail(tables))))))))),
			pp1(xalAlignPad(dl5, 8)),
			ch10a(func() any { if (pp1 > 0) { return alCons(xalZeros(pp1), ch10) }; return ch10 }()),
			ch11(func() any { if alTruthy(needProf) { return alCons(bytesU64(0), ch10a) }; return ch10a }()),
			elfBytes(bytesConcat(reverse(ch11))),
			nRel32(alWrap((xalCountRelsLoop(objs, 11, 0) + xalListLen(initSyms)))),
			nRel64(alWrap((xalCountRelsLoop(objs, 12, 0) + alWrap((nExps * 2))))),
		),
		func() any {
			if (!(alLen(elfBytes) == alWrap((dataoff + datasz)))) {
				return alValues(nil, "Internal ELF64 size mismatch")
			} else if alTruthy(xalPublishElfWithStage(elfBytes, outElf, stageInfo)) {
				return alValues([]any{
					outElf,
					alLen(elfBytes),
					alWrap((codeend - 176)),
					datasz,
					bssSize,
					alLen(symVa),
					nExps,
					nRel32,
					nRel64,
				}, nil)
			} else {
				return alValues(nil, alCat("Failed to write ELF64 atomically to ", outElf))
			}
		}(),
	)
}

// Read a little-endian unsigned 16-bit integer from `bs` at byte offset `off`.
// local
func xalElfU16le(bs string, off int64) int64 {
	return (alAt(bs, off) | alWrap(alShl(alAt(bs, alWrap((off + 1))), 8)))
}

// Read a little-endian unsigned 64-bit integer from `bs` at byte offset `off`, returning -1 when >= 2^60
// so hostile high-bit ELF64 offsets/sizes fail closed instead of wrapping in 61-bit fixnum arithmetic.
// local
func xalElfU64le(bs string, off int64) int64 {
	hi := xalU32Le(bs, alWrap((off + 4)))
	if (hi >= 268435456) {
		return -1
	} else {
		return (xalU32Le(bs, off) | alWrap(alShl(hi, 32)))
	}
}

// True when the NUL-terminated `.shstrtab` entry at `pos` (bounded by `lim`) equals `".bss"`.
// local
func xalElfShstrEqBssP(bs string, pos int64, lim int64) bool {
	return ((pos >= 0) &&
		(alWrap((pos + 5)) <= lim) &&
		(alAt(bs, pos) == 46) &&
		(alAt(bs, alWrap((pos + 1))) == 98) &&
		(alAt(bs, alWrap((pos + 2))) == 115) &&
		(alAt(bs, alWrap((pos + 3))) == 115) &&
		(alAt(bs, alWrap((pos + 4))) == 0))
}

// Scan section headers `i..shnum-1` for the `SHT_NOBITS` (8) `".bss"` section, returning its byte offset or -1.
// local
func xalElfFindBssShdrLoop(bs string, shoff int64, i int64, shnum int64, strOff int64, strEnd int64) int64 {
	if (i >= shnum) {
		return -1
	} else {
		hdr := alWrap((shoff + alWrap((i * 64))))
		shName := xalU32Le(bs, hdr)
		shType := xalU32Le(bs, alWrap((hdr + 4)))
		if ((shType == 8) && alTruthy(xalElfShstrEqBssP(bs, alWrap((strOff + shName)), strEnd))) {
			return hdr
		} else {
			return xalElfFindBssShdrLoop(bs, shoff, alWrap((i + 1)), shnum, strOff, strEnd)
		}
	}
}

// Locate the `.bss` `Elf64_Shdr` byte offset via `e_shoff` and `e_shstrndx`, returning -1 if absent or invalid.
// local
func xalElfFindBssShdr(bs string) int64 {
	n := alLen(bs)
	if (n < 176) {
		return -1
	} else {
		shoff := xalElfU64le(bs, 40)
		shent := xalElfU16le(bs, 58)
		shnum := xalElfU16le(bs, 60)
		shstr := xalElfU16le(bs, 62)
		tblSz := alWrap((shnum * 64))
		if ((!(shent == 64)) ||
			(shnum <= 0) ||
			(shstr >= shnum) ||
			(shoff < 176) ||
			(shoff > alWrap((n - tblSz)))) {
			return -1
		} else {
			shstrHdr := alWrap((shoff + alWrap((shstr * 64))))
			strType := xalU32Le(bs, alWrap((shstrHdr + 4)))
			strOff := xalElfU64le(bs, alWrap((shstrHdr + 24)))
			strSz := xalElfU64le(bs, alWrap((shstrHdr + 32)))
			if ((!(strType == 3)) ||
				(strOff < 0) ||
				(strSz < 0) ||
				(strOff > n) ||
				(strSz > alWrap((n - strOff)))) {
				return -1
			} else {
				return xalElfFindBssShdrLoop(bs, shoff, 0, shnum, strOff, alWrap((strOff + strSz)))
			}
		}
	}
}

// True when `bs` begins with a valid little-endian ELF64 header and RW `PT_LOAD` at offset 120.
// local
func xalElf64RwHdrOkP(bs string) bool {
	return ((alLen(bs) >= 176) &&
		(alAt(bs, 0) == 127) &&
		(alAt(bs, 1) == 69) &&
		(alAt(bs, 2) == 76) &&
		(alAt(bs, 3) == 70) &&
		(alAt(bs, 4) == 2) &&
		(alAt(bs, 5) == 1) &&
		(xalU32Le(bs, 120) == 1) &&
		(xalU32Le(bs, 124) == 6))
}

// Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` by `bss-size - 180224` on `-g` ELF64.
func xalDbgPatchElfBssSize(bs string, bssSize int64) *string {
	if (bssSize == 180224) {
		return bs
	} else if ((bssSize < 180224) || (!alTruthy(xalElf64RwHdrOkP(bs)))) {
		return nil
	} else {
		bssHdr := xalElfFindBssShdr(bs)
		if ((bssHdr < 176) || (alWrap((bssHdr + 64)) > alLen(bs))) {
			return nil
		} else {
			max60 := 1152921504606846975
			pVaddr := xalElfU64le(bs, 136)
			pMemsz := xalElfU64le(bs, 160)
			shAddr := xalElfU64le(bs, alWrap((bssHdr + 16)))
			shSzOff := alWrap((bssHdr + 32))
			shSz := xalElfU64le(bs, shSzOff)
			delta := alWrap((bssSize - 180224))
			if (!((pVaddr >= 0) &&
				(pMemsz >= 0) &&
				(shAddr >= pVaddr) &&
				(shSz >= 0) &&
				(shSz <= alWrap((max60 - shAddr))) &&
				(pMemsz <= alWrap((max60 - pVaddr))) &&
				(alWrap((shAddr + shSz)) == alWrap((pVaddr + pMemsz))) &&
				(delta <= alWrap((max60 - alWrap((pVaddr + pMemsz))))))) {
				return nil
			} else {
				newMemsz := alWrap((pMemsz + delta))
				newShSz := alWrap((shSz + delta))
				return bytesConcat(
					[]any{
						alSub(bs, 0, 160),
						bytesU64(newMemsz),
						alSub(bs, 168, shSzOff),
						bytesU64(newShSz),
						alSub(bs, alWrap((shSzOff + 8)), alLen(bs)),
					},
				)
			}
		}
	}
}

