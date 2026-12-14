// [Alien pure view (go) | 141 fns, 0 structs | 5 effectful]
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
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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

// List of strings used across compiler-driver symbol, export, and path tables.
type XaCompStrList = []string

// Pair of strings used for compiler-driver name/label mappings.
type XaCompStrPair = struct{ Head string; Tail string }

// Map from string labels or symbols to 64-bit offsets or indices.
type XaCompU64Map = map[string]int64

// Generic association list mapping keys of type `k` to values of type `v`.
type XaCompAlist[K any, V any] = []struct{ Head K; Tail V }

// String-keyed association list alias for compiler-driver tables.
type XaCompStrAlist[V any] = []struct{ Head string; Tail V }

// Fixnum-keyed association list alias for compiler-driver tables.
type XaCompFxAlist[V any] = []struct{ Head int64; Tail V }

// Checked unary predicate function type used by compiler-driver filters.
type XaCompPred[A any] = func(A) bool

// Escape a string for embedding in a JSON literal (delegating to `xa-std-jx-loop`).
func xaJsonEscStr(s any) any {
	return xaStdJxLoop(s, 0, alLen(s), nil)
}

// Generate synthetic `__xa_tr_pN` parameter names so `--trace` instrumentation never collides with user parameter names.
func xaTraceFreshParams(params any, idx any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		return xaTraceFreshParams(
			alTail(params),
			(idx + 1),
			alCons(alSym(alCat("__xa_tr_p", alStr(idx))), acc),
		)
	}
}

// Build `((orig-param __xa_tr_pN) ...)` `let` bindings restoring user parameter names inside a traced wrapper body.
func xaTraceParamBnds(params any, tparams any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		return xaTraceParamBnds(
			alTail(params),
			alTail(tparams),
			alCons([]any{alHead(params), alHead(tparams)}, acc),
		)
	}
}

// Reuse AIR's return-arity analysis on the uninstrumented functions. A
// dynamic tail call reserves all result slots so its caller can still bind
// any of the values, including the nils supplied for unavailable slots.
func xaTraceRetcntDefs(names any, funs any, declarations any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		name := alHead(names)
		fn := xaSbGetVal(name, funs)
		body := nth(3, fn)
		externP := (body == nil)
		params := xaParamNamesList(nth(2, fn), nil)
		scalarP := alEqual(xaSbGetVal(name, declarations), 1)
		arity := func() any { if (alTruthy(externP) && (!alTruthy(scalarP))) { return -1 }; return 1 }()
		item := []any{
			name,
			nil,
			arity,
			0,
			body,
			nil,
			nil,
			nil,
			alOr(externP, func() any { return scalarP }),
			params,
		}
		return xaTraceRetcntDefs(alTail(names), funs, declarations, alCons(item, acc))
	}
}

// Run AIR's return-arity fixed-point analysis across the module so `--trace` wrappers preserve multi-value returns.
func xaTraceRetcounts(mod any) any {
	funs := xaCmodXcmfuns(mod)
	declarations := xaNthSafe(5, xaCmodCflags(mod))
	defs := xaTraceRetcntDefs(
		func() any { if (funs == nil) { return nil }; return mapKeys(funs) }(),
		funs,
		declarations,
		nil,
	)
	seed := xaAirLFnsigsToRetmapDefs(defs, map[any]any{})
	return xaAirLRetcntFpLoop(defs, seed, alWrap((xaListLen(defs) + 2)))
}

// Test whether a compiler runtime flag consumes the following argv element as its value.
func xaCliValFlagP(a any) any {
	return xaStrIn(
		a,
		"--call",
		"--args",
		"--arg",
		"--int-arg",
		"--file-arg",
		"--file-arg2",
		"--aln-file-arg",
		"--aln-manifest",
		"--out",
		"--out-elf",
		"--out-elf-hex",
		"--out-elf-raw",
		"--jit-aln",
		"--gc-size",
		"--gc-thresh",
		"-s",
		"--bench",
		"--repl-init",
		"--repl-step",
		"--repl-reply",
		"--turn-sep",
		"--script-file",
	)
}

// Scan an argv tail (excluding `argv[0]`) before `--` for `--no-typecheck`, skipping values of value-taking flags.
func xaCliNoTypecheckLoop(argv any) any {
	if (pairp(argv) == nil) {
		return nil
	} else {
		a := alHead(argv)
		if alEqual(a, "--") {
			return nil
		} else if alEqual(a, "--no-typecheck") {
			return true
		} else if alTruthy(xaCliValFlagP(a)) {
			rest := alTail(argv)
			if pairp(rest) {
				return xaCliNoTypecheckLoop(alTail(rest))
			} else {
				return nil
			}
		} else {
			return xaCliNoTypecheckLoop(alTail(argv))
		}
	}
}

// Check the live compiler process argv (skipping `argv[0]`) for `--no-typecheck` directly (safe inside sandbox compile mode 1).
// !caps: !io
func xaCliNoTypecheckDirectP() any {
	av := sysArgv()
	if pairp(av) {
		return xaCliNoTypecheckLoop(alTail(av))
	} else {
		return nil
	}
}

// Check the compiler process argv (skipping `argv[0]`) for `--no-typecheck`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
// !caps: (!io !try)
func xaCliNoTypecheckP() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alVecRef(r, 0), alSym("ok")) && pairp(alVecRef(r, 1))) {
		return xaCliNoTypecheckLoop(alTail(alVecRef(r, 1)))
	} else {
		return nil
	}
}

// Scan an argv tail (excluding `argv[0]`) before `--` for `--strict-types`, skipping values of value-taking flags.
func xaCliStrictTypesLoop(argv any) any {
	if (pairp(argv) == nil) {
		return nil
	} else {
		a := alHead(argv)
		if alEqual(a, "--") {
			return nil
		} else if alEqual(a, "--strict-types") {
			return true
		} else if alTruthy(xaCliValFlagP(a)) {
			rest := alTail(argv)
			if pairp(rest) {
				return xaCliStrictTypesLoop(alTail(rest))
			} else {
				return nil
			}
		} else {
			return xaCliStrictTypesLoop(alTail(argv))
		}
	}
}

// Check the live compiler process argv (skipping `argv[0]`) for `--strict-types` directly (safe inside sandbox compile mode 1).
// !caps: !io
func xaCliStrictTypesDirectP() any {
	av := sysArgv()
	if pairp(av) {
		return xaCliStrictTypesLoop(alTail(av))
	} else {
		return nil
	}
}

// Check the compiler process argv (skipping `argv[0]`) for `--strict-types`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
// !caps: (!io !try)
func xaCliStrictTypesP() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alVecRef(r, 0), alSym("ok")) && pairp(alVecRef(r, 1))) {
		return xaCliStrictTypesLoop(alTail(alVecRef(r, 1)))
	} else {
		return nil
	}
}

// Return `cflags` with slot 6 (`no-tc`) and slot 8 (`strict-tc`) set, preserving slots 0..5, slot 7 (`pend`), slot 9 (`mt-opts`), slot 10 (`acr-preempt`), and slot 11.
func xaCflagsWithTc(cflags any, noTc any, strictTc any) any {
	pend := xaNthSafe(7, cflags)
	mt := xaNthSafe(9, cflags)
	acr := xaNthSafe(10, cflags)
	if ((noTc == nil) && (strictTc == nil)) {
		return cflags
	} else {
		return xaCflagsKeep11(xaCflagsTcCore(cflags, noTc, strictTc, pend, mt, acr), cflags)
	}
}

// Slots 0..10 of `cflags` with `no-tc`/`strict-tc` applied (xa-cflags-with-tc re-attaches slot 11 afterwards).
func xaCflagsTcCore(cflags any, noTc any, strictTc any, pend any, mt any, acr any) any {
	if (!(acr == nil)) {
		return []any{
			xaNthSafe(0, cflags),
			xaNthSafe(1, cflags),
			xaNthSafe(2, cflags),
			xaNthSafe(3, cflags),
			xaNthSafe(4, cflags),
			xaNthSafe(5, cflags),
			(!(noTc == nil)),
			pend,
			(!(strictTc == nil)),
			mt,
			acr,
		}
	} else if (!(mt == nil)) {
		return []any{
			xaNthSafe(0, cflags),
			xaNthSafe(1, cflags),
			xaNthSafe(2, cflags),
			xaNthSafe(3, cflags),
			xaNthSafe(4, cflags),
			xaNthSafe(5, cflags),
			(!(noTc == nil)),
			pend,
			(!(strictTc == nil)),
			mt,
		}
	} else if (strictTc == nil) {
		if (pend == nil) {
			return []any{
				xaNthSafe(0, cflags),
				xaNthSafe(1, cflags),
				xaNthSafe(2, cflags),
				xaNthSafe(3, cflags),
				xaNthSafe(4, cflags),
				xaNthSafe(5, cflags),
				true,
			}
		} else {
			return []any{
				xaNthSafe(0, cflags),
				xaNthSafe(1, cflags),
				xaNthSafe(2, cflags),
				xaNthSafe(3, cflags),
				xaNthSafe(4, cflags),
				xaNthSafe(5, cflags),
				true,
				pend,
			}
		}
	} else {
		return []any{
			xaNthSafe(0, cflags),
			xaNthSafe(1, cflags),
			xaNthSafe(2, cflags),
			xaNthSafe(3, cflags),
			xaNthSafe(4, cflags),
			xaNthSafe(5, cflags),
			(!(noTc == nil)),
			pend,
			true,
		}
	}
}

// Re-attach slot 10 (`acr-preempt`) and slot 11 (`fp-contract=fast`) from `cf` onto `ncf`, keeping defaults byte-identical.
func xaCflagsKeep11(ncf any, cf any) any {
	a10 := xaNthSafe(10, cf)
	ncf1 := func() any {
		if ((!(a10 == nil)) && (xaNthSafe(10, ncf) == nil)) {
			return []any{
				xaNthSafe(0, ncf),
				xaNthSafe(1, ncf),
				xaNthSafe(2, ncf),
				xaNthSafe(3, ncf),
				xaNthSafe(4, ncf),
				xaNthSafe(5, ncf),
				xaNthSafe(6, ncf),
				xaNthSafe(7, ncf),
				xaNthSafe(8, ncf),
				xaNthSafe(9, ncf),
				a10,
			}
		} else {
			return ncf
		}
	}()
	k := xaNthSafe(11, cf)
	if (k == nil) {
		return ncf1
	} else {
		return xaXaoCflagsPut11(ncf1, 0, k, nil)
	}
}

// Report whether static type checking is disabled on `mod` (`cflags` slot 6 = `no-tc`).
func xaCmodNoTypecheckP(mod any) any {
	return (!(xaNthSafe(6, xaCmodCflags(mod)) == nil))
}

// Report whether strict static type checking is enabled on `mod` (`cflags` slot 8 = `strict-tc`, unless `no-tc` is set).
func xaCmodStrictTypesP(mod any) any {
	cf := xaCmodCflags(mod)
	return ((xaNthSafe(6, cf) == nil) && (!(xaNthSafe(8, cf) == nil)))
}

// Construct a frozen multi-target/object-mode options record stored in `cflags` slot 9.
func xaMtOptsMk(tgtDesc any, outObjP any, libModeP any, libPrefix any, minos any, sdkVer any) any {
	return []any{tgtDesc, outObjP, libModeP, libPrefix, minos, sdkVer}
}

// Return the optional multi-target options record from `mod` (`cflags` slot 9), or nil for stock static ELF64.
func xaCmodMtOpts(mod any) any {
	return xaNthSafe(9, xaCmodCflags(mod))
}

// Return the active target descriptor for `mod` (defaulting to x86-64-linux when unset).
func xaCmodTargetDesc(mod any) any {
	mo := xaCmodMtOpts(mod)
	if (pairp(mo) && (!(nth(0, mo) == nil))) {
		return nth(0, mo)
	} else {
		return xaTgtLookup("x86-64-linux")
	}
}

