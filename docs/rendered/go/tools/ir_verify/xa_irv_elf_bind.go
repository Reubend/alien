// [Alien pure view (go) | 26 fns, 0 structs | 3 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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

// Read a small unsigned ELF field after its enclosing header has been bounds checked.
// local
func xavElfLe(s string, off int64, n int64, i int64, acc int64) int64 {
	if (i == n) {
		return acc
	} else {
		return xavElfLe(
			s,
			off,
			n,
			alWrap((i + 1)),
			(acc | alWrap(alShl(alAt(s, alWrap((off + i))), alWrap((8 * i))))),
		)
	}
}

// Read an ELF64 address or size restricted to 32 bits, without truncating hostile high words.
// local
func xavElfSmall64(s string, off int64) int64 {
	if (xavElfLe(s, alWrap((off + 4)), 4, 0, 0) == 0) {
		return xavElfLe(s, off, 4, 0, 0)
	} else {
		return -1
	}
}

// Check a canonical PT_LOAD at program header `ph` whose file part `filesz` is bounded by the actual file length and
// whose memory image `memsz` (BSS included) is at least as large.
// local
func xavElfLoad2P(s string, ph int64, flags int64, off int64, filesz int64, memsz int64) bool {
	addr := alWrap((4194304 + off))
	return ((off >= 0) &&
		(filesz >= 0) &&
		(memsz >= filesz) &&
		(off <= alLen(s)) &&
		(filesz <= alWrap((alLen(s) - off))) &&
		(xavElfLe(s, ph, 4, 0, 0) == 1) &&
		(xavElfLe(s, alWrap((ph + 4)), 4, 0, 0) == flags) &&
		(xavElfSmall64(s, alWrap((ph + 8))) == off) &&
		(xavElfSmall64(s, alWrap((ph + 16))) == addr) &&
		(xavElfSmall64(s, alWrap((ph + 24))) == addr) &&
		(xavElfSmall64(s, alWrap((ph + 32))) == filesz) &&
		(xavElfSmall64(s, alWrap((ph + 40))) == memsz) &&
		(xavElfSmall64(s, alWrap((ph + 48))) == 4096))
}

// Check a canonical fully file-backed PT_LOAD. Its end is bounded by the actual file length.
// local
func xavElfLoadP(s string, ph int64, flags int64, off int64, size int64) bool {
	return xavElfLoad2P(s, ph, flags, off, size, size)
}

// True for the ELF identity of the packed and linked x86-64 writers (magic, class, data, version, ET_EXEC, x86-64,
// `e_phoff = 64`, header sizes, two program headers, no section headers); `e_entry` is checked by the callers.
// local
func xavElfIdentP(s string) bool {
	return ((xavElfLe(s, 0, 4, 0, 0) == 1179403647) &&
		(xavElfLe(s, 4, 4, 0, 0) == 65794) &&
		(xavElfLe(s, 16, 4, 0, 0) == 4063234) &&
		(xavElfLe(s, 20, 4, 0, 0) == 1) &&
		(xavElfSmall64(s, 32) == 64) &&
		(xavElfSmall64(s, 40) == 0) &&
		(xavElfLe(s, 48, 4, 0, 0) == 0) &&
		(xavElfLe(s, 52, 2, 0, 0) == 64) &&
		(xavElfLe(s, 54, 2, 0, 0) == 56) &&
		(xavElfLe(s, 56, 2, 0, 0) == 2) &&
		(xavElfLe(s, 58, 4, 0, 0) == 0) &&
		(xavElfLe(s, 62, 2, 0, 0) == 0))
}

