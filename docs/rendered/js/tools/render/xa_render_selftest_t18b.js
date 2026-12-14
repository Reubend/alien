// [Alien pure view (js) | 14 fns, 0 structs | 8 effectful]
// effects: sys-exec=3
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}

/** Check that no internal T18B markers or leaked `BangE` effect-parameter tokens appear in rendered code. */
// local
/** @param {string} out @returns {boolean} */
function xarT18bTestCleanP(out) {
  return (
    (al_len(out) > 0n)
      ? xarStMHasNone(
        out,
        "__xar_t18b_dyn_pack",
        "__xar_t18b_dyn_call",
        ":alien-eff-params",
        ":alien-t18b-dyn",
        "BangE",
        "bang_e"
      )
      : null
  );
}

/** Compile and run a rendered Rust view with a custom `main` tail via `rustc` (`[SKIP]` when absent). */
// local
/** @param {string} stem @param {string} rs @param {string} tail_2 @param {string} want @caps (!io !fs !exec) @returns {boolean} */
function xarT18bTestRunRust(td, stem, rs, tail_2, want) {
  const rc = xarWhichCached("rustc", td);
  if (al_equal(rc, "")) {
    xarSkip("rustc", (stem + " rust run"), (td + "/x"));
    return true;
  } else {
    const src = xarPathJoin(td, (stem + ".rs"));
    const exe = xarPathJoin(td, (stem + "_bin"));
    const _w = writeFile(src, (rs + "\n" + tail_2 + "\n"));
    const cr = sysExec([rc, "--edition=2021", "-o", exe, src], "");
    xarSafeUnlink(src);
    if ((!(head(cr) === 0n))) {
      print(("  " + stem + " rustc: " + xarTrim(nth(2n, cr))));
      return null;
    } else {
      const rr = sysExec([exe], "");
      xarSafeUnlink(exe);
      if (((head(rr) === 0n) && al_equal(xarTrim(head(tail(rr))), want))) {
        return true;
      } else {
        print(("  " + stem + " rust run: got=" + xarTrim(head(tail(rr))) + " want=" + want));
        return null;
      }
    }
  }
}

/** Run optional `tsc --noEmit --strict` on rendered TypeScript, emitting `[SKIP]` when `tsc` is absent. */
// local
/** @param {string} stem @param {string} ts @caps (!io !fs !exec) @returns {boolean} */
function xarT18bTestCheckTsc(td, stem, ts) {
  const tsc = xarWhichCached("tsc", td);
  if (al_equal(tsc, "")) {
    xarSkip("tsc", (stem + " tsc --noEmit --strict"), (td + "/x"));
    return true;
  } else {
    const tp = xarPathJoin(td, (stem + "_strict.ts"));
    const _w = writeFile(tp, ts);
    const r = sysExec([tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp], "");
    xarSafeUnlink(tp);
    return al_bool((head(r) === 0n));
  }
}

/** Verify Swift and Kotlin balance, determinism, clean markers, needles, and optional compiler checks (`[SKIP]` if absent). */
// local
/** @param {string} stem @param {string} src @param {string} sw @param {string} kt @caps (!io !fs !exec) @returns {boolean} */
function xarT18bTestCheckSk(td, stem, src, sw, kt) {
  const sw2 = xarT15TestRender(src, "swift");
  const kt2 = xarT15TestRender(src, "kotlin");
  const swOk = (
    al_equal(sw, sw2)
      ? (al_truthy(xarStSkBalancedP(sw)) ? xarT15TestSwiftTool(td, stem, sw) : null)
      : null
  );
  const ktOk = (
    al_equal(kt, kt2)
      ? (al_truthy(xarStSkBalancedP(kt)) ? xarT15TestKotlinTool(td, stem, kt) : null)
      : null
  );
  return (al_truthy(swOk) ? ktOk : null);
}

