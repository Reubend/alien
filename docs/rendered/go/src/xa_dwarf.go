// [Alien pure view (go) | 191 fns, 0 structs | 7 effectful]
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

// One-byte string.
func xaDwU8(v any) any {
	return bytesByte((v & 255))
}

// Little-endian 16-bit string.
func xaDwU16(v any) any {
	return alSub(bytesU32((v & 65535)), 0, 2)
}

// Little-endian 32-bit string.
func xaDwU32(v any) any {
	return bytesU32((v & 4294967295))
}

// Little-endian 64-bit string of a non-negative fixnum.
func xaDwU64(v any) any {
	return bytesU64(v)
}

// NUL-terminated copy of a string.
func xaDwCstr(s any) any {
	return alCat(s, bytesByte(0))
}

// ULEB128 encoding of a non-negative integer.
func xaDwUleb(v any) any {
	return xaDwcBytes(xaDwcUleb(v, nil))
}

// Push the SLEB128 encoding of an integer onto a reversed byte list.
func xaDwSlebRev(v any, acc any) any {
	lo := (v & 127)
	hi := alShr(v, 7)
	done := (((hi == 0) && ((lo & 64) == 0)) || ((hi == -1) && (!((lo & 64) == 0))))
	if alTruthy(done) {
		return alCons(lo, acc)
	} else {
		return xaDwSlebRev(hi, alCons((lo | 128), acc))
	}
}

// SLEB128 encoding of an integer.
func xaDwSleb(v any) any {
	return xaDwcBytes(xaDwSlebRev(v, nil))
}

// Concatenate a list of strings (the empty string for an empty list).
func xaDwJoin(xs any) any {
	if (xs == nil) {
		return ""
	} else {
		return bytesConcat(xs)
	}
}

// Zero bytes that pad `n` up to a multiple of `a`.
func xaDwPad(n any, a any) any {
	r := alMod(n, a)
	if (r == 0) {
		return ""
	} else {
		return xaDwZeros(alWrap((a - r)))
	}
}

// String of `n` zero bytes.
func xaDwZeros(n any) any {
	if (n <= 0) {
		return ""
	} else {
		return xaDwZerosLoop(n, bytesU64(0))
	}
}

// Grow a zero string geometrically until it covers `n` bytes.
func xaDwZerosLoop(n any, z any) any {
	if (alLen(z) >= n) {
		return alSub(z, 0, n)
	} else {
		return xaDwZerosLoop(n, alCat(z, z))
	}
}

// True when `s` starts with `p`.
func xaDwPrefixP(s any, p any) any {
	return alAnd((alLen(s) >= alLen(p)), func() any { return stringEqAt(s, 0, p) })
}

// Parse the decimal digits of `s` from `i` to the end (nil when any byte is not a digit or there are none).
func xaDwDigits(s any, i any) any {
	n := alLen(s)
	if (i >= n) {
		return nil
	} else {
		return xaDwDigitsLoop(s, i, n, 0)
	}
}

// Accumulate decimal digits of `s[i..n)` into `acc`.
func xaDwDigitsLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		d := alWrap((alAt(s, i) - 48))
		if ((d >= 0) && (d <= 9)) {
			return xaDwDigitsLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
		} else {
			return nil
		}
	}
}

// Skip whitespace and `;` comments from `i`.
func xaDwSkipWs(s any, i any, n any) any {
	j := xaStdSkipWs(s, i, n)
	if ((j < n) && (alAt(s, j) == 59)) {
		return xaDwSkipWs(s, xaStdSkipComment(s, alWrap((j + 1)), n), n)
	} else {
		return j
	}
}

// Index just past the terminator `term` of a string or bar symbol whose body starts at `i` (escapes skip a byte).
func xaDwSkipDelim(s any, i any, n any, term any) any {
	if (i >= n) {
		return n
	} else if (alAt(s, i) == 92) {
		return xaDwSkipDelim(s, alWrap((i + 2)), n, term)
	} else if (alAt(s, i) == term) {
		return alWrap((i + 1))
	} else {
		return xaDwSkipDelim(s, alWrap((i + 1)), n, term)
	}
}

// Index just past the complete datum that starts at or after `i` (`depth` open lists so far); n at end of text.
func xaDwSkipDatum(s any, i any, n any, depth any) any {
	j := xaDwSkipWs(s, i, n)
	if (j >= n) {
		return n
	} else {
		c := alAt(s, j)
		if (c == 40) {
			return xaDwSkipDatum(s, alWrap((j + 1)), n, alWrap((depth + 1)))
		} else if ((c == 35) && (alWrap((j + 1)) < n) && (alAt(s, alWrap((j + 1))) == 40)) {
			return xaDwSkipDatum(s, alWrap((j + 2)), n, alWrap((depth + 1)))
		} else if (c == 41) {
			if (depth <= 1) {
				return alWrap((j + 1))
			} else {
				return xaDwSkipDatum(s, alWrap((j + 1)), n, alWrap((depth - 1)))
			}
		} else if ((c == 39) || (c == 96)) {
			return xaDwSkipDatum(s, alWrap((j + 1)), n, depth)
		} else if (c == 44) {
			return xaDwSkipDatum(
				s,
				func() any { if ((alWrap((j + 1)) < n) && (alAt(s, alWrap((j + 1))) == 64)) { return alWrap((j + 2)) }; return alWrap((j + 1)) }(),
				n,
				depth,
			)
		} else if ((c == 34) || (c == 124)) {
			e := xaDwSkipDelim(s, alWrap((j + 1)), n, c)
			if (depth == 0) {
				return e
			} else {
				return xaDwSkipDatum(s, e, n, depth)
			}
		} else {
			e := xaStdScanAtom(s, alWrap((j + 1)), n)
			if (depth == 0) {
				return e
			} else {
				return xaDwSkipDatum(s, e, n, depth)
			}
		}
	}
}

// Decode the escapes of a bar-symbol body as the reader does (`xa-std-unesc`: `\n`, `\t`, `\r`, else the byte itself).
func xaDwUnbar(s any, i any, n any, acc any) any {
	if (i >= n) {
		return xaDwJoin(reverse(acc))
	} else if ((alAt(s, i) == 92) && (alWrap((i + 1)) < n)) {
		return xaDwUnbar(
			s,
			alWrap((i + 2)),
			n,
			alCons(xaStdUnesc(alSub(s, alWrap((i + 1)), alWrap((i + 2)))), acc),
		)
	} else {
		return xaDwUnbar(s, alWrap((i + 1)), n, alCons(alSub(s, i, alWrap((i + 1))), acc))
	}
}

// The symbol token at or after `i` as `(downcased-text . end)`, or nil when the next datum is not a symbol.
func xaDwReadSym(s any, i any, n any) any {
	j := xaDwSkipWs(s, i, n)
	if (j >= n) {
		return nil
	} else if (alAt(s, j) == 124) {
		e := xaDwSkipDelim(s, alWrap((j + 1)), n, 124)
		return alCons(stringDowncase(xaDwUnbar(s, alWrap((j + 1)), alWrap((e - 1)), nil)), e)
	} else if alTruthy(xaStdIsDelim(alAt(s, j))) {
		return nil
	} else {
		e := xaStdScanAtom(s, alWrap((j + 1)), n)
		return alCons(stringDowncase(alSub(s, j, e)), e)
	}
}

// The name of a definition whose header follows `i`: a plain symbol, or the first symbol of a generic header list.
func xaDwReadDefName(s any, i any, n any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j < n) && (alAt(s, j) == 40)) {
		r := xaDwReadSym(s, alWrap((j + 1)), n)
		if (r == nil) {
			return nil
		} else {
			return alHead(r)
		}
	} else {
		r := xaDwReadSym(s, j, n)
		if (r == nil) {
			return nil
		} else {
			return alHead(r)
		}
	}
}

// True for a head that defines one compiled function named by the form's second element.
func xaDwDefHeadP(hd any) any {
	return (alEqual(hd, "def") ||
		alEqual(hd, "def-") ||
		alEqual(hd, "defun") ||
		alEqual(hd, "defun-local"))
}

// True for a head that declares rather than runs code (it does not start the top-level init code).
func xaDwDeclHeadP(hd any) any {
	return alOr(
		xaDwDefHeadP(hd),
		func() any {
			return (alEqual(hd, "defmacro") ||
				alEqual(hd, "struct") ||
				alEqual(hd, "defstruct") ||
				alEqual(hd, "data") ||
				alEqual(hd, "type") ||
				alEqual(hd, "module") ||
				alEqual(hd, "import") ||
				alEqual(hd, "export") ||
				alEqual(hd, "trait") ||
				alEqual(hd, "impl") ||
				alEqual(hd, "newtype") ||
				alEqual(hd, "declare") ||
				alEqual(hd, "extern") ||
				alEqual(hd, "ffi-extern"))
		},
	)
}

// Generated function names of a struct with fields `fields`: constructor, predicate, accessors and updaters.
func xaDwStructNames(nm any, fields any, acc any) any {
	if (fields == nil) {
		return alCons(alCat("make-", nm), alCons(alCat(nm, "-p"), acc))
	} else {
		f := alHead(fields)
		return xaDwStructNames(
			nm,
			alTail(fields),
			alCons(alCat(nm, alCat("-with-", f)), alCons(alCat(nm, alCat("-", f)), acc)),
		)
	}
}

// Field names of the struct field specs from `i` up to the form's closing parenthesis.
func xaDwStructFields(s any, i any, n any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return reverse(acc)
	} else if (alAt(s, j) == 40) {
		r := xaDwReadSym(s, alWrap((j + 1)), n)
		return xaDwStructFields(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			func() any { if (r == nil) { return acc }; return alCons(alHead(r), acc) }(),
		)
	} else {
		r := xaDwReadSym(s, j, n)
		return xaDwStructFields(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			func() any { if (r == nil) { return acc }; return alCons(alHead(r), acc) }(),
		)
	}
}

// Record `(name . off)` for every name in `names`, each qualified by `pfx`.
func xaDwAddNames(names any, pfx any, off any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaDwAddNames(alTail(names), pfx, off, alCons(alCons(alCat(pfx, alHead(names)), off), acc))
	}
}

// Entries of one list form starting at `j` whose head symbol `hd` ends at `he`: a definition's name, a struct's
// generated names, or nothing.
func xaDwFormEntries(s any, n any, j any, hd any, he any, pfx any, acc any) any {
	if alTruthy(xaDwDefHeadP(hd)) {
		nm := xaDwReadDefName(s, he, n)
		if (nm == nil) {
			return acc
		} else {
			return alCons(alCons(alCat(pfx, nm), j), acc)
		}
	} else if (alEqual(hd, "struct") || alEqual(hd, "defstruct")) {
		k := xaDwSkipWs(s, he, n)
		nm := xaDwReadDefName(s, he, n)
		after := xaDwSkipDatum(s, k, n, 0)
		if (nm == nil) {
			return acc
		} else {
			return xaDwAddNames(xaDwStructNames(nm, xaDwStructFields(s, after, n, nil), nil), pfx, j, acc)
		}
	} else if alEqual(hd, "data") {
		k := xaDwSkipWs(s, he, n)
		nm := xaDwReadDefName(s, he, n)
		if (nm == nil) {
			return acc
		} else {
			return xaDwAddNames(
				alCons(alCat(nm, "-p"), xaDwDataNames(s, xaDwSkipDatum(s, k, n, 0), n, nil)),
				pfx,
				j,
				acc,
			)
		}
	} else if alEqual(hd, "impl") {
		return xaDwImplEntries(s, n, he, acc)
	} else {
		return acc
	}
}

// Generated function names of the variants of a `data` form from `i` to its closing parenthesis: each variant's
// constructor and `-p` predicate, and a `<variant>-<field>` accessor per field.
func xaDwDataNames(s any, i any, n any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return acc
	} else if (alAt(s, j) == 40) {
		r := xaDwReadSym(s, alWrap((j + 1)), n)
		return xaDwDataNames(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			func() any {
				if (r == nil) {
					return acc
				} else {
					return xaDwVariantNames(
						alHead(r),
						xaDwStructFields(s, alTail(r), n, nil),
						alCons(alHead(r), alCons(alCat(alHead(r), "-p"), acc)),
					)
				}
			}(),
		)
	} else {
		r := xaDwReadSym(s, j, n)
		return xaDwDataNames(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			func() any { if (r == nil) { return acc }; return alCons(alHead(r), alCons(alCat(alHead(r), "-p"), acc)) }(),
		)
	}
}

// Accessor names `<variant>-<field>` of a variant's fields.
func xaDwVariantNames(v any, fields any, acc any) any {
	if (fields == nil) {
		return acc
	} else {
		return xaDwVariantNames(v, alTail(fields), alCons(alCat(v, alCat("-", alHead(fields))), acc))
	}
}

// Entries of an `(impl (Trait type) (def method ...) ...)` form whose header follows `he`: each method's
// `__xat_impl_<trait>_<type>_<method>` helper (named by the compiler's own `xa-tr-impl-name`) at its `def`. A
// structured target type, or any other shape, adds nothing (the unnamed-function fallback lines those helpers).
func xaDwImplEntries(s any, n any, he any, acc any) any {
	k := xaDwSkipWs(s, he, n)
	if (!((k < n) && (alAt(s, k) == 40))) {
		return acc
	} else {
		tr := xaDwReadSym(s, alWrap((k + 1)), n)
		ty := func() any { if (tr == nil) { return nil }; return xaDwReadSym(s, alTail(tr), n) }()
		if ((tr == nil) || (ty == nil)) {
			return acc
		} else {
			return xaDwImplMethods(s, xaDwSkipDatum(s, k, n, 0), n, alHead(tr), alHead(ty), acc)
		}
	}
}

// Method entries of an impl body from `i` to its closing parenthesis.
func xaDwImplMethods(s any, i any, n any, tr any, ty any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return acc
	} else if (alAt(s, j) == 40) {
		h := xaDwReadSym(s, alWrap((j + 1)), n)
		nm := func() any { if (alTruthy(h) && alTruthy(xaDwDefHeadP(alHead(h)))) { return xaDwReadDefName(s, alTail(h), n) }; return nil }()
		return xaDwImplMethods(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			tr,
			ty,
			func() any { if (nm == nil) { return acc }; return alCons(alCons(xaTrImplName(tr, ty, nm), j), acc) }(),
		)
	} else {
		return xaDwImplMethods(s, xaDwSkipDatum(s, j, n, 0), n, tr, ty, acc)
	}
}

// Scan the body forms of `(module m ...)` from `i` to its closing parenthesis, qualifying names with `pfx`.
func xaDwScanModule(s any, i any, n any, pfx any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return acc
	} else if (alAt(s, j) == 40) {
		h := xaDwReadSym(s, alWrap((j + 1)), n)
		return xaDwScanModule(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			pfx,
			func() any { if (h == nil) { return acc }; return xaDwFormEntries(s, n, j, alHead(h), alTail(h), pfx, acc) }(),
		)
	} else {
		return xaDwScanModule(s, xaDwSkipDatum(s, j, n, 0), n, pfx, acc)
	}
}

// Scan the top-level data from `i`: returns `#(entries first-init-offset forms)`, entries being reversed
// `(name . offset)` pairs, first-init-offset the first top-level datum that is not a declaration (or -1), and
// forms every top-level datum as reversed `(offset . declaration-p)` pairs.
func xaDwScanTop(s any, i any, n any, acc any, init any, forms any) any {
	j := xaDwSkipWs(s, i, n)
	if (j >= n) {
		return []any{acc, init, forms}
	} else {
		e := xaDwSkipDatum(s, j, n, 0)
		h := func() any { if (alAt(s, j) == 40) { return xaDwReadSym(s, alWrap((j + 1)), n) }; return nil }()
		hd := func() any { if (h == nil) { return "" }; return alHead(h) }()
		decl := xaDwDeclHeadP(hd)
		init2 := func() any { if ((init < 0) && (!alTruthy(decl))) { return j }; return init }()
		forms2 := alCons(alCons(j, decl), forms)
		if alEqual(hd, "module") {
			m := xaDwReadSym(s, alTail(h), n)
			return xaDwScanTop(
				s,
				e,
				n,
				func() any { if (m == nil) { return acc }; return xaDwScanModule(s, alTail(m), n, alCat(alHead(m), "/"), acc) }(),
				init2,
				forms2,
			)
		} else if (h == nil) {
			return xaDwScanTop(s, e, n, acc, init2, forms2)
		} else {
			return xaDwScanTop(s, e, n, xaDwFormEntries(s, n, j, hd, alTail(h), "", acc), init2, forms2)
		}
	}
}

// One-based line of each ascending byte offset in `offs` (a single forward pass over the newlines of `s`).
func xaDwOffsLines(s any, offs any, pos any, line any, acc any) any {
	if (offs == nil) {
		return reverse(acc)
	} else {
		nl := stringFind(s, "\n", pos)
		if ((nl >= 0) && (nl < alHead(offs))) {
			return xaDwOffsLines(s, offs, alWrap((nl + 1)), alWrap((line + 1)), acc)
		} else {
			return xaDwOffsLines(s, alTail(offs), pos, line, alCons(line, acc))
		}
	}
}

// Add each name of `names` with the matching line of `lines` to the name -> `(file . line)` map `m`. The last
// definition of a name wins, as in the compiler, which keeps the later of two same-named definitions.
func xaDwLinesMap(names any, lines any, file any, m any) any {
	if (names == nil) {
		return m
	} else {
		return xaDwLinesMap(
			alTail(names),
			alTail(lines),
			file,
			alPut(m, alHead(names), alCons(file, alHead(lines))),
		)
	}
}