// Return non-nil when `mod` is compiling to a relocatable object file (--out-obj).
func xaCmodOutObjP(mod any) any {
	mo := xaCmodMtOpts(mod)
	return (pairp(mo) && (!(nth(1, mo) == nil)))
}

// Return non-nil when `mod` is compiling in C-callable library mode (--lib).
func xaCmodLibModeP(mod any) any {
	mo := xaCmodMtOpts(mod)
	return (pairp(mo) && (!(nth(2, mo) == nil)))
}

// Return the --lib-prefix identifier string for `mod` (default "").
func xaCmodLibPrefix(mod any) any {
	mo := xaCmodMtOpts(mod)
	if (pairp(mo) && stringp(nth(3, mo))) {
		return nth(3, mo)
	} else {
		return ""
	}
}

// Return `mt-opts` with slot 7 (`strict-c-abi`) set when `strict-p` is non-nil, preserving slots 0..6; else `mo` unchanged.
func xaMtOptsWithStrictCAbi(mo any, strictP any) any {
	if (strictP == nil) {
		return mo
	} else {
		return []any{
			func() any { if pairp(mo) { return xaNthSafe(0, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(1, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(2, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(3, mo) }; return "" }(),
			func() any { if pairp(mo) { return xaNthSafe(4, mo) }; return 0 }(),
			func() any { if pairp(mo) { return xaNthSafe(5, mo) }; return 0 }(),
			func() any { if pairp(mo) { return xaNthSafe(6, mo) }; return nil }(),
			true,
		}
	}
}

// Construct `mt-opts` with optional AArch64 LSE/dotprod overrides and CLI `--strict-c-abi` flag attached.
// !caps: (!io !try)
func xaMtOptsMkCli(tgtDesc any, outObjP any, libModeP any, libPrefix any, minos any, sdkVer any, lseMode any) any {
	return xaBeA64MtOptsWithDotprod(
		xaMtOptsWithStrictCAbi(
			xaBeA64MtOptsWithLse(xaMtOptsMk(tgtDesc, outObjP, libModeP, libPrefix, minos, sdkVer), lseMode),
			xaFfiCliStrictCAbiP(),
		),
		xaBeA64CliDotprodP(),
	)
}

// Return non-nil when `--strict-c-abi` is active on `mod` (`mt-opts` slot 7).
func xaCmodStrictCAbiP(mod any) any {
	mo := xaCmodMtOpts(mod)
	return (pairp(mo) && (!(xaNthSafe(7, mo) == nil)))
}

// Return `cflags` with slot 9 (`mt-opts`) attached while preserving slots 0..8, slot 10 (`acr-preempt`) and slot 11.
func xaCflagsWithMt(cflags any, mtOpts any) any {
	if (mtOpts == nil) {
		return cflags
	} else {
		acr := xaNthSafe(10, cflags)
		return xaCflagsKeep11(
			func() any {
				if (!(acr == nil)) {
					return []any{
						xaNthSafe(0, cflags),
						xaNthSafe(1, cflags),
						xaNthSafe(2, cflags),
						xaNthSafe(3, cflags),
						xaNthSafe(4, cflags),
						xaNthSafe(5, cflags),
						xaNthSafe(6, cflags),
						xaNthSafe(7, cflags),
						xaNthSafe(8, cflags),
						mtOpts,
						acr,
					}
				} else {
					return []any{
						xaNthSafe(0, cflags),
						xaNthSafe(1, cflags),
						xaNthSafe(2, cflags),
						xaNthSafe(3, cflags),
						xaNthSafe(4, cflags),
						xaNthSafe(5, cflags),
						xaNthSafe(6, cflags),
						xaNthSafe(7, cflags),
						xaNthSafe(8, cflags),
						mtOpts,
					}
				}
			}(),
			cflags,
		)
	}
}

// Report whether ACR preemption is active on `mod` (`cflags` slot 10).
func xaCmodAcrPreemptP(mod any) any {
	return (!(xaNthSafe(10, xaCmodCflags(mod)) == nil))
}

// Return `mod` with `cflags` slot 10 (`acr-preempt`) set while preserving slots 0..9 and slot 11.
func xaCmodWithAcrPreempt(mod any) any {
	cf := xaCmodCflags(mod)
	return xaCmodSetCflags(
		mod,
		xaCflagsKeep11(
			[]any{
				xaNthSafe(0, cf),
				xaNthSafe(1, cf),
				xaNthSafe(2, cf),
				xaNthSafe(3, cf),
				xaNthSafe(4, cf),
				xaNthSafe(5, cf),
				xaNthSafe(6, cf),
				xaNthSafe(7, cf),
				xaNthSafe(8, cf),
				xaNthSafe(9, cf),
				true,
			},
			cf,
		),
	)
}

// Compute and cache per-function return-value counts in `cflags` once when `--trace` is active.
func xaTraceCacheRetcounts(mod any) any {
	if (xaCmodTraceFn(mod) == nil) {
		return mod
	} else {
		cf := xaCmodCflags(mod)
		return xaCmodSetCflags(
			mod,
			xaCflagsKeep11(
				xaCflagsWithTc(
					[]any{
						nth(0, cf),
						nth(1, cf),
						nth(2, cf),
						nth(3, cf),
						xaTraceRetcounts(mod),
						xaNthSafe(5, cf),
						nil,
						xaNthSafe(7, cf),
					},
					xaNthSafe(6, cf),
					xaNthSafe(8, cf),
				),
				cf,
			),
		)
	}
}

// Query the number of return value lanes a traced function can produce (1 for scalar, or inferred MV capacity).
func xaTraceRetcnt(name any, params any, body any, mod any) any {
	if alEqual(xaCmodDeclaredRetcnt(name, mod), 1) {
		return 1
	} else {
		cached := xaNthSafe(4, xaCmodCflags(mod))
		counts := func() any { if (cached == nil) { return xaTraceRetcounts(mod) }; return cached }()
		return xaAirLRetcntCapacity(xaAirLInferFnRetcnt(body, xaParamNamesList(params, nil), counts))
	}
}

// Generate synthetic `__xa_tr_rN` local variable names to capture all return lanes of a traced function.
func xaTraceResultNames(n any, idx any, acc any) any {
	if (idx >= n) {
		return reverse(acc)
	} else {
		return xaTraceResultNames(n, alWrap((idx + 1)), alCons(alSym(alCat("__xa_tr_r", alStr(idx))), acc))
	}
}

// Rewrite a function body into a `--trace` wrapper that times execution and logs JSON `TRACE {...}` to stderr while preserving MV returns.
func xaWrapTraceBody(fname any, params any, tparams any, body any, retcnt any) any {
	pbnds := xaTraceParamBnds(params, tparams, nil)
	bodyExpr := func() any {
		if (pbnds == nil) {
			if (body == nil) {
				return nil
			} else if (alTail(body) == nil) {
				return alHead(body)
			} else {
				return alCons(alSym("let"), alCons(nil, body))
			}
		} else if (body == nil) {
			return []any{alSym("let"), pbnds, nil}
		} else {
			return alCons(alSym("let"), alCons(pbnds, body))
		}
	}()
	efn := xaJsonEscStr(fname)
	results := xaTraceResultNames(retcnt, 0, nil)
	primary := alHead(results)
	emit := []any{
		alSym("print-err"),
		[]any{
			alSym("cat"),
			alCat("TRACE {\"fn\":\"", alCat(efn, "\",\"args\":")),
			[]any{
				alSym("cat"),
				alSym("__xa_tr_args"),
				[]any{
					alSym("cat"),
					",\"ret\":",
					[]any{
						alSym("cat"),
						[]any{alSym("xa-std-json-str"), []any{alSym("format-sexp"), primary}},
						[]any{
							alSym("cat"),
							",\"ns\":",
							[]any{
								alSym("cat"),
								[]any{alSym("str"), []any{alSym("-"), []any{alSym("sys-time-ns")}, alSym("__xa_tr_t0")}},
								"}",
							},
						},
					},
				},
			},
		},
	}
	resultExpr := func() any { if (retcnt == 1) { return []any{alSym("let"), []any{[]any{primary, bodyExpr}}, emit, primary} }; return []any{alSym("mv-let"), results, bodyExpr, emit, alCons(alSym("values"), results)} }()
	return []any{
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("__xa_tr_args"),
					[]any{alSym("xa-std-json-str"), []any{alSym("format-sexp"), alCons(alSym("list"), tparams)}},
				},
			},
			[]any{alSym("let"), []any{[]any{alSym("__xa_tr_t0"), []any{alSym("sys-time-ns")}}}, resultExpr},
		},
	}
}

// Wrap a function's parameters and body with `--trace` logging if its name matches the active trace filter.
func xaMaybeTraceFn(fname any, params any, body any, mod any) any {
	if alTruthy(xaTraceMatchesP(xaCmodTraceFn(mod), fname)) {
		tparams := xaTraceFreshParams(params, 0, nil)
		retcnt := xaTraceRetcnt(fname, params, body, mod)
		return alCons(tparams, xaWrapTraceBody(fname, params, tparams, body, retcnt))
	} else {
		return alCons(params, body)
	}
}

// Build a module-scoped or XAO-prefixed internal symbol label for literals, strings, symbols, or quotes.
func xaObjSym(pfx any, id any, mod any) any {
	op := xaCmodXcmobjpfx(mod)
	if alEqual(alLen(op), 0) {
		return alCat(pfx, alStr(id))
	} else {
		return xaCat3(op, pfx, alStr(id))
	}
}

// Check whether a function name is module-private (`defun-local`/`def-`) in the current compilation unit.
func xaIsLocalFnP(fname any, mod any) any {
	hit := xaSbGet(fname, xaCmodXcmlocals(mod))
	if (hit == nil) {
		return nil
	} else {
		return alTail(hit)
	}
}

// Resolve the assembly/link label for a function entry point in standalone or XAO object-module mode.
func xaFnLblOf(fid any, fname any, mod any) any {
	op := xaCmodXcmobjpfx(mod)
	if alEqual(alLen(op), 0) {
		return alCat("xfn_", alStr(fid))
	} else if alTruthy(xaIsLocalFnP(fname, mod)) {
		return xaCat3(op, "xfn:", fname)
	} else {
		return alCat("xfn:", fname)
	}
}

// Resolve the static closure-object label for a top-level function in standalone or XAO object-module mode.
func xaCloLblOf(fid any, fname any, mod any) any {
	op := xaCmodXcmobjpfx(mod)
	if alEqual(alLen(op), 0) {
		return alCat("xclo_", alStr(fid))
	} else if alTruthy(xaIsLocalFnP(fname, mod)) {
		return xaCat3(op, "xclo:", fname)
	} else {
		return alCat("xclo:", fname)
	}
}

// Reserve one stack spill slot in the function context and advance the high-water max-slot watermark.
func xaCtxAllocSlot(ctx any) any {
	s := xaFnctxXfcslot(ctx)
	ns := (s + 1)
	mx := xaMax2(xaFnctxXfcmaxslot(ctx), ns)
	nctx := xaFnctxUpd(ctx, _slot, ns, _maxslot, mx)
	return alCons(s, nctx)
}

// Reserve a contiguous run of stack spill slots in the function context and update the max-slot watermark.
func xaCtxAllocSlots(cnt any, ctx any) any {
	s := xaFnctxXfcslot(ctx)
	ns := (s + cnt)
	mx := xaMax2(xaFnctxXfcmaxslot(ctx), ns)
	nctx := xaFnctxUpd(ctx, _slot, ns, _maxslot, mx)
	return alCons(s, nctx)
}

// Rewind the active stack-slot cursor after a scoped subexpression while preserving the max-slot watermark.
func xaCtxRestoreSlot(saved any, ctx any) any {
	return xaFnctxUpd(ctx, _slot, saved)
}

// Materialize an integer literal into a target register, using a tagged fixnum immediate or an interned bignum load.
func xaCgIntInto(n any, reg any, mod any) any {
	if alTruthy(xaFixnumFits(n)) {
		return xaCgIntFixInto(n, reg, mod)
	} else {
		pair := xaCmodInternBig(alStr(n), mod)
		bid := alHead(pair)
		mod2 := alTail(pair)
		lbl := xaObjSym("xbig_", bid, mod2)
		return xaEmit(mod2, movRrip(reg, lbl))
	}
}

