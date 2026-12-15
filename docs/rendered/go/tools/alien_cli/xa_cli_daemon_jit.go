// [Alien pure view (go) | 60 fns, 0 structs | 46 effectful]
// effects: sys-exec=30, io=3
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Read all compiler module files in order, inserting newline separators and verifying each exists.
// !caps: (!fs-ro !try)
func xacReadModulesLoop(dir string, mods XacStrlist, first bool, accRev XacStrlist) XacResult[any] {
	if (mods == nil) {
		return alCons(true, reverse(accRev))
	} else {
		mfile := alHead(mods)
		mpath := xacPathJoin(dir, mfile)
		if (!alTruthy(xacRegularFileP(mpath))) {
			return alCons(nil, alCat("missing compiler module: ", mpath))
		} else {
			txt := readFile(mpath)
			acc1 := func() any { if alTruthy(first) { return accRev }; return alCons("\n", accRev) }()
			acc2 := alCons(txt, acc1)
			rem := alTail(mods)
			if (rem == nil) {
				n := alLen(txt)
				acc3 := func() any { if ((n > 0) && (alAt(txt, -1) == 10)) { return acc2 }; return alCons("\n", acc2) }()
				return alCons(true, reverse(acc3))
			} else {
				return xacReadModulesLoop(dir, rem, nil, acc2)
			}
		}
	}
}

// Concatenate modular compiler sources and atomically publish xa_compiler_all.aln via temp-file rename.
// !caps: (!io !fs !exec !try)
func xacDoAssemble(dir string, opts XacOpts, emitOk bool, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "assemble", e, 1, t0)),
		(parts(xacReadModulesLoop(dir, xacCompilerModules(), true, nil)))(),
		func() any {
			prog := bytesConcat(parts)
			outPath := xacPathJoin(dir, "xa_compiler_all.aln")
			script := alCat("set -eu; PATH=/usr/bin:/bin; ", xacShPortableFns(), "t=$(mktemp -- \"$1/.xa_compiler_all.XXXXXXXX\"); ", "trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; chmod -- 644 \"$t\"; ", "mv_t \"$t\" \"$2\"")
			run := sysExec([]any{"/bin/sh", "-c", script, "_", dir, outPath}, prog)
			if (!(alHead(run) == 0)) {
				return xacErrOpts(opts, "assemble", "failed to publish assembled compiler source", 1, t0)
			} else {
				if alTruthy(emitOk) {
					t1 := sysTimeNs()
					ms := xacFormatMs((t1 - t0))
					if alTruthy(alGet(opts, "json")) {
						print(
							bytesConcat(
								[]any{
									"{\"ok\":true,\"stage\":\"assemble\",\"out\":",
									xacJsonStr(outPath),
									",\"bytes\":",
									alStr(alLen(prog)),
									",\"ms\":",
									ms,
									"}",
								},
							),
						)
					} else {
						print(alCat("Assembled ", alStr(alLen(xacCompilerModules())), " modules -> ", outPath, " (", alStr(alLen(prog)), " B) in ", ms, " ms"))
					}
				}
				return 0
			}
		}(),
	)
}

// Resolve and ownership/mode-verify (0700, non-symlink) the background compile daemon directory.
// !caps: (!fs-ro !exec !try)
func xacResolveDaemonDir(opts XacOpts, createP bool) XacResult[string] {
	d := alGet(opts, "daemon-dir")
	xdg := func() any { if (d == nil) { return xacGetenv("XDG_RUNTIME_DIR") }; return nil }()
	xdgNe := ((!(xdg == nil)) && (alLen(xdg) > 0))
	if ((!(d == nil)) && ((alLen(d) == 0) || alTruthy(xacHasBadPathCtrlP(d)))) {
		return alCons(nil, "invalid --daemon-dir path")
	} else if ((!(d == nil)) && (!(xacPathSymlinkHit(d) == nil))) {
		return alCons(nil, alCat("Security error: refusing symlinked --daemon-dir path: ", xacPathSymlinkHit(d)))
	} else if (alTruthy(xdgNe) && alTruthy(xacHasBadPathCtrlP(xdg))) {
		return alCons(nil, "invalid XDG_RUNTIME_DIR path")
	} else if (alTruthy(xdgNe) && (!(xacPathSymlinkHit(xdg) == nil))) {
		return alCons(nil, alCat("Security error: refusing symlinked daemon runtime directory: ", xacPathSymlinkHit(xdg)))
	} else {
		shPfx := alCat(xacShPortableFns(), "chk_pfx() { p=\"$1\"; ", "while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; ", "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; ", "cur=\"/\"; p=\"${p#/}\"; ", "while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; ", "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; ", "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; ", "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ", "while [ \"${#d}\" -gt 1 ]; do case \"$d\" in */) d=\"${d%/}\";; *) break;; esac; done; ", "chk_pfx \"$d\" || exit 1; ")
		shDef := "PATH=/usr/bin:/bin; d=\"${XDG_RUNTIME_DIR:-/tmp}/alien_daemon_$(id -u)\""
		shChk := func() any { if alTruthy(createP) { return alCat(shPfx, "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); ow=$(st '%u' -- \"$d\" 2>/dev/null) || exit 1; [ \"$ow\" = \"$me\" ] || exit 1; else (umask 077 && mkdir -p -- \"$d\") || exit 1; chk_pfx \"$d\" || exit 1; [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; fi; cm_d 0700 \"$d\" || exit 1; [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$(id -u):700\" ] || exit 1; printf %s \"$d\"") }; return alCat(shPfx, "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$me:700\" ] || exit 1; fi; printf %s \"$d\"") }()
		ex := func() any {
			if (d == nil) {
				return sysExec([]any{"/bin/sh", "-c", alCat(shDef, "; ", shChk)}, "")
			} else {
				return sysExec(
					[]any{
						"/bin/sh",
						"-c",
						alCat("PATH=/usr/bin:/bin; d=\"$1\"; [ -n \"$d\" ] || exit 1; ", shChk),
						"_",
						d,
					},
					"",
				)
			}
		}()
		rc := nth(0, ex)
		out := nth(1, ex)
		if ((rc == 0) && (alLen(out) > 0)) {
			cwd := func() any { if alTruthy(xacAbsPathP(out)) { return nil }; return xacCurrentDir() }()
			if (alTruthy(xacAbsPathP(out)) || alTruthy(cwd)) {
				return alCons(true, xacCallerPath(cwd, out))
			} else {
				return alCons(nil, "could not resolve daemon directory")
			}
		} else {
			return alCons(nil, "untrusted or inaccessible daemon directory")
		}
	}
}

// Classify the daemon AF_UNIX socket path as ok, missing, or untrusted based on owner and non-symlink checks.
// !caps: !exec
func xacCheckDaemonSock(ddir string, sock string) string {
	shCmd := alCat("PATH=/usr/bin:/bin; ", xacShPortableFns(), "if [ -e \"$2\" ] || [ -L \"$2\" ]; then [ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -S \"$2\" ] && [ ! -L \"$2\" ] || exit 2; me=$(id -u); owners=$(st '%u' -- \"$1\" \"$2\" 2>/dev/null) || exit 2; [ \"$owners\" = \"$me\n$me\" ] || exit 2; exit 0; fi; exit 1")
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", ddir, sock}, "")
	rc := nth(0, ex)
	if (rc == 0) {
		return "ok"
	} else if (rc == 1) {
		return "missing"
	} else {
		return "untrusted"
	}
}

// Resolve the client endpoint without a shell, keeping the managed start/stop path separate.
// local
// !caps: (!fs-ro !exec !try)
func xacDaemonClientDir(opts XacOpts, uid string) XacResult[string] {
	explicit := alGet(opts, "daemon-dir")
	xdg := func() any { if alTruthy(explicit) { return nil }; return xacGetenv("XDG_RUNTIME_DIR") }()
	runtime := func() any { if (alTruthy(xdg) && (alLen(xdg) > 0)) { return xdg }; return nil }()
	raw := alOr(
		explicit,
		func() any {
			return xacPathJoin(alOr(runtime, func() any { return "/tmp" }), alCat("alien_daemon_", uid))
		},
	)
	if (alTruthy(explicit) && ((alLen(explicit) == 0) || alTruthy(xacHasBadPathCtrlP(explicit)))) {
		return alCons(nil, "invalid --daemon-dir path")
	} else if (alTruthy(runtime) && alTruthy(xacHasBadPathCtrlP(runtime))) {
		return alCons(nil, "invalid XDG_RUNTIME_DIR path")
	} else {
		xdgLink := func() any { if alTruthy(runtime) { return xacPathSymlinkHit(runtime) }; return nil }()
		link := func() any { if alTruthy(xdgLink) { return nil }; return xacPathSymlinkHit(raw) }()
		cwd := func() any { if alTruthy(xacAbsPathP(raw)) { return nil }; return xacCurrentDir() }()
		if alTruthy(xdgLink) {
			return alCons(nil, alCat("Security error: refusing symlinked daemon runtime directory: ", xdgLink))
		} else if alTruthy(link) {
			return alCons(nil, func() any { if alTruthy(explicit) { return alCat("Security error: refusing symlinked --daemon-dir path: ", link) }; return "untrusted or inaccessible daemon directory" }())
		} else if (alTruthy(cwd) || alTruthy(xacAbsPathP(raw))) {
			return alCons(true, xacCallerPath(cwd, xacStripTrailingSlashes(raw)))
		} else {
			return alCons(nil, "could not resolve daemon directory")
		}
	}
}

