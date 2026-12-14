// [Alien pure view (go) | 98 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alValues(xs ...any) []any { return xs }

// Emit the Python float bridge. FastTwoSum and round-to-odd leave only one binary32 rounding.
// local
func xarPyFpxPrelude(used map[any]any) string {
	return alCat(func() any { if (alHas(used, "al_f32_fma") || alHas(used, "al_f16_narrow")) { return alCat("def al_round_f32(x):\n", "    import math, struct\n", "    try:\n        return struct.unpack('>f', struct.pack('>f', x))[0]\n", "    except OverflowError:\n        return math.copysign(math.inf, x)\n") }; return "" }(), xarPjtrMPrelude(
		used,
		"al_f64_fma"(alCat("def al_f64_fma(a, b, c):\n", "    from math import fma  # Python 3.13+; no unfused fallback.\n", "    return fma(a, b, c)\n")),
		"al_f64_floor"(alCat("def al_f64_floor(x):\n", "    import math\n", "    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))\n")),
		"al_f64_ceil"(alCat("def al_f64_ceil(x):\n", "    import math\n", "    if not math.isfinite(x) or x == 0.0: return x\n", "    r = float(math.ceil(x))\n", "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
		"al_f64_trunc"(alCat("def al_f64_trunc(x):\n", "    import math\n", "    if not math.isfinite(x) or x == 0.0: return x\n", "    r = float(math.trunc(x))\n", "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
		"al_f32_fma"(alCat("def al_f32_fma(a, b, c):\n", "    import math, struct\n", "    a, b, c = al_round_f32(a), al_round_f32(b), al_round_f32(c)\n", "    p = a * b  # The binary32 product is exact in binary64.\n", "    if abs(p) < abs(c): p, c = c, p\n", "    s = p + c\n", "    if not math.isfinite(s): return s\n", "    err = c - (s - p)  # FastTwoSum residual.\n", "    if err != 0 and struct.pack('>d', s)[-1] & 1 == 0:\n", "        s = math.nextafter(s, math.copysign(math.inf, err))\n", "    return al_round_f32(s)\n")),
		"al_f16_widen"(alCat("def al_f16_widen(h):\n", "    import struct\n", "    sign, exp, frac = (h & 0x8000) << 48, (h >> 10) & 31, h & 1023\n", "    if exp == 0: return (-1.0 if sign else 1.0) * (frac * (2.0 ** -24))\n", "    if exp == 31 and frac: frac |= 512  # Quiet, preserving sign and payload.\n", "    bits = sign | ((2047 if exp == 31 else exp + 1008) << 52) | (frac << 42)\n", "    return struct.unpack('>d', struct.pack('>Q', bits))[0]\n")),
		"al_f16_narrow"(alCat("def al_f16_narrow(x):\n", "    import math, struct\n", "    x = al_round_f32(x)\n", "    if math.isnan(x): return 0x7e00\n", "    try:\n        return int.from_bytes(struct.pack('>e', x), 'big')\n", "    except OverflowError:\n        return 0xfc00 if x < 0.0 else 0x7c00\n")),
	))
}

// Emit typed Rust helpers without relying on an unstable f16 type or casting a fused f64 result to f32.
// local
func xarRustFpxPrelude(used map[any]any) string {
	return xarPjtrMPrelude(
		used,
		"al_f64_fma"("fn al_f64_fma(a: f64, b: f64, c: f64) -> f64 { f64::mul_add(a, b, c) }\n"),
		"al_f64_floor"("fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }\n"),
		"al_f64_ceil"("fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }\n"),
		"al_f64_trunc"("fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }\n"),
		"al_f32_fma"(alCat("fn al_f32_fma(a: f64, b: f64, c: f64) -> f64 {\n", "    f32::mul_add(a as f32, b as f32, c as f32) as f64\n}\n")),
		"al_f16_widen"(alCat("fn al_f16_widen(h: i64) -> f64 {\n", "    let sign = ((h as u64) & 0x8000) << 48;\n", "    let exp = ((h as u64) >> 10) & 31;\n", "    let mut frac = (h as u64) & 1023;\n", "    if exp == 0 { return f64::from_bits(sign | ((frac as f64) / 16777216.0).to_bits()); }\n", "    if exp == 31 && frac != 0 { frac |= 512; } // Quiet, preserving sign and payload.\n", "    f64::from_bits(sign | ((if exp == 31 { 2047 } else { exp + 1008 }) << 52) | (frac << 42))\n}\n")),
		"al_f16_narrow"(alCat("fn al_f16_narrow(x: f64) -> i64 {\n", "    let bits = (x as f32).to_bits();\n", "    let (sign, exp, frac) = ((bits >> 16) & 0x8000, (bits >> 23) & 255, bits & 0x7fffff);\n", "    if exp == 255 && frac != 0 { return 0x7e00; }\n", "    if exp >= 143 { return (sign | 0x7c00) as i64; }\n", "    if exp < 102 { return sign as i64; }\n", "    let (base, shift, mant) = if exp >= 113 { ((exp - 112) << 10, 13, frac) }\n", "        else { (0, 126 - exp, frac | 0x800000) };\n", "    // Add half minus one, plus the retained bit for ties-to-even.\n", "    let rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n", "    (sign | (base + rounded)) as i64\n}\n")),
	)
}

// Align exact signed significands as BigInts and round once to the requested format, including subnormals.
// local
func xarJsSoftFma(ts bool) string {
	num := func() any { if alTruthy(ts) { return ": number" }; return "" }()
	return alCat("function al_soft_fma(a", num, ", b", num, ", c", num, ", p", num, ", minExp", num, ")", num, " {\n", "  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;\n", "  if (!Number.isFinite(c)) return c;\n", "  const view = new DataView(new ArrayBuffer(8));\n", "  function unpack(x", num, ")", func() any { if alTruthy(ts) { return ": [bigint, number, boolean]" }; return "" }(), " {\n", "    view.setFloat64(0, x);\n", "    const bits = view.getBigUint64(0), e = Number((bits >> 52n) & 2047n);\n", "    const negative = (bits >> 63n) !== 0n;\n", "    const m = (bits & ((1n << 52n) - 1n)) | (e === 0 ? 0n : 1n << 52n);\n", "    return [negative ? -m : m, Math.max(1, e) - 1075, negative];\n", "  }\n", "  const [am, ae, an] = unpack(a), [bm, be, bn] = unpack(b), [cm, ce, cn] = unpack(c);\n", "  const pe = ae + be, base = Math.min(pe, ce);\n", "  const sum = ((am * bm) << BigInt(pe - base)) + (cm << BigInt(ce - base));\n", "  if (sum === 0n) return an !== bn && cn ? -0 : 0;\n", "  const mag = sum < 0n ? -sum : sum;\n", "  const shift = Math.max(0, mag.toString(2).length - p, minExp - base);\n", "  let q = mag >> BigInt(shift);\n", "  if (shift > 0) {\n", "    const half = 1n << BigInt(shift - 1), rem = mag - (q << BigInt(shift));\n", "    if (rem > half || (rem === half && (q & 1n) !== 0n)) q += 1n;\n", "  }\n", "  const e = base + shift;\n", "  // Construct the scale exactly (including subnormal powers of two).\n", "  view.setBigUint64(0, e < -1022 ? 1n << BigInt(e + 1074) : BigInt(Math.min(e, 1024) + 1023) << 52n);\n", "  const rounded = Number(q) * view.getFloat64(0);\n", "  return sum < 0n ? -rounded : rounded;\n", "}\n")
}

// Emit JS/TS wrappers over the exact core and half converters using explicit IEEE bit layouts.
// local
func xarJsFpxPrelude(used map[any]any, ts bool) string {
	num := func() any { if alTruthy(ts) { return ": number" }; return "" }()
	big := func() any { if alTruthy(ts) { return ": bigint" }; return "" }()
	return alCat(func() any { if (alHas(used, "al_f64_fma") || alHas(used, "al_f32_fma")) { return xarJsSoftFma(ts) }; return "" }(), xarPjtrMPrelude(
		used,
		"al_f64_fma"(alCat("function al_f64_fma(a", num, ", b", num, ", c", num, ")", num, " {\n", "  return al_soft_fma(a, b, c, 53, -1074);\n}\n")),
		"al_f64_floor"(alCat("function al_f64_floor(x", num, ")", num, " { return Math.floor(x); }\n")),
		"al_f64_ceil"(alCat("function al_f64_ceil(x", num, ")", num, " { return Math.ceil(x); }\n")),
		"al_f64_trunc"(alCat("function al_f64_trunc(x", num, ")", num, " { return Math.trunc(x); }\n")),
		"al_f32_fma"(alCat("function al_f32_fma(a", num, ", b", num, ", c", num, ")", num, " {\n", "  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));\n}\n")),
		"al_f16_widen"(alCat("function al_f16_widen(h", big, ")", num, " {\n", "  const sign = (h & 0x8000n) << 48n, exp = (h >> 10n) & 31n;\n", "  let frac = h & 1023n;\n", "  if (exp === 0n) return (sign !== 0n ? -1 : 1) * (Number(frac) / 16777216);\n", "  if (exp === 31n && frac !== 0n) frac |= 512n; // Quiet, preserving sign and payload where exposed by the engine.\n", "  const view = new DataView(new ArrayBuffer(8));\n", "  view.setBigUint64(0, sign | ((exp === 31n ? 2047n : exp + 1008n) << 52n) | (frac << 42n));\n", "  return view.getFloat64(0);\n}\n")),
		"al_f16_narrow"(alCat("function al_f16_narrow(x", num, ")", big, " {\n", "  const view = new DataView(new ArrayBuffer(4));\n", "  view.setFloat32(0, x);\n", "  const bits = view.getUint32(0);\n", "  const sign = (bits >>> 16) & 0x8000, exp = (bits >>> 23) & 255, frac = bits & 0x7fffff;\n", "  if (exp === 255 && frac !== 0) return 0x7e00n;\n", "  if (exp >= 143) return BigInt(sign | 0x7c00);\n", "  if (exp < 102) return BigInt(sign);\n", "  const shift = exp >= 113 ? 13 : 126 - exp;\n", "  const mant = exp >= 113 ? frac : frac | 0x800000;\n", "  const base = exp >= 113 ? (exp - 112) << 10 : 0;\n", "  // Add half minus one, plus the retained bit for ties-to-even.\n", "  const rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >>> shift) & 1)) >>> shift;\n", "  return BigInt(sign | (base + rounded));\n}\n")),
	))
}

// Select the float prelude without adding helpers to files that do not call these builtins.
func xarPjtrFpxPrelude(used map[any]any, lang string) string {
	if alEqual(lang, "py") {
		return xarPyFpxPrelude(used)
	} else if alEqual(lang, "rust") {
		return xarRustFpxPrelude(used)
	} else {
		return xarJsFpxPrelude(used, alEqual(lang, "ts"))
	}
}

// Format paired `(name, optional-type)` lists as `<pfx><name>: <ty|dflt><sfx>` joined by `jsep`.
// local
func xarPjtrMFmtFields(fs any, ts any, dflt string, pfx string, sfx string, jsep string, acc XarStrlist) string {
	if (fs == nil) {
		if (alLen(jsep) == 0) {
			return bytesConcat(reverse(acc))
		} else {
			return stringJoin(reverse(acc), jsep)
		}
	} else {
		ty := func() any { if (alHead(ts) == nil) { return dflt }; return alHead(ts) }()
		return xarPjtrMFmtFields(
			alTail(fs),
			alTail(ts),
			dflt,
			pfx,
			sfx,
			jsep,
			alCons(alCat(pfx, alHead(fs), ": ", ty, sfx), acc),
		)
	}
}

// Emit rendered trait method signatures for Python, JS, TS, or Rust.
// local
func xarPjtrMTraitMethods(ms any, tyvar string, env any, stblTp any, lang string, kw any, acc XarStrlist) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		d := alHead(ms)
		nm, ps, rt := xarTraitMethodSig(d, env, stblTp, lang, kw)
		line := func() any {
			if (alTruthy(xarStrEq2(lang, "py", "rust")) && alTruthy(xarTraitDfltOf(d, stblTp))) {
				return xarTraitDefaultMethodCode(d, xarTraitDfltOf(d, stblTp), nm, ps, rt, env, stblTp, lang, kw)
			} else if alEqual(lang, "py") {
				return alCat("    def ", nm, "(self", func() any { if (alLen(ps) == 0) { return "" }; return alCat(", ", ps) }(), ")", func() any { if (rt == nil) { return "" }; return alCat(" -> ", rt) }(), ": ...\n")
			} else if alEqual(lang, "js") {
				return alCat(" * @property {(", xarSanitizeComment(ps, true), ") => ", xarSanitizeComment(func() any { if (rt == nil) { return "any" }; return rt }(), true), "} ", nm, "\n")
			} else if alEqual(lang, "ts") {
				return alCat("  ", nm, "(", ps, "): ", func() any { if (rt == nil) { return "unknown" }; return rt }(), ";\n")
			} else {
				sized := func() any { if alTruthy(xarTraitMethodNeedsSizedP(d, tyvar)) { return " where Self: Sized" }; return "" }()
				return alCat("    fn ", nm, "(", ps, ") -> ", func() any { if (rt == nil) { return "Val" }; return rt }(), sized, ";\n")
			}
		}()
		return xarPjtrMTraitMethods(alTail(ms), tyvar, env, stblTp, lang, kw, alCons(line, acc))
	}
}

// Emit a rendered expression as a void statement, a `result = ...` contract binding, or a function
// return expression.
func xarEmitRetStr(s any, mode any, lvl any, lang any) any {
	pad := xarLangIndent(lang, lvl)
	s2 := xarIndentCont(s, pad)
	if alEqual(mode, "void") {
		if alEqual(lang, "py") {
			return alCat(pad, s2, "\n")
		} else {
			return alCat(pad, s2, ";\n")
		}
	} else if alEqual(mode, "result") {
		if alEqual(lang, "py") {
			return alCat(pad, "result = ", s2, "\n")
		} else {
			return alCat(pad, "let result = ", s2, ";\n")
		}
	} else if alEqual(lang, "py") {
		return alCat(pad, "return ", s2, "\n")
	} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return alCat(pad, "return ", s2, ";\n")
	} else {
		return alCat(pad, s2, "\n")
	}
}

// Emit an empty-body fallback (`return nil` in value modes, `pass` in Python void mode, or empty
// string in brace languages).
func xarEmitPass(mode any, lvl any, lang any) any {
	pad := xarLangIndent(lang, lvl)
	if (!(alEqual(mode, "void"))) {
		return xarEmitRetStr(xarLitNil(lang), mode, lvl, lang)
	} else if alEqual(lang, "py") {
		return alCat(pad, "pass\n")
	} else {
		return ""
	}
}

// Unwrap an Alien function type `(fn (P...) R [eff])` (ignoring `!` or `(struct ...)` wrappers) into
// `(values t param-types ret-type)`, or `(values nil nil nil)` for non-function types.
func xarUnwrapFnType(ty any) (any, any, any) {
	if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		args := alTail(ty)
		if (alEqual(hn, "struct") && pairp(args) && (alTail(args) == nil)) {
			return xarUnwrapFnType(alHead(args))
		} else if (alTruthy(xarStrEq2(hn, "fn", "function")) &&
			pairp(args) &&
			alTruthy(xarProperListP(alHead(args))) &&
			pairp(alTail(args)) &&
			((alTail(alTail(args)) == nil) ||
				((alTail(alTail(alTail(args))) == nil) &&
					alTruthy(xarEffSpecValidP(alHead(alTail(alTail(args)))))))) {
			return true, alHead(args), alHead(alTail(args))
		} else {
			return nil, nil, nil
		}
	} else {
		return nil, nil, nil
	}
}

