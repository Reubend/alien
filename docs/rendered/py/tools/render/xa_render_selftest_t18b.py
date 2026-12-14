# [Alien pure view (python) | 14 fns, 0 structs | 8 effectful]
# effects: sys-exec=3
from __future__ import annotations
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))

# Check that no internal T18B markers or leaked `BangE` effect-parameter tokens appear in rendered code.
# local
def xar_t18b_test_clean_p(out: str) -> bool:
    return (
        xar_st_m_has_none(
            out,
            "__xar_t18b_dyn_pack",
            "__xar_t18b_dyn_call",
            ":alien-eff-params",
            ":alien-t18b-dyn",
            "BangE",
            "bang_e"
        )
        if (al_len(out) > 0)
        else None
    )

# Compile and run a rendered Rust view with a custom `main` tail via `rustc` (`[SKIP]` when absent).
# local
# !caps: (!io !fs !exec)
def xar_t18b_test_run_rust(td, stem: str, rs: str, tail_2: str, want: str) -> bool:
    rc = xar_which_cached("rustc", td)
    if al_equal(rc, ""):
        xar_skip("rustc", (stem + " rust run"), (td + "/x"))
        return True
    else:
        src = xar_path_join(td, (stem + ".rs"))
        exe = xar_path_join(td, (stem + "_bin"))
        _w = write_file(src, (rs + "\n" + tail_2 + "\n"))
        cr = sys_exec([rc, "--edition=2021", "-o", exe, src], "")
        xar_safe_unlink(src)
        if (not al_num_eq(head(cr), 0)):
            print(("  " + stem + " rustc: " + xar_trim(nth(2, cr))))
            return None
        else:
            rr = sys_exec([exe], "")
            xar_safe_unlink(exe)
            if (al_num_eq(head(rr), 0) and al_equal(xar_trim(head(tail(rr))), want)):
                return True
            else:
                print(("  " + stem + " rust run: got=" + xar_trim(head(tail(rr))) + " want=" + want))
                return None

