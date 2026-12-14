// [Alien pure view (go) | 69 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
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
func alReturnVal(v any) any { panic(v) }
func alUnquoteSplice(x any) any { return x }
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

// Return 4-space indentation for a Kotlin nesting level, fast-pathing depths 0..6.
func xarKtIndent(lvl int64) string {
	return xarIndent(lvl)
}

// Format a byte as a Kotlin `\u00NN` escape for ASCII control bytes or invalid UTF-8 bytes.
// local
func xarKtUByte(cc int64) string {
	return alCat("\\u00", xarHexNibble((alShr(cc, 4) & 15)), xarHexNibble((cc & 15)))
}

// Map ASCII control characters, quotes, backslashes, and `$` to canonical Kotlin string escapes.
// local
func xarKtEscAscii(cc int64) string {
	__xar_case_k := cc
	switch __xar_case_k {
	case 8:
		return "\\b"
	case 9:
		return "\\t"
	case 10:
		return "\\n"
	case 13:
		return "\\r"
	case 34:
		return "\\\""
	case 36:
		return "\\$"
	case 92:
		return "\\\\"
	default:
		return xarKtUByte(cc)
	}
}

// Tail-recursively build a Kotlin double-quoted string literal escaping `$` interpolation triggers and raw bytes.
// local
func xarKtEscapeStrLoop(s string, i int64, n int64, seg int64, acc any) string {
	if (i >= n) {
		return bytesConcat(alCons("\"", reverse(alCons("\"", xarCgeFlush(s, seg, i, acc)))))
	} else {
		cc := alAt(s, i)
		if (cc < 128) {
			if ((cc == 34) || (cc == 36) || (cc == 92) || (cc < 32) || (cc == 127)) {
				return xarKtEscapeStrLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons(xarKtEscAscii(cc), xarCgeFlush(s, seg, i, acc)),
				)
			} else {
				return xarKtEscapeStrLoop(s, alWrap((i + 1)), n, seg, acc)
			}
		} else {
			k := xarUtf8SeqLen(s, i, n)
			if (k > 0) {
				return xarKtEscapeStrLoop(s, alWrap((i + k)), n, seg, acc)
			} else {
				return xarKtEscapeStrLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons(xarKtUByte(cc), xarCgeFlush(s, seg, i, acc)),
				)
			}
		}
	}
}

// Wrap a byte string in a Kotlin double-quoted string literal safe against `$` interpolation and raw bytes.
func xarKtEscapeStr(s string) string {
	return xarKtEscapeStrLoop(s, 0, alLen(s), 0, nil)
}

// Return the set of Kotlin hard reserved keywords escaped with backticks when used as identifiers.
func xarKtKwMap() map[any]any {
	return xarListToSet(
		[]any{
			"as",
			"break",
			"class",
			"continue",
			"do",
			"else",
			"false",
			"for",
			"fun",
			"if",
			"in",
			"interface",
			"is",
			"null",
			"object",
			"package",
			"return",
			"super",
			"this",
			"throw",
			"true",
			"try",
			"typealias",
			"typeof",
			"val",
			"var",
			"when",
			"while",
		},
	)
}

// Ensure a Kotlin identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes hard keywords.
// local
func xarKtFixHead(s string, kw any) string {
	s1 := func() any { if ((alLen(s) == 0) || alTruthy(xarGoAllUnderP(s, 0, alLen(s)))) { return "v_" }; return s }()
	c0 := alAt(s1, 0)
	s2 := func() any { if ((c0 >= 48) && (c0 <= 57)) { return alCat("_", s1) }; return s1 }()
	if alHas(kw, s2) {
		return alCat("`", s2, "`")
	} else {
		return s2
	}
}

// Sanitize dot-separated module segments into a Kotlin PascalCase `object` namespace identifier.
// local
func xarKtModPascalSegs(segs any, kw any, acc any) string {
	if (segs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarKtModPascalSegs(alTail(segs), kw, alCons(xarKtPascalIdent(alHead(segs), kw), acc))
	}
}

// Convert a dotted Alien module name into its Kotlin PascalCase `object` namespace name.
func xarKtModNs(mlow string, kw any) string {
	return xarKtModPascalSegs(xarSplitDotLoop(mlow, 0, alLen(mlow), 0, nil), kw, nil)
}

// Compute the base lowerCamelCase Kotlin identifier for a raw symbol, preserving qualified `mod/member` paths.
// local
func xarKtSanitizeIdentBase(raw string, kw any) string {
	if alEqual(raw, "_") {
		return "_"
	} else {
		n := alLen(raw)
		sl := func() any {
			if (alEqual(raw, "/") ||
				alEqual(raw, "fx/") ||
				alEqual(raw, "f64/") ||
				(bytesFindByte(raw, 0, 47) < 0)) {
				return -1
			} else {
				return xarLastSlashLoop(raw, 0, n, -1)
			}
		}()
		if ((sl > 0) && (alWrap((sl + 1)) < n) && alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw))) {
			pfx := alSub(raw, 0, sl)
			mem := alSub(raw, alWrap((sl + 1)), n)
			return alCat(xarKtModNs(stringDowncase(pfx), kw), ".", xarKtSanitizeIdent(mem, kw))
		} else {
			return xarKtFixHead(xarGoSanLoop(raw, 0, n, nil, nil), kw)
		}
	}
}

// Look up the injective mangled Kotlin identifier via `scache`, `mg:` override, or base camelCase sanitization.
func xarKtSanitizeIdent(raw string, kw any) string {
	if alEqual(raw, "_") {
		return "_"
	} else {
		sc := alGet(kw, alSym("scache"))
		hit := func() any { if (sc == nil) { return nil }; return alGet(sc, raw) }()
		if (!(hit == nil)) {
			return hit
		} else {
			mg := alGet(kw, alCat("mg: ", raw))
			if (!(mg == nil)) {
				return mg
			} else {
				return xarKtSanitizeIdentBase(raw, kw)
			}
		}
	}
}

// Convert a raw Alien name into a keyword-safe PascalCase Kotlin class, interface, or type-parameter name.
func xarKtPascalIdent(raw string, kw any) string {
	return xarKtFixHead(xarPascalLoop(raw, 0, alLen(raw), true, nil), kw)
}

// Convert a raw Alien field name into a keyword-safe lowerCamelCase Kotlin property name.
func xarKtFieldIdent(raw string, kw any) string {
	return xarKtFixHead(xarGoSanLoop(stringDowncase(raw), 0, alLen(raw), nil, nil), kw)
}

// Strip surrounding backticks from a Kotlin identifier before appending a numeric disambiguation suffix.
// local
func xarKtUnquoteIdent(s string) string {
	n := alLen(s)
	if ((n >= 2) && (alAt(s, 0) == 96) && (alAt(s, alWrap((n - 1))) == 96)) {
		return alSub(s, 1, alWrap((n - 1)))
	} else {
		return s
	}
}

// Precompute base Kotlin identifiers and a raw-to-base map in one pass for collision assignment.
// local
func xarKtMangleBases(names any, kw any, bases any, bmap any) (any, any) {
	if (names == nil) {
		return bases, bmap
	} else {
		raw := alHead(names)
		b := xarKtSanitizeIdentBase(raw, kw)
		return xarKtMangleBases(alTail(names), kw, alPut(bases, b, true), alPut(bmap, raw, b))
	}
}

// Assign unique Kotlin identifiers across all program symbols while populating the `scache` memo table.
// local
func xarKtMangleAssign(names any, kw any, bases any, bmap any, taken any, ov any, scache any) (any, any, any) {
	if (names == nil) {
		return taken, ov, scache
	} else {
		raw := alHead(names)
		b := alGet(bmap, raw)
		cacheable := (bytesFindByte(raw, 0, 47) < 0)
		if (alEqual(raw, "_") || (!(alHas(taken, b)))) {
			return xarKtMangleAssign(
				alTail(names),
				kw,
				bases,
				bmap,
				alPut(taken, b, raw),
				ov,
				func() any { if alTruthy(cacheable) { return alPut(scache, raw, b) }; return scache }(),
			)
		} else {
			stem := xarKtUnquoteIdent(b)
			cand := xarMangleFresh(stem, 2, taken, bases)
			return xarKtMangleAssign(
				alTail(names),
				kw,
				bases,
				bmap,
				alPut(taken, cand, raw),
				alPut(ov, alCat("mg: ", raw), cand),
				func() any { if alTruthy(cacheable) { return alPut(scache, raw, cand) }; return scache }(),
			)
		}
	}
}

