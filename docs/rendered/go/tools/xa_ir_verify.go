// [Alien pure view (go) | 40 fns, 0 structs | 18 effectful]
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

// The --self-test usage line, counted from the live suites so it cannot drift: AIR/M4b targets, -O2 AIR targets,
// the AIR regress jobs (each xav-air-reg3-tags source air/m4b/-O2, plus reg_gql and reg_tailfall air/m4b), AIR
// negatives (including the 2 extra trailing-form and handler-omit checks), gcd units and stub-hoist pass units.
func xavSelfTestUsage() string {
	return alCat("  --self-test         Run AIR/MIR (", alStr(xavListLen(xavAirSelfTestTargets())), "x2+", alStr(xavListLen(xavAirO2SelfTestTargets())), "xO2 + ", alStr(alWrap((alWrap((3 * xavListLen(xavAirReg3Tags()))) + 4))), " regress + ", alStr(alWrap((xavListLen(xavAirNegativeTests()) + 2))), " neg), ", alStr(xavListLen(xavGcdUnitCases())), " gcd + ", alStr(xavListLen(xavShUnitCases())), " stub-hoist + ", alStr(xavListLen(xclUnitCases())), " ct-leaf units & encoder cross-check")
}

// Print CLI usage and option descriptions for alien-ir-verify.
// !caps: !io
func xavPrintHelp() any {
	print("Alien Pure Native AIR/MIR CFG Verifier & 0..179 (177-Opcode) Encoder Cross-Checker")
	print("")
	print("Usage: alien-ir-verify [options]")
	print("  --file <aln>        Dump & verify AIR-H/AIR-L CFG/SSA/P1 and x86-64/AArch64 MIR at -O1 and -O2")
	print("  --lib-dir <dir>     Library modules of a --file importing modules it does not define (flattened by the")
	print("                      sibling alien CLI, modules beside the file first; default: the lib/ beside this tool)")
	print("  --arch <arch>       Target architecture for --file / --air-file: x86-64 (default) or aarch64")
	print("  --target <triple>   Target triple: hosted (x86_64-linux, x86-64-linux, aarch64-linux) or freestanding")
	print("                      (x86-64-none, x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf,")
	print("                       aarch64-none, arm64-none, aarch64-unknown-none, aarch64-none-elf)")
	print("  --air-file <dump>   Directly verify a dumped AIR, x86-64 MIR, or AArch64 MIR S-expression file")
	print("  --verify-elf-mir <elf>  Bind a closed packed x86-64 ELF to --air-file <mir> under strict MIR policy")
	print("  --strict-unpriv     Enforce Tier B capability-free MIR policy (reject FFI, JIT, I/O, and effectful closures)")
	print("  --allow-priv-isa    With --strict-unpriv: permit only the narrow Typed Alien-S l.isa MIR lowering matrix")
	print("  --check-encoder     Run exhaustive opcode size + ELF64 vs GAS cross-check")
	print("  --ct-check <fn>:<i,j,...>")
	print("                      Two-level constant-time taint check of <fn> with secret parameters i,j,... over")
	print("                      AIR-L (Level A) and post-RA x86-64 or AArch64 (--arch aarch64) MIR (Level B) of --file")
	print("                      (-O1 and -O2) or --air-file (an xa-air-a64-mir-dump selects the AArch64 model)")
	print("                      Repeatable; one value may also list several specs (a:0s,1s,b:0x). Each report shows")
	print("                      ISA, -O level, function, secret parameters and, per violation, its class and a fix hint;")
	print("                      the exit code is nonzero on any violation, so one line can gate CI")
	print("  --ct-check-all      With --file: check every def whose ;; docblock has a ';; ct-check: <i,j,...>' line")
	print("                      (a ';; ct-declassify' docblock line declassifies that def)")
	print("  --ct-declassify <fn> Allow secret branches in <fn> that only select its returned value (repeatable)")
	print("  --ct-level <a|b|both> Restrict --ct-check to one level (default: both)")
	print("  --ct-leaf <elf>     Decode and audit the machine code of every hand-emitted crypto leaf symbol of a -g")
	print("                      x86-64 or AArch64 ELF: allowlisted opcodes, no secret branches or addresses, wiped")
	print("                      vector registers and stack frame at every ret")
	print("  --ct-leaf-hex <hex> Audit a raw instruction stream for --arch (default x86-64)")
	print("  --leaf <sym>        With --ct-leaf: audit exactly these symbols (repeatable, each must exist); with")
	print("                      --ct-leaf-hex: use the policy of this known leaf")
	print(xavSelfTestUsage())
	print("  --selftest          Alias for --self-test")
	print("  --jobs <N>          Parallel worker threads for --self-test (1..16, default: 8)")
	print("  --compiler <path>   Compiler binary (default: next to this executable)")
	print("  --legacy-dump       Accept historical -v1 MIR dump roots (reserved; no gate passes it)")
	print("  --strict-binding    Reject an AArch64 csp-v1 AIR binding the post-emission passes left inconsistent")
	print("  --image <exe>       Verify linked x86-64 ELF against --air-file <dump> (rt-air-v1) or inspect layout with --x64-edge-table")
	print("  --x64-edge-table    Print the x86-64 lowering edge table and check that every row is well formed")
	print("  --verbose, -v       Print per-target verification details")
	print("  --help, -h          Show this help message")
	return 0
}

// Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
// resolved), never CWD-relative: running a tool inside an untrusted checkout must not
// execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
// Find the index of the final '/' separator in a path string, or -1 if none.
func xavLastSlash(s string, i int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 47) {
		return i
	} else {
		return xavLastSlash(s, alWrap((i - 1)))
	}
}

// Resolve the directory containing the running verifier binary via /proc/$PPID/exe.
// !caps: !exec
func xavSelfDir() any {
	ex := sysExec([]any{"/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"}, "")
	raw := nth(1, ex)
	n0 := alLen(raw)
	out := func() any { if ((n0 > 0) && (alAt(raw, alWrap((n0 - 1))) == 10)) { return alSub(raw, 0, alWrap((n0 - 1))) }; return raw }()
	n := alLen(out)
	if ((nth(0, ex) == 0) && (n > 1) && (alAt(out, 0) == 47)) {
		i := xavLastSlash(out, alWrap((n - 1)))
		if (i > 0) {
			return alSub(out, 0, i)
		} else {
			return "/"
		}
	} else {
		return nil
	}
}

// Build a sibling binary path under the verifier's own install directory.
func xavDefaultPath(dir any, name string) string {
	if (dir == nil) {
		return ""
	} else if alEqual(dir, "/") {
		return alCat("/", name)
	} else {
		return alCat(dir, "/", name)
	}
}

