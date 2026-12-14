// [Alien pure view (go) | 14 fns, 0 structs | 8 effectful]
// effects: sys-exec=3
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Check that no internal T18B markers or leaked `BangE` effect-parameter tokens appear in rendered code.
// local
func xarT18bTestCleanP(out string) bool {
	return ((alLen(out) > 0) &&
		alTruthy(xarStMHasNone(
			out,
			"__xar_t18b_dyn_pack",
			"__xar_t18b_dyn_call",
			":alien-eff-params",
			":alien-t18b-dyn",
			"BangE",
			"bang_e",
		)))
}

// Compile and run a rendered Rust view with a custom `main` tail via `rustc` (`[SKIP]` when absent).
// local
// !caps: (!io !fs !exec)
func xarT18bTestRunRust(td any, stem string, rs string, tail string, want string) bool {
	rc := xarWhichCached("rustc", td)
	if alEqual(rc, "") {
		xarSkip("rustc", alCat(stem, " rust run"), alCat(td, "/x"))
		return true
	} else {
		src := xarPathJoin(td, alCat(stem, ".rs"))
		exe := xarPathJoin(td, alCat(stem, "_bin"))
		_w := writeFile(src, alCat(rs, "\n", tail, "\n"))
		cr := sysExec([]any{rc, "--edition=2021", "-o", exe, src}, "")
		xarSafeUnlink(src)
		if (!(alHead(cr) == 0)) {
			print(alCat("  ", stem, " rustc: ", xarTrim(nth(2, cr))))
			return nil
		} else {
			rr := sysExec([]any{exe}, "")
			xarSafeUnlink(exe)
			if ((alHead(rr) == 0) && alEqual(xarTrim(alHead(alTail(rr))), want)) {
				return true
			} else {
				print(alCat("  ", stem, " rust run: got=", xarTrim(alHead(alTail(rr))), " want=", want))
				return nil
			}
		}
	}
}

// Run optional `tsc --noEmit --strict` on rendered TypeScript, emitting `[SKIP]` when `tsc` is absent.
// local
// !caps: (!io !fs !exec)
func xarT18bTestCheckTsc(td any, stem string, ts string) bool {
	tsc := xarWhichCached("tsc", td)
	if alEqual(tsc, "") {
		xarSkip("tsc", alCat(stem, " tsc --noEmit --strict"), alCat(td, "/x"))
		return true
	} else {
		tp := xarPathJoin(td, alCat(stem, "_strict.ts"))
		_w := writeFile(tp, ts)
		r := sysExec([]any{tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp}, "")
		xarSafeUnlink(tp)
		return (alHead(r) == 0)
	}
}

// Verify Swift and Kotlin balance, determinism, clean markers, needles, and optional compiler checks (`[SKIP]` if absent).
// local
// !caps: (!io !fs !exec)
func xarT18bTestCheckSk(td any, stem string, src string, sw string, kt string) bool {
	sw2 := xarT15TestRender(src, "swift")
	kt2 := xarT15TestRender(src, "kotlin")
	swOk := alAnd(
		alEqual(sw, sw2),
		func() any {
			return alAnd(xarStSkBalancedP(sw), func() any { return xarT15TestSwiftTool(td, stem, sw) })
		},
	)
	ktOk := alAnd(
		alEqual(kt, kt2),
		func() any {
			return alAnd(xarStSkBalancedP(kt), func() any { return xarT15TestKotlinTool(td, stem, kt) })
		},
	)
	return (alTruthy(swOk) && alTruthy(ktOk))
}

// Verify compact-src and compact-ast both preserve all expected syntax substrings and re-parse cleanly.
// local
func xarT18bTestCheckCompact(src string, srcNeedles any, astNeedles any) bool {
	csrc := xarT15TestRender(src, "compact-src")
	cast := xarT15TestRender(src, "compact-ast")
	p1 := xarParseLisp(csrc)
	p2 := xarParseLisp(cast)
	return ((!(alHead(p1) == nil)) &&
		(!(alHead(p2) == nil)) &&
		alTruthy(xarT15TestHasList(csrc, srcNeedles)) &&
		alTruthy(xarT15TestHasList(cast, astNeedles)))
}