// Build the per-program Kotlin keyword, `scache`, and injective mangling table.
func xarKtBuildMangle(forms any, stbl any) map[any]any {
	kw00 := alPut(xarKtKwMap(), "qm-on", true)
	kw0 := xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, map[any]any{})))
	names := xarCollectSyms(forms, nil, map[any]any{}, nil)
	taken0 := alPut(map[any]any{}, "_", true)
	bases, bmap := xarKtMangleBases(names, kw0, map[any]any{}, map[any]any{})
	taken, ov, scache := xarKtMangleAssign(names, kw0, bases, bmap, taken0, map[any]any{}, map[any]any{})
	return alNarrow[map[any]any](alPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw0, ov)), alSym("scache"), scache))
}

// Fetch the prebuilt Kotlin mangling/keyword table from `stbl`, falling back to the base keyword set.
func xarKtStblKw(stbl any) map[any]any {
	k := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__kw_kotlin") }()
	if (k == nil) {
		return xarKtKwMap()
	} else {
		return k
	}
}

// Create a fresh Kotlin lexical scope environment backed by the symbol table's mangling map.
func xarKtEnvEmpty(stbl any) any {
	return []any{map[any]any{}, map[any]any{}, xarKtStblKw(stbl), nil, map[any]any{}, map[any]any{}}
}

// Allocate a collision-free Kotlin local variable name, appending numeric suffixes on shadowing collisions.
func xarKtEnvAlloc(rawSym any, env any) (any, any) {
	raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return "_v" }()
	kw := xarEnvKw(env)
	base := xarKtSanitizeIdent(raw, kw)
	rmap := xarEnvRmap(env)
	used := xarEnvUsed(env)
	chosen := func() any { if alHas(used, base) { return xarEnvFreshLoop(xarKtUnquoteIdent(base), 2, used, kw) }; return base }()
	nrmap := alPut(rmap, raw, chosen)
	nused := alPut(used, chosen, true)
	return chosen, []any{nrmap, nused, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)}
}

// Allocate a fresh Kotlin local name while keeping `_` intact for destructuring discards.
func xarKtEnvAllocWild(rawSym any, env any) (any, any) {
	raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return "_" }()
	if alEqual(raw, "_") {
		return "_", env
	} else {
		return xarKtEnvAlloc(rawSym, env)
	}
}

// Mark sanitized imported symbol names as used in the Kotlin scope environment.
// local
func xarKtAddUsedIdents(ks any, kw any, used any) any {
	if (ks == nil) {
		return used
	} else {
		return xarKtAddUsedIdents(alTail(ks), kw, alPut(used, xarKtSanitizeIdent(alHead(ks), kw), true))
	}
}

// Update Kotlin scope aliases and unqualified imports from an `(import ...)` form.
func xarKtEnvApplyImport(env any, f any, stbl any) any {
	if (!(pairp(alTail(f)) && symbolp(alHead(alTail(f))))) {
		return env
	} else {
		tm := stringDowncase(alStr(alHead(alTail(f))))
		hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
		apfx := func() any { if alTruthy(hasAl) { return stringDowncase(alStr(alias)) }; return tm }()
		al0 := xarEnvAliases(env)
		al1 := alPut(func() any { if (al0 == nil) { return map[any]any{} }; return al0 }(), apfx, tm)
		uq0 := func() any {
			m := xarEnvUnqual(env)
			if (m == nil) {
				return map[any]any{}
			} else {
				return m
			}
		}()
		uq1 := func() any {
			if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) {
				return xarEnvAddOnly(uq0, tm, onlys)
			} else if alTruthy(hasAl) {
				return uq0
			} else {
				expAll := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exp_all_", tm)) }()
				exps := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exps_", tm)) }()
				if ((!alTruthy(expAll)) && (!(exps == nil))) {
					return xarEnvAddKeys(uq0, tm, mapKeys(exps))
				} else {
					defs := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_defs_", tm)) }()
					if (defs == nil) {
						return uq0
					} else {
						return xarEnvAddKeys(uq0, tm, mapKeys(defs))
					}
				}
			}
		}()
		kw := xarEnvKw(env)
		u1 := xarKtAddUsedIdents(mapKeys(uq1), kw, xarEnvUsed(env))
		return xarEnvWithMod(xarEnvWithUsed(env, u1), xarEnvCurmod(env), al1, uq1)
	}
}

// Seed top-level or module-local function names into the Kotlin rename map.
// local
func xarKtSeedDefNames(forms any, rmap any, kw any) any {
	if (forms == nil) {
		return rmap
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(xarProperListLen(f) >= 3) &&
			(((alEq(alHead(f), alSym("def")) ||
						alEq(alHead(f), alSym("defun")) ||
						alEq(alHead(f), alSym("def-")) ||
						alEq(alHead(f), alSym("defun-local"))) &&
					alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
				(alEq(alHead(f), alSym("defmacro")) && symbolp(alHead(alTail(f)))))) {
			_, raw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return xarKtSeedDefNames(alTail(forms), alPut(rmap, raw, xarKtSanitizeIdent(raw, kw)), kw)
		} else {
			return xarKtSeedDefNames(alTail(forms), rmap, kw)
		}
	}
}

// Seed a Kotlin scope environment with definition names in the current top-level or module scope.
func xarKtEnvSeedTopDefs(forms any, env any, stbl any) any {
	kw := xarEnvKw(env)
	rm := xarKtSeedDefNames(forms, xarEnvRmap(env), kw)
	return []any{rm, xarEnvUsed(env), kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)}
}

// Resolve a type or ADT name to its Kotlin PascalCase identifier, qualifying cross-module references with `ModNs.`.
func xarKtLookupPascal(raw string, env any, stbl any, kw any) string {
	tmod, mem := xarResolveModSym(raw, true, env, stbl)
	if (!(tmod == nil)) {
		qlow := alCat(tmod, "/", stringDowncase(mem))
		hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", qlow)) }()
		mbase := xarKtFixHead(
			func() any { if (hit == nil) { return xarPascalLoop(mem, 0, alLen(mem), true, nil) }; return hit }(),
			kw,
		)
		cm := xarEnvCurmod(env)
		if ((!(cm == nil)) && alEqual(cm, tmod)) {
			return mbase
		} else {
			return alCat(xarKtModNs(tmod, kw), ".", mbase)
		}
	} else {
		n := alLen(raw)
		sl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return xarLastSlashLoop(raw, 0, n, -1) }()
		if ((sl > 0) &&
			(alWrap((sl + 1)) < n) &&
			alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw)) &&
			(!(alTruthy(xarTopTypeP(raw, stbl))))) {
			pfx := alSub(raw, 0, sl)
			mem_2 := alSub(raw, alWrap((sl + 1)), n)
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", stringDowncase(raw))) }()
			mbase := xarKtFixHead(
				func() any { if (hit == nil) { return xarPascalLoop(mem_2, 0, alLen(mem_2), true, nil) }; return hit }(),
				kw,
			)
			return alCat(xarKtModNs(stringDowncase(pfx), kw), ".", mbase)
		} else {
			low := stringDowncase(raw)
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", low)) }()
			base := func() any { if (hit == nil) { return xarPascalLoop(raw, 0, alLen(raw), true, nil) }; return hit }()
			return xarKtFixHead(base, kw)
		}
	}
}

// Resolve a value/function symbol reference in Kotlin, honoring locals, module qualifiers, and mangling.
func xarKtEnvLookup(raw string, env any, stbl any) string {
	hit := alGet(xarEnvRmap(env), raw)
	if alTruthy(hit) {
		return hit
	} else {
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		tmod, mem := xarResolveModSym(raw, nil, env, stbl)
		if (!(tmod == nil)) {
			if ((!(cm == nil)) && alEqual(cm, tmod)) {
				return xarKtSanitizeIdent(mem, kw)
			} else {
				return alCat(xarKtModNs(tmod, kw), ".", xarKtSanitizeIdent(mem, kw))
			}
		} else {
			return xarKtSanitizeIdent(raw, kw)
		}
	}
}

// Map a packed Alien primitive vector head name to its native Kotlin primitive array type.
// local
func xarKtPrimVecType(hn string) string {
	if alEqual(hn, "f64-vec") {
		return "DoubleArray"
	} else if alEqual(hn, "i64-vec") {
		return "LongArray"
	} else if alEqual(hn, "f32-vec") {
		return "FloatArray"
	} else if alEqual(hn, "i32-vec") {
		return "IntArray"
	} else if alEqual(hn, "u8-vec") {
		return "ByteArray"
	} else {
		return "List<Any?>"
	}
}

// Translate a list of Alien type expressions into Kotlin type strings.
func xarKtRenderTypeList(tys any, kw any, env any, stbl any, tpset any, acc any) any {
	if (!pairp(tys)) {
		return reverse(acc)
	} else {
		return xarKtRenderTypeList(
			alTail(tys),
			kw,
			env,
			stbl,
			tpset,
			alCons(xarKtRenderTypeTp(alHead(tys), kw, env, stbl, tpset), acc),
		)
	}
}

