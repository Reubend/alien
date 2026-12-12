// [Alien pure view (go) | 41 fns, 0 structs | 18 effectful]
// effects: sys-exec=3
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// Consume a repeatable non-empty string flag (--quoted-def, --source), rejecting control chars.
func xacTakeRepStr(flag string, rest XacStrlist, opts XacOpts, key string) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag))
	} else {
		val := alHead(rest)
		if ((alLen(val) == 0) || alTruthy(xacHasBadPathCtrlP(val))) {
			return alCons(nil, alCat("invalid ", flag, " value (empty or contains control characters)"))
		} else {
			return xacParseArgsLoop(alTail(rest), alPut(opts, key, alCons(val, alMapGetOr(opts, key, nil))))
		}
	}
}

// Print freestanding Typed Alien-S compilation and --lean --alien-s passthrough CLI flags.
// !caps: !io
func xacPrintHelpFreestanding() int64 {
	print("")
	print("Freestanding Typed Alien-S (--target x86-64-none / aarch64-none) & --lean --alien-s:")
	print("  --alien-s                 Explicit Typed Alien-S mode (implied on *-none; selects Alien-S in --lean)")
	print("  --quoted-def <d1,d2,...>  Extract Typed Alien-S forms from 0-arg quoted defs in --file (repeatable)")
	print("  --out-bin <path>          Emit flat position-independent machine code bytes")
	print("  --emit-symmap <path>      Emit deterministic symbol/layout/reloc/SHA-256 manifest (.json for JSON)")
	print("  --emit-mir <path>         Emit canonical post-RA MIR dump")
	print("  --base-addr <addr>        Page-aligned virtual load address for --out-elf (decimal or 0x-hex)")
	print("  --phys-addr <addr>        Page-aligned physical load address for --out-elf (required for high-half VA)")
	print("  --entry <leaf>            Entry leaf name for --out-elf e_entry (default: first leaf)")
	print("  --section <name>          Executable section name for --out-obj (default: .text)")
	print("  --sym-prefix <pfx>        Optional symbol prefix for emitted ELF/C/symmap leaf names")
	print("  --leaf-align <1|4|16|32|64> Per-leaf alignment in bytes (default: 32; 1 rejected on aarch64-none)")
	print("  --trap-mode <inline|extern|sym:NAME> Bounds-trap lowering (default: inline; extern/sym: --out-obj only)")
	print("  --allow-priv-isa          Permit target-matching privileged ISA intrinsics (off by default)")
	print("  --allow-fp-simd           Permit hardware popcnt in non-ISR leaves (off by default)")
	print("  --ir-verify-bin <path>    Path to native alien-ir-verify binary for --verify-ir")
	print("  --source <file[:d1,...]>  Repeatable multi-source input for --lean --alien-s (excludes --file)")
	print("  --standalone-leaves       Allow standalone runtime-leaf quoted defs in --lean --alien-s")
	print("  --roots <a,b,...>         Extract only listed roots and transitive callees in --lean --alien-s")
	print("  --emit-prelude            Emit versioned Init-only AlienSModel.lean prelude in --lean --alien-s")
	print("  --import-prelude          Import shared prelude module in --lean --alien-s")
	print("  --prelude-module <Mod>    Override imported prelude module name (requires --import-prelude)")
	print("  --mmio-model <trace|ram>  MMIO semantics for --lean --alien-s (default: trace)")
	print("  --isa-oracle <x86-64|aarch64> Target-gated privileged ISA oracle for --lean --alien-s")
	print("  --model-unchecked-as-checked Model at-unchecked as checked loads in --lean --alien-s")
	print("  --check                   Drift-check extracted Lean output against --out in --lean --alien-s")
	print("  --verify-lean             Run Lean elaboration check on extracted output in --lean --alien-s")
	print("  --lean-exe <path>         Path to lean executable forwarded as alien-lean --lean <path>")
	return 0
}

// Map any internal CLI options key back to its user-facing flag spelling for fail-closed diagnostics.
func xacFsFlagName(opts XacOpts, k string) string {
	if alEqual(k, "bin") {
		return "--out-elf"
	} else if alEqual(k, "manifest") {
		return "--aln-manifest"
	} else if alEqual(k, "o2") {
		return "-O2"
	} else if alEqual(k, "o1-set") {
		return "-O1"
	} else if alEqual(k, "debug-info") {
		return "-g"
	} else if alEqual(k, "warn-mask") {
		return "--warn"
	} else if alEqual(k, "warn-error") {
		return "-Werror"
	} else if alEqual(k, "runtime-set") {
		return "--runtime"
	} else if alEqual(k, "quoted-defs-rev") {
		return "--quoted-def"
	} else if alEqual(k, "sources-rev") {
		return "--source"
	} else if alEqual(k, "debug-prefix-map-rev") {
		return "--debug-prefix-map"
	} else if alEqual(k, "target-set") {
		return "--target"
	} else if alEqual(k, "freestanding") {
		return "--freestanding"
	} else {
		return xacFlagForKey(opts, k)
	}
}

