// [Alien pure view (go) | 152 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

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
func alValues(xs ...any) []any { return xs }

// Build 2-space indentation strings in 8-space chunks for C++20 nesting depths beyond the fast-path cache.
func xarCppSpacesLoop(n any, acc any) any {
	if (n <= 0) {
		return bytesConcat(acc)
	} else if (n >= 4) {
		return xarCppSpacesLoop(alWrap((n - 4)), alCons("        ", acc))
	} else {
		return xarCppSpacesLoop(alWrap((n - 1)), alCons("  ", acc))
	}
}

// Return 2-space indentation for a C++20 nesting level, fast-pathing depths 0..8 and capping at 256 levels.
func xarCppIndent(lvl any) any {
	clvl := func() any { if (lvl > 256) { return 256 }; return lvl }()
	__xar_case_k := clvl
	switch __xar_case_k {
	case 0:
		return ""
	case 1:
		return "  "
	case 2:
		return "    "
	case 3:
		return "      "
	case 4:
		return "        "
	case 5:
		return "          "
	case 6:
		return "            "
	case 7:
		return "              "
	case 8:
		return "                "
	default:
		return xarCppSpacesLoop(clvl, nil)
	}
}

// Format a byte as a 3-digit C++ octal escape `\NNN` (immune to greedy hex-escape continuation).
func xarCppOctByte(cc any) any {
	return alCat("\\", bytesByte(alWrap((48 + (alShr(cc, 6) & 7)))), bytesByte(alWrap((48 + (alShr(cc, 3) & 7)))), bytesByte(alWrap((48 + (cc & 7)))))
}

// Check whether byte sequence at `i` in `s` is a UTF-8 bidirectional control character (`-Wbidi-chars`).
func xarCppBidiLen(s any, i any, n any) any {
	c0 := alAt(s, i)
	if ((c0 == 216) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 156)) {
		return 2
	} else if ((c0 == 226) && (alWrap((i + 2)) < n)) {
		c1 := alAt(s, alWrap((i + 1)))
		c2 := alAt(s, alWrap((i + 2)))
		if ((c1 == 128) && ((c2 == 142) || (c2 == 143) || ((c2 >= 170) && (c2 <= 174)))) {
			return 3
		} else if ((c1 == 129) && (c2 >= 166) && (c2 <= 169)) {
			return 3
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Format `k` consecutive raw bytes starting at `i` as 3-digit C++ octal escapes (used for UTF-8 bidi chars).
func xarCppOctSpan(s any, i any, k any, acc any) any {
	if (k <= 0) {
		return bytesConcat(reverse(acc))
	} else {
		return xarCppOctSpan(s, alWrap((i + 1)), alWrap((k - 1)), alCons(xarCppOctByte(alAt(s, i)), acc))
	}
}

// Tail-recursively escape a byte string into a lossless C++20 double-quoted literal, escaping `??` and bidi chars and tracking embedded NUL bytes.
func xarCppEscapeStrLoop(s any, i any, n any, seg any, acc any, hasNul any) any {
	if (i >= n) {
		acc2 := xarCgeFlush(s, seg, i, acc)
		lit := bytesConcat(alCons("\"", reverse(alCons("\"", acc2))))
		if alTruthy(hasNul) {
			return alCat("std::string(", lit, ", ", alStr(n), ")")
		} else {
			return lit
		}
	} else {
		cc := alAt(s, i)
		if (cc < 128) {
			if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
				return xarCppEscapeStrLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons(xarCppEscAscii(cc), xarCgeFlush(s, seg, i, acc)),
					alOr(hasNul, func() any { return (cc == 0) }),
				)
			} else if ((cc == 63) && (i > 0) && (alAt(s, alWrap((i - 1))) == 63)) {
				return xarCppEscapeStrLoop(
					s,
					alWrap((i + 1)),
					n,
					alWrap((i + 1)),
					alCons("\\?", xarCgeFlush(s, seg, i, acc)),
					hasNul,
				)
			} else {
				return xarCppEscapeStrLoop(s, alWrap((i + 1)), n, seg, acc, hasNul)
			}
		} else {
			bk := xarCppBidiLen(s, i, n)
			if (bk > 0) {
				return xarCppEscapeStrLoop(
					s,
					alWrap((i + bk)),
					n,
					alWrap((i + bk)),
					alCons(xarCppOctSpan(s, i, bk, nil), xarCgeFlush(s, seg, i, acc)),
					hasNul,
				)
			} else {
				k := xarUtf8SeqLen(s, i, n)
				if (k > 0) {
					return xarCppEscapeStrLoop(s, alWrap((i + k)), n, seg, acc, hasNul)
				} else {
					return xarCppEscapeStrLoop(
						s,
						alWrap((i + 1)),
						n,
						alWrap((i + 1)),
						alCons(xarCppOctByte(cc), xarCgeFlush(s, seg, i, acc)),
						hasNul,
					)
				}
			}
		}
	}
}

// Wrap a byte string in a lossless C++20 string literal (`std::string("...", len)` when NUL is present).
func xarCppEscapeStr(s any) any {
	return xarCppEscapeStrLoop(s, 0, alLen(s), 0, nil, nil)
}

// Test whether `s` ends with `\` optionally followed by horizontal spaces/tabs (C++20 Phase-2 line splice trigger).
func xarCppEndsWithBsP(s any, i any) any {
	if (i < 0) {
		return nil
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c == 32) || (c == 9) || (c == 11) || (c == 12))
	}()) {
		return xarCppEndsWithBsP(s, alWrap((i - 1)))
	} else {
		return (alAt(s, i) == 92)
	}
}

// Sanitize C++20 comment text: strip line breaks/NUL/bad UTF-8/bidi chars, break `??` trigraphs and block delimiters.
func xarCppSanitizeCommentLoop(s any, i any, n any, seg any, isBlock any, acc any) any {
	if (i >= n) {
		out := func() any { if ((acc == nil) && (seg == 0)) { return s }; return bytesConcat(reverse(xarCgeFlush(s, seg, i, acc))) }()
		if ((!alTruthy(isBlock)) && alTruthy(xarCppEndsWithBsP(out, alWrap((alLen(out) - 1))))) {
			return alCat(out, " //")
		} else {
			return out
		}
	} else {
		cc := alAt(s, i)
		if (cc == 0) {
			return xarCppSanitizeCommentLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				isBlock,
				alCons("?", xarCgeFlush(s, seg, i, acc)),
			)
		} else if ((cc == 10) || (cc == 13)) {
			return xarCppSanitizeCommentLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				isBlock,
				alCons(" ", xarCgeFlush(s, seg, i, acc)),
			)
		} else if ((cc == 63) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 63)) {
			return xarCppSanitizeCommentLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				isBlock,
				alCons("? ", xarCgeFlush(s, seg, i, acc)),
			)
		} else if (alTruthy(isBlock) &&
			(alWrap((i + 1)) < n) &&
			alTruthy(func() any {
				d := alAt(s, alWrap((i + 1)))
				return (((cc == 42) && (d == 47)) || ((cc == 47) && (d == 42)))
			}())) {
			return xarCppSanitizeCommentLoop(
				s,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				isBlock,
				alCons(" ", xarCgeFlush(s, seg, alWrap((i + 1)), acc)),
			)
		} else if ((cc == 226) &&
			(alWrap((i + 2)) < n) &&
			(alAt(s, alWrap((i + 1))) == 128) &&
			((alAt(s, alWrap((i + 2))) == 168) || (alAt(s, alWrap((i + 2))) == 169))) {
			return xarCppSanitizeCommentLoop(
				s,
				alWrap((i + 3)),
				n,
				alWrap((i + 3)),
				isBlock,
				alCons(" ", xarCgeFlush(s, seg, i, acc)),
			)
		} else if (cc >= 128) {
			bk := xarCppBidiLen(s, i, n)
			if (bk > 0) {
				return xarCppSanitizeCommentLoop(
					s,
					alWrap((i + bk)),
					n,
					alWrap((i + bk)),
					isBlock,
					alCons("?", xarCgeFlush(s, seg, i, acc)),
				)
			} else {
				k := xarUtf8SeqLen(s, i, n)
				if (k > 0) {
					return xarCppSanitizeCommentLoop(s, alWrap((i + k)), n, seg, isBlock, acc)
				} else {
					return xarCppSanitizeCommentLoop(
						s,
						alWrap((i + 1)),
						n,
						alWrap((i + 1)),
						isBlock,
						alCons("?", xarCgeFlush(s, seg, i, acc)),
					)
				}
			}
		} else {
			return xarCppSanitizeCommentLoop(s, alWrap((i + 1)), n, seg, isBlock, acc)
		}
	}
}

// Make arbitrary text safe inside a C++20 single-line or block comment, preventing Phase-2 `\` line splicing and `-Werror` warnings.
func xarCppSanitizeComment(s any, isBlock any) any {
	return xarCppSanitizeCommentLoop(s, 0, alLen(s), 0, isBlock, nil)
}

// Format sanitized docblock lines with `/// ` prefixes for C++20 while neutralizing trailing `\` splices, trigraphs, and bidi chars.
func xarCppRenderDocPrefixLoop(lines any, acc any) any {
	if (lines == nil) {
		return bytesConcat(reverse(acc))
	} else {
		clean := xarCppSanitizeComment(alHead(lines), nil)
		ln := func() any { if alTruthy(xarDocBlankLineP(clean)) { return "///\n" }; return alCat("/// ", clean, "\n") }()
		return xarCppRenderDocPrefixLoop(alTail(lines), alCons(ln, acc))
	}
}

// Look up and render the scanned C++20 `///` docblock for an indexed declaration when present.
func xarCppRenderDocblockFor(f any, docmap any, docPfx any, idx any) any {
	if ((docmap == nil) || (alLen(docPfx) == 0) || (!alTruthy(xarDocblockFormP(f)))) {
		return ""
	} else {
		lines := alGet(docmap, alCat(docPfx, alStr(idx)))
		if (lines == nil) {
			return ""
		} else {
			return xarCppRenderDocPrefixLoop(lines, nil)
		}
	}
}

// Format a C++20 `--annotate` line comment safely neutralized against Phase-2 `\` line splicing and `-Werror` warnings.
func xarCppAnnotateLine(form any) any {
	if alTruthy(xarT11SynthDefP(form)) {
		return ""
	} else {
		raw := formatSexp(xarT11SrcView(form))
		cmp := xarCompactStrLoop(raw, 0, alLen(raw), 0, nil, nil)
		return alCat("// Alien: ", xarCppSanitizeComment(cmp, nil), "\n")
	}
}

// Replace raw NUL and invalid UTF-8 bytes outside string literals with `?` so g++ accepts all comments cleanly.
func xarCppFixUtf8(s any) any {
	return xarGoFixUtf8(s)
}

// Return the set of C++20 reserved keywords, alternative operator tokens, prelude/std names, and standard C macros that identifiers must avoid.
func xarCppKwMap() map[any]any {
	return xarListToSet(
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
			"final",
			"float",
			"for",
			"friend",
			"goto",
			"if",
			"import",
			"inline",
			"int",
			"long",
			"module",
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
			"override",
			"private",
			"protected",
			"public",
			"register",
			"reinterpret_cast",
			"requires",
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
			"main",
			"std",
			"AlVal",
			"AlSym",
			"AlPid",
			"AlPair",
			"AlMap",
			"AlBox",
			"errno",
			"NULL",
			"EOF",
			"stdin",
			"stdout",
			"stderr",
			"INT8_MIN",
			"INT8_MAX",
			"UINT8_MAX",
			"INT16_MIN",
			"INT16_MAX",
			"UINT16_MAX",
			"INT32_MIN",
			"INT32_MAX",
			"UINT32_MAX",
			"INT64_MIN",
			"INT64_MAX",
			"UINT64_MAX",
			"INT64_C",
			"UINT64_C",
			"SIZE_MAX",
			"PTRDIFF_MIN",
			"PTRDIFF_MAX",
			"INTPTR_MIN",
			"INTPTR_MAX",
			"UINTPTR_MAX",
			"NAN",
			"INFINITY",
			"HUGE_VAL",
			"linux",
			"unix",
			"major",
			"minor",
			"assert",
			"offsetof",
			"exp",
		},
	)
}

// List all `al_*` and `sexp` C++20 runtime helper functions emitted selectively on demand.
func xarCppHelperNames() XarStrlist {
	return []any{
		"sexp",
		"al_sym",
		"al_list",
		"al_is_null",
		"al_list_empty",
		"al_truthy",
		"al_and",
		"al_or",
		"al_if",
		"al_first_val",
		"al_unbox",
		"al_div",
		"al_mod",
		"al_shl",
		"al_shr",
		"al_f64_fma",
		"al_f32_fma",
		"al_f64_floor",
		"al_f64_ceil",
		"al_f64_trunc",
		"al_f16_widen",
		"al_f16_narrow",
		"al_fx_add",
		"al_fx_sub",
		"al_fx_mul",
		"al_fx_div",
		"al_fx_neg",
		"al_neg",
		"al_eq",
		"al_equal",
		"al_cons",
		"al_head",
		"al_tail",
		"al_list_head_or",
		"al_is_pair",
		"al_is_vec",
		"al_is_sym",
		"al_is_str",
		"al_is_int",
		"al_is_f64",
		"al_is_map",
		"al_is_list",
		"al_is_future",
		"al_is_pid",
		"al_is_fn",
		"al_at",
		"al_at_c",
		"al_nth",
		"al_vec_ref",
		"al_vec_get_or",
		"al_vec_from_list",
		"al_vec_sum",
		"al_i64_vec_from_list",
		"al_f64_vec_from_list",
		"al_f32_vec_from_list",
		"al_i32_vec_from_list",
		"al_u8_vec_from_list",
		"al_vec_set",
		"al_vec_push",
		"al_vec_dot",
		"al_vec_make",
		"al_i32_vec_make",
		"al_i64_vec_make",
		"al_f64_vec_make",
		"al_f32_vec_make",
		"al_u8_vec_make",
		"al_u8_vec_find",
		"al_append",
		"al_member",
		"al_assoc",
		"al_len",
		"al_sub",
		"al_int",
		"al_f64",
		"al_str",
		"al_cat",
		"al_get",
		"al_map_get_or",
		"al_map_fold",
		"al_put",
		"al_has",
		"al_del",
		"al_map_keys",
		"al_map_vals",
		"al_apply",
		"al_assert",
		"al_error",
		"al_big_int",
		"al_nan",
		"al_inf",
		"al_catch_return",
		"al_return_val",
		"al_future",
		"al_force",
		"al_recv",
		"al_recv_timeout",
		"al_quasiquote",
		"al_unquote",
		"al_unquote_splice",
		"al_values",
		"al_reverse",
		"al_format_sexp",
		"al_string_join",
		"al_string_downcase",
		"al_string_find",
		"al_string_eq_at",
		"al_string_ref",
		"al_print",
		"al_get_if",
		"al_is",
		"al_narrow",
		"al_sha256",
		"al_hmac_sha256",
		"al_bytes_concat",
		"al_bytes_byte",
		"al_bytes_find_byte",
		"al_bytes_skip_ws",
		"al_bytes_scan_atom",
		"al_bytes_u32_at",
		"al_bytes_u32",
		"al_bytes_u64",
		"al_bytes_u16",
		"al_bytes_i64",
		"al_bytes_write_file",
		"al_bytes_read_file",
		"al_try",
		"al_parse_lisp",
		"al_try_parse_lisp",
		"al_read_file",
		"al_write_file",
		"al_write_stdout",
		"al_write_stderr",
		"al_print_err",
		"al_sys_exec",
		"al_sys_time_ns",
		"al_sys_wall_seconds",
		"al_sys_stat",
		"al_sys_argv",
		"al_sys_env",
		"al_sys_mkdir",
		"al_sys_unlink",
		"al_sys_rmdir",
		"al_sys_exit",
		"al_sys_getpid",
		"al_sys_sleep_ms",
		"al_self",
		"al_make_pid",
		"al_spawn",
		"al_send",
		"al_monitor",
		"al_node_listen",
		"al_node_connect",
		"al_node_send",
		"al_pmap",
		"al_pfold",
		"al_abs",
		"al_min",
		"al_max",
		"al_sqrt",
		"al_floor",
		"al_ceil",
		"al_round",
		"al_jit_call",
	}
}

// Return C++20 standard types, prelude types, and runtime helper names that user definitions must not shadow.
func xarCppInternalNames() XarStrset {
	return xarListToSet(
		xarAppendFast(
			[]any{
				"AlVal",
				"AlSym",
				"AlPid",
				"AlPair",
				"AlMap",
				"AlBox",
				"std",
				"main",
				"int8_t",
				"int16_t",
				"int32_t",
				"int64_t",
				"uint8_t",
				"uint16_t",
				"uint32_t",
				"uint64_t",
				"size_t",
				"ptrdiff_t",
				"nullptr_t",
			},
			xarCppHelperNames(),
		),
	)
}

// Eliminate reserved `__` double-underscore sequences inside a C++20 identifier candidate (`[lex.name]`).
func xarCppNoDunderLoop(s any, i any, n any, seg any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(xarCgeFlush(s, seg, i, acc)))
		}
	} else if ((alAt(s, i) == 95) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 95)) {
		return xarCppNoDunderLoop(
			s,
			alWrap((i + 1)),
			n,
			alWrap((i + 1)),
			alCons("_x", xarCgeFlush(s, seg, i, acc)),
		)
	} else {
		return xarCppNoDunderLoop(s, alWrap((i + 1)), n, seg, acc)
	}
}

// Ensure a C++ identifier is non-empty, avoids reserved `__` / `_[A-Z]` / leading digits, and avoids C++ keywords and C macros.
func xarCppFixHead(s any, kw any) any {
	s0 := func() any { if ((alLen(s) == 0) || alTruthy(xarCppAllUnderP(s, 0, alLen(s)))) { return "v_" }; return s }()
	s1 := func() any { if (stringFind(s0, "__", 0) >= 0) { return xarCppNoDunderLoop(s0, 0, alLen(s0), 0, nil) }; return s0 }()
	c0 := alAt(s1, 0)
	s2 := func() any {
		if ((c0 >= 48) && (c0 <= 57)) {
			return alCat("v_", s1)
		} else if ((c0 == 95) &&
			(alLen(s1) > 1) &&
			alTruthy(func() any {
				c1 := alAt(s1, 1)
				return ((c1 >= 65) && (c1 <= 90))
			}())) {
			return alCat("v", s1)
		} else {
			return s1
		}
	}()
	if alHas(kw, s2) {
		return alCat(s2, "_")
	} else {
		return s2
	}
}

// Compute the base snake_case C++ identifier for a raw symbol, preserving qualified `mod/member` as `mod::member`.
func xarCppSanitizeIdentBase(raw any, kw any) any {
	if alEqual(raw, "_") {
		return "_"
	} else {
		n := alLen(raw)
		sl := func() any {
			if (alEqual(raw, "/") ||
				alEqual(raw, "fx/") ||
				alEqual(raw, "f64/") ||
				alEqual(raw, "/=") ||
				(bytesFindByte(raw, 0, 47) < 0)) {
				return -1
			} else {
				return xarLastSlashLoop(raw, 0, n, -1)
			}
		}()
		if ((sl > 0) && (alWrap((sl + 1)) < n) && alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw))) {
			pfx := alSub(raw, 0, sl)
			mem := alSub(raw, alWrap((sl + 1)), n)
			return alCat(xarCppFmtModPath(pfx, kw), "::", xarCppSanitizeIdent(mem, kw))
		} else {
			return xarCppFixHead(xarSanLoop(raw, 0, n, 0, nil, nil, nil), kw)
		}
	}
}

// Look up the scanned original PascalCase declaration name for `raw` in `curmod` (preserving `IntList`, `GirKernel`, etc.).
func xarCppDeclPascal(raw any, curmod any, stbl any, kw any) any {
	low := stringDowncase(raw)
	qkey := func() any { if (curmod == nil) { return low }; return alCat(curmod, "/", low) }()
	hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", qkey)) }()
	hit2 := func() any { if ((hit == nil) && (!(stbl == nil))) { return alGet(stbl, alCat("__pascal_", low)) }; return hit }()
	base := func() any { if stringp(hit2) { return hit2 }; return xarPascalLoop(raw, 0, alLen(raw), true, nil) }()
	return xarCppFixHead(base, kw)
}

