// [Alien pure view (go) | 68 fns, 0 structs | 0 effectful]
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Returns true if `s` is a Lean 4 keyword or core Init type/constructor name that cannot be a module or def name.
func xalAsLeanKeywordP(s string) bool {
	return (alTruthy(xalLeanKeywordP(s)) ||
		alEqual(s, "end") ||
		alEqual(s, "none") ||
		alEqual(s, "some") ||
		alEqual(s, "match") ||
		alEqual(s, "where") ||
		alEqual(s, "with") ||
		alEqual(s, "let") ||
		alEqual(s, "def") ||
		alEqual(s, "if") ||
		alEqual(s, "then") ||
		alEqual(s, "else") ||
		alEqual(s, "in") ||
		alEqual(s, "by") ||
		alEqual(s, "do") ||
		alEqual(s, "fun") ||
		alEqual(s, "forall") ||
		alEqual(s, "return") ||
		alEqual(s, "structure") ||
		alEqual(s, "inductive") ||
		alEqual(s, "theorem") ||
		alEqual(s, "lemma") ||
		alEqual(s, "axiom") ||
		alEqual(s, "namespace") ||
		alEqual(s, "section") ||
		alEqual(s, "open") ||
		alEqual(s, "import") ||
		alEqual(s, "true") ||
		alEqual(s, "false") ||
		alEqual(s, "Nat") ||
		alEqual(s, "BitVec") ||
		alEqual(s, "UInt8") ||
		alEqual(s, "Bool") ||
		alEqual(s, "List") ||
		alEqual(s, "Option") ||
		alEqual(s, "Unit") ||
		alEqual(s, "Int") ||
		alEqual(s, "String") ||
		alEqual(s, "Char") ||
		alEqual(s, "Type") ||
		alEqual(s, "Prop") ||
		alEqual(s, "Sort") ||
		alEqual(s, "PUnit") ||
		alEqual(s, "Empty") ||
		alEqual(s, "Decidable"))
}

// Returns true if `s` collides with an AlienSModel prelude declaration or reserved runtime parameter.
func xalAsPreludeSymbolP(s string) bool {
	return (alEqual(s, "oracle") ||
		alEqual(s, "io") ||
		alEqual(s, "fuel") ||
		alEqual(s, "Word") ||
		alEqual(s, "Slice") ||
		alEqual(s, "SRes") ||
		alEqual(s, "Flow") ||
		alEqual(s, "FenceKind") ||
		alEqual(s, "IoOp") ||
		alEqual(s, "IoReply") ||
		alEqual(s, "IoEvent") ||
		alEqual(s, "IoEnv") ||
		alEqual(s, "defaultFuel") ||
		alEqual(s, "widthMask") ||
		alEqual(s, "normalizeReply") ||
		alEqual(s, "mkEvent") ||
		alEqual(s, "sWord") ||
		alEqual(s, "sShl") ||
		alEqual(s, "sShr") ||
		alEqual(s, "sSar") ||
		alEqual(s, "sUmulh") ||
		alEqual(s, "sMulh") ||
		alEqual(s, "byteAt") ||
		alEqual(s, "sBswap64") ||
		alEqual(s, "sCtz") ||
		alEqual(s, "sClz") ||
		alEqual(s, "sPopcnt") ||
		alEqual(s, "sPopcntSwar") ||
		alEqual(s, "sFence") ||
		alEqual(s, "sIsaWord") ||
		alEqual(s, "sIsaVoid") ||
		alEqual(s, "sIsaPair") ||
		alEqual(s, "sIsaQuad") ||
		alEqual(s, "valFits") ||
		alEqual(s, "checkBytes") ||
		alEqual(s, "popcnt8Nat"))
}

// Tail-recursively validates ASCII identifier characters in one Lean segment.
// local
func xalAsValidSegCharsP(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 95)) {
			return xalAsValidSegCharsP(s, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Validates a single non-dotted Lean 4 identifier segment, rejecting empty strings and Lean keywords.
func xalAsValidLeanSegP(s string) bool {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		c0 := alAt(s, 0)
		return ((((c0 >= 65) && (c0 <= 90)) || ((c0 >= 97) && (c0 <= 122)) || (c0 == 95)) &&
			alTruthy(xalAsValidSegCharsP(s, 1, n)) &&
			(!alTruthy(xalAsLeanKeywordP(s))))
	}
}

// Tail-recursively validates every dot-separated segment of a Lean module or namespace name.
// local
func xalAsValidModSegsP(s string, start int64, i int64, n int64) bool {
	if (i >= n) {
		return xalAsValidLeanSegP(alSub(s, start, n))
	} else if (alAt(s, i) == 46) {
		return (alTruthy(xalAsValidLeanSegP(alSub(s, start, i))) &&
			alTruthy(xalAsValidModSegsP(s, alWrap((i + 1)), alWrap((i + 1)), n)))
	} else {
		return xalAsValidModSegsP(s, start, alWrap((i + 1)), n)
	}
}

// Validates a Lean 4 module or namespace identifier (dot-separated non-keyword segments).
func xalAsValidLeanModP(s string) bool {
	if (alLen(s) == 0) {
		return nil
	} else {
		return xalAsValidModSegsP(s, 0, 0, alLen(s))
	}
}

// Maps an Alien-S leaf or struct name to its readable Lean def identifier (`-` -> `_`), failing on invalid chars or keywords.
// local
func xalAsDefIdentLoop(s string, i int64, n int64, acc []string) XalRespair {
	if (i >= n) {
		return alCons(true, bytesConcat(reverse(acc)))
	} else {
		c := alAt(s, i)
		if (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)) || (c == 95)) {
			return xalAsDefIdentLoop(s, alWrap((i + 1)), n, alCons(alSub(s, i, alWrap((i + 1))), acc))
		} else if (c == 45) {
			return xalAsDefIdentLoop(s, alWrap((i + 1)), n, alCons("_", acc))
		} else {
			return alCons(nil, alCat("Alien-S: unsupported character in Lean def name ", s))
		}
	}
}

// Validates and converts a top-level leaf or struct name into a safe, readable Lean 4 definition identifier.
func xalAsLeanDefIdent(raw string) XalRespair {
	if (alLen(raw) == 0) {
		return alCons(nil, "Alien-S: empty definition name")
	} else {
		c0 := alAt(raw, 0)
		if (!(((c0 >= 65) && (c0 <= 90)) || ((c0 >= 97) && (c0 <= 122)) || (c0 == 95))) {
			return alCons(nil, alCat("Alien-S: Lean def name must start with ASCII letter or underscore: ", raw))
		} else {
			return xalLetOk(
				(id(xalAsDefIdentLoop(raw, 0, alLen(raw), nil)))(),
				func() any {
					if alTruthy(xalAsLeanKeywordP(id)) {
						return alCons(nil, alCat("Alien-S: definition name collides with Lean keyword or core type: ", id))
					} else if alTruthy(xalAsPreludeSymbolP(id)) {
						return alCons(nil, alCat("Alien-S: definition name collides with AlienSModel prelude symbol: ", id))
					} else {
						return alCons(true, id)
					}
				}(),
			)
		}
	}
}

// Returns true when a symbol string starts with prefix `pfx`.
// local
func xalAsPfxP(s string, pfx string) bool {
	return xalStrStartsWithP(s, pfx)
}

// Validates a Typed Alien-S identifier symbol (non-empty, not nil/t, not xa-s-*, valid UTF-8).
func xalAsValidName(x any) XalRespair {
	if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		s := alStr(x)
		if (alLen(s) == 0) {
			return alCons(nil, "Alien-S: empty identifier")
		} else if (!(alTruthy(xalUtf8ValidP(s, 0, alLen(s))))) {
			return alCons(nil, alCat("Alien-S: non-UTF-8 identifier ", s))
		} else if alTruthy(xalAsPfxP(s, "xa-s-")) {
			return alCons(nil, "Alien-S: names beginning with xa-s- are reserved")
		} else {
			return alCons(true, s)
		}
	} else {
		return alCons(nil, "Alien-S: expected an identifier")
	}
}

// Validates a module-mode leaf name, rejecting reserved runtime and assembler prefixes.
// local
func xalAsCheckLeafName(x any, standaloneP bool) XalRespair {
	return xalLetOk(
		nm(xalAsValidName(x))(),
		func() any {
			if ((!alTruthy(standaloneP)) &&
				(alTruthy(xalAsPfxP(nm, "rt_")) ||
					alTruthy(xalAsPfxP(nm, "_")) ||
					alTruthy(xalAsPfxP(nm, "xa_")) ||
					alTruthy(xalAsPfxP(nm, "m4b_")) ||
					alTruthy(xalAsPfxP(nm, "acr_")) ||
					alTruthy(xalAsPfxP(nm, "xfn_")) ||
					alTruthy(xalAsPfxP(nm, "alien_")) ||
					alEqual(nm, "main"))) {
				return alCons(nil, alCat("Alien-S: reserved leaf name ", nm))
			} else {
				return alCons(true, nm)
			}
		}(),
	)
}

// Returns the ASCII-uppercased version of string `s`.
func xalAsAsciiUpper(s string) string {
	return bytesAsciiUpcase(s)
}

// Looks up an allowlisted AArch64 system register (exact 27-sysreg table), returning `(canon . access)` or nil.
func xalAsSysregInfo(name string) *struct{ Head string; Tail string } {
	u := xalAsAsciiUpper(name)
	if (alEqual(u, "CNTVCT_EL0") ||
		alEqual(u, "CNTFRQ_EL0") ||
		alEqual(u, "MPIDR_EL1") ||
		alEqual(u, "ID_AA64ISAR0_EL1") ||
		alEqual(u, "RNDR") ||
		alEqual(u, "RNDRRS") ||
		alEqual(u, "ICC_IAR0_EL1") ||
		alEqual(u, "ICC_HPPIR0_EL1") ||
		alEqual(u, "ICC_RPR_EL1") ||
		alEqual(u, "ICC_IAR1_EL1") ||
		alEqual(u, "ICC_HPPIR1_EL1")) {
		return alCons(u, "ro")
	} else if (alEqual(u, "ICC_EOIR0_EL1") ||
		alEqual(u, "ICC_DIR_EL1") ||
		alEqual(u, "ICC_SGI1R_EL1") ||
		alEqual(u, "ICC_ASGI1R_EL1") ||
		alEqual(u, "ICC_SGI0R_EL1") ||
		alEqual(u, "ICC_EOIR1_EL1")) {
		return alCons(u, "wo")
	} else if (alEqual(u, "CNTV_CTL_EL0") ||
		alEqual(u, "CNTV_CVAL_EL0") ||
		alEqual(u, "CNTV_TVAL_EL0") ||
		alEqual(u, "ICC_PMR_EL1") ||
		alEqual(u, "ICC_BPR0_EL1") ||
		alEqual(u, "ICC_BPR1_EL1") ||
		alEqual(u, "ICC_CTLR_EL1") ||
		alEqual(u, "ICC_SRE_EL1") ||
		alEqual(u, "ICC_IGRPEN0_EL1") ||
		alEqual(u, "ICC_IGRPEN1_EL1")) {
		return alCons(u, "rw")
	} else {
		return nil
	}
}