// Populate the default sibling alien-compiler path when --compiler was not supplied.
// !caps: !exec
func xavFillDefaults(cfg XaiCfgMap) XaiCfgMap {
	if (alGet(cfg, "compiler") == nil) {
		return alNarrow[XaiCfgMap](alPut(cfg, "compiler", xavDefaultPath(xavSelfDir(), "alien-compiler")))
	} else {
		return cfg
	}
}

// Construct the default CLI configuration map before argument parsing.
func xavDefaultCfg() XaiCfgMap {
	m := map[any]any{}
	m_2 := alPut(m, "file", nil)
	m_3 := alPut(m_2, "lib-dir", nil)
	m_4 := alPut(m_3, "air-file", nil)
	m_5 := alPut(m_4, "elf-mir", nil)
	m_6 := alPut(m_5, "check-encoder", nil)
	m_7 := alPut(m_6, "self-test", nil)
	m_8 := alPut(m_7, "compiler", nil)
	m_9 := alPut(m_8, "jobs", 8)
	m_10 := alPut(m_9, "verbose", nil)
	m_11 := alPut(m_10, "strict-unpriv", nil)
	m_12 := alPut(m_11, "allow-priv-isa", nil)
	m_13 := alPut(m_12, "arch", "x86-64")
	m_14 := alPut(m_13, "arch-explicit", nil)
	m_15 := alPut(m_14, "arch-val", nil)
	m_16 := alPut(m_15, "target-val", nil)
	m_17 := alPut(m_16, "target-arch", nil)
	m_18 := alPut(m_17, "fs-target", nil)
	m_19 := alPut(m_18, "help", nil)
	m_20 := alPut(m_19, "ct-specs", nil)
	m_21 := alPut(m_20, "ct-declass", nil)
	m_22 := alPut(m_21, "ct-level", "both")
	m_23 := alPut(m_22, "ct-leaf", nil)
	m_24 := alPut(m_23, "ct-leaf-hex", nil)
	m_25 := alPut(m_24, "leaves", nil)
	return m_25
}

// Parse a strictly positive decimal integer string for --jobs (capped at 16 to avoid 61-bit wraparound), returning nil on non-digits or overflow.
func xavParsePosIntLoop(s string, i int64, n int64, acc int64) any {
	if (acc > 16) {
		return nil
	} else if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xavParsePosIntLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + alWrap((c - 48)))))
		} else {
			return nil
		}
	}
}

// Map a supported hosted or freestanding `--target` triple string to `(arch . fs-target-p)`, or nil when unknown.
func xavParseTargetTriple(s string) *struct{ Head string; Tail bool } {
	if (alEqual(s, "x86_64-linux") || alEqual(s, "x86-64-linux")) {
		return alCons("x86-64", nil)
	} else if alEqual(s, "aarch64-linux") {
		return alCons("aarch64", nil)
	} else if (alEqual(s, "x86-64-none") ||
		alEqual(s, "x86_64-none") ||
		alEqual(s, "x86_64-unknown-none") ||
		alEqual(s, "x86-64-unknown-none") ||
		alEqual(s, "x86_64-none-elf")) {
		return alCons("x86-64", true)
	} else if (alEqual(s, "aarch64-none") ||
		alEqual(s, "arm64-none") ||
		alEqual(s, "aarch64-unknown-none") ||
		alEqual(s, "aarch64-none-elf")) {
		return alCons("aarch64", true)
	} else {
		return nil
	}
}

