// [Alien pure view (go) | 42 fns, 0 structs | 8 effectful]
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

// Print CLI usage and option descriptions for alien-opt.
// !caps: !io
func xaoPrintHelp() any {
	print("Alien Proof-Carrying E-Graph AST Optimizer")
	print("")
	print("Usage: alien-opt [options]")
	print("  --file <in.aln>                 Input Alien source file to optimize")
	print("  --out <out.aln>                 Output optimized Alien path (default: stdout)")
	print("  --lib-dir <dir>                 Module search root for (import ...) (repeatable)")
	print("  --emit-lean-proof <out.lean>    Emit kernel-checkable Lean 4 optimization certificate")
	print("  --laws <laws.aln>              Optional custom (law ...) / (bidi-law ...) file")
	print("  --iters <N>                     Max e-graph saturation iterations (default: 4)")
	print("  --node-cap <N>                  Max e-nodes per expression (default: 250)")
	print("  --stats                         Print OPT stats line")
	print("  --equiv-orig                    Output will be checked by alien-verify --equiv-orig: defer laws it does not model (literal map get)")
	print("  --list-builtin-laws             List built-in rewrite law names (one per line)")
	print("  --list-builtin-law-definitions  List exact built-in law definitions")
	print("  --self-test                     Run built-in verification & parity test suite")
	print("  --help, -h                      Show this help message")
	return 0
}

// Serialize a compiled built-in law's patterns and guards for --list-builtin-law-definitions.
func xaoLawDefinition(law any) any {
	return []any{
		xaoLawName(law),
		xaoLawBidi(law),
		xaoLawVars(law),
		xaoLawLhs(law),
		xaoLawRhs(law),
		xaoLawFwdPure(law),
		xaoLawBwdPure(law),
		xaoLawFwdReqs(law),
		xaoLawBwdReqs(law),
	}
}

// Print each built-in rewrite law's name or full compiled definition.
// !caps: !io
func xaoPrintBuiltinLawsLoop(laws any, definitions any) any {
	if (laws == nil) {
		return 0
	} else {
		law := alHead(laws)
		print(func() any { if alTruthy(definitions) { return formatSexp(xaoLawDefinition(law)) }; return alStr(xaoLawName(law)) }())
		return xaoPrintBuiltinLawsLoop(alTail(laws), definitions)
	}
}

// Entrypoint for --list-builtin-laws and --list-builtin-law-definitions.
// !caps: !io
func xaoListBuiltinLaws(definitions any) any {
	return xaoPrintBuiltinLawsLoop(xaoBuiltinLaws(), definitions)
}

// Construct the default CLI options map (iters=4, node-cap=250, lib-dirs=nil).
func xaoDefaultOpts() XaoOptsMap {
	return alNarrow[XaoOptsMap](alPut(alPut(alPut(map[any]any{}, "iters", 4), "node-cap", 250), "lib-dirs", nil))
}

// Consume a required string option value during CLI argument parsing.
func xaoTakeStr(flag string, rest XaoStrList, opts XaoOptsMap, key string) struct{ Head bool; Tail any } {
	if (rest == nil) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("missing value for ", flag)}
	} else {
		return xaoParseArgsLoop(alTail(rest), alPut(opts, key, alHead(rest)))
	}
}

// Consume a repeatable --lib-dir option value, preserving CLI order after reversing on use.
func xaoTakeLibDir(flag string, rest XaoStrList, opts XaoOptsMap) struct{ Head bool; Tail any } {
	if (rest == nil) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("missing value for ", flag)}
	} else {
		prev := alGet(opts, "lib-dirs")
		return xaoParseArgsLoop(alTail(rest), alPut(opts, "lib-dirs", alCons(alHead(rest), prev)))
	}
}

// Consume, parse, and range-check a required non-negative integer option value (0..1000000) during CLI argument parsing.
func xaoTakeUint(flag string, rest XaoStrList, opts XaoOptsMap, key string) struct{ Head bool; Tail any } {
	if (rest == nil) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("missing integer value for ", flag)}
	} else {
		val := xaoParseUint(alHead(rest))
		if ((val == nil) || (val > 1000000)) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("invalid non-negative integer for ", flag, " (expected 0..1000000): ", alHead(rest))}
		} else {
			return xaoParseArgsLoop(alTail(rest), alPut(opts, key, val))
		}
	}
}