// Strict positive allowlist of CLI option keys permitted on freestanding (*-none) compile targets.
func xacFsAllowedKeyP(k string) bool {
	return (alEqual(k, "target") ||
		alEqual(k, "target-set") ||
		alEqual(k, "alien-s") ||
		alEqual(k, "file") ||
		alEqual(k, "orig-file") ||
		alEqual(k, "quoted-defs-rev") ||
		alEqual(k, "o1-set") ||
		alEqual(k, "o2") ||
		alEqual(k, "caps") ||
		alEqual(k, "compiler") ||
		alEqual(k, "ir-verify-bin") ||
		alEqual(k, "json") ||
		alEqual(k, "out-obj") ||
		alEqual(k, "bin") ||
		alEqual(k, "out-bin") ||
		alEqual(k, "emit-header") ||
		alEqual(k, "emit-symmap") ||
		alEqual(k, "emit-mir") ||
		alEqual(k, "base-addr") ||
		alEqual(k, "phys-addr") ||
		alEqual(k, "entry") ||
		alEqual(k, "section") ||
		alEqual(k, "sym-prefix") ||
		alEqual(k, "leaf-align") ||
		alEqual(k, "trap-mode") ||
		alEqual(k, "allow-priv-isa") ||
		alEqual(k, "allow-fp-simd") ||
		alEqual(k, "verify-ir"))
}

// Find the first active option key from keys and return its user-facing flag spelling, or nil.
// local
func xacFirstActiveKey(opts XacOpts, keys XacStrlist) any {
	if (keys == nil) {
		return nil
	} else if (!(alGet(opts, alHead(keys)) == nil)) {
		return xacFsFlagName(opts, alHead(keys))
	} else {
		return xacFirstActiveKey(opts, alTail(keys))
	}
}

// Reject freestanding-only or --lean --alien-s-only flags when invoked on a hosted target/mode.
func xacHostedFsFlagErr(opts XacOpts) any {
	fsF := xacFirstActiveKey(
		opts,
		[]any{
			"out-bin",
			"emit-symmap",
			"emit-mir",
			"base-addr",
			"phys-addr",
			"entry",
			"section",
			"sym-prefix",
			"leaf-align",
			"trap-mode",
			"allow-priv-isa",
			"allow-fp-simd",
			"ir-verify-bin",
		},
	)
	lnF := xacFirstActiveKey(
		opts,
		[]any{
			"sources-rev",
			"standalone-leaves",
			"roots",
			"emit-prelude",
			"import-prelude",
			"prelude-module",
			"mmio-model",
			"isa-oracle",
			"model-unchecked-as-checked",
			"check",
			"verify-lean",
			"lean-exe",
		},
	)
	if (!(fsF == nil)) {
		return alCons("cli", alCat(fsF, " is only valid with freestanding targets (--target x86-64-none or --target aarch64-none)"))
	} else if alTruthy(alGet(opts, "alien-s")) {
		return alCons("cli", "--alien-s requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s")
	} else if (!(alGet(opts, "quoted-defs-rev") == nil)) {
		return alCons("cli", "--quoted-def requires a freestanding target (--target x86-64-none / aarch64-none) or --lean --alien-s")
	} else if (!(lnF == nil)) {
		return alCons("cli", alCat(lnF, " requires --lean --alien-s"))
	} else {
		return nil
	}
}

// Validate --leaf-align (1|4|16|32|64; 1 forbidden on aarch64-none).
// local
func xacFsLeafAlignErr(opts XacOpts) any {
	la := alGet(opts, "leaf-align")
	tgt := xacTargetName(opts)
	if (la == nil) {
		return nil
	} else if (alEqual(la, "1") && alEqual(tgt, "aarch64-none")) {
		return "--leaf-align 1 is not supported on aarch64-none (minimum alignment is 4)"
	} else if (alEqual(la, "1") ||
		alEqual(la, "4") ||
		alEqual(la, "16") ||
		alEqual(la, "32") ||
		alEqual(la, "64")) {
		return nil
	} else {
		return alCat("invalid --leaf-align value: ", la, " (expected 1, 4, 16, 32, or 64)")
	}
}

// Validate --trap-mode (inline, extern, or sym:<NAME>; extern/sym: allowed only with --out-obj).
// local
func xacFsTrapModeErr(opts XacOpts) any {
	tm := alGet(opts, "trap-mode")
	if ((tm == nil) || alEqual(tm, "inline")) {
		return nil
	} else if (alEqual(tm, "extern") ||
		(alTruthy(xacStartsWithP(tm, "sym:")) && (alLen(tm) > 4) && (!alTruthy(xacHasBadPathCtrlP(tm))))) {
		if (alGet(opts, "out-obj") == nil) {
			return alCat("--trap-mode ", tm, " requires --out-obj")
		} else if ((!(alGet(opts, "bin") == nil)) || (!(alGet(opts, "out-bin") == nil))) {
			return alCat("--trap-mode ", tm, " cannot be combined with --out-elf or --out-bin")
		} else {
			return nil
		}
	} else {
		return alCat("invalid --trap-mode value: ", tm, " (expected inline, extern, or sym:<NAME>)")
	}
}

// Validate a list of non-empty control-char-free string option keys, returning the first error or nil.
// local
func xacFsCheckStrOpts(opts XacOpts, keys XacStrlist) any {
	if (keys == nil) {
		return nil
	} else {
		k := alHead(keys)
		v := alGet(opts, k)
		if ((!(v == nil)) && ((alLen(v) == 0) || alTruthy(xacHasBadPathCtrlP(v)))) {
			return alCat("invalid ", xacFsFlagName(opts, k), " value (empty or contains control characters)")
		} else {
			return xacFsCheckStrOpts(opts, alTail(keys))
		}
	}
}

