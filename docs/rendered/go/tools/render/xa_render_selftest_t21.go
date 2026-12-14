// [Alien pure view (go) | 14 fns, 0 structs | 7 effectful]
// effects: sys-exec=4
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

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
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Fixture exercising every Section 3.5 borrow parameter type across all 10 targets.
// local
func xarT21bAllTypesSrc() string {
	return alCat("(struct Pt (x i64))\n", "(struct Buf (raw i64))\n", "(def- sum-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n", "(def rd ((v (&vec i64)) (pts (&vec Pt)) (m (&map str i64)) (p &i64-vec) (u &u8-vec) (i32v &i32-vec)\n", "         (f64v &f64-vec) (f32v &f32-vec) (s &strbuf) (r (&record (:k i64))) (b &Buf)) -> i64\n", "  (+ (len v) (+ (sum-i64 p 0) (len pts))))\n", "(def caller () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-from-list '(1 2 3))))\n", "    (sum-i64 p 1)))\n")
}

// Self-contained runnable fixture exercising borrowed `&vec`, `&i64-vec`, re-lending, slice indexing, and `par-let`.
// local
func xarT21bLiveSrc() string {
	return alCat("(def- pick-i64 ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-ref p 0) (i64-vec-ref p i)))\n", "(def- relend-slice ((p &i64-vec) (v (&vec i64))) -> i64\n", "  (+ (pick-i64 p 2) (vec-ref v 1)))\n", "(def run-bor () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n", "         ((v (!vec i64)) (vec 7 8)))\n", "    (par-let ((a (relend-slice p v)) (c (pick-i64 p 1)))\n", "      (+ a c))))\n")
}

// Rust-specific live fixture verifying `i64-vec-sum`, negative literal/runtime slice indices, `match` binder
// shadowing of a borrowed param, `&Buf` lending, re-lending, and `par-let` under `rustc`.
// local
func xarT21bRustExtraSrc() string {
	return alCat("(struct Buf (tag i64))\n", "(data OptVec (NoVec) (OneVec (v i64-vec)))\n", "(def- sum-slice ((p &i64-vec) (i i64)) -> i64 (+ (i64-vec-sum p) (i64-vec-ref p i)))\n", "(def- last-el ((p &i64-vec)) -> i64 (i64-vec-ref p -1))\n", "(def- shadow-match ((p &i64-vec) (o OptVec)) -> i64\n", "  (match o ((OneVec p) (sum-slice p -1)) (NoVec (sum-slice p 0))))\n", "(def- relend-buf ((p &i64-vec) (b &Buf)) -> i64 (+ (sum-slice p -1) (match b ((Buf tag) tag))))\n", "(def run-rs-bor () -> i64\n", "  (let* (((p !i64-vec) (i64-vec-make 3 10))\n", "         (q (i64-vec-make 2 4))\n", "         (b (make-buf 5)))\n", "    (par-let ((a (relend-buf p b))\n", "              (c (last-el p))\n", "              (d (shadow-match p (OneVec q))))\n", "      (+ a (+ c d)))))\n")
}

// Go-runnable live fixture using `len` / `i64-vec-len` + re-lending + `par-let` (`alLen` returns typed `int64` in Go).
// local
func xarT21bGoLiveSrc() string {
	return alCat("(def- len-slice ((p &i64-vec)) -> i64 (i64-vec-len p))\n", "(def- relend-go ((p &i64-vec) (v (&vec i64))) -> i64 (+ (len-slice p) (len v)))\n", "(def run-go-bor ((p !i64-vec) (v (!vec i64))) -> i64\n", "  (par-let ((a (relend-go p v)) (c (len-slice p)))\n", "    (+ a c)))\n")
}