// Format Rust closure parameters with explicit `: Type` annotations (`p0: T0, p1: T1`).
func xarFmtRustClosureParams(ps any, ptys any, acc any) any {
	if (ps == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarFmtRustClosureParams(
			alTail(ps),
			alTail(ptys),
			alCons(alCat(alHead(ps), ": ", alHead(ptys)), acc),
		)
	}
}

// Render a Rust `(lambda ...)` bound to a local `(fn (P...) R)` type with explicit closure parameter
// and concrete return types so omitting `: impl Fn(...)` on `let` still guides `rustc` inference.
func xarRenderRustTypedLambda(params any, rest any, fnPtys any, fnRty any, env any, stbl any) any {
	_, _, body := xarSplitDefunBody(rest)
	ps, hasRest, env2 := xarBindParams(params, env, stbl, "rust")
	kw := xarEnvKw(env)
	stblDyn := xarStblRustDyn(stbl, "rust")
	rptys := xarRenderTypeListIn(fnPtys, "rust", kw, env, stblDyn, nil)
	if ((!alTruthy(hasRest)) && (xarProperListLen(ps) == xarProperListLen(rptys))) {
		rIsFn, _, _ := xarUnwrapFnType(fnRty)
		pstr := xarFmtRustClosureParams(ps, rptys, nil)
		rstr := func() any { if alTruthy(rIsFn) { return "" }; return alCat(" -> ", xarRenderTypeIn(fnRty, "rust", kw, env, stblDyn)) }()
		b1 := func() any { if (body == nil) { return []any{nil} }; return body }()
		stblB := xarStblLambdaTys(stbl, params, "rust")
		bstr := xarRenderStmts(b1, "ret", 1, env2, stblB, "rust", nil)
		return alCat("(|", pstr, "|", rstr, " {\n", bstr, "})")
	} else {
		return xarRenderLambdaExpr(params, rest, env, stbl, "rust")
	}
}

// True when rendered type-parameter name `tv` appears in any trait's bounded-parameter list in `bm`.
func xarBoundsHasTvLoop(ks []string, bm any, tv string) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(xarStrInListP(tv, alGet(bm, alHead(ks)))) {
		return true
	} else {
		return xarBoundsHasTvLoop(alTail(ks), bm, tv)
	}
}

// True when `rhs` is a bare symbol bound to an enclosing Rust type parameter carrying a trait
// bound (and therefore `+ Clone`), so aliasing it in `let` clones instead of moving.
func xarRustRhsBoundedVarP(rhs any, stbl any) bool {
	if ((!(stbl == nil)) &&
		alHas(stbl, "__cur_bounds") &&
		symbolp(rhs) &&
		(!(rhs == nil)) &&
		(!(alEq(rhs, true)))) {
		aty := xarInferArgTy(rhs, stbl)
		tpset := xarEffTpset(nil, stbl)
		bm := alGet(stbl, "__cur_bounds")
		return (symbolp(aty) &&
			(!(tpset == nil)) &&
			(!(bm == nil)) &&
			alTruthy(func() any {
				_, nm := xarStripBang(stringDowncase(alStr(aty)))
				tv := alGet(tpset, nm)
				return alAnd((!(tv == nil)), func() any { return xarBoundsHasTvLoop(mapKeys(bm), bm, tv) })
			}()))
	} else {
		panic("non-exhaustive")
	}
}

// Render a `let`/`let*`/`par-let` RHS expression, propagating Rust `(fn ...)` binding types onto
// direct `(lambda ...)` initializers when the local `: impl Fn(...)` annotation is elided, and
// cloning bare bounded-type-parameter aliases in Rust so the source variable stays usable.
func xarRenderLetRhs(rhs any, hasTy any, ty any, env any, stbl any, lang any) any {
	if (alTruthy(hasTy) &&
		alEqual(lang, "rust") &&
		pairp(rhs) &&
		symbolp(alHead(rhs)) &&
		alEqual(alStr(alHead(rhs)), "lambda") &&
		pairp(alTail(rhs))) {
		isFn, ptys, rty := xarUnwrapFnType(ty)
		if alTruthy(isFn) {
			return xarRenderRustTypedLambda(alHead(alTail(rhs)), alTail(alTail(rhs)), ptys, rty, env, stbl)
		} else {
			return xarRenderExpr(rhs, env, stbl, lang)
		}
	} else if (alEqual(lang, "rust") && alTruthy(xarRustRhsBoundedVarP(rhs, stbl))) {
		return alCat(xarRenderExpr(rhs, env, stbl, lang), ".clone()")
	} else {
		return xarRenderExpr(rhs, env, stbl, lang)
	}
}

// Render a local `let`/`let*`/`par-let` type annotation, omitting top-level Rust `impl Fn(...)`
// types that `rustc` rejects with E0562 while preserving concrete and container types.
func xarRenderLetType(ty any, lang any, kw any, env any, stbl any) any {
	ts := xarRenderTypeIn(ty, lang, kw, env, stbl)
	if (alEqual(lang, "rust") && (alLen(ts) >= 5) && alEqual(alSub(ts, 0, 5), "impl ")) {
		return nil
	} else {
		return ts
	}
}

// Flatten `let` bindings into statements (parallel evaluation on outer-env!)
func xarLetPrepLoop(bnds any, outerEnv any, env any, stbl any, lang any, dedup any, accBnds any) (any, any) {
	if (bnds == nil) {
		return reverse(accBnds), env
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		rstr := xarRenderLetRhs(rhs, hasTy, ty, outerEnv, stbl, lang)
		nm, env2 := xarEnvAllocWild(sym, env, lang, dedup)
		tyS := func() any { if alTruthy(hasTy) { return xarRenderLetType(ty, lang, xarEnvKw(env), outerEnv, stbl) }; return nil }()
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		return xarLetPrepLoop(
			alTail(bnds),
			outerEnv,
			env2,
			stbl,
			lang,
			dedup,
			alCons([]any{nm, rstr, tyS, isU}, accBnds),
		)
	}
}

// Format a single local binding line with optional gradual type annotation and `!unique` trailing
// comment.
func xarEmitLetLine(nm any, rstr any, tyS any, isU any, pad any, lang any) any {
	r2 := xarIndentCont(rstr, pad)
	tann := func() any { if (tyS == nil) { return "" }; return alCat(": ", tyS) }()
	ucmt := func() any { if alTruthy(isU) { return func() any { if alEqual(lang, "py") { return "  # !unique" }; return " // !unique" }() }; return "" }()
	if alEqual(lang, "py") {
		return alCat(pad, nm, tann, " = ", r2, ucmt, "\n")
	} else if alEqual(lang, "js") {
		return alCat(pad, "const ", nm, " = ", r2, ";", ucmt, "\n")
	} else if alEqual(lang, "ts") {
		return alCat(pad, "const ", nm, tann, " = ", r2, ";", ucmt, "\n")
	} else {
		return alCat(pad, "let ", nm, tann, " = ", r2, ";", ucmt, "\n")
	}
}

// Render a prepared list of parallel `let` bindings into indented target-language declaration
// statements.
func xarEmitLetBnds(pbnds any, lvl any, lang any, acc any) any {
	if (pbnds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		b := alHead(pbnds)
		nm := alAt(b, 0)
		rstr := alAt(b, 1)
		tyS := alAt(b, 2)
		isU := alVecGetOr(b, 3, nil)
		pad := xarLangIndent(lang, lvl)
		line := xarEmitLetLine(nm, rstr, tyS, isU, pad, lang)
		return xarEmitLetBnds(alTail(pbnds), lvl, lang, alCons(line, acc))
	}
}

// Flatten `let*` bindings sequentially (tail-recursive!)
func xarLetstarEmitLoop(bnds any, lvl any, env any, stbl any, lang any, acc any) (any, any) {
	if (bnds == nil) {
		return env, bytesConcat(reverse(acc))
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		rstr := xarRenderLetRhs(rhs, hasTy, ty, env, stbl, lang)
		tyS := func() any { if alTruthy(hasTy) { return xarRenderLetType(ty, lang, xarEnvKw(env), env, stbl) }; return nil }()
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		nm, env2 := xarEnvAllocWild(sym, env, lang, true)
		pad := xarLangIndent(lang, lvl)
		line := xarEmitLetLine(nm, rstr, tyS, isU, pad, lang)
		stbl2 := xarT15PjtrLetTys(stbl, []any{b}, nil, env, lang)
		return xarLetstarEmitLoop(alTail(bnds), lvl, env2, stbl2, lang, alCons(line, acc))
	}
}

// Replace nil entries in a list of optional type strings with a target fallback (e.g. `unknown` in TS, `_` in Rust).
func xarFillDefaultTys(tys any, dflt any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xarFillDefaultTys(
			alTail(tys),
			dflt,
			alCons(func() any { if (alHead(tys) == nil) { return dflt }; return alHead(tys) }(), acc),
		)
	}
}

// Allocate fresh lexical binder names and optional rendered types for each target variable of an `mv-let`/`bind` destructuring.
func xarMvletBindLoop(vars any, env any, stbl any, lang any, accN any, accT any) (any, any, any) {
	if (vars == nil) {
		return reverse(accN), reverse(accT), env
	} else {
		sym, hasTy, ty := xarSplitLetLhs(alHead(vars))
		nm, env2 := xarEnvAllocWild(sym, env, lang, true)
		tyS := func() any { if alTruthy(hasTy) { return xarRenderLetType(ty, lang, xarEnvKw(env), env, stbl) }; return nil }()
		return xarMvletBindLoop(alTail(vars), env2, stbl, lang, alCons(nm, accN), alCons(tyS, accT))
	}
}

// Render a multiple-value `mv-let`/`bind` statement as Python tuple unpacking, JS/TS array
// destructuring, or Rust tuple destructuring, preserving optional gradual types where supported.
func xarEmitMvlet(vars any, prod any, lvl any, env any, stbl any, lang any) (any, any) {
	pstr := xarRenderExpr(prod, env, stbl, lang)
	pad := xarLangIndent(lang, lvl)
	if ((vars == nil) || (!alTruthy(xarProperListP(vars)))) {
		return env, xarEmitRetStr(pstr, "void", lvl, lang)
	} else {
		nms, tys, env2 := xarMvletBindLoop(vars, env, stbl, lang, nil, nil)
		hasTy := xarAnyBoundsP(tys)
		line := func() any {
			if alEqual(lang, "py") {
				if (alTail(nms) == nil) {
					if (!(alHead(tys) == nil)) {
						return alCat(pad, alHead(nms), ": ", alHead(tys), " = ", pstr, "\n")
					} else {
						return alCat(pad, alHead(nms), " = ", pstr, "\n")
					}
				} else {
					return alCat(pad, stringJoin(nms, ", "), " = ", pstr, "\n")
				}
			} else if alEqual(lang, "js") {
				if (alTail(nms) == nil) {
					return alCat(pad, "const ", alHead(nms), " = ", pstr, ";\n")
				} else {
					return alCat(pad, "const [", stringJoin(nms, ", "), "] = ", pstr, ";\n")
				}
			} else if alEqual(lang, "ts") {
				if (alTail(nms) == nil) {
					if (!(alHead(tys) == nil)) {
						return alCat(pad, "const ", alHead(nms), ": ", alHead(tys), " = ", pstr, ";\n")
					} else {
						return alCat(pad, "const ", alHead(nms), " = ", pstr, ";\n")
					}
				} else if alTruthy(hasTy) {
					return alCat(pad, "const [", stringJoin(nms, ", "), "]: [", stringJoin(xarFillDefaultTys(tys, "unknown", nil), ", "), "] = ", pstr, ";\n")
				} else {
					return alCat(pad, "const [", stringJoin(nms, ", "), "] = ", pstr, ";\n")
				}
			} else {
				if alTruthy(hasTy) {
					if (alTail(nms) == nil) {
						return alCat(pad, "let ", alHead(nms), ": ", alHead(tys), " = ", pstr, ";\n")
					} else {
						return alCat(pad, "let (", stringJoin(nms, ", "), "): (", stringJoin(xarFillDefaultTys(tys, "_", nil), ", "), ") = ", pstr, ";\n")
					}
				} else {
					return alCat(pad, "let (", stringJoin(nms, ", "), ") = ", pstr, ";\n")
				}
			}
		}()
		return env2, line
	}
}

// Return `(tst thn els)` when EXPR is a statement-position `(if ...)` with >= 2 args, else nil.
func xarIfParts(expr any) any {
	if (pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEq(alHead(expr), alSym("if")) &&
		(xarProperListLen(alTail(expr)) >= 2)) {
		ea := alTail(expr)
		return []any{
			alHead(ea),
			alHead(alTail(ea)),
			func() any { if pairp(alTail(alTail(ea))) { return alHead(alTail(alTail(ea))) }; return nil }(),
		}
	} else {
		return nil
	}
}

// Push statement(s) onto the tail-recursive if/cond worklist, unpacking single nested `if`/`cond` forms.
func xarIfcondPushBody(body any, lvl int64, rest any) any {
	if (pairp(body) && (alTail(body) == nil)) {
		return alCons([]any{alSym("stmt"), alHead(body), lvl}, rest)
	} else {
		return alCons([]any{alSym("stmts"), body, lvl}, rest)
	}
}

