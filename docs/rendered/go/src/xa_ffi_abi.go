// [Alien pure view (go) | 212 fns, 0 structs | 1 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Construct a normalized extern-c declaration record: (extern-c alien-name c-sym params-typed ret-type).
func xaFfiMkExtern(alienName any, cSym any, paramsTyped any, retType any) any {
	return []any{alSym("extern-c"), alienName, cSym, paramsTyped, retType}
}

// Construct a normalized export-c declaration record: (export-c c-sym alien-fn params-typed ret-type [on-error]).
func xaFfiMkExport(cSym any, alienFn any, paramsTyped any, retType any) any {
	return []any{alSym("export-c"), cSym, alienFn, paramsTyped, retType}
}

// Construct a normalized export-c declaration record with an optional non-zero integer error sentinel at slot 5.
func xaFfiMkExportErr(cSym any, alienFn any, paramsTyped any, retType any, onError any) any {
	if ((onError == nil) || alEqual(onError, 0)) {
		return []any{alSym("export-c"), cSym, alienFn, paramsTyped, retType}
	} else {
		return []any{alSym("export-c"), cSym, alienFn, paramsTyped, retType, onError}
	}
}

// Return the Alien-side binding name of an extern-c declaration.
func xaFfiExtAlienName(d any) any {
	return nth(1, d)
}

// Return the logical C linker symbol name of an extern-c declaration.
func xaFfiExtCSym(d any) any {
	return nth(2, d)
}

// Return the typed parameter list ((name . ffi-ty) ...) of an extern-c declaration.
func xaFfiExtParams(d any) any {
	return nth(3, d)
}

// Return the FFI return type string of an extern-c declaration.
func xaFfiExtRet(d any) any {
	return nth(4, d)
}

// Return the logical C linker symbol name of an export-c declaration.
func xaFfiExpCSym(d any) any {
	return nth(1, d)
}

// Return the target Alien function name of an export-c declaration.
func xaFfiExpAlienFn(d any) any {
	return nth(2, d)
}

// Return the typed parameter list ((name . ffi-ty) ...) of an export-c declaration.
func xaFfiExpParams(d any) any {
	return nth(3, d)
}

// Return the FFI return type string of an export-c declaration.
func xaFfiExpRet(d any) any {
	return nth(4, d)
}

// Return the compile-time integer error sentinel of an export-c declaration (default 0).
func xaFfiExpOnError(d any) any {
	t5 := alTail(alTail(alTail(alTail(alTail(d)))))
	if pairp(t5) {
		return alHead(t5)
	} else {
		return 0
	}
}

// Check whether an ASCII byte code is a valid C identifier leading character (`A-Z`, `a-z`, `_`).
func xaFfiCIdentStartP(c any) any {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || (c == 95))
}

// Check whether an ASCII byte code is a valid C identifier continuation character (`A-Z`, `a-z`, `0-9`, `_`).
func xaFfiCIdentContP(c any) any {
	return alOr(xaFfiCIdentStartP(c), func() any { return ((c >= 48) && (c <= 57)) })
}

// Tail-recursively verify every character in `s` from index `i` to `n` is a valid C identifier continuation.
func xaFfiCIdentLoop(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaFfiCIdentContP(alAt(s, i))) {
		return xaFfiCIdentLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Return true when `s` is a non-empty string matching `^[A-Za-z_][A-Za-z0-9_]*$`.
func xaFfiCIdentP(s any) any {
	if ((stringp(s) == nil) || (alLen(s) == 0)) {
		return nil
	} else if alTruthy(xaFfiCIdentStartP(alAt(s, 0))) {
		return xaFfiCIdentLoop(s, 1, alLen(s))
	} else {
		return nil
	}
}

// Return the first internal linker namespace matched by a C symbol spelling, or nil.
func xaFfiInternalSymPrefix(s any, prefixes any) any {
	if (prefixes == nil) {
		return nil
	} else {
		p := alHead(prefixes)
		if ((alLen(s) >= alLen(p)) && alEqual(alSub(s, 0, alLen(p)), p)) {
			return p
		} else {
			return xaFfiInternalSymPrefix(s, alTail(prefixes))
		}
	}
}

// Keep foreign declarations distinct from backend/runtime symbols, including after target mangling; a symbol in the
// rt_/xa_/acr_ runtime namespaces also names that namespace in the diagnostic.
func xaFfiCheckCSymbolNamespace(s any) any {
	p := xaFfiInternalSymPrefix(
		s,
		[]any{
			"__alien_",
			"__xa_",
			"rt_",
			"xfn_",
			"xclo_",
			"xstr_",
			"xsym_",
			"xsymn_",
			"xbig_",
			"xbign_",
			"xen_",
			"xq_",
		},
	)
	ip := xaFfiInternalPrefix(s)
	if (p == nil) {
		return true
	} else if (ip == nil) {
		panic(alCat("FFI error: C symbol uses reserved internal prefix ", alCat(p, alCat(": ", s))))
	} else {
		panic(alCat("FFI error: C symbol uses reserved internal prefix ", alCat(p, alCat(": ", alCat(s, alCat(" (the internal runtime namespace ", alCat(ip, ")")))))))
	}
}

// Return true when `--lib-prefix` is empty or a valid C identifier.
func xaFfiLibPrefixValidP(pfx any) any {
	return alAnd(
		stringp(pfx),
		func() any {
			return alOr((alLen(pfx) == 0), func() any { return xaFfiCIdentP(pfx) })
		},
	)
}

// Tail-recursively compute the length of a proper list, returning -1 for improper lists.
func xaFfiListLenLoop(xs any, n any) any {
	if (xs == nil) {
		return n
	} else if pairp(xs) {
		return xaFfiListLenLoop(alTail(xs), alWrap((n + 1)))
	} else {
		return -1
	}
}

// Return the length of proper list `xs`, or -1 if `xs` is improper.
func xaFfiListLen(xs any) any {
	return xaFfiListLenLoop(xs, 0)
}

// Test whether string `s` appears in string list `xs`.
func xaFfiStrInP(s any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xaFfiStrInP(s, alTail(xs))
	}
}

// Normalize an FFI type token to its ABI spelling, including `int` as an alias for `i64`.
func xaFfiTypeTok(x any) any {
	ty := func() any {
		if symbolp(x) {
			return stringDowncase(alStr(x))
		} else if stringp(x) {
			return stringDowncase(x)
		} else {
			return nil
		}
	}()
	if alEqual(ty, "int") {
		return "i64"
	} else {
		return ty
	}
}

// Return true when `ty` is in the closed atomic FFI parameter type subset (excludes `void` and `c-fn`).
func xaFfiAtomicParamTypeValidP(ty any) any {
	return (stringp(ty) &&
		(alEqual(ty, "i64") ||
			alEqual(ty, "u64") ||
			alEqual(ty, "i32") ||
			alEqual(ty, "u32") ||
			alEqual(ty, "f64") ||
			alEqual(ty, "f32") ||
			alEqual(ty, "bool") ||
			alEqual(ty, "c-ptr") ||
			alEqual(ty, "c-str") ||
			alEqual(ty, "c-bytes") ||
			alEqual(ty, "c-mut-bytes")))
}

// Return true when `ty` is a valid FFI parameter type (atomic or structured `c-fn` callback).
func xaFfiParamTypeValidP(ty any) any {
	return alOr(xaFfiAtomicParamTypeValidP(ty), func() any { return xaFfiCFnTyP(ty) })
}

// Return true when `ty` is in the closed FFI return type subset (excludes `c-str` and `c-fn`).
func xaFfiRetTypeValidP(ty any) any {
	return (stringp(ty) &&
		(alEqual(ty, "i64") ||
			alEqual(ty, "u64") ||
			alEqual(ty, "i32") ||
			alEqual(ty, "u32") ||
			alEqual(ty, "f64") ||
			alEqual(ty, "f32") ||
			alEqual(ty, "bool") ||
			alEqual(ty, "c-ptr") ||
			alEqual(ty, "void")))
}

// Return the parameter list `((name . ffi-ty) ...)` of a structured `(c-fn ...)` type AST.
func xaFfiCFnParams(fty any) any {
	return nth(1, fty)
}

// Return the return type string of a structured `(c-fn ...)` type AST.
func xaFfiCFnRet(fty any) any {
	return nth(2, fty)
}

// Return true when raw S-expression `x` has head symbol `c-fn` (case-insensitive).
func xaFfiRawCFnFormP(x any) any {
	return (pairp(x) && symbolp(alHead(x)) && alEqual(stringDowncase(alStr(alHead(x))), "c-fn"))
}

// Return true when FFI type `ty` is passed/returned in a floating-point register (`f64` or `f32`).
func xaFfiTypeIsFprP(ty any) any {
	return (stringp(ty) && (alEqual(ty, "f64") || alEqual(ty, "f32")))
}

// Map an FFI boundary type (atomic string or `c-fn`) to its gradual-type normal form. Only `i32`/`u32` values always
// fit the 61-bit fixnum `1` (int/i64); `i64`, `u64`, `c-ptr` and `c-fn` words marshal to a BigInt outside
// [-2^60, 2^60-1], so they normalize to `0` (any) and never get a fixnum guard; else `"f64"`, `"bool"`, `"str"`.
func xaFfiTypeToAlienNorm(ty any) any {
	if alTruthy(xaFfiCFnTyP(ty)) {
		return 0
	} else if (alEqual(ty, "i32") || alEqual(ty, "u32")) {
		return 1
	} else if (alEqual(ty, "f64") || alEqual(ty, "f32")) {
		return "f64"
	} else if alEqual(ty, "bool") {
		return "bool"
	} else if (alEqual(ty, "c-str") || alEqual(ty, "c-bytes")) {
		return "str"
	} else if alEqual(ty, "c-mut-bytes") {
		return "mut-bytes"
	} else {
		return 0
	}
}

// Extract the lowercased atomic raw type symbol string from `raw-ty`, or nil if absent/compound.
func xaFfiRawTypeAtom(rawTy any) any {
	if (rawTy == nil) {
		return nil
	} else if symbolp(rawTy) {
		return stringDowncase(alStr(rawTy))
	} else if stringp(rawTy) {
		return stringDowncase(rawTy)
	} else {
		return nil
	}
}

// Check exact §3.2 Alien type compatibility between an FFI boundary type and an Alien param/return annotation. `any`,
// unannotated, and exact `int` (`norm-ty = "int"`) targets carry the full 64-bit range of `i64`/`u64`/`c-ptr` (BigInt
// outside the fixnum range); `i64` and `fixnum` (`norm-ty = 1`) are the 61-bit checked form, rejected for `u64`/`c-ptr`.
func xaFfiAlienTypeCompatP(ffiTy any, normTy any, rawTy any, isRetP any) any {
	ratom := xaFfiRawTypeAtom(rawTy)
	if (alTruthy(isRetP) && alEqual(ffiTy, "void")) {
		return true
	} else if (alEqual(normTy, 0) && ((ratom == nil) || alEqual(ratom, "any"))) {
		return true
	} else if alEqual(ffiTy, "i64") {
		return ((alEqual(normTy, 1) || alEqual(normTy, "int")) &&
			((ratom == nil) || alEqual(ratom, "int") || alEqual(ratom, "i64") || alEqual(ratom, "fixnum")))
	} else if (alEqual(ffiTy, "u64") || alEqual(ffiTy, "c-ptr")) {
		return (alEqual(normTy, "int") && ((ratom == nil) || alEqual(ratom, "int")))
	} else if (alEqual(ffiTy, "i32") || alEqual(ffiTy, "u32")) {
		return ((alEqual(normTy, 1) || alEqual(normTy, "int")) &&
			((ratom == nil) || alEqual(ratom, "i64") || alEqual(ratom, "int") || alEqual(ratom, "fixnum")))
	} else if (alEqual(ffiTy, "f64") || alEqual(ffiTy, "f32")) {
		return alEqual(normTy, "f64")
	} else if alEqual(ffiTy, "bool") {
		return alEqual(normTy, "bool")
	} else if (alEqual(ffiTy, "c-str") || alEqual(ffiTy, "c-bytes")) {
		return alEqual(normTy, "str")
	} else if alEqual(ffiTy, "c-mut-bytes") {
		return alEqual(normTy, "mut-bytes")
	} else {
		return nil
	}
}

// Parse and validate a structured `(c-fn ((p0 ty0) ...) -> ret-ty)` callback type (non-nested atomic members only in v2.0).
func xaFfiParseCFnType(raw any, ctx any) any {
	if ((pairp(raw) == nil) || (!(xaFfiListLen(raw) == 4))) {
		panic(alCat("FFI error in ", alCat(ctx, ": c-fn type requires (c-fn ((p0 ty0) ...) -> ret-ty)")))
	} else {
		rawPs := nth(1, raw)
		arrow := nth(2, raw)
		rawRet := nth(3, raw)
		if (xaFfiListLen(rawPs) < 0) {
			panic(alCat("FFI error in ", alCat(ctx, ": c-fn parameter list must be a proper list")))
		} else if (xaFfiListLen(rawPs) > 16) {
			panic(alCat("FFI error in ", alCat(ctx, ": c-fn has too many parameters (max 16)")))
		} else if ((symbolp(arrow) == nil) || (!(alEqual(alStr(arrow), "->")))) {
			panic(alCat("FFI error in ", alCat(ctx, ": c-fn expected -> before return type")))
		} else if alTruthy(xaFfiRawCFnFormP(rawRet)) {
			panic(alCat("FFI error in ", alCat(ctx, ": nested c-fn return types are not supported in v2.0")))
		} else {
			ps := xaFfiParseParamsLoopOpts(rawPs, nil, nil, alCat(ctx, " c-fn"), nil, true)
			rty := xaFfiTypeTok(rawRet)
			if (alEqual(rty, "c-str") || alEqual(rty, "c-bytes") || alEqual(rty, "c-mut-bytes")) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": ", alCat(rty, " is param-only and disallowed as c-fn return type")))))
			} else if (xaFfiRetTypeValidP(rty) == nil) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": invalid c-fn return type ", alStr(rawRet)))))
			} else {
				return []any{alSym("c-fn"), ps, rty}
			}
		}
	}
}

// Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)`, optionally allowing `c-fn`.
func xaFfiParseParamsLoopOpts(ps any, seen any, acc any, ctx any, allowCfn any, inCfn any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		if ((pairp(p) == nil) || (!(xaFfiListLen(p) == 2)) || (symbolp(alHead(p)) == nil)) {
			panic(alCat("FFI error in ", alCat(ctx, ": parameter must be (name type)")))
		} else {
			pnm := alStr(alHead(p))
			rawTy := nth(1, p)
			if alTruthy(xaFfiStrInP(pnm, seen)) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": duplicate parameter name ", pnm))))
			} else if alTruthy(xaFfiRawCFnFormP(rawTy)) {
				if alTruthy(inCfn) {
					panic(alCat("FFI error in ", alCat(ctx, ": nested c-fn callback types are not supported in v2.0")))
				} else if (allowCfn == nil) {
					panic(alCat("FFI error in ", alCat(ctx, ": c-fn callback types are only allowed in extern-c parameters in v2.0")))
				} else {
					cfn := xaFfiParseCFnType(rawTy, ctx)
					return xaFfiParseParamsLoopOpts(
						alTail(ps),
						alCons(pnm, seen),
						alCons(alCons(pnm, cfn), acc),
						ctx,
						allowCfn,
						inCfn,
					)
				}
			} else {
				ty := xaFfiTypeTok(rawTy)
				if alEqual(ty, "void") {
					panic(alCat("FFI error in ", alCat(ctx, ": void is only allowed as a return type")))
				} else if ((alEqual(ty, "c-bytes") || alEqual(ty, "c-mut-bytes")) &&
					(alTruthy(allowCfn) || alTruthy(inCfn))) {
					panic(alCat("FFI error in ", alCat(ctx, alCat(": ", alCat(ty, " is only supported in export-c parameters in v1")))))
				} else if (xaFfiAtomicParamTypeValidP(ty) == nil) {
					panic(alCat("FFI error in ", alCat(ctx, alCat(": invalid FFI parameter type ", alStr(rawTy)))))
				} else {
					return xaFfiParseParamsLoopOpts(
						alTail(ps),
						alCons(pnm, seen),
						alCons(alCons(pnm, ty), acc),
						ctx,
						allowCfn,
						inCfn,
					)
				}
			}
		}
	}
}

// Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)` (atomic types only).
func xaFfiParseParamsLoop(ps any, seen any, acc any, ctx any) any {
	return xaFfiParseParamsLoopOpts(ps, seen, acc, ctx, nil, nil)
}

// Return true when downcased name `low` is a special form, a definition or reader form, or a reserved keyword (`if`,
// `let`, `quote`, `lambda`, `setq`, `while`, `def`, `defmacro`, `match`, `fn`, ...): such a form is dispatched before
// any call, so an extern-c binding of that name could never be called.
func xaFfiSpecialFormNameP(low any) any {
	return xaFfiStrInP(
		low,
		[]any{
			"quote",
			"quasiquote",
			"unquote",
			"unquote-splicing",
			"if",
			"cond",
			"case",
			"match",
			"recv-match",
			"let",
			"let*",
			"par-let",
			"mv-let",
			"bind",
			"lambda",
			"fn",
			"progn",
			"and",
			"or",
			"def",
			"def-",
			"defun",
			"defun-local",
			"defmacro",
			"struct",
			"defstruct",
			"data",
			"module",
			"import",
			"export",
			"setq",
			"defvar",
			"while",
			"with-arena",
			"catch-return",
			"return-val",
			"values",
			"future",
			"->>",
			"extern-c",
			"export-c",
			"ffi-callback",
		},
	)
}

// Parse and validate a top-level `(extern-c alien-name "c_sym" ((p0 ty0) ...) -> ret-ty)` form.
func xaFfiParseExtern(form any) any {
	if ((pairp(form) == nil) || (!(xaFfiListLen(form) == 6))) {
		panic("FFI error: extern-c requires (extern-c alien-name \"c_sym\" ((p0 ty0) ...) -> ret-ty)")
	} else {
		anameSym := nth(1, form)
		cSym := nth(2, form)
		rawPs := nth(3, form)
		arrow := nth(4, form)
		rawRet := nth(5, form)
		if ((symbolp(anameSym) == nil) || (anameSym == nil) || alEq(anameSym, true)) {
			panic("FFI error: extern-c alien-name must be a non-reserved symbol")
		} else if alEqual(stringDowncase(alStr(anameSym)), "ffi-callback") {
			panic("FFI error: extern-c alien-name ffi-callback is a reserved form")
		} else if alTruthy(xaFfiSpecialFormNameP(stringDowncase(alStr(anameSym)))) {
			panic(alCat("FFI error: extern-c alien-name ", alCat(alStr(anameSym), " is a special form or reserved keyword (the form would shadow every call)")))
		} else if alTruthy(func() any {
			low := stringDowncase(alStr(anameSym))
			return ((alLen(low) >= 5) && alEqual(alSub(low, 0, 5), "__xa_"))
		}()) {
			panic(alCat("FFI error: extern-c alien-name cannot start with __xa_: ", alStr(anameSym)))
		} else if (xaFfiCIdentP(cSym) == nil) {
			panic(alCat("FFI error: extern-c C symbol must be a valid C identifier: ", alStr(cSym)))
		} else if (xaFfiListLen(rawPs) < 0) {
			panic(alCat("FFI error in extern-c ", alCat(alStr(anameSym), ": parameter list must be a proper list")))
		} else if (xaFfiListLen(rawPs) > 16) {
			panic(alCat("FFI error in extern-c ", alCat(alStr(anameSym), alCat(": too many parameters (", alCat(alStr(xaFfiListLen(rawPs)), ", max 16)")))))
		} else if ((symbolp(arrow) == nil) || (!(alEqual(alStr(arrow), "->")))) {
			panic(alCat("FFI error in extern-c ", alCat(alStr(anameSym), ": expected -> before return type")))
		} else if alTruthy(xaFfiRawCFnFormP(rawRet)) {
			panic(alCat("FFI error in extern-c ", alCat(alStr(anameSym), ": c-fn is not allowed as a return type in v2.0")))
		} else {
			_ns := xaFfiCheckCSymbolNamespace(cSym)
			ctx := alCat("extern-c ", alStr(anameSym))
			params := xaFfiParseParamsLoopOpts(rawPs, nil, nil, ctx, true, nil)
			rty := xaFfiTypeTok(rawRet)
			if (alEqual(rty, "c-str") || alEqual(rty, "c-bytes") || alEqual(rty, "c-mut-bytes")) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": ", alCat(rty, " is param-only and disallowed as return type in v1")))))
			} else if (xaFfiRetTypeValidP(rty) == nil) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": invalid FFI return type ", alStr(rawRet)))))
			} else {
				return xaFfiMkExtern(alStr(anameSym), cSym, params, rty)
			}
		}
	}
}

// Return true when FFI return type `rty` supports a custom integer/pointer `:on-error` sentinel.
func xaFfiOnErrorRetValidP(rty any) any {
	return (stringp(rty) &&
		(alEqual(rty, "i64") ||
			alEqual(rty, "u64") ||
			alEqual(rty, "i32") ||
			alEqual(rty, "u32") ||
			alEqual(rty, "c-ptr")))
}

// Return true when integer `v` fits in the exact signed or unsigned range of FFI return type `rty`.
func xaFfiOnErrorInRangeP(rty any, v any) any {
	if alEqual(rty, "i32") {
		return ((v >= -2147483648) && (v <= 2147483647))
	} else if alEqual(rty, "u32") {
		return ((v >= 0) && (v <= 4294967295))
	} else if alEqual(rty, "i64") {
		return ((v >= -9223372036854775808) && (v <= 9223372036854775807))
	} else if (alEqual(rty, "u64") || alEqual(rty, "c-ptr")) {
		return ((v >= 0) && (v <= alBigInt("18446744073709551615")))
	} else {
		return nil
	}
}

