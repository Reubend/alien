// [Alien pure view (go) | 146 fns, 0 structs | 0 effectful]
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

// Erlang reserved keywords (OTP 27+, including maybe/else)
func xarErlKw() map[any]any {
	return xarListToSet(
		[]any{
			"after",
			"and",
			"andalso",
			"band",
			"begin",
			"bnot",
			"bor",
			"bsl",
			"bsr",
			"bxor",
			"case",
			"catch",
			"cond",
			"div",
			"end",
			"fun",
			"if",
			"let",
			"not",
			"of",
			"or",
			"orelse",
			"receive",
			"rem",
			"try",
			"when",
			"xor",
			"maybe",
			"else",
		},
	)
}

// Auto-imported Erlang BIFs that user-defined top-level functions must not shadow
func xarErlBifs() any {
	return xarListToSet(
		[]any{
			"abs",
			"apply",
			"atom_to_binary",
			"atom_to_list",
			"binary_part",
			"binary_to_atom",
			"binary_to_existing_atom",
			"binary_to_float",
			"binary_to_integer",
			"binary_to_list",
			"binary_to_term",
			"bit_size",
			"bitstring_to_list",
			"byte_size",
			"ceil",
			"date",
			"demonitor",
			"element",
			"erase",
			"error",
			"exit",
			"float",
			"float_to_binary",
			"float_to_list",
			"floor",
			"garbage_collect",
			"get",
			"get_keys",
			"group_leader",
			"halt",
			"hd",
			"integer_to_binary",
			"integer_to_list",
			"iolist_size",
			"iolist_to_binary",
			"is_alive",
			"is_atom",
			"is_binary",
			"is_bitstring",
			"is_boolean",
			"is_float",
			"is_function",
			"is_integer",
			"is_list",
			"is_map",
			"is_map_key",
			"is_number",
			"is_pid",
			"is_port",
			"is_process_alive",
			"is_record",
			"is_reference",
			"is_tuple",
			"length",
			"link",
			"list_to_atom",
			"list_to_binary",
			"list_to_bitstring",
			"list_to_existing_atom",
			"list_to_float",
			"list_to_integer",
			"list_to_pid",
			"list_to_port",
			"list_to_ref",
			"list_to_tuple",
			"make_ref",
			"map_get",
			"map_size",
			"max",
			"min",
			"monitor",
			"monitor_node",
			"node",
			"nodes",
			"now",
			"open_port",
			"pid_to_list",
			"port_close",
			"port_command",
			"port_connect",
			"port_control",
			"pre_loaded",
			"process_flag",
			"process_info",
			"processes",
			"purge_module",
			"put",
			"register",
			"registered",
			"round",
			"self",
			"setelement",
			"size",
			"spawn",
			"spawn_link",
			"spawn_monitor",
			"spawn_opt",
			"split_binary",
			"statistics",
			"term_to_binary",
			"throw",
			"time",
			"tl",
			"trunc",
			"tuple_size",
			"tuple_to_list",
			"unlink",
			"unregister",
			"whereis",
		},
	)
}

// Reserved helper names emitted by this renderer
func xarErlHelperNames() any {
	return []any{
		"al_truthy",
		"al_assert",
		"al_div",
		"al_mod",
		"al_wrap",
		"al_equal",
		"al_eq",
		"al_vec",
		"al_at",
		"al_map_get_or",
		"al_map_fold",
		"al_vec_get_or",
		"al_list_head_or",
		"al_try_parse_lisp",
		"al_put",
		"al_len",
		"al_sub",
		"al_nth",
		"al_cons",
		"al_car",
		"al_cdr",
		"al_str",
		"al_int",
		"al_f64",
		"al_f64_trunc",
		"al_sym",
		"al_vec_sum",
		"al_apply",
		"al_future",
		"al_force",
		"al_try",
		"al_while",
		"al_pairp",
		"al_null",
		"al_vecp",
		"al_futurep",
		"al_toplevel",
	}
}

// Check whether an ASCII byte is a lowercase letter `a`..`z` for Erlang atom/variable classification.
func xarErlIsLower(cc any) any {
	return ((cc >= 97) && (cc <= 122))
}

// Check whether an ASCII byte is an uppercase letter `A`..`Z` for Erlang variable classification.
func xarErlIsUpper(cc any) any {
	return ((cc >= 65) && (cc <= 90))
}

// Check whether an ASCII byte is an ASCII digit `0`..`9`.
func xarErlIsDigit(cc any) any {
	return ((cc >= 48) && (cc <= 57))
}

// Lowercase an ASCII uppercase byte and return it as a 1-byte string for Erlang atom sanitization.
func xarErlLowCc(cc any) any {
	if alTruthy(xarErlIsUpper(cc)) {
		return bytesByte(alWrap((cc + 32)))
	} else {
		return bytesByte(cc)
	}
}

// Format a byte as an Erlang `\x{NN}` escape for control characters or non-UTF-8 raw bytes.
func xarErlHexEsc(cc any) any {
	return alCat("\\x{", xarHexNibble((alShr(cc, 4) & 15)), xarHexNibble((cc & 15)), "}")
}

// Valid Erlang string / single-quoted atom escaper (handles UTF-8 and raw bytes)
func xarErlEscapeQuotedLoop(s any, i any, n any, qcc any, seg any, acc any) any {
	if (i >= n) {
		acc2 := xarCgeFlush(s, seg, i, acc)
		qstr := bytesByte(qcc)
		return bytesConcat(alCons(qstr, reverse(alCons(qstr, acc2))))
	} else {
		cc := alAt(s, i)
		if ((cc == qcc) || (cc == 92) || (cc < 32) || (cc == 127)) {
			acc2 := xarCgeFlush(s, seg, i, acc)
			rep := func() any {
				if (cc == 10) {
					return "\\n"
				} else if (cc == 13) {
					return "\\r"
				} else if (cc == 9) {
					return "\\t"
				} else if (cc == 92) {
					return "\\\\"
				} else if (cc == 34) {
					return "\\\""
				} else if (cc == 39) {
					return "\\'"
				} else {
					return xarErlHexEsc(cc)
				}
			}()
			return xarErlEscapeQuotedLoop(s, alWrap((i + 1)), n, qcc, alWrap((i + 1)), alCons(rep, acc2))
		} else if (cc >= 128) {
			k := xarUtf8SeqLen(s, i, n)
			if (k > 0) {
				return xarErlEscapeQuotedLoop(s, alWrap((i + k)), n, qcc, seg, acc)
			} else {
				return xarErlEscapeQuotedLoop(
					s,
					alWrap((i + 1)),
					n,
					qcc,
					alWrap((i + 1)),
					alCons(xarErlHexEsc(cc), xarCgeFlush(s, seg, i, acc)),
				)
			}
		} else {
			return xarErlEscapeQuotedLoop(s, alWrap((i + 1)), n, qcc, seg, acc)
		}
	}
}

// Wrap a byte string as a double-quoted Erlang string literal with lossless UTF-8 and raw-byte escaping.
func xarErlEscapeStr(s any) any {
	return xarErlEscapeQuotedLoop(s, 0, alLen(s), 34, 0, nil)
}

// Wrap a raw symbol string as a single-quoted Erlang atom literal with lossless escaping.
func xarErlEscapeAtomQ(s any) any {
	return xarErlEscapeQuotedLoop(s, 0, alLen(s), 39, 0, nil)
}

// Check if raw string is a valid bare unquoted Erlang atom
func xarErlBareAtomCharsP(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		cc := alAt(s, i)
		if (alTruthy(xarErlIsLower(cc)) || alTruthy(xarErlIsDigit(cc)) || (cc == 95)) {
			return xarErlBareAtomCharsP(s, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// Check whether a raw string is a valid unquoted Erlang atom that does not collide with Erlang keywords.
func xarErlBareAtomP(s any, kw any) any {
	n := alLen(s)
	return alAnd(
		(n > 0),
		func() any {
			return alAnd(
				xarErlIsLower(alAt(s, 0)),
				func() any {
					return alAnd(xarErlBareAtomCharsP(s, 1, n), func() any { return (!(alHas(kw, s))) })
				},
			)
		},
	)
}

// Compute a deterministic 32-bit FNV-1a hash of byte string `s` using 61-bit fixnum arithmetic.
func xarFnv1aLoop(s any, i any, n any, h any) any {
	if (i >= n) {
		return h
	} else {
		return xarFnv1aLoop(s, alWrap((i + 1)), n, (alWrap(((h ^ alAt(s, i)) * 16777619)) & 4294967295))
	}
}

// Format a 32-bit FNV-1a hash as 8 lowercase hexadecimal digits for deterministic long-atom suffixes.
func xarHashHex8(s any) any {
	h := xarFnv1aLoop(s, 0, alLen(s), 2166136261)
	return alCat(xarHexNibble((alShr(h, 28) & 15)), xarHexNibble((alShr(h, 24) & 15)), xarHexNibble((alShr(h, 20) & 15)), xarHexNibble((alShr(h, 16) & 15)), xarHexNibble((alShr(h, 12) & 15)), xarHexNibble((alShr(h, 8) & 15)), xarHexNibble((alShr(h, 4) & 15)), xarHexNibble((h & 15)))
}

// Measure the BEAM UTF-8 byte length of an escaped Erlang atom (valid UTF-8 sequences keep their
// byte length; ill-formed bytes `>= 128` escape to `\x{XX}` which occupies 2 UTF-8 bytes in BEAM).
func xarErlAtomUtf8Len(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		cc := alAt(s, i)
		if (cc < 128) {
			return xarErlAtomUtf8Len(s, alWrap((i + 1)), n, alWrap((acc + 1)))
		} else {
			k := xarUtf8SeqLen(s, i, n)
			if (k > 0) {
				return xarErlAtomUtf8Len(s, alWrap((i + k)), n, alWrap((acc + k)))
			} else {
				return xarErlAtomUtf8Len(s, alWrap((i + 1)), n, alWrap((acc + 2)))
			}
		}
	}
}

// Find the largest raw byte prefix offset of `s` whose BEAM UTF-8 atom length does not exceed `lim`,
// never splitting a valid multi-byte UTF-8 sequence.
func xarErlAtomUtf8Cut(s any, i any, n any, lim any, acc any) any {
	if (i >= n) {
		return i
	} else {
		cc := alAt(s, i)
		if (cc < 128) {
			if (alWrap((acc + 1)) > lim) {
				return i
			} else {
				return xarErlAtomUtf8Cut(s, alWrap((i + 1)), n, lim, alWrap((acc + 1)))
			}
		} else {
			k := xarUtf8SeqLen(s, i, n)
			if (k > 0) {
				if (alWrap((acc + k)) > lim) {
					return i
				} else {
					return xarErlAtomUtf8Cut(s, alWrap((i + k)), n, lim, alWrap((acc + k)))
				}
			} else if (alWrap((acc + 2)) > lim) {
				return i
			} else {
				return xarErlAtomUtf8Cut(s, alWrap((i + 1)), n, lim, alWrap((acc + 2)))
			}
		}
	}
}

// Cap an Erlang atom or identifier string to `max-len` BEAM UTF-8 bytes (below BEAM's 255-byte hard
// limit) by keeping a sequence-safe prefix plus a deterministic `_h<8hex>` suffix.
func xarErlCapAtom(s any, maxLen any) any {
	n := alLen(s)
	if (xarErlAtomUtf8Len(s, 0, n, 0) <= maxLen) {
		return s
	} else {
		cut := xarErlAtomUtf8Cut(s, 0, n, alWrap((maxLen - 10)), 0)
		return alCat(alSub(s, 0, cut), "_h", xarHashHex8(s))
	}
}

// Render an Alien symbol as a bare Erlang atom when valid, or a single-quoted Erlang atom otherwise,
// capping BEAM UTF-8 atom length safely below BEAM's 255-byte limit.
func xarErlAtomLit(raw any, kw any) any {
	r := xarErlCapAtom(xarT18ErlSymbolSpelling(raw), 240)
	if alTruthy(xarErlBareAtomP(r, kw)) {
		return r
	} else {
		return xarErlEscapeAtomQ(r)
	}
}

// Sanitize raw Alien identifier to lowercase unquoted Erlang atom base
func xarErlSanAtomLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		cc := alAt(s, i)
		if ((cc == 45) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 62)) {
			return xarErlSanAtomLoop(s, alWrap((i + 2)), n, alCons("_to_", acc))
		} else if (cc == 45) {
			return xarErlSanAtomLoop(s, alWrap((i + 1)), n, alCons("_", acc))
		} else if (alTruthy(xarErlIsLower(cc)) || alTruthy(xarErlIsDigit(cc)) || (cc == 95)) {
			return xarErlSanAtomLoop(s, alWrap((i + 1)), n, alCons(bytesByte(cc), acc))
		} else if alTruthy(xarErlIsUpper(cc)) {
			return xarErlSanAtomLoop(s, alWrap((i + 1)), n, alCons(xarErlLowCc(cc), acc))
		} else {
			tok := xarSanSpecial(cc, nil, (!(acc == nil)))
			return xarErlSanAtomLoop(s, alWrap((i + 1)), n, alCons(tok, acc))
		}
	}
}

// Ensure a sanitized Erlang atom starts with a lowercase letter (prefixing `a_`), stays safely below
// BEAM's 255-char atom cap, and avoids Erlang keywords by appending `_`.
func xarErlFixAtomHead(s any, kw any) any {
	s1 := func() any { if (alLen(s) == 0) { return "a_sym" }; return s }()
	c0 := alAt(s1, 0)
	s2 := func() any { if alTruthy(xarErlIsLower(c0)) { return s1 }; return alCat("a_", s1) }()
	s3 := xarErlCapAtom(s2, 220)
	if alHas(kw, s3) {
		return alCat(s3, "_")
	} else {
		return s3
	}
}

// Compute the base lowercase unquoted Erlang atom name for an Alien identifier, mapping `_` to `a_wild`.
func xarErlSanAtomBase(raw any, kw any) any {
	if alEqual(raw, "_") {
		return "a_wild"
	} else {
		return xarErlFixAtomHead(xarErlSanAtomLoop(raw, 0, alLen(raw), nil), kw)
	}
}

// Sanitize and `_`-join dot-separated module path segments into a single lowercase Erlang atom.
func xarErlModSegsLoop(segs any, kw any, acc any) any {
	if (segs == nil) {
		return xarErlFixAtomHead(stringJoin(reverse(acc), "_"), kw)
	} else {
		return xarErlModSegsLoop(alTail(segs), kw, alCons(xarErlSanAtomBase(alHead(segs), kw), acc))
	}
}

// Convert a dotted Alien module name into a valid unquoted Erlang module atom.
func xarErlModAtom(mraw any, kw any) any {
	segs := xarSplitDotLoop(mraw, 0, alLen(mraw), 0, nil)
	return xarErlModSegsLoop(segs, kw, nil)
}

// Precompute base Erlang atom identifiers and a raw-to-base map in one pass so collision assignment avoids re-sanitizing symbols.
func xarErlMangleBasesAndMap(names any, kw any, bases any, bmap any) (any, any) {
	if (names == nil) {
		return bases, bmap
	} else {
		raw := alHead(names)
		b := xarErlSanAtomBase(raw, kw)
		return xarErlMangleBasesAndMap(alTail(names), kw, alPut(bases, b, true), alPut(bmap, raw, b))
	}
}

// Assign unique Erlang atom identifiers across all symbols while populating the `scache` memo table.
func xarErlMangleAssign2(names any, kw any, bases any, bmap any, taken any, ov any, scache any, udefs any) (any, any, any) {
	if (names == nil) {
		return taken, ov, scache
	} else {
		raw := alHead(names)
		b := alGet(bmap, raw)
		hit := alGet(taken, b)
		bifOk := (alEqual(hit, alSym("bif")) && (alGet(udefs, raw) == nil))
		if (alEqual(raw, "_") || (hit == nil) || alTruthy(bifOk)) {
			return xarErlMangleAssign2(
				alTail(names),
				kw,
				bases,
				bmap,
				alPut(taken, b, raw),
				ov,
				alPut(scache, raw, b),
				udefs,
			)
		} else {
			cand := xarMangleFresh(b, 2, taken, bases)
			return xarErlMangleAssign2(
				alTail(names),
				kw,
				bases,
				bmap,
				alPut(taken, cand, raw),
				alPut(ov, alCat("mg: ", raw), cand),
				alPut(scache, raw, cand),
				udefs,
			)
		}
	}
}

// Seed the Erlang mangling table with auto-imported BIF names marked `'bif` so only user-defined functions of the same name get suffixed.
func xarErlMarkBifs(ks any, taken any) any {
	if (ks == nil) {
		return taken
	} else {
		return xarErlMarkBifs(alTail(ks), alPut(taken, alHead(ks), alSym("bif")))
	}
}

// Collect user-defined function, macro, and `defvar` names across top-level and module forms to protect Erlang BIFs and helpers.
func xarErlCollectAllUdefs(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		f := alHead(stk)
		rest := alTail(stk)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarErlCollectAllUdefs(rest, acc)
		} else if ((alEq(alHead(f), alSym("def")) ||
				alEq(alHead(f), alSym("defun")) ||
				alEq(alHead(f), alSym("def-")) ||
				alEq(alHead(f), alSym("defun-local"))) &&
			pairp(alTail(f)) &&
			alTruthy(xarFnHdrP(alHead(alTail(f))))) {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return xarErlCollectAllUdefs(rest, alPut(acc, fraw, true))
		} else if ((alEq(alHead(f), alSym("defmacro")) || alEq(alHead(f), alSym("defvar"))) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			return xarErlCollectAllUdefs(rest, alPut(acc, alStr(alHead(alTail(f))), true))
		} else if (alEq(alHead(f), alSym("module")) && pairp(alTail(f))) {
			return xarErlCollectAllUdefs(xarAppendFast(alTail(alTail(f)), rest), acc)
		} else {
			return xarErlCollectAllUdefs(rest, acc)
		}
	}
}

// Build the per-program Erlang keyword, `scache`, and injective atom mangling map preventing symbol, BIF, and `al_*` helper collisions.
func xarErlBuildMangle(forms any, stbl any) any {
	kw00 := alPut(xarErlKw(), "qm-on", true)
	kw0 := xarTopSlashMarks(stbl, xarMergeMap(kw00, xarQualModsLoop(forms, map[any]any{})))
	names := xarCollectSyms(forms, nil, map[any]any{}, nil)
	udefs := xarErlCollectAllUdefs(forms, map[any]any{})
	bifs := xarErlBifs()
	taken0 := xarErlMarkBifs(mapKeys(bifs), xarListToSet(xarErlHelperNames()))
	bases, bmap := xarErlMangleBasesAndMap(names, kw0, map[any]any{}, map[any]any{})
	taken, ov, scache := xarErlMangleAssign2(names, kw0, bases, bmap, taken0, map[any]any{}, map[any]any{}, udefs)
	return alPut(xarMangleMarks(mapKeys(taken), xarMergeMap(kw0, ov)), alSym("scache"), scache)
}

// Look up the injective mangled Erlang atom via `scache` fast path, `mg:` override, or base atom sanitization.
func xarErlAtomIdent(raw any, kw any) any {
	sc := alGet(kw, alSym("scache"))
	shit := func() any { if (sc == nil) { return nil }; return alGet(sc, raw) }()
	if (!(shit == nil)) {
		return shit
	} else {
		hit := alGet(kw, alCat("mg: ", raw))
		if (!(hit == nil)) {
			return hit
		} else {
			return xarErlSanAtomBase(raw, kw)
		}
	}
}