// Translate an atomic Alien type symbol into its idiomatic Kotlin type spelling.
// local
func xarKtRenderAtomType(ty any, kw any, env any, stbl any, effTp any) string {
	isb, nm := xarStripBang(stringDowncase(alStr(ty)))
	rawSym := func() any { if alTruthy(isb) { return alSub(alStr(ty), 1, alLen(alStr(ty))) }; return alStr(ty) }()
	if ((!(effTp == nil)) && alHas(effTp, nm)) {
		hit := alGet(effTp, nm)
		if stringp(hit) {
			return hit
		} else {
			return xarKtPascalIdent(nm, kw)
		}
	} else if (alEqual(nm, "i64") || alEqual(nm, "fixnum") || alEqual(nm, "int")) {
		return "Long"
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return "Double"
	} else if alEqual(nm, "f32") {
		return "Float"
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return "Boolean"
	} else if (alEqual(nm, "str") ||
		alEqual(nm, "string") ||
		alEqual(nm, "slice") ||
		alEqual(nm, "sym") ||
		alEqual(nm, "symbol")) {
		return "String"
	} else if alEqual(nm, "f64-vec") {
		return "DoubleArray"
	} else if alEqual(nm, "i64-vec") {
		return "LongArray"
	} else if alEqual(nm, "f32-vec") {
		return "FloatArray"
	} else if alEqual(nm, "i32-vec") {
		return "IntArray"
	} else if alEqual(nm, "u8-vec") {
		return "ByteArray"
	} else if (alEqual(nm, "any") ||
		alEqual(nm, "val") ||
		alEqual(nm, "t") ||
		alEqual(nm, "num") ||
		alEqual(nm, "number")) {
		return "Any?"
	} else if (alEqual(nm, "list") ||
		alEqual(nm, "vec") ||
		alEqual(nm, "vector") ||
		alEqual(nm, "pvec") ||
		alEqual(nm, "tuple")) {
		return "List<Any?>"
	} else if alEqual(nm, "map") {
		return "Map<Any?, Any?>"
	} else if alEqual(nm, "pair") {
		return "Pair<Any?, Any?>"
	} else if alEqual(nm, "pid") {
		return "Any? /* pid */"
	} else if alEqual(nm, "future") {
		return "Any? /* future */"
	} else {
		return xarKtLookupPascal(rawSym, env, stbl, kw)
	}
}

// Render a Kotlin tuple/values type: `Pair<A, B>` for 2, `Triple<A, B, C>` for 3, and `List<Any?>` with comment for 4+.
// local
func xarKtRenderTupleType(ts any) string {
	n := xarProperListLen(ts)
	if (n == 0) {
		return "Unit"
	} else if (n == 1) {
		return alHead(ts)
	} else if (n == 2) {
		return alCat("Pair<", alHead(ts), ", ", alHead(alTail(ts)), ">")
	} else if (n == 3) {
		return alCat("Triple<", alHead(ts), ", ", alHead(alTail(ts)), ", ", nth(2, ts), ">")
	} else {
		return alCat("List<Any?> /* (", xarSkSanitizeBlkCmt(stringJoin(xarStripBlkCmtsList(ts, nil), ", ")), ") */")
	}
}

// Translate a compound Alien type form (nullable, List, Map, Pair/Triple, function, union, generic) into Kotlin.
// local
func xarKtRenderCompoundType(ty any, kw any, env any, stbl any, tpset any, effTp any) string {
	_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
	args := xarStripEffTypeArgs(alTail(ty), hn, stbl, xarEnvToModCtx(env))
	if alEqual(hn, "?") {
		inner := func() any { if pairp(args) { return xarKtRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "Any?" }()
		return xarSkMakeOptional(inner)
	} else if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec")) {
		elem := func() any { if pairp(args) { return xarKtRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "Any?" }()
		vlen := func() any { if alEqual(hn, "list") { return -1 }; return xarVecTailLen(args) }()
		slen := xarT12LenIdent(
			func() any { if alEqual(hn, "list") { return "" }; return xarT12VecTailLenSym(args, stbl, effTp) }(),
			kw,
		)
		if (alLen(slen) > 0) {
			return alCat("List<", elem, ">", xarT12LenCmtS(slen))
		} else if (vlen < 0) {
			return alCat("List<", elem, ">")
		} else {
			return alCat("List<", elem, ">", xarLenCmt(vlen))
		}
	} else if alTruthy(xarPrimVecHeadP(hn)) {
		vlen := xarPrimVecLen(args)
		slen := xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, effTp), kw)
		if (alLen(slen) > 0) {
			return alCat(xarKtPrimVecType(hn), xarT12LenCmtS(slen))
		} else if (vlen < 0) {
			return xarKtPrimVecType(hn)
		} else {
			return alCat(xarKtPrimVecType(hn), xarLenCmt(vlen))
		}
	} else if alEqual(hn, "map") {
		kt := func() any { if pairp(args) { return xarKtRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "Any?" }()
		vt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarKtRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "Any?" }()
		return alCat("Map<", kt, ", ", vt, ">")
	} else if alEqual(hn, "pair") {
		at := func() any { if pairp(args) { return xarKtRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "Any?" }()
		bt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarKtRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "Any?" }()
		return alCat("Pair<", at, ", ", bt, ">")
	} else if (alEqual(hn, "tuple") || alEqual(hn, "values")) {
		return xarKtRenderTupleType(xarKtRenderTypeList(args, kw, env, stbl, tpset, nil))
	} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
		ps := func() any { if (pairp(args) && alTruthy(xarProperListP(alHead(args)))) { return xarKtRenderTypeList(alHead(args), kw, env, stbl, tpset, nil) }; return nil }()
		rt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarKtRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "Any?" }()
		return alCat("(", stringJoin(ps, ", "), ") -> ", rt)
	} else if alEqual(hn, "or") {
		sn := xarT12SymUnionNames(xarFlattenOrArgs(args))
		if (!(sn == nil)) {
			return alCat("String", xarSkSymCmt(sn))
		} else {
			ts := xarDedupStrs(xarStripBlkCmtsList(xarKtRenderTypeList(xarFlattenOrArgs(args), kw, env, stbl, tpset, nil), nil))
			if (ts == nil) {
				return "Any?"
			} else if (alTail(ts) == nil) {
				return alHead(ts)
			} else {
				return alCat("Any? /* ", xarSkSanitizeBlkCmt(stringJoin(ts, " | ")), " */")
			}
		}
	} else if alEqual(hn, "struct") {
		if (pairp(args) && (alTail(args) == nil)) {
			return xarKtRenderTypeTp(alHead(args), kw, env, stbl, tpset)
		} else {
			return "Any?"
		}
	} else if alTruthy(xarStrEq2(hn, "pid", "future")) {
		if pairp(args) {
			inner := xarSkSanitizeBlkCmt(xarStripBlkCmts(xarKtRenderTypeTp(alHead(args), kw, env, stbl, tpset)))
			return alCat("Any? /* ", hn, "<", inner, "> */")
		} else {
			return alCat("Any? /* ", hn, " */")
		}
	} else {
		cname := xarKtLookupPascal(alStr(alHead(ty)), env, stbl, kw)
		ts := xarKtRenderTypeList(args, kw, env, stbl, effTp, nil)
		if (ts == nil) {
			return cname
		} else {
			return alCat(cname, "<", stringJoin(ts, ", "), ">")
		}
	}
}

// Translate any Alien gradual type expression into Kotlin type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
func xarKtRenderTypeTp(ty0 any, kw any, env any, stbl any, tpset any) string {
	ty := xarCanonOrNilTy(ty0)
	effTp := xarEffTpset(tpset, stbl)
	if alTruthy(xarT15RecordP(ty)) {
		return xarT15RenderRecord(ty, "kotlin", kw, env, stbl, effTp)
	} else if alTruthy(xarT18bDynTypeP(ty)) {
		return xarT18bRenderDynType(ty, "kotlin", kw, env, stbl, effTp)
	} else if alTruthy(xarT15ProjectionTrait(ty, stbl)) {
		return xarT15KtRenderProjection(ty, kw, env, stbl, effTp)
	} else if alTruthy(xarT12SymLitP(ty)) {
		return alCat("String", xarSkSymCmt([]any{xarT12SymLitName(ty)}))
	} else if alTruthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env))) {
		return alCat(xarKtRenderTypeTp(xarT12RefineBase(ty), kw, env, stbl, tpset), " /* ", xarSkSanitizeBlkCmt(xarT12RefineNote(ty)), " */")
	} else if symbolp(ty) {
		return xarKtRenderAtomType(ty, kw, env, stbl, effTp)
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		return xarKtRenderCompoundType(ty, kw, env, stbl, tpset, effTp)
	} else {
		return "Any?"
	}
}