// Parse alien-opt CLI flags and option arguments into an options map.
func xaoParseArgsLoop(args XaoStrList, opts XaoOptsMap) struct{ Head bool; Tail any } {
	if (args == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: opts}
	} else {
		a := alHead(args)
		rest := alTail(args)
		if (alEqual(a, "--help") || alEqual(a, "-h")) {
			return xaoParseArgsLoop(rest, alPut(opts, "help", true))
		} else if alEqual(a, "--file") {
			return xaoTakeStr(a, rest, opts, "file")
		} else if alEqual(a, "--out") {
			return xaoTakeStr(a, rest, opts, "out")
		} else if alEqual(a, "--lib-dir") {
			return xaoTakeLibDir(a, rest, opts)
		} else if alEqual(a, "--emit-lean-proof") {
			return xaoTakeStr(a, rest, opts, "emit-lean-proof")
		} else if alEqual(a, "--laws") {
			return xaoTakeStr(a, rest, opts, "laws")
		} else if alEqual(a, "--iters") {
			return xaoTakeUint(a, rest, opts, "iters")
		} else if alEqual(a, "--node-cap") {
			return xaoTakeUint(a, rest, opts, "node-cap")
		} else if alEqual(a, "--stats") {
			return xaoParseArgsLoop(rest, alPut(opts, "stats", true))
		} else if alEqual(a, "--equiv-orig") {
			return xaoParseArgsLoop(rest, alPut(opts, "equiv-orig", true))
		} else if alEqual(a, "--list-builtin-laws") {
			return xaoParseArgsLoop(rest, alPut(opts, "list-builtin-laws", true))
		} else if alEqual(a, "--list-builtin-law-definitions") {
			return xaoParseArgsLoop(rest, alPut(opts, "list-builtin-law-definitions", true))
		} else if alEqual(a, "--self-test-in") {
			return xaoTakeStr(a, rest, opts, "self-test-in")
		} else if alEqual(a, "--self-test") {
			return xaoParseArgsLoop(rest, alPut(opts, "self-test", true))
		} else if alEqual(a, "--") {
			if (rest == nil) {
				return struct{ Head bool; Tail any }{Head: true, Tail: opts}
			} else {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("unexpected argument after --: ", alHead(rest))}
			}
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("unknown argument: ", a)}
		}
	}
}

// Record a macro name in unqualified, module-qualified, and alias-qualified forms for the macro-call guard.
func xaoMgAddMacro(name AlSym, mname any, alias any, m XaoSymSet) XaoSymSet {
	m1 := alPut(m, name, true)
	m2 := func() any { if (mname == nil) { return m1 }; return alPut(m1, alSym(alCat(mname, "/", alStr(name))), true) }()
	if (alias == nil) {
		return m2
	} else {
		return alNarrow[XaoSymSet](alPut(m2, alSym(alCat(alias, "/", alStr(name))), true))
	}
}

// Collect all defmacro names defined directly or inside nested (module ...) forms.
func xaoMgCollect(forms []any, mname any, alias any, m XaoSymSet) XaoSymSet {
	if (forms == nil) {
		return m
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("defmacro")) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			return xaoMgCollect(alTail(forms), mname, alias, xaoMgAddMacro(alHead(alTail(f)), mname, alias, m))
		} else if (pairp(f) && alEq(alHead(f), alSym("module")) && alTruthy(xaoProperListP(f))) {
			subm := func() any { if (pairp(alTail(f)) && symbolp(alHead(alTail(f)))) { return stringDowncase(alStr(alHead(alTail(f)))) }; return mname }()
			subAl := func() any { if ((!(mname == nil)) && alEqual(subm, mname)) { return alias }; return nil }()
			return xaoMgCollect(alTail(forms), mname, alias, xaoMgCollect(alTail(alTail(f)), subm, subAl, m))
		} else {
			return xaoMgCollect(alTail(forms), mname, alias, m)
		}
	}
}

// Collect defmacro names from an in-file `(module <target-mname> ...)` definition under both module and `:as` alias prefixes.
func xaoMgCollectInFileMod(forms []any, targetMname string, alias any, m XaoSymSet) XaoSymSet {
	if (forms == nil) {
		return m
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			alTruthy(xaoProperListP(f)) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			subm := stringDowncase(alStr(alHead(alTail(f))))
			m1 := func() any { if alEqual(subm, targetMname) { return xaoMgCollect(alTail(alTail(f)), targetMname, alias, m) }; return xaoMgCollectInFileMod(alTail(alTail(f)), targetMname, alias, m) }()
			return xaoMgCollectInFileMod(alTail(forms), targetMname, alias, m1)
		} else {
			return xaoMgCollectInFileMod(alTail(forms), targetMname, alias, m)
		}
	}
}

