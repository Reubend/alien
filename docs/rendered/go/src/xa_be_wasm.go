// [Alien pure view (go) | 258 fns, 0 structs | 5 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// Thread-context base address (TC slots of docs/AIR.md Appendix B, 128 KiB).
func xaBeWasmTcBase() any {
	return 4096
}

// Lowest address of the shadow root stack (1 MiB, 192 KiB under --wasm-compact; grows down from xa-be-wasm-shadow-hi).
func xaBeWasmShadowLo() any {
	return 135168
}

// One-past-highest shadow stack address (initial $ssp): --wasm-stack-size <KiB> when set, else 192 KiB compact / 1 MiB default.
func xaBeWasmShadowHi(mc any) any {
	sk := xaBeWasmO(mc, "stack-kib")
	if alTruthy(alGet(mc, "mcu-nogc")) {
		return 36864
	} else if numberp(sk) {
		return alWrap((xaBeWasmShadowLo() + alWrap((sk * 1024))))
	} else if alTruthy(xaBeWasmO(mc, "compact")) {
		return 331776
	} else {
		return 1183744
	}
}

// Output capture buffer used by wasm32-unknown-unknown writes, right above the shadow stack.
func xaBeWasmOutbuf(mc any) any {
	return xaBeWasmShadowHi(mc)
}

// Output capture buffer capacity in bytes (1 MiB, 4 KiB under --wasm-compact).
func xaBeWasmOutbufCap(mc any) any {
	if alTruthy(xaBeWasmO(mc, "compact")) {
		return 4096
	} else {
		return 1048576
	}
}

// NUL-terminated last-error buffer returned by `alien_last_error` (4 KiB, right after the output buffer).
func xaBeWasmLasterr(mc any) any {
	return (xaBeWasmOutbuf(mc) + xaBeWasmOutbufCap(mc))
}

// Scratch cells for capture length, exit code, WASI ciovec, errno scratch and the clock result.
func xaBeWasmScratch(mc any) any {
	return (xaBeWasmLasterr(mc) + 4096)
}

// Base address of the static data image (runtime + user data).
func xaBeWasmDataBase(mc any) any {
	return (xaBeWasmScratch(mc) + 4096)
}

// Initial extent of the non-moving host FFI exchange arena after static data (4 MiB, 64 KiB under --wasm-compact).
func xaBeWasmFfiSize(mc any) any {
	if alTruthy(alGet(mc, "mcu-nogc")) {
		return 0
	} else if alTruthy(xaBeWasmO(mc, "compact")) {
		return 65536
	} else {
		return 4194304
	}
}

// Default maximum linear memory pages (256 MiB; override via --wasm-max-pages up to 65536 = 4 GiB).
func xaBeWasmMaxPages() any {
	return 4096
}

// Global index of the heap pointer ($hp).
func xaBeWasmGHp() any {
	return 0
}

// Global index of the heap limit ($hl).
func xaBeWasmGHl() any {
	return 1
}

// Global index of the current shadow frame pointer ($fp, 0 = none).
func xaBeWasmGFp() any {
	return 2
}

// Global index of the shadow stack pointer ($ssp, lowest used byte).
func xaBeWasmGSsp() any {
	return 3
}

// Global index of the current closure ($clo, read by l.clo.self).
func xaBeWasmGClo() any {
	return 4
}

// Global index of the dynamic result count ($mvn, i32).
func xaBeWasmGMvn() any {
	return 5
}

// Global index of extra result register k (1..7).
func xaBeWasmGMv(k any) any {
	return alWrap((5 + k))
}

// Global index of the memory limit minus the 4 KiB guard ($memlim4k, i64).
func xaBeWasmGMemlim() any {
	return 13
}

// Global index of the runtime-initialized flag ($inited, i32).
func xaBeWasmGInited() any {
	return 14
}

// Global index of the FFI arena bump pointer ($ffibrk, i64).
func xaBeWasmGFfibrk() any {
	return 15
}

// Global index of the FFI arena end ($ffiend, i64).
func xaBeWasmGFfiend() any {
	return 16
}

// Global index of the allocation stress flag (i32, off by default).
func xaBeWasmGGcStress() any {
	return 17
}

// Global index of the number of collections requested by the stress flag.
func xaBeWasmGGcStressCount() any {
	return 18
}

// Global index of the in-wasm flag ($act, i32): set while an export-c wrapper or the entry point runs wasm code and
// cleared around host import calls, so a host entry that still finds it set knows an uncatchable trap killed the
// previous activation.
func xaBeWasmGAct() any {
	return 19
}

// Global index of the innermost suspended host import record ($imp_rec, i64 shadow-stack address, 0 = none).
func xaBeWasmGImpRec() any {
	return 20
}

// Per-width limit globals ($memlim4k - nb for nb = 1, 2, 4, 8, 16) of the inline bounds check, or nil for other widths.
func xaBeWasmGLim(nb any) any {
	if (nb == 1) {
		return 21
	} else if (nb == 2) {
		return 22
	} else if (nb == 4) {
		return 23
	} else if (nb == 8) {
		return 24
	} else if (nb == 16) {
		return 25
	} else {
		return nil
	}
}

// Global index of the cached current shadow-frame root-slot base ($tsb, i32 linear address, mirrors $fp - 8*(N+1)).
func xaBeWasmGTsb() any {
	return 26
}

// Lowest shadow-stack address ordinary functions may allocate down to; the 64 KiB red zone below it is reserved for
// noguard runtime routines (the fatal-error path) so reporting an overflow never needs more stack.
func xaBeWasmShadowSoft() any {
	return alWrap((xaBeWasmShadowLo() + 65536))
}

// Absolute address of the with-arena depth TC slot (TC[65496]).
func xaBeWasmTcArenaDepth() any {
	return alWrap((xaBeWasmTcBase() + 65496))
}

// Absolute address of the FFI cleanup list head TC slot (TC[70064], ffi-cleanup-top).
func xaBeWasmTcFfiTop() any {
	return alWrap((xaBeWasmTcBase() + 70064))
}

// Absolute address of the c-str scratch arena top offset (TC[70080]).
func xaBeWasmTcCstrTop() any {
	return alWrap((xaBeWasmTcBase() + 70080))
}

// Absolute address of the saved with-arena snapshot stack head (TC[70088], wasm32 fresh-arena tasks).
func xaBeWasmTcArenaSave() any {
	return alWrap((xaBeWasmTcBase() + 70088))
}

// Bytes of a host import record on the shadow stack: {prev record, $fp, arena depth, FFI cleanup head, c-str scratch
// top, $act} at offsets 0..40.
func xaBeWasmHostRecSize() any {
	return 48
}

// Static message reported by rt_wasm_oob_trap (formatted like rt_fatal_str output).
func xaBeWasmMsgOob() any {
	return "LispError: Memory access out of bounds\n"
}

// Static message reported by rt_wasm_stack_trap when the shadow stack floor is reached.
func xaBeWasmMsgStk() any {
	return "LispError: Stack overflow\n"
}

// Type index of the uniform closure signature (env i64, argv i32, argc i32) -> i64.
func xaBeWasmCloType() any {
	return 0
}

// Type index of the empty () -> () signature (exception tags).
func xaBeWasmVoidType() any {
	return 1
}

// Exception tag index used to unwind the wasm stack on process exit (unknown-unknown and lib modes).
func xaBeWasmExitTag() any {
	return 0
}

// Exception tag index used by catch-return / xa-try non-local exits.
func xaBeWasmNlxTag() any {
	return 1
}

// Round up to a multiple of a power-of-two alignment.
func xaBeWasmAlign(n any, a any) any {
	return (alDiv((n + (a - 1)), a) * a)
}

// Thread-last friendly map update (`(->> m (xa-be-wasm-mput k v))` == `(put m k v)`).
func xaBeWasmMput(k any, v any, m any) any {
	return alPut(m, k, v)
}

// Fetch a string-keyed entry from a persistent map context, or nil.
func xaBeWasmMg(m any, k any) any {
	return alGet(m, k)
}

// Prepend every element of a forward list onto a reversed accumulator.
func xaBeWasmRevcat(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeWasmRevcat(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Expand a list of string keys into (equal v ...) tests for xa-be-wasm-str-case.
// local
func xaBeWasmStrEqs(v any, ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmStrEqs(v, alTail(ks), alCons([]any{alSym("equal"), v, alHead(ks)}, acc))
	}
}

// Lower xa-be-wasm-str-case clauses into cond clauses (supports string, list of strings, or else/t).
// local
func xaBeWasmStrClauses(v any, cls any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		pat := alHead(cl)
		body := alTail(cl)
		if (symbolp(pat) && (alEq(pat, true) || alEqual(stringDowncase(alStr(pat)), "else"))) {
			return xaBeWasmStrClauses(v, alTail(cls), alCons(alCons(true, body), acc))
		} else if stringp(pat) {
			return xaBeWasmStrClauses(v, alTail(cls), alCons(alCons([]any{alSym("equal"), v, pat}, body), acc))
		} else if (pairp(pat) && (alTail(pat) == nil) && stringp(alHead(pat))) {
			return xaBeWasmStrClauses(
				v,
				alTail(cls),
				alCons(alCons([]any{alSym("equal"), v, alHead(pat)}, body), acc),
			)
		} else if pairp(pat) {
			return xaBeWasmStrClauses(
				v,
				alTail(cls),
				alCons(alCons(alCons(alSym("or"), xaBeWasmStrEqs(v, pat, nil)), body), acc),
			)
		} else {
			panic("xa-be-wasm-str-case: invalid key pattern")
		}
	}
}

// Stage-0 string dispatch macro expanding to cond over equal tests with single scrutinee evaluation.
// macro
func xaBeWasmStrCase(v any, clauses ...any) any {
	if (symbolp(v) && (!(v == nil)) && (!(alEq(v, true)))) {
		return alCons(alSym("cond"), xaBeWasmStrClauses(v, clauses, nil))
	} else {
		sv := alQuasiquote(alSym("v#"))
		return alQuasiquote(alList(alSym("let"), alList(alList(alUnquote(sv), alUnquote(v))), alUnquote(alCons(alSym("cond"), xaBeWasmStrClauses(sv, clauses, nil)))))
	}
}

// Lower one xa-be-wasm-asm step into a forward list of ->> pipeline forms; unknown forms pass through unchanged.
// local
func xaBeWasmAsmStep(form any) any {
	if (symbolp(form) && (!(form == nil)) && (!(alEq(form, true)))) {
		return []any{form}
	} else if (pairp(form) && symbolp(alHead(form))) {
		h := stringDowncase(alStr(alHead(form)))
		a := alTail(form)
		return xaBeWasmStrCase(
			h,
			"lget"([]any{alCons(alSym("xa-obj-wasm-local-get"), a)}),
			"lset"([]any{alCons(alSym("xa-obj-wasm-local-set"), a)}),
			"ltee"([]any{alCons(alSym("xa-obj-wasm-local-tee"), a)}),
			"gget"([]any{alCons(alSym("xa-obj-wasm-global-get"), a)}),
			"gset"([]any{alCons(alSym("xa-obj-wasm-global-set"), a)}),
			"i32"([]any{alCons(alSym("xa-obj-wasm-i32-const"), a)}),
			"i64"([]any{alCons(alSym("xa-obj-wasm-i64-const"), a)}),
			"f64b"([]any{alCons(alSym("xa-obj-wasm-f64-const-bits"), a)}),
			"op"([]any{alCons(alSym("xa-obj-wasm-op"), a)}),
			"mem"([]any{alCons(alSym("xa-obj-wasm-mem"), a)}),
			"call"([]any{alCons(alSym("xa-obj-wasm-call"), a)}),
			"call-fn"([]any{[]any{alSym("xa-obj-wasm-call"), []any{alSym("xa-be-wasm-fidx"), alHead(a), alHead(alTail(a))}}}),
			"rcall"([]any{alCons(alSym("xa-be-wasm-rcall"), a)}),
			"icall"([]any{alCons(alSym("xa-obj-wasm-call-indirect"), a)}),
			"ricall"([]any{alCons(alSym("xa-be-wasm-ricall"), a)}),
			"if"([]any{alCons(alSym("xa-obj-wasm-if"), a)}),
			"else"([]any{[]any{alSym("xa-obj-wasm-else")}}),
			"end"([]any{[]any{alSym("xa-obj-wasm-end")}}),
			"br"([]any{alCons(alSym("xa-obj-wasm-br"), a)}),
			"drop"([]any{[]any{alSym("xa-obj-wasm-drop")}}),
			"ret"([]any{[]any{alSym("xa-obj-wasm-return")}}),
			"unreach"([]any{[]any{alSym("xa-obj-wasm-unreachable")}}),
			"select"([]any{[]any{alSym("xa-obj-wasm-select")}}),
			"try"([]any{alCons(alSym("xa-obj-wasm-try"), a)}),
			"catch"([]any{alCons(alSym("xa-obj-wasm-catch"), a)}),
			"catch-all"([]any{[]any{alSym("xa-obj-wasm-catch-all")}}),
			"rethrow"([]any{alCons(alSym("xa-obj-wasm-rethrow"), a)}),
			"throw"([]any{alCons(alSym("xa-obj-wasm-throw"), a)}),
			"mcopy"([]any{[]any{alSym("xa-obj-wasm-memory-copy")}}),
			"mfill"([]any{[]any{alSym("xa-obj-wasm-memory-fill")}}),
			"msize"([]any{[]any{alSym("xa-obj-wasm-memory-size")}}),
			"mgrow"([]any{[]any{alSym("xa-obj-wasm-memory-grow")}}),
			"trap-if"(
				[]any{
					[]any{alSym("xa-obj-wasm-if"), 64},
					[]any{alSym("xa-obj-wasm-call"), []any{alSym("xa-be-wasm-fidx"), alHead(a), alHead(alTail(a))}},
					[]any{alSym("xa-obj-wasm-unreachable")},
					[]any{alSym("xa-obj-wasm-end")},
				},
			),
			else_([]any{form}),
		)
	} else {
		panic("xa-be-wasm-asm: invalid instruction form")
	}
}

// Tail-recursively lower all xa-be-wasm-asm forms into a forward list of ->> steps.
// local
func xaBeWasmAsmSteps(ops any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmAsmSteps(alTail(ops), xaBeWasmRevcat(xaBeWasmAsmStep(alHead(ops)), acc))
	}
}

// Stage-0 macro threading concise Wasm instructions and helpers onto a reversed byte accumulator via ->>.
// macro
func xaBeWasmAsm(acc any, ops ...any) any {
	return alCons(alSym("->>"), alCons(acc, xaBeWasmAsmSteps(ops, nil)))
}

// Append a reversed-accumulator fragment (newest first) onto another reversed accumulator.
func xaBeWasmAccAppend(fragRev any, acc any) any {
	return xaBeWasmRevcat(reverse(fragRev), acc)
}

// Map an AIR type to its wasm valtype byte (126 i64 for val/int/ptr, 127 i32 for b1, 124 f64, 125 f32, 123 v128).
func xaBeWasmVt(ty any) any {
	s := func() any {
		if stringp(ty) {
			return ty
		} else if symbolp(ty) {
			return alStr(ty)
		} else if pairp(ty) {
			return "vec"
		} else {
			return "val"
		}
	}()
	if alEqual(s, "f64") {
		return 124
	} else if alEqual(s, "f32") {
		return 125
	} else if alEqual(s, "b1") {
		return 127
	} else if alEqual(s, "vec") {
		return 123
	} else {
		return 126
	}
}

// Normalize an AIR type to a plain string name ("vec" for SIMD vector types).
func xaBeWasmTyname(ty any) any {
	if stringp(ty) {
		return ty
	} else if symbolp(ty) {
		return alStr(ty)
	} else if pairp(ty) {
		return "vec"
	} else {
		return "val"
	}
}

// Map an AIR result-type list to the wasm result list (first result only; extras travel in $mv globals).
func xaBeWasmResVts(rets any) any {
	if (rets == nil) {
		return nil
	} else {
		return []any{xaBeWasmVt(alHead(rets))}
	}
}

// Map an AIR parameter list ((name type facts) ...) to wasm valtypes.
func xaBeWasmParamVts(params any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmParamVts(alTail(params), alCons(xaBeWasmVt(xaAirVParamType(alHead(params))), acc))
	}
}

// Return a list of n copies of x.
func xaBeWasmRepeat(x any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaBeWasmRepeat(x, alWrap((n - 1)), alCons(x, acc))
	}
}

// Push an address placeholder for data label `lbl` + `addend` as an `i64.const` (resolved after data layout).
func xaBeWasmAddr64(lbl any, addend any, acc any) any {
	return alCons([]any{alSym("a64"), lbl, addend}, acc)
}

// Push an address placeholder for data label `lbl` + `addend` as an `i32.const`.
func xaBeWasmAddr32(lbl any, addend any, acc any) any {
	return alCons([]any{alSym("a32"), lbl, addend}, acc)
}

// Expand a reversed body accumulator with address and thunk-slot placeholders into a forward byte list using
// `amap` and `thunks`; `(tbr)` trap branches pass through to the post-pass of xa-obj-wasm-pp-body.
func xaBeWasmResolveBody(rev any, amap any, thunks any, out any) any {
	if (rev == nil) {
		return out
	} else {
		x := alHead(rev)
		if (pairp(x) && (alEq(alHead(x), alSym("a64")) || alEq(alHead(x), alSym("a32")))) {
			lbl := nth(1, x)
			a := alGet(amap, lbl)
			_ = func() any { if (a == nil) { return func() any { panic(alCat("xa-be-wasm: unresolved data label ", alStr(lbl))) }() }; return true }()
			v := (a + nth(2, x))
			bs := func() any { if alEq(alHead(x), alSym("a64")) { return xaObjWasmI64Const(v, nil) }; return xaObjWasmI32Const(v, nil) }()
			return xaBeWasmResolveBody(alTail(rev), amap, thunks, xaBeWasmRevcat(bs, out))
		} else if (pairp(x) && alEq(alHead(x), alSym("tslot"))) {
			fnm := nth(1, x)
			sl := func() any { if (thunks == nil) { return nil }; return alGet(thunks, fnm) }()
			_ = func() any { if (sl == nil) { return func() any { panic(alCat("xa-be-wasm: unresolved thunk slot ", alStr(fnm))) }() }; return true }()
			bs := xaObjWasmI64Const(sl, nil)
			return xaBeWasmResolveBody(alTail(rev), amap, thunks, xaBeWasmRevcat(bs, out))
		} else {
			return xaBeWasmResolveBody(alTail(rev), amap, thunks, alCons(x, out))
		}
	}
}

// Return types of the hand-written wasm intrinsics called from Alien-S routines (added to the lowering sigs).
func xaBeWasmIntrinsicSigs(m any) any {
	__th_1 := m
	__th_2 := xaSbPut("rt_wasm_memory_size", []any{"i64"}, __th_1)
	__th_3 := xaSbPut("rt_wasm_memory_grow", []any{"i64"}, __th_2)
	__th_4 := xaSbPut("rt_wasm_host_write", []any{"i64"}, __th_3)
	__th_5 := xaSbPut("rt_wasm_host_read", []any{"i64"}, __th_4)
	__th_6 := xaSbPut("rt_wasm_host_exit", nil, __th_5)
	__th_7 := xaSbPut("rt_wasm_clock_ns", []any{"i64"}, __th_6)
	__th_8 := xaSbPut("rt_wasm_wall_ns", []any{"i64"}, __th_7)
	return xaSbPut("rt_wasm_stack_trap", nil, __th_8)
}

// Wasm emulation of the Linux syscalls the portable runtime issues, plus fail-closed reporting helpers.
func xaBeWasmRtSysRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_wasm_sys_mmap",
			[]any{
				[]any{alSym("addr"), alSym("i64")},
				[]any{alSym("len"), alSym("i64")},
				[]any{alSym("prot"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("!="), alSym("fd"), -1}, []any{alSym("ret"), -19}},
			[]any{alSym("if"), []any{alSym("<="), alSym("len"), 0}, []any{alSym("ret"), -22}},
			[]any{alSym("if"), []any{alSym("u>"), alSym("len"), 1073741824}, []any{alSym("ret"), -12}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("len"), 4095}, -4096},
					},
					[]any{alSym("prev"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_mm_free"}},
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0},
					},
					[]any{alSym("bc"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_mm_brk"}},
					[]any{
						alSym("top"),
						alSym("i64"),
						[]any{alSym("shl"), []any{alSym("call"), "rt_wasm_memory_size"}, 16},
					},
					[]any{alSym("zl"), alSym("i64"), alSym("sz")},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{
							alSym("u<"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							alSym("sz"),
						},
					},
					[]any{alSym("set!"), alSym("prev"), alSym("cur")},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cur"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("brk"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bc")}, 0},
							},
							[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("brk"), alSym("sz")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>"), alSym("need"), alSym("top")},
								[]any{
									alSym("<"),
									[]any{
										alSym("call"),
										"rt_wasm_memory_grow",
										[]any{
											alSym("shr"),
											[]any{alSym("-"), []any{alSym("+"), alSym("need"), 65535}, alSym("top")},
											16,
										},
									},
									0,
								},
							},
							[]any{alSym("ret"), -12},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bc")}, 0, alSym("need")},
						[]any{
							alSym("set!"),
							alSym("zl"),
							[]any{
								alSym("select"),
								[]any{alSym("u<"), alSym("need"), alSym("top")},
								alSym("sz"),
								[]any{alSym("-"), alSym("top"), alSym("brk")},
							},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("brk")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("csz"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("csz"), alSym("sz")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("sz")}}},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rem")}, 0, alSym("nxt")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("rem")},
									8,
									[]any{alSym("-"), alSym("csz"), alSym("sz")},
								},
								[]any{alSym("set!"), alSym("nxt"), alSym("rem")},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("nxt")},
					},
				},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("zl")},
				[]any{alSym("ret"), alSym("cur")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sys_munmap",
			[]any{[]any{alSym("addr"), alSym("i64")}, []any{alSym("len"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("bc"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_mm_brk"}},
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("addr"),
							[]any{alSym("and"), []any{alSym("+"), alSym("len"), 4095}, -4096},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("len"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("addr"), 4095}, 0},
						[]any{alSym("<"), alSym("addr"), []any{alSym("sym-addr"), "rt_wasm_mmap_base"}},
						[]any{
							alSym("u>"),
							alSym("end"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bc")}, 0},
						},
					},
					[]any{alSym("ret"), -22},
				},
				[]any{
					alSym("tailcall"),
					"rt_wasm_fl_put",
					[]any{alSym("sym-addr"), "rt_wasm_mm_free"},
					alSym("addr"),
					alSym("end"),
					alSym("bc"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_fl_put",
			[]any{
				[]any{alSym("head"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("end"), alSym("i64")},
				[]any{alSym("bc"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pp"), alSym("i64"), alSym("head")},
					[]any{alSym("p"), alSym("i64"), alSym("head")},
					[]any{
						alSym("c"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("head")}, 0},
					},
					[]any{alSym("a"), alSym("i64"), alSym("h")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), []any{alSym("-"), alSym("c"), 1}, []any{alSym("-"), alSym("h"), 1}},
					[]any{alSym("set!"), alSym("pp"), alSym("p")},
					[]any{alSym("set!"), alSym("p"), alSym("c")},
					[]any{
						alSym("set!"),
						alSym("c"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pe"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("=="), alSym("p"), alSym("head")},
								0,
								[]any{
									alSym("+"),
									alSym("p"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("pe"), alSym("h")},
							[]any{alSym("u<"), []any{alSym("-"), alSym("c"), 1}, []any{alSym("-"), alSym("end"), 1}},
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("c"), alSym("end")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("end"),
								[]any{
									alSym("+"),
									alSym("c"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 8},
								},
							},
							[]any{
								alSym("set!"),
								alSym("c"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 0},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pe"), alSym("h")},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("h")}, 8, 0},
							[]any{alSym("set!"), alSym("a"), alSym("p")},
							[]any{alSym("set!"), alSym("p"), alSym("pp")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("bc"), 0},
							[]any{
								alSym("=="),
								alSym("end"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bc")}, 0},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bc")}, 0, alSym("a")},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0, alSym("c")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("a")},
								8,
								[]any{alSym("-"), alSym("end"), alSym("a")},
							},
							[]any{alSym("set!"), alSym("c"), alSym("a")},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, alSym("c")},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sys_write",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), -22}},
			[]any{alSym("tailcall"), "rt_wasm_host_write", alSym("fd"), alSym("buf"), alSym("n")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sys_read",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), -22}},
			[]any{alSym("tailcall"), "rt_wasm_host_read", alSym("fd"), alSym("buf"), alSym("n")},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sys_exit_group",
			[]any{[]any{alSym("code"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_wasm_host_exit", alSym("code")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sys_exit",
			[]any{[]any{alSym("code"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_wasm_host_exit", alSym("code")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sys_clock_gettime",
			[]any{[]any{alSym("clk"), alSym("i64")}, []any{alSym("ts"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ns"), alSym("i64"), []any{alSym("call"), "rt_wasm_clock_ns", alSym("clk")}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("ns"), 0}, []any{alSym("ret"), alSym("ns")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("ts")},
					0,
					[]any{alSym("udiv"), alSym("ns"), 1000000000},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("ts")},
					8,
					[]any{alSym("urem"), alSym("ns"), 1000000000},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_retguard",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("code"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
					[]any{
						alSym("kd"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tg"), 5},
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									0,
								},
								248,
							},
							-1,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("code"), 0}, []any{alSym("ret"), alSym("v")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 1},
					[]any{
						alSym("progn"),
						[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("ret"), alSym("v")}},
						[]any{alSym("call-void"), "rt_err_i64_val", alSym("w")},
						[]any{alSym("ret"), alSym("v")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 2},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 216}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 3},
					[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 4},
					[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 3}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 5},
					[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 1}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 6},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("w"), 7}, []any{alSym("=="), alSym("tg"), 1}},
						[]any{alSym("ret"), alSym("v")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 7},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("kd"), 104},
							[]any{alSym("=="), alSym("kd"), 120},
							[]any{alSym("=="), alSym("kd"), 152},
						},
						[]any{alSym("ret"), alSym("v")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 8},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 168}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 9},
					[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 4}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 10},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 200}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 11},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 72}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 12},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 136}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 13},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 56}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 14},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 88}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 15},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 184}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 16},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 248}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 17},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("tg"), 0},
							[]any{alSym("=="), alSym("tg"), 6},
							[]any{alSym("=="), alSym("kd"), 216},
						},
						[]any{alSym("ret"), alSym("v")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 18},
					[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 6}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 19},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 176}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 20},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 120}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 21},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 152}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 22},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 64}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("code"), 23},
					[]any{alSym("if"), []any{alSym("=="), alSym("kd"), 96}, []any{alSym("ret"), alSym("v")}},
				},
				[]any{alSym("call-void"), "rt_err_type"},
				[]any{alSym("ret"), alSym("v")},
			},
		},
	}
}