// Check Python, TypeScript, Rust, and C++20 rendered text for every Section 3.5 borrow spelling.
// local
func xarT21bChkPrimary(py string, ts string, rs string, cpp string) bool {
	return (alTruthy(xarHasAll(
			py,
			"from collections.abc import Mapping, Sequence",
			"v: Sequence[int]",
			"pts: Sequence[Pt]",
			"m: Mapping[str, int]",
			"p: Sequence[int]",
			"u: Sequence[int]",
			"i32v: Sequence[int]",
			"f64v: Sequence[float]",
			"f32v: Sequence[float]",
			"s: Strbuf",
			"b: Buf",
		)) &&
		alTruthy(xarHasAll(
			ts,
			"v: readonly bigint[]",
			"pts: readonly Pt[]",
			"m: ReadonlyMap<string, bigint>",
			"p: readonly bigint[]",
			"u: Readonly<Uint8Array>",
			"i32v: Readonly<Int32Array>",
			"f64v: Readonly<Float64Array>",
			"f32v: Readonly<Float32Array>",
			"s: Readonly<Strbuf>",
			"Readonly<AlRecord<{ \":k\": bigint }>>",
			"b: Readonly<Buf>",
		)) &&
		alTruthy(xarHasAll(
			rs,
			"v: &[i64]",
			"pts: &[Pt]",
			"m: &HashMap<String, i64>",
			"p: &[i64]",
			"u: &[u8]",
			"i32v: &[i32]",
			"f64v: &[f64]",
			"f32v: &[f32]",
			"s: &Strbuf",
			"r: &HashMap<Val, Val> /* record {",
			"b: &Buf",
			"al_vec_ref(p, i)",
			"fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64)",
			"sum_i64(p, 0)",
			"sum_i64(&p, 1)",
		)) &&
		alTruthy(xarHasAll(
			cpp,
			"const std::vector<int64_t>& v",
			"const std::vector<Pt>& pts",
			"const std::unordered_map<std::string, int64_t>& m",
			"const std::vector<int64_t>& p",
			"const std::vector<uint8_t>& u",
			"const std::vector<int32_t>& i32v",
			"const std::vector<double>& f64v",
			"const std::vector<float>& f32v",
			"const Strbuf& s",
			"const AlMap& /* record {",
			"const Buf& b",
		)))
}

// Check Go, Swift, Kotlin, Erlang, and compact rendered text for every Section 3.5 borrow spelling.
// local
func xarT21bChkSecondary(goS string, sw string, kt string, erl string, cpt string) bool {
	return (alTruthy(xarHasAll(
			goS,
			"// &borrow:",
			"v []int64",
			"pts []Pt",
			"m map[string]int64",
			"p []int64",
			"u []uint8",
			"i32v []int32",
			"f64v []float64",
			"f32v []float32",
			"s Strbuf",
			"r map[any]any /* record {",
			"b Buf",
		)) &&
		alTruthy(xarHasAll(
			sw,
			"_ v: [Int64]",
			"_ pts: [Pt]",
			"_ m: [String: Int64]",
			"_ p: [Int64]",
			"_ u: [UInt8]",
			"_ i32v: [Int32]",
			"_ f64v: [Double]",
			"_ f32v: [Float]",
			"_ s: Strbuf",
			"_ b: Buf",
		)) &&
		alTruthy(xarHasAll(
			kt,
			"v: List<Long>",
			"pts: List<Pt>",
			"m: Map<String, Long>",
			"p: LongArray",
			"u: ByteArray",
			"i32v: IntArray",
			"f64v: DoubleArray",
			"f32v: FloatArray",
			"s: Strbuf",
			"b: Buf",
		)) &&
		alTruthy(xarHasAll(
			erl,
			"% &borrow:",
			"list(integer())",
			"list(pt())",
			"#{string() => integer()}",
			"list(float())",
			"strbuf()",
			"buf()",
		)) &&
		alTruthy(xarHasAll(
			cpt,
			"(&vec i64)",
			"(&vec Pt)",
			"(&map str i64)",
			"&i64-vec",
			"&u8-vec",
			"&i32-vec",
			"&f64-vec",
			"&f32-vec",
			"&strbuf",
			"(&record (:k i64))",
			"&Buf",
		)) &&
		(!(alHead(xarParseLisp(cpt)) == nil)))
}

