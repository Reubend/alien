// [Alien pure view (go) | 2 fns, 0 structs | 1 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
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

// Exported standalone alien-run entrypoint: parse options, resolve toolchain, and dispatch run or self-test.
// !caps: (!io !fs !exec !try)
func xaCliMain() int64 {
	argv := sysArgv()
	argv0 := alListHeadOr(argv, "")
	args := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	if (args == nil) {
		return xarErr("no script given (use --help for usage)", 2)
	} else {
		return xarLetOkWith(
			e(xarErr(e, 2)),
			(opts(xarParseArgsLoop(args, xarDefaultOpts())))(),
			func() any {
				if alTruthy(alMapGetOr(opts, "help", nil)) {
					return xarPrintHelp()
				} else if alTruthy(alMapGetOr(opts, "self-test", nil)) {
					if alTruthy(xarSelfTestConflictP(opts)) {
						return xarErr("--self-test cannot be combined with a script or execution options", 2)
					} else {
						selfExe := xarRealSelfExe(argv0)
						selfDir := func() any { if alTruthy(xarAbsPathP(selfExe)) { return xarDirname(selfExe) }; return "" }()
						mnts := xarLoadMountinfo()
						return xarRunSelfTest(opts, selfExe, selfDir, mnts)
					}
				} else if (alTruthy(alMapGetOr(opts, "strict-types", nil)) &&
					alTruthy(alMapGetOr(opts, "no-typecheck", nil))) {
					return xarErr("--strict-types cannot be combined with --no-typecheck", 2)
				} else if (alTruthy(alMapGetOr(opts, "build-only", nil)) && alTruthy(alMapGetOr(opts, "no-cache", nil))) {
					return xarErr("--build-only cannot be combined with --no-cache", 2)
				} else if (alMapGetOr(opts, "script", nil) == nil) {
					return xarErr("missing <script.aln> (use --help for usage)", 2)
				} else {
					scriptPath := alMapGetOr(opts, "script", "")
					if ((alLen(scriptPath) == 0) || alTruthy(xarHasBadCtrlP(scriptPath))) {
						return xarErr("invalid script path", 1)
					} else if (!alTruthy(xarRegularFileP(scriptPath))) {
						return xarErr(alCat("script file not found or not a regular file: ", scriptPath), 1)
					} else {
						selfDir := xarRealSelfDir(argv0)
						procEnv := xarLoadProcEnv()
						procSt := xarLoadProcStatus()
						mnts := xarLoadMountinfo()
						return xarLetOkWith(
							e(xarErr(e, 1)),
							(cli(
								xarResolveTool(
									alMapGetOr(opts, "cli", nil),
									selfDir,
									[]any{"alien"},
									"alien CLI",
									"--cli",
									mnts,
								),
							))(
								compiler(
									xarResolveTool(
										alMapGetOr(opts, "compiler", nil),
										selfDir,
										[]any{"alien-compiler", "xa_stage2"},
										"compiler",
										"--compiler",
										mnts,
									),
								),
							),
							func() any {
								repoRoot := xarDetectRepoRoot(selfDir, cli)
								return xarLetOkWith(
									e(xarErr(e, 1)),
									(libDir(xarResolveLibDir(alMapGetOr(opts, "lib-dir", nil), repoRoot)))(),
									func() any {
										envNoCache := alEqual(xarGetenv(procEnv, "ALIEN_SCRIPT_NO_CACHE"), "1")
										noCache := alOr(
											alMapGetOr(opts, "no-cache", nil),
											func() any {
												return alAnd(envNoCache, func() any { return (!(alTruthy(alMapGetOr(opts, "build-only", nil)))) })
											},
										)
										if alTruthy(noCache) {
											return xarRunNoCache(opts, cli, compiler, libDir)
										} else {
											return xarRunCached(opts, cli, compiler, libDir, repoRoot, procEnv, procSt, mnts)
										}
									}(),
								)
							}(),
						)
					}
				}
			}(),
		)
	}
}

// Return true when `--self-test` is combined with a script path or script-execution flags (only `--cli`, `--compiler`, and `--gc-size`/`--gc-thresh` are allowed).
// local
func xarSelfTestConflictP(opts XarOpts) bool {
	return ((!(alMapGetOr(opts, "script", nil) == nil)) ||
		alTruthy(alMapGetOr(opts, "build-only", nil)) ||
		alTruthy(alMapGetOr(opts, "no-cache", nil)) ||
		alTruthy(alMapGetOr(opts, "no-typecheck", nil)) ||
		alTruthy(alMapGetOr(opts, "strict-types", nil)) ||
		alTruthy(alMapGetOr(opts, "o2", nil)) ||
		alTruthy(alMapGetOr(opts, "check-contracts", nil)) ||
		alTruthy(alMapGetOr(opts, "fast", nil)) ||
		alTruthy(alMapGetOr(opts, "shake", nil)) ||
		(!(alMapGetOr(opts, "caps", nil) == nil)) ||
		(!(alMapGetOr(opts, "lib-dir", nil) == nil)) ||
		(!(alMapGetOr(opts, "cache-dir", nil) == nil)))
}

