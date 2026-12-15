// [Alien pure view (go) | 5 fns, 0 structs | 2 effectful]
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

// Return the single-line CLI usage string for alien-link.
func xalUsageLine() string {
	return "Usage: alien-link --manifest <file> --out-elf|--out <path> --compiler <path> [--cache-dir <dir>] [--target x86_64-linux|aarch64-linux|aarch64-apple-darwin|aarch64-apple-ios|aarch64-apple-ios-sim|x86_64-pc-windows-msvc] [--workers 0..64] [--bss-size N] [--strict-types|--no-typecheck] [-O2] [--acr|--acr-coop] [--verify-ir] [-g|--debug-info] [--debug-prefix-map OLD=NEW] [--fp-contract=fast|off] [--a64-lse|--no-a64-lse] [--a64-dotprod|--no-a64-dotprod] [--json] | --self-test | --help"
}

// Check whether the leading CLI argument requests help (--help or -h).
func xalHelpArgP(cliArgs XalStrlist) bool {
	arg0 := alListHeadOr(cliArgs, "")
	return (alEqual(arg0, "--help") || alEqual(arg0, "-h"))
}

// Print full CLI help text covering usage and `-g` / `--debug-prefix-map` target parity.
// local
// !caps: !io
func xalPrintHelp() any {
	print(xalUsageLine())
	return print("Debug info (-g/--debug-info, --debug-prefix-map OLD=NEW): supported on x86_64-linux, aarch64-linux (ELF64 with synced PT_LOAD/.bss sh_size, including --acr/--acr-coop), aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim (BSD .a + link plan, or macOS clang + dsymutil <out>.dSYM), and x86_64-pc-windows-msvc (COFF .lib + .win64-link.json); Apple Silicon and Win64 reject --acr/--acr-coop.")
}

// Reject build-only flags combined with `--self-test` (only `--compiler` is accepted with `--self-test`).
// local
func xalSelftestExtraFlagErr(opts []any) string {
	if alTruthy(alAt(opts, 10)) {
		return "--verify-ir cannot be combined with --self-test"
	} else if (!(alEqual(alAt(opts, 0), ""))) {
		return "--manifest cannot be combined with --self-test"
	} else if (!(alEqual(alAt(opts, 1), ""))) {
		return "--out-elf/--out cannot be combined with --self-test"
	} else if (!(alEqual(alAt(opts, 3), ""))) {
		return "--cache-dir cannot be combined with --self-test"
	} else if (!(alAt(opts, 4) == 0)) {
		return "--workers cannot be combined with --self-test"
	} else if (!(alAt(opts, 5) == 180224)) {
		return "--bss-size cannot be combined with --self-test"
	} else if alTruthy(alAt(opts, 6)) {
		return "--json cannot be combined with --self-test"
	} else if (!(alEqual(alAt(opts, 8), "x86_64-linux"))) {
		return "--target cannot be combined with --self-test"
	} else if (!(alEqual(alAt(opts, 9), ""))) {
		return "typecheck/debug flags cannot be combined with --self-test"
	} else if (!(alEqual(alVecGetOr(opts, 11, ""), ""))) {
		return "--fp-contract cannot be combined with --self-test"
	} else if alTruthy(alVecGetOr(opts, 12, nil)) {
		return "-O2 cannot be combined with --self-test"
	} else if (!(alEqual(alVecGetOr(opts, 13, ""), ""))) {
		return "--acr/--acr-coop cannot be combined with --self-test"
	} else if (!(alEqual(alVecGetOr(opts, 14, ""), ""))) {
		return "--a64-lse/--no-a64-lse cannot be combined with --self-test"
	} else if (!(alEqual(alVecGetOr(opts, 15, ""), ""))) {
		return "--a64-dotprod/--no-a64-dotprod cannot be combined with --self-test"
	} else {
		return ""
	}
}

