// [Alien pure view (go) | 38 fns, 0 structs | 0 effectful]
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
func alValues(xs ...any) []any { return xs }

// Build a field-tracked raw C-ABI struct/array region at byte offsets 0, 8, 16, ... (untagged pointer, po = 0).
// Undeclared offsets read as secret fail-closed (`ms = t, cs = t`). Returns `(values c ptr-av)`.
func xctEntryCStruct(c XaiCfgMap, fs []any, id string) (any, any) {
	c2, m := xctEntryCFields(c, fs, id, 0, 0, map[any]any{})
	return xctFldInit(alPut(xctRgPut(c2, id, true, true, nil, "obj"), "sspec", true), id, m), xctWithPo(xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, id, true), nil), 0)
}

// Populate field-map slots at 8-byte offsets `off` for raw C struct fields `fs`: `(values c slots)`.
// local
func xctEntryCFields(c XaiCfgMap, fs []any, id string, off int64, k int64, m XctAmap) (any, any) {
	if (fs == nil) {
		return c, m
	} else {
		c2, v := xctEntryCField(c, alHead(fs), alCat(id, ".", alStr(k)))
		return xctEntryCFields(c2, alTail(fs), id, alWrap((off + 8)), alWrap((k + 1)), alPut(m, off, v))
	}
}

// Abstract value of one raw C-struct field spec (`p` public i64, `x` secret i64, `b` borrowed secret raw buffer,
// `B` borrowed public raw buffer, integer `N` exact public constant, or nested `c[...]`): `(values c av)`.
// local
func xctEntryCField(c XaiCfgMap, f any, id string) any {
	if pairp(f) {
		return xctEntryCStruct(c, nth(1, f), id)
	} else if numberp(f) {
		return alValues(c, xctConst(f))
	} else if alEqual(f, "p") {
		return alValues(c, xctPub())
	} else if alEqual(f, "x") {
		return alValues(c, xctSec())
	} else if alEqual(f, "b") {
		return xctEntryAv(c, "rawbuf-s", id, true)
	} else if alEqual(f, "B") {
		return xctEntryAv(c, "rawbuf-p", id, nil)
	} else {
		return alValues(c, xctTop())
	}
}

// Level A transfer for `l.alloca (i N)`: creates a fresh field-tracked stack region whose unwritten bytes read as
// secret (`ms = t, cs = t`, empty `fld` map) and returns an untagged public pointer at object position 0.
func xctEvalAlloca(c XaiCfgMap, dst string, args []any) XaiCfgMap {
	n := func() any { if pairp(args) { return xctImm(alHead(args)) }; return nil }()
	site := alCat(alGet(c, "fn"), "@al@", dst)
	if ((n == nil) || (n < 1) || (n > 65536)) {
		return xctViol(c, alCat(xctWhere(c), ": invalid l.alloca size (fail closed)"))
	} else {
		return xctDef(
			xctFldInit(xctRgPut(c, site, true, true, nil, "obj"), site, map[any]any{}),
			dst,
			xctWithPo(xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, site, true), nil), 0),
		)
	}
}