// Layout `#(text-end data-off data-filesz data-memsz entry)` of a production-linked x86-64 executable (Section 8.2 of
// the W13 design: RX load from offset 0, RW load at the next page with BSS, `e_entry` inside the code interval and
// zero padding between the loads), or a zero tuple for any other layout. Used by the W13-D `--image` binding.
func xavElfImageLayout(s string) []any {
	if (!((alLen(s) >= 192) && (alLen(s) <= 16777216) && alTruthy(xavElfIdentP(s)))) {
		return []any{0, 0, 0, 0, 0}
	} else {
		textEnd := xavElfSmall64(s, 96)
		dataOff := (alWrap((textEnd + 4095)) & -4096)
		dataFilesz := alWrap((alLen(s) - dataOff))
		dataMemsz := xavElfSmall64(s, 160)
		entry := xavElfSmall64(s, 24)
		if ((textEnd > 192) &&
			(dataFilesz >= 0) &&
			(entry >= alWrap((4194304 + 192))) &&
			(entry < alWrap((4194304 + textEnd))) &&
			alTruthy(xavElfLoad2P(s, 64, 5, 0, textEnd, textEnd)) &&
			alTruthy(xavElfLoad2P(s, 120, 6, dataOff, dataFilesz, dataMemsz)) &&
			alTruthy(xavElfZeroP(s, 8, 16)) &&
			alTruthy(xavElfZeroP(s, 176, 192)) &&
			alTruthy(xavElfZeroP(s, textEnd, dataOff))) {
			return []any{textEnd, dataOff, dataFilesz, dataMemsz, entry}
		} else {
			return []any{0, 0, 0, 0, 0}
		}
	}
}

// True when bytes `[i, end)` of `s` are all zero (the writer's padding between the two loads).
// local
func xavElfZeroP(s string, i int64, end int64) bool {
	if (i >= end) {
		return true
	} else if (alAt(s, i) == 0) {
		return xavElfZeroP(s, alWrap((i + 1)), end)
	} else {
		return nil
	}
}

// Find text end and table-data start by parsing PT_LOAD. A zero pair denotes an unsupported layout.
// local
func xavElfPackedLayout(s string) struct{ Head int64; Tail int64 } {
	if ((alLen(s) >= 4096) &&
		(alLen(s) <= 16777216) &&
		(xavElfLe(s, 0, 4, 0, 0) == 1179403647) &&
		(xavElfLe(s, 4, 4, 0, 0) == 65794) &&
		(xavElfLe(s, 16, 4, 0, 0) == 4063234) &&
		(xavElfLe(s, 20, 4, 0, 0) == 1) &&
		(xavElfSmall64(s, 24) == 4194496) &&
		(xavElfSmall64(s, 32) == 64) &&
		(xavElfSmall64(s, 40) == 0) &&
		(xavElfLe(s, 48, 4, 0, 0) == 0) &&
		(xavElfLe(s, 52, 2, 0, 0) == 64) &&
		(xavElfLe(s, 54, 2, 0, 0) == 56) &&
		(xavElfLe(s, 56, 2, 0, 0) == 2) &&
		(xavElfLe(s, 58, 4, 0, 0) == 0) &&
		(xavElfLe(s, 62, 2, 0, 0) == 0)) {
		textEnd := xavElfSmall64(s, 96)
		dataOff := (alWrap((textEnd + 4095)) & -4096)
		dataSize := alWrap((alLen(s) - dataOff))
		if ((textEnd > 192) &&
			(dataSize >= 0) &&
			((dataSize & 7) == 0) &&
			alTruthy(xavElfLoadP(s, 64, 5, 0, textEnd)) &&
			alTruthy(xavElfLoadP(s, 120, 6, dataOff, dataSize))) {
			return struct{ Head int64; Tail int64 }{Head: textEnd, Tail: dataOff}
		} else {
			return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
		}
	} else {
		return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
	}
}

