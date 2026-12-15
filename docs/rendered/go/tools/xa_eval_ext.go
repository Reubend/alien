// [Alien pure view (go) | 9 fns, 0 structs | 4 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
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

// Format a user-facing CLI flag name for an alien-eval mode symbol.
// local
func xaeModeFlag(m any) string {
	if alEq(m, alSym("self-test")) {
		return "--self-test"
	} else if alEq(m, alSym("eval-file")) {
		return "--eval-file"
	} else if alEq(m, alSym("eval-expr")) {
		return "--eval"
	} else if alEq(m, alSym("dist-node2")) {
		return "--dist-node2"
	} else {
		return ""
	}
}

// Reject conflicting or repeated mode flags, otherwise continue parsing with `new-mode`.
// local
func xaeCliSetMode(cur any, newMode any) any {
	if (cur == nil) {
		return nil
	} else {
		return []any{
			alSym("err"),
			alCat("Conflicting mode flags: ", xaeModeFlag(cur), " and ", xaeModeFlag(newMode)),
		}
	}
}

// Reject CLI options that the selected mode cannot honor so flags are never silently dropped.
// local
func xaeCliModeErr(cfg any) any {
	mode := alAt(cfg, 0)
	callFn := alAt(cfg, 2)
	argsStr := alAt(cfg, 3)
	rawFlag := alAt(cfg, 4)
	contracts := alAt(cfg, 7)
	if ((mode == nil) || alEq(mode, alSym("err")) || alEq(mode, alSym("help"))) {
		return nil
	} else if ((!(callFn == nil)) && (!(alEq(mode, alSym("eval-file"))))) {
		return alCat("--call cannot be combined with ", xaeModeFlag(mode))
	} else if ((!(argsStr == nil)) && (!(alEq(mode, alSym("eval-file"))))) {
		return alCat("--args cannot be combined with ", xaeModeFlag(mode))
	} else if ((!(argsStr == nil)) && (callFn == nil)) {
		return "--args requires --call <fn>"
	} else if ((alEq(mode, alSym("self-test")) || alEq(mode, alSym("dist-node2"))) &&
		(alTruthy(rawFlag) || alTruthy(contracts))) {
		return alCat(func() any { if alTruthy(rawFlag) { return "--raw" }; return "--check-contracts" }(), " cannot be combined with ", xaeModeFlag(mode))
	} else {
		return nil
	}
}

