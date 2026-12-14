// [Alien pure view (go) | 93 fns, 0 structs | 70 effectful]
// effects: sys-exec=20
package alien

import alMath "math"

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
func alList(xs ...any) []any { return xs }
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
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alInf(sign float64) float64 { var z float64; return sign / z }
func alNegZero() float64 { var z float64; return -z }
func alCatchReturn(fn func() any) (res any) {
	defer func() {
		if r := recover(); r != nil {
			res = r
		}
	}()
	return fn()
}
func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }
func alF16Narrow(x float64) int64 {
	bits := alMath.Float32bits(float32(x))
	sign, exp, frac := (bits>>16)&0x8000, (bits>>23)&255, bits&0x7fffff
	if exp == 255 && frac != 0 { return 0x7e00 }
	if exp >= 143 { return int64(sign | 0x7c00) }
	if exp < 102 { return int64(sign) }
	var base, shift, mant uint32 = 0, 126 - exp, frac | 0x800000
	if exp >= 113 { base, shift, mant = (exp-112)<<10, 13, frac }
	// Add half minus one, plus the retained bit for ties-to-even.
	rounded := (mant + ((1<<(shift-1))-1) + ((mant>>shift)&1)) >> shift
	return int64(sign | (base + rounded))
}

// Assert that none of `needles` appear in pre-bound haystack `h`.
// macro
func xarStMHasNoneIn(h any, needles ...any) any {
	if (needles == nil) {
		return alQuasiquote(alList(alSym("not"), nil))
	} else if (alTail(needles) == nil) {
		return alQuasiquote(alList(alSym("not"), alList(alSym("xar-str-contains-p"), alUnquote(h), alUnquote(alHead(needles)))))
	} else {
		return alQuasiquote(alList(alSym("and"), alList(alSym("not"), alList(alSym("xar-str-contains-p"), alUnquote(h), alUnquote(alHead(needles)))), alList(alSym("xar-st-m-has-none-in"), alUnquote(h), alUnquoteSplice(alTail(needles)))))
	}
}

// Evaluate `hay` once and assert that none of the listed substrings appear in it.
// macro
func xarStMHasNone(hay any, needles ...any) any {
	if (needles == nil) {
		return alQuasiquote(alList(alSym("progn"), alUnquote(hay), alList(alSym("not"), nil)))
	} else {
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("h#"), alUnquote(hay))), alList(alSym("xar-st-m-has-none-in"), alSym("h#"), alUnquoteSplice(needles))))
	}
}

// Evaluate `hay` once and check `(:has s1 ...)` and `(:no s1 ...)` substring assertions.
// macro
func xarStMChk(hay any, clauses ...any) any {
	go_ := func(self any, h any, cls any, acc any) any {
		if (cls == nil) {
			return reverse(acc)
		} else {
			cl := alHead(cls)
			chk := func() any { if alEq(alHead(cl), alSym(":no")) { return alQuasiquote(alList(alSym("xar-st-m-has-none-in"), alUnquote(h), alUnquoteSplice(alTail(cl)))) }; return alQuasiquote(alList(alSym("xar-has-all-in"), alUnquote(h), alUnquoteSplice(alTail(cl)))) }()
			return self(self, h, alTail(cls), alCons(chk, acc))
		}
	}
	if (clauses == nil) {
		return alQuasiquote(alList(alSym("progn"), alUnquote(hay), alList(alSym("not"), nil)))
	} else {
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("h#"), alUnquote(hay))), alList(alSym("and"), alUnquoteSplice(go_(go_, alQuasiquote(alSym("h#")), clauses, nil)))))
	}
}

// Render `forms` to one or more targets `(var lang [ann])`, binding each output string in a flat `let`.
// macro
func xarStMRender(forms any, specs any, body ...any) any {
	bforms := func() any { if (body == nil) { return []any{nil} }; return body }()
	go_ := func(self any, f any, sp any, acc any) any {
		if (sp == nil) {
			return reverse(acc)
		} else {
			it := alHead(sp)
			v := alHead(it)
			lg := alHead(alTail(it))
			an := func() any { if (alTail(alTail(it)) == nil) { return nil }; return alHead(alTail(alTail(it))) }()
			return self(self, f, alTail(sp), alCons(alQuasiquote(alList(alUnquote(v), alList(alSym("xar-st-m-r"), alUnquote(f), alUnquote(lg), alUnquote(an)))), acc))
		}
	}
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("fs#"), alUnquote(forms))), alList(alSym("let"), alUnquote(go_(go_, alQuasiquote(alSym("fs#")), specs, nil)), alUnquoteSplice(bforms))))
}

// Render `forms` with original `src` to one or more targets, binding each output string in a flat `let`.
// macro
func xarStMRenderSrc(src any, forms any, specs any, body ...any) any {
	bforms := func() any { if (body == nil) { return []any{nil} }; return body }()
	go_ := func(self any, s any, f any, sp any, acc any) any {
		if (sp == nil) {
			return reverse(acc)
		} else {
			it := alHead(sp)
			v := alHead(it)
			lg := alHead(alTail(it))
			an := func() any { if (alTail(alTail(it)) == nil) { return nil }; return alHead(alTail(alTail(it))) }()
			rhs := func() any {
				if alEq(lg, alSym(":go")) {
					return alQuasiquote(alList(alSym("xar-st-m-rgo"), alUnquote(s), alUnquote(f), alUnquote(an)))
				} else if alEq(lg, alSym(":cmp-src")) {
					return alQuasiquote(alList(alSym("xar-st-m-rcmp-src"), alUnquote(s), alUnquote(f), alUnquote(func() any { if (an == nil) { return []any{alSym("map")} }; return an }())))
				} else if alEq(lg, alSym(":cmp")) {
					return alQuasiquote(alList(alSym("xar-st-m-rcmp"), alUnquote(f), alUnquote(func() any { if (an == nil) { return "" }; return an }()), alList(alSym("map"))))
				} else {
					return alQuasiquote(alList(alSym("xar-st-m-rs"), alUnquote(s), alUnquote(f), alUnquote(lg), alUnquote(an)))
				}
			}()
			return self(self, s, f, alTail(sp), alCons(alQuasiquote(alList(alUnquote(v), alUnquote(rhs))), acc))
		}
	}
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("src#"), alUnquote(src)), alList(alSym("fs#"), alUnquote(forms))), alList(alSym("let"), alUnquote(go_(go_, alQuasiquote(alSym("src#")), alQuasiquote(alSym("fs#")), specs, nil)), alUnquoteSplice(bforms))))
}

// Validate one or more `(ok-var err-var fname content kind)` specs in `td` with automatic unlink.
// macro
func xarStMWithVal(td any, specs any, body ...any) any {
	bforms := func() any { if (body == nil) { return []any{nil} }; return body }()
	go_ := func(self any, tdv any, sp any) any {
		if (sp == nil) {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(bforms)))
		} else {
			it := alHead(sp)
			okv := alHead(it)
			errv := alHead(alTail(it))
			fn := alHead(alTail(alTail(it)))
			cnt := alHead(alTail(alTail(alTail(it))))
			knd := alHead(alTail(alTail(alTail(alTail(it)))))
			return alQuasiquote(alList(alSym("bind"), alList(alUnquote(okv), alUnquote(errv)), alList(alSym("xar-st-m-val"), alUnquote(tdv), alUnquote(fn), alUnquote(cnt), alUnquote(knd)), alUnquote(self(self, tdv, alTail(sp)))))
		}
	}
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("td#"), alUnquote(td))), alUnquote(go_(go_, alQuasiquote(alSym("td#")), specs))))
}

// Format boolean diagnostic flags `((label expr) ...)` into `" k1=<t|nil> k2=<t|nil>..."`.
// macro
func xarStMFlags(pairs ...any) any {
	go_ := func(self any, ps any, acc any) any {
		if (ps == nil) {
			return reverse(acc)
		} else {
			p := alHead(ps)
			return self(self, alTail(ps), alCons(alQuasiquote(alList(alSym("xar-st-m-tf"), alUnquote(alHead(alTail(p))))), alCons(alCat(" ", alHead(p), "="), acc)))
		}
	}
	return alQuasiquote(alList(alSym("cat"), alUnquoteSplice(go_(go_, pairs, nil))))
}

// Format validator result triples `((label ok err) ...)` using `xar-okstr`.
// macro
func xarStMOkstrs(triples ...any) any {
	go_ := func(self any, ts any, first any, acc any) any {
		if (ts == nil) {
			return reverse(acc)
		} else {
			it := alHead(ts)
			lbl := func() any { if alTruthy(first) { return alCat(alHead(it), "=") }; return alCat(" ", alHead(it), "=") }()
			return self(self, alTail(ts), nil, alCons(alQuasiquote(alList(alSym("xar-okstr"), alUnquote(alHead(alTail(it))), alUnquote(alHead(alTail(alTail(it)))))), alCons(lbl, acc)))
		}
	}
	return alQuasiquote(alList(alSym("cat"), alUnquoteSplice(go_(go_, triples, true, nil))))
}

// Return `"t"` for truthy and `"nil"` for nil in self-test diagnostic strings.
// local
func xarStMTf(b any) any {
	if alTruthy(b) {
		return "t"
	} else {
		return "nil"
	}
}

// Render `forms` to `lang` and return only the rendered output string.
// local
func xarStMR(forms any, lang any, ann any) any {
	out, _, _, _, _ := xarRenderProgram(forms, lang, ann)
	return out
}

// Render `forms` with original `src` to `lang` and return only the rendered output string.
// local
func xarStMRs(src any, forms any, lang any, ann any) any {
	out, _, _, _, _ := xarRenderProgramSrc(src, forms, lang, ann)
	return out
}

// Render `forms` with original `src` to Go and return only the rendered output string.
// local
func xarStMRgo(src any, forms any, ann any) any {
	out, _, _, _, _ := xarRenderGoProgramSrc(src, forms, ann)
	return out
}

// Render `forms` with original `src` to Compact Alien and return only the rendered output string.
// local
func xarStMRcmpSrc(src any, forms any, docmap any) any {
	out, _, _, _, _ := xarRenderCompactSrc(src, forms, docmap)
	return out
}

// Render `forms` from AST to Compact Alien and return only the rendered output string.
// local
func xarStMRcmp(forms any, pfx any, docmap any) any {
	out, _, _, _, _ := xarRenderCompact(forms, pfx, docmap)
	return out
}

// Write `content` to `td/fname`, validate with `kind`, unlink temp files, and return `(values ok err)`.
// local
// !caps: (!io !fs !exec)
func xarStMVal(td any, fname any, content any, kind any) (any, any) {
	p := xarPathJoin(td, fname)
	writeFile(p, content)
	ok, err := func() any {
	if alEqual(kind, "py") {
		return xarValidatePy(p)
	} else if alEqual(kind, "js") {
		return xarValidateJs(p)
	} else if alEqual(kind, "ts") {
		return xarValidateTs(p)
	} else if alEqual(kind, "rust") {
		return xarValidateRust(p, td)
	} else if alEqual(kind, "go") {
		return xarValidateGo(p)
	} else if alEqual(kind, "erl") {
		return xarValidateErl(p, td)
	} else {
		return xarValidateCpp(p)
	}
}()
	xarSafeUnlink(p)
	if (alEqual(kind, "erl") && (alLen(fname) > 4)) {
		xarSafeUnlink(xarPathJoin(td, alCat(alSub(fname, 0, alWrap((alLen(fname) - 4))), ".beam")))
	}
	return ok, err
}

// Print a `[PASS]` or `[FAIL]` self-test status line with optional detail text and return the boolean
// outcome.
// !caps: !io
func xarStReport(name any, ok any, detail any) any {
	print(alCat(func() any { if alTruthy(ok) { return "[PASS] " }; return "[FAIL] " }(), name, func() any { if (alLen(detail) == 0) { return "" }; return alCat(" -- ", detail) }()))
	return ok
}

// ---- Optional-tool preflight (python3/node are OPTIONAL; missing => explicit [SKIP]) ----
// sys-exec resolves bare names only in /usr/bin:/bin:/usr/local/bin: probe those dirs in that
// exact order (preferring Python >= 3.10 for PEP 634 match/case checks) plus validated
// $HOME/.local/bin and exec by absolute path. Skips are appended to <td>/skips.log.
// !caps: !fs-ro
func xarExecFileP(p any) any {
	st := sysStat(p)
	return ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && (!((nth(2, st) & 73) == 0)))
}

// Check that a system directory/binary (e.g. /usr/local/bin/python3) is not world-writable and
// (if group-writable) is owned by root or current user's group.
// !caps: !exec
func xarTrustedSysPathP(p any) any {
	shCmd := "chk() { m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; [ \"$4\" = root ] || [ -O \"$1\" ] || return 1;; esac; return 0; }; d=$(dirname -- \"$1\"); [ -f \"$1\" ] && [ -x \"$1\" ] && chk \"$d\" && chk \"$1\""
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", p}, "")
	return (alHead(ex) == 0)
}

// Probe a list of standard binary directories for an executable regular file matching the requested
// tool name.
// !caps: !fs-ro
func xarWhichLoop(name any, dirs any) any {
	if (dirs == nil) {
		return ""
	} else {
		p := alCat(alHead(dirs), "/", name)
		if alTruthy(xarExecFileP(p)) {
			return p
		} else {
			return xarWhichLoop(name, alTail(dirs))
		}
	}
}

// Safely locate an executable in `$HOME/.local/bin` only if both directory and binary pass ownership
// and non-world-writable checks.
// !caps: !exec
func xarWhichLocal(name any) any {
	shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac"
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", name}, "")
	if (alHead(ex) == 0) {
		return alHead(alTail(ex))
	} else {
		return ""
	}
}

// Probe a candidate Python binary to ensure its version is >= 3.10 as required by rendered Python code.
// !caps: !exec
func xarPy310OkP(p any) any {
	ex := sysExec([]any{p, "-c", "import sys; sys.exit(0 if sys.version_info >= (3, 10) else 1)"}, "")
	return (alHead(ex) == 0)
}

// Scan candidate Python paths with executable and optional `/usr/local/` trust checks, preferring the first >= 3.10 interpreter while keeping an older fallback.
// !caps: (!fs-ro !exec)
func xarWhichPyLoop(cands any, firstAny any, checkTrust any) (any, any) {
	if (cands == nil) {
		return nil, firstAny
	} else {
		p := alHead(cands)
		if ((alLen(p) > 0) &&
			alTruthy(xarExecFileP(p)) &&
			((!alTruthy(checkTrust)) ||
				(!(alTruthy(stringEqAt(p, 0, "/usr/local/")))) ||
				alTruthy(xarTrustedSysPathP(p)))) {
			if alTruthy(xarPy310OkP(p)) {
				return true, p
			} else {
				return xarWhichPyLoop(
					alTail(cands),
					func() any { if alEqual(firstAny, "") { return p }; return firstAny }(),
					checkTrust,
				)
			}
		} else {
			return xarWhichPyLoop(alTail(cands), firstAny, checkTrust)
		}
	}
}

// Resolve the best available `python3` binary across trusted system paths first, then user-owned `~/.local/bin` versioned candidates.
// !caps: (!fs-ro !exec)
func xarWhichPy() any {
	ok0, p0 := xarWhichPyLoop([]any{"/usr/bin/python3", "/bin/python3", "/usr/local/bin/python3"}, "", true)
	if alTruthy(ok0) {
		return p0
	} else {
		locCands := []any{
			xarWhichLocal("python3"),
			xarWhichLocal("python3.12"),
			xarWhichLocal("python3.11"),
			xarWhichLocal("python3.10"),
		}
		_, p1 := xarWhichPyLoop(locCands, p0, nil)
		return p1
	}
}

// Resolve an optional host tool (`python3`/`node`) to its absolute path across standard bin dirs and
// validated `$HOME/.local/bin`.
// !caps: (!fs-ro !exec)
func xarWhich(name any) any {
	if alEqual(name, "python3") {
		return xarWhichPy()
	} else {
		p := xarWhichLoop(name, []any{"/usr/bin", "/bin", "/usr/local/bin"})
		if alEqual(p, "") {
			return xarWhichLocal(name)
		} else {
			return p
		}
	}
}

// Verify that a cached tool path from the self-test temp directory still points to a trusted system or owned `~/.local/bin` executable.
// !caps: (!fs-ro !exec)
func xarTrustedCachedToolP(name any, p any) any {
	if alEqual(p, "") {
		return true
	} else if (alEqual(p, alCat("/usr/bin/", name)) || alEqual(p, alCat("/bin/", name))) {
		return xarExecFileP(p)
	} else if alEqual(p, alCat("/usr/local/bin/", name)) {
		return alAnd(xarExecFileP(p), func() any { return xarTrustedSysPathP(p) })
	} else if alEqual(name, "python3") {
		return (alEqual(p, xarWhichLocal("python3")) ||
			alEqual(p, xarWhichLocal("python3.12")) ||
			alEqual(p, xarWhichLocal("python3.11")) ||
			alEqual(p, xarWhichLocal("python3.10")))
	} else {
		return alEqual(p, xarWhichLocal(name))
	}
}

// Confirm that a self-test cache directory is a non-symlink, user-owned `0700` directory before trusting cached tool paths inside it.
// !caps: !exec
func xarCacheDirSafeP(td any) any {
	shCmd := "[ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -O \"$1\" ] && [ \"$(stat -c '%a' -- \"$1\" 2>/dev/null)\" = 700 ]"
	ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", td}, "")
	return (alHead(ex) == 0)
}

// Atomically write a resolved tool path (`chmod 600` + rename) into `td` so parallel self-test workers skip redundant tool discovery.
// !caps: !exec
func xarWriteToolCache(td any, name any, p any) any {
	shCmd := "t=$(mktemp \"$1/.tmp.tool.XXXXXX\") || exit 1; printf '%s' \"$3\" > \"$t\" && chmod 600 -- \"$t\" && mv -f -- \"$t\" \"$1/tool_$2.path\" || { rm -f -- \"$t\"; exit 1; }"
	return sysExec([]any{"/bin/sh", "-c", shCmd, "_", td, name, p}, "")
}

// Read-only cached lookup inside self-test temp dir (written atomically by xar-preflight-td before
// spawning workers). Strictly validates both td ownership/mode and the cached executable against
// the trusted system/$HOME/.local/bin allowlist; refuses any untrusted path.
// !caps: (!fs !exec)
func xarWhichCached(name any, refPath any) any {
	td := xarTdOf(refPath)
	cf := func() any { if alEqual(td, "") { return "" }; return alCat(td, "/tool_", name, ".path") }()
	if ((alLen(cf) > 0) && (!(sysStat(cf) == nil)) && alTruthy(xarCacheDirSafeP(td))) {
		p := readFile(cf)
		if alTruthy(xarTrustedCachedToolP(name, p)) {
			return p
		} else {
			return xarWhich(name)
		}
	} else {
		return xarWhich(name)
	}
}

// Extract the `xa_render_st_*` self-test temporary directory prefix from a test file path for skip
// logging.
func xarTdOf(path any) any {
	pos := stringFind(path, "xa_render_st_", 0)
	if (pos < 0) {
		return ""
	} else {
		sl := stringFind(path, "/", pos)
		if (sl < 0) {
			return path
		} else {
			return alSub(path, 0, sl)
		}
	}
}

// Extract the enclosing self-test temp directory (including per-case `c_<idx>` subdirectories) from a path so `[SKIP]` notices log to the right `skips.log`.
func xarSkipTdOf(path any) any {
	pos := stringFind(path, "xa_render_st_", 0)
	if (pos < 0) {
		return ""
	} else {
		sl := stringFind(path, "/", pos)
		if (sl < 0) {
			return path
		} else {
			nxt := alWrap((sl + 1))
			if alTruthy(stringEqAt(path, nxt, "c_")) {
				sl2 := stringFind(path, "/", nxt)
				if (sl2 < 0) {
					return path
				} else {
					return alSub(path, 0, sl2)
				}
			} else {
				return alSub(path, 0, sl)
			}
		}
	}
}

// Emit an explicit `[SKIP]` line for a missing optional tool and record it in the self-test
// `skips.log`.
// !caps: (!io !fs)
func xarSkip(tool any, label any, refPath any) any {
	td := xarSkipTdOf(refPath)
	print(alCat("[SKIP] ", label, ": ", tool, " not found"))
	if alEqual(td, "") {
		_ = nil
	} else {
		lp := alCat(td, "/skips.log")
		old := func() any { if (sysStat(lp) == nil) { return "" }; return readFile(lp) }()
		writeFile(lp, alCat(old, tool, "|", label, "\n"))
	}
	return nil
}