// Translate an Alien type expression into Kotlin without active generic type parameters.
func xarKtRenderType(ty any, kw any, env any, stbl any) string {
	return xarKtRenderTypeTp(ty, kw, env, stbl, nil)
}

// Render a Kotlin 64-bit `Long` literal (`123L`), using `BigInteger("...")` when outside signed 64-bit range.
func xarKtIntLit(q any) string {
	if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
		return alCat("java.math.BigInteger(\"", alStr(q), "\")")
	} else {
		return alCat(alStr(q), "L")
	}
}

// Render a Kotlin floating-point literal, mapping NaN and +/-Inf to standard Kotlin `Double` constants.
func xarKtF64Lit(x any) string {
	t0 := alStr(x)
	if (!(x == x)) {
		return "Double.NaN"
	} else if alEqual(t0, "inf") {
		return "Double.POSITIVE_INFINITY"
	} else if alEqual(t0, "-inf") {
		return "Double.NEGATIVE_INFINITY"
	} else {
		return t0
	}
}

// Fold reversed element expressions into nested Kotlin `Pair(...)` calls for dotted quoted lists.
// local
func xarKtFoldCons(ritems any, tailStr any) string {
	if (ritems == nil) {
		return tailStr
	} else {
		return xarKtFoldCons(alTail(ritems), alCat("Pair(", alHead(ritems), ", ", tailStr, ")"))
	}
}

// Render a quoted list as a Kotlin `listOf(...)` / `emptyList()` call, falling back to nested `Pair` on dotted tails.
// local
func xarKtRenderQuoteList(xs any, acc any) string {
	if (xs == nil) {
		if (acc == nil) {
			return "emptyList()"
		} else {
			return xarFmtDelimPacked("listOf(", ")", reverse(acc), "    ", nil, 96)
		}
	} else if (pairp(xs) && (!(symbolp(alHead(xs)) && alEq(alHead(xs), alSym("__xa_vec_lit"))))) {
		return xarKtRenderQuoteList(alTail(xs), alCons(xarKtRenderQuote(alHead(xs)), acc))
	} else {
		return xarKtFoldCons(acc, xarKtRenderQuote(xs))
	}
}

// Render quoted Alien data into idiomatic Kotlin literals (`null`, `true`, numbers, strings, `listOf`).
func xarKtRenderQuote(q any) string {
	if (q == nil) {
		return "null"
	} else if alEq(q, true) {
		return "true"
	} else if numberp(q) {
		return xarKtIntLit(q)
	} else if f64p(q) {
		return xarKtF64Lit(q)
	} else if stringp(q) {
		return xarKtEscapeStr(q)
	} else if symbolp(q) {
		return xarKtEscapeStr(alStr(q))
	} else if vecp(q) {
		return xarKtRenderQuoteList(xarVecToList(q), nil)
	} else if pairp(q) {
		if (symbolp(alHead(q)) && alEq(alHead(q), alSym("__xa_vec_lit"))) {
			return xarKtRenderQuoteList(alTail(q), nil)
		} else {
			return xarKtRenderQuoteList(q, nil)
		}
	} else {
		return xarKtEscapeStr(formatSexp(q))
	}
}

// Parenthesize a Kotlin receiver expression when spaces or a leading unary minus could change precedence.
func xarKtWrapRecv(s string) string {
	n := alLen(s)
	if (n == 0) {
		return "null"
	} else {
		c0 := alAt(s, 0)
		if ((c0 == 45) ||
			(alTruthy(xarStrContainsP(s, " ")) && (!(alTruthy(xarBalancedWrapP(s, 40, 41)))))) {
			return alCat("(", s, ")")
		} else {
			return s
		}
	}
}

// Render a list of expressions into Kotlin expression strings.
func xarKtRenderExprList(xs any, env any, stbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xarKtRenderExprList(alTail(xs), env, stbl, alCons(xarKtRenderExpr(alHead(xs), env, stbl), acc))
	} else {
		return reverse(alCons(xarKtRenderExpr(xs, env, stbl), acc))
	}
}

// Render each operand of a Kotlin boolean condition chain.
// local
func xarKtRenderCondList(xs any, env any, stbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xarKtRenderCondList(alTail(xs), env, stbl, alCons(xarKtRenderCond(alHead(xs), env, stbl), acc))
	}
}

// Check whether an expression statically produces a Kotlin `Boolean` (so conditions avoid bogus `!= null`).
func xarKtBoolExprP(expr any, env any, stbl any) bool {
	if alTruthy(xarStaticBoolP(expr, env)) {
		return true
	} else if symbolp(expr) {
		return ((!(stbl == nil)) &&
			alTruthy(func() any {
				bm := alGet(stbl, "__kt_lbools")
				return ((!(bm == nil)) && alHas(bm, xarKtEnvLookup(alStr(expr), env, stbl)))
			}()))
	} else if (pairp(expr) && symbolp(alHead(expr))) {
		hn := alStr(alHead(expr))
		args := alTail(expr)
		if (alEqual(hn, "__xar_t15_call") && pairp(args)) {
			rt := nth(5, alHead(args))
			return (symbolp(rt) && alTruthy(xarStrEq2(stringDowncase(alStr(rt)), "bool", "boolean")))
		} else if (alTruthy(xarStrEq2(hn, "has", "map-has")) && (xarProperListLen(args) == 2)) {
			return true
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
			return (pairp(args) && alTruthy(xarKtBoolExprP(xarListLast(args), env, stbl)))
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			return xarKtBoolExprP(xarListLast(alTail(args)), env, stbl)
		} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args)))) {
			return xarKtBoolExprP(xarListLast(alTail(alTail(args))), env, stbl)
		} else if (alEqual(hn, "if") && (xarProperListLen(args) >= 3)) {
			return (alTruthy(xarKtBoolExprP(alHead(alTail(args)), env, stbl)) &&
				alTruthy(xarKtBoolExprP(alHead(alTail(alTail(args))), env, stbl)))
		} else if ((xarProperListLen(args) == 1) && (!(xarKtPrescanLookup("__kt_preds", hn, env, stbl) == nil))) {
			return true
		} else if (!(xarKtPrescanLookup("__kt_bfns", hn, env, stbl) == nil)) {
			return true
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check whether a rendered Kotlin type spelling represents a `String` (including refined or nullable strings).
func xarKtIsStringTyP(ty string) bool {
	return (alEqual(ty, "String") ||
		((alLen(ty) >= 7) &&
			(alTruthy(stringEqAt(ty, 0, "String ")) || alTruthy(stringEqAt(ty, 0, "String?")))))
}

// Check whether a built-in Alien operation always returns a `String` in Kotlin.
// local
func xarKtStrBuiltinP(hn string) bool {
	return (alEqual(hn, "cat") ||
		alEqual(hn, "string-append") ||
		alEqual(hn, "str-cat") ||
		alEqual(hn, "str") ||
		alEqual(hn, "sub") ||
		alEqual(hn, "substring") ||
		alEqual(hn, "slice") ||
		alEqual(hn, "string-downcase") ||
		alEqual(hn, "string-upcase") ||
		alEqual(hn, "int->str") ||
		alEqual(hn, "f64->str") ||
		alEqual(hn, "sym->str") ||
		alEqual(hn, "number-to-string") ||
		alEqual(hn, "string-join") ||
		alEqual(hn, "bytes-concat") ||
		alEqual(hn, "string-trim") ||
		alEqual(hn, "string-replace") ||
		alEqual(hn, "format-sexp") ||
		alEqual(hn, "char->str") ||
		alEqual(hn, "read-file") ||
		alEqual(hn, "read-line"))
}

// Check whether an expression statically produces a Kotlin `String` (so `len` emits `.length` instead of `.size`).
func xarKtStrExprP(expr any, env any, stbl any) bool {
	if stringp(expr) {
		return true
	} else if symbolp(expr) {
		return ((!(stbl == nil)) &&
			alTruthy(func() any {
				sm := alGet(stbl, "__kt_lstrs")
				return ((!(sm == nil)) && alHas(sm, xarKtEnvLookup(alStr(expr), env, stbl)))
			}()))
	} else if (pairp(expr) && symbolp(alHead(expr))) {
		hn := alStr(alHead(expr))
		args := alTail(expr)
		if (alEqual(hn, "__xar_t15_call") && pairp(args)) {
			return xarKtAlienStrTyP(nth(5, alHead(args)))
		} else if ((alEqual(hn, "get") ||
				alEqual(hn, "map-get") ||
				alEqual(hn, "get-or") ||
				alEqual(hn, "map-get-or")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			fld := xarT15SkRecordFieldFor(alHead(args), alHead(alTail(args)), env, stbl)
			return ((!(fld == nil)) && alTruthy(xarKtAlienStrTyP(xarT15RecordFieldType(fld))))
		} else if ((alGet(xarEnvRmap(env), hn) == nil) && alTruthy(xarKtStrBuiltinP(hn))) {
			return true
		} else if (alEqual(hn, "quote") && pairp(args)) {
			return (stringp(alHead(args)) || symbolp(alHead(args)))
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
			return (pairp(args) && alTruthy(xarKtStrExprP(xarListLast(args), env, stbl)))
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			return xarKtStrExprP(xarListLast(alTail(args)), env, stbl)
		} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args)))) {
			return xarKtStrExprP(xarListLast(alTail(alTail(args))), env, stbl)
		} else if (alEqual(hn, "if") && (xarProperListLen(args) >= 3)) {
			return (alTruthy(xarKtStrExprP(alHead(alTail(args)), env, stbl)) &&
				alTruthy(xarKtStrExprP(alHead(alTail(alTail(args))), env, stbl)))
		} else if ((xarProperListLen(args) == 1) && (!(xarKtPrescanLookup("__kt_saccs", hn, env, stbl) == nil))) {
			return true
		} else if (!(xarKtPrescanLookup("__kt_sfns", hn, env, stbl) == nil)) {
			return true
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Render an expression in Kotlin boolean context using native `!`, `&&`, `||`, and `!= null` only for non-booleans.
func xarKtRenderCond(expr any, env any, stbl any) string {
	hn := func() any { if (pairp(expr) && symbolp(alHead(expr))) { return alStr(alHead(expr)) }; return "" }()
	local := (!(alGet(xarEnvRmap(env), hn) == nil))
	args := func() any { if pairp(expr) { return alTail(expr) }; return nil }()
	n := xarProperListLen(args)
	if alTruthy(xarT18PredicateP(expr)) {
		return xarT18Expr(expr, env, stbl, "kotlin")
	} else if ((!alTruthy(local)) && alEqual(hn, "not") && (n == 1)) {
		inner := alHead(args)
		if (pairp(inner) &&
			symbolp(alHead(inner)) &&
			alEqual(alStr(alHead(inner)), "null") &&
			(xarProperListLen(alTail(inner)) == 1) &&
			(alGet(xarEnvRmap(env), "null") == nil)) {
			return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(alTail(inner)), env, stbl)), " != null")
		} else {
			return alCat("!", xarKtWrapRecv(xarKtRenderCond(inner, env, stbl)))
		}
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n >= 2)) {
		return xarFmtBinChain(
			xarKtRenderCondList(args, env, stbl, nil),
			func() any { if alEqual(hn, "and") { return "&&" }; return "||" }(),
			"    ",
			96,
		)
	} else {
		s := xarKtRenderExpr(expr, env, stbl)
		if alTruthy(xarKtBoolExprP(expr, env, stbl)) {
			return s
		} else {
			return alCat(xarKtWrapRecv(s), " != null")
		}
	}
}