// Parse CLI flags and option values into the configuration map, rejecting unknown or incomplete flags.
func xavParseArgsLoop(args XaiStrList, cfg XaiCfgMap) struct{ Head bool; Tail any } {
	if (args == nil) {
		if alTruthy(alGet(cfg, "help")) {
			return struct{ Head bool; Tail any }{Head: true, Tail: cfg}
		} else if (alTruthy(alGet(cfg, "allow-priv-isa")) && (!(alTruthy(alGet(cfg, "strict-unpriv"))))) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: "--allow-priv-isa requires --strict-unpriv"}
		} else if (alTruthy(alGet(cfg, "allow-priv-isa")) && (!(alTruthy(alGet(cfg, "fs-target"))))) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: "--allow-priv-isa requires a freestanding *-none --target (x86-64-none or aarch64-none)"}
		} else if (alTruthy(alGet(cfg, "fs-target")) && (!(alTruthy(alGet(cfg, "strict-unpriv"))))) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("freestanding --target ", alStr(alGet(cfg, "target-val")), " requires --strict-unpriv")}
		} else {
			return struct{ Head bool; Tail any }{Head: true, Tail: cfg}
		}
	} else {
		a := alHead(args)
		rem := alTail(args)
		if (alEqual(a, "--help") || alEqual(a, "-h")) {
			return xavParseArgsLoop(rem, alPut(cfg, "help", true))
		} else if alEqual(a, "--verbose") {
			return xavParseArgsLoop(rem, alPut(cfg, "verbose", true))
		} else if alEqual(a, "-v") {
			return xavParseArgsLoop(rem, alPut(cfg, "verbose", true))
		} else if alEqual(a, "--strict-unpriv") {
			return xavParseArgsLoop(rem, alPut(cfg, "strict-unpriv", true))
		} else if alEqual(a, "--allow-priv-isa") {
			return xavParseArgsLoop(rem, alPut(cfg, "allow-priv-isa", true))
		} else if alEqual(a, "--arch") {
			if ((rem == nil) || (!(alEqual(alHead(rem), "x86-64") || alEqual(alHead(rem), "aarch64")))) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "invalid --arch value (expected x86-64 or aarch64)"}
			} else {
				av := alHead(rem)
				tv := alGet(cfg, "target-val")
				if (!(alGet(cfg, "arch-val") == nil)) {
					return struct{ Head bool; Tail any }{Head: nil, Tail: "duplicate --arch flag"}
				} else if ((!(tv == nil)) && (!(alEqual(av, alGet(cfg, "target-arch"))))) {
					return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("--arch ", av, " conflicts with --target ", tv)}
				} else if ((!(tv == nil)) && alTruthy(alGet(cfg, "fs-target"))) {
					return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("--arch cannot override freestanding --target ", tv)}
				} else {
					return xavParseArgsLoop(
						alTail(rem),
						alPut(alPut(alPut(cfg, "arch", av), "arch-explicit", true), "arch-val", av),
					)
				}
			}
		} else if alEqual(a, "--target") {
			tp := func() any { if pairp(rem) { return xavParseTargetTriple(alHead(rem)) }; return nil }()
			if (tp == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "invalid --target value (expected x86_64-linux, x86-64-linux, aarch64-linux, x86-64-none, or aarch64-none)"}
			} else {
				tv := alHead(rem)
				av := alGet(cfg, "arch-val")
				if (!(alGet(cfg, "target-val") == nil)) {
					return struct{ Head bool; Tail any }{Head: nil, Tail: "duplicate --target flag"}
				} else if ((!(av == nil)) && (!(alEqual(alHead(tp), av)))) {
					return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("--target ", tv, " conflicts with --arch ", av)}
				} else if ((!(av == nil)) && alTruthy(alTail(tp))) {
					return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("--arch cannot be combined with freestanding --target ", tv)}
				} else {
					return xavParseArgsLoop(
						alTail(rem),
						alPut(alPut(alPut(alPut(alPut(cfg, "arch", alHead(tp)), "arch-explicit", true), "fs-target", alTail(tp)), "target-val", tv), "target-arch", alHead(tp)),
					)
				}
			}
		} else if alEqual(a, "--check-encoder") {
			return xavParseArgsLoop(rem, alPut(cfg, "check-encoder", true))
		} else if (alEqual(a, "--self-test") || alEqual(a, "--selftest")) {
			return xavParseArgsLoop(rem, alPut(cfg, "self-test", true))
		} else if alEqual(a, "--jobs") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --jobs"}
			} else {
				sv := alHead(rem)
				jv := func() any { if (alLen(sv) == 0) { return nil }; return xavParsePosIntLoop(sv, 0, alLen(sv), 0) }()
				if ((jv == nil) || (jv < 1) || (jv > 16)) {
					return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("invalid --jobs value (expected 1..16): ", sv)}
				} else {
					return xavParseArgsLoop(alTail(rem), alPut(cfg, "jobs", jv))
				}
			}
		} else if alEqual(a, "--file") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --file"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "file", alHead(rem)))
			}
		} else if alEqual(a, "--lib-dir") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --lib-dir"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "lib-dir", alHead(rem)))
			}
		} else if alEqual(a, "--air-file") {
			if ((rem == nil) || alTruthy(alGet(cfg, "air-file"))) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "expected one --air-file <dump>"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "air-file", alHead(rem)))
			}
		} else if alEqual(a, "--verify-elf-mir") {
			if ((rem == nil) || alTruthy(alGet(cfg, "elf-mir"))) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "expected one --verify-elf-mir <elf>"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "elf-mir", alHead(rem)))
			}
		} else if alEqual(a, "--ct-check") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --ct-check"}
			} else {
				return xavParseArgsLoop(
					alTail(rem),
					alPut(cfg, "ct-specs", xavAppendFast(alGet(cfg, "ct-specs"), xavCtSplitSpecs(alHead(rem)))),
				)
			}
		} else if alEqual(a, "--ct-check-all") {
			return xavParseArgsLoop(rem, alPut(cfg, "ct-all", true))
		} else if alEqual(a, "--ct-declassify") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --ct-declassify"}
			} else {
				return xavParseArgsLoop(
					alTail(rem),
					alPut(cfg, "ct-declass", alCons(alHead(rem), alGet(cfg, "ct-declass"))),
				)
			}
		} else if alEqual(a, "--ct-level") {
			if ((rem == nil) ||
				(!(alEqual(alHead(rem), "a") || alEqual(alHead(rem), "b") || alEqual(alHead(rem), "both")))) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "invalid --ct-level value (expected a, b or both)"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "ct-level", alHead(rem)))
			}
		} else if alEqual(a, "--ct-leaf") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --ct-leaf"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "ct-leaf", alHead(rem)))
			}
		} else if alEqual(a, "--ct-leaf-hex") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --ct-leaf-hex"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "ct-leaf-hex", alHead(rem)))
			}
		} else if alEqual(a, "--leaf") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --leaf"}
			} else {
				return xavParseArgsLoop(
					alTail(rem),
					alPut(cfg, "leaves", xavAppendFast(alGet(cfg, "leaves"), []any{alHead(rem)})),
				)
			}
		} else if alEqual(a, "--compiler") {
			if (rem == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "missing value for --compiler"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "compiler", alHead(rem)))
			}
		} else if alEqual(a, "--legacy-dump") {
			return xavParseArgsLoop(rem, alPut(cfg, "legacy-dump", true))
		} else if alEqual(a, "--strict-binding") {
			return xavParseArgsLoop(rem, alPut(cfg, "strict-binding", true))
		} else if alEqual(a, "--image") {
			if ((rem == nil) || alTruthy(alGet(cfg, "image"))) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "expected one --image <exe>"}
			} else {
				return xavParseArgsLoop(alTail(rem), alPut(cfg, "image", alHead(rem)))
			}
		} else if alEqual(a, "--x64-edge-table") {
			return xavParseArgsLoop(rem, alPut(cfg, "x64-edge-table", true))
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("unknown argument: ", a)}
		}
	}
}

// Clean up the scratch directory, print timed PASS/FAIL summary, and return exit code 0 or 1.
// !caps: (!io !fs-ro !exec)
func xavFinish(td any, t0 any, okP bool, msg string) int64 {
	_rm := xavRmRf(td)
	ms := xavMsSince(t0)
	if alTruthy(okP) {
		print(alCat("IR-VERIFY PASS (", alStr(ms), " ms): ", msg))
		return 0
	} else {
		xavWriteStderr(alCat("IR-VERIFY FAIL (", alStr(ms), " ms): ", msg, "\n"))
		return 1
	}
}

// Lowercase name of the symbol `x`, or nil.
func xavSymName(x any) *string {
	if symbolp(x) {
		return stringDowncase(alStr(x))
	} else {
		panic("non-exhaustive")
	}
}

// Explicit-stack collector for module names defined and imported across nested `(module ...)` forms.
// local
func xavModNamesStk(fs any, stk any, dm map[string]bool, im []any) struct{ Head map[string]bool; Tail []any } {
	if (!pairp(fs)) {
		if (stk == nil) {
			return struct{ Head map[string]bool; Tail []any }{Head: dm, Tail: im}
		} else {
			return xavModNamesStk(alHead(stk), alTail(stk), dm, im)
		}
	} else {
		f := alHead(fs)
		rem := alTail(fs)
		h := func() any { if pairp(f) { return xavSymName(alHead(f)) }; return nil }()
		nm := func() any { if (stringp(h) && pairp(alTail(f))) { return xavSymName(nth(1, f)) }; return nil }()
		if (alEqual(h, "import") && stringp(nm)) {
			return xavModNamesStk(rem, stk, dm, alCons(nm, im))
		} else if (alEqual(h, "module") && stringp(nm)) {
			return xavModNamesStk(
				alTail(alTail(f)),
				func() any { if pairp(rem) { return alCons(rem, stk) }; return stk }(),
				alPut(dm, nm, true),
				im,
			)
		} else {
			return xavModNamesStk(rem, stk, dm, im)
		}
	}
}

// Module names the forms `fs` define and import, as (defined-set . imported-list).
func xavModNames(fs any, dm map[string]bool, im []any) struct{ Head map[string]bool; Tail []any } {
	return xavModNamesStk(fs, nil, dm, im)
}

// True when some name of `im` is missing from defined-module set `dm`.
func xavNamesMissingP(im any, dm map[string]bool) bool {
	if (im == nil) {
		return nil
	} else if alHas(dm, alHead(im)) {
		return xavNamesMissingP(alTail(im), dm)
	} else {
		return true
	}
}

