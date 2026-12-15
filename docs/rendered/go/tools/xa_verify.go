// [Alien pure view (go) | 5 fns, 0 structs | 4 effectful]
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

// Execute all 29 built-in self-test suites (kernel forgeries, contracts, ADTs, modules, gaps, hardening, equiv, reader, CG,
// or-hygiene, W2 aliases/poly containers, types-audit soundness, else/or patterns, T7 types/effects, R6, typed lets, W8
// fixes, T9A unions/pid/&rest, trap model, contract guards, R29 contract-mode exploits, R32 and R34 contract/trap-model gaps,
// T9B effects & length vecs, T9C traits/impls/constrained generics, T11 exact int/num, module traits & traits v2,
// T12 singleton symbol unions & exhaustive case, polymorphic length-indexed vectors, refinement aliases,
// T15 multi-parameter traits, associated types and typed structural records,
// T18D container-element refinements and open records, T18A record/type patterns), plus the Wave-T18 `&` borrow erasure suite
// and the Wave-T21 closed-world dyn and inline-refinement suite.
// !caps: (!io !fs-ro !try)
func xanRunSelfTest() any {
	t0 := sysTimeNs()
	p1 := xanStKernelForgeries()
	p2 := xanStContracts()
	p3 := xanStRecAdt()
	p4 := xanStModulesLawsParity()
	p5 := xanStIntGaps()
	p6 := xanStHardening()
	p7 := xanStOptEquiv()
	p8 := xanStReader()
	p9 := xanStCallGraph()
	p10 := xanStR5OrHygiene()
	p11 := xanStW2AliasesPolyContainers()
	p12 := xanStTypesAuditSoundness()
	p13 := xanStElseOrPatterns()
	p14 := xanStT7Types()
	p15 := xanStR6SoundnessAndRegressions()
	p16 := xanStTypedLets()
	p17 := xanStW8BugFixes()
	p18 := xanStT9aUnionsPidRest()
	p19 := xanStEquivTrapModel()
	p20 := xanStContractGuards()
	p21 := xanStR29ContractMode()
	p22 := xanStR32ContractEquiv()
	p23 := xanStR34ContractEquiv()
	p24 := xanStT9bEffDataAndLenVecs()
	p25 := xanStT9cTraitsConstrainedGenerics()
	p26 := xanStT11IntNumModtraitsV2()
	p27 := xanStT12SymPolyvecRefine()
	p28 := xanStT15TraitsRecords()
	p29 := xanStT18ContainerRefOpenRec()
	p30 := xanStT18aPatterns()
	pt18c := xanStT18cBorrows()
	pt21 := xanStT21DynRefines()
	pt21a := xanStT21aNewtypes()
	pdeep := xanStDeepVcScaling()
	pfs := ((!alTruthy(xanRegularFileP("/dev/null"))) &&
		(!alTruthy(xanRegularFileP("/nonexistent_xan_reg_probe"))))
	ok := alAnd(
		p1,
		func() any {
			return alAnd(
				p2,
				func() any {
					return alAnd(
						p3,
						func() any {
							return alAnd(
								p4,
								func() any {
									return alAnd(
										p5,
										func() any {
											return alAnd(
												p6,
												func() any {
													return alAnd(
														p7,
														func() any {
															return alAnd(
																p8,
																func() any {
																	return alAnd(
																		p9,
																		func() any {
																			return alAnd(
																				p10,
																				func() any {
																					return alAnd(
																						p11,
																						func() any {
																							return alAnd(
																								p12,
																								func() any {
																									return alAnd(
																										p13,
																										func() any {
																											return alAnd(
																												p14,
																												func() any {
																													return alAnd(
																														p15,
																														func() any {
																															return alAnd(
																																p16,
																																func() any {
																																	return alAnd(
																																		p17,
																																		func() any {
																																			return alAnd(
																																				p18,
																																				func() any {
																																					return alAnd(
																																						p19,
																																						func() any {
																																							return alAnd(
																																								p20,
																																								func() any {
																																									return alAnd(
																																										p21,
																																										func() any {
																																											return alAnd(
																																												p22,
																																												func() any {
																																													return alAnd(
																																														p23,
																																														func() any {
																																															return alAnd(
																																																p24,
																																																func() any {
																																																	return alAnd(
																																																		p25,
																																																		func() any {
																																																			return alAnd(
																																																				p26,
																																																				func() any {
																																																					return alAnd(
																																																						p27,
																																																						func() any {
																																																							return alAnd(
																																																								p28,
																																																								func() any {
																																																									return alAnd(
																																																										p29,
																																																										func() any {
																																																											return alAnd(
																																																												p30,
																																																												func() any {
																																																													return alAnd(
																																																														pt18c,
																																																														func() any {
																																																															return alAnd(
																																																																pt21,
																																																																func() any {
																																																																	return alAnd(pt21a, func() any { return alAnd(pdeep, func() any { return pfs }) })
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
	ms := xanFormatMs((sysTimeNs() - t0))
	print(alCat(func() any { if alTruthy(ok) { return "SELF-TEST ALL PASSED in " }; return "SELF-TEST FAILED in " }(), ms, " ms"))
	if alTruthy(ok) {
		return 0
	} else {
		return 1
	}
}

// CLI Argument Parsing & Exported Entrypoint
// Print CLI usage and summary for alien-verify.
// !caps: !io
func xanPrintHelp() any {
	print("Usage: alien-verify --file <path> [--equiv-orig <orig.aln>] [--json] [--stats] | --self-test | --help")
	print("  Pure-Alien certifying formal verifier (0 Lean, 0 Python, 0 libc).")
	print("  Checks purity, caps, types, match exhaustiveness, contracts, termination, laws &")
	print("  optimizer equivalence via an untrusted LIA/CC/poly solver gated by an independent kernel.")
	return 0
}

// Parse CLI flags (--file, --equiv-orig, --json, --stats, --self-test, --help) into an options map.
func xanParseArgs(args XanStrlist, opts map[string]any) XanRespair {
	if (args == nil) {
		return alCons(true, opts)
	} else {
		a := alHead(args)
		rest := alTail(args)
		if (alEqual(a, "--help") || alEqual(a, "-h")) {
			return xanParseArgs(rest, alPut(opts, "help", true))
		} else if alEqual(a, "--self-test") {
			return xanParseArgs(rest, alPut(opts, "self-test", true))
		} else if alEqual(a, "--json") {
			return xanParseArgs(rest, alPut(opts, "json", true))
		} else if alEqual(a, "--stats") {
			return xanParseArgs(rest, alPut(opts, "stats", true))
		} else if alEqual(a, "--file") {
			if (rest == nil) {
				return alCons(nil, "--file requires a path")
			} else if (!(alMapGetOr(opts, "file", nil) == nil)) {
				return alCons(nil, "duplicate --file option")
			} else {
				return xanParseArgs(alTail(rest), alPut(opts, "file", alHead(rest)))
			}
		} else if alEqual(a, "--equiv-orig") {
			if (rest == nil) {
				return alCons(nil, "--equiv-orig requires a path")
			} else if (!(alMapGetOr(opts, "equiv-orig", nil) == nil)) {
				return alCons(nil, "duplicate --equiv-orig option")
			} else {
				return xanParseArgs(alTail(rest), alPut(opts, "equiv-orig", alHead(rest)))
			}
		} else {
			return xanErrCat("unknown argument: ", a)
		}
	}
}

// Read a regular file under `xa-try`, returning `(cons t content)` or `(cons nil err-msg)`.
// local
// !caps: (!fs-ro !try)
func xanSafeReadFile(fp string) XanRespair {
	rd := xaTry(
		func() any {
			return readFile(fp)
		},
	)
	if (vecp(rd) && alEq(alAt(rd, 0), alSym("ok"))) {
		return alCons(true, alAt(rd, 1))
	} else {
		return alCons(nil, alCat("cannot read input file: ", fp))
	}
}

// Exported CLI entrypoint dispatching help, self-test, single-file verification, and --equiv-orig equivalence modes.
// !caps: (!io !fs-ro !try)
func xaCliMain() any {
	t0 := sysTimeNs()
	argv := sysArgv()
	args := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	if (args == nil) {
		return xanPrintHelp()
	} else {
		pr := xanParseArgs(args, map[any]any{})
		if (alHead(pr) == nil) {
			return xanErr(alTail(pr))
		} else {
			opts := alTail(pr)
			if alTruthy(alMapGetOr(opts, "help", nil)) {
				return xanPrintHelp()
			} else if alTruthy(alMapGetOr(opts, "self-test", nil)) {
				if (alTruthy(alMapGetOr(opts, "file", nil)) ||
					alTruthy(alMapGetOr(opts, "equiv-orig", nil)) ||
					alTruthy(alMapGetOr(opts, "json", nil)) ||
					alTruthy(alMapGetOr(opts, "stats", nil))) {
					return xanErr("--self-test cannot be combined with --file, --equiv-orig, --json, or --stats")
				} else {
					return xanRunSelfTest()
				}
			} else {
				fp := alMapGetOr(opts, "file", nil)
				origFp := alMapGetOr(opts, "equiv-orig", nil)
				if (fp == nil) {
					return xanErr("missing --file <path> (or --self-test)")
				} else if (!alTruthy(xanRegularFileP(fp))) {
					return xanErr(alCat("input file not found: ", fp))
				} else if ((!(origFp == nil)) && (!alTruthy(xanRegularFileP(origFp)))) {
					return xanErr(alCat("original file not found: ", origFp))
				} else if (!(origFp == nil)) {
					rdOrig := xanSafeReadFile(origFp)
					rdOpt := func() any { if alTruthy(alHead(rdOrig)) { return xanSafeReadFile(fp) }; return rdOrig }()
					er := func() any { if alTruthy(alHead(rdOpt)) { return xanVerifyOptEquiv(alTail(rdOrig), alTail(rdOpt)) }; return rdOpt }()
					ms := xanFormatMs((sysTimeNs() - t0))
					if (alHead(er) == nil) {
						if alTruthy(alGet(opts, "json")) {
							print(alCat("{\"ok\":false,\"stage\":\"verify-native-equiv\",\"orig\":", xanJsonStr(origFp), ",\"file\":", xanJsonStr(fp), ",\"error\":", xanJsonStr(alTail(er)), ",\"ms\":", ms, "}"))
							return 1
						} else {
							return xanErr(alTail(er))
						}
					} else {
						v := alTail(er)
						dcnt := alAt(v, 0)
						rwcnt := alAt(v, 1)
						vcnt := alAt(v, 2)
						ccnt := alAt(v, 3)
						if alTruthy(alGet(opts, "json")) {
							print(alCat("{\"ok\":true,\"stage\":\"verify-native-equiv\",\"orig\":", xanJsonStr(origFp), ",\"file\":", xanJsonStr(fp), ",\"defuns\":", alStr(dcnt), ",\"rewritten\":", alStr(rwcnt), ",\"vcs\":", alStr(vcnt), ",\"kernel_certs\":", alStr(ccnt), ",\"ms\":", ms, "}"))
						} else {
							print(alCat("VERIFY-NATIVE-EQUIV OK defuns=", alStr(dcnt), " rewritten=", alStr(rwcnt), " vcs=", alStr(vcnt), " kernel_certs=", alStr(ccnt), " ms=", ms))
						}
						return 0
					}
				} else {
					rd := xanSafeReadFile(fp)
					vr := func() any { if alTruthy(alHead(rd)) { return xanVerifySource(alTail(rd)) }; return rd }()
					ms := xanFormatMs((sysTimeNs() - t0))
					if (alHead(vr) == nil) {
						if alTruthy(alGet(opts, "json")) {
							print(alCat("{\"ok\":false,\"stage\":\"verify-native\",\"file\":", xanJsonStr(fp), ",\"error\":", xanJsonStr(alTail(vr)), ",\"ms\":", ms, "}"))
							return 1
						} else {
							return xanErr(alTail(vr))
						}
					} else {
						v := alTail(vr)
						dcnt := alAt(v, 0)
						scnt := alAt(v, 1)
						lcnt := alAt(v, 2)
						vcnt := alAt(v, 3)
						ccnt := alAt(v, 4)
						if alTruthy(alGet(opts, "json")) {
							print(alCat("{\"ok\":true,\"stage\":\"verify-native\",\"file\":", xanJsonStr(fp), ",\"backend\":\"native\",\"defuns\":", alStr(dcnt), ",\"specs\":", alStr(scnt), ",\"laws\":", alStr(lcnt), ",\"vcs\":", alStr(vcnt), ",\"kernel_certs\":", alStr(ccnt), ",\"ms\":", ms, "}"))
						} else {
							print(alCat("VERIFY-NATIVE OK defuns=", alStr(dcnt), " specs=", alStr(scnt), " laws=", alStr(lcnt), " vcs=", alStr(vcnt), " kernel_certs=", alStr(ccnt), " ms=", ms))
						}
						return 0
					}
				}
			}
		}
	}
}