// all (import ...) forms, recursing into (module ...) bodies
func xaoMgImports(forms []any, acc []any) []any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("import"))) {
			return xaoMgImports(alTail(forms), alCons(f, acc))
		} else if (pairp(f) && alEq(alHead(f), alSym("module")) && alTruthy(xaoProperListP(f))) {
			return xaoMgImports(alTail(forms), xaoMgImports(alTail(alTail(f)), acc))
		} else {
			return xaoMgImports(alTail(forms), acc)
		}
	}
}

// Check whether an imported module name is already defined inside the current source file.
func xaoMgInFileModuleP(forms []any, mname string) bool {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			alTruthy(xaoProperListP(f)) &&
			symbolp(alHead(alTail(f)))) {
			return (alEqual(stringDowncase(alStr(alHead(alTail(f)))), mname) ||
				alTruthy(xaoMgInFileModuleP(alTail(alTail(f)), mname)) ||
				alTruthy(xaoMgInFileModuleP(alTail(forms), mname)))
		} else {
			return xaoMgInFileModuleP(alTail(forms), mname)
		}
	}
}

// Return true if a string contains a '/' separator byte.
func xaoStrHasSlash(s string) bool {
	return xaoStrHasSlashLoop(s, 0)
}

// Byte-scan loop testing whether a string contains '/'.
func xaoStrHasSlashLoop(s string, i int64) bool {
	if (i >= alLen(s)) {
		return nil
	} else if (alAt(s, i) == 47) {
		return true
	} else {
		return xaoStrHasSlashLoop(s, alWrap((i + 1)))
	}
}

// Probe candidate search roots in order for a validated module relative path, failing closed on stat I/O errors.
// !caps: (!fs-ro !try)
func xaoMgFindModInRoots(roots XaoStrList, rel1 string, rel2 any) any {
	if (roots == nil) {
		return nil
	} else {
		root := alHead(roots)
		p1 := xaoPathJoin(root, rel1)
		r1 := xaoModFileProbe(p1)
		if alEq(r1, alSym("err")) {
			return alSym("err")
		} else if alEq(r1, true) {
			return p1
		} else if (!(rel2 == nil)) {
			p2 := xaoPathJoin(root, rel2)
			r2 := xaoModFileProbe(p2)
			if alEq(r2, alSym("err")) {
				return alSym("err")
			} else if alEq(r2, true) {
				return p2
			} else {
				return xaoMgFindModInRoots(alTail(roots), rel1, rel2)
			}
		} else {
			return xaoMgFindModInRoots(alTail(roots), rel1, rel2)
		}
	}
}

// Locate an external module file across entry-dir and --lib-dir roots using dotted-to-path mapping.
// !caps: (!fs-ro !try)
func xaoMgFindModFile(roots XaoStrList, rawName string, mname string) any {
	rel1 := xaoModNameToRelpath(rawName)
	rel2 := func() any { if alEqual(rawName, mname) { return nil }; return xaoModNameToRelpath(mname) }()
	return xaoMgFindModInRoots(roots, rel1, rel2)
}

// Collect exported type declarations from an external imported module file (wrapped or bare) into `mod-tdecls`, returning `(ok-p . updated-mod-tdecls)`.
// local
func xaoCollectExtModTdecls(extForms []any, mname string, modTdecls any) any {
	ar := xaoCollectAndValidateAliasesWith(extForms, map[any]any{}, modTdecls)
	if (alAt(ar, 0) == nil) {
		return alCons(nil, modTdecls)
	} else {
		al := alAt(ar, 1)
		mt1 := alAt(ar, 2)
		seen := alAt(ar, 3)
		if alTruthy(xaoHasTopModuleP(extForms, mname)) {
			return alCons(true, mt1)
		} else {
			er := xaoCollectModBodyExps(extForms, map[any]any{}, nil)
			exptm := xaoProjectExportedTdeclsLoop(mapKeys(seen), al, alHead(er), alTail(er), map[any]any{})
			return alCons(true, alPut(mt1, mname, exptm))
		}
	}
}

// Read and parse one imported module file, reusing a parse already made in this resolution (the same path is
// imported by many modules and the result depends only on the file): returns (vec ok-p forms pcache).
// local
// !caps: (!fs-ro !try)
func xaoMgReadModule(path string, pcache any) []any {
	hit := alMapGetOr(pcache, path, nil)
	if (!(hit == nil)) {
		return []any{true, hit, pcache}
	} else {
		rd := xaTry(
			func() any {
				return readFile(path)
			},
		)
		if (!(alEq(alAt(rd, 0), alSym("ok")))) {
			return []any{nil, nil, pcache}
		} else {
			pr := xaoParseProgramRaw(alAt(rd, 1))
			if (alHead(pr) == nil) {
				return []any{nil, nil, pcache}
			} else {
				return []any{true, alTail(pr), alPut(pcache, path, alTail(pr))}
			}
		}
	}
}