// Wasm replacements for portable runtime routines whose portable bodies need host libc or native stacks.
func xaBeWasmRtOverrideRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_stack_limit_raw",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 266240},
		},
		[]any{
			alSym("routine"),
			"rt_pal_stack_limit",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 266240},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_time_ns",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ns"), alSym("i64"), []any{alSym("call"), "rt_wasm_clock_ns", 1}}},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("ns"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_io_err"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("ns"), 3}, 3}, alSym("ns")},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("ns"), 3}}},
				},
				[]any{alSym("tailcall"), "rt_u64_to_val", alSym("ns")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_wall_seconds",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ns"), alSym("i64"), []any{alSym("call"), "rt_wasm_wall_ns"}}},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("ns"), 0},
					[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sec"), alSym("i64"), []any{alSym("sdiv"), alSym("ns"), 1000000000}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">="), alSym("sec"), 0},
							[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("sec"), 3}, 3}, alSym("sec")},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("sec"), 3}}},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_print_backtrace",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_fatal_str",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_restore_heap_regs"},
			[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
			[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("msg")},
			[]any{alSym("call-void"), "rt_fatal_nl", alSym("msg")},
			[]any{alSym("sys-void"), alSym("exit_group"), 1},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_pal_init_fsgsbase",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_sigaction_ign_pipe",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_init_main_stk",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_main_stk_limit"}},
				0,
				266240,
			},
			[]any{alSym("tc-store"), alSym("stack-limit"), 266240},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_sb_stack_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_wasm_stack_trap"},
			[]any{alSym("ret")},
		},
	}
}

// Collect every SSA variable name referenced by a parsed operand (vars, block refs, switch arms) onto acc.
func xaBeWasmOpVars(op any, acc any) any {
	if (!pairp(op)) {
		return acc
	} else if alEq(alHead(op), alSym("var")) {
		return alCons(nth(1, op), acc)
	} else if alEq(alHead(op), alSym("blk-ref")) {
		return xaBeWasmOpsVars(nth(2, op), acc)
	} else if symbolp(alHead(op)) {
		return xaBeWasmOpsVars(alTail(op), acc)
	} else {
		return xaBeWasmOpsVars(op, acc)
	}
}

// Collect SSA variable names referenced by a list of operands.
func xaBeWasmOpsVars(ops any, acc any) any {
	if (!pairp(ops)) {
		return acc
	} else {
		return xaBeWasmOpsVars(alTail(ops), xaBeWasmOpVars(alHead(ops), acc))
	}
}

// Collect block-ref target names reachable from an operand tree onto acc.
func xaBeWasmOpBrefs(op any, acc any) any {
	if (!pairp(op)) {
		return acc
	} else if alEq(alHead(op), alSym("blk-ref")) {
		return alCons(nth(1, op), acc)
	} else if alEq(alHead(op), alSym("var")) {
		return acc
	} else if symbolp(alHead(op)) {
		return xaBeWasmOpsBrefs(alTail(op), acc)
	} else {
		return xaBeWasmOpsBrefs(op, acc)
	}
}

// Collect block-ref target names from a list of operands.
func xaBeWasmOpsBrefs(ops any, acc any) any {
	if (!pairp(ops)) {
		return acc
	} else {
		return xaBeWasmOpsBrefs(alTail(ops), xaBeWasmOpBrefs(alHead(ops), acc))
	}
}

// Return the successor block names of a terminator (empty for ret/tailcall/trap/unreachable).
func xaBeWasmTermSuccs(tm any) any {
	if (tm == nil) {
		return nil
	} else {
		return reverse(xaBeWasmOpsBrefs(xaAirTermArgs(tm), nil))
	}
}

// Return the AIR type string of a value name from the function value table (defaults to "val").
func xaBeWasmVty(name any, valtbl any) any {
	e := func() any { if (valtbl == nil) { return nil }; return alGet(valtbl, name) }()
	if (e == nil) {
		return "val"
	} else {
		return xaBeWasmTyname(nth(1, e))
	}
}

// Test whether a value name is GC-traced (AIR type val without proven immediate fact `fix` or `nogc-imm`).
func xaBeWasmValP(name any, valtbl any) any {
	e := func() any { if (valtbl == nil) { return nil }; return alGet(valtbl, name) }()
	return (alEqual(func() any { if (e == nil) { return "val" }; return xaBeWasmTyname(nth(1, e)) }(), "val") &&
		(!(pairp(e) &&
			(alTruthy(xaAirVHasFactP(nth(2, e), "fix")) || alTruthy(xaAirVHasFactP(nth(2, e), "nogc-imm"))))))
}

// Runtime routines proven not to collect (wasm intrinsics, sys emulation, and the AArch64 kit's nogc list).
func xaBeWasmRtNogcP(nm any) any {
	return alOr(
		((alLen(nm) >= 8) &&
			alEqual(alSub(nm, 0, 8), "rt_wasm_") &&
			(!(alEqual(nm, "rt_wasm_retguard"))) &&
			(!(alEqual(nm, "rt_wasm_f64_from_num")))),
		func() any {
			return alOr(alEqual(nm, "rt_rem_slot"), func() any { return xaBeA64RtNogcP(nm) })
		},
	)
}

// Classify whether an instruction is a GC safepoint (may allocate or move objects). A direct call to a function in
// the no-collection set ng (xa-be-wasm-nogc-set) is not a safepoint.
func xaBeWasmSafepointP(ins any, ng any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	if ((alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) &&
		(!(alGet(ng, xaAirVCalleeName(args)) == nil))) {
		return nil
	} else if (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.clo") ||
		alEqual(op, "h.mv.call") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "l.alloc") ||
		alEqual(op, "l.alloc.fill") ||
		alEqual(op, "h.arena.enter") ||
		alEqual(op, "h.arena.exit")) {
		return true
	} else if alEqual(op, "h.clo.new") {
		return (xaListLen(args) > 1)
	} else if alEqual(op, "call.rt") {
		nm := xaAirVCalleeName(args)
		return (!(stringp(nm) && alTruthy(xaBeWasmRtNogcP(nm))))
	} else {
		return nil
	}
}

// Collection summary of one AIR function for xa-be-wasm-nogc-set: (gc-p . callees). gc-p is set by any safepoint
// that is not a direct call to a function in known; callees lists the known functions it calls or tail-calls.
func xaBeWasmGcScanFn(f any, known any) any {
	blks := xaAirFnBlocks(f)
	return xaBeWasmGcScanBlks(blks, 0, xaAirVNblks(blks), known, nil, nil)
}

// Scan blocks i..n-1 (instructions and terminators) for xa-be-wasm-gc-scan-fn.
func xaBeWasmGcScanBlks(blks any, i any, n any, known any, gc any, cs any) any {
	if (i >= n) {
		return alCons(gc, cs)
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		r := xaBeWasmGcScanInsts(insts, 0, xaAirVNinsts(insts), known, gc, cs)
		tr := xaBeWasmGcScanTerm(xaAirBlkTerm(b), known, alHead(r), alTail(r))
		return xaBeWasmGcScanBlks(blks, alWrap((i + 1)), n, known, alHead(tr), alTail(tr))
	}
}

// Classify one direct call of nm (rt-p for call.rt / tailcall.rt): (gc-p . callees) after it.
func xaBeWasmGcCall(nm any, rtP any, known any, gc any, cs any) any {
	if (!stringp(nm)) {
		return alCons(true, cs)
	} else if (alTruthy(rtP) && alTruthy(xaBeWasmRtNogcP(nm))) {
		return alCons(gc, cs)
	} else if (!(alGet(known, nm) == nil)) {
		return alCons(gc, alCons(nm, cs))
	} else {
		return alCons(true, cs)
	}
}

// Scan instructions i..n-1 of a block for xa-be-wasm-gc-scan-fn.
func xaBeWasmGcScanInsts(insts any, i any, n any, known any, gc any, cs any) any {
	if (i >= n) {
		return alCons(gc, cs)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		r := func() any {
			if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
				return xaBeWasmGcCall(xaAirVCalleeName(xaAirInstArgs(ins)), alEqual(op, "call.rt"), known, gc, cs)
			} else if alTruthy(xaBeWasmSafepointP(ins, map[any]any{})) {
				return alCons(true, cs)
			} else {
				return alCons(gc, cs)
			}
		}()
		return xaBeWasmGcScanInsts(insts, alWrap((i + 1)), n, known, alHead(r), alTail(r))
	}
}

// Classify a terminator: direct tail calls are call edges (a return guard may collect), closure tail calls collect;
// returns, branches and traps (which never resume a wasm caller frame) do not.
func xaBeWasmGcScanTerm(tm any, known any, gc any, cs any) any {
	op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) {
		r := xaBeWasmGcCall(xaAirVCalleeName(xaAirTermArgs(tm)), alEqual(op, "tailcall.rt"), known, gc, cs)
		return alCons(alOr(alHead(r), func() any { return (!(xaBeWasmRetguard(xaAirTermAttrs(tm)) == nil)) }), alTail(r))
	} else if (alEqual(op, "jump") ||
		alEqual(op, "br") ||
		alEqual(op, "br.cond") ||
		alEqual(op, "switch") ||
		alEqual(op, "trap") ||
		alEqual(op, "unreachable")) {
		return alCons(gc, cs)
	} else if (alEqual(op, "ret") || alEqual(op, "ret.u")) {
		return alCons(alOr(gc, func() any { return (!(xaBeWasmRetguard(xaAirTermAttrs(tm)) == nil)) }), cs)
	} else {
		return alCons(true, cs)
	}
}

// Name -> t map of the given AIR functions.
func xaBeWasmFnNameSet(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		return xaBeWasmFnNameSet(alTail(fns), alPut(m, xaAirFnName(alHead(fns)), true))
	}
}

// Scan every function: (seed-gc-names . callee->callers map).
func xaBeWasmGcSummaries(fns any, known any, seeds any, rev any) any {
	if (fns == nil) {
		return alCons(seeds, rev)
	} else {
		nm := xaAirFnName(alHead(fns))
		r := xaBeWasmGcScanFn(alHead(fns), known)
		return xaBeWasmGcSummaries(
			alTail(fns),
			known,
			func() any { if alTruthy(alHead(r)) { return alCons(nm, seeds) }; return seeds }(),
			xaBeWasmGcAddCallers(alTail(r), nm, rev),
		)
	}
}

// List stored under key k of map m (nil when absent).
func xaBeWasmMgList(m any, k any) any {
	v := alGet(m, k)
	if (v == nil) {
		return nil
	} else {
		return v
	}
}

// Record nm as a caller of each callee in cs.
func xaBeWasmGcAddCallers(cs any, nm any, rev any) any {
	if (cs == nil) {
		return rev
	} else {
		return xaBeWasmGcAddCallers(
			alTail(cs),
			nm,
			alPut(rev, alHead(cs), alCons(nm, xaBeWasmMgList(rev, alHead(cs)))),
		)
	}
}

// Mark the worklist names and, transitively, all their callers as able to collect.
func xaBeWasmGcClose(work any, rev any, gcs any) any {
	if (work == nil) {
		return gcs
	} else if (!(alGet(gcs, alHead(work)) == nil)) {
		return xaBeWasmGcClose(alTail(work), rev, gcs)
	} else {
		return xaBeWasmGcClose(
			xaAppendFast(xaBeWasmMgList(rev, alHead(work)), alTail(work)),
			rev,
			alPut(gcs, alHead(work), true),
		)
	}
}

// Known functions outside the collecting set.
func xaBeWasmGcComplement(fns any, gcs any, m any) any {
	if (fns == nil) {
		return m
	} else if (!(alGet(gcs, xaAirFnName(alHead(fns))) == nil)) {
		return xaBeWasmGcComplement(alTail(fns), gcs, m)
	} else {
		return xaBeWasmGcComplement(alTail(fns), gcs, alPut(m, xaAirFnName(alHead(fns)), true))
	}
}

// Inter-procedural no-collection set (name -> t) over all AIR functions of the module: a function is in it when no
// path that returns to its caller can reach a safepoint (allocation, arena exit, closure or host call, or a call to
// a function outside the set). Calls to such functions need no shadow-stack spill and reload around them.
func xaBeWasmNogcSet(fns any) any {
	known := xaBeWasmFnNameSet(fns, map[any]any{})
	sm := xaBeWasmGcSummaries(fns, known, nil, map[any]any{})
	return xaBeWasmGcComplement(fns, xaBeWasmGcClose(alHead(sm), alTail(sm), map[any]any{}), map[any]any{})
}

// Val operands that must survive (be reloaded after) a safepoint because the op consumes them after allocating.
func xaBeWasmPostUses(ins any, valtbl any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	if alEqual(op, "h.clo.new") {
		return xaBeWasmFilterVals(xaBeWasmOpsVars(alTail(args), nil), valtbl, nil)
	} else if alEqual(op, "l.alloc.fill") {
		return xaBeWasmFilterVals(xaBeWasmOpsVars(alTail(alTail(args)), nil), valtbl, nil)
	} else {
		return nil
	}
}

// Keep only val-typed names from a list.
func xaBeWasmFilterVals(names any, valtbl any, acc any) any {
	if (names == nil) {
		return acc
	} else if alTruthy(xaBeWasmValP(alHead(names), valtbl)) {
		return xaBeWasmFilterVals(alTail(names), valtbl, alCons(alHead(names), acc))
	} else {
		return xaBeWasmFilterVals(alTail(names), valtbl, acc)
	}
}

// Add a list of names to a set map.
func xaBeWasmSetAddList(names any, m any) any {
	if (names == nil) {
		return m
	} else {
		return xaBeWasmSetAddList(alTail(names), alPut(m, alHead(names), true))
	}
}

// Remove a list of names from a set map.
func xaBeWasmSetDelList(names any, m any) any {
	if (names == nil) {
		return m
	} else {
		return xaBeWasmSetDelList(alTail(names), alDel(m, alHead(names)))
	}
}

// Union of set maps b into a.
func xaBeWasmSetUnion(a any, b any) any {
	return xaBeWasmSetAddList(mapKeys(b), a)
}

// Names of an instruction's destinations.
func xaBeWasmDstNames(dsts any, acc any) any {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmDstNames(alTail(dsts), alCons(xaAirVDstName(alHead(dsts)), acc))
	}
}

// Names of a block's parameters.
func xaBeWasmParamNames(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmParamNames(alTail(ps), alCons(xaAirVParamName(alHead(ps)), acc))
	}
}

// Compute (gen . kill) val sets of one block (gen = upward-exposed val uses).
func xaBeWasmBlkGenkill(blk any, valtbl any) any {
	insts := xaAirBlkInsts(blk)
	kill0 := xaBeWasmSetAddList(xaBeWasmParamNames(xaAirBlkParams(blk), nil), map[any]any{})
	r := xaBeWasmGenkillLoop(insts, 0, xaAirVNinsts(insts), valtbl, map[any]any{}, kill0)
	tm := xaAirBlkTerm(blk)
	tuses := func() any { if (tm == nil) { return nil }; return xaBeWasmFilterVals(xaBeWasmOpsVars(xaAirTermArgs(tm), nil), valtbl, nil) }()
	gen := xaBeWasmGenAdd(tuses, alTail(r), alHead(r))
	return alCons(gen, alTail(r))
}

// Add uses not yet killed to gen.
func xaBeWasmGenAdd(uses any, kill any, gen any) any {
	if (uses == nil) {
		return gen
	} else if (!(alGet(kill, alHead(uses)) == nil)) {
		return xaBeWasmGenAdd(alTail(uses), kill, gen)
	} else {
		return xaBeWasmGenAdd(alTail(uses), kill, alPut(gen, alHead(uses), true))
	}
}

// Walk a block's instructions forward accumulating (gen . kill).
func xaBeWasmGenkillLoop(insts any, i any, n any, valtbl any, gen any, kill any) any {
	if (i >= n) {
		return alCons(gen, kill)
	} else {
		ins := xaAirVInstAt(insts, i)
		uses := xaBeWasmFilterVals(xaBeWasmOpsVars(xaAirInstArgs(ins), nil), valtbl, nil)
		gen1 := xaBeWasmGenAdd(uses, kill, gen)
		kill1 := xaBeWasmSetAddList(xaBeWasmDstNames(xaAirInstDsts(ins), nil), kill)
		return xaBeWasmGenkillLoop(insts, alWrap((i + 1)), n, valtbl, gen1, kill1)
	}
}

// Build per-block vectors: names, succ index lists, gen and kill sets.
func xaBeWasmCfgInfo(blks any, valtbl any) any {
	n := xaAirVNblks(blks)
	bidx := xaBeWasmBidxLoop(blks, 0, n, map[any]any{})
	return []any{n, bidx, xaBeWasmBlkInfos(blks, 0, n, bidx, valtbl, map[any]any{})}
}

// Map block names to dispatcher indices.
func xaBeWasmBidxLoop(blks any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaBeWasmBidxLoop(blks, alWrap((i + 1)), n, alPut(m, xaAirBlkName(xaAirVBlkAt(blks, i)), i))
	}
}

// Per-block (succ-indices gen kill) records as an index-keyed map.
func xaBeWasmBlkInfos(blks any, i any, n any, bidx any, valtbl any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		b := xaAirVBlkAt(blks, i)
		succs := xaBeWasmNamesToIdx(xaBeWasmTermSuccs(xaAirBlkTerm(b)), bidx, nil)
		gk := xaBeWasmBlkGenkill(b, valtbl)
		return xaBeWasmBlkInfos(
			blks,
			alWrap((i + 1)),
			n,
			bidx,
			valtbl,
			alPut(acc, i, []any{succs, alHead(gk), alTail(gk)}),
		)
	}
}

// Translate block names to indices.
func xaBeWasmNamesToIdx(names any, bidx any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		i := alGet(bidx, alHead(names))
		if (i == nil) {
			panic(alCat("xa-be-wasm: unknown block target ", alStr(alHead(names))))
		} else {
			return xaBeWasmNamesToIdx(alTail(names), bidx, alCons(i, acc))
		}
	}
}

// Fetch the live-in set of block i (empty map when not yet computed).
func xaBeWasmSetOf(livein any, i any) any {
	s := alGet(livein, i)
	if (s == nil) {
		return map[any]any{}
	} else {
		return s
	}
}

// Live-out of block i = union of successor live-ins.
func xaBeWasmLiveOut(succs any, livein any, acc any) any {
	if (succs == nil) {
		return acc
	} else {
		return xaBeWasmLiveOut(
			alTail(succs),
			livein,
			xaBeWasmSetUnion(acc, xaBeWasmSetOf(livein, alHead(succs))),
		)
	}
}

// One backward sweep of live-in recomputation; returns (changed-p . livein-vec).
func xaBeWasmLiveSweep(infos any, livein any, i any, changed any) any {
	if (i < 0) {
		return alCons(changed, livein)
	} else {
		inf := alGet(infos, i)
		out := xaBeWasmLiveOut(nth(0, inf), livein, map[any]any{})
		in := xaBeWasmSetUnion(nth(1, inf), xaBeWasmSetDelList(mapKeys(nth(2, inf)), out))
		old := xaBeWasmSetOf(livein, i)
		same := (alLen(mapKeys(in)) == alLen(mapKeys(old)))
		if alTruthy(same) {
			return xaBeWasmLiveSweep(infos, livein, alWrap((i - 1)), changed)
		} else {
			return xaBeWasmLiveSweep(infos, alPut(livein, i, in), alWrap((i - 1)), true)
		}
	}
}

// Iterate live-in sweeps to a fixed point (sets only grow, so equal sizes mean equal sets).
func xaBeWasmLiveFix(infos any, livein any, n any) any {
	r := xaBeWasmLiveSweep(infos, livein, alWrap((n - 1)), nil)
	if alTruthy(alHead(r)) {
		return xaBeWasmLiveFix(infos, alTail(r), n)
	} else {
		return alTail(r)
	}
}

// Backward walk over one block recording, for each safepoint instruction, the val names live across it.
func xaBeWasmAcrossBlk(insts any, i any, live any, valtbl any, bi any, ng any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		ins := xaAirVInstAt(insts, i)
		dn := xaBeWasmDstNames(xaAirInstDsts(ins), nil)
		after := xaBeWasmSetDelList(dn, live)
		acc1 := func() any {
			if alTruthy(xaBeWasmSafepointP(ins, ng)) {
				xs := xaBeWasmSetAddList(xaBeWasmPostUses(ins, valtbl), after)
				return alPut(acc, alWrap((alWrap((bi * 100000)) + i)), mapKeys(xs))
			} else {
				return acc
			}
		}()
		uses := xaBeWasmFilterVals(xaBeWasmOpsVars(xaAirInstArgs(ins), nil), valtbl, nil)
		before := xaBeWasmSetAddList(uses, after)
		return xaBeWasmAcrossBlk(insts, alWrap((i - 1)), before, valtbl, bi, ng, acc1)
	}
}

// Compute the across map (key bi*100000+ii -> val names) over all blocks.
func xaBeWasmAcrossAll(blks any, infos any, livein any, i any, n any, valtbl any, ng any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		b := xaAirVBlkAt(blks, i)
		inf := alGet(infos, i)
		out := xaBeWasmLiveOut(nth(0, inf), livein, map[any]any{})
		tm := xaAirBlkTerm(b)
		tuses := func() any { if (tm == nil) { return nil }; return xaBeWasmFilterVals(xaBeWasmOpsVars(xaAirTermArgs(tm), nil), valtbl, nil) }()
		live := xaBeWasmSetAddList(tuses, out)
		insts := xaAirBlkInsts(b)
		return xaBeWasmAcrossAll(
			blks,
			infos,
			livein,
			alWrap((i + 1)),
			n,
			valtbl,
			ng,
			xaBeWasmAcrossBlk(insts, alWrap((xaAirVNinsts(insts) - 1)), live, valtbl, i, ng, acc),
		)
	}
}

// Count how many non-cold safepoints each val name crosses across the `across` map.
func xaBeWasmAcrossCounts(keys any, across any, blks any, m any) any {
	if (keys == nil) {
		return m
	} else {
		b := func() any { if (blks == nil) { return nil }; return xaAirVBlkAt(blks, alDiv(alHead(keys), 100000)) }()
		return xaBeWasmAcrossCounts(
			alTail(keys),
			across,
			blks,
			func() any { if ((!(b == nil)) && alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "cold"))) { return m }; return xaBeWasmKconstCount(alGet(across, alHead(keys)), m) }(),
		)
	}
}

// Count how many distinct val names map to each shadow slot index in `slots`.
func xaBeWasmSlotMult(ks any, slots any, m any) any {
	if (ks == nil) {
		return m
	} else {
		sl := alGet(slots, alHead(ks))
		c := func() any {
			v := alGet(m, sl)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		return xaBeWasmSlotMult(alTail(ks), slots, alPut(m, sl, alWrap((c + 1))))
	}
}

// Choose val names kept directly in exclusive shadow slots (zero spills, zero reloads, zero local):
// restricted to slots with multiplicity 1 and profitable whenever 3 * uses <= 7 * safepoints crossed.
func xaBeWasmSlotResLoop(names any, slots any, mult any, acnt any, uses any, m any) any {
	if (names == nil) {
		return m
	} else {
		nm := alHead(names)
		sl := alGet(slots, nm)
		s := func() any {
			v := alGet(acnt, nm)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		u := func() any {
			v := alGet(uses, nm)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		return xaBeWasmSlotResLoop(
			alTail(names),
			slots,
			mult,
			acnt,
			uses,
			func() any { if ((alGet(mult, sl) == 1) && (s >= 1) && (alWrap((3 * u)) <= alWrap((7 * s)))) { return alPut(m, nm, sl) }; return m }(),
		)
	}
}

// Build the exclusive slot-resident map (val-name -> shadow slot index) for a function's `slots` and `across` sets.
func xaBeWasmSlotResMap(slots any, across any, uses any, blks any) any {
	ks := mapKeys(slots)
	if (ks == nil) {
		return map[any]any{}
	} else {
		return xaBeWasmSlotResLoop(
			ks,
			slots,
			xaBeWasmSlotMult(ks, slots, map[any]any{}),
			xaBeWasmAcrossCounts(mapKeys(across), across, blks, map[any]any{}),
			uses,
			map[any]any{},
		)
	}
}

// Assign compacted shadow slots starting at `k` via greedy interference-graph coloring over `across`, returning `(slot-map . K)`.
func xaBeWasmAssignSlots(keys any, across any, m any, k any) any {
	if (keys == nil) {
		return alCons(m, k)
	} else {
		adj := xaBeWasmBuildAdj(keys, across, map[any]any{})
		return xaBeWasmColorLoop(mapKeys(adj), adj, m, k, k)
	}
}

// Tagged word of an h.const operand that is a single i64.const (nil or a fixnum), or nil.
func xaBeWasmKconstWord(op any) any {
	tag := xaAirVOpTag(op)
	a1 := xaAirVOpArg1(op)
	if alEq(tag, alSym("imm-nil")) {
		return 7
	} else if (alEq(tag, alSym("imm-i")) && numberp(a1) && (!f64p(a1)) && alTruthy(xaBeA64FixnumFits(a1))) {
		return (a1 * 8)
	} else {
		return nil
	}
}

// Count every variable operand of instructions i..n-1 (and the block terminators) of blocks bi..nb-1.
func xaBeWasmKconstUses(blks any, bi any, nb any, m any) any {
	if (bi >= nb) {
		return m
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		m1 := xaBeWasmKconstCount(
			func() any { if (tm == nil) { return nil }; return xaBeWasmOpsVars(xaAirTermArgs(tm), nil) }(),
			m,
		)
		return xaBeWasmKconstUses(
			blks,
			alWrap((bi + 1)),
			nb,
			xaBeWasmKconstUsesInsts(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b)), m1),
		)
	}
}

// Count the variable operands of instructions i..n-1 onto m.
func xaBeWasmKconstUsesInsts(insts any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaBeWasmKconstUsesInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaBeWasmKconstCount(xaBeWasmOpsVars(xaAirInstArgs(xaAirVInstAt(insts, i)), nil), m),
		)
	}
}

// Add one use for each name of the list.
func xaBeWasmKconstCount(names any, m any) any {
	if (names == nil) {
		return m
	} else {
		return xaBeWasmKconstCount(
			alTail(names),
			alPut(m, alHead(names), alWrap((1 + func() any {
				c := alGet(m, alHead(names))
				if (c == nil) {
					return 0
				} else {
					return c
				}
			}()))),
		)
	}
}

// True for an h.const operand lowered to the address of a static, pointer-free object (a non-empty string literal or a
// boxed f64): static data lies below the collected heap, so such a value never moves and needs no GC root.
func xaBeWasmStaticConstP(op any, dm any) any {
	tag := xaAirVOpTag(op)
	a1 := xaAirVOpArg1(op)
	if alEq(tag, alSym("imm-str")) {
		return (stringp(a1) && (alLen(a1) > 0))
	} else if alEq(tag, alSym("imm-f")) {
		return true
	} else if alEq(tag, alSym("imm-data")) {
		e := func() any { if (dm == nil) { return nil }; return alGet(dm, a1) }()
		return ((!(e == nil)) && alEqual(nth(0, e), "string") && stringp(nth(1, e)) && (alLen(nth(1, e)) > 0))
	} else {
		return nil
	}
}