// True when the source file `lp` reads and parses and imports a module that it does not define itself (modules
// defined in the same file are resolved by the compiler, so such a file is verified as is).
// !caps: (!fs-ro !try)
func xavFileImportsP(lp string) bool {
	rf := xaTry(
		func() string {
			return readFile(lp)
		},
	)
	return (vecp(rf) &&
		alEq(alAt(rf, 0), alSym("ok")) &&
		alTruthy(func() any {
			pr := xaTry(
				func() any {
					return parseLisp(alAt(rf, 1))
				},
			)
			return alAnd(
				vecp(pr),
				func() any {
					return alAnd(
						alEq(alAt(pr, 0), alSym("ok")),
						func() any {
							return func() any {
								r := xavModNames(alAt(pr, 1), map[any]any{}, nil)
								return xavNamesMissingP(alTail(r), alHead(r))
							}()
						},
					)
				},
			)
		}()))
}

// Executable `alien` CLI beside the compiler `comp`, else beside this verifier, else nil (never a CWD-relative
// binary, like every other default helper of this tool).
// !caps: (!fs-ro !exec !try)
func xavSiblingCli(comp string) *string {
	i := xavLastSlash(comp, alWrap((alLen(comp) - 1)))
	p1 := func() any {
		if (i > 0) {
			return alCat(alSub(comp, 0, i), "/alien")
		} else if (i == 0) {
			return "/alien"
		} else {
			return ""
		}
	}()
	p2 := xavDefaultPath(xavSelfDir(), "alien")
	if ((alLen(p1) > 0) && alTruthy(xavExecutableP(p1))) {
		return p1
	} else if ((alLen(p2) > 0) && alTruthy(xavExecutableP(p2))) {
		return p2
	} else {
		return nil
	}
}

// Library directory for flattening imports: --lib-dir, else the `lib` directory beside this verifier's directory (the
// repository's lib/ for build/alien-ir-verify) when it exists, else nil (modules beside the source only).
// !caps: (!fs-ro !exec !try)
func xavLibDir(cfg XaiCfgMap) *string {
	if (!(alGet(cfg, "lib-dir") == nil)) {
		return alNarrow[*string](alGet(cfg, "lib-dir"))
	} else {
		sd := xavSelfDir()
		i := func() any { if (sd == nil) { return -1 }; return xavLastSlash(sd, alWrap((alLen(sd) - 1))) }()
		p := func() any { if (i > 0) { return alCat(alSub(sd, 0, i), "/lib") }; return "" }()
		sr := func() any {
			if (alLen(p) > 0) {
				return xaTry(
					func() any {
						return sysStat(p)
					},
				)
			} else {
				return nil
			}
		}()
		st := func() any { if (vecp(sr) && alEq(alAt(sr, 0), alSym("ok"))) { return alAt(sr, 1) }; return nil }()
		if ((!(st == nil)) && alTruthy(nth(3, st))) {
			return p
		} else {
			panic("non-exhaustive")
		}
	}
}

// The configuration the --file dump steps use. The compiler resolves no module paths, so a source that imports a
// module it does not define is first flattened to one file by the `alien` CLI (`--expand-macros`, modules beside the
// source, then the library directory) under `td`; "file" then names that copy and "file-label" the original. Returns
// (ok . cfg-or-msg).
// !caps: (!fs-ro !exec !try)
func xavResolveFileCfg(cfg XaiCfgMap, td string) struct{ Head bool; Tail any } {
	lp := alGet(cfg, "file")
	if ((lp == nil) || (!alTruthy(xavFileExistsP(lp))) || (!alTruthy(xavFileImportsP(lp)))) {
		return struct{ Head bool; Tail any }{Head: true, Tail: cfg}
	} else {
		cli := xavSiblingCli(alGet(cfg, "compiler"))
		ld := xavLibDir(cfg)
		out := xavPathJoin(td, "flat_src.aln")
		if (cli == nil) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat(lp, " imports modules, but no alien CLI was found next to the compiler or this verifier")}
		} else {
			ok, msg := xavRunCmd(
	append(
		[]any{cli, "--compiler", alGet(cfg, "compiler")},
		func() any { if (ld == nil) { return nil }; return []any{"--lib-dir", ld} }(),
		[]any{"--file", lp, "--expand-macros", "--out", out},
	),
	alCat("flatten imports of ", lp),
)
			if alTruthy(ok) {
				return struct{ Head bool; Tail any }{Head: true, Tail: alPut(alPut(cfg, "file", out), "file-label", lp)}
			} else {
				return struct{ Head bool; Tail any }{Head: nil, Tail: func() any { if (ld == nil) { return alCat(msg, " (pass --lib-dir <dir> for library modules)") }; return msg }()}
			}
		}
	}
}

// The --file path to report: the original source when its flattened copy is the one verified.
func xavFileLabel(cfg XaiCfgMap) string {
	if (alGet(cfg, "file-label") == nil) {
		return alNarrow[string](alGet(cfg, "file"))
	} else {
		return alNarrow[string](alGet(cfg, "file-label"))
	}
}

// Verify a source file's AIR-H, AIR-L, and MIR in both baseline and shaken -O2 builds.
// !caps: (!io !fs-ro !exec !try)
func xavRunFileMode(cfg XaiCfgMap, td string, t0 any) int64 {
	comp := alGet(cfg, "compiler")
	lp := alGet(cfg, "file")
	lbl := xavFileLabel(cfg)
	if (!alTruthy(xavFileExistsP(lp))) {
		return xavFinish(td, t0, nil, alCat("source file not found: ", lp))
	} else {
		rtTbls := xavMakeRtTablesOpts(alGet(cfg, "strict-unpriv"))
		ok1, m1, af1, mf1, mi1 := xavVerifyLispAirRt(comp, lp, td, "file_air", nil, rtTbls)
		if (ok1 == nil) {
			return xavFinish(td, t0, nil, alCat(lbl, " (AIR): ", m1))
		} else {
			ok2, m2, af2, mf2, mi2 := xavVerifyLispAirRt(comp, lp, td, "file_m4b", true, rtTbls)
			if (ok2 == nil) {
				return xavFinish(td, t0, nil, alCat(lbl, " (AIR m4b): ", m2))
			} else {
				ok3, m3, af3, mf3, mi3 := xavVerifyLispAirO2Rt(comp, lp, td, "file_air_o2", rtTbls)
				if (ok3 == nil) {
					return xavFinish(td, t0, nil, alCat(lbl, " (AIR -O2): ", m3))
				} else {
					ok4, m4, af4, mf4, mi4 := xavVerifyLispAirM4bO2Rt(comp, lp, td, "file_air_m4b_o2", rtTbls)
					if (ok4 == nil) {
						return xavFinish(td, t0, nil, alCat(lbl, " (AIR m4b -O2): ", m4))
					} else {
						return xavFinish(
							td,
							t0,
							true,
							alCat("file=", lbl, " air(air_fns=", alStr(af1), ",mir_fns=", alStr(mf1), ",mir_insts=", alStr(mi1), ")", " air-m4b(air_fns=", alStr(af2), ",mir_fns=", alStr(mf2), ",mir_insts=", alStr(mi2), ")", " air-o2(air_fns=", alStr(af3), ",mir_fns=", alStr(mf3), ",mir_insts=", alStr(mi3), ")", " air-m4b-o2(air_fns=", alStr(af4), ",mir_fns=", alStr(mf4), ",mir_insts=", alStr(mi4), ")"),
						)
					}
				}
			}
		}
	}
}