// Map Alien arithmetic, bitwise, and comparison primitives to Kotlin infix operator tokens.
// local
func xarKtInfixOp(hn string) any {
	if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
		return "+"
	} else if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
		return "-"
	} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
		return "*"
	} else if (alEqual(hn, "/") || alEqual(hn, "fx/") || alEqual(hn, "f64/")) {
		return "/"
	} else if (alEqual(hn, "mod") || alEqual(hn, "fxmod")) {
		return "%"
	} else if alEqual(hn, "fxand") {
		return "and"
	} else if alEqual(hn, "fxor") {
		return "or"
	} else if alEqual(hn, "fxxor") {
		return "xor"
	} else if alEqual(hn, "fxshl") {
		return "shl"
	} else if alEqual(hn, "fxshr") {
		return "shr"
	} else if (alEqual(hn, "<") || alEqual(hn, "fx<") || alEqual(hn, "f64<")) {
		return "<"
	} else if (alEqual(hn, "<=") || alEqual(hn, "fx<=") || alEqual(hn, "f64<=")) {
		return "<="
	} else if (alEqual(hn, ">") || alEqual(hn, "fx>") || alEqual(hn, "f64>")) {
		return ">"
	} else if (alEqual(hn, ">=") || alEqual(hn, "fx>=") || alEqual(hn, "f64>=")) {
		return ">="
	} else if (alEqual(hn, "=") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "f64=") ||
		alEqual(hn, "eq") ||
		alEqual(hn, "equal")) {
		return "=="
	} else {
		return nil
	}
}

// Check whether a Kotlin infix operator is a comparison requiring chained `&&` for 3+ operands.
// local
func xarKtCmpOpP(op string) bool {
	return (alEqual(op, "<") ||
		alEqual(op, "<=") ||
		alEqual(op, ">") ||
		alEqual(op, ">=") ||
		alEqual(op, "=="))
}

// Expand variadic comparisons into pairwise Kotlin `&&` conjunctions.
// local
func xarKtRenderCmpChain(op string, vals any, acc any) string {
	if ((vals == nil) || (alTail(vals) == nil)) {
		return stringJoin(reverse(acc), " && ")
	} else {
		return xarKtRenderCmpChain(
			op,
			alTail(vals),
			alCons(alCat(alHead(vals), " ", op, " ", alHead(alTail(vals))), acc),
		)
	}
}

// Render an infix operand in Kotlin, parenthesizing nested binary or inline conditional subexpressions.
// local
func xarKtRenderInfixArg(arg any, env any, stbl any) string {
	s := xarKtRenderExpr(arg, env, stbl)
	if (pairp(arg) &&
		symbolp(alHead(arg)) &&
		(!((alLen(s) >= 5) && alTruthy(stringEqAt(s, 0, "run {")))) &&
		alTruthy(func() any {
			h := alStr(alHead(arg))
			return alOr(
				(!(xarKtInfixOp(h) == nil)),
				func() any {
					return alOr(xarStrEq2(h, "and", "or"), func() any { return (alEqual(h, "if") || alEqual(h, "null")) })
				},
			)
		}())) {
		return alCat("(", s, ")")
	} else {
		return s
	}
}

// Render a list of infix operands in Kotlin with precedence-safe parenthesization.
// local
func xarKtRenderInfixArgs(xs any, env any, stbl any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xarKtRenderInfixArgs(
			alTail(xs),
			env,
			stbl,
			alCons(xarKtRenderInfixArg(alHead(xs), env, stbl), acc),
		)
	}
}

// Render an Alien infix call in Kotlin, handling 0-ary identities, unary negation, and comparison chains.
// local
func xarKtRenderInfix(hn string, args any, env any, stbl any) string {
	op := xarKtInfixOp(hn)
	n := xarProperListLen(args)
	if (n == 0) {
		if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
			return "0L"
		} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
			return "1L"
		} else {
			return alCat(xarKtSanitizeIdent(hn, xarEnvKw(env)), "()")
		}
	} else if (n == 1) {
		a0 := xarKtRenderExpr(alHead(args), env, stbl)
		if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
			return alCat("-", xarKtWrapRecv(a0))
		} else if (alEqual(hn, "+") ||
			alEqual(hn, "fx+") ||
			alEqual(hn, "f64+") ||
			alEqual(hn, "*") ||
			alEqual(hn, "fx*") ||
			alEqual(hn, "f64*")) {
			return a0
		} else {
			return alCat(xarKtSanitizeIdent(hn, xarEnvKw(env)), "(", a0, ")")
		}
	} else if (alTruthy(xarKtCmpOpP(op)) && (n >= 3)) {
		return xarKtRenderCmpChain(op, xarKtRenderInfixArgs(args, env, stbl, nil), nil)
	} else {
		vals := xarKtRenderInfixArgs(args, env, stbl, nil)
		return stringJoin(vals, alCat(" ", op, " "))
	}
}

// Pair alternating key/value expressions into Kotlin `k to v` map entries.
// local
func xarKtMapPairs(vals any, acc any) any {
	if (vals == nil) {
		return reverse(acc)
	} else {
		k := alHead(vals)
		v := alListHeadOr(alTail(vals), "null")
		rem := func() any { if pairp(alTail(vals)) { return alTail(alTail(vals)) }; return nil }()
		return xarKtMapPairs(rem, alCons(alCat(k, " to ", v), acc))
	}
}

