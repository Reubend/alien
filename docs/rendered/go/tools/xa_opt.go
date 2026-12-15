// [Alien pure view (go) | 20 fns, 0 structs | 12 effectful]
// effects: sys-exec=1
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// Fail-closed result: every form kept verbatim, defuns counted, rewritten=0 verified=0, no Lean certificate records.
func xaoGuardKeepAll(forms []any) (any, any, any) {
	n := xaoProgAstSize(forms)
	return forms, []any{xaoCountDefuns(forms, 0), 0, 0, n, n, 0}, nil
}

// Guarded optimizer over a precomputed resolution with the literal-get law on outside the certifying modes.
func xaoOptimizeProgramGuardedRes(forms []any, laws any, maxIters int64, nodeCap int64, requireLeanCert bool, res []any) any {
	return xaoOptimizeProgramGuardedResLg(
		forms,
		laws,
		maxIters,
		nodeCap,
		requireLeanCert,
		res,
		(!alTruthy(requireLeanCert)),
	)
}

// Guarded optimizer over a precomputed resolution. Fails closed (nothing rewritten) on an unresolved import, on a
// trait or impl it cannot read or a reserved space-led declaration (Wave-T15), or when a top-level macro call or
// macro-generating macro (here or in an imported file) may define, or shadow, any built-in; otherwise defs that call
// known macros are kept verbatim and restored by position. `litget` switches the literal-get law.
func xaoOptimizeProgramGuardedResLg(forms []any, laws any, maxIters int64, nodeCap int64, requireLeanCert bool, res []any, litget bool) (any, any, any) {
	if (alTruthy(alAt(res, 1)) ||
		alTruthy(alAt(res, 4)) ||
		alTruthy(xaoModDepthExceededP(forms)) ||
		alTruthy(xaoT15UnsafeFormsP(forms))) {
		return xaoGuardKeepAll(forms)
	} else {
		sc := xaoMgScanToplevel(forms, nil, alAt(res, 0))
		macros := alTail(sc)
		if alTruthy(alHead(sc)) {
			return xaoGuardKeepAll(forms)
		} else {
			modExps1 := xaoCollectModExportsWithImps(forms, alAt(res, 2))
			modTdecls := func() any { if (alLen(res) > 5) { return alAt(res, 5) }; return map[any]any{} }()
			shadow := xaoShadowMerge(alAt(res, 3), xaoCollectTopShadow(forms, map[any]any{}))
			if (alLen(macros) == 0) {
				return xaoOptimizeProgramCertWithShadowExTl(
					forms,
					laws,
					maxIters,
					nodeCap,
					requireLeanCert,
					shadow,
					modExps1,
					modTdecls,
					litget,
				)
			} else {
				pforms, n := xaoMgProtectLoop(forms, macros, nil, 0)
				if (n == 0) {
					return xaoOptimizeProgramCertWithShadowExTl(
						forms,
						laws,
						maxIters,
						nodeCap,
						requireLeanCert,
						shadow,
						modExps1,
						modTdecls,
						litget,
					)
				} else {
					oforms, sv, crecs := xaoOptimizeProgramCertWithShadowExTl(
	pforms,
	laws,
	maxIters,
	nodeCap,
	requireLeanCert,
	shadow,
	modExps1,
	modTdecls,
	litget,
)
					rr := xaoMgRestoreLoop(forms, oforms, macros, nil)
					if (alHead(rr) == nil) {
						return xaoGuardKeepAll(forms)
					} else {
						rforms := alTail(rr)
						onodes := xaoProgAstSize(forms)
						nnodes := func() any { if (alAt(sv, 1) == 0) { return onodes }; return xaoProgAstSize(rforms) }()
						return rforms, []any{alAt(sv, 0), alAt(sv, 1), alAt(sv, 2), onodes, nnodes, alAt(sv, 5)}, crecs
					}
				}
			}
		}
	}
}

// Guarded optimizer resolving imports across dir and repeatable lib-dirs, failing closed on any unresolved or malformed import.
// !caps: (!fs-ro !try)
func xaoOptimizeProgramGuardedEx(forms []any, laws any, maxIters int64, nodeCap int64, requireLeanCert bool, dir string, libDirs XaoStrList) any {
	return xaoOptimizeProgramGuardedRes(
		forms,
		laws,
		maxIters,
		nodeCap,
		requireLeanCert,
		xaoMgResolve(forms, dir, libDirs),
	)
}