// Source-file mode for the selected --arch, after imports are resolved (xav-resolve-file-cfg).
// !caps: (!io !fs-ro !exec !try)
func xavRunFileModes(cfg XaiCfgMap, td string, t0 any) int64 {
	rc := xavResolveFileCfg(cfg, td)
	if (!alTruthy(alHead(rc))) {
		return xavFinish(td, t0, nil, alTail(rc))
	} else if alEqual(alGet(cfg, "arch"), "aarch64") {
		return xavA64RunFileMode(alTail(rc), td, t0)
	} else {
		return xavRunFileMode(alTail(rc), td, t0)
	}
}

// Split one --ct-check value into specs: a comma at bracket depth 0 starts a new spec only when the next segment
// names a function ("fn:..."), so "f:0s,1s" stays one spec and "f:0s,1s,g:0x" yields two.
// local
func xavCtSplitSpecs(s string) XaiStrList {
	return xavCtMergeSegs(xavCtSegs(s, 0, 0, 0, nil), nil)
}

// Depth-0 comma segments of s from i (start = current segment start).
// local
func xavCtSegs(s string, i int64, start int64, depth int64, acc XaiStrList) XaiStrList {
	if (i >= alLen(s)) {
		return reverse(alCons(alSub(s, start, i), acc))
	} else if (alAt(s, i) == 91) {
		return xavCtSegs(s, alWrap((i + 1)), start, alWrap((depth + 1)), acc)
	} else if (alAt(s, i) == 93) {
		return xavCtSegs(s, alWrap((i + 1)), start, alWrap((depth - 1)), acc)
	} else if ((alAt(s, i) == 44) && (depth == 0)) {
		return xavCtSegs(s, alWrap((i + 1)), alWrap((i + 1)), depth, alCons(alSub(s, start, i), acc))
	} else {
		return xavCtSegs(s, alWrap((i + 1)), start, depth, acc)
	}
}

// Rejoin segments: a segment with ':' opens a spec, any other segment continues the open spec's index list.
// local
func xavCtMergeSegs(segs XaiStrList, acc XaiStrList) XaiStrList {
	if (segs == nil) {
		return reverse(acc)
	} else if ((acc == nil) || (stringFind(alHead(segs), ":", 0) >= 0)) {
		return xavCtMergeSegs(alTail(segs), alCons(alHead(segs), acc))
	} else {
		return xavCtMergeSegs(alTail(segs), alCons(alCat(alHead(acc), ",", alHead(segs)), alTail(acc)))
	}
}

// Name defined by a trimmed source line "(def name ..." / "(def- name ..." (non-generic headers), else nil.
// local
func xavCtDefName(ln string) any {
	k := func() any {
		if alTruthy(xavStrStartsWithP(ln, "(def ")) {
			return 5
		} else if alTruthy(xavStrStartsWithP(ln, "(def- ")) {
			return 6
		} else {
			return -1
		}
	}()
	if ((k < 0) || (k >= alLen(ln)) || (alAt(ln, k) == 40)) {
		return nil
	} else {
		e := xavCtTokEnd(ln, k)
		if (e > k) {
			return alSub(ln, k, e)
		} else {
			return nil
		}
	}
}

// End of the symbol token of s starting at i (stops at whitespace or a paren).
// local
func xavCtTokEnd(s string, i int64) int64 {
	if ((i >= alLen(s)) || alTruthy(xavIsWs(alAt(s, i))) || (alAt(s, i) == 40) || (alAt(s, i) == 41)) {
		return i
	} else {
		return xavCtTokEnd(s, alWrap((i + 1)))
	}
}

// Scan source lines for ';; ct-check: <indices>' and ';; ct-declassify' docblock lines and attach them to the def that
// follows: (values specs declassified-names orphan-line). An annotation whose docblock does not end at a
// "(def name" / "(def- name" header is an orphan (orphan-line = its 1-based line, else 0), so it fails closed; an
// empty or duplicate ';; ct-check:' line returns -line. ';; ct-declassify' must match exactly; at = newest annotation line.
// local
func xavCtAnnots(lines XaiStrList, no int64, at int64, pend string, dc bool, specs XaiStrList, decl XaiStrList, orph int64) (any, any, any) {
	openP := alOr(dc, func() any { return (alLen(pend) > 0) })
	if (lines == nil) {
		return reverse(specs), decl, func() any { if ((orph == 0) && alTruthy(openP)) { return at }; return orph }()
	} else {
		ln := xavTrim(alHead(lines))
		n1 := alWrap((no + 1))
		if alTruthy(xavStrStartsWithP(ln, ";; ct-check:")) {
			p := xavTrim(alSub(ln, 12, alLen(ln)))
			if ((alLen(p) == 0) || (alLen(pend) > 0)) {
				return nil, nil, alWrap((0 - n1))
			} else {
				return xavCtAnnots(alTail(lines), n1, n1, p, dc, specs, decl, orph)
			}
		} else if alEqual(ln, ";; ct-declassify") {
			return xavCtAnnots(alTail(lines), n1, n1, pend, true, specs, decl, orph)
		} else if alTruthy(xavStrStartsWithP(ln, ";")) {
			return xavCtAnnots(alTail(lines), n1, at, pend, dc, specs, decl, orph)
		} else {
			nm := xavCtDefName(ln)
			return xavCtAnnots(
				alTail(lines),
				n1,
				0,
				"",
				nil,
				func() any { if (stringp(nm) && (alLen(pend) > 0)) { return alCons(alCat(nm, ":", pend), specs) }; return specs }(),
				func() any { if (stringp(nm) && alTruthy(dc)) { return alCons(nm, decl) }; return decl }(),
				func() any { if ((orph == 0) && (nm == nil) && alTruthy(openP)) { return at }; return orph }(),
			)
		}
	}
}