// Validate all freestanding compile options against the Section 2.2 positive allowlist and flag dependencies.
func xacFsValidateOpts(opts XacOpts) any {
	tgt := xacTargetName(opts)
	badk := xacFindBadOptKey(mapKeys(opts), opts, xacFsAllowedKeyP)
	caps := alGet(opts, "caps")
	hasPrimary := ((!(alGet(opts, "out-obj") == nil)) ||
		(!(alGet(opts, "bin") == nil)) ||
		(!(alGet(opts, "out-bin") == nil)))
	serr := xacFsCheckStrOpts(opts, []any{"base-addr", "phys-addr", "entry", "section"})
	if (!(badk == nil)) {
		return alCat("freestanding target ", tgt, " does not support ", xacFsFlagName(opts, badk))
	} else if ((!(caps == nil)) && (!(alEqual(caps, "none")))) {
		return alCat("freestanding target ", tgt, " only supports --caps none (got --caps ", caps, ")")
	} else if (alGet(opts, "file") == nil) {
		return "freestanding compilation requires --file <path>"
	} else if ((alLen(alGet(opts, "file")) == 0) || alTruthy(xacHasBadPathCtrlP(alGet(opts, "file")))) {
		return "invalid --file path"
	} else if (!alTruthy(hasPrimary)) {
		return "freestanding compilation requires at least one primary output (--out-obj, --out-elf, or --out-bin)"
	} else if ((!(alGet(opts, "base-addr") == nil)) && (alGet(opts, "bin") == nil)) {
		return "--base-addr requires --out-elf"
	} else if ((!(alGet(opts, "phys-addr") == nil)) && (alGet(opts, "bin") == nil)) {
		return "--phys-addr requires --out-elf"
	} else if ((!(alGet(opts, "entry") == nil)) && (alGet(opts, "bin") == nil)) {
		return "--entry requires --out-elf"
	} else if ((!(alGet(opts, "section") == nil)) && (alGet(opts, "out-obj") == nil)) {
		return "--section requires --out-obj"
	} else if ((!(alGet(opts, "ir-verify-bin") == nil)) && (!(alTruthy(alGet(opts, "verify-ir"))))) {
		return "--ir-verify-bin requires --verify-ir"
	} else if (!(xacFsLeafAlignErr(opts) == nil)) {
		return xacFsLeafAlignErr(opts)
	} else if (!(xacFsTrapModeErr(opts) == nil)) {
		return xacFsTrapModeErr(opts)
	} else if (!(serr == nil)) {
		return serr
	} else if ((!(alGet(opts, "sym-prefix") == nil)) &&
		alTruthy(xacHasBadPathCtrlP(alGet(opts, "sym-prefix")))) {
		return "invalid --sym-prefix value (contains control characters)"
	} else {
		return nil
	}
}

// Extract the final filename component of a POSIX path.
// local
func xacFsBasename(path string) string {
	n := alLen(path)
	idx := func() any { if (n > 0) { return xacLastSlash(path, alWrap((n - 1))) }; return -1 }()
	if (idx < 0) {
		return path
	} else {
		return alSub(path, alWrap((idx + 1)), n)
	}
}

// Collect active freestanding outputs as #(key flag dest) entries in deterministic order.
// local
func xacFsCollectSpecs(opts XacOpts, pairs []XacStrpair, acc [][]any) [][]any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		p := alHead(pairs)
		v := alGet(opts, alHead(p))
		return xacFsCollectSpecs(
			opts,
			alTail(pairs),
			func() any { if (v == nil) { return acc }; return alCons([]any{alHead(p), alTail(p), v}, acc) }(),
		)
	}
}

// Return active freestanding output specs across all 6 output flags.
// local
func xacFsOutputSpecs(opts XacOpts) [][]any {
	return xacFsCollectSpecs(
		opts,
		[]any{
			alCons("out-obj", "--out-obj"),
			alCons("bin", "--out-elf"),
			alCons("out-bin", "--out-bin"),
			alCons("emit-header", "--emit-header"),
			alCons("emit-symmap", "--emit-symmap"),
			alCons("emit-mir", "--emit-mir"),
		},
		nil,
	)
}

// Check whether two paths refer to the same file via raw equality, canonicalized path, or hard link.
// !caps: (!fs-ro !exec !try)
func xacFsPathsAliasP(p1 string, p2 string) bool {
	if alEqual(p1, p2) {
		return true
	} else {
		r1 := xacRealpathMissing(p1)
		r2 := xacRealpathMissing(p2)
		if (stringp(r1) && stringp(r2) && alEqual(r1, r2)) {
			return true
		} else {
			return xacOutputAliasP(p1, p2)
		}
	}
}

// Validate each output path against empty/control bytes, trailing slashes, symlinks, and directories.
// local
// !caps: (!fs-ro !exec !try)
func xacFsCheckOutPaths(specs [][]any) any {
	if (specs == nil) {
		return nil
	} else {
		sp := alHead(specs)
		flag := alAt(sp, 1)
		outP := alAt(sp, 2)
		n := alLen(outP)
		if ((n == 0) || alTruthy(xacHasBadPathCtrlP(outP))) {
			return alCat("invalid ", flag, " path: ", outP)
		} else if (alAt(outP, alWrap((n - 1))) == 47) {
			return alCat(flag, " path is a directory: ", outP)
		} else if alTruthy(func() any {
			bn := xacFsBasename(outP)
			return ((alLen(bn) == 0) || alEqual(bn, ".") || alEqual(bn, ".."))
		}()) {
			return alCat("invalid ", flag, " path: ", outP)
		} else {
			shit := xacPathSymlinkHit(outP)
			if (!(shit == nil)) {
				return alCat("Security error: refusing symlinked ", flag, " path: ", shit)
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
				return xacFsCheckOutPaths(alTail(specs))
			}
		}
	}
}