/** Verify compact-src and compact-ast both preserve all expected syntax substrings and re-parse cleanly. */
// local
/** @param {string} src @returns {boolean} */
function xarT18bTestCheckCompact(src, srcNeedles, astNeedles) {
  const csrc = xarT15TestRender(src, "compact-src");
  const cast = xarT15TestRender(src, "compact-ast");
  const p1 = xarParseLisp(csrc);
  const p2 = xarParseLisp(cast);
  return (
    (!(head(p1) === null))
      ? (
        (!(head(p2) === null))
          ? (al_truthy(xarT15TestHasList(csrc, srcNeedles)) ? xarT15TestHasList(cast, astNeedles) : null)
          : null
      )
      : null
  );
}

/** Executable effect-polymorphic trait fixture covering pure, `!io`, `(!io !fs)`, parameterized `:where`, and default methods. */
// local
/** @returns {string} */
function xarT18bTestEffSrc() {
  return ("(struct Fixed (val i64))\n" + "(struct Adder (bias i64))\n" + "(struct Mult (fac i64))\n" + "(struct (Wrap s) (inner s))\n" + "(trait (Store s !e)\n" + "  (store-get ((x s) (k i64)) -> i64 !e)\n" + "  (def store-twice ((x s) (k i64)) -> i64 !e (+ (store-get x k) (store-get x k))))\n" + "(impl (Store Fixed)\n" + "  (def store-get ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n" + "(impl (Store Adder !io)\n" + "  (def store-get ((x Adder) (k i64)) -> i64 !io (+ (Adder-bias x) k)))\n" + "(impl (Store Mult (!io !fs))\n" + "  (def store-get ((x Mult) (k i64)) -> i64 (!io !fs) (* (Mult-fac x) k)))\n" + "(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)\n" + "  (def store-get ((x (Wrap s)) (k i64)) -> i64 !e (+ (store-get (Wrap-inner x) k) 2)))\n" + "(def (lookup a !e :where (Store a !e)) ((st a) (k i64)) -> i64 !e (store-get st k))\n" + "(def run-concrete ((k i64)) -> i64 (!io !fs)\n" + "  (+ (lookup (make-Fixed 7) k)\n" + "     (lookup (make-Adder 10) k)\n" + "     (lookup (make-Mult 4) k)\n" + "     (store-twice (make-Fixed 5) k)))\n" + "(def run-eff () -> i64 (!io !fs)\n" + "  (+ (run-concrete 3)\n" + "     (lookup (make-Wrap (make-Adder 10)) 3)))\n");
}

