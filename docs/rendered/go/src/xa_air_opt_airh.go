// [Alien pure view (go) | 188 fns, 0 structs | 0 effectful]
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

// Retrieves known facts for an AIR-H operand from the fact-map or directly from immediate tags.
func xaAirOptHOpFacts(opnd any, fm any) any {
	if (!pairp(opnd)) {
		return nil
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("var")) {
			return xaAirOptFmapGet(fm, nth(1, opnd))
		} else if alEq(tag, alSym("imm-nil")) {
			return []any{[]any{"tag", 7}}
		} else if (alEq(tag, alSym("imm-t")) || alEq(tag, alSym("imm-sym"))) {
			return []any{[]any{"kind", "symbol"}}
		} else {
			return nil
		}
	}
}

// Seeds a block's entry fact-map with facts already annotated on its SSA block parameters.
func xaAirOptHSeedParams(params any, fm any) any {
	if (params == nil) {
		return fm
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		pf := xaAirVParamFacts(p)
		return xaAirOptHSeedParams(alTail(params), xaAirOptFmapAddList(fm, nm, pf))
	}
}

// Filter unreachable predecessors only when the rank map is supplied. The CFG already deduplicates edges.
// local
func xaAirOptHFilterRpreds(preds any, rpoNum any, acc any) any {
	if (preds == nil) {
		return reverse(acc)
	} else {
		p := alHead(preds)
		return xaAirOptHFilterRpreds(
			alTail(preds),
			rpoNum,
			func() any { if alTruthy(xaAirOptRnHas(rpoNum, p)) { return alCons(p, acc) }; return acc }(),
		)
	}
}

// The common fully reachable CFG can share its predecessor list directly.
// local
func xaAirOptHRpreds(preds any, rpoNum any) any {
	if ((rpoNum == nil) || (preds == nil)) {
		return preds
	} else if (alTail(preds) == nil) {
		if alTruthy(xaAirOptRnHas(rpoNum, alHead(preds))) {
			return preds
		} else {
			return nil
		}
	} else {
		return xaAirOptHFilterRpreds(preds, rpoNum, nil)
	}
}

// Checks whether every reachable predecessor has finished single-pass RPO fact propagation.
func xaAirOptHAllDoneP(preds any, doneM any) any {
	if (preds == nil) {
		return true
	} else if (!(alHas(doneM, alHead(preds)))) {
		return nil
	} else {
		return xaAirOptHAllDoneP(alTail(preds), doneM)
	}
}

// Read a saved block exit or pre-catch field. An unprocessed predecessor has no snapshot.
// local
func xaAirOptHExitField(exits any, block any, field any) any {
	snapshot := alGet(exits, block)
	if (snapshot == nil) {
		return nil
	} else {
		return alVecRef(snapshot, field)
	}
}

// Intersects exit fact-maps across all reachable predecessors of a CFG merge block.
func xaAirOptHInterPredsFm(preds any, exitM any, acc any) any {
	if (preds == nil) {
		return acc
	} else {
		pf := xaAirOptHExitField(exitM, alHead(preds), 0)
		return xaAirOptHInterPredsFm(alTail(preds), exitM, xaAirOptFmapInter(acc, pf))
	}
}

// Intersects exit checked-value maps across all reachable predecessors so reused checks dominate the join.
func xaAirOptHInterPredsChk(preds any, exits any, acc any) any {
	if (preds == nil) {
		return acc
	} else {
		pc := xaAirOptHExitField(exits, alHead(preds), 1)
		return xaAirOptHInterPredsChk(alTail(preds), exits, xaAirOptFmapInter(acc, pc))
	}
}

// Projects incoming branch-argument facts from one predecessor onto the target block's parameter names.
func xaAirOptHEdgeParamFacts(argOps any, bparams any, predFm any, accM any) any {
	if ((argOps == nil) || (bparams == nil)) {
		return accM
	} else {
		bp := alHead(bparams)
		bnm := xaAirVParamName(bp)
		af := xaAirOptHOpFacts(alHead(argOps), predFm)
		return xaAirOptHEdgeParamFacts(
			alTail(argOps),
			alTail(bparams),
			predFm,
			func() any { if (af == nil) { return accM }; return alPut(accM, bnm, af) }(),
		)
	}
}

// Intersects incoming edge-argument fact maps across multiple predecessors for each block parameter.
func xaAirOptHInterParamMaps(bparams any, m1 any, m2 any, acc any) any {
	if (bparams == nil) {
		return acc
	} else {
		bnm := xaAirVParamName(alHead(bparams))
		fl1 := alGet(m1, bnm)
		fl2 := alGet(m2, bnm)
		if ((fl1 == nil) || (fl2 == nil)) {
			return xaAirOptHInterParamMaps(alTail(bparams), m1, m2, acc)
		} else {
			common := xaAirOptFactsInterLoop(fl1, fl2, nil)
			return xaAirOptHInterParamMaps(
				alTail(bparams),
				m1,
				m2,
				func() any { if (common == nil) { return acc }; return alPut(acc, bnm, common) }(),
			)
		}
	}
}

// Collects and intersects incoming branch-argument facts across all non-handler incoming edges.
func xaAirOptHCollectInParamFacts(inEdges any, bparams any, exitM any, cur any, hasAny any) any {
	if (inEdges == nil) {
		if alTruthy(hasAny) {
			return cur
		} else {
			return map[any]any{}
		}
	} else {
		ed := alHead(inEdges)
		pred := alHead(ed)
		argOps := nth(1, ed)
		handlerP := nth(2, ed)
		pfm := xaAirOptHExitField(exitM, pred, 0)
		if (alTruthy(handlerP) || (argOps == nil)) {
			return map[any]any{}
		} else if (pfm == nil) {
			return xaAirOptHCollectInParamFacts(alTail(inEdges), bparams, exitM, cur, hasAny)
		} else {
			pm := xaAirOptHEdgeParamFacts(argOps, bparams, pfm, map[any]any{})
			if (hasAny == nil) {
				return xaAirOptHCollectInParamFacts(alTail(inEdges), bparams, exitM, pm, true)
			} else {
				return xaAirOptHCollectInParamFacts(
					alTail(inEdges),
					bparams,
					exitM,
					xaAirOptHInterParamMaps(bparams, cur, pm, map[any]any{}),
					true,
				)
			}
		}
	}
}

// Installs intersected incoming edge-argument facts for a block's parameters into its entry fact-map.
func xaAirOptHApplyEdgePfacts(bparams any, pm any, fm any) any {
	if (bparams == nil) {
		return fm
	} else {
		bnm := xaAirVParamName(alHead(bparams))
		fl := alGet(pm, bnm)
		return xaAirOptHApplyEdgePfacts(
			alTail(bparams),
			pm,
			func() any { if (fl == nil) { return fm }; return xaAirOptFmapAddList(fm, bnm, fl) }(),
		)
	}
}

// Propagates (kind pair) up the h.car/h.cdr provenance chain once a child value is proven non-nil.
func xaAirOptHAddCarcdrParents(v any, carcdrM any, fm any, steps any) any {
	if ((steps >= 16) || (alLen(carcdrM) == 0)) {
		return fm
	} else {
		p := alGet(carcdrM, v)
		if (p == nil) {
			return fm
		} else {
			return xaAirOptHAddCarcdrParents(
				p,
				carcdrM,
				xaAirOptFmapAdd(fm, p, []any{"kind", "pair"}),
				alWrap((steps + 1)),
			)
		}
	}
}

// Refines a single-predecessor block's entry fact-map along the true edge of an h.is or h.null? branch,
// records internal `non-nil` along the false edge of an h.null? branch, propagates (kind pair) up any h.car/h.cdr
// provenance chain when a value is proven non-nil, and on the true edge of `h.eq a b` shares each operand's type
// facts with the other.
func xaAirOptHBranchEdgeFact(predBlk any, curBname any, condM any, carcdrM any, fm any) any {
	term := xaAirBlkTerm(predBlk)
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) {
		targs := xaAirTermArgs(term)
		cOp := nth(0, targs)
		tRef := nth(1, targs)
		fRef := nth(2, targs)
		tName := xaAirVOpArg1(tRef)
		fName := xaAirVOpArg1(fRef)
		if (alEq(xaAirVOpTag(cOp), alSym("var")) && (!(alEqual(tName, fName)))) {
			ci := alGet(condM, xaAirVOpArg1(cOp))
			if (ci == nil) {
				return fm
			} else if alEqual(curBname, tName) {
				if alEq(alHead(ci), alSym("is")) {
					kf := xaAirOptHKindToFact(nth(1, ci))
					vn := nth(2, ci)
					if (kf == nil) {
						return fm
					} else {
						fm1 := xaAirOptFmapAdd(fm, vn, kf)
						if alTruthy(xaAirOptHFactsNonNilP([]any{kf})) {
							return xaAirOptHAddCarcdrParents(vn, carcdrM, fm1, 0)
						} else {
							return fm1
						}
					}
				} else if alEq(alHead(ci), alSym("null")) {
					return xaAirOptFmapAdd(fm, nth(1, ci), []any{"tag", 7})
				} else if alEq(alHead(ci), alSym("eq")) {
					return xaAirOptHEqEdgeFacts(fm, carcdrM, nth(1, ci), nth(2, ci))
				} else {
					return fm
				}
			} else if (alEqual(curBname, fName) && alEq(alHead(ci), alSym("null"))) {
				vn := nth(1, ci)
				fm1 := xaAirOptFmapAdd(fm, vn, "non-nil")
				return xaAirOptHAddCarcdrParents(vn, carcdrM, fm1, 0)
			} else {
				return fm
			}
		} else {
			return fm
		}
	} else {
		return fm
	}
}