// Exported standalone alien-link entrypoint: parse CLI args, run --self-test or incremental manifest build, and print stats.
// !caps: (!io !fs !exec !actors !try)
func xaCliMain() int64 {
	argv := sysArgv()
	cliArgs := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	if alTruthy(xalHelpArgP(cliArgs)) {
		xalPrintHelp()
		return 0
	} else {
		opts, perr := xalParseCli(cliArgs, xalDefaultCliOpts())
		if alTruthy(perr) {
			print(alCat("ERROR: ", perr))
			return 1
		} else if alEq(opts, alSym("help")) {
			xalPrintHelp()
			return 0
		} else if (alTruthy(alAt(opts, 7)) && (!(alEqual(xalSelftestExtraFlagErr(opts), "")))) {
			print(alCat("ERROR: ", xalSelftestExtraFlagErr(opts)))
			return 1
		} else if alTruthy(alAt(opts, 7)) {
			stats, serr := xalRunSelfTestAll(alAt(opts, 2))
			if alTruthy(serr) {
				print(alCat("FAIL: ", serr))
				return 1
			} else {
				print(
					bytesConcat(
						[]any{
							"[PASS] xa_xao_linker self-test: linked ELF64 (",
							alStr(alAt(stats, 1)),
							" B, code=",
							alStr(alAt(stats, 2)),
							" B, data=",
							alStr(alAt(stats, 3)),
							" B, rel32=",
							alStr(alAt(stats, 7)),
							", rel64=",
							alStr(alAt(stats, 8)),
							", exports=",
							alStr(alAt(stats, 6)),
							") executed with exit code 42!",
						},
					),
				)
				return 0
			}
		} else {
			man := alAt(opts, 0)
			outElf := alAt(opts, 1)
			comp := alAt(opts, 2)
			cdir0 := alAt(opts, 3)
			workers := alAt(opts, 4)
			bssSz := alAt(opts, 5)
			asJson := alAt(opts, 6)
			a64Lse := alVecGetOr(opts, 14, "")
			a64Dp := alVecGetOr(opts, 15, "")
			mode := xalCompilerBuildModeDp(
				xalCompilerBuildModeEx(
					alAt(opts, 9),
					alAt(opts, 10),
					alVecGetOr(opts, 11, ""),
					alVecGetOr(opts, 12, nil),
					alVecGetOr(opts, 13, ""),
					a64Lse,
				),
				a64Dp,
			)
			target := alAt(opts, 8)
			if ((!(alEqual(a64Lse, ""))) &&
				(!(alEqual(target, "aarch64-linux") ||
					alEqual(target, "aarch64-apple-darwin") ||
					alEqual(target, "aarch64-apple-ios") ||
					alEqual(target, "aarch64-apple-ios-sim")))) {
				print(alCat("ERROR: ", func() any { if alEqual(a64Lse, "off") { return "--no-a64-lse" }; return "--a64-lse" }(), " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"))
				return 1
			} else if ((!(alEqual(a64Dp, ""))) &&
				(!(alEqual(target, "aarch64-linux") ||
					alEqual(target, "aarch64-apple-darwin") ||
					alEqual(target, "aarch64-apple-ios") ||
					alEqual(target, "aarch64-apple-ios-sim")))) {
				print(alCat("ERROR: ", func() any { if alEqual(a64Dp, "off") { return "--no-a64-dotprod" }; return "--a64-dotprod" }(), " is only supported on AArch64 targets (aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim)"))
				return 1
			} else if (alEqual(target, "aarch64-apple-darwin") && (!(alEqual(alVecGetOr(opts, 13, ""), "")))) {
				print("ERROR: --acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link")
				return 1
			} else if (alEqual(man, "") || alEqual(outElf, "") || alEqual(comp, "")) {
				print("ERROR: --manifest, --out-elf/--out, and --compiler are required unless --self-test is set")
				return 1
			} else {
				cdir := func() any { if alEqual(cdir0, "") { return xalPathJoin(xalPathDirname(outElf), ".xao_cache") }; return cdir0 }()
				st, berr := xalBuildManifestTargetTc(man, outElf, comp, cdir, alCons(workers, bssSz), target, mode)
				if alTruthy(berr) {
					print(alCat("ERROR: ", berr))
					return 1
				} else {
					if alTruthy(asJson) {
						xalPrintBuildJson(st)
					} else {
						xalPrintBuildText(st)
					}
					return 0
				}
			}
		}
	}
}