// Sanitize Alien variable name to valid Erlang variable ([A-Z_][A-Za-z0-9_]*)
func xarErlVarLoop(s any, i any, n any, capNext any, acc any) any {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		cc := alAt(s, i)
		if ((cc == 45) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 62)) {
			return xarErlVarLoop(s, alWrap((i + 2)), n, true, alCons("To", acc))
		} else if ((cc == 45) || (cc == 95)) {
			return xarErlVarLoop(s, alWrap((i + 1)), n, true, acc)
		} else if (alTruthy(xarErlIsLower(cc)) || alTruthy(xarErlIsUpper(cc)) || alTruthy(xarErlIsDigit(cc))) {
			ch := func() any { if (alTruthy(capNext) && alTruthy(xarErlIsLower(cc))) { return xarCapCc(cc) }; return bytesByte(cc) }()
			return xarErlVarLoop(s, alWrap((i + 1)), n, nil, alCons(ch, acc))
		} else {
			tok := xarSanSpecial(cc, true, (!(acc == nil)))
			return xarErlVarLoop(s, alWrap((i + 1)), n, true, alCons(tok, acc))
		}
	}
}

// Convert an Alien variable name into a valid Erlang variable base matching `[A-Z_][A-Za-z0-9_]*`,
// capping length safely below BEAM's 255-char limit.
func xarErlVarBase(raw any) any {
	res := func() any {
		if alEqual(raw, "_") {
			return "_"
		} else if (alLen(raw) == 0) {
			return "V"
		} else if (alAt(raw, 0) == 95) {
			rest := xarErlVarLoop(raw, 1, alLen(raw), true, nil)
			if (alLen(rest) == 0) {
				return "_V"
			} else {
				return alCat("_", rest)
			}
		} else {
			b := xarErlVarLoop(raw, 0, alLen(raw), true, nil)
			if (alLen(b) == 0) {
				return "V"
			} else if alTruthy(xarErlIsUpper(alAt(b, 0))) {
				return b
			} else if alTruthy(xarErlIsLower(alAt(b, 0))) {
				return alCat(xarCapCc(alAt(b, 0)), alSub(b, 1, alLen(b)))
			} else {
				return alCat("V", b)
			}
		}
	}()
	if (alLen(res) > 220) {
		return xarErlCapAtom(res, 220)
	} else {
		return res
	}
}

// Erlang env: (vec rmap used kw curmod aliases unqual funs vars)
func xarErlEnvMake(rmap any, used any, kw any, curmod any, aliases any, unqual any, funs any, vars any) any {
	return []any{rmap, used, kw, curmod, aliases, unqual, funs, vars}
}

// Read the local variable rename map slot from an Erlang renderer environment vector.
func xarErlEnvRmap(e any) any {
	return alAt(e, 0)
}

// Read the set of already-allocated Erlang variable names from an Erlang environment vector.
func xarErlEnvUsed(e any) any {
	return alAt(e, 1)
}

// Read the keyword and injective mangling map slot from an Erlang environment vector.
func xarErlEnvKw(e any) any {
	return alAt(e, 2)
}

// Read the enclosing lowercase module name (or nil at top level) from an Erlang environment vector.
func xarErlEnvCurmod(e any) any {
	return alAt(e, 3)
}

// Read the imported module alias map slot from an Erlang environment vector.
func xarErlEnvAliases(e any) any {
	return alAt(e, 4)
}

// Read the unqualified-import lookup map slot from an Erlang environment vector.
func xarErlEnvUnqual(e any) any {
	return alAt(e, 5)
}

// Read the prescanned function name/arity table slot from an Erlang environment vector.
func xarErlEnvFuns(e any) any {
	return alAt(e, 6)
}

// Read the prescanned zero-arity `defvar` thunk table slot from an Erlang environment vector.
func xarErlEnvVars(e any) any {
	return alAt(e, 7)
}

// Return a copy of an Erlang environment with an updated set of allocated variable names, reusing `e` when unchanged.
func xarErlEnvWithUsed(e any, used any) any {
	if alEq(xarErlEnvUsed(e), used) {
		return e
	} else {
		return xarErlEnvMake(
			xarErlEnvRmap(e),
			used,
			xarErlEnvKw(e),
			xarErlEnvCurmod(e),
			xarErlEnvAliases(e),
			xarErlEnvUnqual(e),
			xarErlEnvFuns(e),
			xarErlEnvVars(e),
		)
	}
}

// Return a copy of an Erlang environment with updated current module, import aliases, and unqualified imports.
func xarErlEnvWithMod(e any, curmod any, aliases any, unqual any) any {
	return xarErlEnvMake(
		xarErlEnvRmap(e),
		xarErlEnvUsed(e),
		xarErlEnvKw(e),
		curmod,
		aliases,
		unqual,
		xarErlEnvFuns(e),
		xarErlEnvVars(e),
	)
}

// Allocate a fresh single-assignment Erlang variable for a binding (keeping `_` blank) and record it in the scope.
func xarErlAllocVar(rawSym any, env any) (any, any) {
	raw := func() any { if symbolp(rawSym) { return alStr(rawSym) }; return "_v" }()
	if alEqual(raw, "_") {
		return "_", env
	} else {
		base := xarErlVarBase(raw)
		used := xarErlEnvUsed(env)
		chosen := func() any { if alHas(used, base) { return xarTsFreshImpId(base, 1, used) }; return base }()
		nrmap := alPut(xarErlEnvRmap(env), raw, chosen)
		nused := alPut(used, chosen, true)
		return chosen, xarErlEnvMake(
			nrmap,
			nused,
			xarErlEnvKw(env),
			xarErlEnvCurmod(env),
			xarErlEnvAliases(env),
			xarErlEnvUnqual(env),
			xarErlEnvFuns(env),
			xarErlEnvVars(env),
		)
	}
}

// Allocate a fresh synthetic Erlang temporary variable (e.g. `AlCond_1`, `Result_1`) and mark it used.
func xarErlFreshTmp(pfx any, env any) (any, any) {
	used := xarErlEnvUsed(env)
	chosen := xarTsFreshImpId(pfx, 1, used)
	return chosen, xarErlEnvWithUsed(env, alPut(used, chosen, true))
}

// Float literal normalizer (Erlang requires digits on both sides of '.', no NaN/Inf literals)
func xarErlFindCharLoop(s any, i any, n any, cc any) any {
	if (i >= n) {
		return -1
	} else if (alAt(s, i) == cc) {
		return i
	} else {
		return xarErlFindCharLoop(s, alWrap((i + 1)), n, cc)
	}
}

// Normalize numeric string syntax to satisfy Erlang's strict float grammar requiring digits on both sides of `.`.
func xarErlFixFloatStr(s any) any {
	n := alLen(s)
	dot := xarErlFindCharLoop(s, 0, n, 46)
	el := xarErlFindCharLoop(s, 0, n, 101)
	eu := xarErlFindCharLoop(s, 0, n, 69)
	epos := func() any { if (el >= 0) { return el }; return eu }()
	if ((dot < 0) && (epos >= 0)) {
		return alCat(alSub(s, 0, epos), ".0", alSub(s, epos, n))
	} else if (dot < 0) {
		return alCat(s, ".0")
	} else if (dot == 0) {
		return alCat("0", s)
	} else if ((dot == 1) && (alAt(s, 0) == 45)) {
		return alCat("-0", alSub(s, 1, n))
	} else if (alWrap((dot + 1)) == n) {
		return alCat(s, "0")
	} else if ((epos >= 0) && (alWrap((dot + 1)) == epos)) {
		return alCat(alSub(s, 0, alWrap((dot + 1))), "0", alSub(s, epos, n))
	} else {
		return s
	}
}

// Render an f64 literal for Erlang, mapping NaN and +/-Inf to atoms (`al_nan`, `al_inf`, `al_neg_inf`) since BEAM rejects non-finite floats.
func xarErlF64Lit(x any) any {
	t0 := alStr(x)
	if (!(x == x)) {
		return "al_nan"
	} else if alEqual(t0, "inf") {
		return "al_inf"
	} else if alEqual(t0, "-inf") {
		return "al_neg_inf"
	} else {
		return xarErlFixFloatStr(t0)
	}
}

// Render a compacted single-line `% Alien: (...)` source annotation comment for `--annotate` mode.
func xarErlAnnotateLine(form any) any {
	if alTruthy(xarT11SynthDefP(form)) {
		return ""
	} else {
		raw := formatSexp(xarT11SrcView(form))
		cmp := xarCompactStrLoop(raw, 0, alLen(raw), 0, nil, nil)
		return alCat("% Alien: ", cmp, "\n")
	}
}

// Verify whether a file contains exactly one top-level `(module ...)` form and no sibling top-level forms.
func xarErlDetectSingleModLoop(forms any, found any) any {
	if (forms == nil) {
		return found
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEq(alHead(f), alSym("module")) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			(found == nil)) {
			return xarErlDetectSingleModLoop(alTail(forms), stringDowncase(alStr(alHead(alTail(f)))))
		} else {
			return nil
		}
	}
}

// Return the lowercased name of the sole top-level `(module ...)` form, or nil if the file has multiple/other top-level forms.
func xarErlSingleMod(forms any) any {
	return xarErlDetectSingleModLoop(forms, nil)
}

// Check whether a module name is the file's sole top-level module so its definitions omit redundant `mod__` prefixes.
func xarErlIsSingleModP(mlow any, stbl any) any {
	return ((!(mlow == nil)) && (!(stbl == nil)) && alEqual(alGet(stbl, "__erl_single_mod"), mlow))
}

// Compute a function or record's Erlang atom name, prefixing `mod__` when multiple modules share one Erlang module.
func xarErlFlatFnName(raw any, curmod any, kw any, stbl any) any {
	base := xarErlAtomIdent(raw, kw)
	if ((curmod == nil) || alTruthy(xarErlIsSingleModP(curmod, stbl))) {
		return base
	} else {
		return xarErlFixAtomHead(alCat(xarErlModAtom(curmod, kw), "__", base), kw)
	}
}

// Compute a function's Erlang arity from its parameter list, skipping the `&rest` marker itself so a
// variadic tail counts as the single list argument callers pack it into.
func xarErlCountParamsLoop(ps any, isMacro any, acc any) any {
	if (ps == nil) {
		return acc
	} else if pairp(ps) {
		if (symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
			return xarErlCountParamsLoop(alTail(ps), isMacro, acc)
		} else {
			return xarErlCountParamsLoop(alTail(ps), isMacro, alWrap((acc + 1)))
		}
	} else if symbolp(ps) {
		return alWrap((acc + 1))
	} else {
		return acc
	}
}

// Return the number of fixed leading parameters of a variadic function or `defmacro`, or -1 when the
// parameter list is fixed-arity. A dotted tail `(a . xs)` counts as variadic only for `defmacro`, so
// ordinary dotted-tail functions keep the same shape Python, JS, TS, Rust, and Go give them.
func xarFnFixedArity(ps any, allowDot any, acc any) any {
	if (ps == nil) {
		return -1
	} else if pairp(ps) {
		if (symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
			if pairp(alTail(ps)) {
				return acc
			} else {
				return -1
			}
		} else {
			return xarFnFixedArity(alTail(ps), allowDot, alWrap((acc + 1)))
		}
	} else if symbolp(ps) {
		if alTruthy(allowDot) {
			return acc
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Bind function or lambda parameters to fresh Erlang variables while collecting `-spec` types,
// refinement predicates, and `!unique` notes (skipping the `&rest` marker itself).
func xarErlBindParamsEx(ps any, isMacro any, env any, stbl any, accN any, accT any, accP any, accU any) any {
	if (ps == nil) {
		return alValues(reverse(accN), reverse(accT), reverse(accP), reverse(accU), env)
	} else if pairp(ps) {
		if (symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
			return xarErlBindParamsEx(alTail(ps), isMacro, env, stbl, accN, accT, accP, accU)
		} else {
			sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(ps))
			nm, env2 := xarErlAllocVar(sym, env)
			tys := func() any { if alTruthy(hasTy) { return xarErlRenderType(xarT21BorErase(ty), env, stbl, nil) }; return nil }()
			naccP := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
			naccU := func() any { if (alTruthy(hasTy) && alTruthy(xarTyIsUniqueP(ty))) { return alCons(alCat(nm, ": ", alStr(ty)), accU) }; return accU }()
			return xarErlBindParamsEx(
				alTail(ps),
				isMacro,
				env2,
				stbl,
				alCons(nm, accN),
				alCons(tys, accT),
				naccP,
				naccU,
			)
		}
	} else if symbolp(ps) {
		nm, env2 := xarErlAllocVar(ps, env)
		return alValues(reverse(alCons(nm, accN)), reverse(alCons(nil, accT)), reverse(accP), reverse(accU), env2)
	} else {
		return alValues(reverse(accN), reverse(accT), reverse(accP), reverse(accU), env)
	}
}

// Render a list of Alien type expressions into Erlang `-type`/`-spec` syntax strings.
func xarErlRenderTypeList(tys any, env any, stbl any, tpset any, acc any) any {
	if (!pairp(tys)) {
		return reverse(acc)
	} else {
		return xarErlRenderTypeList(
			alTail(tys),
			env,
			stbl,
			tpset,
			alCons(xarErlRenderType(alHead(tys), env, stbl, tpset), acc),
		)
	}
}

// Resolve a user type reference in Erlang across module-qualified, module-local, and imported scopes,
// returning `(values rendered-name is-remote)`.
func xarErlResolveTypeAtom(raw any, env any, stbl any) (any, any) {
	kw := func() any { if (env == nil) { return map[any]any{} }; return xarErlEnvKw(env) }()
	low := stringDowncase(raw)
	cm := func() any { if (env == nil) { return nil }; return xarErlEnvCurmod(env) }()
	if ((!(cm == nil)) && alTruthy(xarModHasTypeP(cm, low, stbl))) {
		return xarErlFlatFnName(raw, cm, kw, stbl), nil
	} else {
		n := alLen(raw)
		sl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return xarLastSlashLoop(raw, 0, n, -1) }()
		if ((sl > 0) &&
			(alWrap((sl + 1)) < n) &&
			alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw)) &&
			(!(alTruthy(xarTopTypeP(raw, stbl))))) {
			pfx := stringDowncase(alSub(raw, 0, sl))
			mem := alSub(raw, alWrap((sl + 1)), n)
			al := xarErlEnvAliases(env)
			tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
			if alTruthy(xarInlineModP(tm, stbl)) {
				return xarErlFlatFnName(mem, tm, kw, stbl), nil
			} else {
				return alCat(xarErlModAtom(tm, kw), ":", xarErlAtomIdent(mem, kw)), true
			}
		} else if alTruthy(func() any {
			uq := xarErlEnvUnqual(env)
			tm := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
			return alAnd(
				(!(tm == nil)),
				func() any {
					return alAnd(xarInlineModP(tm, stbl), func() any { return xarModHasTypeP(tm, low, stbl) })
				},
			)
		}()) {
			return xarErlFlatFnName(raw, alGet(xarErlEnvUnqual(env), low), kw, stbl), nil
		} else {
			return xarErlAtomIdent(low, kw), nil
		}
	}
}

// Convert a type parameter name to a valid Erlang type variable, mapping bare `_` to `_V` so `erlc` never rejects `-type t(_)`.
func xarErlTvarName(tp any) any {
	v := xarErlVarBase(tp)
	if alEqual(v, "_") {
		return "_V"
	} else {
		return v
	}
}

// Translate an Alien gradual type expression into idiomatic Erlang Dialyzer type syntax (`integer()`, `list(...)`, `fun(...)`, etc.).
func xarErlRenderType(ty0 any, env any, stbl any, tpset any) any {
	ty := xarCanonOrNilTy(ty0)
	effTp := xarEffTpset(tpset, stbl)
	kw := func() any { if (env == nil) { return map[any]any{} }; return xarErlEnvKw(env) }()
	if alTruthy(xarT12SymLitP(ty)) {
		return xarT12SymUnionErl([]any{xarT12SymLitName(ty)}, kw, nil)
	} else if alTruthy(xarT12RefineP(ty, stbl, xarEnvToModCtx(env))) {
		return xarErlRenderType(xarT12RefineBase(ty), env, stbl, tpset)
	} else if alTruthy(xarT15RecordP(ty)) {
		return xarT15RenderRecord(ty, "erl", kw, env, stbl, effTp)
	} else if alTruthy(xarT18bDynTypeP(ty)) {
		return xarT18bRenderDynType(ty, "erl", kw, env, stbl, effTp)
	} else if alTruthy(xarT15ProjectionTrait(ty, stbl)) {
		return "term()"
	} else if symbolp(ty) {
		isb, nm := xarStripBang(stringDowncase(alStr(ty)))
		rawSym := func() any { if alTruthy(isb) { return alSub(alStr(ty), 1, alLen(alStr(ty))) }; return alStr(ty) }()
		if ((!(effTp == nil)) && alHas(effTp, nm)) {
			return xarErlTvarName(nm)
		} else if (alEqual(nm, "i64") || alEqual(nm, "int") || alEqual(nm, "fixnum")) {
			return "integer()"
		} else if alTruthy(xarStrEq2(nm, "num", "number")) {
			return "number()"
		} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
			return "float()"
		} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
			return "boolean()"
		} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
			return "string()"
		} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
			return "atom()"
		} else if alEqual(nm, "pid") {
			return "pid()"
		} else if (alEqual(nm, "any") || alEqual(nm, "val") || alEqual(nm, "t")) {
			return "any()"
		} else if (alEqual(nm, "f64-vec") || alEqual(nm, "f32-vec")) {
			return "list(float())"
		} else if (alEqual(nm, "i64-vec") || alEqual(nm, "i32-vec") || alEqual(nm, "u8-vec")) {
			return "list(integer())"
		} else if (alEqual(nm, "list") || alEqual(nm, "vec") || alEqual(nm, "vector") || alEqual(nm, "pvec")) {
			return "list()"
		} else if alEqual(nm, "map") {
			return "map()"
		} else if alEqual(nm, "pair") {
			return "{any(), any()}"
		} else if alEqual(nm, "tuple") {
			return "tuple()"
		} else if alEqual(nm, "future") {
			return "any()"
		} else {
			tatom, _ := xarErlResolveTypeAtom(rawSym, env, stbl)
			return alCat(tatom, "()")
		}
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		isb, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		args := xarStripEffTypeArgs(alTail(ty), hn, stbl, xarEnvToModCtx(env))
		rawHd := func() any { if alTruthy(isb) { return alSub(alStr(alHead(ty)), 1, alLen(alStr(alHead(ty)))) }; return alStr(alHead(ty)) }()
		if alEqual(hn, "?") {
			el := func() any { if pairp(args) { return xarErlRenderType(alHead(args), env, stbl, effTp) }; return "any()" }()
			return alCat(el, " | nil")
		} else if alEqual(hn, "tuple") {
			ts := xarErlRenderTypeList(args, env, stbl, effTp, nil)
			return alCat("{", stringJoin(ts, ", "), "}")
		} else if alEqual(hn, "future") {
			return "any()"
		} else if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec")) {
			el := func() any { if pairp(args) { return xarErlRenderType(alHead(args), env, stbl, effTp) }; return "any()" }()
			return alCat("list(", el, ")")
		} else if alTruthy(xarPrimVecHeadP(hn)) {
			if (xarPrimVecLen(args) < 0) {
				return xarErlRenderType(alHead(ty), env, stbl, effTp)
			} else {
				return alCat("list(", xarErlPrimVecElem(hn), ")")
			}
		} else if alEqual(hn, "map") {
			kt := func() any { if pairp(args) { return xarErlRenderType(alHead(args), env, stbl, effTp) }; return "any()" }()
			vt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarErlRenderType(alHead(alTail(args)), env, stbl, effTp) }; return "any()" }()
			return alCat("#{", kt, " => ", vt, "}")
		} else if alEqual(hn, "pair") {
			at := func() any { if pairp(args) { return xarErlRenderType(alHead(args), env, stbl, effTp) }; return "any()" }()
			bt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarErlRenderType(alHead(alTail(args)), env, stbl, effTp) }; return "any()" }()
			return alCat("{", at, ", ", bt, "}")
		} else if alEqual(hn, "values") {
			ts := xarErlRenderTypeList(args, env, stbl, effTp, nil)
			if (ts == nil) {
				return "{}"
			} else if (alTail(ts) == nil) {
				return alHead(ts)
			} else {
				return alCat("{", stringJoin(ts, ", "), "}")
			}
		} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
			ps := func() any { if (pairp(args) && alTruthy(xarProperListP(alHead(args)))) { return xarErlRenderTypeList(alHead(args), env, stbl, effTp, nil) }; return nil }()
			rt := func() any { if (pairp(args) && pairp(alTail(args))) { return xarErlRenderType(alHead(alTail(args)), env, stbl, effTp) }; return "any()" }()
			return alCat("fun((", stringJoin(ps, ", "), ") -> ", rt, ")")
		} else if alEqual(hn, "struct") {
			if (pairp(args) && (alTail(args) == nil)) {
				return xarErlRenderType(alHead(args), env, stbl, effTp)
			} else {
				return "any()"
			}
		} else if alEqual(hn, "or") {
			sn := xarT12SymUnionNames(xarFlattenOrArgs(args))
			if (!(sn == nil)) {
				return xarT12SymUnionErl(sn, kw, nil)
			} else {
				ts := xarDedupStrs(xarErlRenderTypeList(xarFlattenOrArgs(args), env, stbl, effTp, nil))
				if (ts == nil) {
					return "any()"
				} else {
					return stringJoin(ts, " | ")
				}
			}
		} else if alEqual(hn, "pid") {
			return "pid()"
		} else {
			tatom, _ := xarErlResolveTypeAtom(rawHd, env, stbl)
			ts := xarErlRenderTypeList(args, env, stbl, effTp, nil)
			return alCat(tatom, "(", stringJoin(ts, ", "), ")")
		}
	} else {
		return "any()"
	}
}

