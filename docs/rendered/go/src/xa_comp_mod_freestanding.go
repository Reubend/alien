// [Alien pure view (go) | 195 fns, 0 structs | 8 effectful]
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

// Return true when `av` names a freestanding target (`--target x86-64-none` / `aarch64-none` or alias).
func xaFsArgvFreestandingP(av any) any {
	if (av == nil) {
		return nil
	} else if (alEqual(alHead(av), "--target") && pairp(alTail(av))) {
		td := xaTgtLookup(alHead(alTail(av)))
		if (pairp(td) && alTruthy(xaTgtFreestandingP(td))) {
			return true
		} else {
			return xaFsArgvFreestandingP(alTail(alTail(av)))
		}
	} else {
		return xaFsArgvFreestandingP(alTail(av))
	}
}

// True when string `s` starts with prefix `pfx`.
// local
func xaFsPfxP(s any, pfx any) any {
	n := alLen(pfx)
	return ((alLen(s) >= n) && alEqual(alSub(s, 0, n), pfx))
}

// True when string `s` ends with suffix `sfx`.
// local
func xaFsSfxP(s any, sfx any) any {
	n := alLen(s)
	m := alLen(sfx)
	return ((n >= m) && alEqual(alSub(s, alWrap((n - m)), n), sfx))
}

// Split non-empty string `s` by ASCII byte `sep`, rejecting empty segments unless `allow-empty` is true.
// local
func xaFsSplitByteLoop(s any, i any, start any, n any, sep any, allowEmpty any, acc any) any {
	if (i >= n) {
		part := alSub(s, start, n)
		if ((!alTruthy(allowEmpty)) && (alLen(part) == 0)) {
			return nil
		} else {
			return reverse(alCons(part, acc))
		}
	} else if (alAt(s, i) == sep) {
		part := alSub(s, start, i)
		if ((!alTruthy(allowEmpty)) && (alLen(part) == 0)) {
			return nil
		} else {
			return xaFsSplitByteLoop(s, alWrap((i + 1)), alWrap((i + 1)), n, sep, allowEmpty, alCons(part, acc))
		}
	} else {
		return xaFsSplitByteLoop(s, alWrap((i + 1)), start, n, sep, allowEmpty, acc)
	}
}

// Split string `s` on byte `sep`, returning a list of segments or `nil` on invalid empty segment.
// local
func xaFsSplitByte(s any, sep any, allowEmpty any) any {
	if (alLen(s) == 0) {
		if alTruthy(allowEmpty) {
			return nil
		} else {
			return nil
		}
	} else {
		return xaFsSplitByteLoop(s, 0, 0, alLen(s), sep, allowEmpty, nil)
	}
}

// Join list of strings `xs` with separator `sep` using tail-recursive accumulation.
// local
func xaFsJoin(xs any, sep any, acc any) any {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xaFsJoin(
			alTail(xs),
			sep,
			func() any { if (acc == nil) { return alCons(alHead(xs), acc) }; return alCons(alHead(xs), alCons(sep, acc)) }(),
		)
	}
}

// Parse unsigned arbitrary-precision decimal integer from `s[i..n)`, returning nil on bad byte.
// local
func xaFsParseDec(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xaFsParseDec(s, alWrap((i + 1)), n, ((acc * 10) + alWrap((c - 48))))
		} else {
			return nil
		}
	}
}

// Parse unsigned arbitrary-precision hex integer from `s[i..n)`, returning nil on bad byte.
// local
func xaFsParseHex(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		d := func() any {
			if ((c >= 48) && (c <= 57)) {
				return alWrap((c - 48))
			} else if ((c >= 65) && (c <= 70)) {
				return alWrap((c - 55))
			} else if ((c >= 97) && (c <= 102)) {
				return alWrap((c - 87))
			} else {
				return -1
			}
		}()
		if (d < 0) {
			return nil
		} else {
			return xaFsParseHex(s, alWrap((i + 1)), n, ((acc * 16) + d))
		}
	}
}

// Parse decimal or `0x`/`0X` hex unsigned 64-bit integer from `raw`, failing closed with `flag` context.
// local
func xaFsParseU64(raw any, flag any) any {
	n := func() any { if stringp(raw) { return alLen(raw) }; return 0 }()
	v := func() any {
		if (n == 0) {
			return nil
		} else if ((n > 2) && (alAt(raw, 0) == 48) && ((alAt(raw, 1) == 120) || (alAt(raw, 1) == 88))) {
			return xaFsParseHex(raw, 2, n, 0)
		} else {
			return xaFsParseDec(raw, 0, n, 0)
		}
	}()
	if ((v == nil) || (v < 0) || (v > alBigInt("18446744073709551615"))) {
		panic(alCat("freestanding: invalid u64 value for ", alCat(flag, alCat(": ", alStr(raw)))))
	} else {
		return v
	}
}

// True when every byte of `s` satisfies ASCII class `kind`: `'sym` `[A-Za-z0-9_.-]`, `'cident` `[A-Za-z0-9_]`, `'sec` `[.A-Za-z0-9_-]`.
// local
func xaFsCharsOkLoop(s any, i any, n any, kind any) any {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		alnum := (((c >= 48) && (c <= 57)) || ((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)))
		ok := func() any {
			if alEq(kind, alSym("cident")) {
				return alOr(alnum, func() any { return (c == 95) })
			} else if alEq(kind, alSym("sym")) {
				return alOr(alnum, func() any { return ((c == 95) || (c == 46) || (c == 45)) })
			} else {
				return alOr(alnum, func() any { return ((c == 95) || (c == 46) || (c == 45)) })
			}
		}()
		if alTruthy(ok) {
			return xaFsCharsOkLoop(s, alWrap((i + 1)), n, kind)
		} else {
			return nil
		}
	}
}

// True when byte `c` is an ASCII letter `[A-Za-z]`.
// local
func xaFsAlphaP(c any) any {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)))
}

// Store a single-valued CLI option in `opts`, rejecting missing values or duplicate specifications.
// local
func xaFsPutOnce(opts any, key any, rest any, flag any) any {
	if (rest == nil) {
		panic(alCat("freestanding: missing value for ", flag))
	} else if alHas(opts, key) {
		panic(alCat("freestanding: duplicate option ", flag))
	} else {
		return alPut(opts, key, alHead(rest))
	}
}

// Parse freestanding CLI argv against the strict Section 2.2 positive option allowlist.
// local
func xaFsParseCli(av any, opts any) any {
	if (av == nil) {
		return opts
	} else {
		a := alHead(av)
		rest := alTail(av)
		if alEqual(a, "--target") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "target", rest, a))
		} else if alEqual(a, "--alien-s") {
			return xaFsParseCli(rest, alPut(opts, "alien-s", true))
		} else if alEqual(a, "--file") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "file", rest, a))
		} else if alEqual(a, "--quoted-def") {
			if (rest == nil) {
				panic("freestanding: missing value for --quoted-def")
			} else {
				parts := xaFsSplitByte(alHead(rest), 44, nil)
				if (parts == nil) {
					panic(alCat("freestanding: invalid --quoted-def value: ", alHead(rest)))
				} else {
					return xaFsParseCli(
						alTail(rest),
						alPut(opts, "quoted-defs", xaAppendFast(
							func() any { if alHas(opts, "quoted-defs") { return alGet(opts, "quoted-defs") }; return nil }(),
							parts,
						)),
					)
				}
			}
		} else if alEqual(a, "-O1") {
			return xaFsParseCli(rest, alPut(opts, "o2", nil))
		} else if alEqual(a, "-O2") {
			return xaFsParseCli(rest, alPut(opts, "o2", true))
		} else if alEqual(a, "--caps") {
			if ((rest == nil) || (!(alEqual(alHead(rest), "none")))) {
				panic(alCat("freestanding: only --caps none is permitted, got: ", func() any { if (rest == nil) { return "<missing>" }; return alHead(rest) }()))
			} else {
				return xaFsParseCli(alTail(rest), alPut(opts, "caps", "none"))
			}
		} else if alEqual(a, "--out-obj") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "out-obj", rest, a))
		} else if alEqual(a, "--out-elf") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "out-elf", rest, a))
		} else if alEqual(a, "--out-bin") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "out-bin", rest, a))
		} else if alEqual(a, "--emit-header") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "emit-header", rest, a))
		} else if alEqual(a, "--emit-symmap") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "emit-symmap", rest, a))
		} else if alEqual(a, "--emit-mir") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "emit-mir", rest, a))
		} else if alEqual(a, "--base-addr") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "base-addr", rest, a))
		} else if alEqual(a, "--phys-addr") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "phys-addr", rest, a))
		} else if alEqual(a, "--entry") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "entry", rest, a))
		} else if alEqual(a, "--section") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "section", rest, a))
		} else if alEqual(a, "--sym-prefix") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "sym-prefix", rest, a))
		} else if alEqual(a, "--leaf-align") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "leaf-align", rest, a))
		} else if alEqual(a, "--trap-mode") {
			return xaFsParseCli(alTail(rest), xaFsPutOnce(opts, "trap-mode", rest, a))
		} else if alEqual(a, "--allow-priv-isa") {
			return xaFsParseCli(rest, alPut(opts, "allow-priv-isa", true))
		} else if alEqual(a, "--allow-fp-simd") {
			return xaFsParseCli(rest, alPut(opts, "allow-fp-simd", true))
		} else if alEqual(a, "--verify-ir") {
			return xaFsParseCli(rest, alPut(opts, "verify-ir", true))
		} else {
			panic(alCat("freestanding: unsupported option or argument: ", a))
		}
	}
}

// Validate `--section <name>` against ELF section naming and reserved-section rules.
// local
func xaFsValidateSection(sec any) any {
	if ((!stringp(sec)) ||
		(alLen(sec) < 2) ||
		(alLen(sec) > 64) ||
		(!(alAt(sec, 0) == 46)) ||
		(!(alTruthy(xaFsCharsOkLoop(sec, 0, alLen(sec), alSym("sec")))))) {
		panic(alCat("freestanding: invalid --section name: ", alStr(sec)))
	} else if (alEqual(sec, ".data") ||
		alEqual(sec, ".bss") ||
		alEqual(sec, ".symtab") ||
		alEqual(sec, ".strtab") ||
		alEqual(sec, ".shstrtab") ||
		alEqual(sec, ".note.GNU-stack") ||
		alTruthy(xaFsPfxP(sec, ".rela"))) {
		panic(alCat("freestanding: --section collides with reserved ELF section: ", sec))
	} else {
		return sec
	}
}

// Validate optional `--sym-prefix <pfx>` against identifier syntax and reserved runtime/internal prefixes.
// local
func xaFsValidateSymPfx(pfx any) any {
	if ((pfx == nil) || (alLen(pfx) == 0)) {
		return ""
	} else if ((!(alTruthy(xaFsAlphaP(alAt(pfx, 0))))) ||
		(!(alTruthy(xaFsCharsOkLoop(pfx, 0, alLen(pfx), alSym("cident")))))) {
		panic(alCat("freestanding: invalid --sym-prefix: ", pfx))
	} else if (alTruthy(xaFsPfxP(pfx, "_")) ||
		alTruthy(xaFsPfxP(pfx, "rt_")) ||
		alTruthy(xaFsPfxP(pfx, "xa_")) ||
		alTruthy(xaFsPfxP(pfx, "m4b_")) ||
		alTruthy(xaFsPfxP(pfx, "acr_")) ||
		alTruthy(xaFsPfxP(pfx, "alien_"))) {
		panic(alCat("freestanding: --sym-prefix uses reserved prefix: ", pfx))
	} else {
		return pfx
	}
}

// Validate `--trap-mode <inline|extern|sym:NAME>` and return `(cons mode-kind target-sym)`.
// local
func xaFsValidateTrapMode(raw any, hasObj any, hasElf any, hasBin any) any {
	tm := func() any { if (raw == nil) { return "inline" }; return raw }()
	if alEqual(tm, "inline") {
		return alCons(alSym("inline"), "rt_prim_oob")
	} else if alEqual(tm, "extern") {
		if ((!alTruthy(hasObj)) || alTruthy(hasElf) || alTruthy(hasBin)) {
			panic("freestanding: --trap-mode extern is valid only with --out-obj (not --out-elf or --out-bin)")
		} else {
			return alCons(alSym("extern"), "rt_prim_oob")
		}
	} else if alTruthy(xaFsPfxP(tm, "sym:")) {
		nm := alSub(tm, 4, alLen(tm))
		if ((!alTruthy(hasObj)) || alTruthy(hasElf) || alTruthy(hasBin)) {
			panic("freestanding: --trap-mode sym:NAME is valid only with --out-obj (not --out-elf or --out-bin)")
		} else if ((alLen(nm) == 0) ||
			(!(alTruthy(xaFsAlphaP(alAt(nm, 0))) || (alAt(nm, 0) == 95))) ||
			(!(alTruthy(xaFsCharsOkLoop(nm, 0, alLen(nm), alSym("cident")))))) {
			panic(alCat("freestanding: invalid --trap-mode symbol name: ", nm))
		} else if (alTruthy(xaFsPfxP(nm, "_")) ||
			(alTruthy(xaFsPfxP(nm, "rt_")) && (!(alEqual(nm, "rt_prim_oob")))) ||
			alTruthy(xaFsPfxP(nm, "xa_")) ||
			alTruthy(xaFsPfxP(nm, "xfn_")) ||
			alTruthy(xaFsPfxP(nm, "xfn:")) ||
			alTruthy(xaFsPfxP(nm, "m4b_")) ||
			alTruthy(xaFsPfxP(nm, "acr_")) ||
			alTruthy(xaFsPfxP(nm, "alien_"))) {
			panic(alCat("freestanding: --trap-mode symbol uses reserved prefix: ", nm))
		} else {
			return alCons(alSym("sym"), nm)
		}
	} else {
		panic(alCat("freestanding: invalid --trap-mode (expected inline, extern, or sym:NAME): ", tm))
	}
}

// Validate `--leaf-align` (1|4|16|32|64; min 4 on AArch64) and return integer alignment.
// local
func xaFsValidateLeafAlign(raw any, isA64 any) any {
	n := func() any { if (raw == nil) { return 32 }; return xaFsParseU64(raw, "--leaf-align") }()
	if (!((n == 1) || (n == 4) || (n == 16) || (n == 32) || (n == 64))) {
		panic(alCat("freestanding: --leaf-align must be 1, 4, 16, 32, or 64, got: ", alStr(raw)))
	} else if (alTruthy(isA64) && (n == 1)) {
		panic("freestanding: --leaf-align 1 is invalid on aarch64-none (minimum 4)")
	} else {
		return n
	}
}

// Collapse `.`, `..`, and empty segments in a slash-split absolute path list.
// local
func xaFsNormSegs(segs any, acc any) any {
	if (segs == nil) {
		if (acc == nil) {
			return "/"
		} else {
			return alCat("/", xaFsJoin(reverse(acc), "/", nil))
		}
	} else {
		s := alHead(segs)
		if ((alLen(s) == 0) || alEqual(s, ".")) {
			return xaFsNormSegs(alTail(segs), acc)
		} else if alEqual(s, "..") {
			return xaFsNormSegs(alTail(segs), func() any { if (acc == nil) { return nil }; return alTail(acc) }())
		} else {
			return xaFsNormSegs(alTail(segs), alCons(s, acc))
		}
	}
}

// Find the last `/` index in `s`, or `-1` if absent.
// local
func xaFsLastSlash(s any, i any, last any) any {
	if (i >= alLen(s)) {
		return last
	} else {
		return xaFsLastSlash(
			s,
			alWrap((i + 1)),
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Try to resolve symlink target of `p` via `sys-readlink` up to `fuel` hops, returning normalized path.
// local
// !caps: (!fs-ro !try)
func xaFsResolveLink(p any, fuel any) any {
	if (fuel <= 0) {
		return p
	} else {
		r := xaTry(
			func() any {
				return sysReadlink(p)
			},
		)
		if ((!vecp(r)) ||
			(!(alEq(alVecRef(r, 0), alSym("ok")))) ||
			(!(stringp(alVecRef(r, 1)))) ||
			(alLen(alVecRef(r, 1)) == 0)) {
			return p
		} else {
			tgt := alVecRef(r, 1)
			abs := func() any {
				if (alAt(tgt, 0) == 47) {
					return tgt
				} else {
					sl := xaFsLastSlash(p, 0, -1)
					return alCat(func() any { if (sl <= 0) { return "/" }; return alSub(p, 0, sl) }(), alCat("/", tgt))
				}
			}()
			norm := xaFsNormSegs(xaFsSplitByte(abs, 47, true), nil)
			return xaFsResolveLink(norm, alWrap((fuel - 1)))
		}
	}
}

// Normalize a filesystem path against `cwd`, resolving existing file or parent-directory symlinks.
// local
// !caps: (!fs-ro !try)
func xaFsCanonPath(p any, cwd any) any {
	abs := func() any { if ((alLen(p) > 0) && (alAt(p, 0) == 47)) { return p }; return alCat(cwd, alCat("/", p)) }()
	norm := xaFsNormSegs(xaFsSplitByte(abs, 47, true), nil)
	sl := xaFsLastSlash(norm, 0, -1)
	dir := func() any { if (sl <= 0) { return "/" }; return alSub(norm, 0, sl) }()
	base := func() any { if (sl < 0) { return norm }; return alSub(norm, alWrap((sl + 1)), alLen(norm)) }()
	rdir := xaFsResolveLink(dir, 8)
	joined := func() any { if alEqual(rdir, "/") { return alCat("/", base) }; return alCat(rdir, alCat("/", base)) }()
	return xaFsResolveLink(joined, 8)
}

// Reject any pairwise raw or canonical path collision across input and all output paths.
// local
// !caps: (!fs-ro !try)
func xaFsCheckPathAliases(pairs any, rawM any, canM any, cwd any) any {
	if (pairs == nil) {
		return true
	} else {
		ent := alHead(pairs)
		flag := alHead(ent)
		p := alTail(ent)
		if ((p == nil) || (alLen(p) == 0)) {
			return xaFsCheckPathAliases(alTail(pairs), rawM, canM, cwd)
		} else {
			cp := xaFsCanonPath(p, cwd)
			if alHas(rawM, p) {
				panic(alCat("freestanding: path alias collision between ", alCat(alGet(rawM, p), alCat(" and ", flag))))
			} else if alHas(canM, cp) {
				panic(alCat("freestanding: canonical path collision between ", alCat(alGet(canM, cp), alCat(" and ", flag))))
			} else {
				return xaFsCheckPathAliases(alTail(pairs), alPut(rawM, p, flag), alPut(canM, cp, flag), cwd)
			}
		}
	}
}

// Index top-level `(def|def-|defun|defun-local <name> ...)` forms in `forms` into `(cons def-map dup-map)`.
// local
func xaFsIndexDefs(forms any, dm any, dups any) any {
	if (forms == nil) {
		return alCons(dm, dups)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			(alEq(alHead(f), alSym("def")) ||
				alEq(alHead(f), alSym("def-")) ||
				alEq(alHead(f), alSym("defun")) ||
				alEq(alHead(f), alSym("defun-local"))) &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f))) {
			nm := alStr(nth(1, f))
			if alHas(dm, nm) {
				return xaFsIndexDefs(alTail(forms), dm, alPut(dups, nm, true))
			} else {
				return xaFsIndexDefs(alTail(forms), alPut(dm, nm, f), dups)
			}
		} else {
			return xaFsIndexDefs(alTail(forms), dm, dups)
		}
	}
}

// Extract callee names from `(append (<d1>) (<d2>) ...)`, failing closed on any non-0-arg call shape.
// local
func xaFsQdefAppendArgs(args any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		if (pairp(a) && symbolp(alHead(a)) && (alTail(a) == nil)) {
			return xaFsQdefAppendArgs(alTail(args), alCons(alStr(alHead(a)), acc))
		} else {
			panic(alCat("freestanding: --quoted-def append arg must be (<def-name>), got: ", alStr(a)))
		}
	}
}

// Push `(name . (depth . vis))` worklist entries in reverse so they pop in exact argument order.
// local
func xaFsQdefPushWork(names any, depth any, vis any, stk any) any {
	if (names == nil) {
		return stk
	} else {
		return xaFsQdefPushWork(alTail(names), depth, vis, alCons([]any{alHead(names), depth, vis}, stk))
	}
}

// Resolve `--quoted-def` names via closed 2-shape syntactic extraction (depth <= 16, expanded forms <= 4096).
// local
func xaFsExtractQdefsLoop(stk any, dm any, dups any, cnt any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else {
		it := alHead(stk)
		nm := nth(0, it)
		depth := nth(1, it)
		vis := nth(2, it)
		rest := alTail(stk)
		if (depth > 16) {
			panic(alCat("freestanding: --quoted-def nesting exceeds depth 16 at ", nm))
		} else if (cnt > 4096) {
			panic("freestanding: --quoted-def expanded form count exceeds limit (4096)")
		} else if alHas(vis, nm) {
			panic(alCat("freestanding: --quoted-def cycle detected at ", nm))
		} else if alHas(dups, nm) {
			panic(alCat("freestanding: duplicate top-level def for --quoted-def ", nm))
		} else if (!(alHas(dm, nm))) {
			panic(alCat("freestanding: --quoted-def not found: ", nm))
		} else {
			f := alGet(dm, nm)
			okHdr := alAnd(xaAirProperListP(f), func() any { return ((xaListLen(f) == 4) && (nth(2, f) == nil)) })
			body := func() any { if alTruthy(okHdr) { return nth(3, f) }; return nil }()
			if (!alTruthy(okHdr)) {
				panic(alCat("freestanding: --quoted-def ", alCat(nm, " must have shape (def name () body)")))
			} else if (pairp(body) &&
				alEq(alHead(body), alSym("quote")) &&
				pairp(alTail(body)) &&
				(alTail(alTail(body)) == nil) &&
				alTruthy(xaAirProperListP(nth(1, body)))) {
				qs := nth(1, body)
				ncnt := alWrap((cnt + xaListLen(qs)))
				if (ncnt > 4096) {
					panic("freestanding: --quoted-def expanded form count exceeds limit (4096)")
				} else {
					return xaFsExtractQdefsLoop(rest, dm, dups, ncnt, xaRevPrepend(qs, acc))
				}
			} else if (pairp(body) &&
				alEq(alHead(body), alSym("append")) &&
				alTruthy(xaAirProperListP(body)) &&
				pairp(alTail(body))) {
				subs := xaFsQdefAppendArgs(alTail(body), nil)
				ncnt := alWrap((cnt + xaListLen(subs)))
				if (ncnt > 4096) {
					panic("freestanding: --quoted-def expansion budget exceeded (4096)")
				} else {
					return xaFsExtractQdefsLoop(
						xaFsQdefPushWork(reverse(subs), alWrap((depth + 1)), alPut(vis, nm, true), rest),
						dm,
						dups,
						ncnt,
						acc,
					)
				}
			} else {
				panic(alCat("freestanding: --quoted-def ", alCat(nm, " uses disallowed non-syntactic body")))
			}
		}
	}
}

// Extract Typed Alien-S module forms from parsed `all-forms` in exact `--quoted-def` CLI order.
// local
func xaFsExtractQdefs(allForms any, qnames any) any {
	ix := xaFsIndexDefs(allForms, map[any]any{}, map[any]any{})
	stk := xaFsQdefPushWork(reverse(qnames), 0, map[any]any{}, nil)
	return xaFsExtractQdefsLoop(stk, alHead(ix), alTail(ix), 0, nil)
}

// Iterative worklist scan rejecting `(popcnt ...)` unless `allow-fp-simd` is true and leaf is non-ISR.
// local
func xaFsCheckPopcntStk(stk any, leafNm any, isrP any, allowFpSimd any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if (!pairp(x)) {
			return xaFsCheckPopcntStk(rest, leafNm, isrP, allowFpSimd)
		} else if alEq(alHead(x), alSym("popcnt")) {
			if alTruthy(isrP) {
				panic(alCat("freestanding: (popcnt ...) is forbidden in (attrs isr) leaf ", leafNm))
			} else if (!alTruthy(allowFpSimd)) {
				panic(alCat("freestanding: (popcnt ...) requires --allow-fp-simd in leaf ", leafNm))
			} else {
				return xaFsCheckPopcntStk(alCons(alTail(x), rest), leafNm, isrP, allowFpSimd)
			}
		} else {
			return xaFsCheckPopcntStk(alCons(alHead(x), alCons(alTail(x), rest)), leafNm, isrP, allowFpSimd)
		}
	}
}

// Parse one `(struct-layout [:packed] Name (field ty) ...)` into `(list name sizeof fields)` where each field is `(fname off w)`.
// local
func xaFsParseStructMetaFields(fs any, packedP any, off any, maxa any, acc any) any {
	if (fs == nil) {
		tot := func() any { if alTruthy(packedP) { return off }; return xaAirRtSAlignUp(off, maxa) }()
		return alCons(tot, reverse(acc))
	} else {
		f := alHead(fs)
		fnm := xaAirRtSName(alHead(f))
		w := xaAirRtSFieldWidth(nth(1, f))
		fa := func() any { if alTruthy(packedP) { return 1 }; return w }()
		aoff := xaAirRtSAlignUp(off, fa)
		nmaxa := func() any { if (fa > maxa) { return fa }; return maxa }()
		return xaFsParseStructMetaFields(
			alTail(fs),
			packedP,
			(aoff + w),
			nmaxa,
			alCons([]any{fnm, aoff, w}, acc),
		)
	}
}

// Parse `(def name (params...) -> i64 ...)` parameter list into `(cons param-specs abi-words)`.
// local
func xaFsParseParamsMeta(ps any, acc any, words any) any {
	if (ps == nil) {
		return alCons(reverse(acc), words)
	} else {
		p := alHead(ps)
		pnm := xaAirRtSName(alHead(p))
		ty := nth(1, p)
		if alEq(ty, alSym("i64")) {
			return xaFsParseParamsMeta(alTail(ps), alCons([]any{pnm, alSym("i64")}, acc), alWrap((words + 1)))
		} else if (pairp(ty) &&
			alEq(alHead(ty), alSym("slice")) &&
			pairp(alTail(ty)) &&
			alEq(nth(1, ty), alSym("u8"))) {
			mutP := (pairp(alTail(alTail(ty))) && alEq(nth(2, ty), alSym("mut")))
			return xaFsParseParamsMeta(
				alTail(ps),
				alCons([]any{
					pnm,
					func() any { if alTruthy(mutP) { return alSym("slice-mut") }; return alSym("slice-ro") }(),
				}, acc),
				alWrap((words + 2)),
			)
		} else {
			panic(alCat("freestanding: unsupported parameter type in ", pnm))
		}
	}
}