// Add the --ct-check-all source annotations of --file to the spec and declassify lists: (pair ok-p cfg-or-error).
// local
// !caps: (!fs-ro !try)
func xavCtAddAnnots(cfg XaiCfgMap) struct{ Head bool; Tail any } {
	f := alGet(cfg, "file")
	if (!(alTruthy(alGet(cfg, "ct-all")))) {
		return struct{ Head bool; Tail any }{Head: true, Tail: cfg}
	} else if ((f == nil) || (!alTruthy(xavFileExistsP(f)))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: "--ct-check-all requires an existing --file <aln>"}
	} else {
		rf := xaTry(
			func() string {
				return readFile(f)
			},
		)
		if (!(vecp(rf) && alEq(alAt(rf, 0), alSym("ok")))) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("--ct-check-all: cannot read ", f, ": ", alStr(func() any { if vecp(rf) { return alAt(rf, 1) }; return rf }()))}
		} else {
			specs, decl, orph := xavCtAnnots(xavSplitLines(alAt(rf, 1)), 0, 0, "", nil, nil, nil, 0)
			if (orph < 0) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("--ct-check-all: ", f, ":", alStr(alWrap((0 - orph))), ": empty ';; ct-check:' annotation or a second ", "';; ct-check:' line in the same docblock (put every spec on one line: ';; ct-check: 0s,1s')")}
			} else if (orph > 0) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("--ct-check-all: ", f, ":", alStr(orph), ": ct-check / ct-declassify annotation is not attached to a ", "(def name ...) or (def- name ...) header (the docblock must end directly above it)")}
			} else if (specs == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("--ct-check-all: no ';; ct-check: <i,j,...>' docblock annotations in ", f)}
			} else {
				return struct{ Head bool; Tail any }{Head: true, Tail: alPut(alPut(cfg, "ct-specs", xavAppendFast(alGet(cfg, "ct-specs"), specs)), "ct-declass", xavAppendFast(decl, alGet(cfg, "ct-declass")))}
			}
		}
	}
}

// Final CI verdict line over all reports: "CT-CHECK SUMMARY PASS|FAIL: ..." naming the ISA, -O levels and CT levels.
// local
// !caps: !io
func xavCtSummary(r struct{ Head int64; Tail int64 }, isa string, opts string, lvl string) int64 {
	n := alWrap((r.Head + r.Tail))
	lv := func() any {
		if alEqual(lvl, "a") {
			return "Level A AIR-L"
		} else if alEqual(lvl, "b") {
			return "Level B post-RA MIR"
		} else {
			return "Level A AIR-L + Level B post-RA MIR"
		}
	}()
	print(alCat("CT-CHECK SUMMARY ", func() any { if (r.Tail == 0) { return "PASS" }; return "FAIL" }(), ": ", alStr(r.Head), " of ", alStr(n), " checks passed, ", alStr(r.Tail), " failed (isa=", isa, ", ", opts, ", ", lv, ")"))
	if (r.Tail == 0) {
		return 0
	} else {
		return 1
	}
}

// Constant-time taint mode: check every --ct-check spec (and --ct-check-all annotation) against --air-file, or against
// the -O1 and -O2 dumps of --file produced by the compiler; prints a summary and exits 0 only when every check passes.
// !caps: (!io !fs-ro !exec !try)
func xavRunCtMode(cfg0 XaiCfgMap, t0 any) int64 {
	ar := xavCtAddAnnots(cfg0)
	if (alHead(ar) == nil) {
		return xavErr(alTail(ar))
	} else {
		cfg := alTail(ar)
		specs := alGet(cfg, "ct-specs")
		lvl := alGet(cfg, "ct-level")
		dc := alGet(cfg, "ct-declass")
		isa := func() any { if alEqual(alGet(cfg, "arch"), "aarch64") { return "aarch64" }; return "x86-64" }()
		if (!(alGet(cfg, "air-file") == nil)) {
			return xavCtSummary(
				xcbRunDump(alGet(cfg, "air-file"), specs, "dump", lvl, dc, xavMakeRtTables()),
				"from dump",
				"dump",
				lvl,
			)
		} else if (alGet(cfg, "file") == nil) {
			return xavErr("--ct-check requires --file <aln> or --air-file <dump>")
		} else if (!(alTruthy(xavFileExistsP(alGet(cfg, "file"))))) {
			return xavErr(alCat("source file not found: ", alGet(cfg, "file")))
		} else if (!(alTruthy(xavFileExistsP(alGet(cfg, "compiler"))))) {
			return xavErr(alCat("compiler not found: ", alGet(cfg, "compiler")))
		} else {
			tdRes := xavMktempDir()
			if (alHead(tdRes) == nil) {
				return xavErr(alTail(tdRes))
			} else {
				rc := xavResolveFileCfg(cfg, alTail(tdRes))
				r := func() any {
					if alTruthy(alHead(rc)) {
						return xcbRunFile(
							alGet(cfg, "compiler"),
							alGet(alTail(rc), "file"),
							alTail(tdRes),
							specs,
							lvl,
							dc,
							alEqual(isa, "aarch64"),
						)
					} else {
						return nil
					}
				}()
				xavRmRf(alTail(tdRes))
				if alTruthy(alHead(rc)) {
					return xavCtSummary(r, isa, "-O1 and -O2", lvl)
				} else {
					return xavErr(alTail(rc))
				}
			}
		}
	}
}

// Dispatch binary binding before the dump-only and CT modes so it cannot accidentally report their PASS.
// local
// !caps: (!io !fs !exec !try)
func xavRunElfMirMode(cfg XaiCfgMap, t0 any) int64 {
	elf := alGet(cfg, "elf-mir")
	mir := alGet(cfg, "air-file")
	comp := alGet(cfg, "compiler")
	if ((mir == nil) ||
		(!(alEqual(alGet(cfg, "arch"), "x86-64"))) ||
		alTruthy(alGet(cfg, "file")) ||
		alTruthy(alGet(cfg, "check-encoder")) ||
		alTruthy(alGet(cfg, "self-test")) ||
		alTruthy(alGet(cfg, "ct-leaf")) ||
		alTruthy(alGet(cfg, "ct-leaf-hex")) ||
		alTruthy(alGet(cfg, "ct-specs")) ||
		alTruthy(alGet(cfg, "ct-all"))) {
		return xavErr("--verify-elf-mir requires --air-file <x86-64 MIR dump> and no other verifier mode")
	} else if (!alTruthy(xavFileExistsP(elf))) {
		return xavErr(alCat("ELF file not found: ", elf))
	} else if (!alTruthy(xavFileExistsP(mir))) {
		return xavErr(alCat("MIR dump not found: ", mir))
	} else if (!alTruthy(xavExecutableP(comp))) {
		return xavErr(alCat("encoder compiler not executable: ", comp))
	} else {
		td := xavMktempDir()
		if (!alTruthy(alHead(td))) {
			return xavErr(alTail(td))
		} else {
			err := xavElfBindFiles(elf, mir, comp, alTail(td))
			return xavFinish(
				alTail(td),
				t0,
				alEqual(err, ""),
				func() any { if alEqual(err, "") { return "packed ELF text and jump-table bytes match verified MIR" }; return err }(),
			)
		}
	}
}

