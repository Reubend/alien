// [Alien pure view (go) | 197 fns, 0 structs | 0 effectful]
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
func alList(xs ...any) []any { return xs }
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// List of strings used in compiler-analysis symbol and binding passes.
type XaCompAnaStrList = []string

// Pair of strings used in compiler-analysis rename and alias maps.
type XaCompAnaStrPair = struct{ Head string; Tail string }

// Generic list of `(a . b)` pairs for compiler-analysis association tables.
type XaCompAnaPairList[A any, B any] = []struct{ Head A; Tail B }

// Constructs the 27-field compiler module state (hot/cold code streams, label counter, and 24-slot metadata vector).
func makeXaCmod(xcmcode any, xcmcold any, xcmid any, xcmfuns any, xcmfunord any, xcmglobs any, xcmglobord any, xcmtops any, xcmlams any, xcmsyms any, xcmsymord any, xcmstrs any, xcmstrord any, xcmbigs any, xcmbigord any, xcmquos any, xcmdata any, xcminline any, xcmlocals any, xcmexports any, xcmfixparams any, xcmprof any, xcmobjpfx any, xcmpure any, xcmo2 any, xcmqlbls any, xcmdbg any) any {
	return alCons(xcmcode, alCons(xcmcold, alCons(xcmid, []any{
		xcmfuns,
		xcmfunord,
		xcmglobs,
		xcmglobord,
		xcmtops,
		xcmlams,
		xcmsyms,
		xcmsymord,
		xcmstrs,
		xcmstrord,
		xcmbigs,
		xcmbigord,
		xcmquos,
		xcmdata,
		xcminline,
		xcmlocals,
		xcmexports,
		xcmfixparams,
		xcmprof,
		xcmobjpfx,
		xcmpure,
		xcmo2,
		xcmqlbls,
		xcmdbg,
	})))
}

// Functionally replaces the 24-slot metadata vector of an xa-cmod while keeping its hot/cold code lists and id counter.
func xaCmodWithV(mod any, nv any) any {
	r1 := alTail(mod)
	r2 := alTail(r1)
	return alCons(alHead(mod), alCons(alHead(r1), alCons(alHead(r2), nv)))
}

// Returns the module's hot IR instruction stream (stored in reverse emission order).
func xaCmodXcmcode(item any) any {
	return alHead(item)
}

// Returns the module's cold IR instruction stream for slow paths and runtime error traps.
func xaCmodXcmcold(item any) any {
	return alHead(alTail(item))
}

// Returns the module's next monotonic numeric id for labels, symbols, strings, and quoted data.
func xaCmodXcmid(item any) any {
	return alHead(alTail(alTail(item)))
}

// Returns the module's compiled function table mapping function names to metadata.
func xaCmodXcmfuns(item any) any {
	return alAt(alTail(alTail(alTail(item))), 0)
}

// Returns the deterministic emission order list of compiled functions in the module.
func xaCmodXcmfunord(item any) any {
	return alAt(alTail(alTail(alTail(item))), 1)
}

// Returns the module's global variable table.
func xaCmodXcmglobs(item any) any {
	return alAt(alTail(alTail(alTail(item))), 2)
}

// Returns the deterministic declaration order list of module globals.
func xaCmodXcmglobord(item any) any {
	return alAt(alTail(alTail(alTail(item))), 3)
}

// Returns the list of top-level initialization expressions to emit into the module entry point.
func xaCmodXcmtops(item any) any {
	return alAt(alTail(alTail(alTail(item))), 4)
}

// Returns the table of closure-lifted anonymous lambda definitions in the module.
func xaCmodXcmlams(item any) any {
	return alAt(alTail(alTail(alTail(item))), 5)
}

// Returns the interned symbol lookup map (lowercased name -> numeric symbol id).
func xaCmodXcmsyms(item any) any {
	return alAt(alTail(alTail(alTail(item))), 6)
}

// Returns the deterministic registration order of interned symbols for static data emission.
func xaCmodXcmsymord(item any) any {
	return alAt(alTail(alTail(alTail(item))), 7)
}

// Returns the interned string literal map (string -> numeric string id).
func xaCmodXcmstrs(item any) any {
	return alAt(alTail(alTail(alTail(item))), 8)
}

// Returns the deterministic registration order of interned string literals.
func xaCmodXcmstrord(item any) any {
	return alAt(alTail(alTail(alTail(item))), 9)
}

// Returns the interned bigint literal map (decimal string -> numeric bigint id).
func xaCmodXcmbigs(item any) any {
	return alAt(alTail(alTail(alTail(item))), 10)
}

// Returns the deterministic registration order of interned bigint literals.
func xaCmodXcmbigord(item any) any {
	return alAt(alTail(alTail(alTail(item))), 11)
}

// Returns the list of registered quoted-datum constants awaiting static/init construction.
func xaCmodXcmquos(item any) any {
	return alAt(alTail(alTail(alTail(item))), 12)
}

// Returns the module's static data segment entries.
func xaCmodXcmdata(item any) any {
	return alAt(alTail(alTail(alTail(item))), 13)
}

// Returns the inline-candidate table populated for direct function inlining.
func xaCmodXcminline(item any) any {
	return alAt(alTail(alTail(alTail(item))), 14)
}

// Returns the set of module-local (`defun-local`/`def-`) function names.
func xaCmodXcmlocals(item any) any {
	return alAt(alTail(alTail(alTail(item))), 15)
}

// Returns the module's explicit export list for cross-module visibility and tree shaking.
func xaCmodXcmexports(item any) any {
	return alAt(alTail(alTail(alTail(item))), 16)
}

// Returns the fixnum-parameter analysis table recording parameters proven to hold tagged fixnums.
func xaCmodXcmfixparams(item any) any {
	return alAt(alTail(alTail(alTail(item))), 17)
}

// Returns whether compiler profiling instrumentation is enabled for the module.
func xaCmodXcmprof(item any) any {
	return alAt(alTail(alTail(alTail(item))), 18)
}

// Returns the symbol/label prefix used when compiling separate `.xao` object files.
func xaCmodXcmobjpfx(item any) any {
	return alAt(alTail(alTail(alTail(item))), 19)
}

// Returns whether `--pure` immutability semantics are enforced on the module.
func xaCmodXcmpure(item any) any {
	return alAt(alTail(alTail(alTail(item))), 20)
}

// Returns the `-O2` flag or extended analysis tuple `(o2-p lintbl typtbl cflags retguard extra)`.
func xaCmodXcmo2(item any) any {
	return alAt(alTail(alTail(alTail(item))), 21)
}

// Reports whether `-O2` optimization mode is enabled, handling both bare boolean, `'size` (`-Os`), and tuple `xcmo2` forms.
func xaCmodO2P(mod any) any {
	o2 := xaCmodXcmo2(mod)
	if pairp(o2) {
		return alHead(o2)
	} else {
		return (!(o2 == nil))
	}
}

// Reports whether `-Os` size-aware optimization mode (`'size`) is enabled on `mod`.
func xaCmodOptSizeP(mod any) any {
	o2 := xaCmodXcmo2(mod)
	return alEq(func() any { if pairp(o2) { return alHead(o2) }; return o2 }(), alSym("size"))
}

// Extracts the FBIP linear-ownership table from slot 1 of the module's `xcmo2` tuple.
func xaCmodLintbl(mod any) any {
	o2 := xaCmodXcmo2(mod)
	if pairp(o2) {
		r1 := alTail(o2)
		if pairp(r1) {
			return alHead(r1)
		} else {
			return r1
		}
	} else {
		return nil
	}
}

// Extracts the gradual type-checker table `(fntypes . stypes)` from slot 2 of `xcmo2`.
func xaCmodTyptbl(mod any) any {
	o2 := xaCmodXcmo2(mod)
	if (pairp(o2) && pairp(alTail(o2)) && pairp(alTail(alTail(o2)))) {
		return nth(2, o2)
	} else {
		return nil
	}
}

// Extracts the compiler-flags tuple `(contracts caps sandbox trace-fn)` from slot 3 of `xcmo2`.
func xaCmodCflags(mod any) any {
	o2 := xaCmodXcmo2(mod)
	if (pairp(o2) &&
		pairp(alTail(o2)) &&
		pairp(alTail(alTail(o2))) &&
		pairp(alTail(alTail(alTail(o2))))) {
		return nth(3, o2)
	} else {
		return nil
	}
}

// Reports whether runtime `requires`/`ensures`/`decreases` contract checking is active.
func xaCmodContractsP(mod any) any {
	cf := xaCmodCflags(mod)
	if pairp(cf) {
		return (!(alHead(cf) == nil))
	} else {
		return nil
	}
}

// Extracts the static `--caps` capability allowlist from the module's compiler flags.
func xaCmodCaps(mod any) any {
	cf := xaCmodCflags(mod)
	if (pairp(cf) && pairp(alTail(cf))) {
		return nth(1, cf)
	} else {
		return nil
	}
}

// Reports whether sandbox compilation mode is enabled (disallowing JIT and capability escapes).
func xaCmodSandboxP(mod any) any {
	cf := xaCmodCflags(mod)
	if (pairp(cf) && pairp(alTail(cf)) && pairp(alTail(alTail(cf)))) {
		return (!(nth(2, cf) == nil))
	} else {
		return nil
	}
}

// Extracts the optional `--trace` target function pattern from the module's compiler flags.
func xaCmodTraceFn(mod any) any {
	cf := xaCmodCflags(mod)
	if (pairp(cf) &&
		pairp(alTail(cf)) &&
		pairp(alTail(alTail(cf))) &&
		pairp(alTail(alTail(alTail(cf))))) {
		return nth(3, cf)
	} else {
		return nil
	}
}

// Returns t when `fname` is an internal embedded stdlib helper excluded from `--trace "*"` (preventing recursive
// tracing when the tracer calls `xa-std-json-str` -> `xa-json-*` escapers, or traced key sorts reach `xa-u32-cmp`).
func xaTraceStdHelperP(fname string) bool {
	n := alLen(fname)
	return (((n >= 7) && alEqual(alSub(fname, 0, 7), "xa-std-")) ||
		((n >= 8) && alEqual(alSub(fname, 0, 8), "xa-json-")) ||
		((n >= 7) && alEqual(alSub(fname, 0, 7), "xa-u32-")) ||
		((n >= 8) && alEqual(alSub(fname, 0, 8), "xa-kcmp-")) ||
		((n >= 8) && alEqual(alSub(fname, 0, 8), "xa-pvec-")))
}

// Tests whether a function name matches the `--trace` filter; wildcard `*` excludes internal stdlib helpers.
func xaTraceMatchesP(tfn any, fname string) bool {
	if ((tfn == nil) || alEqual(alLen(tfn), 0) || alEqual(alLen(fname), 0)) {
		return nil
	} else if alEqual(tfn, "*") {
		return (!alTruthy(xaTraceStdHelperP(fname)))
	} else {
		return alEqual(tfn, fname)
	}
}

// Bounds-safe list indexing helper for reading optional trailing slots of versioned metadata tuples.
func xaNthSafe(n int64, xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (n == 0) {
		return alHead(xs)
	} else if (!pairp(alTail(xs))) {
		return nil
	} else if (n == 1) {
		return alHead(alTail(xs))
	} else {
		return xaNthSafe(alWrap((n - 2)), alTail(alTail(xs)))
	}
}

// Rejects incompatible `--strict-types` and `--no-typecheck` flags when both `cflags` slots 6 and 8 are set.
func xaCheckStrictNotcConflict(mod any) any {
	cf := xaCmodCflags(mod)
	if ((!(xaNthSafe(6, cf) == nil)) && (!(xaNthSafe(8, cf) == nil))) {
		panic("CLI error: --strict-types cannot be combined with --no-typecheck")
	} else {
		return true
	}
}

// Extracts the return-guard analysis table from slot 4 of the module's `xcmo2` tuple.
func xaCmodRetguard(mod any) any {
	o2 := xaCmodXcmo2(mod)
	if pairp(o2) {
		return xaNthSafe(4, o2)
	} else {
		return nil
	}
}

// Extracts the extended analysis pair `(utbl fncaps)` from slot 5 of `xcmo2`.
func xaCmodExtra(mod any) any {
	o2 := xaCmodXcmo2(mod)
	if pairp(o2) {
		return xaNthSafe(5, o2)
	} else {
		return nil
	}
}

// Functionally replaces slot 21 (`xcmo2`) inside the module's metadata vector.
func xaCmodSetO2(mod any, o2val any) any {
	return xaCmodWithV(mod, alPut(alTail(alTail(alTail(mod))), 21, o2val))
}

// Updates the FBIP linear-ownership table inside `xcmo2` while preserving all sibling slots.
func xaCmodSetLintbl(mod any, lintbl any) any {
	return xaCmodSetO2(
		mod,
		[]any{
			xaCmodO2P(mod),
			lintbl,
			xaCmodTyptbl(mod),
			xaCmodCflags(mod),
			xaCmodRetguard(mod),
			xaCmodExtra(mod),
		},
	)
}

// Updates the gradual type table inside `xcmo2` while preserving all sibling slots.
func xaCmodSetTyptbl(mod any, typtbl any) any {
	return xaCmodSetO2(
		mod,
		[]any{
			xaCmodO2P(mod),
			xaCmodLintbl(mod),
			typtbl,
			xaCmodCflags(mod),
			xaCmodRetguard(mod),
			xaCmodExtra(mod),
		},
	)
}

// Updates the compiler-flags tuple inside `xcmo2` while preserving all sibling slots.
func xaCmodSetCflags(mod any, cflags any) any {
	return xaCmodSetO2(
		mod,
		[]any{
			xaCmodO2P(mod),
			xaCmodLintbl(mod),
			xaCmodTyptbl(mod),
			cflags,
			xaCmodRetguard(mod),
			xaCmodExtra(mod),
		},
	)
}

// Updates the extended analysis tuple `(utbl fncaps)` in slot 5 of `xcmo2`.
func xaCmodSetExtra(mod any, extra any) any {
	return xaCmodSetO2(
		mod,
		[]any{
			xaCmodO2P(mod),
			xaCmodLintbl(mod),
			xaCmodTyptbl(mod),
			xaCmodCflags(mod),
			xaCmodRetguard(mod),
			extra,
		},
	)
}

// Extracts the affine/linear uniqueness (`!T`) ownership table from the module's extra payload.
func xaCmodUtbl(mod any) any {
	ex := xaCmodExtra(mod)
	if pairp(ex) {
		return alHead(ex)
	} else {
		return nil
	}
}

// Updates the uniqueness-ownership table in the module's extra payload while keeping `fncaps` and `ffi`.
func xaCmodSetUtbl(mod any, utbl any) any {
	return xaCmodSetExtra(mod, []any{utbl, xaCmodFncaps(mod), xaCmodFfi(mod)})
}

// Extracts the per-function capability table from slot 1 of the module's extra payload.
func xaCmodFncaps(mod any) any {
	ex := xaCmodExtra(mod)
	if (pairp(ex) && pairp(alTail(ex))) {
		return alHead(alTail(ex))
	} else {
		return nil
	}
}

// Updates the per-function capability table in the module's extra payload while keeping `utbl` and `ffi`.
func xaCmodSetFncaps(mod any, fncaps any) any {
	return xaCmodSetExtra(mod, []any{xaCmodUtbl(mod), fncaps, xaCmodFfi(mod)})
}

// Extracts the FFI declarations pair `(externs . exports)` from slot 2 of the module's extra payload.
func xaCmodFfi(mod any) any {
	ex := xaCmodExtra(mod)
	if (pairp(ex) && pairp(alTail(ex)) && pairp(alTail(alTail(ex)))) {
		return alHead(alTail(alTail(ex)))
	} else {
		return nil
	}
}

// Updates the FFI declarations pair `(externs . exports)` in the module's extra payload while keeping `utbl` and `fncaps`.
func xaCmodSetFfi(mod any, ffi any) any {
	return xaCmodSetExtra(mod, []any{xaCmodUtbl(mod), xaCmodFncaps(mod), ffi})
}

// Constructs the 14-slot per-function codegen context tracking stack layout, lexical env, TCO/leaf state, and regs.
func makeXaFnctx(xfcfn any, xfcbodylbl any, xfcenv any, xfcparlocs any, xfcslot any, xfcmaxslot any, xfcboxed any, xfccapt any, xfcparams any, xfcmut any, xfcleaf any, xfcfreeregs any, xfcinlinedepth any, xfcfix any) any {
	return []any{
		xfcfn,
		xfcbodylbl,
		xfcenv,
		xfcparlocs,
		xfcslot,
		xfcmaxslot,
		xfcboxed,
		xfccapt,
		xfcparams,
		xfcmut,
		xfcleaf,
		xfcfreeregs,
		xfcinlinedepth,
		xfcfix,
	}
}

// Returns the name of the function currently being compiled.
func xaFnctxXfcfn(item any) any {
	return alAt(item, 0)
}

// Returns the loop-entry label used by self-tail-call optimization (self-TCO).
func xaFnctxXfcbodylbl(item any) any {
	return alAt(item, 1)
}

// Returns the lexical variable-to-location environment for the current function.
func xaFnctxXfcenv(item any) any {
	return alAt(item, 2)
}

// Returns the ordered parameter storage locations used to reload arguments on self-TCO jumps.
func xaFnctxXfcparlocs(item any) any {
	return alAt(item, 3)
}

// Returns the next available stack-frame spill slot index.
func xaFnctxXfcslot(item any) any {
	return alAt(item, 4)
}

// Returns the high-water mark of stack slots allocated in the current function frame.
func xaFnctxXfcmaxslot(item any) any {
	return alAt(item, 5)
}

// Returns the set of mutable captured variables allocated in heap boxes.
func xaFnctxXfcboxed(item any) any {
	return alAt(item, 6)
}

// Returns the closure capture list for the current lambda or function.
func xaFnctxXfccapt(item any) any {
	return alAt(item, 7)
}

// Returns the current function's formal parameter list.
func xaFnctxXfcparams(item any) any {
	return alAt(item, 8)
}

// Returns the set of variables mutated via assignment inside the current function.
func xaFnctxXfcmut(item any) any {
	return alAt(item, 9)
}

// Returns whether the current function is a zero-call leaf eligible for frameless/fast codegen.
func xaFnctxXfcleaf(item any) any {
	return alAt(item, 10)
}

// Returns the list of currently unallocated callee-saved registers available for local bindings.
func xaFnctxXfcfreeregs(item any) any {
	return alAt(item, 11)
}

// Returns the current direct-inlining recursion depth to bound code growth.
func xaFnctxXfcinlinedepth(item any) any {
	return alAt(item, 12)
}

// Returns the set of variables statically known to hold tagged fixnums in the current function.
func xaFnctxXfcfix(item any) any {
	return alAt(item, 13)
}

// Linear string-key alist lookup used by the `xa-cmod-upd` and `xa-fnctx-upd` record-update macros.
func xaUpdAssocGet(k any, al any) any {
	if (al == nil) {
		return nil
	} else if alEqual(k, alHead(alHead(al))) {
		return alHead(al)
	} else {
		return xaUpdAssocGet(k, alTail(al))
	}
}

// Validates keyword/value pairs for record-update macros, rejecting odd counts, unknown fields, and duplicates.
func xaUpdParseKvs(kvs any, fields any, seen any) any {
	if (kvs == nil) {
		return seen
	} else if (pairp(alTail(kvs)) == nil) {
		panic("xa-upd: odd number of keyword/value arguments")
	} else if (symbolp(alHead(kvs)) == nil) {
		panic("xa-upd: expected keyword symbol")
	} else {
		kn := stringDowncase(alStr(alHead(kvs)))
		if (xaUpdAssocGet(kn, fields) == nil) {
			panic(alCat("xa-upd: unknown field ", kn))
		} else if (!(xaUpdAssocGet(kn, seen) == nil)) {
			panic(alCat("xa-upd: duplicate field ", kn))
		} else {
			return xaUpdParseKvs(alTail(alTail(kvs)), fields, alCons(alCons(kn, alHead(alTail(kvs))), seen))
		}
	}
}

// Builds the positional constructor argument list for a record-update macro, keeping unchanged fields via getters.
func xaUpdBuildArgs(fields any, mvar any, kvmap any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		f := alHead(fields)
		hit := xaUpdAssocGet(alHead(f), kvmap)
		expr := func() any { if (hit == nil) { return []any{alTail(f), mvar} }; return alTail(hit) }()
		return xaUpdBuildArgs(alTail(fields), mvar, kvmap, alCons(expr, acc))
	}
}

// Canonical ordered keyword-to-accessor table for all 27 `xa-cmod` fields, driving `xa-cmod-upd`.
func xaCmodFieldsAlist() any {
	return []any{
		alCons(":code", alSym("xa-cmod-xcmcode")),
		alCons(":cold", alSym("xa-cmod-xcmcold")),
		alCons(":id", alSym("xa-cmod-xcmid")),
		alCons(":funs", alSym("xa-cmod-xcmfuns")),
		alCons(":funord", alSym("xa-cmod-xcmfunord")),
		alCons(":globs", alSym("xa-cmod-xcmglobs")),
		alCons(":globord", alSym("xa-cmod-xcmglobord")),
		alCons(":tops", alSym("xa-cmod-xcmtops")),
		alCons(":lams", alSym("xa-cmod-xcmlams")),
		alCons(":syms", alSym("xa-cmod-xcmsyms")),
		alCons(":symord", alSym("xa-cmod-xcmsymord")),
		alCons(":strs", alSym("xa-cmod-xcmstrs")),
		alCons(":strord", alSym("xa-cmod-xcmstrord")),
		alCons(":bigs", alSym("xa-cmod-xcmbigs")),
		alCons(":bigord", alSym("xa-cmod-xcmbigord")),
		alCons(":quos", alSym("xa-cmod-xcmquos")),
		alCons(":data", alSym("xa-cmod-xcmdata")),
		alCons(":inline", alSym("xa-cmod-xcminline")),
		alCons(":locals", alSym("xa-cmod-xcmlocals")),
		alCons(":exports", alSym("xa-cmod-xcmexports")),
		alCons(":fixparams", alSym("xa-cmod-xcmfixparams")),
		alCons(":prof", alSym("xa-cmod-xcmprof")),
		alCons(":objpfx", alSym("xa-cmod-xcmobjpfx")),
		alCons(":pure", alSym("xa-cmod-xcmpure")),
		alCons(":o2", alSym("xa-cmod-xcmo2")),
		alCons(":qlbls", alSym("xa-cmod-xcmqlbls")),
		alCons(":dbg", alSym("xa-cmod-xcmdbg")),
	}
}

// Canonical ordered keyword-to-accessor table for all 14 `xa-fnctx` fields, driving `xa-fnctx-upd`.
func xaFnctxFieldsAlist() any {
	return []any{
		alCons(":fn", alSym("xa-fnctx-xfcfn")),
		alCons(":bodylbl", alSym("xa-fnctx-xfcbodylbl")),
		alCons(":env", alSym("xa-fnctx-xfcenv")),
		alCons(":parlocs", alSym("xa-fnctx-xfcparlocs")),
		alCons(":slot", alSym("xa-fnctx-xfcslot")),
		alCons(":maxslot", alSym("xa-fnctx-xfcmaxslot")),
		alCons(":boxed", alSym("xa-fnctx-xfcboxed")),
		alCons(":capt", alSym("xa-fnctx-xfccapt")),
		alCons(":params", alSym("xa-fnctx-xfcparams")),
		alCons(":mut", alSym("xa-fnctx-xfcmut")),
		alCons(":leaf", alSym("xa-fnctx-xfcleaf")),
		alCons(":freeregs", alSym("xa-fnctx-xfcfreeregs")),
		alCons(":inlinedepth", alSym("xa-fnctx-xfcinlinedepth")),
		alCons(":fix", alSym("xa-fnctx-xfcfix")),
	}
}

// Functional record-update macro for `xa-cmod`; binds non-symbol targets once to avoid duplicate evaluation.
// macro
func xaCmodUpd(mod any, kvs ...any) any {
	fields := xaCmodFieldsAlist()
	kvmap := xaUpdParseKvs(kvs, fields, nil)
	if symbolp(mod) {
		return alCons(alSym("make-xa-cmod"), xaUpdBuildArgs(fields, mod, kvmap, nil))
	} else {
		mv := alQuasiquote(alSym("m#"))
		return alQuasiquote(alList(alSym("let"), alList(alList(alUnquote(mv), alUnquote(mod))), alUnquote(alCons(alSym("make-xa-cmod"), xaUpdBuildArgs(fields, mv, kvmap, nil)))))
	}
}

// Functional record-update macro for `xa-fnctx`; binds non-symbol targets once to avoid duplicate evaluation.
// macro
func xaFnctxUpd(ctx any, kvs ...any) any {
	fields := xaFnctxFieldsAlist()
	kvmap := xaUpdParseKvs(kvs, fields, nil)
	if symbolp(ctx) {
		return alCons(alSym("make-xa-fnctx"), xaUpdBuildArgs(fields, ctx, kvmap, nil))
	} else {
		cv := alQuasiquote(alSym("c#"))
		return alQuasiquote(alList(alSym("let"), alList(alList(alUnquote(cv), alUnquote(ctx))), alUnquote(alCons(alSym("make-xa-fnctx"), xaUpdBuildArgs(fields, cv, kvmap, nil)))))
	}
}

// Expands a list of string keys into `(equal v ...)` test forms for `xa-str-in` and `xa-str-case`.
// local
func xaStrEqList(v any, ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else if (pairp(ks) && stringp(alHead(ks))) {
		return xaStrEqList(v, alTail(ks), alCons([]any{alSym("equal"), v, alHead(ks)}, acc))
	} else {
		panic("xa-str-case: invalid key pattern")
	}
}