// Load a small integer literal as a shifted tagged fixnum (n * 8) directly into a register.
func xaCgIntFixInto(n any, reg any, mod any) any {
	n8 := (n * 8)
	return xaEmit(mod, movRi(reg, n8))
}

// Materialize an integer literal into the primary result register rax.
func xaCgInt(n any, mod any) any {
	return xaCgIntInto(n, 0, mod)
}

// Materialize a string literal into a register, loading the static empty-string singleton or an interned tagged string pointer.
func xaCgStrInto(s any, reg any, mod any) any {
	if alEqual(alLen(s), 0) {
		return xaEmit(mod, movRrip(reg, "rt_val_empty_str"))
	} else {
		pair := xaCmodInternStr(s, mod)
		sid := alHead(pair)
		mod2 := alTail(pair)
		lbl := xaObjSym("xstr_", sid, mod2)
		mod3 := xaEmit(mod2, leaRip(reg, lbl))
		return xaEmit(mod3, addRi(reg, 2))
	}
}

// Materialize a string literal into rax.
func xaCgStr(s any, mod any) any {
	return xaCgStrInto(s, 0, mod)
}

// Materialize a case-folded symbol literal into a register from the interned symbol table or rt_val_t.
func xaCgSymLitInto(sname any, reg any, mod any) any {
	low := stringDowncase(sname)
	if alEqual(low, "t") {
		return xaEmit(mod, movRrip(reg, "rt_val_t"))
	} else {
		pair := xaCmodInternSym(low, mod)
		sid := alHead(pair)
		mod2 := alTail(pair)
		lbl := xaObjSym("xsym_", sid, mod2)
		return xaEmit(mod2, movRrip(reg, lbl))
	}
}

// Materialize a symbol literal into rax.
func xaCgSymLit(sname any, mod any) any {
	return xaCgSymLitInto(sname, 0, mod)
}

// Emit startup code interning every module symbol literal directly onto a reverse IR accumulator without copying `mod`.
func xaInitSymsBuf(symord any, objpfx any, buf any) any {
	if (symord == nil) {
		return buf
	} else {
		ent := alHead(symord)
		sid := alHead(ent)
		nm := alTail(ent)
		idstr := alStr(sid)
		slbl := func() any { if (alLen(objpfx) == 0) { return alCat("xsym_", idstr) }; return xaCat3(objpfx, "xsym_", idstr) }()
		nlbl := func() any { if (alLen(objpfx) == 0) { return alCat("xsymn_", idstr) }; return xaCat3(objpfx, "xsymn_", idstr) }()
		b1 := xaAsm(buf, leaRip(7, nlbl), movRi(6, alLen(nm)), call("rt_intern_buf"), movRipr(slbl, 0))
		return xaInitSymsBuf(alTail(symord), objpfx, b1)
	}
}

// Emit startup code parsing every module bignum literal directly onto a reverse IR accumulator without copying `mod`.
func xaInitBigsBuf(bigord any, objpfx any, buf any) any {
	if (bigord == nil) {
		return buf
	} else {
		ent := alHead(bigord)
		bid := alHead(ent)
		dec := alTail(ent)
		idstr := alStr(bid)
		blbl := func() any { if (alLen(objpfx) == 0) { return alCat("xbig_", idstr) }; return xaCat3(objpfx, "xbig_", idstr) }()
		nlbl := func() any { if (alLen(objpfx) == 0) { return alCat("xbign_", idstr) }; return xaCat3(objpfx, "xbign_", idstr) }()
		b1 := xaAsm(buf, leaRip(7, nlbl), movRi(6, alLen(dec)), call("rt_cstr_to_num"), movRipr(blbl, 0))
		return xaInitBigsBuf(alTail(bigord), objpfx, b1)
	}
}

// Format a quote/literal data label from prefix, numeric id, and optional XAO object prefix.
func xaInitQenvLbl(pfx any, id any, objpfx any) any {
	if (alLen(objpfx) == 0) {
		return alCat(pfx, alStr(id))
	} else {
		return xaCat3(objpfx, pfx, alStr(id))
	}
}

// Pre-intern literals inside elements of a quoted list or vector while tracking max spill slot and node weight.
func xaInitPreinternQelems(xs any, slot any, maxs any, w any, mod any) any {
	if (xs == nil) {
		return []any{maxs, w, mod}
	} else {
		r := xaInitPreinternQval(alHead(xs), slot, maxs, w, mod)
		return xaInitPreinternQelems(alTail(xs), slot, nth(0, r), nth(1, r), nth(2, r))
	}
}

// Pre-intern a quoted map literal's key-value pair list in exact `xa-init-build-qmap` order.
func xaInitPreinternQmap(pairs any, slot any, maxs any, w any, mod any) any {
	return xaInitPreinternQval(pairs, slot, maxs, alWrap((w + 2)), mod)
}

// Pre-intern a quoted vector literal's elements and compute exact stack-slot watermark: a staged literal
// (`xa-init-qvec-staged-p`) holds its `n` elements in slots `slot..slot+n-1`, an in-place one only its heap vector in
// `slot`, and its elements build above those slots.
func xaInitPreinternQvec(elems any, slot any, maxs any, w any, mod any) any {
	if (xaChkPlen(elems, 0) < 0) {
		panic("Malformed vector literal: improper argument list")
	} else {
		n := xaListLen(elems)
		if (n == 0) {
			return []any{maxs, alWrap((w + 3)), mod}
		} else {
			slot1 := func() any { if alTruthy(xaInitQvecStagedP(slot, n)) { return alWrap((slot + n)) }; return alWrap((slot + 1)) }()
			max1 := func() any { if (slot1 > maxs) { return slot1 }; return maxs }()
			return xaInitPreinternQelems(elems, slot1, max1, alWrap((w + 3)), mod)
		}
	}
}

// Pre-intern a quoted list spine (tail first, then elements right-to-left) matching `xa-init-build-qlist-spine` exactly.
func xaInitPreinternQlist(qv any, slot any, maxs any, w any, mod any) any {
	sp := xaQpairSplit(qv, nil)
	revs := alHead(sp)
	tail := alTail(sp)
	slot1 := alWrap((slot + 1))
	max1 := func() any { if (slot1 > maxs) { return slot1 }; return maxs }()
	rt := xaInitPreinternQval(tail, slot1, max1, alWrap((w + 1)), mod)
	return xaInitPreinternQelems(revs, slot1, nth(0, rt), nth(1, rt), nth(2, rt))
}

// Pre-intern every symbol, string, and bignum inside a quoted datum and return `(maxs weight mod)` without emitting IR.
func xaInitPreinternQval(qv any, slot any, maxs any, w any, mod any) any {
	if (qv == nil) {
		return []any{maxs, alWrap((w + 1)), mod}
	} else if numberp(qv) {
		return []any{
			maxs,
			alWrap((w + 1)),
			func() any { if alTruthy(xaFixnumFits(qv)) { return mod }; return alTail(xaCmodInternBig(alStr(qv), mod)) }(),
		}
	} else if stringp(qv) {
		return []any{
			maxs,
			alWrap((w + 1)),
			func() any { if (alLen(qv) == 0) { return mod }; return alTail(xaCmodInternStr(qv, mod)) }(),
		}
	} else if symbolp(qv) {
		low := stringDowncase(alStr(qv))
		return []any{
			maxs,
			alWrap((w + 1)),
			func() any { if alEqual(low, "t") { return mod }; return alTail(xaCmodInternSym(low, mod)) }(),
		}
	} else if f64p(qv) {
		return []any{maxs, alWrap((w + 2)), mod}
	} else if (pairp(qv) == nil) {
		panic(alCat("Unsupported quoted literal value: ", formatSexp(qv)))
	} else if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_vec_lit")) {
		return xaInitPreinternQvec(alTail(qv), slot, maxs, w, mod)
	} else if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_map_lit")) {
		return xaInitPreinternQmap(alTail(qv), slot, maxs, w, mod)
	} else {
		return xaInitPreinternQlist(qv, slot, maxs, w, mod)
	}
}

// Pre-intern all module quotes in emission order, returning `(maxs total-weight weighted-quos mod)`.
func xaInitPreinternQuotes(quos any, slot any, maxs any, totw any, wacc any, mod any) any {
	if (quos == nil) {
		return []any{maxs, totw, reverse(wacc), mod}
	} else {
		ent := alHead(quos)
		r := xaInitPreinternQval(alTail(ent), slot, maxs, 0, mod)
		nmax := nth(0, r)
		qw := nth(1, r)
		nmod := nth(2, r)
		return xaInitPreinternQuotes(
			alTail(quos),
			slot,
			nmax,
			alWrap((totw + qw)),
			alCons(alCons(qw, ent), wacc),
			nmod,
		)
	}
}

// Emit a pre-interned string literal load into register `reg` as pre-normalized numeric IR onto a reverse accumulator.
func xaInitEmitStrBuf(s any, reg any, qenv any, acc any) any {
	if (alLen(s) == 0) {
		return alCons([]any{16, reg, "rt_val_empty_str"}, acc)
	} else {
		lbl := xaInitQenvLbl("xstr_", alGet(alAt(qenv, 1), s), alAt(qenv, 3))
		return alCons([]any{11, reg, 2}, alCons([]any{15, reg, lbl}, acc))
	}
}

// Test whether a quoted datum can load directly into any GPR without runtime calls, GC, or clobbering rax/rsi.
func xaInitQvalAtomP(qv any) any {
	return ((qv == nil) || (numberp(qv) && (!f64p(qv))) || stringp(qv) || symbolp(qv))
}

// Emit a quoted map literal into rax as pre-normalized numeric IR onto a reverse accumulator.
func xaInitEmitQmapBuf(pairs any, slot any, qenv any, acc any) any {
	a1 := xaInitEmitQvalDst(pairs, 7, slot, qenv, acc)
	return alCons([]any{9, "rt_b_map_from_pairs"}, a1)
}

// Emit quoted vector elements into descending stack slots as pre-normalized numeric IR onto a reverse accumulator.
func xaInitEmitQvecLoopBuf(elems any, sl any, slot1 any, qenv any, acc any) any {
	if (elems == nil) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xaInitEmitQvalDst(alHead(elems), 0, slot1, qenv, __th_1)
		__th_3 := alCons([]any{3, 5, xaSlotOff(sl), 0}, __th_2)
		return xaInitEmitQvecLoopBuf(alTail(elems), alWrap((sl - 1)), slot1, qenv, __th_3)
	}
}

// Emit a quoted vector literal `#(...)` into rax as pre-normalized numeric IR onto a reverse accumulator. A literal too
// wide for init-frame staging (`xa-init-qvec-staged-p`) is built in place by `xa-init-emit-qvec-heap-buf`.
func xaInitEmitQvecBuf(elems any, slot any, qenv any, acc any) any {
	n := xaListLen(elems)
	if (n == 0) {
		return alCons([]any{9, "rt_b_vec"}, alCons([]any{4, 6, 0}, alCons([]any{4, 7, 0}, acc)))
	} else if alTruthy(xaInitQvecStagedP(slot, n)) {
		slot1 := alWrap((slot + n))
		topsl := alWrap((slot1 - 1))
		a1 := xaInitEmitQvecLoopBuf(elems, topsl, slot1, qenv, acc)
		return alCons([]any{9, "rt_b_vec"}, alCons([]any{14, 6, 5, xaSlotOff(topsl)}, alCons([]any{4, 7, n}, a1)))
	} else {
		return xaInitEmitQvecHeapBuf(elems, n, slot, qenv, acc)
	}
}