// Compare one (flag . path) entry against every later entry for path aliasing.
// local
// !caps: (!fs-ro !exec !try)
func xacFsCheckAliasOne(entry XacStrpair, rest []XacStrpair) any {
	if (rest == nil) {
		return nil
	} else {
		other := alHead(rest)
		if alTruthy(xacFsPathsAliasP(alTail(entry), alTail(other))) {
			return alCat("path alias: ", alHead(entry), " and ", alHead(other), " refer to the same path (", alTail(entry), ")")
		} else {
			return xacFsCheckAliasOne(entry, alTail(rest))
		}
	}
}

// Pairwise path-alias scan across all active input and output paths.
// local
// !caps: (!fs-ro !exec !try)
func xacFsCheckAliasLoop(entries []XacStrpair) any {
	if (entries == nil) {
		return nil
	} else {
		e := xacFsCheckAliasOne(alHead(entries), alTail(entries))
		if (!(e == nil)) {
			return e
		} else {
			return xacFsCheckAliasLoop(alTail(entries))
		}
	}
}

// Convert #(key flag dest) output specs into (flag . dest) pairs for pairwise alias checking.
// local
func xacFsSpecsToPairs(specs [][]any, acc []XacStrpair) []XacStrpair {
	if (specs == nil) {
		return reverse(acc)
	} else {
		sp := alHead(specs)
		return xacFsSpecsToPairs(alTail(specs), alCons(alCons(alAt(sp, 1), alAt(sp, 2)), acc))
	}
}

// Check all freestanding output paths and pairwise aliases across --file and every requested output.
// local
// !caps: (!fs-ro !exec !try)
func xacFsCheckPathsAndAliases(opts XacOpts, specs [][]any) any {
	oerr := xacFsCheckOutPaths(specs)
	if (!(oerr == nil)) {
		return oerr
	} else {
		outPairs := xacFsSpecsToPairs(specs, nil)
		fileP := alGet(opts, "file")
		origF := alGet(opts, "orig-file")
		e1 := xacFsCheckAliasLoop(alCons(alCons("--file", fileP), outPairs))
		if ((!(e1 == nil)) || (origF == nil) || alEqual(origF, fileP)) {
			return e1
		} else {
			return xacFsCheckAliasOne(alCons("--file", origF), outPairs)
		}
	}
}

// Check that no freestanding output path aliases a resolved tool binary (compiler or alien-ir-verify).
// local
// !caps: (!fs-ro !exec !try)
func xacFsCheckToolAlias(specs [][]any, toolPath string, label string) any {
	if (specs == nil) {
		return nil
	} else if alTruthy(xacFsPathsAliasP(alAt(alHead(specs), 2), toolPath)) {
		return alCat(alAt(alHead(specs), 1), " aliases the ", label, " binary (", toolPath, ")")
	} else {
		return xacFsCheckToolAlias(alTail(specs), toolPath, label)
	}
}

// Pre-dispatch freestanding validation hook called from xa-cli-main before hosted conflict checks.
// !caps: (!fs-ro !exec !try)
func xacFsPreErr(opts XacOpts) any {
	verr := xacFsValidateOpts(opts)
	if (!(verr == nil)) {
		return alCons("cli", verr)
	} else {
		perr := xacFsCheckPathsAndAliases(opts, xacFsOutputSpecs(opts))
		if (!(perr == nil)) {
			return alCons("cli", perr)
		} else {
			return nil
		}
	}
}

// Clean up every temporary staging directory in dirs.
// local
// !caps: !exec
func xacFsRmDirs(dirs XacStrlist) any {
	if (dirs == nil) {
		return nil
	} else {
		xacRmTempDir(alHead(dirs))
		return xacFsRmDirs(alTail(dirs))
	}
}

// Allocate private sibling staging dirs and paths (#(key flag dest staged)) for every requested output.
// local
// !caps: (!fs-ro !exec !try)
func xacFsStageAlloc(specs [][]any, dmap XacStrmap, dirs XacStrlist, used XacStrset, acc [][]any) XacResult[any] {
	if (specs == nil) {
		return alCons(true, alCons(dirs, reverse(acc)))
	} else {
		sp := alHead(specs)
		dest := alAt(sp, 2)
		dkey := xacDirname(dest)
		bn := xacFsBasename(dest)
		existingSd := alGet(dmap, dkey)
		reuseOk := (stringp(existingSd) && (!(alHas(used, xacPathJoin(existingSd, bn)))))
		if alTruthy(reuseOk) {
			spath := xacPathJoin(existingSd, bn)
			return xacFsStageAlloc(
				alTail(specs),
				dmap,
				dirs,
				alPut(used, spath, true),
				alCons([]any{alAt(sp, 0), alAt(sp, 1), dest, spath}, acc),
			)
		} else {
			dr := xacBuildStagingDir(dest)
			if (alHead(dr) == nil) {
				xacFsRmDirs(dirs)
				return dr
			} else {
				sd := alTail(dr)
				spath := xacPathJoin(sd, bn)
				dmap2 := func() any { if (existingSd == nil) { return alPut(dmap, dkey, sd) }; return dmap }()
				return xacFsStageAlloc(
					alTail(specs),
					dmap2,
					alCons(sd, dirs),
					alPut(used, spath, true),
					alCons([]any{alAt(sp, 0), alAt(sp, 1), dest, spath}, acc),
				)
			}
		}
	}
}