# Run optional `tsc --noEmit --strict` on rendered TypeScript, emitting `[SKIP]` when `tsc` is absent.
# local
# !caps: (!io !fs !exec)
def xar_t18b_test_check_tsc(td, stem: str, ts: str) -> bool:
    tsc = xar_which_cached("tsc", td)
    if al_equal(tsc, ""):
        xar_skip("tsc", (stem + " tsc --noEmit --strict"), (td + "/x"))
        return True
    else:
        tp = xar_path_join(td, (stem + "_strict.ts"))
        _w = write_file(tp, ts)
        r = sys_exec([tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", tp], "")
        xar_safe_unlink(tp)
        return al_bool(al_num_eq(head(r), 0))

# Verify Swift and Kotlin balance, determinism, clean markers, needles, and optional compiler checks (`[SKIP]` if absent).
# local
# !caps: (!io !fs !exec)
def xar_t18b_test_check_sk(td, stem: str, src: str, sw: str, kt: str) -> bool:
    sw2 = xar_t15_test_render(src, "swift")
    kt2 = xar_t15_test_render(src, "kotlin")
    sw_ok = (
        (xar_t15_test_swift_tool(td, stem, sw) if al_truthy(xar_st_sk_balanced_p(sw)) else None)
        if al_equal(sw, sw2)
        else None
    )
    kt_ok = (
        (xar_t15_test_kotlin_tool(td, stem, kt) if al_truthy(xar_st_sk_balanced_p(kt)) else None)
        if al_equal(kt, kt2)
        else None
    )
    return (kt_ok if al_truthy(sw_ok) else None)

# Verify compact-src and compact-ast both preserve all expected syntax substrings and re-parse cleanly.
# local
def xar_t18b_test_check_compact(src: str, src_needles, ast_needles) -> bool:
    csrc = xar_t15_test_render(src, "compact-src")
    cast = xar_t15_test_render(src, "compact-ast")
    p1 = xar_parse_lisp(csrc)
    p2 = xar_parse_lisp(cast)
    return (
        (
            (
                xar_t15_test_has_list(cast, ast_needles)
                if al_truthy(xar_t15_test_has_list(csrc, src_needles))
                else None
            )
            if (not (head(p2) is None))
            else None
        )
        if (not (head(p1) is None))
        else None
    )

# Executable effect-polymorphic trait fixture covering pure, `!io`, `(!io !fs)`, parameterized `:where`, and default methods.
# local
def xar_t18b_test_eff_src() -> str:
    return ("(struct Fixed (val i64))\n" + "(struct Adder (bias i64))\n" + "(struct Mult (fac i64))\n" + "(struct (Wrap s) (inner s))\n" + "(trait (Store s !e)\n" + "  (store-get ((x s) (k i64)) -> i64 !e)\n" + "  (def store-twice ((x s) (k i64)) -> i64 !e (+ (store-get x k) (store-get x k))))\n" + "(impl (Store Fixed)\n" + "  (def store-get ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n" + "(impl (Store Adder !io)\n" + "  (def store-get ((x Adder) (k i64)) -> i64 !io (+ (Adder-bias x) k)))\n" + "(impl (Store Mult (!io !fs))\n" + "  (def store-get ((x Mult) (k i64)) -> i64 (!io !fs) (* (Mult-fac x) k)))\n" + "(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)\n" + "  (def store-get ((x (Wrap s)) (k i64)) -> i64 !e (+ (store-get (Wrap-inner x) k) 2)))\n" + "(def (lookup a !e :where (Store a !e)) ((st a) (k i64)) -> i64 !e (store-get st k))\n" + "(def run-concrete ((k i64)) -> i64 (!io !fs)\n" + "  (+ (lookup (make-Fixed 7) k)\n" + "     (lookup (make-Adder 10) k)\n" + "     (lookup (make-Mult 4) k)\n" + "     (store-twice (make-Fixed 5) k)))\n" + "(def run-eff () -> i64 (!io !fs)\n" + "  (+ (run-concrete 3)\n" + "     (lookup (make-Wrap (make-Adder 10)) 3)))\n")

# Check rendered text across all 9 code views for effect-polymorphic traits.
# local
def xar_t18b_test_eff_text_ok(py: str, js: str, ts: str, rs: str, go: str, erl: str, cpp: str, sw: str, kt: str) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        xar_has_all(kt, "// Effects: !e", "interface Store<S> {", "fun <A> lookup(st: A, k: Long): Long")
                                                                        if al_truthy(xar_has_all(
                                                                            sw,
                                                                            "// Effects: !e",
                                                                            "protocol Store {",
                                                                            "func lookup<A>(_ st: A, _ k: Int64) -> Int64"
                                                                        ))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xar_has_all(cpp, "concept Store =", "template <Store A>", "int64_t lookup(A st, int64_t k)"))
                                                                    else None
                                                                )
                                                                if al_truthy(xar_has_all(erl, "% Effects: !e", "% -callback store_get(", "lookup(St, K) ->"))
                                                                else None
                                                            )
                                                            if al_truthy(xar_has_all(go, "type Store[S any] interface {", "func lookup[A any](st A, k int64) int64"))
                                                            else None
                                                        )
                                                        if al_truthy(xar_has_all(
                                                            rs,
                                                            "pub trait Store {",
                                                            "impl Store for Fixed",
                                                            "impl<S: Store + Clone> Store for Wrap<S>",
                                                            "pub fn lookup<A: Store + Clone>"
                                                        ))
                                                        else None
                                                    )
                                                    if al_truthy(xar_has_all(
                                                        ts,
                                                        "export interface Store<S = unknown>",
                                                        "export function lookup<A extends Store>(st: A, k: bigint): bigint"
                                                    ))
                                                    else None
                                                )
                                                if al_truthy(xar_has_all(js, "Object.freeze({", "function lookup(st, k)"))
                                                else None
                                            )
                                            if al_truthy(xar_has_all(
                                                py,
                                                "# Effects: !e",
                                                "class Store[S](Protocol):",
                                                "def lookup[A: Store](st: A, k: int) -> int:"
                                            ))
                                            else None
                                        )
                                        if al_truthy(xar_t18b_test_clean_p(kt))
                                        else None
                                    )
                                    if al_truthy(xar_t18b_test_clean_p(sw))
                                    else None
                                )
                                if al_truthy(xar_t18b_test_clean_p(cpp))
                                else None
                            )
                            if al_truthy(xar_t18b_test_clean_p(erl))
                            else None
                        )
                        if al_truthy(xar_t18b_test_clean_p(go))
                        else None
                    )
                    if al_truthy(xar_t18b_test_clean_p(rs))
                    else None
                )
                if al_truthy(xar_t18b_test_clean_p(ts))
                else None
            )
            if al_truthy(xar_t18b_test_clean_p(js))
            else None
        )
        if al_truthy(xar_t18b_test_clean_p(py))
        else None
    )