// Validate the optional trailing `:on-error <const-int>` clause of an 8-element `export-c` form.
func xaFfiParseExportOnError(form any, ctx any, rty any) any {
	kw := nth(6, form)
	val := nth(7, form)
	if ((symbolp(kw) == nil) || (!(alEqual(stringDowncase(alStr(kw)), ":on-error")))) {
		panic(alCat("FFI error in ", alCat(ctx, alCat(": unknown export-c option ", alCat(alStr(kw), " (expected :on-error <const-int>)")))))
	} else if (xaFfiOnErrorRetValidP(rty) == nil) {
		panic(alCat("FFI error in ", alCat(ctx, alCat(": :on-error is only allowed on integer/pointer return types (i64, int, u64, i32, u32, c-ptr), not ", rty))))
	} else if ((numberp(val) == nil) || f64p(val)) {
		panic(alCat("FFI error in ", alCat(ctx, alCat(": :on-error value must be a compile-time integer literal, got ", alStr(val)))))
	} else if (xaFfiOnErrorInRangeP(rty, val) == nil) {
		panic(alCat("FFI error in ", alCat(ctx, alCat(": :on-error value ", alCat(alStr(val), alCat(" is out of range for return type ", rty))))))
	} else {
		return val
	}
}

// Parse and validate a top-level `(export-c "c_sym" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])` form.
func xaFfiParseExport(form any) any {
	flen := func() any { if pairp(form) { return xaFfiListLen(form) }; return -1 }()
	if (!((flen == 6) || (flen == 8))) {
		panic("FFI error: export-c requires (export-c \"c_sym\" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])")
	} else {
		cSym := nth(1, form)
		afnSym := nth(2, form)
		rawPs := nth(3, form)
		arrow := nth(4, form)
		rawRet := nth(5, form)
		if (xaFfiCIdentP(cSym) == nil) {
			panic(alCat("FFI error: export-c C symbol must be a valid C identifier: ", alStr(cSym)))
		} else if ((symbolp(afnSym) == nil) || (afnSym == nil) || alEq(afnSym, true)) {
			panic("FFI error: export-c target function must be a non-reserved symbol")
		} else if (xaFfiListLen(rawPs) < 0) {
			panic(alCat("FFI error in export-c ", alCat(cSym, ": parameter list must be a proper list")))
		} else if (xaFfiListLen(rawPs) > 16) {
			panic(alCat("FFI error in export-c ", alCat(cSym, alCat(": too many parameters (", alCat(alStr(xaFfiListLen(rawPs)), ", max 16)")))))
		} else if ((symbolp(arrow) == nil) || (!(alEqual(alStr(arrow), "->")))) {
			panic(alCat("FFI error in export-c ", alCat(cSym, ": expected -> before return type")))
		} else if alTruthy(xaFfiRawCFnFormP(rawRet)) {
			panic(alCat("FFI error in export-c ", alCat(cSym, ": c-fn is not allowed as a return type in v2.0")))
		} else {
			_ns := xaFfiCheckCSymbolNamespace(cSym)
			ctx := alCat("export-c ", cSym)
			params := xaFfiParseParamsLoopOpts(rawPs, nil, nil, ctx, nil, nil)
			rty := xaFfiTypeTok(rawRet)
			if (alEqual(rty, "c-str") || alEqual(rty, "c-bytes") || alEqual(rty, "c-mut-bytes")) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": ", alCat(rty, " is param-only and disallowed as return type in v1")))))
			} else if (xaFfiRetTypeValidP(rty) == nil) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": invalid FFI return type ", alStr(rawRet)))))
			} else {
				onErr := func() any { if (flen == 8) { return xaFfiParseExportOnError(form, ctx, rty) }; return 0 }()
				return xaFfiMkExportErr(cSym, alStr(afnSym), params, rty, onErr)
			}
		}
	}
}

// Parse and validate a compile-time `(ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)` expression form.
func xaFfiParseCallback(form any) any {
	if ((pairp(form) == nil) || (!(xaFfiListLen(form) == 5))) {
		panic("FFI error: ffi-callback requires (ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)")
	} else {
		afnSym := nth(1, form)
		rawPs := nth(2, form)
		arrow := nth(3, form)
		rawRet := nth(4, form)
		if (pairp(afnSym) &&
			symbolp(alHead(afnSym)) &&
			alEqual(stringDowncase(alStr(alHead(afnSym))), "lambda")) {
			panic("FFI error: ffi-callback target must be a top-level def function (lambdas/closures are not allowed)")
		} else if ((symbolp(afnSym) == nil) || (afnSym == nil) || alEq(afnSym, true)) {
			panic("FFI error: ffi-callback target must be a top-level def function symbol")
		} else if (xaFfiListLen(rawPs) < 0) {
			panic(alCat("FFI error in ffi-callback ", alCat(alStr(afnSym), ": parameter list must be a proper list")))
		} else if (xaFfiListLen(rawPs) > 16) {
			panic(alCat("FFI error in ffi-callback ", alCat(alStr(afnSym), alCat(": too many parameters (", alCat(alStr(xaFfiListLen(rawPs)), ", max 16)")))))
		} else if ((symbolp(arrow) == nil) || (!(alEqual(alStr(arrow), "->")))) {
			panic(alCat("FFI error in ffi-callback ", alCat(alStr(afnSym), ": expected -> before return type")))
		} else if alTruthy(xaFfiRawCFnFormP(rawRet)) {
			panic(alCat("FFI error in ffi-callback ", alCat(alStr(afnSym), ": c-fn is not allowed as a return type in v2.0")))
		} else {
			ctx := alCat("ffi-callback ", alStr(afnSym))
			params := xaFfiParseParamsLoopOpts(rawPs, nil, nil, ctx, nil, true)
			rty := xaFfiTypeTok(rawRet)
			if (alEqual(rty, "c-str") || alEqual(rty, "c-bytes") || alEqual(rty, "c-mut-bytes")) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": ", alCat(rty, " is param-only and disallowed as return type in v1")))))
			} else if (xaFfiRetTypeValidP(rty) == nil) {
				panic(alCat("FFI error in ", alCat(ctx, alCat(": invalid FFI return type ", alStr(rawRet)))))
			} else {
				return []any{alSym("ffi-callback"), alStr(afnSym), params, rty}
			}
		}
	}
}

// Tail-recursively count GPR and FPR arguments in a typed FFI parameter list.
func xaFfiCountRegsLoop(params any, gpr any, fpr any) any {
	if (params == nil) {
		return alCons(gpr, fpr)
	} else {
		ty := alTail(alHead(params))
		if alTruthy(xaFfiTypeIsFprP(ty)) {
			return xaFfiCountRegsLoop(alTail(params), gpr, alWrap((fpr + 1)))
		} else {
			return xaFfiCountRegsLoop(alTail(params), alWrap((gpr + 1)), fpr)
		}
	}
}

// Enforce FFI v2 C ABI parameter limits (0..16 parameters on all targets).
func xaFfiCheckAbiRegs(params any, isa any, ctx any) any {
	n := xaFfiListLen(params)
	if (n > 16) {
		panic(alCat("FFI error in ", alCat(ctx, alCat(": too many parameters (", alCat(alStr(n), ", max 16)")))))
	} else {
		return true
	}
}

// Return the 5 core C lifecycle export names with `--lib-prefix` applied (used on Win64 and Wasm32).
func xaFfiLifecycleNamesCore(libPfx any) any {
	return []any{
		alCat(libPfx, "alien_abi_version"),
		alCat(libPfx, "alien_lib_init"),
		alCat(libPfx, "alien_lib_thread_detach"),
		alCat(libPfx, "alien_lib_shutdown"),
		alCat(libPfx, "alien_last_error"),
	}
}

// Return the 13 R2 ext-bytes runtime routine names rooted by POSIX `--lib` lifecycle wrappers.
func xaFfiEbRtRoots() any {
	return []any{
		"rt_lib_ext_bytes_registry_init",
		"rt_lib_ext_bytes_bind_registry",
		"rt_lib_ext_bytes_disable_host_reg",
		"rt_lib_ext_bytes_set_va_cap",
		"rt_lib_ext_bytes_va_reserve",
		"rt_lib_ext_bytes_va_release",
		"rt_lib_ext_bytes_va_quarantine_raw",
		"rt_lib_ext_bytes_register",
		"rt_lib_ext_bytes_pin",
		"rt_lib_ext_bytes_unpin",
		"rt_lib_ext_bytes_revoke",
		"rt_lib_ext_bytes_force_revoke_tag",
		"rt_lib_ext_bytes_force_revoke_thread",
	}
}

// Return true when `tgt-desc` supports the 13 POSIX native R2 ext-bytes host-mapping lifecycle exports.
func xaFfiTgtHasEbHostP(tgtDesc any) any {
	return ((tgtDesc == nil) || ((!alTruthy(xaTgtWasmP(tgtDesc))) && (!alTruthy(xaTgtWin64AbiP(tgtDesc)))))
}

// Return the 18 logical C lifecycle export names (5 core + 13 R2 ext-bytes) with `--lib-prefix` applied.
func xaFfiLifecycleNames(libPfx any) any {
	return xaAppendFast(
		xaFfiLifecycleNamesCore(libPfx),
		[]any{
			alCat(libPfx, "alien_ext_bytes_registry_init"),
			alCat(libPfx, "alien_ext_bytes_bind_registry"),
			alCat(libPfx, "alien_ext_bytes_disable_host_reg"),
			alCat(libPfx, "alien_ext_bytes_set_va_cap"),
			alCat(libPfx, "alien_ext_bytes_va_reserve"),
			alCat(libPfx, "alien_ext_bytes_va_release"),
			alCat(libPfx, "alien_ext_bytes_va_quarantine_raw"),
			alCat(libPfx, "alien_ext_bytes_register"),
			alCat(libPfx, "alien_ext_bytes_pin"),
			alCat(libPfx, "alien_ext_bytes_unpin"),
			alCat(libPfx, "alien_ext_bytes_revoke"),
			alCat(libPfx, "alien_ext_bytes_force_revoke_tag"),
			alCat(libPfx, "alien_ext_bytes_force_revoke_thread"),
		},
	)
}

// Target-aware lifecycle export list: 18 names on POSIX native targets, 5 core names on Win64 and Wasm32.
func xaFfiLifecycleNamesForTgt(libPfx any, tgtDesc any) any {
	if alTruthy(xaFfiTgtHasEbHostP(tgtDesc)) {
		return xaFfiLifecycleNames(libPfx)
	} else {
		return xaFfiLifecycleNamesCore(libPfx)
	}
}

// Normalize a logical C symbol name to its target linker symbol name by prepending `sym-pfx`.
func xaFfiNormSym(symPfx any, cName any) any {
	return alCat(symPfx, cName)
}

// Compare two FFI types (atomic strings or structured `c-fn` ASTs) for structural equality (ignoring param names).
func xaFfiTypeEqP(t1 any, t2 any) any {
	if (alTruthy(xaFfiCFnTyP(t1)) && alTruthy(xaFfiCFnTyP(t2))) {
		return xaFfiSigsEqualP(xaFfiCFnParams(t1), xaFfiCFnRet(t1), xaFfiCFnParams(t2), xaFfiCFnRet(t2))
	} else {
		return alEqual(t1, t2)
	}
}

// Compare two FFI parameter lists for structurally identical boundary type sequences.
func xaFfiParamTypesEqP(p1 any, p2 any) any {
	if ((p1 == nil) && (p2 == nil)) {
		return true
	} else if ((p1 == nil) || (p2 == nil)) {
		return nil
	} else if alTruthy(xaFfiTypeEqP(alTail(alHead(p1)), alTail(alHead(p2)))) {
		return xaFfiParamTypesEqP(alTail(p1), alTail(p2))
	} else {
		return nil
	}
}

// Return true when two FFI declarations have structurally identical C parameter types and return type.
func xaFfiSigsEqualP(p1 any, r1 any, p2 any, r2 any) any {
	return alAnd(xaFfiTypeEqP(r1, r2), func() any { return xaFfiParamTypesEqP(p1, p2) })
}

// Return the internal runtime namespace prefix ("rt_", "xa_" or "acr_") that C symbol s starts with, or nil:
// the compiled object defines its runtime routines, trampolines and globals under these prefixes.
func xaFfiInternalPrefix(s any) any {
	if ((alLen(s) >= 3) && alEqual(alSub(s, 0, 3), "rt_")) {
		return "rt_"
	} else if ((alLen(s) >= 3) && alEqual(alSub(s, 0, 3), "xa_")) {
		return "xa_"
	} else if ((alLen(s) >= 4) && alEqual(alSub(s, 0, 4), "acr_")) {
		return "acr_"
	} else {
		return nil
	}
}

// Test whether s is a core libc/libm/loader symbol that a library export must never interpose process-wide.
func xaFfiLibcReservedP(s any) any {
	return xaFfiStrInP(
		s,
		[]any{
			"malloc",
			"free",
			"calloc",
			"realloc",
			"reallocarray",
			"posix_memalign",
			"aligned_alloc",
			"memalign",
			"valloc",
			"pvalloc",
			"malloc_usable_size",
			"memcpy",
			"memmove",
			"memset",
			"memcmp",
			"memchr",
			"strlen",
			"strnlen",
			"strcmp",
			"strncmp",
			"strcpy",
			"strncpy",
			"strcat",
			"strdup",
			"strndup",
			"strchr",
			"strrchr",
			"strstr",
			"abort",
			"exit",
			"_exit",
			"_Exit",
			"atexit",
			"at_quick_exit",
			"quick_exit",
			"errno",
			"environ",
			"getauxval",
			"dlopen",
			"dlsym",
			"dlclose",
			"dlerror",
			"dladdr",
			"signal",
			"sigaction",
			"sigprocmask",
			"raise",
			"fork",
			"vfork",
			"execve",
			"execvp",
			"system",
			"getpid",
			"gettid",
			"syscall",
			"setjmp",
			"longjmp",
			"sigsetjmp",
			"siglongjmp",
			"printf",
			"fprintf",
			"sprintf",
			"snprintf",
			"puts",
			"fputs",
			"fwrite",
			"fread",
			"fflush",
			"fopen",
			"fclose",
			"stdin",
			"stdout",
			"stderr",
			"_init",
			"_fini",
		},
	)
}

// Explain why an export-c C symbol is reserved (internal runtime namespace, C-reserved identifier, the pthread or
// runtime-import namespace, or a core libc name whose global definition would interpose the host process), or nil.
func xaFfiExportReservedWhy(s any, palImports any) any {
	ip := xaFfiInternalPrefix(s)
	if (!(ip == nil)) {
		return alCat("the internal runtime namespace ", ip)
	} else if ((alLen(s) >= 2) && alEqual(alSub(s, 0, 2), "__")) {
		return "a reserved C identifier (leading __)"
	} else if ((alLen(s) >= 2) && (alAt(s, 0) == 95) && (alAt(s, 1) >= 65) && (alAt(s, 1) <= 90)) {
		return "a reserved C identifier (leading _ and an uppercase letter)"
	} else if ((alLen(s) >= 8) && alEqual(alSub(s, 0, 8), "pthread_")) {
		return "the pthread namespace the runtime imports"
	} else if alTruthy(xaFfiStrInP(s, palImports)) {
		return "a libc/libSystem symbol the Alien runtime imports"
	} else if alTruthy(xaFfiLibcReservedP(s)) {
		return "a core libc/loader symbol (a global definition would interpose it)"
	} else if ((alLen(s) >= 1) && (alAt(s, 0) == 95) && (!(alEqual(s, "_start")))) {
		return "a reserved C file-scope identifier (leading _)"
	} else {
		return nil
	}
}

// Return the first reserved-name explanation (`<symbol> is reserved: <why>`) among the generated lifecycle symbol
// names, or nil.
func xaFfiLifecycleReservedLoop(names any) any {
	if (names == nil) {
		return nil
	} else {
		why := xaFfiExportReservedWhy(alHead(names), nil)
		if (why == nil) {
			return xaFfiLifecycleReservedLoop(alTail(names))
		} else {
			return alCat(alHead(names), alCat(" is reserved: ", why))
		}
	}
}

// Explain why `--lib-prefix` pfx is reserved, or nil: a leading underscore is reserved for C file-scope identifiers
// (and turns into a double underscore in Apple Mach-O names), and every generated lifecycle symbol (pfx +
// alien_lib_init, ...) must pass the export-c reserved-name rules (runtime rt_/xa_/acr_ namespaces, __, _[A-Z],
// pthread_).
func xaFfiLibPrefixReservedWhy(pfx any) any {
	if ((!stringp(pfx)) || (alLen(pfx) == 0)) {
		return nil
	} else if (alAt(pfx, 0) == 95) {
		return "a leading underscore is reserved for C file-scope identifiers"
	} else {
		return xaFfiLifecycleReservedLoop(xaFfiLifecycleNames(pfx))
	}
}

// Seed a symbol collision map with a list of normalized reserved/lifecycle symbol names.
func xaFfiSeedSymMap(names any, symPfx any, tag any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		nsym := xaFfiNormSym(symPfx, alHead(names))
		hit := xaSbGetVal(nsym, tbl)
		if (!(hit == nil)) {
			panic(alCat("FFI error: linker symbol collision on ", nsym))
		} else {
			return xaFfiSeedSymMap(alTail(names), symPfx, tag, xaSbPut(nsym, alCons(tag, alHead(names)), tbl))
		}
	}
}

// Validate all `(extern-c ...)` declarations for ABI limits, internal runtime namespaces (an rt_/xa_/acr_ import
// would bind to the object's own routine with the C ABI), duplicate or function-shadowing Alien bindings, and linker
// symbol collisions.
func xaFfiValidateExternsLoop(exts any, isa any, symPfx any, funs any, tbl any) any {
	if (exts == nil) {
		return tbl
	} else {
		d := alHead(exts)
		anm := xaFfiExtAlienName(d)
		csym := xaFfiExtCSym(d)
		ps := xaFfiExtParams(d)
		rty := xaFfiExtRet(d)
		nsym := xaFfiNormSym(symPfx, csym)
		akey := alCat(" ?extern-c-binding:", stringDowncase(anm))
		ahit := xaSbGetVal(akey, tbl)
		ip := xaFfiInternalPrefix(csym)
		_ns := func() any { if (ip == nil) { return xaFfiCheckCSymbolNamespace(nsym) }; return true }()
		_rok := xaFfiCheckAbiRegs(ps, isa, alCat("extern-c ", anm))
		hit := xaSbGetVal(nsym, tbl)
		if (!(ip == nil)) {
			panic(alCat("FFI error: extern-c symbol ", alCat(csym, alCat(" uses the internal runtime namespace ", ip))))
		} else if ((!(ahit == nil)) &&
			(!(alEqual(alHead(ahit), csym) && alTruthy(xaFfiSigsEqualP(ps, rty, nth(1, ahit), nth(2, ahit)))))) {
			panic(alCat("FFI error: duplicate extern-c binding ", alCat(anm, " with a different C symbol or signature")))
		} else if ((!(funs == nil)) && (!(xaSbGetVal(stringDowncase(anm), funs) == nil))) {
			panic(alCat("FFI error: extern-c binding ", alCat(anm, " collides with a defined function")))
		} else if (hit == nil) {
			return xaFfiValidateExternsLoop(
				alTail(exts),
				isa,
				symPfx,
				funs,
				xaSbPut(akey, []any{csym, ps, rty}, xaSbPut(nsym, []any{alSym("extern-c"), ps, rty, anm}, tbl)),
			)
		} else if alEq(alHead(hit), alSym("extern-c")) {
			if alTruthy(xaFfiSigsEqualP(ps, rty, nth(1, hit), nth(2, hit))) {
				return xaFfiValidateExternsLoop(
					alTail(exts),
					isa,
					symPfx,
					funs,
					xaSbPut(akey, []any{csym, ps, rty}, tbl),
				)
			} else {
				panic(alCat("FFI error: conflicting extern-c signatures for C symbol ", csym))
			}
		} else {
			panic(alCat("FFI error: extern-c symbol collides with ", alCat(alStr(alHead(hit)), alCat(" symbol ", nsym))))
		}
	}
}

// Return true when object-CLI flag `a` consumes a following value argument after `--`.
func xaFfiCliObjValFlagP(a any) any {
	return xaFfiStrInP(
		a,
		[]any{
			"--target",
			"--out-obj",
			"--gc-size",
			"--lib-prefix",
			"--emit-header",
			"--emit-modulemap",
			"--minos",
			"--sdk-version",
			"--caps",
			"--file",
			"--aln-manifest",
			"--wasm-min-pages",
			"--wasm-max-pages",
			"--wasm-stack-size",
			"--debug-comp-dir",
			"--debug-src",
			"--debug-rt",
			"--debug-rt-root",
		},
	)
}

// Scan compiler argv after `--` for `--strict-c-abi`, skipping values of value-taking object flags.
func xaFfiCliStrictCAbiAfterDdP(argv any, seenDd any) any {
	if (!pairp(argv)) {
		return nil
	} else {
		a := alHead(argv)
		rest := alTail(argv)
		if (!alTruthy(seenDd)) {
			return xaFfiCliStrictCAbiAfterDdP(rest, alEqual(a, "--"))
		} else if alEqual(a, "--strict-c-abi") {
			return true
		} else if alTruthy(xaFfiCliObjValFlagP(a)) {
			if pairp(rest) {
				return xaFfiCliStrictCAbiAfterDdP(alTail(rest), true)
			} else {
				return nil
			}
		} else {
			return xaFfiCliStrictCAbiAfterDdP(rest, true)
		}
	}
}

// Return true when `--strict-c-abi` was passed after `--` in the compiler process argv (nil under Stage-0 VM).
// !caps: (!io !try)
func xaFfiCliStrictCAbiP() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alVecRef(r, 0), alSym("ok")) && pairp(alVecRef(r, 1))) {
		return xaFfiCliStrictCAbiAfterDdP(alTail(alVecRef(r, 1)), nil)
	} else {
		return nil
	}
}