// Find the staged path for an output key in staged specs, or nil if absent.
// local
func xacFsFindStaged(staged [][]any, key string) any {
	if (staged == nil) {
		return nil
	} else if alEqual(alAt(alHead(staged), 0), key) {
		return alAt(alHead(staged), 3)
	} else {
		return xacFsFindStaged(alTail(staged), key)
	}
}

// Append repeated flag/value pairs onto a reversed argv accumulator in original CLI order.
// local
func xacFsPushRep(rev XacStrlist, flag string, items XacStrlist) XacStrlist {
	if (items == nil) {
		return rev
	} else {
		return xacFsPushRep(alCons(alHead(items), alCons(flag, rev)), flag, alTail(items))
	}
}

// Append staged output flag/path pairs onto a reversed argv accumulator.
// local
func xacFsPushStaged(rev XacStrlist, staged [][]any) XacStrlist {
	if (staged == nil) {
		return rev
	} else {
		sp := alHead(staged)
		return xacFsPushStaged(alCons(alAt(sp, 3), alCons(alAt(sp, 1), rev)), alTail(staged))
	}
}

// Append a list of optional (key . flag) string options onto a reversed argv accumulator.
// local
func xacFsPushKvs(opts XacOpts, pairs []XacStrpair, rev XacStrlist) XacStrlist {
	if (pairs == nil) {
		return rev
	} else {
		p := alHead(pairs)
		return xacFsPushKvs(opts, alTail(pairs), xacPushOptKv(rev, alTail(p), alGet(opts, alHead(p))))
	}
}

// Append a list of optional (key . flag) boolean options onto a reversed argv accumulator.
// local
func xacFsPushFlags(opts XacOpts, pairs []XacStrpair, rev XacStrlist) XacStrlist {
	if (pairs == nil) {
		return rev
	} else {
		p := alHead(pairs)
		return xacFsPushFlags(opts, alTail(pairs), xacPushOptFlag(rev, alTail(p), alGet(opts, alHead(p))))
	}
}

// Build the compiler argv for freestanding xa-compile-air-obj-cli using staged output paths.
// local
func xacFsCompileArgv(opts XacOpts, compiler string, staged [][]any, tmpMir any) XacStrlist {
	r0 := reverse(
		[]any{
			compiler,
			"--call",
			"xa-compile-air-obj-cli",
			"--",
			"--target",
			xacTargetName(opts),
			"--file",
			alGet(opts, "file"),
		},
	)
	r1 := xacPushOptFlag(r0, "--alien-s", alGet(opts, "alien-s"))
	r2 := xacFsPushRep(r1, "--quoted-def", reverse(alMapGetOr(opts, "quoted-defs-rev", nil)))
	r3 := xacPushOptKv(
		alCons(func() any { if alTruthy(alGet(opts, "o2")) { return "-O2" }; return "-O1" }(), r2),
		"--caps",
		alGet(opts, "caps"),
	)
	r4 := xacFsPushStaged(r3, staged)
	__th_1 := func() any { if (!(tmpMir == nil)) { return xacPushOptKv(r4, "--emit-mir", tmpMir) }; return r4 }()
	__th_2 := xacFsPushKvs(
		opts,
		[]any{
			alCons("base-addr", "--base-addr"),
			alCons("phys-addr", "--phys-addr"),
			alCons("entry", "--entry"),
			alCons("section", "--section"),
			alCons("sym-prefix", "--sym-prefix"),
			alCons("leaf-align", "--leaf-align"),
			alCons("trap-mode", "--trap-mode"),
		},
		__th_1,
	)
	__th_3 := xacFsPushFlags(
		opts,
		[]any{
			alCons("allow-priv-isa", "--allow-priv-isa"),
			alCons("allow-fp-simd", "--allow-fp-simd"),
			alCons("verify-ir", "--verify-ir"),
		},
		__th_2,
	)
	return reverse(__th_3)
}

// Confirm every requested output was written as a regular staged file before publication.
// local
// !caps: (!fs-ro !try)
func xacFsCheckStagedFiles(staged [][]any) any {
	if (staged == nil) {
		return nil
	} else if (!(alTruthy(xacRegularFileP(alAt(alHead(staged), 3))))) {
		return alCat("compiler produced no output for ", alAt(alHead(staged), 1))
	} else {
		return xacFsCheckStagedFiles(alTail(staged))
	}
}

// Publish every staged output to its destination via atomic sys-rename.
// local
// !caps: (!fs !try)
func xacFsPublishStaged(staged [][]any) any {
	if (staged == nil) {
		return nil
	} else if (!(alTruthy(sysRename(alAt(alHead(staged), 3), alAt(alHead(staged), 2))))) {
		return alCat("could not publish output: ", alAt(alHead(staged), 2))
	} else {
		return xacFsPublishStaged(alTail(staged))
	}
}

// Run independent Tier-B alien-ir-verify over the staged MIR dump before publishing any output.
// local
// !caps: (!io !fs !exec !try)
func xacFsRunIrVerify(opts XacOpts, irvBin string, mirPath string, t0 int64) XacResult[int64] {
	if (!alTruthy(xacRegularFileP(mirPath))) {
		return alCons(nil, xacErrOpts(opts, "verify-ir", "compiler produced no MIR dump for --verify-ir", 1, t0))
	} else {
		r0 := reverse([]any{irvBin, "--target", xacTargetName(opts), "--air-file", mirPath, "--strict-unpriv"})
		ex := sysExec(reverse(xacPushOptFlag(r0, "--allow-priv-isa", alGet(opts, "allow-priv-isa"))), "")
		rc := nth(0, ex)
		out := nth(1, ex)
		err := nth(2, ex)
		nrc := xacNormRc(rc)
		if (rc == 0) {
			return alCons(true, 0)
		} else {
			frc := func() any { if (nrc == 0) { return 1 }; return nrc }()
			return alCons(nil, func() any {
				if alTruthy(alGet(opts, "json")) {
					return xacEmitJsonErr("verify-ir", xacPickErrMsg(out, err, "alien-ir-verify failed"), frc, t0)
				} else {
					xacForwardIo(out, err)
					return frc
				}
			}())
		}
	}
}