// Prescan all top-level and module declarations to build function arity tables, `defvar` thunk tables, and the deduplicated `-export([...])` list.
func xarErlCollectFunsLoop(forms any, curmod any, modCtx any, kw any, stbl any, funs any, vars any, exps any, expSeen any) (any, any, any) {
	if (forms == nil) {
		return funs, vars, reverse(exps)
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarErlCollectFunsLoop(rem, curmod, modCtx, kw, stbl, funs, vars, exps, expSeen)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if alEqual(hn, "import") {
				return xarErlCollectFunsLoop(
					rem,
					curmod,
					xarModCtxApplyImport(modCtx, f, stbl),
					kw,
					stbl,
					funs,
					vars,
					exps,
					expSeen,
				)
			} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				mlow := stringDowncase(alStr(alHead(alTail(f))))
				f1, v1, e1 := xarErlCollectFunsLoop(
	alTail(alTail(f)),
	mlow,
	xarModCtxEmpty(mlow),
	kw,
	stbl,
	funs,
	vars,
	nil,
	expSeen,
)
				exps2 := xarRevAppend(e1, exps)
				seen2 := xarErlAddSeenList(e1, expSeen)
				return xarErlCollectFunsLoop(rem, curmod, modCtx, kw, stbl, f1, v1, exps2, seen2)
			} else if alTruthy(xarImplFormP(f)) {
				traw, _ := xarImplHdr(f)
				tkey := xarResolveTraitKeyCtx(traw, modCtx, stbl)
				tmod := xarTraitKeyMod(tkey, stbl)
				mems, fwds := func() any { if alTruthy(xarT15ImplP(f, nil, stbl)) { return xarT15ErlCollectImplFuns(f, tkey, curmod, kw, stbl) }; return xarImplExpansionPartsIn(f, tkey, curmod, stbl) }()
				f1, v1, e1 := xarErlCollectFunsLoop(mems, curmod, modCtx, kw, stbl, funs, vars, nil, expSeen)
				exps1 := xarRevAppend(e1, exps)
				seen1 := xarErlAddSeenList(e1, expSeen)
				if (fwds == nil) {
					return xarErlCollectFunsLoop(rem, curmod, modCtx, kw, stbl, f1, v1, exps1, seen1)
				} else {
					f2, v2, e2 := xarErlCollectFunsLoop(fwds, tmod, xarModCtxEmpty(tmod), kw, stbl, f1, v1, nil, seen1)
					return xarErlCollectFunsLoop(
						rem,
						curmod,
						modCtx,
						kw,
						stbl,
						f2,
						v2,
						xarRevAppend(e2, exps1),
						xarErlAddSeenList(e2, seen1),
					)
				}
			} else if ((flen >= 3) &&
				(((alEqual(hn, "def") ||
							alEqual(hn, "defun") ||
							alEqual(hn, "def-") ||
							alEqual(hn, "defun-local")) &&
						alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
					(alEqual(hn, "defmacro") && symbolp(alHead(alTail(f)))))) {
				_, raw, _ := xarSplitFnHdr(alHead(alTail(f)))
				low := stringDowncase(raw)
				isMac := alEqual(hn, "defmacro")
				plist := alHead(alTail(alTail(f)))
				dar := func() any { if alTruthy(isMac) { return 0 }; return xarT15ErlWhereArity(alHead(alTail(f))) }()
				arity := alWrap((dar + xarErlCountParamsLoop(plist, isMac, 0)))
				fixK0 := xarFnFixedArity(plist, isMac, 0)
				fixK := func() any { if (fixK0 >= 0) { return alWrap((dar + fixK0)) }; return fixK0 }()
				ename := xarErlFlatFnName(raw, curmod, kw, stbl)
				key := func() any { if (curmod == nil) { return low }; return alCat(curmod, "/", low) }()
				eaKey := alCat(ename, "/", alStr(arity))
				funs0 := alPut(alPut(funs, key, alCons(ename, arity)), alCat("__def_", eaKey), true)
				funs1 := func() any { if (fixK >= 0) { return alPut(funs0, alCat("__var_macro_", key), fixK) }; return funs0 }()
				isPub := xarStrEq2(hn, "def", "defun")
				addExp := alAnd(isPub, func() any { return (!(alHas(expSeen, eaKey))) })
				return xarErlCollectFunsLoop(
					rem,
					curmod,
					modCtx,
					kw,
					stbl,
					funs1,
					vars,
					func() any { if alTruthy(addExp) { return alCons(eaKey, exps) }; return exps }(),
					func() any { if alTruthy(addExp) { return alPut(expSeen, eaKey, true) }; return expSeen }(),
				)
			} else if (alEqual(hn, "defvar") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				raw := alStr(alHead(alTail(f)))
				low := stringDowncase(raw)
				ename := xarErlFlatFnName(raw, curmod, kw, stbl)
				key := func() any { if (curmod == nil) { return low }; return alCat(curmod, "/", low) }()
				eaKey := alCat(ename, "/0")
				funs1 := alPut(funs, alCat("__def_", eaKey), true)
				vars1 := alPut(vars, key, ename)
				return xarErlCollectFunsLoop(rem, curmod, modCtx, kw, stbl, funs1, vars1, exps, expSeen)
			} else {
				return xarErlCollectFunsLoop(rem, curmod, modCtx, kw, stbl, funs, vars, exps, expSeen)
			}
		}
	}
}

// Insert a list of exported `name/arity` keys into the export deduplication map.
func xarErlAddSeenList(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xarErlAddSeenList(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Resolve a symbol call target to an Erlang local function, flattened inline-module function, or remote `mod:fn` call.
func xarErlResolveCallTarget(raw any, env any, stbl any) any {
	kw := xarErlEnvKw(env)
	n := alLen(raw)
	sl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return xarLastSlashLoop(raw, 0, n, -1) }()
	if ((sl > 0) && (alWrap((sl + 1)) < n) && alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw))) {
		pfx := stringDowncase(alSub(raw, 0, sl))
		mem := alSub(raw, alWrap((sl + 1)), n)
		al := xarErlEnvAliases(env)
		tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
		if alTruthy(xarInlineModP(tm, stbl)) {
			return xarErlFlatFnName(mem, tm, kw, stbl)
		} else {
			return alCat(xarErlModAtom(tm, kw), ":", xarErlAtomIdent(mem, kw))
		}
	} else {
		low := stringDowncase(raw)
		cm := xarErlEnvCurmod(env)
		if ((!(cm == nil)) &&
			(alTruthy(xarModHasDefP(cm, low, stbl)) || alHas(xarErlEnvFuns(env), alCat(cm, "/", low)))) {
			return xarErlFlatFnName(raw, cm, kw, stbl)
		} else if alTruthy(func() any {
			uq := xarErlEnvUnqual(env)
			return alAnd(
				(!(uq == nil)),
				func() any {
					return alAnd((!(alGet(uq, low) == nil)), func() any { return xarInlineModP(alGet(uq, low), stbl) })
				},
			)
		}()) {
			return xarErlFlatFnName(raw, alGet(xarErlEnvUnqual(env), low), kw, stbl)
		} else {
			return xarErlAtomIdent(raw, kw)
		}
	}
}

// Look up a function's prescanned `(erlang-name . arity)` pair so bare function-value references emit `fun name/arity`.
func xarErlLookupFunEntry(raw any, env any, stbl any) any {
	funs := xarErlEnvFuns(env)
	kw := xarErlEnvKw(env)
	n := alLen(raw)
	sl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return xarLastSlashLoop(raw, 0, n, -1) }()
	if ((sl > 0) && (alWrap((sl + 1)) < n) && alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw))) {
		pfx := stringDowncase(alSub(raw, 0, sl))
		meml := stringDowncase(alSub(raw, alWrap((sl + 1)), n))
		al := xarErlEnvAliases(env)
		tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
		return alGet(funs, alCat(tm, "/", meml))
	} else {
		low := stringDowncase(raw)
		cm := xarErlEnvCurmod(env)
		hitCm := func() any { if (cm == nil) { return nil }; return alGet(funs, alCat(cm, "/", low)) }()
		if (!(hitCm == nil)) {
			return hitCm
		} else {
			uq := xarErlEnvUnqual(env)
			tm := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
			hitUq := func() any { if (tm == nil) { return nil }; return alGet(funs, alCat(tm, "/", low)) }()
			if (!(hitUq == nil)) {
				return hitUq
			} else {
				return alGet(funs, low)
			}
		}
	}
}

// Look up the fixed leading parameter count of a variadic function or `defmacro` (`&rest` or dotted
// tail) in scope, returning nil for fixed-arity callees.
func xarErlLookupVarMacro(raw any, env any, stbl any) any {
	funs := xarErlEnvFuns(env)
	kw := xarErlEnvKw(env)
	n := alLen(raw)
	sl := func() any { if (alEqual(raw, "/") || alEqual(raw, "fx/") || alEqual(raw, "f64/")) { return -1 }; return xarLastSlashLoop(raw, 0, n, -1) }()
	if ((sl > 0) && (alWrap((sl + 1)) < n) && alTruthy(xarQualPrefixOk(raw, alSub(raw, 0, sl), kw))) {
		pfx := stringDowncase(alSub(raw, 0, sl))
		meml := stringDowncase(alSub(raw, alWrap((sl + 1)), n))
		al := xarErlEnvAliases(env)
		tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
		return alGet(funs, alCat("__var_macro_", tm, "/", meml))
	} else {
		low := stringDowncase(raw)
		cm := xarErlEnvCurmod(env)
		hitCm := func() any { if (cm == nil) { return nil }; return alGet(funs, alCat("__var_macro_", cm, "/", low)) }()
		if (!(hitCm == nil)) {
			return hitCm
		} else {
			uq := xarErlEnvUnqual(env)
			tm := func() any { if (uq == nil) { return nil }; return alGet(uq, low) }()
			hitUq := func() any { if (tm == nil) { return nil }; return alGet(funs, alCat("__var_macro_", tm, "/", low)) }()
			if (!(hitUq == nil)) {
				return hitUq
			} else {
				return alGet(funs, alCat("__var_macro_", low))
			}
		}
	}
}

// Split rendered call arguments into `k` fixed leading arguments (padding with `nil` if short) plus
// one Erlang list packing all remaining variadic arguments for a `&rest` macro call.
func xarErlPackVarArgs(avals any, k any, acc any) any {
	if (k <= 0) {
		return reverse(alCons(alCat("[", stringJoin(avals, ", "), "]"), acc))
	} else if (avals == nil) {
		return xarErlPackVarArgs(nil, alWrap((k - 1)), alCons("nil", acc))
	} else {
		return xarErlPackVarArgs(alTail(avals), alWrap((k - 1)), alCons(alHead(avals), acc))
	}
}

// Pack an Erlang call's trailing arguments into one list after `k` fixed leading arguments, leaving
// a fixed-arity callee and an under-applied call untouched.
func xarErlPackRestArgs(avals any, k any) any {
	if ((k < 0) || (xarProperListLen(avals) < k)) {
		return avals
	} else {
		return xarErlPackVarArgs(avals, k, nil)
	}
}

// Look up a `defvar` binding in scope so value references emit a zero-arity thunk call `var()`.
func xarErlLookupVarDef(raw any, env any) any {
	vars := xarErlEnvVars(env)
	low := stringDowncase(raw)
	cm := xarErlEnvCurmod(env)
	hitCm := func() any { if (cm == nil) { return nil }; return alGet(vars, alCat(cm, "/", low)) }()
	if (!(hitCm == nil)) {
		return hitCm
	} else {
		return alGet(vars, low)
	}
}

// Resolve ADT variant tag atom (clean idiomatic lowercase atom: None -> none, WorkResult -> work_result)
func xarErlAdtTag(vmem any, kw any) any {
	return xarErlAtomIdent(vmem, kw)
}

// Resolve struct record name atom, keeping a top-level name whose own text contains a slash
// (`|S/a|` -> `s_div_a`) intact instead of reading it as a `module/member` record.
func xarErlStructRecName(raw any, env any, stbl any) any {
	kw := xarErlEnvKw(env)
	key := xarStblResolveKey(raw, env, stbl)
	if (key == nil) {
		return xarErlAtomIdent(raw, kw)
	} else {
		sl := xarLastSlashLoop(key, 0, alLen(key), -1)
		if ((sl > 0) &&
			(alWrap((sl + 1)) < alLen(key)) &&
			alTruthy(xarModHasTypeP(alSub(key, 0, sl), alSub(key, alWrap((sl + 1)), alLen(key)), stbl))) {
			tm := alSub(key, 0, sl)
			mem := alSub(key, alWrap((sl + 1)), alLen(key))
			return xarErlFlatFnName(mem, tm, kw, stbl)
		} else {
			return xarErlAtomIdent(
				func() any { if alEqual(stringDowncase(raw), key) { return raw }; return key }(),
				kw,
			)
		}
	}
}

// Render a quoted list as an Erlang `[...]` list literal, using `[... | Tail]` syntax on improper/dotted tails.
func xarErlQuoteList(xs any, kw any, acc any) any {
	if (xs == nil) {
		return xarFmtDelim("[", "]", reverse(acc), "    ", nil, 100)
	} else if (pairp(xs) && (!(symbolp(alHead(xs)) && alEq(alHead(xs), alSym("__xa_vec_lit"))))) {
		return xarErlQuoteList(alTail(xs), kw, alCons(xarErlRenderQuote(alHead(xs), kw), acc))
	} else {
		tailS := xarErlRenderQuote(xs, kw)
		return alCat("[", stringJoin(reverse(acc), ", "), " | ", tailS, "]")
	}
}

// Render a scalar quoted Alien datum into Erlang syntax.
// local
func xarErlRenderQuoteAtom(q any, kw any) string {
	if (q == nil) {
		return "nil"
	} else if alEq(q, true) {
		return "true"
	} else if numberp(q) {
		return alStr(q)
	} else if f64p(q) {
		return xarErlF64Lit(q)
	} else if stringp(q) {
		return xarErlEscapeStr(q)
	} else if symbolp(q) {
		return xarErlAtomLit(alStr(q), kw)
	} else {
		return xarErlEscapeStr(formatSexp(q))
	}
}

// Render quoted Alien data into Erlang literals iteratively without stack overflow or O(D^3) indentation blowup.
func xarErlRenderQuote(q any, kw any) any {
	cfg := []any{"[", "]", "{al_vec, [", "]}", "[]", alSym("erl-bar"), "[", " | ", "]"}
	return xarRenderQuoteIter(
		q,
		func(a any) any {
			return xarErlRenderQuoteAtom(a, kw)
		},
		func(items any, isVec any) any {
			s := xarFmtDelim("[", "]", items, "    ", nil, 100)
			if alTruthy(isVec) {
				return alCat("{al_vec, ", s, "}")
			} else {
				return s
			}
		},
		cfg,
	)
}

// Quasiquote renderer: tracks nesting depth so (unquote x) and (unquote-splicing xs) evaluate only at depth 1.
func xarErlQqListHasSpliceP(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) &&
		symbolp(alHead(alHead(xs))) &&
		alEq(alHead(alHead(xs)), alSym("unquote-splicing"))) {
		return true
	} else {
		return xarErlQqListHasSpliceP(alTail(xs))
	}
}

// Render a splice-free quasiquoted list as an Erlang `[...]` (or `[... | Tail]`) list expression while
// threading quasiquote nesting depth.
func xarErlQqPlainList(xs any, env any, stbl any, depth any, acc any) any {
	if (xs == nil) {
		return alValues(alCat("[", stringJoin(reverse(acc), ", "), "]"), xarErlEnvUsed(env))
	} else if pairp(xs) {
		s, u1 := xarErlRenderQqDepth(alHead(xs), env, stbl, depth)
		return xarErlQqPlainList(alTail(xs), xarErlEnvWithUsed(env, u1), stbl, depth, alCons(s, acc))
	} else {
		ts, u1 := xarErlRenderQqDepth(xs, env, stbl, depth)
		return alValues(alCat("[", stringJoin(reverse(acc), ", "), " | ", ts, "]"), u1)
	}
}