/** Check rendered text across all 9 code views for effect-polymorphic traits. */
// local
/** @param {string} py @param {string} js @param {string} ts @param {string} rs @param {string} go @param {string} erl @param {string} cpp @param {string} sw @param {string} kt @returns {boolean} */
function xarT18bTestEffTextOk(py, js, ts, rs, go, erl, cpp, sw, kt) {
  return (
    al_truthy(xarT18bTestCleanP(py))
      ? (
        al_truthy(xarT18bTestCleanP(js))
          ? (
            al_truthy(xarT18bTestCleanP(ts))
              ? (
                al_truthy(xarT18bTestCleanP(rs))
                  ? (
                    al_truthy(xarT18bTestCleanP(go))
                      ? (
                        al_truthy(xarT18bTestCleanP(erl))
                          ? (
                            al_truthy(xarT18bTestCleanP(cpp))
                              ? (
                                al_truthy(xarT18bTestCleanP(sw))
                                  ? (
                                    al_truthy(xarT18bTestCleanP(kt))
                                      ? (
                                        al_truthy(xarHasAll(
                                          py,
                                          "# Effects: !e",
                                          "class Store[S](Protocol):",
                                          "def lookup[A: Store](st: A, k: int) -> int:"
                                        ))
                                          ? (
                                            al_truthy(xarHasAll(js, "Object.freeze({", "function lookup(st, k)"))
                                              ? (
                                                al_truthy(xarHasAll(
                                                  ts,
                                                  "export interface Store<S = unknown>",
                                                  "export function lookup<A extends Store>(st: A, k: bigint): bigint"
                                                ))
                                                  ? (
                                                    al_truthy(xarHasAll(
                                                      rs,
                                                      "pub trait Store {",
                                                      "impl Store for Fixed",
                                                      "impl<S: Store + Clone> Store for Wrap<S>",
                                                      "pub fn lookup<A: Store + Clone>"
                                                    ))
                                                      ? (
                                                        al_truthy(xarHasAll(go, "type Store[S any] interface {", "func lookup[A any](st A, k int64) int64"))
                                                          ? (
                                                            al_truthy(xarHasAll(erl, "% Effects: !e", "% -callback store_get(", "lookup(St, K) ->"))
                                                              ? (
                                                                al_truthy(xarHasAll(cpp, "concept Store =", "template <Store A>", "int64_t lookup(A st, int64_t k)"))
                                                                  ? (
                                                                    al_truthy(xarHasAll(sw, "// Effects: !e", "protocol Store {", "func lookup<A>(_ st: A, _ k: Int64) -> Int64"))
                                                                      ? xarHasAll(kt, "// Effects: !e", "interface Store<S> {", "fun <A> lookup(st: A, k: Long): Long")
                                                                      : null
                                                                  )
                                                                  : null
                                                              )
                                                              : null
                                                          )
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Self-test: effect-polymorphic traits across all 10 targets with live py/js/ts/erl/go/cpp/rust execution. */
// local
/** @caps (!io !fs !exec) @returns {boolean} */
function xarT18bTestEffRun(td) {
  const src = xarT18bTestEffSrc();
  const py = xarT15TestRender(src, "py");
  const js = xarT15TestRender(src, "js");
  const ts = xarT15TestRender(src, "ts");
  const rs = xarT15TestRender(src, "rust");
  const go = xarT15TestRender(src, "go");
  const erl = xarT15TestRender(src, "erl");
  const cpp = xarT15TestRender(src, "cpp");
  const sw = xarT15TestRender(src, "swift");
  const kt = xarT15TestRender(src, "kotlin");
  const want = "57";
  const pyShim = ("make_fixed = Fixed; fixed_val = lambda x: x.val\n" + "make_adder = Adder; adder_bias = lambda x: x.bias\n" + "make_mult = Mult; mult_fac = lambda x: x.fac\n" + "make_wrap = Wrap; wrap_inner = lambda x: x.inner\n" + "print(run_eff())");
  const jsShim = ("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n" + "const makeAdder=(bias)=>new Adder(bias), adderBias=x=>x.bias;\n" + "const makeMult=(fac)=>new Mult(fac), multFac=x=>x.fac;\n" + "const makeWrap=(inner)=>new Wrap(inner), wrapInner=x=>x.inner;\n" + "console.log(String(runEff()));");
  const tsShim = ("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n" + "const makeAdder=(bias:bigint):Adder=>({bias}), adderBias=(x:Adder)=>x.bias;\n" + "const makeMult=(fac:bigint):Mult=>({fac}), multFac=(x:Mult)=>x.fac;\n" + "const makeWrap=<S>(inner:S):Wrap<S>=>({inner}), wrapInner=<S>(x:Wrap<S>)=>x.inner;\n" + "console.log(String(runEff()));");
  const rsTail = ("impl Clone for Fixed { fn clone(&self) -> Self { Fixed { val: self.val } } }\n" + "impl Clone for Adder { fn clone(&self) -> Self { Adder { bias: self.bias } } }\n" + "impl Clone for Mult { fn clone(&self) -> Self { Mult { fac: self.fac } } }\n" + "impl<S: Clone> Clone for Wrap<S> { fn clone(&self) -> Self { Wrap { inner: self.inner.clone() } } }\n" + "fn fixed_val(x: Fixed) -> i64 { x.val }\n" + "fn adder_bias(x: Adder) -> i64 { x.bias }\n" + "fn mult_fac(x: Mult) -> i64 { x.fac }\n" + "fn wrap_inner<S>(x: Wrap<S>) -> S { x.inner }\n" + "fn main() { println!(\"{}\", run_eff()); }\n");
  const goWithAcc = (go + "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n" + "func adderBias(x Adder) int64 { return x.Bias }\n" + "func multFac(x Mult) int64 { return x.Fac }\n" + "func wrapInner[S any](x Wrap[S]) S { return x.Inner }\n");
  const cppTail = "#include <iostream>\nint main() { std::cout << run_eff() << \"\\n\"; return 0; }\n";
  const okPy = xarStRunPy(td, "t18b-eff-py", py, pyShim, want);
  const okJs = xarStRunJs(td, "t18b-eff-js", js, jsShim, want);
  const okTs = xarStRunTs(td, "t18b-eff-ts", ts, tsShim, want);
  const okErl = xarStRunErl(td, "t18b-eff-erl", erl, "alien_mod:run_eff()", want);
  const okRs = xarT18bTestRunRust(td, "t18b_eff_rs", rs, rsTail, want);
  const okGo = xarT15TestRunGo(td, "t18beff", goWithAcc, "fmt.Println(runEff())", want);
  const okCpp = xarStRunCppOne(td, "t18b_eff_cpp", cpp, cppTail, want);
  const okTsc = xarT18bTestCheckTsc(td, "t18b_eff", ts);
  const okSk = xarT18bTestCheckSk(td, "t18b_eff", src, sw, kt);
  const txt = xarT18bTestEffTextOk(py, js, ts, rs, go, erl, cpp, sw, kt);
  const cmp = xarT18bTestCheckCompact(src, [
    "(trait (Store s !e)",
    "(impl (Store Adder !io)",
    "(impl (Store Mult (!io !fs))",
    "(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)",
    "(def (lookup a !e :where (Store a !e))"
  ], [
    "(trait (store s !e)",
    "(impl (store adder !io)",
    "(impl (store mult (!io !fs))",
    "(impl (s !e :where (store s !e)) (store (wrap s) !e)",
    "(def (lookup a !e :where (store a !e))"
  ]);
  const ok = (
    al_truthy(okPy)
      ? (
        al_truthy(okJs)
          ? (
            al_truthy(okTs)
              ? (
                al_truthy(okErl)
                  ? (
                    al_truthy(okRs)
                      ? (
                        al_truthy(okGo)
                          ? (
                            al_truthy(okCpp)
                              ? (al_truthy(okTsc) ? (al_truthy(okSk) ? (al_truthy(txt) ? cmp : null) : null) : null)
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  return xarStReport(
    "t18b-eff-traits",
    ok,
    (
      al_truthy(ok)
        ? "effect-polymorphic traits (pure/!io/(!io !fs)/param :where/defaults) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok"
        : xarStMFlags(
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
          "cmp"(cmp)
        )
    )
  );
}

/** Executable `dyn` fixture covering unary effect-polymorphic `dyn`, supertraits, defaults, and assoc types. */
// local
/** @returns {string} */
function xarT18bTestDynSrc() {
  return ("(struct Fixed (val i64))\n" + "(struct Bias (bias i64))\n" + "(struct Boxed (n i64))\n" + "(trait (Tagged s)\n" + "  (tag-id ((x s)) -> i64))\n" + "(trait (Source s !e) :super (Tagged s)\n" + "  (read-val ((x s) (k i64)) -> i64 !e)\n" + "  (def read-plus1 ((x s) (k i64)) -> i64 !e (+ (read-val x k) 1)))\n" + "(impl (Tagged Fixed) (def tag-id ((x Fixed)) -> i64 100))\n" + "(impl (Tagged Bias) (def tag-id ((x Bias)) -> i64 200))\n" + "(impl (Source Fixed) (def read-val ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n" + "(impl (Source Bias !fs) (def read-val ((x Bias) (k i64)) -> i64 !fs (+ (Bias-bias x) k)))\n" + "(def call-one ((d (dyn (Source !fs))) (k i64)) -> i64 !fs\n" + "  (+ (tag-id d) (read-val d k) (read-plus1 d k)))\n" + "(def sum-two ((a (dyn (Source !fs))) (b (dyn (Source !fs))) (k i64)) -> i64 !fs\n" + "  (+ (call-one a k) (call-one b k)))\n" + "(def sum-vec ((xs (vec (dyn (Source !fs)))) (k i64)) -> i64 !fs\n" + "  (+ (read-val (vec-ref xs 0) k) (read-val (vec-ref xs 1) k)))\n" + "(def run-vec () -> i64 !fs\n" + "  (sum-vec (vec (pack-dyn (Source !fs) (make-Fixed 10))\n" + "                (pack-dyn (Source !fs) (make-Bias 5))) 3))\n" + "(trait (Seq s !e)\n" + "  (:type Elem)\n" + "  (seq-head ((x s)) -> (Elem s) !e))\n" + "(impl (Seq Boxed !io)\n" + "  (:type Elem i64)\n" + "  (def seq-head ((x Boxed)) -> i64 !io (Boxed-n x)))\n" + "(def get-head ((d (dyn (Seq !io (= (Elem) i64))))) -> i64 !io (seq-head d))\n" + "(def run-dyn () -> i64 (!io !fs)\n" + "  (+ (sum-two (pack-dyn (Source !fs) (make-Fixed 10))\n" + "              (pack-dyn (Source !fs) (make-Bias 5)) 3)\n" + "     (get-head (pack-dyn (Seq !io (= (Elem) i64)) (make-Boxed 42)))))\n");
}

/** Check Section 10.2 spellings across all 9 non-compact views for `dyn` and `pack-dyn`. */
// local
/** @param {string} py @param {string} js @param {string} ts @param {string} rs @param {string} go @param {string} erl @param {string} cpp @param {string} sw @param {string} kt @returns {boolean} */
function xarT18bTestDynTextOk(py, js, ts, rs, go, erl, cpp, sw, kt) {
  return (
    al_truthy(xarT18bTestCleanP(py))
      ? (
        al_truthy(xarT18bTestCleanP(js))
          ? (
            al_truthy(xarT18bTestCleanP(ts))
              ? (
                al_truthy(xarT18bTestCleanP(rs))
                  ? (
                    al_truthy(xarT18bTestCleanP(go))
                      ? (
                        al_truthy(xarT18bTestCleanP(erl))
                          ? (
                            al_truthy(xarT18bTestCleanP(cpp))
                              ? (
                                al_truthy(xarT18bTestCleanP(sw))
                                  ? (
                                    al_truthy(xarT18bTestCleanP(kt))
                                      ? (
                                        al_truthy(xarHasAll(py, "d: Source", "class Source[S](Tagged[S], Protocol):", "make_fixed(10)"))
                                          ? (
                                            al_truthy(xarHasAll(js, "Source_fixed.readVal(__d, k)", "d.readVal(k)", "d.tagId()"))
                                              ? (
                                                al_truthy(xarHasAll(
                                                  ts,
                                                  "export interface SourceDyn",
                                                  "export interface SeqDyn<Elem = unknown>",
                                                  "d: SourceDyn",
                                                  "d: SeqDyn<bigint>"
                                                ))
                                                  ? (
                                                    al_truthy(xarHasAll(
                                                      rs,
                                                      "Box<dyn Source>",
                                                      "Box::new(make_fixed(10)) as Box<dyn Source>",
                                                      "Box<dyn Seq<Elem = i64>>",
                                                      "fn read_val(&self, k: i64) -> i64"
                                                    ))
                                                      ? (
                                                        al_truthy(xarHasAll(
                                                          go,
                                                          "type Source interface {",
                                                          "type SeqDyn[Elem any] interface {",
                                                          "Source(makeFixed(10))",
                                                          "d.readVal(k)"
                                                        ))
                                                          ? (
                                                            al_truthy(xarHasAll(
                                                              erl,
                                                              "{dyn, atom(), any()}",
                                                              "{dyn, source_fixed,",
                                                              "{dyn, source_bias,",
                                                              "al_dyn_source_read_val("
                                                            ))
                                                              ? (
                                                                al_truthy(xarHasAll(
                                                                  cpp,
                                                                  "struct SourceDyn {",
                                                                  "std::shared_ptr<SourceDyn>",
                                                                  "make_source_dyn(",
                                                                  "d->read_val(k)",
                                                                  "std::shared_ptr<SeqDyn<int64_t>>"
                                                                ))
                                                                  ? (
                                                                    al_truthy(xarHasAll(
                                                                      sw,
                                                                      "protocol Source: Tagged {",
                                                                      "any Source",
                                                                      "as any Source",
                                                                      "any Seq<Int64>",
                                                                      "d.readVal(k)"
                                                                    ))
                                                                      ? xarHasAll(
                                                                        kt,
                                                                        "interface Source : Tagged {",
                                                                        "d: Source",
                                                                        "as Source",
                                                                        "d: Seq<Long>",
                                                                        "d.readVal(k)"
                                                                      )
                                                                      : null
                                                                  )
                                                                  : null
                                                              )
                                                              : null
                                                          )
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Self-test: `dyn` existentials (unary, supertraits, defaults, assoc types) across all 10 targets + live execution. */
// local
/** @caps (!io !fs !exec) @returns {boolean} */
function xarT18bTestDynRun(td) {
  const src = xarT18bTestDynSrc();
  const py = xarT15TestRender(src, "py");
  const js = xarT15TestRender(src, "js");
  const ts = xarT15TestRender(src, "ts");
  const rs = xarT15TestRender(src, "rust");
  const go = xarT15TestRender(src, "go");
  const erl = xarT15TestRender(src, "erl");
  const cpp = xarT15TestRender(src, "cpp");
  const sw = xarT15TestRender(src, "swift");
  const kt = xarT15TestRender(src, "kotlin");
  const wantAll = "380|18";
  const pyShim = ("make_fixed = Fixed; fixed_val = lambda x: x.val\n" + "make_bias = Bias; bias_bias = lambda x: x.bias\n" + "make_boxed = Boxed; boxed_n = lambda x: x.n\n" + "print(f\"{run_dyn()}|{run_vec()}\")");
  const jsShim = ("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n" + "const makeBias=(bias)=>new Bias(bias), biasBias=x=>x.bias;\n" + "const makeBoxed=(n)=>new Boxed(n), boxedN=x=>x.n;\n" + "console.log(String(runDyn()) + '|' + String(runVec()));");
  const tsShim = ("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n" + "const makeBias=(bias:bigint):Bias=>({bias}), biasBias=(x:Bias)=>x.bias;\n" + "const makeBoxed=(n:bigint):Boxed=>({n}), boxedN=(x:Boxed)=>x.n;\n" + "console.log(String(runDyn()) + '|' + String(runVec()));");
  const rsTail = ("fn fixed_val(x: Fixed) -> i64 { x.val }\n" + "fn bias_bias(x: Bias) -> i64 { x.bias }\n" + "fn boxed_n(x: Boxed) -> i64 { x.n }\n" + "fn main() { println!(\"{}|{}\", run_dyn(), run_vec()); }\n");
  const goWithAcc = (go + "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n" + "func biasBias(x Bias) int64 { return x.Bias }\n" + "func boxedN(x Boxed) int64 { return x.N }\n");
  const cppTail = "#include <iostream>\nint main() { std::cout << run_dyn() << \"|\" << run_vec() << \"\\n\"; return 0; }\n";
  const okPy = xarStRunPy(td, "t18b-dyn-py", py, pyShim, wantAll);
  const okJs = xarStRunJs(td, "t18b-dyn-js", js, jsShim, wantAll);
  const okTs = xarStRunTs(td, "t18b-dyn-ts", ts, tsShim, wantAll);
  const okErl = xarStRunErl(td, "t18b-dyn-erl", erl, "{alien_mod:run_dyn(), alien_mod:run_vec()}", "{380,18}");
  const okRs = xarT18bTestRunRust(td, "t18b_dyn_rs", rs, rsTail, wantAll);
  const okGo = xarT15TestRunGo(td, "t18bdyn", goWithAcc, "fmt.Printf(\"%d|%d\\n\", runDyn(), runVec())", wantAll);
  const okCpp = xarStRunCppOne(td, "t18b_dyn_cpp", cpp, cppTail, wantAll);
  const okTsc = xarT18bTestCheckTsc(td, "t18b_dyn", ts);
  const okSk = xarT18bTestCheckSk(td, "t18b_dyn", src, sw, kt);
  const txt = xarT18bTestDynTextOk(py, js, ts, rs, go, erl, cpp, sw, kt);
  const cmp = xarT18bTestCheckCompact(src, [
    "(dyn (Source !fs))",
    "(pack-dyn (Source !fs)",
    "(dyn (Seq !io (= (Elem) i64)))",
    "(pack-dyn (Seq !io (= (Elem) i64))"
  ], [
    "(dyn (source !fs))",
    "(pack-dyn (source !fs)",
    "(dyn (seq !io (= (elem) i64)))",
    "(pack-dyn (seq !io (= (elem) i64))"
  ]);
  const ok = (
    al_truthy(okPy)
      ? (
        al_truthy(okJs)
          ? (
            al_truthy(okTs)
              ? (
                al_truthy(okErl)
                  ? (
                    al_truthy(okRs)
                      ? (
                        al_truthy(okGo)
                          ? (
                            al_truthy(okCpp)
                              ? (al_truthy(okTsc) ? (al_truthy(okSk) ? (al_truthy(txt) ? cmp : null) : null) : null)
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  return xarStReport(
    "t18b-dyn-existentials",
    ok,
    (
      al_truthy(ok)
        ? "dyn existentials (unary/supertraits/defaults/assoc types) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok"
        : xarStMFlags(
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
          "cmp"(cmp)
        )
    )
  );
}

/** Assert that rendering `src` fails closed with an error containing `needle` for every language in `langs`. */
// local
/** @param {string} src @param {string} needle @caps !try @returns {boolean} */
function xarT18bTestRaisesAll(src, langs, needle) {
  if ((langs === null)) {
    return true;
  } else {
    const [ok, msg] = xarT15TestTryRender(src, head(langs));
    if (((!al_truthy(ok)) && al_truthy(xarStrContainsP(msg, needle)))) {
      return xarT18bTestRaisesAll(src, tail(langs), needle);
    } else {
      return null;
    }
  }
}

/** Self-test: fail-closed diagnostics for non-object-safe traits, unbound assoc types, `!dyn`, and unlowerable `pack-dyn`. */
// local
/** @caps (!io !try) @returns {boolean} */
function xarT18bTestDiagRun() {
  const all9 = ["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"];
  const o1Src = "(trait (Conv a b) (conv ((x a)) -> b))\n(def f ((d (dyn Conv))) -> i64 0)\n";
  const o2Src = "(trait (BadRecv s) (m ((k i64) (x s)) -> i64))\n(def f ((d (dyn BadRecv))) -> i64 0)\n";
  const o3Src = "(trait (Store s !e) (put-s ((x s) (k str)) -> s !e))\n(def f ((d (dyn (Store !io)))) -> i64 0)\n";
  const assocSrc = "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f ((d (dyn Seq))) -> i64 0)\n";
  const bdynSrc = "(trait (Src s !e) (rd ((x s)) -> i64 !e))\n(def f ((d (dyn (Src !dyn)))) -> i64 0)\n";
  const unkPackSrc = "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f (x) -> (dyn (Seq (= (Elem) i64))) (pack-dyn (Seq (= (Elem) i64)) x))\n";
  const pimplSrc = "(trait (Conv a b !e) (conv ((x a)) -> b !e))\n(impl (a b !e :where (Conv a b !e)) (Conv (list a) (list b) !e) (def conv ((x (list a))) -> (list b) !e x))\n";
  const goDepSrc = "(struct (Wrap s) (inner s))\n(trait (Put s !e) (put-v ((x s) (k i64)) -> s !e))\n(impl (s !e :where (Put s !e)) (Put (Wrap s) !e) (def put-v ((x (Wrap s)) (k i64)) -> (Wrap s) !e x))\n";
  const goPatternSrc = "(struct (Wrap s) (inner s))\n(trait (Read s !e) (rd ((x s)) -> i64 !e))\n(impl (s !e :where (Read s !e)) (Read (Wrap (list s)) !e) (def rd ((x (Wrap (list s)))) -> i64 !e 0))\n";
  const okO1 = xarT18bTestRaisesAll(o1Src, all9, "not object safe");
  const okO2 = xarT18bTestRaisesAll(o2Src, all9, "not object safe");
  const okO3 = xarT18bTestRaisesAll(o3Src, all9, "not object safe");
  const okO3Cmp = (() => {
    const [ok, _o] = xarT15TestTryRender(o3Src, "compact");
    return ok;
  })();
  const okAssoc = xarT18bTestRaisesAll(assocSrc, all9, "must bind associated type");
  const okBdyn = xarT18bTestRaisesAll(bdynSrc, all9, "!dyn is not a valid effect argument");
  const okUnk = xarT18bTestRaisesAll(unkPackSrc, ["py", "js", "ts", "go", "erl"], "requires a statically known receiver type");
  const okPimpl = xarT18bTestRaisesAll(pimplSrc, all9, "non-unary :where constraint");
  const okGodep = (
    al_truthy(xarT18bTestRaisesAll(goDepSrc, ["go"], "parameterized generic struct impl"))
      ? xarT18bTestRaisesAll(goPatternSrc, ["go"], "parameterized generic struct impl")
      : null
  );
  const ok = (
    al_truthy(okO1)
      ? (
        al_truthy(okO2)
          ? (
            al_truthy(okO3)
              ? (
                al_truthy(okO3Cmp)
                  ? (
                    al_truthy(okAssoc)
                      ? (al_truthy(okBdyn) ? (al_truthy(okUnk) ? (al_truthy(okPimpl) ? okGodep : null) : null) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  return xarStReport(
    "t18b-diagnostics",
    ok,
    (
      al_truthy(ok)
        ? "object safety (O1/O2/O3, compact kept), unbound assoc, !dyn, untyped assoc pack-dyn, non-unary impl :where, and Go generic-struct Self-returning impl fail closed"
        : xarStMFlags(
          "o1"(okO1),
          "o2"(okO2),
          "o3"(okO3),
          "o3-cmp"(okO3Cmp),
          "assoc"(okAssoc),
          "bdyn"(okBdyn),
          "unk"(okUnk),
          "pimpl"(okPimpl),
          "godep"(okGodep)
        )
    )
  );
}

/** Run all Wave-T18B renderer self-tests. */
/** @caps (!io !fs !exec !try) @returns {boolean} */
function xarT18bTestRun(td) {
  const ok1 = xarT18bTestEffRun(td);
  const ok2 = xarT18bTestDynRun(td);
  const ok3 = xarT18bTestDiagRun();
  return (al_truthy(ok1) ? (al_truthy(ok2) ? ok3 : null) : null);
}