// Execute staged freestanding compile, optional independent MIR verification, and atomic publication.
// local
// !caps: (!io !fs !exec !try)
func xacFsExecStaged(opts XacOpts, compiler string, irvBin any, staged [][]any, allDirs XacStrlist, tmpMir any, t0 int64) int64 {
	ex := sysExec(xacFsCompileArgv(opts, compiler, staged, tmpMir), "")
	rc := nth(0, ex)
	out := nth(1, ex)
	err := nth(2, ex)
	if (!(rc == 0)) {
		xacFsRmDirs(allDirs)
		return xacEmitBuildFail(opts, out, err, rc, "freestanding compilation failed", t0)
	} else {
		missErr := xacFsCheckStagedFiles(staged)
		if (!(missErr == nil)) {
			xacFsRmDirs(allDirs)
			if alTruthy(alGet(opts, "json")) {
				return xacEmitJsonErr("compile", xacPickErrMsg(out, err, missErr), 1, t0)
			} else {
				xacForwardIo(out, err)
				return xacErr(missErr)
			}
		} else {
			mirPath := alOr(tmpMir, func() any { return xacFsFindStaged(staged, "emit-mir") })
			ivRes := func() any { if alTruthy(alGet(opts, "verify-ir")) { return xacFsRunIrVerify(opts, irvBin, mirPath, t0) }; return alCons(true, 0) }()
			if (alHead(ivRes) == nil) {
				xacFsRmDirs(allDirs)
				return alTail(ivRes)
			} else {
				pubErr := xacFsPublishStaged(staged)
				xacFsRmDirs(allDirs)
				if (!(pubErr == nil)) {
					return xacErrOpts(opts, "compile", pubErr, 1, t0)
				} else {
					primary := alOr(
						alGet(opts, "out-obj"),
						func() any {
							return alOr(alGet(opts, "bin"), func() any { return alGet(opts, "out-bin") })
						},
					)
					xacEmitBuildOk(opts, primary, "freestanding", err, t0)
					return 0
				}
			}
		}
	}
}

// Top-level freestanding target dispatcher: validate allowlist/aliases, resolve tools, stage, verify, and publish.
// !caps: (!io !fs !exec !try)
func xacDispatchFreestanding(opts XacOpts, selfDir string, t0 int64) int64 {
	pre := xacFsPreErr(opts)
	if (!(pre == nil)) {
		return xacErrOpts(opts, alHead(pre), alTail(pre), 1, t0)
	} else {
		fileP := alGet(opts, "file")
		if (!alTruthy(xacRegularFileP(fileP))) {
			return xacErrOpts(opts, "cli", alCat("input file not found: ", fileP), 1, t0)
		} else {
			specs := xacFsOutputSpecs(opts)
			return xacLetOkWith(
				e(xacErrOpts(opts, "compile", e, 1, t0)),
				(compiler(xacResolveCompiler(opts, selfDir)))(),
				xacLetOkWith(
					e(xacErrOpts(opts, "verify-ir", e, 1, t0)),
					(irvBin(func() any { if alTruthy(alGet(opts, "verify-ir")) { return xacResolveIrVerifyBin(opts, selfDir) }; return alCons(true, nil) }()))(),
					func() any {
						tErr := alOr(
							xacFsCheckToolAlias(specs, compiler, "compiler"),
							func() any {
								return func() any { if stringp(irvBin) { return xacFsCheckToolAlias(specs, irvBin, "ir verifier") }; return nil }()
							},
						)
						if (!(tErr == nil)) {
							return xacErrOpts(opts, "compile", tErr, 1, t0)
						} else {
							return xacLetOkWith(
								e(xacErrOpts(opts, "compile", e, 1, t0)),
								(stPair(xacFsStageAlloc(specs, map[any]any{}, nil, map[any]any{}, nil)))(),
								func() any {
									sdirs := alHead(stPair)
									staged := alTail(stPair)
									return xacLetOkWith(
										e(
											func() any {
												xacFsRmDirs(sdirs)
												return xacErrOpts(opts, "compile", e, 1, t0)
											}(),
										),
										(tmir(
											func() any {
												if (alTruthy(alGet(opts, "verify-ir")) && (alGet(opts, "emit-mir") == nil)) {
													return xacLetOk(
														mdir(xacMktempDir("xa_cli_fs_mir"))(),
														alCons(true, alCons(mdir, xacPathJoin(mdir, "verify.mir"))),
													)
												} else {
													return alCons(true, nil)
												}
											}(),
										))(),
										func() any {
											allDirs := func() any { if (tmir == nil) { return sdirs }; return alCons(alHead(tmir), sdirs) }()
											tmpMir := func() any { if (tmir == nil) { return nil }; return alTail(tmir) }()
											return xacFsExecStaged(opts, compiler, irvBin, staged, allDirs, tmpMir, t0)
										}(),
									)
								}(),
							)
						}
					}(),
				),
			)
		}
	}
}