// Emit an in-place quoted vector build as pre-normalized numeric IR: `rt_w2p_alloc_vec_nil` allocates the nil-filled
// `n`-element vector (from the old generation when it outgrows the nursery) into GC slot `slot`, then every element,
// built above that slot, is stored through the `rt_rem_slot` write barrier at the vector's current address, reloaded
// from the slot after each build since a collection may move it. Leaves the vector in rax.
func xaInitEmitQvecHeapBuf(elems any, n any, slot any, qenv any, acc any) any {
	voff := xaSlotOff(slot)
	__th_1 := acc
	__th_2 := alCons([]any{4, 7, n}, __th_1)
	__th_3 := alCons([]any{9, "rt_w2p_alloc_vec_nil"}, __th_2)
	__th_4 := alCons([]any{3, 5, voff, 0}, __th_3)
	__th_5 := xaInitEmitQvecHeapLoopBuf(elems, 0, voff, alWrap((slot + 1)), qenv, __th_4)
	return alCons([]any{2, 0, 5, voff}, __th_5)
}

// Store quoted vector elements `i..` into the heap vector rooted at `[rbp+voff]`: build the element into rsi (nested
// data uses slots from `slot1`), load the vector, point rdi at its element `i` (tagged address + 16 - 5 + 8i) and
// call `rt_rem_slot`, which stores and records the slot when an old-generation vector receives a nursery object.
func xaInitEmitQvecHeapLoopBuf(elems any, i any, voff any, slot1 any, qenv any, acc any) any {
	if (elems == nil) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xaInitEmitQvalDst(alHead(elems), 6, slot1, qenv, __th_1)
		__th_3 := alCons([]any{2, 7, 5, voff}, __th_2)
		__th_4 := alCons([]any{11, 7, alWrap((11 + alWrap((8 * i))))}, __th_3)
		__th_5 := alCons([]any{9, "rt_rem_slot"}, __th_4)
		return xaInitEmitQvecHeapLoopBuf(alTail(elems), alWrap((i + 1)), voff, slot1, qenv, __th_5)
	}
}

// Emit a quoted list's right-to-left `rt_b_cons` loop directly as pre-normalized numeric IR, keeping atom-car
// steps in registers (`mov rsi, rax`) and spilling to GC-rooted `[rbp+toff]` only before compound-car calls.
func xaInitEmitQlistConsBuf(revs any, toff any, slot1 any, qenv any, acc any) any {
	if (revs == nil) {
		return acc
	} else {
		el := alHead(revs)
		if alTruthy(xaInitQvalAtomP(el)) {
			__th_1 := acc
			__th_2 := alCons([]any{1, 6, 0}, __th_1)
			__th_3 := xaInitEmitQvalDst(el, 7, slot1, qenv, __th_2)
			__th_4 := alCons([]any{9, "rt_b_cons"}, __th_3)
			return xaInitEmitQlistConsBuf(alTail(revs), toff, slot1, qenv, __th_4)
		} else {
			a1 := alCons([]any{3, 5, toff, 0}, acc)
			a2 := xaInitEmitQvalDst(el, 7, slot1, qenv, a1)
			a3 := alCons([]any{9, "rt_b_cons"}, alCons([]any{2, 6, 5, toff}, a2))
			return xaInitEmitQlistConsBuf(alTail(revs), toff, slot1, qenv, a3)
		}
	}
}

// Emit a quoted list spine into rax as pre-normalized numeric IR without `xa-cmod` or `xa-fnctx` allocations.
func xaInitEmitQlistBuf(qv any, slot any, qenv any, acc any) any {
	sp := xaQpairSplit(qv, nil)
	revs := alHead(sp)
	tail := alTail(sp)
	toff := xaSlotOff(slot)
	slot1 := alWrap((slot + 1))
	el0 := alHead(revs)
	if alTruthy(xaInitQvalAtomP(el0)) {
		__th_1 := acc
		__th_2 := xaInitEmitQvalDst(tail, 6, slot1, qenv, __th_1)
		__th_3 := xaInitEmitQvalDst(el0, 7, slot1, qenv, __th_2)
		__th_4 := alCons([]any{9, "rt_b_cons"}, __th_3)
		return xaInitEmitQlistConsBuf(alTail(revs), toff, slot1, qenv, __th_4)
	} else {
		a1 := xaInitEmitQvalDst(tail, 0, slot1, qenv, acc)
		a2 := alCons([]any{3, 5, toff, 0}, a1)
		a3 := xaInitEmitQvalDst(el0, 7, slot1, qenv, a2)
		a4 := alCons([]any{9, "rt_b_cons"}, alCons([]any{2, 6, 5, toff}, a3))
		return xaInitEmitQlistConsBuf(alTail(revs), toff, slot1, qenv, a4)
	}
}

// Emit pre-normalized numeric IR materializing a pre-interned quoted datum into GPR `dst` (0=rax, 6=rsi, 7=rdi).
func xaInitEmitQvalDst(qv any, dst any, slot any, qenv any, acc any) any {
	if (qv == nil) {
		return alCons([]any{4, dst, 7}, acc)
	} else if (numberp(qv) && (!f64p(qv))) {
		if alTruthy(xaFixnumFits(qv)) {
			return alCons([]any{4, dst, (qv * 8)}, acc)
		} else {
			lbl := xaInitQenvLbl("xbig_", alGet(alAt(qenv, 2), alStr(qv)), alAt(qenv, 3))
			return alCons([]any{16, dst, lbl}, acc)
		}
	} else if stringp(qv) {
		return xaInitEmitStrBuf(qv, dst, qenv, acc)
	} else if symbolp(qv) {
		low := stringDowncase(alStr(qv))
		if alEqual(low, "t") {
			return alCons([]any{16, dst, "rt_val_t"}, acc)
		} else {
			lbl := xaInitQenvLbl("xsym_", alGet(alAt(qenv, 0), low), alAt(qenv, 3))
			return alCons([]any{16, dst, lbl}, acc)
		}
	} else if f64p(qv) {
		a1 := alCons([]any{9, "rt_f64_box"}, alCons([]any{79, 0, 0}, alCons([]any{4, 0, xaBeA64F64ToBits(qv)}, acc)))
		if (dst == 0) {
			return a1
		} else {
			return alCons([]any{1, dst, 0}, a1)
		}
	} else if (pairp(qv) == nil) {
		panic(alCat("Unsupported quoted literal value: ", formatSexp(qv)))
	} else if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_vec_lit")) {
		a1 := xaInitEmitQvecBuf(alTail(qv), slot, qenv, acc)
		if (dst == 0) {
			return a1
		} else {
			return alCons([]any{1, dst, 0}, a1)
		}
	} else if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_map_lit")) {
		a1 := xaInitEmitQmapBuf(alTail(qv), slot, qenv, acc)
		if (dst == 0) {
			return a1
		} else {
			return alCons([]any{1, dst, 0}, a1)
		}
	} else {
		a1 := xaInitEmitQlistBuf(qv, slot, qenv, acc)
		if (dst == 0) {
			return a1
		} else {
			return alCons([]any{1, dst, 0}, a1)
		}
	}
}

// Emit IR materializing a pre-interned quoted datum into `rax` directly onto a reverse IR accumulator.
func xaInitEmitQvalBuf(qv any, slot any, qenv any, acc any) any {
	return xaInitEmitQvalDst(qv, 0, slot, qenv, acc)
}

// Stream-compile a slice of quotes one quote at a time directly from pre-normalized label-free IR into `csst`.
func xaInitParQuotesLoop(quos any, slot any, o2p any, qenv any, csst any) any {
	if (quos == nil) {
		return csst
	} else {
		ent := alHead(quos)
		qid := alHead(ent)
		qv := alTail(ent)
		qlbl := xaInitQenvLbl("xq_", qid, alAt(qenv, 3))
		a1 := xaInitEmitQvalDst(qv, 0, slot, qenv, nil)
		a2 := alCons([]any{17, qlbl, 0}, a1)
		ir := reverse(a2)
		nsst := xaStreamAddFnIrNorm(ir, alHead(csst), 0, nth(1, csst), nth(2, csst))
		return xaInitParQuotesLoop(alTail(quos), slot, o2p, qenv, nsst)
	}
}

// `pmap-vec` worker compiling one contiguous weight-balanced quote chunk into packed `(cpos plen pvec rels)` bytes.
func xaInitParQuoteChunk(task any) any {
	quos := nth(0, task)
	slot := nth(1, task)
	o2p := nth(2, task)
	qenv := nth(3, task)
	csst := xaInitParQuotesLoop(quos, slot, o2p, qenv, xaStreamNew(0, nil))
	cpos := alHead(csst)
	packed := xaParPackCacc(nth(2, csst), 0, nil, nil)
	return []any{cpos, nth(0, packed), nth(1, packed), nth(2, packed)}
}

// Partition weighted quotes into up to `remk` contiguous order-preserving chunks balanced by node weight.
func xaInitSplitWquos(wquos any, remk any, target any, cur any, curw any, acc any) any {
	if (wquos == nil) {
		return reverse(func() any { if (cur == nil) { return acc }; return alCons(reverse(cur), acc) }())
	} else if (remk <= 1) {
		return xaInitSplitWquos(alTail(wquos), 1, target, alCons(alTail(alHead(wquos)), cur), curw, acc)
	} else {
		it := alHead(wquos)
		w := alHead(it)
		ent := alTail(it)
		nw := alWrap((curw + w))
		if ((!(cur == nil)) && (nw >= target)) {
			return xaInitSplitWquos(
				alTail(wquos),
				alWrap((remk - 1)),
				target,
				[]any{ent},
				w,
				alCons(reverse(cur), acc),
			)
		} else {
			return xaInitSplitWquos(alTail(wquos), remk, target, alCons(ent, cur), nw, acc)
		}
	}
}

// Build a vector of parallel quote-worker tasks from partitioned quote chunks.
func xaInitMkQtasks(chunks any, slot any, o2p any, qenv any, acc any) any {
	if (chunks == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaInitMkQtasks(
			alTail(chunks),
			slot,
			o2p,
			qenv,
			alCons([]any{alHead(chunks), slot, o2p, qenv}, acc),
		)
	}
}

// Append packed quote chunks onto streaming assembler state `sst` in exact order without unpacking into cons cells.
func xaInitMergeQchunks(resVec any, idx any, n any, vbase any, pos any, gtbl any, acc any) any {
	if (idx >= n) {
		return []any{pos, gtbl, acc}
	} else {
		ch := alAt(resVec, idx)
		cpos := nth(0, ch)
		plen := nth(1, ch)
		pvec := nth(2, ch)
		rels := nth(3, ch)
		cvbase := alWrap((vbase + pos))
		nacc := func() any { if (plen == 0) { return acc }; return alCons([]any{pvec, plen, rels, cvbase}, acc) }()
		return xaInitMergeQchunks(resVec, alWrap((idx + 1)), n, vbase, alWrap((pos + cpos)), gtbl, nacc)
	}
}

// Stream pre-interned quotes sequentially on the main thread when total quote weight is small (avoids a pmap-vec barrier).
func xaInitStreamSeqQuotes(quos any, slot any, qenv any, vbase any, sst any) any {
	if (quos == nil) {
		return sst
	} else {
		ent := alHead(quos)
		qlbl := xaInitQenvLbl("xq_", alHead(ent), alAt(qenv, 3))
		a1 := xaInitEmitQvalDst(alTail(ent), 0, slot, qenv, nil)
		ir := reverse(alCons([]any{17, qlbl, 0}, a1))
		nsst := xaStreamAddFnIrNorm(ir, alHead(sst), vbase, nth(1, sst), nth(2, sst))
		return xaInitStreamSeqQuotes(alTail(quos), slot, qenv, vbase, nsst)
	}
}

// Compile pre-interned weighted quotes in parallel chunks when total weight justifies thread-pool dispatch, else sequentially.
func xaInitStreamParQuotes(wquos any, rquos any, totw any, slot any, o2p any, mod any, vbase any, sst any) any {
	qenv := []any{xaCmodXcmsyms(mod), xaCmodXcmstrs(mod), xaCmodXcmbigs(mod), xaCmodXcmobjpfx(mod)}
	if (totw < 800) {
		return xaInitStreamSeqQuotes(rquos, slot, qenv, vbase, sst)
	} else {
		nw := func() any { if (totw >= 4000) { return 8 }; return 4 }()
		target := func() any {
			t0 := alWrap(alDiv(alWrap((totw + alWrap((nw - 1)))), nw))
			if (t0 < 1) {
				return 1
			} else {
				return t0
			}
		}()
		chunks := xaInitSplitWquos(wquos, nw, target, nil, 0, nil)
		tasks := xaInitMkQtasks(chunks, slot, o2p, qenv, nil)
		resVec := pmapVec(xaInitParQuoteChunk, tasks)
		return xaInitMergeQchunks(resVec, 0, alLen(resVec), vbase, alHead(sst), nth(1, sst), nth(2, sst))
	}
}