// Returns `(arch kind nargs ndsts v1-excl-p)` for a Typed Alien-S ISA intrinsic symbol, or nil if not an ISA op.
func xalAsIsaInfo(op AlSym) *[]any {
	if (alEq(op, alSym("x64-in8")) ||
		alEq(op, alSym("x64-in16")) ||
		alEq(op, alSym("x64-in32")) ||
		alEq(op, alSym("x64-rdmsr"))) {
		return []any{"x86-64", alSym("expr"), 1, 1, nil}
	} else if alEq(op, alSym("x64-rdtsc")) {
		return []any{"x86-64", alSym("expr"), 0, 1, nil}
	} else if (alEq(op, alSym("x64-out8!")) ||
		alEq(op, alSym("x64-out16!")) ||
		alEq(op, alSym("x64-out32!")) ||
		alEq(op, alSym("x64-wrmsr!"))) {
		return []any{"x86-64", alSym("stmt"), 2, 0, nil}
	} else if alEq(op, alSym("x64-hlt")) {
		return []any{"x86-64", alSym("stmt"), 0, 0, true}
	} else if alEq(op, alSym("x64-cpuid")) {
		return []any{"x86-64", alSym("mv"), 2, 4, nil}
	} else if (alEq(op, alSym("x64-rdrand")) || alEq(op, alSym("x64-rdseed"))) {
		return []any{"x86-64", alSym("mv"), 0, 2, nil}
	} else if alEq(op, alSym("a64-mrs")) {
		return []any{"aarch64", alSym("expr"), 1, 1, nil}
	} else if alEq(op, alSym("a64-msr!")) {
		return []any{"aarch64", alSym("stmt"), 2, 0, nil}
	} else if (alEq(op, alSym("a64-rndr")) || alEq(op, alSym("a64-rndrrs"))) {
		return []any{"aarch64", alSym("mv"), 0, 2, nil}
	} else if (alEq(op, alSym("a64-hvc0")) || alEq(op, alSym("a64-smc0"))) {
		return []any{"aarch64", alSym("mv"), 4, 4, true}
	} else if alEq(op, alSym("a64-wfi")) {
		return []any{"aarch64", alSym("stmt"), 0, 0, true}
	} else if alEq(op, alSym("a64-dc-ivac")) {
		return []any{"aarch64", alSym("stmt"), 1, 0, true}
	} else if (alEq(op, alSym("a64-dc-cvac")) ||
		alEq(op, alSym("a64-dc-civac")) ||
		alEq(op, alSym("a64-ic-ivau"))) {
		return []any{"aarch64", alSym("stmt"), 1, 0, nil}
	} else if (alEq(op, alSym("a64-dsb-sy")) ||
		alEq(op, alSym("a64-dsb-ish")) ||
		alEq(op, alSym("a64-dsb-ishst")) ||
		alEq(op, alSym("a64-isb"))) {
		return []any{"aarch64", alSym("stmt"), 0, 0, nil}
	} else {
		return nil
	}
}

// Single mode-dependent predicate deciding whether op steps IoEnv and threads oracle/IoEnv into callers.
func xalAsIoActiveP(op AlSym, mmioModel string, isaOracle *string) bool {
	if (alEq(op, alSym("mmio-load-u8")) ||
		alEq(op, alSym("mmio-load-u16")) ||
		alEq(op, alSym("mmio-load-u32")) ||
		alEq(op, alSym("mmio-load-u64")) ||
		alEq(op, alSym("mmio-put-u8!")) ||
		alEq(op, alSym("mmio-put-u16!")) ||
		alEq(op, alSym("mmio-put-u32!")) ||
		alEq(op, alSym("mmio-put-u64!"))) {
		return alEqual(mmioModel, "trace")
	} else if (alEq(op, alSym("fence-acq")) || alEq(op, alSym("fence-rel")) || alEq(op, alSym("fence-seq"))) {
		return (alEqual(mmioModel, "trace") || (!(isaOracle == nil)))
	} else if (!(xalAsIsaInfo(op) == nil)) {
		return (!(isaOracle == nil))
	} else {
		return nil
	}
}

// Indexes all top-level def/def- forms in a source file into `(def-map . dup-set)`.
// local
func xalAsIndexTopDefs(forms []any, dmap map[string]any, dups map[string]bool) struct{ Head map[string]any; Tail map[string]bool } {
	if (forms == nil) {
		return struct{ Head map[string]any; Tail map[string]bool }{Head: dmap, Tail: dups}
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alTruthy(xalProperListP(f)) &&
			(xalProperListLen(f) >= 3) &&
			(alEq(alHead(f), alSym("def")) || alEq(alHead(f), alSym("def-"))) &&
			symbolp(nth(1, f))) {
			nm := alStr(nth(1, f))
			if alHas(dmap, nm) {
				return xalAsIndexTopDefs(alTail(forms), dmap, alPut(dups, nm, true))
			} else {
				return xalAsIndexTopDefs(alTail(forms), alPut(dmap, nm, f), dups)
			}
		} else {
			return xalAsIndexTopDefs(alTail(forms), dmap, dups)
		}
	}
}

// Expands the closed syntactic argument list of `(append (<d1>) (<d2>) ...)` with depth and total-form caps.
// local
func xalAsExpandQdefAppend(args []any, dmap map[string]any, dups map[string]bool, standaloneP bool, depth int64, vis map[string]bool, rem int64, acc []any) XalRespair {
	if (args == nil) {
		return alCons(true, alCons(reverse(acc), rem))
	} else {
		a := alHead(args)
		if (!(pairp(a) && alTruthy(xalProperListP(a)) && (xalProperListLen(a) == 1) && symbolp(alHead(a)))) {
			return alCons(nil, "quoted-def: append arguments must be 0-arg same-file quoted-def calls (<name>)")
		} else {
			return xalLetOk(
				(sub(xalAsExpandOneQdef(alStr(alHead(a)), dmap, dups, standaloneP, alWrap((depth + 1)), vis, rem)))(),
				xalAsExpandQdefAppend(
					alTail(args),
					dmap,
					dups,
					standaloneP,
					depth,
					vis,
					alTail(sub),
					xalRevAppend(reverse(alHead(sub)), acc),
				),
			)
		}
	}
}

// Expands one named 0-arg quoted-def enforcing strict depth < 16 and total expanded form budget <= 4096.
// local
func xalAsExpandOneQdef(qname string, dmap map[string]any, dups map[string]bool, standaloneP bool, depth int64, vis map[string]bool, rem int64) XalRespair {
	if (depth >= 16) {
		return alCons(nil, alCat("quoted-def: expansion depth reaches limit 16 at ", qname))
	} else if alHas(vis, qname) {
		return alCons(nil, alCat("quoted-def: cycle detected involving ", qname))
	} else if alHas(dups, qname) {
		return alCons(nil, alCat("quoted-def: duplicate definition in source file: ", qname))
	} else if (!(alHas(dmap, qname))) {
		return alCons(nil, alCat("quoted-def: definition not found: ", qname))
	} else {
		f := dmap[qname]
		if (!((xalProperListLen(f) == 4) && (nth(2, f) == nil))) {
			return alCons(nil, alCat("quoted-def: expected 0-arg (def ", qname, " () <body>)"))
		} else {
			body := nth(3, f)
			vis1 := alPut(vis, qname, true)
			if (pairp(body) &&
				alTruthy(xalProperListP(body)) &&
				(xalProperListLen(body) == 2) &&
				alEq(alHead(body), alSym("quote")) &&
				alTruthy(xalProperListP(nth(1, body)))) {
				xs := nth(1, body)
				cnt := xalProperListLen(xs)
				if (cnt > rem) {
					return alCons(nil, "quoted-def: total expanded forms exceed 4096 limit")
				} else {
					return alCons(true, alCons(xs, alWrap((rem - cnt))))
				}
			} else if (pairp(body) &&
				alTruthy(xalProperListP(body)) &&
				(xalProperListLen(body) >= 2) &&
				alEq(alHead(body), alSym("append"))) {
				return xalAsExpandQdefAppend(alTail(body), dmap, dups, standaloneP, depth, vis1, rem, nil)
			} else if (alTruthy(standaloneP) &&
				pairp(body) &&
				alTruthy(xalProperListP(body)) &&
				(xalProperListLen(body) == 2) &&
				alEq(alHead(body), alSym("xa-air-rt-s-expand")) &&
				pairp(nth(1, body)) &&
				alTruthy(xalProperListP(nth(1, body))) &&
				(xalProperListLen(nth(1, body)) == 2) &&
				alEq(alHead(nth(1, body)), alSym("quote")) &&
				pairp(nth(1, nth(1, body))) &&
				alTruthy(xalProperListP(nth(1, nth(1, body)))) &&
				alEq(alHead(nth(1, nth(1, body))), alSym("def"))) {
				if (rem < 1) {
					return alCons(nil, "quoted-def: total expanded forms exceed 4096 limit")
				} else {
					return alCons(true, alCons([]any{nth(1, nth(1, body))}, alWrap((rem - 1))))
				}
			} else {
				return alCons(nil, alCat("quoted-def: unsupported dynamic or non-closed body in ", qname))
			}
		}
	}
}

