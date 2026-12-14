// [Alien pure view (go) | 85 fns, 0 structs | 10 effectful]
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Construct a checked P0 optional runtime manifest record bundling trusted forms, signatures,
// bridges, handwritten assembly stubs, static data IR, declared data labels, and relocations.
func xaAcrMkManifest(name any, rtForms any, expectedSigs any, bridgeMap any, extraAsmIr any, asmRoots any, extraDataIr any, dataLabels any, relocTargets any) any {
	return []any{
		name,
		rtForms,
		expectedSigs,
		bridgeMap,
		extraAsmIr,
		asmRoots,
		extraDataIr,
		dataLabels,
		relocTargets,
	}
}

// Return the manifest identifier string.
func xaAcrManName(m any) any {
	return nth(0, m)
}

// Return the manifest's trusted Alien-S v2 (data ...) and (routine ...) forms.
func xaAcrManRtForms(m any) any {
	return nth(1, m)
}

// Return the manifest's exact-signature allowlist entries: ((name param-types ret-types) ...).
func xaAcrManExpectedSigs(m any) any {
	return nth(2, m)
}

// Return the manifest's user-to-runtime bridge entries: ((user-fn rt-target arity) ...).
func xaAcrManBridgeMap(m any) any {
	return nth(3, m)
}

// Return the manifest's forward x86-64 handwritten ASM IR list.
func xaAcrManExtraAsmIr(m any) any {
	return nth(4, m)
}

// Return the manifest's declared handwritten ASM root entries: ((label param-types ret-types) ...).
func xaAcrManAsmRoots(m any) any {
	return nth(5, m)
}

// Return the manifest's forward x86-64 static .data IR list.
func xaAcrManExtraDataIr(m any) any {
	return nth(6, m)
}

// Return the manifest's declared static .data label list.
func xaAcrManDataLabels(m any) any {
	return nth(7, m)
}

// Return the manifest's declared quad-label relocation target list.
func xaAcrManRelocTargets(m any) any {
	return nth(8, m)
}

// Return (cons t val) for an internal validation success result.
func xaAcrOk(v any) any {
	return alCons(true, v)
}

// Return (cons nil msg) for an internal fail-closed validation error.
func xaAcrErr(msg any) any {
	return alCons(nil, msg)
}

// True iff a validation result succeeded.
func xaAcrOkP(r any) any {
	return (pairp(r) && (!(alHead(r) == nil)))
}

// Extract parameter type strings from parsed Alien-S v2 parameter descriptors ((nm ty nil) ...).
func xaAcrParamTypes(params any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		return xaAcrParamTypes(alTail(params), alCons(nth(1, alHead(params)), acc))
	}
}

// True iff every element of a type-name list equals "val".
func xaAcrAllValTypesP(tys any) any {
	if (tys == nil) {
		return true
	} else if (!(alEqual(alHead(tys), "val"))) {
		return nil
	} else {
		return xaAcrAllValTypesP(alTail(tys))
	}
}

// Collect (entry ...) alias strings from parsed Alien-S v2 routine attrs.
func xaAcrCollectEntryAliases(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else {
		a := alHead(attrs)
		if (pairp(a) && alEqual(alHead(a), "entry")) {
			return xaAcrCollectEntryAliases(alTail(attrs), xaRevPrepend(alTail(a), acc))
		} else {
			return xaAcrCollectEntryAliases(alTail(attrs), acc)
		}
	}
}

// Merge all key-value pairs from map src into map dst (tail-recursive over src keys).
func xaAcrMergeMapKeys(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		hit := xaSbGet(k, src)
		return xaAcrMergeMapKeys(
			alTail(ks),
			src,
			func() any { if (hit == nil) { return dst }; return xaSbPut(k, alTail(hit), dst) }(),
		)
	}
}

// Merge map src onto map dst, overwriting matching keys.
func xaAcrMergeMap(src any, dst any) any {
	return xaAcrMergeMapKeys(mapKeys(src), src, dst)
}

// Collect label names from stock AIR (data ...) records into a membership map.
func xaAcrCollectAirDataNames(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		return xaAcrCollectAirDataNames(alTail(items), xaSbPut(nth(0, alHead(items)), true, acc))
	}
}

// Build the complete set of stock .data and AIR (data ...) labels to prevent collisions.
// local
func xaAcrStockDataNamesFrom(items any) any {
	return xaAcrCollectAirDataNames(
		items,
		xaAirM4bCollectDataLbls(xaAirM4bRtDataOpts(nil, nil), map[any]any{}),
	)
}

// Index trusted stock symbols once and pass the same snapshot to validation and runtime lowering.
// Returns (validation-result . stock-raw), so no caller can supply a competing stock symbol set.
func xaAcrPrepareManifest(man any) any {
	stockRaw := xaAirRtFullRawAndLblMap()
	return alCons(xaAcrValidateManifestWithStock(man, stockRaw), stockRaw)
}

// Validate a standalone optional runtime manifest using the compiler's bundled stock runtime.
func xaAcrValidateManifest(man any) any {
	return alHead(xaAcrPrepareManifest(man))
}

// Index expected signature allowlist ((name ptypes rtypes) ...) into a map; fail closed on duplicates.
func xaAcrIndexExpectedSigs(xs any, seen any) any {
	if (xs == nil) {
		return xaAcrOk(seen)
	} else {
		it := alHead(xs)
		if (!(pairp(it) && alTruthy(xaAirProperListP(it)) && (xaListLen(it) == 3) && stringp(nth(0, it)))) {
			return xaAcrErr("acr-manifest: malformed expected-sigs entry")
		} else {
			nm := nth(0, it)
			if (!(xaSbGet(nm, seen) == nil)) {
				return xaAcrErr(alCat("acr-manifest: duplicate expected signature for ", nm))
			} else {
				return xaAcrIndexExpectedSigs(alTail(xs), xaSbPut(nm, alCons(nth(1, it), nth(2, it)), seen))
			}
		}
	}
}

// Scan normalized x86-64 IR instructions for (label name) [opcode 0] and (quad-label name) [opcode 47].
// Returns (cons label-map reloc-list) or (xa-acr-err ...) on duplicate label definitions.
func xaAcrScanAsmIr(insts any, lbls any, relocs any) any {
	if (insts == nil) {
		return xaAcrOk(alCons(lbls, reverse(relocs)))
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if (numberp(op) && (op == 0)) {
			nm := nth(1, ins)
			if (!stringp(nm)) {
				return xaAcrErr("acr-manifest: non-string label in IR")
			} else if (!(xaSbGet(nm, lbls) == nil)) {
				return xaAcrErr(alCat("acr-manifest: duplicate IR label ", nm))
			} else {
				return xaAcrScanAsmIr(alTail(insts), xaSbPut(nm, true, lbls), relocs)
			}
		} else if (numberp(op) && (op == 47)) {
			tgt := nth(1, ins)
			if (!stringp(tgt)) {
				return xaAcrErr("acr-manifest: non-string quad-label target in IR")
			} else {
				return xaAcrScanAsmIr(alTail(insts), lbls, alCons(tgt, relocs))
			}
		} else {
			return xaAcrScanAsmIr(alTail(insts), lbls, relocs)
		}
	}
}

// Register and validate (entry ...) aliases for one optional routine against stock and seen sets.
func xaAcrValAliases(aliases any, arity any, stockRt any, stockData any, optLbls any, seenSyms any) any {
	if (aliases == nil) {
		return xaAcrOk(alCons(optLbls, seenSyms))
	} else {
		al := alHead(aliases)
		if (!stringp(al)) {
			return xaAcrErr("acr-manifest: non-string entry alias")
		} else if (!(xaSbGet(al, stockRt) == nil)) {
			return xaAcrErr(alCat("acr-manifest: entry alias collides with stock routine ", al))
		} else if (!(xaSbGet(al, stockData) == nil)) {
			return xaAcrErr(alCat("acr-manifest: entry alias collides with stock data ", al))
		} else if (!(xaSbGet(al, seenSyms) == nil)) {
			return xaAcrErr(alCat("acr-manifest: duplicate symbol/alias ", al))
		} else {
			return xaAcrValAliases(
				alTail(aliases),
				arity,
				stockRt,
				stockData,
				xaSbPut(al, []any{al, nil, arity}, optLbls),
				xaSbPut(al, true, seenSyms),
			)
		}
	}
}