// Emit startup initialization code materializing an arbitrary quoted datum (atoms, f64, vectors, maps, and lists) into rax.
// An f64 is boxed directly from its exact IEEE-754 bits via `rt_f64_box` (avoids pulling the decimal parser/BigInt stack).
func xaInitBuildQval(qv any, ctx any, mod any) any {
	if (qv == nil) {
		return alCons(ctx, xaEmit(mod, movRi(0, 7)))
	} else if numberp(qv) {
		return alCons(ctx, xaCgInt(qv, mod))
	} else if stringp(qv) {
		return alCons(ctx, xaCgStr(qv, mod))
	} else if symbolp(qv) {
		return alCons(ctx, xaCgSymLit(alStr(qv), mod))
	} else if f64p(qv) {
		return alCons(ctx, xaEmit(mod, movRi(0, xaBeA64F64ToBits(qv)), movqXr(0, 0), call("rt_f64_box")))
	} else if (pairp(qv) == nil) {
		panic(alCat("Unsupported quoted literal value: ", formatSexp(qv)))
	} else if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_vec_lit")) {
		return xaInitBuildQvec(alTail(qv), ctx, mod)
	} else if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_map_lit")) {
		return xaInitBuildQmap(alTail(qv), ctx, mod)
	} else {
		return xaInitBuildQlistSpine(qv, ctx, mod)
	}
}

// Emit startup code constructing a quoted map literal by building its key-value pair list and calling `rt_b_map_from_pairs`.
func xaInitBuildQmap(pairs any, ctx any, mod any) any {
	saved := xaFnctxXfcslot(ctx)
	rr := xaInitBuildQval(pairs, ctx, mod)
	ctx1 := xaCtxRestoreSlot(saved, alHead(rr))
	m1 := xaEmit(alTail(rr), movRr(7, 0), call("rt_b_map_from_pairs"))
	return alCons(ctx1, m1)
}

// Emit startup code evaluating quoted vector elements into descending stack slots for `rt_b_vec`.
func xaInitBuildQvecLoop(elems any, sl any, ctx any, mod any) any {
	if (elems == nil) {
		return alCons(ctx, mod)
	} else {
		saved := xaFnctxXfcslot(ctx)
		rr := xaInitBuildQval(alHead(elems), ctx, mod)
		ctx1 := xaCtxRestoreSlot(saved, alHead(rr))
		m1 := xaEmit(alTail(rr), movMr(5, xaSlotOff(sl), 0))
		return xaInitBuildQvecLoop(alTail(elems), (sl - 1), ctx1, m1)
	}
}

// Emit startup code constructing a quoted `#(...)` vector literal via `rt_b_vec`, or in place
// (`xa-init-build-qvec-heap`) when its elements would overrun the init-frame staging budget.
func xaInitBuildQvec(elems any, ctx any, mod any) any {
	if (xaChkPlen(elems, 0) < 0) {
		panic("Malformed vector literal: improper argument list")
	} else {
		n := xaListLen(elems)
		if alEqual(n, 0) {
			return xaInitBuildQvec0In(ctx, mod)
		} else if (!(alTruthy(xaInitQvecStagedP(xaFnctxXfcslot(ctx), n)))) {
			return xaInitBuildQvecHeap(elems, n, ctx, mod)
		} else {
			saved := xaFnctxXfcslot(ctx)
			sp := xaCtxAllocSlots(n, ctx)
			base := alHead(sp)
			ctx1 := alTail(sp)
			topsl := ((base + n) - 1)
			ev := xaInitBuildQvecLoop(elems, topsl, ctx1, mod)
			ctx2 := xaCtxRestoreSlot(saved, alHead(ev))
			return alCons(ctx2, xaEmit(xaEmit(alTail(ev), movRi(7, n)), leaRm(6, 5, xaSlotOff(topsl)), call("rt_b_vec")))
		}
	}
}

// Emit startup code building a quoted vector literal too wide for init-frame staging (`xa-init-qvec-staged-p`) in
// place: `rt_w2p_alloc_vec_nil` allocates it nil-filled into one reserved GC slot, then each element, built above that
// slot, is stored through the `rt_rem_slot` barrier at the vector's current (reloaded) address. Leaves it in rax.
func xaInitBuildQvecHeap(elems any, n any, ctx any, mod any) any {
	saved := xaFnctxXfcslot(ctx)
	sp := xaCtxAllocSlot(ctx)
	voff := xaSlotOff(alHead(sp))
	m1 := xaEmit(mod, movRi(7, n), call("rt_w2p_alloc_vec_nil"), movMr(5, voff, 0))
	ev := xaInitBuildQvecHeapLoop(elems, 0, voff, alTail(sp), m1)
	ctx2 := xaCtxRestoreSlot(saved, alHead(ev))
	return alCons(ctx2, xaEmit(alTail(ev), movRm(0, 5, voff)))
}

// Emit startup code storing quoted vector elements `i..` into the heap vector rooted at `[rbp+voff]`: build the
// element into rax, move it to rsi, point rdi at element `i` of the reloaded vector (tagged address + 16 - 5 + 8i)
// and call `rt_rem_slot`, which stores it and records the slot when an old-generation vector gets a nursery object.
func xaInitBuildQvecHeapLoop(elems any, i any, voff any, ctx any, mod any) any {
	if (elems == nil) {
		return alCons(ctx, mod)
	} else {
		saved := xaFnctxXfcslot(ctx)
		rr := xaInitBuildQval(alHead(elems), ctx, mod)
		ctx1 := xaCtxRestoreSlot(saved, alHead(rr))
		m1 := xaEmit(
			alTail(rr),
			movRr(6, 0),
			movRm(7, 5, voff),
			addRi(7, alWrap((11 + alWrap((8 * i))))),
			call("rt_rem_slot"),
		)
		return xaInitBuildQvecHeapLoop(alTail(elems), alWrap((i + 1)), voff, ctx1, m1)
	}
}

// Fast path emitting startup construction of an empty quoted vector `#()`.
func xaInitBuildQvec0In(ctx any, mod any) any {
	return alCons(ctx, xaEmit(mod, movRi(7, 0), movRi(6, 0), call("rt_b_vec")))
}

// Iteratively split a quoted list spine into reversed elements and final tail, stopping before embedded `__xa_vec_lit`/`__xa_map_lit`.
func xaQpairSplit(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return alCons(acc, xs)
	} else if (symbolp(alHead(xs)) &&
		(alEqual(alStr(alHead(xs)), "__xa_vec_lit") || alEqual(alStr(alHead(xs)), "__xa_map_lit"))) {
		return alCons(acc, xs)
	} else {
		return xaQpairSplit(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Build a quoted list spine right-to-left from reversed elements using `rt_b_cons` against a spilled tail slot.
func xaInitQlistConsLoop(revs any, stail any, ctx any, mod any) any {
	if (revs == nil) {
		return alCons(ctx, mod)
	} else {
		saved := xaFnctxXfcslot(ctx)
		r1 := xaInitBuildQval(alHead(revs), ctx, mod)
		ctx1 := xaCtxRestoreSlot(saved, alHead(r1))
		m1 := xaEmit(alTail(r1), movRr(7, 0))
		m2 := xaEmit(m1, movRm(6, 5, xaSlotOff(stail)))
		m3 := xaEmit(m2, call("rt_b_cons"))
		if (alTail(revs) == nil) {
			return alCons(ctx1, m3)
		} else {
			m4 := xaEmit(m3, movMr(5, xaSlotOff(stail), 0))
			return xaInitQlistConsLoop(alTail(revs), stail, ctx1, m4)
		}
	}
}

// Emit iterative startup code constructing a quoted proper or dotted list without deep recursion.
func xaInitBuildQlistSpine(qv any, ctx any, mod any) any {
	sp := xaQpairSplit(qv, nil)
	revs := alHead(sp)
	tail := alTail(sp)
	saved := xaFnctxXfcslot(ctx)
	slp := xaCtxAllocSlot(ctx)
	stail := alHead(slp)
	ctx1 := alTail(slp)
	rt := xaInitBuildQval(tail, ctx1, mod)
	ctx2 := xaCtxRestoreSlot(xaFnctxXfcslot(ctx1), alHead(rt))
	m1 := xaEmit(alTail(rt), movMr(5, xaSlotOff(stail), 0))
	rl := xaInitQlistConsLoop(revs, stail, ctx2, m1)
	return alCons(xaCtxRestoreSlot(saved, alHead(rl)), alTail(rl))
}

// Emit startup code populating every `xq_*` quoted-aggregate global slot in the module.
func xaInitQuotesLoop(quos any, ctx any, mod any) any {
	if (quos == nil) {
		return alCons(ctx, mod)
	} else {
		ent := alHead(quos)
		qid := alHead(ent)
		qv := alTail(ent)
		saved := xaFnctxXfcslot(ctx)
		rr := xaInitBuildQval(qv, ctx, mod)
		ctx1 := xaCtxRestoreSlot(saved, alHead(rr))
		qlbl := xaObjSym("xq_", qid, alTail(rr))
		m1 := xaEmit(alTail(rr), movRipr(qlbl, 0))
		return xaInitQuotesLoop(alTail(quos), ctx1, m1)
	}
}

// Append top-level expression code to the init function, skipping it in sandbox-worker child processes when `rt_opt_sbworker != 0`.
func xaEmitInitTopcode(topcode any, allowskip any, mod any, buf any) any {
	if (topcode == nil) {
		return alCons(buf, mod)
	} else if (allowskip == nil) {
		return alCons(xaRevPrepend(topcode, buf), mod)
	} else {
		lp := xaCmodLabel(".Lst", mod)
		skiplbl := alHead(lp)
		mod2 := alTail(lp)
		b1 := alCons([]any{16, 0, "rt_opt_sbworker"}, buf)
		b2 := alCons([]any{10, 0, 0}, b1)
		b3 := alCons([]any{5, "ne", skiplbl}, b2)
		b4 := xaRevPrepend(topcode, b3)
		return alCons(alCons([]any{0, skiplbl}, b4), mod2)
	}
}

// Reject any mutable top-level globals at data-emission time under Alien's strict purity guarantee.
func xaEmitDataGlobs(globord any, mod any, acc any) any {
	if (globord == nil) {
		return acc
	} else {
		panic(alCat("Pure error: mutable globals are not supported: ", alTail(alHead(globord))))
	}
}

// Emit zero-initialized 8-byte data slots (`xbig_*`) for interned bignum literals.
func xaEmitDataBigslots(bigord any, mod any, acc any) any {
	if (bigord == nil) {
		return acc
	} else {
		bid := alHead(alHead(bigord))
		lbl := xaObjSym("xbig_", bid, mod)
		return xaAsm(acc, label(lbl), quadData(0), xaEmitDataBigslots(alTail(bigord), mod))
	}
}

// Emit nil-initialized (7) 8-byte data slots (`xq_*`) for startup-built quoted aggregates.
func xaEmitDataQuoslots(quos any, mod any, acc any) any {
	if (quos == nil) {
		return acc
	} else {
		qid := alHead(alHead(quos))
		lbl := xaObjSym("xq_", qid, mod)
		return xaAsm(acc, label(lbl), quadData(7), xaEmitDataQuoslots(alTail(quos), mod))
	}
}

// Emit nil-initialized (7) 8-byte data slots (`xsym_*`) for interned module symbols.
func xaEmitDataSymslots(symord any, mod any, acc any) any {
	if (symord == nil) {
		return acc
	} else {
		ent := alHead(symord)
		sid := alHead(ent)
		slbl := xaObjSym("xsym_", sid, mod)
		return xaAsm(acc, label(slbl), quadData(7), xaEmitDataSymslots(alTail(symord), mod))
	}
}

// Emit NUL-terminated C-string name buffers (`xsymn_*`) passed to `rt_intern_buf` at startup.
func xaEmitDataSymstrs(symord any, mod any, acc any) any {
	if (symord == nil) {
		return acc
	} else {
		ent := alHead(symord)
		sid := alHead(ent)
		nm := alTail(ent)
		nlbl := xaObjSym("xsymn_", sid, mod)
		buf := xaRtDataCstr(nlbl, nm, acc)
		return xaEmitDataSymstrs(alTail(symord), mod, buf)
	}
}

// Emit NUL-terminated decimal C-string buffers (`xbign_*`) passed to `rt_cstr_to_num` at startup.
func xaEmitDataBigstrs(bigord any, mod any, acc any) any {
	if (bigord == nil) {
		return acc
	} else {
		ent := alHead(bigord)
		bid := alHead(ent)
		dec := alTail(ent)
		nlbl := xaObjSym("xbign_", bid, mod)
		buf := xaRtDataCstr(nlbl, dec, acc)
		return xaEmitDataBigstrs(alTail(bigord), mod, buf)
	}
}

// Emit 8-byte-aligned tagged static heap string objects (`xstr_*`, header tag 16) directly in `.data`.
func xaEmitDataStrs(strord any, mod any, acc any) any {
	if (strord == nil) {
		return acc
	} else {
		ent := alHead(strord)
		sid := alHead(ent)
		sval := alTail(ent)
		slen := alLen(sval)
		rawlen := (17 + slen)
		pad8 := xaAlign8Pad(rawlen)
		aligned := (rawlen + pad8)
		hshift := (aligned * 256)
		hdr := (hshift + 16)
		zpad := (1 + pad8)
		lbl := xaObjSym("xstr_", sid, mod)
		return xaAsm(
			acc,
			label(lbl),
			quadData(hdr),
			quadData(slen),
			ascii(sval),
			zeroBytes(zpad),
			xaEmitDataStrs(alTail(strord), mod),
		)
	}
}

// Emit static top-level function name C-strings (`xen_*`) and static closure objects (`xclo_*`) for all module functions.
func xaEmitDataFnclos(names any, mod any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		arity := nth(1, frec)
		flbl := xaFnLblOf(fid, fname, mod)
		clbl := xaCloLblOf(fid, fname, mod)
		elbl := xaObjSym("xen_", fid, mod)
		__th_1 := acc
		__th_2 := xaRtDataCstr(elbl, fname, __th_1)
		__th_3 := xaRtDataBclo(clbl, flbl, arity, __th_2)
		return xaEmitDataFnclos(alTail(names), mod, __th_3)
	}
}

// Convert a list of exported function names into an AVL string set for O(log n) filtering.
func xaBuildNameSet(names any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		return xaBuildNameSet(alTail(names), xaSbPut(alHead(names), true, tbl))
	}
}