// Return true when C FFI parameter type `fty` is `i64` (int64_t) targeting a narrow 61-bit Alien `i64`/`fixnum` param.
func xaFfiStrictI64NarrowP(fty any, nty any, rawTy any) any {
	return alAnd(
		alEqual(fty, "i64"),
		func() any {
			return alOr(
				alEqual(nty, 1),
				func() any {
					return func() any {
						ratom := xaFfiRawTypeAtom(rawTy)
						return (alEqual(ratom, "i64") || alEqual(ratom, "fixnum"))
					}()
				},
			)
		},
	)
}

// Raise an actionable `--strict-c-abi` diagnostic for a narrow 61-bit Alien parameter paired with C `i64`.
func xaFfiStrictI64Err(ctx any, idx any, afn any, rawTy any) any {
	ratom := xaFfiRawTypeAtom(rawTy)
	disp := func() any { if (alEqual(ratom, "i64") || alEqual(ratom, "fixnum")) { return ratom }; return "i64" }()
	panic(alCat("FFI error in ", alCat(ctx, alCat(": --strict-c-abi rejects narrow 61-bit Alien parameter ", alCat(alStr(idx), alCat(" (", alCat(disp, alCat(") of ", alCat(afn, " for C i64 (int64_t); declare the Alien parameter as full 64-bit int (or narrow the C ABI type to i32/u32)")))))))))
}

// Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types, enforcing
// `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
func xaFfiCheckExpParamsLoopOpts(ffiPs any, normPs any, rawPs any, idx any, csym any, afn any, strictP any) any {
	if (ffiPs == nil) {
		return true
	} else {
		fty := alTail(alHead(ffiPs))
		nty := func() any { if pairp(normPs) { return alHead(normPs) }; return 0 }()
		rty := func() any { if pairp(rawPs) { return alHead(rawPs) }; return nil }()
		if (alTruthy(strictP) && alTruthy(xaFfiStrictI64NarrowP(fty, nty, rty))) {
			return xaFfiStrictI64Err(alCat("export-c ", csym), idx, afn, rty)
		} else if alTruthy(xaFfiAlienTypeCompatP(fty, nty, rty, nil)) {
			return xaFfiCheckExpParamsLoopOpts(
				alTail(ffiPs),
				func() any { if pairp(normPs) { return alTail(normPs) }; return nil }(),
				func() any { if pairp(rawPs) { return alTail(rawPs) }; return nil }(),
				alWrap((idx + 1)),
				csym,
				afn,
				strictP,
			)
		} else {
			panic(alCat("FFI error in export-c ", alCat(csym, alCat(": parameter ", alCat(alStr(idx), alCat(" of ", alCat(afn, alCat(" is incompatible with FFI type ", fty))))))))
		}
	}
}

// Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types.
func xaFfiCheckExpParamsLoop(ffiPs any, normPs any, rawPs any, idx any, csym any, afn any) any {
	return xaFfiCheckExpParamsLoopOpts(ffiPs, normPs, rawPs, idx, csym, afn, nil)
}

// Detect optional-arity markers even when parsed as ordinary parameter names.
func xaFfiOptionalParamP(ps any) any {
	return alAnd(
		pairp(ps),
		func() any {
			return alOr(
				alEqual(stringDowncase(alStr(alHead(ps))), "&optional"),
				func() any {
					return xaFfiOptionalParamP(alTail(ps))
				},
			)
		},
	)
}

// Use scanner metadata to detect variadic functions even after &rest was normalized to a list parameter.
func xaFfiFixedTargetP(afn any, frec any, stypes any) any {
	return ((xaSbGet(alCat(" ?rest:", afn), stypes) == nil) &&
		(!(alTruthy(xaFfiOptionalParamP(nth(2, frec))))))
}

// Validate all `(export-c ...)` declarations against target functions, ABI limits, reserved names (internal runtime
// namespaces, C-reserved identifiers, pthread/runtime imports and core libc symbols), and linker symbol uniqueness.
func xaFfiValidateExportsLoop(exps any, mod any, isa any, symPfx any, funs any, ftypes any, stypes any, utbl any, palImports any, tbl any) any {
	if (exps == nil) {
		return tbl
	} else {
		d := alHead(exps)
		csym := xaFfiExpCSym(d)
		afn := xaFfiExpAlienFn(d)
		ps := xaFfiExpParams(d)
		rty := xaFfiExpRet(d)
		onErr := xaFfiExpOnError(d)
		strictP := xaCmodStrictCAbiP(mod)
		nsym := xaFfiNormSym(symPfx, csym)
		_ns := func() any { if (xaFfiInternalPrefix(csym) == nil) { return xaFfiCheckCSymbolNamespace(nsym) }; return true }()
		why := xaFfiExportReservedWhy(csym, palImports)
		_why := func() any { if (why == nil) { return true }; return func() any { panic(alCat("FFI error: export-c symbol ", alCat(csym, alCat(" is reserved: ", why)))) }() }()
		_rok := xaFfiCheckAbiRegs(ps, isa, alCat("export-c ", csym))
		_werr := func() any { if (alEqual(isa, "wasm32") && alEqual(rty, "c-ptr") && (onErr > 4294967295)) { return func() any { panic(alCat("FFI error in export-c ", alCat(csym, ": :on-error value for wasm32 c-ptr must fit in u32 [0, 4294967295]"))) }() }; return true }()
		hit := xaSbGetVal(nsym, tbl)
		if (!(hit == nil)) {
			panic(alCat("FFI error: export-c symbol collides with ", alCat(alStr(alHead(hit)), alCat(" symbol ", nsym))))
		} else {
			frec := xaSbGetVal(afn, funs)
			if (frec == nil) {
				panic(alCat("FFI error in export-c ", alCat(csym, alCat(": undefined target function ", afn))))
			} else if (!(alTruthy(xaFfiFixedTargetP(afn, frec, stypes)))) {
				panic(alCat("FFI error in export-c ", alCat(csym, alCat(": target must have fixed arity (no &rest or &optional): ", afn))))
			} else if ((!(xaSbGetVal(alCat(" ?gfntp:", afn), stypes) == nil)) ||
				(!(xaSbGetVal(alCat(" ?gfneff:", afn), stypes) == nil))) {
				panic(alCat("FFI error in export-c ", alCat(csym, alCat(": target function ", alCat(afn, " cannot be generic")))))
			} else if alTruthy(func() any {
				rc := xaCmodDeclaredRetcnt(afn, mod)
				return (numberp(rc) && (!(rc == 1)))
			}()) {
				panic(alCat("FFI error in export-c ", alCat(csym, alCat(": target function ", alCat(afn, " cannot return multiple values")))))
			} else if (!(nth(1, frec) == xaFfiListLen(ps))) {
				panic(alCat("FFI error in export-c ", alCat(csym, alCat(": arity mismatch for ", alCat(afn, alCat(" (expected ", alCat(alStr(nth(1, frec)), alCat(", got ", alCat(alStr(xaFfiListLen(ps)), ")")))))))))
			} else if (!(xaSbGetVal(afn, utbl) == nil)) {
				panic(alCat("FFI error in export-c ", alCat(csym, alCat(": target function ", alCat(afn, " cannot use affine !T types")))))
			} else {
				ft := func() any { if (ftypes == nil) { return nil }; return xaSbGetVal(afn, ftypes) }()
				normPs := func() any { if pairp(ft) { return alHead(ft) }; return nil }()
				normRet := func() any { if pairp(ft) { return alTail(ft) }; return 0 }()
				rawRec := func() any { if (stypes == nil) { return nil }; return xaSbGetVal(alCat(" ?ffi_raw:", afn), stypes) }()
				rawPs := func() any { if pairp(rawRec) { return alHead(rawRec) }; return nil }()
				rawRet := func() any { if pairp(rawRec) { return alTail(rawRec) }; return nil }()
				_pok := xaFfiCheckExpParamsLoopOpts(ps, normPs, rawPs, 0, csym, afn, strictP)
				if (xaFfiAlienTypeCompatP(rty, normRet, rawRet, true) == nil) {
					panic(alCat("FFI error in export-c ", alCat(csym, alCat(": return type of ", alCat(afn, alCat(" is incompatible with FFI type ", rty))))))
				} else {
					return xaFfiValidateExportsLoop(
						alTail(exps),
						mod,
						isa,
						symPfx,
						funs,
						ftypes,
						stypes,
						utbl,
						palImports,
						xaSbPut(nsym, []any{alSym("export-c"), ps, rty, afn}, tbl),
					)
				}
			}
		}
	}
}

// Reject any function whose declared capabilities intersect deny-mask (the target's denied set, plus ffi on builds
// that are not --out-obj); sound because functions are pure by default (declared caps cover every inferred use).
func xaFfiCheckDeniedCapsLoop(names any, fncaps any, denyMask any) any {
	if (names == nil) {
		return true
	} else {
		fn := alHead(names)
		cs := xaSbGetVal(fn, fncaps)
		caps := func() any { if pairp(cs) { return alHead(cs) }; return nil }()
		cmask := xaCapsToMask(caps)
		bad := (cmask & denyMask)
		if (!(bad == 0)) {
			panic(alCat("Target error in ", alCat(fn, alCat(": capability not supported on target: ", alHead(xaMaskToCaps(bad))))))
		} else {
			return xaFfiCheckDeniedCapsLoop(alTail(names), fncaps, denyMask)
		}
	}
}

// Build a canonical structural type key string for an FFI parameter list (ignoring parameter names).
func xaFfiParamTypesKeyLoop(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		ty := alTail(alHead(ps))
		ts := func() any { if alTruthy(xaFfiCFnTyP(ty)) { return alCat("cfn(", alCat(xaFfiSigTypeKey(xaFfiCFnParams(ty), xaFfiCFnRet(ty)), ")")) }; return alStr(ty) }()
		nacc := func() any { if (alLen(acc) == 0) { return ts }; return alCat(acc, alCat(",", ts)) }()
		return xaFfiParamTypesKeyLoop(alTail(ps), nacc)
	}
}

// Build a canonical structural signature key string for `(params -> ret)` (ignoring parameter names).
func xaFfiSigTypeKey(params any, rty any) any {
	return alCat(xaFfiParamTypesKeyLoop(params, ""), alCat("->", alStr(rty)))
}

// Build a deterministic deduplication key for a `(ffi-callback afn params -> ret)` descriptor.
func xaFfiCbSigKey(afn any, params any, rty any) any {
	return alCat(afn, alCat("|", xaFfiSigTypeKey(params, rty)))
}

// Sanitize an Alien function name into a lowercase C/assembler symbol suffix for callback labels.
func xaFfiCbSanitizeFn(s any) any {
	if (stringp(s) && (alLen(s) > 0)) {
		return stringDowncase(xaFfiSanitizeParamLoop(s, 0, alLen(s), ""))
	} else {
		return "fn"
	}
}

// Return true when `e` is a pair whose head is the (reader-downcased) symbol `nm`.
func xaFfiHeadIsP(e any, nm any) any {
	return (pairp(e) && alEq(alHead(e), nm))
}

// Join sanitized C parameter names of `ps` with commas (the canonical `__xa_ffi_cb` name field).
func xaFfiCbNamesLoop(ps any, idx any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		nm := xaFfiCParamName(alHead(alHead(ps)), idx)
		nacc := func() any { if (idx == 0) { return nm }; return alCat(acc, alCat(",", nm)) }()
		return xaFfiCbNamesLoop(alTail(ps), alWrap((idx + 1)), nacc)
	}
}

// Encode a parsed `(ffi-callback afn params rty)` into the opaque canonical `(__xa_ffi_cb "afn" "names" "sig")` form.
func xaFfiCbEncode(cb any) any {
	return []any{
		alSym("__xa_ffi_cb"),
		nth(1, cb),
		xaFfiCbNamesLoop(nth(2, cb), 0, ""),
		xaFfiSigTypeKey(nth(2, cb), nth(3, cb)),
	}
}

// Return true when `e` is a canonical `(__xa_ffi_cb "afn" "names" "sig")` form with three string operands.
func xaFfiCbCanonP(e any) any {
	return alAnd(
		xaFfiHeadIsP(e, alSym("__xa_ffi_cb")),
		func() any {
			return ((xaFfiListLen(e) == 4) && stringp(nth(1, e)) && stringp(nth(2, e)) && stringp(nth(3, e)))
		},
	)
}

// Split string `s` on byte `sep` from index `i`, collecting the reversed field list into `acc`.
func xaFfiSplitLoop(s any, sep any, i any, start any, n any, acc any) any {
	if (i >= n) {
		return reverse(alCons(alSub(s, start, n), acc))
	} else if (alAt(s, i) == sep) {
		return xaFfiSplitLoop(s, sep, alWrap((i + 1)), alWrap((i + 1)), n, alCons(alSub(s, start, i), acc))
	} else {
		return xaFfiSplitLoop(s, sep, alWrap((i + 1)), start, n, acc)
	}
}

// Split string `s` on byte `sep`, returning nil for the empty string.
func xaFfiSplit(s any, sep any) any {
	if (alLen(s) == 0) {
		return nil
	} else {
		return xaFfiSplitLoop(s, sep, 0, 0, alLen(s), nil)
	}
}

// Zip callback parameter names and atomic type strings into `((name . ty) ...)`, failing closed on mismatch.
func xaFfiCbZipLoop(names any, tys any, acc any) any {
	if ((names == nil) && (tys == nil)) {
		return reverse(acc)
	} else if ((names == nil) || (tys == nil)) {
		panic("FFI error: malformed internal ffi-callback descriptor")
	} else if (xaFfiAtomicParamTypeValidP(alHead(tys)) == nil) {
		panic(alCat("FFI error: invalid ffi-callback parameter type ", alHead(tys)))
	} else {
		return xaFfiCbZipLoop(alTail(names), alTail(tys), alCons(alCons(alHead(names), alHead(tys)), acc))
	}
}

// Decode a canonical `(__xa_ffi_cb ...)` form back into the parsed `(ffi-callback afn params rty)` shape.
func xaFfiCbDecode(e any) any {
	afn := nth(1, e)
	sig := nth(3, e)
	ai := stringFind(sig, "->", 0)
	if ((ai == nil) || (ai < 0)) {
		panic("FFI error: malformed internal ffi-callback signature")
	} else {
		tys := xaFfiSplit(alSub(sig, 0, ai), 44)
		rty := alSub(sig, alWrap((ai + 2)), alLen(sig))
		ps := xaFfiCbZipLoop(xaFfiSplit(nth(2, e), 44), tys, nil)
		if (xaFfiRetTypeValidP(rty) == nil) {
			panic(alCat("FFI error: invalid ffi-callback return type ", rty))
		} else {
			return []any{alSym("ffi-callback"), afn, ps, rty}
		}
	}
}

// Push elements of proper list `xs` onto worklist `stk` in left-to-right evaluation order.
func xaFfiPushListLtr(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaFfiPushListLtr(alTail(xs), alCons(alHead(xs), stk))
	}
}

// Push every element (including an improper dotted tail) of `xs` onto worklist `stk`.
func xaFfiPushAny(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaFfiPushAny(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// Iteratively test whether any raw `(ffi-callback ...)` form occurs outside quoted data in worklist `stk`.
func xaFfiCbHasP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaFfiCbHasP(rem)
		} else if (alTruthy(xaFfiHeadIsP(e, alSym("quote"))) || alTruthy(xaFfiHeadIsP(e, alSym("__xa_vec_lit")))) {
			return xaFfiCbHasP(rem)
		} else if alTruthy(xaFfiHeadIsP(e, alSym("ffi-callback"))) {
			return true
		} else {
			return xaFfiCbHasP(xaFfiPushAny(e, rem))
		}
	}
}

// Rewrite one expression, replacing raw `(ffi-callback ...)` forms in expression positions by canonical `__xa_ffi_cb`
// forms (binders, `case` keys and quoted data are never rewritten); returns `(expr . afns)`.
func xaFfiCbRwExpr(e any, afns any) any {
	if (pairp(e) == nil) {
		return alCons(e, afns)
	} else if (alTruthy(xaFfiHeadIsP(e, alSym("quote"))) || alTruthy(xaFfiHeadIsP(e, alSym("__xa_vec_lit")))) {
		return alCons(e, afns)
	} else if alTruthy(xaFfiHeadIsP(e, alSym("ffi-callback"))) {
		cb := xaFfiParseCallback(e)
		return alCons(xaFfiCbEncode(cb), alCons(nth(1, cb), afns))
	} else if ((alTruthy(xaFfiHeadIsP(e, alSym("let"))) || alTruthy(xaFfiHeadIsP(e, alSym("let*")))) &&
		pairp(alTail(e))) {
		rb := xaFfiCbRwBnds(nth(1, e), nil, afns)
		rr := xaFfiCbRwList(alTail(alTail(e)), nil, alTail(rb))
		return alCons(alCons(alHead(e), alCons(alHead(rb), alHead(rr))), alTail(rr))
	} else if ((alTruthy(xaFfiHeadIsP(e, alSym("lambda"))) ||
			alTruthy(xaFfiHeadIsP(e, alSym("mv-let"))) ||
			alTruthy(xaFfiHeadIsP(e, alSym("__xa_setq")))) &&
		pairp(alTail(e))) {
		rr := xaFfiCbRwList(alTail(alTail(e)), nil, afns)
		return alCons(alCons(alHead(e), alCons(nth(1, e), alHead(rr))), alTail(rr))
	} else if (alTruthy(xaFfiHeadIsP(e, alSym("case"))) && pairp(alTail(e))) {
		rk := xaFfiCbRwList([]any{nth(1, e)}, nil, afns)
		rc := xaFfiCbRwClauses(alTail(alTail(e)), true, nil, alTail(rk))
		return alCons(alCons(alHead(e), alCons(alHead(alHead(rk)), alHead(rc))), alTail(rc))
	} else if alTruthy(xaFfiHeadIsP(e, alSym("cond"))) {
		rc := xaFfiCbRwClauses(alTail(e), nil, nil, afns)
		return alCons(alCons(alHead(e), alHead(rc)), alTail(rc))
	} else {
		return xaFfiCbRwList(e, nil, afns)
	}
}

// Rewrite `let`/`let*` bindings: binder names and type annotations are kept, only each binding's RHS is rewritten.
func xaFfiCbRwBnds(bnds any, out any, afns any) any {
	if (bnds == nil) {
		return alCons(reverse(out), afns)
	} else if (pairp(bnds) == nil) {
		return alCons(xaFfiAppendTail(reverse(out), bnds), afns)
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && (xaFfiListLen(b) >= 2)) {
			rb := reverse(b)
			rr := xaFfiCbRwExpr(alHead(rb), afns)
			return xaFfiCbRwBnds(alTail(bnds), alCons(reverse(alCons(alHead(rr), alTail(rb))), out), alTail(rr))
		} else {
			return xaFfiCbRwBnds(alTail(bnds), alCons(b, out), afns)
		}
	}
}

// Rewrite `case` (`keep-head` t: clause keys kept) or `cond` (every clause element is an expression) clauses.
func xaFfiCbRwClauses(cls any, keepHead any, out any, afns any) any {
	if (cls == nil) {
		return alCons(reverse(out), afns)
	} else if (pairp(cls) == nil) {
		return alCons(xaFfiAppendTail(reverse(out), cls), afns)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaFfiCbRwClauses(alTail(cls), keepHead, alCons(cl, out), afns)
		} else if alTruthy(keepHead) {
			rr := xaFfiCbRwList(alTail(cl), nil, afns)
			return xaFfiCbRwClauses(alTail(cls), keepHead, alCons(alCons(alHead(cl), alHead(rr)), out), alTail(rr))
		} else {
			rr := xaFfiCbRwList(cl, nil, afns)
			return xaFfiCbRwClauses(alTail(cls), keepHead, alCons(alHead(rr), out), alTail(rr))
		}
	}
}

// Rewrite each element of (possibly improper) list `xs` via `xa-ffi-cb-rw-expr`, accumulating reversed output.
func xaFfiCbRwList(xs any, out any, afns any) any {
	if (xs == nil) {
		return alCons(reverse(out), afns)
	} else if pairp(xs) {
		r := xaFfiCbRwExpr(alHead(xs), afns)
		return xaFfiCbRwList(alTail(xs), alCons(alHead(r), out), alTail(r))
	} else {
		r := xaFfiCbRwExpr(xs, afns)
		return alCons(xaFfiAppendTail(reverse(out), alHead(r)), alTail(r))
	}
}

// Rebuild proper list `xs` with improper dotted tail `tl` (used for dotted forms during callback rewriting).
func xaFfiAppendTail(xs any, tl any) any {
	if (xs == nil) {
		return tl
	} else {
		return xaFfiAppendTailLoop(reverse(xs), tl)
	}
}

// Tail-recursively cons reversed elements `rxs` onto tail `acc`.
func xaFfiAppendTailLoop(rxs any, acc any) any {
	if (rxs == nil) {
		return acc
	} else {
		return xaFfiAppendTailLoop(alTail(rxs), alCons(alHead(rxs), acc))
	}
}

// Rewrite all raw `(ffi-callback ...)` forms in expression list `body`; returns `(new-body . target-fn-names)`.
func xaFfiCbRewriteBody(body any) any {
	if (xaFfiCbHasP(xaFfiPushAny(body, nil)) == nil) {
		return alCons(body, nil)
	} else {
		return xaFfiCbRwList(body, nil, nil)
	}
}

// Iteratively walk expression worklist `stk` to collect and deduplicate callback descriptors `(lbl afn ps rty)`.
func xaFfiCollectCbsLoop(stk any, seen any, idx any, acc any) any {
	if (stk == nil) {
		return alCons(reverse(acc), seen)
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaFfiCollectCbsLoop(rem, seen, idx, acc)
		} else if (alTruthy(xaFfiHeadIsP(e, alSym("quote"))) || alTruthy(xaFfiHeadIsP(e, alSym("__xa_vec_lit")))) {
			return xaFfiCollectCbsLoop(rem, seen, idx, acc)
		} else if alTruthy(xaFfiCbCanonP(e)) {
			cb := xaFfiCbDecode(e)
			afn := nth(1, cb)
			ps := nth(2, cb)
			rty := nth(3, cb)
			key := xaFfiCbSigKey(afn, ps, rty)
			if alHas(seen, key) {
				return xaFfiCollectCbsLoop(rem, seen, idx, acc)
			} else {
				lbl := alCat("__alien_cb_", alCat(alStr(idx), alCat("_", xaFfiCbSanitizeFn(afn))))
				desc := []any{lbl, afn, ps, rty}
				return xaFfiCollectCbsLoop(rem, alPut(seen, key, lbl), alWrap((idx + 1)), alCons(desc, acc))
			}
		} else {
			return xaFfiCollectCbsLoop(xaFfiPushAnyLtr(e, rem), seen, idx, acc)
		}
	}
}