// Resolve (import ...) declarations recursively across entry-dir and --lib-dir roots, returning macros, unresolved flag, exports, leaked top shadows, external strict flag, visited paths, exported module type declarations, and the module parse cache.
// local
// !caps: (!fs-ro !try)
func xaoMgImportLoopT(imps []any, forms []any, searchRoots XaoStrList, m XaoSymSet, unres bool, modExps XaoModExports, extTop XaoShadowSet, extStrict bool, visited XaoStrSet, modTdecls any, pc any) (XaoSymSet, bool, XaoModExports, XaoShadowSet, bool, XaoStrSet, any, any) {
	if (imps == nil) {
		return m, unres, modExps, extTop, extStrict, visited, modTdecls, pc
	} else {
		imp := alHead(imps)
		rawName := func() any { if (pairp(alTail(imp)) && symbolp(alHead(alTail(imp)))) { return alStr(alHead(alTail(imp))) }; return nil }()
		mname := func() any { if (rawName == nil) { return nil }; return stringDowncase(rawName) }()
		opts := func() any { if ((!(rawName == nil)) && alTruthy(xaoProperListP(imp))) { return xaoParseImportOptsStrict(alTail(alTail(imp)), nil, nil, nil) }; return []any{nil, nil, nil, nil} }()
		optsOk := alAt(opts, 0)
		alias := alAt(opts, 1)
		if ((rawName == nil) || (optsOk == nil) || (!alTruthy(xaoValidModNameP(rawName)))) {
			return xaoMgImportLoopT(
				alTail(imps),
				forms,
				searchRoots,
				m,
				true,
				modExps,
				extTop,
				extStrict,
				visited,
				modTdecls,
				pc,
			)
		} else if alTruthy(xaoMgInFileModuleP(forms, mname)) {
			m1 := xaoMgCollectInFileMod(forms, mname, alias, m)
			return xaoMgImportLoopT(
				alTail(imps),
				forms,
				searchRoots,
				m1,
				unres,
				modExps,
				extTop,
				extStrict,
				visited,
				modTdecls,
				pc,
			)
		} else {
			path := xaoMgFindModFile(searchRoots, rawName, mname)
			if ((path == nil) || alEq(path, alSym("err"))) {
				return xaoMgImportLoopT(
					alTail(imps),
					forms,
					searchRoots,
					m,
					true,
					modExps,
					extTop,
					extStrict,
					visited,
					modTdecls,
					pc,
				)
			} else {
				rm := xaoMgReadModule(path, pc)
				pc1 := alAt(rm, 2)
				if (alAt(rm, 0) == nil) {
					return xaoMgImportLoopT(
						alTail(imps),
						forms,
						searchRoots,
						m,
						true,
						modExps,
						extTop,
						extStrict,
						visited,
						modTdecls,
						pc1,
					)
				} else {
					extForms := alAt(rm, 1)
					m1 := xaoMgCollect(extForms, mname, alias, m)
					if alHas(visited, path) {
						return xaoMgImportLoopT(
							alTail(imps),
							forms,
							searchRoots,
							m1,
							unres,
							modExps,
							extTop,
							extStrict,
							visited,
							modTdecls,
							pc1,
						)
					} else if (alLen(visited) >= 256) {
						return xaoMgImportLoopT(
							alTail(imps),
							forms,
							searchRoots,
							m1,
							true,
							modExps,
							extTop,
							extStrict,
							visited,
							modTdecls,
							pc1,
						)
					} else {
						vis1 := alPut(visited, path, true)
						subImps := xaoMgImports(extForms, nil)
						m2, unres2, me2, et2, es2, vis2, mt2, pc2 := xaoMgImportLoopT(
	subImps,
	extForms,
	searchRoots,
	m1,
	unres,
	modExps,
	extTop,
	extStrict,
	vis1,
	modTdecls,
	pc1,
)
						me3 := xaoCollectExtModExports(extForms, mname, me2)
						scExt := xaoMgScanToplevel(extForms, es2, m2)
						mtr := xaoCollectExtModTdecls(extForms, mname, mt2)
						es3 := alOr(alHead(scExt), func() any { return (alHead(mtr) == nil) })
						m3 := alTail(scExt)
						etLocal := xaoApplyImportsInBody(extForms, me3, xaoCollectTopShadow(extForms, map[any]any{}))
						et3 := xaoShadowMergeOpOnly(et2, etLocal)
						return xaoMgImportLoopT(
							alTail(imps),
							forms,
							searchRoots,
							m3,
							unres2,
							me3,
							et3,
							es3,
							vis2,
							alTail(mtr),
							pc2,
						)
					}
				}
			}
		}
	}
}