// Scan source text `s` of file index `file` into the name -> `(file . line)` map `m`; returns
// `#(m init-line forms)` where init-line is the line of the first top-level code form (or -1) and forms lists every
// top-level form as ascending `(line . declaration-p)` pairs.
func xaDwScanSource(s any, file any, m any) any {
	n := alLen(s)
	start := func() any { if ((n >= 2) && alTruthy(stringEqAt(s, 0, "#!"))) { return xaStdTokComment(s, 2, n) }; return 0 }()
	r := xaDwScanTop(s, start, n, nil, -1, nil)
	ents := reverse(alAt(r, 0))
	fofs := reverse(alAt(r, 2))
	offs := append(xaDwEntsOffs(ents, nil), xaDwFormsOffs(fofs, nil))
	sorted := xaDwcDedup(xaDwcIsort(offs), -1, nil)
	lm := xaDwOffLineMap(sorted, xaDwOffsLines(s, sorted, 0, 1, nil), map[any]any{})
	return []any{
		xaDwLinesMap(xaDwEntsNames(ents, nil), xaDwEntsLines(ents, lm, nil), file, m),
		func() any { if (alAt(r, 1) < 0) { return -1 }; return alGet(lm, alAt(r, 1)) }(),
		xaDwFormsLines(fofs, lm, nil),
	}
}

// Offsets of `(offset . declaration-p)` forms, in order.
func xaDwFormsOffs(fofs any, acc any) any {
	if (fofs == nil) {
		return reverse(acc)
	} else {
		return xaDwFormsOffs(alTail(fofs), alCons(alHead(alHead(fofs)), acc))
	}
}

// `(line . declaration-p)` of each `(offset . declaration-p)` form, in order.
func xaDwFormsLines(fofs any, lm any, acc any) any {
	if (fofs == nil) {
		return reverse(acc)
	} else {
		return xaDwFormsLines(
			alTail(fofs),
			lm,
			alCons(alCons(alGet(lm, alHead(alHead(fofs))), alTail(alHead(fofs))), acc),
		)
	}
}

// Offsets of scanner entries, in order.
func xaDwEntsOffs(ents any, acc any) any {
	if (ents == nil) {
		return reverse(acc)
	} else {
		return xaDwEntsOffs(alTail(ents), alCons(alTail(alHead(ents)), acc))
	}
}

// Names of scanner entries, in order.
func xaDwEntsNames(ents any, acc any) any {
	if (ents == nil) {
		return reverse(acc)
	} else {
		return xaDwEntsNames(alTail(ents), alCons(alHead(alHead(ents)), acc))
	}
}

// Lines of scanner entries, in order, through an offset -> line map.
func xaDwEntsLines(ents any, lm any, acc any) any {
	if (ents == nil) {
		return reverse(acc)
	} else {
		return xaDwEntsLines(alTail(ents), lm, alCons(alGet(lm, alTail(alHead(ents))), acc))
	}
}

// Map each offset to its line.
func xaDwOffLineMap(offs any, lines any, m any) any {
	if (offs == nil) {
		return m
	} else {
		return xaDwOffLineMap(alTail(offs), alTail(lines), alPut(m, alHead(offs), alHead(lines)))
	}
}

// True for a code label that starts a function (not a local block, jump-table landing or `-g` statement label).
func xaDwFnLabelP(lbl any) any {
	return (stringp(lbl) &&
		(alLen(lbl) > 0) &&
		(!(alAt(lbl, 0) == 46)) &&
		(!(alTruthy(xaDwPrefixP(lbl, "xjta_")))) &&
		(!(alTruthy(xaDwPrefixP(lbl, "xjtb_")))) &&
		(!(alTruthy(xaDwPrefixP(lbl, "xjtd_")))) &&
		(!(alTruthy(xaDwPrefixP(lbl, "xdbg_")))))
}

// Address of a label-table value: a number (x86-64) or `(address . code-p)` (AArch64).
func xaDwLblAddr(v any) any {
	if pairp(v) {
		return alHead(v)
	} else {
		return v
	}
}

// Group the function labels of `lbls` whose address lies in `[lo, hi)` into an address -> labels map.
func xaDwCodeLabels(lbls any, tbl any, lo any, hi any, m any) any {
	if (lbls == nil) {
		return m
	} else {
		l := alHead(lbls)
		a := func() any { if stringp(l) { return xaDwLblAddr(alGet(tbl, l)) }; return nil }()
		if (numberp(a) && (a >= lo) && (a < hi) && alTruthy(xaDwFnLabelP(l))) {
			return xaDwCodeLabels(alTail(lbls), tbl, lo, hi, alPut(m, a, alCons(l, alGet(m, a))))
		} else {
			return xaDwCodeLabels(alTail(lbls), tbl, lo, hi, m)
		}
	}
}

// fid -> name map inverting the module function table `funs` (name -> (fid arity ...)).
func xaDwFidNames(names any, funs any, m any) any {
	if (names == nil) {
		return m
	} else {
		rec := xaSbGetVal(alHead(names), funs)
		return xaDwFidNames(
			alTail(names),
			funs,
			func() any { if (pairp(rec) && numberp(alHead(rec))) { return alPut(m, alHead(rec), alHead(names)) }; return m }(),
		)
	}
}

// `(chunk-prefix . rest)` of a lifted-lambda label: the parallel lowering workers of programs with 64 or more
// definitions prefix their lambda labels with `_c<k>_` (each numbering its lambdas from 0), else the prefix is "".
func xaDwChunkSplit(l any) any {
	if (alTruthy(xaDwPrefixP(l, "_c")) && (alLen(l) > 3)) {
		us := stringFind(l, "_", 2)
		if ((us > 2) && (!(xaDwDigits(alSub(l, 0, us), 2) == nil))) {
			return alCons(alSub(l, 0, alWrap((us + 1))), alSub(l, alWrap((us + 1)), alLen(l)))
		} else {
			return alCons("", l)
		}
	} else {
		return alCons("", l)
	}
}

// Lambda key (chunk prefix and index) -> owner fid map (-1 for a top-level lambda) from the `xclo_lam_f<fid>_<idx>` /
// `xclo_lam_t_<idx>` closure labels of the label table, chunk-prefixed or not.
func xaDwLamOwners(lbls any, m any) any {
	if (lbls == nil) {
		return m
	} else {
		l := alHead(lbls)
		cs := func() any { if stringp(l) { return xaDwChunkSplit(l) }; return alCons("", "") }()
		r := alTail(cs)
		if alTruthy(xaDwPrefixP(r, "xclo_lam_t_")) {
			idx := xaDwDigits(r, 11)
			return xaDwLamOwners(
				alTail(lbls),
				func() any { if (idx == nil) { return m }; return alPut(m, xaDwLamKey(alHead(cs), idx), -1) }(),
			)
		} else if alTruthy(xaDwPrefixP(r, "xclo_lam_f")) {
			us := stringFind(r, "_", 10)
			fid := func() any { if (us < 0) { return nil }; return xaDwDigits(alSub(r, 0, us), 10) }()
			idx := func() any { if (us < 0) { return nil }; return xaDwDigits(r, alWrap((us + 1))) }()
			return xaDwLamOwners(
				alTail(lbls),
				func() any { if ((fid == nil) || (idx == nil)) { return m }; return alPut(m, xaDwLamKey(alHead(cs), idx), fid) }(),
			)
		} else {
			return xaDwLamOwners(alTail(lbls), m)
		}
	}
}

// Key of lambda `idx` of the lowering chunk with label prefix `pfx`.
func xaDwLamKey(pfx any, idx any) any {
	return alCat(pfx, alStr(idx))
}

// Source name of a user-code label (`xfn_<fid>`, `[_c<k>_]xfn_lam_<idx>`, the top-level init, `xfn:<name>`), or nil
// for any other label. Lifted lambdas are named `<owner>.lambda<idx>`, like a compiler-generated part of their owner.
func xaDwUserName(lbl any, fidn any, lamo any) any {
	if alEqual(lbl, "xfn___air_top_init") {
		return "__air_top_init"
	} else if alTruthy(xaDwPrefixP(alTail(xaDwChunkSplit(lbl)), "xfn_lam_")) {
		cs := xaDwChunkSplit(lbl)
		idx := xaDwDigits(alTail(cs), 8)
		ofid := func() any { if (idx == nil) { return nil }; return alGet(lamo, xaDwLamKey(alHead(cs), idx)) }()
		owner := func() any {
			if (ofid == nil) {
				return nil
			} else if (ofid < 0) {
				return "toplevel"
			} else {
				return alGet(fidn, ofid)
			}
		}()
		if (idx == nil) {
			return nil
		} else {
			return alCat(func() any { if (owner == nil) { return "lambda" }; return owner }(), alCat(".lambda", alStr(idx)))
		}
	} else if alTruthy(xaDwPrefixP(lbl, "xfn_")) {
		fid := xaDwDigits(lbl, 4)
		if (fid == nil) {
			return nil
		} else {
			return alGet(fidn, fid)
		}
	} else if alTruthy(xaDwPrefixP(lbl, "xfn:")) {
		return alSub(lbl, 4, alLen(lbl))
	} else {
		return nil
	}
}

// `name` without the `.lambda<digits>` suffix `xa-dw-user-name` gives a lifted lambda: only the last `.lambda` (index
// `best` once the scan from `i` ends, -1 when none) is cut, and only when digits alone follow it.
func xaDwStripLam(name any, i any, best any) any {
	d := stringFind(name, ".lambda", i)
	if (d < 0) {
		if ((best > 0) && alTruthy(xaDwDigits(name, alWrap((best + 7))))) {
			return alSub(name, 0, best)
		} else {
			return name
		}
	} else {
		return xaDwStripLam(name, alWrap((d + 1)), d)
	}
}

// Strip IPA fixnum/PTW twin suffixes (`__fx`, `__fx_<digits>`, `__pwf`) from `name`, leaving other names unchanged.
func xaDwStripTwin(name any) any {
	n := alLen(name)
	fx_2 := stringFind(name, "__fx", 0)
	if ((fx_2 > 0) &&
		((alWrap((fx_2 + 4)) == n) ||
			((alWrap((fx_2 + 5)) < n) &&
				(alAt(name, alWrap((fx_2 + 4))) == 95) &&
				alTruthy(xaDwDigits(name, alWrap((fx_2 + 5))))))) {
		return alSub(name, 0, fx_2)
	} else if ((n > 5) && alTruthy(stringEqAt(name, alWrap((n - 5)), "__pwf"))) {
		return alSub(name, 0, alWrap((n - 5)))
	} else {
		return name
	}
}

// Source owner of a user name for line lookup: a lifted lambda's owner (`xa-dw-strip-lam`), then for a trait
// specialization (`<fn>__xat_<type>`, `<fn>__xat__chk`) or IPA twin (`__fx`, `__pwf`) its base function.
func xaDwLineKey(name any) any {
	base := xaDwStripTwin(xaDwStripLam(name, 0, -1))
	x := stringFind(base, "__xat_", 0)
	if (x > 0) {
		return alSub(base, 0, x)
	} else {
		return base
	}
}

// CFI seed kind of a function whose labels are `lbls`: 2 for the process entry `_start` and the `--acr` green-stack
// entry trampolines (no return address), 1 for the trampoline continuation labels entered inside an established rbp
// frame, else 0.
func xaDwSeedKind(lbls any) any {
	if (lbls == nil) {
		return 0
	} else if (alEqual(alHead(lbls), "_start") ||
		alEqual(alHead(lbls), "rt_acr_ctx_trampoline") ||
		alEqual(alHead(lbls), "rt_acr_a64_ctx_trampoline")) {
		return 2
	} else if (alEqual(alHead(lbls), "rt_tail_guard_ret") || alEqual(alHead(lbls), "rt_try_catch")) {
		return 1
	} else {
		return xaDwSeedKind(alTail(lbls))
	}
}

// Preferred display label among aliases: a user-code label first, else the shortest (then alphabetically first).
func xaDwPrimaryLabel(lbls any, best any) any {
	if (lbls == nil) {
		return best
	} else if (best == nil) {
		return xaDwPrimaryLabel(alTail(lbls), alHead(lbls))
	} else if (alTruthy(xaDwPrefixP(alHead(lbls), "xfn")) && (!(alTruthy(xaDwPrefixP(best, "xfn"))))) {
		return xaDwPrimaryLabel(alTail(lbls), alHead(lbls))
	} else if (alTruthy(xaDwPrefixP(best, "xfn")) && (!(alTruthy(xaDwPrefixP(alHead(lbls), "xfn"))))) {
		return xaDwPrimaryLabel(alTail(lbls), best)
	} else if (alLen(alHead(lbls)) < alLen(best)) {
		return xaDwPrimaryLabel(alTail(lbls), alHead(lbls))
	} else if ((alLen(alHead(lbls)) == alLen(best)) && alTruthy(xaDwStrLessP(alHead(lbls), best, 0))) {
		return xaDwPrimaryLabel(alTail(lbls), alHead(lbls))
	} else {
		return xaDwPrimaryLabel(alTail(lbls), best)
	}
}

// Byte-wise lexicographic order of two strings of equal length from index `i`.
func xaDwStrLessP(a any, b any, i any) any {
	if (i >= alLen(a)) {
		return nil
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xaDwStrLessP(a, b, alWrap((i + 1)))
	}
}

// First `(file . line)` of the runtime map `m` for any of the labels `lbls`, else `(pseudo . 1)`.
func xaDwRtLine(lbls any, m any, pseudo any) any {
	if (lbls == nil) {
		return alCons(pseudo, 1)
	} else if alHas(m, alHead(lbls)) {
		return alGet(m, alHead(lbls))
	} else {
		return xaDwRtLine(alTail(lbls), m, pseudo)
	}
}

// Build the function records from ascending start addresses `starts` (the last ends at `hi`). `ctx` is
// `#(addr->labels fid->name lambda->owner name->(file . line) init-line rt-name->(file . line) rt-pseudo-file)`;
// user records take file indices of the program's sources, runtime records those of the runtime CU.
func xaDwFnRecords(starts any, hi any, ctx any, acc any) any {
	if (starts == nil) {
		return reverse(acc)
	} else {
		a := alHead(starts)
		end := func() any { if (alTail(starts) == nil) { return hi }; return alHead(alTail(starts)) }()
		lbls := alGet(alAt(ctx, 0), a)
		prim := xaDwPrimaryLabel(lbls, nil)
		uname := xaDwUserName(prim, alAt(ctx, 1), alAt(ctx, 2))
		topP := alEqual(prim, "xfn___air_top_init")
		kf := func() any {
			if (uname == nil) {
				return alCons(nil, xaDwRtLine(lbls, alAt(ctx, 5), alAt(ctx, 6)))
			} else if alTruthy(topP) {
				return alCons(true, func() any { if (alAt(ctx, 4) < 0) { return nil }; return alCons(1, alAt(ctx, 4)) }())
			} else {
				return xaDwUserFl(uname, ctx)
			}
		}()
		fl := alTail(kf)
		return xaDwFnRecords(
			alTail(starts),
			hi,
			ctx,
			alCons([]any{
				a,
				end,
				func() any { if (uname == nil) { return prim }; return uname }(),
				alHead(kf),
				func() any { if (fl == nil) { return 0 }; return alHead(fl) }(),
				func() any { if (fl == nil) { return 0 }; return alTail(fl) }(),
				xaDwSeedKind(lbls),
				lbls,
			}, acc),
		)
	}
}

// `(kind . (file . line))` of the user-code function `uname`: its definition in the program sources (kind t), else
// its embedded standard library definition (`pvec-push`, `get-or`, `xa-std-*`, ...) in the runtime sources (kind
// `rt`: the runtime CU lines it, still under its source name), else kind t without a line for `xa-dw-fill-lines`.
// The exact name goes first, so a real function named like a lifted lambda (`f.lambda0`) keeps its own definition.
func xaDwUserFl(uname any, ctx any) any {
	key := xaDwLineKey(uname)
	ufl := xaDwGet2(alAt(ctx, 3), uname, key)
	sfl := func() any { if (ufl == nil) { return xaDwGet2(alAt(ctx, 5), uname, key) }; return nil }()
	if (sfl == nil) {
		return alCons(true, ufl)
	} else {
		return alCons(alSym("rt"), sfl)
	}
}

// Value of key `a` in map `m`, else of key `b` (nil when neither is present).
func xaDwGet2(m any, a any, b any) any {
	v := alGet(m, a)
	if (v == nil) {
		return alGet(m, b)
	} else {
		return v
	}
}

// Function id of a record's `xfn_<fid>` label, or -1.
func xaDwRecFid(lbls any) any {
	if (lbls == nil) {
		return -1
	} else if (alTruthy(xaDwPrefixP(alHead(lbls), "xfn_")) && alTruthy(xaDwDigits(alHead(lbls), 4))) {
		return xaDwDigits(alHead(lbls), 4)
	} else {
		return xaDwRecFid(alTail(lbls))
	}
}

// fid -> `(file . line)` of the user records with a line.
func xaDwKnownFids(fs any, m any) any {
	if (fs == nil) {
		return m
	} else {
		f := alHead(fs)
		fid := xaDwRecFid(alAt(f, 7))
		return xaDwKnownFids(
			alTail(fs),
			func() any { if (alEq(alAt(f, 3), true) && (alAt(f, 5) > 0) && (fid >= 0)) { return alPut(m, fid, alCons(alAt(f, 4), alAt(f, 5))) }; return m }(),
		)
	}
}

// Largest key of ascending `ks` below `u` (-1 when none).
func xaDwBelow(ks any, u any, best any) any {
	if ((ks == nil) || (alHead(ks) >= u)) {
		return best
	} else {
		return xaDwBelow(alTail(ks), u, alHead(ks))
	}
}