// Parse flags once so a path or argument that spells --check-contracts stays data.
func xaeCliParse(argv XaeStrList, mode any, evalFile any, callFn any, argsStr any, rawFlag bool, evalExpr any, distArgs any, contracts bool) []any {
	if (argv == nil) {
		cfg := []any{mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, contracts}
		merr := xaeCliModeErr(cfg)
		if (merr == nil) {
			return cfg
		} else {
			return []any{alSym("err"), merr}
		}
	} else {
		a := alHead(argv)
		rem := alTail(argv)
		if alEqual(a, "--") {
			cfg := []any{mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, contracts}
			merr := xaeCliModeErr(cfg)
			if (merr == nil) {
				return cfg
			} else {
				return []any{alSym("err"), merr}
			}
		} else if (alEqual(a, "--gc-size") || alEqual(a, "--gc-thresh")) {
			if pairp(rem) {
				return xaeCliParse(
					alTail(rem),
					mode,
					evalFile,
					callFn,
					argsStr,
					rawFlag,
					evalExpr,
					distArgs,
					contracts,
				)
			} else {
				return []any{alSym("err"), alCat("Missing value for ", a)}
			}
		} else if (alEqual(a, "--gc-stats") || alEqual(a, "--profile")) {
			return xaeCliParse(rem, mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, contracts)
		} else if alEqual(a, "--check-contracts") {
			return xaeCliParse(rem, mode, evalFile, callFn, argsStr, rawFlag, evalExpr, distArgs, true)
		} else if (alEqual(a, "--help") || alEqual(a, "-h")) {
			return []any{alSym("help")}
		} else if alEqual(a, "--self-test") {
			ce := xaeCliSetMode(mode, alSym("self-test"))
			if (ce == nil) {
				return xaeCliParse(
					rem,
					alSym("self-test"),
					evalFile,
					callFn,
					argsStr,
					rawFlag,
					evalExpr,
					distArgs,
					contracts,
				)
			} else {
				return ce
			}
		} else if alEqual(a, "--raw") {
			return xaeCliParse(rem, mode, evalFile, callFn, argsStr, true, evalExpr, distArgs, contracts)
		} else if alEqual(a, "--eval-file") {
			ce := xaeCliSetMode(mode, alSym("eval-file"))
			if (!(ce == nil)) {
				return ce
			} else if pairp(rem) {
				return xaeCliParse(
					alTail(rem),
					alSym("eval-file"),
					alHead(rem),
					callFn,
					argsStr,
					rawFlag,
					evalExpr,
					distArgs,
					contracts,
				)
			} else {
				return []any{alSym("err"), "Missing path for --eval-file"}
			}
		} else if alEqual(a, "--call") {
			if pairp(rem) {
				return xaeCliParse(
					alTail(rem),
					mode,
					evalFile,
					alHead(rem),
					argsStr,
					rawFlag,
					evalExpr,
					distArgs,
					contracts,
				)
			} else {
				return []any{alSym("err"), "Missing fn for --call"}
			}
		} else if alEqual(a, "--args") {
			if pairp(rem) {
				return xaeCliParse(
					alTail(rem),
					mode,
					evalFile,
					callFn,
					alHead(rem),
					rawFlag,
					evalExpr,
					distArgs,
					contracts,
				)
			} else {
				return []any{alSym("err"), "Missing sexp for --args"}
			}
		} else if alEqual(a, "--eval") {
			ce := xaeCliSetMode(mode, alSym("eval-expr"))
			if (!(ce == nil)) {
				return ce
			} else if pairp(rem) {
				return xaeCliParse(
					alTail(rem),
					alSym("eval-expr"),
					evalFile,
					callFn,
					argsStr,
					rawFlag,
					alHead(rem),
					distArgs,
					contracts,
				)
			} else {
				return []any{alSym("err"), "Missing expr for --eval"}
			}
		} else if alEqual(a, "--dist-node2") {
			ce := xaeCliSetMode(mode, alSym("dist-node2"))
			if (!(ce == nil)) {
				return ce
			} else if (pairp(rem) && pairp(alTail(rem)) && pairp(alTail(alTail(rem)))) {
				return xaeCliParse(
					alTail(alTail(alTail(rem))),
					alSym("dist-node2"),
					evalFile,
					callFn,
					argsStr,
					rawFlag,
					evalExpr,
					[]any{alHead(rem), alHead(alTail(rem)), nth(2, rem)},
					contracts,
				)
			} else {
				return []any{alSym("err"), "Missing args for --dist-node2"}
			}
		} else {
			return []any{alSym("err"), alCat("Unknown CLI option: ", a)}
		}
	}
}

// Prints an evaluation result either raw (for strings under --raw) or formatted via xae-format-sexp.
// !caps: !io
func xaePrintResult(val any, rawFlag any) any {
	if (alTruthy(rawFlag) && stringp(val)) {
		return print(val)
	} else {
		return print(xaeFormatSexp(val))
	}
}