// Compile and run the live C++20 borrow fixture under `g++ -std=c++20`, or emit `[SKIP]` if absent.
// local
// !caps: (!io !fs !exec)
func xarT21bRunCpp(td any, cpp string, want string) bool {
	gp := xarWhichCached("g++", td)
	if alEqual(gp, "") {
		xarSkip("g++", "t21b-borrows g++ -std=c++20", alCat(td, "/x"))
		return true
	} else {
		src := xarPathJoin(td, "t21b_bor.cpp")
		exe := xarPathJoin(td, "t21b_bor_cpp")
		drv := "\n#include <iostream>\nint main() { std::cout << run_bor() << \"\\n\"; return 0; }\n"
		_w := writeFile(src, alCat(cpp, drv))
		cr := sysExec([]any{gp, "-std=c++20", "-O1", "-o", exe, src}, "")
		xarSafeUnlink(src)
		if (!(alHead(cr) == 0)) {
			print(alCat("  t21b-borrows g++: ", xarTrim(nth(2, cr))))
			return nil
		} else {
			rr := sysExec([]any{exe}, "")
			xarSafeUnlink(exe)
			if ((alHead(rr) == 0) && alEqual(xarTrim(alHead(alTail(rr))), want)) {
				return true
			} else {
				print(alCat("  t21b-borrows cpp run: got=", xarTrim(alHead(alTail(rr))), " want=", want))
				return nil
			}
		}
	}
}

// C++20 fixture whose borrowed element types carry their own record/length comments inside template arguments.
// local
func xarT21bCppNestedSrc() string {
	return alCat("(def- mk-k ((k i64)) -> (record (:k i64)) (map ':k k))\n", "(def- nrec ((rs (&vec (record (:k i64))))) -> i64 (+ (len rs) (get (vec-ref rs 0) ':k)))\n", "(def- nrec1 ((r (&record (:k i64)))) -> i64 (get r ':k))\n", "(def- nopt ((os (&vec (? (record (:k i64)))))) -> i64 (len os))\n", "(def- nlen ((vv (&vec (vec i64 3)))) -> i64 (len vv))\n", "(def- nkey ((m (&map (record (:k i64)) i64))) -> i64 (len m))\n", "(def- nfns ((fs (&vec (fn ((record (:k i64))) i64)))) -> i64 (len fs))\n", "(def- nfix ((v (&vec i64 3))) -> i64 (len v))\n", "(def run-bor () -> i64\n", "  (let* (((rs (vec (record (:k i64)))) (vec (mk-k 5) (mk-k 6))))\n", "    (+ (nrec rs) (nrec1 (mk-k 3)))))\n")
}

// A borrowed C++20 parameter is `const T&` around the whole type: the `&` goes before a top-level trailing comment
// only, never into a nested `std::vector<AlMap /* record */>` argument (which formed `std::vector<AlMap&>`).
// local
// !caps: (!io !fs !exec)
func xarT21bChkCppNested(td any) bool {
	src := xarT21bCppNestedSrc()
	cpp := xarStMRs(src, alTail(xarParseLisp(src)), "cpp", nil)
	shapeOk := alAnd(
		xarHasAll(
			cpp,
			"const std::vector<AlMap /* record {:k: int64_t} */>& rs",
			"const AlMap& /* record {:k: int64_t} */ r",
			"const std::vector<std::optional<AlMap /* record {:k: int64_t} */>>& os",
			"const std::vector<std::vector<int64_t> /* len=3 */>& vv",
			"const std::unordered_map<AlMap /* record {:k: int64_t} */, int64_t>& m",
			"const std::vector<std::function<int64_t(AlMap /* record {:k: int64_t} */)>>& fs",
			"const std::vector<int64_t>& /* len=3 */ v",
		),
		func() any {
			return ((!(alTruthy(xarStrContainsP(cpp, "AlMap& /* record {:k: int64_t} */>")))) &&
				(!(alTruthy(xarStrContainsP(cpp, "AlMap& /* record {:k: int64_t} */)")))) &&
				(!(alTruthy(xarStrContainsP(cpp, "int64_t>& /* len=3 */>")))))
		},
	)
	if (!alTruthy(shapeOk)) {
		print("  t21b-borrows cpp nested: a borrow `&` landed inside a template argument")
	}
	return (alTruthy(shapeOk) && alTruthy(xarT21bRunCpp(td, cpp, "10")))
}