// Byte width of an AIR-L vector type `(type (v T N))` or `(type (vec T N))`, or 0 (fail closed) when unrecognized.
// local
func xctVtypeBytes(tform any) int64 {
	if (pairp(tform) && alEqual(xavAirId(alHead(tform)), "type") && pairp(alTail(tform))) {
		vt := alHead(alTail(tform))
		vk := func() any { if pairp(vt) { return xavAirId(alHead(vt)) }; return "" }()
		if (pairp(vt) &&
			(alEqual(vk, "v") || alEqual(vk, "vec")) &&
			(xavListLen(vt) == 3) &&
			numberp(nth(2, vt)) &&
			(nth(2, vt) > 0)) {
			el := xavAirId(nth(1, vt))
			eb := func() any {
				if (alEqual(el, "i8") || alEqual(el, "u8")) {
					return 1
				} else if (alEqual(el, "i16") || alEqual(el, "u16")) {
					return 2
				} else if (alEqual(el, "i32") || alEqual(el, "u32") || alEqual(el, "f32")) {
					return 4
				} else if (alEqual(el, "i64") ||
					alEqual(el, "u64") ||
					alEqual(el, "f64") ||
					alEqual(el, "val") ||
					alEqual(el, "ptr")) {
					return 8
				} else {
					return 0
				}
			}()
			if (eb > 0) {
				return alWrap((eb * nth(2, vt)))
			} else {
				return 0
			}
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Level A transfer for `v.load ((type V) base off)`: checks base & offset public, reads vector bytes using exact width.
func xctEvalVload(c XaiCfgMap, dsts []any, args []any) XaiCfgMap {
	if (xavListLen(args) < 3) {
		return xctViol(c, alCat(xctWhere(c), ": malformed v.load arity (fail closed)"))
	} else {
		base := xctOpnd(c, nth(1, args))
		off := xctOpnd(c, nth(2, args))
		w := xctVtypeBytes(nth(0, args))
		if (!(alTruthy(xctAllP([]any{base, off})))) {
			return c
		} else {
			c1 := xctAddrCheck(c, "v.load", base, xctConst(0), off)
			raw := xctObjrel(base, xctDispOf(nth(2, args)), nil, nil)
			orel := func() any { if (w > 0) { return xctOrelW(raw, w) }; return nil }()
			s, _ := xctRgReadLoop(c1, xctBaseIds(base), orel, nil, true)
			return xctDefDsts(c1, dsts, xctMk(s, 0, 0, nil, nil, nil, nil))
		}
	}
}

// Level A transfer for `v.store ((type V) base off val)`: checks base & offset public, joins val taint using exact width.
func xctEvalVstore(c XaiCfgMap, args []any) XaiCfgMap {
	if (xavListLen(args) < 4) {
		return xctViol(c, alCat(xctWhere(c), ": malformed v.store arity (fail closed)"))
	} else {
		base := xctOpnd(c, nth(1, args))
		off := xctOpnd(c, nth(2, args))
		val := xctOpnd(c, nth(3, args))
		w := xctVtypeBytes(nth(0, args))
		if (!(alTruthy(xctAllP([]any{base, off, val})))) {
			return c
		} else {
			c1 := xctAddrCheck(c, "v.store", base, xctConst(0), off)
			raw := xctObjrel(base, xctDispOf(nth(2, args)), nil, nil)
			orel := func() any { if (w > 0) { return xctOrelW(raw, w) }; return nil }()
			return xctRgWriteLoop(c1, xctBaseIds(base), orel, xctStoreTaint(c1, val), nil)
		}
	}
}

// Exact public-only summary for OS capability probes (`getenv`, `getauxval`) in `--ct-rt` mode only:
// rejects any secret, stack, or unattributed pointer passed to `getenv`, and fails closed on every other symbol.
func xctRtExtProbeApply(c XaiCfgMap, name string, args []any, where string) any {
	if (!(alTruthy(alGet(c, "rt-mode")))) {
		return alValues(xctViol(c, alCat(where, ": external C call ", name, " forbidden outside --ct-rt (fail closed)")), xctTop(), nil)
	} else if alEqual(name, "getenv") {
		a0 := xctArg(args, 0)
		c1 := xctNeedPub(c, a0, "name pointer passed to getenv", where)
		c2 := func() any {
			if (!(xctSo(a0) == nil)) {
				return xctViol(c1, alCat(where, ": stack pointer passed to getenv (fail closed)"))
			} else if (!alTruthy(xctZcAttrPtrP(a0))) {
				return xctViol(c1, alCat(where, ": unattributed pointer passed to getenv (fail closed)"))
			} else if alTruthy(xctReachSecretP(c1, a0)) {
				return xctViol(c1, alCat(where, ": secret string content passed to getenv (fail closed)"))
			} else {
				return c1
			}
		}()
		return alValues(c2, xctPtrAv("const", "obj"), true)
	} else if alEqual(name, "getauxval") {
		a0 := xctArg(args, 0)
		c1 := xctNeedPub(c, a0, "type passed to getauxval", where)
		c2 := func() any { if alTruthy(xctReachSecretP(c1, a0)) { return xctViol(c1, alCat(where, ": secret input passed to getauxval (fail closed)")) }; return c1 }()
		return alValues(c2, xctPub(), true)
	} else {
		return alValues(xctViol(c, alCat(where, ": unaudited external C call ", name, " (fail closed)")), xctTop(), nil)
	}
}

// Level A transfer for `call.ext.raw ((sym NAME) (i nfixed) args...)` in `--ct-rt` mode.
func xctEvalExtRaw(c XaiCfgMap, dsts []any, args []any) XaiCfgMap {
	name := xctSymName(alHead(args))
	avs := xctOpnds(c, alTail(alTail(args)))
	where := xctWhere(c)
	if (!alTruthy(xctAllP(avs))) {
		return c
	} else if (name == nil) {
		return xctViol(c, alCat(where, ": indirect call.ext.raw (fail closed)"))
	} else {
		c2, r, _ := xctRtExtProbeApply(c, name, avs, where)
		return xctDefDsts(c2, dsts, r)
	}
}

// True when every region in `rs` is attributed (not nil, not `"unk"`, not `"tcb"`).
// local
func xctZcAttrPtrP(v any) bool {
	rs := xctRs(v)
	return ((!(rs == nil)) &&
		alTruthy(xavListAllP(
			func(id string) bool {
				return ((!(alEqual(id, "unk"))) && (!(alEqual(id, "tcb"))))
			},
			mapKeys(rs),
		)))
}

// Read exact aligned 8-byte `ctx` slot `off` from `ids`, verifying it exists in `fld` and is public: `(values c av ok)`.
// local
func xctZcCtxWord(c XaiCfgMap, ids XaiStrList, off int64, name string, where string) any {
	fv := xctFldLoad(c, ids, off, 8)
	if (fv == nil) {
		return alValues(xctViol(
			c,
			alCat(where, ": unverified or missing ctx[", alStr(off), "] word passed to ", name, " (fail closed)"),
		), xctTop(), nil)
	} else if alTruthy(xctS(fv)) {
		return alValues(xctViol(
			c,
			alCat(where, ": secret ctx[", alStr(off), "] metadata word passed to ", name, " (fail closed)"),
		), fv, nil)
	} else {
		return alValues(c, fv, true)
	}
}

// Verify all `offs` in `ctx` are present and public, returning `(values c words-map ok)`.
// local
func xctZcCtxCheck(c XaiCfgMap, ids XaiStrList, offs []any, name string, where string, wm XctAmap, ok bool) (any, any, any) {
	if (offs == nil) {
		return c, wm, ok
	} else {
		c1, v, wok := xctZcCtxWord(c, ids, alHead(offs), name, where)
		return xctZcCtxCheck(
			c1,
			ids,
			alTail(offs),
			name,
			where,
			alPut(wm, alHead(offs), v),
			alAnd(ok, func() any { return wok }),
		)
	}
}

// True when `fn` is one of the 5 audited `--ct-rt` HW AEAD open wrappers whose HW leaf already discharged the
// single `--ct-leaf`-audited MAC verdict branch.
// local
func xctZcHwOpenOwnerP(fn string) bool {
	return (alEqual(fn, "rt_zc_aes_gcm_open_k") ||
		alEqual(fn, "rt_zc_aes128_gcm_open_ctx") ||
		alEqual(fn, "rt_zc_aes256_gcm_open_ctx") ||
		alEqual(fn, "rt_zc_cc_aead_hw") ||
		alEqual(fn, "rt_zc_chacha20_poly1305_open_ctx"))
}

// Fail-closed `l.alloca` size check for a buffer pointer `pv` accessed for up to `nbytes` bytes: returns error suffix or nil.
// local
func xctZcBufAllocaErr(c XaiCfgMap, pv any, nbytes any, role string, name string) *string {
	alsz := alGet(c, "alsz")
	if ((alsz == nil) || (xctRs(pv) == nil)) {
		return nil
	} else {
		po := xctPo(pv)
		lo := xctPoLb(po)
		hi := xctPoUb(po)
		return xavListFold(
			func(acc any, id string) any {
				if (!(acc == nil)) {
					return acc
				} else {
					sz := alGet(alsz, id)
					if (!numberp(sz)) {
						return nil
					} else if ((!numberp(lo)) ||
						(!numberp(hi)) ||
						(lo < 0) ||
						(!numberp(nbytes)) ||
						(nbytes < 0) ||
						(alWrap((hi + nbytes)) > sz)) {
						return alCat(role, " buffer into l.alloca region ", id, " (size ", alStr(sz), ") not proven in-bounds in ", name, " (fail closed)")
					} else {
						return nil
					}
				}
			},
			nil,
			mapKeys(xctRs(pv)),
		)
	}
}

// Exact CT summary for the `--ct-leaf`-audited GCM HW leaves (`rt_aead_aes128_gcm_hw`, `rt_aead_aes256_gcm_hw`) and
// ChaCha20-Poly1305 HW leaves (`rt_aead_chacha20_avx2`, `rt_aead_chacha20_avx512`) in `--ct-rt` mode only.
// Requires `ctx` public, attributed, at `po = 0`, every metadata word exact & public, `isdec` known 0 or 1, exact
// fast-path zero aux slots, attributed and `alloca`-bounded `outp`/`tagp`/`ctx`, joins input taints into `outp`
// (and `tagp` on seal), returns public 1 on seal, and returns secret `{0, 1}` on open unless explicitly declassified
// or inside an audited `--ct-rt` HW open wrapper.
func xctRtZcAeadHw(c XaiCfgMap, gcmP bool, name string, args []any, where string) (any, any) {
	ctx := xctArg(args, 0)
	c1 := xctNeedPub(c, ctx, alCat("ctx pointer passed to ", name), where)
	ctxOk := alAnd(alEqual(xctPo(ctx), 0), func() any { return xctZcAttrPtrP(ctx) })
	ctxSz := func() any { if alTruthy(gcmP) { return 112 }; return 88 }()
	ctxAe := func() any { if alTruthy(ctxOk) { return xctZcBufAllocaErr(c1, ctx, ctxSz, "ctx", name) }; return nil }()
	c2 := func() any {
		if (!alTruthy(ctxOk)) {
			return xctViol(c1, alCat(where, ": unattributed or misaligned ctx passed to ", name, " (fail closed)"))
		} else if (!(ctxAe == nil)) {
			return xctViol(c1, alCat(where, ": ", ctxAe))
		} else {
			return c1
		}
	}()
	offs := func() any { if alTruthy(gcmP) { return []any{0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104} }; return []any{0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80} }()
	if ((!alTruthy(ctxOk)) || (!(ctxAe == nil))) {
		return c2, xctSec()
	} else {
		c3, wm, ok := xctZcCtxCheck(c2, xctBaseIds(ctx), offs, name, where, map[any]any{}, true)
		if (!alTruthy(ok)) {
			return c3, xctSec()
		} else {
			kp := alGet(wm, 0)
			np := alGet(wm, 8)
			ap := alGet(wm, 16)
			inp := alGet(wm, 32)
			ilen := alGet(wm, 40)
			outp := alGet(wm, 48)
			tagp := alGet(wm, 56)
			isdec := alGet(wm, 64)
			decKnown := alAnd(xctKnownP(isdec), func() any { return ((xctKo(isdec) == 0) || (xctKo(isdec) == 1)) })
			fastOk := func() any {
				if alTruthy(gcmP) {
					return alAnd(
						xctKnownP(alGet(wm, 88)),
						func() any {
							return alAnd(
								(xctKo(alGet(wm, 88)) == 0),
								func() any {
									return alAnd(
										xctKnownP(alGet(wm, 96)),
										func() any {
											return alAnd(
												(xctKo(alGet(wm, 96)) == 0),
												func() any {
													return alAnd(xctKnownP(alGet(wm, 104)), func() any { return (xctKo(alGet(wm, 104)) == 0) })
												},
											)
										},
									)
								},
							)
						},
					)
				} else {
					return alAnd(xctKnownP(alGet(wm, 72)), func() any { return (xctKo(alGet(wm, 72)) == 0) })
				}
			}()
			c4a := func() any {
				if alTruthy(decKnown) {
					return c3
				} else {
					return xctViol(
						c3,
						alCat(where, ": non-constant or out-of-range isdec in ctx passed to ", name, " (fail closed)"),
					)
				}
			}()
			c4 := func() any {
				if alTruthy(fastOk) {
					return c4a
				} else {
					return xctViol(
						c4a,
						alCat(where, ": non-zero auxiliary ctx slot outside exact ZC fast path in ", name, " (fail closed)"),
					)
				}
			}()
			dstOk := alAnd(xctZcAttrPtrP(outp), func() any { return xctZcAttrPtrP(tagp) })
			outAe := xctZcBufAllocaErr(
				c4,
				outp,
				func() any { if alTruthy(xctKnownP(ilen)) { return xctKo(ilen) }; return nil }(),
				"out",
				name,
			)
			tagAe := xctZcBufAllocaErr(c4, tagp, 16, "tag", name)
			c5 := func() any {
				if (!alTruthy(dstOk)) {
					return xctViol(
						c4,
						alCat(where, ": unattributed out/tag pointer in ctx passed to ", name, " (fail closed)"),
					)
				} else if (!(outAe == nil)) {
					return xctViol(c4, alCat(where, ": ", outAe))
				} else if (!(tagAe == nil)) {
					return xctViol(c4, alCat(where, ": ", tagAe))
				} else {
					return c4
				}
			}()
			inIds := append(
				xctBaseIds(kp),
				append(xctBaseIds(np), append(xctBaseIds(ap), append(xctBaseIds(inp), xctBaseIds(tagp)))),
			)
			cs, _ := xctRgReadLoop(c5, inIds, nil, nil, true)
			c6 := xctRgWriteLoop(c5, xctBaseIds(outp), nil, cs, nil)
			openOnly := alAnd(decKnown, func() any { return (xctKo(isdec) == 1) })
			c7 := func() any { if alTruthy(openOnly) { return c6 }; return xctRgWriteLoop(c6, xctBaseIds(tagp), nil, cs, nil) }()
			fn := alGet(c, "fn")
			pubOpen := alAnd(
				openOnly,
				func() any {
					return alOr(
						xctDeclassP(c, fn),
						func() any {
							return alAnd(alGet(c, "rt-mode"), func() any { return xctZcHwOpenOwnerP(fn) })
						},
					)
				},
			)
			ret := func() any {
				if (alTruthy(decKnown) && (xctKo(isdec) == 0)) {
					return xctConst(1)
				} else if alTruthy(pubOpen) {
					return xctMk(nil, 65534, 0, true, true, nil, nil)
				} else {
					return xctMk(true, 65534, 0, true, true, nil, nil)
				}
			}()
			return c7, ret
		}
	}
}

// Exact CT summary for `--ct-leaf`-audited void leaf `rt_sha256_blocks_shani(st, blk, nblks)` (`--ct-rt` only):
// requires all 3 args public, `st` attributed and `alloca`-bounded; joins `st` + `blk` taints into `st`.
// Returns `(xct-sec)` because the void leaf leaves `rax`/`x0` unmodified (preventing laundering and branch pruning).
func xctRtZcShani(c XaiCfgMap, name string, args []any, where string) (any, any) {
	st := xctArg(args, 0)
	blk := xctArg(args, 1)
	nblks := xctArg(args, 2)
	c1 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(c, st, alCat("state pointer passed to ", name), where),
			blk,
			alCat("block pointer passed to ", name),
			where,
		),
		nblks,
		alCat("block count passed to ", name),
		where,
	)
	stOk := xctZcAttrPtrP(st)
	stAe := func() any { if alTruthy(stOk) { return xctZcBufAllocaErr(c1, st, 32, "state", name) }; return nil }()
	blkAe := xctZcBufAllocaErr(
		c1,
		blk,
		func() any { if alTruthy(xctKnownP(nblks)) { return alWrap((xctKo(nblks) * 64)) }; return nil }(),
		"block",
		name,
	)
	c2 := func() any {
		if (!alTruthy(stOk)) {
			return xctViol(c1, alCat(where, ": unattributed state pointer passed to ", name, " (fail closed)"))
		} else if (!(stAe == nil)) {
			return xctViol(c1, alCat(where, ": ", stAe))
		} else if (!(blkAe == nil)) {
			return xctViol(c1, alCat(where, ": ", blkAe))
		} else {
			return c1
		}
	}()
	cs, _ := xctRgReadLoop(c2, append(xctBaseIds(st), xctBaseIds(blk)), nil, nil, true)
	return xctRgWriteLoop(c2, xctBaseIds(st), nil, cs, nil), xctSec()
}

// Conservatively record an arbitrary raw-pointer secret write from `rt_ffi_zc_*`: kills every field-tracked
// slot and taints every non-TCB heap/global/borrowed-buffer region in `c["store"]` without poisoning `TCB[504]`
// stack guards or `TCB[512..]` extra-argument spill words.
// local
func xctZcFfiTaintMem(c XaiCfgMap) XaiCfgMap {
	c1 := xavListFold(
		func(acc XaiCfgMap, id string) XaiCfgMap {
			return xctFldKill(acc, id)
		},
		c,
		mapKeys(alGet(c, "fld")),
	)
	return xavListFold(
		func(acc XaiCfgMap, id string) XaiCfgMap {
			if alEqual(id, "tcb") {
				return acc
			} else {
				return xctRgPut(xctMarkDhdr(acc, id), id, true, true, nil, "obj")
			}
		},
		c1,
		mapKeys(alGet(c1, "store")),
	)
}

// Exact CT summary for the 8 boxed `!ffi` zero-copy crypto builtins (`rt_ffi_zc_*`):
// requires all 4 / 6 / 12 boxed `(ptr, len)` arguments public (never secret pointers or secret lengths), conservatively
// applies an unattributed secret memory write over all non-TCB heap/global/buffer regions (killing all `fld` slots),
// and returns a secret fixnum on `*_open` unless explicitly `--ct-declassify`'d.
func xctRtZcFfi(c XaiCfgMap, name string, args []any, where string) (any, any) {
	n := func() any {
		if alEqual(name, "rt_ffi_zc_sha256") {
			return 4
		} else if alEqual(name, "rt_ffi_zc_hmac_sha256") {
			return 6
		} else {
			return 12
		}
	}()
	c1 := func() any { if (xavListLen(args) < n) { return xctViol(c, alCat(where, ": missing arguments to ", name, " (fail closed)")) }; return xctRtZcFfiChk(c, args, 0, n, name, where) }()
	c2 := xctZcFfiTaintMem(c1)
	openP := xavStrEndsWithP(name, "_open")
	secRet := alAnd(openP, func() any { return (!(alTruthy(xctDeclassP(c, alGet(c, "fn"))))) })
	return c2, xctFixnumAv(secRet)
}

// Check that boxed arguments `i..n-1` of `rt_ffi_zc_*` are public values carrying no secret pointer targets.
// local
func xctRtZcFfiChk(c XaiCfgMap, args []any, i int64, n int64, name string, where string) XaiCfgMap {
	if (i >= n) {
		return c
	} else {
		v := xctArg(args, i)
		c1 := xctNeedPub(c, v, alCat("argument #", alStr(i), " passed to ", name), where)
		c2 := func() any {
			if ((!(xctRs(v) == nil)) && alTruthy(xctReachSecretP(c1, v))) {
				return xctViol(
					c1,
					alCat(where, ": argument #", alStr(i), " reaching secret heap data passed to ", name, " (fail closed)"),
				)
			} else {
				return c1
			}
		}()
		return xctRtZcFfiChk(c2, args, alWrap((i + 1)), n, name, where)
	}
}

// Number of extra arguments spilled to TCB `[512 + 8*k]` for a runtime helper on `arch` ("x64": >6, "a64": >8).
func xcbRtExtraArgN(name string, arch string) int64 {
	kind := xctRtKind(name)
	nreg := xcbNreg(arch)
	if alEqual(kind, "sslot-quic-seal") {
		if (nreg < 8) {
			return alWrap((8 - nreg))
		} else {
			return 0
		}
	} else if (alEqual(kind, "argon2-fill") ||
		alEqual(kind, "sslot-seal-into") ||
		alEqual(kind, "sslot-open-into") ||
		alEqual(kind, "sslot-quic-open")) {
		if (nreg < 7) {
			return alWrap((7 - nreg))
		} else {
			return 0
		}
	} else if alEqual(kind, "zc-ffi-aead") {
		return alWrap((12 - nreg))
	} else {
		return 0
	}
}

// Load `k` extra arguments from TCB `[512 + 8*i]` (`i = 0..k-1`), appending them onto `acc`: `(values c args)`.
func xcbRtLoadExtra(c XaiCfgMap, st any, i int64, k int64, where string, acc []any) (any, any) {
	if (i >= k) {
		return c, xavAppendFast(acc, nil)
	} else {
		c1, v := xcbTcPathLoad(c, st, alWrap((512 + alWrap((8 * i)))), where)
		return xcbRtLoadExtra(c1, st, alWrap((i + 1)), k, where, xavAppendFast(acc, []any{v}))
	}
}

// Scan AIR-L function form `f` for all `(l.alloca (i N))` sizes (16-byte aligned), in block/instruction order.
// local
func xcbScanAllocaBlks(bs any, acc any) []any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		b := alHead(bs)
		if (pairp(b) && alEqual(xavAirId(alHead(b)), "block") && (xavListLen(b) >= 4)) {
			return xcbScanAllocaBlks(alTail(bs), xcbScanAllocaInsts(alTail(alTail(alTail(b))), acc))
		} else {
			return xcbScanAllocaBlks(alTail(bs), acc)
		}
	}
}