// Push all elements (and any dotted tail) of `xs` onto `stk` so they pop in left-to-right order.
func xaFfiPushAnyLtr(xs any, stk any) any {
	return xaFfiPushListLtr(xaFfiPushAny(xs, nil), stk)
}

// Collect expression roots from all compiled functions in `funord` followed by top-level forms `tops`.
func xaFfiCmodAllExprsLoop(names any, funs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		hit := xaSbGet(alHead(names), funs)
		if (hit == nil) {
			return xaFfiCmodAllExprsLoop(alTail(names), funs, acc)
		} else {
			return xaFfiCmodAllExprsLoop(alTail(names), funs, xaFfiPushListLtr(nth(3, alTail(hit)), acc))
		}
	}
}

// Collect `(descs . key-to-label-map)` deterministically across all functions and top-level forms in `cmod`.
func xaFfiCollectCallbacksFull(cmod any) any {
	if ((cmod == nil) || (xaFfiCmodCbUsedP(cmod) == nil)) {
		return alCons(nil, map[any]any{})
	} else {
		fexprs := xaFfiCmodAllExprsLoop(xaCmodXcmfunord(cmod), xaCmodXcmfuns(cmod), nil)
		allRev := xaFfiPushListLtr(xaCmodXcmtops(cmod), fexprs)
		stk0 := reverse(allRev)
		return xaFfiCollectCbsLoop(stk0, map[any]any{}, 0, nil)
	}
}

// Return true when the scanner recorded at least one `ffi-callback` in `cmod` (the `" ?ffi_cb_used"` stypes marker).
func xaFfiCmodCbUsedP(cmod any) any {
	tt := xaCmodTyptbl(cmod)
	return (pairp(tt) && pairp(alTail(tt)) && (!(xaSbGetVal(" ?ffi_cb_used", alHead(alTail(tt))) == nil)))
}

// Collect `(descs . key-to-label-map)` deterministically from a raw top-level form list (AIR forms-lowering path).
func xaFfiCollectCallbacksForms(forms any) any {
	return xaFfiCollectCbsLoop(forms, map[any]any{}, 0, nil)
}

// Build a map from `(xa-ffi-cb-sig-key afn params rty)` to `"__alien_cb_<N>_<fn>"` for `cmod`.
func xaFfiCollectCallbackMap(cmod any) any {
	return alTail(xaFfiCollectCallbacksFull(cmod))
}

// Return the callback label for parsed callback `cb` from key map `cb-map`, or nil when unregistered.
func xaFfiCbLabelOf(cb any, cbMap any) any {
	if (cbMap == nil) {
		return nil
	} else {
		return alGet(cbMap, xaFfiCbSigKey(nth(1, cb), nth(2, cb), nth(3, cb)))
	}
}

// Convert internal `((name . ty) ...)` callback params into the frozen `((name ty) ...)` descriptor format.
func xaFfiCbParams2list(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaFfiCbParams2list(alTail(ps), alCons([]any{alHead(alHead(ps)), alTail(alHead(ps))}, acc))
	}
}

// Convert internal callback descriptors into the frozen `(cb-label alien-fn-name ((name ty) ...) ret-ty)` format.
func xaFfiCbDescsFrozen(ds any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		return xaFfiCbDescsFrozen(
			alTail(ds),
			alCons([]any{nth(0, d), nth(1, d), xaFfiCbParams2list(nth(2, d), nil), nth(3, d)}, acc),
		)
	}
}

// Check every callback parameter type against the target Alien function's normalized and raw parameter types,
// enforcing `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
func xaFfiCheckCbParamsLoopOpts(ffiPs any, normPs any, rawPs any, idx any, afn any, strictP any) any {
	if (ffiPs == nil) {
		return true
	} else {
		fty := alTail(alHead(ffiPs))
		nty := func() any { if pairp(normPs) { return alHead(normPs) }; return 0 }()
		rty := func() any { if pairp(rawPs) { return alHead(rawPs) }; return nil }()
		if (alTruthy(strictP) && alTruthy(xaFfiStrictI64NarrowP(fty, nty, rty))) {
			return xaFfiStrictI64Err(alCat("ffi-callback ", afn), idx, afn, rty)
		} else if alTruthy(xaFfiAlienTypeCompatP(fty, nty, rty, nil)) {
			return xaFfiCheckCbParamsLoopOpts(
				alTail(ffiPs),
				func() any { if pairp(normPs) { return alTail(normPs) }; return nil }(),
				func() any { if pairp(rawPs) { return alTail(rawPs) }; return nil }(),
				alWrap((idx + 1)),
				afn,
				strictP,
			)
		} else {
			panic(alCat("FFI error in ffi-callback ", alCat(afn, alCat(": parameter ", alCat(alStr(idx), alCat(" of ", alCat(afn, alCat(" is incompatible with FFI type ", fty))))))))
		}
	}
}

// Check every callback parameter type against the target Alien function's normalized and raw parameter types.
func xaFfiCheckCbParamsLoop(ffiPs any, normPs any, rawPs any, idx any, afn any) any {
	return xaFfiCheckCbParamsLoopOpts(ffiPs, normPs, rawPs, idx, afn, nil)
}

// Validate all collected callback descriptors against their target top-level Alien `def` functions.
func xaFfiValidateCallbacksLoop(cbs any, mod any, isa any, funs any, ftypes any, stypes any, utbl any) any {
	if (cbs == nil) {
		return true
	} else {
		d := alHead(cbs)
		afn := nth(1, d)
		ps := nth(2, d)
		rty := nth(3, d)
		_rok := xaFfiCheckAbiRegs(ps, isa, alCat("ffi-callback ", afn))
		frec := xaSbGetVal(afn, funs)
		if (frec == nil) {
			panic(alCat("FFI error in ffi-callback: target must be a defined top-level def function: ", afn))
		} else if (!(alTruthy(xaFfiFixedTargetP(afn, frec, stypes)))) {
			panic(alCat("FFI error in ffi-callback: target must have fixed arity (no &rest or &optional): ", afn))
		} else if ((!(xaSbGetVal(alCat(" ?gfntp:", afn), stypes) == nil)) ||
			(!(xaSbGetVal(alCat(" ?gfneff:", afn), stypes) == nil))) {
			panic(alCat("FFI error in ffi-callback: target function ", alCat(afn, " cannot be generic")))
		} else if alTruthy(func() any {
			rc := xaCmodDeclaredRetcnt(afn, mod)
			return (numberp(rc) && (!(rc == 1)))
		}()) {
			panic(alCat("FFI error in ffi-callback: target function ", alCat(afn, " cannot return multiple values")))
		} else if (!(nth(1, frec) == xaFfiListLen(ps))) {
			panic(alCat("FFI error in ffi-callback: arity mismatch for ", alCat(afn, alCat(" (expected ", alCat(alStr(nth(1, frec)), alCat(", got ", alCat(alStr(xaFfiListLen(ps)), ")")))))))
		} else if (!(xaSbGetVal(afn, utbl) == nil)) {
			panic(alCat("FFI error in ffi-callback: target function ", alCat(afn, " cannot use affine !T types")))
		} else {
			ft := func() any { if (ftypes == nil) { return nil }; return xaSbGetVal(afn, ftypes) }()
			normPs := func() any { if pairp(ft) { return alHead(ft) }; return nil }()
			normRet := func() any { if pairp(ft) { return alTail(ft) }; return 0 }()
			rawRec := func() any { if (stypes == nil) { return nil }; return xaSbGetVal(alCat(" ?ffi_raw:", afn), stypes) }()
			rawPs := func() any { if pairp(rawRec) { return alHead(rawRec) }; return nil }()
			rawRet := func() any { if pairp(rawRec) { return alTail(rawRec) }; return nil }()
			_pok := xaFfiCheckCbParamsLoopOpts(ps, normPs, rawPs, 0, afn, xaCmodStrictCAbiP(mod))
			if (xaFfiAlienTypeCompatP(rty, normRet, rawRet, true) == nil) {
				panic(alCat("FFI error in ffi-callback ", alCat(afn, alCat(": return type of ", alCat(afn, alCat(" is incompatible with FFI type ", rty))))))
			} else {
				return xaFfiValidateCallbacksLoop(alTail(cbs), mod, isa, funs, ftypes, stypes, utbl)
			}
		}
	}
}

// Find callback-typed parameters that require static call-site verification.
func xaFfiHasCFnParamP(ps any) any {
	return alAnd(
		pairp(ps),
		func() any {
			return alOr(xaFfiCFnTyP(alTail(alHead(ps))), func() any { return xaFfiHasCFnParamP(alTail(ps)) })
		},
	)
}

// Map every extern-c Alien name to its complete parameter list: the call-site checker verifies c-fn arguments of direct
// calls and rejects any extern-c binding used as a first-class value.
func xaFfiExternParamsMapLoop(exts any, tbl any) any {
	if (exts == nil) {
		return tbl
	} else {
		d := alHead(exts)
		return xaFfiExternParamsMapLoop(alTail(exts), alPut(tbl, xaFfiExtAlienName(d), xaFfiExtParams(d)))
	}
}

// Reject extern-c binding nm used as a value: it names a C symbol with no closure object, so it can only be called
// directly (a direct call is also what lets the checker verify c-fn callback arguments).
func xaFfiFirstClassExternErr(nm any, ps any) any {
	if alTruthy(xaFfiHasCFnParamP(ps)) {
		panic(alCat("FFI error: extern-c with c-fn parameters requires a direct call: ", nm))
	} else {
		panic(alCat("FFI error: extern-c ", alCat(nm, " is not a first-class function value; call it directly (wrap the call in a lambda or def to pass it as a function)")))
	}
}

// Raise the standard callback signature mismatch error for parameter `idx` of extern-c `ext-name`.
func xaFfiCbMismatchErr(extName any, idx any, cb any, expPs any, expRty any) any {
	panic(alCat("FFI error in call to extern-c ", alCat(extName, alCat(" parameter ", alCat(alStr(idx), alCat(": ffi-callback signature mismatch (got ", alCat(xaFfiSigTypeKey(nth(2, cb), nth(3, cb)), alCat(", expected ", alCat(xaFfiSigTypeKey(expPs, expRty), ")")))))))))
}

// Collect the possible result expressions of a cond with an unshadowed final `t` clause.
func xaFfiCbCondResults(cls any, env any, acc any) any {
	if ((cls == nil) || (!pairp(alHead(cls)))) {
		return nil
	} else {
		cl := alHead(cls)
		res := xaFfiLastElem(cl)
		out := alCons(res, acc)
		if (alTail(cls) == nil) {
			if (alEq(alHead(cl), true) && (!(alHas(env, "t")))) {
				return out
			} else {
				return nil
			}
		} else {
			return xaFfiCbCondResults(alTail(cls), env, out)
		}
	}
}

// Prove every possible result has one known callback ABI; nil means this flow cannot be checked.
func xaFfiCbProveLoop(stk any, env any, proven any) any {
	if (stk == nil) {
		return proven
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		cb := func() any {
			if alTruthy(xaFfiCbCanonP(e)) {
				return xaFfiCbDecode(e)
			} else if (symbolp(e) && (!(e == nil)) && alHas(env, alStr(e))) {
				return alGet(env, alStr(e))
			} else {
				return nil
			}
		}()
		if pairp(cb) {
			if ((proven == nil) ||
				alTruthy(xaFfiSigsEqualP(nth(2, cb), nth(3, cb), nth(2, proven), nth(3, proven)))) {
				return xaFfiCbProveLoop(rem, env, cb)
			} else {
				return nil
			}
		} else if (pairp(e) && alEq(alHead(e), alSym("if")) && (xaFfiListLen(e) == 4)) {
			return xaFfiCbProveLoop(alCons(nth(2, e), alCons(nth(3, e), rem)), env, proven)
		} else if (pairp(e) && alEq(alHead(e), alSym("cond"))) {
			rs := xaFfiCbCondResults(alTail(e), env, nil)
			if alTruthy(rs) {
				return xaFfiCbProveLoop(xaRevPrepend(rs, rem), env, proven)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Require a proven callback ABI at each c-fn parameter, not merely an integer address.
func xaFfiCheckExtCallArgs(extName any, args any, params any, idx any, cbEnv any) any {
	if ((args == nil) || (params == nil)) {
		return true
	} else {
		arg := alHead(args)
		fty := alTail(alHead(params))
		if alTruthy(xaFfiCFnTyP(fty)) {
			expPs := xaFfiCFnParams(fty)
			expRty := xaFfiCFnRet(fty)
			cb := xaFfiCbProveLoop([]any{arg}, cbEnv, nil)
			if (alTruthy(xaFfiHeadIsP(arg, alSym("lambda"))) || alTruthy(xaFfiHeadIsP(arg, alSym("fn")))) {
				panic(alCat("FFI error in call to extern-c ", alCat(extName, alCat(" parameter ", alCat(alStr(idx), ": lambda/closure cannot be passed as c-fn callback; use (ffi-callback top-level-fn ...)")))))
			} else if (cb == nil) {
				panic(alCat("FFI error in call to extern-c ", alCat(extName, alCat(" parameter ", alCat(alStr(idx), ": ffi-callback passed to c-fn parameter must be statically known on every path")))))
			} else if (!(alTruthy(xaFfiSigsEqualP(nth(2, cb), nth(3, cb), expPs, expRty)))) {
				return xaFfiCbMismatchErr(extName, idx, cb, expPs, expRty)
			} else {
				return xaFfiCheckExtCallArgs(extName, alTail(args), alTail(params), alWrap((idx + 1)), cbEnv)
			}
		} else {
			return xaFfiCheckExtCallArgs(extName, alTail(args), alTail(params), alWrap((idx + 1)), cbEnv)
		}
	}
}

// Pair each initializer with its actual lexical scope and record proven, immutable callback aliases.
func xaFfiCbEnvBindLoop(bnds any, curEnv any, origEnv any, seqP any, stk any) any {
	if (pairp(bnds) == nil) {
		return alCons(curEnv, stk)
	} else {
		b := alHead(bnds)
		if (pairp(b) && symbolp(alHead(b)) && (!(alHead(b) == nil)) && pairp(alTail(b))) {
			vn := alStr(alHead(b))
			rhs := xaFfiLastElem(b)
			lookupEnv := func() any { if alTruthy(seqP) { return curEnv }; return origEnv }()
			mutated := alGet(curEnv, alSym("ffi-mutated"))
			cb := func() any { if alTruthy(xaAvlGet(vn, mutated)) { return nil }; return xaFfiCbProveLoop([]any{rhs}, lookupEnv, nil) }()
			nenv := alPut(curEnv, vn, func() any { if alTruthy(cb) { return cb }; return true }())
			return xaFfiCbEnvBindLoop(alTail(bnds), nenv, origEnv, seqP, alCons(alCons(rhs, lookupEnv), stk))
		} else if (symbolp(b) && (!(b == nil))) {
			return xaFfiCbEnvBindLoop(alTail(bnds), alPut(curEnv, alStr(b), true), origEnv, seqP, stk)
		} else {
			return xaFfiCbEnvBindLoop(alTail(bnds), curEnv, origEnv, seqP, stk)
		}
	}
}

// Mark every symbol bound by a lambda/def/mv-let parameter list as a plain (non-callback) local in `env`.
func xaFfiCbEnvUnbindParams(ps any, env any) any {
	if (ps == nil) {
		return env
	} else if symbolp(ps) {
		return alPut(env, alStr(ps), true)
	} else if pairp(ps) {
		p := alHead(ps)
		nm := func() any {
			if symbolp(p) {
				return p
			} else if (pairp(p) && symbolp(alHead(p))) {
				return alHead(p)
			} else {
				return nil
			}
		}()
		return xaFfiCbEnvUnbindParams(
			alTail(ps),
			func() any { if (nm == nil) { return env }; return alPut(env, alStr(nm), true) }(),
		)
	} else {
		return env
	}
}

// Push `(expr . cb-env)` items for a list of expressions onto the call-site checker worklist.
func xaFfiPushEnvExprs(xs any, cbEnv any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaFfiPushEnvExprs(alTail(xs), cbEnv, alCons(alCons(alHead(xs), cbEnv), stk))
	} else {
		return alCons(alCons(xs, cbEnv), stk)
	}
}

// Reject a callback form whose target name is shadowed by a local binding (closures can never be C callbacks).
func xaFfiCheckCbTargetLocal(e any, cbEnv any) any {
	cb := xaFfiCbDecode(e)
	if alHas(cbEnv, nth(1, cb)) {
		panic(alCat("FFI error in ffi-callback: target ", alCat(nth(1, cb), " is a local binding (lambdas/closures are not allowed); it must name a top-level def function")))
	} else {
		return true
	}
}

// Iteratively verify all call sites in `stk` (the scanner has already expanded `->>` into direct calls): `c-fn`
// callback signatures at `extern-c` calls, callback targets, and that every extern-c binding is only called directly.
func xaFfiCheckCbCallsLoop(stk any, extMap any) any {
	if (stk == nil) {
		return true
	} else {
		item := alHead(stk)
		e := alHead(item)
		cbEnv := alTail(item)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			if (symbolp(e) && (!(e == nil)) && alHas(extMap, alStr(e)) && (!(alHas(cbEnv, alStr(e))))) {
				return xaFfiFirstClassExternErr(alStr(e), alGet(extMap, alStr(e)))
			} else {
				return xaFfiCheckCbCallsLoop(rem, extMap)
			}
		} else {
			hd := alHead(e)
			args := alTail(e)
			if ((symbolp(hd) == nil) || (hd == nil)) {
				return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(e, cbEnv, rem), extMap)
			} else {
				hn := stringDowncase(alStr(hd))
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaFfiCheckCbCallsLoop(rem, extMap)
				} else if alTruthy(xaFfiCbCanonP(e)) {
					_ok := xaFfiCheckCbTargetLocal(e, cbEnv)
					return xaFfiCheckCbCallsLoop(rem, extMap)
				} else if (alEqual(hn, "case") && pairp(args)) {
					return xaFfiCheckCbCallsLoop(
						alCons(alCons(alHead(args), cbEnv), xaFfiPushCaseBodies(alTail(args), cbEnv, rem)),
						extMap,
					)
				} else if alEqual(hn, "cond") {
					return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(xaLeafCondPush(args, nil), cbEnv, rem), extMap)
				} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
					pairp(args) &&
					alTruthy(xaFfiListLenOkP(alHead(args)))) {
					bound := xaFfiCbEnvBindLoop(alHead(args), cbEnv, cbEnv, alEqual(hn, "let*"), rem)
					return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(alTail(args), alHead(bound), alTail(bound)), extMap)
				} else if (alEqual(hn, "lambda") && pairp(args)) {
					return xaFfiCheckCbCallsLoop(
						xaFfiPushEnvExprs(alTail(args), xaFfiCbEnvUnbindParams(alHead(args), cbEnv), rem),
						extMap,
					)
				} else if (alEqual(hn, "mv-let") && pairp(args) && pairp(alTail(args))) {
					return xaFfiCheckCbCallsLoop(
						alCons(alCons(nth(1, args), cbEnv), xaFfiPushEnvExprs(alTail(alTail(args)), xaFfiCbEnvUnbindParams(alHead(args), cbEnv), rem)),
						extMap,
					)
				} else if (alHas(extMap, alStr(hd)) && (!(alHas(cbEnv, alStr(hd))))) {
					_ok := xaFfiCheckExtCallArgs(alStr(hd), args, alGet(extMap, alStr(hd)), 0, cbEnv)
					return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(args, cbEnv, rem), extMap)
				} else {
					return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(args, cbEnv, rem), extMap)
				}
			}
		}
	}
}

// Push the body expressions (never the keys) of every `case` clause onto the checker worklist.
func xaFfiPushCaseBodies(cls any, cbEnv any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else {
		cl := alHead(cls)
		return xaFfiPushCaseBodies(
			alTail(cls),
			cbEnv,
			func() any { if pairp(cl) { return xaFfiPushEnvExprs(alTail(cl), cbEnv, stk) }; return stk }(),
		)
	}
}

// Return true when `xs` is a proper (possibly empty) list.
func xaFfiListLenOkP(xs any) any {
	return (xaFfiListLen(xs) >= 0)
}

// Collect the top-level function bodies of `mod` into checker worklist items paired with an empty callback env.
func xaFfiCmodEnvItemsLoop(names any, funs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		hit := xaSbGet(alHead(names), funs)
		if (hit == nil) {
			return xaFfiCmodEnvItemsLoop(alTail(names), funs, acc)
		} else {
			frec := alTail(hit)
			body := nth(3, frec)
			env0 := xaFfiCbEnvUnbindParams(nth(2, frec), xaFfiCbBodyEnv(body))
			return xaFfiCmodEnvItemsLoop(alTail(names), funs, xaFfiPushEnvExprs(body, env0, acc))
		}
	}
}

// Conservatively forget aliases of any names assigned within the same function or top-level body.
func xaFfiCbBodyEnv(body any) any {
	return alPut(map[any]any{}, alSym("ffi-mutated"), xaTypScanMsetLoop(body, nil))
}

// Check all functions and top-level expressions of a module with callbacks or extern-c declarations.
func xaFfiCheckCallbackCallSites(mod any, exts any, cbs any) any {
	extMap := xaFfiExternParamsMapLoop(exts, map[any]any{})
	if ((cbs == nil) && (alLen(extMap) == 0)) {
		return true
	} else {
		tops := xaCmodXcmtops(mod)
		fitems := xaFfiCmodEnvItemsLoop(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), nil)
		return xaFfiCheckCbCallsLoop(xaFfiPushEnvExprs(tops, xaFfiCbBodyEnv(tops), fitems), extMap)
	}
}

