// [Alien pure view (go) | 9 fns, 0 structs | 5 effectful]
// effects: sys-exec=5
package alien

// Alien semantics helpers used below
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
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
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
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Render Alien source string `src` to `lang` (`compact-src` / `compact-ast` supported).
// local
func xarT21aTestRender(src string, lang string) string {
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		panic(alCat("t21a-test parse error: ", alTail(pres)))
	} else {
		forms := alTail(pres)
		if alEqual(lang, "compact-src") {
			return xarStMRcmpSrc(src, forms, map[any]any{})
		} else if alEqual(lang, "compact-ast") {
			return xarStMRcmp(forms, "", map[any]any{})
		} else {
			return xarStMRs(src, forms, lang, nil)
		}
	}
}

// True when none of `needles` occurs in `hay`.
// local
func xarT21aHasNone(hay string, needles any) bool {
	if (needles == nil) {
		return true
	} else if alTruthy(xarStrContainsP(hay, alHead(needles))) {
		return nil
	} else {
		return xarT21aHasNone(hay, alTail(needles))
	}
}

// Compile and execute a rendered Go program with a custom `main` driver body, reporting `[SKIP]` if `go` is absent.
// local
// !caps: (!io !fs !exec)
func xarT21aRunGo(td any, tag string, src string, driver string, want string) bool {
	gob := xarWhichCached("go", alCat(td, "/x"))
	if alEqual(gob, "") {
		xarSkip("go", alCat(tag, " go build"), alCat(td, "/x"))
		return true
	} else {
		pkgLine := "package alien\n"
		pos := stringFind(src, pkgLine, 0)
		hdr := alCat("package main\nimport \"fmt\"\nfunc main() { ", driver, " }\n")
		full := func() any { if (pos >= 0) { return alCat(alSub(src, 0, pos), hdr, alSub(src, alWrap((pos + alLen(pkgLine))), alLen(src))) }; return src }()
		gp := xarPathJoin(td, alCat(tag, "_main.go"))
		bin := xarPathJoin(td, alCat(tag, "_bin"))
		writeFile(gp, full)
		bres := sysExec([]any{gob, "build", "-o", bin, gp}, "")
		xarSafeUnlink(gp)
		if (!(alHead(bres) == 0)) {
			xarSafeUnlink(bin)
			return nil
		} else {
			rres := sysExec([]any{bin}, "")
			xarSafeUnlink(bin)
			return ((alHead(rres) == 0) && alEqual(xarTrim(alHead(alTail(rres))), want))
		}
	}
}

// Run `tsc --noEmit` on `ts` when `tsc` is installed, reporting `[SKIP]` otherwise.
// local
// !caps: (!io !fs !exec)
func xarT21aCheckTsc(td any, stem string, ts string) bool {
	tsc := xarWhichCached("tsc", td)
	if alEqual(tsc, "") {
		xarSkip("tsc", alCat("t21a ", stem, " ts"), alCat(td, "/x"))
		return true
	} else {
		fp := xarPathJoin(td, alCat(stem, ".ts"))
		writeFile(fp, ts)
		r := sysExec([]any{tsc, "--noEmit", "--strict", "--target", "ES2022", fp}, "")
		xarSafeUnlink(fp)
		return (alHead(r) == 0)
	}
}

// Run `swiftc -parse` when `swiftc` is installed, reporting `[SKIP]` otherwise.
// local
// !caps: (!io !fs !exec)
func xarT21aCheckSwift(td any, stem string, code string) bool {
	sw := xarWhichCached("swiftc", td)
	if alEqual(sw, "") {
		xarSkip("swiftc", alCat("t21a ", stem, " swift"), alCat(td, "/x"))
		return true
	} else {
		fp := xarPathJoin(td, alCat(stem, ".swift"))
		writeFile(fp, code)
		r := sysExec([]any{sw, "-parse", fp}, "")
		xarSafeUnlink(fp)
		return (alHead(r) == 0)
	}
}

// Run `kotlinc` when installed, reporting `[SKIP]` otherwise.
// local
// !caps: (!io !fs !exec)
func xarT21aCheckKotlin(td any, stem string, code string) bool {
	kt := xarWhichCached("kotlinc", td)
	if alEqual(kt, "") {
		xarSkip("kotlinc", alCat("t21a ", stem, " kotlin"), alCat(td, "/x"))
		return true
	} else {
		fp := xarPathJoin(td, alCat(stem, ".kt"))
		jar := xarPathJoin(td, alCat(stem, ".jar"))
		writeFile(fp, code)
		r := sysExec([]any{kt, fp, "-d", jar}, "")
		xarSafeUnlink(fp)
		xarSafeUnlink(jar)
		return (alHead(r) == 0)
	}
}