// Fetch ownership, socket mode and the compiler identity in one no-follow stat batch.
// sys-lstat lacks uid/dev/ino; canonicalize only the compiler, never the endpoint entries.
// local
// !caps: (!fs-ro !exec !try)
func xacDaemonClientEndpoint(opts XacOpts, compiler any) XacResult[any] {
	uid := alOr(
		xacProcEuid(),
		func() any {
			return func() any {
				r := sysExec([]any{"/usr/bin/id", "-u"}, "")
				if (alHead(r) == 0) {
					return xacTrim(alHead(alTail(r)))
				} else {
					return nil
				}
			}()
		},
	)
	comp := func() any { if alTruthy(compiler) { return xacRealpath(compiler) }; return nil }()
	if ((uid == nil) || (alTruthy(compiler) && (comp == nil))) {
		return alCons(nil, "could not determine daemon client identity")
	} else {
		return xacLetOk(
			(dir(xacDaemonClientDir(opts, uid)))(),
			func() any {
				sock := xacPathJoin(dir, "alien.sock")
				paths := func() any { if alTruthy(comp) { return []any{dir, sock, comp} }; return []any{dir, sock} }()
				res := sysExec(append([]any{"/usr/bin/stat", "-c", "%u:%f:%d:%i:%s:%Y", "--"}, paths), "")
				out := alHead(alTail(res))
				nl1 := bytesFindByte(out, 0, 10)
				nl2 := func() any { if (nl1 < 0) { return -1 }; return bytesFindByte(out, alWrap((nl1 + 1)), 10) }()
				if ((nl1 < 0) || (!(alTruthy(stringEqAt(out, 0, alCat(uid, ":41c0:")))))) {
					return alCons(nil, func() any { if (xacTryLstat(dir) == nil) { return "daemon not running" }; return "untrusted or inaccessible daemon directory" }())
				} else if ((nl2 < 0) || (!(alTruthy(stringEqAt(out, alWrap((nl1 + 1)), alCat(uid, ":c180:")))))) {
					return alCons(nil, func() any { if (xacTryLstat(sock) == nil) { return "daemon not running" }; return "untrusted daemon socket ownership or symlink" }())
				} else if (!(alHead(res) == 0)) {
					return alCons(nil, "could not fingerprint compiler")
				} else if (comp == nil) {
					return alCons(true, alCons(sock, nil))
				} else {
					ownerEnd := bytesFindByte(out, alWrap((nl2 + 1)), 58)
					modeEnd := func() any { if (ownerEnd < 0) { return -1 }; return bytesFindByte(out, alWrap((ownerEnd + 1)), 58) }()
					end := alWrap((alLen(out) - 1))
					if ((ownerEnd >= 0) && (modeEnd >= 0) && (alWrap((modeEnd + 1)) < end) && (alAt(out, end) == 10)) {
						return alCons(true, alCons(sock, alSub(out, alWrap((modeEnd + 1)), end)))
					} else {
						return alCons(nil, "could not fingerprint compiler")
					}
				}
			}(),
		)
	}
}

// Read a numeric daemon PID only from a regular, non-symlink, user-owned pidfile.
// !caps: !exec
func xacReadTrustedPid(pidfile string) string {
	shCmd := alCat("PATH=/usr/bin:/bin; ", xacShPortableFns(), "[ -f \"$1\" ] && [ ! -L \"$1\" ] && [ \"$(st '%u' \"$1\" 2>/dev/null)\" = \"$(id -u)\" ] && cat \"$1\"")
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", pidfile}, "")
	rc := nth(0, ex)
	raw := xacTrim(nth(1, ex))
	pv := xacParseUint(raw)
	if ((rc == 0) && (!(pv == nil))) {
		return raw
	} else {
		return "0"
	}
}

// Invoke the native compiler's one-shot --compile-daemon mode with optional --daemon-input batch stdin.
// !caps: (!io !fs !exec !try)
func xacDoDaemon(opts XacOpts, selfDir string, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "compile-daemon", e, 1, t0)),
		(compiler(xacResolveCompiler(opts, selfDir)))(),
		func() any {
			dinPath := alGet(opts, "daemon-input")
			if ((!(dinPath == nil)) && (!alTruthy(xacRegularFileP(dinPath)))) {
				return xacErrOpts(opts, "compile-daemon", alCat("daemon input file not found: ", dinPath), 1, t0)
			} else {
				return xacLetOkWith(
					e(xacErrOpts(opts, "compile-daemon", e, 1, t0)),
					(inStr(func() any { if (dinPath == nil) { return alCons(true, "") }; return xacTryReadFile(dinPath) }()))(),
					func() any {
						r0 := []any{"--compile-daemon", compiler}
						r1 := xacPushOptFlag(r0, "--gc-stats", alGet(opts, "gc-stats"))
						gcszS := alGet(opts, "gc-size")
						r2 := func() any { if alTruthy(xacPosUintStr(gcszS)) { return xacPushOptKv(r1, "--gc-size", gcszS) }; return r1 }()
						r3 := xacPushOptFlag(r2, "--no-typecheck", alGet(opts, "no-typecheck"))
						r4 := xacPushOptFlag(r3, "--strict-types", alGet(opts, "strict-types"))
						cmd := reverse(r4)
						ex := sysExec(cmd, inStr)
						rc := nth(0, ex)
						out := nth(1, ex)
						err := nth(2, ex)
						nrc := xacNormRc(rc)
						if alTruthy(alGet(opts, "json")) {
							if (rc == 0) {
								print(
									bytesConcat(
										[]any{
											"{\"ok\":true,\"stage\":\"compile-daemon\",\"stdout\":",
											xacJsonStr(out),
											",\"stderr\":",
											xacJsonStr(err),
											",\"rc\":0,\"ms\":",
											xacFormatMs((sysTimeNs() - t0)),
											"}",
										},
									),
								)
								return 0
							} else {
								return xacEmitJsonErr("compile-daemon", xacPickErrMsg(out, err, "compile-daemon failed"), nrc, t0)
							}
						} else {
							xacForwardIo(out, err)
							if ((dinPath == nil) && (rc == 0) && (alLen(out) == 0)) {
								xacWriteStderr("Note: --compile-daemon invoked with empty stdin; pass --daemon-input <file> for batch requests.\n")
							}
							return nrc
						}
					}(),
				)
			}
		}(),
	)
}

