// [Alien pure view (go) | 21 fns, 0 structs | 11 effectful]
// effects: sys-exec=22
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// Write formatted source bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
// !caps: !io
func xafWriteStdout(s string) any {
	if (alLen(s) == 0) {
		return nil
	} else {
		return writeStdout(s)
	}
}

// POSIX shell helper checking that no ancestor directory or leaf of `$1` is a symlink (allowing macOS /tmp and /var via os_lnk).
// local
func xafShChkPfx() string {
	return "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; "
}

// Check via shell test whether a path is a symlink, traverses a symlinked ancestor, or is a non-regular file so `-i` refuses to clobber it.
// !caps: !exec
func xafNotRegularP(path string) bool {
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			alCat("PATH=/usr/bin:/bin; ", xafShPortableFns(), xafShChkPfx(), "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then exit 0; else exit 1; fi"),
			"_",
			path,
		},
		"",
	)
	return (nth(0, ex) == 0)
}

// POSIX shell prelude shared with alien/alien-run (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
// runs GNU `stat -c FMT` or the BSD `stat -f` translation, `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`),
// and `cp_mode` copies a mode (`chmod --reference`); the other helpers are unused here.
func xafShPortableFns() string {
	return "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; "
}

// Return the POSIX shell script that safely writes via temp-file + chmod + atomic rename with symlink/ancestor/hardlink/RO guards.
func xafAtomicScript() string {
	return alCat("PATH=/usr/bin:/bin; ", xafShPortableFns(), xafShChkPfx(), "if ! chk_pfx \"$1\" || [ -L \"$1\" ] || [ ! -f \"$1\" ]; then echo \"alien-fmt: refusing to overwrite symlink or non-regular file: $1\" >&2; exit 1; fi; if [ \"$(st %h -- \"$1\")\" != 1 ]; then echo \"alien-fmt: refusing to rewrite a file with multiple hard links (rename would break the link): $1\" >&2; exit 1; fi; case \"$(st %A -- \"$1\")\" in ??w*) ;; *) echo \"alien-fmt: refusing to overwrite a read-only file: $1\" >&2; exit 1;; esac; d=$(dirname -- \"$1\"); b=$(basename -- \"$1\"); t=$(mktemp -- \"$d/.${b}.fmt.XXXXXX\") || exit 1; cat > \"$t\" && cp_mode \"$1\" \"$t\" && mv_t \"$t\" \"$1\" || { rm -f -- \"$t\"; exit 1; }")
}

// Print a runtime diagnostic to stderr without a Lisp backtrace and return exit code 1.
// local
// !caps: !io
func xafFail(msg string) int64 {
	printErr(msg)
	return 1
}

// Atomically replace a regular file in place with formatted output via `xaf-atomic-script`, returning (values ok err).
// !caps: (!fs !exec)
func xafWriteAtomic(path string, out string) (any, any) {
	ex := sysExec([]any{"/bin/sh", "-c", xafAtomicScript(), "_", path}, out)
	rc := nth(0, ex)
	if (rc == 0) {
		return true, nil
	} else {
		return nil, alCat("alien-fmt write error for ", path, ": ", xafTrimRight(nth(2, ex)))
	}
}

// Safely read a regular file under `xa-try`, rejecting stat errors, directories, FIFOs, and non-regular files.
// !caps: (!fs-ro !try)
func xafReadSourceSafe(path string) (any, any) {
	stR := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	if (!(vecp(stR) && alEq(alAt(stR, 0), alSym("ok")))) {
		return nil, alCat("cannot stat ", path, ": ", alStr(func() any { if vecp(stR) { return alAt(stR, 1) }; return stR }()))
	} else {
		st := alAt(stR, 1)
		if (st == nil) {
			return nil, alCat("cannot read ", path, ": file not found")
		} else if alTruthy(nth(3, st)) {
			return nil, alCat("cannot read ", path, ": is a directory")
		} else if (!((nth(2, st) & 61440) == 32768)) {
			return nil, alCat("cannot read ", path, ": not a regular file")
		} else {
			rd := xaTry(
				func() any {
					return readFile(path)
				},
			)
			if (vecp(rd) && alEq(alAt(rd, 0), alSym("ok"))) {
				return true, alAt(rd, 1)
			} else {
				return nil, alCat("cannot read ", path, ": ", alStr(func() any { if vecp(rd) { return alAt(rd, 1) }; return rd }()))
			}
		}
	}
}