// Stack-walk an expression to detect any list headed by a known macro name. Quoted data is walked too: `(quote ...)`
// is also a case/cond/match clause or a binding named quote, and over-approximating only keeps more defs verbatim.
func xaoMgWalk(stk []any, macros any) bool {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if (!pairp(e)) {
			return xaoMgWalk(alTail(stk), macros)
		} else if (alEq(alHead(e), alSym("pack-dyn")) && pairp(alTail(e))) {
			return xaoMgWalk(xaoMgPushElems(alTail(alTail(e)), alTail(stk)), macros)
		} else if (symbolp(alHead(e)) && alHas(macros, alHead(e))) {
			return true
		} else {
			return xaoMgWalk(xaoMgPushElems(e, alTail(stk)), macros)
		}
	}
}

// Push proper list elements onto the macro-guard traversal stack.
func xaoMgPushElems(l any, stk []any) []any {
	if pairp(l) {
		return xaoMgPushElems(alTail(l), alCons(alHead(l), stk))
	} else {
		return stk
	}
}

// Module form shape the optimizer recurses into (shared by the optimizer, the protect pass and the restore pass).
func xaoOptModuleFormP(f any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("module")) &&
		(xaoProperListLen(f) >= 2) &&
		symbolp(alHead(alTail(f))))
}

// Trait declaration shape `(trait (TraitName tyvar ...) member-spec ...)` (Wave-T9C, and the Wave-T15 N-ary and
// associated-type forms): recognized only so the form is kept verbatim and its method names shadow same-named
// builtins. Any other `trait` form makes the guarded entry keep the whole program verbatim.
func xaoOptTraitFormP(f any) bool {
	return xaoT15TraitFormP(f)
}

// Concrete impl shape `(impl (TraitName T1 ... Tn) member ...)` the optimizer recurses into (shared by the optimizer,
// defun counting, the protect pass and the restore pass); each implemented type may be any type name, builtins
// included, or a container application such as `(list i64)`. The Wave-T15 shared rule keeps it apart from the
// parameterized shape.
func xaoOptImplFormP(f any) bool {
	return xaoT15CimplFormP(f)
}

// Recognize an implemented type in an impl header: a plain type name or a container application such as
// `(list i64)` or `(pair a b)`, never an empty or non-symbol-headed form.
func xaoImplTypeExprOkP(ty any) bool {
	return (alTruthy(xaoNonNilSymP(ty)) ||
		(pairp(ty) &&
			alTruthy(xaoProperListP(ty)) &&
			pairp(alTail(ty)) &&
			alTruthy(xaoNonNilSymP(alHead(ty)))))
}

// Parameterized impl shape `(impl (a (b Trait ...) ...) (TraitName P1 ... Pn) member ...)`: the variable list (bare
// or trait-bounded) precedes the applied head. Recognized so its members optimize like a plain impl's while the
// variable list and head are reprinted verbatim; the Wave-T15 shared rule keeps it apart from the concrete shape.
func xaoOptParamImplFormP(f any) bool {
	return xaoT15PimplFormP(f)
}

// Member forms of a recognized impl block: a parameterized impl carries its constraint list and applied head type
// before the members, a plain Wave-T9C impl only its `(Trait Type)` header.
func xaoImplMemberForms(f any) any {
	if alTruthy(xaoOptParamImplFormP(f)) {
		return alTail(alTail(alTail(f)))
	} else {
		return alTail(alTail(f))
	}
}

// Defun form shape the per-defun optimizer accepts, shared by the top-level branch, impl members and defun counting.
func xaoOptDefunFormP(f any) bool {
	return (pairp(f) &&
		alTruthy(xaoDefunHeadP(alHead(f))) &&
		(xaoProperListLen(f) >= 4) &&
		alTruthy(xaoFnHdrValidP(alHead(alTail(f)))) &&
		alTruthy(xaoProperListP(nth(2, f))))
}

// Def form the optimizer would rewrite whose tail mentions a known macro call, so it must be kept verbatim.
func xaoMgGuardedDefP(f any, macros any) bool {
	return (pairp(f) &&
		alTruthy(xaoDefunHeadP(alHead(f))) &&
		(xaoProperListLen(f) >= 4) &&
		alTruthy(xaoFnHdrValidP(alHead(alTail(f)))) &&
		alTruthy(xaoProperListP(nth(2, f))) &&
		alTruthy(xaoMgWalk(alTail(alTail(alTail(f))), macros)))
}