// Keeps only representation facts (fix, kind, tag, non-nil) that hold for every word identical to a value.
func xaAirOptHTypeFacts(flist any, acc any) any {
	if (flist == nil) {
		return acc
	} else {
		f := alHead(flist)
		return xaAirOptHTypeFacts(
			alTail(flist),
			func() any {
				if (alEqual(f, "fix") ||
					alEqual(f, "non-nil") ||
					(pairp(f) && (alEqual(alHead(f), "kind") || alEqual(alHead(f), "tag")))) {
					return alCons(f, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// True edge of `h.eq a b`: both operands are the same word, so each var operand inherits the other's representation
// facts, and a non-nil operand proves pair sources along both operands' h.car/h.cdr provenance chains.
func xaAirOptHEqEdgeFacts(fm any, carcdrM any, aOp any, bOp any) any {
	af := xaAirOptHTypeFacts(xaAirOptHOpFacts(aOp, fm), nil)
	bf := xaAirOptHTypeFacts(xaAirOptHOpFacts(bOp, fm), nil)
	an := func() any { if alEq(xaAirVOpTag(aOp), alSym("var")) { return xaAirVOpArg1(aOp) }; return nil }()
	bn := func() any { if alEq(xaAirVOpTag(bOp), alSym("var")) { return xaAirVOpArg1(bOp) }; return nil }()
	fm1 := func() any { if (an == nil) { return fm }; return xaAirOptFmapAddList(fm, an, bf) }()
	fm2 := func() any { if (bn == nil) { return fm1 }; return xaAirOptFmapAddList(fm1, bn, af) }()
	if (alTruthy(xaAirOptHFactsNonNilP(af)) || alTruthy(xaAirOptHFactsNonNilP(bf))) {
		fm3 := func() any { if (an == nil) { return fm2 }; return xaAirOptHAddCarcdrParents(an, carcdrM, fm2, 0) }()
		if (bn == nil) {
			return fm3
		} else {
			return xaAirOptHAddCarcdrParents(bn, carcdrM, fm3, 0)
		}
	} else {
		return fm2
	}
}

// Maps known call.rt runtime primitive names to their statically guaranteed return kind/fixnum fact.
func xaAirOptHRtProvenFact(rtn any) any {
	if (!(xaAirRtSimdFact(rtn) == nil)) {
		return xaAirRtSimdFact(rtn)
	} else if (alEqual(rtn, "rt_b_f64") ||
		alEqual(rtn, "rt_b_f64_i64") ||
		alEqual(rtn, "rt_b_f64_add") ||
		alEqual(rtn, "rt_b_f64_sub") ||
		alEqual(rtn, "rt_b_f64_mul") ||
		alEqual(rtn, "rt_b_f64_div") ||
		alEqual(rtn, "rt_b_f64_sqrt") ||
		alEqual(rtn, "rt_b_f64_floor") ||
		alEqual(rtn, "rt_b_f64_ceil") ||
		alEqual(rtn, "rt_b_f64_trunc") ||
		alEqual(rtn, "rt_f64_box") ||
		alEqual(rtn, "rt_b_f64_vec_ref") ||
		alEqual(xaWordRtKind(rtn), "f64") ||
		alEqual(rtn, "rt_b_f32_vec_ref") ||
		alEqual(rtn, "rt_b_f32_vec_sum") ||
		alEqual(rtn, "rt_b_f32_vec_dot") ||
		alEqual(rtn, "rt_b_f64_vec_sum") ||
		alEqual(rtn, "rt_b_f64_vec_dot") ||
		alEqual(rtn, "rt_ffi_read_f64") ||
		alEqual(rtn, "rt_ffi_read_f32") ||
		alEqual(rtn, "rt_ffi_f64_dot_ptr")) {
		return []any{"kind", "f64"}
	} else if (alEqual(rtn, "rt_b_f64_to_str") ||
		alEqual(rtn, "rt_b_number_to_string") ||
		alEqual(rtn, "rt_b_substring") ||
		alEqual(rtn, "rt_b_str") ||
		alEqual(rtn, "rt_b_string_downcase") ||
		alEqual(rtn, "rt_b_string_append") ||
		alEqual(xaWordRtKind(rtn), "string") ||
		alEqual(rtn, "rt_str_append2") ||
		alEqual(rtn, "rt_b_symbol_to_string") ||
		alEqual(rtn, "rt_b_string_ref") ||
		alEqual(rtn, "rt_b_string_join") ||
		alEqual(rtn, "rt_b_slice_to_string") ||
		alEqual(rtn, "rt_b_format_sexp") ||
		alEqual(rtn, "rt_b_sha256") ||
		alEqual(rtn, "rt_str_range_to_str") ||
		alEqual(rtn, "rt_b_mmap_file") ||
		alEqual(rtn, "rt_b_read_file") ||
		alEqual(rtn, "rt_b_bytes_concat") ||
		alEqual(rtn, "rt_b_bytes_byte") ||
		alEqual(rtn, "rt_ffi_read_str")) {
		return []any{"kind", "string"}
	} else if (alEqual(rtn, "rt_b_string_length") ||
		alEqual(rtn, "rt_b_vec_len") ||
		alEqual(rtn, "rt_b_char_code") ||
		alEqual(rtn, "rt_b_char_code_at") ||
		alEqual(rtn, "rt_b_map_len") ||
		alEqual(rtn, "rt_b_f64_vec_len") ||
		alEqual(rtn, "rt_b_i64_vec_len") ||
		alEqual(rtn, "rt_b_i32_vec_len") ||
		alEqual(rtn, "rt_b_f32_vec_len") ||
		alEqual(rtn, "rt_b_u8_vec_len") ||
		alEqual(rtn, "rt_b_i32_vec_ref") ||
		alEqual(rtn, "rt_b_u8_vec_ref") ||
		alEqual(rtn, "rt_b_len") ||
		alEqual(rtn, "rt_b_length") ||
		alEqual(rtn, "rt_b_string_find") ||
		alEqual(rtn, "rt_b_bytes_skip_ws") ||
		alEqual(rtn, "rt_b_bytes_scan_atom") ||
		alEqual(rtn, "rt_b_bytes_find_byte") ||
		alTruthy(xaWordRtFixresP(rtn)) ||
		alEqual(rtn, "rt_b_bytes_crc32c") ||
		alEqual(rtn, "rt_b_i64_vec_count_distinct_sel") ||
		alEqual(rtn, "rt_b_bytes_find_json_special") ||
		alEqual(rtn, "rt_b_bytes_skip_json_ws") ||
		alEqual(rtn, "rt_b_bytes_find_byte_in") ||
		alEqual(rtn, "rt_b_bytes_find_non_ascii") ||
		alEqual(rtn, "rt_b_bytes_find_html_special") ||
		alEqual(rtn, "rt_ffi_read_u8") ||
		alEqual(rtn, "rt_ffi_read_i64_fx") ||
		alEqual(rtn, "rt_ffi_read_i32") ||
		alEqual(rtn, "rt_ffi_read_u32") ||
		alEqual(rtn, "rt_ffi_read_u32_be") ||
		alEqual(rtn, "rt_ffi_memcpy") ||
		alEqual(rtn, "rt_ffi_memset") ||
		alEqual(rtn, "rt_ffi_find_json_special") ||
		alEqual(rtn, "rt_ffi_skip_json_ws") ||
		alEqual(rtn, "rt_ffi_copy_at") ||
		alEqual(rtn, "rt_ffi_scan_copy_json_str") ||
		alEqual(rtn, "rt_ffi_parse_i64_to") ||
		alEqual(rtn, "rt_ffi_read_leb128_to") ||
		alEqual(rtn, "rt_ffi_read_zigzag_to") ||
		alEqual(rtn, "rt_ffi_read_zigzag_array") ||
		alEqual(rtn, "rt_ffi_parse_f64_to") ||
		alEqual(rtn, "rt_ffi_write_leb128") ||
		alEqual(rtn, "rt_ffi_write_zigzag") ||
		alEqual(rtn, "rt_ffi_write_zigzag_from") ||
		alEqual(rtn, "rt_ffi_write_zigzag_array") ||
		alEqual(rtn, "rt_ffi_write_bytes") ||
		alEqual(rtn, "rt_ffi_write_i64_dec")) {
		return "fix"
	} else if (alEqual(rtn, "rt_ffi_write_i64") ||
		alEqual(rtn, "rt_ffi_write_i32") ||
		alEqual(rtn, "rt_ffi_write_u8") ||
		alEqual(rtn, "rt_ffi_write_f64") ||
		alEqual(rtn, "rt_ffi_write_f32") ||
		alEqual(rtn, "rt_ffi_write_u32_be") ||
		alEqual(rtn, "rt_ffi_write_u64_be")) {
		return []any{"tag", 7}
	} else if (alEqual(rtn, "rt_ffi_read_i64_vec") ||
		alEqual(rtn, "rt_b_i64_vec_make") ||
		alEqual(rtn, "rt_b_fd_mmap_read_i64_vec") ||
		alEqual(rtn, "rt_b_i64_vec_from_list") ||
		alEqual(rtn, "rt_b_i64_vec_set") ||
		alEqual(rtn, "rt_b_bytes_to_i64_vec") ||
		alEqual(rtn, "rt_fbip_i64_vec_set") ||
		alEqual(rtn, "rt_b_i32_vec_hist") ||
		alTruthy(xaWordNttRtP(rtn))) {
		return []any{"kind", "i64-vec"}
	} else if (alEqual(rtn, "rt_b_i32_vec_make") ||
		alEqual(rtn, "rt_b_i32_vec_from_list") ||
		alEqual(rtn, "rt_b_fd_mmap_read_i32_vec") ||
		alEqual(rtn, "rt_b_bytes_to_i32_vec") ||
		alEqual(rtn, "rt_b_i32_vec_set") ||
		alEqual(rtn, "rt_fbip_i32_vec_set") ||
		alEqual(rtn, "rt_b_i32_vec_filter_range") ||
		alEqual(rtn, "rt_b_f64_vec_filter_sel") ||
		alEqual(rtn, "rt_b_i32_vec_add") ||
		alEqual(rtn, "rt_b_i32_vec_pack_cond") ||
		alEqual(rtn, "rt_b_i32_vec_filter_sel")) {
		return []any{"kind", "i32-vec"}
	} else if (alEqual(rtn, "rt_b_f32_vec_make") ||
		alEqual(rtn, "rt_b_f32_vec_from_list") ||
		alEqual(rtn, "rt_b_fd_mmap_read_f32_vec") ||
		alEqual(rtn, "rt_b_f32_vec_set") ||
		alEqual(rtn, "rt_fbip_f32_vec_set") ||
		alEqual(rtn, "rt_b_bytes_to_f32_vec") ||
		alEqual(rtn, "rt_b_f32_vec_add") ||
		alEqual(rtn, "rt_b_f32_vec_scale")) {
		return []any{"kind", "f32-vec"}
	} else if (alEqual(rtn, "rt_b_u8_vec_make") ||
		alEqual(rtn, "rt_b_u8_vec_from_list") ||
		alEqual(rtn, "rt_b_fd_mmap_read_u8") ||
		alEqual(rtn, "rt_b_u8_vec_set") ||
		alEqual(rtn, "rt_fbip_u8_vec_set") ||
		alEqual(rtn, "rt_b_i32_vec_mask_range") ||
		alEqual(rtn, "rt_b_u8_vec_copy_str") ||
		alEqual(rtn, "rt_fbip_u8_vec_copy_str") ||
		alEqual(rtn, "rt_b_f64_vec_mask_filter") ||
		alEqual(rtn, "rt_b_u8_vec_copy_str_2d") ||
		alEqual(rtn, "rt_fbip_u8_vec_copy_str_2d") ||
		alEqual(rtn, "rt_b_u8_vec_blit_2d") ||
		alEqual(rtn, "rt_fbip_u8_vec_blit_2d")) {
		return []any{"kind", "u8-vec"}
	} else if (alEqual(rtn, "rt_b_make_map") ||
		alEqual(rtn, "rt_b_map_put") ||
		alEqual(rtn, "rt_fbip_map_put") ||
		alEqual(rtn, "rt_b_map_from_pairs") ||
		alEqual(rtn, "rt_b_map_merge") ||
		alEqual(rtn, "rt_b_map_del")) {
		return []any{"kind", "map"}
	} else if (alEqual(rtn, "rt_b_sym") ||
		alEqual(rtn, "rt_b_string_to_symbol") ||
		alEqual(rtn, "rt_str_range_to_sym") ||
		alEqual(rtn, "rt_intern_buf_ptr") ||
		alEqual(rtn, "rt_intern_buf")) {
		return []any{"kind", "symbol"}
	} else if (alEqual(rtn, "rt_b_f64_vec_from_list") ||
		alEqual(rtn, "rt_b_f64_vec_set") ||
		alEqual(rtn, "rt_fbip_f64_vec_set") ||
		alEqual(rtn, "rt_b_f64_vec_add") ||
		alEqual(rtn, "rt_b_f64_vec_mul") ||
		alEqual(rtn, "rt_b_f64_vec_scale") ||
		alEqual(rtn, "rt_b_f64_vec_axpy") ||
		alEqual(rtn, "rt_fbip_f64_vec_axpy") ||
		alEqual(rtn, "rt_b_fd_mmap_read_f64_vec") ||
		alEqual(rtn, "rt_b_bytes_to_f64_vec") ||
		alEqual(rtn, "rt_ffi_read_f64_vec") ||
		alEqual(rtn, "rt_b_f64_vec_scatter_add") ||
		alEqual(rtn, "rt_b_f64_vec_mul_add1") ||
		alEqual(rtn, "rt_b_f64_vec_make")) {
		return []any{"kind", "f64-vec"}
	} else {
		return xaWordRtKindFact(rtn)
	}
}

// Derives the proven output kind/fixnum/tag fact of an AIR-H defining instruction via prefix-char dispatch.
func xaAirOptHDefProvenFact(opstr any, args any) any {
	if (alLen(opstr) < 3) {
		return nil
	} else {
		c0 := alAt(opstr, 0)
		c2 := alAt(opstr, 2)
		if (c0 == 99) {
			if (alEqual(opstr, "call.rt") && pairp(args) && alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym"))) {
				return xaAirOptHRtProvenFact(alStr(xaAirVOpArg1(nth(0, args))))
			} else {
				return nil
			}
		} else if (!(c0 == 104)) {
			return nil
		} else if (c2 == 99) {
			if alEqual(opstr, "h.const") {
				a0 := nth(0, args)
				if (alEq(xaAirVOpTag(a0), alSym("imm-i")) && alTruthy(xaAirLFixnumFits(xaAirVOpArg1(a0)))) {
					return "fix"
				} else if alEq(xaAirVOpTag(a0), alSym("imm-nil")) {
					return []any{"tag", 7}
				} else if (alEq(xaAirVOpTag(a0), alSym("imm-t")) || alEq(xaAirVOpTag(a0), alSym("imm-sym"))) {
					return []any{"kind", "symbol"}
				} else {
					return nil
				}
			} else if alEqual(opstr, "h.cons") {
				return []any{"kind", "pair"}
			} else if alEqual(opstr, "h.clo.new") {
				return []any{"kind", "closure"}
			} else if alEqual(opstr, "h.check") {
				return xaAirOptHKindToFact(xaAirVOpArg1(nth(0, args)))
			} else {
				return nil
			}
		} else if (c2 == 102) {
			if alEqual(opstr, "h.f64.box") {
				return []any{"kind", "f64"}
			} else if (alEqual(opstr, "h.fx.add") ||
				alEqual(opstr, "h.fx.sub") ||
				alEqual(opstr, "h.fx.mul") ||
				alEqual(opstr, "h.fx.div") ||
				alEqual(opstr, "h.fx.mod") ||
				alEqual(opstr, "h.fx.and") ||
				alEqual(opstr, "h.fx.or") ||
				alEqual(opstr, "h.fx.xor") ||
				alEqual(opstr, "h.fx.shl") ||
				alEqual(opstr, "h.fx.shr")) {
				return "fix"
			} else {
				return nil
			}
		} else if (c2 == 109) {
			if (alEqual(opstr, "h.map.put") || alEqual(opstr, "h.map.put.reuse")) {
				return []any{"kind", "map"}
			} else {
				return nil
			}
		} else if (c2 == 114) {
			if alEqual(opstr, "h.refine") {
				return xaAirVOpArg1(nth(1, args))
			} else {
				return nil
			}
		} else if (c2 == 115) {
			if alEqual(opstr, "h.str.cat") {
				return []any{"kind", "string"}
			} else if (alEqual(opstr, "h.str.len") || alEqual(opstr, "h.str.byte")) {
				return "fix"
			} else {
				return nil
			}
		} else if (c2 == 118) {
			if alEqual(opstr, "h.vec.len") {
				return "fix"
			} else if (alEqual(opstr, "h.vec.new") ||
				alEqual(opstr, "h.vec.set") ||
				alEqual(opstr, "h.vec.set.reuse")) {
				return []any{"kind", "vec"}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Builds the composite "var::kind" key used to remember dominating h.check outputs for copy reuse.
func xaAirOptHChkKey(vn any, kind any) any {
	return xaCat3(vn, "::", kind)
}

// Materializes a folded AIR-H b1 constant as (h.eq nil nil) for true or (h.eq nil t) for false.
func xaAirOptHB1FoldInst(dsts any, src any, attrs any, truthP any) any {
	rhs := func() any { if alTruthy(truthP) { return []any{[]any{alSym("imm-nil")}, []any{alSym("imm-nil")}} }; return []any{[]any{alSym("imm-nil")}, []any{alSym("imm-t")}} }()
	return xaAirMkInst(dsts, "h.eq", rhs, nil, src, attrs)
}

// Extracts a known 61-bit fixnum constant from an 'imm-i operand or the propagated constant-int map.
func xaAirOptHOpIntConst(opnd any, cintM any) any {
	if (!pairp(opnd)) {
		return nil
	} else if alEq(alHead(opnd), alSym("imm-i")) {
		v := nth(1, opnd)
		if (numberp(v) && (!f64p(v)) && alTruthy(xaAirLFixnumFits(v))) {
			return alCons(true, v)
		} else {
			return nil
		}
	} else if alEq(alHead(opnd), alSym("var")) {
		return xaAirOptPmapGet(cintM, nth(1, opnd))
	} else {
		return nil
	}
}

// Checks whether an operand is a constant integer in [-2^20, 2^20] for overflow-free shr1 addition proofs.
func xaAirOptHOpSmallConstP(opnd any, cintM any) any {
	c := xaAirOptHOpIntConst(opnd, cintM)
	return ((!(c == nil)) && (alTail(c) >= -1048576) && (alTail(c) <= 1048576))
}

// Checks whether a 'var operand is known to come from a fixnum right-shift by 1..60 bits.
func xaAirOptHOpShr1P(opnd any, shr1M any) any {
	return alAnd(
		alEq(xaAirVOpTag(opnd), alSym("var")),
		func() any {
			return xaAirOptPmapHasP(shr1M, xaAirVOpArg1(opnd))
		},
	)
}

// Intersects two string-keyed maps, retaining only keys present in both with equal values.
func xaAirOptHInterSbLoop(keys any, m1 any, m2 any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		h1 := xaSbGet(k, m1)
		h2 := xaSbGet(k, m2)
		if ((!(h1 == nil)) && (!(h2 == nil)) && alEqual(alTail(h1), alTail(h2))) {
			return xaAirOptHInterSbLoop(alTail(keys), m1, m2, alPut(acc, k, alTail(h1)))
		} else {
			return xaAirOptHInterSbLoop(alTail(keys), m1, m2, acc)
		}
	}
}

// Intersects two metadata maps (cint-m or shr1-m) at a CFG join, bailing out above xa-air-opt-join-limit.
func xaAirOptHInterSb(m1 any, m2 any) any {
	if ((alLen(m1) == 0) ||
		(alLen(m2) == 0) ||
		(alLen(m1) > xaAirOptJoinLimit()) ||
		(alLen(m2) > xaAirOptJoinLimit())) {
		return map[any]any{}
	} else {
		return xaAirOptHInterSbLoop(mapKeys(m1), m1, m2, map[any]any{})
	}
}

// Intersects (cint-m . shr1-m) fixnum-range metadata pairs across all reachable predecessors.
func xaAirOptHInterPredsMeta(rpreds any, exits any, cur any) any {
	if (rpreds == nil) {
		return cur
	} else {
		pm := xaAirOptHExitField(exits, alHead(rpreds), 2)
		if (pm == nil) {
			return alCons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty())
		} else {
			return xaAirOptHInterPredsMeta(
				alTail(rpreds),
				exits,
				alCons(xaAirOptPmapInter(alHead(cur), alHead(pm)), xaAirOptPmapInter(alTail(cur), alTail(pm))),
			)
		}
	}
}

// Drops a redundant variable check by redirecting its uses to the first dominating checked value, if any.
// local
func xaAirOptHFactsCheckSubst(subst any, chkM any, d0 any, xOp any, kind any) any {
	xnm := xaAirVOpArg1(xOp)
	chkh := xaAirOptFmapGet(chkM, xaAirOptHChkKey(xnm, kind))
	rep := func() any { if (chkh == nil) { return xnm }; return alHead(chkh) }()
	return alPut(subst, d0, []any{alSym("var"), rep})
}

// For a retained check, learns the source's kind and propagates non-nil evidence to its pair ancestors.
// local
func xaAirOptHFactsCheckSource(xvar any, kf any, carcdrM any, fm any) any {
	if (stringp(xvar) && (!(kf == nil))) {
		fm2a := xaAirOptFmapAdd(fm, xvar, kf)
		if alTruthy(xaAirOptHFactsNonNilP([]any{kf})) {
			return xaAirOptHAddCarcdrParents(xvar, carcdrM, fm2a, 0)
		} else {
			return fm2a
		}
	} else {
		return fm
	}
}

// Infers an opcode's result fact, including fixnum add/sub when the range evidence rules out overflow.
// local
func xaAirOptHFactsResult(singleDst any, opstr any, args any, cintM any, shr1M any) any {
	pf0 := func() any { if alTruthy(singleDst) { return xaAirOptHDefProvenFact(opstr, args) }; return nil }()
	if ((pf0 == nil) &&
		alTruthy(singleDst) &&
		(alEqual(opstr, "h.add") || alEqual(opstr, "h.sub")) &&
		pairp(args) &&
		pairp(alTail(args))) {
		a0 := nth(0, args)
		a1 := nth(1, args)
		if ((alTruthy(xaAirOptHOpSmallConstP(a0, cintM)) && alTruthy(xaAirOptHOpShr1P(a1, shr1M))) ||
			(alTruthy(xaAirOptHOpSmallConstP(a1, cintM)) && alTruthy(xaAirOptHOpShr1P(a0, shr1M)))) {
			return "fix"
		} else {
			return nil
		}
	} else {
		return pf0
	}
}

// Extends the fact map with result and successful-consumer evidence, then copies source facts through h.refine.
// local
func xaAirOptHFactsDefMap(opstr any, d0 any, args any, nfacts any, postFact any, carcdrM any, fm any) any {
	fm1 := func() any { if stringp(d0) { return xaAirOptFmapAddList(fm, d0, nfacts) }; return fm }()
	fm1p := func() any {
		if (postFact == nil) {
			return fm1
		} else {
			v := alHead(postFact)
			k := alTail(postFact)
			f := xaAirOptFmapAdd(fm1, v, []any{"kind", k})
			if alEqual(k, "pair") {
				return xaAirOptHAddCarcdrParents(v, carcdrM, f, 0)
			} else {
				return f
			}
		}
	}()
	if (alEqual(opstr, "h.refine") &&
		stringp(d0) &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
		return xaAirOptFmapAddList(fm1p, d0, xaAirOptFmapGet(fm1p, xaAirVOpArg1(alHead(args))))
	} else {
		return fm1p
	}
}

// Tracks pair ancestry through selectors and refinements, discarding it when the arena exits.
// local
func xaAirOptHFactsCarcdrMap(isAexit any, singleDst any, opstr any, d0 any, args any, carcdrM any) any {
	if alTruthy(isAexit) {
		return map[any]any{}
	} else if (alTruthy(singleDst) &&
		stringp(d0) &&
		(alEqual(opstr, "h.car") || alEqual(opstr, "h.cdr")) &&
		pairp(args) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("var"))) {
		return alPut(carcdrM, d0, xaAirVOpArg1(nth(0, args)))
	} else if (alTruthy(singleDst) &&
		stringp(d0) &&
		alEqual(opstr, "h.refine") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
		p := alGet(carcdrM, xaAirVOpArg1(alHead(args)))
		if (p == nil) {
			return carcdrM
		} else {
			return alPut(carcdrM, d0, p)
		}
	} else {
		return carcdrM
	}
}

// Remembers fixnum constants for later arithmetic range proofs.
// local
func xaAirOptHFactsCintMap(opstr any, d0 any, args any, cintM any) any {
	if (stringp(d0) && alEqual(opstr, "h.const") && pairp(args)) {
		c0 := xaAirOptHOpIntConst(nth(0, args), cintM)
		if (c0 == nil) {
			return cintM
		} else {
			return xaAirOptPmapPut(cintM, d0, alTail(c0))
		}
	} else {
		return cintM
	}
}

// Remembers right shifts that bound the result's magnitude, preserving the bound through h.refine.
// local
func xaAirOptHFactsShr1Map(opstr any, d0 any, args any, cintM any, shr1M any) any {
	if (stringp(d0) && alEqual(opstr, "h.fx.shr") && pairp(args) && pairp(alTail(args))) {
		sh := xaAirOptHOpIntConst(nth(1, args), cintM)
		if ((!(sh == nil)) && (alTail(sh) >= 1) && (alTail(sh) <= 60)) {
			return xaAirOptPmapPut(shr1M, d0, true)
		} else {
			return shr1M
		}
	} else if (alEqual(opstr, "h.refine") &&
		stringp(d0) &&
		pairp(args) &&
		alTruthy(xaAirOptHOpShr1P(alHead(args), shr1M))) {
		return xaAirOptPmapPut(shr1M, d0, true)
	} else {
		return shr1M
	}
}

// Propagates intra-block facts and substitutions, recording predicate evidence for CFG edges.
// Carries the pre-catch snapshot and preserves the original instruction vector until an edit.
// local
func xaAirOptHFactsInsts(insts []any, i int64, n int64, fm any, chkM any, condM any, carcdrM any, cintM any, shr1M any, subst any, preFm any, preChk any, hasCe any, acc any, chg any, mvM any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			fm,
			chkM,
			condM,
			cintM,
			shr1M,
			subst,
			chg,
			preFm,
			preChk,
			hasCe,
			carcdrM,
		}
	} else {
		orig := alVecRef(insts, i)
		ins0 := func() any { if (alLen(subst) == 0) { return orig }; return xaAirOptSubstInst(orig, subst) }()
		subChg := (!(alEq(ins0, orig)))
		dsts := xaAirInstDsts(ins0)
		op := xaAirInstOp(ins0)
		args := xaAirInstArgs(ins0)
		facts0 := xaAirInstFacts(ins0)
		isrc := xaAirInstSrc(ins0)
		attrs := xaAirInstAttrs(ins0)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		isCe := ((hasCe == nil) && alEqual(opstr, "h.catch.enter"))
		npreFm := func() any { if alTruthy(isCe) { return fm }; return preFm }()
		npreChk := func() any { if alTruthy(isCe) { return chkM }; return preChk }()
		nhasCe := alOr(hasCe, func() any { return isCe })
		class := xaAirOptHFactsInstClass(opstr, dsts, args, condM)
		if alEq(class, alSym("check")) {
			kind := xaAirVOpArg1(nth(0, args))
			xOp := nth(1, args)
			xf := xaAirOptHOpFacts(xOp, fm)
			canElide := alAnd(
				xaAirOptHFactsSatisfyP(xf, kind),
				func() any {
					return (!(alTruthy(xaAirOptTagsHasP(facts0, "unique"))))
				},
			)
			if alTruthy(canElide) {
				if alEq(xaAirVOpTag(xOp), alSym("var")) {
					nsubst := xaAirOptHFactsCheckSubst(subst, chkM, d0, xOp, kind)
					return xaAirOptHFactsInsts(
						insts,
						alWrap((i + 1)),
						n,
						fm,
						chkM,
						condM,
						carcdrM,
						cintM,
						shr1M,
						nsubst,
						npreFm,
						npreChk,
						nhasCe,
						func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }(),
						true,
						mvM,
					)
				} else {
					kf := xaAirOptHKindToFact(kind)
					nfacts := func() any { if (kf == nil) { return facts0 }; return xaAirOptFactsAdd(facts0, kf) }()
					nins := xaAirMkInst(dsts, "h.const", []any{xOp}, nfacts, isrc, attrs)
					nfm := xaAirOptFmapAddList(fm, d0, nfacts)
					return xaAirOptHFactsInsts(
						insts,
						alWrap((i + 1)),
						n,
						nfm,
						chkM,
						condM,
						carcdrM,
						cintM,
						shr1M,
						subst,
						npreFm,
						npreChk,
						nhasCe,
						xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
						true,
						mvM,
					)
				}
			} else {
				kf := xaAirOptHKindToFact(kind)
				nfacts := func() any { if (kf == nil) { return facts0 }; return xaAirOptFactsAdd(facts0, kf) }()
				fchg := (!(alEqual(nfacts, facts0)))
				nins := func() any { if alTruthy(fchg) { return xaAirMkInst(dsts, op, args, nfacts, isrc, attrs) }; return ins0 }()
				fm1 := xaAirOptFmapAddList(fm, d0, nfacts)
				xvar := func() any { if alEq(xaAirVOpTag(xOp), alSym("var")) { return xaAirVOpArg1(xOp) }; return nil }()
				fm2 := xaAirOptHFactsCheckSource(xvar, kf, carcdrM, fm1)
				nchk := func() any { if stringp(xvar) { return xaAirOptFmapPutOnce(chkM, xaAirOptHChkKey(xvar, kind), []any{d0}) }; return chkM }()
				return xaAirOptHFactsInsts(
					insts,
					alWrap((i + 1)),
					n,
					fm2,
					nchk,
					condM,
					carcdrM,
					cintM,
					shr1M,
					subst,
					npreFm,
					npreChk,
					nhasCe,
					xaAirOptLSrAcc(insts, i, nins, acc, chg, alOr(subChg, func() any { return fchg })),
					alOr(chg, func() any { return alOr(subChg, func() any { return fchg }) }),
					mvM,
				)
			}
		} else if alTruthy(class) {
			spec := xaAirOptHFactsTestSpec(class, opstr, args, condM)
			kind := alTail(spec)
			xOp := alHead(spec)
			xf := xaAirOptHOpFacts(xOp, fm)
			truth := xaAirOptHFactsTestTruth(class, xf, kind)
			if alEq(truth, alSym("unknown")) {
				ncond := xaAirOptHFactsTestSource(class, condM, d0, xOp, kind)
				return xaAirOptHFactsInsts(
					insts,
					alWrap((i + 1)),
					n,
					fm,
					chkM,
					ncond,
					carcdrM,
					cintM,
					shr1M,
					subst,
					npreFm,
					npreChk,
					nhasCe,
					xaAirOptLSrAcc(insts, i, ins0, acc, chg, subChg),
					alOr(chg, func() any { return subChg }),
					mvM,
				)
			} else {
				nins := xaAirOptHB1FoldInst(dsts, isrc, attrs, truth)
				return xaAirOptHFactsInsts(
					insts,
					alWrap((i + 1)),
					n,
					fm,
					chkM,
					alPut(condM, d0, []any{alSym("k"), truth}),
					carcdrM,
					cintM,
					shr1M,
					subst,
					npreFm,
					npreChk,
					nhasCe,
					xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
					true,
					mvM,
				)
			}
		} else {
			singleDst := (pairp(dsts) && (alTail(dsts) == nil))
			pf := xaAirOptHFactsResult(singleDst, opstr, args, cintM, shr1M)
			nfacts := func() any { if (pf == nil) { return facts0 }; return xaAirOptFactsAdd(facts0, pf) }()
			er := xaAirOptHEnrichConsumer(opstr, args, attrs, fm)
			nattrs := func() any { if (er == nil) { return attrs }; return alHead(er) }()
			postFact := alTail(er)
			fchg := ((!(alEqual(nfacts, facts0))) || (!(alEqual(nattrs, attrs))))
			nins := func() any { if alTruthy(fchg) { return xaAirMkInst(dsts, op, args, nfacts, isrc, nattrs) }; return ins0 }()
			nfm := xaAirOptHMvSeedFm(
				opstr,
				dsts,
				args,
				nattrs,
				mvM,
				xaAirOptHFactsDefMap(opstr, d0, args, nfacts, postFact, carcdrM, fm),
			)
			isAexit := alEqual(opstr, "h.arena.exit")
			nchk := func() any { if alTruthy(isAexit) { return xaAirOptFmapEmpty() }; return chkM }()
			npreChk2 := func() any { if (alTruthy(isAexit) && alTruthy(nhasCe)) { return xaAirOptFmapEmpty() }; return npreChk }()
			ncarcdr := xaAirOptHFactsCarcdrMap(isAexit, singleDst, opstr, d0, args, carcdrM)
			ncint := xaAirOptHFactsCintMap(opstr, d0, args, cintM)
			nshr1 := xaAirOptHFactsShr1Map(opstr, d0, args, cintM, shr1M)
			return xaAirOptHFactsInsts(
				insts,
				alWrap((i + 1)),
				n,
				nfm,
				nchk,
				xaAirOptHNoteCondSrc(condM, opstr, d0, args),
				ncarcdr,
				ncint,
				nshr1,
				subst,
				npreFm,
				npreChk2,
				nhasCe,
				xaAirOptLSrAcc(insts, i, nins, acc, chg, alOr(subChg, func() any { return fchg })),
				alOr(chg, func() any { return alOr(subChg, func() any { return fchg }) }),
				mvM,
			)
		}
	}
}

// Checks whether an AIR-H opcode consumes two fixnum-fast-path operands (for k0/k1 fixnum attribute hints).
func xaAirOptHFix2OpP(opstr any) any {
	if ((alLen(opstr) < 3) || (!(alAt(opstr, 0) == 104))) {
		return nil
	} else {
		c2 := alAt(opstr, 2)
		if (c2 == 102) {
			return (alEqual(opstr, "h.fx.add") ||
				alEqual(opstr, "h.fx.sub") ||
				alEqual(opstr, "h.fx.mul") ||
				alEqual(opstr, "h.fx.div") ||
				alEqual(opstr, "h.fx.mod") ||
				alEqual(opstr, "h.fx.and") ||
				alEqual(opstr, "h.fx.or") ||
				alEqual(opstr, "h.fx.xor") ||
				alEqual(opstr, "h.fx.shl") ||
				alEqual(opstr, "h.fx.shr") ||
				alEqual(opstr, "h.fx.eq") ||
				alEqual(opstr, "h.fx.lt") ||
				alEqual(opstr, "h.fx.le") ||
				alEqual(opstr, "h.fx.gt") ||
				alEqual(opstr, "h.fx.ge"))
		} else if (c2 == 97) {
			return alEqual(opstr, "h.add")
		} else if (c2 == 100) {
			return alEqual(opstr, "h.div")
		} else if (c2 == 103) {
			return (alEqual(opstr, "h.gt") || alEqual(opstr, "h.ge"))
		} else if (c2 == 108) {
			return (alEqual(opstr, "h.lt") || alEqual(opstr, "h.le"))
		} else if (c2 == 109) {
			return (alEqual(opstr, "h.mul") || alEqual(opstr, "h.mod"))
		} else if (c2 == 110) {
			return alEqual(opstr, "h.num.eq")
		} else if (c2 == 115) {
			return alEqual(opstr, "h.sub")
		} else {
			return nil
		}
	}
}

// Attaches flow-sensitive operand-kind attributes (`k0`/`k1`/`k2`/`non-nil`) from `fm` onto H-level
// consumer instructions so H-to-L lowering elides redundant tag checks; returns `(attrs . (var . kind))`,
// or nil to keep the existing attributes. The optional fact holds only after normal completion.
func xaAirOptHEnrichConsumer(opstr any, args any, attrs any, fm any) any {
	if ((args == nil) || (alLen(opstr) < 3)) {
		return nil
	} else {
		c0 := alAt(opstr, 0)
		c2 := alAt(opstr, 2)
		if (c0 == 99) {
			if (alEqual(opstr, "call.rt") &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym")) &&
				pairp(alTail(args))) {
				rtn := alStr(xaAirVOpArg1(nth(0, args)))
				if (alEqual(rtn, "rt_b_len") || alEqual(rtn, "rt_b_at")) {
					f1 := xaAirOptHOpFacts(nth(1, args), fm)
					a1 := func() any {
						if alTruthy(xaAirOptHFactsSatisfyP(f1, "string")) {
							return xaAirOptAttrsSet(attrs, "k1", "string")
						} else if alTruthy(xaAirOptHFactsSatisfyP(f1, "vec")) {
							return xaAirOptAttrsSet(attrs, "k1", "vec")
						} else {
							return attrs
						}
					}()
					a2 := func() any {
						if (alEqual(rtn, "rt_b_at") &&
							pairp(alTail(alTail(args))) &&
							alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(2, args), fm), "fix"))) {
							return xaAirOptAttrsSet(a1, "k2", "fix")
						} else {
							return a1
						}
					}()
					return alCons(a2, nil)
				} else if (alEqual(rtn, "rt_b_f64") || alEqual(rtn, "rt_b_f64_i64") || alEqual(rtn, "rt_b_f64_to_str")) {
					if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1, args), fm), "fix")) {
						return alCons(xaAirOptAttrsSet(attrs, "k1", "fix"), nil)
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (!(c0 == 104)) {
			return nil
		} else if (c2 == 99) {
			if (alEqual(opstr, "h.car") || alEqual(opstr, "h.cdr")) {
				a0 := alHead(args)
				f0 := xaAirOptHOpFacts(a0, fm)
				v := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaAirVOpArg1(a0) }; return nil }()
				if (alTruthy(xaAirOptHFactsSatisfyP(f0, "pair")) ||
					(alTruthy(xaAirOptHFactsSatisfyP(f0, "list")) && alTruthy(xaAirOptHFactsNonNilP(f0)))) {
					return alCons(xaAirOptAttrsSet(attrs, "k0", "pair"), nil)
				} else if alTruthy(xaAirOptHFactsNonNilP(f0)) {
					return alCons(xaAirOptAttrsSet(attrs, "non-nil", true), func() any { if (v == nil) { return nil }; return alCons(v, "pair") }())
				} else if alTruthy(xaAirOptHFactsSatisfyP(f0, "list")) {
					return alCons(xaAirOptAttrsSet(attrs, "k0", "list"), nil)
				} else {
					if (v == nil) {
						return nil
					} else {
						return alCons(attrs, alCons(v, "list"))
					}
				}
			} else {
				return nil
			}
		} else if (c2 == 118) {
			if alEqual(opstr, "h.vec.len") {
				if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "vec")) {
					return alCons(xaAirOptAttrsSet(attrs, "k0", "vec"), nil)
				} else {
					return nil
				}
			} else if (alEqual(opstr, "h.vec.ref") && pairp(alTail(args))) {
				a1 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "vec")) { return xaAirOptAttrsSet(attrs, "k0", "vec") }; return attrs }()
				a2 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1, args), fm), "fix")) { return xaAirOptAttrsSet(a1, "k1", "fix") }; return a1 }()
				return alCons(a2, nil)
			} else {
				return nil
			}
		} else if (c2 == 115) {
			if alEqual(opstr, "h.str.len") {
				if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "string")) {
					return alCons(xaAirOptAttrsSet(attrs, "k0", "string"), nil)
				} else {
					return nil
				}
			} else if (alEqual(opstr, "h.str.byte") && pairp(alTail(args))) {
				a1 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "string")) { return xaAirOptAttrsSet(attrs, "k0", "string") }; return attrs }()
				a2 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1, args), fm), "fix")) { return xaAirOptAttrsSet(a1, "k1", "fix") }; return a1 }()
				return alCons(a2, nil)
			} else if (alEqual(opstr, "h.sub") && pairp(alTail(args))) {
				a1 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "fix")) { return xaAirOptAttrsSet(attrs, "k0", "fix") }; return attrs }()
				a2 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1, args), fm), "fix")) { return xaAirOptAttrsSet(a1, "k1", "fix") }; return a1 }()
				return alCons(a2, nil)
			} else {
				return nil
			}
		} else if (c2 == 109) {
			if (alEqual(opstr, "h.map.get") && pairp(alTail(args))) {
				a1 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "map")) { return xaAirOptAttrsSet(attrs, "k0", "map") }; return attrs }()
				a2 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1, args), fm), "symbol")) { return xaAirOptAttrsSet(a1, "k1", "symbol") }; return a1 }()
				return alCons(a2, nil)
			} else if ((alEqual(opstr, "h.mul") || alEqual(opstr, "h.mod")) && pairp(alTail(args))) {
				a1 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "fix")) { return xaAirOptAttrsSet(attrs, "k0", "fix") }; return attrs }()
				a2 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1, args), fm), "fix")) { return xaAirOptAttrsSet(a1, "k1", "fix") }; return a1 }()
				return alCons(a2, nil)
			} else {
				return nil
			}
		} else if ((c2 == 102) && alEqual(opstr, "h.f64.unbox")) {
			if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "f64")) {
				return alCons(xaAirOptAttrsSet(attrs, "k0", "f64"), nil)
			} else {
				return nil
			}
		} else if (pairp(alTail(args)) && alTruthy(xaAirOptHFix2OpP(opstr))) {
			a1 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0, args), fm), "fix")) { return xaAirOptAttrsSet(attrs, "k0", "fix") }; return attrs }()
			a2 := func() any { if alTruthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1, args), fm), "fix")) { return xaAirOptAttrsSet(a1, "k1", "fix") }; return a1 }()
			return alCons(a2, nil)
		} else {
			return nil
		}
	}
}

// Filters an internal fact list down to verifier-legal AIR facts (`"fix"` and `(kind K)`), dropping internal markers.
func xaAirOptHFilterIrFacts(flist any, acc any) any {
	if (flist == nil) {
		return reverse(acc)
	} else {
		f := alHead(flist)
		if (alEqual(f, "fix") ||
			(pairp(f) &&
				alEqual(alHead(f), "kind") &&
				pairp(alTail(f)) &&
				stringp(nth(1, f)) &&
				(!(xaAirKindInfo(nth(1, f)) == nil)))) {
			return xaAirOptHFilterIrFacts(alTail(flist), alCons(f, acc))
		} else {
			return xaAirOptHFilterIrFacts(alTail(flist), acc)
		}
	}
}

// Merges converged IR-valid facts from `pm` onto a block's formal parameter specs; returns `(new-params . changed)`.
func xaAirOptHAttachParamFacts(bparams any, pm any, acc any, chg any) any {
	if (bparams == nil) {
		return alCons(reverse(acc), chg)
	} else {
		p := alHead(bparams)
		nm := xaAirVParamName(p)
		ty := xaAirVParamType(p)
		pf0 := xaAirVParamFacts(p)
		add0 := alGet(pm, nm)
		add := func() any { if (add0 == nil) { return nil }; return xaAirOptHFilterIrFacts(add0, nil) }()
		pf1 := func() any { if (add == nil) { return pf0 }; return xaAirOptFactsMerge(pf0, add) }()
		pchg := (!(alEqual(pf1, pf0)))
		return xaAirOptHAttachParamFacts(
			alTail(bparams),
			pm,
			alCons(func() any { if alTruthy(pchg) { return []any{nm, ty, pf1} }; return p }(), acc),
			alOr(chg, func() any { return pchg }),
		)
	}
}

// Checks whether any reachable predecessor of block `b` has RPO rank >= `b`'s rank (indicating a back-edge).
func xaAirOptHHasBackedgeP(preds any, brank any, rpoNum any) any {
	if (preds == nil) {
		return nil
	} else {
		pr := xaAirOptRnGet(rpoNum, alHead(preds))
		if ((!(pr == nil)) && (pr >= brank)) {
			return true
		} else {
			return xaAirOptHHasBackedgeP(alTail(preds), brank, rpoNum)
		}
	}
}

// Collects all non-entry, non-handler loop headers that carry block parameters eligible for fact fixpoint.
func xaAirOptHFindLhBparams(rpo any, blocks any, predsM any, inEdgesM any, rpoNum any, acc any) any {
	if (rpo == nil) {
		return reverse(acc)
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		if ((!(b == 0)) &&
			pairp(xaAirBlkParams(blk)) &&
			(!(alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))) &&
			(!(alTruthy(xaAirOptHHasHandlerInEdgeP(alGet(inEdgesM, b))))) &&
			alTruthy(xaAirOptHHasBackedgeP(alGet(predsM, b), xaAirOptRnGet(rpoNum, b), rpoNum))) {
			return xaAirOptHFindLhBparams(alTail(rpo), blocks, predsM, inEdgesM, rpoNum, alCons(b, acc))
		} else {
			return xaAirOptHFindLhBparams(alTail(rpo), blocks, predsM, inEdgesM, rpoNum, acc)
		}
	}
}