// Scan one block's forms for `l.alloca (i N)` instructions, consing 16-byte aligned sizes onto `acc`.
// local
func xcbScanAllocaInsts(forms any, acc any) []any {
	if (!pairp(forms)) {
		return acc
	} else {
		ok, p, _ := xavAirParseInst(alHead(forms))
		if (alTruthy(ok) && alEqual(nth(1, p), "l.alloca") && pairp(nth(2, p))) {
			n := xctImm(alHead(nth(2, p)))
			if ((!(n == nil)) && (n > 0)) {
				return xcbScanAllocaInsts(alTail(forms), alCons((alWrap((n + 15)) & -16), acc))
			} else {
				return xcbScanAllocaInsts(alTail(forms), acc)
			}
		} else {
			return xcbScanAllocaInsts(alTail(forms), acc)
		}
	}
}

// Scan AIR-L blocks for the maximum call argument count (to compute exact Tier-2 outgoing stack area `t2-out`).
// local
func xcbScanMaxCallBlks(bs any, mx int64) int64 {
	if (bs == nil) {
		return mx
	} else {
		b := alHead(bs)
		if (pairp(b) && alEqual(xavAirId(alHead(b)), "block") && (xavListLen(b) >= 4)) {
			return xcbScanMaxCallBlks(alTail(bs), xcbScanMaxCallInsts(alTail(alTail(alTail(b))), mx))
		} else {
			return xcbScanMaxCallBlks(alTail(bs), mx)
		}
	}
}