// Render a depth-1 quasiquoted list containing `unquote-splicing` by concatenating singleton lists and
// spliced subexpressions with `++`.
func xarErlQqSpliceParts(xs any, env any, stbl any, depth any, acc any) any {
	if (xs == nil) {
		return alValues(alCat("(", stringJoin(reverse(acc), " ++ "), ")"), xarErlEnvUsed(env))
	} else if pairp(xs) {
		it := alHead(xs)
		if ((depth == 1) &&
			pairp(it) &&
			symbolp(alHead(it)) &&
			alEq(alHead(it), alSym("unquote-splicing")) &&
			pairp(alTail(it))) {
			s, u1 := xarErlExpr(alHead(alTail(it)), env, stbl, nil, 0)
			return xarErlQqSpliceParts(alTail(xs), xarErlEnvWithUsed(env, u1), stbl, depth, alCons(s, acc))
		} else {
			s, u1 := xarErlRenderQqDepth(it, env, stbl, depth)
			return xarErlQqSpliceParts(
				alTail(xs),
				xarErlEnvWithUsed(env, u1),
				stbl,
				depth,
				alCons(alCat("[", s, "]"), acc),
			)
		}
	} else {
		ts, u1 := xarErlRenderQqDepth(xs, env, stbl, depth)
		return alValues(alCat("(", stringJoin(reverse(alCons(ts, acc)), " ++ "), ")"), u1)
	}
}

// Render a quasiquoted template into Erlang expressions while tracking nesting depth so nested
// quasiquotes emit `[quasiquote, ...]` / `[unquote, ...]` data rather than undefined calls.
func xarErlRenderQqDepth(q any, env any, stbl any, depth any) any {
	kw := xarErlEnvKw(env)
	u := xarErlEnvUsed(env)
	if (q == nil) {
		return alValues("nil", u)
	} else if alEq(q, true) {
		return alValues("true", u)
	} else if numberp(q) {
		return alValues(alStr(q), u)
	} else if f64p(q) {
		return alValues(xarErlF64Lit(q), u)
	} else if stringp(q) {
		return alValues(xarErlEscapeStr(q), u)
	} else if symbolp(q) {
		return alValues(xarErlAtomLit(alStr(q), kw), u)
	} else if vecp(q) {
		ls, u1 := xarErlQqPlainList(xarVecToList(q), env, stbl, depth, nil)
		return alValues(alCat("al_vec(", ls, ")"), u1)
	} else if pairp(q) {
		if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote")) && pairp(alTail(q))) {
			if (depth == 1) {
				return xarErlExpr(alHead(alTail(q)), env, stbl, nil, 0)
			} else {
				inner, u1 := xarErlRenderQqDepth(alHead(alTail(q)), env, stbl, alWrap((depth - 1)))
				return alValues(alCat("[unquote, ", inner, "]"), u1)
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("unquote-splicing")) && pairp(alTail(q))) {
			if (depth == 1) {
				return xarErlExpr(alHead(alTail(q)), env, stbl, nil, 0)
			} else {
				inner, u1 := xarErlRenderQqDepth(alHead(alTail(q)), env, stbl, alWrap((depth - 1)))
				return alValues(alCat("['unquote-splicing', ", inner, "]"), u1)
			}
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("quasiquote")) && pairp(alTail(q))) {
			inner, u1 := xarErlRenderQqDepth(alHead(alTail(q)), env, stbl, alWrap((depth + 1)))
			return alValues(alCat("[quasiquote, ", inner, "]"), u1)
		} else if (symbolp(alHead(q)) && alEq(alHead(q), alSym("__xa_vec_lit"))) {
			ls, u1 := xarErlQqPlainList(alTail(q), env, stbl, depth, nil)
			return alValues(alCat("al_vec(", ls, ")"), u1)
		} else if ((depth == 1) && alTruthy(xarErlQqListHasSpliceP(q))) {
			return xarErlQqSpliceParts(q, env, stbl, depth, nil)
		} else {
			return xarErlQqPlainList(q, env, stbl, depth, nil)
		}
	} else {
		return alValues(xarErlEscapeStr(formatSexp(q)), u)
	}
}

// Render a top-level quasiquoted template (starting at nesting depth 1) into Erlang expressions.
func xarErlRenderQq(q any, env any, stbl any) any {
	return xarErlRenderQqDepth(q, env, stbl, 1)
}

// Zero-allocation check whether an Alien head name is guaranteed to evaluate to an Erlang boolean.
// local
func xarErlBoolHeadP(hn string) bool {
	if (alLen(hn) == 0) {
		return nil
	} else {
		__xar_case_k := alAt(hn, 0)
		switch __xar_case_k {
		case 60:
			return (alEqual(hn, "<") || alEqual(hn, "<="))
		case 62:
			return (alEqual(hn, ">") || alEqual(hn, ">="))
		case 61:
			return alEqual(hn, "=")
		case 102:
			return (alEqual(hn, "fx<") ||
				alEqual(hn, "fx<=") ||
				alEqual(hn, "fx>") ||
				alEqual(hn, "fx>=") ||
				alEqual(hn, "fx=") ||
				alEqual(hn, "f64<") ||
				alEqual(hn, "f64>") ||
				alEqual(hn, "f64<=") ||
				alEqual(hn, "f64>=") ||
				alEqual(hn, "f64=") ||
				alEqual(hn, "f64p") ||
				alEqual(hn, "futurep") ||
				alEqual(hn, "f64-vecp") ||
				alEqual(hn, "f32-vecp"))
		case 101:
			return (alEqual(hn, "eq") || alEqual(hn, "equal"))
		case 110:
			return (alEqual(hn, "null") || alEqual(hn, "not") || alEqual(hn, "numberp"))
		case 112:
			return (alEqual(hn, "pairp") || alEqual(hn, "pidp"))
		case 115:
			return (alEqual(hn, "symbolp") || alEqual(hn, "stringp"))
		case 118:
			return alEqual(hn, "vecp")
		case 109:
			return (alEqual(hn, "mapp") || alEqual(hn, "map-has"))
		case 104:
			return alEqual(hn, "has")
		case 105:
			return (alEqual(hn, "i64-vecp") || alEqual(hn, "i32-vecp"))
		case 117:
			return alEqual(hn, "u8-vecp")
		default:
			return nil
		}
	}
}

// Determine whether an expression statically produces an Erlang boolean so `al_truthy(...)` wrapping can be omitted.
func xarErlStaticBoolP(expr any, env any) any {
	if alEq(expr, true) {
		return (alGet(xarErlEnvRmap(env), "t") == nil)
	} else if (!pairp(expr)) {
		return nil
	} else if (!symbolp(alHead(expr))) {
		return nil
	} else {
		hn := alStr(alHead(expr))
		if (!(alGet(xarErlEnvRmap(env), hn) == nil)) {
			return nil
		} else if alTruthy(xarStrEq2(hn, "and", "or")) {
			return alAnd(
				xarProperListP(alTail(expr)),
				func() any {
					return xarErlAllStaticBoolP(alTail(expr), env)
				},
			)
		} else {
			return xarErlBoolHeadP(hn)
		}
	}
}

// Check that every operand in an `and`/`or` argument list is statically boolean so Erlang `andalso`/`orelse` suffices.
func xarErlAllStaticBoolP(xs any, env any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xarErlStaticBoolP(alHead(xs), env)) {
		return xarErlAllStaticBoolP(alTail(xs), env)
	} else {
		return nil
	}
}

// Zero-allocation check whether an Alien operator lowers to a legal Erlang `when` guard expression in value position.
// local
func xarErlGuardOpP(hn string) bool {
	if (alLen(hn) == 0) {
		return nil
	} else {
		__xar_case_k := alAt(hn, 0)
		switch __xar_case_k {
		case 60:
			return (alEqual(hn, "<") || alEqual(hn, "<="))
		case 62:
			return (alEqual(hn, ">") || alEqual(hn, ">="))
		case 61:
			return alEqual(hn, "=")
		case 43:
			return alEqual(hn, "+")
		case 45:
			return alEqual(hn, "-")
		case 42:
			return alEqual(hn, "*")
		case 101:
			return (alEqual(hn, "eq") || alEqual(hn, "equal"))
		case 102:
			return (alEqual(hn, "fx<") ||
				alEqual(hn, "fx<=") ||
				alEqual(hn, "fx>") ||
				alEqual(hn, "fx>=") ||
				alEqual(hn, "fx=") ||
				alEqual(hn, "f64<") ||
				alEqual(hn, "f64>") ||
				alEqual(hn, "f64<=") ||
				alEqual(hn, "f64>=") ||
				alEqual(hn, "f64=") ||
				alEqual(hn, "f64+") ||
				alEqual(hn, "f64-") ||
				alEqual(hn, "f64*"))
		default:
			return nil
		}
	}
}

// Zero-allocation check whether a unary predicate head maps directly to a 1-arg Erlang guard BIF.
// local
func xarErlGuardUnaryPredP(hn string) bool {
	return (alEqual(hn, "numberp") ||
		alEqual(hn, "f64p") ||
		alEqual(hn, "symbolp") ||
		alEqual(hn, "mapp") ||
		alEqual(hn, "pidp") ||
		alEqual(hn, "stringp"))
}

// Recursively verify that every argument to a candidate Erlang guard operation is itself guard-safe
// under the requested boolean-vs-value guard context.
func xarErlGuardArgsSafeInP(xs any, env any, boolCtx any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return alAnd(
			xarErlGuardSafeInP(alHead(xs), env, boolCtx),
			func() any {
				return xarErlGuardArgsSafeInP(alTail(xs), env, boolCtx)
			},
		)
	} else {
		return nil
	}
}

// Check whether an expression is safe in an Erlang `when` guard under `bool-ctx` (`t` for top-level
// boolean guard position where `not`/`and`/`or` lower directly; `nil` for value position).
func xarErlGuardSafeInP(expr any, env any, boolCtx any) any {
	if ((expr == nil) || alEq(expr, true) || numberp(expr) || f64p(expr) || stringp(expr)) {
		return true
	} else if symbolp(expr) {
		return (!(alGet(xarErlEnvRmap(env), alStr(expr)) == nil))
	} else if (pairp(expr) && symbolp(alHead(expr))) {
		hn := alStr(alHead(expr))
		args := alTail(expr)
		if alEqual(hn, "quote") {
			return true
		} else if (!(alGet(xarErlEnvRmap(env), hn) == nil)) {
			return nil
		} else if alEqual(hn, "not") {
			return alAnd(
				boolCtx,
				func() any {
					return alAnd(
						(xarProperListLen(args) == 1),
						func() any {
							return xarErlGuardSafeInP(alHead(args), env, true)
						},
					)
				},
			)
		} else if alTruthy(xarStrEq2(hn, "and", "or")) {
			return alAnd(
				boolCtx,
				func() any {
					return alAnd(xarProperListP(args), func() any { return xarErlGuardArgsSafeInP(args, env, true) })
				},
			)
		} else if (alEqual(hn, "null") || alEqual(hn, "pairp") || alEqual(hn, "vecp")) {
			return alAnd(
				(xarProperListLen(args) == 1),
				func() any {
					return alAnd(
						xarAtomExprP(alHead(args)),
						func() any {
							return xarErlGuardSafeInP(alHead(args), env, nil)
						},
					)
				},
			)
		} else if alTruthy(xarErlGuardUnaryPredP(hn)) {
			return alAnd(
				(xarProperListLen(args) == 1),
				func() any {
					return xarErlGuardSafeInP(alHead(args), env, nil)
				},
			)
		} else if (alTruthy(xarErlGuardOpP(hn)) && alTruthy(xarProperListP(args))) {
			return xarErlGuardArgsSafeInP(args, env, nil)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check whether a `:when` guard expression can be emitted directly in an Erlang `when` clause without
// violating BEAM guard restrictions.
func xarErlGuardSafeP(expr any, env any) any {
	return xarErlGuardSafeInP(expr, env, true)
}

// Render a boolean condition expression (always evaluates to true/false)
func xarErlCondList(xs any, env any, stbl any, acc any) (any, any) {
	if (xs == nil) {
		return reverse(acc), xarErlEnvUsed(env)
	} else {
		s, u1 := xarErlCond(alHead(xs), env, stbl)
		return xarErlCondList(alTail(xs), xarErlEnvWithUsed(env, u1), stbl, alCons(s, acc))
	}
}

// Render an expression in Erlang boolean context using `not`/`andalso`/`orelse` and wrapping non-booleans in `al_truthy(...)`.
func xarErlCond(expr any, env any, stbl any) any {
	hn := func() any { if (pairp(expr) && symbolp(alHead(expr))) { return alStr(alHead(expr)) }; return "" }()
	local := (!(alGet(xarErlEnvRmap(env), hn) == nil))
	args := func() any { if pairp(expr) { return alTail(expr) }; return nil }()
	n := xarProperListLen(args)
	if alTruthy(xarT18PredicateP(expr)) {
		return xarErlExpr(expr, env, stbl, nil, 0)
	} else if ((!alTruthy(local)) && alEqual(hn, "not") && (n == 1)) {
		s, u1 := xarErlCond(alHead(args), env, stbl)
		return alValues(alCat("(not ", s, ")"), u1)
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n >= 2)) {
		parts, u1 := xarErlCondList(args, env, stbl, nil)
		op := func() any { if alEqual(hn, "and") { return "andalso" }; return "orelse" }()
		return alValues(xarFmtBinChain(parts, op, "    ", 96), u1)
	} else {
		s, u1 := xarErlExpr(expr, env, stbl, nil, 0)
		if alTruthy(xarErlStaticBoolP(expr, env)) {
			return alValues(s, u1)
		} else {
			return alValues(alCat("al_truthy(", s, ")"), u1)
		}
	}
}

// Render each operand of an `and`/`or` guard list in BEAM-legal Erlang `when` guard context.
func xarErlGuardExprList(xs any, env any, stbl any, acc any) (any, any) {
	if (xs == nil) {
		return reverse(acc), xarErlEnvUsed(env)
	} else {
		s, u1 := xarErlGuardExpr(alHead(xs), env, stbl)
		return xarErlGuardExprList(alTail(xs), xarErlEnvWithUsed(env, u1), stbl, alCons(s, acc))
	}
}

// Render a guard-safe expression in Erlang `when` context without ever calling local `al_truthy(...)`,
// using inline `((X =/= nil) andalso (X =/= false))` for non-statically-boolean subexpressions.
func xarErlGuardExpr(expr any, env any, stbl any) any {
	hn := func() any { if (pairp(expr) && symbolp(alHead(expr))) { return alStr(alHead(expr)) }; return "" }()
	local := (!(alGet(xarErlEnvRmap(env), hn) == nil))
	args := func() any { if pairp(expr) { return alTail(expr) }; return nil }()
	n := xarProperListLen(args)
	if ((!alTruthy(local)) && alEqual(hn, "not") && (n == 1)) {
		s, u1 := xarErlGuardExpr(alHead(args), env, stbl)
		return alValues(alCat("(not ", s, ")"), u1)
	} else if ((!alTruthy(local)) && alEqual(hn, "and") && (n == 0)) {
		return alValues("true", xarErlEnvUsed(env))
	} else if ((!alTruthy(local)) && alEqual(hn, "or") && (n == 0)) {
		return alValues("false", xarErlEnvUsed(env))
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n == 1)) {
		return xarErlGuardExpr(alHead(args), env, stbl)
	} else if ((!alTruthy(local)) && alTruthy(xarStrEq2(hn, "and", "or")) && (n >= 2)) {
		parts, u1 := xarErlGuardExprList(args, env, stbl, nil)
		op := func() any { if alEqual(hn, "and") { return " andalso " }; return " orelse " }()
		return alValues(alCat("(", stringJoin(parts, op), ")"), u1)
	} else {
		s, u1 := xarErlExpr(expr, env, stbl, nil, 0)
		if alTruthy(xarErlStaticBoolP(expr, env)) {
			return alValues(s, u1)
		} else {
			return alValues(alCat("((", s, " =/= nil) andalso (", s, " =/= false))"), u1)
		}
	}
}

// Compute the Cartesian expansion of a pattern argument list so nested `(or ...)` patterns flatten into separate Erlang clauses.
func xarErlPatExpandList(pats any, acc any) any {
	if (!pairp(pats)) {
		return []any{reverse(acc)}
	} else {
		alts := xarErlExpandOrPat(alHead(pats))
		return xarErlPatExpandListAlts(alts, alTail(pats), acc, nil)
	}
}

// Helper folding each alternative of a head sub-pattern across the expanded tails of the remaining pattern arguments.
func xarErlPatExpandListAlts(alts any, rem any, acc any, out any) any {
	if (alts == nil) {
		return out
	} else {
		sub := xarErlPatExpandList(rem, alCons(alHead(alts), acc))
		return xarErlPatExpandListAlts(alTail(alts), rem, acc, xarAppendFast(out, sub))
	}
}

// Flatten all branches of an `(or p1 p2 ...)` pattern into a single list of expanded alternative patterns.
func xarErlExpandOrList(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xarErlExpandOrList(alTail(xs), xarAppendFast(acc, xarErlExpandOrPat(alHead(xs))))
	}
}