// `--x64-edge-table`: print the x86-64 lowering edge table and every runtime name it accounts for as S-expressions
// (read by tests/compiler/w13_x64_edge_table_test.aln), passing only when every row is well formed; with
// `--image <exe>` also print the linked-image layout (xav-elf-image-layout) and require a supported one.
// local
// !caps: (!io !fs-ro !exec !try)
func xavRunX64EdgeTableMode(cfg XaiCfgMap, t0 any) int64 {
	rows := xavX64LowerEdges()
	err0 := xavX64LowerEdgesErr(rows)
	img := alGet(cfg, "image")
	uerr := func() any { if (alEqual(err0, "") && (img == nil)) { return xavFpreDecoderUnitTests() }; return "" }()
	imgRf := func() any {
		if ((img == nil) || (!alTruthy(xavFileExistsP(img)))) {
			return nil
		} else {
			return xaTry(
				func() string {
					return readFile(img)
				},
			)
		}
	}()
	lay := func() any { if (vecp(imgRf) && alEq(alAt(imgRf, 0), alSym("ok"))) { return xavElfImageLayout(alAt(imgRf, 1)) }; return nil }()
	err := func() any {
		if (!(alEqual(err0, ""))) {
			return err0
		} else if (!(alEqual(uerr, ""))) {
			return uerr
		} else if ((!(img == nil)) && ((lay == nil) || (alAt(lay, 0) == 0))) {
			return alCat("unsupported linked image layout: ", img)
		} else {
			return ""
		}
	}()
	print(
		formatSexp(
			[]any{
				alSym("x64-lower-edges"),
				alCons(alSym("rows"), rows),
				alCons(alSym("names"), xavX64LowerEdgeNames(rows, nil)),
			},
		),
	)
	if (lay == nil) {
		_ = nil
	} else {
		print(
			formatSexp(
				[]any{
					alSym("image-layout"),
					alAt(lay, 0),
					alAt(lay, 1),
					alAt(lay, 2),
					alAt(lay, 3),
					alAt(lay, 4),
				},
			),
		)
	}
	return xavFinish(
		nil,
		t0,
		alEqual(err, ""),
		func() any { if alEqual(err, "") { return alCat("x64-edge-table rows=", alStr(xavListLen(rows))) }; return err }(),
	)
}

// `--air-file <dump> --image <exe>`: verify a linked x86-64 ELF against its `(rt-air-v1 ...)` MIR dump.
// local
// !caps: (!io !fs !exec !try)
func xavRunImageMode(cfg XaiCfgMap, t0 any) int64 {
	img := alGet(cfg, "image")
	ap := alGet(cfg, "air-file")
	comp := alGet(cfg, "compiler")
	if (ap == nil) {
		return xavErr("--image requires --air-file <dump> or --x64-edge-table")
	} else if (!alTruthy(xavFileExistsP(img))) {
		return xavErr(alCat("ELF image not found: ", img))
	} else if (!alTruthy(xavFileExistsP(ap))) {
		return xavErr(alCat("MIR dump not found: ", ap))
	} else if (!alTruthy(xavExecutableP(comp))) {
		return xavErr(alCat("encoder compiler not executable: ", comp))
	} else {
		td := xavMktempDir()
		if (!alTruthy(alHead(td))) {
			return xavErr(alTail(td))
		} else {
			err := xavFpreVerifyImageFiles(img, ap, comp, alTail(td))
			return xavFinish(
				alTail(td),
				t0,
				alEqual(err, ""),
				func() any { if alEqual(err, "") { return alCat("linked image verified: ", img) }; return err }(),
			)
		}
	}
}

// Decode a dump root form once into `(isa . kind)` (`("x86-64" . "mir")`, `("aarch64" . "mir")`, `("any" . "air")`), or nil.
func xavDumpRootIsaKind(form any) *struct{ Head string; Tail string } {
	if (!pairp(form)) {
		return nil
	} else {
		id := xavAirId(alHead(form))
		if (alEqual(id, "xa-air-mir-dump") || alEqual(id, "xa-air-mir-dump-v2")) {
			return alCons("x86-64", "mir")
		} else if (alEqual(id, "xa-air-a64-mir-dump-v2") || alEqual(id, "xa-air-a64-mir-dump")) {
			return alCons("aarch64", "mir")
		} else if alEqual(id, "air-module") {
			return alCons("any", "air")
		} else {
			return nil
		}
	}
}

// Verify one parsed dump form with format-preserving `(isa, kind)` binding when `req-arch` is non-nil (`fs-target-p` enforces MIR root).
func xavVerifyDumpFormBoundRt(form any, rtTbls []any, reqArch any, fsTargetP bool) (bool, string, int64, int64, int64) {
	rk := xavDumpRootIsaKind(form)
	if ((!(reqArch == nil)) && alTruthy(fsTargetP) && ((rk == nil) || (!(alEqual(alTail(rk), "mir"))))) {
		return nil, alCat("freestanding target ", alStr(reqArch), " requires a MIR dump (got ", func() any { if (rk == nil) { return func() any { if pairp(form) { return alStr(alHead(form)) }; return "non-list" }() }; return alTail(rk) }(), ")"), 0, 0, 0
	} else if ((!(reqArch == nil)) &&
		(!(rk == nil)) &&
		(!(alEqual(alHead(rk), "any"))) &&
		(!(alEqual(alHead(rk), reqArch)))) {
		return nil, alCat("dump root ISA ", alHead(rk), " does not match requested target/arch ", alStr(reqArch)), 0, 0, 0
	} else if ((!(reqArch == nil)) &&
		alTruthy(fsTargetP) &&
		(!(rk == nil)) &&
		alEqual(alTail(rk), "mir") &&
		(xavListLen(form) >= 5) &&
		(nth(4, form) == nil)) {
		return nil, alCat("freestanding target ", alStr(reqArch), " requires MIR functions in dump"), 0, 0, 0
	} else if ((!(rk == nil)) && alEqual(alHead(rk), "aarch64")) {
		return xavA64VerifyFormRt(form, rtTbls)
	} else {
		return xavVerifyAirFormRt(form, rtTbls)
	}
}