// Read the private pipe in chunks, avoiding one syscall per byte of RPC frame.
// local
// !caps: (!io !fs-ro !try)
func xacUxRpcReadRequest(pipeP bool) any {
	if alTruthy(pipeP) {
		r := xaTry(
			func() any {
				return readFile("/proc/self/fd/0")
			},
		)
		if alEq(alAt(r, 0), alSym("ok")) {
			frame := alAt(r, 1)
			n := alLen(frame)
			if ((n > 0) && (n <= 65536) && (bytesFindByte(frame, 0, 10) == alWrap((n - 1)))) {
				return frame
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		ln := readLine()
		if stringp(ln) {
			return alCat(ln, "\n")
		} else {
			return nil
		}
	}
}

// The watchdog covers connect, send and receive together. A full accept queue
// can block unix-connect even before the bounded read and write operations.
// !caps: (!io !fs-ro !net !try)
func xacUxRpcWorker(sock string, waitMs int64, pipeP bool) int64 {
	frame := xacUxRpcReadRequest(pipeP)
	fd := func() any { if alTruthy(frame) { return unixConnect(sock) }; return nil }()
	if (fd == nil) {
		return 2
	} else {
		sent := unixWriteBounded(fd, frame, waitMs)
		reply := func() any { if alTruthy(sent) { return unixReadLineBounded(fd, 262144, waitMs) }; return nil }()
		unixClose(fd)
		if (reply == nil) {
			return 3
		} else {
			print(reply)
			return 0
		}
	}
}

// Keep the watchdog and the running executable, resolving its procfs path without a shell when possible.
// !caps: (!fs-ro !exec)
func xacUxRpc(sock string, reqStr string, deadline string, waitMs string) XacResult[string] {
	if (alTruthy(xacHasBadCtrlP(reqStr)) ||
		alTruthy(xacStrContainsP(reqStr, "\n")) ||
		alTruthy(xacStrContainsP(reqStr, "\r"))) {
		return alCons(nil, "unsafe control character in daemon request")
	} else if (alLen(reqStr) > 65535) {
		return alCons(nil, "daemon request too large")
	} else {
		self := sysReadlink("/proc/self")
		ex := sysExec(
			func() any {
				if (alTruthy(self) && alTruthy(xacPosUintStr(self))) {
					return []any{
						"/usr/bin/timeout",
						"--kill-after=0.1s",
						deadline,
						alCat("/proc/", self, "/exe"),
						"--internal-daemon-rpc",
						sock,
						waitMs,
						"pipe",
					}
				} else {
					return []any{
						"/bin/sh",
						"-c",
						"exec /usr/bin/timeout --kill-after=0.1s \"$1\" \"/proc/$PPID/exe\" --internal-daemon-rpc \"$2\" \"$3\"",
						"_",
						deadline,
						sock,
						waitMs,
					}
				}
			}(),
			alCat(reqStr, "\n"),
		)
		rc := alHead(ex)
		if (rc == 0) {
			out := alHead(alTail(ex))
			return alCons(true, alSub(out, 0, alWrap((alLen(out) - 1))))
		} else if (rc == 2) {
			return alCons(nil, "daemon not running")
		} else if ((rc == 124) || (rc == 137)) {
			return alCons(nil, "daemon RPC deadline exceeded")
		} else {
			return alCons(nil, "daemon closed connection or timed out")
		}
	}
}

// Send a short-timeout (0.5s) daemon control RPC such as (ping), (identity), or (quit).
// !caps: (!fs-ro !exec)
func xacUxRpcControl(sock string, req string) XacResult[string] {
	return xacUxRpc(sock, req, "0.5s", "500")
}

// Fingerprint a compiler binary via stat device/inode/size/mtime to detect stale daemons.
// !caps: !exec
func xacCompilerFingerprint(compiler string) any {
	ex := sysExec([]any{"/usr/bin/stat", "-Lc", "%d:%i:%s:%Y", "--", compiler}, "")
	fingerprint := xacTrim(alHead(alTail(ex)))
	if ((alHead(ex) == 0) && (alLen(fingerprint) > 0)) {
		return fingerprint
	} else {
		return nil
	}
}

// Compare an identity RPC reply with the selected compiler fingerprint.
func xacDaemonIdentityMatchesP(reply XacResult[string], fingerprint string) bool {
	return (alTruthy(alHead(reply)) && alEqual(alTail(reply), alCat("PONG ", fingerprint)))
}

// Confirm the selected compiler fingerprint before sending a build request.
// !caps: (!fs-ro !exec)
func xacDaemonMatchesP(sock string, fingerprint string) bool {
	return xacDaemonIdentityMatchesP(xacUxRpcControl(sock, "(identity)"), fingerprint)
}

// Poll briefly until a newly spawned compile daemon binds, listens, and reports the expected compiler identity.
// !caps: (!fs-ro !exec)
func xacWaitDaemonLoop(ddir string, sock string, fingerprint string, tries int64) bool {
	st := xacCheckDaemonSock(ddir, sock)
	if alEqual(st, "ok") {
		return (alTruthy(xacDaemonMatchesP(sock, fingerprint)) ||
			alTruthy(func() any {
				sysExec([]any{"/bin/sleep", "0.02"}, "")
				return xacDaemonMatchesP(sock, fingerprint)
			}()))
	} else if (alEqual(st, "untrusted") || (tries <= 0)) {
		return nil
	} else {
		sysExec([]any{"/bin/sleep", "0.02"}, "")
		return xacWaitDaemonLoop(ddir, sock, fingerprint, alWrap((tries - 1)))
	}
}

// Print the --daemon-start success summary in either JSON or human-readable format.
// !caps: !io
func xacEmitDaemonStartOk(opts XacOpts, pidVal string, sock string, ddir string, t0 int64) int64 {
	ms := xacFormatMs((sysTimeNs() - t0))
	if alTruthy(alGet(opts, "json")) {
		print(
			bytesConcat(
				[]any{
					"{\"ok\":true,\"stage\":\"daemon-start\",\"pid\":",
					pidVal,
					",\"sock\":",
					xacJsonStr(sock),
					",\"dir\":",
					xacJsonStr(ddir),
					",\"ms\":",
					ms,
					"}",
				},
			),
		)
	} else {
		print(alCat("Daemon started (pid=", pidVal, ", sock=", sock, ", dir=", ddir, ") in ", ms, " ms"))
	}
	return 0
}

// Acquire an atomic mkdir lock directory for daemon start/stop, reaping locks stale for >= 10 seconds.
// !caps: !exec
func xacAcquireStartLock(lockdir string, tries int64) bool {
	ex := sysExec([]any{"/bin/mkdir", lockdir}, "")
	rc := nth(0, ex)
	if (rc == 0) {
		return true
	} else if (tries <= 0) {
		shStale := alCat("PATH=/usr/bin:/bin; ", xacShPortableFns(), "if [ -d \"$1\" ] && [ ! -L \"$1\" ]; then mt=$(st '%Y' \"$1\" 2>/dev/null || echo 0); now=$(date +%s 2>/dev/null || echo 0); if [ \"$((now - mt))\" -ge 10 ]; then rmdir \"$1\" 2>/dev/null || true; fi; fi; mkdir \"$1\" 2>/dev/null")
		ex2 := sysExec([]any{"/bin/sh", "-c", shStale, "_", lockdir}, "")
		return (nth(0, ex2) == 0)
	} else {
		_ = sysExec([]any{"/bin/sleep", "0.02"}, "")
		return xacAcquireStartLock(lockdir, alWrap((tries - 1)))
	}
}

// Release the daemon start/stop mkdir lock directory.
// !caps: !exec
func xacReleaseStartLock(lockdir string) any {
	_ = sysExec([]any{"/bin/rmdir", lockdir}, "")
	return nil
}

// Compiler entry `--daemon-start` launches: the warm AIR x86-64 compile daemon.
func xacDaemonEntry() string {
	return "xa-unix-daemon-serve-air"
}

// Start the compile daemon (`xac-daemon-entry`) detached in the background, record its PID, and await identity readiness.
// !caps: (!fs !exec)
func xacLaunchDaemon(ddir string, sock string, pidfile string, compiler string, fingerprint string) XacResult[any] {
	shCmd := "\"$1\" --call \"$4\" --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; /bin/rm -f -- \"$3\" && printf '%s\\n' \"$pid\" > \"$3\""
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", compiler, sock, pidfile, xacDaemonEntry()}, "")
	if (!(alHead(ex) == 0)) {
		return alCons(nil, xacPickErrMsg(alHead(alTail(ex)), nth(2, ex), "failed to launch compile daemon"))
	} else if alTruthy(xacWaitDaemonLoop(ddir, sock, fingerprint, 40)) {
		return alCons(true, nil)
	} else {
		return alCons(nil, "compile daemon failed to report its compiler identity")
	}
}

// The start lock serializes CLI writers. Recheck the socket inode before unlinking it.
// !caps: !exec
func xacDaemonSocketId(sock string) any {
	r := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			alCat("PATH=/usr/bin:/bin; ", xacShPortableFns(), "st '%d:%i:%u:%f' -- \"$1\""),
			"_",
			sock,
		},
		"",
	)
	if (alHead(r) == 0) {
		return alHead(alTail(r))
	} else {
		return nil
	}
}

// A failed unix-connect conflates several errors. Also require the trusted inode to have no
// bound socket in the kernel table (including a daemon that has bound but not called listen).
// !caps: !exec
func xacReapStaleDaemonSock(sock string, socketId string) bool {
	cmd := alCat("set -eu; PATH=/usr/bin:/bin; ", xacShPortableFns(), "[ -S \"$1\" ] && [ ! -L \"$1\" ] && [ -w \"$1\" ] || exit 1; ", "[ \"$(st '%u' -- \"$1\")\" = \"$(id -u)\" ] || exit 1; ", "paths=$(awk 'NR>1 && index($0,\"alien.sock\") && NF>=8 {for(i=0;i<7;i++) sub(/^[^[:space:]]+[[:space:]]+/,\"\"); print}' /proc/net/unix) || exit 1; ", "while IFS= read -r p; do case \"$p\" in ", "/*) if [ \"$p\" = \"$1\" ] || [ \"$p\" -ef \"$1\" ]; then exit 1; fi ;; ", "alien.sock|*/alien.sock) exit 1 ;; esac; done <<EOF\n$paths\nEOF\n", "[ \"$(st '%d:%i:%u:%f' -- \"$1\")\" = \"$2\" ] && [ ! -L \"$1\" ] && [ -S \"$1\" ] && rm -- \"$1\"")
	ex := sysExec([]any{"/bin/sh", "-c", cmd, "_", sock, xacTrim(socketId)}, "")
	return (alHead(ex) == 0)
}

// Under the start lock, reuse a matching daemon or replace only a confirmed stale socket.
// !caps: (!fs !exec)
func xacDaemonStartLocked(ddir string, sock string, pidfile string, compiler string, fingerprint string) XacResult[any] {
	sockSt := xacCheckDaemonSock(ddir, sock)
	if alEqual(sockSt, "untrusted") {
		return alCons(nil, "untrusted daemon socket ownership or symlink")
	} else if alEqual(sockSt, "missing") {
		return xacLaunchDaemon(ddir, sock, pidfile, compiler, fingerprint)
	} else {
		socketId := xacDaemonSocketId(sock)
		reply := xacUxRpcControl(sock, "(identity)")
		if alTruthy(xacDaemonIdentityMatchesP(reply, fingerprint)) {
			return alCons(true, nil)
		} else if ((alHead(reply) == nil) &&
			alEqual(alTail(reply), "daemon not running") &&
			alTruthy(socketId) &&
			alTruthy(xacReapStaleDaemonSock(sock, socketId))) {
			return xacLaunchDaemon(ddir, sock, pidfile, compiler, fingerprint)
		} else {
			return alCons(nil, "daemon identity mismatch or daemon unresponsive (use --daemon-stop before retrying)")
		}
	}
}

// Handle --daemon-start: validate AF_UNIX sun_path length, acquire start lock, launch daemon, and report status.
// !caps: (!io !fs !exec !try)
func xacDoDaemonStart(opts XacOpts, selfDir string, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "daemon-start", e, 1, t0)),
		(compiler(xacResolveCompiler(opts, selfDir)))(ddir(xacResolveDaemonDir(opts, true))),
		func() any {
			fingerprint := xacCompilerFingerprint(compiler)
			sock := xacPathJoin(ddir, "alien.sock")
			pidfile := xacPathJoin(ddir, "daemon.pid")
			lockdir := xacPathJoin(ddir, "start.lock")
			if (alLen(sock) > 107) {
				return xacErrOpts(
					opts,
					"daemon-start",
					alCat("daemon socket path is ", alStr(alLen(sock)), " bytes, over the 107-byte AF_UNIX sun_path limit: ", sock, " -- pass a shorter --daemon-dir or a shorter XDG_RUNTIME_DIR"),
					1,
					t0,
				)
			} else if (fingerprint == nil) {
				return xacErrOpts(opts, "daemon-start", "could not fingerprint compiler", 1, t0)
			} else if (!(alTruthy(xacAcquireStartLock(lockdir, 100)))) {
				return xacErrOpts(opts, "daemon-start", "timeout waiting for daemon start lock", 1, t0)
			} else {
				res := xacDaemonStartLocked(ddir, sock, pidfile, compiler, fingerprint)
				xacReleaseStartLock(lockdir)
				if alTruthy(alHead(res)) {
					return xacEmitDaemonStartOk(opts, xacReadTrustedPid(pidfile), sock, ddir, t0)
				} else {
					return xacErrOpts(opts, "daemon-start", alTail(res), 1, t0)
				}
			}
		}(),
	)
}