// Extracts Typed Alien-S forms in exact CLI order from named quoted-defs in one parsed file.
func xalAsExtractQuotedDefs(forms []any, qnames []string, standaloneP bool) XalRespair {
	idx := xalAsIndexTopDefs(forms, map[any]any{}, map[any]any{})
	dmap := alHead(idx)
	dups := alTail(idx)
	return xalAsExtractQdefsLoop(qnames, dmap, dups, standaloneP, 4096, nil)
}

// Tail-recursively extracts and concatenates each requested quoted-def name in order under a shared 4096-form cap.
// local
func xalAsExtractQdefsLoop(qnames []string, dmap map[string]any, dups map[string]bool, standaloneP bool, rem int64, acc []any) XalRespair {
	if (qnames == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(res(xalAsExpandOneQdef(alHead(qnames), dmap, dups, standaloneP, 0, map[any]any{}, rem)))(),
			xalAsExtractQdefsLoop(
				alTail(qnames),
				dmap,
				dups,
				standaloneP,
				alTail(res),
				xalRevAppend(reverse(alHead(res)), acc),
			),
		)
	}
}

// Returns byte width of a struct-layout field type or an error diagnostic.
// local
func xalAsFieldWidth(ty any) XalRespair {
	if alEq(ty, alSym("u8")) {
		return alCons(true, 1)
	} else if alEq(ty, alSym("u16")) {
		return alCons(true, 2)
	} else if alEq(ty, alSym("u32")) {
		return alCons(true, 4)
	} else if (alEq(ty, alSym("u64")) || alEq(ty, alSym("i64"))) {
		return alCons(true, 8)
	} else {
		return alCons(nil, "Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64")
	}
}

// Rounds non-negative byte offset up to the next multiple of alignment `a`.
// local
func xalAsAlignUp(off int64, a int64) int64 {
	r := alMod(off, a)
	if (r == 0) {
		return off
	} else {
		return alWrap((off + alWrap((a - r))))
	}
}

// Parses struct-layout fields into `(vec total-size max-align fields-list fields-map)`.
// local
func xalAsParseFields(fs []any, packedP bool, off int64, maxa int64, flist [][]any, fmap map[string][]any) XalRespair {
	if (fs == nil) {
		tot := func() any { if alTruthy(packedP) { return off }; return xalAsAlignUp(off, maxa) }()
		if (tot > 65536) {
			return alCons(nil, "Alien-S: struct-layout exceeds 65536-byte limit")
		} else {
			return alCons(true, []any{tot, maxa, reverse(flist), fmap})
		}
	} else {
		f := alHead(fs)
		if (!(pairp(f) && alTruthy(xalProperListP(f)) && (xalProperListLen(f) == 2))) {
			return alCons(nil, "Alien-S: expected (field type) in struct-layout")
		} else {
			return xalLetOk(
				fnm(xalAsValidName(alHead(f)))(w(xalAsFieldWidth(nth(1, f)))),
				func() any {
					if alHas(fmap, fnm) {
						return alCons(nil, alCat("Alien-S: duplicate struct field ", fnm))
					} else {
						fa := func() any { if alTruthy(packedP) { return 1 }; return w }()
						aoff := xalAsAlignUp(off, fa)
						nmaxa := func() any { if (fa > maxa) { return fa }; return maxa }()
						frec := []any{fnm, aoff, w, nth(1, f)}
						return xalAsParseFields(
							alTail(fs),
							packedP,
							alWrap((aoff + w)),
							nmaxa,
							alCons(frec, flist),
							alPut(fmap, fnm, frec),
						)
					}
				}(),
			)
		}
	}
}

// Parses one `(struct-layout [:packed] Name (field ty) ...)` form.
// local
func xalAsParseStruct(form []any, smap map[string][]any) XalRespair {
	rest := alTail(form)
	packedP := (pairp(rest) && symbolp(alHead(rest)) && alEqual(alStr(alHead(rest)), ":packed"))
	after := func() any { if alTruthy(packedP) { return alTail(rest) }; return rest }()
	if (!(pairp(after) && pairp(alTail(after)))) {
		return alCons(nil, "Alien-S: expected (struct-layout [:packed] Name (field ty) ...)")
	} else {
		return xalLetOk(
			snm(xalAsValidName(alHead(after)))(),
			func() any {
				if alHas(smap, snm) {
					return alCons(nil, alCat("Alien-S: duplicate struct-layout ", snm))
				} else {
					return xalLetOk(
						(desc(xalAsParseFields(alTail(after), packedP, 0, 1, nil, map[any]any{})))(),
						alCons(true, []any{snm, alAt(desc, 0), alAt(desc, 1), packedP, alAt(desc, 2), alAt(desc, 3)}),
					)
				}
			}(),
		)
	}
}

// Parses a leaf parameter list, validating types, duplicates, and the module-mode 6-word ABI cap.
// local
func xalAsParseParams(ps []any, standaloneP bool, seen map[string]bool, nwords int64, acc [][]any) XalRespair {
	if (ps == nil) {
		if ((!alTruthy(standaloneP)) && (nwords > 6)) {
			return alCons(nil, "Alien-S: leaf exceeds 6 flattened ABI parameter words")
		} else {
			return alCons(true, reverse(acc))
		}
	} else {
		p := alHead(ps)
		if (!(pairp(p) && alTruthy(xalProperListP(p)) && (xalProperListLen(p) == 2))) {
			return alCons(nil, "Alien-S: expected (name type) parameter")
		} else {
			return xalLetOk(
				nm(xalAsValidName(alHead(p)))(),
				func() any {
					if alHas(seen, nm) {
						return alCons(nil, alCat("Alien-S: duplicate parameter ", nm))
					} else {
						ty := nth(1, p)
						if alEq(ty, alSym("i64")) {
							return xalAsParseParams(
								alTail(ps),
								standaloneP,
								alPut(seen, nm, true),
								alWrap((nwords + 1)),
								alCons([]any{nm, alSym("i64")}, acc),
							)
						} else if alEqual(ty, []any{alSym("slice"), alSym("u8")}) {
							return xalAsParseParams(
								alTail(ps),
								standaloneP,
								alPut(seen, nm, true),
								alWrap((nwords + 2)),
								alCons([]any{nm, alSym("slice-ro")}, acc),
							)
						} else if alEqual(ty, []any{alSym("slice"), alSym("u8"), alSym("mut")}) {
							return xalAsParseParams(
								alTail(ps),
								standaloneP,
								alPut(seen, nm, true),
								alWrap((nwords + 2)),
								alCons([]any{nm, alSym("slice-mut")}, acc),
							)
						} else {
							return alCons(nil, "Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")
						}
					}
				}(),
			)
		}
	}
}

// Validates optional `(attrs ...)` clause (only `isr` supported) immediately after `-> i64`.
// local
func xalAsCheckAttrs(as []any, isrP bool) XalRespair {
	if (as == nil) {
		return alCons(true, isrP)
	} else if alEq(alHead(as), alSym("isr")) {
		return xalAsCheckAttrs(alTail(as), true)
	} else {
		return alCons(nil, alCat("Alien-S: unsupported leaf attribute ", formatSexp(alHead(as))))
	}
}

// Parses optional `(attrs isr)` and returns `(cons isr-p body-stmts)` requiring at least one statement.
// local
func xalAsParseAttrs(tail []any) XalRespair {
	if (pairp(tail) &&
		pairp(alHead(tail)) &&
		alTruthy(xalProperListP(alHead(tail))) &&
		alEq(alHead(alHead(tail)), alSym("attrs"))) {
		body := alTail(tail)
		if (body == nil) {
			return alCons(nil, "Alien-S: missing body statements after (attrs ...)")
		} else {
			return xalLetOk((isrP(xalAsCheckAttrs(alTail(alHead(tail)), nil)))(), alCons(true, alCons(isrP, body)))
		}
	} else if (tail == nil) {
		return alCons(nil, "Alien-S: missing body statements in leaf")
	} else {
		return alCons(true, alCons(nil, tail))
	}
}

// Registers emitted struct constant names (`<S>_sizeof`, `<S>_off_<f>`) in `lean-seen`, failing closed on collision.
// local
func xalAsReserveStructDefs(srec []any, leanSeen map[string]bool) XalRespair {
	return xalLetOk(
		(sid(xalAsLeanDefIdent(alAt(srec, 0))))(),
		func() any {
			sznm := alCat(sid, "_sizeof")
			if alHas(leanSeen, sznm) {
				return alCons(nil, alCat("Alien-S: emitted Lean definition collision on ", sznm))
			} else {
				return xalAsReserveFieldDefs(sid, alAt(srec, 4), alPut(leanSeen, sznm, true))
			}
		}(),
	)
}

// Registers emitted `<S>_off_<field>` constant names in `lean-seen`, failing closed on collision.
// local
func xalAsReserveFieldDefs(sid string, flist [][]any, leanSeen map[string]bool) XalRespair {
	if (flist == nil) {
		return alCons(true, leanSeen)
	} else {
		return xalLetOk(
			(fid(xalAsLeanDefIdent(alAt(alHead(flist), 0))))(),
			func() any {
				onm := alCat(sid, "_off_", fid)
				if alHas(leanSeen, onm) {
					return alCons(nil, alCat("Alien-S: emitted Lean definition collision on ", onm))
				} else {
					return xalAsReserveFieldDefs(sid, alTail(flist), alPut(leanSeen, onm, true))
				}
			}(),
		)
	}
}