# Self-test: effect-polymorphic traits across all 10 targets with live py/js/ts/erl/go/cpp/rust execution.
# local
# !caps: (!io !fs !exec)
def xar_t18b_test_eff_run(td) -> bool:
    src = xar_t18b_test_eff_src()
    py = xar_t15_test_render(src, "py")
    js = xar_t15_test_render(src, "js")
    ts = xar_t15_test_render(src, "ts")
    rs = xar_t15_test_render(src, "rust")
    go = xar_t15_test_render(src, "go")
    erl = xar_t15_test_render(src, "erl")
    cpp = xar_t15_test_render(src, "cpp")
    sw = xar_t15_test_render(src, "swift")
    kt = xar_t15_test_render(src, "kotlin")
    want = "57"
    py_shim = ("make_fixed = Fixed; fixed_val = lambda x: x.val\n" + "make_adder = Adder; adder_bias = lambda x: x.bias\n" + "make_mult = Mult; mult_fac = lambda x: x.fac\n" + "make_wrap = Wrap; wrap_inner = lambda x: x.inner\n" + "print(run_eff())")
    js_shim = ("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n" + "const makeAdder=(bias)=>new Adder(bias), adderBias=x=>x.bias;\n" + "const makeMult=(fac)=>new Mult(fac), multFac=x=>x.fac;\n" + "const makeWrap=(inner)=>new Wrap(inner), wrapInner=x=>x.inner;\n" + "console.log(String(runEff()));")
    ts_shim = ("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n" + "const makeAdder=(bias:bigint):Adder=>({bias}), adderBias=(x:Adder)=>x.bias;\n" + "const makeMult=(fac:bigint):Mult=>({fac}), multFac=(x:Mult)=>x.fac;\n" + "const makeWrap=<S>(inner:S):Wrap<S>=>({inner}), wrapInner=<S>(x:Wrap<S>)=>x.inner;\n" + "console.log(String(runEff()));")
    rs_tail = ("impl Clone for Fixed { fn clone(&self) -> Self { Fixed { val: self.val } } }\n" + "impl Clone for Adder { fn clone(&self) -> Self { Adder { bias: self.bias } } }\n" + "impl Clone for Mult { fn clone(&self) -> Self { Mult { fac: self.fac } } }\n" + "impl<S: Clone> Clone for Wrap<S> { fn clone(&self) -> Self { Wrap { inner: self.inner.clone() } } }\n" + "fn fixed_val(x: Fixed) -> i64 { x.val }\n" + "fn adder_bias(x: Adder) -> i64 { x.bias }\n" + "fn mult_fac(x: Mult) -> i64 { x.fac }\n" + "fn wrap_inner<S>(x: Wrap<S>) -> S { x.inner }\n" + "fn main() { println!(\"{}\", run_eff()); }\n")
    go_with_acc = (go + "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n" + "func adderBias(x Adder) int64 { return x.Bias }\n" + "func multFac(x Mult) int64 { return x.Fac }\n" + "func wrapInner[S any](x Wrap[S]) S { return x.Inner }\n")
    cpp_tail = "#include <iostream>\nint main() { std::cout << run_eff() << \"\\n\"; return 0; }\n"
    ok_py = xar_st_run_py(td, "t18b-eff-py", py, py_shim, want)
    ok_js = xar_st_run_js(td, "t18b-eff-js", js, js_shim, want)
    ok_ts = xar_st_run_ts(td, "t18b-eff-ts", ts, ts_shim, want)
    ok_erl = xar_st_run_erl(td, "t18b-eff-erl", erl, "alien_mod:run_eff()", want)
    ok_rs = xar_t18b_test_run_rust(td, "t18b_eff_rs", rs, rs_tail, want)
    ok_go = xar_t15_test_run_go(td, "t18beff", go_with_acc, "fmt.Println(runEff())", want)
    ok_cpp = xar_st_run_cpp_one(td, "t18b_eff_cpp", cpp, cpp_tail, want)
    ok_tsc = xar_t18b_test_check_tsc(td, "t18b_eff", ts)
    ok_sk = xar_t18b_test_check_sk(td, "t18b_eff", src, sw, kt)
    txt = xar_t18b_test_eff_text_ok(py, js, ts, rs, go, erl, cpp, sw, kt)
    cmp = xar_t18b_test_check_compact(src, [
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
    ])
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    ((cmp if al_truthy(txt) else None) if al_truthy(ok_sk) else None)
                                    if al_truthy(ok_tsc)
                                    else None
                                )
                                if al_truthy(ok_cpp)
                                else None
                            )
                            if al_truthy(ok_go)
                            else None
                        )
                        if al_truthy(ok_rs)
                        else None
                    )
                    if al_truthy(ok_erl)
                    else None
                )
                if al_truthy(ok_ts)
                else None
            )
            if al_truthy(ok_js)
            else None
        )
        if al_truthy(ok_py)
        else None
    )
    return xar_st_report(
        "t18b-eff-traits",
        ok,
        (
            "effect-polymorphic traits (pure/!io/(!io !fs)/param :where/defaults) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok"
            if al_truthy(ok)
            else xar_st_m_flags(
                "py"(ok_py),
                "js"(ok_js),
                "ts"(ok_ts),
                "erl"(ok_erl),
                "rs"(ok_rs),
                "go"(ok_go),
                "cpp"(ok_cpp),
                "tsc"(ok_tsc),
                "sk"(ok_sk),
                "txt"(txt),
                "cmp"(cmp)
            )
        )
    )

