// [Alien pure view (go) | 70 fns, 0 structs | 14 effectful]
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// Compare AArch64 labels in place, as on x86-64.
// local
func xaAcrA64StartsWithP(s any, pfx any) any {
	return alAnd(stringp(s), func() any { return stringEqAt(s, 0, pfx) })
}

// Verify lowered SSA argument types match the exact expected native ABI parameter types.
// local
func xaAcrA64AsmArgsMatch(args any, types any, table any) any {
	if (args == nil) {
		return (types == nil)
	} else if (types == nil) {
		return nil
	} else if alEqual(xaAirVOpType(alHead(args), table), alHead(types)) {
		return xaAcrA64AsmArgsMatch(alTail(args), alTail(types), table)
	} else {
		return nil
	}
}

// Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
// local
func xaAcrA64AsmSigOk(args any, rets any, table any, rootsM any) any {
	root := xaSbGetVal(xaAirVCalleeName(args), rootsM)
	return alOr(
		(root == nil),
		func() any {
			return alAnd(
				alEqual(nth(2, root), rets),
				func() any {
					return xaAcrA64AsmArgsMatch(alTail(args), nth(1, root), table)
				},
			)
		},
	)
}

// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
func xaAcrA64CheckAsmInsts(is any, i any, n any, table any, rootsM any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(is, i)
		op := xaAirInstOp(ins)
		if (alTruthy(xaAirVAnyCallOpP(op)) &&
			(!(alTruthy(xaAcrA64AsmSigOk(xaAirInstArgs(ins), xaAcrParamTypes(xaAirInstDsts(ins), nil), table, rootsM))))) {
			panic(alCat("acr-compile-a64: ASM call signature mismatch: ", xaAirVCalleeName(xaAirInstArgs(ins))))
		} else {
			return xaAcrA64CheckAsmInsts(is, alWrap((i + 1)), n, table, rootsM)
		}
	}
}

// Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
// local
func xaAcrA64CheckAsmBlocks(bs any, i any, n any, table any, rets any, rootsM any) any {
	if (i >= n) {
		return true
	} else {
		b := xaAirVBlkAt(bs, i)
		is := xaAirBlkInsts(b)
		term := xaAirBlkTerm(b)
		op := xaAirTermOp(term)
		xaAcrA64CheckAsmInsts(is, 0, xaAirVNinsts(is), table, rootsM)
		if ((alEqual(op, "tailcall.rt") || alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) &&
			(!(alTruthy(xaAcrA64AsmSigOk(xaAirTermArgs(term), rets, table, rootsM))))) {
			panic(alCat("acr-compile-a64: ASM tailcall signature mismatch: ", xaAirVCalleeName(xaAirTermArgs(term))))
		} else {
			return xaAcrA64CheckAsmBlocks(bs, alWrap((i + 1)), n, table, rets, rootsM)
		}
	}
}

// Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
// local
func xaAcrA64CheckAsmCallsM(fs any, rootsM any) any {
	if (fs == nil) {
		return true
	} else {
		f := alHead(fs)
		bs := xaAirFnBlocks(f)
		xaAcrA64CheckAsmBlocks(bs, 0, xaAirVNblks(bs), xaAirFnValtbl(f), xaAirFnRets(f), rootsM)
		return xaAcrA64CheckAsmCallsM(alTail(fs), rootsM)
	}
}

// Check every lowered optional runtime routine against declared handwritten ASM root signatures.
// local
func xaAcrA64CheckAsmCalls(fs any, roots any) any {
	return xaAcrA64CheckAsmCallsM(fs, xaAcrIndexAsmRoots(roots, map[any]any{}))
}

// Scan an AArch64 IR instruction list for all (lbl name) definitions, failing closed on duplicates
// and returning normalized label-only placeholders ((label name) ...) for xa-acr-validate-manifest.
// local
func xaAcrA64ScanAsmLbls(insts any, seen any, acc any) any {
	if (insts == nil) {
		return xaAcrOk(reverse(acc))
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		if alEq(op, alSym("lbl")) {
			nm := nth(1, ins)
			if (!stringp(nm)) {
				return xaAcrErr("acr-compile-a64: non-string label in AArch64 ASM IR")
			} else if (!(xaSbGet(nm, seen) == nil)) {
				return xaAcrErr(alCat("acr-compile-a64: duplicate AArch64 ASM label: ", nm))
			} else {
				return xaAcrA64ScanAsmLbls(alTail(insts), xaSbPut(nm, true, seen), alCons([]any{0, nm}, acc))
			}
		} else {
			return xaAcrA64ScanAsmLbls(alTail(insts), seen, acc)
		}
	}
}

// Rewrite Linux svc 0 traps/stubs in xa-acr-a64-switch-runtime-ir to public libSystem calls for Apple targets (zero svc).
// local
func xaAcrA64StripSvcApple(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ir), []any{alSym("lbl"), "rt_acr_madvise"}) {
		return xaAcrA64StripSvcApple(
			xaAcrA64SkipToRet(alTail(ir)),
			xaRevPrepend(
				[]any{
					[]any{alSym("lbl"), "rt_acr_madvise"},
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("movz"), 2, 5, 0},
					[]any{alSym("bl"), "madvise"},
					[]any{alSym("sbfm"), 0, 0, 0, 31},
					[]any{alSym("ldp-post"), 29, 30, 31, 2},
					[]any{alSym("ret")},
				},
				acc,
			),
		)
	} else if alEqual(alHead(ir), []any{alSym("lbl"), "rt_acr_sys_mremap"}) {
		return xaAcrA64StripSvcApple(
			xaAcrA64SkipToRet(alTail(ir)),
			alCons([]any{alSym("ret")}, alCons([]any{alSym("movn"), 0, 21, 0}, alCons([]any{alSym("lbl"), "rt_acr_sys_mremap"}, acc))),
		)
	} else if (alEqual(alHead(ir), []any{alSym("movz"), 8, 94, 0}) &&
		pairp(alTail(ir)) &&
		alEqual(alHead(alTail(ir)), []any{alSym("svc"), 0})) {
		return xaAcrA64StripSvcApple(alTail(alTail(ir)), alCons([]any{alSym("bl"), "_exit"}, acc))
	} else {
		return xaAcrA64StripSvcApple(alTail(ir), alCons(alHead(ir), acc))
	}
}

// Skip instructions up to and including the next (ret) instruction.
// local
func xaAcrA64SkipToRet(ir any) any {
	if (ir == nil) {
		return nil
	} else if alEqual(alHead(ir), []any{alSym("ret")}) {
		return alTail(ir)
	} else {
		return xaAcrA64SkipToRet(alTail(ir))
	}
}

// Drop every `msr TPIDR_EL0` from AArch64 ACR ASM IR for Android: Bionic owns TPIDR_EL0 (its TLS, errno and
// pthread_self), and the green-context switch only needs x28 to name the incoming TC.
// local
func xaAcrA64StripTpidr(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if (pairp(alHead(ir)) && alEq(alHead(alHead(ir)), alSym("msr-tpidr"))) {
		return xaAcrA64StripTpidr(alTail(ir), acc)
	} else {
		return xaAcrA64StripTpidr(alTail(ir), alCons(alHead(ir), acc))
	}
}

// Build the combined AArch64 ACR runtime + dirty-I/O + optional Linux epoll reactor handwritten ASM IR.
// Emits the raw Linux svc reactor stubs ONLY when td is nil or a Linux-kernel target (zero svc on Apple); Android keeps
// the Linux epoll stubs (io_uring / epoll_pwait2 stubbed to -ENOSYS) but never writes TPIDR_EL0.
// local
func xaAcrA64FullAsmIrFor(td any) any {
	if ((!(td == nil)) && alTruthy(xaTgtAndroidP(td))) {
		return xaAcrA64StripTpidr(xaAppendFast(xaAcrA64SwitchRuntimeIr(), xaAcrReactorA64AsmIrAndroid()), nil)
	} else if ((td == nil) || alTruthy(xaTgtLinuxKernelP(td))) {
		return xaAppendFast(xaAcrA64SwitchRuntimeIr(), xaAcrReactorA64AsmIr())
	} else {
		return xaAcrA64StripSvcApple(xaAcrA64SwitchRuntimeIr(), nil)
	}
}

// Build the default Linux AArch64 ACR handwritten ASM IR (context switch + Linux epoll svc stubs).
// local
func xaAcrA64FullAsmIr() any {
	return xaAcrA64FullAsmIrFor(nil)
}

// Build the validated AArch64 ACR runtime + dirty-I/O + reactor manifest for target descriptor td (nil = Linux).
func xaAcrA64ManifestFor(a64AsmIr any, td any) any {
	chk := xaBeA64CheckIrOpts(a64AsmIr, nil, 0, true)
	if (alHead(chk) == nil) {
		panic(alCat("acr-compile-a64: AArch64 ASM IR check failed: ", xaBeA64JoinErrs(alTail(chk))))
	} else {
		lsr := xaAcrA64ScanAsmLbls(a64AsmIr, map[any]any{}, nil)
		if (!alTruthy(xaAcrOkP(lsr))) {
			panic(alTail(lsr))
		} else {
			linuxK := alOr((td == nil), func() any { return xaTgtLinuxKernelP(td) })
			asmRoots := func() any { if alTruthy(linuxK) { return xaAppendFast(xaAcrRtAsmRoots(), xaAcrReactorAsmRoots(nil)) }; return xaAcrRtAsmRoots() }()
			return xaAcrMkManifest(
				"xa_acr_runtime_dio_reactor_par_a64",
				xaAppendFast(
					xaAcrRtForms(),
					xaAppendFast(
						xaAcrDioForms(),
						xaAppendFast(
							xaAcrReactorForms(),
							xaAppendFast(xaAcrReactorAppleFormsFor(td), xaAppendFast(xaAcrParForms(), xaAcrLibForms())),
						),
					),
				),
				xaAppendFast(
					xaAcrRtExpectedSigs(),
					xaAppendFast(
						xaAcrDioExpectedSigs(),
						xaAppendFast(
							xaAcrReactorExpectedSigs(),
							xaAppendFast(
								xaAcrReactorAppleSigsFor(td),
								xaAppendFast(xaAcrParExpectedSigs(), xaAcrLibExpectedSigs()),
							),
						),
					),
				),
				nil,
				alTail(lsr),
				asmRoots,
				xaAppendFast(
					xaAcrRtDataIr(),
					xaAppendFast(
						xaAcrDioDataIr(),
						xaAppendFast(xaAcrReactorDataIr(), xaAppendFast(xaAcrParDataIr(), xaAcrUringDataIr())),
					),
				),
				xaAppendFast(
					xaAcrRtDataLabels(),
					xaAppendFast(
						xaAcrDioDataLabels(),
						xaAppendFast(
							xaAcrReactorDataLabels(),
							xaAppendFast(xaAcrParDataLabels(), xaAcrUringDataLabels()),
						),
					),
				),
				xaAppendFast(
					xaAcrRtRelocTargets(),
					xaAppendFast(
						xaAcrDioRelocTargets(),
						xaAppendFast(xaAcrReactorRelocTargets(), xaAcrParRelocTargets()),
					),
				),
			)
		}
	}
}

// Build the validated AArch64 ACR runtime + dirty-I/O + epoll reactor manifest record for Linux AArch64.
func xaAcrA64Manifest(a64AsmIr any) any {
	return xaAcrA64ManifestFor(a64AsmIr, nil)
}