// Positive allowlist of CLI option keys permitted for --lean --alien-s passthrough.
func xacLeanAlienSAllowedKeyP(k string) bool {
	return (alEqual(k, "lean") ||
		alEqual(k, "alien-s") ||
		alEqual(k, "file") ||
		alEqual(k, "orig-file") ||
		alEqual(k, "sources-rev") ||
		alEqual(k, "quoted-defs-rev") ||
		alEqual(k, "standalone-leaves") ||
		alEqual(k, "roots") ||
		alEqual(k, "lean-out") ||
		alEqual(k, "lean-out-flag") ||
		alEqual(k, "lean-module") ||
		alEqual(k, "emit-prelude") ||
		alEqual(k, "import-prelude") ||
		alEqual(k, "prelude-module") ||
		alEqual(k, "mmio-model") ||
		alEqual(k, "isa-oracle") ||
		alEqual(k, "model-unchecked-as-checked") ||
		alEqual(k, "check") ||
		alEqual(k, "verify-lean") ||
		alEqual(k, "lean-exe") ||
		alEqual(k, "lean-bin") ||
		alEqual(k, "stats") ||
		alEqual(k, "target") ||
		alEqual(k, "target-set") ||
		alEqual(k, "json"))
}

// Validate --target and --isa-oracle consistency for --lean --alien-s (accepting only *-none targets).
// local
func xacLeanAlienSTargetErr(opts XacOpts) any {
	tgt := alGet(opts, "target")
	oracle := alGet(opts, "isa-oracle")
	if ((!(oracle == nil)) && (!(alEqual(oracle, "x86-64"))) && (!(alEqual(oracle, "aarch64")))) {
		return alCat("invalid --isa-oracle value: ", oracle, " (expected x86-64 or aarch64)")
	} else if (tgt == nil) {
		return nil
	} else if (!alTruthy(xacFreestandingTargetP(opts))) {
		return alCat("--lean --alien-s does not support hosted --target ", tgt, " (use x86-64-none or aarch64-none)")
	} else if (alEqual(tgt, "x86-64-none") && alEqual(oracle, "aarch64")) {
		return "--target x86-64-none conflicts with --isa-oracle aarch64"
	} else if (alEqual(tgt, "aarch64-none") && alEqual(oracle, "x86-64")) {
		return "--target aarch64-none conflicts with --isa-oracle x86-64"
	} else {
		return nil
	}
}

// Find the last index `<= i` of byte `b` in string `s`, or `-1` when absent.
// local
func xacRfindByte(s string, i int64, b int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == b) {
		return i
	} else {
		return xacRfindByte(s, alWrap((i - 1)), b)
	}
}

// Extract the file path prefix from a --source <path[:defs]> entry (splitting at the last `:`) and check if it aliases out-p.
// local
// !caps: (!fs-ro !exec !try)
func xacLeanSourcesAliasErr(srcs XacStrlist, outP string) any {
	if (srcs == nil) {
		return nil
	} else {
		s := alHead(srcs)
		colon := xacRfindByte(s, alWrap((alLen(s) - 1)), 58)
		p := func() any { if (colon > 0) { return alSub(s, 0, colon) }; return s }()
		if (alTruthy(xacFsPathsAliasP(s, outP)) || alTruthy(xacFsPathsAliasP(p, outP))) {
			return alCat("path alias: --source and --out refer to the same path (", p, ")")
		} else {
			return xacLeanSourcesAliasErr(alTail(srcs), outP)
		}
	}
}

// Validate all --lean --alien-s options fail-closed (rejecting --opt, --no-typecheck, --strict-types, hosted --target).
// !caps: (!fs-ro !exec !try)
func xacLeanAlienSPreErr(opts XacOpts) any {
	terr := xacLeanAlienSTargetErr(opts)
	badk := xacFindBadOptKey(mapKeys(opts), opts, xacLeanAlienSAllowedKeyP)
	mmio := alGet(opts, "mmio-model")
	fileP := alGet(opts, "file")
	srcs := alGet(opts, "sources-rev")
	outP := alGet(opts, "lean-out")
	serr := xacFsCheckStrOpts(opts, []any{"roots", "prelude-module", "lean-exe"})
	if alTruthy(alGet(opts, "no-typecheck")) {
		return alCons("lean", "--lean --alien-s cannot be combined with --no-typecheck")
	} else if alTruthy(alGet(opts, "strict-types")) {
		return alCons("lean", "--lean --alien-s cannot be combined with --strict-types")
	} else if alTruthy(alGet(opts, "opt")) {
		return alCons("lean", "--lean --alien-s cannot be combined with --opt")
	} else if (!(terr == nil)) {
		return alCons("lean", terr)
	} else if (!(badk == nil)) {
		return alCons("lean", alCat("--lean --alien-s cannot be combined with ", xacFsFlagName(opts, badk)))
	} else if (!(serr == nil)) {
		return alCons("lean", serr)
	} else if ((!(mmio == nil)) && (!(alEqual(mmio, "trace"))) && (!(alEqual(mmio, "ram")))) {
		return alCons("lean", alCat("invalid --mmio-model value: ", mmio, " (expected trace or ram)"))
	} else if ((!(alGet(opts, "prelude-module") == nil)) && (!(alTruthy(alGet(opts, "import-prelude"))))) {
		return alCons("lean", "--prelude-module requires --import-prelude")
	} else if ((!(fileP == nil)) && (!(srcs == nil))) {
		return alCons("lean", "--file and --source are mutually exclusive")
	} else if ((!(alTruthy(alGet(opts, "emit-prelude")))) && (fileP == nil) && (srcs == nil)) {
		return alCons("lean", "--lean --alien-s requires --file <path>, --source <spec>, or --emit-prelude")
	} else if (alTruthy(alGet(opts, "check")) && (outP == nil)) {
		return alCons("lean", "--check requires --out <path>")
	} else if ((!(alGet(opts, "lean-out-flag") == nil)) &&
		(!(alEqual(alGet(opts, "lean-out-flag"), "--out")))) {
		return alCons("lean", alCat("--lean --alien-s accepts only --out (got ", alGet(opts, "lean-out-flag"), ")"))
	} else if ((!(outP == nil)) && ((alLen(outP) == 0) || alTruthy(xacHasBadPathCtrlP(outP)))) {
		return alCons("lean", alCat("invalid --out path: ", outP))
	} else if ((!(outP == nil)) && (!(alTruthy(alGet(opts, "check")))) && (!(xacPathSymlinkHit(outP) == nil))) {
		return alCons("lean", alCat("Security error: refusing symlinked --out path: ", xacPathSymlinkHit(outP)))
	} else if ((!(outP == nil)) &&
		(!(alTruthy(alGet(opts, "check")))) &&
		alTruthy(func() any {
			st := xacTryStat(outP)
			return alAnd(st, func() any { return nth(3, st) })
		}())) {
		return alCons("lean", alCat("--out path is a directory: ", outP))
	} else if ((!(fileP == nil)) && (!(outP == nil)) && alTruthy(xacFsPathsAliasP(fileP, outP))) {
		return alCons("lean", alCat("path alias: --file and --out refer to the same path (", fileP, ")"))
	} else if ((!(srcs == nil)) && (!(outP == nil)) && (!(xacLeanSourcesAliasErr(srcs, outP) == nil))) {
		return alCons("lean", xacLeanSourcesAliasErr(srcs, outP))
	} else {
		return nil
	}
}