// Scan one AIR-L block's instructions for maximum call argument count.
// local
func xcbScanMaxCallInsts(forms any, mx int64) int64 {
	if (!pairp(forms)) {
		return mx
	} else {
		ok, p, _ := xavAirParseInst(alHead(forms))
		op := func() any { if alTruthy(ok) { return nth(1, p) }; return "" }()
		na := func() any {
			if (alEqual(op, "call") ||
				alEqual(op, "call.rt") ||
				alEqual(op, "call.dir") ||
				alEqual(op, "call.ind") ||
				alEqual(op, "tailcall") ||
				alEqual(op, "tailcall.dir")) {
				return alWrap((xavListLen(nth(2, p)) - 1))
			} else {
				return 0
			}
		}()
		return xcbScanMaxCallInsts(alTail(forms), func() any { if (na > mx) { return na }; return mx }())
	}
}

// Verify the MIR function prologue's actual stack-pointer reservation below `fp`, returning exact byte size or -1.
// local
func xcbProlFrameSz(iv any, a64P bool) int64 {
	n := alLen(iv)
	if alTruthy(a64P) {
		if ((n >= 3) &&
			pairp(alAt(iv, 1)) &&
			alEq(alHead(alAt(iv, 1)), alSym("stp-pre")) &&
			alEqual(nth(1, alAt(iv, 1)), 29) &&
			alEqual(nth(2, alAt(iv, 1)), 30) &&
			pairp(alAt(iv, 2)) &&
			alEq(alHead(alAt(iv, 2)), alSym("mov-rr")) &&
			alEqual(nth(1, alAt(iv, 2)), 29) &&
			alEqual(nth(2, alAt(iv, 2)), 31)) {
			return xcbProlA64Loop(iv, 3, n, 0)
		} else {
			return -1
		}
	} else if ((n >= 3) &&
		pairp(alAt(iv, 1)) &&
		alEqual(nth(0, alAt(iv, 1)), 18) &&
		alEqual(nth(1, alAt(iv, 1)), 5) &&
		pairp(alAt(iv, 2)) &&
		alEqual(nth(0, alAt(iv, 2)), 1) &&
		alEqual(nth(1, alAt(iv, 2)), 5) &&
		alEqual(nth(2, alAt(iv, 2)), 4)) {
		return xcbProlX64Loop(iv, 3, n, 0)
	} else {
		return -1
	}
}