// Filter the module's function order down to names present in the explicit `(export ...)` set.
func xaFilterExportNames(names any, eset any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		if ((xaSbGet(nm, eset) == nil) == nil) {
			return xaFilterExportNames(alTail(names), eset, alCons(nm, acc))
		} else {
			return xaFilterExportNames(alTail(names), eset, acc)
		}
	}
}

// Determine the list of externally visible exported function names (explicit exports, or all non-private functions),
// leaving out the Wave-T14 linked private functions (`xa-tgx-marked`): they are linkable symbols for a sibling's
// template instances, never names a host or sandbox may resolve.
func xaExportNamesFor(mod any) any {
	exps := xaCmodXcmexports(mod)
	names := func() any { if ((exps == nil) == nil) { return xaFilterExportNames(xaCmodXcmfunord(mod), xaBuildNameSet(exps, nil), nil) }; return xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), nil) }()
	tgx := xaTgxMarked(mod)
	if (tgx == nil) {
		return names
	} else {
		return xaTgxDropNames(names, xaTgxUnion(tgx, nil), nil)
	}
}

// True when exported function `nm` declares a unique (`!`) parameter in the module's uniqueness table `utbl`.
func xaExportUniqP(nm any, utbl any) any {
	uhit := xaUqUtblGet(nm, utbl)
	return alAnd(
		(!(uhit == nil)),
		func() any {
			return alAnd((!(alTail(uhit) == nil)), func() any { return xaUqAnyNonnullP(alHead(alTail(uhit))) })
		},
	)
}

// Drop imported-module functions (qualified `mod/name`) that take unique parameters: they are library kit
// internals (for example `crypto_mlkem_ntt/ntt-at`) that other modules call, never host entry points, so the
// host-resolvable export table leaves them out instead of rejecting the whole program.
func xaHostExportFilter(names any, utbl any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		if ((xaModLastSlash(nm, 0, -1) >= 0) && alTruthy(xaExportUniqP(nm, utbl))) {
			return xaHostExportFilter(alTail(names), utbl, acc)
		} else {
			return xaHostExportFilter(alTail(names), utbl, alCons(nm, acc))
		}
	}
}

// Names a host (`xa_exports_table`, JIT and sandbox calls by name) may resolve: xa-export-names-for without the
// unique-parameter functions of imported modules.
func xaHostExportNamesFor(mod any) any {
	return xaHostExportFilter(xaExportNamesFor(mod), xaCmodUtbl(mod), nil)
}

// Reject any JIT/sandbox host-callable exported function that declares a unique (`!`) parameter.
func xaJitExportUniqLoop(names any, utbl any) any {
	if (names == nil) {
		return true
	} else {
		uhit := xaUqUtblGet(alHead(names), utbl)
		if ((!(uhit == nil)) &&
			(!(alTail(uhit) == nil)) &&
			alTruthy(xaUqAnyNonnullP(alHead(alTail(uhit))))) {
			panic(alCat("Uniqueness error: function callable by name from the host cannot declare unique (!) parameters: ", alCat(alHead(names), " (host-provided arguments are shared; use def- for helpers that take unique parameters)")))
		} else {
			return xaJitExportUniqLoop(alTail(names), utbl)
		}
	}
}

// JIT / sandbox units are entered by NAME (xa-jit-call, xa-jit-sandbox*), which bypasses the first-class-use
// check of the uniqueness checker. Entry functions receive host-owned (shared) arguments, so FBIP in-place
// updates on a "!" entry parameter would write into host objects. The resolvable names are exactly
// xa-host-export-names-for (the (export ...) set, else every non-def- function, minus imported-module functions with
// unique params, which the host cannot resolve), so reject unique params on the remaining names.
func xaCheckJitExportUniq(mod any) any {
	_ok := xaJitExportUniqLoop(xaHostExportNamesFor(mod), xaCmodUtbl(mod))
	return mod
}

// Emit `(name-ptr, closure-ptr, arity)` triples for `xa_exports_table` without a trailing terminator.
func xaEmitDataExportsBody(names any, mod any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		arity := nth(1, frec)
		clbl := xaCloLblOf(fid, fname, mod)
		elbl := xaObjSym("xen_", fid, mod)
		return xaAsm(
			acc,
			quadLabel(elbl),
			quadLabel(clbl),
			quadData(arity),
			xaEmitDataExportsBody(alTail(names), mod),
		)
	}
}

// Emit the three-qword zero terminator closing an exports or profiling table.
func xaEmitExportsTermOnto(acc any) any {
	return xaAsm(acc, quadData(0), quadData(0), quadData(0))
}

// Emit the 24-byte exports terminator carrying the in-bounds `BTBL` sentinel (`1112817986`) in its second qword.
func xaEmitExportsBtblTermOnto(acc any) any {
	return xaAsm(acc, quadData(0), quadData(1112817986), quadData(0))
}

// Parse an unsigned decimal integer from `s` starting at `i` until delimiter byte `end-ch`, returning `nil` on mismatch.
func xaParseUintUntil(s any, i any, n any, endCh any, acc any, gotP any) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if alEqual(c, endCh) {
			if alTruthy(gotP) {
				return acc
			} else {
				return nil
			}
		} else if ((c >= 48) && (c <= 57)) {
			return xaParseUintUntil(
				s,
				alWrap((i + 1)),
				n,
				endCh,
				alWrap((alWrap((acc * 10)) + alWrap((c - 48)))),
				true,
			)
		} else {
			return nil
		}
	}
}