// Validate trusted Alien-S v2 (data ...) and (routine ...) forms against stock symbols and expected-sigs.
func xaAcrValRtForms(forms any, expSigs any, stockRt any, stockData any, dataRev any, rformsRev any, optSigs any, optLbls any, seenSyms any, matchedSigs any, rtPtypes any) any {
	if (forms == nil) {
		return xaAcrOk([]any{reverse(dataRev), reverse(rformsRev), optSigs, optLbls, seenSyms, matchedSigs, rtPtypes})
	} else {
		f := alHead(forms)
		if (!(pairp(f) && alTruthy(xaAirProperListP(f)))) {
			return xaAcrErr("acr-manifest: malformed form in rt-forms")
		} else {
			kw := xaAirRtKwStr(alHead(f))
			if alEqual(kw, "data") {
				dr := xaAirParseData(f)
				if alTruthy(xaAirErrP(dr)) {
					return xaAcrErr(alCat("acr-manifest: invalid data form: ", alTail(dr)))
				} else {
					drec := alTail(dr)
					dnm := nth(0, drec)
					if (!(xaSbGet(dnm, stockRt) == nil)) {
						return xaAcrErr(alCat("acr-manifest: AIR data collides with stock routine ", dnm))
					} else if (!(xaSbGet(dnm, stockData) == nil)) {
						return xaAcrErr(alCat("acr-manifest: AIR data collides with stock data ", dnm))
					} else if (!(xaSbGet(dnm, seenSyms) == nil)) {
						return xaAcrErr(alCat("acr-manifest: duplicate AIR data symbol ", dnm))
					} else {
						return xaAcrValRtForms(
							alTail(forms),
							expSigs,
							stockRt,
							stockData,
							alCons(drec, dataRev),
							rformsRev,
							optSigs,
							optLbls,
							xaSbPut(dnm, true, seenSyms),
							matchedSigs,
							rtPtypes,
						)
					}
				}
			} else if alEqual(kw, "routine") {
				hdr := xaAirRtParseRoutineHdr(f)
				nm := nth(0, hdr)
				params := nth(1, hdr)
				rets := nth(2, hdr)
				attrs := nth(3, hdr)
				ptypes := xaAcrParamTypes(params, nil)
				arity := xaListLen(ptypes)
				aliases := xaAcrCollectEntryAliases(attrs, nil)
				ehit := xaSbGet(nm, expSigs)
				if (!(xaSbGet(nm, stockRt) == nil)) {
					return xaAcrErr(alCat("acr-manifest: routine overrides stock symbol ", nm))
				} else if (!(xaSbGet(nm, stockData) == nil)) {
					return xaAcrErr(alCat("acr-manifest: routine collides with stock data ", nm))
				} else if (!(xaSbGet(nm, seenSyms) == nil)) {
					return xaAcrErr(alCat("acr-manifest: duplicate routine ", nm))
				} else if (ehit == nil) {
					return xaAcrErr(alCat("acr-manifest: routine not in signature allowlist: ", nm))
				} else if ((!(alEqual(ptypes, alHead(alTail(ehit))))) || (!(alEqual(rets, alTail(alTail(ehit)))))) {
					return xaAcrErr(alCat("acr-manifest: signature mismatch for routine ", nm))
				} else {
					optLbls1 := xaSbPut(nm, []any{nm, nil, arity}, optLbls)
					seen1 := xaSbPut(nm, true, seenSyms)
					ar := xaAcrValAliases(aliases, arity, stockRt, stockData, optLbls1, seen1)
					if (!alTruthy(xaAcrOkP(ar))) {
						return ar
					} else {
						return xaAcrValRtForms(
							alTail(forms),
							expSigs,
							stockRt,
							stockData,
							dataRev,
							alCons(f, rformsRev),
							xaSbPut(nm, rets, optSigs),
							alHead(alTail(ar)),
							alTail(alTail(ar)),
							xaSbPut(nm, true, matchedSigs),
							xaSbPut(nm, alCons(ptypes, rets), rtPtypes),
						)
					}
				}
			} else {
				return xaAcrErr(alCat("acr-manifest: unsupported form kind in rt-forms: ", kw))
			}
		}
	}
}

// Ensure every allowlisted entry in expected-sigs corresponded to an actual routine in rt-forms.
func xaAcrCheckAllSigsMatched(ks any, matched any) any {
	if (ks == nil) {
		return xaAcrOk(true)
	} else if (xaSbGet(alHead(ks), matched) == nil) {
		return xaAcrErr(alCat("acr-manifest: expected-sigs routine missing from rt-forms: ", alHead(ks)))
	} else {
		return xaAcrCheckAllSigsMatched(alTail(ks), matched)
	}
}

// Ensure no label defined in extra-asm-ir collides with any stock runtime or stock data symbol.
func xaAcrCheckAsmNoStockColl(ks any, stockRt any, stockData any) any {
	if (ks == nil) {
		return xaAcrOk(true)
	} else if (alEqual(alHead(ks), "_start") || alEqual(alHead(ks), "xa_bss_base")) {
		return xaAcrErr(alCat("acr-manifest: reserved ELF label ", alHead(ks)))
	} else if (!(xaSbGet(alHead(ks), stockRt) == nil)) {
		return xaAcrErr(alCat("acr-manifest: extra-asm-ir label collides with stock routine ", alHead(ks)))
	} else if (!(xaSbGet(alHead(ks), stockData) == nil)) {
		return xaAcrErr(alCat("acr-manifest: extra-asm-ir label collides with stock data ", alHead(ks)))
	} else {
		return xaAcrCheckAsmNoStockColl(alTail(ks), stockRt, stockData)
	}
}

// Add every assembler definition to the combined text/data namespace, not only callable roots.
func xaAcrJoinAsmNames(ks any, seen any) any {
	if (ks == nil) {
		return xaAcrOk(seen)
	} else if (!(xaSbGet(alHead(ks), seen) == nil)) {
		return xaAcrErr(alCat("acr-manifest: duplicate text/data label ", alHead(ks)))
	} else {
		return xaAcrJoinAsmNames(alTail(ks), xaSbPut(alHead(ks), true, seen))
	}
}

// Validate declared handwritten ASM roots against normalized extra-asm-ir labels and stock symbols.
func xaAcrValAsmRoots(roots any, asmLbls any, stockRt any, stockData any, optSigs any, optLbls any, seenSyms any) any {
	if (roots == nil) {
		return xaAcrOk([]any{optSigs, optLbls, seenSyms})
	} else {
		it := alHead(roots)
		if (!(pairp(it) &&
			alTruthy(xaAirProperListP(it)) &&
			(xaListLen(it) == 3) &&
			stringp(nth(0, it)) &&
			alTruthy(xaAirProperListP(nth(1, it))) &&
			alTruthy(xaAirProperListP(nth(2, it))))) {
			return xaAcrErr("acr-manifest: malformed asm-roots entry")
		} else {
			nm := nth(0, it)
			arity := xaListLen(nth(1, it))
			rets := nth(2, it)
			if (!(xaSbGet(nm, stockRt) == nil)) {
				return xaAcrErr(alCat("acr-manifest: asm root collides with stock routine ", nm))
			} else if (!(xaSbGet(nm, stockData) == nil)) {
				return xaAcrErr(alCat("acr-manifest: asm root collides with stock data ", nm))
			} else if (!(xaSbGet(nm, seenSyms) == nil)) {
				return xaAcrErr(alCat("acr-manifest: duplicate asm root ", nm))
			} else if (xaSbGet(nm, asmLbls) == nil) {
				return xaAcrErr(alCat("acr-manifest: asm root not defined in extra-asm-ir: ", nm))
			} else {
				return xaAcrValAsmRoots(
					alTail(roots),
					asmLbls,
					stockRt,
					stockData,
					xaSbPut(nm, rets, optSigs),
					xaSbPut(nm, []any{nm, nil, arity}, optLbls),
					xaSbPut(nm, true, seenSyms),
				)
			}
		}
	}
}