# Executable `dyn` fixture covering unary effect-polymorphic `dyn`, supertraits, defaults, and assoc types.
# local
def xar_t18b_test_dyn_src() -> str:
    return ("(struct Fixed (val i64))\n" + "(struct Bias (bias i64))\n" + "(struct Boxed (n i64))\n" + "(trait (Tagged s)\n" + "  (tag-id ((x s)) -> i64))\n" + "(trait (Source s !e) :super (Tagged s)\n" + "  (read-val ((x s) (k i64)) -> i64 !e)\n" + "  (def read-plus1 ((x s) (k i64)) -> i64 !e (+ (read-val x k) 1)))\n" + "(impl (Tagged Fixed) (def tag-id ((x Fixed)) -> i64 100))\n" + "(impl (Tagged Bias) (def tag-id ((x Bias)) -> i64 200))\n" + "(impl (Source Fixed) (def read-val ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n" + "(impl (Source Bias !fs) (def read-val ((x Bias) (k i64)) -> i64 !fs (+ (Bias-bias x) k)))\n" + "(def call-one ((d (dyn (Source !fs))) (k i64)) -> i64 !fs\n" + "  (+ (tag-id d) (read-val d k) (read-plus1 d k)))\n" + "(def sum-two ((a (dyn (Source !fs))) (b (dyn (Source !fs))) (k i64)) -> i64 !fs\n" + "  (+ (call-one a k) (call-one b k)))\n" + "(def sum-vec ((xs (vec (dyn (Source !fs)))) (k i64)) -> i64 !fs\n" + "  (+ (read-val (vec-ref xs 0) k) (read-val (vec-ref xs 1) k)))\n" + "(def run-vec () -> i64 !fs\n" + "  (sum-vec (vec (pack-dyn (Source !fs) (make-Fixed 10))\n" + "                (pack-dyn (Source !fs) (make-Bias 5))) 3))\n" + "(trait (Seq s !e)\n" + "  (:type Elem)\n" + "  (seq-head ((x s)) -> (Elem s) !e))\n" + "(impl (Seq Boxed !io)\n" + "  (:type Elem i64)\n" + "  (def seq-head ((x Boxed)) -> i64 !io (Boxed-n x)))\n" + "(def get-head ((d (dyn (Seq !io (= (Elem) i64))))) -> i64 !io (seq-head d))\n" + "(def run-dyn () -> i64 (!io !fs)\n" + "  (+ (sum-two (pack-dyn (Source !fs) (make-Fixed 10))\n" + "              (pack-dyn (Source !fs) (make-Bias 5)) 3)\n" + "     (get-head (pack-dyn (Seq !io (= (Elem) i64)) (make-Boxed 42)))))\n")