// Fast fact-only instruction scan (no IR mutation) used inside the loop-header parameter fact fixpoint.
func xaAirOptHLhScanInsts(insts any, i any, n any, fm any, condM any, carcdrM any, preFm any, hasCe any, mvM any) any {
	if (i >= n) {
		return []any{fm, condM, preFm, hasCe, carcdrM}
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		dsts := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		facts0 := xaAirInstFacts(ins)
		d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		isCe := ((hasCe == nil) && alEqual(opstr, "h.catch.enter"))
		npre := func() any { if alTruthy(isCe) { return fm }; return preFm }()
		nce := alOr(hasCe, func() any { return isCe })
		if (alEqual(opstr, "h.check") && pairp(dsts) && pairp(args) && pairp(alTail(args))) {
			kf := xaAirOptHKindToFact(xaAirVOpArg1(nth(0, args)))
			nf := func() any { if (kf == nil) { return facts0 }; return xaAirOptFactsAdd(facts0, kf) }()
			fm1 := xaAirOptFmapAddList(fm, d0, nf)
			xop := nth(1, args)
			fm2 := func() any {
				if (alEq(xaAirVOpTag(xop), alSym("var")) && (!(kf == nil))) {
					xv := xaAirVOpArg1(xop)
					fm2a := xaAirOptFmapAdd(fm1, xv, kf)
					if alTruthy(xaAirOptHFactsNonNilP([]any{kf})) {
						return xaAirOptHAddCarcdrParents(xv, carcdrM, fm2a, 0)
					} else {
						return fm2a
					}
				} else {
					return fm1
				}
			}()
			return xaAirOptHLhScanInsts(insts, alWrap((i + 1)), n, fm2, condM, carcdrM, npre, nce, mvM)
		} else if (alEqual(opstr, "h.is") && pairp(dsts) && pairp(args) && pairp(alTail(args))) {
			xop := nth(1, args)
			nc := func() any { if alEq(xaAirVOpTag(xop), alSym("var")) { return alPut(condM, d0, []any{alSym("is"), xaAirVOpArg1(nth(0, args)), xaAirVOpArg1(xop)}) }; return condM }()
			return xaAirOptHLhScanInsts(insts, alWrap((i + 1)), n, fm, nc, carcdrM, npre, nce, mvM)
		} else if (alEqual(opstr, "h.null?") && pairp(dsts) && pairp(args)) {
			xop := nth(0, args)
			nc := func() any { if alEq(xaAirVOpTag(xop), alSym("var")) { return alPut(condM, d0, []any{alSym("null"), xaAirVOpArg1(xop)}) }; return condM }()
			return xaAirOptHLhScanInsts(insts, alWrap((i + 1)), n, fm, nc, carcdrM, npre, nce, mvM)
		} else {
			singleDst := (pairp(dsts) && (alTail(dsts) == nil))
			pf := func() any { if alTruthy(singleDst) { return xaAirOptHDefProvenFact(opstr, args) }; return nil }()
			nf := func() any { if (pf == nil) { return facts0 }; return xaAirOptFactsAdd(facts0, pf) }()
			fm1 := xaAirOptHMvSeedFm(
				opstr,
				dsts,
				args,
				xaAirInstAttrs(ins),
				mvM,
				func() any { if stringp(d0) { return xaAirOptFmapAddList(fm, d0, nf) }; return fm }(),
			)
			fm2 := func() any {
				if (alEqual(opstr, "h.refine") &&
					stringp(d0) &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
					return xaAirOptFmapAddList(fm1, d0, xaAirOptFmapGet(fm1, xaAirVOpArg1(alHead(args))))
				} else {
					return fm1
				}
			}()
			fm3 := func() any {
				if ((alEqual(opstr, "h.car") || alEqual(opstr, "h.cdr")) &&
					pairp(args) &&
					alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
					alTruthy(xaAirOptHFactsNonNilP(xaAirOptHOpFacts(nth(0, args), fm2)))) {
					xv := xaAirVOpArg1(nth(0, args))
					return xaAirOptHAddCarcdrParents(xv, carcdrM, xaAirOptFmapAdd(fm2, xv, []any{"kind", "pair"}), 0)
				} else {
					return fm2
				}
			}()
			ncarcdr := func() any {
				if (alTruthy(singleDst) &&
					stringp(d0) &&
					(alEqual(opstr, "h.car") || alEqual(opstr, "h.cdr")) &&
					pairp(args) &&
					alEq(xaAirVOpTag(nth(0, args)), alSym("var"))) {
					return alPut(carcdrM, d0, xaAirVOpArg1(nth(0, args)))
				} else if (alTruthy(singleDst) &&
					stringp(d0) &&
					alEqual(opstr, "h.refine") &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
					p := alGet(carcdrM, xaAirVOpArg1(alHead(args)))
					if (p == nil) {
						return carcdrM
					} else {
						return alPut(carcdrM, d0, p)
					}
				} else {
					return carcdrM
				}
			}()
			return xaAirOptHLhScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				fm3,
				xaAirOptHNoteCondSrc(condM, opstr, d0, args),
				ncarcdr,
				npre,
				nce,
				mvM,
			)
		}
	}
}

// Single RPO pass of the loop-header fact-only fixpoint computing block exit fact maps.
func xaAirOptHLhScanRpo(rpo any, blocks any, predsM any, inEdgesM any, rpoNum any, idom any, lhPfacts any, exitM any, condM any, carcdrM any, mvM any) any {
	if (rpo == nil) {
		return exitM
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		bparams := xaAirBlkParams(blk)
		insts := xaAirBlkInsts(blk)
		inEdges := alGet(inEdgesM, b)
		isHandler := alOr(
			xaAirOptHHasHandlerInEdgeP(inEdges),
			func() any {
				return xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")
			},
		)
		rpreds := func() any { if ((b == 0) || alTruthy(isHandler)) { return nil }; return xaAirOptHRpreds(alGet(predsM, b), rpoNum) }()
		allDone := func() any { if (rpreds == nil) { return nil }; return xaAirOptHAllDoneP(rpreds, exitM) }()
		inFm := func() any {
			if (b == 0) {
				return xaAirOptHSeedParams(bparams, xaAirOptFmapEmpty())
			} else if alTruthy(isHandler) {
				epf := xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, map[any]any{}, nil)
				pfm := xaAirOptHApplyEdgePfacts(bparams, epf, xaAirOptFmapEmpty())
				return xaAirOptHSeedParams(bparams, pfm)
			} else if (pairp(rpreds) && (alTail(rpreds) == nil) && alTruthy(allDone)) {
				p := alHead(rpreds)
				pfm := xaAirOptHExitField(exitM, p, 0)
				pfm1 := xaAirOptHBranchEdgeFact(alVecRef(blocks, p), bname, condM, carcdrM, pfm)
				epf := func() any { if (bparams == nil) { return map[any]any{} }; return xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, map[any]any{}, nil) }()
				pfm2 := func() any { if (bparams == nil) { return pfm1 }; return xaAirOptHApplyEdgePfacts(bparams, epf, pfm1) }()
				if (bparams == nil) {
					return pfm2
				} else {
					return xaAirOptHSeedParams(bparams, pfm2)
				}
			} else if (pairp(rpreds) && alTruthy(allDone)) {
				p0 := alHead(rpreds)
				fm0 := xaAirOptHExitField(exitM, p0, 0)
				fm1 := xaAirOptHInterPredsFm(alTail(rpreds), exitM, fm0)
				epf := func() any { if (bparams == nil) { return map[any]any{} }; return xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, map[any]any{}, nil) }()
				fm2 := func() any { if (bparams == nil) { return fm1 }; return xaAirOptHApplyEdgePfacts(bparams, epf, fm1) }()
				if (bparams == nil) {
					return fm2
				} else {
					return xaAirOptHSeedParams(bparams, fm2)
				}
			} else {
				dh := xaSbGet(b, idom)
				dom := func() any { if (dh == nil) { return 0 }; return alTail(dh) }()
				pfm := xaAirOptHExitField(exitM, dom, 3)
				fm1 := func() any { if (!(pfm == nil)) { return pfm }; return xaAirOptHExitField(exitM, dom, 0) }()
				fm0 := func() any { if (fm1 == nil) { return xaAirOptFmapEmpty() }; return fm1 }()
				lpm := alGet(lhPfacts, b)
				epf := func() any {
					if (!(lpm == nil)) {
						return lpm
					} else if (bparams == nil) {
						return map[any]any{}
					} else {
						return xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, map[any]any{}, nil)
					}
				}()
				fm2 := func() any { if (bparams == nil) { return fm0 }; return xaAirOptHApplyEdgePfacts(bparams, epf, fm0) }()
				if (bparams == nil) {
					return fm2
				} else {
					return xaAirOptHSeedParams(bparams, fm2)
				}
			}
		}()
		sr := xaAirOptHLhScanInsts(insts, 0, alLen(insts), inFm, condM, carcdrM, nil, nil, mvM)
		efm := nth(0, sr)
		ncond := nth(1, sr)
		ncarcdr := nth(4, sr)
		pre := func() any { if alTruthy(nth(3, sr)) { return nth(2, sr) }; return nil }()
		return xaAirOptHLhScanRpo(
			alTail(rpo),
			blocks,
			predsM,
			inEdgesM,
			rpoNum,
			idom,
			lhPfacts,
			alPut(exitM, b, []any{efm, nil, nil, pre}),
			ncond,
			ncarcdr,
			mvM,
		)
	}
}

// Filters a block-param fact map down to verifier-valid IR facts for each parameter.
func xaAirOptHFilterPmLoop(bparams any, pm any, acc any) any {
	if (bparams == nil) {
		return acc
	} else {
		nm := xaAirVParamName(alHead(bparams))
		fl := alGet(pm, nm)
		vfl := func() any { if (fl == nil) { return nil }; return xaAirOptHFilterIrFacts(fl, nil) }()
		return xaAirOptHFilterPmLoop(
			alTail(bparams),
			pm,
			func() any { if (vfl == nil) { return acc }; return alPut(acc, nm, vfl) }(),
		)
	}
}

// Updates candidate loop-header parameter fact maps from all incoming edges (forward + back-edges).
func xaAirOptHLhUpdateAll(lhs any, blocks any, inEdgesM any, exitM any, prevM any, outM any, chg any) any {
	if (lhs == nil) {
		return alCons(outM, chg)
	} else {
		b := alHead(lhs)
		bparams := xaAirBlkParams(alVecRef(blocks, b))
		epf0 := xaAirOptHCollectInParamFacts(alGet(inEdgesM, b), bparams, exitM, map[any]any{}, nil)
		epf := xaAirOptHFilterPmLoop(bparams, epf0, map[any]any{})
		prev := alGet(prevM, b)
		same := ((!(prev == nil)) && alEqual(epf, prev))
		return xaAirOptHLhUpdateAll(
			alTail(lhs),
			blocks,
			inEdgesM,
			exitM,
			prevM,
			alPut(outM, b, epf),
			alOr(chg, func() any { return (!alTruthy(same)) }),
		)
	}
}

// Bounded monotonically-shrinking fixpoint proving inductive loop-header block-parameter facts.
func xaAirOptHLhFixpoint(lhs any, rpo any, blocks any, predsM any, inEdgesM any, rpoNum any, idom any, curM any, rem any, mvM any) any {
	if (rem <= 0) {
		return map[any]any{}
	} else {
		exitM := xaAirOptHLhScanRpo(
			rpo,
			blocks,
			predsM,
			inEdgesM,
			rpoNum,
			idom,
			curM,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			mvM,
		)
		ur := xaAirOptHLhUpdateAll(lhs, blocks, inEdgesM, exitM, curM, map[any]any{}, nil)
		if (alTail(ur) == nil) {
			return alHead(ur)
		} else {
			return xaAirOptHLhFixpoint(
				lhs,
				rpo,
				blocks,
				predsM,
				inEdgesM,
				rpoNum,
				idom,
				alHead(ur),
				alWrap((rem - 1)),
				mvM,
			)
		}
	}
}

// Checks whether any incoming CFG edge to a block is an exception-handler edge.
func xaAirOptHHasHandlerInEdgeP(inEdges any) any {
	if (inEdges == nil) {
		return nil
	} else if alTruthy(nth(2, alHead(inEdges))) {
		return true
	} else {
		return xaAirOptHHasHandlerInEdgeP(alTail(inEdges))
	}
}

// Tests whether the edge from processed predecessor `p` into block `bname` can be taken: `live-m` maps a block whose
// `br` condition this fact pass folded to its only live successor's name, and a block entered only over dead edges to
// 'none (all its out-edges are dead).
func xaAirOptHEdgeLiveP(p any, liveM any, bname any) any {
	lv := alGet(liveM, p)
	return ((lv == nil) || (stringp(lv) && alEqual(lv, bname)))
}

// Keeps the predecessors in `ps` whose edge into block `bname` can still be taken (xa-air-opt-h-edge-live-p).
func xaAirOptHLivePreds(ps any, liveM any, bname any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaAirOptHLivePreds(
			alTail(ps),
			liveM,
			bname,
			func() any { if alTruthy(xaAirOptHEdgeLiveP(alHead(ps), liveM, bname)) { return alCons(alHead(ps), acc) }; return acc }(),
		)
	}
}

// Keeps the incoming edges `(pred args handler-p)` of block `bname` that can still be taken.
func xaAirOptHLiveInEdges(eds any, liveM any, bname any, acc any) any {
	if (eds == nil) {
		return reverse(acc)
	} else {
		return xaAirOptHLiveInEdges(
			alTail(eds),
			liveM,
			bname,
			func() any { if alTruthy(xaAirOptHEdgeLiveP(alHead(alHead(eds)), liveM, bname)) { return alCons(alHead(eds), acc) }; return acc }(),
		)
	}
}

// Name of the only successor a two-way `br` can take once the fact pass folded its condition (('k truth) in
// cond-m), or nil while both edges stay live.
func xaAirOptHDecidedSucc(term any, condM any) any {
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) {
		targs := xaAirTermArgs(term)
		cOp := nth(0, targs)
		tRef := nth(1, targs)
		fRef := nth(2, targs)
		if (alEq(xaAirVOpTag(cOp), alSym("var")) &&
			alEq(xaAirVOpTag(tRef), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(fRef), alSym("blk-ref")) &&
			(!(alEqual(xaAirVOpArg1(tRef), xaAirVOpArg1(fRef))))) {
			ci := alGet(condM, xaAirVOpArg1(cOp))
			if (!(pairp(ci) && alEq(alHead(ci), alSym("k")))) {
				return nil
			} else if alTruthy(nth(1, ci)) {
				return xaAirVOpArg1(tRef)
			} else {
				return xaAirVOpArg1(fRef)
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Drives AIR-H forward fact propagation in RPO order, joining predecessors, isolating catch handlers,
// and falling back to pre-catch immediate-dominator facts at loop headers. Value, parameter and fixnum facts join
// only predecessors whose edge is live (`live-m`), so a cascade of joins left with one live edge folds in one walk;
// reusable check results still intersect every CFG predecessor, as they must dominate until cfold drops dead edges.
// A single snapshot per block contains exit facts, checks, integer metadata and the optional pre-catch state.
// local
// !unique: blksM: !map
func xaAirOptHFactsRpoLoop(rpo any, blocks []any, predsM any, inEdgesM any, rpoNum any, idom any, lhPfacts any, exitM any, condM any, carcdrM any, subst any, blksM map[any]any, liveM any, mvM any) any {
	if (rpo == nil) {
		return []any{subst, blksM}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		bparams0 := xaAirBlkParams(blk)
		insts := xaAirBlkInsts(blk)
		term0 := xaAirBlkTerm(blk)
		battrs := xaAirBlkAttrs(blk)
		lpm := func() any { if (lhPfacts == nil) { return nil }; return alGet(lhPfacts, b) }()
		ap := func() any { if ((lpm == nil) || (bparams0 == nil)) { return alCons(bparams0, nil) }; return xaAirOptHAttachParamFacts(bparams0, lpm, nil, nil) }()
		bparams := alHead(ap)
		pchg := alTail(ap)
		inEdges0 := alGet(inEdgesM, b)
		isHandler := alOr(
			xaAirOptHHasHandlerInEdgeP(inEdges0),
			func() any {
				return xaAirOptTagsHasP(battrs, "handler")
			},
		)
		rpreds := func() any { if ((b == 0) || alTruthy(isHandler)) { return nil }; return xaAirOptHRpreds(alGet(predsM, b), rpoNum) }()
		allDone := func() any { if (rpreds == nil) { return nil }; return xaAirOptHAllDoneP(rpreds, exitM) }()
		lpreds := func() any { if (alTruthy(allDone) && (alLen(liveM) > 0)) { return xaAirOptHLivePreds(rpreds, liveM, bname, nil) }; return rpreds }()
		deadP := alAnd(allDone, func() any { return (lpreds == nil) })
		fpreds := func() any {
			if (alTruthy(deadP) || alEq(lpreds, rpreds)) {
				return rpreds
			} else if (xaListLen(lpreds) == xaListLen(rpreds)) {
				return rpreds
			} else {
				return lpreds
			}
		}()
		inEdges := func() any { if alEq(fpreds, rpreds) { return inEdges0 }; return xaAirOptHLiveInEdges(inEdges0, liveM, bname, nil) }()
		inMeta := func() any {
			if ((b == 0) || alTruthy(isHandler)) {
				return alCons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty())
			} else if (pairp(fpreds) && (alTail(fpreds) == nil) && alTruthy(allDone)) {
				pm := xaAirOptHExitField(exitM, alHead(fpreds), 2)
				if (pm == nil) {
					return alCons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty())
				} else {
					return pm
				}
			} else if (pairp(fpreds) && alTruthy(allDone)) {
				pm0 := xaAirOptHExitField(exitM, alHead(fpreds), 2)
				if (pm0 == nil) {
					return alCons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty())
				} else {
					return xaAirOptHInterPredsMeta(alTail(fpreds), exitM, pm0)
				}
			} else {
				return alCons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty())
			}
		}()
		inRes := func() any {
			if (b == 0) {
				return alCons(xaAirOptHSeedParams(bparams, xaAirOptFmapEmpty()), xaAirOptFmapEmpty())
			} else if alTruthy(isHandler) {
				epf := xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, map[any]any{}, nil)
				pfm := xaAirOptHApplyEdgePfacts(bparams, epf, xaAirOptFmapEmpty())
				return alCons(xaAirOptHSeedParams(bparams, pfm), xaAirOptFmapEmpty())
			} else if (pairp(fpreds) && (alTail(fpreds) == nil) && alTruthy(allDone)) {
				p := alHead(fpreds)
				pfm := xaAirOptHExitField(exitM, p, 0)
				pchk := func() any { if (alTail(rpreds) == nil) { return xaAirOptHExitField(exitM, p, 1) }; return xaAirOptHInterPredsChk(alTail(rpreds), exitM, xaAirOptHExitField(exitM, alHead(rpreds), 1)) }()
				pfm1 := xaAirOptHBranchEdgeFact(alVecRef(blocks, p), bname, condM, carcdrM, pfm)
				epf := func() any { if (bparams == nil) { return map[any]any{} }; return xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, map[any]any{}, nil) }()
				pfm2 := func() any { if (bparams == nil) { return pfm1 }; return xaAirOptHApplyEdgePfacts(bparams, epf, pfm1) }()
				return alCons(func() any { if (bparams == nil) { return pfm2 }; return xaAirOptHSeedParams(bparams, pfm2) }(), pchk)
			} else if (pairp(fpreds) && alTruthy(allDone)) {
				p0 := alHead(fpreds)
				fm0 := xaAirOptHExitField(exitM, p0, 0)
				fm1 := xaAirOptHInterPredsFm(alTail(fpreds), exitM, fm0)
				ck1 := xaAirOptHInterPredsChk(alTail(rpreds), exitM, xaAirOptHExitField(exitM, alHead(rpreds), 1))
				epf := func() any { if (bparams == nil) { return map[any]any{} }; return xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, map[any]any{}, nil) }()
				fm2 := func() any { if (bparams == nil) { return fm1 }; return xaAirOptHApplyEdgePfacts(bparams, epf, fm1) }()
				return alCons(func() any { if (bparams == nil) { return fm2 }; return xaAirOptHSeedParams(bparams, fm2) }(), ck1)
			} else {
				dh := xaSbGet(b, idom)
				dom := func() any { if (dh == nil) { return 0 }; return alTail(dh) }()
				snapshot := alGet(exitM, dom)
				fm1 := func() any { if (snapshot == nil) { return nil }; return alOr(alVecRef(snapshot, 3), func() any { return alVecRef(snapshot, 0) }) }()
				ck1 := func() any { if (snapshot == nil) { return nil }; return alOr(alVecRef(snapshot, 4), func() any { return alVecRef(snapshot, 1) }) }()
				fm0 := func() any { if (fm1 == nil) { return xaAirOptFmapEmpty() }; return fm1 }()
				ck0 := func() any { if (ck1 == nil) { return xaAirOptFmapEmpty() }; return ck1 }()
				return alCons(func() any { if (bparams == nil) { return fm0 }; return xaAirOptHSeedParams(bparams, fm0) }(), ck0)
			}
		}()
		ir := xaAirOptHFactsInsts(
			insts,
			0,
			alLen(insts),
			alHead(inRes),
			alTail(inRes),
			condM,
			carcdrM,
			alHead(inMeta),
			alTail(inMeta),
			subst,
			nil,
			nil,
			nil,
			nil,
			nil,
			mvM,
		)
		ninsts := alHead(ir)
		ir1 := alTail(ir)
		efm := alHead(ir1)
		ir2 := alTail(ir1)
		echk := alHead(ir2)
		ir3 := alTail(ir2)
		ncond := alHead(ir3)
		ir4 := alTail(ir3)
		ecint := alHead(ir4)
		ir5 := alTail(ir4)
		eshr1 := alHead(ir5)
		ir6 := alTail(ir5)
		nsubst := alHead(ir6)
		ir7 := alTail(ir6)
		ichg := alHead(ir7)
		ir8 := alTail(ir7)
		ir9 := alTail(ir8)
		ir10 := alTail(ir9)
		hasCe := alHead(ir10)
		ncarcdr := alHead(alTail(ir10))
		nterm := xaAirOptSubstTerm(term0, nsubst)
		bchg := alOr(pchg, func() any { return alOr(ichg, func() any { return (!(alEq(nterm, term0))) }) })
		nlive := func() any {
			if alTruthy(deadP) {
				return alPut(liveM, b, alSym("none"))
			} else {
				ls := xaAirOptHDecidedSucc(nterm, ncond)
				if (ls == nil) {
					return liveM
				} else {
					return alPut(liveM, b, ls)
				}
			}
		}()
		return xaAirOptHFactsRpoLoop(
			alTail(rpo),
			blocks,
			predsM,
			inEdgesM,
			rpoNum,
			idom,
			lhPfacts,
			alPut(exitM, b, []any{
				efm,
				echk,
				alCons(ecint, eshr1),
				func() any { if alTruthy(hasCe) { return alHead(ir8) }; return nil }(),
				func() any { if alTruthy(hasCe) { return alHead(ir9) }; return nil }(),
			}),
			ncond,
			ncarcdr,
			nsubst,
			func() any { if alTruthy(bchg) { return alPut(blksM, b, xaAirMkBlk(b, bname, bparams, ninsts, nterm, battrs)) }; return blksM }(),
			nlive,
			mvM,
		)
	}
}

// Overlays a sparse map of modified blocks onto the original block vector to build the updated vector.
func xaAirOptHMergeBlks(blocks any, b any, nb any, blksM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		nb1 := alGet(blksM, b)
		return xaAirOptHMergeBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			blksM,
			alCons(func() any { if (nb1 == nil) { return alVecRef(blocks, b) }; return nb1 }(), acc),
		)
	}
}

// Builds succs, preds, and in-edges for AIR-H facts using in-place `!map`s, skipping instruction scans without handlers.
// !unique: succsM: !map, predsM: !map, inEdgesM: !map
func xaAirOptHCfgLoop(blocks any, b any, nb any, blkidx any, hasHnd any, succsM map[any]any, predsM map[any]any, inEdgesM map[any]any) any {
	if (b >= nb) {
		return []any{succsM, predsM, inEdgesM}
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, nil) }()
		alledges := func() any {
			if alTruthy(hasHnd) {
				insts := xaAirBlkInsts(blk)
				cres := xaAirVCatchEdgesInsts(insts, 0, alLen(insts), blkidx, nil, map[any]any{})
				return xaAppendFast(tedges, alHead(cres))
			} else {
				return tedges
			}
		}()
		succs := xaAirVEdgesToSuccs(alledges, nil)
		return xaAirOptHCfgLoop(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			hasHnd,
			alPut(succsM, b, succs),
			xaAirOptAddPredsU(b, succs, predsM),
			xaAirOptAddInEdgesU(b, alledges, inEdgesM),
		)
	}
}

// Checks in O(B) whether any reachable block has a backedge (predecessor with RPO rank >= block's rank).
func xaAirOptHAnyBackedgeP(rpo any, predsM any, rpoNum any) any {
	if (rpo == nil) {
		return nil
	} else {
		b := alHead(rpo)
		if alTruthy(xaAirOptHHasBackedgeP(alGet(predsM, b), xaAirOptRnGet(rpoNum, b), rpoNum)) {
			return true
		} else {
			return xaAirOptHAnyBackedgeP(alTail(rpo), predsM, rpoNum)
		}
	}
}

// Single-block AIR-H needs intra-block facts and substitutions but no predecessor or exit-state tables.
// local
func xaAirOptHFactsOne(blocks any, mvM any) any {
	blk := alVecRef(blocks, 0)
	params := xaAirBlkParams(blk)
	insts := xaAirBlkInsts(blk)
	term := xaAirBlkTerm(blk)
	rr := alCons([]any{0}, alPut(map[any]any{}, 0, 0))
	ir := xaAirOptHFactsInsts(
		insts,
		0,
		alLen(insts),
		xaAirOptHSeedParams(params, xaAirOptFmapEmpty()),
		xaAirOptFmapEmpty(),
		map[any]any{},
		map[any]any{},
		xaAirOptPmapEmpty(),
		xaAirOptPmapEmpty(),
		map[any]any{},
		nil,
		nil,
		nil,
		nil,
		nil,
		mvM,
	)
	nt := xaAirOptSubstTerm(term, nth(6, ir))
	if (alTruthy(nth(7, ir)) || (!(alEq(term, nt)))) {
		return []any{
			[]any{xaAirMkBlk(0, xaAirBlkName(blk), params, alHead(ir), nt, xaAirBlkAttrs(blk))},
			true,
			rr,
		}
	} else {
		return []any{blocks, nil, rr}
	}
}

// Executes AIR-H fact propagation and guard elimination with optional multi-value return-slot facts `mv-m`.
func xaAirOptHFactsWithRpoMv(blocks any, blkidx any, mvM any) any {
	nb := alLen(blocks)
	if (nb <= 0) {
		return []any{blocks, nil, nil}
	} else if (nb == 1) {
		return xaAirOptHFactsOne(blocks, mvM)
	} else {
		return xaAirOptHFactsMulti(blocks, blkidx, nb, mvM)
	}
}

// Executes AIR-H fact propagation and guard elimination over a block vector and applies deferred substs.
func xaAirOptHFactsWithRpo(blocks any, blkidx any) any {
	return xaAirOptHFactsWithRpoMv(blocks, blkidx, nil)
}

