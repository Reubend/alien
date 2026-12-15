// [Alien pure view (go) | 7 fns, 0 structs | 4 effectful]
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

// Prints `alien-air-eval` CLI usage and supported flags to stdout and returns exit code 0.
// !caps: !io
func xairePrintHelp() int64 {
	print("Usage: alien-air-eval [OPTIONS]")
	print("  --self-test           Run built-in AIR-H + AIR-L + fact-check self-test suite")
	print("  --file <path>         Load AIR module from file")
	print("  --eval '<air-mod>'    Load AIR module from string")
	print("  --call <fn>           Entry function (default: xa_main or main)")
	print("  --args '(<arg> ...)'  Optional ALIEN literal args")
	print("  --check-facts         Assert dynamic facts (§4.2) at defs, h.refine & params")
	print("  --fuel <N>            Execution fuel limit (default: 10000000)")
	print("  --expect-trap <KIND>  Exit 0 when execution traps with KIND")
	print("  --help, -h            Show this help message")
	return 0
}

// Constructs the default CLI option map (including the default 10,000,000 fuel limit).
func xaireDefaultCfg() XaaeStrMap {
	m := map[any]any{}
	m_2 := alPut(m, "self-test", nil)
	m_3 := alPut(m_2, "file", nil)
	m_4 := alPut(m_3, "eval", nil)
	m_5 := alPut(m_4, "call", nil)
	m_6 := alPut(m_5, "args", nil)
	m_7 := alPut(m_6, "check-facts", nil)
	m_8 := alPut(m_7, "fuel", 10000000)
	m_9 := alPut(m_8, "expect-trap", nil)
	m_10 := alPut(m_9, "help", nil)
	return m_10
}

// Tail-recursively parses CLI flags (`--self-test`, `--file`, `--eval`, `--call`, `--args`,
// `--check-facts`, `--fuel`, `--expect-trap`, `--help`).
func xaireParseCli(args XaaeStrList, cfg XaaeStrMap) XaaeParseRes {
	if (args == nil) {
		return alCons(true, cfg)
	} else {
		a := alHead(args)
		rem := alTail(args)
		if (alEqual(a, "--help") || alEqual(a, "-h")) {
			return xaireParseCli(rem, alPut(cfg, "help", true))
		} else if alEqual(a, "--self-test") {
			return xaireParseCli(rem, alPut(cfg, "self-test", true))
		} else if alEqual(a, "--check-facts") {
			return xaireParseCli(rem, alPut(cfg, "check-facts", true))
		} else if alEqual(a, "--file") {
			if (rem == nil) {
				return alCons(nil, "missing value for --file")
			} else {
				return xaireParseCli(alTail(rem), alPut(cfg, "file", alHead(rem)))
			}
		} else if alEqual(a, "--eval") {
			if (rem == nil) {
				return alCons(nil, "missing value for --eval")
			} else {
				return xaireParseCli(alTail(rem), alPut(cfg, "eval", alHead(rem)))
			}
		} else if alEqual(a, "--call") {
			if (rem == nil) {
				return alCons(nil, "missing value for --call")
			} else {
				return xaireParseCli(alTail(rem), alPut(cfg, "call", alHead(rem)))
			}
		} else if alEqual(a, "--args") {
			if (rem == nil) {
				return alCons(nil, "missing value for --args")
			} else {
				return xaireParseCli(alTail(rem), alPut(cfg, "args", alHead(rem)))
			}
		} else if alEqual(a, "--fuel") {
			if (rem == nil) {
				return alCons(nil, "missing value for --fuel")
			} else {
				fs := alHead(rem)
				fv := func() any { if ((alLen(fs) == 0) || (alLen(fs) > 19) || (alAt(fs, 0) == 45)) { return nil }; return xaireParseIntStr(fs) }()
				if ((fv == nil) || (!alTruthy(fixnump(fv))) || (fv < 0)) {
					return alCons(nil, alCat("invalid --fuel value: ", fs))
				} else {
					return xaireParseCli(alTail(rem), alPut(alPut(cfg, "fuel", fv), "fuel-set", true))
				}
			}
		} else if alEqual(a, "--expect-trap") {
			if (rem == nil) {
				return alCons(nil, "missing value for --expect-trap")
			} else {
				return xaireParseCli(alTail(rem), alPut(cfg, "expect-trap", alHead(rem)))
			}
		} else {
			return alCons(nil, alCat("unknown option: ", a))
		}
	}
}