// Tail-recursively render arbitrarily deep nested `if`/`cond` statements in O(1) stack and O(N) time.
// local
func xarRenderIfcondLoop(work any, mode any, env any, stbl any, lang any, acc any) string {
	if (work == nil) {
		return bytesConcat(reverse(acc))
	} else {
		fr := alHead(work)
		rem := alTail(work)
		tag := alAt(fr, 0)
		if alEq(tag, alSym("raw")) {
			return xarRenderIfcondLoop(rem, mode, env, stbl, lang, alCons(alAt(fr, 1), acc))
		} else if alEq(tag, alSym("stmts")) {
			return xarRenderIfcondLoop(
				rem,
				mode,
				env,
				stbl,
				lang,
				alCons(xarRenderStmts(alAt(fr, 1), mode, alAt(fr, 2), env, stbl, lang, nil), acc),
			)
		} else if alEq(tag, alSym("stmt")) {
			e := alAt(fr, 1)
			lvl := alAt(fr, 2)
			ip := xarIfParts(e)
			if (!(ip == nil)) {
				return xarRenderIfcondLoop(
					alCons([]any{alSym("if-chain"), alAt(ip, 0), alAt(ip, 1), alAt(ip, 2), lvl, true}, rem),
					mode,
					env,
					stbl,
					lang,
					acc,
				)
			} else if (pairp(e) && symbolp(alHead(e)) && alEq(alHead(e), alSym("cond"))) {
				return xarRenderIfcondLoop(
					alCons([]any{alSym("cond-chain"), alTail(e), lvl, true}, rem),
					mode,
					env,
					stbl,
					lang,
					acc,
				)
			} else {
				return xarRenderIfcondLoop(
					rem,
					mode,
					env,
					stbl,
					lang,
					alCons(xarRenderStmts([]any{e}, mode, lvl, env, stbl, lang, nil), acc),
				)
			}
		} else if alEq(tag, alSym("if-chain")) {
			tst := alAt(fr, 1)
			thn := alAt(fr, 2)
			els := alAt(fr, 3)
			lvl := alAt(fr, 4)
			isFirst := alAt(fr, 5)
			pad := xarLangIndent(lang, lvl)
			cstr := xarRenderCond(tst, env, stbl, lang)
			hdr := xarFmtIfHdr(
				pad,
				func() any {
					if alTruthy(isFirst) {
						return "if"
					} else if alEqual(lang, "py") {
						return "elif"
					} else {
						return "} else if"
					}
				}(),
				cstr,
				lang,
			)
			eip := xarIfParts(els)
			after := func() any {
				if (!(eip == nil)) {
					return alCons([]any{alSym("if-chain"), alAt(eip, 0), alAt(eip, 1), alAt(eip, 2), lvl, nil}, rem)
				} else if ((els == nil) && alEqual(mode, "void")) {
					if alEqual(lang, "py") {
						return rem
					} else {
						return alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)
					}
				} else {
					ehdr := func() any { if alEqual(lang, "py") { return alCat(pad, "else:\n") }; return alCat(pad, "} else {\n") }()
					r1 := func() any { if alEqual(lang, "py") { return rem }; return alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem) }()
					return alCons([]any{alSym("raw"), ehdr}, alCons([]any{alSym("stmt"), els, alWrap((lvl + 1))}, r1))
				}
			}()
			return xarRenderIfcondLoop(
				alCons([]any{alSym("stmt"), thn, alWrap((lvl + 1))}, after),
				mode,
				env,
				stbl,
				lang,
				alCons(hdr, acc),
			)
		} else {
			clauses := alAt(fr, 1)
			lvl := alAt(fr, 2)
			isFirst := alAt(fr, 3)
			if (!pairp(clauses)) {
				tail := func() any {
					if (!(alEqual(mode, "void"))) {
						pad := xarLangIndent(lang, lvl)
						retS := xarEmitRetStr(xarLitNil(lang), mode, alWrap((lvl + 1)), lang)
						if alEqual(lang, "py") {
							if alTruthy(isFirst) {
								return xarEmitRetStr(xarLitNil(lang), mode, lvl, lang)
							} else {
								return alCat(pad, "else:\n", retS)
							}
						} else {
							if alTruthy(isFirst) {
								return xarEmitRetStr(xarLitNil(lang), mode, lvl, lang)
							} else {
								return alCat(pad, "} else {\n", retS, pad, "}\n")
							}
						}
					} else if (alTruthy(isFirst) || alEqual(lang, "py")) {
						return ""
					} else {
						return alCat(xarLangIndent(lang, lvl), "}\n")
					}
				}()
				return xarRenderIfcondLoop(
					rem,
					mode,
					env,
					stbl,
					lang,
					func() any { if (alLen(tail) == 0) { return acc }; return alCons(tail, acc) }(),
				)
			} else {
				cl := alHead(clauses)
				crem := alTail(clauses)
				if (!pairp(cl)) {
					return xarRenderIfcondLoop(
						alCons([]any{alSym("cond-chain"), crem, lvl, isFirst}, rem),
						mode,
						env,
						stbl,
						lang,
						acc,
					)
				} else {
					tst := alHead(cl)
					body := func() any { if (alTail(cl) == nil) { return []any{tst} }; return alTail(cl) }()
					isElse := ((alEq(tst, true) && (alGet(xarEnvRmap(env), "t") == nil)) ||
						(pairp(tst) && alEq(alHead(tst), alSym("quote")) && alEq(alHead(alTail(tst)), true)))
					pad := xarLangIndent(lang, lvl)
					if alTruthy(isElse) {
						if alTruthy(isFirst) {
							return xarRenderIfcondLoop(xarIfcondPushBody(body, lvl, rem), mode, env, stbl, lang, acc)
						} else {
							hdr := func() any { if alEqual(lang, "py") { return alCat(pad, "else:\n") }; return alCat(pad, "} else {\n") }()
							r1 := func() any { if alEqual(lang, "py") { return rem }; return alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem) }()
							return xarRenderIfcondLoop(
								xarIfcondPushBody(body, alWrap((lvl + 1)), r1),
								mode,
								env,
								stbl,
								lang,
								alCons(hdr, acc),
							)
						}
					} else {
						cstr := xarRenderCond(tst, env, stbl, lang)
						hdr := xarFmtIfHdr(
							pad,
							func() any {
								if alTruthy(isFirst) {
									return "if"
								} else if alEqual(lang, "py") {
									return "elif"
								} else {
									return "} else if"
								}
							}(),
							cstr,
							lang,
						)
						return xarRenderIfcondLoop(
							xarIfcondPushBody(
								body,
								alWrap((lvl + 1)),
								alCons([]any{alSym("cond-chain"), crem, lvl, nil}, rem),
							),
							mode,
							env,
							stbl,
							lang,
							alCons(hdr, acc),
						)
					}
				}
			}
		}
	}
}

// If / Cond statement renderer (with elif / else if flattening!)
// Render nested `(if c a (if c2 b d))` statements as flat `if`/`elif`/`else` (or `if`/`else
// if`/`else`) chains in O(1) stack and O(N) time.
func xarRenderIfChain(tst any, thn any, els any, mode any, lvl any, env any, stbl any, lang any, isFirst any, acc any) any {
	return xarRenderIfcondLoop(
		[]any{[]any{alSym("if-chain"), tst, thn, els, lvl, isFirst}},
		mode,
		env,
		stbl,
		lang,
		acc,
	)
}

// Lower a statement-position `(cond ...)` into a flat `if`/`elif`/`else` chain, treating `(t ...)` as
// the final `else` branch in O(1) stack and O(N) time.
func xarRenderCondChain(clauses any, mode any, lvl any, env any, stbl any, lang any, isFirst any, acc any) any {
	return xarRenderIfcondLoop(
		[]any{[]any{alSym("cond-chain"), clauses, lvl, isFirst}},
		mode,
		env,
		stbl,
		lang,
		acc,
	)
}

// `case` statement helpers
// Check whether a `case` key is a literal (`nil`, `t`, integer, finite f64, or string) directly
// expressible in Python/Rust native `match`.
func xarPyLitKeyP(k any) any {
	return alOr(
		(k == nil),
		func() any {
			return alOr(
				alEq(k, true),
				func() any {
					return alOr(numberp(k), func() any { return alOr(xarFiniteF64P(k), func() any { return stringp(k) }) })
				},
			)
		},
	)
}

// Check whether every key in a multi-key `case` clause is a native-matchable literal.
func xarPyLitKeysP(ks any) any {
	if (ks == nil) {
		return true
	} else if (pairp(ks) && alTruthy(xarPyLitKeyP(alHead(ks)))) {
		return xarPyLitKeysP(alTail(ks))
	} else {
		return nil
	}
}

// Verify that a `case` form can emit native Python/Rust `match` (all literal keys, non-empty key
// lists, default only in last position).
func xarPyCaseMatchOkP(clauses any) any {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return nil
		} else {
			kpat := alHead(cl)
			if alTruthy(xarCaseDefaultP(kpat)) {
				return (alTail(clauses) == nil)
			} else if (kpat == nil) {
				return nil
			} else if pairp(kpat) {
				return alAnd(
					(!(kpat == nil)),
					func() any {
						return alAnd(xarPyLitKeysP(kpat), func() any { return xarPyCaseMatchOkP(alTail(clauses)) })
					},
				)
			} else {
				return alAnd(xarPyLitKeyP(kpat), func() any { return xarPyCaseMatchOkP(alTail(clauses)) })
			}
		}
	}
}

// Render a single literal `case` key into a Python `match` pattern token.
func xarPyLitPatStr(k any) any {
	if (k == nil) {
		return "None"
	} else if alEq(k, true) {
		return "True"
	} else if (numberp(k) || f64p(k)) {
		return xarNumLit(k, "py")
	} else if stringp(k) {
		return xarEscapeStr(k)
	} else {
		return "_"
	}
}

// Join multiple literal `case` keys into a Python `k1 | k2` OR-pattern.
func xarPyLitPatList(ks any, acc any) any {
	if (!pairp(ks)) {
		return stringJoin(reverse(acc), " | ")
	} else {
		return xarPyLitPatList(alTail(ks), alCons(xarPyLitPatStr(alHead(ks)), acc))
	}
}

// Emit Python 3.10+ `case` clauses for a literal-key `(case ...)`, adding a `case _: return None`
// default in value modes.
func xarRenderPyCaseMatch(clauses any, mode any, lvl any, env any, stbl any, hasElse any, acc any) any {
	if (!pairp(clauses)) {
		acc2 := func() any { if ((!alTruthy(hasElse)) && (!(alEqual(mode, "void")))) { return alCons(alCat(xarIndent(lvl), "case _:\n", xarEmitRetStr("None", mode, alWrap((lvl + 1)), "py")), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderPyCaseMatch(rem, mode, lvl, env, stbl, hasElse, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pstr := func() any { if alTruthy(isElse) { return "_" }; return xarPyLitPatList(xarCaseKeys(kpat), nil) }()
			hdr := alCat(xarIndent(lvl), "case ", pstr, ":\n")
			bstr := xarRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, "py", nil)
			return xarRenderPyCaseMatch(
				rem,
				mode,
				lvl,
				env,
				stbl,
				alOr(hasElse, func() any { return isElse }),
				alCons(bstr, alCons(hdr, acc)),
			)
		}
	}
}

// Lower `(case ...)` into an `if`/`elif`/`else` chain when keys include symbols, empty key lists, or
// a non-final default clause.
func xarRenderCaseIf(kvar any, clauses any, mode any, lvl any, env any, stbl any, lang any, first any, acc any) any {
	if (!pairp(clauses)) {
		if (!(alEqual(mode, "void"))) {
			pad := xarLangIndent(lang, lvl)
			if alEqual(lang, "py") {
				tail := func() any { if alTruthy(first) { return xarEmitRetStr("None", mode, lvl, lang) }; return alCat(pad, "else:\n", xarEmitRetStr("None", mode, alWrap((lvl + 1)), lang)) }()
				return bytesConcat(reverse(alCons(tail, acc)))
			} else {
				tail := func() any { if alTruthy(first) { return xarEmitRetStr(xarT12CaseFallback(lang), mode, lvl, lang) }; return alCat(pad, "} else {\n", xarEmitRetStr(xarT12CaseFallback(lang), mode, alWrap((lvl + 1)), lang), pad, "}\n") }()
				return bytesConcat(reverse(alCons(tail, acc)))
			}
		} else if (alTruthy(first) || alEqual(lang, "py")) {
			return bytesConcat(reverse(acc))
		} else {
			return bytesConcat(reverse(alCons(alCat(xarLangIndent(lang, lvl), "}\n"), acc)))
		}
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderCaseIf(kvar, rem, mode, lvl, env, stbl, lang, first, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pad := xarLangIndent(lang, lvl)
			if alTruthy(isElse) {
				if alTruthy(first) {
					b0 := xarRenderStmts(body, mode, lvl, env, stbl, lang, nil)
					return bytesConcat(reverse(alCons(b0, acc)))
				} else {
					hdr := func() any { if alEqual(lang, "py") { return alCat(pad, "else:\n") }; return alCat(pad, "} else {\n") }()
					bstr := xarRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, lang, nil)
					acc2 := alCons(bstr, alCons(hdr, acc))
					if alEqual(lang, "py") {
						return bytesConcat(reverse(acc2))
					} else {
						return bytesConcat(reverse(alCons(alCat(pad, "}\n"), acc2)))
					}
				}
			} else {
				keys := xarCaseKeys(kpat)
				eqOp := func() any { if alTruthy(xarStrEq2(lang, "js", "ts")) { return " === " }; return " == " }()
				orOp := func() any { if alEqual(lang, "py") { return " or " }; return " || " }()
				condS := func() any { if (keys == nil) { return xarLitFalse(lang) }; return xarCaseIfCond(kvar, keys, eqOp, orOp, lang, nil) }()
				hdr := func() any {
					if alEqual(lang, "py") {
						return alCat(pad, func() any { if alTruthy(first) { return "if " }; return "elif " }(), condS, ":\n")
					} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
						return alCat(pad, func() any { if alTruthy(first) { return "if (" }; return "} else if (" }(), condS, ") {\n")
					} else {
						return alCat(pad, func() any { if alTruthy(first) { return "if " }; return "} else if " }(), condS, " {\n")
					}
				}()
				bstr := xarRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, lang, nil)
				return xarRenderCaseIf(kvar, rem, mode, lvl, env, stbl, lang, nil, alCons(bstr, alCons(hdr, acc)))
			}
		}
	}
}