// Accumulate x86-64 prologue `push imm` (`op 20`) / `sub rsp, k` (`op 12`) reservation after `mov rbp, rsp`.
// local
func xcbProlX64Loop(iv any, i int64, n int64, acc int64) int64 {
	if ((i >= n) || (i > 8)) {
		return acc
	} else {
		ins := alAt(iv, i)
		if (pairp(ins) && alEqual(nth(0, ins), 20) && (xavListLen(ins) == 2)) {
			return xcbProlX64Loop(iv, alWrap((i + 1)), n, alWrap((acc + 8)))
		} else if (pairp(ins) &&
			alEqual(nth(0, ins), 12) &&
			(xavListLen(ins) == 3) &&
			alEqual(nth(1, ins), 4) &&
			numberp(nth(2, ins)) &&
			(nth(2, ins) >= 0)) {
			return xcbProlX64Loop(iv, alWrap((i + 1)), n, alWrap((acc + nth(2, ins))))
		} else {
			return acc
		}
	}
}

// Accumulate AArch64 prologue `sub-i`/`sub-i12 sp, sp, k` reservation after `mov x29, sp`.
// local
func xcbProlA64Loop(iv any, i int64, n int64, acc int64) int64 {
	if ((i >= n) || (i > 8)) {
		return acc
	} else {
		ins := alAt(iv, i)
		if (pairp(ins) &&
			alEq(alHead(ins), alSym("sub-i")) &&
			(xavListLen(ins) == 4) &&
			alEqual(nth(1, ins), 31) &&
			alEqual(nth(2, ins), 31) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) >= 0)) {
			return xcbProlA64Loop(iv, alWrap((i + 1)), n, alWrap((acc + nth(3, ins))))
		} else if (pairp(ins) &&
			alEq(alHead(ins), alSym("sub-i12")) &&
			(xavListLen(ins) == 4) &&
			alEqual(nth(1, ins), 31) &&
			alEqual(nth(2, ins), 31) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) >= 0)) {
			return xcbProlA64Loop(iv, alWrap((i + 1)), n, alWrap((acc + alWrap((nth(3, ins) * 4096)))))
		} else {
			return acc
		}
	}
}