// Scans module forms into `(vec structs-list structs-map raw-leaves-list raw-leaves-map)`, checking Lean def collisions.
// local
func xalAsScanForms(forms []any, standaloneP bool, slist [][]any, smap map[string][]any, llist [][]any, lmap map[string][]any, leanSeen map[string]bool) XalRespair {
	if (forms == nil) {
		return alCons(true, []any{reverse(slist), smap, reverse(llist), lmap})
	} else {
		f := alHead(forms)
		if (!(pairp(f) && alTruthy(xalProperListP(f)) && pairp(alTail(f)))) {
			return alCons(nil, "Alien-S: expected (struct-layout ...) or (def ...) form")
		} else if alEq(alHead(f), alSym("struct-layout")) {
			if alTruthy(standaloneP) {
				return alCons(nil, "Alien-S: struct-layout is not allowed in --standalone-leaves mode")
			} else {
				return xalLetOk(
					(srec(xalAsParseStruct(f, smap)))(lseen1(xalAsReserveStructDefs(srec, leanSeen))),
					xalAsScanForms(
						alTail(forms),
						standaloneP,
						alCons(srec, slist),
						alPut(smap, alAt(srec, 0), srec),
						llist,
						lmap,
						lseen1,
					),
				)
			}
		} else if (alEq(alHead(f), alSym("def")) &&
			(xalProperListLen(f) >= 6) &&
			alTruthy(xalProperListP(nth(2, f))) &&
			alEq(nth(3, f), alSym("->")) &&
			alEq(nth(4, f), alSym("i64"))) {
			return xalLetOk(
				(nm(xalAsCheckLeafName(nth(1, f), standaloneP)))(lid(xalAsLeanDefIdent(nm))),
				func() any {
					if alHas(lmap, nm) {
						return alCons(nil, alCat("Alien-S: duplicate leaf def ", nm))
					} else if alHas(leanSeen, lid) {
						return alCons(nil, alCat("Alien-S: emitted Lean definition collision on ", lid))
					} else {
						return xalLetOk(
							(params(xalAsParseParams(nth(2, f), standaloneP, map[any]any{}, 0, nil)))(ab(xalAsParseAttrs(alTail(alTail(alTail(alTail(alTail(f)))))))),
							func() any {
								lrec := []any{nm, params, alHead(ab), alTail(ab)}
								return xalAsScanForms(
									alTail(forms),
									standaloneP,
									slist,
									smap,
									alCons(lrec, llist),
									alPut(lmap, nm, lrec),
									alPut(leanSeen, lid, true),
								)
							}(),
						)
					}
				}(),
			)
		} else {
			return alCons(nil, "Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...)")
		}
	}
}

// Pushes let/let* initializer expressions onto a dependency-collection worklist.
// local
func xalAsPushLetInits(bs any, stk []any) []any {
	if (!pairp(bs)) {
		return stk
	} else {
		b := alHead(bs)
		return xalAsPushLetInits(
			alTail(bs),
			func() any { if (pairp(b) && alTruthy(xalProperListP(b)) && (xalProperListLen(b) == 3)) { return alCons(nth(2, b), stk) }; return stk }(),
		)
	}
}

// Collects `(callees . structs)` referenced by a leaf body worklist for DAG sorting and --roots shaking.
// local
func xalAsCollectRefs(stk []any, cset map[string]bool, clist []string, sset map[string]bool) struct{ Head []string; Tail map[string]bool } {
	if (stk == nil) {
		return struct{ Head []string; Tail map[string]bool }{Head: reverse(clist), Tail: sset}
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if (!(pairp(x) && alTruthy(xalProperListP(x)))) {
			return xalAsCollectRefs(rest, cset, clist, sset)
		} else {
			op := alHead(x)
			args := alTail(x)
			if ((alEq(op, alSym("let")) || alEq(op, alSym("let*"))) && pairp(args)) {
				return xalAsCollectRefs(
					xalAsPushLetInits(alHead(args), xalAppendFast(alTail(args), rest)),
					cset,
					clist,
					sset,
				)
			} else if (alEq(op, alSym("let-mv")) && pairp(args) && pairp(alTail(args))) {
				return xalAsCollectRefs(xalAppendFast(alTail(args), rest), cset, clist, sset)
			} else if (alEq(op, alSym("call-leaf")) && pairp(args) && symbolp(alHead(args))) {
				cnm := alStr(alHead(args))
				ncset := alPut(cset, cnm, true)
				nclist := func() any { if alHas(cset, cnm) { return clist }; return alCons(cnm, clist) }()
				return xalAsCollectRefs(xalAppendFast(alTail(args), rest), ncset, nclist, sset)
			} else if ((alEq(op, alSym("sizeof")) ||
					alEq(op, alSym("offsetof")) ||
					alEq(op, alSym("field-get")) ||
					alEq(op, alSym("field-put!"))) &&
				pairp(args) &&
				symbolp(alHead(args))) {
				snm := alStr(alHead(args))
				return xalAsCollectRefs(xalAppendFast(alTail(args), rest), cset, clist, alPut(sset, snm, true))
			} else {
				return xalAsCollectRefs(xalAppendFast(args, rest), cset, clist, sset)
			}
		}
	}
}

// Depth-first topological sort of the call-leaf DAG (callees before callers), rejecting cycles and unknown callees.
// local
func xalAsTopoDfs(stk []struct{ Head AlSym; Tail string }, edges map[string][]string, lmap map[string][]any, marks map[string]AlSym, order []string) XalRespair {
	if (stk == nil) {
		return alCons(true, alCons(marks, order))
	} else {
		top := alHead(stk)
		kind := alHead(top)
		nm := alTail(top)
		mk := alMapGetOr(marks, nm, nil)
		if alEq(kind, alSym("done")) {
			return xalAsTopoDfs(alTail(stk), edges, lmap, alPut(marks, nm, alSym("black")), alCons(nm, order))
		} else if alEq(mk, alSym("gray")) {
			return alCons(nil, alCat("Alien-S: recursive call-leaf cycle involving ", nm))
		} else if alEq(mk, alSym("black")) {
			return xalAsTopoDfs(alTail(stk), edges, lmap, marks, order)
		} else if (!(alHas(lmap, nm))) {
			return alCons(nil, alCat("Alien-S: unknown call-leaf callee ", nm))
		} else {
			cs := alMapGetOr(edges, nm, nil)
			return xalAsTopoDfs(
				xalAsPushVisits(cs, alCons(alCons(alSym("done"), nm), alTail(stk))),
				edges,
				lmap,
				alPut(marks, nm, alSym("gray")),
				order,
			)
		}
	}
}

// Pushes `(cons 'visit callee)` entries in reverse so left-to-right callee order is preserved.
// local
func xalAsPushVisits(cs []string, stk []struct{ Head AlSym; Tail string }) []struct{ Head AlSym; Tail string } {
	if (cs == nil) {
		return stk
	} else {
		return xalAsPushVisits(alTail(cs), alCons(alCons(alSym("visit"), alHead(cs)), stk))
	}
}

// Runs topological DFS over all requested root names (or all module leaves), returning callees-first order.
// local
func xalAsTopoOrder(roots []string, edges map[string][]string, lmap map[string][]any, marks map[string]AlSym, order []string) XalRespair {
	if (roots == nil) {
		return alCons(true, reverse(order))
	} else {
		r := alHead(roots)
		if (!(alHas(lmap, r))) {
			return alCons(nil, alCat("Alien-S: unknown --roots leaf ", r))
		} else {
			return xalLetOk(
				(res(xalAsTopoDfs([]any{alCons(alSym("visit"), r)}, edges, lmap, marks, order)))(),
				xalAsTopoOrder(alTail(roots), edges, lmap, alHead(res), alTail(res)),
			)
		}
	}
}

// Builds `(edges . struct-refs)` maps for all scanned raw leaves.
// local
func xalAsBuildDepMaps(llist [][]any, edges map[string][]string, srefs map[string]map[string]bool) struct{ Head map[string][]string; Tail map[string]map[string]bool } {
	if (llist == nil) {
		return struct{ Head map[string][]string; Tail map[string]map[string]bool }{Head: edges, Tail: srefs}
	} else {
		l := alHead(llist)
		nm := alAt(l, 0)
		refs := xalAsCollectRefs(alAt(l, 3), map[any]any{}, nil, map[any]any{})
		return xalAsBuildDepMaps(alTail(llist), alPut(edges, nm, alHead(refs)), alPut(srefs, nm, alTail(refs)))
	}
}

// Collects the union of struct names referenced by the retained leaf list.
// local
func xalAsUnionStructRefs(names []string, srefs map[string]map[string]bool, acc map[string]bool) map[string]bool {
	if (names == nil) {
		return acc
	} else {
		return xalAsUnionStructRefs(
			alTail(names),
			srefs,
			xalAsMergeBoolMap(mapKeys(alMapGetOr(srefs, alHead(names), map[any]any{})), acc),
		)
	}
}

// Inserts every key in `ks` into boolean set `acc`.
// local
func xalAsMergeBoolMap(ks []string, acc map[string]bool) map[string]bool {
	if (ks == nil) {
		return acc
	} else {
		return xalAsMergeBoolMap(alTail(ks), alPut(acc, alHead(ks), true))
	}
}

// Filters struct list to only structs present in `keep-set` when `--roots` shaking is active.
// local
func xalAsFilterStructs(slist [][]any, keep map[string]bool, acc [][]any) [][]any {
	if (slist == nil) {
		return reverse(acc)
	} else {
		s := alHead(slist)
		return xalAsFilterStructs(
			alTail(slist),
			keep,
			func() any { if alHas(keep, alAt(s, 0)) { return alCons(s, acc) }; return acc }(),
		)
	}
}

// Records a slice access kind bit (`1` RAM, `2` MMIO) in analysis state `st` (`vec skinds uses-io priv unchk`).
// local
func xalAsMarkSlice(st []any, snm string, bit int64) XalRespair {
	sk := alAt(st, 0)
	old := alMapGetOr(sk, snm, 0)
	nw := (old | bit)
	if (nw == 3) {
		return alCons(nil, alCat("Alien-S: slice parameter ", snm, " cannot be used for both RAM and MMIO accesses"))
	} else {
		return alCons(true, []any{alPut(sk, snm, nw), alAt(st, 1), alAt(st, 2), alAt(st, 3)})
	}
}

// Marks `uses-io` and/or `priv` flags on the leaf analysis state vector.
// local
func xalAsMarkIo(st []any, ioP bool, privP bool) []any {
	return []any{
		alAt(st, 0),
		alOr(alAt(st, 1), func() any { return ioP }),
		alOr(alAt(st, 2), func() any { return privP }),
		alAt(st, 3),
	}
}

// Marks `uses-unchecked` on the leaf analysis state vector.
// local
func xalAsMarkUnchk(st []any) []any {
	return []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), true}
}