// Swap each guarded def for a same-header placeholder with an atom body (never rewritten, still shadows its name);
// returns (values forms count). Nothing in-band marks it: the restore pass matches forms by position.
func xaoMgProtectLoop(forms []any, macros any, acc []any, n int64) ([]any, int64) {
	if (forms == nil) {
		return reverse(acc), n
	} else {
		f := alHead(forms)
		if alTruthy(xaoOptModuleFormP(f)) {
			sub, n2 := xaoMgProtectLoop(alTail(alTail(f)), macros, nil, n)
			return xaoMgProtectLoop(
				alTail(forms),
				macros,
				alCons(alCons(alSym("module"), alCons(alHead(alTail(f)), sub)), acc),
				n2,
			)
		} else if alTruthy(xaoOptImplFormP(f)) {
			sub, n2 := xaoMgProtectLoop(alTail(alTail(f)), macros, nil, n)
			return xaoMgProtectLoop(
				alTail(forms),
				macros,
				alCons(alCons(alSym("impl"), alCons(alHead(alTail(f)), sub)), acc),
				n2,
			)
		} else if alTruthy(xaoOptParamImplFormP(f)) {
			sub, n2 := xaoMgProtectLoop(alTail(alTail(alTail(f))), macros, nil, n)
			return xaoMgProtectLoop(
				alTail(forms),
				macros,
				alCons(alCons(alSym("impl"), alCons(alHead(alTail(f)), alCons(nth(2, f), sub))), acc),
				n2,
			)
		} else if alTruthy(xaoMgGuardedDefP(f, macros)) {
			return xaoMgProtectLoop(
				alTail(forms),
				macros,
				alCons([]any{alHead(f), alHead(alTail(f)), nth(2, f), nil}, acc),
				alWrap((n + 1)),
			)
		} else {
			return xaoMgProtectLoop(alTail(forms), macros, alCons(f, acc), n)
		}
	}
}

// Walk original and optimized forms in lockstep (the optimizer keeps form count and order), putting every guarded
// def back verbatim; returns (ok . forms), ok = nil on any shape mismatch so the caller can fail closed.
func xaoMgRestoreLoop(forms []any, oforms []any, macros any, acc []any) struct{ Head bool; Tail any } {
	if (forms == nil) {
		if (oforms == nil) {
			return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
		}
	} else if (!pairp(oforms)) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
	} else {
		f := alHead(forms)
		of := alHead(oforms)
		if alTruthy(xaoOptModuleFormP(f)) {
			if (pairp(of) &&
				alEq(alHead(of), alSym("module")) &&
				pairp(alTail(of)) &&
				alEqual(alHead(alTail(of)), alHead(alTail(f)))) {
				sub := xaoMgRestoreLoop(alTail(alTail(f)), alTail(alTail(of)), macros, nil)
				if alTruthy(alHead(sub)) {
					return xaoMgRestoreLoop(
						alTail(forms),
						alTail(oforms),
						macros,
						alCons(alCons(alSym("module"), alCons(alHead(alTail(f)), alTail(sub))), acc),
					)
				} else {
					return sub
				}
			} else {
				return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
			}
		} else if alTruthy(xaoOptImplFormP(f)) {
			if (pairp(of) &&
				alEq(alHead(of), alSym("impl")) &&
				pairp(alTail(of)) &&
				alEqual(alHead(alTail(of)), alHead(alTail(f)))) {
				sub := xaoMgRestoreLoop(alTail(alTail(f)), alTail(alTail(of)), macros, nil)
				if alTruthy(alHead(sub)) {
					return xaoMgRestoreLoop(
						alTail(forms),
						alTail(oforms),
						macros,
						alCons(alCons(alSym("impl"), alCons(alHead(alTail(f)), alTail(sub))), acc),
					)
				} else {
					return sub
				}
			} else {
				return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
			}
		} else if alTruthy(xaoOptParamImplFormP(f)) {
			if (pairp(of) &&
				alEq(alHead(of), alSym("impl")) &&
				(xaoProperListLen(of) >= 3) &&
				alEqual(alHead(alTail(of)), alHead(alTail(f))) &&
				alEqual(nth(2, of), nth(2, f))) {
				sub := xaoMgRestoreLoop(alTail(alTail(alTail(f))), alTail(alTail(alTail(of))), macros, nil)
				if alTruthy(alHead(sub)) {
					return xaoMgRestoreLoop(
						alTail(forms),
						alTail(oforms),
						macros,
						alCons(alCons(alSym("impl"), alCons(alHead(alTail(f)), alCons(nth(2, f), alTail(sub)))), acc),
					)
				} else {
					return sub
				}
			} else {
				return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
			}
		} else if alTruthy(xaoMgGuardedDefP(f, macros)) {
			return xaoMgRestoreLoop(alTail(forms), alTail(oforms), macros, alCons(f, acc))
		} else {
			return xaoMgRestoreLoop(alTail(forms), alTail(oforms), macros, alCons(of, acc))
		}
	}
}