// Protect, optimize, and restore using entry directory dir with no additional --lib-dir search roots.
// !caps: (!fs-ro !try)
func xaoOptimizeProgramGuarded(forms []any, laws any, maxIters int64, nodeCap int64, requireLeanCert bool, dir string) any {
	return xaoOptimizeProgramGuardedEx(forms, laws, maxIters, nodeCap, requireLeanCert, dir, nil)
}

// one stderr note per custom law (not a built-in) that the differential check cannot evaluate
// !caps: (!io !fs)
func xaoLawNotesLoop(laws [][]any, bmap XaoSymSet) any {
	if (laws == nil) {
		return nil
	} else {
		if alHas(bmap, xaoLawName(alHead(laws))) {
			_ = nil
		} else {
			xaoLawUncheckedNote(alHead(laws))
		}
		return xaoLawNotesLoop(alTail(laws), bmap)
	}
}

// Format the single-line OPT summary showing defun, rewrite, verified, custom, AST-node, and timing stats.
func xaoFormatStats(dcnt int64, rcnt int64, vcnt int64, ucnt int64, custom bool, onodes int64, nnodes int64, ms int64) string {
	return alCat("OPT defuns=", alStr(dcnt), " rewritten=", alStr(rcnt), " verified=", alStr(vcnt), func() any { if alTruthy(custom) { return alCat(" unverified_custom=", alStr(ucnt)) }; return "" }(), " orig_nodes=", alStr(onodes), " opt_nodes=", alStr(nnodes), " ms=", alStr(ms))
}

// CLI reader: parse a file, resolve its imports once, then reject dotted code and malformed ->> outside known
// macro-call arguments (precise unless the guard keeps the program verbatim); returns (t . #(forms res)) or (nil . msg).
// !caps: (!fs-ro !try)
func xaoParseProgramFile(inPath string, libDirs XaoStrList) struct{ Head bool; Tail any } {
	rd := xaTry(
		func() any {
			return readFile(inPath)
		},
	)
	if (!(alEq(alAt(rd, 0), alSym("ok")))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("cannot read file: ", inPath)}
	} else {
		src := alAt(rd, 1)
		r := xaoParseProgramRaw(src)
		if (alHead(r) == nil) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("parse error in ", inPath, ": ", alTail(r))}
		} else {
			forms := alTail(r)
			res := xaoMgResolve(forms, xaoDirname(inPath), libDirs)
			err := xaoCheckRes(forms, src, res)
			if (err == nil) {
				return struct{ Head bool; Tail any }{Head: true, Tail: []any{forms, res}}
			} else {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("parse error in ", inPath, ": ", err)}
			}
		}
	}
}

// Return true when `p` contains ASCII control bytes unsafe in file paths.
// local
func xaoPathBadCtrlP(p string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		c := alAt(p, i)
		return ((c < 32) || (c == 127))
	}()) {
		return true
	} else {
		return xaoPathBadCtrlP(p, alWrap((i + 1)), n)
	}
}

// Strip trailing slashes from a path while preserving `"/"`.
// local
func xaoStripSlashes(p string, n int64) string {
	if ((n > 1) && (alAt(p, alWrap((n - 1))) == 47)) {
		return xaoStripSlashes(p, alWrap((n - 1)))
	} else {
		return alSub(p, 0, n)
	}
}

// Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
// local
// !caps: (!fs-ro !try)
func xaoOutSymlinkHitLoop(p string, i int64, n int64) any {
	if (i > n) {
		return nil
	} else if ((i < n) && (!(alAt(p, i) == 47))) {
		return xaoOutSymlinkHitLoop(p, alWrap((i + 1)), n)
	} else {
		pfx := alSub(p, 0, i)
		if ((alLen(pfx) == 0) || alEqual(pfx, ".") || alEqual(pfx, "..")) {
			return xaoOutSymlinkHitLoop(p, alWrap((i + 1)), n)
		} else {
			lr := xaTry(
				func() any {
					return sysLstat(pfx)
				},
			)
			st := func() any { if (vecp(lr) && alEq(alAt(lr, 0), alSym("ok"))) { return alAt(lr, 1) }; return nil }()
			if ((!(st == nil)) && ((nth(2, st) & 61440) == 40960)) {
				return pfx
			} else {
				return xaoOutSymlinkHitLoop(p, alWrap((i + 1)), n)
			}
		}
	}
}