// Canonical Section 2.1 / 8.2 newtype fixture covering primitive, custom-field, string, heap, affine, refined, and generic
// newtypes, plus a `&Scores` borrow of a plain heap newtype.
// local
func xarT21aFixtureSrc() string {
	return alCat("(newtype UserId i64)\n", "(newtype Price f64 amount)\n", "(newtype Name str)\n", "(newtype Scores (vec i64))\n", "(newtype Buf (!vec i64))\n", "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(newtype (Tagged a) a)\n", "(def add-ids ((a UserId) (b UserId)) -> UserId\n", "  (make-userid (+ (userid-val a) (userid-val b))))\n", "(def bump-price ((p Price)) -> f64\n", "  (f64+ (price-amount p) 1.5))\n", "(def unwrap-tag ((t (Tagged i64))) -> i64\n", "  (tagged-val t))\n", "(def first-score ((s &Scores)) -> i64\n", "  (if (> (vec-len (scores-val s)) 0) 1 0))\n", "(def run-nt () -> i64\n", "  (+ (userid-val (add-ids (make-userid 20) (make-userid 22)))\n", "     (unwrap-tag (make-tagged 0))))\n")
}

// Check exact Section 8.2 text expectations and absence of broken `newtype(` calls across all 9 views.
// local
func xarT21aTextOk(py string, js string, ts string, rs string, go_ string, cpp string, sw string, kt string, erl string) bool {
	noBroken := []any{"newtype(", "al_toplevel"}
	return (alTruthy(xarT15TestHasList(
			py,
			[]any{
				"from typing import Any, NewType",
				"UserId = NewType(\"UserId\", int)",
				"Price = NewType(\"Price\", float)",
				"UserId(",
			},
		)) &&
		alTruthy(xarT21aHasNone(py, noBroken)) &&
		alTruthy(xarT15TestHasList(js, []any{"@typedef {bigint} UserId", "@typedef {number} Price"})) &&
		alTruthy(xarT21aHasNone(js, noBroken)) &&
		alTruthy(xarT15TestHasList(
			ts,
			[]any{
				"type UserId = bigint & { readonly __brand: \"UserId\" };",
				"type Price = number & { readonly __brand: \"Price\" };",
				"type Tagged<A> = A & { readonly __brand: \"Tagged\" };",
				"as UserId)",
				"as bigint)",
			},
		)) &&
		alTruthy(xarT21aHasNone(ts, noBroken)) &&
		alTruthy(xarT15TestHasList(
			rs,
			[]any{
				"#[repr(transparent)]\n#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]\npub struct UserId(pub i64);",
				"#[repr(transparent)]\n#[derive(Clone, Copy, Debug, PartialEq)]\npub struct Price(pub f64);",
				"#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq, Eq, Hash)]\npub struct Name(pub String);",
				"#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq)]\npub struct Scores(pub Vec<i64>);",
				"#[repr(transparent)]\n#[derive(Debug)]\npub struct Buf(pub Vec<i64>);",
				"#[repr(transparent)]\n#[derive(Clone, Debug, PartialEq)]\npub struct Tagged<A>(pub A);",
				"pub fn first_score(s: &Scores) -> i64",
				"UserId(",
				".0",
			},
		)) &&
		alTruthy(xarT21aHasNone(rs, noBroken)) &&
		alTruthy(xarT15TestHasList(
			go_,
			[]any{
				"type UserId int64",
				"type Price float64",
				"type Tagged[A any] struct{ Val A }",
				"UserId(",
				"int64(",
				".Val",
			},
		)) &&
		alTruthy(xarT21aHasNone(go_, noBroken)) &&
		alTruthy(xarT15TestHasList(
			cpp,
			[]any{
				"struct UserId { int64_t val; bool operator==(const UserId&) const = default; };",
				"struct Price { double amount; bool operator==(const Price&) const = default; };",
				"struct Tagged { A val; bool operator==(const Tagged&) const = default; };",
				"UserId{",
				".val",
				".amount",
			},
		)) &&
		alTruthy(xarT21aHasNone(cpp, noBroken)) &&
		alTruthy(xarT15TestHasList(
			sw,
			[]any{
				"struct UserId: Hashable { var val: Int64 }",
				"struct Price: Equatable { var amount: Double }",
				"struct Tagged<A> { var val: A }",
				"UserId(val: ",
				".val",
				".amount",
			},
		)) &&
		alTruthy(xarT21aHasNone(sw, noBroken)) &&
		alTruthy(xarT15TestHasList(
			kt,
			[]any{
				"@JvmInline value class UserId(val `val`: Long)",
				"@JvmInline value class Price(val amount: Double)",
				"@JvmInline value class Tagged<A>(val `val`: A)",
				"UserId(",
				".`val`",
				".amount",
			},
		)) &&
		alTruthy(xarT21aHasNone(kt, noBroken)) &&
		alTruthy(xarT15TestHasList(
			erl,
			[]any{
				"-opaque userid() :: integer().",
				"-opaque price() :: float().",
				"-opaque tagged(A) :: A.",
			},
		)) &&
		alTruthy(xarT21aHasNone(erl, noBroken)))
}