// Format, check, or atomically rewrite each CLI input file while enforcing comment preservation.
// !caps: (!io !fs !exec !try)
func xafProcessFiles(files XafStrlist, inPlace any, checkOnly any, flags []any, changedCnt int64) int64 {
	if (files == nil) {
		if (alTruthy(checkOnly) && (changedCnt > 0)) {
			return xafFail(alCat("alien-fmt --check: ", alStr(changedCnt), " file(s) need formatting"))
		} else {
			return 0
		}
	} else {
		path := alHead(files)
		if (alTruthy(inPlace) && alTruthy(xafNotRegularP(path))) {
			return xafFail(alCat("alien-fmt: refusing to format symlink or non-regular file in place: ", path))
		} else {
			rok, src := xafReadSourceSafe(path)
			if (rok == nil) {
				return xafFail(alCat("alien-fmt: ", src))
			} else {
				ok, chg, out := xafFormatSource(src, flags)
				if (ok == nil) {
					return xafFail(alCat("alien-fmt parse error in ", path, ": ", chg))
				} else if ((!(alEq(src, out))) && (!(alTruthy(xafCheckCommentsPreserved(src, out))))) {
					return xafFail(alCat("alien-fmt internal error: comment drift in ", path))
				} else if alTruthy(checkOnly) {
					if alTruthy(chg) {
						print(alCat("[DIFF] ", path))
						return xafProcessFiles(alTail(files), inPlace, checkOnly, flags, alWrap((changedCnt + 1)))
					} else {
						return xafProcessFiles(alTail(files), inPlace, checkOnly, flags, changedCnt)
					}
				} else if alTruthy(inPlace) {
					if alTruthy(chg) {
						wok, werr := xafWriteAtomic(path, out)
						if (wok == nil) {
							return xafFail(werr)
						} else {
							print(alCat("[FMT] ", path, " (", alStr(alLen(src)), " -> ", alStr(alLen(out)), " B)"))
							return xafProcessFiles(alTail(files), inPlace, checkOnly, flags, alWrap((changedCnt + 1)))
						}
					} else {
						return xafProcessFiles(alTail(files), inPlace, checkOnly, flags, changedCnt)
					}
				} else {
					hasMore := (!(alTail(files) == nil))
					if (alTruthy(hasMore) && (alLen(out) > 0) && (!(alAt(out, -1) == 10))) {
						xafWriteStdout(alCat(out, "\n"))
					} else {
						xafWriteStdout(out)
					}
					return xafProcessFiles(alTail(files), inPlace, checkOnly, flags, changedCnt)
				}
			}
		}
	}
}

// Collect all remaining arguments after `--` as literal file paths.
func xafParseCliFiles(args XafStrlist, files XafStrlist) XafStrlist {
	if (args == nil) {
		return reverse(files)
	} else {
		return xafParseCliFiles(alTail(args), alCons(alHead(args), files))
	}
}

// Treat a following option as a missing discovery value, not as a prefix or number.
func xafDiscValueMissingP(args any) any {
	if (alTail(args) == nil) {
		return true
	} else {
		next := alHead(alTail(args))
		return (alEqual(next, "-i") ||
			alEqual(next, "-h") ||
			((alLen(next) >= 2) && (alAt(next, 0) == 45) && (alAt(next, 1) == 45)))
	}
}