// Return the last element of non-empty proper list `xs` (the RHS of a plain or typed `let` binding).
func xaFfiLastElem(xs any) any {
	if (pairp(alTail(xs)) == nil) {
		return alHead(xs)
	} else {
		return xaFfiLastElem(alTail(xs))
	}
}

// Reject callbacks outside object mode and check targets and call sites before dead code can be removed.
func xaFfiCheckCallbacksEarly(mod any) any {
	cbs := alHead(xaFfiCollectCallbacksFull(mod))
	ffi := xaCmodFfi(mod)
	exts := func() any { if pairp(ffi) { return alHead(ffi) }; return nil }()
	if (cbs == nil) {
		if (exts == nil) {
			return true
		} else {
			return xaFfiCheckCallbackCallSites(mod, exts, nil)
		}
	} else if (!alTruthy(xaCmodOutObjP(mod))) {
		panic("FFI error: ffi-callback requires --out-obj <path.o>")
	} else {
		td := xaCmodTargetDesc(mod)
		isa := func() any { if (td == nil) { return nil }; return xaTgtIsa(td) }()
		tt := xaCmodTyptbl(mod)
		ftypes := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
		stypes := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		_v := xaFfiValidateCallbacksLoop(cbs, mod, isa, xaCmodXcmfuns(mod), ftypes, stypes, nil)
		return xaFfiCheckCallbackCallSites(mod, exts, cbs)
	}
}

// Run full §2.1, §3.3, and §6 static validation for FFI declarations, callbacks, `--lib-prefix`, target-denied caps, and `--out-elf` gates.
func xaFfiValidateMod(mod any) any {
	td := xaCmodTargetDesc(mod)
	isa := xaTgtIsa(td)
	symPfx := xaTgtSymPfx(td)
	outObjP := xaCmodOutObjP(mod)
	libP := xaCmodLibModeP(mod)
	libPfx := xaCmodLibPrefix(mod)
	ffi := xaCmodFfi(mod)
	exts := func() any { if pairp(ffi) { return alHead(ffi) }; return nil }()
	exps := func() any { if pairp(ffi) { return alTail(ffi) }; return nil }()
	cbs := alHead(xaFfiCollectCallbacksFull(mod))
	if (xaFfiLibPrefixValidP(libPfx) == nil) {
		panic(alCat("FFI error: invalid --lib-prefix identifier: ", alStr(libPfx)))
	} else if (alTruthy(libP) && (!(xaFfiLibPrefixReservedWhy(libPfx) == nil))) {
		panic(alCat("FFI error: --lib-prefix ", alCat(libPfx, alCat(" is reserved: ", xaFfiLibPrefixReservedWhy(libPfx)))))
	} else if (alTruthy(libP) && (!alTruthy(outObjP))) {
		panic("Target error: --lib requires --out-obj <path.o>")
	} else if (alTruthy(libP) && (!(xaCmodXcmglobord(mod) == nil))) {
		panic("FFI error: --lib mode forbids mutable defvar globals")
	} else if ((!alTruthy(outObjP)) && (!(exts == nil))) {
		panic("FFI error: extern-c requires --out-obj <path.o> (not supported in static --out-elf mode)")
	} else if ((!alTruthy(outObjP)) && (!(exps == nil))) {
		panic("FFI error: export-c requires --out-obj <path.o> (not supported in static --out-elf mode)")
	} else if ((!alTruthy(outObjP)) && (!(cbs == nil))) {
		panic("FFI error: ffi-callback requires --out-obj <path.o> (not supported in static --out-elf mode)")
	} else {
		effDeny := xaCapsEffDenyMask(mod)
		_dok := func() any { if (effDeny == 0) { return true }; return xaFfiCheckDeniedCapsLoop(xaCmodXcmfunord(mod), xaCmodFncaps(mod), effDeny) }()
		hasFfi := alOr(
			(!(exts == nil)),
			func() any {
				return alOr((!(exps == nil)), func() any { return alOr((!(cbs == nil)), func() any { return libP }) })
			},
		)
		if (hasFfi == nil) {
			return mod
		} else {
			t0 := xaFfiSeedSymMap([]any{"main", "_start"}, symPfx, alSym("reserved"), map[any]any{})
			t1 := xaFfiSeedSymMap(xaFfiLifecycleNames(libPfx), symPfx, alSym("lifecycle"), t0)
			t2 := xaFfiValidateExternsLoop(exts, isa, symPfx, xaCmodXcmfuns(mod), t1)
			tt := xaCmodTyptbl(mod)
			ftypes := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
			stypes := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
			palImports := func() any { if (exps == nil) { return nil }; return xaAirRtPalImportNames() }()
			_t3 := xaFfiValidateExportsLoop(
				exps,
				mod,
				isa,
				symPfx,
				xaCmodXcmfuns(mod),
				ftypes,
				stypes,
				xaCmodUtbl(mod),
				palImports,
				t2,
			)
			_t4 := xaFfiValidateCallbacksLoop(cbs, mod, isa, xaCmodXcmfuns(mod), ftypes, stypes, xaCmodUtbl(mod))
			_t5 := func() any { if ((exts == nil) && (cbs == nil)) { return true }; return xaFfiCheckCallbackCallSites(mod, exts, cbs) }()
			return mod
		}
	}
}

// Tail-recursively collect and parse `(extern-c ...)` and `(export-c ...)` forms from a top-level form list.
func xaFfiCollectDeclsLoop(forms any, exts any, exps any) any {
	if (forms == nil) {
		return alCons(reverse(exts), reverse(exps))
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "extern-c") {
				return xaFfiCollectDeclsLoop(rem, alCons(xaFfiParseExtern(f), exts), exps)
			} else if alEqual(hn, "export-c") {
				return xaFfiCollectDeclsLoop(rem, exts, alCons(xaFfiParseExport(f), exps))
			} else {
				return xaFfiCollectDeclsLoop(rem, exts, exps)
			}
		} else {
			return xaFfiCollectDeclsLoop(rem, exts, exps)
		}
	}
}

// Collect and parse all `(extern-c ...)` and `(export-c ...)` declarations from `forms`, returning `(externs . exports)`.
func xaFfiCollectDecls(forms any) any {
	return xaFfiCollectDeclsLoop(forms, nil, nil)
}

// Convert an ASCII string to uppercase for deterministic C header include guards.
func xaFfiUpperAsciiLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		ch := func() any { if ((c >= 97) && (c <= 122)) { return alSub("ABCDEFGHIJKLMNOPQRSTUVWXYZ", alWrap((c - 97)), alWrap((c - 96))) }; return alSub(s, i, alWrap((i + 1))) }()
		return xaFfiUpperAsciiLoop(s, alWrap((i + 1)), n, alCat(acc, ch))
	}
}

// Return the uppercase ASCII version of string `s`.
func xaFfiUpperAscii(s any) any {
	return xaFfiUpperAsciiLoop(s, 0, alLen(s), "")
}

// Map an FFI boundary type string to its C99 type spelling for `--emit-header`.
func xaFfiTypeToC99(ty any) any {
	if alEqual(ty, "i64") {
		return "int64_t"
	} else if alEqual(ty, "u64") {
		return "uint64_t"
	} else if alEqual(ty, "i32") {
		return "int32_t"
	} else if alEqual(ty, "u32") {
		return "uint32_t"
	} else if alEqual(ty, "f64") {
		return "double"
	} else if alEqual(ty, "f32") {
		return "float"
	} else if alEqual(ty, "bool") {
		return "bool"
	} else if alEqual(ty, "c-ptr") {
		return "void *"
	} else if alEqual(ty, "c-str") {
		return "const char *"
	} else if alEqual(ty, "c-bytes") {
		return "const uint8_t *"
	} else if alEqual(ty, "c-mut-bytes") {
		return "uint8_t *"
	} else if alEqual(ty, "void") {
		return "void"
	} else {
		panic(alCat("FFI error: unknown FFI type for C99 header: ", alStr(ty)))
	}
}

// Recognize C/C++ keywords, predefined tokens and names supplied by the header's standard includes.
func xaFfiCKeywordP(s any) any {
	return xaFfiStrInP(
		s,
		[]any{
			"auto",
			"break",
			"case",
			"char",
			"const",
			"continue",
			"default",
			"do",
			"double",
			"else",
			"enum",
			"extern",
			"float",
			"for",
			"goto",
			"if",
			"inline",
			"int",
			"long",
			"register",
			"restrict",
			"return",
			"short",
			"signed",
			"sizeof",
			"static",
			"struct",
			"switch",
			"typedef",
			"union",
			"unsigned",
			"void",
			"volatile",
			"while",
			"bool",
			"true",
			"false",
			"class",
			"namespace",
			"template",
			"typename",
			"new",
			"delete",
			"operator",
			"private",
			"protected",
			"public",
			"virtual",
			"this",
			"try",
			"catch",
			"throw",
			"using",
			"nullptr",
			"alignas",
			"alignof",
			"and",
			"and_eq",
			"asm",
			"bitand",
			"bitor",
			"char8_t",
			"char16_t",
			"char32_t",
			"compl",
			"concept",
			"consteval",
			"constexpr",
			"constinit",
			"const_cast",
			"co_await",
			"co_return",
			"co_yield",
			"decltype",
			"dynamic_cast",
			"explicit",
			"export",
			"friend",
			"mutable",
			"noexcept",
			"not",
			"not_eq",
			"or",
			"or_eq",
			"reinterpret_cast",
			"requires",
			"static_assert",
			"static_cast",
			"thread_local",
			"typeid",
			"wchar_t",
			"xor",
			"xor_eq",
			"typeof",
			"typeof_unqual",
			"NULL",
			"offsetof",
			"max_align_t",
			"ptrdiff_t",
			"size_t",
			"nullptr_t",
			"intptr_t",
			"uintptr_t",
			"intmax_t",
			"uintmax_t",
			"rsize_t",
		},
	)
}

// Recognize stdint typedef families without blocking unrelated private identifiers ending in `_t`.
func xaFfiCStdintNameP(s any) any {
	p := xaFfiInternalSymPrefix(
		s,
		[]any{"uint_fast", "int_fast", "uint_least", "int_least", "uint", "int"},
	)
	return alAnd(
		p,
		func() any {
			return xaFfiStrInP(alSub(s, alLen(p), alLen(s)), []any{"8_t", "16_t", "32_t", "64_t"})
		},
	)
}