// Top-level forms that can only define/declare something by themselves.  ANY other top-level form is a
// macro call (or unknown form) that may itself generate defmacro/def forms alien-opt cannot see, so the whole file
// then falls back to strict mode (every call head must be a core form/builtin or defined by a literal def here).
func xaoMgDeclHeadP(hd AlSym) bool {
	return (alTruthy(xaoDefunHeadP(hd)) ||
		alEq(hd, alSym("defmacro")) ||
		alEq(hd, alSym("defstruct")) ||
		alEq(hd, alSym("struct")) ||
		alEq(hd, alSym("data")) ||
		alEq(hd, alSym("newtype")) ||
		alEq(hd, alSym("type")) ||
		alEq(hd, alSym("module")) ||
		alEq(hd, alSym("import")) ||
		alEq(hd, alSym("export")) ||
		alEq(hd, alSym("trait")) ||
		alEq(hd, alSym("impl")))
}

// Test whether a form mentions a given symbol anywhere in its tree, vectors included (used to spot macro-generating
// macros).
func xaoMgMentionsP(stk []any, sym AlSym) bool {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if pairp(e) {
			return xaoMgMentionsP(alCons(alHead(e), alCons(alTail(e), alTail(stk))), sym)
		} else if vecp(e) {
			return xaoMgMentionsP(xaoPushVecElems(e, alWrap((alLen(e) - 1)), alTail(stk)), sym)
		} else if alEq(e, sym) {
			return true
		} else {
			return xaoMgMentionsP(alTail(stk), sym)
		}
	}
}

// Every symbol atom under the forms, vectors included (an unquote inside a quasiquoted #(...) is code), is a possible
// generated macro name.
func xaoMgAddAtoms(stk []any, m XaoSymSet) XaoSymSet {
	if (stk == nil) {
		return m
	} else {
		e := alHead(stk)
		if pairp(e) {
			return xaoMgAddAtoms(alCons(alHead(e), alCons(alTail(e), alTail(stk))), m)
		} else if vecp(e) {
			return xaoMgAddAtoms(xaoPushVecElems(e, alWrap((alLen(e) - 1)), alTail(stk)), m)
		} else if (symbolp(e) && (!(e == nil))) {
			return xaoMgAddAtoms(alTail(stk), alPut(m, e, true))
		} else {
			return xaoMgAddAtoms(alTail(stk), m)
		}
	}
}

// Returns (cons strict-p macro-map). A form headed by a known macro is a macro call even when its name is a declaration
// keyword the compiler does not reserve for macros (`type`), so it makes the file strict.
func xaoMgScanToplevel(forms []any, strict bool, m XaoSymSet) struct{ Head bool; Tail XaoSymSet } {
	if (forms == nil) {
		return struct{ Head bool; Tail XaoSymSet }{Head: strict, Tail: m}
	} else {
		f := alHead(forms)
		if (!pairp(f)) {
			return xaoMgScanToplevel(alTail(forms), strict, m)
		} else if (symbolp(alHead(f)) && alEq(alHead(f), alSym("module")) && alTruthy(xaoProperListP(f))) {
			r := xaoMgScanToplevel(alTail(alTail(f)), strict, m)
			return xaoMgScanToplevel(alTail(forms), alHead(r), alTail(r))
		} else if (symbolp(alHead(f)) &&
			alEq(alHead(f), alSym("impl")) &&
			(!(alHas(m, alHead(f)))) &&
			alTruthy(xaoProperListP(f))) {
			r := xaoMgScanToplevel(xaoT15DropAssocBindings(xaoImplMemberForms(f)), strict, m)
			return xaoMgScanToplevel(alTail(forms), alHead(r), alTail(r))
		} else if (symbolp(alHead(f)) && alTruthy(xaoMgDeclHeadP(alHead(f))) && (!(alHas(m, alHead(f))))) {
			return xaoMgScanToplevel(
				alTail(forms),
				alOr(
					strict,
					func() any {
						return alAnd(
							alEq(alHead(f), alSym("defmacro")),
							func() any {
								return xaoMgMentionsP([]any{alTail(f)}, alSym("defmacro"))
							},
						)
					},
				),
				m,
			)
		} else {
			return xaoMgScanToplevel(alTail(forms), true, xaoMgAddAtoms([]any{f}, m))
		}
	}
}