// Parse CLI flags (`-i`, `--check`, `--self-test`, `--no-*`, `--fold-*`, `--discover-*`) and file arguments.
// Slot 6 of dcfg records explicit tuning (slots 4/5 track higher-order vs standard discovery), independently of the tuning values or the discovery mode.
func xafParseCli(args any, inPlace any, checkOnly any, selfTest any, flags any, dcfg any, files any) any {
	if (args == nil) {
		return []any{inPlace, checkOnly, selfTest, flags, reverse(files), dcfg}
	} else {
		a := alHead(args)
		if alEqual(a, "--") {
			return []any{inPlace, checkOnly, selfTest, flags, xafParseCliFiles(alTail(args), files), dcfg}
		} else if (alEqual(a, "-h") || alEqual(a, "--help")) {
			return []any{alSym("help"), nil, nil, flags, nil, dcfg}
		} else if (alEqual(a, "-i") || alEqual(a, "--in-place")) {
			return xafParseCli(alTail(args), true, checkOnly, selfTest, flags, dcfg, files)
		} else if alEqual(a, "--check") {
			return xafParseCli(alTail(args), inPlace, true, selfTest, flags, dcfg, files)
		} else if alEqual(a, "--self-test") {
			return xafParseCli(alTail(args), inPlace, checkOnly, true, flags, dcfg, files)
		} else if alEqual(a, "--no-letstar") {
			return xafParseCli(alTail(args), inPlace, checkOnly, selfTest, alPut(flags, 0, nil), dcfg, files)
		} else if alEqual(a, "--no-thread") {
			return xafParseCli(alTail(args), inPlace, checkOnly, selfTest, alPut(flags, 1, nil), dcfg, files)
		} else if alEqual(a, "--no-cond") {
			return xafParseCli(alTail(args), inPlace, checkOnly, selfTest, alPut(flags, 2, nil), dcfg, files)
		} else if alEqual(a, "--no-and") {
			return xafParseCli(alTail(args), inPlace, checkOnly, selfTest, alPut(flags, 3, nil), dcfg, files)
		} else if alEqual(a, "--fold-macros") {
			return xafParseCli(alTail(args), inPlace, checkOnly, selfTest, alPut(flags, 4, true), dcfg, files)
		} else if alEqual(a, "--fold-discovered") {
			return xafParseCli(alTail(args), inPlace, checkOnly, selfTest, alPut(flags, 5, true), dcfg, files)
		} else if alEqual(a, "--discover-macros") {
			return xafParseCli(
				alTail(args),
				inPlace,
				checkOnly,
				selfTest,
				flags,
				alPut(alPut(dcfg, 0, true), 5, true),
				files,
			)
		} else if alEqual(a, "--discover-higher-order") {
			return xafParseCli(
				alTail(args),
				inPlace,
				checkOnly,
				selfTest,
				flags,
				alPut(alPut(dcfg, 0, true), 4, true),
				files,
			)
		} else if alEqual(a, "--discover-prefix") {
			if alTruthy(xafDiscValueMissingP(args)) {
				return []any{alSym("usage-error"), "--discover-prefix requires an argument", nil, flags, nil, dcfg}
			} else {
				pfx := alHead(alTail(args))
				if (!alTruthy(xafDiscValidPrefixP(pfx))) {
					return []any{alSym("usage-error"), alCat("invalid --discover-prefix: ", pfx), nil, flags, nil, dcfg}
				} else {
					return xafParseCli(
						alTail(alTail(args)),
						inPlace,
						checkOnly,
						selfTest,
						flags,
						alPut(alPut(dcfg, 1, pfx), 6, true),
						files,
					)
				}
			}
		} else if (alEqual(a, "--discover-min-gain") || alEqual(a, "--discover-max")) {
			if alTruthy(xafDiscValueMissingP(args)) {
				return []any{alSym("usage-error"), alCat(a, " requires an argument"), nil, flags, nil, dcfg}
			} else {
				ok, v := xafDiscParseNonnegInt(alHead(alTail(args)))
				if (ok == nil) {
					return []any{
						alSym("usage-error"),
						alCat("invalid ", a, ": ", alHead(alTail(args))),
						nil,
						flags,
						nil,
						dcfg,
					}
				} else {
					slot := func() any { if alEqual(a, "--discover-min-gain") { return 2 }; return 3 }()
					return xafParseCli(
						alTail(alTail(args)),
						inPlace,
						checkOnly,
						selfTest,
						flags,
						alPut(alPut(dcfg, slot, v), 6, true),
						files,
					)
				}
			}
		} else if ((alLen(a) > 1) && (alAt(a, 0) == 45)) {
			return []any{alSym("usage-error"), alCat("unknown option: ", a), nil, flags, nil, dcfg}
		} else {
			return xafParseCli(alTail(args), inPlace, checkOnly, selfTest, flags, dcfg, alCons(a, files))
		}
	}
}

// Return the one-line CLI usage summary for `alien-fmt`.
func xafUsageLine() string {
	return "Usage: alien-fmt [--self-test | -i | --check | --discover-macros | --discover-higher-order] [--no-letstar] [--no-thread] [--no-cond] [--no-and] [--fold-macros | --fold-discovered] [--discover-prefix <pfx>] [--discover-min-gain <n>] [--discover-max <n>] [--] <file.aln ...>"
}