// Looks up a binding in leaf lexical env (`map str sym`: `'i64`, `'slice-ro`, `'slice-mut`).
// local
func xalAsEnvGet(x any, env map[string]AlSym) XalRespair {
	return xalLetOk(
		nm(xalAsValidName(x))(),
		func() any { if alHas(env, nm) { return alCons(true, alCons(nm, env[nm])) }; return alCons(nil, alCat("Alien-S: unbound name ", nm)) }(),
	)
}

// Resolves a slice parameter in `env`, requiring `(slice u8 mut)` when `need-mut` is true.
// local
func xalAsCheckSliceArg(x any, env map[string]AlSym, needMut bool) XalRespair {
	return xalLetOk(
		(b(xalAsEnvGet(x, env)))(),
		func() any {
			nm := alHead(b)
			k := alTail(b)
			if alEq(k, alSym("slice-mut")) {
				return alCons(true, nm)
			} else if (alEq(k, alSym("slice-ro")) && (!alTruthy(needMut))) {
				return alCons(true, nm)
			} else if alTruthy(needMut) {
				return alCons(nil, alCat("Alien-S: expected (slice u8 mut) parameter, got ", nm))
			} else {
				return alCons(nil, alCat("Alien-S: expected (slice u8) parameter, got ", nm))
			}
		}(),
	)
}

// Validates an ISA intrinsic against `--isa-oracle`, architecture match, v1 exclusions, and sysreg rules.
// local
func xalAsCheckIsaOp(op AlSym, wantKind AlSym, isaOracle *string) XalRespair {
	info := xalAsIsaInfo(op)
	if (info == nil) {
		return alCons(nil, alCat("Alien-S: unknown ISA intrinsic ", alStr(op)))
	} else if (!(alEq(nth(1, info), wantKind))) {
		return alCons(nil, alCat("Alien-S: wrong context for ISA intrinsic ", alStr(op)))
	} else if (isaOracle == nil) {
		return alCons(nil, alCat("Alien-S: privileged ISA intrinsic ", alStr(op), " requires --isa-oracle <x86-64|aarch64>"))
	} else if alTruthy(nth(4, info)) {
		return alCons(nil, alCat("Alien-S: ISA intrinsic ", alStr(op), " is excluded in v1 --isa-oracle"))
	} else if (!(alEqual(nth(0, info), isaOracle))) {
		return alCons(nil, alCat("Alien-S: ISA intrinsic ", alStr(op), " does not match --isa-oracle ", isaOracle))
	} else {
		return alCons(true, info)
	}
}

// Validates a sysreg symbol operand for `a64-mrs` (`"r"`) or `a64-msr!` (`"w"`).
// local
func xalAsCheckSysreg(symArg any, dir string) XalRespair {
	if (!(symbolp(symArg) && (!(symArg == nil)))) {
		return alCons(nil, "Alien-S: a64-mrs/a64-msr! expects a system register symbol")
	} else {
		nm := alStr(symArg)
		info := xalAsSysregInfo(nm)
		if (info == nil) {
			return alCons(nil, alCat("Alien-S: disallowed or unknown AArch64 sysreg ", nm))
		} else if (alEqual(dir, "r") && alEqual(alTail(info), "wo")) {
			return alCons(nil, alCat("Alien-S: cannot read write-only AArch64 sysreg ", nm))
		} else if (alEqual(dir, "w") && alEqual(alTail(info), "ro")) {
			return alCons(nil, alCat("Alien-S: cannot write read-only AArch64 sysreg ", nm))
		} else {
			return alCons(true, alHead(info))
		}
	}
}

// Validates a list of `i64` expressions left-to-right, threading analysis state `st`.
// local
func xalAsCheckI64List(xs []any, env map[string]AlSym, ctx []any, st []any) XalRespair {
	if (xs == nil) {
		return alCons(true, st)
	} else {
		return xalLetOk(
			(st1(xalAsCheckExpr(alHead(xs), alSym("i64"), env, ctx, st)))(),
			xalAsCheckI64List(alTail(xs), env, ctx, st1),
		)
	}
}

// Validates a list of `bool` expressions left-to-right, threading analysis state `st`.
// local
func xalAsCheckBoolList(xs []any, env map[string]AlSym, ctx []any, st []any) XalRespair {
	if (xs == nil) {
		return alCons(true, st)
	} else {
		return xalLetOk(
			(st1(xalAsCheckExpr(alHead(xs), alSym("bool"), env, ctx, st)))(),
			xalAsCheckBoolList(alTail(xs), env, ctx, st1),
		)
	}
}

// Validates `(call-leaf callee arg...)` arguments, aliasing rules, ISR rules, and propagates slice kinds & io.
// local
func xalAsCheckCallArgs(args []any, cparams [][]any, cskinds map[string]int64, env map[string]AlSym, ctx []any, seen map[string]bool, st []any) XalRespair {
	if ((args == nil) && (cparams == nil)) {
		return alCons(true, st)
	} else if ((args == nil) || (cparams == nil)) {
		return alCons(nil, "Alien-S: call-leaf argument count mismatch")
	} else {
		a := alHead(args)
		cp := alHead(cparams)
		pnm := alAt(cp, 0)
		pk := alAt(cp, 1)
		if alEq(pk, alSym("i64")) {
			return xalLetOk(
				(st1(xalAsCheckExpr(a, alSym("i64"), env, ctx, st)))(),
				xalAsCheckCallArgs(alTail(args), alTail(cparams), cskinds, env, ctx, seen, st1),
			)
		} else {
			isMut := alEq(pk, alSym("slice-mut"))
			return xalLetOk(
				(snm(xalAsCheckSliceArg(a, env, isMut)))(),
				func() any {
					if (alHas(seen, snm) && (alTruthy(isMut) || alTruthy(seen[snm]))) {
						return alCons(nil, alCat("Alien-S: call-leaf passes same slice twice with mutable access: ", snm))
					} else {
						ckind := alMapGetOr(cskinds, pnm, 0)
						seen1 := alPut(seen, snm, alOr(isMut, func() any { return alMapGetOr(seen, snm, nil) }))
						return xalLetOk(
							(st1(xalAsMarkSlice(st, snm, ckind)))(),
							xalAsCheckCallArgs(alTail(args), alTail(cparams), cskinds, env, ctx, seen1, st1),
						)
					}
				}(),
			)
		}
	}
}

// Validates a `(call-leaf callee arg...)` expression against already-analyzed callees in `ctx`.
// local
func xalAsCheckCallLeaf(x []any, env map[string]AlSym, ctx []any, st []any) XalRespair {
	standaloneP := alAt(ctx, 0)
	analyzed := alAt(ctx, 4)
	callerIsr := alAt(ctx, 5)
	if alTruthy(standaloneP) {
		return alCons(nil, "Alien-S: call-leaf is not allowed in --standalone-leaves mode")
	} else {
		return xalLetOk(
			(cnm(xalAsValidName(nth(1, x))))(),
			func() any {
				if (!(alHas(analyzed, cnm))) {
					return alCons(nil, alCat("Alien-S: unknown call-leaf callee ", cnm))
				} else {
					cal := alGet(analyzed, cnm)
					cparams := alAt(cal, 1)
					cisr := alAt(cal, 2)
					cio := alAt(cal, 4)
					csk := alAt(cal, 5)
					if (alTruthy(callerIsr) && (!alTruthy(cisr))) {
						return alCons(nil, alCat("Alien-S: ISR leaf cannot call non-ISR leaf ", cnm))
					} else {
						return xalLetOk(
							(st1(xalAsCheckCallArgs(alTail(alTail(x)), cparams, csk, env, ctx, map[any]any{}, st)))(),
							alCons(true, xalAsMarkIo(st1, cio, nil)),
						)
					}
				}
			}(),
		)
	}
}

// Validates a Typed Alien-S slice read, field-get, atomic read/rmw, or MMIO load expression.
// local
func xalAsCheckMemExpr(x []any, op AlSym, n int64, env map[string]AlSym, ctx []any, st []any) XalRespair {
	smap := alAt(ctx, 1)
	mmioModel := alAt(ctx, 2)
	isaOracle := alAt(ctx, 3)
	modelUnchk := alAt(ctx, 6)
	if (alEq(op, alSym("len")) && (n == 2)) {
		return xalLetOk((_snm(xalAsCheckSliceArg(nth(1, x), env, nil)))(), alCons(true, st))
	} else if (alEq(op, alSym("at-unchecked")) && (n == 3)) {
		if (!alTruthy(modelUnchk)) {
			return alCons(nil, "Alien-S: at-unchecked fails closed without --model-unchecked-as-checked")
		} else {
			return xalLetOk(
				(snm(xalAsCheckSliceArg(nth(1, x), env, nil)))(
					st1(xalAsCheckExpr(nth(2, x), alSym("i64"), env, ctx, st)),
					st2(xalAsMarkSlice(st1, snm, 1)),
				),
				alCons(true, xalAsMarkUnchk(st2)),
			)
		}
	} else if ((alEq(op, alSym("at")) ||
			alEq(op, alSym("load-u16")) ||
			alEq(op, alSym("load-u32")) ||
			alEq(op, alSym("load-u64")) ||
			alEq(op, alSym("atomic-load-acq-u64"))) &&
		(n == 3)) {
		return xalLetOk(
			(snm(xalAsCheckSliceArg(nth(1, x), env, nil)))(st1(xalAsCheckExpr(nth(2, x), alSym("i64"), env, ctx, st))),
			xalAsMarkSlice(st1, snm, 1),
		)
	} else if (alEq(op, alSym("atomic-xadd-u64!")) && (n == 4)) {
		return xalLetOk(
			(snm(xalAsCheckSliceArg(nth(1, x), env, true)))(st1(xalAsCheckI64List([]any{nth(2, x), nth(3, x)}, env, ctx, st))),
			xalAsMarkSlice(st1, snm, 1),
		)
	} else if (alEq(op, alSym("atomic-cas-u64!")) && (n == 5)) {
		return xalLetOk(
			(snm(xalAsCheckSliceArg(nth(1, x), env, true)))(st1(xalAsCheckI64List([]any{nth(2, x), nth(3, x), nth(4, x)}, env, ctx, st))),
			xalAsMarkSlice(st1, snm, 1),
		)
	} else if ((alEq(op, alSym("mmio-load-u8")) ||
			alEq(op, alSym("mmio-load-u16")) ||
			alEq(op, alSym("mmio-load-u32")) ||
			alEq(op, alSym("mmio-load-u64"))) &&
		(n == 3)) {
		return xalLetOk(
			(snm(xalAsCheckSliceArg(nth(1, x), env, nil)))(
				st1(xalAsCheckExpr(nth(2, x), alSym("i64"), env, ctx, st)),
				st2(xalAsMarkSlice(st1, snm, 2)),
			),
			alCons(true, xalAsMarkIo(st2, xalAsIoActiveP(op, mmioModel, isaOracle), nil)),
		)
	} else if (alEq(op, alSym("field-get")) && (n == 5)) {
		if alTruthy(alAt(ctx, 0)) {
			return alCons(nil, "Alien-S: field-get is not allowed in --standalone-leaves mode")
		} else {
			return xalLetOk(
				(snm(xalAsValidName(nth(1, x))))(
					fnm(xalAsValidName(nth(2, x))),
					slnm(xalAsCheckSliceArg(nth(3, x), env, nil)),
				),
				func() any {
					if (!(alHas(smap, snm))) {
						return alCons(nil, alCat("Alien-S: unknown struct-layout ", snm))
					} else if (!(alHas(alAt(alGet(smap, snm), 5), fnm))) {
						return alCons(nil, alCat("Alien-S: unknown field ", fnm, " in ", snm))
					} else {
						return xalLetOk(
							(st1(xalAsCheckExpr(nth(4, x), alSym("i64"), env, ctx, st)))(),
							xalAsMarkSlice(st1, slnm, 1),
						)
					}
				}(),
			)
		}
	} else {
		return alCons(nil, alCat("Alien-S: unsupported memory expression ", alStr(op)))
	}
}