// Render `(map k1 v1 ...)` as Kotlin `emptyMap()` or `mapOf(k1 to v1, ...)`.
// local
func xarKtRenderMapExpr(args any, env any, stbl any) string {
	if (args == nil) {
		return "emptyMap()"
	} else {
		return xarFmtDelim(
			"mapOf(",
			")",
			xarKtMapPairs(xarKtRenderExprList(args, env, stbl, nil), nil),
			"    ",
			nil,
			96,
		)
	}
}

// Look up a prescanned Kotlin helper table entry using both module-resolved and bare lowercase keys.
func xarKtPrescanLookup(tbl string, hn string, env any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		m := alGet(stbl, tbl)
		if (m == nil) {
			return nil
		} else {
			tmod, mem := xarResolveModSym(hn, nil, env, stbl)
			k1 := func() any { if (tmod == nil) { return stringDowncase(hn) }; return alCat(tmod, "/", stringDowncase(mem)) }()
			h1 := alGet(m, k1)
			if (!(h1 == nil)) {
				return h1
			} else {
				cm := xarEnvCurmod(env)
				h2 := func() any { if (cm == nil) { return nil }; return alGet(m, alCat(cm, "/", stringDowncase(hn))) }()
				if (!(h2 == nil)) {
					return h2
				} else {
					return alGet(m, stringDowncase(hn))
				}
			}
		}
	}
}

// Qualify a prescanned Kotlin type name with its `object` namespace when referenced from outside that module.
func xarKtQualType(ownerMod any, tname string, env any, kw any) string {
	cm := xarEnvCurmod(env)
	if ((ownerMod == nil) || ((!(cm == nil)) && alEqual(cm, ownerMod))) {
		return tname
	} else {
		return alCat(xarKtModNs(ownerMod, kw), ".", tname)
	}
}

// Try rendering a prescanned struct constructor, property accessor, `.copy(...)` updater, predicate, or ADT constructor in Kotlin.
// local
func xarKtTryStructOrAdtCall(hn string, args any, n int64, env any, stbl any) any {
	kw := xarEnvKw(env)
	ctor := xarKtPrescanLookup("__kt_ctors", hn, env, stbl)
	acc := func() any { if ((ctor == nil) && (n == 1)) { return xarKtPrescanLookup("__kt_accs", hn, env, stbl) }; return nil }()
	upd := func() any { if ((ctor == nil) && (acc == nil) && (n == 2)) { return xarKtPrescanLookup("__kt_upds", hn, env, stbl) }; return nil }()
	pred := func() any { if ((ctor == nil) && (acc == nil) && (upd == nil) && (n == 1)) { return xarKtPrescanLookup("__kt_preds", hn, env, stbl) }; return nil }()
	vinfo := func() any { if ((ctor == nil) && (acc == nil) && (upd == nil) && (pred == nil)) { return xarKtPrescanLookup("__kt_adts", hn, env, stbl) }; return nil }()
	if (!(ctor == nil)) {
		sname := xarKtQualType(alAt(ctor, 0), alAt(ctor, 1), env, kw)
		vals := xarKtRenderExprList(args, env, stbl, nil)
		return alCat(sname, "(", stringJoin(vals, ", "), ")")
	} else if (!(acc == nil)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".", acc)
	} else if (!(upd == nil)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".copy(", upd, " = ", xarKtRenderExpr(alHead(alTail(args)), env, stbl), ")")
	} else if (!(pred == nil)) {
		return alCat("(", xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), " is ", xarKtQualType(alAt(pred, 0), alAt(pred, 1), env, kw), ")")
	} else if (!(vinfo == nil)) {
		owner := xarKtQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, kw)
		vcls := alAt(vinfo, 2)
		isObj := alAt(vinfo, 4)
		vals := xarKtRenderExprList(args, env, stbl, nil)
		if ((vals == nil) && alTruthy(isObj)) {
			return alCat(owner, ".", vcls)
		} else {
			return alCat(owner, ".", vcls, "(", stringJoin(vals, ", "), ")")
		}
	} else {
		return nil
	}
}

// Wrap a statement-oriented Alien form in a Kotlin `run { ... }` expression block.
func xarKtRenderIife(expr any, env any, stbl any) string {
	bstr := xarKtRenderStmts([]any{expr}, "expr", 1, env, stbl, nil)
	return alCat("run {\n", bstr, "}")
}

// Format Kotlin lambda parameters (`x: Long, y: String` or bare `x, y` when untyped).
// local
func xarKtFmtLambdaParams(pnames any, ptypes any, acc any) string {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		entry := func() any { if alEqual(ty, "Any?") { return nm }; return alCat(nm, ": ", ty) }()
		return xarKtFmtLambdaParams(alTail(pnames), alTail(ptypes), alCons(entry, acc))
	}
}

// Render a Kotlin lambda expression `{ x -> ... }`, keeping simple 1-expression lambdas inline.
// local
func xarKtRenderLambdaExpr(params any, rest any, env any, stbl any) string {
	_, _, body := xarSplitDefunBody(rest)
	pnames, ptypes, _, _, _, env2 := xarKtBindParams(params, nil, env, stbl)
	stbl2 := xarKtRecordParamTypes(pnames, ptypes, stbl)
	pstr := xarKtFmtLambdaParams(pnames, ptypes, nil)
	hdr := func() any { if (pnames == nil) { return "" }; return alCat(pstr, " ->") }()
	b1 := func() any { if (body == nil) { return []any{nil} }; return body }()
	if ((alTail(b1) == nil) && (!alTruthy(xarGoCompoundFormP(alHead(b1))))) {
		es := xarKtRenderExpr(alHead(b1), env2, stbl2)
		if ((stringFind(es, "\n", 0) < 0) && (alWrap((alLen(hdr) + alLen(es))) <= 84)) {
			if (alLen(hdr) == 0) {
				return alCat("{ ", es, " }")
			} else {
				return alCat("{ ", hdr, " ", es, " }")
			}
		} else {
			return alCat("{", func() any { if (alLen(hdr) == 0) { return "" }; return alCat(" ", hdr) }(), "\n", xarKtRenderStmts(b1, "expr", 1, env2, stbl2, nil), "}")
		}
	} else {
		return alCat("{", func() any { if (alLen(hdr) == 0) { return "" }; return alCat(" ", hdr) }(), "\n", xarKtRenderStmts(b1, "expr", 1, env2, stbl2, nil), "}")
	}
}

// Render a Kotlin multi-value constructor (`Pair`, `Triple`, or `listOf`).
func xarKtRenderValuesExpr(vals any) string {
	n := xarProperListLen(vals)
	if (n == 0) {
		return "Unit"
	} else if (n == 1) {
		return alHead(vals)
	} else if (n == 2) {
		return alCat("Pair(", alHead(vals), ", ", alHead(alTail(vals)), ")")
	} else if (n == 3) {
		return alCat("Triple(", alHead(vals), ", ", alHead(alTail(vals)), ", ", nth(2, vals), ")")
	} else {
		return xarFmtDelimPacked("listOf(", ")", vals, "    ", nil, 96)
	}
}

// Render a Kotlin array/list index expression as `Int` (`0` for literals, `idx.toInt()` for expressions).
// local
func xarKtRenderIdxExpr(e any, env any, stbl any) string {
	if (numberp(e) && (e >= -2147483648) && (e <= 2147483647)) {
		return alStr(e)
	} else {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(e, env, stbl)), ".toInt()")
	}
}

// Render a typed-vector or generic `vec-make` call as an idiomatic Kotlin array/list constructor.
// local
func xarKtRenderVecMake(hn string, cnt any, fill any, env any, stbl any) string {
	nstr := xarKtRenderIdxExpr(cnt, env, stbl)
	if alEqual(hn, "i64-vec-make") {
		return alCat("LongArray(", nstr, ") { ", xarKtRenderExpr(fill, env, stbl), " }")
	} else if alEqual(hn, "f64-vec-make") {
		return alCat("DoubleArray(", nstr, ") { ", xarKtRenderExpr(fill, env, stbl), " }")
	} else if alEqual(hn, "i32-vec-make") {
		return alCat("IntArray(", nstr, ") { ", xarKtRenderIdxExpr(fill, env, stbl), " }")
	} else if alEqual(hn, "f32-vec-make") {
		return alCat("FloatArray(", nstr, ") { ", xarKtWrapRecv(xarKtRenderExpr(fill, env, stbl)), ".toFloat() }")
	} else if alEqual(hn, "u8-vec-make") {
		return alCat("ByteArray(", nstr, ") { ", xarKtWrapRecv(xarKtRenderExpr(fill, env, stbl)), ".toByte() }")
	} else {
		return alCat("List(", nstr, ") { ", xarKtRenderExpr(fill, env, stbl), " }")
	}
}