# Check Section 10.2 spellings across all 9 non-compact views for `dyn` and `pack-dyn`.
# local
def xar_t18b_test_dyn_text_ok(py: str, js: str, ts: str, rs: str, go: str, erl: str, cpp: str, sw: str, kt: str) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        xar_has_all(
                                                                            kt,
                                                                            "interface Source : Tagged {",
                                                                            "d: Source",
                                                                            "as Source",
                                                                            "d: Seq<Long>",
                                                                            "d.readVal(k)"
                                                                        )
                                                                        if al_truthy(xar_has_all(
                                                                            sw,
                                                                            "protocol Source: Tagged {",
                                                                            "any Source",
                                                                            "as any Source",
                                                                            "any Seq<Int64>",
                                                                            "d.readVal(k)"
                                                                        ))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xar_has_all(
                                                                        cpp,
                                                                        "struct SourceDyn {",
                                                                        "std::shared_ptr<SourceDyn>",
                                                                        "make_source_dyn(",
                                                                        "d->read_val(k)",
                                                                        "std::shared_ptr<SeqDyn<int64_t>>"
                                                                    ))
                                                                    else None
                                                                )
                                                                if al_truthy(xar_has_all(
                                                                    erl,
                                                                    "{dyn, atom(), any()}",
                                                                    "{dyn, source_fixed,",
                                                                    "{dyn, source_bias,",
                                                                    "al_dyn_source_read_val("
                                                                ))
                                                                else None
                                                            )
                                                            if al_truthy(xar_has_all(
                                                                go,
                                                                "type Source interface {",
                                                                "type SeqDyn[Elem any] interface {",
                                                                "Source(makeFixed(10))",
                                                                "d.readVal(k)"
                                                            ))
                                                            else None
                                                        )
                                                        if al_truthy(xar_has_all(
                                                            rs,
                                                            "Box<dyn Source>",
                                                            "Box::new(make_fixed(10)) as Box<dyn Source>",
                                                            "Box<dyn Seq<Elem = i64>>",
                                                            "fn read_val(&self, k: i64) -> i64"
                                                        ))
                                                        else None
                                                    )
                                                    if al_truthy(xar_has_all(
                                                        ts,
                                                        "export interface SourceDyn",
                                                        "export interface SeqDyn<Elem = unknown>",
                                                        "d: SourceDyn",
                                                        "d: SeqDyn<bigint>"
                                                    ))
                                                    else None
                                                )
                                                if al_truthy(xar_has_all(js, "Source_fixed.readVal(__d, k)", "d.readVal(k)", "d.tagId()"))
                                                else None
                                            )
                                            if al_truthy(xar_has_all(py, "d: Source", "class Source[S](Tagged[S], Protocol):", "make_fixed(10)"))
                                            else None
                                        )
                                        if al_truthy(xar_t18b_test_clean_p(kt))
                                        else None
                                    )
                                    if al_truthy(xar_t18b_test_clean_p(sw))
                                    else None
                                )
                                if al_truthy(xar_t18b_test_clean_p(cpp))
                                else None
                            )
                            if al_truthy(xar_t18b_test_clean_p(erl))
                            else None
                        )
                        if al_truthy(xar_t18b_test_clean_p(go))
                        else None
                    )
                    if al_truthy(xar_t18b_test_clean_p(rs))
                    else None
                )
                if al_truthy(xar_t18b_test_clean_p(ts))
                else None
            )
            if al_truthy(xar_t18b_test_clean_p(js))
            else None
        )
        if al_truthy(xar_t18b_test_clean_p(py))
        else None
    )