// Run live toolchain compilation/execution checks on all 9 rendered views + compact verbatim + `->>` mirror.
// !caps: (!io !fs !exec !try)
func xarT21aTestRun(td any) bool {
	src := xarT21aFixtureSrc()
	py := xarT21aTestRender(src, "py")
	js := xarT21aTestRender(src, "js")
	ts := xarT21aTestRender(src, "ts")
	rs := xarT21aTestRender(src, "rust")
	go_ := xarT21aTestRender(src, "go")
	cpp := xarT21aTestRender(src, "cpp")
	sw := xarT21aTestRender(src, "swift")
	kt := xarT21aTestRender(src, "kotlin")
	erl := xarT21aTestRender(src, "erl")
	csrc := xarT21aTestRender(src, "compact-src")
	cast := xarT21aTestRender(src, "compact-ast")
	txtOk := xarT21aTextOk(py, js, ts, rs, go_, cpp, sw, kt, erl)
	cmpOk := alAnd(
		xarT15TestHasList(csrc, []any{"(newtype UserId i64)", "(make-userid 20)", "(userid-val a)"}),
		func() any {
			return xarT15TestHasList(cast, []any{"(newtype userid i64)", "(make-userid 20)", "(userid-val a)"})
		},
	)
	thOk := alAnd(
		xarThreadBadHeadP("newtype"),
		func() any {
			return alAnd(
				xarThreadBadHeadP("pack-dyn"),
				func() any {
					return alAnd(
						xarThreadBadHeadP("quasiquote"),
						func() any {
							return alAnd(
								xarThreadBadHeadP("unquote"),
								func() any {
									return alAnd(
										xarThreadBadHeadP("unquote-splicing"),
										func() any {
											return xarThreadBadHeadP("defmacro")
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
	pyOk := xarStRunPy(td, "t21a py", py, "print(run_nt())", "42")
	jsOk := xarStRunJs(td, "t21a js", js, "console.log(runNt().toString());", "42")
	tsOk := xarT21aCheckTsc(td, "t21a_nt", ts)
	rsOk := xarStRunRust(td, "t21a_rs", rs, "fn main() { println!(\"{}\", run_nt()); }\n", "42")
	goOk := xarT21aRunGo(td, "t21ant", go_, "fmt.Println(runNt())", "42")
	cppOk := xarStRunCppOne(
		td,
		"t21a_cpp",
		cpp,
		"#include <iostream>\nint main() { std::cout << run_nt() << \"\\n\"; return 0; }\n",
		"42",
	)
	erlOk := xarStRunErl(td, "t21a erl", erl, "alien_mod:run_nt()", "42")
	swOk := alAnd(xarStSkBalancedP(sw), func() any { return xarT21aCheckSwift(td, "t21a_nt", sw) })
	ktOk := alAnd(xarStSkBalancedP(kt), func() any { return xarT21aCheckKotlin(td, "t21a_nt", kt) })
	allOk := alAnd(
		txtOk,
		func() any {
			return alAnd(
				cmpOk,
				func() any {
					return alAnd(
						thOk,
						func() any {
							return alAnd(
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
																goOk,
																func() any {
																	return alAnd(
																		cppOk,
																		func() any {
																			return alAnd(erlOk, func() any { return alAnd(swOk, func() any { return ktOk }) })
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
		"t21a-newtype-all-targets",
		allOk,
		func() any { if alTruthy(allOk) { return "all 9 targets + compact verbatim + Rust derives + Go u.Val + Kotlin value class + live toolchain checks ok" }; return alCat("txt=", alStr(txtOk), " cmp=", alStr(cmpOk), " th=", alStr(thOk), " py=", alStr(pyOk), " js=", alStr(jsOk), " ts=", alStr(tsOk), " rs=", alStr(rsOk), " go=", alStr(goOk), " cpp=", alStr(cppOk), " erl=", alStr(erlOk), " sw=", alStr(swOk), " kt=", alStr(ktOk)) }(),
	)
}