// Scan Typed Alien-S module forms for popcnt policy, struct metadata, and leaf metadata (`(structs . leaves)`).
// local
func xaFsScanSrcMeta(forms any, symPfx any, allowFpSimd any, structsAcc any, leavesAcc any) any {
	if (forms == nil) {
		return alCons(reverse(structsAcc), reverse(leavesAcc))
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("struct-layout"))) {
			rest := alTail(f)
			packedP := (pairp(rest) && symbolp(alHead(rest)) && alEqual(alStr(alHead(rest)), ":packed"))
			after := func() any { if alTruthy(packedP) { return alTail(rest) }; return rest }()
			snm := xaAirRtSName(alHead(after))
			fm := xaFsParseStructMetaFields(alTail(after), packedP, 0, 1, nil)
			return xaFsScanSrcMeta(
				alTail(forms),
				symPfx,
				allowFpSimd,
				alCons([]any{snm, alHead(fm), alTail(fm)}, structsAcc),
				leavesAcc,
			)
		} else if (pairp(f) && alEq(alHead(f), alSym("def")) && (xaListLen(f) >= 6)) {
			rawNm := xaAirRtSName(nth(1, f))
			emitNm := alCat(symPfx, rawNm)
			pm := xaFsParseParamsMeta(nth(2, f), nil, 0)
			ap := xaAirRtSParseDefAttrs(alTail(alTail(alTail(alTail(alTail(f))))))
			isrP := alHead(ap)
			_pc := xaFsCheckPopcntStk(alTail(ap), rawNm, isrP, allowFpSimd)
			return xaFsScanSrcMeta(
				alTail(forms),
				symPfx,
				allowFpSimd,
				structsAcc,
				alCons([]any{rawNm, emitNm, alHead(pm), alTail(pm), isrP}, leavesAcc),
			)
		} else {
			return xaFsScanSrcMeta(alTail(forms), symPfx, allowFpSimd, structsAcc, leavesAcc)
		}
	}
}

// True when `s` is non-empty NUL-free printable ASCII matching `[A-Za-z0-9_.-]+`.
// local
func xaFsElfSymOkP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd((alLen(s) > 0), func() any { return xaFsCharsOkLoop(s, 0, alLen(s), alSym("sym")) })
		},
	)
}

// Unconditionally validate ELF symbol representability and pairwise uniqueness before label assignment.
// local
func xaFsValidateLeafSyms(leaves any, trapMode any, trapSym any, seen any) any {
	if (leaves == nil) {
		return true
	} else {
		lf := alHead(leaves)
		raw := nth(0, lf)
		emit := nth(1, lf)
		if (!alTruthy(xaFsElfSymOkP(raw))) {
			panic(alCat("freestanding: leaf name is not a valid ELF symbol ([A-Za-z0-9_.-]+): ", raw))
		} else if (!alTruthy(xaFsElfSymOkP(emit))) {
			panic(alCat("freestanding: emitted leaf name is not a valid ELF symbol: ", emit))
		} else if alEqual(emit, "rt_prim_oob") {
			panic("freestanding: emitted leaf name collides with reserved rt_prim_oob")
		} else if ((!(alEq(trapMode, alSym("inline")))) && alEqual(emit, trapSym)) {
			panic(alCat("freestanding: emitted leaf name collides with --trap-mode target: ", trapSym))
		} else if alHas(seen, emit) {
			panic(alCat("freestanding: duplicate emitted ELF symbol: ", emit))
		} else {
			return xaFsValidateLeafSyms(alTail(leaves), trapMode, trapSym, alPut(seen, emit, true))
		}
	}
}

// True when AIR type `ty` is one of the 6 freestanding scalar/pointer/bool types (`i64/i32/i16/i8/ptr/b1`).
// local
func xaFsAirTyOkP(ty any) any {
	s := func() any { if stringp(ty) { return ty }; return alStr(ty) }()
	return (alEqual(s, "i64") ||
		alEqual(s, "i32") ||
		alEqual(s, "i16") ||
		alEqual(s, "i8") ||
		alEqual(s, "ptr") ||
		alEqual(s, "b1"))
}

// Verify every `(name type ...)` entry in `ps` has an allowed freestanding AIR-L type.
// local
func xaFsCheckAirTys(ps any, fnNm any, ctx any) any {
	if (ps == nil) {
		return true
	} else {
		p := alHead(ps)
		ty := func() any { if pairp(p) { return nth(1, p) }; return p }()
		if alTruthy(xaFsAirTyOkP(ty)) {
			return xaFsCheckAirTys(alTail(ps), fnNm, ctx)
		} else {
			panic(alCat("freestanding AIR-L audit: disallowed type ", alCat(alStr(ty), alCat(" in ", alCat(fnNm, alCat(" (", alCat(ctx, ")")))))))
		}
	}
}

// True when `op` is in the strict positive freestanding AIR-L ALU/bit/cmp/ptr/mem/atomic/fence allowlist.
// local
func xaFsAirOpBaseP(op any) any {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.umulh") ||
		alEqual(op, "l.mulh") ||
		alEqual(op, "l.neg") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.not") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.ctz") ||
		alEqual(op, "l.clz") ||
		alEqual(op, "l.bswap") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge") ||
		alEqual(op, "l.select") ||
		alEqual(op, "l.i64.to.ptr") ||
		alEqual(op, "l.ptr.to.i64") ||
		alEqual(op, "l.ptr.add") ||
		alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.load.vol") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.cas") ||
		alEqual(op, "l.xadd") ||
		alEqual(op, "l.fence"))
}

// Audit one `l.isa` instruction against `--allow-priv-isa`, target ISA, and AArch64 sysreg allowlist + direction.
// local
func xaFsAuditLisa(ins any, fnNm any, isa any, allowPrivP any) any {
	if (!alTruthy(allowPrivP)) {
		panic(alCat("freestanding AIR-L audit: privileged l.isa requires --allow-priv-isa in ", fnNm))
	} else {
		attrs := xaAirInstAttrs(ins)
		ka := xaAirVGetAttr(attrs, "isa")
		kind := func() any { if (pairp(ka) && stringp(alTail(ka))) { return alTail(ka) }; return "" }()
		info := xaAirIsaInfo(kind)
		wantArch := func() any { if alEqual(isa, "x86-64") { return "x64" }; return "a64" }()
		if ((info == nil) || (!(alEqual(nth(0, info), wantArch)))) {
			panic(alCat("freestanding AIR-L audit: wrong-target or unknown l.isa ", alCat(kind, alCat(" in ", fnNm))))
		} else if (!(nth(3, info) == nil)) {
			sa := xaAirVGetAttr(attrs, "sysreg")
			sn := func() any { if (pairp(sa) && stringp(alTail(sa))) { return alTail(sa) }; return "" }()
			si := xaAirA64SysregInfo(sn)
			need := nth(3, info)
			if (si == nil) {
				panic(alCat("freestanding AIR-L audit: disallowed sysreg ", alCat(sn, alCat(" in ", fnNm))))
			} else if (alEqual(need, "r") && alEqual(nth(1, si), "wo")) {
				panic(alCat("freestanding AIR-L audit: read of write-only sysreg ", alCat(sn, alCat(" in ", fnNm))))
			} else if (alEqual(need, "w") && alEqual(nth(1, si), "ro")) {
				panic(alCat("freestanding AIR-L audit: write to read-only sysreg ", alCat(sn, alCat(" in ", fnNm))))
			} else {
				return true
			}
		} else {
			return true
		}
	}
}

// Audit all instructions `i..n-1` of one AIR-L block, returning `t` if any `l.isa` was seen (else `has-priv`).
// local
func xaFsAuditBlkInsts(insts any, i any, n any, fnNm any, isa any, isrP any, leafSet any, allowPrivP any, allowFpSimd any, hasPriv any) any {
	if (i >= n) {
		return hasPriv
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		attrs := xaAirInstAttrs(ins)
		_ty := xaFsCheckAirTys(xaAirInstDsts(ins), fnNm, op)
		_sp := func() any { if alTruthy(xaAirVHasAttrP(attrs, "safepoint")) { return func() any { panic(alCat("freestanding AIR-L audit: safepoint instruction forbidden in ", fnNm)) }() }; return true }()
		if alTruthy(xaFsAirOpBaseP(op)) {
			return xaFsAuditBlkInsts(
				insts,
				alWrap((i + 1)),
				n,
				fnNm,
				isa,
				isrP,
				leafSet,
				allowPrivP,
				allowFpSimd,
				hasPriv,
			)
		} else if alEqual(op, "l.popcnt") {
			if (alTruthy(allowFpSimd) && (!alTruthy(isrP))) {
				return xaFsAuditBlkInsts(
					insts,
					alWrap((i + 1)),
					n,
					fnNm,
					isa,
					isrP,
					leafSet,
					allowPrivP,
					allowFpSimd,
					hasPriv,
				)
			} else {
				panic(alCat("freestanding AIR-L audit: l.popcnt forbidden without --allow-fp-simd (or in isr) in ", fnNm))
			}
		} else if alEqual(op, "call.rt") {
			callee := xaAirVCalleeName(xaAirInstArgs(ins))
			if (stringp(callee) && alHas(leafSet, callee)) {
				return xaFsAuditBlkInsts(
					insts,
					alWrap((i + 1)),
					n,
					fnNm,
					isa,
					isrP,
					leafSet,
					allowPrivP,
					allowFpSimd,
					hasPriv,
				)
			} else {
				panic(alCat("freestanding AIR-L audit: external or runtime call.rt forbidden: ", alCat(alStr(callee), alCat(" in ", fnNm))))
			}
		} else if alEqual(op, "l.isa") {
			_ok := xaFsAuditLisa(ins, fnNm, isa, allowPrivP)
			return xaFsAuditBlkInsts(
				insts,
				alWrap((i + 1)),
				n,
				fnNm,
				isa,
				isrP,
				leafSet,
				allowPrivP,
				allowFpSimd,
				true,
			)
		} else {
			panic(alCat("freestanding AIR-L audit: disallowed AIR-L op ", alCat(op, alCat(" in ", fnNm))))
		}
	}
}

// Audit all blocks `i..n-1` of one AIR-L function, enforcing strict terminator allowlist and returning `has-priv`.
// local
func xaFsAuditFnBlks(blks any, i any, n any, fnNm any, isa any, isrP any, leafSet any, allowPrivP any, allowFpSimd any, hasPriv any) any {
	if (i >= n) {
		return hasPriv
	} else {
		blk := xaAirVBlkAt(blks, i)
		_bp := xaFsCheckAirTys(xaAirBlkParams(blk), fnNm, "block-param")
		insts := xaAirBlkInsts(blk)
		hp1 := xaFsAuditBlkInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			fnNm,
			isa,
			isrP,
			leafSet,
			allowPrivP,
			allowFpSimd,
			hasPriv,
		)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		targs := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		_tok := func() any {
			if (alEqual(top, "ret") || alEqual(top, "jump") || alEqual(top, "br")) {
				return true
			} else if (alEqual(top, "trap") && pairp(targs) && alEqual(alStr(xaAirVOpArg1(alHead(targs))), "bounds")) {
				return true
			} else {
				panic(alCat("freestanding AIR-L audit: disallowed terminator ", alCat(top, alCat(" in ", fnNm))))
			}
		}()
		return xaFsAuditFnBlks(
			blks,
			alWrap((i + 1)),
			n,
			fnNm,
			isa,
			isrP,
			leafSet,
			allowPrivP,
			allowFpSimd,
			hp1,
		)
	}
}

// Audit every function in `funcs` and return map `fn-name -> priv-p`.
// local
func xaFsAuditLmodFns(funcs any, isa any, leafSet any, allowPrivP any, allowFpSimd any, privM any) any {
	if (funcs == nil) {
		return privM
	} else {
		fn := alHead(funcs)
		fnNm := xaAirFnName(fn)
		fattrs := xaAirFnAttrs(fn)
		isrP := xaAirVHasAttrP(fattrs, "isr")
		_a := func() any {
			if (alTruthy(xaAirVHasAttrP(fattrs, "noguard")) &&
				alTruthy(xaAirVHasAttrP(fattrs, "no-tc")) &&
				(xaAirFnCaps(fn) == 0)) {
				return true
			} else {
				panic(alCat("freestanding AIR-L audit: function must be noguard, no-tc, caps=0: ", fnNm))
			}
		}()
		_pt := xaFsCheckAirTys(xaAirFnParams(fn), fnNm, "param")
		_rt := xaFsCheckAirTys(xaAirFnRets(fn), fnNm, "ret")
		blks := xaAirFnBlocks(fn)
		hp := xaFsAuditFnBlks(
			blks,
			0,
			xaAirVNblks(blks),
			fnNm,
			isa,
			isrP,
			leafSet,
			allowPrivP,
			allowFpSimd,
			nil,
		)
		return xaFsAuditLmodFns(alTail(funcs), isa, leafSet, allowPrivP, allowFpSimd, alPut(privM, fnNm, hp))
	}
}

// Mandatory strict positive freestanding AIR-L audit (Section 2.3); returns map `fn-name -> priv-p`.
func xaFsAuditLmod(lmod any, isa any, leafSet any, allowPrivP any, allowFpSimd any) any {
	if (!(xaAirModData(lmod) == nil)) {
		panic("freestanding AIR-L audit: AIR module data entries are forbidden on freestanding targets")
	} else {
		return xaFsAuditLmodFns(xaAirModFuncs(lmod), isa, leafSet, allowPrivP, allowFpSimd, map[any]any{})
	}
}

// True when x86-64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
// local
func xaFsX64OpBaseP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 51, 52, 56, 57, 58, 61, 62, 63, 64, 65, 66, 67, 72, 73, 74, 75, 76, 77, 78, 120, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 148, 163, 183, 186, 187, 188, 189, 190, 191, 207, 238, 245, 246, 247, 248, 261, 263:
		return true
	default:
		return nil
	}
}

// True when x86-64 opcode `op` is in the opt-in `--allow-priv-isa` lowering matrix (`68`, `103`, `227..237`).
// local
func xaFsX64OpPrivP(op any) any {
	return ((op == 68) || (op == 103) || ((op >= 227) && (op <= 237)))
}

// Collect local label definitions `(0 lbl)` inside one x86-64 leaf IR list.
// local
func xaFsX64LocalLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaFsX64LocalLbls(
			alTail(xs),
			func() any { if (pairp(ins) && (alHead(ins) == 0)) { return alPut(m, nth(1, ins), true) }; return m }(),
		)
	}
}

// Compute 16-bit GPR write mask of an allowed freestanding x86-64 MIR instruction.
// local
func xaFsX64DefMask(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 2, 4, 11, 12, 14, 19, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 56, 57, 58, 61, 62, 67, 69, 77, 78, 120, 135, 137, 138, 139, 141, 143, 148, 163, 183, 187, 189, 207, 235, 236, 245, 246, 247, 261:
		return alWrap(alShl(1, nth(1, ins)))
	case 76, 140, 145:
		return alWrap(alShl(1, nth(2, ins)))
	case 72, 73:
		return alWrap(alShl(1, nth(3, ins)))
	case 74:
		return 1
	case 52:
		return 4
	case 63, 64, 65, 66, 68, 233, 238:
		return 5
	case 103:
		return 15
	case 227, 228, 229:
		return 1
	default:
		return 0
	}
}

// Detect x86-64 memory access `(base . disp)` (including indexed ops; indexed `rsp` fails closed) or `nil`.
// local
func xaFsX64MemBd(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 2, 14, 38, 135, 143, 245, 261:
		return alCons(nth(2, ins), nth(3, ins))
	case 3, 39, 72, 73, 74, 136, 142, 144:
		return alCons(nth(1, ins), nth(2, ins))
	case 40, 42, 44, 120, 187, 246, 247:
		b := nth(2, ins)
		d := xaIdxDisp(ins)
		if (b == 4) {
			return alCons(4, -1)
		} else {
			return alCons(b, d)
		}
	case 41, 43, 45, 188, 248:
		b := nth(1, ins)
		d := xaIdxDisp(ins)
		if (b == 4) {
			return alCons(4, -1)
		} else {
			return alCons(b, d)
		}
	case 190:
		b := nth(1, ins)
		d := nth(4, ins)
		if (b == 4) {
			return alCons(4, -1)
		} else {
			return alCons(b, d)
		}
	default:
		return nil
	}
}

// Scan x86-64 ISR prologue `(0 lbl) (18 5) (1 5 4) (20 0) [(12 4 N)] [(3 5 off reg)...]`; return `(list max-depth saved-m rest)`.
// local
func xaFsX64IsrPro(xs any, depth any, savedM any, phase any) any {
	if (xs == nil) {
		return []any{depth, savedM, nil}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((phase == 0) && (op == 0)) {
			return xaFsX64IsrPro(alTail(xs), depth, savedM, 0)
		} else if ((phase == 0) && alEqual(ins, []any{18, 5})) {
			return xaFsX64IsrPro(alTail(xs), depth, savedM, 1)
		} else if ((phase == 1) && alEqual(ins, []any{1, 5, 4})) {
			return xaFsX64IsrPro(alTail(xs), 0, savedM, 2)
		} else if ((phase == 2) && (op == 20)) {
			return xaFsX64IsrPro(alTail(xs), alWrap((depth + 8)), savedM, 2)
		} else if ((phase == 2) && (op == 18)) {
			return xaFsX64IsrPro(alTail(xs), alWrap((depth + 8)), savedM, 2)
		} else if ((phase == 2) && (op == 12) && (nth(1, ins) == 4)) {
			return xaFsX64IsrPro(alTail(xs), alWrap((depth + nth(2, ins))), savedM, 2)
		} else if ((phase == 2) && (op == 3) && (nth(1, ins) == 5) && (nth(2, ins) < 0)) {
			return xaFsX64IsrPro(alTail(xs), depth, alPut(savedM, nth(3, ins), nth(2, ins)), 2)
		} else {
			return []any{depth, savedM, xs}
		}
	}
}

// Check that every register bit set in `mask` (excluding rax/rsp/rbp) appears in `restored-m` with exact matching `saved-m` slot.
// local
func xaFsX64IsrMaskOk(mask any, r any, savedM any, restoredM any) any {
	if (r >= 16) {
		return true
	} else if ((!(r == 0)) && (!(r == 4)) && (!(r == 5)) && (!((mask & alWrap(alShl(1, r))) == 0))) {
		if (alHas(savedM, r) && alHas(restoredM, r) && alEqual(alGet(savedM, r), alGet(restoredM, r))) {
			return xaFsX64IsrMaskOk(mask, alWrap((r + 1)), savedM, restoredM)
		} else {
			return nil
		}
	} else {
		return xaFsX64IsrMaskOk(mask, alWrap((r + 1)), savedM, restoredM)
	}
}

// Walk backward from a `(21)` `ret` collecting contiguous epilogue restores `(19 5)`, `(1 4 5)`, `(2 r 5 off)`.
// local
func xaFsX64IsrEpiRestores(revPrev any, seenPop any, seenMov any, rm any) any {
	if (revPrev == nil) {
		if (alTruthy(seenPop) && alTruthy(seenMov)) {
			return rm
		} else {
			return nil
		}
	} else {
		ins := alHead(revPrev)
		if ((!alTruthy(seenPop)) && alEqual(ins, []any{19, 5})) {
			return xaFsX64IsrEpiRestores(alTail(revPrev), true, nil, rm)
		} else if (alTruthy(seenPop) && (!alTruthy(seenMov)) && alEqual(ins, []any{1, 4, 5})) {
			return xaFsX64IsrEpiRestores(alTail(revPrev), true, true, rm)
		} else if (alTruthy(seenPop) &&
			alTruthy(seenMov) &&
			(alHead(ins) == 2) &&
			(nth(2, ins) == 5) &&
			(nth(3, ins) < 0)) {
			return xaFsX64IsrEpiRestores(alTail(revPrev), true, true, alPut(rm, nth(1, ins), nth(3, ins)))
		} else {
			if (alTruthy(seenPop) && alTruthy(seenMov)) {
				return rm
			} else {
				return nil
			}
		}
	}
}

// Build set of saved byte offsets from `saved-m` (`reg -> off`) for ISR body save-slot write protection.
// local
func xaFsSavedOffSet(ks any, savedM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaFsSavedOffSet(alTail(ks), savedM, alPut(acc, alGet(savedM, alHead(ks)), true))
	}
}

// True when x86-64 instruction `ins` writes memory through `rbp` (reg 5) at offset `off` in `soff-m` (or indexed `rbp`).
// local
func xaFsX64ClobbersSlotP(ins any, soffM any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 3, 39, 72, 73, 74, 136, 142, 144:
		return ((nth(1, ins) == 5) && alHas(soffM, nth(2, ins)))
	case 41, 43, 45, 188, 190, 248:
		return (nth(1, ins) == 5)
	default:
		return nil
	}
}

// Audit one x86-64 leaf's MIR against positive opcode allowlist, call/jump targets, red-zone, trap ABI, and ISR discipline.
// local
func xaFsAuditX64FnLoop(xs any, fnNm any, locM any, callM any, isrP any, allowPriv any, allowFp any, extTrapP any, framed any, depth any, maxDepth any, spOff any, fpOff any, proSp any, prevTerm any, clob any, revPrev any, soffM any, bodyXs any) any {
	if (xs == nil) {
		return alCons(clob, revPrev)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		inBody := ((!alTruthy(isrP)) || (bodyXs == nil) || alEq(xs, bodyXs))
		nextBody := func() any { if (alTruthy(isrP) && pairp(bodyXs) && alEq(xs, bodyXs)) { return nil }; return bodyXs }()
		curSp := func() any { if ((op == 0) && alTruthy(prevTerm)) { return proSp }; return spOff }()
		_opOk := func() any {
			if alTruthy(xaFsX64OpBaseP(op)) {
				if ((op == 186) && (!(numberp(nth(1, ins)) && (nth(1, ins) >= 0) && (nth(1, ins) <= 2)))) {
					panic(alCat("freestanding MIR audit: invalid x86-64 fence kind in ", fnNm))
				} else {
					return true
				}
			} else if (op == 69) {
				if (alTruthy(allowFp) && (!alTruthy(isrP))) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: popcnt forbidden in ", fnNm))
				}
			} else if alTruthy(xaFsX64OpPrivP(op)) {
				if alTruthy(allowPriv) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: privileged x86-64 op ", alCat(alStr(op), alCat(" requires --allow-priv-isa in ", fnNm))))
				}
			} else {
				panic(alCat("freestanding MIR audit: disallowed x86-64 opcode ", alCat(alStr(op), alCat(" in ", fnNm))))
			}
		}()
		_tgtOk := func() any {
			if ((op == 5) || (op == 6)) {
				t0 := nth(2, ins)
				if (alHas(locM, t0) || ((!alTruthy(extTrapP)) && alEqual(t0, "rt_prim_oob"))) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: disallowed x86-64 jcc target ", alCat(alStr(t0), alCat(" in ", fnNm))))
				}
			} else if ((op == 7) || (op == 8)) {
				t0 := nth(1, ins)
				if (alHas(locM, t0) ||
					((!alTruthy(extTrapP)) && alEqual(t0, "rt_prim_oob")) ||
					((op == 7) &&
						(!alTruthy(isrP)) &&
						alHas(callM, t0) &&
						(!(alEqual(t0, "rt_prim_oob"))) &&
						(!(alEqual(t0, fnNm))) &&
						(curSp == 0))) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: disallowed x86-64 jmp target ", alCat(alStr(t0), alCat(" in ", fnNm))))
				}
			} else if (op == 9) {
				t0 := nth(1, ins)
				if (!(alHas(callM, t0))) {
					panic(alCat("freestanding MIR audit: disallowed x86-64 call target ", alCat(alStr(t0), alCat(" in ", fnNm))))
				} else if (alTruthy(extTrapP) && alEqual(t0, "rt_prim_oob")) {
					if (pairp(r1) && alEqual(alHead(r1), []any{75})) {
						return true
					} else {
						panic(alCat("freestanding MIR audit: external call rt_prim_oob missing trailing (75) trap tail in ", fnNm))
					}
				} else {
					return true
				}
			} else {
				return true
			}
		}()
		isFpSet := (alEqual(ins, []any{1, 5, 4}) && pairp(revPrev) && alEqual(alHead(revPrev), []any{18, 5}))
		framed1 := alOr(framed, func() any { return isFpSet })
		fpOff1 := func() any { if alTruthy(isFpSet) { return curSp }; return fpOff }()
		spOff1 := func() any {
			if ((op == 18) || (op == 20)) {
				return alWrap((curSp + 8))
			} else if (op == 19) {
				return alWrap((curSp - 8))
			} else if ((op == 12) && (nth(1, ins) == 4) && numberp(nth(2, ins))) {
				return alWrap((curSp + nth(2, ins)))
			} else if ((op == 11) && (nth(1, ins) == 4) && numberp(nth(2, ins))) {
				return alWrap((curSp - nth(2, ins)))
			} else if (alEqual(ins, []any{1, 4, 5}) && (fpOff1 >= 0)) {
				return fpOff1
			} else {
				return curSp
			}
		}()
		proSp1 := func() any {
			if ((proSp == -1) &&
				(!((op == 0) ||
					(op == 18) ||
					(op == 20) ||
					alEqual(ins, []any{1, 5, 4}) ||
					((op == 12) && (nth(1, ins) == 4))))) {
				return curSp
			} else {
				return proSp
			}
		}()
		term1 := ((op == 7) || (op == 8) || (op == 21) || (op == 75))
		depth1 := func() any {
			if alTruthy(isFpSet) {
				return 0
			} else if ((op == 18) || (op == 20)) {
				return alWrap((depth + 8))
			} else if (op == 19) {
				if (depth >= 8) {
					return alWrap((depth - 8))
				} else {
					return 0
				}
			} else if ((op == 12) && (nth(1, ins) == 4) && numberp(nth(2, ins))) {
				return alWrap((depth + nth(2, ins)))
			} else if ((op == 11) && (nth(1, ins) == 4) && numberp(nth(2, ins))) {
				if (depth >= nth(2, ins)) {
					return alWrap((depth - nth(2, ins)))
				} else {
					return 0
				}
			} else if alEqual(ins, []any{1, 4, 5}) {
				return 0
			} else {
				return depth
			}
		}()
		md1 := func() any { if (depth1 > maxDepth) { return depth1 }; return maxDepth }()
		mbd := xaFsX64MemBd(ins)
		_rz := func() any {
			if (mbd == nil) {
				return true
			} else {
				b := alHead(mbd)
				d := alTail(mbd)
				if ((b == 4) && (d < 0)) {
					panic(alCat("freestanding MIR audit: x86-64 red-zone [rsp", alCat(alStr(d), alCat("] forbidden in ", fnNm))))
				} else if ((b == 5) && (d < 0) && ((!alTruthy(framed1)) || (d < alWrap((0 - md1))))) {
					panic(alCat("freestanding MIR audit: x86-64 out-of-frame [rbp", alCat(alStr(d), alCat("] in ", fnNm))))
				} else {
					return true
				}
			}
		}()
		_isrw := func() any { if (alTruthy(isrP) && alTruthy(inBody) && alTruthy(xaFsX64ClobbersSlotP(ins, soffM))) { return func() any { panic(alCat("freestanding MIR audit: x86-64 ISR body overwrites saved GPR slot in ", fnNm)) }() }; return true }()
		clob1 := (clob | xaFsX64DefMask(ins))
		return xaFsAuditX64FnLoop(
			r1,
			fnNm,
			locM,
			callM,
			isrP,
			allowPriv,
			allowFp,
			extTrapP,
			framed1,
			depth1,
			md1,
			spOff1,
			fpOff1,
			proSp1,
			term1,
			clob1,
			alCons(ins, revPrev),
			soffM,
			nextBody,
		)
	}
}