// Smallest key of ascending `ks` above `u` (-1 when none).
func xaDwAbove(ks any, u any) any {
	if (ks == nil) {
		return -1
	} else if (alHead(ks) > u) {
		return alHead(ks)
	} else {
		return xaDwAbove(alTail(ks), u)
	}
}

// Line of the first non-declaration form strictly between lines `lo` and `hi`, or 0.
func xaDwFormBetween(forms any, lo any, hi any) any {
	if (forms == nil) {
		return 0
	} else if ((alHead(alHead(forms)) > lo) &&
		(alHead(alHead(forms)) < hi) &&
		(!alTruthy(alTail(alHead(forms))))) {
		return alHead(alHead(forms))
	} else {
		return xaDwFormBetween(alTail(forms), lo, hi)
	}
}

// `(file . line)` for the unnamed user function with id `u`, from the known fid map `km`, its ascending keys `ks`
// and the file -> forms map `fm`; 1073741823 (past any source line) stands for "no upper neighbor in this file".
func xaDwFallbackLine(u any, km any, ks any, fm any) any {
	lo := xaDwBelow(ks, u, -1)
	hi := xaDwAbove(ks, u)
	lof := func() any { if (lo < 0) { return nil }; return alGet(km, lo) }()
	hif := func() any { if (hi < 0) { return nil }; return alGet(km, hi) }()
	file := func() any {
		if alTruthy(lof) {
			return alHead(lof)
		} else if alTruthy(hif) {
			return alHead(hif)
		} else {
			return 1
		}
	}()
	lol := func() any { if (alTruthy(lof) && (alHead(lof) == file)) { return alTail(lof) }; return 0 }()
	hil := func() any { if (alTruthy(hif) && (alHead(hif) == file)) { return alTail(hif) }; return 1073741823 }()
	between := xaDwFormBetween(alGet(fm, file), lol, hil)
	return alCons(file, func() any {
		if (between > 0) {
			return between
		} else if (lol > 0) {
			return lol
		} else if (hil < 1073741823) {
			return hil
		} else {
			fs := alGet(fm, file)
			if (fs == nil) {
				return 1
			} else {
				return alHead(alHead(fs))
			}
		}
	}())
}

// Copy of record `f` with file and line.
func xaDwWithLine(f any, fl any) any {
	return []any{
		alAt(f, 0),
		alAt(f, 1),
		alAt(f, 2),
		alAt(f, 3),
		alHead(fl),
		alTail(fl),
		alAt(f, 6),
		alAt(f, 7),
	}
}

// Fill the lines of unnamed user records with an id (first pass) or a lambda owner (second pass, `nm` maps
// names to `(file . line)`).
func xaDwFillPass(fs any, km any, ks any, fm any, nm any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		fid := xaDwRecFid(alAt(f, 7))
		owner := func() any { if (nm == nil) { return nil }; return alGet(nm, xaDwLineKey(alAt(f, 2))) }()
		return xaDwFillPass(
			alTail(fs),
			km,
			ks,
			fm,
			nm,
			alCons(func() any {
				if ((!(alTruthy(alAt(f, 3)))) || (alAt(f, 5) > 0)) {
					return f
				} else if ((nm == nil) && (fid >= 0)) {
					return xaDwWithLine(f, xaDwFallbackLine(fid, km, ks, fm))
				} else if (nm == nil) {
					return f
				} else if alTruthy(owner) {
					return xaDwWithLine(f, owner)
				} else {
					return xaDwWithLine(
						f,
						alCons(1, func() any {
							fs1 := alGet(fm, 1)
							if (fs1 == nil) {
								return 1
							} else {
								return alHead(alHead(fs1))
							}
						}()),
					)
				}
			}(), acc),
		)
	}
}

// name -> `(file . line)` of the lined user records.
func xaDwNameLines(fs any, m any) any {
	if (fs == nil) {
		return m
	} else {
		return xaDwNameLines(
			alTail(fs),
			func() any { if (alEq(alAt(alHead(fs), 3), true) && (alAt(alHead(fs), 5) > 0)) { return alPut(m, alAt(alHead(fs), 2), alCons(alAt(alHead(fs), 4), alAt(alHead(fs), 5))) }; return m }(),
		)
	}
}

// Records with a line for every user function (see the section comment).
func xaDwFillLines(fs any, fm any) any {
	km := xaDwKnownFids(fs, map[any]any{})
	ks := xaDwcIsort(mapKeys(km))
	p1 := xaDwFillPass(fs, km, ks, fm, nil, nil)
	return xaDwFillPass(p1, km, ks, fm, xaDwNameLines(p1, map[any]any{}), nil)
}

// Scan every readable program source of `paths` (file indices from 1) into one name -> `(file . line)` map;
// returns `#(map init-line forms)` with the init line of the first (main) source and a file -> forms map. The
// main source is scanned last, so its definitions win over same-named ones of the files it imports.
// !caps: (!fs-ro !try)
func xaDwScanSources(paths any) any {
	r := xaDwScanFiles(alTail(paths), 2, map[any]any{}, -1, map[any]any{})
	m := xaDwScanFiles(
		func() any { if (paths == nil) { return nil }; return []any{alHead(paths)} }(),
		1,
		alAt(r, 0),
		-1,
		alAt(r, 2),
	)
	return m
}

// Scan `paths` with file indices from `file` into the map `m` and the file -> forms map `fm`; `init` is the init
// line found for file 1. Returns `#(map init-line forms)`.
// !caps: (!fs-ro !try)
func xaDwScanFiles(paths any, file any, m any, init any, fm any) any {
	if (paths == nil) {
		return []any{m, init, fm}
	} else {
		r := xaTry(
			func() any {
				return readFile(alHead(paths))
			},
		)
		txt := func() any { if (alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1))) { return alAt(r, 1) }; return nil }()
		sr := func() any { if (txt == nil) { return nil }; return xaDwScanSource(txt, file, m) }()
		return xaDwScanFiles(
			alTail(paths),
			alWrap((file + 1)),
			func() any { if (sr == nil) { return m }; return alAt(sr, 0) }(),
			func() any { if (alTruthy(sr) && (file == 1)) { return alAt(sr, 1) }; return init }(),
			func() any { if (sr == nil) { return fm }; return alPut(fm, file, alAt(sr, 2)) }(),
		)
	}
}

// Earliest of two `string-find` results (-1 = absent).
func xaDwMinPos(a any, b any) any {
	if (a < 0) {
		return b
	} else if (b < 0) {
		return a
	} else if (a < b) {
		return a
	} else {
		return b
	}
}

// Record every runtime definition site of runtime source `s` from byte `i` as `(name . offset)` entries: Alien-S
// v2 routines (`routine "NAME"`, built literally or with `(list 'routine "NAME" ...)`), target-matching ASM labels
// (`(label "NAME"` on x86-64; indented `(list 'lbl "NAME"` and `(cons '(lbl "NAME"` on AArch64), Typed Alien-S
// definitions (`(def rt_NAME`) and embedded standard library functions (`(defun NAME` / `(defun-local NAME`).
func xaDwRtEntries(s any, i any, n any, a64 any, acc any) any {
	r := stringFind(s, "routine \"", i)
	l := func() any { if alTruthy(a64) { return -1 }; return stringFind(s, "(label \"", i) }()
	a := func() any { if alTruthy(a64) { return stringFind(s, "\n    (list 'lbl \"", i) }; return -1 }()
	c := func() any { if alTruthy(a64) { return stringFind(s, "(cons '(lbl \"", i) }; return -1 }()
	d := stringFind(s, "(def rt_", i)
	u := stringFind(s, "(defun ", i)
	k := stringFind(s, "(defun-local ", i)
	j := xaDwMinPos(xaDwMinPos(xaDwMinPos(r, l), xaDwMinPos(a, c)), xaDwMinPos(d, xaDwMinPos(u, k)))
	if (j < 0) {
		return reverse(acc)
	} else if ((j == d) || (j == u) || (j == k)) {
		b := alWrap((j + func() any {
			if (j == d) {
				return 5
			} else if (j == u) {
				return 7
			} else {
				return 13
			}
		}()))
		e := func() any { if (b < n) { return xaStdScanAtom(s, alWrap((b + 1)), n) }; return b }()
		return xaDwRtEntries(
			s,
			e,
			n,
			a64,
			func() any { if ((b >= n) || alTruthy(xaStdIsDelim(alAt(s, b)))) { return acc }; return alCons(alCons(alSub(s, b, e), j), acc) }(),
		)
	} else {
		q := alWrap((stringFind(s, "\"", j) + 1))
		e := stringFind(s, "\"", q)
		off := func() any { if (j == a) { return alWrap((j + 1)) }; return j }()
		if (e < 0) {
			return reverse(acc)
		} else {
			return xaDwRtEntries(s, alWrap((e + 1)), n, a64, alCons(alCons(alSub(s, q, e), off), acc))
		}
	}
}

// Scan runtime source `s` of file index `file` into the name -> `(file . line)` map `m` for target `a64`
// (a later definition of a name replaces an earlier one, as `xa-dw-lines-map` adds them).
func xaDwScanRtSource(s any, file any, m any, a64 any) any {
	ents := xaDwRtEntries(s, 0, alLen(s), a64, nil)
	offs := xaDwEntsOffs(ents, nil)
	lm := xaDwOffLineMap(offs, xaDwOffsLines(s, offs, 0, 1, nil), map[any]any{})
	return xaDwLinesMap(xaDwEntsNames(ents, nil), xaDwEntsLines(ents, lm, nil), file, m)
}

// Scan every readable runtime source of `paths` (file indices from 1) into one name -> `(file . line)` map for `a64`.
// !caps: (!fs-ro !try)
func xaDwScanRtSources(paths any, file any, m any, a64 any) any {
	if (paths == nil) {
		return m
	} else {
		r := xaTry(
			func() any {
				return readFile(alHead(paths))
			},
		)
		txt := func() any { if (alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1))) { return alAt(r, 1) }; return nil }()
		return xaDwScanRtSources(
			alTail(paths),
			alWrap((file + 1)),
			func() any { if (txt == nil) { return m }; return xaDwScanRtSource(txt, file, m, a64) }(),
			a64,
		)
	}
}

// Lexically normalized form of absolute path `p` (other paths unchanged): empty and `.` segments dropped, each `..`
// removing the segment before it (never above the root), no trailing slash ("/" for the root itself).
func xaDwNormPath(p any) any {
	if (!(stringp(p) && (alLen(p) > 0) && (alAt(p, 0) == 47))) {
		return p
	} else {
		segs := xaDwNormSegs(p, 1, alLen(p), nil)
		if (segs == nil) {
			return "/"
		} else {
			return xaDwJoin(xaDwNormJoin(reverse(segs), nil))
		}
	}
}

// Push the segments of `p[i..n)` onto the reversed stack `acc`, applying the `.`, empty and `..` rules.
func xaDwNormSegs(p any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		j := stringFind(p, "/", i)
		e := func() any { if (j < 0) { return n }; return j }()
		seg := alSub(p, i, e)
		return xaDwNormSegs(
			p,
			alWrap((e + 1)),
			n,
			func() any {
				if ((alLen(seg) == 0) || alEqual(seg, ".")) {
					return acc
				} else if alEqual(seg, "..") {
					if (acc == nil) {
						return acc
					} else {
						return alTail(acc)
					}
				} else {
					return alCons(seg, acc)
				}
			}(),
		)
	}
}

// `("/" a "/" b ...)` from the segments `(a b ...)`.
func xaDwNormJoin(segs any, acc any) any {
	if (segs == nil) {
		return reverse(acc)
	} else {
		return xaDwNormJoin(alTail(segs), alCons(alHead(segs), alCons("/", acc)))
	}
}

// `xa-dw-norm-path` over a list of paths.
func xaDwNormAll(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaDwNormAll(alTail(ps), alCons(xaDwNormPath(alHead(ps)), acc))
	}
}

// The prefix maps with each old prefix made absolute against the compilation directory `cdir` and normalized.
func xaDwResolveMaps(maps any, cdir any, acc any) any {
	if (maps == nil) {
		return reverse(acc)
	} else {
		old := alHead(alHead(maps))
		abs := func() any { if ((alLen(old) > 0) && (alAt(old, 0) == 47)) { return old }; return alCat(cdir, alCat("/", old)) }()
		return xaDwResolveMaps(
			alTail(maps),
			cdir,
			alCons(alCons(xaDwNormPath(abs), alTail(alHead(maps))), acc),
		)
	}
}

// The first `(old . new)` of `maps` whose old is `p` itself or a directory prefix of it, or nil.
func xaDwMapFind(maps any, p any) any {
	if (maps == nil) {
		return nil
	} else if alTruthy(xaDwDirPrefixP(p, alHead(alHead(maps)))) {
		return alHead(maps)
	} else {
		return xaDwMapFind(alTail(maps), p)
	}
}

// True when the non-empty `old` equals `p` or is a prefix of it ending at a `/` boundary.
func xaDwDirPrefixP(p any, old any) any {
	n := alLen(old)
	return alAnd(
		(n > 0),
		func() any {
			return alAnd(
				xaDwPrefixP(p, old),
				func() any {
					return ((n == alLen(p)) || (alAt(old, alWrap((n - 1))) == 47) || (alAt(p, n) == 47))
				},
			)
		},
	)
}

// `p` with the prefix of its first matching map replaced, else `p`. The remainder keeps exactly one `/` between
// the new prefix and the rest of the path (the old prefix may be the root, the new one may end in `/`).
func xaDwMapPath(maps any, p any) any {
	m := xaDwMapFind(maps, p)
	if (m == nil) {
		return p
	} else {
		rest0 := alSub(p, alLen(alHead(m)), alLen(p))
		rest := func() any { if ((alLen(rest0) > 0) && (!(alAt(rest0, 0) == 47))) { return alCat("/", rest0) }; return rest0 }()
		nw := alTail(m)
		nn := alLen(nw)
		nw2 := func() any { if ((nn > 0) && (alAt(nw, alWrap((nn - 1))) == 47) && (alLen(rest) > 0)) { return alSub(nw, 0, alWrap((nn - 1))) }; return nw }()
		return alCat(nw2, rest)
	}
}

// `xa-dw-map-path` over a list of paths.
func xaDwMapAll(maps any, ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaDwMapAll(maps, alTail(ps), alCons(xaDwMapPath(maps, alHead(ps)), acc))
	}
}

// Paths relative to `root` (each `root/...` loses that prefix; others stay as they are).
func xaDwRelAll(root any, ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		r := func() any { if stringp(root) { return alCat(root, "/") }; return nil }()
		return xaDwRelAll(
			root,
			alTail(ps),
			alCons(func() any { if (alTruthy(r) && alTruthy(xaDwPrefixP(p, r))) { return alSub(p, alLen(r), alLen(p)) }; return p }(), acc),
		)
	}
}

// Displayed names of the `-g` source description `(comp-dir programs runtimes maps runtime-root)`:
// `#(comp-dir programs runtime-comp-dir runtimes)`, normalized and mapped (relative map prefixes resolved against
// comp-dir). The runtime compilation directory is the mapped checkout root when a map covers it, else "." (runtime
// file names are then `src/...` relative to wherever the debugger runs).
func xaDwDisplay(dbg any) any {
	cdir := xaDwNormPath(nth(0, dbg))
	maps := xaDwResolveMaps(nth(3, dbg), func() any { if stringp(cdir) { return cdir }; return "/" }(), nil)
	root := func() any { if stringp(nth(4, dbg)) { return xaDwNormPath(nth(4, dbg)) }; return nil }()
	return []any{
		xaDwMapPath(maps, cdir),
		xaDwMapAll(maps, xaDwNormAll(nth(1, dbg), nil), nil),
		func() any { if (stringp(root) && alTruthy(xaDwMapFind(maps, root))) { return xaDwMapPath(maps, root) }; return "." }(),
		xaDwRelAll(nth(4, dbg), nth(2, dbg), nil),
	}
}

// Producer string of the compile units.
func xaDwProducer() any {
	return "Alien compiler (alien -g, DWARF 4 statement lines)"
}

// DWARF language code of the CUs: the start of the user range (0x8000), so consumers treat the source as an
// unknown language instead of applying C or assembler conventions.
func xaDwLang() any {
	return 32768
}

// Initialize a deduplicated `.debug_str` builder `#(str->off chunks-rev next-off)` with the empty string at 0.
func xaDwStrtabNew() any {
	return []any{alPut(map[any]any{}, "", 0), []any{xaDwU8(0)}, 1}
}

// Intern string `s` in `.debug_str` builder `st`, returning `(offset . new-st)`.
func xaDwStrtabAdd(s any, st any) any {
	m := alAt(st, 0)
	hit := alGet(m, s)
	if numberp(hit) {
		return alCons(hit, st)
	} else {
		off := alAt(st, 2)
		return alCons(off, []any{
			alPut(m, s, off),
			alCons(xaDwCstr(s), alAt(st, 1)),
			alWrap((off + alWrap((alLen(s) + 1)))),
		})
	}
}

// Finalize `.debug_str` builder `st` into one byte string.
func xaDwStrtabBytes(st any) any {
	return xaDwJoin(reverse(alAt(st, 1)))
}

// Module prefix up to and including the last `/` in `s`, or `""` when unqualified.
func xaDwModPfx(s any, i any, last any) any {
	if (i >= alLen(s)) {
		if (last < 0) {
			return ""
		} else {
			return alSub(s, 0, alWrap((last + 1)))
		}
	} else {
		return xaDwModPfx(s, alWrap((i + 1)), func() any { if (alAt(s, i) == 47) { return i }; return last }())
	}
}