// Validate an output path (`--out` or `--emit-lean-proof`) against control bytes, symlinks, directories, and non-regular files (e.g. FIFOs).
// local
// !caps: (!fs-ro !try)
func xaoValidateOutPath(flag string, outPath any) any {
	if (outPath == nil) {
		return nil
	} else if ((alLen(outPath) == 0) || alTruthy(xaoPathBadCtrlP(outPath, 0, alLen(outPath)))) {
		return alCat("invalid ", flag, " path: ", outPath)
	} else {
		p := xaoStripSlashes(outPath, alLen(outPath))
		shit := xaoOutSymlinkHitLoop(
			p,
			func() any { if ((alLen(p) > 0) && (alAt(p, 0) == 47)) { return 1 }; return 0 }(),
			alLen(p),
		)
		if (!(shit == nil)) {
			return alCat("Security error: refusing symlinked ", flag, " path: ", shit)
		} else {
			sr := xaTry(
				func() any {
					return sysStat(outPath)
				},
			)
			st := func() any { if (vecp(sr) && alEq(alAt(sr, 0), alSym("ok"))) { return alAt(sr, 1) }; return nil }()
			if (st == nil) {
				return nil
			} else if alTruthy(nth(3, st)) {
				return alCat(flag, " path is a directory: ", outPath)
			} else if ((!((nth(2, st) & 61440) == 32768)) && (!(alEqual(outPath, "/dev/null")))) {
				return alCat(flag, " path is not a regular file: ", outPath)
			} else {
				return nil
			}
		}
	}
}

// Lexically normalize path `p`, collapsing repeated `/`, `.`, and `..` segments for non-existent path alias detection.
// local
func xaoNormPathLoop(p string, i int64, n int64, segStart int64, absP bool, acc []string) []string {
	if (i > n) {
		return reverse(acc)
	} else if ((i < n) && (!(alAt(p, i) == 47))) {
		return xaoNormPathLoop(p, alWrap((i + 1)), n, segStart, absP, acc)
	} else {
		seg := alSub(p, segStart, i)
		return xaoNormPathLoop(
			p,
			alWrap((i + 1)),
			n,
			alWrap((i + 1)),
			absP,
			func() any {
				if ((alLen(seg) == 0) || alEqual(seg, ".")) {
					return acc
				} else if alEqual(seg, "..") {
					if (pairp(acc) && (!(alEqual(alHead(acc), "..")))) {
						return alTail(acc)
					} else if alTruthy(absP) {
						return acc
					} else {
						return alCons("..", acc)
					}
				} else {
					return alCons(seg, acc)
				}
			}(),
		)
	}
}

// Return a canonically formatted lexical path (anchored at CWD when relative) for comparing output paths before either exists.
// local
// !caps: (!fs-ro !try)
func xaoNormPath(p string) string {
	rawAbs := ((alLen(p) > 0) && (alAt(p, 0) == 47))
	cr := func() any {
		if alTruthy(rawAbs) {
			return nil
		} else {
			return xaTry(
				func() any {
					return sysGetcwd()
				},
			)
		}
	}()
	cwd := func() any {
		if (vecp(cr) &&
			alEq(alAt(cr, 0), alSym("ok")) &&
			stringp(alAt(cr, 1)) &&
			(alLen(alAt(cr, 1)) > 0) &&
			(alAt(alAt(cr, 1), 0) == 47)) {
			return alAt(cr, 1)
		} else {
			return nil
		}
	}()
	full := func() any { if ((!alTruthy(rawAbs)) && (!(cwd == nil))) { return alCat(cwd, "/", p) }; return p }()
	absP := alOr(rawAbs, func() any { return (!(cwd == nil)) })
	segs := xaoNormPathLoop(full, 0, alLen(full), 0, absP, nil)
	joined := stringJoin(segs, "/")
	if alTruthy(absP) {
		return alCat("/", joined)
	} else if (alLen(joined) == 0) {
		return "."
	} else {
		return joined
	}
}