// Validates an expression against expected type `want` (`'i64` or `'bool`) and threads slice/io analysis state.
// local
func xalAsCheckExpr(x any, want AlSym, env map[string]AlSym, ctx []any, st []any) XalRespair {
	if f64p(x) {
		return alCons(nil, "Alien-S: f64 literals are not supported")
	} else if numberp(x) {
		if (!(alEq(want, alSym("i64")))) {
			return alCons(nil, "Alien-S: expected bool expression, got integer literal")
		} else if ((x < -9223372036854775808) || (x > 9223372036854775807)) {
			return alCons(nil, "Alien-S: i64 literal out of range")
		} else {
			return alCons(true, st)
		}
	} else if symbolp(x) {
		return xalLetOk(
			(b(xalAsEnvGet(x, env)))(),
			func() any {
				if (!(alEq(alTail(b), alSym("i64")))) {
					return alCons(nil, "Alien-S: a slice is not a scalar; use len or at")
				} else if (!(alEq(want, alSym("i64")))) {
					return alCons(nil, "Alien-S: expected bool expression, got i64")
				} else {
					return alCons(true, st)
				}
			}(),
		)
	} else if (!(pairp(x) && alTruthy(xalProperListP(x)) && symbolp(alHead(x)))) {
		return alCons(nil, "Alien-S: invalid expression form")
	} else {
		return xalAsCheckExprForm(x, alHead(x), xalProperListLen(x), want, env, ctx, st)
	}
}

// Dispatches compound expression validation by operator head.
// local
func xalAsCheckExprForm(x []any, op AlSym, n int64, want AlSym, env map[string]AlSym, ctx []any, st []any) XalRespair {
	if (alEq(op, alSym("and")) || alEq(op, alSym("or"))) {
		if ((!(alEq(want, alSym("bool")))) || (n < 2)) {
			return alCons(nil, "Alien-S: and/or require bool context and >= 1 operand")
		} else {
			return xalAsCheckBoolList(alTail(x), env, ctx, st)
		}
	} else if alEq(op, alSym("not")) {
		if ((!(alEq(want, alSym("bool")))) || (!(n == 2))) {
			return alCons(nil, "Alien-S: not requires bool context and 1 operand")
		} else {
			return xalAsCheckExpr(nth(1, x), alSym("bool"), env, ctx, st)
		}
	} else if (alEq(op, alSym("=")) ||
		alEq(op, alSym("!=")) ||
		alEq(op, alSym("<")) ||
		alEq(op, alSym("<=")) ||
		alEq(op, alSym(">")) ||
		alEq(op, alSym(">=")) ||
		alEq(op, alSym("u<")) ||
		alEq(op, alSym("u<=")) ||
		alEq(op, alSym("u>")) ||
		alEq(op, alSym("u>="))) {
		if ((!(alEq(want, alSym("bool")))) || (!(n == 3))) {
			return alCons(nil, alCat("Alien-S: comparison ", alStr(op), " requires bool context and 2 operands"))
		} else {
			return xalAsCheckI64List([]any{nth(1, x), nth(2, x)}, env, ctx, st)
		}
	} else if (!(alEq(want, alSym("i64")))) {
		return alCons(nil, alCat("Alien-S: expected bool expression, got i64 form ", alStr(op)))
	} else if (alEq(op, alSym("+")) ||
		alEq(op, alSym("-")) ||
		alEq(op, alSym("*")) ||
		alEq(op, alSym("umulh")) ||
		alEq(op, alSym("mulh")) ||
		alEq(op, alSym("bit-and")) ||
		alEq(op, alSym("bit-or")) ||
		alEq(op, alSym("bit-xor")) ||
		alEq(op, alSym("shl")) ||
		alEq(op, alSym("shr")) ||
		alEq(op, alSym("sar"))) {
		if (!(n == 3)) {
			return alCons(nil, alCat("Alien-S: binary op ", alStr(op), " requires 2 operands"))
		} else {
			return xalAsCheckI64List([]any{nth(1, x), nth(2, x)}, env, ctx, st)
		}
	} else if (alEq(op, alSym("ctz")) ||
		alEq(op, alSym("clz")) ||
		alEq(op, alSym("popcnt")) ||
		alEq(op, alSym("popcnt-swar")) ||
		alEq(op, alSym("bswap64")) ||
		alEq(op, alSym("neg")) ||
		alEq(op, alSym("bit-not"))) {
		if (!(n == 2)) {
			return alCons(nil, alCat("Alien-S: unary op ", alStr(op), " requires 1 operand"))
		} else if (alEq(op, alSym("popcnt")) && alTruthy(alAt(ctx, 5))) {
			return alCons(nil, "Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves")
		} else {
			return xalAsCheckExpr(nth(1, x), alSym("i64"), env, ctx, st)
		}
	} else if alEq(op, alSym("if")) {
		if (!(n == 4)) {
			return alCons(nil, "Alien-S: expression if requires (if cond then else)")
		} else {
			return xalLetOk(
				(st1(xalAsCheckExpr(nth(1, x), alSym("bool"), env, ctx, st)))(st2(xalAsCheckExpr(nth(2, x), alSym("i64"), env, ctx, st1))),
				xalAsCheckExpr(nth(3, x), alSym("i64"), env, ctx, st2),
			)
		}
	} else if (alEq(op, alSym("sizeof")) && (n == 2)) {
		if alTruthy(alAt(ctx, 0)) {
			return alCons(nil, "Alien-S: sizeof is not allowed in --standalone-leaves mode")
		} else {
			return xalLetOk(
				(snm(xalAsValidName(nth(1, x))))(),
				func() any { if alHas(alAt(ctx, 1), snm) { return alCons(true, st) }; return alCons(nil, alCat("Alien-S: unknown struct-layout ", snm)) }(),
			)
		}
	} else if (alEq(op, alSym("offsetof")) && (n == 3)) {
		if alTruthy(alAt(ctx, 0)) {
			return alCons(nil, "Alien-S: offsetof is not allowed in --standalone-leaves mode")
		} else {
			return xalLetOk(
				(snm(xalAsValidName(nth(1, x))))(fnm(xalAsValidName(nth(2, x)))),
				func() any {
					if (!(alHas(alAt(ctx, 1), snm))) {
						return alCons(nil, alCat("Alien-S: unknown struct-layout ", snm))
					} else if (!(alHas(alAt(alGet(alAt(ctx, 1), snm), 5), fnm))) {
						return alCons(nil, alCat("Alien-S: unknown field ", fnm, " in ", snm))
					} else {
						return alCons(true, st)
					}
				}(),
			)
		}
	} else if (alEq(op, alSym("call-leaf")) && (n >= 2)) {
		return xalAsCheckCallLeaf(x, env, ctx, st)
	} else if (!(xalAsIsaInfo(op) == nil)) {
		return xalAsCheckIsaExpr(x, op, n, env, ctx, st)
	} else {
		return xalAsCheckMemExpr(x, op, n, env, ctx, st)
	}
}

// Validates a single-value ISA intrinsic expression (`a64-mrs`, `x64-in*`, `x64-rdmsr`, `x64-rdtsc`).
// local
func xalAsCheckIsaExpr(x []any, op AlSym, n int64, env map[string]AlSym, ctx []any, st []any) XalRespair {
	return xalLetOk(
		(info(xalAsCheckIsaOp(op, alSym("expr"), alAt(ctx, 3))))(),
		func() any {
			nargs := nth(2, info)
			if (!(alWrap((n - 1)) == nargs)) {
				return alCons(nil, alCat("Alien-S: wrong operand count for ", alStr(op)))
			} else if alEq(op, alSym("a64-mrs")) {
				return xalLetOk((_sr(xalAsCheckSysreg(nth(1, x), "r")))(), alCons(true, xalAsMarkIo(st, true, true)))
			} else {
				return xalLetOk(
					(st1(xalAsCheckI64List(alTail(x), env, ctx, st)))(),
					alCons(true, xalAsMarkIo(st1, true, true)),
				)
			}
		}(),
	)
}