// Collect user-defined function, macro, and `defvar` names across top-level and module forms to guard C++ prelude names.
func xarCppUserDefsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		f := alHead(stk)
		rest := alTail(stk)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarCppUserDefsLoop(rest, acc)
		} else if ((alEq(alHead(f), alSym("def")) ||
				alEq(alHead(f), alSym("defun")) ||
				alEq(alHead(f), alSym("def-")) ||
				alEq(alHead(f), alSym("defun-local"))) &&
			pairp(alTail(f)) &&
			alTruthy(xarFnHdrP(alHead(alTail(f))))) {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return xarCppUserDefsLoop(rest, alPut(acc, fraw, true))
		} else if ((alEq(alHead(f), alSym("defmacro")) || alEq(alHead(f), alSym("defvar"))) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			return xarCppUserDefsLoop(rest, alPut(acc, alStr(alHead(alTail(f))), true))
		} else if (alEq(alHead(f), alSym("module")) && pairp(alTail(f))) {
			return xarCppUserDefsLoop(xarAppendFast(alTail(alTail(f)), rest), acc)
		} else {
			return xarCppUserDefsLoop(rest, acc)
		}
	}
}

// Mark slash-bearing top-level `def`/`defmacro`/`defvar` declarations with `tl:` so they never split as `mod::member`.
func xarCppTopSlashDefsLoop(forms any, stbl any, kw any) any {
	if (forms == nil) {
		return kw
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)))) {
			return xarCppTopSlashDefsLoop(rem, stbl, kw)
		} else if ((alEq(alHead(f), alSym("def")) ||
				alEq(alHead(f), alSym("defun")) ||
				alEq(alHead(f), alSym("def-")) ||
				alEq(alHead(f), alSym("defun-local"))) &&
			alTruthy(xarFnHdrP(alHead(alTail(f))))) {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return xarCppTopSlashDefsLoop(
				rem,
				stbl,
				func() any { if (bytesFindByte(fraw, 0, 47) >= 0) { return xarTopSlashMarkOne(fraw, stbl, kw) }; return kw }(),
			)
		} else if ((alEq(alHead(f), alSym("defmacro")) || alEq(alHead(f), alSym("defvar"))) &&
			symbolp(alHead(alTail(f)))) {
			raw := alStr(alHead(alTail(f)))
			return xarCppTopSlashDefsLoop(
				rem,
				stbl,
				func() any { if (bytesFindByte(raw, 0, 47) >= 0) { return xarTopSlashMarkOne(raw, stbl, kw) }; return kw }(),
			)
		} else {
			return xarCppTopSlashDefsLoop(rem, stbl, kw)
		}
	}
}

// Build the per-program C++20 keyword, `tl:` slash-def, `scache`, and injective mangling table.
func xarCppBuildMangle(forms any, stbl any) any {
	kw00 := alPut(xarCppKwMap(), "qm-on", true)
	kw01 := xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, map[any]any{})))
	kw0 := xarCppTopSlashDefsLoop(forms, stbl, kw01)
	names0 := xarCollectSyms(forms, nil, map[any]any{}, nil)
	names := xarAppendFast(names0, xarSynthCtorNames(forms, xarNameSet(names0, map[any]any{}), nil))
	udefs := xarCppUserDefsLoop(forms, map[any]any{})
	inames := xarCppInternalNames()
	res0 := alPut(xarListToSet(xarCppHelperNames()), "_", true)
	taken0 := xarMarkInternal(mapKeys(inames), res0)
	kw1 := xarMangleMarksPfx(mapKeys(inames), "int: ", kw0)
	bases, bmap := xarCppMangleBasesAndMap(names, kw0, map[any]any{}, map[any]any{})
	taken, ov, scache := xarCppMangleAssign2(names, kw0, bases, bmap, taken0, map[any]any{}, map[any]any{}, udefs)
	return alPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw1, ov)), alSym("scache"), scache)
}

// Format a top-level function name for C++20 (`main` is already reserved to `main_` via `xar-cpp-kw-map`).
func xarCppFnNameFor(raw any, _curmod any, kw any) any {
	return xarCppSanitizeIdent(raw, kw)
}

// Resolve a type or ADT variant name to its C++20 PascalCase identifier, qualifying cross-namespace inline modules with `::`.
func xarCppLookupPascal(raw any, env any, stbl any, kw any) any {
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	tmod, mem := xarResolveModSym(raw, true, env, stbl)
	if (!(tmod == nil)) {
		qlow := alCat(tmod, "/", stringDowncase(mem))
		hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", qlow)) }()
		mbase := xarCppFixHead(
			func() any { if (hit == nil) { return xarPascalLoop(mem, 0, alLen(mem), true, nil) }; return hit }(),
			kw,
		)
		if (alEqual(cm, tmod) && (!(alTruthy(alGet(stbl, "__cpp_erasure"))))) {
			return mbase
		} else {
			return alCat(xarCppFmtModPath(tmod, kw), "::", mbase)
		}
	} else {
		n := alLen(raw)
		sl := func() any {
			if (alEqual(raw, "/") ||
				alEqual(raw, "fx/") ||
				alEqual(raw, "f64/") ||
				alEqual(raw, "/=") ||
				(bytesFindByte(raw, 0, 47) < 0)) {
				return -1
			} else {
				return xarLastSlashLoop(raw, 0, n, -1)
			}
		}()
		if ((sl > 0) && (alWrap((sl + 1)) < n) && alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw))) {
			pfx := alSub(raw, 0, sl)
			mem_2 := alSub(raw, alWrap((sl + 1)), n)
			low := stringDowncase(raw)
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", low)) }()
			mbase := func() any { if (hit == nil) { return xarPascalLoop(mem_2, 0, alLen(mem_2), true, nil) }; return hit }()
			return alCat(xarCppFmtModPath(pfx, kw), "::", xarCppFixHead(mbase, kw))
		} else {
			low := stringDowncase(raw)
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", low)) }()
			base := func() any { if (hit == nil) { return xarPascalLoop(raw, 0, alLen(raw), true, nil) }; return hit }()
			return xarCppFixHead(base, kw)
		}
	}
}

// Resolve a symbol reference in C++20 by checking local bindings, inline namespaces (`mod::fn`), and injective mangling.
func xarCppEnvLookup(raw any, env any, stbl any) any {
	hit := alGet(xarEnvRmap(env), raw)
	if alTruthy(hit) {
		return hit
	} else {
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		if ((bytesFindByte(raw, 0, 47) < 0) &&
			alTruthy(func() any {
				uq := xarEnvUnqual(env)
				return ((uq == nil) || (!(alHas(uq, stringDowncase(raw)))))
			}())) {
			return xarCppSanitizeIdent(raw, kw)
		} else {
			tmod, mem := xarResolveModSym(raw, nil, env, stbl)
			if (!(tmod == nil)) {
				mfn := xarCppSanitizeIdent(mem, kw)
				if ((!(cm == nil)) && alEqual(cm, tmod)) {
					return mfn
				} else {
					return alCat(xarCppFmtModPath(tmod, kw), "::", mfn)
				}
			} else {
				return xarCppSanitizeIdent(raw, kw)
			}
		}
	}
}

// Pre-register top-level or module function names in the C++20 used-identifier set before rendering bodies.
func xarCppCollectTopDefs(forms any, kw any, curmod any, used any) any {
	if (forms == nil) {
		return used
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(xarProperListLen(f) >= 3) &&
			(((alEq(alHead(f), alSym("defun")) ||
						alEq(alHead(f), alSym("defun-local")) ||
						alEq(alHead(f), alSym("def")) ||
						alEq(alHead(f), alSym("def-"))) &&
					alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
				(alEq(alHead(f), alSym("defmacro")) && symbolp(alHead(alTail(f)))))) {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return xarCppCollectTopDefs(rem, kw, curmod, alPut(used, xarCppFnNameFor(fraw, curmod, kw), true))
		} else {
			return xarCppCollectTopDefs(rem, kw, curmod, used)
		}
	}
}

// Populate the C++20 lexical rename map with top-level/module function and macro bindings.
func xarCppSeedDefNames(forms any, rmap any, kw any, curmod any) any {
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
			return xarCppSeedDefNames(
				alTail(forms),
				alPut(rmap, raw, xarCppFnNameFor(raw, curmod, kw)),
				kw,
				curmod,
			)
		} else {
			return xarCppSeedDefNames(alTail(forms), rmap, kw, curmod)
		}
	}
}

// Seed a C++20 scope environment with top-level or namespace definition names and used-identifier reservations.
func xarCppEnvSeedTopDefs(forms any, env any) any {
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	u1 := xarCppCollectTopDefs(forms, kw, cm, xarEnvUsed(env))
	rm := xarCppSeedDefNames(forms, xarEnvRmap(env), kw, cm)
	return []any{rm, u1, kw, cm, xarEnvAliases(env), xarEnvUnqual(env)}
}

// Pick a collision-free C++20 template parameter name, preferring `<Base>T` (e.g. `OkT`, `ErrT`) before numeric suffixes.
func xarCppTparamFresh(base any, taken any) any {
	candT := alCat(base, "T")
	if (!(alHas(taken, candT))) {
		return candT
	} else {
		return xarTparamFresh(base, 2, taken)
	}
}

// Insert a list of string names into a `taken` set map.
func xarCppAddStrSet(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xarCppAddStrSet(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Disambiguate C++20 template type parameters against prelude types, scope type declarations, and declaring struct/variant names.
func xarCppDisambigTparamsLoop(tps any, kw any, taken any, accVs any, tpmap any) (any, any) {
	if (tps == nil) {
		return reverse(accVs), tpmap
	} else {
		tp := alHead(tps)
		base := xarCppPascalIdent(tp, kw)
		chosen := func() any { if alHas(taken, base) { return xarCppTparamFresh(base, taken) }; return base }()
		ntaken := alPut(taken, chosen, true)
		ntpmap := func() any { if alHas(tpmap, tp) { return tpmap }; return alPut(tpmap, tp, chosen) }()
		return xarCppDisambigTparamsLoop(alTail(tps), kw, ntaken, alCons(chosen, accVs), ntpmap)
	}
}

// Convert C++20 generic header parameters into distinct `typename` names that never shadow declared structs, ADTs, or variants.
func xarCppDisambigTparams(tps any, kw any, env any, stbl any, extraNames any) (any, any) {
	vtps, _ := xarPartitionTparams(tps)
	if (vtps == nil) {
		return nil, nil
	} else {
		cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
		topTs := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__cpp_decl_types_top") }()
		modTs := func() any { if ((stbl == nil) || (cm == nil)) { return nil }; return alGet(stbl, alCat("__cpp_decl_types_", cm)) }()
		t0 := func() any { if (topTs == nil) { return map[any]any{} }; return topTs }()
		t1 := func() any { if (modTs == nil) { return t0 }; return xarMergeMap(t0, modTs) }()
		t2 := xarCppAddStrSet([]any{"AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox", "Std"}, t1)
		taken := xarCppAddStrSet(extraNames, t2)
		return xarCppDisambigTparamsLoop(vtps, kw, taken, nil, map[any]any{})
	}
}

// Resolve explicitly qualified projection owners through module import aliases.
// local
func xarCppProjectionOwner(ty any, env any, stbl any) any {
	if (alTruthy(stbl) && pairp(ty) && symbolp(alHead(ty))) {
		raw := stringDowncase(alStr(alHead(ty)))
		home := xarKeyMod(raw)
		if alTruthy(home) {
			aliases := func() any { if alTruthy(env) { return xarEnvAliases(env) }; return nil }()
			return alGet(stbl, alCat("__t15_assoc_", func() any { if alTruthy(aliases) { return alMapGetOr(aliases, home, home) }; return home }(), "/", xarKeyBase(raw)))
		} else {
			return xarT15ProjectionTrait(ty, stbl)
		}
	} else {
		return nil
	}
}

// Spell a projection as a member of its owning trait specialization.
// local
func xarCppRenderProjection(ty any, owner any, kw any, env any, stbl any, tpset any) string {
	tname := xarCppTraitNameIn(alStr(owner), env, stbl, kw)
	aname := xarCppPascalIdent(xarKeyBase(alStr(alHead(ty))), kw)
	targs := xarStripBlkCmtsList(xarCppRenderTypeList(alTail(ty), kw, env, stbl, tpset, nil), nil)
	return alCat("typename ", tname, "<", stringJoin(targs, ", "), ">::", aname)
}

// Compare specialization arguments after resolving source aliases in the impl's scope.
func xarCppErasedT15ImplKey(rec any, owner string, st any) string {
	f := xarImplRecForm(rec)
	kw := xarCppKwMap()
	env := xarImplRecEnv(rec, []any{map[any]any{}, map[any]any{}, kw})
	inner := alPut(alPut(alPut(st, "scope", alOr(xarImplRecMod(rec), func() any { return "" })), "imports", xarEnvToModCtx(env)), "match-impl", true)
	stbl := alPut(alPut(alGet(st, "renderer-stbl"), "__cpp_erasure", true), "__t11_int_name", "int64_t")
	vars := xarT15BindingSet(xarImplCons(f))
	types := xarMapList(
		xarT15ImplTypes(f),
		func(ty any) any {
			return xarT15ResolveType(ty, inner, 0)
		},
	)
	return alCat(owner, "/", stringJoin(xarStripBlkCmtsList(xarCppRenderTypeList(types, kw, env, stbl, vars, nil), nil), ","))
}

// Compare unjoined constructor names to distinguish a label clash from shared generic heads.
// local
func xarCppT15LabelHeads(types any) any {
	return xarMapList(
		types,
		func(ty any) any {
			return stringDowncase(alStr(func() any { if pairp(ty) { return alHead(ty) }; return ty }()))
		},
	)
}

// Reject different impl labels that collapse to the same shared witness name.
func xarCppCheckT15Labels(f any, owner string, st any, seen any) any {
	types := xarT15ImplTypes(f)
	key := alCat("witness/", owner, "/", xarT15WitnessRaw(owner, types))
	old := alGet(seen, key)
	if (alTruthy(old) &&
		(!(alEqual(xarCppT15LabelHeads(types), xarCppT15LabelHeads(xarT15ImplTypes(old)))))) {
		return xarT15ErasureError(f, old, owner, st)
	} else {
		return alPut(seen, key, f)
	}
}

// Translate an Alien gradual type into idiomatic C++20 type syntax (`int64_t`, `double`, `std::vector`, `std::optional`, `AlBox`, etc.).
func xarCppRenderTypeTp(ty0 any, kw any, env any, stbl any, tpset any) any {
	ty := xarCanonOrNilTy(ty0)
	owner := xarCppProjectionOwner(ty, env, stbl)
	effTp := xarEffTpset(tpset, stbl)
	boxSet := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__cpp_box_types") }()
	if alTruthy(xarT12SymLitP(ty)) {
		return xarT12SymUnionAlsym([]any{xarT12SymLitName(ty)})
	} else if alTruthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env))) {
		return xarT12RefineDecorate(
			xarCppRenderTypeTp(xarT12RefineBase(ty), kw, env, stbl, tpset),
			xarT12RefineNote(ty),
			"cpp",
		)
	} else if alTruthy(xarT15RecordP(ty)) {
		return xarT15RenderRecord(ty, "cpp", kw, env, stbl, effTp)
	} else if alTruthy(xarT18bDynTypeP(ty)) {
		return xarT18bRenderDynType(ty, "cpp", kw, env, stbl, effTp)
	} else if alTruthy(owner) {
		return xarCppRenderProjection(ty, owner, kw, env, stbl, effTp)
	} else if symbolp(ty) {
		isb, nm := xarStripBang(stringDowncase(alStr(ty)))
		rawSym := func() any { if alTruthy(isb) { return alSub(alStr(ty), 1, alLen(alStr(ty))) }; return alStr(ty) }()
		if ((!(effTp == nil)) && alHas(effTp, nm)) {
			hit := alGet(effTp, nm)
			if stringp(hit) {
				return hit
			} else {
				return xarCppPascalIdent(nm, kw)
			}
		} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return "int64_t"
		} else if alEqual(nm, "int") {
			return xarT11IntName(stbl, "cpp")
		} else if alTruthy(xarStrEq2(nm, "num", "number")) {
			return "AlVal"
		} else if alEqual(nm, "i32") {
			return "int32_t"
		} else if alEqual(nm, "u32") {
			return "uint32_t"
		} else if alEqual(nm, "u64") {
			return "uint64_t"
		} else if alEqual(nm, "u8") {
			return "uint8_t"
		} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
			return "double"
		} else if alEqual(nm, "f32") {
			return "float"
		} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
			return "bool"
		} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
			return "std::string"
		} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
			return "AlSym"
		} else if alEqual(nm, "f64-vec") {
			return "std::vector<double>"
		} else if alEqual(nm, "i64-vec") {
			return "std::vector<int64_t>"
		} else if alEqual(nm, "f32-vec") {
			return "std::vector<float>"
		} else if alEqual(nm, "i32-vec") {
			return "std::vector<int32_t>"
		} else if alEqual(nm, "u8-vec") {
			return "std::vector<uint8_t>"
		} else if alEqual(nm, "pid") {
			return "AlPid<>"
		} else if (alEqual(nm, "any") || alEqual(nm, "val") || alEqual(nm, "t")) {
			return "AlVal"
		} else if (alEqual(nm, "list") || alEqual(nm, "vec") || alEqual(nm, "vector") || alEqual(nm, "pvec")) {
			return "std::vector<AlVal>"
		} else if alEqual(nm, "map") {
			return "AlMap"
		} else if alEqual(nm, "pair") {
			return "AlPair"
		} else if alEqual(nm, "tuple") {
			return "std::vector<AlVal>"
		} else if alEqual(nm, "future") {
			return "AlVal"
		} else {
			res := xarCppLookupPascal(rawSym, env, stbl, kw)
			if ((!(boxSet == nil)) && alHas(boxSet, nm)) {
				return alCat("AlBox<", res, ">")
			} else {
				return res
			}
		}
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		args := xarStripEffTypeArgs(alTail(ty), hn, stbl, xarEnvToModCtx(env))
		stblNobox := func() any { if (boxSet == nil) { return stbl }; return alPut(stbl, "__cpp_box_types", nil) }()
		if alEqual(hn, "?") {
			inner := func() any { if pairp(args) { return xarCppRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "AlVal" }()
			return alCat("std::optional<", inner, ">")
		} else if alEqual(hn, "tuple") {
			ts := xarCppRenderTypeList(args, kw, env, stbl, tpset, nil)
			if (ts == nil) {
				return "std::vector<AlVal>"
			} else {
				return alCat("std::tuple<", stringJoin(ts, ", "), ">")
			}
		} else if alEqual(hn, "future") {
			return "AlVal"
		} else if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec")) {
			elem := func() any { if pairp(args) { return xarCppRenderTypeTp(alHead(args), kw, env, stblNobox, tpset) }; return "AlVal" }()
			vlen := func() any { if alEqual(hn, "list") { return -1 }; return xarVecTailLen(args) }()
			slen := xarT12LenIdent(
				func() any { if alEqual(hn, "list") { return "" }; return xarT12VecTailLenSym(args, stbl, effTp) }(),
				kw,
			)
			if (alLen(slen) > 0) {
				return alCat("std::vector<", elem, ">", xarT12LenCmtS(slen))
			} else if (vlen < 0) {
				return alCat("std::vector<", elem, ">")
			} else {
				return alCat("std::vector<", elem, ">", xarLenCmt(vlen))
			}
		} else if alTruthy(xarPrimVecHeadP(hn)) {
			vlen := xarPrimVecLen(args)
			slen := xarT12LenIdent(xarT12PrimVecLenSym(args, stbl, effTp), kw)
			if (alLen(slen) > 0) {
				return alCat("std::vector<", xarCppPrimVecElem(hn), ">", xarT12LenCmtS(slen))
			} else if (vlen < 0) {
				return xarCppRenderTypeTp(alHead(ty), kw, env, stbl, tpset)
			} else {
				return alCat("std::vector<", xarCppPrimVecElem(hn), ">", xarLenCmt(vlen))
			}
		} else if alEqual(hn, "map") {
			kt := func() any { if pairp(args) { return xarCppRenderTypeTp(alHead(args), kw, env, stblNobox, tpset) }; return "AlVal" }()
			vt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarCppRenderTypeTp(alHead(alTail(args)), kw, env, stblNobox, tpset) }; return "AlVal" }()
			return alCat("std::unordered_map<", kt, ", ", vt, ">")
		} else if alEqual(hn, "pair") {
			at := func() any { if pairp(args) { return xarCppRenderTypeTp(alHead(args), kw, env, stbl, tpset) }; return "AlVal" }()
			bt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarCppRenderTypeTp(alHead(alTail(args)), kw, env, stbl, tpset) }; return "AlVal" }()
			return alCat("std::pair<", at, ", ", bt, ">")
		} else if alEqual(hn, "values") {
			ts := xarCppRenderTypeList(args, kw, env, stbl, tpset, nil)
			if (ts == nil) {
				return "AlVal"
			} else if (alTail(ts) == nil) {
				return alHead(ts)
			} else {
				return alCat("std::tuple<", stringJoin(ts, ", "), ">")
			}
		} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
			ps := func() any { if (pairp(args) && alTruthy(xarProperListP(alHead(args)))) { return xarCppRenderTypeList(alHead(args), kw, env, stblNobox, tpset, nil) }; return nil }()
			rt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarCppRenderRetTypeTp(alHead(alTail(args)), kw, env, stblNobox, tpset) }; return "AlVal" }()
			return alCat("std::function<", rt, "(", stringJoin(ps, ", "), ")>")
		} else if alEqual(hn, "struct") {
			if (pairp(args) && (alTail(args) == nil)) {
				return xarCppRenderTypeTp(alHead(args), kw, env, stbl, tpset)
			} else {
				return "AlVal"
			}
		} else if alEqual(hn, "or") {
			sn := xarT12SymUnionNames(xarFlattenOrArgs(args))
			if (!(sn == nil)) {
				return xarT12SymUnionAlsym(sn)
			} else {
				ts := xarDedupStrs(
					xarStripBlkCmtsList(
						xarCppRenderTypeList(xarFlattenOrArgs(args), kw, env, stbl, tpset, nil),
						nil,
					),
				)
				if (ts == nil) {
					return "AlVal"
				} else if (alTail(ts) == nil) {
					return alHead(ts)
				} else {
					return alCat("AlVal /* ", stringJoin(ts, " | "), " */")
				}
			}
		} else if alEqual(hn, "pid") {
			if pairp(args) {
				return alCat("AlPid<", xarCppRenderTypeTp(alHead(args), kw, env, stbl, tpset), ">")
			} else {
				return "AlPid<>"
			}
		} else {
			cname := xarCppLookupPascal(alStr(alHead(ty)), env, stbl, kw)
			ts := xarCppRenderTypeList(args, kw, env, stblNobox, effTp, nil)
			res := func() any { if (ts == nil) { return cname }; return alCat(cname, "<", stringJoin(ts, ", "), ">") }()
			if ((!(boxSet == nil)) && alHas(boxSet, hn)) {
				return alCat("AlBox<", res, ">")
			} else {
				return res
			}
		}
	} else {
		return "AlVal"
	}
}