// Confirm /proc/<pid>/cmdline is the managed daemon on this socket before waiting for exit or sending SIGTERM.
// !caps: !exec
func xacStopManagedDaemon(pidStr string, sock string) bool {
	pid := xacParseUint(pidStr)
	return (alTruthy(pid) &&
		(pid > 1) &&
		alTruthy(func() any {
			shCmd := alCat("PATH=/usr/bin:/bin; ", "is_daemon() { ALIEN_DAEMON_SOCKET=\"$2\" awk 'BEGIN {RS=\"\\0\"} ", "NR==2 {a=$0} NR==3 {b=$0} NR==4 {c=$0} NR==5 {d=$0} ", "END {exit !(NR==5 && a==\"--call\" && b==\"xa-unix-daemon-serve-air\" && c==\"--arg\" && d==ENVIRON[\"ALIEN_DAEMON_SOCKET\"])}' \"/proc/$1/cmdline\" 2>/dev/null; }; ", "wait_daemon() { i=0; while is_daemon \"$1\" \"$2\"; do ", "[ \"$i\" -lt 15 ] || return 1; sleep 0.02; i=$((i+1)); done; }; ", "is_daemon \"$1\" \"$2\" || exit 1; ", "wait_daemon \"$1\" \"$2\" || { is_daemon \"$1\" \"$2\" && kill \"$1\" 2>/dev/null; wait_daemon \"$1\" \"$2\"; }")
			ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", pidStr, sock}, "")
			return (alHead(ex) == 0)
		}()))
}

// Under the start lock, send (quit), stop any managed daemon process, and unlink pidfile and socket.
// !caps: (!fs !exec)
func xacDaemonStopLocked(ddir string, sock string, pidfile string) XacResult[any] {
	sockSt := xacCheckDaemonSock(ddir, sock)
	if alEqual(sockSt, "untrusted") {
		return alCons(nil, "untrusted daemon socket ownership or symlink")
	} else {
		pid := xacReadTrustedPid(pidfile)
		reply := func() any { if alEqual(sockSt, "ok") { return xacUxRpcControl(sock, "(quit)") }; return nil }()
		managedStopped := xacStopManagedDaemon(pid, sock)
		if (alTruthy(managedStopped) ||
			alEqual(xacCheckDaemonSock(ddir, sock), "missing") ||
			(alTruthy(reply) && (alHead(reply) == nil) && alEqual(alTail(reply), "daemon not running"))) {
			sysUnlink(pidfile)
			sysUnlink(sock)
			return alCons(true, nil)
		} else {
			return alCons(nil, "daemon did not stop before the RPC deadline")
		}
	}
}

// Handle --daemon-stop: lock the daemon directory, shut down the managed daemon cleanly, and report result.
// !caps: (!io !fs !exec !try)
func xacDoDaemonStop(opts XacOpts, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "daemon-stop", e, 1, t0)),
		(ddir(xacResolveDaemonDir(opts, nil)))(),
		func() any {
			sock := xacPathJoin(ddir, "alien.sock")
			pidfile := xacPathJoin(ddir, "daemon.pid")
			lockdir := xacPathJoin(ddir, "start.lock")
			locked := alAnd(xacTryStat(ddir), func() any { return xacAcquireStartLock(lockdir, 100) })
			res := func() any {
				if alTruthy(locked) {
					return xacDaemonStopLocked(ddir, sock, pidfile)
				} else if (xacTryStat(ddir) == nil) {
					return alCons(true, nil)
				} else {
					return alCons(nil, "timeout waiting for daemon start lock")
				}
			}()
			ms := xacFormatMs((sysTimeNs() - t0))
			if alTruthy(locked) {
				xacReleaseStartLock(lockdir)
			}
			if (alHead(res) == nil) {
				return xacErrOpts(opts, "daemon-stop", alTail(res), 1, t0)
			} else {
				if alTruthy(alGet(opts, "json")) {
					print(bytesConcat([]any{"{\"ok\":true,\"stage\":\"daemon-stop\",\"dir\":", xacJsonStr(ddir), ",\"ms\":", ms, "}"}))
				} else {
					print(alCat("Daemon stopped (dir=", ddir, ") in ", ms, " ms"))
				}
				return 0
			}
		}(),
	)
}

// Handle --daemon-status: verify socket ownership, probe (ping), and report running/stopped status.
// !caps: (!io !fs !net !exec !try)
func xacDoDaemonStatus(opts XacOpts, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "daemon-status", e, 1, t0)),
		(ddir(xacResolveDaemonDir(opts, nil)))(),
		func() any {
			sock := xacPathJoin(ddir, "alien.sock")
			sockSt := xacCheckDaemonSock(ddir, sock)
			if alEqual(sockSt, "untrusted") {
				return xacErrOpts(opts, "daemon-status", "untrusted daemon socket ownership or symlink", 1, t0)
			} else {
				r := func() any { if alEqual(sockSt, "ok") { return xacUxRpcControl(sock, "(ping)") }; return alCons(nil, "missing") }()
				running := alAnd(alHead(r), func() any { return alEqual(alTail(r), "PONG") })
				if alTruthy(alGet(opts, "json")) {
					print(
						bytesConcat(
							[]any{
								"{\"ok\":true,\"stage\":\"daemon-status\",\"running\":",
								func() any { if alTruthy(running) { return "true" }; return "false" }(),
								",\"sock\":",
								xacJsonStr(sock),
								",\"dir\":",
								xacJsonStr(ddir),
								"}",
							},
						),
					)
				} else if alTruthy(running) {
					print(alCat("Daemon running (sock=", sock, ", dir=", ddir, ")"))
				} else {
					print(alCat("Daemon stopped (dir=", ddir, ")"))
				}
				return 0
			}
		}(),
	)
}

// True when .gitattributes exists via lstat but is a symlink or not a regular file.
// !caps: (!fs-ro !try)
func xacGitattributesUnsafeP() bool {
	st := xacTryLstat(".gitattributes")
	return ((!(st == nil)) && (!((nth(2, st) & 61440) == 32768)))
}

// The new content is built in a fresh O_EXCL temp file (mktemp) in the same directory and
// rename(2)d over .gitattributes, so a symlink/hardlink swapped in at .gitattributes is
// replaced, never written through.  Preserves the original mode; refuses a read-only file.
// Returns the sys-exec result (rc out err); rc 0 = success.
// !caps: !exec
func xacEnsureGitattributes(attrLine string) []any {
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			alCat("PATH=/usr/bin:/bin; ", xacShPortableFns(), "if [ -L .gitattributes ]; then exit 1; fi; if [ -e .gitattributes ] && grep -qxF -- \"$1\" .gitattributes 2>/dev/null; then exit 0; fi; if [ -e .gitattributes ] && [ ! -w .gitattributes ]; then echo \".gitattributes is not writable\" >&2; exit 1; fi; t=$(mktemp ./.gitattributes.XXXXXX) || exit 1; if [ -f .gitattributes ]; then cat .gitattributes > \"$t\" || { rm -f \"$t\"; exit 1; }; if [ -s \"$t\" ] && [ \"$(tail -c 1 \"$t\" | od -An -tx1 | tr -d ' ')\" != 0a ]; then printf '\\n' >> \"$t\"; fi; fi; printf '%s\\n' \"$1\" >> \"$t\" && { if [ -f .gitattributes ]; then cp_mode .gitattributes \"$t\"; else chmod -- 644 \"$t\"; fi; } && mv_t \"$t\" .gitattributes || { rm -f \"$t\"; exit 1; }"),
			"_",
			attrLine,
		},
		"",
	)
	return ex
}

// Check whether the current working directory is inside a Git work tree.
// !caps: !exec
func xacInGitWorkTreeP() bool {
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"PATH=/usr/bin:/bin; [ \"$(git rev-parse --is-inside-work-tree 2>/dev/null)\" = true ]",
		},
		"",
	)
	return (nth(0, ex) == 0)
}

// Handle --setup-git-diff: configure diff.alien.textconv with a canonical render path and safely update .gitattributes.
// !caps: (!io !fs !exec !try)
func xacDoSetupGitDiff(opts XacOpts, selfDir string, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "setup-git-diff", e, 1, t0)),
		(renderBin0(xacResolveRenderBin(opts, selfDir)))(),
		func() any {
			renderBin := xacRealpath(renderBin0)
			lang := alGet(opts, "setup-git-diff")
			textconv := alCat(xacShQuote(renderBin), " --lang ", xacShQuote(lang), " --file")
			attrLine := "*.aln diff=alien"
			dry := (!(alGet(opts, "dry-run") == nil))
			if ((renderBin == nil) || (!alTruthy(xacAbsPathP(renderBin)))) {
				return xacErrOpts(
					opts,
					"setup-git-diff",
					alCat("refusing to store a non-absolute render path in git config: ", renderBin0),
					1,
					t0,
				)
			} else if alTruthy(xacGitattributesUnsafeP()) {
				return xacErrOpts(
					opts,
					"setup-git-diff",
					".gitattributes is a symlink or not a regular file; refusing to modify it",
					1,
					t0,
				)
			} else if ((!alTruthy(dry)) && (!alTruthy(xacInGitWorkTreeP()))) {
				return xacErrOpts(
					opts,
					"setup-git-diff",
					"not inside a git work tree (run --setup-git-diff from within a git repository); nothing was written",
					1,
					t0,
				)
			} else if alTruthy(dry) {
				ms := xacFormatMs((sysTimeNs() - t0))
				if alTruthy(alGet(opts, "json")) {
					print(
						bytesConcat(
							[]any{
								"{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":true,\"lang\":",
								xacJsonStr(lang),
								",\"config_key\":\"diff.alien.textconv\"",
								",\"textconv\":",
								xacJsonStr(textconv),
								",\"attr\":",
								xacJsonStr(attrLine),
								",\"ms\":",
								ms,
								"}",
							},
						),
					)
				} else {
					print(alCat("Would run: git config diff.alien.textconv \"", textconv, "\""))
					print(alCat("Would ensure .gitattributes contains: ", attrLine))
				}
				return 0
			} else {
				ga := xacEnsureGitattributes(attrLine)
				if (!(nth(0, ga) == 0)) {
					return xacErrOpts(
						opts,
						"setup-git-diff",
						xacPickErrMsg(nth(1, ga), nth(2, ga), "failed to update .gitattributes"),
						1,
						t0,
					)
				} else {
					ex := sysExec([]any{"git", "config", "diff.alien.textconv", textconv}, "")
					rc := nth(0, ex)
					out := nth(1, ex)
					err := nth(2, ex)
					if (!(rc == 0)) {
						return xacErrOpts(
							opts,
							"setup-git-diff",
							xacPickErrMsg(out, err, "git config diff.alien.textconv failed"),
							xacNormRc(rc),
							t0,
						)
					} else {
						ms := xacFormatMs((sysTimeNs() - t0))
						if alTruthy(alGet(opts, "json")) {
							print(
								bytesConcat(
									[]any{
										"{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":false,\"lang\":",
										xacJsonStr(lang),
										",\"config_key\":\"diff.alien.textconv\"",
										",\"textconv\":",
										xacJsonStr(textconv),
										",\"attr\":",
										xacJsonStr(attrLine),
										",\"ms\":",
										ms,
										"}",
									},
								),
							)
						} else {
							print(alCat("Configured git diff.alien.textconv -> ", textconv))
							print(alCat("Ensured .gitattributes contains: ", attrLine))
						}
						return 0
					}
				}
			}
		}(),
	)
}