// Validates parallel `let` bindings in `outer-env` (rejecting duplicates) and returns `(cons body-env st)`.
// local
func xalAsCheckLetBinds(bs []any, outer map[string]AlSym, benv map[string]AlSym, seen map[string]bool, ctx []any, st []any) XalRespair {
	if (bs == nil) {
		return alCons(true, alCons(benv, st))
	} else {
		b := alHead(bs)
		if (!(pairp(b) &&
			alTruthy(xalProperListP(b)) &&
			(xalProperListLen(b) == 3) &&
			alEq(nth(1, b), alSym("i64")))) {
			return alCons(nil, "Alien-S: expected (name i64 initializer)")
		} else {
			return xalLetOk(
				nm(xalAsValidName(alHead(b)))(),
				func() any {
					if alHas(seen, nm) {
						return alCons(nil, alCat("Alien-S: duplicate let binding ", nm))
					} else {
						return xalLetOk(
							(st1(xalAsCheckExpr(nth(2, b), alSym("i64"), outer, ctx, st)))(),
							xalAsCheckLetBinds(
								alTail(bs),
								outer,
								alPut(benv, nm, alSym("i64")),
								alPut(seen, nm, true),
								ctx,
								st1,
							),
						)
					}
				}(),
			)
		}
	}
}

// Validates sequential `let*` bindings and returns `(cons body-env st)`.
// local
func xalAsCheckLetstarBinds(bs []any, env map[string]AlSym, ctx []any, st []any) XalRespair {
	if (bs == nil) {
		return alCons(true, alCons(env, st))
	} else {
		b := alHead(bs)
		if (!(pairp(b) &&
			alTruthy(xalProperListP(b)) &&
			(xalProperListLen(b) == 3) &&
			alEq(nth(1, b), alSym("i64")))) {
			return alCons(nil, "Alien-S: expected (name i64 initializer)")
		} else {
			return xalLetOk(
				nm(xalAsValidName(alHead(b)))(st1(xalAsCheckExpr(nth(2, b), alSym("i64"), env, ctx, st))),
				xalAsCheckLetstarBinds(alTail(bs), alPut(env, nm, alSym("i64")), ctx, st1),
			)
		}
	}
}

// Validates `(let-mv ((nm i64) ...) <mv-isa> body...)` bindings and multi-value ISA form.
// local
func xalAsCheckMvBinds(bs []any, env map[string]AlSym, seen map[string]bool) XalRespair {
	if (bs == nil) {
		return alCons(true, env)
	} else {
		b := alHead(bs)
		if (!(pairp(b) &&
			alTruthy(xalProperListP(b)) &&
			(xalProperListLen(b) == 2) &&
			alEq(nth(1, b), alSym("i64")))) {
			return alCons(nil, "Alien-S: let-mv binding must be (name i64)")
		} else {
			return xalLetOk(
				nm(xalAsValidName(alHead(b)))(),
				func() any { if alHas(seen, nm) { return alCons(nil, alCat("Alien-S: duplicate let-mv binding ", nm)) }; return xalAsCheckMvBinds(alTail(bs), alPut(env, nm, alSym("i64")), alPut(seen, nm, true)) }(),
			)
		}
	}
}

// Validates a void ISA statement (`a64-msr!`, `x64-out*!`, `x64-wrmsr!`, barriers, cache ops).
// local
func xalAsCheckIsaStmt(x []any, op AlSym, n int64, env map[string]AlSym, ctx []any, st []any) XalRespair {
	return xalLetOk(
		(info(xalAsCheckIsaOp(op, alSym("stmt"), alAt(ctx, 3))))(),
		func() any {
			nargs := nth(2, info)
			if (!(alWrap((n - 1)) == nargs)) {
				return alCons(nil, alCat("Alien-S: wrong operand count for ", alStr(op)))
			} else if alEq(op, alSym("a64-msr!")) {
				return xalLetOk(
					(_sr(xalAsCheckSysreg(nth(1, x), "w")))(st1(xalAsCheckExpr(nth(2, x), alSym("i64"), env, ctx, st))),
					alCons(true, alCons(nil, xalAsMarkIo(st1, true, true))),
				)
			} else {
				return xalLetOk(
					(st1(xalAsCheckI64List(alTail(x), env, ctx, st)))(),
					alCons(true, alCons(nil, xalAsMarkIo(st1, true, true))),
				)
			}
		}(),
	)
}

// Validates a statement list, returning `(cons always-returns-p st)`.
// local
func xalAsCheckStmts(xs []any, env map[string]AlSym, ctx []any, inLoop bool, retP bool, st []any) XalRespair {
	if (xs == nil) {
		return alCons(true, alCons(retP, st))
	} else {
		return xalLetOk(
			(r(xalAsCheckStmt(alHead(xs), env, ctx, inLoop, st)))(),
			xalAsCheckStmts(
				alTail(xs),
				env,
				ctx,
				inLoop,
				alOr(retP, func() any { return alHead(r) }),
				alTail(r),
			),
		)
	}
}

// Validates a memory-write, atomic, or fence statement, returning `(cons nil st)`.
// local
func xalAsCheckMemStmt(x []any, op AlSym, n int64, env map[string]AlSym, ctx []any, st []any) XalRespair {
	smap := alAt(ctx, 1)
	mmioModel := alAt(ctx, 2)
	isaOracle := alAt(ctx, 3)
	if ((alEq(op, alSym("put!")) ||
			alEq(op, alSym("put-u16!")) ||
			alEq(op, alSym("put-u32!")) ||
			alEq(op, alSym("put-u64!")) ||
			alEq(op, alSym("atomic-store-rel-u64!")) ||
			alEq(op, alSym("atomic-xadd-u64!"))) &&
		(n == 4)) {
		return xalLetOk(
			(snm(xalAsCheckSliceArg(nth(1, x), env, true)))(
				st1(xalAsCheckI64List([]any{nth(2, x), nth(3, x)}, env, ctx, st)),
				st2(xalAsMarkSlice(st1, snm, 1)),
			),
			alCons(true, alCons(nil, st2)),
		)
	} else if (alEq(op, alSym("atomic-cas-u64!")) && (n == 5)) {
		return xalLetOk(
			(snm(xalAsCheckSliceArg(nth(1, x), env, true)))(
				st1(xalAsCheckI64List([]any{nth(2, x), nth(3, x), nth(4, x)}, env, ctx, st)),
				st2(xalAsMarkSlice(st1, snm, 1)),
			),
			alCons(true, alCons(nil, st2)),
		)
	} else if ((alEq(op, alSym("mmio-put-u8!")) ||
			alEq(op, alSym("mmio-put-u16!")) ||
			alEq(op, alSym("mmio-put-u32!")) ||
			alEq(op, alSym("mmio-put-u64!"))) &&
		(n == 4)) {
		return xalLetOk(
			(snm(xalAsCheckSliceArg(nth(1, x), env, true)))(
				st1(xalAsCheckI64List([]any{nth(2, x), nth(3, x)}, env, ctx, st)),
				st2(xalAsMarkSlice(st1, snm, 2)),
			),
			alCons(true, alCons(nil, xalAsMarkIo(st2, xalAsIoActiveP(op, mmioModel, isaOracle), nil))),
		)
	} else if ((alEq(op, alSym("fence-acq")) || alEq(op, alSym("fence-rel")) || alEq(op, alSym("fence-seq"))) &&
		(n == 1)) {
		return alCons(true, alCons(nil, xalAsMarkIo(st, xalAsIoActiveP(op, mmioModel, isaOracle), nil)))
	} else if (alEq(op, alSym("field-put!")) && (n == 6)) {
		if alTruthy(alAt(ctx, 0)) {
			return alCons(nil, "Alien-S: field-put! is not allowed in --standalone-leaves mode")
		} else {
			return xalLetOk(
				(snm(xalAsValidName(nth(1, x))))(
					fnm(xalAsValidName(nth(2, x))),
					slnm(xalAsCheckSliceArg(nth(3, x), env, true)),
				),
				func() any {
					if (!(alHas(smap, snm))) {
						return alCons(nil, alCat("Alien-S: unknown struct-layout ", snm))
					} else if (!(alHas(alAt(alGet(smap, snm), 5), fnm))) {
						return alCons(nil, alCat("Alien-S: unknown field ", fnm, " in ", snm))
					} else {
						return xalLetOk(
							(st1(xalAsCheckI64List([]any{nth(4, x), nth(5, x)}, env, ctx, st)))(st2(xalAsMarkSlice(st1, slnm, 1))),
							alCons(true, alCons(nil, st2)),
						)
					}
				}(),
			)
		}
	} else {
		return alCons(nil, alCat("Alien-S: unsupported statement ", alStr(op)))
	}
}