// Iterative O(1)-stack check whether `(module ...)` nesting exceeds max-depth (fail-closed guard against O(D^3) nested-module DoS).
// local
func xaoModDepthWork(stk []struct{ Head []any; Tail int64 }, maxD int64) bool {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		forms := alHead(it)
		d := alTail(it)
		rest := alTail(stk)
		if (!pairp(forms)) {
			return xaoModDepthWork(rest, maxD)
		} else {
			f := alHead(forms)
			tail := alTail(forms)
			if (pairp(f) &&
				alEq(alHead(f), alSym("module")) &&
				pairp(alTail(f)) &&
				alTruthy(xaoProperListP(f))) {
				if (d >= maxD) {
					return true
				} else {
					return xaoModDepthWork(
						alCons(alCons(alTail(alTail(f)), alWrap((d + 1))), func() any { if pairp(tail) { return alCons(alCons(tail, d), rest) }; return rest }()),
						maxD,
					)
				}
			} else {
				return xaoModDepthWork(
					func() any { if pairp(tail) { return alCons(alCons(tail, d), rest) }; return rest }(),
					maxD,
				)
			}
		}
	}
}

// True when any `(module ...)` chain in `forms` nests deeper than 16 levels.
func xaoModDepthExceededP(forms []any) bool {
	return xaoModDepthWork([]any{alCons(forms, 0)}, 16)
}

// Iterative O(1)-stack defun counter across top-level, module, and impl forms (avoids stack overflow on deep nesting).
// local
func xaoCountDefunsWork(stk [][]any, acc int64) int64 {
	if (stk == nil) {
		return acc
	} else {
		forms := alHead(stk)
		rest := alTail(stk)
		if (!pairp(forms)) {
			return xaoCountDefunsWork(rest, acc)
		} else {
			f := alHead(forms)
			tail := alTail(forms)
			r1 := func() any { if pairp(tail) { return alCons(tail, rest) }; return rest }()
			if (pairp(f) &&
				alEq(alHead(f), alSym("module")) &&
				(xaoProperListLen(f) >= 2) &&
				symbolp(alHead(alTail(f)))) {
				return xaoCountDefunsWork(alCons(alTail(alTail(f)), r1), acc)
			} else if alTruthy(xaoOptImplFormP(f)) {
				return xaoCountDefunsWork(alCons(alTail(alTail(f)), r1), acc)
			} else if alTruthy(xaoOptParamImplFormP(f)) {
				return xaoCountDefunsWork(alCons(alTail(alTail(alTail(f))), r1), acc)
			} else if alTruthy(xaoOptDefunFormP(f)) {
				return xaoCountDefunsWork(r1, alWrap((acc + 1)))
			} else {
				return xaoCountDefunsWork(r1, acc)
			}
		}
	}
}

// Count valid defun forms at top level and inside modules and impls, parameterized impls included (for fail-closed
// stats when imports are unresolved).
func xaoCountDefuns(forms []any, acc int64) int64 {
	return xaoCountDefunsWork([]any{forms}, acc)
}

// Resolve imports across dir and repeatable lib-dirs once for the guard and the ->> check:
// #(macros unresolved-p mod-exports ext-top-shadow ext-strict-p mod-tdecls).
// Fails closed in O(N) time and O(1) stack if `(module ...)` nesting exceeds 16 levels.
// !caps: (!fs-ro !try)
func xaoMgResolve(forms []any, dir string, libDirs XaoStrList) []any {
	if alTruthy(xaoModDepthExceededP(forms)) {
		return []any{map[any]any{}, true, map[any]any{}, map[any]any{}, true, map[any]any{}}
	} else {
		m0 := xaoMgCollect(forms, nil, nil, map[any]any{})
		me0 := xaoCollectModExportsWithImps(forms, xaoCollectModExports(forms, map[any]any{}))
		m1, unres, modExps, extTop, extStrict, _, modTdecls, _ := xaoMgImportLoopT(
	xaoMgImports(forms, nil),
	forms,
	alCons(dir, libDirs),
	m0,
	nil,
	me0,
	map[any]any{},
	nil,
	map[any]any{},
	map[any]any{},
	map[any]any{},
)
		return []any{m1, unres, modExps, extTop, extStrict, modTdecls}
	}
}