// Reject --caps and --check-contracts when invoked in a mode that does not enforce them.
func xacUnsupportedSecFlagsErr(opts XacOpts, mode string) any {
	if (!(alGet(opts, "caps") == nil)) {
		return alCat(mode, " does not support --caps")
	} else if alTruthy(alGet(opts, "check-contracts")) {
		return alCat(mode, " does not support --check-contracts")
	} else {
		return nil
	}
}

// Reject compiler flags (--caps, --check-contracts, --shake, --profile, --trace, --minos, --sdk-version, --lib-prefix,
// or non-x86-64-linux --acr) unsupported by XAO linker mode.
func xacUnsupportedXaoFlagsErr(opts XacOpts, mode string) any {
	secErr := xacUnsupportedSecFlagsErr(opts, mode)
	if (!(secErr == nil)) {
		return secErr
	} else if (alTruthy(alGet(opts, "acr")) && (!(alEqual(xacXaoLinkTarget(opts), "x86_64-linux")))) {
		return alCat(mode, " does not support --acr for non-x86-64-linux targets")
	} else if (alTruthy(alGet(opts, "acr")) && alTruthy(alGet(opts, "acr-rt-qos"))) {
		return alCat(mode, " does not support --acr-rt-qos")
	} else if alTruthy(alGet(opts, "shake")) {
		return alCat(mode, " does not support --shake")
	} else if alTruthy(alGet(opts, "profile")) {
		return alCat(mode, " does not support --profile / --profile-json")
	} else if (!(alGet(opts, "trace") == nil)) {
		return alCat(mode, " does not support --trace")
	} else if (!(alGet(opts, "minos") == nil)) {
		return alCat(mode, " does not support --minos")
	} else if (!(alGet(opts, "sdk-version") == nil)) {
		return alCat(mode, " does not support --sdk-version")
	} else if (!(alGet(opts, "lib-prefix") == nil)) {
		return alCat(mode, " does not support --lib-prefix")
	} else if (!(alGet(opts, "lib-tc") == nil)) {
		return alCat(mode, " does not support --lib-tc")
	} else if alTruthy(alGet(opts, "win64-leaf-tier2")) {
		return alCat(mode, " does not support --win64-leaf-tier2")
	} else if alTruthy(alGet(opts, "freestanding")) {
		return alCat(mode, " does not support --freestanding")
	} else {
		return nil
	}
}

// Build the Alien expression that unpacks validated --args and appends optional --file-arg/--aln-file-arg values.
func xacSjitArgsExpr(fargSnap any, hasLfarg bool) string {
	e0 := "(if (and (pairp raw-args) (null (cdr raw-args)) (let ((a0 (car raw-args))) (or (null a0) (and (pairp a0) (xac-proper-list-p a0))))) (car raw-args) (error \"invalid --args: expected single proper list\"))"
	e1 := func() any { if (fargSnap == nil) { return e0 }; return alCat("(append ", e0, " (list (read-file ", xacLispStr(fargSnap), ")))") }()
	e2 := func() any { if (hasLfarg == nil) { return e1 }; return alCat("(append ", e1, " (list lfval))") }()
	return e2
}

// Generate the temporary Alien driver module invoking xa-jit-sandbox or xa-jit-sandbox-isolated (Tier-2 seccomp).
func xacSjitDriverSrc(fargSnap any, hasLfarg bool, fnName string, capsStr string, maxBytes string, maxSteps string, timeoutMs string, safeJit bool) string {
	argsExpr := xacSjitArgsExpr(fargSnap, hasLfarg)
	hdr := func() any {
		if (alTruthy(safeJit) && alTruthy(hasLfarg)) {
			return "(xac-safe-jit-run b c r)"
		} else if alTruthy(safeJit) {
			return "(xac-safe-jit-run b r)"
		} else if alTruthy(hasLfarg) {
			return "(xac-safe-jit-run a b c r)"
		} else {
			return "(xac-safe-jit-run a b r)"
		}
	}()
	progParam := func() any { if alTruthy(safeJit) { return "(src-str str)" }; return "(forms (list a))" }()
	params := func() any { if alTruthy(hasLfarg) { return alCat("(", progParam, " (raw-args (list (list b))) (lfval (list c)))") }; return alCat("(", progParam, " (raw-args (list (list b))))") }()
	capsAnn := func() any { if (fargSnap == nil) { return "!jit" }; return "(!jit !fs-ro)" }()
	sbCall := func() any { if alTruthy(safeJit) { return alCat("(xa-jit-sandbox-isolated src-str ", xacLispStr(fnName), " args \"none\" ", maxBytes, " ", maxSteps, " ", timeoutMs, ")") }; return alCat("(xa-jit-sandbox forms ", xacLispStr(fnName), " args ", xacLispStr(capsStr), " ", maxBytes, " ", maxSteps, ")") }()
	return bytesConcat(
		[]any{
			"(def (xac-proper-list-p a) ((xs (list a))) -> bool\n",
			"  (if (null xs) t (let ((tl (cdr xs))) (if (null tl) t (if (pairp tl) (xac-proper-list-p tl) nil)))))\n",
			"(def ",
			hdr,
			" ",
			params,
			" -> r ",
			capsAnn,
			"\n",
			"  (let* ((args ",
			argsExpr,
			")\n",
			"         (res ",
			sbCall,
			"))\n",
			"    (if (and (vecp res) (fx>= (len res) 2) (eq (at res 0) 'ok))\n",
			"      (at res 1)\n",
			"      (let ((emsg (if (and (vecp res) (fx>= (len res) 2)) (at res 1) \"sandbox execution failed\")))\n",
			"        (error (if (stringp emsg) emsg (format-sexp emsg)))))))\n",
		},
	)
}

// Report whether the host kernel runs natively on AArch64 (`uname -m` is aarch64 or arm64).
// !caps: !exec
func xacJitHostA64P() bool {
	ex := sysExec([]any{"uname", "-m"}, "")
	m := func() any { if (nth(0, ex) == 0) { return xacTrim(nth(1, ex)) }; return "" }()
	return (alEqual(m, "aarch64") || alEqual(m, "arm64"))
}

// Report whether the host OS kernel is Darwin (`uname -s` is Darwin).
// !caps: !exec
func xacHostDarwinP() bool {
	ex := sysExec([]any{"uname", "-s"}, "")
	s := func() any { if (nth(0, ex) == 0) { return xacTrim(nth(1, ex)) }; return "" }()
	return alEqual(s, "Darwin")
}

// Report whether this CLI runs on a macOS Apple Silicon host: a zero-fork stat of the macOS SystemVersion.plist
// gates the `uname -sm` check, so a Linux host only pays one failed stat and never forks.
// !caps: (!fs-ro !exec !try)
func xacHostMacosArm64P() bool {
	return (alTruthy(xacRegularFileP("/System/Library/CoreServices/SystemVersion.plist")) &&
		alTruthy(func() any {
			ex := sysExec([]any{"uname", "-sm"}, "")
			return ((nth(0, ex) == 0) && alEqual(xacTrim(nth(1, ex)), "Darwin arm64"))
		}()))
}

// True when opts describe a source build (a --file/--aln-manifest input with no non-compile mode such as --fmt,
// --lean, --verify, --emit-air or --jit-aln), the only invocations whose default target follows the host.
// local
func xacSourceBuildP(opts XacOpts) bool {
	return (((!(alGet(opts, "file") == nil)) || (!(alGet(opts, "manifest") == nil))) &&
		(alGet(opts, "help") == nil) &&
		(xacActiveNonCompileFlag(opts) == nil))
}

// Native macOS Apple Silicon host defaults: a source build without --target targets aarch64-apple-darwin, and an
// aarch64-apple-darwin build links through host clang: --bin/--out-elf <path> becomes --link-exe <path>, and a build
// without any output flag links a private temporary executable (`darwin-tmp-link`; run under --run or --acr, then
// removed). Linux hosts and explicit non-Darwin targets keep their options unchanged.
// !caps: (!fs-ro !exec !try)
func xacHostDarwinOpts(opts XacOpts) XacOpts {
	tgt := alGet(opts, "target")
	if ((!alTruthy(xacSourceBuildP(opts))) ||
		(!((tgt == nil) || alEqual(tgt, "aarch64-apple-darwin"))) ||
		(!alTruthy(xacHostMacosArm64P()))) {
		return opts
	} else {
		o1 := func() any { if (tgt == nil) { return alPut(opts, "target", "aarch64-apple-darwin") }; return opts }()
		if alTruthy(alGet(o1, "lib")) {
			return o1
		} else if ((!(alGet(o1, "bin") == nil)) && (xacOutputModeCount(o1) == 1)) {
			return alNarrow[XacOpts](alPut(alDel(o1, "bin"), "link-exe", alGet(o1, "bin")))
		} else if (xacOutputModeCount(o1) == 0) {
			return alNarrow[XacOpts](alPut(o1, "darwin-tmp-link", true))
		} else {
			return o1
		}
	}
}