// Return true when two paths alias each other (lexically after normalization, or same existing inode via `-ef`).
// local
// !caps: (!fs-ro !exec !try)
func xaoSameFileP(a string, b string) bool {
	if alEqual(xaoNormPath(a), xaoNormPath(b)) {
		return true
	} else {
		ra := xaTry(
			func() any {
				return sysStat(a)
			},
		)
		rb := xaTry(
			func() any {
				return sysStat(b)
			},
		)
		sa := func() any { if (vecp(ra) && alEq(alAt(ra, 0), alSym("ok"))) { return alAt(ra, 1) }; return nil }()
		sb := func() any { if (vecp(rb) && alEq(alAt(rb, 0), alSym("ok"))) { return alAt(rb, 1) }; return nil }()
		if ((sa == nil) || (sb == nil)) {
			return nil
		} else if ((!(alEqual(nth(0, sa), nth(0, sb)))) ||
			(!(alEqual(nth(1, sa), nth(1, sb)))) ||
			(!(nth(2, sa) == nth(2, sb)))) {
			return nil
		} else {
			return (alHead(sysExec([]any{"/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", a, b}, "")) == 0)
		}
	}
}

// Refuse output paths that alias the input file, the custom laws file, or each other.
// local
// !caps: (!fs-ro !exec !try)
func xaoValidateOutAliases(outPath any, leanProofPath any, inPath any, lawsPath any) any {
	if ((!(outPath == nil)) && (!(inPath == nil)) && alTruthy(xaoSameFileP(outPath, inPath))) {
		return alCat("refusing to overwrite input file: ", outPath)
	} else if ((!(leanProofPath == nil)) &&
		(!(inPath == nil)) &&
		alTruthy(xaoSameFileP(leanProofPath, inPath))) {
		return alCat("refusing to overwrite input file: ", leanProofPath)
	} else if ((!(outPath == nil)) && (!(lawsPath == nil)) && alTruthy(xaoSameFileP(outPath, lawsPath))) {
		return alCat("refusing to overwrite laws file: ", outPath)
	} else if ((!(leanProofPath == nil)) &&
		(!(lawsPath == nil)) &&
		alTruthy(xaoSameFileP(leanProofPath, lawsPath))) {
		return alCat("refusing to overwrite laws file: ", leanProofPath)
	} else if ((!(outPath == nil)) &&
		(!(leanProofPath == nil)) &&
		alTruthy(xaoSameFileP(outPath, leanProofPath))) {
		return alCat("--out and --emit-lean-proof must not refer to the same file: ", outPath)
	} else {
		return nil
	}
}

// Safely write `text` to `out-path` under `xa-try`, returning nil on success or an error message string.
// local
// !caps: (!fs !try)
func xaoSafeWriteFile(outPath string, text string) any {
	wr := xaTry(
		func() any {
			return writeFile(outPath, text)
		},
	)
	if (vecp(wr) && alEq(alAt(wr, 0), alSym("ok"))) {
		return nil
	} else {
		return alCat("cannot write output file: ", outPath)
	}
}