// Compare the exact mapped code and ordered table bytes, then reject changes in headers or padding too.
func xavElfBindBytes(elf string, expected string) string {
	layout := xavElfPackedLayout(elf)
	want := xavElfPackedLayout(expected)
	if (alHead(layout) == 0) {
		return "unsupported ELF layout (expected closed packed x86-64 ELF)"
	} else if (!(alEqual(layout, want))) {
		return "ELF load ranges do not match re-encoded MIR"
	} else if (!(alEqual(alSub(elf, 192, alHead(layout)), alSub(expected, 192, alHead(want))))) {
		return "ELF text differs from re-encoded MIR"
	} else if (!(alEqual(alSub(elf, alTail(layout), alLen(elf)), alSub(expected, alTail(want), alLen(expected))))) {
		return "ELF jump-table data differs from the MIR manifest"
	} else if (!(alEqual(elf, expected))) {
		return "ELF headers or padding differ from the canonical encoding"
	} else {
		return ""
	}
}

// Restrict strings crossing the encoder subprocess boundary to printable ASCII (then escape quotes and backslashes).
// local
func xavElfPrintableP(s string, i int64) bool {
	if (i == alLen(s)) {
		return true
	} else {
		c := alAt(s, i)
		return ((c >= 32) && (c <= 126) && alTruthy(xavElfPrintableP(s, alWrap((i + 1)))))
	}
}

// Check operands before serializing verified instructions back into the native reader.
// local
func xavElfOperandsP(xs []any) bool {
	if (xs == nil) {
		return true
	} else {
		return ((alTruthy(integerp(alHead(xs))) ||
				(stringp(alHead(xs)) && alTruthy(xavElfPrintableP(alHead(xs), 0)))) &&
			alTruthy(xavElfOperandsP(alTail(xs))))
	}
}

// Collect code in reverse order. The synthetic entry alias must never shadow a verified code label.
// local
func xavElfTextRev(insts []any, acc []any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		if (((op == 0) && alEqual(xavI1(ins), "_start")) ||
			((op >= 46) && (op <= 50)) ||
			(!alTruthy(xavElfOperandsP(alTail(ins))))) {
			return nil
		} else {
			return xavElfTextRev(alTail(insts), alCons(ins, acc))
		}
	}
}

// Emit absolute 64-bit relocations in manifest order, including duplicated targets if present.
// local
func xavElfSlotsRev(slots []any, acc []any) []any {
	if (slots == nil) {
		return acc
	} else {
		return xavElfSlotsRev(alTail(slots), alCons([]any{47, alHead(slots)}, acc))
	}
}

// Emit only the validated table manifests, never take raw data instructions from the dump.
// local
func xavElfTablesRev(tables []any, acc []any) []any {
	if (tables == nil) {
		return acc
	} else {
		jt := alHead(tables)
		return xavElfTablesRev(alTail(tables), xavElfSlotsRev(alTail(jt), alCons([]any{0, alHead(jt)}, acc)))
	}
}

// Reject table names or targets that cannot round trip through the encoder's reader.
// local
func xavElfTableNamesP(tables []any) bool {
	return ((tables == nil) ||
		(alTruthy(xavElfOperandsP(alHead(tables))) && alTruthy(xavElfTableNamesP(alTail(tables)))))
}

// Push a block's successors onto the reachability worklist, newest first.
// local
func xavElfPushBlks(xs []any, wl []any) []any {
	if (xs == nil) {
		return wl
	} else {
		return xavElfPushBlks(alTail(xs), alCons(alHead(xs), wl))
	}
}

// Mark the blocks the entry reaches through the MIR verifier's own CFG (`cx` is
// `(vec imap bmap nb l2b llist fn-name has-jtbl jtbl-map)`), so verified jump-table arms count as reached.
// local
func xavElfReach(wl []any, cx []any, seen XaiIntSet) XaiIntSet {
	if (wl == nil) {
		return seen
	} else {
		b := alHead(wl)
		if ((b < 0) || (b >= alAt(cx, 2)) || alHas(seen, b)) {
			return xavElfReach(alTail(wl), cx, seen)
		} else {
			succs, _, _, _ := xavAmirBlockSuccs(
	b,
	alAt(cx, 2),
	alAt(cx, 1),
	alAt(cx, 0),
	alAt(cx, 4),
	alAt(cx, 3),
	alAt(cx, 5),
	alAt(cx, 6),
	alAt(cx, 7),
)
			return xavElfReach(xavElfPushBlks(succs, alTail(wl)), cx, alPut(seen, b, true))
		}
	}
}

