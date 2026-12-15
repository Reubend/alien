// [Alien pure view (go) | 63 fns, 0 structs | 55 effectful]
// effects: sys-exec=20, spawn=2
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Self-test review round 3: the declared-return root exception (cancel-demo in plain and Lean-cert mode, no exception
// without a plain matching return type or below the root), trivial dropped if branches, and the run_verify live module.
// !caps: (!io !fs !exec !try)
func xaoStTestR3Root(laws any, tmpDir any, certs any) any {
	cdSrc := "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))"
	cdExp := []any{
		[]any{
			alSym("def"),
			alSym("cancel-demo"),
			[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
			alSym("->"),
			alSym("i64"),
			alSym("x"),
		},
	}
	cdP := xaoParseProgram(cdSrc)
	cdLeanOk := alAnd(
		alHead(cdP),
		func() any {
			return func() any {
				of, sv, cr := xaoOptimizeProgramGuarded(alTail(cdP), laws, 4, 250, true, tmpDir)
				return alAnd(
					alEqual(of, cdExp),
					func() any {
						return alAnd(
							(alAt(sv, 1) == 1),
							func() any {
								return alAnd(
									(alAt(sv, 2) == 1),
									func() any {
										return xaoStrContainsP(xaoEmitLeanProofText(cr, laws), "theorem opt_cancel_demo_sound")
									},
								)
							},
						)
					},
				)
			}()
		},
	)
	ocLean := xaoStR3LiveCert(laws, tmpDir)
	ocThmOk := alAnd(
		xaoStrContainsP(ocLean, "theorem opt_cert_laws_certified"),
		func() any {
			return alAnd(
				xaoStrContainsP(ocLean, "theorem opt_cert_steps_certified"),
				func() any {
					return alAnd(
						xaoStrContainsP(ocLean, "theorem opt_factor_demo_sound"),
						func() any {
							return alAnd(
								xaoStrContainsP(ocLean, "theorem opt_cancel_demo_sound"),
								func() any {
									return alAnd(
										xaoStrContainsP(ocLean, "theorem opt_strength_demo_sound"),
										func() any {
											return alAnd(
												xaoStrContainsP(ocLean, "theorem opt_dead_branch_demo_sound"),
												func() any {
													return alAnd(
														xaoStrContainsP(ocLean, "theorem opt_let_demo_sound"),
														func() any {
															return alAnd(
																xaoStrContainsP(ocLean, "theorem opt_strict_let_demo_sound"),
																func() any {
																	return xaoStrContainsP(ocLean, "(by exact isFixRes_evalFxShl _ _)")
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
	iv := alPut(alPut(map[any]any{}, alSym("x"), alSym("fix")), alSym("y"), alSym("fix"))
	lm := xaoBuildLawMap(laws)
	st1 := []any{
		[]any{
			[]any{alSym("-"), []any{alSym("+"), alSym("x"), alSym("y")}, alSym("y")},
			alSym("x"),
			alSym("sub-add-cancel"),
			alSym("fwd"),
		},
	}
	st2 := []any{
		[]any{
			[]any{alSym("list"), []any{alSym("+"), alSym("x"), 0}},
			[]any{alSym("list"), alSym("x")},
			alSym("add-zero-r"),
			alSym("fwd"),
		},
	}
	vkOk := alAnd(
		xaoVerifyChainLoopK(
			[]any{alSym("-"), []any{alSym("+"), alSym("x"), alSym("y")}, alSym("y")},
			alSym("x"),
			st1,
			lm,
			nil,
			map[any]any{},
			iv,
			alSym("i64"),
		),
		func() any {
			return alAnd(
				(xaoVerifyChainLoopK(
					[]any{alSym("-"), []any{alSym("+"), alSym("x"), alSym("y")}, alSym("y")},
					alSym("x"),
					st1,
					lm,
					nil,
					map[any]any{},
					iv,
					nil,
				) == nil),
				func() any {
					return alAnd(
						(xaoVerifyChainLoopK(
							[]any{alSym("-"), []any{alSym("+"), alSym("x"), alSym("y")}, alSym("y")},
							alSym("x"),
							st1,
							lm,
							nil,
							map[any]any{},
							iv,
							alSym("str"),
						) == nil),
						func() any {
							return alAnd(
								(xaoVerifyChainLoopK(
									[]any{alSym("list"), []any{alSym("+"), alSym("x"), 0}},
									[]any{alSym("list"), alSym("x")},
									st2,
									lm,
									nil,
									map[any]any{},
									iv,
									alSym("i64"),
								) == nil),
								func() any {
									return alAnd(
										xaoVerifyChainLoopK(
											[]any{alSym("+"), 1, 2},
											3,
											[]any{[]any{[]any{alSym("+"), 1, 2}, 3, alSym("const-fold"), alSym("fwd")}},
											lm,
											nil,
											map[any]any{},
											iv,
											alSym("i64"),
										),
										func() any {
											return (xaoVerifyChainLoopK(
												[]any{alSym("+"), 1, 2},
												3,
												[]any{[]any{[]any{alSym("+"), 1, 2}, 3, alSym("const-fold"), alSym("fwd")}},
												lm,
												nil,
												map[any]any{},
												iv,
												alSym("str"),
											) == nil)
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
	return xaoAllPass(
		xaoStCheckGuarded("r3-root-cancel-demo", cdSrc, cdExp, 1, tmpDir, laws),
		xaoStReport(
			"r3-root-cancel-demo-lean",
			cdLeanOk,
			"cancel-demo rewritten and certified (opt_cancel_demo_sound) in Lean-cert mode",
		),
		xaoStKeptGuardedList(
			[]any{
				alCons("r3-root-no-return-type", "(def cancel-demo ((x i64) (y i64)) (- (+ x y) y))"),
				alCons("r3-root-mismatched-type", "(def cancel-demo ((x i64) (y i64)) -> str (- (+ x y) y))"),
			},
			tmpDir,
			laws,
		),
		xaoStKeptGuarded(
			"r3-root-excluded-defs",
			alCat("(def f1 ((x i64) (y i64)) -> i64 1 (- (+ x y) y)) (def (f2 a) ((x i64) (y i64) (z a)) -> i64 (- (+ x y) y))", " (def f3 ((x i64) (y i64)) -> i64 (ensures (> result 0)) (- (+ x y) y))", " (def f4 ((x i64) (y i64)) -> (i64 (> result 0)) (- (+ x y) y)) (def f5 ((x i64) (y i64)) -> bool (- (+ x y) y))"),
			tmpDir,
			laws,
		),
		xaoStCheckGuarded(
			"r3-root-forms",
			alCat("(def a () -> i64 (+ 1 2)) (def b ((x i64)) -> i64 (car (cons x 0))) (def c () -> string (and t \"s\"))", " (def e () -> symbol (car (cons (quote q) 0))) (def g ((x i64)) -> fixnum (* x 1))"),
			[]any{
				[]any{alSym("def"), alSym("a"), nil, alSym("->"), alSym("i64"), 3},
				[]any{
					alSym("def"),
					alSym("b"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("x"),
				},
				[]any{alSym("def"), alSym("c"), nil, alSym("->"), alSym("string"), "s"},
				[]any{
					alSym("def"),
					alSym("e"),
					nil,
					alSym("->"),
					alSym("symbol"),
					[]any{alSym("quote"), alSym("q")},
				},
				[]any{
					alSym("def"),
					alSym("g"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("fixnum"),
					alSym("x"),
				},
			},
			5,
			tmpDir,
			laws,
		),
		xaoStCheckText(
			"r3-root-float",
			"(def d () -> float (or nil 1.5)) (def k () -> f64 (+ 1.5 0))",
			"(def d nil -> float 1.5)\n\n(def k nil -> f64 (+ 1.5 0))\n",
			laws,
		),
		xaoStKeptGuarded(
			"r3-root-kept-cases",
			alCat("(def a () (+ 1 2)) (def b () -> str (+ 1 2)) (def c ((x i64) (y i64)) -> i64 (car (cons x (fx+ y 1))))", " (def d ((x i64)) -> i64 (if t x \"s\")) (def e ((x i64) (c bool)) -> i64 (if c (+ x 0) x))", " (def f ((x i64)) -> i64 (list (+ x 0))) (def g () -> i64 (car (cons 1 undefined-var)))"),
			tmpDir,
			laws,
		),
		xaoStReport(
			"r3-root-verifier",
			vkOk,
			"root narrowing and generic folds verify only on the whole expression with the declared class; nested narrowing never",
		),
		xaoStKeptGuarded(
			"r3-if-drop-trivial",
			"(def f () (if t 1 (fx+ undefined 1))) (def g ((x i64)) (if nil (fx+ x 1) 5))",
			tmpDir,
			laws,
		),
		xaoStReport(
			"r3-live-module-8-theorems",
			ocThmOk,
			"run_verify live module: rewritten=6 verified=6 with all 8 required theorems and a direct fx closure guard",
		),
		func() any { if (alLen(ocLean) == 0) { return xaoStReport("r3-live-module-lean-kernel", nil, "no certificate emitted") }; return xaoStDeferKernelCheck("r3-live-module-lean-kernel", ocLean, certs) }(),
	)
}

// Locate a trusted Lean 4 executable like alien-verify does (PATH hit, else an owner-verified ~/.local or ~/.elan
// install); nil when absent.
// !caps: (!fs-ro !exec)
func xaoStProbeLean() any {
	shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi"
	ex := sysExec([]any{"/bin/sh", "-c", shCmd}, "")
	out := nth(1, ex)
	if ((alLen(out) > 0) && (alAt(out, 0) == 47) && alTruthy(xaoExecutableP(out))) {
		return out
	} else {
		return nil
	}
}

// bench/verify/alien_opt_rules.lean of the checkout this binary was built in, or nil.
// !caps: (!fs-ro !exec)
func xaoStRulesFile() any {
	ex := sysExec([]any{"/bin/sh", "-c", "exec /usr/bin/readlink -n -- \"/proc/$PPID/exe\""}, "")
	path := nth(1, ex)
	cand := func() any { if ((alHead(ex) == 0) && (alLen(path) > 0) && (alAt(path, 0) == 47)) { return xaoPathJoin(xaoDirname(xaoDirname(path)), "bench/verify/alien_opt_rules.lean") }; return nil }()
	if ((!(cand == nil)) && alTruthy(xaoRegularFileP(cand))) {
		return cand
	} else {
		return nil
	}
}

// Compile the trusted rule module once in private self-test scratch; never reuse a persistent .olean. The module is
// the critical path of the self-test, so Lean elaborates its independent declarations on 4 threads.
// local
// !caps: (!fs !exec)
func xaoStPrepareLean(tmpDir string) []any {
	lean := xaoStProbeLean()
	rules := xaoStRulesFile()
	if (lean == nil) {
		return []any{alSym("skip"), "lean not found"}
	} else if (rules == nil) {
		return []any{alSym("skip"), "bench/verify/alien_opt_rules.lean not found"}
	} else {
		rl := xaoPathJoin(tmpDir, "alien_opt_rules.lean")
		_w := writeFile(rl, readFile(rules))
		r := sysExec(
			[]any{lean, "-j", "4", "-R", tmpDir, "-o", xaoPathJoin(tmpDir, "alien_opt_rules.olean"), rl},
			"",
		)
		diag := alCat(nth(1, r), nth(2, r))
		if ((alHead(r) == 0) && (!(alTruthy(xaoStrContainsP(diag, "sorry"))))) {
			return []any{alSym("ok"), lean}
		} else {
			return []any{alSym("fail"), alCat("Lean rule module: ", alStr(alHead(r)), " ", diag)}
		}
	}
}

// Lean certificate of the run_verify live module (xao-st-test-r3-root) in Lean-certificate mode, or "" unless all six
// defs were rewritten and verified.
// local
// !caps: (!fs-ro !try)
func xaoStR3LiveCert(laws any, tmpDir string) string {
	ocP := xaoParseProgram(alCat("(def factor-demo ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n", "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def strength-demo ((x i64)) -> i64 (fx* x 8))\n", "(def dead-branch-demo ((c bool) (x i64) (y i64)) -> i64 (+ (if t x y) (if c y y)))\n", "(def let-demo ((x i64) (y i64)) -> i64 (let* ((a (+ x 0)) (b (fx* a 4))) (- (+ b y) y)))\n", "(def strict-let-demo (x) (let ((a (car x))) (if a 1 1)))\n"))
	if alTruthy(alHead(ocP)) {
		_, sv, cr := xaoOptimizeProgramGuarded(alTail(ocP), laws, 4, 250, true, tmpDir)
		if ((alAt(sv, 1) == 6) && (alAt(sv, 2) == 6)) {
			return xaoEmitLeanProofText(cr, laws)
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Lean certificate of the T9B F2 router-let program (xao-st-test-t9b), or "" unless it rewrote exactly as expected.
// local
func xaoStT9bF2Cert(laws any) string {
	f2P := xaoParseProgram(alCat("(struct (Router !e) (h (fn (i64) i64 !e)))\n", "(def (f !e) ((r (Router !e)) (n i64)) -> i64 !e (fx* (let (((w (Router !e)) r)) n) 8))\n"))
	if alTruthy(alHead(f2P)) {
		of, sv, cr := xaoOptimizeProgramCertEx(alTail(f2P), laws, 4, 250, true)
		if (alEqual(of, []any{
				[]any{
					alSym("struct"),
					[]any{alSym("router"), alSym("!e")},
					[]any{alSym("h"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
				},
				[]any{
					alSym("def"),
					[]any{alSym("f"), alSym("!e")},
					[]any{[]any{alSym("r"), []any{alSym("router"), alSym("!e")}}, []any{alSym("n"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("!e"),
					[]any{
						alSym("fxshl"),
						[]any{
							alSym("let"),
							[]any{[]any{[]any{alSym("w"), []any{alSym("router"), alSym("!e")}}, alSym("r")}},
							alSym("n"),
						},
						3,
					},
				},
			}) &&
			(alAt(sv, 1) == 1) &&
			(alAt(sv, 2) == 1)) {
			return xaoEmitLeanProofText(cr, laws)
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// The (name . certificate) list the background Lean chain kernel-checks, in reporting order.
// local
// !caps: (!fs-ro !try)
func xaoStKernelCerts(laws any, tmpDir string) []any {
	return []any{
		alCons("r3-live-module-lean-kernel", xaoStR3LiveCert(laws, tmpDir)),
		alCons("opt-e2e-lean-kernel", xaoStOptE2eLeanCert(laws, tmpDir)),
		alCons("t9b-f2-lean-kernel-router-let", xaoStT9bF2Cert(laws)),
	}
}

// Certificate queued under name, or nil.
// local
func xaoStCertText(name string, certs []any) any {
	if (certs == nil) {
		return nil
	} else if alEqual(alHead(alHead(certs)), name) {
		return alTail(alHead(certs))
	} else {
		return xaoStCertText(name, alTail(certs))
	}
}

// A kernel check runs in the background Lean chain and is reported after the last test; at the test's own position
// only confirm that the certificate it built is exactly the one queued for checking.
// local
// !caps: !io
func xaoStDeferKernelCheck(name string, leanTxt string, certs []any) bool {
	if alEqual(xaoStCertText(name, certs), leanTxt) {
		return true
	} else {
		return xaoStReport(name, nil, "certificate differs from the one queued for the kernel check")
	}
}

// Kernel-check worker actor: write one certificate and check it against the compiled rules (LEAN_PATH = scratch),
// replying (cert name (rc out err)) to parent; a raised error replies rc -1.
// !caps: (!actors !fs !exec !try)
func xaoStCertWorker(parent any, name string, lean string, tmpDir string, txt string) any {
	cp := xaoPathJoin(tmpDir, alCat(name, ".lean"))
	r := xaTry(
		func() any {
			writeFile(cp, txt)
			return sysExec(
				[]any{"/bin/sh", "-c", "LEAN_PATH=\"$1\" exec \"$2\" \"$3\"", "sh", tmpDir, lean, cp},
				"",
			)
		},
	)
	return send(
		parent,
		[]any{
			alSym("cert"),
			name,
			func() any { if alEq(alAt(r, 0), alSym("ok")) { return alAt(r, 1) }; return []any{-1, "", alCat("kernel check raised: ", alStr(alAt(r, 1)))} }(),
		},
	)
}

// Spawn and monitor one kernel-check worker per nonempty certificate; returns the pid -> name map.
// local
// !caps: (!actors !fs !exec !try)
func xaoStSpawnCertWorkers(lean string, tmpDir string, certs []any, pids any) any {
	if (certs == nil) {
		return pids
	} else {
		c := alHead(certs)
		if (alLen(alTail(c)) == 0) {
			return xaoStSpawnCertWorkers(lean, tmpDir, alTail(certs), pids)
		} else {
			pid := spawn(xaoStCertWorker, []any{self(), alHead(c), lean, tmpDir, alTail(c)})
			monitor(pid)
			return xaoStSpawnCertWorkers(lean, tmpDir, alTail(certs), alPut(pids, pid, alHead(c)))
		}
	}
}

// Collect n worker replies into a name -> (rc out err) map; a worker that dies first counts as a failed check, and
// the normal-exit notices are ignored.
// local
// !caps: (!actors)
func xaoStCollectCerts(pids any, results any, n int64) any {
	if (n <= 0) {
		return results
	} else {
		msg := recv()
		if (pairp(msg) && alEq(alHead(msg), alSym("cert"))) {
			return xaoStCollectCerts(pids, alPut(results, nth(1, msg), nth(2, msg)), alWrap((n - 1)))
		} else if (pairp(msg) &&
			alEq(alHead(msg), alSym("down")) &&
			alHas(pids, nth(1, msg)) &&
			(!(alEq(nth(2, msg), alSym("normal")))) &&
			(!(alHas(results, alGet(pids, nth(1, msg)))))) {
			return xaoStCollectCerts(
				pids,
				alPut(results, alGet(pids, nth(1, msg)), []any{-1, "", "kernel check worker crashed"}),
				alWrap((n - 1)),
			)
		} else {
			return xaoStCollectCerts(pids, results, n)
		}
	}
}

// Background half of the self-test, started before the first test: compile the trusted rule module once, then
// kernel-check every queued certificate concurrently against it. Replies (lean-chain rules-result results) to parent.
// !caps: (!actors !fs !exec !try)
func xaoStLeanChain(parent any, tmpDir string, certs []any) any {
	rr := xaoStPrepareLean(tmpDir)
	res := func() any {
		if alEq(alAt(rr, 0), alSym("ok")) {
			pids := xaoStSpawnCertWorkers(alAt(rr, 1), tmpDir, certs, map[any]any{})
			return xaoStCollectCerts(pids, map[any]any{}, alLen(pids))
		} else {
			return map[any]any{}
		}
	}()
	return send(parent, []any{alSym("lean-chain"), rr, res})
}

// Start the background Lean chain under a monitor; returns its pid.
// local
// !caps: (!actors !fs !exec !try)
func xaoStStartLeanChain(tmpDir string, certs []any) any {
	pid := spawn(xaoStLeanChain, []any{self(), tmpDir, certs})
	monitor(pid)
	return pid
}

// Wait for the background Lean chain; a chain that dies first is reported as a failed rule-module build.
// local
// !caps: !actors
func xaoStAwaitLeanChain(pid any) []any {
	msg := recv()
	if (pairp(msg) && alEq(alHead(msg), alSym("lean-chain"))) {
		return []any{nth(1, msg), nth(2, msg)}
	} else if (pairp(msg) && alEq(alHead(msg), alSym("down")) && alEqual(nth(1, msg), pid)) {
		return []any{[]any{alSym("fail"), alCat("Lean chain died: ", alStr(nth(2, msg)))}, map[any]any{}}
	} else {
		return xaoStAwaitLeanChain(pid)
	}
}

// Report the kernel checks in queue order like the inline checks did: SKIP without lean or rules, the build failure
// for every check when the rule module failed, else exit 0 with no sorry for each nonempty certificate.
// local
// !caps: !io
func xaoStReportKernelCerts(certs []any, rr []any, results any, acc bool) bool {
	if (certs == nil) {
		return acc
	} else {
		name := alHead(alHead(certs))
		txt := alTail(alHead(certs))
		status := alAt(rr, 0)
		detail := alAt(rr, 1)
		ok := func() any {
			if alEq(status, alSym("skip")) {
				print(alCat("[SKIP] ", name, ": ", detail))
				return true
			} else if (!(alEq(status, alSym("ok")))) {
				return xaoStReport(name, nil, detail)
			} else if (alLen(txt) == 0) {
				return xaoStReport(name, nil, "no certificate emitted")
			} else {
				r := alMapGetOr(results, name, []any{-1, "", "missing kernel check result"})
				diag := alCat(nth(1, r), nth(2, r))
				pass := ((alHead(r) == 0) && (!(alTruthy(xaoStrContainsP(diag, "sorry")))))
				return xaoStReport(
					name,
					pass,
					func() any { if alTruthy(pass) { return "Lean-mode certificate kernel-checked (exit 0, no sorry)" }; return alCat("lean exit ", alStr(alHead(r)), " ", func() any { if (alLen(diag) < 300) { return diag }; return alSub(diag, 0, 300) }()) }(),
				)
			}
		}()
		return xaoStReportKernelCerts(alTail(certs), rr, results, alAnd(acc, func() any { return ok }))
	}
}

// Join the background Lean chain after the last test and report its kernel checks.
// local
// !caps: (!io !actors)
func xaoStFinishLeanChain(pid any, certs []any) bool {
	r := xaoStAwaitLeanChain(pid)
	return xaoStReportKernelCerts(certs, alAt(r, 0), alAt(r, 1), true)
}

// Source of the Lean-certificate-mode e2e parity program (xao-st-test-opt-e2e-lean): four certified rewrites and
// three type-narrowing cases that must get no theorem.
// local
func xaoStOptE2eLeanSrc() string {
	return alCat("(def fold ((x i64)) -> i64 (fx+ (fx* x 8) (fx+ 2 3)))\n", "(def dead ((x i64) (y i64)) -> i64 (if t (fx+ x 0) y))\n", "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def fold3 () -> i64 (+ 1 2))\n", "(def n1 ((c bool)) (if c (+ (if t t 0) 1) 7))\n", "(def n2 (c) (if c (string-length (car (cons 5 0))) 7))\n", "(def n3 (c (y i64)) (if c (string-length (+ y 0)) 7))\n", "(def main () (list (fold 5) (dead 1 2) (cancel-demo 3 4) (fold3) (n1 nil) (n2 nil) (n3 nil 2)))\n")
}

// Lean certificate of the e2e parity program in Lean-certificate mode ("" when it does not parse).
// local
// !caps: (!fs-ro !try)
func xaoStOptE2eLeanCert(laws any, tmpDir string) string {
	pres := xaoParseProgram(xaoStOptE2eLeanSrc())
	if (alHead(pres) == nil) {
		return ""
	} else {
		_, _, cr := xaoOptimizeProgramGuarded(alTail(pres), laws, 4, 250, true, tmpDir)
		return xaoEmitLeanProofText(cr, laws)
	}
}

// E2E parity in Lean-certificate mode: the cert-mode output compiles and runs like the original, the type-narrowing
// cases get no theorem, and the certificate kernel-checks with lean when it is installed (in the background chain).
// !caps: (!io !fs !exec !try)
func xaoStTestOptE2eLean(laws any, tmpDir any, certs any) any {
	comp := xaoResolveCompiler()
	if (comp == nil) {
		return xaoStReport("opt-e2e-lean-parity", nil, "alien-compiler binary not found")
	} else {
		src := xaoStOptE2eLeanSrc()
		pres := xaoParseProgram(src)
		if (alHead(pres) == nil) {
			return xaoStReport("opt-e2e-lean-parity", nil, alTail(pres))
		} else {
			oforms, sv, cr := xaoOptimizeProgramGuarded(alTail(pres), laws, 4, 250, true, tmpDir)
			leanTxt := xaoEmitLeanProofText(cr, laws)
			sp := xaoPathJoin(tmpDir, "lean-e2e-orig.aln")
			op := xaoPathJoin(tmpDir, "lean-e2e-opt.aln")
			sb := xaoPathJoin(tmpDir, "lean-e2e-orig.elf")
			ob := xaoPathJoin(tmpDir, "lean-e2e-opt.elf")
			_w1 := writeFile(sp, src)
			_w2 := writeFile(op, xaoFormatOut(oforms))
			c1 := sysExec(
				[]any{comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", sp, "--out-elf", sb},
				"",
			)
			c2 := sysExec(
				[]any{comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", op, "--out-elf", ob},
				"",
			)
			r1 := func() any { if (alHead(c1) == 0) { return sysExec([]any{sb, "--call", "main"}, "") }; return []any{1, ""} }()
			r2 := func() any { if (alHead(c2) == 0) { return sysExec([]any{ob, "--call", "main"}, "") }; return []any{1, ""} }()
			par := ((alHead(c1) == 0) &&
				(alHead(c2) == 0) &&
				(alHead(r1) == 0) &&
				(alHead(r2) == 0) &&
				alEqual(nth(1, r1), nth(1, r2)))
			thm := alAnd(
				xaoStrContainsP(leanTxt, "theorem opt_fold_sound"),
				func() any {
					return alAnd(
						xaoStrContainsP(leanTxt, "theorem opt_dead_sound"),
						func() any {
							return alAnd(
								xaoStrContainsP(leanTxt, "theorem opt_cancel_demo_sound"),
								func() any {
									return alAnd(
										xaoStrContainsP(leanTxt, "theorem opt_fold3_sound"),
										func() any {
											return ((!(alTruthy(xaoStrContainsP(leanTxt, "theorem opt_n1_sound")))) &&
												(!(alTruthy(xaoStrContainsP(leanTxt, "theorem opt_n2_sound")))) &&
												(!(alTruthy(xaoStrContainsP(leanTxt, "theorem opt_n3_sound")))))
										},
									)
								},
							)
						},
					)
				},
			)
			ok := alAnd(
				par,
				func() any {
					return alAnd(thm, func() any { return ((alAt(sv, 1) == 4) && (alAt(sv, 2) == 4)) })
				},
			)
			return alAnd(
				xaoStReport(
					"opt-e2e-lean-parity",
					ok,
					alCat("cert-mode rewritten=", alStr(alAt(sv, 1)), " verified=", alStr(alAt(sv, 2)), func() any { if alTruthy(par) { return " parity=EXACT" }; return " parity=MISMATCH" }(), func() any { if alTruthy(thm) { return "" }; return " theorems=WRONG" }()),
				),
				func() any {
					return xaoStDeferKernelCheck("opt-e2e-lean-kernel", leanTxt, certs)
				},
			)
		}
	}
}

// Compile both sides independently and wait for both exit codes before running either binary.
// local
// !caps: !exec
func xaoStCompileParity(comp string, sp string, op string, sb string, ob string) int64 {
	return alHead(sysExec(
		[]any{
			"/bin/sh",
			"-c",
			alCat("\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$2\" --out-elf \"$4\" & orig=$!; ", "\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$3\" --out-elf \"$5\"; opt_rc=$?; ", "wait \"$orig\" || exit 101; [ \"$opt_rc\" = 0 ] || exit 102"),
			"sh",
			comp,
			sp,
			op,
			sb,
			ob,
		},
		"",
	))
}

// E2E parity for one program: compile both versions, then require identical run exit codes and output.
// !caps: (!io !fs !exec !try)
func xaoStE2ePair(comp any, tmpDir any, tag any, src any, laws any) any {
	pres := xaoParseProgram(src)
	if (alHead(pres) == nil) {
		return alCons(nil, alCat(tag, ": ", alTail(pres)))
	} else {
		oforms, sv, _ := xaoOptimizeProgramGuarded(alTail(pres), laws, 4, 250, nil, tmpDir)
		sp := xaoPathJoin(tmpDir, alCat(tag, "-orig.aln"))
		op := xaoPathJoin(tmpDir, alCat(tag, "-opt.aln"))
		sb := xaoPathJoin(tmpDir, alCat(tag, "-orig.elf"))
		ob := xaoPathJoin(tmpDir, alCat(tag, "-opt.elf"))
		_w1 := writeFile(sp, src)
		_w2 := writeFile(op, xaoFormatOut(oforms))
		rc := xaoStCompileParity(comp, sp, op, sb, ob)
		if (rc == 101) {
			return alCons(nil, alCat(tag, ": original failed to compile"))
		} else if (!(rc == 0)) {
			return alCons(nil, alCat(tag, ": optimized output or compile driver failed (exit ", alStr(rc), ")"))
		} else {
			r1 := sysExec([]any{sb, "--call", "main"}, "")
			r2 := sysExec([]any{ob, "--call", "main"}, "")
			if ((alHead(r1) == alHead(r2)) && alEqual(nth(1, r1), nth(1, r2))) {
				return alCons(true, alCat(tag, " rewritten=", alStr(alAt(sv, 1))))
			} else {
				return alCons(nil, alCat(tag, ": run mismatch ", alStr(alHead(r1)), "/", alStr(alHead(r2)), " ", formatSexp(nth(1, r1)), " vs ", formatSexp(nth(1, r2))))
			}
		}
	}
}

// Run every e2e parity program, stopping at the first mismatch; returns (ok . detail).
// !caps: (!io !fs !exec !try)
func xaoStE2ePairs(comp any, tmpDir any, items any, laws any) any {
	if (items == nil) {
		return alCons(true, "")
	} else {
		r := xaoStE2ePair(comp, tmpDir, alHead(alHead(items)), alTail(alHead(items)), laws)
		if alTruthy(alHead(r)) {
			return xaoStE2ePairs(comp, tmpDir, alTail(items), laws)
		} else {
			return r
		}
	}
}

// E2E parity for the OPT-1..9 and review-round reproducers: original and optimized programs behave identically when
// compiled.
// !caps: (!io !fs !exec !try)
func xaoStTestOptE2e(laws any, tmpDir any) any {
	comp := xaoResolveCompiler()
	if (comp == nil) {
		return xaoStReport("opt-e2e-parity", nil, "alien-compiler binary not found")
	} else {
		mainSrc := alCat("(defmacro mym (x) (list (quote quote) x))\n", "(defmacro idm (x) x)\n", "(defmacro mylist (a . rest) `(list ,a ,@rest))\n", "(defmacro quote-it (x) (list (quote quote) x))\n", "(def requires (s) !io (print s) nil)\n", "(def o1a (and) ((if t and and) 10 20))\n", "(def o1b (if) ((if t if if) 10 20))\n", "(def o1c (progn) ((if t progn progn) 10 20))\n", "(def o1d (or) ((if t or or) 10 20))\n", "(def o1e (values) ((if t values values) 10 20))\n", "(def o1f (let) ((if t let let) 10 20))\n", "(def o1g (c) (if c ((if t (lambda (x) x) 0) 1 2) 7))\n", "(def o1i (if) ((car (cons if 0)) 10 20))\n", "(def o1h (c g h) ((if c (car (cons g 0)) h) 10 20))\n", "(def o2a () !io (if t (requires \"SIDE_EFFECT_RAN\") (requires \"SIDE_EFFECT_RAN\")) 42)\n", "(def o2b (->) (if t -> ->))\n", "(def o3a (:when) (match 1 (_ (if t :when :when) nil 42) (_ 99)))\n", "(def o3b (:when) !actors (progn (send (self) 1) (recv-match (_ (if t :when :when) nil 42) (_ 99))))\n", "(def o6a (k) (case k (quote (mym (fx+ 1 2))) (else 0)))\n", "(module A (export f) (def f (x) (idm (+ x 1))))\n", "(def __xao-kept (n) (+ n 100))\n", "(module B (export f) (def f (x) (__xao-kept 0)))\n", "(import B :as b)\n", "(def o8a (x) `(,x . 1))\n", "(def main () (!io !actors)\n", "  (list (o1a (lambda (a b) (+ a b))) (o1b (lambda (a b) (+ a b 30))) (o1c (lambda (a b) (+ a b)))\n", "        (o1d (lambda (a b) (+ a b))) (o1e (lambda (a b) (+ a b))) (o1f (lambda (a b) (+ a b)))\n", "        (o1g nil) (o1h t (lambda (a b) (- a b)) nil) (o1i (lambda (a b) (+ a b 30)))\n", "        (o2a) (o2b 5) (o3a 0) (o3b 0)\n", "        (o6a (quote quote)) (b/f 5) (o8a 42) (mylist 1 2 3) (quote-it (->>))))\n")
		items := []any{
			alCons("o-main", mainSrc),
			alCons("o-cap", "(def !io () (/ 1 0))\n(def f () (if t (!io) (!io)) 42)\n(def main () (f))\n"),
			alCons("o-arrow", "(def f (-> i64) (if t -> ->) (i64 (/ 1 0)) 42)\n(def main () (f (lambda (x) x) 5))\n"),
			alCons("o-arrow2", "(def f (-> i64 x) (if t -> ->) i64 x)\n(def main () (f 1 2 \"s\"))\n"),
			alCons("o-strict", "(defmacro gen-fx () (quote (def fx* (a b) 999)))\n(gen-fx)\n(def f ((x i64)) -> i64 (fx* x 8))\n(def main () (f 42))\n"),
			alCons("o-type", "(def type ((x i64)) -> i64 (fx* x 8))\n(def main () (type 42))\n"),
			alCons("o-modens", alCat("(def ensures (x) (+ x 1000))\n(module M (export f) (def ensures (x) (+ x 1)) (def f (x) (if t (ensures x) (ensures x))))\n", "(import M :as m)\n(def main () (m/f 5))\n")),
			alCons("o-lambda", alCat("(def apply2 ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n", "(def k (c) (let ((g (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n", "(def m (c) (let ((g (car (cons (lambda (x y) x) 0)))) (g 1 2)))\n", "(def h (c) (apply2 (if c (lambda (x y) x) (lambda (x y) x))))\n", "(def e (c) (let (((g (fn (i64 i64) i64)) (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n", "(def q (c) (funcall (car (cons (lambda (x y) x) 0)) 1 2))\n", "(def p (c) !try (xa-try (if c (lambda () 1) (lambda () 1))))\n", "(def main () !try (list (k nil) (m nil) (h nil) (e nil) (q nil) (p nil)))\n")),
			alCons("o-dotted", alCat("(defmacro car-of-pair (p) (list (quote quote) (car p)))\n", "(def f (t) (->> 1 t))\n", "(def g (x) (match x ((quote (1 . 2)) 42) (_ 0)))\n", "(def main () (list (car-of-pair (1 . 2)) (case (quote (1 . 2)) (((1 . 2)) 42) (else 0)) (f (lambda (x) (+ x 10))) (g (cons 1 2))))\n")),
			alCons("r2-vec", alCat("(data myadt (mk (x i64)))\n(struct box (x str))\n(def take-vec ((v (vec any))) -> i64 (len v))\n", "(def f1 () (take-vec (vec (if t (quote __pvec) (quote __pvec)) 1 2 3 4)))\n", "(def f2 () (take-vec (vec (if t (quote __struct_box) (quote __struct_box)) \"hi\")))\n", "(def f3 () (take-vec (vec (fx+ 4416359 1) 1)))\n", "(def main () (list (f1) (f2) (f3)))\n")),
			alCons("r2-narrow-a", "(def f ((c bool)) (if c (+ (if t t 0) 1) 7))\n(def main () (f nil))\n"),
			alCons("r2-narrow-b", "(def f ((c bool)) (if c (let ((tmp (if t t 0))) (let (((x i64) tmp)) (+ x 1))) 7))\n(def main () (f nil))\n"),
			alCons("r2-narrow-c", alCat("(def two ((x i64) (y i64)) -> i64 x)\n(def apply1 ((g (fn (i64) i64))) -> i64 (g 1))\n", "(def f (c) (if c (apply1 (if t two nil)) 7))\n(def main () (f nil))\n")),
			alCons("r2-narrow-d", "(def apply1 ((x i64)) -> i64 (+ x 1))\n(def f (c) (if c (apply1 (car (cons \"bad\" 0))) 7))\n(def main () (f nil))\n"),
			alCons("r2-narrow-e", "(def g ((x i64)) -> i64 x)\n(def f (c (x i64)) (if c ((if t (+ x 1) g) 1) 7))\n(def main () (f nil 5))\n"),
			alCons("r2-narrow-arith", "(def f (c (y i64)) (if c (list (string-length (+ y 0)) (string-length (- 0 5))) 7))\n(def main () (f nil 2))\n"),
			alCons("r3-root", alCat("(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def fold3 () -> i64 (+ 1 2))\n(def cc ((x i64)) -> int (car (cons x 0)))\n", "(def ss () -> string (or nil \"s\"))\n(def apply-o ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n", "(def no-ret ((y i64)) (+ y 0))\n", "(def main () (list (cancel-demo 5 7) (fold3) (cc 9) (ss) (apply-o cancel-demo) (no-ret 4)))\n")),
			alCons("r3-root-untyped", alCat("(def h ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def mism ((x i64) (y i64)) -> str (- (+ x y) y))\n", "(def f (c) (if c (string-length (no-ret 1)) (h 2 3)))\n(def no-ret ((y i64)) (+ y 0))\n", "(def main () (list (f nil) (h 4 5)))\n")),
			alCons("r2-vecscan", alCat("(defmacro gen-mac () (list (quote defmacro) (sym (cat \"my\" \"m\")) (quote (x)) (quote (list (quote quote) x))))\n", "(gen-mac)\n(def f () `#(,(mym (->>))))\n(def main () (f))\n")),
		}
		r := xaoStE2ePairs(comp, tmpDir, items, laws)
		return xaoStReport(
			"opt-e2e-parity",
			alHead(r),
			func() any { if alTruthy(alHead(r)) { return "OPT-1..9 and review-round reproducers: identical exit codes and output after optimization" }; return alTail(r) }(),
		)
	}
}

// Self-test W8 optimizer regressions: lambda arrow hijack guard, Lean unusedVariables option, unbound if-same
// condition, and struct/ADT type names that shadow a builtin without naming any runtime value.
// !caps: (!io !fs !try)
func xaoStTestW8Fixes(laws any, tmpDir any) any {
	lamSrc1 := "(def f ((-> i64) (str i64)) (funcall (lambda () (if t -> ->) str 42)))"
	lamSrc2 := "(def f ((-> i64) (i64 i64)) (!io !dyn) (let ((list (lambda (v) (print v) (cons v nil)))) (funcall (lambda () (if t -> ->) (list i64) (list 1)))))"
	lamSrc3 := "(def f ((-> i64) (str i64) (n i64)) (funcall (lambda () (if t -> ->) str (fx+ n 0))))"
	lamExp3 := []any{
		[]any{
			alSym("def"),
			alSym("f"),
			[]any{
				[]any{alSym("->"), alSym("i64")},
				[]any{alSym("str"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			[]any{
				alSym("funcall"),
				[]any{
					alSym("lambda"),
					nil,
					[]any{alSym("if"), true, alSym("->"), alSym("->")},
					alSym("str"),
					alSym("n"),
				},
			},
		},
	}
	r1 := alAnd(
		xaoStKeptGuarded("w8-opt1-lambda-arrow-hijack", lamSrc1, tmpDir, laws),
		func() any {
			return alAnd(
				xaoStKeptGuarded("w8-opt1-lambda-arrow-drop-call", lamSrc2, tmpDir, laws),
				func() any {
					return xaoStCheckProg("w8-opt1-lambda-arrow-tail-opt", lamSrc3, lamExp3, laws)
				},
			)
		},
	)
	unusedSrc := "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))\n(def f ((x (? i64)) (n i64)) -> i64 (fx+ n 0))\n"
	unusedP := xaoParseProgram(unusedSrc)
	unusedLean := func() any {
		if alTruthy(alHead(unusedP)) {
			_, sv, cr := xaoOptimizeProgramGuarded(alTail(unusedP), laws, 4, 250, true, tmpDir)
			if ((alAt(sv, 1) == 2) && (alAt(sv, 2) == 2)) {
				return xaoEmitLeanProofText(cr, laws)
			} else {
				return ""
			}
		} else {
			return ""
		}
	}()
	r2 := xaoStReport(
		"w8-opt2-lean-unused-vars-option",
		alAnd(
			xaoStrContainsP(unusedLean, "set_option linter.unusedVariables false"),
			func() any {
				return alAnd(
					xaoStrContainsP(unusedLean, "theorem opt_eff_f_sound"),
					func() any {
						return xaoStrContainsP(unusedLean, "theorem opt_f_sound")
					},
				)
			},
		),
		"Lean cert emits set_option linter.unusedVariables false for unused params",
	)
	undefSrc1 := "(def f () -> i64 (if undefined-var 42 42))"
	undefSrc2 := "(def f () -> i64 (if (numberp undefined-var) 42 42))"
	boundSrc := "(def f ((c bool)) -> i64 (if c 42 42))"
	boundExp := []any{
		[]any{
			alSym("def"),
			alSym("f"),
			[]any{[]any{alSym("c"), alSym("bool")}},
			alSym("->"),
			alSym("i64"),
			42,
		},
	}
	r3 := alAnd(
		xaoStKeptGuarded("w8-opt3-if-same-undef-var", undefSrc1, tmpDir, laws),
		func() any {
			return alAnd(
				xaoStKeptGuarded("w8-opt3-if-same-undef-in-pred", undefSrc2, tmpDir, laws),
				func() any {
					return xaoStCheckProg("w8-opt3-if-same-bound-var", boundSrc, boundExp, laws)
				},
			)
		},
	)
	tySrc1 := "(struct Pt (x i64))\n(def f () -> i64 (if Pt 1 1))"
	tySrc2 := "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if (numberp Opt) 1 1))"
	tySrc3 := "(module Q (struct Pt (x i64)))\n(def f () -> i64 (if q/Pt 1 1))"
	tySrc4 := "(module M (export Pt) (struct Pt (x i64)) (def h (x) x))\n(import M)\n(def f () -> i64 (if Pt 1 1))"
	tySrc5 := "(module M (struct Pt (x i64)) (def h (x) x))\n(import M :only (Pt))\n(def f () -> i64 (if Pt 1 1))"
	bndSrc1 := "(struct Pt (x i64))\n(def f (Pt) -> i64 (if Pt 1 1))"
	bndExp1 := []any{
		[]any{alSym("struct"), alSym("pt"), []any{alSym("x"), alSym("i64")}},
		[]any{alSym("def"), alSym("f"), []any{alSym("pt")}, alSym("->"), alSym("i64"), 1},
	}
	bndSrc2 := "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if None 1 1))"
	bndExp2 := []any{
		[]any{
			alSym("data"),
			alSym("opt"),
			[]any{alSym("none")},
			[]any{alSym("some"), []any{alSym("v"), alSym("i64")}},
		},
		[]any{alSym("def"), alSym("f"), nil, alSym("->"), alSym("i64"), 1},
	}
	bndSrc3 := "(module M (export h) (def h () 1))\n(import M)\n(def f () -> i64 (if h 1 1))"
	bndExp3 := []any{
		[]any{
			alSym("module"),
			alSym("m"),
			[]any{alSym("export"), alSym("h")},
			[]any{alSym("def"), alSym("h"), nil, 1},
		},
		[]any{alSym("import"), alSym("m")},
		[]any{alSym("def"), alSym("f"), nil, alSym("->"), alSym("i64"), 1},
	}
	r4 := alAnd(
		xaoStKeptGuarded("w8-opt4-if-same-struct-type-name", tySrc1, tmpDir, laws),
		func() any {
			return alAnd(
				xaoStKeptGuarded("w8-opt4-if-same-data-type-name-in-pred", tySrc2, tmpDir, laws),
				func() any {
					return alAnd(
						xaoStKeptGuarded("w8-opt4-mod-qualified-type-name", tySrc3, tmpDir, laws),
						func() any {
							return alAnd(
								xaoStKeptGuarded("w8-opt4-exported-type-name", tySrc4, tmpDir, laws),
								func() any {
									return alAnd(
										xaoStKeptGuarded("w8-opt4-only-imported-type-name", tySrc5, tmpDir, laws),
										func() any {
											return alAnd(
												xaoStCheckProg("w8-opt4-struct-param-bound", bndSrc1, bndExp1, laws),
												func() any {
													return alAnd(
														xaoStCheckProg("w8-opt4-data-variant-bound", bndSrc2, bndExp2, laws),
														func() any {
															return xaoStCheckGuarded("w8-opt4-exported-defun-bound", bndSrc3, bndExp3, 1, tmpDir, laws)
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
	return alAnd(
		r1,
		func() any {
			return alAnd(r2, func() any { return alAnd(r3, func() any { return r4 }) })
		},
	)
}

// Self-test Wave-T9A support: (pid M), (or T1 T2 ...) unions, &rest (xs (list T)), return-type vs refinement split, purity, i64 law guards, and round-trip preservation.
// !caps: (!io !fs !try)
func xaoStTestT9a(laws any, tmpDir any) any {
	tpA := alPut(map[any]any{}, "a", true)
	epE := alPut(map[any]any{}, "!e", true)
	r1 := xaoStT9aTypeValidation(laws, tmpDir, tpA, epE)
	r2 := xaoStT9aRetUnion(laws, tmpDir)
	r3 := xaoStT9aParamsPurity(laws, tmpDir, epE)
	r4 := xaoStT9aLawGuards(laws, tmpDir)
	r5 := xaoStT9aRoundTrip(laws, tmpDir)
	r6 := xaoStT9aAdversarial(laws, tmpDir)
	r7 := xaoStT9aRound2(laws, tmpDir)
	return alAnd(
		r1,
		func() any {
			return alAnd(
				r2,
				func() any {
					return alAnd(
						r3,
						func() any {
							return alAnd(
								r4,
								func() any {
									return alAnd(r5, func() any { return alAnd(r6, func() any { return r7 }) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// t9a part 1: type constructors and validation for (pid M) and (or T1 T2 ...).
// !caps: (!io !fs !try)
func xaoStT9aTypeValidation(laws any, tmpDir any, tpA any, epE any) any {
	tTypesOk := alAnd(
		xaoBuiltinTypeCtorP("pid"),
		func() any {
			return alAnd(
				xaoBuiltinTypeCtorP("or"),
				func() any {
					return alAnd(
						xaoTypeExprPWith(alSym("pid"), nil, nil),
						func() any {
							return alAnd(
								xaoTypeExprPWith([]any{alSym("pid"), alSym("i64")}, nil, nil),
								func() any {
									return alAnd(
										xaoTypeExprPWith([]any{alSym("pid"), []any{alSym("or"), alSym("i64"), alSym("str")}}, nil, nil),
										func() any {
											return alAnd(
												xaoTypeExprPWith([]any{alSym("pid"), alSym("a")}, tpA, nil),
												func() any {
													return alAnd(
														xaoTypeExprPWith([]any{alSym("or"), alSym("i64"), alSym("str")}, nil, nil),
														func() any {
															return alAnd(
																xaoTypeExprPWith([]any{alSym("or"), alSym("i64"), alSym("str"), alSym("bool")}, nil, nil),
																func() any {
																	return alAnd(
																		xaoTypeExprPWith(
																			[]any{alSym("or"), []any{alSym("or"), alSym("i64"), alSym("str")}, alSym("bool")},
																			nil,
																			nil,
																		),
																		func() any {
																			return alAnd(
																				xaoTypeExprPWith([]any{alSym("or"), alSym("i64"), nil}, nil, nil),
																				func() any {
																					return alAnd(
																						xaoTypeExprPWith([]any{alSym("or"), nil, alSym("i64")}, nil, nil),
																						func() any {
																							return alAnd(
																								xaoTypeExprPWith(
																									[]any{alSym("or"), []any{alSym("or"), alSym("i64"), nil}, alSym("str")},
																									nil,
																									nil,
																								),
																								func() any {
																									return alAnd(
																										xaoTypeExprPWith([]any{alSym("or"), []any{alSym("pid"), alSym("i64")}, alSym("str")}, nil, nil),
																										func() any {
																											return alAnd(
																												xaoTypeExprPWithEff(
																													[]any{
																														alSym("or"),
																														[]any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")},
																														alSym("str"),
																													},
																													nil,
																													epE,
																													nil,
																												),
																												func() any {
																													return alAnd(
																														xaoTypeExprPWithEff(
																															[]any{alSym("pid"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
																															nil,
																															epE,
																															nil,
																														),
																														func() any {
																															return ((xaoTypeExprPWith(alSym("or"), nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("or")}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("or"), alSym("i64")}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("or"), nil, nil}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("or"), nil, []any{alSym("or"), nil, nil}}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("or"), alSym("!vec"), alSym("i64")}, nil, true) == nil) &&
																																(xaoTypeExprPWith(
																																	[]any{alSym("or"), alSym("i64"), []any{alSym("!vec"), alSym("i64")}},
																																	nil,
																																	true,
																																) == nil) &&
																																(xaoTypeExprPWith(
																																	[]any{alSym("or"), alSym("i64"), []any{alSym("or"), alSym("str"), alSym("!map")}},
																																	nil,
																																	true,
																																) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("or"), []any{alSym("list"), nil}, alSym("i64")}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("pid")}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("pid"), alSym("i64"), alSym("str")}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("pid"), nil}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("pid"), alSym("!vec")}, nil, true) == nil) &&
																																(xaoTypeExprPWith([]any{alSym("pid"), []any{alSym("!vec"), alSym("i64")}}, nil, true) == nil) &&
																																(xaoTypeExprPWith(
																																	[]any{alSym("pid"), []any{alSym("or"), alSym("!vec"), alSym("i64")}},
																																	nil,
																																	true,
																																) == nil) &&
																																(xaoTypeExprPWithEff(
																																	[]any{
																																		alSym("or"),
																																		[]any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")},
																																		alSym("str"),
																																	},
																																	nil,
																																	nil,
																																	true,
																																) == nil) &&
																																(xaoTypeExprPWithEff(
																																	[]any{alSym("pid"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
																																	nil,
																																	nil,
																																	true,
																																) == nil))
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
	r1 := xaoStReport(
		"t9a-type-validation",
		tTypesOk,
		"(pid M) and (or T1 T2 ...) validation, nested or, (or T nil), and !unique/arity rejections",
	)
	return r1
}

// t9a part 2: return type vs refinement disambiguation for unions.
// !caps: (!io !fs !try)
func xaoStT9aRetUnion(laws any, tmpDir any) any {
	retOk := alAnd(
		xaoProperListAllP(
			[]any{
				[]any{alSym("or"), alSym("i64"), alSym("str")},
				[]any{alSym("or"), alSym("i64"), alSym("str"), alSym("bool")},
				[]any{alSym("or"), alSym("i64"), nil},
			},
			func(ty any) any {
				return xaoStUnsplitTypeP(ty)
			},
		),
		func() any {
			return alAnd(
				alEqual(xaoSplitRetRefinementWith(
					[]any{
						[]any{alSym("or"), alSym("i64"), alSym("str")},
						[]any{alSym("not"), []any{alSym("null"), alSym("result")}},
					},
					nil,
				), alCons([]any{alSym("or"), alSym("i64"), alSym("str")}, []any{alSym("not"), []any{alSym("null"), alSym("result")}})),
				func() any {
					return alAnd(
						xaoProperListAllP(
							[]any{
								[]any{alSym("pid"), alSym("i64")},
								[]any{alSym("pid"), []any{alSym("list"), alSym("i64")}},
								[]any{alSym("pid"), []any{alSym("or"), alSym("i64"), alSym("str")}},
								[]any{alSym("list"), []any{alSym("or"), alSym("i64"), alSym("str")}},
								[]any{alSym("option"), []any{alSym("or"), alSym("i64"), alSym("str")}},
							},
							func(ty any) any {
								return xaoStUnsplitTypeP(ty)
							},
						),
						func() any {
							return (alEqual(xaoSplitRetRefinementWith(
									[]any{
										[]any{alSym("pid"), alSym("i64")},
										[]any{alSym("not"), []any{alSym("null"), alSym("result")}},
									},
									nil,
								), alCons([]any{alSym("pid"), alSym("i64")}, []any{alSym("not"), []any{alSym("null"), alSym("result")}})) &&
								alEqual(xaoSplitRetRefinementWith(
									[]any{alSym("pid"), []any{alSym("not"), []any{alSym("null"), alSym("result")}}},
									nil,
								), alCons(alSym("pid"), []any{alSym("not"), []any{alSym("null"), alSym("result")}})) &&
								alEqual(xaoSplitRetRefinementWith(
									[]any{
										alSym("pid"),
										[]any{
											alSym("or"),
											[]any{alSym("eq"), alSym("result"), alSym("p")},
											[]any{alSym("null"), alSym("result")},
										},
									},
									nil,
								), alCons(alSym("pid"), []any{
									alSym("or"),
									[]any{alSym("eq"), alSym("result"), alSym("p")},
									[]any{alSym("null"), alSym("result")},
								})) &&
								alEqual(xaoSplitRetRefinementWith(
									[]any{
										alSym("list"),
										[]any{alSym("or"), []any{alSym(">"), alSym("x"), 0}, []any{alSym("<"), alSym("x"), 10}},
									},
									nil,
								), alCons(alSym("list"), []any{alSym("or"), []any{alSym(">"), alSym("x"), 0}, []any{alSym("<"), alSym("x"), 10}})) &&
								alEqual(xaoSplitRetRefinementWith(
									[]any{
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{alSym(">"), alSym("result"), 0},
											[]any{alSym("="), alSym("result"), -1},
										},
									},
									nil,
								), alCons(alSym("i64"), []any{
									alSym("or"),
									[]any{alSym(">"), alSym("result"), 0},
									[]any{alSym("="), alSym("result"), -1},
								})) &&
								(xaoUserStructRetP([]any{alSym("or"), alSym("i64"), alSym("str")}) == nil) &&
								(xaoUserStructRetP([]any{alSym("pid"), alSym("i64")}) == nil) &&
								(xaoUserStructRetP(
									[]any{
										[]any{alSym("or"), alSym("i64"), alSym("str")},
										[]any{alSym("not"), []any{alSym("null"), alSym("result")}},
									},
								) == nil) &&
								(!(alHead(xaoParseProgram("(def f ((x i64)) -> (or i64 str) (->> x (+ 1)))")) == nil)) &&
								(alHead(xaoParseProgram("(def f ((x i64)) -> ((or i64 str) (->>)) x)")) == nil))
						},
					)
				},
			)
		},
	)
	r2 := xaoStReport(
		"t9a-ret-union-vs-refinement",
		retOk,
		"-> (or i64 str) and -> (pid M) parsed as types, not refinements; true refinements preserved",
	)
	return r2
}

// t9a part 3: &rest params, lambda validation and purity classification.
// !caps: (!io !fs !try)
func xaoStT9aParamsPurity(laws any, tmpDir any, epE any) any {
	paramsOk := alAnd(
		func() any {
			ok, fp, rp := xaoParseParams(
			[]any{
				[]any{alSym("a"), alSym("i64")},
				alSym("&rest"),
				[]any{alSym("xs"), []any{alSym("list"), alSym("str")}},
			},
		)
			return alAnd(
				ok,
				func() any {
					return (alEqual(fp, []any{[]any{alSym("a"), alSym("i64")}}) &&
						alEqual(rp, []any{alSym("xs"), []any{alSym("list"), alSym("str")}}))
				},
			)
		}(),
		func() any {
			return alAnd(
				func() any {
					ok, fp, rp := xaoParseParams(
					[]any{
						alSym("&rest"),
						[]any{alSym("xs"), []any{alSym("list"), []any{alSym("or"), alSym("i64"), alSym("str")}}},
					},
				)
					return alAnd(
						ok,
						func() any {
							return ((fp == nil) &&
								alEqual(rp, []any{alSym("xs"), []any{alSym("list"), []any{alSym("or"), alSym("i64"), alSym("str")}}}))
						},
					)
				}(),
				func() any {
					return alAnd(
						func() any {
							ok, fp, rp := xaoParseParams([]any{alSym("a"), alSym("&rest"), alSym("xs")})
							return alAnd(ok, func() any { return (alEqual(fp, []any{alSym("a")}) && alEqual(rp, alSym("xs"))) })
						}(),
						func() any {
							return alAnd(
								func() any {
									ok, fp, rp := xaoParseParams(
									[]any{
										[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
										alSym("&rest"),
										[]any{alSym("xs"), alSym("list")},
									},
								)
									return alAnd(
										ok,
										func() any {
											return (alEqual(fp, []any{[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}}}) &&
												alEqual(rp, []any{alSym("xs"), alSym("list")}))
										},
									)
								}(),
								func() any {
									return alAnd(
										func() any {
											ok, _, _ := xaoParseParams([]any{alSym("a"), alSym("&rest")})
											return (ok == nil)
										}(),
										func() any {
											return alAnd(
												func() any {
													ok, _, _ := xaoParseParams([]any{alSym("&rest"), alSym("a"), alSym("b")})
													return (ok == nil)
												}(),
												func() any {
													return alAnd(
														func() any {
															ok, _, _ := xaoParseParams([]any{alSym("&rest"), alSym("&rest")})
															return (ok == nil)
														}(),
														func() any {
															return alAnd(
																func() any {
																	ok, _, _ := xaoParseParams([]any{alSym("a"), alSym("&rest"), []any{alSym("xs"), alSym("i64")}})
																	return (ok == nil)
																}(),
																func() any {
																	return alAnd(
																		func() any {
																			ok, _, _ := xaoParseParams([]any{alSym("a"), alSym("&rest"), []any{alSym("xs"), []any{alSym("list"), alSym("!vec")}}})
																			return (ok == nil)
																		}(),
																		func() any {
																			return alAnd(
																				func() any {
																					ok, _, _ := xaoParseParams(
																					[]any{
																						alSym("a"),
																						alSym("&rest"),
																						[]any{alSym("xs"), []any{alSym("list"), alSym("i64"), alSym("str")}},
																					},
																				)
																					return (ok == nil)
																				}(),
																				func() any {
																					return alAnd(
																						xaoValidLambdaFormP(
																							[]any{
																								alSym("lambda"),
																								[]any{
																									[]any{alSym("x"), alSym("i64")},
																									alSym("&rest"),
																									[]any{alSym("xs"), []any{alSym("list"), alSym("str")}},
																								},
																								alSym("->"),
																								[]any{alSym("or"), alSym("i64"), alSym("str")},
																								alSym("x"),
																							},
																						),
																						func() any {
																							return alAnd(
																								xaoValidLambdaFormP(
																									[]any{
																										alSym("lambda"),
																										[]any{
																											[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
																											alSym("&rest"),
																											[]any{alSym("xs"), []any{alSym("list"), []any{alSym("pid"), alSym("i64")}}},
																										},
																										alSym("->"),
																										[]any{alSym("pid"), alSym("i64")},
																										alSym("p"),
																									},
																								),
																								func() any {
																									return alAnd(
																										xaoValidLambdaFormP([]any{alSym("lambda"), []any{alSym("x"), alSym("&rest"), alSym("xs")}, alSym("xs")}),
																										func() any {
																											return alAnd(
																												(xaoValidLambdaFormP([]any{alSym("lambda"), []any{alSym("x"), alSym("&rest")}, alSym("x")}) == nil),
																												func() any {
																													return alAnd(
																														(xaoValidLambdaFormP([]any{alSym("lambda"), []any{alSym("&rest"), []any{alSym("xs"), alSym("i64")}}, alSym("xs")}) == nil),
																														func() any {
																															return alAnd(
																																(xaoValidLambdaFormP(
																																	[]any{
																																		alSym("lambda"),
																																		[]any{alSym("&rest"), []any{alSym("xs"), []any{alSym("list"), alSym("!vec")}}},
																																		alSym("xs"),
																																	},
																																) == nil),
																																func() any {
																																	return alAnd(
																																		(xaoValidLambdaFormP(
																																			[]any{
																																				alSym("lambda"),
																																				[]any{[]any{alSym("x"), []any{alSym("or"), alSym("!vec"), alSym("i64")}}},
																																				alSym("x"),
																																			},
																																		) == nil),
																																		func() any {
																																			return alAnd(
																																				(xaoValidLambdaFormP([]any{alSym("lambda"), []any{[]any{alSym("p"), []any{alSym("pid"), alSym("!vec")}}}, alSym("p")}) == nil),
																																				func() any {
																																					return alAnd(
																																						(xaoValidLambdaFormP(
																																							[]any{
																																								alSym("lambda"),
																																								[]any{[]any{alSym("x"), alSym("i64")}},
																																								alSym("->"),
																																								[]any{alSym("or"), alSym("!vec"), alSym("i64")},
																																								alSym("x"),
																																							},
																																						) == nil),
																																						func() any {
																																							return alAnd(
																																								(xaoValidLambdaFormP(
																																									[]any{
																																										alSym("lambda"),
																																										[]any{[]any{alSym("x"), alSym("i64")}},
																																										alSym("->"),
																																										[]any{alSym("pid"), alSym("!vec")},
																																										alSym("x"),
																																									},
																																								) == nil),
																																								func() any {
																																									return alAnd(
																																										xaoValidLambdaFormWithP(
																																											[]any{
																																												alSym("lambda"),
																																												[]any{
																																													[]any{
																																														alSym("f"),
																																														[]any{
																																															alSym("or"),
																																															[]any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")},
																																															alSym("str"),
																																														},
																																													},
																																													alSym("&rest"),
																																													[]any{alSym("xs"), []any{alSym("list"), alSym("i64")}},
																																												},
																																												alSym("->"),
																																												alSym("i64"),
																																												1,
																																											},
																																											epE,
																																										),
																																										func() any {
																																											return (xaoValidLambdaFormP(
																																												[]any{
																																													alSym("lambda"),
																																													[]any{
																																														[]any{
																																															alSym("f"),
																																															[]any{
																																																alSym("or"),
																																																[]any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")},
																																																alSym("str"),
																																															},
																																														},
																																													},
																																													alSym("->"),
																																													alSym("i64"),
																																													1,
																																												},
																																											) == nil)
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
	impForms := alTail(xaoParseProgram(alCat("(def pid-pass ((p (pid i64))) -> (pid i64) p)\n", "(def rest-pure ((n i64) &rest (xs (list (or i64 str)))) -> i64 n)\n", "(def actor-send ((p (pid i64)) (m i64)) !actors (send p m))\n", "(def bad-rest ((n i64) &rest (xs i64)) n)\n")))
	impMap := xaoFindImpureDefuns(impForms)
	pureOk := alAnd(
		xaoPureExprP([]any{alSym("pidp"), alSym("p")}),
		func() any {
			return alAnd(
				xaoPureExprP([]any{alSym("list"), alSym("p"), alSym("q")}),
				func() any {
					return alAnd(
						xaoPureExprP(
							[]any{
								alSym("lambda"),
								[]any{[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}}},
								alSym("->"),
								[]any{alSym("pid"), alSym("i64")},
								alSym("p"),
							},
						),
						func() any {
							return alAnd(
								xaoPureExprP(
									[]any{
										alSym("lambda"),
										[]any{[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("str")}}},
										alSym("->"),
										[]any{alSym("or"), alSym("i64"), alSym("str")},
										alSym("x"),
									},
								),
								func() any {
									return alAnd(
										xaoPureExprP(
											[]any{
												alSym("lambda"),
												[]any{
													[]any{alSym("n"), alSym("i64")},
													alSym("&rest"),
													[]any{alSym("xs"), []any{alSym("list"), alSym("i64")}},
												},
												alSym("->"),
												[]any{alSym("list"), alSym("i64")},
												alSym("xs"),
											},
										),
										func() any {
											return alAnd(
												xaoPureExprP(
													[]any{
														alSym("let"),
														[]any{
															[]any{[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("str")}}, 1},
															[]any{[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}}, alSym("q")},
														},
														[]any{alSym("list"), alSym("x"), alSym("p")},
													},
												),
												func() any {
													return alAnd(
														xaoPureExprP(
															[]any{
																alSym("bind"),
																[]any{
																	[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("str")}},
																	[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
																},
																alSym("q"),
																[]any{alSym("list"), alSym("x"), alSym("p")},
															},
														),
														func() any {
															return ((xaoPureExprP(
																	[]any{
																		alSym("bind"),
																		[]any{[]any{alSym("x"), []any{alSym("or"), alSym("!vec"), alSym("i64")}}},
																		alSym("q"),
																		alSym("x"),
																	},
																) == nil) &&
																(xaoPureExprP(
																	[]any{
																		alSym("bind"),
																		[]any{[]any{alSym("p"), []any{alSym("pid"), alSym("!vec")}}},
																		alSym("q"),
																		alSym("p"),
																	},
																) == nil) &&
																(xaoPureExprP([]any{alSym("send"), alSym("p"), 1}) == nil) &&
																(xaoPureExprP([]any{alSym("recv")}) == nil) &&
																(xaoPureExprP([]any{alSym("recv-match"), []any{alSym("m"), alSym("m")}}) == nil) &&
																(xaoPureExprP([]any{alSym("spawn"), alSym("worker"), 0}) == nil) &&
																(xaoPureExprP([]any{alSym("self")}) == nil) &&
																(xaoPureExprP([]any{alSym("lambda"), []any{[]any{alSym("p"), []any{alSym("pid"), alSym("!vec")}}}, alSym("p")}) == nil) &&
																(xaoPureExprP([]any{alSym("lambda"), []any{alSym("x"), alSym("&rest")}, alSym("x")}) == nil) &&
																(!(alHas(impMap, alSym("pid-pass")))) &&
																(!(alHas(impMap, alSym("rest-pure")))) &&
																alHas(impMap, alSym("actor-send")) &&
																alHas(impMap, alSym("bad-rest")))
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
	r3 := xaoStReport(
		"t9a-params-lambda-purity",
		alAnd(paramsOk, func() any { return pureOk }),
		func() any { if (alTruthy(paramsOk) && alTruthy(pureOk)) { return "&rest params, lambda forms, pure (pid M)/union/rest values, and impure actor ops classified" }; return alCat("params=", alStr(paramsOk), " pure=", alStr(pureOk)) }(),
	)
	return r3
}

// t9a part 4: i64 law guards are blocked on union/pid vars and stay active on plain i64 vars.
// !caps: (!io !fs !try)
func xaoStT9aLawGuards(laws any, tmpDir any) any {
	lawSrc := alCat("(def u-union ((x (or i64 str))) (list (fx+ x 0) (fx* x 1) (fx* x 0) (fx* x 8) (fx- x x) (+ x 0)))\n", "(def u-opt ((x (or i64 nil))) (list (fx+ x 0) (fx* x 8)))\n", "(def u-pid ((p (pid i64))) (list (fx+ p 0) (fx* p 8) (fx* p 0)))\n", "(def u-pid-bare ((p pid)) (list (fx+ p 0) (fx* p 8)))\n", "(def u-let () (let (((x (or i64 str)) 5)) (list (fx+ x 0) (fx* x 8))))\n", "(def u-lam () (lambda ((x (or i64 str)) (p (pid i64))) -> (or i64 str) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n", "(def u-bind ((q (pid i64))) (bind ((x (or i64 str)) (p (pid i64))) (values 5 q) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n", "(def u-setq ((x (or i64 str))) (progn (setq x 5) (fx* x 8)))\n", "(def ok-i64 ((x i64) (u (or i64 str)) (p (pid i64))) -> (or i64 str) (if (null u) (fx+ x 0) (fx* x 8)))\n", "(def ok-rest ((n i64) &rest (xs (list i64))) -> i64 (if (null xs) (fx+ n 0) (fx* n 8)))\n", "(def keep-rest-var ((n i64) &rest (xs (list i64))) (fx* xs 8))\n", "(def bad-def-union ((x (or !vec i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-def-pid ((p (pid !vec)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-def-rest ((n i64) &rest (xs i64)) -> i64 (fx+ n 0))\n")
	lawExp := []any{
		[]any{
			alSym("def"),
			alSym("u-union"),
			[]any{[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("str")}}},
			[]any{
				alSym("list"),
				[]any{alSym("fx+"), alSym("x"), 0},
				[]any{alSym("fx*"), alSym("x"), 1},
				[]any{alSym("fx*"), alSym("x"), 0},
				[]any{alSym("fx*"), alSym("x"), 8},
				[]any{alSym("fx-"), alSym("x"), alSym("x")},
				[]any{alSym("+"), alSym("x"), 0},
			},
		},
		[]any{
			alSym("def"),
			alSym("u-opt"),
			[]any{[]any{alSym("x"), []any{alSym("or"), alSym("i64"), nil}}},
			[]any{alSym("list"), []any{alSym("fx+"), alSym("x"), 0}, []any{alSym("fx*"), alSym("x"), 8}},
		},
		[]any{
			alSym("def"),
			alSym("u-pid"),
			[]any{[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}}},
			[]any{
				alSym("list"),
				[]any{alSym("fx+"), alSym("p"), 0},
				[]any{alSym("fx*"), alSym("p"), 8},
				[]any{alSym("fx*"), alSym("p"), 0},
			},
		},
		[]any{
			alSym("def"),
			alSym("u-pid-bare"),
			[]any{[]any{alSym("p"), alSym("pid")}},
			[]any{alSym("list"), []any{alSym("fx+"), alSym("p"), 0}, []any{alSym("fx*"), alSym("p"), 8}},
		},
		[]any{
			alSym("def"),
			alSym("u-let"),
			nil,
			[]any{
				alSym("let"),
				[]any{[]any{[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("str")}}, 5}},
				[]any{alSym("list"), []any{alSym("fx+"), alSym("x"), 0}, []any{alSym("fx*"), alSym("x"), 8}},
			},
		},
		[]any{
			alSym("def"),
			alSym("u-lam"),
			nil,
			[]any{
				alSym("lambda"),
				[]any{
					[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("str")}},
					[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
				},
				alSym("->"),
				[]any{alSym("or"), alSym("i64"), alSym("str")},
				[]any{
					alSym("list"),
					[]any{alSym("fx+"), alSym("x"), 0},
					[]any{alSym("fx*"), alSym("x"), 8},
					[]any{alSym("fx*"), alSym("p"), 8},
				},
			},
		},
		[]any{
			alSym("def"),
			alSym("u-bind"),
			[]any{[]any{alSym("q"), []any{alSym("pid"), alSym("i64")}}},
			[]any{
				alSym("bind"),
				[]any{
					[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("str")}},
					[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
				},
				[]any{alSym("values"), 5, alSym("q")},
				[]any{
					alSym("list"),
					[]any{alSym("fx+"), alSym("x"), 0},
					[]any{alSym("fx*"), alSym("x"), 8},
					[]any{alSym("fx*"), alSym("p"), 8},
				},
			},
		},
		[]any{
			alSym("def"),
			alSym("u-setq"),
			[]any{[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("str")}}},
			[]any{alSym("progn"), []any{alSym("setq"), alSym("x"), 5}, []any{alSym("fx*"), alSym("x"), 8}},
		},
		[]any{
			alSym("def"),
			alSym("ok-i64"),
			[]any{
				[]any{alSym("x"), alSym("i64")},
				[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}},
				[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
			},
			alSym("->"),
			[]any{alSym("or"), alSym("i64"), alSym("str")},
			[]any{
				alSym("if"),
				[]any{alSym("null"), alSym("u")},
				alSym("x"),
				[]any{alSym("fxshl"), alSym("x"), 3},
			},
		},
		[]any{
			alSym("def"),
			alSym("ok-rest"),
			[]any{
				[]any{alSym("n"), alSym("i64")},
				alSym("&rest"),
				[]any{alSym("xs"), []any{alSym("list"), alSym("i64")}},
			},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("null"), alSym("xs")},
				alSym("n"),
				[]any{alSym("fxshl"), alSym("n"), 3},
			},
		},
		[]any{
			alSym("def"),
			alSym("keep-rest-var"),
			[]any{
				[]any{alSym("n"), alSym("i64")},
				alSym("&rest"),
				[]any{alSym("xs"), []any{alSym("list"), alSym("i64")}},
			},
			[]any{alSym("fx*"), alSym("xs"), 8},
		},
		[]any{
			alSym("def"),
			alSym("bad-def-union"),
			[]any{
				[]any{alSym("x"), []any{alSym("or"), alSym("!vec"), alSym("i64")}},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			alSym("i64"),
			[]any{alSym("fx+"), alSym("n"), 0},
		},
		[]any{
			alSym("def"),
			alSym("bad-def-pid"),
			[]any{[]any{alSym("p"), []any{alSym("pid"), alSym("!vec")}}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			alSym("i64"),
			[]any{alSym("fx+"), alSym("n"), 0},
		},
		[]any{
			alSym("def"),
			alSym("bad-def-rest"),
			[]any{[]any{alSym("n"), alSym("i64")}, alSym("&rest"), []any{alSym("xs"), alSym("i64")}},
			alSym("->"),
			alSym("i64"),
			[]any{alSym("fx+"), alSym("n"), 0},
		},
	}
	lawProgOk := xaoStCheckProg("t9a-law-guards-prog", lawSrc, lawExp, laws)
	lmap := xaoBuildLawMap(laws)
	ivNonint := alPut(alPut(map[any]any{}, alSym("u"), alSym("non-int")), alSym("n"), alSym("fix"))
	verOk := alAnd(
		(xaoVerifyOneStepCtx(
			[]any{alSym("fx*"), alSym("u"), 8},
			[]any{alSym("fxshl"), alSym("u"), 3},
			alSym("fxmul-8-r"),
			alSym("fwd"),
			lmap,
			nil,
			map[any]any{},
			ivNonint,
		) == nil),
		func() any {
			return alAnd(
				(xaoVerifyOneStepCtx(
					[]any{alSym("fx+"), alSym("u"), 0},
					alSym("u"),
					alSym("fxadd-zero-r"),
					alSym("fwd"),
					lmap,
					nil,
					map[any]any{},
					ivNonint,
				) == nil),
				func() any {
					return alAnd(
						xaoVerifyOneStepCtx(
							[]any{alSym("fx*"), alSym("n"), 8},
							[]any{alSym("fxshl"), alSym("n"), 3},
							alSym("fxmul-8-r"),
							alSym("fwd"),
							lmap,
							nil,
							map[any]any{},
							ivNonint,
						),
						func() any {
							return xaoVerifyOneStepCtx(
								[]any{
									alSym("lambda"),
									[]any{
										[]any{alSym("x"), alSym("i64")},
										alSym("&rest"),
										[]any{alSym("xs"), []any{alSym("list"), alSym("str")}},
									},
									alSym("->"),
									[]any{alSym("or"), alSym("i64"), alSym("str")},
									[]any{alSym("fx+"), alSym("n"), 0},
								},
								[]any{
									alSym("lambda"),
									[]any{
										[]any{alSym("x"), alSym("i64")},
										alSym("&rest"),
										[]any{alSym("xs"), []any{alSym("list"), alSym("str")}},
									},
									alSym("->"),
									[]any{alSym("or"), alSym("i64"), alSym("str")},
									alSym("n"),
								},
								alSym("fxadd-zero-r"),
								alSym("fwd"),
								lmap,
								nil,
								map[any]any{},
								ivNonint,
							)
						},
					)
				},
			)
		},
	)
	r4 := xaoStReport(
		"t9a-law-guards-and-verifier",
		alAnd(lawProgOk, func() any { return verOk }),
		"i64 laws blocked on union/pid/rest vars, active on plain i64, verifier consistent",
	)
	return r4
}

// t9a part 5: round-trip preservation across def/lambda/let/bind/struct/data/type plus Lean cert emission.
// !caps: (!io !fs !try)
func xaoStT9aRoundTrip(laws any, tmpDir any) any {
	rtSrc := alCat("(type msg-t (or i64 str))\n", "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n", "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n", "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v (fx+ n 0))) (fx+ n 0)))))\n")
	rtExp := alCat("(type msg-t (or i64 str))\n\n", "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n\n", "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n\n", "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v n)) n))))\n")
	rtOk := xaoStCheckText("t9a-round-trip-text", rtSrc, rtExp, laws)
	certP := xaoParseProgram(alCat("(def cert-t9a ((n i64) (u (or i64 str)) (p (pid i64)) &rest (xs (list str))) -> i64 (fx+ n 0))\n", "(def cert-t9a-let ((n i64)) -> i64 (let (((u (or i64 str)) 5)) (fx+ n 0)))\n"))
	certOk := alAnd(
		alHead(certP),
		func() any {
			return func() any {
				of, _, cr := xaoOptimizeProgramCertEx(alTail(certP), laws, 4, 250, true)
				leanTxt := xaoEmitLeanProofText(cr, laws)
				return alAnd(
					alEqual(of, []any{
						[]any{
							alSym("def"),
							alSym("cert-t9a"),
							[]any{
								[]any{alSym("n"), alSym("i64")},
								[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}},
								[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
								alSym("&rest"),
								[]any{alSym("xs"), []any{alSym("list"), alSym("str")}},
							},
							alSym("->"),
							alSym("i64"),
							alSym("n"),
						},
						[]any{
							alSym("def"),
							alSym("cert-t9a-let"),
							[]any{[]any{alSym("n"), alSym("i64")}},
							alSym("->"),
							alSym("i64"),
							[]any{
								alSym("let"),
								[]any{[]any{[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}}, 5}},
								alSym("n"),
							},
						},
					}),
					func() any {
						return alAnd(
							xaoStrContainsP(leanTxt, "theorem opt_cert_t9a_sound"),
							func() any {
								return alAnd(
									xaoStrContainsP(leanTxt, "theorem opt_cert_t9a_let_sound"),
									func() any {
										return alAnd(
											xaoStrContainsP(leanTxt, "(p_n : BitVec 61)"),
											func() any {
												return alAnd(
													xaoStrContainsP(leanTxt, "(p_u : OptVal)"),
													func() any {
														return alAnd(
															xaoStrContainsP(leanTxt, "(p_p : OptVal)"),
															func() any {
																return alAnd(
																	xaoStrContainsP(leanTxt, "(p_xs : OptVal)"),
																	func() any {
																		return (!(alTruthy(xaoStrContainsP(leanTxt, "p___rest"))))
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
			}()
		},
	)
	r5 := xaoStReport(
		"t9a-round-trip-and-lean-cert",
		alAnd(rtOk, func() any { return certOk }),
		"byte-identical annotation round-trip across def/lambda/let/bind/struct/data/type and Lean cert ok",
	)
	return r5
}

// t9a part 6: adversarial audit regressions CRITICAL-1/2, HIGH-1/2/3 and MEDIUM-1/2.
// !caps: (!io !fs !try)
func xaoStT9aAdversarial(laws any, tmpDir any) any {
	advUnitOk := alAnd(
		xaoTypeExprPWith([]any{alSym("result"), alSym("i64"), alSym("str")}, nil, true),
		func() any {
			return alAnd(
				xaoTypeExprPWith(
					[]any{alSym("pid"), []any{alSym("result"), alSym("i64"), alSym("str")}},
					nil,
					true,
				),
				func() any {
					return alAnd(
						xaoTypeExprPWith(
							[]any{alSym("or"), []any{alSym("result"), alSym("i64"), alSym("str")}, nil},
							nil,
							true,
						),
						func() any {
							return alAnd(
								alEqual(xaoSplitRetRefinementWith(
									[]any{alSym("pid"), []any{alSym("result"), alSym("i64"), alSym("str")}},
									nil,
								), alCons([]any{alSym("pid"), []any{alSym("result"), alSym("i64"), alSym("str")}}, nil)),
								func() any {
									return alAnd(
										alEqual(xaoSplitRetRefinementWith(
											[]any{alSym("list"), []any{alSym("result"), alSym("i64"), alSym("str")}},
											nil,
										), alCons([]any{alSym("list"), []any{alSym("result"), alSym("i64"), alSym("str")}}, nil)),
										func() any {
											return alAnd(
												alEqual(xaoSplitRetRefinementWith(
													[]any{alSym("option"), []any{alSym("result"), alSym("i64"), alSym("str")}},
													nil,
												), alCons([]any{alSym("option"), []any{alSym("result"), alSym("i64"), alSym("str")}}, nil)),
												func() any {
													return alAnd(
														alEqual(xaoSplitRetRefinementWith(
															[]any{alSym("pid"), []any{alSym("or"), alSym("!vec"), alSym("i64")}},
															nil,
														), alCons([]any{alSym("pid"), []any{alSym("or"), alSym("!vec"), alSym("i64")}}, nil)),
														func() any {
															return alAnd(
																alEqual(xaoSplitRetRefinementWith(
																	[]any{alSym("option"), []any{alSym("or"), alSym("!vec"), alSym("i64")}},
																	nil,
																), alCons([]any{alSym("option"), []any{alSym("or"), alSym("!vec"), alSym("i64")}}, nil)),
																func() any {
																	return alAnd(
																		func() any {
																			ok, _, _ := xaoParseParams([]any{alSym("a"), alSym("&rest"), true})
																			return (ok == nil)
																		}(),
																		func() any {
																			return alAnd(
																				(xaoValidLambdaFormP(
																					[]any{
																						alSym("lambda"),
																						[]any{alSym("a"), alSym("&rest"), []any{true, []any{alSym("list"), alSym("i64")}}},
																						alSym("a"),
																					},
																				) == nil),
																				func() any {
																					return alAnd(
																						func() any {
																							ok, _, _ := xaoParseParams([]any{alSym("xs"), alSym("&rest"), []any{alSym("xs"), []any{alSym("list"), alSym("i64")}}})
																							return (ok == nil)
																						}(),
																						func() any {
																							return alAnd(
																								(xaoValidLambdaFormP([]any{alSym("lambda"), []any{alSym("xs"), alSym("&rest"), alSym("xs")}, alSym("xs")}) == nil),
																								func() any {
																									return alAnd(
																										func() any {
																											ok, _, _ := xaoParseParams(
																											[]any{
																												alSym("_"),
																												alSym("_"),
																												alSym("&rest"),
																												[]any{alSym("xs"), []any{alSym("list"), alSym("i64")}},
																											},
																										)
																											return ok
																										}(),
																										func() any {
																											return ((xaoPureExprP(
																													[]any{
																														alSym("let"),
																														[]any{[]any{[]any{alSym("x"), []any{alSym("or"), alSym("!vec"), alSym("i64")}}, 1}},
																														alSym("x"),
																													},
																												) == nil) &&
																												(xaoPureExprP(
																													[]any{
																														alSym("let"),
																														[]any{[]any{[]any{alSym("p"), []any{alSym("pid"), alSym("!vec")}}, alSym("q")}},
																														alSym("p"),
																													},
																												) == nil) &&
																												(xaoPureExprP(
																													[]any{
																														alSym("let*"),
																														[]any{[]any{[]any{alSym("x"), []any{alSym("or"), nil, nil}}, 1}},
																														alSym("x"),
																													},
																												) == nil) &&
																												(xaoPureExprP([]any{alSym("let"), []any{[]any{[]any{alSym("&rest"), alSym("i64")}, 1}}, 1}) == nil) &&
																												(xaoPureExprP(
																													[]any{
																														alSym("let"),
																														[]any{[]any{[]any{alSym("x"), alSym("i64"), alSym("extra")}}, 1},
																														alSym("x"),
																													},
																												) == nil))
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
	advSrc := alCat("(type msg-t (or i64 str))\n", "(def c1-compound ((u (or i64 str)) (p (pid i64)) &rest (xs (list (or i64 str)))) (list (fx* (let ((y u)) y) 8) (fx* (cond (t u)) 8) (fx* (match u (v v)) 8) (fx* (car xs) 8) (fx* (or u \"hi\") 8) (fx* (and t u) 8) (fx* (case 1 (1 p)) 8) (fx* (bind (a) u a) 8) (fx* (with-arena u) 8) (fx* (pidp p) 8) (fx* (list p) 8) (fx* 'foo 8)))\n", "(def c2-alias ((c bool) (u (or i64 str)) (p (pid i64)) &rest xs) (list (let ((y u)) (fx* y 8)) (let* ((y p)) (fx* y 8)) (let ((y xs)) (fx* y 8)) (let ((y (if c u 5))) (fx* y 8)) (fx* xs 8) (lambda ((n i64) &rest ys) (fx* ys 8))))\n", "(def c2-type-alias ((m msg-t)) (list (fx* m 8) (let (((k msg-t) 5)) (fx+ k 0))))\n", "(def c2-match-setq ((u (or i64 str))) !actors (list (match u (v (fx* v 8))) (match u (u (fx* u 8))) (recv-match (m (fx* m 8))) (let ((y 5)) (setq y u) (fx* y 8))))\n", "(def h1-result-param ((r (Result i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "(def h1-result-ret ((r (Result i64 str)) (n i64)) -> (Result i64 str) (Ok (fx+ 2 3)))\n", "(def h2-bad1 ((n i64)) -> (pid (or !vec i64)) (fx+ n 0))\n", "(def h2-bad2 ((n i64)) -> (list (or !vec i64)) (fx+ n 0))\n", "(def h2-bad3 ((n i64)) -> (pid (or nil nil)) (fx+ n 0))\n", "(def h2-bad4 ((n i64)) -> (pid (or i64)) (fx+ n 0))\n", "(def h2-bad5 ((n i64)) -> (pid (or (fn (i64) i64 !e) str)) (fx+ n 0))\n", "(def h2-bad6 ((n i64)) -> (Option (or !vec i64)) (fx+ n 0))\n", "(def h3-bad-let ((n i64)) -> i64 (let (((x (or !vec i64)) 1)) (fx+ n 0)))\n")
	advExp := []any{
		[]any{alSym("type"), alSym("msg-t"), []any{alSym("or"), alSym("i64"), alSym("str")}},
		[]any{
			alSym("def"),
			alSym("c1-compound"),
			[]any{
				[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}},
				[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
				alSym("&rest"),
				[]any{alSym("xs"), []any{alSym("list"), []any{alSym("or"), alSym("i64"), alSym("str")}}},
			},
			[]any{
				alSym("list"),
				[]any{alSym("fx*"), []any{alSym("let"), []any{[]any{alSym("y"), alSym("u")}}, alSym("y")}, 8},
				[]any{alSym("fx*"), []any{alSym("cond"), []any{true, alSym("u")}}, 8},
				[]any{alSym("fx*"), []any{alSym("match"), alSym("u"), []any{alSym("v"), alSym("v")}}, 8},
				[]any{alSym("fx*"), []any{alSym("car"), alSym("xs")}, 8},
				[]any{alSym("fx*"), []any{alSym("or"), alSym("u"), "hi"}, 8},
				[]any{alSym("fx*"), []any{alSym("and"), true, alSym("u")}, 8},
				[]any{alSym("fx*"), []any{alSym("case"), 1, []any{1, alSym("p")}}, 8},
				[]any{alSym("fx*"), []any{alSym("bind"), []any{alSym("a")}, alSym("u"), alSym("a")}, 8},
				[]any{alSym("fx*"), []any{alSym("with-arena"), alSym("u")}, 8},
				[]any{alSym("fx*"), []any{alSym("pidp"), alSym("p")}, 8},
				[]any{alSym("fx*"), []any{alSym("list"), alSym("p")}, 8},
				[]any{alSym("fx*"), []any{alSym("quote"), alSym("foo")}, 8},
			},
		},
		[]any{
			alSym("def"),
			alSym("c2-alias"),
			[]any{
				[]any{alSym("c"), alSym("bool")},
				[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}},
				[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}},
				alSym("&rest"),
				alSym("xs"),
			},
			[]any{
				alSym("list"),
				[]any{alSym("let"), []any{[]any{alSym("y"), alSym("u")}}, []any{alSym("fx*"), alSym("y"), 8}},
				[]any{alSym("let*"), []any{[]any{alSym("y"), alSym("p")}}, []any{alSym("fx*"), alSym("y"), 8}},
				[]any{alSym("let"), []any{[]any{alSym("y"), alSym("xs")}}, []any{alSym("fx*"), alSym("y"), 8}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("y"), []any{alSym("if"), alSym("c"), alSym("u"), 5}}},
					[]any{alSym("fx*"), alSym("y"), 8},
				},
				[]any{alSym("fx*"), alSym("xs"), 8},
				[]any{
					alSym("lambda"),
					[]any{[]any{alSym("n"), alSym("i64")}, alSym("&rest"), alSym("ys")},
					[]any{alSym("fx*"), alSym("ys"), 8},
				},
			},
		},
		[]any{
			alSym("def"),
			alSym("c2-type-alias"),
			[]any{[]any{alSym("m"), alSym("msg-t")}},
			[]any{
				alSym("list"),
				[]any{alSym("fx*"), alSym("m"), 8},
				[]any{
					alSym("let"),
					[]any{[]any{[]any{alSym("k"), alSym("msg-t")}, 5}},
					[]any{alSym("fx+"), alSym("k"), 0},
				},
			},
		},
		[]any{
			alSym("def"),
			alSym("c2-match-setq"),
			[]any{[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}}},
			alSym("!actors"),
			[]any{
				alSym("list"),
				[]any{alSym("match"), alSym("u"), []any{alSym("v"), []any{alSym("fx*"), alSym("v"), 8}}},
				[]any{alSym("match"), alSym("u"), []any{alSym("u"), []any{alSym("fx*"), alSym("u"), 8}}},
				[]any{alSym("recv-match"), []any{alSym("m"), []any{alSym("fx*"), alSym("m"), 8}}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("y"), 5}},
					[]any{alSym("setq"), alSym("y"), alSym("u")},
					[]any{alSym("fx*"), alSym("y"), 8},
				},
			},
		},
		[]any{
			alSym("def"),
			alSym("h1-result-param"),
			[]any{
				[]any{alSym("r"), []any{alSym("result"), alSym("i64"), alSym("str")}},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			alSym("i64"),
			alSym("n"),
		},
		[]any{
			alSym("def"),
			alSym("h1-result-ret"),
			[]any{
				[]any{alSym("r"), []any{alSym("result"), alSym("i64"), alSym("str")}},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("result"), alSym("i64"), alSym("str")},
			[]any{alSym("ok"), 5},
		},
		[]any{
			alSym("def"),
			alSym("h2-bad1"),
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("pid"), []any{alSym("or"), alSym("!vec"), alSym("i64")}},
			[]any{alSym("fx+"), alSym("n"), 0},
		},
		[]any{
			alSym("def"),
			alSym("h2-bad2"),
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("list"), []any{alSym("or"), alSym("!vec"), alSym("i64")}},
			[]any{alSym("fx+"), alSym("n"), 0},
		},
		[]any{
			alSym("def"),
			alSym("h2-bad3"),
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("pid"), []any{alSym("or"), nil, nil}},
			[]any{alSym("fx+"), alSym("n"), 0},
		},
		[]any{
			alSym("def"),
			alSym("h2-bad4"),
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("pid"), []any{alSym("or"), alSym("i64")}},
			[]any{alSym("fx+"), alSym("n"), 0},
		},
		[]any{
			alSym("def"),
			alSym("h2-bad5"),
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{
				alSym("pid"),
				[]any{
					alSym("or"),
					[]any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")},
					alSym("str"),
				},
			},
			[]any{alSym("fx+"), alSym("n"), 0},
		},
		[]any{
			alSym("def"),
			alSym("h2-bad6"),
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("option"), []any{alSym("or"), alSym("!vec"), alSym("i64")}},
			[]any{alSym("fx+"), alSym("n"), 0},
		},
		[]any{
			alSym("def"),
			alSym("h3-bad-let"),
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("let"),
				[]any{[]any{[]any{alSym("x"), []any{alSym("or"), alSym("!vec"), alSym("i64")}}, 1}},
				[]any{alSym("fx+"), alSym("n"), 0},
			},
		},
	}
	advProgOk := xaoStCheckProg("t9a-adv-regressions-prog", advSrc, advExp, laws)
	resImpMap := xaoFindImpureDefuns(alTail(xaoParseProgram("(def h1-pure ((r (Result i64 str))) -> (Result i64 str) r)")))
	advImpOk := (!(alHas(resImpMap, alSym("h1-pure"))))
	r6 := xaoStReport(
		"t9a-adversarial-regressions",
		alAnd(advUnitOk, func() any { return alAnd(advProgOk, func() any { return advImpOk }) }),
		func() any { if (alTruthy(advUnitOk) && alTruthy(advProgOk) && alTruthy(advImpOk)) { return "CRITICAL-1/2, HIGH-1/2/3, MEDIUM-1/2 regressions all verified" }; return alCat("unit=", alStr(advUnitOk), " prog=", alStr(advProgOk), " imp=", alStr(advImpOk)) }(),
	)
	return r6
}

// t9a part 7: round-2 cross-tool adversarial regressions (HIGH-1/2, MEDIUM-1/3/4, LOW-1).
// !caps: (!io !fs !try)
func xaoStT9aRound2(laws any, tmpDir any) any {
	h2Src := alCat("(def (f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n", "(def (f2 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (fx* (let (((h (fn (i64) i64 !e)) g)) n) 8))\n", "(def (f3 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let* (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n")
	h2Exp := []any{
		[]any{
			alSym("def"),
			[]any{alSym("f"), alSym("!e")},
			[]any{
				[]any{alSym("g"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("let"),
				[]any{
					[]any{
						[]any{alSym("h"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
						alSym("g"),
					},
				},
				alSym("n"),
			},
		},
		[]any{
			alSym("def"),
			[]any{alSym("f2"), alSym("!e")},
			[]any{
				[]any{alSym("g"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("fxshl"),
				[]any{
					alSym("let"),
					[]any{
						[]any{
							[]any{alSym("h"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
							alSym("g"),
						},
					},
					alSym("n"),
				},
				3,
			},
		},
		[]any{
			alSym("def"),
			[]any{alSym("f3"), alSym("!e")},
			[]any{
				[]any{alSym("g"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						[]any{alSym("h"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
						alSym("g"),
					},
				},
				alSym("n"),
			},
		},
	}
	h2P := xaoParseProgram(h2Src)
	h2Ok := alAnd(
		alHead(h2P),
		func() any {
			return func() any {
				of1, sv1, _ := xaoOptimizeProgramCertEx(alTail(h2P), laws, 4, 250, nil)
				of2, sv2, cr2 := xaoOptimizeProgramCertEx(alTail(h2P), laws, 4, 250, true)
				lt := xaoEmitLeanProofText(cr2, laws)
				return alAnd(
					alEqual(of1, h2Exp),
					func() any {
						return alAnd(
							alEqual(of2, h2Exp),
							func() any {
								return alAnd(
									(alAt(sv1, 1) == 3),
									func() any {
										return alAnd(
											(alAt(sv2, 1) == 3),
											func() any {
												return alAnd(
													(alAt(sv2, 2) == 3),
													func() any {
														return alAnd(
															xaoStrContainsP(lt, "theorem opt_f_sound"),
															func() any {
																return alAnd(
																	xaoStrContainsP(lt, "theorem opt_f2_sound"),
																	func() any {
																		return xaoStrContainsP(lt, "theorem opt_f3_sound")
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
			}()
		},
	)
	h1Src := alCat("(def h1-a ((u (or i64 str))) (bind (x) (values u) (fx* x 8)))\n", "(def h1-b ((p (pid i64))) (bind (x) (values p) (fx* x 8)))\n", "(def h1-c ((u (or i64 str))) (mv-let (x) (values u) (fx* x 8)))\n", "(def h1-d ((u (or i64 str)) (n i64)) (bind (x y) (values u n) (list (fx* x 8) (fx* y 8))))\n")
	h1Exp := []any{
		[]any{
			alSym("def"),
			alSym("h1-a"),
			[]any{[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}}},
			[]any{
				alSym("bind"),
				[]any{alSym("x")},
				[]any{alSym("values"), alSym("u")},
				[]any{alSym("fx*"), alSym("x"), 8},
			},
		},
		[]any{
			alSym("def"),
			alSym("h1-b"),
			[]any{[]any{alSym("p"), []any{alSym("pid"), alSym("i64")}}},
			[]any{
				alSym("bind"),
				[]any{alSym("x")},
				[]any{alSym("values"), alSym("p")},
				[]any{alSym("fx*"), alSym("x"), 8},
			},
		},
		[]any{
			alSym("def"),
			alSym("h1-c"),
			[]any{[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}}},
			[]any{
				alSym("mv-let"),
				[]any{alSym("x")},
				[]any{alSym("values"), alSym("u")},
				[]any{alSym("fx*"), alSym("x"), 8},
			},
		},
		[]any{
			alSym("def"),
			alSym("h1-d"),
			[]any{
				[]any{alSym("u"), []any{alSym("or"), alSym("i64"), alSym("str")}},
				[]any{alSym("n"), alSym("i64")},
			},
			[]any{
				alSym("bind"),
				[]any{alSym("x"), alSym("y")},
				[]any{alSym("values"), alSym("u"), alSym("n")},
				[]any{alSym("list"), []any{alSym("fx*"), alSym("x"), 8}, []any{alSym("fxshl"), alSym("y"), 3}},
			},
		},
	}
	h1Ok := xaoStCheckProg("t9a-r2-h1-bind-mv-prog", h1Src, h1Exp, laws)
	m1Src := alCat("(def ok-p ((x i64)) -> bool t)\n", "(def m1-f ((p pid) (n i64)) -> (pid (or (ok-p n) (= n 0))) (progn (fx+ n 0) p))\n", "(def m1-g ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p 1))) (progn (fx+ n 0) p))\n", "(def m1-g2 ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p n))) (progn (fx+ n 0) p))\n", "(def m1-h ((p pid)) -> (pid (or t)) p)\n")
	m1Exp := []any{
		[]any{
			alSym("def"),
			alSym("ok-p"),
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			alSym("bool"),
			true,
		},
		[]any{
			alSym("def"),
			alSym("m1-f"),
			[]any{[]any{alSym("p"), alSym("pid")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{
				alSym("pid"),
				[]any{alSym("or"), []any{alSym("ok-p"), alSym("n")}, []any{alSym("="), alSym("n"), 0}},
			},
			[]any{alSym("progn"), alSym("n"), alSym("p")},
		},
		[]any{
			alSym("def"),
			alSym("m1-g"),
			[]any{[]any{alSym("p"), alSym("pid")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{
				alSym("pid"),
				[]any{alSym("or"), []any{alSym("ok-p"), alSym("n")}, []any{alSym("ok-p"), 1}},
			},
			[]any{alSym("progn"), alSym("n"), alSym("p")},
		},
		[]any{
			alSym("def"),
			alSym("m1-g2"),
			[]any{[]any{alSym("p"), alSym("pid")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{
				alSym("pid"),
				[]any{alSym("or"), []any{alSym("ok-p"), alSym("n")}, []any{alSym("ok-p"), alSym("n")}},
			},
			[]any{alSym("progn"), alSym("n"), alSym("p")},
		},
		[]any{
			alSym("def"),
			alSym("m1-h"),
			[]any{[]any{alSym("p"), alSym("pid")}},
			alSym("->"),
			[]any{alSym("pid"), []any{alSym("or"), true}},
			alSym("p"),
		},
	}
	m1Ok := xaoStCheckProg("t9a-r2-m1-or-pred-prog", m1Src, m1Exp, laws)
	m3Ok := alAnd(
		xaoStCheckProg(
			"t9a-r2-m3a-alias-uniq-reject",
			"(type UV (!vec i64))\n(def f ((n i64) (x (or i64 UV)) (p (pid UV))) -> i64 (fx+ n 0))\n",
			[]any{
				[]any{alSym("type"), alSym("uv"), []any{alSym("!vec"), alSym("i64")}},
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{
						[]any{alSym("n"), alSym("i64")},
						[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("uv")}},
						[]any{alSym("p"), []any{alSym("pid"), alSym("uv")}},
					},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("n"), 0},
				},
			},
			laws,
		),
		func() any {
			return alAnd(
				xaoStCheckProg(
					"t9a-r2-m3b-alias-rest-list",
					"(type StrList (list str))\n(def f ((n i64) &rest (xs StrList)) -> i64 !io (fx+ n 0))\n",
					[]any{
						[]any{alSym("type"), alSym("strlist"), []any{alSym("list"), alSym("str")}},
						[]any{
							alSym("def"),
							alSym("f"),
							[]any{[]any{alSym("n"), alSym("i64")}, alSym("&rest"), []any{alSym("xs"), alSym("strlist")}},
							alSym("->"),
							alSym("i64"),
							alSym("!io"),
							alSym("n"),
						},
					},
					laws,
				),
				func() any {
					return alAnd(
						xaoStCheckProg(
							"t9a-r2-m3c-reserved-pid-alias",
							"(type (pid a) (list a))\n(def f ((n i64) (p (pid i64))) -> i64 (fx+ n 0))\n",
							[]any{
								[]any{alSym("type"), []any{alSym("pid"), alSym("a")}, []any{alSym("list"), alSym("a")}},
								[]any{
									alSym("def"),
									alSym("f"),
									[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("p"), []any{alSym("pid"), alSym("i64")}}},
									alSym("->"),
									alSym("i64"),
									[]any{alSym("fx+"), alSym("n"), 0},
								},
							},
							laws,
						),
						func() any {
							return alAnd(
								xaoStCheckProg(
									"t9a-r2-m3d-bad-alias-nil-nil",
									"(type U (or nil nil))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
									[]any{
										[]any{alSym("type"), alSym("u"), []any{alSym("or"), nil, nil}},
										[]any{
											alSym("def"),
											alSym("f"),
											[]any{[]any{alSym("n"), alSym("i64")}},
											alSym("->"),
											alSym("i64"),
											[]any{alSym("fx+"), alSym("n"), 0},
										},
									},
									laws,
								),
								func() any {
									return alAnd(
										xaoStCheckProg(
											"t9a-r2-m3e-bad-alias-arity",
											"(type U (or i64))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
											[]any{
												[]any{alSym("type"), alSym("u"), []any{alSym("or"), alSym("i64")}},
												[]any{
													alSym("def"),
													alSym("f"),
													[]any{[]any{alSym("n"), alSym("i64")}},
													alSym("->"),
													alSym("i64"),
													[]any{alSym("fx+"), alSym("n"), 0},
												},
											},
											laws,
										),
										func() any {
											return xaoStCheckProg(
												"t9a-r2-m3f-cyclic-alias",
												"(type A B)\n(type B A)\n(def f ((n i64) (x A)) -> i64 (fx+ n 0))\n",
												[]any{
													[]any{alSym("type"), alSym("a"), alSym("b")},
													[]any{alSym("type"), alSym("b"), alSym("a")},
													[]any{
														alSym("def"),
														alSym("f"),
														[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("x"), alSym("a")}},
														alSym("->"),
														alSym("i64"),
														[]any{alSym("fx+"), alSym("n"), 0},
													},
												},
												laws,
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
	m4L1Ok := alAnd(
		(xaoTypeExprPWith(
			[]any{alSym("or"), alSym("i64"), []any{alSym("values"), alSym("i64"), alSym("str")}},
			nil,
			true,
		) == nil),
		func() any {
			return alAnd(
				(xaoTypeExprPWith(
					[]any{alSym("pid"), []any{alSym("values"), alSym("i64"), alSym("str")}},
					nil,
					true,
				) == nil),
				func() any {
					return alAnd(
						(xaoTypeExprPWith([]any{alSym("or"), alSym("i64"), alSym("nil")}, nil, true) == nil),
						func() any {
							return alAnd(
								xaoStCheckProg(
									"t9a-r2-m4-nested-values-reject",
									"(def f ((n i64) (x (or i64 (values i64 str))) (p (pid (values i64 str)))) -> i64 (fx+ n 0))\n",
									[]any{
										[]any{
											alSym("def"),
											alSym("f"),
											[]any{
												[]any{alSym("n"), alSym("i64")},
												[]any{
													alSym("x"),
													[]any{alSym("or"), alSym("i64"), []any{alSym("values"), alSym("i64"), alSym("str")}},
												},
												[]any{alSym("p"), []any{alSym("pid"), []any{alSym("values"), alSym("i64"), alSym("str")}}},
											},
											alSym("->"),
											alSym("i64"),
											[]any{alSym("fx+"), alSym("n"), 0},
										},
									},
									laws,
								),
								func() any {
									return xaoStCheckProg(
										"t9a-r2-l1-escaped-nil-reject",
										"(def f ((n i64) (x (or i64 |nil|))) -> i64 (fx+ n 0))\n",
										[]any{
											[]any{
												alSym("def"),
												alSym("f"),
												[]any{
													[]any{alSym("n"), alSym("i64")},
													[]any{alSym("x"), []any{alSym("or"), alSym("i64"), alSym("nil")}},
												},
												alSym("->"),
												alSym("i64"),
												[]any{alSym("fx+"), alSym("n"), 0},
											},
										},
										laws,
									)
								},
							)
						},
					)
				},
			)
		},
	)
	r7 := xaoStReport(
		"t9a-round2-cross-tool-regressions",
		alAnd(
			h2Ok,
			func() any {
				return alAnd(
					h1Ok,
					func() any {
						return alAnd(m1Ok, func() any { return alAnd(m3Ok, func() any { return m4L1Ok }) })
					},
				)
			},
		),
		func() any { if (alTruthy(h2Ok) && alTruthy(h1Ok) && alTruthy(m1Ok) && alTruthy(m3Ok) && alTruthy(m4L1Ok)) { return "HIGH-2, HIGH-1, MEDIUM-1, MEDIUM-3, MEDIUM-4, LOW-1 all verified" }; return alCat("h2=", alStr(h2Ok), " h1=", alStr(h1Ok), " m1=", alStr(m1Ok), " m3=", alStr(m3Ok), " m4l1=", alStr(m4L1Ok)) }(),
	)
	return r7
}

// Check a type-declaration fixture without involving the optimizer or relying on a particular error message.
// local
func xaoStInvalidDeclP(src string) bool {
	return (alHead(xaoCollectAndValidateAliases(alTail(xaoParseProgram(src)), map[any]any{})) == nil)
}

// Self-test Wave-T9B support: !e effect parameters in struct/data/type headers, length-indexed vectors, return-refinement preservation, end-to-end round-trips, and adversarial review regressions (F1..F8).
// !caps: (!io !fs !exec !try)
func xaoStTestT9b(laws any, tmpDir any, certs any) any {
	tpA := alPut(map[any]any{}, "a", true)
	epE := alPut(map[any]any{}, "!e", true)
	emptySym := alSym("")
	r1 := xaoStT9bEparamHeaders(laws, tmpDir, certs, emptySym)
	r2 := xaoStT9bEparamDecls(laws, tmpDir, certs, tpA, epE)
	r3 := xaoStT9bVecLengths(laws, tmpDir, certs, tpA, epE)
	r4 := xaoStT9bRetSplit(laws, tmpDir, certs, epE)
	r5 := xaoStT9bE2e(laws, tmpDir, certs)
	r6 := xaoStT9bAdversarial(laws, tmpDir, certs)
	return alAnd(
		r1,
		func() any {
			return alAnd(
				r2,
				func() any {
					return alAnd(
						r3,
						func() any {
							return alAnd(r4, func() any { return alAnd(r5, func() any { return r6 }) })
						},
					)
				},
			)
		},
	)
}

// t9b part 1: effect parameters !e in struct/defstruct/data/type headers, positives and every forbidden
// binder class.
// !caps: (!io !fs !exec !try)
func xaoStT9bEparamHeaders(laws any, tmpDir any, certs any, emptySym any) any {
	hdrOk := alAnd(
		xaoTypeHdrValidP([]any{alSym("router"), alSym("!e")}),
		func() any {
			return alAnd(
				alEqual(xaoTypeHdrName([]any{alSym("router"), alSym("!e")}), alSym("router")),
				func() any {
					return alAnd(
						alEqual(xaoTypeHdrParams([]any{alSym("router"), alSym("!e")}), []any{alSym("!e")}),
						func() any {
							return alAnd(
								(xaoTypeHdrTparams([]any{alSym("router"), alSym("!e")}) == nil),
								func() any {
									return alAnd(
										alEqual(xaoTypeHdrEparams([]any{alSym("router"), alSym("!e")}), []any{alSym("!e")}),
										func() any {
											return alAnd(
												xaoTypeHdrValidP([]any{alSym("pipe"), alSym("a"), alSym("!e")}),
												func() any {
													return alAnd(
														alEqual(xaoTypeHdrParams([]any{alSym("pipe"), alSym("a"), alSym("!e")}), []any{alSym("a"), alSym("!e")}),
														func() any {
															return alAnd(
																alEqual(xaoTypeHdrTparams([]any{alSym("pipe"), alSym("a"), alSym("!e")}), []any{alSym("a")}),
																func() any {
																	return alAnd(
																		alEqual(xaoTypeHdrEparams([]any{alSym("pipe"), alSym("a"), alSym("!e")}), []any{alSym("!e")}),
																		func() any {
																			return alAnd(
																				xaoTypeHdrValidP([]any{alSym("handler"), alSym("!e1"), alSym("!e2")}),
																				func() any {
																					return alAnd(
																						alEqual(xaoTypeHdrEparams([]any{alSym("handler"), alSym("!e1"), alSym("!e2")}), []any{alSym("!e1"), alSym("!e2")}),
																						func() any {
																							return alAnd(
																								xaoProperListAllP(
																									[]any{
																										alSym("!io"),
																										alSym("!dyn"),
																										alSym("!fs"),
																										alSym("!fs-ro"),
																										alSym("!fs-rw"),
																										alSym("!net"),
																										alSym("!exec"),
																										alSym("!actors"),
																										alSym("!jit"),
																										alSym("!try"),
																										alSym("!pure"),
																										alSym("!vec"),
																										alSym("!map"),
																										alSym("!i64-vec"),
																										alSym("!f64-vec"),
																										alSym("!f32-vec"),
																										alSym("!i32-vec"),
																										alSym("!u8-vec"),
																										alSym("!"),
																									},
																									func(binder any) any {
																										return (xaoTypeHdrValidP([]any{alSym("router"), binder}) == nil)
																									},
																								),
																								func() any {
																									return ((xaoTypeHdrValidP([]any{alSym("pipe"), true, alSym("!e")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("pipe"), alSym("i64"), alSym("!e")}) == nil) &&
																										(xaoFnHdrValidP([]any{alSym("f"), true}) == nil) &&
																										(xaoFnHdrValidP([]any{alSym("f"), alSym("i64")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("router"), alSym("!e"), alSym("!e")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("router"), alSym("!e"), alSym("!e")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("pipe"), alSym("a"), alSym("a")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("pipe"), alSym("a"), alSym("a")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("router"), alSym("!e/x")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("router"), alSym("!mod/e")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("router"), alSym("!/")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("pipe"), alSym("a/b"), alSym("!e")}) == nil) &&
																										(xaoEparamSymP(alSym("!e/x")) == nil) &&
																										(xaoFnHdrValidP([]any{alSym("f"), alSym("!e/x")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("router")}) == nil) &&
																										(xaoTypeHdrValidP([]any{alSym("router"), emptySym}) == nil))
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
	r1 := xaoStReport(
		"t9b-eparam-type-headers",
		hdrOk,
		"struct/data/type !e header binders accepted; caps, unique sigils, reserved binders, duplicates, and '/' rejected",
	)
	return r1
}

// t9b part 2: declaration body validation, undeclared !e rejection and arity/use-site validation.
// !caps: (!io !fs !exec !try)
func xaoStT9bEparamDecls(laws any, tmpDir any, certs any, tpA any, epE any) any {
	declP := xaoParseProgram(alCat("(struct (Router !e) (handler (fn (i64) i64 !e)))\n", "(defstruct (Router2 !e) (handler (fn (i64) i64 !e)))\n", "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n", "(type (Handler !e) (fn (i64) i64 !e))\n", "(type (PipeAlias a !e) (Pipe a !e))\n"))
	declAr := func() any { if alTruthy(alHead(declP)) { return xaoCollectAndValidateAliases(alTail(declP), map[any]any{}) }; return alCons(nil, nil) }()
	declAl := alTail(declAr)
	tctxE := xaoMakeTctx(epE, declAl)
	tctx0 := xaoMakeTctx(nil, declAl)
	declsOk := alAnd(
		alHead(declP),
		func() any {
			return alAnd(
				alHead(declAr),
				func() any {
					return alAnd(
						xaoTypeExprPWithEff([]any{alSym("router"), alSym("!e")}, nil, tctxE, true),
						func() any {
							return alAnd(
								xaoTypeExprPWithEff([]any{alSym("router"), alSym("!io")}, nil, tctx0, true),
								func() any {
									return alAnd(
										xaoTypeExprPWithEff([]any{alSym("router"), alSym("!pure")}, nil, tctx0, true),
										func() any {
											return alAnd(
												xaoTypeExprPWithEff([]any{alSym("router"), nil}, nil, tctx0, true),
												func() any {
													return alAnd(
														xaoTypeExprPWithEff(
															[]any{alSym("router"), []any{alSym("!io"), alSym("!fs-ro")}},
															nil,
															tctx0,
															true,
														),
														func() any {
															return alAnd(
																xaoTypeExprPWithEff([]any{alSym("router"), []any{alSym("!io"), alSym("!e")}}, nil, tctxE, true),
																func() any {
																	return alAnd(
																		xaoTypeExprPWithEff([]any{alSym("router2"), alSym("!io")}, nil, tctx0, true),
																		func() any {
																			return alAnd(
																				xaoTypeExprPWithEff([]any{alSym("pipe"), alSym("i64"), alSym("!e")}, nil, tctxE, true),
																				func() any {
																					return alAnd(
																						xaoTypeExprPWithEff([]any{alSym("pipe"), alSym("a"), alSym("!e")}, tpA, tctxE, true),
																						func() any {
																							return alAnd(
																								xaoTypeExprPWithEff(
																									[]any{alSym("pipe"), []any{alSym("i64-vec"), 4}, alSym("!io")},
																									nil,
																									tctx0,
																									true,
																								),
																								func() any {
																									return alAnd(
																										xaoTypeExprPWithEff([]any{alSym("handler"), alSym("!e")}, nil, tctxE, true),
																										func() any {
																											return alAnd(
																												xaoTypeExprPWithEff([]any{alSym("handler"), alSym("!io")}, nil, tctx0, true),
																												func() any {
																													return alAnd(
																														xaoTypeExprPWithEff([]any{alSym("handler"), []any{alSym("!io"), alSym("!e")}}, nil, tctxE, true),
																														func() any {
																															return alAnd(
																																xaoTypeExprPWithEff([]any{alSym("pipealias"), alSym("i64"), alSym("!e")}, nil, tctxE, true),
																																func() any {
																																	return alAnd(
																																		xaoTypeExprPWithEff([]any{alSym("extrouter"), alSym("!e")}, nil, epE, true),
																																		func() any {
																																			return alAnd(
																																				xaoTypeExprPWithEff([]any{alSym("extrouter"), alSym("!io")}, nil, nil, true),
																																				func() any {
																																					return alAnd(
																																						xaoTypeExprPWithEff([]any{alSym("extpipe"), alSym("i64"), alSym("!e")}, nil, epE, true),
																																						func() any {
																																							return alAnd(
																																								xaoTypeExprPWithEff([]any{alSym("extrouter"), []any{alSym("!io"), alSym("!e")}}, nil, epE, true),
																																								func() any {
																																									return alAnd(
																																										(xaoTypeExprPWithEff([]any{alSym("extrouter"), alSym("!e")}, nil, nil, true) == nil),
																																										func() any {
																																											return alAnd(
																																												(xaoTypeExprPWithEff([]any{alSym("extrouter"), alSym("!vec")}, nil, epE, true) == nil),
																																												func() any {
																																													return alAnd(
																																														(xaoTypeExprPWithEff(
																																															[]any{alSym("extrouter"), []any{alSym("!vec"), alSym("i64")}},
																																															nil,
																																															epE,
																																															true,
																																														) == nil),
																																														func() any {
																																															return alAnd(
																																																(xaoTypeExprPWithEff(alSym("router"), nil, tctxE, true) == nil),
																																																func() any {
																																																	return alAnd(
																																																		(xaoTypeExprPWithEff([]any{alSym("router")}, nil, tctxE, true) == nil),
																																																		func() any {
																																																			return alAnd(
																																																				(xaoTypeExprPWithEff([]any{alSym("router"), alSym("!io"), alSym("!fs")}, nil, tctxE, true) == nil),
																																																				func() any {
																																																					return alAnd(
																																																						(xaoTypeExprPWithEff([]any{alSym("router"), alSym("i64")}, nil, tctxE, true) == nil),
																																																						func() any {
																																																							return alAnd(
																																																								(xaoTypeExprPWithEff([]any{alSym("router"), alSym("!vec")}, nil, tctxE, true) == nil),
																																																								func() any {
																																																									return alAnd(
																																																										(xaoTypeExprPWithEff([]any{alSym("router"), alSym("!e")}, nil, tctx0, true) == nil),
																																																										func() any {
																																																											return alAnd(
																																																												(xaoTypeExprPWithEff([]any{alSym("pipe"), alSym("i64")}, nil, tctxE, true) == nil),
																																																												func() any {
																																																													return alAnd(
																																																														(xaoTypeExprPWithEff([]any{alSym("pipe"), alSym("!io"), alSym("i64")}, nil, tctxE, true) == nil),
																																																														func() any {
																																																															return alAnd(
																																																																(xaoTypeExprPWithEff(
																																																																	[]any{alSym("pipe"), []any{alSym("!vec"), alSym("i64")}, alSym("!io")},
																																																																	nil,
																																																																	tctx0,
																																																																	true,
																																																																) == nil),
																																																																func() any {
																																																																	return alAnd(
																																																																		(xaoTypeExprPWithEff(alSym("handler"), nil, tctxE, true) == nil),
																																																																		func() any {
																																																																			return alAnd(
																																																																				(xaoTypeExprPWithEff([]any{alSym("handler")}, nil, tctxE, true) == nil),
																																																																				func() any {
																																																																					return alAnd(
																																																																						(xaoTypeExprPWithEff([]any{alSym("handler"), alSym("i64")}, nil, tctxE, true) == nil),
																																																																						func() any {
																																																																							return alAnd(
																																																																								(xaoTypeExprPWithEff([]any{alSym("handler"), alSym("!e")}, nil, tctx0, true) == nil),
																																																																								func() any {
																																																																									return xaoProperListAllP(
																																																																										[]any{
																																																																											"(struct (Router !e) (handler (fn (i64) i64 !other)))",
																																																																											"(struct Router (handler (fn (i64) i64 !e)))",
																																																																											"(defstruct (Router !e) (handler (fn (i64) i64 !bad)))",
																																																																											"(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !other))))",
																																																																											"(data (Pipe a) (PNone) (PStep (f (fn (a) a !e))))",
																																																																											"(type (Handler !e) (fn (i64) i64 !other))",
																																																																											"(type Handler (fn (i64) i64 !e))",
																																																																											"(struct (Bad !e) (x !e))",
																																																																											"(type (Bad !e) !e)",
																																																																										},
																																																																										func(src any) any {
																																																																											return xaoStInvalidDeclP(src)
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
								},
							)
						},
					)
				},
			)
		},
	)
	r2 := xaoStReport(
		"t9b-eparam-decls-and-uses",
		declsOk,
		"struct/defstruct/data/type !e bodies, arity, and use-site validation verified",
	)
	return r2
}

// t9b part 3: length-indexed vectors, bounds 0..1048576 and negatives.
// !caps: (!io !fs !exec !try)
func xaoStT9bVecLengths(laws any, tmpDir any, certs any, tpA any, epE any) any {
	vlenOk := alAnd(
		xaoProperListAllP(
			[]any{
				"i64-vec",
				"!i64-vec",
				"f64-vec",
				"!f64-vec",
				"f32-vec",
				"!f32-vec",
				"i32-vec",
				"!i32-vec",
				"u8-vec",
				"!u8-vec",
			},
			func(name any) any {
				return xaoBuiltinTypeCtorP(name)
			},
		),
		func() any {
			return alAnd(
				xaoTypeExprPWith([]any{alSym("vec"), alSym("i64"), 0}, nil, nil),
				func() any {
					return alAnd(
						xaoTypeExprPWith([]any{alSym("vec"), alSym("i64"), 4}, nil, nil),
						func() any {
							return alAnd(
								xaoTypeExprPWith([]any{alSym("vec"), alSym("i64"), 1048576}, nil, nil),
								func() any {
									return alAnd(
										xaoTypeExprPWith([]any{alSym("vec"), alSym("a"), 4}, tpA, nil),
										func() any {
											return alAnd(
												xaoProperListAllP(
													[]any{
														[]any{alSym("vec"), []any{alSym("i64-vec"), 4}, 8},
														[]any{alSym("!vec"), alSym("i64"), 0},
														[]any{alSym("!vec"), alSym("i64"), 4},
														[]any{alSym("!vec"), alSym("i64"), 1048576},
														[]any{alSym("i64-vec"), 0},
														[]any{alSym("i64-vec"), 4},
														[]any{alSym("i64-vec"), 1048576},
														[]any{alSym("!i64-vec"), 4},
														[]any{alSym("f64-vec"), 8},
														[]any{alSym("!f64-vec"), 8},
														[]any{alSym("f32-vec"), 3},
														[]any{alSym("!f32-vec"), 3},
														[]any{alSym("i32-vec"), 2},
														[]any{alSym("!i32-vec"), 2},
														[]any{alSym("u8-vec"), 16},
														[]any{alSym("!u8-vec"), 16},
														[]any{alSym("list"), []any{alSym("i64-vec"), 4}},
														[]any{alSym("or"), []any{alSym("i64-vec"), 4}, alSym("str")},
														[]any{alSym("pid"), []any{alSym("u8-vec"), 16}},
													},
													func(ty any) any {
														return xaoTypeExprPWith(ty, nil, nil)
													},
												),
												func() any {
													return alAnd(
														xaoTypeExprPWithEff(
															[]any{alSym("fn"), []any{[]any{alSym("f32-vec"), 4}}, []any{alSym("f64-vec"), 4}, alSym("!e")},
															nil,
															epE,
															nil,
														),
														func() any {
															return alAnd(
																xaoProperListAllP(
																	[]any{
																		[]any{alSym("i64-vec"), -1},
																		[]any{alSym("!i64-vec"), -1},
																		[]any{alSym("vec"), alSym("i64"), -1},
																		[]any{alSym("!vec"), alSym("i64"), -1},
																		[]any{alSym("f64-vec"), -5},
																		[]any{alSym("i64-vec"), 1048577},
																		[]any{alSym("!vec"), alSym("i64"), 1048577},
																		[]any{alSym("u8-vec"), 1048577},
																		[]any{alSym("i64-vec"), alBigInt("999999999999999999999999999")},
																	},
																	func(ty any) any {
																		return (xaoTypeExprPWith(ty, nil, true) == nil)
																	},
																),
																func() any {
																	return alAnd(
																		(xaoTypeExprPWith([]any{alSym("i64-vec"), f64("4.0")}, nil, true) == nil),
																		func() any {
																			return alAnd(
																				xaoProperListAllP(
																					[]any{
																						[]any{alSym("i64-vec"), []any{alSym("%f64"), "4.0"}},
																						[]any{alSym("i64-vec"), "4"},
																						[]any{alSym("i64-vec"), alSym("n")},
																						[]any{alSym("vec"), alSym("i64"), alSym("str")},
																						[]any{alSym("i64-vec")},
																						[]any{alSym("!i64-vec")},
																						[]any{alSym("i64-vec"), 4, 5},
																						[]any{alSym("vec"), alSym("i64"), 4, 5},
																						[]any{alSym("!vec"), alSym("i64"), 4, 5},
																						[]any{alSym("list"), []any{alSym("!i64-vec"), 4}},
																						[]any{alSym("vec"), []any{alSym("!i64-vec"), 4}, 2},
																						[]any{alSym("vec"), []any{alSym("!vec"), alSym("i64"), 4}, 2},
																						[]any{alSym("or"), []any{alSym("!i64-vec"), 4}, alSym("str")},
																						[]any{alSym("pid"), []any{alSym("!u8-vec"), 16}},
																					},
																					func(ty any) any {
																						return (xaoTypeExprPWith(ty, nil, true) == nil)
																					},
																				),
																				func() any {
																					return alAnd(
																						(xaoValidLambdaFormP([]any{alSym("lambda"), []any{[]any{alSym("v"), []any{alSym("!i64-vec"), 4}}}, alSym("v")}) == nil),
																						func() any {
																							return alAnd(
																								(xaoValidLambdaFormP([]any{alSym("lambda"), []any{alSym("v")}, alSym("->"), []any{alSym("!i64-vec"), 4}, alSym("v")}) == nil),
																								func() any {
																									return alAnd(
																										xaoValidLambdaFormP(
																											[]any{
																												alSym("lambda"),
																												[]any{[]any{alSym("v"), []any{alSym("i64-vec"), 4}}},
																												alSym("->"),
																												[]any{alSym("i64-vec"), 4},
																												alSym("v"),
																											},
																										),
																										func() any {
																											return alAnd(
																												(xaoPureExprP(
																													[]any{
																														alSym("bind"),
																														[]any{[]any{alSym("v"), []any{alSym("!vec"), alSym("i64"), 4}}},
																														alSym("q"),
																														alSym("v"),
																													},
																												) == nil),
																												func() any {
																													return xaoPureExprP(
																														[]any{
																															alSym("bind"),
																															[]any{[]any{alSym("v"), []any{alSym("i64-vec"), 4}}},
																															alSym("q"),
																															alSym("v"),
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
	r3 := xaoStReport(
		"t9b-length-indexed-vecs",
		vlenOk,
		"length-indexed vec/!vec/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec validation and bounds enforced",
	)
	return r3
}

// t9b part 4: return-refinement splitting and xao-user-struct-ret-p never strip a length or !e.
// !caps: (!io !fs !exec !try)
func xaoStT9bRetSplit(laws any, tmpDir any, certs any, epE any) any {
	splitOk := alAnd(
		xaoProperListAllP(
			[]any{
				[]any{alSym("i64-vec"), 4},
				[]any{alSym("i64-vec"), []any{alSym("%f64"), "4.0"}},
				[]any{alSym("!i64-vec"), 4},
				[]any{alSym("f64-vec"), 8},
				[]any{alSym("!f64-vec"), 8},
				[]any{alSym("f32-vec"), 3},
				[]any{alSym("i32-vec"), 2},
				[]any{alSym("u8-vec"), 16},
				[]any{alSym("!u8-vec"), 16},
				[]any{alSym("vec"), alSym("i64"), 4},
				[]any{alSym("!vec"), alSym("i64"), 4},
			},
			func(ty any) any {
				return xaoStUnsplitTypeP(ty)
			},
		),
		func() any {
			return alAnd(
				alEqual(xaoSplitRetRefinementWith(
					[]any{
						[]any{alSym("i64-vec"), 4},
						[]any{alSym(">"), []any{alSym("i64-vec-len"), alSym("result")}, 0},
					},
					nil,
				), alCons([]any{alSym("i64-vec"), 4}, []any{alSym(">"), []any{alSym("i64-vec-len"), alSym("result")}, 0})),
				func() any {
					return alAnd(
						alEqual(xaoSplitRetRefinementWith(
							[]any{
								[]any{alSym("!i64-vec"), 4},
								[]any{alSym(">"), []any{alSym("i64-vec-len"), alSym("result")}, 0},
							},
							nil,
						), alCons([]any{alSym("!i64-vec"), 4}, []any{alSym(">"), []any{alSym("i64-vec-len"), alSym("result")}, 0})),
						func() any {
							return alAnd(
								alEqual(xaoSplitRetRefinementWith(
									[]any{
										[]any{alSym("vec"), alSym("i64"), 4},
										[]any{alSym(">"), []any{alSym("vec-len"), alSym("result")}, 0},
									},
									nil,
								), alCons([]any{alSym("vec"), alSym("i64"), 4}, []any{alSym(">"), []any{alSym("vec-len"), alSym("result")}, 0})),
								func() any {
									return alAnd(
										alEqual(xaoSplitRetRefinementWith(
											[]any{alSym("i64-vec"), []any{alSym(">"), []any{alSym("i64-vec-len"), alSym("result")}, 0}},
											nil,
										), alCons(alSym("i64-vec"), []any{alSym(">"), []any{alSym("i64-vec-len"), alSym("result")}, 0})),
										func() any {
											return alAnd(
												alEqual(xaoSplitRetRefinementWithEff([]any{alSym("router"), alSym("!e")}, nil, epE), alCons([]any{alSym("router"), alSym("!e")}, nil)),
												func() any {
													return alAnd(
														alEqual(xaoSplitRetRefinementWithEff([]any{alSym("router"), alSym("!io")}, nil, nil), alCons([]any{alSym("router"), alSym("!io")}, nil)),
														func() any {
															return alAnd(
																alEqual(xaoSplitRetRefinementWithEff([]any{alSym("router"), []any{alSym("!io"), alSym("!e")}}, nil, epE), alCons([]any{alSym("router"), []any{alSym("!io"), alSym("!e")}}, nil)),
																func() any {
																	return alAnd(
																		alEqual(xaoSplitRetRefinementWithEff(
																			[]any{
																				[]any{alSym("router"), alSym("!e")},
																				[]any{alSym("not"), []any{alSym("null"), alSym("result")}},
																			},
																			nil,
																			epE,
																		), alCons([]any{alSym("router"), alSym("!e")}, []any{alSym("not"), []any{alSym("null"), alSym("result")}})),
																		func() any {
																			return alAnd(
																				alEqual(xaoSplitRetRefinementWithEff([]any{alSym("pipe"), alSym("i64"), alSym("!e")}, nil, epE), alCons([]any{alSym("pipe"), alSym("i64"), alSym("!e")}, nil)),
																				func() any {
																					return alAnd(
																						alEqual(xaoSplitRetRefinementWith([]any{alSym("option"), []any{alSym("i64-vec"), 4}}, nil), alCons([]any{alSym("option"), []any{alSym("i64-vec"), 4}}, nil)),
																						func() any {
																							return alAnd(
																								alEqual(xaoSplitRetRefinementWithEff(
																									[]any{alSym("option"), []any{alSym("router"), alSym("!e")}},
																									nil,
																									epE,
																								), alCons([]any{alSym("option"), []any{alSym("router"), alSym("!e")}}, nil)),
																								func() any {
																									return alAnd(
																										alEqual(xaoSplitRetRefinementWith(
																											[]any{alSym("pid"), []any{alSym("or"), []any{alSym("i64-vec"), 4}, alSym("str")}},
																											nil,
																										), alCons([]any{alSym("pid"), []any{alSym("or"), []any{alSym("i64-vec"), 4}, alSym("str")}}, nil)),
																										func() any {
																											return alAnd(
																												alEqual(xaoSplitRetRefinementWith(
																													[]any{alSym("list"), []any{alSym("or"), []any{alSym("vec"), alSym("i64"), 4}, alSym("str")}},
																													nil,
																												), alCons([]any{alSym("list"), []any{alSym("or"), []any{alSym("vec"), alSym("i64"), 4}, alSym("str")}}, nil)),
																												func() any {
																													return alAnd(
																														(xaoUserStructRetP([]any{alSym("i64-vec"), 4}) == nil),
																														func() any {
																															return alAnd(
																																(xaoUserStructRetP([]any{alSym("!i64-vec"), 4}) == nil),
																																func() any {
																																	return alAnd(
																																		(xaoUserStructRetP([]any{alSym("f64-vec"), 8}) == nil),
																																		func() any {
																																			return alAnd(
																																				(xaoUserStructRetP([]any{alSym("!u8-vec"), 16}) == nil),
																																				func() any {
																																					return alAnd(
																																						(xaoUserStructRetP([]any{alSym("vec"), alSym("i64"), 4}) == nil),
																																						func() any {
																																							return alAnd(
																																								(xaoUserStructRetP([]any{alSym("!vec"), alSym("i64"), 4}) == nil),
																																								func() any {
																																									return alAnd(
																																										(xaoUserStructRetP(
																																											[]any{
																																												[]any{alSym("i64-vec"), 4},
																																												[]any{alSym(">"), []any{alSym("i64-vec-len"), alSym("result")}, 0},
																																											},
																																										) == nil),
																																										func() any {
																																											return alAnd(
																																												xaoUserStructRetPWithEff([]any{alSym("router"), alSym("!e")}, nil, epE),
																																												func() any {
																																													return alAnd(
																																														xaoUserStructRetPWithEff([]any{alSym("pipe"), alSym("i64"), alSym("!e")}, nil, epE),
																																														func() any {
																																															return alAnd(
																																																xaoUserStructRetPWithEff(
																																																	[]any{
																																																		[]any{alSym("router"), alSym("!e")},
																																																		[]any{alSym("not"), []any{alSym("null"), alSym("result")}},
																																																	},
																																																	nil,
																																																	epE,
																																																),
																																																func() any {
																																																	return ((!(alHead(xaoParseProgram("(def f ((v (i64-vec 4))) -> (i64-vec 4) (->> v))")) == nil)) &&
																																																		(!(alHead(xaoParseProgram("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (->> v))")) == nil)) &&
																																																		(alHead(xaoParseProgram("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (->>)) v)")) == nil) &&
																																																		(alHead(xaoParseProgram("(def (f !e) ((r (Router !e))) -> ((Router !e) (->>)) !e r)")) == nil))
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
	r4 := xaoStReport(
		"t9b-ret-split-no-strip",
		splitOk,
		"-> (i64-vec 4) and -> (Router !e) preserved unsplit; true refinements and xao-user-struct-ret-p exact",
	)
	return r4
}

// t9b part 5: parse, optimize, format and reparse round-trip plus fail-closed negatives.
// !caps: (!io !fs !exec !try)
func xaoStT9bE2e(laws any, tmpDir any, certs any) any {
	rtSrc := alCat("(struct (Router !e) (handler (fn (i64) i64 !e)))\n", "(defstruct (FixedBuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n", "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n", "(type (Handler !e) (fn (i64) i64 !e))\n", "(type Vec4 (i64-vec 4))\n", "(def (use-router !e) ((r (Router !e)) (h (Handler !e)) (n i64)) -> (Router !e) !e (progn (funcall h (fx+ 1 2)) r))\n", "(def use-router-io ((r (Router !io)) (p (Pipe i64 !io)) (n i64)) -> i64 !io (fx+ n 0))\n", "(def (use-pipe a !e) ((p (Pipe a !e)) (n i64)) -> (Pipe a !e) !e (let (((q (Pipe a !e)) p)) (progn (fx+ 2 3) q)))\n", "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn (fx+ n 0) v))\n", "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 (fx+ n 0)))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n")
	rtExp := alCat("(struct (router !e) (handler (fn (i64) i64 !e)))\n\n", "(defstruct (fixedbuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n\n", "(data (pipe a !e) (pnone) (pstep (f (fn (a) a !e))))\n\n", "(type (handler !e) (fn (i64) i64 !e))\n\n", "(type vec4 (i64-vec 4))\n\n", "(def (use-router !e) ((r (router !e)) (h (handler !e)) (n i64)) -> (router !e) !e (progn (funcall h 3) r))\n\n", "(def use-router-io ((r (router !io)) (p (pipe i64 !io)) (n i64)) -> i64 !io n)\n\n", "(def (use-pipe a !e) ((p (pipe a !e)) (n i64)) -> (pipe a !e) !e (let (((q (pipe a !e)) p)) (progn 5 q)))\n\n", "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn n v))\n\n", "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 n))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n")
	rtP1 := xaoParseProgram(rtSrc)
	rtE2eOk := alAnd(
		alHead(rtP1),
		func() any {
			return func() any {
				of, _, rcnt, vcnt, _, _ := xaoOptimizeProgram(alTail(rtP1), laws, 4, 250)
				txt := xaoFormatOut(of)
				rtP2 := xaoParseProgram(txt)
				return alAnd(
					(rcnt == vcnt),
					func() any {
						return alAnd(
							(rcnt == 5),
							func() any {
								return alAnd(
									alEqual(txt, rtExp),
									func() any {
										return alAnd(alHead(rtP2), func() any { return alEqual(alTail(rtP2), of) })
									},
								)
							},
						)
					},
				)
			}()
		},
	)
	negOk := alAnd(
		xaoStCheckProg(
			"t9b-neg-bad-struct-hdr-cap",
			"(struct (Router !io) (h (fn (i64) i64 !io)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
			[]any{
				[]any{
					alSym("struct"),
					[]any{alSym("router"), alSym("!io")},
					[]any{alSym("h"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!io")}},
				},
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("n"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("n"), 0},
				},
			},
			laws,
		),
		func() any {
			return alAnd(
				xaoStCheckProg(
					"t9b-neg-bad-struct-undeclared-eff",
					"(struct (Router !e) (h (fn (i64) i64 !other)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
					[]any{
						[]any{
							alSym("struct"),
							[]any{alSym("router"), alSym("!e")},
							[]any{alSym("h"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!other")}},
						},
						[]any{
							alSym("def"),
							alSym("f"),
							[]any{[]any{alSym("n"), alSym("i64")}},
							alSym("->"),
							alSym("i64"),
							[]any{alSym("fx+"), alSym("n"), 0},
						},
					},
					laws,
				),
				func() any {
					return alAnd(
						xaoStCheckProg(
							"t9b-neg-bad-data-undeclared-eff",
							"(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !bad))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
							[]any{
								[]any{
									alSym("data"),
									[]any{alSym("pipe"), alSym("a"), alSym("!e")},
									[]any{alSym("pnone")},
									[]any{
										alSym("pstep"),
										[]any{alSym("f"), []any{alSym("fn"), []any{alSym("a")}, alSym("a"), alSym("!bad")}},
									},
								},
								[]any{
									alSym("def"),
									alSym("f"),
									[]any{[]any{alSym("n"), alSym("i64")}},
									alSym("->"),
									alSym("i64"),
									[]any{alSym("fx+"), alSym("n"), 0},
								},
							},
							laws,
						),
						func() any {
							return alAnd(
								xaoStCheckProg(
									"t9b-neg-bad-type-undeclared-eff",
									"(type (Handler !e) (fn (i64) i64 !bad))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
									[]any{
										[]any{
											alSym("type"),
											[]any{alSym("handler"), alSym("!e")},
											[]any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!bad")},
										},
										[]any{
											alSym("def"),
											alSym("f"),
											[]any{[]any{alSym("n"), alSym("i64")}},
											alSym("->"),
											alSym("i64"),
											[]any{alSym("fx+"), alSym("n"), 0},
										},
									},
									laws,
								),
								func() any {
									return alAnd(
										xaoStCheckProg(
											"t9b-neg-use-arity-mismatch",
											"(struct (Router !e) (h (fn (i64) i64 !e)))\n(def f ((r (Router !io !fs)) (n i64)) -> i64 (fx+ n 0))\n",
											[]any{
												[]any{
													alSym("struct"),
													[]any{alSym("router"), alSym("!e")},
													[]any{alSym("h"), []any{alSym("fn"), []any{alSym("i64")}, alSym("i64"), alSym("!e")}},
												},
												[]any{
													alSym("def"),
													alSym("f"),
													[]any{
														[]any{alSym("r"), []any{alSym("router"), alSym("!io"), alSym("!fs")}},
														[]any{alSym("n"), alSym("i64")},
													},
													alSym("->"),
													alSym("i64"),
													[]any{alSym("fx+"), alSym("n"), 0},
												},
											},
											laws,
										),
										func() any {
											return alAnd(
												xaoStCheckProg(
													"t9b-neg-bad-vec-len-neg",
													"(def f ((v (i64-vec -1)) (n i64)) -> i64 (fx+ n 0))\n",
													[]any{
														[]any{
															alSym("def"),
															alSym("f"),
															[]any{[]any{alSym("v"), []any{alSym("i64-vec"), -1}}, []any{alSym("n"), alSym("i64")}},
															alSym("->"),
															alSym("i64"),
															[]any{alSym("fx+"), alSym("n"), 0},
														},
													},
													laws,
												),
												func() any {
													return alAnd(
														xaoStCheckProg(
															"t9b-neg-bad-vec-len-over",
															"(def f ((n i64)) -> (u8-vec 1048577) (fx+ n 0))\n",
															[]any{
																[]any{
																	alSym("def"),
																	alSym("f"),
																	[]any{[]any{alSym("n"), alSym("i64")}},
																	alSym("->"),
																	[]any{alSym("u8-vec"), 1048577},
																	[]any{alSym("fx+"), alSym("n"), 0},
																},
															},
															laws,
														),
														func() any {
															return alAnd(
																xaoStCheckProg(
																	"t9b-neg-nested-uniq-vec-len",
																	"(def f ((xs (list (!i64-vec 4))) (n i64)) -> i64 (fx+ n 0))\n",
																	[]any{
																		[]any{
																			alSym("def"),
																			alSym("f"),
																			[]any{
																				[]any{alSym("xs"), []any{alSym("list"), []any{alSym("!i64-vec"), 4}}},
																				[]any{alSym("n"), alSym("i64")},
																			},
																			alSym("->"),
																			alSym("i64"),
																			[]any{alSym("fx+"), alSym("n"), 0},
																		},
																	},
																	laws,
																),
																func() any {
																	return alAnd(
																		xaoStCheckProg(
																			"t9b-neg-ret-union-bad-vec-len",
																			"(def f ((n i64)) -> (pid (or (i64-vec -1) str)) (fx+ n 0))\n",
																			[]any{
																				[]any{
																					alSym("def"),
																					alSym("f"),
																					[]any{[]any{alSym("n"), alSym("i64")}},
																					alSym("->"),
																					[]any{alSym("pid"), []any{alSym("or"), []any{alSym("i64-vec"), -1}, alSym("str")}},
																					[]any{alSym("fx+"), alSym("n"), 0},
																				},
																			},
																			laws,
																		),
																		func() any {
																			return xaoStCheckProg(
																				"t9b-neg-ret-refined-bad-vec-len",
																				"(def f ((n i64)) -> ((i64-vec -1) (> (i64-vec-len result) 0)) (fx+ n 0))\n",
																				[]any{
																					[]any{
																						alSym("def"),
																						alSym("f"),
																						[]any{[]any{alSym("n"), alSym("i64")}},
																						alSym("->"),
																						[]any{
																							[]any{alSym("i64-vec"), -1},
																							[]any{alSym(">"), []any{alSym("i64-vec-len"), alSym("result")}, 0},
																						},
																						[]any{alSym("fx+"), alSym("n"), 0},
																					},
																				},
																				laws,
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
	r5 := xaoStReport(
		"t9b-e2e-roundtrip-and-negatives",
		alAnd(rtE2eOk, func() any { return negOk }),
		func() any { if (alTruthy(rtE2eOk) && alTruthy(negOk)) { return "end-to-end xao-parse-program round-trip preserved all T9B types and fail-closed negatives held" }; return alCat("e2e=", alStr(rtE2eOk), " neg=", alStr(negOk)) }(),
	)
	return r5
}

// t9b part 6: adversarial review regressions F1..F8 (F2 defers its Lean kernel check to certs).
// !caps: (!io !fs !exec !try)
func xaoStT9bAdversarial(laws any, tmpDir any, certs any) any {
	f1Ok := alAnd(
		xaoStCheckProg(
			"t9b-f1-reserved-def-t",
			"(def (f T) ((x T) (n i64)) -> i64 (fx+ n 0))\n",
			[]any{
				[]any{
					alSym("def"),
					[]any{alSym("f"), true},
					[]any{[]any{alSym("x"), true}, []any{alSym("n"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("n"), 0},
				},
			},
			laws,
		),
		func() any {
			return xaoStCheckProg(
				"t9b-f1-reserved-data-t",
				"(data (Pipe T !e) (PNone) (PStep (f (fn (T) T !e))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
				[]any{
					[]any{
						alSym("data"),
						[]any{alSym("pipe"), true, alSym("!e")},
						[]any{alSym("pnone")},
						[]any{alSym("pstep"), []any{alSym("f"), []any{alSym("fn"), []any{true}, true, alSym("!e")}}},
					},
					[]any{
						alSym("def"),
						alSym("f"),
						[]any{[]any{alSym("n"), alSym("i64")}},
						alSym("->"),
						alSym("i64"),
						[]any{alSym("fx+"), alSym("n"), 0},
					},
				},
				laws,
			)
		},
	)
	f2Lean := xaoStT9bF2Cert(laws)
	f2Ok := alAnd(
		(alLen(f2Lean) > 0),
		func() any {
			return alAnd(
				xaoStrContainsP(f2Lean, "theorem opt_f_sound"),
				func() any {
					return alAnd(
						xaoStrContainsP(f2Lean, "law_fxmul_8_r_sound"),
						func() any {
							return alAnd(
								(!(alTruthy(xaoStrContainsP(f2Lean, "congrArg")))),
								func() any {
									return xaoStDeferKernelCheck("t9b-f2-lean-kernel-router-let", f2Lean, certs)
								},
							)
						},
					)
				},
			)
		},
	)
	f3Ok := alAnd(
		xaoStCheckProg(
			"t9b-f3-alias-val-slot-eff-reject",
			"(type (Wrap a) (ExtBox a))\n(def f ((x (Wrap !io)) (n i64)) -> i64 (fx+ n 0))\n",
			[]any{
				[]any{alSym("type"), []any{alSym("wrap"), alSym("a")}, []any{alSym("extbox"), alSym("a")}},
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("x"), []any{alSym("wrap"), alSym("!io")}}, []any{alSym("n"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("n"), 0},
				},
			},
			laws,
		),
		func() any {
			return alAnd(
				xaoStCheckProg(
					"t9b-f3-alias-unused-arg-reject",
					"(type (Phantom a) i64)\n(def f ((x (Phantom !io)) (n i64)) -> i64 (fx+ n 0))\n",
					[]any{
						[]any{alSym("type"), []any{alSym("phantom"), alSym("a")}, alSym("i64")},
						[]any{
							alSym("def"),
							alSym("f"),
							[]any{[]any{alSym("x"), []any{alSym("phantom"), alSym("!io")}}, []any{alSym("n"), alSym("i64")}},
							alSym("->"),
							alSym("i64"),
							[]any{alSym("fx+"), alSym("n"), 0},
						},
					},
					laws,
				),
				func() any {
					return alAnd(
						xaoStCheckProg(
							"t9b-f3-alias-unused-bad-vec-reject",
							"(type (Phantom a) i64)\n(def f ((x (Phantom (i64-vec -1))) (n i64)) -> i64 (fx+ n 0))\n",
							[]any{
								[]any{alSym("type"), []any{alSym("phantom"), alSym("a")}, alSym("i64")},
								[]any{
									alSym("def"),
									alSym("f"),
									[]any{
										[]any{alSym("x"), []any{alSym("phantom"), []any{alSym("i64-vec"), -1}}},
										[]any{alSym("n"), alSym("i64")},
									},
									alSym("->"),
									alSym("i64"),
									[]any{alSym("fx+"), alSym("n"), 0},
								},
							},
							laws,
						),
						func() any {
							return alAnd(
								xaoStCheckProg(
									"t9b-f3-alias-union-subst-reject",
									"(type (Opt a) (or a nil))\n(def f ((x (Opt nil)) (n i64)) -> i64 (fx+ n 0))\n",
									[]any{
										[]any{alSym("type"), []any{alSym("opt"), alSym("a")}, []any{alSym("or"), alSym("a"), nil}},
										[]any{
											alSym("def"),
											alSym("f"),
											[]any{[]any{alSym("x"), []any{alSym("opt"), nil}}, []any{alSym("n"), alSym("i64")}},
											alSym("->"),
											alSym("i64"),
											[]any{alSym("fx+"), alSym("n"), 0},
										},
									},
									laws,
								),
								func() any {
									return xaoStCheckProg(
										"t9b-f3-alias-union-uniq-reject",
										"(type (U a) (or a str))\n(def f ((x (U (!vec i64))) (n i64)) -> i64 (fx+ n 0))\n",
										[]any{
											[]any{
												alSym("type"),
												[]any{alSym("u"), alSym("a")},
												[]any{alSym("or"), alSym("a"), alSym("str")},
											},
											[]any{
												alSym("def"),
												alSym("f"),
												[]any{
													[]any{alSym("x"), []any{alSym("u"), []any{alSym("!vec"), alSym("i64")}}},
													[]any{alSym("n"), alSym("i64")},
												},
												alSym("->"),
												alSym("i64"),
												[]any{alSym("fx+"), alSym("n"), 0},
											},
										},
										laws,
									)
								},
							)
						},
					)
				},
			)
		},
	)
	f4Ok := xaoStT9bF4ImportedTypes(laws, tmpDir, certs)
	f5Ok := alAnd(
		xaoStCheckProg(
			"t9b-f5-float-len-no-split",
			"(def f ((x i64)) -> (i64-vec 4.0) (fx+ x 0))\n",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					[]any{alSym("i64-vec"), []any{alSym("%f64"), "4.0"}},
					[]any{alSym("fx+"), alSym("x"), 0},
				},
			},
			laws,
		),
		func() any {
			return xaoStCheckProg(
				"t9b-f5-float-ref-no-split",
				"(def f ((x i64)) -> (i64 4.0) (fx+ x 0))\n",
				[]any{
					[]any{
						alSym("def"),
						alSym("f"),
						[]any{[]any{alSym("x"), alSym("i64")}},
						alSym("->"),
						[]any{alSym("i64"), []any{alSym("%f64"), "4.0"}},
						[]any{alSym("fx+"), alSym("x"), 0},
					},
				},
				laws,
			)
		},
	)
	f6Ok := xaoStCheckProg(
		"t9b-f6-nested-alias-cycle-restore",
		"(type (Box a) (list a))\n(struct Grid (rows (Box (Box i64))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
		[]any{
			[]any{alSym("type"), []any{alSym("box"), alSym("a")}, []any{alSym("list"), alSym("a")}},
			[]any{
				alSym("struct"),
				alSym("grid"),
				[]any{alSym("rows"), []any{alSym("box"), []any{alSym("box"), alSym("i64")}}},
			},
			[]any{
				alSym("def"),
				alSym("f"),
				[]any{[]any{alSym("n"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				alSym("n"),
			},
		},
		laws,
	)
	f7Ok := alAnd(
		xaoStCheckProg(
			"t9b-f7-legacy-nil-field-ok",
			"(data Choice (One (x nil)) (Two))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
			[]any{
				[]any{
					alSym("data"),
					alSym("choice"),
					[]any{alSym("one"), []any{alSym("x"), nil}},
					[]any{alSym("two")},
				},
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("n"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("n"),
				},
			},
			laws,
		),
		func() any {
			return alAnd(
				xaoStCheckProg(
					"t9b-f7-unique-struct-field-reject",
					"(struct S (v (!vec i64)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
					[]any{
						[]any{alSym("struct"), alSym("s"), []any{alSym("v"), []any{alSym("!vec"), alSym("i64")}}},
						[]any{
							alSym("def"),
							alSym("f"),
							[]any{[]any{alSym("n"), alSym("i64")}},
							alSym("->"),
							alSym("i64"),
							[]any{alSym("fx+"), alSym("n"), 0},
						},
					},
					laws,
				),
				func() any {
					return alAnd(
						xaoStCheckProg(
							"t9b-f7-dup-decl-reject",
							"(struct S (x i64))\n(struct S (y str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
							[]any{
								[]any{alSym("struct"), alSym("s"), []any{alSym("x"), alSym("i64")}},
								[]any{alSym("struct"), alSym("s"), []any{alSym("y"), alSym("str")}},
								[]any{
									alSym("def"),
									alSym("f"),
									[]any{[]any{alSym("n"), alSym("i64")}},
									alSym("->"),
									alSym("i64"),
									[]any{alSym("fx+"), alSym("n"), 0},
								},
							},
							laws,
						),
						func() any {
							return alAnd(
								xaoStCheckProg(
									"t9b-f7-dup-field-reject",
									"(struct S (x i64) (x str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
									[]any{
										[]any{
											alSym("struct"),
											alSym("s"),
											[]any{alSym("x"), alSym("i64")},
											[]any{alSym("x"), alSym("str")},
										},
										[]any{
											alSym("def"),
											alSym("f"),
											[]any{[]any{alSym("n"), alSym("i64")}},
											alSym("->"),
											alSym("i64"),
											[]any{alSym("fx+"), alSym("n"), 0},
										},
									},
									laws,
								),
								func() any {
									return xaoStCheckProg(
										"t9b-f7-dup-variant-reject",
										"(data D (A) (A))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
										[]any{
											[]any{alSym("data"), alSym("d"), []any{alSym("a")}, []any{alSym("a")}},
											[]any{
												alSym("def"),
												alSym("f"),
												[]any{[]any{alSym("n"), alSym("i64")}},
												alSym("->"),
												alSym("i64"),
												[]any{alSym("fx+"), alSym("n"), 0},
											},
										},
										laws,
									)
								},
							)
						},
					)
				},
			)
		},
	)
	f8Ok := xaoStCheckProg(
		"t9b-f8-user-fn-i64-vec-ret-split",
		"(def i64-vec ((k i64)) -> bool nil)\n(def f ((x any) (n i64)) -> (list (or (i64-vec 4) (futurep x))) (list (fx+ n 0)))\n",
		[]any{
			[]any{
				alSym("def"),
				alSym("i64-vec"),
				[]any{[]any{alSym("k"), alSym("i64")}},
				alSym("->"),
				alSym("bool"),
				nil,
			},
			[]any{
				alSym("def"),
				alSym("f"),
				[]any{[]any{alSym("x"), alSym("any")}, []any{alSym("n"), alSym("i64")}},
				alSym("->"),
				[]any{
					alSym("list"),
					[]any{alSym("or"), []any{alSym("i64-vec"), 4}, []any{alSym("futurep"), alSym("x")}},
				},
				[]any{alSym("list"), alSym("n")},
			},
		},
		laws,
	)
	r6 := xaoStReport(
		"t9b-adversarial-regressions-f1-f8",
		alAnd(
			f1Ok,
			func() any {
				return alAnd(
					f2Ok,
					func() any {
						return alAnd(
							f3Ok,
							func() any {
								return alAnd(
									f4Ok,
									func() any {
										return alAnd(
											f5Ok,
											func() any {
												return alAnd(f6Ok, func() any { return alAnd(f7Ok, func() any { return f8Ok }) })
											},
										)
									},
								)
							},
						)
					},
				)
			},
		),
		func() any {
			if (alTruthy(f1Ok) &&
				alTruthy(f2Ok) &&
				alTruthy(f3Ok) &&
				alTruthy(f4Ok) &&
				alTruthy(f5Ok) &&
				alTruthy(f6Ok) &&
				alTruthy(f7Ok) &&
				alTruthy(f8Ok)) {
				return "all 8 adversarial review findings (F1..F8) verified including live Lean 4 kernel check"
			} else {
				return alCat("f1=", alStr(f1Ok), " f2=", alStr(f2Ok), " f3=", alStr(f3Ok), " f4=", alStr(f4Ok), " f5=", alStr(f5Ok), " f6=", alStr(f6Ok), " f7=", alStr(f7Ok), " f8=", alStr(f8Ok))
			}
		}(),
	)
	return r6
}

// t9b F4: imported parameterized types enforce arity and effect-slot checks, for an in-file module and
// for external module files.
// !caps: (!io !fs !exec !try)
func xaoStT9bF4ImportedTypes(laws any, tmpDir any, certs any) any {
	f4ModPath := xaoPathJoin(tmpDir, "t9b_extmod.aln")
	_wF4 := writeFile(
		f4ModPath,
		alCat("(export Box Router)\n", "(struct (Box a) (v a))\n", "(struct (Router !e) (h (fn (i64) i64 !e)))\n", "(struct (Priv a) (p a))\n"),
	)
	f4ExtBadP := xaoParseProgram(alCat("(import t9b_extmod)\n", "(def bad-arity ((x (t9b_extmod/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-eff ((r (t9b_extmod/Router i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-priv ((p (t9b_extmod/Priv i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def good-use ((x (t9b_extmod/Box i64)) (r (Router !io)) (n i64)) -> i64 !io (fx+ n 0))\n"))
	f4ExtOk := alAnd(
		alHead(f4ExtBadP),
		func() any {
			return func() any {
				of, sv, _ := xaoOptimizeProgramGuarded(alTail(f4ExtBadP), laws, 4, 250, nil, tmpDir)
				return ((alAt(sv, 1) == 1) &&
					alEqual(of, []any{
						[]any{alSym("import"), alSym("t9b_extmod")},
						[]any{
							alSym("def"),
							alSym("bad-arity"),
							[]any{
								[]any{alSym("x"), []any{alSym("t9b_extmod/box"), alSym("i64"), alSym("str")}},
								[]any{alSym("n"), alSym("i64")},
							},
							alSym("->"),
							alSym("i64"),
							[]any{alSym("fx+"), alSym("n"), 0},
						},
						[]any{
							alSym("def"),
							alSym("bad-eff"),
							[]any{
								[]any{alSym("r"), []any{alSym("t9b_extmod/router"), alSym("i64")}},
								[]any{alSym("n"), alSym("i64")},
							},
							alSym("->"),
							alSym("i64"),
							[]any{alSym("fx+"), alSym("n"), 0},
						},
						[]any{
							alSym("def"),
							alSym("bad-priv"),
							[]any{
								[]any{alSym("p"), []any{alSym("t9b_extmod/priv"), alSym("i64")}},
								[]any{alSym("n"), alSym("i64")},
							},
							alSym("->"),
							alSym("i64"),
							[]any{alSym("fx+"), alSym("n"), 0},
						},
						[]any{
							alSym("def"),
							alSym("good-use"),
							[]any{
								[]any{alSym("x"), []any{alSym("t9b_extmod/box"), alSym("i64")}},
								[]any{alSym("r"), []any{alSym("router"), alSym("!io")}},
								[]any{alSym("n"), alSym("i64")},
							},
							alSym("->"),
							alSym("i64"),
							alSym("!io"),
							alSym("n"),
						},
					}))
			}()
		},
	)
	f4WrapPath := xaoPathJoin(tmpDir, "t9b_wrapmod.aln")
	_wF4w := writeFile(
		f4WrapPath,
		alCat("(module t9b_wrapmod\n", "  (export SupNotice SupCtl WrapBox)\n", "  (type PrivId sym)\n", "  (type SupNotice (list (or sym PrivId)))\n", "  (type SupCtl (or sym (pid SupNotice)))\n", "  (struct (WrapBox a) (v a)))\n"),
	)
	f4WrapP := xaoParseProgram(alCat("(module client_mod\n", "  (import t9b_wrapmod :as sup)\n", "  (type WsSupCmd sup/SupCtl)\n", "  (type WsSupNotice sup/SupNotice)\n", "  (struct WsServer (sup (pid WsSupCmd)))\n", "  (def- step ((t-idx i64) (w !i64-vec)) -> i64-vec (progn (fx* t-idx 4) w))\n", "  (def bad-arity ((x (sup/WrapBox i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "  (def bad-priv ((x sup/PrivId) (n i64)) -> i64 (fx+ n 0)))\n"))
	f4WrapOk := alAnd(
		alHead(f4WrapP),
		func() any {
			return func() any {
				of, sv, _ := xaoOptimizeProgramGuarded(alTail(f4WrapP), laws, 4, 250, nil, tmpDir)
				return ((alAt(sv, 1) == 1) &&
					alEqual(of, []any{
						[]any{
							alSym("module"),
							alSym("client_mod"),
							[]any{alSym("import"), alSym("t9b_wrapmod"), alSym(":as"), alSym("sup")},
							[]any{alSym("type"), alSym("wssupcmd"), alSym("sup/supctl")},
							[]any{alSym("type"), alSym("wssupnotice"), alSym("sup/supnotice")},
							[]any{
								alSym("struct"),
								alSym("wsserver"),
								[]any{alSym("sup"), []any{alSym("pid"), alSym("wssupcmd")}},
							},
							[]any{
								alSym("def-"),
								alSym("step"),
								[]any{[]any{alSym("t-idx"), alSym("i64")}, []any{alSym("w"), alSym("!i64-vec")}},
								alSym("->"),
								alSym("i64-vec"),
								[]any{alSym("progn"), []any{alSym("fxshl"), alSym("t-idx"), 2}, alSym("w")},
							},
							[]any{
								alSym("def"),
								alSym("bad-arity"),
								[]any{
									[]any{alSym("x"), []any{alSym("sup/wrapbox"), alSym("i64"), alSym("str")}},
									[]any{alSym("n"), alSym("i64")},
								},
								alSym("->"),
								alSym("i64"),
								[]any{alSym("fx+"), alSym("n"), 0},
							},
							[]any{
								alSym("def"),
								alSym("bad-priv"),
								[]any{[]any{alSym("x"), alSym("sup/privid")}, []any{alSym("n"), alSym("i64")}},
								alSym("->"),
								alSym("i64"),
								[]any{alSym("fx+"), alSym("n"), 0},
							},
						},
					}))
			}()
		},
	)
	f4Ok := alAnd(
		f4ExtOk,
		func() any {
			return alAnd(
				f4WrapOk,
				func() any {
					return alAnd(
						xaoStCheckProg(
							"t9b-f4-infile-mod-arity-reject",
							"(module M (export Box) (struct (Box a) (v a)))\n(import M)\n(def bad ((x (M/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n(def ok ((x (M/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
							[]any{
								[]any{
									alSym("module"),
									alSym("m"),
									[]any{alSym("export"), alSym("box")},
									[]any{alSym("struct"), []any{alSym("box"), alSym("a")}, []any{alSym("v"), alSym("a")}},
								},
								[]any{alSym("import"), alSym("m")},
								[]any{
									alSym("def"),
									alSym("bad"),
									[]any{
										[]any{alSym("x"), []any{alSym("m/box"), alSym("i64"), alSym("str")}},
										[]any{alSym("n"), alSym("i64")},
									},
									alSym("->"),
									alSym("i64"),
									[]any{alSym("fx+"), alSym("n"), 0},
								},
								[]any{
									alSym("def"),
									alSym("ok"),
									[]any{[]any{alSym("x"), []any{alSym("m/box"), alSym("i64")}}, []any{alSym("n"), alSym("i64")}},
									alSym("->"),
									alSym("i64"),
									alSym("n"),
								},
							},
							laws,
						),
						func() any {
							return xaoStCheckProg(
								"t9b-f4-unknown-qual-reject",
								"(def bad ((x (Unknown/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
								[]any{
									[]any{
										alSym("def"),
										alSym("bad"),
										[]any{
											[]any{alSym("x"), []any{alSym("unknown/box"), alSym("i64")}},
											[]any{alSym("n"), alSym("i64")},
										},
										alSym("->"),
										alSym("i64"),
										[]any{alSym("fx+"), alSym("n"), 0},
									},
								},
								laws,
							)
						},
					)
				},
			)
		},
	)
	return f4Ok
}

// Self-test Wave-T9C trait support: constrained generic `(tyvar TraitName)` headers, verbatim `(trait ...)` and impl
// wrapper preservation, impl member optimization, fail-closed malformed constraints, and sequential/parallel parity.
// !caps: (!io !fs-ro !try)
func xaoStTestT9c(laws any, tmpDir any) any {
	emptySym := alSym("")
	r1 := xaoStT9cGenericHeaders(laws, tmpDir, emptySym)
	r2 := xaoStCheckProg(
		"t9c-trait-roundtrip",
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64 (ensures (fx>= 1 0))) (eqv ((x a) (y a)) -> bool))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n"),
		[]any{
			[]any{
				alSym("trait"),
				[]any{alSym("ord"), alSym("a")},
				[]any{
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("ensures"), []any{alSym("fx>="), 1, 0}},
				},
				[]any{
					alSym("eqv"),
					[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
					alSym("->"),
					alSym("bool"),
				},
			},
			[]any{
				alSym("def"),
				alSym("plain"),
				[]any{[]any{alSym("n"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				alSym("n"),
			},
		},
		laws,
	)
	r3 := xaoStCheckProg(
		"t9c-impl-members-optimized",
		alCat("(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (+ x 0))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n"),
		[]any{
			[]any{
				alSym("impl"),
				[]any{alSym("ord"), alSym("i64")},
				[]any{
					alSym("def"),
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("x"),
				},
				[]any{
					alSym("def"),
					alSym("eqv"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("bool"),
					[]any{alSym("fx="), alSym("x"), alSym("y")},
				},
			},
		},
		laws,
	)
	r4 := xaoStCheckProg(
		"t9c-impl-malformed-passthrough",
		alCat("(impl (Ord) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (i64 i64) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (Ord i64 Extra) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (Ord i64) \"doc\" (def c4 ((x i64)) -> i64 (fx+ x 0)))\n"),
		[]any{
			[]any{
				alSym("impl"),
				[]any{alSym("ord")},
				[]any{
					alSym("def"),
					alSym("c1"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("x"), 0},
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("i64"), alSym("i64")},
				[]any{
					alSym("def"),
					alSym("c2"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("x"), 0},
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("ord"), alSym("i64"), alSym("extra")},
				[]any{
					alSym("def"),
					alSym("c3"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("x"),
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("ord"), alSym("i64")},
				"doc",
				[]any{
					alSym("def"),
					alSym("c4"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("x"),
				},
			},
		},
		laws,
	)
	r5 := xaoStCheckProg(
		"t9c-constrained-generic-body-optimized",
		"(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n",
		[]any{
			[]any{
				alSym("def"),
				[]any{
					alSym("max-of"),
					[]any{alSym("a"), alSym("ord")},
					[]any{alSym("b"), alSym("show")},
					alSym("!e"),
				},
				[]any{
					[]any{alSym("x"), alSym("a")},
					[]any{alSym("y"), alSym("a")},
					[]any{alSym("n"), alSym("i64")},
				},
				alSym("->"),
				alSym("a"),
				[]any{alSym("progn"), []any{alSym("fxshl"), alSym("n"), 3}, alSym("x")},
			},
		},
		laws,
	)
	r6 := xaoStCheckProg(
		"t9c-malformed-constraint-kept",
		alCat("(def (bad-ty (a i64)) ((n i64)) -> i64 (fx+ n 0))\n", "(def (bad-dup-tr (a Ord Ord)) ((n i64)) -> i64 (fx+ n 0))\n", "(def (bad-dup (a Ord) (a Show)) ((n i64)) -> i64 (fx+ n 0))\n"),
		[]any{
			[]any{
				alSym("def"),
				[]any{alSym("bad-ty"), []any{alSym("a"), alSym("i64")}},
				[]any{[]any{alSym("n"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				[]any{alSym("fx+"), alSym("n"), 0},
			},
			[]any{
				alSym("def"),
				[]any{alSym("bad-dup-tr"), []any{alSym("a"), alSym("ord"), alSym("ord")}},
				[]any{[]any{alSym("n"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				[]any{alSym("fx+"), alSym("n"), 0},
			},
			[]any{
				alSym("def"),
				[]any{alSym("bad-dup"), []any{alSym("a"), alSym("ord")}, []any{alSym("a"), alSym("show")}},
				[]any{[]any{alSym("n"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				[]any{alSym("fx+"), alSym("n"), 0},
			},
		},
		laws,
	)
	r6b := xaoStCheckProg(
		"w10-t9c-multi-constraint-shadow-and-opt",
		alCat("(trait (Eq a) (same ((x a) (y a)) -> bool))\n", "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Eq i64) (def same ((x i64) (y i64)) -> bool (= x y)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n", "(def (fx+ (a Eq Ord)) ((x a) (y a)) -> i64 (if (same x y) (fx* 50 2) (cmp x y)))\n", "(def caller ((x i64)) -> i64 (fx+ x 0))\n"),
		[]any{
			[]any{
				alSym("trait"),
				[]any{alSym("eq"), alSym("a")},
				[]any{
					alSym("same"),
					[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
					alSym("->"),
					alSym("bool"),
				},
			},
			[]any{
				alSym("trait"),
				[]any{alSym("ord"), alSym("a")},
				[]any{
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
					alSym("->"),
					alSym("i64"),
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("eq"), alSym("i64")},
				[]any{
					alSym("def"),
					alSym("same"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("bool"),
					[]any{alSym("="), alSym("x"), alSym("y")},
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("ord"), alSym("i64")},
				[]any{
					alSym("def"),
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("-"), alSym("x"), alSym("y")},
				},
			},
			[]any{
				alSym("def"),
				[]any{alSym("fx+"), []any{alSym("a"), alSym("eq"), alSym("ord")}},
				[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
				alSym("->"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("same"), alSym("x"), alSym("y")},
					100,
					[]any{alSym("cmp"), alSym("x"), alSym("y")},
				},
			},
			[]any{
				alSym("def"),
				alSym("caller"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				[]any{alSym("fx+"), alSym("x"), 0},
			},
		},
		laws,
	)
	r7 := xaoStT9cMacroGuardImpl(laws, tmpDir)
	r8 := xaoStT9cParallelParity(laws, tmpDir)
	return alAnd(
		r1,
		func() any {
			return alAnd(
				r2,
				func() any {
					return alAnd(
						r3,
						func() any {
							return alAnd(
								r4,
								func() any {
									return alAnd(
										r5,
										func() any {
											return alAnd(
												r6,
												func() any {
													return alAnd(r6b, func() any { return alAnd(r7, func() any { return r8 }) })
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

// t9c part 1: constrained generic headers, accepted shapes, binder extraction and every malformed
// constraint class.
// !caps: (!io !fs-ro !try)
func xaoStT9cGenericHeaders(laws any, tmpDir any, emptySym any) any {
	hdrOk := alAnd(
		xaoFnHdrValidP([]any{alSym("max-of"), []any{alSym("a"), alSym("ord")}}),
		func() any {
			return alAnd(
				alEqual(xaoFnHdrName(
					[]any{
						alSym("max-of"),
						[]any{alSym("a"), alSym("ord")},
						[]any{alSym("b"), alSym("show")},
						alSym("!e"),
					},
				), alSym("max-of")),
				func() any {
					return alAnd(
						alEqual(xaoFnHdrTparams(
							[]any{
								alSym("max-of"),
								[]any{alSym("a"), alSym("ord")},
								[]any{alSym("b"), alSym("show")},
								alSym("!e"),
							},
						), []any{alSym("a"), alSym("b")}),
						func() any {
							return alAnd(
								alEqual(xaoFnHdrEparams(
									[]any{
										alSym("max-of"),
										[]any{alSym("a"), alSym("ord")},
										[]any{alSym("b"), alSym("show")},
										alSym("!e"),
									},
								), []any{alSym("!e")}),
								func() any {
									return alAnd(
										alHas(xaoTparamsSet(
											xaoFnHdrTparams(
												[]any{
													alSym("max-of"),
													[]any{alSym("a"), alSym("ord")},
													[]any{alSym("b"), alSym("show")},
													alSym("!e"),
												},
											),
											map[any]any{},
										), "a"),
										func() any {
											return alAnd(
												alHas(xaoTparamsSet(
													xaoFnHdrTparams(
														[]any{
															alSym("max-of"),
															[]any{alSym("a"), alSym("ord")},
															[]any{alSym("b"), alSym("show")},
															alSym("!e"),
														},
													),
													map[any]any{},
												), "b"),
												func() any {
													return alAnd(
														xaoFnHdrValidP([]any{alSym("mix"), alSym("a"), []any{alSym("b"), alSym("ord")}, alSym("!e")}),
														func() any {
															return alAnd(
																alEqual(xaoFnHdrTparams([]any{alSym("mix"), alSym("a"), []any{alSym("b"), alSym("ord")}, alSym("!e")}), []any{alSym("a"), alSym("b")}),
																func() any {
																	return alAnd(
																		alEqual(xaoFnHdrEparams([]any{alSym("mix"), alSym("a"), []any{alSym("b"), alSym("ord")}, alSym("!e")}), []any{alSym("!e")}),
																		func() any {
																			return alAnd(
																				xaoFnHdrValidP([]any{alSym("rel"), []any{alSym("a"), alSym("eq"), alSym("ord")}}),
																				func() any {
																					return (alEqual(xaoFnHdrName([]any{alSym("rel"), []any{alSym("a"), alSym("eq"), alSym("ord")}, alSym("!e")}), alSym("rel")) &&
																						alEqual(xaoFnHdrTparams([]any{alSym("rel"), []any{alSym("a"), alSym("eq"), alSym("ord")}, alSym("!e")}), []any{alSym("a")}) &&
																						alEqual(xaoFnHdrEparams([]any{alSym("rel"), []any{alSym("a"), alSym("eq"), alSym("ord")}, alSym("!e")}), []any{alSym("!e")}) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("ord"), alSym("ord")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("ord"), alSym("i64")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("ord"), 7}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("i64")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("str")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("bool")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("vec")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("map")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("fn")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("type")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), nil}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), "Ord"}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), 7}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{[]any{alSym("a")}, alSym("ord")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("!e"), alSym("ord")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("!e")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{true, alSym("ord")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("i64"), alSym("ord")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a/b"), alSym("ord")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("m/Ord")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{emptySym, alSym("ord")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), emptySym}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("ord")}, []any{alSym("a"), alSym("show")}}) == nil) &&
																						(xaoFnHdrValidP([]any{alSym("f"), []any{alSym("a"), alSym("ord")}, alSym("a")}) == nil))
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
	r1 := xaoStReport(
		"t9c-constrained-generic-headers",
		hdrOk,
		"(tyvar TraitName) binders accepted and typed as value type params; builtin trait names, wrong arity, non-symbols, ! binders, '/' names and duplicates rejected",
	)
	return r1
}

// t9c part 7: impl members count as defuns and a trait/impl file never falls back to strict macro-guard
// mode; the member calling a known macro is restored verbatim.
// !caps: (!io !fs-ro !try)
func xaoStT9cMacroGuardImpl(laws any, tmpDir any) any {
	mgSrc := alCat("(defmacro twice (e) (list 'fx+ e e))\n", "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n")
	mgP := xaoParseProgram(mgSrc)
	mgOk := alAnd(
		alHead(mgP),
		func() any {
			return func() any {
				mgOf, mgSv, _ := xaoOptimizeProgramGuarded(alTail(mgP), laws, 4, 250, nil, tmpDir)
				return (alEqual(mgOf, []any{
						[]any{
							alSym("defmacro"),
							alSym("twice"),
							[]any{alSym("e")},
							[]any{alSym("list"), []any{alSym("quote"), alSym("fx+")}, alSym("e"), alSym("e")},
						},
						[]any{
							alSym("trait"),
							[]any{alSym("ord"), alSym("a")},
							[]any{
								alSym("cmp"),
								[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
								alSym("->"),
								alSym("i64"),
							},
						},
						[]any{
							alSym("impl"),
							[]any{alSym("ord"), alSym("i64")},
							[]any{
								alSym("def"),
								alSym("cmp"),
								[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
								alSym("->"),
								alSym("i64"),
								[]any{alSym("twice"), []any{alSym("fx+"), alSym("x"), 0}},
							},
							[]any{
								alSym("def"),
								alSym("eqv"),
								[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
								alSym("->"),
								alSym("bool"),
								[]any{alSym("fx="), alSym("x"), alSym("y")},
							},
						},
						[]any{
							alSym("def"),
							alSym("plain"),
							[]any{[]any{alSym("n"), alSym("i64")}},
							alSym("->"),
							alSym("i64"),
							alSym("n"),
						},
					}) &&
					(alAt(mgSv, 0) == 3) &&
					(alAt(mgSv, 1) == 2))
			}()
		},
	)
	r7 := xaoStReport(
		"t9c-macro-guard-impl-member",
		mgOk,
		"trait/impl keep the file out of strict mode; the macro-calling impl member is restored verbatim, defuns=3 rewritten=2",
	)
	return r7
}

// t9c part 8: sequential and pmap-vec parallel paths agree exactly on a trait/impl/constrained-generic
// program.
// !caps: (!io !fs-ro !try)
func xaoStT9cParallelParity(laws any, tmpDir any) any {
	parSrc := alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (fx+ 1 2)))\n", "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n", "(def q0 ((x i64)) -> i64 (fx+ x 0))\n", "(def q1 ((x i64)) -> i64 (fx* x 8))\n", "(def q2 ((x i64)) -> i64 (fx- x x))\n", "(def q3 ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n", "(def q4 ((x i64)) -> i64 (fx+ (fx* 3 4) (fx- 10 5)))\n", "(def q5 ((x i64)) -> i64 (if t (fx+ x 0) 9))\n")
	parP := xaoParseLisp(parSrc)
	parOk := alAnd(
		alHead(parP),
		func() any {
			return func() any {
				pf := alTail(parP)
				imp := xaoFindImpureDefuns(pf)
				sh := xaoCollectTopShadow(pf, map[any]any{})
				bmap := xaoBuiltinLawNamesMap()
				parOf, parSv, parCr := xaoOptimizeProgramCert(pf, laws, 4, 250)
				seqOf, seqCnt, seqCr := xaoOptProgramSeqLoop(pf, laws, 4, 250, imp, sh, true, bmap, nil, nil, nil, 0, 0, 0)
				ncOf, _, ncRc, ncVc, ncOn, ncNn := xaoOptimizeProgram(pf, laws, 4, 250)
				leanPar := xaoEmitLeanProofText(parCr, laws)
				leanSeq := xaoEmitLeanProofText(seqCr, laws)
				return alAnd(
					alEqual(parOf, seqOf),
					func() any {
						return alAnd(
							(alAt(parSv, 0) == alAt(seqCnt, 0)),
							func() any {
								return alAnd(
									(alAt(parSv, 1) == alAt(seqCnt, 1)),
									func() any {
										return alAnd(
											(alAt(parSv, 2) == alAt(seqCnt, 2)),
											func() any {
												return alAnd(
													alEqual(leanPar, leanSeq),
													func() any {
														return alAnd(
															(alAt(parSv, 0) == 10),
															func() any {
																return alAnd(
																	(alAt(parSv, 1) == 9),
																	func() any {
																		return alAnd(
																			(alAt(parSv, 2) == 9),
																			func() any {
																				return alAnd(
																					xaoStrContainsP(leanPar, "theorem opt_cmp_sound "),
																					func() any {
																						return alAnd(
																							xaoStrContainsP(leanPar, "theorem opt_cmp_sound_1 "),
																							func() any {
																								return alAnd(
																									xaoStrContainsP(leanPar, "theorem opt_eqv_sound "),
																									func() any {
																										return (alEqual(nth(0, parOf), nth(0, pf)) &&
																											(ncRc == 10) &&
																											(ncVc == 10) &&
																											(ncNn < ncOn) &&
																											alEqual(nth(3, ncOf), []any{
																												alSym("def"),
																												[]any{
																													alSym("max-of"),
																													[]any{alSym("a"), alSym("ord")},
																													[]any{alSym("b"), alSym("show")},
																													alSym("!e"),
																												},
																												[]any{
																													[]any{alSym("x"), alSym("a")},
																													[]any{alSym("y"), alSym("a")},
																													[]any{alSym("n"), alSym("i64")},
																												},
																												alSym("->"),
																												alSym("a"),
																												[]any{alSym("progn"), []any{alSym("fxshl"), alSym("n"), 3}, alSym("x")},
																											}))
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
			}()
		},
	)
	r8 := xaoStReport(
		"t9c-trait-impl-parallel-parity",
		parOk,
		"10 top-forms (trait + 2 impls + constrained generic) pmap-vec AST, count & Lean4 cert exact parity, defuns=10 certified=9 uncertified-rewritten=10",
	)
	return r8
}

// Self-test Wave-T11 semantics: an exact `int` (alias `integer`) and the numeric union `num` (alias `number`) never
// receive a fixnum-only rewrite, every i64/fixnum rewrite still fires, the i64-only root exception and generic fold
// fail closed on an `int` return, and Traits v2 supertraits, default methods and parameterized impls survive,
// shadow their method names, and optimize with sequential == pmap-vec parity.  The five parts run in sequence and
// every part is evaluated before their results are combined, so each reports whether or not an earlier one failed.
// !caps: (!io !fs-ro !try)
func xaoStTestT11(laws any, tmpDir any) any {
	p1 := xaoStTestT11Types(laws)
	p2 := xaoStTestT11Laws(laws)
	p3 := xaoStTestT11Taint(laws)
	p4 := xaoStTestT11DeclTaint(laws)
	p5 := xaoStTestT11Traits(laws, tmpDir)
	return alAnd(
		p1,
		func() any {
			return alAnd(
				p2,
				func() any {
					return alAnd(p3, func() any { return alAnd(p4, func() any { return p5 }) })
				},
			)
		},
	)
}

// Wave-T11 part 1: int/num are primitive type names of their own, only i64/fixnum carries a fix61 fact, and the
// parameter-kind split, the zero-trust root-step verifier and the Lean certificate binders all agree on that.
// !caps: (!io !fs-ro !try)
func xaoStTestT11Types(laws any) any {
	lm := xaoBuildLawMap(laws)
	ivFix := alPut(map[any]any{}, alSym("x"), alSym("fix"))
	ivInt := alPut(map[any]any{}, alSym("x"), alSym("exact-int"))
	ivNum := alPut(map[any]any{}, alSym("x"), alSym("num"))
	predOk := alAnd(
		xaoI64TypeP(alSym("i64")),
		func() any {
			return alAnd(
				xaoI64TypeP(alSym("fixnum")),
				func() any {
					return alAnd(
						(xaoI64TypeP(alSym("int")) == nil),
						func() any {
							return alAnd(
								(xaoI64TypeP(alSym("integer")) == nil),
								func() any {
									return alAnd(
										(xaoI64TypeP(alSym("num")) == nil),
										func() any {
											return alAnd(
												(xaoI64TypeP(alSym("number")) == nil),
												func() any {
													return alAnd(
														xaoExactIntTypeP(alSym("int")),
														func() any {
															return alAnd(
																xaoExactIntTypeP(alSym("integer")),
																func() any {
																	return alAnd(
																		xaoNumTypeP(alSym("num")),
																		func() any {
																			return alAnd(
																				xaoNumTypeP(alSym("number")),
																				func() any {
																					return alAnd(
																						xaoIntTypeP(alSym("int")),
																						func() any {
																							return alAnd(
																								xaoIntTypeP(alSym("i64")),
																								func() any {
																									return alAnd(
																										(xaoIntTypeP(alSym("num")) == nil),
																										func() any {
																											return alAnd(
																												xaoKnownFieldTypeP(alSym("num")),
																												func() any {
																													return alAnd(
																														xaoKnownFieldTypeP(alSym("number")),
																														func() any {
																															return alAnd(
																																xaoKnownFieldTypeP(alSym("int")),
																																func() any {
																																	return alAnd(
																																		xaoKnownFieldTypeP(alSym("integer")),
																																		func() any {
																																			return ((xaoReservedTypeAliasNameP("num") == nil) &&
																																				(xaoReservedTypeAliasNameP("number") == nil) &&
																																				alEq(xaoDeclaredTypeKind(alSym("int")), alSym("exact-int")) &&
																																				alEq(xaoDeclaredTypeKind(alSym("number")), alSym("num")) &&
																																				(xaoDeclaredTypeKind(alSym("i64")) == nil) &&
																																				alEq(xaoDefRootClass(nil, []any{alSym("->"), alSym("i64")}, []any{alSym("x")}), alSym("i64")) &&
																																				alEq(xaoDefRootClass(nil, []any{alSym("->"), alSym("fixnum")}, []any{alSym("x")}), alSym("i64")) &&
																																				(xaoDefRootClass(nil, []any{alSym("->"), alSym("int")}, []any{alSym("x")}) == nil) &&
																																				(xaoDefRootClass(nil, []any{alSym("->"), alSym("integer")}, []any{alSym("x")}) == nil) &&
																																				(xaoDefRootClass(nil, []any{alSym("->"), alSym("num")}, []any{alSym("x")}) == nil))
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
	r1 := xaoStReport(
		"t11-int-num-type-predicates",
		predOk,
		"int/integer and num/number are primitive types distinct from i64/fixnum, reserve no user type name, and only an i64/fixnum return keeps the root exception",
	)
	r1b := xaoStCheckProg(
		"t11-user-num-type-still-optimizes",
		alCat("(struct Num (val i64) (end i64))\n", "(type num2 i64)\n", "(def nf ((x i64)) -> i64 (fx* x 8))\n", "(def ng ((x num2)) -> num2 (fx* x 8))\n"),
		[]any{
			[]any{
				alSym("struct"),
				alSym("num"),
				[]any{alSym("val"), alSym("i64")},
				[]any{alSym("end"), alSym("i64")},
			},
			[]any{alSym("type"), alSym("num2"), alSym("i64")},
			[]any{
				alSym("def"),
				alSym("nf"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				[]any{alSym("fxshl"), alSym("x"), 3},
			},
			[]any{
				alSym("def"),
				alSym("ng"),
				[]any{[]any{alSym("x"), alSym("num2")}},
				alSym("->"),
				alSym("num2"),
				[]any{alSym("fx*"), alSym("x"), 8},
			},
		},
		laws,
	)
	kindsOk := func() any {
		_, piv := xaoSplitParamInfo(
		[]any{
			[]any{alSym("x"), alSym("i64")},
			[]any{alSym("n"), alSym("int")},
			[]any{alSym("m"), alSym("integer")},
			[]any{alSym("y"), alSym("num")},
			[]any{alSym("z"), alSym("number")},
		},
		map[any]any{},
		map[any]any{},
		nil,
	)
		return alAnd(
			alEq(alMapGetOr(piv, alSym("x"), nil), alSym("fix")),
			func() any {
				return alAnd(
					alEq(alMapGetOr(piv, alSym("n"), nil), alSym("exact-int")),
					func() any {
						return alAnd(
							alEq(alMapGetOr(piv, alSym("m"), nil), alSym("exact-int")),
							func() any {
								return alAnd(
									alEq(alMapGetOr(piv, alSym("y"), nil), alSym("num")),
									func() any {
										return alAnd(
											alEq(alMapGetOr(piv, alSym("z"), nil), alSym("num")),
											func() any {
												return alAnd(
													xaoVarIsFixP(alSym("x"), piv),
													func() any {
														return alAnd(
															(xaoVarIsFixP(alSym("n"), piv) == nil),
															func() any {
																return alAnd(
																	(xaoVarIsFixP(alSym("y"), piv) == nil),
																	func() any {
																		return alAnd(
																			xaoVarIsIntP(alSym("n"), piv),
																			func() any {
																				return alAnd(
																					(xaoVarIsIntP(alSym("y"), piv) == nil),
																					func() any {
																						return alAnd(
																							xaoVarIsNonfixTypedP(alSym("n"), piv),
																							func() any {
																								return alAnd(
																									xaoVarIsNonfixTypedP(alSym("y"), piv),
																									func() any {
																										return alAnd(
																											(xaoVarIsNonfixTypedP(alSym("x"), piv) == nil),
																											func() any {
																												return alAnd(
																													xaoTotalIntP(alSym("n"), map[any]any{}, piv),
																													func() any {
																														return alAnd(
																															(xaoTotalFixP(alSym("n"), map[any]any{}, piv) == nil),
																															func() any {
																																return alAnd(
																																	(xaoTotalIntP(alSym("y"), map[any]any{}, piv) == nil),
																																	func() any {
																																		return alAnd(
																																			xaoExprHasNonfixTypedP([]any{alSym("fx+"), []any{alSym("fx*"), alSym("n"), 2}, 1}, piv),
																																			func() any {
																																				return alAnd(
																																					xaoExprHasNonfixTypedP([]any{alSym("list"), []any{alSym("vec"), alSym("y")}}, piv),
																																					func() any {
																																						return (xaoExprHasNonfixTypedP([]any{alSym("fx+"), []any{alSym("fx*"), alSym("x"), 2}, 1}, piv) == nil)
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
	}()
	r2 := xaoStReport(
		"t11-int-num-param-kinds",
		kindsOk,
		"int/num parameters carry no fix61 fact, int stays a total exact integer, and the nested-operand scan finds both",
	)
	verOk := alAnd(
		xaoVerifyRootStep(
			[]any{alSym("fx+"), alSym("x"), 0},
			alSym("x"),
			alSym("fxadd-zero-r"),
			alSym("fwd"),
			lm,
			nil,
			map[any]any{},
			ivFix,
		),
		func() any {
			return alAnd(
				(xaoVerifyRootStep(
					[]any{alSym("fx+"), alSym("x"), 0},
					alSym("x"),
					alSym("fxadd-zero-r"),
					alSym("fwd"),
					lm,
					nil,
					map[any]any{},
					ivInt,
				) == nil),
				func() any {
					return alAnd(
						(xaoVerifyRootStep(
							[]any{alSym("fx+"), alSym("x"), 0},
							alSym("x"),
							alSym("fxadd-zero-r"),
							alSym("fwd"),
							lm,
							nil,
							map[any]any{},
							ivNum,
						) == nil),
						func() any {
							return alAnd(
								xaoVerifyRootStep(
									[]any{alSym("fx*"), alSym("x"), 2},
									[]any{alSym("fxshl"), alSym("x"), 1},
									alSym("fxmul-2-r"),
									alSym("fwd"),
									lm,
									nil,
									map[any]any{},
									ivFix,
								),
								func() any {
									return ((xaoVerifyRootStep(
											[]any{alSym("fx*"), alSym("x"), 2},
											[]any{alSym("fxshl"), alSym("x"), 1},
											alSym("fxmul-2-r"),
											alSym("fwd"),
											lm,
											nil,
											map[any]any{},
											ivInt,
										) == nil) &&
										(xaoVerifyRootStep(
											[]any{alSym("fx*"), alSym("x"), 2},
											[]any{alSym("fxshl"), alSym("x"), 1},
											alSym("fxmul-2-r"),
											alSym("fwd"),
											lm,
											nil,
											map[any]any{},
											ivNum,
										) == nil) &&
										(xaoVerifyRootStep(
											[]any{alSym("fxand"), alSym("x"), 0},
											0,
											alSym("fxand-zero-r"),
											alSym("fwd"),
											lm,
											nil,
											map[any]any{},
											ivInt,
										) == nil))
								},
							)
						},
					)
				},
			)
		},
	)
	r3 := xaoStReport(
		"t11-verifier-rejects-fixnum-step-on-int-num",
		verOk,
		"the zero-trust step verifier accepts fx laws on a fixnum and rejects the same steps on int and num",
	)
	certOk := func() any {
		cok, cbinders, _, cpmap := xaoBuildParamCertEnvs(
		[]any{
			[]any{alSym("x"), alSym("i64")},
			[]any{alSym("n"), alSym("int")},
			[]any{alSym("y"), alSym("num")},
		},
		nil,
		map[any]any{},
		nil,
		map[any]any{},
		map[any]any{},
	)
		return alAnd(
			cok,
			func() any {
				return (alEqual(cbinders, []any{"(p_x : BitVec 61)", "(p_n : Int)", "(p_y : OptVal)"}) &&
					alEq(alMapGetOr(cpmap, alSym("x"), nil), alSym("tfix")) &&
					alEq(alMapGetOr(cpmap, alSym("n"), nil), alSym("tint")) &&
					alEq(alMapGetOr(cpmap, alSym("y"), nil), alSym("total")))
			},
		)
	}()
	r4 := xaoStReport(
		"t11-lean-cert-int-is-not-bitvec61",
		certOk,
		"an int parameter is modelled as a mathematical Int and a num parameter as an opaque total OptVal, never as BitVec 61",
	)
	return alAnd(
		r1,
		func() any {
			return alAnd(
				r1b,
				func() any {
					return alAnd(r2, func() any { return alAnd(r3, func() any { return r4 }) })
				},
			)
		},
	)
}

// Wave-T11 part 2: whole-program behaviour, where every fixnum-only law fails closed on int/integer and on
// num/number, i64 and fixnum keep every rewrite, exact ring laws still fire, and no binder launders the taint.
// !caps: (!io !fs-ro !try)
func xaoStTestT11Laws(laws any) any {
	r5 := xaoStCheckProg(
		"t11-int-fixnum-laws-fail-closed",
		alCat("(def f1 ((x int)) -> int (fx+ x 0))\n", "(def f2 ((x int)) -> int (fx* x 8))\n", "(def f3 ((x int) (y int)) -> int (fx- (fx+ x y) y))\n", "(def f4 ((x int)) -> int (fxand x 0))\n", "(def f5 ((x integer)) -> integer (fx+ x 0))\n", "(def f6 ((x int)) -> int (fxshl x 0))\n"),
		[]any{
			[]any{
				alSym("def"),
				alSym("f1"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("fx+"), alSym("x"), 0},
			},
			[]any{
				alSym("def"),
				alSym("f2"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("fx*"), alSym("x"), 8},
			},
			[]any{
				alSym("def"),
				alSym("f3"),
				[]any{[]any{alSym("x"), alSym("int")}, []any{alSym("y"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("fx-"), []any{alSym("fx+"), alSym("x"), alSym("y")}, alSym("y")},
			},
			[]any{
				alSym("def"),
				alSym("f4"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("fxand"), alSym("x"), 0},
			},
			[]any{
				alSym("def"),
				alSym("f5"),
				[]any{[]any{alSym("x"), alSym("integer")}},
				alSym("->"),
				alSym("integer"),
				[]any{alSym("fx+"), alSym("x"), 0},
			},
			[]any{
				alSym("def"),
				alSym("f6"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("fxshl"), alSym("x"), 0},
			},
		},
		laws,
	)
	r6 := xaoStCheckProg(
		"t11-num-arith-laws-fail-closed",
		alCat("(def g1 ((y num)) -> num (fx+ y 0))\n", "(def g2 ((y num)) -> num (+ y 0))\n", "(def g3 ((y number)) -> number (fx* y 8))\n", "(def g4 ((y num)) (- y y))\n", "(def g5 ((y num)) (* y 0))\n"),
		[]any{
			[]any{
				alSym("def"),
				alSym("g1"),
				[]any{[]any{alSym("y"), alSym("num")}},
				alSym("->"),
				alSym("num"),
				[]any{alSym("fx+"), alSym("y"), 0},
			},
			[]any{
				alSym("def"),
				alSym("g2"),
				[]any{[]any{alSym("y"), alSym("num")}},
				alSym("->"),
				alSym("num"),
				[]any{alSym("+"), alSym("y"), 0},
			},
			[]any{
				alSym("def"),
				alSym("g3"),
				[]any{[]any{alSym("y"), alSym("number")}},
				alSym("->"),
				alSym("number"),
				[]any{alSym("fx*"), alSym("y"), 8},
			},
			[]any{
				alSym("def"),
				alSym("g4"),
				[]any{[]any{alSym("y"), alSym("num")}},
				[]any{alSym("-"), alSym("y"), alSym("y")},
			},
			[]any{
				alSym("def"),
				alSym("g5"),
				[]any{[]any{alSym("y"), alSym("num")}},
				[]any{alSym("*"), alSym("y"), 0},
			},
		},
		laws,
	)
	r7 := xaoStCheckProg(
		"t11-i64-fixnum-laws-still-fire",
		alCat("(def h1 ((x i64)) -> i64 (fx* x 8))\n", "(def h2 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n", "(def h3 ((x fixnum)) -> fixnum (fx+ x 0))\n", "(def h4 ((x i64)) -> i64 (fxand x 0))\n"),
		[]any{
			[]any{
				alSym("def"),
				alSym("h1"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				[]any{alSym("fxshl"), alSym("x"), 3},
			},
			[]any{
				alSym("def"),
				alSym("h2"),
				[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				alSym("x"),
			},
			[]any{
				alSym("def"),
				alSym("h3"),
				[]any{[]any{alSym("x"), alSym("fixnum")}},
				alSym("->"),
				alSym("fixnum"),
				alSym("x"),
			},
			[]any{
				alSym("def"),
				alSym("h4"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				0,
			},
		},
		laws,
	)
	r8 := xaoStCheckProg(
		"t11-int-exact-ring-law-ok",
		"(def e1 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n",
		[]any{
			[]any{
				alSym("def"),
				alSym("e1"),
				[]any{
					[]any{alSym("a"), alSym("int")},
					[]any{alSym("b"), alSym("int")},
					[]any{alSym("c"), alSym("int")},
				},
				[]any{alSym("*"), alSym("a"), []any{alSym("+"), alSym("b"), alSym("c")}},
			},
		},
		laws,
	)
	r9 := xaoStCheckProg(
		"t11-int-root-exception-fails-closed",
		alCat("(def a1 () -> int (+ 1 2))\n", "(def a2 () -> i64 (+ 1 2))\n", "(def a3 ((x i64)) -> int (car (cons x 0)))\n", "(def a4 ((x i64)) -> i64 (car (cons x 0)))\n"),
		[]any{
			[]any{alSym("def"), alSym("a1"), nil, alSym("->"), alSym("int"), []any{alSym("+"), 1, 2}},
			[]any{alSym("def"), alSym("a2"), nil, alSym("->"), alSym("i64"), 3},
			[]any{
				alSym("def"),
				alSym("a3"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("car"), []any{alSym("cons"), alSym("x"), 0}},
			},
			[]any{
				alSym("def"),
				alSym("a4"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				alSym("x"),
			},
		},
		laws,
	)
	r10 := xaoStCheckProg(
		"t11-int-binders-fail-closed",
		alCat("(def l1 ((x i64)) (let (((y int) (fx+ x 1))) (fx+ y 0)))\n", "(def l2 ((x i64)) (lambda ((y int)) (fx+ y 0)))\n", "(def l3 ((x i64)) (let* (((y num) (fx+ x 1))) (fx* y 2)))\n", "(def l4 ((x i64)) (bind ((y int)) (values (fx+ x 1)) (fx+ y 0)))\n"),
		[]any{
			[]any{
				alSym("def"),
				alSym("l1"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				[]any{
					alSym("let"),
					[]any{[]any{[]any{alSym("y"), alSym("int")}, []any{alSym("fx+"), alSym("x"), 1}}},
					[]any{alSym("fx+"), alSym("y"), 0},
				},
			},
			[]any{
				alSym("def"),
				alSym("l2"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				[]any{
					alSym("lambda"),
					[]any{[]any{alSym("y"), alSym("int")}},
					[]any{alSym("fx+"), alSym("y"), 0},
				},
			},
			[]any{
				alSym("def"),
				alSym("l3"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				[]any{
					alSym("let*"),
					[]any{[]any{[]any{alSym("y"), alSym("num")}, []any{alSym("fx+"), alSym("x"), 1}}},
					[]any{alSym("fx*"), alSym("y"), 2},
				},
			},
			[]any{
				alSym("def"),
				alSym("l4"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				[]any{
					alSym("bind"),
					[]any{[]any{alSym("y"), alSym("int")}},
					[]any{alSym("values"), []any{alSym("fx+"), alSym("x"), 1}},
					[]any{alSym("fx+"), alSym("y"), 0},
				},
			},
		},
		laws,
	)
	r10b := xaoStCheckProg(
		"t11-untyped-binder-taint-fails-closed",
		alCat("(def b1 ((x int)) -> int (let ((y x)) (fx* y 8)))\n", "(def b2 ((x int)) -> int (let ((y (+ x 1))) (fx* y 4)))\n", "(def b3 ((x int)) -> int (let* ((y x) (z y)) (fx* z 8)))\n", "(def b4 ((x int)) -> int (par-let ((y x)) (fx* y 8)))\n", "(def b5 ((x int)) -> int (bind (y) (values x) (fx* y 8)))\n", "(def b6 ((x int)) -> int (bind (y) x (fx* y 8)))\n", "(def b7 ((x int)) -> int (mv-let (y) (values x) (fx* y 8)))\n", "(def b8 ((x int)) -> int (match x (y (fx* y 8))))\n", "(def b9 ((x int)) -> int (let ((y (fx+ x 1))) (fx* y 8)))\n", "(def b10 ((x num)) -> num (let ((y (if t x 1))) (fx* y 8)))\n"),
		[]any{
			[]any{
				alSym("def"),
				alSym("b1"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("let"), []any{[]any{alSym("y"), alSym("x")}}, []any{alSym("fx*"), alSym("y"), 8}},
			},
			[]any{
				alSym("def"),
				alSym("b2"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{
					alSym("let"),
					[]any{[]any{alSym("y"), []any{alSym("+"), alSym("x"), 1}}},
					[]any{alSym("fx*"), alSym("y"), 4},
				},
			},
			[]any{
				alSym("def"),
				alSym("b3"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{
					alSym("let*"),
					[]any{[]any{alSym("y"), alSym("x")}, []any{alSym("z"), alSym("y")}},
					[]any{alSym("fx*"), alSym("z"), 8},
				},
			},
			[]any{
				alSym("def"),
				alSym("b4"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{
					alSym("par-let"),
					[]any{[]any{alSym("y"), alSym("x")}},
					[]any{alSym("fx*"), alSym("y"), 8},
				},
			},
			[]any{
				alSym("def"),
				alSym("b5"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{
					alSym("bind"),
					[]any{alSym("y")},
					[]any{alSym("values"), alSym("x")},
					[]any{alSym("fx*"), alSym("y"), 8},
				},
			},
			[]any{
				alSym("def"),
				alSym("b6"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("bind"), []any{alSym("y")}, alSym("x"), []any{alSym("fx*"), alSym("y"), 8}},
			},
			[]any{
				alSym("def"),
				alSym("b7"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{
					alSym("mv-let"),
					[]any{alSym("y")},
					[]any{alSym("values"), alSym("x")},
					[]any{alSym("fx*"), alSym("y"), 8},
				},
			},
			[]any{
				alSym("def"),
				alSym("b8"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("match"), alSym("x"), []any{alSym("y"), []any{alSym("fx*"), alSym("y"), 8}}},
			},
			[]any{
				alSym("def"),
				alSym("b9"),
				[]any{[]any{alSym("x"), alSym("int")}},
				alSym("->"),
				alSym("int"),
				[]any{
					alSym("let"),
					[]any{[]any{alSym("y"), []any{alSym("fx+"), alSym("x"), 1}}},
					[]any{alSym("fx*"), alSym("y"), 8},
				},
			},
			[]any{
				alSym("def"),
				alSym("b10"),
				[]any{[]any{alSym("x"), alSym("num")}},
				alSym("->"),
				alSym("num"),
				[]any{
					alSym("let"),
					[]any{[]any{alSym("y"), []any{alSym("if"), true, alSym("x"), 1}}},
					[]any{alSym("fx*"), alSym("y"), 8},
				},
			},
		},
		laws,
	)
	return alAnd(
		r5,
		func() any {
			return alAnd(
				r6,
				func() any {
					return alAnd(
						r7,
						func() any {
							return alAnd(
								r8,
								func() any {
									return alAnd(r9, func() any { return alAnd(r10, func() any { return r10b }) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Wave-T11 part 3: a trusted custom law is never certified sound over exact integers, expression taint kinds
// propagate exact-int and num correctly, and a container impl optimizes its members like any other impl.
// !caps: (!io !fs-ro !try)
func xaoStTestT11Taint(laws any) any {
	clParsed := xaoParseLawForms(
		[]any{
			[]any{
				alSym("law"),
				alSym("t11-fx-id"),
				[]any{alSym("a")},
				[]any{alSym("fx*"), alSym("a"), 1},
				[]any{alSym("fx+"), alSym("a"), 0},
			},
		},
	)
	clLaws := func() any { if alTruthy(alHead(clParsed)) { return xaoAppendFast(laws, alTail(clParsed)) }; return laws }()
	r10c := alAnd(
		(!(alHead(clParsed) == nil)),
		func() any {
			return xaoStCheckProg(
				"t11-custom-law-blocked-on-int-num",
				alCat("(def d1 ((x int)) -> int (let ((y x)) (fx* y 1)))\n", "(def d2 ((x num)) -> num (let ((y x)) (fx* y 1)))\n", "(def d3 ((x int)) -> int (fx* x 1))\n", "(def d4 ((x num)) -> num (match x (y (fx* y 1))))\n"),
				[]any{
					[]any{
						alSym("def"),
						alSym("d1"),
						[]any{[]any{alSym("x"), alSym("int")}},
						alSym("->"),
						alSym("int"),
						[]any{alSym("let"), []any{[]any{alSym("y"), alSym("x")}}, []any{alSym("fx*"), alSym("y"), 1}},
					},
					[]any{
						alSym("def"),
						alSym("d2"),
						[]any{[]any{alSym("x"), alSym("num")}},
						alSym("->"),
						alSym("num"),
						[]any{alSym("let"), []any{[]any{alSym("y"), alSym("x")}}, []any{alSym("fx*"), alSym("y"), 1}},
					},
					[]any{
						alSym("def"),
						alSym("d3"),
						[]any{[]any{alSym("x"), alSym("int")}},
						alSym("->"),
						alSym("int"),
						[]any{alSym("fx*"), alSym("x"), 1},
					},
					[]any{
						alSym("def"),
						alSym("d4"),
						[]any{[]any{alSym("x"), alSym("num")}},
						alSym("->"),
						alSym("num"),
						[]any{alSym("match"), alSym("x"), []any{alSym("y"), []any{alSym("fx*"), alSym("y"), 1}}},
					},
				},
				clLaws,
			)
		},
	)
	taintOk := func() any {
		_, tiv := xaoSplitParamInfo(
		[]any{
			[]any{alSym("x"), alSym("i64")},
			[]any{alSym("n"), alSym("int")},
			[]any{alSym("y"), alSym("num")},
		},
		map[any]any{},
		map[any]any{},
		nil,
	)
		return ((xaoExprTaintKind([]any{alSym("fx+"), alSym("x"), 1}, map[any]any{}, tiv) == nil) &&
			alEq(xaoExprTaintKind(alSym("n"), map[any]any{}, tiv), alSym("exact-int")) &&
			alEq(xaoExprTaintKind([]any{alSym("+"), alSym("n"), 1}, map[any]any{}, tiv), alSym("exact-int")) &&
			alEq(xaoExprTaintKind([]any{alSym("if"), true, alSym("n"), 1}, map[any]any{}, tiv), alSym("num")) &&
			alEq(xaoExprTaintKind(alSym("y"), map[any]any{}, tiv), alSym("num")) &&
			alEq(xaoExprTaintKind([]any{alSym("+"), alSym("n"), alSym("y")}, map[any]any{}, tiv), alSym("num")) &&
			alEq(xaoScrutineePvarKind(alSym("n"), nil, map[any]any{}, tiv), alSym("exact-int")) &&
			alEq(xaoScrutineePvarKind(alSym("y"), true, map[any]any{}, tiv), alSym("num")) &&
			alEq(xaoScrutineePvarKind([]any{alSym("cons"), alSym("x"), 1}, true, map[any]any{}, tiv), alSym("non-int")) &&
			(xaoScrutineePvarKind(alSym("x"), nil, map[any]any{}, tiv) == nil) &&
			alEq(alMapGetOr(xaoIntvarsBindPatVars([]any{alSym("p"), alSym("q")}, alSym("exact-int"), map[any]any{}), alSym("p"), nil), alSym("exact-int")) &&
			alEq(alMapGetOr(xaoIntvarsBindPatVars([]any{alSym("p")}, alSym("non-int"), map[any]any{}), alSym("p"), nil), alSym("non-int")) &&
			(alMapGetOr(xaoIntvarsBindPatVars([]any{alSym("p")}, nil, alPut(map[any]any{}, alSym("p"), alSym("fix"))), alSym("p"), nil) == nil))
	}()
	r10d := xaoStReport(
		"t11-expr-taint-kinds",
		taintOk,
		"an int-valued expression taints a binder as exact-int, anything mentioning num as num, and pattern binders inherit that kind",
	)
	r10e := xaoStCheckProg(
		"t11-container-impl-members-optimized",
		alCat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord (list i64)) (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0))", " (def len ((x i64)) -> str \"s\"))\n", "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
		[]any{
			[]any{
				alSym("trait"),
				[]any{alSym("ord"), alSym("a")},
				[]any{
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
					alSym("->"),
					alSym("i64"),
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("ord"), []any{alSym("list"), alSym("i64")}},
				[]any{
					alSym("def"),
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("x"),
				},
				[]any{
					alSym("def"),
					alSym("len"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("str"),
					"s",
				},
			},
			[]any{
				alSym("def"),
				alSym("user"),
				[]any{[]any{alSym("ys"), []any{alSym("list"), alSym("i64")}}},
				[]any{alSym("if"), true, []any{alSym("len"), alSym("ys")}, 1},
			},
		},
		laws,
	)
	return alAnd(r10c, func() any { return alAnd(r10d, func() any { return r10e }) })
}

// Wave-T11 part 4: declared `int`/`num` result positions the optimizer only sees through a callee signature or a
// field (struct fields, ADT variant fields, def returns, module-qualified callees, setq-mutated binders) and the
// taint index that records them.
// !caps: (!io !fs-ro !try)
func xaoStTestT11DeclTaint(laws any) any {
	clParsed := xaoParseLawForms(
		[]any{
			[]any{
				alSym("law"),
				alSym("t11-fx-id"),
				[]any{alSym("a")},
				[]any{alSym("fx*"), alSym("a"), 1},
				[]any{alSym("fx+"), alSym("a"), 0},
			},
		},
	)
	clLaws := func() any { if alTruthy(alHead(clParsed)) { return xaoAppendFast(laws, alTail(clParsed)) }; return laws }()
	declSrc := alCat("(struct S (v int) (w i64) (q num))\n", "(data T (A (n int)) (B (m i64)) (C (p num)))\n", "(def g ((x i64)) -> int (+ x 1))\n", "(def gn ((x i64)) -> num (+ x 1))\n", "(module mm (def mf ((x i64)) -> int (+ x 1)))\n", "(def e1 ((s S)) (fx* (s-v s) 8))\n", "(def e2 ((s S)) (fx* (s-q s) 8))\n", "(def e3 ((t T)) (fx* (A-n t) 8))\n", "(def e4 ((t T)) (fx* (C-p t) 8))\n", "(def e5 ((x i64)) (fx* (g x) 8))\n", "(def e6 ((x i64)) (fx* (gn x) 8))\n", "(def e7 ((x i64)) (fx* (mm/mf x) 8))\n", "(def e8 ((s S)) (let ((y (s-v s))) (fx* y 8)))\n", "(def e9 ((x i64)) (match (g x) (y (fx* y 8))))\n")
	declExp := []any{
		[]any{
			alSym("struct"),
			alSym("s"),
			[]any{alSym("v"), alSym("int")},
			[]any{alSym("w"), alSym("i64")},
			[]any{alSym("q"), alSym("num")},
		},
		[]any{
			alSym("data"),
			true,
			[]any{alSym("a"), []any{alSym("n"), alSym("int")}},
			[]any{alSym("b"), []any{alSym("m"), alSym("i64")}},
			[]any{alSym("c"), []any{alSym("p"), alSym("num")}},
		},
		[]any{
			alSym("def"),
			alSym("g"),
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			alSym("int"),
			[]any{alSym("+"), alSym("x"), 1},
		},
		[]any{
			alSym("def"),
			alSym("gn"),
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			alSym("num"),
			[]any{alSym("+"), alSym("x"), 1},
		},
		[]any{
			alSym("module"),
			alSym("mm"),
			[]any{
				alSym("def"),
				alSym("mf"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("+"), alSym("x"), 1},
			},
		},
		[]any{
			alSym("def"),
			alSym("e1"),
			[]any{[]any{alSym("s"), alSym("s")}},
			[]any{alSym("fx*"), []any{alSym("s-v"), alSym("s")}, 8},
		},
		[]any{
			alSym("def"),
			alSym("e2"),
			[]any{[]any{alSym("s"), alSym("s")}},
			[]any{alSym("fx*"), []any{alSym("s-q"), alSym("s")}, 8},
		},
		[]any{
			alSym("def"),
			alSym("e3"),
			[]any{[]any{true, true}},
			[]any{alSym("fx*"), []any{alSym("a-n"), true}, 8},
		},
		[]any{
			alSym("def"),
			alSym("e4"),
			[]any{[]any{true, true}},
			[]any{alSym("fx*"), []any{alSym("c-p"), true}, 8},
		},
		[]any{
			alSym("def"),
			alSym("e5"),
			[]any{[]any{alSym("x"), alSym("i64")}},
			[]any{alSym("fx*"), []any{alSym("g"), alSym("x")}, 8},
		},
		[]any{
			alSym("def"),
			alSym("e6"),
			[]any{[]any{alSym("x"), alSym("i64")}},
			[]any{alSym("fx*"), []any{alSym("gn"), alSym("x")}, 8},
		},
		[]any{
			alSym("def"),
			alSym("e7"),
			[]any{[]any{alSym("x"), alSym("i64")}},
			[]any{alSym("fx*"), []any{alSym("mm/mf"), alSym("x")}, 8},
		},
		[]any{
			alSym("def"),
			alSym("e8"),
			[]any{[]any{alSym("s"), alSym("s")}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("y"), []any{alSym("s-v"), alSym("s")}}},
				[]any{alSym("fx*"), alSym("y"), 8},
			},
		},
		[]any{
			alSym("def"),
			alSym("e9"),
			[]any{[]any{alSym("x"), alSym("i64")}},
			[]any{
				alSym("match"),
				[]any{alSym("g"), alSym("x")},
				[]any{alSym("y"), []any{alSym("fx*"), alSym("y"), 8}},
			},
		},
	}
	r10g := xaoStCheckProg("t11-declared-result-taint-fails-closed", declSrc, declExp, laws)
	r10h := alAnd(
		(!(alHead(clParsed) == nil)),
		func() any {
			return xaoStCheckProg(
				"t11-declared-result-taint-custom-law-blocked",
				alCat("(struct S (v int) (q num))\n", "(data T (A (n int)) (C (p num)))\n", "(def g ((x i64)) -> int (+ x 1))\n", "(def gn ((x i64)) -> num (+ x 1))\n", "(def c1 ((s S)) (fx* (s-v s) 1))\n", "(def c2 ((s S)) (fx* (s-q s) 1))\n", "(def c3 ((t T)) (fx* (A-n t) 1))\n", "(def c4 ((t T)) (fx* (C-p t) 1))\n", "(def c5 ((x i64)) (fx* (g x) 1))\n", "(def c6 ((x i64)) (fx* (gn x) 1))\n", "(def c7 ((s S)) (let ((y (s-v s))) (fx* y 1)))\n"),
				[]any{
					[]any{
						alSym("struct"),
						alSym("s"),
						[]any{alSym("v"), alSym("int")},
						[]any{alSym("q"), alSym("num")},
					},
					[]any{
						alSym("data"),
						true,
						[]any{alSym("a"), []any{alSym("n"), alSym("int")}},
						[]any{alSym("c"), []any{alSym("p"), alSym("num")}},
					},
					[]any{
						alSym("def"),
						alSym("g"),
						[]any{[]any{alSym("x"), alSym("i64")}},
						alSym("->"),
						alSym("int"),
						[]any{alSym("+"), alSym("x"), 1},
					},
					[]any{
						alSym("def"),
						alSym("gn"),
						[]any{[]any{alSym("x"), alSym("i64")}},
						alSym("->"),
						alSym("num"),
						[]any{alSym("+"), alSym("x"), 1},
					},
					[]any{
						alSym("def"),
						alSym("c1"),
						[]any{[]any{alSym("s"), alSym("s")}},
						[]any{alSym("fx*"), []any{alSym("s-v"), alSym("s")}, 1},
					},
					[]any{
						alSym("def"),
						alSym("c2"),
						[]any{[]any{alSym("s"), alSym("s")}},
						[]any{alSym("fx*"), []any{alSym("s-q"), alSym("s")}, 1},
					},
					[]any{
						alSym("def"),
						alSym("c3"),
						[]any{[]any{true, true}},
						[]any{alSym("fx*"), []any{alSym("a-n"), true}, 1},
					},
					[]any{
						alSym("def"),
						alSym("c4"),
						[]any{[]any{true, true}},
						[]any{alSym("fx*"), []any{alSym("c-p"), true}, 1},
					},
					[]any{
						alSym("def"),
						alSym("c5"),
						[]any{[]any{alSym("x"), alSym("i64")}},
						[]any{alSym("fx*"), []any{alSym("g"), alSym("x")}, 1},
					},
					[]any{
						alSym("def"),
						alSym("c6"),
						[]any{[]any{alSym("x"), alSym("i64")}},
						[]any{alSym("fx*"), []any{alSym("gn"), alSym("x")}, 1},
					},
					[]any{
						alSym("def"),
						alSym("c7"),
						[]any{[]any{alSym("s"), alSym("s")}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("y"), []any{alSym("s-v"), alSym("s")}}},
							[]any{alSym("fx*"), alSym("y"), 1},
						},
					},
				},
				clLaws,
			)
		},
	)
	idx := xaoCollectTaintDecls(
		[]any{
			[]any{
				alSym("struct"),
				alSym("s"),
				[]any{alSym("v"), alSym("int")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("q"), alSym("num")},
			},
			[]any{
				alSym("data"),
				true,
				[]any{alSym("a"), []any{alSym("n"), alSym("int")}},
				[]any{alSym("b"), []any{alSym("m"), alSym("i64")}},
				[]any{alSym("c"), []any{alSym("p"), alSym("num")}},
			},
			[]any{
				alSym("def"),
				alSym("g"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("int"),
				[]any{alSym("+"), alSym("x"), 1},
			},
			[]any{
				alSym("def"),
				alSym("gn"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("num"),
				[]any{alSym("+"), alSym("x"), 1},
			},
			[]any{
				alSym("def"),
				alSym("gi"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				[]any{alSym("+"), alSym("x"), 1},
			},
			[]any{
				alSym("def"),
				alSym("gr"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("int"), []any{alSym(">"), alSym("result"), 0}},
				[]any{alSym("+"), alSym("x"), 1},
			},
			[]any{
				alSym("module"),
				alSym("mm"),
				[]any{
					alSym("def"),
					alSym("mf"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("int"),
					[]any{alSym("+"), alSym("x"), 1},
				},
			},
		},
		map[any]any{},
	)
	idxOk := alAnd(
		alEq(alMapGetOr(idx, alSym("s-v"), nil), alSym("ret-exact-int")),
		func() any {
			return alAnd(
				alEq(alMapGetOr(idx, alSym("s-q"), nil), alSym("ret-num")),
				func() any {
					return alAnd(
						(alMapGetOr(idx, alSym("s-w"), nil) == nil),
						func() any {
							return alAnd(
								(alMapGetOr(idx, alSym("s-with-v"), nil) == nil),
								func() any {
									return alAnd(
										alEq(alMapGetOr(idx, alSym("a-n"), nil), alSym("ret-exact-int")),
										func() any {
											return alAnd(
												alEq(alMapGetOr(idx, alSym("c-p"), nil), alSym("ret-num")),
												func() any {
													return alAnd(
														(alMapGetOr(idx, alSym("b-m"), nil) == nil),
														func() any {
															return alAnd(
																alEq(alMapGetOr(idx, alSym("g"), nil), alSym("ret-exact-int")),
																func() any {
																	return alAnd(
																		alEq(alMapGetOr(idx, alSym("gn"), nil), alSym("ret-num")),
																		func() any {
																			return alAnd(
																				(alMapGetOr(idx, alSym("gi"), nil) == nil),
																				func() any {
																					return alAnd(
																						alEq(alMapGetOr(idx, alSym("gr"), nil), alSym("ret-exact-int")),
																						func() any {
																							return alAnd(
																								alEq(alMapGetOr(idx, alSym("mm/mf"), nil), alSym("ret-exact-int")),
																								func() any {
																									return alAnd(
																										alEq(xaoDeclResultTaintKind(alSym("integer")), alSym("ret-exact-int")),
																										func() any {
																											return alAnd(
																												alEq(xaoDeclResultTaintKind(alSym("number")), alSym("ret-num")),
																												func() any {
																													return alAnd(
																														(xaoDeclResultTaintKind([]any{alSym("list"), alSym("int")}) == nil),
																														func() any {
																															return alAnd(
																																(xaoDeclResultTaintKind(alSym("i64")) == nil),
																																func() any {
																																	return alAnd(
																																		(xaoVarIsIntP(alSym("g"), idx) == nil),
																																		func() any {
																																			return alAnd(
																																				(xaoVarIsFixP(alSym("g"), idx) == nil),
																																				func() any {
																																					return xaoVarIsNonfixTypedP(alSym("g"), idx)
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
	r10i := xaoStReport(
		"t11-declared-result-taint-index",
		idxOk,
		"def, impl and field result types index as ret-exact-int/ret-num under plain and module-qualified names, i64 and field updaters not at all",
	)
	r10f := alAnd(
		(!(alHead(clParsed) == nil)),
		func() any {
			return xaoStCheckProg(
				"t11-setq-mutated-int-stays-fail-closed",
				alCat("(def m1 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 1)))\n", "(def m2 ((x int)) -> int (let (((y int) x)) (setq y y) (fx* y 1)))\n", "(def m3 ((x num)) -> num (let ((y x)) (setq y y) (fx* y 1)))\n", "(def m4 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 8)))\n"),
				[]any{
					[]any{
						alSym("def"),
						alSym("m1"),
						[]any{[]any{alSym("x"), alSym("int")}},
						alSym("->"),
						alSym("int"),
						[]any{
							alSym("let"),
							[]any{[]any{alSym("y"), alSym("x")}},
							[]any{alSym("setq"), alSym("y"), alSym("y")},
							[]any{alSym("fx*"), alSym("y"), 1},
						},
					},
					[]any{
						alSym("def"),
						alSym("m2"),
						[]any{[]any{alSym("x"), alSym("int")}},
						alSym("->"),
						alSym("int"),
						[]any{
							alSym("let"),
							[]any{[]any{[]any{alSym("y"), alSym("int")}, alSym("x")}},
							[]any{alSym("setq"), alSym("y"), alSym("y")},
							[]any{alSym("fx*"), alSym("y"), 1},
						},
					},
					[]any{
						alSym("def"),
						alSym("m3"),
						[]any{[]any{alSym("x"), alSym("num")}},
						alSym("->"),
						alSym("num"),
						[]any{
							alSym("let"),
							[]any{[]any{alSym("y"), alSym("x")}},
							[]any{alSym("setq"), alSym("y"), alSym("y")},
							[]any{alSym("fx*"), alSym("y"), 1},
						},
					},
					[]any{
						alSym("def"),
						alSym("m4"),
						[]any{[]any{alSym("x"), alSym("int")}},
						alSym("->"),
						alSym("int"),
						[]any{
							alSym("let"),
							[]any{[]any{alSym("y"), alSym("x")}},
							[]any{alSym("setq"), alSym("y"), alSym("y")},
							[]any{alSym("fx*"), alSym("y"), 8},
						},
					},
				},
				clLaws,
			)
		},
	)
	return alAnd(
		r10g,
		func() any {
			return alAnd(r10h, func() any { return alAnd(r10i, func() any { return r10f }) })
		},
	)
}

// Wave-T11 part 5: Traits v2 supertraits, default methods and parameterized impls survive a roundtrip and
// optimize, a default method shadows a builtin, malformed impls fail closed, the macro guard stays off, and the
// sequential and pmap-vec paths agree exactly.
// !caps: (!io !fs-ro !try)
func xaoStTestT11Traits(laws any, tmpDir any) any {
	r11 := xaoStCheckProg(
		"t11-traits-v2-roundtrip-and-opt",
		alCat("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)", " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b)) \"doc\" (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0)))\n", "(def q0 ((x i64)) -> i64 (fx* x 8))\n"),
		[]any{
			[]any{
				alSym("trait"),
				[]any{alSym("eq"), alSym("a")},
				[]any{
					alSym("def"),
					alSym("eqv"),
					[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
					alSym("->"),
					alSym("bool"),
				},
			},
			[]any{
				alSym("trait"),
				[]any{alSym("ord"), alSym("a")},
				alSym(":super"),
				[]any{alSym("eq"), alSym("a")},
				[]any{
					alSym("def"),
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
					alSym("->"),
					alSym("i64"),
				},
				[]any{
					alSym("def"),
					alSym("le"),
					[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
					alSym("->"),
					alSym("bool"),
					[]any{alSym("fx<="), []any{alSym("fx+"), []any{alSym("cmp"), alSym("x"), alSym("y")}, 0}, 0},
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("ord"), alSym("i64")},
				[]any{
					alSym("def"),
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("x"),
				},
			},
			[]any{
				alSym("impl"),
				[]any{[]any{alSym("a"), alSym("ord")}},
				[]any{alSym("ord"), []any{alSym("list"), alSym("a")}},
				[]any{
					alSym("def"),
					alSym("cmp"),
					[]any{
						[]any{alSym("x"), []any{alSym("list"), alSym("a")}},
						[]any{alSym("y"), []any{alSym("list"), alSym("a")}},
					},
					alSym("->"),
					alSym("i64"),
					3,
				},
			},
			[]any{
				alSym("impl"),
				[]any{[]any{alSym("a"), alSym("ord")}, []any{alSym("b"), alSym("ord")}},
				[]any{alSym("ord"), []any{alSym("pair"), alSym("a"), alSym("b")}},
				"doc",
				[]any{
					alSym("def"),
					alSym("cmp"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("x"),
				},
			},
			[]any{
				alSym("def"),
				alSym("q0"),
				[]any{[]any{alSym("x"), alSym("i64")}},
				alSym("->"),
				alSym("i64"),
				[]any{alSym("fxshl"), alSym("x"), 3},
			},
		},
		laws,
	)
	r12 := xaoStCheckProg(
		"t11-traits-v2-default-method-shadows-builtin",
		alCat("(trait (Shown a) (def len ((x a)) -> str \"s\"))\n", "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
		[]any{
			[]any{
				alSym("trait"),
				[]any{alSym("shown"), alSym("a")},
				[]any{
					alSym("def"),
					alSym("len"),
					[]any{[]any{alSym("x"), alSym("a")}},
					alSym("->"),
					alSym("str"),
					"s",
				},
			},
			[]any{
				alSym("def"),
				alSym("user"),
				[]any{[]any{alSym("ys"), []any{alSym("list"), alSym("i64")}}},
				[]any{alSym("if"), true, []any{alSym("len"), alSym("ys")}, 1},
			},
		},
		laws,
	)
	r13 := xaoStCheckProg(
		"t11-param-impl-malformed-fail-closed",
		alCat("(impl ((a)) (Ord (list a)) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a Ord)) (Ord) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a Ord) (a Show)) (Ord (list a)) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a i64)) (Ord (list a)) (def c4 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl () (Ord (list a)) (def c5 ((x i64)) -> i64 (fx+ x 0)))\n"),
		[]any{
			[]any{
				alSym("impl"),
				[]any{[]any{alSym("a")}},
				[]any{alSym("ord"), []any{alSym("list"), alSym("a")}},
				[]any{
					alSym("def"),
					alSym("c1"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("x"), 0},
				},
			},
			[]any{
				alSym("impl"),
				[]any{[]any{alSym("a"), alSym("ord")}},
				[]any{alSym("ord")},
				[]any{
					alSym("def"),
					alSym("c2"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("x"), 0},
				},
			},
			[]any{
				alSym("impl"),
				[]any{[]any{alSym("a"), alSym("ord")}, []any{alSym("a"), alSym("show")}},
				[]any{alSym("ord"), []any{alSym("list"), alSym("a")}},
				[]any{
					alSym("def"),
					alSym("c3"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("x"), 0},
				},
			},
			[]any{
				alSym("impl"),
				[]any{[]any{alSym("a"), alSym("i64")}},
				[]any{alSym("ord"), []any{alSym("list"), alSym("a")}},
				[]any{
					alSym("def"),
					alSym("c4"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("x"), 0},
				},
			},
			[]any{
				alSym("impl"),
				nil,
				[]any{alSym("ord"), []any{alSym("list"), alSym("a")}},
				[]any{
					alSym("def"),
					alSym("c5"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("fx+"), alSym("x"), 0},
				},
			},
		},
		laws,
	)
	mgSrc := alCat("(defmacro twice (e) (list 'fx+ e e))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n")
	mgP := xaoParseProgram(mgSrc)
	mgOk := alAnd(
		alHead(mgP),
		func() any {
			return func() any {
				mgOf, mgSv, _ := xaoOptimizeProgramGuarded(alTail(mgP), laws, 4, 250, nil, tmpDir)
				return (alEqual(mgOf, []any{
						[]any{
							alSym("defmacro"),
							alSym("twice"),
							[]any{alSym("e")},
							[]any{alSym("list"), []any{alSym("quote"), alSym("fx+")}, alSym("e"), alSym("e")},
						},
						[]any{
							alSym("trait"),
							[]any{alSym("ord"), alSym("a")},
							alSym(":super"),
							[]any{alSym("eq"), alSym("a")},
							[]any{
								alSym("def"),
								alSym("cmp"),
								[]any{[]any{alSym("x"), alSym("a")}, []any{alSym("y"), alSym("a")}},
								alSym("->"),
								alSym("i64"),
							},
						},
						[]any{
							alSym("impl"),
							[]any{[]any{alSym("a"), alSym("ord")}},
							[]any{alSym("ord"), []any{alSym("list"), alSym("a")}},
							[]any{
								alSym("def"),
								alSym("cmp"),
								[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
								alSym("->"),
								alSym("i64"),
								[]any{alSym("twice"), []any{alSym("fx+"), alSym("x"), 0}},
							},
							[]any{
								alSym("def"),
								alSym("eqv"),
								[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
								alSym("->"),
								alSym("bool"),
								[]any{alSym("fx="), alSym("x"), alSym("y")},
							},
						},
						[]any{
							alSym("def"),
							alSym("plain"),
							[]any{[]any{alSym("n"), alSym("i64")}},
							alSym("->"),
							alSym("i64"),
							alSym("n"),
						},
					}) &&
					(alAt(mgSv, 0) == 3) &&
					(alAt(mgSv, 1) == 2))
			}()
		},
	)
	r14 := xaoStReport(
		"t11-param-impl-macro-guard",
		mgOk,
		"a parameterized impl keeps the file out of strict mode; its macro-calling member is restored verbatim, defuns=3 rewritten=2",
	)
	parSrc := alCat("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)", " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n", "(def p0 ((x int)) -> int (fx+ x 0))\n", "(def p1 ((y num)) -> num (fx* y 8))\n", "(def p2 ((x i64)) -> i64 (fx* x 8))\n", "(def p3 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n", "(def p4 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n", "(def p5 ((x integer)) -> integer (fxshl x 0))\n")
	parP := xaoParseLisp(parSrc)
	parOk := alAnd(
		alHead(parP),
		func() any {
			return func() any {
				pf := alTail(parP)
				imp := xaoFindImpureDefuns(pf)
				sh := xaoCollectTopShadow(pf, map[any]any{})
				bmap := xaoBuiltinLawNamesMap()
				parOf, parSv, parCr := xaoOptimizeProgramCert(pf, laws, 4, 250)
				seqOf, seqCnt, seqCr := xaoOptProgramSeqLoop(pf, laws, 4, 250, imp, sh, true, bmap, nil, nil, nil, 0, 0, 0)
				return (alEqual(parOf, seqOf) &&
					(alAt(parSv, 0) == alAt(seqCnt, 0)) &&
					(alAt(parSv, 1) == alAt(seqCnt, 1)) &&
					(alAt(parSv, 2) == alAt(seqCnt, 2)) &&
					alEqual(xaoEmitLeanProofText(parCr, laws), xaoEmitLeanProofText(seqCr, laws)) &&
					(alAt(parSv, 0) == 8) &&
					(alAt(parSv, 1) == 5) &&
					(alAt(parSv, 2) == 5) &&
					alEqual(nth(0, parOf), nth(0, pf)) &&
					alEqual(nth(1, parOf), nth(1, pf)) &&
					alEqual(nth(4, parOf), nth(4, pf)) &&
					alEqual(nth(5, parOf), nth(5, pf)) &&
					alEqual(nth(9, parOf), nth(9, pf)))
			}()
		},
	)
	r15 := xaoStReport(
		"t11-traits-v2-int-num-parallel-parity",
		parOk,
		"Traits v2 plus int/num program: pmap-vec AST, count and Lean 4 certificate parity with the sequential path",
	)
	return alAnd(
		r11,
		func() any {
			return alAnd(
				r12,
				func() any {
					return alAnd(r13, func() any { return alAnd(r14, func() any { return r15 }) })
				},
			)
		},
	)
}

// R29 adversarial soundness regressions: quote arity, lambda totality, module/import visibility, case catch-all, and cert float arith.
// !caps: (!io !fs !try)
func xaoStTestR29Soundness(laws any, tmpDir any) any {
	_wext := writeFile(
		xaoPathJoin(tmpDir, "r29ext.aln"),
		"(module r29ext (export pub) (def pub () 1) (def priv () 2))\n",
	)
	okQ2 := xaoStKeptGuarded("r29-quote-2arg-kept", "(def f () (if (quote 1 2) 1 1))", tmpDir, laws)
	okQ0 := xaoStKeptGuarded("r29-quote-0arg-kept", "(def f () (if (quote) 1 1))", tmpDir, laws)
	okLamTot := (xaoTotalExprP(
		[]any{alSym("lambda"), []any{alSym("x")}, alSym("unbound-r29")},
		map[any]any{},
		map[any]any{},
	) == nil)
	okLamVer := (xaoVerifyRewrite(
		[]any{alSym("if"), []any{alSym("lambda"), []any{alSym("x")}, alSym("unbound-r29")}, 1, 1},
		1,
		[]any{
			[]any{
				[]any{alSym("if"), []any{alSym("lambda"), []any{alSym("x")}, alSym("unbound-r29")}, 1, 1},
				1,
				alSym("if-same"),
				alSym("fwd"),
			},
		},
		laws,
	) == nil)
	okModPriv := xaoStKeptGuarded(
		"r29-mod-private-kept",
		"(module m (export a) (def a () 1) (def secret () 2)) (def f () (if m/secret 1 1))",
		tmpDir,
		laws,
	)
	okExtAs := xaoStKeptGuarded(
		"r29-ext-alias-kept",
		"(import r29ext :as em) (def f () (if r29ext/priv 1 1)) (def g () (if r29ext/pub 1 1))",
		tmpDir,
		laws,
	)
	okImpOrd := xaoStKeptGuarded(
		"r29-forward-import-kept",
		"(module m (export a) (def a () 1)) (def f () (if a 1 1)) (import m)",
		tmpDir,
		laws,
	)
	okNoExp := xaoStKeptGuarded(
		"r29-no-export-mod-kept",
		"(module m (def secret () 2)) (import m) (def f () (if secret 1 1))",
		tmpDir,
		laws,
	)
	okCaseNi := alAnd(
		xaoExprMayBeNonIntP(
			[]any{alSym("case"), alSym("x"), []any{1, 5}, []any{alSym("otherwise"), 6}},
			map[any]any{},
			alPut(map[any]any{}, alSym("x"), alSym("fix")),
		),
		func() any {
			return (!(alTruthy(xaoExprMayBeNonIntP(
				[]any{alSym("case"), alSym("x"), []any{1, 5}, []any{true, 6}},
				map[any]any{},
				alPut(map[any]any{}, alSym("x"), alSym("fix")),
			))))
		},
	)
	okCertFl := ((xaoCertInferPred(
			[]any{alSym("+"), alSym("a"), alSym("b")},
			alPut(alPut(map[any]any{}, alSym("a"), alSym("total")), alSym("b"), alSym("total")),
			map[any]any{},
		) == nil) &&
		alEq(xaoCertInferPred(
			[]any{alSym("+"), alSym("a"), alSym("b")},
			alPut(alPut(map[any]any{}, alSym("a"), alSym("int")), alSym("b"), alSym("int")),
			map[any]any{},
		), alSym("int")) &&
		alEq(xaoCertInferPred(
			[]any{alSym("+"), alSym("a"), alSym("b")},
			alPut(alPut(map[any]any{}, alSym("a"), alSym("tint")), alSym("b"), alSym("tint")),
			map[any]any{},
		), alSym("tint")))
	okExtra := xaoStReport(
		"r29-totality-case-cert-guards",
		alAnd(
			okLamTot,
			func() any {
				return alAnd(okLamVer, func() any { return alAnd(okCaseNi, func() any { return okCertFl }) })
			},
		),
		"lambda totality/verifier, case otherwise vs t non-int, and cert float + guard verified",
	)
	return alAnd(
		okQ2,
		func() any {
			return alAnd(
				okQ0,
				func() any {
					return alAnd(
						okModPriv,
						func() any {
							return alAnd(
								okExtAs,
								func() any {
									return alAnd(okImpOrd, func() any { return alAnd(okNoExp, func() any { return okExtra }) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Builds d nested `(module m ... (def f (x) x) ...)` source text iteratively.
// local
func xaoStNestedModSrc(d int64, i int64, open []string, close_2 []string) string {
	if (i >= d) {
		return alCat(stringJoin(open, ""), "(def f (x) x)", stringJoin(close_2, ""))
	} else {
		return xaoStNestedModSrc(d, alWrap((i + 1)), alCons("(module m ", open), alCons(")", close_2))
	}
}

// Builds a d-deep nested `(+ (+ ... x 0.0) ...)` expression iteratively for O(1)-stack e-graph/codec verification.
// local
func xaoStDeepFloatExpr(d int64, acc any) any {
	if (d <= 0) {
		return acc
	} else {
		return xaoStDeepFloatExpr(alWrap((d - 1)), []any{alSym("+"), acc, []any{alSym("%f64"), "0.0"}})
	}
}

// Regressions for O(D^3) nested-module DoS guard and O(1)-stack xao-add-expr / float-wrapper codec on 50k-deep expressions.
// local
// !caps: (!io !fs-ro !try)
func xaoStNestedModAndDeepAdd(laws any, tmpDir any) bool {
	msrc := xaoStNestedModSrc(1000, 0, nil, nil)
	mpr := xaoParseProgramRaw(msrc)
	mforms := func() any { if alTruthy(alHead(mpr)) { return alTail(mpr) }; return nil }()
	t0 := sysTimeNs()
	mres := xaoMgResolve(mforms, tmpDir, nil)
	mok := alAnd(
		alHead(mpr),
		func() any {
			return alAnd(
				xaoModDepthExceededP(mforms),
				func() any {
					return alAnd(
						alAt(mres, 1),
						func() any {
							return func() any {
								of, sv, _ := xaoOptimizeProgramGuardedRes(mforms, laws, 4, 250, nil, mres)
								return ((alAt(sv, 0) == 1) && (alAt(sv, 1) == 0) && (!(of == nil)))
							}()
						},
					)
				},
			)
		},
	)
	mMs := xaoMsSince(t0)
	dexpr := xaoStDeepFloatExpr(50000, alSym("x"))
	dec := xaoFlDecM(dexpr, 0)
	enc := xaoEncCore(dec)
	dok := func() any {
		rn, eg := xaoAddExpr(dexpr, xaoEgEmpty(), map[any]any{}, map[any]any{})
		return ((rn >= 0) && (xaoEgNext(eg) > 50000) && pairp(enc))
	}()
	ok := alAnd(mok, func() any { return alAnd((mMs < 2000), func() any { return dok }) })
	print(alCat("  [", func() any { if alTruthy(ok) { return "PASS" }; return "FAIL" }(), "] hostile-nested-module-1k-and-deep-50k-add-expr (mod_ms=", alStr(mMs), ")"))
	return ok
}

// Execute the full internal optimizer self-test suite inside a pre-validated private scratch directory. The Lean chain
// (rule module build plus the kernel checks of three precomputed certificates) runs in the background while the
// in-process tests run, and its checks are reported after them.
// !caps: (!io !fs !exec !actors !try)
func xaoRunSelfTestIn(tmpDir any) any {
	t0 := sysTimeNs()
	laws := xaoBuiltinLaws()
	certs := xaoStKernelCerts(laws, tmpDir)
	chain := xaoStStartLeanChain(tmpDir, certs)
	allOk := xaoAllPass(
		xaoStCheckProg(
			"greedy-trap-factor",
			"(def f ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{
						[]any{alSym("a"), alSym("i64")},
						[]any{alSym("b"), alSym("i64")},
						[]any{alSym("c"), alSym("i64")},
					},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("*"), alSym("a"), []any{alSym("+"), alSym("b"), alSym("c")}},
				},
			},
			laws,
		),
		xaoStCheckProg(
			"greedy-trap-cancel-r",
			"(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("x"),
				},
			},
			laws,
		),
		xaoStCheckProg(
			"greedy-trap-cancel-comm",
			"(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) x))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					alSym("y"),
				},
			},
			laws,
		),
		xaoStOptList(
			[]any{
				[]any{
					"strength-reduce-8",
					[]any{alSym("fx*"), alSym("x"), 8},
					[]any{alSym("fxshl"), alSym("x"), 3},
				},
				[]any{
					"strength-reduce-4-l",
					[]any{alSym("fx*"), 4, alSym("x")},
					[]any{alSym("fxshl"), alSym("x"), 2},
				},
				[]any{
					"dead-branch-same",
					[]any{
						alSym("let"),
						[]any{[]any{alSym("c"), 1}},
						[]any{
							alSym("if"),
							alSym("c"),
							[]any{alSym("+"), alSym("a"), alSym("b")},
							[]any{alSym("+"), alSym("a"), alSym("b")},
						},
					},
					[]any{alSym("let"), []any{[]any{alSym("c"), 1}}, []any{alSym("+"), alSym("a"), alSym("b")}},
				},
			},
			laws,
		),
		xaoStCheckOpt(
			"dead-branch-const",
			[]any{alSym("if"), true, 1, []any{alSym("if"), nil, 2, 3}},
			1,
			laws,
		),
		xaoStCheckProg(
			"keep-reverse-copies",
			"(def f (a b) (reverse (reverse (list a b))))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{alSym("a"), alSym("b")},
					[]any{alSym("reverse"), []any{alSym("reverse"), []any{alSym("list"), alSym("a"), alSym("b")}}},
				},
			},
			laws,
		),
		xaoStKept(
			"stream-fusion-car-cons-typed-any-kept",
			[]any{alSym("car"), []any{alSym("cons"), []any{alSym("append"), nil, alSym("xs")}, alSym("ys")}},
			laws,
		),
		xaoStCheckOpt(
			"const-fold-fx",
			[]any{alSym("fx+"), []any{alSym("fx*"), 3, 4}, []any{alSym("fx-"), 10, 5}},
			17,
			laws,
		),
		xaoStKeptList(
			[]any{
				alCons("side-effect-mul-zero", []any{alSym("*"), []any{alSym("print"), 1}, 0}),
				alCons("side-effect-if-same", []any{alSym("if"), []any{alSym("print"), 1}, alSym("a"), alSym("a")}),
				alCons("side-effect-distrib", []any{
					alSym("+"),
					[]any{alSym("*"), []any{alSym("print"), 1}, alSym("b")},
					[]any{alSym("*"), []any{alSym("print"), 1}, alSym("c")},
				}),
			},
			laws,
		),
		xaoStTestCustomLaws(laws, tmpDir),
		xaoStTestTampered(laws),
		xaoStE2eParity(laws, tmpDir),
		xaoStTestSoundness(laws),
		xaoStTestEmitLeanProof(laws),
		xaoStTestSprint234(laws),
		xaoStTestParallelParity(laws),
		xaoStCheckProg(
			"par-let-no-ast-corrupt",
			"(def f () (par-let ((car (cons 1 2))) (let ((y 1)) y)))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					nil,
					[]any{
						alSym("par-let"),
						[]any{[]any{alSym("car"), []any{alSym("cons"), 1, 2}}},
						[]any{alSym("let"), []any{[]any{alSym("y"), 1}}, alSym("y")},
					},
				},
			},
			laws,
		),
		xaoStCheckProg(
			"par-let-shadow-intvar",
			"(def f ((x i64)) -> i64 (par-let ((x \"str\")) (+ x 0)))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("par-let"), []any{[]any{alSym("x"), "str"}}, []any{alSym("+"), alSym("x"), 0}},
				},
			},
			laws,
		),
		xaoStCheckProg(
			"par-let-shadow-plus",
			"(def f () (par-let ((+ (lambda (a b) 99))) (+ 1 2)))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					nil,
					[]any{
						alSym("par-let"),
						[]any{[]any{alSym("+"), []any{alSym("lambda"), []any{alSym("a"), alSym("b")}, 99}}},
						[]any{alSym("+"), 1, 2},
					},
				},
			},
			laws,
		),
		xaoStCheckProg(
			"future-opt-preserve",
			"(def f ((x i64)) -> i64 (let ((a (future (/ 1 0))) (b (future (fx+ x 0)))) (force b)))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("a"), []any{alSym("future"), []any{alSym("/"), 1, 0}}},
							[]any{alSym("b"), []any{alSym("future"), alSym("x")}},
						},
						[]any{alSym("force"), alSym("b")},
					},
				},
			},
			laws,
		),
		xaoStTestFloatLiterals(laws),
		xaoStTestReaderParity(laws),
		xaoStTestEncoding(laws),
		xaoStCheckProg(
			"thread-last-opt-preserve",
			"(def f ((x i64)) -> i64 (->> x (+ 1) (* 2)))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					alSym("->"),
					alSym("i64"),
					[]any{alSym("->>"), alSym("x"), []any{alSym("+"), 1}, []any{alSym("*"), 2}},
				},
			},
			laws,
		),
		xaoStCheckProg(
			"thread-last-nested-opaque",
			"(def f ((x int)) (+ 1 (->> x (+ 2 0)))) (def g ((x int)) (+ 1 (->> 5 (- x 0))))",
			[]any{
				[]any{
					alSym("def"),
					alSym("f"),
					[]any{[]any{alSym("x"), alSym("int")}},
					[]any{alSym("+"), 1, []any{alSym("->>"), alSym("x"), []any{alSym("+"), 2, 0}}},
				},
				[]any{
					alSym("def"),
					alSym("g"),
					[]any{[]any{alSym("x"), alSym("int")}},
					[]any{alSym("+"), 1, []any{alSym("->>"), 5, []any{alSym("-"), alSym("x"), 0}}},
				},
			},
			laws,
		),
		xaoStCheckProg(
			"setq-in-quote-clause-kept",
			"(def s1 ((x i64) (k symbol)) (case k (quote (setq x \"boom\") (+ x 0)) (else 0))) (def s2 ((x i64)) (let ((quote (setq x \"boom\"))) (+ x 0))) (def s3 ((x i64)) (cond (quote (setq x \"boom\") (+ x 0)) (t 0))) (def s4 ((x i64) (k symbol)) (match k (quote (setq x \"boom\") (+ x 0))))",
			[]any{
				[]any{
					alSym("def"),
					alSym("s1"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("k"), alSym("symbol")}},
					[]any{
						alSym("case"),
						alSym("k"),
						[]any{
							alSym("quote"),
							[]any{alSym("setq"), alSym("x"), "boom"},
							[]any{alSym("+"), alSym("x"), 0},
						},
						[]any{alSym("else"), 0},
					},
				},
				[]any{
					alSym("def"),
					alSym("s2"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("quote"), []any{alSym("setq"), alSym("x"), "boom"}}},
						[]any{alSym("+"), alSym("x"), 0},
					},
				},
				[]any{
					alSym("def"),
					alSym("s3"),
					[]any{[]any{alSym("x"), alSym("i64")}},
					[]any{
						alSym("cond"),
						[]any{
							alSym("quote"),
							[]any{alSym("setq"), alSym("x"), "boom"},
							[]any{alSym("+"), alSym("x"), 0},
						},
						[]any{true, 0},
					},
				},
				[]any{
					alSym("def"),
					alSym("s4"),
					[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("k"), alSym("symbol")}},
					[]any{
						alSym("match"),
						alSym("k"),
						[]any{
							alSym("quote"),
							[]any{alSym("setq"), alSym("x"), "boom"},
							[]any{alSym("+"), alSym("x"), 0},
						},
					},
				},
			},
			laws,
		),
		xaoStTestMacroGuardAndLaws(laws),
		xaoStTestR5R4Soundness(laws, tmpDir),
		xaoStTestW2c(laws, tmpDir),
		xaoStTestN07ImportSoundness(laws, tmpDir),
		xaoStTestR16ImportCache(tmpDir),
		xaoStTestT7(laws, tmpDir),
		xaoStTestSyntaxSlots(laws, tmpDir),
		xaoStTestMacroGuard2(laws, tmpDir),
		xaoStTestRedteamFixes(laws, tmpDir),
		xaoStTestR2Fixes(laws, tmpDir),
		xaoStTestR3Root(laws, tmpDir, certs),
		xaoStTestOptE2e(laws, tmpDir),
		xaoStTestOptE2eLean(laws, tmpDir, certs),
		xaoStTestW8Fixes(laws, tmpDir),
		xaoStTestT9a(laws, tmpDir),
		xaoStTestT9b(laws, tmpDir, certs),
		xaoStTestT9c(laws, tmpDir),
		xaoStTestT11(laws, tmpDir),
		xaoStTestR29Soundness(laws, tmpDir),
		func() any {
			badVer := xaoVerifyOneStepCtx(
				[]any{alSym("->>"), 5, []any{alSym("-"), alSym("x"), 0}},
				[]any{alSym("->>"), 5, alSym("x")},
				"sub_zero_r",
				0,
				xaoBuildLawMap(laws),
				map[any]any{},
				map[any]any{},
				alPut(map[any]any{}, alSym("x"), true),
			)
			print(alCat("  [", func() any { if (badVer == nil) { return "PASS" }; return "FAIL" }(), "] thread-last-verify-reject"))
			return (badVer == nil)
		}(),
		alAnd(
			xaoStCheckProg(
				"equal-nontotal-depth-trap-preserved",
				"(def f (a b) (if (equal a b) 1 1))\n",
				[]any{
					[]any{
						alSym("def"),
						alSym("f"),
						[]any{alSym("a"), alSym("b")},
						[]any{alSym("if"), []any{alSym("equal"), alSym("a"), alSym("b")}, 1, 1},
					},
				},
				laws,
			),
			func() any {
				return xaoStCheckProg(
					"eq-still-total-if-same",
					"(def f (a b) (if (eq a b) 1 1))\n",
					[]any{[]any{alSym("def"), alSym("f"), []any{alSym("a"), alSym("b")}, 1}},
					laws,
				)
			},
		),
		xaoStTestT12(laws, tmpDir),
		xaoStTestT15(laws),
		xaoStTestT18(laws),
		xaoStTestT18b(laws),
		xaoStTestT21(laws),
		xaoStTestT21a(laws),
		xaoStDeepAndWideAst(laws),
		xaoStNestedModAndDeepAdd(laws, tmpDir),
		func() any {
			symTgt := alCat(tmpDir, "/opt_sym_tgt.txt")
			symOut := alCat(tmpDir, "/opt_sym.out")
			elA := alCat(tmpDir, "/opt_eloop_a.aln")
			elB := alCat(tmpDir, "/opt_eloop_b.aln")
			ff := alCat(tmpDir, "/opt_fifo.aln")
			_w := writeFile(symTgt, "KEEP")
			_l := sysExec([]any{"/bin/ln", "-s", symTgt, symOut}, "")
			_la := sysExec([]any{"/bin/ln", "-s", elB, elA}, "")
			_lb := sysExec([]any{"/bin/ln", "-s", elA, elB}, "")
			mkf := sysExec([]any{"/usr/bin/mkfifo", ff}, "")
			eSym := xaoValidateOutPath("--out", symOut)
			eDir := xaoValidateOutPath("--out", tmpDir)
			eOk := xaoValidateOutPath("--out", alCat(tmpDir, "/opt_ok.aln"))
			pDdBad := xaoParseArgsLoop([]any{"--file", symTgt, "--", "--bogus"}, xaoDefaultOpts())
			pDdOk := xaoParseArgsLoop([]any{"--file", symTgt, "--"}, xaoDefaultOpts())
			outOk := ((!(eSym == nil)) &&
				(!(eDir == nil)) &&
				(eOk == nil) &&
				(!alTruthy(xaoModFileP(elA))) &&
				(!alTruthy(xaoModFileP("/dev/null"))) &&
				((!(alHead(mkf) == 0)) || (!alTruthy(xaoModFileP(ff)))) &&
				(alHead(pDdBad) == nil) &&
				(!(alHead(pDdOk) == nil)) &&
				alEqual(readFile(symTgt), "KEEP"))
			print(alCat("  [", func() any { if alTruthy(outOk) { return "PASS" }; return "FAIL" }(), "] cli-out-symlink-eloop-fifo-and-dashdash-guard"))
			return outOk
		}(),
		xaoStFinishLeanChain(chain, certs),
	)
	ms := xaoFormatMs((sysTimeNs() - t0))
	print(alCat("SELF-TEST ", func() any { if alTruthy(allOk) { return "ALL PASSED" }; return "FAILED" }(), " in ", ms, " ms"))
	if alTruthy(allOk) {
		return 0
	} else {
		return 1
	}
}

// --self-test-in is a hidden entry for the --self-test parent but is reachable by users, and the suite writes fixed file
// names into <dir>. Refuse unless <dir> is a real directory (not a symlink, no trailing-slash trick), owned by the
// invoking user, mode 0700 and empty; fail closed if the checking tools are unavailable. Contents are removed afterwards.
// !caps: !exec
func xaoSelfTestDirOkP(dir string) bool {
	return (stringp(dir) &&
		(alLen(dir) > 0) &&
		(alHead(sysExec(
			[]any{
				"/bin/sh",
				"-c",
				"d=$1; case $d in */) exit 1;; esac; [ ! -L \"$d\" ] && [ -d \"$d\" ] && [ \"$(/usr/bin/stat -c '%u %a' -- \"$d\")\" = \"$(/usr/bin/id -u) 700\" ] && [ -z \"$(/bin/ls -A -- \"$d\")\" ]",
				"_",
				dir,
			},
			"",
		)) == 0))
}

// Build an n-deep nested expression wrapping leaf with open/close fragments (O(N), O(1) stack).
// local
func xaoStNestSrc(open string, leaf string, close_2 string, n int64, acc []string) string {
	if (n <= 0) {
		return alCat(stringJoin(acc, ""), leaf, stringJoin(xaoStRepList(close_2, alLen(acc), nil), ""))
	} else {
		return xaoStNestSrc(open, leaf, close_2, alWrap((n - 1)), alCons(open, acc))
	}
}

// Build a list of n copies of s (O(1) stack).
// local
func xaoStRepList(s string, n int64, acc []string) []string {
	if (n <= 0) {
		return acc
	} else {
		return xaoStRepList(s, alWrap((n - 1)), alCons(s, acc))
	}
}

// Verify hostile deep (20k add/match/let) and wide (100k args) ASTs optimize without stack overflow.
// local
// !caps: !io
func xaoStDeepAndWideAst(laws any) bool {
	sAdd := alCat("(def f ((x i64)) -> i64 ", xaoStNestSrc("(+ x ", "0", ")", 20000, nil), ")\n")
	sWide := alCat("(def f () -> i64 (+ ", stringJoin(xaoStRepList("1", 100000, nil), " "), "))\n")
	sMatch := alCat("(def f ((x i64)) -> i64 ", xaoStNestSrc("(match x (_ ", "x", "))", 20000, nil), ")\n")
	sLet := alCat("(def f ((x i64)) -> i64 ", xaoStNestSrc("(let ((y x)) ", "y", ")", 20000, nil), ")\n")
	sWlist := alCat("(def f ((x i64)) (list ", stringJoin(xaoStRepList("(fx+ x 0)", 600, nil), " "), "))\n")
	ok1 := func() any {
		r := xaoParseProgramRaw(sAdd)
		return alAnd(
			alHead(r),
			func() any {
				return func() any {
					of, _, _ := xaoOptimizeProgramCertWithShadowExTl(
					alTail(r),
					laws,
					4,
					250,
					nil,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					true,
				)
					return pairp(of)
				}()
			},
		)
	}()
	ok2 := func() any {
		r := xaoParseProgramRaw(sWide)
		return alAnd(
			alHead(r),
			func() any {
				return func() any {
					of, _, _ := xaoOptimizeProgramCertWithShadowExTl(
					alTail(r),
					laws,
					4,
					250,
					nil,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					true,
				)
					return pairp(of)
				}()
			},
		)
	}()
	ok3 := func() any {
		r := xaoParseProgramRaw(sMatch)
		return alAnd(
			alHead(r),
			func() any {
				return func() any {
					of, _, _ := xaoOptimizeProgramCertWithShadowExTl(
					alTail(r),
					laws,
					4,
					250,
					nil,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					true,
				)
					return pairp(of)
				}()
			},
		)
	}()
	ok4 := func() any {
		r := xaoParseProgramRaw(sLet)
		return alAnd(
			alHead(r),
			func() any {
				return func() any {
					of, _, _ := xaoOptimizeProgramCertWithShadowExTl(
					alTail(r),
					laws,
					4,
					250,
					nil,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					true,
				)
					return pairp(of)
				}()
			},
		)
	}()
	ok5 := func() any {
		r := xaoParseProgramRaw(sWlist)
		return alAnd(
			alHead(r),
			func() any {
				return func() any {
					of, sv, _ := xaoOptimizeProgramCertWithShadowExTl(
					alTail(r),
					laws,
					4,
					250,
					nil,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					true,
				)
					return (pairp(of) &&
						(alAt(sv, 1) == 1) &&
						(alAt(sv, 2) == 1) &&
						(!(alTruthy(xaoStrContainsP(formatSexp(alHead(of)), "fx+")))))
				}()
			},
		)
	}()
	ok6 := func() any {
		lm := xaoBuildLawMap(laws)
		return (xaoVstepMatch(
			alSym("match"),
			[]any{alSym("match"), alSym("x"), []any{0, alSym("a")}},
			[]any{alSym("match"), alSym("x"), []any{0, []any{alSym("fx+"), alSym("a"), 0}}},
			alSym("fxadd-zero-r"),
			alSym("fwd"),
			lm,
			nil,
			map[any]any{},
			map[any]any{},
			nil,
		) == nil)
	}()
	ok := alAnd(
		ok1,
		func() any {
			return alAnd(
				ok2,
				func() any {
					return alAnd(
						ok3,
						func() any {
							return alAnd(ok4, func() any { return alAnd(ok5, func() any { return ok6 }) })
						},
					)
				},
			)
		},
	)
	print(alCat("  [", func() any { if alTruthy(ok) { return "PASS" }; return "FAIL" }(), "] hostile-deep-20k-and-wide-100k-no-stack-overflow"))
	return ok
}

// Validate the scratch directory passed to --self-test-in, run the suite, and delete all scratch contents.
// !caps: (!io !fs !exec !actors !try)
func xaoRunSelfTestInGuarded(dir string) int64 {
	if alTruthy(xaoSelfTestDirOkP(dir)) {
		rc := xaoRunSelfTestIn(dir)
		cl := sysExec([]any{"/usr/bin/find", dir, "-mindepth", "1", "-delete"}, "")
		return rc
	} else {
		return xaoErr("--self-test-in requires a fresh empty directory owned by you with mode 0700 (and not a symlink); use --self-test")
	}
}

// Spawn an isolated child --self-test-in process with a private mktemp -d directory and always clean up.
// !caps: (!io !fs !exec)
func xaoRunSelfTest() int64 {
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"umask 077 && exec /usr/bin/mktemp -d \"$1\"",
			"_",
			"/tmp/alien-opt-test.XXXXXXXX",
		},
		"",
	)
	out := nth(1, ex)
	if ((!(alHead(ex) == 0)) || (alLen(out) == 0)) {
		return xaoErr("could not create private optimizer self-test directory")
	} else {
		tmpDir := func() any { if (alAt(out, -1) == 10) { return alSub(out, 0, alWrap((alLen(out) - 1))) }; return out }()
		child := sysExec([]any{"/proc/self/exe", "--self-test-in", tmpDir}, "")
		cleanup := sysExec([]any{"/usr/bin/rm", "-rf", "--", tmpDir}, "")
		if stringp(nth(1, child)) {
			xaoWriteStdout(nth(1, child))
		}
		if (stringp(nth(2, child)) && (alLen(nth(2, child)) > 0)) {
			xaoWriteStderr(nth(2, child))
		}
		if (!(alHead(cleanup) == 0)) {
			return xaoErr("could not remove private optimizer self-test directory")
		} else if (alHead(child) == 0) {
			return 0
		} else {
			return xaoErr(alCat("optimizer self-test failed (child exit ", alStr(alHead(child)), ")"))
		}
	}
}