// Resolve non-generic `(type Name Target)` alias chains up to `depth` steps (cycle-safe), honoring module prefix `pfx`.
func xaDwResolveAlias(nm any, aliases any, pfx any, depth any) any {
	if ((depth <= 0) || (aliases == nil)) {
		return nm
	} else {
		q := ((alLen(pfx) > 0) && (stringFind(nm, "/", 0) < 0))
		hit := func() any { if alTruthy(q) { return alGet(aliases, alCat(pfx, nm)) }; return nil }()
		tgt := func() any { if stringp(hit) { return hit }; return alGet(aliases, nm) }()
		if ((!stringp(tgt)) || alEqual(tgt, nm)) {
			return nm
		} else {
			npfx := func() any { if (stringFind(nm, "/", 0) >= 0) { return xaDwModPfx(nm, 0, -1) }; return pfx }()
			return xaDwResolveAlias(tgt, aliases, npfx, alWrap((depth - 1)))
		}
	}
}

// Map a declared struct field type name (resolving `(type ...)` aliases) to a raw-unbox key (`"i64"`, `"f64"`, `"val"`).
func xaDwFieldTy(tname any, aliases any, pfx any) any {
	s := xaDwResolveAlias(stringDowncase(tname), aliases, pfx, 16)
	if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
		return "i64"
	} else if (alEqual(s, "f64") || alEqual(s, "float")) {
		return "f64"
	} else {
		return "val"
	}
}

// True when lowercased symbol `s` is a built-in type name or `!T` unique container type.
func xaDwBuiltinTyP(s any) any {
	if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
		return xaTypeFbipBaseP(alSub(s, 1, alLen(s)))
	} else if alTruthy(xaNumPrimNameP(s)) {
		return true
	} else if alTruthy(xaBuiltinTypeNameP(s)) {
		return (!(alEqual(s, "values") ||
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
			alEqual(s, "tuple")))
	} else {
		return nil
	}
}

// True when lowercased symbol `s` is a type expression in a 2-element struct field spec `(a b)`.
// Mirrors `xa-mac-field-texpr-p-in`: built-in type, qualified `mod/Type`, generic type param, or declared type name.
func xaDwTexprSymP(s any, tnames any, tpset any, pfx any) any {
	return alOr(
		xaDwBuiltinTyP(s),
		func() any {
			return ((stringFind(s, "/", 0) >= 0) ||
				alHas(tpset, s) ||
				alHas(tnames, s) ||
				((alLen(pfx) > 0) && alHas(tnames, alCat(pfx, s))))
		},
	)
}

// True when every `(fname . fty)` pair in `fs` has field type `want`.
func xaDwAllFieldTyP(fs any, want any) any {
	if (fs == nil) {
		return true
	} else if alEqual(alTail(alHead(fs)), want) {
		return xaDwAllFieldTyP(alTail(fs), want)
	} else {
		return nil
	}
}

// Read items inside a parenthesized list from `i` up to `)` as forward `(sym-str . is-list-p)` pairs.
func xaDwListItems(s any, i any, n any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return reverse(acc)
	} else if (alAt(s, j) == 40) {
		r := xaDwReadSym(s, alWrap((j + 1)), n)
		return xaDwListItems(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			alCons(alCons(func() any { if (r == nil) { return "any" }; return alHead(r) }(), true), acc),
		)
	} else {
		r := xaDwReadSym(s, j, n)
		return xaDwListItems(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			func() any { if (r == nil) { return acc }; return alCons(alCons(alHead(r), nil), acc) }(),
		)
	}
}

// Build a map of generic type parameter names from `(Name a ...)` header items `cdr-items`.
func xaDwTparamsMap(items any, m any) any {
	if (items == nil) {
		return m
	} else {
		return xaDwTparamsMap(alTail(items), alPut(m, alHead(alHead(items)), true))
	}
}

// Append untyped `(name . "val")` pairs for each `(sym . is-list-p)` item in `xs` onto `acc`.
func xaDwUntypedItems(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaDwUntypedItems(alTail(xs), alCons(alCons(alHead(alHead(xs)), "val"), acc))
	}
}

// Parse struct/variant field specs from `i` to `)` into ordered `(field-name . type-key)` pairs.
// Mirrors `xa-mac-field-texpr-p-in`: a sole parenthesized form `(a b ...)` is a single typed field only when
// its tail is empty or a refinement list and `b` is a list or recognized type name; otherwise it is a grouped
// untyped field list `(defstruct pt (x y))`. ADT variants (`data-p` non-nil) never use grouped lists.
func xaDwStructFieldSpecs(s any, i any, n any, dataP any, tnames any, aliases any, tpset any, pfx any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return reverse(acc)
	} else if (alAt(s, j) == 40) {
		nxt := xaDwSkipDatum(s, j, n, 0)
		more := func() any {
			k := xaDwSkipWs(s, nxt, n)
			return ((k < n) && (!(alAt(s, k) == 41)))
		}()
		items := xaDwListItems(s, alWrap((j + 1)), n, nil)
		nxs := alLen(items)
		tailOk := alOr(
			(nxs == 2),
			func() any {
				return alOr(
					alAnd((nxs == 3), func() any { return alTail(nth(2, items)) }),
					func() any {
						return ((nxs >= 3) && alEqual(alHead(nth(2, items)), ":where"))
					},
				)
			},
		)
		texprOk := alAnd(
			(nxs >= 2),
			func() any {
				return alOr(
					alTail(nth(1, items)),
					func() any {
						return xaDwTexprSymP(alHead(nth(1, items)), tnames, tpset, pfx)
					},
				)
			},
		)
		if (items == nil) {
			return xaDwStructFieldSpecs(s, nxt, n, dataP, tnames, aliases, tpset, pfx, acc)
		} else if alTruthy(dataP) {
			return xaDwStructFieldSpecs(
				s,
				nxt,
				n,
				dataP,
				tnames,
				aliases,
				tpset,
				pfx,
				alCons(alCons(alHead(nth(0, items)), "val"), acc),
			)
		} else if (alTruthy(more) || (!(acc == nil)) || (alTruthy(tailOk) && alTruthy(texprOk))) {
			return xaDwStructFieldSpecs(
				s,
				nxt,
				n,
				dataP,
				tnames,
				aliases,
				tpset,
				pfx,
				alCons(alCons(alHead(nth(0, items)), func() any { if pairp(alTail(items)) { return xaDwFieldTy(alHead(nth(1, items)), aliases, pfx) }; return "val" }()), acc),
			)
		} else {
			return xaDwStructFieldSpecs(
				s,
				nxt,
				n,
				dataP,
				tnames,
				aliases,
				tpset,
				pfx,
				xaDwUntypedItems(items, acc),
			)
		}
	} else {
		r := xaDwReadSym(s, j, n)
		return xaDwStructFieldSpecs(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			dataP,
			tnames,
			aliases,
			tpset,
			pfx,
			func() any { if (r == nil) { return acc }; return alCons(alCons(alHead(r), "val"), acc) }(),
		)
	}
}

// Convert `(fname . fty)` pairs into `#(fname fty byte-offset)` records starting at `off` (8-byte stride).
// When `force-val` is non-nil (boxed structs and ADTs), every field has type `"val"` (`aln_value`).
func xaDwMakeFieldRecs(fs any, off any, forceVal any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		fty := func() any { if alTruthy(forceVal) { return "val" }; return alTail(alHead(fs)) }()
		return xaDwMakeFieldRecs(
			alTail(fs),
			alWrap((off + 8)),
			forceVal,
			alCons([]any{alHead(alHead(fs)), fty, off}, acc),
		)
	}
}

// Collect compound struct specs for a `data` ADT's variants from `i` to `)`.
func xaDwDataStructSpecs(s any, i any, n any, pfx any, tnames any, aliases any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return acc
	} else if (alAt(s, j) == 40) {
		nxt := xaDwSkipDatum(s, j, n, 0)
		r := xaDwReadSym(s, alWrap((j + 1)), n)
		if (r == nil) {
			return xaDwDataStructSpecs(s, nxt, n, pfx, tnames, aliases, acc)
		} else {
			vn := alCat(pfx, alHead(r))
			fs := xaDwStructFieldSpecs(s, alTail(r), n, true, tnames, aliases, map[any]any{}, pfx, nil)
			frecs := alCons([]any{"_tag", "val", 16}, xaDwMakeFieldRecs(fs, 24, true, nil))
			bsz := alWrap((24 + alWrap((8 * alLen(fs)))))
			return xaDwDataStructSpecs(
				s,
				nxt,
				n,
				pfx,
				tnames,
				aliases,
				alCons([]any{vn, alCat("data-var:", stringDowncase(vn)), bsz, frecs}, acc),
			)
		}
	} else {
		return xaDwDataStructSpecs(s, xaDwSkipDatum(s, j, n, 0), n, pfx, tnames, aliases, acc)
	}
}

// Extract struct/ADT specs from one list form starting at `j` with head `hd` ending at `he`.
// Non-generic structs with 1..6 all-`i64` or all-`f64` fields (after resolving `(type ...)` aliases) use
// unboxed layout at offset 16; all other structs and ADTs use boxed `vec` layout at offset 24 (ADT `_tag` at 16).
func xaDwFormStructs(s any, n any, hd any, he any, pfx any, tnames any, aliases any, acc any) any {
	if (alEqual(hd, "struct") || alEqual(hd, "defstruct")) {
		k := xaDwSkipWs(s, he, n)
		isGen := ((k < n) && (alAt(s, k) == 40))
		nm := xaDwReadDefName(s, he, n)
		tpset := func() any { if alTruthy(isGen) { return xaDwTparamsMap(alTail(xaDwListItems(s, alWrap((k + 1)), n, nil)), map[any]any{}) }; return map[any]any{} }()
		after := xaDwSkipDatum(s, k, n, 0)
		if (nm == nil) {
			return acc
		} else {
			qn := alCat(pfx, nm)
			fs := xaDwStructFieldSpecs(s, after, n, nil, tnames, aliases, tpset, pfx, nil)
			nf := alLen(fs)
			isRaw := alAnd(
				(!alTruthy(isGen)),
				func() any {
					return alAnd(
						(nf >= 1),
						func() any {
							return alAnd(
								(nf <= 6),
								func() any {
									return alOr(xaDwAllFieldTyP(fs, "i64"), func() any { return xaDwAllFieldTyP(fs, "f64") })
								},
							)
						},
					)
				},
			)
			frecs := func() any { if alTruthy(isRaw) { return xaDwMakeFieldRecs(fs, 16, nil, nil) }; return xaDwMakeFieldRecs(fs, 24, true, nil) }()
			bsz := alWrap((func() any { if alTruthy(isRaw) { return 16 }; return 24 }() + alWrap((8 * nf))))
			return alCons([]any{qn, alCat("struct:", stringDowncase(qn)), bsz, frecs}, acc)
		}
	} else if alEqual(hd, "data") {
		k := xaDwSkipWs(s, he, n)
		nm := xaDwReadDefName(s, he, n)
		after := xaDwSkipDatum(s, k, n, 0)
		if (nm == nil) {
			return acc
		} else {
			qn := alCat(pfx, nm)
			base := []any{qn, alCat("struct:", stringDowncase(qn)), 24, []any{[]any{"_tag", "val", 16}}}
			return xaDwDataStructSpecs(s, after, n, pfx, tnames, aliases, alCons(base, acc))
		}
	} else {
		return acc
	}
}

// Record declared type names (`struct`/`defstruct`/`data`/`newtype`/`type`) and non-generic `(type Name Target)`
// aliases from one list form into `(tnames . aliases)`.
func xaDwTdeclForm(s any, n any, hd any, he any, pfx any, st any) any {
	if (alEqual(hd, "struct") ||
		alEqual(hd, "defstruct") ||
		alEqual(hd, "data") ||
		alEqual(hd, "newtype")) {
		nm := xaDwReadDefName(s, he, n)
		if (nm == nil) {
			return st
		} else {
			return alCons(alPut(alHead(st), alCat(pfx, nm), true), alTail(st))
		}
	} else if alEqual(hd, "type") {
		k := xaDwSkipWs(s, he, n)
		isGen := ((k < n) && (alAt(s, k) == 40))
		nm := xaDwReadDefName(s, he, n)
		if (nm == nil) {
			return st
		} else {
			qn := alCat(pfx, nm)
			tn1 := alPut(alHead(st), qn, true)
			after := xaDwSkipDatum(s, k, n, 0)
			tgt := func() any { if alTruthy(isGen) { return nil }; return xaDwReadDefName(s, after, n) }()
			return alCons(tn1, func() any { if stringp(tgt) { return alPut(alTail(st), qn, tgt) }; return alTail(st) }())
		}
	} else {
		return st
	}
}

// Scan `(module m ...)` body forms from `i` to `)` for type declarations and aliases into `(tnames . aliases)`.
func xaDwTdeclMod(s any, i any, n any, pfx any, st any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return st
	} else if (alAt(s, j) == 40) {
		h := xaDwReadSym(s, alWrap((j + 1)), n)
		return xaDwTdeclMod(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			pfx,
			func() any { if (h == nil) { return st }; return xaDwTdeclForm(s, n, alHead(h), alTail(h), pfx, st) }(),
		)
	} else {
		return xaDwTdeclMod(s, xaDwSkipDatum(s, j, n, 0), n, pfx, st)
	}
}

// Scan top-level forms of source text `s` from `i` for type declarations and aliases into `(tnames . aliases)`.
func xaDwTdeclTop(s any, i any, n any, st any) any {
	j := xaDwSkipWs(s, i, n)
	if (j >= n) {
		return st
	} else {
		e := xaDwSkipDatum(s, j, n, 0)
		h := func() any { if (alAt(s, j) == 40) { return xaDwReadSym(s, alWrap((j + 1)), n) }; return nil }()
		hd := func() any { if (h == nil) { return "" }; return alHead(h) }()
		if alEqual(hd, "module") {
			m := xaDwReadSym(s, alTail(h), n)
			return xaDwTdeclTop(
				s,
				e,
				n,
				func() any { if (m == nil) { return st }; return xaDwTdeclMod(s, alTail(m), n, alCat(alHead(m), "/"), st) }(),
			)
		} else if (h == nil) {
			return xaDwTdeclTop(s, e, n, st)
		} else {
			return xaDwTdeclTop(s, e, n, xaDwTdeclForm(s, n, hd, alTail(h), "", st))
		}
	}
}

// Scan `(module m ...)` body forms from `i` to `)` for `defstruct`/`struct`/`data` declarations.
func xaDwScanStructsMod(s any, i any, n any, pfx any, tnames any, aliases any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if ((j >= n) || (alAt(s, j) == 41)) {
		return acc
	} else if (alAt(s, j) == 40) {
		h := xaDwReadSym(s, alWrap((j + 1)), n)
		return xaDwScanStructsMod(
			s,
			xaDwSkipDatum(s, j, n, 0),
			n,
			pfx,
			tnames,
			aliases,
			func() any { if (h == nil) { return acc }; return xaDwFormStructs(s, n, alHead(h), alTail(h), pfx, tnames, aliases, acc) }(),
		)
	} else {
		return xaDwScanStructsMod(s, xaDwSkipDatum(s, j, n, 0), n, pfx, tnames, aliases, acc)
	}
}

// Scan top-level forms of source text `s` from `i` for `defstruct`/`struct`/`data` declarations.
func xaDwScanStructsTop(s any, i any, n any, tnames any, aliases any, acc any) any {
	j := xaDwSkipWs(s, i, n)
	if (j >= n) {
		return acc
	} else {
		e := xaDwSkipDatum(s, j, n, 0)
		h := func() any { if (alAt(s, j) == 40) { return xaDwReadSym(s, alWrap((j + 1)), n) }; return nil }()
		hd := func() any { if (h == nil) { return "" }; return alHead(h) }()
		if alEqual(hd, "module") {
			m := xaDwReadSym(s, alTail(h), n)
			return xaDwScanStructsTop(
				s,
				e,
				n,
				tnames,
				aliases,
				func() any { if (m == nil) { return acc }; return xaDwScanStructsMod(s, alTail(m), n, alCat(alHead(m), "/"), tnames, aliases, acc) }(),
			)
		} else if (h == nil) {
			return xaDwScanStructsTop(s, e, n, tnames, aliases, acc)
		} else {
			return xaDwScanStructsTop(
				s,
				e,
				n,
				tnames,
				aliases,
				xaDwFormStructs(s, n, hd, alTail(h), "", tnames, aliases, acc),
			)
		}
	}
}

// Read readable source files from `paths` into a forward list of texts.
// !caps: (!fs-ro !try)
func xaDwReadTexts(paths any, acc any) any {
	if (paths == nil) {
		return reverse(acc)
	} else {
		r := xaTry(
			func() any {
				return readFile(alHead(paths))
			},
		)
		txt := func() any { if (alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1))) { return alAt(r, 1) }; return nil }()
		return xaDwReadTexts(
			alTail(paths),
			func() any { if (txt == nil) { return acc }; return alCons(txt, acc) }(),
		)
	}
}

// Pass 1 over source texts `txts`: collect `(tnames . aliases)`.
func xaDwTdeclTexts(txts any, st any) any {
	if (txts == nil) {
		return st
	} else {
		txt := alHead(txts)
		n := alLen(txt)
		s0 := func() any { if ((n >= 2) && alTruthy(stringEqAt(txt, 0, "#!"))) { return xaStdTokComment(txt, 2, n) }; return 0 }()
		return xaDwTdeclTexts(alTail(txts), xaDwTdeclTop(txt, s0, n, st))
	}
}