// Verify singleton symbol types and JSDoc docblocks containing `*/`, `/*`, `opt/*/bin`, `/*/*/`, and `/**/*/`
// are sanitized across Rust, Go, C++20, JS, and TS and pass live toolchains (`rustc`, `gofmt`, `g++`, `node`).
// local
// !caps: (!io !fs !exec)
func xarT21bChkSymCmt(td any) bool {
	src := alCat(";; path opt/*/bin and a/*/ globalThis.pwned = 1; //\n", "(def sym-cmt ((a '|a*/b|) (b '|c/*d|) (c '|opt/*/bin|) (d '|/*/*/|) (e '|/**/*/|) (f '|/*/|) (g '|*/*|)) -> '|opt/*/bin| c)\n", "(def run-bor () -> i64 (if (equal (sym-cmt '|a*/b| '|c/*d| '|opt/*/bin| '|/*/*/| '|/**/*/| '|/*/| '|*/*|) '|opt/*/bin|) 10 0))\n")
	forms := alTail(xarParseLisp(src))
	rs := xarStMRs(src, forms, "rust", nil)
	goS := xarStMRs(src, forms, "go", nil)
	cpp := xarStMRs(src, forms, "cpp", nil)
	js := xarStMRs(src, forms, "js", nil)
	ts := xarStMRs(src, forms, "ts", nil)
	txtOk := alAnd(
		xarHasAll(
			rs,
			"Symbol /* 'a* /b */",
			"Symbol /* 'c/ *d */",
			"Symbol /* 'opt/ * /bin */",
			"Symbol /* '/ * / * / */",
			"Symbol /* '/ ** / * / */",
			"Symbol /* '/ * / */",
			"Symbol /* '* / * */",
		),
		func() any {
			return alAnd(
				xarHasAll(goS, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */"),
				func() any {
					return alAnd(
						xarHasAll(cpp, "AlSym /* 'opt/ * /bin */", "AlSym /* '/ * / * / */", "AlSym /* '/ ** / * / */"),
						func() any {
							return alAnd(
								xarHasAll(js, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"),
								func() any {
									return alAnd(
										xarHasAll(ts, "opt/ * /bin", "a/ * / globalThis.pwned = 1; //"),
										func() any {
											return ((!(alTruthy(xarStrContainsP(rs, "'a*/b")))) &&
												(!(alTruthy(xarStrContainsP(rs, "'c/*d")))) &&
												(!(alTruthy(xarStrContainsP(rs, "opt/ */bin")))) &&
												(!(alTruthy(xarStrContainsP(js, "opt/ */bin")))) &&
												(!(alTruthy(xarStrContainsP(js, "a/ */")))) &&
												(!(alTruthy(xarStrContainsP(ts, "opt/ */bin")))))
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
	fJs := xarPathJoin(td, "t21b_symcmt.js")
	_wj := writeFile(fJs, js)
	jsOk := func() any {
		ok, _ := xarValidateJs(fJs)
		return ok
	}()
	_uj := xarSafeUnlink(fJs)
	fGo := xarPathJoin(td, "t21b_symcmt.go")
	_wg := writeFile(fGo, goS)
	gfOk := func() any {
		ok, _ := xarValidateGo(fGo)
		return ok
	}()
	_ug := xarSafeUnlink(fGo)
	cppOk := xarT21bRunCpp(td, cpp, "10")
	rsPre := "type Symbol = &'static str;\nfn sym(s: &'static str) -> Symbol { s }\n"
	rsOk := xarT18StRunRust(
		td,
		"t21b_symcmt",
		rsPre,
		rs,
		"fn main() { println!(\"{}\", run_bor()); }\n",
		"10",
	)
	return (alTruthy(txtOk) && alTruthy(jsOk) && alTruthy(gfOk) && alTruthy(cppOk) && alTruthy(rsOk))
}

// Verify record-field key comments containing overlapping `/*`/`*/` (such as `:p/*/q`, `:/*/*/`, `:/**/*/`, `:*/*`)
// use the 1-byte advance in `xar-cpp-sanitize-comment` across Rust, Go, C++20, Swift, and Kotlin and pass live toolchains.
// local
// !caps: (!io !fs !exec)
func xarT21bChkRecCmt(td any) bool {
	src := alCat("(def rec-cmt ((r (record (|:p/*/q| i64) (|:/*/*/| i64) (|:/**/*/| i64) (|:*/*| i64)))) -> i64 10)\n", "(def run-bor () -> i64 10)\n")
	forms := alTail(xarParseLisp(src))
	rs := xarStMRs(src, forms, "rust", nil)
	goS := xarStMRs(src, forms, "go", nil)
	cpp := xarStMRs(src, forms, "cpp", nil)
	sw := xarStMRs(src, forms, "swift", nil)
	kt := xarStMRs(src, forms, "kotlin", nil)
	unitOk := (alEqual(xarCppSanitizeComment(":p/*/q", true), ":p/ * /q") &&
		alEqual(xarCppSanitizeComment(":/*/*/", true), ":/ * / * /") &&
		alEqual(xarCppSanitizeComment(":/**/*/", true), ":/ ** / * /") &&
		alEqual(xarCppSanitizeComment(":*/*", true), ":* / *"))
	txtOk := alAnd(
		unitOk,
		func() any {
			return alAnd(
				xarHasAll(rs, ":p/ * /q: i64", ":* / *: i64", ":* /: i64"),
				func() any {
					return alAnd(
						xarHasAll(goS, ":p/ * /q int64", ":* / * int64", ":* / int64"),
						func() any {
							return alAnd(
								xarHasAll(cpp, ":p/ * /q: int64_t", ":* / *: int64_t", ":* /: int64_t"),
								func() any {
									return alAnd(
										xarHasAll(sw, ":p/ * /q: Int64", ":* / *: Int64", ":* /: Int64"),
										func() any {
											return alAnd(
												xarHasAll(kt, ":p/ * /q: Long", ":* / *: Long", ":* /: Long"),
												func() any {
													return ((!(alTruthy(xarStrContainsP(rs, ":p/ */q")))) &&
														(!(alTruthy(xarStrContainsP(goS, ":p/ */q")))) &&
														(!(alTruthy(xarStrContainsP(cpp, ":p/ */q")))) &&
														(!(alTruthy(xarStrContainsP(sw, ":p/ */q")))) &&
														(!(alTruthy(xarStrContainsP(kt, ":p/ */q")))))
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
	fGo := xarPathJoin(td, "t21b_reccmt.go")
	_wg := writeFile(fGo, goS)
	gfOk := func() any {
		ok, _ := xarValidateGo(fGo)
		return ok
	}()
	_ug := xarSafeUnlink(fGo)
	cppOk := xarT21bRunCpp(td, cpp, "10")
	rsPre := "use std::collections::HashMap;\n#[derive(Clone, Eq, PartialEq, Hash)] struct Val;\n"
	rsOk := xarT18StRunRust(
		td,
		"t21b_reccmt",
		rsPre,
		rs,
		"fn main() { println!(\"{}\", run_bor()); }\n",
		"10",
	)
	return (alTruthy(txtOk) && alTruthy(gfOk) && alTruthy(cppOk) && alTruthy(rsOk))
}

// Syntax/type-check the live Swift and Kotlin borrow views when their optional compilers exist, else emit `[SKIP]`.
// local
// !caps: (!io !fs !exec)
func xarT21bCheckSwiftKotlin(td any, sw string, kt string) bool {
	swb := xarWhichCached("swiftc", td)
	swOk := func() any {
		if alEqual(swb, "") {
			xarSkip("swiftc", "t21b-borrows swiftc", alCat(td, "/x"))
			return true
		} else {
			p := xarPathJoin(td, "t21b_bor.swift")
			_w := writeFile(p, sw)
			r := sysExec([]any{swb, "-typecheck", p}, "")
			xarSafeUnlink(p)
			return (alHead(r) == 0)
		}
	}()
	ktb := xarWhichCached("kotlinc", td)
	ktOk := func() any {
		if alEqual(ktb, "") {
			xarSkip("kotlinc", "t21b-borrows kotlinc", alCat(td, "/x"))
			return true
		} else {
			p := xarPathJoin(td, "t21b_bor.kt")
			jar := xarPathJoin(td, "t21b_bor.jar")
			_w := writeFile(p, kt)
			r := sysExec([]any{ktb, p, "-d", jar}, "")
			xarSafeUnlink(p)
			xarSafeUnlink(jar)
			return (alHead(r) == 0)
		}
	}()
	return (alTruthy(swOk) && alTruthy(ktOk))
}

// Run live host toolchain checks on the rendered borrow views (`python3`, `node`, `tsc`, `rustc`, `g++`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
// local
// !caps: (!io !fs !exec)
func xarT21bCheckToolchains(td any, py string, js string, ts string, rs string, cpp string, goS string, erl string, sw string, kt string) bool {
	pyOk := xarT18StRunPy(td, "t21b-borrows", py, "print(run_bor())", "48", true)
	fJs := xarPathJoin(td, "t21b_bor.js")
	_wj := writeFile(fJs, js)
	jsOk := func() any {
		ok, _ := xarValidateJs(fJs)
		return ok
	}()
	_uj := xarSafeUnlink(fJs)
	tsOk := func() any {
		ok, _ := xarT15TestCheckTsc(td, "t21b_bor", ts)
		return ok
	}()
	rsTail := "fn main() { println!(\"{}\", run_bor()); }\n"
	rsOk := xarT18StRunRust(td, "t21b_bor", "", rs, rsTail, "48")
	rsxSrc := xarT21bRustExtraSrc()
	rsxOut := xarStMRs(rsxSrc, alTail(xarParseLisp(rsxSrc)), "rust", nil)
	rsxOk := alAnd(
		xarHasAll(rsxOut, "sum_slice(&p_2, -1)", "al_vec_ref(p, -1)"),
		func() any {
			return xarT18StRunRust(
				td,
				"t21b_bor_extra",
				"",
				rsxOut,
				"fn main() { println!(\"{}\", run_rs_bor()); }\n",
				"67",
			)
		},
	)
	cppOk := xarT21bRunCpp(td, cpp, "48")
	fGo := xarPathJoin(td, "t21b_bor.go")
	_wg := writeFile(fGo, goS)
	gfOk := func() any {
		ok, _ := xarValidateGo(fGo)
		return ok
	}()
	_ug := xarSafeUnlink(fGo)
	goxSrc := xarT21bGoLiveSrc()
	goxOut := xarStMRs(goxSrc, alTail(xarParseLisp(goxSrc)), "go", nil)
	goOk := alAnd(
		gfOk,
		func() any {
			return xarT18StRunGo(
				td,
				"t21bbor",
				goxOut,
				"fmt.Println(runGoBor([]int64{10, 20, 30}, []int64{7, 8}))",
				"8",
			)
		},
	)
	fErl := xarPathJoin(td, "alien_mod.erl")
	_we := writeFile(fErl, erl)
	erlOk := func() any {
		ok, _ := xarValidateErl(fErl, td)
		return ok
	}()
	_ue := xarSafeUnlink(fErl)
	skOk := xarT21bCheckSwiftKotlin(td, sw, kt)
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
									return alAnd(
										rsxOk,
										func() any {
											return alAnd(
												cppOk,
												func() any {
													return alAnd(goOk, func() any { return alAnd(erlOk, func() any { return skOk }) })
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
	if (!alTruthy(ok)) {
		print(alCat("  t21b-borrows tc flags: py=", alStr(pyOk), " js=", alStr(jsOk), " ts=", alStr(tsOk), " rs=", alStr(rsOk), " rsx=", alStr(rsxOk), " cpp=", alStr(cppOk), " gf=", alStr(gfOk), " go=", alStr(goOk), " erl=", alStr(erlOk), " sk=", alStr(skOk)))
	}
	return ok
}

// Wave-T21 Pillar B render check: idiomatic `&T` borrow views across all 9 targets, exact compact round-trip,
// and live toolchain verification (`rustc`, `g++ -std=c++20`, `tsc`, `python3`, `node`, `gofmt`/`go`, `erlc`, `swiftc`, `kotlinc`).
// !caps: (!io !fs !exec !try)
func xarStT18cBorrows(td any) bool {
	sa := xarT21bAllTypesSrc()
	fa := alTail(xarParseLisp(sa))
	py := xarStMRs(sa, fa, "py", nil)
	ts := xarStMRs(sa, fa, "ts", nil)
	rs := xarStMRs(sa, fa, "rust", nil)
	cpp := xarStMRs(sa, fa, "cpp", nil)
	goS := xarStMRs(sa, fa, "go", nil)
	sw := xarStMRs(sa, fa, "swift", nil)
	kt := xarStMRs(sa, fa, "kotlin", nil)
	erl := xarStMRs(sa, fa, "erl", nil)
	cpt := xarStMRcmpSrc(sa, fa, map[any]any{})
	pOk := xarT21bChkPrimary(py, ts, rs, cpp)
	sOk := xarT21bChkSecondary(goS, sw, kt, erl, cpt)
	sl := xarT21bLiveSrc()
	fl := alTail(xarParseLisp(sl))
	tcOk := xarT21bCheckToolchains(
		td,
		xarStMRs(sl, fl, "py", nil),
		xarStMRs(sl, fl, "js", nil),
		xarStMRs(sl, fl, "ts", nil),
		xarStMRs(sl, fl, "rust", nil),
		xarStMRs(sl, fl, "cpp", nil),
		xarStMRs(sl, fl, "go", nil),
		xarStMRs(sl, fl, "erl", nil),
		xarStMRs(sl, fl, "swift", nil),
		xarStMRs(sl, fl, "kotlin", nil),
	)
	nestOk := xarT21bChkCppNested(td)
	scmtOk := xarT21bChkSymCmt(td)
	rcmtOk := xarT21bChkRecCmt(td)
	ok := alAnd(
		pOk,
		func() any {
			return alAnd(
				sOk,
				func() any {
					return alAnd(
						tcOk,
						func() any {
							return alAnd(nestOk, func() any { return alAnd(scmtOk, func() any { return rcmtOk }) })
						},
					)
				},
			)
		},
	)
	return xarStReport(
		"t21b-borrow-views (9 views + compact + live toolchains)",
		ok,
		func() any { if alTruthy(ok) { return "all 9 idiomatic &T views, compact round-trip, Rust &arg/re-lend/slice-idx, nested C++ const&, sym-cmt/rec-cmt sanitize, and live toolchains OK" }; return alCat("primary=", alStr(pOk), " secondary=", alStr(sOk), " toolchains=", alStr(tcOk), " cpp-nested=", alStr(nestOk), " sym-cmt=", alStr(scmtOk), " rec-cmt=", alStr(rcmtOk)) }(),
	)
}