// Propagate facts where multiple blocks can contribute incoming facts or exceptional edges.
// local
func xaAirOptHFactsMulti(blocks any, blkidx any, nb int64, mvM any) any {
	hasHnd := xaAirOptHasHandlerP(blocks, 0, nb)
	hcfg := xaAirOptHCfgLoop(blocks, 0, nb, blkidx, hasHnd, map[any]any{}, map[any]any{}, map[any]any{})
	rpo := xaAirOptRpoDense(blocks, blkidx, hasHnd, nth(0, hcfg))
	rpoNum := xaAirOptRpoRank(rpo, nb)
	rpoPair := alCons(rpo, rpoNum)
	predsM := nth(1, hcfg)
	inEdgesM := nth(2, hcfg)
	hasLoop := xaAirOptHAnyBackedgeP(rpo, predsM, rpoNum)
	idom := func() any { if alTruthy(hasLoop) { return func() any { if i64Vecp(rpoNum) { return xaAirOptIdomDense(rpo, predsM, nb, rpoNum) }; return xaAirVComputeIdomLoop(rpo, predsM, alPut(map[any]any{}, 0, 0), xaAirOptRnMap(rpo, rpoNum)) }() }; return map[any]any{} }()
	lhs := func() any { if alTruthy(hasLoop) { return xaAirOptHFindLhBparams(rpo, blocks, predsM, inEdgesM, rpoNum, nil) }; return nil }()
	lhPfacts := func() any { if (lhs == nil) { return nil }; return xaAirOptHLhFixpoint(lhs, rpo, blocks, predsM, inEdgesM, rpoNum, idom, map[any]any{}, 3, mvM) }()
	allVis := (xaAirOptRnCount(rpoNum) == nb)
	res := xaAirOptHFactsRpoLoop(
		rpo,
		blocks,
		predsM,
		inEdgesM,
		func() any { if alTruthy(allVis) { return nil }; return rpoNum }(),
		idom,
		lhPfacts,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		mvM,
	)
	subst := nth(0, res)
	blksM := nth(1, res)
	changed := (alLen(blksM) > 0)
	hasSubst := (alLen(subst) > 0)
	if (alTruthy(changed) || alTruthy(hasSubst)) {
		next := func() any { if alTruthy(changed) { return xaAirOptHMergeBlks(blocks, 0, nb, blksM, nil) }; return blocks }()
		return []any{
			func() any { if ((!alTruthy(hasSubst)) || alTruthy(allVis)) { return next }; return xaAirOptApplySubstBlks(next, 0, nb, subst, nil) }(),
			true,
			rpoPair,
		}
	} else {
		return []any{blocks, nil, rpoPair}
	}
}

// Runs AIR-H fact propagation over raw block arrays and returns `(blocks . changed-p)`.
func xaAirOptHFactsCore(blocks any, blkidx any) any {
	r := xaAirOptHFactsWithRpo(blocks, blkidx)
	return alCons(nth(0, r), nth(1, r))
}

// Standalone AIR-H fact-propagation and redundant-check elimination pass on a function.
func xaAirOptHFacts(fn any) any {
	r := xaAirOptHFactsCore(xaAirFnBlocks(fn), xaAirFnBlkidx(fn))
	if (alTail(r) == nil) {
		return fn
	} else {
		return xaAirOptRebuildFn(fn, alHead(r))
	}
}

// H-level Constant Folding & Branch Simplification
// Resolves an AIR-H operand to a tagged constant (nil, case-folded sym, or 61-bit fix) from immediates or cval-m.
func xaAirOptHResolveCval(opnd any, cvalM any) any {
	if (!pairp(opnd)) {
		return nil
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("imm-nil")) {
			return alCons(nil, nil)
		} else if alEq(tag, alSym("imm-t")) {
			return alCons(alSym("sym"), "t")
		} else if alEq(tag, alSym("imm-sym")) {
			return alCons(alSym("sym"), stringDowncase(alStr(nth(1, opnd))))
		} else if alEq(tag, alSym("imm-i")) {
			n := nth(1, opnd)
			if alTruthy(xaAirLFixnumFits(n)) {
				return alCons(alSym("fix"), n)
			} else {
				return nil
			}
		} else if alEq(tag, alSym("var")) {
			return alGet(cvalM, nth(1, opnd))
		} else if alEq(tag, alSym("imm-data")) {
			literals := alGet(cvalM, alSym("literal-vecs"))
			v := func() any { if (literals == nil) { return nil }; return alGet(literals, alStr(nth(1, opnd))) }()
			if (v == nil) {
				return nil
			} else {
				return alCons(alSym("vec"), v)
			}
		} else {
			return nil
		}
	}
}

// Evaluates h.eq statically for identical SSA vars or resolved constants (folding t with sym t, case-insensitive).
func xaAirOptHEvalEq(aOp any, bOp any, cvalM any) any {
	if (alEq(xaAirVOpTag(aOp), alSym("var")) &&
		alEq(xaAirVOpTag(bOp), alSym("var")) &&
		alEqual(xaAirVOpArg1(aOp), xaAirVOpArg1(bOp))) {
		return alCons(true, true)
	} else {
		ca := xaAirOptHResolveCval(aOp, cvalM)
		cb := xaAirOptHResolveCval(bOp, cvalM)
		if ((ca == nil) || (cb == nil)) {
			return nil
		} else {
			ta := alHead(ca)
			tb := alHead(cb)
			if (!(alEq(ta, tb))) {
				return alCons(true, nil)
			} else if (alEq(ta, nil) || alEq(ta, true)) {
				return alCons(true, true)
			} else if alEq(ta, alSym("sym")) {
				return alCons(true, alEqual(alTail(ca), alTail(cb)))
			} else if alEq(ta, alSym("fix")) {
				return alCons(true, (alTail(ca) == alTail(cb)))
			} else {
				return nil
			}
		}
	}
}

// Constant-folds wrapping fixnum binary ops (h.fx.*), leaving division or modulo by zero unfolded.
func xaAirOptHEvalFxBin(opstr any, a any, b any) any {
	if alEqual(opstr, "h.fx.add") {
		return alCons(true, alWrap((a + b)))
	} else if alEqual(opstr, "h.fx.sub") {
		return alCons(true, alWrap((a - b)))
	} else if alEqual(opstr, "h.fx.mul") {
		return alCons(true, alWrap((a * b)))
	} else if alEqual(opstr, "h.fx.and") {
		return alCons(true, (a & b))
	} else if alEqual(opstr, "h.fx.or") {
		return alCons(true, (a | b))
	} else if alEqual(opstr, "h.fx.xor") {
		return alCons(true, (a ^ b))
	} else if alEqual(opstr, "h.fx.shl") {
		return alCons(true, alWrap(alShl(a, b)))
	} else if alEqual(opstr, "h.fx.shr") {
		return alCons(true, alShr(a, b))
	} else if (alEqual(opstr, "h.fx.div") && (!(b == 0))) {
		return alCons(true, alWrap(alDiv(a, b)))
	} else if (alEqual(opstr, "h.fx.mod") && (!(b == 0))) {
		return alCons(true, alMod(a, b))
	} else {
		return nil
	}
}

// Constant-folds fixnum and generic numeric comparisons on two known fixnums.
func xaAirOptHEvalFxCmp(opstr any, a any, b any) any {
	if (alEqual(opstr, "h.fx.eq") || alEqual(opstr, "h.num.eq")) {
		return alCons(true, (a == b))
	} else if (alEqual(opstr, "h.fx.lt") || alEqual(opstr, "h.lt")) {
		return alCons(true, (a < b))
	} else if (alEqual(opstr, "h.fx.le") || alEqual(opstr, "h.le")) {
		return alCons(true, (a <= b))
	} else if (alEqual(opstr, "h.fx.gt") || alEqual(opstr, "h.gt")) {
		return alCons(true, (a > b))
	} else if (alEqual(opstr, "h.fx.ge") || alEqual(opstr, "h.ge")) {
		return alCons(true, (a >= b))
	} else {
		return nil
	}
}

// Constant-folds generic h.add/h.sub/h.mul on two fixnums only when the exact result fits in 61 bits
// so BigInt-promoting arithmetic is never mis-folded.
func xaAirOptHEvalGenArith(opstr any, a any, b any) any {
	r := func() any {
		if alEqual(opstr, "h.add") {
			return (a + b)
		} else if alEqual(opstr, "h.sub") {
			return (a - b)
		} else if alEqual(opstr, "h.mul") {
			return (a * b)
		} else {
			return nil
		}
	}()
	if (numberp(r) && alTruthy(xaAirLFixnumFits(r))) {
		return alCons(true, r)
	} else {
		return nil
	}
}