# Self-test: `dyn` existentials (unary, supertraits, defaults, assoc types) across all 10 targets + live execution.
# local
# !caps: (!io !fs !exec)
def xar_t18b_test_dyn_run(td) -> bool:
    src = xar_t18b_test_dyn_src()
    py = xar_t15_test_render(src, "py")
    js = xar_t15_test_render(src, "js")
    ts = xar_t15_test_render(src, "ts")
    rs = xar_t15_test_render(src, "rust")
    go = xar_t15_test_render(src, "go")
    erl = xar_t15_test_render(src, "erl")
    cpp = xar_t15_test_render(src, "cpp")
    sw = xar_t15_test_render(src, "swift")
    kt = xar_t15_test_render(src, "kotlin")
    want_all = "380|18"
    py_shim = ("make_fixed = Fixed; fixed_val = lambda x: x.val\n" + "make_bias = Bias; bias_bias = lambda x: x.bias\n" + "make_boxed = Boxed; boxed_n = lambda x: x.n\n" + "print(f\"{run_dyn()}|{run_vec()}\")")
    js_shim = ("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n" + "const makeBias=(bias)=>new Bias(bias), biasBias=x=>x.bias;\n" + "const makeBoxed=(n)=>new Boxed(n), boxedN=x=>x.n;\n" + "console.log(String(runDyn()) + '|' + String(runVec()));")
    ts_shim = ("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n" + "const makeBias=(bias:bigint):Bias=>({bias}), biasBias=(x:Bias)=>x.bias;\n" + "const makeBoxed=(n:bigint):Boxed=>({n}), boxedN=(x:Boxed)=>x.n;\n" + "console.log(String(runDyn()) + '|' + String(runVec()));")
    rs_tail = ("fn fixed_val(x: Fixed) -> i64 { x.val }\n" + "fn bias_bias(x: Bias) -> i64 { x.bias }\n" + "fn boxed_n(x: Boxed) -> i64 { x.n }\n" + "fn main() { println!(\"{}|{}\", run_dyn(), run_vec()); }\n")
    go_with_acc = (go + "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n" + "func biasBias(x Bias) int64 { return x.Bias }\n" + "func boxedN(x Boxed) int64 { return x.N }\n")
    cpp_tail = "#include <iostream>\nint main() { std::cout << run_dyn() << \"|\" << run_vec() << \"\\n\"; return 0; }\n"
    ok_py = xar_st_run_py(td, "t18b-dyn-py", py, py_shim, want_all)
    ok_js = xar_st_run_js(td, "t18b-dyn-js", js, js_shim, want_all)
    ok_ts = xar_st_run_ts(td, "t18b-dyn-ts", ts, ts_shim, want_all)
    ok_erl = xar_st_run_erl(td, "t18b-dyn-erl", erl, "{alien_mod:run_dyn(), alien_mod:run_vec()}", "{380,18}")
    ok_rs = xar_t18b_test_run_rust(td, "t18b_dyn_rs", rs, rs_tail, want_all)
    ok_go = xar_t15_test_run_go(
        td,
        "t18bdyn",
        go_with_acc,
        "fmt.Printf(\"%d|%d\\n\", runDyn(), runVec())",
        want_all
    )
    ok_cpp = xar_st_run_cpp_one(td, "t18b_dyn_cpp", cpp, cpp_tail, want_all)
    ok_tsc = xar_t18b_test_check_tsc(td, "t18b_dyn", ts)
    ok_sk = xar_t18b_test_check_sk(td, "t18b_dyn", src, sw, kt)
    txt = xar_t18b_test_dyn_text_ok(py, js, ts, rs, go, erl, cpp, sw, kt)
    cmp = xar_t18b_test_check_compact(src, [
        "(dyn (Source !fs))",
        "(pack-dyn (Source !fs)",
        "(dyn (Seq !io (= (Elem) i64)))",
        "(pack-dyn (Seq !io (= (Elem) i64))"
    ], [
        "(dyn (source !fs))",
        "(pack-dyn (source !fs)",
        "(dyn (seq !io (= (elem) i64)))",
        "(pack-dyn (seq !io (= (elem) i64))"
    ])
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    ((cmp if al_truthy(txt) else None) if al_truthy(ok_sk) else None)
                                    if al_truthy(ok_tsc)
                                    else None
                                )
                                if al_truthy(ok_cpp)
                                else None
                            )
                            if al_truthy(ok_go)
                            else None
                        )
                        if al_truthy(ok_rs)
                        else None
                    )
                    if al_truthy(ok_erl)
                    else None
                )
                if al_truthy(ok_ts)
                else None
            )
            if al_truthy(ok_js)
            else None
        )
        if al_truthy(ok_py)
        else None
    )
    return xar_st_report(
        "t18b-dyn-existentials",
        ok,
        (
            "dyn existentials (unary/supertraits/defaults/assoc types) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok"
            if al_truthy(ok)
            else xar_st_m_flags(
                "py"(ok_py),
                "js"(ok_js),
                "ts"(ok_ts),
                "erl"(ok_erl),
                "rs"(ok_rs),
                "go"(ok_go),
                "cpp"(ok_cpp),
                "tsc"(ok_tsc),
                "sk"(ok_sk),
                "txt"(txt),
                "cmp"(cmp)
            )
        )
    )