// Build a disjunction of equality checks (`k == key1 or k == key2`) for a `case`-as-`if` clause.
func xarCaseIfCond(kvar any, keys any, eqOp any, orOp any, lang any, acc any) any {
	if (!pairp(keys)) {
		return stringJoin(reverse(acc), orOp)
	} else {
		chk := func() any { if alEqual(lang, "py") { return alCat("al_equal(", kvar, ", ", xarRenderQuote(alHead(keys), lang), ")") }; return alCat(kvar, eqOp, xarRenderQuote(alHead(keys), lang)) }()
		return xarCaseIfCond(kvar, alTail(keys), eqOp, orOp, lang, alCons(chk, acc))
	}
}

// Emit stacked JS/TS `case <quoted-key>:` labels for a multi-key `case` branch.
func xarJsSwitchLabels(keys any, pad any, lang any, acc any) any {
	if (!pairp(keys)) {
		return bytesConcat(reverse(acc))
	} else {
		return xarJsSwitchLabels(
			alTail(keys),
			pad,
			lang,
			alCons(alCat(pad, "case ", xarRenderQuote(alHead(keys), lang), ":\n"), acc),
		)
	}
}

// Emit JS/TS `switch` cases, dropping unreachable clauses after `else`/`t` so JS `default:` semantics
// match Alien's ordered dispatch.
func xarRenderJsSwitch(clauses any, mode any, lvl any, env any, stbl any, lang any, hasDef any, acc any) any {
	if (!pairp(clauses)) {
		acc2 := func() any { if ((!alTruthy(hasDef)) && alEqual(mode, "ret")) { return alCons(alCat(xarLangIndent(lang, lvl), "default: {\n", xarLangIndent(lang, alWrap((lvl + 1))), "return null;\n", xarLangIndent(lang, lvl), "}\n"), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderJsSwitch(rem, mode, lvl, env, stbl, lang, hasDef, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pad := xarLangIndent(lang, lvl)
			keys := func() any { if alTruthy(isElse) { return nil }; return xarCaseKeys(kpat) }()
			if ((!alTruthy(isElse)) && (keys == nil)) {
				return xarRenderJsSwitch(rem, mode, lvl, env, stbl, lang, hasDef, acc)
			} else if (alTruthy(isElse) && alTruthy(hasDef)) {
				return xarRenderJsSwitch(nil, mode, lvl, env, stbl, lang, hasDef, acc)
			} else {
				lbls := func() any { if alTruthy(isElse) { return alCat(pad, "default:\n") }; return xarJsSwitchLabels(keys, pad, lang, nil) }()
				open := alCat(pad, "{\n")
				bstr := xarRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, lang, nil)
				brk := func() any { if (alEqual(mode, "void") && (!alTruthy(isElse))) { return alCat(xarLangIndent(lang, alWrap((lvl + 1))), "break;\n") }; return "" }()
				cls := alCat(pad, "}\n")
				return xarRenderJsSwitch(
					func() any { if alTruthy(isElse) { return nil }; return rem }(),
					mode,
					lvl,
					env,
					stbl,
					lang,
					alOr(hasDef, func() any { return isElse }),
					alCons(cls, alCons(brk, alCons(bstr, alCons(open, alCons(lbls, acc))))),
				)
			}
		}
	}
}

// Python PEP 634 `case 0:` / `case 1:` matches bool (`False`/`True`) and floats (`0.0`/`1.0`),
// so only use Python `match` for `case` when no numeric literal keys are present; otherwise use al_equal if-chain.
func xarPyCaseNoNumKeyP(k any) any {
	return ((k == nil) || alEq(k, true) || stringp(k))
}

func xarPyCaseNoNumKeysP(ks any) any {
	if (ks == nil) {
		return true
	} else if (pairp(ks) && alTruthy(xarPyCaseNoNumKeyP(alHead(ks)))) {
		return xarPyCaseNoNumKeysP(alTail(ks))
	} else {
		return nil
	}
}

func xarPyCaseMatchSafeP(clauses any) any {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return nil
		} else {
			kpat := alHead(cl)
			if alTruthy(xarCaseDefaultP(kpat)) {
				return (alTail(clauses) == nil)
			} else if (kpat == nil) {
				return nil
			} else if pairp(kpat) {
				return alAnd(xarPyCaseNoNumKeysP(kpat), func() any { return xarPyCaseMatchSafeP(alTail(clauses)) })
			} else {
				return alAnd(xarPyCaseNoNumKeyP(kpat), func() any { return xarPyCaseMatchSafeP(alTail(clauses)) })
			}
		}
	}
}

// Dispatch statement-position `(case ...)` to native Python/Rust `match`, JS/TS `switch`, or an
// `if`/`elif` fallback.
func xarRenderCaseStmt(key any, clauses any, mode any, lvl any, env any, stbl any, lang any) any {
	kstr := xarRenderExpr(key, env, stbl, lang)
	pad := xarLangIndent(lang, lvl)
	if alEqual(lang, "py") {
		if alTruthy(xarPyCaseMatchSafeP(clauses)) {
			return alCat(pad, "match ", kstr, ":\n", xarRenderPyCaseMatch(clauses, mode, alWrap((lvl + 1)), env, stbl, nil, nil))
		} else {
			kv, env2 := xarEnvAlloc(alSym("__xar_case_k"), env, "py", true)
			return alCat(pad, kv, " = ", kstr, "\n", xarRenderCaseIf(kv, clauses, mode, lvl, env2, stbl, "py", true, nil))
		}
	} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return alCat(pad, "switch (", kstr, ") {\n", xarRenderJsSwitch(clauses, mode, alWrap((lvl + 1)), env, stbl, lang, nil, nil), pad, "}\n")
	} else {
		if alTruthy(xarPyCaseMatchOkP(clauses)) {
			return alCat(pad, "match ", kstr, " {\n", xarRenderRustCaseMatch(clauses, mode, alWrap((lvl + 1)), env, stbl, nil, nil), pad, "}\n")
		} else {
			kv, env2 := xarEnvAlloc(alSym("__xar_case_k"), env, "rust", true)
			return alCat(pad, "let ", kv, " = ", kstr, ";\n", xarRenderCaseIf(kv, clauses, mode, lvl, env2, stbl, "rust", true, nil))
		}
	}
}

// Render a single literal `case` key into a Rust `match` pattern token.
func xarRustLitPatStr(k any) any {
	if (k == nil) {
		return "None"
	} else if alEq(k, true) {
		return "true"
	} else if (numberp(k) || f64p(k)) {
		return xarNumLit(k, "rust")
	} else if stringp(k) {
		return xarEscapeStr(k)
	} else {
		return "_"
	}
}

// Join multiple literal `case` keys into a Rust `k1 | k2` pattern.
func xarRustLitPatList(ks any, acc any) any {
	if (!pairp(ks)) {
		return stringJoin(reverse(acc), " | ")
	} else {
		return xarRustLitPatList(alTail(ks), alCons(xarRustLitPatStr(alHead(ks)), acc))
	}
}

// Emit Rust `match` arms for a literal-key `(case ...)`, appending an exhaustive `_ =>` arm when no
// default clause exists.
func xarRenderRustCaseMatch(clauses any, mode any, lvl any, env any, stbl any, hasElse any, acc any) any {
	if (!pairp(clauses)) {
		acc2 := func() any { if (!alTruthy(hasElse)) { return alCons(alCat(xarIndent(lvl), "_ => ", func() any { if alEqual(mode, "ret") { return "None,\n" }; return "{},\n" }()), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarRenderRustCaseMatch(rem, mode, lvl, env, stbl, hasElse, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pstr := func() any { if alTruthy(isElse) { return "_" }; return xarRustLitPatList(xarCaseKeys(kpat), nil) }()
			pad := xarIndent(lvl)
			hdr := alCat(pad, pstr, " => {\n")
			bstr := xarRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, "rust", nil)
			cls := alCat(pad, "}\n")
			return xarRenderRustCaseMatch(
				rem,
				mode,
				lvl,
				env,
				stbl,
				alOr(hasElse, func() any { return isElse }),
				alCons(cls, alCons(bstr, alCons(hdr, acc))),
			)
		}
	}
}

// Render `match` clauses against an already-bound scrutinee variable, choosing native `match` or
// `if`-chain per target.
func xarRenderMatchClausesOnVar(mv any, clauses any, mode any, lvl any, env2 any, stbl any, lang any, isAdt any) any {
	if alEqual(lang, "py") {
		if alTruthy(xarPyMatchAllOkInP(clauses, env2, stbl)) {
			return alCat(xarLangIndent(lang, lvl), "match ", mv, ":\n", xarRenderPyMatchClauses(clauses, mode, alWrap((lvl + 1)), env2, stbl, isAdt, nil))
		} else {
			return xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, "py", true, isAdt, nil)
		}
	} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
		return xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, lang, true, isAdt, nil)
	} else if alTruthy(xarRustMatchAllOkInP(clauses, env2, stbl)) {
		return alCat(xarLangIndent(lang, lvl), "match ", mv, " {\n", xarRenderRustMatchClauses(clauses, mode, alWrap((lvl + 1)), env2, stbl, isAdt, nil, nil), xarLangIndent(lang, lvl), "}\n")
	} else {
		return xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, "rust", true, isAdt, nil)
	}
}

// Evaluate a `match` scrutinee once and dispatch its clauses to Python `match`, Rust `match`, or a
// JS/TS/fallback `if`-chain.
func xarRenderMatchStmt(scrut any, clauses any, mode any, lvl any, env any, stbl any, lang any) any {
	sstr := xarRenderExpr(scrut, env, stbl, lang)
	pad := xarLangIndent(lang, lvl)
	isAdt := xarMatchAdtInP(clauses, env, stbl)
	if alEqual(lang, "py") {
		if alTruthy(xarPyMatchAllOkInP(clauses, env, stbl)) {
			return alCat(pad, "match ", sstr, ":\n", xarRenderPyMatchClauses(clauses, mode, alWrap((lvl + 1)), env, stbl, isAdt, nil))
		} else {
			mv, env2 := xarEnvAlloc(alSym("__xar_m"), env, "py", true)
			return alCat(pad, mv, " = ", sstr, "\n", xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, "py", true, isAdt, nil))
		}
	} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
		mv, env2 := xarEnvAlloc(alSym("__xar_m"), env, lang, true)
		return alCat(pad, "const ", mv, " = ", sstr, ";\n", xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stbl, lang, true, isAdt, nil))
	} else if alTruthy(xarRustMatchAllOkInP(clauses, env, stbl)) {
		stblM := func() any { if ((!(stbl == nil)) && (alHas(stbl, "__cur_bounds") || alHas(stbl, "__has_traits"))) { return alPut(stbl, "__cur_match_scrut_ty", xarInferArgTy(scrut, stbl)) }; return stbl }()
		return alCat(pad, "match ", sstr, " {\n", xarRenderRustMatchClauses(clauses, mode, alWrap((lvl + 1)), env, stblM, isAdt, nil, nil), pad, "}\n")
	} else {
		mv, env2 := xarEnvAlloc(alSym("__xar_m"), env, "rust", true)
		stblM := func() any { if ((!(stbl == nil)) && (alHas(stbl, "__cur_bounds") || alHas(stbl, "__has_traits"))) { return alPut(stbl, "__cur_match_scrut_ty", xarInferArgTy(scrut, stbl)) }; return stbl }()
		return alCat(pad, "let ", mv, " = ", sstr, ";\n", xarRenderIfMatchClauses(mv, clauses, mode, lvl, env2, stblM, "rust", true, isAdt, nil))
	}
}

// Render an actor `(recv-match ...)` statement using `recv()` or `recv_timeout(...)` with optional
// `:after` timeout handling.
func xarRenderRecvMatchStmt(clauses any, mode any, lvl any, env any, stbl any, lang any) any {
	pcls, hasAfter, toE, abody := xarSplitRecvClauses(clauses, nil)
	pad := xarLangIndent(lang, lvl)
	isAdt := xarMatchAdtInP(pcls, env, stbl)
	stblR := func() any { if alEqual(lang, "rust") { return xarStblClearMatchScrut(stbl) }; return stbl }()
	if (!alTruthy(hasAfter)) {
		mv, env2 := xarEnvAlloc(alSym("__xar_msg"), env, lang, true)
		if alEqual(lang, "py") {
			return alCat(pad, mv, " = recv()  # recv-match\n", func() any { if (pcls == nil) { return xarEmitPass(mode, lvl, lang) }; return xarRenderMatchClausesOnVar(mv, pcls, mode, lvl, env2, stbl, lang, isAdt) }())
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			return alCat(pad, "const ", mv, " = recv(); // recv-match\n", func() any { if (pcls == nil) { return xarEmitPass(mode, lvl, lang) }; return xarRenderMatchClausesOnVar(mv, pcls, mode, lvl, env2, stbl, lang, isAdt) }())
		} else {
			return alCat(pad, "let ", mv, " = recv(); // recv-match\n", func() any { if (pcls == nil) { return xarEmitPass(mode, lvl, lang) }; return xarRenderMatchClausesOnVar(mv, pcls, mode, lvl, env2, stblR, lang, isAdt) }())
		}
	} else {
		msgv, env1 := xarEnvAlloc(alSym("__xar_msg"), env, lang, true)
		mv, env2 := xarEnvAlloc(alSym("__xar_m"), env1, lang, true)
		tstr := xarRenderExpr(toE, env, stbl, lang)
		pad1 := xarLangIndent(lang, alWrap((lvl + 1)))
		astr := xarRenderStmts(abody, mode, alWrap((lvl + 1)), env1, stbl, lang, nil)
		mstr := func() any { if (pcls == nil) { return xarEmitPass(mode, alWrap((lvl + 1)), lang) }; return xarRenderMatchClausesOnVar(mv, pcls, mode, alWrap((lvl + 1)), env2, stblR, lang, isAdt) }()
		if alEqual(lang, "py") {
			return alCat(pad, msgv, " = recv_timeout(", tstr, ")  # recv-match\n", pad, "if ", msgv, " is None:\n", astr, pad, "else:\n", func() any { if (pcls == nil) { return "" }; return alCat(pad1, mv, " = ", msgv, "[1]\n") }(), mstr)
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			return alCat(pad, "const ", msgv, " = recvTimeout(", tstr, "); // recv-match\n", pad, "if (", msgv, " === null) {\n", astr, pad, "} else {\n", func() any { if (pcls == nil) { return "" }; return alCat(pad1, "const ", mv, " = ", msgv, "[1];\n") }(), mstr, pad, "}\n")
		} else {
			astr2 := xarRenderStmts(abody, mode, alWrap((lvl + 2)), env1, stbl, "rust", nil)
			mstr2 := func() any { if (pcls == nil) { return xarEmitPass(mode, alWrap((lvl + 2)), lang) }; return xarRenderMatchClausesOnVar(mv, pcls, mode, alWrap((lvl + 2)), env2, stblR, "rust", isAdt) }()
			pad2 := xarLangIndent(lang, alWrap((lvl + 2)))
			return alCat(pad, "let ", msgv, " = recv_timeout(", tstr, "); // recv-match\n", pad, "match ", msgv, " {\n", pad1, "None => {\n", astr2, pad1, "}\n", pad1, "Some(", mv, ") => {\n", func() any { if (pcls == nil) { return pad2 }; return "" }(), mstr2, pad1, "}\n", pad, "}\n")
		}
	}
}