// Evaluates safe scalar projections of a boxed static vector, preserving errors on other operands.
func xaAirOptHCfoldVecRead(op any, args any, cvalM any) any {
	a := xaAirOptHResolveCval(alHead(args), cvalM)
	if (!(alEq(alHead(a), alSym("vec")))) {
		return nil
	} else {
		v := alTail(a)
		n := alLen(v)
		if alEqual(op, "h.vec.len") {
			return alCons(alSym("fix"), n)
		} else {
			idx := xaAirOptHResolveCval(nth(1, args), cvalM)
			i := alTail(idx)
			if (alEq(alHead(idx), alSym("fix")) && (i >= 0) && (i < n)) {
				e := alVecRef(v, i)
				if (numberp(e) && (!f64p(e)) && alTruthy(xaAirLFixnumFits(e))) {
					return alCons(alSym("fix"), e)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Intra-block AIR-H constant folding for immutable vector reads, predicates, and scalar arithmetic.
func xaAirOptHCfoldInsts(insts any, i any, n any, cvalM any, cb1M any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			cvalM,
			cb1M,
			chg,
		}
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		op := xaAirInstOp(ins)
		args := xaAirInstArgs(ins)
		facts := xaAirInstFacts(ins)
		src := xaAirInstSrc(ins)
		attrs := xaAirInstAttrs(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (alEqual(opstr, "h.const") && stringp(d0) && pairp(args)) {
			cv := xaAirOptHResolveCval(nth(0, args), cvalM)
			return xaAirOptHCfoldInsts(
				insts,
				alWrap((i + 1)),
				n,
				func() any { if (cv == nil) { return cvalM }; return alPut(cvalM, d0, cv) }(),
				cb1M,
				alCons(ins, acc),
				chg,
			)
		} else if (alEqual(opstr, "h.refine") && stringp(d0) && pairp(args)) {
			cv := xaAirOptHResolveCval(alHead(args), cvalM)
			if (pairp(cv) &&
				alEq(alHead(cv), alSym("fix")) &&
				(attrs == nil) &&
				alTruthy(xaAirOptHRefinePrefixOkP(insts, alWrap((i + 1)), n, alPut(cvalM, d0, cv)))) {
				return xaAirOptHCfoldInsts(
					insts,
					alWrap((i + 1)),
					n,
					alPut(cvalM, d0, cv),
					cb1M,
					alCons(xaAirMkInst(dsts, "h.const", []any{[]any{alSym("imm-i"), alTail(cv)}}, []any{"fix"}, src, nil), acc),
					true,
				)
			} else {
				return xaAirOptHCfoldInsts(
					insts,
					alWrap((i + 1)),
					n,
					func() any { if (!(cv == nil)) { return alPut(cvalM, d0, cv) }; return cvalM }(),
					cb1M,
					alCons(ins, acc),
					chg,
				)
			}
		} else if (stringp(d0) && pairp(args) && (alEqual(opstr, "h.vec.len") || alEqual(opstr, "h.vec.ref"))) {
			cv := xaAirOptHCfoldVecRead(opstr, args, cvalM)
			if (cv == nil) {
				return xaAirOptHCfoldInsts(insts, alWrap((i + 1)), n, cvalM, cb1M, alCons(ins, acc), chg)
			} else {
				ni := xaAirMkInst(dsts, "h.const", []any{[]any{alSym("imm-i"), alTail(cv)}}, []any{"fix"}, src, nil)
				return xaAirOptHCfoldInsts(
					insts,
					alWrap((i + 1)),
					n,
					alPut(cvalM, d0, cv),
					cb1M,
					alCons(ni, acc),
					true,
				)
			}
		} else if (alEqual(opstr, "h.is") &&
			stringp(d0) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-kind")) &&
			alEqual(xaAirVOpArg1(alHead(args)), "vec") &&
			alEq(alHead(xaAirOptHResolveCval(nth(1, args), cvalM)), alSym("vec"))) {
			ni := xaAirOptHB1FoldInst(dsts, src, attrs, true)
			return xaAirOptHCfoldInsts(
				insts,
				alWrap((i + 1)),
				n,
				cvalM,
				alPut(cb1M, d0, alSym("true")),
				alCons(ni, acc),
				true,
			)
		} else if (alEqual(opstr, "h.null?") && stringp(d0) && pairp(args)) {
			ca := xaAirOptHResolveCval(nth(0, args), cvalM)
			if (ca == nil) {
				return xaAirOptHCfoldInsts(insts, alWrap((i + 1)), n, cvalM, cb1M, alCons(ins, acc), chg)
			} else {
				truth := alEq(alHead(ca), nil)
				nins := xaAirOptHB1FoldInst(dsts, src, attrs, truth)
				return xaAirOptHCfoldInsts(
					insts,
					alWrap((i + 1)),
					n,
					cvalM,
					alPut(cb1M, d0, func() any { if alTruthy(truth) { return alSym("true") }; return alSym("false") }()),
					alCons(nins, acc),
					true,
				)
			}
		} else if ((alEqual(opstr, "h.eq") || alEqual(opstr, "h.ne")) &&
			stringp(d0) &&
			pairp(args) &&
			pairp(alTail(args))) {
			er := xaAirOptHEvalEq(nth(0, args), nth(1, args), cvalM)
			if (er == nil) {
				return xaAirOptHCfoldInsts(insts, alWrap((i + 1)), n, cvalM, cb1M, alCons(ins, acc), chg)
			} else {
				truth := func() any { if alEqual(opstr, "h.eq") { return alTail(er) }; return (!alTruthy(alTail(er))) }()
				nins := xaAirOptHB1FoldInst(dsts, src, attrs, truth)
				return xaAirOptHCfoldInsts(
					insts,
					alWrap((i + 1)),
					n,
					cvalM,
					alPut(cb1M, d0, func() any { if alTruthy(truth) { return alSym("true") }; return alSym("false") }()),
					alCons(nins, acc),
					true,
				)
			}
		} else if (stringp(d0) && pairp(args) && pairp(alTail(args))) {
			ca := xaAirOptHResolveCval(nth(0, args), cvalM)
			if ((!(ca == nil)) && alEq(alHead(ca), alSym("fix"))) {
				cb := xaAirOptHResolveCval(nth(1, args), cvalM)
				if ((!(cb == nil)) && alEq(alHead(cb), alSym("fix"))) {
					av := alTail(ca)
					bv := alTail(cb)
					fxr := xaAirOptHEvalFxBin(opstr, av, bv)
					gar := func() any { if (fxr == nil) { return xaAirOptHEvalGenArith(opstr, av, bv) }; return fxr }()
					if (!(gar == nil)) {
						rv := xaAirOptFxWrap(alTail(gar))
						nf := xaAirOptFactsAdd(xaAirOptFactsDelUnique(facts), "fix")
						nins := xaAirMkInst(dsts, "h.const", []any{[]any{alSym("imm-i"), rv}}, nf, src, attrs)
						return xaAirOptHCfoldInsts(
							insts,
							alWrap((i + 1)),
							n,
							alPut(cvalM, d0, alCons(alSym("fix"), rv)),
							cb1M,
							alCons(nins, acc),
							true,
						)
					} else {
						cmpr := xaAirOptHEvalFxCmp(opstr, av, bv)
						if (cmpr == nil) {
							return xaAirOptHCfoldInsts(insts, alWrap((i + 1)), n, cvalM, cb1M, alCons(ins, acc), chg)
						} else {
							truth := alTail(cmpr)
							nins := xaAirOptHB1FoldInst(dsts, src, attrs, truth)
							return xaAirOptHCfoldInsts(
								insts,
								alWrap((i + 1)),
								n,
								cvalM,
								alPut(cb1M, d0, func() any { if alTruthy(truth) { return alSym("true") }; return alSym("false") }()),
								alCons(nins, acc),
								true,
							)
						}
					}
				} else {
					return xaAirOptHCfoldInsts(insts, alWrap((i + 1)), n, cvalM, cb1M, alCons(ins, acc), chg)
				}
			} else {
				return xaAirOptHCfoldInsts(insts, alWrap((i + 1)), n, cvalM, cb1M, alCons(ins, acc), chg)
			}
		} else {
			return xaAirOptHCfoldInsts(insts, alWrap((i + 1)), n, cvalM, cb1M, alCons(ins, acc), chg)
		}
	}
}

// Strips "unique" and "young" ownership facts when folding a defining instruction into a constant.
func xaAirOptFactsDelUnique(facts any) any {
	return xaAirOptAttrsDelLoop(xaAirOptAttrsDelLoop(facts, "unique", nil), "young", nil)
}

// Rewrites a conditional br terminator into an unconditional jump when its b1 condition is statically known.
func xaAirOptCfoldTerm(term any, cb1M any) any {
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) {
		args := xaAirTermArgs(term)
		cOp := nth(0, args)
		if alEq(xaAirVOpTag(cOp), alSym("var")) {
			cv := alGet(cb1M, xaAirVOpArg1(cOp))
			if (cv == nil) {
				return term
			} else {
				tgt := func() any { if alEq(cv, alSym("true")) { return nth(1, args) }; return nth(2, args) }()
				return xaAirMkTerm("jump", []any{tgt}, xaAirTermSrc(term), xaAirTermAttrs(term))
			}
		} else {
			return term
		}
	} else {
		return term
	}
}

// Runs AIR-H constant folding and branch simplification across blocks in RPO order.
func xaAirOptHCfoldRpoLoop(rpo any, blocks any, cvalM any, cb1M any, blksM any) any {
	if (rpo == nil) {
		return blksM
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ir := xaAirOptHCfoldInsts(insts, 0, alLen(insts), cvalM, cb1M, nil, nil)
		ncval := nth(1, ir)
		ncb1 := nth(2, ir)
		ichg := nth(3, ir)
		term0 := xaAirBlkTerm(blk)
		nterm := xaAirOptCfoldTerm(term0, ncb1)
		bchg := alOr(ichg, func() any { return (!(alEq(nterm, term0))) })
		nblksM := func() any { if alTruthy(bchg) { return alPut(blksM, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, ir), nterm, xaAirBlkAttrs(blk))) }; return blksM }()
		return xaAirOptHCfoldRpoLoop(alTail(rpo), blocks, ncval, ncb1, nblksM)
	}
}

// Executes AIR-H constant folding and branch simplification on a block vector and merges modified blocks.
func xaAirOptHCfoldWithRpo(blocks any, blkidx any, rpoOpt any, literals any) any {
	nb := alLen(blocks)
	if (nb <= 0) {
		return alCons(blocks, nil)
	} else {
		rpo := func() any {
			if (nb == 1) {
				return []any{0}
			} else if (!(rpoOpt == nil)) {
				return rpoOpt
			} else {
				return alHead(xaAirOptBlksRpo(blocks, blkidx))
			}
		}()
		cvals := func() any { if (literals == nil) { return map[any]any{} }; return alPut(map[any]any{}, alSym("literal-vecs"), literals) }()
		blksM := xaAirOptHCfoldRpoLoop(rpo, blocks, cvals, map[any]any{}, map[any]any{})
		if (alLen(blksM) == 0) {
			return alCons(blocks, nil)
		} else {
			return alCons(xaAirOptHMergeBlks(blocks, 0, nb, blksM, nil), true)
		}
	}
}

// Runs AIR-H constant folding and branch simplification without a cached RPO, returning `(blocks . changed-p)`.
func xaAirOptHCfoldCore(blocks any, blkidx any) any {
	return xaAirOptHCfoldWithRpo(blocks, blkidx, nil, nil)
}

// Standalone AIR-H constant-folding and branch-simplification pass on a function.
func xaAirOptHCfold(fn any) any {
	r := xaAirOptHCfoldCore(xaAirFnBlocks(fn), xaAirFnBlkidx(fn))
	if (alTail(r) == nil) {
		return fn
	} else {
		return xaAirOptRebuildFn(fn, alHead(r))
	}
}

// H-level DCE & unreachable block pruning
// Prunes CFG-unreachable blocks and runs reverse-RPO effect-safe DCE on an AIR-H function.
func xaAirOptHDce(fn any) any {
	return xaAirOptDceFn(xaAirOptPruneUnreachable(fn))
}

// Bounded Leaf Inliner at AIR-H
// True when `fn` carries a wproof-pinned or finalized attribute that inlining must never inline or mutate.
// local
func xaAirOptHInlinePinnedP(fn any) any {
	attrs := xaAirFnAttrs(fn)
	return alOr(
		xaAirVHasAttrP(attrs, "wproof"),
		func() any {
			return alOr(
				xaAirVHasAttrP(attrs, "wproof-body"),
				func() any {
					return alOr(
						xaAirVHasAttrP(attrs, "wproof-calls"),
						func() any {
							return xaAirVHasAttrP(attrs, "h-final")
						},
					)
				},
			)
		},
	)
}

// Rejects AIR-H candidates with instrumentation, special entry/wproof ABI, or dynamic return arity.
func xaAirOptHInlineFnForbiddenAttrP(fn any) any {
	attrs := xaAirFnAttrs(fn)
	return alOr(
		xaAirVHasAttrP(attrs, "noinline"),
		func() any {
			return alOr(
				xaAirVHasAttrP(attrs, "entry"),
				func() any {
					return alOr(
						xaAirVHasAttrP(attrs, "noguard"),
						func() any {
							return alOr(
								xaAirVHasAttrP(attrs, "prof-fid"),
								func() any {
									return alOr(
										xaAirVHasAttrP(attrs, "trace"),
										func() any {
											return alOr(
												xaAirVHasAttrP(attrs, "noreturn"),
												func() any {
													return alOr(xaAirVHasAttrP(attrs, "var-results"), func() any { return xaAirOptHInlinePinnedP(fn) })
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

// Checks whether any destination SSA value carries the "unique" FBIP ownership fact (blocking inlining).
func xaAirOptHInlineDstsUniqueP(dsts any, valtbl any) any {
	if (dsts == nil) {
		return nil
	} else if alTruthy(xaAirVHasFactP(xaAirVValFacts(xaAirVDstName(alHead(dsts)), valtbl), "unique")) {
		return true
	} else {
		return xaAirOptHInlineDstsUniqueP(alTail(dsts), valtbl)
	}
}

// Verifies that none of a candidate callee's parameters carry "unique" ownership facts.
func xaAirOptHInlineParamsOkP(params any, valtbl any) any {
	if (params == nil) {
		return true
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		if (alTruthy(xaAirVHasFactP(xaAirVParamFacts(p), "unique")) ||
			alTruthy(xaAirVHasFactP(xaAirVValFacts(nm, valtbl), "unique"))) {
			return nil
		} else {
			return xaAirOptHInlineParamsOkP(alTail(params), valtbl)
		}
	}
}

// Ensures every imm-data operand in a candidate callee references immutable data (vector literals; boxed f64 if `rt-ok`).
func xaAirOptHInlineDataOkP(args any, dataKinds any) any {
	if (args == nil) {
		return true
	} else {
		a := alHead(args)
		if alEq(xaAirVOpTag(a), alSym("imm-data")) {
			dk := alGet(dataKinds, alStr(xaAirVOpArg1(a)))
			if (alEqual(dk, "string") ||
				alEqual(dk, "symbol") ||
				alEqual(dk, "bigint") ||
				alEqual(dk, "vec") ||
				(alEqual(dk, "f64") && alTruthy(alGet(dataKinds, alSym("rt-ok"))))) {
				return xaAirOptHInlineDataOkP(alTail(args), dataKinds)
			} else {
				return nil
			}
		} else {
			return xaAirOptHInlineDataOkP(alTail(args), dataKinds)
		}
	}
}

// Whitelist of non-reentrant, non-allocating leaf runtime routines that only read or write foreign/ffi
// memory and never capture continuations, inspect caller frames, mutate the sandbox TLS slot or invoke
// closures. Added so small `!ffi` helpers (streaming parsers, scanners) that call just one of these
// leaves can be inlined at AIR-H, letting GVN eliminate repeated `rdi` / `sandbox` checks across calls.
func xaAirOptHInlineLeafRtP(rtName any) any {
	if (!stringp(rtName)) {
		return nil
	} else {
		return (alEqual(rtName, "rt_ffi_find_json_special") ||
			alEqual(rtName, "rt_ffi_skip_json_ws") ||
			alEqual(rtName, "rt_ffi_span_eq") ||
			alEqual(rtName, "rt_ffi_memeq") ||
			alEqual(rtName, "rt_ffi_copy_at") ||
			alEqual(rtName, "rt_ffi_memcpy") ||
			alEqual(rtName, "rt_ffi_memset") ||
			alEqual(rtName, "rt_ffi_read_u8") ||
			alEqual(rtName, "rt_ffi_write_u8") ||
			alEqual(rtName, "rt_ffi_read_i64_fx") ||
			alEqual(rtName, "rt_ffi_read_i32") ||
			alEqual(rtName, "rt_ffi_read_u32") ||
			alEqual(rtName, "rt_ffi_write_i32") ||
			alEqual(rtName, "rt_ffi_read_u32_be") ||
			alEqual(rtName, "rt_ffi_write_u32_be") ||
			alEqual(rtName, "rt_ffi_read_u64_be") ||
			alEqual(rtName, "rt_ffi_write_u64_be") ||
			alEqual(rtName, "rt_ffi_write_i64") ||
			alEqual(rtName, "rt_ffi_read_f64") ||
			alEqual(rtName, "rt_ffi_write_f64") ||
			alEqual(rtName, "rt_ffi_read_f32") ||
			alEqual(rtName, "rt_ffi_write_f32") ||
			alEqual(rtName, "rt_ffi_f64_dot_ptr") ||
			alEqual(rtName, "rt_ffi_scan_copy_json_str") ||
			alEqual(rtName, "rt_ffi_parse_i64_to") ||
			alEqual(rtName, "rt_ffi_read_leb128_to") ||
			alEqual(rtName, "rt_ffi_read_zigzag_to") ||
			alEqual(rtName, "rt_ffi_read_zigzag_array") ||
			alEqual(rtName, "rt_ffi_parse_f64_to") ||
			alEqual(rtName, "rt_ffi_write_leb128") ||
			alEqual(rtName, "rt_ffi_write_zigzag") ||
			alEqual(rtName, "rt_ffi_write_zigzag_from") ||
			alEqual(rtName, "rt_ffi_write_zigzag_array") ||
			alEqual(rtName, "rt_ffi_write_bytes") ||
			alEqual(rtName, "rt_ffi_write_i64_dec"))
	}
}

// True when a direct `call`/`call.u` inside a candidate acyclic callee is safe to clone during AIR-H inlining.
// Accepts only a static `imm-sym` target distinct from the enclosing callee name (blocking direct self-recursion
// expansion; caller-name indirect recursion is already bounded by the 360/200-inst caller growth budget and the
// 2-pass cap in `xa-air-opt-h-inline-local-fns`). Rejects `ret-guard`/`handler`/`noinline`/`unique`/`caps`/
// `safepoint` attrs (accepting only absent or `(cap ffi)` matching `xa-air-opt-h-inline-call-rt-ok-p`), `unique`
// facts, `unique` dsts, and enforces immutable-data args. Enables fast-path / cold-slow-path helper inlining.
// Under the `keep-frames` data-kinds flag (`xa-air-opt-h-inline-mod`) it accepts none: the callee's frame is live
// across such a non-tail call, so cloning it would drop that frame from runtime backtraces.
func xaAirOptHInlineDirCallOkP(opstr any, calleeName any, valtbl any, dataKinds any, args any, attrs any, facts any, dsts any) any {
	return alAnd(
		(alGet(dataKinds, alSym("keep-frames")) == nil),
		func() any {
			return alAnd(
				(alEqual(opstr, "call") || alEqual(opstr, "call.u")),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
								func() any {
									return alAnd(
										(!(alEqual(alStr(xaAirVOpArg1(alHead(args))), calleeName))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(attrs, "ret-guard")))),
												func() any {
													return alAnd(
														(!(alTruthy(xaAirVHasAttrP(attrs, "handler")))),
														func() any {
															return alAnd(
																(!(alTruthy(xaAirVHasAttrP(attrs, "noinline")))),
																func() any {
																	return alAnd(
																		func() any {
																			ca := xaAirVGetAttr(attrs, "cap")
																			return ((ca == nil) || alEqual(alStr(alTail(ca)), "ffi"))
																		}(),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xaAirVHasAttrP(attrs, "caps")))),
																				func() any {
																					return alAnd(
																						(!(alTruthy(xaAirVHasAttrP(attrs, "safepoint")))),
																						func() any {
																							return alAnd(
																								(!(alTruthy(xaAirVHasAttrP(attrs, "unique")))),
																								func() any {
																									return alAnd(
																										(!(alTruthy(xaAirVHasFactP(facts, "unique")))),
																										func() any {
																											return alAnd(
																												(!(alTruthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)))),
																												func() any {
																													return xaAirOptHInlineDataOkP(args, dataKinds)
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

// Zero-alloc pure non-reentrant string/bytes/len runtime leaves safe to clone inside `-O2` multi-value (`mv-rt`) callees.
// local
func xaAirOptHInlineO2RtP(rtName any, dataKinds any) any {
	return ((!(alGet(dataKinds, alSym("rt-ok")) == nil)) &&
		(!(alGet(dataKinds, alSym("mv-rt")) == nil)) &&
		(alEqual(rtName, "rt_b_len") ||
			alEqual(rtName, "rt_b_string_length") ||
			alEqual(rtName, "rt_b_vec_len") ||
			alEqual(rtName, "rt_b_i64_vec_len") ||
			alEqual(rtName, "rt_b_i32_vec_len") ||
			alEqual(rtName, "rt_b_u8_vec_len") ||
			alEqual(rtName, "rt_b_f64_vec_len") ||
			alEqual(rtName, "rt_b_f32_vec_len") ||
			alEqual(rtName, "rt_b_bytes_find_byte") ||
			alEqual(rtName, "rt_b_bytes_find_byte_in") ||
			alEqual(rtName, "rt_b_bytes_skip_ws") ||
			alEqual(rtName, "rt_b_bytes_find_json_special") ||
			alEqual(rtName, "rt_b_bytes_byte") ||
			alEqual(rtName, "rt_b_bytes_scan_atom") ||
			alEqual(rtName, "rt_b_char_code_at") ||
			alEqual(rtName, "rt_b_string_eq_at") ||
			alEqual(rtName, "rt_b_string_find")))
}

// True when a `call.rt` is to a whitelisted leaf runtime safe to clone in an inline (no `unique`/`ret-guard`/
// `handler`/`caps`/`noinline` attrs, only absent or `(cap ffi)`, no `unique` facts or dsts, immutable data args).
func xaAirOptHInlineCallRtOkP(ins any, valtbl any, dataKinds any, args any, attrs any, facts any, dsts any) any {
	return alAnd(
		pairp(args),
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
				func() any {
					return alAnd(
						func() any {
							rtn := alStr(xaAirVOpArg1(alHead(args)))
							return alOr(
								xaAirOptSroaInlRtP(rtn, dataKinds),
								func() any {
									return xaAirOptHInlineO2RtP(rtn, dataKinds)
								},
							)
						}(),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(attrs, "ret-guard")))),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasAttrP(attrs, "handler")))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(attrs, "noinline")))),
												func() any {
													return alAnd(
														func() any {
															ca := xaAirVGetAttr(attrs, "cap")
															return ((ca == nil) || alEqual(alStr(alTail(ca)), "ffi"))
														}(),
														func() any {
															return alAnd(
																(!(alTruthy(xaAirVHasAttrP(attrs, "caps")))),
																func() any {
																	return alAnd(
																		(!(alTruthy(xaAirVHasAttrP(attrs, "safepoint")))),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xaAirVHasFactP(facts, "unique")))),
																				func() any {
																					return alAnd(
																						(!(alTruthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)))),
																						func() any {
																							return xaAirOptHInlineDataOkP(args, dataKinds)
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

// Checks whether an instruction is safe to clone during AIR-H inlining. In addition to `h.refine` (allowed
// only in multi-block DAG callees), `call.rt` to a whitelisted leaf runtime and the canonical
// `l.tc.load sandbox` / `l.i64.to.ptr` ops emitted inline by `xa-air-l-emit-ffi-scalar` are allowed so
// small `!ffi` helpers whose body is just `(ffi-* ...)` + `(call.rt rt_ffi_*)` can be inlined under the
// existing cap-subset, data-immutability, unique-ownership and attribute safety checks.
func xaAirOptHInlineInstOkP(ins any, valtbl any, dataKinds any, allowRefineP any, calleeName any) any {
	op := xaAirInstOp(ins)
	opstr := alStr(op)
	info := xaAirOpInfo(op)
	if (info == nil) {
		return nil
	} else {
		flags := xaAirVOpFlags(info)
		attrs := xaAirInstAttrs(ins)
		facts := xaAirInstFacts(ins)
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		if alEqual(opstr, "call.rt") {
			return xaAirOptHInlineCallRtOkP(ins, valtbl, dataKinds, args, attrs, facts, dsts)
		} else if (alEqual(opstr, "call") || alEqual(opstr, "call.u")) {
			return xaAirOptHInlineDirCallOkP(opstr, calleeName, valtbl, dataKinds, args, attrs, facts, dsts)
		} else if alTruthy(xaAirVAnyCallOpP(opstr)) {
			return nil
		} else if alEqual(opstr, "h.refine") {
			a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
			ty0 := func() any { if ((!(a0 == nil)) && alEq(xaAirVOpTag(a0), alSym("var"))) { return xaAirVOpType(a0, valtbl) }; return nil }()
			return alAnd(
				allowRefineP,
				func() any {
					return ((!(ty0 == nil)) &&
						alEqual(alStr(ty0), "val") &&
						(!(alTruthy(xaAirVHasFactP(facts, "unique")))) &&
						(!(alTruthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)))))
				},
			)
		} else if (alEqual(opstr, "h.catch.enter") ||
			alEqual(opstr, "h.catch.exit") ||
			alEqual(opstr, "h.arena.enter") ||
			alEqual(opstr, "h.arena.exit") ||
			alEqual(opstr, "h.clo.new") ||
			alEqual(opstr, "h.case") ||
			alEqual(opstr, "l.alloca") ||
			alEqual(opstr, "l.clo.self") ||
			alEqual(opstr, "l.sys") ||
			alEqual(opstr, "l.tc.store")) {
			return nil
		} else if alEqual(opstr, "l.tc.load") {
			return (pairp(args) &&
				pairp(alTail(args)) &&
				(alTail(alTail(args)) == nil) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) &&
				alEqual(xaAirVOpArg1(alHead(args)), "i64") &&
				alEq(xaAirVOpTag(alHead(alTail(args))), alSym("imm-sym")) &&
				alEqual(xaAirVOpArg1(alHead(alTail(args))), "sandbox") &&
				(!(alTruthy(xaAirVHasFactP(facts, "unique")))) &&
				(!(alTruthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)))))
		} else if alEqual(opstr, "l.i64.to.ptr") {
			ca := xaAirVGetAttr(attrs, "cap")
			return ((!(ca == nil)) &&
				alEqual(alStr(alTail(ca)), "ffi") &&
				(!(alTruthy(xaAirVHasFactP(facts, "unique")))) &&
				(!(alTruthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)))))
		} else if (!((flags & 1510) == 0)) {
			return nil
		} else if alTruthy(xaAirVIsConsumingP(ins)) {
			return nil
		} else if alTruthy(xaAirVHasFactP(facts, "unique")) {
			return nil
		} else if alTruthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)) {
			return nil
		} else if (!(alTruthy(xaAirOptHInlineDataOkP(args, dataKinds)))) {
			return nil
		} else {
			return true
		}
	}
}

// Verifies that every instruction in a candidate callee block passes AIR-H inline safety checks.
func xaAirOptHInlineInstsOkP(insts any, i any, n any, valtbl any, dataKinds any, allowRefineP any, calleeName any) any {
	if (i >= n) {
		return true
	} else if (!(alTruthy(xaAirOptHInlineInstOkP(alVecRef(insts, i), valtbl, dataKinds, allowRefineP, calleeName)))) {
		return nil
	} else {
		return xaAirOptHInlineInstsOkP(insts, alWrap((i + 1)), n, valtbl, dataKinds, allowRefineP, calleeName)
	}
}

// Validates a candidate callee terminator: arity-matching ret, or jump/br/switch (and `trap` for a callee marked
// `trap-ok` by `xa-air-opt-sroa-inl-kinds`) when multi-block inlining is enabled. Also accepts a direct `tailcall` /
// `tailcall.u` to a non-self `imm-sym` target in multi-block (allow-ctrl-p) mode: `xa-air-opt-h-inline-clone-term-tc`
// rewrites it into a `(call g ...)` plus a `(jump post-bname ...)` so fast-path / cold-slow-path helpers inline.
func xaAirOptHInlineTermOkP(term any, nrets any, dataKinds any, allowCtrlP any, calleeName any) any {
	if (term == nil) {
		return nil
	} else {
		opstr := alStr(xaAirTermOp(term))
		targs := xaAirTermArgs(term)
		tattrs := xaAirTermAttrs(term)
		return alAnd(
			xaAirOptHInlineDataOkP(targs, dataKinds),
			func() any {
				return func() any {
					if alEqual(opstr, "ret") {
						return (xaListLen(targs) == nrets)
					} else if (alTruthy(allowCtrlP) &&
						(alEqual(opstr, "jump") ||
							alEqual(opstr, "br") ||
							alEqual(opstr, "switch") ||
							(alEqual(opstr, "trap") && alTruthy(alGet(dataKinds, alSym("trap-ok")))))) {
						return true
					} else if (alTruthy(allowCtrlP) && (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u"))) {
						return alAnd(
							pairp(targs),
							func() any {
								return alAnd(
									alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")),
									func() any {
										return alAnd(
											(!(alEqual(alStr(xaAirVOpArg1(alHead(targs))), calleeName))),
											func() any {
												return alAnd(
													(!(alTruthy(xaAirVHasAttrP(tattrs, "ret-guard")))),
													func() any {
														return alAnd(
															(!(alTruthy(xaAirVHasAttrP(tattrs, "handler")))),
															func() any {
																return alAnd(
																	(!(alTruthy(xaAirVHasAttrP(tattrs, "noinline")))),
																	func() any {
																		return alAnd(
																			func() any {
																				ca := xaAirVGetAttr(tattrs, "cap")
																				return ((ca == nil) || alEqual(alStr(alTail(ca)), "ffi"))
																			}(),
																			func() any {
																				return ((!(alTruthy(xaAirVHasAttrP(tattrs, "caps")))) &&
																					(!(alTruthy(xaAirVHasAttrP(tattrs, "safepoint")))) &&
																					(!(alTruthy(xaAirVHasAttrP(tattrs, "unique")))))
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
					} else {
						return nil
					}
				}()
			},
		)
	}
}

// Verifies that every 'blk-ref and 'sw-arm target in a candidate terminator resolves in the callee's blkidx.
func xaAirOptHInlineTermRefsValidP(ops any, blkidx any) any {
	if (ops == nil) {
		return true
	} else {
		op := alHead(ops)
		tag := xaAirVOpTag(op)
		if alEq(tag, alSym("blk-ref")) {
			if (alGet(blkidx, xaAirVOpArg1(op)) == nil) {
				return nil
			} else {
				return xaAirOptHInlineTermRefsValidP(alTail(ops), blkidx)
			}
		} else if alEq(tag, alSym("sw-arm")) {
			bref := xaAirVOpArg2(op)
			if ((!(alEq(xaAirVOpTag(bref), alSym("blk-ref")))) || (alGet(blkidx, xaAirVOpArg1(bref)) == nil)) {
				return nil
			} else {
				return xaAirOptHInlineTermRefsValidP(alTail(ops), blkidx)
			}
		} else {
			return xaAirOptHInlineTermRefsValidP(alTail(ops), blkidx)
		}
	}
}

// Checks whether block 0 has any incoming CFG edge, which disqualifies entry-block splicing during multi-block inlining.
func xaAirOptHInlineEntryHasPredP(blocks any, b any, nb any, blkidx any) any {
	if (b >= nb) {
		return nil
	} else {
		succs := xaAirOptBlkSuccs(alVecRef(blocks, b), blkidx)
		if alTruthy(xaAirOptListHasEqP(succs, 0)) {
			return true
		} else {
			return xaAirOptHInlineEntryHasPredP(blocks, alWrap((b + 1)), nb, blkidx)
		}
	}
}

// Iterative three-color DFS (gray=1, black=2) detecting back-edges from one starting block in a callee CFG.
func xaAirOptHInlineDfsAcyclic(stk any, color any, blocks any, blkidx any) any {
	if (stk == nil) {
		return alCons(true, color)
	} else {
		top := alHead(stk)
		b := alHead(top)
		rem := alTail(top)
		if (rem == nil) {
			return xaAirOptHInlineDfsAcyclic(alTail(stk), alPut(color, b, 2), blocks, blkidx)
		} else {
			s := alHead(rem)
			nstk := alCons(alCons(b, alTail(rem)), alTail(stk))
			sc := alGet(color, s)
			if ((!(sc == nil)) && (sc == 1)) {
				return alCons(nil, color)
			} else if ((!(sc == nil)) && (sc == 2)) {
				return xaAirOptHInlineDfsAcyclic(nstk, color, blocks, blkidx)
			} else {
				ss := xaAirOptBlkSuccs(alVecRef(blocks, s), blkidx)
				return xaAirOptHInlineDfsAcyclic(alCons(alCons(s, ss), nstk), alPut(color, s, 1), blocks, blkidx)
			}
		}
	}
}

// Runs three-color cycle detection across all blocks of a callee to prove its CFG is a DAG.
func xaAirOptHInlineAcyclicAllP(b any, nb any, color any, blocks any, blkidx any) any {
	if (b >= nb) {
		return true
	} else if (!(alGet(color, b) == nil)) {
		return xaAirOptHInlineAcyclicAllP(alWrap((b + 1)), nb, color, blocks, blkidx)
	} else {
		ss := xaAirOptBlkSuccs(alVecRef(blocks, b), blkidx)
		dr := xaAirOptHInlineDfsAcyclic([]any{alCons(b, ss)}, alPut(color, b, 1), blocks, blkidx)
		if (alHead(dr) == nil) {
			return nil
		} else {
			return xaAirOptHInlineAcyclicAllP(alWrap((b + 1)), nb, alTail(dr), blocks, blkidx)
		}
	}
}

// Proves a multi-block callee is acyclic and has an entry block with no predecessors before splicing.
func xaAirOptHInlineAcyclicP(blocks any, blkidx any) any {
	nb := alLen(blocks)
	return alAnd(
		(!(alTruthy(xaAirOptHInlineEntryHasPredP(blocks, 0, nb, blkidx)))),
		func() any {
			return xaAirOptHInlineAcyclicAllP(0, nb, map[any]any{}, blocks, blkidx)
		},
	)
}

// Validates the instruction budget (`max-insts` whole-callee cap), presence of at least one return, and clone
// safety of a DAG candidate. Multiple `ret` blocks are allowed: `xa-air-opt-h-inline-clone-term` converts each
// into a jump passing all return values to the caller's split continuation block.
func xaAirOptHInlineMultiBlksOkP(blocks any, b any, nb any, nrets any, valtbl any, blkidx any, dataKinds any, totInsts any, retCount any, maxInsts any, calleeName any) any {
	if (b >= nb) {
		return (retCount >= 1)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		ntot := alWrap((totInsts + ni))
		term := xaAirBlkTerm(blk)
		nret := func() any { if alEqual(alStr(xaAirTermOp(term)), "ret") { return alWrap((retCount + 1)) }; return retCount }()
		if ((alWrap((ntot + nb)) <= maxInsts) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
			alTruthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), valtbl)) &&
			alTruthy(xaAirOptHInlineInstsOkP(insts, 0, ni, valtbl, dataKinds, true, calleeName)) &&
			alTruthy(xaAirOptHInlineTermOkP(term, nrets, dataKinds, true, calleeName)) &&
			alTruthy(xaAirOptHInlineTermRefsValidP(xaAirTermArgs(term), blkidx))) {
			return xaAirOptHInlineMultiBlksOkP(
				blocks,
				alWrap((b + 1)),
				nb,
				nrets,
				valtbl,
				blkidx,
				dataKinds,
				ntot,
				nret,
				maxInsts,
				calleeName,
			)
		} else {
			return nil
		}
	}
}

// True when `insts[i..n)` has no heavy generic BigInt/box op (`h.div`, `h.mod`, `h.f64.box`).
// local
func xaAirOptHMvNoHeavyInstsP(insts any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		if (alEqual(op, "h.div") || alEqual(op, "h.mod") || alEqual(op, "h.f64.box")) {
			return nil
		} else {
			return xaAirOptHMvNoHeavyInstsP(insts, alWrap((i + 1)), n)
		}
	}
}

// True when `blocks[b..nb)` has no heavy generic BigInt/box op (admits >12-block pure multi-value DAGs).
// local
func xaAirOptHMvNoHeavyP(blocks any, b int64, nb int64) bool {
	if (b >= nb) {
		return true
	} else {
		is := xaAirBlkInsts(alVecRef(blocks, b))
		return (alTruthy(xaAirOptHMvNoHeavyInstsP(is, 0, alLen(is))) &&
			alTruthy(xaAirOptHMvNoHeavyP(blocks, alWrap((b + 1)), nb)))
	}
}

// Classifies a small leaf or bounded acyclic decision tree for inlining under the caller's growth budget. Pure
// (`caps == 0`) fast multi-value (`2..4` returns) DAGs get `<= 96` insts / `<= 28` blocks (other pure MV: `64` / `12`;
// impure MV: `160` / `28`), keeping `--opt-size`, `--wasm-compact`, and code size tightly bounded.
func xaAirOptHInlineCalleeOkP(fn any, dataKinds any) any {
	if alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn)) {
		return nil
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		valtbl := xaAirFnValtbl(fn)
		nrets := xaListLen(xaAirFnRets(fn))
		pureP := alEqual(xaAirFnCaps(fn), 0)
		compactP := xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact")
		sizeP := alOr(compactP, func() any { return xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size") })
		mvFast := alAnd(
			pureP,
			func() any {
				return alAnd((nrets > 1), func() any { return xaAirOptHMvNoHeavyP(blocks, 0, nb) })
			},
		)
		maxInsts := func() any {
			if alTruthy(compactP) {
				return 10
			} else if alTruthy(sizeP) {
				return 12
			} else if alTruthy(pureP) {
				if (nrets > 1) {
					if alTruthy(mvFast) {
						return 96
					} else {
						return 64
					}
				} else {
					return 720
				}
			} else if (nrets > 1) {
				return 160
			} else {
				return 180
			}
		}()
		dkFn := func() any {
			d0 := xaAirOptSroaInlKinds(fn, dataKinds)
			if (nrets > 1) {
				return alPut(d0, alSym("mv-rt"), true)
			} else {
				return d0
			}
		}()
		if (nb == 1) {
			blk0 := alVecRef(blocks, 0)
			insts := xaAirBlkInsts(blk0)
			term := xaAirBlkTerm(blk0)
			return alAnd(
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk0), "handler")))),
				func() any {
					return alAnd(
						(alLen(insts) <= func() any {
							if alTruthy(compactP) {
								return 10
							} else if alTruthy(sizeP) {
								return 12
							} else if alTruthy(pureP) {
								return 120
							} else {
								return 40
							}
						}()),
						func() any {
							return alAnd(
								xaAirOptHInlineTermOkP(term, nrets, dkFn, nil, xaAirFnName(fn)),
								func() any {
									return alAnd(
										(xaListLen(xaAirBlkParams(blk0)) == xaListLen(xaAirFnParams(fn))),
										func() any {
											return alAnd(
												xaAirOptHInlineParamsOkP(xaAirFnParams(fn), valtbl),
												func() any {
													return xaAirOptHInlineInstsOkP(insts, 0, alLen(insts), valtbl, dkFn, nil, xaAirFnName(fn))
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
		} else if ((!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")))) &&
			(nb >= 2) &&
			(nrets <= 4) &&
			alTruthy(func() any {
				if alTruthy(compactP) {
					return (nb <= 3)
				} else if alTruthy(pureP) {
					return (nb <= func() any { if (nrets > 1) { return func() any { if alTruthy(mvFast) { return 28 }; return 12 }() }; return 360 }())
				} else {
					return (nb <= func() any { if (nrets > 1) { return 28 }; return 36 }())
				}
			}())) {
			blk0 := alVecRef(blocks, 0)
			blkidx := xaAirFnBlkidx(fn)
			return alAnd(
				(xaListLen(xaAirBlkParams(blk0)) == xaListLen(xaAirFnParams(fn))),
				func() any {
					return alAnd(
						xaAirOptHInlineMultiBlksOkP(
							blocks,
							0,
							nb,
							nrets,
							valtbl,
							blkidx,
							dkFn,
							0,
							0,
							maxInsts,
							xaAirFnName(fn),
						),
						func() any {
							return xaAirOptHInlineAcyclicP(blocks, blkidx)
						},
					)
				},
			)
		} else {
			return nil
		}
	}
}

// Indexes each module function name to its declared AIR return-type list.
// local
func xaAirOptHInlineBuildRetsMap(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		return xaAirOptHInlineBuildRetsMap(alTail(fns), alPut(acc, xaAirFnName(fn), xaAirFnRets(fn)))
	}
}

// True when every `tailcall` / `tailcall.u` terminator in `blocks` targets a known function whose return
// signature exactly matches `fn-rets` (required because rewriting `tailcall g` to non-tail `(call g ...)`
// enforces exact call return-arity match, unlike shorter-returning `val` tailcalls).
// local
func xaAirOptHInlineTcRetsMatchP(blocks any, b any, nb any, fnRets any, retsMap any) any {
	if (b >= nb) {
		return true
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		if (term == nil) {
			return nil
		} else {
			opstr := alStr(xaAirTermOp(term))
			targs := xaAirTermArgs(term)
			if (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u")) {
				tgt := func() any { if (pairp(targs) && alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(targs))) }; return nil }()
				if ((!(tgt == nil)) && alHas(retsMap, tgt) && alEqual(alGet(retsMap, tgt), fnRets)) {
					return xaAirOptHInlineTcRetsMatchP(blocks, alWrap((b + 1)), nb, fnRets, retsMap)
				} else {
					return nil
				}
			} else {
				return xaAirOptHInlineTcRetsMatchP(blocks, alWrap((b + 1)), nb, fnRets, retsMap)
			}
		}
	}
}

// Accumulates inline-eligible module callees whose tailcalls match their own return signature.
func xaAirOptHInlineBuildCandsLoop(fns any, dataKinds any, retsMap any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		ok := alAnd(
			xaAirOptHInlineCalleeOkP(fn, dataKinds),
			func() any {
				return xaAirOptHInlineTcRetsMatchP(blks, 0, alLen(blks), xaAirFnRets(fn), retsMap)
			},
		)
		nacc := func() any { if alTruthy(ok) { return alPut(acc, xaAirFnName(fn), fn) }; return acc }()
		return xaAirOptHInlineBuildCandsLoop(alTail(fns), dataKinds, retsMap, nacc)
	}
}

// Collects all module functions passing xa-air-opt-h-inline-callee-ok-p and tailcall return parity into a callee map.
func xaAirOptHInlineBuildCands(fns any, dataKinds any, acc any) any {
	return xaAirOptHInlineBuildCandsLoop(
		fns,
		dataKinds,
		xaAirOptHInlineBuildRetsMap(fns, map[any]any{}),
		acc,
	)
}

// Verifies that call-site argument count and SSA types exactly match the callee's entry parameters.
func xaAirOptHInlineArgsMatchP(cargs any, cparams any, valtbl any) any {
	if ((cargs == nil) && (cparams == nil)) {
		return true
	} else if ((cargs == nil) || (cparams == nil)) {
		return nil
	} else {
		aty := xaAirVOpType(alHead(cargs), valtbl)
		pty := xaAirVParamType(alHead(cparams))
		if ((!(aty == nil)) && alTruthy(xaAirTypeEqP(aty, pty))) {
			return xaAirOptHInlineArgsMatchP(alTail(cargs), alTail(cparams), valtbl)
		} else {
			return nil
		}
	}
}

// Verifies that call-site destination count and SSA types exactly match the callee's return signature.
func xaAirOptHInlineDstsMatchP(dsts any, frets any) any {
	if ((dsts == nil) && (frets == nil)) {
		return true
	} else if ((dsts == nil) || (frets == nil)) {
		return nil
	} else {
		if alTruthy(xaAirTypeEqP(xaAirVDstType(alHead(dsts)), alHead(frets))) {
			return xaAirOptHInlineDstsMatchP(alTail(dsts), alTail(frets))
		} else {
			return nil
		}
	}
}

// Substitutes a cloned callee 'var operand through the inliner's fresh-name/argument map.
func xaAirOptHInlineSubstOp(opnd any, subst any) any {
	if (pairp(opnd) && alEq(alHead(opnd), alSym("var"))) {
		rep := alGet(subst, nth(1, opnd))
		if (rep == nil) {
			return opnd
		} else {
			return rep
		}
	} else {
		return opnd
	}
}

// Applies the inliner's variable-renaming map across a list of cloned callee operands.
func xaAirOptHInlineSubstOps(ops any, subst any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirOptHInlineSubstOps(
			alTail(ops),
			subst,
			alCons(xaAirOptHInlineSubstOp(alHead(ops), subst), acc),
		)
	}
}

// Rewrites variable names inside ("len-of" v) facts on cloned instructions, dropping the fact if replaced by a non-var.
func xaAirOptHInlineRenameFact(f any, subst any) any {
	if (pairp(f) && alEqual(alHead(f), "len-of") && pairp(alTail(f))) {
		rep := xaAirOptHInlineSubstOp([]any{alSym("var"), nth(1, f)}, subst)
		if alEq(xaAirVOpTag(rep), alSym("var")) {
			return []any{"len-of", xaAirVOpArg1(rep)}
		} else {
			return nil
		}
	} else {
		return f
	}
}

// Renames all variable-bearing facts on a cloned callee instruction.
func xaAirOptHInlineRenameFacts(facts any, subst any, acc any) any {
	if (facts == nil) {
		return reverse(acc)
	} else {
		nf := xaAirOptHInlineRenameFact(alHead(facts), subst)
		return xaAirOptHInlineRenameFacts(
			alTail(facts),
			subst,
			func() any { if (nf == nil) { return acc }; return alCons(nf, acc) }(),
		)
	}
}

// Binds callee parameters to call-site args, materializing h.const temps for non-var val args to keep 'var invariants.
func xaAirOptHInlineBindParams(cparams any, cargs any, src any, usedNames any, curVt any, cnt any, inlSubst any, acc any, emitted any) any {
	if (cparams == nil) {
		return []any{usedNames, curVt, cnt, inlSubst, acc, emitted}
	} else {
		p := alHead(cparams)
		pname := xaAirVParamName(p)
		pty := xaAirVParamType(p)
		carg := alHead(cargs)
		if alEq(xaAirVOpTag(carg), alSym("var")) {
			return xaAirOptHInlineBindParams(
				alTail(cparams),
				alTail(cargs),
				src,
				usedNames,
				curVt,
				cnt,
				alPut(inlSubst, pname, carg),
				acc,
				emitted,
			)
		} else if alEqual(alStr(pty), "val") {
			fr := xaAirOptFreshVar(alCat(pname, "_i"), cnt, usedNames)
			tname := alHead(fr)
			pf := xaAirOptHDefProvenFact("h.const", []any{carg})
			nfacts := func() any { if (pf == nil) { return nil }; return []any{pf} }()
			cins := xaAirMkInst([]any{[]any{tname, "val"}}, "h.const", []any{carg}, nfacts, src, nil)
			return xaAirOptHInlineBindParams(
				alTail(cparams),
				alTail(cargs),
				src,
				alPut(usedNames, tname, true),
				alPut(curVt, tname, []any{-1, "val", nfacts, -1, -1, "h.const"}),
				alTail(fr),
				alPut(inlSubst, pname, []any{alSym("var"), tname}),
				alCons(cins, acc),
				alWrap((emitted + 1)),
			)
		} else {
			return xaAirOptHInlineBindParams(
				alTail(cparams),
				alTail(cargs),
				src,
				usedNames,
				curVt,
				cnt,
				alPut(inlSubst, pname, carg),
				acc,
				emitted,
			)
		}
	}
}

// Allocates caller-unique SSA names for a cloned instruction's destinations and records them in inl-subst and valtbl.
func xaAirOptHInlineRenameDsts(cdsts any, instFacts any, op any, usedNames any, curVt any, cnt any, inlSubst any, acc any) any {
	if (cdsts == nil) {
		return []any{reverse(acc), usedNames, curVt, cnt, inlSubst}
	} else {
		d := alHead(cdsts)
		dname := xaAirVDstName(d)
		dty := xaAirVDstType(d)
		fr := xaAirOptFreshVar(alCat(dname, "_i"), cnt, usedNames)
		ndname := alHead(fr)
		ncnt := alTail(fr)
		nused := alPut(usedNames, ndname, true)
		ncurVt := alPut(curVt, ndname, []any{-1, dty, instFacts, -1, -1, op})
		nsubst := alPut(inlSubst, dname, []any{alSym("var"), ndname})
		return xaAirOptHInlineRenameDsts(
			alTail(cdsts),
			instFacts,
			op,
			nused,
			ncurVt,
			ncnt,
			nsubst,
			alCons([]any{ndname, dty}, acc),
		)
	}
}

// Clones a callee block's instructions into the caller with fresh destinations, substituted args, renamed facts, and source spans.
func xaAirOptHInlineCloneInsts(cinsts any, i any, n any, callSrc any, usedNames any, curVt any, cnt any, inlSubst any, acc any) any {
	if (i >= n) {
		return []any{usedNames, curVt, cnt, inlSubst, acc}
	} else {
		cins := alVecRef(cinsts, i)
		op := xaAirInstOp(cins)
		cfacts := xaAirInstFacts(cins)
		nargs := xaAirOptHInlineSubstOps(xaAirInstArgs(cins), inlSubst, nil)
		dr := xaAirOptHInlineRenameDsts(xaAirInstDsts(cins), cfacts, op, usedNames, curVt, cnt, inlSubst, nil)
		ndsts := nth(0, dr)
		u1 := nth(1, dr)
		vt1 := nth(2, dr)
		cnt1 := nth(3, dr)
		sub1 := nth(4, dr)
		nfacts := xaAirOptHInlineRenameFacts(cfacts, sub1, nil)
		csrc := xaDwsInlMerge(xaAirInstSrc(cins), callSrc)
		nins := xaAirMkInst(ndsts, op, nargs, nfacts, csrc, xaAirInstAttrs(cins))
		return xaAirOptHInlineCloneInsts(
			cinsts,
			alWrap((i + 1)),
			n,
			callSrc,
			u1,
			vt1,
			cnt1,
			sub1,
			alCons(nins, acc),
		)
	}
}

// Wires single-block callee return values to call destinations via ret-subst (for vars) or materialized const ops (for immediates).
func xaAirOptHInlineBindRets(dsts any, srets any, src any, retSubst any, acc any, emitted any) any {
	if (dsts == nil) {
		return []any{retSubst, acc, emitted}
	} else {
		d := alHead(dsts)
		dname := xaAirVDstName(d)
		dty := xaAirVDstType(d)
		r := alHead(srets)
		if alEq(xaAirVOpTag(r), alSym("var")) {
			return xaAirOptHInlineBindRets(
				alTail(dsts),
				alTail(srets),
				src,
				alPut(retSubst, dname, r),
				acc,
				emitted,
			)
		} else if alEqual(alStr(dty), "val") {
			pf := xaAirOptHDefProvenFact("h.const", []any{r})
			nfacts := func() any { if (pf == nil) { return nil }; return []any{pf} }()
			cins := xaAirMkInst([]any{d}, "h.const", []any{r}, nfacts, src, nil)
			return xaAirOptHInlineBindRets(
				alTail(dsts),
				alTail(srets),
				src,
				retSubst,
				alCons(cins, acc),
				alWrap((emitted + 1)),
			)
		} else if (alEqual(alStr(dty), "i64") && alEq(xaAirVOpTag(r), alSym("imm-i"))) {
			cins := xaAirMkInst([]any{d}, "l.add", []any{r, []any{alSym("imm-i"), 0}}, nil, src, nil)
			return xaAirOptHInlineBindRets(
				alTail(dsts),
				alTail(srets),
				src,
				retSubst,
				alCons(cins, acc),
				alWrap((emitted + 1)),
			)
		} else {
			return xaAirOptHInlineBindRets(
				alTail(dsts),
				alTail(srets),
				src,
				alPut(retSubst, dname, r),
				acc,
				emitted,
			)
		}
	}
}

// Sums instruction counts across a callee's blocks to enforce the per-caller 200-inst inlining budget.
func xaAirOptHInlineCountInstsBlks(blocks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		return xaAirOptHInlineCountInstsBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			alWrap((acc + alLen(xaAirBlkInsts(alVecRef(blocks, b))))),
		)
	}
}

// Seeds the caller's used-block-name set so cloned callee blocks and split continuations never collide.
func xaAirOptHInlineSeedBnames(blocks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		return xaAirOptHInlineSeedBnames(
			blocks,
			alWrap((b + 1)),
			nb,
			alPut(acc, xaAirBlkName(alVecRef(blocks, b)), true),
		)
	}
}

// Allocates fresh caller-unique block names for every block of a multi-block callee.
func xaAirOptHInlineAllocBnames(blocks any, b any, nb any, usedBnames any, bCnt any, bnameMap any) any {
	if (b >= nb) {
		return []any{usedBnames, bCnt, bnameMap}
	} else {
		oldBn := xaAirBlkName(alVecRef(blocks, b))
		fr := xaAirOptFreshVar(alCat(oldBn, "_ib"), bCnt, usedBnames)
		newBn := alHead(fr)
		ncnt := alTail(fr)
		return xaAirOptHInlineAllocBnames(
			blocks,
			alWrap((b + 1)),
			nb,
			alPut(usedBnames, newBn, true),
			ncnt,
			alPut(bnameMap, oldBn, newBn),
		)
	}
}

// Allocates fresh SSA names for a cloned non-entry callee block's parameters and updates inl-subst and valtbl.
func xaAirOptHInlineRenameBparams(bparams any, usedNames any, curVt any, cnt any, inlSubst any, acc any) any {
	if (bparams == nil) {
		return []any{reverse(acc), usedNames, curVt, cnt, inlSubst}
	} else {
		p := alHead(bparams)
		pname := xaAirVParamName(p)
		pty := xaAirVParamType(p)
		pfacts := xaAirVParamFacts(p)
		fr := xaAirOptFreshVar(alCat(pname, "_i"), cnt, usedNames)
		npname := alHead(fr)
		ncnt := alTail(fr)
		nused := alPut(usedNames, npname, true)
		ncurVt := alPut(curVt, npname, []any{-1, pty, pfacts, -1, -1, "param"})
		nsubst := alPut(inlSubst, pname, []any{alSym("var"), npname})
		return xaAirOptHInlineRenameBparams(
			alTail(bparams),
			nused,
			ncurVt,
			ncnt,
			nsubst,
			alCons([]any{npname, pty, pfacts}, acc),
		)
	}
}

// Remaps a cloned 'blk-ref target label through bname-map and substitutes its block-argument operands.
func xaAirOptHInlineRewriteBlkRef(opnd any, inlSubst any, bnameMap any) any {
	oldBn := nth(1, opnd)
	newBn := alGet(bnameMap, oldBn)
	return []any{
		alSym("blk-ref"),
		func() any { if (newBn == nil) { return oldBn }; return newBn }(),
		xaAirOptHInlineSubstOps(nth(2, opnd), inlSubst, nil),
	}
}

// Rewrites a single terminator operand ('var, 'blk-ref, or 'sw-arm) for a cloned callee block.
func xaAirOptHInlineRewriteTermOp(opnd any, inlSubst any, bnameMap any) any {
	if (!pairp(opnd)) {
		return opnd
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("var")) {
			return xaAirOptHInlineSubstOp(opnd, inlSubst)
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirOptHInlineRewriteBlkRef(opnd, inlSubst, bnameMap)
		} else if alEq(tag, alSym("sw-arm")) {
			tgt := nth(2, opnd)
			return []any{
				alSym("sw-arm"),
				nth(1, opnd),
				func() any { if (pairp(tgt) && alEq(alHead(tgt), alSym("blk-ref"))) { return xaAirOptHInlineRewriteBlkRef(tgt, inlSubst, bnameMap) }; return tgt }(),
			}
		} else {
			return opnd
		}
	}
}

// Rewrites all operands of a cloned callee block's non-return terminator.
func xaAirOptHInlineRewriteTermOps(ops any, inlSubst any, bnameMap any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirOptHInlineRewriteTermOps(
			alTail(ops),
			inlSubst,
			bnameMap,
			alCons(xaAirOptHInlineRewriteTermOp(alHead(ops), inlSubst, bnameMap), acc),
		)
	}
}

// Clones a multi-block callee terminator, lowering ret into a jump to the caller's split continuation block.
func xaAirOptHInlineCloneTerm(term any, postBname any, callSrc any, inlSubst any, bnameMap any) any {
	opstr := alStr(xaAirTermOp(term))
	targs := xaAirTermArgs(term)
	tsrc := xaDwsInlMerge(xaAirTermSrc(term), callSrc)
	if alEqual(opstr, "ret") {
		srets := xaAirOptHInlineSubstOps(targs, inlSubst, nil)
		return xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), postBname, srets}}, tsrc, nil)
	} else {
		return xaAirMkTerm(
			xaAirTermOp(term),
			xaAirOptHInlineRewriteTermOps(targs, inlSubst, bnameMap, nil),
			tsrc,
			xaAirTermAttrs(term),
		)
	}
}

// Allocates fresh caller-unique SSA dsts (names `_tc_r0`..`_tc_r{k-1}`) of types `frets` for a tailcall rewrite,
// registering each in `cur-vt`. Returns (list dsts var-ops used-names cur-vt cnt) with var-ops as the `(var name)`
// operand list the follow-on `jump` will carry as continuation-block arguments.
func xaAirOptHInlineTcFreshDsts(frets any, i any, n any, usedNames any, curVt any, cnt any, dstsAcc any, varsAcc any) any {
	if (i >= n) {
		return []any{reverse(dstsAcc), reverse(varsAcc), usedNames, curVt, cnt}
	} else {
		ty := alHead(frets)
		fr := xaAirOptFreshVar("_tc_r", cnt, usedNames)
		nm := alHead(fr)
		ncnt := alTail(fr)
		return xaAirOptHInlineTcFreshDsts(
			alTail(frets),
			alWrap((i + 1)),
			n,
			alPut(usedNames, nm, true),
			alPut(curVt, nm, []any{-1, ty, nil, -1, -1, "call"}),
			ncnt,
			alCons([]any{nm, ty}, dstsAcc),
			alCons([]any{alSym("var"), nm}, varsAcc),
		)
	}
}

// Tailcall-aware variant of `xa-air-opt-h-inline-clone-term` used by `xa-air-opt-h-inline-clone-blks-rpo-tc`.
// Lowers `ret` into a jump to the caller's split continuation block, and lowers a non-self direct `tailcall` /
// `tailcall.u` (as pre-validated by `xa-air-opt-h-inline-term-ok-p`) into a `(call g ...)` + `(jump post-bname ...)`
// pair so fast-path / cold-slow-path helpers inline end-to-end. Returns (list new-term extra-insts used cur-vt cnt);
// extra-insts is nil for non-tailcall terminators.
func xaAirOptHInlineCloneTermTc(term any, postBname any, callSrc any, inlSubst any, bnameMap any, frets any, mvExactP any, usedNames any, curVt any, cnt any) any {
	opstr := alStr(xaAirTermOp(term))
	targs := xaAirTermArgs(term)
	tsrc := xaDwsInlMerge(xaAirTermSrc(term), callSrc)
	if alEqual(opstr, "ret") {
		srets := xaAirOptHInlineSubstOps(targs, inlSubst, nil)
		return []any{
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), postBname, srets}}, tsrc, nil),
			nil,
			usedNames,
			curVt,
			cnt,
		}
	} else if (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u")) {
		nargs := xaAirOptHInlineSubstOps(targs, inlSubst, nil)
		tattrs0 := xaAirTermAttrs(term)
		nrets := xaListLen(frets)
		tattrs := func() any {
			if (alTruthy(mvExactP) &&
				(nrets >= 2) &&
				(xaAirVGetAttr(tattrs0, "mv-exact") == nil) &&
				(!(alTruthy(xaAirVHasAttrP(tattrs0, "ret-guard"))))) {
				return alCons([]any{"mv-exact", true}, tattrs0)
			} else {
				return tattrs0
			}
		}()
		fr := xaAirOptHInlineTcFreshDsts(frets, 0, nrets, usedNames, curVt, cnt, nil, nil)
		ndsts := nth(0, fr)
		nvars := nth(1, fr)
		u1 := nth(2, fr)
		vt1 := nth(3, fr)
		cnt1 := nth(4, fr)
		callOp := func() any { if alEqual(opstr, "tailcall.u") { return "call.u" }; return "call" }()
		callIns := xaAirMkInst(ndsts, callOp, nargs, nil, tsrc, tattrs)
		jumpTerm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), postBname, nvars}}, tsrc, nil)
		return []any{jumpTerm, []any{callIns}, u1, vt1, cnt1}
	} else {
		return []any{
			xaAirMkTerm(
				xaAirTermOp(term),
				xaAirOptHInlineRewriteTermOps(targs, inlSubst, bnameMap, nil),
				tsrc,
				xaAirTermAttrs(term),
			),
			nil,
			usedNames,
			curVt,
			cnt,
		}
	}
}

// Clones a multi-block callee's blocks in RPO order into extra-blks-m so value renamings dominate all cloned uses.
func xaAirOptHInlineCloneBlksRpo(crpo any, cblocks any, bnameMap any, postBname any, callSrc any, usedNames any, curVt any, cnt any, inlSubst any, nextBid any, extraBlksM any) any {
	if (crpo == nil) {
		return []any{usedNames, curVt, cnt, inlSubst, nextBid, extraBlksM}
	} else {
		cb := alHead(crpo)
		cblk := alVecRef(cblocks, cb)
		newBn := alGet(bnameMap, xaAirBlkName(cblk))
		pr := func() any { if (cb == 0) { return []any{nil, usedNames, curVt, cnt, inlSubst} }; return xaAirOptHInlineRenameBparams(xaAirBlkParams(cblk), usedNames, curVt, cnt, inlSubst, nil) }()
		nbparams := nth(0, pr)
		cinsts := xaAirBlkInsts(cblk)
		cl := xaAirOptHInlineCloneInsts(
			cinsts,
			0,
			alLen(cinsts),
			callSrc,
			nth(1, pr),
			nth(2, pr),
			nth(3, pr),
			nth(4, pr),
			nil,
		)
		ninsts := xaAirListToVec(reverse(nth(4, cl)))
		nterm := xaAirOptHInlineCloneTerm(xaAirBlkTerm(cblk), postBname, callSrc, nth(3, cl), bnameMap)
		__th_1 := cblk
		__th_2 := xaAirBlkAttrs(__th_1)
		__th_3 := xaAirMkBlk(nextBid, newBn, nbparams, ninsts, nterm, __th_2)
		__th_4 := alPut(extraBlksM, nextBid, __th_3)
		return xaAirOptHInlineCloneBlksRpo(
			alTail(crpo),
			cblocks,
			bnameMap,
			postBname,
			callSrc,
			nth(0, cl),
			nth(1, cl),
			nth(2, cl),
			nth(3, cl),
			alWrap((nextBid + 1)),
			__th_4,
		)
	}
}

// True when a candidate acyclic callee contains any `tailcall` / `tailcall.u` terminator that would, after
// cloning via `xa-air-opt-h-inline-clone-term-tc`, lower to `(call caller-name ...) + (jump post ...)` inside
// the caller: a non-tail self-recursion that the compiler can never prove bounded. Rejecting such inlinings
// preserves mutual tail recursion (e.g. the classic `even-p` <-> `odd-p` pair) under our fast-path cold-call
// inlining extension.
func xaAirOptHInlineBlkTcTargetsP(blk any, callerName any) any {
	term := xaAirBlkTerm(blk)
	if (term == nil) {
		return nil
	} else {
		opstr := alStr(xaAirTermOp(term))
		targs := xaAirTermArgs(term)
		return ((alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u")) &&
			pairp(targs) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym")) &&
			alEqual(alStr(xaAirVOpArg1(alHead(targs))), callerName))
	}
}

// Walks every block of a candidate callee rejecting it when any tailcall terminator targets caller-name.
func xaAirOptHInlineCalleeTcSafeP(blocks any, b any, nb any, callerName any) any {
	if (b >= nb) {
		return true
	} else if alTruthy(xaAirOptHInlineBlkTcTargetsP(alVecRef(blocks, b), callerName)) {
		return nil
	} else {
		return xaAirOptHInlineCalleeTcSafeP(blocks, alWrap((b + 1)), nb, callerName)
	}
}

// Tailcall-aware RPO clone used by the fast-path / cold-slow-path AIR-H inliner: identical to
// `xa-air-opt-h-inline-clone-blks-rpo` but threads `callee-frets` through `xa-air-opt-h-inline-clone-term-tc`
// so block-ending `tailcall` / `tailcall.u` terminators are lowered into `(call g ...)` + `(jump post-bname ...)`.
func xaAirOptHInlineCloneBlksRpoTc(crpo any, cblocks any, bnameMap any, postBname any, callSrc any, calleeFrets any, mvExactP any, usedNames any, curVt any, cnt any, inlSubst any, nextBid any, extraBlksM any) any {
	if (crpo == nil) {
		return []any{usedNames, curVt, cnt, inlSubst, nextBid, extraBlksM}
	} else {
		cb := alHead(crpo)
		cblk := alVecRef(cblocks, cb)
		newBn := alGet(bnameMap, xaAirBlkName(cblk))
		pr := func() any { if (cb == 0) { return []any{nil, usedNames, curVt, cnt, inlSubst} }; return xaAirOptHInlineRenameBparams(xaAirBlkParams(cblk), usedNames, curVt, cnt, inlSubst, nil) }()
		nbparams := nth(0, pr)
		cinsts := xaAirBlkInsts(cblk)
		cl := xaAirOptHInlineCloneInsts(
			cinsts,
			0,
			alLen(cinsts),
			callSrc,
			nth(1, pr),
			nth(2, pr),
			nth(3, pr),
			nth(4, pr),
			nil,
		)
		tr := xaAirOptHInlineCloneTermTc(
			xaAirBlkTerm(cblk),
			postBname,
			callSrc,
			nth(3, cl),
			bnameMap,
			calleeFrets,
			mvExactP,
			nth(0, cl),
			nth(1, cl),
			nth(2, cl),
		)
		nterm := nth(0, tr)
		tcExtra := nth(1, tr)
		u2 := nth(2, tr)
		vt2 := nth(3, tr)
		cnt2 := nth(4, tr)
		ninsts := xaAirListToVec(reverse(func() any { if (tcExtra == nil) { return nth(4, cl) }; return alCons(alHead(tcExtra), nth(4, cl)) }()))
		return xaAirOptHInlineCloneBlksRpoTc(
			alTail(crpo),
			cblocks,
			bnameMap,
			postBname,
			callSrc,
			calleeFrets,
			mvExactP,
			u2,
			vt2,
			cnt2,
			nth(3, cl),
			alWrap((nextBid + 1)),
			alPut(extraBlksM, nextBid, xaAirMkBlk(nextBid, newBn, nbparams, ninsts, nterm, xaAirBlkAttrs(cblk))),
		)
	}
}

// Operand is provably "fix"-tagged: fixnum-fitting `imm-i`, or SSA `var` whose valtbl facts carry "fix".
func xaAirOptHOpProvenFixP(opnd any, valtbl any) any {
	tag := xaAirVOpTag(opnd)
	if alEq(tag, alSym("imm-i")) {
		v := xaAirVOpArg1(opnd)
		return alAnd(
			numberp(v),
			func() any {
				return alAnd((!f64p(v)), func() any { return xaAirLFixnumFits(v) })
			},
		)
	} else if alEq(tag, alSym("var")) {
		return xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(opnd), valtbl), "fix")
	} else {
		return nil
	}
}

// Builds a list of n booleans, all `v` (v=t seeds GFP all-true, v=nil marks unprovable exits).
func xaAirOptHMkbs(n any, v any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaAirOptHMkbs(alWrap((n - 1)), v, alCons(v, acc))
	}
}

// Pairwise-AND of two equal-length boolean lists.
func xaAirOptHAndBools(xs any, ys any, acc any) any {
	if ((xs == nil) || (ys == nil)) {
		return reverse(acc)
	} else {
		return xaAirOptHAndBools(
			alTail(xs),
			alTail(ys),
			alCons(alAnd(alHead(xs), func() any { return alHead(ys) }), acc),
		)
	}
}

// Per-slot fix booleans for a `ret` operand list; args shorter than nrets fill with nil.
func xaAirOptHRetArgsFix(args any, valtbl any, i any, nrets any, acc any) any {
	if (i >= nrets) {
		return reverse(acc)
	} else {
		a := func() any { if (i < xaListLen(args)) { return nth(i, args) }; return nil }()
		return xaAirOptHRetArgsFix(
			args,
			valtbl,
			alWrap((i + 1)),
			nrets,
			alCons(alAnd((!(a == nil)), func() any { return xaAirOptHOpProvenFixP(a, valtbl) }), acc),
		)
	}
}

// Per-slot fix booleans for one exit (`ret` or direct `tailcall`/`tailcall.u`); nil if target unprovable.
func xaAirOptHRetSlotFix(term any, valtbl any, fnFixMap any, nrets any) any {
	op := alStr(xaAirTermOp(term))
	args := xaAirTermArgs(term)
	if alEqual(op, "ret") {
		return xaAirOptHRetArgsFix(args, valtbl, 0, nrets, nil)
	} else if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
		cn := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		entry := func() any { if (cn == nil) { return nil }; return alGet(fnFixMap, cn) }()
		if ((!(entry == nil)) && (xaListLen(entry) == nrets)) {
			return entry
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Visits every block of one function AND-ing per-slot fix contributions across all exits. Internal
// terminators (jump/br/switch/null) contribute nothing; unknown exits (tailcall.clo etc.) force all-false.
func xaAirOptHFnSlotFixVisitBlks(blocks any, b any, nb any, valtbl any, fnFixMap any, nrets any, acc any) any {
	if (b >= nb) {
		if (acc == nil) {
			return xaAirOptHMkbs(nrets, nil, nil)
		} else {
			return acc
		}
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		op := func() any { if (term == nil) { return nil }; return alStr(xaAirTermOp(term)) }()
		if ((op == nil) ||
			alEqual(op, "jump") ||
			alEqual(op, "br") ||
			alEqual(op, "switch") ||
			alEqual(op, "trap")) {
			return xaAirOptHFnSlotFixVisitBlks(blocks, alWrap((b + 1)), nb, valtbl, fnFixMap, nrets, acc)
		} else if (alEqual(op, "ret") || alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
			this := xaAirOptHRetSlotFix(term, valtbl, fnFixMap, nrets)
			this2 := func() any { if (this == nil) { return xaAirOptHMkbs(nrets, nil, nil) }; return this }()
			nacc := func() any { if (acc == nil) { return this2 }; return xaAirOptHAndBools(acc, this2, nil) }()
			return xaAirOptHFnSlotFixVisitBlks(blocks, alWrap((b + 1)), nb, valtbl, fnFixMap, nrets, nacc)
		} else {
			return xaAirOptHMkbs(nrets, nil, nil)
		}
	}
}

// Seeds GFP with all-true booleans for every local fn with at least one return.
// !unique: acc: !map, -> !map
func xaAirOptHFnSlotFixInit(funcs any, acc map[any]any) map[any]any {
	if (funcs == nil) {
		return acc
	} else {
		fn := alHead(funcs)
		nrets := xaListLen(xaAirFnRets(fn))
		return xaAirOptHFnSlotFixInit(
			alTail(funcs),
			func() any { if (nrets <= 0) { return acc }; return alPut(acc, xaAirFnName(fn), xaAirOptHMkbs(nrets, true, nil)) }(),
		)
	}
}

// One GFP sweep: recomputes every fn's per-slot fix bool list using `prev-map` for tailcall lookups.
// !unique: acc: !map
func xaAirOptHFnSlotFixIter(funcs any, acc map[any]any, chg any, prevMap any) any {
	if (funcs == nil) {
		return alCons(acc, chg)
	} else {
		fn := alHead(funcs)
		nrets := xaListLen(xaAirFnRets(fn))
		if (nrets <= 0) {
			return xaAirOptHFnSlotFixIter(alTail(funcs), acc, chg, prevMap)
		} else {
			bs := xaAirOptHFnSlotFixVisitBlks(
				xaAirFnBlocks(fn),
				0,
				alLen(xaAirFnBlocks(fn)),
				xaAirFnValtbl(fn),
				prevMap,
				nrets,
				nil,
			)
			name := xaAirFnName(fn)
			diff := (!(alEqual(alGet(prevMap, name), bs)))
			return xaAirOptHFnSlotFixIter(
				alTail(funcs),
				alPut(acc, name, bs),
				alOr(chg, func() any { return diff }),
				prevMap,
			)
		}
	}
}

// Bounded (<=8 sweeps) GFP of `fn-name -> (list bool_0 ...)`; AND across every returning exit so a slot's
// bool goes from t to nil as soon as any ret returns a non-proven-fix value or any tailcall targets a
// function whose matching slot is not proven fix.
func xaAirOptHFnSlotFixFp(funcs any, prev any, iter any, maxi any) any {
	if (iter >= maxi) {
		return map[any]any{}
	} else {
		r := xaAirOptHFnSlotFixIter(funcs, map[any]any{}, nil, prev)
		if (!alTruthy(alTail(r))) {
			return alHead(r)
		} else {
			return xaAirOptHFnSlotFixFp(funcs, alHead(r), alWrap((iter + 1)), maxi)
		}
	}
}

// Public builder: returns the converged fn-slot-fix-map keyed by local fn name.
func xaAirOptHFnSlotFixBuild(funcs any) any {
	return xaAirOptHFnSlotFixFp(funcs, xaAirOptHFnSlotFixInit(funcs, map[any]any{}), 0, 8)
}

// Translates per-slot fix booleans into a list of facts lists; only `val`-typed slots get `("fix")` when proven.
func xaAirOptHInlineMvSlotFacts(fixBs any, dsts any, acc any) any {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		return xaAirOptHInlineMvSlotFacts(
			func() any { if pairp(fixBs) { return alTail(fixBs) }; return nil }(),
			alTail(dsts),
			alCons(func() any { if (pairp(fixBs) && alTruthy(alHead(fixBs)) && alEqual(alStr(xaAirVDstType(alHead(dsts))), "val")) { return []any{"fix"} }; return nil }(), acc),
		)
	}
}

// Per-slot facts list for continuation params: scalar calls keep instr facts on the single dst;
// multi-value calls consult `fn-fix-m` so proven-fix return slots retain their refinement across inlining.
func xaAirOptHInlinePostSlotFacts(dsts any, calleeName any, fnFixM any, scalarFacts any) any {
	if (dsts == nil) {
		return nil
	} else if (alTail(dsts) == nil) {
		return []any{scalarFacts}
	} else {
		return xaAirOptHInlineMvSlotFacts(alGet(fnFixM, calleeName), dsts, nil)
	}
}

// Makes one continuation parameter per call result; `per-slot-facts` lists the facts attached to each dst in
// order. Scalar calls use the instruction's full fact list; multi-value calls use per-slot fix bits from
// `fn-fix-m` so proven-fix return slots retain their refinement across the inlined boundary.
func xaAirOptHInlinePostParams(dsts any, perSlotFacts any, acc any) any {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		d0 := alHead(dsts)
		sf := func() any { if pairp(perSlotFacts) { return alHead(perSlotFacts) }; return nil }()
		return xaAirOptHInlinePostParams(
			alTail(dsts),
			func() any { if pairp(perSlotFacts) { return alTail(perSlotFacts) }; return nil }(),
			alCons([]any{xaAirVDstName(d0), xaAirVDstType(d0), sf}, acc),
		)
	}
}

// Splices eligible direct calls or splits the caller block around a cloned DAG, enforcing call guards,
// types and a caller growth budget of 360 for pure callees or 200 for impure ones.
func xaAirOptHInlineInsts(insts any, i any, n any, callerName any, callerCaps any, candMap any, fnFixM any, curBid any, curBname any, curBparams any, curBattrs any, origNb any, usedNames any, curVt any, cnt any, usedBnames any, bCnt any, nextBid any, retSubst any, added any, blksM any, extraBlksM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			xaAirListToVec(reverse(acc)),
			curBid,
			curBname,
			curBparams,
			curBattrs,
			usedNames,
			curVt,
			cnt,
			usedBnames,
			bCnt,
			nextBid,
			retSubst,
			added,
			blksM,
			extraBlksM,
			chg,
		}
	} else {
		orig := alVecRef(insts, i)
		ins := func() any { if (alLen(retSubst) == 0) { return orig }; return xaAirOptSubstInst(orig, retSubst) }()
		subChg := (!(alEq(ins, orig)))
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		attrs := xaAirInstAttrs(ins)
		callee := func() any {
			if (alEqual(opstr, "call") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "noinline")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "ret-guard")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "cap")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "caps")))) &&
				(!(alTruthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))) &&
				(!(alTruthy(xaAirOptHInlineDstsUniqueP(dsts, curVt))))) {
				cn := alStr(xaAirVOpArg1(alHead(args)))
				if alEqual(cn, callerName) {
					return nil
				} else {
					return alGet(candMap, cn)
				}
			} else {
				return nil
			}
		}()
		if (callee == nil) {
			return xaAirOptHInlineInsts(
				insts,
				alWrap((i + 1)),
				n,
				callerName,
				callerCaps,
				candMap,
				fnFixM,
				curBid,
				curBname,
				curBparams,
				curBattrs,
				origNb,
				usedNames,
				curVt,
				cnt,
				usedBnames,
				bCnt,
				nextBid,
				retSubst,
				added,
				blksM,
				extraBlksM,
				alCons(ins, acc),
				alOr(chg, func() any { return subChg }),
			)
		} else {
			calleeCaps := func() any {
				c := xaAirFnCaps(callee)
				if numberp(c) {
					return c
				} else {
					return 0
				}
			}()
			cargs := alTail(args)
			cblocks := xaAirFnBlocks(callee)
			cnb := alLen(cblocks)
			cblk0 := alVecRef(cblocks, 0)
			cparams := xaAirBlkParams(cblk0)
			totCni := func() any { if (cnb == 1) { return alLen(xaAirBlkInsts(cblk0)) }; return xaAirOptHInlineCountInstsBlks(cblocks, 0, cnb, 0) }()
			nargs := xaListLen(cargs)
			estRaw := alWrap((totCni + alWrap((nargs + alWrap((xaListLen(dsts) + cnb))))))
			tinyLeaf := alAnd(
				(calleeCaps == 0),
				func() any {
					return alAnd((totCni <= 20), func() any { return xaAirOptHFnLeafOnlyP(callee) })
				},
			)
			constBonus := alAnd(
				(calleeCaps == 0),
				func() any {
					return alAnd(
						(nargs >= 4),
						func() any {
							return func() any {
								nc := xaAirOptHInlineConstArgs(cargs, curVt, 0)
								return ((nc >= 4) && (alWrap((nc * 2)) >= nargs))
							}()
						},
					)
				},
			)
			estMax := func() any { if (alTruthy(tinyLeaf) || alTruthy(constBonus)) { return alShr(estRaw, 2) }; return estRaw }()
			callerBudget := func() any {
				if alTruthy(tinyLeaf) {
					return 1600
				} else if alTruthy(constBonus) {
					return 1200
				} else if (calleeCaps == 0) {
					return 400
				} else {
					return 300
				}
			}()
			canInline := alAnd(
				xaAirCapAllowedP(calleeCaps, callerCaps),
				func() any {
					return alAnd(
						(alWrap((added + estMax)) <= callerBudget),
						func() any {
							return alAnd(
								xaAirOptHInlineArgsMatchP(cargs, cparams, curVt),
								func() any {
									return alAnd(
										xaAirOptHInlineDstsMatchP(dsts, xaAirFnRets(callee)),
										func() any {
											return xaAirOptHInlineCalleeTcSafeP(cblocks, 0, cnb, callerName)
										},
									)
								},
							)
						},
					)
				},
			)
			if (canInline == nil) {
				return xaAirOptHInlineInsts(
					insts,
					alWrap((i + 1)),
					n,
					callerName,
					callerCaps,
					candMap,
					fnFixM,
					curBid,
					curBname,
					curBparams,
					curBattrs,
					origNb,
					usedNames,
					curVt,
					cnt,
					usedBnames,
					bCnt,
					nextBid,
					retSubst,
					added,
					blksM,
					extraBlksM,
					alCons(ins, acc),
					alOr(chg, func() any { return subChg }),
				)
			} else if (cnb == 1) {
				cinsts := xaAirBlkInsts(cblk0)
				cni := alLen(cinsts)
				retArgs := xaAirTermArgs(xaAirBlkTerm(cblk0))
				csrc := xaAirInstSrc(ins)
				isrc := xaDwsInlCtx(csrc, xaAirFnName(callee), []any{curBid, i, cnt})
				bp := xaAirOptHInlineBindParams(cparams, cargs, csrc, usedNames, curVt, cnt, map[any]any{}, acc, 0)
				cl := xaAirOptHInlineCloneInsts(
					cinsts,
					0,
					cni,
					isrc,
					nth(0, bp),
					nth(1, bp),
					nth(2, bp),
					nth(3, bp),
					nth(4, bp),
				)
				srets := xaAirOptHInlineSubstOps(retArgs, nth(3, cl), nil)
				br := xaAirOptHInlineBindRets(dsts, srets, csrc, retSubst, nth(4, cl), 0)
				netAdded := alWrap((alWrap((cni + alWrap((nth(5, bp) + nth(2, br))))) - 1))
				return xaAirOptHInlineInsts(
					insts,
					alWrap((i + 1)),
					n,
					callerName,
					callerCaps,
					candMap,
					fnFixM,
					curBid,
					curBname,
					curBparams,
					curBattrs,
					origNb,
					nth(0, cl),
					nth(1, cl),
					nth(2, cl),
					usedBnames,
					bCnt,
					nextBid,
					nth(0, br),
					alWrap((added + netAdded)),
					blksM,
					extraBlksM,
					nth(1, br),
					true,
				)
			} else {
				csrc := xaAirInstSrc(ins)
				bp := xaAirOptHInlineBindParams(cparams, cargs, csrc, usedNames, curVt, cnt, map[any]any{}, acc, 0)
				u1 := nth(0, bp)
				vt1 := nth(1, bp)
				cnt1 := nth(2, bp)
				inlSub1 := nth(3, bp)
				preAcc := nth(4, bp)
				bpEmit := nth(5, bp)
				abn := xaAirOptHInlineAllocBnames(cblocks, 0, cnb, usedBnames, bCnt, map[any]any{})
				ub1 := nth(0, abn)
				bc1 := nth(1, abn)
				bnameMap := nth(2, abn)
				postFr := xaAirOptFreshVar(alCat(curBname, "_post"), bc1, ub1)
				postBn := alHead(postFr)
				bc2 := alTail(postFr)
				ub2 := alPut(ub1, postBn, true)
				cb0Bn := alGet(bnameMap, xaAirBlkName(cblk0))
				preTerm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), cb0Bn, nil}}, csrc, nil)
				preBlk := xaAirMkBlk(curBid, curBname, curBparams, xaAirListToVec(reverse(preAcc)), preTerm, curBattrs)
				blksM1 := func() any { if (curBid < origNb) { return alPut(blksM, curBid, preBlk) }; return blksM }()
				ex1 := func() any { if (curBid >= origNb) { return alPut(extraBlksM, curBid, preBlk) }; return extraBlksM }()
				crpo := alHead(xaAirOptBlksRpo(cblocks, xaAirFnBlkidx(callee)))
				clb := xaAirOptHInlineCloneBlksRpoTc(
					crpo,
					cblocks,
					bnameMap,
					postBn,
					xaDwsInlCtx(csrc, xaAirFnName(callee), []any{curBid, i, cnt}),
					xaAirFnRets(callee),
					((!(xaAirVGetAttr(xaAirInstAttrs(ins), "mv-exact") == nil)) &&
						(xaListLen(dsts) == xaListLen(xaAirFnRets(callee)))),
					u1,
					vt1,
					cnt1,
					inlSub1,
					nextBid,
					ex1,
				)
				u2 := nth(0, clb)
				vt2 := nth(1, clb)
				cnt2 := nth(2, clb)
				nextBid1 := nth(4, clb)
				ex2 := nth(5, clb)
				postBid := nextBid1
				nextBid2 := alWrap((postBid + 1))
				postParams := xaAirOptHInlinePostParams(
					dsts,
					xaAirOptHInlinePostSlotFacts(dsts, xaAirFnName(callee), fnFixM, xaAirInstFacts(ins)),
					nil,
				)
				netAdded := func() any {
					raw := alWrap((totCni + alWrap((bpEmit + cnb))))
					if (alTruthy(tinyLeaf) || alTruthy(constBonus)) {
						return alShr(raw, 2)
					} else {
						return raw
					}
				}()
				return xaAirOptHInlineInsts(
					insts,
					alWrap((i + 1)),
					n,
					callerName,
					callerCaps,
					candMap,
					fnFixM,
					postBid,
					postBn,
					postParams,
					nil,
					origNb,
					u2,
					vt2,
					cnt2,
					ub2,
					bc2,
					nextBid2,
					retSubst,
					alWrap((added + netAdded)),
					blksM1,
					ex2,
					nil,
					true,
				)
			}
		}
	}
}