// Build per-function `l.alloca` map `entry_sp_off -> size` and `altop` boundary for `--ct-rt` MIR function `lbl`:
// verifies the MIR prologue's actual stack reservation equals `tot` and accounts for Tier-2 outgoing stack args.
// Returns `(values almap altop)` (both nil on mismatch, when `rt-mode` is off, or when the function has no `l.alloca`).
func xcbBuildAllocaMap(c XaiCfgMap, lbl string, tot int64, iv any) (any, any) {
	if (!(alTruthy(alGet(c, "rt-mode")))) {
		return nil, nil
	} else {
		fname := alMapGetOr(alGet(c, "mnames"), lbl, lbl)
		afn := alGet(alGet(c, "afns"), fname)
		sizes := func() any { if (pairp(afn) && (xavListLen(afn) >= 4)) { return xcbScanAllocaBlks(alTail(alTail(alTail(afn))), nil) }; return nil }()
		if (sizes == nil) {
			return nil, nil
		} else {
			a64P := alEqual(alGet(c, "arch"), "a64")
			prol := xcbProlFrameSz(iv, a64P)
			if ((tot <= 0) || (!(prol == tot))) {
				return nil, nil
			} else {
				fpOff := func() any { if alTruthy(a64P) { return -16 }; return -8 }()
				nreg := func() any { if alTruthy(a64P) { return 8 }; return 6 }()
				mxa := xcbScanMaxCallBlks(alTail(alTail(alTail(afn))), 0)
				extra := func() any { if (mxa > nreg) { return alWrap((mxa - nreg)) }; return 0 }()
				t2Out := func() any { if (extra > 0) { return (alWrap((alWrap((extra * 8)) + 15)) & -16) }; return 0 }()
				base := alWrap((fpOff - alWrap((tot - t2Out))))
				if (t2Out > tot) {
					return nil, nil
				} else {
					return xcbBuildAllocaLoop(sizes, base, fpOff, map[any]any{})
				}
			}
		}
	}
}

// Accumulate `(lo -> size)` entries from `cur` upward; fails closed (`nil`) if allocas would exceed `fp-off`.
// local
func xcbBuildAllocaLoop(sizes []any, cur int64, fpOff int64, m XctAmap) (any, any) {
	if (sizes == nil) {
		if (cur <= fpOff) {
			return m, cur
		} else {
			return nil, nil
		}
	} else {
		sz := alHead(sizes)
		return xcbBuildAllocaLoop(alTail(sizes), alWrap((cur + sz)), fpOff, alPut(m, cur, sz))
	}
}

// Check whether computing `so + disp` into a non-SP register in `--ct-rt` mode materializes an exact `l.alloca`
// buffer base from `c["almap"]`: returns `(values c av)` when matched, else `(values c nil)`.
func xcbTryAllocaMat(c XaiCfgMap, base any, disp int64) (any, any) {
	almap := alGet(c, "almap")
	so := xctSo(base)
	if ((almap == nil) || (so == nil)) {
		return c, nil
	} else {
		eff := xcbFxAdd(so, disp)
		sz := func() any { if (eff == nil) { return nil }; return alGet(almap, eff) }()
		if (sz == nil) {
			return c, nil
		} else {
			id := alCat("al:", alGet(c, "fn"), "@", alStr(eff))
			c1 := xctFldInit(xctRgPut(c, id, true, true, nil, "obj"), id, map[any]any{})
			c2 := alPut(c1, "alsz", alPut(alMapGetOr(c1, "alsz", map[any]any{}), id, sz))
			return c2, xctWithPo(xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, id, true), nil), 0)
		}
	}
}