// Expand any `(or ...)` sub-patterns inside an Alien pattern into a list of concrete patterns Erlang `case`/`receive` accepts.
func xarErlExpandOrPat(pat any) any {
	if (!pairp(pat)) {
		return []any{pat}
	} else if (symbolp(alHead(pat)) &&
		(alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit")))) {
		return []any{pat}
	} else if (symbolp(alHead(pat)) &&
		alEq(alHead(pat), alSym("or")) &&
		alTruthy(xarProperListP(alTail(pat)))) {
		if (alTail(pat) == nil) {
			return []any{alSym("_")}
		} else {
			return xarErlExpandOrList(alTail(pat), nil)
		}
	} else if (symbolp(alHead(pat)) && alTruthy(xarProperListP(alTail(pat)))) {
		argLists := xarErlPatExpandList(alTail(pat), nil)
		return xarErlPrependHead(alHead(pat), argLists, nil)
	} else {
		return []any{pat}
	}
}

// Re-attach a constructor head symbol to each expanded argument tuple produced by `(or ...)` pattern expansion.
func xarErlPrependHead(hd any, argLists any, acc any) any {
	if (argLists == nil) {
		return reverse(acc)
	} else {
		return xarErlPrependHead(hd, alTail(argLists), alCons(alCons(hd, alHead(argLists)), acc))
	}
}

// Render a sequence of sub-patterns into Erlang patterns while threading pattern-local variable bindings for non-linear checks.
func xarErlPatList(pats any, env any, stbl any, isAdt any, pvars any, acc any) (any, any, any) {
	if (!pairp(pats)) {
		return reverse(acc), env, pvars
	} else {
		ps, env1, pv1 := xarErlRenderPat(alHead(pats), env, stbl, isAdt, pvars)
		return xarErlPatList(alTail(pats), env1, stbl, isAdt, pv1, alCons(ps, acc))
	}
}

// Render struct pattern fields as Erlang `#rec{field = Pat}` matches, omitting wildcard `_` slots.
func xarErlPatStructFields(fields any, args any, env any, stbl any, isAdt any, pvars any, kw any, acc any) (any, any, any) {
	if ((!pairp(fields)) || (!pairp(args))) {
		return reverse(acc), env, pvars
	} else {
		fname := xarErlAtomIdent(alStr(alHead(fields)), kw)
		apat := alHead(args)
		if (symbolp(apat) && alEqual(alStr(apat), "_")) {
			return xarErlPatStructFields(alTail(fields), alTail(args), env, stbl, isAdt, pvars, kw, acc)
		} else {
			ps, env1, pv1 := xarErlRenderPat(apat, env, stbl, isAdt, pvars)
			return xarErlPatStructFields(
				alTail(fields),
				alTail(args),
				env1,
				stbl,
				isAdt,
				pv1,
				kw,
				alCons(alCat(fname, " = ", ps), acc),
			)
		}
	}
}

// Render an Alien pattern (literals, variables, cons/list/vec, ADT tagged tuples, or `#record{}`) into native Erlang pattern syntax.
func xarErlRenderPat(pat any, env any, stbl any, isAdt any, pvars any) any {
	kw := xarErlEnvKw(env)
	if (pat == nil) {
		return alValues("nil", env, pvars)
	} else if alEq(pat, true) {
		return alValues(func() any { if alTruthy(isAdt) { return "_" }; return "true" }(), env, pvars)
	} else if numberp(pat) {
		return alValues(alStr(pat), env, pvars)
	} else if f64p(pat) {
		return alValues(xarErlF64Lit(pat), env, pvars)
	} else if stringp(pat) {
		return alValues(xarErlEscapeStr(pat), env, pvars)
	} else if symbolp(pat) {
		nm := alStr(pat)
		if alEqual(nm, "_") {
			return alValues("_", env, pvars)
		} else if alEqual(nm, "nil") {
			return alValues("nil", env, pvars)
		} else if alEqual(nm, "t") {
			return alValues(func() any { if alTruthy(isAdt) { return "_" }; return "true" }(), env, pvars)
		} else if alTruthy(xarAdtZeroFieldInP(pat, env, stbl)) {
			_, _, vmem, _ := xarResolveAdtVar(nm, env, stbl)
			return alValues(alCat("{", xarErlAdtTag(vmem, kw), "}"), env, pvars)
		} else if (!(alGet(pvars, nm) == nil)) {
			return alValues(alGet(pvars, nm), env, pvars)
		} else {
			vnm, env1 := xarErlAllocVar(pat, env)
			return alValues(vnm, env1, alPut(pvars, nm, vnm))
		}
	} else if (!pairp(pat)) {
		return alValues("_", env, pvars)
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return alValues(xarErlRenderQuote(
			func() any { if pairp(alTail(pat)) { return alHead(alTail(pat)) }; return nil }(),
			kw,
		), env, pvars)
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		els, env1, pv1 := xarErlPatList(alTail(pat), env, stbl, isAdt, pvars, nil)
		return alValues(alCat("{al_vec, [", stringJoin(els, ", "), "]}"), env1, pv1)
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if (alEqual(hn, "cons") && (xarProperListLen(args) == 2)) {
			hs, env1, pv1 := xarErlRenderPat(alHead(args), env, stbl, isAdt, pvars)
			ts, env2, pv2 := xarErlRenderPat(alHead(alTail(args)), env1, stbl, isAdt, pv1)
			return alValues(alCat("[", hs, " | ", ts, "]"), env2, pv2)
		} else if alEqual(hn, "list") {
			els, env1, pv1 := xarErlPatList(args, env, stbl, isAdt, pvars, nil)
			return alValues(alCat("[", stringJoin(els, ", "), "]"), env1, pv1)
		} else if alEqual(hn, "vec") {
			els, env1, pv1 := xarErlPatList(args, env, stbl, isAdt, pvars, nil)
			return alValues(alCat("{al_vec, [", stringJoin(els, ", "), "]}"), env1, pv1)
		} else if alTruthy(xarAdtCtorHeadP(hn, env, stbl)) {
			_, _, vmem, _ := xarResolveAdtVar(hn, env, stbl)
			els, env1, pv1 := xarErlPatList(args, env, stbl, isAdt, pvars, nil)
			tag := xarErlAdtTag(vmem, kw)
			if (els == nil) {
				return alValues(alCat("{", tag, "}"), env1, pv1)
			} else {
				return alValues(alCat("{", tag, ", ", stringJoin(els, ", "), "}"), env1, pv1)
			}
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			rname := xarErlStructRecName(hn, env, stbl)
			fields := xarStblGetFieldsIn(hn, env, stbl)
			fls, env1, pv1 := xarErlPatStructFields(fields, args, env, stbl, isAdt, pvars, kw, nil)
			return alValues(alCat("#", rname, "{", stringJoin(fls, ", "), "}"), env1, pv1)
		} else {
			return alValues("_", env, pvars)
		}
	} else {
		return alValues("_", env, pvars)
	}
}

// Render a list of argument expressions into Erlang expression strings while threading the used-variable set.
func xarErlExprList(xs any, env any, stbl any, acc any) any {
	if (xs == nil) {
		return alValues(reverse(acc), xarErlEnvUsed(env))
	} else if pairp(xs) {
		s, u1 := xarErlExpr(alHead(xs), env, stbl, nil, 0)
		return xarErlExprList(alTail(xs), xarErlEnvWithUsed(env, u1), stbl, alCons(s, acc))
	} else {
		s, u1 := xarErlExpr(xs, env, stbl, nil, 0)
		return alValues(reverse(alCons(s, acc)), u1)
	}
}

// Left-fold rendered operands with an Erlang binary infix operator, parenthesizing each step to preserve Lisp precedence.
func xarErlFoldBin(op any, vals any, acc any) any {
	if (vals == nil) {
		return acc
	} else {
		return xarErlFoldBin(op, alTail(vals), alCat("(", acc, " ", op, " ", alHead(vals), ")"))
	}
}

// Expand 2+ comparison operands into pairwise Erlang `andalso`-chained comparisons.
func xarErlFoldCmp(op any, vals any, acc any) any {
	if ((vals == nil) || (alTail(vals) == nil)) {
		if (acc == nil) {
			return "true"
		} else if (alTail(acc) == nil) {
			return alHead(acc)
		} else {
			return alCat("(", stringJoin(reverse(acc), " andalso "), ")")
		}
	} else {
		return xarErlFoldCmp(
			op,
			alTail(vals),
			alCons(alCat("(", alHead(vals), " ", op, " ", alHead(alTail(vals)), ")"), acc),
		)
	}
}

// Map Alien arithmetic and bitwise primitives to Erlang infix operators (`+`, `-`, `*`, `/`, `band`, `bor`, `bxor`, `bsl`, `bsr`).
func xarErlInfixOp(hn any) any {
	if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
		return "+"
	} else if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
		return "-"
	} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
		return "*"
	} else if alEqual(hn, "f64/") {
		return "/"
	} else if alEqual(hn, "fxand") {
		return "band"
	} else if alEqual(hn, "fxor") {
		return "bor"
	} else if alEqual(hn, "fxxor") {
		return "bxor"
	} else if alEqual(hn, "fxshl") {
		return "bsl"
	} else if alEqual(hn, "fxshr") {
		return "bsr"
	} else {
		return nil
	}
}

// Map Alien ordering and equality primitives to Erlang comparison operators (`<`, `=<`, `>`, `>=`, `==`, `=:=`).
func xarErlCmpOp(hn any) any {
	if (alEqual(hn, "<") || alEqual(hn, "fx<") || alEqual(hn, "f64<")) {
		return "<"
	} else if (alEqual(hn, "<=") || alEqual(hn, "fx<=") || alEqual(hn, "f64<=")) {
		return "=<"
	} else if (alEqual(hn, ">") || alEqual(hn, "fx>") || alEqual(hn, "f64>")) {
		return ">"
	} else if (alEqual(hn, ">=") || alEqual(hn, "fx>=") || alEqual(hn, "f64>=")) {
		return ">="
	} else if (alEqual(hn, "=") || alEqual(hn, "f64=")) {
		return "=="
	} else if (alEqual(hn, "fx=") || alEqual(hn, "eq") || alEqual(hn, "equal")) {
		return "=:="
	} else {
		return nil
	}
}

// Render sequence of expressions (progn / body). If in-seq is nil and >1 expr, wrap in begin..end.
func xarErlRenderSeqItems(exprs any, env any, stbl any, lvl any, acc any) (any, any) {
	if (!pairp(exprs)) {
		return reverse(acc), xarErlEnvUsed(env)
	} else {
		isLast := (!pairp(alTail(exprs)))
		s, u1 := xarErlExpr(alHead(exprs), env, stbl, isLast, lvl)
		return xarErlRenderSeqItems(alTail(exprs), xarErlEnvWithUsed(env, u1), stbl, lvl, alCons(s, acc))
	}
}

// Render a sequence of expressions as comma-separated Erlang statements, wrapping multi-expression bodies in `begin ... end` when needed.
func xarErlRenderBody(exprs any, env any, stbl any, inSeq any, lvl any) any {
	pad := xarIndent(lvl)
	if (!pairp(exprs)) {
		return alValues("nil", xarErlEnvUsed(env))
	} else if (!pairp(alTail(exprs))) {
		return xarErlExpr(alHead(exprs), env, stbl, inSeq, lvl)
	} else {
		items, u1 := xarErlRenderSeqItems(
	exprs,
	env,
	stbl,
	func() any { if alTruthy(inSeq) { return lvl }; return alWrap((lvl + 1)) }(),
	nil,
)
		sep := alCat(",\n", xarIndent(func() any { if alTruthy(inSeq) { return lvl }; return alWrap((lvl + 1)) }()))
		if alTruthy(inSeq) {
			return alValues(stringJoin(items, sep), u1)
		} else {
			return alValues(alCat("begin\n", xarIndent(alWrap((lvl + 1))), stringJoin(items, sep), "\n", pad, "end"), u1)
		}
	}
}

// let / par-let (parallel RHS evaluation in outer-env, fresh LHS vars)
func xarErlLetPrep(bnds any, outerEnv any, bindEnv any, stbl any, lvl any, acc any) (any, any) {
	if (bnds == nil) {
		return reverse(acc), bindEnv
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr, u1 := xarErlExpr(rhs, xarErlEnvWithUsed(outerEnv, xarErlEnvUsed(bindEnv)), stbl, nil, lvl)
		benv1 := xarErlEnvWithUsed(bindEnv, u1)
		sym, _, _ := xarSplitLetLhs(lhs)
		nm, benv2 := xarErlAllocVar(sym, benv1)
		return xarErlLetPrep(alTail(bnds), outerEnv, benv2, stbl, lvl, alCons(alCat(nm, " = ", rstr), acc))
	}
}

// Render `(let ...)` / `(par-let ...)` in Erlang by evaluating RHS forms in the outer scope before binding fresh LHS variables.
func xarErlRenderLet(bnds any, body any, isPar any, env any, stbl any, inSeq any, lvl any) (any, any) {
	if ((bnds == nil) || (!alTruthy(xarProperListP(bnds)))) {
		return xarErlRenderBody(body, env, stbl, inSeq, lvl)
	} else {
		ilvl := func() any { if alTruthy(inSeq) { return lvl }; return alWrap((lvl + 1)) }()
		assigns, env2 := xarErlLetPrep(bnds, env, env, stbl, ilvl, nil)
		bstr, u2 := xarErlRenderBody(body, env2, stbl, true, ilvl)
		pad := xarIndent(ilvl)
		sep := alCat(",\n", pad)
		cmt := func() any { if alTruthy(isPar) { return alCat("% par-let\n", pad) }; return "" }()
		seq := alCat(cmt, stringJoin(assigns, sep), sep, bstr)
		if alTruthy(inSeq) {
			return seq, u2
		} else {
			return alCat("begin\n", pad, seq, "\n", xarIndent(lvl), "end"), u2
		}
	}
}

// let* (sequential bindings)
func xarErlLetstarLoop(bnds any, env any, stbl any, lvl any, acc any) (any, any) {
	if (bnds == nil) {
		return reverse(acc), env
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr, u1 := xarErlExpr(rhs, env, stbl, nil, lvl)
		env1 := xarErlEnvWithUsed(env, u1)
		sym, _, _ := xarSplitLetLhs(lhs)
		nm, env2 := xarErlAllocVar(sym, env1)
		return xarErlLetstarLoop(alTail(bnds), env2, stbl, lvl, alCons(alCat(nm, " = ", rstr), acc))
	}
}

// Render sequential `(let* ...)` bindings in Erlang, wrapping in `begin ... end` when outside a statement sequence.
func xarErlRenderLetstar(bnds any, body any, env any, stbl any, inSeq any, lvl any) (any, any) {
	if ((bnds == nil) || (!alTruthy(xarProperListP(bnds)))) {
		return xarErlRenderBody(body, env, stbl, inSeq, lvl)
	} else {
		ilvl := func() any { if alTruthy(inSeq) { return lvl }; return alWrap((lvl + 1)) }()
		assigns, env2 := xarErlLetstarLoop(bnds, env, stbl, ilvl, nil)
		bstr, u2 := xarErlRenderBody(body, env2, stbl, true, ilvl)
		pad := xarIndent(ilvl)
		sep := alCat(",\n", pad)
		seq := alCat(stringJoin(assigns, sep), sep, bstr)
		if alTruthy(inSeq) {
			return seq, u2
		} else {
			return alCat("begin\n", pad, seq, "\n", xarIndent(lvl), "end"), u2
		}
	}
}

// bind / mv-let (multiple values via {values, A, B, ...})
func xarErlBindVarsLoop(vars any, env any, acc any) (any, any) {
	if (vars == nil) {
		return reverse(acc), env
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(vars))
		nm, env1 := xarErlAllocVar(sym, env)
		return xarErlBindVarsLoop(alTail(vars), env1, alCons(nm, acc))
	}
}

// Render `(mv-let ...)` / `(bind ...)` in Erlang by pattern-matching single results or `{values, ...}` tuples.
func xarErlRenderMvlet(vars any, prod any, body any, env any, stbl any, inSeq any, lvl any) (any, any) {
	ilvl := func() any { if alTruthy(inSeq) { return lvl }; return alWrap((lvl + 1)) }()
	pstr, u1 := xarErlExpr(prod, env, stbl, nil, ilvl)
	env1 := xarErlEnvWithUsed(env, u1)
	if ((vars == nil) || (!alTruthy(xarProperListP(vars)))) {
		bstr, u2 := xarErlRenderBody(body, env1, stbl, true, ilvl)
		pad := xarIndent(ilvl)
		seq := alCat("_ = ", pstr, ",\n", pad, bstr)
		if alTruthy(inSeq) {
			return seq, u2
		} else {
			return alCat("begin\n", pad, seq, "\n", xarIndent(lvl), "end"), u2
		}
	} else {
		vnames, env2 := xarErlBindVarsLoop(vars, env1, nil)
		bstr, u2 := xarErlRenderBody(body, env2, stbl, true, ilvl)
		pad := xarIndent(ilvl)
		lhs := func() any { if (alTail(vnames) == nil) { return alHead(vnames) }; return alCat("{values, ", stringJoin(vnames, ", "), "}") }()
		seq := alCat(lhs, " = ", pstr, ",\n", pad, bstr)
		if alTruthy(inSeq) {
			return seq, u2
		} else {
			return alCat("begin\n", pad, seq, "\n", xarIndent(lvl), "end"), u2
		}
	}
}

// if / cond (using case ... of true -> ...; false -> ... end so ANY expression is valid!)
// Cap Erlang nested-case indentation at 200 levels (800 spaces, above all real files) to prevent O(N^2) space DoS.
// local
func xarErlIndent(lvl int64) string {
	return xarIndent(func() any { if (lvl > 200) { return 200 }; return lvl }())
}

// Tail-recursively prepend elements of REVS in reverse order onto TAIL.
// local
func xarErlRevAppend(revs XarStrlist, tail XarStrlist) XarStrlist {
	if (revs == nil) {
		return tail
	} else {
		return xarErlRevAppend(alTail(revs), alCons(alHead(revs), tail))
	}
}

func xarErlFmtBranch(cpad any, head any, bstr any, blvl any) any {
	if alTruthy(xarStrContainsP(bstr, "\n")) {
		return alCat(cpad, head, " ->\n", xarErlIndent(blvl), bstr)
	} else {
		return alCat(cpad, head, " -> ", bstr)
	}
}

// True when `(cond . cls)` is guaranteed to emit a multi-line `case ... of\n...\nend` expression.
// local
func xarErlCondMultilineP(cls any, env any) bool {
	if (!pairp(cls)) {
		return nil
	} else if (!pairp(alHead(cls))) {
		return xarErlCondMultilineP(alTail(cls), env)
	} else {
		tst := alHead(alHead(cls))
		return (!((alEq(tst, true) && (alGet(xarErlEnvRmap(env), "t") == nil)) ||
			(alEq(tst, alSym("else")) && (alGet(xarErlEnvRmap(env), "else") == nil)) ||
			(pairp(tst) && alEq(alHead(tst), alSym("quote")) && alEq(alHead(alTail(tst)), true))))
	}
}

// Push an Erlang `if` branch (`true`/`false`), unpacking nested `if`/multiline `cond` in O(1) stack.
// local
func xarErlPushIfBranch(cpad string, head string, expr any, blvl int64, env any, rest any) any {
	ip := xarIfParts(expr)
	if (!(ip == nil)) {
		return alCons([]any{alSym("raw"), alCat(cpad, head, " ->\n", xarErlIndent(blvl))}, alCons([]any{alSym("if-node"), alAt(ip, 0), alAt(ip, 1), alAt(ip, 2), blvl}, rest))
	} else if (pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEq(alHead(expr), alSym("cond")) &&
		alTruthy(xarErlCondMultilineP(alTail(expr), env))) {
		return alCons([]any{alSym("raw"), alCat(cpad, head, " ->\n", xarErlIndent(blvl))}, alCons([]any{alSym("cond-node"), alTail(expr), blvl}, rest))
	} else {
		return alCons([]any{alSym("branch"), cpad, head, expr, blvl}, rest)
	}
}