// Validate declared static .data labels against extra-data-ir definitions and stock symbols.
func xaAcrValDataLabels(dlbls any, irLbls any, stockRt any, stockData any, seenSyms any, declMap any) any {
	if (dlbls == nil) {
		return xaAcrOk(alCons(seenSyms, declMap))
	} else {
		nm := alHead(dlbls)
		if (!stringp(nm)) {
			return xaAcrErr("acr-manifest: non-string entry in data-labels")
		} else if (alEqual(nm, "_start") || alEqual(nm, "xa_bss_base")) {
			return xaAcrErr(alCat("acr-manifest: reserved ELF label ", nm))
		} else if (!(xaSbGet(nm, stockRt) == nil)) {
			return xaAcrErr(alCat("acr-manifest: data label collides with stock routine ", nm))
		} else if (!(xaSbGet(nm, stockData) == nil)) {
			return xaAcrErr(alCat("acr-manifest: data label collides with stock data ", nm))
		} else if (!(xaSbGet(nm, seenSyms) == nil)) {
			return xaAcrErr(alCat("acr-manifest: duplicate data label ", nm))
		} else if (xaSbGet(nm, irLbls) == nil) {
			return xaAcrErr(alCat("acr-manifest: declared data label missing from extra-data-ir: ", nm))
		} else {
			return xaAcrValDataLabels(
				alTail(dlbls),
				irLbls,
				stockRt,
				stockData,
				xaSbPut(nm, true, seenSyms),
				xaSbPut(nm, true, declMap),
			)
		}
	}
}

// Ensure every (label ...) emitted in extra-data-ir is explicitly listed in data-labels.
func xaAcrCheckNoUndeclaredDataLbls(ks any, declMap any) any {
	if (ks == nil) {
		return xaAcrOk(true)
	} else if (xaSbGet(alHead(ks), declMap) == nil) {
		return xaAcrErr(alCat("acr-manifest: undeclared label in extra-data-ir: ", alHead(ks)))
	} else {
		return xaAcrCheckNoUndeclaredDataLbls(alTail(ks), declMap)
	}
}

// Build a membership map of declared relocation targets and verify each resolves to a known optional symbol.
func xaAcrValRelocTargets(targets any, knownSyms any, acc any) any {
	if (targets == nil) {
		return xaAcrOk(acc)
	} else {
		tgt := alHead(targets)
		if (!stringp(tgt)) {
			return xaAcrErr("acr-manifest: non-string relocation target")
		} else if (xaSbGet(tgt, knownSyms) == nil) {
			return xaAcrErr(alCat("acr-manifest: unresolved relocation target ", tgt))
		} else {
			return xaAcrValRelocTargets(alTail(targets), knownSyms, xaSbPut(tgt, true, acc))
		}
	}
}

// Ensure every (quad-label ...) found in extra-data-ir is declared in reloc-targets and resolves.
func xaAcrCheckIrRelocs(irRelocs any, declRelocs any, knownSyms any) any {
	if (irRelocs == nil) {
		return xaAcrOk(true)
	} else {
		tgt := alHead(irRelocs)
		if (xaSbGet(tgt, declRelocs) == nil) {
			return xaAcrErr(alCat("acr-manifest: undeclared quad-label relocation in extra-data-ir: ", tgt))
		} else if (xaSbGet(tgt, knownSyms) == nil) {
			return xaAcrErr(alCat("acr-manifest: unresolved quad-label target in extra-data-ir: ", tgt))
		} else {
			return xaAcrCheckIrRelocs(alTail(irRelocs), declRelocs, knownSyms)
		}
	}
}

// Validate bridge-map entries ((user-fn rt-target arity) ...) against optional routines only.
func xaAcrValBridgeMap(bmap any, rtPtypes any, seenUsers any) any {
	if (bmap == nil) {
		return xaAcrOk(seenUsers)
	} else {
		it := alHead(bmap)
		if (!(pairp(it) &&
			alTruthy(xaAirProperListP(it)) &&
			(xaListLen(it) == 3) &&
			stringp(nth(0, it)) &&
			stringp(nth(1, it)) &&
			numberp(nth(2, it)))) {
			return xaAcrErr("acr-manifest: malformed bridge-map entry")
		} else {
			ufn := nth(0, it)
			rtgt := nth(1, it)
			arity := nth(2, it)
			rhit := xaSbGet(rtgt, rtPtypes)
			if (!(xaSbGet(ufn, seenUsers) == nil)) {
				return xaAcrErr(alCat("acr-manifest: duplicate bridge user function ", ufn))
			} else if (rhit == nil) {
				return xaAcrErr(alCat("acr-manifest: bridge target is not an optional routine: ", rtgt))
			} else if (!(xaListLen(alHead(alTail(rhit))) == arity)) {
				return xaAcrErr(alCat("acr-manifest: bridge arity mismatch for ", ufn))
			} else if (!alTruthy(xaAcrAllValTypesP(alHead(alTail(rhit))))) {
				return xaAcrErr(alCat("acr-manifest: bridge target must take val parameters: ", rtgt))
			} else if (!(alEqual(alTail(alTail(rhit)), []any{"val"}))) {
				return xaAcrErr(alCat("acr-manifest: bridge target must return (val): ", rtgt))
			} else {
				return xaAcrValBridgeMap(alTail(bmap), rtPtypes, xaSbPut(ufn, it, seenUsers))
			}
		}
	}
}