// Format a C++20 function return type, mapping `(values ...)` annotations to `std::tuple<...>`.
func xarCppRenderRetTypeTp(ty any, kw any, env any, stbl any, tpset any) any {
	return xarCppRenderTypeTp(ty, kw, env, stbl, tpset)
}

// Build a concrete `std::tuple<AlVal, ...>` return type of arity `n` so inferred multi-return functions never emit deduced `auto` prototypes.
func xarCppTupleAlvalLoop(n any, acc any) any {
	if (n <= 0) {
		return alCat("std::tuple<", stringJoin(acc, ", "), ">")
	} else {
		return xarCppTupleAlvalLoop(alWrap((n - 1)), alCons("AlVal", acc))
	}
}

// C++ name of a trait concept resolved in `env`, qualifying cross-namespace traits as `m::Ord`.
func xarCppTraitNameIn(traw string, env any, stbl any, kw any) string {
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tmod := xarTraitKeyMod(tkey, stbl)
	tbase := xarTraitKeyBase(tkey, stbl)
	pbase := xarPascalIdent(alMapGetOr(stbl, alCat("__trait_pascal_", tkey), tbase), kw)
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	if ((!(tmod == nil)) && (!(alEqual(cm, tmod)))) {
		return alCat(xarCppFmtModPath(tmod, kw), "::", pbase)
	} else {
		return pbase
	}
}

// C++ name of a trait concept without module scope.
func xarCppTraitName(traw string, stbl any, kw any) string {
	return xarCppTraitNameIn(traw, nil, stbl, kw)
}

// Per-method parameter name of a concept requirement (`m2_y`), so two methods declaring the same
// parameter name with different types never collapse into one unsatisfiable requirement.
func xarCppConceptPname(mraw string, pname string, kw any) string {
	return xarCppSanitizeIdent(alCat(stringDowncase(mraw), "-", pname), kw)
}

// Collect the `Type name` parameters one trait method contributes to a concept's `requires` clause.
func xarCppConceptParamsOne(params any, mraw string, env any, stbl any, kw any, tpset any, acc any) any {
	if (!pairp(params)) {
		return acc
	} else {
		psym, hasTy, ty := xarSplitTypedItem(alHead(params))
		return xarCppConceptParamsOne(
			alTail(params),
			mraw,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(func() any { if alTruthy(hasTy) { return xarCppRenderTypeTp(ty, kw, env, stbl, tpset) }; return "AlVal" }(), " ", xarCppConceptPname(mraw, alStr(psym), kw)), acc),
		)
	}
}

// Walk every trait method, gathering the `requires` parameter list of the generated concept.
func xarCppConceptParams(ms any, env any, stbl any, kw any, tpset any, seen any, acc any) any {
	if (ms == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		mraw, params, _, _ := xarTraitMethodParts(alHead(ms))
		return xarCppConceptParams(
			alTail(ms),
			env,
			stbl,
			kw,
			tpset,
			seen,
			xarCppConceptParamsOne(params, mraw, env, stbl, kw, tpset, acc),
		)
	}
}

// Alien name a C++ impl method is rendered under: its own name, which the overload set keys on, or
// a trait-qualified name when an ordinary function in that module already owns that name.
func xarCppMethodRaw(tkey string, mraw string, stbl any) string {
	mlow := stringDowncase(mraw)
	if alTruthy(xarTraitOwnsMethodP(tkey, mlow, stbl)) {
		return mraw
	} else {
		return alCat(xarSlashToDash(tkey), "-", mlow)
	}
}

// Render one C++20 impl member's comment-stripped parameter-type list so overloads whose C++ types
// collapse (zero-arg methods, different-length `std::vector<T>` impls, or `int` beside `i64`, both
// `int64_t`) can be detected.
func xarCppMemberPtysLoop(params any, kw any, env any, stbl any, acc XarStrlist) string {
	if (!pairp(params)) {
		return stringJoin(reverse(acc), ",")
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(params))
		ts0 := func() any { if alTruthy(hasTy) { return xarStripBlkCmts(xarCppRenderType(ty, kw, env, stbl)) }; return "auto" }()
		ts := func() any { if alEqual(ts0, xarT11IntName(stbl, "cpp")) { return "int64_t" }; return ts0 }()
		return xarCppMemberPtysLoop(alTail(params), kw, env, stbl, alCons(ts, acc))
	}
}

// Canonical C++ overload signature key of an impl member (`name(T1,T2)` with `/* len=N */` stripped).
func xarCppMemberSigKey(d any, tkey string, env any, stbl any) string {
	base := xarCppMethodRaw(tkey, xarImplMemberName(d), stbl)
	kw := xarEnvKw(env)
	params, _, _ := xarDefSigParts(d)
	return alCat(stringDowncase(base), "(", xarCppMemberPtysLoop(params, kw, env, stbl, nil), ")")
}

// Check whether any member of one impl shares the given C++ overload signature key.
func xarCppImplHasSigP(ds any, sig string, tkey string, env any, stbl any) bool {
	if (ds == nil) {
		return nil
	} else if alEqual(xarCppMemberSigKey(alHead(ds), tkey, env, stbl), sig) {
		return true
	} else {
		return xarCppImplHasSigP(alTail(ds), sig, tkey, env, stbl)
	}
}

// Effective C++ namespace module for an impl written in `imod` for trait `tkey`: top-level caller
// impls reopen the trait's module namespace so they share overload resolution with its own impls.
func xarCppEffImplMod(imod any, tkey string, stbl any) any {
	tmod := xarTraitKeyMod(tkey, stbl)
	if ((imod == nil) && (!(tmod == nil))) {
		return tmod
	} else {
		return imod
	}
}

// True when an earlier impl record of trait `tkey` in the same effective C++ namespace (before
// `(target, target-mod)`) already defines an overload with the same C++ parameter signature `sig`.
func xarCppEarlierHasSigP(recs any, target any, targetMod any, sig string, tkey string, env any, stbl any) bool {
	if (recs == nil) {
		return nil
	} else {
		rec := alHead(recs)
		rf := xarImplRecForm(rec)
		rm := xarImplRecMod(rec)
		renv := xarImplRecEnv(rec, env)
		sameNs := alEqual(xarCppEffImplMod(rm, tkey, stbl), xarCppEffImplMod(targetMod, tkey, stbl))
		if (alEqual(rf, target) && alEqual(rm, targetMod)) {
			return nil
		} else if (alTruthy(sameNs) && alTruthy(xarCppImplHasSigP(xarImplMembers(rf), sig, tkey, renv, stbl))) {
			return true
		} else {
			return xarCppEarlierHasSigP(alTail(recs), target, targetMod, sig, tkey, env, stbl)
		}
	}
}

// Test whether a C++20 parameter-type list contains at least one plain `bool` parameter.
func xarCppHasBoolPtyP(ptypes any) bool {
	if (!pairp(ptypes)) {
		return nil
	} else if alEqual(xarStripBlkCmts(alHead(ptypes)), "bool") {
		return true
	} else {
		return xarCppHasBoolPtyP(alTail(ptypes))
	}
}

// True when a `bool` impl member should render its body under a per-impl helper and expose a
// C++20 `std::same_as<bool> || std::same_as<std::nullptr_t>` forwarding template on the trait
// method name, so string literals (`const char*`) bind to `std::string` instead of `bool` and
// `nullptr` (`nil`) binds to `bool` instead of `std::string(nullptr)`.
func xarCppBoolWrapP(f any, d any, tkey string, env any, stbl any) bool {
	_, ty := xarImplHdr(f)
	if (!(alEqual(xarTyHeadLabel(ty), "bool"))) {
		return nil
	} else {
		cm := xarEnvCurmod(env)
		sig := xarCppMemberSigKey(d, tkey, env, stbl)
		collides := xarCppEarlierHasSigP(xarTraitImplRecs(tkey, stbl), f, cm, sig, tkey, env, stbl)
		if alTruthy(collides) {
			return nil
		} else {
			params := alHead(alTail(alTail(d)))
			if (!((params == nil) || pairp(params))) {
				return nil
			} else {
				_, ptypes, hasRest, _, _, _ := xarCppBindParams(params, nil, env, stbl)
				return ((!alTruthy(hasRest)) && alTruthy(xarCppHasBoolPtyP(ptypes)))
			}
		}
	}
}

// Assemble template parameters, `requires` clauses, wrapper parameters, and forwarding arguments
// for a C++20 constrained `bool` trait overload.
func xarCppBoolWrapParts(pnames any, ptypes any, idx int64, accTp any, accReq any, accP any, accArg any) (any, any, any, any) {
	if ((!pairp(pnames)) || (!pairp(ptypes))) {
		return reverse(accTp), reverse(accReq), reverse(accP), reverse(accArg)
	} else {
		pn := alHead(pnames)
		pt := alHead(ptypes)
		isBool := alEqual(xarStripBlkCmts(pt), "bool")
		if alTruthy(isBool) {
			tv := alCat("XarB", alStr(idx))
			return xarCppBoolWrapParts(
				alTail(pnames),
				alTail(ptypes),
				alWrap((idx + 1)),
				alCons(alCat("typename ", tv), accTp),
				alCons(alCat("(std::same_as<std::decay_t<", tv, ">, bool> || std::same_as<std::decay_t<", tv, ">, std::nullptr_t>)"), accReq),
				alCons(alCat(tv, " ", pn), accP),
				alCons(alCat("static_cast<bool>(", pn, ")"), accArg),
			)
		} else {
			return xarCppBoolWrapParts(
				alTail(pnames),
				alTail(ptypes),
				alWrap((idx + 1)),
				accTp,
				accReq,
				alCons(alCat(pt, " ", pn), accP),
				alCons(alCat("std::move(", pn, ")"), accArg),
			)
		}
	}
}

// Emit the constrained inline forwarding template overload of one `bool` impl member so `const char*`
// never beats `std::string` via pointer-to-bool conversion and `nullptr` dispatches to `bool`.
func xarCppBoolWrapDecl(f any, d any, tkey string, env any, stbl any) string {
	_, ty := xarImplHdr(f)
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	mraw := xarImplMemberName(d)
	ovName := xarCppFnNameFor(xarCppMethodRaw(tkey, mraw, stbl), cm, kw)
	helperName := xarCppFnNameFor(alCat(xarImplBaseRawIn(tkey, cm, ty), "-", stringDowncase(mraw)), cm, kw)
	params := alHead(alTail(alTail(d)))
	rest := alTail(alTail(alTail(d)))
	modCtx := xarEnvToModCtx(env)
	hasRet, rawRet, _, _, _, _, _, body := xarSplitDefunPartsEv(rest, nil)
	retTyExpr, _, _ := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stbl, nil, modCtx) }; return alValues(nil, nil, nil) }()
	pnames, ptypes, _, _, _, env1 := xarCppBindParams(params, nil, env, stbl)
	inferredMv := func() any { if alTruthy(hasRet) { return 0 }; return xarCppBodyValuesArity(body) }()
	retAnn := func() any {
		if alTruthy(hasRet) {
			return xarCppRenderRetTypeTp(retTyExpr, kw, env1, stbl, nil)
		} else if (inferredMv >= 2) {
			return xarCppTupleAlvalLoop(inferredMv, nil)
		} else {
			return "AlVal"
		}
	}()
	tps, reqs, wps, wargs := xarCppBoolWrapParts(pnames, ptypes, 0, nil, nil, nil, nil)
	return alCat("template <", stringJoin(tps, ", "), ">\n", "requires (", stringJoin(reqs, " && "), ")\n", "[[nodiscard]] inline ", retAnn, " ", ovName, "(", stringJoin(wps, ", "), ") {\n", "  return ", helperName, "(", stringJoin(wargs, ", "), ");\n", "}\n")
}

// Rename one C++20 impl member when its trait does not own the bare method name, when an earlier
// impl in the same namespace claims the same overload signature, when a cross-namespace impl lives
// in another module's namespace, or when a `bool` impl member is fronted by a forwarding template;
// a parameterized impl's own type variables ride along on every shape.
func xarCppImplMemberFor(f any, d any, tkey string, env any, stbl any) any {
	cm := xarEnvCurmod(env)
	tmod := xarTraitKeyMod(tkey, stbl)
	crossNs := ((!(cm == nil)) && (!(tmod == nil)) && (!(alEqual(cm, tmod))))
	mraw := xarImplMemberName(d)
	cs := xarMapList(
		xarImplCons(f),
		func(c any) any {
			return alHead(c)
		},
	)
	sig := xarCppMemberSigKey(d, tkey, env, stbl)
	collides := xarCppEarlierHasSigP(xarTraitImplRecs(tkey, stbl), f, cm, sig, tkey, env, stbl)
	if (alTruthy(crossNs) || alTruthy(collides) || alTruthy(xarCppBoolWrapP(f, d, tkey, env, stbl))) {
		_, ty := xarImplHdr(f)
		return xarImplMemberRename(xarImplBaseRawIn(tkey, cm, ty), d, cs)
	} else if alTruthy(xarTraitOwnsMethodP(tkey, stringDowncase(mraw), stbl)) {
		return xarImplMemberGeneric(d, cs)
	} else {
		return xarImplMemberGeneric(
			alCons(alHead(d), alCons(alSym(xarCppMethodRaw(tkey, mraw, stbl)), alTail(alTail(d)))),
			cs,
		)
	}
}

// Rename every member of an impl that needs a trait-qualified or collision-disambiguated C++ name.
func xarCppImplMembersNamed(f any, tkey string, env any, stbl any) any {
	return xarMapList(
		xarImplMembers(f),
		func(d any) any {
			return xarCppImplMemberFor(f, d, tkey, env, stbl)
		},
	)
}

// Emit one `{ m(x, y) } -> std::convertible_to<R>;` requirement per trait method.
func xarCppConceptReqs(ms any, tkey string, env any, stbl any, kw any, tpset any, acc XarStrlist) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		call := alCat(xarCppFnNameFor(xarCppMethodRaw(tkey, mraw, stbl), xarEnvCurmod(env), kw), "(", xarCppConceptArgs(params, mraw, kw, nil), ")")
		return xarCppConceptReqs(
			alTail(ms),
			tkey,
			env,
			stbl,
			kw,
			tpset,
			alCons(func() any { if alTruthy(hasRet) { return alCat("  { ", call, " } -> std::convertible_to<", xarCppRenderRetTypeTp(ret, kw, env, stbl, tpset), ">;\n") }; return alCat("  { ", call, " };\n") }(), acc),
		)
	}
}

// Argument names of one trait method, as the concept's requirement spells them.
func xarCppConceptArgs(params any, mraw string, kw any, acc XarStrlist) string {
	if (!pairp(params)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		psym, _, _ := xarSplitTypedItem(alHead(params))
		return xarCppConceptArgs(
			alTail(params),
			mraw,
			kw,
			alCons(xarCppConceptPname(mraw, alStr(psym), kw), acc),
		)
	}
}

// Emit prototypes (and constrained `bool` forwarding templates) for every member of one impl.
func xarCppImplProtosFor(f any, ds any, tkey string, env any, stbl any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		d := alHead(ds)
		named := xarCppImplMemberFor(f, d, tkey, env, stbl)
		proto := xarCppRenderDefunProto(named, "pub", env, stbl)
		wrap := func() any { if alTruthy(xarCppBoolWrapP(f, d, tkey, env, stbl)) { return xarCppBoolWrapDecl(f, d, tkey, env, stbl) }; return "" }()
		return xarCppImplProtosFor(f, alTail(ds), tkey, env, stbl, alCons(alCat(proto, wrap), acc))
	}
}

// Emit constrained `bool` forwarding templates for an orphan impl whose trait was not declared here.
func xarCppImplBoolWraps(f any, ds any, tkey string, env any, stbl any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		d := alHead(ds)
		wrap := func() any { if alTruthy(xarCppBoolWrapP(f, d, tkey, env, stbl)) { return alCat(xarCppBoolWrapDecl(f, d, tkey, env, stbl), "\n") }; return "" }()
		return xarCppImplBoolWraps(
			f,
			alTail(ds),
			tkey,
			env,
			stbl,
			func() any { if (alLen(wrap) == 0) { return acc }; return alCons(wrap, acc) }(),
		)
	}
}

// Hoist prototypes of every impl record of a trait that lives in `want-mod` (including top-level
// caller-side impls that reopen `namespace want-mod`) above its concept so constrained generics
// inside the module see caller-side overloads during phase-1 lookup.
func xarCppTraitImplProtos(recs any, tkey string, wantMod any, env any, stbl any, acc XarStrlist) string {
	if (recs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		rec := alHead(recs)
		rf := xarImplRecForm(rec)
		rm := xarImplRecMod(rec)
		renv := xarImplRecEnv(rec, env)
		return xarCppTraitImplProtos(
			alTail(recs),
			tkey,
			wantMod,
			env,
			stbl,
			func() any { if (alEqual(rm, wantMod) || ((rm == nil) && (!(wantMod == nil)))) { return alCons(xarCppImplProtosFor(rf, xarImplMembers(rf), tkey, renv, stbl, nil), acc) }; return acc }(),
		)
	}
}