// Pass 2 over source texts `txts`: collect reversed `#(name key byte-size fields)` struct/ADT specs.
func xaDwScanStructsTexts(txts any, tnames any, aliases any, acc any) any {
	if (txts == nil) {
		return acc
	} else {
		txt := alHead(txts)
		n := alLen(txt)
		s0 := func() any { if ((n >= 2) && alTruthy(stringEqAt(txt, 0, "#!"))) { return xaStdTokComment(txt, 2, n) }; return 0 }()
		return xaDwScanStructsTexts(
			alTail(txts),
			tnames,
			aliases,
			xaDwScanStructsTop(txt, s0, n, tnames, aliases, acc),
		)
	}
}

// Deduplicate reversed struct/ADT specs by key (later definition wins) and return in declaration order.
func xaDwDedupStructs(rev any, seen any, acc any) any {
	if (rev == nil) {
		return acc
	} else {
		sp := alHead(rev)
		k := alAt(sp, 1)
		if alHas(seen, k) {
			return xaDwDedupStructs(alTail(rev), seen, acc)
		} else {
			return xaDwDedupStructs(alTail(rev), alPut(seen, k, true), alCons(sp, acc))
		}
	}
}

// Scan all program source files `paths` for `defstruct`/`struct`/`data` specs (main source last so it wins).
// !caps: (!fs-ro !try)
func xaDwScanStructs(paths any) any {
	if (paths == nil) {
		return nil
	} else {
		ordered := append(alTail(paths), []any{alHead(paths)})
		txts := xaDwReadTexts(ordered, nil)
		td := xaDwTdeclTexts(txts, alCons(map[any]any{}, map[any]any{}))
		a2 := xaDwScanStructsTexts(txts, alHead(td), alTail(td), nil)
		return xaDwDedupStructs(a2, map[any]any{}, nil)
	}
}

// The abbreviation table (all string attributes use `DW_FORM_strp` = 14 into `.debug_str`):
// 1 CU, 2 subprogram (decl, no kids), 3 subprogram (no decl, no kids), 4 subprogram (decl, frame_base, kids),
// 5 formal_parameter (loclist), 6 formal_parameter (no loc), 7 base_type,
// 8 variable (loclist), 9 variable (exprloc), 10 abstract subprogram (DW_INL_inlined),
// 11 inlined_subroutine (no kids), 12 inlined_subroutine (with kids), 13 lexical_block (with kids),
// 14 structure_type (with member kids), 15 member, 16 pointer_type.
func xaDwAbbrev() any {
	return xaDwcBytes(
		reverse(
			[]any{
				1,
				17,
				1,
				37,
				14,
				19,
				5,
				3,
				14,
				27,
				14,
				17,
				1,
				85,
				23,
				16,
				23,
				0,
				0,
				2,
				46,
				0,
				3,
				14,
				58,
				15,
				59,
				15,
				17,
				1,
				18,
				6,
				0,
				0,
				3,
				46,
				0,
				3,
				14,
				17,
				1,
				18,
				6,
				0,
				0,
				4,
				46,
				1,
				3,
				14,
				58,
				15,
				59,
				15,
				17,
				1,
				18,
				6,
				64,
				24,
				0,
				0,
				5,
				5,
				0,
				3,
				14,
				73,
				19,
				2,
				23,
				0,
				0,
				6,
				5,
				0,
				3,
				14,
				73,
				19,
				0,
				0,
				7,
				36,
				0,
				3,
				14,
				62,
				11,
				11,
				11,
				0,
				0,
				8,
				52,
				0,
				3,
				14,
				58,
				15,
				59,
				15,
				73,
				19,
				2,
				23,
				0,
				0,
				9,
				52,
				0,
				3,
				14,
				58,
				15,
				59,
				15,
				73,
				19,
				2,
				24,
				0,
				0,
				10,
				46,
				0,
				3,
				14,
				58,
				15,
				59,
				15,
				32,
				11,
				0,
				0,
				11,
				29,
				0,
				49,
				19,
				17,
				1,
				18,
				6,
				88,
				15,
				89,
				15,
				0,
				0,
				12,
				29,
				1,
				49,
				19,
				17,
				1,
				18,
				6,
				88,
				15,
				89,
				15,
				0,
				0,
				13,
				11,
				1,
				17,
				1,
				18,
				6,
				0,
				0,
				14,
				19,
				1,
				3,
				14,
				11,
				15,
				0,
				0,
				15,
				13,
				0,
				3,
				14,
				73,
				19,
				56,
				15,
				0,
				0,
				16,
				15,
				0,
				11,
				11,
				73,
				19,
				0,
				0,
				0,
			},
		),
	)
}

// Emit one DWARF 4 base type (`DW_TAG_base_type`, abbrev 7) into `st`, returning `#(bytes st1 rels1)`.
func xaDwOneBaseType(name any, enc any, sz any, pos any, st any, elfRel any, rels any) any {
	sr := xaDwStrtabAdd(name, st)
	b := xaDwJoin([]any{xaDwU8(7), xaDwU32(alHead(sr)), xaDwU8(enc), xaDwU8(sz)})
	r1 := func() any { if alTruthy(elfRel) { return alCons([]any{alWrap((pos + 1)), 10, alSym("str"), alHead(sr)}, rels) }; return rels }()
	return []any{b, alTail(sr), r1}
}

// Emit the four Alien DWARF base types (`aln_value`, `i64`, `f64`, `b1`) starting at CU offset `off` (section
// offset `pos`): returns `#(bytes type-key->cu-offset-map st1 rels1)`.
func xaDwBaseTypesSt(off any, pos any, st any, elfRel any, rels any) any {
	r0 := xaDwOneBaseType("aln_value", 5, 8, pos, st, elfRel, rels)
	o1 := alWrap((off + 7))
	p1 := alWrap((pos + 7))
	r1 := xaDwOneBaseType("i64", 5, 8, p1, alAt(r0, 1), elfRel, alAt(r0, 2))
	o2 := alWrap((o1 + 7))
	p2 := alWrap((p1 + 7))
	r2 := xaDwOneBaseType("f64", 4, 8, p2, alAt(r1, 1), elfRel, alAt(r1, 2))
	o3 := alWrap((o2 + 7))
	p3 := alWrap((p2 + 7))
	r3 := xaDwOneBaseType("b1", 2, 1, p3, alAt(r2, 1), elfRel, alAt(r2, 2))
	tm := alPut(alPut(alPut(alPut(map[any]any{}, "val", off), "i64", o1), "f64", o2), "b1", o3)
	return []any{
		xaDwJoin([]any{alAt(r0, 0), alAt(r1, 0), alAt(r2, 0), alAt(r3, 0)}),
		tm,
		alAt(r3, 1),
		alAt(r3, 2),
	}
}

// Emit `DW_TAG_member` DIEs (abbrev 15) for struct fields `fs` at section offset `pos`, returning `#(bytes st1 rels1)`.
func xaDwStructMembers(fs any, tyMap any, pos any, st any, elfRel any, rels any, parts any) any {
	if (fs == nil) {
		return []any{xaDwJoin(reverse(parts)), st, rels}
	} else {
		f := alHead(fs)
		sr := xaDwStrtabAdd(alAt(f, 0), st)
		t0 := alGet(tyMap, alAt(f, 1))
		ty := func() any { if numberp(t0) { return t0 }; return alGet(tyMap, "val") }()
		die := xaDwJoin([]any{xaDwU8(15), xaDwU32(alHead(sr)), xaDwU32(ty), xaDwUleb(alAt(f, 2))})
		r1 := func() any { if alTruthy(elfRel) { return alCons([]any{alWrap((pos + 1)), 10, alSym("str"), alHead(sr)}, rels) }; return rels }()
		return xaDwStructMembers(
			alTail(fs),
			tyMap,
			alWrap((pos + alLen(die))),
			alTail(sr),
			elfRel,
			r1,
			alCons(die, parts),
		)
	}
}

// Emit `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs for struct/ADT specs `specs`
// starting at CU offset `off` (section offset `pos`), updating `ty-map` with `key -> ptr-die-off`.
// Returns `#(bytes ty-map1 st1 rels1)`.
func xaDwStructTypesSt(specs any, tyMap any, off any, pos any, ptrSz any, st any, elfRel any, rels any, parts any) any {
	if (specs == nil) {
		return []any{xaDwJoin(reverse(parts)), tyMap, st, rels}
	} else {
		sp := alHead(specs)
		sr := xaDwStrtabAdd(alAt(sp, 0), st)
		head := xaDwJoin([]any{xaDwU8(14), xaDwU32(alHead(sr)), xaDwUleb(alAt(sp, 2))})
		r1 := func() any { if alTruthy(elfRel) { return alCons([]any{alWrap((pos + 1)), 10, alSym("str"), alHead(sr)}, rels) }; return rels }()
		mr := xaDwStructMembers(alAt(sp, 3), tyMap, alWrap((pos + alLen(head))), alTail(sr), elfRel, r1, nil)
		sdie := xaDwJoin([]any{head, alAt(mr, 0), xaDwU8(0)})
		slen := alLen(sdie)
		poff := alWrap((off + slen))
		pdie := xaDwJoin([]any{xaDwU8(16), xaDwU8(ptrSz), xaDwU32(off)})
		tlen := alWrap((slen + alLen(pdie)))
		tm1 := alPut(tyMap, alAt(sp, 1), poff)
		return xaDwStructTypesSt(
			alTail(specs),
			tm1,
			alWrap((off + tlen)),
			alWrap((pos + tlen)),
			ptrSz,
			alAt(mr, 1),
			elfRel,
			alAt(mr, 2),
			alCons(pdie, alCons(sdie, parts)),
		)
	}
}

// Collect all distinct callee names from an inline node list (using mutual helper for nested children).
func xaDwCollectInlCalleesKids(kids any, seen any, acc any) any {
	if (kids == nil) {
		return alCons(seen, acc)
	} else {
		return xaDwCollectInlCallees(kids, seen, acc)
	}
}

// Collect all distinct callee names referenced by inline span nodes `nodes`.
func xaDwCollectInlCallees(nodes any, seen any, acc any) any {
	if (nodes == nil) {
		return alCons(seen, acc)
	} else {
		nd := alHead(nodes)
		nm := alAt(nd, 0)
		s1 := func() any { if alHas(seen, nm) { return seen }; return alPut(seen, nm, true) }()
		a1 := func() any { if alHas(seen, nm) { return acc }; return alCons(nm, acc) }()
		kr := xaDwCollectInlCalleesKids(alAt(nd, 5), s1, a1)
		return xaDwCollectInlCallees(alTail(nodes), alHead(kr), alTail(kr))
	}
}

// Collect all distinct callee names across all functions in `inl-spans` (`fn-start -> node-list`).
func xaDwAllInlCallees(ks any, inlSpans any, seen any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		r := xaDwCollectInlCallees(alGet(inlSpans, alHead(ks)), seen, acc)
		return xaDwAllInlCallees(alTail(ks), inlSpans, alHead(r), alTail(r))
	}
}

// Emit abstract `DW_TAG_subprogram` DIEs (abbrev 10, `DW_INL_inlined`) for `callees` starting at CU offset `off`
// (section offset `pos`): returns `#(bytes callee-name->cu-offset-map st1 rels1)`.
func xaDwAbstractSubsSt(callees any, lmap any, off any, pos any, st any, elfRel any, rels any, parts any, m any) any {
	if (callees == nil) {
		return []any{xaDwJoin(reverse(parts)), m, st, rels}
	} else {
		nm := alHead(callees)
		fl := func() any { if mapp(lmap) { return xaDwGet2(lmap, nm, xaDwLineKey(nm)) }; return nil }()
		file := func() any { if pairp(fl) { return alHead(fl) }; return 1 }()
		line := func() any { if pairp(fl) { return alTail(fl) }; return 1 }()
		sr := xaDwStrtabAdd(nm, st)
		die := xaDwJoin([]any{xaDwU8(10), xaDwU32(alHead(sr)), xaDwUleb(file), xaDwUleb(line), xaDwU8(1)})
		r1 := func() any { if alTruthy(elfRel) { return alCons([]any{alWrap((pos + 1)), 10, alSym("str"), alHead(sr)}, rels) }; return rels }()
		dlen := alLen(die)
		return xaDwAbstractSubsSt(
			alTail(callees),
			lmap,
			alWrap((off + dlen)),
			alWrap((pos + dlen)),
			alTail(sr),
			elfRel,
			r1,
			alCons(die, parts),
			alPut(m, nm, off),
		)
	}
}

// Resolve a parameter entry `(list name loc-off ty-key)` or legacy `(name . loc-off)` into its CU type offset.
func xaDwParamTy(p any, tyMap any) any {
	tk := func() any { if (pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return nth(2, p) }; return "val" }()
	hit := alGet(tyMap, tk)
	if numberp(hit) {
		return hit
	} else {
		return alGet(tyMap, "val")
	}
}

// Extract the optional `.debug_loc` offset from a parameter entry `(list name loc-off ty-key)` or `(name . loc-off)`.
func xaDwParamLoc(p any) any {
	if pairp(alTail(p)) {
		return nth(1, p)
	} else {
		return alTail(p)
	}
}

// DIEs of parameter entries `ps`, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
func xaDwParamDies(ps any, tyMap any, st any, acc any) any {
	if (ps == nil) {
		return alCons(xaDwJoin(reverse(acc)), st)
	} else {
		p := alHead(ps)
		sr := xaDwStrtabAdd(alHead(p), st)
		ty := xaDwParamTy(p, tyMap)
		lo := xaDwParamLoc(p)
		return xaDwParamDies(
			alTail(ps),
			tyMap,
			alTail(sr),
			alCons(func() any { if (lo == nil) { return xaDwJoin([]any{xaDwU8(6), xaDwU32(alHead(sr)), xaDwU32(ty)}) }; return xaDwJoin([]any{xaDwU8(5), xaDwU32(alHead(sr)), xaDwU32(ty), xaDwU32(lo)}) }(), acc),
		)
	}
}

// DIEs of local variable entries `vs`, wrapping shadowed inner bindings in `DW_TAG_lexical_block` (abbrev 13),
// threading `.debug_str` builder `st`; returns `(bytes . st1)`.
func xaDwVarDies(vs any, tyMap any, st any, acc any) any {
	if (vs == nil) {
		return alCons(xaDwJoin(reverse(acc)), st)
	} else {
		v := alHead(vs)
		sr := xaDwStrtabAdd(alAt(v, 0), st)
		ty0 := alGet(tyMap, alAt(v, 3))
		ty := func() any { if numberp(ty0) { return ty0 }; return alGet(tyMap, "val") }()
		file := func() any { if (alAt(v, 1) > 0) { return alAt(v, 1) }; return 1 }()
		line := func() any { if (alAt(v, 2) > 0) { return alAt(v, 2) }; return 1 }()
		expr := alAt(v, 5)
		vdie := func() any {
			if stringp(expr) {
				return xaDwJoin(
					[]any{
						xaDwU8(9),
						xaDwU32(alHead(sr)),
						xaDwUleb(file),
						xaDwUleb(line),
						xaDwU32(ty),
						xaDwUleb(alLen(expr)),
						expr,
					},
				)
			} else {
				return xaDwJoin(
					[]any{
						xaDwU8(8),
						xaDwU32(alHead(sr)),
						xaDwUleb(file),
						xaDwUleb(line),
						xaDwU32(ty),
						xaDwU32(alAt(v, 4)),
					},
				)
			}
		}()
		die := func() any {
			if ((alLen(v) > 8) && alTruthy(alAt(v, 6))) {
				return xaDwJoin(
					[]any{
						xaDwU8(13),
						xaDwU64(alAt(v, 7)),
						xaDwU32(alWrap((alAt(v, 8) - alAt(v, 7)))),
						vdie,
						xaDwU8(0),
					},
				)
			} else {
				return vdie
			}
		}()
		return xaDwVarDies(alTail(vs), tyMap, alTail(sr), alCons(die, acc))
	}
}

// Mutual helper for nested `DW_TAG_inlined_subroutine` children.
func xaDwInlDiesKids(kids any, absMap any) any {
	return xaDwInlDies(kids, absMap, nil)
}

// DIEs of `DW_TAG_inlined_subroutine` nodes `#(callee call-file call-line lo hi kids)`.
func xaDwInlDies(nodes any, absMap any, acc any) any {
	if (nodes == nil) {
		return xaDwJoin(reverse(acc))
	} else {
		nd := alHead(nodes)
		aoff := alGet(absMap, alAt(nd, 0))
		kids := alAt(nd, 5)
		cf := func() any { if (alAt(nd, 1) > 0) { return alAt(nd, 1) }; return 1 }()
		cl := func() any { if (alAt(nd, 2) > 0) { return alAt(nd, 2) }; return 1 }()
		lo := alAt(nd, 3)
		hi := alAt(nd, 4)
		if ((!numberp(aoff)) || (lo >= hi)) {
			return xaDwInlDies(alTail(nodes), absMap, acc)
		} else {
			return xaDwInlDies(
				alTail(nodes),
				absMap,
				alCons(func() any {
					if (kids == nil) {
						return xaDwJoin(
							[]any{
								xaDwU8(11),
								xaDwU32(aoff),
								xaDwU64(lo),
								xaDwU32(alWrap((hi - lo))),
								xaDwUleb(cf),
								xaDwUleb(cl),
							},
						)
					} else {
						return xaDwJoin(
							[]any{
								xaDwU8(12),
								xaDwU32(aoff),
								xaDwU64(lo),
								xaDwU32(alWrap((hi - lo))),
								xaDwUleb(cf),
								xaDwUleb(cl),
								xaDwInlDiesKids(kids, absMap),
								xaDwU8(0),
							},
						)
					}
				}(), acc),
			)
		}
	}
}