// Apply `xac-host-darwin-opts` to a successful option parse, passing parse errors through unchanged.
// !caps: (!fs-ro !exec !try)
func xacHostDarwinResult(r XacResult[any]) XacResult[any] {
	if alTruthy(alHead(r)) {
		return alCons(true, xacHostDarwinOpts(alTail(r)))
	} else {
		return r
	}
}

// Validate a PATH-discovered helper before exec: absolute, regular, executable and free of control characters, then
// `chk_hit`: neither it nor its directory is world-writable, every ancestor of the path and of its readlink -f target
// passes `anc_ok`, and entries under $HOME are owned by the current user.
// !caps: (!fs-ro !exec !try)
func xacJitSafeExecP(path any) bool {
	if ((!stringp(path)) ||
		(!alTruthy(xacAbsPathP(path))) ||
		(!alTruthy(xacRegularFileP(path))) ||
		(!alTruthy(xacExecutableP(path))) ||
		alTruthy(xacHasBadPathCtrlP(path))) {
		return nil
	} else {
		return (nth(
			0,
			sysExec([]any{"/bin/sh", "-c", alCat(xacShTrustFns(), "; chk_hit \"$1\""), "_", path}, ""),
		) == 0)
	}
}

// Locate one qemu binary: a system bin dir or verified ~/.local/bin first, else the first vetted absolute-$PATH hit
// (`path_hit`) that also passes `xac-jit-safe-exec-p`; nil when absent or unsafe.
// !caps: (!fs-ro !exec !try)
func xacJitFindQemuOne(name string) any {
	q1 := xacResolveExtBin(name)
	if (alTruthy(xacAbsPathP(q1)) && alTruthy(xacRegularFileP(q1)) && alTruthy(xacExecutableP(q1))) {
		return q1
	} else {
		ex := sysExec([]any{"/bin/sh", "-c", alCat(xacShTrustFns(), "; path_hit \"$1\""), "_", name}, "")
		q2 := func() any { if (nth(0, ex) == 0) { return nth(1, ex) }; return nil }()
		if alTruthy(xacJitSafeExecP(q2)) {
			return q2
		} else {
			return nil
		}
	}
}

// Locate qemu-aarch64 (or qemu-aarch64-static) used to run AArch64 compiler binaries on non-AArch64 hosts.
// !caps: (!fs-ro !exec !try)
func xacJitFindQemu() any {
	q1 := xacJitFindQemuOne("qemu-aarch64")
	if (!(q1 == nil)) {
		return q1
	} else {
		return xacJitFindQemuOne("qemu-aarch64-static")
	}
}

// Read a little-endian u16 at `off` of a raw byte string.
func xacJitU16At(raw any, off int64) int64 {
	return (alAt(raw, off) | alWrap(alShl(alAt(raw, alWrap((off + 1))), 8)))
}

// Read a little-endian u64 at `off`, returning -1 for values >= 2^60 (never valid ELF offsets or sizes here).
func xacJitU64At(raw any, off int64) int64 {
	lo := bytesU32At(raw, off)
	hi := bytesU32At(raw, alWrap((off + 4)))
	if (hi < 268435456) {
		return alWrap((lo + alWrap(alShl(hi, 32))))
	} else {
		return -1
	}
}

// Round a note field size up to the ELF 4-byte note alignment.
func xacJitAlign4(n int64) int64 {
	r := (n & 3)
	if (r == 0) {
		return n
	} else {
		return alWrap((n + alWrap((4 - r))))
	}
}

// Collect `(file-start . file-end)` ranges of non-empty PT_LOAD segments, or 'invalid when any PT_LOAD lies
// outside the file or has memsz < filesz.
func xacJitCollectLoads(raw any, flen int64, phoff int64, i int64, phnum int64, acc any) any {
	if (i >= phnum) {
		return acc
	} else {
		ph := alWrap((phoff + alWrap((i * 56))))
		pty := bytesU32At(raw, ph)
		if (pty == 1) {
			poff := xacJitU64At(raw, alWrap((ph + 8)))
			pfsz := xacJitU64At(raw, alWrap((ph + 32)))
			pmsz := xacJitU64At(raw, alWrap((ph + 40)))
			if ((poff < 0) || (pfsz < 0) || (pmsz < pfsz) || (poff > flen) || (pfsz > alWrap((flen - poff)))) {
				return alSym("invalid")
			} else {
				return xacJitCollectLoads(
					raw,
					flen,
					phoff,
					alWrap((i + 1)),
					phnum,
					func() any { if (pfsz > 0) { return alCons(alCons(poff, alWrap((poff + pfsz))), acc) }; return acc }(),
				)
			}
		} else {
			return xacJitCollectLoads(raw, flen, phoff, alWrap((i + 1)), phnum, acc)
		}
	}
}

// True iff the file range [lo, hi) lies entirely inside one collected PT_LOAD range.
func xacJitInLoadsP(lo int64, hi int64, loads any) bool {
	if (loads == nil) {
		return nil
	} else if ((lo >= alHead(alHead(loads))) && (hi <= alTail(alHead(loads)))) {
		return true
	} else {
		return xacJitInLoadsP(lo, hi, alTail(loads))
	}
}

// Walk the ELF notes in [pos, end) for the `ALIEN_AIR_1` JIT capability note (type 0x41495201) whose descriptor
// matches the ELF machine: 'm4b-x64-jit (EM_X86_64) or 'a64-air-jit (EM_AARCH64); nil if none is present.
func xacJitScanNoteEntries(raw any, pos int64, end int64, emach int64) any {
	if (alWrap((pos + 12)) > end) {
		return nil
	} else {
		nsz := bytesU32At(raw, pos)
		dsz := bytesU32At(raw, alWrap((pos + 4)))
		nty := bytesU32At(raw, alWrap((pos + 8)))
		if ((nsz > 1024) || (dsz > 4096)) {
			return nil
		} else {
			npad := xacJitAlign4(nsz)
			dpad := xacJitAlign4(dsz)
			nxt := alWrap((alWrap((pos + 12)) + alWrap((npad + dpad))))
			if ((nxt <= pos) || (nxt > end)) {
				return nil
			} else if ((nty == 1095324161) &&
				(nsz == 12) &&
				(dsz == 16) &&
				alEqual(alSub(raw, alWrap((pos + 12)), alWrap((pos + 24))), alCat("ALIEN_", "AIR_1", bytesByte(0)))) {
				desc := alSub(raw, alWrap((pos + 24)), alWrap((pos + 40)))
				if ((emach == 62) && alEqual(desc, alCat("M4B_X64_", "JIT_V01", bytesByte(0)))) {
					return alSym("m4b-x64-jit")
				} else if ((emach == 183) && alEqual(desc, alCat("A64_AIR_", "JIT_V01", bytesByte(0)))) {
					return alSym("a64-air-jit")
				} else {
					return xacJitScanNoteEntries(raw, nxt, end, emach)
				}
			} else {
				return xacJitScanNoteEntries(raw, nxt, end, emach)
			}
		}
	}
}

// Scan every PT_NOTE program header lying inside a PT_LOAD segment for the AIR JIT capability note.
func xacJitScanNotePhdrs(raw any, flen int64, phoff int64, i int64, phnum int64, loads any, emach int64) any {
	if (i >= phnum) {
		return nil
	} else {
		ph := alWrap((phoff + alWrap((i * 56))))
		pty := bytesU32At(raw, ph)
		if (pty == 4) {
			poff := xacJitU64At(raw, alWrap((ph + 8)))
			pfsz := xacJitU64At(raw, alWrap((ph + 32)))
			pmsz := xacJitU64At(raw, alWrap((ph + 40)))
			hit := func() any {
				if ((poff >= 64) &&
					(pfsz >= 12) &&
					(pfsz <= 65536) &&
					(pmsz >= pfsz) &&
					(poff <= flen) &&
					(pfsz <= alWrap((flen - poff))) &&
					alTruthy(xacJitInLoadsP(poff, alWrap((poff + pfsz)), loads))) {
					return xacJitScanNoteEntries(raw, poff, alWrap((poff + pfsz)), emach)
				} else {
					return nil
				}
			}()
			if (!(hit == nil)) {
				return hit
			} else {
				return xacJitScanNotePhdrs(raw, flen, phoff, alWrap((i + 1)), phnum, loads, emach)
			}
		} else {
			return xacJitScanNotePhdrs(raw, flen, phoff, alWrap((i + 1)), phnum, loads, emach)
		}
	}
}