// Tail-recursively render arbitrarily deep nested Erlang `if`/`cond` expressions in O(1) stack and O(N) time.
// local
func xarErlIfcondLoop(work any, env any, stbl any, acc any) (any, any) {
	if (work == nil) {
		return bytesConcat(reverse(acc)), xarErlEnvUsed(env)
	} else {
		fr := alHead(work)
		rem := alTail(work)
		tag := alAt(fr, 0)
		if alEq(tag, alSym("raw")) {
			return xarErlIfcondLoop(rem, env, stbl, alCons(alAt(fr, 1), acc))
		} else if alEq(tag, alSym("branch")) {
			bstr, u1 := xarErlExpr(alAt(fr, 3), env, stbl, true, alAt(fr, 4))
			return xarErlIfcondLoop(
				rem,
				xarErlEnvWithUsed(env, u1),
				stbl,
				alCons(xarErlFmtBranch(alAt(fr, 1), alAt(fr, 2), bstr, alAt(fr, 4)), acc),
			)
		} else if alEq(tag, alSym("body")) {
			es := alAt(fr, 1)
			lvl := alAt(fr, 2)
			if (pairp(es) && (alTail(es) == nil)) {
				e := alHead(es)
				ip := xarIfParts(e)
				if (!(ip == nil)) {
					return xarErlIfcondLoop(
						alCons([]any{alSym("if-node"), alAt(ip, 0), alAt(ip, 1), alAt(ip, 2), lvl}, rem),
						env,
						stbl,
						acc,
					)
				} else if (pairp(e) && symbolp(alHead(e)) && alEq(alHead(e), alSym("cond"))) {
					return xarErlIfcondLoop(alCons([]any{alSym("cond-node"), alTail(e), lvl}, rem), env, stbl, acc)
				} else {
					bstr, u1 := xarErlRenderBody(es, env, stbl, true, lvl)
					return xarErlIfcondLoop(rem, xarErlEnvWithUsed(env, u1), stbl, alCons(bstr, acc))
				}
			} else {
				bstr, u1 := xarErlRenderBody(es, env, stbl, true, lvl)
				return xarErlIfcondLoop(rem, xarErlEnvWithUsed(env, u1), stbl, alCons(bstr, acc))
			}
		} else if alEq(tag, alSym("if-node")) {
			tst := alAt(fr, 1)
			thn := alAt(fr, 2)
			els := alAt(fr, 3)
			lvl := alAt(fr, 4)
			cstr, u1 := xarErlCond(tst, env, stbl)
			env1 := xarErlEnvWithUsed(env, u1)
			blvl := alWrap((lvl + 2))
			pad := xarErlIndent(lvl)
			cpad := xarErlIndent(alWrap((lvl + 1)))
			w1 := xarErlPushIfBranch(
				cpad,
				"false",
				els,
				blvl,
				env1,
				alCons([]any{alSym("raw"), alCat("\n", pad, "end")}, rem),
			)
			w2 := xarErlPushIfBranch(cpad, "true", thn, blvl, env1, alCons([]any{alSym("raw"), ";\n"}, w1))
			return xarErlIfcondLoop(w2, env1, stbl, alCons(alCat("case ", xarIndentCont(cstr, pad), " of\n"), acc))
		} else {
			clauses := alAt(fr, 1)
			lvl := alAt(fr, 2)
			if (!pairp(clauses)) {
				return xarErlIfcondLoop(rem, env, stbl, alCons("nil", acc))
			} else {
				cl := alHead(clauses)
				crem := alTail(clauses)
				if (!pairp(cl)) {
					return xarErlIfcondLoop(alCons([]any{alSym("cond-node"), crem, lvl}, rem), env, stbl, acc)
				} else {
					test := alHead(cl)
					body := alTail(cl)
					if ((alEq(test, true) && (alGet(xarErlEnvRmap(env), "t") == nil)) ||
						(alEq(test, alSym("else")) && (alGet(xarErlEnvRmap(env), "else") == nil)) ||
						(pairp(test) && alEq(alHead(test), alSym("quote")) && alEq(alHead(alTail(test)), true))) {
						if (body == nil) {
							return xarErlIfcondLoop(rem, env, stbl, alCons("true", acc))
						} else {
							return xarErlIfcondLoop(alCons([]any{alSym("body"), body, lvl}, rem), env, stbl, acc)
						}
					} else if (body == nil) {
						ts, u1 := xarErlExpr(test, env, stbl, nil, 0)
						vnm, env1 := xarErlFreshTmp("AlCond", xarErlEnvWithUsed(env, u1))
						pad := xarErlIndent(lvl)
						cpad := xarErlIndent(alWrap((lvl + 1)))
						return xarErlIfcondLoop(
							alCons([]any{alSym("cond-node"), crem, alWrap((lvl + 1))}, alCons([]any{alSym("raw"), alCat("\n", pad, "end")}, rem)),
							env1,
							stbl,
							alCons(alCat("case ", ts, " of\n", cpad, vnm, " when ", vnm, " =/= nil, ", vnm, " =/= false -> ", vnm, ";\n", cpad, "_ -> "), acc),
						)
					} else {
						cstr, u1 := xarErlCond(test, env, stbl)
						env1 := xarErlEnvWithUsed(env, u1)
						clvl := alWrap((lvl + 1))
						pad := xarErlIndent(lvl)
						cpad := xarErlIndent(alWrap((lvl + 1)))
						return xarErlIfcondLoop(
							alCons([]any{alSym("body"), body, clvl}, alCons([]any{alSym("raw"), alCat(";\n", cpad, "false -> ")}, alCons([]any{alSym("cond-node"), crem, clvl}, alCons([]any{alSym("raw"), alCat("\n", pad, "end")}, rem)))),
							env1,
							stbl,
							alCons(alCat("case ", xarIndentCont(cstr, pad), " of\n", cpad, "true -> "), acc),
						)
					}
				}
			}
		}
	}
}

// Render `(if ...)` as an Erlang `case <cond> of true -> ...; false -> ... end` in O(1) stack and O(N) time.
func xarErlRenderIf(tst any, thn any, els any, env any, stbl any, lvl any) any {
	return xarErlIfcondLoop([]any{[]any{alSym("if-node"), tst, thn, els, lvl}}, env, stbl, nil)
}

// Render `(cond ...)` clauses as nested Erlang `case` expressions in O(1) stack and O(N) time.
func xarErlRenderCondLoop(clauses any, env any, stbl any, lvl any) any {
	return xarErlIfcondLoop([]any{[]any{alSym("cond-node"), clauses, lvl}}, env, stbl, nil)
}

// Format an Erlang delimited list or argument list (never emitting a trailing comma) aligned to indent LVL.
func xarErlFmtDelim(open string, close_2 string, items XarStrlist, lvl int64, limit int64) string {
	return xarIndentCont(xarFmtDelim(open, close_2, items, "    ", nil, limit), xarErlIndent(lvl))
}

// Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
// local
func xarErlBoolTailStart(xs any, env any, idx int64, lastNb int64) int64 {
	if (!pairp(xs)) {
		return alWrap((lastNb + 1))
	} else {
		nxt := func() any { if alTruthy(xarErlStaticBoolP(alHead(xs), env)) { return lastNb }; return idx }()
		return xarErlBoolTailStart(alTail(xs), env, alWrap((idx + 1)), nxt)
	}
}

// Assemble outer multiline `and`/`or` frames in O(N) using prefix/reversed-suffix lists and one bytes-concat.
// local
func xarErlAndorMlFold(frames any, mid string, pfxs XarStrlist, revSfxs XarStrlist) string {
	if (frames == nil) {
		return bytesConcat(append(pfxs, alCons(mid, reverse(revSfxs))))
	} else {
		fr := alHead(frames)
		kind := alVecRef(fr, 0)
		a := alVecRef(fr, 1)
		b := alVecRef(fr, 2)
		pad := alVecRef(fr, 3)
		cpad := alVecRef(fr, 4)
		bpad := alVecRef(fr, 5)
		if alEq(kind, alSym("and")) {
			return xarErlAndorMlFold(
				alTail(frames),
				mid,
				alCons(alCat("case ", xarIndentCont(a, pad), " of\n", cpad, "true ->\n", bpad), pfxs),
				alCons(alCat(";\n", cpad, "false -> nil\n", pad, "end"), revSfxs),
			)
		} else {
			return xarErlAndorMlFold(
				alTail(frames),
				mid,
				alCons(alCat("case ", a, " of\n", cpad, b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, ";\n", cpad, "_ ->\n", bpad), pfxs),
				alCons(alCat("\n", pad, "end"), revSfxs),
			)
		}
	}
}

// Tail-recursively fold inner `and`/`or` frames inline while <= 96 chars with no newline, then switch to O(N) multiline assembly.
// local
func xarErlAndorFold(frames any, acc string) string {
	if (frames == nil) {
		return acc
	} else {
		fr := alHead(frames)
		kind := alVecRef(fr, 0)
		a := alVecRef(fr, 1)
		b := alVecRef(fr, 2)
		pad := alVecRef(fr, 3)
		cpad := alVecRef(fr, 4)
		bpad := alVecRef(fr, 5)
		canInline := ((alLen(acc) <= 96) && (stringFind(acc, "\n", 0) < 0))
		inline := func() any { if alTruthy(canInline) { return func() any { if alEq(kind, alSym("and")) { return alCat("case ", a, " of true -> ", acc, "; false -> nil end") }; return alCat("case ", a, " of ", b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, "; _ -> ", acc, " end") }() }; return "" }()
		if (alTruthy(canInline) && (alLen(inline) <= 96) && (stringFind(inline, "\n", 0) < 0)) {
			return xarErlAndorFold(alTail(frames), inline)
		} else {
			pfx := func() any { if alEq(kind, alSym("and")) { return alCat("case ", xarIndentCont(a, pad), " of\n", cpad, "true ->\n", bpad) }; return alCat("case ", a, " of\n", cpad, b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, ";\n", cpad, "_ ->\n", bpad) }()
			sfx := func() any { if alEq(kind, alSym("and")) { return alCat(";\n", cpad, "false -> nil\n", pad, "end") }; return alCat("\n", pad, "end") }()
			return xarErlAndorMlFold(alTail(frames), acc, []any{pfx}, []any{sfx})
		}
	}
}

// Tail-recursively evaluate `and`/`or` operands left-to-right and collect wrapper frames.
// local
func xarErlAndorFwd(hn string, args any, env any, stbl any, lvl int64, idx int64, btStart int64, frames any) any {
	pad := xarErlIndent(lvl)
	cpad := xarErlIndent(alWrap((lvl + 1)))
	bpad := xarErlIndent(alWrap((lvl + 2)))
	if (!pairp(args)) {
		return alValues(xarErlAndorFold(frames, func() any { if alEqual(hn, "and") { return "true" }; return "nil" }()), xarErlEnvUsed(env))
	} else if (!pairp(alTail(args))) {
		s, u1 := xarErlExpr(alHead(args), env, stbl, nil, lvl)
		return alValues(xarErlAndorFold(frames, s), u1)
	} else if (idx >= btStart) {
		parts, u1 := xarErlExprList(args, env, stbl, nil)
		op := func() any { if alEqual(hn, "and") { return "andalso" }; return "orelse" }()
		s := xarIndentCont(xarFmtBinChain(parts, op, "    ", 96), pad)
		return alValues(xarErlAndorFold(frames, s), u1)
	} else if alEqual(hn, "and") {
		cstr, u1 := xarErlCond(alHead(args), env, stbl)
		return xarErlAndorFwd(
			hn,
			alTail(args),
			xarErlEnvWithUsed(env, u1),
			stbl,
			alWrap((lvl + 2)),
			alWrap((idx + 1)),
			btStart,
			alCons([]any{alSym("and"), cstr, "", pad, cpad, bpad}, frames),
		)
	} else {
		fstr, u1 := xarErlExpr(alHead(args), env, stbl, nil, lvl)
		vnm, env1 := xarErlFreshTmp("AlOr", xarErlEnvWithUsed(env, u1))
		return xarErlAndorFwd(
			hn,
			alTail(args),
			env1,
			stbl,
			alWrap((lvl + 2)),
			alWrap((idx + 1)),
			btStart,
			alCons([]any{alSym("or"), fstr, vnm, pad, cpad, bpad}, frames),
		)
	}
}

// and / or in value position (preserves Alien deciding-operand semantics)
func xarErlRenderAndor(hn any, args any, env any, stbl any, lvl any) any {
	fargs := xarFlattenAndorArgs(hn, args, env)
	btStart := xarErlBoolTailStart(fargs, env, 0, -1)
	return xarErlAndorFwd(hn, fargs, env, stbl, lvl, 0, btStart, nil)
}

// case (Alien multi-key equality dispatch)
func xarErlCaseGuardList(vnm any, keys any, kw any, acc any) any {
	if (!pairp(keys)) {
		return stringJoin(reverse(acc), "; ")
	} else {
		return xarErlCaseGuardList(
			vnm,
			alTail(keys),
			kw,
			alCons(alCat(vnm, " =:= ", xarErlRenderQuote(alHead(keys), kw)), acc),
		)
	}
}

// Render `(case ...)` datum arms into Erlang `case` clauses, using `when V =:= ...` guards for multi-key clauses and stopping at defaults.
func xarErlRenderCaseClauses(clauses any, env any, stbl any, lvl any, hasDef any, acc any) (any, any) {
	if ((!pairp(clauses)) || alTruthy(hasDef)) {
		cpad := xarIndent(alWrap((lvl + 1)))
		finalAcc := func() any { if alTruthy(hasDef) { return acc }; return alCons(alCat(cpad, "_ -> nil"), acc) }()
		return reverse(finalAcc), xarErlEnvUsed(env)
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarErlRenderCaseClauses(rem, env, stbl, lvl, hasDef, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			cpad := xarIndent(alWrap((lvl + 1)))
			kw := xarErlEnvKw(env)
			if alTruthy(xarCaseDefaultP(kpat)) {
				bstr, u1 := xarErlRenderBody(body, env, stbl, true, alWrap((lvl + 1)))
				return xarErlRenderCaseClauses(
					nil,
					xarErlEnvWithUsed(env, u1),
					stbl,
					lvl,
					true,
					alCons(alCat(cpad, "_ -> ", bstr), acc),
				)
			} else if (xarCaseKeys(kpat) == nil) {
				return xarErlRenderCaseClauses(rem, env, stbl, lvl, nil, acc)
			} else {
				keys := xarCaseKeys(kpat)
				if (alTail(keys) == nil) {
					klit := xarErlRenderQuote(alHead(keys), kw)
					bstr, u1 := xarErlRenderBody(body, env, stbl, true, alWrap((lvl + 1)))
					return xarErlRenderCaseClauses(
						rem,
						xarErlEnvWithUsed(env, u1),
						stbl,
						lvl,
						nil,
						alCons(alCat(cpad, klit, " -> ", bstr), acc),
					)
				} else {
					vnm, env1 := xarErlFreshTmp("AlCase", env)
					grd := xarErlCaseGuardList(vnm, keys, kw, nil)
					bstr, u1 := xarErlRenderBody(body, env1, stbl, true, alWrap((lvl + 1)))
					return xarErlRenderCaseClauses(
						rem,
						xarErlEnvWithUsed(env1, u1),
						stbl,
						lvl,
						nil,
						alCons(alCat(cpad, vnm, " when ", grd, " -> ", bstr), acc),
					)
				}
			}
		}
	}
}

// Render `(case ...)` as an Erlang `case <scrut> of ... end` expression, falling back to `nil` when clauses are empty.
func xarErlRenderCase(scrut any, clauses any, env any, stbl any, lvl any) (any, any) {
	sstr, u1 := xarErlExpr(scrut, env, stbl, nil, 0)
	env1 := xarErlEnvWithUsed(env, u1)
	pad := xarIndent(lvl)
	if (clauses == nil) {
		return alCat("begin _ = ", sstr, ", nil end"), u1
	} else {
		cls, u2 := xarErlRenderCaseClauses(clauses, env1, stbl, lvl, nil, nil)
		return alCat("case ", sstr, " of\n", stringJoin(cls, ";\n"), "\n", pad, "end"), u2
	}
}

// match (Alien structural/ADT pattern matching with :when guards and or-patterns)
func xarErlPatIsWildP(pat any, env any, stbl any, isAdt any) any {
	if alEq(pat, alSym("_")) {
		return true
	} else if alEq(pat, alSym("else")) {
		return true
	} else if (alTruthy(isAdt) && alEq(pat, true)) {
		return true
	} else if symbolp(pat) {
		nm := alStr(pat)
		return ((!(alEqual(nm, "nil"))) &&
			(!(alEqual(nm, "t"))) &&
			(!(alTruthy(xarAdtZeroFieldInP(pat, env, stbl)))))
	} else {
		return nil
	}
}

// Emit Erlang `case` clauses for each expanded pattern alternative, placing guard-safe `:when` tests in `when` and user-call guards in body fallbacks.
func xarErlRenderMatchAlts(alts any, hasG any, guard any, body any, remClauses any, env any, stbl any, isAdt any, lvl any, acc any) (any, any) {
	if (alts == nil) {
		return acc, xarErlEnvUsed(env)
	} else {
		pat := alHead(alts)
		cpad := xarIndent(alWrap((lvl + 1)))
		pstr, env1, _ := xarErlRenderPat(pat, env, stbl, isAdt, map[any]any{})
		if (!alTruthy(hasG)) {
			bstr, u2 := xarErlRenderBody(body, env1, stbl, true, alWrap((lvl + 1)))
			return xarErlRenderMatchAlts(
				alTail(alts),
				hasG,
				guard,
				body,
				remClauses,
				xarErlEnvWithUsed(env, u2),
				stbl,
				isAdt,
				lvl,
				alCons(alCat(cpad, pstr, " -> ", bstr), acc),
			)
		} else if alTruthy(xarErlGuardSafeP(guard, env1)) {
			gstr, u2 := xarErlGuardExpr(guard, env1, stbl)
			bstr, u3 := xarErlRenderBody(body, xarErlEnvWithUsed(env1, u2), stbl, true, alWrap((lvl + 1)))
			return xarErlRenderMatchAlts(
				alTail(alts),
				hasG,
				guard,
				body,
				remClauses,
				xarErlEnvWithUsed(env, u3),
				stbl,
				isAdt,
				lvl,
				alCons(alCat(cpad, pstr, " when ", gstr, " -> ", bstr), acc),
			)
		} else {
			gstr, u2 := xarErlCond(guard, env1, stbl)
			env2 := xarErlEnvWithUsed(env1, u2)
			bstr, u3 := xarErlRenderBody(body, env2, stbl, true, alWrap((lvl + 2)))
			vnm, env3 := xarErlFreshTmp("AlVal", xarErlEnvWithUsed(env, u3))
			fstr, u4 := func() any { if (remClauses == nil) { return alValues("nil", xarErlEnvUsed(env3)) }; return xarErlRenderMatchOnVar(vnm, remClauses, env3, stbl, isAdt, alWrap((lvl + 2))) }()
			pbind := func() any { if alEqual(pstr, "_") { return vnm }; return alCat(pstr, " = ", vnm) }()
			bpad := xarIndent(alWrap((lvl + 2)))
			clS := alCat(cpad, pbind, " ->\n", bpad, "case ", gstr, " of\n", bpad, "    true -> ", bstr, ";\n", bpad, "    false -> ", fstr, "\n", bpad, "end")
			return xarErlRenderMatchAlts(
				alTail(alts),
				hasG,
				guard,
				body,
				remClauses,
				xarErlEnvWithUsed(env, u4),
				stbl,
				isAdt,
				lvl,
				alCons(clS, acc),
			)
		}
	}
}

// Walk `(match ...)` clauses expanding `(or ...)` patterns, stopping after an unguarded wildcard, and appending `_ -> nil` if non-exhaustive.
func xarErlRenderMatchClauses(clauses any, env any, stbl any, isAdt any, lvl any, hasWild any, acc any) (any, any) {
	if ((!pairp(clauses)) || alTruthy(hasWild)) {
		cpad := xarIndent(alWrap((lvl + 1)))
		finalAcc := func() any { if alTruthy(hasWild) { return acc }; return alCons(alCat(cpad, "_ -> nil"), acc) }()
		return reverse(finalAcc), xarErlEnvUsed(env)
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarErlRenderMatchClauses(rem, env, stbl, isAdt, lvl, hasWild, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			alts := xarErlExpandOrPat(pat)
			wildNow := alAnd((!alTruthy(hasG)), func() any { return xarErlPatIsWildP(pat, env, stbl, isAdt) })
			acc1, u1 := xarErlRenderMatchAlts(alts, hasG, guard, body, rem, env, stbl, isAdt, lvl, acc)
			return xarErlRenderMatchClauses(
				func() any { if alTruthy(wildNow) { return nil }; return rem }(),
				xarErlEnvWithUsed(env, u1),
				stbl,
				isAdt,
				lvl,
				wildNow,
				acc1,
			)
		}
	}
}