// Driver for --file mode: load laws, parse program, run guarded optimization, emit Lean cert, write output and stats.
// !caps: (!io !fs !exec !try)
func xaoRunOptimizeFile(opts XaoOptsMap) int64 {
	inPath := alGet(opts, "file")
	lawsPath := alGet(opts, "laws")
	leanProofPath := alGet(opts, "emit-lean-proof")
	outPath := alGet(opts, "out")
	libDirs := reverse(alGet(opts, "lib-dirs"))
	libErr := xaoValidateLibDirs(libDirs)
	outErr := alOr(
		xaoValidateOutPath("--out", outPath),
		func() any {
			return alOr(
				xaoValidateOutPath("--emit-lean-proof", leanProofPath),
				func() any {
					return xaoValidateOutAliases(outPath, leanProofPath, inPath, lawsPath)
				},
			)
		},
	)
	if (inPath == nil) {
		return xaoErr("missing --file <in.aln> (or pass --self-test / --list-builtin-laws / --help)")
	} else if (!(libErr == nil)) {
		return xaoErr(libErr)
	} else if (!(outErr == nil)) {
		return xaoErr(outErr)
	} else if ((!(lawsPath == nil)) && (!(leanProofPath == nil))) {
		return xaoErr("--laws cannot be combined with --emit-lean-proof: custom uncertified laws cannot be emitted into a Lean 4 certificate")
	} else if (!alTruthy(xaoModFileP(inPath))) {
		return xaoErr(alCat("input file not found: ", inPath))
	} else {
		t0 := sysTimeNs()
		baseLaws := xaoBuiltinLaws()
		return xaoLetOkOr(
			xaoErr,
			(laws(func() any { if (lawsPath == nil) { return alCons(true, baseLaws) }; return xaoLetOk(claws(xaoLoadLawsFile(lawsPath))(), alCons(true, xaoAppendFast(baseLaws, claws))) }()))(pf(xaoParseProgramFile(inPath, libDirs))),
			func() any {
				iters := alGet(opts, "iters")
				ncap := alGet(opts, "node-cap")
				wantStats := alGet(opts, "stats")
				oforms, sv, crecs := xaoOptimizeProgramGuardedResLg(
				alAt(pf, 0),
				laws,
				iters,
				ncap,
				(!(leanProofPath == nil)),
				alAt(pf, 1),
				((leanProofPath == nil) && (!(alTruthy(alGet(opts, "equiv-orig"))))),
			)
				dcnt := alAt(sv, 0)
				rcnt := alAt(sv, 1)
				vcnt := alAt(sv, 2)
				onodes := alAt(sv, 3)
				nnodes := alAt(sv, 4)
				outTxt := xaoFormatOut(oforms)
				ms := xaoMsSince(t0)
				stLine := xaoFormatStats(dcnt, rcnt, vcnt, alAt(sv, 5), (!(lawsPath == nil)), onodes, nnodes, ms)
				if (!(lawsPath == nil)) {
					xaoLawNotesLoop(laws, xaoBuiltinLawNamesMap())
				}
				if (!(lawsPath == nil)) {
					xaoWriteStderr(alCat("alien-opt: warning: custom laws from ", lawsPath, " are TRUSTED, not proven (only a randomised integer sanity check ran); rewrites that use them are reported as unverified_custom=", alStr(alAt(sv, 5)), ", not verified\n"))
				}
				lerr := func() any { if (!(leanProofPath == nil)) { return xaoSafeWriteFile(leanProofPath, xaoEmitLeanProofText(crecs, laws)) }; return nil }()
				if (!(lerr == nil)) {
					return xaoErr(lerr)
				} else if (!(outPath == nil)) {
					werr := xaoSafeWriteFile(outPath, outTxt)
					if (!(werr == nil)) {
						return xaoErr(werr)
					} else {
						if alTruthy(wantStats) {
							print(stLine)
						}
						return 0
					}
				} else {
					xaoWriteStdout(outTxt)
					if alTruthy(wantStats) {
						xaoWriteStderr(alCat(stLine, "\n"))
					}
					return 0
				}
			}(),
		)
	}
}

// Return an error message when `--self-test` is combined with optimization or law-listing options.
// local
func xaoSelfTestConflictP(opts XaoOptsMap) bool {
	return ((!(alGet(opts, "file") == nil)) ||
		(!(alGet(opts, "out") == nil)) ||
		(!(alGet(opts, "laws") == nil)) ||
		(!(alGet(opts, "emit-lean-proof") == nil)) ||
		(!(alGet(opts, "lib-dirs") == nil)) ||
		alTruthy(alGet(opts, "stats")) ||
		alTruthy(alGet(opts, "equiv-orig")) ||
		(!(alGet(opts, "self-test-in") == nil)) ||
		alTruthy(alGet(opts, "list-builtin-laws")) ||
		alTruthy(alGet(opts, "list-builtin-law-definitions")))
}

// Exported CLI entrypoint dispatching help, built-in law listing, self-test, and file optimization modes.
// !caps: (!io !fs !exec !actors !try)
func xaCliMain() any {
	argv := sysArgv()
	args := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	if (args == nil) {
		return xaoErr("no arguments given (use --help for usage)")
	} else {
		return xaoLetOkOr(
			xaoErr,
			(opts(xaoParseArgsLoop(args, xaoDefaultOpts())))(),
			func() any {
				if alTruthy(alGet(opts, "help")) {
					return xaoPrintHelp()
				} else if alTruthy(alGet(opts, "self-test")) {
					if alTruthy(xaoSelfTestConflictP(opts)) {
						return xaoErr("--self-test cannot be combined with optimization or law-listing options")
					} else {
						return xaoRunSelfTest()
					}
				} else if alTruthy(alGet(opts, "list-builtin-law-definitions")) {
					return xaoListBuiltinLaws(true)
				} else if alTruthy(alGet(opts, "list-builtin-laws")) {
					return xaoListBuiltinLaws(nil)
				} else if alTruthy(alGet(opts, "self-test-in")) {
					return xaoRunSelfTestInGuarded(alGet(opts, "self-test-in"))
				} else {
					return xaoRunOptimizeFile(opts)
				}
			}(),
		)
	}
}