// Structurally inspect a static ELF64 LE executable (ET_EXEC, EV_CURRENT, 64-byte header) and return (e_machine .
// note-kind) where note-kind is the AIR JIT capability found via PT_NOTE (or nil); (0 . nil) for unreadable, non-ELF
// or malformed files. Marker bytes appended to a file or stored in user data never count: only a bounded PT_NOTE
// inside a PT_LOAD does.
// !caps: (!fs-ro !try)
func xacJitInspectBin(path string) struct{ Head int64; Tail any } {
	if ((!alTruthy(xacRegularFileP(path))) || (xacFileSize(path) > 268435456)) {
		return struct{ Head int64; Tail any }{Head: 0, Tail: nil}
	} else {
		tr := xaTry(
			func() any {
				return mmapFile(path)
			},
		)
		if (vecp(tr) && (alLen(tr) >= 2) && alEq(alAt(tr, 0), alSym("ok"))) {
			raw := alAt(tr, 1)
			flen := func() any { if stringp(raw) { return alLen(raw) }; return 0 }()
			if ((flen >= 64) &&
				(alAt(raw, 0) == 127) &&
				(alAt(raw, 1) == 69) &&
				(alAt(raw, 2) == 76) &&
				(alAt(raw, 3) == 70) &&
				(alAt(raw, 4) == 2) &&
				(alAt(raw, 5) == 1) &&
				(alAt(raw, 6) == 1)) {
				etype := xacJitU16At(raw, 16)
				emach := xacJitU16At(raw, 18)
				phoff := xacJitU64At(raw, 32)
				phent := xacJitU16At(raw, 54)
				phnum := xacJitU16At(raw, 56)
				if ((etype == 2) &&
					(bytesU32At(raw, 20) == 1) &&
					(xacJitU16At(raw, 52) == 64) &&
					(phent == 56) &&
					(phnum >= 1) &&
					(phnum <= 128) &&
					(phoff >= 64) &&
					(phoff <= flen) &&
					(alWrap((phnum * 56)) <= alWrap((flen - phoff)))) {
					loads := xacJitCollectLoads(raw, flen, phoff, 0, phnum, nil)
					if (alEq(loads, alSym("invalid")) || (loads == nil)) {
						return struct{ Head int64; Tail any }{Head: 0, Tail: nil}
					} else {
						return struct{ Head int64; Tail any }{Head: emach, Tail: xacJitScanNotePhdrs(raw, flen, phoff, 0, phnum, loads, emach)}
					}
				} else {
					return struct{ Head int64; Tail any }{Head: 0, Tail: nil}
				}
			} else {
				return struct{ Head int64; Tail any }{Head: 0, Tail: nil}
			}
		} else {
			return struct{ Head int64; Tail any }{Head: 0, Tail: nil}
		}
	}
}

// Resolve the JIT compiler: an explicit --compiler wins; otherwise prefer an `alt-name` build (e.g.
// alien-compiler-a64) next to the CLI's real executable, or on an absolute $PATH entry when it passes
// `xac-jit-safe-exec-p`, before the default alien-compiler.
// !caps: (!fs-ro !exec !try)
func xacJitResolveCompFor(opts XacOpts, selfDir string, altName any) XacResult[string] {
	if ((alGet(opts, "compiler") == nil) && stringp(altName)) {
		sib := xacProbeExec(xacJoinAll(xacRealSelfDir(selfDir), []any{altName}))
		hit := func() any {
			if (sib == nil) {
				ph := xacWhich(altName)
				if alTruthy(xacJitSafeExecP(ph)) {
					return ph
				} else {
					return nil
				}
			} else {
				return sib
			}
		}()
		if (hit == nil) {
			return xacResolveCompiler(opts, selfDir)
		} else {
			return alCons(true, hit)
		}
	} else {
		return xacResolveCompiler(opts, selfDir)
	}
}

// Absolute, symlink-resolved form of a compiler path for running it under qemu-aarch64, whose option parser would
// otherwise take a relative path such as `-x/comp` for a flag; the path itself when it cannot be resolved.
// !caps: (!fs-ro !try)
func xacJitAbsComp(comp string) string {
	rp := xacRealpath(comp)
	if (stringp(rp) && alTruthy(xacAbsPathP(rp))) {
		return rp
	} else {
		return comp
	}
}

// Resolve how to run a --jit-aln compiler as (exec-prefix . compiler): AArch64 targets need an AArch64 AIR binary
// carrying the A64 JIT note (through qemu-aarch64 off-host); x86-64 needs a compiler carrying the M4B x86-64 JIT note.
// !caps: (!fs-ro !exec !try)
func xacJitResolveRunner(opts XacOpts, selfDir string) XacResult[any] {
	if alTruthy(xacA64TargetP(opts)) {
		hostA64 := xacJitHostA64P()
		qbin := func() any { if alTruthy(hostA64) { return nil }; return xacJitFindQemu() }()
		if ((!alTruthy(hostA64)) && (qbin == nil)) {
			return alCons(nil, "--jit-aln --target aarch64-linux requires qemu-aarch64 on this host (not found)")
		} else {
			cr := xacJitResolveCompFor(opts, selfDir, "alien-compiler-a64")
			if (alHead(cr) == nil) {
				return cr
			} else {
				comp := alTail(cr)
				info := xacJitInspectBin(comp)
				if alEq(alTail(info), alSym("a64-air-jit")) {
					if (qbin == nil) {
						return alCons(true, alCons(nil, comp))
					} else {
						return alCons(true, alCons([]any{qbin}, xacJitAbsComp(comp)))
					}
				} else if (alHead(info) == 183) {
					return alCons(nil, alCat("--jit-aln --target aarch64-linux requires a JIT-capable AArch64 AIR compiler binary (missing A64 AIR JIT ELF note in: ", comp, ")"))
				} else {
					return alCons(nil, alCat("--jit-aln --target aarch64-linux requires an AArch64 AIR compiler binary (pass --compiler <aarch64-compiler>; got non-AArch64 binary: ", comp, ")"))
				}
			}
		}
	} else {
		cr := xacResolveCompiler(opts, selfDir)
		if (alHead(cr) == nil) {
			return cr
		} else {
			comp := alTail(cr)
			if alEq(alTail(xacJitInspectBin(comp)), alSym("m4b-x64-jit")) {
				return alCons(true, alCons(nil, comp))
			} else {
				return alCons(nil, alCat("--jit-aln requires a JIT-capable x86-64 compiler binary (missing M4B x86-64 JIT ELF note in: ", comp, ")"))
			}
		}
	}
}

// Snapshot inputs into a private temp dir, execute the generated Tier-1/Tier-2 JIT sandbox driver (behind `exec-pfx`,
// e.g. qemu-aarch64, when non-nil), and format output.
// !caps: (!io !fs !exec !try)
func xacSjitRunDriver(opts XacOpts, execPfx XacStrlist, compiler string, jitPath string, ioPack []any, fnName string, capsStr string, maxBytes string, maxSteps string, timeoutMs string, safeJit bool, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "jit", e, 1, t0)),
		tmpDir(xacMktempDir("xa_cli_sjit"))(),
		func() any {
			inputPath := xacPathJoin(tmpDir, "input.aln")
			driverPath := xacPathJoin(tmpDir, "driver.aln")
			src := nth(0, ioPack)
			argsSrc := nth(1, ioPack)
			argsBody := func() any {
				if alTruthy(argsSrc) {
					sb := xacSkipShebang(argsSrc, alLen(argsSrc))
					if (sb > 0) {
						return alSub(argsSrc, sb, alLen(argsSrc))
					} else {
						return argsSrc
					}
				} else {
					return nil
				}
			}()
			fargData := nth(2, ioPack)
			lfargData := nth(3, ioPack)
			wrappedArgs := func() any { if alTruthy(argsBody) { return alCat("((", argsBody, "\n))") }; return "((nil))" }()
			hasFarg := (!(fargData == nil))
			hasLfarg := (!(lfargData == nil))
			fargSnap := func() any { if alTruthy(hasFarg) { return xacPathJoin(tmpDir, "file_arg.dat") }; return nil }()
			lfargSnap := func() any { if alTruthy(hasLfarg) { return xacPathJoin(tmpDir, "aln_file_arg.aln") }; return nil }()
			_w1 := writeFile(inputPath, src)
			_w1b := func() any { if alTruthy(hasFarg) { return writeFile(fargSnap, fargData) }; return nil }()
			_w1c := func() any { if alTruthy(hasLfarg) { return writeFile(lfargSnap, lfargData) }; return nil }()
			drv := xacSjitDriverSrc(fargSnap, hasLfarg, fnName, capsStr, maxBytes, maxSteps, timeoutMs, safeJit)
			_w3 := writeFile(driverPath, drv)
			inFlag := func() any { if alTruthy(safeJit) { return "--file-arg" }; return "--aln-file-arg" }()
			r0 := reverse(
				append(
					execPfx,
					[]any{
						compiler,
						"--jit-aln",
						driverPath,
						"--call",
						"xac-safe-jit-run",
						inFlag,
						inputPath,
						"--args",
						wrappedArgs,
					},
				),
			)
			r0b := func() any { if alTruthy(hasLfarg) { return xacPushOptKv(r0, "--aln-file-arg", lfargSnap) }; return r0 }()
			r1 := xacPushOptFlag(r0b, "--raw", alGet(opts, "raw"))
			r2 := xacPushOptFlag(r1, "--format-program", alGet(opts, "format-program"))
			r3 := xacPushOptFlag(r2, "--gc-stats", alGet(opts, "gc-stats"))
			gcszS := alGet(opts, "gc-size")
			r4 := func() any { if alTruthy(xacPosUintStr(gcszS)) { return xacPushOptKv(r3, "--gc-size", gcszS) }; return r3 }()
			r5 := xacPushOptFlag(r4, "--no-typecheck", alGet(opts, "no-typecheck"))
			r6 := xacPushOptFlag(r5, "--strict-types", alGet(opts, "strict-types"))
			cmd := reverse(r6)
			ex := sysExec(cmd, "")
			_rm := xacRmTempDir(tmpDir)
			rc := nth(0, ex)
			out := nth(1, ex)
			err := nth(2, ex)
			nrc := xacNormRc(rc)
			modeS := func() any { if alTruthy(safeJit) { return "safe-jit" }; return "sandbox" }()
			if alTruthy(alGet(opts, "json")) {
				if (rc == 0) {
					print(
						bytesConcat(
							[]any{
								"{\"ok\":true,\"stage\":\"jit\",\"mode\":",
								xacJsonStr(modeS),
								",\"file\":",
								xacJsonStr(jitPath),
								",\"fn\":",
								xacJsonStr(fnName),
								",\"stdout\":",
								xacJsonStr(out),
								",\"stderr\":",
								xacJsonStr(err),
								",\"rc\":0,\"ms\":",
								xacFormatMs((sysTimeNs() - t0)),
								"}",
							},
						),
					)
					return 0
				} else {
					return xacEmitJsonErrFn(
						"jit",
						xacPickErrMsg(out, err, "JIT sandbox execution failed"),
						fnName,
						nrc,
						t0,
					)
				}
			} else {
				xacForwardIo(out, err)
				return nrc
			}
		}(),
	)
}