// Walks caller blocks in RPO order to inline calls, rewrite terminators with ret-subst, and collect split blocks.
func xaAirOptHInlineRpoLoop(rpo any, blocks any, origNb any, callerName any, callerCaps any, candMap any, fnFixM any, usedNames any, curVt any, cnt any, usedBnames any, bCnt any, nextBid any, retSubst any, added any, blksM any, extraBlksM any) any {
	if (rpo == nil) {
		return []any{retSubst, blksM, extraBlksM, nextBid}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ir := xaAirOptHInlineInsts(
			insts,
			0,
			alLen(insts),
			callerName,
			callerCaps,
			candMap,
			fnFixM,
			b,
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			xaAirBlkAttrs(blk),
			origNb,
			usedNames,
			curVt,
			cnt,
			usedBnames,
			bCnt,
			nextBid,
			retSubst,
			added,
			blksM,
			extraBlksM,
			nil,
			nil,
		)
		ninsts := nth(0, ir)
		finBid := nth(1, ir)
		finBn := nth(2, ir)
		finBp := nth(3, ir)
		finBa := nth(4, ir)
		u1 := nth(5, ir)
		vt1 := nth(6, ir)
		cnt1 := nth(7, ir)
		ub1 := nth(8, ir)
		bc1 := nth(9, ir)
		nbid1 := nth(10, ir)
		rsub1 := nth(11, ir)
		add1 := nth(12, ir)
		blksM1 := nth(13, ir)
		ex1 := nth(14, ir)
		ichg := nth(15, ir)
		term0 := xaAirBlkTerm(blk)
		nterm := xaAirOptSubstTerm(term0, rsub1)
		bchg := alOr(ichg, func() any { return (!(alEq(nterm, term0))) })
		finBlk := func() any { if (alTruthy(bchg) || (finBid >= origNb)) { return xaAirMkBlk(finBid, finBn, finBp, ninsts, nterm, finBa) }; return nil }()
		nblksM := func() any { if ((finBid < origNb) && (!(finBlk == nil))) { return alPut(blksM1, finBid, finBlk) }; return blksM1 }()
		nex := func() any { if (finBid >= origNb) { return alPut(ex1, finBid, finBlk) }; return ex1 }()
		return xaAirOptHInlineRpoLoop(
			alTail(rpo),
			blocks,
			origNb,
			callerName,
			callerCaps,
			candMap,
			fnFixM,
			u1,
			vt1,
			cnt1,
			ub1,
			bc1,
			nbid1,
			rsub1,
			add1,
			nblksM,
			nex,
		)
	}
}