// Print full CLI help text describing formatting, folding, and discovery options.
// !caps: !io
func xafPrintHelp() int64 {
	print(xafUsageLine())
	print("  -i, --in-place   Rewrite files in place (atomic rename; refuses symlinks, non-regular files,")
	print("                   read-only files and files with more than one hard link)")
	print("  --check          Report files that need formatting; exit 1 if any")
	print("  --self-test      Run the built-in self-test")
	print("  --fold-macros    Fold repeated shapes into lib/macros.aln (Tier 1) and in-file macros (Tier 2) calls")
	print("  --fold-discovered  Fold the macros defined at the top of the input (see --discover-macros) back into the code")
	print("  --discover-macros / --discover-higher-order  Choose one; cannot combine with -i, --check, or formatting flags")
	print("  --discover-prefix <pfx>, --discover-min-gain <n>, --discover-max <n>  Tune macro discovery")
	print("  --help, -h       Show this help message")
	return 0
}

// Reports CLI usage errors without a Lisp backtrace.
// !caps: !io
func xafCliError(msg string) int64 {
	printErr(alCat("alien-fmt: ", msg, " (try --help)"))
	return 2
}

// Parse argv using shared CLI defaults; discovery tracks explicit mode/tuning even when values equal defaults.
func xafCliConfig(args any) any {
	return xafParseCli(
		args,
		nil,
		nil,
		nil,
		[]any{true, true, true, true, nil, nil},
		[]any{nil, "auto-mac-", 25, 15, nil, nil, nil},
		nil,
	)
}

// Reject combinations that would silently ignore a requested CLI action or setting.
func xafCliModeError(inPlace any, checkOnly any, selfTest any, flags any, dcfg any, files any) any {
	formatting := alOr(
		(!(alTruthy(alAt(flags, 0)))),
		func() any {
			return alOr(
				(!(alTruthy(alAt(flags, 1)))),
				func() any {
					return alOr(
						(!(alTruthy(alAt(flags, 2)))),
						func() any {
							return alOr(
								(!(alTruthy(alAt(flags, 3)))),
								func() any {
									return alOr(alAt(flags, 4), func() any { return alAt(flags, 5) })
								},
							)
						},
					)
				},
			)
		},
	)
	noPass := ((!(alTruthy(alAt(flags, 0)))) ||
		(!(alTruthy(alAt(flags, 1)))) ||
		(!(alTruthy(alAt(flags, 2)))) ||
		(!(alTruthy(alAt(flags, 3)))))
	discovery := alAt(dcfg, 0)
	tuning := alAt(dcfg, 6)
	if (alTruthy(selfTest) &&
		(alTruthy(inPlace) ||
			alTruthy(checkOnly) ||
			alTruthy(discovery) ||
			alTruthy(tuning) ||
			alTruthy(formatting) ||
			(!(files == nil)))) {
		return "--self-test cannot be combined with formatting, discovery, or file arguments"
	} else if (alTruthy(inPlace) && alTruthy(checkOnly)) {
		return "-i/--in-place and --check are mutually exclusive"
	} else if (alTruthy(alAt(flags, 4)) && alTruthy(alAt(flags, 5))) {
		return "--fold-macros and --fold-discovered are mutually exclusive"
	} else if (alTruthy(alAt(flags, 5)) && alTruthy(noPass)) {
		return "--fold-discovered cannot be combined with --no-* formatting flags"
	} else if (alTruthy(alAt(dcfg, 4)) && alTruthy(alAt(dcfg, 5))) {
		return "--discover-macros and --discover-higher-order are mutually exclusive"
	} else if (alTruthy(tuning) && (!alTruthy(discovery))) {
		return "discovery tuning requires --discover-macros or --discover-higher-order"
	} else if (alTruthy(discovery) && (alTruthy(inPlace) || alTruthy(checkOnly) || alTruthy(formatting))) {
		return "macro discovery cannot be combined with -i/--in-place, --check, or formatting flags"
	} else if ((files == nil) &&
		(alTruthy(inPlace) || alTruthy(checkOnly) || alTruthy(discovery) || alTruthy(formatting))) {
		return "at least one input file is required"
	} else {
		return nil
	}
}

// Check self-test conflicts at the parser boundary to avoid recursively invoking the self-test on failure.
func xafStSelfTestConflictP(args any) any {
	cfg := xafCliConfig(alCons("--self-test", args))
	return alEqual(xafCliModeError(
		alAt(cfg, 0),
		alAt(cfg, 1),
		alAt(cfg, 2),
		alAt(cfg, 3),
		alAt(cfg, 5),
		alAt(cfg, 4),
	), "--self-test cannot be combined with formatting, discovery, or file arguments")
}