// Reject implementation-reserved names, header typedefs/macros (`ExtBytesRegistry`, `EXT_BYTES_*`), and standard macros.
func xaFfiCHeaderReservedP(s any) any {
	return alOr(
		(alAt(s, 0) == 95),
		func() any {
			return alOr(
				alEqual(s, "ExtBytesRegistry"),
				func() any {
					return alOr(
						xaFfiCKeywordP(s),
						func() any {
							return alOr(
								xaFfiCStdintNameP(s),
								func() any {
									return xaFfiInternalSymPrefix(
										s,
										[]any{
											"ALIEN_FFI_",
											"ALIEN_EXT_BYTES_",
											"EXT_BYTES_",
											"INT8_",
											"INT16_",
											"INT32_",
											"INT64_",
											"UINT8_",
											"UINT16_",
											"UINT32_",
											"UINT64_",
											"INT_LEAST",
											"UINT_LEAST",
											"INT_FAST",
											"UINT_FAST",
											"INTPTR_",
											"UINTPTR_",
											"INTMAX_",
											"UINTMAX_",
											"PTRDIFF_",
											"SIG_ATOMIC_",
											"SIZE_",
											"RSIZE_",
											"WCHAR_",
											"WINT_",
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

// Replace non-C-identifier characters in parameter name `s` with `_` for clean C99/C++ prototypes.
func xaFfiSanitizeParamLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		ch := func() any { if alTruthy(xaFfiCIdentContP(c)) { return alSub(s, i, alWrap((i + 1))) }; return "_" }()
		return xaFfiSanitizeParamLoop(s, alWrap((i + 1)), n, alCat(acc, ch))
	}
}

// Produce a valid, non-keyword C99/C++ parameter identifier from an Alien parameter name and index.
func xaFfiCParamName(raw any, idx any) any {
	s0 := func() any { if (stringp(raw) && (alLen(raw) > 0)) { return xaFfiSanitizeParamLoop(raw, 0, alLen(raw), "") }; return alCat("arg", alStr(idx)) }()
	s1 := func() any { if alTruthy(xaFfiCIdentStartP(alAt(s0, 0))) { return s0 }; return alCat("p_", s0) }()
	if alTruthy(xaFfiCHeaderReservedP(s1)) {
		return alCat("p_", s1)
	} else {
		return s1
	}
}

// Format a C99 declaration pair (`type` + `name`) without a redundant space after `*`.
func xaFfiC99Decl(cty any, name any) any {
	n := alLen(cty)
	if ((n > 0) && (alAt(cty, alWrap((n - 1))) == 42)) {
		return alCat(cty, name)
	} else {
		return alCat(cty, alCat(" ", name))
	}
}

// Suffix a colliding C99 parameter candidate with _<k> until unique in seen.
func xaFfiC99DedupParamK(cand any, k any, seen any) any {
	nm := alCat(cand, alCat("_", alStr(k)))
	if (!(alHas(seen, nm))) {
		return nm
	} else {
		return xaFfiC99DedupParamK(cand, alWrap((k + 1)), seen)
	}
}

// Resolve a sanitized C99 parameter name against seen names, appending _<idx> on collision.
func xaFfiC99DedupParam(base any, idx any, seen any) any {
	if (!(alHas(seen, base))) {
		return base
	} else {
		cand := alCat(base, alCat("_", alStr(idx)))
		if (!(alHas(seen, cand))) {
			return cand
		} else {
			return xaFfiC99DedupParamK(cand, 1, seen)
		}
	}
}

// Map an FFI boundary type (atomic or `c-fn` looked up in `cb-map`) to its C99 type spelling.
func xaFfiTypeToC99WithCb(ty any, cbMap any) any {
	if alTruthy(xaFfiCFnTyP(ty)) {
		key := xaFfiSigTypeKey(xaFfiCFnParams(ty), xaFfiCFnRet(ty))
		if ((!(cbMap == nil)) && alHas(cbMap, key)) {
			return alGet(cbMap, key)
		} else {
			return "void *"
		}
	} else {
		return xaFfiTypeToC99(ty)
	}
}

// Collect all callback typedef names recorded in `cb-map` into a set so parameter names never shadow typedefs.
// local
func xaFfiCbTypedefSetLoop(ks any, cbMap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaFfiCbTypedefSetLoop(alTail(ks), cbMap, alPut(acc, alGet(cbMap, alHead(ks)), true))
	}
}

// Build a lookup set of emitted callback typedef names from `cb-map` (empty map when `cb-map` is nil).
// local
func xaFfiCbTypedefSet(cbMap any) any {
	if (cbMap == nil) {
		return map[any]any{}
	} else {
		return xaFfiCbTypedefSetLoop(mapKeys(cbMap), cbMap, map[any]any{})
	}
}

// Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty), resolving `c-fn` via `cb-map`.
func xaFfiC99ParamsLoopCb(ps any, idx any, seen any, cbMap any, acc any) any {
	if (ps == nil) {
		if (idx == 0) {
			return "void"
		} else {
			return acc
		}
	} else {
		p := alHead(ps)
		cbSet := xaFfiCbTypedefSet(cbMap)
		pnmRaw := xaFfiCParamName(alHead(p), idx)
		pnm0 := func() any { if alHas(cbSet, pnmRaw) { return alCat("p_", pnmRaw) }; return pnmRaw }()
		pnm := xaFfiC99DedupParam(pnm0, idx, seen)
		nseen0 := alPut(seen, pnm, true)
		isCb := (alEqual(alTail(p), "c-bytes") || alEqual(alTail(p), "c-mut-bytes"))
		lnm0 := func() any { if alTruthy(isCb) { return alCat(pnm, "_len") }; return "" }()
		lnm := func() any {
			if alTruthy(isCb) {
				return xaFfiC99DedupParam(
					func() any { if alHas(cbSet, lnm0) { return alCat("p_", lnm0) }; return lnm0 }(),
					idx,
					nseen0,
				)
			} else {
				return ""
			}
		}()
		nseen := func() any { if alTruthy(isCb) { return alPut(nseen0, lnm, true) }; return nseen0 }()
		cty := xaFfiTypeToC99WithCb(alTail(p), cbMap)
		decl := func() any { if alTruthy(isCb) { return alCat(xaFfiC99Decl(cty, pnm), alCat(", ", xaFfiC99Decl("size_t", lnm))) }; return xaFfiC99Decl(cty, pnm) }()
		nacc := func() any { if (idx == 0) { return decl }; return alCat(acc, alCat(", ", decl)) }()
		return xaFfiC99ParamsLoopCb(alTail(ps), alWrap((idx + 1)), nseen, cbMap, nacc)
	}
}

// Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty).
func xaFfiC99ParamsLoop(ps any, idx any, seen any, acc any) any {
	return xaFfiC99ParamsLoopCb(ps, idx, seen, nil, acc)
}

// Generate a numbered callback typedef identifier, leaving user-exported names available unchanged.
func xaFfiNextCbTypedef(pfx any, idx any, exports any) any {
	nm := alCat(pfx, alCat("cb_", alCat(alStr(idx), "_t")))
	if alHas(exports, nm) {
		return xaFfiNextCbTypedef(pfx, alWrap((idx + 1)), exports)
	} else {
		return alCons(nm, alWrap((idx + 1)))
	}
}

// Collect structurally deduplicated C99 callback `typedef`s from one parameter list into `(cb-map idx lines-rev)`.
func xaFfiCollectCbTypedefsParams(ps any, pfx any, cbMap any, idx any, linesRev any, exports any) any {
	if (ps == nil) {
		return []any{cbMap, idx, linesRev}
	} else {
		ty := alTail(alHead(ps))
		if alTruthy(xaFfiCFnTyP(ty)) {
			cps := xaFfiCFnParams(ty)
			crty := xaFfiCFnRet(ty)
			key := xaFfiSigTypeKey(cps, crty)
			if alHas(cbMap, key) {
				return xaFfiCollectCbTypedefsParams(alTail(ps), pfx, cbMap, idx, linesRev, exports)
			} else {
				td := xaFfiNextCbTypedef(pfx, idx, exports)
				tdName := alHead(td)
				cbMap1 := alPut(cbMap, key, tdName)
				retC := xaFfiTypeToC99(crty)
				psC := xaFfiC99ParamsLoopCb(cps, 0, map[any]any{}, cbMap1, "")
				sep := func() any { if ((alLen(retC) > 0) && (alAt(retC, alWrap((alLen(retC) - 1))) == 42)) { return "" }; return " " }()
				line := alCat("typedef ", alCat(retC, alCat(sep, alCat("(*", alCat(tdName, alCat(")(", alCat(psC, ");\n")))))))
				return xaFfiCollectCbTypedefsParams(
					alTail(ps),
					pfx,
					cbMap1,
					alTail(td),
					alCons(line, linesRev),
					exports,
				)
			}
		} else {
			return xaFfiCollectCbTypedefsParams(alTail(ps), pfx, cbMap, idx, linesRev, exports)
		}
	}
}

// Collect structurally deduplicated C99 callback `typedef`s across a list of `extern-c` or `export-c` declarations.
func xaFfiCollectCbTypedefsDecls(decls any, pfx any, cbMap any, idx any, linesRev any, exports any) any {
	if (decls == nil) {
		return []any{cbMap, idx, linesRev}
	} else {
		d := alHead(decls)
		ps := nth(3, d)
		res := xaFfiCollectCbTypedefsParams(ps, pfx, cbMap, idx, linesRev, exports)
		return xaFfiCollectCbTypedefsDecls(alTail(decls), pfx, nth(0, res), nth(1, res), nth(2, res), exports)
	}
}

// Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for callback typedefs and
// annotating non-zero `:on-error` sentinels with `<pfx>alien_last_error()`.
func xaFfiEmitExportsLoopCbPfx(exps any, cbMap any, pfx any, acc any) any {
	if (exps == nil) {
		return acc
	} else {
		d := alHead(exps)
		csym := xaFfiExpCSym(d)
		ps := xaFfiExpParams(d)
		rty := xaFfiExpRet(d)
		onErr := xaFfiExpOnError(d)
		retC := xaFfiTypeToC99(rty)
		psC := xaFfiC99ParamsLoopCb(ps, 0, map[any]any{}, cbMap, "")
		note := func() any { if alEqual(onErr, 0) { return "" }; return alCat(" /* returns ", alCat(alStr(onErr), alCat(" on runtime/lifecycle error; inspect ", alCat(pfx, "alien_last_error() */")))) }()
		line := alCat(xaFfiC99Decl(retC, csym), alCat("(", alCat(psC, alCat(");", alCat(note, "\n")))))
		return xaFfiEmitExportsLoopCbPfx(alTail(exps), cbMap, pfx, alCat(acc, line))
	}
}

// Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for any callback typedefs.
func xaFfiEmitExportsLoopCb(exps any, cbMap any, acc any) any {
	return xaFfiEmitExportsLoopCbPfx(exps, cbMap, "", acc)
}

// Format all `(export-c ...)` entries into C99 function prototype lines.
func xaFfiEmitExportsLoop(exps any, acc any) any {
	return xaFfiEmitExportsLoopCb(exps, nil, acc)
}

// Concatenate a list of strings in order into a single string.
func xaFfiJoinStrs(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaFfiJoinStrs(alTail(xs), alCat(acc, alHead(xs)))
	}
}

// Record public C export names and reject names that cannot be spelled unchanged in a portable header.
func xaFfiHeaderExportNames(exports any, seen any) any {
	if (exports == nil) {
		return seen
	} else {
		nm := xaFfiExpCSym(alHead(exports))
		if alTruthy(xaFfiCHeaderReservedP(nm)) {
			panic(alCat("FFI error: cannot emit header for reserved C/C++ export name: ", nm))
		} else {
			return xaFfiHeaderExportNames(alTail(exports), alPut(seen, nm, true))
		}
	}
}

// Hex-encode ASCII prefix bytes so case-distinct prefixes (e.g. `db_` vs `DB_`) get collision-free header guards.
// local
func xaFfiHexNibble(n any) any {
	return alSub("0123456789ABCDEF", n, alWrap((n + 1)))
}

// Tail-recursively hex-encode `s` from index `i` to `n`.
// local
func xaFfiHexEncodeLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return xaFfiJoinStrs(reverse(acc), "")
	} else {
		b := alAt(s, i)
		hi := xaFfiHexNibble((alShr(b, 4) & 15))
		lo := xaFfiHexNibble((b & 15))
		return xaFfiHexEncodeLoop(s, alWrap((i + 1)), n, alCons(alCat(hi, lo), acc))
	}
}

// Emit the shared versioned ExtBytesRegistry v1 typedef and constants wrapped in ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED.
// local
func xaFfiEmitEbRegistryBlock() any {
	return xaFfiJoinStrs(
		[]any{
			"#ifndef ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED\n",
			"#define ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED 1\n",
			"#define EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
			"#define ALIEN_EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
			"#define EXT_BYTES_REGISTRY_ABI_V1 1U\n",
			"#define EXT_BYTES_UNMAP_NONE 0U\n",
			"#define EXT_BYTES_UNMAP_MUNMAP 1U\n",
			"#define EXT_BYTES_REVOKE_RETRYABLE 0U\n",
			"#define EXT_BYTES_REVOKE_QUARANTINE 1U\n",
			"#define EXT_BYTES_OK 0\n",
			"#define EXT_BYTES_ERR_INVAL (-1)\n",
			"#define EXT_BYTES_ERR_BUSY (-2)\n",
			"#define EXT_BYTES_ERR_NOMEM (-3)\n",
			"#define EXT_BYTES_ERR_VA_CAP (-4)\n",
			"#define EXT_BYTES_ERR_RANGE (-5)\n",
			"#define EXT_BYTES_ERR_ALIGN (-6)\n",
			"#define EXT_BYTES_ERR_OVERLAP (-7)\n",
			"#define EXT_BYTES_ERR_OWNER_EXHAUSTED (-8)\n",
			"#define EXT_BYTES_ERR_GEN_EXHAUSTED (-9)\n",
			"#define EXT_BYTES_ERR_ACTIVE_FRAME (-10)\n",
			"#define EXT_BYTES_ERR_PINNED (-11)\n",
			"#define EXT_BYTES_ERR_INVALID_SLOT (-12)\n",
			"#define EXT_BYTES_ERR_UNMAP_FAILED (-13)\n",
			"#define EXT_BYTES_ERR_TABLE_FULL (-14)\n",
			"typedef struct ExtBytesRegistry {\n",
			"    uint64_t magic;\n",
			"    uint32_t abi_version;\n",
			"    uint32_t reg_size;\n",
			"    uint64_t va_lock;\n",
			"    uint64_t next_owner_id;\n",
			"    uint64_t next_gen;\n",
			"    uint64_t va_cap;\n",
			"    uint64_t va_reserved;\n",
			"    uint64_t r_ptr;\n",
			"    uint64_t r_len;\n",
			"    uint64_t r_cap;\n",
			"    uint64_t next_res_id;\n",
			"    uint64_t f_ptr;\n",
			"    uint64_t f_len;\n",
			"    uint64_t f_cap;\n",
			"    uint64_t reserved0;\n",
			"    uint64_t reserved1;\n",
			"} ExtBytesRegistry;\n",
			"#endif /* ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED */\n\n",
		},
		"",
	)
}

// Target-aware C99/C++-compatible header emitter with explicit ext-bytes lifecycle toggle `has-eb`.
func xaFfiEmitHeaderForTgtOpts(exports any, externs any, libPfx any, tgtDesc any, hasEb any) any {
	pfx := func() any { if (libPfx == nil) { return "" }; return libPfx }()
	if (xaFfiLibPrefixValidP(pfx) == nil) {
		panic(alCat("FFI error: invalid --lib-prefix identifier: ", alStr(pfx)))
	} else {
		guard := func() any { if (alLen(pfx) > 0) { return alCat("ALIEN_FFI_HDR_", alCat(xaFfiHexEncodeLoop(pfx, 0, alLen(pfx), nil), "_H")) }; return "ALIEN_FFI_EXPORTS_H" }()
		exportNames := xaFfiHeaderExportNames(exports, map[any]any{})
		cbR1 := xaFfiCollectCbTypedefsDecls(externs, pfx, map[any]any{}, 0, nil, exportNames)
		cbR2 := xaFfiCollectCbTypedefsDecls(exports, pfx, nth(0, cbR1), nth(1, cbR1), nth(2, cbR1), exportNames)
		cbMap := nth(0, cbR2)
		cbLines := reverse(nth(2, cbR2))
		cbSec := func() any { if (cbLines == nil) { return "" }; return alCat("/* Callback function-pointer typedefs */\n", alCat(xaFfiJoinStrs(cbLines, ""), "\n")) }()
		hdr := xaFfiJoinStrs(
			[]any{
				"/* Auto-generated by Alien (--emit-header). Do not edit by hand.\n",
				" *\n",
				" * Safety and ABI Contract (v1):\n",
				" * - c-str is param-only in v1 (disallowed as return values).\n",
				" * - ",
				pfx,
				"alien_last_error() returns a thread-local NUL-terminated UTF-8\n",
				" *   error string (or NULL) valid until the next Alien call or thread\n",
				" *   detach on the same thread.\n",
				" * - Throwing C++ exceptions, calling longjmp(), or POSIX thread\n",
				" *   cancellation across active Alien frames is Undefined Behavior.\n",
				" * - The host must quiesce all concurrent calls into this library and\n",
				" *   detach or join all worker threads before calling\n",
				" *   ",
				pfx,
				"alien_lib_shutdown() or dlclose().\n",
				" */\n#ifndef ",
				guard,
				"\n#define ",
				guard,
				"\n\n",
			},
			"",
		)
		incs := alCat("#include <stdint.h>\n#include <stddef.h>\n#include <stdbool.h>\n\n", "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n")
		ebReg := func() any { if alTruthy(hasEb) { return xaFfiEmitEbRegistryBlock() }; return "" }()
		ebLife := func() any {
			if alTruthy(hasEb) {
				return xaFfiJoinStrs(
					[]any{
						"/* Runtime Request R2 ext-bytes host mapping lifecycle exports */\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_registry_init(ExtBytesRegistry *reg, size_t reg_size, uint32_t abi_version);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_bind_registry(ExtBytesRegistry *reg);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_disable_host_reg(void);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_set_va_cap(uint64_t cap_bytes);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_va_reserve(uint64_t byte_len, uint64_t *out_res_id);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_va_release(uint64_t res_id);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_va_quarantine_raw(uint64_t res_id, uint64_t foot_lo, uint64_t foot_hi);\n",
						"int64_t ",
						pfx,
						"alien_ext_bytes_register(const void *base, size_t len, uint64_t owner_tag, uint32_t unmap_mode, uint64_t res_id);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_pin(int64_t slot_tok);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_unpin(int64_t slot_tok);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_revoke(int64_t slot_tok);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_force_revoke_tag(uint64_t owner_tag, uint32_t flags);\n",
						"int32_t ",
						pfx,
						"alien_ext_bytes_force_revoke_thread(uint32_t flags);\n\n",
					},
					"",
				)
			} else {
				return "\n"
			}
		}()
		life := xaFfiJoinStrs(
			[]any{
				"/* Alien library lifecycle and error-reporting exports */\n",
				"uint32_t ",
				pfx,
				"alien_abi_version(void);\n",
				"int32_t ",
				pfx,
				"alien_lib_init(void);\n",
				"int32_t ",
				pfx,
				"alien_lib_thread_detach(void);\n",
				"int32_t ",
				pfx,
				"alien_lib_shutdown(void);\n",
				"const char *",
				pfx,
				"alien_last_error(void);\n",
				ebLife,
			},
			"",
		)
		body := func() any { if (exports == nil) { return "" }; return alCat("/* User-exported Alien functions (export-c) */\n", alCat(xaFfiEmitExportsLoopCbPfx(exports, cbMap, pfx, ""), "\n")) }()
		ftr := alCat("#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", alCat(guard, " */\n"))
		return xaFfiJoinStrs([]any{hdr, incs, ebReg, cbSec, life, body, ftr}, "")
	}
}

// Target-aware C99/C++-compatible header emitter: omits the 13 POSIX R2 host-mapping exports on Win64 and Wasm32.
func xaFfiEmitHeaderForTgt(exports any, externs any, libPfx any, tgtDesc any) any {
	return xaFfiEmitHeaderForTgtOpts(exports, externs, libPfx, tgtDesc, xaFfiTgtHasEbHostP(tgtDesc))
}

// Emit a deterministic, C99/C++-compatible header with deduplicated callback typedefs, lifecycle exports, and user exports.
func xaFfiEmitHeaderExt(exports any, externs any, libPfx any) any {
	return xaFfiEmitHeaderForTgt(exports, externs, libPfx, nil)
}

// Emit a deterministic, C99/C++-compatible header declaring the 5 lifecycle exports and every `(export-c ...)` entry.
func xaFfiEmitHeader(exports any, libPfx any) any {
	return xaFfiEmitHeaderExt(exports, nil, libPfx)
}

// Report whether an FFI type AST represents a structured `(c-fn ...)` callback type.
func xaFfiCFnTyP(fty any) any {
	return (pairp(fty) && alEqual(alHead(fty), alSym("c-fn")))
}

// Extract the FFI type from a parameter entry of the form `(name . ty)`, `(name ty)`, or bare `ty`.
func xaFfiParamTyOf(p any) any {
	if alTruthy(xaFfiCFnTyP(p)) {
		return p
	} else if stringp(p) {
		return p
	} else if pairp(p) {
		d := alTail(p)
		ty := func() any { if (pairp(d) && (alTail(d) == nil) && (xaFfiCFnTyP(d) == nil)) { return alHead(d) }; return d }()
		if symbolp(ty) {
			return alStr(ty)
		} else {
			return ty
		}
	} else {
		return alStr(p)
	}
}

// Return the natural C ABI scalar byte size for an FFI boundary type (`bool`=1, `i32`/`u32`/`f32`=4, 64-bit/ptr/`c-fn`=8).
func xaFfiTypeSize(ty any) any {
	if alTruthy(xaFfiCFnTyP(ty)) {
		return 8
	} else if alEqual(ty, "bool") {
		return 1
	} else if (alEqual(ty, "i32") || alEqual(ty, "u32") || alEqual(ty, "f32")) {
		return 4
	} else {
		return 8
	}
}

// Round non-negative byte offset `off` up to the next multiple of power-of-two `align`.
func xaFfiAlignUp(off any, align any) any {
	if (align <= 1) {
		return off
	} else {
		rem := (off & alWrap((align - 1)))
		if (rem == 0) {
			return off
		} else {
			return alWrap((off + alWrap((align - rem))))
		}
	}
}

// Classify Win64 x86-64 arguments: single positional slot 0..3 in regs, 4..15 at `[rsp + 32 + (slot - 4)*8]` (`c-bytes` takes 2 slots).
func xaFfiClassifyWin64At(ps any, idx any, pos any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		ty := xaFfiParamTyOf(alHead(ps))
		sz := xaFfiTypeSize(ty)
		if (alEqual(ty, "c-bytes") || alEqual(ty, "c-mut-bytes")) {
			pCls := func() any { if (pos < 4) { return "gpr" }; return "stack" }()
			pSlot := func() any { if (pos < 4) { return pos }; return alWrap((32 + alWrap((alWrap((pos - 4)) * 8)))) }()
			p1 := alWrap((pos + 1))
			lCls := func() any { if (p1 < 4) { return "gpr" }; return "stack" }()
			lSlot := func() any { if (p1 < 4) { return p1 }; return alWrap((32 + alWrap((alWrap((p1 - 4)) * 8)))) }()
			return xaFfiClassifyWin64At(
				alTail(ps),
				alWrap((idx + 1)),
				alWrap((pos + 2)),
				alCons([]any{idx, "cbytes", alCons(pCls, pSlot), alCons(lCls, lSlot)}, acc),
			)
		} else {
			cls := func() any { if (pos < 4) { return func() any { if alTruthy(xaFfiTypeIsFprP(ty)) { return "fpr" }; return "gpr" }() }; return "stack" }()
			slot := func() any { if (pos < 4) { return pos }; return alWrap((32 + alWrap((alWrap((pos - 4)) * 8)))) }()
			return xaFfiClassifyWin64At(
				alTail(ps),
				alWrap((idx + 1)),
				alWrap((pos + 1)),
				alCons([]any{idx, cls, slot, sz}, acc),
			)
		}
	}
}

// Wrapper for Win64 argument classification starting at positional slot `idx`.
func xaFfiClassifyWin64Loop(ps any, idx any, acc any) any {
	return xaFfiClassifyWin64At(ps, idx, idx, acc)
}

// Classify independent-counter 8-byte-stack ABI arguments (SysV x86-64 with max-gpr=6; Linux AAPCS64 with max-gpr=8).
func xaFfiClassifyIndep8Loop(ps any, idx any, gpr any, fpr any, stkOff any, maxGpr any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		ty := xaFfiParamTyOf(alHead(ps))
		sz := xaFfiTypeSize(ty)
		isFpr := xaFfiTypeIsFprP(ty)
		if (alEqual(ty, "c-bytes") || alEqual(ty, "c-mut-bytes")) {
			pCls := func() any { if (gpr < maxGpr) { return "gpr" }; return "stack" }()
			pSlot := func() any { if (gpr < maxGpr) { return gpr }; return stkOff }()
			g1 := func() any { if (gpr < maxGpr) { return alWrap((gpr + 1)) }; return gpr }()
			s1 := func() any { if (gpr < maxGpr) { return stkOff }; return alWrap((stkOff + 8)) }()
			lCls := func() any { if (g1 < maxGpr) { return "gpr" }; return "stack" }()
			lSlot := func() any { if (g1 < maxGpr) { return g1 }; return s1 }()
			g2 := func() any { if (g1 < maxGpr) { return alWrap((g1 + 1)) }; return g1 }()
			s2 := func() any { if (g1 < maxGpr) { return s1 }; return alWrap((s1 + 8)) }()
			return xaFfiClassifyIndep8Loop(
				alTail(ps),
				alWrap((idx + 1)),
				g2,
				fpr,
				s2,
				maxGpr,
				alCons([]any{idx, "cbytes", alCons(pCls, pSlot), alCons(lCls, lSlot)}, acc),
			)
		} else if (alTruthy(isFpr) && (fpr < 8)) {
			return xaFfiClassifyIndep8Loop(
				alTail(ps),
				alWrap((idx + 1)),
				gpr,
				alWrap((fpr + 1)),
				stkOff,
				maxGpr,
				alCons([]any{idx, "fpr", fpr, sz}, acc),
			)
		} else if ((isFpr == nil) && (gpr < maxGpr)) {
			return xaFfiClassifyIndep8Loop(
				alTail(ps),
				alWrap((idx + 1)),
				alWrap((gpr + 1)),
				fpr,
				stkOff,
				maxGpr,
				alCons([]any{idx, "gpr", gpr, sz}, acc),
			)
		} else {
			return xaFfiClassifyIndep8Loop(
				alTail(ps),
				alWrap((idx + 1)),
				gpr,
				fpr,
				alWrap((stkOff + 8)),
				maxGpr,
				alCons([]any{idx, "stack", stkOff, sz}, acc),
			)
		}
	}
}

// Classify Apple arm64 (AAPCS64-Darwin) arguments: packed naturally-aligned fixed stack args, 8-byte variadic stack slots.
func xaFfiClassifyAppleA64Loop(ps any, idx any, gpr any, fpr any, stkOff any, nfixed any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		ty := xaFfiParamTyOf(alHead(ps))
		sz := xaFfiTypeSize(ty)
		isFpr := xaFfiTypeIsFprP(ty)
		isVar := ((nfixed > 0) && (idx >= nfixed))
		if (alEqual(ty, "c-bytes") || alEqual(ty, "c-mut-bytes")) {
			pCls := func() any { if (gpr < 8) { return "gpr" }; return "stack" }()
			pOff := func() any { if (gpr < 8) { return gpr }; return xaFfiAlignUp(stkOff, 8) }()
			g1 := func() any { if (gpr < 8) { return alWrap((gpr + 1)) }; return gpr }()
			s1 := func() any { if (gpr < 8) { return stkOff }; return alWrap((pOff + 8)) }()
			lCls := func() any { if (g1 < 8) { return "gpr" }; return "stack" }()
			lOff := func() any { if (g1 < 8) { return g1 }; return xaFfiAlignUp(s1, 8) }()
			g2 := func() any { if (g1 < 8) { return alWrap((g1 + 1)) }; return g1 }()
			s2 := func() any { if (g1 < 8) { return s1 }; return alWrap((lOff + 8)) }()
			return xaFfiClassifyAppleA64Loop(
				alTail(ps),
				alWrap((idx + 1)),
				g2,
				fpr,
				s2,
				nfixed,
				alCons([]any{idx, "cbytes", alCons(pCls, pOff), alCons(lCls, lOff)}, acc),
			)
		} else if alTruthy(isVar) {
			off := xaFfiAlignUp(stkOff, 8)
			return xaFfiClassifyAppleA64Loop(
				alTail(ps),
				alWrap((idx + 1)),
				gpr,
				fpr,
				alWrap((off + 8)),
				nfixed,
				alCons([]any{idx, "stack", off, 8}, acc),
			)
		} else if (alTruthy(isFpr) && (fpr < 8)) {
			return xaFfiClassifyAppleA64Loop(
				alTail(ps),
				alWrap((idx + 1)),
				gpr,
				alWrap((fpr + 1)),
				stkOff,
				nfixed,
				alCons([]any{idx, "fpr", fpr, sz}, acc),
			)
		} else if ((isFpr == nil) && (gpr < 8)) {
			return xaFfiClassifyAppleA64Loop(
				alTail(ps),
				alWrap((idx + 1)),
				alWrap((gpr + 1)),
				fpr,
				stkOff,
				nfixed,
				alCons([]any{idx, "gpr", gpr, sz}, acc),
			)
		} else {
			off := xaFfiAlignUp(stkOff, sz)
			return xaFfiClassifyAppleA64Loop(
				alTail(ps),
				alWrap((idx + 1)),
				gpr,
				fpr,
				alWrap((off + sz)),
				nfixed,
				alCons([]any{idx, "stack", off, sz}, acc),
			)
		}
	}
}

// Classify FFI parameter list into `(list param-index class slot size)` entries for target descriptor `td` and `nfixed`.
func xaFfiClassifyArgs(params any, td any, nfixed any) any {
	nf := func() any { if (numberp(nfixed) && (nfixed > 0)) { return nfixed }; return 0 }()
	if alTruthy(xaTgtWin64AbiP(td)) {
		return xaFfiClassifyWin64Loop(params, 0, nil)
	} else if alTruthy(xaTgtX64P(td)) {
		return xaFfiClassifyIndep8Loop(params, 0, 0, 0, 0, 6, nil)
	} else if (alTruthy(xaTgtA64P(td)) && alTruthy(xaTgtAppleP(td))) {
		return xaFfiClassifyAppleA64Loop(params, 0, 0, 0, 0, nf, nil)
	} else {
		return xaFfiClassifyIndep8Loop(params, 0, 0, 0, 0, 8, nil)
	}
}

// Clang's modulemap lexer retains escapes in header names; reject ambiguous path bytes rather than changing the lookup path.
func xaFfiModulemapPathSafeP(path any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		c := alAt(path, i)
		return alAnd(
			(c >= 32),
			func() any {
				return alAnd(
					(!(c == 127)),
					func() any {
						return alAnd(
							(!(c == 34)),
							func() any {
								return alAnd((!(c == 92)), func() any { return xaFfiModulemapPathSafeP(path, alWrap((i + 1)), n) })
							},
						)
					},
				)
			},
		)
	}
}

// Return true when `mod-name` is a valid C identifier and not a reserved Clang/Swift modulemap directive keyword.
func xaFfiModulemapNameValidP(modName any) any {
	return alAnd(
		xaFfiCIdentP(modName),
		func() any {
			return (!alTruthy(xaFfiStrInP(
				modName,
				[]any{
					"module",
					"explicit",
					"framework",
					"extern",
					"export",
					"export_as",
					"use",
					"requires",
					"header",
					"umbrella",
					"textual",
					"private",
					"exclude",
					"link",
					"config_macros",
					"conflict",
				},
			)))
		},
	)
}

// Emit a validated Clang/Swift `module.modulemap` referencing `hdr-file` for module `mod-name`.
func xaFfiEmitModulemap(modName any, hdrFile any) any {
	if (!alTruthy(xaFfiModulemapNameValidP(modName))) {
		panic(alCat("FFI error: invalid modulemap module name: ", alStr(modName)))
	} else if ((stringp(hdrFile) == nil) || (alLen(hdrFile) == 0)) {
		panic("FFI error: modulemap header path must be a non-empty string")
	} else if (!(alTruthy(xaFfiModulemapPathSafeP(hdrFile, 0, alLen(hdrFile))))) {
		panic("FFI error: modulemap header path cannot contain quotes, backslashes, or control bytes")
	} else {
		return alCat("module ", alCat(modName, alCat(" {\n  header \"", alCat(hdrFile, "\"\n  export *\n}\n"))))
	}
}

// Collect static `ffi-callback` descriptors `(list cb-label alien-fn-name ((name ty) ...) ret-ty)` recorded in `cmod`.
func xaFfiCollectCallbacks(cmod any) any {
	return xaFfiCbDescsFrozen(alHead(xaFfiCollectCallbacksFull(cmod)), nil)
}

// Map a whitelisted read-only string runtime builtin to its `no-tc` borrowed-descriptor-aware helper, or nil.
func xaFfiCstrRtMap(nm any) any {
	if alEqual(nm, "rt_b_string_find") {
		return "rt_lib_cstr_find"
	} else if alEqual(nm, "rt_b_bytes_find_byte") {
		return "rt_lib_cstr_find_byte"
	} else if alEqual(nm, "rt_b_bytes_find_byte_in") {
		return "rt_lib_cstr_find_byte_in"
	} else if alEqual(nm, "rt_b_string_eq_at") {
		return "rt_lib_cstr_eq_at"
	} else if alEqual(nm, "rt_b_bytes_skip_ws") {
		return "rt_lib_cstr_skip_ws"
	} else if alEqual(nm, "rt_b_bytes_find_json_special") {
		return "rt_lib_cstr_find_json_special"
	} else if alEqual(nm, "rt_b_bytes_find_html_special") {
		return "rt_lib_cstr_find_html_special"
	} else {
		return nil
	}
}

// Report whether a whitelisted `rt_b_*` string builtin always returns a tagged fixnum (not a boolean).
func xaFfiCstrRtFixP(nm any) any {
	return xaBeX64LeafInP(
		nm,
		[]any{
			"rt_b_string_find",
			"rt_b_bytes_find_byte",
			"rt_b_bytes_find_byte_in",
			"rt_b_bytes_skip_ws",
			"rt_b_bytes_find_json_special",
			"rt_b_bytes_find_html_special",
		},
	)
}

// Report whether runtime routine `nm` is a cold trap or arithmetic overflow fallback safe to convert into leaf bailout.
func xaFfiCstrRtBailP(nm any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alOr(
				alAnd((alLen(nm) >= 7), func() any { return stringEqAt(nm, 0, "rt_err_") }),
				func() any {
					return alOr(
						alAnd((alLen(nm) >= 11), func() any { return stringEqAt(nm, 0, "rt_w1d_err_") }),
						func() any {
							return xaBeX64LeafInP(
								nm,
								[]any{
									"rt_prim_oob",
									"rt_prim_oob_val",
									"rt_div_zero",
									"rt_b_error",
									"rt_sb_stack_err",
									"rt_b_char_code_at",
									"rt_b_string_length",
									"rt_add2",
									"rt_sub2",
									"rt_mul2",
									"rt_div2",
									"rt_mod2",
									"rt_b_lt",
									"rt_b_le",
									"rt_b_gt",
									"rt_b_ge",
									"rt_b_num_eq",
								},
							)
						},
					)
				},
			)
		},
	)
}