// Build direct alien-lean argv for --lean --alien-s (mapping --lean-exe to alien-lean --lean and forwarding --target as --isa-oracle).
// local
func xacLeanAlienSArgv(opts XacOpts, leanBin string) XacStrlist {
	r0 := reverse([]any{leanBin, "--alien-s"})
	r1 := xacPushOptKv(r0, "--file", alGet(opts, "file"))
	r2 := xacFsPushRep(r1, "--source", reverse(alMapGetOr(opts, "sources-rev", nil)))
	tgt := alGet(opts, "target")
	oracle := alOr(
		alGet(opts, "isa-oracle"),
		func() any {
			return func() any {
				if alEqual(tgt, "x86-64-none") {
					return "x86-64"
				} else if alEqual(tgt, "aarch64-none") {
					return "aarch64"
				} else {
					return nil
				}
			}()
		},
	)
	opts2 := func() any { if (oracle == nil) { return opts }; return alPut(opts, "isa-oracle", oracle) }()
	__th_1 := nil
	__th_2 := alMapGetOr(opts, "quoted-defs-rev", __th_1)
	__th_3 := reverse(__th_2)
	__th_4 := xacFsPushRep(r2, "--quoted-def", __th_3)
	__th_5 := xacFsPushKvs(
		opts2,
		[]any{
			alCons("roots", "--roots"),
			alCons("lean-out", "--out"),
			alCons("lean-module", "--module"),
			alCons("prelude-module", "--prelude-module"),
			alCons("mmio-model", "--mmio-model"),
			alCons("isa-oracle", "--isa-oracle"),
			alCons("lean-exe", "--lean"),
		},
		__th_4,
	)
	__th_6 := xacFsPushFlags(
		opts,
		[]any{
			alCons("standalone-leaves", "--standalone-leaves"),
			alCons("emit-prelude", "--emit-prelude"),
			alCons("import-prelude", "--import-prelude"),
			alCons("model-unchecked-as-checked", "--model-unchecked-as-checked"),
			alCons("check", "--check"),
			alCons("verify-lean", "--verify-lean"),
			alCons("stats", "--stats"),
		},
		__th_5,
	)
	return reverse(__th_6)
}

// Handle --lean --alien-s directly by forwarding all Typed Alien-S flags to build/alien-lean.
// !caps: (!io !fs !exec !try)
func xacDoLeanAlienS(opts XacOpts, selfDir string, t0 int64) int64 {
	pre := xacLeanAlienSPreErr(opts)
	if (!(pre == nil)) {
		return xacErrOpts(opts, alHead(pre), alTail(pre), 1, t0)
	} else {
		fileP := alGet(opts, "file")
		if ((!(fileP == nil)) && (!alTruthy(xacRegularFileP(fileP)))) {
			return xacErrOpts(opts, "lean", alCat("input file not found: ", fileP), 1, t0)
		} else {
			return xacLetOkWith(
				e(xacErrOpts(opts, "lean", e, 1, t0)),
				(leanBin(xacResolveLeanBin(opts, selfDir)))(),
				func() any {
					ex := sysExec(xacLeanAlienSArgv(opts, leanBin), "")
					rc := nth(0, ex)
					out := nth(1, ex)
					err := nth(2, ex)
					nrc := xacNormRc(rc)
					label := alOr(xacOrigLabel(opts, "file"), func() any { return "" })
					if alTruthy(alGet(opts, "json")) {
						if (rc == 0) {
							print(
								bytesConcat(
									[]any{
										"{\"ok\":true,\"stage\":\"lean\",\"file\":",
										xacJsonStr(label),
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
							return xacEmitJsonErr("lean", xacPickErrMsg(out, err, "alien-lean failed"), nrc, t0)
						}
					} else {
						xacForwardIo(out, err)
						return nrc
					}
				}(),
			)
		}
	}
}