// Scan of the h.const destinations: (remat . nonptr), remat mapping each rematerialized name to its tagged word and
// nonptr holding every h.const destination that is never a heap pointer (fixnums, nil, static pointer-free objects).
func xaBeWasmKconstMap(blks any, nb any, lvt any, dm any) any {
	if (nb == 0) {
		return alCons(map[any]any{}, map[any]any{})
	} else {
		return xaBeWasmKconstBlks(
			blks,
			0,
			nb,
			lvt,
			dm,
			xaBeWasmKconstUses(blks, 0, nb, map[any]any{}),
			alCons(map[any]any{}, map[any]any{}),
		)
	}
}

// Scan blocks bi..nb-1 for xa-be-wasm-kconst-map.
func xaBeWasmKconstBlks(blks any, bi any, nb any, lvt any, dm any, uses any, m any) any {
	if (bi >= nb) {
		return m
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		return xaBeWasmKconstBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			lvt,
			dm,
			uses,
			xaBeWasmKconstInsts(insts, 0, xaAirVNinsts(insts), lvt, dm, uses, m),
		)
	}
}

// Scan instructions i..n-1 for xa-be-wasm-kconst-blks.
func xaBeWasmKconstInsts(insts any, i any, n any, lvt any, dm any, uses any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		onm := alStr(xaAirInstOp(ins))
		hc := (alEqual(onm, "h.const") && pairp(ds) && (alTail(ds) == nil))
		fw := (alEqual(onm, "l.fix.word") && pairp(ds) && (alTail(ds) == nil))
		op := func() any { if alTruthy(hc) { return alHead(xaAirInstArgs(ins)) }; return nil }()
		w := func() any { if alTruthy(hc) { return xaBeWasmKconstWord(op) }; return nil }()
		nm := func() any { if (alTruthy(hc) || alTruthy(fw)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		k := func() any {
			if (nm == nil) {
				return 0
			} else {
				c := alGet(uses, nm)
				if (c == nil) {
					return 0
				} else {
					return c
				}
			}
		}()
		rm := func() any { if ((!(w == nil)) && alEq(alGet(lvt, nm), 126) && ((k <= 1) || ((w >= -64) && (w < 64)))) { return alPut(alHead(m), nm, w) }; return alHead(m) }()
		np := func() any { if (alTruthy(fw) || (alTruthy(hc) && ((!(w == nil)) || alTruthy(xaBeWasmStaticConstP(op, dm))))) { return alPut(alTail(m), nm, true) }; return alTail(m) }()
		return xaBeWasmKconstInsts(insts, alWrap((i + 1)), n, lvt, dm, uses, alCons(rm, np))
	}
}

// Value table for the GC liveness analysis: non-pointer constants are retyped i64, so they get no shadow slot.
func xaBeWasmKconstValtbl(names any, valtbl any) any {
	if (names == nil) {
		return valtbl
	} else {
		return xaBeWasmKconstValtbl(
			alTail(names),
			alPut(func() any { if (valtbl == nil) { return map[any]any{} }; return valtbl }(), alHead(names), []any{alHead(names), "i64", nil}),
		)
	}
}

// True when an l.alloc with size operand op-n takes the inline bump path, which spills only on its slow branch.
func xaBeWasmAllocImmP(opN any) any {
	return (alEq(xaAirVOpTag(opN), alSym("imm-i")) &&
		(xaAirVOpArg1(opN) > 0) &&
		(xaAirVOpArg1(opN) <= 536870912))
}

// Sync set after instruction ins at across key k: spilling `xs` invalidates any different variable sharing a slot
// with `xs` (including on inline `l.alloc` slow branches), adds `xs` on unconditional safepoints, scrubs on arena exit,
// and kills redefined destinations.
func xaBeWasmSsyncStep(ins any, k any, s any, across any, slots any) any {
	op := alStr(xaAirInstOp(ins))
	xs := alGet(across, k)
	s0 := func() any { if ((xs == nil) || (slots == nil) || (alLen(s) == 0)) { return s }; return xaBeWasmSsyncKillClob(mapKeys(s), s, slots, xaBeWasmSsyncOwners(xs, slots, map[any]any{})) }()
	s1 := func() any {
		if alEqual(op, "h.arena.exit") {
			return xaBeWasmSetAddList(xs, map[any]any{})
		} else if (alEqual(op, "l.alloc") && alTruthy(xaBeWasmAllocImmP(alHead(xaAirInstArgs(ins))))) {
			return s0
		} else {
			return xaBeWasmSetAddList(xs, s0)
		}
	}()
	return xaBeWasmSetDelList(xaBeWasmDstNames(xaAirInstDsts(ins), nil), s1)
}

// Walk instructions i..n-1 of block bi from sync set s, returning the exit set; when skip is a map, also record at
// each safepoint key the across names whose slot already matches (returns (exit-set . skip) then).
func xaBeWasmSsyncInsts(insts any, i any, n any, bi any, s any, across any, slots any, skip any) any {
	if (i >= n) {
		return alCons(s, skip)
	} else {
		k := alWrap((alWrap((bi * 100000)) + i))
		xs := alGet(across, k)
		skip1 := func() any { if ((skip == nil) || (xs == nil)) { return skip }; return alPut(skip, k, xaBeWasmSsyncInter(xs, s, map[any]any{})) }()
		return xaBeWasmSsyncInsts(
			insts,
			alWrap((i + 1)),
			n,
			bi,
			xaBeWasmSsyncStep(xaAirVInstAt(insts, i), k, s, across, slots),
			across,
			slots,
			skip1,
		)
	}
}

// Set of the names in list ks that set map b holds.
func xaBeWasmSsyncInter(ks any, b any, acc any) any {
	if (ks == nil) {
		return acc
	} else if (alGet(b, alHead(ks)) == nil) {
		return xaBeWasmSsyncInter(alTail(ks), b, acc)
	} else {
		return xaBeWasmSsyncInter(alTail(ks), b, alPut(acc, alHead(ks), true))
	}
}

// Meet of the computed exit sets (outs entries are (set)) of predecessors ps: (found-p . intersection).
func xaBeWasmSsyncMeet(ps any, outs any, found any, acc any) any {
	if (ps == nil) {
		return alCons(found, acc)
	} else if (alGet(outs, alHead(ps)) == nil) {
		return xaBeWasmSsyncMeet(alTail(ps), outs, found, acc)
	} else if (!alTruthy(found)) {
		return xaBeWasmSsyncMeet(alTail(ps), outs, true, alHead(alGet(outs, alHead(ps))))
	} else {
		return xaBeWasmSsyncMeet(
			alTail(ps),
			outs,
			true,
			xaBeWasmSsyncInter(mapKeys(acc), alHead(alGet(outs, alHead(ps))), map[any]any{}),
		)
	}
}

// Entry sync set of block bi, or nil while every predecessor is still unknown (optimistic top). The function
// entry block and blocks without predecessors start empty; block parameters are rewritten by edge copies.
func xaBeWasmSsyncIn(bi any, preds any, outs any, bparams any) any {
	ps := xaBeWasmMgList(preds, bi)
	if ((bi == 0) || (ps == nil)) {
		return map[any]any{}
	} else {
		r := xaBeWasmSsyncMeet(ps, outs, nil, nil)
		if alTruthy(alHead(r)) {
			return xaBeWasmSetDelList(alGet(bparams, bi), alTail(r))
		} else {
			return nil
		}
	}
}

// Predecessor lists (block index -> list) from the per-block successor indices in infos.
func xaBeWasmSsyncPreds(infos any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaBeWasmSsyncPreds(
			infos,
			alWrap((i + 1)),
			n,
			xaBeWasmGcAddCallers(nth(0, alGet(infos, i)), i, m),
		)
	}
}

// One forward sweep over blocks i..n-1 recomputing exit sets (outs entries are (set)); returns (changed-p . outs).
// Sets only shrink once known, so an unchanged size means an unchanged set.
func xaBeWasmSsyncSweep(blks any, i any, n any, preds any, bparams any, across any, slots any, outs any, changed any) any {
	if (i >= n) {
		return alCons(changed, outs)
	} else {
		s := xaBeWasmSsyncIn(i, preds, outs, bparams)
		if (s == nil) {
			return xaBeWasmSsyncSweep(blks, alWrap((i + 1)), n, preds, bparams, across, slots, outs, changed)
		} else {
			insts := xaAirBlkInsts(xaAirVBlkAt(blks, i))
			out := alHead(xaBeWasmSsyncInsts(insts, 0, xaAirVNinsts(insts), i, s, across, slots, nil))
			old := alGet(outs, i)
			same := ((!(old == nil)) && (alLen(alHead(old)) == alLen(out)))
			return xaBeWasmSsyncSweep(
				blks,
				alWrap((i + 1)),
				n,
				preds,
				bparams,
				across,
				slots,
				func() any { if alTruthy(same) { return outs }; return alPut(outs, i, []any{out}) }(),
				alOr(changed, func() any { return (!alTruthy(same)) }),
			)
		}
	}
}

// Iterate sweeps to the greatest fixed point.
func xaBeWasmSsyncFix(blks any, n any, preds any, bparams any, across any, slots any, outs any) any {
	r := xaBeWasmSsyncSweep(blks, 0, n, preds, bparams, across, slots, outs, nil)
	if alTruthy(alHead(r)) {
		return xaBeWasmSsyncFix(blks, n, preds, bparams, across, slots, alTail(r))
	} else {
		return alTail(r)
	}
}

// Record the skip sets of blocks i..n-1 from the fixed point (a block whose entry stays unknown is unreachable).
func xaBeWasmSsyncRecord(blks any, i any, n any, preds any, bparams any, across any, slots any, outs any, skip any) any {
	if (i >= n) {
		return skip
	} else {
		s := xaBeWasmSsyncIn(i, preds, outs, bparams)
		return xaBeWasmSsyncRecord(
			blks,
			alWrap((i + 1)),
			n,
			preds,
			bparams,
			across,
			slots,
			outs,
			func() any {
				if (s == nil) {
					return skip
				} else {
					insts := xaAirBlkInsts(xaAirVBlkAt(blks, i))
					return alTail(xaBeWasmSsyncInsts(insts, 0, xaAirVNinsts(insts), i, s, across, slots, skip))
				}
			}(),
		)
	}
}

// Map across key -> set of the names whose slot already matches their local at that safepoint (no spill needed).
func xaBeWasmSsyncSkip(blks any, infos any, n any, across any, bparams any, slots any) any {
	if (alLen(across) == 0) {
		return map[any]any{}
	} else {
		preds := xaBeWasmSsyncPreds(infos, 0, n, map[any]any{})
		outs := xaBeWasmSsyncFix(blks, n, preds, bparams, across, slots, map[any]any{})
		return xaBeWasmSsyncRecord(blks, 0, n, preds, bparams, across, slots, outs, map[any]any{})
	}
}

// Arithmetic, memory, and non-allocating string-print helpers the lowering calls.
func xaBeWasmRtHelperRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_wasm_bswap64",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("x"), 8}, 71777214294589695},
							[]any{alSym("shl"), []any{alSym("and"), alSym("x"), 71777214294589695}, 8},
						},
					},
					[]any{
						alSym("b"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("a"), 16}, 281470681808895},
							[]any{alSym("shl"), []any{alSym("and"), alSym("a"), 281470681808895}, 16},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("or"), []any{alSym("shr"), alSym("b"), 32}, []any{alSym("shl"), alSym("b"), 32}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_umulh",
			[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("alo"), alSym("i64"), []any{alSym("and"), alSym("a"), 4294967295}},
					[]any{alSym("ahi"), alSym("i64"), []any{alSym("shr"), alSym("a"), 32}},
					[]any{alSym("blo"), alSym("i64"), []any{alSym("and"), alSym("b"), 4294967295}},
					[]any{alSym("bhi"), alSym("i64"), []any{alSym("shr"), alSym("b"), 32}},
					[]any{alSym("p0"), alSym("i64"), []any{alSym("*"), alSym("alo"), alSym("blo")}},
					[]any{alSym("p1"), alSym("i64"), []any{alSym("*"), alSym("alo"), alSym("bhi")}},
					[]any{alSym("p2"), alSym("i64"), []any{alSym("*"), alSym("ahi"), alSym("blo")}},
					[]any{alSym("p3"), alSym("i64"), []any{alSym("*"), alSym("ahi"), alSym("bhi")}},
					[]any{
						alSym("mid"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("shr"), alSym("p0"), 32},
								[]any{alSym("and"), alSym("p1"), 4294967295},
							},
							[]any{alSym("and"), alSym("p2"), 4294967295},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("+"),
						[]any{
							alSym("+"),
							[]any{alSym("+"), alSym("p3"), []any{alSym("shr"), alSym("p1"), 32}},
							[]any{alSym("shr"), alSym("p2"), 32},
						},
						[]any{alSym("shr"), alSym("mid"), 32},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_mulh",
			[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_wasm_umulh", alSym("a"), alSym("b")}}},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("a"), 0},
					[]any{alSym("set!"), alSym("h"), []any{alSym("-"), alSym("h"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("b"), 0},
					[]any{alSym("set!"), alSym("h"), []any{alSym("-"), alSym("h"), alSym("a")}},
				},
				[]any{alSym("ret"), alSym("h")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_alloc_fill",
			[]any{
				[]any{alSym("p"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("v"), alSym("i64")},
				[]any{alSym("wbs"), alSym("i64")},
				[]any{alSym("valp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("n"), 0},
							8,
							[]any{alSym("and"), []any{alSym("+"), alSym("n"), 7}, -8},
						},
					},
					[]any{alSym("i"), alSym("i64"), 8},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("i"), alSym("sz")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("i")}},
						0,
						alSym("v"),
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("valp"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("v"), 7}, 0},
						[]any{alSym("!="), alSym("v"), 7},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("u>="),
								[]any{
									alSym("-"),
									alSym("p"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 16}},
										0,
									},
								},
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 32}},
									0,
								},
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65496}},
									0,
								},
								0,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("i"), alSym("wbs")},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), alSym("i"), alSym("sz")},
								[]any{alSym("call-void"), "rt_rem_slot", []any{alSym("+"), alSym("p"), alSym("i")}, alSym("v")},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
							},
						},
					},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_write_all",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("off"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_wasm_host_write",
									alSym("fd"),
									[]any{alSym("+"), alSym("buf"), alSym("off")},
									[]any{alSym("-"), alSym("n"), alSym("off")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -4},
							[]any{alSym("continue")},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("rc"), 0},
								[]any{alSym("break")},
								[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
							},
						},
					},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_print_str_sp",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}}},
				[]any{
					alSym("call-void"),
					"rt_wasm_write_all",
					alSym("fd"),
					[]any{alSym("+"), alSym("obj"), 16},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
				},
				[]any{
					alSym("call-void"),
					"rt_wasm_write_all",
					alSym("fd"),
					[]any{alSym("sym-addr"), "rt_wasm_sp_nl"},
					1,
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_print_str_fd",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}}},
				[]any{
					alSym("call-void"),
					"rt_wasm_write_all",
					alSym("fd"),
					[]any{alSym("+"), alSym("obj"), 16},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
				},
				[]any{
					alSym("call-void"),
					"rt_wasm_write_all",
					alSym("fd"),
					[]any{alSym("+"), []any{alSym("sym-addr"), "rt_wasm_sp_nl"}, 1},
					1,
				},
				[]any{alSym("ret"), alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_print_nl_fd",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("call-void"),
				"rt_wasm_write_all",
				alSym("fd"),
				[]any{alSym("+"), []any{alSym("sym-addr"), "rt_wasm_sp_nl"}, 1},
				1,
			},
			[]any{alSym("ret"), []any{nil}},
		},
	}
}

// Index of a callable by name (error when missing).
func xaBeWasmFidx(nm any, mc any) any {
	info := xaBeWasmFnInfo(nm, mc)
	if (info == nil) {
		panic(alCat("xa-be-wasm: missing function ", nm))
	} else {
		return nth(0, info)
	}
}