// Converts a block vector into a reversed list for O(N) appending of newly cloned inline blocks.
func xaAirOptVecToRevList(v any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptVecToRevList(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Appends newly cloned callee and continuation blocks in ID order onto the caller's block vector.
func xaAirOptHInlineAppendExtra(b any, endB any, extraBlksM any, acc any) any {
	if (b >= endB) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptHInlineAppendExtra(alWrap((b + 1)), endB, extraBlksM, alCons(alGet(extraBlksM, b), acc))
	}
}

// Runs bounded leaf and small-DAG AIR-H inlining on one caller function and rebuilds metadata if modified.
func xaAirOptHInlineFn(fn any, candMap any, fnFixM any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb <= 0) ||
		alTruthy(xaAirOptHInlinePinnedP(fn)) ||
		(!(alTruthy(xaAirOptHInlineHasSiteP(blocks, 0, nb, candMap, xaAirFnName(fn)))))) {
		return fn
	} else {
		valtbl := func() any {
			v := xaAirFnValtbl(fn)
			if mapp(v) {
				return v
			} else {
				return map[any]any{}
			}
		}()
		usedNames := valtbl
		usedBnames := xaAirOptHInlineSeedBnames(blocks, 0, nb, map[any]any{})
		callerCaps := func() any {
			c := xaAirFnCaps(fn)
			if numberp(c) {
				return c
			} else {
				return 0
			}
		}()
		rpo := func() any { if (nb == 1) { return []any{0} }; return alHead(xaAirOptBlksRpo(blocks, xaAirFnBlkidx(fn))) }()
		rr := xaAirOptHInlineRpoLoop(
			rpo,
			blocks,
			nb,
			xaAirFnName(fn),
			callerCaps,
			candMap,
			fnFixM,
			usedNames,
			valtbl,
			0,
			usedBnames,
			0,
			nb,
			map[any]any{},
			0,
			map[any]any{},
			map[any]any{},
		)
		retSubst := nth(0, rr)
		blksM := nth(1, rr)
		extraBlksM := nth(2, rr)
		endBid := nth(3, rr)
		if ((alLen(blksM) == 0) && (alLen(extraBlksM) == 0) && (alLen(retSubst) == 0)) {
			return fn
		} else {
			blks0 := func() any { if (alLen(blksM) == 0) { return blocks }; return xaAirOptHMergeBlks(blocks, 0, nb, blksM, nil) }()
			blks1 := func() any {
				if (alLen(extraBlksM) == 0) {
					return blks0
				} else {
					return xaAirOptHInlineAppendExtra(
						nb,
						endBid,
						extraBlksM,
						xaAirOptVecToRevList(blks0, 0, alLen(blks0), nil),
					)
				}
			}()
			blks2 := func() any { if (alLen(retSubst) == 0) { return blks1 }; return xaAirOptApplySubstBlks(blks1, 0, alLen(blks1), retSubst, nil) }()
			return xaAirOptRebuildFn(
				func() any { if (alLen(retSubst) == 0) { return fn }; return xaDwsHSubstLocals(fn, retSubst) }(),
				blks2,
			)
		}
	}
}

// Applies AIR-H inlining to every function in a module's function list, preserving list identity when unchanged.
func xaAirOptHInlineFnsLoop(fns any, orig any, candMap any, fnFixM any, acc any, chg any) any {
	if (fns == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return orig
		}
	} else {
		fn := alHead(fns)
		nfn := xaAirOptHInlineFn(fn, candMap, fnFixM)
		return xaAirOptHInlineFnsLoop(
			alTail(fns),
			orig,
			candMap,
			fnFixM,
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// Linear scan over one block's instructions for a direct `call` or `call.u` opcode.
func xaAirOptHFnInstsHaveCallP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		return (alEqual(op, "call") || alEqual(op, "call.u"))
	}()) {
		return true
	} else {
		return xaAirOptHFnInstsHaveCallP(insts, alWrap((i + 1)), n)
	}
}

// True when one block's instruction stream or terminator contains a `call`/`call.u`/`tailcall`/`tailcall.u` site.
func xaAirOptHFnBlkHasCallSiteP(blk any) any {
	term := xaAirBlkTerm(blk)
	if ((!(term == nil)) &&
		alTruthy(func() any {
			top := alStr(xaAirTermOp(term))
			return (alEqual(top, "tailcall") || alEqual(top, "tailcall.u"))
		}())) {
		return true
	} else {
		insts := xaAirBlkInsts(blk)
		return xaAirOptHFnInstsHaveCallP(insts, 0, alLen(insts))
	}
}

// Tail-recursive block loop backing `xa-air-opt-h-fn-leaf-only-p`.
func xaAirOptHFnLeafOnlyBlks(blocks any, b any, nb any) any {
	if (b >= nb) {
		return true
	} else if alTruthy(xaAirOptHFnBlkHasCallSiteP(alVecRef(blocks, b))) {
		return nil
	} else {
		return xaAirOptHFnLeafOnlyBlks(blocks, alWrap((b + 1)), nb)
	}
}

// True when a callee is a leaf: no `call`/`call.u` insts and no `tailcall`/`tailcall.u` terminators.
// Required by `xa-air-opt-h-tc-devirt-ok-p`: rewriting a caller's `(tailcall callee ...)` into
// `(call callee ...) + (ret result)` is only sound when callee cannot reach back into the caller
// (preserving mutual tail recursion such as `even-p` <-> `odd-p` after the W6A fast-path / cold
// -slow-path extension relaxed `xa-air-opt-h-inline-term-ok-p` to accept non-self tailcalls).
func xaAirOptHFnLeafOnlyP(fn any) any {
	return xaAirOptHFnLeafOnlyBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)))
}

