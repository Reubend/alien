// [Alien pure view (go) | 82 fns, 0 structs | 36 effectful]
// effects: sys-exec=14
package alien

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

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
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alVecFromList(xs any) []any {
	if s, ok := xs.([]any); ok {
		out := make([]any, len(s))
		copy(out, s)
		return out
	}
	var out []any
	for p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {
		out = append(out, p.Head)
		xs = p.Tail
	}
	return out
}
func alVecSum(v any) any {
	switch xs := v.(type) {
	case []float64:
		var s float64
		for _, x := range xs {
			s += x
		}
		return s
	case []float32:
		var s float64
		for _, x := range xs {
			s += float64(x)
		}
		return s
	case []int64:
		var s int64
		for _, x := range xs {
			s += x
		}
		return s
	case []int32:
		var s int64
		for _, x := range xs {
			s += int64(x)
		}
		return s
	case []uint8:
		var s int64
		for _, x := range xs {
			s += int64(x)
		}
		return s
	case []any:
		var sf float64
		var si int64
		isF := false
		for _, e := range xs {
			switch n := e.(type) {
			case float64:
				if !isF {
					sf = float64(si)
					isF = true
				}
				sf += n
			case int64:
				if isF {
					sf += float64(n)
				} else {
					si += n
				}
			case int:
				if isF {
					sf += float64(n)
				} else {
					si += int64(n)
				}
			}
		}
		if isF {
			return sf
		}
		return si
	default:
		return int64(0)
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
func alList(xs ...any) []any { return xs }
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alUnquote(x any) any { return x }
func alValues(xs ...any) []any { return xs }

// Wave 2 typing parity: explicit fn type params, type aliases (concrete/generic/module-scoped/phantom),
// and checked `(fn () R)` / `(fn (A B) R)` across all 7 targets with live python3, node, gofmt, and erlc.
// !caps: (!io !fs !exec)
func xarStWave2Typing(td any) any {
	src := alCat(";; Integer score alias.\n", "(type Score i64)\n", ";; String-to-i64 environment map.\n", "(type Env (map str i64))\n", "(type (Table v) (map str v))\n", "(type Thunk (fn () i64))\n", "(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n", "(type (Phantom v) i64)\n", ";; Swap the two elements of a pair.\n", "(def (swap a b) ((p (pair a b))) -> (pair b a)\n", "  (cons (cdr p) (car p)))\n", "(def- (id t) ((x t)) -> t\n", "  (let (((y t) x)) y))\n", "(defun (apply-fn a b) ((f (fn (a) b)) (x a)) -> b\n", "  (f x))\n", "(defun-local (const-fn a b) ((x a) (y b)) -> a\n", "  x)\n", "(def run-thunk ((f (fn () i64))) -> Score\n", "  (f))\n", "(def combine2 ((f (fn (i64 str) bool)) (n i64) (s str)) -> bool\n", "  (f n s))\n", "(def (map-head a b) ((xs (list a)) (f (fn (a) b))) -> (list b)\n", "  (list (f (car xs))))\n", "(def lookup-score ((e Env) (k str)) -> Score\n", "  (map-get-or e k 0))\n", "(def pvec-erl-ops ((p (pvec i64))) -> i64\n", "  (if (pvecp p) (+ (pvec-len p) (pvec-ref p 0)) 0))\n", "(module PolyMod\n", "  (export mswap mid BoxTable)\n", "  (type (BoxTable v) (map str v))\n", "  ;; Module-scoped generic swap.\n", "  (def (mswap a b) ((p (pair a b))) -> (pair b a)\n", "    (cons (cdr p) (car p)))\n", "  (def (mid a) ((x a)) -> a x))\n", "(def use-mod ()\n", "  (list (apply-fn (lambda (n) (+ n 1)) 41)\n", "        (const-fn 7 \"ok\")\n", "        (run-thunk (lambda () 99))\n", "        (id 5)\n", "        (PolyMod/mid 20)))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("wave2-typing-all-langs", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRenderSrc(
			src,
			forms,
			py("py")(
				js("js"),
				ts("ts"),
				rs("rust"),
				goOut(_go),
				erlOut("erl"),
				cmpSrc(_cmpSrc),
				cmpAst(_cmp),
			),
			xarWithPyJsCheck(
				td,
				"w2ty",
				py,
				js,
				pySynOk,
				pySynErr,
				jsSynOk,
				jsSynErr,
				xarStMWithVal(
					td,
					(goFmtOk(goFmtErr, "w2_typing.go", goOut, "go"))(erlcOk(erlcErr, "alien_mod.erl", erlOut, "erl")),
					func() any {
						pyb := xarWhichCached("python3", td)
						nodeb := xarWhichCached("node", td)
						pyWant := "[42, 7, 99, 5, 20]"
						jsWant := "42,7,99,5,20"
						pyRun, pyDet := xarExecExpect(
						"python3",
						pyb,
						[]any{pyb, "-"},
						alCat(py, "\nprint(use_mod())\n"),
						pyWant,
						"wave2-typing python",
						alCat(td, "/x"),
					)
						jsRun, jsDet := xarExecExpect(
						"node",
						nodeb,
						[]any{nodeb, "-"},
						alCat(js, "\nconsole.log(useMod().map(String).join(','));\n"),
						jsWant,
						"wave2-typing node",
						alCat(td, "/x"),
					)
						pyChk := xarHasAll(
							py,
							"# Integer score alias.\ntype Score = int",
							"# String-to-i64 environment map.\ntype Env = dict[str, int]",
							"type Table[V] = dict[str, V]",
							"type Thunk = Callable[[], int]",
							"type Mapper[A, B] = Callable[[list[A], Callable[[A], B]], list[B]]",
							"# Swap the two elements of a pair.\ndef swap[A, B](p: tuple[A, B]) -> tuple[B, A]:",
							"def id[T](x: T) -> T:",
							"y: T = x",
							"def apply_fn[A, B](f: Callable[[A], B], x: A) -> B:",
							"def run_thunk(f: Callable[[], int]) -> Score:",
							"def combine2(f: Callable[[int, str], bool], n: int, s: str) -> bool:",
							"type Polymod__BoxTable[V] = dict[str, V]",
							"def polymod__mswap[A, B](p: tuple[A, B]) -> tuple[B, A]:",
							"polymod__mid(",
						)
						jsChk := xarHasAll(
							js,
							"/** @typedef {bigint} Score */",
							"/** @typedef {ReadonlyMap<string, bigint>} Env */",
							"/** @template V @typedef {ReadonlyMap<string, V>} Table */",
							"/** @template A, B @param {[A, B]} p @returns {[B, A]} */\nfunction swap(p)",
							"/** @template T @param {T} x @returns {T} */\nfunction id(x)",
							"/** @template V @typedef {ReadonlyMap<string, V>} Polymod__BoxTable */",
							"/** @template A, B @param {[A, B]} p @returns {[B, A]} */\nfunction polymod__mswap(p)",
						)
						tsChk := xarHasAll(
							ts,
							"export type Score = bigint;",
							"export type Env = ReadonlyMap<string, bigint>;",
							"export type Table<V> = ReadonlyMap<string, V>;",
							"export type Thunk = (() => bigint);",
							"export type Mapper<A, B> = ((a0: readonly A[], a1: ((a0: A) => B)) => readonly B[]);",
							"export function swap<A, B>(p: [A, B]): [B, A]",
							"function id<T>(x: T): T",
							"const y: T = x;",
							"export function runThunk(f: (() => bigint)): Score",
							"export function combine2(f: ((a0: bigint, a1: string) => boolean), n: bigint, s: string): boolean",
							"export namespace polymod",
							"export type BoxTable<V> = ReadonlyMap<string, V>;",
							"export function mswap<A, B>(p: [A, B]): [B, A]",
						)
						rsChk := xarHasAll(
							rs,
							"pub type Score = i64;",
							"pub type Env = HashMap<String, i64>;",
							"pub type Table<V> = HashMap<String, V>;",
							"pub type Thunk = Box<dyn Fn() -> i64>;",
							"pub type Mapper<A, B> = Box<dyn Fn(Vec<A>, Box<dyn Fn(A) -> B>) -> Vec<B>>;",
							"pub fn swap<A, B>(p: (A, B)) -> (B, A)",
							"fn id<T>(x: T) -> T",
							"let y: T = x;",
							"pub fn run_thunk(f: impl Fn() -> i64) -> Score",
							"pub fn combine2(f: impl Fn(i64, String) -> bool, n: i64, s: String) -> bool",
							"pub mod polymod",
							"pub type BoxTable<V> = HashMap<String, V>;",
							"pub fn mswap<A, B>(p: (A, B)) -> (B, A)",
						)
						goChk := xarHasAll(
							goOut,
							"type Score = int64",
							"type Env = map[string]int64",
							"type Table[V any] = map[string]V",
							"type Thunk = func() int64",
							"type Mapper[A any, B any] = func([]A, func(A) B) []B",
							"func swap[A any, B any](p struct{ Head A; Tail B }) struct{ Head B; Tail A }",
							"func id[T any](x T) T",
							"func runThunk(f func() int64) Score",
							"func combine2(f func(int64, string) bool, n int64, s string) bool",
							"type Polymod__BoxTable[V any] = map[string]V",
							"func polymod__mswap[A any, B any](p struct{ Head A; Tail B }) struct{ Head B; Tail A }",
						)
						erlChk := xarHasAll(
							erlOut,
							"-export_type([score/0, env/0, table/1, thunk/0, mapper/2, phantom/1, polymod__boxtable/1]).",
							"-type score() :: integer().",
							"-type env() :: #{string() => integer()}.",
							"-type table(V) :: #{string() => V}.",
							"-type thunk() :: fun(() -> integer()).",
							"-type mapper(A, B) :: fun((list(A), fun((A) -> B)) -> list(B)).",
							"-type phantom(_V) :: integer().",
							"-type polymod__boxtable(V) :: #{string() => V}.",
							"-spec swap({A, B}) -> {B, A}.",
							"-spec id(T) -> T.",
							"-spec run_thunk(fun(() -> integer())) -> score().",
							"-spec combine2(fun((integer(), string()) -> boolean()), integer(), string()) -> boolean().",
							"polymod__mswap/1",
							"-spec polymod__mswap({A, B}) -> {B, A}.",
							"al_vecp(P)",
							"al_len(P)",
							"al_at(P, 0)",
						)
						cmpSrcOk := alAnd(
							(!(alHead(xarParseLisp(cmpSrc)) == nil)),
							func() any {
								return xarStMChk(
									cmpSrc,
									_has(
										"(type Score i64)",
										"(type Env (map str i64))",
										"(type (Table v) (map str v))",
										"(type Thunk (fn () i64))",
										"(def (swap a b) ((p (pair a b))) -> (pair b a)",
										"(def- (id t) ((x t)) -> t",
										"(def (apply-fn a b) ((f (fn (a) b)) (x a)) -> b",
										"(def- (const-fn a b) ((x a) (y b)) -> a",
									),
									_no("(defun ", "(defun-local "),
								)
							},
						)
						cmpAstOk := alAnd(
							(!(alHead(xarParseLisp(cmpAst)) == nil)),
							func() any {
								return xarStMChk(
									cmpAst,
									_has(
										"(type score i64)",
										"(type env (map str i64))",
										"(type (table v) (map str v))",
										"(type thunk (fn () i64))",
										"(def (swap a b)",
										"(def- (id t)",
										"(def (apply-fn a b)",
										"(def- (const-fn a b)",
									),
									_no("(fn nil ", "(defun ", "(defun-local "),
								)
							},
						)
						ok := alAnd(
							pySynOk,
							func() any {
								return alAnd(
									jsSynOk,
									func() any {
										return alAnd(
											goFmtOk,
											func() any {
												return alAnd(
													erlcOk,
													func() any {
														return alAnd(
															pyRun,
															func() any {
																return alAnd(
																	jsRun,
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
																								return alAnd(
																									rsChk,
																									func() any {
																										return alAnd(
																											goChk,
																											func() any {
																												return alAnd(erlChk, func() any { return alAnd(cmpSrcOk, func() any { return cmpAstOk }) })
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
						edgeOk, edgeErr := xarStWave2EdgeChecks(td)
						allOk := alAnd(ok, func() any { return edgeOk })
						return xarStReport(
							"wave2-typing-all-langs",
							allOk,
							func() any {
								if alTruthy(allOk) {
									return alCat("fn type params, type aliases (concrete/generic/module/phantom/nested/edge), (fn () R)/(fn (A B) R) across py/js/ts/rust/go/erl/compact + python3/node/gofmt/erlc ok", xarLiveSkipNote(pyDet, jsDet))
								} else {
									return alCat(xarStMOkstrs(
										"py_syn"(pySynOk, pySynErr),
										"js_syn"(jsSynOk, jsSynErr),
										"gofmt"(goFmtOk, goFmtErr),
										"erlc"(erlcOk, erlcErr),
									), " py_run=", func() any { if alTruthy(pyRun) { return "t" }; return alCat("nil:", pyDet) }(), " js_run=", func() any { if alTruthy(jsRun) { return "t" }; return alCat("nil:", jsDet) }(), xarStMFlags(
										"py"(pyChk),
										"js"(jsChk),
										"ts"(tsChk),
										"rs"(rsChk),
										"go"(goChk),
										"erl"(erlChk),
										"cmp_src"(cmpSrcOk),
										"cmp_ast"(cmpAstOk),
									), " ", edgeErr)
								}
							}(),
						)
					}(),
				),
			),
		)
	}
}

// Sol-1 + Rev-H1: CLI compact stdout must preserve EOF-only `#!` (exact bytes 23 21) on pipe, file, compound redirect, unlinked fd (0 files created), and socketpair.
// !caps: (!io !fs !exec !try)
func xarStSol1ShebangEof(td any) any {
	selfR := xaTry(
		func() any {
			return sysReadlink("/proc/self/exe")
		},
	)
	selfExe := func() any { if (alEq(alAt(selfR, 0), alSym("ok")) && stringp(alAt(selfR, 1)) && (alLen(alAt(selfR, 1)) > 0)) { return alAt(selfR, 1) }; return alHead(sysArgv()) }()
	fSb := xarPathJoin(td, "shebang.aln")
	fOut := xarPathJoin(td, "out.bin")
	fCmp := xarPathJoin(td, "cmp.bin")
	uDir := xarPathJoin(td, "u")
	_w := writeFile(fSb, "#!")
	_mu := sysMkdir(uDir)
	rPipe := sysExec([]any{selfExe, "--lang", "compact", "--file", fSb}, "")
	rFile := sysExec(
		[]any{"/bin/sh", "-c", "\"$1\" --lang compact --file \"$2\" > \"$3\"", "_", selfExe, fSb, fOut},
		"",
	)
	fileBytes := func() any { if (alHead(rFile) == 0) { return readFile(fOut) }; return "" }()
	rCmp := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"(\"$1\" --lang compact --file \"$2\"; printf 'AFTER\\n') > \"$3\"",
			"_",
			selfExe,
			fSb,
			fCmp,
		},
		"",
	)
	cmpBytes := func() any { if (alHead(rCmp) == 0) { return readFile(fCmp) }; return "" }()
	rUnlk := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"exec 3<>\"$3/t\"; rm -f -- \"$3/t\"; \"$1\" --lang compact --file \"$2\" >&3 || exit 1; cat /proc/self/fd/3; exec 3>&-",
			"_",
			selfExe,
			fSb,
			uDir,
		},
		"",
	)
	uEntries := sysReaddir(uDir)
	rSock := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"if command -v python3 >/dev/null 2>&1; then python3 -c 'import socket,subprocess,sys; a,b=socket.socketpair(); subprocess.run([sys.argv[1],\"--lang\",\"compact\",\"--file\",sys.argv[2]],stdout=b,check=True); b.close(); data=a.recv(64); a.close(); sys.exit(0 if data==b\"#!\" else 1)' \"$1\" \"$2\"; else exit 0; fi",
			"_",
			selfExe,
			fSb,
		},
		"",
	)
	ok := ((alHead(rPipe) == 0) &&
		alEqual(alHead(alTail(rPipe)), "#!") &&
		(alHead(rFile) == 0) &&
		alEqual(fileBytes, "#!") &&
		(alHead(rCmp) == 0) &&
		alEqual(cmpBytes, "#!AFTER\n") &&
		(alHead(rUnlk) == 0) &&
		alEqual(alHead(alTail(rUnlk)), "#!") &&
		(uEntries == nil) &&
		(alHead(rSock) == 0))
	return xarStReport(
		"sol-1-shebang-eof-stdout",
		ok,
		func() any { if alTruthy(ok) { return "compact CLI stdout preserves exact EOF-only #! bytes (23 21) on pipe, file, compound redirect, unlinked fd, and socketpair" }; return alCat("pipe=", formatSexp(alHead(alTail(rPipe))), " file=", formatSexp(fileBytes), " cmp=", formatSexp(cmpBytes), " unlk=", formatSexp(alHead(alTail(rUnlk))), " u-ent=", formatSexp(uEntries), " sock-rc=", alStr(alHead(rSock))) }(),
	)
}

// Regression check for N-23 (`defmacro` in Py/JS/TS/Rust), N-24 (TS hoisted ES `import` outside
// `export namespace` with docblock preservation & dedup), and N-25 (Rust typed `let`/`let*` of `fn`).
// !caps: (!io !fs !exec !try)
func xarStNeonN23N24N25(td any) any {
	srcMac := alCat(";; Top-level addition macro.\n", "(defmacro add-mac (a b) `(+ ,a ,b))\n", ";; Module with macros.\n", "(module m_mac\n", "  (import result)\n", "  (export try-it when-mac)\n", "  ;; Captures thunk error.\n", "  (defmacro try-it (thunk) `(from-try (xa-try ,thunk)))\n", "  ;; Conditional sequence macro.\n", "  (defmacro when-mac (c &rest body)\n", "    (cond\n", "      ((null body) `(if ,c nil nil))\n", "      (t `(if ,c (progn ,@body) nil)))))\n")
	srcMacRs := alCat(";; Typed top-level macro.\n", "(defmacro id-num ((x i64)) -> i64 x)\n", "(module m_typed\n", "  ;; Typed module macro.\n", "  (defmacro inc-num ((x i64)) -> i64 (+ x 1)))\n")
	srcTs := alCat(";; First module doc.\n", "(module mod_a\n", "  (import result)\n", "  (import str :as s)\n", "  (import path :only (join))\n", "  ;; Child doc after imports.\n", "  (def fa ((x str)) -> str (join (s/trim x) \"a\")))\n", ";; Second module doc.\n", "(module mod_b\n", "  (import str :as s)\n", "  (module inner_b\n", "    (import json :as j)\n", "    (def fb ((x str)) -> str (j/encode (s/trim x)))))\n")
	srcRsLet := alCat("(def fa ((g (fn (i64) i64))) -> (fn (i64) i64)\n", "  (let (((h (fn (i64) i64)) g)) h))\n", "(def fb ((g (fn (i64) i64))) -> (fn (i64) i64)\n", "  (let* (((h (fn (i64) i64)) g) ((k (fn (i64) i64)) h)) k))\n", "(def fc () -> i64\n", "  (let (((h (fn (i64) i64)) (lambda (x) (+ x 1)))) (funcall h 41)))\n", "(def fc-ret () -> (fn (i64) i64)\n", "  (let* (((h (fn (i64) i64)) (lambda (x) (+ x 1)))) h))\n", "(def fc-cap ((a i64)) -> i64\n", "  (par-let (((h (fn (i64) i64)) (lambda (x) (+ x a)))) (funcall h 41)))\n", "(type F1 (fn (i64) i64))\n", "(def fc-ho ((cb F1)) -> i64\n", "  (let (((h (fn ((fn (i64) i64) i64) i64)) (lambda (g x) (funcall g x))))\n", "    (funcall h cb 41)))\n", "(def fd1 ((xs (vec (fn (i64) i64)))) -> (vec (fn (i64) i64))\n", "  (let (((ys (vec (fn (i64) i64))) xs)) ys))\n", "(def fd2 ((xs (list (fn (i64) i64)))) -> (list (fn (i64) i64))\n", "  (let* (((ys (list (fn (i64) i64))) xs)) ys))\n", "(def fd3 ((p (pair (fn (i64) i64) i64))) -> (pair (fn (i64) i64) i64)\n", "  (let* (((q (pair (fn (i64) i64) i64)) p)) q))\n")
	pMac := xarParseLisp(srcMac)
	pMrs := xarParseLisp(srcMacRs)
	pTs := xarParseLisp(srcTs)
	pLet := xarParseLisp(srcRsLet)
	if ((alHead(pMac) == nil) ||
		(alHead(pMrs) == nil) ||
		(alHead(pTs) == nil) ||
		(alHead(pLet) == nil)) {
		return xarStReport("neon-n23-n24-n25", nil, "parse failure in regression test sources")
	} else {
		return xarStMRenderSrc(
			srcMac,
			alTail(pMac),
			mPy("py")(mJs("js"), mTs("ts"), mRs("rust")),
			func() any {
				mrsOut := xarStMRs(srcMacRs, alTail(pMrs), "rust", nil)
				tsOut := xarStMRs(srcTs, alTail(pTs), "ts", nil)
				letRs := xarStMRs(srcRsLet, alTail(pLet), "rust", nil)
				return xarWithPyJsCheck(
					td,
					"n23m",
					mPy,
					mJs,
					pyOk,
					pyErr,
					jsOk,
					jsErr,
					xarStMWithVal(
						td,
						(mtsOk(mtsErr, "n23_mac.ts", mTs, "ts"))(
							tsOk(tsErr, "n24_hoist.ts", tsOut, "ts"),
							mrsOk(mrsErr, "n23_typed_mac.rs", mrsOut, "rust"),
							lrsOk(lrsErr, "n25_let_fn.rs", letRs, "rust"),
						),
						func() any {
							n23Chk := alAnd(
								(!(alTruthy(xarStrContainsP(mPy, "defmacro(")))),
								func() any {
									return alAnd(
										(!(alTruthy(xarStrContainsP(mJs, "defmacro(")))),
										func() any {
											return alAnd(
												(!(alTruthy(xarStrContainsP(mTs, "defmacro(")))),
												func() any {
													return alAnd(
														(!(alTruthy(xarStrContainsP(mRs, "defmacro(")))),
														func() any {
															return alAnd(
																xarHasAll(
																	mPy,
																	"# Top-level addition macro.\n# macro\ndef add_mac(a, b):",
																	"# macro\ndef m_mac__try_it(thunk):",
																	"# macro\ndef m_mac__when_mac(c, *body):",
																),
																func() any {
																	return alAnd(
																		xarHasAll(
																			mJs,
																			"/** Top-level addition macro. */\n// macro\nfunction addMac(a, b)",
																			"// macro\nfunction m_mac__whenMac(c, ...body)",
																		),
																		func() any {
																			return alAnd(
																				xarHasAll(
																					mTs,
																					"import * as result from \"./result\";",
																					"// macro\nexport function addMac(a: unknown, b: unknown): unknown",
																					"  // macro\n  export function whenMac(c: unknown, ...body: readonly unknown[]): unknown",
																				),
																				func() any {
																					return xarHasAll(
																						mRs,
																						"/// Top-level addition macro.\n// macro\npub fn add_mac(a: Val, b: Val) -> Val",
																						"    /// Captures thunk error.\n    // macro\n    pub fn try_it(thunk: Val) -> Val",
																						"    // macro\n    pub fn when_mac(c: Val, body: Val) -> Val",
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
							impSPos := stringFind(tsOut, "import * as s from \"./str\";", 0)
							impSDup := func() any { if (impSPos < 0) { return -1 }; return stringFind(tsOut, "import * as s from \"./str\";", alWrap((impSPos + 1))) }()
							nsAPos := stringFind(tsOut, "/** First module doc. */\nexport namespace mod_a", 0)
							impJPos := stringFind(tsOut, "import * as j from \"./json\";", 0)
							nsBPos := stringFind(tsOut, "/** Second module doc. */\nexport namespace mod_b", 0)
							n24Chk := alAnd(
								(impSPos >= 0),
								func() any {
									return alAnd(
										(impSDup < 0),
										func() any {
											return alAnd(
												(nsAPos >= 0),
												func() any {
													return alAnd(
														(impSPos < nsAPos),
														func() any {
															return alAnd(
																(impJPos >= 0),
																func() any {
																	return alAnd(
																		(nsBPos >= 0),
																		func() any {
																			return alAnd(
																				(impJPos < nsBPos),
																				func() any {
																					return xarStMChk(
																						tsOut,
																						_has(
																							"import * as result from \"./result\";",
																							"import { join } from \"./path\";",
																							"  /** Child doc after imports. */\n  export function fa(",
																						),
																						_no("  import "),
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
							n25Chk := xarStMChk(
								letRs,
								_has(
									"let h = g;",
									"let k = h;",
									"let h = (|x: i64| -> i64 {",
									"let ys: Vec<Box<dyn Fn(i64) -> i64>> = xs;",
									"let q: (Box<dyn Fn(i64) -> i64>, i64) = p;",
								),
								_no("let h: impl Fn", "let k: impl Fn"),
							)
							ok := alAnd(
								pyOk,
								func() any {
									return alAnd(
										jsOk,
										func() any {
											return alAnd(
												mtsOk,
												func() any {
													return alAnd(
														tsOk,
														func() any {
															return alAnd(
																mrsOk,
																func() any {
																	return alAnd(
																		lrsOk,
																		func() any {
																			return alAnd(n23Chk, func() any { return alAnd(n24Chk, func() any { return n25Chk }) })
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
								"neon-n23-n24-n25",
								ok,
								func() any {
									if alTruthy(ok) {
										return "N-23 defmacro (Py/JS/TS/Rust), N-24 TS hoisted imports + dedup + docs, N-25 Rust let/let* fn bindings"
									} else {
										return alCat(xarStMOkstrs(
											"py"(pyOk, pyErr),
											"js"(jsOk, jsErr),
											"mts"(mtsOk, mtsErr),
											"ts"(tsOk, tsErr),
											"mrs"(mrsOk, mrsErr),
											"lrs"(lrsOk, lrsErr),
										), xarStMFlags("n23"(n23Chk), "n24"(n24Chk), "n25"(n25Chk)), " errs=", pyErr, "|", jsErr, "|", mtsErr, "|", tsErr, "|", mrsErr, "|", lrsErr)
									}
								}(),
							)
						}(),
					),
				)
			}(),
		)
	}
}

// Check Wave-T7 tuple, binding, narrowing, callable and future types across the seven original targets.
// Exercise effect polymorphism and validate output with the host tools when available.
// !caps: (!io !fs !exec)
func xarStT7TypesAllLangs(td any) any {
	src := alCat("(data (Option a) None (Some (val a)))\n", "(type MaybeInt (? i64))\n", "(type MaybeFn (? (fn (i64) i64)))\n", "(type Triple (tuple i64 str bool))\n", "(type Single (tuple i64))\n", "(type IntFut (future i64))\n", "(type AnyFut future)\n", "(type PureThunk (fn () i64 ()))\n", "(type IoCb (fn (i64) str !io))\n", "(type RetOne (values i64))\n", "(type RetTwo (values i64 str))\n", "(type (EffAlias a !e) (fn (a) a !e))\n", "(type LongFnEmptyEff (fn (VeryLongTypeNameOne VeryLongTypeNameTwo VeryLongTypeNameThree) VeryLongReturnTypeName ()))\n", "(def !reset ((b i64)) -> i64 (+ b 1))\n", "(def keep-bang-call ((!buf i64)) -> i64\n", "  (!reset !buf)\n", "  !buf)\n", "(def single-val ((n i64)) -> (values i64)\n", "  (values n))\n", "(def empty-vals () -> (values)\n", "  (values))\n", "(def use-single-bind ((n i64)) -> i64\n", "  (+ 1 (bind ((a i64)) (single-val n) a)))\n", "(def maybe-inc ((x (? i64)) (xs (list (? i64)))) -> (? i64)\n", "  (if (null x) nil (+ x 1)))\n", "(def pair-vals ((n i64)) -> (values i64 str)\n", "  (values (+ n 1) \"ok\"))\n", "(def use-typed-bind ((n i64)) -> i64\n", "  (bind ((a i64) (b str)) (pair-vals n)\n", "    (mv-let ((c i64) d) (values a (len b))\n", "      (+ c d))))\n", "(def use-typed-lambda ((n i64)) -> i64\n", "  (let ((add (lambda ((x i64) y) -> i64 (+ x y)))\n", "        (inc (lambda ((z i64)) (+ z 1))))\n", "    (funcall add (funcall inc n) 10)))\n", "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n", "  (match o\n", "    (None None)\n", "    ((Some v) (Some (funcall f v)))))\n", "(def (with-io-eff a !e) ((f (fn (a) a (!io !e))) (x a)) -> a (!io !e)\n", "  (funcall f x))\n", "(def run-pure-cb ((f (fn () i64 ()))) -> i64 (!pure)\n", "  (funcall f))\n", "(def mk-triple () -> (tuple i64 str bool)\n", "  #(1 \"hi\" t))\n", "(def mk-single ((n i64)) -> (tuple i64)\n", "  #(n))\n", "(def fut-pass ((ft (future i64)) (raw future)) -> (future i64)\n", "  (if (null raw) ft ft))\n", "(def t7-demo () -> i64\n", "  (let* ((a (use-typed-bind 10))\n", "         (b (use-typed-lambda 5))\n", "         (c (maybe-inc 3 nil))\n", "         (d (run-pure-cb (lambda () -> i64 7)))\n", "         (e (use-single-bind 2))\n", "         (f (keep-bang-call 4)))\n", "    (+ (+ (+ a b) (+ c d)) (+ e f))))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("t7-types-all-langs", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRenderSrc(
			src,
			forms,
			py("py")(
				js("js"),
				ts("ts"),
				rs("rust"),
				goOut(_go),
				erlOut("erl"),
				cmpSrc(_cmpSrc),
				cmpAst(_cmp),
			),
			xarWithPyJsCheck(
				td,
				"t7ty",
				py,
				js,
				pySynOk,
				pySynErr,
				jsSynOk,
				jsSynErr,
				xarStMWithVal(
					td,
					(tsOk(tsErr, "t7_typing.ts", ts, "ts"))(
						goOk(goErr, "t7_typing.go", goOut, "go"),
						erlOk(erlErr, "alien_mod.erl", erlOut, "erl"),
					),
					func() any {
						pyb := xarWhichCached("python3", td)
						nodeb := xarWhichCached("node", td)
						pyWant := "47"
						jsWant := "47"
						pyRun0, pyDet := xarExecExpect(
						"python3",
						pyb,
						[]any{pyb, "-"},
						alCat(py, "\nprint(t7_demo())\n"),
						pyWant,
						"t7-types python",
						alCat(td, "/x"),
					)
						jsRun, jsDet := xarExecExpect(
						"node",
						nodeb,
						[]any{nodeb, "-"},
						alCat(js, "\nconsole.log(String(t7Demo()));\n"),
						jsWant,
						"t7-types node",
						alCat(td, "/x"),
					)
						pyAnySrc := "(def any-tup ((x tuple) (y (? any))) -> (? any) (if (null y) nil x))\n"
						pyAnyP := xarParseLisp(pyAnySrc)
						pyAnyOk := func() any {
							if ((alHead(pyAnyP) == nil) || alEqual(pyb, "")) {
								return true
							} else {
								pya := xarStMRs(pyAnySrc, alTail(pyAnyP), "py", nil)
								rr := sysExec([]any{pyb, "-"}, alCat(pya, "\nprint(any_tup((1,), 2))\n"))
								return ((alHead(rr) == 0) && alEqual(xarTrim(alHead(alTail(rr))), "(1,)"))
							}
						}()
						pyRun := alAnd(pyAnyOk, func() any { return pyRun0 })
						pyChk := xarStMChk(
							py,
							_has(
								"| 2 effectful]",
								"_bangreset(_bangbuf)",
								"type MaybeInt = int | None",
								"type Triple = tuple[int, str, bool]",
								"type Single = tuple[int]",
								"type IntFut = Future[int]",
								"type AnyFut = Future[Any]",
								"type PureThunk = Callable[[], int]",
								"type IoCb = Callable[[int], str]",
								"type RetOne = int",
								"type RetTwo = tuple[int, str]",
								"def maybe_inc(x: int | None, xs: list[int | None]) -> int | None:",
								"a, b = pair_vals(n)",
								"c, d = (a, al_len(b))",
								"add = (lambda x, y: (x + y))",
								"inc = (lambda z: (z + 1))",
								"# !caps: !e\ndef option_map[A, B](o: Option[A], f: Callable[[A], B]) -> Option[B]:",
								"# !caps: (!io !e)\ndef with_io_eff[A](f: Callable[[A], A], x: A) -> A:",
								"def fut_pass(ft: Future[int], raw: Future[Any]) -> Future[int]:",
							),
							_no("def option_map[A, B,", "# !caps: (!reset !buf)"),
						)
						jsChk := xarStMChk(
							js,
							_has(
								"@typedef {(bigint | null)} MaybeInt",
								"@typedef {[bigint, string, boolean]} Triple",
								"@typedef {Promise<bigint>} IntFut",
								"@typedef {Promise<any>} AnyFut",
								"const [a, b] = pairVals(n);",
								"const [c, d] = [a, al_len(b)];",
								"const a = singleVal(n);",
								"const add = ((x, y) => {",
								"@template A, B",
								"@caps !e",
								"function optionMap(o, f)",
							),
							_no("@template A, B,", "@caps (!reset !buf)"),
						)
						tsChk := xarStMChk(
							ts,
							_has(
								"export type MaybeInt = bigint | null;",
								"export type MaybeFn = ((a0: bigint) => bigint) | null;",
								"export type Triple = [bigint, string, boolean];",
								"export type Single = [bigint];",
								"export type IntFut = Promise<bigint>;",
								"export type AnyFut = Promise<any>;",
								"export type PureThunk = (() => bigint);",
								"export type IoCb = ((a0: bigint) => string);",
								"export type RetOne = bigint;",
								"export type RetTwo = [bigint, string];",
								"export function singleVal(n: bigint): bigint {\n  return n;",
								"const a: bigint = singleVal(n);",
								"export function maybeInc(x: bigint | null, xs: readonly (bigint | null)[]): bigint | null",
								"const [a, b]: [bigint, string] = pairVals(n);",
								"const [c, d]: [bigint, unknown] = [a, al_len(b)];",
								"const add = ((x: bigint, y: any): bigint => {",
								"const inc = ((z: bigint) => {",
								"/** @caps !e */\nexport function optionMap<A, B>(o: Option<A>, f: ((a0: A) => B)): Option<B>",
								"/** @caps (!io !e) */\nexport function withIoEff<A>(f: ((a0: A) => A), x: A): A",
							),
							_no("optionMap<A, B,"),
						)
						rsChk := xarStMChk(
							rs,
							_has(
								"pub type MaybeInt = Option<i64>;",
								"pub type Triple = (i64, String, bool);",
								"pub type Single = (i64,);",
								"pub type IntFut = Future<i64>;",
								"pub type AnyFut = Future<Value>;",
								"pub type PureThunk = Box<dyn Fn() -> i64>;",
								"pub type IoCb = Box<dyn Fn(i64) -> String>;",
								"pub type RetOne = i64;",
								"pub type RetTwo = (i64, String);",
								"let (a, b): (i64, String) = pair_vals(n);",
								"let (c, d): (i64, _) = (a, b.len());",
								"let add = (|x: i64, y| -> i64 {",
								"let inc = (|z: i64| {",
								"// !caps: !e\npub fn option_map<A, B>(o: Option<A>, f: impl Fn(A) -> B) -> Option<B>",
								"// !caps: (!io !e)\npub fn with_io_eff<A>(f: impl Fn(A) -> A, x: A) -> A",
							),
							_no("option_map<A, B,"),
						)
						goChk := xarStMChk(
							goOut,
							_has(
								"type MaybeInt = *int64",
								"type Triple = []any",
								"type Single = []any",
								"type IntFut = any",
								"type AnyFut = any",
								"type PureThunk = func() int64",
								"type IoCb = func(int64) string",
								"type RetOne = int64",
								"func emptyVals() any {",
								"func maybeInc(x *int64, xs []*int64) *int64",
								"func pairVals(n int64) (int64, string)",
								"a, b := pairVals(n)",
								"c, d := a, alLen(b)",
								"add := func(x int64, y any) int64 {",
								"// !caps: !e\nfunc optionMap[A any, B any](o Option[A], f func(A) B) Option[B]",
								"// !caps: (!io !e)\nfunc withIoEff[A any](f func(A) A, x A) A",
							),
							_no("optionMap[A any, B any,"),
						)
						erlChk := xarStMChk(
							erlOut,
							_has(
								"-type effalias(A) :: fun((A) -> A).",
								"-type maybeint() :: integer() | nil.",
								"-type triple() :: {integer(), string(), boolean()}.",
								"-type single() :: {integer()}.",
								"-type intfut() :: any().",
								"-type anyfut() :: any().",
								"-type purethunk() :: fun(() -> integer()).",
								"-type iocb() :: fun((integer()) -> string()).",
								"-type retone() :: integer().",
								"-type rettwo() :: {integer(), string()}.",
								"% -spec maybe_inc(integer() | nil, list(integer() | nil)) -> integer() | nil.",
								"% -spec pair_vals(integer()) -> {integer(), string()}.",
								"{values, A, B} = pair_vals(N)",
								"Add = fun(X, Y) -> (X + Y) end",
								"% !caps: !e\n% -spec option_map(option(A), fun((A) -> B)) -> option(B).",
								"% !caps: (!io !e)\n% -spec with_io_eff(fun((A) -> A), A) -> A.",
							),
							_no("effalias(A,"),
						)
						cmpOk := alAnd(
							(!(alHead(xarParseLisp(cmpSrc)) == nil)),
							func() any {
								return alAnd(
									(!(alHead(xarParseLisp(cmpAst)) == nil)),
									func() any {
										return alAnd(
											(!(alTruthy(xarStrContainsP(cmpAst, "verylongreturntypename\n      nil")))),
											func() any {
												return alAnd(
													xarHasAll(
														cmpSrc,
														"(? i64)",
														"(tuple i64 str bool)",
														"(future i64)",
														"(fn () i64 ())",
														"(fn (a) b !e)",
														"(def (option-map a b !e)",
														"(lambda ((x i64) y) -> i64",
														"(bind ((a i64) (b str))",
													),
													func() any {
														return xarHasAll(
															cmpAst,
															"(? i64)",
															"(tuple i64 str bool)",
															"(future i64)",
															"(fn () i64 ())",
															"(fn (a) b !e)",
															"(def (option-map a b !e)",
															"(lambda ((x i64) y) -> i64",
															"(bind ((a i64) (b str))",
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
							pySynOk,
							func() any {
								return alAnd(
									jsSynOk,
									func() any {
										return alAnd(
											tsOk,
											func() any {
												return alAnd(
													goOk,
													func() any {
														return alAnd(
															erlOk,
															func() any {
																return alAnd(
																	pyRun,
																	func() any {
																		return alAnd(
																			jsRun,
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
																										return alAnd(
																											rsChk,
																											func() any {
																												return alAnd(goChk, func() any { return alAnd(erlChk, func() any { return cmpOk }) })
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
							"t7-types-all-langs",
							ok,
							func() any {
								if alTruthy(ok) {
									return alCat("all 7 targets + py/js run=47 + TS/gofmt/erlc + compact ok", xarLiveSkipNote(pyDet, jsDet))
								} else {
									return alCat(xarStMOkstrs(
										"py-syn"(pySynOk, pySynErr),
										"js-syn"(jsSynOk, jsSynErr),
										"ts"(tsOk, tsErr),
										"go"(goOk, goErr),
										"erl"(erlOk, erlErr),
									), " py-run=", func() any { if alTruthy(pyRun) { return "t" }; return alCat("nil(", pyDet, ")") }(), " js-run=", func() any { if alTruthy(jsRun) { return "t" }; return alCat("nil(", jsDet, ")") }(), xarStMFlags(
										"py"(pyChk),
										"js"(jsChk),
										"ts-c"(tsChk),
										"rs"(rsChk),
										"go-c"(goChk),
										"erl-c"(erlChk),
										"cmp"(cmpOk),
									))
								}
							}(),
						)
					}(),
				),
			),
		)
	}
}

// Compute the longest single line length in a rendered output string for readability checks.
func xarStMaxLineLenLoop(s string, i int64, n int64, mx int64) int64 {
	if (i >= n) {
		return mx
	} else {
		nl := stringFind(s, "\n", i)
		end := func() any { if (nl < 0) { return n }; return nl }()
		ln := alWrap((end - i))
		mx2 := func() any { if (ln > mx) { return ln }; return mx }()
		return xarStMaxLineLenLoop(s, alWrap((end + 1)), n, mx2)
	}
}

// Verify multi-line formatting across Go, JS, TS, Python, Rust, and Erlang avoids giant single-line match/guard/list/and chains.
// !caps: (!io !fs !exec)
func xarStReadableMultiline(td any) any {
	src := alCat("(data (Option a) (None) (Some (val a)))\n", "(data Req (JitReq (reply-pid pid) (reply-port i64) (code list) (fn-name str) (payload map)) (Bye))\n", "(def unwrap-pos ((opt (Option i64)) (fallback i64 (>= fallback 0))) -> (i64 (>= result 0))\n", "  (match opt\n", "    (None fallback)\n", "    ((Some v) :when (> v 0) v)\n", "    ((Some _) fallback)))\n", "(def handle-req ((r Req)) -> i64\n", "  (match r\n", "    ((JitReq reply-pid reply-port code fn-name payload) :when (and (>= reply-port 1024) (<= reply-port 65535))\n", "     reply-port)\n", "    (Bye 0)))\n", "(def big-struct (a b c d e f g h)\n", "  (list 'summary (list 'alpha a 'beta b 'gamma c 'delta d) (list 'epsilon e 'zeta f 'eta g 'theta h)))\n", "(def long-and (a b c d e f)\n", "  (and (numberp a) (> a 0) (numberp b) (> b 0) (numberp c) (> c 0) (numberp d) (> d 0) (numberp e) (numberp f)))\n", "(def bad-subpat ((opt (Option any))) -> i64\n", "  (match opt ((Some (cons 1)) 5) (_ 0)))\n", "(def long-py-guard ((opt (Option i64)) (a i64) (b i64) (c i64) (d i64)) -> i64\n", "  (match opt ((Some v) :when (and (> v 0) (> a 0) (> b 0) (> c 0) (> d 0) (< v 100) (< a 100) (< b 100) (< c 100)) v) (_ -1)))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("readable-multiline", nil, alTail(pres))
	} else {
		forms := alTail(pres)
		return xarStMRenderSrc(
			src,
			forms,
			py("py")(js("js"), ts("ts"), rs("rust"), go_("go"), er("erl")),
			xarWithPyJsCheck(
				td,
				"ml",
				py,
				js,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					goOk, goErr := xarStGoCheckOne(td, "ml", go_)
					return xarStMWithVal(
						td,
						(erOk(erErr, "alien_mod.erl", er, "erl"))(),
						func() any {
							mxPy := xarStMaxLineLenLoop(py, 0, alLen(py), 0)
							mxJs := xarStMaxLineLenLoop(js, 0, alLen(js), 0)
							mxTs := xarStMaxLineLenLoop(ts, 0, alLen(ts), 0)
							mxRs := xarStMaxLineLenLoop(rs, 0, alLen(rs), 0)
							mxGo := xarStMaxLineLenLoop(go_, 0, alLen(go_), 0)
							mxEr := xarStMaxLineLenLoop(er, 0, alLen(er), 0)
							goClean := xarStMChk(
								go_,
								_has(
									"if __xar_v, ok := __xar_m.(Some[int64]); ok",
									"if __xar_v, ok := __xar_m.(JitReq); ok",
									"if _, ok := __xar_m.(Some[any]); ok {\n\t\tif false {",
								),
								_no("func() bool { _, ok :=", "&& func("),
							)
							jsClean := xarStMChk(js, _has("const replyPid = __xar_m.replyPid;"), _no("&& ((replyPid"))
							pyClean := alAnd(
								xarStrContainsP(py, "\n            (a > 0) and\n"),
								func() any {
									return alEqual(xarWrapPyCond("(a) and\n(b)"), "(\n    (a) and\n    (b)\n)")
								},
							)
							lensOk := ((mxPy <= 125) && (mxRs <= 125) && (mxGo <= 105) && (mxEr <= 175))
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
														erOk,
														func() any {
															return alAnd(
																goClean,
																func() any {
																	return alAnd(jsClean, func() any { return alAnd(pyClean, func() any { return lensOk }) })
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
								"readable-multiline",
								ok,
								alCat("py=", alStr(mxPy), " js=", alStr(mxJs), " ts=", alStr(mxTs), " rs=", alStr(mxRs), " go=", alStr(mxGo), " erl=", alStr(mxEr), " syn=", xarOkstr(pyOk, pyErr), "/", xarOkstr(jsOk, jsErr), "/", xarOkstr(goOk, goErr), "/", xarOkstr(erOk, erErr), " clean=", xarStMTf(goClean), "/", xarStMTf(jsClean), "/", xarStMTf(pyClean)),
							)
						}(),
					)
				}(),
			),
		)
	}
}

// Verify improper `case` key lists raise a clean error (never uncaught `Expected pair`) across all 6
// non-compact targets.
// !caps: !try
func xarStR17ImproperCaseOk(forms any, langs any) any {
	if (langs == nil) {
		return true
	} else {
		lg := alHead(langs)
		tr := xaTry(
			func() any {
				return xarRenderProgram(forms, lg, nil)
			},
		)
		if (vecp(tr) &&
			alEq(alAt(tr, 0), alSym("err")) &&
			alTruthy(xarStrContainsP(alStr(alAt(tr, 1)), "proper list"))) {
			return xarStR17ImproperCaseOk(forms, alTail(langs))
		} else {
			return nil
		}
	}
}

// Validate an Erlang rendered string by writing it to `alien_mod.erl`, running `erlc`, and cleaning up.
// !caps: (!io !fs !exec)
func xarStCheckErlStr(td any, srcErl any) any {
	return xarStMWithVal(td, (ok(err, "alien_mod.erl", srcErl, "erl"))(), alValues(ok, err))
}

// Check R1..R9 renderer regressions across Py/JS/TS/Rust/Go/Erlang with live tool validation.
// !caps: (!io !fs !exec !try)
func xarStNeonR1R9(td any) (any, any) {
	sR1 := "(def main () (let ((x 1)) x) (let ((x 2)) x))\n"
	sR2 := "(defmacro m-qq (x) ``(+ ,,x 1))\n(defmacro m-bad-th () `(->>))\n(def main () 42)\n"
	sR2Rs := "(newtype Score i64)\n(def main () 42)\n"
	sR3 := alCat("(module adt.core\n", "  (export Option None Some unwrap-or)\n", "  (data (Option a) (None) (Some (val a)))\n", "  (def unwrap-or ((o (Option i64)) (d i64)) -> i64 (match o (None d) ((Some v) v))))\n", "(import adt.core :as adt)\n", "(def main () (adt/unwrap-or (adt/Some 7) 0))\n")
	sR456 := alCat("(struct ri22b (p i64) (q i64))\n", "(struct Pair2 (a-1 i64) (a1 i64))\n", "(def f (x y) (match (list x y) ((list a b) :when (eq a (not b)) 1) (_ 0)))\n", "(def main () (let ((p (make-pair2 10 20))) (list (f t nil) (ri22b-p (make-ri22b 42 7)) (pair2-a-1 p) (pair2-a1 p))))\n")
	sR7 := "(def f (x) (match x (_ 2) (\"a\" 1)))\n(def main () (f \"a\"))\n"
	sR8 := "(def main () (let ((v (f64-vec-from-list (list 1.5 2.5)))) (list (f64-vec-len v) (f64-vec-ref v 1))))\n"
	sR9 := alCat("(def sum-all (a &rest xs) (cons a xs))\n", "(defmacro m-var (&rest xs) `(list ,@xs))\n", "(def main () (list (sum-all 1 2 3) (m-var 4 5 6)))\n")
	p1 := xarParseLisp(sR1)
	p2 := xarParseLisp(sR2)
	p2r := xarParseLisp(sR2Rs)
	p3 := xarParseLisp(sR3)
	p456 := xarParseLisp(sR456)
	p7 := xarParseLisp(sR7)
	p8 := xarParseLisp(sR8)
	p9 := xarParseLisp(sR9)
	if ((alHead(p1) == nil) ||
		(alHead(p2) == nil) ||
		(alHead(p2r) == nil) ||
		(alHead(p3) == nil) ||
		(alHead(p456) == nil) ||
		(alHead(p7) == nil) ||
		(alHead(p8) == nil) ||
		(alHead(p9) == nil)) {
		return nil, "parse error in r1-r9 fixtures"
	} else {
		return xarStMRender(
			alTail(p1),
			r1Js("js")(r1Ts("ts"), r1Go("go")),
			func() any {
				r2Erl := xarStMR(alTail(p2), "erl", nil)
				r2Rs := xarStMR(alTail(p2r), "rust", nil)
				r2Go := xarStMR(alTail(p2), "go", nil)
				r3Ts := xarStMRs(sR3, alTail(p3), "ts", nil)
				r456Erl := xarStMRs(sR456, alTail(p456), "erl", nil)
				r7Py := xarStMR(alTail(p7), "py", nil)
				return xarStMRender(
					alTail(p8),
					r8Py("py")(r8Js("js"), r8Go("go"), r8Erl("erl")),
					xarStMRender(
						alTail(p9),
						r9Py("py")(r9Go("go"), r9Erl("erl")),
						func() any {
							fR1js := xarPathJoin(td, "r1.js")
							fR1ts := xarPathJoin(td, "r1.ts")
							fR1go := xarPathJoin(td, "r1.go")
							fR3ts := xarPathJoin(td, "r3.ts")
							writeFile(fR1js, r1Js)
							writeFile(fR1ts, r1Ts)
							writeFile(fR1go, r1Go)
							writeFile(fR3ts, r3Ts)
							ok1j, e1j := xarValidateJs(fR1js)
							ok1t, e1t := xarValidateTs(fR1ts)
							ok1g, e1g := xarValidateGo(fR1go)
							ok2e, e2e := xarStCheckErlStr(td, r2Erl)
							ok3t, e3t := xarValidateTs(fR3ts)
							ok456, e456 := xarStCheckErlStr(td, r456Erl)
							ok8e, e8e := xarStCheckErlStr(td, r8Erl)
							ok9e, e9e := xarStCheckErlStr(td, r9Erl)
							xarSafeUnlink(fR1js)
							xarSafeUnlink(fR1ts)
							xarSafeUnlink(fR1go)
							xarSafeUnlink(fR3ts)
							ok7 := xarStRunPy(td, "r7 wildcard", r7Py, "print(main())", "2")
							ok8p := xarStRunPy(td, "r8 f64-vec py", r8Py, "print(main())", "[2, 2.5]")
							nodeb := xarWhichCached("node", td)
							ok8j := xarExecExpectOk(
								"node",
								nodeb,
								[]any{nodeb, "-"},
								alCat(r8Js, "\nconsole.log(main().map(String).join(','));\n"),
								"2,2.5",
								"r8 f64-vec js",
								alCat(td, "/x"),
							)
							txtOk := alAnd(
								xarStMChk(
									r2Rs,
									_has("#[repr(transparent)]", "pub struct Score(pub i64);"),
									_no("newtype(", "al_toplevel"),
								),
								func() any {
									return alAnd(
										xarStrContainsP(r2Erl, "[quasiquote, ['+', [unquote, X], 1]]"),
										func() any {
											return alAnd(
												xarStrContainsP(r2Go, "alList(alSym(\"unquote\"), alUnquote(x))"),
												func() any {
													return alAnd(
														xarStMChk(r3Ts, _has("adt.core.unwrapOr(adt.core.Some(7n), 0n)"), _no("import adt = adt.core;")),
														func() any {
															return alAnd(
																xarStMChk(r456Erl, _has("make_pair2(A1, A1_1)"), _no("ri22b_p(X)")),
																func() any {
																	return alAnd(
																		xarStrContainsP(r8Go, "alVecFromList("),
																		func() any {
																			return alAnd(
																				xarHasAll(r9Py, "def sum_all(a, *xs):", "def m_var(*xs):"),
																				func() any {
																					return alAnd(
																						xarHasAll(r9Go, "func sumAll(a any, xs ...any) any", "func mVar(xs ...any) any"),
																						func() any {
																							return xarHasAll(r9Erl, "sum_all(1, [2, 3])", "m_var([4, 5, 6])")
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
							allOk := alAnd(
								ok1j,
								func() any {
									return alAnd(
										ok1t,
										func() any {
											return alAnd(
												ok1g,
												func() any {
													return alAnd(
														ok2e,
														func() any {
															return alAnd(
																ok3t,
																func() any {
																	return alAnd(
																		ok456,
																		func() any {
																			return alAnd(
																				ok8e,
																				func() any {
																					return alAnd(
																						ok9e,
																						func() any {
																							return alAnd(
																								ok7,
																								func() any {
																									return alAnd(ok8p, func() any { return alAnd(ok8j, func() any { return txtOk }) })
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
							return alValues(allOk, func() any { if alTruthy(allOk) { return "" }; return alCat("r1-r9[1j=", xarOkstr(ok1j, e1j), " 1t=", xarOkstr(ok1t, e1t), " 1g=", xarOkstr(ok1g, e1g), " 2e=", xarOkstr(ok2e, e2e), " 3t=", xarOkstr(ok3t, e3t), " 456=", xarOkstr(ok456, e456), " 8e=", xarOkstr(ok8e, e8e), " 9e=", xarOkstr(ok9e, e9e), xarStMFlags("7"(ok7), "8p"(ok8p), "8j"(ok8j), "txt"(txtOk)), "]") }())
						}(),
					),
				)
			}(),
		)
	}
}

// Compile and execute an Erlang rendered module via `erlc` + `erl -noshell`, checking output equals
// `want` (reporting `[SKIP]` when `erlc` or `erl` is absent).
// !caps: (!io !fs !exec)
func xarStRunErl(td any, label any, srcErl any, evalExpr any, want any) any {
	erlc := xarWhichCached("erlc", td)
	erl := xarWhich("erl")
	if alEqual(erlc, "") {
		xarSkip("erlc", label, alCat(td, "/x"))
		return true
	} else if alEqual(erl, "") {
		xarSkip("erl", label, alCat(td, "/x"))
		return true
	} else {
		ep := xarPathJoin(td, "alien_mod.erl")
		writeFile(ep, srcErl)
		cr := sysExec([]any{erlc, "-o", td, ep}, "")
		xarSafeUnlink(ep)
		if (!(alHead(cr) == 0)) {
			xarSafeUnlink(xarPathJoin(td, "alien_mod.beam"))
			return nil
		} else {
			rr := sysExec(
				[]any{
					erl,
					"-noshell",
					"-pa",
					td,
					"-eval",
					alCat("io:format(\"~p~n\", [", evalExpr, "]), halt(0)."),
				},
				"",
			)
			xarSafeUnlink(xarPathJoin(td, "alien_mod.beam"))
			return ((alHead(rr) == 0) && alEqual(xarTrim(alHead(alTail(rr))), want))
		}
	}
}

// Build a repeated ASCII string of length `n` for testing >255-byte Erlang atom truncation.
func xarStRepeatA(n any, acc any) any {
	if (n <= 0) {
		return bytesConcat(acc)
	} else {
		return xarStRepeatA(alWrap((n - 1)), alCons("a", acc))
	}
}

// Check R10..R17 renderer regressions across Py/JS/TS/Go/Erlang/compact with live tool validation.
// !caps: (!io !fs !exec !try)
func xarStNeonR10R17(td any) (any, any) {
	longNm := xarStRepeatA(300, nil)
	hugeInt := "179769313486231580793728971405303415079934132710037826936173778980444968292764750946649017977587207096330286416692887910946555547851940402630657488671505820681908902000708383676273854845817711531764475730270069855571366959622842914819860834936475292719074168444365510704342711559699508093042880177904174497792"
	sR10 := alCat("(def ", longNm, " (x) x)\n", "(def main () (list (f64 ", hugeInt, ") (f64 -", hugeInt, ") (", longNm, " 1)))\n")
	sR11 := "(data Box (Va (v i64)) (Vb (v i64)))\n(def unwrap ((b Box)) -> i64 (match b ((or (Va x) (Vb x)) (+ x 1))))\n"
	sR12Py := alCat(";; doc", bytesByte(0), "nul\n(def main () 42)\n")
	sR12Erl := alCat(";; bad ", bytesByte(255), bytesByte(254), bytesByte(0), "\n(def main () 42)\n")
	sR13 := "(data (GBox a) (GBox (v a)))\n(def unwrap ((g (GBox i64))) -> i64 (match g ((GBox x) x)))\n(def main () (unwrap (GBox 9)))\n"
	sR14 := "(def id-any ((x any)) -> any x)\n(def id-pid ((p pid)) -> pid p)\n(def main () (list (f64/ 1.0 0.0) (id-any 7)))\n"
	sR15 := "(def f (x) (match x ('(1 2) \"list\") ('#(3 4) \"vec\") (_ \"miss\")))\n(def main () (list (f '(1 2)) (f '#(3 4)) (f '(1 3))))\n"
	sR16 := "(def mk (t) (cons 1 t))\n(def main () (list (fxshl 1 64) (fxshr 16 66) (match (mk nil) ((list a) a) (_ -1))))\n"
	sR17Cmp := "(defun f (x) (string-append x \"!\"))\n"
	sR17Bad := "(def main () (case 1 ((1 . 2) 3)))\n"
	p10 := xarParseLisp(sR10)
	p11 := xarParseLisp(sR11)
	p12p := xarParseLisp(sR12Py)
	p12e := xarParseLisp(sR12Erl)
	p13 := xarParseLisp(sR13)
	p14 := xarParseLisp(sR14)
	p15 := xarParseLisp(sR15)
	p16 := xarParseLisp(sR16)
	p17c := xarParseLisp(sR17Cmp)
	p17b := xarParseLisp(sR17Bad)
	if ((alHead(p10) == nil) ||
		(alHead(p11) == nil) ||
		(alHead(p12p) == nil) ||
		(alHead(p12e) == nil) ||
		(alHead(p13) == nil) ||
		(alHead(p14) == nil) ||
		(alHead(p15) == nil) ||
		(alHead(p16) == nil) ||
		(alHead(p17c) == nil) ||
		(alHead(p17b) == nil)) {
		return nil, "parse error in r10-r17 fixtures"
	} else {
		r10Erl := xarStMR(alTail(p10), "erl", nil)
		r11Go := xarStMRgo(sR11, alTail(p11), nil)
		r12Py := xarStMRs(sR12Py, alTail(p12p), "py", nil)
		r12Erl := xarStMRs(sR12Erl, alTail(p12e), "erl", nil)
		return xarStMRenderSrc(
			sR13,
			alTail(p13),
			r13Py("py")(r13Go(_go)),
			func() any {
				r14Py := xarStMR(alTail(p14), "py", nil)
				r15Js := xarStMR(alTail(p15), "js", nil)
				return xarStMRender(
					alTail(p16),
					r16Go("go")(r16Erl("erl")),
					func() any {
						r17Out := xarStMRcmpSrc(sR17Cmp, alTail(p17c), alPut(map[any]any{}, "annotate", true))
						f11 := xarPathJoin(td, "r11.go")
						f12p := xarPathJoin(td, "r12.py")
						f13g := xarPathJoin(td, "r13.go")
						f16g := xarPathJoin(td, "r16.go")
						writeFile(f11, r11Go)
						writeFile(f12p, r12Py)
						writeFile(f13g, r13Go)
						writeFile(f16g, r16Go)
						ok10, e10 := xarStCheckErlStr(td, r10Erl)
						ok11, e11 := xarValidateGo(f11)
						ok12p, e12p := xarValidatePy(f12p)
						ok12e, e12e := xarStCheckErlStr(td, r12Erl)
						ok13g, e13g := xarValidateGo(f13g)
						ok16g, e16g := xarValidateGo(f16g)
						ok16e, e16e := xarStCheckErlStr(td, r16Erl)
						xarSafeUnlink(f11)
						xarSafeUnlink(f12p)
						xarSafeUnlink(f13g)
						xarSafeUnlink(f16g)
						ok10r := xarStRunErl(td, "r10 erl huge f64", r10Erl, "alien_mod:main()", "[al_inf,al_neg_inf,1]")
						ok13p := xarStRunPy(td, "r13 py gbox", r13Py, "print(main())", "9")
						ok14p := xarStRunPy(td, "r14 py f64div", r14Py, "print(main())", "[inf, 7]")
						nodeb := xarWhichCached("node", td)
						ok15j := xarExecExpectOk(
							"node",
							nodeb,
							[]any{nodeb, "-"},
							alCat(r15Js, "\nconsole.log(main().join(','));\n"),
							"list,vec,miss",
							"r15 js quote match",
							alCat(td, "/x"),
						)
						ok17b := xarStR17ImproperCaseOk(alTail(p17b), []any{"py", "js", "ts", "rust", "go", "erl"})
						txtOk := alAnd(
							xarHasAll(r10Erl, "al_f64(", "error:badarg ->", "_h"),
							func() any {
								return alAnd(
									xarHasAll(
										r11Go,
										"if __xar_v, ok := __xar_m.(Va); ok",
										"if __xar_v, ok := __xar_m.(Vb); ok",
										"x := __xar_v.V",
									),
									func() any {
										return alAnd(
											(bytesFindByte(r12Py, 0, 0) < 0),
											func() any {
												return alAnd(
													(!(alTruthy(xarStrContainsP(r13Py, "GBox = GBox[A]")))),
													func() any {
														return alAnd(
															xarStMChk(r13Go, _has("GBox[int64]{V: 9}"), _no("type GBox[A any] interface")),
															func() any {
																return alAnd(
																	xarHasAll(r14Py, "from __future__ import annotations", "al_div(1.0, 0.0)"),
																	func() any {
																		return alAnd(
																			xarStrContainsP(r15Js, "al_equal("),
																			func() any {
																				return alAnd(
																					xarStrContainsP(r16Go, "alShl(1, 64)"),
																					func() any {
																						return alAnd(
																							xarHasAll(r16Erl, "(64 band 63)", "al_cons(1, T)"),
																							func() any {
																								return xarHasAll(r17Out, "; Alien: (defun f (x)", "(def f (x) (cat x \"!\"))")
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
						allOk := alAnd(
							ok10,
							func() any {
								return alAnd(
									ok10r,
									func() any {
										return alAnd(
											ok11,
											func() any {
												return alAnd(
													ok12p,
													func() any {
														return alAnd(
															ok12e,
															func() any {
																return alAnd(
																	ok13g,
																	func() any {
																		return alAnd(
																			ok16g,
																			func() any {
																				return alAnd(
																					ok16e,
																					func() any {
																						return alAnd(
																							ok13p,
																							func() any {
																								return alAnd(
																									ok14p,
																									func() any {
																										return alAnd(ok15j, func() any { return alAnd(ok17b, func() any { return txtOk }) })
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
						return alValues(allOk, func() any { if alTruthy(allOk) { return "" }; return alCat("r10-r17[10=", xarOkstr(ok10, e10), " 10r=", xarStMTf(ok10r), " 11=", xarOkstr(ok11, e11), " 12p=", xarOkstr(ok12p, e12p), " 12e=", xarOkstr(ok12e, e12e), " 13g=", xarOkstr(ok13g, e13g), " 16g=", xarOkstr(ok16g, e16g), " 16e=", xarOkstr(ok16e, e16e), xarStMFlags("13p"(ok13p), "14p"(ok14p), "15j"(ok15j), "17b"(ok17b), "txt"(txtOk)), "]") }())
					}(),
				)
			}(),
		)
	}
}

// Regression suite covering all 17 renderer audit findings (R1 through R17) across Py/JS/TS/Rust/Go/Erlang/compact.
// !caps: (!io !fs !exec !try)
func xarStNeonR1R17(td any) any {
	ok1, err1 := xarStNeonR1R9(td)
	ok2, err2 := xarStNeonR10R17(td)
	ok := alAnd(ok1, func() any { return ok2 })
	return xarStReport(
		"neon-r1-r17",
		ok,
		func() any { if alTruthy(ok) { return "R1-R17 block scoping, qq/macros/rust-top, TS ns-alias, Erl guards/structs/atoms/f64/cons, Py wild/f64/ann, f64-vec, &rest, Go or-binds/GBox, NUL/UTF-8, JS quote-match, shift mask, compact --annotate & case error ok" }; return alCat(err1, " ", err2) }(),
	)
}

// Repeat a single-byte string `ch` `n` times for constructing long/non-UTF-8 Erlang atom fixtures.
func xarStRepeatByte(ch any, n any, acc any) any {
	if (n <= 0) {
		return bytesConcat(acc)
	} else {
		return xarStRepeatByte(ch, alWrap((n - 1)), alCons(ch, acc))
	}
}

// Verify adversarial review findings H1..H6 (bound `t`, TS tags/imports, multi-variant ADTs, Erlang
// struct raw-field helpers and non-UTF-8 atom cap, Rust `||` -> `_wild`).
// !caps: (!io !fs !exec !try)
func xarStNeonAdvH1H6(td any) (any, any) {
	sH1 := alCat("(def f1 (t) (if t 1 2))\n", "(def f2 (t) (list (and t 99) (or t 99) (not t)))\n", "(def f3 (t) (cond (nil 1) (t 2)))\n", "(def f4 (t) (match t (x :when t 1) (_ 0)))\n", "(def main () (list (f1 nil) (f1 0) (f1 5) (f2 nil) (f2 0) (f2 5) (f3 nil) (f3 5) (f4 nil) (f4 5)))\n")
	sH2a := alCat("(module a.b (export Option None Some) (data (Option u) (None) (Some (val u))))\n", "(import a.b :as a)\n", "(def use-opt ((o (a/Option i64))) -> i64 (match o (a/None 0) ((a/Some v) v)))\n", "(def main () (list (use-opt (a/Some 7)) (use-opt (a/None))))\n")
	sH2b := "(module a.b (export f) (def f () 1))\n(import ext.pkg :as a)\n(def main () (+ (a.b/f) (a/g)))\n"
	sH2c := "(module m1 (import ext.foo :as s) (def f () (s/a)))\n(module m2 (import ext.bar :as s) (def g () (s/b)))\n"
	sH3 := alCat("(data (GBox a) (GBox (v a)) (GEmpty))\n", "(data Box (Box (v i64)) (Empty))\n", "(def ug ((g (GBox i64))) -> i64 (match g ((GBox x) x) (GEmpty 0)))\n", "(def ub ((b Box)) -> i64 (match b ((Box x) x) (Empty 0)))\n", "(def main () (list (list (ug (GBox 9)) (ug (GEmpty))) (list (ub (Box 9)) (ub (Empty)))))\n")
	longS := xarStRepeatByte("a", 260, nil)
	sH4 := alCat("(struct Pair3 (a-1 i64) (a1 i64) (a_1 i64))\n", "(struct ", longS, "rec (", longS, "fld i64))\n", "(def main () (let ((v (make-pair3 1 2 3)) (w (make-", longS, "rec 7)))", " (list (pair3-a-1 v) (pair3-a1 v) (pair3-a_1 v) (", longS, "rec-", longS, "fld w))))\n")
	sH5 := alCat("(def main () '|", xarStRepeatByte(bytesByte(255), 130, nil), "|)\n")
	sH6 := "(def || (x) (+ x 4))\n(def main () (|| 0))\n"
	ph1 := xarParseLisp(sH1)
	ph2a := xarParseLisp(sH2a)
	ph2b := xarParseLisp(sH2b)
	ph2c := xarParseLisp(sH2c)
	ph3 := xarParseLisp(sH3)
	ph4 := xarParseLisp(sH4)
	ph5 := xarParseLisp(sH5)
	ph6 := xarParseLisp(sH6)
	if ((alHead(ph1) == nil) ||
		(alHead(ph2a) == nil) ||
		(alHead(ph2b) == nil) ||
		(alHead(ph2c) == nil) ||
		(alHead(ph3) == nil) ||
		(alHead(ph4) == nil) ||
		(alHead(ph5) == nil) ||
		(alHead(ph6) == nil)) {
		return nil, "parse error in adv h1-h6"
	} else {
		return xarStMRender(
			alTail(ph1),
			h1Py("py")(h1Js("js"), h1Go("go"), h1Erl("erl")),
			func() any {
				h2aTs := xarStMRs(sH2a, alTail(ph2a), "ts", nil)
				h2bTs := xarStMRs(sH2b, alTail(ph2b), "ts", nil)
				h2cTs := xarStMRs(sH2c, alTail(ph2c), "ts", nil)
				return xarStMRenderSrc(
					sH3,
					alTail(ph3),
					h3Py("py")(h3Go(_go)),
					func() any {
						h4Erl := xarStMR(alTail(ph4), "erl", nil)
						h5Erl := xarStMR(alTail(ph5), "erl", nil)
						h6Rs := xarStMR(alTail(ph6), "rust", nil)
						fH1j := xarPathJoin(td, "h1.js")
						fH2a := xarPathJoin(td, "h2a.ts")
						fH2b := xarPathJoin(td, "h2b.ts")
						fH2c := xarPathJoin(td, "h2c.ts")
						fH3g := xarPathJoin(td, "h3.go")
						writeFile(fH1j, h1Js)
						writeFile(fH2a, h2aTs)
						writeFile(fH2b, h2bTs)
						writeFile(fH2c, h2cTs)
						writeFile(fH3g, h3Go)
						ok1j, e1j := xarValidateJs(fH1j)
						ok1e, e1e := xarStCheckErlStr(td, h1Erl)
						ok2a, e2a := xarValidateTs(fH2a)
						ok2b, e2b := xarValidateTs(fH2b)
						ok2c, e2c := xarValidateTs(fH2c)
						ok3g, e3g := xarValidateGo(fH3g)
						ok4e, e4e := xarStCheckErlStr(td, h4Erl)
						ok5e, e5e := xarStCheckErlStr(td, h5Erl)
						xarSafeUnlink(fH1j)
						xarSafeUnlink(fH2a)
						xarSafeUnlink(fH2b)
						xarSafeUnlink(fH2c)
						xarSafeUnlink(fH3g)
						ok1p := xarStRunPy(
							td,
							"h1 bound t py",
							h1Py,
							"print(main())",
							"[2, 1, 1, [None, 99, True], [99, 0, None], [99, 5, None], None, 2, 0, 1]",
						)
						ok3p := xarStRunPy(td, "h3 multi-variant py", h3Py, "print(main())", "[[9, 0], [9, 0]]")
						txtOk := alAnd(
							xarHasAll(h1Go, "alTruthy(t)", "alAnd(t,", "alOr(t,"),
							func() any {
								return alAnd(
									xarHasAll(h1Erl, "al_truthy(T)", "when ((T =/= nil) andalso (T =/= false))"),
									func() any {
										return alAnd(
											xarStMChk(h2aTs, _has("tag === \"None\"", "tag === \"Some\""), _no("tag === \"a.b.")),
											func() any {
												return alAnd(
													xarHasAll(h2bTs, "import * as a_2 from \"./ext/pkg\";", "a_2.g()"),
													func() any {
														return alAnd(
															xarHasAll(
																h2cTs,
																"import * as s from \"./ext/foo\";",
																"import * as s_2 from \"./ext/bar\";",
																"s_2.b()",
															),
															func() any {
																return alAnd(
																	xarHasAll(
																		h3Go,
																		"type GBoxVariant[A any] struct",
																		"GBoxVariant[int64]{V: 9}",
																		"GEmpty[int64]{}",
																		"type BoxVariant struct",
																		"BoxVariant{V: 9}",
																	),
																	func() any {
																		return alAnd(
																			xarHasAll(h4Erl, "pair3_a_1(#pair3{a_1 = Val})", "pair3_a_1_2(#pair3{a_1_2 = Val})"),
																			func() any {
																				return xarStMChk(h6Rs, _has("pub fn _wild(", "_wild(0)"), _no("pub fn _("))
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
						allOk := alAnd(
							ok1j,
							func() any {
								return alAnd(
									ok1e,
									func() any {
										return alAnd(
											ok2a,
											func() any {
												return alAnd(
													ok2b,
													func() any {
														return alAnd(
															ok2c,
															func() any {
																return alAnd(
																	ok3g,
																	func() any {
																		return alAnd(
																			ok4e,
																			func() any {
																				return alAnd(
																					ok5e,
																					func() any {
																						return alAnd(ok1p, func() any { return alAnd(ok3p, func() any { return txtOk }) })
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
						return alValues(allOk, func() any { if alTruthy(allOk) { return "" }; return alCat("h1-h6[1j=", xarOkstr(ok1j, e1j), " 1e=", xarOkstr(ok1e, e1e), " 2a=", xarOkstr(ok2a, e2a), " 2b=", xarOkstr(ok2b, e2b), " 2c=", xarOkstr(ok2c, e2c), " 3g=", xarOkstr(ok3g, e3g), " 4e=", xarOkstr(ok4e, e4e), " 5e=", xarOkstr(ok5e, e5e), xarStMFlags("1p"(ok1p), "3p"(ok3p), "txt"(txtOk)), "]") }())
					}(),
				)
			}(),
		)
	}
}

// Verify adversarial review findings M1..M4 and L1..L2 (top/mod JS/TS let blocks, Python int f64/,
// Go negative/63 shift helpers, Go typed guard IIFE, Go vec-sum, Python param-only annotations).
// !caps: (!io !fs !exec !try)
func xarStNeonAdvM1L2(td any) (any, any) {
	sM1 := "(let ((a 1)) a)\n(let ((a 2)) a)\n(module foo (let ((a 1)) a) (let ((a 2)) a))\n(def main () 0)\n"
	sM2 := "(def main () (list (f64/ 7 2) (f64/ 1 0) (f64/ -1 0) (f64/ 0 0)))\n"
	sM3 := "(def main () (list (fxshl 1 -1) (fxshl 1 63) (fxshl 1 64) (fxshr -16 -62)))\n"
	sM4 := "(data Box (Va (v i64)) (Vb (v i64)))\n(def unwrap ((b Box)) -> i64 (match b ((or (Va x) (Vb x)) :when (> x 0) (+ x 1)) (_ 0)))\n"
	sL1 := "(def main () (list (f64-vec-sum (f64-vec-from-list (list 1.5 2.5))) (i64-vec-sum (i64-vec-from-list (list 3 4)))))\n"
	sL2 := "(def f ((x Foo)) x)\n(def main () (f 7))\n"
	pm1 := xarParseLisp(sM1)
	pm2 := xarParseLisp(sM2)
	pm3 := xarParseLisp(sM3)
	pm4 := xarParseLisp(sM4)
	pl1 := xarParseLisp(sL1)
	pl2 := xarParseLisp(sL2)
	if ((alHead(pm1) == nil) ||
		(alHead(pm2) == nil) ||
		(alHead(pm3) == nil) ||
		(alHead(pm4) == nil) ||
		(alHead(pl1) == nil) ||
		(alHead(pl2) == nil)) {
		return nil, "parse error in adv m1-l2"
	} else {
		return xarStMRender(
			alTail(pm1),
			m1Js("js")(m1Ts("ts")),
			func() any {
				m2Py := xarStMR(alTail(pm2), "py", nil)
				m3Go := xarStMR(alTail(pm3), "go", nil)
				m4Go := xarStMRgo(sM4, alTail(pm4), nil)
				l1Go := xarStMR(alTail(pl1), "go", nil)
				l2Py := xarStMR(alTail(pl2), "py", nil)
				return xarStMWithVal(
					td,
					(ok1j(e1j, "m1.js", m1Js, "js"))(
						ok1t(e1t, "m1.ts", m1Ts, "ts"),
						ok3g(e3g, "m3.go", m3Go, "go"),
						ok4g(e4g, "m4.go", m4Go, "go"),
						okl1(el1, "l1.go", l1Go, "go"),
					),
					func() any {
						okm2 := xarStRunPy(
							td,
							"m2 py int f64/",
							m2Py,
							"r = main(); print(r[0], r[1], r[2], r[3] != r[3])",
							"3.5 inf -inf True",
						)
						okl2 := xarStRunPy(td, "l2 py param ann", l2Py, "print(main())", "7")
						txtOk := alAnd(
							xarHasAll(m3Go, "alShl(1, -1)", "alShl(1, 63)", "alShr(-16, -62)"),
							func() any {
								return alAnd(
									xarHasAll(
										m4Go,
										"func() bool { x := __xar_m.(Va).V; _ = x; return (x > 0) }()",
										"func() bool { x := __xar_m.(Vb).V; _ = x; return (x > 0) }()",
									),
									func() any {
										return alAnd(
											xarStrContainsP(l1Go, "alVecSum("),
											func() any {
												return xarStrContainsP(l2Py, "from __future__ import annotations")
											},
										)
									},
								)
							},
						)
						allOk := alAnd(
							ok1j,
							func() any {
								return alAnd(
									ok1t,
									func() any {
										return alAnd(
											ok3g,
											func() any {
												return alAnd(
													ok4g,
													func() any {
														return alAnd(
															okl1,
															func() any {
																return alAnd(okm2, func() any { return alAnd(okl2, func() any { return txtOk }) })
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
						return alValues(allOk, func() any { if alTruthy(allOk) { return "" }; return alCat("m1-l2[1j=", xarOkstr(ok1j, e1j), " 1t=", xarOkstr(ok1t, e1t), " 3g=", xarOkstr(ok3g, e3g), " 4g=", xarOkstr(ok4g, e4g), " l1=", xarOkstr(okl1, el1), xarStMFlags("m2"(okm2), "l2"(okl2), "txt"(txtOk)), "]") }())
					}(),
				)
			}(),
		)
	}
}

// Verify extra review regressions: TS overlapping `:only` & inline-vs-external alias collision,
// Go `ret-typed` 2-arg `if` + return-position generic ADT, and Python top-level annotated `let`.
// !caps: (!io !fs !exec !try)
func xarStNeonAdvExtra(td any) (any, any) {
	sTsOnly := alCat("(module m1 (import path :only (join dir)) (def f () (join (dir \"a\") \"b\")))\n", "(module m2 (import path :only (join base)) (def g () (join (base \"a\") \"c\")))\n", "(import path :only (join))\n", "(def main () (join \"x\" \"y\"))\n")
	sTsInex := alCat("(module a.b (export f) (def f () 1))\n", "(import a.b :as s)\n", "(module m1 (import ext.foo :as s) (def g () (s/h)))\n", "(def main () (+ (s/f) (m1/g)))\n")
	sGoRet := alCat("(data (GBox a) (GBox (v a)) (GEmpty))\n", "(def pos-only ((x i64)) -> i64 (if (> x 0) x))\n", "(def mk ((n i64)) -> (GBox i64) (if (> n 0) (GBox n) (GEmpty)))\n", "(def mk-bare ((n i64)) -> (GBox i64) (if (> n 0) (GBox n) GEmpty))\n")
	sPyLet := "(let (((x Foo) 7)) x)\n"
	pt1 := xarParseLisp(sTsOnly)
	pt2 := xarParseLisp(sTsInex)
	pg := xarParseLisp(sGoRet)
	pp := xarParseLisp(sPyLet)
	if ((alHead(pt1) == nil) || (alHead(pt2) == nil) || (alHead(pg) == nil) || (alHead(pp) == nil)) {
		return nil, "parse error in adv extra"
	} else {
		t1Ts := xarStMRs(sTsOnly, alTail(pt1), "ts", nil)
		t2Ts := xarStMRs(sTsInex, alTail(pt2), "ts", nil)
		gGo := xarStMRs(sGoRet, alTail(pg), "go", nil)
		pPy := xarStMRs(sPyLet, alTail(pp), "py", nil)
		fT1 := xarPathJoin(td, "ex_t1.ts")
		fT2 := xarPathJoin(td, "ex_t2.ts")
		fGo := xarPathJoin(td, "ex_go.go")
		writeFile(fT1, t1Ts)
		writeFile(fT2, t2Ts)
		writeFile(fGo, gGo)
		okt1, et1 := xarValidateTs(fT1)
		okt2, et2 := xarValidateTs(fT2)
		okg, eg := xarValidateGo(fGo)
		xarSafeUnlink(fT1)
		xarSafeUnlink(fT2)
		xarSafeUnlink(fGo)
		okp := xarStRunPy(td, "py top annotated let", pPy, "print(x)", "7")
		txtOk := alAnd(
			xarStMChk(
				t1Ts,
				_has("import { join, dir } from \"./path\";", "import { base } from \"./path\";"),
				_no("import { join } from"),
			),
			func() any {
				return alAnd(
					xarHasAll(t2Ts, "import s = a.b;", "import * as s_2 from \"./ext/foo\";", "s_2.h()", "s.f()"),
					func() any {
						return alAnd(
							xarStMChk(
								gGo,
								_has("panic(\"non-exhaustive\")", "return GBoxVariant[int64]{V: n}", "return GEmpty[int64]{}"),
								_no("return nil"),
							),
							func() any {
								return xarStrContainsP(pPy, "from __future__ import annotations")
							},
						)
					},
				)
			},
		)
		allOk := alAnd(
			okt1,
			func() any {
				return alAnd(
					okt2,
					func() any {
						return alAnd(okg, func() any { return alAnd(okp, func() any { return txtOk }) })
					},
				)
			},
		)
		return allOk, func() any { if alTruthy(allOk) { return "" }; return alCat("extra[t1=", xarOkstr(okt1, et1), " t2=", xarOkstr(okt2, et2), " go=", xarOkstr(okg, eg), xarStMFlags("py"(okp), "txt"(txtOk)), "]") }()
	}
}

// Verify flat statement-level and expression-position rendering for `os-let`, `os-try`, `let-result`, and `let-some`.
// local
// !caps: (!io !fs !exec !try)
func xarStMonadicMacros(td any) (any, any) {
	sMotd := alCat("(import os :as os)\n", "(import macros :as mac)\n", "(import result :as r)\n", "(def read-motd ((ctx os/AppCtx)) -> os/OsProg\n", "  (let ((root (os/os-bag-dir ctx \"root\"))\n", "        (con (os/os-bag-console ctx \"console\")))\n", "    (cond\n", "      ((null root) (os/os-exit 1 \"missing root DirCap\"))\n", "      ((null con) (os/os-exit 1 \"missing ConsoleCap\"))\n", "      (t (os/os-let ((ro (os/os-attenuate-ro root))\n", "                     (f (os/os-open-at ro \"etc/motd\" 1))\n", "                     (txt (os/os-read f))\n", "                     (_ (os/os-println con txt)))\n", "           (os/os-try (w (os/os-write f \"tamper\"))\n", "             (if (os/osres-ok w)\n", "               (os/os-exit 2 \"unexpected write on RO handle\")\n", "               (os/os-exit 0 (cat \"RO write denied: \" (os/osres-err w))))))))))\n", "(def monadic-more ((a any) (b any) (x i64))\n", "  (progn\n", "    (mac/let-result (r/Ok r/Err) ((u a) (v b)) (r/Ok (+ u v)))\n", "    (let-some ((u a) (_ b)) (r/Some (+ u 1)))\n", "    (let ((e (let-result ((z a)) (+ z 1))))\n", "      (list e (os/os-let x) (os/os-try x) (let-result x) (let-some x)))))\n")
	pm := xarParseLisp(sMotd)
	if (alHead(pm) == nil) {
		return nil, "parse error in monadic macros fixture"
	} else {
		return xarStMRenderSrc(
			sMotd,
			alTail(pm),
			rs("rust")(py("py"), js("js"), ts("ts")),
			xarWithPyJsCheck(
				td,
				"monadic",
				py,
				js,
				pyOk,
				pyErr,
				jsOk,
				jsErr,
				func() any {
					fTs := xarPathJoin(td, "monadic.ts")
					writeFile(fTs, ts)
					tsOk, tsErr := xarValidateTs(fTs)
					xarSafeUnlink(fTs)
					rsOk := xarStMChk(
						rs,
						_has(
							"// os-let: sequential kernel requests (exits 1 on capability denial)",
							"let ro = os::os_step(os::os_attenuate_ro(root));",
							"let f = os::os_step(os::os_open_at(ro, \"etc/motd\", 1));",
							"let txt = os::os_step(os::os_read(f));",
							"let _ = os::os_step(os::os_println(con, txt));",
							"let w = os::os_try(os::os_write(f, \"tamper\"));",
							"// let-result: short-circuits on Err",
							"let u = a?;",
							"// let-some: short-circuits on None",
							"let _ = b?;",
							"vec![e, os::os_let(x), os::os_try(x), let_result(x), let_some(x)]",
						),
						_no("os::os_let(ro(", "(|ro|"),
					)
					pyTxt := xarHasAll(
						py,
						"# os-let: sequential kernel requests (exits 1 on capability denial)",
						"ro = os.os_step(os.os_attenuate_ro(root))",
						"w = os.os_try(os.os_write(f, \"tamper\"))",
						"u = unwrap_ok(a)",
						"_ = unwrap_some(b)",
					)
					jsTxt := xarHasAll(
						js,
						"const ro = os.osStep(os.osAttenuateRo(root));",
						"const w = os.osTry(os.osWrite(f, \"tamper\"));",
						"const u = unwrapOk(a);",
						"const _ = unwrapSome(b);",
					)
					allOk := alAnd(
						pyOk,
						func() any {
							return alAnd(
								jsOk,
								func() any {
									return alAnd(
										tsOk,
										func() any {
											return alAnd(rsOk, func() any { return alAnd(pyTxt, func() any { return jsTxt }) })
										},
									)
								},
							)
						},
					)
					return alValues(allOk, func() any { if alTruthy(allOk) { return "" }; return alCat("monadic[py=", xarOkstr(pyOk, pyErr), " js=", xarOkstr(jsOk, jsErr), " ts=", xarOkstr(tsOk, tsErr), xarStMFlags("rs"(rsOk), "pyt"(pyTxt), "jst"(jsTxt)), "]") }())
				}(),
			),
		)
	}
}

// Regression suite covering all adversarial review findings (H1-H6, M1-M4, L1-L2, plus rebase/extra fixes).
// !caps: (!io !fs !exec !try)
func xarStNeonAdv12(td any) any {
	ok1, err1 := xarStNeonAdvH1H6(td)
	ok2, err2 := xarStNeonAdvM1L2(td)
	ok3, err3 := xarStNeonAdvExtra(td)
	ok4, err4 := xarStMonadicMacros(td)
	ok := alAnd(
		ok1,
		func() any {
			return alAnd(ok2, func() any { return alAnd(ok3, func() any { return ok4 }) })
		},
	)
	return xarStReport(
		"neon-adv-12",
		ok,
		func() any { if alTruthy(ok) { return "H1-H6/M1-M4/L1-L2 + TS :only/inline-alias + Go ret-typed if/ADT + Py top-let + monadic macros ok" }; return alCat(err1, " ", err2, " ", err3, " ", err4) }(),
	)
}

// Render one self-test source across all seven targets, returning the views in
// py/js/ts/rust/go/erl/compact order so one case can assert on every target at once.
func xarStRenderAll7(src any, forms any) any {
	return xarStMRenderSrc(
		src,
		forms,
		py("py")(js("js"), ts("ts"), rs("rust"), go_("go"), er("erl"), cp(_cmpSrc, nil)),
		[]any{py, js, ts, rs, go_, er, cp},
	)
}

// Live-validate the rendered views of one self-test source with python3, node, Node TS stripping,
// rustc, gofmt and erlc, skipping only the Rust check for sources using unmodelled Rust helpers.
// !caps: (!io !fs !exec !try)
func xarStValidateAll7(td any, tag any, rv any, rustLive any) (any, any) {
	fPy := xarPathJoin(td, alCat(tag, ".py"))
	fJs := xarPathJoin(td, alCat(tag, ".js"))
	fTs := xarPathJoin(td, alCat(tag, ".ts"))
	fRs := xarPathJoin(td, alCat(tag, ".rs"))
	fGo := xarPathJoin(td, alCat(tag, ".go"))
	writeFile(fPy, alAt(rv, 0))
	writeFile(fJs, alAt(rv, 1))
	writeFile(fTs, alAt(rv, 2))
	writeFile(fRs, alAt(rv, 3))
	writeFile(fGo, alAt(rv, 4))
	okp, ep := xarValidatePy(fPy)
	okj, ej := xarValidateJs(fJs)
	okt, et := xarValidateTs(fTs)
	okr, er := func() any { if alTruthy(rustLive) { return xarValidateRust(fRs, td) }; return alValues(true, "SKIPPED-BY-CASE") }()
	okg, eg := xarValidateGo(fGo)
	oke, ee := xarStCheckErlStr(td, alAt(rv, 5))
	xarSafeUnlink(fPy)
	xarSafeUnlink(fJs)
	xarSafeUnlink(fTs)
	xarSafeUnlink(fRs)
	xarSafeUnlink(fGo)
	return alAnd(
		okp,
		func() any {
			return alAnd(
				okj,
				func() any {
					return alAnd(
						okt,
						func() any {
							return alAnd(okr, func() any { return alAnd(okg, func() any { return oke }) })
						},
					)
				},
			)
		},
	), alCat(tag, ": py=", xarOkstr(okp, ep), " js=", xarOkstr(okj, ej), " ts=", xarOkstr(okt, et), " rs=", xarOkstr(okr, er), " go=", xarOkstr(okg, eg), " erl=", xarOkstr(oke, ee))
}

// Assert that the rendered views of the bar-escaped slash struct/ADT reproducer name the right
// struct record, enum and variants on every target (AdvRev-B R1 regression).
func xarStW8SlashAdtOk(rv any) any {
	return alAnd(
		xarHasAll(alAt(rv, 0), "class SDivA:", "class VDivA:", "class WDivA:", "DDivA = VDivA | WDivA"),
		func() any {
			return alAnd(
				xarHasAll(alAt(rv, 1), "class SDivA", "tag: \"VDivA\"", "tag: \"WDivA\""),
				func() any {
					return alAnd(
						xarHasAll(alAt(rv, 2), "export interface SDivA", "export type DDivA =", "tag: \"WDivA\""),
						func() any {
							return alAnd(
								xarHasAll(
									alAt(rv, 3),
									"pub struct SDivA",
									"pub enum DDivA",
									"pub fn make_s_div_a",
									"SDivA { x }",
									"DDivA::VDivA(y)",
									"DDivA::WDivA(z)",
								),
								func() any {
									return alAnd(
										(!(alTruthy(xarStrContainsP(alAt(rv, 3), "VDivDDivA")))),
										func() any {
											return alAnd(
												(!(alTruthy(xarStrContainsP(alAt(rv, 3), "SDivA(x)")))),
												func() any {
													return alAnd(
														xarHasAll(alAt(rv, 4), "type SDivA struct", "type VDivA struct", "type WDivA struct"),
														func() any {
															return alAnd(
																xarHasAll(
																	alAt(rv, 5),
																	"-record(s_div_a, {x})",
																	"#s_div_a{x = X}",
																	"{v_div_a, Y}",
																	"{w_div_a, Z}",
																	"make_s_div_a(10)",
																),
																func() any {
																	return alAnd(
																		(!(alTruthy(xarStrContainsP(alAt(rv, 5), "#s__a{")))),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xarStrContainsP(alAt(rv, 5), "{a, Y}")))),
																				func() any {
																					return xarHasAll(
																						alAt(rv, 6),
																						"(struct |S/a| (x i64))",
																						"(data |D/a| (|V/a| (y i64)) (|W/a| (z i64)))",
																						"(|make-S/a| 10)",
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
}

// Assert that top-level slash names coexisting with a same-named `(module m ...)` resolve to the
// top-level entity while genuine module members keep their module qualification (AdvRev-B R1b).
func xarStW8SlashModOk(rv any, rva any) any {
	return alAnd(
		xarHasAll(alAt(rv, 0), "class M__MyStruct:", "class MDivS:", "m__foo()"),
		func() any {
			return alAnd(
				xarHasAll(alAt(rv, 3), "pub struct MDivS", "MDivD::MDivV", "m::foo()"),
				func() any {
					return alAnd(
						(!(alTruthy(xarStrContainsP(alAt(rv, 3), "MDivMDivD")))),
						func() any {
							return alAnd(
								xarHasAll(alAt(rv, 5), "-record(m_div_s, {x})", "#m_div_s{x = X}", "{m_div_v, Y}", "m__foo()"),
								func() any {
									return alAnd(
										xarHasAll(alAt(rva, 0), "m_div_s_p(make_m_div_s(5))", "m_div_s_x(make_m_div_s(6))", "m__foo()"),
										func() any {
											return alAnd(
												(!(alTruthy(xarStrContainsP(alAt(rva, 0), "m__s_x")))),
												func() any {
													return alAnd(
														xarHasAll(alAt(rva, 3), "m_div_s_x(make_m_div_s(6))", "m::foo()"),
														func() any {
															return alAnd(
																(!(alTruthy(xarStrContainsP(alAt(rva, 3), "m::s_x")))),
																func() any {
																	return alAnd(
																		xarHasAll(
																			alAt(rva, 5),
																			"m_div_s_x(#m_div_s{x = Val}) -> Val.",
																			"m_div_s_x(make_m_div_s(6))",
																			"m__foo()",
																		),
																		func() any {
																			return (!(alTruthy(xarStrContainsP(alAt(rva, 5), "m__s_x"))))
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
}

// Rust `make-<struct>` constructors are synthesized rather than declared, so they must pass through the same
// injective mangling as source names: two structs differing only in `-` vs `_`, and a user `make_x` def beside
// `(struct x ...)`, must render as distinct `pub fn`s that `rustc` accepts (W8-Rev-BugTools-Merge R3).
// !caps: (!io !fs !exec !try)
func xarStW8CtorMangle(td any) any {
	s4 := alCat("(struct a-b (x i64))\n", "(struct a_b (y i64))\n", "(def main () -> i64 42)\n")
	s5 := alCat("(struct point (x i64))\n", "(def make_point () -> i64 1)\n", "(def main () -> i64 (make_point))\n")
	p4 := xarParseLisp(s4)
	p5 := xarParseLisp(s5)
	if ((alHead(p4) == nil) || (alHead(p5) == nil)) {
		return []any{nil, "parse error in w8 ctor-mangle case"}
	} else {
		r4 := xarStMRs(s4, alTail(p4), "rust", nil)
		r5 := xarStMRs(s5, alTail(p5), "rust", nil)
		f4 := xarPathJoin(td, "w8_ctor4.rs")
		f5 := xarPathJoin(td, "w8_ctor5.rs")
		writeFile(f4, r4)
		writeFile(f5, r5)
		ok4, e4 := xarValidateRust(f4, td)
		ok5, e5 := xarValidateRust(f5, td)
		xarSafeUnlink(f4)
		xarSafeUnlink(f5)
		namesOk := alAnd(
			xarHasAll(r4, "pub fn make_a_b(x: i64) -> AB", "pub fn make_a_b_2(y: i64) -> AB2"),
			func() any {
				return xarHasAll(r5, "pub fn make_point_2(x: i64) -> Point", "pub fn make_point() -> i64")
			},
		)
		ok := alAnd(ok4, func() any { return alAnd(ok5, func() any { return namesOk }) })
		return []any{
			ok,
			alCat(xarStMOkstrs("ctor-dash-underscore"(ok4, e4), "ctor-vs-userdef"(ok5, e5)), " distinct_names=", xarStMTf(namesOk)),
		}
	}
}

// Verify bar-escaped slash type/struct names across all 7 targets plus module-qualified types and compact `|->|` return types.
// !caps: (!io !fs !exec !try)
func xarStW8BugRender(td any) any {
	s1 := "(type |T/a| (? i64))\n(struct |S/a| (x i64))\n(def main () -> i64 42)\n"
	s1m := alCat("(module m\n", "  (export MyStruct)\n", "  (struct MyStruct (v i64)))\n", "(import m)\n", "(type |m/a| (? i64))\n", "(def take-s ((s m/MyStruct)) -> i64 1)\n", "(def main () -> i64 42)\n")
	s2 := alCat("(type (map-get a) (list a))\n", "(def f ((x (map-get i64))) |->| (map-get i64) x)\n", "(def g () -> (fn ((map-get i64)) (map-get i64))\n", "  (lambda ((x (map-get i64))) |->| (map-get i64) x))\n", "(def main () -> i64 (car (f (list 42))))\n")
	s3 := alCat("(struct |S/a| (x i64))\n", "(data |D/a| (|V/a| (y i64)) (|W/a| (z i64)))\n", "(def f ((s |S/a|) (d |D/a|)) -> i64\n", "  (+ (match s ((|S/a| x) x))\n", "     (match d ((|V/a| y) y) ((|W/a| z) z))))\n", "(def main () -> i64 (f (|make-S/a| 10) (|W/a| 20)))\n")
	s3m := alCat("(module m\n", "  (export MyStruct foo)\n", "  (struct MyStruct (v i64))\n", "  (def foo () -> i64 7))\n", "(import m)\n", "(struct |m/s| (x i64))\n", "(data |m/D| (|m/V| (y i64)))\n", "(def use-m ((s |m/s|) (d |m/D|)) -> i64\n", "  (+ (match s ((|m/s| x) x)) (match d ((|m/V| y) y)) (m/foo)))\n", "(def main () -> i64 (use-m (|make-m/s| 1) (|m/V| 3)))\n")
	s3a := alCat("(struct |m/s| (x i64))\n", "(module m\n", "  (export foo)\n", "  (def foo () -> i64 7))\n", "(import m)\n", "(def g () -> i64 (if (|m/s-p| (|make-m/s| 5)) (|m/s-x| (|make-m/s| 6)) (m/foo)))\n", "(def main () -> i64 (g))\n")
	p1 := xarParseLisp(s1)
	p1m := xarParseLisp(s1m)
	p2 := xarParseLisp(s2)
	p3 := xarParseLisp(s3)
	p3m := xarParseLisp(s3m)
	p3a := xarParseLisp(s3a)
	if ((alHead(p1) == nil) ||
		(alHead(p1m) == nil) ||
		(alHead(p2) == nil) ||
		(alHead(p3) == nil) ||
		(alHead(p3m) == nil) ||
		(alHead(p3a) == nil)) {
		return xarStReport("w8-bug-render", nil, "parse error in w8-bug-render self-test")
	} else {
		return xarStMRenderSrc(
			s1,
			alTail(p1),
			r1Py("py")(r1Js("js"), r1Ts("ts"), r1Rs("rust"), r1Go("go"), r1Er("erl")),
			xarStMRenderSrc(
				s1m,
				alTail(p1m),
				r1mPy("py")(r1mTs("ts"), r1mRs("rust"), r1mGo("go")),
				func() any {
					r2Cmp := xarStMRcmpSrc(s2, alTail(p2), nil)
					fPy := xarPathJoin(td, "w8_r1.py")
					fJs := xarPathJoin(td, "w8_r1.js")
					fTs := xarPathJoin(td, "w8_r1.ts")
					fRs := xarPathJoin(td, "w8_r1.rs")
					fGo := xarPathJoin(td, "w8_r1.go")
					fmTs := xarPathJoin(td, "w8_r1m.ts")
					fmRs := xarPathJoin(td, "w8_r1m.rs")
					fmGo := xarPathJoin(td, "w8_r1m.go")
					writeFile(fPy, r1Py)
					writeFile(fJs, r1Js)
					writeFile(fTs, r1Ts)
					writeFile(fRs, r1Rs)
					writeFile(fGo, r1Go)
					writeFile(fmTs, r1mTs)
					writeFile(fmRs, r1mRs)
					writeFile(fmGo, r1mGo)
					okp, ep := xarValidatePy(fPy)
					okj, ej := xarValidateJs(fJs)
					okt, et := xarValidateTs(fTs)
					okr, er := xarValidateRust(fRs, td)
					okg, eg := xarValidateGo(fGo)
					oke, ee := xarStCheckErlStr(td, r1Er)
					okmt, emt := xarValidateTs(fmTs)
					okmr, emr := xarValidateRust(fmRs, td)
					okmg, emg := xarValidateGo(fmGo)
					xarSafeUnlink(fPy)
					xarSafeUnlink(fJs)
					xarSafeUnlink(fTs)
					xarSafeUnlink(fRs)
					xarSafeUnlink(fGo)
					xarSafeUnlink(fmTs)
					xarSafeUnlink(fmRs)
					xarSafeUnlink(fmGo)
					rv3 := xarStRenderAll7(s3, alTail(p3))
					rv3m := xarStRenderAll7(s3m, alTail(p3m))
					rv3a := xarStRenderAll7(s3a, alTail(p3a))
					ok3, e3 := xarStValidateAll7(td, "w8_s3", rv3, true)
					ok3m, e3m := xarStValidateAll7(td, "w8_s3m", rv3m, true)
					ok3a, e3a := xarStValidateAll7(td, "w8_s3a", rv3a, nil)
					t1Ok := alAnd(
						xarHasAll(r1Py, "type TDivA =", "class SDivA:"),
						func() any {
							return alAnd(
								xarHasAll(r1Js, "TDivA", "class SDivA"),
								func() any {
									return alAnd(
										xarHasAll(r1Ts, "export type TDivA =", "export interface SDivA"),
										func() any {
											return alAnd(
												xarHasAll(r1Rs, "pub type TDivA =", "pub struct SDivA"),
												func() any {
													return alAnd(
														xarHasAll(r1Go, "type TDivA =", "type SDivA struct"),
														func() any {
															return ((!(alTruthy(xarStrContainsP(r1Py, "t.TDivA")))) &&
																(!(alTruthy(xarStrContainsP(r1Rs, "t::TDivA")))) &&
																(!(alTruthy(xarStrContainsP(r1Go, "t.TDivA")))))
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
					tmOk := alAnd(
						xarHasAll(r1mPy, "type MDivA =", "M__MyStruct"),
						func() any {
							return alAnd(
								xarHasAll(r1mTs, "export type MDivA =", "m.MyStruct"),
								func() any {
									return alAnd(
										xarHasAll(r1mRs, "pub type MDivA =", "m::MyStruct"),
										func() any {
											return xarHasAll(r1mGo, "type MDivA =", "M__MyStruct")
										},
									)
								},
							)
						},
					)
					c2Ok := xarStMChk(
						r2Cmp,
						_has(
							"(def f ((x (map-get i64))) |->| (map-get i64) x)",
							"(lambda ((x (map-get i64))) |->| (map-get i64) x)",
						),
						_no("(get i64)"),
					)
					saOk := xarStW8SlashAdtOk(rv3)
					smOk := xarStW8SlashModOk(rv3m, rv3a)
					cm := xarStW8CtorMangle(td)
					cmOk := alAt(cm, 0)
					allOk := alAnd(
						okp,
						func() any {
							return alAnd(
								okj,
								func() any {
									return alAnd(
										okt,
										func() any {
											return alAnd(
												okr,
												func() any {
													return alAnd(
														okg,
														func() any {
															return alAnd(
																oke,
																func() any {
																	return alAnd(
																		okmt,
																		func() any {
																			return alAnd(
																				okmr,
																				func() any {
																					return alAnd(
																						okmg,
																						func() any {
																							return alAnd(
																								t1Ok,
																								func() any {
																									return alAnd(
																										tmOk,
																										func() any {
																											return alAnd(
																												c2Ok,
																												func() any {
																													return alAnd(
																														ok3,
																														func() any {
																															return alAnd(
																																ok3m,
																																func() any {
																																	return alAnd(
																																		ok3a,
																																		func() any {
																																			return alAnd(saOk, func() any { return alAnd(smOk, func() any { return cmOk }) })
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
						"w8-bug-render",
						allOk,
						func() any {
							if alTruthy(allOk) {
								return "bar-escaped slash types, slash struct/ADT match patterns, slash-vs-module names across all 7 targets, compact |->| def/lambda and injectively mangled synthesized Rust make-* constructors ok"
							} else {
								return alCat(xarStMOkstrs(
									"py"(okp, ep),
									"js"(okj, ej),
									"ts"(okt, et),
									"rs"(okr, er),
									"go"(okg, eg),
									"erl"(oke, ee),
									"mts"(okmt, emt),
									"mrs"(okmr, emr),
									"mgo"(okmg, emg),
								), xarStMFlags("t1"(t1Ok), "tm"(tmOk), "c2"(c2Ok)), " [", e3, "] [", e3m, "] [", e3a, "]", xarStMFlags("sa"(saOk), "sm"(smOk)), " [", alAt(cm, 1), "]")
							}
						}(),
					)
				}(),
			),
		)
	}
}

// Alien source exercising every Wave-T9A typing form: closed unions `(or T1 T2 ...)` (bare, nested,
// generic, and inside `list`/`fn`/`pid`), typed actor handles `(pid M)`, and typed plus untyped
// `&rest` variadics.
func xarStT9aSrc() any {
	return alCat("(type IntOrStr (or i64 str))\n", "(type IntWorker (pid i64))\n", "(type (OrFirst a) (or a i64))\n", "(type (PidOf a) (pid a))\n", "(type UnionList (list (or i64 str)))\n", "(type UnionFn (fn ((or i64 str)) (or i64 str)))\n", "(type SymOrStr (or sym str))\n", "(def t9a-tag ((x (or i64 str))) -> str\n", "  (if (stringp x) \"str\" \"int\"))\n", "(def t9a-echo-pid ((p (pid i64))) -> (pid i64) p)\n", "(def t9a-pid-ok ((p (pid (or i64 str)))) -> bool\n", "  (pidp p))\n", "(def t9a-union-len ((xs (list (or i64 str)))) -> i64\n", "  (len xs))\n", "(def t9a-count-rest ((a i64) &rest (xs (list i64))) -> i64\n", "  (+ a (len xs)))\n", "(def t9a-str-rest (&rest (ss (list str))) -> i64\n", "  (len ss))\n", "(def t9a-plain-rest ((a i64) &rest xs) -> i64\n", "  (+ a (len xs)))\n", "(def (t9a-first-or a) ((x (or a i64))) -> (or a i64) x)\n", "(def t9a-demo () -> i64\n", "  (+ (+ (t9a-count-rest 1 2 3 4) (t9a-str-rest \"a\" \"b\"))\n", "     (+ (+ (t9a-union-len (list 1 \"x\" 2)) (len (t9a-tag 7)))\n", "        (t9a-plain-rest 5 7 8))))\n")
}

// Fully typed Wave-T9A source whose Rust view is self-contained, so `rustc` can type-check the
// rendered `AlienVal` union, `Pid<M>` handle, and `Vec<T>` variadic signatures for real.
func xarStT9aRsSrc() any {
	return alCat("(type IntOrStr (or i64 str))\n", "(type IntWorker (pid i64))\n", "(type (PidOf a) (pid a))\n", "(type (OrFirst a) (or a i64))\n", "(type Nested (or i64 (or str bool)))\n", "(def t9a-rs-pid ((p (pid i64))) -> (pid i64) p)\n", "(def t9a-rs-union ((x (or i64 str))) -> (or i64 str) x)\n", "(def t9a-rs-rest ((a i64) &rest (xs (list i64))) -> i64 a)\n", "(def t9a-rs-call () -> i64 (+ (t9a-rs-rest 1 2 3 4) (t9a-rs-rest 5)))\n")
}

// Host-view shim supplying the ambient `Pid<M>` handle and `AlienVal` closed-union value the Rust
// view is written against (the Rust target is a view over the host's value type, as `Val` already is).
func xarStT9aRsShim() any {
	return alCat("use core::marker::PhantomData;\n", "#[derive(Debug, Clone, Copy, PartialEq, Eq)]\n", "pub struct Pid<M>(pub i64, pub PhantomData<M>);\n", "#[derive(Debug, Clone, PartialEq)]\n", "pub struct AlienVal<T>(pub i64, pub PhantomData<T>);\n")
}

// Python/JavaScript definitions for the Alien predicates the Wave-T9A source narrows unions with, so
// the rendered views run end to end under python3 and node.
func xarStT9aPyTail() any {
	return alCat("def stringp(x): return isinstance(x, str)\n", "def pidp(x): return isinstance(x, int)\n", "print(t9a_demo())\n")
}

// Node tail defining the same narrowing predicates before invoking the rendered demo.
func xarStT9aJsTail() any {
	return alCat("const stringp = (x) => typeof x === \"string\";\n", "const pidp = (x) => typeof x === \"bigint\";\n", "console.log(String(t9aDemo()));\n")
}

// Assert the Python view renders unions as PEP 604 alternatives, typed actors as `Pid[M]`, and typed
// `&rest` as a per-element `*xs: T` variadic (never the old `_rest` placeholder parameter).
func xarStT9aPyOk(py any) any {
	return xarStMChk(
		py,
		_has(
			"type IntOrStr = int | str",
			"type IntWorker = Pid[int]",
			"type OrFirst[A] = A | int",
			"type PidOf[A] = Pid[A]",
			"type UnionList = list[int | str]",
			"type SymOrStr = str",
			"def t9a_tag(x: int | str) -> str:",
			"def t9a_echo_pid(p: Pid[int]) -> Pid[int]:",
			"def t9a_pid_ok(p: Pid[int | str]) -> bool:",
			"def t9a_count_rest(a: int, *xs: int) -> int:",
			"def t9a_str_rest(*ss: str) -> int:",
			"def t9a_plain_rest(a: int, *xs) -> int:",
			"def t9a_first_or[A](x: A | int) -> A | int:",
		),
		_no(", _rest", "Or["),
	)
}

// Assert the JSDoc view spells unions as parenthesized alternatives, typed actors as `Pid<M>`, and
// variadics with the native `...xs` rest form.
func xarStT9aJsOk(js any) any {
	return xarStMChk(
		js,
		_has(
			"@typedef {(bigint | string)} IntOrStr",
			"@typedef {Pid<bigint>} IntWorker",
			"@typedef {Pid<A>} PidOf",
			"@param {(bigint | string)} x",
			"@param {Pid<bigint>} p",
			"function t9aCountRest(a, ...xs)",
			"@param {...bigint} xs",
			"function t9aStrRest(...ss)",
			"function t9aPlainRest(a, ...xs)",
		),
		_no(", _rest"),
	)
}

// Assert the TypeScript view renders unions as `T1 | T2` (parenthesized inside array element
// position), typed actors as `Pid<M>`, and typed `&rest` as `...xs: readonly T[]`.
func xarStT9aTsOk(ts any) any {
	return xarStMChk(
		ts,
		_has(
			"export type IntOrStr = bigint | string;",
			"export type IntWorker = Pid<bigint>;",
			"export type OrFirst<A> = A | bigint;",
			"export type PidOf<A> = Pid<A>;",
			"export type UnionList = readonly (bigint | string)[];",
			"export type UnionFn = ((a0: bigint | string) => bigint | string);",
			"export type SymOrStr = string;",
			"export function t9aTag(x: bigint | string): string {",
			"export function t9aPidOk(p: Pid<bigint | string>): boolean {",
			"export function t9aCountRest(a: bigint, ...xs: readonly bigint[]): bigint {",
			"export function t9aStrRest(...ss: readonly string[]): bigint {",
			"export function t9aPlainRest(a: bigint, ...xs: readonly unknown[]): bigint {",
		),
		_no(", _rest"),
	)
}

// Assert the Rust view renders unions as a commented `AlienVal`, typed actors as `Pid<M>`, and typed
// `&rest` as an owned `Vec<T>` tail.
func xarStT9aRsOk(rs any) any {
	return xarHasAll(
		rs,
		"pub type IntOrStr = AlienVal<(i64, String)>;",
		"pub type IntWorker = Pid<i64>;",
		"pub type OrFirst<A> = AlienVal<(A, i64)>;",
		"pub type PidOf<A> = Pid<A>;",
		"pub type UnionList = Vec<AlienVal<(i64, String)>>;",
		"pub type SymOrStr = AlienVal<(Symbol, String)>;",
		"pub fn t9a_pid_ok(p: Pid<AlienVal<(i64, String)>>) -> bool {",
		"pub fn t9a_count_rest(a: i64, xs: Vec<i64>) -> i64 {",
		"pub fn t9a_str_rest(ss: Vec<String>) -> i64 {",
	)
}

// Assert the Go view documents unions in an `any` comment, instantiates the generic `AlPid[M]`
// handle, and emits native `xs ...T` variadics.
func xarStT9aGoOk(goOut any) any {
	return xarStMChk(
		goOut,
		_has(
			"type AlPid[M any] any",
			"type IntOrStr = any /* int64 | string */",
			"type IntWorker = AlPid[int64]",
			"type OrFirst[A any] = any /* A | int64 */",
			"type PidOf[A any] = AlPid[A]",
			"type UnionList = []any /* int64 | string */",
			"type SymOrStr = any /* AlSym | string */",
			"func t9aPidOk(p AlPid[any /* int64 | string */]) bool {",
			"func t9aCountRest(a int64, xs ...int64) int64 {",
			"func t9aStrRest(ss ...string) int64 {",
			"func t9aPlainRest(a int64, xs ...any) int64 {",
		),
		_no("type AlPid any"),
	)
}

// Assert the Erlang view emits real `-type` attributes for unions, erases the message type of
// `(pid M)` to `pid()`, and packs a variadic tail into the single list argument its arity declares.
func xarStT9aErlOk(erlOut any) any {
	return xarStMChk(
		erlOut,
		_has(
			"-type intorstr() :: integer() | string().",
			"-type intworker() :: pid().",
			"-type orfirst(A) :: A | integer().",
			"-type pidof(_A) :: pid().",
			"-type unionlist() :: list(integer() | string()).",
			"-type unionfn() :: fun((integer() | string()) -> integer() | string()).",
			"-type symorstr() :: atom() | string().",
			"t9a_count_rest/2",
			"t9a_str_rest/1",
			"% -spec t9a_count_rest(integer(), list(integer())) -> integer().",
			"% -spec t9a_echo_pid(pid()) -> pid().",
			"t9a_count_rest(1, [2, 3, 4])",
			"t9a_str_rest([\"a\", \"b\"])",
			"t9a_plain_rest(5, [7, 8])",
		),
		_no("pid(integer())", "%% -type intorstr"),
	)
}

// Extra Alien source pinning the two Wave-T9A spellings the shared fixture never reaches in the
// C++20 view: the untyped `pid` handle (`AlPid<>`) and a nested union, which flattens into one
// comment because C++ block comments do not nest.
func xarStT9aCppExtraSrc() any {
	return alCat("(type AnyWorker pid)\n", "(type Nested (or i64 (or str bool)))\n", "(def t9a-cpp-any-pid ((p pid)) -> pid p)\n", "(def t9a-cpp-nested ((x (or i64 (or str bool)))) -> (or i64 (or str bool)) x)\n")
}

// Assert the C++20 view spells closed unions as an `AlVal` value plus an alternatives comment,
// typed actors as the generic `AlPid<M>` handle, and a typed `&rest` tail as one
// `const std::vector<T>&` parameter the call site fills with a braced list.
func xarStT9aCppOk(cppOut any, cppX any) any {
	return alAnd(
		xarStMChk(
			cppOut,
			_has(
				"template <typename M = void>\nstruct AlPid {",
				"using IntOrStr = AlVal /* int64_t | std::string */;",
				"using IntWorker = AlPid<int64_t>;",
				"template <typename A = AlVal>\nusing OrFirst = AlVal /* A | int64_t */;",
				"template <typename A = AlVal>\nusing PidOf = AlPid<A>;",
				"using UnionList = std::vector<AlVal /* int64_t | std::string */>;",
				"using UnionFn = std::function<AlVal /* int64_t | std::string */(AlVal /* int64_t | std::string */)>;",
				"using SymOrStr = AlVal /* AlSym | std::string */;",
				"[[nodiscard]] std::string t9a_tag(AlVal /* int64_t | std::string */ x) {",
				"[[nodiscard]] AlPid<int64_t> t9a_echo_pid(AlPid<int64_t> p) {",
				"[[nodiscard]] bool t9a_pid_ok(AlPid<AlVal /* int64_t | std::string */> p) {",
				"al_is_pid(p)",
				"[[nodiscard]] int64_t t9a_count_rest(int64_t a, const std::vector<int64_t>& xs) {",
				"[[nodiscard]] int64_t t9a_str_rest(const std::vector<std::string>& ss) {",
				"[[nodiscard]] int64_t t9a_plain_rest(int64_t a, const std::vector<AlVal>& xs) {",
				"t9a_count_rest(int64_t{1}, {int64_t{2}, int64_t{3}, int64_t{4}})",
				"t9a_str_rest({\"a\", \"b\"})",
				"t9a_plain_rest(int64_t{5}, {int64_t{7}, int64_t{8}})",
			),
			_no("Or<", ", _rest", "using AlPid = int64_t;"),
		),
		func() any {
			return xarHasAll(
				cppX,
				"using AnyWorker = AlPid<>;",
				"using Nested = AlVal /* int64_t | std::string | bool */;",
				"[[nodiscard]] AlPid<> t9a_cpp_any_pid(AlPid<> p) {",
			)
		},
	)
}

// Assert both compact rewriters round-trip every Wave-T9A form verbatim and still re-read as Alien.
func xarStT9aCmpOk(cmpSrc any, cmpAst any) any {
	return alAnd(
		(!(alHead(xarParseLisp(cmpSrc)) == nil)),
		func() any {
			return alAnd(
				(!(alHead(xarParseLisp(cmpAst)) == nil)),
				func() any {
					return alAnd(
						xarHasAll(
							cmpSrc,
							"(type IntOrStr (or i64 str))",
							"(type IntWorker (pid i64))",
							"(type (OrFirst a) (or a i64))",
							"(def t9a-pid-ok ((p (pid (or i64 str)))) -> bool",
							"&rest (xs (list i64))",
							"(def t9a-str-rest (&rest (ss (list str))) -> i64",
							"(def t9a-plain-rest ((a i64) &rest xs) -> i64",
						),
						func() any {
							return xarHasAll(
								cmpAst,
								"(type intorstr (or i64 str))",
								"(type intworker (pid i64))",
								"(type (orfirst a) (or a i64))",
								"&rest (xs (list i64))",
								"(def t9a-str-rest (&rest (ss (list str))) -> i64",
								"(def t9a-plain-rest ((a i64) &rest xs) -> i64",
							)
						},
					)
				},
			)
		},
	)
}

// Check Wave-T9A closed unions, typed actor handles and variadics across the render targets.
// Validate with host tools and confirm compact round-trip and Python/JS results.
// !caps: (!io !fs !exec)
func xarStT9aTypesAllLangs(td any) any {
	src := xarStT9aSrc()
	rsSrc := xarStT9aRsSrc()
	cxSrc := xarStT9aCppExtraSrc()
	pres := xarParseLisp(src)
	rsPres := xarParseLisp(rsSrc)
	cxPres := xarParseLisp(cxSrc)
	if ((alHead(pres) == nil) || (alHead(rsPres) == nil) || (alHead(cxPres) == nil)) {
		return xarStReport("t9a-types-all-langs", nil, "parse error in t9a-types-all-langs fixtures")
	} else {
		forms := alTail(pres)
		rsForms := alTail(rsPres)
		cxForms := alTail(cxPres)
		return xarStMRenderSrc(
			src,
			forms,
			py("py")(
				js("js"),
				ts("ts"),
				rs("rust"),
				goOut(_go),
				erlOut("erl"),
				cmpSrc(_cmpSrc),
				cmpAst(_cmp),
			),
			func() any {
				rsLive := xarStMRs(rsSrc, rsForms, "rust", nil)
				cppOut := xarStMRs(src, forms, "cpp", nil)
				cppX := xarStMRs(cxSrc, cxForms, "cpp", nil)
				return xarWithPyJsCheck(
					td,
					"t9aty",
					py,
					js,
					pySynOk,
					pySynErr,
					jsSynOk,
					jsSynErr,
					xarStMWithVal(
						td,
						(tsOk(tsErr, "t9a_typing.ts", ts, "ts"))(
							goOk(goErr, "t9a_typing.go", goOut, "go"),
							rsOk(rsErr, "t9a_typing.rs", alCat(xarStT9aRsShim(), rsLive), "rust"),
							erlOk(erlErr, "alien_mod.erl", erlOut, "erl"),
							cppOk(cppErr, "t9a_cpp.cpp", cppOut, "cpp"),
							cppxOk(cppxErr, "t9a_cpp_x.cpp", cppX, "cpp"),
						),
						func() any {
							nodeb := xarWhichCached("node", td)
							jsRun, jsDet := xarExecExpect(
							"node",
							nodeb,
							[]any{nodeb, "-"},
							alCat(js, "\n", xarStT9aJsTail()),
							"19",
							"t9a-types node",
							alCat(td, "/x"),
						)
							pyRun := xarStRunPy(td, "t9a-types python", py, xarStT9aPyTail(), "19")
							pyChk := xarStT9aPyOk(py)
							jsChk := xarStT9aJsOk(js)
							tsChk := xarStT9aTsOk(ts)
							rsChk := alAnd(
								xarStT9aRsOk(rs),
								func() any {
									return xarHasAll(
										rsLive,
										"pub type Nested = AlienVal<(i64, String, bool)>;",
										"pub fn t9a_rs_union(x: AlienVal<(i64, String)>) -> AlienVal<(i64, String)> {",
										"pub fn t9a_rs_pid(p: Pid<i64>) -> Pid<i64> {",
										"pub fn t9a_rs_rest(a: i64, xs: Vec<i64>) -> i64 {",
										"(t9a_rs_rest(1, vec![2, 3, 4]) + t9a_rs_rest(5, vec![]))",
									)
								},
							)
							goChk := xarStT9aGoOk(goOut)
							erlChk := xarStT9aErlOk(erlOut)
							cmpOk := xarStT9aCmpOk(cmpSrc, cmpAst)
							cppChk := xarStT9aCppOk(cppOut, cppX)
							ok := alAnd(
								pySynOk,
								func() any {
									return alAnd(
										jsSynOk,
										func() any {
											return alAnd(
												tsOk,
												func() any {
													return alAnd(
														goOk,
														func() any {
															return alAnd(
																rsOk,
																func() any {
																	return alAnd(
																		erlOk,
																		func() any {
																			return alAnd(
																				cppOk,
																				func() any {
																					return alAnd(
																						cppxOk,
																						func() any {
																							return alAnd(
																								pyRun,
																								func() any {
																									return alAnd(
																										jsRun,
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
																																	return alAnd(
																																		rsChk,
																																		func() any {
																																			return alAnd(
																																				goChk,
																																				func() any {
																																					return alAnd(erlChk, func() any { return alAnd(cppChk, func() any { return cmpOk }) })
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
								"t9a-types-all-langs",
								ok,
								func() any {
									if alTruthy(ok) {
										return alCat("closed unions, typed (pid M) actors and typed &rest across all 8 targets + py/js run=19 + TS/rustc/gofmt/erlc/g++ -std=c++20 + compact ok", xarLiveSkipNote(jsDet, ""))
									} else {
										return alCat(xarStMOkstrs(
											"py-syn"(pySynOk, pySynErr),
											"js-syn"(jsSynOk, jsSynErr),
											"ts"(tsOk, tsErr),
											"go"(goOk, goErr),
											"rs"(rsOk, rsErr),
											"erl"(erlOk, erlErr),
											"cpp"(cppOk, cppErr),
											"cppx"(cppxOk, cppxErr),
										), " py-run=", xarStMTf(pyRun), " js-run=", func() any { if alTruthy(jsRun) { return "t" }; return alCat("nil(", jsDet, ")") }(), xarStMFlags(
											"py"(pyChk),
											"js"(jsChk),
											"ts-c"(tsChk),
											"rs-c"(rsChk),
											"go-c"(goChk),
											"erl-c"(erlChk),
											"cpp-c"(cppChk),
											"cmp"(cmpOk),
										))
									}
								}(),
							)
						}(),
					),
				)
			}(),
		)
	}
}

// Write one rendered C++20 test program to a temporary `.cpp` file, syntax-check via `g++ -std=c++20 -fsyntax-only`, and unlink it.
// !caps: (!io !fs !exec)
func xarStCppCheckOne(td any, stem any, srcCpp any) any {
	return xarStMWithVal(td, (ok(err, alCat(stem, ".cpp"), srcCpp, "cpp"))(), alValues(ok, err))
}

// Self-test verifying the C++20 renderer across `cpp`/`c++`/`cxx` aliases, namespaces, structs, `std::variant` ADTs,
// `std::optional`, `std::get_if` matching, infix/bitwise ops, `sexp(...)` GPU AST literals, docblocks, and `g++ -std=c++20`.
// !caps: (!io !fs !exec)
func xarStCpp(td any) any {
	normOk := (alEqual(xarNormLang("cpp"), "cpp") &&
		alEqual(xarNormLang("c++"), "cpp") &&
		alEqual(xarNormLang("cxx"), "cpp") &&
		alEqual(xarNormLang("C++"), "cpp"))
	richSrc := alCat(";;; ============================================================================\n", ";;; Section 1: Banner comment should NOT attach as docblock\n", ";;; ============================================================================\n", "(def no-banner-doc ((x i64)) -> i64 x)\n\n", ";; Detached comment before blank line.\n\n", "(def detached-doc ((x i64)) -> i64 x)\n\n", ";; Core GPU and ADT module.\n", "(module adt.core\n", "  ;; Generic option sum type.\n", "  (data (Option a) (None) (Some (val a)))\n", "  ;; Recursive integer list.\n", "  (data IntList (Nil) (Cons (head i64) (tail IntList)))\n", "  ;; Shape ADT via deftype.\n", "  (deftype Shape (Circle (r f64)) (Rect (w f64) (h f64)))\n", "  ;; Boxed value struct.\n", "  (struct (Box a) (val a))\n", "  ;; Self-recursive node struct.\n", "  (defstruct Node (id i64) (next Node))\n", "  ;; Unwraps positive option values.\n", "  ;; Falls back when None or non-positive.\n", "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n", "    (decreases fb)\n", "    (match opt\n", "      (None fb)\n", "      ((Some v) :when (> v 0) v)\n", "      ((Some _) fb)))\n", "  ;; Optional lookup returning (? i64).\n", "  (def safe-div ((a i64) (b i64)) -> (? i64)\n", "    (if (= b 0) nil (/ a b)))\n", "  ;; Bitwise and arithmetic helper.\n", "  (def bit-mix ((a i64) (b i64)) -> i64\n", "    (let* ((lo (fxand a 255))\n", "           (hi (fxshl (fxor b 1) 4))\n", "           (sh (fxshr hi 2))\n", "           (xr (fxxor lo sh)))\n", "      (+ (mod xr 97) (- a b))))\n", "  ;; Computes grid dimensions as typed vector.\n", "  (def launch-grid ((n i64) (bs i64)) -> (list i64)\n", "    (list (/ (+ n (- bs 1)) bs) 1 1))\n", "  ;; Pure macro inside module.\n", "  (defmacro when-ok (c &rest body)\n", "    `(if ,c (progn ,@body) nil)))\n\n", "(import adt.core :as adt)\n\n", ";; Mutual recursion forward-declaration test.\n", "(def is-even ((n i64)) -> bool (if (= n 0) t (is-odd (- n 1))))\n", "(def is-odd ((n i64)) -> bool (if (= n 0) nil (is-even (- n 1))))\n\n", ";; Keyword mangling + effects + lambda + quoted GPU kernel AST.\n", "(def foo-bar ((class i64) (template i64) (operator i64) (and i64)) -> i64 !io\n", "  (let ((f (lambda (x) (+ x 1))))\n", "    (progn\n", "      (print (str (funcall f class)))\n", "      (+ class template operator and))))\n", "(def foo_bar (x) x)\n", "(def gpu-kernel-ast () -> any\n", "  '(def-kernel axpy\n", "     ((alpha f32) (x (slice f32 global)) (out (slice f32 global mut)) (n i32))\n", "     (:block (32 1 1))\n", "     (let ((idx i64 (tid-x)))\n", "       (if (< idx (cast i64 n))\n", "         (put! out idx (* alpha (at x idx)))))))\n", ";; Global entrypoint renamed safely away from C++ int ::main.\n", "(def main () -> i64\n", "  (let* (((opt (adt/Option i64)) (adt/Some (adt/box-val (adt/make-box 42))))\n", "         ((v i64) (adt/unwrap-pos opt 0))\n", "         (d (adt/safe-div v 2))\n", "         (raw \"a\\nb\\t\\\"", bytesByte(255), bytesByte(128), "ok\")\n", "         (ast (gpu-kernel-ast)))\n", "    (if (and (is-even 4) (!= v 0) (not (null d)) (not (null raw)) (not (null ast)))\n", "      (+ v (adt/bit-mix 10 3))\n", "      0)))\n")
	pres1 := xarParseLisp(xarStSyntheticSrc())
	pres2 := xarParseLisp(richSrc)
	if ((alHead(pres1) == nil) || (alHead(pres2) == nil)) {
		return xarStReport("cpp-renderer", nil, "failed to parse cpp self-test sources")
	} else {
		cppSyn := xarStMR(alTail(pres1), "cpp", true)
		return xarStMRenderSrc(
			richSrc,
			alTail(pres2),
			cppRich("cpp")(cppRichAnn("cpp", true)),
			func() any {
				ok1, err1 := xarStCppCheckOne(td, "cpp_syn", cppSyn)
				ok2, err2 := xarStCppCheckOne(td, "cpp_rich", cppRich)
				ok3, err3 := xarStCppCheckOne(td, "cpp_rich_ann", cppRichAnn)
				synChk := xarHasAll(
					cppSyn,
					"// [Alien pure view (cpp)",
					"#include <cstdint>",
					"#include <variant>",
					"#include <optional>",
					"// Alien: ",
					"struct Pt {",
					"make_pt(",
					"switch (al_int(",
					"al_sym(",
				)
				richChk := xarStMChk(
					cppRich,
					_has(
						"namespace adt::core {",
						"}  // namespace adt::core",
						"template <typename A = AlVal>\nstruct None {};",
						"template <typename A = AlVal>\nstruct Some {",
						"using Option = std::variant<None<A>, Some<A>>;",
						"using IntList = std::variant<Nil, Cons>;",
						"AlBox<IntList> tail;",
						"using Shape = std::variant<Circle, Rect>;",
						"AlBox<Node> next;",
						"std::optional<int64_t> safe_div(",
						"return std::nullopt;",
						"std::vector<int64_t> launch_grid(",
						"std::get_if<None<int64_t>>(&",
						"std::get_if<Some<int64_t>>(&",
						"// effects: !io",
						"[[nodiscard]] bool is_odd(int64_t n);",
						"class_",
						"template_",
						"operator_",
						"and_",
						"foo_bar(",
						"foo_bar_2(",
						"sexp(",
						"al_sym(\"def-kernel\")",
						"[=](auto x)",
						"int64_t main_()",
						"\\377\\200",
						"const auto ",
						"const int64_t ",
					),
					_no("/// Section 1:", "/// Detached comment"),
				)
				docChk := xarHasAll(
					cppRich,
					"/// Core GPU and ADT module.\nnamespace adt::core {",
					"/// Generic option sum type.\ntemplate <typename A = AlVal>\nstruct None",
					"/// Boxed value struct.\ntemplate <typename A = AlVal>\nstruct Box",
					"/// Unwraps positive option values.\n/// Falls back when None or non-positive.\n[[nodiscard]] int64_t unwrap_pos(",
				)
				annChk := xarStrContainsP(cppRichAnn, "// Alien: ")
				allOk := alAnd(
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
												return alAnd(
													synChk,
													func() any {
														return alAnd(richChk, func() any { return alAnd(docChk, func() any { return annChk }) })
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
					"cpp-renderer",
					allOk,
					func() any {
						if alTruthy(allOk) {
							return alCat("g++ -std=c++20=", xarStMTf(ok1), "/", xarStMTf(ok2), "/", xarStMTf(ok3), ", cpp/c++/cxx norm, namespace/variant/optional/get_if/sexp/docblocks ok")
						} else {
							return alCat("norm=", xarStMTf(normOk), xarStMFlags(
								"ok1"(ok1),
								"ok2"(ok2),
								"ok3"(ok3),
								"syn"(synChk),
								"rich"(richChk),
								"doc"(docChk),
								"ann"(annChk),
							), " e1=", err1, " e2=", err2, " e3=", err3)
						}
					}(),
				)
			}(),
		)
	}
}

// Alien source pinning the Wave-T9A renderer fixes: a type alias on a `&rest` binder (H14), narrowed
// closed-union and nullable returns (H15), `&rest` lambdas packed at their call sites (H16), and
// `(or T nil)` / `(or nil T)` canonicalized to the nullable wrapper (H17).
func xarStT9aFixSrc() any {
	return alCat("(type T9afIds (list i64))\n", "(type T9afNullI (or i64 nil))\n", "(type T9afScalar (or i64 str))\n", "(def t9af-head-alias ((a i64) &rest (xs T9afIds)) -> i64 (fx+ a (len xs)))\n", "(def t9af-or-nil ((x (or i64 nil))) -> i64 (if (null x) 0 x))\n", "(def t9af-nil-or ((x (or nil str))) -> i64 (if (null x) 0 (string-length x)))\n", "(def t9af-alias-nil ((x T9afNullI)) -> i64 (if (null x) 7 x))\n", "(def t9af-narrow ((x (or i64 str))) -> i64 (if (stringp x) (string-length x) x))\n", "(def t9af-alias-narrow ((x T9afScalar)) -> i64 (if (numberp x) x 0))\n", "(def t9af-opt-union ((x (? (or i64 str)))) -> i64\n", "  (cond ((null x) -1) ((stringp x) (string-length x)) (t x)))\n", "(def t9af-lam ((n i64)) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n", "    (fx+ (funcall f n 1 2 3)\n", "         (funcall (lambda ((a i64) &rest (ws (list i64))) -> i64 (fx+ a (len ws))) n 4 5))))\n", "(def t9af-demo () -> i64\n", "  (let* ((v1 (t9af-head-alias 1 2 3))\n", "         (v2 (t9af-or-nil 4))\n", "         (v3 (t9af-nil-or \"ab\"))\n", "         (v4 (t9af-alias-nil 7))\n", "         (v5 (t9af-narrow 9))\n", "         (v6 (t9af-alias-narrow 5))\n", "         (v7 (t9af-opt-union 8))\n", "         (v8 (t9af-opt-union nil))\n", "         (v9 (t9af-lam 1)))\n", "    (fx+ v1 (fx+ v2 (fx+ v3 (fx+ v4 (fx+ v5 (fx+ v6 (fx+ v7 (fx+ v8 v9))))))))))\n")
}

// Self-contained Wave-T9A fix source whose Rust view type-checks under `rustc` on its own: aliased
// and plain `&rest` tails, nullable unions in both member orders, and packed `&rest` lambda calls.
func xarStT9aFixRsSrc() any {
	return alCat("(type T9afRsIds (list i64))\n", "(def t9af-rs-rest ((a i64) &rest (xs T9afRsIds)) -> i64 a)\n", "(def t9af-rs-null ((x (or i64 nil))) -> (or nil i64) x)\n", "(def t9af-rs-lam ((n i64)) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 a)))\n", "    (fx+ (funcall f n 1 2 3) (t9af-rs-rest n 4 5))))\n")
}

// Wave-T9A closed-union regression source (`tests/regress/t9a_or_basic_ok.aln`) whose C++20 view must
// pass `g++ -std=c++20 -fsyntax-only` with zero errors now that narrowed union returns convert.
func xarStT9aFixOrSrc() any {
	return alCat("(type Scalar (or i64 str))\n", "(def wrap-i ((n i64)) -> (or i64 str) n)\n", "(def wrap-s ((s str)) -> (or i64 str) s)\n", "(def size ((x (or i64 str))) -> i64\n", "  (if (stringp x) (string-length x) x))\n", "(def nested ((x (or i64 (or str (or i64 sym))))) -> i64\n", "  (cond ((stringp x) 1) ((symbolp x) 2) (t x)))\n", "(def nullable ((x (? (or i64 str)))) -> i64\n", "  (cond ((null x) -1) ((stringp x) (string-length x)) (t x)))\n", "(def via-alias ((x Scalar)) -> i64\n", "  (if (numberp x) x 0))\n", "(def pick ((n i64)) -> (or i64 str)\n", "  (cond ((> n 0) n) ((equal n 0) \"zero\") (t -1)))\n")
}

// Python tail defining the narrowing predicates the fix fixture uses before printing the demo total.
func xarStT9aFixPyTail() any {
	return alCat("def stringp(x): return isinstance(x, str)\n", "def numberp(x): return isinstance(x, int) and not isinstance(x, bool)\n", "print(t9af_demo())\n")
}

// Node tail defining the same predicates over the BigInt integer model before printing the total.
func xarStT9aFixJsTail() any {
	return alCat("const stringp = (x) => typeof x === \"string\";\n", "const numberp = (x) => typeof x === \"bigint\";\n", "console.log(String(t9afDemo()));\n")
}

// Assert the Python view unwraps an aliased `&rest` element type and spells both nil-union orders
// with `| None` instead of the dynamic `Any` fallback.
func xarStT9aFixPyOk(py any) any {
	return xarStMChk(
		py,
		_has(
			"type T9afIds = list[int]",
			"type T9afNullI = int | None",
			"def t9af_head_alias(a: int, *xs: int) -> int:",
			"def t9af_or_nil(x: int | None) -> int:",
			"def t9af_nil_or(x: str | None) -> int:",
			"def t9af_opt_union(x: int | str | None) -> int:",
		),
		_no("T9afIds]", "*xs: T9afIds", "| Any"),
	)
}

// Assert the JSDoc view documents the aliased variadic per element and both nil-union orders as
// `| null`, never the dynamic `*` / `unknown` fallback.
func xarStT9aFixJsOk(js any) any {
	return xarStMChk(
		js,
		_has(
			"@typedef {(bigint | null)} T9afNullI",
			"@param {bigint} a @param {...bigint} xs",
			"@param {(bigint | null)} x",
			"@param {(string | null)} x",
			"@param {((bigint | string) | null)} x",
		),
		_no("...T9afIds"),
	)
}

// Assert the TypeScript view spells the aliased variadic as `...xs: readonly bigint[]` and the
// nil unions as `T | null`.
func xarStT9aFixTsOk(ts any) any {
	return xarStMChk(
		ts,
		_has(
			"export type T9afNullI = bigint | null;",
			"export function t9afHeadAlias(a: bigint, ...xs: readonly bigint[]): bigint {",
			"export function t9afOrNil(x: bigint | null): bigint {",
			"export function t9afNilOr(x: string | null): bigint {",
		),
		_no("readonly T9afIds[]"),
	)
}

// Assert the Rust view owns the aliased `&rest` tail as `Vec<i64>`, renders both nil-union orders as
// `Option<T>`, and packs every variadic call (top level, let-bound lambda, inline lambda).
func xarStT9aFixRsOk(rs any, rsLive any) any {
	return alAnd(
		xarStMChk(
			rs,
			_has(
				"pub type T9afIds = Vec<i64>;",
				"pub type T9afNullI = Option<i64>;",
				"pub fn t9af_head_alias(a: i64, xs: Vec<i64>) -> i64 {",
				"pub fn t9af_or_nil(x: Option<i64>) -> i64 {",
				"pub fn t9af_nil_or(x: Option<String>) -> i64 {",
				"f(n, vec![1, 2, 3])",
				"})(n, vec![4, 5])",
			),
			_no("Vec<T9afIds>"),
		),
		func() any {
			return xarHasAll(
				rsLive,
				"pub fn t9af_rs_rest(a: i64, xs: Vec<i64>) -> i64 {",
				"pub fn t9af_rs_null(x: Option<i64>) -> Option<i64> {",
				"t9af_rs_rest(n, vec![4, 5])",
			)
		},
	)
}

// Assert the Go view keeps the aliased `&rest` tail as a native `...int64` variadic and renders both
// nil-union orders as pointer nullables.
func xarStT9aFixGoOk(goOut any) any {
	return xarStMChk(
		goOut,
		_has(
			"type T9afIds = []int64",
			"type T9afNullI = *int64",
			"func t9afHeadAlias(a int64, xs ...int64) int64 {",
			"func t9afOrNil(x *int64) int64 {",
			"func t9afNilOr(x *string) int64 {",
		),
		_no("...T9afIds"),
	)
}

// Assert the Erlang view declares the nil unions through its `nil` alternative and packs every
// `&rest` lambda call into the single list argument the rendered `fun` takes.
func xarStT9aFixErlOk(erlOut any) any {
	return xarHasAll(
		erlOut,
		"-type t9afnulli() :: integer() | nil.",
		"t9af_head_alias(1, [2, 3])",
		"F(N, [1, 2, 3])",
		"end)(N, [4, 5])",
	)
}

// Assert the C++20 view unwraps the aliased `&rest` element type, spells both nil-union orders as
// `std::optional<T>`, narrows every dynamic return through `al_narrow`, and packs `&rest` lambdas.
func xarStT9aFixCppOk(cppOut any) any {
	return xarStMChk(
		cppOut,
		_has(
			"using T9afIds = std::vector<int64_t>;",
			"using T9afNullI = std::optional<int64_t>;",
			"template <typename R, typename T> inline R al_narrow(T&& x) {",
			"[[nodiscard]] int64_t t9af_head_alias(int64_t a, const std::vector<int64_t>& xs) {",
			"[[nodiscard]] int64_t t9af_or_nil(std::optional<int64_t> x) {",
			"[[nodiscard]] int64_t t9af_nil_or(std::optional<std::string> x) {",
			"return al_narrow<int64_t>(x);",
			"f(n, {int64_t{1}, int64_t{2}, int64_t{3}})",
			"})(n, {int64_t{4}, int64_t{5}})",
		),
		_no("std::vector<T9afIds>"),
	)
}

// Check the Wave-T9A rest-argument, union and nullable fixes across all eight targets.
// Validate with host tools, covering aliases, narrowed C++20 returns and packed variadic lambdas.
// !caps: (!io !fs !exec)
func xarStT9aFixes(td any) any {
	src := xarStT9aFixSrc()
	rsSrc := xarStT9aFixRsSrc()
	orSrc := xarStT9aFixOrSrc()
	pres := xarParseLisp(src)
	rsPres := xarParseLisp(rsSrc)
	orPres := xarParseLisp(orSrc)
	if ((alHead(pres) == nil) || (alHead(rsPres) == nil) || (alHead(orPres) == nil)) {
		return xarStReport("t9a-fixes", nil, "parse error in t9a-fixes fixtures")
	} else {
		forms := alTail(pres)
		rsForms := alTail(rsPres)
		orForms := alTail(orPres)
		return xarStMRenderSrc(
			src,
			forms,
			py("py")(js("js"), ts("ts"), rs("rust"), goOut(_go), erlOut("erl"), cppOut("cpp")),
			func() any {
				rsLive := xarStMRs(rsSrc, rsForms, "rust", nil)
				orCpp := xarStMRs(orSrc, orForms, "cpp", nil)
				cmpSrc := xarStMRcmpSrc(src, forms, map[any]any{})
				return xarWithPyJsCheck(
					td,
					"t9afix",
					py,
					js,
					pySynOk,
					pySynErr,
					jsSynOk,
					jsSynErr,
					xarStMWithVal(
						td,
						(tsOk(tsErr, "t9a_fix.ts", ts, "ts"))(
							goOk(goErr, "t9a_fix.go", goOut, "go"),
							rsOk(rsErr, "t9a_fix.rs", rsLive, "rust"),
							erlOk(erlErr, "alien_mod.erl", erlOut, "erl"),
							cppOk(cppErr, "t9a_fix_cpp.cpp", cppOut, "cpp"),
							orcOk(orcErr, "t9a_fix_or.cpp", orCpp, "cpp"),
						),
						func() any {
							nodeb := xarWhichCached("node", td)
							jsRun, jsDet := xarExecExpect(
							"node",
							nodeb,
							[]any{nodeb, "-"},
							alCat(js, "\n", xarStT9aFixJsTail()),
							"44",
							"t9a-fixes node",
							alCat(td, "/x"),
						)
							pyRun := xarStRunPy(td, "t9a-fixes python", py, xarStT9aFixPyTail(), "44")
							pyChk := xarStT9aFixPyOk(py)
							jsChk := xarStT9aFixJsOk(js)
							tsChk := xarStT9aFixTsOk(ts)
							rsChk := xarStT9aFixRsOk(rs, rsLive)
							goChk := xarStT9aFixGoOk(goOut)
							erlChk := xarStT9aFixErlOk(erlOut)
							cppChk := xarStT9aFixCppOk(cppOut)
							cmpChk := xarHasAll(cmpSrc, "(type T9afNullI (or i64 nil))", "((a i64) &rest (xs T9afIds))")
							ok := alAnd(
								pySynOk,
								func() any {
									return alAnd(
										jsSynOk,
										func() any {
											return alAnd(
												tsOk,
												func() any {
													return alAnd(
														goOk,
														func() any {
															return alAnd(
																rsOk,
																func() any {
																	return alAnd(
																		erlOk,
																		func() any {
																			return alAnd(
																				cppOk,
																				func() any {
																					return alAnd(
																						orcOk,
																						func() any {
																							return alAnd(
																								pyRun,
																								func() any {
																									return alAnd(
																										jsRun,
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
																																	return alAnd(
																																		rsChk,
																																		func() any {
																																			return alAnd(
																																				goChk,
																																				func() any {
																																					return alAnd(erlChk, func() any { return alAnd(cppChk, func() any { return cmpChk }) })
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
								"t9a-fixes",
								ok,
								func() any {
									if alTruthy(ok) {
										return alCat("H14 aliased &rest elements, H15 narrowed union/nullable returns, H16 packed &rest lambdas, H17 (or T nil) nullables across all 8 targets + py/js run=44 + TS/gofmt/rustc/erlc/g++ -std=c++20 (t9a_or_basic_ok too)", xarLiveSkipNote(jsDet, ""))
									} else {
										return alCat(xarStMOkstrs(
											"py-syn"(pySynOk, pySynErr),
											"js-syn"(jsSynOk, jsSynErr),
											"ts"(tsOk, tsErr),
											"go"(goOk, goErr),
											"rs"(rsOk, rsErr),
											"erl"(erlOk, erlErr),
											"cpp"(cppOk, cppErr),
											"or-cpp"(orcOk, orcErr),
										), " py-run=", xarStMTf(pyRun), " js-run=", func() any { if alTruthy(jsRun) { return "t" }; return alCat("nil(", jsDet, ")") }(), xarStMFlags(
											"py"(pyChk),
											"js"(jsChk),
											"ts-c"(tsChk),
											"rs-c"(rsChk),
											"go-c"(goChk),
											"erl-c"(erlChk),
											"cpp-c"(cppChk),
											"cmp"(cmpChk),
										))
									}
								}(),
							)
						}(),
					),
				)
			}(),
		)
	}
}

// Build a `depth`-deep nested `(pt-x (pt-x ... p))` Alien expression to verify O(N) rendering (C-C7 regression guard).
func xarStCppNestAcc(depth any, inner any) any {
	if (depth <= 0) {
		return inner
	} else {
		return xarStCppNestAcc(alWrap((depth - 1)), alCat("(pt-x ", inner, ")"))
	}
}

// Build the fixture for forward declarations, generic matches and closure captures.
// local
func xarStCppRegressScope() string {
	return alCat(";; Trailing backslash comment should not splice the next line \\\n", ";; Trailing backslash with spaces \\   \n", "(def after-bs-doc ((x i64)) -> i64 (+ x 1))\n\n", ";; C-C6: Forward references to def, defmacro, struct, data, type, and inferred multi-return.\n", "(def call-fwd ((p LatePair)) -> i64\n", "  (bind (a b) (late-mv (latepair-x p))\n", "    (+ a b (late-mac 3))))\n", "(type LateInt i64)\n", "(struct LatePair (x LateInt) (y LateInt))\n", "(def late-mv (n) (if (> n 0) (values n (+ n 1)) (values 0 0)))\n", "(defmacro late-mac (v) (+ v 10))\n\n", ";; C-C3 & C-H6: Generic ADT whose type params match variant names + nested generic ADT match.\n", "(data (Result ok err) (Ok (val ok)) (Err (err err)))\n", "(data (Option a) (None) (Some (val a)))\n", "(def (result-unwrap-or ok err) ((r (Result ok err)) (d ok)) -> ok\n", "  (match r ((Ok v) v) ((Err _) d)))\n", "(def nested-gen-match ((o (Option (Result i64 str)))) -> i64\n", "  (match o (None -1) ((Some r) (match r ((Ok n) n) ((Err _) -2)))))\n\n", ";; C-C1: Guarded or-pattern with 4 bindings (>120 bytes, must not truncate with ...).\n", "(struct Quad (alpha-field i64) (beta-field i64) (gamma-field i64) (delta-field i64))\n", "(def guarded-or-long ((q Quad)) -> i64\n", "  (match q\n", "    ((or (Quad alpha-field beta-field gamma-field delta-field)\n", "         (Quad delta-field gamma-field beta-field alpha-field))\n", "     :when (> (+ alpha-field beta-field gamma-field delta-field) 10)\n", "     (+ alpha-field beta-field gamma-field delta-field))\n", "    (_ 0)))\n\n", ";; C-C4 & C-C5: Top-level init lambda uses [] and escaping closure captures by value [=].\n", "(defvar top-val (let ((a 20)) (+ a 22)))\n", "(def make-adder ((k i64)) -> (fn (i64) i64)\n", "  (lambda ((x i64)) -> i64 (+ x k)))\n", "(def use-future ((k i64)) (force (future (+ k 5))))\n", "(+ 1 2)\n\n")
}

// Build arithmetic, recursive-type and escaping regressions for the C++20 fixture.
// local
func xarStCppRegressValues(nulStr string, bidiRlo string) string {
	return alCat(";; C-H1 & C-H2 + MEDIUM-3: 64-bit literals, floored div/mod, 61-bit fixnum wrap, masked shifts.\n", "(def arith-check () -> i64\n", "  (let* ((big (+ 2000000000 2000000000))\n", "         (sh (fxshl 1 40))\n", "         (d1 (/ -7 2))\n", "         (m1 (mod -7 2))\n", "         (d2 (/ 7 -2))\n", "         (m2 (mod 7 -2))\n", "         (ms1 (fxshl 1 65))\n", "         (ms2 (fxshr -16 66))\n", "         (ms3 (fxshl 1 62))\n", "         (ms4 (fxshl 1 -1))\n", "         (ms5 (fxshl 1 60))\n", "         (ms6 (fxshr -16 -62))\n", "         (wrap-add (fx+ 1152921504606846975 1))\n", "         (wrap-neg (fx- -1152921504606846976))\n", "         (wrap-div (fx/ -1152921504606846976 -1))\n", "         (plain-neg (- -1152921504606846976)))\n", "    (if (and (= big 4000000000) (= sh 1099511627776)\n", "             (= d1 -4) (= m1 1) (= d2 -4) (= m2 -1)\n", "             (= ms1 2) (= ms2 -4) (= ms3 0) (= ms4 0)\n", "             (= ms5 -1152921504606846976) (= ms6 -4)\n", "             (= wrap-add -1152921504606846976)\n", "             (= wrap-neg -1152921504606846976)\n", "             (= wrap-div -1152921504606846976)\n", "             (= plain-neg 1152921504606846976))\n", "      1 0)))\n\n", ";; C-H3: Integer switch on static i64 and dynamic AlVal (non-int must NOT hit case 0).\n", "(def case-i64 ((k i64)) -> i64\n", "  (case k (0 100) (2 200) (else 300)))\n", "(def case-dyn (k) -> i64\n", "  (case k (0 100) (2 200) (else 300)))\n\n", ";; C-H4: Empty string and empty map are truthy; only nil/false are falsy.\n", "(def truthy-check () -> i64\n", "  (if (and (not (null \"\")) (not (null (map))) (not (null 0))\n", "           (null nil) (= (if \"\" 1 0) 1) (= (if (map) 1 0) 1))\n", "    1 0))\n\n", ";; C-H5: Recursive struct (AlBox + ->), recursive ADT, and forward sibling struct.\n", "(struct Chain (id i64) (next Chain))\n", "(data IList (INil) (ICons (hd i64) (tl IList)))\n", "(struct Outer (in Inner))\n", "(struct Inner (v i64))\n", "(def sum-ilist ((xs IList)) -> i64\n", "  (match xs (INil 0) ((ICons h tl) (+ h (sum-ilist tl)))))\n", "(def chain-second ((c Chain)) -> i64 (chain-id (chain-next c)))\n", "(def outer-val ((o Outer)) -> i64 (inner-v (outer-in o)))\n\n", ";; C-H7: Keyword symbols in expressions and match arms.\n", "(def kw-check ((k sym)) -> i64\n", "  (match k (:code 10) (:ok 20) (_ 0)))\n", "(def kw-val () -> sym :code)\n\n", ";; C-H8: Slash defs, C macros, qualified preds, shadowed top-level dedup.\n", "(module submod\n", "  (data Leaf (MkLeaf (x i64)))\n", "  (def val () -> i64 5))\n", "(def |submod/extra| () -> i64 9)\n", "(def macro-names ((errno i64) (NULL i64) (EOF i64) (stdin i64) (SIZE_MAX i64)) -> i64\n", "  (+ errno NULL EOF stdin SIZE_MAX))\n", "(def check-sub-pred (x) -> bool (submod/mkleaf-p x))\n", "(def dup-fn () -> i64 1)\n", "(def dup-fn () -> i64 2)\n\n", ";; C-H9 & C-M1..C-M4: Empty data, 1-var bind, mutable nil/bind/match, (or) bool, al_eq match, NUL/??/bidi, single-eval cmp.\n", "(data Empty)\n", "(def nil-ens () -> (? i64) (ensures (null result)) nil)\n", "(def noreturn-check ((b bool)) -> i64 !io\n", "  (if b (return-val 1) (if nil (error \"boom\") 42)))\n", "(def mut-checks () -> i64\n", "  (let ((x nil) (calls 0))\n", "    (setq x 7)\n", "    (bind (b1) 35\n", "      (setq b1 (+ b1 1))\n", "      (let* ((mres (let ((orig 10))\n", "                     (match orig (v (setq orig 99) (setq v (+ v 1)) v))))\n", "             (or-res (if (or) 1 2))\n", "             (eq-res (match \"hi\" (0 1) (\"hi\" 2) (_ 3)))\n", "             (cmp-ok (< 0 (progn (setq calls (+ calls 1)) 5) 10))\n", "             (nul-s \"", nulStr, "\")\n", "             (tri-s \"??=??/\")\n", "             (bidi-s \"x", bidiRlo, "y\"))\n", "        (if (and (= x 7) (= b1 36) (= mres 11) (= or-res 2) (= eq-res 2)\n", "                 cmp-ok (= calls 1) (= (len nul-s) 3) (= (byte nul-s 2) 98)\n", "                 (= (len tri-s) 6) (> (len bidi-s) 2))\n", "          1 0)))))\n\n")
}

// Build the remaining C++20 fixture for conversions, recursive variants and mixed returns.
// local
func xarStCppRegressInterop() string {
	return alCat(";; Opus audit HIGH-1..2 & MEDIUM-1..4 regressions.\n", ";; HIGH-1: equal/eq with nil and strings must not trigger -Wnonnull or SEGV in string_view(nullptr).\n", "(def nil-eq-check ((s str)) -> i64\n", "  (if (and (equal nil nil) (not (equal s nil)) (not (equal nil s))\n", "           (eq nil nil) (not (eq s nil)) (not (eq nil s)))\n", "    1 0))\n", ";; HIGH-2: ternary with dynamic AlVal vs int64_t must not be ambiguous.\n", "(def dyn-id (x) x)\n", "(def tern-alval ((n i64)) -> i64\n", "  (let* ((y (dyn-id n))\n", "         (z (if (= y 0) 7 y)))\n", "    z))\n", ";; MEDIUM-1: module calling later top-level helper + top-level struct referencing later module type.\n", "(module mod-top-fwd\n", "  (def call-late ((x i64)) -> i64 (late-top-helper x)))\n", "(def pre-mod-fn ((x i64)) -> i64 (+ x 1))\n", "(module mod-mid-ty\n", "  (struct MidInner (v i64))\n", "  (def mk-mid ((x i64)) -> MidInner (make-midinner x)))\n", "(struct UsesMid (in mod-mid-ty/MidInner))\n", "(def late-top-helper ((x i64)) -> i64 (+ x 100))\n", "(def read-uses-mid ((u UsesMid)) -> i64 (mod-mid-ty/midinner-v (usesmid-in u)))\n", ";; MEDIUM-2: 1-var bind from tuple/multi-value extracts std::get<0>.\n", "(def two-vals () (values 1 2))\n", "(def bind-one-mv () -> i64\n", "  (bind (a) (two-vals)\n", "    (bind (b) (values 10 20)\n", "      (+ a b))))\n", ";; MEDIUM-4: concrete & generic recursive binary trees with recursive first field + 1-field nested variant.\n", "(data T2 (L2) (N2 (l T2) (v i64) (r T2)))\n", "(def build2 ((n i64)) -> T2\n", "  (if (<= n 0) (L2) (N2 (build2 (- n 1)) n (L2))))\n", "(def sum2 ((t T2)) -> i64\n", "  (match t ((L2) 0) ((N2 l v r) (+ (sum2 l) v (sum2 r)))))\n", "(data (Tree a) (TLeaf) (TBranch (l (Tree a)) (v a) (r (Tree a))))\n", "(def build-tree ((n i64)) -> (Tree i64)\n", "  (if (<= n 0) (TLeaf) (TBranch (build-tree (- n 1)) n (TLeaf))))\n", "(def (sum-tree a) ((t (Tree a))) -> i64\n", "  (match t ((TLeaf) 0) ((TBranch l v r) (+ (sum-tree l) (int v) (sum-tree r)))))\n", "(data Expr (Lit (n i64)) (Neg (inner Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (match e ((Lit n) n) ((Neg inner) (- (eval-expr inner)))))\n", "(def double-neg () -> i64 (eval-expr (Neg (Neg (Lit 42)))))\n", ";; R12 AlVal multi-value mixed if + len on AlVal holding std::string.\n", "(def mv-mixed-if ((c bool)) -> i64\n", "  (bind (a) (if c (values 10 20) 30) a))\n", "(def mv-mixed-if-str ((c bool)) -> i64\n", "  (bind (a) (if c (values \"hello\" 20) \"yo\") (len a)))\n", "(def mv-mixed-if-het ((c bool)) -> i64\n", "  (bind (a) (if c (values (dyn-id \"hello\") 20) \"yo\") (len a)))\n", "(def len-alval-str ((s str)) -> i64\n", "  (let ((z (dyn-id s))) (len z)))\n", "(def len-alval-vec () -> i64\n", "  (let ((z (dyn-id (vec 1 2 3)))) (len z)))\n", "(def len-alval-map () -> i64\n", "  (let ((z (dyn-id (map \"a\" 1 \"b\" 2)))) (len z)))\n", "(def equal-nan-f () -> bool\n", "  (let ((n (f64/ 0.0 0.0))) (equal n n)))\n", "(def ret-mv-single () -> i64 (values 77 88))\n", "(def packed-tup () -> (tuple i64 i64) (vec 7 8))\n", "(def hide-val (x) x)\n", "(def check-tup-not-int () -> bool (eq (hide-val (packed-tup)) 7))\n")
}

// Build the C++20 driver that executes the fixture and checks each expected result.
// local
func xarStCppRegressDriver() string {
	return alCat("\n#include <cstdio>\n", "int main() {\n", "  int ok = 1;\n", "  ok &= (after_bs_doc(41) == 42);\n", "  ok &= (call_fwd(make_latepair(5, 0)) == 24);\n", "  ok &= (result_unwrap_or(Result<int64_t, std::string>(Ok<int64_t, std::string>{42}), int64_t{0}) == 42);\n", "  ok &= (nested_gen_match(Option<Result<int64_t, std::string>>(Some<Result<int64_t, std::string>>{Ok<int64_t, std::string>{77}})) == 77);\n", "  ok &= (guarded_or_long(make_quad(1, 2, 3, 5)) == 11);\n", "  ok &= (guarded_or_long(make_quad(1, 1, 1, 1)) == 0);\n", "  ok &= (al_int(top_val) == 42);\n", "  auto add30 = make_adder(30);\n", "  ok &= (add30(12) == 42);\n", "  ok &= (al_int(use_future(37)) == 42);\n", "  ok &= (arith_check() == 1);\n", "  ok &= (case_i64(0) == 100 && case_i64(2) == 200 && case_i64(9) == 300);\n", "  ok &= (case_dyn(int64_t{2}) == 200 && case_dyn(AlVal(int64_t{2})) == 200 && case_dyn(AlVal(\"hi\")) == 300 && case_dyn(AlVal(nullptr)) == 300);\n", "  ok &= (truthy_check() == 1);\n", "  ok &= (chain_second(make_chain(10, make_chain(20, nullptr))) == 20);\n", "  ok &= (sum_ilist(ICons{10, ICons{32, INil{}}}) == 42);\n", "  ok &= (outer_val(make_outer(make_inner(88))) == 88);\n", "  ok &= (kw_check(kw_val()) == 10 && kw_check(al_sym(\":ok\")) == 20);\n", "  ok &= (submod_div_extra() == 9 && submod::val() == 5);\n", "  ok &= (macro_names(1, 2, 3, 4, 5) == 15);\n", "  ok &= (check_sub_pred(submod::MkLeaf{3}) && !check_sub_pred(int64_t{3}));\n", "  ok &= (dup_fn() == 2);\n", "  Empty e_val{}; (void)e_val;\n", "  ok &= (!nil_ens().has_value());\n", "  ok &= (mut_checks() == 1);\n", "  ok &= (nil_eq_check(\"hi\") == 1);\n", "  ok &= (tern_alval(0) == 7 && tern_alval(5) == 5);\n", "  ok &= (mod_top_fwd::call_late(5) == 105 && pre_mod_fn(41) == 42 && read_uses_mid(make_usesmid(mod_mid_ty::mk_mid(33))) == 33);\n", "  ok &= (bind_one_mv() == 11);\n", "  ok &= (sum2(build2(4)) == 10 && sum_tree(build_tree(4)) == 10 && double_neg() == 42);\n", "  ok &= (mv_mixed_if(true) == 10 && mv_mixed_if(false) == 30);\n", "  ok &= (mv_mixed_if_str(true) == 5 && mv_mixed_if_str(false) == 2);\n", "  ok &= (mv_mixed_if_het(true) == 5 && mv_mixed_if_het(false) == 2);\n", "  ok &= (len_alval_str(\"hello!\") == 6 && len_alval_str(std::string(\"a\\0b\", 3)) == 3 && len_alval_str(\"\") == 0);\n", "  ok &= (len_alval_vec() == 3 && len_alval_map() == 2 && !equal_nan_f());\n", "  ok &= (ret_mv_single() == 77);\n", "  ok &= (!check_tup_not_int());\n", "  std::printf(ok ? \"CPP20_REGRESS_OK\\n\" : \"CPP20_REGRESS_FAIL\\n\");\n", "  return ok ? 0 : 1;\n", "}\n")
}

// Check C++20 regression text, execution under both host compilers, and deep-render time.
// !caps: (!io !fs !exec)
func xarStCppRegress(td any) any {
	bidiRlo := alCat(bytesByte(226), bytesByte(128), bytesByte(174))
	nulStr := alCat("a", bytesByte(0), "b")
	regSrc := alCat(xarStCppRegressScope(), xarStCppRegressValues(nulStr, bidiRlo), xarStCppRegressInterop())
	driverCpp := xarStCppRegressDriver()
	dosSrc := alCat("(struct Pt (x Pt))\n(def deep ((p Pt)) ", xarStCppNestAcc(24, "p"), ")\n")
	presReg := xarParseLisp(regSrc)
	presDos := xarParseLisp(dosSrc)
	if ((alHead(presReg) == nil) || (alHead(presDos) == nil)) {
		return xarStReport("cpp-regress", nil, "failed to parse cpp-regress sources")
	} else {
		t0 := sysTimeNs()
		dosOk := func() any {
			dosCpp := xarStMR(alTail(presDos), "cpp", nil)
			ms := xarMsSince(t0)
			return alAnd((ms < 250), func() any { return xarStrContainsP(dosCpp, "p.x->x->x") })
		}()
		regRes := func() any {
			cppCode := xarStMRs(regSrc, alTail(presReg), "cpp", true)
			return cppCode
		}()
		dunderKw := xarCppKwMap()
		dunderOk := (alEqual(xarCppSanitizeIdent("a__b", dunderKw), "a_x_b") &&
			alEqual(xarCppSanitizeIdent("a___b", dunderKw), "a_x_x_b") &&
			alEqual(xarCppSanitizeIdent("a____b", dunderKw), "a_x_x_x_b") &&
			(stringFind(xarCppSanitizeIdent("a_____b", dunderKw), "__", 0) < 0))
		txtOk := alAnd(
			dunderOk,
			func() any {
				return xarStMChk(
					regRes,
					_has(
						"OkT",
						"ErrT",
						"AlBox<Chain>",
						"AlBox<IList>",
						"std::monostate",
						"[[noreturn]]",
						"std::string(\"a\\000b\", 3)",
						"?\\?=",
						"\\342\\200\\256",
						"xar_init_",
						"[]() -> int",
						"// effects: !io",
					),
					_no("... return", "__xar_", "__v"),
				)
			},
		)
		cp := xarPathJoin(td, "cpp_regress.cpp")
		writeFile(cp, alCat(regRes, driverCpp))
		gOk, gErr := xarCompileRunCpp("g++", cp, td, "CPP20_REGRESS_OK\n")
		cOk, cErr := xarCompileRunCpp("clang++", cp, td, "CPP20_REGRESS_OK\n")
		xarSafeUnlink(cp)
		allOk := alAnd(
			dosOk,
			func() any {
				return alAnd(txtOk, func() any { return alAnd(gOk, func() any { return cOk }) })
			},
		)
		return xarStReport(
			"cpp-regress",
			allOk,
			func() any { if alTruthy(allOk) { return alCat("g++(-Werror)=", xarOkstr(gOk, gErr), " clang++(-Werror)=", xarOkstr(cOk, cErr), ", C-C1..C-C7/C-H1..C-H9/C-M1..C-M4 exec & depth-24 O(N) ok") }; return alCat("dos=", xarStMTf(dosOk), " txt=", xarStMTf(txtOk), " g++=", xarOkstr(gOk, gErr), " clang++=", xarOkstr(cOk, cErr), " ge=", gErr, " ce=", cErr) }(),
		)
	}
}

// Verify live py/js/go parity for nil-length, IEEE NaN self-equality in scalars and shared containers,
// and Go AlPair length and structural equality over slice-bearing pairs.
// !caps: (!io !fs !exec !try)
func xarStAuditLenNan(td any) any {
	src := alCat("(def sem-len-nan ()\n", "  (let* ((n (f64/ 0.0 0.0))\n", "         (xs (list n)))\n", "    (list (len nil) (len (list 1 2)) (equal n n) (equal xs xs))))\n")
	goSrc := alCat("(def go-pair-chk () -> i64\n", "  (let ((p (cons 1 (cons 2 nil)))\n", "        (q1 (cons (list 1 2) nil))\n", "        (q2 (cons (list 1 2) nil)))\n", "    (if (equal q1 q2) (+ (len p) 10) (len p))))\n")
	p1 := xarParseLisp(src)
	p2 := xarParseLisp(goSrc)
	if ((alHead(p1) == nil) || (alHead(p2) == nil)) {
		return xarStReport("audit-len-nan", nil, "parse error")
	} else {
		return xarStMRender(
			alTail(p1),
			py("py")(js("js")),
			func() any {
				goOut := xarStMRgo(goSrc, alTail(p2), nil)
				pyb := xarWhichCached("python3", td)
				nodeb := xarWhichCached("node", td)
				gob := xarWhichCached("go", td)
				pyOk, pyDet := xarExecExpect(
				"python3",
				pyb,
				[]any{pyb, "-"},
				alCat(py, "\nprint(sem_len_nan())\n"),
				"[0, 2, None, None]",
				"audit-len-nan py",
				alCat(td, "/aln_py"),
			)
				jsOk, jsDet := xarExecExpect(
				"node",
				nodeb,
				[]any{nodeb, "-"},
				alCat(js, "\nconsole.log(semLenNan().map(String).join(\",\"));\n"),
				"0,2,null,null",
				"audit-len-nan js",
				alCat(td, "/aln_js"),
			)
				goTxt := xarHasAll(goOut, "case AlPair:", "alEqual(x.Head, y.Head)")
				goOk, goDet := func() any {
				if ((gob == nil) || (alLen(gob) == 0)) {
					return alValues(true, "SKIP go")
				} else {
					gp := xarPathJoin(td, "aln_go.go")
					dp := xarPathJoin(td, "aln_go_main.go")
					pos := stringFind(goOut, "package alien\n", 0)
					view := func() any { if (pos >= 0) { return alCat(alSub(goOut, 0, pos), "package main\n", alSub(goOut, alWrap((pos + 14)), alLen(goOut))) }; return goOut }()
					writeFile(gp, view)
					writeFile(dp, "package main\nimport \"fmt\"\nfunc main() { fmt.Println(goPairChk()) }\n")
					gok, gdet := xarExecExpect(
				"go",
				gob,
				[]any{gob, "run", gp, dp},
				"",
				"12",
				"audit-len-nan go",
				alCat(td, "/aln_g"),
			)
					xarSafeUnlink(gp)
					xarSafeUnlink(dp)
					return alValues(gok, gdet)
				}
			}()
				ok := alAnd(
					pyOk,
					func() any {
						return alAnd(jsOk, func() any { return alAnd(goTxt, func() any { return goOk }) })
					},
				)
				return xarStReport(
					"audit-len-nan",
					ok,
					func() any { if alTruthy(ok) { return alCat("py/js al_len(nil) + NaN al_equal + go AlPair len/equal ok", xarLiveSkipNote(pyDet, jsDet)) }; return alCat("py=", pyDet, " js=", jsDet, " go_txt=", xarStMTf(goTxt), " go=", goDet) }(),
				)
			}(),
		)
	}
}

// Verify FFI code-injection guards (Rust export-c/extern-c), cross-language comment/JSDoc breakout
// neutralization (extern-c/export-c, T18B effects, T12/T15 JSDoc), C++20 trigraph/line-splice/bidi safety.
// !caps: (!io !fs !exec !try)
func xarStRenderEscInject(td any) any {
	rlo := alCat(bytesByte(226), bytesByte(128), bytesByte(174))
	src := alCat(";; doc ", rlo, " */\n", "(def my-fn () -> i64 42)\n", "(export-c \"foo() { evil(); } fn bar\" my-fn () -> i64)\n", "(extern-c ext-fn \"ext\\\"fn\" ((x |i64\nEVIL_PARAM|)) -> |void\nEVIL_RET\\\\|)\n", "(def bidi-fn ((x '|a*/b??=c", rlo, "d|)) -> '|ok??=1| '|ok??=1|)\n", "(trait (Store s |!*/ EVIL_EFF /*\nEVIL_EFF2|)\n", "  (def get-v ((x s) (k '|*/ EVIL_SYM /*|)) -> '|*/ EVIL_RET2 /*| |!*/ EVIL_EFF /*\nEVIL_EFF2|))\n", "(impl (Store '|*/ EVIL_IMPL /*|)\n", "  (def get-v ((x '|*/ EVIL_IMPL /*|) (k '|*/ EVIL_SYM /*|)) -> '|*/ EVIL_RET2 /*| '|*/ EVIL_RET2 /*|))\n", "(trait (Conv a b) (:type Elem) (def cvt ((x a)) -> b))\n", "(impl (Conv '|*/ EVIL_T15 /*| i64) (:type Elem '|*/ EVIL_ASSOC /*|)\n", "  (def cvt ((x '|*/ EVIL_T15 /*|)) -> i64 1))\n")
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return xarStReport("render-esc-inject", nil, alCat("parse error: ", alTail(pres)))
	} else {
		fs := alTail(pres)
		rs := xarStMRs(src, fs, "rust", nil)
		py := xarStMRs(src, fs, "py", nil)
		js := xarStMRs(src, fs, "js", nil)
		cpp := xarStMRs(src, fs, "cpp", nil)
		go_ := xarStMRgo(src, fs, nil)
		erl := xarStMRs(src, fs, "erl", nil)
		sw := xarStMRs(src, fs, "swift", nil)
		kt := xarStMRs(src, fs, "kotlin", nil)
		rsOk := xarStMChk(
			rs,
			_has("#[export_name = \"foo() { evil(); } fn bar\"]"),
			_no("fn foo() {", "\nevil_param", "\nevil_eff2", rlo),
		)
		pyOk := xarStMChk(py, _no("\nevil_param", "\nevil_ret", "\nevil_eff2", alCat("# doc ", rlo)))
		jsOk := xarStMChk(
			js,
			_no(
				"\nevil_param",
				"\nevil_eff2",
				"*/ evil_eff",
				"*/ evil_sym",
				"*/ evil_impl",
				"*/ evil_t15",
				rlo,
			),
		)
		cppOk := xarStMChk(cpp, _has("\\ //"), _no("\nevil_param", "\nevil_eff2", "??=", rlo))
		otherOk := alAnd(
			xarStMChk(go_, _no("\nevil_param", "\nevil_eff2", rlo)),
			func() any {
				return alAnd(
					xarStMChk(erl, _no("\nevil_param", "\nevil_eff2", rlo)),
					func() any {
						return alAnd(
							xarStMChk(sw, _no("\nevil_param", "\nevil_eff2", rlo)),
							func() any {
								return xarStMChk(kt, _no("\nevil_param", "\nevil_eff2", rlo))
							},
						)
					},
				)
			},
		)
		pyb := xarWhichCached("python3", td)
		nodeb := xarWhichCached("node", td)
		pyf := xarPathJoin(td, "esc_inj.py")
		jsf := xarPathJoin(td, "esc_inj.js")
		_wp := writeFile(pyf, py)
		_wj := writeFile(jsf, js)
		pySyn := func() any { if ((pyb == nil) || (alLen(pyb) == 0)) { return true }; return (alHead(sysExec([]any{pyb, "-m", "py_compile", pyf}, "")) == 0) }()
		jsSyn := func() any { if ((nodeb == nil) || (alLen(nodeb) == 0)) { return true }; return (alHead(sysExec([]any{nodeb, "--check", jsf}, "")) == 0) }()
		elA := xarPathJoin(td, "esc_eloop_a.aln")
		elB := xarPathJoin(td, "esc_eloop_b.aln")
		ff := xarPathJoin(td, "esc_fifo.aln")
		_la := sysExec([]any{"/bin/ln", "-s", elB, elA}, "")
		_lb := sysExec([]any{"/bin/ln", "-s", elA, elB}, "")
		mkf := sysExec([]any{"/usr/bin/mkfifo", ff}, "")
		fsOk := alAnd(
			xarTryRegularFileP(pyf),
			func() any {
				return ((!alTruthy(xarTryRegularFileP(elA))) &&
					(!alTruthy(xarTryRegularFileP("/dev/null"))) &&
					((!(alHead(mkf) == 0)) || (!alTruthy(xarTryRegularFileP(ff)))))
			},
		)
		ok := alAnd(
			rsOk,
			func() any {
				return alAnd(
					pyOk,
					func() any {
						return alAnd(
							jsOk,
							func() any {
								return alAnd(
									cppOk,
									func() any {
										return alAnd(
											otherOk,
											func() any {
												return alAnd(pySyn, func() any { return alAnd(jsSyn, func() any { return fsOk }) })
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
		sysExec([]any{"/bin/rm", "-f", "--", elA, elB, ff}, "")
		xarSafeUnlink(pyf)
		xarSafeUnlink(jsf)
		return xarStReport(
			"render-esc-inject",
			ok,
			func() any { if alTruthy(ok) { return "FFI/JSDoc/comment injection, bidi, trigraph, C++ splice & ELOOP/FIFO guards ok" }; return alCat("rs=", xarStMTf(rsOk), " py=", xarStMTf(pyOk), " js=", xarStMTf(jsOk), " cpp=", xarStMTf(cppOk), " other=", xarStMTf(otherOk), " pysyn=", xarStMTf(pySyn), " jssyn=", xarStMTf(jsSyn), " fs=", xarStMTf(fsOk)) }(),
		)
	}
}

// Render every malformed/dotted AST probe across `langs` under `xa-try`, returning `""` on full pass or the first failure label.
// local
// !caps: (!try)
func xarStMalformedLoop(cases any, langs any) any {
	if (cases == nil) {
		return ""
	} else {
		c := alHead(cases)
		cname := alHead(c)
		src := alTail(c)
		pres := xarParseLisp(src)
		if (alHead(pres) == nil) {
			return alCat(cname, ": parse failed")
		} else {
			fail := xarStMalformedLangs(cname, src, alTail(pres), langs)
			if (alLen(fail) > 0) {
				return fail
			} else {
				return xarStMalformedLoop(alTail(cases), langs)
			}
		}
	}
}

// Render one malformed/dotted probe across all target languages and return `""` when none crash or stack-overflow.
// local
// !caps: (!try)
func xarStMalformedLangs(cname string, src string, forms any, langs any) any {
	if (langs == nil) {
		return ""
	} else {
		lang := alHead(langs)
		tr := xaTry(
			func() any {
				if alEqual(lang, "compact") {
					return xarRenderCompactSrc(src, forms, map[any]any{})
				} else {
					return xarRenderProgramSrc(src, forms, lang, nil)
				}
			},
		)
		if (vecp(tr) && alEq(alAt(tr, 0), alSym("ok"))) {
			return xarStMalformedLangs(cname, src, forms, alTail(langs))
		} else {
			return alCat(cname, "[", lang, "]: ", alStr(func() any { if vecp(tr) { return alAt(tr, 1) }; return tr }()))
		}
	}
}

// Verify rendering `src` fails with an error message containing `want` (not a raw host exception) across every target in `langs`.
// local
// !caps: !try
func xarStCleanErrAll(src string, langs XarStrlist, want string) bool {
	pres := xarParseLisp(src)
	if (alHead(pres) == nil) {
		return nil
	} else {
		return xarStCleanErrLoop(src, alTail(pres), langs, want)
	}
}

// Tail-recursive helper checking clean error message substring across `langs`.
// local
// !caps: !try
func xarStCleanErrLoop(src string, forms any, langs XarStrlist, want string) bool {
	if (langs == nil) {
		return true
	} else {
		r := xaTry(
			func() any {
				return xarRenderProgramSrc(src, forms, alHead(langs), nil)
			},
		)
		if (vecp(r) &&
			(!(alEq(alAt(r, 0), alSym("ok")))) &&
			alTruthy(xarStrContainsP(alStr(alAt(r, 1)), want))) {
			return xarStCleanErrLoop(src, forms, alTail(langs), want)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Verify `--annotate` succeeds and preserves `needle` across every target language in `langs`.
// local
// !caps: !try
func xarStAnnAllOk(src string, forms any, langs XarStrlist, needle string) bool {
	if (langs == nil) {
		return true
	} else {
		l := alHead(langs)
		r := xaTry(
			func() any {
				if alEqual(l, "compact") {
					o, _, _, _, _ := xarRenderCompactSrc(src, forms, alPut(map[any]any{}, "annotate", true))
					return o
				} else {
					o, _, _, _, _ := xarRenderProgramSrc(src, forms, l, true)
					return o
				}
			},
		)
		if (alEq(alAt(r, 0), alSym("ok")) && alTruthy(xarStrContainsP(alAt(r, 1), needle))) {
			return xarStAnnAllOk(src, forms, alTail(langs), needle)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Verify malformed short forms and dotted AST lists never trigger stack overflow, Expected pair, or Runtime type error
// in any of the 10 renderer targets (`py`, `js`, `ts`, `rust`, `go`, `erl`, `cpp`, `swift`, `kotlin`, `compact`).
// Repeat a string chunk N times tail-recursively for wide-AST self-test fixtures.
// local
func xarStRepStr(chunk string, n int64, acc XarStrlist) string {
	if (n <= 0) {
		return bytesConcat(acc)
	} else {
		return xarStRepStr(chunk, alWrap((n - 1)), alCons(chunk, acc))
	}
}

// Verify Erlang renderer handles wide flat cond/and/or forms (2500 arms) in O(1) stack without overflow.
// local
// !caps: !try
func xarStErlWideOk() bool {
	cs := alCat("(def wc (x) (cond ", xarStRepStr("((= x 1) 1) ", 2500, nil), "(t 0)))\n")
	as := alCat("(def wa (x) (and ", xarStRepStr("x ", 2500, nil), "))\n")
	os := alCat("(def wo (x) (or ", xarStRepStr("x ", 2500, nil), "))\n")
	rc := xaTry(
		func() any {
			return xarStMRs(cs, alTail(xarParseLisp(cs)), "erl", nil)
		},
	)
	ra := xaTry(
		func() any {
			return xarStMRs(as, alTail(xarParseLisp(as)), "erl", nil)
		},
	)
	ro := xaTry(
		func() any {
			return xarStMRs(os, alTail(xarParseLisp(os)), "erl", nil)
		},
	)
	return (alEq(alAt(rc, 0), alSym("ok")) &&
		alTruthy(xarStrContainsP(alAt(rc, 1), "wc(X) ->")) &&
		alEq(alAt(ra, 0), alSym("ok")) &&
		alTruthy(xarStrContainsP(alAt(ra, 1), "wa(X) ->")) &&
		alEq(alAt(ro, 0), alSym("ok")) &&
		alTruthy(xarStrContainsP(alAt(ro, 1), "wo(X) ->")))
}

// Build an N-deep nested `(lambda (a) ...)` fixture tail-recursively.
// local
func xarStNestLam(n int64, acc string) string {
	if (n <= 0) {
		return alCat("(def nl (x) ", acc, ")\n")
	} else {
		return xarStNestLam(alWrap((n - 1)), alCat("(lambda (a) ", acc, ")"))
	}
}

// Build an N-deep expression-position `if`-`else` chain fixture tail-recursively.
// local
func xarStNestIf(n int64, acc string) string {
	if (n <= 0) {
		return alCat("(def ni (x) (+ 1 ", acc, "))\n")
	} else {
		return xarStNestIf(alWrap((n - 1)), alCat("(if (= x 1) 1 ", acc, ")"))
	}
}

// Build a wide N-arm expression-position `match` fixture tail-recursively.
// local
func xarStWideMatchArms(i int64, n int64, acc XarStrlist) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		return xarStWideMatchArms(alWrap((i + 1)), n, alCons(alCat("(", alStr(i), " ", alStr(i), ") "), acc))
	}
}

// Check that wide `and` and `or` sources render cleanly for every language in LANGS.
// local
// !caps: !try
func xarStWideAoOk(langs XarStrlist, as string, af any, os string, of any) bool {
	if (langs == nil) {
		return true
	} else {
		l := alHead(langs)
		ra := xaTry(
			func() any {
				return xarStMRs(as, af, l, nil)
			},
		)
		ro := xaTry(
			func() any {
				return xarStMRs(os, of, l, nil)
			},
		)
		if (alEq(alAt(ra, 0), alSym("ok")) && alEq(alAt(ro, 0), alSym("ok"))) {
			return xarStWideAoOk(alTail(langs), as, af, os, of)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Check that deep expression-mode `if` chains render cleanly for every language in LANGS.
// local
// !caps: !try
func xarStWideIfOk(langs XarStrlist, is string, ifm any) bool {
	if (langs == nil) {
		return true
	} else {
		r := xaTry(
			func() any {
				return xarStMRs(is, ifm, alHead(langs), nil)
			},
		)
		if alEq(alAt(r, 0), alSym("ok")) {
			return xarStWideIfOk(alTail(langs), is, ifm)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Verify non-Erlang renderers handle deep lambdas (Swift/Kotlin O(N) vs O(2^N)), wide and/or/let*/match,
// deep expr-mode if-chains in O(1) stack / O(N) time, and C++20 used `_` parameter naming.
// local
// !caps: !try
func xarStWideDeepOk() bool {
	ls := xarStNestLam(100, "x")
	lf := alTail(xarParseLisp(ls))
	rsw := xaTry(
		func() any {
			return xarStMRs(ls, lf, "swift", nil)
		},
	)
	rkt := xaTry(
		func() any {
			return xarStMRs(ls, lf, "kotlin", nil)
		},
	)
	as := alCat("(def wa (x) (and ", xarStRepStr("x ", 2000, nil), "))\n")
	af := alTail(xarParseLisp(as))
	os := alCat("(def wo (x) (or ", xarStRepStr("x ", 2000, nil), "))\n")
	of := alTail(xarParseLisp(os))
	is := xarStNestIf(800, "0")
	ifm := alTail(xarParseLisp(is))
	lts := alCat("(def wl (x) (+ 1 (let* (", xarStRepStr("(v x) ", 2000, nil), ") v)))\n")
	ms := alCat("(def wm (x) (+ 1 (match x ", xarStWideMatchArms(0, 2000, nil), "(_ 0))))\n")
	us := "(def f (_) (+ _ 1))\n"
	ru := xaTry(
		func() any {
			return xarStMRs(us, alTail(xarParseLisp(us)), "cpp", nil)
		},
	)
	rlt := xaTry(
		func() any {
			return xarStMRs(lts, alTail(xarParseLisp(lts)), "py", nil)
		},
	)
	rm := xaTry(
		func() any {
			return xarStMRs(ms, alTail(xarParseLisp(ms)), "py", nil)
		},
	)
	aoOk := xarStWideAoOk([]any{"py", "js", "ts", "rust", "go", "cpp"}, as, af, os, of)
	ifOk := xarStWideIfOk([]any{"py", "js", "ts", "rust"}, is, ifm)
	return (alEq(alAt(rsw, 0), alSym("ok")) &&
		alTruthy(xarStrContainsP(alAt(rsw, 1), "func nl(")) &&
		alEq(alAt(rkt, 0), alSym("ok")) &&
		alTruthy(xarStrContainsP(alAt(rkt, 1), "fun nl(")) &&
		alTruthy(aoOk) &&
		alTruthy(ifOk) &&
		alEq(alAt(rlt, 0), alSym("ok")) &&
		alTruthy(xarStrContainsP(alAt(rlt, 1), "def wl(")) &&
		alEq(alAt(rm, 0), alSym("ok")) &&
		alTruthy(xarStrContainsP(alAt(rm, 1), "def wm(")) &&
		alEq(alAt(ru, 0), alSym("ok")) &&
		alTruthy(xarStrContainsP(alAt(ru, 1), "f(auto _)")))
}

// !caps: (!io !try)
func xarStRenderMalformed() any {
	langs := []any{"py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin", "compact"}
	cases := []any{
		alCons("let-empty", "(def f () (let))\n"),
		alCons("bind-1", "(def f () (bind (a)))\n"),
		alCons("match-empty", "(def f () (match))\n"),
		alCons("setq-1", "(def f (x) (setq x))\n"),
		alCons("while-empty", "(def f () (while))\n"),
		alCons("data-num", "(data D 123)\n"),
		alCons("def-bad-ps", "(def f 1 2)\n"),
		alCons("dot-top", "(1 . 2)\n"),
		alCons("dot-cond", "(def f () (cond (t . 1)))\n"),
		alCons("dot-match", "(def f (x) (match x (1 . 2)))\n"),
		alCons("dot-struct", "(struct S (a . i64))\n"),
		alCons("dot-data", "(data D (A (x i64)) . b)\n"),
		alCons("dot-mod", "(module M (def f () 1) . 2)\n"),
		alCons("dot-import", "(import a . b)\n"),
		alCons("dot-type", "(type T (a . b))\n"),
		alCons("dot-call", "(def f (x) (+ 1 . x))\n"),
		alCons("dot-while", "(def f () (while t . 1))\n"),
		alCons("dot-progn", "(def f () (progn 1 . 2))\n"),
		alCons("dot-match-tail", "(def f (x) (match x (1 2) . 3))\n"),
		alCons("dot-match-pat", "(def f (x) (match x ((Some . a) 1)))\n"),
		alCons("dot-match-or", "(def f (x) (match x ((or 1 . 2) 3)))\n"),
		alCons("dot-match-vec", "(def f (x) (match x ((vec a . b) 1)))\n"),
		alCons("dot-if-match", "(def f (x) (if-match (Some . a) x 1 0))\n"),
		alCons("dot-cond-tail", "(def f (x) (cond ((= x 1) 2) . 3))\n"),
		alCons("dot-case-tail", "(def f (x) (case x (1 2) . 3))\n"),
		alCons("dot-and", "(def f (x) (and x . 1))\n"),
		alCons("dot-or", "(def f (x) (or x . 1))\n"),
		alCons("dot-recv-match", "(def f () (recv-match (1 2) . 3))\n"),
		alCons("dot-req", "(def f (x) (requires (= x 1) . 2) x)\n"),
		alCons("dot-ens", "(def f (x) (ensures (= result 1) . 2) x)\n"),
		alCons("dot-dec", "(def f (x) (decreases x . 2) x)\n"),
		alCons("dot-impl-int", "(impl T int (def m (x) x) . 1)\n"),
	}
	fail := xarStMalformedLoop(cases, langs)
	cf1 := []any{alSym("def"), alSym("a b"), nil, alCat(bytesByte(1), "hi")}
	cf2 := []any{alSym("def"), alSym("x)y;1"), nil, alSym("123")}
	cr1 := tryParseLisp(xarFmtCompactFlat(cf1))
	cr2 := tryParseLisp(xarFmtCompactFlat(cf2))
	dpAst := xarCompactParamsListCtx(
		alCons(alSym("a"), alCons(alSym("b"), alSym("c"))),
		map[any]any{},
		map[any]any{},
		nil,
		nil,
	)
	dpOk := (pairp(dpAst) &&
		alEq(alHead(dpAst), alSym("a")) &&
		pairp(alTail(dpAst)) &&
		alEq(alHead(alTail(dpAst)), alSym("b")) &&
		alEq(alTail(alTail(dpAst)), alSym("c")))
	shSrc := alCat("(def f ((x (? i64))) -> i64 (if-some (string-append x) (+ string-append 1) 0))\n", "(def g ((x (? str))) -> str (if-some (cat x) (string-append cat \"!\") (string-append \"a\" \"b\")))\n", "(def h ((v any)) -> str (if-match (Some cat) v (string-append cat \"!\") (string-append \"a\" \"b\")))\n", "(def r ((m any)) -> str (match m ((record (:cat)) (string-append cat \"!\")) (_ \"\")))\n", "(def m1 ((a (? i64)) (b (? any))) -> i64 (if-some ((x a) (string-append b)) (string-append x 1) 0))\n", "(def m2 ((a (? any))) -> i64 (if-some (((string-append any) a)) (string-append 1 2) 0))\n", "(def m3 ((m any)) -> i64 (match m ((record (:a :opt string-append)) (string-append 1 2)) (_ 0)))\n", "(def m4 ((m any)) -> i64 (if-match (record (:a :opt string-append (lambda (x y) (+ x y)))) m (string-append 1 2) 0))\n")
	shForms := alTail(xarParseLisp(shSrc))
	shOut := xarCompactSrcRewrite(shSrc, shForms)
	shAstS := func() any {
		o, _, _, _, _ := xarRenderCompact(shForms, nil, map[any]any{})
		return o
	}()
	shOk := alAnd(
		xarStrContainsP(shOut, "(if-some (string-append x)"),
		func() any {
			return alAnd(
				xarStrContainsP(shOut, "(if-some (cat x) (string-append cat \"!\") (cat \"a\" \"b\"))"),
				func() any {
					return alAnd(
						xarStrContainsP(shOut, "(if-match (Some cat) v (string-append cat \"!\") (cat \"a\" \"b\"))"),
						func() any {
							return alAnd(
								xarStrContainsP(shOut, "((record (:cat)) (string-append cat \"!\"))"),
								func() any {
									return alAnd(
										xarStrContainsP(shOut, "(if-some ((x a) (string-append b)) (string-append x 1) 0)"),
										func() any {
											return alAnd(
												xarStrContainsP(shOut, "(if-some (((string-append any) a)) (string-append 1 2) 0)"),
												func() any {
													return alAnd(
														xarStrContainsP(shOut, "((record (:a :opt string-append)) (string-append 1 2))"),
														func() any {
															return alAnd(
																xarStrContainsP(
																	shOut,
																	"(if-match (record (:a :opt string-append (lambda (x y) (+ x y)))) m (string-append 1 2) 0)",
																),
																func() any {
																	return alAnd(
																		xarStrContainsP(shAstS, "(string-append b)"),
																		func() any {
																			return alAnd(
																				xarStrContainsP(shAstS, "(string-append x 1)"),
																				func() any {
																					return xarStrContainsP(shAstS, "(string-append 1 2)")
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
	annSrc := "(def dq () (list '(1 2 . 3) `(1 ,(+ 2 3) . 6)))\n"
	annForms := alTail(xarParseLisp(annSrc))
	annOk := xarStAnnAllOk(annSrc, annForms, langs, "(1 2 . 3)")
	vcSrc := "(def vc ((a i64) (b i64) (c i64)) -> bool (and (< a b c) (= a b c)))\n"
	vcForms := alTail(xarParseLisp(vcSrc))
	vcOk := alAnd(
		xarHasAll(
			xarStMRs(vcSrc, vcForms, "rust", nil),
			"((a < b) && (b < c))",
			"((a == b) && (b == c))",
		),
		func() any {
			return alAnd(
				xarHasAll(
					xarStMRs(vcSrc, vcForms, "js", nil),
					"((a < b) && (b < c))",
					"((a === b) && (b === c))",
				),
				func() any {
					return xarHasAll(
						xarStMRs(vcSrc, vcForms, "ts", nil),
						"((a < b) && (b < c))",
						"((a === b) && (b === c))",
					)
				},
			)
		},
	)
	bdSrc := alCat("(def bd () -> str \"a", bytesByte(226), bytesByte(128), bytesByte(174), "b", bytesByte(226), bytesByte(129), bytesByte(166), "c", bytesByte(216), bytesByte(156), "d\")\n")
	bdForms := alTail(xarParseLisp(bdSrc))
	bdOk := alAnd(
		xarHasAll(xarStMRs(bdSrc, bdForms, "rust", nil), "\\u{202e}", "\\u{2066}", "\\u{061c}"),
		func() any {
			return alAnd(
				xarHasAll(xarStMRs(bdSrc, bdForms, "py", nil), "\\u202e", "\\u2066", "\\u061c"),
				func() any {
					return xarHasAll(xarStMRs(bdSrc, bdForms, "js", nil), "\\u202e", "\\u2066", "\\u061c")
				},
			)
		},
	)
	swUSrc := "(type U (or i64 (? str)))\n"
	swUOk := xarStrContainsP(
		xarStMRs(swUSrc, alTail(xarParseLisp(swUSrc)), "swift", nil),
		"typealias U = Any?",
	)
	recDotOk := xarStCleanErrAll(
		"(def f (x) (match x ((record (:a 1) . 2) 3)))\n",
		[]any{"py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"},
		"Match error:",
	)
	recFldOk := xarStCleanErrAll(
		"(def f (x) (match x ((record (:a . 1)) 3)))\n",
		[]any{"py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"},
		"Match error:",
	)
	erlWideOk := xarStErlWideOk()
	wdOk := xarStWideDeepOk()
	trStOk := xarStSlashTraitAndStripOk()
	cmpOk := alAnd(
		alEq(alAt(cr1, 0), alSym("ok")),
		func() any {
			return alAnd(
				alEqual(alHead(alAt(cr1, 1)), cf1),
				func() any {
					return alAnd(
						alEq(alAt(cr2, 0), alSym("ok")),
						func() any {
							return alAnd(
								alEqual(alHead(alAt(cr2, 1)), cf2),
								func() any {
									return alAnd(
										dpOk,
										func() any {
											return alAnd(
												shOk,
												func() any {
													return alAnd(
														annOk,
														func() any {
															return alAnd(
																vcOk,
																func() any {
																	return alAnd(
																		bdOk,
																		func() any {
																			return alAnd(
																				swUOk,
																				func() any {
																					return alAnd(
																						recDotOk,
																						func() any {
																							return alAnd(
																								recFldOk,
																								func() any {
																									return alAnd(erlWideOk, func() any { return alAnd(wdOk, func() any { return trStOk }) })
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
	ok := alAnd((alLen(fail) == 0), func() any { return cmpOk })
	return xarStReport(
		"render-malformed",
		ok,
		func() any {
			if alTruthy(ok) {
				return "malformed, dotted & compact bar-sym/ctrl-str round-trip clean across all 10 targets"
			} else if (alLen(fail) > 0) {
				return fail
			} else {
				return "compact flat bar-symbol or ctrl-char string round-trip mismatch"
			}
		}(),
	)
}

// Build a D-deep nested form `open...open + leaf + close...close` in O(D) for deep-nesting renderer tests.
// local
func xarStNestSrc(open string, d int64, leaf string, close_2 string, pfxs XarStrlist, sfxs XarStrlist) string {
	if (d <= 0) {
		return bytesConcat(xarChainRevAppend(pfxs, alCons(leaf, sfxs)))
	} else {
		return xarStNestSrc(open, alWrap((d - 1)), leaf, close_2, alCons(open, pfxs), alCons(close_2, sfxs))
	}
}

// Render SRC across every language in LANGS and verify each succeeds cleanly with non-empty output.
// local
func xarStDeepAllLangsOk(src string, forms any, langs XarStrlist) bool {
	if (langs == nil) {
		return true
	} else {
		out := xarStMRs(src, forms, alHead(langs), nil)
		return (stringp(out) && (alLen(out) > 0) && alTruthy(xarStDeepAllLangsOk(src, forms, alTail(langs))))
	}
}

// Verify 4000-deep then-nested `if` and 1500-deep nested `cond` render in O(1) stack & O(N) time across all 9 backends.
// local
func xarStDeepIfcondOk() bool {
	langs := []any{"py", "js", "ts", "rust", "go", "cpp", "swift", "kotlin", "erl"}
	sIf := alCat("(def f (x) ", xarStNestSrc("(if x ", 4000, "1", " 0)", nil, nil), ")\n")
	sCd := alCat("(def f (x) ", xarStNestSrc("(cond (x ", 1500, "1", ") (t 0))", nil, nil), ")\n")
	sQt := alCat("(def f () ", xarStNestSrc("'", 2000, "x", "", nil, nil), ")\n")
	sVc := alCat("(def f () ", xarStNestSrc("#(", 4000, "1", ")", nil, nil), ")\n")
	sCs := alCat("(def f () ", xarStNestSrc("(cons 1 ", 2000, "nil", ")", nil, nil), ")\n")
	sAn := alCat("(def f (x) ", xarStNestSrc("(and x ", 1200, "x", ")", nil, nil), ")\n")
	sOr := alCat("(def f (x) ", xarStNestSrc("(or x ", 1200, "x", ")", nil, nil), ")\n")
	pIf := xarParseLisp(sIf)
	pCd := xarParseLisp(sCd)
	pQt := xarParseLisp(sQt)
	pVc := xarParseLisp(sVc)
	pCs := xarParseLisp(sCs)
	pAn := xarParseLisp(sAn)
	pOr := xarParseLisp(sOr)
	return (alTruthy(alHead(pIf)) &&
		alTruthy(alHead(pCd)) &&
		alTruthy(alHead(pQt)) &&
		alTruthy(alHead(pVc)) &&
		alTruthy(alHead(pCs)) &&
		alTruthy(alHead(pAn)) &&
		alTruthy(alHead(pOr)) &&
		alTruthy(xarStDeepAllLangsOk(sIf, alTail(pIf), langs)) &&
		alTruthy(xarStDeepAllLangsOk(sCd, alTail(pCd), langs)) &&
		alTruthy(xarStDeepAllLangsOk(sQt, alTail(pQt), langs)) &&
		alTruthy(xarStDeepAllLangsOk(sVc, alTail(pVc), langs)) &&
		alTruthy(xarStDeepAllLangsOk(sCs, alTail(pCs), langs)) &&
		alTruthy(xarStDeepAllLangsOk(sAn, alTail(pAn), langs)) &&
		alTruthy(xarStDeepAllLangsOk(sOr, alTail(pOr), langs)))
}

// Verify slash-containing trait/method names render cleanly across Py/TS/Rust/Go/C++20 and `xar-strip-blk-cmts` handles edge cases in O(N).
// local
func xarStSlashTraitAndStripOk() bool {
	src := alCat("(module m\n", "  (export |S*/a| |f*/1|)\n", "  (trait (|S*/a| a) (|f*/1| ((x a)) -> i64))\n", "  (struct |B*/a| (|v| i64))\n", "  (impl (|S*/a| |B*/a|) (def |f*/1| ((x |B*/a|)) -> i64 (|B*/a-v| x))))\n", "(trait (|Top*/Tr| a) (|top*/m| ((x a)) -> i64))\n", "(struct |Box*/S| (|val| i64))\n", "(impl (|Top*/Tr| |Box*/S|) (def |top*/m| ((x |Box*/S|)) -> i64 (|Box*/S-val| x)))\n")
	forms := alTail(xarParseLisp(src))
	py := xarStMRs(src, forms, "py", nil)
	ts := xarStMRs(src, forms, "ts", nil)
	rs := xarStMRs(src, forms, "rust", nil)
	go_ := xarStMRs(src, forms, "go", nil)
	cpp := xarStMRs(src, forms, "cpp", nil)
	stOk := (alEqual(xarStripBlkCmts("a  /* c1 */  /* c2 */  d"), "a  d") &&
		alEqual(xarStripBlkCmts("  /* c1 */  b  /* c2 */  d"), "b  d") &&
		alEqual(xarStripBlkCmts("  /* c1 */  b"), "  b") &&
		alEqual(xarStripBlkCmts("a /* unclosed"), "a /* unclosed"))
	return (alTruthy(stOk) &&
		alTruthy(xarStDeepIfcondOk()) &&
		alTruthy(xarHasAll(py, "class M__SStarDivA[A](Protocol):", "class TopStarDivTr[A](Protocol):")) &&
		alTruthy(xarHasAll(
			ts,
			"export interface SStarDivA<A = unknown> {",
			"export interface TopStarDivTr<A = unknown> {",
		)) &&
		(!(alTruthy(xarStrContainsP(ts, "sStar.A")))) &&
		(!(alTruthy(xarStrContainsP(ts, "topStar.TopStarDivTr")))) &&
		alTruthy(xarHasAll(rs, "pub trait SStarDivA {", "pub trait TopStarDivTr {")) &&
		(!(alTruthy(xarStrContainsP(rs, "crate::s_star_::")))) &&
		(!(alTruthy(xarStrContainsP(rs, "crate::top_star_::")))) &&
		alTruthy(xarHasAll(go_, "type M__SStarDivA[A any] interface {", "type TopStarDivTr[A any] interface {")) &&
		alTruthy(xarHasAll(
			cpp,
			"struct BStarDivA;",
			"concept SStarDivA =",
			"struct BoxStarDivS;",
			"concept TopStarDivTr =",
		)) &&
		(!(alTruthy(xarStrContainsP(cpp, "s_star_::")))) &&
		(!(alTruthy(xarStrContainsP(cpp, "top_star_::")))))
}

// Alien source exercising every Wave-T9B typing form: effect-parameterized `struct`/`data`/`type`
// declarations and their `!io` applications, plus all six length-indexed vector annotations.
func xarStT9bSrc() any {
	return alCat("(struct (Router !e) (id i64))\n", "(struct (Route v w !e) (k v) (val w))\n", "(data (Res a !e) (Ok (v a)) (Err (m str)))\n", "(type RouterIo (Router !io))\n", "(type RouterPure (Router ()))\n", "(type RouteIo (Route str i64 !io))\n", "(type RouteFs (Route str i64 (!io !fs)))\n", "(type ResIo (Res i64 !io))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(type Mask (u8-vec 8))\n", "(type Counts (i64-vec 5))\n", "(type Mixf (f32-vec 6))\n", "(type Idx (i32-vec 7))\n", "(type Grid (vec (vec i64 2) 3))\n", "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n", "(def t9b-router-id ((r (Router !io))) -> i64 (Router-id r))\n", "(def t9b-route-key ((r (Route str i64 !io))) -> str (Route-k r))\n", "(def t9b-board-cells ((b Board)) -> (f64-vec 4) (Board-cells b))\n", "(def t9b-tag-count ((ts (vec str 3))) -> i64 (len ts))\n", "(def t9b-cells-len ((cs (f64-vec 4))) -> i64 (len cs))\n", "(def t9b-mask-len ((m (u8-vec 8))) -> i64 (len m))\n", "(def t9b-grid-rows ((g (vec (vec i64 2) 3))) -> i64 (len g))\n", "(def t9b-demo () -> i64\n", "  (+ (+ (t9b-tag-count (vec \"a\" \"b\" \"c\")) (t9b-cells-len (vec 1.0 2.0 3.0 4.0)))\n", "     (t9b-mask-len (vec 1 2 3 4 5 6 7 8))))\n")
}