// Checks that parse errors, --check diffs, and discovery parse errors exit 1 cleanly without a Lisp backtrace.
// local
// !caps: (!io !fs !exec !try)
func xafStCliCleanErrors(self string) bool {
	mk := sysExec([]any{"mktemp", "-d", "/tmp/alien_fmt_ce_XXXXXX"}, "")
	rawTd := func() any { if (nth(0, mk) == 0) { return nth(1, mk) }; return "" }()
	td := func() any {
		n := alLen(rawTd)
		if ((n > 0) && (alAt(rawTd, alWrap((n - 1))) == 10)) {
			return alSub(rawTd, 0, alWrap((n - 1)))
		} else {
			return rawTd
		}
	}()
	if (alLen(td) == 0) {
		return nil
	} else {
		badF := alCat(td, "/bad.aln")
		dirtyF := alCat(td, "/dirty.aln")
		symF := alCat(td, "/sym.aln")
		realD := alCat(td, "/reald")
		symD := alCat(td, "/symd")
		ancF := alCat(realD, "/a.aln")
		symAncF := alCat(symD, "/a.aln")
		_md := sysMkdir(realD)
		_w1 := writeFile(badF, "(def f (x)\n")
		_w2 := writeFile(dirtyF, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n")
		_w3 := writeFile(ancF, "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n")
		_ln := sysExec([]any{"/bin/ln", "-s", dirtyF, symF}, "")
		_ln2 := sysExec([]any{"/bin/ln", "-s", realD, symD}, "")
		rBad := sysExec([]any{self, badF}, "")
		rChk := sysExec([]any{self, "--check", dirtyF}, "")
		rSym := sysExec([]any{self, "-i", symF}, "")
		rAnc := sysExec([]any{self, "-i", symAncF}, "")
		ancUntouched := alEqual(readFile(ancF), "(def f (x) (let ((a 1)) (let ((b 2)) (+ a b))))\n")
		rDsc := sysExec([]any{self, "--discover-macros", badF}, "")
		_rm := sysExec([]any{"rm", "-rf", "--", td}, "")
		noBt := func(r any) bool {
			return ((nth(0, r) == 1) &&
				(stringFind(nth(2, r), "LispError", 0) < 0) &&
				(stringFind(nth(2, r), "Backtrace:", 0) < 0))
		}
		ok := alAnd(
			noBt(rBad),
			func() any {
				return alAnd(
					(stringFind(nth(2, rBad), "parse error", 0) >= 0),
					func() any {
						return alAnd(
							noBt(rChk),
							func() any {
								return alAnd(
									(stringFind(nth(1, rChk), "[DIFF]", 0) >= 0),
									func() any {
										return alAnd(
											noBt(rSym),
											func() any {
												return alAnd(
													(stringFind(nth(2, rSym), "symlink", 0) >= 0),
													func() any {
														return alAnd(
															noBt(rAnc),
															func() any {
																return alAnd(
																	(stringFind(nth(2, rAnc), "symlink", 0) >= 0),
																	func() any {
																		return alAnd(ancUntouched, func() any { return noBt(rDsc) })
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
		print(alCat(func() any { if alTruthy(ok) { return "  [PASS] " }; return "[FAIL] " }(), "cli-clean-exit-1-no-backtrace"))
		return ok
	}
}

// Checks that discovery cannot mask a conflicting check, rewrite, fold, or self-test request.
// !caps: (!io !fs !exec !try)
func xafStCliDiscoveryModes() any {
	self := sysReadlink("/proc/self/exe")
	rCheck := sysExec([]any{self, "--check", "--discover-macros", "unused.aln"}, "")
	rWrite := sysExec([]any{self, "-i", "--discover-higher-order", "unused.aln"}, "")
	rFold := sysExec([]any{self, "--fold-discovered", "--discover-macros", "unused.aln"}, "")
	rBoth := sysExec([]any{self, "--discover-macros", "--discover-higher-order", "unused.aln"}, "")
	rReversed := sysExec([]any{self, "--discover-higher-order", "--discover-macros", "unused.aln"}, "")
	rTuning := sysExec([]any{self, "--discover-prefix", "foo", "unused.aln"}, "")
	rEmpty := sysExec([]any{self, "--check"}, "")
	rFmix1 := sysExec([]any{self, "--fold-macros", "--fold-discovered", "unused.aln"}, "")
	rFmix2 := sysExec([]any{self, "--fold-discovered", "--fold-macros", "unused.aln"}, "")
	rFno1 := sysExec([]any{self, "--fold-discovered", "--no-letstar", "unused.aln"}, "")
	rFno2 := sysExec([]any{self, "--no-letstar", "--fold-discovered", "unused.aln"}, "")
	ok := alAnd(
		(nth(0, rCheck) == 2),
		func() any {
			return alAnd(
				(stringFind(nth(2, rCheck), "macro discovery cannot be combined", 0) >= 0),
				func() any {
					return alAnd(
						(nth(0, rWrite) == 2),
						func() any {
							return alAnd(
								(stringFind(nth(2, rWrite), "macro discovery cannot be combined", 0) >= 0),
								func() any {
									return alAnd(
										(nth(0, rFold) == 2),
										func() any {
											return alAnd(
												(stringFind(nth(2, rFold), "macro discovery cannot be combined", 0) >= 0),
												func() any {
													return alAnd(
														(nth(0, rBoth) == 2),
														func() any {
															return alAnd(
																(stringFind(nth(2, rBoth), "mutually exclusive", 0) >= 0),
																func() any {
																	return alAnd(
																		(nth(0, rReversed) == 2),
																		func() any {
																			return alAnd(
																				alEqual(nth(2, rReversed), nth(2, rBoth)),
																				func() any {
																					return alAnd(
																						(nth(0, rTuning) == 2),
																						func() any {
																							return alAnd(
																								(stringFind(nth(2, rTuning), "discovery tuning requires", 0) >= 0),
																								func() any {
																									return alAnd(
																										(nth(0, rFmix1) == 2),
																										func() any {
																											return alAnd(
																												(stringFind(nth(2, rFmix1), "mutually exclusive", 0) >= 0),
																												func() any {
																													return alAnd(
																														(nth(0, rFmix2) == 2),
																														func() any {
																															return alAnd(
																																alEqual(nth(2, rFmix2), nth(2, rFmix1)),
																																func() any {
																																	return alAnd(
																																		(nth(0, rFno1) == 2),
																																		func() any {
																																			return alAnd(
																																				(stringFind(nth(2, rFno1), "cannot be combined", 0) >= 0),
																																				func() any {
																																					return alAnd(
																																						(nth(0, rFno2) == 2),
																																						func() any {
																																							return alAnd(
																																								alEqual(nth(2, rFno2), nth(2, rFno1)),
																																								func() any {
																																									return alAnd(
																																										xafStSelfTestConflictP([]any{"--discover-macros"}),
																																										func() any {
																																											return alAnd(
																																												xafStSelfTestConflictP([]any{"--no-letstar"}),
																																												func() any {
																																													return alAnd(
																																														xafStSelfTestConflictP([]any{"--discover-prefix", "foo"}),
																																														func() any {
																																															return alAnd(
																																																xafStSelfTestConflictP([]any{"--discover-min-gain", "25"}),
																																																func() any {
																																																	return ((nth(0, rEmpty) == 2) &&
																																																		(stringFind(nth(2, rEmpty), "at least one input file is required", 0) >= 0))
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
	print(alCat(func() any { if alTruthy(ok) { return "  [PASS] " }; return "[FAIL] " }(), "cli-discovery-modes-and-empty-check"))
	return alAnd(ok, func() any { return xafStCliCleanErrors(self) })
}

// Top-level `alien-fmt` CLI entrypoint dispatching help, self-test, macro discovery, and file formatting.
// !caps: (!io !fs !exec !try)
func xaCliMain() int64 {
	argv := sysArgv()
	args := func() any { if (argv == nil) { return nil }; return alTail(argv) }()
	cfg := xafCliConfig(args)
	inPlace := alAt(cfg, 0)
	checkOnly := alAt(cfg, 1)
	selfTest := alAt(cfg, 2)
	flags := alAt(cfg, 3)
	files := alAt(cfg, 4)
	dcfg := alAt(cfg, 5)
	if alEq(inPlace, alSym("help")) {
		return xafPrintHelp()
	} else if alEq(inPlace, alSym("usage-error")) {
		return xafCliError(checkOnly)
	} else {
		err := xafCliModeError(inPlace, checkOnly, selfTest, flags, dcfg, files)
		if alTruthy(err) {
			return xafCliError(err)
		} else if alTruthy(selfTest) {
			return xafRunSelfTest()
		} else if (files == nil) {
			print(xafUsageLine())
			return 0
		} else if alTruthy(alAt(dcfg, 0)) {
			return xafDiscoverFiles(files, dcfg)
		} else {
			return xafProcessFiles(
				files,
				inPlace,
				checkOnly,
				func() any { if alTruthy(alAt(flags, 5)) { return []any{nil, nil, nil, nil, true, true} }; return flags }(),
				0,
			)
		}
	}
}