// Return true if any statement in a sequence emits block-level local declarations.
func xarStmtsAnyNeedBlockP(xs any, wrapArena any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xarStmtNeedsBlockP(alHead(xs), wrapArena)) {
		return true
	} else {
		return xarStmtsAnyNeedBlockP(alTail(xs), wrapArena)
	}
}

// Return true when B is a valid 2-element `(var expr)` binding pair with a binder symbol.
// local
func xarMonadicPairBndP(b any) bool {
	return (pairp(b) &&
		pairp(alTail(b)) &&
		(alTail(alTail(b)) == nil) &&
		symbolp(alHead(b)) &&
		(!(alHead(b) == nil)) &&
		(!(alEq(alHead(b), true))))
}

// Return true when BNDS is a proper list of valid `(var expr)` binding pairs.
// local
func xarMonadicPairBndsP(bnds any) bool {
	if (bnds == nil) {
		return true
	} else if (pairp(bnds) && alTruthy(xarMonadicPairBndP(alHead(bnds)))) {
		return xarMonadicPairBndsP(alTail(bnds))
	} else {
		return nil
	}
}

// Parse `(let-result|let-some [(C1 C2)] ((v e) ...) body...)`, returning `(values ok bnds body)`.
// local
func xarMonadicParseAdtLet(args any) (any, any, any) {
	if (!pairp(args)) {
		return nil, nil, nil
	} else {
		a0 := alHead(args)
		rem := alTail(args)
		hasCtors := (pairp(a0) &&
			pairp(alTail(a0)) &&
			(alTail(alTail(a0)) == nil) &&
			symbolp(alHead(a0)) &&
			(!(alHead(a0) == nil)) &&
			(!(alEq(alHead(a0), true))) &&
			symbolp(alHead(alTail(a0))) &&
			(!(alHead(alTail(a0)) == nil)) &&
			(!(alEq(alHead(alTail(a0)), true))))
		if alTruthy(hasCtors) {
			if (pairp(rem) &&
				pairp(alTail(rem)) &&
				alTruthy(xarProperListP(alTail(rem))) &&
				alTruthy(xarMonadicPairBndsP(alHead(rem)))) {
				return true, alHead(rem), alTail(rem)
			} else {
				return nil, nil, nil
			}
		} else if (pairp(rem) && alTruthy(xarProperListP(rem)) && alTruthy(xarMonadicPairBndsP(a0))) {
			return true, a0, rem
		} else {
			return nil, nil, nil
		}
	}
}

// Parse bare or module-qualified `os-let`, `os-try`, `let-result`, or `let-some` forms into `(values kind pfx bnds body)`.
// local
func xarMonadicParse(expr any) (any, any, any, any) {
	if (!(pairp(expr) && symbolp(alHead(expr)))) {
		return "", "", nil, nil
	} else {
		pfx, bare := xarBareHead(alStr(alHead(expr)))
		args := alTail(expr)
		if alEqual(bare, "os-let") {
			if (pairp(args) &&
				pairp(alTail(args)) &&
				alTruthy(xarProperListP(alTail(args))) &&
				alTruthy(xarMonadicPairBndsP(alHead(args)))) {
				return "os-let", pfx, alHead(args), alTail(args)
			} else {
				return "", "", nil, nil
			}
		} else if alEqual(bare, "os-try") {
			if (pairp(args) &&
				pairp(alTail(args)) &&
				alTruthy(xarProperListP(alTail(args))) &&
				alTruthy(xarMonadicPairBndP(alHead(args)))) {
				return "os-try", pfx, []any{alHead(args)}, alTail(args)
			} else {
				return "", "", nil, nil
			}
		} else if alTruthy(xarStrEq2(bare, "let-result", "let-some")) {
			ok, bnds, body := xarMonadicParseAdtLet(args)
			if alTruthy(ok) {
				return bare, pfx, bnds, body
			} else {
				return "", "", nil, nil
			}
		} else {
			return "", "", nil, nil
		}
	}
}

// Return true when EXPR is a structurally valid bare or qualified `os-let`/`os-try`/`let-result`/`let-some` form.
func xarMonadicFormP(expr any) bool {
	kind, _, _, _ := xarMonadicParse(expr)
	return (alLen(kind) > 0)
}

// Format the optional module qualifier prefix (`os::` in Rust, `os.` in Py/JS/TS, or `""` if bare).
// local
func xarMonadicQual(pfx string, env any, lang string) string {
	if (alLen(pfx) == 0) {
		return ""
	} else {
		al := func() any { if (env == nil) { return nil }; return xarEnvAliases(env) }()
		tsAl := func() any { if (alEqual(lang, "ts") && (!(al == nil))) { return alGet(al, alCat("__ts_alias_", stringDowncase(pfx))) }; return nil }()
		q := func() any { if (!(tsAl == nil)) { return tsAl }; return xarFmtModPath(pfx, lang, xarEnvKw(env)) }()
		return alCat(q, func() any { if alEqual(lang, "rust") { return "::" }; return "." }())
	}
}

// Wrap one rendered monadic RHS expression for `os-let`, `os-try`, `let-result`, or `let-some`.
// local
func xarMonadicWrapRhs(kind string, qual string, rstr string, lang string) string {
	if alEqual(kind, "os-let") {
		return alCat(qual, func() any { if alTruthy(xarIsCamel(lang)) { return "osStep(" }; return "os_step(" }(), rstr, ")")
	} else if alEqual(kind, "os-try") {
		return alCat(qual, func() any { if alTruthy(xarIsCamel(lang)) { return "osTry(" }; return "os_try(" }(), rstr, ")")
	} else if alEqual(lang, "rust") {
		needsP := alOr(
			alAnd((alLen(rstr) >= 3), func() any { return stringEqAt(rstr, 0, "if ") }),
			func() any {
				return ((alLen(rstr) > 0) && (alAt(rstr, 0) == 45))
			},
		)
		if alTruthy(needsP) {
			return alCat("(", rstr, ")?")
		} else {
			return alCat(rstr, "?")
		}
	} else if alEqual(kind, "let-result") {
		return alCat(func() any { if alTruthy(xarIsCamel(lang)) { return "unwrapOk(" }; return "unwrap_ok(" }(), rstr, ")")
	} else {
		return alCat(func() any { if alTruthy(xarIsCamel(lang)) { return "unwrapSome(" }; return "unwrap_some(" }(), rstr, ")")
	}
}

// Allocate a sequential monadic binder, keeping `_` unrenamed in Python/Rust while deduplicating in JS/TS.
// local
func xarMonadicAllocVar(vsym any, env any, lang string) any {
	dedup := func() any { if (symbolp(vsym) && alEqual(alStr(vsym), "_") && (!(alTruthy(xarStrEq2(lang, "js", "ts"))))) { return nil }; return true }()
	return xarEnvAllocWild(vsym, env, lang, dedup)
}

// Emit the one-line explanatory comment heading a flattened monadic binding block.
// local
func xarMonadicComment(kind string, pad string, lang string) string {
	pfx := func() any { if alEqual(lang, "py") { return "# " }; return "// " }()
	if alEqual(kind, "os-let") {
		return alCat(pad, pfx, "os-let: sequential kernel requests (exits 1 on capability denial)\n")
	} else if alEqual(kind, "let-result") {
		return alCat(pad, pfx, "let-result: short-circuits on Err\n")
	} else if alEqual(kind, "let-some") {
		return alCat(pad, pfx, "let-some: short-circuits on None\n")
	} else {
		return ""
	}
}

// Sequentially bind monadic `(var rhs)` pairs in `env` at indentation level `lvl`.
// local
func xarMonadicEmitLoop(bnds any, kind string, qual string, lvl int64, env any, stbl any, lang string, acc any) (any, any) {
	if (bnds == nil) {
		return env, bytesConcat(reverse(acc))
	} else {
		b := alHead(bnds)
		vsym := alHead(b)
		rhs := alHead(alTail(b))
		rstr := xarRenderExpr(rhs, env, stbl, lang)
		wrapped := xarMonadicWrapRhs(kind, qual, rstr, lang)
		nm, env2 := xarMonadicAllocVar(vsym, env, lang)
		pad := xarLangIndent(lang, lvl)
		line := xarEmitLetLine(nm, wrapped, nil, nil, pad, lang)
		return xarMonadicEmitLoop(alTail(bnds), kind, qual, lvl, env2, stbl, lang, alCons(line, acc))
	}
}

// Flatten `os-let`, `os-try`, `let-result`, or `let-some` into sequential statements at level `lvl`.
// local
func xarRenderMonadicStmt(expr any, mode any, lvl int64, env any, stbl any, lang string, acc any) any {
	kind, pfx, bnds, body := xarMonadicParse(expr)
	qual := xarMonadicQual(pfx, env, lang)
	pad := xarLangIndent(lang, lvl)
	cmt := func() any { if (bnds == nil) { return "" }; return xarMonadicComment(kind, pad, lang) }()
	env2, bstr := xarMonadicEmitLoop(bnds, kind, qual, lvl, env, stbl, lang, nil)
	hdr := alCat(cmt, bstr)
	return xarRenderStmts(
		body,
		mode,
		lvl,
		env2,
		stbl,
		lang,
		func() any { if (alLen(hdr) == 0) { return acc }; return alCons(hdr, acc) }(),
	)
}

// Lower expression-position monadic bindings in Python into nested immediately invoked lambdas.
// local
func xarPyMonadicExprLoop(bnds any, kind string, qual string, body any, env any, stbl any) any {
	if (bnds == nil) {
		return xarRenderPrognExpr(body, env, stbl, "py")
	} else {
		b := alHead(bnds)
		vsym := alHead(b)
		rhs := alHead(alTail(b))
		rstr := xarRenderExpr(rhs, env, stbl, "py")
		wrapped := xarMonadicWrapRhs(kind, qual, rstr, "py")
		nm, env2 := xarEnvAllocWild(vsym, env, "py", true)
		inner := xarPyMonadicExprLoop(alTail(bnds), kind, qual, body, env2, stbl)
		return xarPyFmtIifeLambda(nm, inner, wrapped)
	}
}

// Lower expression-position `os-let`/`os-try`/`let-result`/`let-some` in Python via nested lambdas.
func xarPyMonadicExpr(expr any, env any, stbl any) any {
	kind, pfx, bnds, body := xarMonadicParse(expr)
	return xarPyMonadicExprLoop(bnds, kind, xarMonadicQual(pfx, env, "py"), body, env, stbl)
}