// Prototypes of one impl's members.
func xarCppImplProtos(ds any, env any, stbl any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarCppImplProtos(
			alTail(ds),
			env,
			stbl,
			alCons(xarCppRenderDefunProto(alHead(ds), "pub", env, stbl), acc),
		)
	}
}

// Render a Wave-T9C trait as a C++20 concept conjoined with its `:super` concepts: the impls provide
// plain overloads, so the concept states exactly the call expressions a conforming type must support.
func xarCppRenderTraitEnv(f any, env any, stbl any) any {
	if alTruthy(xarT15TraitP(f)) {
		return alCat(xarT18bTraitEffComment(f, "// "), xarT15CppRenderTrait(f, env, stbl), xarT18bCppDynCompanion(f, env, stbl))
	} else {
		traw, tyvar := xarTraitHdr(f)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		cname := xarCppTraitNameIn(traw, env, stbl, kw)
		tvlow := func() any { if alEqual(tyvar, "") { return "a" }; return tyvar }()
		tv := xarPascalIdent(tvlow, kw)
		tpset := alPut(map[any]any{}, tvlow, tv)
		stblTp := xarStblWithTpset(stbl, tpset)
		ms := xarTraitMethods(f)
		protos := xarCppTraitImplProtos(xarTraitImplRecs(tkey, stbl), tkey, cm, env, stbl, nil)
		ps := xarCppConceptParams(ms, env, stblTp, kw, tpset, map[any]any{}, nil)
		reqs := xarCppConceptReqs(ms, tkey, env, stblTp, kw, tpset, nil)
		sups := xarMapList(
			xarTraitSuperRaws(f),
			func(r any) any {
				return alCat(xarCppTraitNameIn(r, env, stbl, kw), "<", tv, ">")
			},
		)
		supPfx := func() any { if (sups == nil) { return "" }; return alCat(stringJoin(sups, " && "), func() any { if (alLen(reqs) == 0) { return "" }; return " && " }()) }()
		return alCat(func() any { if (alLen(protos) == 0) { return "" }; return alCat(protos, "\n") }(), "// ", xarCppSanitizeComment(xarTraitNote(cname), nil), "\n", xarT18bTraitEffComment(f, "// "), func() any { if (sups == nil) { return "" }; return alCat("// Supertraits: every ", cname, " type also satisfies ", stringJoin(sups, ", "), ".\n") }(), "template <typename ", tv, ">\n", func() any {
			if ((alLen(reqs) == 0) && (sups == nil)) {
				return alCat("concept ", cname, " = true;\n\n")
			} else if (alLen(reqs) == 0) {
				return alCat("concept ", cname, " = ", supPfx, ";\n\n")
			} else {
				return alCat("concept ", cname, " = ", supPfx, "requires", func() any { if (alLen(ps) == 0) { return "" }; return alCat("(", ps, ")") }(), " {\n", reqs, "};\n\n")
			}
		}(), func() any { if (xarTraitDefaults(f) == nil) { return "" }; return alCat("// Default methods ", stringJoin(xarTraitDefaultLows(f), ", "), ": an impl omitting one forwards to its shared constrained template.\n\n") }(), xarT18bCppDynCompanion(f, env, stbl))
	}
}

// Spell a parameterized impl's constraints as `Eq<A> && Show<B>` for its requires note.
func xarCppConsNote(cs any, stbl any, kw any) string {
	return stringJoin(
		xarFilter(
			xarMapList(
				cs,
				func(c any) any {
					tv := xarPascalIdent(stringDowncase(alStr(alHead(c))), kw)
					return stringJoin(
						xarMapList(
							alTail(c),
							func(b any) any {
								return alCat(xarCppTraitName(alStr(b), stbl, kw), "<", tv, ">")
							},
						),
						" && ",
					)
				},
			),
			func(x any) any {
				return (alLen(x) > 0)
			},
		),
		" && ",
	)
}

// Render a Wave-T9C impl in C++20: each member becomes a plain overload of the trait method; a
// top-level impl for an inline module's trait reopens that namespace so `m::cmp` finds the overload.
func xarCppRenderImplEnv(f any, env any, stbl any) any {
	if alTruthy(xarT15ImplP(f, env, stbl)) {
		return xarT15CppRenderImpl(f, env, stbl)
	} else {
		traw, ty := xarImplHdr(f)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tmod := xarTraitKeyMod(tkey, stbl)
		cname := xarCppTraitNameIn(traw, env, stbl, kw)
		wraps := func() any { if (xarTraitFormOf(tkey, stbl) == nil) { return xarCppImplBoolWraps(f, xarImplMembers(f), tkey, env, stbl, nil) }; return "" }()
		defs := xarCppRenderImplDefs(xarCppImplMembersNamed(f, tkey, env, stbl), env, stbl, nil)
		body := alCat("// ", xarCppSanitizeComment(alCat("Alien impl (", cname, " ", xarTyExprLabel(ty), ")"), nil), "\n", func() any { if alTruthy(xarImplParamP(f)) { return alCat("// requires: ", xarCppSanitizeComment(xarCppConsNote(xarImplCons(f), stbl, kw), nil), " (checked by Alien; these overloads are declared unconstrained above the concept so it can see them)\n") }; return "" }(), defs, wraps)
		if ((cm == nil) && (!(tmod == nil))) {
			ns := xarCppFmtModPath(tmod, kw)
			return alCat("namespace ", ns, " {\n\n", body, "}  // namespace ", ns, "\n\n")
		} else {
			return body
		}
	}
}

// Render the member definitions of a C++20 impl as overloads of the trait method name.
func xarCppRenderImplDefs(ds any, env any, stbl any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarCppRenderImplDefs(
			alTail(ds),
			env,
			stbl,
			alCons(xarCppRenderDefunEnv(alHead(ds), "pub", env, stbl), acc),
		)
	}
}

// Format C++20 template header `template <typename A, typename B>\n` (or with `= AlVal` defaults on class/alias templates).
func xarCppFmtTparamsDeclOpts(tvars any, withDefaults any, acc any) any {
	if (tvars == nil) {
		if (acc == nil) {
			return ""
		} else {
			return alCat("template <", stringJoin(reverse(acc), ", "), ">\n")
		}
	} else {
		entry := func() any { if alTruthy(withDefaults) { return alCat("typename ", alHead(tvars), " = AlVal") }; return alCat("typename ", alHead(tvars)) }()
		return xarCppFmtTparamsDeclOpts(alTail(tvars), withDefaults, alCons(entry, acc))
	}
}

// Format C++20 template header `template <typename A, typename B>\n` without default template arguments.
func xarCppFmtTparamsDecl(tvars any, acc any) any {
	return xarCppFmtTparamsDeclOpts(tvars, nil, acc)
}

// Format one constrained C++20 template parameter: the terse `Ord A` form for a single constraint,
// plain `typename A` when several constraints move to the trailing `requires` clause.
func xarCppTparamEntry(tv any, cs any, env any, stbl any, kw any, withDefaults any, multi any) string {
	head := func() any { if (alTruthy(multi) || (cs == nil)) { return alCat("typename ", tv) }; return alCat(xarCppTraitNameIn(alHead(cs), env, stbl, kw), " ", tv) }()
	if alTruthy(withDefaults) {
		return alCat(head, " = AlVal")
	} else {
		return head
	}
}

// Build the trailing `requires (Ord<A> && Eq<A>)` clause for parameters carrying several constraints.
func xarCppRequiresTerms(tvars any, bounds any, env any, stbl any, kw any, acc XarStrlist) XarStrlist {
	if (tvars == nil) {
		return reverse(acc)
	} else {
		cs := func() any { if (bounds == nil) { return nil }; return alHead(bounds) }()
		return xarCppRequiresTerms(
			alTail(tvars),
			func() any { if (bounds == nil) { return nil }; return alTail(bounds) }(),
			env,
			stbl,
			kw,
			xarRevAppend(
				xarMapList(
					cs,
					func(c any) any {
						return alCat(xarCppTraitNameIn(c, env, stbl, kw), "<", alHead(tvars), ">")
					},
				),
				acc,
			),
		)
	}
}

// True when some bound names a trait declared outside the namespace this declaration is emitted in.
// A concept is checked by unqualified lookup at its own definition context, which cannot see a
// namespace's impl overloads (and a fundamental type such as `int64_t` brings no ADL), so such a
// bound is kept as a comment instead of a constraint that can never be satisfied.
func xarCppBoundOutOfNsP(bounds any, env any, stbl any) bool {
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	return ((!(cm == nil)) && alTruthy(xarCppBoundsOutsideP(bounds, cm, env, stbl)))
}

// True when any parameter's constraint list names a trait homed outside `cm`.
// local
func xarCppBoundsOutsideP(bounds any, cm string, env any, stbl any) bool {
	if (bounds == nil) {
		return nil
	} else if alTruthy(xarCppCsOutsideP(alHead(bounds), cm, env, stbl)) {
		return true
	} else {
		return xarCppBoundsOutsideP(alTail(bounds), cm, env, stbl)
	}
}

// True when any trait of one constraint list is homed outside `cm`.
// local
func xarCppCsOutsideP(cs any, cm string, env any, stbl any) bool {
	if (cs == nil) {
		return nil
	} else if (!(alEqual(xarTraitKeyMod(xarResolveTraitKeyEnv(alHead(cs), env, stbl), stbl), cm))) {
		return true
	} else {
		return xarCppCsOutsideP(alTail(cs), cm, env, stbl)
	}
}

// Format the C++20 template header of a Wave-T9C constrained declaration, keeping declaration and
// definition textually identical so the two agree on their constraints.
func xarCppTparamsDeclB(tvars any, bounds any, env any, stbl any, kw any, withDefaults any, acc XarStrlist) string {
	multi := xarMultiBoundP(bounds)
	if (tvars == nil) {
		return ""
	} else if alTruthy(xarCppBoundOutOfNsP(bounds, env, stbl)) {
		return alCat("// requires: ", stringJoin(xarCppRequiresTerms(tvars, bounds, env, stbl, kw, nil), " && "), " (checked by Alien; a concept declared outside this namespace cannot see its impl overloads)\n", xarCppFmtTparamsDeclOpts(tvars, withDefaults, nil))
	} else {
		return alCat("template <", stringJoin(xarCppTparamEntries(tvars, bounds, env, stbl, kw, withDefaults, multi, nil), ", "), ">\n", func() any { if alTruthy(multi) { return alCat("requires (", stringJoin(xarCppRequiresTerms(tvars, bounds, env, stbl, kw, nil), " && "), ")\n") }; return "" }())
	}
}

// Format every constrained template parameter of a declaration in order.
func xarCppTparamEntries(tvars any, bounds any, env any, stbl any, kw any, withDefaults any, multi any, acc XarStrlist) XarStrlist {
	if (tvars == nil) {
		return reverse(acc)
	} else {
		return xarCppTparamEntries(
			alTail(tvars),
			func() any { if (bounds == nil) { return nil }; return alTail(bounds) }(),
			env,
			stbl,
			kw,
			withDefaults,
			multi,
			alCons(xarCppTparamEntry(
				alHead(tvars),
				func() any { if (bounds == nil) { return nil }; return alHead(bounds) }(),
				env,
				stbl,
				kw,
				withDefaults,
				multi,
			), acc),
		)
	}
}

// Format C++20 template argument list `<A, B>` when type params are non-empty.
func xarCppFmtTparamsUse(tvars any) any {
	if (tvars == nil) {
		return ""
	} else {
		return alCat("<", stringJoin(tvars, ", "), ">")
	}
}

// Follow prescanned C++20 `type` alias expansions up to 8 hops so `OptScore`/`StrList`/`ScoreCard` resolve to `std::optional`/`std::vector`/`std::tuple`.
func xarCppResolveAliasLoop(ty any, cm any, aliases any, depth any) any {
	if ((!stringp(ty)) || (aliases == nil) || (depth <= 0)) {
		return ty
	} else {
		q := func() any { if (cm == nil) { return nil }; return alGet(aliases, alCat(cm, "::", ty)) }()
		hit := func() any { if stringp(q) { return q }; return alGet(aliases, ty) }()
		if (stringp(hit) && (!(alEqual(hit, ty)))) {
			return xarCppResolveAliasLoop(hit, cm, aliases, alWrap((depth - 1)))
		} else {
			return ty
		}
	}
}

// Resolve a rendered C++20 type string through any prescanned `type` aliases in scope.
func xarCppResolveAlias(ty any, env any, stbl any) any {
	if ((!stringp(ty)) || (stbl == nil)) {
		return ty
	} else {
		aliases := alGet(stbl, "__cpp_aliases")
		cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
		if (aliases == nil) {
			return ty
		} else {
			return xarCppResolveAliasLoop(ty, cm, aliases, 8)
		}
	}
}

// Split top-level comma-separated template arguments inside `<...>` respecting nested angle brackets.
func xarCppSplitTargsLoop(s any, i any, n any, start any, depth any, acc any) any {
	if (i >= n) {
		part := xarCppTrimSpaces(alSub(s, start, n))
		return reverse(func() any { if (alLen(part) > 0) { return alCons(part, acc) }; return acc }())
	} else {
		c := alAt(s, i)
		if (c == 60) {
			return xarCppSplitTargsLoop(s, alWrap((i + 1)), n, start, alWrap((depth + 1)), acc)
		} else if (c == 62) {
			return xarCppSplitTargsLoop(
				s,
				alWrap((i + 1)),
				n,
				start,
				func() any { if (depth > 0) { return alWrap((depth - 1)) }; return 0 }(),
				acc,
			)
		} else if ((c == 44) && (depth == 0)) {
			part := xarCppTrimSpaces(alSub(s, start, i))
			return xarCppSplitTargsLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), 0, alCons(part, acc))
		} else {
			return xarCppSplitTargsLoop(s, alWrap((i + 1)), n, start, depth, acc)
		}
	}
}