// DIE bytes of one function record without children, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
func xaDwSubprogramDie(f any, st any) any {
	sr := xaDwStrtabAdd(alAt(f, 2), st)
	return alCons(func() any {
		if (alAt(f, 5) > 0) {
			return xaDwJoin(
				[]any{
					xaDwU8(2),
					xaDwU32(alHead(sr)),
					xaDwUleb(alAt(f, 4)),
					xaDwUleb(alAt(f, 5)),
					xaDwU64(alAt(f, 0)),
					xaDwU32(alWrap((alAt(f, 1) - alAt(f, 0)))),
				},
			)
		} else {
			return xaDwJoin(
				[]any{
					xaDwU8(3),
					xaDwU32(alHead(sr)),
					xaDwU64(alAt(f, 0)),
					xaDwU32(alWrap((alAt(f, 1) - alAt(f, 0)))),
				},
			)
		}
	}(), alTail(sr))
}

// Collect top-level `(lo . hi)` PC intervals of inline nodes `inls`.
func xaDwInlRanges(inls any, acc any) any {
	if (inls == nil) {
		return acc
	} else {
		nd := alHead(inls)
		return xaDwInlRanges(alTail(inls), alCons(alCons(alAt(nd, 3), alAt(nd, 4)), acc))
	}
}

// True when `[s, e)` overlaps any `(lo . hi)` interval in `rs`.
func xaDwRangeOverlapsP(s any, e any, rs any) any {
	if (rs == nil) {
		return nil
	} else if ((s < alTail(alHead(rs))) && (e > alHead(alHead(rs)))) {
		return true
	} else {
		return xaDwRangeOverlapsP(s, e, alTail(rs))
	}
}

// Clear `block-p` on any shadowed local variable whose `[saddr, eaddr)` overlaps an inline range or an earlier
// lexical block in the same subprogram so sibling DWARF scope ranges are strictly disjoint.
func xaDwFilterVarBlocks(vs any, used any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else {
		v := alHead(vs)
		if ((alLen(v) > 8) && alTruthy(alAt(v, 6))) {
			s := alAt(v, 7)
			e := alAt(v, 8)
			if alTruthy(xaDwRangeOverlapsP(s, e, used)) {
				return xaDwFilterVarBlocks(
					alTail(vs),
					used,
					alCons([]any{alAt(v, 0), alAt(v, 1), alAt(v, 2), alAt(v, 3), alAt(v, 4), alAt(v, 5), nil, s, e}, acc),
				)
			} else {
				return xaDwFilterVarBlocks(alTail(vs), alCons(alCons(s, e), used), alCons(v, acc))
			}
		} else {
			return xaDwFilterVarBlocks(alTail(vs), used, alCons(v, acc))
		}
	}
}

// DIE of a function record with children (`ps`, `vs`, `inls`), threading `.debug_str` builder `st`: `(bytes . st1)`.
func xaDwSubprogramDieKids(f any, ps any, vs any, inls any, tyMap any, absMap any, st any) any {
	vs1 := func() any { if (vs == nil) { return nil }; return xaDwFilterVarBlocks(vs, xaDwInlRanges(inls, nil), nil) }()
	sr := xaDwStrtabAdd(alAt(f, 2), st)
	pr := func() any { if (ps == nil) { return alCons("", alTail(sr)) }; return xaDwParamDies(ps, tyMap, alTail(sr), nil) }()
	vr := func() any { if (vs1 == nil) { return alCons("", alTail(pr)) }; return xaDwVarDies(vs1, tyMap, alTail(pr), nil) }()
	return alCons(xaDwJoin(
		[]any{
			xaDwU8(4),
			xaDwU32(alHead(sr)),
			xaDwUleb(alAt(f, 4)),
			xaDwUleb(alAt(f, 5)),
			xaDwU64(alAt(f, 0)),
			xaDwU32(alWrap((alAt(f, 1) - alAt(f, 0)))),
			xaDwU8(1),
			xaDwU8(156),
			alHead(pr),
			alHead(vr),
			func() any { if (inls == nil) { return "" }; return xaDwInlDies(inls, absMap, nil) }(),
			xaDwU8(0),
		},
	), alTail(vr))
}

// DIE byte strings of the function records, threading `.debug_str` builder `st`: `(bytes-list . st1)`.
func xaDwSubprogramDies(fs any, pm any, vm any, inlm any, tyMap any, absMap any, st any, acc any) any {
	if (fs == nil) {
		return alCons(reverse(acc), st)
	} else {
		f := alHead(fs)
		hasLine := (alAt(f, 5) > 0)
		ps := func() any { if (alTruthy(hasLine) && mapp(pm)) { return alGet(pm, alAt(f, 0)) }; return nil }()
		vs := func() any { if (alTruthy(hasLine) && mapp(vm)) { return alGet(vm, alAt(f, 0)) }; return nil }()
		inls := func() any { if (alTruthy(hasLine) && mapp(inlm)) { return alGet(inlm, alAt(f, 0)) }; return nil }()
		r := func() any { if ((ps == nil) && (vs == nil) && (inls == nil)) { return xaDwSubprogramDie(f, st) }; return xaDwSubprogramDieKids(f, ps, vs, inls, tyMap, absMap, st) }()
		return xaDwSubprogramDies(alTail(fs), pm, vm, inlm, tyMap, absMap, alTail(r), alCons(alHead(r), acc))
	}
}

// One compile unit of `.debug_info` threading `.debug_str` builder `st`: returns `(bytes . st1)`.
// `extra` is `#(pm vm inlm lmap loc-bytes structs)` (or nil for runtime CU).
func xaDwCuInfo(fs any, name any, compDir any, rangesOff any, lineOff any, extra any, st any) any {
	sp0 := xaDwStrtabAdd(xaDwProducer(), st)
	sp1 := xaDwStrtabAdd(name, alTail(sp0))
	sp2 := xaDwStrtabAdd(compDir, alTail(sp1))
	cu := xaDwJoin(
		[]any{
			xaDwU8(1),
			xaDwU32(alHead(sp0)),
			xaDwU16(xaDwLang()),
			xaDwU32(alHead(sp1)),
			xaDwU32(alHead(sp2)),
			xaDwU64(0),
			xaDwU32(rangesOff),
			xaDwU32(lineOff),
		},
	)
	pm := func() any { if vecp(extra) { return alAt(extra, 0) }; return nil }()
	vm := func() any { if vecp(extra) { return alAt(extra, 1) }; return nil }()
	inlm := func() any { if vecp(extra) { return alAt(extra, 2) }; return nil }()
	lmap := func() any { if vecp(extra) { return alAt(extra, 3) }; return nil }()
	structs := func() any { if (vecp(extra) && (alLen(extra) > 5)) { return alAt(extra, 5) }; return nil }()
	off0 := alWrap((11 + alLen(cu)))
	needBt := ((!(structs == nil)) || (mapp(pm) && (alLen(pm) > 0)) || (mapp(vm) && (alLen(vm) > 0)))
	bt := func() any { if alTruthy(needBt) { return xaDwBaseTypesSt(off0, 0, alTail(sp2), nil, nil) }; return []any{"", map[any]any{}, alTail(sp2), nil} }()
	off1 := alWrap((off0 + alLen(alAt(bt, 0))))
	stTy := func() any { if (structs == nil) { return []any{"", alAt(bt, 1), alAt(bt, 2), nil} }; return xaDwStructTypesSt(structs, alAt(bt, 1), off1, 0, 8, alAt(bt, 2), nil, nil, nil) }()
	off2 := alWrap((off1 + alLen(alAt(stTy, 0))))
	callees := func() any { if (mapp(inlm) && (alLen(inlm) > 0)) { return xaDwAllInlCallees(xaDwcIsort(mapKeys(inlm)), inlm, map[any]any{}, nil) }; return nil }()
	ab := func() any { if (callees == nil) { return []any{"", map[any]any{}, alAt(stTy, 2), nil} }; return xaDwAbstractSubsSt(callees, lmap, off2, 0, alAt(stTy, 2), nil, nil, nil, map[any]any{}) }()
	sr := xaDwSubprogramDies(fs, pm, vm, inlm, alAt(stTy, 1), alAt(ab, 1), alAt(ab, 2), nil)
	body := xaDwJoin(alCons(cu, alCons(alAt(bt, 0), alCons(alAt(stTy, 0), alCons(alAt(ab, 0), append(alHead(sr), []any{xaDwU8(0)}))))))
	hdr := xaDwJoin([]any{xaDwU16(4), xaDwU32(0), xaDwU8(8)})
	return alCons(xaDwJoin([]any{xaDwU32(alWrap((alLen(hdr) + alLen(body)))), hdr, body}), alTail(sr))
}

// Maximal contiguous runs `(start . end)` of the records `fs` (ascending), keeping only those passing `keep`
// (0 = all, 1 = with a known line).
func xaDwRuns(fs any, keep any, cur any, acc any) any {
	if (fs == nil) {
		return reverse(func() any { if (cur == nil) { return acc }; return alCons(cur, acc) }())
	} else if ((keep == 1) && (alAt(alHead(fs), 5) == 0)) {
		return xaDwRuns(
			alTail(fs),
			keep,
			nil,
			func() any { if (cur == nil) { return acc }; return alCons(cur, acc) }(),
		)
	} else if (pairp(cur) && (alTail(cur) == alAt(alHead(fs), 0))) {
		return xaDwRuns(alTail(fs), keep, alCons(alHead(cur), alAt(alHead(fs), 1)), acc)
	} else {
		return xaDwRuns(
			alTail(fs),
			keep,
			alCons(alAt(alHead(fs), 0), alAt(alHead(fs), 1)),
			func() any { if (cur == nil) { return acc }; return alCons(cur, acc) }(),
		)
	}
}

// One `.debug_ranges` list: the CU's address ranges (absolute, base 0) and the end-of-list entry.
func xaDwRanges(runs any, acc any) any {
	if (runs == nil) {
		return xaDwJoin(reverse(alCons(xaDwU64(0), alCons(xaDwU64(0), acc))))
	} else {
		return xaDwRanges(
			alTail(runs),
			alCons(xaDwU64(alTail(alHead(runs))), alCons(xaDwU64(alHead(alHead(runs))), acc)),
		)
	}
}

// One `.debug_aranges` set for the CU at `.debug_info` offset `cu-off` (header padded to 16 bytes), its
// `(address, length)` tuples and the terminator.
func xaDwAranges(runs any, cuOff any) any {
	tuples := xaDwArangesTuples(runs, nil)
	body := xaDwJoin(
		[]any{
			xaDwU16(2),
			xaDwU32(cuOff),
			xaDwU8(8),
			xaDwU8(0),
			xaDwU32(0),
			tuples,
			xaDwU64(0),
			xaDwU64(0),
		},
	)
	return alCat(xaDwU32(alLen(body)), body)
}

// `(address, length)` tuple bytes of the runs.
func xaDwArangesTuples(runs any, acc any) any {
	if (runs == nil) {
		return xaDwJoin(reverse(acc))
	} else {
		return xaDwArangesTuples(
			alTail(runs),
			alCons(alCat(xaDwU64(alHead(alHead(runs))), xaDwU64(alWrap((alTail(alHead(runs)) - alHead(alHead(runs)))))), acc),
		)
	}
}

// Bytes closing the current line sequence `st` (`(addr file line end)`): advance to its end, end_sequence.
func xaDwLineClose(st any) any {
	return xaDwJoin([]any{xaDwU8(2), xaDwUleb(alWrap((nth(3, st) - alHead(st)))), xaDwU8(0), xaDwUleb(1), xaDwU8(1)})
}

// Bytes of a row at `addr` for `file`:`line` given the open sequence `st` (nil to start one there).
func xaDwLineRowAt(addr any, file any, line any, st any) any {
	file0 := func() any { if (st == nil) { return 1 }; return nth(1, st) }()
	line0 := func() any { if (st == nil) { return 1 }; return nth(2, st) }()
	return xaDwJoin(
		[]any{
			func() any { if (st == nil) { return xaDwJoin([]any{xaDwU8(0), xaDwUleb(9), xaDwU8(2), xaDwU64(addr)}) }; return alCat(xaDwU8(2), xaDwUleb(alWrap((addr - alHead(st))))) }(),
			func() any { if (file0 == file) { return "" }; return alCat(xaDwU8(4), xaDwUleb(file)) }(),
			func() any { if (line0 == line) { return "" }; return alCat(xaDwU8(3), xaDwSleb(alWrap((line - line0)))) }(),
			xaDwU8(1),
		},
	)
}

// Bytes of the row for record `f` given the open sequence `st` (nil to start one at `f`).
func xaDwLineRow(f any, st any) any {
	return xaDwLineRowAt(alAt(f, 0), alAt(f, 4), alAt(f, 5), st)
}

// Statement rows `ss` (ascending `(addr . src)`) from the first one at or after `lo`.
func xaDwRowsFrom(ss any, lo any) any {
	if (pairp(ss) && (alHead(alHead(ss)) < lo)) {
		return xaDwRowsFrom(alTail(ss), lo)
	} else {
		return ss
	}
}

// Emit the statement rows of `ss` below `end` into the open sequence `st` (one row wherever the position moves to
// another line); returns `(remaining-rows st acc)`.
func xaDwStmtRows(ss any, end any, st any, acc any) any {
	if ((ss == nil) || (alHead(alHead(ss)) >= end)) {
		return []any{ss, st, acc}
	} else {
		a := alHead(alHead(ss))
		file := xaDwsSrcFile(alTail(alHead(ss)))
		line := xaDwsSrcLine(alTail(alHead(ss)))
		if ((a <= alHead(st)) || ((file == nth(1, st)) && (line == nth(2, st)))) {
			return xaDwStmtRows(alTail(ss), end, st, acc)
		} else {
			return xaDwStmtRows(
				alTail(ss),
				end,
				[]any{a, file, line, nth(3, st)},
				alCons(xaDwLineRowAt(a, file, line, st), acc),
			)
		}
	}
}

// Line-program rows for the records `fs` (ascending) and statement rows `ss`: one sequence per contiguous run of
// records with a known line, each record's definition row followed by its statement rows. `st` is nil outside a
// sequence, else `(addr file line end)`; returns the reversed list of byte strings.
func xaDwLineRows(fs any, ss any, st any, acc any) any {
	if ((fs == nil) && (st == nil)) {
		return acc
	} else if ((fs == nil) ||
		(alAt(alHead(fs), 5) == 0) ||
		(pairp(st) && (!(nth(3, st) == alAt(alHead(fs), 0))))) {
		if (st == nil) {
			return xaDwLineRows(alTail(fs), ss, nil, acc)
		} else {
			return xaDwLineRows(fs, ss, nil, alCons(xaDwLineClose(st), acc))
		}
	} else {
		f := alHead(fs)
		st1 := []any{alAt(f, 0), alAt(f, 4), alAt(f, 5), alAt(f, 1)}
		r := xaDwStmtRows(
			xaDwRowsFrom(ss, alWrap((alAt(f, 0) + 1))),
			alAt(f, 1),
			st1,
			alCons(xaDwLineRow(f, st), acc),
		)
		return xaDwLineRows(alTail(fs), alHead(r), alHead(alTail(r)), nth(2, r))
	}
}

// File-name entries of a line-program header (directory 0 = the compilation directory).
func xaDwLineFiles(paths any, acc any) any {
	if (paths == nil) {
		return xaDwJoin(reverse(alCons(xaDwU8(0), acc)))
	} else {
		return xaDwLineFiles(
			alTail(paths),
			alCons(xaDwJoin([]any{xaDwCstr(alHead(paths)), xaDwUleb(0), xaDwUleb(0), xaDwUleb(0)}), acc),
		)
	}
}

// One `.debug_line` program (version 4): header with line base -5, line range 14, opcode base 13, no include
// directories and the source files `paths`, then the rows of `fs` and the statement rows `ss`.
func xaDwLine(fs any, paths any, ss any) any {
	fixed := xaDwcBytes(reverse([]any{1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0}))
	hrest := alCat(fixed, xaDwLineFiles(paths, nil))
	prog := xaDwJoin(reverse(xaDwLineRows(fs, ss, nil, nil)))
	afterLen := xaDwJoin([]any{xaDwU16(4), xaDwU32(alLen(hrest)), hrest, prog})
	return alCat(xaDwU32(alLen(afterLen)), afterLen)
}

// The DWARF sections for the program CU (records `ufs`, statement rows `uss`, extra `#(pm vm inlm lmap loc-bytes structs)`
// or nil, displayed sources `usrcs`, directory `comp-dir`) and the runtime CU (records `rfs`, displayed sources
// `rsrcs`, directory `rt-comp-dir`): `#(info line ranges aranges loc str)`.
func xaDwDebugSections(ufs any, uss any, uext any, usrcs any, rfs any, rsrcs any, compDir any, rtCompDir any) any {
	l1 := xaDwLine(ufs, usrcs, uss)
	l2 := xaDwLine(rfs, rsrcs, nil)
	uRuns := xaDwRuns(ufs, 0, nil, nil)
	rRuns := xaDwRuns(rfs, 0, nil, nil)
	rg1 := xaDwRanges(uRuns, nil)
	i1r := xaDwCuInfo(
		ufs,
		func() any { if (usrcs == nil) { return "<unknown>" }; return alHead(usrcs) }(),
		compDir,
		0,
		0,
		uext,
		xaDwStrtabNew(),
	)
	i1 := alHead(i1r)
	i2r := xaDwCuInfo(rfs, "<alien-runtime>", rtCompDir, alLen(rg1), alLen(l1), nil, alTail(i1r))
	i2 := alHead(i2r)
	return []any{
		alCat(i1, i2),
		alCat(l1, l2),
		alCat(rg1, xaDwRanges(rRuns, nil)),
		alCat(xaDwAranges(uRuns, 0), xaDwAranges(rRuns, alLen(i1))),
		func() any { if vecp(uext) { return alAt(uext, 4) }; return "" }(),
		xaDwStrtabBytes(alTail(i2r)),
	}
}