// Return true when a non-tail statement emits block-level local declarations that need `{ ... }`
// scoping in brace-delimited targets (JS/TS/Rust/Go) to avoid duplicate bindings across siblings.
func xarStmtNeedsBlockP(expr any, wrapArena any) any {
	if (pairp(expr) && symbolp(alHead(expr))) {
		hn := alStr(alHead(expr))
		if (alEqual(hn, "let") ||
			alEqual(hn, "par-let") ||
			alEqual(hn, "let*") ||
			alEqual(hn, "mv-let") ||
			alEqual(hn, "bind") ||
			alEqual(hn, "->>") ||
			alEqual(hn, "match") ||
			alEqual(hn, "case") ||
			alEqual(hn, "recv-match") ||
			alTruthy(xarMonadicFormP(expr))) {
			return true
		} else if alEqual(hn, "progn") {
			return xarStmtsAnyNeedBlockP(alTail(expr), wrapArena)
		} else if (alTruthy(wrapArena) && alEqual(hn, "with-arena")) {
			return xarStmtsAnyNeedBlockP(alTail(expr), wrapArena)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Emit the arena annotation and target-specific block while preserving return mode.
// local
func xarRenderStmtArena(args any, mode any, lvl int64, env any, stbl any, lang string, acc XarStrlist) string {
	pad := xarLangIndent(lang, lvl)
	cbody := func() any { if (args == nil) { return []any{nil} }; return args }()
	if alEqual(lang, "py") {
		return bytesConcat(reverse(alCons(alCat(pad, "# with-arena\n", xarRenderStmts(cbody, mode, lvl, env, stbl, "py", nil)), acc)))
	} else if (alTruthy(xarStrEq2(lang, "js", "ts")) && (!(alEqual(mode, "result")))) {
		pad1 := xarLangIndent(lang, alWrap((lvl + 1)))
		bstr := xarRenderStmts(cbody, mode, alWrap((lvl + 1)), env, stbl, lang, nil)
		return bytesConcat(reverse(alCons(alCat(pad, "{\n", pad1, "// with-arena\n", bstr, pad, "}\n"), acc)))
	} else if alEqual(lang, "rust") {
		pad1 := xarLangIndent(lang, alWrap((lvl + 1)))
		bstr := xarRenderStmts(cbody, mode, alWrap((lvl + 1)), env, stbl, "rust", nil)
		return bytesConcat(reverse(alCons(alCat(pad, "{\n", pad1, "// with-arena\n", bstr, pad, "}\n"), acc)))
	} else {
		return bytesConcat(reverse(alCons(alCat(pad, "// with-arena\n", xarRenderStmts(cbody, mode, lvl, env, stbl, lang, nil)), acc)))
	}
}

// Emit the target exception boundary with its return-value handling.
// local
func xarRenderStmtCatchReturn(args any, mode any, lvl int64, env any, stbl any, lang string, acc XarStrlist) string {
	pad := xarLangIndent(lang, lvl)
	cbody := func() any { if (args == nil) { return []any{nil} }; return args }()
	bstr := xarRenderStmts(cbody, mode, alWrap((lvl + 1)), env, stbl, lang, nil)
	s := func() any {
		if alEqual(lang, "py") {
			return alCat(pad, "try:\n", bstr, pad, "except ReturnVal as _rv:\n", xarIndent(alWrap((lvl + 1))), func() any {
				if alEqual(mode, "ret") {
					return "return _rv.value\n"
				} else if alEqual(mode, "result") {
					return "result = _rv.value\n"
				} else {
					return "_rv.value\n"
				}
			}())
		} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
			return alCat(pad, "try {\n", bstr, pad, "} catch (_rv) {\n", xarIndent2(alWrap((lvl + 1))), func() any { if alEqual(mode, "ret") { return "return _rv;\n" }; return "void _rv;\n" }(), pad, "}\n")
		} else {
			return alCat(pad, "catch_return(|| {\n", bstr, pad, "})\n")
		}
	}()
	return bytesConcat(reverse(alCons(s, acc)))
}

// Render statement sequences, flattening tail bindings and sequencing in constant stack space.
func xarRenderStmts(stmts any, mode any, lvl any, env any, stbl any, lang any, acc any) any {
	if (!pairp(stmts)) {
		return bytesConcat(reverse(alCons(xarEmitPass(mode, lvl, lang), acc)))
	} else {
		cur := alHead(stmts)
		rem := alTail(stmts)
		if pairp(rem) {
			s1 := func() any {
				if ((!(alEqual(lang, "py"))) && alTruthy(xarStmtNeedsBlockP(cur, nil))) {
					pad := xarLangIndent(lang, lvl)
					return alCat(pad, "{\n", xarRenderStmts([]any{cur}, "void", alWrap((lvl + 1)), env, stbl, lang, nil), pad, "}\n")
				} else {
					return xarRenderStmts([]any{cur}, "void", lvl, env, stbl, lang, nil)
				}
			}()
			return xarRenderStmts(rem, mode, lvl, env, stbl, lang, alCons(s1, acc))
		} else if (pairp(cur) && symbolp(alHead(cur))) {
			hn := alStr(alHead(cur))
			args := alTail(cur)
			if alEqual(hn, "progn") {
				if (args == nil) {
					return bytesConcat(reverse(alCons(xarEmitPass(mode, lvl, lang), acc)))
				} else {
					return xarRenderStmts(args, mode, lvl, env, stbl, lang, acc)
				}
			} else if alEqual(hn, "with-arena") {
				return xarRenderStmtArena(args, mode, lvl, env, stbl, lang, acc)
			} else if (alTruthy(xarStrEq2(hn, "let", "par-let")) && pairp(args)) {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				isPar := alEqual(hn, "par-let")
				pad := xarLangIndent(lang, lvl)
				if (!alTruthy(xarProperListP(bnds))) {
					return xarRenderStmts(body, mode, lvl, env, stbl, lang, acc)
				} else {
					dedup := true
					pbnds, env2 := xarLetPrepLoop(bnds, env, env, stbl, lang, dedup, nil)
					cmt := func() any { if alTruthy(isPar) { return alCat(pad, func() any { if alEqual(lang, "py") { return "# par-let\n" }; return "// par-let\n" }()) }; return "" }()
					bstr := alCat(cmt, xarEmitLetBnds(pbnds, lvl, lang, nil))
					stbl2 := xarT15PjtrLetTys(stbl, bnds, nil, env, lang)
					return xarRenderStmts(body, mode, lvl, env2, stbl2, lang, alCons(bstr, acc))
				}
			} else if (alEqual(hn, "let*") && pairp(args)) {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				if (!alTruthy(xarProperListP(bnds))) {
					return xarRenderStmts(body, mode, lvl, env, stbl, lang, acc)
				} else {
					env2, bstr := xarLetstarEmitLoop(bnds, lvl, env, stbl, lang, nil)
					stbl2 := xarT15PjtrLetTys(stbl, bnds, true, env, lang)
					return xarRenderStmts(body, mode, lvl, env2, stbl2, lang, alCons(bstr, acc))
				}
			} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) && pairp(args) && pairp(alTail(args))) {
				vars := alHead(args)
				prod := alHead(alTail(args))
				body := func() any { if (alTail(alTail(args)) == nil) { return []any{nil} }; return alTail(alTail(args)) }()
				env2, bstr := xarEmitMvlet(vars, prod, lvl, env, stbl, lang)
				stbl2 := xarT15PjtrMvletTys(stbl, vars, prod, lang)
				return xarRenderStmts(body, mode, lvl, env2, stbl2, lang, alCons(bstr, acc))
			} else if alEqual(hn, "if") {
				n := xarProperListLen(args)
				if (n < 2) {
					return bytesConcat(reverse(alCons(xarEmitPass(mode, lvl, lang), acc)))
				} else {
					tst := alHead(args)
					thn := alHead(alTail(args))
					els := func() any { if (n >= 3) { return alHead(alTail(alTail(args))) }; return nil }()
					s := xarRenderIfChain(tst, thn, els, mode, lvl, env, stbl, lang, true, nil)
					return bytesConcat(reverse(alCons(s, acc)))
				}
			} else if alEqual(hn, "cond") {
				s := xarRenderCondChain(args, mode, lvl, env, stbl, lang, true, nil)
				return bytesConcat(reverse(alCons(s, acc)))
			} else if alEqual(hn, "->>") {
				return xarRenderStmts([]any{xarDesugarThread(args, env)}, mode, lvl, env, stbl, lang, acc)
			} else if (alEqual(hn, "case") && pairp(args)) {
				s := xarRenderCaseStmt(alHead(args), alTail(args), mode, lvl, env, stbl, lang)
				return bytesConcat(reverse(alCons(s, acc)))
			} else if (alEqual(hn, "match") && pairp(args)) {
				s := xarRenderMatchStmt(alHead(args), alTail(args), mode, lvl, env, stbl, lang)
				return bytesConcat(reverse(alCons(s, acc)))
			} else if (alEqual(hn, "recv-match") && pairp(args)) {
				s := xarRenderRecvMatchStmt(args, mode, lvl, env, stbl, lang)
				return bytesConcat(reverse(alCons(s, acc)))
			} else if alEqual(hn, "error") {
				pad := xarLangIndent(lang, lvl)
				vals := xarRenderExprList(args, env, stbl, lang, nil)
				argS := func() any { if (vals == nil) { return "\"error\"" }; return stringJoin(vals, ", ") }()
				line := func() any {
					if alEqual(lang, "py") {
						return alCat(pad, "raise RuntimeError(", argS, ")\n")
					} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
						return alCat(pad, "throw new Error(", argS, ");\n")
					} else {
						return alCat(pad, "panic!(\"{}\", ", alListHeadOr(vals, "\"error\""), ");\n")
					}
				}()
				return bytesConcat(reverse(alCons(line, acc)))
			} else if alEqual(hn, "catch-return") {
				return xarRenderStmtCatchReturn(args, mode, lvl, env, stbl, lang, acc)
			} else if alEqual(hn, "return-val") {
				pad := xarLangIndent(lang, lvl)
				vstr := func() any { if (args == nil) { return xarLitNil(lang) }; return xarRenderExpr(alHead(args), env, stbl, lang) }()
				line := func() any {
					if alEqual(lang, "py") {
						return alCat(pad, "raise ReturnVal(", vstr, ")\n")
					} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
						return alCat(pad, "throw ", vstr, ";\n")
					} else {
						return alCat(pad, "return ", vstr, ";\n")
					}
				}()
				return bytesConcat(reverse(alCons(line, acc)))
			} else if alEqual(hn, "values") {
				vals := xarRenderExprList(args, env, stbl, lang, nil)
				vstr := func() any {
					if (xarProperListLen(vals) == 1) {
						return alHead(vals)
					} else if alTruthy(xarStrEq2(lang, "js", "ts")) {
						return alCat("[", stringJoin(vals, ", "), "]")
					} else if (xarProperListLen(vals) == 0) {
						return "()"
					} else {
						return alCat("(", stringJoin(vals, ", "), ")")
					}
				}()
				return bytesConcat(reverse(alCons(xarEmitRetStr(vstr, mode, lvl, lang), acc)))
			} else if ((alGet(xarEnvRmap(env), hn) == nil) && alTruthy(xarMonadicFormP(cur))) {
				return xarRenderMonadicStmt(cur, mode, lvl, env, stbl, lang, acc)
			} else {
				estr := xarRenderExpr(cur, env, stbl, lang)
				return bytesConcat(reverse(alCons(xarEmitRetStr(estr, mode, lvl, lang), acc)))
			}
		} else {
			estr := xarRenderExpr(cur, env, stbl, lang)
			return bytesConcat(reverse(alCons(xarEmitRetStr(estr, mode, lvl, lang), acc)))
		}
	}
}

// Unwrap a typed `&rest` annotation to the per-element type every target's variadic syntax expects:
// a bare type alias is expanded first (so `(type Ids (list i64))` yields `i64`, never `Vec<Ids>`),
// `(list T)`, `(vec T)`, and `(pvec T)` yield `T`, and a bare or empty sequence annotation yields
// `any` so the element type is never wrapped in a sequence twice.
func xarRestElemTy(ty any, env any, stbl any) any {
	ety := xarExpandTyAlias(ty, env, stbl, 8)
	if (symbolp(ety) &&
		alTruthy(func() any {
			nm := stringDowncase(alStr(ety))
			return (alEqual(nm, "list") || alEqual(nm, "vec") || alEqual(nm, "vector") || alEqual(nm, "pvec"))
		}())) {
		return alSym("any")
	} else if (pairp(ety) &&
		symbolp(alHead(ety)) &&
		alTruthy(xarProperListP(ety)) &&
		alTruthy(func() any {
			hn := stringDowncase(alStr(alHead(ety)))
			return (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec"))
		}())) {
		if pairp(alTail(ety)) {
			return alHead(alTail(ety))
		} else {
			return alSym("any")
		}
	} else {
		return ty
	}
}

// Bind function parameters in lexical scope while collecting rendered types, `&rest`/dotted
// variadic flags, parameter refinement predicates, and `!unique` notes.
func xarBindTypedParamsRest(ps any, isMacro any, env any, stbl any, lang any, accN any, accT any, accP any, accU any) any {
	kw := xarEnvKw(env)
	if (ps == nil) {
		return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
	} else if (pairp(ps) && symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		if pairp(alTail(ps)) {
			sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(alTail(ps)))
			nm, env2 := xarEnvAllocWild(sym, env, lang, true)
			stblR := func() any { if alEqual(lang, "rust") { return xarStblRustDyn(stbl, lang) }; return stbl }()
			tys := func() any { if alTruthy(hasTy) { return xarRenderTypeIn(xarRestElemTy(ty, env, stbl), lang, kw, env, stblR) }; return nil }()
			naccP := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
			naccU := func() any { if (alTruthy(hasTy) && alTruthy(xarTyIsUniqueP(ty))) { return alCons(alCat(nm, ": ", alStr(ty)), accU) }; return accU }()
			return alValues(reverse(alCons(nm, accN)), reverse(alCons(tys, accT)), true, reverse(naccP), reverse(naccU), env2)
		} else {
			return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
		}
	} else if pairp(ps) {
		sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(ps))
		nm, env2 := xarEnvAllocWild(sym, env, lang, true)
		tys := func() any { if alTruthy(hasTy) { return xarT21BorView(ty, lang, kw, env, stbl) }; return nil }()
		naccP := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
		naccU := func() any { if (alTruthy(hasTy) && alTruthy(xarTyIsUniqueP(ty))) { return alCons(alCat(nm, ": ", alStr(ty)), accU) }; return accU }()
		return xarBindTypedParamsRest(
			alTail(ps),
			isMacro,
			env2,
			stbl,
			lang,
			alCons(nm, accN),
			alCons(tys, accT),
			naccP,
			naccU,
		)
	} else if symbolp(ps) {
		nm, env2 := xarEnvAllocWild(ps, env, lang, true)
		return alValues(reverse(alCons(nm, accN)), reverse(alCons(nil, accT)), isMacro, reverse(accP), reverse(accU), env2)
	} else {
		return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
	}
}

// Bind function parameters and return `(values param-names param-types has-rest new-env)` without
// refinement or uniqueness lists (non-macro).
func xarBindTypedParamsLoop(ps any, env any, stbl any, lang any, accN any, accT any) (any, any, any, any) {
	nms, tys, hasRest, _, _, env2 := xarBindTypedParamsRest(ps, nil, env, stbl, lang, accN, accT, nil, nil)
	return nms, tys, hasRest, env2
}

// Bind parameter names and variadic rest flag in lexical scope, discarding type annotations (used for
// untyped lambdas).
func xarBindParams(ps any, env any, stbl any, lang any) (any, any, any) {
	nms, _, hasRest, env2 := xarBindTypedParamsLoop(ps, env, stbl, lang, nil, nil)
	return nms, hasRest, env2
}

// Format Python function parameters, emitting `*name` for trailing `&rest` params and `: Type` where
// annotated.
func xarFmtPyParamsEx(pnames any, ptypes any, hasRest any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		pfx := func() any { if (alTruthy(hasRest) && (alTail(pnames) == nil)) { return "*" }; return "" }()
		entry := func() any { if (ty == nil) { return alCat(pfx, nm) }; return alCat(pfx, nm, ": ", ty) }()
		return xarFmtPyParamsEx(alTail(pnames), alTail(ptypes), hasRest, alCons(entry, acc))
	}
}

// Format JavaScript function parameters, emitting `...name` for a trailing `&rest` parameter.
func xarFmtJsParams(pnames any, hasRest any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		entry := func() any { if (alTruthy(hasRest) && (alTail(pnames) == nil)) { return alCat("...", nm) }; return nm }()
		return xarFmtJsParams(alTail(pnames), hasRest, alCons(entry, acc))
	}
}

// Format TypeScript function parameters, emitting `...name: readonly T[]` for trailing `&rest` params
// and defaulting untyped params to `unknown`.
func xarFmtTsParamsEx(pnames any, ptypes any, hasRest any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		et := func() any { if (ty == nil) { return "unknown" }; return ty }()
		isRest := alAnd(hasRest, func() any { return (alTail(pnames) == nil) })
		entry := func() any {
			if alTruthy(isRest) {
				arr := func() any {
					if (alTruthy(xarStrContainsP(et, "=>")) ||
						alTruthy(xarStrContainsP(et, " | ")) ||
						((alLen(et) >= 9) && alEqual(alSub(et, 0, 9), "readonly "))) {
						return alCat("readonly (", et, ")[]")
					} else {
						return alCat("readonly ", et, "[]")
					}
				}()
				return alCat("...", nm, ": ", arr)
			} else {
				return alCat(nm, ": ", et)
			}
		}()
		return xarFmtTsParamsEx(alTail(pnames), alTail(ptypes), hasRest, alCons(entry, acc))
	}
}

// Format TypeScript function parameters, defaulting untyped parameters to `unknown`.
func xarFmtTsParams(pnames any, ptypes any, acc any) any {
	return xarFmtTsParamsEx(pnames, ptypes, nil, acc)
}