// Strip leading and trailing ASCII spaces from a template argument slice.
func xarCppTrimSpacesL(s any, i any, n any) any {
	if ((i < n) && (alAt(s, i) == 32)) {
		return xarCppTrimSpacesL(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Strip trailing ASCII spaces from a template argument slice.
func xarCppTrimSpacesR(s any, i any, lo any) any {
	if ((i > lo) && (alAt(s, alWrap((i - 1))) == 32)) {
		return xarCppTrimSpacesR(s, alWrap((i - 1)), lo)
	} else {
		return i
	}
}

// Trim ASCII spaces around a C++20 type argument string.
func xarCppTrimSpaces(s any) any {
	n := alLen(s)
	lo := xarCppTrimSpacesL(s, 0, n)
	hi := xarCppTrimSpacesR(s, n, lo)
	if ((lo == 0) && (hi == n)) {
		return s
	} else {
		return alSub(s, lo, hi)
	}
}

// Extract the list of top-level template argument strings from `"<T1, T2>"`.
func xarCppSplitTargs(targsStr any) any {
	n := alLen(targsStr)
	if ((n >= 2) && (alAt(targsStr, 0) == 60) && (alAt(targsStr, alWrap((n - 1))) == 62)) {
		return xarCppSplitTargsLoop(targsStr, 1, alWrap((n - 1)), 1, 0, nil)
	} else {
		return nil
	}
}

// Extract element type strings from a `std::tuple<T1, T2, ...>` string, or `nil` if not a tuple.
func xarCppTupleElemTys(tyRes any) any {
	if (stringp(tyRes) && (alLen(tyRes) > 12) && alTruthy(stringEqAt(tyRes, 0, "std::tuple<"))) {
		return xarCppSplitTargs(alSub(tyRes, 10, alLen(tyRes)))
	} else {
		return nil
	}
}

// Return true when `stbl` indicates we are currently emitting inside a function or lambda body (so local captures are legal).
func xarCppInFnP(stbl any) any {
	return ((!(stbl == nil)) && (!(alGet(stbl, "__cpp_in_fn") == nil)))
}

// Return `"[&]"` inside a function/lambda body and `"[]"` at namespace scope (C++20 forbids capture-defaults on non-local lambdas).
func xarCppCapRef(stbl any) any {
	if alTruthy(xarCppInFnP(stbl)) {
		return "[&]"
	} else {
		return "[]"
	}
}

// Return `"[=]"` inside a function/lambda body and `"[]"` at namespace scope for escaping closures and futures.
func xarCppCapVal(stbl any) any {
	if alTruthy(xarCppInFnP(stbl)) {
		return "[=]"
	} else {
		return "[]"
	}
}

// Return `stbl` marked with `__cpp_in_fn = t` for rendering inside a function or lambda body.
func xarCppStblInFn(stbl any) any {
	return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__cpp_in_fn", true)
}

// Test whether raw symbol string `s` is a self-evaluating Alien keyword symbol (`:code`, `:ok`, etc.).
func xarCppKeywordSymP(s any) any {
	return (stringp(s) && (alLen(s) >= 2) && (alAt(s, 0) == 58))
}

// Render an integer literal for C++20 as exact `int64_t{...}` (never 32-bit `int`), wrapping values outside 64-bit range in `al_big_int("...")`.
func xarCppIntLit(q any) any {
	if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
		return alCat("al_big_int(\"", alStr(q), "\")")
	} else if (q == -9223372036854775808) {
		return "int64_t{-9223372036854775807LL-1}"
	} else if ((q > 2147483647) || (q < -2147483648)) {
		return alCat("int64_t{", alStr(q), "LL}")
	} else {
		return alCat("int64_t{", alStr(q), "}")
	}
}

// Render a quoted list as a readable C++20 `sexp(...)` AST builder expression, or `al_cons` for dotted tails.
func xarCppRenderQuoteList(xs any, acc any) any {
	if (xs == nil) {
		return xarFmtDelim("sexp(", ")", reverse(acc), "  ", nil, 88)
	} else if (pairp(xs) && (!(symbolp(alHead(xs)) && alEq(alHead(xs), alSym("__xa_vec_lit"))))) {
		return xarCppRenderQuoteList(alTail(xs), alCons(xarCppRenderQuote(alHead(xs)), acc))
	} else {
		return xarCppFoldCons(acc, xarCppRenderQuote(xs))
	}
}

// Render a quasiquoted list via `sexp(...)` or `al_cons` chains while threading quasiquote nesting depth.
func xarCppRenderQqList(xs any, env any, stbl any, depth any, acc any) any {
	if (xs == nil) {
		return xarFmtDelim("sexp(", ")", reverse(acc), "  ", nil, 88)
	} else if pairp(xs) {
		return xarCppRenderQqList(
			alTail(xs),
			env,
			stbl,
			depth,
			alCons(xarCppRenderQq(alHead(xs), env, stbl, depth), acc),
		)
	} else {
		return xarCppFoldCons(acc, xarCppRenderQq(xs, env, stbl, depth))
	}
}

// Parenthesize a C++20 subexpression when needed so unary operators, member access, or calls bind safely.
func xarCppWrapRecv(s any) any {
	n := alLen(s)
	if (n == 0) {
		return "nullptr"
	} else {
		c0 := alAt(s, 0)
		if ((c0 == 45) ||
			(c0 == 33) ||
			(c0 == 126) ||
			(alTruthy(xarStrContainsP(s, " ")) &&
				(!(alTruthy(xarBalancedWrapP(s, 40, 41)))) &&
				(!(alTruthy(xarBalancedWrapP(s, 91, 93)))))) {
			return alCat("(", s, ")")
		} else {
			return s
		}
	}
}

// Check whether an expression statically yields C++20 `bool` (including `string-eq-at`, `mapp`, `futurep`, and prescanned `-> bool` calls).
func xarCppStaticBoolP(expr any, env any, stbl any) any {
	if alTruthy(xarStaticBoolP(expr, env)) {
		return (!(pairp(expr) &&
			symbolp(alHead(expr)) &&
			alEqual(alStr(alHead(expr)), "or") &&
			(alTail(expr) == nil)))
	} else if (!(pairp(expr) && symbolp(alHead(expr)))) {
		return nil
	} else {
		hn := alStr(alHead(expr))
		local := (!(alGet(xarEnvRmap(env), hn) == nil))
		if ((!alTruthy(local)) &&
			(alEqual(hn, "string-eq-at") ||
				alEqual(hn, "mapp") ||
				alEqual(hn, "listp") ||
				alEqual(hn, "futurep") ||
				alEqual(hn, "pidp") ||
				alEqual(hn, "fnp") ||
				alEqual(hn, "!=") ||
				alEqual(hn, "fx!=") ||
				alEqual(hn, "f64!=") ||
				alEqual(hn, "/="))) {
			return true
		} else if ((!(stbl == nil)) && (!(alGet(stbl, "__cpp_fn_bool") == nil))) {
			bfns := alGet(stbl, "__cpp_fn_bool")
			cm := xarEnvCurmod(env)
			low := stringDowncase(hn)
			return (((!(cm == nil)) && alHas(bfns, alCat(cm, "/", low))) || alHas(bfns, low))
		} else {
			return nil
		}
	}
}

// Check whether every expression in a list statically yields C++20 `bool`.
func xarCppAllStaticBoolP(xs any, env any, stbl any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if alTruthy(xarCppStaticBoolP(alHead(xs), env, stbl)) {
		return xarCppAllStaticBoolP(alTail(xs), env, stbl)
	} else {
		return nil
	}
}

// Return true iff an Alien type expression resolves through aliases and optional `?` to a `list` type.
func xarCppAlienTyIsListP(ty any, env any, stbl any) any {
	t1 := xarCanonOrNilTy(xarExpandTyAlias(ty, env, stbl, 8))
	if symbolp(t1) {
		_, nm := xarStripBang(stringDowncase(alStr(t1)))
		return alEqual(nm, "list")
	} else if (pairp(t1) && symbolp(alHead(t1))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(t1))))
		if alEqual(hn, "list") {
			return true
		} else if (alEqual(hn, "?") && pairp(alTail(t1))) {
			return xarCppAlienTyIsListP(alHead(alTail(t1)), env, stbl)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Return true iff an Alien expression statically yields a `list`-typed value (distinct from `vec`/`pvec`).
func xarCppExprIsListP(expr any, env any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else if (expr == nil) {
		return nil
	} else if symbolp(expr) {
		nm := xarCppEnvLookup(alStr(expr), env, stbl)
		return (!(alGet(stbl, alCat("__cpp_is_list_", nm)) == nil))
	} else if (pairp(expr) && symbolp(alHead(expr))) {
		hn := alStr(alHead(expr))
		args := alTail(expr)
		n := xarProperListLen(args)
		local := (!(alGet(xarEnvRmap(env), hn) == nil))
		if ((!alTruthy(local)) && alEqual(hn, "list")) {
			return true
		} else if ((!alTruthy(local)) && (alEqual(hn, "map-keys") || alEqual(hn, "map-vals")) && (n == 1)) {
			return true
		} else if ((!alTruthy(local)) &&
			(alEqual(hn, "cdr") || alEqual(hn, "cddr") || alEqual(hn, "cdar") || alEqual(hn, "reverse")) &&
			(n == 1)) {
			return xarCppExprIsListP(alHead(args), env, stbl)
		} else if ((!alTruthy(local)) && alEqual(hn, "cons") && (n == 2)) {
			return xarCppExprIsListP(alHead(alTail(args)), env, stbl)
		} else if ((!alTruthy(local)) && alEqual(hn, "append") && (n >= 2)) {
			return xarCppExprIsListP(alHead(args), env, stbl)
		} else if ((!alTruthy(local)) && alEqual(hn, "if") && (n >= 2)) {
			th := alHead(alTail(args))
			el := func() any { if (n >= 3) { return alHead(alTail(alTail(args))) }; return nil }()
			return alOr(
				alAnd(
					xarCppExprIsListP(th, env, stbl),
					func() any {
						return alOr((el == nil), func() any { return xarCppExprIsListP(el, env, stbl) })
					},
				),
				func() any {
					return alAnd((th == nil), func() any { return xarCppExprIsListP(el, env, stbl) })
				},
			)
		} else {
			lfns := alGet(stbl, "__cpp_fn_list")
			if (lfns == nil) {
				return nil
			} else {
				cm := xarEnvCurmod(env)
				low := stringDowncase(hn)
				return (((!(cm == nil)) && alHas(lfns, alCat(cm, "/", low))) || alHas(lfns, low))
			}
		}
	} else {
		return nil
	}
}

// Render an expression in C++20 boolean context using native `!`/`&&`/`||` and `al_truthy(...)` when non-boolean.
func xarCppRenderCond(expr any, env any, stbl any) any {
	hn := func() any { if (pairp(expr) && symbolp(alHead(expr))) { return alStr(alHead(expr)) }; return "" }()
	local := (!(alGet(xarEnvRmap(env), hn) == nil))
	args := func() any { if pairp(expr) { return alTail(expr) }; return nil }()
	n := xarProperListLen(args)
	if alTruthy(xarT18PredicateP(expr)) {
		return xarT18Expr(expr, env, stbl, "cpp")
	} else if (expr == nil) {
		return "false"
	} else if ((!alTruthy(local)) && alEqual(hn, "not") && (n == 1)) {
		return alCat("(!", xarCppWrapRecv(xarCppRenderCond(alHead(args), env, stbl)), ")")
	} else if ((!alTruthy(local)) && alEqual(hn, "and") && (n == 0)) {
		return "true"
	} else if ((!alTruthy(local)) && alEqual(hn, "or") && (n == 0)) {
		return "false"
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n == 1)) {
		return xarCppRenderCond(alHead(args), env, stbl)
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n >= 2)) {
		return xarFmtBinChain(
			xarCppRenderCondList(args, env, stbl, nil),
			func() any { if alEqual(hn, "and") { return "&&" }; return "||" }(),
			"  ",
			92,
		)
	} else {
		s := xarCppRenderExpr(expr, env, stbl)
		if (alTruthy(xarCppStaticBoolP(expr, env, stbl)) ||
			(symbolp(expr) && (!(stbl == nil)) && alEqual(alGet(stbl, alCat("__cpp_ltype_", s)), "bool"))) {
			return s
		} else if alTruthy(xarCppExprIsListP(expr, env, stbl)) {
			return alCat("(!al_list_empty(", s, "))")
		} else {
			return alCat("al_truthy(", s, ")")
		}
	}
}

// Return capped C++20 2-space indentation (<= 200 levels) for chained `al_and`/`al_or` assembly.
// local
func xarCppAndorPad(depth int64) string {
	return xarCppIndent(func() any { if (depth > 200) { return 200 }; return depth }())
}

// Find the index right after the last non-static-bool operand for C++20 `and`/`or` (O(N), tail-recursive).
// local
func xarCppAndorBtStart(xs any, env any, stbl any, idx int64, lastNb int64) int64 {
	if (!pairp(xs)) {
		return alWrap((lastNb + 1))
	} else {
		nxt := func() any { if alTruthy(xarCppStaticBoolP(alHead(xs), env, stbl)) { return lastNb }; return idx }()
		return xarCppAndorBtStart(alTail(xs), env, stbl, alWrap((idx + 1)), nxt)
	}
}

// Assemble outer multiline C++20 `al_and`/`al_or` frames in O(N) with a single `bytes-concat`.
// local
func xarCppAndorMl(fn string, frames any, acc string, depth int64, revPfxs XarStrlist, sfxs XarStrlist) string {
	if (frames == nil) {
		mid := xarIndentCont(acc, xarCppAndorPad(depth))
		return bytesConcat(xarChainRevAppend(revPfxs, alCons(mid, sfxs)))
	} else {
		fr := alHead(frames)
		firstS := alVecRef(fr, 0)
		cap_2 := alVecRef(fr, 1)
		p0 := xarCppAndorPad(depth)
		p1 := xarCppAndorPad(alWrap((depth + 1)))
		p2 := xarCppAndorPad(alWrap((depth + 2)))
		pfx := alCat(fn, "(\n", p1, xarIndentCont(firstS, p1), ",\n", p1, cap_2, "() -> AlVal {\n", p2, "return ")
		sfx := alCat(";\n", p1, "}\n", p0, ")")
		return xarCppAndorMl(
			fn,
			alTail(frames),
			acc,
			alWrap((depth + 2)),
			alCons(pfx, revPfxs),
			alCons(sfx, sfxs),
		)
	}
}

// Fold inner C++20 `al_and`/`al_or` frames inline while <= 92 chars with no newline, then assemble in O(N).
// local
func xarCppAndorFold(fn string, frames any, acc string) string {
	if (frames == nil) {
		return acc
	} else {
		fr := alHead(frames)
		firstS := alVecRef(fr, 0)
		cap_2 := alVecRef(fr, 1)
		canIn := ((alLen(acc) <= 92) && (stringFind(acc, "\n", 0) < 0))
		inline := func() any { if alTruthy(canIn) { return alCat(fn, "(", firstS, ", ", cap_2, "() -> AlVal { return ", acc, "; })") }; return "" }()
		if (alTruthy(canIn) && (alLen(inline) <= 92) && (stringFind(inline, "\n", 0) < 0)) {
			return xarCppAndorFold(fn, alTail(frames), inline)
		} else {
			return xarCppAndorMl(fn, reverse(frames), acc, 0, nil, nil)
		}
	}
}

// Tail-recursively collect C++20 `al_and`/`al_or` operand frames left-to-right up to any static-bool suffix.
// local
func xarCppAndorCollect(hn any, fn string, args any, env any, stbl any, idx int64, btStart int64, frames any) string {
	if (!pairp(alTail(args))) {
		return xarCppAndorFold(fn, frames, xarCppRenderExpr(alHead(args), env, stbl))
	} else if (idx >= btStart) {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		tailS := xarFmtBinChain(
			vals,
			func() any { if alEqual(hn, "and") { return "&&" }; return "||" }(),
			"  ",
			92,
		)
		return xarCppAndorFold(fn, frames, tailS)
	} else {
		cap_2 := xarCppCapRef(stbl)
		stblIn := xarCppStblInFn(stbl)
		firstS := xarCppRenderExpr(alHead(args), env, stbl)
		return xarCppAndorCollect(
			hn,
			fn,
			alTail(args),
			env,
			stblIn,
			alWrap((idx + 1)),
			btStart,
			alCons([]any{firstS, cap_2}, frames),
		)
	}
}

// Render value-producing `and`/`or` in C++20, using native `&&`/`||` when statically boolean and lazy `al_and`/`al_or` otherwise.
func xarCppRenderAndor(hn any, args any, env any, stbl any) any {
	if (!pairp(args)) {
		if alEqual(hn, "and") {
			return "true"
		} else {
			return "nullptr"
		}
	} else if (!pairp(alTail(args))) {
		return xarCppRenderExpr(alHead(args), env, stbl)
	} else {
		stblIn := xarCppStblInFn(stbl)
		btIn := xarCppAndorBtStart(alTail(args), env, stblIn, 1, 0)
		btStart := func() any { if ((btIn == 1) && alTruthy(xarCppStaticBoolP(alHead(args), env, stbl))) { return 0 }; return btIn }()
		return xarCppAndorCollect(
			hn,
			func() any { if alEqual(hn, "and") { return "al_and" }; return "al_or" }(),
			args,
			env,
			stbl,
			0,
			btStart,
			nil,
		)
	}
}

// Map Alien arithmetic, bitwise, and comparison primitives to their corresponding C++20 infix operator tokens.
func xarCppInfixOp(hn any) any {
	if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
		return "+"
	} else if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
		return "-"
	} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
		return "*"
	} else if (alEqual(hn, "/") || alEqual(hn, "fx/") || alEqual(hn, "f64/")) {
		return "/"
	} else if (alEqual(hn, "mod") || alEqual(hn, "fxmod") || alEqual(hn, "rem") || alEqual(hn, "%")) {
		return "%"
	} else if (alEqual(hn, "fxand") || alEqual(hn, "bit-and")) {
		return "&"
	} else if (alEqual(hn, "fxor") || alEqual(hn, "bit-or")) {
		return "|"
	} else if (alEqual(hn, "fxxor") || alEqual(hn, "bit-xor")) {
		return "^"
	} else if (alEqual(hn, "fxshl") || alEqual(hn, "shl") || alEqual(hn, "bit-shl")) {
		return "<<"
	} else if (alEqual(hn, "fxshr") || alEqual(hn, "shr") || alEqual(hn, "bit-shr")) {
		return ">>"
	} else if (alEqual(hn, "<") || alEqual(hn, "fx<") || alEqual(hn, "f64<")) {
		return "<"
	} else if (alEqual(hn, "<=") || alEqual(hn, "fx<=") || alEqual(hn, "f64<=")) {
		return "<="
	} else if (alEqual(hn, ">") || alEqual(hn, "fx>") || alEqual(hn, "f64>")) {
		return ">"
	} else if (alEqual(hn, ">=") || alEqual(hn, "fx>=") || alEqual(hn, "f64>=")) {
		return ">="
	} else if (alEqual(hn, "=") || alEqual(hn, "fx=") || alEqual(hn, "f64=")) {
		return "=="
	} else if (alEqual(hn, "!=") || alEqual(hn, "fx!=") || alEqual(hn, "f64!=") || alEqual(hn, "/=")) {
		return "!="
	} else {
		return nil
	}
}

// Check whether a C++20 infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
func xarCppCmpOpP(op any) any {
	return (alEqual(op, "<") ||
		alEqual(op, "<=") ||
		alEqual(op, ">") ||
		alEqual(op, ">=") ||
		alEqual(op, "==") ||
		alEqual(op, "!="))
}

// Check whether every AST argument in a list is a side-effect-free atom (literal or symbol).
func xarCppAllAtomsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if alTruthy(func() any {
		a := alHead(xs)
		return ((a == nil) || alEq(a, true) || numberp(a) || f64p(a) || stringp(a) || symbolp(a))
	}()) {
		return xarCppAllAtomsP(alTail(xs))
	} else {
		return nil
	}
}

// Bind each operand of a 3+ arg comparison once into `xar_cN` temporaries so non-trivial operands are never evaluated twice.
func xarCppCmpBindLoop(vals any, idx any, env any, accDecls any, accNms any) (any, any) {
	if (vals == nil) {
		return bytesConcat(reverse(accDecls)), reverse(accNms)
	} else {
		nm, env2 := xarCppEnvAlloc(alSym(alCat("xar_c", alStr(idx))), env)
		return xarCppCmpBindLoop(
			alTail(vals),
			alWrap((idx + 1)),
			env2,
			alCons(alCat("const auto ", nm, " = ", alHead(vals), "; "), accDecls),
			alCons(nm, accNms),
		)
	}
}

// Render a 3+ operand comparison, evaluating non-trivial operands once inside a single-eval IIFE.
func xarCppRenderCmpChainSafe(op any, args any, vals any, env any, stbl any) any {
	if alTruthy(xarCppAllAtomsP(args)) {
		return xarCppRenderCmpChain(op, vals, nil)
	} else {
		decls, nms := xarCppCmpBindLoop(vals, 0, env, nil, nil)
		return alCat(xarCppCapRef(stbl), "() -> bool { ", decls, "return ", xarCppRenderCmpChain(op, nms, nil), "; }()")
	}
}

// Render an Alien infix call in C++20 with UB-free floored `al_div`/`al_mod`, masked `al_shl`/`al_shr`, unsigned-wrapping `fx*`, and single-eval comparisons.
func xarCppRenderInfix(hn any, args any, env any, stbl any) any {
	op := xarCppInfixOp(hn)
	n := xarProperListLen(args)
	if (n == 0) {
		if (alEqual(hn, "+") || alEqual(hn, "fx+")) {
			return "int64_t{0}"
		} else if alEqual(hn, "f64+") {
			return "0.0"
		} else if (alEqual(hn, "*") || alEqual(hn, "fx*")) {
			return "int64_t{1}"
		} else if alEqual(hn, "f64*") {
			return "1.0"
		} else {
			return alCat(xarCppSanitizeIdent(hn, xarEnvKw(env)), "()")
		}
	} else if (n == 1) {
		a0 := xarCppRenderExpr(alHead(args), env, stbl)
		if alEqual(hn, "f64-") {
			return alCat("(-", xarCppWrapRecv(a0), ")")
		} else if alEqual(hn, "fx-") {
			return alCat("al_fx_neg(", a0, ")")
		} else if alEqual(hn, "-") {
			return alCat("al_neg(", a0, ")")
		} else if (alEqual(hn, "+") ||
			alEqual(hn, "fx+") ||
			alEqual(hn, "f64+") ||
			alEqual(hn, "*") ||
			alEqual(hn, "fx*") ||
			alEqual(hn, "f64*")) {
			return a0
		} else {
			return alCat(xarCppSanitizeIdent(hn, xarEnvKw(env)), "(", a0, ")")
		}
	} else if alEqual(hn, "/") {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return xarRenderHelperFold("al_div", alTail(vals), alHead(vals))
	} else if alEqual(hn, "fx/") {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return xarRenderHelperFold("al_fx_div", alTail(vals), alHead(vals))
	} else if (alEqual(hn, "mod") || alEqual(hn, "fxmod") || alEqual(hn, "%")) {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return xarRenderHelperFold("al_mod", alTail(vals), alHead(vals))
	} else if (alEqual(hn, "fxshl") || alEqual(hn, "shl") || alEqual(hn, "bit-shl")) {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return xarRenderHelperFold("al_shl", alTail(vals), alHead(vals))
	} else if (alEqual(hn, "fxshr") || alEqual(hn, "shr") || alEqual(hn, "bit-shr")) {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return xarRenderHelperFold("al_shr", alTail(vals), alHead(vals))
	} else if alEqual(hn, "fx+") {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return xarRenderHelperFold("al_fx_add", alTail(vals), alHead(vals))
	} else if alEqual(hn, "fx-") {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return xarRenderHelperFold("al_fx_sub", alTail(vals), alHead(vals))
	} else if alEqual(hn, "fx*") {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return xarRenderHelperFold("al_fx_mul", alTail(vals), alHead(vals))
	} else if (alTruthy(xarCppCmpOpP(op)) && (n >= 3)) {
		return xarCppRenderCmpChainSafe(op, args, xarCppRenderExprList(args, env, stbl, nil), env, stbl)
	} else {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		return alCat("(", stringJoin(vals, alCat(" ", op, " ")), ")")
	}
}

// Pair alternating key/value C++20 expressions into `{k, v}` entries for a map initializer list.
func xarCppRenderMapPairs(vals XarStrlist, acc XarStrlist) XarStrlist {
	if (vals == nil) {
		return reverse(acc)
	} else {
		k := alHead(vals)
		v := alListHeadOr(alTail(vals), "nullptr")
		rem := func() any { if pairp(alTail(vals)) { return alTail(alTail(vals)) }; return nil }()
		return xarCppRenderMapPairs(rem, alCons(alCat("{", k, ", ", v, "}"), acc))
	}
}

// Render `(map k1 v1 ...)` as a C++20 `AlMap{{k1, v1}, ...}` initializer expression.
func xarCppRenderMapExpr(args any, env any, stbl any) any {
	if (args == nil) {
		return "AlMap{}"
	} else {
		vals := xarCppRenderExprList(args, env, stbl, nil)
		pairs := xarCppRenderMapPairs(vals, nil)
		return xarFmtDelim("AlMap{", "}", pairs, "  ", true, 88)
	}
}

// Return the unqualified trailing identifier after the last `::` in a C++20 qualified name.
func xarCppShortTypeName(s any) any {
	if (!stringp(s)) {
		return ""
	} else {
		pos := xarCppLastColons(s, 0, alLen(s), -1)
		if (pos < 0) {
			return s
		} else {
			return alSub(s, alWrap((pos + 2)), alLen(s))
		}
	}
}