// Section record constructor.
func xaDwSec(name any, type_ any, flags any, addr any, off any, size any, link any, info any, align any, entsize any, data any) any {
	return []any{name, type_, flags, addr, off, size, link, info, align, entsize, data}
}

// `.shstrtab` bytes and the name offset of each section, in order: `(bytes . offsets)`.
func xaDwShstrtab(secs any, pos any, parts any, offs any) any {
	if (secs == nil) {
		return alCons(xaDwJoin(reverse(parts)), reverse(offs))
	} else {
		nm := xaDwCstr(alAt(alHead(secs), 0))
		return xaDwShstrtab(alTail(secs), alWrap((pos + alLen(nm))), alCons(nm, parts), alCons(pos, offs))
	}
}

// One 64-byte section header.
func xaDwShdr(sec any, nameOff any) any {
	return xaDwJoin(
		[]any{
			xaDwU32(nameOff),
			xaDwU32(alAt(sec, 1)),
			xaDwU64(alAt(sec, 2)),
			xaDwU64(alAt(sec, 3)),
			xaDwU64(alAt(sec, 4)),
			xaDwU64(alAt(sec, 5)),
			xaDwU32(alAt(sec, 6)),
			xaDwU32(alAt(sec, 7)),
			xaDwU64(alAt(sec, 8)),
			xaDwU64(alAt(sec, 9)),
		},
	)
}

// Place the data of appended sections from file offset `pos`: returns `(blob . placed-secs)` where blob is the
// padded bytes to append and every appended section has its final offset and size.
func xaDwPlace(secs any, pos any, parts any, acc any) any {
	if (secs == nil) {
		return alCons(xaDwJoin(reverse(parts)), reverse(acc))
	} else {
		s := alHead(secs)
		if (alAt(s, 10) == nil) {
			return xaDwPlace(alTail(secs), pos, parts, alCons(s, acc))
		} else {
			pad := xaDwPad(pos, alAt(s, 8))
			off := alWrap((pos + alLen(pad)))
			d := alAt(s, 10)
			return xaDwPlace(
				alTail(secs),
				alWrap((off + alLen(d))),
				alCons(d, alCons(pad, parts)),
				alCons(xaDwSec(
					alAt(s, 0),
					alAt(s, 1),
					alAt(s, 2),
					alAt(s, 3),
					off,
					alLen(d),
					alAt(s, 6),
					alAt(s, 7),
					alAt(s, 8),
					alAt(s, 9),
					nil,
				), acc),
			)
		}
	}
}

// Section header table bytes for placed sections with their `.shstrtab` name offsets.
func xaDwShdrs(secs any, offs any, acc any) any {
	if (secs == nil) {
		return xaDwJoin(reverse(acc))
	} else {
		return xaDwShdrs(alTail(secs), alTail(offs), alCons(xaDwShdr(alHead(secs), alHead(offs)), acc))
	}
}

// `.symtab` and `.strtab` for local function symbols `(name addr size)` in section `shndx`: `(symtab . strtab)`.
func xaDwSymtab(syms any, shndx any, pos any, sparts any, nparts any) any {
	if (syms == nil) {
		return alCons(xaDwJoin(reverse(sparts)), xaDwJoin(reverse(nparts)))
	} else {
		s := alHead(syms)
		nm := xaDwCstr(nth(0, s))
		ent := xaDwJoin(
			[]any{
				xaDwU32(pos),
				xaDwU8(2),
				xaDwU8(0),
				xaDwU16(shndx),
				xaDwU64(nth(1, s)),
				xaDwU64(nth(2, s)),
			},
		)
		return xaDwSymtab(
			alTail(syms),
			shndx,
			alWrap((pos + alLen(nm))),
			alCons(ent, sparts),
			alCons(nm, nparts),
		)
	}
}

// Function symbols of the records: one per label (aliases share an address), user functions named by source name.
func xaDwFnSyms(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		return xaDwFnSyms(
			alTail(fs),
			func() any { if alTruthy(alAt(f, 3)) { return alCons([]any{alAt(f, 2), alAt(f, 0), alWrap((alAt(f, 1) - alAt(f, 0)))}, acc) }; return xaDwLabelSyms(alAt(f, 7), alAt(f, 0), alWrap((alAt(f, 1) - alAt(f, 0))), acc) }(),
		)
	}
}

// One symbol per label of a non-user function.
func xaDwLabelSyms(lbls any, addr any, size any, acc any) any {
	if (lbls == nil) {
		return acc
	} else {
		return xaDwLabelSyms(alTail(lbls), addr, size, alCons([]any{alHead(lbls), addr, size}, acc))
	}
}

// Patch the section-table fields of the ELF header of `img` (e_shoff, e_shentsize 64, e_shnum, e_shstrndx).
func xaDwPatchEhdr(img any, shoff any, shnum any, shstrndx any) any {
	return xaDwJoin(
		[]any{
			alSub(img, 0, 40),
			xaDwU64(shoff),
			alSub(img, 48, 58),
			xaDwU16(64),
			xaDwU16(shnum),
			xaDwU16(shstrndx),
			alSub(img, 64, alLen(img)),
		},
	)
}

// Append the sections to the image: lay out the appended data after the last image byte, the section header table
// after it (8-aligned), and patch the ELF header to point at the table. The last section must be `.shstrtab`.
func xaDwAssemble(img any, secs0 any) any {
	names := xaDwShstrtab(secs0, 0, nil, nil)
	secs1 := append(xaDwButlast(secs0, nil), []any{xaDwSetData(xaDwLast(secs0), alHead(names))})
	pl := xaDwPlace(secs1, alLen(img), nil, nil)
	endpos := alWrap((alLen(img) + alLen(alHead(pl))))
	pad := xaDwPad(endpos, 8)
	shoff := alWrap((endpos + alLen(pad)))
	table := xaDwShdrs(alTail(pl), alTail(names), nil)
	return xaDwJoin(
		[]any{
			xaDwPatchEhdr(img, shoff, alLen(secs1), alWrap((alLen(secs1) - 1))),
			alHead(pl),
			pad,
			table,
		},
	)
}

// All but the last element of a list.
func xaDwButlast(xs any, acc any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return reverse(acc)
	} else {
		return xaDwButlast(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Last element of a non-empty list.
func xaDwLast(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaDwLast(alTail(xs))
	}
}

// Copy of a section record with new appended data.
func xaDwSetData(s any, d any) any {
	return xaDwSec(
		alAt(s, 0),
		alAt(s, 1),
		alAt(s, 2),
		alAt(s, 3),
		alAt(s, 4),
		alAt(s, 5),
		alAt(s, 6),
		alAt(s, 7),
		alAt(s, 8),
		alAt(s, 9),
		d,
	)
}

// Bytes of one packed scalar chunk: a raw string, a negative zero run, or a word whose top byte holds its length.
func xaDwWordStr(ch any) any {
	if stringp(ch) {
		return ch
	} else if (ch < 0) {
		return xaDwZeros(alWrap((0 - ch)))
	} else {
		n := alShr(ch, 56)
		return alSub(bytesU64((ch & 72057594037927935)), 0, n)
	}
}

// Bytes of a parallel-chunk vector: its packed words with the patched relocation words spliced in index order.
func xaDwPvecStr(pv any, plen any, rv any, rlen any, pi any, ri any, acc any) any {
	if (pi >= plen) {
		return xaDwJoin(reverse(acc))
	} else {
		hit := ((ri < rlen) && (pi == alVecRef(rv, ri)))
		w := func() any { if alTruthy(hit) { return alVecRef(rv, alWrap((ri + 1))) }; return alVecRef(pv, pi) }()
		return xaDwPvecStr(
			pv,
			plen,
			rv,
			rlen,
			alWrap((pi + 1)),
			func() any { if alTruthy(hit) { return alWrap((ri + 2)) }; return ri }(),
			alCons(xaDwWordStr(w), acc),
		)
	}
}

// Bytes of any chunk form of the packed ELF writer.
func xaDwChunkStr(ch any) any {
	if vecp(ch) {
		return xaDwPvecStr(alAt(ch, 0), alLen(alAt(ch, 0)), alAt(ch, 1), alLen(alAt(ch, 1)), 0, 0, nil)
	} else {
		return xaDwWordStr(ch)
	}
}

// Flatten a forward chunk list in blocks of 1024 chunks, so no list ever holds one string per image byte.
func xaDwFlatten(chunks any, blk any, nblk any, done any) any {
	if (chunks == nil) {
		return xaDwJoin(reverse(func() any { if (blk == nil) { return done }; return alCons(xaDwJoin(reverse(blk)), done) }()))
	} else if (nblk >= 1024) {
		return xaDwFlatten(chunks, nil, 0, alCons(xaDwJoin(reverse(blk)), done))
	} else {
		return xaDwFlatten(alTail(chunks), alCons(xaDwChunkStr(alHead(chunks)), blk), alWrap((nblk + 1)), done)
	}
}

// ELF finisher of every M4b x86-64 codegen path: an ordinary build gets `xa-stream-finish-elf-opts` unchanged; a
// module flagged `:dbg` gets `#(xa-dwarf-capture layout funs ftypes dbg-ctx)` instead, carrying the finisher's
// layout, function table, type table, and `:dbg` metadata up to `xa-compile-air-m4b-elf-dbg`.
func xaDwarfFinishElf(cmod any, sst any, rtdata any, udata any, noteDesc any) any {
	if (xaCmodXcmdbg(cmod) == nil) {
		return xaStreamFinishElfOpts(sst, rtdata, udata, 0, noteDesc)
	} else {
		return []any{
			alSym("xa-dwarf-capture"),
			xaStreamFinishElfParts(sst, rtdata, udata, 0, noteDesc),
			xaCmodXcmfuns(cmod),
			func() any {
				tt := xaCmodTyptbl(cmod)
				if pairp(tt) {
					return alHead(tt)
				} else {
					return nil
				}
			}(),
			xaCmodXcmdbg(cmod),
		}
	}
}

// The user-code records (`want` t) or the other records (`want` nil), in order.
func xaDwFilterUser(fs any, want any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return xaDwFilterUser(
			alTail(fs),
			want,
			func() any { if alEq(alEq(alAt(alHead(fs), 3), true), want) { return alCons(alHead(fs), acc) }; return acc }(),
		)
	}
}

// `(code-offset length seed-kind)` CFI inputs of the records, offsets relative to the code start `lo`.
func xaDwCfiFuncs(fs any, lo any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		return xaDwCfiFuncs(
			alTail(fs),
			lo,
			alCons([]any{alWrap((alAt(f, 0) - lo)), alWrap((alAt(f, 1) - alAt(f, 0))), alAt(f, 6)}, acc),
		)
	}
}

// True when `[off + p, off + p + 10)` of `s` is `push rbx; push rbp; push r12; push r13; push r14; push r15`.
func xaDwX64FfiProP(s any, off any, fnlen any, p any) any {
	return ((alWrap((p + 10)) <= fnlen) &&
		(alAt(s, alWrap((off + p))) == 83) &&
		(alAt(s, alWrap((off + alWrap((p + 1))))) == 85) &&
		(alAt(s, alWrap((off + alWrap((p + 2))))) == 65) &&
		(alAt(s, alWrap((off + alWrap((p + 3))))) == 84) &&
		(alAt(s, alWrap((off + alWrap((p + 4))))) == 65) &&
		(alAt(s, alWrap((off + alWrap((p + 5))))) == 85) &&
		(alAt(s, alWrap((off + alWrap((p + 6))))) == 65) &&
		(alAt(s, alWrap((off + alWrap((p + 7))))) == 86) &&
		(alAt(s, alWrap((off + alWrap((p + 8))))) == 65) &&
		(alAt(s, alWrap((off + alWrap((p + 9))))) == 87))
}

// Find the offset of the x86-64 6-push C-ABI trampoline prologue in `evs`, or -1.
func xaDwX64FfiFindPro(s any, off any, fnlen any, evs any) any {
	if (evs == nil) {
		return -1
	} else if alTruthy(func() any {
		p := alHead(alHead(evs))
		return alAnd(
			(xaDwcPkKind(alTail(alHead(evs))) == 1),
			func() any {
				return xaDwX64FfiProP(s, off, fnlen, p)
			},
		)
	}()) {
		return alHead(alHead(evs))
	} else {
		return xaDwX64FfiFindPro(s, off, fnlen, alTail(evs))
	}
}

// Bit (0..4) in the 5-bit C callee-saved mask for x86-64 hardware reg `r` (`rbx/r12..r15`), or -1.
func xaDwX64FfiBit(r any) any {
	if (r == 3) {
		return 1
	} else if (r == 12) {
		return 2
	} else if (r == 13) {
		return 4
	} else if (r == 14) {
		return 8
	} else if (r == 15) {
		return 16
	} else {
		return 0
	}
}

// Merge two `(cfa-st . cmask)` states with the same strong/weak priority as `xa-dwc-merge`.
func xaDwX64FfiMerge(old any, new_2 any) any {
	if (old == nil) {
		return new_2
	} else if (new_2 == nil) {
		return old
	} else {
		ow := xaDwcStWeakP(alHead(old))
		nw := xaDwcStWeakP(alHead(new_2))
		if (alTruthy(nw) && (!alTruthy(ow))) {
			return old
		} else if (alTruthy(ow) && (!alTruthy(nw))) {
			return new_2
		} else {
			return alCons(xaDwcMerge(alHead(old), alHead(new_2)), (alTail(old) & alTail(new_2)))
		}
	}
}

// Update fallback `body` state `(cfa-st . cmask)` for unreached catch-handler blocks.
func xaDwX64FfiBody(in any, body any) any {
	c := alHead(in)
	if (xaDwcStFp(c) < 0) {
		return body
	} else if ((!(alTail(body) == 0)) && (alTail(in) == 0)) {
		return body
	} else if (!alTruthy(xaDwcStWeakP(c))) {
		return alCons(xaDwcStStrip(c), alTail(in))
	} else if (xaDwcStFp(alHead(body)) < 0) {
		return alCons(xaDwcStStrip(c), alTail(in))
	} else {
		return body
	}
}

// Emit `DW_CFA_offset` / `DW_CFA_restore` diffs between `prev-cm` and `cur-cm` for `rbx/r12..r15`.
func xaDwX64FfiEmitCm(prevCm any, curCm any, specs any, ops any) any {
	if (specs == nil) {
		return ops
	} else {
		sp := alHead(specs)
		b := nth(0, sp)
		was := (!((prevCm & b) == 0))
		now := (!((curCm & b) == 0))
		ops1 := func() any {
			if alEq(was, now) {
				return ops
			} else if alTruthy(now) {
				return xaDwcUleb(nth(2, sp), alCons((128 | nth(1, sp)), ops))
			} else {
				return alCons((192 | nth(1, sp)), ops)
			}
		}()
		return xaDwX64FfiEmitCm(prevCm, curCm, alTail(specs), ops1)
	}
}

// Emit CFI rule + C callee-saved register changes from `(prev-r . prev-cm)` to `(cur-r . cur-cm)`.
func xaDwX64FfiEmitRule(prevR any, prevCm any, curR any, curCm any, ops any) any {
	specs := []any{[]any{1, 3, 2}, []any{2, 12, 4}, []any{4, 13, 5}, []any{8, 14, 6}, []any{16, 15, 7}}
	cm2 := func() any { if (curR == 0) { return 0 }; return curCm }()
	o1 := func() any { if (prevR == curR) { return ops }; return xaDwcEmitRule(prevR, curR, ops, nil, nil) }()
	return xaDwX64FfiEmitCm(prevCm, cm2, specs, o1)
}

// Record a branch edge `(cfa . cmask)` into `pending` map: `(pending1 . changed-p)`.
func xaDwX64FfiEdge(pending any, ev any, fnlen any, p any, out any) any {
	tg := xaDwcEvTarget(ev, fnlen, nil)
	if (tg < 0) {
		return alCons(pending, nil)
	} else {
		ov := alGet(pending, tg)
		nv := xaDwX64FfiMerge(ov, out)
		if alEqual(ov, nv) {
			return alCons(pending, nil)
		} else {
			return alCons(alPut(pending, tg, nv), (tg <= p))
		}
	}
}