// Handle --jit-aln with --sandbox or --safe-jit: enforce size/limit/caps guards, read inputs, and launch the sandbox driver.
// !caps: (!io !fs !exec !try)
func xacDoJitSandboxed(opts XacOpts, selfDir string, safeJit bool, t0 int64) int64 {
	capsStr := alMapGetOr(opts, "caps", "none")
	maxBytes := alMapGetOr(opts, "max-bytes", "4194304")
	maxSteps := alMapGetOr(opts, "max-steps", "1000000")
	timeoutMs := alMapGetOr(opts, "timeout-ms", "5000")
	fnName := alMapGetOr(opts, "run", "main")
	jitPath := alGet(opts, "jit-aln")
	argsRaw := alGet(opts, "args")
	farg := alGet(opts, "file-arg")
	lfarg := alGet(opts, "aln-file-arg")
	if alTruthy(alGet(opts, "check-contracts")) {
		return xacErrOpts(
			opts,
			"jit",
			"--jit-aln --sandbox/--safe-jit does not support --check-contracts",
			1,
			t0,
		)
	} else if (alTruthy(safeJit) && (!(alEqual(capsStr, "none")))) {
		return xacErrOpts(opts, "jit", "--safe-jit requires --caps none (fail closed)", 1, t0)
	} else if (!(alTruthy(xacEvalLimitOkP(maxBytes)) &&
		alTruthy(xacEvalLimitOkP(maxSteps)) &&
		alTruthy(xacEvalLimitOkP(timeoutMs)))) {
		return xacErrOpts(
			opts,
			"jit",
			"--max-bytes, --max-steps, and --timeout-ms must be positive decimal integers (at most 18 digits)",
			1,
			t0,
		)
	} else if ((alLen(fnName) == 0) ||
		alTruthy(xacHasBadCtrlP(fnName)) ||
		alTruthy(xacHasBadCtrlP(capsStr)) ||
		alTruthy(xacHasBadCtrlP(jitPath)) ||
		alTruthy(xacHasBadCtrlP(argsRaw)) ||
		alTruthy(xacHasBadCtrlP(farg)) ||
		alTruthy(xacHasBadCtrlP(lfarg))) {
		return xacErrOpts(
			opts,
			"jit",
			"unsafe control character or empty function name in safe-jit input",
			1,
			t0,
		)
	} else if ((!(argsRaw == nil)) && (alLen(argsRaw) > 1048576)) {
		return xacErrOpts(opts, "jit", "--args exceeds 1048576 byte limit", 1, t0)
	} else if (!alTruthy(xacRegularFileP(jitPath))) {
		return xacErrOpts(opts, "jit", alCat("JIT input file not found: ", jitPath), 1, t0)
	} else if (xacFileSize(jitPath) > 1048576) {
		return xacErrOpts(opts, "jit", alCat("JIT input file exceeds 1048576 byte limit: ", jitPath), 1, t0)
	} else if ((!(farg == nil)) && ((!alTruthy(xacRegularFileP(farg))) || (xacFileSize(farg) > 1048576))) {
		return xacErrOpts(
			opts,
			"jit",
			alCat("--file-arg missing or exceeds 1048576 byte limit: ", farg),
			1,
			t0,
		)
	} else if ((!(lfarg == nil)) && ((!alTruthy(xacRegularFileP(lfarg))) || (xacFileSize(lfarg) > 1048576))) {
		return xacErrOpts(
			opts,
			"jit",
			alCat("--aln-file-arg missing or exceeds 1048576 byte limit: ", lfarg),
			1,
			t0,
		)
	} else {
		return xacLetOkWith(
			e(xacErrOpts(opts, "jit", e, 1, t0)),
			argsSrc(xacValidateArgs(argsRaw))(
				runner(xacJitResolveRunner(opts, selfDir)),
				src(xacTryReadFile(jitPath)),
				fargData(func() any { if (farg == nil) { return alCons(true, nil) }; return xacTryReadFile(farg) }()),
				lfargData(func() any { if (lfarg == nil) { return alCons(true, nil) }; return xacTryReadFile(lfarg) }()),
			),
			func() any {
				if (alLen(src) > 1048576) {
					return xacErrOpts(opts, "jit", alCat("JIT input file exceeds 1048576 byte limit: ", jitPath), 1, t0)
				} else if ((!(fargData == nil)) && (alLen(fargData) > 1048576)) {
					return xacErrOpts(opts, "jit", alCat("--file-arg exceeds 1048576 byte limit: ", farg), 1, t0)
				} else if ((!(lfargData == nil)) && (alLen(lfargData) > 1048576)) {
					return xacErrOpts(opts, "jit", alCat("--aln-file-arg exceeds 1048576 byte limit: ", lfarg), 1, t0)
				} else {
					return xacSjitRunDriver(
						opts,
						alHead(runner),
						alTail(runner),
						jitPath,
						[]any{src, argsSrc, fargData, lfargData},
						fnName,
						capsStr,
						maxBytes,
						maxSteps,
						timeoutMs,
						safeJit,
						t0,
					)
				}
			}(),
		)
	}
}

// Handle --jit-aln: validate the target (x86-64, or aarch64-linux through qemu off-host), then route --sandbox/--safe-jit to the
// sandboxed driver or direct JIT; --fp-contract=fast is rejected for every JIT mode (no JIT frontend stamps it; off is its behavior).
// !caps: (!io !fs !exec !try)
func xacDoJit(opts XacOpts, selfDir string, t0 int64) int64 {
	safeJit := (!(alGet(opts, "safe-jit") == nil))
	sandbox := (!(alGet(opts, "sandbox") == nil))
	a64 := xacA64TargetP(opts)
	if alEqual(alGet(opts, "fp-contract"), "fast") {
		return xacErrOpts(
			opts,
			"jit",
			"--jit-aln does not support --fp-contract=fast (including --sandbox, --safe-jit, and --target aarch64-linux); use --fp-contract=off, or compile an ELF, XAO, or object build",
			1,
			t0,
		)
	} else if (!(alGet(opts, "bench") == nil)) {
		return xacErrOpts(opts, "jit", "--jit-aln does not support --bench", 1, t0)
	} else if alTruthy(alGet(opts, "profile")) {
		return xacErrOpts(opts, "jit", "--jit-aln does not support --profile / --profile-json", 1, t0)
	} else if (!(alGet(opts, "trace") == nil)) {
		return xacErrOpts(opts, "jit", "--jit-aln does not support --trace", 1, t0)
	} else if alTruthy(alGet(opts, "format-program")) {
		return xacErrOpts(opts, "jit", "--jit-aln does not support --format-program", 1, t0)
	} else if (alTruthy(a64) && alTruthy(safeJit) && (!alTruthy(xacJitHostA64P()))) {
		return xacErrOpts(
			opts,
			"jit",
			"--jit-aln --target aarch64-linux --safe-jit requires a native aarch64 host (seccomp-bpf is unsupported under qemu-aarch64; use --sandbox for Tier-1 in-process sandboxing)",
			1,
			t0,
		)
	} else if (alTruthy(safeJit) || alTruthy(sandbox)) {
		return xacDoJitSandboxed(opts, selfDir, safeJit, t0)
	} else {
		secErr := xacUnsupportedSecFlagsErr(opts, "--jit-aln")
		if (!(secErr == nil)) {
			return xacErrOpts(opts, "jit", secErr, 1, t0)
		} else {
			jitPath := alGet(opts, "jit-aln")
			if (!alTruthy(xacRegularFileP(jitPath))) {
				return xacErrOpts(opts, "jit", alCat("JIT input file not found: ", jitPath), 1, t0)
			} else {
				return xacLetOkWith(
					e(xacErrOpts(opts, "jit", e, 1, t0)),
					(runner(xacJitResolveRunner(opts, selfDir)))(),
					xacLetTagged(
						e(xacErrOpts(opts, "jit", e, 1, t0)),
						alSym("bundled"),
						bundledPath,
						bpair,
						xacPrepareBundledFileEx(opts, jitPath, nil, selfDir, runner),
						func() any {
							mac := xacMacroCompileInput(opts, runner, bundledPath, bpair)
							mpair := func() any { if alEq(alHead(mac), alSym("expanded")) { return alTail(mac) }; return nil }()
							workPath := func() any { if alTruthy(mpair) { return alTail(mpair) }; return bundledPath }()
							compiler := alTail(runner)
							runFn := alGet(opts, "run")
							base0 := append(
								alHead(runner),
								func() any {
									if alTruthy(alGet(opts, "no-typecheck")) {
										return []any{compiler, "--no-typecheck", "--jit-aln", workPath}
									} else if alTruthy(alGet(opts, "strict-types")) {
										return []any{compiler, "--strict-types", "--jit-aln", workPath}
									} else {
										return []any{compiler, "--jit-aln", workPath}
									}
								}(),
							)
							base1 := func() any { if (runFn == nil) { return base0 }; return append(base0, []any{"--call", runFn}) }()
							cmd := xacAppendRunFlags(base1, opts)
							ex := sysExec(cmd, "")
							rc := nth(0, ex)
							out := nth(1, ex)
							err := nth(2, ex)
							nrc := xacNormRc(rc)
							xacCleanupMac(mpair)
							xacCleanupBundle(bpair)
							if alTruthy(alGet(opts, "json")) {
								if (rc == 0) {
									print(
										bytesConcat(
											[]any{
												"{\"ok\":true,\"stage\":\"jit\",\"file\":",
												xacJsonStr(jitPath),
												",\"stdout\":",
												xacJsonStr(out),
												",\"stderr\":",
												xacJsonStr(err),
												",\"rc\":0,\"ms\":",
												xacFormatMs((sysTimeNs() - t0)),
												"}",
											},
										),
									)
									return 0
								} else {
									return xacEmitJsonErr("jit", xacPickErrMsg(out, err, "JIT execution failed"), nrc, t0)
								}
							} else {
								xacForwardIo(out, err)
								return nrc
							}
						}(),
					),
				)
			}
		}
	}
}