// Advance `i` past contiguous ASCII decimal digits in `s` up to `n`.
func xaSkipDigits(s any, i any, n any) any {
	if ((i < n) &&
		alTruthy(func() any {
			c := alAt(s, i)
			return ((c >= 48) && (c <= 57))
		}())) {
		return xaSkipDigits(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Skip an optional parallel-chunk prefix `_c<digits>_` starting at `pos` in `lbl`, returning the index after it.
func xaSkipChunkPfx(lbl any, pos any, n any) any {
	if ((alWrap((n - pos)) >= 4) && alTruthy(stringEqAt(lbl, pos, "_c"))) {
		p := xaSkipDigits(lbl, alWrap((pos + 2)), n)
		if ((p > alWrap((pos + 2))) && (p < n) && (alAt(lbl, p) == 95)) {
			return alWrap((p + 1))
		} else {
			return pos
		}
	} else {
		return pos
	}
}

// Extract the owning function id encoded in a lifted-lambda closure label (`<objpfx>[_c<k>_]xclo_lam_f<fid>_*`), or `nil`.
func xaParseLamBtblFid(lbl any, objpfx any) any {
	pl := alLen(objpfx)
	n := alLen(lbl)
	if ((n >= alWrap((pl + 12))) && ((pl == 0) || alTruthy(stringEqAt(lbl, 0, objpfx)))) {
		p := xaSkipChunkPfx(lbl, pl, n)
		if ((alWrap((n - p)) >= 12) && alTruthy(stringEqAt(lbl, p, "xclo_lam_f"))) {
			return xaParseUintUntil(lbl, alWrap((p + 10)), n, 95, 0, nil)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Emit `BTBL` entries mapping lifted-lambda closure labels to their owning function's name symbol,
// plus a `name = 0` barrier entry before trailing top-level lambdas in non-XAO builds.
func xaEmitDataLamBtblLoop(items any, mod any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		if (pairp(it) && alEqual(alHead(it), 0) && pairp(alTail(it)) && stringp(nth(1, it))) {
			clbl := nth(1, it)
			if alEqual(clbl, "xa_bt_top_bar_mark") {
				return xaAsm(
					acc,
					quadData(1),
					quadData(0),
					quadLabel("xa_bt_top_bar"),
					xaEmitDataLamBtblLoop(alTail(items), mod),
				)
			} else {
				fid := xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod))
				if (fid == nil) {
					return xaEmitDataLamBtblLoop(alTail(items), mod, acc)
				} else {
					elbl := xaObjSym("xen_", fid, mod)
					return xaAsm(
						acc,
						quadLabel(elbl),
						quadLabel(clbl),
						quadData(0),
						xaEmitDataLamBtblLoop(alTail(items), mod),
					)
				}
			}
		} else {
			return xaEmitDataLamBtblLoop(alTail(items), mod, acc)
		}
	}
}

// Emit `(name-ptr, call-count, cycle-total)` profiling table entries (`xpc_*_c`/`xpc_*_t`) for every module function.
func xaEmitDataProfLoop(names any, mod any, acc any) any {
	if (names == nil) {
		return xaEmitExportsTermOnto(acc)
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		elbl := xaObjSym("xen_", fid, mod)
		clbl := xaCat3("xpc_", alStr(fid), "_c")
		tlbl := xaCat3("xpc_", alStr(fid), "_t")
		return xaAsm(
			acc,
			quadLabel(elbl),
			label(clbl),
			quadData(0),
			label(tlbl),
			quadData(0),
			xaEmitDataProfLoop(alTail(names), mod),
		)
	}
}

// Emit the aligned `xa_prof_table` symbol (empty single-zero word when `--profile` is disabled).
func xaEmitDataProfTable(mod any, acc any) any {
	b0 := xaAsm(acc, align8())
	b1 := xaAsm(b0, label("xa_prof_table"))
	if (xaCmodXcmprof(mod) == nil) {
		return xaAsm(b1, quadData(0))
	} else {
		return xaEmitDataProfLoop(xaCmodXcmfunord(mod), mod, b1)
	}
}

// Read whole literal qword records; a relocation or any other directive ends the run.
func xaAirPoolQwords(xs any, words any) any {
	if (pairp(xs) && alEq(caar(xs), 46) && numberp(alHead(alTail(alHead(xs))))) {
		return xaAirPoolQwords(alTail(xs), alCons(alHead(alTail(alHead(xs))), words))
	} else {
		return alCons(words, xs)
	}
}

// Compare full payloads after the first-word lookup: distinct tables can share the same first word.
func xaAirPoolQwordsFind(words any, bucket any) any {
	if (bucket == nil) {
		return nil
	} else if alEqual(words, caar(bucket)) {
		return cdar(bucket)
	} else {
		return xaAirPoolQwordsFind(words, alTail(bucket))
	}
}

// Move one already-validated literal run onto the reversed output.
func xaAirPoolQwordsCopy(xs any, end any, acc any) any {
	if alEq(xs, end) {
		return acc
	} else {
		return xaAirPoolQwordsCopy(alTail(xs), end, alCons(alHead(xs), acc))
	}
}

// Pool large backend-generated numeric constants, leaving addresses, strings, boxed data and mutable globals alone.
// Both native backends emit an align8/xb*_dr_ label/qword run for an address of an immutable raw data literal.
func xaAirPoolRawDataLoop(xs any, table any, aliases any, acc any) any {
	if (xs == nil) {
		return alCons(aliases, acc)
	} else {
		f := alHead(xs)
		lab := alHead(alTail(xs))
		nm := func() any { if alEq(alHead(lab), 0) { return alHead(alTail(lab)) }; return nil }()
		body := alTail(alTail(xs))
		if (alEq(alHead(f), 50) &&
			stringp(nm) &&
			(alTruthy(stringEqAt(nm, 0, "xbx_dr_")) || alTruthy(stringEqAt(nm, 0, "xba_dr_"))) &&
			alEq(caar(body), 46)) {
			run := xaAirPoolQwords(body, nil)
			words := alHead(run)
			rest := alTail(run)
			acc1 := alCons(lab, alCons(f, acc))
			if ((xaListLen(words) >= 16) && ((rest == nil) || alEq(caar(rest), 50) || alEq(caar(rest), 0))) {
				key := alHead(alTail(alHead(body)))
				bucket := alGet(table, key)
				canon := xaAirPoolQwordsFind(words, bucket)
				if (canon == nil) {
					return xaAirPoolRawDataLoop(
						rest,
						alPut(table, key, alCons(alCons(words, nm), bucket)),
						aliases,
						xaAirPoolQwordsCopy(body, rest, acc1),
					)
				} else {
					return xaAirPoolRawDataLoop(
						rest,
						table,
						alPut(aliases, canon, alCons(lab, alGet(aliases, canon))),
						alCons(f, acc),
					)
				}
			} else {
				return xaAirPoolRawDataLoop(rest, table, aliases, xaAirPoolQwordsCopy(body, rest, acc1))
			}
		} else {
			return xaAirPoolRawDataLoop(alTail(xs), table, aliases, alCons(f, acc))
		}
	}
}

// Bind every original relocation target at its canonical payload. Put aliases before the canonical label so the
// canonical symbol still spans the full record in object symbol tables.
func xaAirPoolRawDataAliases(xs any, aliases any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		f := alHead(xs)
		more := func() any { if alEq(alHead(f), 0) { return alGet(aliases, alHead(alTail(f))) }; return nil }()
		return xaAirPoolRawDataAliases(alTail(xs), aliases, xaRevPrepend(more, alCons(f, acc)))
	}
}

// Convert reversed data IR to forward order, sharing raw runtime constants without changing code or relocations.
func xaAirPoolRawData(xs any) any {
	fwd := reverse(xs)
	r := xaAirPoolRawDataLoop(fwd, map[any]any{}, map[any]any{}, nil)
	aliases := alHead(r)
	if (alLen(aliases) == 0) {
		return fwd
	} else {
		return xaAirPoolRawDataAliases(alTail(r), aliases, nil)
	}
}

// Assemble user data, optionally pooling native constants and appending the native backtrace extension.
func xaBuildUserDataOpts(mod any, poolP any, btblP any) any {
	rbigs := reverse(xaCmodXcmbigord(mod))
	rsyms := reverse(xaCmodXcmsymord(mod))
	d0 := xaAsm(nil, label("xa_user_globals_start"))
	d1 := xaAsm(d0, label("xa_const_globals_start"))
	d2 := xaEmitDataBigslots(rbigs, mod, d1)
	d3 := xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod)), mod, d2)
	d4 := xaEmitDataSymslots(rsyms, mod, d3)
	d4b := xaAsm(d4, label("xa_const_globals_end"))
	d4c := xaAsm(d4b, label("xa_mut_globals_start"))
	d4d := xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod)), mod, d4c)
	d4e := xaAsm(d4d, label("xa_mut_globals_end"))
	d5 := xaAsm(d4e, label("xa_user_globals_end"))
	d6 := xaEmitDataSymstrs(rsyms, mod, d5)
	d7 := xaEmitDataBigstrs(rbigs, mod, d6)
	d8 := xaEmitDataStrs(reverse(xaCmodXcmstrord(mod)), mod, d7)
	d8b := xaRevPrepend(
		func() any { if alTruthy(poolP) { return xaAirPoolRawData(xaCmodXcmdata(mod)) }; return reverse(xaCmodXcmdata(mod)) }(),
		d8,
	)
	d9 := xaEmitDataFnclos(xaCmodXcmfunord(mod), mod, d8b)
	d10 := xaAsm(d9, label("xa_exports_table"))
	d11 := xaEmitDataExportsBody(xaHostExportNamesFor(mod), mod, d10)
	d12 := func() any { if alTruthy(btblP) { return xaEmitDataBtbl(mod, d11) }; return d11 }()
	__th_1 := d12
	__th_2 := xaEmitExportsTermOnto(__th_1)
	__th_3 := xaEmitDataProfTable(mod, __th_2)
	return reverse(__th_3)
}

// Append the metadata used to symbolize native return addresses, after the public export entries.
func xaEmitDataBtbl(mod any, acc any) any {
	__th_1 := acc
	__th_2 := xaEmitExportsBtblTermOnto(__th_1)
	__th_3 := xaEmitDataExportsBody(xaCmodXcmfunord(mod), mod, __th_2)
	return xaEmitDataLamBtblLoop(xaCmodXcmdata(mod), mod, __th_3)
}

// Preserve the original data layout for JIT and other emitters not using the portable AOT constant pool.
func xaBuildUserData(mod any) any {
	return xaBuildUserDataOpts(mod, nil, true)
}

// Emit static function name C-strings (`xen_*`) and closures (`xclo_*`) only for labels present in `live-m`.
// local
func xaEmitDataFnclosLive(names any, mod any, liveM any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		arity := nth(1, frec)
		flbl := xaFnLblOf(fid, fname, mod)
		clbl := xaCloLblOf(fid, fname, mod)
		elbl := xaObjSym("xen_", fid, mod)
		a1 := func() any { if alTruthy(xaSbHasP(elbl, liveM)) { return xaRtDataCstr(elbl, fname, acc) }; return acc }()
		a2 := func() any { if alTruthy(xaSbHasP(clbl, liveM)) { return xaRtDataBclo(clbl, flbl, arity, a1) }; return a1 }()
		return xaEmitDataFnclosLive(alTail(names), mod, liveM, a2)
	}
}

// Select pooling only for native AOT finalization; code and labels have all been collected at this point.
func xaBuildUserDataPooled(mod any) any {
	return xaBuildUserDataOpts(mod, true, true)
}

// Filter a list of function names to those present in `kept-fns`, preserving order.
// local
func xaFilterKeptFnames(names any, keptFns any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		return xaFilterKeptFnames(
			alTail(names),
			keptFns,
			func() any { if (alGet(keptFns, nm) == nil) { return acc }; return alCons(nm, acc) }(),
		)
	}
}

// Build a map of emitted `xen_<fid>` labels for all function names in `names`.
// local
func xaBuildXenSet(names any, mod any, m any) any {
	if (names == nil) {
		return m
	} else {
		frec := alTail(xaSbGet(alHead(names), xaCmodXcmfuns(mod)))
		elbl := xaObjSym("xen_", alHead(frec), mod)
		return xaBuildXenSet(alTail(names), mod, xaSbPut(elbl, true, m))
	}
}

// Emit lifted-lambda `BTBL` entries strictly when their owning `xen_<fid>` symbol exists in `xen-set`.
// local
func xaEmitDataLamBtblLive(items any, mod any, xenSet any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		if (pairp(it) && alEqual(alHead(it), 0) && pairp(alTail(it)) && stringp(nth(1, it))) {
			clbl := nth(1, it)
			if alEqual(clbl, "xa_bt_top_bar_mark") {
				return xaAsm(
					acc,
					quadData(1),
					quadData(0),
					quadLabel("xa_bt_top_bar"),
					xaEmitDataLamBtblLive(alTail(items), mod, xenSet),
				)
			} else {
				fid := xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod))
				if (fid == nil) {
					return xaEmitDataLamBtblLive(alTail(items), mod, xenSet, acc)
				} else {
					elbl := xaObjSym("xen_", fid, mod)
					if (!(alTruthy(xaSbHasP(elbl, xenSet)))) {
						return xaEmitDataLamBtblLive(alTail(items), mod, xenSet, acc)
					} else {
						return xaAsm(
							acc,
							quadLabel(elbl),
							quadLabel(clbl),
							quadData(0),
							xaEmitDataLamBtblLive(alTail(items), mod, xenSet),
						)
					}
				}
			}
		} else {
			return xaEmitDataLamBtblLive(alTail(items), mod, xenSet, acc)
		}
	}
}

// Drop dead 7-item `xa-rt-data-bclo` static closure records (`align8, label, qdata 10272, qlabel flbl, ...`)
// from forward `xcmdata` whose `flbl` was shaken out of `kept-flbls`.
// local
func xaFilterXcmdataBcloFwd(xs any, keptFlbls any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		e0 := alHead(xs)
		r1 := alTail(xs)
		r2 := func() any { if pairp(r1) { return alTail(r1) }; return nil }()
		r3 := func() any { if pairp(r2) { return alTail(r2) }; return nil }()
		r4 := func() any { if pairp(r3) { return alTail(r3) }; return nil }()
		r5 := func() any { if pairp(r4) { return alTail(r4) }; return nil }()
		r6 := func() any { if pairp(r5) { return alTail(r5) }; return nil }()
		dropP := (pairp(r6) &&
			pairp(e0) &&
			alEqual(alHead(e0), 50) &&
			pairp(alHead(r1)) &&
			alEqual(alHead(alHead(r1)), 0) &&
			pairp(alHead(r2)) &&
			alEqual(alHead(alHead(r2)), 46) &&
			alEqual(nth(1, alHead(r2)), 10272) &&
			pairp(alHead(r3)) &&
			alEqual(alHead(alHead(r3)), 47) &&
			stringp(nth(1, alHead(r3))) &&
			(!(alTruthy(xaSbHasP(nth(1, alHead(r3)), keptFlbls)))))
		if alTruthy(dropP) {
			return xaFilterXcmdataBcloFwd(alTail(r6), keptFlbls, acc)
		} else {
			return xaFilterXcmdataBcloFwd(r1, keptFlbls, alCons(e0, acc))
		}
	}
}

// Filter reversed `xcmdata` to drop dead lambda closure records whose target `flbl` is absent from `kept-flbls`.
func xaFilterXcmdataLive(xcmdata any, keptFlbls any) any {
	if (keptFlbls == nil) {
		return xcmdata
	} else {
		return xaFilterXcmdataBcloFwd(reverse(xcmdata), keptFlbls, nil)
	}
}