// Lowers `xa-str-case` branches into `cond` clauses, validating string/list keys and requiring `else`/`t` last.
// local
func xaStrCaseClauses(v any, cls any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (alTail(cl) == nil)) {
			panic("xa-str-case: malformed clause")
		} else {
			pat := alHead(cl)
			body := alTail(cl)
			if (symbolp(pat) && (alEq(pat, true) || alEqual(stringDowncase(alStr(pat)), "else"))) {
				if (!(alTail(cls) == nil)) {
					panic("xa-str-case: else/t clause must be last")
				} else {
					return xaStrCaseClauses(v, alTail(cls), alCons(alCons(true, body), acc))
				}
			} else if stringp(pat) {
				return xaStrCaseClauses(v, alTail(cls), alCons(alCons([]any{alSym("equal"), v, pat}, body), acc))
			} else if (pairp(pat) && (alTail(pat) == nil) && stringp(alHead(pat))) {
				return xaStrCaseClauses(
					v,
					alTail(cls),
					alCons(alCons([]any{alSym("equal"), v, alHead(pat)}, body), acc),
				)
			} else if pairp(pat) {
				return xaStrCaseClauses(
					v,
					alTail(cls),
					alCons(alCons(alCons(alSym("or"), xaStrEqList(v, pat, nil)), body), acc),
				)
			} else {
				panic("xa-str-case: invalid key pattern")
			}
		}
	}
}

// Stage-0 string membership macro expanding to `equal` tests while evaluating non-atomic scrutinees once.
// macro
func xaStrIn(v any, ks ...any) any {
	if (ks == nil) {
		if (symbolp(v) || stringp(v) || numberp(v)) {
			return nil
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquote(v), nil))
		}
	} else if (alTail(ks) == nil) {
		return alQuasiquote(alList(alSym("equal"), alUnquote(v), alUnquote(alHead(ks))))
	} else if (symbolp(v) && (!(v == nil)) && (!(alEq(v, true)))) {
		return alCons(alSym("or"), xaStrEqList(v, ks, nil))
	} else {
		sv := alQuasiquote(alSym("v#"))
		return alQuasiquote(alList(alSym("let"), alList(alList(alUnquote(sv), alUnquote(v))), alUnquote(alCons(alSym("or"), xaStrEqList(sv, ks, nil)))))
	}
}

// Stage-0 string dispatch macro expanding to `cond` over `equal` tests with single scrutinee evaluation.
// macro
func xaStrCase(v any, clauses ...any) any {
	if (clauses == nil) {
		if (symbolp(v) || stringp(v) || numberp(v)) {
			return nil
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquote(v), nil))
		}
	} else if (symbolp(v) && (!(v == nil)) && (!(alEq(v, true)))) {
		return alCons(alSym("cond"), xaStrCaseClauses(v, clauses, nil))
	} else {
		sv := alQuasiquote(alSym("v#"))
		return alQuasiquote(alList(alSym("let"), alList(alList(alUnquote(sv), alUnquote(v))), alUnquote(alCons(alSym("cond"), xaStrCaseClauses(sv, clauses, nil)))))
	}
}

// Initializes a fresh empty `xa-cmod` with label counter 1, `--pure` enabled by default, and empty tables.
func xaCmodNew() any {
	return makeXaCmod(
		nil,
		nil,
		1,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		"",
		true,
		nil,
		nil,
		nil,
	)
}

// Allocates the next monotonic integer id from `xa-cmod` in O(1) without copying the 23-slot metadata vector.
func xaCmodNextId(mod any) any {
	r1 := alTail(mod)
	r2 := alTail(r1)
	nid := alHead(r2)
	__th_1 := alCons(alWrap((nid + 1)), alTail(r2))
	__th_2 := alCons(alHead(r1), __th_1)
	__th_3 := alCons(alHead(mod), __th_2)
	return alCons(nid, __th_3)
}

// Allocates a fresh numeric code label id on the module.
func xaCmodLabel(pfx any, mod any) any {
	return xaCmodNextId(mod)
}

// Prepends one IR instruction to the module's hot code stream in O(1).
func xaCmodEmit(ins any, mod any) any {
	return alCons(alCons(ins, alHead(mod)), alTail(mod))
}

// Prepends one static data item to the module's data segment (metadata slot 13).
func xaCmodEmitData(ins any, mod any) any {
	v := alTail(alTail(alTail(mod)))
	return xaCmodWithV(mod, alPut(v, 13, alCons(ins, alAt(v, 13))))
}

// Case-insensitively interns a symbol in the module table, assigning a deterministic id and recording emission order.
func xaCmodInternSym(sname any, mod any) any {
	low := stringDowncase(sname)
	hit := xaSbGetVal(low, xaCmodXcmsyms(mod))
	if (!(hit == nil)) {
		return alCons(hit, mod)
	} else {
		pair := xaCmodNextId(mod)
		sid := alHead(pair)
		mod2 := alTail(pair)
		v := alTail(alTail(alTail(mod2)))
		ntbl := xaSbPut(low, sid, alAt(v, 6))
		__th_1 := alCons(alCons(sid, low), alAt(v, 7))
		__th_2 := alPut(alPut(v, 6, ntbl), 7, __th_1)
		__th_3 := xaCmodWithV(mod2, __th_2)
		return alCons(sid, __th_3)
	}
}

// Interns a string literal in the module pool, deduplicating static data while preserving emission order.
func xaCmodInternStr(sval any, mod any) any {
	hit := xaSbGetVal(sval, xaCmodXcmstrs(mod))
	if (!(hit == nil)) {
		return alCons(hit, mod)
	} else {
		pair := xaCmodNextId(mod)
		sid := alHead(pair)
		mod2 := alTail(pair)
		v := alTail(alTail(alTail(mod2)))
		ntbl := xaSbPut(sval, sid, alAt(v, 8))
		__th_1 := alCons(alCons(sid, sval), alAt(v, 9))
		__th_2 := alPut(alPut(v, 8, ntbl), 9, __th_1)
		__th_3 := xaCmodWithV(mod2, __th_2)
		return alCons(sid, __th_3)
	}
}

// Interns a decimal bigint literal string in the module pool for static initialization.
func xaCmodInternBig(decstr any, mod any) any {
	hit := xaSbGetVal(decstr, xaCmodXcmbigs(mod))
	if (!(hit == nil)) {
		return alCons(hit, mod)
	} else {
		pair := xaCmodNextId(mod)
		bid := alHead(pair)
		mod2 := alTail(pair)
		v := alTail(alTail(alTail(mod2)))
		ntbl := xaSbPut(decstr, bid, alAt(v, 10))
		__th_1 := alCons(alCons(bid, decstr), alAt(v, 11))
		__th_2 := alPut(alPut(v, 10, ntbl), 11, __th_1)
		__th_3 := xaCmodWithV(mod2, __th_2)
		return alCons(bid, __th_3)
	}
}

// Registers a quoted datum in the module's quote table under a fresh id.
func xaCmodAddQuote(qval any, mod any) any {
	pair := xaCmodNextId(mod)
	qid := alHead(pair)
	mod2 := alTail(pair)
	v := alTail(alTail(alTail(mod2)))
	nq := alCons(alCons(qid, qval), alAt(v, 12))
	return alCons(qid, xaCmodWithV(mod2, alPut(v, 12, nq)))
}

// Checks whether a non-f64 integer fits in Alien's 61-bit signed tagged fixnum range `[-2^60, 2^60 - 1]`.
func xaFixnumFits(n any) any {
	return ((!f64p(n)) && (n >= -1152921504606846976) && (n <= 1152921504606846975))
}