// Sound bounds check on an access `[ab + disp (+ ix*sc)]` of width `w` when `ids` includes any `al:...` region.
// Evaluates raw `raw-orel` (before `xct-orel-w`) and indexed offsets: returns `(values oerr widen-p)` where `oerr`
// flags a provably out-of-bounds constant access and `widen-p` flags an unproved dynamic/indexed access that must
// conservatively widen across all `al:...` regions and active stack slots.
func xcbAllocaAccessCheck(c XaiCfgMap, ids XaiStrList, ab any, ix int64, ixv any, sc int64, disp int64, rawOrel any, w int64) (any, any) {
	alsz := alGet(c, "alsz")
	if ((alsz == nil) ||
		(!(alTruthy(xavListAnyP(
			func(id string) bool {
				return alHas(alsz, id)
			},
			ids,
		))))) {
		return nil, nil
	} else {
		po := xctPo(ab)
		exactOff := func() any {
			if ((ix < 0) && numberp(rawOrel)) {
				return rawOrel
			} else if ((ix >= 0) && numberp(po) && (!(ixv == nil)) && alTruthy(xctKnownP(ixv))) {
				k := xctKo(ixv)
				p1 := xcbFxAdd(po, disp)
				if ((p1 == nil) || (k < 0) || (k > 67108864)) {
					return nil
				} else {
					return xcbFxAdd(p1, alWrap((k * sc)))
				}
			} else {
				return nil
			}
		}()
		bndHi := func() any {
			if (!(exactOff == nil)) {
				return nil
			} else if ((ix < 0) && pairp(rawOrel) && numberp(alTail(rawOrel)) && (alHead(rawOrel) >= 0)) {
				return xcbFxAdd(alTail(rawOrel), w)
			} else if ((ix >= 0) &&
				numberp(xctPoLb(po)) &&
				numberp(xctPoUb(po)) &&
				(!(ixv == nil)) &&
				alTruthy(xctNn(ixv)) &&
				numberp(xctMaxOf(ixv)) &&
				(xctMaxOf(ixv) <= 67108864)) {
				lo1 := xcbFxAdd(xctPoLb(po), disp)
				hi1 := xcbFxAdd(xctPoUb(po), disp)
				if ((!(lo1 == nil)) && (lo1 >= 0) && (!(hi1 == nil))) {
					return xcbFxAdd(hi1, alWrap((alWrap((xctMaxOf(ixv) * sc)) + w)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		return xcbAllocaChkIds(alsz, ids, exactOff, bndHi, w, nil, nil)
	}
}

// Fold helper for `xcb-alloca-access-check` over `ids`: `(values oerr widen-p)`.
// local
func xcbAllocaChkIds(alsz any, ids XaiStrList, exactOff any, bndHi any, w int64, oerr any, widen bool) (any, any) {
	if (ids == nil) {
		return oerr, widen
	} else {
		id := alHead(ids)
		sz := alGet(alsz, id)
		if (!numberp(sz)) {
			return xcbAllocaChkIds(alsz, alTail(ids), exactOff, bndHi, w, oerr, widen)
		} else if numberp(exactOff) {
			if ((exactOff < 0) || (alWrap((exactOff + w)) > sz)) {
				return alCat("out-of-bounds access [", alStr(exactOff), "..", alStr(alWrap((exactOff + w))), ") on l.alloca region ", id, " (size ", alStr(sz), ") (fail closed)"), true
			} else {
				return xcbAllocaChkIds(alsz, alTail(ids), exactOff, bndHi, w, oerr, widen)
			}
		} else if (numberp(bndHi) && (bndHi <= sz)) {
			return xcbAllocaChkIds(alsz, alTail(ids), exactOff, bndHi, w, oerr, widen)
		} else {
			return xcbAllocaChkIds(alsz, alTail(ids), exactOff, bndHi, w, oerr, true)
		}
	}
}

// Return all `al:...` region ids in `c["alsz"]` appended onto `ids` (for conservative dynamic-offset widening).
func xcbAllocaAllIds(c XaiCfgMap, ids XaiStrList) XaiStrList {
	alsz := alGet(c, "alsz")
	if (alsz == nil) {
		return ids
	} else {
		return append(mapKeys(alsz), ids)
	}
}

// True when any tracked active stack slot in `st` holds a secret value (used when widening an unproved dynamic `al:` load).
func xcbAnyStackSecP(st any) bool {
	return xavListAnyP(
		func(a int64) bool {
			return xctS(alGet(alAt(st, 2), a))
		},
		mapKeys(alAt(st, 2)),
	)
}

// Fail-closed disjointness check on a direct stack access `[off, off + w)` in a function with `l.alloca` buffers.
func xcbAllocaSpillErr(c XaiCfgMap, off int64, w int64) *string {
	altop := alGet(c, "altop")
	if (numberp(altop) && (off < altop)) {
		return alCat("direct stack spill [", alStr(off), "..", alStr(alWrap((off + w))), ") overlaps l.alloca area below ", alStr(altop), " (fail closed)")
	} else {
		panic("non-exhaustive")
	}
}

// Level B x86-64 MIR transfer for opcodes 54 (`rep movsb`), 55 (`rep movsq`), and 73 (`lock xchg [b+disp], r`).
func xcbStepZcOps(c XaiCfgMap, st any, ins any, idx int64) any {
	op := nth(0, ins)
	al := xavListLen(ins)
	if ((op == 54) || (op == 55)) {
		if (!(al == 1)) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": malformed rep movs arity (fail closed)")), st, 3, nil)
		} else {
			dv := xcbReg(st, 7)
			sv := xcbReg(st, 6)
			cv := xcbReg(st, 1)
			step := func() any { if (op == 55) { return 8 }; return 1 }()
			nbytes := func() any {
				if alTruthy(xctKnownP(cv)) {
					return alWrap((xctKo(cv) * step))
				} else if (alTruthy(xctNn(cv)) && numberp(xctMaxOf(cv)) && (xctMaxOf(cv) <= 67108864)) {
					return alWrap((xctMaxOf(cv) * step))
				} else {
					return nil
				}
			}()
			where := xcbWhere(c, idx)
			c1 := xctNeedPub(
				xctNeedPub(
					xctNeedPub(c, dv, "destination pointer in rep movs", where),
					sv,
					"source pointer in rep movs",
					where,
				),
				cv,
				"count in rep movs",
				where,
			)
			tcHit := alOr(xcaTcP(dv), func() any { return xcaTcP(sv) })
			dAe := xctZcBufAllocaErr(c1, dv, nbytes, "destination", "rep movs")
			sAe := xctZcBufAllocaErr(c1, sv, nbytes, "source", "rep movs")
			c2 := func() any {
				if alTruthy(tcHit) {
					return xctViol(c1, alCat(where, ": rep movs through TCB pointer (fail closed)"))
				} else if (!(xctSo(dv) == nil)) {
					return xctViol(c1, alCat(where, ": rep movs into unpartitioned stack frame (fail closed)"))
				} else if (!(xctSo(sv) == nil)) {
					return xctViol(c1, alCat(where, ": rep movs from unpartitioned stack frame (fail closed)"))
				} else if (!(dAe == nil)) {
					return xctViol(c1, alCat(where, ": ", dAe))
				} else if (!(sAe == nil)) {
					return xctViol(c1, alCat(where, ": ", sAe))
				} else {
					return c1
				}
			}()
			rs0, _ := xctRgReadLoop(
	c2,
	func() any { if (sAe == nil) { return xctBaseIds(sv) }; return xcbAllocaAllIds(c2, xctBaseIds(sv)) }(),
	nil,
	nil,
	true,
)
			rs := alOr(
				rs0,
				func() any {
					return alAnd((!(sAe == nil)), func() any { return xcbAnyStackSecP(st) })
				},
			)
			dids0 := xctBaseIds(dv)
			unkD := alOr(
				tcHit,
				func() any {
					return alOr(
						(!(dAe == nil)),
						func() any {
							return xavListAnyP(
								func(id string) bool {
									return alEqual(id, "unk")
								},
								dids0,
							)
						},
					)
				},
			)
			dids := func() any {
				if (!(dAe == nil)) {
					return alCons("unk", xcbAllocaAllIds(c2, dids0))
				} else if alTruthy(tcHit) {
					return alCons("unk", dids0)
				} else {
					return dids0
				}
			}()
			c3 := xctRgWriteLoop(c2, dids, nil, rs, nil)
			ndv := xctMk(xctS(dv), 0, 0, nil, nil, xctMemRs(dv), nil)
			nsv := xctMk(xctS(sv), 0, 0, nil, nil, xctMemRs(sv), nil)
			st1 := xcbSet(xcbSet(xcbSet(st, 1, xctConst(0)), 7, ndv), 6, nsv)
			if alTruthy(unkD) {
				c4, st4 := xcbUnkStore(c3, st1, xctMk(rs, 0, 0, nil, nil, xctUnkRs(), nil))
				return alValues(c4, st4, 0, nil)
			} else {
				return alValues(c3, st1, 0, nil)
			}
		}
	} else if (op == 73) {
		if (!((al == 4) &&
			alTruthy(xavRegOkP(nth(1, ins))) &&
			alTruthy(xavI32OkP(nth(2, ins))) &&
			alTruthy(xavRegOkP(nth(3, ins))))) {
			return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": invalid operand in lock xchg (fail closed)")), st, 3, nil)
		} else {
			b := nth(1, ins)
			disp := nth(2, ins)
			r := nth(3, ins)
			c1, old := xcbLoad(c, st, b, -1, disp, 8, nil, idx)
			c2, st2 := xcbStore(c1, st, b, -1, disp, 8, xcbReg(st, r), idx)
			return alValues(c2, xcbSetVn(st2, r, old, xcbFresh(idx)), 0, nil)
		}
	} else {
		return alValues(xctViol(c, alCat(xcbWhere(c, idx), ": unmodeled MIR opcode ", alStr(op), " (fail closed)")), st, 3, nil)
	}
}

// Level B external C probe call (`getenv`, `getauxval`) in `--ct-rt` mode only (x86-64 / AArch64): `(values c st-or-nil)`.
func xcbRtExtCall(c XaiCfgMap, st any, name string, idx int64, a64P bool) any {
	where := xcbWhere(c, idx)
	args := func() any { if alTruthy(a64P) { return xcaArgAvs(st) }; return xcbArgAvs(st) }()
	c2, r, handled := xctRtExtProbeApply(c, name, args, where)
	if (!alTruthy(handled)) {
		return alValues(c2, nil)
	} else if alTruthy(a64P) {
		return alValues(c2, xcbDropSv(
			xcbKillBelowSp(
				xcbDropTcWords(xcbSetFlags(xcbSet(xcbSet(xcaClobber(st, 0), 0, r), 30, xctPub()), true, nil)),
				xcaSp(st),
			),
		))
	} else {
		st2 := xcbClobber(xcbClobber(xcbDropTcWords(st), 4039, 0, 0), 65535, 16, 0)
		return alValues(c2, xcbDropSv(xcbKillBelowSp(xcbSetFlags(xcbSet(st2, 0, r), true, nil), xcbSp(st2))))
	}
}