// Report whether an AIR-L fact list carries `(kind string)`.
// local
func xaFfiCstrFactsStrP(facts any) any {
	if (facts == nil) {
		return nil
	} else if (pairp(alHead(facts)) &&
		alEqual(alStr(alHead(alHead(facts))), "kind") &&
		pairp(alTail(alHead(facts))) &&
		alEqual(alStr(nth(1, alHead(facts))), "string")) {
		return true
	} else {
		return xaFfiCstrFactsStrP(alTail(facts))
	}
}

// Extract SSA variable name from operand `o`, or nil.
// local
func xaFfiCstrOpVar(o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("var"))) {
		return nth(1, o)
	} else {
		return nil
	}
}

// Extract integer immediate value from operand `o`, or nil.
// local
func xaFfiCstrOpImmi(o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o))) {
		return nth(1, o)
	} else {
		return nil
	}
}

// Extract symbol string from an `imm-sym` operand, or nil.
// local
func xaFfiCstrOpSym(o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-sym"))) {
		return alStr(nth(1, o))
	} else {
		return nil
	}
}

// Report whether an AIR-L opcode is an allowed pure scalar instruction for `c-str` leaf closures.
// local
func xaFfiCstrAirOpOkP(op any) any {
	return alOr(
		xaBeX64LeafAirOpOkP(op),
		func() any {
			return xaBeX64LeafInP(op, []any{"l.add.ovf", "l.sub.ovf", "l.mul.ovf"})
		},
	)
}

// Classify a string `l.load` / `l.loadx` instruction: returns `(cons kind base-op)` or nil if disallowed.
// local
func xaFfiCstrLoadCheck(op any, args any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	nrem := xaListLen(rem)
	if ((alEqual(op, "l.load") || alEqual(op, "l.load.zext")) && (nrem == 2)) {
		b := nth(0, rem)
		d := xaFfiCstrOpImmi(nth(1, rem))
		if (alEqual(op, "l.load") && alEqual(mty, "i64") && alEqual(d, 6) && (!(xaFfiCstrOpVar(b) == nil))) {
			return alCons(alSym("len"), b)
		} else if (alEqual(mty, "i8") && numberp(d) && (d >= 14) && (!(xaFfiCstrOpVar(b) == nil))) {
			return alCons(alSym("byte"), b)
		} else {
			return nil
		}
	} else if ((alEqual(op, "l.loadx") || alEqual(op, "l.loadx.zext")) && (nrem == 4)) {
		b := nth(0, rem)
		sc := xaFfiCstrOpImmi(nth(2, rem))
		d := xaFfiCstrOpImmi(nth(3, rem))
		if (alEqual(mty, "i8") &&
			alEqual(sc, 1) &&
			numberp(d) &&
			(d >= 14) &&
			(!(xaFfiCstrOpVar(b) == nil))) {
			return alCons(alSym("bytex"), b)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Record fixnum, string, and borrowed-propagation rules for one pure instruction onto `st`.
// `st` is `(defs fix-rules str-rules bs-rules lit-p load-bases ucalls has-bail)`.
// local
func xaFfiCstrAddInstRules(op any, args any, facts any, d0 any, fnLblMap any, idx any, st any) any {
	defs := nth(0, st)
	fr := nth(1, st)
	sr := nth(2, st)
	br := nth(3, st)
	lit := nth(4, st)
	lbs := nth(5, st)
	ucs := nth(6, st)
	hb := nth(7, st)
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	if alEqual(op, "h.const") {
		if (pairp(a0) &&
			(alEq(alHead(a0), alSym("imm-i")) ||
				alEq(alHead(a0), alSym("imm-nil")) ||
				alEq(alHead(a0), alSym("imm-t")))) {
			return []any{defs, xaBeX64LeafInstRule(op, args, d0, fr), sr, br, lit, lbs, ucs, hb}
		} else if (pairp(a0) &&
			alEq(alHead(a0), alSym("imm-data")) &&
			alTruthy(xaFfiCstrFactsStrP(facts)) &&
			(!(d0 == nil))) {
			return []any{defs, fr, alCons(alCons(d0, nil), sr), br, true, lbs, ucs, hb}
		} else {
			return alSym("fail")
		}
	} else if alTruthy(xaFfiCstrAirOpOkP(op)) {
		fr1 := xaBeX64LeafInstRule(op, args, d0, fr)
		sr1 := func() any {
			if (d0 == nil) {
				return sr
			} else if (alEqual(op, "h.refine") && pairp(a0)) {
				return alCons(alCons(d0, []any{a0}), sr)
			} else if (alEqual(op, "l.select") && (xaListLen(args) == 3)) {
				return alCons(alCons(d0, alTail(args)), sr)
			} else {
				return sr
			}
		}()
		br1 := func() any {
			if (d0 == nil) {
				return br
			} else if (alEqual(op, "h.refine") && pairp(a0)) {
				return alCons(alCons(d0, []any{a0}), br)
			} else if (alEqual(op, "l.select") && (xaListLen(args) == 3)) {
				return alCons(alCons(d0, alTail(args)), br)
			} else {
				return br
			}
		}()
		return []any{defs, fr1, sr1, br1, lit, lbs, ucs, hb}
	} else if (alEqual(op, "l.load") ||
		alEqual(op, "l.load.zext") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.loadx.zext")) {
		lc := xaFfiCstrLoadCheck(op, args)
		if (lc == nil) {
			return alSym("fail")
		} else {
			return []any{defs, fr, sr, br, lit, alCons(alTail(lc), lbs), ucs, hb}
		}
	} else if alEqual(op, "call.rt") {
		rt := xaFfiCstrOpSym(a0)
		if (rt == nil) {
			return alSym("fail")
		} else if (!(xaFfiCstrRtMap(rt) == nil)) {
			fr1 := func() any { if ((!(d0 == nil)) && alTruthy(xaFfiCstrRtFixP(rt))) { return alCons(alCons(d0, nil), fr) }; return fr }()
			return []any{defs, fr1, sr, br, lit, lbs, ucs, hb}
		} else if alTruthy(xaFfiCstrRtBailP(rt)) {
			return []any{defs, fr, sr, br, lit, lbs, ucs, true}
		} else {
			return alSym("fail")
		}
	} else if alEqual(op, "call") {
		cnm := xaFfiCstrOpSym(a0)
		clbl := func() any { if (cnm == nil) { return nil }; return xaObjResolveFnLbl(cnm, fnLblMap) }()
		hit := func() any { if (clbl == nil) { return nil }; return alGet(idx, clbl) }()
		cargs := func() any { if pairp(args) { return alTail(args) }; return nil }()
		if ((hit == nil) || (!(xaListLen(cargs) == xaListLen(xaAirFnParams(alHead(hit)))))) {
			return alSym("fail")
		} else {
			fr1 := func() any { if (d0 == nil) { return fr }; return alCons(alCons(d0, []any{[]any{alSym("fn-ret"), clbl}}), fr) }()
			return []any{defs, fr1, sr, br, lit, lbs, alCons([]any{clbl, cargs, d0, nil}, ucs), hb}
		}
	} else {
		return alSym("fail")
	}
}

// Scan instructions `i..n-1` of one AIR-L block, returning updated block state or `'fail`.
// local
func xaFfiCstrScanInsts(insts any, i any, n any, fnLblMap any, idx any, st any) any {
	if (i >= n) {
		return st
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirInstOp(ins)
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		facts := xaAirInstFacts(ins)
		ndefs := xaBeX64LeafAddDefs(dsts, nth(0, st))
		if alEq(ndefs, alSym("fail")) {
			return alSym("fail")
		} else {
			d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
			st1 := []any{ndefs, nth(1, st), nth(2, st), nth(3, st), nth(4, st), nth(5, st), nth(6, st), nth(7, st)}
			st2 := xaFfiCstrAddInstRules(op, args, facts, d0, fnLblMap, idx, st1)
			if alEq(st2, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaFfiCstrScanInsts(insts, alWrap((i + 1)), n, fnLblMap, idx, st2)
			}
		}
	}
}

// Scan all blocks of an AIR-L function into a summary record, omitting outgoing edges from unconditional bailout blocks.
// `acc` is `(defs fr sr br lit lbs ucalls edges rets bpm pns bail-blks)`.
// local
func xaFfiCstrScanBlks(blks any, b any, nb any, entry any, fnLblMap any, idx any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := xaAirVBlkAt(blks, b)
		bname := xaAirBlkName(blk)
		bpm0 := nth(9, acc)
		dup := ((b > 0) && (alHas(bpm0, bname) || alEqual(bname, entry)))
		bps := func() any { if (b == 0) { return nil }; return xaAirBlkParams(blk) }()
		bnames := xaBeX64LeafNames(bps, nil)
		defs1 := xaBeX64LeafAddDefs(bps, nth(0, acc))
		insts := xaAirBlkInsts(blk)
		bst := func() any {
			if (alTruthy(dup) || alEq(defs1, alSym("fail"))) {
				return alSym("fail")
			} else {
				return xaFfiCstrScanInsts(
					insts,
					0,
					xaAirVNinsts(insts),
					fnLblMap,
					idx,
					[]any{defs1, nth(1, acc), nth(2, acc), nth(3, acc), nth(4, acc), nil, nil, nil},
				)
			}
		}()
		tm := xaAirBlkTerm(blk)
		top := xaAirTermOp(tm)
		targs := xaAirTermArgs(tm)
		if alEq(bst, alSym("fail")) {
			return alSym("fail")
		} else {
			hb := nth(7, bst)
			isTrap := (alEqual(top, "trap") || alEqual(top, "unreachable"))
			isBail := alOr(hb, func() any { return isTrap })
			bpm := func() any { if (b == 0) { return bpm0 }; return alPut(bpm0, bname, bnames) }()
			pns := xaRevPrepend(bnames, nth(10, acc))
			lbs := func() any { if alTruthy(isBail) { return nth(5, acc) }; return xaRevPrepend(nth(5, bst), nth(5, acc)) }()
			ucs := xaRevPrepend(nth(6, bst), nth(6, acc))
			bblks := func() any { if alTruthy(isBail) { return alPut(nth(11, acc), bname, true) }; return nth(11, acc) }()
			edges := nth(7, acc)
			rets := nth(8, acc)
			if ((b == 0) && alTruthy(isBail)) {
				return alSym("fail")
			} else if alTruthy(isBail) {
				return xaFfiCstrScanBlks(
					blks,
					alWrap((b + 1)),
					nb,
					entry,
					fnLblMap,
					idx,
					[]any{
						nth(0, bst),
						nth(1, bst),
						nth(2, bst),
						nth(3, bst),
						nth(4, bst),
						lbs,
						ucs,
						edges,
						rets,
						bpm,
						pns,
						bblks,
					},
				)
			} else if (alEqual(top, "ret") && (xaListLen(targs) == 1)) {
				return xaFfiCstrScanBlks(
					blks,
					alWrap((b + 1)),
					nb,
					entry,
					fnLblMap,
					idx,
					[]any{
						nth(0, bst),
						nth(1, bst),
						nth(2, bst),
						nth(3, bst),
						nth(4, bst),
						lbs,
						ucs,
						edges,
						alCons(alHead(targs), rets),
						bpm,
						pns,
						bblks,
					},
				)
			} else if (alEqual(top, "jump") &&
				(xaListLen(targs) == 1) &&
				alTruthy(xaBeX64LeafBrefP(alHead(targs))) &&
				(!(alEqual(nth(1, alHead(targs)), entry)))) {
				return xaFfiCstrScanBlks(
					blks,
					alWrap((b + 1)),
					nb,
					entry,
					fnLblMap,
					idx,
					[]any{
						nth(0, bst),
						nth(1, bst),
						nth(2, bst),
						nth(3, bst),
						nth(4, bst),
						lbs,
						ucs,
						alCons(alCons(nth(1, alHead(targs)), nth(2, alHead(targs))), edges),
						rets,
						bpm,
						pns,
						bblks,
					},
				)
			} else if (alEqual(top, "br") &&
				(xaListLen(targs) == 3) &&
				alTruthy(xaBeX64LeafBrefP(nth(1, targs))) &&
				alTruthy(xaBeX64LeafBrefP(nth(2, targs))) &&
				(!(alEqual(nth(1, nth(1, targs)), entry))) &&
				(!(alEqual(nth(1, nth(2, targs)), entry)))) {
				return xaFfiCstrScanBlks(
					blks,
					alWrap((b + 1)),
					nb,
					entry,
					fnLblMap,
					idx,
					[]any{
						nth(0, bst),
						nth(1, bst),
						nth(2, bst),
						nth(3, bst),
						nth(4, bst),
						lbs,
						ucs,
						alCons(alCons(nth(1, nth(1, targs)), nth(2, nth(1, targs))), alCons(alCons(nth(1, nth(2, targs)), nth(2, nth(2, targs))), edges)),
						rets,
						bpm,
						pns,
						bblks,
					},
				)
			} else if (alEqual(top, "tailcall.rt") && pairp(targs)) {
				rt := xaFfiCstrOpSym(alHead(targs))
				if (rt == nil) {
					return alSym("fail")
				} else if (!(xaFfiCstrRtMap(rt) == nil)) {
					rets1 := func() any { if alTruthy(xaFfiCstrRtFixP(rt)) { return rets }; return alCons([]any{alSym("non-fix")}, rets) }()
					return xaFfiCstrScanBlks(
						blks,
						alWrap((b + 1)),
						nb,
						entry,
						fnLblMap,
						idx,
						[]any{
							nth(0, bst),
							nth(1, bst),
							nth(2, bst),
							nth(3, bst),
							nth(4, bst),
							lbs,
							ucs,
							edges,
							rets1,
							bpm,
							pns,
							bblks,
						},
					)
				} else if alTruthy(xaFfiCstrRtBailP(rt)) {
					if (b == 0) {
						return alSym("fail")
					} else {
						return xaFfiCstrScanBlks(
							blks,
							alWrap((b + 1)),
							nb,
							entry,
							fnLblMap,
							idx,
							[]any{
								nth(0, bst),
								nth(1, bst),
								nth(2, bst),
								nth(3, bst),
								nth(4, bst),
								nth(5, acc),
								ucs,
								edges,
								rets,
								bpm,
								pns,
								alPut(nth(11, acc), bname, true),
							},
						)
					}
				} else {
					return alSym("fail")
				}
			} else if (alEqual(top, "tailcall") && pairp(targs)) {
				cnm := xaFfiCstrOpSym(alHead(targs))
				clbl := func() any { if (cnm == nil) { return nil }; return xaObjResolveFnLbl(cnm, fnLblMap) }()
				hit := func() any { if (clbl == nil) { return nil }; return alGet(idx, clbl) }()
				cargs := alTail(targs)
				if ((hit == nil) || (!(xaListLen(cargs) == xaListLen(xaAirFnParams(alHead(hit)))))) {
					return alSym("fail")
				} else {
					return xaFfiCstrScanBlks(
						blks,
						alWrap((b + 1)),
						nb,
						entry,
						fnLblMap,
						idx,
						[]any{
							nth(0, bst),
							nth(1, bst),
							nth(2, bst),
							nth(3, bst),
							nth(4, bst),
							lbs,
							alCons([]any{clbl, cargs, nil, true}, ucs),
							edges,
							alCons([]any{alSym("fn-ret"), clbl}, rets),
							bpm,
							pns,
							bblks,
						},
					)
				}
			} else {
				return alSym("fail")
			}
		}
	}
}

// Seed parameter rules for boolean mask `mask` (`t` adds `(param-name)` to `rules`).
// local
func xaFfiCstrMaskRules(fps any, mask any, rules any) any {
	if ((fps == nil) || (mask == nil)) {
		return rules
	} else {
		return xaFfiCstrMaskRules(
			alTail(fps),
			alTail(mask),
			func() any { if alTruthy(alHead(mask)) { return alCons(alCons(xaAirVParamName(alHead(fps)), nil), rules) }; return rules }(),
		)
	}
}

// Report whether any operand in `os` is a variable marked in map `m`.
// local
func xaFfiCstrAnyInP(os any, m any) any {
	if (os == nil) {
		return nil
	} else if alTruthy(func() any {
		v := xaFfiCstrOpVar(alHead(os))
		return alAnd((!(v == nil)), func() any { return alGet(m, v) })
	}()) {
		return true
	} else {
		return xaFfiCstrAnyInP(alTail(os), m)
	}
}

// One least-fixpoint sweep for borrowed-string membership `bsm` (union across all incoming sources).
// local
func xaFfiCstrBsSweep(rules any, bsm any, changed any) any {
	if (rules == nil) {
		return alCons(bsm, changed)
	} else {
		r := alHead(rules)
		if ((!(alTruthy(alGet(bsm, alHead(r))))) &&
			((alTail(r) == nil) || alTruthy(xaFfiCstrAnyInP(alTail(r), bsm)))) {
			return xaFfiCstrBsSweep(alTail(rules), alPut(bsm, alHead(r), true), true)
		} else {
			return xaFfiCstrBsSweep(alTail(rules), bsm, changed)
		}
	}
}

// Compute least fixpoint of `bsm` (every SSA name that may hold a borrowed `c-str` descriptor), or `'fail`.
// local
func xaFfiCstrBsFix(rules any, bsm any, fuel any) any {
	r := xaFfiCstrBsSweep(rules, bsm, nil)
	if (!alTruthy(alTail(r))) {
		return alHead(r)
	} else if (fuel <= 0) {
		return alSym("fail")
	} else {
		return xaFfiCstrBsFix(rules, alHead(r), alWrap((fuel - 1)))
	}
}

// Check whether `(op a b)` is `(op v imm)` or `(op imm v)` with `v` in `m` and immediate equal to `k`.
// local
func xaFfiCstrBinImmP(args any, m any, k any) any {
	if (!(xaListLen(args) == 2)) {
		return nil
	} else {
		v0 := xaFfiCstrOpVar(nth(0, args))
		v1 := xaFfiCstrOpVar(nth(1, args))
		i0 := xaFfiCstrOpImmi(nth(0, args))
		i1 := xaFfiCstrOpImmi(nth(1, args))
		return alOr(
			alAnd(
				(!(v0 == nil)),
				func() any {
					return alAnd(alGet(m, v0), func() any { return alEqual(i1, k) })
				},
			),
			func() any {
				return alAnd(
					(!(v1 == nil)),
					func() any {
						return alAnd(alGet(m, v1), func() any { return alEqual(i0, k) })
					},
				)
			},
		)
	}
}

// Collect `bs-bits` (`l.val.bits` of borrowed `c-str`) and `bs-sub` (`(l.sub bits 2)`) sets across non-bailout blocks.
// local
func xaFfiCstrCollectBsBits(insts any, i any, n any, bsm any, bb any, bs any) any {
	if (i >= n) {
		return alCons(bb, bs)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirInstOp(ins)
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (alEqual(op, "l.val.bits") &&
			(!(d0 == nil)) &&
			pairp(args) &&
			alTruthy(func() any {
				v := xaFfiCstrOpVar(alHead(args))
				return alAnd((!(v == nil)), func() any { return alGet(bsm, v) })
			}())) {
			return xaFfiCstrCollectBsBits(insts, alWrap((i + 1)), n, bsm, alPut(bb, d0, true), bs)
		} else if (alEqual(op, "l.sub") &&
			(!(d0 == nil)) &&
			(xaListLen(args) == 2) &&
			alTruthy(func() any {
				v := xaFfiCstrOpVar(nth(0, args))
				return alAnd((!(v == nil)), func() any { return alGet(bb, v) })
			}()) &&
			alEqual(xaFfiCstrOpImmi(nth(1, args)), 2)) {
			return xaFfiCstrCollectBsBits(insts, alWrap((i + 1)), n, bsm, bb, alPut(bs, d0, true))
		} else {
			return xaFfiCstrCollectBsBits(insts, alWrap((i + 1)), n, bsm, bb, bs)
		}
	}
}

// Verify every instruction in a non-bailout block uses `bsm`, `bb`, and `bs` only in non-escaping, pointer-oblivious ops.
// local
func xaFfiCstrCheckInstUses(insts any, i any, n any, bsm any, bb any, bs any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirInstOp(ins)
		args := xaAirInstArgs(ins)
		usesBsm := xaFfiCstrAnyInP(args, bsm)
		usesBb := xaFfiCstrAnyInP(args, bb)
		usesBs := xaFfiCstrAnyInP(args, bs)
		if (alTruthy(usesBsm) &&
			(!(alEqual(op, "h.refine") ||
				alEqual(op, "l.val.bits") ||
				alEqual(op, "l.select") ||
				alEqual(op, "l.load") ||
				alEqual(op, "l.load.zext") ||
				alEqual(op, "l.loadx") ||
				alEqual(op, "l.loadx.zext") ||
				alEqual(op, "call.rt") ||
				alEqual(op, "call")))) {
			return nil
		} else if (alTruthy(usesBsm) &&
			alEqual(op, "l.select") &&
			alTruthy(func() any {
				cv := xaFfiCstrOpVar(alHead(args))
				return alAnd((!(cv == nil)), func() any { return alGet(bsm, cv) })
			}())) {
			return nil
		} else if (alTruthy(usesBsm) &&
			(alEqual(op, "l.loadx") || alEqual(op, "l.loadx.zext")) &&
			alTruthy(func() any {
				rem := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return alTail(args) }; return args }()
				iv := xaFfiCstrOpVar(nth(1, rem))
				return alAnd((!(iv == nil)), func() any { return alGet(bsm, iv) })
			}())) {
			return nil
		} else if (alTruthy(usesBb) &&
			(!((alEqual(op, "l.and") && alTruthy(xaFfiCstrBinImmP(args, bb, 7))) ||
				((alEqual(op, "l.eq") || alEqual(op, "l.ne")) && alTruthy(xaFfiCstrBinImmP(args, bb, 7))) ||
				(alEqual(op, "l.sub") &&
					(xaListLen(args) == 2) &&
					alTruthy(func() any {
						v0 := xaFfiCstrOpVar(nth(0, args))
						return alAnd((!(v0 == nil)), func() any { return alGet(bb, v0) })
					}()) &&
					alEqual(xaFfiCstrOpImmi(nth(1, args)), 2))))) {
			return nil
		} else if (alTruthy(usesBs) && (!(alEqual(op, "l.and") && alTruthy(xaFfiCstrBinImmP(args, bs, 7))))) {
			return nil
		} else {
			return xaFfiCstrCheckInstUses(insts, alWrap((i + 1)), n, bsm, bb, bs)
		}
	}
}