// Emit a fallback `case Var of ... end` over remaining match clauses when a non-guard-safe `:when` predicate evaluates false.
func xarErlRenderMatchOnVar(vnm any, clauses any, env any, stbl any, isAdt any, lvl any) (any, any) {
	pad := xarIndent(lvl)
	cls, u1 := xarErlRenderMatchClauses(clauses, env, stbl, isAdt, lvl, nil, nil)
	return alCat("case ", vnm, " of\n", stringJoin(cls, ";\n"), "\n", pad, "end"), u1
}

// Render `(match ...)` as a native Erlang `case` expression with ADT-aware pattern matching and `:when` guards.
func xarErlRenderMatch(scrut any, clauses any, env any, stbl any, lvl any) (any, any) {
	sstr, u1 := xarErlExpr(scrut, env, stbl, nil, 0)
	env1 := xarErlEnvWithUsed(env, u1)
	pad := xarIndent(lvl)
	if (clauses == nil) {
		return alCat("begin _ = ", sstr, ", nil end"), u1
	} else {
		isAdt := xarMatchAdtInP(clauses, env1, stbl)
		cls, u2 := xarErlRenderMatchClauses(clauses, env1, stbl, isAdt, lvl, nil, nil)
		return alCat("case ", sstr, " of\n", stringJoin(cls, ";\n"), "\n", pad, "end"), u2
	}
}

// recv-match -> native Erlang `receive ... after ... end`!
func xarErlFindWildClause(clauses any, env any, stbl any, isAdt any) any {
	if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if pairp(cl) {
			pat, hasG, _, rawBody := xarSplitMatchClause(cl)
			if ((!alTruthy(hasG)) && alTruthy(xarErlPatIsWildP(pat, env, stbl, isAdt))) {
				if (rawBody == nil) {
					return []any{nil}
				} else {
					return rawBody
				}
			} else {
				return xarErlFindWildClause(alTail(clauses), env, stbl, isAdt)
			}
		} else {
			return xarErlFindWildClause(alTail(clauses), env, stbl, isAdt)
		}
	}
}

// Emit Erlang `receive` clauses for expanded `recv-match` patterns, falling back to a body check when a `:when` guard calls user functions.
func xarErlRenderRecvAlts(alts any, hasG any, guard any, body any, wildBody any, env any, stbl any, isAdt any, lvl any, acc any) (any, any) {
	if (alts == nil) {
		return acc, xarErlEnvUsed(env)
	} else {
		pat := alHead(alts)
		cpad := xarIndent(alWrap((lvl + 1)))
		pstr, env1, _ := xarErlRenderPat(pat, env, stbl, isAdt, map[any]any{})
		if (!alTruthy(hasG)) {
			bstr, u2 := xarErlRenderBody(body, env1, stbl, true, alWrap((lvl + 1)))
			return xarErlRenderRecvAlts(
				alTail(alts),
				hasG,
				guard,
				body,
				wildBody,
				xarErlEnvWithUsed(env, u2),
				stbl,
				isAdt,
				lvl,
				alCons(alCat(cpad, pstr, " -> ", bstr), acc),
			)
		} else if alTruthy(xarErlGuardSafeP(guard, env1)) {
			gstr, u2 := xarErlGuardExpr(guard, env1, stbl)
			bstr, u3 := xarErlRenderBody(body, xarErlEnvWithUsed(env1, u2), stbl, true, alWrap((lvl + 1)))
			return xarErlRenderRecvAlts(
				alTail(alts),
				hasG,
				guard,
				body,
				wildBody,
				xarErlEnvWithUsed(env, u3),
				stbl,
				isAdt,
				lvl,
				alCons(alCat(cpad, pstr, " when ", gstr, " -> ", bstr), acc),
			)
		} else {
			gstr, u2 := xarErlCond(guard, env1, stbl)
			env2 := xarErlEnvWithUsed(env1, u2)
			bstr, u3 := xarErlRenderBody(body, env2, stbl, true, alWrap((lvl + 2)))
			fstr, u4 := func() any { if (!(wildBody == nil)) { return xarErlRenderBody(wildBody, xarErlEnvWithUsed(env, u3), stbl, true, alWrap((lvl + 2))) }; return alValues("error(invalid_message)", u3) }()
			bpad := xarIndent(alWrap((lvl + 2)))
			clS := alCat(cpad, pstr, " ->\n", bpad, "case ", gstr, " of\n", bpad, "    true -> ", bstr, ";\n", bpad, "    false -> ", fstr, "\n", bpad, "end")
			return xarErlRenderRecvAlts(
				alTail(alts),
				hasG,
				guard,
				body,
				wildBody,
				xarErlEnvWithUsed(env, u4),
				stbl,
				isAdt,
				lvl,
				alCons(clS, acc),
			)
		}
	}
}

// Walk `recv-match` pattern clauses, expanding `(or ...)` patterns and rendering each into Erlang `receive` arms.
func xarErlRenderRecvClauses(clauses any, wildBody any, env any, stbl any, isAdt any, lvl any, acc any) (any, any) {
	if (!pairp(clauses)) {
		return reverse(acc), xarErlEnvUsed(env)
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarErlRenderRecvClauses(rem, wildBody, env, stbl, isAdt, lvl, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			alts := xarErlExpandOrPat(pat)
			acc1, u1 := xarErlRenderRecvAlts(alts, hasG, guard, body, wildBody, env, stbl, isAdt, lvl, acc)
			return xarErlRenderRecvClauses(rem, wildBody, xarErlEnvWithUsed(env, u1), stbl, isAdt, lvl, acc1)
		}
	}
}

// Render `(recv-match ...)` as a native Erlang `receive ... [after Timeout -> ...] end` block.
func xarErlRenderRecvMatch(args any, env any, stbl any, lvl any) (any, any) {
	pcls, hasAfter, toE, abody := xarSplitRecvClauses(args, nil)
	if ((pcls == nil) && (!alTruthy(hasAfter))) {
		return "nil", xarErlEnvUsed(env)
	} else {
		isAdt := xarMatchAdtInP(pcls, env, stbl)
		wildBody := xarErlFindWildClause(pcls, env, stbl, isAdt)
		pad := xarIndent(lvl)
		cpad := xarIndent(alWrap((lvl + 1)))
		cls, u1 := xarErlRenderRecvClauses(pcls, wildBody, env, stbl, isAdt, lvl, nil)
		env1 := xarErlEnvWithUsed(env, u1)
		pstr := func() any { if (cls == nil) { return "" }; return alCat("\n", stringJoin(cls, ";\n")) }()
		if (!alTruthy(hasAfter)) {
			return alCat("receive", pstr, "\n", pad, "end"), u1
		} else {
			tstr, u2 := xarErlExpr(toE, env1, stbl, nil, 0)
			astr, u3 := xarErlRenderBody(abody, xarErlEnvWithUsed(env1, u2), stbl, true, alWrap((lvl + 1)))
			return alCat("receive", pstr, "\n", pad, "after ", tstr, " ->\n", cpad, astr, "\n", pad, "end"), u3
		}
	}
}

// Pair alternating key/value expressions into `K => V` entries for an Erlang `#{...}` map literal.
func xarErlMapPairs(vals XarStrlist, acc XarStrlist) XarStrlist {
	if (vals == nil) {
		return reverse(acc)
	} else {
		k := alHead(vals)
		v := alListHeadOr(alTail(vals), "nil")
		rem := func() any { if pairp(alTail(vals)) { return alTail(alTail(vals)) }; return nil }()
		return xarErlMapPairs(rem, alCons(alCat(k, " => ", v), acc))
	}
}

// Render `(spawn fn [args])` as an Erlang `spawn(fun() -> ... end)` expression, unboxing literal `(list ...)` arg lists directly.
func xarErlRenderSpawn(args any, env any, stbl any) any {
	n := xarProperListLen(args)
	if (n == 0) {
		return alValues("spawn(fun() -> nil end)", xarErlEnvUsed(env))
	} else if (n == 1) {
		fnE := alHead(args)
		if (symbolp(fnE) && (alGet(xarErlEnvRmap(env), alStr(fnE)) == nil)) {
			return alValues(alCat("spawn(fun() -> ", xarErlResolveCallTarget(alStr(fnE), env, stbl), "() end)"), xarErlEnvUsed(env))
		} else {
			fs, u1 := xarErlExpr(fnE, env, stbl, nil, 0)
			return alValues(alCat("spawn(fun() -> (", fs, ")() end)"), u1)
		}
	} else {
		fnE := alHead(args)
		alst := alHead(alTail(args))
		if (pairp(alst) &&
			symbolp(alHead(alst)) &&
			alEq(alHead(alst), alSym("list")) &&
			alTruthy(xarProperListP(alTail(alst)))) {
			avals, u1 := xarErlExprList(alTail(alst), env, stbl, nil)
			if (symbolp(fnE) && (alGet(xarErlEnvRmap(env), alStr(fnE)) == nil)) {
				return alValues(alCat("spawn(fun() -> ", xarErlResolveCallTarget(alStr(fnE), env, stbl), "(", stringJoin(avals, ", "), ") end)"), u1)
			} else {
				fs, u2 := xarErlExpr(fnE, xarErlEnvWithUsed(env, u1), stbl, nil, 0)
				return alValues(alCat("spawn(fun() -> (", fs, ")(", stringJoin(avals, ", "), ") end)"), u2)
			}
		} else {
			fs, u1 := xarErlExpr(fnE, env, stbl, nil, 0)
			as, u2 := xarErlExpr(alst, xarErlEnvWithUsed(env, u1), stbl, nil, 0)
			return alValues(alCat("spawn(fun() -> al_apply(", fs, ", ", as, ") end)"), u2)
		}
	}
}

// Render any Alien expression to Erlang syntax (atoms, vars, zero-field ADTs, `defvar` thunks, `fun f/n` refs, higher-order calls) threading used vars.
func xarErlExpr(expr any, env any, stbl any, inSeq any, lvl any) any {
	kw := xarErlEnvKw(env)
	u := xarErlEnvUsed(env)
	if alTruthy(xarT18MarkerP(expr)) {
		return alValues(xarT18Expr(expr, env, stbl, "erl"), u)
	} else if (expr == nil) {
		return alValues("nil", u)
	} else if (alEq(expr, true) && (alGet(xarErlEnvRmap(env), "t") == nil)) {
		return alValues("true", u)
	} else if numberp(expr) {
		return alValues(alStr(expr), u)
	} else if f64p(expr) {
		return alValues(xarErlF64Lit(expr), u)
	} else if stringp(expr) {
		return alValues(xarErlEscapeStr(expr), u)
	} else if symbolp(expr) {
		raw := alStr(expr)
		lhit := alGet(xarErlEnvRmap(env), raw)
		if (!(lhit == nil)) {
			return alValues(lhit, u)
		} else if alEqual(raw, "nil") {
			return alValues("nil", u)
		} else if alEqual(raw, "t") {
			return alValues("true", u)
		} else if alTruthy(xarAdtZeroFieldInP(expr, env, stbl)) {
			_, _, vmem, _ := xarResolveAdtVar(raw, env, stbl)
			return alValues(alCat("{", xarErlAdtTag(vmem, kw), "}"), u)
		} else if (!(xarErlLookupVarDef(raw, env) == nil)) {
			return alValues(alCat(xarErlLookupVarDef(raw, env), "()"), u)
		} else if (!(xarErlLookupFunEntry(raw, env, stbl) == nil)) {
			fe := xarErlLookupFunEntry(raw, env, stbl)
			return alValues(alCat("fun ", alHead(fe), "/", alStr(alTail(fe))), u)
		} else {
			return alValues(xarErlAtomLit(raw, kw), u)
		}
	} else if (!pairp(expr)) {
		return alValues(xarErlEscapeStr(formatSexp(expr)), u)
	} else if (!symbolp(alHead(expr))) {
		fs, u1 := xarErlExpr(alHead(expr), env, stbl, nil, 0)
		avals, u2 := xarErlExprList(alTail(expr), xarErlEnvWithUsed(env, u1), stbl, nil)
		return alValues(alCat("(", fs, ")(", stringJoin(avals, ", "), ")"), u2)
	} else {
		return xarErlCallExpr(expr, env, stbl, inSeq, lvl)
	}
}

// Render one `xar-cge-m-cond` dispatch row as `pre` + comma-joined Erlang arguments + `suf`, threading used vars.
// local
func xarErlMCall(pre any, suf any, args any, env any, stbl any) (any, any) {
	avals, u1 := xarErlExprList(args, env, stbl, nil)
	return alCat(pre, stringJoin(avals, ", "), suf), u1
}

// Render actor, higher-order and control calls while threading used variables.
// local
func xarErlRenderControlCall(hn string, args any, n int64, env any, stbl any, lvl int64, kw any, u any) any {
	return xarCgeMCond(
		hn,
		n,
		xarErlMCall(args, env, stbl),
		"self"(0, "self"),
		(alEqual(hn, "spawn"))(xarErlRenderSpawn(args, env, stbl)),
		(("erlang:monitor(process, ")(")"))(1, "monitor"),
		"erlang:demonitor"(1, "demonitor"),
		(alEqual(hn, "send") && (n == 2))(
			func() any {
				p, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				m, u2 := xarErlExpr(alHead(alTail(args)), xarErlEnvWithUsed(env, u1), stbl, nil, 0)
				return alValues(alCat("(", p, " ! ", m, ")"), u2)
			}(),
		),
		(alEqual(hn, "recv") && (n == 0))(
			func() any {
				mv, env1 := xarErlFreshTmp("AlMsg", env)
				return alValues(alCat("receive ", mv, " -> ", mv, " end"), xarErlEnvUsed(env1))
			}(),
		),
		(alEqual(hn, "recv-timeout") && (n == 1))(
			func() any {
				ms, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				mv, env1 := xarErlFreshTmp("AlMsg", xarErlEnvWithUsed(env, u1))
				return alValues(alCat("receive ", mv, " -> ", mv, " after ", ms, " -> nil end"), xarErlEnvUsed(env1))
			}(),
		),
		(alEqual(hn, "recv-match"))(xarErlRenderRecvMatch(args, env, stbl, lvl)),
		(alEqual(hn, "lambda"))(
			func() any {
				params := func() any { if pairp(args) { return alHead(args) }; return nil }()
				rest := func() any { if (pairp(args) && pairp(alTail(args))) { return alTail(args) }; return []any{nil} }()
				_, _, body := xarSplitDefunBody(rest)
				pnames, _, _, _, env1 := xarErlBindParamsEx(params, nil, env, stbl, nil, nil, nil, nil)
				bstr, u1 := xarErlRenderBody(body, env1, stbl, true, alWrap((lvl + 1)))
				return alValues(alCat("fun(", stringJoin(pnames, ", "), ") -> ", bstr, " end"), u1)
			}(),
		),
		(alEqual(hn, "funcall") && (n >= 1))(
			func() any {
				fs, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				avals0, u2 := xarErlExprList(alTail(args), xarErlEnvWithUsed(env, u1), stbl, nil)
				fcall := func() any { if (symbolp(alHead(args)) && (!(alGet(xarErlEnvRmap(env), alStr(alHead(args))) == nil))) { return fs }; return alCat("(", fs, ")") }()
				avals := xarErlPackRestArgs(avals0, xarLamvarCallK(alHead(args), stbl))
				return alValues(alCat(fcall, "(", stringJoin(avals, ", "), ")"), u2)
			}(),
		),
		"al_apply"(2, "apply"),
		(alEqual(hn, "values"))(
			func() any {
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				if (avals == nil) {
					return alValues("{values}", u1)
				} else if (alTail(avals) == nil) {
					return alValues(alHead(avals), u1)
				} else {
					return alValues(alCat("{values, ", stringJoin(avals, ", "), "}"), u1)
				}
			}(),
		),
		(alEqual(hn, "error"))(
			func() any {
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				if (avals == nil) {
					return alValues("error(alien_error)", u1)
				} else if (alTail(avals) == nil) {
					return alValues(alCat("error(", alHead(avals), ")"), u1)
				} else {
					return alValues(alCat("error({", stringJoin(avals, ", "), "})"), u1)
				}
			}(),
		),
		(alEqual(hn, "catch-return"))(
			func() any {
				cbody := func() any { if (args == nil) { return []any{nil} }; return args }()
				bstr, u1 := xarErlRenderBody(cbody, env, stbl, true, alWrap((lvl + 1)))
				rv, env1 := xarErlFreshTmp("AlRv", xarErlEnvWithUsed(env, u1))
				pad := xarIndent(lvl)
				cpad := xarIndent(alWrap((lvl + 1)))
				return alValues(alCat("try\n", cpad, bstr, "\n", pad, "catch\n", cpad, "throw:{al_return, ", rv, "} -> ", rv, "\n", pad, "end"), xarErlEnvUsed(env1))
			}(),
		),
		(alEqual(hn, "return-val"))(
			func() any {
				vstr, u1 := func() any { if (args == nil) { return alValues("nil", u) }; return xarErlExpr(alHead(args), env, stbl, nil, 0) }()
				return alValues(alCat("throw({al_return, ", vstr, "})"), u1)
			}(),
		),
		(alEqual(hn, "future") && (n >= 1))(
			func() any {
				bstr, u1 := xarErlRenderBody(args, env, stbl, true, alWrap((lvl + 1)))
				return alValues(alCat("al_future(fun() -> ", bstr, " end)"), u1)
			}(),
		),
		"al_force"(1, "force"),
		(alEqual(hn, "futurep") && (n == 1))(
			func() any {
				xs, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				if alTruthy(xarAtomExprP(alHead(args))) {
					return alValues(alCat("(is_tuple(", xs, ") andalso element(1, ", xs, ") =:= al_future)"), u1)
				} else {
					return alValues(alCat("al_futurep(", xs, ")"), u1)
				}
			}(),
		),
		"al_try"(1, "xa-try"),
		(alEqual(hn, "setq") && (n == 2) && symbolp(alHead(args)))(
			func() any {
				katom := xarErlAtomLit(alStr(alHead(args)), kw)
				vs, u1 := xarErlExpr(alHead(alTail(args)), env, stbl, nil, 0)
				tv, env1 := xarErlFreshTmp("AlSet", xarErlEnvWithUsed(env, u1))
				return alValues(alCat("begin ", tv, " = ", vs, ", _ = put(", katom, ", ", tv, "), ", tv, " end"), xarErlEnvUsed(env1))
			}(),
		),
		(alEqual(hn, "while") && (n >= 1))(
			func() any {
				cs, u1 := xarErlCond(alHead(args), env, stbl)
				bs, u2 := xarErlRenderBody(
				func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }(),
				xarErlEnvWithUsed(env, u1),
				stbl,
				true,
				alWrap((lvl + 1)),
			)
				return alValues(alCat("al_while(fun() -> ", cs, " end, fun() -> ", bs, " end)"), u2)
			}(),
		),
		t(xarErlRenderNumericCall(hn, args, n, env, stbl, lvl, kw, u)),
	)
}