// Read, parse once, and verify an `--air-file` dump with optional explicit ISA / freestanding MIR-root binding.
// !caps: (!fs-ro !try)
func xavVerifyAirFileBoundRt(airPath string, rtTbls []any, reqArch any, fsTargetP bool) (bool, string, int64, int64, int64) {
	if (!alTruthy(xavFileExistsP(airPath))) {
		return nil, alCat("AIR file not found: ", airPath), 0, 0, 0
	} else {
		rf := xaTry(
			func() string {
				return readFile(airPath)
			},
		)
		if (!(vecp(rf) && alEq(alAt(rf, 0), alSym("ok")))) {
			return nil, alCat("AIR read error in ", airPath, ": ", alStr(alAt(rf, 1))), 0, 0, 0
		} else {
			pr := tryParseLisp(alAt(rf, 1))
			if (!(vecp(pr) && alEq(alAt(pr, 0), alSym("ok")))) {
				return nil, alCat("AIR parse error in ", airPath, ": ", alStr(alAt(pr, 1))), 0, 0, 0
			} else {
				forms := alAt(pr, 1)
				if (forms == nil) {
					return nil, alCat("empty AIR file: ", airPath), 0, 0, 0
				} else if (!(alTail(forms) == nil)) {
					return nil, alCat("unexpected top-level forms after the AIR dump in ", airPath), 0, 0, 0
				} else {
					return xavVerifyDumpFormBoundRt(alHead(forms), rtTbls, reqArch, fsTargetP)
				}
			}
		}
	}
}

// Build a D-deep nested `(module mN ...)` form in O(1) stack for `xav-mod-names` regression testing.
// local
func xavNestModForm(n int64, inner any) any {
	if (n <= 0) {
		return inner
	} else {
		return xavNestModForm(alWrap((n - 1)), []any{alSym("module"), alSym(alCat("m", alStr(n))), inner})
	}
}

// Verify explicit-stack O(N) `xav-mod-names` on 2000-deep nested modules and missing-import detection.
// local
func xavCliHardeningOkP() bool {
	fOk := []any{xavNestModForm(2000, []any{alSym("import"), alSym("m1")})}
	rOk := xavModNames(fOk, map[any]any{}, nil)
	fMiss := []any{xavNestModForm(2000, []any{alSym("import"), alSym("ext_mod")})}
	rMiss := xavModNames(fMiss, map[any]any{}, nil)
	return ((!(alTruthy(xavNamesMissingP(alTail(rOk), alHead(rOk))))) &&
		alTruthy(xavNamesMissingP(alTail(rMiss), alHead(rMiss))))
}

// Exported CLI entrypoint dispatching dump, binary binding, source and self-test modes.
// !caps: (!io !fs !exec !actors !try)
func xaCliMain() any {
	t0 := sysTimeNs()
	pres := xavParseArgsLoop(alTail(sysArgv()), xavDefaultCfg())
	if (alHead(pres) == nil) {
		return xavErr(alTail(pres))
	} else {
		cfg := xavFillDefaults(alTail(pres))
		if alTruthy(alGet(cfg, "help")) {
			return xavPrintHelp()
		} else if (alTruthy(alGet(cfg, "x64-edge-table")) &&
			(alTruthy(alGet(cfg, "air-file")) ||
				alTruthy(alGet(cfg, "elf-mir")) ||
				alTruthy(alGet(cfg, "file")))) {
			return xavErr("--x64-edge-table cannot verify a MIR dump or Alien source")
		} else if alTruthy(alGet(cfg, "x64-edge-table")) {
			return xavRunX64EdgeTableMode(cfg, t0)
		} else if alTruthy(alGet(cfg, "image")) {
			return xavRunImageMode(cfg, t0)
		} else if alTruthy(alGet(cfg, "elf-mir")) {
			return xavRunElfMirMode(cfg, t0)
		} else if (!(alGet(cfg, "ct-leaf") == nil)) {
			if (!(alTruthy(xavFileExistsP(alGet(cfg, "ct-leaf"))))) {
				return xavErr(alCat("ELF file not found: ", alGet(cfg, "ct-leaf")))
			} else {
				return xavFinish(
					nil,
					t0,
					xclRunElf(alGet(cfg, "ct-leaf"), alGet(cfg, "leaves")),
					alCat("ct-leaf ", alGet(cfg, "ct-leaf")),
				)
			}
		} else if (!(alGet(cfg, "ct-leaf-hex") == nil)) {
			return xavFinish(
				nil,
				t0,
				xclRunHex(
					alGet(cfg, "ct-leaf-hex"),
					alGet(cfg, "arch"),
					func() any { if (alGet(cfg, "leaves") == nil) { return nil }; return alHead(alGet(cfg, "leaves")) }(),
				),
				"ct-leaf-hex",
			)
		} else if (alTruthy(alGet(cfg, "ct-all")) || (!(alGet(cfg, "ct-specs") == nil))) {
			return xavRunCtMode(cfg, t0)
		} else if (!(alGet(cfg, "air-file") == nil)) {
			ap := alGet(cfg, "air-file")
			rt0 := xavMakeRtTablesOpts(alGet(cfg, "strict-unpriv"))
			rt1 := func() any { if alTruthy(alGet(cfg, "allow-priv-isa")) { return xavRtWithAllowPrivIsa(rt0) }; return rt0 }()
			rt2 := func() any { if alTruthy(alGet(cfg, "legacy-dump")) { return xavA64CspLegacyTbls(rt1) }; return rt1 }()
			rtTbls := func() any { if alTruthy(alGet(cfg, "strict-binding")) { return xavA64CspStrictTbls(rt2) }; return rt2 }()
			reqArch := func() any { if alTruthy(alGet(cfg, "arch-explicit")) { return alGet(cfg, "arch") }; return nil }()
			fsP := (!(alGet(cfg, "fs-target") == nil))
			ok, msg, af, mf, mi := xavVerifyAirFileBoundRt(ap, rtTbls, reqArch, fsP)
			if alTruthy(ok) {
				return xavFinish(
					nil,
					t0,
					true,
					alCat("air-file=", ap, " air_fns=", alStr(af), " mir_fns=", alStr(mf), " mir_insts=", alStr(mi)),
				)
			} else {
				return xavFinish(nil, t0, nil, alCat(ap, ": ", msg))
			}
		} else if (alTruthy(alGet(cfg, "self-test")) ||
			alTruthy(alGet(cfg, "check-encoder")) ||
			(!(alGet(cfg, "file") == nil))) {
			comp := alGet(cfg, "compiler")
			if (!alTruthy(xavFileExistsP(comp))) {
				return xavErr(alCat("compiler not found: ", comp))
			} else {
				tdRes := xavMktempDir()
				if (alHead(tdRes) == nil) {
					return xavErr(alTail(tdRes))
				} else {
					td := alTail(tdRes)
					if alTruthy(alGet(cfg, "self-test")) {
						if (!alTruthy(xavCliHardeningOkP())) {
							return xavFinish(td, t0, nil, "xav-mod-names deep module regression check failed")
						} else {
							ok, msg := xavRunSelfTest(comp, td, alGet(cfg, "verbose"), alGet(cfg, "jobs"))
							return xavFinish(td, t0, ok, msg)
						}
					} else if alTruthy(alGet(cfg, "check-encoder")) {
						ok, msg := xavRunCheckEncoder(comp, td)
						return xavFinish(td, t0, ok, msg)
					} else {
						return xavRunFileModes(cfg, td, t0)
					}
				}
			}
		} else {
			xavPrintHelp()
			return 1
		}
	}
}