// Verify all `(21)` `ret` sites in an x86-64 ISR leaf restore every clobbered non-rax GPR.
// local
func xaFsAuditX64IsrRets(xs any, fnNm any, clob any, savedM any, revPrev any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		if (alHead(ins) == 21) {
			rm := xaFsX64IsrEpiRestores(revPrev, nil, nil, map[any]any{})
			if ((!(rm == nil)) && alTruthy(xaFsX64IsrMaskOk(clob, 0, savedM, rm))) {
				return xaFsAuditX64IsrRets(alTail(xs), fnNm, clob, savedM, alCons(ins, revPrev))
			} else {
				panic(alCat("freestanding MIR audit: x86-64 ISR leaf fails to restore clobbered GPRs before ret in ", fnNm))
			}
		} else {
			return xaFsAuditX64IsrRets(alTail(xs), fnNm, clob, savedM, alCons(ins, revPrev))
		}
	}
}

// Audit all x86-64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
// local
func xaFsAuditX64Mir(irs any, leaves any, callM any, allowPriv any, allowFp any, extTrapP any) any {
	if ((irs == nil) && (leaves == nil)) {
		return true
	} else if ((irs == nil) || (leaves == nil)) {
		panic("freestanding MIR audit: x86-64 compiled leaf count does not match source leaf metadata")
	} else {
		ir := alHead(irs)
		lf := alHead(leaves)
		fnNm := nth(0, lf)
		isrP := nth(4, lf)
		_pair := func() any { if (pairp(ir) && (alHead(alHead(ir)) == 0) && alEqual(nth(1, alHead(ir)), fnNm)) { return true }; return func() any { panic(alCat("freestanding MIR audit: x86-64 leaf entry label mismatch for ", fnNm)) }() }()
		locM := xaFsX64LocalLbls(ir, map[any]any{})
		pro := func() any { if alTruthy(isrP) { return xaFsX64IsrPro(ir, 0, map[any]any{}, 0) }; return nil }()
		savedM := func() any { if alTruthy(isrP) { return nth(1, pro) }; return map[any]any{} }()
		soffM := func() any { if alTruthy(isrP) { return xaFsSavedOffSet(mapKeys(savedM), savedM, map[any]any{}) }; return map[any]any{} }()
		bodyXs := func() any { if alTruthy(isrP) { return nth(2, pro) }; return nil }()
		ar := xaFsAuditX64FnLoop(
			ir,
			fnNm,
			locM,
			callM,
			isrP,
			allowPriv,
			allowFp,
			extTrapP,
			nil,
			0,
			0,
			0,
			-1,
			-1,
			nil,
			0,
			nil,
			soffM,
			bodyXs,
		)
		_isr := func() any { if (!alTruthy(isrP)) { return true }; return xaFsAuditX64IsrRets(ir, fnNm, alHead(ar), savedM, nil) }()
		return xaFsAuditX64Mir(alTail(irs), alTail(leaves), callM, allowPriv, allowFp, extTrapP)
	}
}

// True when AArch64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
// local
func xaFsA64OpBaseP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("nop"), alSym("movz"), alSym("movk"), alSym("movn"), alSym("mov-rr"), alSym("add-r"), alSym("adds-r"), alSym("sub-r"), alSym("subs-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("add-ext"), alSym("sub-ext"), alSym("cmp-sp"), alSym("add-i"), alSym("add-i12"), alSym("sub-i"), alSym("sub-i12"), alSym("adds-i"), alSym("adds-i12"), alSym("subs-i"), alSym("subs-i12"), alSym("cmp-r"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("cmp-i"), alSym("ccmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("cmp-r-asr63"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mvn-r"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("neg-r"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("tst-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"), alSym("tst-bm0"), alSym("mul"), alSym("madd"), alSym("msub"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("adcs"), alSym("adc"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("ror-i32"), alSym("ror-i64"), alSym("ubfm"), alSym("sbfm"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("cset"), alSym("ldur-x"), alSym("stur-x"), alSym("ldur-w"), alSym("stur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("stur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("stur-b"), alSym("ldursb-x"), alSym("ldr-x"), alSym("str-x"), alSym("ldr-w"), alSym("str-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("str-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("str-b"), alSym("ldrsb-x"), alSym("ldr-rx"), alSym("str-rx"), alSym("ldr-rw"), alSym("str-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("str-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("str-rb"), alSym("ldrsb-rx"), alSym("stp-pre"), alSym("ldp-post"), alSym("stp-off"), alSym("ldp-off"), alSym("ldar-x"), alSym("stlr-x"), alSym("ldaxr-x"), alSym("stlxr-x"), alSym("ldar-w"), alSym("stlr-w"), alSym("ldaxr-w"), alSym("stlxr-w"), alSym("ldar-h"), alSym("stlr-h"), alSym("ldaxr-h"), alSym("stlxr-h"), alSym("ldar-b"), alSym("stlr-b"), alSym("ldaxr-b"), alSym("stlxr-b"), alSym("clrex"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-sy"), alSym("brk"), alSym("b"), alSym("b-far"), alSym("bl"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("ret"):
		return true
	default:
		return nil
	}
}

// True when `enc15` is one of the 21 readable (`ro`/`rw`) `xa-air-a64-sysreg-info` encodings.
// local
func xaFsA64SysregReadOkP(enc any) any {
	return alAnd(
		numberp(enc),
		func() any {
			return func() any {
				__xar_case_k := enc
				switch __xar_case_k {
				case 24322, 24320, 24345, 24346, 24344, 16389, 16432, 22816, 22817, 16944, 17984, 17986, 17987, 18011, 18016, 18018, 18019, 18020, 18021, 18022, 18023:
					return true
				default:
					return nil
				}
			}()
		},
	)
}

// True when `enc15` is one of the 16 writable (`wo`/`rw`) `xa-air-a64-sysreg-info` encodings.
// local
func xaFsA64SysregWriteOkP(enc any) any {
	return alAnd(
		numberp(enc),
		func() any {
			return func() any {
				__xar_case_k := enc
				switch __xar_case_k {
				case 24345, 24346, 24344, 16944, 17985, 17987, 18009, 18013, 18014, 18015, 18017, 18019, 18020, 18021, 18022, 18023:
					return true
				default:
					return nil
				}
			}()
		},
	)
}

// True when AArch64 opcode `op` is in the opt-in `--allow-fp-simd` popcnt sequence.
// local
func xaFsA64OpFpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fmov-dx"), alSym("cnt-8b"), alSym("addv-8b"), alSym("fmov-xd"):
		return true
	default:
		return nil
	}
}

// True when AArch64 instruction `ins` is in the opt-in `--allow-priv-isa` lowering matrix (enforcing sysreg direction).
// local
func xaFsA64PrivOkP(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("mrs-sysreg"):
		return alAnd((xaListLen(ins) == 3), func() any { return xaFsA64SysregReadOkP(nth(2, ins)) })
	case alSym("msr-sysreg"):
		return alAnd((xaListLen(ins) == 3), func() any { return xaFsA64SysregWriteOkP(nth(2, ins)) })
	case alSym("hvc"), alSym("smc"):
		return ((xaListLen(ins) == 2) && alEqual(nth(1, ins), 0))
	case alSym("wfi"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("isb"):
		return true
	default:
		return nil
	}
}

// Collect local label definitions `(lbl L)` inside one AArch64 leaf IR list.
// local
func xaFsA64LocalLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaFsA64LocalLbls(
			alTail(xs),
			func() any { if (pairp(ins) && alEq(alHead(ins), alSym("lbl"))) { return alPut(m, nth(1, ins), true) }; return m }(),
		)
	}
}

// Return list of GPR register numbers touched by AArch64 instruction `ins` (excluding immediates/labels/FP regs).
// local
func xaFsA64GprOps(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("nop"), alSym("ret"), alSym("b"), alSym("b-far"), alSym("bl"), alSym("bcond"), alSym("bcond-far"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-sy"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("isb"), alSym("wfi"), alSym("clrex"), alSym("brk"), alSym("hvc"), alSym("smc"), alSym("cnt-8b"), alSym("addv-8b"):
		return nil
	case alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("cset"), alSym("movz"), alSym("movk"), alSym("movn"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("mrs-sysreg"), alSym("msr-sysreg"), alSym("fmov-xd"):
		return []any{nth(1, ins)}
	case alSym("fmov-dx"):
		return []any{nth(2, ins)}
	case alSym("mov-rr"), alSym("neg-r"), alSym("mvn-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("cmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"), alSym("add-i"), alSym("add-i12"), alSym("sub-i"), alSym("sub-i12"), alSym("adds-i"), alSym("adds-i12"), alSym("subs-i"), alSym("subs-i12"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("ror-i32"), alSym("ror-i64"), alSym("ldur-x"), alSym("stur-x"), alSym("ldur-w"), alSym("stur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("stur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("stur-b"), alSym("ldursb-x"), alSym("ldr-x"), alSym("str-x"), alSym("ldr-w"), alSym("str-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("str-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("str-b"), alSym("ldrsb-x"), alSym("ldar-x"), alSym("stlr-x"), alSym("ldaxr-x"), alSym("ldar-w"), alSym("stlr-w"), alSym("ldaxr-w"), alSym("ldar-h"), alSym("stlr-h"), alSym("ldaxr-h"), alSym("ldar-b"), alSym("stlr-b"), alSym("ldaxr-b"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		return []any{nth(1, ins), nth(2, ins)}
	case alSym("add-r"), alSym("adds-r"), alSym("sub-r"), alSym("subs-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("add-ext"), alSym("sub-ext"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("adcs"), alSym("adc"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("str-rx"), alSym("ldr-rw"), alSym("str-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("str-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("str-rb"), alSym("ldrsb-rx"), alSym("stp-pre"), alSym("ldp-post"), alSym("stp-off"), alSym("ldp-off"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return []any{nth(1, ins), nth(2, ins), nth(3, ins)}
	case alSym("madd"), alSym("msub"):
		return []any{nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins)}
	default:
		return nil
	}
}

// Return list of destination GPRs written by AArch64 instruction `ins` (excluding stores/compares/branches).
// local
func xaFsA64DefGprs(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("nop"), alSym("ret"), alSym("b"), alSym("b-far"), alSym("bl"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("cmp-i"), alSym("ccmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("tst-bm"), alSym("tst-bm0"), alSym("stur-x"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"), alSym("str-x"), alSym("str-w"), alSym("str-h"), alSym("str-b"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("stp-pre"), alSym("stp-off"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-sy"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("isb"), alSym("wfi"), alSym("clrex"), alSym("brk"), alSym("msr-sysreg"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("fmov-dx"), alSym("cnt-8b"), alSym("addv-8b"):
		return nil
	case alSym("hvc"), alSym("smc"):
		return []any{0, 1, 2, 3}
	case alSym("ldp-post"), alSym("ldp-off"):
		return []any{nth(1, ins), nth(2, ins)}
	case alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"):
		return []any{nth(1, ins)}
	case alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return []any{nth(2, ins)}
	default:
		return []any{nth(1, ins)}
	}
}

// True when any integer in `rs` equals `target-r`.
// local
func xaFsIntInP(rs any, targetR any) any {
	if (rs == nil) {
		return nil
	} else if alEqual(alHead(rs), targetR) {
		return true
	} else {
		return xaFsIntInP(alTail(rs), targetR)
	}
}

// Add register numbers `rs` (0..30) into 31-bit bitmask `acc`.
// local
func xaFsAddRegBits(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		r := alHead(rs)
		return xaFsAddRegBits(
			alTail(rs),
			func() any { if (numberp(r) && (r >= 0) && (r < 31)) { return (acc | alWrap(alShl(1, r))) }; return acc }(),
		)
	}
}

// Scan AArch64 ISR prologue saves (`stp-off r1 r2 29 k`, `stur-x r 29 off`) into `(cons saved-m body-xs)`.
// local
func xaFsA64IsrPro(xs any, savedM any, phase any) any {
	if (xs == nil) {
		return alCons(savedM, nil)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((phase == 0) && alEq(op, alSym("lbl"))) {
			return xaFsA64IsrPro(alTail(xs), savedM, 0)
		} else if ((phase == 0) &&
			alEq(op, alSym("stp-pre")) &&
			(nth(1, ins) == 29) &&
			(nth(2, ins) == 30) &&
			(nth(3, ins) == 31)) {
			return xaFsA64IsrPro(alTail(xs), savedM, 1)
		} else if ((phase == 1) && alEqual(ins, []any{alSym("mov-rr"), 29, 31})) {
			return xaFsA64IsrPro(alTail(xs), savedM, 2)
		} else if ((phase == 2) && alEq(op, alSym("sub-i")) && (nth(1, ins) == 31) && (nth(2, ins) == 31)) {
			return xaFsA64IsrPro(alTail(xs), savedM, 2)
		} else if ((phase == 2) && alEq(op, alSym("stp-off")) && (nth(3, ins) == 29)) {
			r1 := nth(1, ins)
			r2 := nth(2, ins)
			boff := alWrap((nth(4, ins) * 8))
			m1 := func() any { if (r1 < 31) { return alPut(savedM, r1, boff) }; return savedM }()
			m2 := func() any { if (r2 < 31) { return alPut(m1, r2, alWrap((boff + 8))) }; return m1 }()
			return xaFsA64IsrPro(alTail(xs), m2, 2)
		} else if ((phase == 2) && alEq(op, alSym("stur-x")) && (nth(2, ins) == 29)) {
			return xaFsA64IsrPro(alTail(xs), alPut(savedM, nth(1, ins), nth(3, ins)), 2)
		} else {
			return alCons(savedM, xs)
		}
	}
}

// Walk backward from an AArch64 `(ret)` collecting epilogue restores (`ldp-post`, `mov-rr 31 29`, `ldp-off`, `ldur-x`).
// local
func xaFsA64IsrEpiRestores(revPrev any, seenLdp any, seenMov any, rm any) any {
	if (revPrev == nil) {
		if (alTruthy(seenLdp) && alTruthy(seenMov)) {
			return rm
		} else {
			return nil
		}
	} else {
		ins := alHead(revPrev)
		op := alHead(ins)
		if ((!alTruthy(seenLdp)) &&
			alEq(op, alSym("ldp-post")) &&
			(nth(1, ins) == 29) &&
			(nth(2, ins) == 30) &&
			(nth(3, ins) == 31)) {
			return xaFsA64IsrEpiRestores(alTail(revPrev), true, nil, rm)
		} else if (alTruthy(seenLdp) && (!alTruthy(seenMov)) && alEqual(ins, []any{alSym("mov-rr"), 31, 29})) {
			return xaFsA64IsrEpiRestores(alTail(revPrev), true, true, rm)
		} else if (alTruthy(seenLdp) && alTruthy(seenMov) && alEq(op, alSym("ldp-off")) && (nth(3, ins) == 29)) {
			r1 := nth(1, ins)
			r2 := nth(2, ins)
			boff := alWrap((nth(4, ins) * 8))
			m1 := func() any { if (r1 < 31) { return alPut(rm, r1, boff) }; return rm }()
			m2 := func() any { if (r2 < 31) { return alPut(m1, r2, alWrap((boff + 8))) }; return m1 }()
			return xaFsA64IsrEpiRestores(alTail(revPrev), true, true, m2)
		} else if (alTruthy(seenLdp) && alTruthy(seenMov) && alEq(op, alSym("ldur-x")) && (nth(2, ins) == 29)) {
			return xaFsA64IsrEpiRestores(alTail(revPrev), true, true, alPut(rm, nth(1, ins), nth(3, ins)))
		} else {
			if (alTruthy(seenLdp) && alTruthy(seenMov)) {
				return rm
			} else {
				return nil
			}
		}
	}
}

// Verify every bit in `mask` (excluding x0, x29, x30) is saved and restored at identical byte offset.
// local
func xaFsA64IsrMaskOk(mask any, r any, savedM any, restoredM any) any {
	if (r >= 29) {
		return true
	} else if ((!(r == 0)) && (!((mask & alWrap(alShl(1, r))) == 0))) {
		if (alHas(savedM, r) && alHas(restoredM, r) && alEqual(alGet(savedM, r), alGet(restoredM, r))) {
			return xaFsA64IsrMaskOk(mask, alWrap((r + 1)), savedM, restoredM)
		} else {
			return nil
		}
	} else {
		return xaFsA64IsrMaskOk(mask, alWrap((r + 1)), savedM, restoredM)
	}
}

// Audit all `(ret)` sites of one AArch64 ISR leaf against its prologue `saved-m` and body `clob` mask.
// local
func xaFsAuditA64IsrRets(xs any, fnNm any, clob any, savedM any, revPrev any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		if alEq(alHead(ins), alSym("ret")) {
			rm := xaFsA64IsrEpiRestores(revPrev, nil, nil, map[any]any{})
			if ((!(rm == nil)) && alTruthy(xaFsA64IsrMaskOk(clob, 0, savedM, rm))) {
				return xaFsAuditA64IsrRets(alTail(xs), fnNm, clob, savedM, alCons(ins, revPrev))
			} else {
				panic(alCat("freestanding MIR audit: AArch64 ISR leaf fails to restore clobbered GPRs before ret in ", fnNm))
			}
		} else {
			return xaFsAuditA64IsrRets(alTail(xs), fnNm, clob, savedM, alCons(ins, revPrev))
		}
	}
}

// True when AArch64 instruction `ins` writes memory through `x29` at a byte offset in ISR `soff-m` (or indexed `x29`).
// local
func xaFsA64ClobbersSlotP(ins any, soffM any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stur-x"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"):
		return ((nth(2, ins) == 29) && alHas(soffM, nth(3, ins)))
	case alSym("str-x"), alSym("str-w"), alSym("str-h"), alSym("str-b"):
		return ((nth(2, ins) == 29) && alHas(soffM, alWrap((nth(3, ins) * 8))))
	case alSym("stp-off"):
		return alAnd(
			(nth(3, ins) == 29),
			func() any {
				return func() any {
					boff := alWrap((nth(4, ins) * 8))
					return (alHas(soffM, boff) || alHas(soffM, alWrap((boff + 8))))
				}()
			},
		)
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
		return (nth(2, ins) == 29)
	default:
		return nil
	}
}

// Check AArch64 `sp` (31) and `x29` (29) frame/red-zone bounds for one memory instruction `ins`.
// local
func xaFsA64CheckRz(ins any, framed any, depth any, fnNm any) any {
	op := alHead(ins)
	if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("ldur-x"), alSym("stur-x"), alSym("ldur-w"), alSym("stur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("stur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("stur-b"), alSym("ldursb-x"):
			return true
		default:
			return nil
		}
	}()) {
		b := nth(2, ins)
		off := nth(3, ins)
		if ((b == 31) && (off < 0)) {
			panic(alCat("freestanding MIR audit: AArch64 red-zone access below sp in ", fnNm))
		} else if ((b == 29) && ((!alTruthy(framed)) || (off < alWrap((0 - depth))))) {
			panic(alCat("freestanding MIR audit: AArch64 out-of-frame x29 access in ", fnNm))
		} else {
			return true
		}
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("stp-off"), alSym("ldp-off"):
			return true
		default:
			return nil
		}
	}()) {
		b := nth(3, ins)
		boff := alWrap((nth(4, ins) * 8))
		if ((b == 31) && (boff < 0)) {
			panic(alCat("freestanding MIR audit: AArch64 negative stp-off/ldp-off on sp in ", fnNm))
		} else if ((b == 29) && ((!alTruthy(framed)) || (boff < alWrap((0 - depth))))) {
			panic(alCat("freestanding MIR audit: AArch64 out-of-frame x29 stp-off/ldp-off in ", fnNm))
		} else {
			return true
		}
	} else if (alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("ldr-rx"), alSym("str-rx"), alSym("ldr-rw"), alSym("str-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("str-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("str-rb"), alSym("ldrsb-rx"):
				return true
			default:
				return nil
			}
		}()) &&
		((nth(2, ins) == 31) || (nth(2, ins) == 29))) {
		panic(alCat("freestanding MIR audit: AArch64 indexed access on sp/x29 forbidden in ", fnNm))
	} else {
		return true
	}
}

// Audit one AArch64 leaf's MIR against positive opcode allowlist, x28/x18 bans, sp/x29 red-zone, ISR slots, trap ABI, and targets.
// local
func xaFsAuditA64FnLoop(xs any, fnNm any, locM any, callM any, isrP any, allowPriv any, allowFp any, extTrapP any, framed any, depth any, maxDepth any, clob any, soffM any, bodyXs any) any {
	if (xs == nil) {
		return clob
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		inBody := ((!alTruthy(isrP)) || (bodyXs == nil) || alEq(xs, bodyXs))
		nextBody := func() any { if (alTruthy(isrP) && pairp(bodyXs) && alEq(xs, bodyXs)) { return nil }; return bodyXs }()
		_opOk := func() any {
			if alTruthy(xaFsA64OpBaseP(op)) {
				return true
			} else if alTruthy(xaFsA64OpFpP(op)) {
				if (alTruthy(allowFp) && (!alTruthy(isrP))) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: AArch64 FP/SIMD op forbidden in ", fnNm))
				}
			} else if alTruthy(xaFsA64PrivOkP(ins)) {
				if alTruthy(allowPriv) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: privileged AArch64 op ", alCat(alStr(op), alCat(" requires --allow-priv-isa in ", fnNm))))
				}
			} else {
				panic(alCat("freestanding MIR audit: disallowed AArch64 opcode ", alCat(alStr(op), alCat(" in ", fnNm))))
			}
		}()
		gops := xaFsA64GprOps(ins)
		_x28 := func() any { if alTruthy(xaFsIntInP(gops, 28)) { return func() any { panic(alCat("freestanding MIR audit: TC register x28 forbidden in ", fnNm)) }() }; return true }()
		_x18 := func() any { if (alTruthy(isrP) && alTruthy(xaFsIntInP(gops, 18))) { return func() any { panic(alCat("freestanding MIR audit: x18 forbidden in (attrs isr) leaf ", fnNm)) }() }; return true }()
		framed1 := alOr(framed, func() any { return alEqual(ins, []any{alSym("mov-rr"), 29, 31}) })
		depth1 := func() any {
			if alEqual(ins, []any{alSym("mov-rr"), 29, 31}) {
				return 0
			} else if ((alEq(op, alSym("sub-i")) || alEq(op, alSym("sub-i12"))) &&
				(nth(1, ins) == 31) &&
				(nth(2, ins) == 31)) {
				return alWrap((depth + func() any { if alEq(op, alSym("sub-i12")) { return alWrap(alShl(nth(3, ins), 12)) }; return nth(3, ins) }()))
			} else if ((alEq(op, alSym("add-i")) || alEq(op, alSym("add-i12"))) &&
				(nth(1, ins) == 31) &&
				(nth(2, ins) == 31)) {
				d := func() any { if alEq(op, alSym("add-i12")) { return alWrap(alShl(nth(3, ins), 12)) }; return nth(3, ins) }()
				if (depth >= d) {
					return alWrap((depth - d))
				} else {
					return 0
				}
			} else if alEqual(ins, []any{alSym("mov-rr"), 31, 29}) {
				return 0
			} else {
				return depth
			}
		}()
		md1 := func() any { if (depth1 > maxDepth) { return depth1 }; return maxDepth }()
		_rz := xaFsA64CheckRz(ins, framed1, md1, fnNm)
		_isrw := func() any { if (alTruthy(isrP) && alTruthy(inBody) && alTruthy(xaFsA64ClobbersSlotP(ins, soffM))) { return func() any { panic(alCat("freestanding MIR audit: AArch64 ISR body overwrites saved GPR slot in ", fnNm)) }() }; return true }()
		_tgt := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("b"), alSym("b-far"):
				if (alHas(locM, nth(1, ins)) || ((!alTruthy(extTrapP)) && alEqual(nth(1, ins), "rt_prim_oob"))) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: disallowed AArch64 branch target ", alCat(alStr(nth(1, ins)), alCat(" in ", fnNm))))
				}
			case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"):
				if (alHas(locM, nth(2, ins)) || ((!alTruthy(extTrapP)) && alEqual(nth(2, ins), "rt_prim_oob"))) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: disallowed AArch64 cond-branch target ", alCat(alStr(nth(2, ins)), alCat(" in ", fnNm))))
				}
			case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
				if (alHas(locM, nth(3, ins)) || ((!alTruthy(extTrapP)) && alEqual(nth(3, ins), "rt_prim_oob"))) {
					return true
				} else {
					panic(alCat("freestanding MIR audit: disallowed AArch64 tbz/tbnz target ", alCat(alStr(nth(3, ins)), alCat(" in ", fnNm))))
				}
			case alSym("bl"):
				t0 := nth(1, ins)
				if (!(alHas(callM, t0))) {
					panic(alCat("freestanding MIR audit: disallowed AArch64 bl target ", alCat(alStr(t0), alCat(" in ", fnNm))))
				} else if (alTruthy(extTrapP) && alEqual(t0, "rt_prim_oob")) {
					if (pairp(r1) && alEqual(alHead(r1), []any{alSym("brk"), 0})) {
						return true
					} else {
						panic(alCat("freestanding MIR audit: external bl rt_prim_oob missing trailing (brk 0) in ", fnNm))
					}
				} else {
					return true
				}
			default:
				return true
			}
		}()
		clob1 := xaFsAddRegBits(xaFsA64DefGprs(ins), clob)
		return xaFsAuditA64FnLoop(
			r1,
			fnNm,
			locM,
			callM,
			isrP,
			allowPriv,
			allowFp,
			extTrapP,
			framed1,
			depth1,
			md1,
			clob1,
			soffM,
			nextBody,
		)
	}
}

