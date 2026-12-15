// [Alien pure view (go) | 66 fns, 0 structs | 38 effectful]
// effects: sys-exec=23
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alValues(xs ...any) []any { return xs }

// Options vec (16 slots):
// 0:manifest 1:out-elf 2:compiler 3:cache-dir 4:workers 5:bss-size 6:json 7:self-test 8:target 9:tc-mode 10:verify-ir
// 11:fp-contract ("", "off" or "fast") 12:o2 (bool) 13:acr-mode ("", "acr" or "acr-coop")
// 14:a64-lse ("", "on" or "off") 15:a64-dotprod ("", "on" or "off")
// Encode raw string bytes as lowercase hex for collision-free embedding in build-mode cache keys.
// local
func xalHexEncodeLoop(s string, i int64, n int64, acc XalStrlist) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		b := alAt(s, i)
		return xalHexEncodeLoop(
			s,
			alWrap((i + 1)),
			n,
			alCons(xaljHexNibble((b & 15)), alCons(xaljHexNibble((alShr(b, 4) & 15)), acc)),
		)
	}
}

// True when `s` contains any ASCII control byte (< 32 or DEL) unsafe in `--debug-prefix-map`.
// local
func xalDbgCtrlP(s string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if ((alAt(s, i) < 32) || (alAt(s, i) == 127)) {
		return true
	} else {
		return xalDbgCtrlP(s, alWrap((i + 1)), n)
	}
}

// Replace or set the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
// local
func xalTcSetPrefix(cur string, pfx string) string {
	p := stringFind(cur, "+", 0)
	if (p < 0) {
		return pfx
	} else {
		return alCat(pfx, alSub(cur, p, alLen(cur)))
	}
}

// Return the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
// local
func xalTcGetPrefix(cur string) string {
	p := stringFind(cur, "+", 0)
	if (p < 0) {
		return cur
	} else {
		return alSub(cur, 0, p)
	}
}

// Construct the default CLI options vector expected by xal-parse-cli (slot 4 = 0 selects auto-scaled workers).
// local
func xalDefaultCliOpts() []any {
	return []any{"", "", "", "", 0, 180224, nil, nil, "x86_64-linux", "", nil, "", nil, "", "", ""}
}

// Parse alien-link CLI flags, validating target, worker count (0..64), BSS size, optimization, ACR, debug, and typecheck mode.
func xalParseCli(args XalStrlist, opts []any) any {
	if (alLen(opts) < 11) {
		return alValues(nil, "Internal error: xal-parse-cli requires an 11-slot options vector")
	} else if (args == nil) {
		tcm := alAt(opts, 9)
		tgt := alAt(opts, 8)
		if ((stringFind(tcm, "+dmap:", 0) >= 0) && (stringFind(tcm, "+dbg", 0) < 0)) {
			return alValues(nil, "CLI error: --debug-prefix-map requires -g")
		} else if ((!(alEqual(alVecGetOr(opts, 13, ""), ""))) &&
			(!(alEqual(tgt, "x86_64-linux") || alEqual(tgt, "aarch64-linux")))) {
			return alValues(nil, alCat("CLI error: --acr / --acr-coop is not supported on --target ", tgt, " in alien-link"))
		} else {
			return alValues(opts, nil)
		}
	} else {
		flag := alHead(args)
		rem := alTail(args)
		if (alEqual(flag, "--help") || alEqual(flag, "-h")) {
			return alValues(alSym("help"), nil)
		} else if alEqual(flag, "--self-test") {
			return xalParseCli(rem, alPut(opts, 7, true))
		} else if alEqual(flag, "--json") {
			return xalParseCli(rem, alPut(opts, 6, true))
		} else if alEqual(flag, "--verify-ir") {
			return xalParseCli(rem, alPut(opts, 10, true))
		} else if (alEqual(flag, "-O2") || alEqual(flag, "--O2")) {
			if (alLen(opts) < 14) {
				return alValues(nil, "Internal error: -O2 requires a 14-slot options vector")
			} else if alEqual(alAt(opts, 13), "acr-coop") {
				return alValues(nil, "CLI error: --acr-coop cannot be combined with -O2")
			} else {
				return xalParseCli(rem, alPut(opts, 12, true))
			}
		} else if alEqual(flag, "--acr") {
			if (alLen(opts) < 14) {
				return alValues(nil, "Internal error: --acr requires a 14-slot options vector")
			} else if alEqual(alAt(opts, 13), "acr-coop") {
				return alValues(nil, "CLI error: --acr cannot be combined with --acr-coop")
			} else {
				return xalParseCli(rem, alPut(opts, 13, "acr"))
			}
		} else if alEqual(flag, "--acr-coop") {
			if (alLen(opts) < 14) {
				return alValues(nil, "Internal error: --acr-coop requires a 14-slot options vector")
			} else if alEqual(alAt(opts, 13), "acr") {
				return alValues(nil, "CLI error: --acr-coop cannot be combined with --acr")
			} else if alTruthy(alAt(opts, 12)) {
				return alValues(nil, "CLI error: --acr-coop cannot be combined with -O2")
			} else {
				return xalParseCli(rem, alPut(opts, 13, "acr-coop"))
			}
		} else if (alEqual(flag, "--fp-contract=fast") || alEqual(flag, "--fp-contract=off")) {
			if (alLen(opts) < 12) {
				return alValues(nil, "Internal error: --fp-contract requires a 12-slot options vector")
			} else {
				return xalParseCli(rem, alPut(opts, 11, alSub(flag, 14, alLen(flag))))
			}
		} else if (alEqual(flag, "--a64-lse") || alEqual(flag, "--no-a64-lse")) {
			if (alLen(opts) < 15) {
				return alValues(nil, "Internal error: --a64-lse requires a 15-slot options vector")
			} else {
				return xalParseCli(
					rem,
					alPut(opts, 14, func() any { if alEqual(flag, "--a64-lse") { return "on" }; return "off" }()),
				)
			}
		} else if (alEqual(flag, "--a64-dotprod") || alEqual(flag, "--no-a64-dotprod")) {
			if (alLen(opts) < 16) {
				return alValues(nil, "Internal error: --a64-dotprod requires a 16-slot options vector")
			} else {
				return xalParseCli(
					rem,
					alPut(opts, 15, func() any { if alEqual(flag, "--a64-dotprod") { return "on" }; return "off" }()),
				)
			}
		} else if alEqual(flag, "--strict-types") {
			if alEqual(xalTcGetPrefix(alAt(opts, 9)), "notc") {
				return alValues(nil, "CLI error: --strict-types cannot be combined with --no-typecheck")
			} else {
				return xalParseCli(rem, alPut(opts, 9, xalTcSetPrefix(alAt(opts, 9), "strict")))
			}
		} else if alEqual(flag, "--no-typecheck") {
			if alEqual(xalTcGetPrefix(alAt(opts, 9)), "strict") {
				return alValues(nil, "CLI error: --strict-types cannot be combined with --no-typecheck")
			} else {
				return xalParseCli(rem, alPut(opts, 9, xalTcSetPrefix(alAt(opts, 9), "notc")))
			}
		} else if (alEqual(flag, "-g") || alEqual(flag, "--debug-info")) {
			cur := alAt(opts, 9)
			return xalParseCli(
				rem,
				alPut(opts, 9, func() any { if (stringFind(cur, "+dbg", 0) >= 0) { return cur }; return alCat(cur, "+dbg") }()),
			)
		} else if alEqual(flag, "--debug-prefix-map") {
			if (rem == nil) {
				return alValues(nil, "Missing value for --debug-prefix-map")
			} else {
				v := alHead(rem)
				if (stringFind(v, "=", 0) <= 0) {
					return alValues(nil, alCat("Invalid --debug-prefix-map (expected OLD=NEW with non-empty OLD): ", v))
				} else if alTruthy(xalDbgCtrlP(v, 0, alLen(v))) {
					return alValues(nil, "Invalid --debug-prefix-map (control characters are not allowed)")
				} else {
					return xalParseCli(
						alTail(rem),
						alPut(opts, 9, alCat(alAt(opts, 9), "+dmap:", xalHexEncodeLoop(v, 0, alLen(v), nil))),
					)
				}
			}
		} else if alEqual(flag, "--manifest") {
			if (rem == nil) {
				return alValues(nil, "Missing value for --manifest")
			} else {
				return xalParseCli(alTail(rem), alPut(opts, 0, alHead(rem)))
			}
		} else if (alEqual(flag, "--out-elf") || alEqual(flag, "--out")) {
			if (rem == nil) {
				return alValues(nil, alCat("Missing value for ", flag))
			} else {
				return xalParseCli(alTail(rem), alPut(opts, 1, alHead(rem)))
			}
		} else if alEqual(flag, "--compiler") {
			if (rem == nil) {
				return alValues(nil, "Missing value for --compiler")
			} else {
				return xalParseCli(alTail(rem), alPut(opts, 2, alHead(rem)))
			}
		} else if alEqual(flag, "--cache-dir") {
			if (rem == nil) {
				return alValues(nil, "Missing value for --cache-dir")
			} else {
				return xalParseCli(alTail(rem), alPut(opts, 3, alHead(rem)))
			}
		} else if alEqual(flag, "--target") {
			if (rem == nil) {
				return alValues(nil, "Missing value for --target")
			} else {
				ntgt := xalNormTarget(alHead(rem))
				if alTruthy(ntgt) {
					return xalParseCli(alTail(rem), alPut(opts, 8, ntgt))
				} else {
					return alValues(nil, alCat("Invalid --target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): ", alHead(rem)))
				}
			}
		} else if alEqual(flag, "--workers") {
			if (rem == nil) {
				return alValues(nil, "Missing value for --workers")
			} else {
				w, ok := xalParseUintSlice(alHead(rem), 0, alLen(alHead(rem)))
				if (alTruthy(ok) && (w >= 0) && (w <= 64)) {
					return xalParseCli(alTail(rem), alPut(opts, 4, w))
				} else {
					return alValues(nil, alCat("Invalid --workers (must be 0..64): ", alHead(rem)))
				}
			}
		} else if alEqual(flag, "--bss-size") {
			if (rem == nil) {
				return alValues(nil, "Missing value for --bss-size")
			} else {
				b, ok := xalParseUintSlice(alHead(rem), 0, alLen(alHead(rem)))
				if (alTruthy(ok) && (b >= 0) && (b <= 268435456)) {
					return xalParseCli(alTail(rem), alPut(opts, 5, b))
				} else {
					return alValues(nil, alCat("Invalid --bss-size (must be 0..268435456): ", alHead(rem)))
				}
			}
		} else {
			return alValues(nil, alCat("Unknown argument: ", flag))
		}
	}
}

// Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte for JSON escaping.
func xaljHexNibble(v int64) string {
	if (v < 10) {
		return bytesByte(alWrap((48 + v)))
	} else {
		return bytesByte(alWrap((87 + v)))
	}
}

// Escape a special or invalid byte into its JSON string escape sequence.
func xaljJsonEscChar(cc int64) string {
	if (cc == 92) {
		return "\\\\"
	} else if (cc == 34) {
		return "\\\""
	} else if (cc == 10) {
		return "\\n"
	} else if (cc == 13) {
		return "\\r"
	} else if (cc == 9) {
		return "\\t"
	} else {
		return alCat("\\u00", xaljHexNibble((alShr(cc, 4) & 15)), xaljHexNibble((cc & 15)))
	}
}

// Check whether byte i is in bounds and within the UTF-8 continuation range [lo, hi].
func xaljContAtP(s string, i int64, n int64, lo int64, hi int64) bool {
	return ((i < n) && (alAt(s, i) >= lo) && (alAt(s, i) <= hi))
}

// Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
// byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
// surrogate, > U+10FFFF, truncated, lone continuation).
func xaljUtf8Len(s string, i int64, n int64) int64 {
	c := alAt(s, i)
	if ((c >= 194) && (c <= 223)) {
		if alTruthy(xaljContAtP(s, alWrap((i + 1)), n, 128, 191)) {
			return 2
		} else {
			return 0
		}
	} else if (c == 224) {
		if (alTruthy(xaljContAtP(s, alWrap((i + 1)), n, 160, 191)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if (c == 237) {
		if (alTruthy(xaljContAtP(s, alWrap((i + 1)), n, 128, 159)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if ((c >= 225) && (c <= 239)) {
		if (alTruthy(xaljContAtP(s, alWrap((i + 1)), n, 128, 191)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if (c == 240) {
		if (alTruthy(xaljContAtP(s, alWrap((i + 1)), n, 144, 191)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else if (c == 244) {
		if (alTruthy(xaljContAtP(s, alWrap((i + 1)), n, 128, 143)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else if ((c >= 241) && (c <= 243)) {
		if (alTruthy(xaljContAtP(s, alWrap((i + 1)), n, 128, 191)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xaljContAtP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Valid UTF-8 passes through unchanged; every byte of an invalid sequence
// becomes \u00XX; quote, backslash and controls are escaped.
func xaljJsonEscLoop(s string, i int64, n int64, seg int64, acc XalStrlist) string {
	if (i >= n) {
		acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		cc := alAt(s, i)
		if (cc < 128) {
			if ((cc == 34) || (cc == 92) || (cc < 32)) {
				acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
				return xaljJsonEscLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(xaljJsonEscChar(cc), acc2))
			} else {
				return xaljJsonEscLoop(s, alWrap((i + 1)), n, seg, acc)
			}
		} else {
			ul := xaljUtf8Len(s, i, n)
			if (ul > 0) {
				return xaljJsonEscLoop(s, alWrap((i + ul)), n, seg, acc)
			} else {
				acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
				return xaljJsonEscLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(xaljJsonEscChar(cc), acc2))
			}
		}
	}
}

// Wrapper delegating JSON string escaping to the UTF-8-aware xalj-json-esc-loop.
func xalJsonEscLoop(s string, i int64, n int64, acc XalStrlist) string {
	return xaljJsonEscLoop(s, i, n, i, acc)
}

// Format a string as a double-quoted JSON string literal.
func xalJsonStr(s string) string {
	return bytesConcat([]any{"\"", xalJsonEscLoop(s, 0, alLen(s), nil), "\""})
}

// Format a Lisp boolean as JSON 'true' or 'false'.
func xalJsonBool(b bool) string {
	if alTruthy(b) {
		return "true"
	} else {
		return "false"
	}
}

// True when `tgt` uses the archive/object-cache build summary schema (Darwin, iOS, iOS-Sim, Win64).
// local
func xalExtSummaryTargetP(tgt string) bool {
	return (alEqual(tgt, "aarch64-apple-darwin") ||
		alEqual(tgt, "aarch64-apple-ios") ||
		alEqual(tgt, "aarch64-apple-ios-sim") ||
		alEqual(tgt, "x86_64-pc-windows-msvc"))
}

// Print pretty-printed JSON build statistics (object/archive for Apple/Win64, whole-program -g ELF, or XAO ELF for Linux).
// !caps: !io
func xalPrintBuildJson(st []any) any {
	tgt := alVecGetOr(st, 25, "")
	if alEqual(tgt, "linux-dbg-elf") {
		return print(
			bytesConcat(
				[]any{
					"{\n",
					"  \"target\": ",
					xalJsonStr(alVecGetOr(st, 26, "")),
					",\n",
					"  \"cache_mode\": \"whole_program_dbg_elf\",\n",
					"  \"out_elf\": ",
					xalJsonStr(alAt(st, 0)),
					",\n",
					"  \"manifest\": ",
					xalJsonStr(alAt(st, 1)),
					",\n",
					"  \"compiler\": ",
					xalJsonStr(alAt(st, 2)),
					",\n",
					"  \"cache_dir\": ",
					xalJsonStr(alAt(st, 3)),
					",\n",
					"  \"total_modules\": ",
					alStr(alAt(st, 4)),
					",\n",
					"  \"elf_hit\": ",
					xalJsonBool(alAt(st, 11)),
					",\n",
					"  \"hits\": ",
					alStr(alAt(st, 7)),
					",\n",
					"  \"misses\": ",
					alStr(alAt(st, 8)),
					",\n",
					"  \"scan_ms\": ",
					xalFmtMs10(alAt(st, 13)),
					",\n",
					"  \"compile_ms\": ",
					xalFmtMs10(alAt(st, 14)),
					",\n",
					"  \"link_ms\": ",
					xalFmtMs10(alAt(st, 16)),
					",\n",
					"  \"total_ms\": ",
					xalFmtMs10(alAt(st, 17)),
					",\n",
					"  \"elf_bytes\": ",
					alStr(alAt(st, 18)),
					"\n",
					"}",
				},
			),
		)
	} else if alTruthy(xalExtSummaryTargetP(tgt)) {
		return print(
			bytesConcat(
				[]any{
					"{\n",
					"  \"target\": ",
					xalJsonStr(tgt),
					",\n",
					"  \"out_path\": ",
					xalJsonStr(alAt(st, 0)),
					",\n",
					"  \"manifest\": ",
					xalJsonStr(alAt(st, 1)),
					",\n",
					"  \"compiler\": ",
					xalJsonStr(alAt(st, 2)),
					",\n",
					"  \"cache_dir\": ",
					xalJsonStr(alAt(st, 3)),
					",\n",
					"  \"total_modules\": ",
					alStr(alAt(st, 4)),
					",\n",
					"  \"mod_parse_hits\": ",
					alStr(alAt(st, 7)),
					",\n",
					"  \"mod_parse_misses\": ",
					alStr(alAt(st, 8)),
					",\n",
					"  \"obj_hit\": ",
					xalJsonBool(alAt(st, 11)),
					",\n",
					"  \"scan_ms\": ",
					xalFmtMs10(alAt(st, 13)),
					",\n",
					"  \"compile_ms\": ",
					xalFmtMs10(alAt(st, 14)),
					",\n",
					"  \"link_ms\": ",
					xalFmtMs10(alAt(st, 16)),
					",\n",
					"  \"total_ms\": ",
					xalFmtMs10(alAt(st, 17)),
					",\n",
					"  \"out_bytes\": ",
					alStr(alAt(st, 18)),
					",\n",
					"  \"obj_bytes\": ",
					alStr(alAt(st, 19)),
					",\n",
					"  \"link_plan\": ",
					xalJsonStr(alVecGetOr(st, 26, "")),
					"\n",
					"}",
				},
			),
		)
	} else {
		return print(
			bytesConcat(
				[]any{
					"{\n",
					"  \"out_elf\": ",
					xalJsonStr(alAt(st, 0)),
					",\n",
					"  \"manifest\": ",
					xalJsonStr(alAt(st, 1)),
					",\n",
					"  \"compiler\": ",
					xalJsonStr(alAt(st, 2)),
					",\n",
					"  \"cache_dir\": ",
					xalJsonStr(alAt(st, 3)),
					",\n",
					"  \"total_objects\": ",
					alStr(alAt(st, 4)),
					",\n",
					"  \"user_objects\": ",
					alStr(alAt(st, 5)),
					",\n",
					"  \"include_stdlib\": ",
					xalJsonBool(alAt(st, 6)),
					",\n",
					"  \"hits\": ",
					alStr(alAt(st, 7)),
					",\n",
					"  \"misses\": ",
					alStr(alAt(st, 8)),
					",\n",
					"  \"user_hits\": ",
					alStr(alAt(st, 9)),
					",\n",
					"  \"user_misses\": ",
					alStr(alAt(st, 10)),
					",\n",
					"  \"rt_hit\": ",
					xalJsonBool(alAt(st, 11)),
					",\n",
					"  \"stdlib_hit\": ",
					xalJsonBool(alAt(st, 12)),
					",\n",
					"  \"scan_ms\": ",
					xalFmtMs10(alAt(st, 13)),
					",\n",
					"  \"compile_ms\": ",
					xalFmtMs10(alAt(st, 14)),
					",\n",
					"  \"load_ms\": ",
					xalFmtMs10(alAt(st, 15)),
					",\n",
					"  \"link_ms\": ",
					xalFmtMs10(alAt(st, 16)),
					",\n",
					"  \"total_ms\": ",
					xalFmtMs10(alAt(st, 17)),
					",\n",
					"  \"elf_bytes\": ",
					alStr(alAt(st, 18)),
					",\n",
					"  \"code_bytes\": ",
					alStr(alAt(st, 19)),
					",\n",
					"  \"data_bytes\": ",
					alStr(alAt(st, 20)),
					",\n",
					"  \"symbols\": ",
					alStr(alAt(st, 21)),
					",\n",
					"  \"exports\": ",
					alStr(alAt(st, 22)),
					",\n",
					"  \"rel32\": ",
					alStr(alAt(st, 23)),
					",\n",
					"  \"rel64\": ",
					alStr(alAt(st, 24)),
					"\n",
					"}",
				},
			),
		)
	}
}

// Print a concise single-line human-readable build summary with size, cache hits, and stage timings.
// !caps: !io
func xalPrintBuildText(st []any) any {
	tgt := alVecGetOr(st, 25, "")
	if alEqual(tgt, "linux-dbg-elf") {
		return print(
			bytesConcat(
				[]any{
					"Built ",
					alAt(st, 0),
					" (",
					alStr(alAt(st, 18)),
					" B, ",
					alStr(alAt(st, 4)),
					" modules, whole-program -g ELF cache ",
					func() any { if alTruthy(alAt(st, 11)) { return "hit" }; return "miss" }(),
					") in ",
					xalFmtMs10(alAt(st, 17)),
					" ms (scan=",
					xalFmtMs10(alAt(st, 13)),
					", compile=",
					xalFmtMs10(alAt(st, 14)),
					", link=",
					xalFmtMs10(alAt(st, 16)),
					")",
				},
			),
		)
	} else if alTruthy(xalExtSummaryTargetP(tgt)) {
		return print(
			bytesConcat(
				[]any{
					"Built ",
					alAt(st, 0),
					" (",
					alStr(alAt(st, 18)),
					" B, ",
					alStr(alAt(st, 4)),
					" modules, parse cache ",
					alStr(alAt(st, 7)),
					"/",
					alStr(alAt(st, 4)),
					" hits, obj=",
					func() any { if alTruthy(alAt(st, 11)) { return "hit" }; return "miss" }(),
					") in ",
					xalFmtMs10(alAt(st, 17)),
					" ms (scan=",
					xalFmtMs10(alAt(st, 13)),
					", compile=",
					xalFmtMs10(alAt(st, 14)),
					", link=",
					xalFmtMs10(alAt(st, 16)),
					")",
				},
			),
		)
	} else {
		return print(
			bytesConcat(
				[]any{
					"Built ",
					alAt(st, 0),
					" (",
					alStr(alAt(st, 18)),
					" B, ",
					alStr(alAt(st, 5)),
					" engines, cache ",
					alStr(alAt(st, 7)),
					"/",
					alStr(alAt(st, 4)),
					" hits) in ",
					xalFmtMs10(alAt(st, 17)),
					" ms (scan=",
					xalFmtMs10(alAt(st, 13)),
					", compile=",
					xalFmtMs10(alAt(st, 14)),
					", load=",
					xalFmtMs10(alAt(st, 15)),
					", link=",
					xalFmtMs10(alAt(st, 16)),
					")",
				},
			),
		)
	}
}

// Self-test verifying XAO1 symbol escaping/unescaping (including empty \e and special bytes) across XAO7 round-trips.
func xalStNameEscape() any {
	txt := alCat("XAO1 o_esc_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e;\"|#:,é% 0\n", "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT a\\sb xclo:a\\sb @cdata+0 1\nEXPORT \\e xclo: @cdata+0 1\nEND\n")
	o1, e1 := xalParseXao1(txt)
	if alTruthy(e1) {
		return alCat("name-escape parse: ", e1)
	} else {
		defs := alAt(o1, 7)
		q1, d1 := xalDecodeXao2(xalEncodeXao2(o1))
		if alTruthy(d1) {
			return alCat("name-escape XAO7 round trip: ", d1)
		} else {
			s1 := xalSerializeXao1(q1)
			if (stringFind(s1, "TEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e", 0) < 0) {
				return "name-escape: serializer did not re-escape names"
			} else if (stringFind(s1, "EXPORT \\e xclo: ", 0) < 0) {
				return "name-escape: empty name not re-escaped"
			} else {
				o2, e2 := xalParseXao1(s1)
				if (alTruthy(e2) || (!(alEqual(alAt(o2, 7), defs)))) {
					return "name-escape: serialize/parse round trip differs"
				} else {
					_, e3 := xalParseXao1("XAO1 o_bad_\nTEXT_DEF xfn:a\\q 0\nEND\n")
					if (e3 == nil) {
						return "name-escape: malformed escape accepted"
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Cache identity self-tests: SHA-256 keys, key sensitivity, old-format caches ignored, stale temp reaping
// Check that a string is a 64-character lowercase hexadecimal SHA-256 digest.
func xalStHexOkP(h string) bool {
	return ((alLen(h) == 64) && alEqual(h, stringDowncase(h)))
}

// Self-test verifying SHA-256 content keys, manifest key sensitivity, length-prefixed multi-hashing, scanner-version sig invalidation, and bumped cache filenames.
func xalStCacheChecks1() any {
	srcA := "(def f () 1)"
	ha := xalHash16(srcA)
	fa := []any{[]any{0, "m/a.aln", 12, 7, ha}}
	fb := []any{[]any{0, "m/a.aln", 12, 7, xalHash16("(def f () 2)")}}
	k1 := xalManifestKey("ck", fa)
	k2 := xalManifestKey("ck", fb)
	k3 := xalManifestKey("ck2", fa)
	eh := xalSigEntryHash(ha)
	sumCur := xalScanSummary(srcA, 12, 7, ha)
	sumStale := []any{
		12,
		7,
		ha,
		alAt(sumCur, 3),
		alAt(sumCur, 4),
		alAt(sumCur, 5),
		alAt(sumCur, 6),
		alAt(sumCur, 7),
		alAt(sumCur, 8),
		alAt(sumCur, 9),
		alAt(sumCur, 10),
	}
	bStale := xalEncSigEntries(
		[]any{"m/a.aln"},
		alPut(map[any]any{}, "m/a.aln", sumStale),
		[]any{bytesU32(1), "XSG8"},
	)
	mStale := xalDecSigEntries(bStale, 8, alLen(bStale), 1, map[any]any{})
	bCur := xalEncSigEntries(
		[]any{"m/a.aln"},
		alPut(map[any]any{}, "m/a.aln", sumCur),
		[]any{bytesU32(1), "XSG8"},
	)
	mCur := xalDecSigEntries(bCur, 8, alLen(bCur), 1, map[any]any{})
	pStale := xalPrepSources([]any{"m/a.aln"}, fa, mStale, nil, nil, map[any]any{}, nil)
	pCur := xalPrepSources([]any{"m/a.aln"}, fa, mCur, nil, nil, map[any]any{}, nil)
	if (!(alEqual(xalHash16("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") &&
		alEqual(xalSha256Hex(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") &&
		alEqual(xalHash8("abc"), "ba7816bf"))) {
		return "cache self-test: unexpected SHA-256 hex encoding"
	} else if (!(alTruthy(xalValidPlanPathP("/cache/object.xao2", "/cache")) &&
		alTruthy(xalValidPlanPathP("/cache/.object", "/cache/")) &&
		alTruthy(xalValidPlanPathP("nested/object.xao2", ".")) &&
		(!(alTruthy(xalValidPlanPathP("/cache2/object.xao2", "/cache")))) &&
		(!(alTruthy(xalValidPlanPathP("/cache/nested/object.xao2", "/cache")))) &&
		(!(alTruthy(xalValidPlanPathP("/cache/..", "/cache/")))) &&
		(!(alTruthy(xalValidPlanPathP("/cache/", "/cache")))) &&
		(!(alTruthy(xalValidPlanPathP("/object.xao2", ".")))) &&
		(!(alTruthy(xalValidPlanPathP("nested//object.xao2", ".")))) &&
		(!(alTruthy(xalValidPlanPathP("nested/", ".")))) &&
		(!(alTruthy(xalValidPlanPathP(alCat("object", bytesByte(0)), ".")))))) {
		return "cache self-test: plan path validation mismatch"
	} else if (!alTruthy(xalStHexOkP(k1))) {
		return "cache self-test: manifest key is not a 256-bit hex digest"
	} else if alEqual(k1, k2) {
		return "cache self-test: manifest key unchanged after a one-byte source change"
	} else if alEqual(k1, k3) {
		return "cache self-test: manifest key ignores the compiler key"
	} else if alEqual(xalHash16("(def f () 1)"), xalHash16("(def f () 2)")) {
		return "cache self-test: source hash ignores a one-byte change"
	} else if alEqual(xalHash16Multi([]any{"ab", "c"}), xalHash16Multi([]any{"a", "bc"})) {
		return "cache self-test: multi-key encoding is ambiguous"
	} else if ((!alTruthy(xalStHexOkP(eh))) || alEqual(eh, ha)) {
		return "cache self-test: sig entry hash did not mix scanner version"
	} else if ((!(alLen(alAt(pStale, 2)) == 0)) || (!(xalListLen(alAt(pStale, 3)) == 1))) {
		return "cache self-test: stale pre-versioning XSG8 entry was not invalidated"
	} else if ((!(alLen(alAt(pCur, 2)) == 1)) || (!(alAt(pCur, 3) == nil))) {
		return "cache self-test: current-version XSG8 entry did not hit"
	} else if alEqual(xalPlanFileName(), "_plan_v1.bin") {
		return "cache self-test: plan cache format not bumped"
	} else if alEqual(xalSigFileName(), "_sigs_v5.bin") {
		return "cache self-test: sig cache format not bumped"
	} else {
		return nil
	}
}

// Self-test verifying private cache dir validation, stale .tmp_ reaping, legacy-format cleanup, and preservation of user files.
// !caps: (!fs !exec !try)
func xalStCacheDirChecks(td string) any {
	oldT := xalPathJoin(td, ".tmp_mall_123.aln")
	newT := xalPathJoin(td, ".tmp_mall_456.aln")
	keep := xalPathJoin(td, "keep_x.xao2")
	oldp := xalPathJoin(td, "_plan_v1.bin")
	olds := xalPathJoin(td, "_sigs_v5.bin")
	oldo := xalPathJoin(td, "mod_0123456789abcdef.xao2")
	newo := xalPathJoin(td, alCat("mod_", xalHash16("k"), ".xao2"))
	w6 := xaTry(
		func() any {
			return bytesWriteFile("x", oldo, 384)
		},
	)
	look := xalPathJoin(td, "notes_0123456789abcdef.xao2")
	look2 := xalPathJoin(td, "_sigs_v3.bin")
	orph := xalPathJoin(td, "xif_0123456789abcdef.xif.mac")
	wl := xaTry(
		func() any {
			return bytesWriteFile("user", look, 384)
		},
	)
	wl2 := xaTry(
		func() any {
			return bytesWriteFile("user", look2, 384)
		},
	)
	wm := xaTry(
		func() any {
			return bytesWriteFile("m", orph, 384)
		},
	)
	wm1 := xaTry(
		func() any {
			return bytesWriteFile("m", alCat(oldp, ".mac"), 384)
		},
	)
	wm2 := xaTry(
		func() any {
			return bytesWriteFile("m", alCat(olds, ".mac"), 384)
		},
	)
	wm3 := xaTry(
		func() any {
			return bytesWriteFile("m", alCat(oldo, ".mac"), 384)
		},
	)
	w7 := xaTry(
		func() any {
			return bytesWriteFile("x", newo, 384)
		},
	)
	mk := xalPathJoin(td, ".alien-cache-marker")
	w8 := xaTry(
		func() any {
			return bytesWriteFile("marker", mk, 384)
		},
	)
	w1 := xaTry(
		func() any {
			return bytesWriteFile("x", oldT, 384)
		},
	)
	w2 := xaTry(
		func() any {
			return bytesWriteFile("x", newT, 384)
		},
	)
	w3 := xaTry(
		func() any {
			return bytesWriteFile("x", keep, 384)
		},
	)
	w4 := xaTry(
		func() any {
			return bytesWriteFile("XPL1garbage-garbage-garbage-garbage", oldp, 384)
		},
	)
	w5 := xaTry(
		func() any {
			return bytesWriteFile("XSG6garbage", olds, 384)
		},
	)
	_t := sysExec([]any{"/usr/bin/touch", "-d", "3 hours ago", oldT, keep}, "")
	if (!(alEq(alAt(w1, 0), alSym("ok")) &&
		alEq(alAt(w2, 0), alSym("ok")) &&
		alEq(alAt(w3, 0), alSym("ok")) &&
		alEq(alAt(w4, 0), alSym("ok")) &&
		alEq(alAt(w5, 0), alSym("ok")) &&
		alEq(alAt(w6, 0), alSym("ok")) &&
		alEq(alAt(w7, 0), alSym("ok")) &&
		alEq(alAt(w8, 0), alSym("ok")) &&
		alEq(alAt(wl, 0), alSym("ok")) &&
		alEq(alAt(wl2, 0), alSym("ok")) &&
		alEq(alAt(wm, 0), alSym("ok")) &&
		alEq(alAt(wm1, 0), alSym("ok")) &&
		alEq(alAt(wm2, 0), alSym("ok")) &&
		alEq(alAt(wm3, 0), alSym("ok")))) {
		return "cache self-test: cannot create fixtures"
	} else if (xalPrepareCacheDir(td) == nil) {
		return "cache self-test: private cache dir rejected"
	} else if alTruthy(sysStat(oldT)) {
		return "cache self-test: stale .tmp_ file was not reaped"
	} else if (sysStat(newT) == nil) {
		return "cache self-test: fresh .tmp_ file was reaped"
	} else if (sysStat(keep) == nil) {
		return "cache self-test: non-temp cache file was reaped"
	} else if alTruthy(sysStat(oldp)) {
		return "cache self-test: old-format plan file was not removed"
	} else if alTruthy(sysStat(olds)) {
		return "cache self-test: old-format sig file was not removed"
	} else if alTruthy(sysStat(oldo)) {
		return "cache self-test: old-format 16-hex object was not removed"
	} else if alTruthy(sysStat(alCat(oldp, ".mac"))) {
		return "cache self-test: old-format plan sidecar was left behind"
	} else if alTruthy(sysStat(alCat(olds, ".mac"))) {
		return "cache self-test: old-format sig sidecar was left behind"
	} else if alTruthy(sysStat(alCat(oldo, ".mac"))) {
		return "cache self-test: old-format object sidecar was left behind"
	} else if alTruthy(sysStat(orph)) {
		return "cache self-test: orphan old-format sidecar was not removed"
	} else if (sysStat(look) == nil) {
		return "cache self-test: look-alike user .xao2 without sidecar was deleted"
	} else if (sysStat(look2) == nil) {
		return "cache self-test: look-alike user _sigs_v3.bin without sidecar was deleted"
	} else if (sysStat(newo) == nil) {
		return "cache self-test: current-format 64-hex object was removed"
	} else if (sysStat(mk) == nil) {
		return "cache self-test: Makefile .alien-cache-marker was removed"
	} else {
		key := "0123456789abcdef0123456789abcdef0123456789abcdef"
		sg := xaTry(
			func() any {
				return xalLoadSigCache(key, xalPathJoin(td, xalSigFileName()))
			},
		)
		pl := xaTry(
			func() any {
				return xalTryLoadPlan(key, xalPathJoin(td, xalPlanFileName()), xalHash16("m"), td)
			},
		)
		if (!(alEq(alAt(sg, 0), alSym("ok")) && (xalListLen(mapKeys(alAt(sg, 1))) == 0))) {
			return "cache self-test: old-format sig cache was not ignored"
		} else if (!(alEq(alAt(pl, 0), alSym("ok")))) {
			return "cache self-test: old-format plan cache was not ignored"
		} else {
			return nil
		}
	}
}

// A refused (group-writable or symlinked/traversal) cache dir must be left untouched: no reaping or subdir creation.
// !caps: (!io !fs !exec !try)
func xalStRefusedDirCheck(td string) any {
	bad := xalPathJoin(td, "refused")
	t1 := xalPathJoin(bad, ".tmp_old_1.aln")
	o1 := xalPathJoin(bad, "_plan_v1.bin")
	victim := xalPathJoin(td, "refused_sym_victim")
	exsub := xalPathJoin(victim, "existing_sub")
	reald := xalPathJoin(td, "refused_real_dir")
	symc := xalPathJoin(td, "refused_sym_cache")
	dang := xalPathJoin(td, "refused_dang_sym")
	_m := sysExec([]any{"/bin/mkdir", "-m", "770", bad}, "")
	_mv := sysExec([]any{"/bin/mkdir", "-m", "700", victim}, "")
	_me := sysExec([]any{"/bin/mkdir", "-m", "700", exsub}, "")
	_mr := sysExec([]any{"/bin/mkdir", "-m", "700", reald}, "")
	_ln := sysExec([]any{"/bin/ln", "-s", "--", victim, symc}, "")
	_lnd := sysExec([]any{"/bin/ln", "-s", "--", xalPathJoin(victim, "nonexistent"), dang}, "")
	w1 := xaTry(
		func() any {
			return bytesWriteFile("x", t1, 384)
		},
	)
	w2 := xaTry(
		func() any {
			return bytesWriteFile("x", o1, 384)
		},
	)
	_t := sysExec([]any{"/usr/bin/touch", "-d", "3 hours ago", t1}, "")
	_c := sysExec([]any{"/bin/chmod", "770", bad}, "")
	exe := alHead(sysArgv())
	comp := xalPathJoin(td, "refused_sym_fake_comp")
	src := xalPathJoin(td, "refused_sym_u.aln")
	man := xalPathJoin(td, "refused_sym_m.manifest")
	wc := xaTry(
		func() any {
			return bytesWriteFile("fake", comp, 448)
		},
	)
	ws := xaTry(
		func() any {
			return bytesWriteFile("(def main () 0)\n", src, 384)
		},
	)
	wm := xaTry(
		func() any {
			return bytesWriteFile(alCat(src, "\n"), man, 384)
		},
	)
	outEx := xalPathJoin(td, "refused_sym_out.elf")
	rCwd := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
			"_",
			symc,
			exe,
			"--manifest",
			man,
			"--out-elf",
			outEx,
			"--compiler",
			comp,
			"--cache-dir",
			"rel_sub",
		},
		"",
	)
	rCwdEx := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
			"_",
			symc,
			exe,
			"--manifest",
			man,
			"--out-elf",
			outEx,
			"--compiler",
			comp,
			"--cache-dir",
			"existing_sub",
		},
		"",
	)
	pfSym := func() any {
		st, _, _, _, _ := xalPreflightBuild(xalPathJoin(symc, "existing_sub"), outEx)
		return st
	}()
	pfDot := func() any {
		st, _, _, _, _ := xalPreflightBuild(xalPathJoin(td, "refused_real_dir/../refused_sym_cache/existing_sub"), outEx)
		return st
	}()
	if (!(alEq(alAt(w1, 0), alSym("ok")) &&
		alEq(alAt(w2, 0), alSym("ok")) &&
		alEq(alAt(wc, 0), alSym("ok")) &&
		alEq(alAt(ws, 0), alSym("ok")) &&
		alEq(alAt(wm, 0), alSym("ok")))) {
		return "refused-dir self-test: cannot create fixtures"
	} else if alTruthy(xalPrepareCacheDir(bad)) {
		return "refused-dir self-test: group-writable cache dir was accepted"
	} else if (sysStat(t1) == nil) {
		return "refused-dir self-test: stale .tmp_ file deleted in a refused dir"
	} else if (sysStat(o1) == nil) {
		return "refused-dir self-test: old-format file deleted in a refused dir"
	} else if alTruthy(xalPrepareCacheDir(symc)) {
		return "refused-dir self-test: direct symlink cache dir was accepted"
	} else if alTruthy(xalPrepareCacheDir(xalPathJoin(symc, "sub"))) {
		return "refused-dir self-test: child of symlink cache dir was accepted"
	} else if alTruthy(xalPrepareCacheDir(xalPathJoin(td, "refused_ghost/../refused_sym_cache/sub"))) {
		return "refused-dir self-test: ghost/../sym_cache/sub traversal was accepted"
	} else if alTruthy(xalPrepareCacheDir(xalPathJoin(td, "refused_ghost/../refused_sym_cache/.."))) {
		return "refused-dir self-test: ghost/../sym_cache/.. traversal was accepted"
	} else if alTruthy(xalPrepareCacheDir(xalPathJoin(td, "refused_ghost/../refused_dang_sym/.."))) {
		return "refused-dir self-test: ghost/../dang_sym/.. dangling symlink traversal was accepted"
	} else if alTruthy(xalPrepareCacheDir(xalPathJoin(td, "refused_ghost/../refused_dang_sym/../sub"))) {
		return "refused-dir self-test: ghost/../dang_sym/../sub dangling symlink traversal was accepted"
	} else if (!(alEq(pfSym, alSym("bad-cache")))) {
		return "refused-dir self-test: xal-preflight-build accepted existing 0700 dir under symlink parent"
	} else if (!(alEq(pfDot, alSym("bad-cache")))) {
		return "refused-dir self-test: xal-preflight-build accepted real_dir/../sym_cache/existing_sub"
	} else if (alHead(rCwd) == 0) {
		return "refused-dir self-test: relative --cache-dir in symlinked CWD was accepted"
	} else if (alHead(rCwdEx) == 0) {
		return "refused-dir self-test: relative existing --cache-dir in symlinked CWD was accepted"
	} else if alTruthy(sysStat(xalPathJoin(victim, "sub"))) {
		return "refused-dir self-test: sub dir created inside symlink target"
	} else if alTruthy(sysStat(xalPathJoin(victim, "rel_sub"))) {
		return "refused-dir self-test: rel_sub created inside symlink target via CWD"
	} else {
		return nil
	}
}

// Self-test assertion requiring xal-output-cache-alias to reject an aliased output path with the expected diagnostic.
// !caps: (!fs-ro !exec !try)
func xalStAliasExpectHit(label string, out string, cdir any, kfile any, pfile any, sdir any, wantSub string) any {
	hit, err := xalOutputCacheAlias(out, cdir, kfile, pfile, sdir)
	if alTruthy(err) {
		return alCat("cache-alias self-test (", label, "): unexpected check error: ", err)
	} else if (hit == nil) {
		return alCat("cache-alias self-test (", label, "): aliased output was accepted: ", out)
	} else if (stringFind(hit, wantSub, 0) < 0) {
		return alCat("cache-alias self-test (", label, "): expected '", wantSub, "' in: ", hit)
	} else {
		return nil
	}
}

// Self-test assertion requiring xal-output-cache-alias to accept a valid non-aliasing output path.
// !caps: (!fs-ro !exec !try)
func xalStAliasExpectOk(label string, out string, cdir any, kfile any, pfile any, sdir any) any {
	hit, err := xalOutputCacheAlias(out, cdir, kfile, pfile, sdir)
	if alTruthy(err) {
		return alCat("cache-alias self-test (", label, "): unexpected check error: ", err)
	} else if alTruthy(hit) {
		return alCat("cache-alias self-test (", label, "): valid output rejected: ", hit)
	} else {
		return nil
	}
}

// End-to-end CLI self-test asserting that alien-link rejects an aliased --out-elf before writing or staging.
// !caps: !exec
func xalStCliAliasReject(label string, exe string, kf any, man string, comp string, cdir string, out string, wantSub string) any {
	cmd := func() any {
		if alTruthy(kf) {
			return []any{
				"/usr/bin/env",
				alCat("ALIEN_XAO_KEY_FILE=", kf),
				exe,
				"--manifest",
				man,
				"--out-elf",
				out,
				"--compiler",
				comp,
				"--cache-dir",
				cdir,
			}
		} else {
			return []any{exe, "--manifest", man, "--out-elf", out, "--compiler", comp, "--cache-dir", cdir}
		}
	}()
	r := sysExec(cmd, "")
	comb := alCat(alHead(alTail(r)), nth(2, r))
	if (alHead(r) == 0) {
		return alCat("cache-alias CLI (", label, "): accepted aliased --out-elf ", out)
	} else if (stringFind(comb, wantSub, 0) < 0) {
		return alCat("cache-alias CLI (", label, "): expected '", wantSub, "', got: ", xalTailStr(comb, 200))
	} else {
		return nil
	}
}

// Comprehensive self-test covering cache-dir, key-file, plan-file, staging-dir, symlink, and input aliasing guards.
// !caps: (!io !fs !exec !actors !try)
func xalStCacheAliasChecks(td string) any {
	exe := alHead(sysArgv())
	cdir := xalPathJoin(td, "acache")
	cdir2 := xalPathJoin(td, "acache2")
	cdirSym := xalPathJoin(td, "acache_sym")
	kdir := xalPathJoin(td, "akeys")
	kfile := xalPathJoin(kdir, "cache.key")
	sdir := xalPathJoin(td, ".alien-xao.fake")
	fhome := xalPathJoin(td, "fhome")
	defkey := xalPathJoin(fhome, ".config/alien/xao-cache.key")
	comp := xalPathJoin(td, "fake_comp")
	src := xalPathJoin(td, "u.aln")
	man := xalPathJoin(td, "m.manifest")
	plan := xalPathJoin(cdir, xalPlanFileName())
	symCdir := xalPathJoin(td, "sym_cache")
	symPlan := xalPathJoin(td, "sym_plan")
	symNew := xalPathJoin(td, "sym_new")
	symKey := xalPathJoin(td, "sym_key")
	symIn := xalPathJoin(td, "sym_in")
	symDangIn := xalPathJoin(td, "sym_dang_in")
	symDir := xalPathJoin(td, "sym_dir")
	outInCache := xalPathJoin(cdirSym, "out_link")
	setup := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			alCat("set -eu; umask 077; ", "mkdir -m 700 -- \"$1\" \"$2\" \"$3\" \"$4\" \"$5\" \"$6\"; ", "printf '0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef' > \"$7\"; chmod 600 -- \"$7\"; ", "ln -s -- \"$1\" \"$8\"; ", "ln -s -- \"$1/_plan_v2.bin\" \"$9\"; ", "ln -s -- \"$1/nonexistent.xao2\" \"${10}\"; ", "ln -s -- \"$7\" \"${11}\"; ", "ln -s -- \"${12}\" \"${13}\"; ", "ln -s -- \"${14}/not_yet.aln\" \"${15}\"; ", "ln -s -- \"${14}\" \"${16}\"; ", "ln -s -- \"${14}/safe_out\" \"${17}\""),
			"_",
			cdir,
			cdir2,
			cdirSym,
			kdir,
			sdir,
			fhome,
			kfile,
			symCdir,
			symPlan,
			symNew,
			symKey,
			src,
			symIn,
			td,
			symDangIn,
			symDir,
			outInCache,
		},
		"",
	)
	wc := xaTry(
		func() any {
			return bytesWriteFile("fake-compiler-bytes", comp, 448)
		},
	)
	ws := xaTry(
		func() any {
			return bytesWriteFile("(def xa-cli-main () 0)\n", src, 384)
		},
	)
	wm := xaTry(
		func() any {
			return bytesWriteFile(alCat(src, "\n"), man, 384)
		},
	)
	if (!((alHead(setup) == 0) &&
		alEq(alAt(wc, 0), alSym("ok")) &&
		alEq(alAt(ws, 0), alSym("ok")) &&
		alEq(alAt(wm, 0), alSym("ok")))) {
		return "cache-alias self-test: cannot create fixtures"
	} else {
		return alOr(
			xalStAliasExpectHit("cache-dir", cdir, cdir, kfile, plan, sdir, "cache directory"),
			func() any {
				return alOr(
					xalStAliasExpectHit(
						"cache-dir-slash",
						alCat(cdir, "/"),
						cdir,
						kfile,
						plan,
						sdir,
						"cache directory",
					),
					func() any {
						return alOr(
							xalStAliasExpectHit(
								"cache-dir-dot",
								xalPathJoin(cdir, "."),
								cdir,
								kfile,
								plan,
								sdir,
								"cache directory",
							),
							func() any {
								return alOr(
									xalStAliasExpectHit(
										"cache-dir-dotdot",
										xalPathJoin(cdir, ".."),
										cdir,
										kfile,
										plan,
										sdir,
										"cache directory",
									),
									func() any {
										return alOr(
											xalStAliasExpectHit(
												"cache-dir-sub-dotdot2",
												xalPathJoin(cdir, "sub/../.."),
												cdir,
												kfile,
												plan,
												sdir,
												"cache directory",
											),
											func() any {
												return alOr(
													xalStAliasExpectHit("cache-dir-sym", symCdir, cdir, kfile, plan, sdir, "cache directory"),
													func() any {
														return alOr(
															xalStAliasExpectHit("key-file", kfile, cdir, kfile, plan, sdir, "cache key file"),
															func() any {
																return alOr(
																	xalStAliasExpectHit("key-sym", symKey, cdir, kfile, plan, sdir, "cache key file"),
																	func() any {
																		return alOr(
																			xalStAliasExpectHit("plan-missing", plan, cdir, kfile, plan, sdir, "plan file"),
																			func() any {
																				return alOr(
																					xalStAliasExpectHit("plan-dangling-sym", symPlan, cdir, kfile, plan, sdir, "plan file"),
																					func() any {
																						return alOr(
																							xalStAliasExpectHit(
																								"cache-new-file",
																								xalPathJoin(cdir, "new.elf"),
																								cdir,
																								kfile,
																								plan,
																								sdir,
																								"cache directory",
																							),
																							func() any {
																								return alOr(
																									xalStAliasExpectHit(
																										"cache-new-sub",
																										xalPathJoin(cdir, "sub/new.elf"),
																										cdir,
																										kfile,
																										plan,
																										sdir,
																										"cache directory",
																									),
																									func() any {
																										return alOr(
																											xalStAliasExpectHit(
																												"cache-sym-new",
																												xalPathJoin(symCdir, "new.elf"),
																												cdir,
																												kfile,
																												plan,
																												sdir,
																												"cache directory",
																											),
																											func() any {
																												return alOr(
																													xalStAliasExpectHit("cache-dangling-sym", symNew, cdir, kfile, plan, sdir, "cache directory"),
																													func() any {
																														return alOr(
																															xalStAliasExpectHit(
																																"cache-sym-pointing-out",
																																outInCache,
																																cdirSym,
																																kfile,
																																"",
																																sdir,
																																"cache directory",
																															),
																															func() any {
																																return alOr(
																																	xalStAliasExpectHit(
																																		"cache-sym-pointing-out-slash",
																																		alCat(outInCache, "/"),
																																		cdirSym,
																																		kfile,
																																		"",
																																		sdir,
																																		"cache directory",
																																	),
																																	func() any {
																																		return alOr(
																																			xalStAliasExpectHit("stage-dir", sdir, cdir, kfile, plan, sdir, "staging directory"),
																																			func() any {
																																				return alOr(
																																					xalStAliasExpectHit(
																																						"stage-file",
																																						xalPathJoin(sdir, "compiler"),
																																						cdir,
																																						kfile,
																																						plan,
																																						sdir,
																																						"staging directory",
																																					),
																																					func() any {
																																						return alOr(
																																							xalStAliasExpectHit(
																																								"stage-new",
																																								xalPathJoin(sdir, "new.elf"),
																																								cdir,
																																								kfile,
																																								plan,
																																								sdir,
																																								"staging directory",
																																							),
																																							func() any {
																																								return alOr(
																																									xalStAliasExpectOk("normal-new", xalPathJoin(td, "normal.elf"), cdir, kfile, plan, sdir),
																																									func() any {
																																										return alOr(
																																											xalStAliasExpectOk("sibling-prefix", xalPathJoin(cdir2, "sibling.elf"), cdir, kfile, plan, sdir),
																																											func() any {
																																												return alOr(
																																													xalStAliasExpectOk(
																																														"new-parent-dir",
																																														xalPathJoin(td, "fresh_out/normal.elf"),
																																														cdir,
																																														kfile,
																																														plan,
																																														sdir,
																																													),
																																													func() any {
																																														return alOr(
																																															xalBinds(
																																																(a1(e1)(xalOutputInputAlias(symIn, []any{comp, man, src})))(
																																																	a2(e2)(xalOutputInputAlias(symDangIn, []any{xalPathJoin(td, "not_yet.aln")})),
																																																	a3(e3)(xalOutputInputAlias(xalPathJoin(symDir, "u.aln"), []any{comp, man, src})),
																																																	a4(e4)(xalOutputInputAlias(xalPathJoin(td, "brand_new.elf"), []any{comp, man, src})),
																																																),
																																																func() any {
																																																	if (alTruthy(e1) || (!(alEqual(a1, src)))) {
																																																		return "cache-alias self-test: symlink to input was not caught"
																																																	} else if (alTruthy(e2) || (a2 == nil)) {
																																																		return "cache-alias self-test: dangling symlink to non-existent input was not caught"
																																																	} else if (alTruthy(e3) || (!(alEqual(a3, src)))) {
																																																		return "cache-alias self-test: symlinked-dir path to input was not caught"
																																																	} else if (alTruthy(e4) || alTruthy(a4)) {
																																																		return "cache-alias self-test: non-existent non-aliasing output falsely flagged"
																																																	} else {
																																																		return nil
																																																	}
																																																}(),
																																															),
																																															func() any {
																																																return alOr(
																																																	func() any {
																																																		lfPath := xalPathJoin(td, "line\nbreak.aln")
																																																		alias, err := xalOutputInputAlias(lfPath, []any{comp, lfPath, src})
																																																		if (alTruthy(err) || (!(alEqual(alias, lfPath)))) {
																																																			return "cache-alias self-test: input with a newline was not caught"
																																																		} else {
																																																			return nil
																																																		}
																																																	}(),
																																																	func() any {
																																																		return alOr(
																																																			func() any {
																																																				fakeComp := []any{comp, "ck", comp, "0123456789abcdef0123456789abcdef", "x86_64-linux", kfile, sdir}
																																																				if alTruthy(xalStLacksP(
																																																					xalErrOf(xalBuildManifestPrivate(man, plan, fakeComp, cdir, alCons(1, 65536))),
																																																					"plan file",
																																																				)) {
																																																					return "cache-alias private: plan file not rejected"
																																																				} else if alTruthy(xalStLacksP(
																																																					xalErrOf(xalBuildManifestPrivate(man, symPlan, fakeComp, cdir, alCons(1, 65536))),
																																																					"plan file",
																																																				)) {
																																																					return "cache-alias private: dangling plan symlink not rejected"
																																																				} else if alTruthy(xalStLacksP(
																																																					xalErrOf(xalBuildManifestPrivate(man, kfile, fakeComp, cdir, alCons(1, 65536))),
																																																					"key file",
																																																				)) {
																																																					return "cache-alias private: key file not rejected"
																																																				} else if alTruthy(xalStLacksP(
																																																					xalErrOf(xalBuildManifestPrivate(man, xalPathJoin(sdir, "new.elf"), fakeComp, cdir, alCons(1, 65536))),
																																																					"staging directory",
																																																				)) {
																																																					return "cache-alias private: staging path not rejected"
																																																				} else {
																																																					return nil
																																																				}
																																																			}(),
																																																			func() any {
																																																				return alOr(
																																																					xalStCliAliasReject("cli-cdir", exe, kfile, man, comp, cdir, cdir, "XAO output aliases"),
																																																					func() any {
																																																						return alOr(
																																																							xalStCliAliasReject("cli-key", exe, kfile, man, comp, cdir, kfile, "cache key file"),
																																																							func() any {
																																																								return alOr(
																																																									xalStCliAliasReject("cli-sym-key", exe, kfile, man, comp, cdir, symKey, "cache key file"),
																																																									func() any {
																																																										return alOr(
																																																											xalStCliAliasReject("cli-plan", exe, kfile, man, comp, cdir, plan, "plan file"),
																																																											func() any {
																																																												return alOr(
																																																													xalStCliAliasReject("cli-sym-plan", exe, kfile, man, comp, cdir, symPlan, "plan file"),
																																																													func() any {
																																																														return alOr(
																																																															xalStCliAliasReject("cli-sym-new", exe, kfile, man, comp, cdir, symNew, "cache directory"),
																																																															func() any {
																																																																return alOr(
																																																																	xalStCliAliasReject(
																																																																		"cli-sub-in-cache",
																																																																		exe,
																																																																		kfile,
																																																																		man,
																																																																		comp,
																																																																		cdir,
																																																																		xalPathJoin(cdir, "sub/evil"),
																																																																		"cache directory",
																																																																	),
																																																																	func() any {
																																																																		return alOr(
																																																																			func() any { if alTruthy(sysStat(xalPathJoin(cdir, "sub"))) { return "cache-alias CLI: staging created subdirectory inside cache-dir before rejecting --out-elf" }; return nil }(),
																																																																			func() any {
																																																																				return func() any {
																																																																					rd := sysExec(
																																																																						[]any{
																																																																							"/usr/bin/env",
																																																																							"-u",
																																																																							"ALIEN_XAO_KEY_FILE",
																																																																							"-u",
																																																																							"XDG_CONFIG_HOME",
																																																																							alCat("HOME=", fhome),
																																																																							exe,
																																																																							"--manifest",
																																																																							man,
																																																																							"--out-elf",
																																																																							defkey,
																																																																							"--compiler",
																																																																							comp,
																																																																							"--cache-dir",
																																																																							cdir,
																																																																						},
																																																																						"",
																																																																					)
																																																																					comb := alCat(alHead(alTail(rd)), nth(2, rd))
																																																																					if (alHead(rd) == 0) {
																																																																						return "cache-alias CLI (default-key): accepted default key file as --out-elf"
																																																																					} else if (stringFind(comb, "cache key file", 0) < 0) {
																																																																						return alCat("cache-alias CLI (default-key): expected 'cache key file', got: ", xalTailStr(comb, 200))
																																																																					} else if (!(alEqual(readFile(kfile), "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"))) {
																																																																						return "cache-alias CLI: key file content was modified"
																																																																					} else {
																																																																						return nil
																																																																					}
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
									},
								)
							},
						)
					},
				)
			},
		)
	}
}

// Create n regular cache-entry fixtures `e<k>.bin` (mode 0600) in dir.
// !caps: (!fs !try)
func xalStMkEntries(dir string, k int64, n int64) any {
	if (k > n) {
		return true
	} else {
		w := xaTry(
			func() any {
				return bytesWriteFile("x", xalPathJoin(dir, alCat("e", alStr(k), ".bin")), 384)
			},
		)
		if alEq(alAt(w, 0), alSym("ok")) {
			return xalStMkEntries(dir, alWrap((k + 1)), n)
		} else {
			return nil
		}
	}
}

// The single-pass cache-entry check (stat lines split once instead of popped one by one) must still vet every entry:
// a private dir of 150 files passes, and one group-writable or hard-linked entry near the end fails it.
// !caps: (!fs !exec !try)
func xalStCacheEntryChecks(td string) any {
	dir := xalPathJoin(td, "entries")
	_mk := sysMkdir(dir)
	_ch := sysExec([]any{"/bin/chmod", "700", dir}, "")
	ok := xalStMkEntries(dir, 1, 150)
	e149 := xalPathJoin(dir, "e149.bin")
	if (!alTruthy(ok)) {
		return "cache entry self-test: cannot create fixtures"
	} else if (xalPrepareCacheDir(dir) == nil) {
		return "cache entry self-test: 150 private entries rejected"
	} else {
		_g := sysExec([]any{"/bin/chmod", "660", e149}, "")
		rGw := xalPrepareCacheDir(dir)
		_r := sysExec([]any{"/bin/chmod", "600", e149}, "")
		_l := sysExec([]any{"/bin/ln", "--", e149, xalPathJoin(dir, "zz-hard.bin")}, "")
		rHl := xalPrepareCacheDir(dir)
		if (!(rGw == nil)) {
			return "cache entry self-test: group-writable entry accepted"
		} else if (!(rHl == nil)) {
			return "cache entry self-test: hard-linked entry accepted"
		} else {
			return nil
		}
	}
}

// Verify an authenticated _plan_v2.bin saved under another cache directory (e.g. after moving a cache dir) misses cleanly
// instead of raising an uncaught LispError, while keeping its foreign path untouched.
// !caps: (!io !fs !try)
func xalStMovedPlanCheck(td string) any {
	d1 := xalPathJoin(td, "plan_src")
	d2 := xalPathJoin(td, "plan_dst")
	key := "0123456789abcdef0123456789abcdef0123456789abcdef"
	mkey := xalHash16("moved-plan-manifest")
	obj1 := xalPathJoin(d1, alCat("u_", xalHash16("u"), ".xao2"))
	pl2 := xalPathJoin(d2, xalPlanFileName())
	sysMkdir(d1)
	sysMkdir(d2)
	xalAtomicWriteAuth(key, "stub", obj1, 384, "obj")
	xalSavePlan(key, pl2, mkey, true, []any{obj1})
	r := xaTry(
		func() any {
			return xalTryLoadPlan(key, pl2, mkey, d2)
		},
	)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return alCat("moved-plan self-test: raised error instead of cache miss: ", alStr(alAt(r, 1)))
	} else if (!(alAt(r, 1) == nil)) {
		return "moved-plan self-test: accepted plan referencing a foreign cache directory"
	} else {
		return nil
	}
}

// Return a fake compiler script that exits 0 after writing malformed XAO7, XIF1, macro-expansion, or prelude output to --out.
func xalStBadCompScript() string {
	return alCat("#!/bin/sh\nout=; prev=\nfor a in \"$@\"; do [ \"$prev\" = --out ] && out=$a; prev=$a; done\n", "case \" $* \" in\n", "  *\" xa-xao-iface \"*) printf 'XIF1\\nZ bogus\\n' > \"$out\";;\n", "  *\" xa-xao-expand-unit\"*) printf '(def main () (* 2' > \"$out\";;\n", "  *\" xa-xao-macro-prelude-srcs \"*) printf '(defmacro m (x)' > \"$out\";;\n", "  *) printf XAO7 > \"$out\" && head -c 88 /dev/zero >> \"$out\";;\n", "esac\nexit 0\n")
}

// Test that path p and its HMAC sidecar are both absent (nothing was signed into the cache).
// !caps: !fs-ro
func xalStUnsignedP(p string) bool {
	return ((sysStat(p) == nil) && (sysStat(xalMacPath(p)) == nil))
}

// A compiler that exits 0 but emits malformed XAO7, XIF1, macro-expansion, or prelude output must fail the job
// without HMAC-signing it into the cache, where every later build would load it as a hit and fail.
// !caps: (!io !fs !exec !try)
func xalStCompilerOutputCheck(td string) any {
	comp := xalPathJoin(td, "bad_out_comp.sh")
	wc := xaTry(
		func() any {
			return bytesWriteFile(xalStBadCompScript(), comp, 448)
		},
	)
	key := "st-key"
	src := xalPathJoin(td, "bad_out_u.aln")
	srcTxt := "(def main () 0)\n"
	ws := xaTry(
		func() any {
			return bytesWriteFile(srcTxt, src, 384)
		},
	)
	obj := xalPathJoin(td, alCat("u_", xalHash16("bad-xao7"), ".xao2"))
	rx := xaTry(
		func() any {
			return xalCompileOneXaoNt(
				[]any{comp, "--call", "xa-compile-xao-air-x64"},
				obj,
				"bad (bad.aln)",
				td,
				"u0",
				key,
				"1",
			)
		},
	)
	xif := xalPathJoin(td, "xif_bad.xif")
	ri := xaTry(
		func() any {
			return xalExecIfaceJobNt(
				[]any{alSym("iface"), comp, src, nil, []any{td, 0, xalHash16(srcTxt), src}, xif, 0, key},
				"2",
			)
		},
	)
	pre := xalPathJoin(td, "xmp_bad.xmp")
	preTxt := "(defmacro twice (x) (list (quote *) 2 x))\n"
	wp := xalAtomicWriteAuth(key, preTxt, pre, 384, "xmp")
	ck := "st-comp-key"
	xme := xalPathJoin(td, "xme_bad.xme")
	rm := xaTry(
		func() any {
			return xalExecMexpJobNt(
				[]any{
					alSym("mexp"),
					comp,
					src,
					pre,
					[]any{
						td,
						0,
						xalHash16(srcTxt),
						xalSha256Hex(srcTxt),
						xalSha256MultiHex([]any{ck, "xmac2", preTxt}),
						ck,
					},
					xme,
					0,
					key,
				},
				"3",
			)
		},
	)
	rp := func() any {
		ptxt, perr := xalExtractMacroPrelude([]any{srcTxt}, comp, td, "4")
		return []any{ptxt, perr}
	}()
	if (!(alEq(alAt(wc, 0), alSym("ok")) && alEq(alAt(ws, 0), alSym("ok")) && alTruthy(wp))) {
		return "compiler-output self-test: cannot create fixtures"
	} else if (alEq(alAt(rx, 0), alSym("ok")) && (alAt(rx, 1) == nil)) {
		return "compiler-output self-test: malformed compiler XAO7 was accepted into the cache"
	} else if (alEq(alAt(rx, 0), alSym("err")) && (stringFind(alStr(alAt(rx, 1)), "Malformed XAO7", 0) < 0)) {
		return alCat("compiler-output self-test: unexpected XAO7 error: ", alStr(alAt(rx, 1)))
	} else if (!(alEq(alAt(ri, 0), alSym("ok")) &&
		stringp(alAt(ri, 1)) &&
		(stringFind(alAt(ri, 1), "malformed interface", 0) >= 0))) {
		return alCat("compiler-output self-test: malformed XIF1 interface was not rejected: ", alStr(alAt(ri, 1)))
	} else if (!(alEq(alAt(rm, 0), alSym("ok")) &&
		stringp(alAt(rm, 1)) &&
		(stringFind(alAt(rm, 1), "malformed macro expansion", 0) >= 0))) {
		return alCat("compiler-output self-test: truncated macro expansion was not rejected: ", alStr(alAt(rm, 1)))
	} else if (!((alAt(rp, 0) == nil) &&
		stringp(alAt(rp, 1)) &&
		(stringFind(alAt(rp, 1), "malformed manifest macro prelude", 0) >= 0))) {
		return "compiler-output self-test: truncated macro prelude was not rejected"
	} else if (!(alTruthy(xalStUnsignedP(obj)) &&
		alTruthy(xalStUnsignedP(xif)) &&
		alTruthy(xalStUnsignedP(xme)))) {
		return "compiler-output self-test: malformed compiler output left a signed cache artifact"
	} else {
		return nil
	}
}

// Orchestrate all cache identity, directory reaping, refused-dir, and output-aliasing self-tests in a temp directory.
// !caps: (!io !fs !exec !actors !try)
func xalStCacheChecks() any {
	return alOr(
		xalStCacheChecks1(),
		func() any {
			return func() any {
				td, tdErr := xalMktempDir("xa_xao_cachetest")
				if alTruthy(tdErr) {
					return tdErr
				} else {
					e2 := alOr(
						xalStCacheDirChecks(td),
						func() any {
							return alOr(
								xalStCacheEntryChecks(td),
								func() any {
									return alOr(
										xalStMovedPlanCheck(td),
										func() any {
											return alOr(
												xalStCompilerOutputCheck(td),
												func() any {
													return alOr(xalStRefusedDirCheck(td), func() any { return xalStCacheAliasChecks(td) })
												},
											)
										},
									)
								},
							)
						},
					)
					xalRmTempDir(td)
					return e2
				}
			}()
		},
	)
}

// Self-test verifying AArch64 XAO1/XAO7 round-trips, arch flag bit 4, and rejection of malformed/duplicate ARCH and OOB defs.
func xalStA64Xao6AndParse() any {
	rtTxt := bytesConcat(
		[]any{
			"XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
			"TEXT_LEN 24\n",
			"TEXT_HEX 000000940000001401000090210000910000000000000000\n",
			"TEXT_DEF _start 0\n",
			"TEXT_REL_A64_CALL26 0 xa_init_program\n",
			"TEXT_REL_A64_JUMP26 4 obj2_fn\n",
			"TEXT_REL_A64_ADR21 8 rt_cval\n",
			"TEXT_REL_A64_ABS64 16 obj2_cval\n",
			"GDATA_LEN 0\nGDATA_HEX \n",
			"CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
			"CDATA_DEF rt_cval 0\nEND\n",
		},
	)
	o1, e1 := xalParseXao1(rtTxt)
	if alTruthy(e1) {
		return alCat("a64 XAO1 parse failed: ", e1)
	} else {
		enc := xalEncodeXao2(o1)
		o2, e2 := xalDecodeXao2(enc)
		if alTruthy(e2) {
			return alCat("a64 XAO7 decode failed: ", e2)
		} else if ((xalReadU32At(enc, 4) & 16) == 0) {
			return "a64 XAO7 flags bit 4 (16) not set"
		} else if (!((alLen(o2) == 27) && alTruthy(alAt(o2, 22)))) {
			return "a64 XAO7 decode did not set slot 22 = t"
		} else {
			ser := xalSerializeXao1(o2)
			if (stringFind(ser, "ARCH aarch64\n", 0) < 0) {
				return "a64 XAO1 serializer missing ARCH aarch64"
			} else if ((stringFind(ser, "TEXT_REL_A64_CALL26 0 ", 0) < 0) ||
				(stringFind(ser, "TEXT_REL_A64_JUMP26 4 ", 0) < 0) ||
				(stringFind(ser, "TEXT_REL_A64_ADR21 8 ", 0) < 0) ||
				(stringFind(ser, "TEXT_REL_A64_ABS64 16 ", 0) < 0)) {
				return "a64 XAO1 serializer missing TEXT_REL_A64_* lines"
			} else if (xalErrOf(xalParseXao1("XAO1 o_bad_\nARCH sparc64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")) == nil) {
				return "unknown ARCH was not rejected"
			} else if (xalErrOf(xalParseXao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nTEXT_REL_A64_CALL26 2 foo\nEND\n")) == nil) {
				return "unaligned TEXT_REL_A64_CALL26 was not rejected"
			} else if (xalErrOf(xalParseXao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 3\nTEXT_HEX 010203\nEND\n")) == nil) {
				return "non-4B-aligned AArch64 .text was not rejected"
			} else if alTruthy(xalStLacksP(
				xalErrOf(xalParseXao1("XAO1 o_dup_\nARCH aarch64\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
				"Duplicate ARCH directive in XAO1",
			)) {
				return "duplicate ARCH directive was not rejected"
			} else if alTruthy(xalStLacksP(
				xalErrOf(xalParseXao1("XAO1 o_dup2_\nARCH aarch64\nARCH x86_64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
				"Duplicate ARCH directive in XAO1",
			)) {
				return "conflicting ARCH directive was not rejected"
			} else if (xalErrOf(xalParseXao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3909090\nTEXT_DEF o_bad_fn 10000\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n")) == nil) {
				return "out-of-bounds private TEXT_DEF was not rejected"
			} else if (xalErrOf(xalParseXao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 4096\nCDATA_LEN 0\nCDATA_HEX \nEND\n")) == nil) {
				return "out-of-bounds private GDATA_DEF was not rejected"
			} else if (xalErrOf(xalParseXao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 0\nCDATA_LEN 0\nCDATA_HEX \nEND\n")) == nil) {
				return "zero-length section GDATA_DEF was not rejected"
			} else {
				return nil
			}
		}
	}
}

// Self-test linking synthetic AArch64 objects and asserting EM_AARCH64 headers, 64 KiB alignment, and exact CALL26/JUMP26/ADR21/ABS64 encodings.
// !caps: (!fs !exec !actors !try)
func xalStA64LinkAndRelocs() any {
	rtTxt := bytesConcat(
		[]any{
			"XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
			"TEXT_LEN 24\n",
			"TEXT_HEX 000000940000001401000090210000910000000000000000\n",
			"TEXT_DEF _start 0\n",
			"TEXT_REL_A64_CALL26 0 xa_init_program\n",
			"TEXT_REL_A64_JUMP26 4 obj2_fn\n",
			"TEXT_REL_A64_ADR21 8 rt_cval\n",
			"TEXT_REL_A64_ABS64 16 obj2_cval\n",
			"GDATA_LEN 0\nGDATA_HEX \n",
			"CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
			"CDATA_DEF rt_cval 0\nEND\n",
		},
	)
	o2Txt := bytesConcat(
		[]any{
			"XAO1 o_a64_\nARCH aarch64\nINIT init_a64\n",
			"TEXT_LEN 20\n",
			"TEXT_HEX c0035fd60200009042000091c0035fd61f2003d5\n",
			"TEXT_DEF init_a64 0\n",
			"TEXT_DEF obj2_fn 4\n",
			"TEXT_REL_A64_ADR21 4 o_a64_local_c\n",
			"GDATA_LEN 0\nGDATA_HEX \n",
			"CDATA_LEN 16\nCDATA_HEX 4d000000000000000000000000000000\n",
			"CDATA_DEF obj2_cval 0\n",
			"CDATA_DEF o_a64_local_c 8\n",
			"CDATA_REL64 8 obj2_fn\nEND\n",
		},
	)
	p1, e1 := xalParseXao1(rtTxt)
	p2, e2 := xalParseXao1(o2Txt)
	if (alTruthy(e1) || alTruthy(e2)) {
		return alCat("a64 link parse failed: ", alOr(e1, func() any { return e2 }))
	} else {
		q1, d1 := xalDecodeXao2(xalEncodeXao2(p1))
		q2, d2 := xalDecodeXao2(xalEncodeXao2(p2))
		if (alTruthy(d1) || alTruthy(d2)) {
			return alCat("a64 link XAO7 failed: ", alOr(d1, func() any { return d2 }))
		} else {
			td, tdErr := xalMktempDir("xa_a64_linktest")
			if alTruthy(tdErr) {
				return tdErr
			} else {
				elfPath := xalPathJoin(td, "a64_test.elf")
				_, lerr := xalLinkXaoObjects([]any{q1, q2}, elfPath, 65536, 2)
				if alTruthy(lerr) {
					xalRmTempDir(td)
					return alCat("a64 link failed: ", lerr)
				} else {
					elf := readFile(elfPath)
					xalRmTempDir(td)
					emach := (alShr(xalReadU32At(elf, 16), 16) & 65535)
					p1Align := xalReadU64At(elf, alWrap((64 + 48)))
					p2Off := xalReadU64At(elf, alWrap((120 + 8)))
					p2Va := xalReadU64At(elf, alWrap((120 + 16)))
					p2Align := xalReadU64At(elf, alWrap((120 + 48)))
					wBl := xalReadU32At(elf, 192)
					wB := xalReadU32At(elf, 196)
					wAdrp := xalReadU32At(elf, 200)
					wAdd := xalReadU32At(elf, 204)
					vAbs64 := xalReadU64At(elf, 208)
					wPad1 := xalReadU32At(elf, 216)
					wLocAdrp := xalReadU32At(elf, 228)
					wLocAdd := xalReadU32At(elf, 232)
					wPad2 := xalReadU32At(elf, 244)
					wInit0 := xalReadU32At(elf, 256)
					wInit1 := xalReadU32At(elf, 260)
					wInit2 := xalReadU32At(elf, 264)
					wInit3 := xalReadU32At(elf, 268)
					wInitBl := xalReadU32At(elf, 272)
					wInit4 := xalReadU32At(elf, 276)
					wInit5 := xalReadU32At(elf, 280)
					wInit6 := xalReadU32At(elf, 284)
					vCrel64 := xalReadU64At(elf, 65552)
					if (!(emach == 183)) {
						return alCat("a64 ELF64 e_machine expected 183, got ", alStr(emach))
					} else if (!((p1Align == 65536) && (p2Align == 65536) && (p2Off == 65536) && (p2Va == 4259840))) {
						return "a64 ELF64 64KiB p_align/dataoff mismatch"
					} else if (!((wPad1 == 3573751839) && (wPad2 == 3573751839))) {
						return "a64 inter-object NOP padding mismatch"
					} else if (!(wBl == 2483027984)) {
						return alCat("a64 CALL26 mismatch: ", alStr(wBl))
					} else if (!(wB == 335544328)) {
						return alCat("a64 JUMP26 mismatch: ", alStr(wB))
					} else if (!((wAdrp == 2415919233) && (wAdd == 2432696353))) {
						return "a64 external ADR21 mismatch"
					} else if (!(vAbs64 == 4259848)) {
						return alCat("a64 ABS64 mismatch: ", alStr(vAbs64))
					} else if (!((wLocAdrp == 2415919234) && (wLocAdd == 2432712770))) {
						return "a64 local ADR21 mismatch"
					} else if (!((wInit0 == 2847898621) &&
						(wInit1 == 2432697341) &&
						(wInit2 == 3506455551) &&
						(wInit3 == 2835382271) &&
						(wInitBl == 2550136820) &&
						(wInit4 == 2432697279) &&
						(wInit5 == 2831252477) &&
						(wInit6 == 3596551104))) {
						return "a64 xa_init_program stub mismatch"
					} else if (!(vCrel64 == 4194532)) {
						return "a64 CDATA_REL64 mismatch"
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Self-test verifying mixed-arch link rejection, AArch64 x16 veneer deduplication/encoding, and x86-64/aarch64 cache isolation.
// !caps: (!fs !exec !actors !try)
func xalStA64VeneerAndGuards() any {
	rtB := bytesConcat([]any{bytesU32(2483027968), bytesU32(335544320), bytesU32(2483027968), bytesU32(3596551104)})
	qRt := xalBuildObjArch(
		"_runtime",
		nil,
		true,
		rtB,
		[]any{alCons("_start", 0)},
		[]any{
			alCons(0, "target_far"),
			alCons((alWrap(alShl(1, 29)) | 4), "target_far"),
			alCons(8, "target_near"),
		},
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
		true,
	)
	o2B := xalRepeatChunk(bytesU32(3596551104), 20, nil)
	qO2 := xalBuildObjArch(
		"o_ven_",
		nil,
		nil,
		o2B,
		[]any{alCons("target_near", 0), alCons("target_far", 64)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
		true,
	)
	qX64 := xalBuildObj(
		"_runtime",
		nil,
		true,
		xalBytesOf([]any{195}),
		[]any{alCons("_start", 0)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
	)
	_, merr := xalLinkXaoObjects([]any{qX64, qO2}, "/dev/null", 0, 1)
	if (!(alEqual(merr, "Cannot link mixed x86-64 and aarch64 objects"))) {
		return alCat("a64 mixed-arch guard mismatch: ", alOr(merr, func() any { return "nil" }))
	} else {
		td, tdErr := xalMktempDir("xa_a64_veneer")
		if alTruthy(tdErr) {
			return tdErr
		} else {
			elfPath := xalPathJoin(td, "a64_ven.elf")
			_, verr := xalLinkXaoObjectsWithThresh([]any{qRt, qO2}, elfPath, 65536, 1, 64)
			if alTruthy(verr) {
				xalRmTempDir(td)
				return alCat("a64 veneer link failed: ", verr)
			} else {
				elf := readFile(elfPath)
				xalRmTempDir(td)
				tva := 4194592
				wFarBl := xalReadU32At(elf, 192)
				wFarB := xalReadU32At(elf, 196)
				wNearBl := xalReadU32At(elf, 200)
				v0 := xalReadU32At(elf, 208)
				v1 := xalReadU32At(elf, 212)
				v2 := xalReadU32At(elf, 216)
				v3 := xalReadU32At(elf, 220)
				expV0 := (3531603984 | alWrap(alShl((tva & 65535), 5)))
				expV1 := (4070572048 | alWrap(alShl((alShr(tva, 16) & 65535), 5)))
				expV2 := (4072669200 | alWrap(alShl((alShr(tva, 32) & 65535), 5)))
				expV3 := 3592356352
				kX64 := xalCompilerCacheKey("x86_64-linux", "same")
				kA64 := xalCompilerCacheKey("aarch64-linux", "same")
				fakeFs := []any{[]any{0, "a.aln", 1, 0, xalHash16("x")}}
				cliA64, cliErr1 := xalParseCli([]any{"--target", "arm64-linux"}, xalDefaultCliOpts())
				cliA64b, cliErr1b := xalParseCli([]any{"--target", "aarch64"}, xalDefaultCliOpts())
				if (!(wFarBl == 2483027972)) {
					return alCat("a64 veneer bl mismatch: ", alStr(wFarBl))
				} else if (!(wFarB == 335544323)) {
					return alCat("a64 veneer b mismatch: ", alStr(wFarB))
				} else if (!(wNearBl == 2483027974)) {
					return alCat("a64 near direct bl mismatch: ", alStr(wNearBl))
				} else if (!((v0 == expV0) && (v1 == expV1) && (v2 == expV2) && (v3 == expV3))) {
					return "a64 x16 veneer instruction words mismatch"
				} else if (!(xalReadU64At(elf, alWrap((64 + 32))) == 348)) {
					return "a64 veneer island codeend / deduplication mismatch"
				} else if alEqual(kX64, kA64) {
					return "cache key collided between x86_64-linux and aarch64-linux"
				} else if alEqual(xalPlanFileNameFor("x86_64-linux"), xalPlanFileNameFor("aarch64-linux")) {
					return "plan file name collided across targets"
				} else if alEqual(xalSigFileNameFor("x86_64-linux"), xalSigFileNameFor("aarch64-linux")) {
					return "sig file name collided across targets"
				} else if alEqual(xalManifestKey(kX64, fakeFs), xalManifestKey(kA64, fakeFs)) {
					return "manifest key collided across targets"
				} else if (alTruthy(cliErr1) || (!(alEqual(alAt(cliA64, 8), "aarch64-linux")))) {
					return "alien-link --target arm64-linux normalization failed"
				} else if (alTruthy(cliErr1b) || (!(alEqual(alAt(cliA64b, 8), "aarch64-linux")))) {
					return "alien-link --target aarch64 normalization failed"
				} else if (xalErrOf(xalParseCli([]any{"--target", "riscv64-linux"}, xalDefaultCliOpts())) == nil) {
					return "alien-link invalid --target was not rejected"
				} else if (xalErrOf(xalParseCli([]any{"--backend", "elf"}, xalDefaultCliOpts())) == nil) {
					return "alien-link --backend was not rejected"
				} else if (xalErrOf(xalParseCli([]any{"--target", "x86_64-linux-air"}, xalDefaultCliOpts())) == nil) {
					return "alien-link --target x86_64-linux-air was not rejected"
				} else {
					return nil
				}
			}
		}
	}
}

// Self-test verifying forward AArch64 veneer island placement and rejection of invalid ADR21 templates or rd=31.
// !caps: (!fs !exec !actors !try)
func xalStA64FwdVeneerAndGuards() any {
	thresh := 128
	f0B := bytesConcat([]any{bytesU32(2483027968), bytesU32(3596551104), bytesU32(3573751839), bytesU32(3573751839)})
	qF0 := xalBuildObjArch(
		"_runtime",
		nil,
		true,
		f0B,
		[]any{alCons("_start", 0)},
		[]any{alCons(0, "target_in_obj2")},
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
		true,
	)
	f1B := xalRepeatChunk(bytesU32(3596551104), 40, nil)
	qF1 := xalBuildObjArch("o_mid_", nil, nil, f1B, nil, nil, "", nil, "", nil, "", nil, nil, nil, true)
	f2B := xalRepeatChunk(bytesU32(3596551104), 4, nil)
	qF2 := xalBuildObjArch(
		"o_end_",
		nil,
		nil,
		f2B,
		[]any{alCons("target_in_obj2", 0)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
		true,
	)
	td, tdErr := xalMktempDir("xa_a64_fwdven")
	if alTruthy(tdErr) {
		return tdErr
	} else {
		elfPath := xalPathJoin(td, "a64_fwd.elf")
		_, ferr := xalLinkXaoObjectsWithThresh([]any{qF0, qF1, qF2}, elfPath, 65536, 1, thresh)
		if alTruthy(ferr) {
			xalRmTempDir(td)
			return alCat("a64 forward veneer link failed: ", ferr)
		} else {
			elf := readFile(elfPath)
			xalRmTempDir(td)
			pc := 4194496
			veneerVa := 4194512
			obj1Va := 4194528
			tva := 4194688
			initEndVa := 4194748
			wBl := xalReadU32At(elf, 192)
			v0 := xalReadU32At(elf, 208)
			v1 := xalReadU32At(elf, 212)
			v2 := xalReadU32At(elf, 216)
			v3 := xalReadU32At(elf, 220)
			expV0 := (3531603984 | alWrap(alShl((tva & 65535), 5)))
			expV1 := (4070572048 | alWrap(alShl((alShr(tva, 16) & 65535), 5)))
			expV2 := (4072669200 | alWrap(alShl((alShr(tva, 32) & 65535), 5)))
			expV3 := 3592356352
			badNopTxt := bytesConcat(
				[]any{
					"XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
					"TEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\n",
					"TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
					"GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
					"CDATA_DEF rt_c 0\nEND\n",
				},
			)
			badXzrTxt := bytesConcat(
				[]any{
					"XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
					"TEXT_LEN 8\nTEXT_HEX 1f000090ff030091\n",
					"TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
					"GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
					"CDATA_DEF rt_c 0\nEND\n",
				},
			)
			rtagBad := xaTry(
				func() any {
					return xalA64RelTag(4)
				},
			)
			onop, _ := xalParseXao1(badNopTxt)
			oxzr, _ := xalParseXao1(badXzrTxt)
			if ((alWrap((tva - pc)) < thresh) || (alWrap((initEndVa - pc)) <= thresh)) {
				return "a64 forward veneer test geometry invalid"
			} else if ((veneerVa >= obj1Va) || (alWrap((veneerVa - pc)) >= thresh)) {
				return "a64 forward veneer placement invalid"
			} else if (!(wBl == 2483027972)) {
				return alCat("a64 forward veneer bl mismatch: ", alStr(wBl))
			} else if (!((v0 == expV0) && (v1 == expV1) && (v2 == expV2) && (v3 == expV3))) {
				return "a64 forward veneer x16 words mismatch"
			} else if alTruthy(xalStLacksP(
				xalErrOf(xalLinkXaoObjects([]any{onop}, "/dev/null", 65536, 1)),
				"invalid AArch64 ADR21 template or rd=31",
			)) {
				return "a64 ADR21 NOP;NOP template was not rejected"
			} else if alTruthy(xalStLacksP(
				xalErrOf(xalLinkXaoObjects([]any{oxzr}, "/dev/null", 65536, 1)),
				"invalid AArch64 ADR21 template or rd=31",
			)) {
				return "a64 ADR21 rd=31 (XZR/SP) was not rejected"
			} else if (!(alEqual(xalNormTarget("arm64-linux"), "aarch64-linux") &&
				alEqual(xalNormTarget("aarch64"), "aarch64-linux") &&
				alEqual(xalNormTarget("arm64"), "aarch64-linux") &&
				alEqual(xalNormTarget("x86-64-linux"), "x86_64-linux") &&
				alEqual(xalNormTarget("aarch64-apple-darwin"), "aarch64-apple-darwin") &&
				alEqual(xalNormTarget("arm64-darwin"), "aarch64-apple-darwin") &&
				alEqual(xalNormTarget("macos-arm64"), "aarch64-apple-darwin") &&
				(!(alEqual(xalCompilerCacheKey("aarch64-apple-darwin", "same"), xalCompilerCacheKey("aarch64-linux", "same")))) &&
				(!(alEqual(xalCompilerCacheKey("aarch64-apple-darwin", "same"), xalCompilerCacheKey("x86_64-linux", "same")))) &&
				(xalNormTarget("riscv64-linux") == nil))) {
				return "xal-norm-target failed"
			} else if (!(alEq(alAt(rtagBad, 0), alSym("err")))) {
				return "xal-a64-rel-tag accepted invalid kind 4"
			} else {
				return nil
			}
		}
	}
}

// Self-test verifying xa_init_* -> rt_freeze_const_globals -> xa_top_* startup ordering on x86-64 and AArch64.
func xalStInitFreezeTopOrder() any {
	xRt := xalBuildObj(
		"_runtime",
		nil,
		true,
		xalBytesOf([]any{195, 195}),
		[]any{alCons("_start", 0), alCons("rt_freeze_const_globals", 1)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
	)
	xU1 := xalBuildObj(
		"u1",
		"xa_init_u1",
		nil,
		xalBytesOf([]any{195}),
		[]any{alCons("xa_init_u1", 0)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
	)
	xU2 := xalBuildObj(
		"u2",
		"xa_init_u2",
		nil,
		xalBytesOf([]any{195, 195}),
		[]any{alCons("xa_init_u2", 0), alCons("xa_top_u2", 1)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
	)
	xU3 := xalBuildObj(
		"u3",
		"xa_init_u3",
		nil,
		xalBytesOf([]any{195, 195}),
		[]any{alCons("xa_init_u3", 0), alCons("xa_top_u3", 1)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
	)
	aRet := bytesU32(3596551104)
	aRet2 := bytesConcat([]any{aRet, aRet})
	aRt := xalBuildObjArch(
		"_runtime",
		nil,
		true,
		aRet2,
		[]any{alCons("_start", 0), alCons("rt_freeze_const_globals", 4)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
		true,
	)
	aU1 := xalBuildObjArch(
		"u1",
		"xa_init_u1",
		nil,
		aRet,
		[]any{alCons("xa_init_u1", 0)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
		true,
	)
	aU2 := xalBuildObjArch(
		"u2",
		"xa_init_u2",
		nil,
		aRet2,
		[]any{alCons("xa_init_u2", 0), alCons("xa_top_u2", 4)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
		true,
	)
	aU3 := xalBuildObjArch(
		"u3",
		"xa_init_u3",
		nil,
		aRet2,
		[]any{alCons("xa_init_u3", 0), alCons("xa_top_u3", 4)},
		nil,
		"",
		nil,
		"",
		nil,
		"",
		nil,
		nil,
		nil,
		true,
	)
	expFull := []any{
		"xa_init_u1",
		"xa_init_u2",
		"xa_init_u3",
		"rt_freeze_const_globals",
		"xa_top_u2",
		"xa_top_u3",
	}
	expNotop := []any{"xa_init_u1"}
	expNofreeze := []any{"xa_init_u2", "xa_top_u2"}
	tx1 := xalP1LayoutText(xalIdxList([]any{xRt, xU1, xU2, xU3}, 0, nil), nil, 134217728)
	tx2 := xalP1LayoutText(xalIdxList([]any{xRt, xU1}, 0, nil), nil, 134217728)
	tx3 := xalP1LayoutText(xalIdxList([]any{xU2}, 0, nil), nil, 134217728)
	ta1 := xalP1LayoutText(xalIdxList([]any{aRt, aU1, aU2, aU3}, 0, nil), true, 134217728)
	ta2 := xalP1LayoutText(xalIdxList([]any{aRt, aU1}, 0, nil), true, 134217728)
	ta3 := xalP1LayoutText(xalIdxList([]any{aU2}, 0, nil), true, 134217728)
	if (alTruthy(alAt(tx1, 12)) || (!(alEqual(alAt(tx1, 1), expFull)))) {
		return "x64 init/freeze/top ordering mismatch"
	} else if (alTruthy(alAt(tx2, 12)) || (!(alEqual(alAt(tx2, 1), expNotop)))) {
		return "x64 no-top init list mismatch"
	} else if (alTruthy(alAt(tx3, 12)) || (!(alEqual(alAt(tx3, 1), expNofreeze)))) {
		return "x64 no-freeze init/top list mismatch"
	} else if (alTruthy(alAt(ta1, 12)) || (!(alEqual(alAt(ta1, 1), expFull)))) {
		return "a64 init/freeze/top ordering mismatch"
	} else if (alTruthy(alAt(ta2, 12)) || (!(alEqual(alAt(ta2, 1), expNotop)))) {
		return "a64 no-top init list mismatch"
	} else if (alTruthy(alAt(ta3, 12)) || (!(alEqual(alAt(ta3, 1), expNofreeze)))) {
		return "a64 no-freeze init/top list mismatch"
	} else {
		return nil
	}
}

// Verify a linked ELF64's xa_exports_table + BTBL + barrier layout at file offset exp-off for one architecture.
func xalStCheckBtblElf(elf string, expOff int64, cva int64, rtVa int64, objBarVa int64, tag string) any {
	e0Cstr := xalReadU64At(elf, expOff)
	e0Clo := xalReadU64At(elf, alWrap((expOff + 8)))
	e0Ar := xalReadU64At(elf, alWrap((expOff + 16)))
	t0Q0 := xalReadU64At(elf, alWrap((expOff + 24)))
	t0Q1 := xalReadU64At(elf, alWrap((expOff + 32)))
	t0Q2 := xalReadU64At(elf, alWrap((expOff + 40)))
	b0Q0 := xalReadU64At(elf, alWrap((expOff + 48)))
	b0Q1 := xalReadU64At(elf, alWrap((expOff + 56)))
	b0Q2 := xalReadU64At(elf, alWrap((expOff + 64)))
	b1Cstr := xalReadU64At(elf, alWrap((expOff + 72)))
	b1Clo := xalReadU64At(elf, alWrap((expOff + 80)))
	b2Cstr := xalReadU64At(elf, alWrap((expOff + 96)))
	b2Clo := xalReadU64At(elf, alWrap((expOff + 104)))
	b3Cstr := xalReadU64At(elf, alWrap((expOff + 120)))
	b3Clo := xalReadU64At(elf, alWrap((expOff + 128)))
	b4Q0 := xalReadU64At(elf, alWrap((expOff + 144)))
	b4Q1 := xalReadU64At(elf, alWrap((expOff + 152)))
	b4Q2 := xalReadU64At(elf, alWrap((expOff + 160)))
	endQ0 := xalReadU64At(elf, alWrap((expOff + 168)))
	endQ1 := xalReadU64At(elf, alWrap((expOff + 176)))
	endQ2 := xalReadU64At(elf, alWrap((expOff + 184)))
	if (!((e0Cstr == alWrap((cva + 72))) && (e0Clo == cva) && (e0Ar == 1))) {
		return alCat(tag, ": public export entry mismatch")
	} else if (!((t0Q0 == 0) && (t0Q1 == 1112817986) && (t0Q2 == 0))) {
		return alCat(tag, ": BTBL sentinel terminator mismatch")
	} else if (!((b0Q0 == 1) && (b0Q1 == 0) && (b0Q2 == rtVa))) {
		return alCat(tag, ": runtime barrier entry mismatch")
	} else if (!((b1Cstr == alWrap((cva + 72))) && (b1Clo == cva))) {
		return alCat(tag, ": BTBL public entry mismatch")
	} else if (!((b2Cstr == alWrap((cva + 80))) && (b2Clo == alWrap((cva + 24))))) {
		return alCat(tag, ": BTBL private def- entry mismatch")
	} else if (!((b3Cstr == alWrap((cva + 80))) && (b3Clo == alWrap((cva + 48))))) {
		return alCat(tag, ": BTBL lifted-lambda entry mismatch")
	} else if (!((b4Q0 == 1) && (b4Q1 == 0) && (b4Q2 == objBarVa))) {
		return alCat(tag, ": object non-user barrier entry mismatch")
	} else if (!((endQ0 == 0) && (endQ1 == 0) && (endQ2 == 0))) {
		return alCat(tag, ": BTBL trailing zero terminator mismatch")
	} else {
		return nil
	}
}

// Verify M1/M2 short-closure (< 16B) guards across XAO1 parse, lazy xclo:* link, binary XAO7 EXPORT, and valid slow BTBL.
// !caps: (!fs !exec !actors !try)
func xalStBtblShortCloGuards(rx1 []any) any {
	_, es1 := xalParseXao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nEXPORT f xclo:f o_l_xen_1 0\nEND\n")
	_, es2 := xalParseXao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nBTBL xclo:f o_l_xen_1\nEND\n")
	_, es3 := xalParseXao1("XAO1 o_g_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:g 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6700000000000000\nCDATA_DEF glob_clo 0\nCDATA_DEF glob_str 0\nBTBL glob_clo glob_str\nEND\n")
	oaShort, eoaS := xalParseXao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_DEF xclo:short_f 0\nEND\n")
	obShort, eobS := xalParseXao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:short_f o_b_xen_1\nEND\n")
	oaOk, eoaOk := xalParseXao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 24\nCDATA_HEX 000000000000000000000000000000000000000000000000\nCDATA_DEF xclo:ext_f 0\nEND\n")
	obOk, eobOk := xalParseXao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:ext_f o_b_xen_1\nEND\n")
	if (es1 == nil) {
		return "short local EXPORT closure (< 16B) was not rejected at parse time"
	} else if (es2 == nil) {
		return "short local BTBL xclo closure (< 16B) was not rejected at parse time"
	} else if (es3 == nil) {
		return "short local BTBL global closure (< 16B) was not rejected at parse time"
	} else if (alTruthy(eoaS) || alTruthy(eobS) || alTruthy(eoaOk) || alTruthy(eobOk)) {
		return alCat("cross-object BTBL fixture parse failed: ", alOr(
			eoaS,
			func() any {
				return alOr(eobS, func() any { return alOr(eoaOk, func() any { return eobOk }) })
			},
		))
	} else {
		xshortRes := xaTry(
			func() any {
				return xalLinkXaoObjects([]any{rx1, oaShort, obShort}, "/dev/null", 65536, 1)
			},
		)
		badExpBin := bytesConcat([]any{bytesU32(1), "f", bytesU32(16), bytesU32(0), bytesU32(0)})
		okBtBin := bytesConcat([]any{bytesU32(0), bytesU32(0)})
		obBinBase := alPut(alPut(alPut(xalBuildObjFull(
			"o_x_",
			nil,
			nil,
			xalBytesOf([]any{195}),
			nil,
			nil,
			"",
			nil,
			"",
			nil,
			xalZeros(24),
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
		), 14, badExpBin), 23, okBtBin), 24, 1)
		binExpRes := xaTry(
			func() any {
				return xalLinkXaoObjects([]any{rx1, obBinBase}, "/dev/null", 65536, 1)
			},
		)
		if (!(alEq(alAt(xshortRes, 0), alSym("err")))) {
			return "cross-object 8B lazy xclo:* BTBL target was not rejected at link time"
		} else if (!(alEq(alAt(binExpRes, 0), alSym("err")))) {
			return "binary XAO7 8B local EXPORT closure alongside BTBL was not rejected at link time"
		} else {
			td, tdErr := xalMktempDir("xa_btbl_slow")
			if alTruthy(tdErr) {
				return tdErr
			} else {
				elfP := xalPathJoin(td, "slow_bt.elf")
				_, slErr := xalLinkXaoObjects([]any{rx1, oaOk, obOk}, elfP, 65536, 1)
				xalRmTempDir(td)
				if alTruthy(slErr) {
					return alCat("valid cross-object lazy xclo:* BTBL slow link failed: ", slErr)
				} else {
					return nil
				}
			}
		}
	}
}

// Self-test verifying XAO7 BTBL + USER_TEXT_END round-trips, stale XAO6 rejection, and x86-64/AArch64 ELF64 BTBL layouts.
// !caps: (!fs !exec !actors !try)
func xalStBtblAndXao7() any {
	cdataHex := xalHexEncode(bytesConcat([]any{xalZeros(72), "pub", xalZeros(5), "prv", xalZeros(5)}))
	rtX64Txt := "XAO1 _runtime\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n"
	oX64Txt := bytesConcat(
		[]any{
			"XAO1 o_bt_\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3\n",
			"TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xlam_0 8\nTEXT_DEF init_bt 12\n",
			"GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
			cdataHex,
			"\n",
			"CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
			"CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
			"EXPORT pub xclo:pub o_bt_xen_1 1\n",
			"BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
			"USER_TEXT_END 12\nEND\n",
		},
	)
	rtA64Txt := "XAO1 _runtime\nARCH aarch64\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n"
	oA64Txt := bytesConcat(
		[]any{
			"XAO1 o_bt_\nARCH aarch64\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c0035fd6c0035fd6c0035fd6c0035fd6\n",
			"TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xfn_lam_0 8\nTEXT_DEF init_bt 12\n",
			"GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
			cdataHex,
			"\n",
			"CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
			"CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
			"EXPORT pub xclo:pub o_bt_xen_1 1\n",
			"BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
			"USER_TEXT_END 12\nEND\n",
		},
	)
	staleXao6 := bytesConcat([]any{"XAO6", xalZeros(88)})
	decStale := xaTry(
		func() any {
			return xalDecodeXao2(staleXao6)
		},
	)
	truncBt := bytesConcat([]any{"XAO7", xalZeros(80), bytesU32(4), bytesU32(4294967295), bytesU32(0)})
	decTruncBt := xaTry(
		func() any {
			return xalDecodeXao2(truncBt)
		},
	)
	if (!(alEq(alAt(decStale, 0), alSym("err")))) {
		return "stale XAO6 magic was not rejected by XAO7 decoder"
	} else if (!(alEq(alAt(decTruncBt, 0), alSym("err")))) {
		return "truncated XAO7 btbl section was not rejected by decoder"
	} else if (xalErrOf(xalParseXao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 1\nUSER_TEXT_END 2\nEND\n")) == nil) {
		return "duplicate USER_TEXT_END was not rejected"
	} else if (xalErrOf(xalParseXao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 8\nEND\n")) == nil) {
		return "out-of-bounds USER_TEXT_END was not rejected"
	} else if (xalErrOf(xalParseXao1("XAO1 o_b_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nUSER_TEXT_END 2\nEND\n")) == nil) {
		return "unaligned AArch64 USER_TEXT_END was not rejected"
	} else if (xalErrOf(xalParseXao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nBTBL @cdata+999 @cdata+0\nEND\n")) == nil) {
		return "out-of-bounds BTBL @cdata offset was not rejected"
	} else if alTruthy(xalStLacksP(
		xalErrOf(xalParseXao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT f @cdata+4 @cdata+0 0\nEND\n")),
		"EXPORT @cdata offset out of range",
	)) {
		return "out-of-bounds EXPORT @cdata offset was not rejected"
	} else {
		return xalBinds(
			rx1(er1)(xalParseXao1(rtX64Txt))(
				ox1(eo1)(xalParseXao1(oX64Txt)),
				ra1(era1)(xalParseXao1(rtA64Txt)),
				oa1(eoa1)(xalParseXao1(oA64Txt)),
			),
			func() any {
				if (alTruthy(er1) || alTruthy(eo1) || alTruthy(era1) || alTruthy(eoa1)) {
					return alCat("btbl XAO1 parse failed: ", alOr(
						er1,
						func() any {
							return alOr(eo1, func() any { return alOr(era1, func() any { return eoa1 }) })
						},
					))
				} else {
					gerr := xalStBtblShortCloGuards(rx1)
					if alTruthy(gerr) {
						return gerr
					} else {
						ex1 := xalEncodeXao2(ox1)
						ea1 := xalEncodeXao2(oa1)
						dx1, edx1 := xalDecodeXao2(ex1)
						da1, eda1 := xalDecodeXao2(ea1)
						if (alTruthy(edx1) || alTruthy(eda1)) {
							return alCat("btbl XAO7 decode failed: ", alOr(edx1, func() any { return eda1 }))
						} else if ((!(alTruthy(stringEqAt(ex1, 0, "XAO7")))) || (!(alTruthy(stringEqAt(ea1, 0, "XAO7"))))) {
							return "XAO7 magic missing from encoded object"
						} else if ((!(alLen(dx1) == 27)) || (!(alAt(dx1, 24) == 12)) || (alLen(alAt(dx1, 23)) == 0)) {
							return "x86-64 XAO7 BTBL/USER_TEXT_END decode mismatch"
						} else if ((!(alLen(da1) == 27)) || (!(alAt(da1, 24) == 12)) || (alLen(alAt(da1, 23)) == 0)) {
							return "a64 XAO7 BTBL/USER_TEXT_END decode mismatch"
						} else {
							sx1 := xalSerializeXao1(dx1)
							sa1 := xalSerializeXao1(da1)
							if ((stringFind(sx1, "BTBL @cdata+24 @cdata+80\n", 0) < 0) ||
								(stringFind(sx1, "USER_TEXT_END 12\n", 0) < 0) ||
								(stringFind(sa1, "BTBL @cdata+48 @cdata+80\n", 0) < 0) ||
								(stringFind(sa1, "USER_TEXT_END 12\n", 0) < 0)) {
								return "XAO1 serializer missing BTBL or USER_TEXT_END lines"
							} else {
								return xalBinds(
									rx2(_er2)(xalParseXao1(xalSerializeXao1(rx1)))(
										ox2(eo2)(xalParseXao1(sx1)),
										ra2(_era2)(xalParseXao1(xalSerializeXao1(ra1))),
										oa2(eoa2)(xalParseXao1(sa1)),
									),
									func() any {
										if (alTruthy(eo2) || alTruthy(eoa2)) {
											return alCat("btbl XAO1 round-trip parse failed: ", alOr(eo2, func() any { return eoa2 }))
										} else {
											td, tdErr := xalMktempDir("xa_btbl_test")
											if alTruthy(tdErr) {
												return tdErr
											} else {
												elfX64 := xalPathJoin(td, "bt_x64.elf")
												elfA64 := xalPathJoin(td, "bt_a64.elf")
												_, l1 := xalLinkXaoObjects([]any{rx2, ox2}, elfX64, 65536, 1)
												_, l2 := xalLinkXaoObjects([]any{ra2, oa2}, elfA64, 65536, 1)
												if (alTruthy(l1) || alTruthy(l2)) {
													xalRmTempDir(td)
													return alCat("btbl link failed: ", alOr(l1, func() any { return l2 }))
												} else {
													bx := readFile(elfX64)
													ba := readFile(elfA64)
													xalRmTempDir(td)
													cx := xalStCheckBtblElf(bx, 4184, 4198400, 4194496, 4194572, "x86-64 btbl")
													if alTruthy(cx) {
														return cx
													} else {
														return xalStCheckBtblElf(ba, 65624, 4259840, 4194496, 4194540, "a64 btbl")
													}
												}
											}
										}
									}(),
								)
							}
						}
					}
				}
			}(),
		)
	}
}

// A nonzero .text slice bias must not change branch PCs or local target bases on either architecture.
func xalStRelocSliceBias() any {
	tb := xalZeros(16)
	base := 4194304
	bvas := []any{base, 0, 0, 0}
	vas := bytesU64(alWrap((base + 32)))
	tr := bytesConcat([]any{bytesU32(0), bytesU32(0), bytesU32(8), bytesU32(2147483648)})
	x64 := xalPatchJobText(tb, tr, 0, 16, 0, bvas, vas, nil, "bias")
	a64Cfg := []any{nil, 134217728}
	a64 := xalPatchJobText(tb, tr, 0, 16, 0, bvas, vas, a64Cfg, "bias")
	xb := xalPatchJobText(alSub(tb, 8, 16), alSub(tr, 8, 16), 0, 8, 8, bvas, vas, nil, "bias")
	ab := xalPatchJobText(alSub(tb, 8, 16), alSub(tr, 8, 16), 0, 8, 8, bvas, vas, a64Cfg, "bias")
	xo := xalPatchJobText(alSub(tb, 8, 16), alSub(tr, 0, 8), 0, 8, 8, bvas, vas, nil, "bias")
	ao := xalPatchJobText(alSub(tb, 8, 16), alSub(tr, 0, 8), 0, 8, 8, bvas, vas, a64Cfg, "bias")
	if (alTruthy(alAt(x64, 1)) ||
		alTruthy(alAt(a64, 1)) ||
		alTruthy(alAt(xb, 1)) ||
		alTruthy(alAt(ab, 1))) {
		return "Relocation slice patch failed"
	} else if (!(alEqual(alAt(xb, 0), alSub(alAt(x64, 0), 8, 16)))) {
		return "x86-64 relocation slice changed PC displacement"
	} else if (!(alEqual(alAt(ab, 0), alSub(alAt(a64, 0), 8, 16)))) {
		return "AArch64 relocation slice changed PC displacement"
	} else if (!(alTruthy(alAt(xo, 1)) && alTruthy(alAt(ao, 1)))) {
		return "Relocation before the slice was not rejected"
	} else {
		return nil
	}
}

// Check local BTBL boundary offsets and both orders of mixed local/external fields.
func xalStBtblFraming() any {
	clo := bytesU32(0)
	name := bytesU32(15)
	ext := alCat(bytesU32(4294967295), bytesU32(1), "n")
	local := alCat(clo, name)
	extFirst := alCat(ext, name, local)
	extLast := alCat(local, clo, ext)
	if (!(alTruthy(xalValidateBtblBin(local, 0, 8, 16)))) {
		return "Local BTBL boundary offsets were rejected"
	} else if (alTruthy(xalValidateBtblBin(local, 0, 8, 15)) ||
		alTruthy(xalValidateBtblBin(alCat(clo, bytesU32(16)), 0, 8, 16)) ||
		alTruthy(xalValidateBtblBin(local, 0, 7, 16))) {
		return "Invalid local BTBL framing or offset was accepted"
	} else if (!(alTruthy(xalValidateBtblBin(extFirst, 0, alLen(extFirst), 16)) &&
		alTruthy(xalValidateBtblBin(extLast, 0, alLen(extLast), 16)))) {
		return "Mixed local/external BTBL framing was rejected"
	} else if alTruthy(xalValidateBtblBin(extLast, 0, alWrap((alLen(extLast) - 1)), 16)) {
		return "Truncated external BTBL field was accepted"
	} else {
		return nil
	}
}

// Build a synthetic Mach-O 64-bit object with `n` external symbols in reverse name order plus one trailing duplicate.
// local
func xalStMakeMachoSyms(k int64, n int64, stOff int64, nlistAcc XalStrlist, strAcc XalStrlist) []any {
	if (k >= n) {
		dup := bytesConcat([]any{bytesU32(1), bytesByte(15), bytesByte(1), xalBytesOf([]any{0, 0}), xalZeros(8)})
		nlists := bytesConcat(reverse(alCons(dup, nlistAcc)))
		strtab := bytesConcat(alCons(bytesByte(0), reverse(strAcc)))
		return []any{nlists, strtab}
	} else {
		nm := alCat("_s", alStr(alWrap((n - k))))
		rec := bytesConcat([]any{bytesU32(stOff), bytesByte(15), bytesByte(1), xalBytesOf([]any{0, 0}), xalZeros(8)})
		return xalStMakeMachoSyms(
			alWrap((k + 1)),
			n,
			alWrap((stOff + alWrap((alLen(nm) + 1)))),
			alCons(rec, nlistAcc),
			alCons(alCat(nm, bytesByte(0)), strAcc),
		)
	}
}

// Verify XAO7 decode rejects hostile exports/relocs, Mach-O symtab sorts O(N log N) within strsize, and COFF rejects offset < 4.
// !caps: !try
func xalStXao7HostileDecode() any {
	base := xalBuildObjFull(
		"o_h_",
		nil,
		nil,
		xalBytesOf([]any{195, 195, 195, 195}),
		nil,
		nil,
		"",
		nil,
		"",
		nil,
		xalZeros(16),
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	badExpTrunc := xalEncodeXao2(alPut(base, 14, "abc"))
	badExpClo := xalEncodeXao2(alPut(base, 14, bytesConcat([]any{bytesU32(1), "f", bytesU32(8), bytesU32(0), bytesU32(0)})))
	badExpCstr := xalEncodeXao2(alPut(base, 14, bytesConcat([]any{bytesU32(1), "f", bytesU32(0), bytesU32(12), bytesU32(0)})))
	badRelLoc := xalEncodeXao2(alPut(base, 11, alCat(bytesU32(0), bytesU32(2684354559))))
	badRelExt := xalEncodeXao2(alPut(base, 11, alCat(bytesU32(0), bytesU32(9))))
	badCrelOff := xalEncodeXao2(alPut(base, 12, alCat(bytesU32(12), bytesU32(2147483648))))
	ms := xalStMakeMachoSyms(0, 512, 1, nil, nil)
	nlists := alAt(ms, 0)
	strtab := alAt(ms, 1)
	symoff := 56
	stroff := alWrap((symoff + alLen(nlists)))
	lc := bytesConcat(
		[]any{
			bytesU32(2),
			bytesU32(24),
			bytesU32(symoff),
			bytesU32(513),
			bytesU32(stroff),
			bytesU32(alLen(strtab)),
		},
	)
	mh := bytesConcat(
		[]any{
			bytesU32(4277009103),
			bytesU32(16777228),
			bytesU32(0),
			bytesU32(1),
			bytesU32(1),
			bytesU32(24),
			bytesU32(0),
			bytesU32(0),
		},
	)
	mobj := bytesConcat([]any{mh, lc, nlists, strtab, "TRAILING_GARBAGE"})
	msyms := xalMachoExtSyms(mobj)
	cstr := alCat(bytesU32(16), "_ok_long_sym")
	csymBad := bytesConcat([]any{bytesU32(0), bytesU32(2), bytesU32(0), xalBytesOf([]any{1, 0, 0, 0, 2, 0})})
	csymOk := bytesConcat([]any{bytesU32(0), bytesU32(4), bytesU32(0), xalBytesOf([]any{1, 0, 0, 0, 2, 0})})
	cobj := bytesConcat(
		[]any{
			xalBytesOf([]any{100, 134, 1, 0}),
			xalZeros(4),
			bytesU32(20),
			bytesU32(2),
			xalZeros(4),
			csymBad,
			csymOk,
			cstr,
			"JUNK",
		},
	)
	csyms := xalCoffExtSymsLoop(cobj, 20, 2, 56, 72, 0, nil)
	badXao7Oob := bytesConcat(
		[]any{
			"XAO7",
			xalZeros(4),
			bytesU32(1),
			xalZeros(44),
			bytesU32(16),
			xalZeros(28),
			bytesU32(4294967295),
		},
	)
	badXao8Oob := bytesConcat(
		[]any{
			"XAO8",
			xalZeros(4),
			bytesU32(1),
			xalZeros(44),
			bytesU32(16),
			xalZeros(36),
			bytesU32(4294967295),
		},
	)
	x7Err := func() any {
		_, e := xalDecodeXao2Safe(badXao7Oob)
		return e
	}()
	x8Err := func() any {
		_, e := xalDecodeXao2Safe(badXao8Oob)
		return e
	}()
	mbRec := bytesConcat([]any{bytesU32(1), bytesByte(15), bytesByte(1), xalBytesOf([]any{0, 0}), xalZeros(8)})
	mbNlists := xalRepeatChunk(mbRec, 512, nil)
	mbStr := alCat(bytesByte(0), xalRepeatChunk("AAAAAAAA", 256, nil))
	mbLc := bytesConcat(
		[]any{
			bytesU32(2),
			bytesU32(24),
			bytesU32(56),
			bytesU32(512),
			bytesU32(alWrap((56 + alLen(mbNlists)))),
			bytesU32(alLen(mbStr)),
		},
	)
	mbSyms := xalMachoExtSyms(bytesConcat([]any{mh, mbLc, mbNlists, mbStr}))
	cbRec := bytesConcat([]any{bytesU32(0), bytesU32(4), bytesU32(0), xalBytesOf([]any{1, 0, 0, 0, 2, 0})})
	cbSymsBin := xalRepeatChunk(cbRec, 512, nil)
	cbStr := alCat(bytesU32(2052), xalRepeatChunk("BBBBBBBB", 256, nil))
	cbObj := bytesConcat(
		[]any{
			xalBytesOf([]any{100, 134, 1, 0}),
			xalZeros(4),
			bytesU32(20),
			bytesU32(512),
			xalZeros(4),
			cbSymsBin,
			cbStr,
		},
	)
	cbSyms := xalCoffExtSymsLoop(cbObj, 20, 512, alWrap((20 + alLen(cbSymsBin))), alLen(cbObj), 0, nil)
	moNlists := xalStMakeMachoOverlapNlists(1, 257, nil)
	moLc := bytesConcat(
		[]any{
			bytesU32(2),
			bytesU32(24),
			bytesU32(56),
			bytesU32(256),
			bytesU32(alWrap((56 + alLen(moNlists)))),
			bytesU32(alLen(mbStr)),
		},
	)
	moSyms := xalMachoExtSyms(bytesConcat([]any{mh, moLc, moNlists, mbStr}))
	if (func() any {
		_, e := xalDecodeXao2Safe(badExpTrunc)
		return e
	}() == nil) {
		return "Hostile truncated XAO7 exports accepted"
	} else if (func() any {
		_, e := xalDecodeXao2Safe(badExpClo)
		return e
	}() == nil) {
		return "Hostile OOB XAO7 export closure accepted"
	} else if (func() any {
		_, e := xalDecodeXao2Safe(badExpCstr)
		return e
	}() == nil) {
		return "Hostile OOB XAO7 export cstring accepted"
	} else if (func() any {
		_, e := xalDecodeXao2Safe(badRelLoc)
		return e
	}() == nil) {
		return "Hostile OOB XAO7 local reloc target accepted"
	} else if (func() any {
		_, e := xalDecodeXao2Safe(badRelExt)
		return e
	}() == nil) {
		return "Hostile OOB XAO7 ext reloc index accepted"
	} else if (func() any {
		_, e := xalDecodeXao2Safe(badCrelOff)
		return e
	}() == nil) {
		return "Hostile OOB XAO7 crel patch site accepted"
	} else if (!(stringp(x7Err) && (stringFind(x7Err, "payload length mismatch", 0) >= 0))) {
		return alCat("Hostile XAO7 OOB rel_syms gave wrong error: ", alStr(x7Err))
	} else if (!(stringp(x8Err) && (stringFind(x8Err, "payload length mismatch", 0) >= 0))) {
		return alCat("Hostile XAO8 OOB rel_syms gave wrong error: ", alStr(x8Err))
	} else if (!((xalListLen(mbSyms) == 1) && (alLen(alHead(mbSyms)) == 2048))) {
		return "Mach-O duplicate strx symtab bomb did not deduplicate to 1 symbol"
	} else if (!((xalListLen(cbSyms) == 1) && (alLen(alHead(cbSyms)) == 2048))) {
		return "COFF duplicate strtab-offset symtab bomb did not deduplicate to 1 symbol"
	} else if (xalListLen(moSyms) > 48) {
		return "Mach-O overlapping-suffix symtab bomb exceeded O(N) byte cap"
	} else if (!(xalListLen(msyms) == 512)) {
		return "Mach-O ext sym sort/dedup count mismatch"
	} else if (!(alEqual(alHead(msyms), "_s1"))) {
		return "Mach-O ext sym sort order mismatch"
	} else if (!(alEqual(csyms, []any{"_ok_long_sym"}))) {
		return "COFF ext-syms failed strtab boundary/header-offset check"
	} else {
		return nil
	}
}

// Build Mach-O nlist_64 records with distinct strx offsets k..lim-1 for overlapping-suffix OOM-cap testing.
// local
func xalStMakeMachoOverlapNlists(k int64, lim int64, acc XalStrlist) string {
	if (k >= lim) {
		return bytesConcat(reverse(acc))
	} else {
		rec := bytesConcat([]any{bytesU32(k), bytesByte(15), bytesByte(1), xalBytesOf([]any{0, 0}), xalZeros(8)})
		return xalStMakeMachoOverlapNlists(alWrap((k + 1)), lim, alCons(rec, acc))
	}
}

// Run all AArch64, init-freeze-top, and XAO7/BTBL linker self-test suites in sequence.
// !caps: (!fs !exec !actors !try)
func xalStA64Tests() any {
	return alOr(
		xalStRelocSliceBias(),
		func() any {
			return alOr(
				xalStBtblFraming(),
				func() any {
					return alOr(
						xalStXao7HostileDecode(),
						func() any {
							return alOr(
								xalStInitFreezeTopOrder(),
								func() any {
									return alOr(
										xalStA64Xao6AndParse(),
										func() any {
											return alOr(
												xalStA64LinkAndRelocs(),
												func() any {
													return alOr(
														xalStA64VeneerAndGuards(),
														func() any {
															return alOr(xalStA64FwdVeneerAndGuards(), func() any { return xalStBtblAndXao7() })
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

// Write fixture units and return a manifest in source order.
// !caps: (!io !fs)
func xalStXifWriteUnits(td string, sources XalStrlist, i int64, paths XalStrlist) XalStrlist {
	if (sources == nil) {
		return reverse(paths)
	} else {
		path := xalPathJoin(td, alCat("unit-", alStr(i), ".aln"))
		_w := bytesWriteFile(alHead(sources), path, 384)
		return xalStXifWriteUnits(td, alTail(sources), alWrap((i + 1)), alCons(alCat(path, "\n"), paths))
	}
}

// Run one manifest through each target and check the value `main` prints or the specific build error. An
// aarch64-linux binary runs under `qemu`; with `qemu` "" it is only built (the caller reports the run as [SKIP]).
// !caps: (!io !fs !exec !actors !try)
func xalStXifBackends(td string, comp string, man string, targets XalStrlist, want string, bad bool, qemu string) any {
	if (targets == nil) {
		return nil
	} else {
		target := alHead(targets)
		a64 := alEqual(target, "aarch64-linux")
		out := xalPathJoin(td, alCat(target, ".elf"))
		cache := xalPathJoin(td, alCat("cache-", target))
		_, err := xalBuildManifestTarget(man, out, comp, cache, alCons(0, 180224), target)
		problem := func() any {
			if alTruthy(bad) {
				if (alTruthy(err) && (stringFind(err, want, 0) >= 0)) {
					return nil
				} else {
					return alCat("expected ", want, ", got ", alOr(err, func() any { return "success" }))
				}
			} else if alTruthy(err) {
				return err
			} else if (alTruthy(a64) && alEqual(qemu, "")) {
				return nil
			} else {
				r := sysExec(
					func() any { if alTruthy(a64) { return []any{qemu, out, "--call", "main"} }; return []any{out, "--call", "main"} }(),
					"",
				)
				if ((alHead(r) == 0) && alEqual(alHead(alTail(r)), alCat(want, "\n"))) {
					return nil
				} else {
					return alCat("expected ", want, ", got ", alHead(alTail(r)), nth(2, r))
				}
			}
		}()
		if alTruthy(problem) {
			return alCat(target, ": ", problem)
		} else {
			return xalStXifBackends(td, comp, man, alTail(targets), want, bad, qemu)
		}
	}
}

// Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on `targets` (AArch64 runs under `qemu`).
// !caps: (!io !fs !exec !actors !try)
func xalStXifBuildOn(comp string, label string, sources XalStrlist, want string, bad bool, targets XalStrlist, qemu string) any {
	td, tempErr := xalMktempDir("xa_xif_test")
	if alTruthy(tempErr) {
		return tempErr
	} else {
		man := xalPathJoin(td, "test.manifest")
		paths := xalStXifWriteUnits(td, sources, 0, nil)
		_w := bytesWriteFile(bytesConcat(paths), man, 384)
		problem := xalStXifBackends(td, comp, man, targets, want, bad, qemu)
		xalRmTempDir(td)
		if alTruthy(problem) {
			return alCat(label, ": ", problem)
		} else {
			return nil
		}
	}
}

// Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on x86-64 AIR.
// !caps: (!io !fs !exec !actors !try)
func xalStXifBuild(comp string, label string, sources XalStrlist, want string, bad bool) any {
	return xalStXifBuildOn(comp, label, sources, want, bad, []any{"x86_64-linux"}, "")
}

// First executable regular file `nm` in `dirs` (the system bin dirs `sys-exec` resolves bare names in), or "".
// !caps: (!fs-ro !try)
func xalStWhichIn(nm string, dirs XalStrlist) string {
	if (dirs == nil) {
		return ""
	} else {
		p := alCat(alHead(dirs), "/", nm)
		st := xalStatQuiet(p)
		if (alTruthy(xalRegStatP(st)) && (!((nth(2, st) & 73) == 0))) {
			return p
		} else {
			return xalStWhichIn(nm, alTail(dirs))
		}
	}
}

// Probe `$HOME/.local/bin/<nm>` for an optional tool only when it and that directory are owned by the user and not
// group- (unless the user's own group) or world-writable; "" otherwise.
// !caps: !exec
func xalStWhichLocal(nm string) string {
	shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac"
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", nm}, "")
	if (alHead(ex) == 0) {
		return alHead(alTail(ex))
	} else {
		return ""
	}
}

// Absolute path of optional tool `nm` in the system bin dirs, else a safe `$HOME/.local/bin` entry; "" when absent.
// !caps: (!fs-ro !exec !try)
func xalStWhich(nm string) string {
	p := xalStWhichIn(nm, []any{"/usr/bin", "/bin", "/usr/local/bin"})
	if alEqual(p, "") {
		return xalStWhichLocal(nm)
	} else {
		return p
	}
}

// Locate qemu-aarch64 (else qemu-aarch64-static) to run the AArch64 XIF self-test binaries; "" when absent.
// !caps: (!fs-ro !exec !try)
func xalStFindQemu() string {
	q := xalStWhich("qemu-aarch64")
	if alEqual(q, "") {
		return xalStWhich("qemu-aarch64-static")
	} else {
		return q
	}
}

// Cover provisional fields, late Wave-2 activation, reserved twin defs/structs/ADTs/macros, and module flattening.
// !caps: (!io !fs !exec !actors !try)
func xalStXifResolution(comp string) any {
	return alOr(
		xalStXifBuild(
			comp,
			"cross-unit fields",
			[]any{
				"(type (Id a) a) (struct (Box a) (val a)) (data (Opt a) None (Some (val a)))",
				"(struct Pt (x (Id f64))) (struct Hold (b (Box i64))) (data Wrap (W (x (Opt i64))) Empty)\n         (def mk () (list (pt-x (make-pt 1.5)) (box-val (hold-b (make-hold (make-box 42))))))\n         (def wrap () -> Wrap (W (Some 24)))",
				"(def main () (list (mk) (match (wrap) ((W (Some n)) n) (_ 0))))",
			},
			"((1.5 42) 24)",
			nil,
		),
		func() any {
			return alOr(
				xalStXifBuild(
					comp,
					"undefined generic field",
					[]any{"(struct Hold (b (Missing i64)))", "(def main () 42)"},
					"unknown parameterized type missing",
					true,
				),
				func() any {
					return alOr(
						xalStXifBuild(
							comp,
							"wrong sibling type arity",
							[]any{"(struct (Box a) (val a))", "(struct Hold (b (Box i64 str))) (def main () 42)"},
							"Type box expects 1 type argument, got 2",
							true,
						),
						func() any {
							return alOr(
								xalStXifBuild(
									comp,
									"caller-owned Wave-2 alias",
									[]any{
										"(def get-k ((m MyMap)) -> i64 (map-get-or m \"k\" 0))",
										"(type MyMap (map str i64)) (def dyn-list () -> any (list 42))\n         (def take-str ((s str)) -> i64 (string-length s))\n         (def main () -> i64\n           (let ((xs (dyn-list)) (n (get-k (map \"k\" 7))))\n             (+ n (if (and (pairp xs) (stringp (car xs))) (take-str (car xs)) 0))))",
									},
									"7",
									nil,
								),
								func() any {
									return alOr(
										xalStXifBuild(
											comp,
											"reserved parser twin",
											[]any{"(def xa-std-parse-lisp-try (s) nil)", "(def main () 42)"},
											"Reserved internal name: xa-std-parse-lisp-try",
											true,
										),
										func() any {
											return alOr(
												xalStXifBuild(
													comp,
													"reserved parser twin via data",
													[]any{
														"(data Fake (xa-std-parse-lisp-try (x any)))",
														"(def main () !try (xa-std-parse-lisp-try \"(+ 1 2)\"))",
													},
													"Reserved internal name: xa-std-parse-lisp-try",
													true,
												),
												func() any {
													return alOr(
														xalStXifBuild(
															comp,
															"reserved pvec len via data",
															[]any{"(data Fake (xa-pvec-len (x any)))", "(def main () (xa-pvec-len (pvec-empty)))"},
															"Reserved internal name: xa-pvec-len",
															true,
														),
														func() any {
															return alOr(
																xalStXifBuild(
																	comp,
																	"reserved pvec pred via struct",
																	[]any{"(struct xa-pvec-ok (v i64))", "(def main () (xa-pvec-ok-p (pvec-empty)))"},
																	"Reserved internal name: xa-pvec-ok-p",
																	true,
																),
																func() any {
																	return alOr(
																		xalStXifBuild(
																			comp,
																			"reserved pvec acc via struct",
																			[]any{"(struct xa-pvec (len i64) (ref i64))", "(def main () (xa-pvec-len (pvec-empty)))"},
																			"Reserved internal name: xa-pvec-len",
																			true,
																		),
																		func() any {
																			return alOr(
																				xalStXifBuild(
																					comp,
																					"reserved parser acc via struct",
																					[]any{
																						"(struct xa-std-parse-lisp (try i64))",
																						"(def main () (xa-std-parse-lisp-try \"(+ 1 2)\"))",
																					},
																					"Reserved internal name: xa-std-parse-lisp-try",
																					true,
																				),
																				func() any {
																					return alOr(
																						xalStXifBuild(
																							comp,
																							"reserved pvec len via defmacro",
																							[]any{"(defmacro xa-pvec-len (x) 999)", "(def main () (xa-pvec-len (pvec-empty)))"},
																							"reserved name",
																							true,
																						),
																						func() any {
																							return alOr(
																								xalStXifBuild(
																									comp,
																									"cross-unit macro with mixed-case head",
																									[]any{"(DeFmAcRo inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"},
																									"42",
																									nil,
																								),
																								func() any {
																									return alOr(
																										xalStXifBuild(
																											comp,
																											"cross-unit macro with escaped head",
																											[]any{"(|def\\macro| inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"},
																											"42",
																											nil,
																										),
																										func() any {
																											return alOr(
																												xalStXifBuild(
																													comp,
																													"module field and macro prelude",
																													[]any{
																														"(type Real f64)",
																														"(module gm (export Wrap make-wrap wrap-x) (struct Wrap (x Real)))",
																														"(defmacro real-value () 3.5) (def main () (gm/wrap-x (gm/make-wrap (real-value))))",
																													},
																													"3.5",
																													nil,
																												),
																												func() any {
																													return alOr(
																														xalStXifBuild(
																															comp,
																															"module field with outer type and sibling import",
																															[]any{
																																"(type Real f64)",
																																"(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x Real)) (def call-a () (wrap-real)))",
																																"(def main () (list (b/wrap-x (b/make-wrap 2.5)) (b/call-a)))",
																															},
																															"(2.5 99)",
																															nil,
																														),
																														func() any {
																															return alOr(
																																xalStXifBuild(
																																	comp,
																																	"genuine 2-field module import collision still rejected",
																																	[]any{
																																		"(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x real)) (def call-a () (wrap-real)))",
																																		"(def main () (list (b/wrap-x (b/make-wrap 2.5 1)) (b/call-a)))",
																																	},
																																	"conflicts with local definition in b",
																																	true,
																																),
																																func() any {
																																	return alOr(
																																		xalStXifBuild(
																																			comp,
																																			"cross-unit effect-poly direct effectful fn arg",
																																			[]any{
																																				"(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
																																				"(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
																																				"(def main () -> i64 !io (mh/apply1 mio/bump-io 41))",
																																			},
																																			"42",
																																			nil,
																																		),
																																		func() any {
																																			return alOr(
																																				xalStXifBuild(
																																					comp,
																																					"cross-unit effect-poly missing caller cap rejected",
																																					[]any{
																																						"(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
																																						"(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
																																						"(def main () -> i64 (mh/apply1 mio/bump-io 41))",
																																					},
																																					"requires !io",
																																					true,
																																				),
																																				func() any {
																																					return alOr(
																																						xalStXifBuild(
																																							comp,
																																							"untyped cross-unit multiple values",
																																							[]any{
																																								"(def two () (values 1 2)) (def three (x) (if (> x 0) (values x (+ x 1) (+ x 2)) (values 0 0 0)))\n         (def spin-a (n) (if (= n 0) 'done (spin-b (- n 1))))",
																																								"(def fwd () (two)) (def spin-b (n) (spin-a n))",
																																								"(def main () (list (bind (x y) (two) (list x y)) (bind (x y) (fwd) (list x y)) (bind (a b c) (three 5) (list a b c))\n           (spin-a 1000000)))",
																																							},
																																							"((1 2) (1 2) (5 6 7) done)",
																																							nil,
																																						),
																																						func() any {
																																							return alOr(
																																								xalStXifBuild(
																																									comp,
																																									"cross-unit &rest packing (bare and typed, direct and apply)",
																																									[]any{
																																										"(def g (a &rest xs) (list a xs))\n         (def u1-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))",
																																										"(def fwd (q) (g q 20 30))",
																																										"(def main () (list (g 10 20) (u1-sum 10 1 2 3) (fwd 10) (apply g 10 (list 1 2)) (g 10)))",
																																									},
																																									"((10 (20)) 13 (10 (20 30)) (10 (1 2)) (10 nil))",
																																									nil,
																																								),
																																								func() any {
																																									return alOr(
																																										xalStXifBuild(
																																											comp,
																																											"private defmacro with cross-unit module import",
																																											[]any{
																																												"(module m1 (export f) (def f () -> i64 42))",
																																												"(module m2 (export g) (import m1 :as m1) (defmacro id (x) x) (def g () -> i64 (id (m1/f))))",
																																												"(import m2 :as m2) (def main () -> i64 (m2/g))",
																																											},
																																											"42",
																																											nil,
																																										),
																																										func() any {
																																											return alOr(
																																												xalStXifBuild(
																																													comp,
																																													"private defmacro with unqualified cross-unit import",
																																													[]any{
																																														"(module m1 (export f) (def f () -> i64 40))",
																																														"(module m2 (export g) (import m1) (defmacro add2 (x) `(+ ,x 2)) (def g () -> i64 (add2 (f))))",
																																														"(import m2 :as m2) (def main () -> i64 (m2/g))",
																																													},
																																													"42",
																																													nil,
																																												),
																																												func() any {
																																													return alOr(
																																														xalStXifBuild(
																																															comp,
																																															"private defmacro calling imported sibling pure helper",
																																															[]any{
																																																"(module mh (export mk) (def- bump ((n i64)) -> i64 (+ n 2)) (def mk ((n i64)) -> i64 (bump n)))",
																																																"(module m2 (export g) (import mh :as h) (def- w ((n i64)) -> i64 (h/mk n)) (defmacro gen () (w 40)) (def g () -> i64 (gen)))",
																																																"(import m2 :as m2) (def main () -> i64 (m2/g))",
																																															},
																																															"42",
																																															nil,
																																														),
																																														func() any {
																																															return xalStXifBuild(
																																																comp,
																																																"chained private-macro helper called by needed sibling private macro",
																																																[]any{
																																																	"(module ma (export mk) (defmacro twice (x) `(* 2 ,x)) (def mk ((n i64)) -> i64 (twice n)))",
																																																	"(module mb (export g em) (import ma :as a) (defmacro gen () (a/mk 21)) (defmacro em () 0) (def g () -> i64 (gen)))",
																																																	"(import mb :as b) (def main () -> i64 (+ (b/em) (b/g)))",
																																																},
																																																"42",
																																																nil,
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

// Wave-T9C across real units: a unit declaring `(trait ...)` and `(impl ...)` publishes `__xa_trait_meta` and
// `__xa_impl_meta` in its XIF1 interface, so a sibling that declares neither resolves trait-method calls and
// constrained generics against it and links and runs; whole-program impl coherence rejects one `(trait, type)` or
// one `(trait, constructor)` blanket impl provided by two units, while two types stay legal.
// !caps: (!io !fs !exec !actors !try)
func xalStXifT9cCrossUnit(comp string) any {
	traitU := "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n"
	implI64 := "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n"
	bimplL := "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (- (len x) (len y))))\n"
	implStr := "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y))))\n"
	return alOr(
		xalStXifBuild(
			comp,
			"cross-unit trait call and constrained generic",
			[]any{
				alCat(traitU, implI64),
				alCat("(def (mx (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n", "(def main () -> (list i64) (list (cmp 9 2) (mx 3 8)))\n"),
			},
			"(7 8)",
			nil,
		),
		func() any {
			return alOr(
				xalStXifBuild(
					comp,
					"cross-unit effect-polymorphic constrained generic",
					[]any{
						alCat(traitU, implI64),
						alCat("(def (mx (a Ord) !e) ((x a) (y a)) -> a !e (if (> (cmp x y) 0) x y))\n", "(def main () -> i64 (mx 7 3))\n"),
					},
					"7",
					nil,
				),
				func() any {
					return alOr(
						xalStXifBuild(
							comp,
							"one trait implemented for two types across units",
							[]any{
								traitU,
								implI64,
								implStr,
								"(def main () -> (list i64) (list (cmp 9 2) (cmp \"abc\" \"d\")))\n",
							},
							"(7 2)",
							nil,
						),
						func() any {
							return alOr(
								xalStXifBuild(
									comp,
									"duplicate cross-unit impl rejected",
									[]any{
										traitU,
										"(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 111))\n",
										"(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 999))\n",
										"(def main () -> i64 (cmp 1 2))\n",
									},
									"duplicate impl of trait",
									true,
								),
								func() any {
									return xalStXifBuild(
										comp,
										"duplicate cross-unit blanket impl rejected",
										[]any{
											alCat(traitU, implI64, bimplL, "(def h1 () -> i64 (cmp (list 1) (list 2)))\n"),
											alCat(bimplL, "(def main () -> i64 (+ (h1) (cmp (list 3) (list 4))))\n"),
										},
										"duplicate impl of trait",
										true,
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

// Whole-program ADT tag bases across units on x86-64 AIR and aarch64-linux (run under `qemu`, built only when ""):
// taa/tguh share hash slot 23117, tab/tgui slot 23118 and tac slot 23119, so later units' isolated bases are pinned to
// the whole-program ones and sibling metas must carry the pinned bases when a pinned unit is refined or compiled.
// !caps: (!io !fs !exec !actors !try)
func xalStXifAdtBases(comp string, qemu string) any {
	tgts := []any{"x86_64-linux", "aarch64-linux"}
	return alOr(
		xalStXifBuildOn(
			comp,
			"whole-program ADT tag bases across colliding units",
			[]any{
				"(data Taa (A1) (A2 (x i64)))",
				"(data Tguh (G1) (G2 (y i64))) (def mk-g2 (n) (G2 n)) (def tg (v) (match v ((G1) 'g1) ((G2 y) (list 'g2 y)) (_ 'other)))",
				"(def ta (v) (match v ((A1) 'a1) ((A2 x) (list 'a2 x)) (_ 'other))) (data Tab (B1) (B2 (z i64)))",
				"(def main () (list (A2 1) (mk-g2 2) (B2 3) (ta (mk-g2 4)) (tg (A2 5)) (tg (B2 6)) (taa-p (mk-g2 7)) (tab-p (B2 8))))",
			},
			"(#(1480489 1) #(1480553 2) #(1480617 3) other other other nil t)",
			nil,
			tgts,
			qemu,
		),
		func() any {
			return alOr(
				xalStXifBuildOn(
					comp,
					"pinned ADT field naming a sibling isolated at its pinned base",
					[]any{
						"(data Taa (A1) (A2 (x i64)))",
						"(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
						"(data Tab (B1) (B2 (z i64)))",
						"(def main () (list (A2 1) (G2 (B2 2)) (B2 3) (tg (G2 (B1))) (tg (B2 4)) (taa-p (G1)) (tguh-p (B1)) (tab-p (G2 (B1)))\n             (match (G2 (B2 5)) ((G2 (B2 z)) z) (_ 0))))",
					},
					"(#(1480489 1) #(1480553 #(1480617 2)) #(1480617 3) (g2 t) other nil nil nil 5)",
					nil,
					tgts,
					qemu,
				),
				func() any {
					return alOr(
						xalStXifBuildOn(
							comp,
							"pinned ADT field naming a generic sibling",
							[]any{
								"(data Taa (A1) (A2 (x i64)))",
								"(data Tguh (G1) (G2 (b (Tab i64)))) (def tg ((v Tguh)) (match v ((G1) 'g1) ((G2 (B2 z)) (list 'g2 z)) ((G2 b) (list 'g2b (tab-p b)))))",
								"(data (Tab a) (B1) (B2 (z a)))",
								"(def main () (list (G2 (B2 2)) (B2 3) (tg (G2 (B2 4))) (tg (G2 (B1))) (tg (G1)) (tab-p (G1)) (tguh-p (B1)) (taa-p (G1))))",
							},
							"(#(1480553 #(1480617 2)) #(1480617 3) (g2 4) (g2b t) g1 nil nil nil)",
							nil,
							tgts,
							qemu,
						),
						func() any {
							return alOr(
								xalStXifBuildOn(
									comp,
									"pinned ADT fields naming two siblings isolated at one base",
									[]any{
										"(data Taa (A1) (A2 (x i64)))",
										"(data Tguh (G1) (G2 (y i64)))",
										"(data Tab (B1 (a Taa) (g Tguh)) (B2)) (def tb (v) (match v ((B1 a g) (list (taa-p a) (tguh-p g) (tguh-p a))) ((B2) 'b2) (_ 'other)))",
										"(def main () (list (A2 1) (G2 2) (B1 (A1) (G2 3)) (tb (B1 (A2 4) (G1))) (tb (G2 5)) (tb (B2)) (taa-p (G1)) (tguh-p (A1))\n             (match (B1 (A2 6) (G2 7)) ((B1 (A2 x) (G2 y)) (list x y)) (_ 0))))",
									},
									"(#(1480489 1) #(1480553 2) #(1480616 #(1480488) #(1480553 3)) (t t nil) other b2 nil nil (6 7))",
									nil,
									tgts,
									qemu,
								),
								func() any {
									return xalStXifBuildOn(
										comp,
										"mutual and chained colliding ADTs across units",
										[]any{
											"(data Taa (A1) (A2 (i Tgui)))",
											"(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
											"(data Tab (B1) (B2 (g Tguh)) (B3 (c Tac)))\n           (def tb (v) (match v ((B1) 'b1) ((B2 g) (list 'b2 (tguh-p g))) ((B3 c) (list 'b3 (tac-p c))) (_ 'other)))",
											"(data Tac (C1 (a Taa)) (C2))",
											"(data Tgui (I1) (I2 (c Tac))) (def ti (v) (match v ((I1) 'i1) ((I2 c) (list 'i2 (tac-p c))) (_ 'other)))",
											"(def main () (list (A2 (I2 (C2))) (G2 (B2 (G1))) (B3 (C1 (A1))) (I1) (tg (B1)) (tg (G2 (B3 (C2)))) (tb (G2 (B1)))\n             (tb (B2 (G1))) (tb (B3 (C2))) (ti (C2)) (ti (I2 (C1 (A1)))) (taa-p (I1)) (tab-p (G1)) (tac-p (I1)) (tgui-p (B1))\n             (match (A2 (I2 (C1 (A2 (I1))))) ((A2 (I2 (C1 (A2 (I1))))) 'deep) (_ 'flat))))",
										},
										"(#(1480489 #(1480745 #(1480681))) #(1480553 #(1480617 #(1480552))) #(1480618 #(1480680 #(1480488))) #(1480744) other (g2 t) other (b2 t) (b3 t) other (i2 t) nil nil nil nil deep)",
										nil,
										tgts,
										qemu,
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

// Reject -0 on unsigned CLI flags (--workers, --bss-size) and fail closed without blocking on FIFO/ELOOP/dir manifests and sources.
// local
// !caps: (!fs !exec !try)
func xalStHostileCliIo() *string {
	ew0 := xalErrOf(xalParseCli([]any{"--workers", "-0"}, xalDefaultCliOpts()))
	eb0 := xalErrOf(xalParseCli([]any{"--bss-size", "-0"}, xalDefaultCliOpts()))
	if ((ew0 == nil) || (eb0 == nil)) {
		return "CLI accepted -0 for --workers or --bss-size"
	} else {
		td, terr := xalMktempDir("xa_hostile_io")
		if alTruthy(terr) {
			return terr
		} else {
			fifo := xalPathJoin(td, "p.fifo")
			eloop := xalPathJoin(td, "loop")
			subd := xalPathJoin(td, "subd")
			manF := xalPathJoin(td, "fifo_entry.manifest")
			manD := xalPathJoin(td, "dir_entry.manifest")
			_mk := sysExec([]any{"mkfifo", fifo}, "")
			_ln := sysExec([]any{"ln", "-s", eloop, eloop}, "")
			_md := sysMkdir(subd)
			_wf := bytesWriteFile(alCat(fifo, "\n"), manF, 384)
			_wd := bytesWriteFile(alCat(subd, "\n"), manD, 384)
			rFifoIn := xalReadInput(fifo)
			rFifoReg := xalReadRegular(fifo)
			rEloopIn := xalReadInput(eloop)
			eMf := xalErrOf(xalReadManifest(fifo))
			eMe := xalErrOf(xalReadManifest(eloop))
			eMd := xalErrOf(xalReadManifest(subd))
			eEf := xalErrOf(xalReadManifest(manF))
			eEd := xalErrOf(xalReadManifest(manD))
			xalRmTempDir(td)
			if ((rFifoIn == nil) &&
				(rFifoReg == nil) &&
				(rEloopIn == nil) &&
				alTruthy(eMf) &&
				alTruthy(eMe) &&
				alTruthy(eMd) &&
				alTruthy(eEf) &&
				alTruthy(eEd)) {
				return nil
			} else {
				return "FIFO/ELOOP/dir hostile manifest or source read unexpectedly succeeded"
			}
		}
	}
}

// Reject malformed/wraparound XAO1 directives, invalid XAO7 headers, malformed XIF1 meta/sig/trigger lines, and non-converging refinement.
// !caps: (!io !fs !exec !actors !try)
func xalStR16Malformed() any {
	e1 := xalErrOf(xalParseXao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -1 foo\nEND\n"))
	e2 := xalErrOf(xalParseXao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 4294967296 foo\nEND\n"))
	e3 := xalErrOf(xalParseXao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -4294967296 foo\nEND\n"))
	e4 := xalErrOf(xalParseXao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 2 foo\nEND\n"))
	e5 := xalErrOf(xalParseXao1("XAO1 o1_\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_REL64 4294967296 foo\nEND\n"))
	e6 := xalErrOf(xalParseXao1("XAO1 o1_\nXAO1 o2_\nEND\n"))
	e7 := xalErrOf(xalParseXao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\nTEXT_REL_A64_ABS64 1 foo\nEND\n"))
	e8 := xalErrOf(xalParseXao1("XAO1 o1_\nCDATA_LEN 32\nCDATA_HEX 0000000000000000000000000000000000000000000000000000000000000000\nEXPORT f @cdata+0 @cdata+16 -1\nEND\n"))
	e9 := xalErrOf(xalParseXao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 0100009021000091\nTEXT_REL_A64_ADR21 4 foo\nEND\n"))
	ex1 := xalErrOf(xalDecodeXao2Safe(alCat("XAO7", xalZeros(88))))
	ex2 := xalErrOf(xalDecodeXao2Safe(bytesConcat([]any{"XAO7", bytesU32(32), bytesU32(3), xalZeros(80), "o1_"})))
	ex3 := xalErrOf(xalDecodeXao2Safe(bytesConcat([]any{"XAO7", bytesU32(16), bytesU32(3), bytesU32(0), bytesU32(5), xalZeros(72), "o1_12345"})))
	ei1 := xalErrOf(xalXifParse("XIF1\nM (__xa_struct_meta)\n"))
	ei2 := xalErrOf(xalXifParse("XIF1\nM (__xa_data_meta)\n"))
	ei3 := xalErrOf(xalXifParse("XIF1\nM (__xa_mod_meta \"m\" (123) () () ())\n"))
	ei4 := xalErrOf(xalXifParse("XIF1\nS f 1 (def f (x . y) nil)\n"))
	ei5 := xalErrOf(xalXifParse("XIF1\nS f 99 (def f (x) nil)\n"))
	ei6 := xalErrOf(xalXifParse("XIF1\nT a\nT b\n"))
	ei7 := xalErrOf(xalXifParse("XIF1\nM (__xa_data_base \"m0/s\")\n"))
	ei8 := xalErrOf(xalXifParse("XIF1\nM (__xa_data_base \"m0/s\" 1001)\n"))
	ei9 := xalErrOf(xalXifParse("XIF1\nM (__xa_data_base \"\" 1000)\n"))
	efp := xalErrOf(
		xalXifRefineFp(
			4,
			4,
			map[any]any{},
			map[any]any{},
			[]any{},
			nil,
			nil,
			nil,
			nil,
			nil,
			"",
			"",
			"",
			"",
			nil,
			map[any]any{},
			1,
		),
	)
	if (alTruthy(e1) &&
		alTruthy(e2) &&
		alTruthy(e3) &&
		alTruthy(e4) &&
		alTruthy(e5) &&
		alTruthy(e6) &&
		alTruthy(e7) &&
		alTruthy(e8) &&
		alTruthy(e9) &&
		alTruthy(ex1) &&
		alTruthy(ex2) &&
		alTruthy(ex3) &&
		alTruthy(ei1) &&
		alTruthy(ei2) &&
		alTruthy(ei3) &&
		alTruthy(ei4) &&
		alTruthy(ei5) &&
		alTruthy(ei6) &&
		alTruthy(ei7) &&
		alTruthy(ei8) &&
		alTruthy(ei9) &&
		alTruthy(efp) &&
		(stringFind(efp, "did not converge", 0) >= 0)) {
		return xalStHostileCliIo()
	} else {
		return "malformed XAO1/XAO7/XIF1/refine-cap check unexpectedly succeeded"
	}
}

// Build the `m0..m<hops-1>` module-alias chain units followed by `mw` (`(struct W (x T<hops-1>))`) and `main-src`.
func xalStR18AliasChainLoop(i int64, hops int64, mainSrc string, acc XalStrlist) XalStrlist {
	if (i >= hops) {
		lastI := alStr(alWrap((hops - 1)))
		mw := bytesConcat([]any{"(module mw (export W make-w w-x w-p) (import m", lastI, ") (struct W (x T", lastI, ")))"})
		return reverse(alCons(mainSrc, alCons(mw, acc)))
	} else {
		si := alStr(i)
		u := func() any {
			if (i == 0) {
				return "(module m0 (export T0) (type T0 f64))"
			} else {
				sp := alStr(alWrap((i - 1)))
				return bytesConcat([]any{"(module m", si, " (export T", si, ") (import m", sp, ") (type T", si, " T", sp, "))"})
			}
		}()
		return xalStR18AliasChainLoop(alWrap((i + 1)), hops, mainSrc, alCons(u, acc))
	}
}

// Construct a multi-unit manifest with a `hops`-long cross-unit module alias chain feeding `(struct W (x T<hops-1>))`.
func xalStR18AliasChain(hops int64, mainSrc string) XalStrlist {
	return xalStR18AliasChainLoop(0, hops, mainSrc, nil)
}

// Round-16/18 cross-unit XAO/XIF1 self-tests on x86-64 AIR and aarch64-linux: cross-unit module imports (diamond, cyclic,
// 3/9/12-hop alias chains, ADT match, defmacro), duplicate module rejection, module privacy + opaque types + colliding
// private ADT tag-base allocation, and concrete effect-annotated fn params + funcall/apply eta-wrapping.
// !caps: (!io !fs !exec !actors !try)
func xalStR16XaoChecks(comp string, qemu string) any {
	tgts := []any{"x86_64-linux", "aarch64-linux"}
	privU0 := "(module m0 (export leak leak2) (data Secret S1 S2) (def leak () -> any (S2)) (def leak2 () -> any (S1))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))"
	privU0Ar := "(module m0 (export leak leak2) (data Secret (S1 (a i64) (b i64)) (S2 (c i64))) (def leak () -> any (S2 99)) (def leak2 () -> any (S1 1 2))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))"
	nireU1 := "(data Nire Red Green)"
	clsU2 := "(def classify (c) (match c (Red 'red) (Green 'green) (_ 'other))) (def main () (list (classify (get-leak)) (classify (get-leak2)) (green-p (get-leak)) (nire-p (get-leak))))"
	return alOr(
		xalStR16Malformed(),
		func() any {
			return alOr(
				xalStXifBuildOn(
					comp,
					"r16 diamond cross-unit module import + raw-f64 struct",
					[]any{
						"(module base (export Real Pt make-pt pt-x pt-y pt-p) (type Real f64) (struct Pt (x Real) (y Real)))",
						"(module left (export add-x) (import base) (def add-x ((p Pt) (dx Real)) -> Real (f64+ (pt-x p) dx)))",
						"(module right (export add-y) (import base) (def add-y ((p Pt) (dy Real)) -> Real (f64+ (pt-y p) dy)))",
						"(import base) (import left) (import right)\n           (def main () (let ((p (make-pt 1.5 2.5)) (fake (vec '__struct_base/pt 1.5 2.5)))\n             (list (pt-p p) (pt-p fake) (add-x p 10.0) (add-y p 20.0) (match p ((Pt a b) (f64+ a b)) (_ -1.0)))))",
					},
					"(t nil 11.5 22.5 4.0)",
					nil,
					tgts,
					qemu,
				),
				func() any {
					return alOr(
						xalStXifBuildOn(
							comp,
							"r16 cyclic cross-unit module imports",
							[]any{
								"(module m0 (export even-p) (import m1) (def even-p ((n i64)) -> bool (if (= n 0) t (odd-p (- n 1)))))",
								"(module m1 (export odd-p) (import m0) (def odd-p ((n i64)) -> bool (if (= n 0) nil (even-p (- n 1)))))",
								"(import m0) (def main () (list (even-p 10) (even-p 11)))",
							},
							"(t nil)",
							nil,
							tgts,
							qemu,
						),
						func() any {
							return alOr(
								xalStXifBuildOn(
									comp,
									"r16 3-hop module alias chain + 1-field raw-f64 struct",
									[]any{
										"(module u0 (export Real) (type Real f64))",
										"(module m1 (export MyR) (import u0) (type MyR Real))",
										"(module m2 (export Wrap make-wrap wrap-x wrap-p) (import m1) (struct Wrap (x MyR)))",
										"(import m2) (def main () (let ((w (make-wrap 3.5)) (fake (vec '__struct_m2/wrap 3.5))) (list (wrap-p w) (wrap-p fake) (wrap-x w))))",
									},
									"(t nil 3.5)",
									nil,
									tgts,
									qemu,
								),
								func() any {
									return alOr(
										xalStXifBuildOn(
											comp,
											"r18 9-hop module alias chain + 1-field raw-f64 struct",
											xalStR18AliasChain(
												9,
												"(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))",
											),
											"(t nil 3.5)",
											nil,
											tgts,
											qemu,
										),
										func() any {
											return alOr(
												xalStXifBuildOn(
													comp,
													"r18 9-hop module alias chain rejects wrong 2-arg ctor call",
													xalStR18AliasChain(9, "(import mw) (def main () (make-w 3.5 9.25))"),
													"expects 1",
													true,
													tgts,
													qemu,
												),
												func() any {
													return alOr(
														xalStXifBuildOn(
															comp,
															"r18 9-hop module alias chain rejects wrong 2-field struct pattern",
															xalStR18AliasChain(
																9,
																"(import mw) (def main () (match (make-w 3.5) ((W a b) (list a b)) (_ nil)))",
															),
															"match: wrong arity for struct",
															true,
															tgts,
															qemu,
														),
														func() any {
															return alOr(
																xalStXifBuildOn(
																	comp,
																	"r18 12-hop module alias chain + 1-field raw-f64 struct",
																	xalStR18AliasChain(
																		12,
																		"(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))",
																	),
																	"(t nil 3.5)",
																	nil,
																	tgts,
																	qemu,
																),
																func() any {
																	return alOr(
																		xalStXifBuildOn(
																			comp,
																			"r16 cross-unit imported ADT + defmacro",
																			[]any{
																				"(module m0 (export Color Red Green Blue add2) (data Color Red Green Blue) (defmacro add2 (x) `(+ ,x 2)))",
																				"(import m0 :as c) (def main () (list (c/add2 40) (match (c/Red) (c/Red 1) (c/Green 2) (c/Blue 3))))",
																			},
																			"(42 1)",
																			nil,
																			tgts,
																			qemu,
																		),
																		func() any {
																			return alOr(
																				xalStXifBuildOn(
																					comp,
																					"r16 duplicate module across units rejected",
																					[]any{
																						"(module m (export f) (def f () 1))",
																						"(module m (export g) (def g () 2))",
																						"(def main () (+ (m/f) (m/g)))",
																					},
																					"duplicate module m",
																					true,
																					tgts,
																					qemu,
																				),
																				func() any {
																					return alOr(
																						xalStXifBuildOn(
																							comp,
																							"r16 module private struct ctor/accessor blocked",
																							[]any{
																								"(module m0 (export pub-fn) (struct Secret (x i64)) (def pub-fn () (secret-x (make-secret 42))))",
																								"(def main () (m0/secret-x (m0/make-secret 99)))",
																							},
																							"Unbound variable",
																							true,
																							tgts,
																							qemu,
																						),
																						func() any {
																							return alOr(
																								xalStXifBuildOn(
																									comp,
																									"r16 module private opaque struct pass-through ok",
																									[]any{
																										"(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
																										"(import m0) (def main () (read-op (mk-op 42)))",
																									},
																									"42",
																									nil,
																									tgts,
																									qemu,
																								),
																								func() any {
																									return alOr(
																										xalStXifBuildOn(
																											comp,
																											"r16 module private opaque struct external match blocked",
																											[]any{
																												"(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
																												"(def main () (match (m0/mk-op 42) ((m0/Secret x) x) (_ -1)))",
																											},
																											"unknown pattern head",
																											true,
																											tgts,
																											qemu,
																										),
																										func() any {
																											return alOr(
																												xalStXifBuildOn(
																													comp,
																													"r18 colliding private module ADT vs public ADT (private first, hash 46197)",
																													[]any{privU0, nireU1, clsU2},
																													"(other other nil nil)",
																													nil,
																													tgts,
																													qemu,
																												),
																												func() any {
																													return alOr(
																														xalStXifBuildOn(
																															comp,
																															"r18 colliding private module ADT vs public ADT (public first, private pinned)",
																															[]any{nireU1, privU0, clsU2},
																															"(other other nil nil)",
																															nil,
																															tgts,
																															qemu,
																														),
																														func() any {
																															return alOr(
																																xalStXifBuildOn(
																																	comp,
																																	"r18 colliding private module ADT vs public ADT (differing variant arities)",
																																	[]any{privU0Ar, nireU1, clsU2},
																																	"(other other nil nil)",
																																	nil,
																																	tgts,
																																	qemu,
																																),
																																func() any {
																																	return xalStXifBuildOn(
																																		comp,
																																		"r16 concrete effect fn param + alias + funcall/apply",
																																		[]any{
																																			"(type IoFn (fn (i64) i64 !io))",
																																			"(def run-io ((f IoFn) (x i64)) -> i64 !io (funcall f x))\n           (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x))",
																																			"(def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1))",
																																			"(def main () -> (list i64) !io (list (run-io bump-io 41) (funcall apply1 bump-io 41) (apply apply1 bump-io (list 41)) (funcall run-io bump-io 41)))",
																																		},
																																		"(42 42 42 42)",
																																		nil,
																																		tgts,
																																		qemu,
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
}

// Exercise real linker argv and require a fresh compile or cache hit in exactly the requested verification mode.
// local
// !caps: !exec
func xalStVerifyIrModes(argv XalStrlist, modes []bool, misses []int64) *string {
	if (modes == nil) {
		return nil
	} else {
		verified := alHead(modes)
		r := sysExec(
			func() any { if alTruthy(verified) { return append(argv, []any{"--verify-ir"}) }; return argv }(),
			"",
		)
		want := alCat("\"user_misses\": ", alStr(alHead(misses)), ",")
		if ((alHead(r) == 0) && (stringFind(alHead(alTail(r)), want, 0) >= 0)) {
			return xalStVerifyIrModes(argv, alTail(modes), alTail(misses))
		} else {
			return alCat("XAO --verify-ir cache mode=", alStr(verified), ": expected ", want, "\n", alHead(alTail(r)), nth(2, r))
		}
	}
}

// Check cold and warm cache isolation, including a first-class function from another unit, on both ISAs.
// local
// !caps: (!io !fs !exec !try)
func xalStVerifyIr(comp string) *string {
	td, err := xalMktempDir("xa_verify_ir")
	if alTruthy(err) {
		return err
	} else {
		man := xalPathJoin(td, "test.manifest")
		paths := xalStXifWriteUnits(
			td,
			[]any{
				alCat("(def bump ((x i64)) -> i64 (+ x 1)) (def through (f) f)", "(def read-len ((v (&vec i64))) -> i64 !io (print (len v)) (len v))"),
				alCat("(def main () (let ((f (through bump))) (funcall f 41)))", "(def borrow-demo () -> i64 !io (let (((v (!vec i64)) (vec 1 2 3))) (read-len v)))"),
			},
			0,
			nil,
		)
		_w := bytesWriteFile(bytesConcat(paths), man, 384)
		argv := []any{
			alHead(sysArgv()),
			"--manifest",
			man,
			"--compiler",
			comp,
			"--json",
			"--out-elf",
			xalPathJoin(td, "out.elf"),
			"--cache-dir",
			xalPathJoin(td, "cache"),
		}
		modes := []any{nil, true, true, nil}
		misses := []any{2, 2, 0, 0}
		problem := alOr(
			xalStVerifyIrModes(argv, modes, misses),
			func() any {
				return xalStVerifyIrModes(append(argv, []any{"--target", "aarch64-linux"}), modes, misses)
			},
		)
		xalRmTempDir(td)
		return problem
	}
}

// Run reader parity, XAO1 escaping, cache/alias security, AArch64, and end-to-end ELF64 linker self-tests.
// !caps: (!io !fs !exec !actors !try)
func xalRunSelfTestAll(comp string) (any, any) {
	rerr := alOr(
		xalStReaderParity(),
		func() any {
			return alOr(
				xalStNameEscape(),
				func() any {
					return alOr(
						xalStCacheChecks(),
						func() any {
							return alOr(
								xalStA64Tests(),
								func() any {
									return alOr(
										xalStDbgParity(),
										func() any {
											return alOr(
												xalStCgroupWorkers(),
												func() any {
													return alOr(xalStCompErrOrder(), func() any { return xalStCliHardening() })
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
	if (xalRcCorpusPath() == nil) {
		print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)")
	}
	print(alCat(func() any { if (rerr == nil) { return "[PASS] " }; return "[FAIL] " }(), "linker reader parity (|...| strings comments vs compiler reader) + XAO1 name escaping + cache identity/reaping + AArch64 XAO7/BTBL/relocs/veneers", func() any { if (rerr == nil) { return "" }; return alCat(": ", rerr) }()))
	ierr := func() any {
		if alTruthy(rerr) {
			return rerr
		} else if ((!(alEqual(comp, ""))) && (xalStatQuiet(comp) == nil)) {
			return alCat("Compiler not found: ", comp)
		} else if ((!(alEqual(comp, ""))) || alTruthy(xalStatQuiet("build/alien-compiler"))) {
			c := func() any { if alEqual(comp, "") { return "build/alien-compiler" }; return comp }()
			err := alOr(
				xalStVerifyIr(c),
				func() any {
					return alOr(xalStXifResolution(c), func() any { return xalStXifT9cCrossUnit(c) })
				},
			)
			if alTruthy(err) {
				return err
			} else {
				_p := print("[PASS] Verified XAO cache isolation (both targets); XIF field resolution, aliases, names, cross-unit values and traits (x86-64 AIR)")
				qemu := xalStFindQemu()
				aerr := xalStXifAdtBases(c, qemu)
				if alTruthy(aerr) {
					return aerr
				} else {
					_p2 := func() any {
						if alEqual(qemu, "") {
							print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR run, aarch64-linux built)")
							return print("[SKIP] XIF whole-program ADT tag bases (aarch64-linux run): qemu-aarch64 not found")
						} else {
							return print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR + aarch64-linux)")
						}
					}()
					r16err := alOr(
						xalStR16XaoChecks(c, qemu),
						func() any {
							return alOr(xalStXifT14CrossUnit(c, qemu), func() any { return xalStT18cXif(c) })
						},
					)
					if alTruthy(r16err) {
						return r16err
					} else if alEqual(qemu, "") {
						print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR run, aarch64-linux built)")
						print("[SKIP] XIF/XAO cross-unit imports/privacy/effects/T14 templates (aarch64-linux run): qemu-aarch64 not found")
						return nil
					} else {
						print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR + aarch64-linux)")
						return nil
					}
				}
			}
		} else {
			print("[SKIP] XIF integration: build/alien-compiler not found; pass --compiler")
			return nil
		}
	}()
	if alTruthy(ierr) {
		return nil, ierr
	} else {
		return xalRunSelfTest()
	}
}