// Return t iff external target label lbl is a known noreturn error trap or unwind/guard exit.
// local
func xaAcrA64KnownTrapP(lbl any) any {
	return alAnd(
		stringp(lbl),
		func() any {
			return alAnd(
				(!(alEqual(lbl, "rt_err_i64_msg"))),
				func() any {
					return alOr(
						xaAcrA64StartsWithP(lbl, "rt_err_"),
						func() any {
							return alOr(
								xaAcrA64StartsWithP(lbl, "rt_prim_oob"),
								func() any {
									return alOr(
										xaAcrA64StartsWithP(lbl, "rt_tail_guard"),
										func() any {
											return (alEqual(lbl, "rt_div_zero") ||
												alEqual(lbl, "rt_fatal_str") ||
												alEqual(lbl, "rt_gc_oom") ||
												alEqual(lbl, "rt_sb_stack_err") ||
												alEqual(lbl, "rt_sb_cap_err") ||
												alEqual(lbl, "rt_sandbox_fuel_err") ||
												alEqual(lbl, "rt_b_error") ||
												alEqual(lbl, "rt_unwind_return"))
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

// Update jump-table register tracking state across one non-terminating AArch64 instruction,
// matching xa-be-a64-emit-switch-jtbl (`adr-lbl r xjtbl_*` -> `ldr-rx r r idx 1` -> `br r`).
// local
func xaAcrA64StepJtbl(op any, ins any, jst any) any {
	if alEq(op, alSym("adr-lbl")) {
		rd := nth(1, ins)
		lbl := nth(2, ins)
		if (stringp(lbl) && alTruthy(xaAcrA64StartsWithP(lbl, "xjtbl_"))) {
			return []any{alSym("base"), rd, lbl}
		} else {
			return nil
		}
	} else if alEq(op, alSym("ldr-rx")) {
		rd := nth(1, ins)
		rn := nth(2, ins)
		if (pairp(jst) && alEq(nth(0, jst), alSym("base")) && (rn == nth(1, jst))) {
			return []any{alSym("loaded"), rd, nth(2, jst)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Construct a raw AArch64 machine basic block record:
// (list bid icnt poll-p tkind targ fall-p lbls-rev).
// local
func xaAcrA64MkRaw(bid any, icnt any, pollP any, tkind any, targ any, fallP any, lblsRev any) any {
	return []any{bid, icnt, pollP, tkind, targ, fallP, lblsRev}
}

// Record any address-taken label operand from one non-terminating AArch64 instruction into refs.
// local
func xaAcrA64AddAddrRef(op any, ins any, refs any) any {
	if (alEq(op, alSym("adr-lbl")) || alEq(op, alSym("adr-lbl-add")) || alEq(op, alSym("adr-ldr-x"))) {
		return xaSbPut(nth(2, ins), true, refs)
	} else if alEq(op, alSym("adr-str-x")) {
		return xaSbPut(nth(3, ins), true, refs)
	} else if (alEq(op, alSym("u64-lbl")) || alEq(op, alSym("addr"))) {
		return xaSbPut(nth(1, ins), true, refs)
	} else {
		return refs
	}
}

// Pre-scan AArch64 IR for exact cold poll stubs: (lbl .L...) (bl "rt_acr_poll_slow") (b|b-far resume-lbl).
// Duplicate or malformed label definitions are marked 'bad so no spoofed stub can ever validate a poll site.
// local
func xaAcrA64ScanColdStubs(xs any, cm any) any {
	if (xs == nil) {
		return cm
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		if (pairp(ins) && alEq(alHead(ins), alSym("lbl")) && pairp(alTail(ins))) {
			lbl := nth(1, ins)
			if alTruthy(xaSbHasP(lbl, cm)) {
				return xaAcrA64ScanColdStubs(rest, xaSbPut(lbl, alSym("bad"), cm))
			} else if (stringp(lbl) &&
				alTruthy(xaAcrA64StartsWithP(lbl, ".L")) &&
				pairp(rest) &&
				pairp(alTail(rest)) &&
				alEqual(alHead(rest), []any{alSym("bl"), "rt_acr_poll_slow"}) &&
				pairp(alHead(alTail(rest))) &&
				(alEq(alHead(alHead(alTail(rest))), alSym("b")) ||
					alEq(alHead(alHead(alTail(rest))), alSym("b-far"))) &&
				pairp(alTail(alHead(alTail(rest)))) &&
				alTruthy(xaAcrA64LocalLblP(nth(1, alHead(alTail(rest)))))) {
				return xaAcrA64ScanColdStubs(rest, xaSbPut(lbl, alCons(alSym("ok"), nth(1, alHead(alTail(rest)))), cm))
			} else {
				return xaAcrA64ScanColdStubs(rest, xaSbPut(lbl, alSym("bad"), cm))
			}
		} else {
			return xaAcrA64ScanColdStubs(rest, cm)
		}
	}
}

// Collect address-taken AArch64 label refs in one pre-pass so cold poll stubs cannot be address-taken.
// local
func xaAcrA64ScanAddrRefs(xs any, refs any) any {
	if (xs == nil) {
		return refs
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		return xaAcrA64ScanAddrRefs(
			alTail(xs),
			func() any { if alEq(op, alSym("bl")) { return xaSbPut(nth(1, ins), true, refs) }; return xaAcrA64AddAddrRef(op, ins, refs) }(),
		)
	}
}

// Match an exact verified AArch64 inline poll sequence starting at ins/rest:
// (add-i12 16 28 30) (ldr-x 17 16 0) (subs-i 17 17 1) (str-x 17 16 0) (bcond|bcond-far "le" cold) (lbl resume)
// where cold is not address-taken and resolves in cold-map to (ok . resume). Returns (cons resume tail) or nil.
// local
func xaAcrA64MatchInlinePoll(ins any, rest any, coldMap any, addrRefs any) any {
	if (alEqual(ins, []any{alSym("add-i12"), 16, 28, 30}) &&
		pairp(rest) &&
		alEqual(alHead(rest), []any{alSym("ldr-x"), 17, 16, 0})) {
		r1 := alTail(rest)
		if (pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("subs-i"), 17, 17, 1}) &&
			pairp(alTail(r1)) &&
			alEqual(alHead(alTail(r1)), []any{alSym("str-x"), 17, 16, 0})) {
			r2 := alTail(alTail(r1))
			if (pairp(r2) && pairp(alTail(r2))) {
				bi := alHead(r2)
				li := alHead(alTail(r2))
				if (pairp(bi) &&
					(alEq(alHead(bi), alSym("bcond")) || alEq(alHead(bi), alSym("bcond-far"))) &&
					pairp(alTail(bi)) &&
					alEqual(nth(1, bi), "le") &&
					pairp(alTail(alTail(bi))) &&
					pairp(li) &&
					alEq(alHead(li), alSym("lbl")) &&
					pairp(alTail(li))) {
					coldLbl := nth(2, bi)
					resLbl := nth(1, li)
					st := xaSbGetVal(coldLbl, coldMap)
					if ((!(alTruthy(xaSbHasP(coldLbl, addrRefs)))) &&
						pairp(st) &&
						alEq(alHead(st), alSym("ok")) &&
						alEqual(alTail(st), resLbl)) {
						return alCons(resLbl, alTail(alTail(r2)))
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Partition compiled AArch64 IR into machine basic blocks while simultaneously collecting address-taken
// label refs in one pass, splitting immediately after every `(bl "rt_acr_poll")` or verified inline poll.
// local
func xaAcrA64CfgSplit(xs any, bid any, icnt any, jst any, lblsRev any, lblMap any, rawAcc any, refs any, coldMap any, addrRefs any) any {
	if (xs == nil) {
		if ((icnt > 0) || (!(lblsRev == nil))) {
			return []any{
				reverse(alCons(xaAcrA64MkRaw(bid, icnt, nil, alSym("none"), nil, nil, lblsRev), rawAcc)),
				lblMap,
				refs,
			}
		} else {
			return []any{reverse(rawAcc), lblMap, refs}
		}
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		inHit := func() any { if alEq(op, alSym("add-i12")) { return xaAcrA64MatchInlinePoll(ins, rest, coldMap, addrRefs) }; return nil }()
		if (!(inHit == nil)) {
			blk := xaAcrA64MkRaw(bid, alWrap((icnt + 5)), true, alSym("poll"), nil, nil, lblsRev)
			nbid := alWrap((bid + 1))
			resLbl := alHead(inHit)
			return xaAcrA64CfgSplit(
				alTail(inHit),
				nbid,
				0,
				nil,
				[]any{resLbl},
				xaSbPut(resLbl, nbid, lblMap),
				alCons(blk, rawAcc),
				refs,
				coldMap,
				addrRefs,
			)
		} else if alEq(op, alSym("lbl")) {
			lbl := nth(1, ins)
			if (icnt > 0) {
				blk := xaAcrA64MkRaw(bid, icnt, nil, alSym("fall"), nil, true, lblsRev)
				nbid := alWrap((bid + 1))
				return xaAcrA64CfgSplit(
					rest,
					nbid,
					0,
					nil,
					[]any{lbl},
					xaSbPut(lbl, nbid, lblMap),
					alCons(blk, rawAcc),
					refs,
					coldMap,
					addrRefs,
				)
			} else {
				return xaAcrA64CfgSplit(
					rest,
					bid,
					0,
					nil,
					alCons(lbl, lblsRev),
					xaSbPut(lbl, bid, lblMap),
					rawAcc,
					refs,
					coldMap,
					addrRefs,
				)
			}
		} else if alEq(op, alSym("bl")) {
			tgt := nth(1, ins)
			nic := alWrap((icnt + 1))
			refs1 := xaSbPut(nth(1, ins), true, refs)
			if alEqual(tgt, "rt_acr_poll") {
				blk := xaAcrA64MkRaw(bid, nic, true, alSym("poll"), nil, nil, lblsRev)
				return xaAcrA64CfgSplit(
					rest,
					alWrap((bid + 1)),
					0,
					nil,
					nil,
					lblMap,
					alCons(blk, rawAcc),
					refs1,
					coldMap,
					addrRefs,
				)
			} else if alTruthy(xaAcrA64KnownTrapP(tgt)) {
				hasBrk := (pairp(rest) && pairp(alHead(rest)) && alEq(alHead(alHead(rest)), alSym("brk")))
				rest1 := func() any { if alTruthy(hasBrk) { return alTail(rest) }; return rest }()
				nic1 := func() any { if alTruthy(hasBrk) { return alWrap((nic + 1)) }; return nic }()
				blk := xaAcrA64MkRaw(bid, nic1, nil, alSym("trap"), tgt, nil, lblsRev)
				return xaAcrA64CfgSplit(
					rest1,
					alWrap((bid + 1)),
					0,
					nil,
					nil,
					lblMap,
					alCons(blk, rawAcc),
					refs1,
					coldMap,
					addrRefs,
				)
			} else {
				return xaAcrA64CfgSplit(rest, bid, nic, nil, lblsRev, lblMap, rawAcc, refs1, coldMap, addrRefs)
			}
		} else if (alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz-far"))) {
			blk := xaAcrA64MkRaw(bid, alWrap((icnt + 1)), nil, alSym("jcc"), nth(2, ins), true, lblsRev)
			return xaAcrA64CfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				refs,
				coldMap,
				addrRefs,
			)
		} else if (alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz-far"))) {
			blk := xaAcrA64MkRaw(bid, alWrap((icnt + 1)), nil, alSym("jcc"), nth(3, ins), true, lblsRev)
			return xaAcrA64CfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				refs,
				coldMap,
				addrRefs,
			)
		} else if (alEq(op, alSym("b")) || alEq(op, alSym("b-far"))) {
			blk := xaAcrA64MkRaw(bid, alWrap((icnt + 1)), nil, alSym("jmp"), nth(1, ins), nil, lblsRev)
			return xaAcrA64CfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				refs,
				coldMap,
				addrRefs,
			)
		} else if alEq(op, alSym("ret")) {
			blk := xaAcrA64MkRaw(bid, alWrap((icnt + 1)), nil, alSym("ret"), nil, nil, lblsRev)
			return xaAcrA64CfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				refs,
				coldMap,
				addrRefs,
			)
		} else if alEq(op, alSym("brk")) {
			blk := xaAcrA64MkRaw(bid, alWrap((icnt + 1)), nil, alSym("trap"), "brk", nil, lblsRev)
			return xaAcrA64CfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				refs,
				coldMap,
				addrRefs,
			)
		} else if alEq(op, alSym("br")) {
			r := nth(1, ins)
			isJtbl := (pairp(jst) && alEq(nth(0, jst), alSym("loaded")) && (nth(1, jst) == r))
			blk := xaAcrA64MkRaw(
				bid,
				alWrap((icnt + 1)),
				nil,
				func() any { if alTruthy(isJtbl) { return alSym("jtbl") }; return alSym("br-ind") }(),
				func() any { if alTruthy(isJtbl) { return nth(2, jst) }; return r }(),
				nil,
				lblsRev,
			)
			return xaAcrA64CfgSplit(
				rest,
				alWrap((bid + 1)),
				0,
				nil,
				nil,
				lblMap,
				alCons(blk, rawAcc),
				refs,
				coldMap,
				addrRefs,
			)
		} else {
			return xaAcrA64CfgSplit(
				rest,
				bid,
				alWrap((icnt + 1)),
				xaAcrA64StepJtbl(op, ins, jst),
				lblsRev,
				lblMap,
				rawAcc,
				xaAcrA64AddAddrRef(op, ins, refs),
				coldMap,
				addrRefs,
			)
		}
	}
}

// True iff any label in lbls starts with prefix pfx.
// local
func xaAcrA64LblsHasPfxP(lbls any, pfx any) any {
	if (lbls == nil) {
		return nil
	} else if alTruthy(xaAcrA64StartsWithP(alHead(lbls), pfx)) {
		return true
	} else {
		return xaAcrA64LblsHasPfxP(alTail(lbls), pfx)
	}
}

// Fallback scanner for jump-table trampoline blocks (xjta_* .. xjtd_*) immediately after a br block.
// local
func xaAcrA64ScanLocalJtbl(rawVec any, i any, nb any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		lbls := nth(6, alAt(rawVec, i))
		if alTruthy(xaAcrA64LblsHasPfxP(lbls, "xjta_")) {
			return xaAcrA64ScanLocalJtbl(rawVec, alWrap((i + 1)), nb, alCons(i, acc))
		} else if alTruthy(xaAcrA64LblsHasPfxP(lbls, "xjtd_")) {
			return reverse(alCons(i, acc))
		} else {
			return reverse(acc)
		}
	}
}

// Fallback scanner collecting all block IDs carrying any xjta_* or xjtd_* label in the function.
// local
func xaAcrA64AllJtblTargets(rawVec any, i any, nb any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		lbls := nth(6, alAt(rawVec, i))
		if (alTruthy(xaAcrA64LblsHasPfxP(lbls, "xjta_")) || alTruthy(xaAcrA64LblsHasPfxP(lbls, "xjtd_"))) {
			return xaAcrA64AllJtblTargets(rawVec, alWrap((i + 1)), nb, alCons(i, acc))
		} else {
			return xaAcrA64AllJtblTargets(rawVec, alWrap((i + 1)), nb, acc)
		}
	}
}

// Append block ID dst to succs if not already present.
// local
func xaAcrA64AddSucc(dst any, succs any) any {
	if alTruthy(xaAirVInListP(dst, succs)) {
		return succs
	} else {
		return alCons(dst, succs)
	}
}

// Resolve local jump-table targets with one membership lookup per slot, keeping AArch64's edge order.
// local
func xaAcrA64ResolveJtblLbls(lbls any, lblMap any, fnName any, seen any, acc any) any {
	if (lbls == nil) {
		return acc
	} else {
		l := alHead(lbls)
		bid := xaSbGetVal(l, lblMap)
		if (bid == nil) {
			panic(xaCat4("acr-cfg-a64: jump table target not local in ", fnName, ": ", alStr(l)))
		} else if alTruthy(xaSbHasP(bid, seen)) {
			return xaAcrA64ResolveJtblLbls(alTail(lbls), lblMap, fnName, seen, acc)
		} else {
			return xaAcrA64ResolveJtblLbls(
				alTail(lbls),
				lblMap,
				fnName,
				xaSbPut(bid, true, seen),
				alCons(bid, acc),
			)
		}
	}
}

// Resolve raw AArch64 machine blocks into (list icnt-vec succs-vec ext-vec) for the poll-free CFG.
// local
func xaAcrA64CfgResolve(rawVec any, i any, nb any, lblMap any, jtblMap any, fnName any, icAcc any, scAcc any, exAcc any) any {
	if (i >= nb) {
		return []any{
			xaAirListToVec(reverse(icAcc)),
			xaAirListToVec(reverse(scAcc)),
			xaAirListToVec(reverse(exAcc)),
		}
	} else {
		rb := alAt(rawVec, i)
		icnt := nth(1, rb)
		pollP := nth(2, rb)
		tkind := nth(3, rb)
		targ := nth(4, rb)
		fallP := nth(5, rb)
		succs0 := func() any { if (alTruthy(fallP) && (alWrap((i + 1)) < nb)) { return []any{alWrap((i + 1))} }; return nil }()
		res := func() any {
			if alTruthy(pollP) {
				return alCons(nil, nil)
			} else if (alEq(tkind, alSym("ret")) || alEq(tkind, alSym("trap")) || alEq(tkind, alSym("none"))) {
				return alCons(nil, nil)
			} else if alEq(tkind, alSym("fall")) {
				return alCons(succs0, nil)
			} else if alEq(tkind, alSym("jcc")) {
				hit := xaSbGet(targ, lblMap)
				if (!(hit == nil)) {
					return alCons(xaAcrA64AddSucc(alTail(hit), succs0), nil)
				} else if alTruthy(xaAcrA64KnownTrapP(targ)) {
					return alCons(succs0, nil)
				} else {
					panic(xaCat4("acr-cfg-a64: unresolved cond branch in ", fnName, " -> ", alStr(targ)))
				}
			} else if alEq(tkind, alSym("jmp")) {
				hit := xaSbGet(targ, lblMap)
				if (!(hit == nil)) {
					return alCons([]any{alTail(hit)}, nil)
				} else if alTruthy(xaAcrA64KnownTrapP(targ)) {
					return alCons(nil, nil)
				} else {
					return alCons(nil, targ)
				}
			} else if alEq(tkind, alSym("jtbl")) {
				jhit := func() any { if (jtblMap == nil) { return nil }; return xaSbGet(targ, jtblMap) }()
				if (!(jhit == nil)) {
					ts := xaAcrA64ResolveJtblLbls(alTail(jhit), lblMap, fnName, nil, nil)
					if (ts == nil) {
						panic(alCat("acr-cfg-a64: empty jump table in ", fnName))
					} else {
						return alCons(ts, nil)
					}
				} else if (!(jtblMap == nil)) {
					panic(xaCat4("acr-cfg-a64: jump table ", alStr(targ), " missing from .data metadata in ", fnName))
				} else {
					t1 := xaAcrA64ScanLocalJtbl(rawVec, alWrap((i + 1)), nb, nil)
					ts := func() any { if (t1 == nil) { return xaAcrA64AllJtblTargets(rawVec, 0, nb, nil) }; return t1 }()
					if (ts == nil) {
						panic(alCat("acr-cfg-a64: unresolved jump table in ", fnName))
					} else {
						return alCons(ts, nil)
					}
				}
			} else if alEq(tkind, alSym("br-ind")) {
				return alCons(nil, "indirect:br")
			} else {
				panic(alCat("acr-cfg-a64: unexpected terminator in ", fnName))
			}
		}()
		return xaAcrA64CfgResolve(
			rawVec,
			alWrap((i + 1)),
			nb,
			lblMap,
			jtblMap,
			fnName,
			alCons(icnt, icAcc),
			alCons(alHead(res), scAcc),
			alCons(alTail(res), exAcc),
		)
	}
}

// True iff an AArch64 label is function-local: a number or a ".L" string (as xa-be-a64-peep-local-lbl-p);
// any other string label is global and can be entered from outside the function.
// local
func xaAcrA64LocalLblP(lbl any) any {
	return alOr(numberp(lbl), func() any { return xaAcrA64StartsWithP(lbl, ".L") })
}

// True iff a block's labels include a global entry label other than a jump-table target (xjta_/xjtd_ trampolines and
// xjtb_ direct targets), which is entered only through a jtbl edge.
// local
func xaAcrA64LblsGlobalP(lbls any) any {
	if (lbls == nil) {
		return nil
	} else if ((!alTruthy(xaAcrA64LocalLblP(alHead(lbls)))) &&
		(!(alTruthy(xaAcrA64StartsWithP(alHead(lbls), "xjta_")))) &&
		(!(alTruthy(xaAcrA64StartsWithP(alHead(lbls), "xjtd_")))) &&
		(!(alTruthy(xaAcrA64StartsWithP(alHead(lbls), "xjtb_"))))) {
		return true
	} else {
		return xaAcrA64LblsGlobalP(alTail(lbls))
	}
}

// True iff any label in lbls is in the address-taken label set refs.
// local
func xaAcrA64LblsInRefsP(lbls any, refs any) any {
	if (lbls == nil) {
		return nil
	} else if alTruthy(xaSbHasP(alHead(lbls), refs)) {
		return true
	} else {
		return xaAcrA64LblsInRefsP(alTail(lbls), refs)
	}
}

// Collect the poll-free entry roots: block 0, every block with a global entry label, and every block with an
// address-taken label, regardless of incoming edges (an edge from a dead block or a polled path never shields a
// landing pad that runtime unwind enters directly). An unreferenced local label never executes: not a root.
// local
func xaAcrA64CollectRoots(rawVec any, i any, nb any, refs any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		lbls := nth(6, alAt(rawVec, i))
		if ((i == 0) || alTruthy(xaAcrA64LblsGlobalP(lbls)) || alTruthy(xaAcrA64LblsInRefsP(lbls, refs))) {
			return xaAcrA64CollectRoots(rawVec, alWrap((i + 1)), nb, refs, alCons(i, acc))
		} else {
			return xaAcrA64CollectRoots(rawVec, alWrap((i + 1)), nb, refs, acc)
		}
	}
}

// Reject any path from an entry root to an external tail-jump without an intervening rt_acr_poll.
// local
func xaAcrA64CheckEntryTail(stk any, seen any, succsV any, extV any, fnName any) any {
	if (stk == nil) {
		return true
	} else {
		u := alHead(stk)
		rest := alTail(stk)
		if alTruthy(xaSbHasP(u, seen)) {
			return xaAcrA64CheckEntryTail(rest, seen, succsV, extV, fnName)
		} else {
			ext := alAt(extV, u)
			if (!(ext == nil)) {
				panic(xaCat4("acr-cfg-a64: unpolled external tail-jump in ", fnName, " -> ", alStr(ext)))
			} else {
				return xaAcrA64CheckEntryTail(
					xaAppendFast(alAt(succsV, u), rest),
					xaSbPut(u, true, seen),
					succsV,
					extV,
					fnName,
				)
			}
		}
	}
}

// Verify post-RA AArch64 machine CFG of one user function using optional jump-table map jtbl-map:
// reject any poll-free cycle or unpolled external tail-jump, returning (cons t max-nonpoll-insts).
func xaAcrVerifyPostRaCfgA64Opts(fnName any, irList any, jtblMap any) any {
	if (irList == nil) {
		panic(alCat("acr-cfg-a64: empty IR for ", fnName))
	} else {
		coldMap := xaAcrA64ScanColdStubs(irList, map[any]any{})
		addrRefs0 := xaAcrA64ScanAddrRefs(irList, map[any]any{})
		sr := xaAcrA64CfgSplit(irList, 0, 0, nil, nil, map[any]any{}, nil, map[any]any{}, coldMap, addrRefs0)
		rawBlks := nth(0, sr)
		lblMap := nth(1, sr)
		addrRefs := nth(2, sr)
		rawVec := xaAirListToVec(rawBlks)
		nb := alLen(rawVec)
		if (nb <= 0) {
			panic(alCat("acr-cfg-a64: no machine blocks for ", fnName))
		} else {
			rr := xaAcrA64CfgResolve(rawVec, 0, nb, lblMap, jtblMap, fnName, nil, nil, nil)
			icntV := nth(0, rr)
			succsV := nth(1, rr)
			extV := nth(2, rr)
			roots := xaAcrA64CollectRoots(rawVec, 0, nb, addrRefs, nil)
			_e := xaAcrA64CheckEntryTail(roots, map[any]any{}, succsV, extV, fnName)
			mx := xaAcrCfgAllPaths(
				0,
				nb,
				nil,
				0,
				icntV,
				succsV,
				fnName,
				"acr-cfg-a64: poll-free cycle detected in ",
			)
			if (mx > 100000) {
				panic(xaCat4("acr-cfg-a64: straight-line non-poll bound exceeded in ", fnName, " max=", alStr(mx)))
			} else {
				return alCons(true, mx)
			}
		}
	}
}

// Verify post-RA AArch64 machine CFG of one user function without an external jump-table map.
func xaAcrVerifyPostRaCfgA64(fnName any, irList any) any {
	return xaAcrVerifyPostRaCfgA64Opts(fnName, irList, nil)
}

// Returns t when v is an exact integer (not an f64 float, NaN, or non-number).
// local
func xaAcrA64IntP(v any) any {
	return (numberp(v) && (!f64p(v)))
}

// Conservative upper bound on the stack bytes one compiled AArch64 function claims below its entry sp:
// stp-pre to sp, sub-i/sub-i12 from sp. Fails closed on unresolvable SP decrements (sub-ext/sub-r/subs-*)
// or malformed/non-integer/out-of-range immediates or >1 GiB frame accumulation so no entry can bypass the guard page.
// local
func xaAcrA64UserFrameBytes(irList any, acc any) any {
	if (irList == nil) {
		return acc
	} else {
		ins := alHead(irList)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		add := func() any {
			if (alEq(op, alSym("stp-pre")) && alEqual(nth(3, ins), 31)) {
				imm := nth(4, ins)
				if ((!alTruthy(xaAcrA64IntP(imm))) || (imm < -64) || (imm > 63)) {
					panic("acr-compile-a64: malformed stp-pre sp immediate")
				} else if (imm < 0) {
					return ((0 - imm) * 8)
				} else {
					return 0
				}
			} else if (alEq(op, alSym("sub-i")) && alEqual(nth(1, ins), 31)) {
				imm := nth(3, ins)
				if ((!(alEqual(nth(2, ins), 31))) || (!alTruthy(xaAcrA64IntP(imm))) || (imm < 0) || (imm > 4095)) {
					panic("acr-compile-a64: malformed sub-i sp immediate")
				} else {
					return imm
				}
			} else if (alEq(op, alSym("sub-i12")) && alEqual(nth(1, ins), 31)) {
				pg := nth(3, ins)
				if ((!(alEqual(nth(2, ins), 31))) || (!alTruthy(xaAcrA64IntP(pg))) || (pg < 0) || (pg > 4095)) {
					panic("acr-compile-a64: malformed sub-i12 sp immediate")
				} else {
					return (pg * 4096)
				}
			} else if ((alEq(op, alSym("sub-ext")) ||
					alEq(op, alSym("add-ext")) ||
					alEq(op, alSym("sub-r")) ||
					alEq(op, alSym("subs-i")) ||
					alEq(op, alSym("subs-i12"))) &&
				alEqual(nth(1, ins), 31)) {
				panic(alCat("acr-compile-a64: unresolvable dynamic sp update: ", alStr(op)))
			} else {
				return 0
			}
		}()
		next := (acc + add)
		if (next > 1073741824) {
			panic("acr-compile-a64: frame stack claim exceeds 1 GiB limit")
		} else {
			return xaAcrA64UserFrameBytes(alTail(irList), next)
		}
	}
}

// Larger of the running maximum frame claim mf and the claim of one compiled AArch64 function IR.
// local
func xaAcrA64MaxFrame(mf any, irList any) any {
	fb := xaAcrA64UserFrameBytes(irList, 16)
	if (fb > mf) {
		return fb
	} else {
		return mf
	}
}

// Rewrite normalized ACR .data so the quad after (label "acr_max_frame") holds mf; fails closed
// when the label or its quad is missing (the runtime would otherwise size the guard for a 0 frame).
// local
func xaAcrA64PatchMaxFrame(xs any, mf any, acc any) any {
	if (xs == nil) {
		panic("acr-compile-a64: acr_max_frame missing from the ACR runtime .data")
	} else if (pairp(alHead(xs)) &&
		alEqual(alHead(alHead(xs)), 0) &&
		alEqual(nth(1, alHead(xs)), "acr_max_frame")) {
		if (pairp(alTail(xs)) && pairp(alHead(alTail(xs))) && alEqual(alHead(alHead(alTail(xs))), 46)) {
			return xaAppendFast(reverse(acc), alCons(alHead(xs), alCons([]any{46, mf}, alTail(alTail(xs)))))
		} else {
			panic("acr-compile-a64: acr_max_frame is not followed by a quad")
		}
	} else {
		return xaAcrA64PatchMaxFrame(alTail(xs), mf, alCons(alHead(xs), acc))
	}
}

// Walk newly prepended cmod data entries (from cur down to stop-tail) and map each xjtbl_* label
// to its list of target label strings for exact post-RA AArch64 jump-table CFG verification.
// local
func xaAcrA64ExtractJtbls(cur any, stopTail any, tgts any, acc any) any {
	if ((cur == nil) || alEq(cur, stopTail)) {
		return acc
	} else {
		it := alHead(cur)
		op := func() any { if pairp(it) { return alHead(it) }; return -1 }()
		if (op == 47) {
			return xaAcrA64ExtractJtbls(alTail(cur), stopTail, alCons(nth(1, it), tgts), acc)
		} else if ((op == 0) && stringp(nth(1, it)) && alTruthy(xaAcrA64StartsWithP(nth(1, it), "xjtbl_"))) {
			return xaAcrA64ExtractJtbls(alTail(cur), stopTail, nil, xaSbPut(nth(1, it), tgts, acc))
		} else {
			return xaAcrA64ExtractJtbls(alTail(cur), stopTail, nil, acc)
		}
	}
}

// Run post-RA AArch64 preemption CFG verification on one compiled user function when preempt-p is truthy.
// local
func xaAcrA64VerifyUserIr(fname any, irList any, jtblMap any, preemptP any) any {
	if (preemptP == nil) {
		return true
	} else {
		vr := xaAcrVerifyPostRaCfgA64Opts(fname, irList, jtblMap)
		if (pairp(vr) && alTruthy(alHead(vr))) {
			return true
		} else {
			panic(alCat("acr-compile-a64: post-RA AArch64 CFG verification failed in ", fname))
		}
	}
}

// Compile a list of user AIR-L functions to AArch64 IR via stock xa-be-a64-compile-fn-with-tgt-sv,
// verify post-RA CFG when preempt-p is truthy, track the max frame size, and stream into one chunk.
// local
func xaAcrA64CompileUserLoop(funcs any, fnLblMap any, dataMap any, cmod any, preemptP any, target any, sst any, mf any, svM any) any {
	if (funcs == nil) {
		return []any{xaBeA64StreamFinishChunk(sst), cmod, mf}
	} else {
		afn := alHead(funcs)
		fname := xaAirFnName(afn)
		oldData := xaCmodXcmdata(cmod)
		res := xaBeA64CompileFnWithTgtSv(afn, fnLblMap, dataMap, cmod, nil, nil, target, svM)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList0 := nth(0, payload)
			irList := func() any { if alTruthy(preemptP) { return xaAcrInlinePollA64(irList0, fname) }; return irList0 }()
			newCmod := nth(1, payload)
			jtblMap := func() any { if alTruthy(preemptP) { return xaAcrA64ExtractJtbls(xaCmodXcmdata(newCmod), oldData, nil, map[any]any{}) }; return nil }()
			xaAcrA64VerifyUserIr(fname, irList, jtblMap, preemptP)
			return xaAcrA64CompileUserLoop(
				alTail(funcs),
				fnLblMap,
				dataMap,
				xaBeA64CmodResetCode(newCmod),
				preemptP,
				target,
				xaBeA64StreamAddFnIr(xaBeA64QsGuardFnIr(irList, newCmod, cmod), 0, sst),
				xaAcrA64MaxFrame(mf, irList),
				svM,
			)
		}
	}
}

// Parallel AArch64 ACR user codegen worker: compiles, post-RA verifies, tracks max frame, and packs one chunk.
func xaAcrA64ParCompileUserChunk(task any) any {
	baseId := nth(0, task)
	chunkFuncs := nth(1, task)
	cmod := nth(2, task)
	fnLblMap := nth(3, task)
	dataMap := nth(4, task)
	preemptP := nth(5, task)
	svM := nth(6, task)
	m0 := xaBeA64CmodChunkInit(cmod, baseId)
	r := xaAcrA64CompileUserLoop(
		chunkFuncs,
		fnLblMap,
		dataMap,
		m0,
		preemptP,
		xaAirRaTargetA64(),
		xaBeA64StreamNew(0, nil),
		0,
		svM,
	)
	return xaAirOk(r)
}

// Fold the maximum frame byte claim across all parallel AArch64 worker chunk results.
// local
func xaAcrA64FoldChunkMf(resVec any, i any, n any, mf any) any {
	if (i >= n) {
		return mf
	} else {
		cr := alAt(resVec, i)
		if alTruthy(xaAirErrP(cr)) {
			panic(alTail(cr))
		} else {
			cmf := nth(2, alTail(cr))
			return xaAcrA64FoldChunkMf(
				resVec,
				alWrap((i + 1)),
				n,
				func() any { if (cmf > mf) { return cmf }; return mf }(),
			)
		}
	}
}

// Compile a possibly empty list of user AIR-L functions into (list chunks cmod max-frame-bytes),
// parallelizing across pmap-vec workers when >= 16 functions exist.
// local
func xaAcrA64CompileUserChunks(funcs any, fnLblMap any, dataMap any, cmod any, preemptP any, target any, mf any, svM any) any {
	if (funcs == nil) {
		return []any{nil, cmod, mf}
	} else {
		nfuncs := xaListLen(funcs)
		if ((nfuncs >= 16) && (xaCmodSandboxP(cmod) == nil)) {
			nworkers := func() any { if (nfuncs >= 24) { return 8 }; return 4 }()
			cmodw := xaAirStripCmodWorker(cmod, xaCmodXcmprof(cmod))
			id0 := xaCmodXcmid(cmod)
			idStep := 10000000
			tasks := xaAirSplitChunksRr(funcs, nworkers, id0, idStep, cmodw, fnLblMap, dataMap, preemptP, svM)
			resVec := pmapVec(xaAcrA64ParCompileUserChunk, tasks)
			mf1 := xaAcrA64FoldChunkMf(resVec, 0, nworkers, mf)
			newId := (id0 + ((nworkers + 1) * idStep))
			mres := xaBeA64ParMergePackedRes(
				resVec,
				0,
				nworkers,
				cmod,
				newId,
				nil,
				xaCmodXcmsyms(cmod),
				xaCmodXcmsymord(cmod),
				xaCmodXcmstrs(cmod),
				xaCmodXcmstrord(cmod),
				xaCmodXcmbigs(cmod),
				xaCmodXcmbigord(cmod),
				xaCmodXcmquos(cmod),
				xaCmodXcmdata(cmod),
			)
			if alTruthy(xaAirErrP(mres)) {
				panic(alTail(mres))
			} else {
				pl := alTail(mres)
				return []any{nth(0, pl), nth(1, pl), mf1}
			}
		} else {
			r := xaAcrA64CompileUserLoop(
				funcs,
				fnLblMap,
				dataMap,
				cmod,
				preemptP,
				target,
				xaBeA64StreamNew(0, nil),
				mf,
				svM,
			)
			return []any{[]any{nth(0, r)}, nth(1, r), nth(2, r)}
		}
	}
}

// Route AArch64 rt_gc_entry's bl from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
// local
func xaAcrA64GcRunGate(ir any, seen any, acc any) any {
	if (ir == nil) {
		if alTruthy(seen) {
			return reverse(acc)
		} else {
			panic("acr-compile-a64: rt_gc_entry bl to rt_gc_run missing")
		}
	} else if alEqual(alHead(ir), []any{alSym("bl"), "rt_gc_run"}) {
		return xaAcrA64GcRunGate(alTail(ir), true, alCons([]any{alSym("bl"), "rt_acr_gc_run"}, acc))
	} else {
		return xaAcrA64GcRunGate(alTail(ir), seen, alCons(alHead(ir), acc))
	}
}

// Compile user Alien forms with the bundled ACR green-actor runtime into a packed Linux AArch64
// static ELF64 binary. Runs the shared ACR front half (stage 1 + audit/rewrite/preempt pass), validates
// the AArch64 ACR manifest + ASM IR, live-lowers only reachable optional Alien-S v2 routines for "aarch64",
// verifies AIR + ASM call signatures + post-RA AArch64 CFG, tree-shakes stock AArch64 RT, and links packed ELF64.
// caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-a64-link` capture.
// !caps: (!jit !io !try)
func xaAcrCompileUserFormsA64(forms any, o2P any, preemptP any, capsStr any, contracts any, dbg any) any {
	fr := xaAcrFrontOpts(
		forms,
		o2P,
		preemptP,
		"acr-compile-a64: JIT-host compilation is not supported by the ACR runtime",
		capsStr,
		contracts,
		dbg,
	)
	topFn := nth(0, fr)
	fnLblMap0 := nth(1, fr)
	cmod0b := nth(2, fr)
	dataMap := nth(3, fr)
	lmod1 := nth(4, fr)
	bcloRefs1 := nth(5, fr)
	fnLblMap := xaAcrParBcloFnLbls(xaAcrReactorBcloFnLbls(xaAcrDioBcloFnLbls(xaAcrRtBcloFnLbls(fnLblMap0))))
	a64AsmIr := xaAcrA64FullAsmIr()
	man := xaAcrA64Manifest(a64AsmIr)
	manifest := xaAcrPrepareManifest(man)
	stockRaw := alTail(manifest)
	vr := alHead(manifest)
	if (!alTruthy(xaAcrOkP(vr))) {
		panic(alTail(vr))
	} else if (!(xaAcrManBridgeMap(man) == nil)) {
		panic("acr-compile-a64: unexpected bridge-map in bundled AArch64 ACR runtime manifest")
	} else {
		vv := alTail(vr)
		optData := nth(0, vv)
		optRforms0 := nth(1, vv)
		optSigs := nth(2, vv)
		optLbls := nth(3, vv)
		dataNorm0 := nth(5, vv)
		userLfuncs := xaAirModFuncs(lmod1)
		uRefs0 := xaAirRtShakeScanModFns(userLfuncs, nil)
		hasStPut := xaAcrRefsHasP("rt_b_recv_stash_put", uRefs0)
		hasStTake := xaAcrRefsHasP("rt_b_recv_stash_take", uRefs0)
		optUserRefs0 := xaAcrAddStashOptRefs(
			uRefs0,
			func() any { if (bcloRefs1 == nil) { return uRefs0 }; return xaRevPrepend(bcloRefs1, uRefs0) }(),
		)
		optUserRefs1 := alCons("rt_acr_gc_run", optUserRefs0)
		optUserRefs := func() any { if alTruthy(preemptP) { return alCons("rt_acr_poll_slow", optUserRefs1) }; return optUserRefs1 }()
		asmOptRefs := xaAcrScanA64AsmRefs(a64AsmIr, nil)
		shaken := xaAcrShakeOptBundle(optRforms0, dataNorm0, asmOptRefs, optUserRefs, fnLblMap, "aarch64")
		optRforms := nth(0, shaken)
		dataNorm := nth(1, shaken)
		mergedSigs := xaAcrMergeMap(optSigs, nth(2, stockRaw))
		mergedLbls := xaAcrMergeMap(optLbls, nth(3, stockRaw))
		optFns0 := xaAirRtLowerRoutines(optRforms, nth(3, shaken), mergedSigs)
		optFns := xaAirLFixEffectsOpts(optFns0, true)
		_asmOk := xaAcrA64CheckAsmCalls(optFns, xaAcrManAsmRoots(man))
		optLmod := xaAirMkMod(xaAcrManName(man), optData, optFns, []any{"privileged"})
		ver := xaAcrVerifyModPar(optLmod, true)
		if (nth(0, ver) == nil) {
			panic(alCat("acr-compile-a64: optional AIR verification failed: ", xaBeA64JoinErrs(nth(1, ver))))
		} else {
			cmod0p := xaBeA64CmodWithDotprod(
				xaBeA64CmodWithLse(xaAirPreinternDataLoop(xaAirModData(lmod1), cmod0b), xaBeA64CliLseP()),
				xaBeA64CliDotprodP(),
			)
			fSp := xaAirSplitTopFn(userLfuncs, topFn, xaCmodXcmfuns(cmod0p), nil, nil)
			raTgt := xaAirRaTargetA64()
			svM := xaBeA64ComputeSvLbls(userLfuncs, fnLblMap)
			uPr := xaAcrA64CompileUserChunks(alHead(fSp), fnLblMap, dataMap, cmod0p, preemptP, raTgt, 0, svM)
			uChunks := nth(0, uPr)
			cmod0c1 := nth(1, uPr)
			tPr := xaAcrA64CompileUserChunks(
				alTail(fSp),
				fnLblMap,
				dataMap,
				cmod0c1,
				preemptP,
				raTgt,
				nth(2, uPr),
				svM,
			)
			topChunks := nth(0, tPr)
			cmod0c := nth(1, tPr)
			mf := nth(2, tPr)
			bcloTbl := xaAirRtBcloTable()
			bcloRefs2 := xaBeA64MergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(optLmod, cmod0c))
			bcloFlbls := xaBeA64CollectBcloFlbls(bcloRefs2, bcloTbl, nil)
			uRefs1 := xaAcrDropStashRefs(xaAirRtShakeScanModFns(optFns, uRefs0), nil)
			asmRefs := xaAcrRtStockAsmRefs()
			uRefs := func() any { if (asmRefs == nil) { return uRefs1 }; return xaAppendFast(asmRefs, uRefs1) }()
			extraRoots := xaAppendFast(uRefs, xaBeA64ExtraRoots(cmod0c, bcloFlbls, nil))
			rtPr := xaAirRtShakenModAndLblMapOpts("aarch64", nil, extraRoots, nil)
			rtMod := alHead(rtPr)
			rtFnLblMap := alTail(rtPr)
			bcloRefs3 := xaBeA64MergeBclos(bcloRefs2, xaAirRtCollectBcloRefs(rtMod, cmod0c))
			rtModData := xaAirModData(rtMod)
			rtDm := xaBeA64BuildDataMapLoop(rtModData, map[any]any{})
			cmod0r := xaAirPreinternDataLoop(rtModData, cmod0c)
			rtRes := xaBeA64CompileModPackedPar(xaAirModFuncs(rtMod), rtFnLblMap, rtDm, cmod0r, nil, nil)
			rtPl := func() any { if alTruthy(xaAirErrP(rtRes)) { return func() any { panic(alTail(rtRes)) }() }; return alTail(rtRes) }()
			rtChunks := nth(0, rtPl)
			cmod1 := xaBeA64CmodResetCode(nth(1, rtPl))
			optDm := xaBeA64BuildDataMapLoop(optData, map[any]any{})
			cmod1p := xaAirPreinternDataLoop(optData, cmod1)
			optRes := xaBeA64CompileModPackedPar(optFns, mergedLbls, optDm, cmod1p, nil, nil)
			optPl := func() any { if alTruthy(xaAirErrP(optRes)) { return func() any { panic(alTail(optRes)) }() }; return alTail(optRes) }()
			optChunks := nth(0, optPl)
			cmod2 := xaBeA64CmodResetCode(nth(1, optPl))
			stA640 := func() any { if alTruthy(hasStPut) { return []any{[]any{alSym("lbl"), "rt_b_recv_stash_put"}, []any{alSym("b"), "rt_acr_recv_stash_put"}} }; return nil }()
			stA64 := func() any {
				if alTruthy(hasStTake) {
					return xaAppendFast(
						stA640,
						[]any{[]any{alSym("lbl"), "rt_b_recv_stash_take"}, []any{alSym("b"), "rt_acr_recv_stash_take"}},
					)
				} else {
					return stA640
				}
			}()
			asmChunk := xaBeA64StreamFinishChunk(
				xaBeA64StreamAddFnIr(
					xaAppendFast(stA64, xaAcrShakeAsm(a64AsmIr, alSym("lbl"), shaken)),
					0,
					xaBeA64StreamNew(0, nil),
				),
			)
			ipr := xaBeA64InitProgramIr(cmod2, topFn, fnLblMap)
			modf := alHead(ipr)
			initIr := alTail(ipr)
			bcloRefsF := xaBeA64MergeBclos(bcloRefs3, xaAirRtCollectBcloRefs(nil, modf))
			jitStubs := xaBeA64UnusedJitCliStubs(rtMod)
			pfxIr := xaAppendFast(xaAcrA64GcRunGate(xaBeA64TrampolineIr(), nil, nil), jitStubs)
			pfxChunk := xaBeA64StreamFinishChunk(xaBeA64StreamAddFnIr(pfxIr, 0, xaBeA64StreamNew(0, nil)))
			initChunk := xaBeA64StreamFinishChunk(xaBeA64StreamAddFnIr(initIr, 0, xaBeA64StreamNew(0, nil)))
			codeChunks := alCons(pfxChunk, xaAppendFast(
				rtChunks,
				xaAppendFast(optChunks, alCons(asmChunk, xaAppendFast(uChunks, alCons(initChunk, topChunks)))),
			))
			rtData := xaBeA64RtDataForOpts(bcloRefsF, nil)
			dataSplit := xaAcrUringSplitData(dataNorm)
			acrData := alCons([]any{alSym("align8")}, xaBeA64X86dataToA64Loop(xaAcrA64PatchMaxFrame(alHead(dataSplit), mf, nil), nil))
			udata := xaBeA64X86dataToA64Loop(xaAppendFast(xaBuildUserData(modf), alTail(dataSplit)), nil)
			return xaDwarfA64Link(modf, codeChunks, rtData, xaAppendFast(acrData, udata), nil)
		}
	}
}

// Compile user Alien forms with the preemptive AArch64 ACR runtime at -O1 into a packed ELF64.
// !caps: (!jit !io !try)
func xaAcrCompileA64ElfPacked(forms any) any {
	return xaAcrCompileUserFormsA64(forms, nil, true, "all", nil, nil)
}

// Compile user Alien forms with the preemptive AArch64 ACR runtime at -O2 into a packed ELF64.
// !caps: (!jit !io !try)
func xaAcrCompileA64ElfO2Packed(forms any) any {
	return xaAcrCompileUserFormsA64(forms, true, true, "all", nil, nil)
}

// Compile user Alien forms with the cooperative (no-preempt ablation) AArch64 ACR runtime at -O1.
// !caps: (!jit !io !try)
func xaAcrCompileA64ElfCoopPacked(forms any) any {
	return xaAcrCompileUserFormsA64(forms, nil, nil, "all", nil, nil)
}

// Options entry of the AArch64 ACR ELF build, with the arguments of `xa-acr-compile-elf-opts`; `-g` flags the module
// `:dbg` as the stock AArch64 `-g` build does and returns the ELF bytes with DWARF 4, AArch64 CFI and `.symtab`.
// !caps: (!jit !io !fs-ro !try)
func xaAcrCompileA64ElfOpts(forms any, o2P any, preemptP any, rtQosP any, capsStr any, contracts any, dbg any) any {
	r := xaAcrCompileUserFormsA64(
		func() any { if alTruthy(rtQosP) { return xaAcrRtQosStampForms(forms) }; return forms }(),
		o2P,
		preemptP,
		func() any { if stringp(capsStr) { return capsStr }; return "all" }(),
		contracts,
		(!(dbg == nil)),
	)
	if (dbg == nil) {
		return r
	} else if (vecp(r) && alEq(alAt(r, 0), alSym("xa-dwarf-capture"))) {
		return xaDwarfElfFromCapture(r, dbg, true)
	} else {
		panic("-g: internal error: the ACR AArch64 pipeline dropped the debug-info request")
	}
}

// Assert that xa-acr-verify-post-ra-cfg-a64 rejects a mutant AArch64 IR list fail-closed.
// local
// !caps: !try
func xaAcrA64StExpectCfgErr(label any, fnName any, ir any) any {
	r := xaTry(
		func() any {
			return xaAcrVerifyPostRaCfgA64(fnName, ir)
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		panic(alCat("acr-a64-selftest: expected CFG reject for ", label, ", but passed"))
	} else {
		return true
	}
}

// Like xa-acr-a64-st-expect-cfg-err, verifying with the exact jump-table map jm and requiring an acr-cfg-a64 reject
// whose message contains needle.
// local
// !caps: !try
func xaAcrA64StExpectCfgErrJt(label any, fnName any, ir any, jm any, needle any) any {
	r := xaTry(
		func() any {
			return xaAcrVerifyPostRaCfgA64Opts(fnName, ir, jm)
		},
	)
	if (alEq(alAt(r, 0), alSym("err")) &&
		alTruthy(xaAcrA64StartsWithP(alAt(r, 1), "acr-cfg-a64:")) &&
		(stringFind(alAt(r, 1), needle, 0) >= 0)) {
		return true
	} else {
		panic(alCat("acr-a64-selftest: expected CFG reject containing \"", needle, "\" for ", label, ": ", formatSexp(r)))
	}
}

// Lower optional ACR routines for target td and verify AIR together with PAL routines when td uses PAL syscall bridges.
// local
func xaAcrA64LowerAndVerifyOpt(man any, optData any, optRforms any, mergedSigs any, td any) any {
	optFns0 := xaAirRtLowerRoutines(optRforms, td, mergedSigs)
	palFns := func() any { if alTruthy(xaAirRtTargetPalSysP(td)) { return xaAirRtLowerRoutines(xaAirRtPalRoutines(), td, mergedSigs) }; return nil }()
	allFns := xaAirLFixEffectsOpts(xaAppendFast(optFns0, palFns), true)
	optFns := xaAcrA64TakeN(allFns, xaListLen(optFns0), nil)
	_asmOk := xaAcrA64CheckAsmCalls(optFns, xaAcrManAsmRoots(man))
	vdata := func() any {
		if alTruthy(xaAirRtTargetPalSysP(td)) {
			return xaAppendFast(
				optData,
				alHead(xaAirRtSplitModItems(
					xaAppendFast(xaAirRtPalData(), xaAppendFast(xaAirRtW1sData(), xaAirRtW2sData())),
					nil,
					nil,
				)),
			)
		} else {
			return optData
		}
	}()
	vmod := xaAirMkMod(xaAcrManName(man), vdata, allFns, []any{"privileged"})
	ver := xaAirVerifyModOpts(vmod, true)
	if (nth(0, ver) == nil) {
		panic(alCat("acr-compile-a64: optional AIR verification failed: ", xaBeA64JoinErrs(nth(1, ver))))
	} else {
		return alCons(optFns, xaAirMkMod(xaAcrManName(man), optData, optFns, []any{"privileged"}))
	}
}

// Return the first n elements of xs tail-recursively.
// local
func xaAcrA64TakeN(xs any, n any, acc any) any {
	if ((n <= 0) || (xs == nil)) {
		return reverse(acc)
	} else {
		return xaAcrA64TakeN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Compile user AIR-L functions to AArch64 IR lists for an ACR object, verifying the post-RA preemption CFG
// when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
// local
func xaAcrA64ObjCompileUser(funcs any, fnLblMap any, dataMap any, cmod any, preemptP any, raTgt any, svM any, irs any, mf any) any {
	if (funcs == nil) {
		return []any{cmod, irs, mf}
	} else {
		afn := alHead(funcs)
		fname := xaAirFnName(afn)
		oldData := xaCmodXcmdata(cmod)
		res := xaBeA64CompileFnWithTgtSv(afn, fnLblMap, dataMap, cmod, nil, nil, raTgt, svM)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList0 := nth(0, payload)
			irList := func() any { if alTruthy(preemptP) { return xaAcrInlinePollA64(irList0, fname) }; return irList0 }()
			newCmod := nth(1, payload)
			jtblMap := func() any { if alTruthy(preemptP) { return xaAcrA64ExtractJtbls(xaCmodXcmdata(newCmod), oldData, nil, map[any]any{}) }; return nil }()
			xaAcrA64VerifyUserIr(fname, irList, jtblMap, preemptP)
			return xaAcrA64ObjCompileUser(
				alTail(funcs),
				fnLblMap,
				dataMap,
				xaBeA64CmodResetCode(newCmod),
				preemptP,
				raTgt,
				svM,
				alCons(irList, irs),
				xaAcrA64MaxFrame(mf, irList),
			)
		}
	}
}

// Point the AArch64 `<pfx>alien_lib_shutdown` lifecycle wrapper at rt_acr_lib_shutdown when gate-p (every ACR library),
// which stops and joins every ACR thread before the stock teardown (or fails closed with -1).
func xaAcrLibShutdownGateA64(gateP any, ir any, acc any) any {
	if (!alTruthy(gateP)) {
		return ir
	} else if (ir == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ir), []any{alSym("b"), "rt_lib_shutdown"}) {
		return xaAcrLibShutdownGateA64(
			gateP,
			alTail(ir),
			alCons([]any{alSym("b"), "rt_acr_lib_shutdown"}, acc),
		)
	} else {
		return xaAcrLibShutdownGateA64(gateP, alTail(ir), alCons(alHead(ir), acc))
	}
}

// Validate and resolve a target descriptor for AArch64 ACR .o emission, rejecting unknown and non-AArch64 targets.
func xaAcrA64CheckObjTarget(td any) any {
	td1 := func() any { if stringp(td) { return xaTgtLookup(td) }; return td }()
	if (td1 == nil) {
		panic(alCat("acr-compile-a64-obj: unknown target: ", alStr(td)))
	} else if (!(alEqual(xaTgtIsa(td1), "aarch64"))) {
		panic(alCat("acr-compile-a64-obj: not an AArch64 target: ", alStr(td)))
	} else if (!(alTruthy(xaTgtAppleP(td1)) || alTruthy(xaTgtLinuxP(td1)) || alTruthy(xaTgtAndroidP(td1)))) {
		panic(alCat("acr-compile-a64-obj: ACR is not supported on target ", xaTgtName(td1), " (supported AArch64 ACR targets: aarch64-linux, aarch64-linux-android, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"))
	} else {
		return td1
	}
}

// Compile user Alien forms with the AArch64 ACR runtime into a relocatable .o (Mach-O on Apple with the kqueue
// reactor, pthread trampoline and zero svc; ELF64 on Linux; ELF64 on Android with the Linux epoll reactor, Bionic
// pthread_create threads and zero TPIDR_EL0 writes). Mirrors xa-acr-compile-user-forms-a64 (optional
// routine shaking, post-RA CFG checks, acr_max_frame patch) and xa-obj-finish-a64 (object layout, .bss split);
// nursery-bytes (--gc-size, xa-obj-main-nursery-bytes-td) sizes the main TC nursery of a non-library entry point.
// !caps: (!jit !io !try)
func xaAcrCompileA64ObjTd(forms any, td any, o2P any, preemptP any, libP any, libPfx any, nurseryBytes any) any {
	return xaAcrCompileA64ObjTdFpc(forms, td, o2P, preemptP, libP, libPfx, nurseryBytes, nil)
}

// `xa-acr-compile-a64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// !caps: (!jit !io !try)
func xaAcrCompileA64ObjTdFpc(forms any, td any, o2P any, preemptP any, libP any, libPfx any, nurseryBytes any, fpContract any) any {
	td0 := xaAcrA64CheckObjTarget(td)
	td1 := xaAcrLibTd(td0, alOr(libP, func() any { return xaTgtIosP(td0) }))
	appleP := xaTgtAppleP(td1)
	androidP := xaTgtAndroidP(td1)
	pthreadP := alOr(appleP, func() any { return androidP })
	libP1 := alOr(libP, func() any { return xaTgtIosP(td1) })
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	s1 := xaAirM4bStage1UserMtFpc(
		forms,
		"all",
		true,
		true,
		o2P,
		xaMtOptsMkCli(td1, true, libP1, pfx, nil, nil, xaBeA64CliLseP()),
		preemptP,
		fpContract,
	)
	topFn := nth(0, s1)
	fnLblMap0 := nth(1, s1)
	cmod0b := nth(2, s1)
	dataMap := nth(3, s1)
	lmod0 := nth(4, s1)
	usesJitP := nth(5, s1)
	bcloRefs0 := nth(6, s1)
	if alTruthy(usesJitP) {
		panic("acr-compile-a64-obj: JIT-host compilation is not supported by the ACR runtime")
	} else {
		passRes := xaAcrAuditAndRewriteMod(lmod0, cmod0b, bcloRefs0, preemptP)
		lmod1 := nth(0, passRes)
		bcloRefs1 := nth(1, passRes)
		fnLblMap := xaAcrAllBcloFnLbls(fnLblMap0)
		a64AsmIr := xaAcrA64FullAsmIrFor(td1)
		man := xaAcrA64ManifestFor(a64AsmIr, td1)
		manifest := xaAcrPrepareManifest(man)
		stockRaw := alTail(manifest)
		vr := alHead(manifest)
		if (!alTruthy(xaAcrOkP(vr))) {
			panic(alTail(vr))
		} else if (!(xaAcrManBridgeMap(man) == nil)) {
			panic("acr-compile-a64-obj: unexpected bridge-map in bundled AArch64 ACR runtime manifest")
		} else {
			vv := alTail(vr)
			optData := nth(0, vv)
			optRforms0 := nth(1, vv)
			optSigs := nth(2, vv)
			optLbls := nth(3, vv)
			dataNorm0 := nth(5, vv)
			userLfuncs := xaAirModFuncs(lmod1)
			uRefs0 := xaAirRtShakeScanModFns(userLfuncs, nil)
			optUserRefs := xaAcrLibUserRefs(
				libP1,
				xaAcrAddCoreOptRoots(
					preemptP,
					func() any { if (bcloRefs1 == nil) { return uRefs0 }; return xaRevPrepend(bcloRefs1, uRefs0) }(),
				),
			)
			asmOptRefs := xaAcrScanA64AsmRefs(a64AsmIr, nil)
			shaken := xaAcrShakeOptBundle(optRforms0, dataNorm0, asmOptRefs, optUserRefs, fnLblMap, td1)
			optRforms := nth(0, shaken)
			dataNorm := nth(1, shaken)
			mergedSigs := xaAcrMergeMap(optSigs, nth(2, stockRaw))
			mergedLbls := xaAcrLibLbls(libP1, xaAcrMergeMap(optLbls, nth(3, stockRaw)))
			lvPr := xaAcrA64LowerAndVerifyOpt(man, optData, optRforms, mergedSigs, td1)
			optFns := alHead(lvPr)
			optLmod := alTail(lvPr)
			cmod0p := xaAirPreinternDataLoop(xaAirModData(lmod1), cmod0b)
			raTgt := xaAirRaTargetA64()
			svM := xaBeA64ComputeSvLbls(userLfuncs, fnLblMap)
			ur := xaAcrA64ObjCompileUser(userLfuncs, fnLblMap, dataMap, cmod0p, preemptP, raTgt, svM, nil, 0)
			cmod0c := nth(0, ur)
			uIrs := reverse(nth(1, ur))
			mf := nth(2, ur)
			bcloTbl := xaAirRtBcloTable()
			bcloRefs2 := xaBeA64MergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(optLmod, cmod0c))
			bcloFlbls := xaBeA64CollectBcloFlbls(bcloRefs2, bcloTbl, nil)
			uRefs1 := xaAirRtShakeScanModFns(optFns, uRefs0)
			asmRefs := xaAcrRtStockAsmRefs()
			uRefs := func() any { if (asmRefs == nil) { return uRefs1 }; return xaAppendFast(asmRefs, uRefs1) }()
			ffi := xaCmodFfi(cmod0b)
			exts := func() any { if pairp(ffi) { return alHead(ffi) }; return nil }()
			exps := func() any { if pairp(ffi) { return alTail(ffi) }; return nil }()
			cbs := xaFfiCollectCallbacks(cmod0b)
			hasFfi := ((!(exps == nil)) || (!(exts == nil)) || (!(cbs == nil)))
			ebRoots := func() any { if alTruthy(libP1) { return xaFfiEbRtRoots() }; return nil }()
			extraRoots := xaObjA64DarwinMainRoots(
				appleP,
				libP1,
				xaAppendFast(ebRoots, xaAppendFast(uRefs, xaObjRtRootsFor(cmod0c, libP1, hasFfi, bcloFlbls))),
			)
			rtPr := xaAirRtShakenModAndLblMapOpts(td1, nil, extraRoots, nil)
			rtMod := alHead(rtPr)
			rtFnLblMap := xaAcrLibRtLbls(libP1, mergedLbls, alTail(rtPr))
			bcloRefs3 := xaBeA64MergeBclos(bcloRefs2, xaAirRtCollectBcloRefs(rtMod, cmod0c))
			rtModData := xaAirModData(rtMod)
			rtDm := xaBeA64BuildDataMapLoop(rtModData, map[any]any{})
			cmod0r := xaAirPreinternDataLoop(rtModData, cmod0c)
			pswap := xaObjA64ApplePthreadSwap(pthreadP, xaAirModFuncs(rtMod))
			rtFns := alHead(pswap)
			rr := xaObjA64CompileFns(rtFns, rtFnLblMap, rtDm, cmod0r, raTgt, nil)
			cmod1 := alHead(rr)
			rtIrs := alTail(rr)
			optDm := xaBeA64BuildDataMapLoop(optData, map[any]any{})
			cmod1p := xaAirPreinternDataLoop(optData, cmod1)
			or1 := xaObjA64CompileFns(optFns, mergedLbls, optDm, cmod1p, raTgt, nil)
			cmod2 := alHead(or1)
			optIrs := alTail(or1)
			ipr := xaBeA64InitProgramIr(cmod2, topFn, fnLblMap)
			modf := alHead(ipr)
			initIr := alTail(ipr)
			bcloRefsF := xaBeA64MergeBclos(bcloRefs3, xaAirRtCollectBcloRefs(nil, modf))
			trampIr := xaAppendFast(
				xaAcrA64GcRunGate(
					xaObjA64RtTramps(pthreadP, alOr(libP1, func() any { return hasFfi })),
					nil,
					nil,
				),
				alTail(pswap),
			)
			expIr := xaObjA64EmitTrampsIndexed(exps, pfx, td1, fnLblMap, libP1, nil, xaBeA64UseLseP(cmod0b), nil)
			cbIr := xaBeA64EmitCallbackTrampsLse(cbs, libP1, td1, fnLblMap, xaBeA64UseLseP(cmod0b))
			saP := xaObjSaAnchorP(libP1, exps, cbs)
			mainIr0 := func() any {
				if alTruthy(libP1) {
					return nil
				} else if alTruthy(appleP) {
					return xaBeA64EmitDarwinMainSized(xaObjPickEntryLbl(fnLblMap), td1, nurseryBytes)
				} else {
					return xaBeA64EmitLinuxCMain(xaObjPickEntryLbl(fnLblMap), nurseryBytes)
				}
			}()
			entryIr := func() any {
				if alTruthy(libP1) {
					return xaAcrLibShutdownGateA64(true, xaBeA64EmitLibLifecycleWrappers(pfx), nil)
				} else if alTruthy(saP) {
					return xaObjA64SaAnchorMain(mainIr0)
				} else {
					return mainIr0
				}
			}()
			codeAll := xaObjFlattenIrsRev(
				[]any{
					entryIr,
					expIr,
					cbIr,
					trampIr,
					func() any { if alTruthy(appleP) { return nil }; return xaBeA64EmitPthreadStartTramp() }(),
					a64AsmIr,
					xaObjFlattenIrsRev(rtIrs, nil),
					xaObjFlattenIrsRev(optIrs, nil),
					xaObjFlattenIrsRev(uIrs, nil),
					initIr,
				},
				nil,
			)
			rtSplit := xaRtBssSplit(
				xaAppendFast(xaBeA64RtDataForOptsTgt(bcloRefsF, nil, td1, nil), xaBeA64RtDataPal(appleP)),
				alSym("lbl"),
				alSym("zeros"),
			)
			dataSplit := xaAcrUringSplitData(dataNorm)
			acrData := alCons([]any{alSym("align8")}, xaBeA64X86dataToA64Loop(
				xaAcrA64PatchMaxFrame(
					alHead(dataSplit),
					func() any { if (mf > 4096) { return mf }; return 4096 }(),
					nil,
				),
				nil,
			))
			udata0 := xaBeA64X86dataToA64Loop(xaBuildUserData(modf), nil)
			udata := xaAppendFast(
				func() any { if alTruthy(saP) { return xaAppendFast(udata0, xaObjA64SaAnchorData()) }; return udata0 }(),
				xaBeA64X86dataToA64Loop(alTail(dataSplit), nil),
			)
			dataAll := xaAppendFast(alHead(rtSplit), xaAppendFast(acrData, udata))
			expCsyms := xaObjExportCSyms(exps, nil)
			gdefs := func() any { if alTruthy(libP1) { return xaAppendFast(xaFfiLifecycleNamesForTgt(pfx, td1), expCsyms) }; return alCons("main", expCsyms) }()
			opts := []any{
				alCons(alSym("lib-p"), libP1),
				alCons(alSym("lib-pfx"), pfx),
				alCons(alSym("minos"), nil),
				alCons(alSym("sdk"), nil),
				alCons(alSym("bss-lbls"), alTail(alTail(rtSplit))),
			}
			bundle := xaBeA64EmitObjBundle(codeAll, dataAll, alHead(alTail(rtSplit)), gdefs, nil, td1, opts)
			acrExts := xaAirRtPalExtNamesLoop(optRforms0, []any{"madvise", "_exit"})
			_xchk := xaObjCheckExts(xaObjBExts(bundle), xaObjStrSetLoop(acrExts, xaObjAllowedExtsTd(exts, td1)))
			return alCons(func() any { if alTruthy(appleP) { return xaObjMachoEmit(bundle) }; return xaObjElfEmit(bundle) }(), ffi)
		}
	}
}

// CLI entrypoint compiling an AArch64 ACR source file to a relocatable .o (e.g. Apple Mach-O with kqueue reactor);
// --gc-size sets the entry point's main nursery (16 KiB aligned on Apple).
// !caps: (!io !fs !try !jit)
func xaAcrCompileA64ObjCli() any {
	av := xaObjCliAfterDd(sysArgv())
	defaults := alPut(alPut(map[any]any{}, "target", "aarch64-apple-darwin"), "lib-prefix", "")
	opts := xaObjCliParse(av, defaults)
	tgt := alGet(opts, "target")
	outObj := alGet(opts, "out-obj")
	filePath := alGet(opts, "file")
	libP := (!(alGet(opts, "lib") == nil))
	libPfx := alGet(opts, "lib-prefix")
	o2 := alGet(opts, "o2")
	_chk1 := func() any { if (stringp(outObj) && (alLen(outObj) > 0)) { return true }; return func() any { panic("xa-acr-compile-a64-obj-cli: missing --out-obj <path.o>") }() }()
	_chk2 := func() any { if (stringp(filePath) && (alLen(filePath) > 0)) { return true }; return func() any { panic("xa-acr-compile-a64-obj-cli: missing --file <path.aln>") }() }()
	_chkLtc := func() any { if (!(alGet(opts, "lib-tc") == nil)) { return func() any { panic(alCat("Target error: --acr cannot be combined with --lib-tc=", alGet(opts, "lib-tc"))) }() }; return true }()
	_chkW64 := func() any { if alTruthy(alGet(opts, "win64-leaf-tier2")) { return func() any { panic("Target error: --acr cannot be combined with --win64-leaf-tier2") }() }; return true }()
	_chk3 := xaAcrA64CheckObjTarget(tgt)
	forms := xaObjReadFormsLoop([]any{filePath}, nil)
	return xaAcrObjWriteOutputs(
		opts,
		outObj,
		xaAcrCompileA64ObjTdFpc(
			forms,
			_chk3,
			o2,
			true,
			libP,
			libPfx,
			xaObjMainNurseryBytesTd(alGet(opts, "gc-size"), _chk3),
			alGet(opts, "fp-contract"),
		),
	)
}

// Check that an AArch64 ASM IR list contains zero raw svc instructions.
// local
func xaAcrA64IrHasSvcP(ir any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && alEq(alHead(alHead(ir)), alSym("svc"))) {
		return true
	} else {
		return xaAcrA64IrHasSvcP(alTail(ir))
	}
}

// True when AArch64 ASM IR contains an `msr TPIDR_EL0` or an svc preceded by `movz x8, #n` for n in nums.
// local
func xaAcrA64IrBadAndroidP(ir any, nums any, prev any) any {
	if (ir == nil) {
		return nil
	} else if (pairp(alHead(ir)) && alEq(alHead(alHead(ir)), alSym("msr-tpidr"))) {
		return true
	} else if (pairp(alHead(ir)) &&
		alEq(alHead(alHead(ir)), alSym("svc")) &&
		pairp(prev) &&
		alEq(alHead(prev), alSym("movz")) &&
		alEqual(nth(1, prev), 8) &&
		(!(member(nth(2, prev), nums) == nil))) {
		return true
	} else {
		return xaAcrA64IrBadAndroidP(alTail(ir), nums, alHead(ir))
	}
}

// Check that Android uses permitted instructions and passes manifest and AIR verification.
// local
func xaAcrA64StAndroid() any {
	andTd := xaTgtLookup("aarch64-linux-android")
	andAsmIr := xaAcrA64FullAsmIrFor(andTd)
	_andIr := func() any { if alTruthy(xaAcrA64IrBadAndroidP(andAsmIr, []any{220, 435, 425, 426, 427, 441}, nil)) { return func() any { panic("acr-a64-selftest: Android ACR ASM IR writes TPIDR_EL0 or issues a seccomp-blocked svc") }() }; return true }()
	andMan := xaAcrA64ManifestFor(andAsmIr, andTd)
	andVr := xaAcrValidateManifest(andMan)
	_andOk := func() any {
		if (!alTruthy(xaAcrOkP(andVr))) {
			panic(alCat("acr-a64-selftest: Android manifest failed: ", alTail(andVr)))
		} else {
			avv := alTail(andVr)
			araw := xaAirRtFullRawAndLblMap()
			asigs := xaAcrMergeMap(nth(2, avv), nth(2, araw))
			_alv := xaAcrA64LowerAndVerifyOpt(andMan, nth(0, avv), nth(1, avv), asigs, andTd)
			return true
		}
	}()
	return _andOk
}

// Check that Darwin uses no svc instructions and passes manifest and AIR verification.
// local
func xaAcrA64StDarwin() any {
	darwinTd := xaTgtLookup("aarch64-apple-darwin")
	darwinAsmIr := xaAcrA64FullAsmIrFor(darwinTd)
	_noSvc := func() any { if alTruthy(xaAcrA64IrHasSvcP(darwinAsmIr)) { return func() any { panic("acr-a64-selftest: Apple ACR ASM IR must contain zero svc instructions") }() }; return true }()
	darwinMan := xaAcrA64ManifestFor(darwinAsmIr, darwinTd)
	darwinVr := xaAcrValidateManifest(darwinMan)
	_dOk := func() any {
		if (!alTruthy(xaAcrOkP(darwinVr))) {
			panic(alCat("acr-a64-selftest: Darwin manifest failed: ", alTail(darwinVr)))
		} else {
			dvv := alTail(darwinVr)
			stockRaw := xaAirRtFullRawAndLblMap()
			dsigs := xaAcrMergeMap(nth(2, dvv), nth(2, stockRaw))
			_dlv := xaAcrA64LowerAndVerifyOpt(darwinMan, nth(0, dvv), nth(1, dvv), dsigs, darwinTd)
			return true
		}
	}()
	return _dOk
}

// Check that polled CFGs verify and that poll bypasses fail closed.
// local
// !caps: !try
func xaAcrA64StCfgCases() any {
	posIr := []any{
		[]any{alSym("lbl"), "f_pos"},
		[]any{alSym("bl"), "rt_acr_poll"},
		[]any{alSym("lbl"), ".Lloop"},
		[]any{alSym("bl"), "rt_acr_poll"},
		[]any{alSym("subs-i"), 0, 0, 1},
		[]any{alSym("bcond"), "gt", ".Lloop"},
		[]any{alSym("ret")},
	}
	pOk := xaAcrVerifyPostRaCfgA64("f_pos", posIr)
	_m1 := xaAcrA64StExpectCfgErr(
		"poll-free-loop",
		"f_bad_loop",
		[]any{
			[]any{alSym("lbl"), "f_bad_loop"},
			[]any{alSym("bl"), "rt_acr_poll"},
			[]any{alSym("lbl"), ".Lloop"},
			[]any{alSym("subs-i"), 0, 0, 1},
			[]any{alSym("bcond"), "gt", ".Lloop"},
			[]any{alSym("ret")},
		},
	)
	_m2 := xaAcrA64StExpectCfgErr(
		"unpolled-tail",
		"f_bad_tail",
		[]any{[]any{alSym("lbl"), "f_bad_tail"}, []any{alSym("b"), "other_fn"}},
	)
	_m3 := xaAcrA64StExpectCfgErr(
		"shield-bypass-dead-edge-into-pad",
		"f_shield",
		[]any{
			[]any{alSym("lbl"), "f_shield"},
			[]any{alSym("adr-lbl"), 0, 90000002},
			[]any{alSym("bl"), "rt_acr_poll"},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 90000001},
			[]any{alSym("b"), 90000002},
			[]any{alSym("lbl"), 90000002},
			[]any{alSym("b"), "other_fn"},
		},
	)
	_m4 := xaAcrA64StExpectCfgErr(
		"polled-edge-into-pad",
		"f_polled_pad",
		[]any{
			[]any{alSym("lbl"), "f_polled_pad"},
			[]any{alSym("adr-lbl"), 0, 90000002},
			[]any{alSym("bl"), "rt_acr_poll"},
			[]any{alSym("b"), 90000002},
			[]any{alSym("lbl"), 90000002},
			[]any{alSym("b"), "other_fn"},
		},
	)
	m5Ir := []any{
		[]any{alSym("lbl"), "f_jt_missing"},
		[]any{alSym("bl"), "rt_acr_poll"},
		[]any{alSym("lbl"), ".Ldisp"},
		[]any{alSym("adr-lbl"), 16, "xjtbl_9"},
		[]any{alSym("ldr-rx"), 16, 16, 0, 1},
		[]any{alSym("br"), 16},
		[]any{alSym("lbl"), "xjta_1"},
		[]any{alSym("ret")},
		[]any{alSym("lbl"), "xjtb_2"},
		[]any{alSym("b"), ".Ldisp"},
	}
	_m5 := xaAcrA64StExpectCfgErrJt(
		"jtbl-missing-table",
		"f_jt_missing",
		m5Ir,
		xaSbPut("xjtbl_1", []any{"xjtb_2"}, map[any]any{}),
		"missing from .data metadata",
	)
	_m5e := xaAcrA64StExpectCfgErrJt(
		"jtbl-missing-table-empty-map",
		"f_jt_missing",
		m5Ir,
		map[any]any{},
		"missing from .data metadata",
	)
	dtOk := xaAcrVerifyPostRaCfgA64(
		"f_dead_tramp",
		[]any{
			[]any{alSym("lbl"), "f_dead_tramp"},
			[]any{alSym("bl"), "rt_acr_poll"},
			[]any{alSym("subs-i"), 0, 0, 7},
			[]any{alSym("bcond"), "ne", 90000040},
			[]any{alSym("b"), 90000042},
			[]any{alSym("lbl"), 90000039},
			[]any{alSym("b"), 90000040},
			[]any{alSym("lbl"), 90000042},
			[]any{alSym("b"), "other_fn"},
			[]any{alSym("lbl"), 90000040},
			[]any{alSym("bl"), "rt_b_map_get_raw"},
			[]any{alSym("b"), 90000042},
		},
	)
	jtOk := xaAcrVerifyPostRaCfgA64Opts(
		"f_jt",
		[]any{
			[]any{alSym("lbl"), "f_jt"},
			[]any{alSym("bl"), "rt_acr_poll"},
			[]any{alSym("adr-lbl"), 16, "xjtbl_1"},
			[]any{alSym("ldr-rx"), 16, 16, 0, 1},
			[]any{alSym("br"), 16},
			[]any{alSym("lbl"), "xjtb_2"},
			[]any{alSym("b"), "other_fn"},
			[]any{alSym("lbl"), "xjtb_3"},
			[]any{alSym("ret")},
		},
		xaSbPut("xjtbl_1", []any{"xjtb_2", "xjtb_3"}, map[any]any{}),
	)
	if (!(pairp(pOk) &&
		alTruthy(alHead(pOk)) &&
		pairp(dtOk) &&
		alTruthy(alHead(dtOk)) &&
		pairp(jtOk) &&
		alTruthy(alHead(jtOk)))) {
		panic("acr-a64-selftest: positive CFG check failed")
	} else {
		return true
	}
}

// Check frame-byte accounting, max-frame patching, and object target acceptance.
// local
// !caps: !try
func xaAcrA64StFrameGuard() any {
	fgIr := []any{
		[]any{alSym("lbl"), "xfn_fg"},
		[]any{alSym("ldr-x"), 16, 28, 504},
		[]any{alSym("cmp-sp"), 31, 16},
		[]any{alSym("bcond"), "ls", "rt_sb_stack_err"},
		[]any{alSym("stp-pre"), 29, 30, 31, -2},
		[]any{alSym("mov-rr"), 29, 31},
		[]any{alSym("sub-i"), 31, 31, 4095},
		[]any{alSym("sub-i12"), 31, 31, 2},
		[]any{alSym("bl"), "rt_acr_poll"},
		[]any{alSym("ret")},
	}
	fb := xaAcrA64UserFrameBytes(fgIr, 16)
	expectedFb := (16 + (16 + (4095 + 8192)))
	mf := xaAcrA64MaxFrame(xaAcrA64MaxFrame(0, fgIr), []any{[]any{alSym("ret")}})
	dn := xaNormInsts(xaAcrRtDataIr())
	pd := xaAcrA64PatchMaxFrame(dn, 54321, nil)
	miss := xaTry(
		func() any {
			return xaAcrA64PatchMaxFrame([]any{[]any{0, "acr_other"}, []any{46, 0}}, 1, nil)
		},
	)
	missNil := xaTry(
		func() any {
			return xaAcrA64PatchMaxFrame(nil, 1, nil)
		},
	)
	badQ := xaTry(
		func() any {
			return xaAcrA64PatchMaxFrame([]any{[]any{0, "acr_max_frame"}, []any{0, "other"}}, 1, nil)
		},
	)
	badExt := xaTry(
		func() any {
			return xaAcrA64UserFrameBytes([]any{[]any{alSym("sub-ext"), 31, 31, 16}}, 16)
		},
	)
	badAext := xaTry(
		func() any {
			return xaAcrA64UserFrameBytes([]any{[]any{alSym("add-ext"), 31, 31, 16}}, 16)
		},
	)
	badSubr := xaTry(
		func() any {
			return xaAcrA64UserFrameBytes([]any{[]any{alSym("sub-r"), 31, 31, 16}}, 16)
		},
	)
	badSubsi := xaTry(
		func() any {
			return xaAcrA64UserFrameBytes([]any{[]any{alSym("subs-i"), 31, 31, 16}}, 16)
		},
	)
	badSubsi12 := xaTry(
		func() any {
			return xaAcrA64UserFrameBytes([]any{[]any{alSym("subs-i12"), 31, 31, 1}}, 16)
		},
	)
	badFlt := xaTry(
		func() any {
			return xaAcrA64UserFrameBytes([]any{[]any{alSym("sub-i"), 31, 31, 0.5}}, 16)
		},
	)
	badNeg := xaTry(
		func() any {
			return xaAcrA64UserFrameBytes([]any{[]any{alSym("sub-i"), 31, 31, -16}}, 16)
		},
	)
	badOvf := xaTry(
		func() any {
			return xaAcrA64UserFrameBytes([]any{[]any{alSym("sub-i12"), 31, 31, 1}}, 1073741824)
		},
	)
	okAnd := xaTry(
		func() any {
			return xaAcrA64CheckObjTarget("aarch64-linux-android")
		},
	)
	okAnd2 := xaTry(
		func() any {
			return xaAcrA64CheckObjTarget("arm64-android")
		},
	)
	badX64 := xaTry(
		func() any {
			return xaAcrA64CheckObjTarget("x86-64-linux")
		},
	)
	badWasm := xaTry(
		func() any {
			return xaAcrA64CheckObjTarget("wasm32-wasi")
		},
	)
	if (!(vecp(okAnd) && alEq(alAt(okAnd, 0), alSym("ok")) && alTruthy(xaTgtAndroidP(alAt(okAnd, 1))))) {
		panic("acr-a64-selftest: aarch64-linux-android rejected by xa-acr-a64-check-obj-target")
	} else if (!(vecp(okAnd2) && alEq(alAt(okAnd2, 0), alSym("ok")) && alTruthy(xaTgtAndroidP(alAt(okAnd2, 1))))) {
		panic("acr-a64-selftest: arm64-android alias rejected by xa-acr-a64-check-obj-target")
	} else if (vecp(badX64) && alEq(alAt(badX64, 0), alSym("ok"))) {
		panic("acr-a64-selftest: x86-64-linux accepted by xa-acr-a64-check-obj-target")
	} else if (vecp(badWasm) && alEq(alAt(badWasm, 0), alSym("ok"))) {
		panic("acr-a64-selftest: wasm32-wasi accepted by xa-acr-a64-check-obj-target")
	} else if (!(alEqual(fb, expectedFb))) {
		panic(alCat("acr-a64-selftest: frame bytes ", alCat(alStr(fb), alCat(" != ", alStr(expectedFb)))))
	} else if (!(alEqual(mf, expectedFb))) {
		panic(alCat("acr-a64-selftest: max frame ", alCat(alStr(mf), alCat(" != ", alStr(expectedFb)))))
	} else if (!(alTruthy(xaAcrCQuadAfterP(pd, "acr_max_frame", 54321)))) {
		panic("acr-a64-selftest: acr_max_frame was not patched")
	} else if (vecp(miss) && alEq(alAt(miss, 0), alSym("ok"))) {
		panic("acr-a64-selftest: missing acr_max_frame label accepted")
	} else if (vecp(missNil) && alEq(alAt(missNil, 0), alSym("ok"))) {
		panic("acr-a64-selftest: nil .data accepted")
	} else if (vecp(badQ) && alEq(alAt(badQ, 0), alSym("ok"))) {
		panic("acr-a64-selftest: non-quad successor accepted")
	} else if (vecp(badExt) && alEq(alAt(badExt, 0), alSym("ok"))) {
		panic("acr-a64-selftest: dynamic sub-ext sp update accepted")
	} else if (vecp(badAext) && alEq(alAt(badAext, 0), alSym("ok"))) {
		panic("acr-a64-selftest: dynamic add-ext sp update accepted")
	} else if (vecp(badSubr) && alEq(alAt(badSubr, 0), alSym("ok"))) {
		panic("acr-a64-selftest: dynamic sub-r sp update accepted")
	} else if (vecp(badSubsi) && alEq(alAt(badSubsi, 0), alSym("ok"))) {
		panic("acr-a64-selftest: dynamic subs-i sp update accepted")
	} else if (vecp(badSubsi12) && alEq(alAt(badSubsi12, 0), alSym("ok"))) {
		panic("acr-a64-selftest: dynamic subs-i12 sp update accepted")
	} else if (vecp(badFlt) && alEq(alAt(badFlt, 0), alSym("ok"))) {
		panic("acr-a64-selftest: fractional f64 immediate accepted")
	} else if (vecp(badNeg) && alEq(alAt(badNeg, 0), alSym("ok"))) {
		panic("acr-a64-selftest: negative sub-i immediate accepted")
	} else if (vecp(badOvf) && alEq(alAt(badOvf, 0), alSym("ok"))) {
		panic("acr-a64-selftest: >1GiB frame overflow accepted")
	} else {
		return true
	}
}

// Verify AArch64 inline preemption fast-path acceptance and fail-closed mutation rejection.
// local
// !caps: !try
func xaAcrA64StInlinePoll() any {
	loopSrc := []any{
		[]any{alSym("lbl"), "xfn_a64_ip"},
		[]any{alSym("bl"), "rt_acr_poll"},
		[]any{alSym("lbl"), ".Lhdr"},
		[]any{alSym("bl"), "rt_acr_poll"},
		[]any{alSym("subs-i"), 0, 0, 1},
		[]any{alSym("bcond"), "ne", ".Lhdr"},
		[]any{alSym("ret")},
	}
	inIr := xaAcrInlinePollA64(loopSrc, "a64_ip")
	ok := xaAcrVerifyPostRaCfgA64("a64_ip", inIr)
	if (!(pairp(ok) && alEq(alHead(ok), true))) {
		panic("acr-a64-selftest: valid AArch64 inline poll loop rejected")
	}
	xaAcrA64StExpectCfgErr(
		"a64-inline-wrong-off",
		"a64_ip_off",
		[]any{
			[]any{alSym("lbl"), "xfn_a64_bo"},
			[]any{alSym("add-i12"), 16, 28, 31},
			[]any{alSym("ldr-x"), 17, 16, 0},
			[]any{alSym("subs-i"), 17, 17, 1},
			[]any{alSym("str-x"), 17, 16, 0},
			[]any{alSym("bcond"), "le", ".Lacr_p_0"},
			[]any{alSym("lbl"), ".Lacr_pr_0"},
			[]any{alSym("b"), "xfn_other"},
			[]any{alSym("lbl"), ".Lacr_p_0"},
			[]any{alSym("bl"), "rt_acr_poll_slow"},
			[]any{alSym("b"), ".Lacr_pr_0"},
		},
	)
	xaAcrA64StExpectCfgErr(
		"a64-inline-wrong-cc",
		"a64_ip_cc",
		[]any{
			[]any{alSym("lbl"), "xfn_a64_cc"},
			[]any{alSym("add-i12"), 16, 28, 30},
			[]any{alSym("ldr-x"), 17, 16, 0},
			[]any{alSym("subs-i"), 17, 17, 1},
			[]any{alSym("str-x"), 17, 16, 0},
			[]any{alSym("bcond"), "lt", ".Lacr_p_0"},
			[]any{alSym("lbl"), ".Lacr_pr_0"},
			[]any{alSym("b"), "xfn_other"},
			[]any{alSym("lbl"), ".Lacr_p_0"},
			[]any{alSym("bl"), "rt_acr_poll_slow"},
			[]any{alSym("b"), ".Lacr_pr_0"},
		},
	)
	xaAcrA64StExpectCfgErr(
		"a64-inline-wrong-callee",
		"a64_ip_cal",
		[]any{
			[]any{alSym("lbl"), "xfn_a64_cal"},
			[]any{alSym("add-i12"), 16, 28, 30},
			[]any{alSym("ldr-x"), 17, 16, 0},
			[]any{alSym("subs-i"), 17, 17, 1},
			[]any{alSym("str-x"), 17, 16, 0},
			[]any{alSym("bcond"), "le", ".Lacr_p_0"},
			[]any{alSym("lbl"), ".Lacr_pr_0"},
			[]any{alSym("b"), "xfn_other"},
			[]any{alSym("lbl"), ".Lacr_p_0"},
			[]any{alSym("bl"), "rt_acr_self"},
			[]any{alSym("b"), ".Lacr_pr_0"},
		},
	)
	xaAcrA64StExpectCfgErr(
		"a64-inline-missing-str",
		"a64_ip_str",
		[]any{
			[]any{alSym("lbl"), "xfn_a64_str"},
			[]any{alSym("add-i12"), 16, 28, 30},
			[]any{alSym("ldr-x"), 17, 16, 0},
			[]any{alSym("subs-i"), 17, 17, 1},
			[]any{alSym("bcond"), "le", ".Lacr_p_0"},
			[]any{alSym("lbl"), ".Lacr_pr_0"},
			[]any{alSym("b"), "xfn_other"},
			[]any{alSym("lbl"), ".Lacr_p_0"},
			[]any{alSym("bl"), "rt_acr_poll_slow"},
			[]any{alSym("b"), ".Lacr_pr_0"},
		},
	)
	xaAcrA64StExpectCfgErr(
		"a64-inline-wrong-res",
		"a64_ip_res",
		[]any{
			[]any{alSym("lbl"), "xfn_a64_res"},
			[]any{alSym("add-i12"), 16, 28, 30},
			[]any{alSym("ldr-x"), 17, 16, 0},
			[]any{alSym("subs-i"), 17, 17, 1},
			[]any{alSym("str-x"), 17, 16, 0},
			[]any{alSym("bcond"), "le", ".Lacr_p_0"},
			[]any{alSym("lbl"), ".Lacr_pr_0"},
			[]any{alSym("b"), "xfn_other"},
			[]any{alSym("lbl"), ".Lacr_p_0"},
			[]any{alSym("bl"), "rt_acr_poll_slow"},
			[]any{alSym("b"), ".Lother"},
			[]any{alSym("lbl"), ".Lother"},
			[]any{alSym("ret")},
		},
	)
	return true
}

// Verify AArch64 ACR manifests and runtime lowering, then check CFG and frame guards.
// !caps: (!jit !io !try)
func xaAcrSelftestA64() any {
	xaAcrA64StAndroid()
	xaAcrA64StDarwin()
	a64AsmIr := xaAcrA64FullAsmIr()
	man := xaAcrA64Manifest(a64AsmIr)
	vr := xaAcrValidateManifest(man)
	if (!alTruthy(xaAcrOkP(vr))) {
		panic(alCat("acr-a64-selftest: manifest validation failed: ", alTail(vr)))
	} else {
		vv := alTail(vr)
		optData := nth(0, vv)
		optRforms := nth(1, vv)
		optSigs := nth(2, vv)
		stockRaw := xaAirRtFullRawAndLblMap()
		mergedSigs := xaAcrMergeMap(optSigs, nth(2, stockRaw))
		optFns0 := xaAirRtLowerRoutines(optRforms, "aarch64", mergedSigs)
		optFns := xaAirLFixEffectsOpts(optFns0, true)
		_asmOk := xaAcrA64CheckAsmCalls(optFns, xaAcrManAsmRoots(man))
		optLmod := xaAirMkMod(xaAcrManName(man), optData, optFns, []any{"privileged"})
		ver := xaAirVerifyModOpts(optLmod, true)
		if (nth(0, ver) == nil) {
			panic(alCat("acr-a64-selftest: AIR verify failed: ", xaBeA64JoinErrs(nth(1, ver))))
		} else {
			_cfg := xaAcrA64StCfgCases()
			_ip := xaAcrA64StInlinePoll()
			_frame := xaAcrA64StFrameGuard()
			return alCat("acr-a64-selftest ok (", alStr(xaListLen(optFns)), " aarch64 routines, ", alStr(xaListLen(xaAcrManAsmRoots(man))), " asm roots, CFG + frame-guard verified)")
		}
	}
}