// Index of the first instruction of block `[s, e)` that emits bytes; a bare label emits none.
// local
func xavElfBlkCode(imap XaiInstVec, s int64, e int64) int64 {
	if (s >= e) {
		return -1
	} else if (alHead(alAt(imap, s)) == 0) {
		return xavElfBlkCode(imap, alWrap((s + 1)), e)
	} else {
		return s
	}
}

// Report the first unreached block that emits bytes. The dataflow pass visits reachable blocks only, so such
// bytes (an unguarded indirect jump, an absolute store, a thread-context write) would enter the bound image
// with no check beyond opcode and label bounds.
// local
func xavElfDeadErr(b int64, nb int64, bmap XaiBlkVec, imap XaiInstVec, seen XaiIntSet, fname string) string {
	if (b >= nb) {
		return ""
	} else if alHas(seen, b) {
		return xavElfDeadErr(alWrap((b + 1)), nb, bmap, imap, seen, fname)
	} else {
		i := xavElfBlkCode(imap, alHead(alAt(bmap, b)), alTail(alAt(bmap, b)))
		if (i < 0) {
			return xavElfDeadErr(alWrap((b + 1)), nb, bmap, imap, seen, fname)
		} else {
			return alCat(fname, "@", alStr(i), ": unreachable instruction in the closed packed profile", " (no dataflow check verifies its bytes)")
		}
	}
}

// Resolve a function's jump-table manifest to target blocks exactly as the dispatch verifier does.
func xavElfJmap(jtbls any, l2b XaiStrIntMap, fname string) XaiJtblMap {
	ok, _, jm, _ := xavAmirBuildJtblMap(jtbls, l2b, fname, map[any]any{}, map[any]any{})
	if alTruthy(ok) {
		return jm
	} else {
		return map[any]any{}
	}
}

// Build one function's CFG and report its first unreachable instruction, or "" when every block is reached.
// local
func xavElfFnDeadErr(fe any) string {
	fname := alStr(nth(0, fe))
	idx := xavIndexFn(nth(4, fe))
	l2b := nth(4, idx)
	hasJ := (xavListLen(fe) == 6)
	jmap := func() any { if alTruthy(hasJ) { return xavElfJmap(nth(5, fe), l2b, fname) }; return map[any]any{} }()
	cx := []any{nth(1, idx), nth(2, idx), nth(3, idx), l2b, nth(5, idx), fname, hasJ, jmap}
	return xavElfDeadErr(
		0,
		nth(3, idx),
		nth(2, idx),
		nth(1, idx),
		xavElfReach([]any{0}, cx, map[any]any{}),
		fname,
	)
}

// Every emitted byte must belong to verified code, so one unreachable instruction rejects the whole image.
// local
func xavElfDeadCodeErr(fns []any) string {
	if (!pairp(fns)) {
		return ""
	} else {
		e := xavElfFnDeadErr(alHead(fns))
		if alEqual(e, "") {
			return xavElfDeadCodeErr(alTail(fns))
		} else {
			return e
		}
	}
}

// Commit to the complete function list and every table; legacy entries lack a binding manifest.
// local
func xavElfPlan(fns []any, codeRev []any, dataRev []any) (bool, []any, []any) {
	if (fns == nil) {
		return true, reverse(codeRev), reverse(dataRev)
	} else {
		fe := alHead(fns)
		code := xavElfTextRev(nth(4, fe), codeRev)
		if ((code == nil) || (!(xavListLen(fe) == 6)) || (!(alTruthy(xavElfTableNamesP(nth(5, fe)))))) {
			return nil, nil, nil
		} else {
			return xavElfPlan(alTail(fns), code, xavElfTablesRev(nth(5, fe), dataRev))
		}
	}
}