// Render a quasiquoted list into a Kotlin `listOf(...)` or `Pair` chain while threading quasiquote depth.
// local
func xarKtRenderQqList(xs any, env any, stbl any, depth int64, acc any) string {
	if (xs == nil) {
		if (acc == nil) {
			return "emptyList()"
		} else {
			return xarFmtDelimPacked("listOf(", ")", reverse(acc), "    ", nil, 96)
		}
	} else if pairp(xs) {
		return xarKtRenderQqList(
			alTail(xs),
			env,
			stbl,
			depth,
			alCons(xarKtRenderQq(alHead(xs), env, stbl, depth), acc),
		)
	} else {
		return xarKtFoldCons(acc, xarKtRenderQq(xs, env, stbl, depth))
	}
}

// Render a quasiquoted template into Kotlin data expressions, evaluating `,x` / `,@x` only at depth 1.
func xarKtRenderQq(q any, env any, stbl any, depth int64) string {
	if (q == nil) {
		return "null"
	} else if alEq(q, true) {
		return "true"
	} else if numberp(q) {
		return xarKtIntLit(q)
	} else if f64p(q) {
		return xarKtF64Lit(q)
	} else if stringp(q) {
		return xarKtEscapeStr(q)
	} else if symbolp(q) {
		return xarKtEscapeStr(alStr(q))
	} else if vecp(q) {
		return xarKtRenderQqList(xarVecToList(q), env, stbl, depth, nil)
	} else if pairp(q) {
		if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote")) && pairp(alTail(q))) {
			if (depth == 1) {
				return xarKtRenderExpr(alHead(alTail(q)), env, stbl)
			} else {
				return alCat("listOf(\"unquote\", ", xarKtRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth - 1))), ")")
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote-splicing")) && pairp(alTail(q))) {
			if (depth == 1) {
				return alCat("alUnquoteSplice(", xarKtRenderExpr(alHead(alTail(q)), env, stbl), ")")
			} else {
				return alCat("listOf(\"unquote-splicing\", ", xarKtRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth - 1))), ")")
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("quasiquote")) && pairp(alTail(q))) {
			return alCat("listOf(\"quasiquote\", ", xarKtRenderQq(alHead(alTail(q)), env, stbl, alWrap((depth + 1))), ")")
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("__xa_vec_lit"))) {
			return xarKtRenderQqList(alTail(q), env, stbl, depth, nil)
		} else {
			return xarKtRenderQqList(q, env, stbl, depth, nil)
		}
	} else {
		return xarKtEscapeStr(formatSexp(q))
	}
}

// Render Kotlin collection, string, and conversion builtin expressions, returning nil if unhandled.
// local
func xarKtRenderStdBuiltin(hn string, args any, n int64, env any, stbl any) any {
	if alTruthy(xarStrEq2(hn, "and", "or")) {
		if (!pairp(args)) {
			if alEqual(hn, "and") {
				return "true"
			} else {
				return "false"
			}
		} else if ((n == 1) || (!pairp(alTail(args)))) {
			return xarKtRenderExpr(alHead(args), env, stbl)
		} else {
			return xarFmtBinChain(
				xarKtRenderCondList(args, env, stbl, nil),
				func() any { if alEqual(hn, "and") { return "&&" }; return "||" }(),
				"    ",
				96,
			)
		}
	} else if (alEqual(hn, "not") && (n == 1)) {
		return xarKtRenderCond(alCons(alSym("not"), args), env, stbl)
	} else if (alEqual(hn, "null") && (n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), " == null")
	} else if (alEqual(hn, "string-append") || alEqual(hn, "cat") || alEqual(hn, "str-cat")) {
		if (!pairp(args)) {
			return "\"\""
		} else if (!pairp(alTail(args))) {
			return xarKtRenderExpr(alHead(args), env, stbl)
		} else {
			return stringJoin(xarKtRenderInfixArgs(args, env, stbl, nil), " + ")
		}
	} else if ((alEqual(hn, "str") || alEqual(hn, "int->str") || alEqual(hn, "number-to-string")) && (n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".toString()")
	} else if (alEqual(hn, "string-to-number") && (n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".toLong()")
	} else if (alEqual(hn, "int") && (n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".toLong()")
	} else if (alEqual(hn, "f64") && (n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".toDouble()")
	} else if (alEqual(hn, "f64-floor") && (n == 1)) {
		return alCat("kotlin.math.floor(", xarKtRenderExpr(alHead(args), env, stbl), ")")
	} else if (alEqual(hn, "f64-ceil") && (n == 1)) {
		return alCat("kotlin.math.ceil(", xarKtRenderExpr(alHead(args), env, stbl), ")")
	} else if (alEqual(hn, "f64-trunc") && (n == 1)) {
		return alCat("kotlin.math.truncate(", xarKtRenderExpr(alHead(args), env, stbl), ")")
	} else if (alEqual(hn, "cons") && (n == 2)) {
		return alCat("Pair(", xarKtRenderExpr(alHead(args), env, stbl), ", ", xarKtRenderExpr(alHead(alTail(args)), env, stbl), ")")
	} else if (alEqual(hn, "car") && (n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".first")
	} else if (alEqual(hn, "cdr") && (n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".second")
	} else if ((alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "__xa_vec_lit")) && (n == 0)) {
		return "emptyList()"
	} else if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "__xa_vec_lit")) {
		return xarFmtDelimPacked("listOf(", ")", xarKtRenderExprList(args, env, stbl, nil), "    ", nil, 96)
	} else if (alEqual(hn, "make-map") && (n == 0)) {
		return "emptyMap()"
	} else if alEqual(hn, "map") {
		return xarKtRenderMapExpr(args, env, stbl)
	} else if ((alEqual(hn, "vec-make") ||
			alEqual(hn, "i64-vec-make") ||
			alEqual(hn, "f64-vec-make") ||
			alEqual(hn, "i32-vec-make") ||
			alEqual(hn, "f32-vec-make") ||
			alEqual(hn, "u8-vec-make")) &&
		(n == 2)) {
		return xarKtRenderVecMake(hn, alHead(args), alHead(alTail(args)), env, stbl)
	} else if ((alEqual(hn, "vec-ref") ||
			alEqual(hn, "at") ||
			alEqual(hn, "i64-vec-ref") ||
			alEqual(hn, "f64-vec-ref") ||
			alEqual(hn, "i32-vec-ref") ||
			alEqual(hn, "f32-vec-ref") ||
			alEqual(hn, "u8-vec-ref")) &&
		(n == 2)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), "[", xarKtRenderIdxExpr(alHead(alTail(args)), env, stbl), "]")
	} else if ((alEqual(hn, "map-get") || alEqual(hn, "get")) && (n == 2)) {
		return alOr(
			xarT15KtRecordGet(alHead(args), alHead(alTail(args)), env, stbl),
			func() any {
				return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), "[", xarKtRenderExpr(alHead(alTail(args)), env, stbl), "]")
			},
		)
	} else if ((alEqual(hn, "map-get-or") || alEqual(hn, "get-or")) && (n == 3)) {
		return alOr(
			xarT15KtRecordGetOr(alHead(args), alHead(alTail(args)), alHead(alTail(alTail(args))), env, stbl),
			func() any {
				return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".getOrDefault(", xarKtRenderExpr(alHead(alTail(args)), env, stbl), ", ", xarKtRenderExpr(alHead(alTail(alTail(args))), env, stbl), ")")
			},
		)
	} else if (alTruthy(xarStrEq2(hn, "has", "map-has")) && (n == 2)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".containsKey(", xarKtRenderExpr(alHead(alTail(args)), env, stbl), ")")
	} else if (alTruthy(xarStrEq2(hn, "put", "map-put")) && (n == 3)) {
		return alCat("(", xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), " + (", xarKtRenderExpr(alHead(alTail(args)), env, stbl), " to ", xarKtRenderExpr(alHead(alTail(alTail(args))), env, stbl), "))")
	} else if (alTruthy(xarStrEq2(hn, "del", "map-del")) && (n == 2)) {
		return alCat("(", xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), " - ", xarKtRenderExpr(alHead(alTail(args)), env, stbl), ")")
	} else if (alEqual(hn, "map-fold") && (n == 3)) {
		fnNm, e1 := xarKtEnvAlloc(alSym("mf_fn"), env)
		initNm, e2 := xarKtEnvAlloc(alSym("mf_init"), e1)
		mapNm, e3 := xarKtEnvAlloc(alSym("mf_map"), e2)
		accNm, e4 := xarKtEnvAlloc(alSym("mf_acc"), e3)
		kvNm, _ := xarKtEnvAlloc(alSym("mf_kv"), e4)
		return alCat("run { val ", fnNm, " = ", xarKtRenderExpr(alHead(args), env, stbl), "; val ", initNm, " = ", xarKtRenderExpr(alHead(alTail(args)), env, stbl), "; val ", mapNm, " = ", xarKtRenderExpr(alHead(alTail(alTail(args))), env, stbl), "; ", mapNm, ".entries.fold(", initNm, ") { ", accNm, ", ", kvNm, " -> ", fnNm, "(", accNm, ", ", kvNm, ".key, ", kvNm, ".value) } }")
	} else if (alEqual(hn, "string-length") && (n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".length")
	} else if (alEqual(hn, "len") && (n == 1)) {
		a0 := alHead(args)
		return alCat(xarKtWrapRecv(xarKtRenderExpr(a0, env, stbl)), func() any { if alTruthy(xarKtStrExprP(a0, env, stbl)) { return ".length" }; return ".size" }())
	} else if ((alEqual(hn, "vec-len") ||
			alEqual(hn, "map-len") ||
			alEqual(hn, "length") ||
			alEqual(hn, "i64-vec-len") ||
			alEqual(hn, "f64-vec-len") ||
			alEqual(hn, "i32-vec-len") ||
			alEqual(hn, "f32-vec-len") ||
			alEqual(hn, "u8-vec-len")) &&
		(n == 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), ".size")
	} else if (alEqual(hn, "print") && (n == 1)) {
		return alCat("println(", xarKtRenderExpr(alHead(args), env, stbl), ")")
	} else if (alEqual(hn, "print") && (n > 1)) {
		return alCat("println(listOf(", stringJoin(xarKtRenderExprList(args, env, stbl, nil), ", "), ").joinToString(\" \"))")
	} else {
		return nil
	}
}