// Format Rust function parameters, wrapping typed `&rest` params in `Vec<T>` and defaulting untyped
// parameters to `Val`.
func xarFmtRustParamsEx(pnames any, ptypes any, hasRest any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		isRest := alAnd(hasRest, func() any { return (alTail(pnames) == nil) })
		rt := func() any {
			if (ty == nil) {
				return "Val"
			} else if alTruthy(isRest) {
				return alCat("Vec<", ty, ">")
			} else {
				return ty
			}
		}()
		return xarFmtRustParamsEx(alTail(pnames), alTail(ptypes), hasRest, alCons(alCat(nm, ": ", rt), acc))
	}
}

// Extend a function's lexical scope with `result -> result` so `(ensures ...)` postconditions
// reference the captured return value.
func xarMakeEnsEnv(env any, lang any) any {
	rmap := xarEnvRmap(env)
	used := xarEnvUsed(env)
	kw := xarEnvKw(env)
	return []any{
		alPut(rmap, "result", "result"),
		alPut(used, "result", true),
		kw,
		xarEnvCurmod(env),
		xarEnvAliases(env),
		xarEnvUnqual(env),
	}
}

// Copy key/value entries from a map into a module-context map under a given key prefix (`__al_` or
// `__uq_`).
func xarCtxAddKvLoop(m any, pfx any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xarCtxAddKvLoop(m, pfx, alTail(ks), alPut(acc, alCat(pfx, alHead(ks)), alGet(m, alHead(ks))))
	}
}

// Project the module, alias, and unqualified-import fields of a render environment into the flat map
// format expected by type-context lookups.
func xarEnvToModCtx(env any) any {
	if (env == nil) {
		return map[any]any{}
	} else {
		cm := xarEnvCurmod(env)
		al := xarEnvAliases(env)
		uq := xarEnvUnqual(env)
		c0 := func() any { if (cm == nil) { return map[any]any{} }; return alPut(map[any]any{}, "__curmod", cm) }()
		c1 := func() any { if (al == nil) { return c0 }; return xarCtxAddKvLoop(al, "__al_", mapKeys(al), c0) }()
		if (uq == nil) {
			return c1
		} else {
			return xarCtxAddKvLoop(uq, "__uq_", mapKeys(uq), c1)
		}
	}
}

// Register explicitly listed `:only` symbols from an `(import ...)` in the unqualified-import lookup
// map.
func xarEnvAddOnly(uq any, tm any, xs any) any {
	if (xs == nil) {
		return uq
	} else if pairp(xs) {
		return xarEnvAddOnly(
			func() any { if symbolp(alHead(xs)) { return alPut(uq, stringDowncase(alStr(alHead(xs))), tm) }; return uq }(),
			tm,
			alTail(xs),
		)
	} else {
		return uq
	}
}

// Tail-recursively map a list of lowercased member names to their defining inline module.
func xarEnvAddKeys(uq any, tm any, ks any) any {
	if (ks == nil) {
		return uq
	} else {
		return xarEnvAddKeys(alPut(uq, alHead(ks), tm), tm, alTail(ks))
	}
}

// Reserve sanitized imported identifier names in the `used` set so local variables do not collide
// with imported symbols.
func xarAddUsedIdents(ks any, lang any, kw any, used any) any {
	if (ks == nil) {
		return used
	} else {
		return xarAddUsedIdents(
			alTail(ks),
			lang,
			kw,
			alPut(used, xarSanitizeIdent(alHead(ks), lang, kw), true),
		)
	}
}

// Bind disambiguated TypeScript external `:only` imported symbols in `rmap` when hoisted aliases
// needed a `_2` suffix to avoid colliding with another external import or inline module root.
func xarTsBindOnlyRmap(onlys any, tm any, kw any, stbl any, rmap any) any {
	if (!pairp(onlys)) {
		return rmap
	} else {
		s := alHead(onlys)
		if symbolp(s) {
			raw := alStr(s)
			san := xarSanitizeIdent(raw, "ts", kw)
			chosen := func() any { if (stbl == nil) { return san }; return alMapGetOr(stbl, alCat("__ts_ext_only_", tm, ":", san), san) }()
			rm1 := func() any { if alEqual(chosen, san) { return rmap }; return alPut(rmap, raw, chosen) }()
			return xarTsBindOnlyRmap(alTail(onlys), tm, kw, stbl, rm1)
		} else {
			return xarTsBindOnlyRmap(alTail(onlys), tm, kw, stbl, rmap)
		}
	}
}

// Apply an `(import ...)` form to the lexical scope environment, updating aliases, unqualified
// imports, disambiguated TypeScript external import bindings, and reserved `used` names.
func xarEnvApplyImport(env any, f any, stbl any, lang any) any {
	if (!(pairp(alTail(f)) && symbolp(alHead(alTail(f))))) {
		return env
	} else {
		tm := stringDowncase(alStr(alHead(alTail(f))))
		hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
		apfx := func() any { if alTruthy(hasAl) { return stringDowncase(alStr(alias)) }; return tm }()
		kw := xarEnvKw(env)
		al0 := xarEnvAliases(env)
		al1a := alPut(func() any { if (al0 == nil) { return map[any]any{} }; return al0 }(), apfx, tm)
		isTsExt := (alEqual(lang, "ts") && (!(alTruthy(xarInlineModP(tm, stbl)))))
		hasOnlyL := alAnd(
			hasOn,
			func() any {
				return alAnd(xarProperListP(onlys), func() any { return (!(onlys == nil)) })
			},
		)
		al1 := func() any {
			if (alTruthy(isTsExt) && (!alTruthy(hasOnlyL))) {
				wantId := func() any { if alTruthy(hasAl) { return xarSanitizeIdent(alStr(alias), "ts", kw) }; return xarSanitizeIdent(alStr(alHead(alTail(f))), "ts", kw) }()
				chosen := func() any { if (stbl == nil) { return wantId }; return alMapGetOr(stbl, alCat("__ts_ext_id_", tm, ":", wantId), wantId) }()
				return alPut(al1a, alCat("__ts_alias_", apfx), chosen)
			} else {
				return al1a
			}
		}()
		rm1 := func() any { if (alTruthy(isTsExt) && alTruthy(hasOnlyL)) { return xarTsBindOnlyRmap(onlys, tm, kw, stbl, xarEnvRmap(env)) }; return xarEnvRmap(env) }()
		uq0 := func() any {
			m := xarEnvUnqual(env)
			if (m == nil) {
				return map[any]any{}
			} else {
				return m
			}
		}()
		uq1 := func() any {
			if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) {
				return xarEnvAddOnly(uq0, tm, onlys)
			} else if alTruthy(hasAl) {
				return uq0
			} else {
				expAll := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exp_all_", tm)) }()
				exps := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exps_", tm)) }()
				if ((!alTruthy(expAll)) && (!(exps == nil))) {
					return xarEnvAddKeys(uq0, tm, mapKeys(exps))
				} else {
					defs := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_defs_", tm)) }()
					if (defs == nil) {
						return uq0
					} else {
						return xarEnvAddKeys(uq0, tm, mapKeys(defs))
					}
				}
			}
		}()
		u1 := xarAddUsedIdents(mapKeys(uq1), lang, kw, xarEnvUsed(env))
		u2 := alPut(u1, xarSanitizeIdent(apfx, lang, kw), true)
		return []any{rm1, u2, kw, xarEnvCurmod(env), al1, uq1}
	}
}

// Render `(requires ...)` or `(ensures ...)` contract clauses as Python `assert` or Rust
// `debug_assert!` statements.
func xarRenderContractAsserts(exprs any, kind any, env any, stbl any, lang any, acc any) any {
	if (exprs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		es := xarRenderCond(alHead(exprs), env, stbl, lang)
		line := func() any { if alEqual(lang, "py") { return alCat("    assert ", es, ", \"", kind, "\"\n") }; return alCat("    debug_assert!(", es, ");\n") }()
		return xarRenderContractAsserts(alTail(exprs), kind, env, stbl, lang, alCons(line, acc))
	}
}

// Format contract predicates as sanitized JSDoc `@requires` / `@ensures` tags for JS and TS.
func xarJsdocContractTags(exprs any, tag any, env any, stbl any, lang any, acc any) any {
	if (exprs == nil) {
		return reverse(acc)
	} else {
		es := xarSanitizeComment(xarRenderCond(alHead(exprs), env, stbl, lang), true)
		return xarJsdocContractTags(alTail(exprs), tag, env, stbl, lang, alCons(alCat("@", tag, " ", es), acc))
	}
}

// Assemble a single-line JSDoc `/** ... */` block combining `@param` (with a `...` rest marker on a
// variadic tail), `@returns`, `@caps`, `@unique`, and contract tags.
func xarJsJsdocTags(pnames any, ptypes any, hasRet any, retTy any, hasRest any, extraTags any, acc any) any {
	if (pnames == nil) {
		acc1 := xarRevAppend(extraTags, acc)
		acc2 := func() any { if alTruthy(hasRet) { return alCons(alCat("@returns {", retTy, "}"), acc1) }; return acc1 }()
		if (acc2 == nil) {
			return ""
		} else {
			return alCat("/** ", xarSanitizeComment(stringJoin(reverse(acc2), " "), true), " */\n")
		}
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		dots := func() any { if (alTruthy(hasRest) && (alTail(pnames) == nil)) { return "..." }; return "" }()
		return xarJsJsdocTags(
			alTail(pnames),
			alTail(ptypes),
			hasRet,
			retTy,
			hasRest,
			extraTags,
			func() any { if (ty == nil) { return acc }; return alCons(alCat("@param {", dots, ty, "} ", nm), acc) }(),
		)
	}
}

// Render `(decreases ...)` termination measures as indented comments at the top of a function body.
func xarRenderDecreasesComments(decs any, env any, stbl any, lang any, acc any) any {
	if (decs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		es := xarSanitizeComment(xarRenderExpr(alHead(decs), env, stbl, lang), nil)
		pad := xarLangIndent(lang, 1)
		cmt := func() any { if alEqual(lang, "py") { return "# decreases: " }; return "// decreases: " }()
		line := alCat(pad, cmt, es, "\n")
		return xarRenderDecreasesComments(alTail(decs), env, stbl, lang, alCons(line, acc))
	}
}

// Render a function's static capability annotation (`!caps: ...`) as a preceding header comment for
// Python and Rust.
func xarRenderCapComment(capS any, lang any) any {
	if ((capS == nil) || (alLen(capS) == 0)) {
		return ""
	} else {
		cmt := func() any { if alEqual(lang, "py") { return "# " }; return "// " }()
		clean := xarSanitizeComment(capS, nil)
		return alCat(cmt, "!caps: ", clean, "\n")
	}
}

// Render `!unique` ownership annotations on parameters and return types as a preceding header comment
// for Python and Rust.
func xarRenderUniqComment(uniqNotes any, lang any) any {
	if (uniqNotes == nil) {
		return ""
	} else {
		cmt := func() any { if alEqual(lang, "py") { return "# " }; return "// " }()
		return alCat(cmt, "!unique: ", xarSanitizeComment(stringJoin(uniqNotes, ", "), nil), "\n")
	}
}

// Allocate function parameters cleanly without colliding with top-level `used` names, then merge
// top-level `used` back for the body, keeping the parameter env's own entries (including the
// `__xar_loc_*` shadow markers) so a parameter always masks a same-named global.
func xarBindDefunParamsKeepUsed(params any, isMacro any, env0 any, stbl any, lang any) (any, any, any, any, any, any) {
	topUsed := xarEnvUsed(env0)
	paramEnv0 := xarEnvWithUsed(env0, map[any]any{})
	pnames, ptypes, hasRest, paramReqs, uniqPs, env1Raw := xarBindTypedParamsRest(params, isMacro, paramEnv0, stbl, lang, nil, nil, nil, nil)
	env1 := xarEnvWithUsed(
		env1Raw,
		xarMergeUsedLoop(pnames, xarMergeUsedLoop(xarEnvLocMarks(xarEnvUsed(env1Raw)), topUsed)),
	)
	return pnames, ptypes, hasRest, paramReqs, uniqPs, env1
}

// Render a `def`/`defun`/`def-`/`defun-local`/`defmacro` form with optional generic type parameters,
// effect parameters, gradual types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
// Extend a declaration's own type-parameter map with the enclosing scope's parameters (a
// parameterized impl's `A`, or a trait's type variable spelled `Self`), own parameters winning.
func xarOuterTpset(otps any, onames any, kw any, tpset any) any {
	if (otps == nil) {
		return tpset
	} else {
		nm := alHead(otps)
		base := func() any { if (tpset == nil) { return map[any]any{} }; return tpset }()
		return xarOuterTpset(
			alTail(otps),
			onames,
			kw,
			func() any { if alHas(base, nm) { return base }; return alPut(base, nm, alMapGetOr(func() any { if (onames == nil) { return map[any]any{} }; return onames }(), nm, xarPascalIdent(nm, kw))) }(),
		)
	}
}