// Executable effect-polymorphic trait fixture covering pure, `!io`, `(!io !fs)`, parameterized `:where`, and default methods.
// local
func xarT18bTestEffSrc() string {
	return alCat("(struct Fixed (val i64))\n", "(struct Adder (bias i64))\n", "(struct Mult (fac i64))\n", "(struct (Wrap s) (inner s))\n", "(trait (Store s !e)\n", "  (store-get ((x s) (k i64)) -> i64 !e)\n", "  (def store-twice ((x s) (k i64)) -> i64 !e (+ (store-get x k) (store-get x k))))\n", "(impl (Store Fixed)\n", "  (def store-get ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n", "(impl (Store Adder !io)\n", "  (def store-get ((x Adder) (k i64)) -> i64 !io (+ (Adder-bias x) k)))\n", "(impl (Store Mult (!io !fs))\n", "  (def store-get ((x Mult) (k i64)) -> i64 (!io !fs) (* (Mult-fac x) k)))\n", "(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)\n", "  (def store-get ((x (Wrap s)) (k i64)) -> i64 !e (+ (store-get (Wrap-inner x) k) 2)))\n", "(def (lookup a !e :where (Store a !e)) ((st a) (k i64)) -> i64 !e (store-get st k))\n", "(def run-concrete ((k i64)) -> i64 (!io !fs)\n", "  (+ (lookup (make-Fixed 7) k)\n", "     (lookup (make-Adder 10) k)\n", "     (lookup (make-Mult 4) k)\n", "     (store-twice (make-Fixed 5) k)))\n", "(def run-eff () -> i64 (!io !fs)\n", "  (+ (run-concrete 3)\n", "     (lookup (make-Wrap (make-Adder 10)) 3)))\n")
}

// Check rendered text across all 9 code views for effect-polymorphic traits.
// local
func xarT18bTestEffTextOk(py string, js string, ts string, rs string, go_ string, erl string, cpp string, sw string, kt string) bool {
	return (alTruthy(xarT18bTestCleanP(py)) &&
		alTruthy(xarT18bTestCleanP(js)) &&
		alTruthy(xarT18bTestCleanP(ts)) &&
		alTruthy(xarT18bTestCleanP(rs)) &&
		alTruthy(xarT18bTestCleanP(go_)) &&
		alTruthy(xarT18bTestCleanP(erl)) &&
		alTruthy(xarT18bTestCleanP(cpp)) &&
		alTruthy(xarT18bTestCleanP(sw)) &&
		alTruthy(xarT18bTestCleanP(kt)) &&
		alTruthy(xarHasAll(
			py,
			"# Effects: !e",
			"class Store[S](Protocol):",
			"def lookup[A: Store](st: A, k: int) -> int:",
		)) &&
		alTruthy(xarHasAll(js, "Object.freeze({", "function lookup(st, k)")) &&
		alTruthy(xarHasAll(
			ts,
			"export interface Store<S = unknown>",
			"export function lookup<A extends Store>(st: A, k: bigint): bigint",
		)) &&
		alTruthy(xarHasAll(
			rs,
			"pub trait Store {",
			"impl Store for Fixed",
			"impl<S: Store + Clone> Store for Wrap<S>",
			"pub fn lookup<A: Store + Clone>",
		)) &&
		alTruthy(xarHasAll(go_, "type Store[S any] interface {", "func lookup[A any](st A, k int64) int64")) &&
		alTruthy(xarHasAll(erl, "% Effects: !e", "% -callback store_get(", "lookup(St, K) ->")) &&
		alTruthy(xarHasAll(cpp, "concept Store =", "template <Store A>", "int64_t lookup(A st, int64_t k)")) &&
		alTruthy(xarHasAll(
			sw,
			"// Effects: !e",
			"protocol Store {",
			"func lookup<A>(_ st: A, _ k: Int64) -> Int64",
		)) &&
		alTruthy(xarHasAll(kt, "// Effects: !e", "interface Store<S> {", "fun <A> lookup(st: A, k: Long): Long")))
}