// Audit all AArch64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
// local
func xaFsAuditA64Mir(irs any, leaves any, callM any, allowPriv any, allowFp any, extTrapP any) any {
	if ((irs == nil) && (leaves == nil)) {
		return true
	} else if ((irs == nil) || (leaves == nil)) {
		panic("freestanding MIR audit: AArch64 compiled leaf count does not match source leaf metadata")
	} else {
		ir := alHead(irs)
		lf := alHead(leaves)
		fnNm := nth(0, lf)
		isrP := nth(4, lf)
		_pair := func() any { if (pairp(ir) && alEq(alHead(alHead(ir)), alSym("lbl")) && alEqual(nth(1, alHead(ir)), fnNm)) { return true }; return func() any { panic(alCat("freestanding MIR audit: AArch64 leaf entry label mismatch for ", fnNm)) }() }()
		locM := xaFsA64LocalLbls(ir, map[any]any{})
		pro := func() any { if alTruthy(isrP) { return xaFsA64IsrPro(ir, map[any]any{}, 0) }; return nil }()
		savedM := func() any { if alTruthy(isrP) { return alHead(pro) }; return map[any]any{} }()
		soffM := func() any { if alTruthy(isrP) { return xaFsSavedOffSet(mapKeys(savedM), savedM, map[any]any{}) }; return map[any]any{} }()
		bodyXs := func() any { if alTruthy(isrP) { return alTail(pro) }; return nil }()
		clob := xaFsAuditA64FnLoop(
			ir,
			fnNm,
			locM,
			callM,
			isrP,
			allowPriv,
			allowFp,
			extTrapP,
			nil,
			0,
			0,
			0,
			soffM,
			bodyXs,
		)
		_isr := func() any { if (!alTruthy(isrP)) { return true }; return xaFsAuditA64IsrRets(ir, fnNm, clob, savedM, nil) }()
		return xaFsAuditA64Mir(alTail(irs), alTail(leaves), callM, allowPriv, allowFp, extTrapP)
	}
}

// Mandatory strict positive final-MIR audit for both x86-64 and AArch64 freestanding targets.
func xaFsAuditMir(irs any, leaves any, isa any, callM any, allowPriv any, allowFp any, extTrapP any) any {
	if alEqual(isa, "x86-64") {
		return xaFsAuditX64Mir(irs, leaves, callM, allowPriv, allowFp, extTrapP)
	} else {
		return xaFsAuditA64Mir(irs, leaves, callM, allowPriv, allowFp, extTrapP)
	}
}

// Strip backend alignment directives from an x86-64 leaf IR list, keeping only the FIRST internal `(51)` (`align16`,
// downgrading `(191)` to `(51)`) after the leaf entry label when `keep-a16` is true (`-O2` with `--leaf-align >= 16`).
// local
func xaFsX64StripAlign(xs any, keepA16 any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 50) {
			return xaFsX64StripAlign(alTail(xs), keepA16, acc)
		} else if ((op == 51) || (op == 191)) {
			if (alTruthy(keepA16) && pairp(acc)) {
				return xaFsX64StripAlign(alTail(xs), nil, alCons([]any{51}, acc))
			} else {
				return xaFsX64StripAlign(alTail(xs), keepA16, acc)
			}
		} else {
			return xaFsX64StripAlign(alTail(xs), keepA16, alCons(ins, acc))
		}
	}
}

// Return the first x86-64 MIR instruction in `xs` that is not a flag-non-reading label/move/load/lea/pop/shift, or `nil`.
// local
func xaFsX64NextReal(xs any) any {
	if (xs == nil) {
		return nil
	} else {
		op := alHead(alHead(xs))
		if ((op == 0) ||
			(op == 1) ||
			(op == 2) ||
			(op == 4) ||
			(op == 14) ||
			(op == 19) ||
			(op == 34) ||
			(op == 35) ||
			(op == 36) ||
			(op == 57) ||
			(op == 58) ||
			(op == 67) ||
			(op == 141) ||
			(op == 148)) {
			return xaFsX64NextReal(alTail(xs))
		} else {
			return alHead(xs)
		}
	}
}

// True when x86-64 MIR instruction `ins` unconditionally overwrites arithmetic flags or returns (`21`).
// Shifts are excluded because a 0-count shift leaves EFLAGS unchanged.
// local
func xaFsX64FlagsDeadP(ins any) any {
	if (ins == nil) {
		return nil
	} else {
		op := alHead(ins)
		return ((op == 10) ||
			(op == 11) ||
			(op == 12) ||
			(op == 13) ||
			(op == 21) ||
			(op == 22) ||
			(op == 23) ||
			(op == 24) ||
			(op == 26) ||
			(op == 27) ||
			(op == 28) ||
			(op == 31) ||
			(op == 77))
	}
}