// Count newline characters in a string (used to tally recorded `[SKIP]` entries in `skips.log`).
func xarCountNl(s any, idx any, acc any) any {
	if (idx >= alLen(s)) {
		return acc
	} else {
		return xarCountNl(
			s,
			alWrap((idx + 1)),
			func() any { if (alAt(s, idx) == 10) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Read `skips.log` from the self-test temp directory and return the total number of skipped
// optional-tool checks.
// !caps: !fs
func xarSkipCount(td any) any {
	lp := alCat(td, "/skips.log")
	if (sysStat(lp) == nil) {
		return 0
	} else {
		return xarCountNl(readFile(lp), 0, 0)
	}
}

// "t" / "nil" / "skip" for report details
func xarOkstr(ok any, err any) any {
	if alEqual(err, "SKIPPED") {
		return "skip"
	} else if alTruthy(ok) {
		return "t"
	} else {
		return "nil"
	}
}

// Run an optional tool and compare trimmed stdout against `want`, returning (values ok-p detail-str).
// When `tool-path` is empty, logs `[SKIP]` and returns `(values t "SKIPPED")` without substituting expected stdout.
// !caps: (!io !fs !exec)
func xarExecExpect(toolName any, toolPath any, argv any, stdinS any, want any, label any, refPath any) (any, any) {
	if alEqual(toolPath, "") {
		xarSkip(toolName, label, refPath)
		return true, "SKIPPED"
	} else {
		res := sysExec(argv, stdinS)
		rc := alHead(res)
		got := xarTrim(alHead(alTail(res)))
		err := xarTrim(nth(2, res))
		if ((rc == 0) && alEqual(got, want)) {
			return true, got
		} else {
			return nil, alCat("rc=", alStr(rc), " got=", got, " err=", err)
		}
	}
}

// Boolean form of `xar-exec-expect` for `let*` bindings: true when the live run matched `want` or the
// optional tool is absent (an explicit `[SKIP]` is logged; expected stdout is never substituted).
// !caps: (!io !fs !exec)
func xarExecExpectOk(toolName any, toolPath any, argv any, stdinS any, want any, label any, refPath any) any {
	ok, _ := xarExecExpect(toolName, toolPath, argv, stdinS, want, label, refPath)
	return ok
}

// Return a parenthetical note when either optional live-execution detail is "SKIPPED", or "" when both ran.
func xarLiveSkipNote(d1 any, d2 any) any {
	if (alEqual(d1, "SKIPPED") || alEqual(d2, "SKIPPED")) {
		return " (optional live exec SKIPPED)"
	} else {
		return ""
	}
}

// Run dependency preflight for optional external validator tools, print availability, and cache resolved paths in `td` for parallel workers.
// !caps: (!io !fs !exec)
func xarPreflightTd(td any) any {
	print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/rustc/g++/go/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---")
	{
		py := xarWhich("python3")
		nd := xarWhich("node")
		tsc := xarWhich("tsc")
		gf := xarWhich("gofmt")
		el := xarWhich("erlc")
		erl := xarWhich("erl")
		rs := xarWhich("rustc")
		gp := xarWhich("g++")
		go_ := xarWhich("go")
		sw := xarWhich("swiftc")
		kt := xarWhich("kotlinc")
		xarWriteToolCache(td, "go", go_)
		xarWriteToolCache(td, "python3", py)
		xarWriteToolCache(td, "node", nd)
		xarWriteToolCache(td, "tsc", tsc)
		xarWriteToolCache(td, "gofmt", gf)
		xarWriteToolCache(td, "erlc", el)
		xarWriteToolCache(td, "erl", erl)
		xarWriteToolCache(td, "rustc", rs)
		xarWriteToolCache(td, "g++", gp)
		xarWriteToolCache(td, "swiftc", sw)
		xarWriteToolCache(td, "kotlinc", kt)
		print(alCat("  python3: ", func() any { if alEqual(py, "") { return "MISSING" }; return py }()))
		print(alCat("  node: ", func() any { if alEqual(nd, "") { return "MISSING" }; return nd }()))
		print(alCat("  tsc: ", func() any { if alEqual(tsc, "") { return "MISSING" }; return tsc }()))
		print(alCat("  gofmt: ", func() any { if alEqual(gf, "") { return "MISSING" }; return gf }()))
		print(alCat("  erlc: ", func() any { if alEqual(el, "") { return "MISSING" }; return el }()))
		print(alCat("  erl: ", func() any { if alEqual(erl, "") { return "MISSING" }; return erl }()))
		print(alCat("  rustc: ", func() any { if alEqual(rs, "") { return "MISSING" }; return rs }()))
		print(alCat("  g++: ", func() any { if alEqual(gp, "") { return "MISSING" }; return gp }()))
		print(alCat("  go: ", func() any { if alEqual(go_, "") { return "MISSING" }; return go_ }()))
		print(alCat("  swiftc: ", func() any { if alEqual(sw, "") { return "MISSING" }; return sw }()))
		print(alCat("  kotlinc: ", func() any { if alEqual(kt, "") { return "MISSING" }; return kt }()))
	}
	return print("--- end preflight ---")
}

// Print the startup dependency preflight banner reporting whether optional host validator tools
// were found.
// !caps: (!io !fs-ro !exec)
func xarPreflight() any {
	print("--- dependency preflight (python3/node/tsc/gofmt/erlc/erl/g++/swiftc/kotlinc are optional; checks needing them [SKIP] when missing) ---")
	{
		py := xarWhich("python3")
		nd := xarWhich("node")
		tsc := xarWhich("tsc")
		gf := xarWhich("gofmt")
		el := xarWhich("erlc")
		erl := xarWhich("erl")
		gp := xarWhich("g++")
		sw := xarWhich("swiftc")
		kt := xarWhich("kotlinc")
		print(alCat("  python3: ", func() any { if alEqual(py, "") { return "MISSING" }; return py }()))
		print(alCat("  node: ", func() any { if alEqual(nd, "") { return "MISSING" }; return nd }()))
		print(alCat("  tsc: ", func() any { if alEqual(tsc, "") { return "MISSING" }; return tsc }()))
		print(alCat("  gofmt: ", func() any { if alEqual(gf, "") { return "MISSING" }; return gf }()))
		print(alCat("  erlc: ", func() any { if alEqual(el, "") { return "MISSING" }; return el }()))
		print(alCat("  erl: ", func() any { if alEqual(erl, "") { return "MISSING" }; return erl }()))
		print(alCat("  g++: ", func() any { if alEqual(gp, "") { return "MISSING" }; return gp }()))
		print(alCat("  swiftc: ", func() any { if alEqual(sw, "") { return "MISSING" }; return sw }()))
		print(alCat("  kotlinc: ", func() any { if alEqual(kt, "") { return "MISSING" }; return kt }()))
	}
	return print("--- end preflight ---")
}

// Syntax-check a rendered Python file via `python3 -c 'import ast...'`, returning `(values t
// "SKIPPED")` if `python3` is absent.
// !caps: (!io !fs !exec)
func xarValidatePy(path any) (any, any) {
	py := xarWhichCached("python3", path)
	if alEqual(py, "") {
		xarSkip("python3", alCat("python syntax check ", path), path)
		return true, "SKIPPED"
	} else {
		res := sysExec([]any{py, "-c", "import ast, sys; ast.parse(open(sys.argv[1]).read())", path}, "")
		return (alHead(res) == 0), nth(2, res)
	}
}

// Syntax-check a rendered JS file via `node --check`, returning `(values t "SKIPPED")` if `node` is
// absent.
// !caps: (!io !fs !exec)
func xarValidateJs(path any) (any, any) {
	node := xarWhichCached("node", path)
	if alEqual(node, "") {
		xarSkip("node", alCat("javascript syntax check ", path), path)
		return true, "SKIPPED"
	} else {
		res := sysExec([]any{node, "--check", path}, "")
		return (alHead(res) == 0), nth(2, res)
	}
}

// Validate rendered TypeScript via Node `stripTypeScriptTypes` plus ESM `--check`, returning
// `(values t "SKIPPED")` if `node` or `stripTypeScriptTypes` is unavailable.
// !caps: (!io !fs !exec)
func xarValidateTs(path any) (any, any) {
	node := xarWhichCached("node", path)
	if alEqual(node, "") {
		xarSkip("node", alCat("typescript syntax check ", path), path)
		return true, "SKIPPED"
	} else {
		jsCmd := alCat("const fs=require('fs'), m=require('module'), cp=require('child_process');", "if(typeof m.stripTypeScriptTypes!=='function'){process.stdout.write('NO_STRIP_TS');process.exit(0);}", "const out=m.stripTypeScriptTypes(fs.readFileSync(process.argv[1],'utf8'),{mode:'transform'});", "const r=cp.spawnSync(process.execPath,['--input-type=module','--check'],{input:out,encoding:'utf8'});", "if(r.status!==0){process.stderr.write(r.stderr||'esm check failed');process.exit(r.status||1);}")
		res := sysExec([]any{node, "-e", jsCmd, path}, "")
		if ((alHead(res) == 0) && alEqual(nth(1, res), "NO_STRIP_TS")) {
			xarSkip("node(stripTypeScriptTypes)", alCat("typescript syntax check ", path), path)
			return true, "SKIPPED"
		} else {
			return (alHead(res) == 0), nth(2, res)
		}
	}
}

// Validate self-contained rendered Rust via `rustc --edition=2021 --crate-type=lib --emit=metadata`,
// returning `(values t "SKIPPED")` if `rustc` is absent.
// !caps: (!io !fs !exec)
func xarValidateRust(path any, td any) (any, any) {
	rs := xarWhichCached("rustc", path)
	if alEqual(rs, "") {
		xarSkip("rustc", alCat("rust syntax check ", path), path)
		return true, "SKIPPED"
	} else {
		rmeta := xarPathJoin(td, "check.rmeta")
		res := sysExec(
			[]any{rs, "--edition=2021", "--crate-type=lib", "--emit=metadata", "-o", rmeta, path},
			"",
		)
		xarSafeUnlink(rmeta)
		return (alHead(res) == 0), nth(2, res)
	}
}

// Validate rendered Go output syntax via `gofmt -e`, reporting an explicit `[SKIP]` when `gofmt` is absent.
// !caps: (!io !fs !exec)
func xarValidateGo(path any) (any, any) {
	gf := xarWhichCached("gofmt", path)
	if alEqual(gf, "") {
		xarSkip("gofmt", "go syntax check", path)
		return true, "SKIPPED"
	} else {
		res := sysExec([]any{gf, "-e", path}, "")
		return (alHead(res) == 0), nth(2, res)
	}
}

// Validate rendered Erlang output by compiling with `erlc` into a temp directory, reporting an explicit `[SKIP]` when `erlc` is absent.
// !caps: (!io !fs !exec)
func xarValidateErl(path any, td any) (any, any) {
	erlc := xarWhichCached("erlc", path)
	if alEqual(erlc, "") {
		xarSkip("erlc", "erlang erlc check", path)
		return true, "SKIPPED"
	} else {
		res := sysExec([]any{erlc, "-o", td, path}, "")
		return (alHead(res) == 0), alCat(nth(1, res), nth(2, res))
	}
}

// Validate rendered C++20 output via `g++ -std=c++20 -Wall -Wextra -Werror -fsyntax-only`, reporting an explicit `[SKIP]` when `g++` is absent.
// !caps: (!io !fs !exec)
func xarValidateCpp(path any) (any, any) {
	gpp := xarWhichCached("g++", path)
	if alEqual(gpp, "") {
		xarSkip("g++", "c++20 syntax check", path)
		return true, "SKIPPED"
	} else {
		res := sysExec([]any{gpp, "-std=c++20", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", path}, "")
		return (alHead(res) == 0), nth(2, res)
	}
}

// Compile a rendered C++20 program with `tool` (`g++` or `clang++`) under `-std=c++20 -Wall -Wextra -Werror` and execute it, expecting exit 0 and `want-out`.
// !caps: (!io !fs !exec)
func xarCompileRunCpp(tool any, path any, td any, wantOut any) (any, any) {
	bin := xarWhichCached(tool, path)
	if alEqual(bin, "") {
		xarSkip(tool, alCat("c++20 compile+run (", tool, ")"), path)
		return true, "SKIPPED"
	} else {
		exe := xarPathJoin(td, alCat("run_", tool))
		cres := sysExec([]any{bin, "-std=c++20", "-Wall", "-Wextra", "-Werror", path, "-o", exe}, "")
		if (!(alHead(cres) == 0)) {
			xarSafeUnlink(exe)
			return nil, alCat(tool, " compile: ", nth(2, cres))
		} else {
			rres := sysExec([]any{exe}, "")
			xarSafeUnlink(exe)
			if ((alHead(rres) == 0) && alEqual(nth(1, rres), wantOut)) {
				return true, ""
			} else {
				return nil, alCat(tool, " run rc=", alStr(alHead(rres)), " out=", nth(1, rres), " err=", nth(2, rres))
			}
		}
	}
}

// Synthetic Alien program exercising exports, structs, shadowing `let*`, `mv-let`, `case`, `cond`,
// `match`, f64, vectors, and quotes.
func xarStSyntheticSrc() any {
	return alCat("(export calc-pt)\n", "(defstruct pt x y)\n", "(defstruct box tag inner)\n", "(defun-local helper-inc (x)\n", "  (let* ((x (fx+ x 1))\n", "         (y (fx* x 2))\n", "         (x (fx+ y 3)))\n", "    x))\n", "(defun match-stmt-demo (bx)\n", "  (match bx\n", "    ((box 'ok (pt px py)) (fx+ px py))\n", "    (_ 0)))\n", "(defun calc-pt (a b s m v)\n", "  (let ((pt1 (make-pt a b))\n", "        (a (fx+ a 10)))\n", "    (mv-let (q r) (values (fx+ a b) (mod a 3))\n", "      (let* ((fn (lambda (k) (fx+ k q)))\n", "             (sub (slice s 0 2))\n", "             (ch (char-code-at sub 0))\n", "             (mv1 (map-put (make-map) 'k r))\n", "             (has (map-has mv1 'k))\n", "             (got (map-get mv1 'k))\n", "             (v0 (vec-ref v 0))\n", "             (fv (f64+ (f64 1) (f64 \"2.5\")))\n", "             (c1 (case got ((0 1) 'low) (2 'two) (else 'other)))\n", "             (c2 (cond ((null has) (error \"missing\")) ((fx> ch 0) (funcall fn r)) (t 0)))\n", "             (m1 (match (make-box 'ok pt1)\n", "                   ((box 'ok (pt px py)) (fx+ px py))\n", "                   (_ (error \"bad box\")))))\n", "        (let ((e1 (+ 1 (let ((z 2)) (if (fx= z 2) (fx+ m1 c2) (error \"never\"))))))\n", "          (values e1 v0 fv c1 (helper-inc 4) #(1 2 3) '(a 1 \"x\")))))))\n")
}

// Strip trailing ASCII whitespace and newlines from a string.
func xarTrimWsEnd(s any, i any) any {
	if (i <= 0) {
		return ""
	} else {
		cc := alAt(s, alWrap((i - 1)))
		if ((cc == 10) || (cc == 13) || (cc == 32) || (cc == 9)) {
			return xarTrimWsEnd(s, alWrap((i - 1)))
		} else {
			return alSub(s, 0, i)
		}
	}
}

// Convenience wrapper trimming trailing whitespace from a string (e.g. `sys-exec` stdout).
func xarTrim(s any) any {
	return xarTrimWsEnd(s, alLen(s))
}

// Create a scratch `/tmp/xa_render_st_XXXXXX` directory via `mktemp -d` for self-test syntax and
// execution checks.
// !caps: !exec
func xarMakeTempDir() any {
	res := sysExec([]any{"mktemp", "-d", "/tmp/xa_render_st_XXXXXX"}, "")
	if (alHead(res) == 0) {
		raw := nth(1, res)
		td := xarTrimWsEnd(raw, alLen(raw))
		if (alLen(td) > 0) {
			return td
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Remove `skips.log` and the self-test temporary directory once all checks complete.
// !caps: (!fs-rw !exec)
func xarRmTempDir(td any) any {
	if (!(td == nil)) {
		return sysExec([]any{"/bin/rm", "-rf", "--", td}, "")
	} else {
		return nil
	}
}

// Self-test rendering the synthetic all-features program to py/js/ts/rust and validating Python/JS
// syntax and idioms.
// !caps: (!io !fs !exec)
func xarStSynthetic(td any) any {
	return xarWithParsed(
		"synthetic-all-features",
		forms,
		xarStSyntheticSrc(),
		xarStMRender(
			forms,
			(pyOut("py", true))(jsOut("js", true), tsOut("ts"), rsOut("rust")),
			xarWithPyJsCheck(
				td,
				"syn",
				pyOut,
				jsOut,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					hasPure := alAnd(
						xarHasAll(pyOut, "pure view (python)", "0 effectful"),
						func() any {
							return xarHasAll(jsOut, "pure view (js)", "0 effectful")
						},
					)
					hasIdioms := alAnd(
						xarHasAll(pyOut, "@dataclass(frozen=True)", "match "),
						func() any {
							return alAnd(
								xarStrContainsP(jsOut, "function "),
								func() any {
									return alAnd(
										xarStrContainsP(tsOut, "export interface "),
										func() any {
											return xarStrContainsP(rsOut, "pub struct ")
										},
									)
								},
							)
						},
					)
					ok := alAnd(
						pyOk,
						func() any {
							return alAnd(jsOk, func() any { return alAnd(hasPure, func() any { return hasIdioms }) })
						},
					)
					return xarStReport(
						"synthetic-all-features",
						ok,
						func() any { if alTruthy(ok) { return "py ast.parse=0, js node--check=0, ts/rust idioms ok" }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags("pure"(hasPure), "idioms"(hasIdioms)), " py_err=", pyErr, " js_err=", jsErr) }(),
					)
				}(),
			),
		),
	)
}

// Self-test verifying pure-by-default banners, static capability comments/tags (`!io`, `!fs-ro`,
// `!dyn`, `!exec`), and absence of legacy `!pure`/`!IMPURE` markers.
// !caps: (!io !fs !exec)
func xarStEffectsPureByDefault(td any) any {
	src := alCat("(def pure-add ((x i64) (y i64)) -> i64 (+ x y))\n", "(def log-msg ((s str)) -> i64 !io (print s) 0)\n", "(def read-and-log ((p str)) -> i64 (!io !fs-ro) (print (read-file p)) 0)\n", "(def apply-dyn ((f (fn (i64) i64)) (x i64)) -> i64 !dyn (funcall f x))\n", "(def run-cmd ((cmd str)) -> i64 !exec (car (sys-exec (list cmd) \"\")))\n")
	return xarWithParsed(
		"effects-pure-by-default",
		forms,
		src,
		func() any {
			pyOut, _, _, ef1, _ := xarRenderProgram(forms, "py", nil)
			return xarStMRender(
				forms,
				jsOut("js")(tsOut("ts"), rsOut("rust")),
				func() any {
					cmpOut, _, _, ef5, _ := xarRenderProgram(forms, "compact", nil)
					return xarWithPyJsCheck(
						td,
						"eff",
						pyOut,
						jsOut,
						pyOk,
						pyErr,
						jsOk,
						jsErr,
						func() any {
							reCmp := xarParseLisp(cmpOut)
							noLegacy := ((!(alTruthy(xarStrContainsP(pyOut, "!IMPURE")))) &&
								(!(alTruthy(xarStrContainsP(jsOut, "!IMPURE")))) &&
								(!(alTruthy(xarStrContainsP(pyOut, "!pure")))) &&
								(!(alTruthy(xarStrContainsP(jsOut, "@pure")))))
							hasBanner := alAnd(
								(ef1 == 4),
								func() any {
									return alAnd(
										(ef5 == 4),
										func() any {
											return alAnd(
												xarHasAll(
													pyOut,
													"[Alien pure view (python) | 5 fns, 0 structs | 4 effectful]",
													"effects: sys-exec=1",
												),
												func() any {
													return xarStrContainsP(jsOut, "[Alien pure view (js) | 5 fns, 0 structs | 4 effectful]")
												},
											)
										},
									)
								},
							)
							hasCaps := alAnd(
								xarHasAll(
									pyOut,
									"# !caps: !io\n",
									"# !caps: (!io !fs-ro)\n",
									"# !caps: !dyn\n",
									"# !caps: !exec\n",
								),
								func() any {
									return alAnd(
										xarHasAll(jsOut, "@caps !io", "@caps (!io !fs-ro)", "@caps !dyn"),
										func() any {
											return alAnd(
												xarStrContainsP(tsOut, "@caps !dyn"),
												func() any {
													return alAnd(
														xarHasAll(rsOut, "// !caps: !dyn\n", "// !caps: (!io !fs-ro)\n"),
														func() any {
															return alAnd(
																(!(alHead(reCmp) == nil)),
																func() any {
																	return xarHasAll(cmpOut, "-> i64 !io", "-> i64 (!io !fs-ro)", "-> i64 !dyn")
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
							ok := alAnd(
								pyOk,
								func() any {
									return alAnd(
										jsOk,
										func() any {
											return alAnd(noLegacy, func() any { return alAnd(hasBanner, func() any { return hasCaps }) })
										},
									)
								},
							)
							return xarStReport(
								"effects-pure-by-default",
								ok,
								func() any { if alTruthy(ok) { return "py ast.parse=0, js node--check=0, pure-by-default & !io/!fs-ro/!dyn/!exec ok" }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags("leg"(noLegacy), "bnr"(hasBanner), "caps"(hasCaps)), " py_err=", pyErr, " js_err=", jsErr) }(),
							)
						}(),
					)
				}(),
			)
		}(),
	)
}

// Stress self-test rendering `bench/mini_alien.aln` (when present) to Python and JS and
// syntax-checking both.
// !caps: (!io !fs !exec)
func xarStMiniAlien(td any) any {
	if (!alTruthy(xarRegularFileP("bench/mini_alien.aln"))) {
		xarSkip("bench/mini_alien.aln", "stress-mini-alien", alCat(td, "/x"))
		return true
	} else {
		t0 := sysTimeNs()
		return xarWithParsed(
			"stress-mini-alien",
			forms,
			readFile("bench/mini_alien.aln"),
			func() any {
				pyOut, df, _, _, pyl := xarRenderProgram(forms, "py", nil)
				jsOut, _, _, _, jsl := xarRenderProgram(forms, "js", nil)
				dtMs := xarFormatMs((sysTimeNs() - t0))
				return xarWithPyJsCheck(
					td,
					"mini",
					pyOut,
					jsOut,
					pyOk,
					pyErr,
					jsOk,
					jsErr,
					func() any {
						ok := alAnd(pyOk, func() any { return jsOk })
						return xarStReport(
							"stress-mini-alien",
							ok,
							func() any { if alTruthy(ok) { return alCat("defuns=", alStr(df), " py_lines=", alStr(pyl), " js_lines=", alStr(jsl), " render_ms=", dtMs) }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), " py_err=", pyErr, " js_err=", jsErr) }(),
						)
					}(),
				)
			}(),
		)
	}
}

// Self-test checking gradual type hints, PEP 484 / JSDoc / TS / Rust signatures, typed containers,
// and short alias ops across all 4 target languages.
// !caps: (!io !fs !exec)
func xarStTypedHints(td any) any {
	src := alCat("(defstruct point (x i64) (y i64))\n", "(defstruct box (val f64))\n", "(defstruct legacy-pt (x y))\n", "(defstruct node (tag sym) val (next any))\n", "(struct pair-box (a i64) (b str))\n", "(defun add-pts ((a point) (b point)) -> point\n", "  (let (((x i64) (fx+ (point-x a) (point-x b)))\n", "        ((y i64) (fx+ (point-y a) (point-y b))))\n", "    (make-point x y)))\n", "(defun-local stats-fn ((xs (list i64)) (m (map str i64)) (fv f64-vec) n (f (fn (i64) i64))) -> (values i64 str)\n", "  (let* (((k i64) (funcall f (vec-ref xs 0)))\n", "         (v (f64-vec-ref fv 0)))\n", "    (values (fx+ k (map-get m \"a\")) (number-to-string n))))\n", "(def short-ops ((s str) (xs (list i64)) (v f64)) -> (values i64 str)\n", "  (bind (k c) (values (len xs) (byte s 0))\n", "    (let* ((m0 (map))\n", "           (m1 (map \"a\" k \"b\" c))\n", "           (m2 (put m1 \"c\" (int v)))\n", "           (m3 (del m2 \"b\"))\n", "           (ok (has m3 \"a\"))\n", "           (g (get m3 \"a\"))\n", "           (s1 (cat (sub s 0 1) (str g)))\n", "           (x0 (at xs 0))\n", "           (sy (sym s1)))\n", "      (values (if ok (+ x0 g) 0) (str sy)))))\n", "(def- local-inc ((x i64)) -> i64 (+ x 1))\n")
	return xarWithParsed(
		"typed-hints-all-langs",
		forms,
		src,
		xarStMRender(
			forms,
			pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")),
			xarWithPyJsCheck(
				td,
				"ty",
				pyOut,
				jsOut,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					pyChk := xarHasAll(
						pyOut,
						"def add_pts(a: Point, b: Point) -> Point:",
						"x: int",
						"val: float",
						"list[int]",
						"dict[str, int]",
						"list[float]",
						"tuple[int, str]",
						"y: object",
						"class PairBox:",
						"def short_ops(s: str, xs: list[int], v: float) -> tuple[int, str]:",
						"al_at(s, 0)",
						"al_int(v)",
						"map_del(m2, \"b\")",
						"def local_inc(x: int) -> int:",
					)
					jsChk := xarHasAll(
						jsOut,
						"@param {Point}",
						"@returns {Point}",
						"new Map([[\"a\", k], [\"b\", c]])",
						"al_at(s, 0n)",
						"al_int(v)",
					)
					tsChk := xarHasAll(
						tsOut,
						"export function addPts(a: Point, b: Point): Point",
						"readonly x: bigint;",
						"readonly val: number;",
						"ReadonlyMap<string, bigint>",
						"Float64Array",
						"export interface PairBox",
						"export function shortOps(s: string, xs: readonly bigint[], v: number): [bigint, string]",
						"new Map()",
						"al_len(xs)",
					)
					rsChk := xarHasAll(
						rsOut,
						"pub fn add_pts(a: Point, b: Point) -> Point",
						"pub x: i64,",
						"pub val: f64,",
						"HashMap<String, i64>",
						"Vec<f64>",
						"pub struct PairBox",
						"pub fn short_ops(s: String, xs: Vec<i64>, v: f64) -> (i64, String)",
						"HashMap::new()",
						"HashMap::from([(\"a\", k), (\"b\", c)])",
						"al_at(s, 0)",
						"(v as i64)",
						"g.to_string()",
					)
					ok := alAnd(
						pyOk,
						func() any {
							return alAnd(
								jsOk,
								func() any {
									return alAnd(
										pyChk,
										func() any {
											return alAnd(jsChk, func() any { return alAnd(tsChk, func() any { return rsChk }) })
										},
									)
								},
							)
						},
					)
					return xarStReport(
						"typed-hints-all-langs",
						ok,
						func() any { if alTruthy(ok) { return "py ast.parse=0 + PEP484, js node--check=0 + JSDoc, ts/rust typed ok" }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk)), " py_err=", pyErr, " js_err=", jsErr) }(),
					)
				}(),
			),
		),
	)
}

// Self-test verifying source-preserving compact rewriting: canonical renames, preserved
// comments/quotes, shadowing safety, size shrink, and re-parse parity.
// !caps: !io
func xarStCompact() any {
	src := alCat("; keep-this-comment!\n", "(defstruct pt (x i64) (y i64))\n", "(defun-local helper ((n i64)) -> i64 (fx+ n 1))\n", "(defun process ((s str) (i i64) (v vec) (fv f64-vec)) -> i64\n", "  (mv-let (a b) (values (string-length s) (vec-ref v 0))\n", "    (let* ((m0 (make-map))\n", "           (m1 (map-put m0 \"k\" (number-to-string a)))\n", "           (g (map-get m1 \"k\"))\n", "           (c (char-code-at s i))\n", "           (msg (string-append g \"\\n\\\"ok\\\"\"))\n", "           (q '(defun string-append map-get))\n", "           (fv-ok (fx+ (f64-vec-len fv) (f64->int (f64-vec-ref fv 0))))\n", "           (sh1 (let ((str \"x\")) (number-to-string 5)))\n", "           (sh2 (let ((sub (lambda (x) x))) (sub 1)))\n", "           (sh3 (let ((string-length (lambda (x) x)) (sub 1))\n", "                  (fx+ (string-length sub) (len msg)))))\n", "      (fx+ (helper b) (fx+ c (fx+ (string-length (car q)) (fx+ fv-ok (fx+ (string-length sh1) (fx+ sh2 sh3)))))))))\n")
	return xarWithParsed(
		"compact-rerender-roundtrip",
		forms,
		src,
		func() any {
			cmpOut := xarStMRcmpSrc(src, forms, map[any]any{})
			hasRenames := xarHasAll(
				cmpOut,
				"(def ",
				"(def- ",
				"(struct ",
				"(bind ",
				"(map)",
				"(cat ",
				"(get ",
				"(number-to-string a)",
				"(vec-ref v 0)",
				"(char-code-at s i)",
			)
			hasComment := xarStrContainsP(cmpOut, "; keep-this-comment!")
			hasQuote := xarStrContainsP(cmpOut, "'(defun string-append map-get)")
			hasF64vec := xarHasAll(cmpOut, "(f64-vec-len fv)", "(f64-vec-ref fv 0)")
			hasShadow := xarHasAll(cmpOut, "(number-to-string 5)", "(sub 1)", "(string-length sub)")
			hasTypes := xarStrContainsP(cmpOut, "((s str) (i i64) (v vec) (fv f64-vec)) -> i64")
			shrankOk := ((alLen(cmpOut) < alLen(src)) && (xarCountLines(cmpOut) == xarCountLines(src)))
			reparsedStd := xaStdParseLisp(cmpOut)
			reparsedFast := xarParseLisp(cmpOut)
			parseOk := ((!(alHead(reparsedFast) == nil)) &&
				(xarProperListLen(reparsedStd) == 3) &&
				(xarProperListLen(alTail(reparsedFast)) == 3))
			ok := alAnd(
				hasRenames,
				func() any {
					return alAnd(
						hasComment,
						func() any {
							return alAnd(
								hasQuote,
								func() any {
									return alAnd(
										hasF64vec,
										func() any {
											return alAnd(
												hasShadow,
												func() any {
													return alAnd(hasTypes, func() any { return alAnd(shrankOk, func() any { return parseOk }) })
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
			return xarStReport(
				"compact-rerender-roundtrip",
				ok,
				func() any {
					if alTruthy(ok) {
						return "renames, comments, f64-vec, quote-safety, shadowing, shrink, and parse-lisp ok"
					} else {
						return alCat("renames=", xarStMTf(hasRenames), xarStMFlags(
							"comment"(hasComment),
							"quote"(hasQuote),
							"f64vec"(hasF64vec),
							"shadow"(hasShadow),
							"types"(hasTypes),
							"shrink"(shrankOk),
							"parse"(parseOk),
						))
					}
				}(),
			)
		}(),
	)
}

// Self-test checking `(requires ...)` / `(ensures ...)` contract emission plus `i64-vec`, `f64-vec`,
// and `xa-jit-sandbox` rendering across all 5 targets.
// !caps: (!io !fs !exec)
func xarStContracts(td any) any {
	src := alCat("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n", "  (requires (<= lo hi))\n", "  (ensures (and (>= result lo) (<= result hi)))\n", "  (if (< x lo) lo (if (> x hi) hi x)))\n", "(def vec-op-demo ((xs i64-vec) (fv f64-vec) (g f64-vec)) -> i64\n", "  (requires (> (vec-len xs) 0))\n", "  (ensures (>= result 0))\n", "  (let* ((v1 (i64-vec-make 3 1))\n", "         (v2 (i64-vec-from-list '(1 2 3)))\n", "         (v3 (i64-vec-set v1 0 9))\n", "         (s1 (i64-vec-sum v3))\n", "         (fv2 (f64-vec-set fv 0 (f64 1)))\n", "         (fsum (f64-vec-sum (f64-vec-scale (f64-vec-mul (f64-vec-add fv2 g) fv) (f64 2))))\n", "         (jb (xa-jit-sandbox '((def id (z) z)) \"id\" '(1))))\n", "    (if (and (i64-vecp v2) (f64-vecp fv)) (+ (i64-vec-len xs) (+ (i64-vec-ref v2 0) (+ s1 (int fsum)))) jb)))\n")
	return xarWithParsed(
		"contracts-and-wave1",
		forms,
		src,
		xarStMRender(
			forms,
			pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")),
			func() any {
				cmpOut := xarStMRcmpSrc(src, forms, map[any]any{})
				return xarWithPyJsCheck(
					td,
					"ctr",
					pyOut,
					jsOut,
					pyOk,
					pyErr,
					jsOk,
					jsErr,
					func() any {
						pyChk := xarHasAll(
							pyOut,
							"assert (lo <= hi), \"requires\"",
							"assert ((result >= lo) and (result <= hi)), \"ensures\"",
							"return result",
							"xs: list[int]",
							"f64_vec_set(",
							"isinstance(fv, list)",
							"sum(",
						)
						jsChk := xarHasAll(
							jsOut,
							"@requires (lo <= hi)",
							"@ensures ((result >= lo) && (result <= hi))",
							"f64VecSet(",
							"(fv instanceof Float64Array)",
							"@param {bigint[]} xs",
						)
						tsChk := xarHasAll(
							tsOut,
							"@requires (lo <= hi)",
							"@ensures ((result >= lo) && (result <= hi))",
							"f64VecSet(",
							"xs: bigint[]",
						)
						rsChk := xarHasAll(
							rsOut,
							"debug_assert!((lo <= hi));",
							"debug_assert!(((result >= lo) && (result <= hi)));",
							"xs: Vec<i64>",
							"f64_vec_set(",
							"let result =",
						)
						cmpChk := xarHasAll(
							cmpOut,
							"(requires (<= lo hi))",
							"(requires (> (vec-len xs) 0))",
							"(f64-vec-set ",
							"(f64-vecp fv)",
							"(ensures (>= result 0))",
						)
						ok := alAnd(
							pyOk,
							func() any {
								return alAnd(
									jsOk,
									func() any {
										return alAnd(
											pyChk,
											func() any {
												return alAnd(
													jsChk,
													func() any {
														return alAnd(tsChk, func() any { return alAnd(rsChk, func() any { return cmpChk }) })
													},
												)
											},
										)
									},
								)
							},
						)
						return xarStReport(
							"contracts-and-wave1",
							ok,
							func() any {
								if alTruthy(ok) {
									return "py/js/ts/rust/compact contracts + i64-vec/f64-vec/sandbox ok"
								} else {
									return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags(
										"py_chk"(pyChk),
										"js_chk"(jsChk),
										"ts_chk"(tsChk),
										"rs_chk"(rsChk),
										"cmp_chk"(cmpChk),
									), " py_err=", pyErr, " js_err=", jsErr)
								}
							}(),
						)
					}(),
				)
			}(),
		),
	)
}

// Self-test checking `(data ...)` ADTs, recursive Rust `Box<T>`, `t`/`else` match defaults,
// `(decreases ...)` comments, and mmap/Unix-socket I/O accounting.
// !caps: (!io !fs !exec)
func xarStAdtAndDecreases(td any) any {
	src := alCat("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit n) n)\n", "    ((Add a b) (+ (eval-expr a) (eval-expr b)))))\n", "(def sample-expr () -> Expr\n", "  (Add (Lit 2) (Lit 3)))\n", "(def is-lit ((e Expr)) -> i64\n", "  (match e\n", "    ((Lit _) 1)\n", "    (t 0)))\n", "(def is-lit-expr ((e Expr)) -> i64\n", "  (+ 0 (match e\n", "         ((Lit _) 1)\n", "         (t 0))))\n", "(def is-add ((e Expr)) -> i64\n", "  (match e\n", "    ((Add _ _) 1)\n", "    (else 0)))\n", "(def bool-t ((b bool)) -> i64\n", "  (match b\n", "    (t 1)\n", "    (else 0)))\n", "(def sum-to ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (ensures (>= result 0))\n", "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n", "(def wave1-demo ((p str) (a f64) (x f64-vec) (y f64-vec)) -> i64\n", "  (let* ((raw (mmap-file p))\n", "         (ax (f64-vec-axpy a x y))\n", "         (st (xa-jit-sandbox-stats))\n", "         (srv (unix-listen \"/tmp/s\"))\n", "         (cli (unix-connect \"/tmp/s\"))\n", "         (acc (unix-accept srv))\n", "         (ln (unix-read-line acc))\n", "         (wr (unix-write cli \"ok\")))\n", "    (unix-close acc)\n", "    (unix-close cli)\n", "    (unix-close srv)\n", "    (+ (len raw) (+ (f64-vec-len ax) (+ (len st) (+ (len ln) wr))))))\n")
	return xarWithParsed(
		"adt-and-decreases",
		forms,
		src,
		xarStMRender(
			forms,
			pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")),
			func() any {
				cmpOut := xarStMRcmpSrc(src, forms, map[any]any{})
				return xarWithPyJsCheck(
					td,
					"adt",
					pyOut,
					jsOut,
					pyOk,
					pyErr,
					jsOk,
					jsErr,
					func() any {
						pyChk := xarHasAll(
							pyOut,
							"@dataclass(frozen=True)",
							"class Lit:",
							"class Add:",
							"Expr = Lit | Add",
							"case _:",
							"case True:",
							"(1 if isinstance(",
							"# decreases: n",
							"assert (n >= 0), \"requires\"",
							"assert (result >= 0), \"ensures\"",
							"mmap_file(",
							"f64_vec_axpy(",
							"xa_jit_sandbox_stats(",
							"unix_listen(",
							"effects: xa-jit-call=1, io=9",
						)
						jsChk := xarHasAll(
							jsOut,
							"@typedef",
							"function Lit(n)",
							"function Add(a, b)",
							"} else {",
							"(__xar_m === true)",
							"// decreases: n",
							"mmapFile(",
							"f64VecAxpy(",
						)
						tsChk := xarHasAll(
							tsOut,
							"export type Expr = ",
							"export function Lit(",
							"export function Add(",
							"} else {",
							"(__xar_m === true)",
							"// decreases: n",
						)
						rsChk := xarHasAll(
							rsOut,
							"#[derive(Debug, Clone, PartialEq)]",
							"pub enum Expr",
							"Lit(i64),",
							"Add(Box<Expr>, Box<Expr>),",
							"Expr::Add(Box::new(Expr::Lit(2)), Box::new(Expr::Lit(3)))",
							"_ => {",
							"true => {",
							"// decreases: n",
						)
						cmpFast := xarParseLisp(cmpOut)
						cmpChk := alAnd(
							(!(alHead(cmpFast) == nil)),
							func() any {
								return xarHasAll(cmpOut, "(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))", "(decreases n)")
							},
						)
						ok := alAnd(
							pyOk,
							func() any {
								return alAnd(
									jsOk,
									func() any {
										return alAnd(
											pyChk,
											func() any {
												return alAnd(
													jsChk,
													func() any {
														return alAnd(tsChk, func() any { return alAnd(rsChk, func() any { return cmpChk }) })
													},
												)
											},
										)
									},
								)
							},
						)
						return xarStReport(
							"adt-and-decreases",
							ok,
							func() any {
								if alTruthy(ok) {
									return "py ast.parse=0, js node--check=0, ts/rust/compact data + decreases + wave1 ok"
								} else {
									return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags(
										"py_chk"(pyChk),
										"js_chk"(jsChk),
										"ts_chk"(tsChk),
										"rs_chk"(rsChk),
										"cmp_chk"(cmpChk),
									), " py_err=", pyErr, " js_err=", jsErr)
								}
							}(),
						)
					}(),
				)
			}(),
		),
	)
}

// Self-test checking 0-field ADT constructors, original-case PascalCase preservation, collision-free
// JS/TS `_tag`, comment `*/`/newline sanitization, and `_xa_m0` hygiene.
// !caps: (!io !fs !exec)
func xarStSecurityFixes(td any) any {
	src := alCat("(data Opt (None) (Some (val i64)))\n", "(data TagNode (Leaf (tag sym)) (EmptyVal))\n", "(def opt-or ((o Opt) (d i64)) -> i64\n", "  (match o (None d) ((Some v) v)))\n", "(def mk-none () -> Opt None)\n", "(def mk-empty-tag () -> TagNode EmptyVal)\n", "(def match-tag ((n TagNode)) -> sym\n", "  (match n (EmptyVal 'empty) ((Leaf v) v)))\n", "(def cmt-safe ((s str) (n i64)) -> i64\n", "  (requires (equal s \"*/ alert(1) /*\"))\n", "  (decreases \"a\\nb\")\n", "  n)\n", "(def py-sym-match ((_g0 i64) (x any)) -> i64\n", "  (match x ('ok _g0) (_ 0)))\n")
	return xarWithParsed(
		"security-fixes",
		forms,
		src,
		xarStMRenderSrc(
			src,
			forms,
			pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")),
			xarWithPyJsCheck(
				td,
				"sec",
				pyOut,
				jsOut,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					sanNl := alEqual(xarSanitizeComment("a\nb*/c", true), "a b* /c")
					pyChk := alAnd(
						sanNl,
						func() any {
							return xarHasAll(
								pyOut,
								"return None_()",
								"case None_():",
								"class EmptyVal:",
								"TagNode = Leaf | EmptyVal",
								"return EmptyVal()",
								"case EmptyVal():",
								"_xa_m0",
								"# decreases: \"a\\nb\"",
							)
						},
					)
					jsChk := xarStMChk(
						jsOut,
						_has(
							"return None();",
							"=== \"None\"",
							"_tag: \"Leaf\", tag",
							"return EmptyVal();",
							"_tag === \"EmptyVal\"",
							"// decreases: \"a\\nb\"",
							"* / alert(1)",
						),
						_no("*/ alert(1)"),
					)
					tsChk := xarStMChk(
						tsOut,
						_has(
							"return None();",
							"export type TagNode =",
							"return EmptyVal();",
							"{ _tag: \"Leaf\"; tag:",
							"_tag === \"EmptyVal\"",
							"// decreases: \"a\\nb\"",
							"* / alert(1)",
						),
						_no("*/ alert(1)"),
					)
					rsChk := xarHasAll(
						rsOut,
						"Opt::None",
						"pub enum TagNode",
						"TagNode::EmptyVal =>",
						"// decreases: \"a\\nb\"",
					)
					ok := alAnd(
						pyOk,
						func() any {
							return alAnd(
								jsOk,
								func() any {
									return alAnd(
										pyChk,
										func() any {
											return alAnd(jsChk, func() any { return alAnd(tsChk, func() any { return rsChk }) })
										},
									)
								},
							)
						},
					)
					return xarStReport(
						"security-fixes",
						ok,
						func() any { if alTruthy(ok) { return "0-field ADT, CamelCase TagNode/EmptyVal, JS/TS _tag, comment sanitize, py _xa_m0 ok" }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk)), " py_err=", pyErr, " js_err=", jsErr) }(),
					)
				}(),
			),
		),
	)
}

// Self-test covering generic ADTs/structs, parameter/return refinements, `:when` guards,
// `with-arena`, `par-let`, `recv-match`, typed arrays, and `(module ...)`.
// !caps: (!io !fs !exec)
func xarStSprint234(td any) any {
	src := alCat("(data (Option a) (None) (Some (val a)))\n", "(data (Result a e) (Ok (val a)) (Err (err e)))\n", "(struct (Box a) (val a))\n", "(data Msg (Ping (n i64)))\n", "(def mk-opt ((x i64 (> x 0))) -> (Option i64)\n", "  (Some x))\n", "(def unwrap-pos ((o (Option i64))) -> (i64 (>= result 0)) (!io !fs-ro)\n", "  (match o\n", "    ((Some v) :when (> v 0) v)\n", "    ((Some v) 0)\n", "    (None 0)))\n", "(def dyn-apply ((f (fn (i64) i64)) (x i64)) -> i64 !dyn\n", "  (funcall f x))\n", "(def vec-work ((a !f32-vec) (b i32-vec) (c u8-vec)) -> f64\n", "  (with-arena\n", "    (let (((tmp !f32-vec) (f32-vec-make 4 (f64 \"1.0\"))))\n", "      (let ((d (f32-vec-dot a tmp))\n", "            (s1 (i32-vec-sum b))\n", "            (idx (u8-vec-find c 65 0)))\n", "        (if (>= idx 0) (+ d (f64 s1)) d)))))\n", "(def check-res ((r (Result i64 str))) -> i64\n", "  (match r\n", "    ((Ok v) :when (> v 10) v)\n", "    ((Ok v) (unwrap-pos (Some v)))\n", "    ((Err _) -1)))\n", "(def guard-fall ((x i64)) -> i64\n", "  (match x\n", "    (n :when (> n 5) n)\n", "    (_ 0)))\n", "(def wait-msg () -> i64\n", "  (recv-match\n", "    ((Ping v) :when (> v 0) v)\n", "    ((:after 50) 0)))\n", "(def par-demo ((xs (list i64)) (f (fn (i64) i64))) -> i64\n", "  (par-let (((a i64) (force (future 10)))\n", "            (b (if (futurep (future 1)) 1 0)))\n", "    (let ((ys (pmap-vec f xs)))\n", "      (+ (+ a b) (pfold (lambda (x) x) (lambda (acc v) (+ acc v)) 0 ys)))))\n", "(module Geo\n", "  (export norm2)\n", "  (import Extra :only (helper) :as ex)\n", "  (def norm2 ((x i64)) -> i64\n", "    (+ (ex/helper x) 1)))\n")
	return xarWithParsed(
		"sprint234",
		forms,
		src,
		xarStMRenderSrc(
			src,
			forms,
			pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust"), cmpSrc(_cmpSrc, nil)),
			func() any {
				cmpAst := xarStMR(forms, "compact", nil)
				return xarWithPyJsCheck(
					td,
					"sp234",
					pyOut,
					jsOut,
					pyOk,
					pyErr,
					jsOk,
					jsErr,
					func() any {
						reSrc := xarParseLisp(cmpSrc)
						reAst := xarParseLisp(cmpAst)
						pyChk := xarStMChk(
							pyOut,
							_has(
								"Generic[A]",
								"Option[int]",
								"Result[int, str]",
								"f32_vec_dot",
								"if (v > 0):",
								"if (n > 5):",
								"# with-arena",
								"# par-let",
								"pmap_vec",
								"pfold",
								"futurep",
								"force(future(10))",
								"# recv-match",
								"pure view (python)",
								"2 effectful",
								"# !caps: (!io !fs-ro)",
								"# !caps: !dyn",
								"ex.helper",
								"!unique",
							),
							_no("!pure"),
						)
						jsChk := xarStMChk(
							jsOut,
							_has(
								"f32VecDot",
								"@caps (!io !fs-ro)",
								"@caps !dyn",
								"with-arena",
								"// par-let",
								"pmapVec",
								"pfold",
								"recv-match",
								"ex.helper",
								"&&",
							),
							_no("@pure"),
						)
						tsChk := xarHasAll(
							tsOut,
							"type Option<A> =",
							"type Result<A, E> =",
							"interface Box<A>",
							"Option<bigint>",
							"Result<bigint, string>",
							"@caps !dyn",
							"namespace geo",
							"ex.helper",
							"// par-let",
							"pmapVec",
							"Float32Array",
						)
						rsChk := xarHasAll(
							rsOut,
							"pub enum Option<A>",
							"pub struct Box<A>",
							"Option<i64>",
							"Result<i64, String>",
							"// !caps: !dyn",
							"if (v > 0) =>",
							"pub mod geo",
							"ex::helper",
							"// par-let",
							"pmap_vec",
							"Vec<f32>",
						)
						cmpChk := alAnd(
							(!(alHead(reSrc) == nil)),
							func() any {
								return alAnd(
									(!(alHead(reAst) == nil)),
									func() any {
										return alAnd(
											xarHasAll(
												cmpSrc,
												"(Option a)",
												"!f32-vec",
												"(!io !fs-ro)",
												"-> i64 !dyn",
												"(x i64 (> x 0))",
												"-> (i64 (>= result 0))",
												":when",
												"(with-arena",
												"(par-let",
												"(recv-match",
												"(module Geo",
											),
											func() any {
												return xarHasAll(
													cmpAst,
													"!f32-vec",
													"(!io !fs-ro)",
													"-> i64 !dyn",
													":when",
													"(with-arena",
													"(par-let",
													"(pmap-vec",
													"(pfold",
													"(recv-match",
													"(module geo",
												)
											},
										)
									},
								)
							},
						)
						ok := alAnd(
							pyOk,
							func() any {
								return alAnd(
									jsOk,
									func() any {
										return alAnd(
											pyChk,
											func() any {
												return alAnd(
													jsChk,
													func() any {
														return alAnd(tsChk, func() any { return alAnd(rsChk, func() any { return cmpChk }) })
													},
												)
											},
										)
									},
								)
							},
						)
						return xarStReport(
							"sprint234",
							ok,
							func() any {
								if alTruthy(ok) {
									return "py ast.parse=0, js node--check=0, generics/caps/refinements/vecs/when/arena/recv/module ok"
								} else {
									return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags(
										"py_chk"(pyChk),
										"js_chk"(jsChk),
										"ts_chk"(tsChk),
										"rs_chk"(rsChk),
										"cmp_chk"(cmpChk),
									), " py_err=", pyErr, " js_err=", jsErr)
								}
							}(),
						)
					}(),
				)
			}(),
		),
	)
}

// Alien fixture program exercising injective mangling, floored `/`/`mod`, parallel `let`, Alien
// truthiness, `eq`/`equal`, negative `at`, `fx` wrap, and BigInt literals.
func xarStFidSrc() any {
	return alCat("(def foo-bar (x) (+ x 1))\n", "(def foo_bar (x) (+ x 1000))\n", "(def a? (x) x)\n", "(def a-p (x) x)\n", "(def class (x) x)\n", "(def class_ (x) x)\n", "(def calls () (list (foo-bar 1) (foo_bar 1) (a? 1) (a-p 1) (class 1) (class_ 1)))\n", "(def divs (a b) (list (/ a b) (mod a b) (fx/ a b) (fxmod a b)))\n", "(def lets () (let ((x 1) (y 2)) (let ((x y) (y x)) (list x y))))\n", "(def lets2 () (let ((x 1)) (let* ((f (lambda () x)) (x 2)) (list (f) x))))\n", "(def truthy (x) (if x 'yes 'no))\n", "(def andor (a b) (list (and a b) (or a b) (not a) (or (f a) 0) (and (= a 1) 42) (if (and (< a 1) (g b)) 1 2)))\n", "(def idx (v) (list (at v -1) (at v 0) (vec-ref v -2) (vec-ref v 1)))\n", "(def fxs (a) (list (fx+ a 1) (fx* a a) (fxshl a 3) (fx- a)))\n", "(def eqs (a b) (list (equal a b) (eq a b) (= a b)))\n", "(def big () 100000000000000000000)\n")
}

// Self-test verifying semantics-preserving rendering of injective mangling, floored division/modulo,
// parallel `let`, truthiness, equality, indexing, 61-bit wrap, and BigInts.
// !caps: (!io !fs !exec)
func xarStFidelity(td any) any {
	return xarWithParsed(
		"render-fidelity",
		forms,
		xarStFidSrc(),
		xarStMRender(
			forms,
			py("py")(js("js"), ts("ts"), rs("rust")),
			xarWithPyJsCheck(
				td,
				"fid",
				py,
				js,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					mPy := xarHasAll(
						py,
						"def foo_bar(x)",
						"def foo_bar_2(x)",
						"foo_bar_2(1)",
						"def a_p_2(x)",
						"def class__2(x)",
					)
					mJs := xarHasAll(js, "function fooBar(x)", "function foo_bar(x)", "function aP(x)", "function aP_2(x)")
					mRs := xarHasAll(rs, "fn foo_bar(x", "fn foo_bar_2(x", "fn a_p_2(x")
					dPy := xarHasAll(py, "al_div(a, b)", "def al_div(a, b):", "(a % b)", "al_wrap((a // b))")
					dJs := xarStMChk(
						js,
						_has("al_div(a, b)", "al_mod(a, b)", "function al_div(a, b)", "function al_mod(a, b)"),
						_no("(a / b)", "(a % b)"),
					)
					dTs := xarHasAll(ts, "al_div(a, b)", "function al_mod(a: any, b: any)")
					dRs := xarStMChk(
						rs,
						_has(
							"al_div(a, b)",
							"al_mod(a, b)",
							"fn al_div(a: i64, b: i64)",
							"(if (a == 1) { 42 } else { None })",
						),
						_no("(a / b)"),
					)
					lRs := xarHasAll(rs, "let x_2 = y;", "let y_2 = x;")
					lPy := xarHasAll(py, "x_2 = y", "y_2 = x", "x_2 = 2")
					tPy := xarStMChk(
						py,
						_has(
							"if al_truthy(x):",
							"def al_truthy(x)",
							"al_truthy(a)",
							"al_or(",
							"((a < 1) and al_truthy(g(b)))",
						),
						_no("if x:"),
					)
					tJs := xarStMChk(js, _has("if (al_truthy(x))", "const al_truthy ="), _no("if (x)"))
					tTs := xarStrContainsP(ts, "al_truthy(x)")
					eJs := xarHasAll(js, "al_equal(a, b)", "al_eq(a, b)", "function al_equal(a, b)")
					ePy := xarHasAll(py, "al_eq(a, b)", "def al_eq(a, b)")
					iAll := alAnd(
						xarStrContainsP(py, "al_at(v, -1)"),
						func() any {
							return alAnd(
								xarStrContainsP(js, "al_at(v, -1n)"),
								func() any {
									return alAnd(
										xarStrContainsP(rs, "al_vec_ref(v, -2)"),
										func() any {
											return alAnd(
												xarStrContainsP(js, "al_vec_ref(v, 1n)"),
												func() any {
													return xarStrContainsP(py, "v[1]")
												},
											)
										},
									)
								},
							)
						},
					)
					wAll := alAnd(
						xarHasAll(py, "al_wrap((a + 1))", "def al_wrap(x)"),
						func() any {
							return alAnd(
								xarStrContainsP(js, "al_wrap((a * a))"),
								func() any {
									return alAnd(
										xarStrContainsP(rs, "al_wrap((a << 3))"),
										func() any {
											return xarStrContainsP(ts, "al_wrap((-a))")
										},
									)
								},
							)
						},
					)
					bAll := alAnd(
						xarStrContainsP(js, "100000000000000000000n"),
						func() any {
							return alAnd(
								xarStrContainsP(py, "return 100000000000000000000"),
								func() any {
									return xarStrContainsP(rs, "100000000000000000000i128")
								},
							)
						},
					)
					ok := alAnd(
						pyOk,
						func() any {
							return alAnd(
								jsOk,
								func() any {
									return alAnd(
										mPy,
										func() any {
											return alAnd(
												mJs,
												func() any {
													return alAnd(
														mRs,
														func() any {
															return alAnd(
																dPy,
																func() any {
																	return alAnd(
																		dJs,
																		func() any {
																			return alAnd(
																				dTs,
																				func() any {
																					return alAnd(
																						dRs,
																						func() any {
																							return alAnd(
																								lRs,
																								func() any {
																									return alAnd(
																										lPy,
																										func() any {
																											return alAnd(
																												tPy,
																												func() any {
																													return alAnd(
																														tJs,
																														func() any {
																															return alAnd(
																																tTs,
																																func() any {
																																	return alAnd(
																																		eJs,
																																		func() any {
																																			return alAnd(
																																				ePy,
																																				func() any {
																																					return alAnd(iAll, func() any { return alAnd(wAll, func() any { return bAll }) })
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
					return xarStReport(
						"render-fidelity",
						ok,
						func() any { if alTruthy(ok) { return "injective names, floored div/mod, parallel let, truthiness, equality, negative at, fx wrap, bigint ok" }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), " mangle=", xarStMTf(mPy), xarStMTf(mJs), xarStMTf(mRs), " div=", xarStMTf(dPy), xarStMTf(dJs), xarStMTf(dTs), xarStMTf(dRs), " let=", xarStMTf(lRs), xarStMTf(lPy), " truthy=", xarStMTf(tPy), xarStMTf(tJs), xarStMTf(tTs), " eq=", xarStMTf(eJs), xarStMTf(ePy), xarStMFlags("at"(iAll), "wrap"(wAll), "big"(bAll)), " py_err=", pyErr, " js_err=", jsErr) }(),
					)
				}(),
			),
		),
	)
}

// Assert that typed builtins (`string-length`, `vec-ref`, `number-to-string`, etc.) are never
// rewritten to non-equivalent polymorphic aliases.
func xarStCfKept(o any) any {
	return xarHasAll(
		o,
		"(number-to-string a)",
		"(symbol-to-string a)",
		"(string-length s)",
		"(vec-ref a 0)",
		"(char-code-at s 0)",
		"(map-put a b 1)",
		"(vec-set a 0 1)",
		"(string-to-number s)",
		"(f64->str a)",
		"(f64->int a)",
		"(string-to-symbol s)",
		"(map-len a)",
		"(vec-len a)",
	)
}

// Assert that provably identical aliases (`string-append`->`cat`, `substring`->`sub`,
// `map-get`/`has`/`del`) still canonicalize.
func xarStCfSafe(o any) any {
	return xarHasAll(o, "(cat s s)", "(sub s 0 1)", "(get a b)", "(has a b)", "(del a b)")
}

// Self-test confirming both source and AST compact rewriters preserve typed builtins, canonicalize
// exact aliases, and respect pattern-bound shadowing.
// !caps: !io
func xarStCompactFidelity() any {
	src := alCat("(def f (a b s)\n", "  (list (number-to-string a) (symbol-to-string a) (string-length s) (vec-ref a 0)\n", "        (char-code-at s 0) (map-put a b 1) (vec-set a 0 1) (string-to-number s)\n", "        (f64->str a) (f64->int a) (string-to-symbol s) (map-len a) (vec-len a)\n", "        (string-append s s) (substring s 0 1) (map-get a b) (map-has a b) (map-del a b)))\n", "(def g (e) (match e ((or (Some sub) (Other sub)) (substring \"ab\" 0 1))))\n")
	return xarWithParsed(
		"compact-fidelity",
		forms,
		src,
		xarStMRenderSrc(
			src,
			forms,
			out(_cmpSrc)(out2(_cmp)),
			func() any {
				ok := alAnd(
					xarStCfKept(out),
					func() any {
						return alAnd(
							xarStCfKept(out2),
							func() any {
								return alAnd(
									xarStCfSafe(out),
									func() any {
										return alAnd(
											xarStCfSafe(out2),
											func() any {
												return alAnd(
													xarStrContainsP(out, "(substring \"ab\" 0 1)"),
													func() any {
														return xarStrContainsP(out2, "(substring \"ab\" 0 1)")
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
				return xarStReport(
					"compact-fidelity",
					ok,
					func() any { if alTruthy(ok) { return "typed builtins are never rewritten to polymorphic ops; provably identical aliases still canonicalize" }; return alCat("src-rewriter=", out, " ast-rewriter=", out2) }(),
				)
			}(),
		),
	)
}

// Self-test verifying inline module flattening/scoping in Py/JS, TS namespaces, Rust `pub mod`, and
// generic-arity vs refinement return-type disambiguation.
// !caps: (!io !fs !exec)
func xarStModScopeAndRefinements(td any) any {
	src := alCat("(struct Point (x i64) (y i64))\n", "(struct (Box a) (val a))\n", "(data (Option a) (None) (Some (val a)))\n", "(def use-list-ref ((xs (list i64))) -> (list (not (null result))) xs)\n", "(def use-point-ref ((x i64)) -> (Point (> (point-x result) 0)) (make-point x 1))\n", "(def use-box-opt ((x i64)) -> (Box (Option i64)) (make-box (Some x)))\n", "(def use-box-ref ((x i64)) -> ((Box i64) (> (box-val result) 0)) (make-box x))\n", "(module Alpha\n", "  (export helper Tag MakeTag EmptyTag)\n", "  (struct Tag (v i64))\n", "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n", "  (def helper ((x i64)) -> i64 (+ x 1))\n", "  (def use-tag ((tv TagAdt)) -> (Tag (> (tag-v result) 0))\n", "    (match tv ((MakeTag n) (make-tag n)) (EmptyTag (make-tag 1)))))\n", "(module Beta\n", "  (export helper Tag MakeTag EmptyTag)\n", "  (struct Tag (v i64))\n", "  (data TagAdt (MakeTag (n i64)) (EmptyTag))\n", "  (def helper ((x i64)) -> i64 (+ x 10))\n", "  (def use-beta ((x i64)) -> i64 (helper x)))\n", "(module foo-bar (export k) (def k () -> i64 1))\n", "(module foo_bar (export k) (def k () -> i64 2))\n", "(import Alpha :as al)\n", "(import Beta :only (helper))\n", "(import ExtMod :only (extfn))\n", "(def test-mods () -> i64 (+ (+ (al/helper 5) (helper 5)) (extfn 1)))\n")
	return xarWithParsed(
		"mod-scope-and-refinements",
		forms,
		src,
		xarStMRenderSrc(
			src,
			forms,
			pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")),
			func() any {
				cmpAst := xarStMR(forms, "compact", nil)
				return xarWithPyJsCheck(
					td,
					"r3m2h1",
					pyOut,
					jsOut,
					pyOk,
					pyErr,
					jsOk,
					jsErr,
					func() any {
						pyChk := xarStMChk(
							pyOut,
							_has(
								"def use_box_opt(x: int) -> Box[Option[int]]:",
								"def use_box_ref(x: int) -> Box[int]:",
								"def use_point_ref(x: int) -> Point:",
								"assert (point_x(result) > 0), \"ensures\"",
								"assert (not (result is None)), \"ensures\"",
								"assert (box_val(result) > 0), \"ensures\"",
								"def alpha__helper(",
								"def beta__helper(",
								"class Alpha__Tag:",
								"class Beta__Tag:",
								"class Alpha__MakeTag:",
								"class Beta__MakeTag:",
								"alpha__helper(5)",
								"beta__helper(5)",
								"return beta__helper(x)",
								"from extmod import extfn",
							),
							_no("import alpha", "from beta import"),
						)
						jsChk := xarStMChk(
							jsOut,
							_has(
								"@returns {Box<Option<bigint>>}",
								"@ensures (pointX(result) > 0n)",
								"@ensures (!(result === null))",
								"function alpha__helper(",
								"function beta__helper(",
								"class Alpha__Tag",
								"class Beta__Tag",
								"alpha__helper(5n)",
								"beta__helper(5n)",
								"// import extmod (extfn)",
							),
							_no("// import alpha", "// import beta"),
						)
						tsRsCmpChk := alAnd(
							xarHasAll(tsOut, "Box<Option<bigint>>", "@ensures (pointX(result) > 0n)", "import al = alpha;"),
							func() any {
								return alAnd(
									xarHasAll(
										rsOut,
										"Box<Option<i64>>",
										"pub mod foo_bar",
										"pub mod foo_bar_2",
										"use crate::alpha as al;",
										"debug_assert!((point_x(result) > 0));",
									),
									func() any {
										return xarHasAll(
											cmpAst,
											"-> (box (option i64))",
											"-> (point (> (point-x result) 0))",
											"-> (list (not (null result)))",
										)
									},
								)
							},
						)
						ok := alAnd(
							pyOk,
							func() any {
								return alAnd(
									jsOk,
									func() any {
										return alAnd(pyChk, func() any { return alAnd(jsChk, func() any { return tsRsCmpChk }) })
									},
								)
							},
						)
						return xarStReport(
							"mod-scope-and-refinements",
							ok,
							func() any { if alTruthy(ok) { return "inline module scoping (py/js) & generic-arity refinements ok" }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "trc"(tsRsCmpChk)), " py_err=", pyErr, " js_err=", jsErr) }(),
						)
					}(),
				)
			}(),
		),
	)
}

// Review fix: byte-string semantics for len/at/byte/sub and `case` with a nil key.
// Alien fixture program exercising finite/subnormal/signed-zero f64 literals, quoted floats, float
// match patterns, and non-literal symbol tokens.
func xarStFloatSrc() any {
	return alCat("(def area ((r f64)) -> f64 (f64* 3.14159 (f64* r r)))\n", "(def lits () (list 1.5 -0.0 1e22 5e-324 0.1 100000.0 '(2.5 a) #(1.5 2)))\n", "(def odd () (list 'a.b '1e 'e5 '1. '.5 '1.2.3 '1/2 '0x1f))\n", "(def pick ((x f64)) (match x (1.5 'half) (_ 'other)))\n", "(def plain () (list 1.5 1e22 5e-324 0.1 100000.0 0.25))\n")
}

// f64 literals render as host float literals in every language, quoted floats stay floats, tokens that are not
// literals (a.b 1e e5 1. .5 1.2.3 1/2 0x1f) stay symbols; python3 / node execution checks SKIP when the tool is missing.
// !caps: (!io !fs !exec)
func xarStFloatLiterals(td any) any {
	return xarWithParsed(
		"float-literals",
		forms,
		xarStFloatSrc(),
		xarStMRender(
			forms,
			py("py")(js("js"), ts("ts"), rs("rust")),
			func() any {
				litsOk := xarStFloatCheck(td, py, js, ts, rs)
				builtinsOk := xarStFpxCheck(td)
				return alAnd(litsOk, func() any { return builtinsOk })
			}(),
		),
	)
}

// Syntax-check and optionally execute rendered Python and JS float-literal output, asserting exact
// literal rendering and non-literal symbol preservation.
// !caps: (!io !fs !exec)
func xarStFloatCheck(td any, py any, js any, ts any, rs any) any {
	pyp := xarPathJoin(td, "fl.py")
	jsp := xarPathJoin(td, "fl.js")
	writeFile(pyp, py)
	writeFile(jsp, js)
	pyOk, pyErr := xarValidatePy(pyp)
	jsOk, jsErr := xarValidateJs(jsp)
	pyb := xarWhichCached("python3", td)
	nodeb := xarWhichCached("node", td)
	pyRun, pyDet := xarExecExpect(
	"python3",
	pyb,
	[]any{pyb, "-"},
	alCat(py, "\nprint(plain())\n"),
	"[1.5, 1e+22, 5e-324, 0.1, 100000.0, 0.25]",
	"float-literals python execution",
	pyp,
)
	jsRun, jsDet := xarExecExpect(
	"node",
	nodeb,
	[]any{nodeb, "-"},
	alCat(js, "\nconsole.log(plain().join(\",\"));\n"),
	"1.5,1e+22,5e-324,0.1,100000,0.25",
	"float-literals node execution",
	jsp,
)
	txtOk := alAnd(
		xarHasAll(
			py,
			"(3.14159 * (r * r))",
			"[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0, [2.5, sym(\"a\")], [1.5, 2]]",
			"al_equal(__xar_m, 1.5)",
			"sym(\"a.b\"), sym(\"1e\"), sym(\"e5\"), sym(\"1.\"), sym(\".5\"), sym(\"1.2.3\"), sym(\"1/2\"), sym(\"0x1f\")",
		),
		func() any {
			return alAnd(
				xarHasAll(
					js,
					"(3.14159 * (r * r))",
					"[1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
					"(__xar_m === 1.5)",
				),
				func() any {
					return alAnd(
						xarHasAll(ts, "(3.14159 * (r * r))", "-0.0"),
						func() any {
							return xarHasAll(
								rs,
								"(3.14159 * (r * r))",
								"vec![1.5, -0.0, 1.0e+22, 5.0e-324, 0.1, 100000.0,",
								"1.5 =>",
							)
						},
					)
				},
			)
		},
	)
	runOk := alAnd(pyRun, func() any { return jsRun })
	ok := alAnd(
		pyOk,
		func() any {
			return alAnd(jsOk, func() any { return alAnd(txtOk, func() any { return runOk }) })
		},
	)
	xarSafeUnlink(pyp)
	xarSafeUnlink(jsp)
	return xarStReport(
		"float-literals",
		ok,
		func() any { if alTruthy(ok) { return alCat("f64 literals render as py/js/ts/rust float literals (quoted + match patterns too); non-literal tokens stay symbols", xarLiveSkipNote(pyDet, jsDet)) }; return alCat("txt=", xarStMTf(txtOk), " run=", xarStMTf(runOk), " py_err=", pyErr, " js_err=", jsErr, " py=", pyDet, " js=", jsDet, "\n", py) }(),
	)
}

// Exercise each float builtin in every supported renderer, and run the double-rounding traps on Node and Python.
// local
// !caps: (!io !fs !exec)
func xarStFpxCheck(td any) any {
	return xarWithParsed(
		"float-builtins",
		forms,
		alCat("(def dfma ((a f64) (b f64) (c f64)) -> f64 (f64-fma a b c))\n", "(def sfma ((a f64) (b f64) (c f64)) -> f64 (f32-fma a b c))\n", "(def rfl ((x f64)) -> f64 (f64-floor x))\n", "(def rcl ((x f64)) -> f64 (f64-ceil x))\n", "(def rtr ((x f64)) -> f64 (f64-trunc x))\n", "(def widen-half ((h i64)) -> f64 (f16-bits->f32 h))\n", "(def narrow-half ((x f64)) -> i64 (f32->f16-bits x))\n", "(def negative-zero-bits () -> i64 (f32->f16-bits -0.0))\n"),
		xarStMRender(
			forms,
			py("py")(
				ts("ts"),
				js("js"),
				rs("rust"),
				cpp("cpp"),
				go_("go"),
				sw("swift"),
				kt("kotlin"),
				erl("erl"),
			),
			func() any {
				txtOk := alAnd(
					xarHasAll(
						py,
						"from math import fma",
						"return al_round_f32(s)",
						"struct.pack('>e', x)",
						"def al_f64_floor(x):",
						"def al_f64_ceil(x):",
						"def al_f64_trunc(x):",
					),
					func() any {
						return alAnd(
							xarHasAll(
								ts,
								"function al_soft_fma(a: number",
								"Math.fround",
								"h: bigint",
								"return 0x7e00n",
								"Math.floor(x)",
								"Math.ceil(x)",
								"Math.trunc(x)",
							),
							func() any {
								return alAnd(
									xarHasAll(
										rs,
										"f64::mul_add",
										"f32::mul_add",
										"f64::from_bits",
										"(x as f32).to_bits()",
										"f64::floor(x)",
										"f64::ceil(x)",
										"f64::trunc(x)",
									),
									func() any {
										return alAnd(
											xarHasAll(
												cpp,
												"#include <bit>",
												"#include <cmath>",
												"std::fma(static_cast<float>(a)",
												"std::floor(x)",
												"std::ceil(x)",
												"std::trunc(x)",
											),
											func() any {
												return alAnd(
													xarHasAll(
														go_,
														"import alMath \"math\"",
														"alMath.FMA",
														"alMath.Nextafter",
														"alMath.Float32bits",
														"alF16Narrow(alNegZero())",
														"alMath.Floor(x)",
														"alMath.Ceil(x)",
														"alMath.Trunc(x)",
													),
													func() any {
														return alAnd(
															xarHasAll(sw, "x.rounded(.down)", "x.rounded(.up)", "x.rounded(.towardZero)"),
															func() any {
																return alAnd(
																	xarHasAll(kt, "kotlin.math.floor(x)", "kotlin.math.ceil(x)", "kotlin.math.truncate(x)"),
																	func() any {
																		return xarHasAll(erl, "math:floor(X)", "math:ceil(X)", "al_f64_trunc(X)")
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
				nodeb := xarWhichCached("node", td)
				pyb := xarWhichCached("python3", td)
				jsOk, jsDet := xarExecExpect(
				"node",
				nodeb,
				[]any{nodeb, "-"},
				alCat(js, "\nconsole.log(dfma(1 + 2**-27, 1 - 2**-27, -1) === -(2**-54)\n", "  && sfma(1 + 2**-12, 1 + 2**-12, 2**-80) === 1 + 2**-11 + 2**-23\n", "  && Object.is(widenHalf(0x18000n), -0) && narrowHalf(NaN) === 0x7e00n\n", "  && narrowHalf(1 + 2**-11 + 2**-30) === 0x3c00n);\n"),
				"true",
				"float-builtins node execution",
				xarPathJoin(td, "fpx.js"),
			)
				pyOk, pyDet := xarExecExpect(
				"python3",
				pyb,
				[]any{pyb, "-"},
				alCat(py, "\nimport math\nassert sfma(1 + 2**-12, 1 + 2**-12, 2**-80) == 1 + 2**-11 + 2**-23\n", "assert math.copysign(1, widen_half(0x18000)) == -1\n", "assert narrow_half(math.nan) == 0x7e00 and narrow_half(1 + 2**-11 + 2**-30) == 0x3c00\n", "print('ok')\n"),
				"ok",
				"float-builtins python execution",
				xarPathJoin(td, "fpx.py"),
			)
				pyFma := func() any {
					if alEqual(pyb, "") {
						return ""
					} else {
						probe := sysExec([]any{pyb, "-c", "from math import fma"}, "")
						if (alHead(probe) == 0) {
							return pyb
						} else {
							return ""
						}
					}
				}()
				dfmaOk := xarExecExpectOk(
					"Python 3.13+ with math.fma",
					pyFma,
					[]any{pyFma, "-"},
					alCat(py, "\nassert dfma(1 + 2**-27, 1 - 2**-27, -1) == -2**-54\nprint('ok')\n"),
					"ok",
					"float-builtins Python f64-fma execution",
					xarPathJoin(td, "fpx-f64.py"),
				)
				return xarStReport(
					"float-builtins",
					alAnd(
						txtOk,
						func() any {
							return alAnd(jsOk, func() any { return alAnd(pyOk, func() any { return dfmaOk }) })
						},
					),
					alCat("mappings=", xarStMTf(txtOk), "; Python=", pyDet, "; Node=", jsDet),
				)
			}(),
		),
	)
}

// JS/TS integers are BigInt: exact beyond 2^53, floored `/` and `mod` on negatives, 61-bit fx wrap,
// and mixing an integer with an f64 is an error as in Alien.  Executes the rendered JS with node (SKIP when absent).
// !caps: (!io !fs !exec)
func xarStJsInts(td any) any {
	src := alCat("(def fact (n) (if (<= n 1) 1 (* n (fact (- n 1)))))\n", "(def main () (list (fact 25) (+ 9007199254740993 1) (/ -7 2) (mod -7 2) (/ 7 -2) (mod 7 -2)", " (vec-ref #(10 20 30) (- 3 2)) (at \"abc\" (+ 1 0)) (len \"héllo\") (+ 9007199254740993 1 -5)", " (int \"12abc\") (int 3.7) (fx+ 1152921504606846975 1) (fxshl 1 62)", " (if (= 9007199254740993 (+ 9007199254740992 1)) 1 0) (str (* 99999999999 99999999999))", " (int \" 5\") (int \"\\t5\") (int \"\\n5\") (int \" +5x\") (int \"- 5\") (int \"1e3\")", " (case 7 (1 \"one\") (2 \"two\") (t \"other\")) (case 2 (1 \"one\") (2 \"two\") (t \"other\"))))\n", "(def bad () (+ 1 1.5))\n", "(def idx ((i i64)) (vec-ref #(10 20 30) i))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("js-integers", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRender(
			forms,
			js("js")(ts("ts")),
			func() any {
				nodeb := xarWhichCached("node", td)
				want := "15511210043330985984000000,9007199254740994,-4,1,-4,-1,20,98,6,9007199254740989,12,3,-1152921504606846976,0,1,9999999999800000000001,5,5,5,5,0,1,other,two TypeError 30"
				jsRun, jsDet := xarExecExpect(
				"node",
				nodeb,
				[]any{nodeb, "-"},
				alCat(js, "\nlet e = \"none\"; try { bad(); } catch (x) { e = x.constructor.name; }\n", "console.log(main().map(String).join(\",\"), e, String(idx(2n)));\n"),
				want,
				"js-integers execution",
				alCat(td, "/x"),
			)
				ok := alAnd(
					jsRun,
					func() any {
						return alAnd(
							xarHasAll(js, "9007199254740993n", "integer model: every Alien integer is a BigInt"),
							func() any {
								return xarStrContainsP(ts, "bigint")
							},
						)
					},
				)
				return xarStReport(
					"js-integers",
					ok,
					func() any { if alTruthy(ok) { return alCat("js/ts integers are exact BigInt (fact 25, 2^53+1, floored negative div/mod, index use, fx wrap); int+f64 throws", xarLiveSkipNote(jsDet, "")) }; return alCat("js=", jsDet) }(),
				)
			}(),
		)
	}
}

// Self-test verifying UTF-8 byte-string semantics for `len`/`at`/`byte`/`sub` under Python/Node and
// confirming a `nil` `case` key never matches.
// !caps: (!io !fs !exec)
func xarStBytesCase(td any) any {
	src := alCat("(def main () (let ((s \"héllo\")) (list (len s) (at s 1) (byte s 1) (len (sub s 0 3)))))\n", "(def cs (x) (case x ((1 2) 1) (nil 0) (else 9)))\n", "(def cm (x) (case x (nil 0) (else 3)))\n")
	return xarWithParsed(
		"bytes-and-nil-case",
		forms,
		src,
		xarStMRender(
			forms,
			py("py")(js("js"), rs("rust")),
			func() any {
				pyb := xarWhichCached("python3", td)
				nodeb := xarWhichCached("node", td)
				pyRun, pyDet := xarExecExpect(
				"python3",
				pyb,
				[]any{pyb, "-"},
				alCat(py, "\nprint(main(), cs(None), cm(None), cs(1), cs(2), cs(5))\n"),
				"[6, 195, 195, 3] 9 3 1 1 9",
				"bytes-and-nil-case python execution",
				alCat(td, "/x"),
			)
				jsRun, jsDet := xarExecExpect(
				"node",
				nodeb,
				[]any{nodeb, "-"},
				alCat(js, "\nconsole.log(main().join(\",\"), String(cs(null)), String(cm(null)), String(cs(1n)), String(cs(2n)), String(cs(5n)));\n"),
				"6,195,195,3 9 3 1 1 9",
				"bytes-and-nil-case javascript execution",
				alCat(td, "/x"),
			)
				ok := alAnd(
					pyRun,
					func() any {
						return alAnd(
							jsRun,
							func() any {
								return alAnd(
									(!(alTruthy(xarStrContainsP(py, "case None")))),
									func() any {
										return alAnd(
											(!(alTruthy(xarStrContainsP(js, "case null")))),
											func() any {
												return xarStMChk(rs, _has("approximate: byte-string sub"), _no("None =>"))
											},
										)
									},
								)
							},
						)
					},
				)
				return xarStReport(
					"bytes-and-nil-case",
					ok,
					func() any { if alTruthy(ok) { return alCat("py/js len/at/byte/sub use UTF-8 byte semantics; rust marks sub approximate; nil case key never matches", xarLiveSkipNote(pyDet, jsDet)) }; return alCat("py=", pyDet, " js=", jsDet) }(),
				)
			}(),
		),
	)
}

// Self-test verifying that `let`/`par-let` bindings never capture outer top-level or imported module
// defs and deduplicate across all 4 targets.
// !caps: (!io !fs !exec)
func xarStShadowing(td any) any {
	src := alCat("(def g () 10)\n", "(def- h () 5)\n", "(def f () (par-let ((g 20) (y (+ (g) 1))) (+ g y)))\n", "(def f1 () (let ((x (h))) (let ((h 20)) (+ x h))))\n", "(def f2 (x) (let ((x 20) (y (+ x 1))) y))\n", "(def f3 (g) (+ g 1))\n", "(def f4 (par-let) (+ 1 (par-let ((x 2)) x)))\n", "(module ShMod\n", "  (export mg mf)\n", "  (def mg () 10)\n", "  (def mf () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y))))\n", "(import ShMod)\n", "(def mf-imp () (par-let ((mg 20) (y (+ (mg) 1))) (+ mg y)))\n")
	return xarWithParsed(
		"shadowing-dedup",
		forms,
		src,
		xarStMRenderSrc(
			src,
			forms,
			pyOut("py")(jsOut("js"), tsOut("ts"), rsOut("rust")),
			xarWithPyJsCheck(
				td,
				"shad",
				pyOut,
				jsOut,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					pyChk := xarStMChk(
						pyOut,
						_has(
							"g_2 = 20",
							"y = (g() + 1)",
							"return (g_2 + y)",
							"h_2 = 20",
							"x_2 = 20",
							"def f3(g):",
							"def mf_imp():",
							"mg_2 = 20",
						),
						_no("par_let(x("),
					)
					jsChk := xarStMChk(
						jsOut,
						_has(
							"const g_2 = 20n;",
							"const y = (g() + 1n);",
							"return (g_2 + y);",
							"const h_2 = 20n;",
							"const x_2 = 20n;",
							"function f3(g)",
							"const mg_2 = 20n;",
						),
						_no("parLet(x("),
					)
					tsChk := xarStMChk(
						tsOut,
						_has(
							"const g_2 = 20n;",
							"const y = (g() + 1n);",
							"const h_2 = 20n;",
							"const x_2 = 20n;",
							"function f3(g: unknown)",
							"const mg_2 = 20n;",
						),
						_no("parLet(x(", "const mg = 20n;"),
					)
					rsChk := xarStMChk(
						rsOut,
						_has(
							"let g_2 = 20;",
							"let y = (g() + 1);",
							"(g_2 + y)",
							"let h_2 = 20;",
							"let x_2 = 20;",
							"let y = (x + 1);",
							"pub fn f3(g: Val)",
							"let mg_2 = 20;",
						),
						_no("par_let(x(", "let mg = 20;"),
					)
					ok := alAnd(
						pyOk,
						func() any {
							return alAnd(
								jsOk,
								func() any {
									return alAnd(
										pyChk,
										func() any {
											return alAnd(jsChk, func() any { return alAnd(tsChk, func() any { return rsChk }) })
										},
									)
								},
							)
						},
					)
					return xarStReport(
						"shadowing-dedup",
						ok,
						func() any { if alTruthy(ok) { return "top-level/module def shadowing & Rust let dedup ok" }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), xarStMFlags("py_chk"(pyChk), "js_chk"(jsChk), "ts_chk"(tsChk), "rs_chk"(rsChk)), " py_err=", pyErr, " js_err=", jsErr) }(),
					)
				}(),
			),
		),
	)
}

// Self-test checking `->>` thread-last desugaring order in Python execution, hygienic `__th_1` temps
// in JS/Rust, compact preservation, and bad-step rejection.
// !caps: (!io !fs !exec)
func xarStThreadLast(td any) any {
	src := alCat("(def inc (x) (+ x 1))\n", "(def g (a b) (+ a b))\n", "(def h (a b) (- a b))\n", "(def demo () (->> 5 inc (- 20) inc))\n", "(def ord () !io (->> (progn (print 1) 10) (g (progn (print 2) 5)) (h (progn (print 3) 100))))\n", "(print (demo))\n", "(print (ord))\n")
	return xarWithParsed(
		"thread-last-render",
		forms,
		src,
		xarStMRenderSrc(
			src,
			forms,
			pyOut("py")(jsOut("js"), rsOut("rust")),
			func() any {
				cmpOut := xarCompactSrcRewrite(src, forms)
				pyP := xarPathJoin(td, "th.py")
				_w := writeFile(pyP, pyOut)
				pyb := xarWhichCached("python3", td)
				pyOk, pyDet := xarExecExpect(
				"python3",
				pyb,
				[]any{pyb, pyP},
				"",
				"15\n1\n2\n3\n85",
				"thread-last-render python execution",
				alCat(td, "/x"),
			)
				_u := xarSafeUnlink(pyP)
				jsChk := xarHasAll(jsOut, "__th_1", "inc(")
				rsChk := xarHasAll(rsOut, "__th_1", "inc(")
				cmpChk := xarStrContainsP(cmpOut, "(->> 5 inc (- 20) inc)")
				badChk := ((!alTruthy(xarThreadStepOkP(42))) &&
					(!alTruthy(xarThreadStepOkP(true))) &&
					(!(alTruthy(xarThreadStepOkP([]any{true, 1})))) &&
					(!(alTruthy(xarThreadStepOkP([]any{nil, 2})))) &&
					(!(alTruthy(xarThreadStepOkP([]any{42, 2})))) &&
					(!(alTruthy(xarThreadStepOkP([]any{alSym("let"), []any{[]any{alSym("x"), 1}}, alSym("x")})))))
				ok := alAnd(
					pyOk,
					func() any {
						return alAnd(
							jsChk,
							func() any {
								return alAnd(rsChk, func() any { return alAnd(cmpChk, func() any { return badChk }) })
							},
						)
					},
				)
				return xarStReport(
					"thread-last-render",
					ok,
					func() any { if alTruthy(ok) { return alCat("py=15,1,2,3,85 js/rs/compact/bad-step ok", xarLiveSkipNote(pyDet, "")) }; return alCat("py=", pyDet, xarStMFlags("js"(jsChk), "rs"(rsChk), "cmp"(cmpChk), "bad"(badChk))) }(),
				)
			}(),
		),
	)
}

// ---- Reader parity: the renderer reads source with the compiler's own reader (vector literals only re-shaped to the
// renderer's (__xa_vec_lit ...) convention) and keeps its raw-text scanners (decl-case scan, compact rewrite) in step
// with |...| tokens. tests/reader_corpus.aln is rendered to every target and syntax-checked where python3/node exist.
// Corpus of tricky reader edge cases (`|...|` escaped symbols, dotted pairs, floats, strings,
// comments, and malformed inputs) for reader-parity testing.
func xarRcSnippets() any {
	return []any{
		"(def f (x) (+ x 1) '|;| (+ x 1000))",
		"(def zz () '|nil)|) (def y () 1)",
		"(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
		"(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
		"\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
		"(a",
		"\"abc",
		"(a |b)",
		")",
		"#(a . b)",
		"'",
		"(a '(",
		"|",
	}
}

// Check that two parsed ASTs are structurally equal and format identically via `format-program`.
func xarRcSame(a any, b any) any {
	return (alEqual(a, b) && alEqual(formatProgram(a), formatProgram(b)))
}

// Verify that `xar-parse-lisp` accepts/rejects an input identically to builtin `parse-lisp` and
// yields the exact adapted AST.
// !caps: !try
func xarRcCheck(txt any) any {
	b := xaTry(
		func() any {
			return parseLisp(txt)
		},
	)
	m := xarParseLisp(txt)
	if alEq(alAt(b, 0), alSym("ok")) {
		if (alHead(m) == nil) {
			return "tool rejects input the compiler accepts"
		} else if alTruthy(xarRcSame(xarVl(alAt(b, 1)), alTail(m))) {
			return nil
		} else {
			return "AST differs from the compiler's reader"
		}
	} else if alTruthy(alHead(m)) {
		return "tool accepts input the compiler rejects"
	} else {
		return nil
	}
}

// Run `xar-rc-check` across every snippet in the reader-parity test list, returning the first
// mismatch or nil.
// !caps: !try
func xarRcCheckAll(items any, i any) any {
	if (items == nil) {
		return nil
	} else {
		e := xarRcCheck(alHead(items))
		if (e == nil) {
			return xarRcCheckAll(alTail(items), alWrap((i + 1)))
		} else {
			return alCat("snippet ", alStr(i), ": ", e)
		}
	}
}

// Locate `tests/reader_corpus.aln` relative to either the repo root or a subdirectory.
// !caps: !fs-ro
func xarRcCorpusPath() any {
	if (!(sysStat("tests/reader_corpus.aln") == nil)) {
		return "tests/reader_corpus.aln"
	} else if (!(sysStat("../tests/reader_corpus.aln") == nil)) {
		return "../tests/reader_corpus.aln"
	} else {
		return nil
	}
}

// names defined by "def NAME(" lines of a python rendering
func xarRcPyDefNames(py string, i int64, n int64, acc XarStrlist) XarStrlist {
	p := stringFind(py, "\ndef ", i)
	if (p < 0) {
		return reverse(acc)
	} else {
		q := stringFind(py, "(", alWrap((p + 5)))
		if (q < 0) {
			return reverse(acc)
		} else {
			return xarRcPyDefNames(py, q, n, alCons(alSub(py, alWrap((p + 5)), q), acc))
		}
	}
}

// Return true when all rendered Python `def` names in a list are pairwise distinct.
func xarRcDistinctP(names XarStrlist, seen XarStrset) bool {
	if (names == nil) {
		return true
	} else if alHas(seen, alHead(names)) {
		return nil
	} else {
		return xarRcDistinctP(alTail(names), alPut(seen, alHead(names), true))
	}
}

// Self-test checking reader parity on snippets and `tests/reader_corpus.aln`, distinct mangling of
// `|a b|`/`a_b`/`|a-b|`/`|a;b|`, and compact AST roundtrip.
// !caps: (!io !fs !exec !try)
func xarStReaderParity(td any) any {
	e1 := xarRcCheckAll(xarRcSnippets(), 0)
	cp := xarRcCorpusPath()
	src := func() any { if (cp == nil) { return nil }; return readFile(cp) }()
	e2 := func() any { if (src == nil) { return nil }; return xarRcCheck(src) }()
	pres := func() any { if (src == nil) { return alCons(true, nil) }; return xarParseLisp(src) }()
	forms := alTail(pres)
	clashSrc := "(def |a b| (x) x)\n(def a_b (x) (|a b| x))\n(def |a-b| (x) (a_b x))\n(def |a;b| (x) x)\n(def main () (list (|a b| 1) (a_b 2) (|a-b| 3) (|a;b| 4)))\n"
	cres := xarParseLisp(clashSrc)
	if (cp == nil) {
		xarSkip("tests/reader_corpus.aln", "reader-corpus", alCat(td, "/x"))
	} else {
		print(alCat(func() any { if (e2 == nil) { return "[PASS] " }; return "[FAIL] " }(), "reader-corpus ", cp, func() any { if (e2 == nil) { return "" }; return alCat(": ", e2) }()))
	}
	ok1 := (e1 == nil)
	ok2 := (e2 == nil)
	print(alCat(func() any { if alTruthy(ok1) { return "[PASS] " }; return "[FAIL] " }(), "reader-snippets", func() any { if alTruthy(ok1) { return "" }; return alCat(": ", e1) }()))
	cpy := xarStMR(alTail(cres), "py", nil)
	names := xarRcPyDefNames(alCat("\n", cpy), 0, alLen(cpy), nil)
	ok3 := alAnd((alLen(names) == 5), func() any { return xarRcDistinctP(names, map[any]any{}) })
	print(alCat(func() any { if alTruthy(ok3) { return "[PASS] " }; return "[FAIL] " }(), "mangled-names-distinct (|a b| a_b |a-b| |a;b|): ", formatSexp(names)))
	if (src == nil) {
		return alAnd(ok1, func() any { return ok3 })
	} else {
		return xarStMRender(
			forms,
			py("py")(js("js"), ts("ts"), rs("rust")),
			func() any {
				cmp := xarCompactSrcRewrite(src, forms)
				cmpAst := xarParseLisp(cmp)
				ok4 := alAnd(alHead(cmpAst), func() any { return xarRcSame(alTail(cmpAst), forms) })
				pyp := xarPathJoin(td, "rc.py")
				jsp := xarPathJoin(td, "rc.js")
				writeFile(pyp, py)
				writeFile(jsp, js)
				pyOk, pyErr := xarValidatePy(pyp)
				jsOk, jsErr := xarValidateJs(jsp)
				all := alAnd(
					ok1,
					func() any {
						return alAnd(
							ok2,
							func() any {
								return alAnd(
									ok3,
									func() any {
										return alAnd(
											ok4,
											func() any {
												return alAnd(
													pyOk,
													func() any {
														return alAnd(
															jsOk,
															func() any {
																return alAnd(
																	xarHasAll(py, "sym(\";\")", "sym(\"a b\")", "(x + 1000)"),
																	func() any {
																		return alAnd(
																			xarStrContainsP(js, "(x + 1000n)"),
																			func() any {
																				return alAnd(
																					xarStrContainsP(rs, "(x + 1000)"),
																					func() any {
																						return xarStrContainsP(ts, "(x + 1000n)")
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
				xarSafeUnlink(pyp)
				xarSafeUnlink(jsp)
				return xarStReport(
					"reader-render-corpus",
					all,
					func() any { if alTruthy(all) { return "corpus rendered to py/js/ts/rust, compact rewrite re-reads to the same AST, code after |;| |\"| kept" }; return alCat("compact=", xarStMTf(ok4), " py_err=", pyErr, " js_err=", jsErr, "\n", py) }(),
				)
			}(),
		)
	}
}

// Fix round 3: `/` in binder names, user defs shadowing builtins/helpers, +-inf literals, non-UTF-8 string bytes.
// Helper rendering an Alien snippet to Python, JS, and Rust for the round-3 regression checks.
// !caps: !io
func xarStRenderPy(src string) any {
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return alCons(nil, alTail(pres))
	} else {
		return xarStMRender(alTail(pres), py("py")(js("js"), rs("rust")), alCons(true, []any{py, js, rs}))
	}
}

// Execute rendered Python code plus a driver tail under `python3` (skipping cleanly when absent) and
// compare stdout against expected output.
// !caps: (!io !fs !exec)
func xarStRunPy(td any, label any, py any, tail any, want any) any {
	pyb := xarWhichCached("python3", td)
	if alEqual(pyb, "") {
		xarSkip("python3", label, alCat(td, "/x"))
		return true
	} else {
		r := sysExec([]any{pyb, "-"}, alCat(py, "\n", tail, "\n"))
		return ((alHead(r) == 0) && alEqual(xarTrim(alHead(alTail(r))), want))
	}
}

// Self-test verifying `/` inside binder names, user defs shadowing builtins/helpers, `+-inf`
// literals, and non-UTF-8 byte escaping across Py/JS/Rust.
// !caps: (!io !fs !exec)
func xarStFix3(td any) any {
	r1 := xarStRenderPy(alCat("(def a/b (x) (+ x 1))\n(def a_div_b (x) 100)\n", "(def main () (let ((c/d 5)) (list (a/b c/d) ((lambda (e/f) (+ e/f 1)) 2) (a_div_b 3))))\n"))
	r2 := xarStRenderPy(alCat("(def sym (x) 42)\n(def len (x) 7)\n(def list (x) 8)\n(def max (a b) 9)\n(def cons (a b) 10)\n", "(def q () 'a)\n", "(def main () (+ (sym 1) (+ (len 2) (+ (max 1 2) (+ (list 3) (let ((head 3) (tail 4)) (+ head tail)))))))\n"))
	r3 := xarStRenderPy("(def main () (+ 1e999 (+ -1e999 '(1e999)))) (def two () (list 1e999 -1e999 '(1e999 2.5))) (def minf (x) (match x (1e999 1) (-1e999 -1) (_ 0)))\n")
	r4 := xarStRenderPy(alCat("(def main () (len \"a", bytesByte(255), "b", bytesByte(128), "\"))\n(def u () \"caf", bytesByte(195), bytesByte(169), "\")\n"))
	ok1 := alAnd(
		alHead(r1),
		func() any {
			return alAnd(
				(!(alTruthy(xarStrContainsP(alHead(alTail(r1)), "a.b")))),
				func() any {
					return alAnd(
						(!(alTruthy(xarStrContainsP(alHead(alTail(r1)), "c.d")))),
						func() any {
							return alAnd(
								(!(alTruthy(xarStrContainsP(nth(2, r1), "a.b")))),
								func() any {
									return alAnd(
										(!(alTruthy(xarStrContainsP(nth(3, r1), "a::b")))),
										func() any {
											return xarStRunPy(
												td,
												"slash-binders python execution",
												alHead(alTail(r1)),
												"print(main())",
												"[6, 3, 100]",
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
	ok2 := alAnd(
		alHead(r2),
		func() any {
			return alAnd(
				xarStrContainsP(alHead(alTail(r2)), "sym_2(1)"),
				func() any {
					return alAnd(
						(!(alTruthy(xarStrContainsP(alHead(alTail(r2)), "string_to_symbol")))),
						func() any {
							return alAnd(
								xarStrContainsP(alHead(alTail(r2)), "return sym(\"a\")"),
								func() any {
									return alAnd(
										xarStrContainsP(nth(2, r2), "len_2(2n)"),
										func() any {
											return alAnd(
												xarStrContainsP(nth(3, r2), "len_2(2)"),
												func() any {
													return alAnd(
														(!(alTruthy(xarStrContainsP(alHead(alTail(r2)), "al_len")))),
														func() any {
															return xarStRunPy(
																td,
																"shadowed-builtins python execution",
																alHead(alTail(r2)),
																"sym = lambda s: s\nprint(main())",
																"73",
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
	ok3 := alAnd(
		alHead(r3),
		func() any {
			return alAnd(
				xarStrContainsP(alHead(alTail(r3)), "float('inf')"),
				func() any {
					return alAnd(
						xarStrContainsP(nth(2, r3), "Infinity"),
						func() any {
							return alAnd(
								xarStrContainsP(nth(3, r3), "f64::INFINITY"),
								func() any {
									return alAnd(
										xarStrContainsP(nth(3, r3), "f64::NEG_INFINITY"),
										func() any {
											return alAnd(
												(!(alTruthy(xarStrContainsP(alHead(alTail(r3)), "case inf:")))),
												func() any {
													return alAnd(
														(!(alTruthy(xarStrContainsP(nth(3, r3), "inf =>")))),
														func() any {
															return xarStRunPy(
																td,
																"inf-literals python execution",
																alHead(alTail(r3)),
																"print(two(), [minf(float('inf')), minf(-float('inf')), minf(42)])",
																"[inf, -inf, [inf, 2.5]] [1, -1, 0]",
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
	ok4 := alAnd(
		alHead(r4),
		func() any {
			return alAnd(
				xarStrContainsP(alHead(alTail(r4)), "\\udcff"),
				func() any {
					return alAnd(
						xarStrContainsP(alHead(alTail(r4)), "\\udc80"),
						func() any {
							return alAnd(
								xarStrContainsP(alHead(alTail(r4)), alCat("caf", bytesByte(195), bytesByte(169))),
								func() any {
									return alAnd(
										xarStrContainsP(nth(2, r4), "\\udcff"),
										func() any {
											return alAnd(
												xarStrContainsP(nth(3, r4), "\\u{FFFD}"),
												func() any {
													return xarStRunPy(td, "non-utf8-bytes python execution", alHead(alTail(r4)), "print(main())", "4")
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
	ok := alAnd(
		ok1,
		func() any {
			return alAnd(ok2, func() any { return alAnd(ok3, func() any { return ok4 }) })
		},
	)
	return xarStReport(
		"fix3-slash-shadow-inf-bytes",
		ok,
		func() any { if alTruthy(ok) { return "slash binders, builtin shadowing, inf literals, non-UTF-8 bytes" }; return alCat("slash=", xarStMTf(ok1), xarStMFlags("shadow"(ok2), "inf"(ok3), "bytes"(ok4))) }(),
	)
}

// Symbol `case` keys, a `t`/`else` default that is not the last clause, and the JS `int` helper on VT / FF / NUL.
// The rendered code is executed under python3 / node and compared with what Alien itself returns.
// !caps: (!io !fs !exec)
func xarStSymCase(td any) any {
	src := alCat("(def c9 (x) (case x (t \"all\") (1 \"one\")))\n", "(def c8 (x) (case x (else \"all\") (1 \"one\")))\n", "(def c7 (x) (case x (1 \"one\") (else \"dflt\") (2 \"two\")))\n", "(def cs (x) (case x (a 1) (b 2) (else 3)))\n", "(def cl (x) (case x ((a b) 1) ((c) 2) (otherwise 4) (else 3)))\n", "(def main () (list (c9 1) (c9 5) (c8 1) (c7 1) (c7 2) (cs 'b) (cs 'z) (cl 'b) (cl 'c) (cl 'otherwise) (cl 'q) (cs 'a) (cl 'a)))\n", "(def ints () (list (int \"", bytesByte(11), "12\") (int \"", bytesByte(12), "12\") (int \"", bytesByte(0), "12\") ", "(int \"12", bytesByte(0), "5\") (int \" ", bytesByte(11), "-3\") (int \" \t-7x\") (int \"+5\") (int \"\")))\n")
	want := "all,all,all,one,dflt,2,3,1,2,4,3,1,1"
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("symbol-case-keys", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRender(
			forms,
			py("py")(js("js"), ts("ts"), rs("rust")),
			func() any {
				pyb := xarWhichCached("python3", td)
				nodeb := xarWhichCached("node", td)
				pyRun, pyDet := xarExecExpect(
				"python3",
				pyb,
				[]any{pyb, "-"},
				alCat(py, "\nprint(\",\".join(map(str, main())))\n"),
				want,
				"symbol-case-keys python execution",
				alCat(td, "/x"),
			)
				jsRun, jsDet := xarExecExpect(
				"node",
				nodeb,
				[]any{nodeb, "-"},
				alCat(js, "\nconsole.log(main().map(String).join(\",\"), ints().map(String).join(\",\"));\n"),
				alCat(want, " 0,0,0,12,0,-7,5,0"),
				"symbol-case-keys javascript execution",
				alCat(td, "/x"),
			)
				ok := alAnd(
					pyRun,
					func() any {
						return alAnd(
							jsRun,
							func() any {
								return alAnd(
									xarHasAll(ts, "const sym = (s: string): symbol => Symbol.for(s)", "case sym(\"a\"):"),
									func() any {
										return xarStMChk(rs, _has("== sym(\"a\")"), _no("const sym"))
									},
								)
							},
						)
					},
				)
				return xarStReport(
					"symbol-case-keys",
					ok,
					func() any { if alTruthy(ok) { return alCat("symbol case keys (single and list) and a non-last t/else default behave as in Alien under python3/node; js int skips only space/tab/CR/LF (VT, FF, leading NUL give 0; embedded NUL stops the number)", xarLiveSkipNote(pyDet, jsDet)) }; return alCat("py=", pyDet, " js=", jsDet) }(),
				)
			}(),
		)
	}
}

// Self-test verifying `;;` docblock preservation, escaping, indentation, `--annotate` interplay, and banner/header filtering across py/js/ts/rust.
// !caps: (!io !fs !exec)
func xarStDocblocks(td any) any {
	src := alCat(";;; FILE-HEADER-MUST-NOT-ATTACH\n", ";;; Second file header line\n", "\n", ";;; ========\n", ";; --------\n", ";; Core math module.\r\n", "(module doc.math\n", "  (export Box make-box Val ok-p add-safe)\n", "  ;; Tagged value ADT.\n", "  (data Val (Empty) (Num (v i64))) ;; TRAILING-MUST-NOT-ATTACH\n", "  (struct Box (x i64))\n", "\n", "  ;; Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n", "  ;;\n", "  ;;   - preserves extra leading space\n", "  (def add-safe ((x i64) (y i64)) -> i64\n", "    (+ x y)))\n", "\n", "(import doc.math :as dm)\n", "\n", ";; Private helper after elided inline import.\n", "(def- helper-double ((n i64)) -> i64\n", "  (dm/add-safe n n))\n", "\n", ";;; ========\n", ";;; SECTION-BANNER-MUST-NOT-ATTACH\n", ";;; ========\n", "(def no-doc-after-divider ((n i64)) -> i64 n)\n", "\n", ";; Pipe-escaped function docblock.\n", "(def |pipe-fn| ((x i64)) -> i64 x)\n", "\n", ";; Macro docblock.\n", "(defmacro id-mac (x) x)\n")
	return xarWithParsed(
		"docblocks",
		forms,
		src,
		xarStMRenderSrc(
			src,
			forms,
			pyOut("py")(
				jsOut("js"),
				tsOut("ts"),
				rsOut("rust"),
				goOut("go"),
				erlOut("erl"),
				pyAnn("py", true),
				jsAnn("js", true),
				rsAnn("rust", true),
			),
			xarWithPyJsCheck(
				td,
				"doc",
				pyOut,
				jsOut,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				xarWithPyJsCheck(
					td,
					"docann",
					pyAnn,
					jsAnn,
					pyaOk,
					pyaErr,
					jsaOk,
					jsaErr,
					func() any {
						pyChk := alAnd(
							xarHasAll(
								pyOut,
								"# Core math module.\n# module doc.math",
								"# Tagged value ADT.\n",
								"# Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n#\n#   - preserves extra leading space\n",
								"# Private helper after elided inline import.\n# local\ndef helper_double",
								"# Pipe-escaped function docblock.\n",
								"# Macro docblock.\n",
							),
							func() any {
								return alAnd(
									xarHasAll(pyAnn, "# Alien: ", "# Private helper after elided inline import."),
									func() any {
										return xarStMHasNone(
											pyOut,
											"FILE-HEADER-MUST-NOT-ATTACH",
											"SECTION-BANNER-MUST-NOT-ATTACH",
											"TRAILING-MUST-NOT-ATTACH",
											"========",
											"--------",
											"\r",
										)
									},
								)
							},
						)
						jsChk := alAnd(
							xarHasAll(
								jsOut,
								"/** Core math module. */\n// module doc.math",
								"/** Tagged value ADT. */\n",
								"/**\n * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n *\n *   - preserves extra leading space\n */\n",
								"/** Private helper after elided inline import. */\n// local\n",
								"/** Macro docblock. */\n",
							),
							func() any {
								return alAnd(
									xarHasAll(jsAnn, "// Alien: ", "/** Private helper after elided inline import. */"),
									func() any {
										return xarStMHasNone(
											jsOut,
											"*/ alert(1)",
											"FILE-HEADER-MUST-NOT-ATTACH",
											"SECTION-BANNER-MUST-NOT-ATTACH",
											"TRAILING-MUST-NOT-ATTACH",
											"========",
										)
									},
								)
							},
						)
						tsChk := xarStMChk(
							tsOut,
							_has(
								"/** Core math module. */\nexport namespace doc.math",
								"  /** Tagged value ADT. */\n",
								"  /**\n   * Adds x and y; handles tricky chars: * / alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n   *\n   *   - preserves extra leading space\n   */\n",
								"/** Private helper after elided inline import. */\n",
							),
							_no(
								"*/ alert(1)",
								"FILE-HEADER-MUST-NOT-ATTACH",
								"SECTION-BANNER-MUST-NOT-ATTACH",
								"TRAILING-MUST-NOT-ATTACH",
							),
						)
						rsChk := alAnd(
							xarHasAll(
								rsOut,
								"/// Core math module.\npub mod doc {",
								"        /// Tagged value ADT.\n",
								"        /// Adds x and y; handles tricky chars: */ alert(1), \"\"\"triple\"\"\", 'q', \\bs, λ.\n        ///\n        ///   - preserves extra leading space\n        pub fn add_safe",
								"/// Private helper after elided inline import.\n// local\nfn helper_double",
								"/// Macro docblock.\n",
							),
							func() any {
								return alAnd(
									xarHasAll(rsAnn, "// Alien: ", "/// Private helper after elided inline import."),
									func() any {
										return xarStMHasNone(
											rsOut,
											"FILE-HEADER-MUST-NOT-ATTACH",
											"SECTION-BANNER-MUST-NOT-ATTACH",
											"TRAILING-MUST-NOT-ATTACH",
											"========",
										)
									},
								)
							},
						)
						goChk := xarStMChk(
							goOut,
							_has(
								"// Core math module.\n// module doc.math",
								"// Pipe-escaped function docblock.\nfunc pipeFn",
								"// Private helper after elided inline import.\n// local\nfunc helperDouble",
							),
							_no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH"),
						)
						erlChk := xarStMChk(
							erlOut,
							_has(
								"%% Core math module.\n% module doc.math",
								"%% Pipe-escaped function docblock.\n% -spec pipe_fn(",
								"%% Private helper after elided inline import.\n% local\n",
							),
							_no("FILE-HEADER-MUST-NOT-ATTACH", "SECTION-BANNER-MUST-NOT-ATTACH", "TRAILING-MUST-NOT-ATTACH"),
						)
						ok := alAnd(
							pyOk,
							func() any {
								return alAnd(
									jsOk,
									func() any {
										return alAnd(
											pyaOk,
											func() any {
												return alAnd(
													jsaOk,
													func() any {
														return alAnd(
															pyChk,
															func() any {
																return alAnd(
																	jsChk,
																	func() any {
																		return alAnd(
																			tsChk,
																			func() any {
																				return alAnd(rsChk, func() any { return alAnd(goChk, func() any { return erlChk }) })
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
						return xarStReport(
							"docblocks",
							ok,
							func() any {
								if alTruthy(ok) {
									return "docblocks preserved in py/js/ts/rust/go/erl (nested module indent, */ escape, |pipe-fn|, --annotate, banners/dividers/trailing skipped)"
								} else {
									return alCat(xarStMOkstrs(
										"py_ok"(pyOk, pyErr),
										"js_ok"(jsOk, jsErr),
										"pya_ok"(pyaOk, pyaErr),
										"jsa_ok"(jsaOk, jsaErr),
									), xarStMFlags(
										"py_chk"(pyChk),
										"js_chk"(jsChk),
										"ts_chk"(tsChk),
										"rs_chk"(rsChk),
										"go_chk"(goChk),
										"erl_chk"(erlChk),
									), " py_err=", pyErr, " js_err=", jsErr)
								}
							}(),
						)
					}(),
				),
			),
		),
	)
}

// Write one rendered Go test program to a temporary `.go` file, syntax-check it via `gofmt`, and unlink it.
// !caps: (!io !fs !exec)
func xarStGoCheckOne(td any, stem any, srcGo any) any {
	return xarStMWithVal(td, (ok(err, alCat(stem, ".go"), srcGo, "go"))(), alValues(ok, err))
}

// Self-test verifying the Go renderer across `go`/`golang` aliases, ADTs, generics, injective mangling, docblocks, actors, contracts, and `gofmt`.
// !caps: (!io !fs !exec)
func xarStGo(td any) any {
	normOk := (alEqual(xarNormLang("go"), "go") &&
		alEqual(xarNormLang("golang"), "go") &&
		alEqual(xarNormLang("GoLang"), "go"))
	richSrc := alCat(";;; ============================================================================\n", ";;; Section 1: Should NOT attach as docblock\n", ";;; ============================================================================\n", "(def no-banner-doc ((x i64)) -> i64 x)\n\n", ";; Detached comment before blank line.\n\n", "(def detached-doc ((x i64)) -> i64 x)\n\n", ";; Core ADT module.\n", "(module adt.core\n", "  ;; Generic option sum type.\n", "  (data (Option a) (None) (Some (val a)))\n", "  (data (Result ok err) (Ok (val ok)) (Err (msg err)))\n", "  ;; Boxed value struct.\n", "  (struct (Box a) (val a))\n", "  ;; Unwraps positive option values.\n", "  ;; Falls back when None or non-positive.\n", "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n", "    (decreases fb)\n", "    (match opt\n", "      (None fb)\n", "      ((Some v) :when (> v 0) v)\n", "      ((Some _) fb)))\n", "  ;; Pure macro inside module.\n", "  (defmacro when-ok (c &rest body)\n", "    `(if ,c (progn ,@body) nil)))\n\n", "(import adt.core :as adt)\n\n", ";; Injective mangling + Go keywords + literals + actors.\n", "(def foo-bar ((type i64) (func i64) (range i64) (select i64)) -> i64\n", "  (+ type func range select))\n", "(def foo_bar ((chan i64) (defer i64) (go i64) (map map)) -> any !actors\n", "  (let* ((big 1000000000000000000000000000000)\n", "         (inf 1e999)\n", "         (ninf -1e999)\n", "         (nan (f64/ (f64 0) (f64 0)))\n", "         (raw \"a\\nb\\t\\\"", bytesByte(255), bytesByte(128), "caf", bytesByte(195), bytesByte(169), "\")\n", "         (opt (adt/Some (adt/box-val (adt/make-box 42))))\n", "         (res (adt/unwrap-pos opt 0))\n", "         (fut (par-let ((a (force (future 10))) (b 20)) (+ a b)))\n", "         (rm (recv-match\n", "               ((or 'ping 'pong) 1)\n", "               ((:after 100) 0))))\n", "    (with-arena\n", "      (catch-return\n", "        (if (> res 0)\n", "          (return-val (list big inf ninf nan raw fut rm chan defer go (get map 'k)))\n", "          (foo-bar 1 2 3 4))))))\n", "(def punct-arg (|-|) (+ |-| 1))\n")
	pres1 := xarParseLisp(xarStSyntheticSrc())
	pres2 := xarParseLisp(richSrc)
	if ((alHead(pres1) == nil) || (alHead(pres2) == nil)) {
		return xarStReport("go-renderer", nil, "failed to parse go self-test sources")
	} else {
		goSyn := xarStMR(alTail(pres1), "go", true)
		return xarStMRenderSrc(
			richSrc,
			alTail(pres2),
			goRich("go")(goRichAnn("go", true)),
			func() any {
				ok1, err1 := xarStGoCheckOne(td, "go_syn", goSyn)
				ok2, err2 := xarStGoCheckOne(td, "go_rich", goRich)
				ok3, err3 := xarStGoCheckOne(td, "go_rich_ann", goRichAnn)
				synChk := xarHasAll(
					goSyn,
					"// [Alien pure view (go)",
					"package alien",
					"// Alien: ",
					"type Pt struct",
					"func makePt(",
					"switch ",
					"alSym(",
					"alWrap(",
				)
				richChk := xarStMChk(
					goRich,
					_has(
						"type AdtCore__Option[A any] interface",
						"type AdtCore__None[A any] struct{}",
						"type AdtCore__Some[A any] struct",
						"type AdtCore__Result[Ok any, Err any] interface",
						"\tVal Ok\n",
						"\tMsg Err\n",
						"type AdtCore__Box[A any] struct",
						"func adt_core__whenOk(c any, body ...any)",
						"func fooBar(",
						"func foo_bar(",
						"type_ int64",
						"func_ int64",
						"range_ int64",
						"select_ int64",
						"alBigInt(\"1000000000000000000000000000000\")",
						"alInf(1)",
						"alInf(-1)",
						"\\xff\\x80",
						"alAssert(",
						"// decreases: ",
						"// !caps: !actors",
						"alFuture(",
						"alRecvTimeout(",
						"alCatchReturn(",
						"alQuasiquote(",
						"_, ok := __xar_m.(AdtCore__None[int64])",
						"_, ok := __xar_m.(AdtCore__Some[int64])",
						"if r := recover(); r != nil",
					),
					_no("alIsStruct", "func punctArg(_ ", "import \""),
				)
				docChk := alAnd(
					xarStMChk(
						goRich,
						_has(
							"// Core ADT module.\n// module adt.core\n",
							"// Generic option sum type.\ntype AdtCore__Option",
							"// Boxed value struct.\ntype AdtCore__Box",
							"// Unwraps positive option values.\n// Falls back when None or non-positive.\nfunc adt_core__unwrapPos",
							"// Pure macro inside module.\n// macro\nfunc adt_core__whenOk",
							"// Injective mangling + Go keywords + literals + actors.\nfunc fooBar",
						),
						_no("Should NOT attach", "Detached comment"),
					),
					func() any {
						return xarHasAll(
							goRichAnn,
							"// Alien: ",
							"// Injective mangling + Go keywords + literals + actors.\nfunc fooBar",
						)
					},
				)
				ok := alAnd(
					normOk,
					func() any {
						return alAnd(
							ok1,
							func() any {
								return alAnd(
									ok2,
									func() any {
										return alAnd(
											ok3,
											func() any {
												return alAnd(synChk, func() any { return alAnd(richChk, func() any { return docChk }) })
											},
										)
									},
								)
							},
						)
					},
				)
				return xarStReport(
					"go-renderer",
					ok,
					func() any { if alTruthy(ok) { return alCat("gofmt=", xarOkstr(ok1, err1), "/", xarOkstr(ok2, err2), "/", xarOkstr(ok3, err3), ", go/golang norm, ADT/generics, injective mangling, docblocks & --annotate ok") }; return alCat("norm=", xarStMTf(normOk), " ok1=", xarOkstr(ok1, err1), " ok2=", xarOkstr(ok2, err2), " ok3=", xarOkstr(ok3, err3), xarStMFlags("syn"(synChk), "rich"(richChk), "doc"(docChk)), " e1=", err1, " e2=", err2, " e3=", err3) }(),
				)
			}(),
		)
	}
}

// Self-test verifying the Erlang renderer across `-module`/`-export`, records, ADTs, shadowing, actors, injective mangling, docblocks, and `erlc`.
// !caps: (!io !fs !exec)
func xarStErl(td any) any {
	src := alCat(";;; ============================================================================\n", ";;; Section 1: Erlang self-test\n", ";;; ============================================================================\n", "\n", ";; Detached comment followed by blank line must NOT attach.\n", "\n", ";; Option ADT for testing tagged tuples.\n", "(data (Option a) (None) (Some (val a)))\n", ";; Point record.\n", "(defstruct pt x y)\n", ";; Helper with shadowed let* bindings.\n", "(def- helper-inc ((x i64))\n", "  (let* ((x (fx+ x 1))\n", "         (y (fx* x 2))\n", "         (x (fx+ y 3)))\n", "    x))\n", ";; Actor demo with spawn, send, recv-match, and timeout.\n", "(def actor-demo ((opt (Option i64))) !actors\n", "  (let* ((me (self))\n", "         (_p (spawn helper-inc (list 5)))\n", "         (_s (send me (Some 42)))\n", "         (v (match opt\n", "              (None 0)\n", "              ((Some n) :when (> n 0) n)\n", "              ((Some _) 0)))\n", "         (r (recv-match\n", "              ((Some m) :when (> m 0) m)\n", "              ((:after 100) nil))))\n", "    (if (and r (> v 0))\n", "      (+ r v 1000000000000000000000000000000)\n", "      (list (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") #(1 2) (map 'k 1)))))\n", "(def foo-bar (x) x)\n", "(def foo_bar (x) (+ x 1))\n", "(def case (after) (if after 1 2))\n", "(def guard-truthy (v) (match v (x :when x 1) (x :when (and x (> x 0)) 2) (_ 0)))\n", "(def under-arg (__) (+ __ 1))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("erlang-renderer", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		out, df, st, ef, _ := xarRenderProgramSrc(src, forms, "erl", nil)
		outAnn := xarStMRs(src, forms, "erl", true)
		outNodoc := xarStMR(forms, "erl", nil)
		ep := xarPathJoin(td, "alien_mod.erl")
		writeFile(ep, out)
		erlcOk, erlcErr := xarValidateErl(ep, td)
		xarSafeUnlink(ep)
		xarSafeUnlink(xarPathJoin(td, "alien_mod.beam"))
		okHdr := xarHasAll(
			out,
			"% [Alien pure view (erlang) | 7 fns, 2 structs | 1 effectful]",
			"-module(alien_mod).",
			"-export([actor_demo/1, foo_bar/1, foo_bar_2/1, case_/1, guard_truthy/1, under_arg/1]).",
		)
		okNoPriv := (!(alTruthy(xarStrContainsP(out, "helper_inc/1"))))
		okStructs := xarHasAll(
			out,
			"-record(pt, {x, y}).",
			"%% -type option(A) :: {none} | {some, A}.",
			"make_pt(X, Y) -> #pt{x = X, y = Y}.",
		)
		okShadow := xarHasAll(out, "X_1 = al_wrap((X + 1))", "X_2 = al_wrap((Y + 3))")
		okActors := xarHasAll(
			out,
			"self()",
			"spawn(fun() -> helper_inc(5) end)",
			"(Me ! {some, 42})",
			"receive",
			"{some, M} when (M > 0) -> M",
			"after 100 ->",
		)
		okExprs := xarStMChk(
			out,
			_has(
				"case ",
				"true -> ",
				"false -> ",
				"1000000000000000000000000000000",
				"al_vec([1, 2])",
				"#{k => 1}",
				"al_wrap(",
				"al_truthy(",
				"case_(After) ->",
				"when ((X =/= nil) andalso (X =/= false)) -> 1",
				"when (((X_1 =/= nil) andalso (X_1 =/= false)) andalso (X_1 > 0)) -> 2",
				"under_arg(_V) ->",
			),
			_no("when al_truthy(", "when (al_truthy(", "under_arg(_)"),
		)
		okNoUnusedHelpers := (!(alTruthy(xarStrContainsP(out, "al_div("))))
		okDocs := alAnd(
			xarStMChk(
				out,
				_has(
					"%% Option ADT for testing tagged tuples.\n%% -type option(A)",
					"%% Point record.\n-record(pt, {x, y}).",
					"%% Helper with shadowed let* bindings.\n% local\n",
					"%% Actor demo with spawn, send, recv-match, and timeout.\n% !caps: !actors",
				),
				_no("Detached comment", "Section 1: Erlang self-test"),
			),
			func() any {
				return alAnd(
					xarHasAll(outAnn, "% Alien: (def actor-demo", "%% Actor demo with spawn"),
					func() any {
						return xarStMChk(outNodoc, _has("-module(alien_mod)."), _no("%% Actor demo with spawn"))
					},
				)
			},
		)
		okCounts := ((df == 7) && (st == 2) && (ef == 1))
		ok := alAnd(
			erlcOk,
			func() any {
				return alAnd(
					okHdr,
					func() any {
						return alAnd(
							okNoPriv,
							func() any {
								return alAnd(
									okStructs,
									func() any {
										return alAnd(
											okShadow,
											func() any {
												return alAnd(
													okActors,
													func() any {
														return alAnd(
															okExprs,
															func() any {
																return alAnd(okNoUnusedHelpers, func() any { return alAnd(okDocs, func() any { return okCounts }) })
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
		return xarStReport(
			"erlang-renderer",
			ok,
			func() any { if alTruthy(ok) { return alCat("erlc=", xarOkstr(erlcOk, erlcErr), " header/export/records/ADTs/shadowing/actors/mangling/docblocks+annotate ok") }; return alCat("erlc=", xarOkstr(erlcOk, erlcErr), " err=", xarTrim(erlcErr), " hdr=", alStr(okHdr), " nopriv=", alStr(okNoPriv), " structs=", alStr(okStructs), " shadow=", alStr(okShadow), " actors=", alStr(okActors), " exprs=", alStr(okExprs), " unused=", alStr(okNoUnusedHelpers), " docs=", alStr(okDocs), " counts=", alStr(okCounts)) }(),
		)
	}
}

// Verify that both AST-level and source-preserving compact renderers keep `map-get-or` un-renamed when `get-or` is shadowed.
func xarStCompactShadowKeptP(src string) bool {
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return nil
	} else {
		forms := alTail(pres)
		cmp, _, _, _, _ := xarRenderCompact(forms, "", nil)
		cs := xarStMRcmpSrc(src, forms, nil)
		return (alTruthy(xarStrContainsP(cmp, "(map-get-or m")) &&
			alTruthy(xarStrContainsP(cs, "(map-get-or m")))
	}
}

// Self-test verifying parameterized containers (`pvec`/`!vec`/`!map`/`pair`), `@unique` annotations,
// container/index guards for `map-get-or`/`get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or`/`try-parse-lisp`,
// compact shadow protection across 7 targets, and the Wave-T15 renderer self-test suite.
// !caps: (!io !fs !exec !try)
func xarStContainersAndHelpers(td any) any {
	src := alCat("(struct Bag (pv (pvec i64)) (uv (!vec str)) (um (!map str i64)) (pr (pair str i64)) (nested (pvec (vec i64))))\n", "(def lookup ((m (!map str i64)) (v (!vec i64)) (p (pvec i64)) (xs (list i64))) -> (pair str i64)\n", "  (let* (((u (!vec i64)) v)\n", "         (a (map-get-or m \"a\" 99))\n", "         (b (get-or m \"nilk\" 99))\n", "         (c (map-get-or m \"missing\" 7))\n", "         (d (vec-get-or u -1 -1))\n", "         (e (vec-get-or u 9 -5))\n", "         (f (pvec-get-or p 0 -2))\n", "         (g (pvec-get-or p -9 -3))\n", "         (h (list-head-or xs 11))\n", "         (k (list-head-or nil 13)))\n", "    (list a b c d e f g h k)))\n", "(def parse-demo ((s str)) (try-parse-lisp s))\n", "(def run-demo ()\n", "  (lookup (map \"a\" 1 \"nilk\" nil) #(10 20) #(30 40) '(5 6)))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("containers-and-helpers", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRender(
			forms,
			py("py")(js("js"), ts("ts"), rs("rust"), goOut("go"), erlOut("erl")),
			func() any {
				cmp, _, _, _, _ := xarRenderCompact(forms, "", nil)
				return xarStMWithVal(
					td,
					(goFmtOk(goFmtErr, "ct_helpers.go", goOut, "go"))(erlcOk(erlcErr, "alien_mod.erl", erlOut, "erl")),
					func() any {
						pyb := xarWhichCached("python3", td)
						nodeb := xarWhichCached("node", td)
						pyWant := "1,None,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok"
						jsWant := "1,null,7,20,-5,30,-3,5,13|ok|ok|ok|ok|ok|ok"
						pyDrv := alCat(py, "\ndef _chk(fn):\n", "    try:\n", "        fn()\n", "        return 'bad'\n", "    except TypeError:\n", "        return 'ok'\n", "print(\",\".join(map(str, run_demo()))", " + '|' + _chk(lambda: al_vec_get_or([10,20], 5.5, -1))", " + '|' + _chk(lambda: al_vec_get_or([10,20], True, -1))", " + '|' + _chk(lambda: al_vec_get_or('hello', 0, -1))", " + '|' + _chk(lambda: al_map_get_or([0, 20], 0, 99))", " + '|' + _chk(lambda: al_list_head_or('abc', -1))", " + '|' + _chk(lambda: al_list_head_or(42, -1)))\n")
						jsDrv := alCat(js, "\nfunction _chk(fn) { try { fn(); return 'bad'; } catch (e) { return e instanceof TypeError ? 'ok' : 'bad:' + e; } }\n", "console.log(runDemo().map(String).join(',')", " + '|' + _chk(() => al_vec_get_or([10n, 20n], 5.5, -1n))", " + '|' + _chk(() => al_vec_get_or([10n, 20n], true, -1n))", " + '|' + _chk(() => al_vec_get_or('hello', 0n, -1n))", " + '|' + _chk(() => al_map_get_or([0n, 20n], 0n, 99n))", " + '|' + _chk(() => al_list_head_or('abc', -1n))", " + '|' + _chk(() => al_list_head_or(42n, -1n)));\n")
						pyRun, pyDet := xarExecExpect(
						"python3",
						pyb,
						[]any{pyb, "-"},
						pyDrv,
						pyWant,
						"containers-and-helpers python",
						alCat(td, "/x"),
					)
						jsRun, jsDet := xarExecExpect(
						"node",
						nodeb,
						[]any{nodeb, "-"},
						jsDrv,
						jsWant,
						"containers-and-helpers node",
						alCat(td, "/x"),
					)
						pyOk := alAnd(
							pyRun,
							func() any {
								return xarHasAll(
									py,
									"pv: list[int]",
									"uv: list[str]",
									"um: dict[str, int]",
									"pr: tuple[str, int]",
									"u: list[int] = v  # !unique",
									"try_parse_lisp(s)",
								)
							},
						)
						jsOk := alAnd(jsRun, func() any { return xarStrContainsP(js, "tryParseLisp(s)") })
						tsOk := xarHasAll(
							ts,
							"pv: readonly bigint[]",
							"uv: readonly string[]",
							"um: ReadonlyMap<string, bigint>",
							"pr: [string, bigint]",
							"nested: readonly (readonly bigint[])[]",
							"const u: readonly bigint[] = v; // !unique",
							"al_map_get_or",
							"al_vec_get_or",
							"al_list_head_or",
						)
						rsOk := xarHasAll(
							rs,
							"pv: Vec<i64>",
							"uv: Vec<String>",
							"um: HashMap<String, i64>",
							"pr: (String, i64)",
							"let u: Vec<i64> = v; // !unique",
							"try_parse_lisp(s)",
						)
						goOk := alAnd(
							goFmtOk,
							func() any {
								return xarHasAll(
									goOut,
									"Pv []int64",
									"Uv []string",
									"Um map[string]int64",
									"Nested [][]int64",
									"alMapGetOr(",
									"alVecGetOr(",
									"alListHeadOr(",
									"tryParseLisp(s)",
								)
							},
						)
						erlOk := alAnd(
							erlcOk,
							func() any {
								return xarHasAll(
									erlOut,
									"list(integer())",
									"#{string() => integer()}",
									"al_map_get_or(",
									"al_vec_get_or(",
									"al_list_head_or(",
									"al_try_parse_lisp(S)",
								)
							},
						)
						cmpRe := xarParseLisp(cmp)
						shOk := alAnd(
							xarStCompactShadowKeptP("(defmacro get-or (m k d) 0)\n(def f (m) (map-get-or m \"a\" 1))\n"),
							func() any {
								return alAnd(
									xarStCompactShadowKeptP("(data D (get-or (x i64)))\n(def f (m) (map-get-or m \"a\" 1))\n"),
									func() any {
										return alAnd(
											xarStCompactShadowKeptP("(struct get (or i64))\n(def f (m) (map-get-or m \"a\" 1))\n"),
											func() any {
												return xarStCompactShadowKeptP("(import ext :only (get-or))\n(def f (m) (map-get-or m \"a\" 1))\n")
											},
										)
									},
								)
							},
						)
						cmpOk := alAnd(
							(!(alHead(cmpRe) == nil)),
							func() any {
								return alAnd(
									xarHasAll(
										cmp,
										"(pvec i64)",
										"(!vec i64)",
										"(!map str i64)",
										"(get-or m",
										"(vec-get-or u",
										"(pvec-get-or p",
										"(list-head-or xs",
										"(try-parse-lisp s)",
									),
									func() any {
										return shOk
									},
								)
							},
						)
						ok := alAnd(
							pyOk,
							func() any {
								return alAnd(
									jsOk,
									func() any {
										return alAnd(
											tsOk,
											func() any {
												return alAnd(
													rsOk,
													func() any {
														return alAnd(goOk, func() any { return alAnd(erlOk, func() any { return cmpOk }) })
													},
												)
											},
										)
									},
								)
							},
						)
						okOrig := xarStReport(
							"containers-and-helpers",
							ok,
							func() any { if alTruthy(ok) { return alCat("pvec/!vec/!map types, @unique comments, py/js/go/erl container+index guards, gofmt+erlc, compact shadow guards ok", xarLiveSkipNote(pyDet, jsDet)) }; return alCat("py=", alStr(pyOk), ":", pyDet, " js=", alStr(jsOk), ":", jsDet, " ts=", alStr(tsOk), " rs=", alStr(rsOk), " go=", alStr(goOk), ":", goFmtErr, " erl=", alStr(erlOk), ":", erlcErr, " cmp=", alStr(cmpOk), " sh=", alStr(shOk)) }(),
						)
						okT15 := xarT15TestRun(td)
						okT18b := xarT18bTestRun(td)
						okT21a := xarT21aTestRun(td)
						return alAnd(
							okOrig,
							func() any {
								return alAnd(okT15, func() any { return alAnd(okT18b, func() any { return okT21a }) })
							},
						)
					}(),
				)
			}(),
		)
	}
}

// R4-10: match or-patterns with bindings (py/js/ts/rust + expr + guarded), nested cons-patterns, Rust non-ADT fallback.
// !caps: (!io !fs !exec)
func xarStR410Match(td any) any {
	src := alCat("(data E (A (x i64) (y i64)) (B (y i64) (x i64)))\n", "(def f ((e E)) -> i64 (match e ((or (A x y) (B y x)) (- x y))))\n", "(def fg ((e E)) -> i64 (match e ((or (A x y) (B y x)) :when (> x y) (- x y)) (_ 0)))\n", "(def fexpr ((e E)) -> i64 (+ 1 (match e ((or (A x y) (B y x)) (- x y)))))\n", "(def g (xs) (match xs ((cons a (cons b rest)) (list a b rest)) ((cons a nil) (list a)) (nil 'empty) (_ 'other)))\n", "(def g2 (xs) (match xs ((cons a (list b c)) (list a b c)) (_ 'nope)))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("r4-10-match-or-cons-rust", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRender(
			forms,
			py("py")(js("js"), ts("ts"), rs("rust")),
			xarWithPyJsCheck(
				td,
				"r410",
				py,
				js,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					pyb := xarWhichCached("python3", td)
					nodeb := xarWhichCached("node", td)
					pyWant := "7 7 7 0 8 8 [1, 2, [3, 4]] [9] empty other [10, 20, 30] nope"
					jsWant := "7,7,7,0,8,8"
					pyRun, pyDet := xarExecExpect(
					"python3",
					pyb,
					[]any{pyb, "-"},
					alCat(py, "\nprint(f(A(10, 3)), f(B(3, 10)), fg(A(10, 3)), fg(B(10, 3)), ", "fexpr(A(10, 3)), fexpr(B(3, 10)), ", "g([1, 2, 3, 4]), g([9]), g(None), g(42), g2([10, 20, 30]), g2([10]))\n"),
					pyWant,
					"r4-10 python execution",
					alCat(td, "/x"),
				)
					jsRun, jsDet := xarExecExpect(
					"node",
					nodeb,
					[]any{nodeb, "-"},
					alCat(js, "\nconsole.log([f(A(10n, 3n)), f(B(3n, 10n)), fg(A(10n, 3n)), fg(B(10n, 3n)), ", "fexpr(A(10n, 3n)), fexpr(B(3n, 10n))].map(String).join(\",\"));\n"),
					jsWant,
					"r4-10 node execution",
					alCat(td, "/x"),
				)
					rsOk := xarStMChk(
						rs,
						_has("E::A(x, y) | E::B(y, x) =>", "is_pair(__xar_m)", ".is_none()"),
						_no("y_2", "x_2", "===", "null"),
					)
					tsOk := xarHasAll(ts, "const x = __xar_m.x;", "const y = __xar_m.y;")
					pyTxt := xarStMChk(py, _has("case A(x, y) | B(y, x):", "case [a, b, *rest]:"), _no("*["))
					ok := alAnd(
						pyOk,
						func() any {
							return alAnd(
								jsOk,
								func() any {
									return alAnd(
										pyRun,
										func() any {
											return alAnd(
												jsRun,
												func() any {
													return alAnd(rsOk, func() any { return alAnd(tsOk, func() any { return pyTxt }) })
												},
											)
										},
									)
								},
							)
						},
					)
					return xarStReport(
						"r4-10-match-or-cons-rust",
						ok,
						func() any { if alTruthy(ok) { return alCat("or-pattern bindings (py/js/ts/rust + guarded + expr), flattened cons patterns, Rust non-ADT fallback ok", xarLiveSkipNote(pyDet, jsDet)) }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), " py_run=", pyDet, " js_run=", jsDet, xarStMFlags("rs"(rsOk), "ts"(tsOk), "py_txt"(pyTxt))) }(),
					)
				}(),
			),
		)
	}
}

// Tests whether rendering a parsed program in `lang` fails closed (raises) instead of producing output.
// !caps: !try
func xarStRenderRaisesP(forms any, lang any) any {
	r := xaTry(
		func() any {
			out := xarStMR(forms, lang, nil)
			return out
		},
	)
	return (!(alEq(alAt(r, 0), alSym("ok"))))
}

// Tests whether rendering fails closed for every language in a list.
// !caps: !try
func xarStRenderRaisesAllP(forms any, langs any) any {
	if (langs == nil) {
		return true
	} else if alTruthy(xarStRenderRaisesP(forms, alHead(langs))) {
		return xarStRenderRaisesAllP(forms, alTail(langs))
	} else {
		return nil
	}
}

// Neon-audit #5: nested `else` binds and a top-level `else` head stays the catch-all (live py/node values match the
// compiler); asymmetric or-patterns and binding ors a target cannot express faithfully fail closed.
// !caps: (!io !fs !exec !try)
func xarStElseOrPatterns(td any) any {
	src := alCat("(data Wrapper (WrapElse (item any)))\n", "(data Pair2 (P2 (a any) (b any)))\n", "(def f ()\n", "  (let ((else 1))\n", "    (list (match (WrapElse 99) ((WrapElse else) else))\n", "          (match (P2 3 4) ((P2 _ else) else))\n", "          (match 7 (else else))\n", "          (match (P2 5 6) ((or (P2 else 0) (P2 else 6)) else) (_ 0))\n", "          (match (WrapElse 8) ((WrapElse else) :when (> else 5) else) (_ 0)))))\n", "(def g (a b) (match (P2 a b) ((or (P2 x _) (P2 _ x)) :when (>= x 1) x) (_ 0)))\n")
	nogoSrc := alCat("(data Wrapper (WrapElse (item any)))\n", "(def f () (let ((else 1)) (list (match (WrapElse 99) ((WrapElse else) else)) (match 7 (else else)))))\n")
	asymSrc := "(data Color Red Blue)\n(def f () (let ((else 1)) (match (Blue) ((or Red else) else))))\n"
	pres := xarParseLisp(src)
	gres := xarParseLisp(nogoSrc)
	ares := xarParseLisp(asymSrc)
	if ((alHead(pres) == nil) || (alHead(gres) == nil) || (alHead(ares) == nil)) {
		return xarStReport("else-or-pattern-semantics", nil, "self-test source parse error")
	} else {
		forms := alTail(pres)
		gforms := alTail(gres)
		aforms := alTail(ares)
		return xarStMRender(
			forms,
			py("py")(js("js")),
			xarStMRender(
				gforms,
				rs("rust")(er("erl"), go_("go")),
				xarWithPyJsCheck(
					td,
					"elsepat",
					py,
					js,
					pyOk,
					pyErr,
					jsOk,
					jsErr,
					func() any {
						pyb := xarWhichCached("python3", td)
						nodeb := xarWhichCached("node", td)
						pyWant := "[99, 4, 1, 5, 8] 0 3 0"
						jsWant := "99,4,1,5,8 0 3 0"
						pyRun, pyDet := xarExecExpect(
						"python3",
						pyb,
						[]any{pyb, "-"},
						alCat(py, "\nprint(f(), g(0, 5), g(3, 0), g(0, 0))\n"),
						pyWant,
						"else-pattern python execution",
						alCat(td, "/x"),
					)
						jsRun, jsDet := xarExecExpect(
						"node",
						nodeb,
						[]any{nodeb, "-"},
						alCat(js, "\nconsole.log([f().map(String).join(\",\"), g(0n, 5n), g(3n, 0n), g(0n, 0n)].map(String).join(\" \"));\n"),
						jsWant,
						"else-pattern node execution",
						alCat(td, "/x"),
					)
						rsOk := (!(alTruthy(xarStrContainsP(rs, "WrapElse(_)"))))
						erOk := (!(alTruthy(xarStrContainsP(er, "{wrapelse, _} -> Else"))))
						goOk := xarHasAll(go_, "if __xar_v, ok := __xar_m.(", "else__2 := __xar_v.Item", "return else__2")
						rejAsym := xarStRenderRaisesAllP(aforms, []any{"py", "js", "ts", "rust", "go", "erl"})
						rejGuard := xarStRenderRaisesAllP(forms, []any{"rust", "erl"})
						ok := alAnd(
							pyOk,
							func() any {
								return alAnd(
									jsOk,
									func() any {
										return alAnd(
											pyRun,
											func() any {
												return alAnd(
													jsRun,
													func() any {
														return alAnd(
															rsOk,
															func() any {
																return alAnd(
																	erOk,
																	func() any {
																		return alAnd(goOk, func() any { return alAnd(rejAsym, func() any { return rejGuard }) })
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
						return xarStReport(
							"else-or-pattern-semantics",
							ok,
							func() any { if alTruthy(ok) { return alCat("nested else binds and top-level else stays the catch-all (py/js live, rust/erl/go text); asymmetric or and unfaithful guarded rust/erl binding ors fail closed", xarLiveSkipNote(pyDet, jsDet)) }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), " py_run=", pyDet, " js_run=", jsDet, xarStMFlags("rs"(rsOk), "erl"(erOk), "go"(goOk), "rej_asym"(rejAsym), "rej_guard"(rejGuard))) }(),
						)
					}(),
				),
			),
		)
	}
}

// R4-11: live py + node execution parity for nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63.
// !caps: (!io !fs !exec)
func xarStR411Sem(td any) any {
	src := alCat("(def f ()\n", "  (list (eq t 1) (equal 1 1.0)\n", "        (null (= 1 2)) (eq (= 1 2) nil) (eq (= 1 2) 0)\n", "        (/ 5.0 2.0) (/ -5.0 2.0) (/ -7 2)\n", "        (fxshl 1 64) (fxshl 1 -1) (fxshr -8 64) (fxshr 8 -1)\n", "        (+ (+) 1) (* (*) 5)\n", "        (not t) (not nil)\n", "        (int \"12abc\") (int \"abc\") (int -3.7)\n", "        (equal (list 1 2) (list 1.0 2.0)) (equal (list (= 1 2)) (list nil))\n", "        (case (= 1 2) ((nil) 1) (0 3) (else 9))\n", "        (case (= 1 1) (1 10) (else 20))\n", "        (case 1.0 (1 10) (else 30))))\n", "(def cstmt (x) (case x ((nil) 1) (0 3) (1 10) (else 9)))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("r4-11-sem-parity", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRender(
			forms,
			py("py")(js("js"), ts("ts")),
			xarWithPyJsCheck(
				td,
				"r411",
				py,
				js,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					pyb := xarWhichCached("python3", td)
					nodeb := xarWhichCached("node", td)
					pyWant := "[None, None, True, True, None, 2.5, -2.5, -4, 1, 0, -8, 0, 1, 5, None, True, 12, 0, -3, None, True, 1, 20, 30] [1, 3, 9, 9]"
					jsWant := "null,null,true,true,null,2.5,-2.5,-4,1,0,-8,0,1,5,null,true,12,0,-3,null,true,1,20,30 1,3,9,9"
					pyRun, pyDet := xarExecExpect(
					"python3",
					pyb,
					[]any{pyb, "-"},
					alCat(py, "\nprint(f(), [cstmt(None), cstmt(0), cstmt(True), cstmt(1.0)])\n"),
					pyWant,
					"r4-11 python execution",
					alCat(td, "/x"),
				)
					jsRun, jsDet := xarExecExpect(
					"node",
					nodeb,
					[]any{nodeb, "-"},
					alCat(js, "\nconsole.log(f().map(String).join(\",\"), [cstmt(null), cstmt(0n), cstmt(true), cstmt(1.0)].map(String).join(\",\"));\n"),
					jsWant,
					"r4-11 node execution",
					alCat(td, "/x"),
				)
					tsOk := xarHasAll(ts, "0n", "1n", "al_bool", "al_eq", "al_equal", "& 63n")
					ok := alAnd(
						pyOk,
						func() any {
							return alAnd(
								jsOk,
								func() any {
									return alAnd(pyRun, func() any { return alAnd(jsRun, func() any { return tsOk }) })
								},
							)
						},
					)
					return xarStReport(
						"r4-11-sem-parity",
						ok,
						func() any { if alTruthy(ok) { return alCat("py/js/ts nil/bool predicates, al_eq/al_equal/al_div/al_int, 0-ary (+)/(*), fxshl/fxshr & 63 match Alien", xarLiveSkipNote(pyDet, jsDet)) }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), " py=", pyDet, " js=", jsDet, " ts=", xarStMTf(tsOk)) }(),
					)
				}(),
			),
		)
	}
}

// Rev-FixR5R4Tools H5, M1, M3, M4, L1, L2: live Python + Node parity for numeric match patterns,
// dict-key al_equal, shadowed-builtin expr-mode :when guards, IEEE 754 f64 div-by-zero, *rest -> None, and strict `=`.
// !caps: (!io !fs !exec)
func xarStRevParity(td any) any {
	src := alCat("(data E (A (x any) (y any)) (B (y any) (x any)))\n", "(def mnum (x) (match x (1 'one) (0 'zero) (1.0 'fone) ('1 'qone) (_ 'other)))\n", "(def mcons (xs)\n", "  (match xs\n", "    ((cons a (cons b rest)) :when (null rest) (list 'two a b))\n", "    ((cons a (cons b rest)) (list a b rest))\n", "    (nil 'empty)\n", "    (_ 'other)))\n", "(def mcons-tail (xs) (match xs ((cons a rest) (list a (null rest) rest)) (_ 'other)))\n", "(def mguard-shadow (e)\n", "  (+ 10 (match e\n", "          ((or (A not _) (B _ not)) :when (not 1) 5)\n", "          (_ 0))))\n", "(def sem-extra ()\n", "  (list\n", "    (mnum t) (mnum 1.0) (mnum 1) (mnum nil) (mnum 0)\n", "    (equal (map 1 10) (map t 10))\n", "    (equal (map 1 10) (map 1.0 10))\n", "    (equal (map 1 10) (map 1 10))\n", "    (mguard-shadow (A (lambda (z) 0) 99))\n", "    (mguard-shadow (B 99 (lambda (z) 0)))\n", "    (mguard-shadow (A (lambda (z) nil) 99))\n", "    (= 1 1.0) (= t 1) (= 1 1) (= 1.5 1.5)\n", "    (if (= 1 1.0) 1 0) (if (= t 1) 1 0)\n", "    (/ 1.0 0.0) (/ -1.0 0.0) (/ 1.0 -0.0) (/ -1.0 -0.0) (f64= (/ 0.0 0.0) (/ 0.0 0.0))))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("rev-h5-m1-m3-m4-l1-l2", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRender(
			forms,
			py("py")(js("js")),
			xarWithPyJsCheck(
				td,
				"revp",
				py,
				js,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					pyb := xarWhichCached("python3", td)
					nodeb := xarWhichCached("node", td)
					pyWant := "[other, fone, one, other, zero, None, None, True, 15, 15, 10, None, None, True, True, 0, 0, inf, -inf, -inf, inf, None] [two, 1, 2] [1, 2, [3]] [9, True, None]"
					jsWant := "Symbol(other),Symbol(fone),Symbol(one),Symbol(other),Symbol(zero),null,null,true,15,15,10,null,null,true,true,0,0,Infinity,-Infinity,-Infinity,Infinity,null"
					pyRun, pyDet := xarExecExpect(
					"python3",
					pyb,
					[]any{pyb, "-"},
					alCat(py, "\nprint(sem_extra(), mcons([1, 2]), mcons([1, 2, 3]), mcons_tail([9]))\n"),
					pyWant,
					"rev-parity python execution",
					alCat(td, "/x"),
				)
					jsRun, jsDet := xarExecExpect(
					"node",
					nodeb,
					[]any{nodeb, "-"},
					alCat(js, "\nconsole.log(semExtra().map(String).join(\",\"));\n"),
					jsWant,
					"rev-parity node execution",
					alCat(td, "/x"),
				)
					pyTxt := xarStMChk(py, _has("al_num_eq(", "rest = rest or None"), _no("case 1:"))
					ok := alAnd(
						pyOk,
						func() any {
							return alAnd(
								jsOk,
								func() any {
									return alAnd(pyRun, func() any { return alAnd(jsRun, func() any { return pyTxt }) })
								},
							)
						},
					)
					return xarStReport(
						"rev-h5-m1-m3-m4-l1-l2",
						ok,
						func() any { if alTruthy(ok) { return alCat("H5 numeric match, M1 dict-key al_equal, M3 shadowed expr guard, M4 IEEE f64/0, L1 *rest->None, L2 strict = ok", xarLiveSkipNote(pyDet, jsDet)) }; return alCat(xarStMOkstrs("py_ok"(pyOk, pyErr), "js_ok"(jsOk, jsErr)), " py=", pyDet, " js=", jsDet, " txt=", xarStMTf(pyTxt)) }(),
					)
				}(),
			),
		)
	}
}

// Sol-5: compact mode must track quasiquote/unquote nesting depth and decode pipe-escaped binders like |cat|.
// !caps: !io
func xarStSol5Compact() any {
	src := alCat("(def q () `(defun foo () (string-append \"a\" \"b\")))\n", "(def q2 (x) `(defun foo () ,(string-append x \"b\") `(inner ,(string-append \"c\" \"d\") ,,(string-append x \"e\"))))\n", "(def q3 () (quasiquote (defun bar () (string-append \"x\" \"y\"))))\n", "(def s (|cat|) (string-append \"a\" \"b\"))\n", "(def s2 () (let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n", "(def s3 () (let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\")))\n", "(def ok-act () (string-append \"a\" \"b\"))\n")
	return xarWithParsed(
		"sol-5-compact-qq-bar",
		forms,
		src,
		xarStMRenderSrc(
			src,
			forms,
			outSrc(_cmpSrc)(outAst(_cmp)),
			func() any {
				srcOk := xarStMChk(
					outSrc,
					_has(
						"`(defun foo () (string-append \"a\" \"b\"))",
						",(cat x \"b\")",
						"`(inner ,(string-append \"c\" \"d\") ,,(cat x \"e\"))",
						"(quasiquote (defun bar () (string-append \"x\" \"y\")))",
						"(def s (|cat|) (string-append \"a\" \"b\"))",
						"(let ((|\\c\\aT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
						"(let ((|CAT| (lambda (a b) 77))) (string-append \"a\" \"b\"))",
						"(def ok-act () (cat \"a\" \"b\"))",
					),
					_no("`(def foo"),
				)
				astOk := xarStMChk(
					outAst,
					_has(
						"(quasiquote (defun foo nil (string-append \"a\" \"b\")))",
						"(unquote (cat x \"b\"))",
						"(unquote (string-append \"c\" \"d\"))",
						"(unquote (cat x \"e\"))",
						"(def s (cat) (string-append \"a\" \"b\"))",
						"(let ((cat (lambda (a b) 77))) (string-append \"a\" \"b\"))",
						"(def ok-act ()\n  (cat \"a\" \"b\"))",
					),
					_no("(quasiquote (def foo"),
				)
				ok := alAnd(srcOk, func() any { return astOk })
				return xarStReport(
					"sol-5-compact-qq-bar",
					ok,
					func() any { if alTruthy(ok) { return "compact source & AST rewriters preserve quasiquote depth and decode |cat|/|\\c\\aT|/|CAT| binders" }; return alCat("src_ok=", xarStMTf(srcOk), " ast_ok=", xarStMTf(astOk), "\nSRC:\n", outSrc, "\nAST:\n", outAst) }(),
				)
			}(),
		),
	)
}

// Regression helper for Wave 2 adversarial findings (H1-H3, M4-M8): nested-module Erlang types,
// colliding type params with Python `compile()`, `_`/arity-mismatch/built-in Erlang types, `!a` unique params, multiline `(fn () R)`, and Rust `Box<dyn Fn>`.
// !caps: (!io !fs !exec)
func xarStWave2EdgeChecks(td any) (any, any) {
	src := alCat("(struct (ColBox a-b a_b) (x a-b) (y a_b))\n", "(type (ColAlias a-b a_b) (pair a-b a_b))\n", "(def (collide a-b a_b) ((x a-b) (y a_b)) -> (pair a-b a_b) (cons x y))\n", "(def (take-uniq a) ((x !a)) -> !a x)\n", "(def higher ((f (fn ((fn (i64) i64)) i64))) -> i64 (f (lambda (n) n)))\n", "(type LongThunk (fn () (map str (map str (map str (map str (pair i64 str)))))))\n", "(module Outer (module Inner (type DeepAlias i64)))\n", "(type (UnderTp _) i64)\n", "(type (UnderUse _) _)\n", "(type (ExtraList a b) (list a b))\n", "(type (ExtraPair a b c) (pair a b c))\n", "(type (ExtraStruct a b) (struct a b))\n", "(type (BadHead a) ((i64 a) i64))\n", "(type (ImpFn a b) (fn (a . b) i64))\n", "(module ValOnly (export foo) (def foo ((x i64)) -> i64 x))\n", "(import ValOnly)\n", "(type foo i64)\n", "(type bar foo)\n", "(type node i64)\n", "(type (list a) a)\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return nil, alTail(pres)
	} else {
		forms := alTail(pres)
		return xarStMRenderSrc(
			src,
			forms,
			py("py")(js("js"), ts("ts"), rs("rust"), goOut(_go), erlOut("erl"), cmpAst(_cmp)),
			func() any {
				pyp := xarPathJoin(td, "w2_edge.py")
				jsp := xarPathJoin(td, "w2_edge.js")
				gp := xarPathJoin(td, "w2_edge.go")
				ep := xarPathJoin(td, "alien_mod.erl")
				writeFile(pyp, py)
				writeFile(jsp, js)
				writeFile(gp, goOut)
				writeFile(ep, erlOut)
				jsOk, jsErr := xarValidateJs(jsp)
				goOk, goErr := xarValidateGo(gp)
				erlcOk, erlcErr := xarValidateErl(ep, td)
				pyb := xarWhichCached("python3", td)
				pycRes := func() any {
					if alEqual(pyb, "") {
						xarSkip("python3", "wave2-edge python compile", alCat(td, "/x"))
						return []any{0, "", "SKIPPED"}
					} else {
						return sysExec(
							[]any{pyb, "-c", "import sys; compile(open(sys.argv[1]).read(), sys.argv[1], 'exec')", pyp},
							"",
						)
					}
				}()
				pyOk := (alHead(pycRes) == 0)
				pyErr := nth(2, pycRes)
				xarSafeUnlink(pyp)
				xarSafeUnlink(jsp)
				xarSafeUnlink(gp)
				xarSafeUnlink(ep)
				xarSafeUnlink(xarPathJoin(td, "alien_mod.beam"))
				h2Ok := alAnd(
					xarHasAll(
						py,
						"AB = TypeVar(\"AB\")",
						"AB2 = TypeVar(\"AB2\")",
						"class ColBox(Generic[AB, AB2]):",
						"type ColAlias[AB, AB2] = tuple[AB, AB2]",
						"def collide[AB, AB2](x: AB, y: AB2) -> tuple[AB, AB2]:",
					),
					func() any {
						return alAnd(
							xarHasAll(
								ts,
								"export type ColAlias<AB, AB2> = [AB, AB2];",
								"export function collide<AB, AB2>(x: AB, y: AB2): [AB, AB2]",
							),
							func() any {
								return alAnd(
									xarHasAll(
										rs,
										"pub type ColAlias<AB, AB2> = (AB, AB2);",
										"pub fn collide<AB, AB2>(x: AB, y: AB2) -> (AB, AB2)",
									),
									func() any {
										return xarHasAll(
											goOut,
											"type ColAlias[AB any, AB2 any] = struct{ Head AB; Tail AB2 }",
											"func collide[AB any, AB2 any](x AB, y AB2) struct{ Head AB; Tail AB2 }",
										)
									},
								)
							},
						)
					},
				)
				m4Ok := alAnd(
					xarStrContainsP(py, "def take_uniq[A](x: A) -> A:"),
					func() any {
						return alAnd(
							xarStrContainsP(js, "@template A @param {A} x @unique x: !a, -> !a @returns {A}"),
							func() any {
								return alAnd(
									xarStrContainsP(ts, "export function takeUniq<A>(x: A): A"),
									func() any {
										return alAnd(
											xarStrContainsP(rs, "pub fn take_uniq<A>(x: A) -> A"),
											func() any {
												return alAnd(
													xarStrContainsP(goOut, "func takeUniq[A any](x A) A"),
													func() any {
														return xarStrContainsP(erlOut, "-spec take_uniq(A) -> A.")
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
				m6Ok := xarStMChk(cmpAst, _has("(fn ()"), _no("(fn nil"))
				m8Ok := xarStrContainsP(rs, "pub fn higher(f: impl Fn(Box<dyn Fn(i64) -> i64>) -> i64) -> i64")
				erlOk := alAnd(
					erlcOk,
					func() any {
						return alAnd(
							(!(alTruthy(xarStrContainsP(erlcErr, "local redefinition of built-in type")))),
							func() any {
								return xarStMChk(
									erlOut,
									_has(
										"inner__deepalias/0",
										"-type inner__deepalias() :: integer().",
										"-type undertp(_V) :: integer().",
										"-type underuse(_V) :: _V.",
										"-type extralist(A, _B) :: list(A).",
										"-type extrapair(A, B, _C) :: {A, B}.",
										"-type extrastruct(_A, _B) :: any().",
										"-type badhead(_A) :: any().",
										"-type impfn(_A, _B) :: fun(() -> integer()).",
										"-type foo() :: integer().",
										"-type bar() :: foo().",
										"%% -type node() :: integer().",
										"%% -type list(A) :: A.",
									),
									_no("valonly__foo()", "node/0", "list/1"),
								)
							},
						)
					},
				)
				ok := alAnd(
					pyOk,
					func() any {
						return alAnd(
							jsOk,
							func() any {
								return alAnd(
									goOk,
									func() any {
										return alAnd(
											erlOk,
											func() any {
												return alAnd(
													h2Ok,
													func() any {
														return alAnd(m4Ok, func() any { return alAnd(m6Ok, func() any { return m8Ok }) })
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
				return alValues(ok, func() any { if alTruthy(ok) { return "" }; return alCat("edge[py=", xarOkstr(pyOk, pyErr), " js=", xarOkstr(jsOk, jsErr), " go=", xarOkstr(goOk, goErr), " erlc=", xarOkstr(erlcOk, erlcErr), xarStMFlags("h2"(h2Ok), "m4"(m4Ok), "m6"(m6Ok), "m8"(m8Ok), "erl"(erlOk)), "]") }())
			}(),
		)
	}
}