// Dispatch symbol-headed call expressions to Kotlin special forms, builtins, struct/ADT ops, or user calls.
// local
func xarKtRenderBuiltinExpr(expr any, env any, stbl any) string {
	hd := alHead(expr)
	args := alTail(expr)
	hn := alStr(hd)
	n := xarProperListLen(args)
	if alEqual(hn, "__xar_t15_call") {
		return xarT15KtRenderCall(args, env, stbl)
	} else if alEqual(hn, "__xar_t15_generic") {
		return xarT15KtRenderGenericCall(args, env, stbl)
	} else if alEqual(hn, "__xar_t18b_dyn_pack") {
		return xarT18bKtDynPack(args, env, stbl)
	} else if alEqual(hn, "__xar_t18b_dyn_call") {
		return xarT18bKtDynCall(args, env, stbl)
	} else if alEqual(hn, "__xar_t21_vecop") {
		return xarT21RenderKotlin(args, env, stbl)
	} else if ((!alTruthy(xarGoSpecialHeadP(hn))) && (!(alGet(xarEnvRmap(env), hn) == nil))) {
		return xarFmtDelimPacked(
			alCat(xarKtEnvLookup(hn, env, stbl), "("),
			")",
			xarKtRenderExprList(args, env, stbl, nil),
			"    ",
			nil,
			96,
		)
	} else if alEqual(hn, "quote") {
		if pairp(args) {
			return xarKtRenderQuote(alHead(args))
		} else {
			return "null"
		}
	} else if alEqual(hn, "quasiquote") {
		if pairp(args) {
			return xarKtRenderQq(alHead(args), env, stbl, 1)
		} else {
			return "null"
		}
	} else if (alEqual(hn, "unquote") && (n == 1)) {
		return xarKtRenderExpr(alHead(args), env, stbl)
	} else if (alEqual(hn, "unquote-splicing") && (n == 1)) {
		return alCat("alUnquoteSplice(", xarKtRenderExpr(alHead(args), env, stbl), ")")
	} else if alEqual(hn, "catch-return") {
		return alCat("alCatchReturn {\n", xarKtRenderStmts(
			func() any { if (args == nil) { return []any{nil} }; return args }(),
			"expr",
			1,
			env,
			stbl,
			nil,
		), "}")
	} else if alEqual(hn, "return-val") {
		return alCat("alReturnVal(", func() any { if (args == nil) { return "null" }; return xarKtRenderExpr(alHead(args), env, stbl) }(), ")")
	} else if alEqual(hn, "->>") {
		return xarKtRenderExpr(xarDesugarThread(args, env), env, stbl)
	} else if alTruthy(xarKtInfixOp(hn)) {
		return xarKtRenderInfix(hn, args, env, stbl)
	} else if (alEqual(hn, "if") && (n >= 2)) {
		c := xarKtStripOuterParens(xarKtRenderCond(alHead(args), env, stbl))
		th := xarKtRenderExpr(alHead(alTail(args)), env, stbl)
		el := func() any { if (n >= 3) { return xarKtRenderExpr(alHead(alTail(alTail(args))), env, stbl) }; return "null" }()
		if (alTruthy(xarStrContainsP(c, "\n")) ||
			alTruthy(xarStrContainsP(th, "\n")) ||
			alTruthy(xarStrContainsP(el, "\n"))) {
			return xarKtRenderIife(expr, env, stbl)
		} else {
			return alCat("if (", c, ") ", th, " else ", el)
		}
	} else if (alEqual(hn, "funcall") && (n >= 1)) {
		return alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(args), env, stbl)), "(", stringJoin(xarKtRenderExprList(alTail(args), env, stbl, nil), ", "), ")")
	} else if alEqual(hn, "values") {
		return xarKtRenderValuesExpr(xarKtRenderExprList(args, env, stbl, nil))
	} else if alEqual(hn, "lambda") {
		if pairp(args) {
			return xarKtRenderLambdaExpr(alHead(args), alTail(args), env, stbl)
		} else {
			return xarKtRenderLambdaExpr(nil, nil, env, stbl)
		}
	} else if alEqual(hn, "error") {
		vals := xarKtRenderExprList(args, env, stbl, nil)
		return alCat("error(", alListHeadOr(vals, "\"error\""), ")")
	} else if (alEqual(hn, "let") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "while")) {
		return xarKtRenderIife(expr, env, stbl)
	} else {
		std := xarKtRenderStdBuiltin(hn, args, n, env, stbl)
		if (!(std == nil)) {
			return std
		} else if alTruthy(xarT21aCallP(hn, env, stbl)) {
			return xarT21aKtCall(hn, args, env, stbl)
		} else {
			sa := xarKtTryStructOrAdtCall(hn, args, n, env, stbl)
			if (!(sa == nil)) {
				return sa
			} else {
				return xarFmtDelimPacked(
					alCat(xarKtEnvLookup(hn, env, stbl), "("),
					")",
					xarKtRenderExprList(args, env, stbl, nil),
					"    ",
					nil,
					96,
				)
			}
		}
	}
}

// Render any Alien expression in value position to an idiomatic Kotlin expression string.
func xarKtRenderExpr(expr any, env any, stbl any) string {
	if alTruthy(xarT18MarkerP(expr)) {
		return xarT18Expr(expr, env, stbl, "kotlin")
	} else if (expr == nil) {
		return "null"
	} else if (alEq(expr, true) && (alGet(xarEnvRmap(env), "t") == nil)) {
		return "true"
	} else if numberp(expr) {
		return xarKtIntLit(expr)
	} else if f64p(expr) {
		return xarKtF64Lit(expr)
	} else if stringp(expr) {
		return xarKtEscapeStr(expr)
	} else if symbolp(expr) {
		raw := alStr(expr)
		if (alGet(xarEnvRmap(env), raw) == nil) {
			vinfo := xarKtPrescanLookup("__kt_adts", raw, env, stbl)
			if ((!(vinfo == nil)) && alTruthy(alAt(vinfo, 3))) {
				owner := xarKtQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, xarEnvKw(env))
				vcls := alAt(vinfo, 2)
				if alTruthy(alAt(vinfo, 4)) {
					return alCat(owner, ".", vcls)
				} else {
					return alCat(owner, ".", vcls, "()")
				}
			} else {
				return xarKtEnvLookup(raw, env, stbl)
			}
		} else {
			return xarKtEnvLookup(raw, env, stbl)
		}
	} else if vecp(expr) {
		vals := xarKtRenderExprList(xarVecToList(expr), env, stbl, nil)
		if (vals == nil) {
			return "emptyList()"
		} else {
			return xarFmtDelimPacked("listOf(", ")", vals, "    ", nil, 96)
		}
	} else if pairp(expr) {
		if symbolp(alHead(expr)) {
			return xarKtRenderBuiltinExpr(expr, env, stbl)
		} else {
			return xarFmtDelimPacked(
				alCat(xarKtWrapRecv(xarKtRenderExpr(alHead(expr), env, stbl)), "("),
				")",
				xarKtRenderExprList(alTail(expr), env, stbl, nil),
				"    ",
				nil,
				96,
			)
		}
	} else {
		return "null"
	}
}