// Strength-reduce `(77 d s 10) (23 d r)` -> two 1-cycle `lea-sib`s, fold `(14 t r disp) (187 d1 b1 t) (187 t b2 t)` ->
// direct displaced SIB loads (when folded disp fits signed imm32), fold `(35 r 3) (34 r 3)` -> `(31 r -8)`,
// `(34 r 1) (12 r 1)` -> `(148 r r r 0 -1)`, shrink `(31 r 255)` -> `(141 r)`, and `(33 r -1)` -> `(62 r)` when flags dead.
// local
func xaFsX64PeepMul10(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		alTruthy(func() any {
			i0 := alHead(xs)
			i1 := nth(1, xs)
			i2 := nth(2, xs)
			return alAnd(
				(alHead(i0) == 14),
				func() any {
					return alAnd(
						(alHead(i1) == 187),
						func() any {
							return alAnd(
								(alHead(i2) == 187),
								func() any {
									return alAnd(
										(nth(3, i1) == nth(1, i0)),
										func() any {
											return alAnd(
												(nth(3, i2) == nth(1, i0)),
												func() any {
													return alAnd(
														(nth(1, i2) == nth(1, i0)),
														func() any {
															return alAnd(
																(!(nth(2, i1) == nth(1, i0))),
																func() any {
																	return alAnd(
																		(!(nth(2, i2) == nth(1, i0))),
																		func() any {
																			return alAnd(
																				(!(nth(1, i1) == nth(1, i0))),
																				func() any {
																					return alAnd(
																						(!(nth(1, i1) == nth(2, i0))),
																						func() any {
																							return alAnd(
																								(!(nth(2, i0) == nth(1, i0))),
																								func() any {
																									return alAnd(
																										(!(nth(2, i0) == 4)),
																										func() any {
																											return func() any {
																												dp := nth(3, i0)
																												return alAnd(
																													xaAirOptKbImm32P((xaIdxDisp(i1) + dp)),
																													func() any {
																														return xaAirOptKbImm32P((xaIdxDisp(i2) + dp))
																													},
																												)
																											}()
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
						},
					)
				},
			)
		}())) {
		i0 := alHead(xs)
		i1 := nth(1, xs)
		i2 := nth(2, xs)
		treg := nth(1, i0)
		r := nth(2, i0)
		dp := nth(3, i0)
		d1 := (xaIdxDisp(i1) + dp)
		d2 := (xaIdxDisp(i2) + dp)
		return xaFsX64PeepMul10(
			alTail(alTail(alTail(xs))),
			alCons([]any{187, treg, nth(2, i2), r, d2}, alCons([]any{187, nth(1, i1), nth(2, i1), r, d1}, acc)),
		)
	} else if (pairp(alTail(xs)) &&
		alTruthy(func() any {
			i0 := alHead(xs)
			i1 := nth(1, xs)
			return alAnd(
				(alHead(i0) == 77),
				func() any {
					return alAnd(
						(nth(3, i0) == 10),
						func() any {
							return alAnd(
								(alHead(i1) == 23),
								func() any {
									return alAnd(
										(nth(1, i1) == nth(1, i0)),
										func() any {
											return alAnd(
												(!(nth(1, i0) == 4)),
												func() any {
													return alAnd(
														(!(nth(2, i0) == 4)),
														func() any {
															return alAnd(
																(!(nth(2, i1) == nth(1, i0))),
																func() any {
																	return xaFsX64FlagsDeadP(xaFsX64NextReal(alTail(alTail(xs))))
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
						},
					)
				},
			)
		}())) {
		i0 := alHead(xs)
		i1 := nth(1, xs)
		d := nth(1, i0)
		s := nth(2, i0)
		r := nth(2, i1)
		return xaFsX64PeepMul10(
			alTail(alTail(xs)),
			alCons([]any{148, d, r, d, 1, 0}, alCons([]any{148, d, s, s, 2, 0}, acc)),
		)
	} else if (pairp(alTail(xs)) &&
		alTruthy(func() any {
			i0 := alHead(xs)
			i1 := nth(1, xs)
			return alAnd(
				(alHead(i0) == 35),
				func() any {
					return alAnd(
						(alHead(i1) == 34),
						func() any {
							return alAnd(
								(nth(1, i0) == nth(1, i1)),
								func() any {
									return alAnd(
										(nth(2, i0) == 3),
										func() any {
											return alAnd(
												(nth(2, i1) == 3),
												func() any {
													return xaFsX64FlagsDeadP(xaFsX64NextReal(alTail(alTail(xs))))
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
		}())) {
		return xaFsX64PeepMul10(alTail(alTail(xs)), alCons([]any{31, nth(1, alHead(xs)), -8}, acc))
	} else if (pairp(alTail(xs)) &&
		alTruthy(func() any {
			i0 := alHead(xs)
			i1 := nth(1, xs)
			return alAnd(
				(alHead(i0) == 34),
				func() any {
					return alAnd(
						(alHead(i1) == 12),
						func() any {
							return alAnd(
								(nth(1, i0) == nth(1, i1)),
								func() any {
									return alAnd(
										(nth(2, i0) == 1),
										func() any {
											return alAnd(
												(nth(2, i1) == 1),
												func() any {
													return alAnd(
														(!(nth(1, i0) == 4)),
														func() any {
															return xaFsX64FlagsDeadP(xaFsX64NextReal(alTail(alTail(xs))))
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
				},
			)
		}())) {
		r := nth(1, alHead(xs))
		return xaFsX64PeepMul10(alTail(alTail(xs)), alCons([]any{148, r, r, r, 0, -1}, acc))
	} else if ((((alHead(alHead(xs)) == 28) && (nth(1, alHead(xs)) == nth(2, alHead(xs)))) ||
			((alHead(alHead(xs)) == 10) && (nth(2, alHead(xs)) == 0))) &&
		(xaListLen(xs) >= 8) &&
		alTruthy(func() any {
			r := nth(1, alHead(xs))
			i1 := nth(1, xs)
			i2 := nth(2, xs)
			i3 := nth(3, xs)
			i4 := nth(4, xs)
			i5 := nth(5, xs)
			i6 := nth(6, xs)
			tail7 := alTail(alTail(alTail(alTail(alTail(alTail(alTail(xs)))))))
			i7 := alHead(tail7)
			return alAnd(
				(alHead(i1) == 140),
				func() any {
					return alAnd(
						(alEqual(nth(1, i1), "ne") || alEqual(nth(1, i1), "nz")),
						func() any {
							return alAnd(
								(nth(2, i1) == r),
								func() any {
									return alAnd(
										(alHead(i2) == 141),
										func() any {
											return alAnd(
												(nth(1, i2) == r),
												func() any {
													return alAnd(
														(alHead(i3) == 1),
														func() any {
															return alAnd(
																(!(nth(1, i3) == r)),
																func() any {
																	return alAnd(
																		(!(nth(2, i3) == r)),
																		func() any {
																			return alAnd(
																				(alHead(i4) == 61),
																				func() any {
																					return alAnd(
																						(nth(1, i4) == nth(1, i3)),
																						func() any {
																							return alAnd(
																								(((alHead(i5) == 28) && (nth(1, i5) == r) && (nth(2, i5) == r)) ||
																									((alHead(i5) == 10) && (nth(1, i5) == r) && (nth(2, i5) == 0))),
																								func() any {
																									return alAnd(
																										(alHead(i6) == 1),
																										func() any {
																											return alAnd(
																												(nth(1, i6) == r),
																												func() any {
																													return alAnd(
																														(!(nth(2, i6) == r)),
																														func() any {
																															return alAnd(
																																pairp(i7),
																																func() any {
																																	return alAnd(
																																		(alHead(i7) == 76),
																																		func() any {
																																			return alAnd(
																																				(alEqual(nth(1, i7), "e") ||
																																					alEqual(nth(1, i7), "ne") ||
																																					alEqual(nth(1, i7), "z") ||
																																					alEqual(nth(1, i7), "nz")),
																																				func() any {
																																					return xaFsX64FlagsDeadP(xaFsX64NextReal(alTail(tail7)))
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
						},
					)
				},
			)
		}())) {
		return xaFsX64PeepMul10(alTail(alTail(alTail(xs))), acc)
	} else if ((alHead(alHead(xs)) == 31) &&
		(nth(2, alHead(xs)) == 255) &&
		alTruthy(xaFsX64FlagsDeadP(xaFsX64NextReal(alTail(xs))))) {
		return xaFsX64PeepMul10(alTail(xs), alCons([]any{141, nth(1, alHead(xs))}, acc))
	} else if ((alHead(alHead(xs)) == 33) &&
		(nth(2, alHead(xs)) == -1) &&
		alTruthy(xaFsX64FlagsDeadP(xaFsX64NextReal(alTail(xs))))) {
		return xaFsX64PeepMul10(alTail(xs), alCons([]any{62, nth(1, alHead(xs))}, acc))
	} else {
		return xaFsX64PeepMul10(alTail(xs), alCons(alHead(xs), acc))
	}
}

// True when instruction list `xs` begins with a cold inline OOB trap stub `[(18 5)(1 5 4)|(12 4 8)] (9 "rt_prim_oob") (75)`.
// Returns the tail after `(75)`, or `'no` when `xs` is not a pure trap stub.
// local
func xaFsX64OobStubTail(xs any) any {
	if (pairp(xs) &&
		pairp(alTail(xs)) &&
		alEqual(alHead(xs), []any{9, "rt_prim_oob"}) &&
		alEqual(nth(1, xs), []any{75})) {
		return alTail(alTail(xs))
	} else if (pairp(xs) &&
		pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(alHead(xs), []any{12, 4, 8}) &&
		alEqual(nth(1, xs), []any{9, "rt_prim_oob"}) &&
		alEqual(nth(2, xs), []any{75})) {
		return alTail(alTail(alTail(xs)))
	} else if (pairp(xs) &&
		pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		pairp(alTail(alTail(alTail(xs)))) &&
		alEqual(alHead(xs), []any{18, 5}) &&
		alEqual(nth(1, xs), []any{1, 5, 4}) &&
		alEqual(nth(2, xs), []any{9, "rt_prim_oob"}) &&
		alEqual(nth(3, xs), []any{75})) {
		return alTail(alTail(alTail(alTail(xs))))
	} else {
		return alSym("no")
	}
}

// Collect local label -> `'oob` for every cold OOB trap stub block (only valid when inline trap mode is active).
// local
func xaFsX64FindOobLbls(xs any, prevTerm any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alTruthy(prevTerm) &&
			(op == 0) &&
			numberp(nth(1, ins)) &&
			(!(alEq(xaFsX64OobStubTail(r1), alSym("no"))))) {
			return xaFsX64FindOobLbls(xaFsX64OobStubTail(r1), true, alPut(m, nth(1, ins), true))
		} else {
			return xaFsX64FindOobLbls(r1, ((op == 7) || (op == 8) || (op == 21) || (op == 75)), m)
		}
	}
}

// Retarget branches to OOB stub labels in `oob-m` directly to `"rt_prim_oob"` (using rel32 opcodes 5/7) and drop stubs.
// local
func xaFsX64FoldInlineOob(xs any, oobM any, prevTerm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alTruthy(prevTerm) && (op == 0) && numberp(nth(1, ins)) && alHas(oobM, nth(1, ins))) {
			return xaFsX64FoldInlineOob(xaFsX64OobStubTail(r1), oobM, true, acc)
		} else if (((op == 5) || (op == 6)) && alHas(oobM, nth(2, ins))) {
			return xaFsX64FoldInlineOob(r1, oobM, nil, alCons([]any{5, nth(1, ins), "rt_prim_oob"}, acc))
		} else if (((op == 7) || (op == 8)) && alHas(oobM, nth(1, ins))) {
			return xaFsX64FoldInlineOob(r1, oobM, true, alCons([]any{7, "rt_prim_oob"}, acc))
		} else {
			return xaFsX64FoldInlineOob(
				r1,
				oobM,
				((op == 7) || (op == 8) || (op == 21) || (op == 75)),
				alCons(ins, acc),
			)
		}
	}
}

// Extract a 1..10-instruction return stub ending in `(21)` (`ret`) as `(stub-list . tail)`, or `nil` if not a short stub.
// local
func xaFsX64RetStub(xs any, k any, acc any) any {
	if ((xs == nil) || (k > 10)) {
		return nil
	} else if alEqual(alHead(xs), []any{21}) {
		return alCons(reverse(alCons([]any{21}, acc)), alTail(xs))
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 75))
	}()) {
		return nil
	} else {
		return xaFsX64RetStub(alTail(xs), alWrap((k + 1)), alCons(alHead(xs), acc))
	}
}

// Collect duplicate short return-stub labels into `dup-m` (`dup-lbl -> first-lbl`) for tail-merging.
// Fallthrough stubs may serve as canonical targets (`seen-m`); only unreachable-predecessor duplicates are dropped.
// local
func xaFsX64FindDupRets(xs any, prevTerm any, seenM any, dupM any) any {
	if (xs == nil) {
		return dupM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 0) && numberp(nth(1, ins))) {
			st := xaFsX64RetStub(r1, 0, nil)
			if (st == nil) {
				return xaFsX64FindDupRets(r1, nil, seenM, dupM)
			} else {
				key := formatSexp(alHead(st))
				lbl := nth(1, ins)
				if (alTruthy(prevTerm) && alHas(seenM, key)) {
					return xaFsX64FindDupRets(alTail(st), true, seenM, alPut(dupM, lbl, alGet(seenM, key)))
				} else if (!(alHas(seenM, key))) {
					return xaFsX64FindDupRets(alTail(st), true, alPut(seenM, key, lbl), dupM)
				} else {
					return xaFsX64FindDupRets(alTail(st), true, seenM, dupM)
				}
			}
		} else {
			return xaFsX64FindDupRets(r1, ((op == 7) || (op == 8) || (op == 21) || (op == 75)), seenM, dupM)
		}
	}
}

// Rewrite jumps/jccs targeting duplicate return stubs in `dup-m` to their canonical label and drop the duplicate stubs.
// local
func xaFsX64MergeDupRets(xs any, dupM any, prevTerm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alTruthy(prevTerm) && (op == 0) && numberp(nth(1, ins)) && alHas(dupM, nth(1, ins))) {
			st := xaFsX64RetStub(r1, 0, nil)
			return xaFsX64MergeDupRets(
				func() any { if (st == nil) { return r1 }; return alTail(st) }(),
				dupM,
				true,
				acc,
			)
		} else if (((op == 5) || (op == 6)) && alHas(dupM, nth(2, ins))) {
			return xaFsX64MergeDupRets(r1, dupM, nil, alCons([]any{5, nth(1, ins), alGet(dupM, nth(2, ins))}, acc))
		} else if (((op == 7) || (op == 8)) && alHas(dupM, nth(1, ins))) {
			tgt := alGet(dupM, nth(1, ins))
			if (pairp(r1) && (alHead(alHead(r1)) == 0) && alEqual(nth(1, alHead(r1)), tgt)) {
				return xaFsX64MergeDupRets(r1, dupM, nil, acc)
			} else {
				return xaFsX64MergeDupRets(r1, dupM, true, alCons([]any{7, tgt}, acc))
			}
		} else {
			return xaFsX64MergeDupRets(
				r1,
				dupM,
				((op == 7) || (op == 8) || (op == 21) || (op == 75)),
				alCons(ins, acc),
			)
		}
	}
}

// Find the maximum integer local label in `xs` (so synthetic labels for fallthrough return-stub merging never collide).
// local
func xaFsX64MaxLbl(xs any, mx any) any {
	if (xs == nil) {
		return mx
	} else {
		ins := alHead(xs)
		return xaFsX64MaxLbl(
			alTail(xs),
			func() any { if ((alHead(ins) == 0) && numberp(nth(1, ins)) && (nth(1, ins) > mx)) { return nth(1, ins) }; return mx }(),
		)
	}
}

// Find the maximum integer local label across all x86-64 leaf IR lists in `irs`.
// local
func xaFsX64MaxLblAll(irs any, mx any) any {
	if (irs == nil) {
		return mx
	} else {
		return xaFsX64MaxLblAll(alTail(irs), xaFsX64MaxLbl(alHead(irs), mx))
	}
}

// Insert synthetic labels before unlabeled 1..3-instruction fallthrough return stubs after conditional branches
// so duplicate labeled return stubs can tail-merge into them; returns `(cons rewritten-ir next-lbl)`.
// local
func xaFsX64LabelFallthroughRets(xs any, nextLbl any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), nextLbl)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (((op == 5) || (op == 6)) &&
			pairp(r1) &&
			(!(alHead(alHead(r1)) == 0)) &&
			(!(xaFsX64RetStub(r1, 0, nil) == nil))) {
			return xaFsX64LabelFallthroughRets(
				r1,
				alWrap((nextLbl + 1)),
				alCons([]any{0, nextLbl}, alCons(ins, acc)),
			)
		} else {
			return xaFsX64LabelFallthroughRets(r1, nextLbl, alCons(ins, acc))
		}
	}
}

// True when x86-64 MIR opcode `op` is a pure register/ALU op safe to inline across a 1..2-insn jmp trampoline.
// local
func xaFsX64TrampOpP(op any) any {
	return ((op == 1) ||
		(op == 4) ||
		(op == 11) ||
		(op == 12) ||
		(op == 14) ||
		(op == 23) ||
		(op == 24) ||
		(op == 25) ||
		(op == 26) ||
		(op == 27) ||
		(op == 31) ||
		(op == 32) ||
		(op == 33) ||
		(op == 163))
}

// True when `l` is a local intra-leaf MIR label (integer or non-entry/non-trap string).
// local
func xaFsX64LocLblP(l any, entry any) any {
	return (numberp(l) || (stringp(l) && (!(alEqual(l, entry))) && (!(alEqual(l, "rt_prim_oob")))))
}

// Match 1..2 pure ops followed by `(7|8 L2)` after label `lbl`, returning `(ops-list . L2)` or `nil`.
// local
func xaFsX64TrampBody(xs any, lbl any, entry any, n any, acc any) any {
	if ((xs == nil) || (n > 2)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((n > 0) &&
			((op == 7) || (op == 8)) &&
			alTruthy(xaFsX64LocLblP(nth(1, ins), entry)) &&
			(!(alEqual(nth(1, ins), lbl)))) {
			return alCons(reverse(acc), nth(1, ins))
		} else if alTruthy(xaFsX64TrampOpP(op)) {
			return xaFsX64TrampBody(alTail(xs), lbl, entry, alWrap((n + 1)), alCons(ins, acc))
		} else {
			return nil
		}
	}
}

// Collect local labels `L -> (ops . L2)` that are 1..2-instruction unconditional-jump trampolines.
// local
func xaFsX64FindTramps(xs any, entry any, tm any) any {
	if (xs == nil) {
		return tm
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if ((alHead(ins) == 0) && alTruthy(xaFsX64LocLblP(nth(1, ins), entry))) {
			tb := xaFsX64TrampBody(r1, nth(1, ins), entry, 0, nil)
			return xaFsX64FindTramps(
				r1,
				entry,
				func() any { if (tb == nil) { return tm }; return alPut(tm, nth(1, ins), tb) }(),
			)
		} else {
			return xaFsX64FindTramps(r1, entry, tm)
		}
	}
}

// Inline 1..2-instruction jmp trampolines at `(7|8 L)` sites so double-jump chains collapse to one jump.
// local
func xaFsX64ThreadJmps(xs any, tm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (((op == 7) || (op == 8)) && alHas(tm, nth(1, ins))) {
			tb := alGet(tm, nth(1, ins))
			ops := alHead(tb)
			tgt := alTail(tb)
			return xaFsX64ThreadJmps(r1, tm, alCons([]any{7, tgt}, xaRevPrepend(ops, acc)))
		} else {
			return xaFsX64ThreadJmps(r1, tm, alCons(ins, acc))
		}
	}
}

// Collect loop-latch labels `L_lat -> (cmp-ins cc L_body L_exit)` where `(0 L_lat)` is `(cmp/test); (jcc L_body); (0 L_exit)`.
// local
func xaFsX64FindLatches(xs any, entry any, lm any) any {
	if (xs == nil) {
		return lm
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if ((alHead(ins) == 0) &&
			alTruthy(xaFsX64LocLblP(nth(1, ins), entry)) &&
			pairp(r1) &&
			pairp(alTail(r1)) &&
			pairp(alTail(alTail(r1)))) {
			cins := alHead(r1)
			cop := alHead(cins)
			jins := alHead(alTail(r1))
			jop := alHead(jins)
			eins := alHead(alTail(alTail(r1)))
			if (((cop == 10) || (cop == 22) || (cop == 28)) &&
				((jop == 5) || (jop == 6)) &&
				alTruthy(xaBeX64InvertibleCcP(nth(1, jins))) &&
				alTruthy(xaFsX64LocLblP(nth(2, jins), entry)) &&
				(alHead(eins) == 0) &&
				alTruthy(xaFsX64LocLblP(nth(1, eins), entry))) {
				return xaFsX64FindLatches(
					r1,
					entry,
					alPut(lm, nth(1, ins), []any{cins, nth(1, jins), nth(2, jins), nth(1, eins)}),
				)
			} else {
				return xaFsX64FindLatches(r1, entry, lm)
			}
		} else {
			return xaFsX64FindLatches(r1, entry, lm)
		}
	}
}

// Return the local label of the first non-alignment instruction in `xs` if it is `(0 L)`, else `nil`.
// local
func xaFsX64NextLbl(xs any, entry any) any {
	if (xs == nil) {
		return nil
	} else {
		op := alHead(alHead(xs))
		if ((op == 50) || (op == 51) || (op == 191)) {
			return xaFsX64NextLbl(alTail(xs), entry)
		} else if ((op == 0) && alTruthy(xaFsX64LocLblP(nth(1, alHead(xs)), entry))) {
			return nth(1, alHead(xs))
		} else {
			return nil
		}
	}
}

// Invert top-tested loop entry `(7|8 L_lat)` immediately before `[align] (0 L_body)` into `cmp; (5 inv-cc L_exit)` fallthrough.
// local
func xaFsX64InvertPrehead(xs any, entry any, lm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (((op == 7) || (op == 8)) && alHas(lm, nth(1, ins))) {
			lat := alGet(lm, nth(1, ins))
			nl := xaFsX64NextLbl(r1, entry)
			if ((!(nl == nil)) && alEqual(nl, nth(2, lat))) {
				return xaFsX64InvertPrehead(
					r1,
					entry,
					lm,
					alCons([]any{5, xaBeX64InvertCc(nth(1, lat)), nth(3, lat)}, alCons(nth(0, lat), acc)),
				)
			} else {
				return xaFsX64InvertPrehead(r1, entry, lm, alCons(ins, acc))
			}
		} else {
			return xaFsX64InvertPrehead(r1, entry, lm, alCons(ins, acc))
		}
	}
}

// Apply freestanding `-O2` x86-64 MIR cleanup using module-unique `next-lbl`; returns `(cons cleaned-ir next-lbl')`.
// local
func xaFsX64O2Clean(ir any, extTrapP any, nextLbl any) any {
	a := xaFsX64PeepMul10(ir, nil)
	b := func() any {
		if alTruthy(extTrapP) {
			return a
		} else {
			om := xaFsX64FindOobLbls(a, nil, map[any]any{})
			if (alLen(om) == 0) {
				return a
			} else {
				return xaFsX64FoldInlineOob(a, om, nil, nil)
			}
		}
	}()
	lr := xaFsX64LabelFallthroughRets(b, nextLbl, nil)
	b1 := alHead(lr)
	nl1 := alTail(lr)
	dm := xaFsX64FindDupRets(b1, nil, map[any]any{}, map[any]any{})
	if (alLen(dm) == 0) {
		return alCons(b, nextLbl)
	} else {
		return alCons(xaFsX64MergeDupRets(b1, dm, nil, nil), nl1)
	}
}

// Run post-strip `-O2` jump-trampoline threading and top-tested loop-preheader inversion on normalized x86-64 MIR.
// local
func xaFsX64O2PostNorm(ir any) any {
	entry := func() any { if (pairp(ir) && (alHead(alHead(ir)) == 0)) { return nth(1, alHead(ir)) }; return "" }()
	tm := xaFsX64FindTramps(ir, entry, map[any]any{})
	a := func() any { if (alLen(tm) == 0) { return ir }; return xaFsX64ThreadJmps(ir, tm, nil) }()
	lm := xaFsX64FindLatches(a, entry, map[any]any{})
	if (alLen(lm) == 0) {
		return a
	} else {
		return xaFsX64InvertPrehead(a, entry, lm, nil)
	}
}

// Peephole, preserve call-traps under `ext-trap-p`, strip disallowed internal alignments, and relax each x86-64 leaf
// independently using module-unique synthetic labels (never colliding across leaves in `--emit-mir`).
// local
func xaFsX64PrepLeaves(irs any, cmod any, o2P any, extTrapP any, leafAlign any, nextLbl any, acc any) any {
	if (irs == nil) {
		return reverse(acc)
	} else {
		ir0 := alHead(irs)
		cr := func() any { if alTruthy(o2P) { return xaFsX64O2Clean(xaPeepholeO2(ir0), extTrapP, nextLbl) }; return alCons(xaPeepholeForMod(ir0, cmod), nextLbl) }()
		ir1 := alHead(cr)
		nl1 := alTail(cr)
		keepA16 := alAnd(o2P, func() any { return (leafAlign >= 16) })
		ir2a := xaBeX64PeepKeepCallTrap(xaFsX64StripAlign(xaNormInsts(ir1), keepA16, nil), extTrapP)
		ir2 := func() any { if alTruthy(o2P) { return xaFsX64O2PostNorm(ir2a) }; return ir2a }()
		rel := xaRelaxCodeChunk(ir2, 0, 0, nil)
		return xaFsX64PrepLeaves(
			alTail(irs),
			cmod,
			o2P,
			extTrapP,
			leafAlign,
			nl1,
			alCons(alCons(nth(0, rel), nth(2, rel)), acc),
		)
	}
}

// Strip all backend alignment directives (`align8`/`align16`/`align32`) from an AArch64 leaf IR list.
// local
func xaFsA64StripAlign(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		op := alHead(alHead(xs))
		if (alEq(op, alSym("align8")) || alEq(op, alSym("align16")) || alEq(op, alSym("align32"))) {
			return xaFsA64StripAlign(alTail(xs), acc)
		} else {
			return xaFsA64StripAlign(alTail(xs), alCons(alHead(xs), acc))
		}
	}
}

// Return actual encoded byte length of one AArch64 MIR instruction (`0` for `lbl`, `8` for `*-far` branches, `4` otherwise).
// local
func xaFsA64InstSize(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("lbl"):
		return 0
	case alSym("b-far"), alSym("bcond-far"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz-far"), alSym("tbnz-far"):
		return 8
	default:
		return 4
	}
}

// Sum exact byte lengths of all instructions in an AArch64 leaf IR list.
// local
func xaFsA64InstBytes(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaFsA64InstBytes(alTail(xs), alWrap((acc + xaFsA64InstSize(alHead(xs)))))
	}
}

// Prepare AArch64 leaves by stripping internal alignment directives and recording exact non-padded byte sizes.
// local
func xaFsA64PrepLeaves(irs any, acc any) any {
	if (irs == nil) {
		return reverse(acc)
	} else {
		ir1 := xaFsA64StripAlign(alHead(irs), nil)
		return xaFsA64PrepLeaves(alTail(irs), alCons(alCons(xaFsA64InstBytes(ir1, 0), ir1), acc))
	}
}

// True when any instruction in `irs` (list of leaf IR lists) references `"rt_prim_oob"`.
// local
func xaFsIrUsesOobP(xs any, isX64 any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		hit := func() any {
			if alTruthy(isX64) {
				return ((((op == 5) || (op == 6)) && alEqual(nth(2, ins), "rt_prim_oob")) ||
					(((op == 7) || (op == 8) || (op == 9)) && alEqual(nth(1, ins), "rt_prim_oob")))
			} else {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("b"), alSym("b-far"), alSym("bl"):
					return alEqual(nth(1, ins), "rt_prim_oob")
				case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"):
					return alEqual(nth(2, ins), "rt_prim_oob")
				case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
					return alEqual(nth(3, ins), "rt_prim_oob")
				default:
					return nil
				}
			}
		}()
		if alTruthy(hit) {
			return true
		} else {
			return xaFsIrUsesOobP(alTail(xs), isX64)
		}
	}
}

// Scan all leaf IR lists for any `"rt_prim_oob"` reference.
// local
func xaFsAnyOobP(prepped any, isX64 any) any {
	if (prepped == nil) {
		return nil
	} else if alTruthy(xaFsIrUsesOobP(alTail(alHead(prepped)), isX64)) {
		return true
	} else {
		return xaFsAnyOobP(alTail(prepped), isX64)
	}
}

// Build `k` consecutive AArch64 `(nop)` instructions onto `acc`.
// local
func xaFsA64Nops(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaFsA64Nops(alWrap((k - 1)), alCons([]any{alSym("nop")}, acc))
	}
}

// Shift integer local labels in an x86-64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
// local
func xaFsX64ShiftLbls(xs any, base any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		ins1 := func() any {
			if (((op == 0) || (op == 7) || (op == 8)) && numberp(nth(1, ins))) {
				return []any{op, alWrap((nth(1, ins) + base))}
			} else if (((op == 5) || (op == 6)) && numberp(nth(2, ins))) {
				return []any{op, nth(1, ins), alWrap((nth(2, ins) + base))}
			} else {
				return ins
			}
		}()
		return xaFsX64ShiftLbls(alTail(xs), base, alCons(ins1, acc))
	}
}

// Shift integer local labels in an AArch64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
// local
func xaFsA64ShiftLbls(xs any, base any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		ins1 := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("lbl"), alSym("b"), alSym("b-far"):
				if numberp(nth(1, ins)) {
					return []any{op, alWrap((nth(1, ins) + base))}
				} else {
					return ins
				}
			case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"):
				if numberp(nth(2, ins)) {
					return []any{op, nth(1, ins), alWrap((nth(2, ins) + base))}
				} else {
					return ins
				}
			case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
				if numberp(nth(3, ins)) {
					return []any{op, nth(1, ins), nth(2, ins), alWrap((nth(3, ins) + base))}
				} else {
					return ins
				}
			default:
				return ins
			}
		}()
		return xaFsA64ShiftLbls(alTail(xs), base, alCons(ins1, acc))
	}
}

// Concatenate prepped leaves with exact inter-leaf NOP padding for `leaf-align`; returns `(list flat-ir layout-list total-sz)`.
// Each layout entry is `(list raw-nm mir-nm emit-nm start-off exact-sz abi-words isr-p priv-p)`.
// local
func xaFsLayoutLeaves(prepped any, leaves any, isa any, leafAlign any, privM any, idx any, curOff any, flatRev any, layRev any) any {
	if ((prepped == nil) && (leaves == nil)) {
		return []any{reverse(flatRev), reverse(layRev), curOff}
	} else if ((prepped == nil) || (leaves == nil)) {
		panic("freestanding: leaf count mismatch between compiled IR and source metadata")
	} else {
		isX64 := alEqual(isa, "x86-64")
		p := alHead(prepped)
		exactSz := alHead(p)
		lbase := alWrap((idx * 100000))
		ir := func() any {
			if (lbase == 0) {
				return alTail(p)
			} else if alTruthy(isX64) {
				return xaFsX64ShiftLbls(alTail(p), lbase, nil)
			} else {
				return xaFsA64ShiftLbls(alTail(p), lbase, nil)
			}
		}()
		lf := alHead(leaves)
		raw := nth(0, lf)
		emit := nth(1, lf)
		mirNm := func() any { if alTruthy(isX64) { return alCat("xfn:", raw) }; return raw }()
		rem := func() any { if (curOff == 0) { return 0 }; return alMod(curOff, leafAlign) }()
		pad := func() any { if (rem == 0) { return 0 }; return alWrap((leafAlign - rem)) }()
		startOff := alWrap((curOff + pad))
		flat1 := func() any {
			if (pad == 0) {
				return flatRev
			} else if alTruthy(isX64) {
				return alCons([]any{48, xaObjChunksStr(xaPushNopsRaw(pad, nil))}, flatRev)
			} else {
				return xaFsA64Nops(alShr(pad, 2), flatRev)
			}
		}()
		flat2 := xaRevPrepend(ir, flat1)
		ent := []any{raw, mirNm, emit, startOff, exactSz, nth(3, lf), nth(4, lf), alGet(privM, raw)}
		return xaFsLayoutLeaves(
			alTail(prepped),
			alTail(leaves),
			isa,
			leafAlign,
			privM,
			alWrap((idx + 1)),
			alWrap((startOff + exactSz)),
			flat2,
			alCons(ent, layRev),
		)
	}
}

// Encode x86-64 flattened stream for external trap mode: emits `(e8 00 00 00 00)` + relocation + `0f 0b` (`ud2`)
// for `(9 "rt_prim_oob") (75)` while keeping canonical `(75)` in MIR.
// local
func xaFsX64EncExtLoop(xs any, pos any, lbls any, trapSym any, chunksAcc any, trelsAcc any, r4Acc any) any {
	if (xs == nil) {
		return []any{xaObjChunksStr(chunksAcc), reverse(trelsAcc), reverse(r4Acc)}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (op == 0) {
			return xaFsX64EncExtLoop(r1, pos, lbls, trapSym, chunksAcc, trelsAcc, r4Acc)
		} else if (op == 48) {
			s := nth(1, ins)
			return xaFsX64EncExtLoop(
				r1,
				alWrap((pos + alLen(s))),
				lbls,
				trapSym,
				alCons(s, chunksAcc),
				trelsAcc,
				r4Acc,
			)
		} else if ((op == 9) && alEqual(nth(1, ins), "rt_prim_oob")) {
			if (!(pairp(r1) && alEqual(alHead(r1), []any{75}))) {
				panic("freestanding: external call rt_prim_oob missing trailing (75) trap tail at encode")
			} else {
				off := alWrap((pos + 1))
				callUd2 := bytesConcat([]any{bytesByte(232), bytesU32(0), bytesByte(15), bytesByte(11)})
				tr := xaObjMkTreloc(off, alSym("x64-plt32"), alSym("ext"), trapSym, 0, alWrap((pos + 5)))
				r4 := []any{off, 4, trapSym, -4}
				return xaFsX64EncExtLoop(
					alTail(r1),
					alWrap((pos + 7)),
					lbls,
					trapSym,
					alCons(callUd2, chunksAcc),
					alCons(tr, trelsAcc),
					alCons(r4, r4Acc),
				)
			}
		} else {
			sz := xaInstSize(ins, pos)
			return xaFsX64EncExtLoop(
				r1,
				alWrap((pos + sz)),
				lbls,
				trapSym,
				xaPass2RawLoop([]any{ins}, pos, 0, lbls, chunksAcc),
				trelsAcc,
				r4Acc,
			)
		}
	}
}

// Verify 1-to-1 site-opcode and 4-tuple relocation binding on x86-64 external trap bytes.
// local
func xaFsX64VerifyExtRelocs(r4s any, code any, trapSym any) any {
	if (r4s == nil) {
		return true
	} else {
		r := alHead(r4s)
		off := nth(0, r)
		rt := nth(1, r)
		sym := nth(2, r)
		add := nth(3, r)
		if ((rt == 4) &&
			alEqual(sym, trapSym) &&
			(add == -4) &&
			(off >= 1) &&
			(alWrap((off + 6)) <= alLen(code)) &&
			(alAt(code, alWrap((off - 1))) == 232) &&
			(alAt(code, off) == 0) &&
			(alAt(code, alWrap((off + 1))) == 0) &&
			(alAt(code, alWrap((off + 2))) == 0) &&
			(alAt(code, alWrap((off + 3))) == 0) &&
			(alAt(code, alWrap((off + 4))) == 15) &&
			(alAt(code, alWrap((off + 5))) == 11)) {
			return xaFsX64VerifyExtRelocs(alTail(r4s), code, trapSym)
		} else {
			panic("freestanding: x86-64 external trap relocation site-opcode binding check failed")
		}
	}
}

// Encode AArch64 flattened stream for external trap mode, emitting `bl #0` + `R_AARCH64_CALL26` for `(bl "rt_prim_oob")`.
// local
func xaFsA64EncExtLoop(xs any, pos any, lbls any, trapSym any, chunksAcc any, trelsAcc any, r4Acc any) any {
	if (xs == nil) {
		return []any{xaObjChunksStr(chunksAcc), reverse(trelsAcc), reverse(r4Acc)}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return xaFsA64EncExtLoop(alTail(xs), pos, lbls, trapSym, chunksAcc, trelsAcc, r4Acc)
		} else if (alEq(op, alSym("bl")) && alEqual(nth(1, ins), "rt_prim_oob")) {
			tr := xaObjMkTreloc(pos, alSym("a64-call26"), alSym("ext"), trapSym, 0, alWrap((pos + 4)))
			r4 := []any{pos, 283, trapSym, 0}
			return xaFsA64EncExtLoop(
				alTail(xs),
				alWrap((pos + 4)),
				lbls,
				trapSym,
				alCons(bytesU32(2483027968), chunksAcc),
				alCons(tr, trelsAcc),
				alCons(r4, r4Acc),
			)
		} else {
			isz := xaFsA64InstSize(ins)
			return xaFsA64EncExtLoop(
				alTail(xs),
				alWrap((pos + isz)),
				lbls,
				trapSym,
				xaBeA64EncodeLoop([]any{ins}, pos, 0, lbls, chunksAcc),
				trelsAcc,
				r4Acc,
			)
		}
	}
}

// Verify 1-to-1 site-opcode (`bl #0` + `brk #0`) and 4-tuple relocation binding on AArch64 external trap bytes.
// local
func xaFsA64VerifyExtRelocs(r4s any, code any, trapSym any) any {
	if (r4s == nil) {
		return true
	} else {
		r := alHead(r4s)
		off := nth(0, r)
		rt := nth(1, r)
		sym := nth(2, r)
		add := nth(3, r)
		if ((rt == 283) &&
			alEqual(sym, trapSym) &&
			(add == 0) &&
			(off >= 0) &&
			(alWrap((off + 8)) <= alLen(code)) &&
			alEqual(alSub(code, off, alWrap((off + 4))), bytesU32(2483027968)) &&
			alEqual(alSub(code, alWrap((off + 4)), alWrap((off + 8))), bytesU32(3558866944))) {
			return xaFsA64VerifyExtRelocs(alTail(r4s), code, trapSym)
		} else {
			panic("freestanding: AArch64 external trap relocation site-opcode binding check failed")
		}
	}
}

// Encode the authoritative flattened stream, enforcing two-base parity (B1=0x02000000, B2=0x42000000+leaf_align)
// on closed builds and 1-to-1 relocation/site-opcode binding on external trap builds.
// Returns `(list code-bytes trelocs r4-relocs oob-off-or-nil)`.
// local
func xaFsEncodeAuthoritative(flatIr any, totalSz any, isa any, leafAlign any, hasOob any, trapMode any, trapSym any) any {
	isX64 := alEqual(isa, "x86-64")
	extP := alAnd(hasOob, func() any { return (!(alEq(trapMode, alSym("inline")))) })
	oobOff := func() any { if (alTruthy(hasOob) && alEq(trapMode, alSym("inline"))) { return totalSz }; return nil }()
	fullIr := func() any {
		if (alTruthy(hasOob) && alEq(trapMode, alSym("inline"))) {
			return xaAppendFast(
				flatIr,
				func() any { if alTruthy(isX64) { return []any{[]any{0, "rt_prim_oob"}, []any{48, alCat(bytesByte(15), bytesByte(11))}} }; return []any{[]any{alSym("lbl"), "rt_prim_oob"}, []any{alSym("brk"), 1}} }(),
			)
		} else {
			return flatIr
		}
	}()
	expSz := func() any { if (oobOff == nil) { return totalSz }; return alWrap((totalSz + func() any { if alTruthy(isX64) { return 2 }; return 4 }())) }()
	b1 := 33554432
	b2 := alWrap((1107296256 + leafAlign))
	if (alTruthy(isX64) && (!alTruthy(extP))) {
		p1 := xaPass1Loop(fullIr, 0, b1, map[any]any{})
		p2 := xaPass1Loop(fullIr, 0, b2, map[any]any{})
		c1 := xaObjChunksStr(xaPass2RawLoop(fullIr, 0, b1, alTail(p1), nil))
		c2 := xaObjChunksStr(xaPass2RawLoop(fullIr, 0, b2, alTail(p2), nil))
		if (!(alEqual(c1, c2))) {
			panic("freestanding: x86-64 two-base position-independence parity mismatch")
		} else if (!(alLen(c1) == expSz)) {
			panic("freestanding: x86-64 encoded code length diverged from layout")
		} else {
			return []any{c1, nil, nil, oobOff}
		}
	} else if (alTruthy(isX64) && alTruthy(extP)) {
		p0 := xaPass1Loop(fullIr, 0, 0, map[any]any{})
		er := xaFsX64EncExtLoop(fullIr, 0, alTail(p0), trapSym, nil, nil, nil)
		c1 := nth(0, er)
		if (!(alLen(c1) == expSz)) {
			panic("freestanding: x86-64 external-trap code length diverged from layout")
		} else {
			_v := xaFsX64VerifyExtRelocs(nth(2, er), c1, trapSym)
			return []any{c1, nth(1, er), nth(2, er), nil}
		}
	} else if ((!alTruthy(isX64)) && (!alTruthy(extP))) {
		l1 := xaBeA64LayoutCodeFixpoint(fullIr, 0, b1)
		l2 := xaBeA64LayoutCodeFixpoint(fullIr, 0, b2)
		_nd := func() any { if (alEqual(fullIr, nth(2, l1)) && alEqual(fullIr, nth(2, l2))) { return true }; return func() any { panic("freestanding: AArch64 branch relaxation drifted from verified MIR") }() }()
		c1 := xaObjChunksStr(xaBeA64EncodeLoop(fullIr, 0, b1, nth(1, l1), nil))
		c2 := xaObjChunksStr(xaBeA64EncodeLoop(fullIr, 0, b2, nth(1, l2), nil))
		if (!(alEqual(c1, c2))) {
			panic("freestanding: AArch64 two-base position-independence parity mismatch")
		} else if (!(alLen(c1) == expSz)) {
			panic("freestanding: AArch64 encoded code length diverged from layout")
		} else {
			return []any{c1, nil, nil, oobOff}
		}
	} else {
		l0 := xaBeA64LayoutCodeFixpoint(fullIr, 0, 0)
		_nd := func() any { if alEqual(fullIr, nth(2, l0)) { return true }; return func() any { panic("freestanding: AArch64 external-trap branch relaxation drifted from verified MIR") }() }()
		er := xaFsA64EncExtLoop(fullIr, 0, nth(1, l0), trapSym, nil, nil, nil)
		c1 := nth(0, er)
		if (!(alLen(c1) == expSz)) {
			panic("freestanding: AArch64 external-trap code length diverged from layout")
		} else {
			_v := xaFsA64VerifyExtRelocs(nth(2, er), c1, trapSym)
			return []any{c1, nth(1, er), nth(2, er), nil}
		}
	}
}

// Encode an arbitrary-precision unsigned 64-bit integer as 8 little-endian bytes.
// local
func xaFsU64LeLoop(v any, k any, acc any) any {
	if (k <= 0) {
		return bytesConcat(reverse(acc))
	} else {
		return xaFsU64LeLoop(alDiv(v, 256), alWrap((k - 1)), alCons(bytesByte(alMod(v, 256)), acc))
	}
}

// Return the 8-byte little-endian binary string encoding of unsigned 64-bit integer `v`.
// local
func xaFsU64Le(v any) any {
	return xaFsU64LeLoop(v, 8, nil)
}

// Return the 2-byte little-endian binary string encoding of unsigned 16-bit integer `v`.
// local
func xaFsU16Le(v any) any {
	return alCat(bytesByte((v & 255)), bytesByte((alShr(v, 8) & 255)))
}

// Return a string of `n` zero bytes.
// local
func xaFsZeros(n any) any {
	return xaObjElfZerosStr(n)
}

// Read little-endian unsigned 16-bit integer from binary string `s` at byte offset `off`.
// local
func xaFsRdU16Le(s any, off any) any {
	return (alAt(s, off) | alWrap(alShl(alAt(s, alWrap((off + 1))), 8)))
}

// Read little-endian unsigned 32-bit integer from binary string `s` at byte offset `off`.
// local
func xaFsRdU32Le(s any, off any) any {
	return (xaFsRdU16Le(s, off) | alWrap(alShl(xaFsRdU16Le(s, alWrap((off + 2))), 16)))
}

// Read little-endian unsigned 64-bit integer from `s[off..off+8)` as arbitrary-precision int.
// local
func xaFsRdU64Le(s any, off any) any {
	return (xaFsRdU32Le(s, off) + (xaFsRdU32Le(s, alWrap((off + 4))) * 4294967296))
}

// Read little-endian signed 64-bit integer from `s[off..off+8)`.
// local
func xaFsRdI64Le(s any, off any) any {
	u := xaFsRdU64Le(s, off)
	if (u >= alBigInt("9223372036854775808")) {
		return (u - alBigInt("18446744073709551616"))
	} else {
		return u
	}
}

// Read NUL-terminated ASCII C string from `s` starting at byte offset `off`.
// local
func xaFsRdCstrLoop(s any, i any, n any) any {
	if ((i >= n) || (alAt(s, i) == 0)) {
		return i
	} else {
		return xaFsRdCstrLoop(s, alWrap((i + 1)), n)
	}
}

// Return NUL-terminated string in `s` starting at `off`.
// local
func xaFsRdCstr(s any, off any) any {
	return alSub(s, off, xaFsRdCstrLoop(s, off, alLen(s)))
}

// Index ELF64 section headers into map `sec-name -> (cons sh-off sh-size)`.
// local
func xaFsElfIndexShdrs(bs any, shoff any, shent any, i any, n any, shstrOff any, m any) any {
	if (i >= n) {
		return m
	} else {
		p := alWrap((shoff + alWrap((i * shent))))
		nm := xaFsRdCstr(bs, alWrap((shstrOff + xaFsRdU32Le(bs, p))))
		off := xaFsRdU64Le(bs, alWrap((p + 24)))
		sz := xaFsRdU64Le(bs, alWrap((p + 32)))
		return xaFsElfIndexShdrs(bs, shoff, shent, alWrap((i + 1)), n, shstrOff, alPut(m, nm, alCons(off, sz)))
	}
}

// Parse every 24-byte `Elf64_Rela` entry from emitted `.rela<sec>` bytes into 4-tuples `(r_offset r_type target_sym r_addend)`.
// local
func xaFsParseObjRelas(bs any, off any, end any, symOff any, strOff any, acc any) any {
	if (off >= end) {
		return reverse(acc)
	} else {
		roff := xaFsRdU64Le(bs, off)
		rtype := xaFsRdU32Le(bs, alWrap((off + 8)))
		rsym := xaFsRdU32Le(bs, alWrap((off + 12)))
		radd := xaFsRdI64Le(bs, alWrap((off + 16)))
		stName := xaFsRdU32Le(bs, alWrap((symOff + alWrap((rsym * 24)))))
		tnm := xaFsRdCstr(bs, alWrap((strOff + stName)))
		return xaFsParseObjRelas(
			bs,
			alWrap((off + 24)),
			end,
			symOff,
			strOff,
			alCons([]any{roff, rtype, tnm, radd}, acc),
		)
	}
}

// Parse ACTUAL emitted ELF64 `.o` bytes and verify `.rela<sec-name>` 4-tuples and `.text` site opcodes 1-to-1.
// local
func xaFsVerifyEmittedObjRelas(objBytes any, expectedR4s any, secName any, isX64 any, trapSym any) any {
	shoff := xaFsRdU64Le(objBytes, 40)
	shent := xaFsRdU16Le(objBytes, 58)
	shnum := xaFsRdU16Le(objBytes, 60)
	shstrndx := xaFsRdU16Le(objBytes, 62)
	shstrOff := xaFsRdU64Le(objBytes, alWrap((alWrap((shoff + alWrap((shstrndx * shent)))) + 24)))
	smap := xaFsElfIndexShdrs(objBytes, shoff, shent, 0, shnum, shstrOff, map[any]any{})
	tsec := alGet(smap, secName)
	rsec := alGet(smap, alCat(".rela", secName))
	symsec := alGet(smap, ".symtab")
	strsec := alGet(smap, ".strtab")
	_chk := func() any { if (pairp(tsec) && pairp(rsec) && pairp(symsec) && pairp(strsec)) { return true }; return func() any { panic("freestanding: emitted .o missing required section headers for relocation verification") }() }()
	emittedText := alSub(objBytes, alHead(tsec), alWrap((alHead(tsec) + alTail(tsec))))
	parsedR4s := xaFsParseObjRelas(
		objBytes,
		alHead(rsec),
		alWrap((alHead(rsec) + alTail(rsec))),
		alHead(symsec),
		alHead(strsec),
		nil,
	)
	if (!(alEqual(parsedR4s, expectedR4s))) {
		panic("freestanding: emitted .rela section entries diverged from verified MIR trap relocations")
	} else if (parsedR4s == nil) {
		return objBytes
	} else {
		if alTruthy(isX64) {
			xaFsX64VerifyExtRelocs(parsedR4s, emittedText, trapSym)
		} else {
			xaFsA64VerifyExtRelocs(parsedR4s, emittedText, trapSym)
		}
		return objBytes
	}
}

// Build `ET_REL` `.o` bytes via `xa-obj-elf-emit` and verify emitted `.rela<sec-name>` bytes 1-to-1 against `r4s`.
// local
func xaFsBuildObj(isa any, codeBytes any, trelocs any, r4s any, oobOff any, hasOob any, trapMode any, trapSym any, layout any, secName any, leafAlign any) any {
	isX64 := alEqual(isa, "x86-64")
	gdefs := xaFsLayoutToGdefs(layout, nil)
	exM := xaFsLayoutToSzmap(layout, map[any]any{})
	oobSz := func() any { if alTruthy(isX64) { return 2 }; return 4 }()
	ldefs := func() any { if (oobOff == nil) { return nil }; return []any{xaObjMkSym("rt_prim_oob", alSym("text"), oobOff, oobSz, alSym("func"))} }()
	exM1 := func() any { if (oobOff == nil) { return exM }; return alPut(exM, "rt_prim_oob", oobSz) }()
	exts := func() any { if (alTruthy(hasOob) && (!(alEq(trapMode, alSym("inline"))))) { return []any{trapSym} }; return nil }()
	bundle := xaAppendFast(
		xaObjMkBundle(
			isa,
			"none",
			"elf64",
			nil,
			"",
			0,
			0,
			codeBytes,
			"",
			0,
			trelocs,
			nil,
			ldefs,
			gdefs,
			exts,
		),
		[]any{[]any{secName, leafAlign, exM1}},
	)
	objBytes := xaObjElfEmit(bundle)
	return xaFsVerifyEmittedObjRelas(objBytes, r4s, secName, isX64, trapSym)
}

// Convert freestanding layout list into `xa-obj-mk-sym` global definitions.
// local
func xaFsLayoutToGdefs(lay any, acc any) any {
	if (lay == nil) {
		return reverse(acc)
	} else {
		e := alHead(lay)
		return xaFsLayoutToGdefs(
			alTail(lay),
			alCons(xaObjMkSym(nth(2, e), alSym("text"), nth(3, e), nth(4, e), alSym("func")), acc),
		)
	}
}

// Convert freestanding layout list into `emitted-sym -> exact-size` map.
// local
func xaFsLayoutToSzmap(lay any, m any) any {
	if (lay == nil) {
		return m
	} else {
		e := alHead(lay)
		return xaFsLayoutToSzmap(alTail(lay), alPut(m, nth(2, e), nth(4, e)))
	}
}

// Lookup `--entry` leaf's byte offset in `layout`, defaulting to the first leaf; fails closed if missing.
// local
func xaFsFindEntryOff(entryOpt any, lay any) any {
	if (entryOpt == nil) {
		return nth(3, alHead(lay))
	} else {
		return xaFsFindEntryLoop(entryOpt, lay)
	}
}

// Linear search for leaf raw name `nm` in `layout`, returning its byte offset or raising an error.
// local
func xaFsFindEntryLoop(nm any, lay any) any {
	if (lay == nil) {
		panic(alCat("freestanding: --entry leaf not found: ", nm))
	} else if alEqual(nth(0, alHead(lay)), nm) {
		return nth(3, alHead(lay))
	} else {
		return xaFsFindEntryLoop(nm, alTail(lay))
	}
}

// Validate full mapped-span 48-bit canonical VA (`--base-addr`) and PA (`--phys-addr`) for `--out-elf`; returns `(base . phys)`.
// local
func xaFsValidateElfAddrs(baseOpt any, physOpt any, codeLen any, isX64 any) any {
	if (codeLen <= 0) {
		panic("freestanding: --out-elf requires non-empty code")
	} else {
		base := func() any { if (baseOpt == nil) { return func() any { if alTruthy(isX64) { return 33554432 }; return 1107296256 }() }; return xaFsParseU64(baseOpt, "--base-addr") }()
		mapLen := (alDiv((codeLen + 4095), 4096) * 4096)
		u64Max := alBigInt("18446744073709551615")
		lowMax := func() any { if alTruthy(isX64) { return 140737488355327 }; return 281474976710655 }()
		hiMin := func() any { if alTruthy(isX64) { return alBigInt("18446603336221196288") }; return alBigInt("18446462598732840960") }()
		_b0 := func() any { if ((base >= 4096) && (alMod(base, 4096) == 0)) { return true }; return func() any { panic("freestanding: --base-addr must be >= 4096 and page-aligned (4096)") }() }()
		endIncl := (base + (mapLen - 1))
		_ov := func() any { if (endIncl <= u64Max) { return true }; return func() any { panic("freestanding: --base-addr + mapped span overflows u64") }() }()
		inLow := ((base >= 4096) && (endIncl <= lowMax))
		inHi := ((base >= hiMin) && (endIncl <= u64Max))
		_can := func() any { if (alTruthy(inLow) || alTruthy(inHi)) { return true }; return func() any { panic("freestanding: --base-addr mapped span crosses noncanonical 48-bit VA hole") }() }()
		_preq := func() any { if (alTruthy(inHi) && (physOpt == nil)) { return func() any { panic("freestanding: --phys-addr is required when --base-addr is in the high VA half") }() }; return true }()
		phys := func() any { if (physOpt == nil) { return base }; return xaFsParseU64(physOpt, "--phys-addr") }()
		pend := (phys + (mapLen - 1))
		_pok := func() any { if ((phys >= 4096) && (alMod(phys, 4096) == 0) && (pend <= lowMax)) { return true }; return func() any { panic("freestanding: --phys-addr must be page-aligned within low canonical physical range") }() }()
		return alCons(base, phys)
	}
}

// Build one 24-byte Elf64_Sym entry as a binary string.
// local
func xaFsElfSym24(nameOff any, info any, shndx any, val any, sz any) any {
	return bytesConcat(
		[]any{
			bytesU32(nameOff),
			bytesByte(info),
			bytesByte(0),
			xaFsU16Le(shndx),
			xaFsU64Le(val),
			xaFsU64Le(sz),
		},
	)
}

// Build one 64-byte Elf64_Shdr entry as a binary string.
// local
func xaFsElfShdr64(shName any, shType any, shFlags any, shAddr any, shOff any, shSz any, shLink any, shInfo any, shAlign any, shEntsz any) any {
	return bytesConcat(
		[]any{
			bytesU32(shName),
			bytesU32(shType),
			xaFsU64Le(shFlags),
			xaFsU64Le(shAddr),
			xaFsU64Le(shOff),
			xaFsU64Le(shSz),
			bytesU32(shLink),
			bytesU32(shInfo),
			xaFsU64Le(shAlign),
			xaFsU64Le(shEntsz),
		},
	)
}

// Append global leaf symbols into `sym-acc` and `str-acc` for `--out-elf`.
// local
func xaFsElfExecGlobs(lay any, base any, strOff any, symAcc any, strAcc any) any {
	if (lay == nil) {
		return alCons(bytesConcat(reverse(symAcc)), bytesConcat(reverse(strAcc)))
	} else {
		e := alHead(lay)
		nm := nth(2, e)
		va := (base + nth(3, e))
		sz := nth(4, e)
		return xaFsElfExecGlobs(
			alTail(lay),
			base,
			alWrap((strOff + alWrap((alLen(nm) + 1)))),
			alCons(xaFsElfSym24(strOff, 18, 1, va, sz), symAcc),
			alCons(alCat(nm, bytesByte(0)), strAcc),
		)
	}
}

// Emit standalone zero-libc strict-W^X 5-section `ET_EXEC` callable leaf container (`--out-elf`).
// local
func xaFsBuildElf(isX64 any, codeBytes any, layout any, oobOff any, leafAlign any, base any, phys any, entryOff any) any {
	codeLen := alLen(codeBytes)
	eMachine := func() any { if alTruthy(isX64) { return 62 }; return 183 }()
	entryVa := (base + entryOff)
	oobSz := func() any { if alTruthy(isX64) { return 2 }; return 4 }()
	s0 := []any{xaFsElfSym24(0, 0, 0, 0, 0), xaFsElfSym24(0, 3, 1, base, 0)}
	hasLo := (!(oobOff == nil))
	firstGlob := func() any { if alTruthy(hasLo) { return 3 }; return 2 }()
	str0 := func() any { if alTruthy(hasLo) { return []any{alCat("rt_prim_oob", bytesByte(0)), bytesByte(0)} }; return []any{bytesByte(0)} }()
	s1 := func() any { if alTruthy(hasLo) { return alCons(xaFsElfSym24(1, 2, 1, (base + oobOff), oobSz), reverse(s0)) }; return reverse(s0) }()
	strOff0 := func() any { if alTruthy(hasLo) { return 13 }; return 1 }()
	gs := xaFsElfExecGlobs(layout, base, strOff0, s1, str0)
	symStr := alHead(gs)
	strStr := alTail(gs)
	shstr := bytesConcat(
		[]any{
			bytesByte(0),
			".text",
			bytesByte(0),
			".symtab",
			bytesByte(0),
			".strtab",
			bytesByte(0),
			".shstrtab",
			bytesByte(0),
		},
	)
	textOff := 4096
	symOff := xaObjElfAlign(alWrap((textOff + codeLen)), 8)
	padSym := alWrap((symOff - alWrap((textOff + codeLen))))
	strOff := alWrap((symOff + alLen(symStr)))
	shstrOff := alWrap((strOff + alLen(strStr)))
	shdrOff := xaObjElfAlign(alWrap((shstrOff + alLen(shstr))), 8)
	padShdr := alWrap((shdrOff - alWrap((shstrOff + alLen(shstr)))))
	ehdr := bytesConcat(
		[]any{
			bytesByte(127),
			"ELF",
			bytesByte(2),
			bytesByte(1),
			bytesByte(1),
			bytesByte(0),
			xaFsU64Le(0),
			xaFsU16Le(2),
			xaFsU16Le(eMachine),
			bytesU32(1),
			xaFsU64Le(entryVa),
			xaFsU64Le(64),
			xaFsU64Le(shdrOff),
			bytesU32(0),
			xaFsU16Le(64),
			xaFsU16Le(56),
			xaFsU16Le(1),
			xaFsU16Le(64),
			xaFsU16Le(5),
			xaFsU16Le(4),
		},
	)
	phdr := bytesConcat(
		[]any{
			bytesU32(1),
			bytesU32(5),
			xaFsU64Le(textOff),
			xaFsU64Le(base),
			xaFsU64Le(phys),
			xaFsU64Le(codeLen),
			xaFsU64Le(codeLen),
			xaFsU64Le(4096),
		},
	)
	shdrs := bytesConcat(
		[]any{
			xaFsElfShdr64(0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
			xaFsElfShdr64(1, 1, 6, base, textOff, codeLen, 0, 0, leafAlign, 0),
			xaFsElfShdr64(7, 2, 0, 0, symOff, alLen(symStr), 3, firstGlob, 8, 24),
			xaFsElfShdr64(15, 3, 0, 0, strOff, alLen(strStr), 0, 0, 1, 0),
			xaFsElfShdr64(23, 3, 0, 0, shstrOff, alLen(shstr), 0, 0, 1, 0),
		},
	)
	return bytesConcat(
		[]any{
			ehdr,
			phdr,
			xaFsZeros(alWrap((textOff - 120))),
			codeBytes,
			xaFsZeros(padSym),
			symStr,
			strStr,
			shstr,
			xaFsZeros(padShdr),
			shdrs,
		},
	)
}

// True when string `s` appears in string list `xs`.
// local
func xaFsStrInP(s any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xaFsStrInP(s, alTail(xs))
	}
}

// True when `s` is a C99 or C++20 reserved keyword.
// local
func xaFsCKeywordP(s any) any {
	return xaFsStrInP(
		s,
		[]any{
			"alignas",
			"alignof",
			"and",
			"and_eq",
			"asm",
			"auto",
			"bitand",
			"bitor",
			"bool",
			"break",
			"case",
			"catch",
			"char",
			"char8_t",
			"char16_t",
			"char32_t",
			"class",
			"compl",
			"concept",
			"const",
			"consteval",
			"constexpr",
			"constinit",
			"const_cast",
			"continue",
			"co_await",
			"co_return",
			"co_yield",
			"decltype",
			"default",
			"delete",
			"do",
			"double",
			"dynamic_cast",
			"else",
			"enum",
			"explicit",
			"export",
			"extern",
			"false",
			"float",
			"for",
			"friend",
			"goto",
			"if",
			"inline",
			"int",
			"long",
			"mutable",
			"namespace",
			"new",
			"noexcept",
			"not",
			"not_eq",
			"nullptr",
			"operator",
			"or",
			"or_eq",
			"private",
			"protected",
			"public",
			"register",
			"reinterpret_cast",
			"requires",
			"restrict",
			"return",
			"short",
			"signed",
			"sizeof",
			"static",
			"static_assert",
			"static_cast",
			"struct",
			"switch",
			"template",
			"this",
			"thread_local",
			"throw",
			"true",
			"try",
			"typedef",
			"typeid",
			"typename",
			"union",
			"unsigned",
			"using",
			"virtual",
			"void",
			"volatile",
			"wchar_t",
			"while",
			"xor",
			"xor_eq",
			"typeof",
			"typeof_unqual",
			"_Bool",
			"_Complex",
			"_Imaginary",
		},
	)
}

// True when `s` collides with a standard `<stdint.h>` typedef or macro name.
// local
func xaFsStdintIdentP(s any) any {
	return xaFsStrInP(
		s,
		[]any{
			"int8_t",
			"int16_t",
			"int32_t",
			"int64_t",
			"uint8_t",
			"uint16_t",
			"uint32_t",
			"uint64_t",
			"intptr_t",
			"uintptr_t",
			"intmax_t",
			"uintmax_t",
			"int_least8_t",
			"int_least16_t",
			"int_least32_t",
			"int_least64_t",
			"uint_least8_t",
			"uint_least16_t",
			"uint_least32_t",
			"uint_least64_t",
			"int_fast8_t",
			"int_fast16_t",
			"int_fast32_t",
			"int_fast64_t",
			"uint_fast8_t",
			"uint_fast16_t",
			"uint_fast32_t",
			"uint_fast64_t",
			"INT8_MIN",
			"INT16_MIN",
			"INT32_MIN",
			"INT64_MIN",
			"INT8_MAX",
			"INT16_MAX",
			"INT32_MAX",
			"INT64_MAX",
			"UINT8_MAX",
			"UINT16_MAX",
			"UINT32_MAX",
			"UINT64_MAX",
			"INT_LEAST8_MIN",
			"INT_LEAST16_MIN",
			"INT_LEAST32_MIN",
			"INT_LEAST64_MIN",
			"INT_LEAST8_MAX",
			"INT_LEAST16_MAX",
			"INT_LEAST32_MAX",
			"INT_LEAST64_MAX",
			"UINT_LEAST8_MAX",
			"UINT_LEAST16_MAX",
			"UINT_LEAST32_MAX",
			"UINT_LEAST64_MAX",
			"INT_FAST8_MIN",
			"INT_FAST16_MIN",
			"INT_FAST32_MIN",
			"INT_FAST64_MIN",
			"INT_FAST8_MAX",
			"INT_FAST16_MAX",
			"INT_FAST32_MAX",
			"INT_FAST64_MAX",
			"UINT_FAST8_MAX",
			"UINT_FAST16_MAX",
			"UINT_FAST32_MAX",
			"UINT_FAST64_MAX",
			"INTPTR_MIN",
			"INTPTR_MAX",
			"UINTPTR_MAX",
			"INTMAX_MIN",
			"INTMAX_MAX",
			"UINTMAX_MAX",
			"PTRDIFF_MIN",
			"PTRDIFF_MAX",
			"SIZE_MAX",
			"WCHAR_MIN",
			"WCHAR_MAX",
			"WINT_MIN",
			"WINT_MAX",
			"SIG_ATOMIC_MIN",
			"SIG_ATOMIC_MAX",
			"INT8_C",
			"INT16_C",
			"INT32_C",
			"INT64_C",
			"UINT8_C",
			"UINT16_C",
			"UINT32_C",
			"UINT64_C",
			"INTMAX_C",
			"UINTMAX_C",
		},
	)
}

// Convert ASCII lowercase letters in `s` to uppercase for case-insensitive macro/header collision checks.
// local
func xaFsUpcaseLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		c := alAt(s, i)
		return xaFsUpcaseLoop(
			s,
			alWrap((i + 1)),
			n,
			alCons(bytesByte(func() any { if ((c >= 97) && (c <= 122)) { return alWrap((c - 32)) }; return c }()), acc),
		)
	}
}

// Return ASCII-uppercased copy of string `s`.
// local
func xaFsUpcase(s any) any {
	return xaFsUpcaseLoop(s, 0, alLen(s), nil)
}

// Validate a C99+C++20 freestanding header identifier: `[A-Za-z][A-Za-z0-9_]*`, no leading `_`, no `__`, no keyword/`stdint.h`.
// local
func xaFsCheckCIdent(s any, ctx any) any {
	if ((!stringp(s)) ||
		(alLen(s) == 0) ||
		(!(alTruthy(xaFsAlphaP(alAt(s, 0))))) ||
		(!(alTruthy(xaFsCharsOkLoop(s, 0, alLen(s), alSym("cident")))))) {
		panic(alCat("freestanding --emit-header: invalid C/C++ identifier for ", alCat(ctx, alCat(": ", alStr(s)))))
	} else if (stringFind(s, "__", 0) >= 0) {
		panic(alCat("freestanding --emit-header: reserved '__' identifier forbidden for ", alCat(ctx, alCat(": ", s))))
	} else if alTruthy(xaFsCKeywordP(s)) {
		panic(alCat("freestanding --emit-header: C99/C++20 keyword forbidden for ", alCat(ctx, alCat(": ", s))))
	} else if (alTruthy(xaFsStdintIdentP(s)) || alTruthy(xaFsStdintIdentP(xaFsUpcase(s)))) {
		panic(alCat("freestanding --emit-header: <stdint.h> identifier collision for ", alCat(ctx, alCat(": ", s))))
	} else {
		return s
	}
}

// Sanitize header basename into an uppercase single-underscore guard token (never containing `__`).
// local
func xaFsGuardTokLoop(s any, i any, n any, prevUs any, acc any) any {
	if (i >= n) {
		r := bytesConcat(reverse(acc))
		if (alLen(r) == 0) {
			return "HEADER"
		} else {
			return r
		}
	} else {
		c := alAt(s, i)
		u := func() any {
			if ((c >= 97) && (c <= 122)) {
				return alWrap((c - 32))
			} else if (((c >= 65) && (c <= 90)) || ((c >= 48) && (c <= 57))) {
				return c
			} else {
				return 95
			}
		}()
		if (u == 95) {
			if (alTruthy(prevUs) || (acc == nil)) {
				return xaFsGuardTokLoop(s, alWrap((i + 1)), n, true, acc)
			} else {
				return xaFsGuardTokLoop(s, alWrap((i + 1)), n, true, alCons("_", acc))
			}
		} else {
			return xaFsGuardTokLoop(s, alWrap((i + 1)), n, nil, alCons(bytesByte(u), acc))
		}
	}
}

// Derive header include guard `ALIEN_S_<GUARD>_H` from header output path `hdr-path`.
// local
func xaFsHeaderGuard(hdrPath any) any {
	sl := xaFsLastSlash(hdrPath, 0, -1)
	base := func() any { if (sl < 0) { return hdrPath }; return alSub(hdrPath, alWrap((sl + 1)), alLen(hdrPath)) }()
	raw := xaFsGuardTokLoop(base, 0, alLen(base), nil, nil)
	trim := func() any { if ((alLen(raw) > 0) && (alAt(raw, alWrap((alLen(raw) - 1))) == 95)) { return alSub(raw, 0, alWrap((alLen(raw) - 1))) }; return raw }()
	return alCat("ALIEN_S_", alCat(func() any { if (alLen(trim) == 0) { return "MOD" }; return trim }(), "_H"))
}

// Emit `#define <STRUCT>_OFF_<FIELD> <O>` lines for one struct's fields, registering every macro in `macro-m`.
// local
func xaFsHdrFields(snm any, fields any, macroM any, linesAcc any) any {
	if (fields == nil) {
		return alCons(macroM, linesAcc)
	} else {
		fd := alHead(fields)
		fnm := nth(0, fd)
		off := nth(1, fd)
		mnm := alCat(snm, alCat("_OFF_", fnm))
		uk := xaFsUpcase(mnm)
		_ok := xaFsCheckCIdent(mnm, "struct field macro")
		_dup := func() any { if alHas(macroM, uk) { return func() any { panic(alCat("freestanding --emit-header: duplicate macro identifier ", mnm)) }() }; return true }()
		return xaFsHdrFields(
			snm,
			alTail(fields),
			alPut(macroM, uk, true),
			alCons(bytesConcat([]any{"#define ", mnm, " ", alStr(off), "\n"}), linesAcc),
		)
	}
}

// Emit all struct `#define` blocks, returning `(cons macro-m lines-rev)`.
// local
func xaFsHdrStructs(structs any, macroM any, linesAcc any) any {
	if (structs == nil) {
		return alCons(macroM, linesAcc)
	} else {
		st := alHead(structs)
		snm := nth(0, st)
		sz := nth(1, st)
		fields := nth(2, st)
		szm := alCat(snm, "_SIZEOF")
		uk := xaFsUpcase(szm)
		_ok := xaFsCheckCIdent(szm, "struct sizeof macro")
		_dup := func() any { if alHas(macroM, uk) { return func() any { panic(alCat("freestanding --emit-header: duplicate macro identifier ", szm)) }() }; return true }()
		fr := xaFsHdrFields(
			snm,
			fields,
			alPut(macroM, uk, true),
			alCons(bytesConcat([]any{"#define ", szm, " ", alStr(sz), "\n"}), linesAcc),
		)
		return xaFsHdrStructs(alTail(structs), alHead(fr), alCons("\n", alTail(fr)))
	}
}

// Build flattened C parameter list for one leaf, rejecting invalid/reserved/duplicate/macro-colliding parameter names.
// local
func xaFsHdrParams(ps any, fnNm any, macroM any, seenP any, acc any) any {
	if (ps == nil) {
		if (acc == nil) {
			return "void"
		} else {
			return xaFsJoin(reverse(acc), ", ", nil)
		}
	} else {
		p := alHead(ps)
		pnm := nth(0, p)
		pk := nth(1, p)
		if alEq(pk, alSym("i64")) {
			_ok := xaFsCheckCIdent(pnm, alCat("parameter of ", fnNm))
			uk := xaFsUpcase(pnm)
			_dup := func() any { if (alHas(seenP, uk) || alHas(macroM, uk)) { return func() any { panic(alCat("freestanding --emit-header: parameter name collision: ", pnm)) }() }; return true }()
			return xaFsHdrParams(
				alTail(ps),
				fnNm,
				macroM,
				alPut(seenP, uk, true),
				alCons(alCat("int64_t ", pnm), acc),
			)
		} else {
			bnm := alCat(pnm, "_base")
			lnm := alCat(pnm, "_len")
			ub := xaFsUpcase(bnm)
			ul := xaFsUpcase(lnm)
			_ok1 := xaFsCheckCIdent(bnm, alCat("slice base param of ", fnNm))
			_ok2 := xaFsCheckCIdent(lnm, alCat("slice len param of ", fnNm))
			_d1 := func() any {
				if (alHas(seenP, ub) ||
					alHas(macroM, ub) ||
					alHas(seenP, ul) ||
					alHas(macroM, ul) ||
					alEqual(ub, ul)) {
					panic(alCat("freestanding --emit-header: slice parameter collision for ", pnm))
				} else {
					return true
				}
			}()
			ptyp := func() any { if alEq(pk, alSym("slice-mut")) { return "uint8_t *" }; return "const uint8_t *" }()
			return xaFsHdrParams(
				alTail(ps),
				fnNm,
				macroM,
				alPut(alPut(seenP, ub, true), ul, true),
				alCons(alCat("int64_t ", lnm), alCons(alCat(ptyp, bnm), acc)),
			)
		}
	}
}

// Collect uppercased exported leaf function names into `m` for pairwise parameter-vs-function header collision checks.
// local
func xaFsHdrFnSet(leaves any, m any) any {
	if (leaves == nil) {
		return m
	} else {
		return xaFsHdrFnSet(alTail(leaves), alPut(m, xaFsUpcase(nth(1, alHead(leaves))), true))
	}
}

// Emit C prototypes for all exported leaves, enforcing pairwise collision rejection across macros, functions, and params.
// local
func xaFsHdrProtos(leaves any, macroM any, allFnM any, globM any, linesAcc any) any {
	if (leaves == nil) {
		return reverse(linesAcc)
	} else {
		lf := alHead(leaves)
		emit := nth(1, lf)
		ps := nth(2, lf)
		_ok := xaFsCheckCIdent(emit, "exported leaf function")
		uk := xaFsUpcase(emit)
		_dup := func() any { if (alHas(macroM, uk) || alHas(globM, uk)) { return func() any { panic(alCat("freestanding --emit-header: identifier collision with ", emit)) }() }; return true }()
		pstr := xaFsHdrParams(ps, emit, allFnM, map[any]any{}, nil)
		return xaFsHdrProtos(
			alTail(leaves),
			macroM,
			allFnM,
			alPut(globM, uk, true),
			alCons(bytesConcat([]any{"int64_t ", emit, "(", pstr, ");\n"}), linesAcc),
		)
	}
}

// Build complete freestanding C99+C++20 `extern "C"` header text (`#include <stdint.h>` only).
// local
func xaFsBuildHeader(hdrPath any, structs any, leaves any) any {
	guard := xaFsCheckCIdent(xaFsHeaderGuard(hdrPath), "header guard")
	sr := xaFsHdrStructs(structs, alPut(map[any]any{}, xaFsUpcase(guard), true), nil)
	macroM := alHead(sr)
	structLines := reverse(alTail(sr))
	allFnM := xaFsHdrFnSet(leaves, macroM)
	protoLines := xaFsHdrProtos(leaves, macroM, allFnM, macroM, nil)
	return bytesConcat(
		xaAppendFast(
			[]any{
				"#ifndef ",
				guard,
				"\n#define ",
				guard,
				"\n\n#include <stdint.h>\n\n",
				"#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n",
			},
			xaAppendFast(
				structLines,
				xaAppendFast(protoLines, []any{"\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", guard, " */\n"}),
			),
		),
	)
}

// Format leaf entries for S-expression `--emit-symmap`.
// local
func xaFsSymmapLeavesSexp(lay any, codeBytes any, acc any) any {
	if (lay == nil) {
		return bytesConcat(reverse(acc))
	} else {
		e := alHead(lay)
		raw := nth(0, e)
		mir := nth(1, e)
		emit := nth(2, e)
		off := nth(3, e)
		sz := nth(4, e)
		aw := nth(5, e)
		isr := nth(6, e)
		priv := nth(7, e)
		h := xaXifSha256Hex(alSub(codeBytes, off, alWrap((off + sz))))
		line := alCat("    (leaf (name ", alCat(xaIrSexpEsc(raw), alCat(") (mir ", alCat(xaIrSexpEsc(mir), alCat(") (symbol ", alCat(xaIrSexpEsc(emit), alCat(") (offset ", alCat(alStr(off), alCat(") (size ", alCat(alStr(sz), alCat(") (abi-words ", alCat(alStr(aw), alCat(") (isr ", alCat(func() any { if alTruthy(isr) { return "t" }; return "nil" }(), alCat(") (priv ", alCat(func() any { if alTruthy(priv) { return "t" }; return "nil" }(), alCat(") (sha256 ", alCat(xaIrSexpEsc(h), "))\n"))))))))))))))))))
		return xaFsSymmapLeavesSexp(alTail(lay), codeBytes, alCons(line, acc))
	}
}

// Format 4-tuple relocation entries for S-expression `--emit-symmap`.
// local
func xaFsSymmapRelocsSexp(r4s any, acc any) any {
	if (r4s == nil) {
		return bytesConcat(reverse(acc))
	} else {
		r := alHead(r4s)
		return xaFsSymmapRelocsSexp(
			alTail(r4s),
			alCons(alCat("    (", alCat(alStr(nth(0, r)), alCat(" ", alCat(alStr(nth(1, r)), alCat(" ", alCat(xaIrSexpEsc(nth(2, r)), alCat(" ", alCat(alStr(nth(3, r)), ")\n")))))))), acc),
		)
	}
}

// Format leaf entries for JSON `--emit-symmap`.
// local
func xaFsSymmapLeavesJson(lay any, codeBytes any, acc any) any {
	if (lay == nil) {
		return xaFsJoin(reverse(acc), ",\n", nil)
	} else {
		e := alHead(lay)
		raw := nth(0, e)
		mir := nth(1, e)
		emit := nth(2, e)
		off := nth(3, e)
		sz := nth(4, e)
		aw := nth(5, e)
		isr := nth(6, e)
		priv := nth(7, e)
		h := xaXifSha256Hex(alSub(codeBytes, off, alWrap((off + sz))))
		obj := bytesConcat(
			[]any{
				"    {\"name\": ",
				xaIrSexpEsc(raw),
				", \"mir\": ",
				xaIrSexpEsc(mir),
				", \"symbol\": ",
				xaIrSexpEsc(emit),
				", \"offset\": ",
				alStr(off),
				", \"size\": ",
				alStr(sz),
				", \"abi_words\": ",
				alStr(aw),
				", \"isr\": ",
				func() any { if alTruthy(isr) { return "true" }; return "false" }(),
				", \"priv\": ",
				func() any { if alTruthy(priv) { return "true" }; return "false" }(),
				", \"sha256\": ",
				xaIrSexpEsc(h),
				"}",
			},
		)
		return xaFsSymmapLeavesJson(alTail(lay), codeBytes, alCons(obj, acc))
	}
}

// Format 4-tuple relocation entries for JSON `--emit-symmap`.
// local
func xaFsSymmapRelocsJson(r4s any, acc any) any {
	if (r4s == nil) {
		return xaFsJoin(reverse(acc), ",\n", nil)
	} else {
		r := alHead(r4s)
		return xaFsSymmapRelocsJson(
			alTail(r4s),
			alCons(alCat("    {\"r_offset\": ", alCat(alStr(nth(0, r)), alCat(", \"r_type\": ", alCat(alStr(nth(1, r)), alCat(", \"target_sym\": ", alCat(xaIrSexpEsc(nth(2, r)), alCat(", \"r_addend\": ", alCat(alStr(nth(3, r)), "}")))))))), acc),
		)
	}
}

// Emit deterministic symbol/layout/relocation/SHA-256 manifest in S-expression or JSON (`.json`).
// local
func xaFsBuildSymmap(path any, tgtName any, isa any, secName any, leafAlign any, codeBytes any, hasOob any, trapMode any, trapSym any, oobOff any, lay any, r4s any) any {
	codeSha := xaXifSha256Hex(codeBytes)
	tmStr := func() any {
		if alEq(trapMode, alSym("inline")) {
			return "inline"
		} else if alEq(trapMode, alSym("extern")) {
			return "extern"
		} else {
			return "sym"
		}
	}()
	tsym := func() any { if alTruthy(hasOob) { return trapSym }; return nil }()
	if alTruthy(xaFsSfxP(path, ".json")) {
		return bytesConcat(
			[]any{
				"{\n  \"target\": ",
				xaIrSexpEsc(tgtName),
				",\n",
				"  \"isa\": ",
				xaIrSexpEsc(isa),
				",\n",
				"  \"section\": ",
				xaIrSexpEsc(secName),
				",\n",
				"  \"leaf_align\": ",
				alStr(leafAlign),
				",\n",
				"  \"code_size\": ",
				alStr(alLen(codeBytes)),
				",\n",
				"  \"code_sha256\": ",
				xaIrSexpEsc(codeSha),
				",\n",
				"  \"trap_mode\": ",
				xaIrSexpEsc(tmStr),
				",\n",
				"  \"trap_symbol\": ",
				func() any { if (tsym == nil) { return "null" }; return xaIrSexpEsc(tsym) }(),
				",\n",
				"  \"trap_offset\": ",
				func() any { if (oobOff == nil) { return "null" }; return alStr(oobOff) }(),
				",\n",
				"  \"leaves\": [\n",
				xaFsSymmapLeavesJson(lay, codeBytes, nil),
				"\n  ],\n",
				"  \"relocations\": [\n",
				xaFsSymmapRelocsJson(r4s, nil),
				"\n  ]\n}\n",
			},
		)
	} else {
		return bytesConcat(
			[]any{
				"(alien-s-symmap\n",
				"  (target ",
				xaIrSexpEsc(tgtName),
				")\n",
				"  (isa ",
				xaIrSexpEsc(isa),
				")\n",
				"  (section ",
				xaIrSexpEsc(secName),
				")\n",
				"  (leaf-align ",
				alStr(leafAlign),
				")\n",
				"  (code-size ",
				alStr(alLen(codeBytes)),
				")\n",
				"  (code-sha256 ",
				xaIrSexpEsc(codeSha),
				")\n",
				"  (trap-mode ",
				xaIrSexpEsc(tmStr),
				")\n",
				"  (trap-symbol ",
				func() any { if (tsym == nil) { return "nil" }; return xaIrSexpEsc(tsym) }(),
				")\n",
				"  (trap-offset ",
				func() any { if (oobOff == nil) { return "nil" }; return alStr(oobOff) }(),
				")\n",
				"  (leaves\n",
				xaFsSymmapLeavesSexp(lay, codeBytes, nil),
				"  )\n",
				"  (relocations\n",
				xaFsSymmapRelocsSexp(r4s, nil),
				"  ))\n",
			},
		)
	}
}

// Relabel x86-64 leaf entry `(0 nm)`, tail-call `(7 nm)`, and intra-module call `(9 nm)` to `xfn:<nm>` for canonical `--emit-mir`.
// local
func xaFsMirX64Relabel(ir any, leafSet any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else {
		ins := alHead(ir)
		op := alHead(ins)
		ins1 := func() any { if (((op == 0) || (op == 7) || (op == 9)) && stringp(nth(1, ins)) && alHas(leafSet, nth(1, ins))) { return alCons(op, alCons(alCat("xfn:", nth(1, ins)), alTail(alTail(ins)))) }; return ins }()
		return xaFsMirX64Relabel(alTail(ir), leafSet, alCons(ins1, acc))
	}
}

// Compute AArch64 stack frame size in bytes from prologue `stp-pre` and `sub-i sp, sp, imm`.
// local
func xaFsA64FrameBytes(ir any, acc any) any {
	if (ir == nil) {
		return acc
	} else {
		ins := alHead(ir)
		op := alHead(ins)
		if (alEq(op, alSym("lbl")) || alEq(op, alSym("mov-rr"))) {
			return xaFsA64FrameBytes(alTail(ir), acc)
		} else if (alEq(op, alSym("stp-pre")) && (nth(3, ins) == 31) && (nth(4, ins) < 0)) {
			return xaFsA64FrameBytes(alTail(ir), alWrap((acc + alWrap((alWrap((0 - nth(4, ins))) * 8)))))
		} else if (alEq(op, alSym("sub-i")) && (nth(1, ins) == 31) && (nth(2, ins) == 31)) {
			return xaFsA64FrameBytes(alTail(ir), alWrap((acc + nth(3, ins))))
		} else {
			return acc
		}
	}
}

// Serialize x86-64 per-leaf canonical MIR entries for `(xa-air-mir-dump "x64-alien-s" nil nil (...))`.
// local
func xaFsMirX64Entries(prepped any, leaves any, leafSet any, acc any) any {
	if (prepped == nil) {
		return bytesConcat(reverse(acc))
	} else {
		ir := xaFsMirX64Relabel(alTail(alHead(prepped)), leafSet, nil)
		mirNm := alCat("xfn:", nth(0, alHead(leaves)))
		ent := bytesConcat([]any{"(", xaIrSexpEsc(mirNm), " 0 0 t\n", xaIrSexpList(ir), " nil)\n"})
		return xaFsMirX64Entries(alTail(prepped), alTail(leaves), leafSet, alCons(ent, acc))
	}
}

// Serialize AArch64 per-leaf canonical MIR entries for `(xa-air-a64-mir-dump-v2 "a64-alien-s" nil nil (...))`.
// local
func xaFsMirA64Entries(prepped any, lfuncs any, acc any) any {
	if (prepped == nil) {
		return bytesConcat(reverse(acc))
	} else {
		ir := alTail(alHead(prepped))
		afn := alHead(lfuncs)
		nm := xaAirFnName(afn)
		fb := xaFsA64FrameBytes(ir, 0)
		ent := bytesConcat(
			[]any{
				"(",
				xaIrSexpEsc(nm),
				" 0 ",
				alStr(fb),
				" t\n",
				xaDumpAirA64Insts(ir),
				" nil",
				xaBeA64MirDumpEvData(afn, ir, nil),
				")\n",
			},
		)
		return xaFsMirA64Entries(alTail(prepped), alTail(lfuncs), alCons(ent, acc))
	}
}

// Emit canonical post-relaxation MIR dump keeping `"rt_prim_oob"` and unprefixed canonical labels.
// local
func xaFsBuildMir(isa any, prepped any, leaves any, lfuncs any) any {
	if alEqual(isa, "x86-64") {
		return bytesConcat(
			[]any{
				"(xa-air-mir-dump \"x64-alien-s\" nil nil\n(\n",
				xaFsMirX64Entries(prepped, leaves, xaFsBuildLeafSet(leaves, map[any]any{}), nil),
				"))\n",
			},
		)
	} else {
		return bytesConcat(
			[]any{
				xaBeA64MirDumpHead("a64-alien-s", nil, nil),
				"(\n",
				xaFsMirA64Entries(prepped, lfuncs, nil),
				"))\n",
			},
		)
	}
}

// Best-effort unlink of all staged temp file paths in `tmps`.
// local
// !caps: (!fs-rw !try)
func xaFsCleanupTmps(tmps any) any {
	if (tmps == nil) {
		return nil
	} else {
		_u := xaTry(
			func() any {
				return sysUnlink(alHead(tmps))
			},
		)
		return xaFsCleanupTmps(alTail(tmps))
	}
}

// Write each `(dst . content)` into a private sibling temp file, returning `((tmp . dst) ...)` in order.
// local
// !caps: (!fs-rw !try)
func xaFsStageFiles(outputs any, ts any, idx any, staged any) any {
	if (outputs == nil) {
		return reverse(staged)
	} else {
		it := alHead(outputs)
		dst := alHead(it)
		content := alTail(it)
		tmp := alCat(dst, alCat(".xa-fs-tmp.", alCat(ts, alCat(".", alStr(idx)))))
		r := xaTry(
			func() any {
				return writeFile(tmp, content)
			},
		)
		if (vecp(r) && alEq(alVecRef(r, 0), alSym("ok"))) {
			return xaFsStageFiles(alTail(outputs), ts, alWrap((idx + 1)), alCons(alCons(tmp, dst), staged))
		} else {
			xaFsCleanupTmps(alCons(tmp, xaFsFstList(staged, nil)))
			panic(alCat("freestanding: failed staging output ", alCat(dst, alCat(": ", alStr(func() any { if vecp(r) { return alVecRef(r, 1) }; return r }())))))
		}
	}
}

// Extract list of `car`s from a list of pairs.
// local
func xaFsFstList(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaFsFstList(alTail(ps), alCons(alHead(alHead(ps)), acc))
	}
}

// Atomically publish all staged `(tmp . dst)` files via `sys-rename`, cleaning up remaining temps on error.
// local
// !caps: (!fs-rw !try)
func xaFsPublishStaged(staged any) any {
	if (staged == nil) {
		return true
	} else {
		it := alHead(staged)
		tmp := alHead(it)
		dst := alTail(it)
		r := xaTry(
			func() any {
				return sysRename(tmp, dst)
			},
		)
		if (vecp(r) && alEq(alVecRef(r, 0), alSym("ok"))) {
			return xaFsPublishStaged(alTail(staged))
		} else {
			xaFsCleanupTmps(xaFsFstList(staged, nil))
			panic(alCat("freestanding: failed publishing output ", alCat(dst, alCat(": ", alStr(func() any { if vecp(r) { return alVecRef(r, 1) }; return r }())))))
		}
	}
}

// Build direct `fn-lbl-map` mapping each leaf raw name to `(list raw nil abi-words)` for both x86-64 and AArch64.
// local
func xaFsBuildLmap(leaves any, isX64 any, m any) any {
	if (leaves == nil) {
		return m
	} else {
		lf := alHead(leaves)
		raw := nth(0, lf)
		aw := nth(3, lf)
		return xaFsBuildLmap(alTail(leaves), isX64, alPut(m, raw, []any{raw, nil, aw}))
	}
}

// Build allowed direct-call target set `{raw-leaf-names...} U {"rt_prim_oob"}`.
// local
func xaFsBuildCallSet(leaves any, isX64 any, m any) any {
	if (leaves == nil) {
		return alPut(m, "rt_prim_oob", true)
	} else {
		return xaFsBuildCallSet(alTail(leaves), isX64, alPut(m, nth(0, alHead(leaves)), true))
	}
}

// Build set of raw leaf names in the module.
// local
func xaFsBuildLeafSet(leaves any, m any) any {
	if (leaves == nil) {
		return m
	} else {
		return xaFsBuildLeafSet(alTail(leaves), alPut(m, nth(0, alHead(leaves)), true))
	}
}

// Validate all parsed freestanding options and return normalized configuration vector.
// local
// !caps: (!fs-ro !try)
func xaFsValidateOpts(opts any) any {
	td := xaTgtLookup(alGet(opts, "target"))
	_tchk := func() any { if (pairp(td) && alTruthy(xaTgtFreestandingP(td))) { return true }; return func() any { panic(alCat("freestanding: expected freestanding target, got: ", alStr(alGet(opts, "target")))) }() }()
	isa := xaTgtIsa(td)
	isX64 := alEqual(isa, "x86-64")
	fpath := alGet(opts, "file")
	_fchk := func() any { if (stringp(fpath) && (alLen(fpath) > 0)) { return true }; return func() any { panic("freestanding: missing required --file <path.aln>") }() }()
	outObj := alGet(opts, "out-obj")
	outElf := alGet(opts, "out-elf")
	outBin := alGet(opts, "out-bin")
	hasObj := (stringp(outObj) && (alLen(outObj) > 0))
	hasElf := (stringp(outElf) && (alLen(outElf) > 0))
	hasBin := (stringp(outBin) && (alLen(outBin) > 0))
	_pchk := func() any { if (alTruthy(hasObj) || alTruthy(hasElf) || alTruthy(hasBin)) { return true }; return func() any { panic("freestanding: at least one primary output (--out-obj, --out-elf, or --out-bin) is required") }() }()
	_echk := func() any {
		if ((!alTruthy(hasElf)) &&
			(alHas(opts, "base-addr") || alHas(opts, "phys-addr") || alHas(opts, "entry"))) {
			panic("freestanding: --base-addr, --phys-addr, and --entry require --out-elf")
		} else {
			return true
		}
	}()
	_schk := func() any { if ((!alTruthy(hasObj)) && alHas(opts, "section")) { return func() any { panic("freestanding: --section requires --out-obj") }() }; return true }()
	secName := func() any { if alHas(opts, "section") { return xaFsValidateSection(alGet(opts, "section")) }; return ".text" }()
	symPfx := xaFsValidateSymPfx(alGet(opts, "sym-prefix"))
	leafAlign := xaFsValidateLeafAlign(alGet(opts, "leaf-align"), (!alTruthy(isX64)))
	tm := xaFsValidateTrapMode(alGet(opts, "trap-mode"), hasObj, hasElf, hasBin)
	cwd := sysGetcwd()
	_alias := xaFsCheckPathAliases(
		[]any{
			alCons("--file", fpath),
			alCons("--out-obj", outObj),
			alCons("--out-elf", outElf),
			alCons("--out-bin", outBin),
			alCons("--emit-header", alGet(opts, "emit-header")),
			alCons("--emit-symmap", alGet(opts, "emit-symmap")),
			alCons("--emit-mir", alGet(opts, "emit-mir")),
		},
		map[any]any{},
		map[any]any{},
		cwd,
	)
	return []any{
		td,
		isa,
		isX64,
		fpath,
		outObj,
		outElf,
		outBin,
		alGet(opts, "emit-header"),
		alGet(opts, "emit-symmap"),
		alGet(opts, "emit-mir"),
		secName,
		symPfx,
		leafAlign,
		alHead(tm),
		alTail(tm),
		(!(alGet(opts, "o2") == nil)),
		(!(alGet(opts, "allow-priv-isa") == nil)),
		(!(alGet(opts, "allow-fp-simd") == nil)),
		alGet(opts, "quoted-defs"),
		alGet(opts, "base-addr"),
		alGet(opts, "phys-addr"),
		alGet(opts, "entry"),
	}
}

// Compile AArch64 AIR-L functions sequentially without IPRA so every `call-leaf` preserves strict AAPCS64 call-clobbers.
// local
func xaFsA64CompileFns(funcs any, lmap any, cmod any, target any, acc any) any {
	if (funcs == nil) {
		return xaAirOk([]any{reverse(acc), cmod})
	} else {
		r := xaBeA64CompileFnWithTgt(alHead(funcs), lmap, map[any]any{}, cmod, nil, true, target)
		if alTruthy(xaAirErrP(r)) {
			return r
		} else {
			pl := alTail(r)
			return xaFsA64CompileFns(alTail(funcs), lmap, nth(1, pl), target, alCons(nth(0, pl), acc))
		}
	}
}

// Compile AIR-L module `lmod` through the x86-64 or AArch64 backend, audit final MIR, layout, and encode.
// local
func xaFsCompileBackend(lmod any, leaves any, privM any, cfg any) any {
	isa := alVecRef(cfg, 1)
	isX64 := alVecRef(cfg, 2)
	leafAlign := alVecRef(cfg, 12)
	trapMode := alVecRef(cfg, 13)
	trapSym := alVecRef(cfg, 14)
	o2P := alVecRef(cfg, 15)
	allowPriv := alVecRef(cfg, 16)
	allowFp := alVecRef(cfg, 17)
	extTrapP := (!(alEq(trapMode, alSym("inline"))))
	lmap := xaFsBuildLmap(leaves, isX64, map[any]any{})
	callM := xaFsBuildCallSet(leaves, isX64, map[any]any{})
	cmod0 := func() any { if (alTruthy(isX64) && alTruthy(o2P)) { return xaCmodSetO2(xaCmodNew(), true) }; return xaCmodNew() }()
	cres := func() any { if alTruthy(isX64) { return xaBeX64CompileModFullOptsEx(lmod, lmap, cmod0, nil, true, nil, true, extTrapP) }; return xaFsA64CompileFns(xaAirModFuncs(lmod), lmap, cmod0, xaAirRaTargetA64(), nil) }()
	_cerr := func() any { if alTruthy(xaAirErrP(cres)) { return func() any { panic(alCat("freestanding backend failed: ", alStr(alTail(cres)))) }() }; return true }()
	rawIrs := nth(0, alTail(cres))
	cmod1 := nth(1, alTail(cres))
	_nd := func() any { if (xaCmodXcmdata(cmod1) == nil) { return true }; return func() any { panic("freestanding: generated constant/data pool is forbidden on freestanding targets") }() }()
	prepped := func() any {
		if alTruthy(isX64) {
			return xaFsX64PrepLeaves(
				rawIrs,
				cmod1,
				o2P,
				extTrapP,
				leafAlign,
				alWrap((xaFsX64MaxLblAll(rawIrs, 1000) + 1)),
				nil,
			)
		} else {
			return xaFsA64PrepLeaves(rawIrs, nil)
		}
	}()
	auditIrs := xaFsCdrList(prepped, nil)
	_ma := xaFsAuditMir(auditIrs, leaves, isa, callM, allowPriv, allowFp, extTrapP)
	hasOob := xaFsAnyOobP(prepped, isX64)
	layRes := xaFsLayoutLeaves(prepped, leaves, isa, leafAlign, privM, 0, 0, nil, nil)
	enc := xaFsEncodeAuthoritative(
		nth(0, layRes),
		nth(2, layRes),
		isa,
		leafAlign,
		hasOob,
		trapMode,
		trapSym,
	)
	return []any{prepped, hasOob, nth(1, layRes), enc}
}

// Extract list of `cdr`s from a list of pairs in order.
// local
func xaFsCdrList(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaFsCdrList(alTail(ps), alCons(alTail(alHead(ps)), acc))
	}
}

// Assemble all requested output `(path . bytes)` pairs before any file is written.
// local
func xaFsBuildOutputs(cfg any, structs any, leaves any, lfuncs any, prepped any, hasOob any, lay any, enc any) any {
	td := alVecRef(cfg, 0)
	isa := alVecRef(cfg, 1)
	isX64 := alVecRef(cfg, 2)
	outObj := alVecRef(cfg, 4)
	outElf := alVecRef(cfg, 5)
	outBin := alVecRef(cfg, 6)
	emitHdr := alVecRef(cfg, 7)
	emitSym := alVecRef(cfg, 8)
	emitMir := alVecRef(cfg, 9)
	secName := alVecRef(cfg, 10)
	leafAlign := alVecRef(cfg, 12)
	trapMode := alVecRef(cfg, 13)
	trapSym := alVecRef(cfg, 14)
	codeBytes := nth(0, enc)
	trelocs := nth(1, enc)
	r4s := nth(2, enc)
	oobOff := nth(3, enc)
	outs := nil
	outs_2 := func() any { if stringp(emitHdr) { return alCons(alCons(emitHdr, xaFsBuildHeader(emitHdr, structs, leaves)), outs) }; return outs }()
	outs_3 := func() any { if stringp(emitMir) { return alCons(alCons(emitMir, xaFsBuildMir(isa, prepped, leaves, lfuncs)), outs_2) }; return outs_2 }()
	outs_4 := func() any {
		if stringp(emitSym) {
			return alCons(alCons(emitSym, xaFsBuildSymmap(
				emitSym,
				xaTgtName(td),
				isa,
				secName,
				leafAlign,
				codeBytes,
				hasOob,
				trapMode,
				trapSym,
				oobOff,
				lay,
				r4s,
			)), outs_3)
		} else {
			return outs_3
		}
	}()
	outs_5 := func() any { if stringp(outBin) { return alCons(alCons(outBin, codeBytes), outs_4) }; return outs_4 }()
	outs_6 := func() any {
		if stringp(outObj) {
			return alCons(alCons(outObj, xaFsBuildObj(
				isa,
				codeBytes,
				trelocs,
				r4s,
				oobOff,
				hasOob,
				trapMode,
				trapSym,
				lay,
				secName,
				leafAlign,
			)), outs_5)
		} else {
			return outs_5
		}
	}()
	outs_7 := func() any {
		if stringp(outElf) {
			eoff := xaFsFindEntryOff(alVecRef(cfg, 21), lay)
			ap := xaFsValidateElfAddrs(alVecRef(cfg, 19), alVecRef(cfg, 20), alLen(codeBytes), isX64)
			return alCons(alCons(outElf, xaFsBuildElf(isX64, codeBytes, lay, oobOff, leafAlign, alHead(ap), alTail(ap), eoff)), outs_6)
		} else {
			return outs_6
		}
	}()
	return reverse(outs_7)
}

// Return `t` when AIR-L op `op` accepts a non-imm32 `i64` immediate suitable for freestanding loop hoisting on `is-x64`.
// local
func xaFsHlOpP(op any, isX64 any) any {
	return alOr(
		alEqual(op, "l.mul"),
		func() any {
			return alOr(
				alEqual(op, "l.mulh"),
				func() any {
					return alOr(
						alEqual(op, "l.umulh"),
						func() any {
							return alOr(
								alEqual(op, "l.add"),
								func() any {
									return alOr(
										alEqual(op, "l.sub"),
										func() any {
											return alOr(
												alEqual(op, "l.eq"),
												func() any {
													return alOr(
														alEqual(op, "l.ne"),
														func() any {
															return alOr(
																alEqual(op, "l.lt"),
																func() any {
																	return alOr(
																		alEqual(op, "l.le"),
																		func() any {
																			return alOr(
																				alEqual(op, "l.gt"),
																				func() any {
																					return alOr(
																						alEqual(op, "l.ge"),
																						func() any {
																							return alOr(
																								alEqual(op, "l.ult"),
																								func() any {
																									return alOr(
																										alEqual(op, "l.ule"),
																										func() any {
																											return alOr(
																												alEqual(op, "l.ugt"),
																												func() any {
																													return alOr(
																														alEqual(op, "l.uge"),
																														func() any {
																															return alAnd(
																																isX64,
																																func() any {
																																	return (alEqual(op, "l.and") || alEqual(op, "l.or") || alEqual(op, "l.xor"))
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
		},
	)
}

// Return `c` when operand `arg` is a non-imm32 `i64` immediate (excluding `l.add` with `0`), else `nil`.
// local
func xaFsHlBigImm(op any, arg any) any {
	if (alEq(xaAirVOpTag(arg), alSym("imm-i")) &&
		(!(alEqual(op, "l.add") && alEqual(arg, []any{alSym("imm-i"), 0})))) {
		c := xaAirVOpArg1(arg)
		if (numberp(c) && (!f64p(c)) && (!alTruthy(xaAirOptKbImm32P(c)))) {
			return c
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Tally non-imm32 `i64` immediate operand occurrences in `insts[i..n)` into `(cnt-m . keys)`.
// local
func xaFsHlCountInsts(insts any, i any, n any, isX64 any, cntM any, ks any) any {
	if (i >= n) {
		return alCons(cntM, ks)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alTruthy(xaFsHlOpP(op, isX64)) && pairp(args) && pairp(alTail(args))) {
			c0 := xaFsHlBigImm(op, nth(0, args))
			c1 := xaFsHlBigImm(op, nth(1, args))
			r0 := func() any {
				if (c0 == nil) {
					return alCons(cntM, ks)
				} else {
					p := func() any { if alHas(cntM, c0) { return alGet(cntM, c0) }; return 0 }()
					return alCons(alPut(cntM, c0, alWrap((p + 1))), func() any { if (p == 0) { return alCons(c0, ks) }; return ks }())
				}
			}()
			cm1 := alHead(r0)
			ks1 := alTail(r0)
			r1 := func() any {
				if (c1 == nil) {
					return r0
				} else {
					p := func() any { if alHas(cm1, c1) { return alGet(cm1, c1) }; return 0 }()
					return alCons(alPut(cm1, c1, alWrap((p + 1))), func() any { if (p == 0) { return alCons(c1, ks1) }; return ks1 }())
				}
			}()
			return xaFsHlCountInsts(insts, alWrap((i + 1)), n, isX64, alHead(r1), alTail(r1))
		} else {
			return xaFsHlCountInsts(insts, alWrap((i + 1)), n, isX64, cntM, ks)
		}
	}
}

// Tally non-imm32 `i64` immediate occurrences across all loop blocks `bids`.
// local
func xaFsHlCountBlks(bids any, bm any, isX64 any, cntM any, ks any) any {
	if (bids == nil) {
		return alCons(cntM, ks)
	} else {
		iv := alGet(bm, alHead(bids))
		r := xaFsHlCountInsts(iv, 0, alLen(iv), isX64, cntM, ks)
		return xaFsHlCountBlks(alTail(bids), bm, isX64, alHead(r), alTail(r))
	}
}

// Scan preheader instructions `iv[i..n)` for existing non-imm32 `(= (v i64) (l.add (imm-i k) (imm-i 0)))` defs into `k -> v`.
// local
func xaFsHlPreDefs(iv any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		k := func() any {
			if (alEqual(op, "l.add") &&
				pairp(dsts) &&
				alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 0}) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("imm-i"))) {
				return xaAirVOpArg1(nth(0, args))
			} else {
				return nil
			}
		}()
		m1 := func() any { if ((!(k == nil)) && numberp(k) && (!f64p(k)) && (!alTruthy(xaAirOptKbImm32P(k)))) { return alPut(m, k, nth(0, alHead(dsts))) }; return m }()
		return xaFsHlPreDefs(iv, alWrap((i + 1)), n, m1)
	}
}

// Pick the highest-frequency unchosen constant from `ks` in `cnt-m`.
// local
func xaFsHlPickBest(ks any, cntM any, taken any, bestK any, bestW any) any {
	if (ks == nil) {
		return bestK
	} else {
		k := alHead(ks)
		w := alGet(cntM, k)
		if ((!(alHas(taken, k))) && (w > bestW)) {
			return xaFsHlPickBest(alTail(ks), cntM, taken, k, w)
		} else {
			return xaFsHlPickBest(alTail(ks), cntM, taken, bestK, bestW)
		}
	}
}

// Select up to `rem` constants to hoist into preheader, reusing preheader defs in `pre-m` when present.
// Returns `(list km pins-km pins id)` where `pins-km` holds only newly prepended constants (dominating all of `pre`).
// local
func xaFsHlPickN(ks any, cntM any, preM any, valtbl any, rem any, id any, km any, pkm any, insAcc any) any {
	if (rem <= 0) {
		return []any{km, pkm, reverse(insAcc), id}
	} else {
		bk := xaFsHlPickBest(ks, cntM, km, nil, 0)
		if (bk == nil) {
			return []any{km, pkm, reverse(insAcc), id}
		} else if alHas(preM, bk) {
			return xaFsHlPickN(
				ks,
				cntM,
				preM,
				valtbl,
				alWrap((rem - 1)),
				id,
				alPut(km, bk, alGet(preM, bk)),
				pkm,
				insAcc,
			)
		} else {
			fr := xaAirOptFreshVar("_fshk_", id, valtbl)
			vn := alHead(fr)
			mi := xaAirMkInst(
				[]any{[]any{vn, "i64"}},
				"l.add",
				[]any{[]any{alSym("imm-i"), bk}, []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			)
			return xaFsHlPickN(
				ks,
				cntM,
				preM,
				valtbl,
				alWrap((rem - 1)),
				alTail(fr),
				alPut(km, bk, vn),
				alPut(pkm, bk, vn),
				alCons(mi, insAcc),
			)
		}
	}
}

// Rewrite hoisted immediate operands in `insts[i..n)` to `(var vn)` according to `km`; returns new vec or `nil`.
// local
func xaFsHlRwInsts(insts any, i any, n any, isX64 any, km any, acc any, chg any) any {
	if (i >= n) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alTruthy(xaFsHlOpP(op, isX64)) && pairp(args) && pairp(alTail(args))) {
			a0 := nth(0, args)
			a1 := nth(1, args)
			c0 := xaFsHlBigImm(op, a0)
			c1 := xaFsHlBigImm(op, a1)
			h0 := ((!(c0 == nil)) && alHas(km, c0))
			h1 := ((!(c1 == nil)) && alHas(km, c1))
			if (alTruthy(h0) || alTruthy(h1)) {
				na0 := func() any { if alTruthy(h0) { return []any{alSym("var"), alGet(km, c0)} }; return a0 }()
				na1 := func() any { if alTruthy(h1) { return []any{alSym("var"), alGet(km, c1)} }; return a1 }()
				nins := xaAirMkInst(
					xaAirInstDsts(ins),
					xaAirInstOp(ins),
					alCons(na0, alCons(na1, alTail(alTail(args)))),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaFsHlRwInsts(insts, alWrap((i + 1)), n, isX64, km, alCons(nins, acc), true)
			} else {
				return xaFsHlRwInsts(insts, alWrap((i + 1)), n, isX64, km, alCons(ins, acc), chg)
			}
		} else {
			return xaFsHlRwInsts(insts, alWrap((i + 1)), n, isX64, km, alCons(ins, acc), chg)
		}
	}
}

// Rewrite hoisted immediate operands across every block in `bids`.
// local
func xaFsHlRwBlks(bids any, bm any, isX64 any, km any) any {
	if (bids == nil) {
		return bm
	} else {
		b := alHead(bids)
		iv := alGet(bm, b)
		nv := xaFsHlRwInsts(iv, 0, alLen(iv), isX64, km, nil, nil)
		return xaFsHlRwBlks(
			alTail(bids),
			func() any { if (nv == nil) { return bm }; return alPut(bm, b, nv) }(),
			isX64,
			km,
		)
	}
}

// Prepend `pins` at the start of `pv` (before existing instructions so `br` compare-branch fusion stays intact).
// local
func xaFsHlVecPrepend(pins any, pv any, i any, n any, acc any) any {
	if pairp(pins) {
		return xaFsHlVecPrepend(alTail(pins), pv, i, n, alCons(alHead(pins), acc))
	} else if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaFsHlVecPrepend(nil, pv, alWrap((i + 1)), n, alCons(alVecRef(pv, i), acc))
	}
}

// Hoist non-imm32 loop-invariant constants across all natural loops `hdrs` into their preheaders.
// local
func xaFsHlLoops(hdrs any, hm any, predsM any, rn any, rpo any, blocks any, blkidx any, valtbl any, bm any, entryIns any, id any, isX64 any, chg any) any {
	if (hdrs == nil) {
		return []any{bm, entryIns, id, chg}
	} else {
		h := alHead(hdrs)
		li := xaAirOptLicmLoopInfo(h, hm, predsM, rn, rpo, bm, blocks, blkidx, valtbl)
		bids := nth(1, li)
		pre := nth(2, li)
		if ((pre == nil) ||
			(numberp(pre) && alHas(hm, pre)) ||
			(!(alTruthy(xaAirOptLhLoopSafeP(bids, bm))))) {
			return xaFsHlLoops(
				alTail(hdrs),
				hm,
				predsM,
				rn,
				rpo,
				blocks,
				blkidx,
				valtbl,
				bm,
				entryIns,
				id,
				isX64,
				chg,
			)
		} else {
			cr := xaFsHlCountBlks(bids, bm, isX64, map[any]any{}, nil)
			preM := func() any {
				if alEq(pre, alSym("entry")) {
					return map[any]any{}
				} else {
					e0 := alGet(bm, 0)
					pm0 := xaFsHlPreDefs(e0, 0, alLen(e0), map[any]any{})
					if (numberp(pre) && (!(pre == 0))) {
						pv0 := alGet(bm, pre)
						return xaFsHlPreDefs(pv0, 0, alLen(pv0), pm0)
					} else {
						return pm0
					}
				}
			}()
			pr := xaFsHlPickN(alTail(cr), alHead(cr), preM, valtbl, 4, id, map[any]any{}, map[any]any{}, nil)
			km := nth(0, pr)
			pkm := nth(1, pr)
			pins := nth(2, pr)
			nid := nth(3, pr)
			if (alLen(km) == 0) {
				return xaFsHlLoops(
					alTail(hdrs),
					hm,
					predsM,
					rn,
					rpo,
					blocks,
					blkidx,
					valtbl,
					bm,
					entryIns,
					nid,
					isX64,
					chg,
				)
			} else {
				bm1 := xaFsHlRwBlks(bids, bm, isX64, km)
				if (pins == nil) {
					return xaFsHlLoops(
						alTail(hdrs),
						hm,
						predsM,
						rn,
						rpo,
						blocks,
						blkidx,
						valtbl,
						bm1,
						entryIns,
						nid,
						isX64,
						true,
					)
				} else if alEq(pre, alSym("entry")) {
					return xaFsHlLoops(
						alTail(hdrs),
						hm,
						predsM,
						rn,
						rpo,
						blocks,
						blkidx,
						valtbl,
						bm1,
						xaAppendFast(entryIns, pins),
						nid,
						isX64,
						true,
					)
				} else {
					pv := alGet(bm1, pre)
					pvRw := xaFsHlRwInsts(pv, 0, alLen(pv), isX64, pkm, nil, nil)
					pv2 := func() any { if (pvRw == nil) { return pv }; return pvRw }()
					npv := xaFsHlVecPrepend(pins, pv2, 0, alLen(pv2), nil)
					return xaFsHlLoops(
						alTail(hdrs),
						hm,
						predsM,
						rn,
						rpo,
						blocks,
						blkidx,
						valtbl,
						alPut(bm1, pre, npv),
						entryIns,
						nid,
						isX64,
						true,
					)
				}
			}
		}
	}
}

// Compute nearest common dominator of block ids `a` and `b` using immediate-dominator map `idom` and RPO numbering `rn`.
// local
func xaFsHlLca(a any, b any, idom any, rn any) any {
	if (a == b) {
		return a
	} else if (alGet(rn, a) > alGet(rn, b)) {
		pa := alGet(idom, a)
		if ((pa == nil) || (pa == a)) {
			return 0
		} else {
			return xaFsHlLca(pa, b, idom, rn)
		}
	} else {
		pb := alGet(idom, b)
		if ((pb == nil) || (pb == b)) {
			return 0
		} else {
			return xaFsHlLca(a, pb, idom, rn)
		}
	}
}

// Collect per-constant `(lca-blk . use-count)` across reachable blocks `b..nb-1` for both `l.add (imm-i k) 0` and big `imm-i k`.
// local
func xaFsHlScanConstBlks(bm any, b any, nb any, isX64 any, idom any, rn any, lcaM any, cntM any, ks any) any {
	if (b >= nb) {
		return []any{lcaM, cntM, ks}
	} else if (!(alHas(rn, b))) {
		return xaFsHlScanConstBlks(bm, alWrap((b + 1)), nb, isX64, idom, rn, lcaM, cntM, ks)
	} else {
		iv := alGet(bm, b)
		cm := alHead(xaFsHlCountInsts(iv, 0, alLen(iv), isX64, map[any]any{}, nil))
		pm := xaFsHlPreDefs(iv, 0, alLen(iv), map[any]any{})
		r := xaFsHlUpdBlks(xaAppendFast(mapKeys(cm), mapKeys(pm)), b, idom, rn, lcaM, cntM, ks)
		return xaFsHlScanConstBlks(bm, alWrap((b + 1)), nb, isX64, idom, rn, nth(0, r), nth(1, r), nth(2, r))
	}
}

// Update `(lca-m cnt-m ks)` with every constant in `ck` seen in block `b`.
// local
func xaFsHlUpdBlks(ck any, b any, idom any, rn any, lcaM any, cntM any, ks any) any {
	if (ck == nil) {
		return []any{lcaM, cntM, ks}
	} else {
		k := alHead(ck)
		if alHas(lcaM, k) {
			return xaFsHlUpdBlks(
				alTail(ck),
				b,
				idom,
				rn,
				alPut(lcaM, k, xaFsHlLca(alGet(lcaM, k), b, idom, rn)),
				alPut(cntM, k, alWrap((alGet(cntM, k) + 1))),
				ks,
			)
		} else {
			return xaFsHlUpdBlks(alTail(ck), b, idom, rn, alPut(lcaM, k, b), alPut(cntM, k, 1), alCons(k, ks))
		}
	}
}

// Filter constants appearing in `>= 2` blocks whose LCA is `lca` (never promoting across calls).
// local
func xaFsHlPickMulti(ks any, lcaM any, cntM any, valtbl any, id any, targetM any, km any, pinsM any) any {
	if (ks == nil) {
		return []any{km, pinsM}
	} else {
		k := alHead(ks)
		if (alGet(cntM, k) < 2) {
			return xaFsHlPickMulti(alTail(ks), lcaM, cntM, valtbl, id, targetM, km, pinsM)
		} else {
			lca := alGet(lcaM, k)
			fr := xaAirOptFreshVar("_fslca_", id, valtbl)
			vn := alHead(fr)
			mi := xaAirMkInst(
				[]any{[]any{vn, "i64"}},
				"l.add",
				[]any{[]any{alSym("imm-i"), k}, []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			)
			prev := func() any { if alHas(pinsM, lca) { return alGet(pinsM, lca) }; return nil }()
			return xaFsHlPickMulti(
				alTail(ks),
				lcaM,
				cntM,
				valtbl,
				alTail(fr),
				alPut(targetM, k, lca),
				alPut(km, k, vn),
				alPut(pinsM, lca, alCons(mi, prev)),
			)
		}
	}
}

// Replace `(= (old i64) (l.add (imm-i k) (imm-i 0)))` for `k` in `km` by recording `old -> (var new)` in `subst`, dropping old def.
// local
func xaFsHlDropDups(iv any, i any, n any, km any, acc any, subst any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), subst)
	} else {
		ins := alVecRef(iv, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		k := func() any {
			if (alEqual(op, "l.add") &&
				pairp(dsts) &&
				alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 0}) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("imm-i"))) {
				return xaAirVOpArg1(nth(0, args))
			} else {
				return nil
			}
		}()
		if ((!(k == nil)) && alHas(km, k)) {
			return xaFsHlDropDups(
				iv,
				alWrap((i + 1)),
				n,
				km,
				acc,
				alPut(subst, nth(0, alHead(dsts)), []any{alSym("var"), alGet(km, k)}),
			)
		} else {
			return xaFsHlDropDups(iv, alWrap((i + 1)), n, km, alCons(ins, acc), subst)
		}
	}
}

// Apply LCA constant deduplication across all blocks `b..nb-1` (only for call-free functions).
// local
func xaFsHlDedupLcaPass1(bm any, b any, nb any, isX64 any, km any, pinsM any, subst any) any {
	if (b >= nb) {
		return alCons(bm, subst)
	} else {
		iv0 := alGet(bm, b)
		dr := xaFsHlDropDups(iv0, 0, alLen(iv0), km, nil, subst)
		iv1 := alHead(dr)
		rw := xaFsHlRwInsts(iv1, 0, alLen(iv1), isX64, km, nil, nil)
		iv2 := func() any { if (rw == nil) { return iv1 }; return rw }()
		iv3 := func() any { if alHas(pinsM, b) { return xaFsHlVecPrepend(alGet(pinsM, b), iv2, 0, alLen(iv2), nil) }; return iv2 }()
		return xaFsHlDedupLcaPass1(alPut(bm, b, iv3), alWrap((b + 1)), nb, isX64, km, pinsM, alTail(dr))
	}
}

// Substitute dropped duplicate `l.add (imm-i k) 0` variable names across every instruction and terminator of `blocks`.
// local
func xaFsHlSubstBlks(blks any, subst any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(blks)
		iv := xaAirBlkInsts(blk)
		niv := xaAirOptSubstInstsIfChanged(iv, 0, alLen(iv), subst)
		ntm := func() any { if (xaAirBlkTerm(blk) == nil) { return nil }; return xaAirOptSubstTerm(xaAirBlkTerm(blk), subst) }()
		nblk := xaAirMkBlk(
			xaAirBlkId(blk),
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			niv,
			ntm,
			xaAirBlkAttrs(blk),
		)
		return xaFsHlSubstBlks(alTail(blks), subst, alCons(nblk, acc))
	}
}

// True when every block `b..nb-1` is free of calls/barriers (`xa-air-opt-lh-loop-safe-p`).
// local
func xaFsHlAllSafeP(bm any, b any, nb any) any {
	if (b >= nb) {
		return true
	} else if (!(alTruthy(xaAirOptLhLoopSafeP([]any{b}, bm)))) {
		return nil
	} else {
		return xaFsHlAllSafeP(bm, alWrap((b + 1)), nb)
	}
}

// Hoist non-imm32 `i64` constants out of call-free natural loops and share cross-block duplicates at their dominator LCA.
// local
func xaFsHoistImm64Fn(fn any, isX64 any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	blkidx := xaAirFnBlkidx(fn)
	if ((nb <= 1) ||
		(blkidx == nil) ||
		(!(alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, nb, blkidx)))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0, nb, nil), blocks))) {
		return fn
	} else {
		valtbl := xaAirFnValtbl(fn)
		pri := xaAirOptBlksPri(blocks, blkidx)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		hm := xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, map[any]any{})
		if (alLen(hm) == 0) {
			return fn
		} else {
			rn := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			bm0 := xaAirOptLicmBmInit(blocks, 0, nb, map[any]any{})
			hdrs := xaAirOptLicmHeaders(rpo, hm, nil)
			res := xaFsHlLoops(hdrs, hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm0, nil, 0, isX64, nil)
			bm1 := nth(0, res)
			doLca := alAnd((nth(1, res) == nil), func() any { return xaFsHlAllSafeP(bm1, 0, nb) })
			sc := func() any { if alTruthy(doLca) { return xaFsHlScanConstBlks(bm1, 0, nb, isX64, idom, rn, map[any]any{}, map[any]any{}, nil) }; return nil }()
			pm := func() any {
				if (sc == nil) {
					return nil
				} else {
					return xaFsHlPickMulti(
						nth(2, sc),
						nth(0, sc),
						nth(1, sc),
						valtbl,
						0,
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
				}
			}()
			hasLca := ((!(pm == nil)) && (alLen(nth(0, pm)) > 0))
			lp := func() any { if alTruthy(hasLca) { return xaFsHlDedupLcaPass1(bm1, 0, nb, isX64, nth(0, pm), nth(1, pm), map[any]any{}) }; return nil }()
			bm2 := func() any { if alTruthy(hasLca) { return alHead(lp) }; return bm1 }()
			subst := func() any { if alTruthy(hasLca) { return alTail(lp) }; return nil }()
			chg := alOr(nth(3, res), func() any { return hasLca })
			if (!alTruthy(chg)) {
				return fn
			} else {
				blks0 := xaAirOptLicmBlksFromBm(blocks, 0, nb, bm2, nil)
				blks1 := func() any { if (alTruthy(hasLca) && (alLen(subst) > 0)) { return xaFsHlSubstBlks(blks0, subst, nil) }; return blks0 }()
				blks2 := func() any { if (nth(1, res) == nil) { return blks1 }; return xaAirOptLicmEntryPre(blks1, nth(1, res), blkidx, valtbl) }()
				return xaAirOptRebuildFn(fn, xaAirListToVec(blks2))
			}
		}
	}
}

// Attach `"loop-opt"` and `"no-loop-vec"` to each freestanding `-O2` AIR-L function so full scalar AIR-L `-O2` runs.
// local
func xaFsTagO2Fns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		as0 := xaAirFnAttrs(fn)
		as1 := func() any { if alTruthy(xaAirVHasAttrP(as0, "loop-opt")) { return as0 }; return alCons("loop-opt", as0) }()
		as2 := func() any { if alTruthy(xaAirVHasAttrP(as1, "no-loop-vec")) { return as1 }; return alCons("no-loop-vec", as1) }()
		nfn := xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			xaAirFnBlocks(fn),
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			as2,
		)
		return xaFsTagO2Fns(alTail(fns), alCons(nfn, acc))
	}
}

// Apply `xa-fs-hoist-imm64-fn` to every function in a freestanding `-O2` AIR-L module.
// local
func xaFsHoistImm64Fns(fns any, isX64 any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaFsHoistImm64Fns(alTail(fns), isX64, alCons(xaFsHoistImm64Fn(alHead(fns), isX64), acc))
	}
}

// Run freestanding AIR-L optimization (`-O2` attaches `loop-opt` + `no-loop-vec` and hoists non-imm32 loop constants).
// local
func xaFsOptLmod(m0 any, o2P any, isX64 any) any {
	m1 := func() any {
		if alTruthy(o2P) {
			return xaAirMkMod(
				xaAirModName(m0),
				xaAirModData(m0),
				xaFsTagO2Fns(xaAirModFuncs(m0), nil),
				xaAirModAttrs(m0),
			)
		} else {
			return m0
		}
	}()
	opt := xaAirOptLMod(m1)
	lmod0 := func() any { if alTruthy(xaAirErrP(opt)) { return func() any { panic(alCat("freestanding AIR-L opt failed: ", alStr(alTail(opt)))) }() }; return alTail(opt) }()
	if alTruthy(o2P) {
		return xaAirMkMod(
			xaAirModName(lmod0),
			xaAirModData(lmod0),
			xaFsHoistImm64Fns(xaAirModFuncs(lmod0), isX64, nil),
			xaAirModAttrs(lmod0),
		)
	} else {
		return lmod0
	}
}

// Main freestanding compiler CLI entrypoint (`x86-64-none`, `aarch64-none`); returns `0` on success.
// !caps: (!io !fs !try)
func xaFsCompileCli(av any) any {
	opts := xaFsParseCli(av, map[any]any{})
	cfg := xaFsValidateOpts(opts)
	isa := alVecRef(cfg, 1)
	isX64 := alVecRef(cfg, 2)
	fpath := alVecRef(cfg, 3)
	symPfx := alVecRef(cfg, 11)
	trapMode := alVecRef(cfg, 13)
	trapSym := alVecRef(cfg, 14)
	o2P := alVecRef(cfg, 15)
	allowPriv := alVecRef(cfg, 16)
	allowFp := alVecRef(cfg, 17)
	qdefs := alVecRef(cfg, 18)
	rawForms := xaStdParseLisp(readFile(fpath))
	forms := func() any { if (qdefs == nil) { return rawForms }; return xaFsExtractQdefs(rawForms, qdefs) }()
	meta := xaFsScanSrcMeta(forms, symPfx, allowFp, nil, nil)
	structs := alHead(meta)
	leaves := alTail(meta)
	_nonempty := func() any { if pairp(leaves) { return true }; return func() any { panic("freestanding: module contains zero leaf definitions") }() }()
	_sval := xaFsValidateLeafSyms(leaves, trapMode, trapSym, map[any]any{})
	routines := xaAirRtSExpandMod(forms)
	m0 := xaAirRtLowerMod("freestanding", routines, isa)
	lmod := xaFsOptLmod(m0, o2P, isX64)
	vr := xaAirVerifyModOpts(lmod, true)
	_vchk := func() any { if alTruthy(alHead(vr)) { return true }; return func() any { panic(alCat("freestanding AIR verify failed: ", xaAirDrvJoinErrs(nth(1, vr), ""))) }() }()
	privM := xaFsAuditLmod(lmod, isa, xaFsBuildLeafSet(leaves, map[any]any{}), allowPriv, allowFp)
	be := xaFsCompileBackend(lmod, leaves, privM, cfg)
	outs := xaFsBuildOutputs(
		cfg,
		structs,
		leaves,
		xaAirModFuncs(lmod),
		nth(0, be),
		nth(1, be),
		nth(2, be),
		nth(3, be),
	)
	staged := xaFsStageFiles(outs, alSub(xaXifSha256Hex(sysRandomBytes(16)), 0, 16), 0, nil)
	_pub := xaFsPublishStaged(staged)
	return 0
}