// Parses the `--args` S-expression string into a proper list of entry arguments, rejecting malformed or dotted lists.
func xaireParseCliArgsStr(s *string) XaaeParseRes {
	if (s == nil) {
		return xaireOk(nil)
	} else {
		pr := xaireSafeParseLisp(s)
		if alTruthy(xaireErrP(pr)) {
			return pr
		} else {
			fs := alTail(pr)
			if (fs == nil) {
				return xaireOk(nil)
			} else if ((alTail(fs) == nil) && alTruthy(xaireProperListP(alHead(fs)))) {
				return xaireOk(alHead(fs))
			} else {
				return xaireErr("invalid --args: expected exactly one proper list")
			}
		}
	}
}

// Prints a CLI usage error to stderr and returns exit code 2.
// !caps: !io
func xaireUsageErr(msg string) int64 {
	printErr(alCat("alien-air-eval: error: ", msg))
	return 2
}

// Read an AIR module from a regular file, mapping stat/read failures to a CLI diagnostic.
// !caps: (!fs-ro !try)
func xaireReadCliFile(fp string) XaaeParseRes {
	r := xaTry(
		func() any {
			st := sysStat(fp)
			if (st == nil) {
				return xaireErr(alCat("file not found: ", fp))
			} else if (!((nth(2, st) & 61440) == 32768)) {
				return xaireErr(alCat("not a regular file: ", fp))
			} else {
				return xaireOk(readFile(fp))
			}
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return xaireErr(alCat("could not read file: ", fp, ": ", alStr(alAt(r, 1))))
	}
}

// Exported CLI entrypoint dispatching --help, --self-test, or a module run with --expect-trap.
// !caps: (!io !fs-ro !try)
func xaCliMain() int64 {
	pres := xaireParseCli(alTail(sysArgv()), xaireDefaultCfg())
	if (alHead(pres) == nil) {
		return xaireUsageErr(alTail(pres))
	} else {
		cfg := alTail(pres)
		if alTruthy(alGet(cfg, "help")) {
			return xairePrintHelp()
		} else if alTruthy(alGet(cfg, "self-test")) {
			if (alTruthy(alGet(cfg, "file")) ||
				alTruthy(alGet(cfg, "eval")) ||
				alTruthy(alGet(cfg, "call")) ||
				alTruthy(alGet(cfg, "args")) ||
				alTruthy(alGet(cfg, "check-facts")) ||
				alTruthy(alGet(cfg, "expect-trap")) ||
				alTruthy(alGet(cfg, "fuel-set"))) {
				return xaireUsageErr("--self-test cannot be combined with execution options")
			} else {
				return xaireReportSelfTests(xaireRunAllSelfTests(), 0, 0)
			}
		} else if ((alGet(cfg, "file") == nil) && (alGet(cfg, "eval") == nil)) {
			return xaireUsageErr("must specify --self-test, --file <path>, or --eval '<air-module>'")
		} else if ((!(alGet(cfg, "file") == nil)) && (!(alGet(cfg, "eval") == nil))) {
			return xaireUsageErr("cannot specify both --file and --eval")
		} else {
			srcRes := func() any { if (!(alGet(cfg, "eval") == nil)) { return xaireOk(alGet(cfg, "eval")) }; return xaireReadCliFile(alGet(cfg, "file")) }()
			if alTruthy(xaireErrP(srcRes)) {
				printErr(alCat("alien-air-eval: error: ", alTail(srcRes)))
				return 1
			} else {
				ar := xaireParseCliArgsStr(alGet(cfg, "args"))
				if alTruthy(xaireErrP(ar)) {
					return xaireUsageErr(alTail(ar))
				} else {
					res := xaireRunSrc(
						alTail(srcRes),
						alGet(cfg, "call"),
						alTail(ar),
						alGet(cfg, "fuel"),
						alGet(cfg, "check-facts"),
					)
					out := xaireResOkStr(res)
					expTrap := alGet(cfg, "expect-trap")
					print(out)
					if alEq(alHead(res), alSym("done")) {
						if (expTrap == nil) {
							return 0
						} else {
							return 1
						}
					} else if alEq(alHead(res), alSym("trap")) {
						if ((!(expTrap == nil)) && alEqual(nth(1, res), expTrap)) {
							return 0
						} else {
							return 1
						}
					} else if alEq(alHead(res), alSym("fact-fail")) {
						if ((!(expTrap == nil)) && alEqual(expTrap, "fact-fail")) {
							return 0
						} else {
							return 1
						}
					} else {
						return 1
					}
				}
			}
		}
	}
}