// True when `callee` is a pure/ffi, non-forbidden acyclic LEAF callee (1..4 returns) whose tailcall may be
// devirtualized into `call` + `ret` so the inliner can splice it. Callsite still requires `(null attrs)` for guards.
func xaAirOptHTcDevirtOkP(callee any, callerCaps any) any {
	return alAnd(
		(!(callee == nil)),
		func() any {
			return alAnd(
				(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(callee))),
				func() any {
					return alAnd(
						func() any {
							cc := func() any {
								c := xaAirFnCaps(callee)
								if numberp(c) {
									return c
								} else {
									return 0
								}
							}()
							return alAnd(((cc == 0) || (cc == 512)), func() any { return xaAirCapAllowedP(cc, callerCaps) })
						}(),
						func() any {
							return alAnd(
								func() any {
									nr := xaListLen(xaAirFnRets(callee))
									return ((nr >= 1) && (nr <= 4))
								}(),
								func() any {
									return xaAirOptHFnLeafOnlyP(callee)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Allocates fresh `tcd_N` destinations and `(var tcd_N)` operands matching `rets` for tailcall devirtualization.
// local
func xaAirOptHTcDevirtDsts(rets any, usedNames any, cnt any, dstsAcc any, varsAcc any) any {
	if (rets == nil) {
		return []any{reverse(dstsAcc), reverse(varsAcc), usedNames, cnt}
	} else {
		fr := xaAirOptFreshVar("tcd_", cnt, usedNames)
		nm := alHead(fr)
		return xaAirOptHTcDevirtDsts(
			alTail(rets),
			alPut(usedNames, nm, true),
			alTail(fr),
			alCons([]any{nm, alHead(rets), nil}, dstsAcc),
			alCons([]any{alSym("var"), nm}, varsAcc),
		)
	}
}

// Rewrites one eligible `(tailcall (sym <leaf>) args...)` (1..4 exact-matching returns) into a trailing `call`
// (carrying `(attr mv-exact t)` for 2..4 returns) plus `(ret tcd_0 ...)`. Returns `(blk used-names cnt)`.
func xaAirOptHTcDevirtBlk(blk any, callerName any, callerCaps any, callerRets any, candMap any, usedNames any, cnt any) any {
	term := xaAirBlkTerm(blk)
	if (term == nil) {
		return []any{blk, usedNames, cnt}
	} else {
		opstr := alStr(xaAirTermOp(term))
		isTc := (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u"))
		targs := func() any { if alTruthy(isTc) { return xaAirTermArgs(term) }; return nil }()
		first := func() any { if pairp(targs) { return alHead(targs) }; return nil }()
		cnm := func() any { if (alTruthy(isTc) && (!(first == nil)) && alEq(xaAirVOpTag(first), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(first)) }; return nil }()
		callee := func() any { if ((cnm == nil) || alEqual(cnm, callerName)) { return nil }; return alGet(candMap, cnm) }()
		nr := xaListLen(callerRets)
		ok := alAnd(
			(!(callee == nil)),
			func() any {
				return alAnd(
					(xaAirTermAttrs(term) == nil),
					func() any {
						return alAnd(
							xaAirOptHTcDevirtOkP(callee, callerCaps),
							func() any {
								return ((nr >= 1) && (nr <= 4) && alEqual(callerRets, xaAirFnRets(callee)))
							},
						)
					},
				)
			},
		)
		if (!alTruthy(ok)) {
			return []any{blk, usedNames, cnt}
		} else {
			tsrc := xaAirTermSrc(term)
			dr := xaAirOptHTcDevirtDsts(callerRets, usedNames, cnt, nil, nil)
			cattrs := func() any { if (nr >= 2) { return []any{[]any{"mv-exact", true}} }; return nil }()
			callIns := xaAirMkInst(nth(0, dr), "call", targs, nil, tsrc, cattrs)
			oldInsts := xaAirBlkInsts(blk)
			newInsts := xaAirListToVec(reverse(alCons(callIns, xaAirOptVecToRevList(oldInsts, 0, alLen(oldInsts), nil))))
			newTerm := xaAirMkTerm("ret", nth(1, dr), tsrc, nil)
			newBlk := xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				newInsts,
				newTerm,
				xaAirBlkAttrs(blk),
			)
			return []any{newBlk, nth(2, dr), nth(3, dr)}
		}
	}
}

// Walk every block of `fn` running `xa-air-opt-h-tc-devirt-blk`; if any changed, rebuild the function.
func xaAirOptHTcDevirtFnLoop(blocks any, i any, n any, callerName any, callerCaps any, callerRets any, candMap any, usedNames any, cnt any, acc any, chg any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), chg}
	} else {
		blk := alVecRef(blocks, i)
		dr := xaAirOptHTcDevirtBlk(blk, callerName, callerCaps, callerRets, candMap, usedNames, cnt)
		nb := nth(0, dr)
		return xaAirOptHTcDevirtFnLoop(
			blocks,
			alWrap((i + 1)),
			n,
			callerName,
			callerCaps,
			callerRets,
			candMap,
			nth(1, dr),
			nth(2, dr),
			alCons(nb, acc),
			alOr(chg, func() any { return (!(alEq(nb, blk))) }),
		)
	}
}

// Apply the tailcall-to-call+ret devirtualization across one caller's blocks and rebuild metadata if changed.
func xaAirOptHTcDevirtFn(fn any, candMap any) any {
	if (alTruthy(xaAirOptHInlinePinnedP(fn)) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "var-results"))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		cc := func() any {
			c := xaAirFnCaps(fn)
			if numberp(c) {
				return c
			} else {
				return 0
			}
		}()
		used := func() any {
			v := xaAirFnValtbl(fn)
			if mapp(v) {
				return v
			} else {
				return map[any]any{}
			}
		}()
		dr := xaAirOptHTcDevirtFnLoop(
			blocks,
			0,
			nb,
			xaAirFnName(fn),
			cc,
			xaAirFnRets(fn),
			candMap,
			used,
			0,
			nil,
			nil,
		)
		if (nth(1, dr) == nil) {
			return fn
		} else {
			return xaAirOptRebuildFn(fn, nth(0, dr))
		}
	}
}

// Devirt every function in the module list before the main inliner runs, preserving list identity when unchanged.
func xaAirOptHTcDevirtFnsLoop(fns any, orig any, candMap any, acc any, chg any) any {
	if (fns == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return orig
		}
	} else {
		fn := alHead(fns)
		nfn := xaAirOptHTcDevirtFn(fn, candMap)
		return xaAirOptHTcDevirtFnsLoop(
			alTail(fns),
			orig,
			candMap,
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// At -O2 (`loop-opt`), fold + simplify single-pred block params/merges on changed functions.
// local
func xaAirOptHInlineFoldOne(fn any) any {
	f1 := xaAirOptHFnWithLiterals(fn, nil)
	bs := xaAirFnBlocks(f1)
	nb := alLen(bs)
	if ((nb <= 1) || alTruthy(xaAirOptHasHandlerP(bs, 0, nb))) {
		return f1
	} else {
		sc := xaAirOptLSimpCfgCore(bs, bs, xaAirFnBlkidx(f1), xaAirFnValtbl(f1), nil, nil, true)
		if (nth(2, sc) == nil) {
			return f1
		} else {
			return xaAirOptHFnWithLiterals(xaAirOptRebuildFnBi(f1, nth(0, sc), nth(1, sc)), nil)
		}
	}
}

// local
func xaAirOptHInlineFoldO2(old any, new_2 any, acc any, chg any) any {
	if ((old == nil) || (new_2 == nil)) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		f0 := alHead(old)
		f1 := alHead(new_2)
		nf := func() any { if ((!(alEq(f0, f1))) && alTruthy(xaAirIpaLoopOptP(f1))) { return xaAirOptHInlineFoldOne(f1) }; return f1 }()
		return xaAirOptHInlineFoldO2(
			alTail(old),
			alTail(new_2),
			alCons(nf, acc),
			alOr(chg, func() any { return (!(alEq(nf, f1))) }),
		)
	}
}

// Bounded multi-pass AIR-H local inlining loop (2 passes at -O1, up to 4 with inter-pass fold at -O2).
// local
func xaAirOptHInlinePassLoop(funcs any, dataKinds any, retsMap any, candMap any, rem any) any {
	if ((rem <= 0) || (alLen(candMap) == 0)) {
		return funcs
	} else {
		devirtFns := xaAirOptParTcDevirtFns(funcs, funcs, candMap)
		candMap2 := func() any { if alEq(devirtFns, funcs) { return candMap }; return xaAirOptHInlineUpdateCands(funcs, devirtFns, dataKinds, retsMap, candMap) }()
		fixM := func() any { if alTruthy(xaAirOptHMvCandsP(mapKeys(candMap2), candMap2)) { return xaAirOptHFnSlotFixBuild(xaAirOptHFilterMvFns(devirtFns, nil)) }; return map[any]any{} }()
		pass1 := xaAirOptHInlineFnsLoop(devirtFns, devirtFns, candMap2, fixM, nil, nil)
		if (alEq(pass1, devirtFns) || (rem <= 1)) {
			return pass1
		} else {
			p1f0 := xaAirOptHInlineFoldO2(devirtFns, pass1, nil, nil)
			pass1b := func() any { if (p1f0 == nil) { return pass1 }; return p1f0 }()
			candNext := xaAirOptHInlineUpdateCands(devirtFns, pass1b, dataKinds, retsMap, candMap2)
			return xaAirOptHInlinePassLoop(pass1b, dataKinds, retsMap, candNext, alWrap((rem - 1)))
		}
	}
}

func xaAirOptHInlineLocalFns(funcs any, dataKinds any) any {
	retsMap := xaAirOptHInlineBuildRetsMap(funcs, map[any]any{})
	candMap := xaAirOptHInlineBuildCandsLoop(funcs, dataKinds, retsMap, map[any]any{})
	return xaAirOptHInlinePassLoop(
		funcs,
		dataKinds,
		retsMap,
		candMap,
		func() any { if alTruthy(xaAirOptParAnyLoopOptP(funcs)) { return 4 }; return 2 }(),
	)
}

// Resolve a statically made closure through the caller's SSA table, without following phi or mutable loads.
func xaAirOptHKnownCloOrigin(opnd any, caller any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		ve := alGet(xaAirFnValtbl(caller), xaAirVOpArg1(opnd))
		if ((ve == nil) || (!(alEqual(nth(5, ve), "h.clo.new")))) {
			return nil
		} else {
			return alVecRef(xaAirBlkInsts(alVecRef(xaAirFnBlocks(caller), nth(3, ve))), nth(4, ve))
		}
	}
}

// Recognize the fixed-arity, capture-free, scalar closure ABI that is interchangeable with a direct call.
func xaAirOptHKnownCloCall(args any, caller any, targets any) any {
	origin := xaAirOptHKnownCloOrigin(alHead(args), caller)
	ca := func() any { if (origin == nil) { return nil }; return xaAirInstArgs(origin) }()
	if ((ca == nil) || pairp(alTail(ca))) {
		return nil
	} else {
		callee := alGet(targets, xaAirVCalleeName(ca))
		if ((!(callee == nil)) &&
			alTruthy(xaAirOptHInlineArgsMatchP(alTail(args), xaAirFnParams(callee), xaAirFnValtbl(caller)))) {
			return alCons(alHead(ca), alTail(args))
		} else {
			return nil
		}
	}
}

// Keep only semantic-free dynamic call attributes; never bypass an explicit noinline or effect override.
func xaAirOptHKnownCloAttrsP(attrs any) any {
	return ((attrs == nil) ||
		((alTail(attrs) == nil) &&
			pairp(alHead(attrs)) &&
			(alEqual(alHead(alHead(attrs)), "pure") || alEqual(alHead(attrs), []any{"cap", "dyn"}))))
}

// Scan only instructions which might call a closure, avoiding operand/destination loads on other ops.
func xaAirOptHKnownCloInst(ins any, caller any, targets any) any {
	op := xaAirInstOp(ins)
	if (alEqual(op, "call.clo") ||
		(alEqual(op, "call.rt") && alEqual(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_b_funcall"))) {
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		cargs := func() any { if alEqual(op, "call.clo") { return args }; return alTail(args) }()
		if (pairp(cargs) &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alEqual(xaAirVDstType(alHead(dsts)), "val") &&
			alTruthy(xaAirOptHKnownCloAttrsP(xaAirInstAttrs(ins)))) {
			direct := xaAirOptHKnownCloCall(cargs, caller, targets)
			if (direct == nil) {
				return ins
			} else {
				return xaAirMkInst(dsts, "call", direct, xaAirInstFacts(ins), xaAirInstSrc(ins), nil)
			}
		} else {
			return ins
		}
	} else {
		return ins
	}
}

// A scalar closure target already clears the MV marker. Keep actual type guards and their error order.
func xaAirOptHKnownCloTerm(term any, caller any, targets any) any {
	if ((!(term == nil)) && alEqual(xaAirTermOp(term), "tailcall.clo")) {
		attrs := xaAirTermAttrs(term)
		guard := xaAirVGetAttr(attrs, "ret-guard")
		rest := func() any { if (pairp(alHead(attrs)) && alEqual(alHead(alHead(attrs)), "ret-guard")) { return alTail(attrs) }; return attrs }()
		direct := func() any { if alTruthy(xaAirOptHKnownCloAttrsP(rest)) { return xaAirOptHKnownCloCall(xaAirTermArgs(term), caller, targets) }; return nil }()
		if (direct == nil) {
			return term
		} else {
			return xaAirMkTerm(
				"tailcall",
				direct,
				xaAirTermSrc(term),
				func() any { if ((guard == nil) || alEqual(alTail(guard), "any")) { return nil }; return []any{[]any{"ret-guard", alTail(guard)}} }(),
			)
		}
	} else {
		return term
	}
}

// Rewrite known closure dispatches in one block; preserve the original vector on no change.
func xaAirOptHKnownCloInsts(insts any, i any, n any, caller any, targets any, acc any, changed any) any {
	if (i >= n) {
		if alTruthy(changed) {
			return xaAirListToVec(reverse(acc))
		} else {
			return insts
		}
	} else {
		ins := alVecRef(insts, i)
		next := xaAirOptHKnownCloInst(ins, caller, targets)
		return xaAirOptHKnownCloInsts(
			insts,
			alWrap((i + 1)),
			n,
			caller,
			targets,
			alCons(next, acc),
			alOr(changed, func() any { return (!(alEq(ins, next))) }),
		)
	}
}

// Find a local scalar tail target whose ABI already clears the multiple-value marker.
func xaAirOptHScalarTailTarget(term any, targets any) any {
	op := xaAirTermOp(term)
	if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
		return alGet(targets, xaAirVCalleeName(xaAirTermArgs(term)))
	} else {
		return nil
	}
}

// Drop only the truncation-only guard on a fixed scalar target; preserve all real type guards.
func xaAirOptHScalarTailTerm(term any, targets any) any {
	if ((!(term == nil)) &&
		alEqual(xaAirTermAttrs(term), []any{[]any{"ret-guard", "any"}}) &&
		alTruthy(xaAirOptHScalarTailTarget(term, targets))) {
		return xaAirMkTerm(xaAirTermOp(term), xaAirTermArgs(term), xaAirTermSrc(term), nil)
	} else {
		return term
	}
}

// Collect only changed blocks so a function with no specialized calls needs no metadata rebuild.
func xaAirOptHKnownCloBlks(blocks any, b any, nb any, caller any, targets any, changes any) any {
	if (b >= nb) {
		return changes
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		i1 := xaAirOptHKnownCloInsts(insts, 0, alLen(insts), caller, targets, nil, nil)
		t1 := xaAirOptHScalarTailTerm(xaAirOptHKnownCloTerm(term, caller, targets), targets)
		return xaAirOptHKnownCloBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			caller,
			targets,
			func() any { if (alEq(insts, i1) && alEq(term, t1)) { return changes }; return alPut(changes, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), i1, t1, xaAirBlkAttrs(blk))) }(),
		)
	}
}

// Drop an unused known static closure. M4b materializes it as an address, not a heap allocation.
func xaAirOptHKnownCloDeadP(ins any, uses any, targets any) any {
	return alAnd(
		alEqual(xaAirInstOp(ins), "h.clo.new"),
		func() any {
			return alAnd(
				(alTail(xaAirInstArgs(ins)) == nil),
				func() any {
					return alAnd(
						alHas(targets, xaAirVCalleeName(xaAirInstArgs(ins))),
						func() any {
							return xaAirOptAllDstsUnusedP(xaAirInstDsts(ins), uses)
						},
					)
				},
			)
		},
	)
}

// Keep every live closure and all potentially allocating captured closures in the rebuilt block.
func xaAirOptHKnownCloLiveInsts(insts any, i any, n any, uses any, targets any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		return xaAirOptHKnownCloLiveInsts(
			insts,
			alWrap((i + 1)),
			n,
			uses,
			targets,
			func() any { if alTruthy(xaAirOptHKnownCloDeadP(ins, uses, targets)) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// Remove now-unused static closure materializations only after counting uses across the whole rewritten CFG.
func xaAirOptHKnownCloLiveBlks(blocks any, b any, nb any, uses any, targets any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		next := xaAirOptHKnownCloLiveInsts(insts, 0, alLen(insts), uses, targets, nil)
		return xaAirOptHKnownCloLiveBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			uses,
			targets,
			alCons(xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				next,
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Keep the original function when dispatch cannot be made direct.
func xaAirOptHKnownCloFn(fn any, targets any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	changes := xaAirOptHKnownCloBlks(blocks, 0, nb, fn, targets, map[any]any{})
	if (alLen(changes) == 0) {
		return fn
	} else {
		rewritten := xaAirOptHMergeBlks(blocks, 0, nb, changes, nil)
		uses := xaAirOptCountUsesBlks(rewritten, 0, nb, map[any]any{})
		return xaAirOptRebuildFn(fn, xaAirOptHKnownCloLiveBlks(rewritten, 0, nb, uses, targets, nil))
	}
}

// Index closure targets as well as non-variadic scalar direct callees in the current namespace.
func xaAirOptHKnownCloTargets(funcs any, targets any) any {
	if (funcs == nil) {
		return targets
	} else {
		fn := alHead(funcs)
		rets := xaAirFnRets(fn)
		return xaAirOptHKnownCloTargets(
			alTail(funcs),
			func() any {
				if (alEqual(rets, []any{"val"}) &&
					alEqual(xaAirFnCaps(fn), 0) &&
					(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn)))) {
					return alPut(targets, xaAirFnName(fn), fn)
				} else {
					return targets
				}
			}(),
		)
	}
}

// Apply static dispatch before inlining so newly direct calls can also be spliced.
func xaAirOptHKnownCloFns(funcs any, targets any, acc any) any {
	if (funcs == nil) {
		return reverse(acc)
	} else {
		return xaAirOptHKnownCloFns(
			alTail(funcs),
			targets,
			alCons(xaAirOptHKnownCloFn(alHead(funcs), targets), acc),
		)
	}
}

// Specialize static closures among local AIR-H definitions.
func xaAirOptHKnownCloLocal(funcs any) any {
	targets := xaAirOptHKnownCloTargets(funcs, map[any]any{})
	if (alLen(targets) == 0) {
		return funcs
	} else {
		return xaAirOptParKnownCloFns(funcs, targets)
	}
}

// Collects 2..4-return multi-value inline candidates for the post-IPA-ret-SROA inlining round.
// local
func xaAirOptHInlineMvCands(fns any, dataKinds any, retsMap any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nr := xaListLen(xaAirFnRets(fn))
		blks := xaAirFnBlocks(fn)
		ok := alAnd(
			(nr >= 2),
			func() any {
				return alAnd(
					(nr <= 4),
					func() any {
						return alAnd(
							xaAirOptHInlineCalleeOkP(fn, dataKinds),
							func() any {
								return xaAirOptHInlineTcRetsMatchP(blks, 0, alLen(blks), xaAirFnRets(fn), retsMap)
							},
						)
					},
				)
			},
		)
		return xaAirOptHInlineMvCands(
			alTail(fns),
			dataKinds,
			retsMap,
			func() any { if alTruthy(ok) { return alPut(acc, xaAirFnName(fn), fn) }; return acc }(),
		)
	}
}

// Post-IPA-ret-SROA `-O2` pass: inlines newly created/eligible 2..4-return multi-value helpers before ABI promotion,
// under `keep-frames` (a ret-SROA clone calling its recursive owner must keep that frame in runtime backtraces).
// local
func xaAirOptHInlineMvPostFns(funcs any, dataKinds any) any {
	if (!alTruthy(xaAirOptParAnyLoopOptP(funcs))) {
		return funcs
	} else {
		dk := alPut(dataKinds, alSym("keep-frames"), true)
		retsMap := xaAirOptHInlineBuildRetsMap(funcs, map[any]any{})
		candMap := xaAirOptHInlineMvCands(funcs, dk, retsMap, map[any]any{})
		if (alLen(candMap) == 0) {
			return funcs
		} else {
			return xaAirOptHInlinePassLoop(funcs, dk, retsMap, candMap, 2)
		}
	}
}

// Specialize known scalar calls, local closures, IPA HOFs, inlining, IPA return-value SROA, post-SROA MV inlining,
// and W13-B ABI promotion (x86-64 `-O2` M4b path; may clone non-tail direct calls).
func xaAirOptHInlineM4bFns(funcs any, dataKinds any) any {
	return xaAirIpaPlistMod(
		xaAirOptHMvStampFnsDk(
			xaAirW13bPromoteMod(
				xaAirOptHInlineMvPostFns(
					xaAirIpaRetSroa(
						xaAirOptHInlineLeafLoopsFns(
							xaAirIpaSpecFixnum(
								xaAirOptHInlineLocalFns(
									xaAirIpaSpecHof(xaAirSroaCloFns(xaAirOptHKnownCloLocal(funcs), dataKinds), dataKinds),
									dataKinds,
								),
							),
							dataKinds,
						),
						dataKinds,
					),
					dataKinds,
				),
				dataKinds,
			),
			dataKinds,
		),
		dataKinds,
	)
}

// True when any function in `fns` carries the `wasm-compact` attribute.
// local
func xaAirOptHAnyCompactP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(alHead(fns)), "wasm-compact")) {
		return true
	} else {
		return xaAirOptHAnyCompactP(alTail(fns))
	}
}

// Public AIR-H module inline entry (`keep-frames` preserves non-tail backtrace frames; `--wasm-compact` skips bloat).
func xaAirOptHInlineMod(hmod any) any {
	if (!(pairp(hmod) && alEq(alHead(hmod), alSym("air-mod")))) {
		return hmod
	} else {
		funcs := xaAirModFuncs(hmod)
		compactP := xaAirOptHAnyCompactP(funcs)
		dataKinds := alPut(xaAirOptHInlineBuildDataKinds(xaAirModData(hmod), map[any]any{}), alSym("keep-frames"), true)
		nfuns := func() any {
			if alTruthy(compactP) {
				return xaAirOptHMvStampFnsDk(xaAirSroaCloFns(funcs, dataKinds), dataKinds)
			} else {
				return xaAirIpaPlistMod(
					xaAirOptHMvStampFnsDk(
						xaAirW13bPromoteMod(
							xaAirOptHInlineMvPostFns(
								xaAirIpaRetSroa(
									xaAirOptHInlineLeafLoopsFns(
										xaAirIpaSpecFixnum(
											xaAirOptHInlineLocalFns(
												xaAirIpaSpecHof(xaAirSroaCloFns(funcs, dataKinds), dataKinds),
												dataKinds,
											),
										),
										dataKinds,
									),
									dataKinds,
								),
								dataKinds,
							),
							dataKinds,
						),
						dataKinds,
					),
					dataKinds,
				)
			}
		}()
		if alEq(nfuns, funcs) {
			return hmod
		} else {
			return xaAirMkMod(xaAirModName(hmod), xaAirModData(hmod), nfuns, xaAirModAttrs(hmod))
		}
	}
}

// Public AIR-H Entry Points
// Maps each non-entry empty passthrough block's name to its jump target, the index that drives
// passthrough-only threading of empty join wrappers (such as `els_1 -> jump ifj_3`).
func xaAirOptHBuildPtMap(blocks any, b any, nb any, ptM any) any {
	if (b >= nb) {
		return ptM
	} else {
		blk := alVecRef(blocks, b)
		pt := func() any { if (b == 0) { return nil }; return xaAirOptLPassthruTarget(blk) }()
		return xaAirOptHBuildPtMap(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if (pt == nil) { return ptM }; return alPut(ptM, xaAirBlkName(blk), pt) }(),
		)
	}
}

// Eliminates trivial empty passthrough blocks in AIR-H before fact narrowing and GVN, so empty join
// wrappers do not destroy branch facts or GVN availability across short-circuit `(and ...)` / `(or ...)` paths.
func xaAirOptHPassthruCore(blocks any) any {
	nb := alLen(blocks)
	ptM := xaAirOptHBuildPtMap(blocks, 0, nb, map[any]any{})
	if (alLen(ptM) == 0) {
		return alCons(blocks, nil)
	} else {
		return xaAirOptLThreadBlksOpt(blocks, 0, nb, ptM, map[any]any{}, true, nil, nil)
	}
}

// Registers newly appended PRE edge-split blocks into `blkidx` without scanning unchanged blocks.
func xaAirOptHPreBlkidx(blocks any, i any, nb any, blkidx any) any {
	if (i >= nb) {
		return blkidx
	} else {
		return xaAirOptHPreBlkidx(
			blocks,
			alWrap((i + 1)),
			nb,
			alPut(blkidx, xaAirBlkName(alVecRef(blocks, i)), i),
		)
	}
}

// Runs the full AIR-H optimization pipeline on a single function (passthrough cleanup, fact narrowing,
// GVN + jump threading, read-only PRE on threaded joins, constant folding, pruning, DCE, and iterative
// refolding over any CFG whose joins lost predecessors until no further branch folds).
func xaAirOptHFnWithLiterals(fn any, literals any) any {
	blocks0 := xaAirFnBlocks(fn)
	blkidx0 := xaAirFnBlkidx(fn)
	valtbl0 := xaAirFnValtbl(fn)
	mvM := xaAirOptHMvMapOf(fn, literals)
	pt := xaAirOptHPassthruCore(blocks0)
	fr := xaAirOptHFactsWithRpoMv(alHead(pt), blkidx0, mvM)
	rr0 := nth(2, fr)
	nbh := alLen(nth(0, fr))
	hasHnd := func() any { if (nbh <= 1) { return nil }; return xaAirOptHasHandlerP(nth(0, fr), 0, nbh) }()
	gv := xaAirOptGvnJt(nth(0, fr), blkidx0, rr0, true, valtbl0, hasHnd, true)
	pre := func() any { if alTruthy(nth(2, gv)) { return xaAirOptHPreAfterJt(nth(0, gv), blkidx0, valtbl0, hasHnd) }; return alCons(nth(0, gv), nil) }()
	preChg := alTail(pre)
	preBlks := alHead(pre)
	blkidx1 := func() any { if (alTruthy(preChg) && (alLen(preBlks) > nbh)) { return xaAirOptHPreBlkidx(preBlks, nbh, alLen(preBlks), blkidx0) }; return blkidx0 }()
	gvRr := func() any { if alTruthy(preChg) { return nil }; return nth(3, gv) }()
	cr := xaAirOptHCfoldWithRpo(
		preBlks,
		blkidx1,
		func() any { if (gvRr == nil) { return nil }; return alHead(gvRr) }(),
		literals,
	)
	pr := xaAirOptPruneUnreachableWithRpo(
		alHead(cr),
		blkidx1,
		func() any { if (alTruthy(preChg) || alTruthy(alTail(cr))) { return nil }; return gvRr }(),
	)
	hasHcase := alAnd(
		(!alTruthy(hasHnd)),
		func() any {
			return alAnd(
				(alLen(nth(0, pr)) > 1),
				func() any {
					return alAnd(
						(!(alEq(nth(3, pr), func() any { if (gvRr == nil) { return nil }; return alHead(gvRr) }()))),
						func() any {
							return xaAirOptRpoHasHcaseP(nth(3, pr), nth(0, pr))
						},
					)
				},
			)
		},
	)
	dr := xaAirOptDceAfterPrune(pr, alOr(hasHnd, func() any { return hasHcase }))
	rf := func() any {
		if (alTruthy(alTail(pt)) ||
			alTruthy(nth(2, gv)) ||
			alTruthy(preChg) ||
			alTruthy(alTail(cr)) ||
			alTruthy(nth(2, pr))) {
			return xaAirOptHRefoldLoop(alHead(dr), nth(1, pr), alWrap((alLen(alHead(dr)) + 2)), nil, literals, mvM)
		} else {
			return nil
		}
	}()
	if (pairp(rf) && alTruthy(nth(1, rf))) {
		return xaAirOptRebuildFnBi(fn, nth(0, rf), nth(2, rf))
	} else if (alTruthy(alTail(pt)) ||
		alTruthy(nth(1, fr)) ||
		alTruthy(nth(1, gv)) ||
		alTruthy(preChg) ||
		alTruthy(alTail(cr)) ||
		alTruthy(nth(2, pr)) ||
		alTruthy(alTail(dr))) {
		return xaAirOptRebuildFnBi(fn, alHead(dr), nth(1, pr))
	} else {
		return fn
	}
}

// Optimizes an isolated function (after `-O2` SROA) without information about the module's data declarations.
func xaAirOptHFn(fn any) any {
	return xaAirOptHFnWithLiterals(xaAirOptSroaFn(fn), nil)
}

// Further AIR-H fact rounds over a CFG that the first round threaded, folded or pruned: a join that lost predecessors
// gives its parameters the facts of the remaining edge arguments, so type tests that only now became decidable fold,
// and cfold, pruning and DCE drop their dead tag-dispatch blocks (whose header or field loads on a now statically known
// kind the AIR verifier rejects). Returns (blocks . changed).
func xaAirOptHRefold(blocks any, blkidx any) any {
	r := xaAirOptHRefoldLoop(blocks, blkidx, alWrap((alLen(blocks) + 2)), nil, nil, nil)
	return alCons(nth(0, r), nth(1, r))
}

// One refold round (facts, cfold, pruning, DCE), repeated while its cfold turns a `br` into a `jump` (pruning only
// follows such a fold): a join that fold strips of a predecessor gets its new facts from the next round's fact pass.
// Each repeat removes a `br`, so the rounds stay below the block count `fuel` starts from and reach the fixed point.
// Returns (blocks changed blkidx), `chg` saying an earlier round changed them and `blkidx` indexing the result.
func xaAirOptHRefoldLoop(blocks any, blkidx any, fuel int64, chg any, literals any, mvM any) any {
	fr := xaAirOptHFactsWithRpoMv(blocks, blkidx, mvM)
	rr := nth(2, fr)
	if (nth(1, fr) == nil) {
		return []any{blocks, chg, blkidx}
	} else {
		fb := nth(0, fr)
		cr := xaAirOptHCfoldWithRpo(
			fb,
			blkidx,
			func() any { if (rr == nil) { return nil }; return alHead(rr) }(),
			literals,
		)
		pr := xaAirOptPruneUnreachableWithRpo(
			alHead(cr),
			blkidx,
			func() any { if alTruthy(alTail(cr)) { return nil }; return rr }(),
		)
		dr := xaAirOptDceWithRpo(nth(0, pr), nth(1, pr), nth(3, pr))
		if ((fuel > 0) &&
			(alTruthy(nth(2, pr)) ||
				(alTruthy(alTail(cr)) && alTruthy(xaAirOptHTermFoldedP(fb, alHead(cr), 0, alLen(fb)))))) {
			return xaAirOptHRefoldLoop(alHead(dr), nth(1, pr), alWrap((fuel - 1)), true, literals, mvM)
		} else {
			return []any{alHead(dr), true, nth(1, pr)}
		}
	}
}

// Tests whether AIR-H constant folding turned a terminator of blocks `b`..`nb`-1 into a jump: cfold keeps every
// terminator it does not fold `eq` to the one it read, so an identity change marks a removed CFG edge.
func xaAirOptHTermFoldedP(old any, new_2 any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else if (!(alEq(xaAirBlkTerm(alVecRef(old, b)), xaAirBlkTerm(alVecRef(new_2, b))))) {
		return true
	} else {
		return xaAirOptHTermFoldedP(old, new_2, alWrap((b + 1)), nb)
	}
}

// Applies the per-function AIR-H optimization pipeline across a module's function list: the same SROA, box
// forwarding (with the H-to-L data kinds `dk`) and tag threading as native lowering (`xa-air-opt-h-fn-dk`).
func xaAirOptHFnsLoop(fns any, literals any, dk any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptHFnsLoop(
			alTail(fns),
			literals,
			dk,
			alCons(xaAirOptHFnDkLit(alHead(fns), dk, literals), acc),
		)
	}
}

// Runs the AIR-H module optimization pipeline: optional inlining, per-function passes, a second inline+cfold
// round so freshly-folded constants (such as devirted tailcalls now returning a `h.const (data vec_N)` leaf
// through a 1-block pure ADT constructor) can further propagate, and an effect fixpoint.
func xaAirOptHModOpts(hmod any, noInlineP any) any {
	if (!(pairp(hmod) && alEq(alHead(hmod), alSym("air-mod")))) {
		return xaAirErr("xa-air-opt-h-mod: expected air-mod record")
	} else {
		kinds := xaAirOptHInlineBuildDataKinds(xaAirModData(hmod), map[any]any{})
		literals := alGet(kinds, alSym("literal-vecs"))
		dk := xaAirH2lBuildDataKinds(xaAirModData(hmod), map[any]any{})
		hmod1 := func() any { if alTruthy(noInlineP) { return hmod }; return xaAirOptHInlineMod(hmod) }()
		lit1 := xaAirOptHMvAttachLiterals(literals, xaAirModFuncs(hmod1))
		fns1 := xaAirOptParHFns(xaAirModFuncs(hmod1), lit1, dk)
		hmod2 := func() any { if alTruthy(noInlineP) { return hmod1 }; return xaAirOptHInlineMod(xaAirMkMod(xaAirModName(hmod1), xaAirModData(hmod1), fns1, xaAirModAttrs(hmod1))) }()
		lit2 := func() any { if alTruthy(noInlineP) { return lit1 }; return xaAirOptHMvAttachLiterals(literals, xaAirModFuncs(hmod2)) }()
		fns2 := func() any { if alTruthy(noInlineP) { return fns1 }; return xaAirOptParHFns(xaAirModFuncs(hmod2), lit2, dk) }()
		privP := xaAirVHasAttrP(xaAirModAttrs(hmod2), "privileged")
		fns := xaAirLFixEffectsOpts(fns2, privP)
		return xaAirOk(xaAirMkMod(xaAirModName(hmod2), xaAirModData(hmod2), fns, xaAirModAttrs(hmod2)))
	}
}

// Public AIR-H module optimizer entry point with bounded inlining enabled.
func xaAirOptHMod(hmod any) any {
	return xaAirOptHModOpts(hmod, nil)
}