// Builtin table partition (`a*`): maps name to `(arity direct-rt-label closure-rt-label)`.
func xaBuiltinInfoA(name any) any {
	if alEqual(name, "at") {
		return []any{2, "rt_b_at", "rt_clo_at"}
	} else if alEqual(name, "append") {
		return []any{-1, "rt_b_append", "rt_clo_append"}
	} else if alEqual(name, "append-file") {
		return []any{2, "rt_b_append_file", "rt_clo_append_file"}
	} else if alEqual(name, "assoc") {
		return []any{2, "rt_b_assoc", "rt_clo_assoc"}
	} else if alEqual(name, "apply") {
		return []any{-1, "rt_b_apply", "rt_clo_apply"}
	} else if alEqual(name, "adler32-update") {
		return []any{4, "rt_b_adler32_update", "rt_clo_adler32_update"}
	} else if alEqual(name, "adler32-combine") {
		return []any{3, "rt_b_adler32_combine", "rt_clo_adler32_combine"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`b*`): byte/bytes primitives mapped to `(arity direct-rt-label closure-rt-label)`.
func xaBuiltinInfoB(name any) any {
	if alEqual(name, "byte") {
		return []any{2, "rt_b_char_code_at", "rt_clo_char_code_at"}
	} else if alEqual(name, "bytes-byte") {
		return []any{1, "rt_b_bytes_byte", "rt_clo_bytes_byte"}
	} else if alEqual(name, "bytes-u32") {
		return []any{1, "rt_b_bytes_u32", "rt_clo_bytes_u32"}
	} else if alEqual(name, "bytes-u64") {
		return []any{1, "rt_b_bytes_u64", "rt_clo_bytes_u64"}
	} else if alEqual(name, "bytes-concat") {
		return []any{1, "rt_b_bytes_concat", "rt_clo_bytes_concat"}
	} else if alEqual(name, "bytes-patch-u32") {
		return []any{3, "rt_b_bytes_patch_u32", "rt_clo_bytes_patch_u32"}
	} else if alEqual(name, "bytes-write-file") {
		return []any{3, "rt_b_bytes_write_file", "rt_clo_bytes_write_file"}
	} else if alEqual(name, "bytes-u32-at") {
		return []any{2, "rt_b_bytes_u32_at", "rt_clo_bytes_u32_at"}
	} else if alEqual(name, "bytes-u64-at") {
		return []any{2, "rt_b_bytes_u64_at", "rt_clo_bytes_u64_at"}
	} else if alEqual(name, "bytes-skip-ws") {
		return []any{2, "rt_b_bytes_skip_ws", "rt_clo_bytes_skip_ws"}
	} else if alEqual(name, "bytes-scan-atom") {
		return []any{2, "rt_b_bytes_scan_atom", "rt_clo_bytes_scan_atom"}
	} else if alEqual(name, "bytes-find-byte") {
		return []any{3, "rt_b_bytes_find_byte", "rt_clo_bytes_find_byte"}
	} else if alEqual(name, "bytes-find-non-ascii") {
		return []any{2, "rt_b_bytes_find_non_ascii", "rt_clo_bytes_find_non_ascii"}
	} else if alEqual(name, "bytes-find-html-special") {
		return []any{2, "rt_b_bytes_find_html_special", "rt_clo_bytes_find_html_special"}
	} else if alEqual(name, "bytes-find-byte-in") {
		return []any{4, "rt_b_bytes_find_byte_in", "rt_clo_bytes_find_byte_in"}
	} else if alEqual(name, "bytes-find-json-special") {
		return []any{3, "rt_b_bytes_find_json_special", "rt_clo_bytes_find_json_special"}
	} else if alEqual(name, "bytes-skip-json-ws") {
		return []any{3, "rt_b_bytes_skip_json_ws", "rt_clo_bytes_skip_json_ws"}
	} else if alEqual(name, "bytes-span-eq") {
		return []any{3, "rt_b_string_eq_at", "rt_clo_string_eq_at"}
	} else if alEqual(name, "bytes-crc32c") {
		return []any{3, "rt_b_bytes_crc32c", "rt_clo_bytes_crc32c"}
	} else if alEqual(name, "bytes-to-i64-vec") {
		return []any{3, "rt_b_bytes_to_i64_vec", "rt_clo_bytes_to_i64_vec"}
	} else if alEqual(name, "bytes-to-f64-vec") {
		return []any{3, "rt_b_bytes_to_f64_vec", "rt_clo_bytes_to_f64_vec"}
	} else if alEqual(name, "bytes-to-i32-vec") {
		return []any{3, "rt_b_bytes_to_i32_vec", "rt_clo_bytes_to_i32_vec"}
	} else if alEqual(name, "bytes-to-f32-vec") {
		return []any{3, "rt_b_bytes_to_f32_vec", "rt_clo_bytes_to_f32_vec"}
	} else if alEqual(name, "bytes-from-tvec") {
		return []any{3, "rt_b_bytes_from_tvec", "rt_clo_bytes_from_tvec"}
	} else if alEqual(name, "bytes-i64-at") {
		return []any{2, "rt_b_bytes_i64_at", "rt_clo_bytes_i64_at"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`c*`): cons/list/char/cli primitives mapped to `(arity direct-rt-label closure-rt-label)`.
func xaBuiltinInfoC(name any) any {
	if alEqual(name, "cat") {
		return []any{-1, "rt_b_string_append", "rt_clo_string_append"}
	} else if alEqual(name, "cons") {
		return []any{2, "rt_b_cons", "rt_clo_cons"}
	} else if alEqual(name, "car") {
		return []any{1, "rt_b_car", "rt_clo_car"}
	} else if alEqual(name, "cdr") {
		return []any{1, "rt_b_cdr", "rt_clo_cdr"}
	} else if alEqual(name, "cadr") {
		return []any{1, "rt_b_cadr", "rt_clo_cadr"}
	} else if alEqual(name, "cddr") {
		return []any{1, "rt_b_cddr", "rt_clo_cddr"}
	} else if alEqual(name, "caar") {
		return []any{1, "rt_b_caar", "rt_clo_caar"}
	} else if alEqual(name, "cdar") {
		return []any{1, "rt_b_cdar", "rt_clo_cdar"}
	} else if alEqual(name, "char-code") {
		return []any{1, "rt_b_char_code", "rt_clo_char_code"}
	} else if alEqual(name, "char-code-at") {
		return []any{2, "rt_b_char_code_at", "rt_clo_char_code_at"}
	} else if alEqual(name, "cli-args") {
		return []any{0, "rt_b_cli_args", "rt_clo_cli_args"}
	} else if alEqual(name, "crc32c-u8-vec") {
		return []any{4, "rt_b_crc32c_u8_vec", "rt_clo_crc32c_u8_vec"}
	} else if alEqual(name, "crc32c-str") {
		return []any{4, "rt_b_crc32c_str", "rt_clo_crc32c_str"}
	} else if alEqual(name, "crc32-ieee-u8-vec") {
		return []any{4, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec"}
	} else if alEqual(name, "crc32-ieee-str") {
		return []any{4, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`e*`): equality, element access, and error mapped to runtime labels.
func xaBuiltinInfoE(name any) any {
	if alEqual(name, "eq") {
		return []any{2, "rt_b_eq", "rt_clo_eq"}
	} else if alEqual(name, "equal") {
		return []any{2, "rt_b_equal", "rt_clo_equal"}
	} else if alEqual(name, "elt") {
		return []any{2, "rt_b_elt", "rt_clo_elt"}
	} else if alEqual(name, "error") {
		return []any{-1, "rt_b_error", "rt_clo_error"}
	} else if alEqual(name, "ext-bytes-p") {
		return []any{1, "rt_ext_bytes_p", "rt_clo_ext_bytes_p"}
	} else if alEqual(name, "ext-bytes-from-str") {
		return []any{1, "rt_ext_bytes_from_str", "rt_clo_ext_bytes_from_str"}
	} else if alEqual(name, "ext-bytes-len") {
		return []any{1, "rt_ext_bytes_len", "rt_clo_ext_bytes_len"}
	} else if alEqual(name, "ext-bytes-u8-at") {
		return []any{2, "rt_ext_bytes_u8_at", "rt_clo_ext_bytes_u8_at"}
	} else if alEqual(name, "ext-bytes-u16-at") {
		return []any{2, "rt_ext_bytes_u16_at", "rt_clo_ext_bytes_u16_at"}
	} else if alEqual(name, "ext-bytes-u32-at") {
		return []any{2, "rt_ext_bytes_u32_at", "rt_clo_ext_bytes_u32_at"}
	} else if alEqual(name, "ext-bytes-i64-at") {
		return []any{2, "rt_ext_bytes_i64_at", "rt_clo_ext_bytes_i64_at"}
	} else if alEqual(name, "ext-bytes-u64-at") {
		return []any{2, "rt_ext_bytes_u64_at", "rt_clo_ext_bytes_u64_at"}
	} else if alEqual(name, "ext-bytes-slice") {
		return []any{3, "rt_ext_bytes_slice", "rt_clo_ext_bytes_slice"}
	} else if alEqual(name, "ext-bytes-to-str") {
		return []any{3, "rt_ext_bytes_to_str", "rt_clo_ext_bytes_to_str"}
	} else if alEqual(name, "ext-bytes-crc32c") {
		return []any{4, "rt_ext_bytes_crc32c", "rt_clo_ext_bytes_crc32c"}
	} else if alEqual(name, "ext-bytes-eq") {
		return []any{2, "rt_ext_bytes_eq", "rt_clo_ext_bytes_eq"}
	} else if alEqual(name, "ext-bytes-eq-str-at") {
		return []any{3, "rt_ext_bytes_eq_str_at", "rt_clo_ext_bytes_eq_str_at"}
	} else if alEqual(name, "ext-bytes-cmp-str-range") {
		return []any{4, "rt_ext_bytes_cmp_str_range", "rt_clo_ext_bytes_cmp_str_range"}
	} else if alEqual(name, "ext-bytes-f32-dot-at") {
		return []any{4, "rt_ext_bytes_f32_dot_at", "rt_clo_ext_bytes_f32_dot_at"}
	} else if alEqual(name, "ext-bytes-f32-l2-at") {
		return []any{4, "rt_ext_bytes_f32_l2_at", "rt_clo_ext_bytes_f32_l2_at"}
	} else if alEqual(name, "ext-bytes-f32-dot-batch") {
		return []any{9, "rt_b_ext_bytes_f32_dot_batch", "rt_clo_ext_bytes_f32_dot_batch"}
	} else if alEqual(name, "ext-bytes-f32-certify-slab") {
		return []any{5, "rt_b_ext_bytes_f32_certify_slab", "rt_clo_ext_bytes_f32_certify_slab"}
	} else if alEqual(name, "ext-bytes-f32-beam-search") {
		return []any{4, "rt_b_ext_bytes_f32_beam_search", "rt_clo_ext_bytes_f32_beam_search"}
	} else {
		return nil
	}
}

// Builtin table partition (`fx*`): tagged fixnum arithmetic, comparisons, and bitwise ops.
func xaBuiltinInfoFx(name any) any {
	if alEqual(name, "fx+") {
		return []any{2, "rt_b_fx_add", "rt_clo_fx_add"}
	} else if alEqual(name, "fx-") {
		return []any{-1, "rt_b_fx_sub_v", "rt_clo_fx_sub"}
	} else if alEqual(name, "fx*") {
		return []any{2, "rt_b_fx_mul", "rt_clo_fx_mul"}
	} else if alEqual(name, "fx/") {
		return []any{2, "rt_b_fx_div", "rt_clo_fx_div"}
	} else if alEqual(name, "fxmod") {
		return []any{2, "rt_b_fx_mod", "rt_clo_fx_mod"}
	} else if alEqual(name, "fx<") {
		return []any{2, "rt_b_fx_lt", "rt_clo_fx_lt"}
	} else if alEqual(name, "fx>") {
		return []any{2, "rt_b_fx_gt", "rt_clo_fx_gt"}
	} else if alEqual(name, "fx<=") {
		return []any{2, "rt_b_fx_le", "rt_clo_fx_le"}
	} else if alEqual(name, "fx>=") {
		return []any{2, "rt_b_fx_ge", "rt_clo_fx_ge"}
	} else if alEqual(name, "fx=") {
		return []any{2, "rt_b_fx_eq", "rt_clo_fx_eq"}
	} else if alEqual(name, "fxand") {
		return []any{2, "rt_b_fxand", "rt_clo_fxand"}
	} else if alEqual(name, "fxor") {
		return []any{2, "rt_b_fxor", "rt_clo_fxor"}
	} else if alEqual(name, "fxxor") {
		return []any{2, "rt_b_fxxor", "rt_clo_fxxor"}
	} else if alEqual(name, "fxshl") {
		return []any{2, "rt_b_fxshl", "rt_clo_fxshl"}
	} else if alEqual(name, "fxshr") {
		return []any{2, "rt_b_fxshr", "rt_clo_fxshr"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`f64*`): scalar f64 math and unboxed f64-vec SIMD/vector ops.
func xaBuiltinInfoF64(name any) any {
	if alEqual(name, "f64-vec-from-list") {
		return []any{1, "rt_b_f64_vec_from_list", "rt_clo_f64_vec_from_list"}
	} else if alEqual(name, "f64-vec-len") {
		return []any{1, "rt_b_f64_vec_len", "rt_clo_f64_vec_len"}
	} else if alEqual(name, "f64-vec-ref") {
		return []any{2, "rt_b_f64_vec_ref", "rt_clo_f64_vec_ref"}
	} else if alEqual(name, "f64-vec-dot") {
		return []any{2, "rt_b_f64_vec_dot", "rt_clo_f64_vec_dot"}
	} else if alEqual(name, "f64-vec-add") {
		return []any{2, "rt_b_f64_vec_add", "rt_clo_f64_vec_add"}
	} else if alEqual(name, "f64-vec-mul") {
		return []any{2, "rt_b_f64_vec_mul", "rt_clo_f64_vec_mul"}
	} else if alEqual(name, "f64-vec-scale") {
		return []any{2, "rt_b_f64_vec_scale", "rt_clo_f64_vec_scale"}
	} else if alEqual(name, "f64-vec-sum") {
		return []any{1, "rt_b_f64_vec_sum", "rt_clo_f64_vec_sum"}
	} else if alEqual(name, "f64") {
		return []any{1, "rt_b_f64", "rt_clo_f64"}
	} else if alEqual(name, "f64->int") {
		return []any{1, "rt_b_f64_to_int", "rt_clo_f64_to_int"}
	} else if alEqual(name, "f64->str") {
		return []any{1, "rt_b_f64_to_str", "rt_clo_f64_to_str"}
	} else if alEqual(name, "f64p") {
		return []any{1, "rt_b_f64p", "rt_clo_f64p"}
	} else if alEqual(name, "f64+") {
		return []any{2, "rt_b_f64_add", "rt_clo_f64_add"}
	} else if alEqual(name, "f64-") {
		return []any{2, "rt_b_f64_sub", "rt_clo_f64_sub"}
	} else if alEqual(name, "f64*") {
		return []any{2, "rt_b_f64_mul", "rt_clo_f64_mul"}
	} else if alEqual(name, "f64/") {
		return []any{2, "rt_b_f64_div", "rt_clo_f64_div"}
	} else if alEqual(name, "f64sqrt") {
		return []any{1, "rt_b_f64_sqrt", "rt_clo_f64_sqrt"}
	} else if alEqual(name, "f64-floor") {
		return []any{1, "rt_b_f64_floor", "rt_clo_f64_floor"}
	} else if alEqual(name, "f64-ceil") {
		return []any{1, "rt_b_f64_ceil", "rt_clo_f64_ceil"}
	} else if alEqual(name, "f64-trunc") {
		return []any{1, "rt_b_f64_trunc", "rt_clo_f64_trunc"}
	} else if alEqual(name, "f64-fma") {
		return []any{3, "rt_b_f64_fma", "rt_clo_f64_fma"}
	} else if alEqual(name, "f64<") {
		return []any{2, "rt_b_f64_lt", "rt_clo_f64_lt"}
	} else if alEqual(name, "f64>") {
		return []any{2, "rt_b_f64_gt", "rt_clo_f64_gt"}
	} else if alEqual(name, "f64=") {
		return []any{2, "rt_b_f64_eq", "rt_clo_f64_eq"}
	} else if alEqual(name, "f64-vec-axpy") {
		return []any{3, "rt_b_f64_vec_axpy", "rt_clo_f64_vec_axpy"}
	} else if alEqual(name, "f64-vec-set") {
		return []any{3, "rt_b_f64_vec_set", "rt_clo_f64_vec_set"}
	} else if alEqual(name, "f64-vecp") {
		return []any{1, "rt_b_f64_vecp", "rt_clo_f64_vecp"}
	} else if alEqual(name, "f64-vec-filter-sel") {
		return []any{5, "rt_b_f64_vec_filter_sel", "rt_clo_f64_vec_filter_sel"}
	} else if alEqual(name, "f64-vec-scatter-add") {
		return []any{5, "rt_b_f64_vec_scatter_add", "rt_clo_f64_vec_scatter_add"}
	} else if alEqual(name, "f64-vec-mul-add1") {
		return []any{3, "rt_b_f64_vec_mul_add1", "rt_clo_f64_vec_mul_add1"}
	} else if alEqual(name, "f64-vec-scatter-add2") {
		return []any{6, "rt_b_f64_vec_scatter_add2", "rt_clo_f64_vec_scatter_add2"}
	} else if alEqual(name, "f64-vec-dot-sel") {
		return []any{3, "rt_b_f64_vec_dot_sel", "rt_clo_f64_vec_dot_sel"}
	} else if alEqual(name, "f64-vec-mask-filter") {
		return []any{6, "rt_b_f64_vec_mask_filter", "rt_clo_f64_vec_mask_filter"}
	} else if alEqual(name, "f64-vec-mask-dot") {
		return []any{4, "rt_b_f64_vec_mask_dot", "rt_clo_f64_vec_mask_dot"}
	} else if alEqual(name, "f64-beam-reset") {
		return []any{4, "rt_b_f64_beam_reset", "rt_clo_f64_beam_reset"}
	} else if alEqual(name, "f64-beam-merge") {
		return []any{7, "rt_b_f64_beam_merge", "rt_clo_f64_beam_merge"}
	} else if alEqual(name, "f64-beam-pop") {
		return []any{2, "rt_b_f64_beam_pop", "rt_clo_f64_beam_pop"}
	} else if alEqual(name, "f64-beam-sort") {
		return []any{3, "rt_b_f64_beam_sort", "rt_clo_f64_beam_sort"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`f32*`): binary32 arithmetic and unboxed vector operations.
func xaBuiltinInfoF32(name any) any {
	if alEqual(name, "f32-fma") {
		return []any{3, "rt_b_f32_fma", "rt_clo_f32_fma"}
	} else if alEqual(name, "f32-vec-make") {
		return []any{2, "rt_b_f32_vec_make", "rt_clo_f32_vec_make"}
	} else if alEqual(name, "f32-vec-from-list") {
		return []any{1, "rt_b_f32_vec_from_list", "rt_clo_f32_vec_from_list"}
	} else if alEqual(name, "f32-vecp") {
		return []any{1, "rt_b_f32_vecp", "rt_clo_f32_vecp"}
	} else if alEqual(name, "f32-vec-len") {
		return []any{1, "rt_b_f32_vec_len", "rt_clo_f32_vec_len"}
	} else if alEqual(name, "f32-vec-ref") {
		return []any{2, "rt_b_f32_vec_ref", "rt_clo_f32_vec_ref"}
	} else if alEqual(name, "f32-vec-set") {
		return []any{3, "rt_b_f32_vec_set", "rt_clo_f32_vec_set"}
	} else if alEqual(name, "f32-vec-dot") {
		return []any{2, "rt_b_f32_vec_dot", "rt_clo_f32_vec_dot"}
	} else if alEqual(name, "f32-vec-add") {
		return []any{2, "rt_b_f32_vec_add", "rt_clo_f32_vec_add"}
	} else if alEqual(name, "f32-vec-scale") {
		return []any{2, "rt_b_f32_vec_scale", "rt_clo_f32_vec_scale"}
	} else if alEqual(name, "f32-vec-sum") {
		return []any{1, "rt_b_f32_vec_sum", "rt_clo_f32_vec_sum"}
	} else if alEqual(name, "f32-vec-dot-batch") {
		return []any{8, "rt_b_f32_vec_dot_batch", "rt_clo_f32_vec_dot_batch"}
	} else if alEqual(name, "f32-vec-dot-rows") {
		return []any{7, "rt_b_f32_vec_dot_rows", "rt_clo_f32_vec_dot_rows"}
	} else if alEqual(name, "f32-vec-dot-at") {
		return []any{5, "rt_b_f32_vec_dot_at", "rt_clo_f32_vec_dot_at"}
	} else if alEqual(name, "f32-beam-step") {
		return []any{10, "rt_b_f32_beam_step", "rt_clo_f32_beam_step"}
	} else if alEqual(name, "f32-beam-search") {
		return []any{10, "rt_b_f32_beam_search", "rt_clo_f32_beam_search"}
	} else if alEqual(name, "f32-vec-rng-select") {
		return []any{10, "rt_b_f32_vec_rng_select", "rt_clo_f32_vec_rng_select"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`ffi-*`): foreign memory and null-pointer primitives.
func xaBuiltinInfoFfi(name any) any {
	if alEqual(name, "ffi-null-ptr") {
		return []any{0, "rt_ffi_null_ptr", "rt_clo_ffi_null_ptr"}
	} else if alEqual(name, "ffi-ptr-null?") {
		return []any{1, "rt_ffi_ptr_null_p", "rt_clo_ffi_ptr_null_p"}
	} else if alEqual(name, "ffi-ptr-add") {
		return []any{2, "rt_ffi_ptr_add", "rt_clo_ffi_ptr_add"}
	} else if alEqual(name, "ffi-read-bytes") {
		return []any{2, "rt_ffi_read_bytes", "rt_clo_ffi_read_bytes"}
	} else if alEqual(name, "ffi-write-bytes") {
		return []any{3, "rt_ffi_write_bytes", "rt_clo_ffi_write_bytes"}
	} else if alEqual(name, "ffi-read-str") {
		return []any{2, "rt_ffi_read_str", "rt_clo_ffi_read_str"}
	} else if alEqual(name, "ffi-read-cstr") {
		return []any{2, "rt_ffi_read_cstr", "rt_clo_ffi_read_cstr"}
	} else if alEqual(name, "ffi-read-i64") {
		return []any{2, "rt_ffi_read_i64", "rt_clo_ffi_read_i64"}
	} else if alEqual(name, "ffi-read-i64-fx") {
		return []any{2, "rt_ffi_read_i64_fx", "rt_clo_ffi_read_i64_fx"}
	} else if alEqual(name, "ffi-write-i64") {
		return []any{3, "rt_ffi_write_i64", "rt_clo_ffi_write_i64"}
	} else if alEqual(name, "ffi-read-i32") {
		return []any{2, "rt_ffi_read_i32", "rt_clo_ffi_read_i32"}
	} else if alEqual(name, "ffi-read-u32") {
		return []any{2, "rt_ffi_read_u32", "rt_clo_ffi_read_u32"}
	} else if alEqual(name, "ffi-write-i32") {
		return []any{3, "rt_ffi_write_i32", "rt_clo_ffi_write_i32"}
	} else if alEqual(name, "ffi-read-f64") {
		return []any{2, "rt_ffi_read_f64", "rt_clo_ffi_read_f64"}
	} else if alEqual(name, "ffi-write-f64") {
		return []any{3, "rt_ffi_write_f64", "rt_clo_ffi_write_f64"}
	} else if alEqual(name, "ffi-read-f32") {
		return []any{2, "rt_ffi_read_f32", "rt_clo_ffi_read_f32"}
	} else if alEqual(name, "ffi-write-f32") {
		return []any{3, "rt_ffi_write_f32", "rt_clo_ffi_write_f32"}
	} else if alEqual(name, "ffi-read-u32-be") {
		return []any{2, "rt_ffi_read_u32_be", "rt_clo_ffi_read_u32_be"}
	} else if alEqual(name, "ffi-write-u32-be") {
		return []any{3, "rt_ffi_write_u32_be", "rt_clo_ffi_write_u32_be"}
	} else if alEqual(name, "ffi-read-u64-be") {
		return []any{2, "rt_ffi_read_u64_be", "rt_clo_ffi_read_u64_be"}
	} else if alEqual(name, "ffi-write-u64-be") {
		return []any{3, "rt_ffi_write_u64_be", "rt_clo_ffi_write_u64_be"}
	} else if alEqual(name, "ffi-alloc-buf") {
		return []any{1, "rt_ffi_alloc_buf", "rt_clo_ffi_alloc_buf"}
	} else if alEqual(name, "ffi-free-buf") {
		return []any{2, "rt_ffi_free_buf", "rt_clo_ffi_free_buf"}
	} else if alEqual(name, "ffi-state-get") {
		return []any{0, "rt_ffi_state_get", "rt_clo_ffi_state_get"}
	} else if alEqual(name, "ffi-state-set") {
		return []any{1, "rt_ffi_state_set", "rt_clo_ffi_state_set"}
	} else if alEqual(name, "ffi-handle-new") {
		return []any{1, "rt_ffi_handle_new", "rt_clo_ffi_handle_new"}
	} else if alEqual(name, "ffi-handle-get") {
		return []any{1, "rt_ffi_handle_get", "rt_clo_ffi_handle_get"}
	} else if alEqual(name, "ffi-handle-set") {
		return []any{2, "rt_ffi_handle_set", "rt_clo_ffi_handle_set"}
	} else if alEqual(name, "ffi-handle-take") {
		return []any{1, "rt_ffi_handle_take", "rt_clo_ffi_handle_take"}
	} else if alEqual(name, "ffi-handle-put") {
		return []any{2, "rt_ffi_handle_put", "rt_clo_ffi_handle_put"}
	} else if alEqual(name, "ffi-handle-poison") {
		return []any{1, "rt_ffi_handle_poison", "rt_clo_ffi_handle_poison"}
	} else if alEqual(name, "ffi-handle-free") {
		return []any{1, "rt_ffi_handle_free", "rt_clo_ffi_handle_free"}
	} else if alEqual(name, "ffi-handle-valid-p") {
		return []any{1, "rt_ffi_handle_valid_p", "rt_clo_ffi_handle_valid_p"}
	} else if alEqual(name, "ffi-ext-bytes-wrap") {
		return []any{1, "rt_ffi_ext_bytes_wrap", "rt_clo_ffi_ext_bytes_wrap"}
	} else if alEqual(name, "ffi-secret-alloc") {
		return []any{1, "rt_ffi_secret_alloc", "rt_clo_ffi_secret_alloc"}
	} else if alEqual(name, "ffi-zeroize!") {
		return []any{2, "rt_ffi_zeroize", "rt_clo_ffi_zeroize"}
	} else if alEqual(name, "ffi-read-u8") {
		return []any{2, "rt_ffi_read_u8", "rt_clo_ffi_read_u8"}
	} else if alEqual(name, "ffi-write-u8") {
		return []any{3, "rt_ffi_write_u8", "rt_clo_ffi_write_u8"}
	} else if alEqual(name, "ffi-memcpy") {
		return []any{3, "rt_ffi_memcpy", "rt_clo_ffi_memcpy"}
	} else if alEqual(name, "ffi-find-json-special") {
		return []any{3, "rt_ffi_find_json_special", "rt_clo_ffi_find_json_special"}
	} else if alEqual(name, "ffi-skip-json-ws") {
		return []any{3, "rt_ffi_skip_json_ws", "rt_clo_ffi_skip_json_ws"}
	} else if alEqual(name, "ffi-memset") {
		return []any{3, "rt_ffi_memset", "rt_clo_ffi_memset"}
	} else if alEqual(name, "ffi-span-eq") {
		return []any{3, "rt_ffi_span_eq", "rt_clo_ffi_span_eq"}
	} else if alEqual(name, "ffi-copy-at") {
		return []any{5, "rt_ffi_copy_at", "rt_clo_ffi_copy_at"}
	} else if alEqual(name, "ffi-scan-copy-json-str") {
		return []any{6, "rt_ffi_scan_copy_json_str", "rt_clo_ffi_scan_copy_json_str"}
	} else if alEqual(name, "ffi-parse-i64-to") {
		return []any{5, "rt_ffi_parse_i64_to", "rt_clo_ffi_parse_i64_to"}
	} else if alEqual(name, "ffi-parse-f64-to") {
		return []any{5, "rt_ffi_parse_f64_to", "rt_clo_ffi_parse_f64_to"}
	} else if alEqual(name, "ffi-memeq") {
		return []any{5, "rt_ffi_memeq", "rt_clo_ffi_memeq"}
	} else if alEqual(name, "ffi-read-leb128-to") {
		return []any{5, "rt_ffi_read_leb128_to", "rt_clo_ffi_read_leb128_to"}
	} else if alEqual(name, "ffi-read-zigzag-to") {
		return []any{5, "rt_ffi_read_zigzag_to", "rt_clo_ffi_read_zigzag_to"}
	} else if alEqual(name, "ffi-read-zigzag-array") {
		return []any{5, "rt_ffi_read_zigzag_array", "rt_clo_ffi_read_zigzag_array"}
	} else if alEqual(name, "ffi-write-leb128") {
		return []any{4, "rt_ffi_write_leb128", "rt_clo_ffi_write_leb128"}
	} else if alEqual(name, "ffi-write-zigzag") {
		return []any{4, "rt_ffi_write_zigzag", "rt_clo_ffi_write_zigzag"}
	} else if alEqual(name, "ffi-write-i64-dec") {
		return []any{4, "rt_ffi_write_i64_dec", "rt_clo_ffi_write_i64_dec"}
	} else if alEqual(name, "ffi-write-zigzag-from") {
		return []any{5, "rt_ffi_write_zigzag_from", "rt_clo_ffi_write_zigzag_from"}
	} else if alEqual(name, "ffi-write-zigzag-array") {
		return []any{5, "rt_ffi_write_zigzag_array", "rt_clo_ffi_write_zigzag_array"}
	} else if alEqual(name, "ffi-read-f64-vec") {
		return []any{2, "rt_ffi_read_f64_vec", "rt_clo_ffi_read_f64_vec"}
	} else if alEqual(name, "ffi-read-f64-vec-into!") {
		return []any{3, "rt_ffi_read_f64_vec_into", "rt_clo_ffi_read_f64_vec_into"}
	} else if alEqual(name, "ffi-write-f64-vec") {
		return []any{3, "rt_ffi_write_f64_vec", "rt_clo_ffi_write_f64_vec"}
	} else if alEqual(name, "ffi-read-i64-vec") {
		return []any{2, "rt_ffi_read_i64_vec", "rt_clo_ffi_read_i64_vec"}
	} else if alEqual(name, "ffi-write-i64-vec") {
		return []any{3, "rt_ffi_write_i64_vec", "rt_clo_ffi_write_i64_vec"}
	} else if alEqual(name, "ffi-f64-dot-ptr") {
		return []any{3, "rt_ffi_f64_dot_ptr", "rt_clo_ffi_f64_dot_ptr"}
	} else if alEqual(name, "ffi-f64-dot-norm-ptr") {
		return []any{3, "rt_ffi_f64_dot_norm_ptr", "rt_clo_ffi_f64_dot_norm_ptr"}
	} else {
		return nil
	}
}

// Second-char dispatcher for `f*` builtins (`fx*`, `f64*`, `f32*`, `ffi-*`, function/future/format/force).
func xaBuiltinInfoF(name any) any {
	if (alLen(name) < 2) {
		return nil
	} else {
		__xar_case_k := alAt(name, 1)
		switch __xar_case_k {
		case 102:
			return xaBuiltinInfoFfi(name)
		case 120:
			return xaBuiltinInfoFx(name)
		case 54:
			return xaBuiltinInfoF64(name)
		case 51:
			return xaBuiltinInfoF32(name)
		case 49:
			return xaWordBuiltinInfo(name)
		case 117:
			if alEqual(name, "functionp") {
				return []any{1, "rt_b_functionp", "rt_clo_functionp"}
			} else if alEqual(name, "funcall") {
				return []any{-1, "rt_b_funcall", "rt_clo_funcall"}
			} else if alEqual(name, "futurep") {
				return []any{1, "rt_b_futurep", "rt_clo_futurep"}
			} else {
				return nil
			}
		case 100:
			return xaBuiltinInfoFd(name)
		case 105:
			if alEqual(name, "fixnump") {
				return []any{1, "rt_b_fixnump", "rt_clo_fixnump"}
			} else {
				return nil
			}
		case 111:
			if alEqual(name, "format-sexp") {
				return []any{1, "rt_b_format_sexp", "rt_clo_format_sexp"}
			} else if alEqual(name, "format-program") {
				return []any{1, "rt_b_format_program", "rt_clo_format_program"}
			} else if alEqual(name, "force") {
				return []any{1, "rt_b_force", "rt_clo_force"}
			} else {
				return nil
			}
		default:
			return nil
		}
	}
}

// Builtin table partition for `fd-*` file descriptor I/O builtins.
func xaBuiltinInfoFd(name any) any {
	if alEqual(name, "fd-open") {
		return []any{3, "rt_b_fd_open", "rt_clo_fd_open"}
	} else if alEqual(name, "fd-close") {
		return []any{1, "rt_b_fd_close", "rt_clo_fd_close"}
	} else if alEqual(name, "fd-size") {
		return []any{1, "rt_b_fd_size", "rt_clo_fd_size"}
	} else if alEqual(name, "fd-pread") {
		return []any{3, "rt_b_fd_pread", "rt_clo_fd_pread"}
	} else if alEqual(name, "fd-pwrite") {
		return []any{3, "rt_b_fd_pwrite", "rt_clo_fd_pwrite"}
	} else if alEqual(name, "fd-write-append") {
		return []any{2, "rt_b_fd_write_append", "rt_clo_fd_write_append"}
	} else if alEqual(name, "fd-pread-u8") {
		return []any{3, "rt_b_fd_pread_u8", "rt_clo_fd_pread_u8"}
	} else if alEqual(name, "fd-pwrite-u8") {
		return []any{5, "rt_b_fd_pwrite_u8", "rt_clo_fd_pwrite_u8"}
	} else if alEqual(name, "fd-pwrite-u8-slice") {
		return []any{5, "rt_b_fd_pwrite_u8", "rt_clo_fd_pwrite_u8_slice"}
	} else if alEqual(name, "fd-fdatasync") {
		return []any{1, "rt_b_fd_fdatasync", "rt_clo_fd_fdatasync"}
	} else if alEqual(name, "fd-ftruncate") {
		return []any{2, "rt_b_fd_ftruncate", "rt_clo_fd_ftruncate"}
	} else if alEqual(name, "fd-fallocate") {
		return []any{3, "rt_b_fd_fallocate", "rt_clo_fd_fallocate"}
	} else if alEqual(name, "fd-fallocate-keep-size") {
		return []any{3, "rt_b_fd_fallocate_keep_size", "rt_clo_fd_fallocate_keep_size"}
	} else if alEqual(name, "fd-fsync-dir") {
		return []any{1, "rt_b_fd_fsync_dir", "rt_clo_fd_fsync_dir"}
	} else if alEqual(name, "fd-flock") {
		return []any{2, "rt_b_fd_flock", "rt_clo_fd_flock"}
	} else if alEqual(name, "fd-mmap-ro") {
		return []any{3, "rt_b_fd_mmap_ro", "rt_clo_fd_mmap_ro"}
	} else if alEqual(name, "fd-munmap") {
		return []any{1, "rt_b_fd_munmap", "rt_clo_fd_munmap"}
	} else if alEqual(name, "fd-mmap-len") {
		return []any{1, "rt_b_fd_mmap_len", "rt_clo_fd_mmap_len"}
	} else if alEqual(name, "fd-mmap-read-u8") {
		return []any{3, "rt_b_fd_mmap_read_u8", "rt_clo_fd_mmap_read_u8"}
	} else if alEqual(name, "fd-mmap-read-i64") {
		return []any{2, "rt_b_fd_mmap_read_i64", "rt_clo_fd_mmap_read_i64"}
	} else if alEqual(name, "fd-mmap-read-i64-vec") {
		return []any{3, "rt_b_fd_mmap_read_i64_vec", "rt_clo_fd_mmap_read_i64_vec"}
	} else if alEqual(name, "fd-mmap-read-f64-vec") {
		return []any{3, "rt_b_fd_mmap_read_f64_vec", "rt_clo_fd_mmap_read_f64_vec"}
	} else if alEqual(name, "fd-mmap-read-i32-vec") {
		return []any{3, "rt_b_fd_mmap_read_i32_vec", "rt_clo_fd_mmap_read_i32_vec"}
	} else if alEqual(name, "fd-mmap-read-f32-vec") {
		return []any{3, "rt_b_fd_mmap_read_f32_vec", "rt_clo_fd_mmap_read_f32_vec"}
	} else {
		return nil
	}
}

// Builtin table partition (`m*`): HAMT map, actor monitor, mmap, and list member ops.
func xaBuiltinInfoM(name any) any {
	if alEqual(name, "mod") {
		return []any{2, "rt_mod2", "rt_clo_mod"}
	} else if alEqual(name, "member") {
		return []any{2, "rt_b_member", "rt_clo_member"}
	} else if alEqual(name, "make-map") {
		return []any{0, "rt_b_make_map", "rt_clo_make_map"}
	} else if alEqual(name, "map") {
		return []any{-1, "rt_b_map_new", "rt_clo_map"}
	} else if alEqual(name, "make-pid") {
		return []any{2, "rt_b_make_pid", "rt_clo_make_pid"}
	} else if alEqual(name, "map-get") {
		return []any{2, "rt_b_map_get", "rt_clo_map_get"}
	} else if alEqual(name, "map-put") {
		return []any{3, "rt_b_map_put", "rt_clo_map_put"}
	} else if alEqual(name, "map-has") {
		return []any{2, "rt_b_map_has", "rt_clo_map_has"}
	} else if alEqual(name, "map-del") {
		return []any{2, "rt_b_map_del", "rt_clo_map_del"}
	} else if alEqual(name, "map-len") {
		return []any{1, "rt_b_map_len", "rt_clo_map_len"}
	} else if alEqual(name, "mut-bytes-p") {
		return []any{1, "rt_mut_bytes_p", "rt_clo_mut_bytes_p"}
	} else if alEqual(name, "mut-bytes-len") {
		return []any{1, "rt_mut_bytes_len", "rt_clo_mut_bytes_len"}
	} else if alEqual(name, "mut-bytes-u8-at") {
		return []any{2, "rt_mut_bytes_u8_at", "rt_clo_mut_bytes_u8_at"}
	} else if alEqual(name, "mut-bytes-u16-at") {
		return []any{2, "rt_mut_bytes_u16_at", "rt_clo_mut_bytes_u16_at"}
	} else if alEqual(name, "mut-bytes-u32-at") {
		return []any{2, "rt_mut_bytes_u32_at", "rt_clo_mut_bytes_u32_at"}
	} else if alEqual(name, "mut-bytes-i64-at") {
		return []any{2, "rt_mut_bytes_i64_at", "rt_clo_mut_bytes_i64_at"}
	} else if alEqual(name, "mut-bytes-set-u8!") {
		return []any{3, "rt_mut_bytes_set_u8", "rt_clo_mut_bytes_set_u8"}
	} else if alEqual(name, "mut-bytes-set-u16!") {
		return []any{3, "rt_mut_bytes_set_u16", "rt_clo_mut_bytes_set_u16"}
	} else if alEqual(name, "mut-bytes-set-u32!") {
		return []any{3, "rt_mut_bytes_set_u32", "rt_clo_mut_bytes_set_u32"}
	} else if alEqual(name, "mut-bytes-set-i64!") {
		return []any{3, "rt_mut_bytes_set_i64", "rt_clo_mut_bytes_set_i64"}
	} else if alEqual(name, "mut-bytes-fill!") {
		return []any{4, "rt_mut_bytes_fill", "rt_clo_mut_bytes_fill"}
	} else if alEqual(name, "mut-bytes-copy-from!") {
		return []any{5, "rt_mut_bytes_copy_from", "rt_clo_mut_bytes_copy_from"}
	} else if alEqual(name, "mut-bytes-swizzle4!") {
		return []any{6, "rt_mut_bytes_swizzle4", "rt_clo_mut_bytes_swizzle4"}
	} else if alEqual(name, "mut-bytes-color-conv!") {
		return []any{9, "rt_mut_bytes_color_conv", "rt_clo_mut_bytes_color_conv"}
	} else if alEqual(name, "mut-bytes-png-unfilter-row!") {
		return []any{9, "rt_mut_bytes_png_unfilter", "rt_clo_mut_bytes_png_unfilter"}
	} else if alEqual(name, "mut-bytes-yuv420-to-rgba!") {
		return []any{9, "rt_mut_bytes_yuv420_to_rgba", "rt_clo_mut_bytes_yuv420_to_rgba"}
	} else if alEqual(name, "map-keys") {
		return []any{1, "rt_b_map_keys", "rt_clo_map_keys"}
	} else if alEqual(name, "mapp") {
		return []any{1, "rt_b_mapp", "rt_clo_mapp"}
	} else if alEqual(name, "map-from-pairs") {
		return []any{1, "rt_b_map_from_pairs", "rt_clo_map_from_pairs"}
	} else if alEqual(name, "map-merge") {
		return []any{2, "rt_b_map_merge", "rt_clo_map_merge"}
	} else if alEqual(name, "map-fold") {
		return []any{3, "rt_b_map_fold", "rt_clo_map_fold"}
	} else if alEqual(name, "monitor") {
		return []any{1, "rt_b_monitor", "rt_clo_monitor"}
	} else if alEqual(name, "mmap-file") {
		return []any{1, "rt_b_mmap_file", "rt_clo_mmap_file"}
	} else {
		return nil
	}
}

// Builtin table partition (`n*`): null/not/number predicates, nth, and distributed node ops.
func xaBuiltinInfoN(name any) any {
	if alEqual(name, "null") {
		return []any{1, "rt_b_null", "rt_clo_null"}
	} else if alEqual(name, "not") {
		return []any{1, "rt_b_not", "rt_clo_not"}
	} else if alEqual(name, "numberp") {
		return []any{1, "rt_b_numberp", "rt_clo_numberp"}
	} else if alEqual(name, "nth") {
		return []any{2, "rt_b_nth", "rt_clo_nth"}
	} else if alEqual(name, "number-to-string") {
		return []any{1, "rt_b_number_to_string", "rt_clo_number_to_string"}
	} else if alEqual(name, "node-listen") {
		return []any{2, "rt_b_node_listen", "rt_clo_node_listen"}
	} else if alEqual(name, "node-connect") {
		return []any{3, "rt_b_node_connect", "rt_clo_node_connect"}
	} else {
		return nil
	}
}

// Builtin table partition (`p*`): pair/pid predicates, I/O print, parallel map/fold, and Lisp parser.
func xaBuiltinInfoP(name any) any {
	if alEqual(name, "put") {
		return []any{3, "rt_b_put", "rt_clo_put"}
	} else if alEqual(name, "pairp") {
		return []any{1, "rt_b_pairp", "rt_clo_pairp"}
	} else if alEqual(name, "print") {
		return []any{-1, "rt_b_print", "rt_clo_print"}
	} else if alEqual(name, "print-err") {
		return []any{-1, "rt_b_print_err", "rt_clo_print_err"}
	} else if alEqual(name, "pidp") {
		return []any{1, "rt_b_pidp", "rt_clo_pidp"}
	} else if alEqual(name, "pmap") {
		return []any{2, "rt_b_pmap", "rt_clo_pmap"}
	} else if alEqual(name, "pmap-vec") {
		return []any{2, "rt_b_pmap_vec", "rt_clo_pmap_vec"}
	} else if alEqual(name, "pfold") {
		return []any{4, "rt_b_pfold", "rt_clo_pfold"}
	} else if alEqual(name, "parse-lisp") {
		return []any{1, "rt_b_parse_lisp", "rt_clo_parse_lisp"}
	} else if alEqual(name, "proc-spawn") {
		return []any{1, "rt_b_proc_spawn", "rt_clo_proc_spawn"}
	} else if alEqual(name, "proc-write") {
		return []any{2, "rt_b_proc_write", "rt_clo_proc_write"}
	} else if alEqual(name, "proc-read-line") {
		return []any{1, "rt_b_proc_read_line", "rt_clo_proc_read_line"}
	} else if alEqual(name, "proc-wait") {
		return []any{1, "rt_b_proc_wait", "rt_clo_proc_wait"}
	} else {
		return nil
	}
}

// Builtin table partition (`r*`): list reverse, file/stdin reads, and actor mailbox recv.
func xaBuiltinInfoR(name any) any {
	if alEqual(name, "reverse") {
		return []any{1, "rt_b_reverse", "rt_clo_reverse"}
	} else if alEqual(name, "read-file") {
		return []any{1, "rt_b_read_file", "rt_clo_read_file"}
	} else if alEqual(name, "read-line") {
		return []any{0, "rt_b_read_line", "rt_clo_read_line"}
	} else if alEqual(name, "recv") {
		return []any{0, "rt_b_recv", "rt_clo_recv"}
	} else if alEqual(name, "recv-timeout") {
		return []any{1, "rt_b_recv_timeout", "rt_clo_recv_timeout"}
	} else {
		return nil
	}
}

// Builtin table partition (`st*`): string inspection, search, join, and conversion primitives.
func xaBuiltinInfoSt(name any) any {
	if alEqual(name, "strbuf-new") {
		return []any{1, "rt_b_strbuf_new", "rt_clo_strbuf_new"}
	} else if alEqual(name, "strbufp") {
		return []any{1, "rt_b_strbufp", "rt_clo_strbufp"}
	} else if alEqual(name, "strbuf-len") {
		return []any{1, "rt_b_strbuf_len", "rt_clo_strbuf_len"}
	} else if alEqual(name, "strbuf-push-byte!") {
		return []any{2, "rt_b_strbuf_push_byte", "rt_clo_strbuf_push_byte"}
	} else if alEqual(name, "strbuf-push-str!") {
		return []any{2, "rt_b_strbuf_push_str", "rt_clo_strbuf_push_str"}
	} else if alEqual(name, "strbuf-push-slice!") {
		return []any{4, "rt_b_strbuf_push_slice", "rt_clo_strbuf_push_slice"}
	} else if alEqual(name, "strbuf-push-backref!") {
		return []any{3, "rt_b_strbuf_push_backref", "rt_clo_strbuf_push_backref"}
	} else if alEqual(name, "strbuf-push-i64!") {
		return []any{2, "rt_b_strbuf_push_i64", "rt_clo_strbuf_push_i64"}
	} else if alEqual(name, "strbuf-to-str") {
		return []any{1, "rt_b_strbuf_to_str", "rt_clo_strbuf_to_str"}
	} else if alEqual(name, "strbuf-clear!") {
		return []any{1, "rt_b_strbuf_clear", "rt_clo_strbuf_clear"}
	} else if alEqual(name, "str") {
		return []any{1, "rt_b_str", "rt_clo_str"}
	} else if alEqual(name, "stringp") {
		return []any{1, "rt_b_stringp", "rt_clo_stringp"}
	} else if alEqual(name, "string-length") {
		return []any{1, "rt_b_string_length", "rt_clo_string_length"}
	} else if alEqual(name, "string-ref") {
		return []any{2, "rt_b_string_ref", "rt_clo_string_ref"}
	} else if alEqual(name, "string-append") {
		return []any{-1, "rt_b_string_append", "rt_clo_string_append"}
	} else if alEqual(name, "string-downcase") {
		return []any{1, "rt_b_string_downcase", "rt_clo_string_downcase"}
	} else if alEqual(name, "string-to-symbol") {
		return []any{1, "rt_b_string_to_symbol", "rt_clo_string_to_symbol"}
	} else if alEqual(name, "string-to-number") {
		return []any{1, "rt_b_string_to_number", "rt_clo_string_to_number"}
	} else if alEqual(name, "string-eq-at") {
		return []any{3, "rt_b_string_eq_at", "rt_clo_string_eq_at"}
	} else if alEqual(name, "string-find") {
		return []any{3, "rt_b_string_find", "rt_clo_string_find"}
	} else if alEqual(name, "string-join") {
		return []any{2, "rt_b_string_join", "rt_clo_string_join"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`sy*`): symbol conversions and Linux filesystem/process syscalls.
func xaBuiltinInfoSy(name any) any {
	if alEqual(name, "sym") {
		return []any{1, "rt_b_sym", "rt_clo_sym"}
	} else if alEqual(name, "symbolp") {
		return []any{1, "rt_b_symbolp", "rt_clo_symbolp"}
	} else if alEqual(name, "symbol-to-string") {
		return []any{1, "rt_b_symbol_to_string", "rt_clo_symbol_to_string"}
	} else if alEqual(name, "sys-argv") {
		return []any{0, "rt_b_sys_argv", "rt_clo_sys_argv"}
	} else if alEqual(name, "sys-stat") {
		return []any{1, "rt_b_sys_stat", "rt_clo_sys_stat"}
	} else if alEqual(name, "sys-random-bytes") {
		return []any{1, "rt_b_sys_random_bytes", "rt_clo_sys_random_bytes"}
	} else if alEqual(name, "sys-lstat") {
		return []any{1, "rt_b_sys_lstat", "rt_clo_sys_lstat"}
	} else if alEqual(name, "sys-readlink") {
		return []any{1, "rt_b_sys_readlink", "rt_clo_sys_readlink"}
	} else if alEqual(name, "sys-getcwd") {
		return []any{0, "rt_b_sys_getcwd", "rt_clo_sys_getcwd"}
	} else if alEqual(name, "sys-mkdir") {
		return []any{1, "rt_b_sys_mkdir", "rt_clo_sys_mkdir"}
	} else if alEqual(name, "sys-rename") {
		return []any{2, "rt_b_sys_rename", "rt_clo_sys_rename"}
	} else if alEqual(name, "sys-unlink") {
		return []any{1, "rt_b_sys_unlink", "rt_clo_sys_unlink"}
	} else if alEqual(name, "sys-time-ns") {
		return []any{0, "rt_b_sys_time_ns", "rt_clo_sys_time_ns"}
	} else if alEqual(name, "sys-wall-seconds") {
		return []any{0, "rt_b_sys_wall_seconds", "rt_clo_sys_wall_seconds"}
	} else if alEqual(name, "sys-readdir") {
		return []any{1, "rt_b_sys_readdir", "rt_clo_sys_readdir"}
	} else if alEqual(name, "sys-exec") {
		return []any{2, "rt_b_sys_exec", "rt_clo_sys_exec"}
	} else if alEqual(name, "sys-fd-read-ptr") {
		return []any{3, "rt_b_sys_fd_read_ptr", "rt_clo_sys_fd_read_ptr"}
	} else if alEqual(name, "sys-fd-read-exact-ptr") {
		return []any{3, "rt_b_sys_fd_read_exact_ptr", "rt_clo_sys_fd_read_exact_ptr"}
	} else if alEqual(name, "sys-fd-write-ptr") {
		return []any{3, "rt_b_sys_fd_write_ptr", "rt_clo_sys_fd_write_ptr"}
	} else if alEqual(name, "sys-fd-read-bytes") {
		return []any{2, "rt_b_sys_fd_read_bytes", "rt_clo_sys_fd_read_bytes"}
	} else if alEqual(name, "sys-fd-write-bytes") {
		return []any{4, "rt_b_sys_fd_write_bytes", "rt_clo_sys_fd_write_bytes"}
	} else {
		return nil
	}
}

// Builtin table partition (`sl*`): zero-copy string slice primitives.
func xaBuiltinInfoSl(name any) any {
	if alEqual(name, "slice") {
		return []any{3, "rt_b_slice", "rt_clo_slice"}
	} else if alEqual(name, "slicep") {
		return []any{1, "rt_b_slicep", "rt_clo_slicep"}
	} else if alEqual(name, "slice-len") {
		return []any{1, "rt_b_slice_len", "rt_clo_slice_len"}
	} else if alEqual(name, "slice-ref") {
		return []any{2, "rt_b_slice_ref", "rt_clo_slice_ref"}
	} else if alEqual(name, "slice-to-string") {
		return []any{1, "rt_b_slice_to_string", "rt_clo_slice_to_string"}
	} else if alEqual(name, "slice-to-symbol") {
		return []any{1, "rt_b_slice_to_symbol", "rt_clo_slice_to_symbol"}
	} else if alEqual(name, "slice-eq") {
		return []any{2, "rt_b_slice_eq", "rt_clo_slice_eq"}
	} else {
		return nil
	}
}

// Second-char dispatcher for `s*` builtins (`st*`, `sy*`, `sl*`, `sha256`, `shm-ring-*`, `sub`, `spawn`, `self`, `send`).
func xaBuiltinInfoS(name any) any {
	if (alLen(name) < 2) {
		return nil
	} else {
		__xar_case_k := alAt(name, 1)
		switch __xar_case_k {
		case 116:
			return xaBuiltinInfoSt(name)
		case 104:
			if alEqual(name, "sha256") {
				return []any{1, "rt_b_sha256", "rt_clo_sha256"}
			} else if alEqual(name, "shm-ring-attach") {
				return []any{1, "rt_b_shm_ring_attach", "rt_clo_shm_ring_attach"}
			} else if alEqual(name, "shm-ring-call") {
				return []any{3, "rt_b_shm_ring_call", "rt_clo_shm_ring_call"}
			} else if alEqual(name, "shm-ring-close") {
				return []any{1, "rt_b_shm_ring_close", "rt_clo_shm_ring_close"}
			} else {
				return nil
			}
		case 121:
			return xaBuiltinInfoSy(name)
		case 108:
			return xaBuiltinInfoSl(name)
		case 117:
			if (alEqual(name, "substring") || alEqual(name, "sub")) {
				return []any{3, "rt_b_substring", "rt_clo_substring"}
			} else {
				return nil
			}
		case 112:
			if alEqual(name, "spawn") {
				return []any{2, "rt_b_spawn", "rt_clo_spawn"}
			} else {
				return nil
			}
		case 101:
			if alEqual(name, "self") {
				return []any{0, "rt_b_self", "rt_clo_self"}
			} else if alEqual(name, "send") {
				return []any{2, "rt_b_send", "rt_clo_send"}
			} else {
				return xaWordBuiltinInfo(name)
			}
		default:
			return nil
		}
	}
}

// Builtin table partition (`v*`): boxed polymorphic vector primitives and family-polymorphic vector ops.
func xaBuiltinInfoV(name any) any {
	if alEqual(name, "vec") {
		return []any{-1, "rt_b_vec", "rt_clo_vec"}
	} else if alEqual(name, "vec-ref") {
		return []any{2, "rt_b_vec_ref", "rt_clo_vec_ref"}
	} else if alEqual(name, "vec-set") {
		return []any{3, "rt_b_vec_set", "rt_clo_vec_set"}
	} else if alEqual(name, "vec-len") {
		return []any{1, "rt_b_vec_len", "rt_clo_vec_len"}
	} else if alEqual(name, "vecp") {
		return []any{1, "rt_b_vecp", "rt_clo_vecp"}
	} else if alEqual(name, "vec-append") {
		return []any{2, "rt_b_vecx_append", "rt_clo_vecx_append"}
	} else if alEqual(name, "vec-push") {
		return []any{2, "rt_b_vecx_push", "rt_clo_vecx_push"}
	} else if alEqual(name, "vec-sub") {
		return []any{3, "rt_b_vecx_sub", "rt_clo_vecx_sub"}
	} else if alEqual(name, "vec-take") {
		return []any{2, "rt_b_vecx_take", "rt_clo_vecx_take"}
	} else if alEqual(name, "vec-drop") {
		return []any{2, "rt_b_vecx_drop", "rt_clo_vecx_drop"}
	} else if alEqual(name, "vec-tail") {
		return []any{1, "rt_b_vecx_tail", "rt_clo_vecx_tail"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`i32*`): unboxed i32-vec constructors, element ops, and reductions.
func xaBuiltinInfoI32(name any) any {
	if alEqual(name, "i32-vec-make") {
		return []any{2, "rt_b_i32_vec_make", "rt_clo_i32_vec_make"}
	} else if alEqual(name, "i32-vec-from-list") {
		return []any{1, "rt_b_i32_vec_from_list", "rt_clo_i32_vec_from_list"}
	} else if alEqual(name, "i32-vecp") {
		return []any{1, "rt_b_i32_vecp", "rt_clo_i32_vecp"}
	} else if alEqual(name, "i32-vec-len") {
		return []any{1, "rt_b_i32_vec_len", "rt_clo_i32_vec_len"}
	} else if alEqual(name, "i32-vec-ref") {
		return []any{2, "rt_b_i32_vec_ref", "rt_clo_i32_vec_ref"}
	} else if alEqual(name, "i32-vec-set") {
		return []any{3, "rt_b_i32_vec_set", "rt_clo_i32_vec_set"}
	} else if alEqual(name, "i32-vec-add") {
		return []any{2, "rt_b_i32_vec_add", "rt_clo_i32_vec_add"}
	} else if alEqual(name, "i32-vec-dot") {
		return []any{2, "rt_b_i32_vec_dot", "rt_clo_i32_vec_dot"}
	} else if alEqual(name, "i32-vec-sum") {
		return []any{1, "rt_b_i32_vec_sum", "rt_clo_i32_vec_sum"}
	} else if alEqual(name, "i32-vec-filter-range") {
		return []any{5, "rt_b_i32_vec_filter_range", "rt_clo_i32_vec_filter_range"}
	} else if alEqual(name, "i32-vec-hist") {
		return []any{4, "rt_b_i32_vec_hist", "rt_clo_i32_vec_hist"}
	} else if alEqual(name, "i32-vec-pack-cond") {
		return []any{7, "rt_b_i32_vec_pack_cond", "rt_clo_i32_vec_pack_cond"}
	} else if alEqual(name, "i32-vec-filter-sel") {
		return []any{4, "rt_b_i32_vec_filter_sel", "rt_clo_i32_vec_filter_sel"}
	} else if alEqual(name, "i32-vec-mask-range") {
		return []any{5, "rt_b_i32_vec_mask_range", "rt_clo_i32_vec_mask_range"}
	} else if alEqual(name, "i32-vec-argon2-fill-block") {
		return []any{7, "rt_b_i32_vec_argon2_fill_block", "rt_clo_i32_vec_argon2_fill_block"}
	} else if alEqual(name, "i32-vec-vp8l-xform") {
		return []any{6, "rt_b_i32_vec_vp8l_xform", "rt_clo_i32_vec_vp8l_xform"}
	} else if alEqual(name, "i32-vec-jpeg-idct8x8") {
		return []any{5, "rt_b_i32_vec_jpeg_idct8x8", "rt_clo_i32_vec_jpeg_idct8x8"}
	} else {
		return nil
	}
}

// Builtin table partition (`i*`): `int` conversion, the exact-integer predicate, unboxed `i64-vec*`, and fallback to `i32-vec*`.
func xaBuiltinInfoI(name any) any {
	if alEqual(name, "int") {
		return []any{1, "rt_b_int", "rt_clo_int"}
	} else if alEqual(name, "integerp") {
		return []any{1, "rt_b_numberp", "rt_clo_numberp"}
	} else if alEqual(name, "i64-vec-make") {
		return []any{2, "rt_b_i64_vec_make", "rt_clo_i64_vec_make"}
	} else if alEqual(name, "i64-vec-from-list") {
		return []any{1, "rt_b_i64_vec_from_list", "rt_clo_i64_vec_from_list"}
	} else if alEqual(name, "i64-vec-len") {
		return []any{1, "rt_b_i64_vec_len", "rt_clo_i64_vec_len"}
	} else if alEqual(name, "i64-vec-ref") {
		return []any{2, "rt_b_i64_vec_ref", "rt_clo_i64_vec_ref"}
	} else if alEqual(name, "i64-vec-set") {
		return []any{3, "rt_b_i64_vec_set", "rt_clo_i64_vec_set"}
	} else if alEqual(name, "i64-vec-sum") {
		return []any{1, "rt_b_i64_vec_sum", "rt_clo_i64_vec_sum"}
	} else if alEqual(name, "i64-vecp") {
		return []any{1, "rt_b_i64_vecp", "rt_clo_i64_vecp"}
	} else if alEqual(name, "i64-vec-radix-part8") {
		return []any{4, "rt_b_i64_vec_radix_part8", "rt_clo_i64_vec_radix_part8"}
	} else if alEqual(name, "i64-vec-count-distinct-sel") {
		return []any{2, "rt_b_i64_vec_count_distinct_sel", "rt_clo_i64_vec_count_distinct_sel"}
	} else if alEqual(name, "i64-vec-hash-sum") {
		return []any{4, "rt_b_i64_vec_hash_sum", "rt_clo_i64_vec_hash_sum"}
	} else if alEqual(name, "i64-vec-ntt") {
		return []any{4, "rt_b_i64_vec_ntt", "rt_clo_i64_vec_ntt"}
	} else if alEqual(name, "i64-vec-pqmul") {
		return []any{4, "rt_b_i64_vec_pqmul", "rt_clo_i64_vec_pqmul"}
	} else if alEqual(name, "i64-vec-ecc") {
		return []any{4, "rt_b_i64_vec_ecc", "rt_clo_i64_vec_ecc"}
	} else if alEqual(name, "i64-vec-jpeg-fdct8x8") {
		return []any{7, "rt_b_i64_vec_jpeg_fdct8x8", "rt_clo_i64_vec_jpeg_fdct8x8"}
	} else if alEqual(name, "i64-popcnt") {
		return []any{1, "rt_b_i64_popcnt", "rt_clo_i64_popcnt"}
	} else if alEqual(name, "i64-ctz") {
		return []any{1, "rt_b_i64_ctz", "rt_clo_i64_ctz"}
	} else if alEqual(name, "i64-clz") {
		return []any{1, "rt_b_i64_clz", "rt_clo_i64_clz"}
	} else {
		return xaBuiltinInfoI32(name)
	}
}

// Builtin table partition (`u8*`): unboxed byte-vector (`u8-vec`) constructors, indexing, byte and 2D rectangle
// copies, find, sum, and the compact-code row scans.
func xaBuiltinInfoU8(name any) any {
	if alEqual(name, "u8-vec-make") {
		return []any{2, "rt_b_u8_vec_make", "rt_clo_u8_vec_make"}
	} else if alEqual(name, "u8-vec-from-list") {
		return []any{1, "rt_b_u8_vec_from_list", "rt_clo_u8_vec_from_list"}
	} else if alEqual(name, "u8-vecp") {
		return []any{1, "rt_b_u8_vecp", "rt_clo_u8_vecp"}
	} else if alEqual(name, "u8-vec-len") {
		return []any{1, "rt_b_u8_vec_len", "rt_clo_u8_vec_len"}
	} else if alEqual(name, "u8-vec-ref") {
		return []any{2, "rt_b_u8_vec_ref", "rt_clo_u8_vec_ref"}
	} else if alEqual(name, "u8-vec-set") {
		return []any{3, "rt_b_u8_vec_set", "rt_clo_u8_vec_set"}
	} else if alEqual(name, "u8-vec-copy-str") {
		return []any{3, "rt_b_u8_vec_copy_str", "rt_clo_u8_vec_copy_str"}
	} else if alEqual(name, "u8-vec-copy-str-2d") {
		return []any{5, "rt_b_u8_vec_copy_str_2d", "rt_clo_u8_vec_copy_str_2d"}
	} else if alEqual(name, "u8-vec-blit-2d") {
		return []any{8, "rt_b_u8_vec_blit_2d", "rt_clo_u8_vec_blit_2d"}
	} else if alEqual(name, "u8-vec-u16-at") {
		return []any{2, "rt_b_u8_vec_u16_at", "rt_clo_u8_vec_u16_at"}
	} else if alEqual(name, "u8-vec-u32-at") {
		return []any{2, "rt_b_u8_vec_u32_at", "rt_clo_u8_vec_u32_at"}
	} else if alEqual(name, "u8-vec-u56-at") {
		return []any{2, "rt_b_u8_vec_u56_at", "rt_clo_u8_vec_u56_at"}
	} else if alEqual(name, "u8-vec-set-u16") {
		return []any{3, "rt_b_u8_vec_set_u16", "rt_clo_u8_vec_set_u16"}
	} else if alEqual(name, "u8-vec-set-u32") {
		return []any{3, "rt_b_u8_vec_set_u32", "rt_clo_u8_vec_set_u32"}
	} else if alEqual(name, "u8-vec-set-u56") {
		return []any{3, "rt_b_u8_vec_set_u56", "rt_clo_u8_vec_set_u56"}
	} else if alEqual(name, "u8-vec-copy") {
		return []any{5, "rt_b_u8_vec_copy", "rt_clo_u8_vec_copy"}
	} else if alEqual(name, "u8-vec-fill") {
		return []any{4, "rt_b_u8_vec_fill", "rt_clo_u8_vec_fill"}
	} else if alEqual(name, "u8-vec-eq-range") {
		return []any{5, "rt_b_u8_vec_eq_range", "rt_clo_u8_vec_eq_range"}
	} else if alEqual(name, "u8-vec-byte-op") {
		return []any{8, "rt_b_u8_vec_byte_op", "rt_clo_u8_vec_byte_op"}
	} else if alEqual(name, "u8-vec-lut256") {
		return []any{6, "rt_b_u8_vec_lut256", "rt_clo_u8_vec_lut256"}
	} else if alEqual(name, "u8-vec-swizzle4") {
		return []any{6, "rt_b_u8_vec_swizzle4", "rt_clo_u8_vec_swizzle4"}
	} else if alEqual(name, "u8-vec-deinterleave") {
		return []any{7, "rt_b_u8_vec_deinterleave", "rt_clo_u8_vec_deinterleave"}
	} else if alEqual(name, "u8-vec-interleave") {
		return []any{7, "rt_b_u8_vec_interleave", "rt_clo_u8_vec_interleave"}
	} else if alEqual(name, "u8-vec-macc-u8") {
		return []any{8, "rt_b_u8_vec_macc_u8", "rt_clo_u8_vec_macc_u8"}
	} else if alEqual(name, "u8-vec-resample-h") {
		return []any{8, "rt_b_u8_vec_resample_h", "rt_clo_u8_vec_resample_h"}
	} else if alEqual(name, "u8-vec-resample-v16") {
		return []any{8, "rt_b_u8_vec_resample_v16", "rt_clo_u8_vec_resample_v16"}
	} else if alEqual(name, "u8-vec-png-unfilter-row") {
		return []any{9, "rt_b_u8_vec_png_unfilter_row", "rt_clo_u8_vec_png_unfilter_row"}
	} else if alEqual(name, "u8-vec-vp8-lpf") {
		return []any{6, "rt_b_u8_vec_vp8_lpf", "rt_clo_u8_vec_vp8_lpf"}
	} else if alEqual(name, "u8-vec-find") {
		return []any{3, "rt_b_u8_vec_find", "rt_clo_u8_vec_find"}
	} else if alEqual(name, "u8-vec-sum") {
		return []any{1, "rt_b_u8_vec_sum", "rt_clo_u8_vec_sum"}
	} else if alEqual(name, "u8-vec-hamming-rows") {
		return []any{6, "rt_b_u8_vec_hamming_rows", "rt_clo_u8_vec_hamming_rows"}
	} else if alEqual(name, "u8-vec-adc-rows") {
		return []any{6, "rt_b_u8_vec_adc_rows", "rt_clo_u8_vec_adc_rows"}
	} else {
		return xaWordBuiltinInfo(name)
	}
}

// Builtin table partition (`u*`): Unix-domain socket I/O primitives with fallback to `u8-vec*`.
func xaBuiltinInfoU(name any) any {
	if alEqual(name, "unix-listen") {
		return []any{1, "rt_b_unix_listen", "rt_clo_unix_listen"}
	} else if alEqual(name, "unix-accept") {
		return []any{1, "rt_b_unix_accept", "rt_clo_unix_accept"}
	} else if alEqual(name, "unix-connect") {
		return []any{1, "rt_b_unix_connect", "rt_clo_unix_connect"}
	} else if alEqual(name, "unix-read-line") {
		return []any{1, "rt_b_unix_read_line", "rt_clo_unix_read_line"}
	} else if alEqual(name, "unix-read-line-bounded") {
		return []any{3, "rt_b_unix_read_line_bounded", "rt_clo_unix_read_line_bounded"}
	} else if alEqual(name, "unix-write") {
		return []any{2, "rt_b_unix_write", "rt_clo_unix_write"}
	} else if alEqual(name, "unix-write-bounded") {
		return []any{3, "rt_b_unix_write_bounded", "rt_clo_unix_write_bounded"}
	} else if alEqual(name, "unix-close") {
		return []any{1, "rt_b_unix_close", "rt_clo_unix_close"}
	} else if alEqual(name, "uring-probe") {
		return []any{0, "rt_b_uring_probe", "rt_clo_uring_probe"}
	} else if alEqual(name, "uring-batch-pwrite-sync") {
		return []any{4, "rt_b_uring_batch_pwrite_sync", "rt_clo_uring_batch_pwrite_sync"}
	} else if alEqual(name, "uring-batch-pread-u8") {
		return []any{3, "rt_b_uring_batch_pread_u8", "rt_clo_uring_batch_pread_u8"}
	} else if alEqual(name, "uring-open") {
		return []any{1, "rt_b_uring_open", "rt_clo_uring_open"}
	} else if alEqual(name, "uring-close") {
		return []any{1, "rt_b_uring_close", "rt_clo_uring_close"}
	} else if alEqual(name, "uring-ring-pwrite-sync") {
		return []any{5, "rt_b_uring_ring_pwrite_sync", "rt_clo_uring_ring_pwrite_sync"}
	} else if alEqual(name, "uring-ring-pread-u8") {
		return []any{4, "rt_b_uring_ring_pread_u8", "rt_clo_uring_ring_pread_u8"}
	} else {
		return xaBuiltinInfoU8(name)
	}
}

// Builtin table partition (`__*`): internal compiler runtime hooks for `recv-match`, `par-let`, and `future`.
func xaBuiltinInfoUnder(name any) any {
	if alEqual(name, "__xa_recv_stash_take") {
		return []any{0, "rt_b_recv_stash_take", "rt_clo_recv_stash_take"}
	} else if alEqual(name, "__xa_recv_stash_put") {
		return []any{1, "rt_b_recv_stash_put", "rt_clo_recv_stash_put"}
	} else if alEqual(name, "__xa_recv_deadline") {
		return []any{1, "rt_b_recv_deadline", "rt_clo_recv_deadline"}
	} else if alEqual(name, "__xa_recv_mbox_raw") {
		return []any{1, "rt_b_recv_mbox_raw", "rt_clo_recv_mbox_raw"}
	} else if alEqual(name, "__xa_par_run") {
		return []any{1, "rt_b_par_run", "rt_clo_par_run"}
	} else if alEqual(name, "__xa_par_vec") {
		return []any{-1, "rt_b_vec", "rt_clo_vec"}
	} else if alEqual(name, "__xa_par_ref") {
		return []any{2, "rt_b_vec_ref", "rt_clo_vec_ref"}
	} else if alEqual(name, "__xa_future") {
		return []any{1, "rt_b_future", "rt_clo_future"}
	} else {
		return nil
	}
}

// First-character indexed lookup for the 142+ runtime builtins returning `(arity direct-label closure-label)` or nil.
func xaBuiltinInfo(name any) any {
	if (alLen(name) == 0) {
		return nil
	} else {
		__xar_case_k := alAt(name, 0)
		switch __xar_case_k {
		case 42:
			if alEqual(name, "*") {
				return []any{-1, "rt_b_mul", "rt_clo_mul"}
			} else {
				return nil
			}
		case 43:
			if alEqual(name, "+") {
				return []any{-1, "rt_b_add", "rt_clo_add"}
			} else {
				return nil
			}
		case 45:
			if alEqual(name, "-") {
				return []any{-1, "rt_b_sub", "rt_clo_sub"}
			} else {
				return nil
			}
		case 47:
			if alEqual(name, "/") {
				return []any{2, "rt_div2", "rt_clo_div"}
			} else {
				return nil
			}
		case 60:
			if alEqual(name, "<") {
				return []any{2, "rt_b_lt", "rt_clo_lt"}
			} else if alEqual(name, "<=") {
				return []any{2, "rt_b_le", "rt_clo_le"}
			} else {
				return nil
			}
		case 61:
			if alEqual(name, "=") {
				return []any{2, "rt_b_num_eq", "rt_clo_num_eq"}
			} else {
				return nil
			}
		case 62:
			if alEqual(name, ">") {
				return []any{2, "rt_b_gt", "rt_clo_gt"}
			} else if alEqual(name, ">=") {
				return []any{2, "rt_b_ge", "rt_clo_ge"}
			} else {
				return nil
			}
		case 95:
			return xaBuiltinInfoUnder(name)
		case 97:
			return xaBuiltinInfoA(name)
		case 98:
			return xaBuiltinInfoB(name)
		case 99:
			return xaBuiltinInfoC(name)
		case 100:
			if alEqual(name, "del") {
				return []any{2, "rt_b_map_del", "rt_clo_map_del"}
			} else {
				return nil
			}
		case 101:
			return xaBuiltinInfoE(name)
		case 102:
			return xaBuiltinInfoF(name)
		case 103:
			if alEqual(name, "get") {
				return []any{2, "rt_b_map_get", "rt_clo_map_get"}
			} else {
				return nil
			}
		case 105:
			return xaBuiltinInfoI(name)
		case 104:
			if alEqual(name, "has") {
				return []any{2, "rt_b_map_has", "rt_clo_map_has"}
			} else if alEqual(name, "hmac-sha256") {
				return []any{2, "rt_b_hmac_sha256", "rt_clo_hmac_sha256"}
			} else {
				return nil
			}
		case 108:
			if alEqual(name, "len") {
				return []any{1, "rt_b_len", "rt_clo_len"}
			} else if alEqual(name, "list") {
				return []any{-1, "rt_b_list", "rt_clo_list"}
			} else if alEqual(name, "length") {
				return []any{1, "rt_b_length", "rt_clo_length"}
			} else {
				return nil
			}
		case 109:
			return xaBuiltinInfoM(name)
		case 110:
			return xaBuiltinInfoN(name)
		case 112:
			return xaBuiltinInfoP(name)
		case 114:
			return xaBuiltinInfoR(name)
		case 115:
			return xaBuiltinInfoS(name)
		case 117:
			return xaBuiltinInfoU(name)
		case 118:
			return xaBuiltinInfoV(name)
		case 119:
			if alEqual(name, "write-file") {
				return []any{2, "rt_b_write_file", "rt_clo_write_file"}
			} else if alEqual(name, "write-stdout") {
				return []any{1, "rt_b_write_stdout", "rt_clo_write_stdout"}
			} else {
				return nil
			}
		case 120:
			if alEqual(name, "xa-jit-call") {
				return []any{3, "rt_b_xa_jit_call", "rt_clo_xa_jit_call"}
			} else if alEqual(name, "xa-jit-sandbox") {
				return []any{-1, "rt_b_xa_jit_sandbox", "rt_clo_xa_jit_sandbox"}
			} else if alEqual(name, "xa-jit-sandbox-stats") {
				return []any{-1, "rt_b_xa_jit_sandbox_stats", "rt_clo_xa_jit_sandbox_stats"}
			} else if alEqual(name, "xa-jit-sandbox-isolated") {
				return []any{-1, "rt_b_xa_jit_sandbox_isolated", "rt_clo_xa_jit_sandbox_isolated"}
			} else if alEqual(name, "xa-write-elf-raw") {
				return []any{2, "rt_b_write_elf_raw", "rt_clo_write_elf_raw"}
			} else if alEqual(name, "xa-try") {
				return []any{1, "rt_b_xa_try", "rt_clo_xa_try"}
			} else {
				return nil
			}
		default:
			return nil
		}
	}
}

// Accepted argument-count range (min . max, max -1 = unbounded) of a builtin. Fixed-arity entries accept exactly
// their table arity; the variadic (-1) entries are listed here from their runtime implementations.
func xaBuiltinArityRange(name any, arity any) any {
	if (arity >= 0) {
		return alCons(arity, arity)
	} else if alEqual(name, "-") {
		return alCons(1, -1)
	} else if alEqual(name, "apply") {
		return alCons(2, -1)
	} else if alEqual(name, "funcall") {
		return alCons(1, -1)
	} else if alEqual(name, "fx-") {
		return alCons(1, 2)
	} else if (alEqual(name, "xa-jit-sandbox") || alEqual(name, "xa-jit-sandbox-stats")) {
		return alCons(6, 6)
	} else if alEqual(name, "xa-jit-sandbox-isolated") {
		return alCons(6, 7)
	} else {
		return alCons(0, -1)
	}
}

// Formats and raises a compile-time arity mismatch error from an `(min . max)` range and actual count.
func xaArityError(name any, rng any, argc any) any {
	panic(alCat("Arity mismatch: ", alCat(name, alCat(" expects ", alCat(func() any {
	if alEqual(alHead(rng), alTail(rng)) {
		return alCat(alStr(alHead(rng)), func() any { if alEqual(alHead(rng), 1) { return " argument" }; return " arguments" }())
	} else if (alTail(rng) < 0) {
		return alCat("at least ", alCat(alStr(alHead(rng)), func() any { if alEqual(alHead(rng), 1) { return " argument" }; return " arguments" }()))
	} else {
		return alCat(alStr(alHead(rng)), alCat(" to ", alCat(alStr(alTail(rng)), " arguments")))
	}
}(), alCat(", got ", alStr(argc)))))))
}

// Verifies an argument count satisfies an `(min . max)` range (negative max = unbounded), failing on mismatch.
func xaArityCheck(name any, rng any, argc any) any {
	if ((argc >= alHead(rng)) && ((alTail(rng) < 0) || (argc <= alTail(rng)))) {
		return true
	} else {
		return xaArityError(name, rng, argc)
	}
}

// Recognizes container base types eligible for `!T` affine uniqueness ownership and FBIP in-place updates.
func xaTypeFbipBaseP(s any) any {
	return (alEqual(s, "strbuf") ||
		alEqual(s, "vec") ||
		alEqual(s, "map") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Predicate testing whether a type symbol or string carries the `!` uniqueness-ownership prefix.
func xaTypeIsUniqueP(typ any) any {
	if alTruthy(xaNtNtuP(typ)) {
		return true
	} else if (symbolp(typ) || stringp(typ)) {
		s := func() any { if stringp(typ) { return typ }; return alStr(typ) }()
		return ((alLen(s) > 0) && alEqual(alAt(s, 0), 33))
	} else if (pairp(typ) && symbolp(alHead(typ))) {
		s := alStr(alHead(typ))
		return ((alLen(s) > 0) && alEqual(alAt(s, 0), 33))
	} else {
		return nil
	}
}

// Strips the `!` prefix and enforces that only FBIP-capable container types carry uniqueness annotations.
func xaTypeUniqueBase(typ any) any {
	if alTruthy(xaNtNtuP(typ)) {
		return xaTypeUniqueBase(nth(2, typ))
	} else if (symbolp(typ) || stringp(typ)) {
		s := func() any { if stringp(typ) { return typ }; return alStr(typ) }()
		base := func() any { if (alLen(s) > 1) { return stringDowncase(alSub(s, 1, alLen(s))) }; return "" }()
		if alTruthy(xaTypeFbipBaseP(base)) {
			return base
		} else {
			panic("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec")
		}
	} else if (pairp(typ) && symbolp(alHead(typ))) {
		if (xaProperListP(typ) == nil) {
			panic(alCat("Type error: invalid unique parameterized type ", alStr(typ)))
		} else {
			s := alStr(alHead(typ))
			base := func() any { if (alLen(s) > 1) { return stringDowncase(alSub(s, 1, alLen(s))) }; return "" }()
			argc := xaListLen(alTail(typ))
			if alEqual(base, "record") {
				return "map"
			} else if alEqual(base, "vec") {
				if alEqual(argc, 1) {
					return "vec"
				} else if (alEqual(argc, 2) && (!(xaVecnParse(typ) == nil))) {
					return "vec"
				} else {
					panic(alCat("Type error: Type !vec expects 1 type argument, got ", alStr(argc)))
				}
			} else if alEqual(base, "map") {
				if alEqual(argc, 2) {
					return "map"
				} else {
					panic(alCat("Type error: Type !map expects 2 type arguments, got ", alStr(argc)))
				}
			} else if (alTruthy(xaVecnPackedKindP(base)) && alEqual(argc, 1) && (!(xaVecnParse(typ) == nil))) {
				return base
			} else {
				panic(alCat("Uniqueness annotation ! parameterized form only supported on (!vec T), (!vec T N), (!map K V) and (!f64-vec N), got ", s))
			}
		}
	} else {
		panic("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec")
	}
}

// Recognizes built-in parameterized type constructors (`vec`, `list`, `pvec`, `map`, `pair`, `values`, `fn`, `struct`, `?`, `tuple`, `future`, `pid`, `or`).
func xaBuiltinTypeCtorP(s any) any {
	return (alEqual(s, "vec") ||
		alEqual(s, "list") ||
		alEqual(s, "pvec") ||
		alEqual(s, "map") ||
		alEqual(s, "pair") ||
		alEqual(s, "values") ||
		alEqual(s, "fn") ||
		alEqual(s, "struct") ||
		alEqual(s, "?") ||
		alEqual(s, "tuple") ||
		alEqual(s, "future") ||
		alEqual(s, "pid") ||
		alEqual(s, "or"))
}

// Recognizes the Wave-T11 numeric type names `num` / `number`. They are ordinary built-in types that any
// declaration may still shadow (a pre-existing `(trait (Num a) ...)` or `(type num i64)` keeps working), so
// they stay out of the reserved-name list and are recognized as atomic type arguments here instead.
func xaNumericTypeNameP(s any) any {
	return (alEqual(s, "num") || alEqual(s, "number"))
}

// Recognizes reserved built-in type names so generic declarations reject them as type parameter names.
func xaBuiltinTypeNameP(s any) any {
	return xaStrIn(
		s,
		"any",
		"t",
		"nil",
		"_",
		"i64",
		"int",
		"fixnum",
		"f64",
		"float",
		"bool",
		"boolean",
		"str",
		"string",
		"sym",
		"symbol",
		"slice",
		"strbuf",
		"ext-bytes",
		"mut-bytes",
		"f64-vec",
		"i64-vec",
		"f32-vec",
		"i32-vec",
		"u8-vec",
		"vec",
		"vector",
		"pvec",
		"map",
		"pid",
		"pair",
		"list",
		"fn",
		"function",
		"values",
		"struct",
		"data",
		"type",
		"module",
		"import",
		"?",
		"tuple",
		"future",
		"or",
		"record",
		"dyn",
	)
}

// True for the two Wave-T11 numeric-tower spellings. They name the `num` primitive in every signature, but a
// user program may still declare a `Num` struct, ADT, alias or trait that shadows them, so they are kept out
// of `xa-builtin-type-name-p`, which is what guards declaration names.
func xaNumPrimNameP(s any) any {
	return (alEqual(s, "num") || alEqual(s, "number"))
}

// True for every name a type annotation resolves to a primitive: the builtin type names plus `num` and
// `number`. This is the predicate a type-parameter name is rejected against, so `(trait (Ord num) ...)`,
// `(def (pick (num Ord)) ...)` and `(impl ((num Show)) ...)` are refused exactly as `alien-eval` and
// `alien-verify` refuse them.
func xaPrimTypeNameP(s any) any {
	return alOr(xaBuiltinTypeNameP(s), func() any { return xaNumPrimNameP(s) })
}

// True when the program declares a struct, ADT or type alias named `s`. The normalizer is handed two shapes
// of declaration table: the `__typ_decl:` map macro expansion builds, and the `struct:` / `data:` /
// ` ?typmeta:` keys of the struct-type table the later passes carry. Only `num` and `number` ever need this
// question asked, so both shapes are consulted rather than threading a flag through every caller.
func xaTdeclAnyP(s any, stbl any) any {
	return ((!(stbl == nil)) &&
		((!(xaAvlGet(alCat("__typ_decl:", s), stbl) == nil)) ||
			(!(xaSbGetVal(alCat(" ?typmeta:", s), stbl) == nil)) ||
			(!(xaSbHasP(alCat("data:", s), stbl) == nil)) ||
			(!(xaSbHasP(alCat("struct:", s), stbl) == nil))))
}

// True when `s` names a primitive *here*: as `xa-prim-type-name-p`, except that a `num` or `number` the
// program declares a struct, ADT or alias for resolves to that declaration instead. Recognition sites ask
// this one so a user `(struct Num (v i64))` shadows the primitive cleanly.
func xaPrimTypeNameInP(s any, stbl any, isstypes any) any {
	return alOr(
		xaBuiltinTypeNameP(s),
		func() any {
			return alAnd(
				xaNumPrimNameP(s),
				func() any {
					return ((xaLookupTdeclInfo(s, stbl, isstypes) == nil) && (xaTdeclAnyP(s, stbl) == nil))
				},
			)
		},
	)
}

// Tail-recursive scan locating the final `/` in a qualified name to separate module prefix from local name.
func xaSplitModPrefixLoop(s string, i int64, last int64) XaCompAnaStrPair {
	if (i >= alLen(s)) {
		if (last < 0) {
			return alCons("", s)
		} else {
			return alCons(alSub(s, 0, (last + 1)), alSub(s, (last + 1), alLen(s)))
		}
	} else {
		return xaSplitModPrefixLoop(
			s,
			(i + 1),
			func() any { if alEqual(alAt(s, i), 47) { return i }; return last }(),
		)
	}
}

// Splits a qualified name into `(mod-prefix-with-slash . base-name)` so generated helpers preserve module scope.
func xaSplitModPrefix(s string) XaCompAnaStrPair {
	return xaSplitModPrefixLoop(s, 0, -1)
}

// Builds an AVL membership set from a list of strings for O(log n) type-parameter and name lookups.
func xaStrListToAvl(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaStrListToAvl(alTail(xs), xaAvlPut(alHead(xs), true, acc))
	}
}

// Tail-recursively checks that a list is nil-terminated (rejecting improper dotted lists).
func xaProperListP(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return xaProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Validates generic type parameters on `struct`/`data` headers, rejecting non-symbols, `!`, `/`, builtins, and dups.
func xaParseTparamsLoop(ps any, nstr any, seen any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		if (symbolp(p) == nil) {
			panic(alCat("Type error: invalid type parameter ", alCat(alStr(p), alCat(" in ", nstr))))
		} else {
			raw := alStr(p)
			low := stringDowncase(raw)
			if (alEqual(alLen(raw), 0) ||
				alEqual(alAt(raw, 0), 33) ||
				(stringFind(raw, "/", 0) >= 0) ||
				alTruthy(xaPrimTypeNameP(low))) {
				panic(alCat("Type error: invalid type parameter ", alCat(raw, alCat(" in ", nstr))))
			} else if (!(xaSbHasP(low, seen) == nil)) {
				panic(alCat("Type error: duplicate type parameter ", alCat(low, alCat(" in ", nstr))))
			} else {
				return xaParseTparamsLoop(alTail(ps), nstr, xaAvlPut(low, true, seen), alCons(low, acc))
			}
		}
	}
}

// Validates the parameters of a `struct`/`data`/`type` header in declaration order, accepting generic type
// parameters and `!e` effect parameters (kept with their `!` prefix) while rejecting `/`-qualified names,
// builtin type names, concrete capabilities such as `!io` as binders, and duplicates in either namespace.
func xaParseTparamsOrdLoop(ps any, nstr any, seen_tp any, seen_eff any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		if (symbolp(p) == nil) {
			panic(alCat("Type error: invalid type parameter ", alCat(alStr(p), alCat(" in ", nstr))))
		} else {
			raw := alStr(p)
			low := stringDowncase(raw)
			if (alEqual(alLen(raw), 0) || (stringFind(raw, "/", 0) >= 0) || alEqual(alAt(raw, 0), 32)) {
				panic(alCat("Type error: invalid type parameter ", alCat(raw, alCat(" in ", nstr))))
			} else if alEqual(alAt(raw, 0), 58) {
				panic(alCat("Type error: keyword ", alCat(raw, " is not a type parameter")))
			} else if alEqual(alAt(raw, 0), 33) {
				ename := func() any { if (alLen(low) > 1) { return alSub(low, 1, alLen(low)) }; return "" }()
				if (alEqual(alLen(ename), 0) ||
					alEqual(ename, "pure") ||
					alEqual(ename, "unique") ||
					alTruthy(xaCapNameValidP(ename)) ||
					alTruthy(xaTypeFbipBaseP(ename))) {
					panic(alCat("Type error: invalid effect parameter ", alCat(raw, alCat(" in ", nstr))))
				} else if (!(xaSbHasP(ename, seen_eff) == nil)) {
					panic(alCat("Type error: duplicate effect parameter ", alCat(raw, alCat(" in ", nstr))))
				} else {
					return xaParseTparamsOrdLoop(
						alTail(ps),
						nstr,
						seen_tp,
						xaAvlPut(ename, true, seen_eff),
						alCons(low, acc),
					)
				}
			} else if alTruthy(xaPrimTypeNameP(low)) {
				panic(alCat("Type error: invalid type parameter ", alCat(raw, alCat(" in ", nstr))))
			} else if (!(xaSbHasP(low, seen_tp) == nil)) {
				panic(alCat("Type error: duplicate type parameter ", alCat(low, alCat(" in ", nstr))))
			} else {
				return xaParseTparamsOrdLoop(
					alTail(ps),
					nstr,
					xaAvlPut(low, true, seen_tp),
					seen_eff,
					alCons(low, acc),
				)
			}
		}
	}
}

// Keeps only the generic type parameters of an ordered header parameter list.
func xaHdrTparamsOnly(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if alEqual(alAt(alHead(ps), 0), 33) {
		return xaHdrTparamsOnly(alTail(ps), acc)
	} else {
		return xaHdrTparamsOnly(alTail(ps), alCons(alHead(ps), acc))
	}
}

// Keeps only the effect parameters of an ordered header parameter list, without their `!` prefix.
func xaHdrEffparamsOnly(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if alEqual(alAt(alHead(ps), 0), 33) {
		return xaHdrEffparamsOnly(alTail(ps), alCons(alSub(alHead(ps), 1, alLen(alHead(ps))), acc))
	} else {
		return xaHdrEffparamsOnly(alTail(ps), acc)
	}
}

// Wave-T15 hardening of a declared type, trait or associated type name: a keyword (`:foo`) or a name starting
// with a space (spellable only as `| x|`) is rejected, so no declaration can collide with a keyword marker or with
// the reserved space-led encodings of the checker.
func xaDeclNameBadP(x any) any {
	return (symbolp(x) &&
		(!(x == nil)) &&
		(alLen(alStr(x)) > 0) &&
		(alEqual(alAt(alStr(x), 0), 58) || alEqual(alAt(alStr(x), 0), 32)))
}

// Parses a plain or generic `(Name T1 ... !e ...)` type header (a space-led name fails with the reserved-name
// diagnostic of `xa-rec-chk-decl-name`, a keyword name as an invalid type name) into
// `(name arity ordered-params effparams)`; `ordered-params` keeps declaration order with effect parameters
// marked by their `!` prefix, so arity checks and positional type-argument binding stay uniform.
func xaParseTypeHdr(hdr any, errpfx any) any {
	if alTruthy(xaDeclNameBadP(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }())) {
		_sp := xaRecChkDeclName(alStr(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()))
		panic(alCat("Type error: invalid type name ", alStr(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }())))
	} else if symbolp(hdr) {
		return []any{stringDowncase(alStr(hdr)), 0, nil, nil}
	} else if (pairp(hdr) && alTruthy(xaProperListP(hdr)) && symbolp(alHead(hdr))) {
		nstr := stringDowncase(alStr(alHead(hdr)))
		if (pairp(alTail(hdr)) == nil) {
			panic(alCat("Type error: generic ", alCat(nstr, " expects at least 1 type parameter")))
		} else {
			tps := xaParseTparamsOrdLoop(alTail(hdr), nstr, nil, nil, nil)
			return []any{nstr, xaListLen(tps), tps, xaHdrEffparamsOnly(tps, nil)}
		}
	} else {
		panic(alCat(errpfx, ": expected type name"))
	}
}

// Tests whether a `(a Trait1 Trait2)` constraint list names only plain trait symbols.
func xaTrCnamesOkP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if (symbolp(alHead(xs)) && ((alHead(xs) == nil) == nil) && (xaSymBangP(alHead(xs)) == nil)) {
		return xaTrCnamesOkP(alTail(xs))
	} else {
		return nil
	}
}

// Unwraps a trait-constrained header parameter `(a Ord)` to its bare type-parameter symbol so every
// existing header consumer keeps seeing a plain parameter list; plain parameters pass through.
func xaTrHdrParamSym(p any, nstr any) any {
	if (pairp(p) == nil) {
		return p
	} else if (alTruthy(xaProperListP(p)) &&
		symbolp(alHead(p)) &&
		((alHead(p) == nil) == nil) &&
		(xaSymBangP(alHead(p)) == nil) &&
		pairp(alTail(p)) &&
		alTruthy(xaTrCnamesOkP(alTail(p)))) {
		return alHead(p)
	} else {
		panic(alCat("Type error: invalid type parameter ", alCat(formatSexp(p), alCat(" in ", nstr))))
	}
}

// Wave-T15 keyword hardening of one header element: nil for an ordinary element, `'where` for the `:where` marker
// that starts a non-empty constraint tail, and an error for an empty `:where` or any other keyword, which is never a
// type parameter (zero uses in the repository).
func xaHdrKwClass(ps any) any {
	p := alHead(ps)
	if ((symbolp(p) && (!(p == nil)) && (alLen(alStr(p)) > 0) && alEqual(alAt(alStr(p), 0), 58)) == nil) {
		return nil
	} else if (alEqual(stringDowncase(alStr(p)), ":where") == nil) {
		panic(alCat("Type error: keyword ", alCat(alStr(p), " is not a type parameter")))
	} else if (pairp(alTail(ps)) == nil) {
		panic("Type error: :where needs at least one constraint")
	} else {
		return alSym("where")
	}
}

// Validates generic type parameters and `!e` effect parameters on a `def`/`defun` header, separating them into `(tparams effparams)`.
// A Wave-T15 `:where` tail ends the parameter list; its constraints are read by the trait passes.
func xaParseFnTparamsLoop(ps any, nstr any, seen_tp any, seen_eff any, tp_acc any, eff_acc any) any {
	if ((ps == nil) || (pairp(ps) && alTruthy(xaHdrKwClass(ps)))) {
		return []any{reverse(tp_acc), reverse(eff_acc)}
	} else {
		p := xaTrHdrParamSym(alHead(ps), nstr)
		if (symbolp(p) == nil) {
			panic(alCat("Type error: invalid type parameter ", alCat(alStr(p), alCat(" in ", nstr))))
		} else {
			raw := alStr(p)
			low := stringDowncase(raw)
			if (alEqual(alLen(raw), 0) || (stringFind(raw, "/", 0) >= 0) || alEqual(alAt(raw, 0), 32)) {
				panic(alCat("Type error: invalid type parameter ", alCat(raw, alCat(" in ", nstr))))
			} else if alEqual(alAt(raw, 0), 33) {
				ename := func() any { if (alLen(low) > 1) { return alSub(low, 1, alLen(low)) }; return "" }()
				if (alEqual(alLen(ename), 0) ||
					alEqual(ename, "pure") ||
					alEqual(ename, "unique") ||
					alTruthy(xaCapNameValidP(ename)) ||
					alTruthy(xaTypeFbipBaseP(ename))) {
					panic(alCat("Type error: invalid effect parameter ", alCat(raw, alCat(" in ", nstr))))
				} else if (!(xaSbHasP(ename, seen_eff) == nil)) {
					panic(alCat("Type error: duplicate effect parameter ", alCat(raw, alCat(" in ", nstr))))
				} else {
					return xaParseFnTparamsLoop(
						alTail(ps),
						nstr,
						seen_tp,
						xaAvlPut(ename, true, seen_eff),
						tp_acc,
						alCons(ename, eff_acc),
					)
				}
			} else if alTruthy(xaPrimTypeNameP(low)) {
				panic(alCat("Type error: invalid type parameter ", alCat(raw, alCat(" in ", nstr))))
			} else if (!(xaSbHasP(low, seen_tp) == nil)) {
				panic(alCat("Type error: duplicate type parameter ", alCat(low, alCat(" in ", nstr))))
			} else {
				return xaParseFnTparamsLoop(
					alTail(ps),
					nstr,
					xaAvlPut(low, true, seen_tp),
					seen_eff,
					alCons(low, tp_acc),
					eff_acc,
				)
			}
		}
	}
}

// Parses a plain or generic `(Name T1 ... !e ...)` function header into `(name ntparams tparams effparams)`.
func xaParseFnHdr(hdr any, errpfx any) any {
	if symbolp(hdr) {
		return []any{stringDowncase(alStr(hdr)), 0, nil, nil}
	} else if (pairp(hdr) && alTruthy(xaProperListP(hdr)) && symbolp(alHead(hdr))) {
		nstr := stringDowncase(alStr(alHead(hdr)))
		if (pairp(alTail(hdr)) == nil) {
			panic(alCat("Type error: generic ", alCat(nstr, " expects at least 1 type parameter")))
		} else {
			res := xaParseFnTparamsLoop(alTail(hdr), nstr, nil, nil, nil, nil)
			tps := nth(0, res)
			eps := nth(1, res)
			return []any{nstr, xaListLen(tps), tps, eps}
		}
	} else {
		panic(alCat(errpfx, ": expected function name"))
	}
}

// Checks whether every element of an effect-spec list `(!c1 !e1 ...)` is a syntactically valid capability or effect var.
func xaFnEffListSyntaxP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if symbolp(alHead(xs)) {
		raw := alStr(alHead(xs))
		low := func() any { if (alLen(raw) > 1) { return stringDowncase(alSub(raw, 1, alLen(raw))) }; return "" }()
		if ((alLen(raw) > 1) &&
			alEqual(alAt(raw, 0), 33) &&
			(stringFind(raw, "/", 0) < 0) &&
			(!(alEqual(low, "pure"))) &&
			(alTruthy(xaCapNameValidP(low)) || (xaTypeFbipBaseP(low) == nil))) {
			return xaFnEffListSyntaxP(alTail(xs))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Classifies a bare `!x` symbol appearing in type position: `'cap` for a concrete capability or `!pure`,
// the lowercase variable name for an effect variable, and `nil` for a uniqueness annotation (`!vec`,
// `!map`, `!f64-vec`, ...) or anything that is not an effect token at all.
func xaEffTokenName(x any) any {
	if (symbolp(x) == nil) {
		return nil
	} else {
		raw := alStr(x)
		if ((alLen(raw) < 2) || (alEqual(alAt(raw, 0), 33) == nil) || (stringFind(raw, "/", 0) >= 0)) {
			return nil
		} else {
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			if alEqual(low, "pure") {
				return alSym("cap")
			} else if alTruthy(xaCapNameValidP(low)) {
				return alSym("cap")
			} else if alTruthy(xaTypeFbipBaseP(low)) {
				return nil
			} else {
				return low
			}
		}
	}
}

// Predicate testing syntactic validity of a `(fn (A ...) R eff)` effect argument (`()`, `!pure`, `!cap`, `!e`, or `(!c ...)`).
func xaFnEffSyntaxP(eff any) any {
	if (eff == nil) {
		return true
	} else if symbolp(eff) {
		raw := alStr(eff)
		low := func() any { if (alLen(raw) > 1) { return stringDowncase(alSub(raw, 1, alLen(raw))) }; return "" }()
		return alAnd(
			(alLen(raw) > 1),
			func() any {
				return alAnd(
					alEqual(alAt(raw, 0), 33),
					func() any {
						return alAnd(
							(stringFind(raw, "/", 0) < 0),
							func() any {
								return alOr(
									alEqual(low, "pure"),
									func() any {
										return alOr(xaCapNameValidP(low), func() any { return (xaTypeFbipBaseP(low) == nil) })
									},
								)
							},
						)
					},
				)
			},
		)
	} else if (pairp(eff) && alTruthy(xaProperListP(eff))) {
		return xaFnEffListSyntaxP(eff)
	} else {
		return nil
	}
}

// Parses a non-empty list of `!cap`/`!e` items inside `(fn (A ...) R (!c ...))` into `("eff" mask evars)`.
func xaParseFnTypeEffList(xs any, effset any, checkScope any, mask any, seen any, evs any) any {
	if (xs == nil) {
		return []any{"eff", mask, reverse(evs)}
	} else {
		it := alHead(xs)
		if (symbolp(it) == nil) {
			panic(alCat("Type error: invalid fn effect specifier ", alStr(it)))
		} else {
			raw := alStr(it)
			if ((alLen(raw) < 2) || (!(alEqual(alAt(raw, 0), 33))) || (stringFind(raw, "/", 0) >= 0)) {
				panic(alCat("Type error: invalid fn effect specifier ", raw))
			} else {
				low := stringDowncase(alSub(raw, 1, alLen(raw)))
				if alEqual(low, "pure") {
					panic("Type error: !pure cannot be combined inside an effect list")
				} else if alTruthy(xaCapNameValidP(low)) {
					return xaParseFnTypeEffList(alTail(xs), effset, checkScope, (mask | xaCapOneMask(low)), seen, evs)
				} else if alTruthy(xaTypeFbipBaseP(low)) {
					panic(alCat("Type error: invalid fn effect specifier ", raw))
				} else if (alTruthy(checkScope) && ((effset == nil) || (xaSbHasP(low, effset) == nil))) {
					panic(alCat("Capability error: undeclared effect variable ", raw))
				} else if alTruthy(xaSbHasP(low, seen)) {
					return xaParseFnTypeEffList(alTail(xs), effset, checkScope, mask, seen, evs)
				} else {
					return xaParseFnTypeEffList(
						alTail(xs),
						effset,
						checkScope,
						mask,
						xaAvlPut(low, true, seen),
						alCons(low, evs),
					)
				}
			}
		}
	}
}

// Parses and validates the optional 3rd effect argument of `(fn (A ...) R eff)` into `("eff" mask evars)`.
func xaParseFnTypeEff(eff any, effset any, checkScope any) any {
	if (eff == nil) {
		return []any{"eff", 0, nil}
	} else if symbolp(eff) {
		raw := alStr(eff)
		if ((alLen(raw) < 2) || (!(alEqual(alAt(raw, 0), 33))) || (stringFind(raw, "/", 0) >= 0)) {
			panic(alCat("Type error: invalid fn effect specifier ", raw))
		} else {
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			if alEqual(low, "pure") {
				return []any{"eff", 0, nil}
			} else if alTruthy(xaCapNameValidP(low)) {
				return []any{"eff", xaCapOneMask(low), nil}
			} else if alTruthy(xaTypeFbipBaseP(low)) {
				panic(alCat("Type error: invalid fn effect specifier ", raw))
			} else if (alTruthy(checkScope) && ((effset == nil) || (xaSbHasP(low, effset) == nil))) {
				panic(alCat("Capability error: undeclared effect variable ", raw))
			} else {
				return []any{"eff", 0, []any{low}}
			}
		}
	} else if (pairp(eff) && alTruthy(xaProperListP(eff))) {
		return xaParseFnTypeEffList(eff, effset, checkScope, 0, nil, nil)
	} else {
		panic(alCat("Type error: invalid fn effect specifier ", alStr(eff)))
	}
}

// Trait arity of an associated type name `hs` in macro-expansion `stbl` (before Pass B), or nil.
// Always nil when `isstypes` is true so post-Pass-B typechecking never defers unnormalized projections.
func xaMacAssocArity(hs any, stbl any, isstypes any) any {
	if (alTruthy(isstypes) || (stbl == nil)) {
		return nil
	} else {
		at := xaAvlGet("__assoc_types", stbl)
		if (at == nil) {
			return nil
		} else {
			h := xaAvlGet(hs, alTail(at))
			if (h == nil) {
				return nil
			} else {
				return alTail(h)
			}
		}
	}
}

// Queries declared type existence and generic arity from either the typechecker's `stypes` or macro AVL table.
func xaLookupTdeclInfo(nm any, stbl any, isstypes any) any {
	if (stbl == nil) {
		return nil
	} else if alTruthy(isstypes) {
		tm := xaSbGetVal(alCat(" ?typmeta:", nm), stbl)
		if (!(tm == nil)) {
			return []any{true, alHead(tm)}
		} else if alTruthy(xaSbHasP(alCat("data:", nm), stbl)) {
			return []any{true, 0}
		} else if alTruthy(xaSbHasP(alCat("struct:", nm), stbl)) {
			return []any{true, 0}
		} else {
			return nil
		}
	} else {
		th := xaAvlGet(alCat("__typ_decl:", nm), stbl)
		if ((th == nil) == nil) {
			return []any{true, nth(1, alTail(th))}
		} else {
			return nil
		}
	}
}

// Non-nil members of a closed union's member list, in order. A `nil` member spells nullability, so
// `(or nil T ...)` is exactly `(? (or T ...))`; only the other members are type arguments.
func xaOrNonnilArgs(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else if (alHead(xs) == nil) {
		return xaOrNonnilArgs(alTail(xs), acc)
	} else {
		return xaOrNonnilArgs(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Maps every `nil` member of a closed union's member list to the `"nil"` type the canonicalizer hoists into
// the surrounding `(? ...)`, so a raw `(or nil T)` infers as `(? T)` instead of being poisoned to `any`.
func xaOrNilMembersAsType(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else if (alHead(xs) == nil) {
		return xaOrNilMembersAsType(alTail(xs), alCons("nil", acc))
	} else {
		return xaOrNilMembersAsType(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Checks whether a name appears in the module-wide set of declared generic type parameter names.
func xaAllTparamsHasP(low any, stbl any, isstypes any) any {
	if (stbl == nil) {
		return nil
	} else if alTruthy(isstypes) {
		hit := xaSbGet(" ?all_tparams", stbl)
		if (hit == nil) {
			return nil
		} else {
			return (!(xaSbHasP(low, alTail(hit)) == nil))
		}
	} else {
		hit := xaAvlGet("__all_tparams", stbl)
		if (hit == nil) {
			return nil
		} else {
			return (!(xaSbHasP(low, alTail(hit)) == nil))
		}
	}
}

// Tests whether a lowercase name is a struct, ADT or newtype the unit declares with no type parameters, so a bare
// mention of it in a type position is that declared type.
func xaTparamShadowedP(low any, stbl any, isstypes any) any {
	td := xaLookupTdeclInfo(low, stbl, isstypes)
	return ((!(td == nil)) && alEqual(nth(1, td), 0))
}

// `xa-all-tparams-has-p` for a type-name position: a generic declaration's header parameter is implicitly in scope
// outside its own header, but never over a declared nullary type of the same name (`(struct Foo ...)` next to
// `(struct (Box foo) ...)` keeps `Foo` meaning the struct); callers consult the enclosing header's own scope first.
func xaAllTparamsTypeP(low any, stbl any, isstypes any) any {
	return alAnd(
		xaAllTparamsHasP(low, stbl, isstypes),
		func() any {
			return (xaTparamShadowedP(low, stbl, isstypes) == nil)
		},
	)
}

// Pushes type arguments onto an explicit validation worklist tagged with `intarg` context.
func xaPushTargsTag(xs any, tag any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaPushTargsTag(alTail(xs), tag, alCons(alCons(alHead(xs), tag), stk))
	}
}

// Explicit-stack walk checking whether an expression contains an unquoted reference to `result`.
func xaRetMentionsResultLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if symbolp(expr) {
			if alEqual(stringDowncase(alStr(expr)), "result") {
				return true
			} else {
				return xaRetMentionsResultLoop(rem)
			}
		} else if pairp(expr) {
			hd := alHead(expr)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
				return xaRetMentionsResultLoop(rem)
			} else {
				return xaRetMentionsResultLoop(alCons(alHead(expr), alCons(alTail(expr), rem)))
			}
		} else {
			return xaRetMentionsResultLoop(rem)
		}
	}
}

// Detects whether a return-annotation subform mentions `result`, distinguishing refinement predicates from type args.
func xaRetMentionsResultP(expr any) any {
	return xaRetMentionsResultLoop([]any{expr})
}

// Recognizes the list spelling of an effect type argument, `(!io !actors)`, so an effect-parameterized struct,
// ADT or alias takes several effects where a bare `!io` token supplies one; `(!vec i64)` stays a uniqueness
// annotation because its head is an FBIP base, not a capability or effect variable.
func xaEffListTargP(expr any) any {
	return alAnd(
		pairp(expr),
		func() any {
			return alAnd(
				xaProperListP(expr),
				func() any {
					return alAnd(symbolp(alHead(expr)), func() any { return xaFnEffListSyntaxP(expr) })
				},
			)
		},
	)
}

// Explicit-stack predicate verifying syntactic well-formedness and arity of a gradual/generic type expression.
func xaIsTypeExprLoop(stk any, stbl any, isstypes any, tpset any, allow_alltp any, strict any) any {
	if (stk == nil) {
		return true
	} else {
		expr := alHead(alHead(stk))
		intarg := alTail(alHead(stk))
		rem := alTail(stk)
		if ((intarg == nil) && (alTruthy(xaNtNtuP(expr)) || alTruthy(xaNtMarkerP(expr)))) {
			return xaIsTypeExprLoop(
				alCons(alCons(nth(1, expr), nil), rem),
				stbl,
				isstypes,
				tpset,
				allow_alltp,
				strict,
			)
		} else if ((intarg == nil) && alTruthy(xaBorTypeP(expr))) {
			return xaIsTypeExprLoop(
				alCons(alCons(xaBorErase(expr), nil), rem),
				stbl,
				isstypes,
				tpset,
				allow_alltp,
				strict,
			)
		} else if symbolp(expr) {
			s := stringDowncase(alStr(expr))
			if ((alLen(s) > 1) && alEqual(alAt(s, 0), 33)) {
				if (!(xaEffTokenName(expr) == nil)) {
					return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
				} else if ((intarg == nil) && alTruthy(xaTypeFbipBaseP(alSub(s, 1, alLen(s))))) {
					return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
				} else {
					return nil
				}
			} else if alTruthy(xaPrimTypeNameInP(s, stbl, isstypes)) {
				if (alEqual(s, "values") ||
					alEqual(s, "struct") ||
					alEqual(s, "data") ||
					alEqual(s, "type") ||
					alEqual(s, "module") ||
					alEqual(s, "import") ||
					alEqual(s, "t") ||
					alEqual(s, "nil") ||
					alEqual(s, "_") ||
					alEqual(s, "?") ||
					alEqual(s, "or") ||
					alEqual(s, "tuple")) {
					return nil
				} else {
					return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
				}
			} else if ((!(tpset == nil)) && (!(xaSbHasP(s, tpset) == nil))) {
				return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
			} else if (alTruthy(allow_alltp) && alTruthy(xaAllTparamsTypeP(s, stbl, isstypes))) {
				return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
			} else {
				td := xaLookupTdeclInfo(s, stbl, isstypes)
				if (td == nil) {
					if (alTruthy(strict) || alTruthy(intarg)) {
						return nil
					} else {
						return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
					}
				} else if (nth(1, td) > 0) {
					return nil
				} else {
					return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
				}
			}
		} else if (pairp(expr) && alTruthy(xaProperListP(expr)) && symbolp(alHead(expr))) {
			s := stringDowncase(alStr(alHead(expr)))
			args := alTail(expr)
			argc := xaListLen(args)
			td := xaLookupTdeclInfo(s, stbl, isstypes)
			if alTruthy(xaRecTypeP(expr)) {
				if ((!(intarg == nil)) && alTruthy(xaRecUniqueP(expr))) {
					return nil
				} else {
					return xaIsTypeExprLoop(
						xaPushTargsTag(reverse(xaRecRawFieldTypes(expr)), true, rem),
						stbl,
						isstypes,
						tpset,
						allow_alltp,
						strict,
					)
				}
			} else if alTruthy(xaSymTypeQuoteP(expr)) {
				if (xaSymQuoteExprName(expr) == nil) {
					return nil
				} else {
					return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
				}
			} else if ((!(intarg == nil)) && alTruthy(xaEffListTargP(expr))) {
				return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
			} else if ((!(td == nil)) && (nth(1, td) > 0)) {
				if alEqual(nth(1, td), argc) {
					return xaIsTypeExprLoop(
						xaPushTargsTag(reverse(args), true, rem),
						stbl,
						isstypes,
						tpset,
						allow_alltp,
						strict,
					)
				} else {
					return nil
				}
			} else if (!(xaVecnParse(expr) == nil)) {
				pr := xaVecnParse(expr)
				if (xaVecnLenArgOkP(nth(2, pr), stbl, isstypes, tpset, allow_alltp) == nil) {
					return nil
				} else if (alEqual(alAt(s, 0), 33) && (!(intarg == nil))) {
					return nil
				} else if alEqual(nth(0, pr), "vec") {
					return xaIsTypeExprLoop(
						alCons(alCons(nth(1, pr), true), rem),
						stbl,
						isstypes,
						tpset,
						allow_alltp,
						strict,
					)
				} else {
					return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
				}
			} else if alEqual(s, "!vec") {
				if ((intarg == nil) && alEqual(argc, 1)) {
					return xaIsTypeExprLoop(
						xaPushTargsTag(reverse(args), true, rem),
						stbl,
						isstypes,
						tpset,
						allow_alltp,
						strict,
					)
				} else {
					return nil
				}
			} else if alEqual(s, "!map") {
				if ((intarg == nil) && alEqual(argc, 2)) {
					return xaIsTypeExprLoop(
						xaPushTargsTag(reverse(args), true, rem),
						stbl,
						isstypes,
						tpset,
						allow_alltp,
						strict,
					)
				} else {
					return nil
				}
			} else if alTruthy(xaBuiltinTypeCtorP(s)) {
				if alEqual(s, "struct") {
					if (alEqual(argc, 1) && symbolp(alHead(args))) {
						return xaIsTypeExprLoop(rem, stbl, isstypes, tpset, allow_alltp, strict)
					} else {
						return nil
					}
				} else if (alEqual(s, "vec") ||
					alEqual(s, "list") ||
					alEqual(s, "pvec") ||
					alEqual(s, "?") ||
					alEqual(s, "future") ||
					alEqual(s, "pid")) {
					if alEqual(argc, 1) {
						return xaIsTypeExprLoop(
							xaPushTargsTag(reverse(args), true, rem),
							stbl,
							isstypes,
							tpset,
							allow_alltp,
							strict,
						)
					} else {
						return nil
					}
				} else if alEqual(s, "or") {
					nn := xaOrNonnilArgs(args, nil)
					if ((argc >= 2) && pairp(nn)) {
						return xaIsTypeExprLoop(
							xaPushTargsTag(reverse(nn), true, rem),
							stbl,
							isstypes,
							tpset,
							allow_alltp,
							strict,
						)
					} else {
						return nil
					}
				} else if (alEqual(s, "map") || alEqual(s, "pair")) {
					if alEqual(argc, 2) {
						return xaIsTypeExprLoop(
							xaPushTargsTag(reverse(args), true, rem),
							stbl,
							isstypes,
							tpset,
							allow_alltp,
							strict,
						)
					} else {
						return nil
					}
				} else if (alEqual(s, "values") || alEqual(s, "tuple")) {
					if (argc >= 1) {
						return xaIsTypeExprLoop(
							xaPushTargsTag(reverse(args), true, rem),
							stbl,
							isstypes,
							tpset,
							allow_alltp,
							strict,
						)
					} else {
						return nil
					}
				} else if ((alEqual(argc, 2) || (alEqual(argc, 3) && alTruthy(xaFnEffSyntaxP(nth(2, args))))) &&
					alTruthy(xaProperListP(alHead(args)))) {
					return xaIsTypeExprLoop(
						xaPushTargsTag(reverse(alHead(args)), true, alCons(alCons(nth(1, args), true), rem)),
						stbl,
						isstypes,
						tpset,
						allow_alltp,
						strict,
					)
				} else {
					return nil
				}
			} else if alTruthy(func() any {
				aar := xaMacAssocArity(s, stbl, isstypes)
				return alAnd(aar, func() any { return alEqual(aar, argc) })
			}()) {
				return xaIsTypeExprLoop(
					xaPushTargsTag(reverse(args), true, rem),
					stbl,
					isstypes,
					tpset,
					allow_alltp,
					strict,
				)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Validates a type expression, leaving a field provisional only in isolated XIF discovery.
func xaNormTypeValidateLoop(stk any, stbl any, isstypes any, tpset any, allow_alltp any) any {
	return xaNormTypeValidateCore(
		stk,
		stbl,
		isstypes,
		tpset,
		allow_alltp,
		((isstypes == nil) && (!(xaAvlGet("__xif_partial_fields", stbl) == nil))),
		nil,
	)
}

// Explicit-stack validation; returns nil if a Phase-1 field refers to any unresolved external type argument. A nested
// `(values ...)` is rejected except in a `(fn (A ...) R)` return slot (tagged `'fnret`); it is only a return type.
func xaNormTypeValidateCore(stk any, stbl any, isstypes any, tpset any, allow_alltp any, partial any, pending any) any {
	if (stk == nil) {
		return (pending == nil)
	} else {
		expr := alHead(alHead(stk))
		intarg := alTail(alHead(stk))
		rem := alTail(stk)
		if ((expr == nil) || alEqual(expr, 0) || alEqual(expr, 1)) {
			if alTruthy(intarg) {
				panic(alCat("Type error: invalid type argument ", alStr(expr)))
			} else {
				return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
			}
		} else if stringp(expr) {
			if alTruthy(intarg) {
				panic(alCat("Type error: invalid type argument ", expr))
			} else {
				return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
			}
		} else if symbolp(expr) {
			s := stringDowncase(alStr(expr))
			if alTruthy(xaBorHeadP(s)) {
				_bb := func() any { if alTruthy(intarg) { return func() any { panic(xaBorPosMsg()) }() }; return xaBorBase(expr) }()
				return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
			} else if ((alLen(s) > 0) && alEqual(alAt(s, 0), 33)) {
				if (!(xaEffTokenName(expr) == nil)) {
					return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
				} else if alTruthy(intarg) {
					panic("Type error: uniqueness annotation ! is only allowed at top level")
				} else {
					_ub := xaTypeUniqueBase(s)
					return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
				}
			} else if alTruthy(xaPrimTypeNameInP(s, stbl, isstypes)) {
				if alEqual(s, "?") {
					panic("Type error: Type ? expects 1 type argument, got 0")
				} else if alEqual(s, "or") {
					panic("Type error: Type or expects at least 2 type arguments, got 0")
				} else if alEqual(s, "tuple") {
					panic("Type error: tuple expects at least 1 type argument")
				} else if ((intarg == nil) && alEqual(s, "values")) {
					panic("Type error: invalid type expression values")
				} else if (alEqual(s, "values") ||
					alEqual(s, "struct") ||
					alEqual(s, "data") ||
					alEqual(s, "type") ||
					alEqual(s, "module") ||
					alEqual(s, "import") ||
					alEqual(s, "_")) {
					panic(alCat(func() any { if alTruthy(intarg) { return "Type error: invalid type argument " }; return "Type error: invalid type " }(), s))
				} else if (alTruthy(intarg) && (alEqual(s, "t") || alEqual(s, "nil"))) {
					panic(alCat("Type error: invalid type argument ", s))
				} else {
					return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
				}
			} else if (((!(tpset == nil)) && (!(xaSbHasP(s, tpset) == nil))) ||
				(alTruthy(allow_alltp) && alTruthy(xaAllTparamsTypeP(s, stbl, isstypes)))) {
				return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
			} else {
				td := xaLookupTdeclInfo(s, stbl, isstypes)
				if ((!(td == nil)) && (nth(1, td) > 0)) {
					panic(alCat("Type error: Type ", alCat(s, alCat(" expects ", alCat(alStr(nth(1, td)), alCat(func() any { if alEqual(nth(1, td), 1) { return " type argument" }; return " type arguments" }(), ", got 0"))))))
				} else if ((td == nil) && alTruthy(intarg) && alTruthy(xaNumericTypeNameP(s))) {
					return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
				} else if ((td == nil) && alTruthy(intarg)) {
					if alTruthy(partial) {
						return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, true)
					} else {
						panic(alCat("Type error: unknown type argument ", s))
					}
				} else {
					return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
				}
			}
		} else if (pairp(expr) && alTruthy(xaProperListP(expr)) && symbolp(alHead(expr))) {
			return xaNormTypeValidateApp(expr, intarg, rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
		} else {
			panic(alCat("Type error: invalid type expression ", alStr(expr)))
		}
	}
}

// Pair arm of `xa-norm-type-validate-core`: validates one parameterized application `(head args ...)` (records,
// singleton quotes, length-indexed vectors, unique containers, declared generics and builtin constructors) and
// continues the worklist. Split out so the core walker stays under the function size cap.
func xaNormTypeValidateApp(expr any, intarg any, rem any, stbl any, isstypes any, tpset any, allow_alltp any, partial any, pending any) any {
	hs := stringDowncase(alStr(alHead(expr)))
	args := alTail(expr)
	td := xaLookupTdeclInfo(hs, stbl, isstypes)
	got := xaListLen(args)
	if alEqual(hs, "__xa_ntbase") {
		return xaNormTypeValidateCore(
			alCons(alCons(alHead(args), nil), rem),
			stbl,
			isstypes,
			tpset,
			allow_alltp,
			partial,
			pending,
		)
	} else if (alTruthy(intarg) && alTruthy(xaStrIn(hs, "__xa_ntu", "__xa_ntb"))) {
		panic(func() any { if alEqual(hs, "__xa_ntb") { return xaBorPosMsg() }; return "Type error: uniqueness annotation ! is only allowed at top level" }())
	} else if alTruthy(xaStrIn(hs, "__xa_ntu", "__xa_ntb")) {
		return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
	} else if alTruthy(xaBorTypeP(expr)) {
		_bb := func() any { if alTruthy(intarg) { return func() any { panic(xaBorPosMsg()) }() }; return xaBorBase(expr) }()
		return xaNormTypeValidateCore(
			alCons(alCons(xaBorErase(expr), nil), rem),
			stbl,
			isstypes,
			tpset,
			allow_alltp,
			partial,
			pending,
		)
	} else if alTruthy(xaRecTypeP(expr)) {
		return xaNormTypeValidateRec(expr, intarg, rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
	} else if alTruthy(xaSymTypeQuoteP(expr)) {
		_qn := xaSymTypeQuoteName(expr)
		return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
	} else if (!(xaVecnParse(expr) == nil)) {
		pr := xaVecnParse(expr)
		_n := xaVecnNormLen(pr, expr, stbl, isstypes, tpset, allow_alltp)
		if (alEqual(alAt(hs, 0), 33) && (!(intarg == nil))) {
			panic("Type error: uniqueness annotation ! is only allowed at top level")
		} else if alEqual(nth(0, pr), "vec") {
			return xaNormTypeValidateCore(
				alCons(alCons(nth(1, pr), true), rem),
				stbl,
				isstypes,
				tpset,
				allow_alltp,
				partial,
				pending,
			)
		} else {
			return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
		}
	} else if ((alLen(hs) > 0) && alEqual(alAt(hs, 0), 33)) {
		if ((!(intarg == nil)) && alTruthy(xaEffListTargP(expr))) {
			return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
		} else if alTruthy(intarg) {
			panic("Type error: uniqueness annotation ! is only allowed at top level")
		} else {
			_ub := xaTypeUniqueBase(expr)
			return xaNormTypeValidateCore(
				xaPushTargsTag(reverse(args), true, rem),
				stbl,
				isstypes,
				tpset,
				allow_alltp,
				partial,
				pending,
			)
		}
	} else if ((!(td == nil)) && (nth(1, td) > 0)) {
		want := nth(1, td)
		if (!(alEqual(want, got))) {
			panic(alCat("Type error: Type ", alCat(hs, alCat(" expects ", alCat(alStr(want), alCat(func() any { if alEqual(want, 1) { return " type argument, got " }; return " type arguments, got " }(), alStr(got)))))))
		} else {
			return xaNormTypeValidateCore(
				xaPushTargsTag(reverse(args), true, rem),
				stbl,
				isstypes,
				tpset,
				allow_alltp,
				partial,
				pending,
			)
		}
	} else if alTruthy(xaBuiltinTypeCtorP(hs)) {
		if alEqual(hs, "struct") {
			if ((!(alEqual(got, 1))) || (symbolp(alHead(args)) == nil)) {
				panic("Type error: invalid struct type specifier")
			} else {
				return xaNormTypeValidateCore(rem, stbl, isstypes, tpset, allow_alltp, partial, pending)
			}
		} else if (alEqual(hs, "vec") ||
			alEqual(hs, "list") ||
			alEqual(hs, "pvec") ||
			alEqual(hs, "?") ||
			alEqual(hs, "future") ||
			alEqual(hs, "pid")) {
			if (!(alEqual(got, 1))) {
				panic(alCat("Type error: Type ", alCat(hs, alCat(" expects 1 type argument, got ", alStr(got)))))
			} else {
				return xaNormTypeValidateCore(
					xaPushTargsTag(reverse(args), true, rem),
					stbl,
					isstypes,
					tpset,
					allow_alltp,
					partial,
					pending,
				)
			}
		} else if alEqual(hs, "or") {
			nn := xaOrNonnilArgs(args, nil)
			if (got < 2) {
				panic(alCat("Type error: Type or expects at least 2 type arguments, got ", alStr(got)))
			} else if (nn == nil) {
				panic("Type error: union type or cannot contain only nil")
			} else {
				return xaNormTypeValidateCore(
					xaPushTargsTag(reverse(nn), true, rem),
					stbl,
					isstypes,
					tpset,
					allow_alltp,
					partial,
					pending,
				)
			}
		} else if (alEqual(hs, "map") || alEqual(hs, "pair")) {
			if (!(alEqual(got, 2))) {
				panic(alCat("Type error: Type ", alCat(hs, alCat(" expects 2 type arguments, got ", alStr(got)))))
			} else {
				return xaNormTypeValidateCore(
					xaPushTargsTag(reverse(args), true, rem),
					stbl,
					isstypes,
					tpset,
					allow_alltp,
					partial,
					pending,
				)
			}
		} else if alEqual(hs, "values") {
			if (got < 1) {
				panic("Type error: Type values expects at least 1 type argument, got 0")
			} else if (alTruthy(intarg) && (!(alEq(intarg, alSym("fnret"))))) {
				panic(alCat("Type error: (values ...) is only allowed as a return type, got ", formatSexp(expr)))
			} else {
				return xaNormTypeValidateCore(
					xaPushTargsTag(reverse(args), true, rem),
					stbl,
					isstypes,
					tpset,
					allow_alltp,
					partial,
					pending,
				)
			}
		} else if alEqual(hs, "tuple") {
			if (got < 1) {
				panic("Type error: tuple expects at least 1 type argument")
			} else {
				return xaNormTypeValidateCore(
					xaPushTargsTag(reverse(args), true, rem),
					stbl,
					isstypes,
					tpset,
					allow_alltp,
					partial,
					pending,
				)
			}
		} else if alEqual(hs, "fn") {
			if (((!(alEqual(got, 2))) && (!(alEqual(got, 3)))) || (xaProperListP(alHead(args)) == nil)) {
				panic("Type error: invalid fn type specifier")
			} else {
				_eff := func() any { if alEqual(got, 3) { return xaParseFnTypeEff(nth(2, args), nil, nil) }; return nil }()
				return xaNormTypeValidateCore(
					xaPushTargsTag(reverse(alHead(args)), true, alCons(alCons(nth(1, args), alSym("fnret")), rem)),
					stbl,
					isstypes,
					tpset,
					allow_alltp,
					partial,
					pending,
				)
			}
		} else {
			panic(alCat("Type error: invalid type expression ", alStr(expr)))
		}
	} else if (td == nil) {
		aar := xaMacAssocArity(hs, stbl, isstypes)
		if (!(aar == nil)) {
			if (!(alEqual(aar, got))) {
				panic(alCat("Type error: associated type ", alCat(hs, alCat(" expects ", alCat(alStr(aar), alCat(func() any { if alEqual(aar, 1) { return " type argument, got " }; return " type arguments, got " }(), alStr(got)))))))
			} else {
				return xaNormTypeValidateCore(
					xaPushTargsTag(reverse(args), true, rem),
					stbl,
					isstypes,
					tpset,
					allow_alltp,
					partial,
					pending,
				)
			}
		} else if alTruthy(xaPrimTypeNameP(hs)) {
			panic(alCat("Type error: Type ", alCat(hs, alCat(" expects 0 type arguments, got ", alStr(got)))))
		} else if alTruthy(partial) {
			return xaNormTypeValidateCore(
				xaPushTargsTag(reverse(args), true, rem),
				stbl,
				isstypes,
				tpset,
				allow_alltp,
				partial,
				true,
			)
		} else {
			panic(alCat("Type error: unknown parameterized type ", hs))
		}
	} else {
		want := nth(1, td)
		if (!(alEqual(want, got))) {
			panic(alCat("Type error: Type ", alCat(hs, alCat(" expects ", alCat(alStr(want), alCat(func() any { if alEqual(want, 1) { return " type argument, got " }; return " type arguments, got " }(), alStr(got)))))))
		} else {
			return xaNormTypeValidateCore(
				xaPushTargsTag(reverse(args), true, rem),
				stbl,
				isstypes,
				tpset,
				allow_alltp,
				partial,
				pending,
			)
		}
	}
}

// Record arm of `xa-norm-type-validate-app`: parses the field grammar (keys, duplicates, `&open` placement),
// rejects `!record` below the top level and an undeclared row variable, and queues every field type as a type
// argument.
func xaNormTypeValidateRec(expr any, intarg any, rem any, stbl any, isstypes any, tpset any, allow_alltp any, partial any, pending any) any {
	pr := xaRecParse(expr)
	rv := xaRecPRow(pr)
	_l := xaVlinCheckRecordFields(xaRecRawFieldTypes(expr))
	if ((!(intarg == nil)) && alTruthy(xaRecUniqueP(expr))) {
		panic("Type error: uniqueness annotation ! is only allowed at top level")
	} else if ((!(rv == nil)) &&
		(!(stbl == nil)) &&
		(alAnd((!(tpset == nil)), func() any { return xaSbHasP(rv, tpset) }) == nil) &&
		(alAnd(allow_alltp, func() any { return xaAllTparamsHasP(rv, stbl, isstypes) }) == nil)) {
		panic(alCat("Type error: row variable ", alCat(rv, " is not declared in the header")))
	} else {
		return xaNormTypeValidateCore(
			xaPushTargsTag(reverse(xaRecRawFieldTypes(expr)), true, rem),
			stbl,
			isstypes,
			tpset,
			allow_alltp,
			partial,
			pending,
		)
	}
}

// Validates a surface type expression against declared types and normalizes it to internal gradual-type form.
func xaNormTypeValIn(typ any, stbl any, isstypes any, tpset any, allow_alltp any) any {
	_v := xaNormTypeValidateLoop([]any{alCons(typ, nil)}, stbl, isstypes, tpset, allow_alltp)
	return xaNormTypeIn(typ, stbl, isstypes, tpset, allow_alltp)
}

// Peels one or more `(? ...)` nullable wrappers and normalizes the inner type to its runtime guard code.
func xaNormOptTypeIn(inner any, stbl any, isstypes any, tpset any, allow_alltp any) any {
	if (pairp(inner) &&
		symbolp(alHead(inner)) &&
		alEqual(stringDowncase(alStr(alHead(inner))), "?") &&
		pairp(alTail(inner))) {
		return xaNormOptTypeIn(nth(1, inner), stbl, isstypes, tpset, allow_alltp)
	} else {
		c := xaNormTypeIn(inner, stbl, isstypes, tpset, allow_alltp)
		if (alEqual(c, 0) || alEqual(c, "bool") || alEqual(c, "list")) {
			return c
		} else if alEqual(c, 1) {
			return "opt:i64"
		} else if (stringp(c) && (alLen(c) >= 4) && alEqual(alSub(c, 0, 4), "opt:")) {
			return c
		} else if stringp(c) {
			return alCat("opt:", c)
		} else if (pairp(c) && alEq(alHead(c), alSym("opt"))) {
			return c
		} else if alTruthy(xaNormOrDescP(c)) {
			return alCons(alSym("opt"), c)
		} else {
			return 0
		}
	}
}

// Tests whether a normalized runtime type descriptor is the closed-union form `(or m1 m2 ...)`
// (or the flow-narrowed `(or-inf m1 m2 ...)` variant the mono pass builds on false branches).
func xaNormOrDescP(c any) any {
	return (pairp(c) && (alEq(alHead(c), alSym("or")) || alEq(alHead(c), alSym("or-inf"))))
}

// Tests whether a normalized runtime type descriptor carries no runtime information (`any`-like), so a
// union containing it degrades to the unguarded `0` descriptor.
func xaNormOrTrivialP(c any) any {
	return (alEqual(c, 0) || alEqual(c, "any") || alEqual(c, "bool"))
}

// Tail-recursive membership test deduplicating normalized union members by structural equality.
func xaNormDescMemberP(c any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), c) {
		return true
	} else {
		return xaNormDescMemberP(c, alTail(xs))
	}
}

// Prepends one normalized member to a union accumulator `(reversed-members . nullable-flag)`, flattening
// nested `(or ...)` / `(opt ...)` descriptors, hoisting `"opt:<inner>"` nullability, and skipping duplicates.
func xaNormOrAdd(c any, acc any) any {
	if alTruthy(xaNormOrDescP(c)) {
		return xaNormOrAddList(alTail(c), acc)
	} else if (pairp(c) && alEq(alHead(c), alSym("opt"))) {
		return xaNormOrAdd(alTail(c), alCons(alHead(acc), true))
	} else if (stringp(c) && alTruthy(xaTypIsOptP(c))) {
		return xaNormOrAdd(xaTypOptInner(c), alCons(alHead(acc), true))
	} else if alTruthy(xaNormDescMemberP(c, alHead(acc))) {
		return acc
	} else {
		return alCons(alCons(c, alHead(acc)), alTail(acc))
	}
}

// Folds a member list into a deduplicated union accumulator.
func xaNormOrAddList(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xaNormOrAddList(alTail(ms), xaNormOrAdd(alHead(ms), acc))
	}
}

// Finalizes normalized union members into a runtime descriptor, keeping the legacy `"opt:<inner>"` string
// form for a single nullable member so existing guard emitters stay unchanged.
func xaNormOrFin(rs any, optp any) any {
	if (rs == nil) {
		return 0
	} else if ((alTail(rs) == nil) && (optp == nil)) {
		return alHead(rs)
	} else if (alTail(rs) == nil) {
		m := alHead(rs)
		if alEqual(m, 1) {
			return "opt:i64"
		} else if stringp(m) {
			return alCat("opt:", m)
		} else {
			return alCons(alSym("opt"), m)
		}
	} else if alTruthy(optp) {
		return alCons(alSym("opt"), alCons(alSym("or"), rs))
	} else {
		return alCons(alSym("or"), rs)
	}
}

// Normalizes `(or T1 T2 ...)` to its runtime descriptor: `0` when any member is trivial (`any`/`bool`),
// otherwise the deduplicated, nullability-hoisted `(or ...)` / `(opt or ...)` descriptor (a `nil` member
// only marks the union nullable).
func xaNormOrMembers(ms any, stbl any, isstypes any, tpset any, allow_alltp any, acc any) any {
	if (ms == nil) {
		return xaNormOrFin(reverse(alHead(acc)), alTail(acc))
	} else if (alHead(ms) == nil) {
		return xaNormOrMembers(alTail(ms), stbl, isstypes, tpset, allow_alltp, alCons(alHead(acc), true))
	} else {
		c := xaNormTypeIn(alHead(ms), stbl, isstypes, tpset, allow_alltp)
		if alTruthy(xaNormOrTrivialP(c)) {
			return 0
		} else {
			return xaNormOrMembers(alTail(ms), stbl, isstypes, tpset, allow_alltp, xaNormOrAdd(c, acc))
		}
	}
}

// Normalizes a closed union type expression's member list to one runtime descriptor, rejecting a repeated
// singleton symbol member first so an unreachable arm never reaches `case` exhaustiveness.
func xaNormOrTypeIn(ms any, stbl any, isstypes any, tpset any, allow_alltp any) any {
	_d := xaSymChkUnionDups(ms)
	return xaNormOrMembers(ms, stbl, isstypes, tpset, allow_alltp, alCons(nil, nil))
}

// Tests whether a raw type is a bare symbol naming one of the enclosing header's own type parameters, which a
// same-named newtype must not capture inside that header's scope.
func xaNormOwnTparamP(typ any, tpset any) any {
	return (symbolp(typ) &&
		(!(typ == nil)) &&
		(!(tpset == nil)) &&
		(!(xaSbHasP(stringDowncase(alStr(typ)), tpset) == nil)))
}

// Normalizes a type annotation to internal representation (`0`=any, `1`=i64, or canonical string), erasing type vars.
func xaNormTypeIn(typ any, stbl any, isstypes any, tpset any, allow_alltp any) any {
	resolved := alOr(
		(stbl == nil),
		func() any {
			return xaNormTypeValidateLoop([]any{alCons(typ, nil)}, stbl, isstypes, tpset, allow_alltp)
		},
	)
	if ((resolved == nil) || (typ == nil)) {
		return 0
	} else if (alEqual(typ, 0) || alEqual(typ, 1)) {
		return typ
	} else if alTruthy(xaNtMarkerP(typ)) {
		return xaNormTypeIn(nth(1, typ), stbl, isstypes, tpset, allow_alltp)
	} else if (alTruthy(xaNtNtuP(typ)) || alTruthy(xaNtNtbP(typ))) {
		return xaNormTypeIn(nth(1, typ), stbl, isstypes, tpset, allow_alltp)
	} else if ((!(xaNtCodeOfRaw(typ, stbl) == nil)) && (xaNormOwnTparamP(typ, tpset) == nil)) {
		return xaNtNormCode(typ, stbl)
	} else if alTruthy(xaBorTypeP(typ)) {
		return xaNormTypeIn(xaBorErase(typ), stbl, isstypes, tpset, allow_alltp)
	} else if (!(xaVecnParse(typ) == nil)) {
		pr := xaVecnParse(typ)
		return xaVecnDesc(nth(0, pr), xaVecnNormLen(pr, typ, stbl, isstypes, tpset, allow_alltp))
	} else if alTruthy(xaRecTypeP(typ)) {
		_l := xaVlinCheckRecordFields(xaRecRawFieldTypes(typ))
		return xaRecCode(typ, []any{stbl, isstypes, tpset, allow_alltp})
	} else if alTruthy(xaTypeIsUniqueP(typ)) {
		return xaTypeUniqueBase(typ)
	} else if stringp(typ) {
		if alEqual(typ, "any") {
			return 0
		} else if (alEqual(typ, "i64") || alEqual(typ, "fixnum")) {
			return 1
		} else if alEqual(typ, "int") {
			return "int"
		} else if (alEqual(typ, "num") || alEqual(typ, "number")) {
			return "num"
		} else {
			return typ
		}
	} else if symbolp(typ) {
		s := stringDowncase(alStr(typ))
		if (((!(tpset == nil)) && (!(xaSbHasP(s, tpset) == nil))) ||
			(alTruthy(allow_alltp) && alTruthy(xaAllTparamsTypeP(s, stbl, isstypes)))) {
			return 0
		} else if (alTruthy(xaNumPrimNameP(s)) &&
			((!(xaLookupTdeclInfo(s, stbl, isstypes) == nil)) || alTruthy(xaTdeclAnyP(s, stbl)))) {
			return alCat("struct:", s)
		} else {
			return xaNormSymType(s)
		}
	} else if (pairp(typ) && symbolp(alHead(typ))) {
		hs := stringDowncase(alStr(alHead(typ)))
		td := xaLookupTdeclInfo(hs, stbl, isstypes)
		if alTruthy(xaSymTypeQuoteP(typ)) {
			return xaSymTypeQuoteNorm(typ)
		} else if ((!(td == nil)) && (nth(1, td) > 0)) {
			return alCat("struct:", hs)
		} else if alEqual(hs, "vec") {
			return "vec"
		} else if alEqual(hs, "list") {
			return "list"
		} else if alEqual(hs, "pvec") {
			return "pvec"
		} else if alEqual(hs, "map") {
			return "map"
		} else if alEqual(hs, "pair") {
			return "pair"
		} else if alEqual(hs, "values") {
			return 0
		} else if alEqual(hs, "fn") {
			return "fn"
		} else if alEqual(hs, "future") {
			return "future"
		} else if alEqual(hs, "pid") {
			return "pid"
		} else if alEqual(hs, "or") {
			return xaNormOrTypeIn(alTail(typ), stbl, isstypes, tpset, allow_alltp)
		} else if alEqual(hs, "tuple") {
			return alCat("tup:", alStr(xaListLen(alTail(typ))))
		} else if alEqual(hs, "?") {
			return xaNormOptTypeIn(nth(1, typ), stbl, isstypes, tpset, allow_alltp)
		} else if (alEqual(hs, "struct") && pairp(alTail(typ)) && symbolp(nth(1, typ))) {
			return alCat("struct:", stringDowncase(alStr(nth(1, typ))))
		} else {
			return alCat("struct:", hs)
		}
	} else {
		return 0
	}
}

// Maps a lowercased atomic type symbol to `0` (`any`), `1` (`i64`), a primitive tag, or `"struct:<name>"`.
func xaNormSymType(s any) any {
	if (alEqual(s, "any") || alEqual(s, "t") || alEqual(s, "nil")) {
		return 0
	} else if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
		return 1
	} else if alEqual(s, "int") {
		return "int"
	} else if (alEqual(s, "num") || alEqual(s, "number")) {
		return "num"
	} else if (alEqual(s, "f64") || alEqual(s, "float")) {
		return "f64"
	} else if (alEqual(s, "bool") || alEqual(s, "boolean")) {
		return "bool"
	} else if (alEqual(s, "str") || alEqual(s, "string")) {
		return "str"
	} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
		return "sym"
	} else if alEqual(s, "slice") {
		return "slice"
	} else if alEqual(s, "strbuf") {
		return "strbuf"
	} else if alEqual(s, "ext-bytes") {
		return "ext-bytes"
	} else if alEqual(s, "mut-bytes") {
		return "mut-bytes"
	} else if (alEqual(s, "f64-vec") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec")) {
		return s
	} else if (alEqual(s, "vec") || alEqual(s, "vector")) {
		return "vec"
	} else if alEqual(s, "pvec") {
		return "pvec"
	} else if alEqual(s, "map") {
		return "map"
	} else if alEqual(s, "pid") {
		return "pid"
	} else if alEqual(s, "pair") {
		return "pair"
	} else if alEqual(s, "list") {
		return "list"
	} else if (alEqual(s, "fn") || alEqual(s, "function")) {
		return "fn"
	} else if alEqual(s, "future") {
		return "future"
	} else {
		return alCat("struct:", s)
	}
}

// Formats an internal gradual-type tag (`0`, `1`, string, or `(or ...)` / `(opt ...)` descriptor) back into a displayable name for error messages.
func xaTypName(typ any) any {
	if alEqual(typ, 0) {
		return "any"
	} else if alEqual(typ, 1) {
		return "i64"
	} else if alEqual(typ, "i64b") {
		return "int"
	} else if alTruthy(xaNtCodeP(typ)) {
		return xaNtCodeName(typ)
	} else if stringp(typ) {
		if alTruthy(xaSymLitP(typ)) {
			return xaSymDisp(typ)
		} else {
			return typ
		}
	} else if pairp(typ) {
		return xaTypDescName(typ)
	} else {
		return "any"
	}
}

// Formats a compound runtime type descriptor (`(or m ...)`, `(or-inf m ...)`, `(opt . inner)`) for diagnostics.
func xaTypDescName(typ any) any {
	if (alEq(alHead(typ), alSym("or")) || alEq(alHead(typ), alSym("or-inf"))) {
		return alCat("(or", alCat(xaTypNameJoin(alTail(typ), ""), ")"))
	} else if alEq(alHead(typ), alSym("opt")) {
		return alCat("(? ", alCat(xaTypName(alTail(typ)), ")"))
	} else {
		return "any"
	}
}

// Appends space-separated displayable names of every union member onto `acc`.
func xaTypNameJoin(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaTypNameJoin(alTail(xs), alCat(acc, alCat(" ", xaTypName(alHead(xs)))))
	}
}

// Tests whether an internal gradual type represents a user-defined struct or ADT (`"struct:..."`).
func xaTypIsStructP(tp any) any {
	return (stringp(tp) && (alLen(tp) >= 7) && alEqual(alSub(tp, 0, 7), "struct:"))
}

// Tests whether an internal gradual type represents a nullable wrapper (`"opt:..."`).
func xaTypIsOptP(tp any) any {
	return (stringp(tp) && (alLen(tp) >= 4) && alEqual(alSub(tp, 0, 4), "opt:"))
}

// Unwraps an `"opt:..."` internal gradual type to its underlying non-nullable code (`"opt:i64"` -> `1`).
func xaTypOptInner(tp any) any {
	s := alSub(tp, 4, alLen(tp))
	if alEqual(s, "i64") {
		return 1
	} else {
		return s
	}
}

// Tests whether an internal gradual type represents a fixed-arity tuple (`"tup:..."`).
func xaTypIsTupP(tp any) any {
	return (stringp(tp) && (alLen(tp) >= 4) && alEqual(alSub(tp, 0, 4), "tup:"))
}

// Exact-integer and numeric widening of the mono pass's descriptors: `i64 <: int <: num` and `f64 <: num`
// hold one way only; signed 62..64-bit integer literals (`"i64b"`) widen to `i64`, `int`, and `num` (matching
// the `allowbig` codegen path) without matching non-numeric types or nominal newtypes.
func xaTypNumWidenOkP(t1 any, t2 any) any {
	if alEqual(t2, "num") {
		return (alEqual(t1, 1) ||
			alEqual(t1, "i64b") ||
			alEqual(t1, "int") ||
			alEqual(t1, "f64") ||
			alEqual(t1, "num"))
	} else if alEqual(t2, "int") {
		return (alEqual(t1, 1) || alEqual(t1, "i64b") || alEqual(t1, "int"))
	} else if alEqual(t2, 1) {
		return alEqual(t1, "i64b")
	} else {
		return nil
	}
}

// Gradual type compatibility predicate for non-optional base types: `any` matches all, structs/tuples match `vec`, and `list`/`pair` interoperate.
func xaTypCompatCoreP(t1 any, t2 any) any {
	if (alEqual(t1, 0) || alEqual(t2, 0)) {
		return true
	} else if alEqual(t1, t2) {
		return true
	} else if alTruthy(xaTypNumWidenOkP(t1, t2)) {
		return true
	} else if alTruthy(xaSymWidenOkP(t1, t2)) {
		return true
	} else if (alTruthy(xaTypRecCodeP(t1)) || alTruthy(xaTypRecCodeP(t2))) {
		return alAnd(xaTypMapLikeP(t1), func() any { return xaTypMapLikeP(t2) })
	} else if (alTruthy(xaTypIsVecnP(t1)) || alTruthy(xaTypIsVecnP(t2))) {
		return xaTypVecnCompatP(t1, t2)
	} else if (alTruthy(xaTypIsStructP(t1)) && alEqual(t2, "vec")) {
		return true
	} else if (alTruthy(xaTypIsTupP(t1)) && alEqual(t2, "vec")) {
		return true
	} else if (alEqual(t1, "vec") && alTruthy(xaTypIsTupP(t2))) {
		return true
	} else {
		return ((alEqual(t1, "list") && alEqual(t2, "pair")) || (alEqual(t1, "pair") && alEqual(t2, "list")))
	}
}

// Coarse gradual type compatibility predicate for the legacy mono pass: enforces `"nil"` vs non-nullable
// types while unwrapping `opt:` so flow-sensitive narrowing is enforced by `xa-gtyp-check-mod-lim`. Closed-union
// descriptors stay permissive here (one matching member suffices); `xa-gtyp-check-mod-lim` applies the precise rule.
func xaTypCompatP(t1 any, t2 any) any {
	if (alEqual(t1, 0) || alEqual(t2, 0)) {
		return true
	} else if (alEqual(t1, "nil") && alTruthy(xaNormOrDescP(t2))) {
		return xaTypNilOkSomeP(alTail(t2))
	} else if alTruthy(xaNormOrDescP(t2)) {
		return xaTypCompatIntoSomeP(alTail(t2), t1)
	} else if alTruthy(xaNormOrDescP(t1)) {
		return xaTypCompatSomeP(alTail(t1), t2)
	} else if (pairp(t2) && alEq(alHead(t2), alSym("opt"))) {
		return alOr(alEqual(t1, "nil"), func() any { return xaTypCompatP(t1, alTail(t2)) })
	} else if (pairp(t1) && alEq(alHead(t1), alSym("opt"))) {
		return xaTypCompatP(alTail(t1), t2)
	} else if alEqual(t1, "nil") {
		return alOr(
			alEqual(t2, "nil"),
			func() any {
				return alOr(
					alEqual(t2, "bool"),
					func() any {
						return alOr(alEqual(t2, "list"), func() any { return xaTypIsOptP(t2) })
					},
				)
			},
		)
	} else if alEqual(t2, "nil") {
		return nil
	} else if alEqual(t1, t2) {
		return true
	} else if (alTruthy(xaTypIsOptP(t1)) || alTruthy(xaTypIsOptP(t2))) {
		return xaTypCompatCoreP(
			func() any { if alTruthy(xaTypIsOptP(t1)) { return xaTypOptInner(t1) }; return t1 }(),
			func() any { if alTruthy(xaTypIsOptP(t2)) { return xaTypOptInner(t2) }; return t2 }(),
		)
	} else {
		return xaTypCompatCoreP(t1, t2)
	}
}

// Looks up a struct's `(field-count . field-types)` entry in `stypes`, adding `"struct:"` prefix if bare.
func xaTypStructRec(sname any, mod any) any {
	tt := xaCmodTyptbl(mod)
	if (tt == nil) {
		return nil
	} else {
		st := alHead(alTail(tt))
		if (st == nil) {
			return nil
		} else {
			hit := xaSbGetVal(sname, st)
			if (!(hit == nil)) {
				return hit
			} else if ((alLen(sname) >= 7) && alEqual(alSub(sname, 0, 7), "struct:")) {
				return nil
			} else {
				return xaSbGetVal(alCat("struct:", stringDowncase(sname)), st)
			}
		}
	}
}

// Looks up an ADT's metadata entry in `stypes`, normalizing bare or `"struct:"` keys to `"data:<name>"`.
func xaTypDataRec(dname any, mod any) any {
	tt := xaCmodTyptbl(mod)
	if (tt == nil) {
		return nil
	} else {
		st := alHead(alTail(tt))
		if (st == nil) {
			return nil
		} else {
			low := stringDowncase(dname)
			key := func() any {
				if ((alLen(low) >= 5) && alEqual(alSub(low, 0, 5), "data:")) {
					return low
				} else if ((alLen(low) >= 7) && alEqual(alSub(low, 0, 7), "struct:")) {
					return alCat("data:", alSub(low, 7, alLen(low)))
				} else {
					return alCat("data:", low)
				}
			}()
			return xaSbGetVal(key, st)
		}
	}
}

// Returns a struct's field count from `stypes`, or nil for unknown or negative-tagged ADT records.
func xaTypStructNf(sname any, mod any) any {
	rec := xaTypStructRec(sname, mod)
	if (rec == nil) {
		return nil
	} else if (alHead(rec) < 0) {
		return nil
	} else {
		return alHead(rec)
	}
}

// Verifies a struct has 1–6 fields and all are `f64`, qualifying it for unboxed raw-f64 layout.
func xaTypAllF64FieldsLoop(ftypes any, cnt any) any {
	if (ftypes == nil) {
		return ((cnt > 0) && (cnt <= 6))
	} else if (alEqual(alHead(ftypes), "f64") ||
		(alTruthy(xaNtCodeP(alHead(ftypes))) && alEqual(xaNtCodeCls(alHead(ftypes)), "f"))) {
		if (cnt >= 6) {
			return nil
		} else {
			return xaTypAllF64FieldsLoop(alTail(ftypes), (cnt + 1))
		}
	} else {
		return nil
	}
}

// Tests whether a field-type list qualifies for unboxed raw-f64 struct representation (1–6 `f64` fields).
func xaTypAllF64FieldsP(ftypes any) any {
	return xaTypAllF64FieldsLoop(ftypes, 0)
}

// Checks `" ?typmeta:"` in `stypes` to see if a struct/ADT is generic (generic types stay boxed).
func xaTypStypesGenericP(sname any, stypes any) any {
	if ((stringp(sname) == nil) || (stypes == nil)) {
		return nil
	} else {
		base := func() any { if ((alLen(sname) >= 7) && alEqual(alSub(sname, 0, 7), "struct:")) { return alSub(sname, 7, alLen(sname)) }; return stringDowncase(sname) }()
		hit := xaSbGetVal(alCat(" ?typmeta:", base), stypes)
		return ((!(hit == nil)) && (alHead(hit) > 0))
	}
}

// Reports whether a named struct/ADT in the module is parameterized, blocking raw unboxed struct lowering.
func xaTypStructGenericP(sname any, mod any) any {
	tt := xaCmodTyptbl(mod)
	if (tt == nil) {
		return nil
	} else {
		return xaTypStypesGenericP(sname, alHead(alTail(tt)))
	}
}

// Reports whether a non-generic struct uses the unboxed raw-f64 struct representation.
func xaTypStructAllF64P(st any, mod any) any {
	if ((stringp(st) == nil) || alTruthy(xaTypStructGenericP(st, mod))) {
		return nil
	} else {
		rec := xaTypStructRec(st, mod)
		if (rec == nil) {
			return nil
		} else if (alHead(rec) < 0) {
			return nil
		} else {
			return xaTypAllF64FieldsP(alTail(rec))
		}
	}
}

// Verifies a struct has 1–6 fields and all are `i64`, qualifying it for unboxed raw-i64 layout.
func xaTypAllI64FieldsLoop(ftypes any, cnt any) any {
	if (ftypes == nil) {
		return ((cnt > 0) && (cnt <= 6))
	} else if (alEqual(alHead(ftypes), 1) ||
		alEqual(alHead(ftypes), "i64") ||
		(alTruthy(xaNtCodeP(alHead(ftypes))) && alEqual(xaNtCodeCls(alHead(ftypes)), "i"))) {
		if (cnt >= 6) {
			return nil
		} else {
			return xaTypAllI64FieldsLoop(alTail(ftypes), (cnt + 1))
		}
	} else {
		return nil
	}
}

// Tests whether a field-type list qualifies for unboxed raw-i64 struct representation (1–6 `i64` fields).
func xaTypAllI64FieldsP(ftypes any) any {
	return xaTypAllI64FieldsLoop(ftypes, 0)
}

// Reports whether a non-generic struct uses the unboxed raw-i64 struct representation.
func xaTypStructAllI64P(st any, mod any) any {
	if ((stringp(st) == nil) || alTruthy(xaTypStructGenericP(st, mod))) {
		return nil
	} else {
		rec := xaTypStructRec(st, mod)
		if (rec == nil) {
			return nil
		} else if (alHead(rec) < 0) {
			return nil
		} else {
			return xaTypAllI64FieldsP(alTail(rec))
		}
	}
}

// Builtin gradual-type return table partition for tagged-fixnum (`1`) returning primitives by arity.
func xaTypBuiltinRetFix(hname any, argc any) any {
	if alEqual(argc, 0) {
		if (alEqual(hname, "ffi-null-ptr") || alEqual(hname, "sys-wall-seconds")) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(argc, 1) {
		if alTruthy(xaStrIn(
			hname,
			"fx-",
			"string-length",
			"char-code",
			"length",
			"vec-len",
			"len",
			"map-len",
			"pvec-len",
			"slice-len",
			"f64-vec-len",
			"i64-vec-len",
			"f32-vec-len",
			"i32-vec-len",
			"u8-vec-len",
			"u8-vec-sum",
			"strbuf-len",
			"ffi-alloc-buf",
			"ffi-secret-alloc",
			"ffi-handle-new",
			"ffi-handle-poison",
			"ffi-handle-free",
			"ffi-handle-valid-p",
			"ext-bytes-len",
			"mut-bytes-len",
			"i64-popcnt",
			"i64-ctz",
			"i64-clz",
		)) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(argc, 2) {
		if (alTruthy(xaWordPure2P(hname)) ||
			alTruthy(xaStrIn(
				hname,
				"fx-",
				"fx+",
				"fx*",
				"fx/",
				"fxmod",
				"fxand",
				"fxor",
				"fxxor",
				"fxshl",
				"fxshr",
				"char-code-at",
				"byte",
				"bytes-skip-ws",
				"bytes-scan-atom",
				"bytes-find-html-special",
				"slice-ref",
				"i32-vec-ref",
				"u8-vec-ref",
				"i64-vec-count-distinct-sel",
				"ffi-ptr-add",
				"ffi-read-i64",
				"ffi-read-i64-fx",
				"ffi-read-i32",
				"ffi-read-u32",
				"ffi-read-u32-be",
				"ffi-read-u8",
				"ffi-zeroize!",
				"ffi-handle-set",
				"ffi-handle-put",
				"ext-bytes-u8-at",
				"ext-bytes-u16-at",
				"ext-bytes-u32-at",
				"mut-bytes-u8-at",
				"mut-bytes-u16-at",
				"mut-bytes-u32-at",
			))) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(argc, 3) {
		if alTruthy(xaStrIn(
			hname,
			"string-find",
			"bytes-find-byte",
			"bytes-crc32c",
			"u8-vec-find",
			"ffi-write-bytes",
			"adler32-combine",
			"bytes-find-json-special",
			"bytes-skip-json-ws",
			"ffi-find-json-special",
			"ffi-skip-json-ws",
			"sys-fd-read-ptr",
			"sys-fd-read-exact-ptr",
			"sys-fd-write-ptr",
			"ffi-memcpy",
			"ffi-memset",
			"ffi-write-f64-vec",
			"ffi-write-i64-vec",
		)) {
			return 1
		} else {
			return 0
		}
	} else if alEqual(argc, 4) {
		if alTruthy(xaStrIn(
			hname,
			"bytes-find-byte-in",
			"sys-fd-write-bytes",
			"crc32c-u8-vec",
			"crc32c-str",
			"crc32-ieee-u8-vec",
			"crc32-ieee-str",
			"adler32-update",
			"ffi-write-leb128",
			"ffi-write-zigzag",
			"ffi-write-i64-dec",
			"ext-bytes-crc32c",
			"ext-bytes-cmp-str-range",
		)) {
			return 1
		} else {
			return 0
		}
	} else if (alEqual(argc, 5) &&
		alTruthy(xaStrIn(
			hname,
			"ffi-copy-at",
			"ffi-parse-i64-to",
			"ffi-parse-f64-to",
			"ffi-read-leb128-to",
			"ffi-read-zigzag-to",
			"ffi-read-zigzag-array",
			"ffi-write-zigzag-from",
			"ffi-write-zigzag-array",
		))) {
		return 1
	} else if (alEqual(argc, 6) && alEqual(hname, "ffi-scan-copy-json-str")) {
		return 1
	} else {
		return 0
	}
}

// Builtin gradual-type return table partition for boolean (`"bool"`) predicates and comparisons by arity.
func xaTypBuiltinRetBool(hname any, argc any) any {
	if (alEqual(argc, 3) &&
		alTruthy(xaStrIn(hname, "bytes-span-eq", "ffi-span-eq", "ext-bytes-eq-str-at"))) {
		return "bool"
	} else if (alEqual(argc, 5) && alTruthy(xaStrIn(hname, "ffi-memeq", "ext-bytes-f32-certify-slab"))) {
		return "bool"
	} else if alEqual(argc, 1) {
		if alTruthy(xaStrIn(
			hname,
			"null",
			"not",
			"pairp",
			"numberp",
			"integerp",
			"fixnump",
			"stringp",
			"symbolp",
			"vecp",
			"pvecp",
			"mapp",
			"pidp",
			"slicep",
			"f64p",
			"i64-vecp",
			"f64-vecp",
			"f32-vecp",
			"i32-vecp",
			"u8-vecp",
			"strbufp",
			"ext-bytes-p",
			"mut-bytes-p",
			"functionp",
			"futurep",
			"unix-close",
			"ffi-ptr-null?",
			"shm-ring-close",
			"secret-slot-live-p",
		)) {
			return "bool"
		} else {
			return 0
		}
	} else if alEqual(argc, 2) {
		if alTruthy(xaStrIn(
			hname,
			"eq",
			"equal",
			"map-has",
			"has",
			"slice-eq",
			"ext-bytes-eq",
			"unix-write",
			"fx<",
			"fx>",
			"fx<=",
			"fx>=",
			"fx=",
			"f64<",
			"f64>",
			"f64=",
			"<",
			">",
			"<=",
			">=",
			"=",
		)) {
			return "bool"
		} else {
			return 0
		}
	} else if (alEqual(argc, 5) && alEqual(hname, "u8-vec-eq-range")) {
		return "bool"
	} else {
		return 0
	}
}

// Builtin gradual-type return table partition for string (`"str"`) primitives by arity.
func xaTypBuiltinRetStr(hname any, argc any) any {
	if alTruthy(xaStrIn(hname, "string-append", "cat")) {
		return "str"
	} else if alEqual(argc, 1) {
		if alTruthy(xaStrIn(
			hname,
			"string-downcase",
			"number-to-string",
			"sha256",
			"symbol-to-string",
			"slice-to-string",
			"f64->str",
			"bytes-concat",
			"str",
			"mmap-file",
			"strbuf-to-str",
		)) {
			return "str"
		} else {
			return 0
		}
	} else if alEqual(argc, 2) {
		if alTruthy(xaStrIn(hname, "hmac-sha256", "string-ref", "ffi-read-str")) {
			return "str"
		} else {
			return 0
		}
	} else if alEqual(argc, 3) {
		if alTruthy(xaStrIn(hname, "substring", "sub", "bytes-from-tvec", "ext-bytes-to-str")) {
			return "str"
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Infers the gradual return type of a builtin call at a given arity across scalar, typed-vec, map, slice, and pid ops.
func xaTypBuiltinRet(hname any, argc any) any {
	fx_2 := xaTypBuiltinRetFix(hname, argc)
	if (!(alEqual(fx_2, 0))) {
		return fx_2
	} else {
		bl := xaTypBuiltinRetBool(hname, argc)
		if (!(alEqual(bl, 0))) {
			return bl
		} else {
			sr := xaTypBuiltinRetStr(hname, argc)
			if (!(alEqual(sr, 0))) {
				return sr
			} else if (alEqual(argc, 2) &&
				alTruthy(xaStrIn(hname, "ffi-read-u64-be", "ext-bytes-i64-at", "ext-bytes-u64-at", "mut-bytes-i64-at"))) {
				return "int"
			} else if ((alEqual(argc, 1) && alTruthy(xaStrIn(hname, "ext-bytes-from-str", "ffi-ext-bytes-wrap"))) ||
				(alEqual(argc, 3) && alEqual(hname, "ext-bytes-slice"))) {
				return "ext-bytes"
			} else if ((alEqual(argc, 3) &&
					alTruthy(xaStrIn(
						hname,
						"mut-bytes-set-u8!",
						"mut-bytes-set-u16!",
						"mut-bytes-set-u32!",
						"mut-bytes-set-i64!",
					))) ||
				(alEqual(argc, 4) && alEqual(hname, "mut-bytes-fill!")) ||
				(alEqual(argc, 5) && alEqual(hname, "mut-bytes-copy-from!")) ||
				(alEqual(argc, 6) && alEqual(hname, "mut-bytes-swizzle4!")) ||
				(alEqual(argc, 9) &&
					alTruthy(xaStrIn(
						hname,
						"mut-bytes-color-conv!",
						"mut-bytes-png-unfilter-row!",
						"mut-bytes-yuv420-to-rgba!",
					)))) {
				return "mut-bytes"
			} else if ((alEqual(argc, 1) && alTruthy(xaStrIn(hname, "strbuf-new", "strbuf-clear!"))) ||
				alTruthy(xaStrbufUpdateP(hname, argc))) {
				return "strbuf"
			} else if ((alEqual(argc, 1) &&
					alTruthy(xaStrIn(
						hname,
						"f64",
						"f64sqrt",
						"f64-floor",
						"f64-ceil",
						"f64-trunc",
						"f64-vec-sum",
						"f32-vec-sum",
					))) ||
				(alEqual(argc, 2) &&
					alTruthy(xaStrIn(
						hname,
						"f64+",
						"f64-",
						"f64*",
						"f64/",
						"f64-vec-ref",
						"f64-vec-dot",
						"f32-vec-ref",
						"f32-vec-dot",
						"ffi-read-f64",
						"ffi-read-f32",
					))) ||
				(alEqual(argc, 3) && alTruthy(xaStrIn(hname, "ffi-f64-dot-ptr", "f64-vec-dot-sel"))) ||
				(alEqual(argc, 4) &&
					alTruthy(xaStrIn(hname, "f64-vec-mask-dot", "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at"))) ||
				(alEqual(argc, 5) && alEqual(hname, "f32-vec-dot-at"))) {
				return "f64"
			} else if ((alEqual(argc, 1) && alEqual(hname, "f64-vec-from-list")) ||
				(alEqual(argc, 2) && alTruthy(xaStrIn(hname, "f64-vec-add", "f64-vec-mul", "f64-vec-scale"))) ||
				(alEqual(argc, 2) && alEqual(hname, "ffi-read-f64-vec")) ||
				(alEqual(argc, 3) &&
					alTruthy(xaStrIn(
						hname,
						"f64-vec-axpy",
						"f64-vec-set",
						"f64-vec-mul-add1",
						"ffi-read-f64-vec-into!",
						"fd-mmap-read-f64-vec",
						"bytes-to-f64-vec",
					))) ||
				(alEqual(argc, 5) && alEqual(hname, "f64-vec-scatter-add")) ||
				(alEqual(argc, 8) && alEqual(hname, "f32-vec-dot-batch")) ||
				(alEqual(argc, 9) && alEqual(hname, "ext-bytes-f32-dot-batch")) ||
				(alEqual(argc, 7) && alTruthy(xaStrIn(hname, "f32-vec-dot-rows", "f64-beam-merge"))) ||
				(alEqual(argc, 10) && alTruthy(xaStrIn(hname, "f32-beam-step", "f32-beam-search"))) ||
				(alEqual(argc, 6) && alTruthy(xaStrIn(hname, "u8-vec-hamming-rows", "u8-vec-adc-rows"))) ||
				(alEqual(argc, 4) && alTruthy(xaStrIn(hname, "f64-beam-reset", "ext-bytes-f32-beam-search"))) ||
				(alEqual(argc, 2) && alEqual(hname, "f64-beam-pop")) ||
				(alEqual(argc, 3) && alEqual(hname, "f64-beam-sort"))) {
				return "f64-vec"
			} else if ((alEqual(argc, 1) && alEqual(hname, "f32-vec-from-list")) ||
				(alEqual(argc, 2) && alTruthy(xaStrIn(hname, "f32-vec-make", "f32-vec-add", "f32-vec-scale"))) ||
				(alEqual(argc, 3) &&
					alTruthy(xaStrIn(hname, "f32-vec-set", "fd-mmap-read-f32-vec", "bytes-to-f32-vec")))) {
				return "f32-vec"
			} else if ((alEqual(argc, 2) && alEqual(hname, "i64-vec-make")) ||
				(alEqual(argc, 1) && alEqual(hname, "i64-vec-from-list")) ||
				(alEqual(argc, 2) && alEqual(hname, "ffi-read-i64-vec")) ||
				(alEqual(argc, 3) &&
					alTruthy(xaStrIn(hname, "i64-vec-set", "fd-mmap-read-i64-vec", "bytes-to-i64-vec"))) ||
				(alEqual(argc, 4) &&
					alTruthy(xaStrIn(hname, "i32-vec-hist", "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))) ||
				(alEqual(argc, 7) && alEqual(hname, "i64-vec-jpeg-fdct8x8"))) {
				return "i64-vec"
			} else if ((alEqual(argc, 1) && alEqual(hname, "i32-vec-from-list")) ||
				(alEqual(argc, 2) && alTruthy(xaStrIn(hname, "i32-vec-make", "i32-vec-add"))) ||
				(alEqual(argc, 3) &&
					alTruthy(xaStrIn(hname, "i32-vec-set", "fd-mmap-read-i32-vec", "bytes-to-i32-vec"))) ||
				(alEqual(argc, 4) && alEqual(hname, "i32-vec-filter-sel")) ||
				(alEqual(argc, 5) &&
					alTruthy(xaStrIn(hname, "i32-vec-filter-range", "f64-vec-filter-sel", "i32-vec-jpeg-idct8x8"))) ||
				(alEqual(argc, 6) && alEqual(hname, "i32-vec-vp8l-xform")) ||
				(alEqual(argc, 7) && alTruthy(xaStrIn(hname, "i32-vec-pack-cond", "i32-vec-argon2-fill-block"))) ||
				(alEqual(argc, 8) && alEqual(hname, "u8-vec-resample-h")) ||
				(alEqual(argc, 10) && alEqual(hname, "f32-vec-rng-select"))) {
				return "i32-vec"
			} else if ((alEqual(argc, 1) && alEqual(hname, "u8-vec-from-list")) ||
				(alEqual(argc, 2) &&
					alTruthy(xaStrIn(hname, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes"))) ||
				(alEqual(argc, 3) &&
					alTruthy(xaStrIn(
						hname,
						"u8-vec-set",
						"u8-vec-set-u16",
						"u8-vec-set-u32",
						"u8-vec-set-u56",
						"fd-mmap-read-u8",
					))) ||
				(alEqual(argc, 4) && alEqual(hname, "u8-vec-fill")) ||
				(alEqual(argc, 5) &&
					alTruthy(xaStrIn(hname, "i32-vec-mask-range", "u8-vec-copy-str-2d", "u8-vec-copy"))) ||
				(alEqual(argc, 6) &&
					alTruthy(xaStrIn(hname, "f64-vec-mask-filter", "u8-vec-lut256", "u8-vec-swizzle4", "u8-vec-vp8-lpf"))) ||
				(alEqual(argc, 7) && alTruthy(xaStrIn(hname, "u8-vec-deinterleave", "u8-vec-interleave"))) ||
				(alEqual(argc, 8) &&
					alTruthy(xaStrIn(hname, "u8-vec-blit-2d", "u8-vec-byte-op", "u8-vec-macc-u8", "u8-vec-resample-v16"))) ||
				(alEqual(argc, 9) && alEqual(hname, "u8-vec-png-unfilter-row"))) {
				return "u8-vec"
			} else if (alEqual(argc, 2) && alEqual(hname, "ffi-read-cstr")) {
				return "opt:str"
			} else if (alEqual(argc, 1) && alTruthy(xaStrIn(hname, "string-to-symbol", "slice-to-symbol", "sym"))) {
				return "sym"
			} else if (alEqual(argc, 3) && alEqual(hname, "slice")) {
				return "slice"
			} else if ((alEqual(argc, 0) && alEqual(hname, "make-map")) ||
				(alEqual(argc, 1) && alEqual(hname, "map-from-pairs")) ||
				(alEqual(argc, 2) && alTruthy(xaStrIn(hname, "map-del", "del", "map-merge"))) ||
				(alEqual(argc, 3) && alEqual(hname, "map-put"))) {
				return "map"
			} else if ((alEqual(argc, 0) && alEqual(hname, "pvec-empty")) ||
				(alEqual(argc, 2) && alEqual(hname, "pvec-push")) ||
				(alEqual(argc, 3) && alEqual(hname, "pvec-set"))) {
				return "pvec"
			} else if (alTruthy(xaStrIn(
					hname,
					"vec",
					"__xa_par_vec",
					"xa-jit-sandbox",
					"xa-jit-sandbox-stats",
					"xa-jit-sandbox-isolated",
				)) ||
				(alEqual(argc, 1) && alEqual(hname, "try-parse-lisp")) ||
				(alEqual(argc, 2) && alEqual(hname, "pmap-vec")) ||
				(alEqual(argc, 1) && alEqual(hname, "__xa_par_run")) ||
				(alEqual(argc, 3) && alEqual(hname, "vec-set"))) {
				return "vec"
			} else if ((alEqual(argc, 0) && alEqual(hname, "self")) ||
				(alEqual(argc, 2) && alTruthy(xaStrIn(hname, "spawn", "make-pid")))) {
				return "pid"
			} else {
				return xaWordRetType(hname, argc)
			}
		}
	}
}