// Hot-offset 64-bit load helper specs (single i64 base arg -> i64) for common Alien object/struct offsets.
func xaBeWasmLd64Specs() any {
	return []any{
		[]any{"__wasm_ld64", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_o", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_ld64_m5", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_3", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_6", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_7", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_8", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_11", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_14", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_15", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_16", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_19", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_24", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld64_27", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld8", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld8_o", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_st8", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
		[]any{"__wasm_st8_o", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
	}
}

// Outlined bounds-checked store, address-check, shadow-frame, and bump-alloc helper specs (placed at low indices < 128).
func xaBeWasmCompactSpecs() any {
	return xaAppendFast(
		xaBeWasmLd64Specs(),
		xaAppendFast(
			xaBeWasmDietStubSpecs(),
			[]any{
				[]any{"__wasm_st64", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
				[]any{"__wasm_st64_o", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
				[]any{"__wasm_st64_8", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
				[]any{"__wasm_st64_16", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
				[]any{"__wasm_st64_24", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
				[]any{"__wasm_st64_32", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
				[]any{"__wasm_chk1", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
				[]any{"__wasm_chk2", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
				[]any{"__wasm_chk4", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
				[]any{"__wasm_chk8", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
				[]any{"__wasm_chk16", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
				[]any{"__wasm_chk16_off", []any{"i64", "i64"}, []any{"i32"}, []any{126, 126}, []any{127}},
				[]any{"__wasm_pro", []any{"i32", "i32"}, []any{"i32"}, []any{127, 127}, []any{127}},
				[]any{"__wasm_pro_ng", []any{"i32", "i32"}, []any{"i32"}, []any{127, 127}, []any{127}},
				[]any{"__wasm_pro_v", []any{"i32", "i32"}, nil, []any{127, 127}, nil},
				[]any{"__wasm_pro_v_ng", []any{"i32", "i32"}, nil, []any{127, 127}, nil},
				[]any{"__wasm_pro0", nil, nil, nil, nil},
				[]any{"__wasm_pro0_ng", nil, nil, nil, nil},
				[]any{"__wasm_epi", nil, nil, nil, nil},
				[]any{"__wasm_epi1", nil, nil, nil, nil},
				[]any{"__wasm_try_alloc", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
				[]any{"__wasm_alloc_hdr", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
			},
		),
	)
}

// Hand-written wasm stub specs: (name air-param-types air-rets wasm-params wasm-results).
func xaBeWasmStubSpecs() any {
	return xaAppendFast(
		xaBeWasmCompactSpecs(),
		[]any{
			[]any{"rt_gc_entry", nil, nil, nil, nil},
			[]any{"rt_call_clo", []any{"val", "i64", "ptr"}, []any{"val"}, []any{126, 126, 126}, []any{126}},
			[]any{"rt_call_clo_vec", []any{"val", "val"}, []any{"val"}, []any{126, 126}, []any{126}},
			[]any{"rt_sha256_blocks_shani", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
			[]any{
				"rt_crc32c_hw",
				[]any{"i64", "i64", "i64"},
				[]any{"i64"},
				[]any{126, 126, 126},
				[]any{126},
			},
			[]any{"rt_wasm_memory_size", nil, []any{"i64"}, nil, []any{126}},
			[]any{"rt_wasm_memory_grow", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
			[]any{
				"rt_wasm_host_write",
				[]any{"i64", "i64", "i64"},
				[]any{"i64"},
				[]any{126, 126, 126},
				[]any{126},
			},
			[]any{
				"rt_wasm_host_read",
				[]any{"i64", "i64", "i64"},
				[]any{"i64"},
				[]any{126, 126, 126},
				[]any{126},
			},
			[]any{"rt_wasm_host_exit", []any{"i64"}, nil, []any{126}, nil},
			[]any{"rt_wasm_clock_ns", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
			[]any{"rt_wasm_wall_ns", nil, []any{"i64"}, nil, []any{126}},
			[]any{"rt_sb_longjmp", []any{"i64"}, nil, []any{126}, nil},
			[]any{
				"rt_jit_invoke_tramp",
				[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64"},
				[]any{"val"},
				[]any{126, 126, 126, 126, 126, 126, 126},
				[]any{126},
			},
			[]any{
				"rt_clone_thread",
				[]any{"i64", "i64", "i64", "i64"},
				[]any{"i64"},
				[]any{126, 126, 126, 126},
				[]any{126},
			},
			[]any{"rt_lib_run_init_on_tc", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
			[]any{"rt_wasm_oob_trap", nil, nil, nil, nil},
			[]any{"rt_wasm_stack_trap", nil, nil, nil, nil},
			[]any{"rt_wasm_reset_state", nil, nil, nil, nil},
			[]any{
				"rt_wasm_restore_state",
				[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
				nil,
				[]any{126, 126, 126, 126, 126, 126},
				nil,
			},
			[]any{"rt_wasm_host_return", nil, nil, nil, nil},
			[]any{"rt_wasm_sync_memlim", nil, nil, nil, nil},
			[]any{"rt_wasm_leaf_cold", []any{"i32"}, nil, []any{127}, nil},
		},
	)
}

// Append bytes [lsrc, lsrc+ln) into a capped linear-memory buffer whose i32 length lives at len-addr, optionally NUL-terminating.
func xaBeWasmBufAppend(buf any, cap_2 any, lenAddr any, lsrc any, ln any, lt any, nulTermP any, acc any) any {
	base := xaBeWasmAsm(
		acc,
		i32(cap_2),
		i32(lenAddr),
		mem(40, 2, 0),
		op(107),
		lget(ln),
		op(167),
		ltee(lt),
		i32(cap_2),
		i32(lenAddr),
		mem(40, 2, 0),
		op(107),
		lget(lt),
		op(73),
		select_(),
		lset(lt),
		i32(buf),
		i32(lenAddr),
		mem(40, 2, 0),
		op(106),
		lget(lsrc),
		op(167),
		lget(lt),
		mcopy(),
		i32(lenAddr),
		i32(lenAddr),
		mem(40, 2, 0),
		lget(lt),
		op(106),
	)
	if alTruthy(nulTermP) {
		return xaBeWasmAsm(base, ltee(lt), mem(54, 2, 0), i32(buf), lget(lt), op(106), i32(0), mem(58, 0, 0))
	} else {
		return xaObjWasmMem(54, 2, 0, base)
	}
}

// Append bytes copying [src, src+n) (i64 locals) to the last-error buffer (capped at 4095, NUL-terminated)
// and mark `g_inited = 3` and `g_leaf_err = 3` so pure-leaf fast paths detect dirty `lasterr` without a linear-memory load.
func xaBeWasmLasterrAppend(lsrc any, ln any, lt any, mc any, acc any) any {
	return xaBeWasmLasterrAppendVec(lsrc, ln, lt, mc, acc)
}

// Load the table index only after checking the untagged closure address.
func xaBeWasmLoadCloIndex(clo any, fx_2 any, mc any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(clo),
		i64(-8),
		op(131),
		xaBeWasmChkAddr(16, fx_2, mc),
		mem(41, 3, 8),
		op(167),
	)
}

// Dispatch apply's vector through a counted, non-moving copy of its argument values.
func xaBeWasmCallVectorBody(mc any) any {
	fx_2 := xaBeWasmGenFx(2, 1030)
	vec := alGet(fx_2, "ti")
	argc := alGet(fx_2, "ti2")
	return []any{
		xaBeWasmGenLocals(),
		xaBeWasmAsm(
			nil,
			lget(0),
			i64(7),
			op(131),
			i64(4),
			op(82),
			trapIf("rt_err_notfn", mc),
			lget(1),
			i64(7),
			op(131),
			i64(5),
			op(82),
			trapIf("rt_err_not_vec", mc),
			lget(1),
			i64(5),
			op(125),
			xaBeWasmChkAddr(16, fx_2, mc),
			ltee(vec),
			mem(41, 3, 0),
			i64(248),
			op(131),
			i64(104),
			op(82),
			trapIf("rt_err_not_vec", mc),
			lget(vec),
			mem(41, 3, 8),
			ltee(alGet(fx_2, "tb")),
			i64(1030),
			op(86),
			trapIf("rt_prim_oob", mc),
			lget(alGet(fx_2, "tb")),
			op(167),
			lset(argc),
			lget(vec),
			op(173),
			i64(4080),
			op(125),
			lget(alGet(fx_2, "tb")),
			i64(3),
			op(134),
			op(124),
			gget(xaBeWasmGMemlim()),
			op(86),
			xaBeWasmOobBr(),
			xaBeWasmPro(fx_2, mc),
			lget(alGet(fx_2, "tsb")),
			lget(vec),
			i32(16),
			op(106),
			lget(argc),
			i32(3),
			op(116),
			mcopy(),
			lget(0),
			lget(alGet(fx_2, "tsb")),
			lget(argc),
			xaBeWasmLoadCloIndex(0, fx_2, mc),
			icall(xaBeWasmCloType()),
			xaBeWasmEpi(fx_2, mc),
		),
	}
}

// Emit a WASI preview1 fd_write/fd_read call using one ciovec at scratch+16 and nwritten/nread at scratch+32.
func xaBeWasmWasiFdIo(scr any, wasiFn any, mc any, pre any) any {
	return []any{
		[]any{127},
		xaBeWasmAsm(
			pre,
			i32((scr + 16)),
			lget(1),
			op(167),
			mem(54, 2, 0),
			i32((scr + 20)),
			lget(2),
			op(167),
			mem(54, 2, 0),
			lget(0),
			op(167),
			i32((scr + 16)),
			i32(1),
			i32((scr + 32)),
			callFn(wasiFn, mc),
			ltee(3),
			if_(126),
			i64(0),
			lget(3),
			op(173),
			op(125),
			else_(),
			i32((scr + 32)),
			mem(53, 2, 0),
			end(),
		),
	}
}

// Refresh the checked-access memory limit global and its per-width limits from the current page count (top of
// stack: i64 pages).
func xaBeWasmSyncMemlim(acc any) any {
	return xaBeWasmSyncLims(
		[]any{1, 2, 4, 8, 16},
		xaBeWasmAsm(acc, i64(16), op(134), i64(4096), op(125), gset(xaBeWasmGMemlim())),
	)
}

// Set each per-width limit global of widths nbs to $memlim4k - nb.
func xaBeWasmSyncLims(nbs any, acc any) any {
	if (nbs == nil) {
		return acc
	} else {
		return xaBeWasmSyncLims(
			alTail(nbs),
			xaBeWasmAsm(
				acc,
				gget(xaBeWasmGMemlim()),
				i64(alHead(nbs)),
				op(125),
				gset(xaBeWasmGLim(alHead(nbs))),
			),
		)
	}
}

// Build the wasm body (reversed) of a handwritten runtime intrinsic; returns (locals body-rev).
func xaBeWasmStubBody(nm any, mc any) any {
	wasi := alGet(mc, "wasi")
	scr := xaBeWasmScratch(mc)
	return xaBeWasmStrCase(
		nm,
		"rt_gc_entry"([]any{nil, xaObjWasmCall(xaBeWasmFidx("rt_gc_run", mc), nil)}),
		"rt_call_clo"(
			[]any{
				[]any{126},
				xaBeWasmAsm(
					nil,
					lget(0),
					i64(7),
					op(131),
					i64(4),
					op(82),
					trapIf("rt_err_notfn", mc),
					lget(0),
					lget(2),
					op(167),
					lget(1),
					op(167),
					xaBeWasmLoadCloIndex(0, alPut(map[any]any{}, "ta", 3), mc),
					ricall(xaBeWasmCloType(), mc),
				),
			},
		),
		"rt_call_clo_vec"(xaBeWasmCallVectorBody(mc)),
		("rt_sha256_blocks_shani"("rt_sb_longjmp", "rt_jit_invoke_tramp", "rt_lib_run_init_on_tc"))([]any{nil, xaObjWasmUnreachable(nil)}),
		"rt_crc32c_hw"([]any{nil, xaObjWasmI64Const(0, nil)}),
		"rt_clone_thread"([]any{nil, xaObjWasmI64Const(-38, nil)}),
		"rt_wasm_memory_size"([]any{[]any{126}, xaBeWasmAsm(nil, msize(), op(173), ltee(0), xaBeWasmSyncMemlim(), lget(0))}),
		"rt_wasm_memory_grow"(
			[]any{
				[]any{127},
				xaBeWasmAsm(
					nil,
					lget(0),
					i64(65536),
					op(86),
					if_(64),
					i64(-1),
					ret(),
					end(),
					lget(0),
					op(167),
					mgrow(),
					ltee(1),
					i32(-1),
					op(71),
					if_(64),
					msize(),
					op(173),
					xaBeWasmSyncMemlim(),
					end(),
					lget(1),
					op(172),
				),
			},
		),
		"rt_wasm_host_write"(
			func() any {
				pre := xaBeWasmAsm(nil, lget(0), i64(2), op(81), if_(64), xaBeWasmLasterrAppend(1, 2, 3, mc), end())
				if alTruthy(wasi) {
					return xaBeWasmWasiFdIo(scr, "wasi_fd_write", mc, pre)
				} else {
					return []any{
						[]any{127},
						xaBeWasmAsm(
							pre,
							lget(0),
							i64(1),
							op(81),
							lget(0),
							i64(2),
							op(81),
							op(114),
							op(69),
							if_(64),
							i64(-9),
							ret(),
							end(),
							xaBeWasmBufAppend(xaBeWasmOutbuf(mc), xaBeWasmOutbufCap(mc), scr, 1, 2, 3, nil),
							lget(2),
						),
					}
				}
			}(),
		),
		"rt_wasm_host_read"(func() any { if alTruthy(wasi) { return xaBeWasmWasiFdIo(scr, "wasi_fd_read", mc, nil) }; return []any{nil, xaObjWasmI64Const(0, nil)} }()),
		"rt_wasm_host_exit"(func() any { if (alTruthy(wasi) && (!(alTruthy(alGet(mc, "lib-p"))))) { return []any{nil, xaBeWasmAsm(nil, lget(0), op(167), callFn("wasi_proc_exit", mc), unreach())} }; return []any{nil, xaBeWasmAsm(nil, i32((scr + 8)), lget(0), mem(55, 3, 0), xaBeWasmExitThrow(mc))} }()),
		"rt_wasm_clock_ns"(
			func() any {
				if alTruthy(wasi) {
					return []any{
						nil,
						xaBeWasmAsm(
							nil,
							lget(0),
							i64(3),
							op(86),
							if_(127),
							i32(1),
							else_(),
							lget(0),
							op(167),
							end(),
							i64(1),
							i32((scr + 48)),
							callFn("wasi_clock_time_get", mc),
							if_(126),
							i64(-5),
							else_(),
							i32((scr + 48)),
							mem(41, 3, 0),
							end(),
						),
					}
				} else {
					return []any{
						nil,
						xaBeWasmAsm(
							nil,
							i32((scr + 48)),
							i32((scr + 48)),
							mem(41, 3, 0),
							i64(1000),
							op(124),
							mem(55, 3, 0),
							i32((scr + 48)),
							mem(41, 3, 0),
						),
					}
				}
			}(),
		),
		"rt_wasm_wall_ns"(
			[]any{
				nil,
				func() any {
					if alTruthy(wasi) {
						return xaBeWasmAsm(
							nil,
							i32(0),
							i64(1),
							i32((scr + 48)),
							callFn("wasi_clock_time_get", mc),
							if_(126),
							i64(-5),
							else_(),
							i32((scr + 48)),
							mem(41, 3, 0),
							end(),
						)
					} else {
						return xaObjWasmI64Const(-5, nil)
					}
				}(),
			},
		),
		"rt_wasm_oob_trap"([]any{nil, xaBeWasmFatalStubBody("rt_wasm_msg_oob", alLen(xaBeWasmMsgOob()), mc)}),
		"rt_wasm_stack_trap"([]any{nil, xaBeWasmFatalStubBody("rt_wasm_msg_stk", alLen(xaBeWasmMsgStk()), mc)}),
		"rt_wasm_reset_state"([]any{[]any{127, 127}, xaBeWasmResetStateBody(mc)}),
		"rt_wasm_restore_state"([]any{[]any{127}, xaBeWasmRestoreStateBody(mc)}),
		"rt_wasm_host_return"([]any{[]any{127, 127}, xaBeWasmHostReturnBody(mc)}),
		"rt_wasm_sync_memlim"(
			[]any{
				[]any{126},
				xaBeWasmAsm(
					nil,
					msize(),
					op(173),
					i64(16),
					op(134),
					i64(4096),
					op(125),
					ltee(0),
					gget(xaBeWasmGMemlim()),
					op(82),
					if_(64),
					lget(0),
					gset(xaBeWasmGMemlim()),
					xaBeWasmSyncLims([]any{1, 2, 4, 8, 16}),
					end(),
				),
			},
		),
		"rt_wasm_leaf_cold"([]any{nil, xaBeWasmLeafColdBody(mc)}),
		else_(xaBeWasmCompactStubBody(nm, mc)),
	)
}

// Body of an outlined bounds-checked address check `(addr: i64) -> i32` for width nb (1/2/4/8/16).
func xaBeWasmChkBody(nb any, mc any) any {
	return []any{
		nil,
		xaBeWasmAsm(
			nil,
			lget(0),
			i64(4096),
			op(125),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(0),
			op(167),
		),
	}
}

// Body of an outlined bounds-checked 64-bit load at constant offset `off` `(base: i64) -> i64`.
func xaBeWasmLd64KBody(off any, mc any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			lget(0),
			i64((off - 4096)),
			op(124),
			ltee(1),
			gget(xaBeWasmGLim(8)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(1),
			op(167),
			mem(41, 3, 4096),
		),
	}
}

// Body of an outlined bounds-checked 64-bit store at constant offset `off` `(base: i64, val: i64) -> ()`.
func xaBeWasmSt64KBody(off any, mc any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			lget(0),
			i64((off - 4096)),
			op(124),
			ltee(2),
			gget(xaBeWasmGLim(8)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(2),
			op(167),
			lget(1),
			mem(55, 3, 4096),
		),
	}
}

// Body of an outlined shadow-stack frame prologue `(rb: i32, n: i32) -> i32` (or void when `void-p`) computing `tot = rb + 8*(n+2)`.
func xaBeWasmProBody(ng any, voidP any, mc any) any {
	lim := func() any { if alTruthy(ng) { return xaBeWasmShadowLoMc(mc) }; return xaBeWasmShadowSoftMc(mc) }()
	err := func() any { if (alTruthy(ng) || (xaBeWasmFnInfo("rt_sb_stack_err", mc) == nil)) { return "rt_wasm_stack_trap" }; return "rt_sb_stack_err" }()
	core := xaBeWasmAsm(
		nil,
		gget(xaBeWasmGSsp()),
		lget(1),
		i32(3),
		op(116),
		ltee(4),
		lget(0),
		op(106),
		i32(16),
		op(106),
		op(173),
		op(125),
		ltee(2),
		i64(lim),
		op(83),
		trapIf(err, mc),
		lget(2),
		op(167),
		lget(0),
		op(106),
		ltee(3),
		lget(4),
		op(106),
		ltee(5),
		gget(xaBeWasmGFp()),
		mem(55, 3, 8),
		lget(5),
		lget(1),
		op(173),
		mem(55, 3, 0),
		xaBeWasmProZeroSlots(3, 1, 4),
		lget(5),
		i32(8),
		op(106),
		op(173),
		gset(xaBeWasmGFp()),
		lget(2),
		gset(xaBeWasmGSsp()),
		xaBeWasmSetTsbOpt(3, mc),
	)
	return []any{
		[]any{126, 127, 127, 127},
		func() any { if alTruthy(voidP) { return core }; return xaObjWasmLocalGet(3, core) }(),
	}
}

// Body of an outlined 16-byte shadow-stack frame prologue `() -> ()` (strictly for framed N=0, R=0, tot=16 fns).
func xaBeWasmPro0Body(ng any, mc any) any {
	lim := func() any { if alTruthy(ng) { return xaBeWasmShadowLoMc(mc) }; return xaBeWasmShadowSoftMc(mc) }()
	err := func() any { if (alTruthy(ng) || (xaBeWasmFnInfo("rt_sb_stack_err", mc) == nil)) { return "rt_wasm_stack_trap" }; return "rt_sb_stack_err" }()
	return []any{
		[]any{126, 127},
		xaBeWasmAsm(
			nil,
			gget(xaBeWasmGSsp()),
			i64(16),
			op(125),
			ltee(0),
			i64(lim),
			op(83),
			trapIf(err, mc),
			lget(0),
			op(167),
			ltee(1),
			gget(xaBeWasmGFp()),
			mem(55, 3, 8),
			lget(1),
			i64(0),
			mem(55, 3, 0),
			lget(1),
			i32(8),
			op(106),
			op(173),
			gset(xaBeWasmGFp()),
			lget(0),
			gset(xaBeWasmGSsp()),
		),
	}
}

// Bodies of outlined memory, shadow-frame, and bump-allocator helper stubs.
func xaBeWasmCompactStubBody(nm any, mc any) any {
	return xaBeWasmStrCase(
		nm,
		"__wasm_ld64"(xaBeWasmLd64KBody(0, mc)),
		"__wasm_ld64_o"(xaBeWasmLdOBody(8, 41, 3, mc)),
		"__wasm_ld64_m5"(xaBeWasmLd64KBody(-5, mc)),
		"__wasm_ld64_3"(xaBeWasmLd64KBody(3, mc)),
		"__wasm_ld64_6"(xaBeWasmLd64KBody(6, mc)),
		"__wasm_ld64_7"(xaBeWasmLd64KBody(7, mc)),
		"__wasm_ld64_8"(xaBeWasmLd64KBody(8, mc)),
		"__wasm_ld64_11"(xaBeWasmLd64KBody(11, mc)),
		"__wasm_ld64_14"(xaBeWasmLd64KBody(14, mc)),
		"__wasm_ld64_15"(xaBeWasmLd64KBody(15, mc)),
		"__wasm_ld64_16"(xaBeWasmLd64KBody(16, mc)),
		"__wasm_ld64_19"(xaBeWasmLd64KBody(19, mc)),
		"__wasm_ld64_24"(xaBeWasmLd64KBody(24, mc)),
		"__wasm_ld64_27"(xaBeWasmLd64KBody(27, mc)),
		"__wasm_ld8"(xaBeWasmLdKBody(0, 1, 48, 0, mc)),
		"__wasm_ld8_o"(xaBeWasmLdOBody(1, 48, 0, mc)),
		"__wasm_st8"(xaBeWasmStKBody(0, 1, 60, 0, mc)),
		"__wasm_st8_o"(xaBeWasmStOBody(1, 60, 0, mc)),
		"__wasm_st64"(xaBeWasmSt64KBody(0, mc)),
		"__wasm_st64_o"(xaBeWasmStOBody(8, 55, 3, mc)),
		"__wasm_st64_8"(xaBeWasmSt64KBody(8, mc)),
		"__wasm_st64_16"(xaBeWasmSt64KBody(16, mc)),
		"__wasm_st64_24"(xaBeWasmSt64KBody(24, mc)),
		"__wasm_st64_32"(xaBeWasmSt64KBody(32, mc)),
		"__wasm_chk1"(xaBeWasmChkBody(1, mc)),
		"__wasm_chk2"(xaBeWasmChkBody(2, mc)),
		"__wasm_chk4"(xaBeWasmChkBody(4, mc)),
		"__wasm_chk8"(xaBeWasmChkBody(8, mc)),
		"__wasm_chk16"(xaBeWasmChkBody(16, mc)),
		"__wasm_chk16_off"(
			[]any{
				nil,
				xaBeWasmAsm(
					nil,
					lget(0),
					lget(1),
					op(125),
					gget(xaBeWasmGLim(16)),
					op(86),
					trapIf("rt_wasm_oob_trap", mc),
					lget(0),
					op(167),
				),
			},
		),
		"__wasm_pro"(xaBeWasmProBody(nil, nil, mc)),
		"__wasm_pro_ng"(xaBeWasmProBody(true, nil, mc)),
		"__wasm_pro_v"(xaBeWasmProBody(nil, true, mc)),
		"__wasm_pro_v_ng"(xaBeWasmProBody(true, true, mc)),
		"__wasm_pro0"(xaBeWasmPro0Body(nil, mc)),
		"__wasm_pro0_ng"(xaBeWasmPro0Body(true, mc)),
		"__wasm_epi"(
			[]any{
				[]any{126, 127},
				xaBeWasmAsm(
					nil,
					gget(xaBeWasmGFp()),
					ltee(0),
					op(167),
					mem(41, 3, 0),
					gset(xaBeWasmGFp()),
					lget(0),
					i64(8),
					op(124),
					gset(xaBeWasmGSsp()),
					xaBeWasmSyncTsbOpt(1, mc),
				),
			},
		),
		"__wasm_epi1"(
			[]any{
				[]any{126, 127},
				xaBeWasmAsm(
					nil,
					i32(1),
					gset(xaBeWasmGMvn()),
					gget(xaBeWasmGFp()),
					ltee(0),
					op(167),
					mem(41, 3, 0),
					gset(xaBeWasmGFp()),
					lget(0),
					i64(8),
					op(124),
					gset(xaBeWasmGSsp()),
					xaBeWasmSyncTsbOpt(1, mc),
				),
			},
		),
		"__wasm_try_alloc"(
			[]any{
				[]any{126},
				xaBeWasmAsm(
					nil,
					gget(xaBeWasmGHp()),
					lget(0),
					op(124),
					ltee(1),
					gget(xaBeWasmGHp()),
					op(90),
					lget(1),
					gget(xaBeWasmGHl()),
					op(88),
					op(113),
					gget(xaBeWasmGGcStress()),
					op(69),
					op(113),
					if_(126),
					gget(xaBeWasmGHp()),
					lget(1),
					gset(xaBeWasmGHp()),
					else_(),
					i64(0),
					end(),
				),
			},
		),
		"__wasm_alloc_hdr"(
			[]any{
				[]any{126},
				xaBeWasmAsm(
					nil,
					lget(0),
					callFn("__wasm_try_alloc", mc),
					ltee(2),
					op(80),
					if_(64),
					lget(0),
					callFn("rt_alloc_slow", mc),
					lset(2),
					end(),
					lget(2),
					op(167),
					lget(1),
					mem(55, 3, 0),
					lget(2),
				),
			},
		),
		else_(xaBeWasmDietStubBody(nm, mc)),
	)
}

// Report a fatal runtime error from the static message at data label lbl (n bytes) without touching the shadow stack:
// write it to stderr (also the last-error buffer of export-c callers), then leave through rt_wasm_host_exit (WASI
// proc_exit in a standalone WASI module, else the exit tag that export-c wrappers and the entry point catch).
func xaBeWasmFatalStubBody(lbl any, n any, mc any) any {
	__th_1 := nil
	__th_2 := xaObjWasmI64Const(2, __th_1)
	__th_3 := xaBeWasmAddr64(lbl, 0, __th_2)
	__th_4 := xaObjWasmI64Const(n, __th_3)
	__th_5 := xaObjWasmCall(xaBeWasmFidx("rt_wasm_host_write", mc), __th_4)
	__th_6 := xaObjWasmDrop(__th_5)
	__th_7 := xaObjWasmI64Const(1, __th_6)
	__th_8 := xaObjWasmCall(xaBeWasmFidx("rt_wasm_host_exit", mc), __th_7)
	return xaObjWasmUnreachable(__th_8)
}

// Unwind any saved wasm32 fresh-arena snapshots below $ssp (TC[70088]), then unwind with-arena depth to tgt.
// Omitted when closed-world analysis proves the module never enters an arena.
func xaBeWasmUnwindArenaTo(tgt any, mc any, acc any) any {
	caps := alGet(mc, "caps")
	if ((!(caps == nil)) && (alGet(caps, "uses-arena") == nil)) {
		return acc
	} else {
		uw := xaBeWasmFnInfo("rt_w2p_wasm_arena_unwind", mc)
		a0 := func() any {
			if (uw == nil) {
				return acc
			} else {
				return xaBeWasmAsm(
					acc,
					i32(xaBeWasmTcArenaSave()),
					mem(41, 3, 0),
					i64(0),
					op(82),
					if_(64),
					gget(xaBeWasmGSsp()),
					call(nth(0, uw)),
					end(),
				)
			}
		}()
		__th_1 := a0
		__th_2 := xaObjWasmI32Const(xaBeWasmTcArenaDepth(), __th_1)
		__th_3 := xaObjWasmMem(41, 3, 0, __th_2)
		__th_4 := xaBeWasmAccAppend(tgt, __th_3)
		__th_5 := xaObjWasmOp(82, __th_4)
		__th_6 := xaObjWasmIf(64, __th_5)
		__th_7 := xaBeWasmAccAppend(tgt, __th_6)
		__th_8 := xaObjWasmI64Const(1, __th_7)
		__th_9 := xaObjWasmCall(xaBeWasmFidx("rt_arena_unwind_to_depth", mc), __th_8)
		return xaObjWasmEnd(__th_9)
	}
}

// Release FFI cleanup buffers down to the list head pushed by the reversed fragment tgt, calling rt_ffi_cleanup_unwind
// only when it differs from TC[70064] and the module can allocate FFI cleanup buffers.
func xaBeWasmUnwindFfiTo(tgt any, mc any, acc any) any {
	caps := alGet(mc, "caps")
	if ((!(caps == nil)) && (alGet(caps, "uses-ffi-cleanup") == nil)) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xaObjWasmI32Const(xaBeWasmTcFfiTop(), __th_1)
		__th_3 := xaObjWasmMem(41, 3, 0, __th_2)
		__th_4 := xaBeWasmAccAppend(tgt, __th_3)
		__th_5 := xaObjWasmOp(82, __th_4)
		__th_6 := xaObjWasmIf(64, __th_5)
		__th_7 := xaBeWasmAccAppend(tgt, __th_6)
		__th_8 := xaObjWasmCall(xaBeWasmFidx("rt_ffi_cleanup_unwind", mc), __th_7)
		return xaObjWasmEnd(__th_8)
	}
}

// Store the i64 pushed by the reversed fragment tgt as the c-str scratch arena top (TC[70080]); no-op in MCU mode.
func xaBeWasmSetCstrTop(tgt any, mc any, acc any) any {
	if alTruthy(alGet(mc, "mcu-nogc")) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xaObjWasmI32Const(xaBeWasmTcCstrTop(), __th_1)
		__th_3 := xaBeWasmAccAppend(tgt, __th_2)
		return xaObjWasmMem(55, 3, 0, __th_3)
	}
}

// Body of rt_wasm_restore_state(ssp fp ad fc cs ir): reinstate the activation state an export-c wrapper or the entry
// point saved on entry, releasing the arenas and FFI buffers the activation left behind.
func xaBeWasmRestoreStateBody(mc any) any {
	return xaBeWasmAsm(
		nil,
		lget(0),
		gset(xaBeWasmGSsp()),
		lget(1),
		gset(xaBeWasmGFp()),
		xaBeWasmSyncTsbFromFp(6),
		xaBeWasmUnwindArenaTo(xaObjWasmLocalGet(2, nil), mc),
		xaBeWasmUnwindFfiTo(xaObjWasmLocalGet(3, nil), mc),
		xaBeWasmSetCstrTop(xaObjWasmLocalGet(4, nil), mc),
		lget(5),
		gset(xaBeWasmGImpRec()),
	)
}

// Load the innermost host import record into local 0 and restore $ssp, $fp, $g_tsb, arena depth, FFI cleanup head, and c-str top.
func xaBeWasmRestoreImpRec(mc any, acc any) any {
	rec := xaObjWasmLocalGet(0, nil)
	return xaBeWasmAsm(
		acc,
		gget(xaBeWasmGImpRec()),
		op(167),
		lset(0),
		lget(0),
		op(173),
		gset(xaBeWasmGSsp()),
		lget(0),
		mem(41, 3, 8),
		gset(xaBeWasmGFp()),
		xaBeWasmSyncTsbFromFp(1),
		xaBeWasmUnwindArenaTo(xaObjWasmMem(41, 3, 16, rec), mc),
		xaBeWasmUnwindFfiTo(xaObjWasmMem(41, 3, 24, rec), mc),
		xaBeWasmSetCstrTop(xaObjWasmMem(41, 3, 32, rec), mc),
	)
}

// Body of rt_wasm_host_return: pop the host import record at $imp_rec once the import returned, restoring the caller's
// $ssp, $fp and in-wasm flag and unwinding arena or FFI state a nested export left behind if the host caught its trap
// (the import result stays on the caller's operand stack). $fp is back on the caller's live frame before the unwind
// routines run (a collection they trigger walks that chain), and the record stays reserved until its fields are read.
func xaBeWasmHostReturnBody(mc any) any {
	return xaBeWasmAsm(
		nil,
		callFn("rt_wasm_sync_memlim", mc),
		xaBeWasmRestoreImpRec(mc),
		lget(0),
		mem(41, 3, 40),
		op(167),
		gset(xaBeWasmGAct()),
		lget(0),
		mem(41, 3, 0),
		gset(xaBeWasmGImpRec()),
		lget(0),
		op(173),
		i64(xaBeWasmHostRecSize()),
		op(124),
		gset(xaBeWasmGSsp()),
	)
}

// Poison any busy R1 library handles (TC+73704 != 0) when the module links rt_ffi_handle_poison_busy.
func xaBeWasmPoisonBusyHandles(mc any, acc any) any {
	info := xaBeWasmFnInfo("rt_ffi_handle_poison_busy", mc)
	if (info == nil) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xaObjWasmI32Const(alWrap((xaBeWasmTcBase() + 73704)), __th_1)
		__th_3 := xaObjWasmMem(41, 3, 0, __th_2)
		__th_4 := xaObjWasmI64Const(0, __th_3)
		__th_5 := xaObjWasmOp(82, __th_4)
		__th_6 := xaObjWasmIf(64, __th_5)
		__th_7 := xaObjWasmCall(nth(0, info), __th_6)
		return xaObjWasmEnd(__th_7)
	}
}

// Body of rt_wasm_reset_state, run when a host entry finds the in-wasm flag still set (an uncatchable trap killed the
// previous activation): with no suspended host import return to the idle baseline, else roll back to the innermost
// import record, whose caller may still be live. Poisons any busy R1 handles and clears the flag.
func xaBeWasmResetStateBody(mc any) any {
	zero := xaObjWasmI64Const(0, nil)
	return xaBeWasmAsm(
		nil,
		gget(xaBeWasmGImpRec()),
		op(80),
		if_(64),
		i64(xaBeWasmShadowHi(mc)),
		gset(xaBeWasmGSsp()),
		i64(0),
		gset(xaBeWasmGFp()),
		i32(0),
		gset(xaBeWasmGTsb()),
		xaBeWasmUnwindArenaTo(zero, mc),
		xaBeWasmUnwindFfiTo(zero, mc),
		xaBeWasmSetCstrTop(zero, mc),
		else_(),
		xaBeWasmRestoreImpRec(mc),
		end(),
		xaBeWasmPoisonBusyHandles(mc),
		i32(0),
		gset(xaBeWasmGAct()),
	)
}

// Root a variadic tail handoff before calling code that can allocate or enter another closure.
func xaBeWasmThunkVar(info any, rvt any, mc any, acc any) any {
	fx_2 := xaBeWasmGenFx(3, 1024)
	return xaBeWasmAsm(
		acc,
		lget(1),
		xaBeWasmAddr32("rt_wasm_tail_argv", 0),
		op(70),
		if_(func() any { if (rvt == nil) { return 64 }; return rvt }()),
		xaBeWasmPro(fx_2, mc),
		lget(alGet(fx_2, "tsb")),
		lget(1),
		lget(2),
		i32(3),
		op(116),
		mcopy(),
		lget(2),
		op(173),
		lget(alGet(fx_2, "tsb")),
		op(173),
		call(nth(0, info)),
		xaBeWasmEpi(fx_2, mc),
		else_(),
		lget(2),
		op(173),
		lget(1),
		op(173),
		call(nth(0, info)),
		end(),
	)
}

// Build the closure-entry thunk (env i64, argv i32, argc i32) -> i64 for callable `nm`.
func xaBeWasmThunkBody(nm any, mc any) any {
	info := xaBeWasmFnInfo(nm, mc)
	ptys := nth(1, info)
	n := xaListLen(ptys)
	rvt := xaBeWasmInfoRvt(info)
	if alTruthy(xaBeWasmVariadicP(nm, mc)) {
		a := xaBeWasmAsm(nil, lget(0), gset(xaBeWasmGClo()), xaBeWasmThunkVar(info, rvt, mc))
		return xaBeWasmThunkRet(rvt, a)
	} else {
		a0 := xaBeWasmAsm(
			nil,
			lget(2),
			i32(n),
			op(71),
			if_(64),
			lget(0),
			lget(2),
			op(173),
			callFn("rt_err_arity_clo", mc),
			unreach(),
			end(),
			lget(0),
			gset(xaBeWasmGClo()),
		)
		a1 := xaBeWasmThunkArgs(ptys, 0, a0)
		if ((!(alTruthy(nth(4, info)))) && (!(rvt == nil)) && (rvt == 126)) {
			return xaBeWasmRcall(nth(0, info), mc, a1)
		} else {
			return xaBeWasmThunkRet(rvt, xaBeWasmCallLegacy(info, xaObjWasmCall(nth(0, info), a1)))
		}
	}
}

// Load thunk arguments argv[i] converted to the callee's parameter valtypes.
func xaBeWasmThunkArgs(ptys any, i any, acc any) any {
	if (ptys == nil) {
		return acc
	} else {
		return xaBeWasmThunkArgs(
			alTail(ptys),
			alWrap((i + 1)),
			xaBeWasmConv(
				126,
				xaBeWasmVt(alHead(ptys)),
				xaObjWasmMem(41, 3, alWrap((8 * i)), xaObjWasmLocalGet(1, acc)),
			),
		)
	}
}

// Convert a thunk callee's primary result to the uniform i64 result.
func xaBeWasmThunkRet(rvt any, acc any) any {
	if (rvt == nil) {
		__th_1 := acc
		__th_2 := xaObjWasmI32Const(1, __th_1)
		__th_3 := xaObjWasmGlobalSet(xaBeWasmGMvn(), __th_2)
		return xaObjWasmI64Const(7, __th_3)
	} else {
		return xaBeWasmConv(rvt, 126, acc)
	}
}

// The exchange starts at 4 MiB and grows from the linear-memory tail shared with mmap. The configured
// instance limit (default 256 MiB, up to 4 GiB) includes runtime/heap, static data, and headers.
// Hosts must refresh views after growth and normalize exported i32 pointers with `>>> 0`.
// Allocate contiguous, non-moving FFI blocks and return 0 if no range can satisfy a request.
func xaBeWasmRtFfiRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_wasm_ffi_take",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("sz"), alSym("i64")},
				[]any{alSym("avail"), alSym("i64")},
				[]any{alSym("link"), alSym("i64")},
				[]any{alSym("next"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("avail"), alSym("sz")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("+"), alSym("h"), alSym("sz")}}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rem")}, 0, alSym("next")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("rem")},
						8,
						[]any{alSym("-"), alSym("avail"), alSym("sz")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("link")}, 0, alSym("rem")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("link")}, 0, alSym("next")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("h")},
				8,
				[]any{alSym("or"), alSym("sz"), 1},
			},
			[]any{alSym("ret"), []any{alSym("+"), alSym("h"), 16}},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_ffi_grow",
			[]any{
				[]any{alSym("sz"), alSym("i64")},
				[]any{alSym("last"), alSym("i64")},
				[]any{alSym("last-link"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("head"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_ffi_free_head"}},
					[]any{alSym("extent-cell"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_ffi_extent"}},
					[]any{
						alSym("extent"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("extent-cell")}, 0},
					},
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("extent")}, 8},
					},
					[]any{alSym("mm"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_mm_brk"}},
					[]any{
						alSym("brk"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mm")}, 0},
					},
					[]any{alSym("h"), alSym("i64"), []any{alSym("+"), alSym("brk"), 16}},
					[]any{alSym("link"), alSym("i64"), alSym("last")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("brk"), alSym("end")},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("h"), alSym("brk")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("last"), alSym("head")},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("+"),
										alSym("last"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("last")}, 8},
									},
									alSym("brk"),
								},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("h"), alSym("last")},
									[]any{alSym("set!"), alSym("link"), alSym("last-link")},
								},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("need"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), alSym("h"), alSym("sz"), 65535}, -65536},
						},
						[]any{
							alSym("top"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("call"), "rt_wasm_memory_size"}, 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("need"), alSym("top")},
						[]any{
							alSym("if"),
							[]any{
								alSym("<"),
								[]any{
									alSym("call"),
									"rt_wasm_memory_grow",
									[]any{alSym("shr"), []any{alSym("-"), alSym("need"), alSym("top")}, 16},
								},
								0,
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("brk"), alSym("end")},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("brk")}, 0, alSym("extent")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("extent-cell")},
								0,
								alSym("brk"),
							},
							[]any{alSym("set!"), alSym("extent"), alSym("brk")},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("extent")}, 8, alSym("need")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mm")}, 0, alSym("need")},
					[]any{
						alSym("ret"),
						[]any{
							alSym("call"),
							"rt_wasm_ffi_take",
							alSym("h"),
							alSym("sz"),
							[]any{alSym("-"), alSym("need"), alSym("h")},
							alSym("link"),
							0,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_ffi_alloc",
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("set!"), alSym("n"), 16}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 15}, -16}, 16},
					},
					[]any{alSym("prev"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_ffi_free_head"}},
					[]any{alSym("prev-link"), alSym("i64"), alSym("prev")},
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("csz"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("csz"), alSym("sz")},
							[]any{
								alSym("ret"),
								[]any{
									alSym("call"),
									"rt_wasm_ffi_take",
									alSym("cur"),
									alSym("sz"),
									alSym("csz"),
									alSym("prev"),
									alSym("nxt"),
								},
							},
						},
						[]any{alSym("set!"), alSym("prev-link"), alSym("prev")},
						[]any{alSym("set!"), alSym("prev"), alSym("cur")},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("call"), "rt_wasm_ffi_grow", alSym("sz"), alSym("prev"), alSym("prev-link")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_ffi_free",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("base"), alSym("i64"), []any{alSym("sym-addr"), "rt_wasm_ffi_base"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("p"), []any{alSym("+"), alSym("base"), 32}},
						[]any{alSym("!="), []any{alSym("and"), alSym("p"), 15}, 0},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("if"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("set!"), alSym("n"), 16}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("h"), alSym("i64"), []any{alSym("-"), alSym("p"), 16}},
						[]any{
							alSym("sz"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 15}, -16}, 16},
						},
						[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("h"), alSym("sz")}},
						[]any{
							alSym("extent"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_wasm_ffi_extent"}},
								0,
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("extent"), 0},
							[]any{alSym("u<"), alSym("h"), []any{alSym("+"), alSym("extent"), 16}},
						},
						[]any{
							alSym("set!"),
							alSym("extent"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("extent")}, 0},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("extent"), 0}, []any{alSym("ret")}},
					[]any{
						alSym("if"),
						[]any{
							alSym("u>"),
							alSym("end"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("extent")}, 8},
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("h")}, 8},
							[]any{alSym("or"), alSym("sz"), 1},
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_wasm_fl_put",
									[]any{alSym("sym-addr"), "rt_wasm_ffi_free_head"},
									alSym("h"),
									alSym("end"),
									0,
								},
							},
						},
						[]any{alSym("ret")},
					},
				},
			},
		},
	}
}