// Pooled user data shaking dead functions (`kept-fns`) out of `xen_*`, `xclo_*`, `xa_exports_table`, and `BTBL`,
// while keeping complete backtrace symbolization for every live function when `xa_exports_table` is referenced.
func xaBuildUserDataShakenFns(mod any, liveM any, keptFns any, keptFlbls any) any {
	xdat := xaFilterXcmdataLive(xaCmodXcmdata(mod), keptFlbls)
	mod2 := func() any { if (keptFlbls == nil) { return mod }; return xaCmodUpd(mod, _data, xdat) }()
	if ((liveM == nil) || (!(alTruthy(xaSbHasP("xa_exports_table", liveM))))) {
		return xaBuildUserDataShaken(mod2, liveM)
	} else if (keptFns == nil) {
		return xaBuildUserDataOpts(mod2, true, true)
	} else {
		keptOrd := xaFilterKeptFnames(xaCmodXcmfunord(mod2), keptFns, nil)
		keptExps := xaFilterKeptFnames(xaHostExportNamesFor(mod2), keptFns, nil)
		xenSet := xaBuildXenSet(keptOrd, mod2, map[any]any{})
		rbigs := reverse(xaCmodXcmbigord(mod2))
		rsyms := reverse(xaCmodXcmsymord(mod2))
		d0 := xaAsm(nil, label("xa_user_globals_start"))
		d1 := xaAsm(d0, label("xa_const_globals_start"))
		d2 := xaEmitDataBigslots(rbigs, mod2, d1)
		d3 := xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod2)), mod2, d2)
		d4 := xaEmitDataSymslots(rsyms, mod2, d3)
		d4b := xaAsm(d4, label("xa_const_globals_end"))
		d4c := xaAsm(d4b, label("xa_mut_globals_start"))
		d4d := xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod2)), mod2, d4c)
		d4e := xaAsm(d4d, label("xa_mut_globals_end"))
		d5 := xaAsm(d4e, label("xa_user_globals_end"))
		d6 := xaEmitDataSymstrs(rsyms, mod2, d5)
		d7 := xaEmitDataBigstrs(rbigs, mod2, d6)
		d8 := xaEmitDataStrs(reverse(xaCmodXcmstrord(mod2)), mod2, d7)
		d8b := xaRevPrepend(xaAirPoolRawData(xdat), d8)
		d9 := xaEmitDataFnclos(keptOrd, mod2, d8b)
		d10 := xaAsm(d9, label("xa_exports_table"))
		d11 := xaEmitDataExportsBody(keptExps, mod2, d10)
		d12 := func() any {
			__th_1 := d11
			__th_2 := xaEmitExportsBtblTermOnto(__th_1)
			__th_3 := xaEmitDataExportsBody(keptOrd, mod2, __th_2)
			__th_4 := xaEmitDataLamBtblLive(xdat, mod2, xenSet, __th_3)
			return xaEmitExportsTermOnto(__th_4)
		}()
		d13 := func() any { if alTruthy(xaSbHasP("xa_prof_table", liveM)) { return xaEmitDataProfTable(mod2, d12) }; return d12 }()
		return reverse(d13)
	}
}

// Pooled user data shaking dead `xa_exports_table`, `btbl`, `xen_*`, `xclo_*`, and `xa_prof_table` when unreferenced.
func xaBuildUserDataShaken(mod any, liveM any) any {
	if ((liveM == nil) || alTruthy(xaSbHasP("xa_exports_table", liveM))) {
		return xaBuildUserDataOpts(mod, true, true)
	} else {
		rbigs := reverse(xaCmodXcmbigord(mod))
		rsyms := reverse(xaCmodXcmsymord(mod))
		d0 := xaAsm(nil, label("xa_user_globals_start"))
		d1 := xaAsm(d0, label("xa_const_globals_start"))
		d2 := xaEmitDataBigslots(rbigs, mod, d1)
		d3 := xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod)), mod, d2)
		d4 := xaEmitDataSymslots(rsyms, mod, d3)
		d4b := xaAsm(d4, label("xa_const_globals_end"))
		d4c := xaAsm(d4b, label("xa_mut_globals_start"))
		d4d := xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod)), mod, d4c)
		d4e := xaAsm(d4d, label("xa_mut_globals_end"))
		d5 := xaAsm(d4e, label("xa_user_globals_end"))
		d6 := xaEmitDataSymstrs(rsyms, mod, d5)
		d7 := xaEmitDataBigstrs(rbigs, mod, d6)
		d8 := xaEmitDataStrs(reverse(xaCmodXcmstrord(mod)), mod, d7)
		d8b := xaRevPrepend(xaAirPoolRawData(xaCmodXcmdata(mod)), d8)
		d9 := xaEmitDataFnclosLive(xaCmodXcmfunord(mod), mod, liveM, d8b)
		d10 := func() any { if alTruthy(xaSbHasP("xa_prof_table", liveM)) { return xaEmitDataProfTable(mod, d9) }; return d9 }()
		return reverse(d10)
	}
}

// Run either `-O2` or standard `-O1` IR peephole optimization on a function's instruction list.
func xaPeepholeForMod(insts any, mod any) any {
	if alTruthy(xaCmodO2P(mod)) {
		return xaPeepholeO2(insts)
	} else {
		return xaPeephole(insts)
	}
}

// Split a list into its first `k` elements and remaining tail for parallel chunk partitioning.
func xaTakeDrop(xs any, k any, acc any) any {
	if ((k <= 0) || (xs == nil)) {
		return alCons(reverse(acc), xs)
	} else {
		return xaTakeDrop(alTail(xs), (k - 1), alCons(alHead(xs), acc))
	}
}

// Fast-clear the module's code buffer (`car`) without rebuilding the outer `cmod` tuple during parallel chunk compilation.
func xaParResetCode(mod any) any {
	return alCons(nil, alTail(mod))
}

// Extract string-named label definitions and chunk-relative offsets from a compiled instruction sequence.
func xaParCollectStrDefs(insts any, tbl any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		if (alHead(ins) == 0) {
			lbl := nth(1, ins)
			if stringp(lbl) {
				addr := xaSbGetVal(lbl, tbl)
				if (addr == nil) {
					return xaParCollectStrDefs(alTail(insts), tbl, acc)
				} else {
					return xaParCollectStrDefs(alTail(insts), tbl, alCons(alCons(lbl, addr), acc))
				}
			} else {
				return xaParCollectStrDefs(alTail(insts), tbl, acc)
			}
		} else {
			return xaParCollectStrDefs(alTail(insts), tbl, acc)
		}
	}
}

// Stream one numeric worker function and collect named definitions from its layout events, not a third IR walk.
func xaParStreamFn(insts0 any, sst any, sdefs any) any {
	insts := xaX64CompactTcStores(insts0)
	pos := alHead(sst)
	gtbl := nth(1, sst)
	acc := nth(2, sst)
	p1 := xaStreamPass1AlignFn(insts, pos, 0, nil, 0)
	if (p1 == nil) {
		out := xaStreamAddFnIr(insts, 0, sst)
		return alCons(out, xaParCollectStrDefs(insts, nth(1, out), sdefs))
	} else {
		nlbls := nth(3, p1)
		if (nlbls == 0) {
			return alCons([]any{alHead(p1), gtbl, xaStreamFnPass2Loop(insts, pos, gtbl, nil, nil, acc)}, sdefs)
		} else {
			evts := reverse(nth(2, p1))
			usemap := (nlbls > 8)
			ltbl := func() any { if alTruthy(usemap) { return map[any]any{} }; return nil }()
			lay := func() any {
				if alTruthy(nth(4, p1)) {
					tbla := func() any { if alTruthy(usemap) { return xaBuildTblaMap(evts, map[any]any{}) }; return xaBuildTblaAlist(evts, nil) }()
					rel := xaRelaxFnEvents(evts, pos, 0, tbla, usemap, gtbl, ltbl, nil)
					return alCons(alWrap((alHead(rel) + nth(1, p1))), alTail(rel))
				} else {
					tp := xaApplyEvtsNobr(evts, 0, usemap, gtbl, ltbl)
					return []any{alHead(p1), alHead(tp), alTail(tp), nil}
				}
			}()
			g1 := nth(1, lay)
			a1 := xaStreamFnPass2Loop(insts, pos, g1, nth(2, lay), nth(3, lay), acc)
			return alCons([]any{alHead(lay), g1, a1}, xaParAddEventDefs(evts, g1, sdefs))
		}
	}
}

// Export only named labels, in reverse definition order matching the worker's original IR walk.
func xaParAddEventDefs(evts any, tbl any, acc any) any {
	if (evts == nil) {
		return acc
	} else {
		ev := alHead(evts)
		if (pairp(ev) && ((alHead(ev) & 63) == 0)) {
			lbl := alTail(alTail(ev))
			if stringp(lbl) {
				return xaParAddEventDefs(alTail(evts), tbl, alCons(alCons(lbl, alGet(tbl, lbl)), acc))
			} else {
				return xaParAddEventDefs(alTail(evts), tbl, acc)
			}
		} else {
			return xaParAddEventDefs(alTail(evts), tbl, acc)
		}
	}
}

// Pack bytes `[lo, hi)` (`1 <= hi - lo <= 6`) of `s` little-endian into a fixnum code chunk (`len` in bits 56..63).
// local
func xaParPackStrWord(s any, lo any, hi any, shift any, acc any) any {
	if (lo >= hi) {
		return acc
	} else {
		return xaParPackStrWord(
			s,
			alWrap((lo + 1)),
			hi,
			alWrap((shift + 8)),
			(acc | alWrap(alShl(alAt(s, lo), shift))),
		)
	}
}

// Count total packed `i64-vec` words in reversed code accumulator `cacc` with zero allocations.
// local
func xaParCountCacc(cacc any, acc int64) int64 {
	if (cacc == nil) {
		return acc
	} else {
		el := alHead(cacc)
		return xaParCountCacc(
			alTail(cacc),
			alWrap((acc + func() any { if stringp(el) { return alWrap(alDiv(alWrap((alLen(el) + 5)), 6)) }; return 1 }())),
		)
	}
}

// Fill `!i64-vec` `out` in reverse from `dst` downward for string bytes `[0, pos)` of `s`, then resume `xa-par-fill-cacc`.
// local
// !unique: out: !i64-vec
func xaParFillStr(s any, pos int64, cacc any, revIdx int64, dst int64, out []int64, relsFwd any) any {
	if (pos <= 0) {
		return xaParFillCacc(cacc, revIdx, dst, out, relsFwd)
	} else {
		k := func() any { if (pos >= 6) { return 6 }; return pos }()
		lo := alWrap((pos - k))
		w := xaParPackStrWord(s, lo, pos, 0, alWrap(alShl(k, 56)))
		return xaParFillStr(
			s,
			lo,
			cacc,
			alWrap((revIdx + 1)),
			alWrap((dst - 1)),
			i64VecSet(out, dst, w),
			relsFwd,
		)
	}
}

// Fill `!i64-vec` `out` in place from `dst` downward while collecting indexed relocations in `rels-fwd`.
// local
// !unique: out: !i64-vec
func xaParFillCacc(cacc any, revIdx int64, dst int64, out []int64, relsFwd any) any {
	if (cacc == nil) {
		return []any{revIdx, out, relsFwd}
	} else {
		el := alHead(cacc)
		if pairp(el) {
			return xaParFillCacc(
				alTail(cacc),
				alWrap((revIdx + 1)),
				alWrap((dst - 1)),
				out,
				alCons(alCons(revIdx, el), relsFwd),
			)
		} else if stringp(el) {
			return xaParFillStr(el, alLen(el), alTail(cacc), revIdx, dst, out, relsFwd)
		} else {
			return xaParFillCacc(
				alTail(cacc),
				alWrap((revIdx + 1)),
				alWrap((dst - 1)),
				i64VecSet(out, dst, el),
				relsFwd,
			)
		}
	}
}