// Find the last `::` offset in string `s`, or -1 if absent.
func xarCppLastColons(s any, i any, n any, last any) any {
	if (alWrap((i + 1)) >= n) {
		return last
	} else if ((alAt(s, i) == 58) && (alAt(s, alWrap((i + 1))) == 58)) {
		return xarCppLastColons(s, alWrap((i + 2)), n, i)
	} else {
		return xarCppLastColons(s, alWrap((i + 1)), n, last)
	}
}

// Test whether C++20 type string `lt` matches `tname` (qualified or unqualified, optionally instantiated with `<...>`).
func xarCppTypeMatchesP(lt any, tname any) any {
	if (!(stringp(lt) && stringp(tname))) {
		return nil
	} else {
		short := xarCppShortTypeName(tname)
		return alOr(
			alEqual(lt, tname),
			func() any {
				return alOr(
					alAnd((alLen(lt) > alLen(tname)), func() any { return stringEqAt(lt, 0, alCat(tname, "<")) }),
					func() any {
						return alOr(
							alEqual(lt, short),
							func() any {
								return alAnd((alLen(lt) > alLen(short)), func() any { return stringEqAt(lt, 0, alCat(short, "<")) })
							},
						)
					},
				)
			},
		)
	}
}

// Extract `<T1, ...>` from `lt` against either qualified `tname` or its unqualified short name.
func xarCppExtractTargsAny(lt any, tname any) any {
	t1 := xarCppExtractTargs(lt, tname)
	if (alLen(t1) > 0) {
		return t1
	} else {
		return xarCppExtractTargs(lt, xarCppShortTypeName(tname))
	}
}

// Build a default `<AlVal, ...>` template argument list of arity `n` for uninstantiated zero-field generic variants.
func xarCppDefaultTargsLoop(n any, acc any) any {
	if (n <= 0) {
		return alCat("<", stringJoin(acc, ", "), ">")
	} else {
		return xarCppDefaultTargsLoop(alWrap((n - 1)), alCons("AlVal", acc))
	}
}

// Map generic ADT type parameter names (`tps`) to concrete C++20 type argument strings (`targs`).
func xarCppZipTmap(tps any, targs any, acc any) any {
	if ((tps == nil) || (targs == nil)) {
		return acc
	} else {
		return xarCppZipTmap(alTail(tps), alTail(targs), alPut(acc, alHead(tps), alHead(targs)))
	}
}

// Render ADT constructor field expressions while propagating substituted concrete field types into nested constructors and `if`s, preventing move-ctor hijacking on 1-field self-nested variants.
func xarCppRenderAdtFields(ctorHn any, isUnary any, args any, ftys any, tmap any, env any, stbl any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else if pairp(args) {
		a := alHead(args)
		ft := func() any { if pairp(ftys) { return alHead(ftys) }; return nil }()
		remFt := func() any { if pairp(ftys) { return alTail(ftys) }; return nil }()
		expF := func() any {
			if (ft == nil) {
				return nil
			} else if (symbolp(ft) && (!(tmap == nil)) && alHas(tmap, stringDowncase(alStr(ft)))) {
				return alGet(tmap, stringDowncase(alStr(ft)))
			} else if (!(tmap == nil)) {
				return xarCppRenderTypeTp(ft, xarEnvKw(env), env, stbl, tmap)
			} else {
				return xarCppRenderType(ft, xarEnvKw(env), env, stbl)
			}
		}()
		s0 := func() any { if (stringp(expF) && (alLen(expF) > 0)) { return xarCppRenderTypedExpr(a, expF, env, stbl) }; return xarCppRenderExpr(a, env, stbl) }()
		s := func() any {
			if (alTruthy(isUnary) &&
				stringp(expF) &&
				(alLen(expF) > 0) &&
				pairp(a) &&
				symbolp(alHead(a)) &&
				alEqual(alStr(alHead(a)), ctorHn)) {
				return alCat(expF, "(", s0, ")")
			} else {
				return s0
			}
		}()
		return xarCppRenderAdtFields(ctorHn, nil, alTail(args), remFt, tmap, env, stbl, alCons(s, acc))
	} else {
		return reverse(alCons(xarCppRenderExpr(args, env, stbl), acc))
	}
}

// Render an ADT variant constructor call as a C++20 aggregate brace initialization `Variant<T>{args...}`.
func xarCppRenderAdtLitTy(hn any, args any, env any, stbl any, expTy any) any {
	ak, _, _, _ := xarResolveAdtVar(hn, env, stbl)
	kw := xarEnvKw(env)
	vname0 := xarCppAdtVname(hn, env, stbl, kw)
	adtTname := func() any { if ((!(ak == nil)) && (!(stbl == nil))) { return alGet(stbl, alCat("__cpp_vgeneric_", ak)) }; return nil }()
	tarity := func() any { if ((!(ak == nil)) && (!(stbl == nil))) { return alGet(stbl, alCat("__cpp_vtarity_", ak)) }; return nil }()
	targs0 := func() any { if (!(adtTname == nil)) { return xarCppExtractTargsAny(expTy, adtTname) }; return xarCppExtractTargsAny(expTy, vname0) }()
	vinfo := func() any { if ((!(ak == nil)) && (!(stbl == nil))) { return alGet(stbl, alCat("__cpp_vinfo_", ak)) }; return nil }()
	tmap := func() any { if ((!(vinfo == nil)) && (alLen(targs0) > 0)) { return xarCppZipTmap(alHead(vinfo), xarCppSplitTargs(targs0), map[any]any{}) }; return nil }()
	ftys := func() any { if (vinfo == nil) { return nil }; return alTail(vinfo) }()
	isU := (pairp(args) && (alTail(args) == nil))
	vals := func() any { if ((!(ftys == nil)) && (!(args == nil))) { return xarCppRenderAdtFields(hn, isU, args, ftys, tmap, env, stbl, nil) }; return xarCppRenderExprList(args, env, stbl, nil) }()
	targs := func() any { if ((alLen(targs0) == 0) && (vals == nil) && numberp(tarity) && (tarity > 0)) { return xarCppDefaultTargsLoop(tarity, nil) }; return targs0 }()
	vname := alCat(vname0, targs)
	if (vals == nil) {
		return alCat(vname, "{}")
	} else {
		return alCat(vname, "{", stringJoin(vals, ", "), "}")
	}
}

// Overlay a callee module's declared names into `env`'s unqualified import map so cross-module parameter types qualify properly.
func xarCppEnvForCalleeMod(env any, calleeMod any, stbl any) any {
	if ((calleeMod == nil) || (stbl == nil) || alEqual(calleeMod, xarEnvCurmod(env))) {
		return env
	} else {
		mdefs := alGet(stbl, alCat("__mod_defs_", calleeMod))
		if (mdefs == nil) {
			return env
		} else {
			uq0 := func() any {
				m := xarEnvUnqual(env)
				if (m == nil) {
					return map[any]any{}
				} else {
					return m
				}
			}()
			uq1 := xarEnvAddKeys(uq0, calleeMod, mapKeys(mdefs))
			return xarEnvWithMod(env, xarEnvCurmod(env), xarEnvAliases(env), uq1)
		}
	}
}

// Test whether a type AST expression mentions any generic type parameter in `tpset` (so call sites never emit unbound callee type params).
func xarCppTyMentionsTpsetP(ty any, tpset any) any {
	if (tpset == nil) {
		return nil
	} else if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		return alHas(tpset, nm)
	} else if pairp(ty) {
		return alOr(
			xarCppTyMentionsTpsetP(alHead(ty), tpset),
			func() any {
				return xarCppTyMentionsTpsetP(alTail(ty), tpset)
			},
		)
	} else {
		return nil
	}
}