// One forward CFI sweep over an x86-64 C-ABI FFI wrapper: `#(ops pending changed)`.
func xaDwX64FfiSweep(pts any, evs any, all any, pending any, fnlen any, pro any, cur any, prevR any, prevCm any, loc any, body any, changed any, ops any) any {
	if (pts == nil) {
		return []any{ops, pending, changed}
	} else {
		p := alHead(pts)
		in0 := xaDwX64FfiMerge(cur, alGet(pending, p))
		in := func() any { if (in0 == nil) { return alCons(xaDwcStWeak(alHead(body)), alTail(body)) }; return in0 }()
		rule := xaDwcRule(alHead(in))
		cm := func() any { if (rule == 0) { return 0 }; return alTail(in) }()
		moved := ((!(rule == prevR)) || (!(cm == prevCm)))
		ops2 := func() any { if alTruthy(moved) { return xaDwX64FfiEmitRule(prevR, prevCm, rule, cm, xaDwcEmitAdvance(alWrap((p - loc)), ops)) }; return ops }()
		body2 := xaDwX64FfiBody(in, body)
		if (!(pairp(evs) && (alHead(alHead(evs)) == p))) {
			return xaDwX64FfiSweep(
				alTail(pts),
				evs,
				all,
				pending,
				fnlen,
				pro,
				in,
				rule,
				cm,
				func() any { if alTruthy(moved) { return p }; return loc }(),
				body2,
				changed,
				ops2,
			)
		} else {
			pk := alTail(alHead(evs))
			kind := xaDwcPkKind(pk)
			arg := xaDwcPkArg(pk)
			cfa1 := xaDwcStepEv(alHead(in), pk, kind, alTail(evs), all, fnlen, nil)
			bit := xaDwX64FfiBit(arg)
			expSp := func() any {
				if (arg == 3) {
					return 16
				} else if (arg == 12) {
					return 32
				} else if (arg == 13) {
					return 40
				} else if (arg == 14) {
					return 48
				} else if (arg == 15) {
					return 56
				} else {
					return -1
				}
			}()
			cm1 := func() any {
				if ((kind == 1) &&
					(p >= pro) &&
					(p < alWrap((pro + 10))) &&
					(!(bit == 0)) &&
					(xaDwcStSp(cfa1) == expSp)) {
					return (alTail(in) | bit)
				} else if ((kind == 2) && (!(bit == 0))) {
					return (alTail(in) & (bit ^ 31))
				} else {
					return alTail(in)
				}
			}()
			out := alCons(cfa1, cm1)
			rec := xaDwX64FfiEdge(pending, alHead(evs), fnlen, p, out)
			cur2 := func() any {
				if alTruthy(xaDwcPathEndP(kind)) {
					return nil
				} else if (kind == 18) {
					return alCons(xaDwcStWeak(cfa1), cm1)
				} else {
					return out
				}
			}()
			return xaDwX64FfiSweep(
				alTail(pts),
				alTail(evs),
				all,
				alHead(rec),
				fnlen,
				pro,
				cur2,
				rule,
				cm,
				func() any { if alTruthy(moved) { return p }; return loc }(),
				body2,
				alOr(changed, func() any { return alTail(rec) }),
				ops2,
			)
		}
	}
}

// Fixed-point wrapper for `xa-dw-x64-ffi-sweep` (at most `left` iterations).
func xaDwX64FfiFix(pts any, evs any, pending any, fnlen any, pro any, seed any, left any) any {
	r := xaDwX64FfiSweep(
		pts,
		evs,
		evs,
		pending,
		fnlen,
		pro,
		seed,
		xaDwcRuleEntry(nil),
		0,
		0,
		seed,
		nil,
		nil,
	)
	if (!(alTruthy(alAt(r, 2)))) {
		if (alAt(r, 0) == nil) {
			return []any{0}
		} else {
			return alAt(r, 0)
		}
	} else if (left <= 0) {
		return nil
	} else {
		return xaDwX64FfiFix(pts, evs, alAt(r, 1), fnlen, pro, seed, alWrap((left - 1)))
	}
}

// Reversed CFI instructions for an x86-64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
func xaDwX64FfiFnOps(s any, off any, fnlen any) any {
	dec := xaDwcFnDecode(s, off, alWrap((off + fnlen)), off, nil, nil)
	evs := func() any { if alTruthy(alHead(dec)) { return reverse(alTail(dec)) }; return nil }()
	pro := func() any { if (evs == nil) { return -1 }; return xaDwX64FfiFindPro(s, off, fnlen, evs) }()
	if (pro < 0) {
		return nil
	} else {
		tgts := xaDwcDedup(xaDwcIsort(xaDwcFnTargets(evs, fnlen, nil, nil)), -1, nil)
		if (!(alTruthy(xaDwcFnCheckTargets(s, off, alWrap((off + fnlen)), off, tgts, nil)))) {
			return nil
		} else {
			pts := xaDwcDedup(xaDwcMergeAsc(alCons(0, xaDwcEvPoints(evs, fnlen, nil)), tgts, nil), -1, nil)
			return xaDwX64FfiFix(pts, evs, map[any]any{}, fnlen, pro, alCons(xaDwcStEntry(), 0), 8)
		}
	}
}

// Reversed CFI instructions for one function, using FFI C callee-saved CFI for `export-c` / `ffi-callback` wrappers;
// a precomputed op list in the seed slot (a Wave 4A-1 leaf fast body's descriptor-driven CFI) is used as is.
func xaDwFnOps(s any, off any, fnlen any, seedKind any, a64 any) any {
	if pairp(seedKind) {
		return seedKind
	} else if ((seedKind == 0) && (fnlen > 0)) {
		ffi := func() any { if alTruthy(a64) { return xaDwaFfiFnOps(s, off, fnlen) }; return xaDwX64FfiFnOps(s, off, fnlen) }()
		if (!(ffi == nil)) {
			return ffi
		} else {
			return xaDwcFnOps(s, off, fnlen, seedKind, a64)
		}
	} else {
		return xaDwcFnOps(s, off, fnlen, seedKind, a64)
	}
}

// Build `.debug_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed relocs)`.
func xaDwFramesLoop(s any, base any, funcs any, pos any, acc any, rel any, nf any, nbad any, a64 any) any {
	if (funcs == nil) {
		return []any{
			func() any { if (acc == nil) { return "" }; return bytesConcat(reverse(acc)) }(),
			nf,
			nbad,
			reverse(rel),
		}
	} else {
		f := alHead(funcs)
		off := nth(0, f)
		flen := nth(1, f)
		ops := func() any { if (flen <= 0) { return nil }; return xaDwFnOps(s, off, flen, nth(2, f), a64) }()
		if (ops == nil) {
			return xaDwFramesLoop(
				s,
				base,
				alTail(funcs),
				pos,
				acc,
				rel,
				nf,
				func() any { if (flen <= 0) { return nbad }; return alWrap((nbad + 1)) }(),
				a64,
			)
		} else {
			fde := xaDwcFde(alWrap((base + off)), flen, ops)
			return xaDwFramesLoop(
				s,
				base,
				alTail(funcs),
				alWrap((pos + alLen(fde))),
				alCons(fde, acc),
				alCons(alCons(alWrap((pos + 8)), off), rel),
				alWrap((nf + 1)),
				nbad,
				a64,
			)
		}
	}
}

// Assemble `.debug_frame` (including C callee-saved CFI for FFI wrappers): `#(section fde-count failed-count loc-relocs)`.
func xaDwDebugFrame(s any, base any, funcs any, a64 any) any {
	cie := xaDwcCie(a64)
	r := xaDwFramesLoop(s, base, funcs, alLen(cie), nil, nil, 0, 0, a64)
	return []any{bytesConcat([]any{cie, alAt(r, 0)}), alAt(r, 1), alAt(r, 2), alAt(r, 3)}
}

// Assemble `.eh_frame` CIE (version 1, augmentation `"zR"`, FDE encoding `DW_EH_PE_pcrel | DW_EH_PE_sdata4` = 0x1b).
func xaDwEhCie(a64 any) any {
	body := reverse(func() any { if alTruthy(a64) { return []any{0, 0, 0, 0, 1, 122, 82, 0, 4, 120, 30, 1, 27, 12, 31, 0, 8, 30} }; return []any{0, 0, 0, 0, 1, 122, 82, 0, 1, 120, 16, 1, 27, 12, 7, 8, 144, 1} }())
	n := alWrap((4 + alLen(body)))
	padded := xaDwcPad8(n, body)
	total := alWrap((n + alWrap((alLen(padded) - alLen(body)))))
	return xaDwcBytes(append(padded, xaDwcUint(alWrap((total - 4)), 4, nil)))
}

// One `.eh_frame` FDE (self-relative `cie-ptr`, 4-byte PC-relative `pc_begin` zeroed for RELA, 4-byte `flen`, aug len 0).
func xaDwEhFde(ciePtr any, flen any, ops any) any {
	n := alWrap((17 + alLen(ops)))
	pad := (alWrap((8 - (n & 7))) & 7)
	hdr := xaDwcUint(
		0,
		1,
		xaDwcUint(
			flen,
			4,
			xaDwcUint(0, 4, xaDwcUint(ciePtr, 4, xaDwcUint(alWrap((alWrap((n + pad)) - 4)), 4, nil))),
		),
	)
	return xaDwcBytes(xaDwcPad8(n, append(ops, hdr)))
}

// Build `.eh_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed pc32-relocs)`.
func xaDwEhFramesLoop(s any, funcs any, pos any, acc any, rel any, nf any, nbad any, a64 any) any {
	if (funcs == nil) {
		return []any{
			func() any { if (acc == nil) { return "" }; return bytesConcat(reverse(acc)) }(),
			nf,
			nbad,
			reverse(rel),
		}
	} else {
		f := alHead(funcs)
		off := nth(0, f)
		flen := nth(1, f)
		ops := func() any { if (flen <= 0) { return nil }; return xaDwFnOps(s, off, flen, nth(2, f), a64) }()
		if (ops == nil) {
			return xaDwEhFramesLoop(
				s,
				alTail(funcs),
				pos,
				acc,
				rel,
				nf,
				func() any { if (flen <= 0) { return nbad }; return alWrap((nbad + 1)) }(),
				a64,
			)
		} else {
			fde := xaDwEhFde(alWrap((pos + 4)), flen, ops)
			return xaDwEhFramesLoop(
				s,
				alTail(funcs),
				alWrap((pos + alLen(fde))),
				alCons(fde, acc),
				alCons([]any{alWrap((pos + 8)), 2, alSym("text"), off}, rel),
				alWrap((nf + 1)),
				nbad,
				a64,
			)
		}
	}
}

// Assemble `.eh_frame` for ELF64 relocatable objects (Linux and Android): `#(section fde-count failed-count pc32-relocs)`.
func xaDwEhFrame(s any, funcs any, a64 any) any {
	cie := xaDwEhCie(a64)
	r := xaDwEhFramesLoop(s, funcs, alLen(cie), nil, nil, 0, 0, a64)
	return []any{bytesConcat([]any{cie, alAt(r, 0)}), alAt(r, 1), alAt(r, 2), alAt(r, 3)}
}

// Section list of a `-g` static ELF: headers over the image's .text/.data/.bss, then the DWARF sections `dw`
// (`#(info line ranges aranges)`), CFI, `.symtab`/`.strtab` and `.shstrtab` (filled in by `xa-dw-assemble`).
// `lay` is `#(code-off code-end data-off data-size data-memsize data-vaddr)`, vbase 0x400000.
func xaDwElfSections(lay any, dw any, fs any, frames any) any {
	codeoff := alAt(lay, 0)
	dataoff := alAt(lay, 2)
	datasz := alAt(lay, 3)
	dva := alAt(lay, 5)
	vb := 4194304
	syms := xaDwFnSyms(fs, nil)
	st := xaDwSymtab(syms, 1, 1, []any{xaDwZeros(24)}, []any{xaDwU8(0)})
	return []any{
		xaDwSec("", 0, 0, 0, 0, 0, 0, 0, 0, 0, nil),
		xaDwSec(
			".text",
			1,
			6,
			alWrap((vb + codeoff)),
			codeoff,
			alWrap((alAt(lay, 1) - codeoff)),
			0,
			0,
			32,
			0,
			nil,
		),
		xaDwSec(".data", 1, 3, dva, dataoff, datasz, 0, 0, 16, 0, nil),
		xaDwSec(
			".bss",
			8,
			3,
			alWrap((dva + datasz)),
			alWrap((dataoff + datasz)),
			alWrap((alAt(lay, 4) - datasz)),
			0,
			0,
			16,
			0,
			nil,
		),
		xaDwSec(".debug_abbrev", 1, 0, 0, 0, 0, 0, 0, 1, 0, xaDwAbbrev()),
		xaDwSec(".debug_info", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 0)),
		xaDwSec(".debug_line", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 1)),
		xaDwSec(".debug_ranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 2)),
		xaDwSec(".debug_aranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 3)),
		xaDwSec(".debug_frame", 1, 0, 0, 0, 0, 0, 0, 8, 0, frames),
		xaDwSec(".debug_loc", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 4)),
		xaDwSec(".debug_str", 1, 48, 0, 0, 0, 0, 0, 1, 1, alAt(dw, 5)),
		xaDwSec(".symtab", 2, 0, 0, 0, 0, 13, alWrap((alLen(syms) + 1)), 8, 24, alHead(st)),
		xaDwSec(".strtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, alTail(st)),
		xaDwSec(".shstrtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, ""),
	}
}

// Build the `-g` ELF from a capture: the unchanged image (its header's section-table fields aside) followed by the
// debug sections. `dbg` is `(comp-dir (program-sources ...) (runtime-sources ...) ((old . new) ...) runtime-root)`,
// main program source first (see `xa-dw-display`); `a64` selects AArch64 code (CFI decoder and registers).
// !caps: (!fs-ro !try)
func xaDwarfElfFromCapture(cap_2 any, dbg any, a64 any) any {
	parts := alAt(cap_2, 1)
	funs := alAt(cap_2, 2)
	usrcs := nth(1, dbg)
	rsrcs := nth(2, dbg)
	img := xaDwFlatten(alTail(alAt(parts, 0)), nil, 0, nil)
	tbl := alAt(parts, 1)
	codeoff := func() any { if alTruthy(alAt(parts, 6)) { return xaElfAirJitCodeOff() }; return xaElfCodeOff() }()
	lo := alWrap((4194304 + codeoff))
	hi := alWrap((4194304 + alAt(parts, 2)))
	lmap := xaDwCodeLabels(mapKeys(tbl), tbl, lo, hi, map[any]any{})
	sc := xaDwScanSources(usrcs)
	ctx := []any{
		lmap,
		xaDwFidNames(
			func() any { if (funs == nil) { return nil }; return mapKeys(funs) }(),
			funs,
			map[any]any{},
		),
		xaDwLamOwners(mapKeys(tbl), map[any]any{}),
		alAt(sc, 0),
		alAt(sc, 1),
		xaDwScanRtSources(rsrcs, 1, map[any]any{}, a64),
		alWrap((alLen(rsrcs) + 1)),
	}
	fs := xaDwFillLines(xaDwFnRecords(xaDwcIsort(mapKeys(lmap)), hi, ctx, nil), alAt(sc, 2))
	frames := xaDwDebugFrame(alSub(img, codeoff, alAt(parts, 2)), lo, xaDwCfiFuncs(fs, lo, nil), a64)
	disp := xaDwDisplay(dbg)
	ufs := xaDwFilterUser(fs, true, nil)
	dctx := func() any { if (alLen(cap_2) > 4) { return alAt(cap_2, 4) }; return nil }()
	inlMap := func() any { if (vecp(dctx) && (alLen(dctx) > 3) && vecp(alAt(dctx, 3))) { return alAt(alAt(dctx, 3), 1) }; return nil }()
	fnLocs := func() any { if (vecp(dctx) && (alLen(dctx) > 4)) { return alAt(dctx, 4) }; return nil }()
	vstarts := xaDwsVarStarts(mapKeys(tbl), tbl, lo, hi, map[any]any{})
	jts := xaDwlJtAddrs(mapKeys(tbl), tbl, lo, hi, nil)
	inlm := xaDwsInlineSpans(tbl, inlMap, ufs, lo, hi)
	va := xaDwlCuAll(
		ufs,
		funs,
		func() any { if (alLen(cap_2) > 3) { return alAt(cap_2, 3) }; return nil }(),
		img,
		4194304,
		fnLocs,
		vstarts,
		jts,
		a64,
		nil,
		map[any]any{},
		map[any]any{},
		0,
		nil,
		nil,
	)
	uext := []any{alAt(va, 0), alAt(va, 1), inlm, alAt(sc, 0), alAt(va, 2), xaDwScanStructs(usrcs)}
	dw := xaDwDebugSections(
		ufs,
		xaDwsLabelRows(tbl, lo, hi),
		uext,
		alAt(disp, 1),
		xaDwFilterUser(fs, nil, nil),
		append(alAt(disp, 3), []any{"<alien-runtime>"}),
		alAt(disp, 0),
		alAt(disp, 2),
	)
	lay := []any{
		codeoff,
		alAt(parts, 2),
		alAt(parts, 3),
		alAt(parts, 4),
		alAt(parts, 5),
		func() any { if (alLen(parts) > 7) { return alAt(parts, 7) }; return alWrap((4194304 + alAt(parts, 3))) }(),
	}
	return xaDwAssemble(img, xaDwElfSections(lay, dw, fs, alAt(frames, 0)))
}

// `-g` twin of `xa-compile-air-m4b-elf-full-prof`: compiles exactly as it does, with the module flagged `:dbg`,
// then appends DWARF 4 debug info, CFI and a symbol table to the unchanged image. `dbg` is the source description
// of `xa-dwarf-elf-from-capture`; the result is the finished ELF as one byte string.
// !caps: (!jit !io !fs-ro !try)
func xaCompileAirM4bElfDbg(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any, dbg any) any {
	hd := xaAirPrepCmodHead(
		forms,
		capsStr,
		shk,
		prof,
		pure,
		o2,
		contracts,
		traceFn,
		true,
		xaAirCliTcMode(),
		nil,
		nil,
		nil,
	)
	mod1c := xaCmodUpd(alAt(hd, 0), _dbg, xaDwsCtx(nth(1, dbg)))
	cap_2 := xaAirM4bElfFromPrep(mod1c, alAt(hd, 1), o2, prof)
	if (vecp(cap_2) && alEq(alAt(cap_2, 0), alSym("xa-dwarf-capture"))) {
		return xaDwarfElfFromCapture(cap_2, dbg, nil)
	} else {
		panic("-g: internal error: the M4b pipeline dropped the debug-info request")
	}
}