// A minimal framed function context for generated code with np params and n GC slots.
func xaBeWasmGenFx(np any, n any) any {
	__th_1 := map[any]any{}
	__th_2 := xaBeWasmMput("name", "__wasm_gen", __th_1)
	__th_3 := xaBeWasmMput("loc", map[any]any{}, __th_2)
	__th_4 := xaBeWasmMput("lvt", map[any]any{}, __th_3)
	__th_5 := xaBeWasmMput("ta", np, __th_4)
	__th_6 := xaBeWasmMput("tb", alWrap((np + 1)), __th_5)
	__th_7 := xaBeWasmMput("tc", alWrap((np + 2)), __th_6)
	__th_8 := xaBeWasmMput("tf", alWrap((np + 3)), __th_7)
	__th_9 := xaBeWasmMput("tf2", alWrap((np + 4)), __th_8)
	__th_10 := xaBeWasmMput("tg", alWrap((np + 5)), __th_9)
	__th_11 := xaBeWasmMput("tg2", alWrap((np + 6)), __th_10)
	__th_12 := xaBeWasmMput("ti", alWrap((np + 7)), __th_11)
	__th_13 := xaBeWasmMput("ti2", alWrap((np + 8)), __th_12)
	__th_14 := xaBeWasmMput("tpc", alWrap((np + 9)), __th_13)
	__th_15 := xaBeWasmMput("tsb", alWrap((np + 10)), __th_14)
	__th_16 := xaBeWasmMput("tlow", alWrap((np + 11)), __th_15)
	__th_17 := xaBeWasmMput("tprev", alWrap((np + 12)), __th_16)
	__th_18 := xaBeWasmMput("slots", map[any]any{}, __th_17)
	__th_19 := xaBeWasmMput("K", n, __th_18)
	__th_20 := xaBeWasmMput("S", 0, __th_19)
	__th_21 := xaBeWasmMput("N", n, __th_20)
	__th_22 := xaBeWasmMput("R", 0, __th_21)
	__th_23 := xaBeWasmMput("framed", true, __th_22)
	return xaBeWasmMput("res", nil, __th_23)
}

// Local valtypes of a generated function context (the 13 standard temps).
func xaBeWasmGenLocals() any {
	return []any{126, 126, 126, 124, 124, 125, 125, 127, 127, 127, 127, 127, 126}
}

// Push frame slot k's value.
func xaBeWasmSlotGet(k any, fx_2 any, acc any) any {
	return xaObjWasmMem(41, 3, alWrap((8 * k)), xaObjWasmLocalGet(alGet(fx_2, "tsb"), acc))
}

// Store the i64 produced by `push-rev` (a reversed fragment) into frame slot k.
func xaBeWasmSlotPut(k any, pushRev any, fx_2 any, acc any) any {
	return xaObjWasmMem(
		55,
		3,
		alWrap((8 * k)),
		xaBeWasmAccAppend(pushRev, xaObjWasmLocalGet(alGet(fx_2, "tsb"), acc)),
	)
}

// Pre-intern every symbol, BigInt and string a quoted literal mentions (so startup init sees final tables).
func xaBeWasmQIntern(qv any, mc any) any {
	if (qv == nil) {
		return mc
	} else if symbolp(qv) {
		if alEqual(stringDowncase(alStr(qv)), "t") {
			return mc
		} else {
			return alPut(mc, "cmod", alTail(xaCmodInternSym(stringDowncase(alStr(qv)), alGet(mc, "cmod"))))
		}
	} else if (numberp(qv) && (!f64p(qv)) && (!alTruthy(xaBeA64FixnumFits(qv)))) {
		return alPut(mc, "cmod", alTail(xaCmodInternBig(alStr(qv), alGet(mc, "cmod"))))
	} else if pairp(qv) {
		return xaBeWasmQInternList(qv, mc)
	} else {
		return mc
	}
}

// Pre-intern each element of a quoted list spine (and its dotted tail).
func xaBeWasmQInternList(xs any, mc any) any {
	if (xs == nil) {
		return mc
	} else if pairp(xs) {
		return xaBeWasmQInternList(alTail(xs), xaBeWasmQIntern(alHead(xs), mc))
	} else {
		return xaBeWasmQIntern(xs, mc)
	}
}

// Pre-intern all quotes of the cmod.
func xaBeWasmQInternAll(quos any, mc any) any {
	if (quos == nil) {
		return mc
	} else {
		return xaBeWasmQInternAll(alTail(quos), xaBeWasmQIntern(alTail(alHead(quos)), mc))
	}
}

// Schedule reversed list elements without consuming one shadow slot per spine node.
func xaBeWasmQPairs(elems any, d any, tasks any) any {
	if (elems == nil) {
		return tasks
	} else {
		return xaBeWasmQPairs(
			alTail(elems),
			d,
			alCons([]any{alSym("visit"), alWrap((d + 1)), alHead(elems)}, alCons([]any{alSym("pair"), d, nil}, tasks)),
		)
	}
}

// Schedule vector elements into consecutive, GC-visible shadow slots.
func xaBeWasmQVector(rev any, k any, tasks any) any {
	if (rev == nil) {
		return tasks
	} else {
		return xaBeWasmQVector(
			alTail(rev),
			alWrap((k - 1)),
			alCons([]any{alSym("visit"), k, alHead(rev)}, tasks),
		)
	}
}

// Emit an atomic quote value; compound values are handled by the worklist.
func xaBeWasmQAtom(qv any, mc any) any {
	if (qv == nil) {
		return alCons(xaObjWasmI64Const(7, nil), mc)
	} else if stringp(qv) {
		return xaBeWasmStrConst(qv, mc, nil)
	} else if symbolp(qv) {
		return xaBeWasmSymConst(alStr(qv), mc, nil)
	} else if f64p(qv) {
		return xaBeWasmStaticF64Box(xaBeA64F64ToBits(qv), mc, nil)
	} else if numberp(qv) {
		return xaBeWasmIntVal(qv, mc, nil)
	} else {
		panic(alCat("unsupported on wasm32: quoted literal ", formatSexp(qv)))
	}
}

// Construct quote objects in postorder, leaving every intermediate rooted across calls.
func xaBeWasmQWork(tasks any, fx_2 any, mc any, acc any) any {
	if (tasks == nil) {
		return alCons(acc, mc)
	} else {
		op := nth(0, alHead(tasks))
		d := nth(1, alHead(tasks))
		rest := alTail(tasks)
		qv := nth(2, alHead(tasks))
		if alEq(op, alSym("pair")) {
			call := func() any {
				__th_1 := nil
				__th_2 := xaBeWasmSlotGet(alWrap((d + 1)), fx_2, __th_1)
				__th_3 := xaBeWasmSlotGet(d, fx_2, __th_2)
				return xaObjWasmCall(xaBeWasmFidx("rt_b_cons", mc), __th_3)
			}()
			return xaBeWasmQWork(rest, fx_2, mc, xaBeWasmSlotPut(d, call, fx_2, acc))
		} else if alEq(op, alSym("map")) {
			call := xaObjWasmCall(
				xaBeWasmFidx("rt_b_map_from_pairs", mc),
				xaBeWasmSlotGet(alWrap((d + 1)), fx_2, nil),
			)
			return xaBeWasmQWork(rest, fx_2, mc, xaBeWasmSlotPut(d, call, fx_2, acc))
		} else if alEq(op, alSym("vec")) {
			call := func() any {
				__th_1 := nil
				__th_2 := xaObjWasmI64Const(qv, __th_1)
				__th_3 := xaObjWasmLocalGet(alGet(fx_2, "tsb"), __th_2)
				__th_4 := xaObjWasmI32Const(alWrap((8 * alWrap((d + 1)))), __th_3)
				__th_5 := xaObjWasmOp(106, __th_4)
				__th_6 := xaObjWasmOp(173, __th_5)
				return xaObjWasmCall(xaBeWasmFidx("rt_b_vec", mc), __th_6)
			}()
			return xaBeWasmQWork(rest, fx_2, mc, xaBeWasmSlotPut(d, call, fx_2, acc))
		} else if alEq(op, alSym("vset")) {
			a1 := func() any {
				__th_1 := acc
				__th_2 := xaBeWasmSlotGet(d, fx_2, __th_1)
				__th_3 := xaObjWasmI64Const(alWrap((11 + alWrap((8 * qv)))), __th_2)
				__th_4 := xaObjWasmOp(124, __th_3)
				__th_5 := xaBeWasmSlotGet(alWrap((d + 1)), fx_2, __th_4)
				return xaObjWasmCall(xaBeWasmFidx("rt_rem_slot", mc), __th_5)
			}()
			return xaBeWasmQWork(rest, fx_2, mc, a1)
		} else if (d >= alGet(fx_2, "N")) {
			panic("unsupported on wasm32: quoted literal exceeds startup shadow slots")
		} else if (pairp(qv) && alEq(alHead(qv), alSym("__xa_vec_lit"))) {
			if (!alTruthy(xaAirProperListP(alTail(qv)))) {
				panic("Malformed vector literal: improper argument list")
			} else {
				n := xaListLen(alTail(qv))
				if (n >= 32) {
					if (alWrap((d + 1)) >= alGet(fx_2, "N")) {
						panic("unsupported on wasm32: quoted vector exceeds startup shadow slots")
					} else {
						alloc := func() any {
							__th_1 := nil
							__th_2 := xaObjWasmI64Const(n, __th_1)
							return xaObjWasmCall(xaBeWasmFidx("rt_w2p_alloc_vec_nil", mc), __th_2)
						}()
						a1 := xaBeWasmSlotPut(d, alloc, fx_2, acc)
						return xaBeWasmQWork(xaBeWasmQVecFill(reverse(alTail(qv)), d, alWrap((n - 1)), rest), fx_2, mc, a1)
					}
				} else if (alWrap((d + n)) >= alGet(fx_2, "N")) {
					panic("unsupported on wasm32: quoted vector exceeds startup shadow slots")
				} else {
					return xaBeWasmQWork(
						xaBeWasmQVector(reverse(alTail(qv)), alWrap((d + n)), alCons([]any{alSym("vec"), d, n}, rest)),
						fx_2,
						mc,
						acc,
					)
				}
			}
		} else if (pairp(qv) && alEq(alHead(qv), alSym("__xa_map_lit"))) {
			return xaBeWasmQWork(
				alCons([]any{alSym("visit"), alWrap((d + 1)), alTail(qv)}, alCons([]any{alSym("map"), d, nil}, rest)),
				fx_2,
				mc,
				acc,
			)
		} else if pairp(qv) {
			sp := xaQpairSplit(qv, nil)
			return xaBeWasmQWork(
				alCons([]any{alSym("visit"), d, alTail(sp)}, xaBeWasmQPairs(reverse(alHead(sp)), d, rest)),
				fx_2,
				mc,
				acc,
			)
		} else {
			r := xaBeWasmQAtom(qv, mc)
			return xaBeWasmQWork(rest, fx_2, alTail(r), xaBeWasmSlotPut(d, alHead(r), fx_2, acc))
		}
	}
}

// Build a quoted value into one slot, using higher slots as rooted scratch.
func xaBeWasmQbuild(qv any, d any, fx_2 any, mc any, acc any) any {
	return xaBeWasmQWork([]any{[]any{alSym("visit"), d, qv}}, fx_2, mc, acc)
}

// Emit construction of every quoted aggregate into its xq_N slot.
func xaBeWasmInitQuotes(quos any, fx_2 any, mc any, acc any) any {
	if (quos == nil) {
		return alCons(acc, mc)
	} else {
		ent := alHead(quos)
		r := xaBeWasmQbuild(alTail(ent), 0, fx_2, mc, acc)
		lbl := xaObjSym("xq_", alHead(ent), alGet(alTail(r), "cmod"))
		a1 := func() any {
			__th_1 := alHead(r)
			__th_2 := xaBeWasmAddr32(lbl, 0, __th_1)
			__th_3 := xaBeWasmSlotGet(0, fx_2, __th_2)
			return xaObjWasmMem(55, 3, 0, __th_3)
		}()
		return xaBeWasmInitQuotes(alTail(quos), fx_2, alTail(r), a1)
	}
}

// Generate the one-time runtime initializer (TC, shadow stack, heap via rt_init_main_tc with the --gc-size nursery
// recorded in mc, program init).
func xaBeWasmGenRtInit(mc any) any {
	tc := xaBeWasmTcBase()
	a := xaBeWasmAsm(
		nil,
		gget(xaBeWasmGInited()),
		i32(2),
		op(78),
		if_(64),
		ret(),
		end(),
		gget(xaBeWasmGInited()),
		if_(64),
		xaBeWasmExitThrow(mc),
		end(),
		i32(1),
		gset(xaBeWasmGInited()),
		i64(1152921504606846980),
		gset(xaBeWasmGLeafErr()),
		xaBeWasmInitTry(mc),
		i32(tc),
		i64(tc),
		mem(55, 3, 0),
		i32((tc + 504)),
		i64(func() any { if alTruthy(alGet(mc, "mcu-nogc")) { return 12288 }; return 266240 }()),
		mem(55, 3, 0),
		xaBeWasmInitSyncMemlim(mc),
		xaBeWasmAddr32("rt_wasm_mm_brk", 0),
		xaBeWasmAddr64("rt_wasm_mmap_base", 0),
		mem(55, 3, 0),
		xaBeWasmInitFfiArena(mc),
		i64(xaBeWasmShadowHi(mc)),
		gset(xaBeWasmGSsp()),
		i64(0),
		gset(xaBeWasmGFp()),
		i64(0),
		i64(0),
		i64(xaBeWasmMg(mc, "nursery")),
		callFn("rt_init_main_tc", mc),
		xaBeWasmInitCallProg(mc),
		xaBeWasmInitGcStress(mc),
		i32(2),
		gset(xaBeWasmGInited()),
		i64(0),
		gset(xaBeWasmGLeafErr()),
		xaBeWasmInitCatch(mc),
	)
	return []any{"__wasm_rt_init", nil, nil, nil, a}
}

// Pre-initialize old-gen during startup only when `alien_wasm_gc_stress(1)` is armed before init.
// local
func xaBeWasmInitGcStress(mc any, acc any) any {
	if (alTruthy(alGet(alGet(mc, "caps"), "uses-heap")) && (!(xaBeWasmFnInfo("rt_gc_run", mc) == nil))) {
		return xaBeWasmAsm(acc, gget(xaBeWasmGGcStress()), if_(64), callFn("rt_gc_run", mc), end())
	} else {
		return acc
	}
}

// Emit `call xa_init_program` only when the program actually has startup symbols, BigInts, quotes, or top-level forms.
func xaBeWasmInitCallProg(mc any, acc any) any {
	if alTruthy(alGet(mc, "has-init")) {
		return xaObjWasmCall(xaBeWasmFidx("xa_init_program", mc), acc)
	} else {
		return acc
	}
}

// Open the try of the runtime initializer (nothing under --wasm-no-eh, where a failed init traps with $inited at 1).
func xaBeWasmInitTry(mc any, acc any) any {
	if alTruthy(xaBeWasmO(mc, "no-eh")) {
		return acc
	} else {
		return xaObjWasmTry(64, acc)
	}
}

// Close the initializer try: a host exception marks initialization failed (-1) and propagates.
func xaBeWasmInitCatch(mc any, acc any) any {
	if alTruthy(xaBeWasmO(mc, "no-eh")) {
		return acc
	} else {
		return xaBeWasmAsm(acc, catchAll(), i32(-1), gset(xaBeWasmGInited()), rethrow(0), end())
	}
}

// Enter wasm from the host: refresh the linear-memory bounds-check globals after any host memory.grow(); when the
// in-wasm flag is still set, an uncatchable trap killed the previous activation, so rt_wasm_reset_state recovers its
// shadow stack, arenas and FFI buffers first; then mark wasm code as running.
func xaBeWasmEnter(mc any, acc any) any {
	return xaBeWasmAsm(
		acc,
		callFn("rt_wasm_sync_memlim", mc),
		gget(xaBeWasmGAct()),
		if_(64),
		callFn("rt_wasm_reset_state", mc),
		end(),
		i32(1),
		gset(xaBeWasmGAct()),
	)
}

// Leave wasm for the host: clear the in-wasm flag.
func xaBeWasmLeave(acc any) any {
	return xaObjWasmGlobalSet(xaBeWasmGAct(), xaObjWasmI32Const(0, acc))
}

// Restore the state xa-be-wasm-save-state stored at sv (stack-neutral, so a pending result stays on the stack).
func xaBeWasmRestoreState(sv any, mc any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(sv),
		lget(alWrap((sv + 1))),
		lget(alWrap((sv + 2))),
		lget(alWrap((sv + 3))),
		lget(alWrap((sv + 4))),
		lget(alWrap((sv + 5))),
		callFn("rt_wasm_restore_state", mc),
	)
}

// Wasm valtypes of the six saved-state locals of an export-c wrapper or the entry point.
func xaBeWasmStateLocals() any {
	return []any{126, 126, 126, 126, 126, 126}
}

// Generate the standalone entry: init + entry function, exit code from a fixnum result, exit-tag catch. Like an
// export-c wrapper it follows the activation protocol, so exports called later start from clean state even after
// the program exited through the exit tag, a host exception (catch_all) or an uncatchable trap.
func xaBeWasmGenMain(entry any, mc any) any {
	scr := xaBeWasmScratch(mc)
	wasi := alGet(mc, "wasi")
	sv := func() any { if alTruthy(wasi) { return 2 }; return 1 }()
	einfo := func() any { if (entry == nil) { return nil }; return xaBeWasmFnInfo(entry, mc) }()
	_ = func() any { if (pairp(einfo) && pairp(nth(1, einfo))) { return func() any { panic(alCat("unsupported on wasm32: entry function requires arguments: ", entry)) }() }; return true }()
	callEntry := func() any {
		if (einfo == nil) {
			return xaObjWasmI64Const(7, nil)
		} else if (xaBeWasmInfoRvt(einfo) == nil) {
			return xaObjWasmI64Const(7, xaObjWasmCall(nth(0, einfo), nil))
		} else {
			return xaBeWasmConv(
				xaBeWasmInfoRvt(einfo),
				126,
				xaBeWasmCallLegacy(einfo, xaObjWasmCall(nth(0, einfo), nil)),
			)
		}
	}()
	body := xaBeWasmAsm(
		nil,
		callFn("__wasm_rt_init", mc),
		xaBeWasmAccAppend(callEntry),
		ltee(0),
		i64(7),
		op(131),
		op(80),
		if_(127),
		lget(0),
		i64(3),
		op(135),
		op(167),
		else_(),
		i32(0),
		end(),
	)
	dflt := xaBeWasmAsm(nil, i32((scr + 8)), mem(40, 2, 0))
	a0 := xaBeWasmHelperGuard(sv, 127, body, dflt, mc)
	if alTruthy(wasi) {
		return []any{
			"_start",
			nil,
			nil,
			xaAppendFast([]any{126, 127}, xaBeWasmStateLocals()),
			xaBeWasmAsm(a0, ltee(1), if_(64), lget(1), callFn("wasi_proc_exit", mc), end()),
		}
	} else {
		return []any{"main", nil, []any{127}, alCons(126, xaBeWasmStateLocals()), a0}
	}
}

// Runtime routine converting an FFI parameter of type ty (wasm valtype already on stack) into a val; a bool keeps only
// its C ABI low byte (as the native movzbq / ldrb loads do), so dirty upper bits never read as true.
func xaBeWasmFfiIn(ty any, mc any, acc any) any {
	s := alStr(ty)
	return xaBeWasmStrCase(
		s,
		"i64"("int")(xaObjWasmCall(xaBeWasmFidx("rt_ffi_i64_to_val", mc), acc)),
		"u64"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_u64_to_val", mc), acc)),
		"i32"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_i64_to_val", mc), alCons(172, acc))),
		"u32"("c-ptr")(xaObjWasmCall(xaBeWasmFidx("rt_ffi_u64_to_val", mc), alCons(173, acc))),
		"bool"(xaBeWasmAsm(acc, i32(255), cons(113), cons(173), callFn("rt_ffi_bool_to_val", mc))),
		"f64"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_box_f64", mc), acc)),
		"f32"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_box_f64", mc), alCons(187, acc))),
		"c-str"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_cstr_to_val", mc), alCons(173, acc))),
		else_(func() any { panic(alCat("unsupported on wasm32: export-c parameter type ", s)) }()),
	)
}