// Invoke the same native encoder used by the exhaustive oracle check, without running the candidate ELF.
// !caps: (!fs !exec)
func xavElfEncode(comp string, td string, code []any, data []any, out string) (bool, string) {
	cp := xavPathJoin(td, "elf-bind-code.aln")
	dp := xavPathJoin(td, "elf-bind-data.aln")
	writeFile(cp, xavFmtIrLoop(code, nil))
	writeFile(dp, xavFmtIrLoop(data, nil))
	return xavRunCmd(
		[]any{
			comp,
			"--call",
			"xa-emit-elf-packed",
			"--aln-file-arg",
			cp,
			"--aln-file-arg",
			dp,
			"--args",
			"(0)",
			"--out-elf",
			out,
		},
		"re-encode MIR",
	)
}

// Verify and re-encode the exact same parsed MIR, rejecting AIR-only dumps or unresolved external symbols.
// !caps: (!fs !exec)
func xavElfBindForm(elf string, form0 any, comp string, td string) string {
	ri := func() any { if pairp(form0) { return xavMirDumpRootInfo(alHead(form0)) }; return nil }()
	if (!(pairp(form0) &&
		pairp(ri) &&
		alTruthy(xavMirDumpLenOkP(ri, form0)) &&
		alEqual(nth(0, ri), "x64"))) {
		return "ELF binding requires a nonempty x86-64 MIR dump"
	} else if (xavListLen(form0) == 6) {
		return "rt-air-v1 requires linked-image verification, not packed ELF binding"
	} else if (alHead(xavElfPackedLayout(elf)) == 0) {
		return "unsupported ELF layout (expected closed packed x86-64 ELF)"
	} else if (!(pairp(nth(4, form0)))) {
		return "ELF binding requires a nonempty x86-64 MIR dump"
	} else if (!(xavMirDumpEvErr(nth(1, ri), nth(4, form0)) == nil)) {
		return alStr(xavMirDumpEvErr(nth(1, ri), nth(4, form0)))
	} else {
		form := []any{
			alSym("xa-air-mir-dump"),
			nth(1, form0),
			nth(2, form0),
			nth(3, form0),
			xavMirDumpStripEvFns(nth(4, form0)),
		}
		ok, msg, _, _, _ := xavVerifyAirFormRt(form, xavMakeRtTablesOpts(true))
		dead := func() any { if alTruthy(ok) { return xavElfDeadCodeErr(nth(4, form)) }; return "" }()
		if (!alTruthy(ok)) {
			return msg
		} else if (!(alEqual(dead, ""))) {
			return dead
		} else {
			planned, code, data := xavElfPlan(nth(4, form), []any{[]any{0, "_start"}}, nil)
			if (!alTruthy(planned)) {
				return "MIR is not in the closed packed ELF profile"
			} else {
				out := xavPathJoin(td, "elf-bind-expected")
				encoded, why := xavElfEncode(comp, td, code, data, out)
				if alTruthy(encoded) {
					return xavElfBindBytes(elf, readFile(out))
				} else {
					return why
				}
			}
		}
	}
}

// Parse a single dump snapshot and bind it to a single candidate snapshot; I/O or reader errors reject.
// !caps: (!fs !exec !try)
func xavElfBindFiles(elfPath string, mirPath string, comp string, td string) string {
	r := xaTry(
		func() any {
			forms := parseLisp(readFile(mirPath))
			if (pairp(forms) && (alTail(forms) == nil)) {
				return xavElfBindForm(readFile(elfPath), alHead(forms), comp, td)
			} else {
				return "expected exactly one MIR dump form"
			}
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return alCat("ELF binding error: ", alStr(alAt(r, 1)))
	}
}