// Validates one Typed Alien-S statement, returning `(cons always-returns-p st)`.
// local
func xalAsCheckStmt(x any, env map[string]AlSym, ctx []any, inLoop bool, st []any) XalRespair {
	if (!(pairp(x) && alTruthy(xalProperListP(x)) && symbolp(alHead(x)))) {
		return alCons(nil, "Alien-S: expected a statement")
	} else {
		op := alHead(x)
		n := xalProperListLen(x)
		if (alEq(op, alSym("return")) && (n == 2)) {
			return xalLetOk(
				(st1(xalAsCheckExpr(nth(1, x), alSym("i64"), env, ctx, st)))(),
				alCons(true, alCons(true, st1)),
			)
		} else if (alEq(op, alSym("set!")) && (n == 3)) {
			return xalLetOk(
				(b(xalAsEnvGet(nth(1, x), env)))(),
				func() any {
					if (!(alEq(alTail(b), alSym("i64")))) {
						return alCons(nil, "Alien-S: slice parameters cannot be assigned")
					} else {
						return xalLetOk(
							(st1(xalAsCheckExpr(nth(2, x), alSym("i64"), env, ctx, st)))(),
							alCons(true, alCons(nil, st1)),
						)
					}
				}(),
			)
		} else if (alEq(op, alSym("break")) && (n == 1)) {
			if alTruthy(inLoop) {
				return alCons(true, alCons(nil, st))
			} else {
				return alCons(nil, "Alien-S: break outside while")
			}
		} else if (alEq(op, alSym("let")) && (n >= 3) && alTruthy(xalProperListP(nth(1, x)))) {
			return xalLetOk(
				(br(xalAsCheckLetBinds(nth(1, x), env, env, map[any]any{}, ctx, st)))(),
				xalAsCheckStmts(alTail(alTail(x)), alHead(br), ctx, inLoop, nil, alTail(br)),
			)
		} else if (alEq(op, alSym("let*")) && (n >= 3) && alTruthy(xalProperListP(nth(1, x)))) {
			return xalLetOk(
				(br(xalAsCheckLetstarBinds(nth(1, x), env, ctx, st)))(),
				xalAsCheckStmts(alTail(alTail(x)), alHead(br), ctx, inLoop, nil, alTail(br)),
			)
		} else if (alEq(op, alSym("let-mv")) && (n >= 4) && alTruthy(xalProperListP(nth(1, x)))) {
			mve := nth(2, x)
			if (!(pairp(mve) && alTruthy(xalProperListP(mve)) && symbolp(alHead(mve)))) {
				return alCons(nil, "Alien-S: let-mv expects a multi-value ISA intrinsic")
			} else {
				return xalLetOk(
					(info(xalAsCheckIsaOp(alHead(mve), alSym("mv"), alAt(ctx, 3))))(),
					func() any {
						if (!(alWrap((xalProperListLen(mve) - 1)) == nth(2, info))) {
							return alCons(nil, alCat("Alien-S: wrong operand count for ", alStr(alHead(mve))))
						} else if (!(xalProperListLen(nth(1, x)) == nth(3, info))) {
							return alCons(nil, alCat("Alien-S: wrong let-mv binding count for ", alStr(alHead(mve))))
						} else {
							return xalLetOk(
								(st1(xalAsCheckI64List(alTail(mve), env, ctx, st)))(benv(xalAsCheckMvBinds(nth(1, x), env, map[any]any{}))),
								xalAsCheckStmts(alTail(alTail(alTail(x))), benv, ctx, inLoop, nil, xalAsMarkIo(st1, true, true)),
							)
						}
					}(),
				)
			}
		} else if (alEq(op, alSym("if")) && ((n == 3) || (n == 4))) {
			return xalLetOk(
				(st1(xalAsCheckExpr(nth(1, x), alSym("bool"), env, ctx, st)))(rt(xalAsCheckStmt(nth(2, x), env, ctx, inLoop, st1))),
				func() any {
					if (n == 4) {
						return xalLetOk(
							(re(xalAsCheckStmt(nth(3, x), env, ctx, inLoop, alTail(rt))))(),
							alCons(true, alCons(alAnd(alHead(rt), func() any { return alHead(re) }), alTail(re))),
						)
					} else {
						return alCons(true, alCons(nil, alTail(rt)))
					}
				}(),
			)
		} else if (alEq(op, alSym("while")) && (n >= 3)) {
			return xalLetOk(
				(st1(xalAsCheckExpr(nth(1, x), alSym("bool"), env, ctx, st)))(rb(xalAsCheckStmts(alTail(alTail(x)), env, ctx, true, nil, st1))),
				alCons(true, alCons(nil, alTail(rb))),
			)
		} else if alEq(op, alSym("progn")) {
			return xalAsCheckStmts(alTail(x), env, ctx, inLoop, nil, st)
		} else if (!(xalAsIsaInfo(op) == nil)) {
			return xalAsCheckIsaStmt(x, op, n, env, ctx, st)
		} else {
			return xalAsCheckMemStmt(x, op, n, env, ctx, st)
		}
	}
}

// Seeds the initial lexical env map from a leaf's parameter vector list.
// local
func xalAsSeedEnv(params [][]any, env map[string]AlSym) map[string]AlSym {
	if (params == nil) {
		return env
	} else {
		return xalAsSeedEnv(alTail(params), alPut(env, alAt(alHead(params), 0), alAt(alHead(params), 1)))
	}
}

// Computes the ordered MutState slot list `M(f)` for a leaf given its slice partition and `uses-io` flag.
// local
func xalAsBuildMutSlots(params [][]any, skinds map[string]int64, mmioModel string, usesIo bool, acc []struct{ Head string; Tail AlSym }) []struct{ Head string; Tail AlSym } {
	if (params == nil) {
		return reverse(func() any { if alTruthy(usesIo) { return alCons(alCons("io", alSym("io")), acc) }; return acc }())
	} else {
		p := alHead(params)
		pnm := alAt(p, 0)
		pk := alAt(p, 1)
		sk := alMapGetOr(skinds, pnm, 0)
		inMut := (alEq(pk, alSym("slice-mut")) && ((sk == 1) || ((sk == 2) && alEqual(mmioModel, "ram"))))
		return xalAsBuildMutSlots(
			alTail(params),
			skinds,
			mmioModel,
			usesIo,
			func() any { if alTruthy(inMut) { return alCons(alCons(pnm, alSym("slice")), acc) }; return acc }(),
		)
	}
}

// Analyzes all leaves in topological order (callees first), enforcing fallthrough and RAM-vs-MMIO partition.
// local
func xalAsAnalyzeLeaves(order []string, lmap map[string][]any, smap map[string][]any, cfg map[string]any, analyzed map[string][]any, acc [][]any, anyUnchk bool) XalRespair {
	if (order == nil) {
		return alCons(true, []any{reverse(acc), analyzed, anyUnchk})
	} else {
		nm := alHead(order)
		raw := lmap[nm]
		params := alAt(raw, 1)
		isrP := alAt(raw, 2)
		body := alAt(raw, 3)
		env0 := xalAsSeedEnv(params, map[any]any{})
		standaloneP := alMapGetOr(cfg, "standalone-leaves", nil)
		mmioModel := alMapGetOr(cfg, "mmio-model", "trace")
		isaOracle := alMapGetOr(cfg, "isa-oracle", nil)
		modelUnchk := alMapGetOr(cfg, "model-unchecked", nil)
		ctx := []any{standaloneP, smap, mmioModel, isaOracle, analyzed, isrP, modelUnchk}
		st0 := []any{map[any]any{}, nil, nil, nil}
		return xalLetOk(
			(res(xalAsCheckStmts(body, env0, ctx, nil, nil, st0)))(),
			func() any {
				if (!alTruthy(alHead(res))) {
					return alCons(nil, alCat("Alien-S: missing return in non-void leaf ", nm))
				} else {
					stf := alTail(res)
					skinds := alAt(stf, 0)
					usesIo := alAt(stf, 1)
					privP := alAt(stf, 2)
					unchkP := alAt(stf, 3)
					mslots := xalAsBuildMutSlots(params, skinds, mmioModel, usesIo, nil)
					lrec := []any{nm, params, isrP, body, usesIo, skinds, mslots, privP, unchkP}
					return xalAsAnalyzeLeaves(
						alTail(order),
						lmap,
						smap,
						cfg,
						alPut(analyzed, nm, lrec),
						alCons(lrec, acc),
						alOr(anyUnchk, func() any { return unchkP }),
					)
				}
			}(),
		)
	}
}

// Extracts ordered leaf names from the scanned raw leaf list.
// local
func xalAsRawLeafNames(llist [][]any, acc []string) []string {
	if (llist == nil) {
		return reverse(acc)
	} else {
		return xalAsRawLeafNames(alTail(llist), alCons(alAt(alHead(llist), 0), acc))
	}
}

// Collects analyzed leaf records in exact `order` from `analyzed` map and reports whether any kept leaf uses `at-unchecked`.
// local
func xalAsSelectLeaves(order []string, analyzed map[string][]any, acc [][]any, kmap map[string][]any, anyU bool) []any {
	if (order == nil) {
		return []any{reverse(acc), kmap, anyU}
	} else {
		nm := alHead(order)
		lrec := analyzed[nm]
		return xalAsSelectLeaves(
			alTail(order),
			analyzed,
			alCons(lrec, acc),
			alPut(kmap, nm, lrec),
			alOr(anyU, func() any { return alAt(lrec, 8) }),
		)
	}
}

// Parses, validates ALL module leaves first, then shakes (`--roots`) and returns the analyzed Typed Alien-S module.
func xalAsAnalyzeModule(forms []any, cfg map[string]any) XalRespair {
	if alTruthy(xalHasF64P(forms)) {
		return alCons(nil, "Alien-S: f64 literals are not supported")
	} else if alTruthy(xalHasNonUtf8P(forms)) {
		return alCons(nil, "Alien-S: non-UTF-8 strings or symbols are not supported")
	} else {
		standaloneP := alMapGetOr(cfg, "standalone-leaves", nil)
		roots := alMapGetOr(cfg, "roots", nil)
		return xalLetOk(
			(sc(xalAsScanForms(forms, standaloneP, nil, map[any]any{}, nil, map[any]any{}, map[any]any{})))(),
			func() any {
				slist := alAt(sc, 0)
				smap := alAt(sc, 1)
				llist := alAt(sc, 2)
				lmap := alAt(sc, 3)
				deps := xalAsBuildDepMaps(llist, map[any]any{}, map[any]any{})
				edges := alHead(deps)
				srefs := alTail(deps)
				allNames := xalAsRawLeafNames(llist, nil)
				if (allNames == nil) {
					return alCons(nil, "Alien-S: module contains no leaf definitions")
				} else {
					return xalLetOk(
						(fullOrder(xalAsTopoOrder(allNames, edges, lmap, map[any]any{}, nil)))(fullAres(xalAsAnalyzeLeaves(fullOrder, lmap, smap, cfg, map[any]any{}, nil, nil))),
						func() any {
							if (roots == nil) {
								return alCons(true, []any{slist, smap, alAt(fullAres, 0), alAt(fullAres, 1), alAt(fullAres, 2)})
							} else {
								return xalLetOk(
									(keptOrder(xalAsTopoOrder(roots, edges, lmap, map[any]any{}, nil)))(),
									func() any {
										keptSlist := xalAsFilterStructs(slist, xalAsUnionStructRefs(keptOrder, srefs, map[any]any{}), nil)
										keptSmap := xalAsStructsToMap(keptSlist, map[any]any{})
										sel := xalAsSelectLeaves(keptOrder, alAt(fullAres, 1), nil, map[any]any{}, nil)
										return alCons(true, []any{keptSlist, keptSmap, alAt(sel, 0), alAt(sel, 1), alAt(sel, 2)})
									}(),
								)
							}
						}(),
					)
				}
			}(),
		)
	}
}

// Indexes a list of struct records into a name-to-record map.
// local
func xalAsStructsToMap(slist [][]any, acc map[string][]any) map[string][]any {
	if (slist == nil) {
		return acc
	} else {
		return xalAsStructsToMap(alTail(slist), alPut(acc, alAt(alHead(slist), 0), alHead(slist)))
	}
}