// Verify non-escape and pointer-identity obliviousness across all non-bailout blocks of `blks`.
// local
func xaFfiCstrCheckBlksUses(blks any, b any, nb any, bblks any, bsm any, bb any, bs any) any {
	if (b >= nb) {
		return true
	} else {
		blk := xaAirVBlkAt(blks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		ni := xaAirVNinsts(insts)
		tm := xaAirBlkTerm(blk)
		top := xaAirTermOp(tm)
		targs := xaAirTermArgs(tm)
		if alTruthy(alGet(bblks, bname)) {
			return xaFfiCstrCheckBlksUses(blks, alWrap((b + 1)), nb, bblks, bsm, bb, bs)
		} else if (!(alTruthy(xaFfiCstrCheckInstUses(insts, 0, ni, bsm, bb, bs)))) {
			return nil
		} else if (alEqual(top, "ret") &&
			(alTruthy(xaFfiCstrAnyInP(targs, bsm)) ||
				alTruthy(xaFfiCstrAnyInP(targs, bb)) ||
				alTruthy(xaFfiCstrAnyInP(targs, bs)))) {
			return nil
		} else if (alEqual(top, "br") &&
			alTruthy(func() any {
				cv := xaFfiCstrOpVar(alHead(targs))
				return alAnd(
					(!(cv == nil)),
					func() any {
						return alOr(
							alGet(bsm, cv),
							func() any {
								return alOr(alGet(bb, cv), func() any { return alGet(bs, cv) })
							},
						)
					},
				)
			}())) {
			return nil
		} else if ((alEqual(top, "jump") || alEqual(top, "br")) &&
			alTruthy(func() any {
				ea := func() any { if alEqual(top, "jump") { return nth(2, alHead(targs)) }; return xaAppendFast(nth(2, nth(1, targs)), nth(2, nth(2, targs))) }()
				return alOr(xaFfiCstrAnyInP(ea, bb), func() any { return xaFfiCstrAnyInP(ea, bs) })
			}())) {
			return nil
		} else if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.rt")) &&
			(alTruthy(xaFfiCstrAnyInP(alTail(targs), bb)) || alTruthy(xaFfiCstrAnyInP(alTail(targs), bs)))) {
			return nil
		} else {
			return xaFfiCstrCheckBlksUses(blks, alWrap((b + 1)), nb, bblks, bsm, bb, bs)
		}
	}
}

// Collect `bs-bits` and `bs-sub` maps over all non-bailout blocks in two passes (ensuring `bb` is complete before `bs`).
// local
func xaFfiCstrBlksBsBits(blks any, b any, nb any, bblks any, bsm any, bb any, bs any) any {
	if (b >= nb) {
		return alCons(bb, bs)
	} else {
		blk := xaAirVBlkAt(blks, b)
		insts := xaAirBlkInsts(blk)
		r := func() any { if alTruthy(alGet(bblks, xaAirBlkName(blk))) { return alCons(bb, bs) }; return xaFfiCstrCollectBsBits(insts, 0, xaAirVNinsts(insts), bsm, bb, bs) }()
		return xaFfiCstrBlksBsBits(blks, alWrap((b + 1)), nb, bblks, bsm, alHead(r), alTail(r))
	}
}

// Build a boolean parameter mask indicating which call arguments are marked in map `m`.
// local
func xaFfiCstrArgsMask(args any, m any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		v := xaFfiCstrOpVar(alHead(args))
		return xaFfiCstrArgsMask(alTail(args), m, alCons(((!(v == nil)) && (!(alGet(m, v) == nil))), acc))
	}
}

// Build initial `(list bs-mask str-mask fix-mask)` for root export `params`.
// local
func xaFfiCstrRootMasks(params any, bacc any, facc any) any {
	if (params == nil) {
		bm := reverse(bacc)
		return []any{bm, bm, reverse(facc)}
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		return xaFfiCstrRootMasks(
			alTail(params),
			alCons(alEqual(fty, "c-str"), bacc),
			alCons(xaBeX64LeafIntFtyP(fty), facc),
		)
	}
}

// Merge two boolean masks componentwise: logical OR when `or-p` is true, logical AND otherwise.
// local
func xaFfiCstrMergeMask(a any, b any, orP any, acc any) any {
	if ((a == nil) || (b == nil)) {
		return reverse(acc)
	} else {
		return xaFfiCstrMergeMask(
			alTail(a),
			alTail(b),
			orP,
			alCons(func() any { if alTruthy(orP) { return alOr(alHead(a), func() any { return alHead(b) }) }; return alAnd(alHead(a), func() any { return alHead(b) }) }(), acc),
		)
	}
}

// Verify one AIR-L function under `(bs-mask str-mask fix-mask)`, returning `(fr rets has-lit ucalls bsm sm fm-loc)` or `'fail`.
// local
func xaFfiCstrVerifyOne(fn any, bsMask any, strMask any, fixMask any, fnLblMap any, idx any) any {
	fps := xaAirFnParams(fn)
	rets := xaAirFnRets(fn)
	blks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blks)
	b0 := func() any { if (nb > 0) { return xaAirVBlkAt(blks, 0) }; return nil }()
	defs0 := xaBeX64LeafAddDefs(fps, map[any]any{})
	st := func() any {
		if ((b0 == nil) ||
			alEq(defs0, alSym("fail")) ||
			(!alTruthy(xaBeX64LeafAllValP(fps))) ||
			(!(pairp(rets) && (alTail(rets) == nil) && alTruthy(xaAirVTypeIsP(alHead(rets), "val")))) ||
			(!(xaListLen(fps) == xaListLen(bsMask))) ||
			(!(alEqual(xaBeX64LeafNames(xaAirBlkParams(b0), nil), xaBeX64LeafNames(fps, nil))))) {
			return alSym("fail")
		} else {
			return xaFfiCstrScanBlks(
				blks,
				0,
				nb,
				xaAirBlkName(b0),
				fnLblMap,
				idx,
				[]any{
					defs0,
					xaFfiCstrMaskRules(fps, fixMask, nil),
					xaFfiCstrMaskRules(fps, strMask, nil),
					xaFfiCstrMaskRules(fps, bsMask, nil),
					nil,
					nil,
					nil,
					nil,
					nil,
					map[any]any{},
					nil,
					map[any]any{},
				},
			)
		}
	}()
	srcs := func() any { if alEq(st, alSym("fail")) { return alSym("fail") }; return xaBeX64LeafEdgeSrcs(nth(7, st), nth(9, st), map[any]any{}) }()
	fr := func() any { if alEq(srcs, alSym("fail")) { return nil }; return xaBeX64LeafBparamRules(nth(10, st), srcs, nth(1, st)) }()
	sr := func() any { if alEq(srcs, alSym("fail")) { return nil }; return xaBeX64LeafBparamRules(nth(10, st), srcs, nth(2, st)) }()
	br := func() any { if alEq(srcs, alSym("fail")) { return nil }; return xaBeX64LeafBparamRules(nth(10, st), srcs, nth(3, st)) }()
	sm := func() any { if alEq(srcs, alSym("fail")) { return alSym("fail") }; return xaBeX64LeafFmFix(sr, xaBeX64LeafFmInit(sr, map[any]any{}), alWrap((xaListLen(sr) + 1))) }()
	bsm := func() any { if alEq(sm, alSym("fail")) { return alSym("fail") }; return xaFfiCstrBsFix(br, map[any]any{}, alWrap((xaListLen(br) + 2))) }()
	fmLocal := func() any { if alEq(bsm, alSym("fail")) { return alSym("fail") }; return xaBeX64LeafFmFix(fr, xaBeX64LeafFmInit(fr, map[any]any{}), alWrap((xaListLen(fr) + 1))) }()
	if (alEq(sm, alSym("fail")) ||
		alEq(bsm, alSym("fail")) ||
		alEq(fmLocal, alSym("fail")) ||
		(!(alTruthy(xaBeX64LeafAllFixP(nth(5, st), sm))))) {
		return alSym("fail")
	} else {
		bblks := nth(11, st)
		p1 := xaFfiCstrBlksBsBits(blks, 0, nb, bblks, bsm, map[any]any{}, map[any]any{})
		p2 := xaFfiCstrBlksBsBits(blks, 0, nb, bblks, bsm, alHead(p1), alTail(p1))
		if (!(alTruthy(xaFfiCstrCheckBlksUses(blks, 0, nb, bblks, bsm, alHead(p2), alTail(p2))))) {
			return alSym("fail")
		} else {
			return []any{fr, nth(8, st), nth(4, st), nth(6, st), bsm, sm, fmLocal}
		}
	}
}

// Enqueue call-site targets from `ucalls` onto `wl`, merging `(bs-mask str-mask fix-mask)` when a callee is revisited.
// local
func xaFfiCstrEnqCalls(ucalls any, bsm any, sm any, fmLoc any, masks any, wl any, order any) any {
	if (ucalls == nil) {
		return []any{masks, wl, order}
	} else {
		uc := alHead(ucalls)
		clbl := nth(0, uc)
		cargs := nth(1, uc)
		nbm := xaFfiCstrArgsMask(cargs, bsm, nil)
		nsm := xaFfiCstrArgsMask(cargs, sm, nil)
		nfm := xaFfiCstrArgsMask(cargs, fmLoc, nil)
		prev := alGet(masks, clbl)
		if (prev == nil) {
			return xaFfiCstrEnqCalls(
				alTail(ucalls),
				bsm,
				sm,
				fmLoc,
				alPut(masks, clbl, []any{nbm, nsm, nfm}),
				alCons(clbl, wl),
				alCons(clbl, order),
			)
		} else {
			mbm := xaFfiCstrMergeMask(nth(0, prev), nbm, true, nil)
			msm := xaFfiCstrMergeMask(nth(1, prev), nsm, nil, nil)
			mfm := xaFfiCstrMergeMask(nth(2, prev), nfm, nil, nil)
			if (alEqual(mbm, nth(0, prev)) && alEqual(msm, nth(1, prev)) && alEqual(mfm, nth(2, prev))) {
				return xaFfiCstrEnqCalls(alTail(ucalls), bsm, sm, fmLoc, masks, wl, order)
			} else {
				return xaFfiCstrEnqCalls(
					alTail(ucalls),
					bsm,
					sm,
					fmLoc,
					alPut(masks, clbl, []any{mbm, msm, mfm}),
					alCons(clbl, wl),
					order,
				)
			}
		}
	}
}

// Check operand `o` under fixnum map `fm` and closure return-fixnum map `fn-fm`.
// local
func xaFfiCstrOpFixP(o any, fm any, fnFm any) any {
	if alTruthy(xaBeX64LeafFixOpndP(o, fm)) {
		return true
	} else if (pairp(o) && alEq(alHead(o), alSym("fn-ret"))) {
		return (!(alGet(fnFm, nth(1, o)) == nil))
	} else {
		return nil
	}
}

// Report whether every operand in `os` holds a tagged fixnum under `fm` and `fn-fm`.
// local
func xaFfiCstrAllOpFixP(os any, fm any, fnFm any) any {
	if (os == nil) {
		return true
	} else if alTruthy(xaFfiCstrOpFixP(alHead(os), fm, fnFm)) {
		return xaFfiCstrAllOpFixP(alTail(os), fm, fnFm)
	} else {
		return nil
	}
}

// One sweep of `xa-ffi-cstr-fm-fix` with `fn-ret` dependencies.
// local
func xaFfiCstrFmSweep(rules any, fm any, fnFm any, changed any) any {
	if (rules == nil) {
		return alCons(fm, changed)
	} else {
		r := alHead(rules)
		if (alTruthy(alGet(fm, alHead(r))) && (!(alTruthy(xaFfiCstrAllOpFixP(alTail(r), fm, fnFm))))) {
			return xaFfiCstrFmSweep(alTail(rules), alPut(fm, alHead(r), nil), fnFm, true)
		} else {
			return xaFfiCstrFmSweep(alTail(rules), fm, fnFm, changed)
		}
	}
}

// Greatest fixpoint for one function's fixnum map given closure `fn-fm`.
// local
func xaFfiCstrFmFix(rules any, fm any, fnFm any, fuel any) any {
	r := xaFfiCstrFmSweep(rules, fm, fnFm, nil)
	if (!alTruthy(alTail(r))) {
		return alHead(r)
	} else if (fuel <= 0) {
		return alSym("fail")
	} else {
		return xaFfiCstrFmFix(rules, alHead(r), fnFm, alWrap((fuel - 1)))
	}
}

// One greatest-fixpoint sweep across all verified functions in `order` for closure return-fixnum proof.
// local
func xaFfiCstrFnFixSweep(order any, summaries any, fnFm any, changed any) any {
	if (order == nil) {
		return alCons(fnFm, changed)
	} else {
		lbl := alHead(order)
		if (!(alTruthy(alGet(fnFm, lbl)))) {
			return xaFfiCstrFnFixSweep(alTail(order), summaries, fnFm, changed)
		} else {
			sum := alGet(summaries, lbl)
			fr := nth(0, sum)
			rets := nth(1, sum)
			fm := xaFfiCstrFmFix(fr, xaBeX64LeafFmInit(fr, map[any]any{}), fnFm, alWrap((xaListLen(fr) + 1)))
			if ((!(alEq(fm, alSym("fail")))) && alTruthy(xaFfiCstrAllOpFixP(rets, fm, fnFm))) {
				return xaFfiCstrFnFixSweep(alTail(order), summaries, fnFm, changed)
			} else {
				return xaFfiCstrFnFixSweep(alTail(order), summaries, alPut(fnFm, lbl, nil), true)
			}
		}
	}
}

// Run closure return-fixnum greatest fixpoint over `order`.
// local
func xaFfiCstrFnFixAll(order any, summaries any, fnFm any, fuel any) any {
	r := xaFfiCstrFnFixSweep(order, summaries, fnFm, nil)
	if (!alTruthy(alTail(r))) {
		return alHead(r)
	} else if (fuel <= 0) {
		return map[any]any{}
	} else {
		return xaFfiCstrFnFixAll(order, summaries, alHead(r), alWrap((fuel - 1)))
	}
}

// Seed `fn-fm` with `t` for every function label in `order`.
// local
func xaFfiCstrInitFnFm(order any, m any) any {
	if (order == nil) {
		return m
	} else {
		return xaFfiCstrInitFnFm(alTail(order), alPut(m, alHead(order), true))
	}
}

// Collect direct callee labels from call-site list `ucalls`.
// local
func xaFfiCstrUcLbls(ucalls any, acc any) any {
	if (ucalls == nil) {
		return acc
	} else {
		return xaFfiCstrUcLbls(alTail(ucalls), alCons(nth(0, alHead(ucalls)), acc))
	}
}

// Report whether `target` is reachable from `wl` along call graph `cg` (all tail and non-tail edges).
// local
func xaFfiCstrCgReachesP(wl any, target any, cg any, seen any) any {
	if (wl == nil) {
		return nil
	} else if alEqual(alHead(wl), target) {
		return true
	} else if alTruthy(alGet(seen, alHead(wl))) {
		return xaFfiCstrCgReachesP(alTail(wl), target, cg, seen)
	} else {
		return xaFfiCstrCgReachesP(
			xaFfiCstrUcLbls(alGet(cg, alHead(wl)), alTail(wl)),
			target,
			cg,
			alPut(seen, alHead(wl), true),
		)
	}
}

// Verify no non-tail call edge of `u` lies on a cycle in `cg` (bounds total stack depth to O(|order|)).
// local
func xaFfiCstrUAcyclicP(u any, ucalls any, cg any) any {
	if (ucalls == nil) {
		return true
	} else if alTruthy(nth(3, alHead(ucalls))) {
		return xaFfiCstrUAcyclicP(u, alTail(ucalls), cg)
	} else if alTruthy(xaFfiCstrCgReachesP([]any{nth(0, alHead(ucalls))}, u, cg, map[any]any{})) {
		return nil
	} else {
		return xaFfiCstrUAcyclicP(u, alTail(ucalls), cg)
	}
}

// Verify the closure call graph has no cycle containing any stack-growing non-tail call.
// local
func xaFfiCstrCgAcyclicP(order any, cg any) any {
	if (order == nil) {
		return true
	} else if alTruthy(xaFfiCstrUAcyclicP(alHead(order), alGet(cg, alHead(order)), cg)) {
		return xaFfiCstrCgAcyclicP(alTail(order), cg)
	} else {
		return nil
	}
}

// Verify transitive closure of pure user functions from `flbl`; returns `(order summaries has-lit cg)` or nil.
// local
func xaFfiCstrVerifyClosureWl(wl any, fnLblMap any, idx any, masks any, summaries any, order any, hasLit any, cg any, fuel any) any {
	if (wl == nil) {
		return []any{reverse(order), summaries, hasLit, cg}
	} else if ((fuel <= 0) || (xaListLen(order) > 16)) {
		return nil
	} else {
		lbl := alHead(wl)
		hit := alGet(idx, lbl)
		ms := alGet(masks, lbl)
		res := func() any { if (hit == nil) { return alSym("fail") }; return xaFfiCstrVerifyOne(alHead(hit), nth(0, ms), nth(1, ms), nth(2, ms), fnLblMap, idx) }()
		if alEq(res, alSym("fail")) {
			return nil
		} else {
			enq := xaFfiCstrEnqCalls(nth(3, res), nth(4, res), nth(5, res), nth(6, res), masks, alTail(wl), order)
			lit1 := alOr(hasLit, func() any { return nth(2, res) })
			return xaFfiCstrVerifyClosureWl(
				nth(1, enq),
				fnLblMap,
				idx,
				nth(0, enq),
				alPut(summaries, lbl, []any{nth(0, res), nth(1, res)}),
				nth(2, enq),
				lit1,
				alPut(cg, lbl, nth(3, res)),
				alWrap((fuel - 1)),
			)
		}
	}
}

// Run full AIR-L closure verification for export root `(flbl, params, ret-ty)`; returns `(order has-lit root-called)` or nil.
func xaFfiCstrAirClosureOk(flbl any, params any, retTy any, fnLblMap any, idx any) any {
	rm := xaFfiCstrRootMasks(params, nil, nil)
	r := xaFfiCstrVerifyClosureWl(
		[]any{flbl},
		fnLblMap,
		idx,
		alPut(map[any]any{}, flbl, rm),
		map[any]any{},
		[]any{flbl},
		nil,
		map[any]any{},
		64,
	)
	if (r == nil) {
		return nil
	} else {
		order := nth(0, r)
		sums := nth(1, r)
		hasLit := nth(2, r)
		cg := nth(3, r)
		rcalled := xaFfiCstrCgReachesP(xaFfiCstrUcLbls(alGet(cg, flbl), nil), flbl, cg, map[any]any{})
		if (!(alTruthy(xaFfiCstrCgAcyclicP(order, cg)))) {
			return nil
		} else if (!alTruthy(xaFfiCstrRetFixP(retTy))) {
			return []any{order, hasLit, rcalled}
		} else {
			fnFm := xaFfiCstrFnFixAll(
				order,
				sums,
				xaFfiCstrInitFnFm(order, map[any]any{}),
				alWrap((xaListLen(order) + 2)),
			)
			if alTruthy(alGet(fnFm, flbl)) {
				return []any{order, hasLit, rcalled}
			} else {
				return nil
			}
		}
	}
}