# Assert that rendering `src` fails closed with an error containing `needle` for every language in `langs`.
# local
# !caps: !try
def xar_t18b_test_raises_all(src: str, langs, needle: str) -> bool:
    if (langs is None):
        return True
    else:
        ok, msg = xar_t15_test_try_render(src, head(langs))
        if ((not al_truthy(ok)) and al_truthy(xar_str_contains_p(msg, needle))):
            return xar_t18b_test_raises_all(src, tail(langs), needle)
        else:
            return None

# Self-test: fail-closed diagnostics for non-object-safe traits, unbound assoc types, `!dyn`, and unlowerable `pack-dyn`.
# local
# !caps: (!io !try)
def xar_t18b_test_diag_run() -> bool:
    all9 = ["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"]
    o1_src = "(trait (Conv a b) (conv ((x a)) -> b))\n(def f ((d (dyn Conv))) -> i64 0)\n"
    o2_src = "(trait (BadRecv s) (m ((k i64) (x s)) -> i64))\n(def f ((d (dyn BadRecv))) -> i64 0)\n"
    o3_src = "(trait (Store s !e) (put-s ((x s) (k str)) -> s !e))\n(def f ((d (dyn (Store !io)))) -> i64 0)\n"
    assoc_src = "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f ((d (dyn Seq))) -> i64 0)\n"
    bdyn_src = "(trait (Src s !e) (rd ((x s)) -> i64 !e))\n(def f ((d (dyn (Src !dyn)))) -> i64 0)\n"
    unk_pack_src = "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f (x) -> (dyn (Seq (= (Elem) i64))) (pack-dyn (Seq (= (Elem) i64)) x))\n"
    pimpl_src = "(trait (Conv a b !e) (conv ((x a)) -> b !e))\n(impl (a b !e :where (Conv a b !e)) (Conv (list a) (list b) !e) (def conv ((x (list a))) -> (list b) !e x))\n"
    go_dep_src = "(struct (Wrap s) (inner s))\n(trait (Put s !e) (put-v ((x s) (k i64)) -> s !e))\n(impl (s !e :where (Put s !e)) (Put (Wrap s) !e) (def put-v ((x (Wrap s)) (k i64)) -> (Wrap s) !e x))\n"
    go_pattern_src = "(struct (Wrap s) (inner s))\n(trait (Read s !e) (rd ((x s)) -> i64 !e))\n(impl (s !e :where (Read s !e)) (Read (Wrap (list s)) !e) (def rd ((x (Wrap (list s)))) -> i64 !e 0))\n"
    ok_o1 = xar_t18b_test_raises_all(o1_src, all9, "not object safe")
    ok_o2 = xar_t18b_test_raises_all(o2_src, all9, "not object safe")
    ok_o3 = xar_t18b_test_raises_all(o3_src, all9, "not object safe")
    ok_o3_cmp = (lambda ok, _o: ok)(*(xar_t15_test_try_render(o3_src, "compact")))
    ok_assoc = xar_t18b_test_raises_all(assoc_src, all9, "must bind associated type")
    ok_bdyn = xar_t18b_test_raises_all(bdyn_src, all9, "!dyn is not a valid effect argument")
    ok_unk = xar_t18b_test_raises_all(unk_pack_src, ["py", "js", "ts", "go", "erl"], "requires a statically known receiver type")
    ok_pimpl = xar_t18b_test_raises_all(pimpl_src, all9, "non-unary :where constraint")
    ok_godep = (
        xar_t18b_test_raises_all(go_pattern_src, ["go"], "parameterized generic struct impl")
        if al_truthy(xar_t18b_test_raises_all(go_dep_src, ["go"], "parameterized generic struct impl"))
        else None
    )
    ok = (
        (
            (
                (
                    (
                        (
                            ((ok_godep if al_truthy(ok_pimpl) else None) if al_truthy(ok_unk) else None)
                            if al_truthy(ok_bdyn)
                            else None
                        )
                        if al_truthy(ok_assoc)
                        else None
                    )
                    if al_truthy(ok_o3_cmp)
                    else None
                )
                if al_truthy(ok_o3)
                else None
            )
            if al_truthy(ok_o2)
            else None
        )
        if al_truthy(ok_o1)
        else None
    )
    return xar_st_report(
        "t18b-diagnostics",
        ok,
        (
            "object safety (O1/O2/O3, compact kept), unbound assoc, !dyn, untyped assoc pack-dyn, non-unary impl :where, and Go generic-struct Self-returning impl fail closed"
            if al_truthy(ok)
            else xar_st_m_flags(
                "o1"(ok_o1),
                "o2"(ok_o2),
                "o3"(ok_o3),
                "o3-cmp"(ok_o3_cmp),
                "assoc"(ok_assoc),
                "bdyn"(ok_bdyn),
                "unk"(ok_unk),
                "pimpl"(ok_pimpl),
                "godep"(ok_godep)
            )
        )
    )

# Run all Wave-T18B renderer self-tests.
# !caps: (!io !fs !exec !try)
def xar_t18b_test_run(td) -> bool:
    ok1 = xar_t18b_test_eff_run(td)
    ok2 = xar_t18b_test_dyn_run(td)
    ok3 = xar_t18b_test_diag_run()
    return ((ok3 if al_truthy(ok2) else None) if al_truthy(ok1) else None)