// Validate against stock labels and data indexed from the compiler's own bundled runtime.
// local
func xaAcrValidateManifestWithStock(man any, stockRaw any) any {
	if (!(pairp(man) &&
		alTruthy(xaAirProperListP(man)) &&
		(xaListLen(man) == 9) &&
		stringp(xaAcrManName(man)))) {
		return xaAcrErr("acr-manifest: malformed manifest record")
	} else {
		esr := xaAcrIndexExpectedSigs(xaAcrManExpectedSigs(man), map[any]any{})
		if (!alTruthy(xaAcrOkP(esr))) {
			return esr
		} else {
			expSigs := alTail(esr)
			stockRt := xaSbPut("_start", true, xaSbPut("xa_bss_base", true, nth(3, stockRaw)))
			stockData := xaAcrStockDataNamesFrom(nth(0, stockRaw))
			rtr := xaAcrValRtForms(
				xaAcrManRtForms(man),
				expSigs,
				stockRt,
				stockData,
				nil,
				nil,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
			)
			if (!alTruthy(xaAcrOkP(rtr))) {
				return rtr
			} else {
				rtv := alTail(rtr)
				optData := nth(0, rtv)
				optRforms := nth(1, rtv)
				optSigs0 := nth(2, rtv)
				optLbls0 := nth(3, rtv)
				seen0 := nth(4, rtv)
				matchedSigs := nth(5, rtv)
				rtPtypes := nth(6, rtv)
				msr := xaAcrCheckAllSigsMatched(mapKeys(expSigs), matchedSigs)
				if (!alTruthy(xaAcrOkP(msr))) {
					return msr
				} else {
					asmNorm := xaNormInsts(xaAcrManExtraAsmIr(man))
					asr := xaAcrScanAsmIr(asmNorm, map[any]any{}, nil)
					if (!alTruthy(xaAcrOkP(asr))) {
						return asr
					} else {
						asmLbls := alHead(alTail(asr))
						asmNames := mapKeys(asmLbls)
						acr := xaAcrCheckAsmNoStockColl(asmNames, stockRt, stockData)
						asj := xaAcrJoinAsmNames(asmNames, seen0)
						if (!(alTruthy(xaAcrOkP(acr)) && alTruthy(xaAcrOkP(asj)) && (alTail(alTail(asr)) == nil))) {
							if (!alTruthy(xaAcrOkP(acr))) {
								return acr
							} else if (!alTruthy(xaAcrOkP(asj))) {
								return asj
							} else {
								return xaAcrErr("acr-manifest: quad-label outside data")
							}
						} else {
							arr := xaAcrValAsmRoots(xaAcrManAsmRoots(man), asmLbls, stockRt, stockData, optSigs0, optLbls0, seen0)
							if (!alTruthy(xaAcrOkP(arr))) {
								return arr
							} else {
								arv := alTail(arr)
								optSigs := nth(0, arv)
								optLbls := nth(1, arv)
								seen1 := alTail(asj)
								dataNorm := xaNormInsts(xaAcrManExtraDataIr(man))
								dsr := xaAcrScanAsmIr(dataNorm, map[any]any{}, nil)
								if (!alTruthy(xaAcrOkP(dsr))) {
									return dsr
								} else {
									irDlbls := alHead(alTail(dsr))
									irRelocs := alTail(alTail(dsr))
									dlr := xaAcrValDataLabels(xaAcrManDataLabels(man), irDlbls, stockRt, stockData, seen1, map[any]any{})
									if (!alTruthy(xaAcrOkP(dlr))) {
										return dlr
									} else {
										seen2 := alHead(alTail(dlr))
										declDlbls := alTail(alTail(dlr))
										udr := xaAcrCheckNoUndeclaredDataLbls(mapKeys(irDlbls), declDlbls)
										if (!alTruthy(xaAcrOkP(udr))) {
											return udr
										} else {
											rtr2 := xaAcrValRelocTargets(xaAcrManRelocTargets(man), seen2, map[any]any{})
											if (!alTruthy(xaAcrOkP(rtr2))) {
												return rtr2
											} else {
												irr := xaAcrCheckIrRelocs(irRelocs, alTail(rtr2), seen2)
												if (!alTruthy(xaAcrOkP(irr))) {
													return irr
												} else {
													bmr := xaAcrValBridgeMap(xaAcrManBridgeMap(man), rtPtypes, map[any]any{})
													if (!alTruthy(xaAcrOkP(bmr))) {
														return bmr
													} else {
														return xaAcrOk([]any{optData, optRforms, optSigs, optLbls, asmNorm, dataNorm, alTail(bmr)})
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

// Index handwritten ASM root signatures into a map (name -> root-entry) for O(1) call-site lookup.
func xaAcrIndexAsmRoots(roots any, acc any) any {
	if (roots == nil) {
		return acc
	} else {
		return xaAcrIndexAsmRoots(alTail(roots), xaSbPut(alHead(alHead(roots)), alHead(roots), acc))
	}
}

// Check explicit native ABI argument types, including the exact count.
// local
func xaAcrAsmArgsMatch(args any, types any, table any) any {
	if (args == nil) {
		return (types == nil)
	} else if (types == nil) {
		return nil
	} else if alEqual(xaAirVOpType(alHead(args), table), alHead(types)) {
		return xaAcrAsmArgsMatch(alTail(args), alTail(types), table)
	} else {
		return nil
	}
}

// AIR's built-in verifier does not enforce handwritten call.rt signatures.
// local
func xaAcrAsmSignatureOk(args any, rets any, table any, rootsM any) any {
	root := xaSbGetVal(xaAirVCalleeName(args), rootsM)
	return alOr(
		(root == nil),
		func() any {
			return alAnd(
				alEqual(nth(2, root), rets),
				func() any {
					return xaAcrAsmArgsMatch(alTail(args), nth(1, root), table)
				},
			)
		},
	)
}

// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
func xaAcrCheckAsmInsts(is any, i any, n any, table any, rootsM any, pfx any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(is, i)
		op := xaAirInstOp(ins)
		if (alTruthy(xaAirVAnyCallOpP(op)) &&
			(!(alTruthy(xaAcrAsmSignatureOk(xaAirInstArgs(ins), xaAcrParamTypes(xaAirInstDsts(ins), nil), table, rootsM))))) {
			panic(alCat(pfx, alCat(": ASM call signature mismatch: ", xaAirVCalleeName(xaAirInstArgs(ins)))))
		} else {
			return xaAcrCheckAsmInsts(is, alWrap((i + 1)), n, table, rootsM, pfx)
		}
	}
}

// Tail calls use the enclosing ABI return type instead of lowered destinations.
// local
func xaAcrCheckAsmBlocks(bs any, i any, n any, table any, rets any, rootsM any, pfx any) any {
	if (i >= n) {
		return true
	} else {
		b := xaAirVBlkAt(bs, i)
		is := xaAirBlkInsts(b)
		term := xaAirBlkTerm(b)
		op := xaAirTermOp(term)
		xaAcrCheckAsmInsts(is, 0, xaAirVNinsts(is), table, rootsM, pfx)
		if ((alEqual(op, "tailcall.rt") || alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) &&
			(!(alTruthy(xaAcrAsmSignatureOk(xaAirTermArgs(term), rets, table, rootsM))))) {
			panic(alCat(pfx, alCat(": ASM tailcall signature mismatch: ", xaAirVCalleeName(xaAirTermArgs(term)))))
		} else {
			return xaAcrCheckAsmBlocks(bs, alWrap((i + 1)), n, table, rets, rootsM, pfx)
		}
	}
}

// Walk every lowered optional routine against the indexed handwritten ASM root map with error prefix pfx.
func xaAcrCheckAsmCallsM(fs any, rootsM any, pfx any) any {
	if (fs == nil) {
		return true
	} else {
		f := alHead(fs)
		bs := xaAirFnBlocks(f)
		xaAcrCheckAsmBlocks(bs, 0, xaAirVNblks(bs), xaAirFnValtbl(f), xaAirFnRets(f), rootsM, pfx)
		return xaAcrCheckAsmCallsM(alTail(fs), rootsM, pfx)
	}
}

// Check all handwritten call boundaries before emitting native code.
func xaAcrCheckAsmCalls(fs any, roots any) any {
	return xaAcrCheckAsmCallsM(fs, xaAcrIndexAsmRoots(roots, map[any]any{}), "acr-adapter")
}

// Match one normalized 6-instruction xa-rt-data-bclo record at the head of xs; returns (list clbl flbl tail) or nil.
// local
func xaAcrDataBcloAtP(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil) || (alTail(alTail(xs)) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		xs1 := alTail(xs)
		i1 := alHead(xs1)
		xs2 := alTail(xs1)
		i2 := alHead(xs2)
		xs3 := alTail(xs2)
		if (pairp(i0) &&
			(alHead(i0) == 0) &&
			stringp(nth(1, i0)) &&
			pairp(i1) &&
			(alHead(i1) == 46) &&
			alEqual(nth(1, i1), 10272) &&
			pairp(i2) &&
			(alHead(i2) == 47) &&
			stringp(nth(1, i2)) &&
			pairp(xs3) &&
			pairp(alTail(xs3)) &&
			pairp(alTail(alTail(xs3)))) {
			i3 := alHead(xs3)
			xs4 := alTail(xs3)
			i4 := alHead(xs4)
			xs5 := alTail(xs4)
			i5 := alHead(xs5)
			if (pairp(i3) &&
				(alHead(i3) == 46) &&
				pairp(i4) &&
				(alHead(i4) == 46) &&
				alEqual(nth(1, i4), 0) &&
				pairp(i5) &&
				(alHead(i5) == 46) &&
				alEqual(nth(1, i5), 7)) {
				return []any{nth(1, i0), nth(1, i2), alTail(xs5)}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Scan normalized static .data IR into (cons bclo-target-map non-bclo-relocs) for optional runtime shaking.
// local
func xaAcrScanDataBclos(xs any, bcloM any, extraRelocs any) any {
	if (xs == nil) {
		return alCons(bcloM, extraRelocs)
	} else {
		hit := xaAcrDataBcloAtP(xs)
		if (!(hit == nil)) {
			return xaAcrScanDataBclos(nth(2, hit), xaSbPut(nth(0, hit), nth(1, hit), bcloM), extraRelocs)
		} else {
			ins := alHead(xs)
			return xaAcrScanDataBclos(
				alTail(xs),
				bcloM,
				func() any { if (pairp(ins) && (alHead(ins) == 47) && stringp(nth(1, ins))) { return alCons(nth(1, ins), extraRelocs) }; return extraRelocs }(),
			)
		}
	}
}

// Keep all non-bclo static .data items and only bclo records whose target routine survived tree-shaking.
// local
func xaAcrShakeDataNorm(xs any, visited any, aliasM0 any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		hit := xaAcrDataBcloAtP(xs)
		if (!(hit == nil)) {
			flbl := nth(1, hit)
			canon := xaSbGetVal(flbl, aliasM0)
			keep := alOr((canon == nil), func() any { return xaSbHasP(canon, visited) })
			if alTruthy(keep) {
				xs1 := alTail(xs)
				xs2 := alTail(xs1)
				xs3 := alTail(xs2)
				xs4 := alTail(xs3)
				xs5 := alTail(xs4)
				return xaAcrShakeDataNorm(
					nth(2, hit),
					visited,
					aliasM0,
					alCons(alHead(xs5), alCons(alHead(xs4), alCons(alHead(xs3), alCons(alHead(xs2), alCons(alHead(xs1), alCons(alHead(xs), acc)))))),
				)
			} else {
				return xaAcrShakeDataNorm(nth(2, hit), visited, aliasM0, acc)
			}
		} else {
			return xaAcrShakeDataNorm(alTail(xs), visited, aliasM0, alCons(alHead(xs), acc))
		}
	}
}

// Map each bclo label clbl in bclo-m to the canonical optional routine name of its target flbl.
// local
func xaAcrAddBcloAliases(ks any, bcloM any, aliasM0 any, aliasM any) any {
	if (ks == nil) {
		return aliasM
	} else {
		clbl := alHead(ks)
		flbl := xaSbGetVal(clbl, bcloM)
		canon := func() any { if stringp(flbl) { return xaSbGetVal(flbl, aliasM0) }; return nil }()
		return xaAcrAddBcloAliases(
			alTail(ks),
			bcloM,
			aliasM0,
			func() any { if (canon == nil) { return aliasM }; return xaSbPut(clbl, canon, aliasM) }(),
		)
	}
}

// Map every fn-lbl-map key (e.g. __acr_b_*) whose target routine is in alias-m0 to that canonical routine name.
// local
func xaAcrAddFnlblAliases(ks any, fnLblMap any, aliasM0 any, aliasM any) any {
	if (ks == nil) {
		return aliasM
	} else {
		k := alHead(ks)
		ent := xaSbGetVal(k, fnLblMap)
		rtgt := func() any { if pairp(ent) { return nth(0, ent) }; return nil }()
		canon := func() any { if stringp(rtgt) { return xaSbGetVal(rtgt, aliasM0) }; return nil }()
		return xaAcrAddFnlblAliases(
			alTail(ks),
			fnLblMap,
			aliasM0,
			func() any { if (canon == nil) { return aliasM }; return xaSbPut(k, canon, aliasM) }(),
		)
	}
}

// Collect all string label references from normalized x86-64 handwritten ASM IR (jcc, jmp, call, rip-rel, quad-label).
func xaAcrScanX64AsmRefs(insts any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		if ((op == 5) || (op == 15) || (op == 16)) {
			t2 := nth(2, ins)
			return xaAcrScanX64AsmRefs(
				alTail(insts),
				func() any { if stringp(t2) { return alCons(t2, acc) }; return acc }(),
			)
		} else if ((op == 7) || (op == 9) || (op == 17) || (op == 47)) {
			t1 := nth(1, ins)
			return xaAcrScanX64AsmRefs(
				alTail(insts),
				func() any { if stringp(t1) { return alCons(t1, acc) }; return acc }(),
			)
		} else {
			return xaAcrScanX64AsmRefs(alTail(insts), acc)
		}
	}
}

// Collect all string label references from AArch64 handwritten ASM IR (branches, calls, adr, reloc words).
func xaAcrScanA64AsmRefs(insts any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if (alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("u64-lbl")) ||
			alEq(op, alSym("addr"))) {
			t1 := nth(1, ins)
			return xaAcrScanA64AsmRefs(
				alTail(insts),
				func() any { if stringp(t1) { return alCons(t1, acc) }; return acc }(),
			)
		} else if (alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("adr-lbl")) ||
			alEq(op, alSym("adr-lbl-add")) ||
			alEq(op, alSym("adr-ldr-x"))) {
			t2 := nth(2, ins)
			return xaAcrScanA64AsmRefs(
				alTail(insts),
				func() any { if stringp(t2) { return alCons(t2, acc) }; return acc }(),
			)
		} else if (alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far")) ||
			alEq(op, alSym("adr-str-x"))) {
			t3 := nth(3, ins)
			return xaAcrScanA64AsmRefs(
				alTail(insts),
				func() any { if stringp(t3) { return alCons(t3, acc) }; return acc }(),
			)
		} else {
			return xaAcrScanA64AsmRefs(alTail(insts), acc)
		}
	}
}

// Preserve the original ISA/PAL impl chain, adding only the disabled ACR feature arms.
// stash-mode: 'open (object/--lib), 'none (closed binary with no recv-match), or 'tracked (closed binary with recv-match).
// local
func xaAcrFeatureTarget(target any, nodeP any, reactorP any, stashMode any) any {
	if (alTruthy(nodeP) && alTruthy(reactorP) && alEq(stashMode, alSym("tracked"))) {
		return target
	} else {
		td := func() any { if stringp(target) { return xaTgtLookup(target) }; return target }()
		chain := xaAirRtTargetChain(target)
		r0 := func() any {
			if alEq(stashMode, alSym("none")) {
				return alCons("acr-no-recv-stash", chain)
			} else if alEq(stashMode, alSym("open")) {
				return alCons("acr-open-stash", chain)
			} else {
				return chain
			}
		}()
		r := func() any { if alTruthy(reactorP) { return r0 }; return alCons("acr-no-reactor", r0) }()
		return []any{
			nth(0, td),
			nth(1, td),
			nth(2, td),
			nth(3, td),
			nth(4, td),
			nth(5, td),
			nth(6, td),
			func() any { if alTruthy(nodeP) { return r }; return alCons("acr-no-node", r) }(),
		}
	}
}

// Detect any visited routine from the reactor manifest, including UDP, Unix, signals and probe hooks.
// local
func xaAcrReachedReactorP(sigs any, visited any) any {
	return alAnd(
		pairp(sigs),
		func() any {
			return alOr(
				xaSbHasP(alHead(alHead(sigs)), visited),
				func() any {
					return xaAcrReachedReactorP(alTail(sigs), visited)
				},
			)
		},
	)
}

// Stock node builtin labels may also be roots (e.g. address-taken aliases).
// local
func xaAcrStockNodeRefP(refs any) any {
	return alAnd(
		pairp(refs),
		func() any {
			return alOr(
				alEqual(alHead(refs), "rt_b_node_listen"),
				func() any {
					return alOr(
						alEqual(alHead(refs), "rt_b_node_connect"),
						func() any {
							return alOr(
								alEqual(alHead(refs), "rt_clo_node_listen"),
								func() any {
									return alOr(
										alEqual(alHead(refs), "rt_clo_node_connect"),
										func() any {
											return xaAcrStockNodeRefP(alTail(refs))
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

// Return true iff refs contains string name nm.
func xaAcrRefsHasP(nm any, refs any) any {
	return alAnd(
		pairp(refs),
		func() any {
			return alOr(alEqual(alHead(refs), nm), func() any { return xaAcrRefsHasP(nm, alTail(refs)) })
		},
	)
}

// Remove stock rt_b_recv_stash_{put,take} from refs when a closed ACR executable links its own TC+122968 wrappers.
func xaAcrDropStashRefs(refs any, acc any) any {
	if (refs == nil) {
		return reverse(acc)
	} else {
		x := alHead(refs)
		return xaAcrDropStashRefs(
			alTail(refs),
			func() any { if (alEqual(x, "rt_b_recv_stash_put") || alEqual(x, "rt_b_recv_stash_take")) { return acc }; return alCons(x, acc) }(),
		)
	}
}

// Add rt_acr_recv_stash_{put,take} to optional roots whenever user code references stock rt_b_recv_stash_{put,take}.
func xaAcrAddStashOptRefs(uRefs any, optRefs any) any {
	r1 := func() any { if alTruthy(xaAcrRefsHasP("rt_b_recv_stash_put", uRefs)) { return alCons("rt_acr_recv_stash_put", optRefs) }; return optRefs }()
	if alTruthy(xaAcrRefsHasP("rt_b_recv_stash_take", uRefs)) {
		return alCons("rt_acr_recv_stash_take", r1)
	} else {
		return r1
	}
}

// Recognize any node routine or remote registration endpoint, even without a node builtin root.
// local
func xaAcrReachedNodeP(names any) any {
	return alAnd(
		pairp(names),
		func() any {
			return alOr(
				xaAcrPStartsWithP(alHead(names), "rt_acr_node_"),
				func() any {
					return alOr(
						alEqual(alHead(names), "rt_acr_rmon_add"),
						func() any {
							return alOr(
								alEqual(alHead(names), "rt_acr_rwatch_attach"),
								func() any {
									return xaAcrReachedNodeP(alTail(names))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Probe the closed call graph without passive scheduler/actor hooks. Re-enable features reached by any
// independent root, then rescan for their newly exposed dependencies. Each feature can only be added.
// local
func xaAcrFeatureReach(roots any, aliases any, bodies any, target any, nodeP any, reactorP any, stashMode any) any {
	td := xaAcrFeatureTarget(target, nodeP, reactorP, stashMode)
	seen := xaAirRtRawWorklist(roots, map[any]any{}, aliases, bodies, td, map[any]any{})
	node1 := alOr(nodeP, func() any { return xaAcrReachedNodeP(mapKeys(seen)) })
	reactor1 := alOr(
		reactorP,
		func() any {
			return alOr(node1, func() any { return xaAcrReachedReactorP(xaAcrReactorExpectedSigs(), seen) })
		},
	)
	if (alEqual(node1, nodeP) && alEqual(reactor1, reactorP)) {
		return alCons(seen, td)
	} else {
		return xaAcrFeatureReach(roots, aliases, bodies, target, node1, reactor1, stashMode)
	}
}

// Index reactor syscall stubs as graph leaves, so unused assembly does not escape AIR pruning.
// local
func xaAcrReactorAsmLeaves(roots any, m any) any {
	if (roots == nil) {
		return m
	} else {
		nm := alHead(alHead(roots))
		return xaAcrReactorAsmLeaves(alTail(roots), xaSbPut(nm, nm, m))
	}
}

// Add the optional reactor syscall labels to the assembly leaf map.
// local
func xaAcrOptionalAsmLeaves(m any) any {
	return xaAcrReactorAsmLeaves(xaAcrReactorAsmRoots(true), m)
}

// Omit unreferenced syscall stub bodies. The x86-64 sigreturn failure label is local to its stub.
// local
func xaAcrPruneAsmLeaves(ir any, lblOp any, leaves any, visited any, keep any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else {
		ins := alHead(ir)
		label := func() any { if alEqual(alHead(ins), lblOp) { return nth(1, ins) }; return nil }()
		keep1 := func() any {
			if ((label == nil) || alEqual(label, "rt_acr_signal_return_failed")) {
				return keep
			} else if alTruthy(xaSbHasP(label, leaves)) {
				return xaSbHasP(label, visited)
			} else {
				return true
			}
		}()
		return xaAcrPruneAsmLeaves(
			alTail(ir),
			lblOp,
			leaves,
			visited,
			keep1,
			func() any { if alTruthy(keep1) { return alCons(ins, acc) }; return acc }(),
		)
	}
}

// Closed ELF images retain only reachable optional syscall stubs.
func xaAcrShakeAsm(ir any, lblOp any, shaken any) any {
	return xaAcrPruneAsmLeaves(ir, lblOp, xaAcrOptionalAsmLeaves(map[any]any{}), nth(2, shaken), true, nil)
}

// Pre-shake optional ACR routines and builtin closure records from lowered AIR, ASM and relocations.
// Return (kept-rforms kept-data-norm visited optional-target); stock lowering keeps its original target.
func xaAcrShakeOptBundle(optRforms any, dataNorm any, asmRefs any, userRefs any, fnLblMap any, target any) any {
	ds := xaAcrScanDataBclos(dataNorm, map[any]any{}, nil)
	bcloM := alHead(ds)
	extraRelocs := alTail(ds)
	maps := xaAirRtRawBuildMapsAndLbls(
		optRforms,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		nil,
		map[any]any{},
	)
	bodyM := nth(0, maps)
	aliasM0 := nth(1, maps)
	aliasM1 := xaAcrAddBcloAliases(mapKeys(bcloM), bcloM, aliasM0, aliasM0)
	aliasM := xaAcrOptionalAsmLeaves(xaAcrAddFnlblAliases(mapKeys(fnLblMap), fnLblMap, aliasM0, aliasM1))
	wl0 := xaRevPrepend(asmRefs, xaRevPrepend(extraRelocs, userRefs))
	nodeP := alOr(pairp(target), func() any { return xaAcrStockNodeRefP(wl0) })
	stashMode := func() any {
		if pairp(target) {
			return alSym("open")
		} else if (alTruthy(xaAcrRefsHasP("rt_b_recv_stash_put", wl0)) ||
			alTruthy(xaAcrRefsHasP("rt_b_recv_stash_take", wl0))) {
			return alSym("tracked")
		} else {
			return alSym("none")
		}
	}()
	reach := xaAcrFeatureReach(wl0, aliasM, bodyM, target, nodeP, nodeP, stashMode)
	visited := alHead(reach)
	keptRforms := xaAirRtRawFilterForms(optRforms, visited, nil)
	keptData := xaAcrShakeDataNorm(dataNorm, visited, aliasM0, nil)
	return []any{keptRforms, keptData, visited, alTail(reach)}
}

// Handwritten x86-64 leaf stub rt_acr_probe_stub(a: i64 in rdi, b: i64 in rsi) -> (a * 3) + b + 7.
func xaAcrP0StubIr() any {
	return reverse(
		xaAsm(
			nil,
			label("rt_acr_probe_stub"),
			movRr(0, 7),
			addRr(0, 7),
			addRr(0, 7),
			addRr(0, 6),
			addRi(0, 7),
			ret(),
		),
	)
}

// Private P0 static .data IR with scalar word, mutable state, data-to-data relocs, and data-to-code reloc.
func xaAcrP0DataIr() any {
	return reverse(
		xaAsm(
			nil,
			align8(),
			label("acr_probe_magic"),
			quadData(322420463),
			label("acr_probe_state"),
			quadData(100),
			label("acr_probe_table"),
			quadLabel("acr_probe_magic"),
			quadLabel("acr_probe_state"),
			quadLabel("rt_acr_probe_stub"),
		),
	)
}

// Trusted bundled Alien-S v2 P0 fixture forms proving live lowering, AIR data, static relocs, and ASM dispatch.
func xaAcrP0RtForms() any {
	return []any{
		[]any{alSym("data"), "acr_d_probe_bytes", "raw", []any{66, 69, 65, 77, 48}},
		[]any{
			alSym("routine"),
			"rt_acr_probe_helper",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("sym-addr"), "acr_probe_table"}},
					[]any{
						alSym("magic_p"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tbl")}, 0},
					},
					[]any{
						alSym("state_p"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tbl")}, 8},
					},
					[]any{
						alSym("stub_p"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tbl")}, 16},
					},
					[]any{alSym("stub_sym"), alSym("i64"), []any{alSym("sym-addr"), "rt_acr_probe_stub"}},
					[]any{
						alSym("magic"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("magic_p")}, 0},
					},
					[]any{
						alSym("old_s"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("state_p")}, 0},
					},
					[]any{
						alSym("bp"),
						alSym("i64"),
						[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_probe_bytes"}},
					},
					[]any{
						alSym("b0"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
						},
					},
					[]any{
						alSym("b4"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("bp")}, 4},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("magic"), 322420463},
						[]any{alSym("!="), alSym("stub_p"), alSym("stub_sym")},
						[]any{alSym("!="), alSym("b0"), 66},
						[]any{alSym("!="), alSym("b4"), 48},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("state_p")},
					0,
					[]any{alSym("+"), alSym("old_s"), alSym("x")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("stub_res"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_probe_stub", alSym("x"), alSym("old_s")},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("+"), []any{alSym("+"), alSym("stub_res"), alSym("old_s")}, alSym("x")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_probe_entry",
			[]any{[]any{alSym("arg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), []any{alSym("entry"), "rt_acr_probe_alias"}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("raw_x"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("arg")}, 3},
					},
					[]any{alSym("res"), alSym("i64"), []any{alSym("call"), "rt_acr_probe_helper", alSym("raw_x")}},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("res"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_probe_read_state",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sp"), alSym("i64"), []any{alSym("sym-addr"), "acr_probe_state"}},
					[]any{
						alSym("v"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("v"), 3}}},
			},
		},
	}
}

// Exact-signature allowlist matching xa-acr-p0-rt-forms.
func xaAcrP0ExpectedSigs() any {
	return []any{
		[]any{"rt_acr_probe_helper", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_probe_entry", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_probe_read_state", nil, []any{"val"}},
	}
}

// Construct the checked P0 synthetic fixture manifest.
func xaAcrP0Manifest() any {
	return xaAcrMkManifest(
		"xa_acr_p0_probe",
		xaAcrP0RtForms(),
		xaAcrP0ExpectedSigs(),
		[]any{
			[]any{"acr-probe-step", "rt_acr_probe_entry", 1},
			[]any{"acr-probe-state", "rt_acr_probe_read_state", 0},
		},
		xaAcrP0StubIr(),
		[]any{[]any{"rt_acr_probe_stub", []any{"i64", "i64"}, []any{"i64"}}},
		xaAcrP0DataIr(),
		[]any{"acr_probe_magic", "acr_probe_state", "acr_probe_table"},
		[]any{"acr_probe_magic", "acr_probe_state", "rt_acr_probe_stub"},
	)
}

// True iff f is exactly lib/acr_qos.aln's compile-time stamp `(def- qos-build-flag-p () -> bool nil)`;
// a same-named definition with any other shape (another body, params, or return type) is left alone.
// local
func xaAcrRtQosFlagDefP(f any) any {
	return (alEqual(f, []any{alSym("def-"), alSym("qos-build-flag-p"), nil, alSym("->"), alSym("bool"), nil}) ||
		alEqual(f, []any{alSym("defun-local"), alSym("qos-build-flag-p"), nil, alSym("->"), alSym("bool"), nil}))
}

// True iff f is the module-flattened top-level form of lib/acr_qos.aln's compile-time stamp
// (produced when Tier-1 macro caching or `--expand-macros` lowers `(module acr_qos ...)` ahead of codegen).
// local
func xaAcrRtQosFlatFlagDefP(f any) any {
	return (alEqual(f, []any{
			alSym("defun-local"),
			alSym("acr_qos/qos-build-flag-p"),
			nil,
			alSym("->"),
			alSym("bool"),
			nil,
		}) ||
		alEqual(f, []any{alSym("def-"), alSym("acr_qos/qos-build-flag-p"), nil, alSym("->"), alSym("bool"), nil}))
}

// Replace the stamp definition inside one module body; returns (cons hit-count new-body).
// local
func xaAcrRtQosStampBody(body any, acc any, hits any) any {
	if (body == nil) {
		return alCons(hits, reverse(acc))
	} else if alTruthy(xaAcrRtQosFlagDefP(alHead(body))) {
		return xaAcrRtQosStampBody(
			alTail(body),
			alCons([]any{alHead(alHead(body)), alSym("qos-build-flag-p"), nil, alSym("->"), alSym("bool"), true}, acc),
			(hits + 1),
		)
	} else {
		return xaAcrRtQosStampBody(alTail(body), alCons(alHead(body), acc), hits)
	}
}

// True iff f is the `(module acr_qos ...)` form.
// local
func xaAcrRtQosModuleP(f any) any {
	return (pairp(f) &&
		alEq(alHead(f), alSym("module")) &&
		pairp(alTail(f)) &&
		alEq(nth(1, f), alSym("acr_qos")))
}

// Walk top-level forms, stamping the flag inside `(module acr_qos ...)` or its flattened top-level lowering;
// returns (cons hit-count forms).
// local
func xaAcrRtQosStampLoop(forms any, acc any, hits any) any {
	if (forms == nil) {
		return alCons(hits, reverse(acc))
	} else {
		f := alHead(forms)
		if alTruthy(xaAcrRtQosModuleP(f)) {
			r := xaAcrRtQosStampBody(alTail(alTail(f)), nil, 0)
			return xaAcrRtQosStampLoop(
				alTail(forms),
				alCons(alCons(alSym("module"), alCons(alSym("acr_qos"), alTail(r))), acc),
				(hits + alHead(r)),
			)
		} else if alTruthy(xaAcrRtQosFlatFlagDefP(f)) {
			return xaAcrRtQosStampLoop(
				alTail(forms),
				alCons([]any{alHead(f), alSym("acr_qos/qos-build-flag-p"), nil, alSym("->"), alSym("bool"), true}, acc),
				(hits + 1),
			)
		} else {
			return xaAcrRtQosStampLoop(alTail(forms), alCons(f, acc), hits)
		}
	}
}

// Stamp `--acr-rt-qos` into user forms: lib/acr_qos.aln's `qos-build-flag-p` becomes t. Programs
// that do not import acr_qos compile byte-identically to the stock ACR entry.
func xaAcrRtQosStampForms(forms any) any {
	return alTail(xaAcrRtQosStampLoop(forms, nil, 0))
}

// `--acr-rt-qos` variant of xa-acr-compile-elf-packed (x86-64, -O1, preemptive).
// !caps: (!jit !io !try)
func xaAcrCompileElfRtQosPacked(forms any) any {
	return xaAcrCompileElfPacked(xaAcrRtQosStampForms(forms))
}

// `--acr-rt-qos` variant of xa-acr-compile-elf-o2-packed (x86-64, -O2, preemptive).
// !caps: (!jit !io !try)
func xaAcrCompileElfO2RtQosPacked(forms any) any {
	return xaAcrCompileElfO2Packed(xaAcrRtQosStampForms(forms))
}

// `--acr-rt-qos` variant of xa-acr-compile-elf-coop-packed (x86-64, -O1, cooperative).
// !caps: (!jit !io !try)
func xaAcrCompileElfCoopRtQosPacked(forms any) any {
	return xaAcrCompileElfCoopPacked(xaAcrRtQosStampForms(forms))
}

// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-packed (AArch64, -O1, preemptive).
// !caps: (!jit !io !try)
func xaAcrCompileA64ElfRtQosPacked(forms any) any {
	return xaAcrCompileA64ElfPacked(xaAcrRtQosStampForms(forms))
}

// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-o2-packed (AArch64, -O2, preemptive).
// !caps: (!jit !io !try)
func xaAcrCompileA64ElfO2RtQosPacked(forms any) any {
	return xaAcrCompileA64ElfO2Packed(xaAcrRtQosStampForms(forms))
}

// `--acr-rt-qos` variant of xa-acr-compile-a64-elf-coop-packed (AArch64, -O1, cooperative).
// !caps: (!jit !io !try)
func xaAcrCompileA64ElfCoopRtQosPacked(forms any) any {
	return xaAcrCompileA64ElfCoopPacked(xaAcrRtQosStampForms(forms))
}

// Run xa-acr-verify-post-ra-cfg-norm with explicit TC-addressing mode r15-p and assert acr-cfg fails closed.
// local
// !caps: !try
func xaAcrStExpectCfgErrMode(label any, fnName any, ir any, r15P any) any {
	r := xaTry(
		func() any {
			return xaAcrVerifyPostRaCfgNorm(fnName, xaNormInsts(ir), nil, r15P)
		},
	)
	if (alEq(alAt(r, 0), alSym("err")) && alTruthy(xaAcrPStartsWithP(alAt(r, 1), "acr-cfg:"))) {
		return true
	} else {
		panic(alCat("acr-pass-selftest FAILED (expected acr-cfg reject for ", alCat(label, alCat("): ", formatSexp(r)))))
	}
}

// Run xa-acr-verify-post-ra-cfg on a mutant IR list and assert that acr-cfg fails closed.
// local
// !caps: !try
func xaAcrStExpectCfgErr(label any, fnName any, ir any) any {
	return xaAcrStExpectCfgErrJt(label, fnName, ir, nil)
}

// Run xa-acr-verify-post-ra-cfg-opts with jump-table map jm on a mutant IR list and assert that acr-cfg fails closed.
// local
// !caps: !try
func xaAcrStExpectCfgErrJt(label any, fnName any, ir any, jm any) any {
	r := xaTry(
		func() any {
			return xaAcrVerifyPostRaCfgOpts(fnName, ir, jm)
		},
	)
	if (alEq(alAt(r, 0), alSym("err")) && alTruthy(xaAcrPStartsWithP(alAt(r, 1), "acr-cfg:"))) {
		return true
	} else {
		panic(alCat("acr-pass-selftest FAILED (expected acr-cfg reject for ", alCat(label, alCat("): ", formatSexp(r)))))
	}
}

// Assert that condition cond-p holds, otherwise abort selftest with msg.
// local
func xaAcrStAssert(condP any, msg any) any {
	if alTruthy(condP) {
		return true
	} else {
		panic(alCat("acr-pass-selftest FAILED: ", msg))
	}
}

// Verify inline 2-instruction x86-64 preemption fast-path acceptance (GS + tc-r15) and fail-closed mutation rejection.
// local
// !caps: !try
func xaAcrStInlinePollCases() any {
	gsB := xaAcrInlineDecBytesGs()
	r15B := xaAcrInlineDecBytesR15()
	badOffB := bytesConcat([]any{bytesU32(746801253), bytesByte(37), bytesU32(122888), bytesByte(1)})
	badImmB := bytesConcat([]any{bytesU32(746801253), bytesByte(37), bytesU32(122880), bytesByte(0)})
	loopSrc := []any{
		[]any{0, "xfn_ip_ok"},
		[]any{9, "rt_acr_poll"},
		[]any{0, ".Lhdr"},
		[]any{9, "rt_acr_poll"},
		[]any{12, 7, 8},
		[]any{10, 7, 0},
		[]any{5, "ne", ".Lhdr"},
		[]any{21},
	}
	gsIr := xaAcrInlinePollX64(loopSrc, "ip_ok", nil)
	r15Ir := xaAcrInlinePollX64(loopSrc, "ip_ok_r15", true)
	gsV := xaAcrVerifyPostRaCfgNorm("ip_ok", gsIr, nil, nil)
	r15V := xaAcrVerifyPostRaCfgNorm("ip_ok_r15", r15Ir, nil, true)
	xaAcrStAssert(alEq(alHead(gsV), true), "valid GS inline poll loop rejected")
	xaAcrStAssert(alEq(alHead(r15V), true), "valid tc-r15 inline poll loop rejected")
	xaAcrStExpectCfgErrMode("inline-r15-loop-in-gs-mode", "ip_r15_gs", r15Ir, nil)
	xaAcrStExpectCfgErrMode("inline-gs-loop-in-r15-mode", "ip_gs_r15", gsIr, true)
	xaAcrStExpectCfgErrMode(
		"inline-r15-tail-in-gs-mode",
		"ip_r15_t_gs",
		[]any{
			[]any{0, "xfn_ip_rg"},
			[]any{48, r15B},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_pr_0"},
		},
		nil,
	)
	xaAcrStExpectCfgErrMode(
		"inline-gs-tail-in-r15-mode",
		"ip_gs_t_r15",
		[]any{
			[]any{0, "xfn_ip_gr"},
			[]any{48, gsB},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_pr_0"},
		},
		true,
	)
	xaAcrStExpectCfgErr(
		"inline-missing-dec",
		"ip_no_dec",
		[]any{
			[]any{0, "xfn_ip_nd"},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_pr_0"},
		},
	)
	xaAcrStExpectCfgErr(
		"inline-wrong-off",
		"ip_bad_off",
		[]any{
			[]any{0, "xfn_ip_bo"},
			[]any{48, badOffB},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_pr_0"},
		},
	)
	xaAcrStExpectCfgErr(
		"inline-wrong-imm",
		"ip_bad_imm",
		[]any{
			[]any{0, "xfn_ip_bi"},
			[]any{48, badImmB},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_pr_0"},
		},
	)
	xaAcrStExpectCfgErr(
		"inline-wrong-cc",
		"ip_bad_cc",
		[]any{
			[]any{0, "xfn_ip_cc"},
			[]any{48, gsB},
			[]any{5, "l", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_pr_0"},
		},
	)
	xaAcrStExpectCfgErr(
		"inline-wrong-callee",
		"ip_bad_callee",
		[]any{
			[]any{0, "xfn_ip_cal"},
			[]any{48, gsB},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_self"},
			[]any{7, ".Lacr_pr_0"},
		},
	)
	xaAcrStExpectCfgErr(
		"inline-missing-resume-jmp",
		"ip_no_jmp",
		[]any{
			[]any{0, "xfn_ip_nj"},
			[]any{48, gsB},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{21},
		},
	)
	xaAcrStExpectCfgErr(
		"inline-wrong-resume-target",
		"ip_bad_res",
		[]any{
			[]any{0, "xfn_ip_br"},
			[]any{48, gsB},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_other"},
			[]any{0, ".Lacr_other"},
			[]any{21},
		},
	)
	xaAcrStExpectCfgErr(
		"inline-dup-cold-lbl",
		"ip_dup_cold",
		[]any{
			[]any{0, "xfn_ip_dc"},
			[]any{48, gsB},
			[]any{5, "le", ".Lacr_p_0"},
			[]any{0, ".Lacr_pr_0"},
			[]any{7, "xfn_other"},
			[]any{0, ".Lacr_p_0"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_pr_0"},
			[]any{0, ".Lacr_p_0"},
			[]any{21},
		},
	)
	return xaAcrStExpectCfgErr(
		"inline-loop-bad-cc",
		"ip_loop_cc",
		[]any{
			[]any{0, "xfn_ip_lc"},
			[]any{9, "rt_acr_poll"},
			[]any{0, ".Lhdr"},
			[]any{48, gsB},
			[]any{5, "l", ".Lacr_p_1"},
			[]any{0, ".Lacr_pr_1"},
			[]any{12, 7, 8},
			[]any{5, "ne", ".Lhdr"},
			[]any{21},
			[]any{0, ".Lacr_p_1"},
			[]any{9, "rt_acr_poll_slow"},
			[]any{7, ".Lacr_pr_1"},
		},
	)
}

