// [Alien pure view (go) | 76 fns, 0 structs | 30 effectful]
// effects: sys-exec=2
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

// Return true iff source text src contains none of the conservative actor/import/socket needles.
func xacAcrNoNeedlesP(src string, needles XacStrlist) bool {
	if (needles == nil) {
		return true
	} else if (stringFind(src, alHead(needles), 0) >= 0) {
		return nil
	} else {
		return xacAcrNoNeedlesP(src, alTail(needles))
	}
}

// Conservatively check whether single-file source path is strictly actor-free for stock delegation under --acr.
// The reader folds ASCII case in every symbol (`SPAWN`, `|Import|` and `DefMacro` name the lowercase forms), so the
// lowercase needles are matched against an ASCII-lowercased copy of the source.
// !caps: (!fs-ro !try)
func xacAcrSourceActorFreeP(path string) bool {
	r := xaTry(
		func() any {
			return readFile(path)
		},
	)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return nil
	} else {
		return xacAcrNoNeedlesP(
			stringDowncase(alAt(r, 1)),
			[]any{
				"import",
				"load",
				"include",
				"require",
				"defmacro",
				"spawn",
				"self",
				"send",
				"recv",
				"receive",
				"monitor",
				"!actors",
				"supervisor",
				"link",
				"unlink",
				"trap-exit",
				"exit-actor",
				"epoll",
				"__acr",
				"acr-",
				"acr_",
				"unix-",
				"node-",
				"future",
				"pmap",
				"pfold",
				"par-run",
				"par-let",
				"proc-",
				"sys-exec",
				"read-line",
				"mmap-file",
				"xa-jit",
			},
		)
	}
}

// Extract canonical manifest-safe file paths from resolved `(path . src)` pairs, returning nil if any path has CR/LF.
// local
// !caps: (!fs-ro !exec !try)
func xacXaoPairPathsLoop(pairs []XacStrpair, acc XacStrlist) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		raw := alHead(alHead(pairs))
		p := alOr(xacRealpath(raw), func() any { return raw })
		if ((stringFind(p, "\n", 0) >= 0) || (stringFind(p, "\r", 0) >= 0)) {
			return nil
		} else {
			return xacXaoPairPathsLoop(alTail(pairs), alCons(p, acc))
		}
	}
}

// Ordered list of all output-affecting option keys hashed into `--mod-cache` Layer-3 keys.
// local
func xacMcHashedOptKeys() XacStrlist {
	return []any{
		"target",
		"o0",
		"o2",
		"opt-size",
		"o1-set",
		"shake",
		"no-shake",
		"caps",
		"pure",
		"strict-types",
		"no-typecheck",
		"strict-c-abi",
		"win64-leaf-tier2",
		"check-contracts",
		"lib",
		"lib-prefix",
		"lib-tc",
		"freestanding",
		"minos",
		"sdk-version",
		"android-api",
		"a64-lse",
		"a64-dotprod",
		"gc-size",
		"gc-max-heap",
		"fp-contract",
		"acr",
		"runtime-set",
		"acr-coop",
		"acr-rt-qos",
		"acr-workers",
		"no-actor-fastpath",
		"acr-fastpath",
		"opt",
		"opt-laws",
		"opt-bin",
		"trace",
		"wasm-no-eh",
		"wasm-no-simd",
		"wasm-no-tail-call",
		"wasm-compact",
		"wasm-strip",
		"wasm-import-memory",
		"wasm-embedded",
		"wasm-min-pages",
		"wasm-max-pages",
		"wasm-stack-size",
	}
}

// Driver/routing option keys that do not alter compiled output bytes (safe to ignore in Layer-3 keys).
// local
func xacMcDriverOptKeys() XacStrlist {
	return []any{
		"file",
		"bin",
		"out-obj",
		"mod-cache",
		"lib-dir",
		"compiler",
		"json",
		"no-macro-cache",
		"fast",
		"native",
		"orig-file",
		"target-set",
		"_mc-dir",
		"_mc-comp-fp",
	}
}

// Deny-by-default check: every active option in `opts` must be explicitly allowlisted for Layer-3 caching.
// local
func xacMcOptsAllowedLoop(opts XacOpts, ks XacStrlist, hashed XacStrlist, driver XacStrlist) bool {
	if (ks == nil) {
		return true
	} else {
		k := alHead(ks)
		if (alGet(opts, k) == nil) {
			return xacMcOptsAllowedLoop(opts, alTail(ks), hashed, driver)
		} else if (alTruthy(xacStrListContainsP(hashed, k)) || alTruthy(xacStrListContainsP(driver, k))) {
			return xacMcOptsAllowedLoop(opts, alTail(ks), hashed, driver)
		} else {
			return nil
		}
	}
}

// True when `opts` is a pure single-output build with only allowlisted keys (fails closed on `--opt-stats`, `--run`, `-g`, etc.).
// local
func xacMcArtEligibleP(opts XacOpts) bool {
	outP := alOr(alGet(opts, "out-obj"), func() any { return alGet(opts, "bin") })
	return (stringp(outP) &&
		(alLen(outP) > 0) &&
		alTruthy(xacMcOptsAllowedLoop(opts, mapKeys(opts), xacMcHashedOptKeys(), xacMcDriverOptKeys())))
}

// Canonical string encoding of one option key/value pair for `--mod-cache` key derivation.
// local
func xacMcOptStr(opts XacOpts, k string) string {
	v := alGet(opts, k)
	if (v == nil) {
		return ""
	} else if alEq(v, true) {
		return alCat(k, "=1\n")
	} else if stringp(v) {
		return alCat(k, "=", v, "\n")
	} else {
		return alCat(k, "=", alStr(v), "\n")
	}
}

// Build the canonical frontend/target/codegen flags digest string for `--mod-cache` Layer-3 isolation.
// local
func xacMcArtFlagsLoop(opts XacOpts, ks XacStrlist, acc XacStrlist) string {
	if (ks == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xacMcArtFlagsLoop(opts, alTail(ks), alCons(xacMcOptStr(opts, alHead(ks)), acc))
	}
}