// Self-test: effect-polymorphic traits across all 10 targets with live py/js/ts/erl/go/cpp/rust execution.
// local
// !caps: (!io !fs !exec)
func xarT18bTestEffRun(td any) bool {
	src := xarT18bTestEffSrc()
	py := xarT15TestRender(src, "py")
	js := xarT15TestRender(src, "js")
	ts := xarT15TestRender(src, "ts")
	rs := xarT15TestRender(src, "rust")
	go_ := xarT15TestRender(src, "go")
	erl := xarT15TestRender(src, "erl")
	cpp := xarT15TestRender(src, "cpp")
	sw := xarT15TestRender(src, "swift")
	kt := xarT15TestRender(src, "kotlin")
	want := "57"
	pyShim := alCat("make_fixed = Fixed; fixed_val = lambda x: x.val\n", "make_adder = Adder; adder_bias = lambda x: x.bias\n", "make_mult = Mult; mult_fac = lambda x: x.fac\n", "make_wrap = Wrap; wrap_inner = lambda x: x.inner\n", "print(run_eff())")
	jsShim := alCat("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n", "const makeAdder=(bias)=>new Adder(bias), adderBias=x=>x.bias;\n", "const makeMult=(fac)=>new Mult(fac), multFac=x=>x.fac;\n", "const makeWrap=(inner)=>new Wrap(inner), wrapInner=x=>x.inner;\n", "console.log(String(runEff()));")
	tsShim := alCat("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n", "const makeAdder=(bias:bigint):Adder=>({bias}), adderBias=(x:Adder)=>x.bias;\n", "const makeMult=(fac:bigint):Mult=>({fac}), multFac=(x:Mult)=>x.fac;\n", "const makeWrap=<S>(inner:S):Wrap<S>=>({inner}), wrapInner=<S>(x:Wrap<S>)=>x.inner;\n", "console.log(String(runEff()));")
	rsTail := alCat("impl Clone for Fixed { fn clone(&self) -> Self { Fixed { val: self.val } } }\n", "impl Clone for Adder { fn clone(&self) -> Self { Adder { bias: self.bias } } }\n", "impl Clone for Mult { fn clone(&self) -> Self { Mult { fac: self.fac } } }\n", "impl<S: Clone> Clone for Wrap<S> { fn clone(&self) -> Self { Wrap { inner: self.inner.clone() } } }\n", "fn fixed_val(x: Fixed) -> i64 { x.val }\n", "fn adder_bias(x: Adder) -> i64 { x.bias }\n", "fn mult_fac(x: Mult) -> i64 { x.fac }\n", "fn wrap_inner<S>(x: Wrap<S>) -> S { x.inner }\n", "fn main() { println!(\"{}\", run_eff()); }\n")
	goWithAcc := alCat(go_, "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n", "func adderBias(x Adder) int64 { return x.Bias }\n", "func multFac(x Mult) int64 { return x.Fac }\n", "func wrapInner[S any](x Wrap[S]) S { return x.Inner }\n")
	cppTail := "#include <iostream>\nint main() { std::cout << run_eff() << \"\\n\"; return 0; }\n"
	okPy := xarStRunPy(td, "t18b-eff-py", py, pyShim, want)
	okJs := xarStRunJs(td, "t18b-eff-js", js, jsShim, want)
	okTs := xarStRunTs(td, "t18b-eff-ts", ts, tsShim, want)
	okErl := xarStRunErl(td, "t18b-eff-erl", erl, "alien_mod:run_eff()", want)
	okRs := xarT18bTestRunRust(td, "t18b_eff_rs", rs, rsTail, want)
	okGo := xarT15TestRunGo(td, "t18beff", goWithAcc, "fmt.Println(runEff())", want)
	okCpp := xarStRunCppOne(td, "t18b_eff_cpp", cpp, cppTail, want)
	okTsc := xarT18bTestCheckTsc(td, "t18b_eff", ts)
	okSk := xarT18bTestCheckSk(td, "t18b_eff", src, sw, kt)
	txt := xarT18bTestEffTextOk(py, js, ts, rs, go_, erl, cpp, sw, kt)
	cmp := xarT18bTestCheckCompact(
		src,
		[]any{
			"(trait (Store s !e)",
			"(impl (Store Adder !io)",
			"(impl (Store Mult (!io !fs))",
			"(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)",
			"(def (lookup a !e :where (Store a !e))",
		},
		[]any{
			"(trait (store s !e)",
			"(impl (store adder !io)",
			"(impl (store mult (!io !fs))",
			"(impl (s !e :where (store s !e)) (store (wrap s) !e)",
			"(def (lookup a !e :where (store a !e))",
		},
	)
	ok := alAnd(
		okPy,
		func() any {
			return alAnd(
				okJs,
				func() any {
					return alAnd(
						okTs,
						func() any {
							return alAnd(
								okErl,
								func() any {
									return alAnd(
										okRs,
										func() any {
											return alAnd(
												okGo,
												func() any {
													return alAnd(
														okCpp,
														func() any {
															return alAnd(
																okTsc,
																func() any {
																	return alAnd(okSk, func() any { return alAnd(txt, func() any { return cmp }) })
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
		"t18b-eff-traits",
		ok,
		func() any {
			if alTruthy(ok) {
				return "effect-polymorphic traits (pure/!io/(!io !fs)/param :where/defaults) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok"
			} else {
				return xarStMFlags(
					"py"(okPy),
					"js"(okJs),
					"ts"(okTs),
					"erl"(okErl),
					"rs"(okRs),
					"go"(okGo),
					"cpp"(okCpp),
					"tsc"(okTsc),
					"sk"(okSk),
					"txt"(txt),
					"cmp"(cmp),
				)
			}
		}(),
	)
}

// Executable `dyn` fixture covering unary effect-polymorphic `dyn`, supertraits, defaults, and assoc types.
// local
func xarT18bTestDynSrc() string {
	return alCat("(struct Fixed (val i64))\n", "(struct Bias (bias i64))\n", "(struct Boxed (n i64))\n", "(trait (Tagged s)\n", "  (tag-id ((x s)) -> i64))\n", "(trait (Source s !e) :super (Tagged s)\n", "  (read-val ((x s) (k i64)) -> i64 !e)\n", "  (def read-plus1 ((x s) (k i64)) -> i64 !e (+ (read-val x k) 1)))\n", "(impl (Tagged Fixed) (def tag-id ((x Fixed)) -> i64 100))\n", "(impl (Tagged Bias) (def tag-id ((x Bias)) -> i64 200))\n", "(impl (Source Fixed) (def read-val ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n", "(impl (Source Bias !fs) (def read-val ((x Bias) (k i64)) -> i64 !fs (+ (Bias-bias x) k)))\n", "(def call-one ((d (dyn (Source !fs))) (k i64)) -> i64 !fs\n", "  (+ (tag-id d) (read-val d k) (read-plus1 d k)))\n", "(def sum-two ((a (dyn (Source !fs))) (b (dyn (Source !fs))) (k i64)) -> i64 !fs\n", "  (+ (call-one a k) (call-one b k)))\n", "(def sum-vec ((xs (vec (dyn (Source !fs)))) (k i64)) -> i64 !fs\n", "  (+ (read-val (vec-ref xs 0) k) (read-val (vec-ref xs 1) k)))\n", "(def run-vec () -> i64 !fs\n", "  (sum-vec (vec (pack-dyn (Source !fs) (make-Fixed 10))\n", "                (pack-dyn (Source !fs) (make-Bias 5))) 3))\n", "(trait (Seq s !e)\n", "  (:type Elem)\n", "  (seq-head ((x s)) -> (Elem s) !e))\n", "(impl (Seq Boxed !io)\n", "  (:type Elem i64)\n", "  (def seq-head ((x Boxed)) -> i64 !io (Boxed-n x)))\n", "(def get-head ((d (dyn (Seq !io (= (Elem) i64))))) -> i64 !io (seq-head d))\n", "(def run-dyn () -> i64 (!io !fs)\n", "  (+ (sum-two (pack-dyn (Source !fs) (make-Fixed 10))\n", "              (pack-dyn (Source !fs) (make-Bias 5)) 3)\n", "     (get-head (pack-dyn (Seq !io (= (Elem) i64)) (make-Boxed 42)))))\n")
}

// Check Section 10.2 spellings across all 9 non-compact views for `dyn` and `pack-dyn`.
// local
func xarT18bTestDynTextOk(py string, js string, ts string, rs string, go_ string, erl string, cpp string, sw string, kt string) bool {
	return (alTruthy(xarT18bTestCleanP(py)) &&
		alTruthy(xarT18bTestCleanP(js)) &&
		alTruthy(xarT18bTestCleanP(ts)) &&
		alTruthy(xarT18bTestCleanP(rs)) &&
		alTruthy(xarT18bTestCleanP(go_)) &&
		alTruthy(xarT18bTestCleanP(erl)) &&
		alTruthy(xarT18bTestCleanP(cpp)) &&
		alTruthy(xarT18bTestCleanP(sw)) &&
		alTruthy(xarT18bTestCleanP(kt)) &&
		alTruthy(xarHasAll(py, "d: Source", "class Source[S](Tagged[S], Protocol):", "make_fixed(10)")) &&
		alTruthy(xarHasAll(js, "Source_fixed.readVal(__d, k)", "d.readVal(k)", "d.tagId()")) &&
		alTruthy(xarHasAll(
			ts,
			"export interface SourceDyn",
			"export interface SeqDyn<Elem = unknown>",
			"d: SourceDyn",
			"d: SeqDyn<bigint>",
		)) &&
		alTruthy(xarHasAll(
			rs,
			"Box<dyn Source>",
			"Box::new(make_fixed(10)) as Box<dyn Source>",
			"Box<dyn Seq<Elem = i64>>",
			"fn read_val(&self, k: i64) -> i64",
		)) &&
		alTruthy(xarHasAll(
			go_,
			"type Source interface {",
			"type SeqDyn[Elem any] interface {",
			"Source(makeFixed(10))",
			"d.readVal(k)",
		)) &&
		alTruthy(xarHasAll(
			erl,
			"{dyn, atom(), any()}",
			"{dyn, source_fixed,",
			"{dyn, source_bias,",
			"al_dyn_source_read_val(",
		)) &&
		alTruthy(xarHasAll(
			cpp,
			"struct SourceDyn {",
			"std::shared_ptr<SourceDyn>",
			"make_source_dyn(",
			"d->read_val(k)",
			"std::shared_ptr<SeqDyn<int64_t>>",
		)) &&
		alTruthy(xarHasAll(
			sw,
			"protocol Source: Tagged {",
			"any Source",
			"as any Source",
			"any Seq<Int64>",
			"d.readVal(k)",
		)) &&
		alTruthy(xarHasAll(
			kt,
			"interface Source : Tagged {",
			"d: Source",
			"as Source",
			"d: Seq<Long>",
			"d.readVal(k)",
		)))
}

// Self-test: `dyn` existentials (unary, supertraits, defaults, assoc types) across all 10 targets + live execution.
// local
// !caps: (!io !fs !exec)
func xarT18bTestDynRun(td any) bool {
	src := xarT18bTestDynSrc()
	py := xarT15TestRender(src, "py")
	js := xarT15TestRender(src, "js")
	ts := xarT15TestRender(src, "ts")
	rs := xarT15TestRender(src, "rust")
	go_ := xarT15TestRender(src, "go")
	erl := xarT15TestRender(src, "erl")
	cpp := xarT15TestRender(src, "cpp")
	sw := xarT15TestRender(src, "swift")
	kt := xarT15TestRender(src, "kotlin")
	wantAll := "380|18"
	pyShim := alCat("make_fixed = Fixed; fixed_val = lambda x: x.val\n", "make_bias = Bias; bias_bias = lambda x: x.bias\n", "make_boxed = Boxed; boxed_n = lambda x: x.n\n", "print(f\"{run_dyn()}|{run_vec()}\")")
	jsShim := alCat("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n", "const makeBias=(bias)=>new Bias(bias), biasBias=x=>x.bias;\n", "const makeBoxed=(n)=>new Boxed(n), boxedN=x=>x.n;\n", "console.log(String(runDyn()) + '|' + String(runVec()));")
	tsShim := alCat("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n", "const makeBias=(bias:bigint):Bias=>({bias}), biasBias=(x:Bias)=>x.bias;\n", "const makeBoxed=(n:bigint):Boxed=>({n}), boxedN=(x:Boxed)=>x.n;\n", "console.log(String(runDyn()) + '|' + String(runVec()));")
	rsTail := alCat("fn fixed_val(x: Fixed) -> i64 { x.val }\n", "fn bias_bias(x: Bias) -> i64 { x.bias }\n", "fn boxed_n(x: Boxed) -> i64 { x.n }\n", "fn main() { println!(\"{}|{}\", run_dyn(), run_vec()); }\n")
	goWithAcc := alCat(go_, "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n", "func biasBias(x Bias) int64 { return x.Bias }\n", "func boxedN(x Boxed) int64 { return x.N }\n")
	cppTail := "#include <iostream>\nint main() { std::cout << run_dyn() << \"|\" << run_vec() << \"\\n\"; return 0; }\n"
	okPy := xarStRunPy(td, "t18b-dyn-py", py, pyShim, wantAll)
	okJs := xarStRunJs(td, "t18b-dyn-js", js, jsShim, wantAll)
	okTs := xarStRunTs(td, "t18b-dyn-ts", ts, tsShim, wantAll)
	okErl := xarStRunErl(td, "t18b-dyn-erl", erl, "{alien_mod:run_dyn(), alien_mod:run_vec()}", "{380,18}")
	okRs := xarT18bTestRunRust(td, "t18b_dyn_rs", rs, rsTail, wantAll)
	okGo := xarT15TestRunGo(
		td,
		"t18bdyn",
		goWithAcc,
		"fmt.Printf(\"%d|%d\\n\", runDyn(), runVec())",
		wantAll,
	)
	okCpp := xarStRunCppOne(td, "t18b_dyn_cpp", cpp, cppTail, wantAll)
	okTsc := xarT18bTestCheckTsc(td, "t18b_dyn", ts)
	okSk := xarT18bTestCheckSk(td, "t18b_dyn", src, sw, kt)
	txt := xarT18bTestDynTextOk(py, js, ts, rs, go_, erl, cpp, sw, kt)
	cmp := xarT18bTestCheckCompact(
		src,
		[]any{
			"(dyn (Source !fs))",
			"(pack-dyn (Source !fs)",
			"(dyn (Seq !io (= (Elem) i64)))",
			"(pack-dyn (Seq !io (= (Elem) i64))",
		},
		[]any{
			"(dyn (source !fs))",
			"(pack-dyn (source !fs)",
			"(dyn (seq !io (= (elem) i64)))",
			"(pack-dyn (seq !io (= (elem) i64))",
		},
	)
	ok := alAnd(
		okPy,
		func() any {
			return alAnd(
				okJs,
				func() any {
					return alAnd(
						okTs,
						func() any {
							return alAnd(
								okErl,
								func() any {
									return alAnd(
										okRs,
										func() any {
											return alAnd(
												okGo,
												func() any {
													return alAnd(
														okCpp,
														func() any {
															return alAnd(
																okTsc,
																func() any {
																	return alAnd(okSk, func() any { return alAnd(txt, func() any { return cmp }) })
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
		"t18b-dyn-existentials",
		ok,
		func() any {
			if alTruthy(ok) {
				return "dyn existentials (unary/supertraits/defaults/assoc types) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok"
			} else {
				return xarStMFlags(
					"py"(okPy),
					"js"(okJs),
					"ts"(okTs),
					"erl"(okErl),
					"rs"(okRs),
					"go"(okGo),
					"cpp"(okCpp),
					"tsc"(okTsc),
					"sk"(okSk),
					"txt"(txt),
					"cmp"(cmp),
				)
			}
		}(),
	)
}

// Assert that rendering `src` fails closed with an error containing `needle` for every language in `langs`.
// local
// !caps: !try
func xarT18bTestRaisesAll(src string, langs any, needle string) bool {
	if (langs == nil) {
		return true
	} else {
		ok, msg := xarT15TestTryRender(src, alHead(langs))
		if ((!alTruthy(ok)) && alTruthy(xarStrContainsP(msg, needle))) {
			return xarT18bTestRaisesAll(src, alTail(langs), needle)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Self-test: fail-closed diagnostics for non-object-safe traits, unbound assoc types, `!dyn`, and unlowerable `pack-dyn`.
// local
// !caps: (!io !try)
func xarT18bTestDiagRun() bool {
	all9 := []any{"py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"}
	o1Src := "(trait (Conv a b) (conv ((x a)) -> b))\n(def f ((d (dyn Conv))) -> i64 0)\n"
	o2Src := "(trait (BadRecv s) (m ((k i64) (x s)) -> i64))\n(def f ((d (dyn BadRecv))) -> i64 0)\n"
	o3Src := "(trait (Store s !e) (put-s ((x s) (k str)) -> s !e))\n(def f ((d (dyn (Store !io)))) -> i64 0)\n"
	assocSrc := "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f ((d (dyn Seq))) -> i64 0)\n"
	bdynSrc := "(trait (Src s !e) (rd ((x s)) -> i64 !e))\n(def f ((d (dyn (Src !dyn)))) -> i64 0)\n"
	unkPackSrc := "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f (x) -> (dyn (Seq (= (Elem) i64))) (pack-dyn (Seq (= (Elem) i64)) x))\n"
	pimplSrc := "(trait (Conv a b !e) (conv ((x a)) -> b !e))\n(impl (a b !e :where (Conv a b !e)) (Conv (list a) (list b) !e) (def conv ((x (list a))) -> (list b) !e x))\n"
	goDepSrc := "(struct (Wrap s) (inner s))\n(trait (Put s !e) (put-v ((x s) (k i64)) -> s !e))\n(impl (s !e :where (Put s !e)) (Put (Wrap s) !e) (def put-v ((x (Wrap s)) (k i64)) -> (Wrap s) !e x))\n"
	goPatternSrc := "(struct (Wrap s) (inner s))\n(trait (Read s !e) (rd ((x s)) -> i64 !e))\n(impl (s !e :where (Read s !e)) (Read (Wrap (list s)) !e) (def rd ((x (Wrap (list s)))) -> i64 !e 0))\n"
	okO1 := xarT18bTestRaisesAll(o1Src, all9, "not object safe")
	okO2 := xarT18bTestRaisesAll(o2Src, all9, "not object safe")
	okO3 := xarT18bTestRaisesAll(o3Src, all9, "not object safe")
	okO3Cmp := func() any {
		ok, _ := xarT15TestTryRender(o3Src, "compact")
		return ok
	}()
	okAssoc := xarT18bTestRaisesAll(assocSrc, all9, "must bind associated type")
	okBdyn := xarT18bTestRaisesAll(bdynSrc, all9, "!dyn is not a valid effect argument")
	okUnk := xarT18bTestRaisesAll(
		unkPackSrc,
		[]any{"py", "js", "ts", "go", "erl"},
		"requires a statically known receiver type",
	)
	okPimpl := xarT18bTestRaisesAll(pimplSrc, all9, "non-unary :where constraint")
	okGodep := alAnd(
		xarT18bTestRaisesAll(goDepSrc, []any{"go"}, "parameterized generic struct impl"),
		func() any {
			return xarT18bTestRaisesAll(goPatternSrc, []any{"go"}, "parameterized generic struct impl")
		},
	)
	ok := alAnd(
		okO1,
		func() any {
			return alAnd(
				okO2,
				func() any {
					return alAnd(
						okO3,
						func() any {
							return alAnd(
								okO3Cmp,
								func() any {
									return alAnd(
										okAssoc,
										func() any {
											return alAnd(
												okBdyn,
												func() any {
													return alAnd(okUnk, func() any { return alAnd(okPimpl, func() any { return okGodep }) })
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
		"t18b-diagnostics",
		ok,
		func() any {
			if alTruthy(ok) {
				return "object safety (O1/O2/O3, compact kept), unbound assoc, !dyn, untyped assoc pack-dyn, non-unary impl :where, and Go generic-struct Self-returning impl fail closed"
			} else {
				return xarStMFlags(
					"o1"(okO1),
					"o2"(okO2),
					"o3"(okO3),
					"o3-cmp"(okO3Cmp),
					"assoc"(okAssoc),
					"bdyn"(okBdyn),
					"unk"(okUnk),
					"pimpl"(okPimpl),
					"godep"(okGodep),
				)
			}
		}(),
	)
}

// Run all Wave-T18B renderer self-tests.
// !caps: (!io !fs !exec !try)
func xarT18bTestRun(td any) bool {
	ok1 := xarT18bTestEffRun(td)
	ok2 := xarT18bTestDynRun(td)
	ok3 := xarT18bTestDiagRun()
	return (alTruthy(ok1) && alTruthy(ok2) && alTruthy(ok3))
}