// Render one definition. A symbol table carrying `__outer_tparams` (and optional `__outer_tp_names`)
// scopes and bounds those enclosing type parameters without declaring them on this definition.
func xarRenderDefunEnvEx(form any, isLocal any, isMacro any, env0 any, stbl any, lang any) any {
	_, fnRaw, tparams0 := xarSplitFnHdr(alHead(alTail(form)))
	tparamsAll, evars := xarPartitionTparams(tparams0)
	lenvs := xarT12LenTparams(form, tparamsAll)
	tparams := xarT12StripLenTps(tparamsAll, lenvs, nil)
	params := alHead(alTail(alTail(form)))
	rest := alTail(alTail(alTail(form)))
	kw := xarEnvKw(env0)
	cm := xarEnvCurmod(env0)
	cmap := xarHdrConstraints(alHead(alTail(form)))
	inTraitImpl := ((!(stbl == nil)) && alHas(stbl, "__in_trait_impl"))
	baseFn0 := xarSanitizeIdent(fnRaw, lang, kw)
	baseFn := func() any { if (alEqual(lang, "rust") && alEqual(baseFn0, "_")) { return "_wild" }; return baseFn0 }()
	fnName := func() any { if ((!(cm == nil)) && alTruthy(xarStrEq2(lang, "py", "js"))) { return xarFixIdentHead(alCat(xarModFlatPfx(cm, lang, kw), "__", baseFn), kw) }; return baseFn }()
	modCtx := xarEnvToModCtx(env0)
	tvars, tpset0 := xarDisambigTparams(tparams, kw, nil)
	outer := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__outer_tparams") }()
	otps := xarTparamStrs(outer, nil)
	onames := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__outer_tp_names") }()
	tpset := xarT12TpsetWithLens(xarOuterTpset(otps, onames, kw, tpset0), lenvs)
	stblIn := func() any { if (outer == nil) { return stbl }; return alDel(alDel(stbl, "__outer_tparams"), "__outer_tp_names") }()
	evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
	bounds := xarTparamBounds(tparams, cmap, nil)
	hasBounds := xarAnyBoundsP(bounds)
	allTps := xarAppendFast(otps, tparams)
	allBounds := xarTparamBounds(allTps, xarHdrConstraintsLoop(outer, cmap), nil)
	hasAllBounds := xarAnyBoundsP(allBounds)
	bnote := func() any { if alTruthy(hasBounds) { return xarBoundsNoteIn(tvars, bounds, env0, stbl, kw, lang, nil) }; return "" }()
	stblTp0 := xarStblWithEvset(xarStblWithTpset(stblIn, tpset), evset)
	stblTp1 := func() any { if alTruthy(hasAllBounds) { return xarStblWithBoundsIn(stblTp0, env0, allTps, allBounds, tpset) }; return stblTp0 }()
	stblTp2 := xarT18RustFnTypes(lang, rest, hasAllBounds, stblTp1, params)
	tgenPy0 := xarPyTgen(tvars, bounds, env0, stbl, kw, nil)
	tgenTs0 := xarBrTgen(tvars, bounds, env0, stbl, kw, "ts", nil)
	tgenRs := xarBrTgen(tvars, bounds, env0, stbl, kw, "rust", nil)
	reqCmt := func() any { if (alTruthy(hasBounds) && alEqual(lang, "py") && alTruthy(xarMultiBoundP(bounds))) { return alCat("# requires: ", xarSanitizeComment(bnote, true), "\n") }; return "" }()
	tmplAcc0 := func() any {
		if (tvars == nil) {
			return nil
		} else {
			base := []any{alCat("@template ", stringJoin(tvars, ", "))}
			if (alLen(bnote) > 0) {
				return xarAppendFast(base, []any{alCat("@requires ", xarSanitizeComment(bnote, true))})
			} else {
				return base
			}
		}
	}()
	tgenPy, tgenTs, wPs, wDocs, rsWhere, stblTp := xarT15PjtrDefunWhere(
	alHead(alTail(form)),
	params,
	env0,
	stblTp2,
	lang,
	kw,
	tgenPy0,
	tgenTs0,
	tpset,
)
	tgenBr := func() any { if alEqual(lang, "rust") { return tgenRs }; return tgenTs }()
	tmplAcc := xarAppendFast(tmplAcc0, wDocs)
	hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body := xarSplitDefunPartsEv(rest, evset)
	retTyExpr, hasRpred, rpred := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx) }; return alValues(nil, nil, nil) }()
	pnames, ptypes, hasRest, paramReqs, uniqPs, env1 := xarBindDefunParamsKeepUsed(params, isMacro, env0, stblTp, lang)
	reqs := xarAppendFast(paramReqs, reqs0)
	ens := func() any { if alTruthy(hasRpred) { return alCons(rpred, ens0) }; return ens0 }()
	retTy := func() any { if alTruthy(hasRet) { return xarRenderTypeIn(retTyExpr, lang, kw, env1, stblTp) }; return nil }()
	uniqAll := func() any { if (alTruthy(hasRet) && alTruthy(xarTyIsUniqueP(retTyExpr))) { return xarAppendFast(uniqPs, []any{alCat("-> ", alStr(retTyExpr))}) }; return uniqPs }()
	capS := func() any {
		if alTruthy(hasCap) {
			return xarFmtCapSpec(capSpec)
		} else if (!(evars == nil)) {
			return stringJoin(evars, " ")
		} else {
			return nil
		}
	}()
	capTag := func() any { if (capS == nil) { return nil }; return []any{alCat("@caps ", xarSanitizeComment(capS, true))} }()
	uniqTag := func() any { if (uniqAll == nil) { return nil }; return []any{alCat("@unique ", xarSanitizeComment(stringJoin(uniqAll, ", "), true))} }()
	ensEnv := xarMakeEnsEnv(env1, lang)
	decS := xarRenderDecreasesComments(decs, env1, stblTp, lang, nil)
	pstr0 := func() any {
		if alEqual(lang, "py") {
			return xarFmtPyParamsEx(pnames, ptypes, hasRest, nil)
		} else if alEqual(lang, "ts") {
			return xarFmtTsParamsEx(pnames, ptypes, hasRest, nil)
		} else if alEqual(lang, "rust") {
			return xarFmtRustParamsEx(pnames, ptypes, hasRest, nil)
		} else {
			return xarFmtJsParams(pnames, hasRest, nil)
		}
	}()
	pstr := xarT15PjtrPrependParams(wPs, pstr0)
	locCmt := func() any {
		if alTruthy(inTraitImpl) {
			return ""
		} else if alTruthy(isMacro) {
			if alEqual(lang, "py") {
				return "# macro\n"
			} else {
				return "// macro\n"
			}
		} else if alTruthy(isLocal) {
			if alEqual(lang, "py") {
				return "# local\n"
			} else {
				return "// local\n"
			}
		} else {
			return ""
		}
	}()
	if alEqual(lang, "py") {
		capCmt := xarRenderCapComment(capS, "py")
		uniqCmt := xarRenderUniqComment(uniqAll, "py")
		retAnn := func() any { if alTruthy(hasRet) { return alCat(" -> ", retTy) }; return "" }()
		reqS := xarRenderContractAsserts(reqs, "requires", env1, stblTp, "py", nil)
		bstr := func() any { if (ens == nil) { return xarRenderStmts(body, "ret", 1, env1, stblTp, "py", nil) }; return alCat(xarRenderStmts(body, "result", 1, env1, stblTp, "py", nil), xarRenderContractAsserts(ens, "ensures", ensEnv, stblTp, "py", nil), "    return result\n") }()
		return alCat(locCmt, reqCmt, capCmt, uniqCmt, "def ", fnName, tgenPy, "(", pstr, ")", retAnn, ":\n", decS, reqS, bstr, "\n")
	} else if alEqual(lang, "js") {
		ctags := xarAppendFast(
			capTag,
			xarAppendFast(
				uniqTag,
				xarAppendFast(
					xarJsdocContractTags(reqs, "requires", env1, stblTp, "js", nil),
					xarJsdocContractTags(ens, "ensures", ensEnv, stblTp, "js", nil),
				),
			),
		)
		jsdoc := xarJsJsdocTags(pnames, ptypes, hasRet, retTy, hasRest, ctags, tmplAcc)
		bstr := xarRenderStmts(body, "ret", 1, env1, stblTp, lang, nil)
		return alCat(locCmt, jsdoc, "function ", fnName, "(", pstr, ") {\n", decS, bstr, "}\n\n")
	} else if alEqual(lang, "ts") {
		exp2 := func() any { if (alTruthy(isLocal) || alTruthy(inTraitImpl)) { return "" }; return "export " }()
		retAnn := func() any { if alTruthy(hasRet) { return retTy }; return "unknown" }()
		ctags := xarAppendFast(
			capTag,
			xarAppendFast(
				uniqTag,
				xarAppendFast(
					xarJsdocContractTags(reqs, "requires", env1, stblTp, "ts", nil),
					xarJsdocContractTags(ens, "ensures", ensEnv, stblTp, "ts", nil),
				),
			),
		)
		jsdoc := func() any { if (ctags == nil) { return "" }; return alCat("/** ", xarSanitizeComment(stringJoin(ctags, " "), true), " */\n") }()
		bstr := xarRenderStmts(body, "ret", 1, env1, stblTp, lang, nil)
		return alCat(locCmt, jsdoc, exp2, "function ", fnName, tgenBr, "(", pstr, "): ", retAnn, " {\n", decS, bstr, "}\n\n")
	} else {
		stblRs := xarT21RustBorVars(params, stblTp)
		capCmt := xarRenderCapComment(capS, "rust")
		uniqCmt := xarRenderUniqComment(uniqAll, "rust")
		pub := func() any { if (alTruthy(isLocal) || alTruthy(inTraitImpl)) { return "" }; return "pub " }()
		retAnn := func() any { if alTruthy(hasRet) { return retTy }; return "Val" }()
		reqS := xarRenderContractAsserts(reqs, "requires", env1, stblRs, "rust", nil)
		bstr := func() any {
			if (ens == nil) {
				return xarRenderStmts(body, "ret", 1, env1, stblRs, "rust", nil)
			} else {
				resBind := func() any { if (alTail(body) == nil) { return alCat("    let result = ", xarIndentCont(xarRenderExpr(alHead(body), env1, stblRs, "rust"), "    "), ";\n") }; return alCat("    let result = {\n", xarRenderStmts(body, "ret", 2, env1, stblRs, "rust", nil), "    };\n") }()
				return alCat(resBind, xarRenderContractAsserts(ens, "ensures", ensEnv, stblRs, "rust", nil), "    result\n")
			}
		}()
		return alCat(locCmt, reqCmt, capCmt, uniqCmt, pub, "fn ", fnName, tgenBr, "(", pstr, ") -> ", retAnn, rsWhere, " {\n", decS, reqS, bstr, "}\n\n")
	}
}

// Render a `def`/`defun`/`def-`/`defun-local` form with optional generic type parameters, gradual
// types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
func xarRenderDefunEnv(form any, isLocal any, env0 any, stbl any, lang any) any {
	return xarRenderDefunEnvEx(form, isLocal, nil, env0, stbl, lang)
}

// Sanitize struct/variant field names and render their optional gradual types within the active
// scope.
func xarPrepStructFieldsIn(fields any, env any, stbl any, lang any, kw any, accN any, accT any) (any, any) {
	if (!pairp(fields)) {
		return reverse(accN), reverse(accT)
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		fnm := xarSanitizeIdent(alStr(fsym), lang, kw)
		fty := func() any { if alTruthy(hasTy) { return xarRenderTypeIn(ty, lang, kw, env, stbl) }; return nil }()
		return xarPrepStructFieldsIn(alTail(fields), env, stbl, lang, kw, alCons(fnm, accN), alCons(fty, accT))
	}
}

// Convert generic type-parameter names into keyword-safe PascalCase identifiers (e.g. `a` -> `A`).
func xarPascalTparams(tparams any, kw any, acc any) any {
	if (tparams == nil) {
		return reverse(acc)
	} else {
		return xarPascalTparams(alTail(tparams), kw, alCons(xarPascalIdent(alHead(tparams), kw), acc))
	}
}

// Render a `struct`/`defstruct` declaration as a frozen Python dataclass, frozen JS class, TS
// interface, or Rust struct plus its `make_*` constructor.
func xarRenderDefstructEnv(form any, env any, stbl any, lang any) any {
	_, snameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	cname := xarLookupPascalIn(snameRaw, env, stbl, kw, lang)
	tvars, tpset := xarDisambigTparams(tparams, kw, nil)
	stblTp := xarStblRustDyn(xarStblWithHdrParams(stbl, tpset, tparams), lang)
	tgenPy := func() any { if (tvars == nil) { return "" }; return alCat("(Generic[", stringJoin(tvars, ", "), "])") }()
	tgenBr := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	fields := xarStructFieldsCtx(
		form,
		stblTp,
		func() any { if (tpset == nil) { return map[any]any{} }; return tpset }(),
		xarEnvToModCtx(env),
	)
	fnames, ftypes := xarPrepStructFieldsIn(fields, env, stblTp, lang, kw, nil, nil)
	if alEqual(lang, "py") {
		flines := func() any { if (fnames == nil) { return "    pass\n" }; return xarPjtrMFmtFields(fnames, ftypes, "object", "    ", "\n", "", nil) }()
		return alCat("@dataclass(frozen=True)\nclass ", cname, tgenPy, ":\n", flines, "\n")
	} else if alEqual(lang, "js") {
		tmpl := func() any { if (tvars == nil) { return "" }; return alCat("/** @template ", stringJoin(tvars, ", "), " */\n") }()
		args := stringJoin(fnames, ", ")
		assigns := xarJsStructAssigns(fnames, nil)
		return alCat(tmpl, "class ", cname, " {\n  constructor(", args, ") {\n", assigns, "    Object.freeze(this);\n  }\n}\n\n")
	} else if alEqual(lang, "ts") {
		flines := xarPjtrMFmtFields(fnames, ftypes, "unknown", "  readonly ", ";\n", "", nil)
		return alCat("export interface ", cname, tgenBr, " {\n", flines, "}\n\n")
	} else {
		flines := xarPjtrMFmtFields(fnames, ftypes, "Val", "    pub ", ",\n", "", nil)
		return alCat(xarT18bRustStructDerive(form, env, stbl), "pub struct ", cname, tgenBr, " {\n", flines, "}\n\n", xarRustStructCtor(snameRaw, cname, tgenBr, fnames, ftypes, env, kw))
	}
}

// Emit the Rust `make_*` struct constructor (the counterpart of the Go and Erlang ones) so rendered
// `(make-X ...)` calls resolve, skipping it when the program defines that function itself.
func xarRustStructCtor(snameRaw any, cname any, tgen any, fnames any, ftypes any, env any, kw any) any {
	makeRaw := alCat("make-", snameRaw)
	if (!(alGet(xarEnvRmap(env), makeRaw) == nil)) {
		return ""
	} else {
		return alCat("pub fn ", xarSanitizeIdent(makeRaw, "rust", kw), tgen, "(", xarPjtrMFmtFields(fnames, ftypes, "Val", "", "", ", ", nil), ") -> ", cname, tgen, " {\n", "    ", cname, " {", func() any { if (fnames == nil) { return "" }; return alCat(" ", stringJoin(fnames, ", "), " ") }(), "}\n}\n\n")
	}
}

// Scoped symbol table and rendered spelling of a trait's type variable: inside a Rust trait it is
// `Self`, every other target binds it to a PascalCase type parameter. Keep top-level `(fn ...)`
// parameters as `impl Fn(...)` in Rust so trait declarations match their `impl` blocks.
func xarTraitTpStbl(tyvar any, lang any, kw any, stbl any) (any, any) {
	if alEqual(tyvar, "") {
		return stbl, ""
	} else {
		tv := func() any { if alEqual(lang, "rust") { return "Self" }; return xarPascalIdent(tyvar, kw) }()
		return xarStblWithTpset(stbl, alPut(map[any]any{}, tyvar, tv)), tv
	}
}