// Loads and evaluates a regular source file from disk, optionally invoking --call with parsed --args, and returns a process exit code.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeCliEvalFile(path any, callFn any, argsStr any, rawFlag any, contracts bool) any {
	stR := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	if (!(vecp(stR) && alEq(alAt(stR, 0), alSym("ok")))) {
		print("Error: cannot read file:", path)
		return 1
	} else {
		st := alAt(stR, 1)
		if (st == nil) {
			print("Error: file not found:", path)
			return 1
		} else if (alTruthy(nth(3, st)) || (!((nth(2, st) & 61440) == 32768))) {
			print("Error: cannot read file:", path)
			return 1
		} else {
			rd := xaTry(
				func() any {
					return readFile(path)
				},
			)
			if (!(vecp(rd) && alEq(alAt(rd, 0), alSym("ok")))) {
				print("Error: cannot read file:", path)
				return 1
			} else {
				src := alAt(rd, 1)
				env := alPut(func() any { if alTruthy(contracts) { return xaeMakeEnvCt() }; return xaeMakeEnv() }(), 17, alSym("check-maps"))
				loadOk, loadVal, env1 := xaeTryRunEx(src, env)
				if (!alTruthy(loadOk)) {
					print("LispError:", loadVal)
					return 1
				} else if (callFn == nil) {
					xaePrintResult(loadVal, rawFlag)
					return 0
				} else if alHas(xaeGenvBindings(env1), alSym("xa-cli-main")) {
					callR := xaeTryCall(env1, "xa-cli-main", nil)
					if (!alTruthy(alHead(callR))) {
						print("LispError:", alTail(callR))
						return 1
					} else {
						v := alTail(callR)
						if alTruthy(fixnump(v)) {
							return (v & 255)
						} else {
							return 0
						}
					}
				} else {
					parsedA := func() any { if (argsStr == nil) { return alCons(true, nil) }; return xaeTryParseArgs(argsStr) }()
					if (!alTruthy(alHead(parsedA))) {
						print("LispError:", alTail(parsedA))
						return 1
					} else {
						callR := xaeTryCall(env1, callFn, alTail(parsedA))
						if (!alTruthy(alHead(callR))) {
							print("LispError:", alTail(callR))
							return 1
						} else {
							xaePrintResult(alTail(callR), rawFlag)
							return 0
						}
					}
				}
			}
		}
	}
}

// Evaluates an inline --eval expression string (honoring --check-contracts and --raw) and returns a process exit code.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeCliEvalExpr(src any, rawFlag any, contracts bool) any {
	env := alPut(func() any { if alTruthy(contracts) { return xaeMakeEnvCt() }; return xaeMakeEnv() }(), 17, alSym("check-maps"))
	r := xaeTryRun(src, env)
	if alTruthy(alHead(r)) {
		xaePrintResult(alTail(r), rawFlag)
		return 0
	} else {
		print("LispError:", alTail(r))
		return 1
	}
}

// Returns the canonical CLI usage line for alien-eval.
func xaeUsageLine() string {
	return "Usage: alien-eval --self-test | --eval-file <path> [--call <fn>] [--args <sexp>] [--raw] [--check-contracts] | --eval <expr> [--raw] [--check-contracts] | --help"
}

// Standalone CLI entry point for alien-eval dispatching self-test, file/expr evaluation, distributed test worker, and help.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaCliMain() any {
	cfg := xaeCliParse(alTail(sysArgv()), nil, nil, nil, nil, nil, nil, nil, nil)
	mode := alAt(cfg, 0)
	if alEq(mode, alSym("self-test")) {
		return xaeRunSelfTest()
	} else if alEq(mode, alSym("eval-file")) {
		return xaeCliEvalFile(alAt(cfg, 1), alAt(cfg, 2), alAt(cfg, 3), alAt(cfg, 4), alAt(cfg, 7))
	} else if alEq(mode, alSym("eval-expr")) {
		return xaeCliEvalExpr(alAt(cfg, 5), alAt(cfg, 4), alAt(cfg, 7))
	} else if alEq(mode, alSym("dist-node2")) {
		da := alAt(cfg, 6)
		return xaeRunDistNode2(nth(0, da), nth(1, da), nth(2, da))
	} else if alEq(mode, alSym("err")) {
		print("Error:", alAt(cfg, 1))
		return 1
	} else if alEq(mode, alSym("help")) {
		print(xaeUsageLine())
		return 0
	} else {
		print(xaeUsageLine())
		return 1
	}
}