// Render function call arguments in C++20 while propagating expected parameter types into `nil`, tuples, lists, and generic ADT constructors.
func xarCppRenderCallArgs(xs any, ptys any, calleeTpset any, env any, tyEnv any, stbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		a := alHead(xs)
		et0 := func() any { if pairp(ptys) { return alHead(ptys) }; return nil }()
		remPt := func() any { if pairp(ptys) { return alTail(ptys) }; return nil }()
		etHead := func() any { if (pairp(et0) && symbolp(alHead(et0))) { return stringDowncase(alStr(alHead(et0))) }; return "" }()
		etIsTup := alEqual(etHead, "tuple")
		nilGeneric := alAnd(
			(a == nil),
			func() any {
				return alAnd(
					(!(et0 == nil)),
					func() any {
						return alAnd(
							xarCppTyMentionsTpsetP(et0, calleeTpset),
							func() any {
								return func() any {
									if (alEqual(etHead, "list") ||
										alEqual(etHead, "vec") ||
										alEqual(etHead, "pvec") ||
										alEqual(etHead, "map")) {
										return "{}"
									} else if alEqual(etHead, "?") {
										return "std::nullopt"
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
		strToTparam := alAnd(
			stringp(a),
			func() any {
				return alAnd((!(et0 == nil)), func() any { return xarCppTyMentionsTpsetP(et0, calleeTpset) })
			},
		)
		et := func() any { if ((!(et0 == nil)) && (!alTruthy(etIsTup)) && alTruthy(xarCppTyMentionsTpsetP(et0, calleeTpset))) { return nil }; return et0 }()
		etStr := func() any { if (et == nil) { return nil }; return xarCppRenderType(et, xarEnvKw(env), tyEnv, stbl) }()
		s := func() any {
			if stringp(nilGeneric) {
				return nilGeneric
			} else if alTruthy(strToTparam) {
				return alCat("std::string(", xarCppEscapeStr(a), ")")
			} else if (stringp(etStr) && (alLen(etStr) > 0)) {
				return xarCppRenderTypedExpr(a, etStr, env, stbl)
			} else {
				return xarCppRenderExpr(a, env, stbl)
			}
		}()
		return xarCppRenderCallArgs(alTail(xs), remPt, calleeTpset, env, tyEnv, stbl, alCons(s, acc))
	} else {
		return reverse(alCons(xarCppRenderExpr(xs, env, stbl), acc))
	}
}

// Check whether an expression produces a boxed `AlBox<T>` value (either a boxed struct accessor call or a local var with `AlBox<` type).
func xarCppExprIsBoxedP(arg any, env any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else if symbolp(arg) {
		s := xarCppEnvLookup(alStr(arg), env, stbl)
		lt := alGet(stbl, alCat("__cpp_ltype_", s))
		return alAnd(
			stringp(lt),
			func() any {
				return alOr(stringEqAt(lt, 0, "AlBox<"), func() any { return stringEqAt(lt, 0, "std::shared_ptr<") })
			},
		)
	} else if (pairp(arg) && symbolp(alHead(arg)) && (xarProperListLen(alTail(arg)) == 1)) {
		bx := alGet(stbl, "__cpp_acc_boxed")
		hn := alStr(alHead(arg))
		if ((bx == nil) || (!(alGet(xarEnvRmap(env), hn) == nil))) {
			return nil
		} else {
			tmod, mem := xarResolveModSym(hn, nil, env, stbl)
			low := func() any {
				if (!(tmod == nil)) {
					return alCat(tmod, "/", stringDowncase(mem))
				} else {
					cm := xarEnvCurmod(env)
					l0 := stringDowncase(hn)
					if ((!(cm == nil)) && alHas(bx, alCat(cm, "/", l0))) {
						return alCat(cm, "/", l0)
					} else {
						return l0
					}
				}
			}()
			return alHas(bx, low)
		}
	} else {
		return nil
	}
}

// Try to resolve a 1-arg `(struct-field x)` call into idiomatic C++20 member access `x.field` (or `x->field` for `AlBox<T>`).
func xarCppTryStructAcc(hn any, arg any, env any, stbl any) any {
	if ((stbl == nil) || (!(alGet(xarEnvRmap(env), hn) == nil))) {
		return nil
	} else {
		accs := alGet(stbl, "__cpp_accs")
		if (accs == nil) {
			return nil
		} else {
			tmod, mem := xarResolveModSym(hn, nil, env, stbl)
			low := func() any {
				if (!(tmod == nil)) {
					return alCat(tmod, "/", stringDowncase(mem))
				} else {
					cm := xarEnvCurmod(env)
					l0 := stringDowncase(hn)
					if ((!(cm == nil)) && alHas(accs, alCat(cm, "/", l0))) {
						return alCat(cm, "/", l0)
					} else {
						return l0
					}
				}
			}()
			fld := alGet(accs, low)
			if stringp(fld) {
				op := func() any { if alTruthy(xarCppExprIsBoxedP(arg, env, stbl)) { return "->" }; return "." }()
				return alCat(xarCppWrapRecv(xarCppRenderExpr(arg, env, stbl)), op, fld)
			} else {
				return nil
			}
		}
	}
}

// Try to resolve a 1-arg `(struct-p x)` or `(variant-p x)` predicate call into `al_is<Type>(x)` with proper namespace qualification.
func xarCppTryTypePred(hn any, arg any, env any, stbl any) any {
	if ((stbl == nil) || (!(alGet(xarEnvRmap(env), hn) == nil))) {
		return nil
	} else {
		preds := alGet(stbl, "__cpp_preds")
		if (preds == nil) {
			return nil
		} else {
			tmod, mem := xarResolveModSym(hn, nil, env, stbl)
			cm := xarEnvCurmod(env)
			low := func() any {
				if (!(tmod == nil)) {
					return alCat(tmod, "/", stringDowncase(mem))
				} else {
					l0 := stringDowncase(hn)
					if ((!(cm == nil)) && alHas(preds, alCat(cm, "/", l0))) {
						return alCat(cm, "/", l0)
					} else {
						return l0
					}
				}
			}()
			entry := alGet(preds, low)
			if pairp(entry) {
				pm := alHead(entry)
				pshort := alTail(entry)
				tname := func() any { if ((pm == nil) || ((!(cm == nil)) && alEqual(cm, pm))) { return pshort }; return alCat(xarCppFmtModPath(pm, xarEnvKw(env)), "::", pshort) }()
				return alCat("al_is<", tname, ">(", xarCppRenderExpr(arg, env, stbl), ")")
			} else {
				return nil
			}
		}
	}
}

// Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda returning `ret-ty` (`AlVal` or `std::tuple<AlVal, ...>`).
func xarCppRenderIifeRet(expr any, retTy any, multiRet any, env any, stbl any) any {
	cap_2 := xarCppCapRef(stbl)
	rmode := func() any { if alTruthy(multiRet) { return "ret-typed" }; return "ret" }()
	stblAny := alPut(xarCppStblInFn(stbl), "__cpp_cur_ret_ty", func() any { if alTruthy(multiRet) { return retTy }; return nil }())
	bstr := xarCppRenderStmts([]any{expr}, rmode, 1, env, stblAny, multiRet, nil)
	return alCat(cap_2, "() -> ", retTy, " {\n", bstr, "}()")
}

// Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda (`[&]` locally, `[]` at namespace scope).
func xarCppRenderIife(expr any, env any, stbl any) any {
	return xarCppRenderIifeRet(expr, "AlVal", nil, env, stbl)
}

// Check whether any `setq` inside `forms` mutates a symbol in `outer-rmap` that is not shadowed by `local-set`.
func xarCppMutatesOuterP(forms any, outerRmap any, localSet any) any {
	if (!pairp(forms)) {
		return nil
	} else if (symbolp(alHead(forms)) &&
		(alEq(alHead(forms), alSym("quote")) || alEq(alHead(forms), alSym("quasiquote")))) {
		return nil
	} else if (symbolp(alHead(forms)) &&
		alEq(alHead(forms), alSym("setq")) &&
		pairp(alTail(forms)) &&
		symbolp(alHead(alTail(forms)))) {
		nm := alStr(alHead(alTail(forms)))
		if (alHas(outerRmap, nm) && (!(alHas(localSet, nm)))) {
			return true
		} else {
			return xarCppMutatesOuterP(alTail(alTail(forms)), outerRmap, localSet)
		}
	} else {
		return alOr(
			xarCppMutatesOuterP(alHead(forms), outerRmap, localSet),
			func() any {
				return xarCppMutatesOuterP(alTail(forms), outerRmap, localSet)
			},
		)
	}
}

// Extract raw parameter name strings into a set for checking whether a lambda mutates outer captured variables.
func xarCppParamRawSet(ps any, isMacro any, acc any) any {
	if (ps == nil) {
		return acc
	} else if (pairp(ps) && symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		if pairp(alTail(ps)) {
			sym, _, _, _, _ := xarSplitTypedParam(alHead(alTail(ps)))
			if symbolp(sym) {
				return alPut(acc, alStr(sym), true)
			} else {
				return acc
			}
		} else {
			return acc
		}
	} else if pairp(ps) {
		sym, _, _, _, _ := xarSplitTypedParam(alHead(ps))
		return xarCppParamRawSet(
			alTail(ps),
			isMacro,
			func() any { if symbolp(sym) { return alPut(acc, alStr(sym), true) }; return acc }(),
		)
	} else if symbolp(ps) {
		return alPut(acc, alStr(ps), true)
	} else {
		return acc
	}
}

// Render a `(lambda ((x T) y) [-> RetType] body...)` form as a C++20 `[=](...)` lambda (`[]` at namespace scope, `[&]` only when mutating outer vars via `setq`).
func xarCppRenderLambdaExpr(params any, rest any, env any, stbl any) any {
	hasRet, rawRet, body := xarSplitDefunBody(rest)
	pnames, ptypes, hasRest, _, _, env2 := xarCppBindParams(params, nil, env, stbl)
	retTyExpr, _, _ := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stbl, xarEffTpset(nil, stbl), xarEnvToModCtx(env)) }; return alValues(nil, nil, nil) }()
	kw := xarEnvKw(env)
	b1 := func() any { if (body == nil) { return []any{nil} }; return body }()
	muts0 := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__cpp_muts") }()
	lamMuts := func() any { if (muts0 == nil) { return xarCppCollectMuts(b1, map[any]any{}) }; return muts0 }()
	pmSet := func() any { if (params == nil) { return nil }; return xarCppParamRawSet(params, nil, map[any]any{}) }()
	needRef := alAnd(
		xarCppInFnP(stbl),
		func() any {
			return alAnd(
				(!(lamMuts == nil)),
				func() any {
					return alAnd(
						(alLen(mapKeys(lamMuts)) > 0),
						func() any {
							return xarCppMutatesOuterP(
								b1,
								xarEnvRmap(env),
								func() any { if (pmSet == nil) { return map[any]any{} }; return pmSet }(),
							)
						},
					)
				},
			)
		},
	)
	cap_2 := func() any {
		if (!alTruthy(xarCppInFnP(stbl))) {
			return "[]"
		} else if alTruthy(needRef) {
			return "[&]"
		} else {
			return "[=]"
		}
	}()
	usedSyms := func() any { if (pmSet == nil) { return map[any]any{} }; return xarCppCollectFormRefsIn(b1, pmSet, map[any]any{}) }()
	pstr := xarCppFmtParamsDef(pnames, ptypes, params, hasRest, usedSyms, nil)
	multiRet := alAnd(hasRet, func() any { return xarCppMultiRetTyP(retTyExpr) })
	retAnn := func() any { if alTruthy(hasRet) { return xarCppRenderRetTypeTp(retTyExpr, kw, env2, stbl, nil) }; return "AlVal" }()
	retMode := func() any { if (alEqual(retAnn, "AlVal") || (alLen(retAnn) == 0)) { return "ret" }; return "ret-typed" }()
	stblFn0 := xarCppRecordParamTypes(pnames, ptypes, xarCppStblInFn(stbl))
	stblFn := xarCppRecordParamLists(pnames, params, nil, env2, stblFn0)
	stblM := alPut(stblFn, "__cpp_muts", func() any { if (alLen(mapKeys(lamMuts)) == 0) { return nil }; return lamMuts }())
	stblBody := func() any { if (alEqual(retMode, "ret-typed") && (!alTruthy(multiRet))) { return alPut(stblM, "__cpp_cur_ret_ty", retAnn) }; return alPut(stblM, "__cpp_cur_ret_ty", nil) }()
	bstr := xarCppRenderStmts(b1, retMode, 1, env2, stblBody, multiRet, nil)
	return alCat(cap_2, "(", pstr, ") -> ", retAnn, " {\n", bstr, "}")
}

// Check whether an expression unconditionally yields `int64_t` regardless of operand types so matching `if` branches can emit bare `?:`.
func xarCppStaticIntExprP(e any, env any) any {
	if numberp(e) {
		return ((e <= 9223372036854775807) && (e >= -9223372036854775808))
	} else if (pairp(e) && symbolp(alHead(e))) {
		hn := alStr(alHead(e))
		return ((alGet(xarEnvRmap(env), hn) == nil) &&
			(alEqual(hn, "len") ||
				alEqual(hn, "string-length") ||
				alEqual(hn, "vec-len") ||
				alEqual(hn, "i64-vec-len") ||
				alEqual(hn, "i32-vec-len") ||
				alEqual(hn, "u8-vec-len") ||
				alEqual(hn, "string-find") ||
				alEqual(hn, "bytes-find-byte") ||
				alEqual(hn, "bytes-skip-ws") ||
				alEqual(hn, "bytes-u32-at") ||
				alEqual(hn, "int") ||
				alEqual(hn, "f64->int")))
	} else {
		return nil
	}
}

// Infer a statically known non-`AlVal` C++20 type for `e` when guaranteed identical across branches (preventing `AlVal` ternary ambiguity).
func xarCppStaticTy(e any, env any, stbl any) any {
	if alTruthy(xarCppStaticIntExprP(e, env)) {
		return "int64_t"
	} else if alTruthy(xarCppStaticBoolP(e, env, stbl)) {
		return "bool"
	} else if f64p(e) {
		return "double"
	} else if (pairp(e) && alEq(alHead(e), alSym("quote")) && symbolp(alHead(alTail(e)))) {
		return "AlSym"
	} else if (symbolp(e) && (!(e == nil)) && (!(alEq(e, true))) && (!(stbl == nil))) {
		lt := xarCppResolveAlias(
			alGet(stbl, alCat("__cpp_ltype_", xarCppEnvLookup(alStr(e), env, stbl))),
			env,
			stbl,
		)
		if (stringp(lt) &&
			(!(alEqual(lt, "AlVal"))) &&
			(!(alEqual(lt, "auto"))) &&
			(!(alTruthy(stringEqAt(lt, 0, "AlBox<"))))) {
			return lt
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check whether two simple inline `if` branches have guaranteed-identical non-`AlVal` C++20 types safe for bare `?:`.
func xarCppTernarySameKindP(a any, b any, env any, stbl any) any {
	return alOr(
		(stringp(a) && stringp(b)),
		func() any {
			return func() any {
				ta := xarCppStaticTy(a, env, stbl)
				tb := xarCppStaticTy(b, env, stbl)
				return (stringp(ta) && stringp(tb) && alEqual(ta, tb))
			}()
		},
	)
}

// Render each element of a `(vec ...)` expression using matching tuple element types when known.
func xarCppRenderTupleArgs(xs any, etys any, env any, stbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		et := func() any { if pairp(etys) { return alHead(etys) }; return nil }()
		remEt := func() any { if pairp(etys) { return alTail(etys) }; return nil }()
		s := func() any { if (stringp(et) && (alLen(et) > 0)) { return xarCppRenderTypedExpr(alHead(xs), et, env, stbl) }; return xarCppRenderExpr(alHead(xs), env, stbl) }()
		return xarCppRenderTupleArgs(alTail(xs), remEt, env, stbl, alCons(s, acc))
	} else {
		return reverse(alCons(xarCppRenderExpr(xs, env, stbl), acc))
	}
}

// Render a C++20 expression in typed value/return position, adapting `nil`, `bool`, strings, lists, tuples, pairs, optional narrowing, and generic ADT constructors.
func xarCppRenderTypedExpr(expr any, rty any, env any, stbl any) any {
	rtyRes := xarCppResolveAlias(rty, env, stbl)
	isOpt := alAnd(stringp(rtyRes), func() any { return stringEqAt(rtyRes, 0, "std::optional<") })
	isVec := alAnd(stringp(rtyRes), func() any { return stringEqAt(rtyRes, 0, "std::vector<") })
	isMap := alAnd(
		stringp(rtyRes),
		func() any {
			return alOr(
				alEqual(rtyRes, "AlMap"),
				func() any {
					return stringEqAt(rtyRes, 0, "std::unordered_map<")
				},
			)
		},
	)
	isPair := alAnd(stringp(rtyRes), func() any { return stringEqAt(rtyRes, 0, "std::pair<") })
	tupEts := xarCppTupleElemTys(rtyRes)
	if ((expr == nil) && alTruthy(isOpt)) {
		return "std::nullopt"
	} else if ((expr == nil) && alEqual(rtyRes, "bool")) {
		return "false"
	} else if ((expr == nil) && (alTruthy(isVec) || alTruthy(isMap))) {
		return "{}"
	} else if (alTruthy(isMap) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		((alEqual(alStr(alHead(expr)), "make-map") && (alTail(expr) == nil)) ||
			(alEqual(alStr(alHead(expr)), "map") && (alTail(expr) == nil)))) {
		return "{}"
	} else if (alEqual(rtyRes, "bool") &&
		(!(pairp(expr) && symbolp(alHead(expr)) && alTruthy(xarCppCompoundFormP(expr))))) {
		return xarCppRenderCond(expr, env, stbl)
	} else if ((!(tupEts == nil)) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alTruthy(xarStrEq2(alStr(alHead(expr)), "vec", "__xa_vec_lit"))) {
		vals := xarCppRenderTupleArgs(alTail(expr), tupEts, env, stbl, nil)
		return xarFmtDelim("std::make_tuple(", ")", vals, "  ", nil, 88)
	} else if (alTruthy(isPair) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEqual(alStr(alHead(expr)), "cons") &&
		(xarProperListLen(alTail(expr)) == 2)) {
		return alCat(rty, "{", xarCppRenderExpr(alHead(alTail(expr)), env, stbl), ", ", xarCppRenderExpr(alHead(alTail(alTail(expr))), env, stbl), "}")
	} else if (alTruthy(isVec) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		(alEqual(alStr(alHead(expr)), "list") ||
			alEqual(alStr(alHead(expr)), "vec") ||
			alEqual(alStr(alHead(expr)), "__xa_vec_lit"))) {
		vals := xarCppRenderExprList(alTail(expr), env, stbl, nil)
		if (vals == nil) {
			return alCat(rty, "{}")
		} else {
			return xarFmtDelim(alCat(rty, "{"), "}", vals, "  ", true, 88)
		}
	} else if (alEqual(rtyRes, "std::string") &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEqual(alStr(alHead(expr)), "if") &&
		(xarProperListLen(alTail(expr)) >= 2)) {
		args := alTail(expr)
		aTh := alHead(alTail(args))
		aEl := func() any { if pairp(alTail(alTail(args))) { return alHead(alTail(alTail(args))) }; return nil }()
		c := xarCppRenderCond(alHead(args), env, stbl)
		th := xarCppRenderExpr(aTh, env, stbl)
		el := func() any { if pairp(alTail(alTail(args))) { return xarCppRenderExpr(aEl, env, stbl) }; return "\"\"" }()
		if (alTruthy(xarStrContainsP(c, "\n")) ||
			alTruthy(xarStrContainsP(th, "\n")) ||
			alTruthy(xarStrContainsP(el, "\n")) ||
			alTruthy(xarCppCompoundFormP(aTh)) ||
			alTruthy(xarCppCompoundFormP(aEl))) {
			return xarCppRenderExpr(expr, env, stbl)
		} else {
			return alCat("(", c, " ? al_str(", th, ") : al_str(", el, "))")
		}
	} else if (stringp(rtyRes) &&
		(alLen(rtyRes) > 0) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alTruthy(xarAdtCtorHeadP(alStr(alHead(expr)), env, stbl))) {
		return xarCppRenderAdtLitTy(alStr(alHead(expr)), alTail(expr), env, stbl, rtyRes)
	} else if (stringp(rtyRes) &&
		(alLen(rtyRes) > 0) &&
		symbolp(expr) &&
		(alGet(xarEnvRmap(env), alStr(expr)) == nil) &&
		alTruthy(xarAdtZeroFieldInP(expr, env, stbl))) {
		return xarCppRenderAdtLitTy(alStr(expr), nil, env, stbl, rtyRes)
	} else if (stringp(rtyRes) &&
		(alLen(rtyRes) > 0) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		(!(xarT15CppGenericTargs(alStr(alHead(expr)), rtyRes, env, stbl) == nil))) {
		hn := alStr(alHead(expr))
		targs := xarT15CppGenericTargs(hn, rtyRes, env, stbl)
		fn := xarCppEnvLookup(hn, env, stbl)
		vals := xarCppRenderExprList(alTail(expr), env, stbl, nil)
		return xarFmtDelim(alCat(fn, targs, "("), ")", vals, "  ", nil, 88)
	} else if (stringp(rtyRes) &&
		(alLen(rtyRes) > 0) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		alTruthy(func() any {
			hn := alStr(alHead(expr))
			rc := xarStripBlkCmts(rtyRes)
			return alAnd(
				alOr(
					xarStrEq2(hn, "get", "map-get"),
					func() any {
						return xarStrEq2(hn, "get-or", "map-get-or")
					},
				),
				func() any {
					return ((!(alEqual(rc, "AlVal"))) && (!(alEqual(rc, "auto"))) && (!(alEqual(rc, "void"))))
				},
			)
		}())) {
		return alCat("al_narrow<", xarStripBlkCmts(rtyRes), ">(", xarCppRenderExpr(expr, env, stbl), ")")
	} else if (symbolp(expr) && stringp(rtyRes) && (alLen(rtyRes) > 0) && (!(stbl == nil))) {
		v := xarCppRenderExpr(expr, env, stbl)
		lt0 := xarCppBindingTy(v, stbl)
		lt := xarCppResolveAlias(lt0, env, stbl)
		rtyC := xarStripBlkCmts(rtyRes)
		ltC := func() any { if stringp(lt) { return xarStripBlkCmts(lt) }; return nil }()
		if ((!alTruthy(isOpt)) &&
			(!(alEqual(rtyC, "AlVal"))) &&
			stringp(ltC) &&
			alTruthy(stringEqAt(ltC, 0, "std::optional<"))) {
			if (alEqual(ltC, "std::optional<>") || alEqual(ltC, alCat("std::optional<", rtyC, ">"))) {
				return alCat("(*", v, ")")
			} else {
				return alCat("al_narrow<", rty, ">(", v, ")")
			}
		} else if (alTruthy(isVec) &&
			stringp(ltC) &&
			alTruthy(stringEqAt(ltC, 0, "std::vector<")) &&
			(!(alEqual(ltC, rtyC)))) {
			return alCat("al_narrow<", rty, ">(", v, ")")
		} else if (alTruthy(isOpt) &&
			stringp(ltC) &&
			((alTruthy(stringEqAt(ltC, 0, "std::optional<")) &&
					(!(alEqual(ltC, "std::optional<>"))) &&
					(!(alEqual(ltC, rtyC)))) ||
				alEqual(ltC, "AlVal") ||
				alEqual(ltC, "auto"))) {
			return alCat("al_narrow<", rty, ">(", v, ")")
		} else if (alEqual(ltC, "auto") &&
			(!(alEqual(rtyC, "auto"))) &&
			(!(alEqual(rtyC, "void"))) &&
			(!(alEqual(rtyC, "AlVal")))) {
			return alCat("al_narrow<", rty, ">(", v, ")")
		} else {
			return v
		}
	} else {
		return xarCppRenderExpr(expr, env, stbl)
	}
}

// Render a C++20 expression in tail return position, propagating the enclosing function's concrete return type.
func xarCppRenderRetExpr(expr any, env any, stbl any) any {
	rty := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__cpp_cur_ret_ty") }()
	s := xarCppRenderTypedExpr(expr, rty, env, stbl)
	if alTruthy(xarCppRetNeedsNarrowP(expr, rty, s, env, stbl)) {
		return alCat("al_narrow<", rty, ">(", s, ")")
	} else {
		return s
	}
}

// Declared C++20 type of a bound name, preferring the `match`-visible local type and falling back to
// the parameter type recorded for the dynamic `AlVal` bindings `match` deliberately skips.
func xarCppBindingTy(nm any, stbl any) any {
	if ((stbl == nil) || (!stringp(nm))) {
		return nil
	} else {
		lt := alGet(stbl, alCat("__cpp_ltype_", nm))
		if stringp(lt) {
			return lt
		} else {
			return alGet(stbl, alCat("__cpp_vty_", nm))
		}
	}
}

// True when a rendered C++20 type name is a declared alias of a closed union, so its spelling is an
// `AlVal` whose scalar conversions are `explicit` even though the alias name hides that.
func xarCppDynAliasP(lt any, stbl any) any {
	return alAnd(
		stringp(lt),
		func() any {
			return alAnd(
				(!(stbl == nil)),
				func() any {
					return func() any {
						tgt := alGet(stbl, alCat("__type_target_", stringDowncase(lt)))
						return alAnd(
							(!(tgt == nil)),
							func() any {
								return func() any {
									c := xarCanonOrNilTy(tgt)
									return alOr(
										xarTyOptP(c),
										func() any {
											return (pairp(c) &&
												symbolp(alHead(c)) &&
												(!(alHead(c) == nil)) &&
												alEqual(stringDowncase(alStr(alHead(c))), "or"))
										},
									)
								}()
							},
						)
					}()
				},
			)
		},
	)
}

// True when a tail `return <name>;` needs an explicit `al_narrow<R>` conversion: C++20 declares the
// `AlVal` scalar conversions `explicit` and `std::optional<T>` never converts to `T` at all, so a
// union or nullable binding that a preceding predicate test narrowed would not compile bare.
func xarCppRetNeedsNarrowP(expr any, rty any, s any, env any, stbl any) any {
	return alAnd(
		stringp(rty),
		func() any {
			return alAnd(
				(alLen(rty) > 0),
				func() any {
					return alAnd(
						(!(alEqual(rty, "auto"))),
						func() any {
							return alAnd(
								(!(alEqual(rty, "void"))),
								func() any {
									return alAnd(
										(!(alTruthy(stringEqAt(rty, 0, "AlVal")))),
										func() any {
											return alAnd(
												(!(expr == nil)),
												func() any {
													return alAnd(
														symbolp(expr),
														func() any {
															return alAnd(
																alEqual(s, xarCppEnvLookup(alStr(expr), env, stbl)),
																func() any {
																	return func() any {
																		lt := xarCppBindingTy(s, stbl)
																		return alAnd(
																			stringp(lt),
																			func() any {
																				return alAnd(
																					(!(alEqual(lt, rty))),
																					func() any {
																						return alOr(
																							alEqual(lt, "auto"),
																							func() any {
																								return alOr(
																									stringEqAt(lt, 0, "AlVal"),
																									func() any {
																										return alOr(stringEqAt(lt, 0, "std::optional<"), func() any { return xarCppDynAliasP(lt, stbl) })
																									},
																								)
																							},
																						)
																					},
																				)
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
}

// Split rendered C++20 call arguments into `k` fixed leading arguments plus one braced
// `{...}` tail, so a call to a variadic `&rest` function matches the single
// `const std::vector<T>&` parameter its rendered signature declares.
func xarCppPackArgsLoop(vals any, k any, acc any) any {
	if (k <= 0) {
		return reverse(alCons(alCat("{", stringJoin(vals, ", "), "}"), acc))
	} else {
		return xarCppPackArgsLoop(alTail(vals), alWrap((k - 1)), alCons(alHead(vals), acc))
	}
}

// Pack a C++20 call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
// calls that supply fewer arguments than the callee's fixed parameters.
func xarCppPackArgs(vals any, k any) any {
	if ((k < 0) || (xarProperListLen(vals) < k)) {
		return vals
	} else {
		return xarCppPackArgsLoop(vals, k, nil)
	}
}

// Render a call to a user-defined function, resolving the callee's prescanned parameter types (in
// callee module scope) so bare ADT variant arguments and variadic `&rest` tails render against the
// signature they target.
func xarCppRenderUserCall(hn any, args any, env any, stbl any) any {
	fn := xarCppEnvLookup(hn, env, stbl)
	ptmap := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__cpp_fn_ptys") }()
	entry := func() any {
		if (ptmap == nil) {
			return nil
		} else {
			cm := xarEnvCurmod(env)
			if ((bytesFindByte(hn, 0, 47) < 0) &&
				alTruthy(func() any {
					uq := xarEnvUnqual(env)
					return ((uq == nil) || (!(alHas(uq, stringDowncase(hn)))))
				}())) {
				low := stringDowncase(hn)
				h1 := func() any { if (cm == nil) { return nil }; return alGet(ptmap, alCat(cm, "/", low)) }()
				if (!(h1 == nil)) {
					return h1
				} else {
					return alGet(ptmap, low)
				}
			} else {
				tmod, mem := xarResolveModSym(hn, nil, env, stbl)
				if (!(tmod == nil)) {
					return alGet(ptmap, alCat(tmod, "/", stringDowncase(mem)))
				} else {
					low := stringDowncase(hn)
					h1 := func() any { if (cm == nil) { return nil }; return alGet(ptmap, alCat(cm, "/", low)) }()
					if (!(h1 == nil)) {
						return h1
					} else {
						return alGet(ptmap, low)
					}
				}
			}
		}
	}()
	vals0 := func() any {
		if (entry == nil) {
			return xarCppRenderExprList(args, env, stbl, nil)
		} else {
			tyEnv := xarCppEnvForCalleeMod(env, alAt(entry, 0), stbl)
			return xarCppRenderCallArgs(args, alAt(entry, 2), alAt(entry, 1), env, tyEnv, stbl, nil)
		}
	}()
	vals := xarCppPackArgs(vals0, xarVarfnCallK(hn, env, stbl, "cpp"))
	return xarFmtDelim(alCat(fn, "("), ")", vals, "  ", nil, 88)
}

// Render an indexed lookup (`at`/`vec-ref`/`nth`), emitting compile-time `al_at_c<K>(c)` for non-negative integer literals (supporting `std::tuple`).
func xarCppRenderIndexCall(fnDyn any, cAst any, iAst any, env any, stbl any) any {
	cs := xarCppRenderExpr(cAst, env, stbl)
	if (numberp(iAst) && (iAst >= 0) && (iAst <= 64)) {
		return alCat("al_at_c<", alStr(iAst), ">(", cs, ")")
	} else {
		return alCat(fnDyn, "(", cs, ", ", xarCppRenderExpr(iAst, env, stbl), ")")
	}
}

// Render indexed access and primitive runtime calls before compound expressions.
// local
func xarCppRenderPrimitiveCall(expr any, hn string, args any, n int64, env any, stbl any) string {
	return xarCgeMCond(
		hn,
		n,
		xarCppMCall(args, env, stbl),
		((alEqual(hn, "at") || alEqual(hn, "char-code-at") || alEqual(hn, "byte") || alEqual(hn, "elt")) &&
			(n == 2))(xarCppRenderIndexCall("al_at", alHead(args), alHead(alTail(args)), env, stbl)),
		"al_at_c<0>"(1, "char-code"),
		"al_string_ref"(2, "string-ref"),
		(alEqual(hn, "nth") && (n == 2))(xarCppRenderIndexCall("al_nth", alHead(args), alHead(alTail(args)), env, stbl)),
		((alEqual(hn, "vec-ref") ||
				alEqual(hn, "pvec-ref") ||
				alEqual(hn, "xa-pvec-ref") ||
				alEqual(hn, "i64-vec-ref") ||
				alEqual(hn, "f64-vec-ref") ||
				alEqual(hn, "f32-vec-ref") ||
				alEqual(hn, "i32-vec-ref") ||
				alEqual(hn, "u8-vec-ref")) &&
			(n == 2))(xarCppRenderIndexCall("al_vec_ref", alHead(args), alHead(alTail(args)), env, stbl)),
		"al_i64_vec_from_list"(1, "i64-vec-from-list"),
		"al_f64_vec_from_list"(1, "f64-vec-from-list"),
		"al_f32_vec_from_list"(1, "f32-vec-from-list"),
		"al_i32_vec_from_list"(1, "i32-vec-from-list"),
		"al_u8_vec_from_list"(1, "u8-vec-from-list"),
		"al_vec_sum"(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
		"al_i32_vec_make"(2, "i32-vec-make"),
		"al_i64_vec_make"(2, "i64-vec-make"),
		"al_f64_vec_make"(2, "f64-vec-make"),
		"al_f32_vec_make"(2, "f32-vec-make"),
		"al_u8_vec_make"(2, "u8-vec-make"),
		"al_vec_make"(2, "vec-make"),
		"al_vec_set"(
			3,
			"vec-set",
			"pvec-set",
			"i32-vec-set",
			"i64-vec-set",
			"f64-vec-set",
			"f32-vec-set",
			"u8-vec-set",
		),
		"al_vec_push"(2, "vec-push", "pvec-push"),
		"al_vec_dot"(2, "i32-vec-dot", "i64-vec-dot", "f64-vec-dot", "f32-vec-dot"),
		"al_u8_vec_find"(3, "u8-vec-find"),
		"al_get"(2, "map-get", "get"),
		"al_map_get_or"(3, "map-get-or", "get-or"),
		"al_map_fold"(3, "map-fold"),
		"al_vec_get_or"(3, "vec-get-or", "pvec-get-or"),
		"al_list_head_or"(2, "list-head-or"),
		"al_has"(2, "map-has", "has"),
		"al_put"(3, "map-put", "put"),
		"al_del"(2, "map-del", "del"),
		"al_map_keys"(1, "map-keys"),
		"al_map_vals"(1, "map-vals"),
		"al_sub"(3, "slice", "substring", "sub", "vec-slice"),
		"al_len"(
			1,
			"string-length",
			"vec-len",
			"pvec-len",
			"xa-pvec-len",
			"map-len",
			"length",
			"slice-len",
			"bytes-len",
			"i64-vec-len",
			"f64-vec-len",
			"f32-vec-len",
			"i32-vec-len",
			"u8-vec-len",
			"len",
		),
		(xarStrEq2(hn, "string-append", "cat"))(
			func() any {
				vals := xarCppRenderExprList(args, env, stbl, nil)
				if (vals == nil) {
					return "std::string{}"
				} else if (alTail(vals) == nil) {
					return alHead(vals)
				} else {
					return alCat("al_cat(", stringJoin(vals, ", "), ")")
				}
			}(),
		),
		"al_str"(1, "str", "number-to-string", "symbol-to-string", "f64->str", "f64-to-str"),
		"al_sym"(1, "string-to-symbol", "sym"),
		"al_int"(1, "int", "string-to-number", "f64->int", "f64-to-int"),
		"al_f64"(1, "f64", "int->f64", "int-to-f64"),
		"al_is_pair"(1, "pairp"),
		"al_is_vec"(1, "vecp", "pvecp", "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
		"al_is_sym"(1, "symbolp"),
		"al_is_str"(1, "stringp"),
		"al_is_int"(1, "numberp"),
		"al_is_f64"(1, "f64p"),
		"al_is_map"(1, "mapp"),
		"al_is_list"(1, "listp"),
		"al_is_future"(1, "futurep"),
		"al_is_pid"(1, "pidp"),
		"al_is_fn"(1, "fnp"),
		"al_reverse"(1, "reverse"),
		(alEqual(hn, "append") && (n >= 2))(
			func() any {
				vals := xarCppRenderExprList(args, env, stbl, nil)
				return xarRenderHelperFold("al_append", alTail(vals), alHead(vals))
			}(),
		),
		"al_sha256"(1, "sha256"),
		"al_hmac_sha256"(2, "hmac-sha256"),
		"al_member"(2, "member"),
		"al_assoc"(2, "assoc"),
		"al_format_sexp"(1, "format-sexp"),
		"al_string_join"(2, "string-join"),
		"al_string_downcase"(1, "string-downcase"),
		"al_string_find"(3, "string-find"),
		"al_string_eq_at"(3, "string-eq-at"),
		"al_bytes_concat"(1, "bytes-concat"),
		"al_bytes_byte"(1, "bytes-byte"),
		"al_bytes_find_byte"(3, "bytes-find-byte"),
		"al_bytes_skip_ws"(2, "bytes-skip-ws"),
		"al_bytes_scan_atom"(2, "bytes-scan-atom"),
		"al_bytes_u32_at"(2, "bytes-u32-at"),
		"al_bytes_u32"(1, "bytes-u32"),
		"al_bytes_u64"(1, "bytes-u64"),
		"al_bytes_u16"(1, "bytes-u16"),
		"al_bytes_i64"(1, "bytes-i64"),
		"al_bytes_write_file"(2, "bytes-write-file"),
		"al_bytes_read_file"(1, "bytes-read-file"),
		"al_try"(1, "xa-try"),
		"al_parse_lisp"(1, "parse-lisp"),
		"al_try_parse_lisp"(1, "try-parse-lisp", "xa-std-parse-lisp-try"),
		"al_read_file"(1, "read-file", "mmap-file"),
		"al_jit_call"(GtEq(2), "xa-jit-call"),
		"al_write_file"(2, "write-file"),
		"al_write_stdout"(1, "write-stdout"),
		"al_write_stderr"(1, "write-stderr"),
		"al_print_err"(1, "print-err"),
		"al_sys_exec"(2, "sys-exec"),
		"al_sys_time_ns"(0, "sys-time-ns"),
		"al_sys_wall_seconds"(0, "sys-wall-seconds"),
		"al_sys_stat"(1, "sys-stat"),
		"al_sys_argv"(0, "sys-argv"),
		"al_sys_env"(1, "sys-env"),
		"al_sys_mkdir"(1, "sys-mkdir"),
		"al_sys_unlink"(1, "sys-unlink"),
		"al_sys_rmdir"(1, "sys-rmdir"),
		"al_sys_exit"(1, "sys-exit"),
		"al_sys_getpid"(0, "sys-getpid"),
		"al_sys_sleep_ms"(1, "sys-sleep-ms"),
		"al_self"(0, "self"),
		"al_make_pid"(2, "make-pid"),
		"al_spawn"(GtEq(1), "spawn"),
		"al_send"(2, "send"),
		"al_recv"(0, "recv"),
		"al_monitor"(1, "monitor"),
		"al_node_listen"(GtEq(1), "node-listen"),
		"al_node_connect"(GtEq(1), "node-connect"),
		"al_node_send"(GtEq(2), "node-send"),
		"al_pmap"(2, "pmap", "pmap-vec"),
		"al_pfold"(3, "pfold"),
		"al_abs"(1, "abs"),
		"al_min"(2, "min"),
		"al_max"(2, "max"),
		"al_sqrt"(1, "sqrt"),
		"al_floor"(1, "floor"),
		"al_ceil"(1, "ceil"),
		"al_round"(1, "round"),
		"al_print"(1, "print"),
		t(xarCppRenderCompoundCall(expr, hn, args, n, env, stbl)),
	)
}

// Render constructors and compound expressions, falling back to scoped user calls.
// local
func xarCppRenderCompoundCall(expr any, hn string, args any, n int64, env any, stbl any) string {
	return xarCgeMCond(
		hn,
		n,
		xarCppMCall(args, env, stbl),
		"al_cons"(2, "cons"),
		"al_head"(1, "car"),
		"al_tail"(1, "cdr"),
		"al_head(al_tail("("))")(1, "cadr"),
		"al_tail(al_tail("("))")(1, "cddr"),
		"al_head(al_head("("))")(1, "caar"),
		"al_tail(al_head("("))")(1, "cdar"),
		"al_head(al_tail(al_tail("(")))")(1, "caddr"),
		(alEqual(hn, "list") && (n == 0))("nullptr"),
		(alEqual(hn, "list"))(
			func() any {
				de := xarT18bCppDynListElem(args, env, stbl)
				if (!(de == nil)) {
					return xarFmtDelim(
						alCat("std::vector<", de, ">{"),
						"}",
						xarCppRenderExprList(args, env, stbl, nil),
						"  ",
						true,
						88,
					)
				} else {
					return xarFmtDelim("al_list(", ")", xarCppRenderExprList(args, env, stbl, nil), "  ", nil, 88)
				}
			}(),
		),
		(alEqual(hn, "vec") || alEqual(hn, "pvec"))(
			func() any {
				de := xarT18bCppDynListElem(args, env, stbl)
				return xarFmtDelim(
					alCat("std::vector<", func() any { if (de == nil) { return "AlVal" }; return de }(), ">{"),
					"}",
					xarCppRenderExprList(args, env, stbl, nil),
					"  ",
					true,
					88,
				)
			}(),
		),
		(alEqual(hn, "make-map") && (n == 0))("AlMap{}"),
		(alEqual(hn, "map"))(xarCppRenderMapExpr(args, env, stbl)),
		(alEqual(hn, "funcall") && (n >= 1))(
			func() any {
				f := xarCppWrapRecv(xarCppRenderExpr(alHead(args), env, stbl))
				vals0 := xarCppRenderExprList(alTail(args), env, stbl, nil)
				restVals := xarCppPackArgs(vals0, xarLamvarCallK(alHead(args), stbl))
				return alCat(f, "(", stringJoin(restVals, ", "), ")")
			}(),
		),
		(alEqual(hn, "apply") && (n == 2))(
			func() any {
				if (symbolp(alHead(args)) &&
					alEqual(alStr(alHead(args)), "vec") &&
					(alGet(xarEnvRmap(env), "vec") == nil)) {
					return alCat("al_vec_from_list(", xarCppRenderExpr(alHead(alTail(args)), env, stbl), ")")
				} else {
					return alCat("al_apply(", xarCppRenderExpr(alHead(args), env, stbl), ", ", xarCppRenderExpr(alHead(alTail(args)), env, stbl), ")")
				}
			}(),
		),
		(alEqual(hn, "future") && (n >= 1))(
			func() any {
				cap_2 := xarCppCapVal(stbl)
				stblIn := alPut(xarCppStblInFn(stbl), "__cpp_cur_ret_ty", nil)
				bstr := xarCppRenderStmts(args, "ret", 1, env, stblIn, nil, nil)
				return alCat("al_future(", cap_2, "() -> AlVal {\n", bstr, "})")
			}(),
		),
		"al_force"(1, "force"),
		(alEqual(hn, "values"))(
			func() any {
				vals := xarCppRenderExprList(args, env, stbl, nil)
				if (vals == nil) {
					return "nullptr"
				} else if (alTail(vals) == nil) {
					return alHead(vals)
				} else {
					return alCat("al_values(", stringJoin(vals, ", "), ")")
				}
			}(),
		),
		(alEqual(hn, "lambda"))(func() any { if pairp(args) { return xarCppRenderLambdaExpr(alHead(args), alTail(args), env, stbl) }; return xarCppRenderLambdaExpr(nil, nil, env, stbl) }()),
		(alEqual(hn, "catch-return"))(
			func() any {
				cap_2 := xarCppCapRef(stbl)
				stblIn := alPut(xarCppStblInFn(stbl), "__cpp_cur_ret_ty", nil)
				bstr := xarCppRenderStmts(
					func() any { if (args == nil) { return []any{nil} }; return args }(),
					"ret",
					1,
					env,
					stblIn,
					nil,
					nil,
				)
				return alCat("al_catch_return(", cap_2, "() -> AlVal {\n", bstr, "})")
			}(),
		),
		(alEqual(hn, "return-val"))(alCat("al_return_val(", func() any { if (args == nil) { return "nullptr" }; return xarCppRenderExpr(alHead(args), env, stbl) }(), ")")),
		(alEqual(hn, "error"))(
			func() any {
				vals := xarCppRenderExprList(args, env, stbl, nil)
				return alCat("al_error(", alListHeadOr(vals, "\"error\""), ")")
			}(),
		),
		(alEqual(hn, "let") ||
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
			alEqual(hn, "while"))(
			func() any {
				if (alEqual(hn, "setq") && (!((xarProperListLen(args) == 2) && symbolp(alHead(args))))) {
					return "nullptr"
				} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) && (!(pairp(args) && pairp(alTail(args))))) {
					return "nullptr"
				} else if ((alEqual(hn, "let") ||
						alEqual(hn, "par-let") ||
						alEqual(hn, "let*") ||
						alEqual(hn, "case") ||
						alEqual(hn, "match") ||
						alEqual(hn, "recv-match") ||
						alEqual(hn, "while")) &&
					(!pairp(args))) {
					return "nullptr"
				} else {
					return xarCppRenderIife(expr, env, stbl)
				}
			}(),
		),
		(xarT21aCallP(hn, env, stbl))(xarT21aCppCall(hn, args, env, stbl)),
		(xarAdtCtorHeadP(hn, env, stbl))(xarCppRenderAdtLit(hn, args, env, stbl)),
		t(
			func() any {
				accHit := func() any { if (n == 1) { return xarCppTryStructAcc(hn, alHead(args), env, stbl) }; return nil }()
				if (!(accHit == nil)) {
					return accHit
				} else {
					predHit := func() any { if (n == 1) { return xarCppTryTypePred(hn, alHead(args), env, stbl) }; return nil }()
					if (!(predHit == nil)) {
						return predHit
					} else {
						return xarCppRenderUserCall(hn, args, env, stbl)
					}
				}
			}(),
		),
	)
}

// Resolve shadowed calls, quotation, and operators before dispatching other C++20 calls.
func xarCppRenderBuiltinExpr(expr any, env any, stbl any) any {
	hd := alHead(expr)
	args := alTail(expr)
	hn := alStr(hd)
	n := xarProperListLen(args)
	return xarCgeMCond(
		hn,
		n,
		xarCppMCall(args, env, stbl),
		(alEqual(hn, "__xar_t15_call"))(xarT15CppRenderCall(args, env, stbl)),
		(alEqual(hn, "__xar_t18b_dyn_pack"))(xarT18bCppDynPack(args, env, stbl)),
		(alEqual(hn, "__xar_t18b_dyn_call"))(xarT18bCppDynCall(args, env, stbl)),
		(alEqual(hn, "__xar_t21_vecop"))(xarT21RenderCpp(args, env, stbl)),
		((!alTruthy(xarCppSpecialHeadP(hn))) && (!(alGet(xarEnvRmap(env), hn) == nil)))(xarCppRenderUserCall(hn, args, env, stbl)),
		xarFpxBuiltinP(hn)(xarCppMCall(alCat(xarFpxHelper(hn, n, "cpp"), "("), ")", args, env, stbl)),
		(alEqual(hn, "quote"))(func() any { if pairp(args) { return xarCppRenderQuote(alHead(args)) }; return "nullptr" }()),
		(alEqual(hn, "quasiquote"))(func() any { if pairp(args) { return alCat("al_quasiquote(", xarCppRenderQq(alHead(args), env, stbl, 1), ")") }; return "nullptr" }()),
		"al_unquote"(1, "unquote"),
		"al_unquote_splice"(1, "unquote-splicing"),
		(alEqual(hn, "->>"))(xarCppRenderExpr(xarDesugarThread(args, env), env, stbl)),
		(alEqual(hn, "__xa_vec_lit"))(
			xarFmtDelim(
				"std::vector<AlVal>{",
				"}",
				xarCppRenderExprList(args, env, stbl, nil),
				"  ",
				true,
				88,
			),
		),
		(xarStrEq2(hn, "and", "or"))(xarCppRenderAndor(hn, args, env, stbl)),
		"al_eq"(2, "eq"),
		"al_equal"(2, "equal"),
		(alAnd(xarStrEq2(hn, "fxnot", "bit-not"), func() any { return (n == 1) }))(alCat("(~", xarCppWrapRecv(xarCppRenderExpr(alHead(args), env, stbl)), ")")),
		xarCppInfixOp(hn)(xarCppRenderInfix(hn, args, env, stbl)),
		(alEqual(hn, "not") && (n == 1))(xarCppRenderCond(expr, env, stbl)),
		(alEqual(hn, "null") && (n == 1))(
			func() any {
				arg := alHead(args)
				return alCat(func() any { if alTruthy(xarCppExprIsListP(arg, env, stbl)) { return "al_list_empty(" }; return "al_is_null(" }(), xarCppRenderExpr(arg, env, stbl), ")")
			}(),
		),
		(alEqual(hn, "if") && (n >= 2))(
			func() any {
				aTh := alHead(alTail(args))
				aEl := func() any { if (n >= 3) { return alHead(alTail(alTail(args))) }; return nil }()
				c := xarCppRenderCond(alHead(args), env, stbl)
				th := xarCppRenderExpr(aTh, env, stbl)
				el := func() any { if (n >= 3) { return xarCppRenderExpr(aEl, env, stbl) }; return "nullptr" }()
				if (alTruthy(xarStrContainsP(c, "\n")) ||
					alTruthy(xarStrContainsP(th, "\n")) ||
					alTruthy(xarStrContainsP(el, "\n")) ||
					alTruthy(xarCppCompoundFormP(aTh)) ||
					alTruthy(xarCppCompoundFormP(aEl))) {
					return xarCppRenderIife(expr, env, stbl)
				} else if ((n >= 3) && alTruthy(xarCppTernarySameKindP(aTh, aEl, env, stbl))) {
					return alCat("(", c, " ? ", th, " : ", el, ")")
				} else {
					cap_2 := xarCppCapRef(stbl)
					return alCat("al_if(", c, ", ", cap_2, "() { return ", th, "; }, ", cap_2, "() { return ", el, "; })")
				}
			}(),
		),
		t(xarCppRenderPrimitiveCall(expr, hn, args, n, env, stbl)),
	)
}

// Render any Alien expression in value position to a C++20 expression string.
func xarCppRenderExpr(expr any, env any, stbl any) any {
	if alTruthy(xarT18MarkerP(expr)) {
		return xarT18Expr(expr, env, stbl, "cpp")
	} else if (expr == nil) {
		return "nullptr"
	} else if (alEq(expr, true) && (alGet(xarEnvRmap(env), "t") == nil)) {
		return "true"
	} else if numberp(expr) {
		return xarCppIntLit(expr)
	} else if f64p(expr) {
		return xarCppF64Lit(expr)
	} else if stringp(expr) {
		return xarCppEscapeStr(expr)
	} else if symbolp(expr) {
		raw := alStr(expr)
		if (alTruthy(xarCppKeywordSymP(raw)) && (alGet(xarEnvRmap(env), raw) == nil)) {
			return alCat("al_sym(", xarCppEscapeStr(raw), ")")
		} else if ((alGet(xarEnvRmap(env), raw) == nil) && alTruthy(xarAdtZeroFieldInP(expr, env, stbl))) {
			return xarCppRenderAdtLit(raw, nil, env, stbl)
		} else {
			return xarCppEnvLookup(raw, env, stbl)
		}
	} else if vecp(expr) {
		return xarFmtDelim(
			"std::vector<AlVal>{",
			"}",
			xarCppRenderExprList(xarVecToList(expr), env, stbl, nil),
			"  ",
			true,
			88,
		)
	} else if pairp(expr) {
		hd := alHead(expr)
		if symbolp(hd) {
			return xarCppRenderBuiltinExpr(expr, env, stbl)
		} else {
			f := xarCppWrapRecv(xarCppRenderExpr(hd, env, stbl))
			vals := xarCppRenderExprList(alTail(expr), env, stbl, nil)
			return alCat(f, "(", stringJoin(vals, ", "), ")")
		}
	} else {
		return xarCppEscapeStr(formatSexp(expr))
	}
}

// Compile a fixed-length `(list ...)` match pattern into nested C++20 `al_is_pair`/`al_head`/`al_tail` checks.
func xarCppPatList(pats any, scrut any, env any, stbl any) any {
	if (!pairp(pats)) {
		return alCat("al_is_null(", scrut, ")")
	} else {
		c0 := xarCppPatCond(alHead(pats), alCat("al_head(", scrut, ")"), env, stbl)
		c1 := xarCppPatList(alTail(pats), alCat("al_tail(", scrut, ")"), env, stbl)
		parts := func() any { if alEqual(c0, "true") { return []any{alCat("al_is_pair(", scrut, ")"), c1} }; return []any{alCat("al_is_pair(", scrut, ")"), c0, c1} }()
		return xarFmtBinChain(parts, "&&", "  ", 92)
	}
}