// Render arithmetic and predicates before considering collections and user calls.
// local
func xarErlRenderNumericCall(hn string, args any, n int64, env any, stbl any, lvl int64, kw any, u any) any {
	return xarCgeMCond(
		hn,
		n,
		xarErlMCall(args, env, stbl),
		(alAnd(xarStrEq2(hn, "/", "fx/"), func() any { return (n >= 2) }))(
			func() any {
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				res := xarRenderHelperFold("al_div", alTail(avals), alHead(avals))
				return alValues(func() any { if alEqual(hn, "fx/") { return alCat("al_wrap(", res, ")") }; return res }(), u1)
			}(),
		),
		(alAnd(xarStrEq2(hn, "mod", "fxmod"), func() any { return (n >= 2) }))(
			func() any {
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				return alValues(xarRenderHelperFold("al_mod", alTail(avals), alHead(avals)), u1)
			}(),
		),
		(!(xarErlInfixOp(hn) == nil))(
			func() any {
				op := xarErlInfixOp(hn)
				wrap := xarFxWrapOpP(hn)
				if (n == 0) {
					if (alEqual(hn, "+") || alEqual(hn, "fx+") || alEqual(hn, "f64+")) {
						return alValues("0", u)
					} else if (alEqual(hn, "*") || alEqual(hn, "fx*") || alEqual(hn, "f64*")) {
						return alValues("1", u)
					} else {
						return alValues("0", u)
					}
				} else if (n == 1) {
					a0, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
					if (alEqual(hn, "-") || alEqual(hn, "fx-") || alEqual(hn, "f64-")) {
						r := alCat("(-", xarWrapRecv(a0), ")")
						return alValues(func() any { if alTruthy(wrap) { return alCat("al_wrap(", r, ")") }; return r }(), u1)
					} else {
						return alValues(a0, u1)
					}
				} else if (alTruthy(xarStrEq2(hn, "fxshl", "fxshr")) && (n == 2)) {
					a0, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
					a1Ast := alHead(alTail(args))
					a1, u2 := xarErlExpr(a1Ast, xarErlEnvWithUsed(env, u1), stbl, nil, 0)
					rhs := func() any { if (numberp(a1Ast) && (a1Ast >= 0) && (a1Ast <= 63)) { return a1 }; return alCat("(", a1, " band 63)") }()
					r := alCat("(", a0, " ", op, " ", rhs, ")")
					return alValues(func() any { if alTruthy(wrap) { return alCat("al_wrap(", r, ")") }; return r }(), u2)
				} else {
					avals, u1 := xarErlExprList(args, env, stbl, nil)
					r := xarErlFoldBin(op, alTail(avals), alHead(avals))
					return alValues(func() any { if alTruthy(wrap) { return alCat("al_wrap(", r, ")") }; return r }(), u1)
				}
			}(),
		),
		(!(xarErlCmpOp(hn) == nil))(
			func() any {
				op := xarErlCmpOp(hn)
				if (n < 2) {
					return alValues("true", u)
				} else {
					avals, u1 := xarErlExprList(args, env, stbl, nil)
					return alValues(xarErlFoldCmp(op, avals, nil), u1)
				}
			}(),
		),
		(alEqual(hn, "null") && (n == 1))(
			func() any {
				a0, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				if alTruthy(xarAtomExprP(alHead(args))) {
					return alValues(alCat("(", a0, " =:= nil orelse ", a0, " =:= [])"), u1)
				} else {
					return alValues(alCat("al_null(", a0, ")"), u1)
				}
			}(),
		),
		(alEqual(hn, "pairp") && (n == 1))(
			func() any {
				a0, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				if alTruthy(xarAtomExprP(alHead(args))) {
					return alValues(alCat("(is_list(", a0, ") andalso ", a0, " =/= [])"), u1)
				} else {
					return alValues(alCat("al_pairp(", a0, ")"), u1)
				}
			}(),
		),
		"is_number"(1, "numberp"),
		"is_float"(1, "f64p"),
		"is_atom"(1, "symbolp"),
		"is_list"(1, "stringp"),
		"is_map"(1, "mapp"),
		"is_pid"(1, "pidp"),
		"al_vecp"(1, "pvecp"),
		((alEqual(hn, "vecp") ||
				alEqual(hn, "i64-vecp") ||
				alEqual(hn, "f64-vecp") ||
				alEqual(hn, "f32-vecp") ||
				alEqual(hn, "i32-vecp") ||
				alEqual(hn, "u8-vecp")) &&
			(n == 1))(
			func() any {
				a0, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				if alTruthy(xarAtomExprP(alHead(args))) {
					return alValues(alCat("(is_tuple(", a0, ") andalso element(1, ", a0, ") =:= al_vec)"), u1)
				} else {
					return alValues(alCat("al_vecp(", a0, ")"), u1)
				}
			}(),
		),
		t(xarErlRenderCollectionCall(hn, args, n, env, stbl, lvl, kw, u)),
	)
}

// Render collections, conversions, ADT constructors and the final scoped call fallback.
// local
func xarErlRenderCollectionCall(hn string, args any, n int64, env any, stbl any, lvl int64, kw any, u any) any {
	return xarCgeMCond(
		hn,
		n,
		xarErlMCall(args, env, stbl),
		(alEqual(hn, "cons") && (n == 2))(
			func() any {
				cnt, hs, tail := xarPeelConsChain(alCons(alSym("cons"), args), env, nil, 0)
				if (cnt >= 16) {
					hstrs, u1 := xarErlExprList(hs, env, stbl, nil)
					if ((tail == nil) ||
						(pairp(tail) &&
							symbolp(alHead(tail)) &&
							alEq(alHead(tail), alSym("quote")) &&
							(alHead(alTail(tail)) == nil))) {
						return alValues(alCat("[", stringJoin(hstrs, ", "), "]"), u1)
					} else {
						tl, u2 := xarErlExpr(tail, xarErlEnvWithUsed(env, u1), stbl, nil, 0)
						return alValues(xarWrapConsChain("al_cons(", ", ", ")", hstrs, tl), u2)
					}
				} else {
					h, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
					tlAst := alHead(alTail(args))
					if ((tlAst == nil) ||
						(pairp(tlAst) &&
							symbolp(alHead(tlAst)) &&
							alEq(alHead(tlAst), alSym("quote")) &&
							(alHead(alTail(tlAst)) == nil))) {
						return alValues(alCat("[", h, "]"), u1)
					} else if (pairp(tlAst) &&
						symbolp(alHead(tlAst)) &&
						alTruthy(xarStrEq2(alStr(alHead(tlAst)), "list", "cons"))) {
						tl, u2 := xarErlExpr(tlAst, xarErlEnvWithUsed(env, u1), stbl, nil, 0)
						return alValues(alCat("[", h, " | ", tl, "]"), u2)
					} else {
						tl, u2 := xarErlExpr(tlAst, xarErlEnvWithUsed(env, u1), stbl, nil, 0)
						return alValues(alCat("al_cons(", h, ", ", tl, ")"), u2)
					}
				}
			}(),
		),
		"al_car"(1, "car"),
		"al_cdr"(1, "cdr"),
		"al_car(al_cdr("("))")(1, "cadr"),
		"al_cdr(al_cdr("("))")(1, "cddr"),
		(alEqual(hn, "list"))(
			func() any {
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				return alValues(xarErlFmtDelim("[", "]", avals, lvl, 100), u1)
			}(),
		),
		(alEqual(hn, "vec"))(
			func() any {
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				return alValues(xarErlFmtDelim("al_vec([", "])", avals, lvl, 100), u1)
			}(),
		),
		"al_nth"(2, "nth"),
		"lists:reverse"(1, "reverse"),
		(alEqual(hn, "append") && (n == 2))(
			func() any {
				a, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				b, u2 := xarErlExpr(alHead(alTail(args)), xarErlEnvWithUsed(env, u1), stbl, nil, 0)
				return alValues(alCat("(", a, " ++ ", b, ")"), u2)
			}(),
		),
		(alEqual(hn, "make-map") && (n == 0))(alValues("#{}", u)),
		(alEqual(hn, "map"))(
			func() any {
				if (args == nil) {
					return alValues("#{}", u)
				} else {
					avals, u1 := xarErlExprList(args, env, stbl, nil)
					return alValues(alCat("#{", stringJoin(xarErlMapPairs(avals, nil), ", "), "}"), u1)
				}
			}(),
		),
		(alAnd(xarStrEq2(hn, "map-get", "get"), func() any { return (n == 2) }))(
			func() any {
				m, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				k, u2 := xarErlExpr(alHead(alTail(args)), xarErlEnvWithUsed(env, u1), stbl, nil, 0)
				return alValues(alCat("maps:get(", k, ", ", m, ", nil)"), u2)
			}(),
		),
		"al_map_get_or"(3, "map-get-or", "get-or"),
		"al_map_fold"(3, "map-fold"),
		"al_vec_get_or"(3, "vec-get-or", "pvec-get-or"),
		"al_list_head_or"(2, "list-head-or"),
		"al_try_parse_lisp"(1, "try-parse-lisp"),
		(alAnd(xarStrEq2(hn, "map-has", "has"), func() any { return (n == 2) }))(
			func() any {
				m, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				k, u2 := xarErlExpr(alHead(alTail(args)), xarErlEnvWithUsed(env, u1), stbl, nil, 0)
				return alValues(alCat("maps:is_key(", k, ", ", m, ")"), u2)
			}(),
		),
		(alEqual(hn, "map-put") && (n == 3))(
			func() any {
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				return alValues(alCat("maps:put(", alHead(alTail(avals)), ", ", alHead(alTail(alTail(avals))), ", ", alHead(avals), ")"), u1)
			}(),
		),
		"al_put"(3, "put"),
		(alAnd(xarStrEq2(hn, "map-del", "del"), func() any { return (n == 2) }))(
			func() any {
				m, u1 := xarErlExpr(alHead(args), env, stbl, nil, 0)
				k, u2 := xarErlExpr(alHead(alTail(args)), xarErlEnvWithUsed(env, u1), stbl, nil, 0)
				return alValues(alCat("maps:remove(", k, ", ", m, ")"), u2)
			}(),
		),
		"maps:keys"(1, "map-keys"),
		(xarStrEq2(hn, "string-append", "cat"))(
			func() any {
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				if (avals == nil) {
					return alValues("\"\"", u1)
				} else if (alTail(avals) == nil) {
					return alValues(alHead(avals), u1)
				} else {
					return alValues(alCat("(", stringJoin(avals, " ++ "), ")"), u1)
				}
			}(),
		),
		"al_str"(1, "str", "number-to-string", "symbol-to-string"),
		"al_int"(1, "int", "string-to-number"),
		(alEqual(hn, "f64") && (n == 1))(
			func() any {
				a0Ast := alHead(args)
				if (numberp(a0Ast) && (a0Ast >= -9223372036854775808) && (a0Ast <= 9223372036854775807)) {
					return alValues(alCat(alStr(a0Ast), ".0"), u)
				} else {
					a0, u1 := xarErlExpr(a0Ast, env, stbl, nil, 0)
					return alValues(alCat("al_f64(", a0, ")"), u1)
				}
			}(),
		),
		"trunc"(1, "f64->int"),
		"math:floor"(1, "f64-floor"),
		"math:ceil"(1, "f64-ceil"),
		"al_f64_trunc"(1, "f64-trunc"),
		"al_str"(1, "f64->str"),
		"al_sym"(1, "string-to-symbol", "sym"),
		"string:lowercase"(1, "string-downcase"),
		"al_len"(
			1,
			"string-length",
			"vec-len",
			"pvec-len",
			"map-len",
			"length",
			"slice-len",
			"i64-vec-len",
			"f64-vec-len",
			"f32-vec-len",
			"i32-vec-len",
			"u8-vec-len",
			"len",
		),
		"al_at"(
			2,
			"at",
			"vec-ref",
			"pvec-ref",
			"char-code-at",
			"byte",
			"i64-vec-ref",
			"f64-vec-ref",
			"f32-vec-ref",
			"i32-vec-ref",
			"u8-vec-ref",
		),
		"al_sub"(3, "sub", "slice", "substring"),
		"al_vec"(
			1,
			"i64-vec-from-list",
			"f64-vec-from-list",
			"f32-vec-from-list",
			"i32-vec-from-list",
			"u8-vec-from-list",
		),
		"al_vec(lists:duplicate("("))")(
			2,
			"vec-make",
			"i64-vec-make",
			"f64-vec-make",
			"f32-vec-make",
			"i32-vec-make",
			"u8-vec-make",
		),
		"al_vec_sum"(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
		(xarT21aErlCallP(hn, env, stbl))(xarT21aErlCall(hn, args, env, stbl)),
		(xarAdtCtorHeadP(hn, env, stbl))(
			func() any {
				_, _, vmem, _ := xarResolveAdtVar(hn, env, stbl)
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				tag := xarErlAdtTag(vmem, kw)
				if (avals == nil) {
					return alValues(alCat("{", tag, "}"), u1)
				} else {
					return alValues(alCat("{", tag, ", ", stringJoin(avals, ", "), "}"), u1)
				}
			}(),
		),
		t(
			func() any {
				target := xarErlResolveCallTarget(hn, env, stbl)
				vk := xarErlLookupVarMacro(hn, env, stbl)
				avals, u1 := xarErlExprList(args, env, stbl, nil)
				fvals := func() any { if (vk == nil) { return avals }; return xarErlPackVarArgs(avals, vk, nil) }()
				return alValues(xarErlFmtDelim(alCat(target, "("), ")", fvals, lvl, 100), u1)
			}(),
		),
	)
}

// Resolve Erlang local call shadowing and syntactic forms before runtime calls.
func xarErlCallExpr(expr any, env any, stbl any, inSeq any, lvl any) any {
	hd := alHead(expr)
	args := alTail(expr)
	hn := alStr(hd)
	n := xarProperListLen(args)
	kw := xarErlEnvKw(env)
	u := xarErlEnvUsed(env)
	lhit := alGet(xarErlEnvRmap(env), hn)
	return xarCgeMCond(
		hn,
		n,
		xarErlMCall(args, env, stbl),
		(alEqual(hn, "__xar_t15_call"))(xarT15ErlRenderCall(args, env, stbl, lvl)),
		(alEqual(hn, "__xar_t15_generic"))(xarT15ErlRenderGeneric(args, env, stbl, lvl)),
		(alEqual(hn, "__xar_t18b_dyn_pack"))(xarT18bErlDynPack(args, env, stbl)),
		(alEqual(hn, "__xar_t18b_dyn_call"))(xarT18bErlDynCall(args, env, stbl)),
		(alEqual(hn, "__xar_t21_vecop"))(xarT21RenderErl(args, env, stbl)),
		((!alTruthy(xarSpecialHeadP(hn))) && (!(lhit == nil)))(
			func() any {
				avals0, u1 := xarErlExprList(args, env, stbl, nil)
				avals := xarErlPackRestArgs(avals0, xarLamvarCallK(hd, stbl))
				return alValues(alCat(lhit, "(", stringJoin(avals, ", "), ")"), u1)
			}(),
		),
		(alEqual(hn, "quote"))(alValues(func() any { if pairp(args) { return xarIndentCont(xarErlRenderQuote(alHead(args), kw), xarIndent(lvl)) }; return "nil" }(), u)),
		(alEqual(hn, "quasiquote"))(func() any { if pairp(args) { return xarErlRenderQq(alHead(args), env, stbl) }; return alValues("nil", u) }()),
		(alEqual(hn, "__xa_vec_lit"))(
			func() any {
				cnt, inner := xarPeelSingletonVec(expr, 0)
				if (cnt >= 2) {
					is, u1 := xarErlExpr(inner, env, stbl, nil, 0)
					return alValues(xarRepeatWrap("al_vec([", "])", cnt, is), u1)
				} else {
					avals, u1 := xarErlExprList(args, env, stbl, nil)
					return alValues(xarErlFmtDelim("al_vec([", "])", avals, lvl, 100), u1)
				}
			}(),
		),
		(alEqual(hn, "->>"))(xarErlExpr(xarDesugarThread(args, env), env, stbl, inSeq, lvl)),
		(alEqual(hn, "if"))(
			func() any {
				if (n < 2) {
					return alValues("nil", u)
				} else {
					return xarErlRenderIf(
						alHead(args),
						alHead(alTail(args)),
						func() any { if (n >= 3) { return alHead(alTail(alTail(args))) }; return nil }(),
						env,
						stbl,
						lvl,
					)
				}
			}(),
		),
		(alEqual(hn, "cond"))(xarErlRenderCondLoop(args, env, stbl, lvl)),
		(xarStrEq2(hn, "and", "or"))(xarErlRenderAndor(hn, args, env, stbl, lvl)),
		(alEqual(hn, "not") && (n == 1))(
			func() any {
				s, u1 := xarErlCond(alHead(args), env, stbl)
				return alValues(alCat("(not ", s, ")"), u1)
			}(),
		),
		(xarStrEq2(hn, "let", "par-let"))(
			func() any {
				if (!pairp(args)) {
					return alValues("nil", u)
				} else {
					return xarErlRenderLet(
						alHead(args),
						func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }(),
						alEqual(hn, "par-let"),
						env,
						stbl,
						inSeq,
						lvl,
					)
				}
			}(),
		),
		(alEqual(hn, "let*"))(
			func() any {
				if (!pairp(args)) {
					return alValues("nil", u)
				} else {
					return xarErlRenderLetstar(
						alHead(args),
						func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }(),
						env,
						stbl,
						inSeq,
						lvl,
					)
				}
			}(),
		),
		(xarStrEq2(hn, "bind", "mv-let"))(
			func() any {
				if (n < 2) {
					return alValues("nil", u)
				} else {
					return xarErlRenderMvlet(
						alHead(args),
						alHead(alTail(args)),
						func() any { if (alTail(alTail(args)) == nil) { return []any{nil} }; return alTail(alTail(args)) }(),
						env,
						stbl,
						inSeq,
						lvl,
					)
				}
			}(),
		),
		(alEqual(hn, "progn"))(xarErlRenderBody(args, env, stbl, inSeq, lvl)),
		(alEqual(hn, "with-arena"))(
			func() any {
				ilvl := func() any { if alTruthy(inSeq) { return lvl }; return alWrap((lvl + 1)) }()
				bstr, u1 := xarErlRenderBody(args, env, stbl, true, ilvl)
				if alTruthy(inSeq) {
					return alValues(alCat("% with-arena\n", xarIndent(ilvl), bstr), u1)
				} else {
					return alValues(alCat("begin\n", xarIndent(ilvl), "% with-arena\n", xarIndent(ilvl), bstr, "\n", xarIndent(lvl), "end"), u1)
				}
			}(),
		),
		(alEqual(hn, "case"))(func() any { if (!pairp(args)) { return alValues("nil", u) }; return xarErlRenderCase(alHead(args), alTail(args), env, stbl, lvl) }()),
		(alEqual(hn, "match"))(func() any { if (!pairp(args)) { return alValues("nil", u) }; return xarErlRenderMatch(alHead(args), alTail(args), env, stbl, lvl) }()),
		t(xarErlRenderControlCall(hn, args, n, env, stbl, lvl, kw, u)),
	)
}

// Render `requires` or `ensures` contract predicates as indented `al_assert(..., kind)` Erlang expressions.
func xarErlRenderAsserts(exprs any, kind any, env any, stbl any, acc any) (any, any) {
	if (exprs == nil) {
		return reverse(acc), xarErlEnvUsed(env)
	} else {
		cs, u1 := xarErlCond(alHead(exprs), env, stbl)
		return xarErlRenderAsserts(
			alTail(exprs),
			kind,
			xarErlEnvWithUsed(env, u1),
			stbl,
			alCons(alCat("    al_assert(", cs, ", \"", kind, "\")"), acc),
		)
	}
}