// Digest `--opt` external inputs (`alien-opt` binary SHA-256 and `--opt-laws` file content SHA-256); nil fails closed.
// local
// !caps: (!fs !exec !try)
func xacMcOptExtraFp(opts XacOpts, mcDir string, selfDir string) any {
	if (alGet(opts, "opt") == nil) {
		return ""
	} else {
		ob := xacResolveOptBin(opts, selfDir)
		if (alHead(ob) == nil) {
			return nil
		} else {
			ofp := xacMcCompFp(mcDir, alTail(ob))
			if (!stringp(ofp)) {
				return nil
			} else {
				lp := alGet(opts, "opt-laws")
				if (lp == nil) {
					return alCat("opt-bin-fp=", ofp, "\n")
				} else {
					lr := xaTry(
						func() any {
							return readFile(lp)
						},
					)
					if (alEq(alAt(lr, 0), alSym("ok")) && stringp(alAt(lr, 1))) {
						return alCat("opt-bin-fp=", ofp, "\nopt-laws-sha=", xacMacroDigest(alAt(lr, 1)), "\n")
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Compute the strict SHA-256 Layer-3 cache key (binding CLI self-fp, compiler fp, opt inputs, all flags, and source bytes), or nil.
// local
// !caps: (!fs !exec !try)
func xacMcArtKey(opts XacOpts, mcDir string, selfFp string, compFp string, selfDir string, src string) any {
	optExtra := xacMcOptExtraFp(opts, mcDir, selfDir)
	if (optExtra == nil) {
		return nil
	} else {
		fstr := xacMcArtFlagsLoop(
			opts,
			xacMcHashedOptKeys(),
			[]any{func() any { if (!(alGet(opts, "out-obj") == nil)) { return "kind=obj\n" }; return "kind=elf\n" }()},
		)
		return xacMacroDigest(alCat("ALNMC3\n", selfFp, "\n", compFp, "\n", optExtra, fstr, "\n", alStr(alLen(src)), "\n", xacMacroDigest(src)))
	}
}

// Read and verify a private mode-0600 `ALNMC3` cached binary artifact bound to `key`; returns raw bytes or nil.
// local
// !caps: (!fs-ro !try)
func xacMcArtRead(path string, key string) any {
	st := xacTryLstat(path)
	if (!(alTruthy(st) && (nth(2, st) == 33152) && (alHead(st) <= 134217728))) {
		return nil
	} else {
		r := xaTry(
			func() any {
				return readFile(path)
			},
		)
		if (!(alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1)))) {
			return nil
		} else {
			raw := alAt(r, 1)
			n := alLen(raw)
			if ((n < 74) || (!(alEqual(alSub(raw, 0, 7), "ALNMC3\n"))) || (!(alAt(raw, 71) == 10))) {
				return nil
			} else {
				csum := alSub(raw, 7, 71)
				nl3 := bytesFindByte(raw, 72, 10)
				if ((nl3 < 73) || (alWrap((nl3 + 1)) >= n)) {
					return nil
				} else {
					dlen := alSub(raw, 72, nl3)
					payload := alSub(raw, alWrap((nl3 + 1)), n)
					want := xacMacroDigest(alCat("ALNMC3-SUM\n", key, "\n", payload))
					if (alEqual(alStr(alLen(payload)), dlen) && alEqual(want, csum)) {
						return payload
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Atomically write a key-bound mode-0600 `ALNMC3` artifact via random UUID temp + `sys-rename` + bounded pruning.
// local
// !caps: (!fs !try)
func xacMcArtWrite(dir string, path string, key string, payload string) any {
	id := xacReadProcUuid()
	if (id == nil) {
		return nil
	} else {
		csum := xacMacroDigest(alCat("ALNMC3-SUM\n", key, "\n", payload))
		hdr := alCat("ALNMC3\n", csum, "\n", alStr(alLen(payload)), "\n")
		body := bytesConcat([]any{hdr, payload})
		tmp := xacPathJoin(dir, alCat(".tmp.", id, ".mc3"))
		wr := xaTry(
			func() any {
				return alAnd(bytesWriteFile(body, tmp, 384), func() any { return sysRename(tmp, path) })
			},
		)
		if (alEq(alAt(wr, 0), alSym("ok")) && alTruthy(alAt(wr, 1))) {
			return xacMcPruneDir(dir, path)
		} else {
			xaTry(
				func() any {
					return sysUnlink(tmp)
				},
			)
			return nil
		}
	}
}

// Atomically publish a Layer-3 cache hit via zero-fork CSPRNG sibling staging + `sys-rename` when the parent directory
// is safe (falling back to a private staging dir), never following output symlinks.
// local
// !caps: (!io !fs !exec !try)
func xacMcPublishHit(opts XacOpts, artHit string, bpair any, t0 int64) int64 {
	isObj := (!(alGet(opts, "out-obj") == nil))
	outP := func() any { if alTruthy(isObj) { return alGet(opts, "out-obj") }; return alGet(opts, "bin") }()
	mode := func() any { if alTruthy(isObj) { return 420 }; return 493 }()
	pdir := xacDirname(outP)
	uuid := func() any { if alTruthy(xacStagingDirSafeForFileP(pdir)) { return xacReadProcUuid() }; return nil }()
	fastTmp := func() any { if alTruthy(uuid) { return xacPathJoin(pdir, alCat(".alien-out.", uuid)) }; return nil }()
	if (stringp(fastTmp) && (xacTryLstat(fastTmp) == nil)) {
		wr := xaTry(
			func() any {
				return alAnd(bytesWriteFile(artHit, fastTmp, mode), func() any { return sysRename(fastTmp, outP) })
			},
		)
		ok := alAnd(alEq(alAt(wr, 0), alSym("ok")), func() any { return alAt(wr, 1) })
		_ul := func() any {
			if alTruthy(ok) {
				return nil
			} else {
				return xaTry(
					func() any {
						return sysUnlink(fastTmp)
					},
				)
			}
		}()
		_cb := xacCleanupBundle(bpair)
		if alTruthy(ok) {
			xacEmitBuildOkSized(opts, outP, "mod-cache", "", t0, alLen(artHit))
			return 0
		} else {
			return xacErrOpts(opts, "compile", alCat("could not publish output: ", outP), 1, t0)
		}
	} else {
		return xacLetOkWith(
			e(
				func() any {
					xacCleanupBundle(bpair)
					return xacErrOpts(opts, "compile", e, 1, t0)
				}(),
			),
			tmpDir(xacBuildStagingDir(outP))(),
			func() any {
				staged := xacPathJoin(tmpDir, "out.bin")
				wr := xaTry(
					func() any {
						return alAnd(bytesWriteFile(artHit, staged, mode), func() any { return sysRename(staged, outP) })
					},
				)
				_rm := xacRmTempDir(tmpDir)
				_cb := xacCleanupBundle(bpair)
				if (alEq(alAt(wr, 0), alSym("ok")) && alTruthy(alAt(wr, 1))) {
					xacEmitBuildOkSized(opts, outP, "mod-cache", "", t0, alLen(artHit))
					return 0
				} else {
					return xacErrOpts(opts, "compile", alCat("could not publish output: ", outP), 1, t0)
				}
			}(),
		)
	}
}

// Execute the miss path for `--file`: run optional E-Graph opt / Tier-2 macro pass (reusing `pre-src` when non-nil),
// compile, and publish Layer-3 artifact.
// local
// !caps: (!io !fs !net !exec !try)
func xacCompileStagedMiss(effOpts XacOpts, compiler string, selfDir string, t0 int64, mcDir any, compFp any, artKey any, artPath any, effWorkPath string, bpair any, directStage any, preSrc any) int64 {
	optsMc := func() any { if (stringp(mcDir) && stringp(compFp)) { return alPut(alPut(effOpts, "_mc-dir", mcDir), "_mc-comp-fp", compFp) }; return effOpts }()
	optsW := alPut(alPut(optsMc, "orig-file", xacOrigLabel(effOpts, "file")), "file", effWorkPath)
	rc := func() any {
		if alTruthy(alGet(optsW, "opt")) {
			return xacLetTagged(
				e(
					func() any {
						xacCleanupSourceStage(directStage)
						xacCleanupBundle(bpair)
						return xacErrOpts(optsW, "opt", e, 1, t0)
					}(),
				),
				alSym("expanded"),
				macPath,
				mpair,
				xacMacroSourceInputSrc(optsW, alCons(nil, compiler), effWorkPath, bpair, true, preSrc),
				xacLetOkWith(
					e(
						func() any {
							xacCleanupMac(mpair)
							xacCleanupSourceStage(directStage)
							xacCleanupBundle(bpair)
							return xacErrOpts(optsW, "opt", e, 1, t0)
						}(),
					),
					(optPair(xacRunEgraphOpt(optsW, selfDir, macPath)))(),
					func() any {
						r2 := xacDoCompileWith(alPut(optsW, "file", alTail(optPair)), compiler, selfDir, t0)
						xacCleanupOptPair(optPair)
						xacCleanupMac(mpair)
						xacCleanupSourceStage(directStage)
						xacCleanupBundle(bpair)
						return r2
					}(),
				),
			)
		} else {
			mac := xacMacroCompileInputSrc(optsW, alCons(nil, compiler), effWorkPath, bpair, preSrc)
			mpair := func() any { if alEq(alHead(mac), alSym("expanded")) { return alTail(mac) }; return nil }()
			runOpts := func() any { if alTruthy(mpair) { return alPut(optsW, "file", alTail(mpair)) }; return optsW }()
			r2 := xacDoCompileWith(runOpts, compiler, selfDir, t0)
			xacCleanupMac(mpair)
			xacCleanupSourceStage(directStage)
			xacCleanupBundle(bpair)
			return r2
		}
	}()
	if ((rc == 0) && stringp(artPath) && stringp(artKey) && stringp(mcDir)) {
		outP := alOr(alGet(effOpts, "out-obj"), func() any { return alGet(effOpts, "bin") })
		rd := xaTry(
			func() any {
				return readFile(outP)
			},
		)
		if (alEq(alAt(rd, 0), alSym("ok")) && stringp(alAt(rd, 1))) {
			xacMcArtWrite(mcDir, artPath, artKey, alAt(rd, 1))
		}
	}
	return rc
}

// Compile a single --file input via import bundling + optional `--mod-cache` (single batched stat, zero-disk-write Layer-3 hit).
// local
// !caps: (!io !fs !net !exec !try)
func xacDoCompileBundled(effOpts XacOpts, fileP string, compiler string, selfDir string, t0 int64, libOk bool) int64 {
	mcRes := xacMcResolveDirChecked(effOpts)
	if alEq(alHead(mcRes), alSym("err")) {
		return xacErrOpts(effOpts, "compile", alTail(mcRes), 1, t0)
	} else {
		mcDir := func() any { if alEq(alHead(mcRes), alSym("ok")) { return alTail(mcRes) }; return nil }()
		fps := func() any { if stringp(mcDir) { return xacMcDualFps(mcDir, compiler) }; return nil }()
		compRec := func() any { if alTruthy(fps) { return alAt(fps, 0) }; return nil }()
		compFp := func() any { if alTruthy(compRec) { return alAt(compRec, 2) }; return nil }()
		selfFp := func() any { if alTruthy(fps) { return alAt(fps, 1) }; return nil }()
		preMc := func() any { if (stringp(mcDir) && stringp(selfFp)) { return alCons(alSym("ok"), alCons(mcDir, selfFp)) }; return alCons(alSym("off"), nil) }()
		artElig := alAnd(
			stringp(selfFp),
			func() any {
				return alAnd(stringp(compFp), func() any { return xacMcArtEligibleP(effOpts) })
			},
		)
		bres := xacPrepareBundleSrcOpt(
			effOpts,
			fileP,
			libOk,
			selfDir,
			alCons(nil, compiler),
			preMc,
			compRec,
			(!alTruthy(artElig)),
			true,
		)
		if alEq(alHead(bres), alSym("err")) {
			return xacErrOpts(effOpts, "compile", alTail(bres), 1, t0)
		} else if (alEq(alHead(bres), alSym("raw")) || alEq(alHead(bres), alSym("direct-src"))) {
			isDir := alEq(alHead(bres), alSym("direct-src"))
			rawSrc := func() any { if alTruthy(isDir) { return alTail(alTail(bres)) }; return alAt(alTail(bres), 2) }()
			artKey := xacMcArtKey(effOpts, mcDir, selfFp, compFp, selfDir, rawSrc)
			artPath := func() any { if stringp(artKey) { return xacPathJoin(mcDir, alCat("art_", artKey, ".mc3")) }; return nil }()
			artHit := func() any { if stringp(artPath) { return xacMcArtRead(artPath, artKey) }; return nil }()
			if stringp(artHit) {
				return xacMcPublishHit(effOpts, artHit, nil, t0)
			} else {
				mv := func() any {
					if alTruthy(isDir) {
						return nil
					} else {
						rv := alTail(bres)
						return xacFinishBundleMacros(
							effOpts,
							selfDir,
							alCons(nil, compiler),
							compRec,
							alAt(rv, 0),
							alAt(rv, 1),
						)
					}
				}()
				workSrc := func() any { if alTruthy(isDir) { return rawSrc }; return alAt(mv, 3) }()
				stRes := func() any { if ((!alTruthy(isDir)) || stringp(artKey)) { return xacStageSource(workSrc) }; return alCons(true, nil) }()
				if (!alTruthy(alHead(stRes))) {
					return xacErrOpts(effOpts, "compile", alTail(stRes), 1, t0)
				} else {
					stPair := alTail(stRes)
					bpair := func() any { if alTruthy(isDir) { return nil }; return alCons([]any{stPair, alAt(mv, 0), alAt(mv, 1), alAt(mv, 2)}, alTail(stPair)) }()
					directStage := func() any { if alTruthy(isDir) { return stPair }; return nil }()
					effWorkPath := func() any { if alTruthy(stPair) { return alTail(stPair) }; return alHead(alTail(bres)) }()
					return xacCompileStagedMiss(
						effOpts,
						compiler,
						selfDir,
						t0,
						mcDir,
						compFp,
						artKey,
						artPath,
						effWorkPath,
						bpair,
						directStage,
						func() any { if alTruthy(isDir) { return rawSrc }; return workSrc }(),
					)
				}
			}
		} else if alEq(alHead(bres), alSym("direct-fast")) {
			return xacCompileStagedMiss(
				effOpts,
				compiler,
				selfDir,
				t0,
				mcDir,
				compFp,
				nil,
				nil,
				alHead(alTail(bres)),
				nil,
				nil,
				alTail(alTail(bres)),
			)
		} else {
			isB := alEq(alHead(bres), alSym("bundled"))
			bpair := func() any { if alTruthy(isB) { return alTail(bres) }; return nil }()
			workPath := func() any { if alTruthy(isB) { return alTail(bpair) }; return alTail(bres) }()
			return xacCompileStagedMiss(
				effOpts,
				compiler,
				selfDir,
				t0,
				mcDir,
				compFp,
				nil,
				nil,
				workPath,
				bpair,
				nil,
				nil,
			)
		}
	}
}

// Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
// local
// !caps: (!io !fs !net !exec !try)
func xacDoCompileFileEx(opts XacOpts, fileP string, compiler string, selfDir string, t0 int64, libOk bool) int64 {
	wantXao := ((!(alGet(opts, "xao-cache") == nil)) || (!(alGet(opts, "auto-xao") == nil)))
	acrFp := alAnd(
		alGet(opts, "acr"),
		func() any {
			return alAnd(
				(!alTruthy(wantXao)),
				func() any {
					return alAnd(
						(alGet(opts, "acr-coop") == nil),
						func() any {
							return alAnd(
								(alGet(opts, "acr-rt-qos") == nil),
								func() any {
									return alAnd(
										(alGet(opts, "acr-workers") == nil),
										func() any {
											return alAnd(
												(alGet(opts, "no-actor-fastpath") == nil),
												func() any {
													return alAnd(
														(!alTruthy(xacA64TargetP(opts))),
														func() any {
															return alAnd((!alTruthy(xacAppleTargetP(opts))), func() any { return xacAcrSourceActorFreeP(fileP) })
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
	opts0 := func() any { if alTruthy(acrFp) { return alPut(opts, "acr-fastpath", true) }; return opts }()
	effOpts := func() any { if (alTruthy(alGet(opts0, "auto-xao")) && (alGet(opts0, "xao-cache") == nil)) { return alPut(opts0, "xao-cache", xacPathJoin(xacDirname(fileP), ".alien_xao_cache")) }; return opts0 }()
	xaoDir := alGet(effOpts, "xao-cache")
	useXao := ((!(xaoDir == nil)) && (alGet(effOpts, "opt") == nil))
	if alTruthy(useXao) {
		secErr := xacUnsupportedXaoFlagsErr(
			effOpts,
			func() any { if alTruthy(alGet(effOpts, "auto-xao")) { return "--auto-xao" }; return "--xao-cache" }(),
		)
		if (!(secErr == nil)) {
			return xacErrOpts(effOpts, "compile", secErr, 1, t0)
		} else {
			dres := xacResolveEntryDepsEx(effOpts, fileP, libOk)
			if alEq(alHead(dres), alSym("err")) {
				return xacErrOpts(effOpts, "compile", alTail(dres), 1, t0)
			} else if alEq(alHead(dres), alSym("direct")) {
				absF := alOr(xacRealpath(fileP), func() any { return fileP })
				return xacDoCompileWith(
					alPut(alPut(effOpts, "xao-files", []any{absF}), "xao-nan-fallback", true),
					compiler,
					selfDir,
					t0,
				)
			} else {
				xpaths := xacXaoPairPathsLoop(alTail(dres), nil)
				if (!(xpaths == nil)) {
					return xacDoCompileWith(
						alPut(alPut(alPut(effOpts, "orig-file", xacOrigLabel(effOpts, "file")), "xao-files", xpaths), "xao-nan-fallback", true),
						compiler,
						selfDir,
						t0,
					)
				} else {
					bsrc := xacConcatPairContentsLoop(alTail(dres), nil)
					return xacLetOkWith(
						e(xacErrOpts(effOpts, "compile", e, 1, t0)),
						(cached(xacEnsureBundleCached(xaoDir, bsrc)))(),
						xacDoCompileWith(
							alPut(alPut(alPut(effOpts, "orig-file", xacOrigLabel(effOpts, "file")), "xao-files", []any{cached}), "xao-nan-fallback", true),
							compiler,
							selfDir,
							t0,
						),
					)
				}
			}
		}
	} else {
		return xacDoCompileBundled(effOpts, fileP, compiler, selfDir, t0, libOk)
	}
}

// Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
// !caps: (!io !fs !net !exec !try)
func xacDoCompileFile(opts XacOpts, fileP string, compiler string, selfDir string, t0 int64) int64 {
	return xacDoCompileFileEx(opts, fileP, compiler, selfDir, t0, nil)
}

// Compare precomputed stat tuples for output and input, falling back to realpath / test -ef only when size/mtime/mode match.
// local
// !caps: (!fs-ro !exec !try)
func xacOutputAliasStsP(output any, outSt any, input any, inSt any) bool {
	if ((output == nil) || (outSt == nil) || (input == nil) || (inSt == nil)) {
		return nil
	} else if ((!(alEqual(nth(0, outSt), nth(0, inSt)))) ||
		(!(alEqual(nth(1, outSt), nth(1, inSt)))) ||
		(!(nth(2, outSt) == nth(2, inSt)))) {
		return nil
	} else {
		ro := xacRealpath(output)
		ri := xacRealpath(input)
		if (alTruthy(ro) && alTruthy(ri) && alEqual(ro, ri)) {
			return true
		} else {
			return (alHead(sysExec([]any{"/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", output, input}, "")) == 0)
		}
	}
}

// Check whether output (with precomputed sys-stat tuple out-st) aliases input, falling back to shell test -ef only for distinct canonical paths sharing size/mtime/mode (hard links).
// !caps: (!fs-ro !exec !try)
func xacOutputAliasStP(output any, outSt any, input any) bool {
	if ((output == nil) || (outSt == nil) || (input == nil)) {
		return nil
	} else {
		return xacOutputAliasStsP(output, outSt, input, xacTryStat(input))
	}
}

// Check whether two existing paths refer to the same file without forking in the common non-hardlink case.
// !caps: (!fs-ro !exec !try)
func xacOutputAliasP(output any, input any) bool {
	if ((output == nil) || (input == nil)) {
		return nil
	} else {
		return xacOutputAliasStP(output, xacTryStat(output), input)
	}
}

// Scan every non-comment manifest entry to ensure a build output path does not alias any manifest input file.
// !caps: (!exec !fs-ro !try)
func xacManifestOutputAliasLoop(text string, pos int64, output string, outSt any, manDir any) bool {
	if (pos >= alLen(text)) {
		return nil
	} else {
		nl := stringFind(text, "\n", pos)
		end := func() any { if (nl < 0) { return alLen(text) }; return nl }()
		entry := xacTrim(alSub(text, pos, end))
		if ((alLen(entry) > 0) &&
			(!(alAt(entry, 0) == 35)) &&
			alTruthy(xacOutputAliasStP(
				output,
				outSt,
				func() any { if (alTruthy(manDir) && (!alTruthy(xacAbsPathP(entry))) && (!alTruthy(xacRegularFileP(entry)))) { return xacPathJoin(manDir, entry) }; return entry }(),
			))) {
			return true
		} else {
			return xacManifestOutputAliasLoop(text, alWrap((end + 1)), output, outSt, manDir)
		}
	}
}

// Check whether a proposed build output aliases the compiler, source, manifest, or manifest members, reusing cached stat tuples.
// local
// !caps: (!exec !fs-ro !try)
func xacBuildOutputAliasWithStP(opts XacOpts, output any, compiler string, compSt any, fileSt any) bool {
	if (output == nil) {
		return nil
	} else {
		outSt := xacTryStat(output)
		if (outSt == nil) {
			return nil
		} else {
			manifest := alGet(opts, "manifest")
			fileP := alGet(opts, "file")
			return (alTruthy(func() any { if (compSt == nil) { return xacOutputAliasStP(output, outSt, compiler) }; return xacOutputAliasStsP(output, outSt, compiler, compSt) }()) ||
				alTruthy(func() any {
					if (fileP == nil) {
						return nil
					} else if (fileSt == nil) {
						return xacOutputAliasStP(output, outSt, fileP)
					} else {
						return xacOutputAliasStsP(output, outSt, fileP, fileSt)
					}
				}()) ||
				alTruthy(xacOutputAliasStP(output, outSt, manifest)) ||
				(alTruthy(manifest) &&
					alTruthy(func() any {
						mr := xacTryReadFile(manifest)
						return alAnd(
							alHead(mr),
							func() any {
								return xacManifestOutputAliasLoop(
									alTail(mr),
									0,
									output,
									outSt,
									func() any { if alTruthy(alGet(opts, "xao-cache")) { return xacDirname(manifest) }; return nil }(),
								)
							},
						)
					}())))
		}
	}
}

// Check whether a proposed build output aliases the compiler binary, source file, manifest, or any manifest member.
// !caps: (!exec !fs-ro !try)
func xacBuildOutputAliasP(opts XacOpts, output any, compiler string) bool {
	return xacBuildOutputAliasWithStP(opts, output, compiler, nil, nil)
}

// Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
// `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
// their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
// `strict` (whole-program build, one flat scope) also rejects private `def-` collisions; XAO builds give every file its
// own scope for private helpers (a private helper may shadow a public name of another file inside its own unit), so only
// two PUBLIC definitions of one name in different files are an error there.
// Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil for other forms.
func xacDupDefName(f any) any {
	if (pairp(f) &&
		pairp(alTail(f)) &&
		symbolp(alHead(f)) &&
		(alEqual(alStr(alHead(f)), "def") ||
			alEqual(alStr(alHead(f)), "defun") ||
			alEqual(alStr(alHead(f)), "def-") ||
			alEqual(alStr(alHead(f)), "defun-local"))) {
		hdr := nth(1, f)
		nm := func() any {
			if symbolp(hdr) {
				return hdr
			} else if (pairp(hdr) && symbolp(alHead(hdr))) {
				return alHead(hdr)
			} else {
				return nil
			}
		}()
		if alTruthy(nm) {
			return alCons(alStr(nm), (alEqual(alStr(alHead(f)), "def") || alEqual(alStr(alHead(f)), "defun")))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Scan one file's top-level forms for cross-file duplicate definitions under strict or public-only rules.
func xacDupScanForms(forms []any, path string, seen XacDupseenmap, strict bool) any {
	if (forms == nil) {
		return seen
	} else {
		d := xacDupDefName(alHead(forms))
		nm := func() any { if alTruthy(d) { return alHead(d) }; return nil }()
		prev := func() any { if alTruthy(nm) { return alGet(seen, nm) }; return nil }()
		pubPath := func() any { if alTruthy(prev) { return alTail(prev) }; return nil }()
		if (nm == nil) {
			return xacDupScanForms(alTail(forms), path, seen, strict)
		} else if (alTruthy(strict) && alTruthy(prev) && (!(alEqual(alHead(prev), path)))) {
			return alCat("Duplicate definition of ", nm, " (in ", alHead(prev), " and ", path, ")")
		} else if (alTruthy(alTail(d)) && alTruthy(pubPath) && (!(alEqual(pubPath, path)))) {
			return alCat("Duplicate definition of ", nm, " (in ", pubPath, " and ", path, ")")
		} else {
			return xacDupScanForms(
				alTail(forms),
				path,
				alPut(seen, nm, alCons(func() any { if alTruthy(prev) { return alHead(prev) }; return path }(), func() any { if alTruthy(alTail(d)) { return func() any { if alTruthy(pubPath) { return pubPath }; return path }() }; return pubPath }())),
				strict,
			)
		}
	}
}

// Parse and check a list of manifest files for duplicate top-level definitions across files.
// !caps: (!fs-ro !try)
func xacDupScanFiles(paths XacStrlist, seen XacDupseenmap, strict bool) any {
	if (paths == nil) {
		return nil
	} else {
		rd := xacTryReadFile(alHead(paths))
		if (alHead(rd) == nil) {
			return alTail(rd)
		} else {
			pr := xacParseLisp(alTail(rd))
			r := func() any { if alTruthy(alHead(pr)) { return xacDupScanForms(alTail(pr), alHead(paths), seen, strict) }; return seen }()
			if stringp(r) {
				return r
			} else {
				return xacDupScanFiles(alTail(paths), r, strict)
			}
		}
	}
}

// Resolve non-comment regular file paths listed in a manifest for cross-file duplicate checking.
// !caps: (!fs-ro !try)
func xacManifestDupPaths(text string, pos int64, manDir string, acc XacStrlist) XacStrlist {
	if (pos >= alLen(text)) {
		return reverse(acc)
	} else {
		nl := stringFind(text, "\n", pos)
		end := func() any { if (nl < 0) { return alLen(text) }; return nl }()
		entry := xacTrim(alSub(text, pos, end))
		p := func() any { if ((!alTruthy(xacAbsPathP(entry))) && (!alTruthy(xacRegularFileP(entry)))) { return xacPathJoin(manDir, entry) }; return entry }()
		return xacManifestDupPaths(
			text,
			alWrap((end + 1)),
			manDir,
			func() any { if ((alLen(entry) > 0) && (!(alAt(entry, 0) == 35)) && alTruthy(xacRegularFileP(p))) { return alCons(p, acc) }; return acc }(),
		)
	}
}

// Run cross-file duplicate definition validation over all files referenced by a manifest.
// !caps: (!fs-ro !try)
func xacManifestDupErr(manifest string, strict bool) any {
	rd := xacTryReadFile(manifest)
	if (alHead(rd) == nil) {
		return alTail(rd)
	} else {
		return xacDupScanFiles(
			xacManifestDupPaths(alTail(rd), 0, xacDirname(manifest), nil),
			map[any]any{},
			strict,
		)
	}
}

// Name defined by a top-level `def`/`defun`/`def-`/`defun-local` form (plain or generic `(name tp ...)` header), or nil.
func xacTopDefName(f any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		pairp(alTail(f)) &&
		alTruthy(xacStrListContainsP([]any{"def", "defun", "def-", "defun-local"}, alStr(alHead(f))))) {
		nm := nth(1, f)
		if symbolp(nm) {
			return alStr(nm)
		} else if (pairp(nm) && symbolp(alHead(nm)) && pairp(alTail(nm))) {
			return alStr(alHead(nm))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when a top-level `(export ...)` form's symbol list names `nm`.
func xacExportNamesP(syms any, nm string) bool {
	if (!pairp(syms)) {
		return nil
	} else if (symbolp(alHead(syms)) && alEqual(alStr(alHead(syms)), nm)) {
		return true
	} else {
		return xacExportNamesP(alTail(syms), nm)
	}
}

// Scan top-level forms into `#(cli-main-public fn-defined exports-seen cli-main-listed)` for `xac-run-shadowed-p`.
func xacRunShadowScan(forms any, fn string, acc []any) []any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		hd := func() any { if (pairp(f) && symbolp(alHead(f))) { return alStr(alHead(f)) }; return "" }()
		nm := xacTopDefName(f)
		return xacRunShadowScan(
			alTail(forms),
			fn,
			func() any {
				if alEqual(hd, "export") {
					return []any{
						alAt(acc, 0),
						alAt(acc, 1),
						true,
						alOr(alAt(acc, 3), func() any { return xacExportNamesP(alTail(f), "xa-cli-main") }),
					}
				} else if (nm == nil) {
					return acc
				} else {
					return []any{
						alOr(
							alAt(acc, 0),
							func() any {
								return (alEqual(nm, "xa-cli-main") && (alEqual(hd, "def") || alEqual(hd, "defun")))
							},
						),
						alOr(alAt(acc, 1), func() any { return alEqual(nm, fn) }),
						alAt(acc, 2),
						alAt(acc, 3),
					}
				}
			}(),
		)
	}
}

// A compiled program whose exported `xa-cli-main` owns argv ignores `--call`, so `--run <fn>` naming another
// top-level function of the entry file would silently run `xa-cli-main` instead (`--jit-aln` calls `fn`).
// !caps: (!fs-ro !try)
func xacRunShadowedP(path string, fn any) bool {
	if ((!stringp(fn)) || alEqual(stringDowncase(fn), "xa-cli-main")) {
		return nil
	} else {
		r := xaTry(
			func() any {
				return readFile(path)
			},
		)
		txt := func() any { if alEq(alAt(r, 0), alSym("ok")) { return alAt(r, 1) }; return "" }()
		if (stringFind(stringDowncase(txt), "xa-cli-main", 0) < 0) {
			return nil
		} else {
			pr := tryParseLisp(txt)
			if (!(alEq(alAt(pr, 0), alSym("ok")))) {
				return nil
			} else {
				acc := xacRunShadowScan(alAt(pr, 1), stringDowncase(fn), []any{nil, nil, nil, nil})
				return (alTruthy(alAt(acc, 0)) &&
					alTruthy(alAt(acc, 1)) &&
					((!(alTruthy(alAt(acc, 2)))) || alTruthy(alAt(acc, 3))))
			}
		}
	}
}

// Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files, optionally permitting legal POSIX tab/LF/CR bytes.
// !caps: (!fs-ro !exec !try)
func xacValidateOutPathEx(opts XacOpts, flag string, outP any, compiler string, allowWsCtrl bool) any {
	if (outP == nil) {
		return nil
	} else if ((alLen(outP) == 0) ||
		alTruthy(func() any { if alTruthy(allowWsCtrl) { return xacHasBadCtrlP(outP) }; return xacHasBadPathCtrlP(outP) }())) {
		return alCat("invalid ", flag, " path: ", outP)
	} else {
		shit := xacPathSymlinkHitEx(outP, allowWsCtrl)
		if (!(shit == nil)) {
			return alCat("Security error: refusing symlinked ", flag, " path: ", shit)
		} else if alTruthy(xacBuildOutputAliasP(opts, outP, compiler)) {
			return alCat(flag, " aliases a compiler input")
		} else if alTruthy(func() any {
			st := xacTryStat(outP)
			return alAnd(st, func() any { return nth(3, st) })
		}()) {
			return alCat(flag, " path is a directory: ", outP)
		} else if alTruthy(func() any {
			lst := xacTryLstat(outP)
			return alAnd(lst, func() any { return (!((nth(2, lst) & 61440) == 32768)) })
		}()) {
			return alCat("Security error: refusing non-regular ", flag, " path: ", outP)
		} else {
			return nil
		}
	}
}

// Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files.
// !caps: (!fs-ro !exec !try)
func xacValidateOutPath(opts XacOpts, flag string, outP any, compiler string) any {
	return xacValidateOutPathEx(opts, flag, outP, compiler, nil)
}

// Validate all active object/link/header output paths and check for output-to-header aliasing.
// !caps: (!fs-ro !exec !try)
func xacValidateObjOutputs(opts XacOpts, compiler string) any {
	outObj := alGet(opts, "out-obj")
	linkExe := alGet(opts, "link-exe")
	linkShared := alGet(opts, "link-shared")
	linkStatic := alGet(opts, "link-staticlib")
	hdr := alGet(opts, "emit-header")
	primary := alOr(
		outObj,
		func() any {
			return alOr(linkExe, func() any { return alOr(linkShared, func() any { return linkStatic }) })
		},
	)
	e1 := xacValidateOutPath(opts, "--out-obj", outObj, compiler)
	e2 := func() any { if alTruthy(e1) { return e1 }; return xacValidateOutPath(opts, "--link-exe", linkExe, compiler) }()
	e3 := func() any { if alTruthy(e2) { return e2 }; return xacValidateOutPath(opts, "--link-shared", linkShared, compiler) }()
	e4 := func() any { if alTruthy(e3) { return e3 }; return xacValidateOutPath(opts, "--link-staticlib", linkStatic, compiler) }()
	mm := alGet(opts, "emit-modulemap")
	e5 := func() any { if alTruthy(e4) { return e4 }; return xacValidateOutPath(opts, "--emit-header", hdr, compiler) }()
	e6 := func() any { if alTruthy(e5) { return e5 }; return xacValidateOutPath(opts, "--emit-modulemap", mm, compiler) }()
	if (!(e6 == nil)) {
		return e6
	} else if (alTruthy(xacWasmFlagsP(opts)) && (!(alTruthy(xacWasmTargetP(opts)) && (!(outObj == nil))))) {
		return "--wasm-* flags require --target wasm32-unknown-unknown or wasm32-wasi with --out-obj <path.wasm>"
	} else if (alTruthy(alGet(opts, "wasm-import-memory")) &&
		(!(alEqual(alGet(opts, "target"), "wasm32-unknown-unknown")))) {
		return "--wasm-import-memory requires --target wasm32-web (wasm32-unknown-unknown)"
	} else if (!(xacSonameErr(opts) == nil)) {
		return xacSonameErr(opts)
	} else if ((!(hdr == nil)) && (!(primary == nil)) && alTruthy(xacFsPathsAliasP(hdr, primary))) {
		return "--emit-header path aliases the primary build output"
	} else if ((!(mm == nil)) && (!(primary == nil)) && alTruthy(xacFsPathsAliasP(mm, primary))) {
		return "--emit-modulemap path aliases the primary build output"
	} else if ((!(mm == nil)) && (!(hdr == nil)) && alTruthy(xacFsPathsAliasP(mm, hdr))) {
		return "--emit-modulemap path aliases the --emit-header path"
	} else {
		return nil
	}
}

// Run opt-in static warnings (`--warn=...`) on `file-p`, emitting stderr/JSON output and failing under `-Werror`.
// local
// !caps: (!io !fs !exec !try)
func xacRunStaticWarnings(opts XacOpts, fileP string, t0 int64) XacResult[any] {
	mask := alMapGetOr(opts, "warn-mask", 0)
	if (mask == 0) {
		return alCons(true, opts)
	} else {
		rd := xaTry(
			func() any {
				return readFile(fileP)
			},
		)
		src := func() any { if (alEq(alAt(rd, 0), alSym("ok")) && stringp(alAt(rd, 1))) { return alAt(rd, 1) }; return "" }()
		ws := xacWarnAnalyzeSrc(src, mask)
		wjson := xacWarnJsonArray(fileP, ws, nil)
		if (ws == nil) {
			return alCons(true, func() any { if alTruthy(alGet(opts, "json")) { return alPut(opts, "warn-json", "[]") }; return opts }())
		} else if alTruthy(alGet(opts, "warn-error")) {
			if alTruthy(alGet(opts, "json")) {
				ms := xacFormatMs((sysTimeNs() - t0))
				print(alCat("{\"ok\":false,\"stage\":\"compile\",\"error\":\"warnings treated as errors (-Werror)\",\"warnings\":", wjson, ",\"ms\":", ms, "}"))
			} else {
				xacWriteStderr(xacWarnFormatText(fileP, src, ws, xacDiagPlainP(opts), nil))
				xacWriteStderr("xa_cli: error: warnings treated as errors (-Werror)\n")
			}
			return alCons(nil, 1)
		} else {
			if (!(alTruthy(alGet(opts, "json")))) {
				xacWriteStderr(xacWarnFormatText(fileP, src, ws, xacDiagPlainP(opts), nil))
			}
			return alCons(true, func() any { if alTruthy(alGet(opts, "json")) { return alPut(opts, "warn-json", wjson) }; return opts }())
		}
	}
}

// Top-level compile mode dispatcher with optional precomputed sys-stat tuple for --file.
// local
// !caps: (!io !fs !net !exec !try)
func xacDoCompileSt(opts XacOpts, selfDir string, t0 int64, cachedFileSt any) int64 {
	if alTruthy(xacFreestandingTargetP(opts)) {
		return xacDispatchFreestanding(opts, selfDir, t0)
	} else {
		fileP := alGet(opts, "file")
		manP := alGet(opts, "manifest")
		fileSt := func() any { if (fileP == nil) { return nil }; return alOr(cachedFileSt, func() any { return xacTryStat(fileP) }) }()
		if (alTruthy(alGet(opts, "sandbox")) || alTruthy(alGet(opts, "safe-jit"))) {
			return xacErrOpts(opts, "cli", "--sandbox and --safe-jit require --jit-aln <path>", 1, t0)
		} else if (!(xacDebugInfoErr(opts) == nil)) {
			return xacErrOpts(opts, "cli", xacDebugInfoErr(opts), 1, t0)
		} else if (!(xacO0ConflictErr(opts) == nil)) {
			return xacErrOpts(opts, "cli", xacO0ConflictErr(opts), 1, t0)
		} else if ((!(alGet(opts, "gc-max-heap") == nil)) && alTruthy(xacWasmTargetP(opts))) {
			return xacErrOpts(
				opts,
				"cli",
				"--gc-max-heap is not supported on wasm32 targets (use --wasm-max-pages <N>)",
				1,
				t0,
			)
		} else if ((!(alGet(opts, "gc-max-heap") == nil)) &&
			(alTruthy(xacObjModeP(opts)) || (!alTruthy(xacElfExeTargetP(opts))))) {
			return xacErrOpts(
				opts,
				"cli",
				"--gc-max-heap applies to native ELF executables (set ALIEN_MAX_HEAP=<bytes> at runtime for libraries)",
				1,
				t0,
			)
		} else if ((fileP == nil) && (manP == nil)) {
			return xacErrOpts(
				opts,
				"cli",
				"provide --file <path>, --aln-manifest <path>, --jit-aln <path>, --compile-daemon, or --assemble <dir>",
				1,
				t0,
			)
		} else if ((!(fileP == nil)) && (!alTruthy(xacStatRegularP(fileSt)))) {
			return xacErrOpts(opts, "cli", alCat("input file not found: ", fileP), 1, t0)
		} else if ((!(manP == nil)) && (!alTruthy(xacRegularFileP(manP)))) {
			return xacErrOpts(opts, "cli", alCat("manifest file not found: ", manP), 1, t0)
		} else if ((!(fileP == nil)) && alTruthy(xacRunShadowedP(fileP, alGet(opts, "run")))) {
			return xacErrOpts(
				opts,
				"run",
				alCat("--run ", alGet(opts, "run"), " would run xa-cli-main instead: the program exports xa-cli-main, which owns argv", " and ignores --call (pass --run xa-cli-main to run the script entry, or use --jit-aln to call ", alGet(opts, "run"), ")"),
				1,
				t0,
			)
		} else {
			dupErr := func() any { if (manP == nil) { return nil }; return xacManifestDupErr(manP, (alGet(opts, "xao-cache") == nil)) }()
			if stringp(dupErr) {
				return xacErrOpts(opts, "compile", dupErr, 1, t0)
			} else {
				libErr := xacValidateLibDir(opts)
				if (!(libErr == nil)) {
					return xacErrOpts(opts, "cli", libErr, 1, t0)
				} else {
					return xacLetOkWith(
						e(xacErrOpts(opts, "compile", e, 1, t0)),
						(compPair(xacResolveCompilerSt(opts, selfDir)))(),
						func() any {
							compiler := alHead(compPair)
							compSt := alTail(compPair)
							binary := alGet(opts, "bin")
							objErr := xacValidateObjOutputs(opts, compiler)
							binErr := func() any {
								if (!(objErr == nil)) {
									return nil
								} else if alTruthy(xacBuildOutputAliasWithStP(opts, binary, compiler, compSt, fileSt)) {
									return "output aliases a compiler input"
								} else {
									return xacValidateOutPathEx(opts, "--out-elf", binary, compiler, true)
								}
							}()
							if (!(objErr == nil)) {
								return xacErrOpts(opts, "compile", objErr, 1, t0)
							} else if (!(binErr == nil)) {
								return xacErrOpts(opts, "compile", binErr, 1, t0)
							} else if alTruthy(fileP) {
								wr := xacRunStaticWarnings(opts, fileP, t0)
								if alTruthy(alHead(wr)) {
									return xacDoCompileFileEx(alTail(wr), fileP, compiler, selfDir, t0, true)
								} else {
									return alTail(wr)
								}
							} else {
								return xacDoCompileWith(opts, compiler, selfDir, t0)
							}
						}(),
					)
				}
			}
		}
	}
}

// Top-level compile mode dispatcher: validate inputs, duplicate definitions, --lib-dir, --run shadowing and output aliasing before building.
// !caps: (!io !fs !net !exec !try)
func xacDoCompile(opts XacOpts, selfDir string, t0 int64) int64 {
	return xacDoCompileSt(opts, selfDir, t0, nil)
}

// The limits are spliced unquoted into the daemon request: digits only, positive, no bignums.
func xacEvalLimitOkP(s any) bool {
	return (alTruthy(xacPosUintStr(s)) && (alLen(s) <= 18))
}

// Resolve and authenticate the local endpoint, then require the daemon to run the selected compiler build before
// sending the eval request: a daemon left over from a replaced compiler would otherwise evaluate with the stale build
// (`--fast` builds cold in that case).
// local
// !caps: (!fs-ro !exec !try)
func xacEvalRpc(opts XacOpts, compiler string, req string) XacResult[string] {
	return xacLetOk(
		(endpoint(xacDaemonClientEndpoint(opts, compiler)))(),
		func() any {
			sock := alHead(endpoint)
			idr := xacUxRpc(sock, "(identity)", "7s", "7000")
			if (alHead(idr) == nil) {
				return idr
			} else if alTruthy(xacDaemonIdentityMatchesP(idr, alTail(endpoint))) {
				return xacUxRpc(sock, req, "7s", "7000")
			} else {
				return alCons(nil, "the daemon runs a different compiler build (restart it: --daemon-stop, then --daemon-start)")
			}
		}(),
	)
}

// Handle --eval-fast: validate limits/syntax, check daemon socket trust and compiler identity, and run a sandboxed
// eval RPC over AF_UNIX.
// !caps: (!io !fs !net !exec !try)
func xacDoEvalFast(opts XacOpts, selfDir string, t0 int64) int64 {
	fnName := alGet(opts, "run")
	if (fnName == nil) {
		return xacErrOpts(opts, "eval-fast", "--eval-fast requires --run <fn>", 1, t0)
	} else {
		codeStr := alGet(opts, "eval-fast")
		argsStr := alMapGetOr(opts, "args", "()")
		capsStr := alMapGetOr(opts, "caps", "none")
		maxBytes := alMapGetOr(opts, "max-bytes", "1048576")
		maxSteps := alMapGetOr(opts, "max-steps", "1000000")
		if (alLen(codeStr) > 1048576) {
			return xacErrOpts(opts, "eval-fast", "eval-fast expression exceeds 1048576 byte limit", 1, t0)
		} else if (alLen(argsStr) > 1048576) {
			return xacErrOpts(opts, "eval-fast", "eval-fast --args exceeds 1048576 byte limit", 1, t0)
		} else if (!(alTruthy(xacEvalLimitOkP(maxBytes)) && alTruthy(xacEvalLimitOkP(maxSteps)))) {
			return xacErrOpts(
				opts,
				"eval-fast",
				"--max-bytes and --max-steps must be positive decimal integers (at most 18 digits)",
				1,
				t0,
			)
		} else if (alTruthy(xacHasBadCtrlP(codeStr)) ||
			alTruthy(xacHasBadCtrlP(fnName)) ||
			alTruthy(xacHasBadCtrlP(argsStr)) ||
			alTruthy(xacHasBadCtrlP(capsStr))) {
			return xacErrOpts(opts, "eval-fast", "unsafe control character in eval-fast input", 1, t0)
		} else {
			return xacLetOkWith(
				e(xacErrOpts(opts, "eval-fast", alCat("parse error: ", e), 1, t0)),
				_pchk(xacParseLisp(codeStr))(),
				func() any {
					noTcPart := func() any {
						if alTruthy(alGet(opts, "no-typecheck")) {
							return " t"
						} else if alTruthy(alGet(opts, "strict-types")) {
							return " strict"
						} else {
							return ""
						}
					}()
					req := bytesConcat(
						[]any{
							"(eval ",
							xacLispStr(codeStr),
							" ",
							xacLispStr(fnName),
							" ",
							xacLispStr(argsStr),
							" ",
							xacLispStr(capsStr),
							" ",
							maxBytes,
							" ",
							maxSteps,
							noTcPart,
							")",
						},
					)
					return xacLetOkWith(
						e(
							xacErrOpts(
								opts,
								"eval-fast",
								func() any { if alEqual(e, "daemon not running") { return "eval-fast requires a running daemon (run --daemon-start first)" }; return e }(),
								1,
								t0,
							),
						),
						(compiler(xacResolveCompiler(opts, selfDir)))(rep(xacEvalRpc(opts, compiler, req))),
						func() any {
							if alTruthy(xacStartsWithP(rep, "OK ")) {
								valS := alSub(rep, 3, alLen(rep))
								ms := xacFormatMs((sysTimeNs() - t0))
								if alTruthy(alGet(opts, "json")) {
									print(
										bytesConcat(
											[]any{
												"{\"ok\":true,\"stage\":\"eval-fast\",\"fn\":",
												xacJsonStr(fnName),
												",\"result\":",
												xacJsonStr(valS),
												",\"ms\":",
												ms,
												"}",
											},
										),
									)
								} else {
									print(valS)
								}
								return 0
							} else if alTruthy(xacStartsWithP(rep, "ERR ")) {
								emsg := alSub(rep, 4, alLen(rep))
								if alTruthy(alGet(opts, "json")) {
									return xacEmitJsonErrFn("eval-fast", emsg, fnName, 1, t0)
								} else {
									xacWriteStderr(alCat("xa_cli: error: ", emsg, "\n"))
									return 1
								}
							} else {
								return xacErrOpts(opts, "eval-fast", alCat("unexpected daemon reply: ", rep), 1, t0)
							}
						}(),
					)
				}(),
			)
		}
	}
}

// Locate a trusted Lean 4 executable in PATH or owner-verified ~/.local/~/.elan directories.
// !caps: (!fs-ro !exec !try)
func xacProbeLeanExe() any {
	shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi"
	ex := sysExec([]any{"/bin/sh", "-c", shCmd}, "")
	out := xacTrim(nth(1, ex))
	if ((alLen(out) > 0) && alTruthy(xacExecutableP(out))) {
		return out
	} else {
		return nil
	}
}

// Tail-recursively count occurrences of a single byte value in text using bytes-find-byte.
func xacCountByteLoop(text string, b int64, pos int64, acc int64) int64 {
	hit := bytesFindByte(text, pos, b)
	if (hit < 0) {
		return acc
	} else {
		return xacCountByteLoop(text, b, alWrap((hit + 1)), alWrap((acc + 1)))
	}
}

// Tail-recursively count non-overlapping occurrences of a multi-byte substring.
func xacCountSubstrLoop(text string, needle string, pos int64, nlen int64, acc int64) int64 {
	hit := stringFind(text, needle, pos)
	if (hit < 0) {
		return acc
	} else {
		return xacCountSubstrLoop(text, needle, (hit + nlen), nlen, (acc + 1))
	}
}

// Count occurrences of needle in text, dispatching single-byte needles to the fast byte scanner.
func xacCountSubstr(text any, needle any) int64 {
	if ((text == nil) || (needle == nil) || (alLen(needle) == 0)) {
		return 0
	} else if (alLen(needle) == 1) {
		return xacCountByteLoop(text, alAt(needle, 0), 0, 0)
	} else {
		return xacCountSubstrLoop(text, needle, 0, alLen(needle), 0)
	}
}

// Count lines in a text buffer for verification summary metrics.
func xacCountLines(text any) int64 {
	if ((text == nil) || (alLen(text) == 0)) {
		return 0
	} else {
		nls := xacCountSubstr(text, "\n")
		if (alAt(text, -1) == 10) {
			return nls
		} else {
			return (nls + 1)
		}
	}
}

// Check whether a byte can start a Lean 4 identifier (ASCII letter or underscore).
func xacLeanIdentStartP(c int64) bool {
	return (((c >= 97) && (c <= 122)) || ((c >= 65) && (c <= 90)) || (c == 95))
}

// Check whether a byte can continue a Lean 4 identifier (alphanumeric, underscore, or prime).
func xacLeanIdentCharP(c int64) bool {
	return (((c >= 97) && (c <= 122)) ||
		((c >= 65) && (c <= 90)) ||
		((c >= 48) && (c <= 57)) ||
		(c == 95) ||
		(c == 39))
}

// Advance past a Lean 4 character literal (including escapes and UTF-8 code points) when scanning Lean source.
func xacLeanSkipChar(s string, i int64, n int64) int64 {
	if (i >= n) {
		return i
	} else {
		c := alAt(s, i)
		if ((c == 39) || (c == 10) || (c == 13)) {
			return i
		} else if (c == 92) {
			if (alWrap((i + 1)) >= n) {
				return i
			} else {
				e1 := alAt(s, alWrap((i + 1)))
				closePos := func() any {
					if (e1 == 120) {
						return alWrap((i + 4))
					} else if (e1 == 117) {
						return alWrap((i + 6))
					} else if (e1 == 85) {
						return alWrap((i + 10))
					} else {
						return alWrap((i + 2))
					}
				}()
				if ((closePos < n) && (alAt(s, closePos) == 39)) {
					return alWrap((closePos + 1))
				} else {
					return i
				}
			}
		} else {
			w := func() any {
				if (c < 128) {
					return 1
				} else if ((c >= 192) && (c < 224)) {
					return 2
				} else if ((c >= 224) && (c < 240)) {
					return 3
				} else if (c >= 240) {
					return 4
				} else {
					return 1
				}
			}()
			closePos := alWrap((i + w))
			if ((closePos < n) && (alAt(s, closePos) == 39)) {
				return alWrap((closePos + 1))
			} else {
				return i
			}
		}
	}
}

// Identify Lean 4 soundness-bypassing tokens (sorry, admit, sorryAx, axiom, opaque, unsafe, extern, partial, native_decide).
// Extraction leaves unmodelled results to an explicit AValModel, so no `opaque` constant is ever legitimate output.
func xacLeanForbiddenTokP(tok string) bool {
	return (alEqual(tok, "sorry") ||
		alEqual(tok, "admit") ||
		alEqual(tok, "sorryAx") ||
		alEqual(tok, "axiom") ||
		alEqual(tok, "opaque") ||
		alEqual(tok, "unsafe") ||
		alEqual(tok, "implemented_by") ||
		alEqual(tok, "extern") ||
		alEqual(tok, "partial") ||
		alEqual(tok, "native_decide"))
}

// Scan Lean 4 output lines for any case-insensitive 'warning:' diagnostic.
func xacHasLeanWarningLoop(text string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		nl := xacFindNl(text, i, n)
		line := stringDowncase(alSub(text, i, nl))
		nxt := func() any { if (nl < n) { return alWrap((nl + 1)) }; return n }()
		if alTruthy(xacStrContainsP(line, "warning:")) {
			return true
		} else {
			return xacHasLeanWarningLoop(text, nxt, n)
		}
	}
}

// Return true if Lean 4 kernel output contains any warning line.
func xacHasLeanWarningP(text any) bool {
	if (text == nil) {
		return nil
	} else {
		return xacHasLeanWarningLoop(text, 0, alLen(text))
	}
}

// Skip from '--' through the end of the current line in Lean 4 source.
func xacLeanSkipLineComment(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else if (alAt(s, i) == 10) {
		return alWrap((i + 1))
	} else {
		return xacLeanSkipLineComment(s, alWrap((i + 1)), n)
	}
}

// Skip nested Lean 4 '/- ... -/' block comments while tracking nesting depth.
func xacLeanSkipBlockComment(s string, i int64, n int64, depth int64) int64 {
	if ((i >= n) || (depth <= 0)) {
		return i
	} else {
		c := alAt(s, i)
		if ((c == 47) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 45)) {
			return xacLeanSkipBlockComment(s, alWrap((i + 2)), n, alWrap((depth + 1)))
		} else if ((c == 45) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 47)) {
			return xacLeanSkipBlockComment(s, alWrap((i + 2)), n, alWrap((depth - 1)))
		} else {
			return xacLeanSkipBlockComment(s, alWrap((i + 1)), n, depth)
		}
	}
}

// Skip a double-quoted Lean 4 string literal, respecting backslash escapes.
func xacLeanSkipStr(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else {
		c := alAt(s, i)
		if (c == 34) {
			return alWrap((i + 1))
		} else if (c == 92) {
			return xacLeanSkipStr(s, alWrap((i + 2)), n)
		} else {
			return xacLeanSkipStr(s, alWrap((i + 1)), n)
		}
	}
}

// Scan inside an interpolated Lean 4 s!"..." string until closing quote or an embedded '{' expression.
func xacLeanSkipInterpStr(s string, i int64, n int64) struct{ Head bool; Tail int64 } {
	if (i >= n) {
		return struct{ Head bool; Tail int64 }{Head: nil, Tail: n}
	} else {
		c := alAt(s, i)
		if (c == 34) {
			return struct{ Head bool; Tail int64 }{Head: nil, Tail: alWrap((i + 1))}
		} else if (c == 92) {
			return xacLeanSkipInterpStr(s, alWrap((i + 2)), n)
		} else if (c == 123) {
			return struct{ Head bool; Tail int64 }{Head: true, Tail: alWrap((i + 1))}
		} else {
			return xacLeanSkipInterpStr(s, alWrap((i + 1)), n)
		}
	}
}

// Count leading '#' delimiters of a Lean 4 raw string literal r#"..."#.
func xacLeanCountHashes(s string, i int64, n int64, cnt int64) struct{ Head int64; Tail int64 } {
	if ((i < n) && (alAt(s, i) == 35)) {
		return xacLeanCountHashes(s, alWrap((i + 1)), n, alWrap((cnt + 1)))
	} else {
		return struct{ Head int64; Tail int64 }{Head: cnt, Tail: i}
	}
}

// Check whether the exact closing count of '#' characters immediately follows a raw string quote.
func xacLeanMatchHashesP(s string, i int64, n int64, rem int64) bool {
	if (rem <= 0) {
		return true
	} else if (i >= n) {
		return nil
	} else if (alAt(s, i) == 35) {
		return xacLeanMatchHashesP(s, alWrap((i + 1)), n, alWrap((rem - 1)))
	} else {
		return nil
	}
}

// Advance past a Lean 4 raw string literal matching its opening '#' count.
func xacLeanSkipRawStr(s string, i int64, n int64, hashes int64) int64 {
	if (i >= n) {
		return n
	} else if ((alAt(s, i) == 34) && alTruthy(xacLeanMatchHashesP(s, alWrap((i + 1)), n, hashes))) {
		return alWrap((alWrap((i + 1)) + hashes))
	} else {
		return xacLeanSkipRawStr(s, alWrap((i + 1)), n, hashes)
	}
}

// Scan to the end of a Lean 4 identifier token starting at index i.
func xacLeanScanIdentEnd(s string, i int64, n int64) int64 {
	if ((i < n) && alTruthy(xacLeanIdentCharP(alAt(s, i)))) {
		return xacLeanScanIdentEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Source reader: the compiler's own pure try-parse-lisp (authoritative; same grammar every mode compiles with), adapted
// to the (ok-flag . forms-or-message) convention used here.
// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
func xacLcFirst(msg any) any {
	if (stringp(msg) && (alLen(msg) > 0)) {
		return alCat(stringDowncase(alSub(msg, 0, 1)), alSub(msg, 1, alLen(msg)))
	} else {
		return msg
	}
}

// Parse Alien source via pure try-parse-lisp, normalizing errors to (nil . msg) without requiring !try.
func xacParseLisp(src string) XacResult[any] {
	r := tryParseLisp(src)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alCons(true, alAt(r, 1))
	} else {
		return alCons(nil, xacLcFirst(alAt(r, 1)))
	}
}

// Check whether a byte is Alien Lisp whitespace (space, tab, LF, CR).
func xacIsWs(cc int64) bool {
	return ((cc == 32) || (cc == 9) || (cc == 10) || (cc == 13))
}

// Skip whitespace and `;...\n` comments in raw Alien source bytes.
// local
func xacFsSkipWs(s string, i int64, n int64) int64 {
	p := bytesSkipWs(s, i)
	if ((p < n) && (alAt(s, p) == 59)) {
		nl := bytesFindByte(s, alWrap((p + 1)), 10)
		if (nl < 0) {
			return n
		} else {
			return xacFsSkipWs(s, alWrap((nl + 1)), n)
		}
	} else {
		return p
	}
}

// Skip a `"..."` or `|...|` literal body starting after the opening quote `q`, returning index after closing `q` or -1.
// local
func xacFsSkipLit(s string, i int64, n int64, q int64) int64 {
	if (i >= n) {
		return -1
	} else {
		c := alAt(s, i)
		if (c == 92) {
			if (alWrap((i + 1)) < n) {
				return xacFsSkipLit(s, alWrap((i + 2)), n, q)
			} else {
				return -1
			}
		} else if (c == q) {
			return alWrap((i + 1))
		} else {
			return xacFsSkipLit(s, alWrap((i + 1)), n, q)
		}
	}
}

// Skip balanced `(...)` bytes starting at `i` with open `depth`, returning index after matching `)` or -1 on syntax/dot edge cases.
// local
func xacFsSkipBalanced(s string, i int64, n int64, depth int64) int64 {
	if (i >= n) {
		return -1
	} else {
		c := alAt(s, i)
		if ((c == 32) || (c == 9) || (c == 10) || (c == 13)) {
			return xacFsSkipBalanced(s, bytesSkipWs(s, i), n, depth)
		} else if (c == 59) {
			nl := bytesFindByte(s, alWrap((i + 1)), 10)
			if (nl < 0) {
				return -1
			} else {
				return xacFsSkipBalanced(s, alWrap((nl + 1)), n, depth)
			}
		} else if (c == 34) {
			e := xacFsSkipLit(s, alWrap((i + 1)), n, 34)
			if (e < 0) {
				return -1
			} else {
				return xacFsSkipBalanced(s, e, n, depth)
			}
		} else if (c == 124) {
			e := xacFsSkipLit(s, alWrap((i + 1)), n, 124)
			if (e < 0) {
				return -1
			} else {
				return xacFsSkipBalanced(s, e, n, depth)
			}
		} else if (c == 40) {
			return xacFsSkipBalanced(s, alWrap((i + 1)), n, alWrap((depth + 1)))
		} else if (c == 41) {
			if (depth <= 1) {
				return alWrap((i + 1))
			} else {
				return xacFsSkipBalanced(s, alWrap((i + 1)), n, alWrap((depth - 1)))
			}
		} else if ((c == 39) || (c == 96) || (c == 44)) {
			j := func() any { if ((c == 44) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 64)) { return alWrap((i + 2)) }; return alWrap((i + 1)) }()
			q := xacFsSkipWs(s, j, n)
			if ((q >= n) || (alAt(s, q) == 41)) {
				return -1
			} else {
				return xacFsSkipBalanced(s, j, n, depth)
			}
		} else if (c == 35) {
			if ((alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 40)) {
				return xacFsSkipBalanced(s, alWrap((i + 2)), n, alWrap((depth + 1)))
			} else {
				e := bytesScanAtom(s, i)
				if (e <= i) {
					return -1
				} else {
					return xacFsSkipBalanced(s, e, n, depth)
				}
			}
		} else {
			e := bytesScanAtom(s, i)
			if ((alWrap((e - i)) == 1) && (c == 46)) {
				return -1
			} else {
				return xacFsSkipBalanced(s, e, n, depth)
			}
		}
	}
}

// Skip one S-expression datum starting at non-whitespace `i`, returning index after datum or -1 on malformed input.
// local
func xacFsSkipDatum(s string, i int64, n int64) int64 {
	p := xacFsSkipWs(s, i, n)
	if (p >= n) {
		return -1
	} else {
		c := alAt(s, p)
		if (c == 41) {
			return -1
		} else if (c == 40) {
			return xacFsSkipBalanced(s, alWrap((p + 1)), n, 1)
		} else if (c == 34) {
			return xacFsSkipLit(s, alWrap((p + 1)), n, 34)
		} else if (c == 124) {
			return xacFsSkipLit(s, alWrap((p + 1)), n, 124)
		} else if ((c == 39) || (c == 96)) {
			return xacFsSkipDatum(s, alWrap((p + 1)), n)
		} else if (c == 44) {
			nx := func() any { if ((alWrap((p + 1)) < n) && (alAt(s, alWrap((p + 1))) == 64)) { return alWrap((p + 2)) }; return alWrap((p + 1)) }()
			return xacFsSkipDatum(s, nx, n)
		} else if ((c == 35) && (alWrap((p + 1)) < n) && (alAt(s, alWrap((p + 1))) == 40)) {
			return xacFsSkipBalanced(s, alWrap((p + 2)), n, 1)
		} else {
			e := bytesScanAtom(s, p)
			if ((e <= p) || ((alWrap((e - p)) == 1) && (c == 46))) {
				return -1
			} else {
				return e
			}
		}
	}
}

// Parse a single isolated `(import ...)` slice with `xac-parse-lisp` and validate it via `xac-check-import-form`.
// local
func xacFsParseImport(slice string, curMod any, seen XacStrset, impsRev XacStrlist) []any {
	pr := xacParseLisp(slice)
	if (!(alTruthy(alHead(pr)) && pairp(alTail(pr)) && (alTail(alTail(pr)) == nil))) {
		return []any{alSym("fallback"), nil, nil}
	} else {
		ir := xacCheckImportForm(alHead(alTail(pr)), curMod, seen, impsRev)
		if alTruthy(alHead(ir)) {
			return []any{alSym("ok"), alHead(alTail(ir)), alTail(alTail(ir))}
		} else {
			return []any{alSym("err"), alTail(ir), nil}
		}
	}
}

// Scan immediate children of `(module <name> ...)` for `(import ...)` forms without constructing a full AST.
// local
func xacFsModBody(s string, i int64, n int64, curMod string, seen XacStrset, impsRev XacStrlist) []any {
	p := xacFsSkipWs(s, i, n)
	if (p >= n) {
		return []any{alSym("fallback"), 0, nil, nil}
	} else {
		c := alAt(s, p)
		if (c == 41) {
			return []any{alSym("ok"), alWrap((p + 1)), seen, impsRev}
		} else if (c == 40) {
			hp := xacFsSkipWs(s, alWrap((p + 1)), n)
			if (hp >= n) {
				return []any{alSym("fallback"), 0, nil, nil}
			} else {
				hc := alAt(s, hp)
				if (hc == 124) {
					return []any{alSym("fallback"), 0, nil, nil}
				} else if ((hc == 41) || (hc == 40) || (hc == 34) || (hc == 39) || (hc == 96) || (hc == 44) || (hc == 35)) {
					end := xacFsSkipBalanced(s, alWrap((p + 1)), n, 1)
					if (end < 0) {
						return []any{alSym("fallback"), 0, nil, nil}
					} else {
						return xacFsModBody(s, end, n, curMod, seen, impsRev)
					}
				} else {
					he := bytesScanAtom(s, hp)
					hlen := alWrap((he - hp))
					hd := func() any { if (hlen == 6) { return stringDowncase(alSub(s, hp, he)) }; return "" }()
					if alEqual(hd, "module") {
						return []any{alSym("fallback"), 0, nil, nil}
					} else if alEqual(hd, "import") {
						end := xacFsSkipBalanced(s, he, n, 1)
						if (end < 0) {
							return []any{alSym("fallback"), 0, nil, nil}
						} else {
							ir := xacFsParseImport(alSub(s, p, end), curMod, seen, impsRev)
							if alEq(alAt(ir, 0), alSym("ok")) {
								return xacFsModBody(s, end, n, curMod, alAt(ir, 1), alAt(ir, 2))
							} else if alEq(alAt(ir, 0), alSym("err")) {
								return []any{alSym("err"), 0, alAt(ir, 1), nil}
							} else {
								return []any{alSym("fallback"), 0, nil, nil}
							}
						}
					} else {
						end := xacFsSkipBalanced(s, he, n, 1)
						if (end < 0) {
							return []any{alSym("fallback"), 0, nil, nil}
						} else {
							return xacFsModBody(s, end, n, curMod, seen, impsRev)
						}
					}
				}
			}
		} else {
			end := xacFsSkipDatum(s, p, n)
			if (end < 0) {
				return []any{alSym("fallback"), 0, nil, nil}
			} else {
				return xacFsModBody(s, end, n, curMod, seen, impsRev)
			}
		}
	}
}

// Scan top-level forms in raw source bytes, extracting inline module names, imports, and single-module flag without full AST allocation.
// local
func xacFsTop(s string, i int64, n int64, inlines XacStrset, seen XacStrset, impsRev XacStrlist, topCnt int64, firstMod bool) []any {
	p := xacFsSkipWs(s, i, n)
	if (p >= n) {
		return []any{
			alSym("ok"),
			inlines,
			reverse(impsRev),
			alAnd((topCnt == 1), func() any { return firstMod }),
		}
	} else {
		c := alAt(s, p)
		if (c == 41) {
			return []any{alSym("fallback"), nil, nil, nil}
		} else if (c == 40) {
			hp := xacFsSkipWs(s, alWrap((p + 1)), n)
			if (hp >= n) {
				return []any{alSym("fallback"), nil, nil, nil}
			} else {
				hc := alAt(s, hp)
				if (hc == 124) {
					return []any{alSym("fallback"), nil, nil, nil}
				} else if ((hc == 41) || (hc == 40) || (hc == 34) || (hc == 39) || (hc == 96) || (hc == 44) || (hc == 35)) {
					end := xacFsSkipBalanced(s, alWrap((p + 1)), n, 1)
					if (end < 0) {
						return []any{alSym("fallback"), nil, nil, nil}
					} else {
						return xacFsTop(s, end, n, inlines, seen, impsRev, alWrap((topCnt + 1)), firstMod)
					}
				} else {
					he := bytesScanAtom(s, hp)
					hlen := alWrap((he - hp))
					hd := func() any { if (hlen == 6) { return stringDowncase(alSub(s, hp, he)) }; return "" }()
					if alEqual(hd, "import") {
						end := xacFsSkipBalanced(s, he, n, 1)
						if (end < 0) {
							return []any{alSym("fallback"), nil, nil, nil}
						} else {
							ir := xacFsParseImport(alSub(s, p, end), nil, seen, impsRev)
							if alEq(alAt(ir, 0), alSym("ok")) {
								return xacFsTop(s, end, n, inlines, alAt(ir, 1), alAt(ir, 2), alWrap((topCnt + 1)), firstMod)
							} else if alEq(alAt(ir, 0), alSym("err")) {
								return []any{alSym("err"), alAt(ir, 1), nil, nil}
							} else {
								return []any{alSym("fallback"), nil, nil, nil}
							}
						}
					} else if alEqual(hd, "module") {
						np := xacFsSkipWs(s, he, n)
						nc := func() any { if (np < n) { return alAt(s, np) }; return 0 }()
						if ((np >= n) ||
							alTruthy(xacIsDelim(nc)) ||
							(nc == 34) ||
							(nc == 124) ||
							(nc == 39) ||
							(nc == 96) ||
							(nc == 44)) {
							return []any{alSym("fallback"), nil, nil, nil}
						} else {
							ne := bytesScanAtom(s, np)
							npr := xacParseLisp(alSub(s, np, ne))
							msym := func() any {
								if (alTruthy(alHead(npr)) &&
									pairp(alTail(npr)) &&
									(alTail(alTail(npr)) == nil) &&
									symbolp(alHead(alTail(npr))) &&
									(!(alHead(alTail(npr)) == nil))) {
									return alHead(alTail(npr))
								} else {
									return nil
								}
							}()
							if (msym == nil) {
								return []any{alSym("fallback"), nil, nil, nil}
							} else {
								mnm := alStr(msym)
								mb := xacFsModBody(s, ne, n, mnm, seen, impsRev)
								if alEq(alAt(mb, 0), alSym("ok")) {
									return xacFsTop(
										s,
										alAt(mb, 1),
										n,
										alPut(inlines, mnm, true),
										alAt(mb, 2),
										alAt(mb, 3),
										alWrap((topCnt + 1)),
										alOr(firstMod, func() any { return (topCnt == 0) }),
									)
								} else if alEq(alAt(mb, 0), alSym("err")) {
									return []any{alSym("err"), alAt(mb, 2), nil, nil}
								} else {
									return []any{alSym("fallback"), nil, nil, nil}
								}
							}
						}
					} else {
						end := xacFsSkipBalanced(s, he, n, 1)
						if (end < 0) {
							return []any{alSym("fallback"), nil, nil, nil}
						} else {
							return xacFsTop(s, end, n, inlines, seen, impsRev, alWrap((topCnt + 1)), firstMod)
						}
					}
				}
			}
		} else {
			end := xacFsSkipDatum(s, p, n)
			if (end < 0) {
				return []any{alSym("fallback"), nil, nil, nil}
			} else {
				return xacFsTop(s, end, n, inlines, seen, impsRev, alWrap((topCnt + 1)), firstMod)
			}
		}
	}
}

// Zero-AST fast import/module header scanner returning `#('ok inlines imps single-p)`, `#('err msg ...)`, or `#('fallback ...)`.
func xacFastScanImports(txt string) []any {
	n := alLen(txt)
	start := xacSkipShebang(txt, n)
	return xacFsTop(txt, start, n, map[any]any{}, map[any]any{}, nil, 0, nil)
}

// Check whether a byte terminates an Alien Lisp symbol token (whitespace, parens, comment, quote, comma, backquote).
func xacIsDelim(cc int64) bool {
	return (alTruthy(xacIsWs(cc)) ||
		(cc == 40) ||
		(cc == 41) ||
		(cc == 59) ||
		(cc == 34) ||
		(cc == 39) ||
		(cc == 44) ||
		(cc == 96))
}

// Skip an Alien ';' line comment up to the next LF byte or end of buffer.
func xacSkipComment(s string, idx int64, n int64) int64 {
	nl := bytesFindByte(s, idx, 10)
	if (nl < 0) {
		return n
	} else {
		return nl
	}
}

// Skip an Alien double-quoted string literal, honoring backslash escapes.
func xacSkipStrBytes(s string, idx int64, n int64) int64 {
	if (idx >= n) {
		return n
	} else {
		cc := alAt(s, idx)
		if (cc == 34) {
			return alWrap((idx + 1))
		} else if ((cc == 92) && (alWrap((idx + 1)) < n)) {
			return xacSkipStrBytes(s, alWrap((idx + 2)), n)
		} else {
			return xacSkipStrBytes(s, alWrap((idx + 1)), n)
		}
	}
}

// Forward the opt-in wasm32 flags onto a reversed compiler argv; the preset goes first so an explicit
// --wasm-min-pages after it still overrides its page floor.
func xacPushWasmFlags(opts XacOpts, rev XacStrlist) XacStrlist {
	r0 := xacPushOptFlag(rev, "--wasm-embedded", alGet(opts, "wasm-embedded"))
	r1 := xacPushOptFlag(r0, "--wasm-no-eh", alGet(opts, "wasm-no-eh"))
	r2 := xacPushOptFlag(r1, "--wasm-no-simd", alGet(opts, "wasm-no-simd"))
	r3 := xacPushOptFlag(r2, "--wasm-no-tail-call", alGet(opts, "wasm-no-tail-call"))
	r4 := xacPushOptFlag(r3, "--wasm-compact", alGet(opts, "wasm-compact"))
	r5 := xacPushOptFlag(r4, "--wasm-strip", alGet(opts, "wasm-strip"))
	r6 := xacPushOptFlag(r5, "--wasm-import-memory", alGet(opts, "wasm-import-memory"))
	r7 := xacPushOptKv(r6, "--wasm-min-pages", alGet(opts, "wasm-min-pages"))
	r8 := xacPushOptKv(r7, "--wasm-max-pages", alGet(opts, "wasm-max-pages"))
	return xacPushOptKv(r8, "--wasm-stack-size", alGet(opts, "wasm-stack-size"))
}