// Convert the val on the stack to an FFI result of type ty (wasm valtype), or drop for void.
func xaBeWasmFfiOut(ty any, mc any, acc any) any {
	s := alStr(ty)
	return xaBeWasmStrCase(
		s,
		"i64"("int")(xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_i64", mc), acc)),
		"u64"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_u64", mc), acc)),
		"i32"(alCons(167, xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_i32", mc), acc))),
		"u32"("c-ptr")(alCons(167, xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_u32", mc), acc))),
		"bool"(alCons(167, xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_bool", mc), acc))),
		"f64"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_f64", mc), acc)),
		"f32"(xaObjWasmCall(xaBeWasmFidx("rt_ffi_val_to_f32", mc), acc)),
		"void"(xaObjWasmDrop(acc)),
		"c-str"(func() any { panic("unsupported on wasm32: export-c returning c-str (moving-heap pointers never cross wasm exports)") }()),
		else_(func() any { panic(alCat("unsupported on wasm32: export-c result type ", s)) }()),
	)
}

// Error sentinel value of an FFI result valtype for export-c error returns.
func xaBeWasmFfiErrVal(ty any, onErr any, acc any) any {
	vt := xaBeWasmFfiVt(ty)
	s := alStr(ty)
	v := func() any { if (onErr == nil) { return 0 }; return onErr }()
	if alEqual(s, "void") {
		return acc
	} else if (vt == 126) {
		return xaObjWasmI64Const(v, acc)
	} else if (vt == 124) {
		return xaObjWasmF64ConstBits(0, acc)
	} else if (vt == 125) {
		return xaObjWasmF32ConstBits(0, acc)
	} else {
		return xaObjWasmI32Const(v, acc)
	}
}

// Zero/sentinel value of an FFI result valtype for error returns.
func xaBeWasmFfiZero(ty any, acc any) any {
	return xaBeWasmFfiErrVal(ty, 0, acc)
}

// Push frame slots 0..n-1.
func xaBeWasmPushSlots(i any, n any, fx_2 any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeWasmPushSlots(alWrap((i + 1)), n, fx_2, xaBeWasmSlotGet(i, fx_2, acc))
	}
}

// Generate one export-c wrapper: recover from a trapped previous activation, init, marshal params into GC slots, call,
// marshal the result. Every exit (return, the exit tag of an Alien error, or a host exception through catch_all)
// restores the entry shadow stack, arena depth, FFI cleanup list and c-str scratch top, so a failed call leaks nothing.
func xaBeWasmGenExport(d any, mc any) any {
	csym := xaFfiExpCSym(d)
	afn := xaFfiExpAlienFn(d)
	ps := xaFfiExpParams(d)
	ret := xaFfiExpRet(d)
	np := xaListLen(ps)
	pvts := xaBeWasmFfiPvts(ps, nil)
	nwp := xaListLen(pvts)
	rvt := func() any { if alEqual(alStr(ret), "void") { return nil }; return xaBeWasmFfiVt(ret) }()
	info := xaBeWasmFnInfo(afn, mc)
	_ = func() any { if (info == nil) { return func() any { panic(alCat("xa-be-wasm: export-c target not found: ", alStr(afn))) }() }; return true }()
	if (alTruthy(xaBeWasmO(mc, "no-eh")) &&
		alTruthy(func() any {
			imps := alGet(mc, "imports")
			caps := alGet(mc, "caps")
			nogc := alGet(mc, "nogc")
			return alAnd(
				((imps == nil) || (alLen(imps) == 0)),
				func() any {
					return alAnd(
						(alGet(caps, "uses-heap") == nil),
						func() any {
							return alAnd(
								(alGet(caps, "uses-arena") == nil),
								func() any {
									return alAnd(
										(alGet(caps, "uses-ffi-cleanup") == nil),
										func() any {
											return alAnd(
												(!(alGet(nogc, alStr(afn)) == nil)),
												func() any {
													return xaBeWasmMcuMarshalsNogcP(nogc, mc)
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
		}()) &&
		alTruthy(xaBeWasmExpNogcIntP(d))) {
		return xaBeWasmGenExportMcu(csym, pvts, rvt, ps, info, ret, mc)
	} else {
		fx_2 := alPut(xaBeWasmGenFx(nwp, func() any { if (np > 0) { return np }; return 1 }()), "has-hnd", true)
		sv := alWrap((nwp + 13))
		bt := func() any { if (rvt == nil) { return 64 }; return rvt }()
		call := func() any {
			a := xaObjWasmCall(nth(0, info), xaBeWasmPushSlots(0, np, fx_2, nil))
			if (xaBeWasmInfoRvt(info) == nil) {
				return xaObjWasmI64Const(7, a)
			} else {
				return xaBeWasmConv(xaBeWasmInfoRvt(info), 126, xaBeWasmCallLegacy(info, a))
			}
		}()
		body := xaBeWasmAsm(
			nil,
			callFn("__wasm_rt_init", mc),
			i32((xaBeWasmScratch(mc) + 24)),
			i32(0),
			mem(54, 2, 0),
			i32(xaBeWasmLasterr(mc)),
			i32(0),
			mem(58, 0, 0),
			i32(2),
			gset(xaBeWasmGInited()),
			i64(0),
			gset(xaBeWasmGLeafErr()),
			xaBeWasmPro(fx_2, mc),
			xaBeWasmExpParams(ps, 0, fx_2, mc),
			xaBeWasmAccAppend(call),
			xaBeWasmFfiOut(ret, mc),
		)
		a0 := xaBeWasmHelperGuard(sv, bt, body, xaBeWasmFfiErrVal(ret, xaFfiExpOnError(d), nil), mc)
		return []any{
			csym,
			pvts,
			func() any { if (rvt == nil) { return nil }; return []any{rvt} }(),
			xaAppendFast(xaBeWasmGenLocals(), xaBeWasmStateLocals()),
			a0,
		}
	}
}

// Opt-in embedded option k of the module context: the --wasm-* map the CLI stores in target descriptor slot 8
// ("no-eh", "no-simd", "no-tail-call", "compact", "strip", "min-pages", "max-pages", "import-memory"); nil when unset.
func xaBeWasmO(mc any, k any) any {
	o := alGet(mc, "wo")
	if (o == nil) {
		return nil
	} else {
		return alGet(o, k)
	}
}

// Wrap a host helper body under the activation protocol of export-c wrappers: recover a trapped previous activation,
// save the state into the six locals from sv, run the reversed fragment body (leaving a bt-typed value) inside try,
// yield the reversed fragment dflt on the exit tag, and restore the state on every exit. Under --wasm-no-eh the body
// runs without try: an Alien error traps and the next host entry recovers through the in-wasm flag, but a host
// exception thrown out of an extern-c import leaves its import record, so the host must call alien_wasm_reset() at
// top level before reusing the instance (without catch_all that state looks like a legitimate reentrant call).
func xaBeWasmHelperGuard(sv any, bt any, body any, dflt any, mc any) any {
	if alTruthy(xaBeWasmO(mc, "no-eh")) {
		return xaBeWasmAsm(
			nil,
			xaBeWasmEnter(mc),
			xaBeWasmSaveState(sv, mc),
			xaBeWasmAccAppend(body),
			xaBeWasmRestoreState(sv, mc),
			xaBeWasmLeave(),
		)
	} else {
		return xaBeWasmAsm(
			nil,
			xaBeWasmEnter(mc),
			xaBeWasmSaveState(sv, mc),
			try(bt),
			xaBeWasmAccAppend(body),
			catch(xaBeWasmExitTag()),
			xaBeWasmPoisonBusyHandles(mc),
			xaBeWasmAccAppend(dflt),
			catchAll(),
			xaBeWasmPoisonBusyHandles(mc),
			xaBeWasmRestoreState(sv, mc),
			xaBeWasmLeave(),
			rethrow(0),
			end(),
			xaBeWasmRestoreState(sv, mc),
			xaBeWasmLeave(),
		)
	}
}

// Leave through the exit tag, or trap with `unreachable` under --wasm-no-eh (which emits no exception handling).
func xaBeWasmExitThrow(mc any, acc any) any {
	if alTruthy(xaBeWasmO(mc, "no-eh")) {
		return xaObjWasmUnreachable(acc)
	} else {
		return xaObjWasmThrow(xaBeWasmExitTag(), acc)
	}
}

// Generate the host helper exports (allocator, prefixed lifecycle, last error, output capture, exit code, and the
// alien_wasm_reset recovery call). The helpers that run wasm code follow the export-c activation protocol.
func xaBeWasmGenHelpers(mc any, libPfx any) any {
	scr := xaBeWasmScratch(mc)
	init := xaBeWasmFidx("__wasm_rt_init", mc)
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	mcu := alGet(mc, "mcu-nogc")
	return []any{
		func() any {
			if alTruthy(mcu) {
				return []any{"alien_wasm_alloc", []any{127}, []any{127}, nil, xaObjWasmI32Const(0, nil)}
			} else {
				return []any{
					"alien_wasm_alloc",
					[]any{127},
					[]any{127},
					xaBeWasmStateLocals(),
					xaBeWasmHelperGuard(
						1,
						127,
						xaBeWasmAsm(nil, call(init), lget(0), op(173), callFn("rt_wasm_ffi_alloc", mc), op(167)),
						xaObjWasmI32Const(0, nil),
						mc,
					),
				}
			}
		}(),
		func() any {
			if alTruthy(mcu) {
				return []any{"alien_wasm_free", []any{127, 127}, nil, nil, nil}
			} else {
				return []any{
					"alien_wasm_free",
					[]any{127, 127},
					nil,
					xaBeWasmStateLocals(),
					xaBeWasmHelperGuard(
						2,
						64,
						xaBeWasmAsm(nil, call(init), lget(0), op(173), lget(1), op(173), callFn("rt_wasm_ffi_free", mc)),
						nil,
						mc,
					),
				}
			}
		}(),
		[]any{
			"alien_wasm_reset",
			nil,
			nil,
			nil,
			xaBeWasmAsm(nil, i64(0), gset(xaBeWasmGImpRec()), callFn("rt_wasm_reset_state", mc)),
		},
		[]any{alCat(pfx, "alien_abi_version"), nil, []any{127}, nil, xaObjWasmI32Const(1, nil)},
		[]any{alCat(pfx, "alien_last_error"), nil, []any{127}, nil, xaBeWasmLastErrorBody(mc)},
		[]any{
			"alien_wasm_gc_stress",
			[]any{127},
			nil,
			nil,
			xaObjWasmGlobalSet(xaBeWasmGGcStress(), xaObjWasmLocalGet(0, nil)),
		},
		[]any{
			"alien_wasm_gc_stress_count",
			nil,
			[]any{126},
			nil,
			xaObjWasmGlobalGet(xaBeWasmGGcStressCount(), nil),
		},
		[]any{"alien_out_ptr", nil, []any{127}, nil, xaObjWasmI32Const(xaBeWasmOutbuf(mc), nil)},
		[]any{
			"alien_out_len",
			nil,
			[]any{127},
			nil,
			xaObjWasmMem(40, 2, 0, xaObjWasmI32Const(scr, nil)),
		},
		[]any{"alien_out_reset", nil, nil, nil, xaBeWasmAsm(nil, i32(scr), i32(0), mem(54, 2, 0))},
		[]any{
			"alien_exit_code",
			nil,
			[]any{127},
			nil,
			xaObjWasmMem(40, 2, 0, xaObjWasmI32Const((scr + 8), nil)),
		},
		func() any {
			if (alTruthy(mcu) && alTruthy(xaBeWasmO(mc, "no-eh"))) {
				return []any{
					alCat(pfx, "alien_lib_init"),
					nil,
					[]any{127},
					nil,
					xaBeWasmAsm(nil, xaBeWasmEnter(mc), call(init), xaBeWasmLeave(), i32(0)),
				}
			} else {
				return []any{
					alCat(pfx, "alien_lib_init"),
					nil,
					[]any{127},
					xaBeWasmStateLocals(),
					xaBeWasmHelperGuard(
						0,
						127,
						xaBeWasmAsm(nil, call(init), i32(0)),
						xaObjWasmI32Const(-1, nil),
						mc,
					),
				}
			}
		}(),
		[]any{alCat(pfx, "alien_lib_thread_detach"), nil, []any{127}, nil, xaObjWasmI32Const(0, nil)},
		[]any{alCat(pfx, "alien_lib_shutdown"), nil, []any{127}, nil, xaObjWasmI32Const(0, nil)},
	}
}

// Pass 1: assign addresses to every data label (quad 8, ascii len, zero-bytes n, align8/16).
func xaBeWasmDataPass1(ins any, pos any, amap any) any {
	if (ins == nil) {
		return alCons(pos, amap)
	} else {
		x := alHead(ins)
		op := alHead(x)
		if (op == 0) {
			return xaBeWasmDataPass1(alTail(ins), pos, alPut(amap, nth(1, x), pos))
		} else if ((op == 46) || (op == 47)) {
			return xaBeWasmDataPass1(alTail(ins), alWrap((pos + 8)), amap)
		} else if (op == 48) {
			return xaBeWasmDataPass1(alTail(ins), alWrap((pos + alLen(nth(1, x)))), amap)
		} else if (op == 49) {
			return xaBeWasmDataPass1(alTail(ins), alWrap((pos + nth(1, x))), amap)
		} else if (op == 50) {
			return xaBeWasmDataPass1(alTail(ins), xaBeWasmAlign(pos, 8), amap)
		} else if (op == 51) {
			return xaBeWasmDataPass1(alTail(ins), xaBeWasmAlign(pos, 16), amap)
		} else {
			panic(alCat("xa-be-wasm: unsupported data IR op ", alStr(op)))
		}
	}
}

// Pass 2: emit data bytes (reversed) resolving quad-labels to addresses or closure-thunk table slots.
func xaBeWasmDataPass2(ins any, pos any, amap any, mc any, acc any) any {
	if (ins == nil) {
		return alCons(acc, mc)
	} else {
		x := alHead(ins)
		op := alHead(x)
		if (op == 0) {
			return xaBeWasmDataPass2(alTail(ins), pos, amap, mc, acc)
		} else if (op == 46) {
			return xaBeWasmDataPass2(
				alTail(ins),
				alWrap((pos + 8)),
				amap,
				mc,
				xaObjWasmLe(alMod(nth(1, x), alBigInt("18446744073709551616")), 8, acc),
			)
		} else if (op == 47) {
			lbl := nth(1, x)
			fnm := xaBeWasmCodeLblName(lbl, mc)
			if (!(fnm == nil)) {
				sr := xaBeWasmThunkSlot(fnm, mc)
				return xaBeWasmDataPass2(
					alTail(ins),
					alWrap((pos + 8)),
					amap,
					alTail(sr),
					xaObjWasmLe(alHead(sr), 8, acc),
				)
			} else {
				a := alGet(amap, lbl)
				if (a == nil) {
					panic(alCat("xa-be-wasm: unresolved data label ", alStr(lbl)))
				} else {
					return xaBeWasmDataPass2(alTail(ins), alWrap((pos + 8)), amap, mc, xaObjWasmLe(a, 8, acc))
				}
			}
		} else if (op == 48) {
			return xaBeWasmDataPass2(
				alTail(ins),
				alWrap((pos + alLen(nth(1, x)))),
				amap,
				mc,
				xaObjWasmStrBytes(nth(1, x), 0, alLen(nth(1, x)), acc),
			)
		} else if (op == 49) {
			return xaBeWasmDataPass2(
				alTail(ins),
				alWrap((pos + nth(1, x))),
				amap,
				mc,
				xaBeWasmRepeat(0, nth(1, x), acc),
			)
		} else if (op == 50) {
			np := xaBeWasmAlign(pos, 8)
			return xaBeWasmDataPass2(alTail(ins), np, amap, mc, xaBeWasmRepeat(0, alWrap((np - pos)), acc))
		} else if (op == 51) {
			np := xaBeWasmAlign(pos, 16)
			return xaBeWasmDataPass2(alTail(ins), np, amap, mc, xaBeWasmRepeat(0, alWrap((np - pos)), acc))
		} else {
			panic(alCat("xa-be-wasm: unsupported data IR op ", alStr(op)))
		}
	}
}

// Split zero-initialized memory into active segments without exceeding V8's 100,000-segment limit.
func xaBeWasmSegments(bs any, pos any) any {
	return xaBeWasmSegmentsLoop(bs, pos, nil, 0, 0, 100000, nil)
}

// Skip zero runs of 16+ bytes while reserving one segment for the remaining payload.
// Sixteen pays for the new offset/length header and avoids splitting common qword padding.
func xaBeWasmSegmentsLoop(bs any, pos any, cur any, curStart any, zrun any, remaining any, acc any) any {
	if (bs == nil) {
		return reverse(func() any { if (cur == nil) { return acc }; return alCons([]any{curStart, reverse(xaBeWasmDropN(cur, zrun))}, acc) }())
	} else if (alHead(bs) == 0) {
		if (cur == nil) {
			return xaBeWasmSegmentsLoop(alTail(bs), alWrap((pos + 1)), nil, curStart, 0, remaining, acc)
		} else if ((remaining > 1) && (alWrap((zrun + 1)) >= 16)) {
			return xaBeWasmSegmentsLoop(
				alTail(bs),
				alWrap((pos + 1)),
				nil,
				0,
				0,
				alWrap((remaining - 1)),
				alCons([]any{curStart, reverse(xaBeWasmDropN(cur, zrun))}, acc),
			)
		} else {
			return xaBeWasmSegmentsLoop(
				alTail(bs),
				alWrap((pos + 1)),
				alCons(0, cur),
				curStart,
				alWrap((zrun + 1)),
				remaining,
				acc,
			)
		}
	} else {
		if (cur == nil) {
			return xaBeWasmSegmentsLoop(alTail(bs), alWrap((pos + 1)), []any{alHead(bs)}, pos, 0, remaining, acc)
		} else {
			return xaBeWasmSegmentsLoop(
				alTail(bs),
				alWrap((pos + 1)),
				alCons(alHead(bs), cur),
				curStart,
				0,
				remaining,
				acc,
			)
		}
	}
}

// Drop the first n elements of a list.
func xaBeWasmDropN(xs any, n any) any {
	if ((n <= 0) || (xs == nil)) {
		return xs
	} else {
		return xaBeWasmDropN(alTail(xs), alWrap((n - 1)))
	}
}

// Wasm-specific static cells appended to the data image (lazy CRC32C BSS table, static `t` symbol, allocator heads,
// tail-call handoff buffer, and the messages of the frameless fatal-error stubs).
func xaBeWasmOwnData() any {
	return []any{
		[]any{50},
		[]any{0, "rt_wasm_crc32c_init"},
		[]any{46, 0},
		[]any{0, "rt_wasm_crc32c_tab"},
		[]any{49, 4096},
		[]any{0, "rt_wasm_sp_nl"},
		[]any{48, " \n"},
		[]any{50},
		[]any{0, "rt_wasm_static_str_t"},
		[]any{46, 6160},
		[]any{46, 1},
		[]any{48, "t"},
		[]any{49, 7},
		[]any{0, "rt_wasm_static_sym_t"},
		[]any{46, 8216},
		[]any{46, 0},
		[]any{46, 3928219553431546053},
		[]any{46, 0},
		[]any{50},
		[]any{0, "rt_wasm_mm_free"},
		[]any{46, 0},
		[]any{0, "rt_wasm_mm_brk"},
		[]any{46, 0},
		[]any{0, "rt_wasm_ffi_extent"},
		[]any{46, 0},
		[]any{0, "rt_wasm_ffi_free_head"},
		[]any{46, 0},
		[]any{0, "rt_wasm_tail_argv"},
		[]any{49, 8192},
		[]any{0, "rt_wasm_msg_oob"},
		[]any{48, xaBeWasmMsgOob()},
		[]any{0, "rt_wasm_msg_stk"},
		[]any{48, xaBeWasmMsgStk()},
		[]any{0, "rt_wasm_msg_i64ovf"},
		[]any{48, xaBeWasmMsgI64ovf()},
		[]any{49, 1},
		[]any{50},
		[]any{0, "rt_wasm_image_end"},
	}
}

// Collect the label set defined by a normalized data IR list.
func xaBeWasmDataLbls(ins any, m any) any {
	if (ins == nil) {
		return m
	} else {
		return xaBeWasmDataLbls(
			alTail(ins),
			func() any { if (alHead(alHead(ins)) == 0) { return alPut(m, nth(1, alHead(ins)), true) }; return m }(),
		)
	}
}

// Register AIR callables, enabling native fixed multi-results only for user code.
func xaBeWasmRegAir(fns any, idx any, mc any, userP any) any {
	if (fns == nil) {
		return alCons(mc, idx)
	} else {
		f := alHead(fns)
		rets := xaAirFnRets(f)
		varP := xaAirVHasAttrP(xaAirFnAttrs(f), "var-results")
		rec := []any{
			idx,
			xaBeWasmPtypes(xaAirFnParams(f), nil),
			rets,
			varP,
			alAnd(
				userP,
				func() any {
					return alAnd(
						(!alTruthy(varP)),
						func() any {
							return alAnd(
								pairp(alTail(rets)),
								func() any {
									return alAnd(
										(xaListLen(rets) <= 8),
										func() any {
											return xaBeWasmNativeRetsP(xaAirFnBlocks(f), 0, xaListLen(rets))
										},
									)
								},
							)
						},
					)
				},
			),
		}
		return xaBeWasmRegAir(
			alTail(fns),
			alWrap((idx + 1)),
			alPut(mc, "fns", alPut(alGet(mc, "fns"), xaAirFnName(f), rec)),
			userP,
		)
	}
}

// AIR parameter type names of a parameter list.
func xaBeWasmPtypes(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmPtypes(alTail(ps), alCons(xaBeWasmTyname(xaAirVParamType(alHead(ps))), acc))
	}
}

// Register named callables with explicit records (name air-params air-rets) at consecutive indices.
func xaBeWasmRegNamed(specs any, idx any, mc any) any {
	if (specs == nil) {
		return alCons(mc, idx)
	} else {
		s := alHead(specs)
		return xaBeWasmRegNamed(
			alTail(specs),
			alWrap((idx + 1)),
			alPut(mc, "fns", alPut(alGet(mc, "fns"), nth(0, s), []any{idx, nth(1, s), nth(2, s), nil})),
		)
	}
}

// Label -> AIR name map from a fn-lbl-map (flbl and clbl both resolve to the function).
func xaBeWasmLblMap(flm any, ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		h := alGet(flm, alHead(ks))
		return xaBeWasmLblMap(
			flm,
			alTail(ks),
			func() any { if (h == nil) { return m }; return alPut(m, nth(0, h), alHead(ks)) }(),
		)
	}
}

// Add identity label entries for a runtime label map (routine name -> label).
func xaBeWasmRtLblMap(rlm any, ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		l := alGet(rlm, alHead(ks))
		return xaBeWasmRtLblMap(
			rlm,
			alTail(ks),
			func() any { if stringp(l) { return alPut(m, l, alHead(ks)) }; return m }(),
		)
	}
}

// Extern-c imports: (list import-entries imports-map) with entries (module field pvts rvts).
func xaBeWasmExtImports(exts any, idx any, ents any, m any) any {
	if (exts == nil) {
		return []any{reverse(ents), m, idx}
	} else {
		d := alHead(exts)
		sym := xaFfiExtCSym(d)
		pvts := xaBeWasmFfiPvts(xaFfiExtParams(d), nil)
		rt := xaFfiExtRet(d)
		rvt := func() any { if alEqual(alStr(rt), "void") { return nil }; return xaBeWasmFfiVt(rt) }()
		signed := (alEqual(alStr(rt), "i32") || alEqual(alStr(rt), "int"))
		if (!(alGet(m, sym) == nil)) {
			return xaBeWasmExtImports(alTail(exts), idx, ents, m)
		} else {
			return xaBeWasmExtImports(
				alTail(exts),
				alWrap((idx + 1)),
				alCons([]any{"env", sym, pvts, func() any { if (rvt == nil) { return nil }; return []any{rvt} }()}, ents),
				alPut(m, sym, []any{idx, pvts, rvt, signed}),
			)
		}
	}
}

// Intern a function type (params . results) returning (typeidx . mc).
func xaBeWasmTypeIdx(pv any, rv any, mc any) any {
	key := formatSexp(alCons(pv, rv))
	hit := alGet(alGet(mc, "types"), key)
	if (!(hit == nil)) {
		return alCons(hit, mc)
	} else {
		k := alGet(mc, "ntypes")
		return alCons(k, func() any {
			__th_1 := mc
			__th_2 := xaBeWasmMput("types", alPut(alGet(mc, "types"), key, k), __th_1)
			__th_3 := xaBeWasmMput("ntypes", alWrap((k + 1)), __th_2)
			return xaBeWasmMput("typelist", alCons([]any{pv, rv}, alGet(mc, "typelist")), __th_3)
		}())
	}
}

// Build an inverse map `new-idx -> debug-name` for all surviving functions in `remap`.
func xaBeWasmNameByNew(names any, i any, remap any, m any) any {
	if (names == nil) {
		return m
	} else if (alGet(remap, i) == nil) {
		return xaBeWasmNameByNew(alTail(names), alWrap((i + 1)), remap, m)
	} else {
		return xaBeWasmNameByNew(
			alTail(names),
			alWrap((i + 1)),
			remap,
			alPut(m, alGet(remap, i), xaBeWasmDebugName(alHead(names))),
		)
	}
}

// Collect debug names in consecutive new-index order `i .. n-1` from `nmap`.
func xaBeWasmNamesInOrder(i any, n any, nmap any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeWasmNamesInOrder(alWrap((i + 1)), n, nmap, alCons(alGet(nmap, i), acc))
	}
}

// Keep the names of the functions that survive xa-obj-wasm-pp-shake in their final (new) index order.
func xaBeWasmKeepNames(names any, i any, remap any, acc any) any {
	nmap := xaBeWasmNameByNew(names, i, remap, map[any]any{})
	return xaBeWasmNamesInOrder(0, alLen(nmap), nmap, nil)
}

// Name-section name of a function: closure-entry thunks (`__thunk_<f>`, one argument-unpacking trampoline per
// closure-callable function) stay unnamed, since the next stack frame already names their callee.
func xaBeWasmDebugName(nm any) any {
	if (stringp(nm) && (alLen(nm) > 8) && alEqual(alSub(nm, 0, 8), "__thunk_")) {
		return nil
	} else {
		return nm
	}
}

// Renumber function export entries (name kind index) through remap.
func xaBeWasmRemapExports(es any, remap any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else if (nth(1, alHead(es)) == 0) {
		return xaBeWasmRemapExports(
			alTail(es),
			remap,
			alCons([]any{nth(0, alHead(es)), 0, alGet(remap, nth(2, alHead(es)))}, acc),
		)
	} else {
		return xaBeWasmRemapExports(alTail(es), remap, alCons(alHead(es), acc))
	}
}

// Renumber a list of function indices through remap.
func xaBeWasmRemapIdxs(xs any, remap any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmRemapIdxs(alTail(xs), remap, alCons(alGet(remap, alHead(xs)), acc))
	}
}

// Function indices of the function exports (name kind index).
func xaBeWasmExportFidxs(es any, acc any) any {
	if (es == nil) {
		return acc
	} else if (nth(1, alHead(es)) == 0) {
		return xaBeWasmExportFidxs(alTail(es), alCons(nth(2, alHead(es)), acc))
	} else {
		return xaBeWasmExportFidxs(alTail(es), acc)
	}
}

// Build thunk records for every allocated closure slot (slot order 1..n).
func xaBeWasmThunkRecs(ord any, mc any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		nm := alHead(ord)
		locals := func() any { if alTruthy(xaBeWasmVariadicP(nm, mc)) { return xaBeWasmGenLocals() }; return nil }()
		return xaBeWasmThunkRecs(
			alTail(ord),
			mc,
			alCons([]any{
				alCat("__thunk_", nm),
				[]any{126, 127, 127},
				[]any{126},
				locals,
				xaBeWasmThunkBody(nm, mc),
			}, acc),
		)
	}
}

// Stub records from stub specs (dead stubs with unrooted deps use a placeholder; `xa-be-wasm-verify-live-stubs` fails closed if reachable).
func xaBeWasmStubRecs(specs any, mc any, acc any) any {
	if (specs == nil) {
		return reverse(acc)
	} else {
		s := alHead(specs)
		nm := nth(0, s)
		b := func() any { if (xaBeWasmStubMissingDep(nm, mc) == nil) { return xaBeWasmStubBody(nm, mc) }; return []any{nil, xaObjWasmUnreachable(nil)} }()
		return xaBeWasmStubRecs(
			alTail(specs),
			mc,
			alCons([]any{nm, nth(3, s), nth(4, s), nth(0, b), nth(1, b)}, acc),
		)
	}
}

// Export entries for generated helper and entry records.
func xaBeWasmExportsFor(names any, idx any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmExportsFor(alTail(names), alWrap((idx + 1)), alCons([]any{alHead(names), 0, idx}, acc))
	}
}

// Record names of a record list.
func xaBeWasmRecNames(recs any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmRecNames(alTail(recs), alCons(nth(0, alHead(recs)), acc))
	}
}

// Entry function choice (xa-cli-main, else main) among compiled user functions.
func xaBeWasmEntryName(mc any) any {
	if (!(xaBeWasmFnInfo("xa-cli-main", mc) == nil)) {
		return "xa-cli-main"
	} else if (!(xaBeWasmFnInfo("main", mc) == nil)) {
		return "main"
	} else {
		return nil
	}
}

// Specs (name air-params air-rets) of the generated functions in emission order.
func xaBeWasmGenSpecs(libP any, exps any) any {
	base := []any{[]any{"xa_init_program", nil, nil}, []any{"__wasm_rt_init", nil, nil}}
	especs := xaBeWasmExpSpecs(exps, nil)
	return xaAppendFast(
		base,
		func() any { if alTruthy(libP) { return especs }; return alCons([]any{"__wasm_main", nil, nil}, especs) }(),
	)
}

// Specs of export-c wrappers.
func xaBeWasmExpSpecs(exps any, acc any) any {
	if (exps == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmExpSpecs(
			alTail(exps),
			alCons([]any{alCat("__wasm_exp_", xaFfiExpCSym(alHead(exps))), nil, nil}, acc),
		)
	}
}

// Generate export-c wrapper records.
func xaBeWasmGenExports(exps any, mc any, acc any) any {
	if (exps == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmGenExports(alTail(exps), mc, alCons(xaBeWasmGenExport(alHead(exps), mc), acc))
	}
}

// Filter function names to those whose static closure or export-name label is referenced in `ref-lbls`.
func xaBeWasmUsedFnclos(names any, mod any, refLbls any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		clbl := xaCloLblOf(fid, fname, mod)
		elbl := xaObjSym("xen_", fid, mod)
		return xaBeWasmUsedFnclos(
			alTail(names),
			mod,
			refLbls,
			func() any { if ((!(alGet(refLbls, clbl) == nil)) || (!(alGet(refLbls, elbl) == nil))) { return alCons(fname, acc) }; return acc }(),
		)
	}
}

// Collect every data label referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
func xaBeWasmCollectDataRefs(ins any, m any) any {
	if (ins == nil) {
		return m
	} else {
		x := alHead(ins)
		return xaBeWasmCollectDataRefs(
			alTail(ins),
			func() any { if (pairp(x) && (alHead(x) == 47) && stringp(nth(1, x))) { return alPut(m, nth(1, x), true) }; return m }(),
		)
	}
}

// Filter interned string entries `(sid . sval)` to those whose `xstr_<sid>` label is in `ref-lbls`.
func xaBeWasmUsedStrs(strord any, mod any, refLbls any, acc any) any {
	if (strord == nil) {
		return reverse(acc)
	} else {
		ent := alHead(strord)
		lbl := xaObjSym("xstr_", alHead(ent), mod)
		return xaBeWasmUsedStrs(
			alTail(strord),
			mod,
			refLbls,
			func() any { if (!(alGet(refLbls, lbl) == nil)) { return alCons(ent, acc) }; return acc }(),
		)
	}
}

// Compute least-fixpoint reachability of static closures and interned strings from initial `ref` label set.
func xaBeWasmDataRefFix(mod any, funord any, strord any, ref any) any {
	usedClos := xaBeWasmUsedFnclos(funord, mod, ref, nil)
	usedStrs := xaBeWasmUsedStrs(strord, mod, ref, nil)
	ref1 := xaBeWasmCollectDataRefs(xaNormInsts(reverse(xaEmitDataFnclos(usedClos, mod, nil))), ref)
	ref2 := xaBeWasmCollectDataRefs(xaNormInsts(reverse(xaEmitDataStrs(usedStrs, mod, nil))), ref1)
	if (alLen(ref2) > alLen(ref)) {
		return xaBeWasmDataRefFix(mod, funord, strord, ref2)
	} else {
		return alCons(usedStrs, usedClos)
	}
}

// Assemble pooled wasm32 user data: keeps all `xa-export-names-for` entries as roots and computes a fixpoint over
// all emitted data tables (`d0..d7`, `raw-pooled`, `exports`, `prof`, `fnclos`, `strs`) for referenced strings/closures.
func xaBeWasmUserDataFor(mod any, refLbls any) any {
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
	rawPooled := xaAirPoolRawData(xaCmodXcmdata(mod))
	allExps := xaExportNamesFor(mod)
	tailRev := func() any {
		__th_1 := xaAsm(nil, label("xa_exports_table"))
		__th_2 := xaEmitDataExportsBody(allExps, mod, __th_1)
		__th_3 := xaEmitExportsTermOnto(__th_2)
		return xaEmitDataProfTable(mod, __th_3)
	}()
	strord := reverse(xaCmodXcmstrord(mod))
	funord := xaCmodXcmfunord(mod)
	picked := func() any {
		if (refLbls == nil) {
			return alCons(strord, funord)
		} else {
			__th_1 := refLbls
			__th_2 := xaBeWasmCollectDataRefs(xaNormInsts(reverse(d7)), __th_1)
			__th_3 := xaBeWasmCollectDataRefs(xaNormInsts(rawPooled), __th_2)
			__th_4 := xaBeWasmCollectDataRefs(xaNormInsts(reverse(tailRev)), __th_3)
			return xaBeWasmDataRefFix(mod, funord, strord, __th_4)
		}
	}()
	__th_1 := d7
	__th_2 := xaEmitDataStrs(alHead(picked), mod, __th_1)
	__th_3 := xaRevPrepend(rawPooled, __th_2)
	__th_4 := xaEmitDataFnclos(alTail(picked), mod, __th_3)
	__th_5 := xaRevPrepend(reverse(tailRev), __th_4)
	__th_6 := reverse(__th_5)
	return xaNormInsts(__th_6)
}

// Keep the public export table for label discovery; emission filters to referenced closures via xa-be-wasm-user-data-for.
func xaBeWasmUserData(cmod any) any {
	return xaBeWasmUserDataFor(cmod, nil)
}

// Runtime `.data` forms of a wasm32 module: the portable M4b runtime data plus the PAL-only globals (perm slab head,
// library lifecycle state) that relocatable builds keep out of the static zero-libc table.
func xaBeWasmRtData(bcloRefs any) any {
	return xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, nil), xaAirM4bRtDataPal())
}

// WASI preview1 function imports (module field params results) of a wasm32-wasi module, none for wasm32-web.
func xaBeWasmWasiImports(wasi any) any {
	if alTruthy(wasi) {
		return []any{
			[]any{"wasi_snapshot_preview1", "fd_write", []any{127, 127, 127, 127}, []any{127}},
			[]any{"wasi_snapshot_preview1", "fd_read", []any{127, 127, 127, 127}, []any{127}},
			[]any{"wasi_snapshot_preview1", "clock_time_get", []any{127, 126, 127}, []any{127}},
			[]any{"wasi_snapshot_preview1", "proc_exit", []any{127}, nil},
		}
	} else {
		return nil
	}
}

// Verify user AIR before emitting Wasm, honoring `shake-p` (nil for `--no-shake`) and `check-p` (`--verify-ir`).
// Lowering marks modules with validated extern-c imports privileged for FFI.
// !caps: (!fs-ro !exec !try)
func xaBeWasmCompileModOptsV(cmod any, lmod any, topFn any, fnLblMap any, dataMap any, libP any, libPfx any, exps any, exts any, tgtDesc any, nurseryBytes any, shakeP any, checkP any) any {
	ffiPrivP := alAnd(pairp(exts), func() any { return xaAirVHasAttrP(xaAirModAttrs(lmod), "privileged") })
	check := xaAirVerifyModOpts(lmod, ffiPrivP)
	_ = func() any { if alTruthy(alHead(check)) { return true }; return func() any { panic(xaAirDrvJoinErrs(nth(1, check), "")) }() }()
	td := tgtDesc
	wasi := xaTgtWasiP(td)
	hasFfi := ((!(exps == nil)) || (!(exts == nil)))
	lmod1 := func() any { if alTruthy(shakeP) { return xaBeWasmShakeUserLmod(lmod, cmod, topFn, fnLblMap, libP, exps) }; return lmod }()
	wlPr := xaBeWasmPrepLeafMod(lmod1, exps, td)
	lmod2 := xaBeWasmSpecF64Mod(xaBeWasmSpecPrintMod(alHead(wlPr), dataMap), cmod, td)
	bcloTbl := xaAirRtBcloTable()
	bcloRefs0 := xaAirRtCollectBcloRefs(lmod2, cmod)
	bcloFlbls0 := xaBeA64CollectBcloFlbls(bcloRefs0, bcloTbl, nil)
	bcloFlbls1 := func() any { if alTruthy(xaBeWasmExpsHasTyP(exps, "c-bytes")) { return alCons("rt_ffi_cbytes_to_val", bcloFlbls0) }; return bcloFlbls0 }()
	bcloFlbls := func() any { if alTruthy(xaBeWasmExpsHasTyP(exps, "c-mut-bytes")) { return alCons("rt_ffi_cmutbytes_to_val", bcloFlbls1) }; return bcloFlbls1 }()
	caps0 := xaBeWasmAnalyzeCaps(lmod2, dataMap, exps, exts, bcloFlbls)
	rtChk := xaBeWasmBuildRtChecked(td, lmod2, cmod, dataMap, bcloFlbls, bcloRefs0, exps, exts, caps0, libP)
	rtBuilt := alHead(rtChk)
	mcuOk := alTail(rtChk)
	rfns := nth(0, rtBuilt)
	ownFns := nth(1, rtBuilt)
	rtDm := nth(2, rtBuilt)
	rtLblMap := nth(3, rtBuilt)
	rtModData := nth(4, rtBuilt)
	caps := nth(5, rtBuilt)
	bcloRefs1 := nth(6, rtBuilt)
	cmod1 := func() any { if (rtModData == nil) { return cmod }; return xaAirPreinternDataLoop(rtModData, cmod) }()
	ufns := xaAirModFuncs(lmod2)
	wasiImps := xaBeWasmWasiImports(wasi)
	nwi := xaListLen(wasiImps)
	ei := xaBeWasmExtImports(exts, nwi, nil, map[any]any{})
	imports := xaAppendFast(wasiImps, nth(0, ei))
	nimp := nth(2, ei)
	mc0 := func() any {
		__th_1 := map[any]any{}
		__th_2 := xaBeWasmMput("cmod", cmod1, __th_1)
		__th_3 := xaBeWasmMput("fns", map[any]any{}, __th_2)
		__th_4 := xaBeWasmMput("thunks", map[any]any{}, __th_3)
		__th_5 := xaBeWasmMput("thunk-ord", nil, __th_4)
		__th_6 := xaBeWasmMput("nthunk", 0, __th_5)
		__th_7 := xaBeWasmMput("raw-lbls", map[any]any{}, __th_6)
		__th_8 := xaBeWasmMput("f64-lbls", map[any]any{}, __th_7)
		__th_9 := xaBeWasmMput("caps", caps, __th_8)
		__th_10 := xaBeWasmMput("wasi", wasi, __th_9)
		__th_11 := xaBeWasmMput("lib-p", libP, __th_10)
		__th_12 := xaBeWasmMput("imports", nth(1, ei), __th_11)
		__th_13 := xaBeWasmMput(
			"types",
			alPut(alPut(map[any]any{}, formatSexp(alCons([]any{126, 127, 127}, []any{126})), 0), formatSexp(alCons(nil, nil)), 1),
			__th_12,
		)
		__th_14 := xaBeWasmMput("ntypes", 2, __th_13)
		__th_15 := xaBeWasmMput(
			"typelist",
			[]any{[]any{nil, nil}, []any{[]any{126, 127, 127}, []any{126}}},
			__th_14,
		)
		__th_16 := xaBeWasmMput("flm-any", fnLblMap, __th_15)
		__th_17 := xaBeWasmMput("wo", nth(8, td), __th_16)
		__th_18 := xaBeWasmMput("mcu-nogc", mcuOk, __th_17)
		__th_19 := xaBeWasmMput("wleaf-map", alTail(wlPr), __th_18)
		__th_20 := xaBeWasmMput("par-workers", xaBeWasmReadParWorkers(), __th_19)
		return xaBeWasmMput(
			"nursery",
			func() any { if numberp(nurseryBytes) { return nurseryBytes }; return 4194304 }(),
			__th_20,
		)
	}()
	mc0b := func() any {
		if alTruthy(wasi) {
			return alHead(xaBeWasmRegNamed(
				[]any{
					[]any{"wasi_fd_write", nil, nil},
					[]any{"wasi_fd_read", nil, nil},
					[]any{"wasi_clock_time_get", nil, nil},
					[]any{"wasi_proc_exit", nil, nil},
				},
				0,
				mc0,
			))
		} else {
			return mc0
		}
	}()
	allAirFns := xaAppendFast(ufns, xaAppendFast(rfns, ownFns))
	nogc0 := xaBeWasmNogcSet(allAirFns)
	mc0c := alPut(alPut(alPut(alPut(mc0b, "nogc", nogc0), "nogrow", xaBeWasmNogrowSet(allAirFns)), "nat-leaf", xaBeWasmNatLeafSet(allAirFns, nogc0)), "mvn-obs", xaBeWasmMvnObsSet(allAirFns, bcloFlbls, cmod1, fnLblMap, rtLblMap))
	stubSpecs := xaBeWasmStubSpecs()
	r0 := xaBeWasmRegNamed(stubSpecs, nimp, mc0c)
	r1 := xaBeWasmRegAir(ufns, alTail(r0), alHead(r0), true)
	r2 := xaBeWasmRegAir(rfns, alTail(r1), alHead(r1), nil)
	r3 := xaBeWasmRegAir(ownFns, alTail(r2), alHead(r2), nil)
	gspecs := xaBeWasmGenSpecs(libP, exps)
	r5 := xaBeWasmRegNamed(gspecs, alTail(r3), alHead(r3))
	helpersN := 14
	genBase := alTail(r3)
	thunkBase := alWrap((alTail(r5) + helpersN))
	lbl2 := xaBeWasmRtLblMap(
		rtLblMap,
		mapKeys(rtLblMap),
		xaBeWasmLblMap(
			fnLblMap,
			mapKeys(fnLblMap),
			alPut(map[any]any{}, "xa_init_program", "xa_init_program"),
		),
	)
	rtdata0 := xaNormInsts(xaBeWasmRtData(bcloRefs1))
	dlbls := xaBeWasmDataLbls(
		xaBeWasmUserData(cmod1),
		xaBeWasmDataLbls(rtdata0, xaBeWasmDataLbls(xaBeWasmOwnData(), map[any]any{})),
	)
	dlbls2 := func() any {
		__th_1 := dlbls
		__th_2 := xaBeWasmMput("rt_wasm_scratch_cells", true, __th_1)
		__th_3 := xaBeWasmMput("rt_wasm_mmap_base", true, __th_2)
		__th_4 := xaBeWasmMput("rt_wasm_ffi_base", true, __th_3)
		return xaBeWasmMput("rt_wasm_ffi_limit", true, __th_4)
	}()
	mc1 := func() any {
		__th_1 := alHead(r5)
		__th_2 := xaBeWasmMput("noframe-nat", xaBeWasmNoframeNatSet(allAirFns, nogc0, alHead(r5)), __th_1)
		__th_3 := xaBeWasmMput("lbl2name", lbl2, __th_2)
		return xaBeWasmMput("data-lbls", dlbls2, __th_3)
	}()
	cu := xaBeWasmCompileFnsPar(ufns, dataMap, fnLblMap, nil, mc1)
	cr := xaBeWasmCompileFnsPar(rfns, rtDm, rtLblMap, true, alTail(cu))
	co := xaBeWasmCompileFnsPar(ownFns, rtDm, rtLblMap, true, alTail(cr))
	mc2 := alTail(co)
	stubs := xaBeWasmStubRecs(stubSpecs, mc2, nil)
	gi := xaBeWasmGenInitProgramDiet(
		topFn,
		xaAppendFast(alHead(cu), xaAppendFast(alHead(cr), alHead(co))),
		mc2,
	)
	mc3 := alTail(gi)
	rti := xaBeWasmGenRtInit(mc3)
	expRecs := xaBeWasmGenExports(
		exps,
		xaBeWasmMput("wleaf-recs", xaBeWasmIndexWleafRecs(alHead(cu), map[any]any{}), mc3),
		nil,
	)
	gens := func() any { if alTruthy(libP) { return expRecs }; return alCons(xaBeWasmGenMain(xaBeWasmEntryName(mc3), mc3), expRecs) }()
	helpers := xaBeWasmGenHelpers(mc3, libPfx)
	_hn := func() any { if (xaListLen(helpers) == helpersN) { return true }; return func() any { panic(alCat("xa-be-wasm: ", alCat(alStr(xaListLen(helpers)), " host helper exports, but helpers-n reserves ", alStr(helpersN)))) }() }()
	preRecs := xaAppendFast(
		stubs,
		xaAppendFast(
			reverse(alHead(cu)),
			xaAppendFast(
				reverse(alHead(cr)),
				xaAppendFast(
					reverse(alHead(co)),
					xaAppendFast([]any{alHead(gi), rti}, xaAppendFast(gens, helpers)),
				),
			),
		),
	)
	genNames := xaBeWasmRecNames(xaAppendFast(gens, helpers), nil)
	exports0 := alCons([]any{"memory", 2, 0}, xaBeWasmExportsFor(genNames, alWrap((genBase + 2)), nil))
	expFidxs := xaBeWasmExportFidxs(exports0, nil)
	rootFidxs := func() any { if alTruthy(shakeP) { return expFidxs }; return xaAppendFast(expFidxs, xaBeWasmIotaFrom(alTail(r0), alWrap((alTail(r1) - alTail(r0))), nil)) }()
	dl := xaBeWasmLayoutDataShaken(preRecs, nimp, rootFidxs, bcloRefs1, mc3)
	segs := nth(0, dl)
	amap := nth(1, dl)
	ffiBase := nth(2, dl)
	ffiLimit := nth(3, dl)
	mmapBase := nth(4, dl)
	mc4 := nth(5, dl)
	liveSeen := nth(6, dl)
	_vstubs := xaBeWasmVerifyLiveStubs(stubSpecs, liveSeen, mc4)
	thunks := xaBeWasmThunkRecs(alGet(mc4, "thunk-ord"), mc4, nil)
	allRecs := xaAppendFast(preRecs, thunks)
	fin := xaBeWasmFinishFuncsLivePar(allRecs, nimp, thunkBase, liveSeen, amap, mc4)
	mc5 := nth(1, fin)
	impR := xaBeWasmImportTypes(imports, mc5, nil)
	mc6 := alTail(impR)
	imagePages := alDiv(mmapBase, 65536)
	mplan := xaBeWasmMemPlan(imagePages, wasi, imports, mc6)
	initPages := nth(0, mplan)
	maxPages := nth(1, mplan)
	impMem := nth(2, mplan)
	nthunk := alGet(mc6, "nthunk")
	tslots := xaBeWasmIotaFrom(thunkBase, nthunk, nil)
	dbg := xaBeWasmO(mc6, "dbg")
	shkRoots := xaAppendFast(tslots, rootFidxs)
	allNms := xaAppendFast(xaBeWasmImportNames(imports, nil), nth(2, fin))
	shk := func() any {
		if ((!(dbg == nil)) && alTruthy(xaBeWasmO(mc6, "compact"))) {
			return xaBeWasmShakeCompactDbg(nth(0, fin), nimp, shkRoots, allNms)
		} else if (!(dbg == nil)) {
			return xaObjWasmPpShakeDbg(nth(0, fin), nimp, shkRoots)
		} else if alTruthy(xaBeWasmO(mc6, "compact")) {
			return xaBeWasmShakeCompact(nth(0, fin), nimp, shkRoots, allNms)
		} else {
			return xaObjWasmPpShake(nth(0, fin), nimp, shkRoots)
		}
	}()
	shkFns := alHead(shk)
	remap := func() any { if (dbg == nil) { return alTail(shk) }; return nth(1, shk) }()
	dbgRows := func() any { if (dbg == nil) { return nil }; return nth(2, shk) }()
	dbgLmaps := func() any { if (dbg == nil) { return nil }; return nth(3, shk) }()
	exports := xaBeWasmRemapExports(exports0, remap, nil)
	types := xaObjWasmPpTypes(reverse(alGet(mc6, "typelist")), alHead(impR), shkFns)
	spec := []any{
		alCons(alSym("types"), nth(0, types)),
		alCons(alSym("imports"), nth(1, types)),
		alCons(alSym("funcs"), nth(2, types)),
		alCons(alSym("table"), []any{alWrap((nthunk + 1)), alWrap((nthunk + 1))}),
		alCons(alSym("memory"), func() any { if alTruthy(impMem) { return nil }; return []any{initPages, maxPages} }()),
		alCons(alSym("mem-import"), func() any { if alTruthy(impMem) { return []any{"env", "memory", initPages, maxPages} }; return nil }()),
		alCons(alSym("tags"), func() any { if alTruthy(xaBeWasmO(mc6, "no-eh")) { return nil }; return []any{xaBeWasmVoidType(), xaBeWasmVoidType()} }()),
		alCons(alSym("globals"), xaBeWasmGlobals(((initPages * 65536) - 4096), ffiBase, ffiLimit, mc6)),
		alCons(alSym("exports"), exports),
		alCons(alSym("start"), nil),
		alCons(alSym("elems"), func() any { if (nthunk == 0) { return nil }; return []any{[]any{1, xaBeWasmRemapIdxs(tslots, remap, nil)}} }()),
		alCons(alSym("datas"), segs),
		alCons(alSym("names"), func() any { if alTruthy(xaBeWasmO(mc6, "strip")) { return nil }; return xaBeWasmKeepNames(allNms, 0, remap, nil) }()),
		alCons(alSym("customs"), xaObjWasmDwarfCustoms(
			nth(2, types),
			allNms,
			dbgRows,
			dbgLmaps,
			nimp,
			alTail(r0),
			alTail(r1),
			remap,
			dbg,
			cmod,
			alGet(mc6, "dbg-vmaps"),
		)),
	}
	outBytes := xaObjWasmEmit(spec)
	if alTruthy(checkP) {
		xaBeWasmVerifyIrMod(ufns, outBytes, mc6)
	}
	return outBytes
}

// Compatibility wrapper over `xa-be-wasm-compile-mod-opts-v` with `check-p = nil`.
// !caps: (!fs-ro !exec !try)
func xaBeWasmCompileModOpts(cmod any, lmod any, topFn any, fnLblMap any, dataMap any, libP any, libPfx any, exps any, exts any, tgtDesc any, nurseryBytes any, shakeP any) any {
	return xaBeWasmCompileModOptsV(
		cmod,
		lmod,
		topFn,
		fnLblMap,
		dataMap,
		libP,
		libPfx,
		exps,
		exts,
		tgtDesc,
		nurseryBytes,
		shakeP,
		nil,
	)
}

// Default-shaking wrapper over `xa-be-wasm-compile-mod-opts` for existing callers.
// !caps: (!fs-ro !exec !try)
func xaBeWasmCompileMod(cmod any, lmod any, topFn any, fnLblMap any, dataMap any, libP any, libPfx any, exps any, exts any, tgtDesc any, nurseryBytes any) any {
	return xaBeWasmCompileModOpts(
		cmod,
		lmod,
		topFn,
		fnLblMap,
		dataMap,
		libP,
		libPfx,
		exps,
		exts,
		tgtDesc,
		nurseryBytes,
		true,
	)
}

// Encoder import entries with interned type indices.
func xaBeWasmImportTypes(imps any, mc any, acc any) any {
	if (imps == nil) {
		return alCons(reverse(acc), mc)
	} else {
		i := alHead(imps)
		tr := xaBeWasmTypeIdx(nth(2, i), nth(3, i), mc)
		return xaBeWasmImportTypes(
			alTail(imps),
			alTail(tr),
			alCons([]any{nth(0, i), nth(1, i), alHead(tr)}, acc),
		)
	}
}

// Debug names for imported functions.
func xaBeWasmImportNames(imps any, acc any) any {
	if (imps == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmImportNames(alTail(imps), alCons(alCat("import:", nth(1, alHead(imps))), acc))
	}
}

// List base, base+1, ..., base+n-1.
func xaBeWasmIotaFrom(base any, n any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else {
		return xaBeWasmIotaFrom(alWrap((base + 1)), alWrap((n - 1)), alCons(base, acc))
	}
}

// AIR fixture for linear fallthrough, two arms to one block with different arguments, and compact loop dispatch.
func xaBeWasmCfgFixture() any {
	return []any{
		alSym("air-module"),
		alSym("wasmcfg"),
		[]any{
			alSym("func"),
			alSym("forward"),
			[]any{
				[]any{alSym("flag"), alSym("b1")},
				[]any{alSym("x"), alSym("i64")},
				[]any{alSym("y"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{
					[]any{alSym("flag"), alSym("b1")},
					[]any{alSym("x"), alSym("i64")},
					[]any{alSym("y"), alSym("i64")},
				},
				[]any{
					alSym("br"),
					alSym("flag"),
					[]any{alSym("join"), alSym("x"), alSym("y")},
					[]any{alSym("join"), alSym("y"), alSym("x")},
				},
			},
			[]any{
				alSym("block"),
				alSym("join"),
				[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
				[]any{alSym("jump"), []any{alSym("exit"), alSym("a"), alSym("b")}},
			},
			[]any{
				alSym("block"),
				alSym("exit"),
				[]any{[]any{alSym("c"), alSym("i64")}, []any{alSym("d"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("c"), alSym("d")},
				},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("func"),
			alSym("dispatch"),
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), []any{alSym("effects"), alSym("div")}, []any{alSym("caps")}},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("n"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("negative"), alSym("b1")},
					[]any{alSym("l.lt"), alSym("n"), []any{alSym("i"), 0}},
				},
				[]any{
					alSym("br"),
					alSym("negative"),
					[]any{alSym("special"), alSym("n")},
					[]any{alSym("prefix"), alSym("n")},
				},
			},
			[]any{
				alSym("block"),
				alSym("prefix"),
				[]any{[]any{alSym("normal"), alSym("i64")}},
				[]any{
					alSym("jump"),
					[]any{alSym("head"), alSym("normal"), []any{alSym("i"), 7}, []any{alSym("i"), 3}},
				},
			},
			[]any{
				alSym("block"),
				alSym("special"),
				[]any{[]any{alSym("neg"), alSym("i64")}},
				[]any{
					alSym("jump"),
					[]any{alSym("head"), alSym("neg"), []any{alSym("i"), 9}, []any{alSym("i"), 3}},
				},
			},
			[]any{
				alSym("block"),
				alSym("head"),
				[]any{
					[]any{alSym("left"), alSym("i64")},
					[]any{alSym("x"), alSym("i64")},
					[]any{alSym("y"), alSym("i64")},
				},
				[]any{
					alSym("="),
					[]any{alSym("ready"), alSym("b1")},
					[]any{alSym("l.le"), alSym("left"), []any{alSym("i"), 0}},
				},
				[]any{
					alSym("br"),
					alSym("ready"),
					[]any{alSym("exit"), alSym("x"), alSym("y")},
					[]any{alSym("dec"), alSym("left"), alSym("x"), alSym("y")},
				},
			},
			[]any{
				alSym("block"),
				alSym("dec"),
				[]any{
					[]any{alSym("remain"), alSym("i64")},
					[]any{alSym("a"), alSym("i64")},
					[]any{alSym("b"), alSym("i64")},
				},
				[]any{
					alSym("switch"),
					alSym("remain"),
					[]any{[]any{alSym("i"), 1}, []any{alSym("one"), alSym("a"), alSym("b")}},
					[]any{alSym("default"), []any{alSym("again"), alSym("remain"), alSym("a"), alSym("b")}},
				},
			},
			[]any{
				alSym("block"),
				alSym("one"),
				[]any{[]any{alSym("u"), alSym("i64")}, []any{alSym("v"), alSym("i64")}},
				[]any{alSym("jump"), []any{alSym("exit"), alSym("u"), alSym("v")}},
			},
			[]any{
				alSym("block"),
				alSym("again"),
				[]any{
					[]any{alSym("k"), alSym("i64")},
					[]any{alSym("p"), alSym("i64")},
					[]any{alSym("q"), alSym("i64")},
				},
				[]any{
					alSym("="),
					[]any{alSym("less"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("k"), []any{alSym("i"), 1}},
				},
				[]any{alSym("jump"), []any{alSym("head"), alSym("less"), alSym("q"), alSym("p")}},
			},
			[]any{
				alSym("block"),
				alSym("exit"),
				[]any{[]any{alSym("c"), alSym("i64")}, []any{alSym("d"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("r"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("c"), alSym("d")},
				},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("func"),
			alSym("entry_loop"),
			[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("s"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), []any{alSym("effects"), alSym("div")}, []any{alSym("caps")}},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("s"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("ready"), alSym("b1")},
					[]any{alSym("l.le"), alSym("n"), []any{alSym("i"), 0}},
				},
				[]any{
					alSym("br"),
					alSym("ready"),
					[]any{alSym("exit"), alSym("s")},
					[]any{alSym("step"), alSym("n"), alSym("s")},
				},
			},
			[]any{
				alSym("block"),
				alSym("step"),
				[]any{[]any{alSym("k"), alSym("i64")}, []any{alSym("a"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("less"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("k"), []any{alSym("i"), 1}},
				},
				[]any{
					alSym("="),
					[]any{alSym("sum"), alSym("i64")},
					[]any{alSym("l.add"), alSym("a"), alSym("k")},
				},
				[]any{alSym("jump"), []any{alSym("entry"), alSym("less"), alSym("sum")}},
			},
			[]any{
				alSym("block"),
				alSym("exit"),
				[]any{[]any{alSym("r"), alSym("i64")}},
				[]any{alSym("ret"), alSym("r")},
			},
		},
	}
}

// Lower a verified nonallocating fixture and check how many structured labels and dispatch cases it needs.
func xaBeWasmOptFixtureFn(fn any, typeI any, expectLabels any, expectDispatch any) any {
	mc := alPut(map[any]any{}, "nogc", map[any]any{})
	fx_2 := xaBeWasmMkFx(fn, nil, nil, nil, mc)
	r := xaBeWasmEmitBody(fn, fx_2, mc)
	pv := xaBeWasmParamVts(xaAirFnParams(fn), nil)
	pp := xaObjWasmPpBody(
		reverse(alHead(r)),
		xaListLen(pv),
		reverse(alGet(fx_2, "ltypes")),
		[]any{126},
		0,
	)
	if (alEq(alGet(fx_2, "nlabels"), expectLabels) &&
		alEqual(alGet(fx_2, "dispatch-depths"), expectDispatch)) {
		return []any{typeI, nth(2, pp), xaObjWasmPpFix(nth(0, pp), map[any]any{}, nth(3, pp), nil)}
	} else {
		panic(alCat("wasm cfg fixture: incorrect label plan for ", xaAirFnName(fn)))
	}
}

// Check zero runs below and at the split threshold, plus direct execution of structured edges in the engine.
func xaBeWasmOptFixtureBytes() any {
	parsed := xaAirParseMod(xaBeWasmCfgFixture())
	m := func() any { if alTruthy(xaAirErrP(parsed)) { return func() any { panic(alTail(parsed)) }() }; return alTail(parsed) }()
	check := xaAirVerifyModOpts(m, true)
	fs := func() any { if alTruthy(alHead(check)) { return xaAirModFuncs(m) }; return func() any { panic(xaAirDrvJoinErrs(nth(1, check), "")) }() }()
	short := alCons(5, xaBeWasmRepeat(0, 15, []any{9}))
	data := []any{0, 0}
	long := xaAppendFast(short, xaBeWasmRepeat(0, 16, []any{7}))
	bs := xaAppendFast(data, xaAppendFast(long, []any{0, 0, 0}))
	segments := xaBeWasmSegments(bs, 4096)
	limited := xaBeWasmSegmentsLoop(bs, 4096, nil, 0, 0, 1, nil)
	if (!(alEqual(segments, []any{[]any{4098, short}, []any{4131, []any{7}}}) &&
		alEqual(limited, []any{[]any{4098, long}}))) {
		panic("wasm zero-run fixture: unexpected segment offsets, bytes or count")
	} else {
		return xaObjWasmEmit(
			[]any{
				alCons(alSym("types"), []any{
					[]any{[]any{127, 126, 126}, []any{126}},
					[]any{[]any{126}, []any{126}},
					[]any{[]any{126, 126}, []any{126}},
				}),
				alCons(alSym("funcs"), []any{
					xaBeWasmOptFixtureFn(nth(0, fs), 0, 0, nil),
					xaBeWasmOptFixtureFn(nth(1, fs), 1, 5, nil),
					xaBeWasmOptFixtureFn(nth(2, fs), 2, 1, nil),
				}),
				alCons(alSym("memory"), []any{1, 1}),
				alCons(alSym("datas"), segments),
				alCons(alSym("globals"), xaBeWasmGlobals(61440, 0, 0, map[any]any{})),
				alCons(alSym("exports"), []any{
					[]any{"forward", 0, 0},
					[]any{"dispatch", 0, 1},
					[]any{"entry_loop", 0, 2},
					[]any{"memory", 2, 0},
				}),
			},
		)
	}
}

// Write the optimizer fixture from the test driver, which validates and runs it in a Wasm engine.
// !caps: (!io !fs)
func xaBeWasmOptSelftestCli() any {
	av := xaObjCliAfterDd(sysArgv())
	xaObjWriteFile(alHead(av), xaBeWasmOptFixtureBytes())
	return 0
}

// The six 128-bit lane shapes of the SIMD128 fixture, in slot-group order.
func xaBeWasmSimdFxTys() any {
	return []any{
		[]any{alSym("vec"), alSym("i8"), 16},
		[]any{alSym("vec"), alSym("i16"), 8},
		[]any{alSym("vec"), alSym("i32"), 4},
		[]any{alSym("vec"), alSym("i64"), 2},
		[]any{alSym("vec"), alSym("f32"), 4},
		[]any{alSym("vec"), alSym("f64"), 2},
	}
}

// Fixture SSA name `<pfx><t>_<k>` for type group t and item k.
func xaBeWasmSimdFxNm(pfx any, t any, k any) any {
	return alSym(alCat(pfx, alCat(alStr(t), alCat("_", alStr(k)))))
}

// Store a scalar fixture result r of element type ety in slot (integers sign-extended to i64 first).
func xaBeWasmSimdFxSstore(r any, ety any, t any, k any, slot any, acc any) any {
	if (alEqual(ety, "f32") || alEqual(ety, "f64")) {
		return alCons([]any{
			alSym("l.store"),
			[]any{alSym("type"), alSym(ety)},
			alSym("po"),
			[]any{alSym("i"), alWrap((16 * slot))},
			r,
		}, acc)
	} else {
		x := xaBeWasmSimdFxNm("x", t, k)
		__th_1 := acc
		__th_2 := alCons([]any{
			alSym("="),
			[]any{x, alSym("i64")},
			[]any{alSym("l.sext"), []any{alSym("type"), alSym("i64")}, r},
		}, __th_1)
		return alCons([]any{
			alSym("l.store"),
			[]any{alSym("type"), alSym("i64")},
			alSym("po"),
			[]any{alSym("i"), alWrap((16 * slot))},
			x,
		}, __th_2)
	}
}

// Binary ops of one lane shape (slots 16t .. 16t+9), then fma (16t+10, integer lanes or host-fma float lanes).
func xaBeWasmSimdFxBins(t any, vty any, ops any, k any, acc any) any {
	if (ops == nil) {
		f := xaBeWasmSimdFxNm("r", t, k)
		a := xaBeWasmSimdFxNm("a", t, 0)
		__th_1 := acc
		__th_2 := alCons([]any{
			alSym("="),
			[]any{f, vty},
			[]any{alSym("v.fma"), a, xaBeWasmSimdFxNm("a", t, 1), xaBeWasmSimdFxNm("a", t, 2)},
		}, __th_1)
		return alCons([]any{
			alSym("v.store"),
			[]any{alSym("type"), vty},
			alSym("po"),
			[]any{alSym("i"), alWrap((16 * alWrap((alWrap((16 * t)) + k))))},
			f,
		}, __th_2)
	} else {
		r := xaBeWasmSimdFxNm("r", t, k)
		return xaBeWasmSimdFxBins(
			t,
			vty,
			alTail(ops),
			alWrap((k + 1)),
			func() any {
				__th_1 := acc
				__th_2 := alCons([]any{
					alSym("="),
					[]any{r, vty},
					[]any{alHead(ops), xaBeWasmSimdFxNm("a", t, 0), xaBeWasmSimdFxNm("a", t, 1)},
				}, __th_1)
				return alCons([]any{
					alSym("v.store"),
					[]any{alSym("type"), vty},
					alSym("po"),
					[]any{alSym("i"), alWrap((16 * alWrap((alWrap((16 * t)) + k))))},
					r,
				}, __th_2)
			}(),
		)
	}
}

// Lane-shape group t: loads, binary ops and fma, movemask (16t+11), reduce add/min/max (16t+12..14) and the last
// lane's extract (16t+15).
func xaBeWasmSimdFxGroup(t any, vty any, acc any) any {
	ety := alStr(nth(1, vty))
	ty := []any{alSym("type"), vty}
	a := xaBeWasmSimdFxNm("a", t, 0)
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("="), []any{a, vty}, []any{alSym("v.load"), ty, alSym("pa"), []any{alSym("i"), 0}}}, __th_1)
		__th_3 := alCons([]any{
			alSym("="),
			[]any{xaBeWasmSimdFxNm("a", t, 1), vty},
			[]any{alSym("v.load"), ty, alSym("pa"), []any{alSym("i"), 16}},
		}, __th_2)
		return alCons([]any{
			alSym("="),
			[]any{xaBeWasmSimdFxNm("a", t, 2), vty},
			[]any{alSym("v.load"), ty, alSym("pa"), []any{alSym("i"), 32}},
		}, __th_3)
	}()
	a1 := xaBeWasmSimdFxBins(
		t,
		vty,
		[]any{
			alSym("v.add"),
			alSym("v.sub"),
			alSym("v.mul"),
			alSym("v.min"),
			alSym("v.max"),
			alSym("v.cmpeq"),
			alSym("v.cmpgt"),
			alSym("v.and"),
			alSym("v.or"),
			alSym("v.xor"),
		},
		0,
		a0,
	)
	m := xaBeWasmSimdFxNm("m", t, 0)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("="), []any{m, alSym("i64")}, []any{alSym("v.movemask"), ty, a}}, __th_1)
		return alCons([]any{
			alSym("l.store"),
			[]any{alSym("type"), alSym("i64")},
			alSym("po"),
			[]any{alSym("i"), alWrap((16 * alWrap((alWrap((16 * t)) + 11))))},
			m,
		}, __th_2)
	}()
	a3 := xaBeWasmSimdFxReds(t, vty, a, []any{alSym("add"), alSym("min"), alSym("max")}, 12, a2)
	e := xaBeWasmSimdFxNm("e", t, 0)
	a4 := alCons([]any{
		alSym("="),
		[]any{e, nth(1, vty)},
		[]any{
			alSym("v.extract"),
			[]any{alSym("type"), nth(1, vty)},
			a,
			[]any{alSym("i"), alWrap((nth(2, vty) - 1))},
		},
	}, a3)
	return xaBeWasmSimdFxSstore(e, ety, t, 99, alWrap((alWrap((16 * t)) + 15)), a4)
}

// v.reduce of vector a with each reduction in rops, results in consecutive slots from 16t + k.
func xaBeWasmSimdFxReds(t any, vty any, a any, rops any, k any, acc any) any {
	if (rops == nil) {
		return acc
	} else {
		r := xaBeWasmSimdFxNm("q", t, k)
		return xaBeWasmSimdFxReds(
			t,
			vty,
			a,
			alTail(rops),
			alWrap((k + 1)),
			xaBeWasmSimdFxSstore(
				r,
				alStr(nth(1, vty)),
				t,
				k,
				func() any { if (k < 20) { return alWrap((alWrap((16 * t)) + k)) }; return alWrap((96 + k)) }(),
				alCons([]any{
					alSym("="),
					[]any{r, nth(1, vty)},
					[]any{alSym("v.reduce"), []any{alSym("sym"), alHead(rops)}, []any{alSym("type"), vty}, a},
				}, acc),
			),
		)
	}
}

// Slots 96..: broadcast of a loaded scalar (96+t) and of an immediate (102+t), the two widenings (110, 111) and
// integer reduce mul/and/or/xor plus float reduce mul (k 20.. maps to slot 96 + k).
func xaBeWasmSimdFxMisc(tys any, t any, acc any) any {
	if (tys == nil) {
		__th_1 := acc
		__th_2 := xaBeWasmSimdFxWiden(2, 3, 110, __th_1)
		return xaBeWasmSimdFxWiden(4, 5, 111, __th_2)
	} else {
		vty := alHead(tys)
		ety := nth(1, vty)
		fl := (alEq(ety, alSym("f32")) || alEq(ety, alSym("f64")))
		s := xaBeWasmSimdFxNm("s", t, 0)
		b := xaBeWasmSimdFxNm("b", t, 0)
		c := xaBeWasmSimdFxNm("b", t, 1)
		sty := func() any { if alTruthy(fl) { return ety }; return alSym("i64") }()
		__th_1 := func() any {
			__th_1 := acc
			__th_2 := alCons([]any{
				alSym("="),
				[]any{s, sty},
				[]any{alSym("l.load"), []any{alSym("type"), sty}, alSym("pa"), []any{alSym("i"), 0}},
			}, __th_1)
			__th_3 := alCons([]any{alSym("="), []any{b, vty}, []any{alSym("v.broadcast"), []any{alSym("type"), vty}, s}}, __th_2)
			__th_4 := alCons([]any{
				alSym("v.store"),
				[]any{alSym("type"), vty},
				alSym("po"),
				[]any{alSym("i"), alWrap((16 * alWrap((96 + t))))},
				b,
			}, __th_3)
			__th_5 := alCons([]any{
				alSym("="),
				[]any{c, vty},
				[]any{
					alSym("v.broadcast"),
					[]any{alSym("type"), vty},
					func() any { if alTruthy(fl) { return []any{alSym("f"), 3} }; return []any{alSym("i"), -5} }(),
				},
			}, __th_4)
			return alCons([]any{
				alSym("v.store"),
				[]any{alSym("type"), vty},
				alSym("po"),
				[]any{alSym("i"), alWrap((16 * alWrap((102 + t))))},
				c,
			}, __th_5)
		}()
		__th_2 := xaBeWasmSimdFxReds(
			t,
			vty,
			xaBeWasmSimdFxNm("a", t, 0),
			func() any { if alTruthy(fl) { return []any{alSym("mul")} }; return []any{alSym("mul"), alSym("and"), alSym("or"), alSym("xor")} }(),
			alWrap((20 + alWrap((4 * t)))),
			__th_1,
		)
		return xaBeWasmSimdFxMisc(alTail(tys), alWrap((t + 1)), __th_2)
	}
}

// v.widen of group ts's vector a into group td's lane shape, stored in slot.
func xaBeWasmSimdFxWiden(ts any, td any, slot any, acc any) any {
	w := xaBeWasmSimdFxNm("w", ts, 0)
	vty := nth(td, xaBeWasmSimdFxTys())
	__th_1 := acc
	__th_2 := alCons([]any{
		alSym("="),
		[]any{w, vty},
		[]any{alSym("v.widen"), []any{alSym("type"), vty}, xaBeWasmSimdFxNm("a", ts, 0)},
	}, __th_1)
	return alCons([]any{
		alSym("v.store"),
		[]any{alSym("type"), vty},
		alSym("po"),
		[]any{alSym("i"), alWrap((16 * slot))},
		w,
	}, __th_2)
}

// Walk the six lane-shape groups for xa-be-wasm-simd-fixture.
func xaBeWasmSimdFxGroups(tys any, t any, acc any) any {
	if (tys == nil) {
		return acc
	} else {
		return xaBeWasmSimdFxGroups(alTail(tys), alWrap((t + 1)), xaBeWasmSimdFxGroup(t, alHead(tys), acc))
	}
}

// Distinct source/destination offsets expose wrong address folding on either SIMD memory instruction.
func xaBeWasmSimdCopyCases() any {
	return []any{
		[]any{alSym("simd_copy"), 16, 32},
		[]any{alSym("simd_copy_zero"), 0, 16},
		[]any{alSym("simd_copy_neg"), -16, 0},
		[]any{alSym("simd_copy_wide"), 4097, 4113},
		[]any{alSym("simd_copy_limit"), 4096, 4112},
	}
}

// Emit one checked copy per offset pair, including both immediate fallback paths.
func xaBeWasmSimdCopyFns(cases any, acc any) any {
	if (cases == nil) {
		return reverse(acc)
	} else {
		c := alHead(cases)
		return xaBeWasmSimdCopyFns(
			alTail(cases),
			alCons([]any{
				alSym("func"),
				alHead(c),
				[]any{[]any{alSym("base"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), []any{alSym("effects"), alSym("read"), alSym("write")}},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{[]any{alSym("base"), alSym("i64")}},
					[]any{
						alSym("="),
						[]any{alSym("ptr"), alSym("ptr")},
						[]any{alSym("l.i64.to.ptr"), alSym("base")},
					},
					[]any{
						alSym("="),
						[]any{alSym("x"), []any{alSym("vec"), alSym("i32"), 4}},
						[]any{
							alSym("v.load"),
							[]any{alSym("type"), []any{alSym("vec"), alSym("i32"), 4}},
							alSym("ptr"),
							[]any{alSym("i"), nth(1, c)},
						},
					},
					[]any{
						alSym("v.store"),
						[]any{alSym("type"), []any{alSym("vec"), alSym("i32"), 4}},
						alSym("ptr"),
						[]any{alSym("i"), nth(2, c)},
						alSym("x"),
					},
					[]any{alSym("ret"), []any{alSym("i"), 1}},
				},
			}, acc),
		)
	}
}

// Return the wrapped product on success or 1 on overflow (not a multiple of 8).
func xaBeWasmSimdFxMul8() any {
	return []any{
		alSym("func"),
		alSym("mul8_overflow"),
		[]any{[]any{alSym("x"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("block"),
			alSym("entry"),
			[]any{[]any{alSym("x"), alSym("i64")}},
			[]any{
				alSym("="),
				[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("ov"), alSym("b1")}},
				[]any{alSym("l.mul.ovf"), alSym("x"), []any{alSym("i"), 8}},
			},
			[]any{alSym("br"), alSym("ov"), alSym("overflow"), alSym("ok")},
		},
		[]any{alSym("block"), alSym("overflow"), nil, []any{alSym("ret"), []any{alSym("i"), 1}}},
		[]any{alSym("block"), alSym("ok"), nil, []any{alSym("ret"), alSym("p")}},
	}
}

// The SIMD128 fixture covers every lowered v.* op plus checked copies at the memarg folding boundaries.
func xaBeWasmSimdFixture() any {
	pre := []any{
		[]any{
			alSym("="),
			[]any{alSym("pa"), alSym("ptr")},
			[]any{alSym("l.i64.to.ptr"), []any{alSym("i"), 4096}},
		},
		[]any{
			alSym("="),
			[]any{alSym("po"), alSym("ptr")},
			[]any{alSym("l.i64.to.ptr"), []any{alSym("i"), 8192}},
		},
	}
	body := xaBeWasmSimdFxMisc(
		xaBeWasmSimdFxTys(),
		0,
		xaBeWasmSimdFxGroups(xaBeWasmSimdFxTys(), 0, reverse(pre)),
	)
	return alCons(alSym("air-module"), alCons(alSym("wasmsimd"), alCons([]any{alSym("attrs"), alSym("privileged")}, alCons([]any{
		alSym("func"),
		alSym("simd_run"),
		nil,
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), []any{alSym("effects"), alSym("read"), alSym("write")}},
		append(
			[]any{alSym("block"), alSym("entry"), nil},
			reverse(alCons([]any{alSym("ret"), []any{alSym("i"), 0}}, body)),
		),
	}, append(xaBeWasmSimdCopyFns(xaBeWasmSimdCopyCases(), nil), []any{xaBeWasmSimdFxMul8()})))))
}

// Encode a fixture function with an identity map for its calls into the shared check stub or host.
func xaBeWasmSimdFn(fn any, ty any, np any, mc any) any {
	fx_2 := xaBeWasmMkFx(fn, nil, nil, nil, mc)
	r := xaBeWasmEmitBody(fn, fx_2, mc)
	pp := xaObjWasmPpBody(reverse(alHead(r)), np, reverse(alGet(fx_2, "ltypes")), []any{126}, 0)
	return []any{
		ty,
		nth(2, pp),
		xaObjWasmPpFix(nth(0, pp), xaObjWasmPpImpMap(0, 4, map[any]any{}), nth(3, pp), nil),
	}
}

// Append the copies and signed-overflow probe with matching export indices after the SIMD op matrix.
func xaBeWasmSimdCopyEncode(fs any, cases any, i any, mc any, bodies any, exports any) any {
	if (cases == nil) {
		return alCons(reverse(alCons(xaBeWasmSimdFn(alHead(fs), 4, 1, mc), bodies)), reverse(alCons([]any{"mul8_overflow", 0, i}, exports)))
	} else {
		return xaBeWasmSimdCopyEncode(
			alTail(fs),
			alTail(cases),
			alWrap((i + 1)),
			mc,
			alCons(xaBeWasmSimdFn(alHead(fs), 4, 1, mc), bodies),
			alCons([]any{alStr(alHead(alHead(cases))), 0, i}, exports),
		)
	}
}

// Lower the SIMD128 opcode fixture with host.trap and separate f64/f32 signatures of host.fma.
// These host stubs exercise lane assembly, not the precision of the production soft helpers.
func xaBeWasmSimdFixtureBytes() any {
	parsed := xaAirParseMod(xaBeWasmSimdFixture())
	m := func() any { if alTruthy(xaAirErrP(parsed)) { return func() any { panic(alTail(parsed)) }() }; return alTail(parsed) }()
	check := xaAirVerifyModOpts(m, true)
	fs := func() any { if alTruthy(alHead(check)) { return xaAirModFuncs(m) }; return func() any { panic(xaAirDrvJoinErrs(nth(1, check), "")) }() }()
	infos := alPut(alPut(alPut(alPut(map[any]any{}, "rt_fma_soft_f64", []any{1}), "rt_fma_soft_f32", []any{2}), "rt_wasm_oob_trap", []any{0}), "__wasm_chk16_off", []any{3})
	mc := alPut(alPut(map[any]any{}, "nogc", map[any]any{}), "fns", infos)
	chk := nth(1, xaBeWasmStubBody("__wasm_chk16_off", mc))
	copies := xaBeWasmSimdCopyEncode(
		alTail(fs),
		xaBeWasmSimdCopyCases(),
		5,
		mc,
		[]any{xaBeWasmSimdFn(alHead(fs), 0, 0, mc), []any{3, nil, reverse(chk)}},
		[]any{[]any{"simd_run", 0, 4}, []any{"memory", 2, 0}},
	)
	return xaObjWasmEmit(
		[]any{
			alCons(alSym("types"), []any{
				[]any{nil, []any{126}},
				[]any{[]any{124, 124, 124}, []any{124}},
				[]any{nil, nil},
				[]any{[]any{126, 126}, []any{127}},
				[]any{[]any{126}, []any{126}},
				[]any{[]any{125, 125, 125}, []any{125}},
			}),
			alCons(alSym("imports"), []any{[]any{"host", "trap", 2}, []any{"host", "fma", 1}, []any{"host", "fma", 5}}),
			alCons(alSym("funcs"), alHead(copies)),
			alCons(alSym("memory"), []any{1, 1}),
			alCons(alSym("globals"), xaBeWasmGlobals(61440, 0, 0, map[any]any{})),
			alCons(alSym("exports"), alTail(copies)),
		},
	)
}

// Write the SIMD128 fixture from the test driver (`--call xa-be-wasm-simd-selftest-cli -- OUT.wasm`).
// !caps: (!io !fs)
func xaBeWasmSimdSelftestCli() any {
	av := xaObjCliAfterDd(sysArgv())
	xaObjWriteFile(alHead(av), xaBeWasmSimdFixtureBytes())
	return 0
}

// Mutable i64 global declaration with constant initial value v.
func xaBeWasmG64(v any) any {
	return []any{126, true, reverse(xaObjWasmI64Const(v, nil))}
}

// Mutable i32 global declaration with constant initial value v.
func xaBeWasmG32(v any) any {
	return []any{127, true, reverse(xaObjWasmI32Const(v, nil))}
}

// Global declarations (indices match xa-be-wasm-g-*).
func xaBeWasmGlobals(memlim any, ffiBase any, ffiLimit any, mc any) any {
	return []any{
		xaBeWasmG64(0),
		xaBeWasmG64(0),
		xaBeWasmG64(0),
		xaBeWasmG64(xaBeWasmShadowHi(mc)),
		xaBeWasmG64(0),
		xaBeWasmG32(0),
		xaBeWasmG64(0),
		xaBeWasmG64(0),
		xaBeWasmG64(0),
		xaBeWasmG64(0),
		xaBeWasmG64(0),
		xaBeWasmG64(0),
		xaBeWasmG64(0),
		xaBeWasmG64(memlim),
		xaBeWasmG32(0),
		xaBeWasmG64(ffiBase),
		xaBeWasmG64(ffiLimit),
		xaBeWasmG32(0),
		xaBeWasmG64(0),
		xaBeWasmG32(0),
		xaBeWasmG64(0),
		xaBeWasmG64((memlim - 1)),
		xaBeWasmG64((memlim - 2)),
		xaBeWasmG64((memlim - 4)),
		xaBeWasmG64((memlim - 8)),
		xaBeWasmG64((memlim - 16)),
		xaBeWasmG32(0),
		xaBeWasmG64(0),
	}
}

